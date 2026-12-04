## 1. 总体结论 — Fail

**现有证据不足以成立“100% RTL 等价、Phase-A 完整、零空证”的主张。** 独立统计确认 7,410 个 Yosys `$dff` 单元的 18,139 位都有一步断言。实际网表有 303 个输出端口，其中 302 个被断言。同步复位覆盖 317 个字段中的 312 个。证明还缺少从真实初态建立状态映射、以及每拍保持该映射适用域的义务。

`ws/Rob.h` 与 `out/Rob.h` 逐字节相同，`#if` 系列预处理指令为 0。该文件由脚本复用原模型的解包和输出代码并重新组装，无法从成品确认人工改写的范围。本地 `Rob.sv` 实测 127,391 行，probe 目录下 16 个 SV 文件合计 177,861 行，未复现 173,014 行的统计口径。[生成器](/tmp/xs_rob_full_formal/gen_dual_rob.py:5) · [Rob.sv](/tmp/xs_rob_formal_probe/ws/rtl/Rob.sv:58)

用现有二进制只读重放，**316/316 通过，共 1,064,468 拍**。按 `speed.sh` 的同一 trace 和五次取最小口径，现有测速二进制实测 **979.1 ns/cycle**。本次未重编译，也未验证二进制与当前源码的构建绑定。全程未写入或修改审计文件。[重放程序](/tmp/xs_rob_full_formal/ws/unitcheck.cpp) · [测速脚本](/tmp/xs_rob_full_formal/ws/speed.sh)

## 2. 严重健全性漏洞

1. **一个真实输出被接口清单过滤。** `io_exception_bits_isForVSnonLeafPTE` 在 SV 中直接透传 `io_readGPAMemData_isForVSnonLeafPTE`。JSON 中两者共用 bit ID `1255`。把输入置 1，RTL 该端口即输出 1，但生成的 `Rob_Out` 没有此字段。lowering 从 `units_io` 构造输出清单，miter 和 trace 比较因此都遗漏这一位。[RTL 赋值](/tmp/xs_rob_formal_probe/ws/rtl/Rob.sv:127051) · [C++ 端口定义](/tmp/xs_rob_full_formal/ws/gen/Rob_ports.h:480) · [lowering 输出清单](/home/houruyao/LLM-RTL2Model/r2m/formal/rtl_to_c.py:756)
2. **Phase-A 漏掉五个同步复位字段，共 8 位。** 漏项是 `decodeResumeVType_bits_{illegal,vlmul,vma,vsew,vta}`。RTL 在 `reset=1` 时清零，模型也有清零分支，但 reset miter 调用 `nextVtCtrl` 后未断言这五个结果。复现审计缺口的方法是检查这五个位于 `st_vt_ctrl` 的断言，该 miter 固定 `reset=false`。此外，常规 miter 固定 `reset=0`，reset miter 只比较选定字段，复位拍的输出和其余寄存器转移没有完整义务。[RTL 复位](/tmp/xs_rob_formal_probe/ws/rtl/VTypeBuffer.sv:600) · [模型复位](/tmp/xs_rob_full_formal/ws/Rob.h:1463) · [Phase-A miter](/tmp/xs_rob_full_formal/slices/rst_rab_vt/miter_rst_rab_vt.cpp:246) · [常规断言](/tmp/xs_rob_full_formal/slices/st_vt_ctrl/miter_st_vt_ctrl.cpp:741)
3. **状态关系的初始覆盖缺失。** 所有 miter，包括 reset miter，都先把 `q.initialized` 设为 `true`，并从 C++ 状态投影 RTL 预态。Fast 模型默认 `initialized=false`，会压低 `canAccept`、`canAcceptForDispatch`，并改变部分出队指针输出。`nextPtrsCtrl` 每拍把它设为 `true`，足以解释首拍后的保持，但首拍可观察语义没有被验证。程序还发现 **67 组字面相同的投影表达式**映射到多个 RTL 字段，例如两份 `lastCycleFlush`。多字段共享和派生指针可以作为归纳关系，前提是实际初始化能建立该关系，完整转移能保持它。[预态构造](/tmp/xs_rob_full_formal/out/xs_rob_common.h:216) · [首拍门控](/tmp/xs_rob_full_formal/ws/Rob.h:1870) · [更新](/tmp/xs_rob_full_formal/ws/Rob.h:1210) · [重复字段投影](/tmp/xs_rob_full_formal/slices/st_excp_enq/miter_st_excp_enq.cpp:76)

