// Architectural input assumptions for RSD RegisterFile.
// Derived directly from RTL assertion in Primitives/RAM.sv:536 (XOR_DistributedMultiPortRAM):
//   assert(!(we[i] && we[j] && wa[i] == wa[j] && i != j))
// Distinct write ports targeting the same RAM bank (phyReg or phyFPReg) never write
// the same physical register in the same cycle.
if (!in.port_rst) {
  const bool int_we[6] = {
    in.port_intDstRegWE_0 != 0 && !RegisterFile_io::port_intDstRegNum_t::isFP(in.port_intDstRegNum_0),
    in.port_intDstRegWE_1 != 0 && !RegisterFile_io::port_intDstRegNum_t::isFP(in.port_intDstRegNum_1),
    in.port_complexDstRegWE != 0 && !RegisterFile_io::port_complexDstRegNum_t::isFP(in.port_complexDstRegNum_0),
    in.port_memDstRegWE_0 != 0 && !RegisterFile_io::port_memDstRegNum_t::isFP(in.port_memDstRegNum_0),
    in.port_memDstRegWE_1 != 0 && !RegisterFile_io::port_memDstRegNum_t::isFP(in.port_memDstRegNum_1),
    in.port_fpDstRegWE != 0 && !RegisterFile_io::port_fpDstRegNum_t::isFP(in.port_fpDstRegNum_0),
  };
  const uint8_t int_wa[6] = {
    RegisterFile_io::port_intDstRegNum_t::regNum(in.port_intDstRegNum_0),
    RegisterFile_io::port_intDstRegNum_t::regNum(in.port_intDstRegNum_1),
    RegisterFile_io::port_complexDstRegNum_t::regNum(in.port_complexDstRegNum_0),
    RegisterFile_io::port_memDstRegNum_t::regNum(in.port_memDstRegNum_0),
    RegisterFile_io::port_memDstRegNum_t::regNum(in.port_memDstRegNum_1),
    RegisterFile_io::port_fpDstRegNum_t::regNum(in.port_fpDstRegNum_0),
  };
  for (int i = 0; i < 6; ++i)
    for (int j = i + 1; j < 6; ++j)
      FORMAL_ASSUME(!(int_we[i] && int_we[j] && int_wa[i] == int_wa[j]));

  const bool fp_we[3] = {
    in.port_fpDstRegWE != 0 && RegisterFile_io::port_fpDstRegNum_t::isFP(in.port_fpDstRegNum_0) != 0,
    in.port_memDstRegWE_0 != 0 && RegisterFile_io::port_memDstRegNum_t::isFP(in.port_memDstRegNum_0) != 0,
    in.port_memDstRegWE_1 != 0 && RegisterFile_io::port_memDstRegNum_t::isFP(in.port_memDstRegNum_1) != 0,
  };
  const uint8_t fp_wa[3] = {
    RegisterFile_io::port_fpDstRegNum_t::regNum(in.port_fpDstRegNum_0),
    RegisterFile_io::port_memDstRegNum_t::regNum(in.port_memDstRegNum_0),
    RegisterFile_io::port_memDstRegNum_t::regNum(in.port_memDstRegNum_1),
  };
  for (int i = 0; i < 3; ++i)
    for (int j = i + 1; j < 3; ++j)
      FORMAL_ASSUME(!(fp_we[i] && fp_we[j] && fp_wa[i] == fp_wa[j]));
}
