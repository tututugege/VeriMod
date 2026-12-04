// Protocol constraint for BOOM CSRFile:
// Rocket/BOOM CSRFile.sv uses Espresso PLA minimization on io_rw_addr, treating
// unimplemented CSR addresses (which io_decode_*_read_illegal / write_illegal trap)
// as don't-cares (e.g., 0x181..0x1ff alias satp 0x180, 0x3a1 aliases pmpcfg0 0x3a0).
// Note: io_decode_0_inst and io_decode_1_inst remain 100% unconstrained over all 4096 CSRs.
{
  const unsigned a = in.io_rw_addr;
  const bool is_pla_hole =
      (a == 0x000u) ||
      (a >= 0x101u && a <= 0x103u) ||
      (a == 0x107u) ||
      (a >= 0x108u && a <= 0x10fu && a != 0x10au) ||
      (a >= 0x145u && a <= 0x147u) ||
      (a >= 0x181u && a <= 0x1ffu) ||
      (a == 0x307u) ||
      (a >= 0x308u && a <= 0x30fu && a != 0x30au) ||
      (a == 0x321u) ||
      (a == 0x322u) ||
      (a >= 0x345u && a <= 0x347u) ||
      (a == 0x3a1u) ||
      (a == 0x7b3u) ||
      (a >= 0x7c0u && a <= 0x7ffu && a != 0x7c1u) ||
      (a == 0xb01u) ||
      (a == 0xc01u);
  __ESBMC_assume(!is_pla_hole);
  // RTL's own hardware assertion (CSRFile.sv:452,544): at most one of
  // {insn_ret, insn_call, insn_break, io_exception} is active, and io_exception
  // does not simultaneously commit a CSR write (io_rw_cmd >= 5).
  const bool sys_insn = (in.io_rw_cmd == 4u);
  const bool is_ret_a = (a & 0xc00u) == 0x400u || (a & 0xdfcu) == 0x100u;
  const unsigned ev_cnt = (unsigned)(sys_insn && is_ret_a) +
                          (unsigned)(sys_insn && a == 0u) +
                          (unsigned)(sys_insn && a == 1u) +
                          (unsigned)(in.io_exception != 0u);
  __ESBMC_assume(ev_cnt < 2u);
  __ESBMC_assume(!(in.io_exception != 0u && in.io_rw_cmd >= 5u));
}