## 3. 证明前提与归纳封闭性

程序统计 **58 处实际 `__ESBMC_assume`**，全部在 `xs_rob_common.h`。103 个 miter 与 `llmcpp_dual.h` 中没有额外调用，模板的索引和端口预算检查是断言。

| 类别 | 全部显式条件及审计结论 |
|---|---|
| A：接口 | **51 处** `<160`，包括 enqueue 0–5、EXU writeback 0–26、LSQ load MMIO 0–2 和 store MMIO、redirect、异常 writeback 7 和 13–24。条件不看 `valid`，连无效拍的 payload 也受限。这些是 8 位端口，本套件未证明连接的生产者保证该范围。 |
| B：ROB 指针 | `sym_rob_ptr()` 的 `p<320` 用于 `enq`、`deq`、`walkTrue`、`lastWalk`、异常指针、`pendingPtr` 和 ROB 快照。`advance` 在合法操作数下可以保持范围，但没有覆盖所有来源的 `Init ⇒ Inv` 和 `Inv ∧ Step ⇒ Inv'` 属性。 |
| B：行地址 | `brow<20`、`wrow<40`、`wgrow<40`，左移 3 后约束 `bank`、`walk`、`walking` 的范围与对齐。`deq` 本身允许任意低三位。对齐计算可以在源码中检查，套件没有从真实复位或初态建立这些约束。 |
| B：FSM | `rab.state<3`、`vt.state<3`、`vtPrevious<3`。源码中 `stepQueue` 从合法状态只产生 0–2，`vtPrevious` 复制旧 `vt.state`，因此可检查 C++ 的一步保持。没有独立的端到端归纳基例与保持属性。 |
| B：隐式构造 | `initialized=true`、位掩码、派生指针、重复寄存器共享、RAB `deqPtrOH` 的 one-hot，以及按 slice 关闭部分 bank 初始化。RAB 指针掩为 9 位，VType 指针掩为 7 位，各自覆盖对应环的完整编码。逐字段 post-state 断言提供了部分关系保持证据，但没有单独检查下一拍仍满足整个预态构造的定义域。 |

[指针及行状态](/tmp/xs_rob_full_formal/out/xs_rob_common.h:33) · [状态初始化](/tmp/xs_rob_full_formal/out/xs_rob_common.h:216) · [接口条件](/tmp/xs_rob_full_formal/out/xs_rob_common.h:1110) · [队列转移](/tmp/xs_rob_full_formal/ws/Rob.h:507)

## 4. 覆盖率、COI 组合、Dual-Mode 与 Unwind

| 项目 | 内存 Python 独立核对 |
|---|---:|
| 常规状态断言，87 slices | **7,410/7,410 个字段，18,139/18,139 位** |
| 输出断言，13 slices | **302/303 个端口，989/990 位** |
| Phase-A，3 slices | **312/317 个字段，862/870 位** |
| RTL 反向 COI | 103 slices 均无遗漏的预态 FF 绑定 |
| 网表结构 | 7,410 个同一上升沿时钟 `$dff`，0 个多驱动位，239,054 个组合节点全部通过拓扑排序 |

