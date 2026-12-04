// Architectural input assumptions for RSD ActiveList (execState / fflagsState RAMs).
// Derived directly from RTL assertion in Primitives/RAM.sv:536 (XOR_DistributedMultiPortRAM):
//   assert(!(we[i] && we[j] && wa[i] == wa[j] && i != j))
// In ActiveList.sv:387-400, execState has 8 write ports: [pushTail_0, pushTail_1, we0..we5].
// Distinct active write ports never write the same ActiveList entry in the same cycle.
if (!in.port_rst) {
  using WD = ActiveList_io::port_intWriteData_t;
  const uint8_t tail0 = model.q.tailPtr;
  const uint8_t tail1 = (uint8_t)((model.q.tailPtr + (in.port_pushTail_0 ? 1u : 0u)) % rsd_cfg::ACTIVE_LIST_ENTRY_NUM);
  const bool we[8] = {
    in.port_pushTail_0 != 0,
    in.port_pushTail_1 != 0,
    in.port_intWrite_0 != 0,
    in.port_intWrite_1 != 0,
    in.port_complexWrite != 0,
    in.port_memWrite_0 != 0,
    in.port_memWrite_1 != 0,
    in.port_fpWrite != 0,
  };
  const uint8_t wa[8] = {
    tail0,
    tail1,
    WD::ptr(in.port_intWriteData_0),
    WD::ptr(in.port_intWriteData_1),
    WD::ptr(in.port_complexWriteData_0),
    WD::ptr(in.port_memWriteData_0),
    WD::ptr(in.port_memWriteData_1),
    WD::ptr(in.port_fpWriteData_0),
  };
  for (int i = 0; i < 8; ++i)
    for (int j = i + 1; j < 8; ++j)
      FORMAL_ASSUME(!(we[i] && we[j] && wa[i] == wa[j]));
}
