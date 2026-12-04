// Architectural input assumption for RSD IssueQueue payload RAMs.
// Derived directly from RTL assertion in Primitives/RAM.sv:536 (XOR_DistributedMultiPortRAM):
//   assert(!(we[i] && we[j] && wa[i] == wa[j] && i != j))
// The two dispatch write ports never write to the same IssueQueue entry in the same cycle.
FORMAL_ASSUME(!(in.port_write_0 && in.port_write_1 && in.port_writePtr_0 == in.port_writePtr_1));
