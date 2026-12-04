## 1. 复审总体结论

**FAIL。** Wave 6 补齐了 Wave 5 遗漏的顶层输出、同步复位字段和符号复位覆盖，也增加了冷启动与不变量保持检查。但在声明的证明边界内，我用仅驻内存的程序复现了 **第一次复位时钟沿之后，14 个 RTL 寄存器与下一拍 miter 要求的状态投影不一致**。因此，现有冷启动基例无法接上符号一步证明。全程未修改审计文件。[Wave 5 审计报告](/tmp/xs_rob_full_formal/codex_audit_report.md)

## 2. 逐项核验

| Wave 5 缺口 | Wave 6 实测 | 是否闭环 |
|---|---|---|
| 遗漏一个顶层输出 | 对照 Yosys 端口，13 个 `out_*` 和 `inv_init_cycle0` 各覆盖 **303/303 端口、990/990 位**。`ExtraOut` 新增的位与 `io_readGPAMemData_isForVSnonLeafPTE` 共用 Yosys bit ID `1255`，两处 miter 均有通过的断言。 [输出 miter](/tmp/xs_rob_full_formal/slices/out_exception/miter_out_exception.cpp:92) | 已闭环，额外位通过模型访问函数比较 |
| Phase-A 漏字段，常规切片固定 `reset=0` | 三个复位切片的断言集合逐名等于 Yosys 同步复位集合，覆盖 **317/317 FF、870/870 位**，含五个 VType 漏项。**87 个 `st_*`、13 个 `out_*`** 均调用 `sym_init_in(m.in, -1)`，覆盖 **7,410 FF、18,139 位**及全部 303 个输出。复位分支保留 `p.rabNext.walk` 和 `p.vtNext.walk`，对应两个无同步复位的 RTL walk 指针。 [输入初始化](/tmp/xs_rob_full_formal/out/xs_rob_common.h) · [RAB 转移](/tmp/xs_rob_full_formal/ws/Rob.h:1412) · [VType 转移](/tmp/xs_rob_full_formal/ws/Rob.h:1442) | 对已投影预态的一步覆盖已闭环 |
| 冷启动与归纳保持缺失 | `inv_init_cycle0` 从默认构造的 `Rob` 和清零的 RTL 开始，首拍固定 `reset=1`，比较全部输出和 317 个复位 FF。两个 `inv_*` miter 均有 **22 个不同的不变量标签**，两份日志均通过。常规状态切片覆盖全部 **67 组重复投影**的各个副本。首拍后仍有 **7,093 个 FF、17,269 位**未比较，且实测状态投影失败。 [冷启动 miter](/tmp/xs_rob_full_formal/slices/inv_init_cycle0/miter_inv_init_cycle0.cpp:10) · [保持 miter](/tmp/xs_rob_full_formal/slices/inv_step_ptrs/miter_inv_step_ptrs.cpp:35) | **未闭环** |
| 展开断言被关闭，日志只抽样 | runner 使用 `--unwind 35`，未带禁用展开断言的参数。逐份核对 **105/105** 证明日志及对应 TSV，全部成功、`rc=0`、`rem_vcc=46–430`。最大记录展开迭代为 **32**，日志中未见展开断言被禁用或违反。目录另有 3 个空 driver 日志。 [运行脚本](/tmp/xs_rob_full_formal/run_shard.sh:20) · [运行汇总](/tmp/xs_rob_full_formal/wave6_summary.tsv) | runner 与现存日志通过核验 |
| 缺少哈希绑定与 Fast 回放核验 | 本地 **8/8** 哈希匹配，三个远端清单各 **4/4** 匹配本地对应文件。远端清单未覆盖 miter、切片 RTL 头文件、Yosys 网表、求解器或日志。现有 Fast 二进制只读回放 **316/316 通过，共 1,064,468 拍**。回放和测速二进制均晚于 `ws/Rob.h`，时间戳无法建立构建绑定。 [本地清单](/tmp/xs_rob_full_formal/wave6_local_manifest.sha256) · [远端清单样本](/tmp/xs_rob_full_formal/wave6_res/manifest_eda-06.sha256) | 回放已核实，完整证明与构建绑定仍缺失 |

## 3. 剩余缺口与声明边界

- **归纳基例存在可复现反例。** 从两侧约定的冷初态开始，首拍仅置 `reset=1`，其余输入全为 0。执行完整 Fast `cycle()`、`seq()` 与完整 lowered RTL 一步后，RTL 的 `walkPtrVec_{1..7}_value` 和 `walkingPtrVec_{1..7}_value` 均为 0，常规 miter 对 C++ 后态的投影分别为 1 至 7。例如，下一拍 miter 会把 `reg_walkingPtrVec_1_value` 绑定为 1，而实际复位沿后 RTL 为 0。这个反例击穿了归纳所用的状态关系。该次复现未观察到外部输出差异。 [投影表达式](/tmp/xs_rob_full_formal/slices/st_ptrs_ctrl/miter_st_ptrs_ctrl.cpp:272) · [RTL 写回](/tmp/xs_rob_full_formal/slices/st_ptrs_ctrl/rtl_Rob_st_ptrs_ctrl.h:17363)
- **重复组仍有基例覆盖缺口。** 67 组中有 **53 组**的所有成员均在首拍状态断言之外。常规切片从共享投影出发所证明的一步保持，无法确认真实首拍已建立这些关系。`rem_vcc>0` 也只确认切片级仍有验证条件，无法单独排除逐属性空证。
- **反例满足已声明边界。** 51 条 `<160` 约束与 Yosys 顶层对应输入逐名一致，并在 `valid=0` 时照常施加。反例中的 51 个索引均为 0，RTL 参考采用约定的二值化语义。冷启动 miter 另将首拍固定为 `reset=1`，上述反例也满足这个条件。 [输入约束](/tmp/xs_rob_full_formal/out/xs_rob_common.h:1110)

## 4. 最终独立签字意见

**FAIL，拒绝签署从冷启动出发的完整 RTL 等价结论。** Wave 6 的覆盖改进和既有日志可以支持限定在已投影预态上的切片证明。要签署端到端结论，须建立一个能容纳实际首拍后态的状态关系，并证明该关系下的输出等价与后续保持。