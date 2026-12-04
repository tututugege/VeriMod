// Architectural input assumption for RSD DestinationRAM.
// Derived directly from RTL assertion in Primitives/RAM.sv:536 (XOR_DistributedMultiPortRAM):
//   assert(!(we[i] && we[j] && wa[i] == wa[j] && i != j))
// Two dispatch lanes never write to the same IssueQueue entry in the same cycle.
if (!in.port_rst) {
  FORMAL_ASSUME(!(in.port_write_0 && in.port_write_1 && in.port_writePtr_0 == in.port_writePtr_1));
}
