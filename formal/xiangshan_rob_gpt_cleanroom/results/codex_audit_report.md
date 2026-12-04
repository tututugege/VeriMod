## 总体判定：FAIL，当前不可直接提交推送

316 条 trace 的回放计数和三组 ESBMC 探针均已复现。发布阻塞项是**暂存区为空、三份日志被 Git 忽略，以及文档对复位时点、洁净室隔离和证明范围的表述不准确**。本次审计未改动仓库或洁净室目录。

| 核验项 | 判定 | 实测结果 |
|---|---|---|
| `Rob.h` 一致性与静态规则 | PASS | 三份文件逐字节一致，均为 2,369 行。去注释后，`#if` / `#ifdef` / `#ifndef`、`DArr<`、`__builtin_*`、`% 160` / `% 320` / `/ 160` 均为 0。唯一的 `DArr<` 在第 19 行骨架注释。 |
| 洁净室合规 | 需修正文案 | 解析 88 条已完成命令，两个禁读目录的访问记录均为 0，未见读取官方 trace 内容。但第 9 行执行了 `ls dump \| wc -l`，经外部软链接枚举出 316 个目录条目，足以推翻绝对的 `0 external reads`。 [/tmp 日志](/tmp/xs_rob_gpt_cleanroom/codex_events.jsonl:9) |
| 316 条 trace | PASS，术语有误 | 独立编译归档模型并回放全部 316 条，共 1,064,468 拍。**每条都恰好在 `t=0` 有 9 个输出字段失配**，其余 **1,064,152 / 1,064,152** 拍完全匹配。全部 trace 的 `reset` 均在 `t=6` 首次置 1、`t=68` 解除，解除后 **1,042,980 / 1,042,980** 拍完全匹配。 |
| 3 组全符号 ESBMC 探针 | PASS | 729 个输入字段逐一由 `nondet_*` 赋值，`reset` 无约束，恰有 51 条输入 `<160` 约束。`valid_b0`、`rab_b0`、`hot_b0_c0` 的 RTL 读寄存器与 miter 同步集合分别为 **92/92、268/268、65/65**，无遗漏或默认零替代。归档四份探针源码与现场一致。用 `--unwind 35` 保留展开断言复跑，三组均 `rc=0`、`VERIFICATION SUCCESSFUL`，剩余 VCC **165 / 412 / 185**，断言名称和源码行号与归档一致。 |
| 文档、链接与暂存 | FAIL | 工作树的相对 Markdown 链接均可解析，独立全量归档的计分表确有 117 条 `PASS`。Yosys 数据确认 7,410 个 FF 单元、303 个 RTL 输出端口，回放接口含 302 个输出字段。隔离速度复测最低 1,251.7 ns/cycle，与约 1,254 的记录相符。暂存区为空，三份日志命中 `.gitignore:26`。 |

### 最小修补建议

1. **修正复位口径。** 将三处 `post-reset` 改为“剔除每条 trace 的 `t=0` 后（`t≥1`）”。如需单列复位解除后的结果，使用 `t≥68` 和 **1,042,980**。官方录制配置写的是 `--x-initial fast`，同步修正 `--x-initial 0`。 [提示词 §2.5](/home/houruyao/LLM-RTL2Model/r2m/formal/dual/DUAL_MODE_PROMPT.md:61) · [初始化说明](/home/houruyao/LLM-RTL2Model/r2m/formal/dual/DUAL_MODE_PROMPT.md:78) · [试点 README](/home/houruyao/LLM-RTL2Model/r2m/formal/xiangshan_rob_gpt_cleanroom/README.md:11) · [formal README](/home/houruyao/LLM-RTL2Model/r2m/formal/README.md:29) · [Verilator 配置](/home/houruyao/LLM-RTL2Model/r2m/designs/xiangshan/testbench.cmd:2)
2. **收紧洁净室与试点结论。** 将 `0 external reads` 改为“事件日志未见读取旧解或官方 trace 内容，曾枚举 dump 目录”。说明冷启动规则是此次回放后补入 §2.5 的经验。将 “Is Solved” 和 “hardest” 改为“这三个单步 COI 状态转移探针通过”。保留与独立 117/117 完整证明的区分，并给 `19` 个 helper 注明口径或去掉计数，源码中按名称共找到 21 个 `next*` 定义，含封装函数。 [试点 README](/home/houruyao/LLM-RTL2Model/r2m/formal/xiangshan_rob_gpt_cleanroom/README.md:9) · [试点结论](/home/houruyao/LLM-RTL2Model/r2m/formal/xiangshan_rob_gpt_cleanroom/README.md:17) · [原始生成附录](/home/houruyao/LLM-RTL2Model/r2m/formal/xiangshan_rob_gpt_cleanroom/results/task_addendum.txt:6)
3. **补齐可复现证据并暂存。** 记录实际命令、退出码与源码哈希，并提供生成 `rtl_Rob_*.h` 的命令或归档对应头文件。复现归档 VCC 的选项为 `--no-bounds-check --no-pointer-check --no-div-by-zero-check --no-align-check`，保留展开断言。默认安全检查下三组也通过，VCC 为 **321 / 568 / 421**。修正文案后显式暂存审计范围内文件，对三份日志定向强制添加，再核对暂存清单。 [探针归档说明](/home/houruyao/LLM-RTL2Model/r2m/formal/xiangshan_rob_gpt_cleanroom/README.md:25) · [Git 忽略规则](/home/houruyao/LLM-RTL2Model/r2m/.gitignore:26)