// Architectural input assumptions for RSD WakeupLogic (ReadyBitTable).
// Derived directly from RTL assertion in Primitives/RAM.sv:536 (XOR_DistributedMultiPortRAM):
//   assert(!(we[i] && we[j] && wa[i] == wa[j] && i != j))
// Distinct wakeup and dispatch write ports never write the same ReadyBitTable entry
// in the same cycle.
if (!in.port_rst) {
  using DstTag = WakeupLogic_io::port_writeDstTag_t;
  const bool we[8] = {
    in.port_wakeup_0 != 0 && DstTag::regTag_valid(in.port_wakeupDstTag_0) != 0,
    in.port_wakeup_1 != 0 && DstTag::regTag_valid(in.port_wakeupDstTag_1) != 0,
    in.port_wakeup_2 != 0 && DstTag::regTag_valid(in.port_wakeupDstTag_2) != 0,
    in.port_wakeup_3 != 0 && DstTag::regTag_valid(in.port_wakeupDstTag_3) != 0,
    in.port_wakeup_4 != 0 && DstTag::regTag_valid(in.port_wakeupDstTag_4) != 0,
    in.port_wakeup_5 != 0 && DstTag::regTag_valid(in.port_wakeupDstTag_5) != 0,
    in.port_write_0 != 0 && DstTag::regTag_valid(in.port_writeDstTag_0) != 0,
    in.port_write_1 != 0 && DstTag::regTag_valid(in.port_writeDstTag_1) != 0,
  };
  const uint8_t wa[8] = {
    DstTag::regTag_num(in.port_wakeupDstTag_0),
    DstTag::regTag_num(in.port_wakeupDstTag_1),
    DstTag::regTag_num(in.port_wakeupDstTag_2),
    DstTag::regTag_num(in.port_wakeupDstTag_3),
    DstTag::regTag_num(in.port_wakeupDstTag_4),
    DstTag::regTag_num(in.port_wakeupDstTag_5),
    DstTag::regTag_num(in.port_writeDstTag_0),
    DstTag::regTag_num(in.port_writeDstTag_1),
  };
  for (int i = 0; i < 8; ++i)
    for (int j = i + 1; j < 8; ++j)
      FORMAL_ASSUME(!(we[i] && we[j] && wa[i] == wa[j]));
}