覆盖统计读取实际位宽、断言和 RTL 写回，未采用 miter 文件头的目标计数。唯一超过 64 位的 FF 是 256 位 `rab_deqPtrOH`，使用四个 64 位字逐字比较。覆盖到的输出位宽与生成端口一致。[状态宽比较](/tmp/xs_rob_full_formal/slices/st_rab_ctrl/miter_st_rab_ctrl.cpp:163) · [比较实现](/tmp/xs_rob_full_formal/out/xs_rob_common.h:29)

- **组合执行。** `ph_next` 实际是静态函数，读独立的 `const Q& q`，写 `D& d`。脚本提取了 19 种 helper、57 个调用，并按 `d` 成员查找读写交集，未发现跨 helper 的 RAW。唯一跨 helper 同名写入是 `d.lastFlush`，两处同写 `t.flush`。热表 chunk 会读 `d` 的位图作掩码合并，四个 5-row 切片修改互不相交的位，整拍则跑一个 20-row helper。103 个 miter 均与 `cycle()` 一样依次执行 `ph_state`、`ph_0`。这一检查支持当前源码的切片组合，仍缺直接比较完整入口与切片投影的属性。[完整调用](/tmp/xs_rob_full_formal/ws/Rob.h:2454) · [热表写回](/tmp/xs_rob_full_formal/ws/Rob.h:1698) · [miter 生成](/tmp/xs_rob_full_formal/gen_slices_xs_rob.py:1058)
- **Dual-Mode。** 当前 `Sram` 使用完整静态数组加单写缓冲。各地址独立符号初始化并逐行断言，多个地址的读取共享同一个预态数组。对合法 ROB/RAB 指针，最多六个连续分配，两种容量均为 8 的倍数。枚举 **2,912** 个起点和分配数，均无同 bank 冲突；每个 helper 也至多调用一次该 bank 的写。若人为调用第二次，Formal 会触发显式 `nw<MaxW` 断言，之后的代码会覆盖 `wb[0]`；Fast 关闭断言时则可能丢失第一笔的 dirty 记录。`SmallTab` 与 `Sram` 的 Formal 静态状态由模板 Tag 隔离，但**同 Tag 的多个 Rob 实例会共享底层存储**，当前 miter 只覆盖单实例。`LLMCPP_FOR_EACH_BIT` 在当前用法中按相同升序访问掩码内的置位。`chisel_util.h` 本模型实际调用 `PopCount<8>` 和非零输入上的 `lowest_set`。[分配](/tmp/xs_rob_full_formal/ws/Rob.h:1144) · [Sram 写约束](/tmp/xs_rob_full_formal/out/llmcpp_dual.h:105) · [SmallTab 静态槽](/tmp/xs_rob_full_formal/out/llmcpp_dual.h:228) · [位迭代](/tmp/xs_rob_full_formal/out/llmcpp_dual.h:442)
- **RTL lowering。** 观察到的 FF 全是普通 `$dff`，317 个复位字段通过同步 D 端 mux 实现。COI 从输出或选定 FF 的 D 端回溯，能纳入这些 mux，FF 更新先计算再提交。另有 **91,945 个 `x` 连接项，57 个切片的结构锥触及 `x`**。`rtl_to_c.py` 把 `x` 和未驱动位解释成 0。需要证明这些位在可达域不可观察，或明确把结果限定为该二值化语义。结构审计未逐算子证明 lowering 保真。[COI](/home/houruyao/LLM-RTL2Model/r2m/formal/rtl_to_c.py:951) · [未知位处理](/home/houruyao/LLM-RTL2Model/r2m/formal/rtl_to_c.py:240)
- **日志与空证。** TSV 的 103 行与本地 miter 名称完全对应，全部 PASS，`rem_vcc=46–364`。八份样本均显示 ESBMC 8.8.0、Bitwuzla 0.9.0 和成功，记录到的最大展开迭代为 27。runner 使用 `--unwind 35 --no-unwinding-assertions`，同时关闭指针、边界、除零和对齐检查。样本未发现达到展开上限的循环，整套循环完整性仍未由断言证实。`rem_vcc>0` 是切片级统计，索引和写端口属性也可贡献 VCC，无法排除个别等价属性或分支空证。现有日志也未绑定远端运行时输入文件的哈希。本次未重跑 ESBMC。[运行参数](/tmp/xs_rob_full_formal/run_shard.sh:20) · [Wave 5 汇总](/tmp/xs_rob_full_formal/wave5_summary.tsv) · [样本日志](/tmp/xs_rob_full_formal/wave5_logs_sample/st_entries_hot_b0_c0.log:910)

