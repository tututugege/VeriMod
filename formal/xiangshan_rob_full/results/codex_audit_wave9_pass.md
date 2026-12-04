## 1. 最终复审结论

**PASS with Caveats。** Wave 8 的三个反例均已关闭。对启用全部 bank 的符号初始化器，首拍与归纳步各自的 `Inv` 均与 `Rob::Q` 的逻辑状态生成域一致。这个等式涵盖全部 144 个顶层成员及其逻辑子字段。逐切片关闭 bank 时，初始化器会保留该 bank 的原值，等式因此仅适用于该切片的符号化状态投影。 [符号初始化器](/tmp/xs_rob_full_formal/out/xs_rob_common.h:247)

签署边界为单个 `Rob` 实例，从 `Rob{}` 与 `Rtl_Rob::State::clear()` 的冷零态启动，第 0 拍 `reset=1`，后续每拍 `reset∈{0,1}`，采用 `x→0` 的二态语义。逐名核对 Yosys 顶层输入，全部 51 个外部 `*_robIdx_value` 均施加 `<160`，包括 `valid=0` 时。首拍与一步切片覆盖相同的 303 个输出和 7,410 个 RTL 寄存器，7,410 个寄存器的比较表达式逐项一致。 [首拍 miter](/tmp/xs_rob_full_formal/slices/init0_outs_ctrl/miter_init0_outs_ctrl.cpp:10) · [输入初始化与约束](/tmp/xs_rob_full_formal/out/xs_rob_common.h:1136)

## 2. Wave 8 剩余缺口关闭实测表

| 验收项 | 独立复审结果 |
|---|---|
| `rab.commitSize=256` | 首拍及归纳步 `Inv` 均拒绝，要求 `<256`。 |
| `group[0].uops=128` | 首拍及归纳步 `Inv` 均拒绝，要求 `<128`。 |
| `perf0.event[0]=2` | 首拍及归纳步 `Inv` 均拒绝，事件 0 的上限为 `1`。 |
| 全 144 个 `Rob::Q` 成员 | 展开为 6,029 个逻辑叶字段。分别执行首拍的 59 条和归纳步的 139 条 `inv.*` 源码断言，比对掩码、数值边界、固定值和 walk 联合条件。初跑唯一差异来自审计脚本将 `initialized=true` 错当成掩码字段，独立复测确认两组 `Inv` 均接受 `true`、拒绝 `false`。未发现符号初始化器约束而任一组 `Inv` 遗漏的逻辑位。 |
| 117 组 `.log` / `.tsv` | **117/117** 成功，全部 `rc=0`，`rem_vcc=1–604`，15,954 条源码断言的行号和标签全部匹配。哈希匹配的 runner 使用 `--unwind 35`，展开断言保持启用。日志最大迭代为 32，未发现违规。 [Runner](/tmp/xs_rob_full_formal/run_shard.sh:33) |
| SHA-256 绑定 | 本地 **256/256**，远端输入 **275/275**，远端输出 **234/234**。三个分片的输入与输出逐一对应，覆盖 `out/gen/*`、117 个 miter、116 个 RTL 切片头和全部 117 对结果文件。 [本地清单](/tmp/xs_rob_full_formal/wave9_local_manifest.sha256) · [远端清单与结果](/tmp/xs_rob_full_formal/wave9_res) |

## 3. 最终独立签字意见

**签署上述边界内的冷启动时序等价结论，以及全部 bank 启用时的逻辑状态域等式。** 本次独立执行了反例复测和状态域检查，并对已有求解记录逐份核验、绑定源码。117 个求解任务未重新运行。项目目录全程只读。