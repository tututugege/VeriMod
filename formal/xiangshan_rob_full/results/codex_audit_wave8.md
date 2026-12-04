## 1. 最终复审结论

**FAIL。Wave 7 的原始反例已修复，清单遗漏已关闭，但 `dom(sym_init_rob_q) == {q | Inv(q)}` 仍被实测反例推翻。** `rab.commitSize=256` 的前态满足全部现有 `Inv`，却被符号初始化器排除，并使 `st_rab_out_lo` 的一步比较失败。

复审采用声明的定理边界：单个 `Rob` 实例，从 `Rob{}` 与 `Rtl_Rob::State::clear()` 的冷零态启动，第 0 拍 `reset=1`，后续 `reset∈{0,1}`，按 Yosys `x→0` 的二态语义解释，对应所声明的 Verilator `--x-initial 0`。程序核对了全部 **51** 个外部 `*_robIdx_value` 输入与 `<160` 假设一一对应。该边界内的全时序等价性暂不签署。

## 2. Wave 7 剩余缺口关闭实测表

| 验收项 | 独立实测 |
|---|---|
| 原始 `st_excp_s1_cur` 反例 | **关闭。** 用 `initialized=true`、`wb0[0].valid=true`、`wb0[0].trigger=0` 和全零合法输入重跑，94 条切片断言全部通过。C++ 与 RTL 的 `wb1.valid` 均为 `1`，`wb1.trigger` 均为 `15`。`Rob.h` 对 `s0/s3.trigger` 的赋值与 `ExceptionGen.sv` 一致。 [C++ 实现](/tmp/xs_rob_full_formal/out/Rob.h:1582) · [切片](/tmp/xs_rob_full_formal/slices/st_excp_s1_cur/miter_st_excp_s1_cur.cpp) |
| `Exception`、`VType`、`Entry` | **指定字段修复通过。** 对全部 10 种 `Exception` 做了 10,320 项逐字段位与指针边界检查。`sym_exc(10/13)` 的 `trigger` 覆盖 `0..15`，`0/3/4` 的 `ftq` 覆盖 `0..127`。两份 miter 都调用 `check_exc_inv` 检查相应位宽及固定零字段。`isVsetvl`、`group.uops`、`fflags`、`vxsat` 分别覆盖 1、7、5、1 位。 [符号初始化器](/tmp/xs_rob_full_formal/out/xs_rob_common.h:48) · [首拍 miter](/tmp/xs_rob_full_formal/slices/init0_outs_ctrl/miter_init0_outs_ctrl.cpp) · [归纳步 miter](/tmp/xs_rob_full_formal/slices/inv_step_ptrs/miter_inv_step_ptrs.cpp) |
| 整体状态域与 bank 掩码 | **未关闭。** `Inv` 仍缺少 `committed`、`skipWalk`、`redirectBegin/End`、RAB 三个 size、`mmio0..3`、rename/map 掩码、`trueCommitCnt`、perf 事件及多种表项成员的构造域约束。逐 bank 核对确认，首拍覆盖全部十组 20 位掩码，一步切片未对 `entry_vls` 高位作显式断言。独立执行全部 53 条去重后的 `Inv` 语句，确认 `rab.commitSize=256`、`group[0].uops=128`、`perf0.event[0]=2` 三个独立前态都被接受。对第一个前态执行 `st_rab_out_lo`，全零合法输入下 `commitValid_1` 为 C++ `1`、RTL `0`。按 RTL 的 8 位宽度截断投影后，差异仍存在。 [断言生成器](/tmp/xs_rob_full_formal/gen_slices_xs_rob.py:1269) · [失败断言](/tmp/xs_rob_full_formal/slices/st_rab_out_lo/miter_st_rab_out_lo.cpp:2125) |
| 117 组证明日志 | **117/117 通过核验。** 逐份配对解析 `.log` 与 `.tsv`，全部 `VERIFICATION SUCCESSFUL`、`rc=0`、`rem_vcc=1..595`。15,862 条源码断言的行号和标签与日志匹配。哈希匹配的 runner 使用 `--unwind 35`，未禁用展开断言，日志最大迭代为 32，未发现展开违规。 [Runner](/tmp/xs_rob_full_formal/run_shard.sh) · [日志目录](/tmp/xs_rob_full_formal/wave8_res) |
| SHA-256 清单 | **关闭。** 本地 **256/256** 匹配，含 `Rob_io.h` 和 `Rob_ports.h`。远端输入 **275/275** 与本地对应字节匹配，覆盖整个 `out/`、ESBMC、runner、117 个 miter 和 116 个 RTL 切片头。远端输出 **234/234** 匹配，恰好覆盖 117 份 `.log` 和 117 份 `.tsv`，三个分片的输入与输出逐一对应。 [本地清单](/tmp/xs_rob_full_formal/wave8_local_manifest.sha256) · [远端清单目录](/tmp/xs_rob_full_formal/wave8_res) |
| Fast Mode | 两份 `Rob.h` 的 SHA-256 一致，条件预处理指令为 **0**。在工作区外从当前源码重编，回放 **316/316** 通过，共 **1,064,468** 拍。回放结束后单独按 `speed.sh` 五次取最小，实测 **1,036.4 ns/cycle**，未复现 **813.3 ns/cycle**。 [Fast 源码](/tmp/xs_rob_full_formal/ws/Rob.h) · [测速脚本](/tmp/xs_rob_full_formal/ws/speed.sh) |

## 3. 最终独立签字意见

签认 Wave 7 原反例关闭、Wave 8 清单覆盖完整、117 组证明记录一致及 Fast 回放通过。**拒绝签署精确归纳闭环及由此推出的冷启动全时序等价性。** 新反例击穿的是现有 `Inv` 所允许的一步前态，尚未证明该前态从声明的冷零态可达。单实例、二态语义、首拍复位和 51 个端口范围属于已声明的定理边界。状态域缺口仍未闭环，测速数值也未独立复现。

项目目录全程只读，编译和复测产物均放在工作区之外。