## 5. 原版 7 个 Bug 的抽查

核实了四项源码语义差异。以下复现条件针对一步转移或组合输出，未另外证明每个前态都能从冷启动到达。

| 项目 | 复现逻辑 |
|---|---|
| `after()` | 取索引相等、flag 相反。旧版返回 0，RTL 的 `flag XOR flag XOR (value > value)` 返回 1，新版一致。[旧版](/home/houruyao/LLM-RTL2Model/runs/xs_rob_codex_v2/ws/Rob.h:113) · [RTL](/tmp/xs_rob_formal_probe/ws/rtl/Rob.sv:10494) · [新版](/tmp/xs_rob_full_formal/ws/Rob.h:185) |
| `hasWaitForward` | 旧值为 1、无新置位请求、无 commit，但发生有效 walk。旧版保留 1，RTL 清零，新版纳入了 walk 清除项。[旧版](/home/houruyao/LLM-RTL2Model/runs/xs_rob_codex_v2/ws/Rob.h:1552) · [RTL](/tmp/xs_rob_formal_probe/ws/rtl/Rob.sv:114409) · [新版](/tmp/xs_rob_full_formal/ws/Rob.h:1193) |
| `stdWritebacked` | entry 0 取 `valid=1, needFlush=1, stdWritebacked=0`，本拍无事件。旧版跳过未标记行而保持 0，RTL 的 `_GEN_5401` 强制置 1，新版把 `valid & needFlush` 加入更新掩码。[旧版](/home/houruyao/LLM-RTL2Model/runs/xs_rob_codex_v2/ws/Rob.h:1665) · [RTL](/tmp/xs_rob_formal_probe/ws/rtl/Rob.sv:27324) · [新版](/tmp/xs_rob_full_formal/ws/Rob.h:1767) |
| `logicPhyRegMap` | 内部 `pdest=0x80` 时，旧版 C++ 输出 `0x80`，RTL 7 位端口输出 `0`，新版显式取低 7 位。[旧版](/home/houruyao/LLM-RTL2Model/runs/xs_rob_codex_v2/ws/Rob.h:1144) · [RTL 切片](/tmp/xs_rob_full_formal/slices/out_to_vec_excp/rtl_Rob_out_to_vec_excp.h:14846) · [新版](/tmp/xs_rob_full_formal/ws/Rob.h:2115) |

## 6. 改进建议（按优先级）

1. **P0** 从 Yosys 顶层端口和 FF 的复位依赖自动生成覆盖清单。补齐第 303 个输出、五个 VType 复位字段，以及复位拍的完整输出和状态转移。
2. **P0** 建立真实初始化到状态关系的基例，并对完整一步转移证明关系保持。把 51 个指针约束绑定到生产者的接口保证，或扩大验证输入域。把 `x` 的选择显式化，证明其对可观察结果无影响。
3. **P1** 增加完整 `cycle/seq` 与切片投影的等价检查，覆盖真实 Fast 容器、Formal 容器及 bank 初始化裁剪。开启 unwind 断言，为循环给出可检查的完整界，并逐属性检查前提可满足性及关键触发条件的可达性。
4. **P2** 保存全部 103 份日志、实际命令、输入文件哈希和构建绑定，为 trace 与性能结果保留对应的二进制和环境信息。