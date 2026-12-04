// 1-Cycle Inductive SEC State Map for BOOM ALUExeUnit_1 (control + ALU + Mul/IntToFP pipelines + exact 12-entry BranchKillableQueue).
// Arithmetic kernels (64x64->128 unsigned mul, INToRecFN f32/f64) are abstracted via sound Ackermannized UFs.
#ifndef FORMAL_ASSUME
#define FORMAL_ASSUME(x) __ESBMC_assume(x)
#endif
#ifndef FORMAL_ASSERT
#define FORMAL_ASSERT(x) __ESBMC_assert((x), #x)
#endif

static inline bool alu1_in_queue(unsigned k, unsigned enq, unsigned deq, bool maybe_full) {
  if (enq == deq) return maybe_full;
  if (enq > deq) return k >= deq && k < enq;
  return k >= deq || k < enq;
}

static inline rtlc::u128 alu1_pack_ram(const ALUExeUnit_1::Q::FpQueueEntry& e) {
  rtlc::u128 v = 0;
  v |= (rtlc::u128)(e.value.flags & 0x1fu);
  v |= (rtlc::u128)(e.uop.rob_idx & 0x3fu) << 5;
  v |= (rtlc::u128)1u << 11;  // fflags_valid is always 1 for enqueued entries (since do_enq => ifpu_valid[1] => ifpu_pipe_valid[1])
  // bit 12: predicated is always 0
  v |= (e.value.data & rtlc::mask128(65)) << 13;
  return v;
}

static inline rtlc::u128 alu1_nondet_u65() {
  rtlc::u128 lo = nondet_ullong();
  rtlc::u128 hi = nondet_uchar() & 1u;
  return lo | (hi << 64);
}

static inline rtlc::u128 alu1_nondet_u78() {
  rtlc::u128 lo = nondet_ullong();
  rtlc::u128 hi = nondet_ushort() & 0x3fffu;
  return lo | (hi << 64);
}

static inline ALUExeUnit_1::Q::IntResult alu1_nondet_int() {
  ALUExeUnit_1::Q::IntResult r{};
  r.data = nondet_ullong();
  r.br_mask = nondet_ushort() & 0xfffu;
  r.rob_idx = nondet_uchar() & 0x3fu;
  r.pdst = nondet_uchar() & 0x7fu;
  r.dst_rtype = nondet_uchar() & 3u;
  r.bypassable = (nondet_uchar() & 1u) != 0;
  r.is_amo = (nondet_uchar() & 1u) != 0;
  r.uses_stq = (nondet_uchar() & 1u) != 0;
  return r;
}

static inline ALUExeUnit_1::Q::FpUop alu1_nondet_fpuop() {
  ALUExeUnit_1::Q::FpUop u{};
  u.br_mask = nondet_ushort() & 0xfffu;
  u.uopc = nondet_uchar() & 0x7fu;
  u.rob_idx = nondet_uchar() & 0x3fu;
  u.pdst = nondet_uchar() & 0x7fu;
  u.stq_idx = nondet_uchar() & 0xfu;
  u.dst_rtype = nondet_uchar() & 3u;
  u.fp_val = (nondet_uchar() & 1u) != 0;
  u.is_amo = (nondet_uchar() & 1u) != 0;
  u.uses_stq = (nondet_uchar() & 1u) != 0;
  return u;
}

static inline void formal_nondet_state(ALUExeUnit_1::Q& mq) {
  for (unsigned i = 0; i < 3; ++i) {
    mq.alu.v[i] = alu1_nondet_int();
    mq.imul.v[i] = alu1_nondet_int();
    mq.imul_data.v[i] = nondet_ullong();
  }
  for (unsigned i = 0; i < 2; ++i) {
    mq.ifpu.v[i] = alu1_nondet_fpuop();
  }
  mq.alu_valid = nondet_uchar() & 7u;
  mq.alu_bypass_valid = nondet_uchar() & 3u;
  mq.imul_valid = nondet_uchar() & 7u;
  mq.imul_pipe_valid = nondet_uchar() & 3u;
  mq.ifpu_pipe_valid = nondet_uchar() & 3u;
  // Inductive invariant: ifpu_valid is always a subset of ifpu_pipe_valid
  mq.ifpu_valid = (nondet_uchar() & 3u) & mq.ifpu_pipe_valid;

  mq.imul_in1 = nondet_ullong();
  mq.imul_in2 = nondet_ullong();
  mq.imul_fn = nondet_uchar() & 0x1fu;
  mq.imul_dw = (nondet_uchar() & 1u) != 0;

  mq.ifpu_in1 = nondet_ullong();
  // Inductive invariant: ifpu_uopc is 0 (reset) or one of the 4 fromInt micro-ops (SVA IntToFPUnit.sv:479)
  unsigned sel = nondet_uchar() & 7u;
  mq.ifpu_uopc = (sel == 0) ? 0u : (sel == 1) ? 68u : (sel == 2) ? 69u : (sel == 3) ? 76u : 77u;
  mq.ifpu_rm = nondet_uchar() & 7u;
  mq.ifpu_typ = nondet_uchar() & 3u;
  mq.ifpu_result.data = alu1_nondet_u65();
  mq.ifpu_result.flags = nondet_uchar() & 0x1fu;
  mq.out_double = (nondet_uchar() & 1u) != 0;

  for (unsigned i = 0; i < 12; ++i) {
    ALUExeUnit_1::Q::FpQueueEntry e{};
    e.uop = alu1_nondet_fpuop();
    e.value.data = alu1_nondet_u65();
    e.value.flags = nondet_uchar() & 0x1fu;
    mq.queue.set(i, e);
  }
  mq.valids = nondet_ushort() & 0xfffu;
  unsigned ep = nondet_uchar() & 0xfu;
  unsigned dp = nondet_uchar() & 0xfu;
  FORMAL_ASSUME(ep < 12u && dp < 12u);
  mq.enq_ptr = ep;
  mq.deq_ptr = dp;
  mq.maybe_full = (nondet_uchar() & 1u) != 0;
}

static inline void formal_map_to_rtl(const ALUExeUnit_1::Q& m, Rtl_ALUExeUnit_1::State& rq) {
  auto ctrl = ALUExeUnit_1::fp_control(m.ifpu_uopc);
  rtlc::u128 ifpu_out_data = m.out_double
    ? (m.ifpu_result.data & rtlc::mask128(65))
    : ((alu1_nondet_u65() & ~rtlc::mask128(33)) | (m.ifpu_result.data & rtlc::mask128(33)));

  rq = Rtl_ALUExeUnit_1::State{
    /* reg_ALUUnit_r_data_0..2 */
    m.alu.v[0].data, m.alu.v[1].data, m.alu.v[2].data,
    /* reg_ALUUnit_r_uops_0 */
    m.alu.v[0].br_mask, (rtlc::u64)m.alu.v[0].bypassable, m.alu.v[0].dst_rtype,
    (rtlc::u64)m.alu.v[0].is_amo, m.alu.v[0].pdst, m.alu.v[0].rob_idx, (rtlc::u64)m.alu.v[0].uses_stq,
    /* reg_ALUUnit_r_uops_1 */
    m.alu.v[1].br_mask, (rtlc::u64)m.alu.v[1].bypassable, m.alu.v[1].dst_rtype,
    (rtlc::u64)m.alu.v[1].is_amo, m.alu.v[1].pdst, m.alu.v[1].rob_idx, (rtlc::u64)m.alu.v[1].uses_stq,
    /* reg_ALUUnit_r_uops_2 */
    m.alu.v[2].br_mask, (rtlc::u64)m.alu.v[2].bypassable, m.alu.v[2].dst_rtype,
    (rtlc::u64)m.alu.v[2].is_amo, m.alu.v[2].pdst, m.alu.v[2].rob_idx, (rtlc::u64)m.alu.v[2].uses_stq,
    /* reg_ALUUnit_r_val_0..1, r_valids_0..2 */
    (m.alu_bypass_valid >> 0) & 1u, (m.alu_bypass_valid >> 1) & 1u,
    (m.alu_valid >> 0) & 1u, (m.alu_valid >> 1) & 1u, (m.alu_valid >> 2) & 1u,
    /* reg_IntToFPUnit_ifpu_* */
    m.ifpu_in1, m.ifpu_rm, m.ifpu_typ, (rtlc::u64)ctrl.in_double, (rtlc::u64)ctrl.wflags,
    (m.ifpu_pipe_valid >> 0) & 1u,
    ifpu_out_data, m.ifpu_result.flags, (m.ifpu_pipe_valid >> 1) & 1u,
    /* reg_IntToFPUnit_out_double_* */
    (rtlc::u64)ctrl.out_double, (rtlc::u64)m.out_double, (m.ifpu_pipe_valid >> 0) & 1u,
    /* reg_IntToFPUnit_r_uops_0 */
    m.ifpu.v[0].br_mask, m.ifpu.v[0].dst_rtype, (rtlc::u64)m.ifpu.v[0].fp_val, (rtlc::u64)m.ifpu.v[0].is_amo,
    m.ifpu.v[0].pdst, m.ifpu.v[0].rob_idx, m.ifpu.v[0].stq_idx, m.ifpu.v[0].uopc, (rtlc::u64)m.ifpu.v[0].uses_stq,
    /* reg_IntToFPUnit_r_uops_1 */
    m.ifpu.v[1].br_mask, m.ifpu.v[1].dst_rtype, (rtlc::u64)m.ifpu.v[1].fp_val, (rtlc::u64)m.ifpu.v[1].is_amo,
    m.ifpu.v[1].pdst, m.ifpu.v[1].rob_idx, m.ifpu.v[1].stq_idx, m.ifpu.v[1].uopc, (rtlc::u64)m.ifpu.v[1].uses_stq,
    /* reg_IntToFPUnit_r_valids_0..1 */
    (m.ifpu_valid >> 0) & 1u, (m.ifpu_valid >> 1) & 1u,
    /* reg_PipelinedMulUnit_imul_* */
    (rtlc::u64)m.imul_dw, m.imul_fn, m.imul_in1, m.imul_in2,
    (m.imul_pipe_valid >> 0) & 1u,
    m.imul_data.v[1], m.imul_data.v[2],
    (m.imul_pipe_valid >> 1) & 1u,
    /* reg_PipelinedMulUnit_r_uops_0 */
    m.imul.v[0].br_mask, (rtlc::u64)m.imul.v[0].bypassable, m.imul.v[0].dst_rtype,
    (rtlc::u64)m.imul.v[0].is_amo, m.imul.v[0].pdst, m.imul.v[0].rob_idx, (rtlc::u64)m.imul.v[0].uses_stq,
    /* reg_PipelinedMulUnit_r_uops_1 */
    m.imul.v[1].br_mask, (rtlc::u64)m.imul.v[1].bypassable, m.imul.v[1].dst_rtype,
    (rtlc::u64)m.imul.v[1].is_amo, m.imul.v[1].pdst, m.imul.v[1].rob_idx, (rtlc::u64)m.imul.v[1].uses_stq,
    /* reg_PipelinedMulUnit_r_uops_2 */
    m.imul.v[2].br_mask, (rtlc::u64)m.imul.v[2].bypassable, m.imul.v[2].dst_rtype,
    (rtlc::u64)m.imul.v[2].is_amo, m.imul.v[2].pdst, m.imul.v[2].rob_idx, (rtlc::u64)m.imul.v[2].uses_stq,
    /* reg_PipelinedMulUnit_r_valids_0..2 */
    (m.imul_valid >> 0) & 1u, (m.imul_valid >> 1) & 1u, (m.imul_valid >> 2) & 1u,
    /* reg_queue_deq_ptr_value, enq_ptr_value, maybe_full */
    m.deq_ptr, m.enq_ptr, (rtlc::u64)m.maybe_full,
    /* reg_queue_uops_0, 10, 11, 1, 2, 3, 4, 5, 6, 7, 8, 9 (alphabetical order in State!) */
    m.queue.get_c<0>().uop.br_mask, m.queue.get_c<0>().uop.dst_rtype, (rtlc::u64)m.queue.get_c<0>().uop.fp_val, (rtlc::u64)m.queue.get_c<0>().uop.is_amo,
    m.queue.get_c<0>().uop.pdst, m.queue.get_c<0>().uop.rob_idx, m.queue.get_c<0>().uop.stq_idx, m.queue.get_c<0>().uop.uopc, (rtlc::u64)m.queue.get_c<0>().uop.uses_stq,
    m.queue.get_c<10>().uop.br_mask, m.queue.get_c<10>().uop.dst_rtype, (rtlc::u64)m.queue.get_c<10>().uop.fp_val, (rtlc::u64)m.queue.get_c<10>().uop.is_amo,
    m.queue.get_c<10>().uop.pdst, m.queue.get_c<10>().uop.rob_idx, m.queue.get_c<10>().uop.stq_idx, m.queue.get_c<10>().uop.uopc, (rtlc::u64)m.queue.get_c<10>().uop.uses_stq,
    m.queue.get_c<11>().uop.br_mask, m.queue.get_c<11>().uop.dst_rtype, (rtlc::u64)m.queue.get_c<11>().uop.fp_val, (rtlc::u64)m.queue.get_c<11>().uop.is_amo,
    m.queue.get_c<11>().uop.pdst, m.queue.get_c<11>().uop.rob_idx, m.queue.get_c<11>().uop.stq_idx, m.queue.get_c<11>().uop.uopc, (rtlc::u64)m.queue.get_c<11>().uop.uses_stq,
    m.queue.get_c<1>().uop.br_mask, m.queue.get_c<1>().uop.dst_rtype, (rtlc::u64)m.queue.get_c<1>().uop.fp_val, (rtlc::u64)m.queue.get_c<1>().uop.is_amo,
    m.queue.get_c<1>().uop.pdst, m.queue.get_c<1>().uop.rob_idx, m.queue.get_c<1>().uop.stq_idx, m.queue.get_c<1>().uop.uopc, (rtlc::u64)m.queue.get_c<1>().uop.uses_stq,
    m.queue.get_c<2>().uop.br_mask, m.queue.get_c<2>().uop.dst_rtype, (rtlc::u64)m.queue.get_c<2>().uop.fp_val, (rtlc::u64)m.queue.get_c<2>().uop.is_amo,
    m.queue.get_c<2>().uop.pdst, m.queue.get_c<2>().uop.rob_idx, m.queue.get_c<2>().uop.stq_idx, m.queue.get_c<2>().uop.uopc, (rtlc::u64)m.queue.get_c<2>().uop.uses_stq,
    m.queue.get_c<3>().uop.br_mask, m.queue.get_c<3>().uop.dst_rtype, (rtlc::u64)m.queue.get_c<3>().uop.fp_val, (rtlc::u64)m.queue.get_c<3>().uop.is_amo,
    m.queue.get_c<3>().uop.pdst, m.queue.get_c<3>().uop.rob_idx, m.queue.get_c<3>().uop.stq_idx, m.queue.get_c<3>().uop.uopc, (rtlc::u64)m.queue.get_c<3>().uop.uses_stq,
    m.queue.get_c<4>().uop.br_mask, m.queue.get_c<4>().uop.dst_rtype, (rtlc::u64)m.queue.get_c<4>().uop.fp_val, (rtlc::u64)m.queue.get_c<4>().uop.is_amo,
    m.queue.get_c<4>().uop.pdst, m.queue.get_c<4>().uop.rob_idx, m.queue.get_c<4>().uop.stq_idx, m.queue.get_c<4>().uop.uopc, (rtlc::u64)m.queue.get_c<4>().uop.uses_stq,
    m.queue.get_c<5>().uop.br_mask, m.queue.get_c<5>().uop.dst_rtype, (rtlc::u64)m.queue.get_c<5>().uop.fp_val, (rtlc::u64)m.queue.get_c<5>().uop.is_amo,
    m.queue.get_c<5>().uop.pdst, m.queue.get_c<5>().uop.rob_idx, m.queue.get_c<5>().uop.stq_idx, m.queue.get_c<5>().uop.uopc, (rtlc::u64)m.queue.get_c<5>().uop.uses_stq,
    m.queue.get_c<6>().uop.br_mask, m.queue.get_c<6>().uop.dst_rtype, (rtlc::u64)m.queue.get_c<6>().uop.fp_val, (rtlc::u64)m.queue.get_c<6>().uop.is_amo,
    m.queue.get_c<6>().uop.pdst, m.queue.get_c<6>().uop.rob_idx, m.queue.get_c<6>().uop.stq_idx, m.queue.get_c<6>().uop.uopc, (rtlc::u64)m.queue.get_c<6>().uop.uses_stq,
    m.queue.get_c<7>().uop.br_mask, m.queue.get_c<7>().uop.dst_rtype, (rtlc::u64)m.queue.get_c<7>().uop.fp_val, (rtlc::u64)m.queue.get_c<7>().uop.is_amo,
    m.queue.get_c<7>().uop.pdst, m.queue.get_c<7>().uop.rob_idx, m.queue.get_c<7>().uop.stq_idx, m.queue.get_c<7>().uop.uopc, (rtlc::u64)m.queue.get_c<7>().uop.uses_stq,
    m.queue.get_c<8>().uop.br_mask, m.queue.get_c<8>().uop.dst_rtype, (rtlc::u64)m.queue.get_c<8>().uop.fp_val, (rtlc::u64)m.queue.get_c<8>().uop.is_amo,
    m.queue.get_c<8>().uop.pdst, m.queue.get_c<8>().uop.rob_idx, m.queue.get_c<8>().uop.stq_idx, m.queue.get_c<8>().uop.uopc, (rtlc::u64)m.queue.get_c<8>().uop.uses_stq,
    m.queue.get_c<9>().uop.br_mask, m.queue.get_c<9>().uop.dst_rtype, (rtlc::u64)m.queue.get_c<9>().uop.fp_val, (rtlc::u64)m.queue.get_c<9>().uop.is_amo,
    m.queue.get_c<9>().uop.pdst, m.queue.get_c<9>().uop.rob_idx, m.queue.get_c<9>().uop.stq_idx, m.queue.get_c<9>().uop.uopc, (rtlc::u64)m.queue.get_c<9>().uop.uses_stq,
    /* reg_queue_valids_0, 1, 10, 11, 2, 3, 4, 5, 6, 7, 8, 9 */
    (m.valids >> 0) & 1u, (m.valids >> 1) & 1u, (m.valids >> 10) & 1u, (m.valids >> 11) & 1u,
    (m.valids >> 2) & 1u, (m.valids >> 3) & 1u, (m.valids >> 4) & 1u, (m.valids >> 5) & 1u,
    (m.valids >> 6) & 1u, (m.valids >> 7) & 1u, (m.valids >> 8) & 1u, (m.valids >> 9) & 1u,
    /* mem0[12] */
    {
      alu1_in_queue(0, m.enq_ptr, m.deq_ptr, m.maybe_full) ? alu1_pack_ram(m.queue.get_c<0>()) : alu1_nondet_u78(),
      alu1_in_queue(1, m.enq_ptr, m.deq_ptr, m.maybe_full) ? alu1_pack_ram(m.queue.get_c<1>()) : alu1_nondet_u78(),
      alu1_in_queue(2, m.enq_ptr, m.deq_ptr, m.maybe_full) ? alu1_pack_ram(m.queue.get_c<2>()) : alu1_nondet_u78(),
      alu1_in_queue(3, m.enq_ptr, m.deq_ptr, m.maybe_full) ? alu1_pack_ram(m.queue.get_c<3>()) : alu1_nondet_u78(),
      alu1_in_queue(4, m.enq_ptr, m.deq_ptr, m.maybe_full) ? alu1_pack_ram(m.queue.get_c<4>()) : alu1_nondet_u78(),
      alu1_in_queue(5, m.enq_ptr, m.deq_ptr, m.maybe_full) ? alu1_pack_ram(m.queue.get_c<5>()) : alu1_nondet_u78(),
      alu1_in_queue(6, m.enq_ptr, m.deq_ptr, m.maybe_full) ? alu1_pack_ram(m.queue.get_c<6>()) : alu1_nondet_u78(),
      alu1_in_queue(7, m.enq_ptr, m.deq_ptr, m.maybe_full) ? alu1_pack_ram(m.queue.get_c<7>()) : alu1_nondet_u78(),
      alu1_in_queue(8, m.enq_ptr, m.deq_ptr, m.maybe_full) ? alu1_pack_ram(m.queue.get_c<8>()) : alu1_nondet_u78(),
      alu1_in_queue(9, m.enq_ptr, m.deq_ptr, m.maybe_full) ? alu1_pack_ram(m.queue.get_c<9>()) : alu1_nondet_u78(),
      alu1_in_queue(10, m.enq_ptr, m.deq_ptr, m.maybe_full) ? alu1_pack_ram(m.queue.get_c<10>()) : alu1_nondet_u78(),
      alu1_in_queue(11, m.enq_ptr, m.deq_ptr, m.maybe_full) ? alu1_pack_ram(m.queue.get_c<11>()) : alu1_nondet_u78(),
    },
    /* mem0_rd0: memory_dff synchronous read port holding mem0[deq_ptr] */
    !(m.enq_ptr == m.deq_ptr && !m.maybe_full) ? alu1_pack_ram(m.queue.get(m.deq_ptr)) : alu1_nondet_u78()
  };
}

static inline void formal_assert_state_equiv(const Rtl_ALUExeUnit_1::State& rq, const ALUExeUnit_1::Q& m) {
#ifndef STATE_SLICE
#define STATE_SLICE -1
#endif
  // Slice 0: ALU + PipelinedMul pipeline registers
  if (STATE_SLICE < 0 || STATE_SLICE == 0) {
    FORMAL_ASSERT(rq.reg_ALUUnit_r_data_0 == m.alu.v[0].data);
    FORMAL_ASSERT(rq.reg_ALUUnit_r_data_1 == m.alu.v[1].data);
    FORMAL_ASSERT(rq.reg_ALUUnit_r_data_2 == m.alu.v[2].data);
#define CHK_ALU(k) \
    FORMAL_ASSERT(rq.reg_ALUUnit_r_uops_##k##_br_mask == m.alu.v[k].br_mask); \
    FORMAL_ASSERT(rq.reg_ALUUnit_r_uops_##k##_bypassable == (rtlc::u64)m.alu.v[k].bypassable); \
    FORMAL_ASSERT(rq.reg_ALUUnit_r_uops_##k##_dst_rtype == m.alu.v[k].dst_rtype); \
    FORMAL_ASSERT(rq.reg_ALUUnit_r_uops_##k##_is_amo == (rtlc::u64)m.alu.v[k].is_amo); \
    FORMAL_ASSERT(rq.reg_ALUUnit_r_uops_##k##_pdst == m.alu.v[k].pdst); \
    FORMAL_ASSERT(rq.reg_ALUUnit_r_uops_##k##_rob_idx == m.alu.v[k].rob_idx); \
    FORMAL_ASSERT(rq.reg_ALUUnit_r_uops_##k##_uses_stq == (rtlc::u64)m.alu.v[k].uses_stq);
    CHK_ALU(0) CHK_ALU(1) CHK_ALU(2)
#undef CHK_ALU
    FORMAL_ASSERT(rq.reg_ALUUnit_r_val_0 == ((m.alu_bypass_valid >> 0) & 1u));
    FORMAL_ASSERT(rq.reg_ALUUnit_r_val_1 == ((m.alu_bypass_valid >> 1) & 1u));
    FORMAL_ASSERT(rq.reg_ALUUnit_r_valids_0 == ((m.alu_valid >> 0) & 1u));
    FORMAL_ASSERT(rq.reg_ALUUnit_r_valids_1 == ((m.alu_valid >> 1) & 1u));
    FORMAL_ASSERT(rq.reg_ALUUnit_r_valids_2 == ((m.alu_valid >> 2) & 1u));

    FORMAL_ASSERT(rq.reg_PipelinedMulUnit_imul_in_pipe_b_dw == (rtlc::u64)m.imul_dw);
    FORMAL_ASSERT(rq.reg_PipelinedMulUnit_imul_in_pipe_b_fn == m.imul_fn);
    FORMAL_ASSERT(rq.reg_PipelinedMulUnit_imul_in_pipe_b_in1 == m.imul_in1);
    FORMAL_ASSERT(rq.reg_PipelinedMulUnit_imul_in_pipe_b_in2 == m.imul_in2);
    FORMAL_ASSERT(rq.reg_PipelinedMulUnit_imul_in_pipe_v == ((m.imul_pipe_valid >> 0) & 1u));
    FORMAL_ASSERT(rq.reg_PipelinedMulUnit_imul_io_resp_bits_data_pipe_b == m.imul_data.v[1]);
    FORMAL_ASSERT(rq.reg_PipelinedMulUnit_imul_io_resp_bits_data_pipe_pipe_b == m.imul_data.v[2]);
    FORMAL_ASSERT(rq.reg_PipelinedMulUnit_imul_io_resp_bits_data_pipe_v == ((m.imul_pipe_valid >> 1) & 1u));
#define CHK_MUL(k) \
    FORMAL_ASSERT(rq.reg_PipelinedMulUnit_r_uops_##k##_br_mask == m.imul.v[k].br_mask); \
    FORMAL_ASSERT(rq.reg_PipelinedMulUnit_r_uops_##k##_bypassable == (rtlc::u64)m.imul.v[k].bypassable); \
    FORMAL_ASSERT(rq.reg_PipelinedMulUnit_r_uops_##k##_dst_rtype == m.imul.v[k].dst_rtype); \
    FORMAL_ASSERT(rq.reg_PipelinedMulUnit_r_uops_##k##_is_amo == (rtlc::u64)m.imul.v[k].is_amo); \
    FORMAL_ASSERT(rq.reg_PipelinedMulUnit_r_uops_##k##_pdst == m.imul.v[k].pdst); \
    FORMAL_ASSERT(rq.reg_PipelinedMulUnit_r_uops_##k##_rob_idx == m.imul.v[k].rob_idx); \
    FORMAL_ASSERT(rq.reg_PipelinedMulUnit_r_uops_##k##_uses_stq == (rtlc::u64)m.imul.v[k].uses_stq);
    CHK_MUL(0) CHK_MUL(1) CHK_MUL(2)
#undef CHK_MUL
    FORMAL_ASSERT(rq.reg_PipelinedMulUnit_r_valids_0 == ((m.imul_valid >> 0) & 1u));
    FORMAL_ASSERT(rq.reg_PipelinedMulUnit_r_valids_1 == ((m.imul_valid >> 1) & 1u));
    FORMAL_ASSERT(rq.reg_PipelinedMulUnit_r_valids_2 == ((m.imul_valid >> 2) & 1u));
  }
  // Slice 1: IntToFP pipeline registers + invariants
  if (STATE_SLICE < 0 || STATE_SLICE == 1) {
    FORMAL_ASSERT((m.ifpu_valid & ~m.ifpu_pipe_valid) == 0u);
    FORMAL_ASSERT(m.ifpu_uopc == 0u || m.ifpu_uopc == 68u || m.ifpu_uopc == 69u || m.ifpu_uopc == 76u || m.ifpu_uopc == 77u);
    auto ctrl = ALUExeUnit_1::fp_control(m.ifpu_uopc);
    FORMAL_ASSERT(rq.reg_IntToFPUnit_ifpu_in_pipe_b_in1 == m.ifpu_in1);
    FORMAL_ASSERT(rq.reg_IntToFPUnit_ifpu_in_pipe_b_rm == m.ifpu_rm);
    FORMAL_ASSERT(rq.reg_IntToFPUnit_ifpu_in_pipe_b_typ == m.ifpu_typ);
    FORMAL_ASSERT(rq.reg_IntToFPUnit_ifpu_in_pipe_b_typeTagIn == (rtlc::u64)ctrl.in_double);
    FORMAL_ASSERT(rq.reg_IntToFPUnit_ifpu_in_pipe_b_wflags == (rtlc::u64)ctrl.wflags);
    FORMAL_ASSERT(rq.reg_IntToFPUnit_ifpu_in_pipe_v == ((m.ifpu_pipe_valid >> 0) & 1u));
    if (m.out_double) {
      FORMAL_ASSERT(rq.reg_IntToFPUnit_ifpu_io_out_pipe_b_data == (m.ifpu_result.data & rtlc::mask128(65)));
    } else {
      FORMAL_ASSERT((rq.reg_IntToFPUnit_ifpu_io_out_pipe_b_data & rtlc::mask128(33)) == (m.ifpu_result.data & rtlc::mask128(33)));
    }
    FORMAL_ASSERT(rq.reg_IntToFPUnit_ifpu_io_out_pipe_b_exc == m.ifpu_result.flags);
    FORMAL_ASSERT(rq.reg_IntToFPUnit_ifpu_io_out_pipe_v == ((m.ifpu_pipe_valid >> 1) & 1u));
    FORMAL_ASSERT(rq.reg_IntToFPUnit_out_double_pipe_b == (rtlc::u64)ctrl.out_double);
    FORMAL_ASSERT(rq.reg_IntToFPUnit_out_double_pipe_pipe_b == (rtlc::u64)m.out_double);
    FORMAL_ASSERT(rq.reg_IntToFPUnit_out_double_pipe_v == ((m.ifpu_pipe_valid >> 0) & 1u));
#define CHK_IFPU(k) \
    FORMAL_ASSERT(rq.reg_IntToFPUnit_r_uops_##k##_br_mask == m.ifpu.v[k].br_mask); \
    FORMAL_ASSERT(rq.reg_IntToFPUnit_r_uops_##k##_dst_rtype == m.ifpu.v[k].dst_rtype); \
    FORMAL_ASSERT(rq.reg_IntToFPUnit_r_uops_##k##_fp_val == (rtlc::u64)m.ifpu.v[k].fp_val); \
    FORMAL_ASSERT(rq.reg_IntToFPUnit_r_uops_##k##_is_amo == (rtlc::u64)m.ifpu.v[k].is_amo); \
    FORMAL_ASSERT(rq.reg_IntToFPUnit_r_uops_##k##_pdst == m.ifpu.v[k].pdst); \
    FORMAL_ASSERT(rq.reg_IntToFPUnit_r_uops_##k##_rob_idx == m.ifpu.v[k].rob_idx); \
    FORMAL_ASSERT(rq.reg_IntToFPUnit_r_uops_##k##_stq_idx == m.ifpu.v[k].stq_idx); \
    FORMAL_ASSERT(rq.reg_IntToFPUnit_r_uops_##k##_uopc == m.ifpu.v[k].uopc); \
    FORMAL_ASSERT(rq.reg_IntToFPUnit_r_uops_##k##_uses_stq == (rtlc::u64)m.ifpu.v[k].uses_stq);
    CHK_IFPU(0) CHK_IFPU(1)
#undef CHK_IFPU
    FORMAL_ASSERT(rq.reg_IntToFPUnit_r_valids_0 == ((m.ifpu_valid >> 0) & 1u));
    FORMAL_ASSERT(rq.reg_IntToFPUnit_r_valids_1 == ((m.ifpu_valid >> 1) & 1u));
  }
  // Slice 2: BranchKillableQueue (pointers, valids, uops[0..11], exact mem0[0..11] active invariant)
  if (STATE_SLICE < 0 || STATE_SLICE == 2) {
    FORMAL_ASSERT(m.enq_ptr < 12u && m.deq_ptr < 12u);
    FORMAL_ASSERT(rq.reg_queue_deq_ptr_value == m.deq_ptr);
    FORMAL_ASSERT(rq.reg_queue_enq_ptr_value == m.enq_ptr);
    FORMAL_ASSERT(rq.reg_queue_maybe_full == (rtlc::u64)m.maybe_full);
#define CHK_Q(k) \
    FORMAL_ASSERT(rq.reg_queue_valids_##k == ((m.valids >> k) & 1u)); \
    FORMAL_ASSERT(rq.reg_queue_uops_##k##_br_mask == m.queue.get_c<k>().uop.br_mask); \
    FORMAL_ASSERT(rq.reg_queue_uops_##k##_dst_rtype == m.queue.get_c<k>().uop.dst_rtype); \
    FORMAL_ASSERT(rq.reg_queue_uops_##k##_fp_val == (rtlc::u64)m.queue.get_c<k>().uop.fp_val); \
    FORMAL_ASSERT(rq.reg_queue_uops_##k##_is_amo == (rtlc::u64)m.queue.get_c<k>().uop.is_amo); \
    FORMAL_ASSERT(rq.reg_queue_uops_##k##_pdst == m.queue.get_c<k>().uop.pdst); \
    FORMAL_ASSERT(rq.reg_queue_uops_##k##_rob_idx == m.queue.get_c<k>().uop.rob_idx); \
    FORMAL_ASSERT(rq.reg_queue_uops_##k##_stq_idx == m.queue.get_c<k>().uop.stq_idx); \
    FORMAL_ASSERT(rq.reg_queue_uops_##k##_uopc == m.queue.get_c<k>().uop.uopc); \
    FORMAL_ASSERT(rq.reg_queue_uops_##k##_uses_stq == (rtlc::u64)m.queue.get_c<k>().uop.uses_stq); \
    if (alu1_in_queue(k, m.enq_ptr, m.deq_ptr, m.maybe_full)) { \
      FORMAL_ASSERT(rq.mem0[k] == alu1_pack_ram(m.queue.get_c<k>())); \
    }
    CHK_Q(0) CHK_Q(1) CHK_Q(2) CHK_Q(3) CHK_Q(4) CHK_Q(5)
    CHK_Q(6) CHK_Q(7) CHK_Q(8) CHK_Q(9) CHK_Q(10) CHK_Q(11)
#undef CHK_Q
    if (!(m.enq_ptr == m.deq_ptr && !m.maybe_full)) {
      FORMAL_ASSERT(rq.mem0_rd0 == alu1_pack_ram(m.queue.get(m.deq_ptr)));
    }
  }
}

static inline void formal_check_state_slice(const ALUExeUnit_1::Q& m, const Rtl_ALUExeUnit_1::State& rq, int s) {
  if (s == 0) {
    FORMAL_ASSERT(rq.reg_ALUUnit_r_data_0 == m.alu.v[0].data);
    FORMAL_ASSERT(rq.reg_ALUUnit_r_data_1 == m.alu.v[1].data);
    FORMAL_ASSERT(rq.reg_ALUUnit_r_data_2 == m.alu.v[2].data);
#define CHK_ALU(k) \
    FORMAL_ASSERT(rq.reg_ALUUnit_r_uops_##k##_br_mask == m.alu.v[k].br_mask); \
    FORMAL_ASSERT(rq.reg_ALUUnit_r_uops_##k##_bypassable == (rtlc::u64)m.alu.v[k].bypassable); \
    FORMAL_ASSERT(rq.reg_ALUUnit_r_uops_##k##_dst_rtype == m.alu.v[k].dst_rtype); \
    FORMAL_ASSERT(rq.reg_ALUUnit_r_uops_##k##_is_amo == (rtlc::u64)m.alu.v[k].is_amo); \
    FORMAL_ASSERT(rq.reg_ALUUnit_r_uops_##k##_pdst == m.alu.v[k].pdst); \
    FORMAL_ASSERT(rq.reg_ALUUnit_r_uops_##k##_rob_idx == m.alu.v[k].rob_idx); \
    FORMAL_ASSERT(rq.reg_ALUUnit_r_uops_##k##_uses_stq == (rtlc::u64)m.alu.v[k].uses_stq);
    CHK_ALU(0) CHK_ALU(1) CHK_ALU(2)
#undef CHK_ALU
    FORMAL_ASSERT(rq.reg_ALUUnit_r_val_0 == ((m.alu_bypass_valid >> 0) & 1u));
    FORMAL_ASSERT(rq.reg_ALUUnit_r_val_1 == ((m.alu_bypass_valid >> 1) & 1u));
    FORMAL_ASSERT(rq.reg_ALUUnit_r_valids_0 == ((m.alu_valid >> 0) & 1u));
    FORMAL_ASSERT(rq.reg_ALUUnit_r_valids_1 == ((m.alu_valid >> 1) & 1u));
    FORMAL_ASSERT(rq.reg_ALUUnit_r_valids_2 == ((m.alu_valid >> 2) & 1u));
    FORMAL_ASSERT(rq.reg_PipelinedMulUnit_imul_in_pipe_b_dw == (rtlc::u64)m.imul_dw);
    FORMAL_ASSERT(rq.reg_PipelinedMulUnit_imul_in_pipe_b_fn == m.imul_fn);
    FORMAL_ASSERT(rq.reg_PipelinedMulUnit_imul_in_pipe_b_in1 == m.imul_in1);
    FORMAL_ASSERT(rq.reg_PipelinedMulUnit_imul_in_pipe_b_in2 == m.imul_in2);
    FORMAL_ASSERT(rq.reg_PipelinedMulUnit_imul_in_pipe_v == ((m.imul_pipe_valid >> 0) & 1u));
    FORMAL_ASSERT(rq.reg_PipelinedMulUnit_imul_io_resp_bits_data_pipe_b == m.imul_data.v[1]);
    FORMAL_ASSERT(rq.reg_PipelinedMulUnit_imul_io_resp_bits_data_pipe_pipe_b == m.imul_data.v[2]);
    FORMAL_ASSERT(rq.reg_PipelinedMulUnit_imul_io_resp_bits_data_pipe_v == ((m.imul_pipe_valid >> 1) & 1u));
#define CHK_MUL(k) \
    FORMAL_ASSERT(rq.reg_PipelinedMulUnit_r_uops_##k##_br_mask == m.imul.v[k].br_mask); \
    FORMAL_ASSERT(rq.reg_PipelinedMulUnit_r_uops_##k##_bypassable == (rtlc::u64)m.imul.v[k].bypassable); \
    FORMAL_ASSERT(rq.reg_PipelinedMulUnit_r_uops_##k##_dst_rtype == m.imul.v[k].dst_rtype); \
    FORMAL_ASSERT(rq.reg_PipelinedMulUnit_r_uops_##k##_is_amo == (rtlc::u64)m.imul.v[k].is_amo); \
    FORMAL_ASSERT(rq.reg_PipelinedMulUnit_r_uops_##k##_pdst == m.imul.v[k].pdst); \
    FORMAL_ASSERT(rq.reg_PipelinedMulUnit_r_uops_##k##_rob_idx == m.imul.v[k].rob_idx); \
    FORMAL_ASSERT(rq.reg_PipelinedMulUnit_r_uops_##k##_uses_stq == (rtlc::u64)m.imul.v[k].uses_stq);
    CHK_MUL(0) CHK_MUL(1) CHK_MUL(2)
#undef CHK_MUL
    FORMAL_ASSERT(rq.reg_PipelinedMulUnit_r_valids_0 == ((m.imul_valid >> 0) & 1u));
    FORMAL_ASSERT(rq.reg_PipelinedMulUnit_r_valids_1 == ((m.imul_valid >> 1) & 1u));
    FORMAL_ASSERT(rq.reg_PipelinedMulUnit_r_valids_2 == ((m.imul_valid >> 2) & 1u));
  } else if (s == 1) {
    FORMAL_ASSERT((m.ifpu_valid & ~m.ifpu_pipe_valid) == 0u);
    FORMAL_ASSERT(m.ifpu_uopc == 0u || m.ifpu_uopc == 68u || m.ifpu_uopc == 69u || m.ifpu_uopc == 76u || m.ifpu_uopc == 77u);
    auto ctrl = ALUExeUnit_1::fp_control(m.ifpu_uopc);
    FORMAL_ASSERT(rq.reg_IntToFPUnit_ifpu_in_pipe_b_in1 == m.ifpu_in1);
    FORMAL_ASSERT(rq.reg_IntToFPUnit_ifpu_in_pipe_b_rm == m.ifpu_rm);
    FORMAL_ASSERT(rq.reg_IntToFPUnit_ifpu_in_pipe_b_typ == m.ifpu_typ);
    FORMAL_ASSERT(rq.reg_IntToFPUnit_ifpu_in_pipe_b_typeTagIn == (rtlc::u64)ctrl.in_double);
    FORMAL_ASSERT(rq.reg_IntToFPUnit_ifpu_in_pipe_b_wflags == (rtlc::u64)ctrl.wflags);
    FORMAL_ASSERT(rq.reg_IntToFPUnit_ifpu_in_pipe_v == ((m.ifpu_pipe_valid >> 0) & 1u));
    if (m.out_double) {
      FORMAL_ASSERT(rq.reg_IntToFPUnit_ifpu_io_out_pipe_b_data == (m.ifpu_result.data & rtlc::mask128(65)));
    } else {
      FORMAL_ASSERT((rq.reg_IntToFPUnit_ifpu_io_out_pipe_b_data & rtlc::mask128(33)) == (m.ifpu_result.data & rtlc::mask128(33)));
    }
    FORMAL_ASSERT(rq.reg_IntToFPUnit_ifpu_io_out_pipe_b_exc == m.ifpu_result.flags);
    FORMAL_ASSERT(rq.reg_IntToFPUnit_ifpu_io_out_pipe_v == ((m.ifpu_pipe_valid >> 1) & 1u));
    FORMAL_ASSERT(rq.reg_IntToFPUnit_out_double_pipe_b == (rtlc::u64)ctrl.out_double);
    FORMAL_ASSERT(rq.reg_IntToFPUnit_out_double_pipe_pipe_b == (rtlc::u64)m.out_double);
    FORMAL_ASSERT(rq.reg_IntToFPUnit_out_double_pipe_v == ((m.ifpu_pipe_valid >> 0) & 1u));
#define CHK_IFPU(k) \
    FORMAL_ASSERT(rq.reg_IntToFPUnit_r_uops_##k##_br_mask == m.ifpu.v[k].br_mask); \
    FORMAL_ASSERT(rq.reg_IntToFPUnit_r_uops_##k##_dst_rtype == m.ifpu.v[k].dst_rtype); \
    FORMAL_ASSERT(rq.reg_IntToFPUnit_r_uops_##k##_fp_val == (rtlc::u64)m.ifpu.v[k].fp_val); \
    FORMAL_ASSERT(rq.reg_IntToFPUnit_r_uops_##k##_is_amo == (rtlc::u64)m.ifpu.v[k].is_amo); \
    FORMAL_ASSERT(rq.reg_IntToFPUnit_r_uops_##k##_pdst == m.ifpu.v[k].pdst); \
    FORMAL_ASSERT(rq.reg_IntToFPUnit_r_uops_##k##_rob_idx == m.ifpu.v[k].rob_idx); \
    FORMAL_ASSERT(rq.reg_IntToFPUnit_r_uops_##k##_stq_idx == m.ifpu.v[k].stq_idx); \
    FORMAL_ASSERT(rq.reg_IntToFPUnit_r_uops_##k##_uopc == m.ifpu.v[k].uopc); \
    FORMAL_ASSERT(rq.reg_IntToFPUnit_r_uops_##k##_uses_stq == (rtlc::u64)m.ifpu.v[k].uses_stq);
    CHK_IFPU(0) CHK_IFPU(1)
#undef CHK_IFPU
    FORMAL_ASSERT(rq.reg_IntToFPUnit_r_valids_0 == ((m.ifpu_valid >> 0) & 1u));
    FORMAL_ASSERT(rq.reg_IntToFPUnit_r_valids_1 == ((m.ifpu_valid >> 1) & 1u));
  } else if (s == 2) {
    FORMAL_ASSERT(m.enq_ptr < 12u && m.deq_ptr < 12u);
    FORMAL_ASSERT(rq.reg_queue_deq_ptr_value == m.deq_ptr);
    FORMAL_ASSERT(rq.reg_queue_enq_ptr_value == m.enq_ptr);
    FORMAL_ASSERT(rq.reg_queue_maybe_full == (rtlc::u64)m.maybe_full);
#define CHK_Q(k) \
    FORMAL_ASSERT(rq.reg_queue_valids_##k == ((m.valids >> k) & 1u)); \
    FORMAL_ASSERT(rq.reg_queue_uops_##k##_br_mask == m.queue.get_c<k>().uop.br_mask); \
    FORMAL_ASSERT(rq.reg_queue_uops_##k##_dst_rtype == m.queue.get_c<k>().uop.dst_rtype); \
    FORMAL_ASSERT(rq.reg_queue_uops_##k##_fp_val == (rtlc::u64)m.queue.get_c<k>().uop.fp_val); \
    FORMAL_ASSERT(rq.reg_queue_uops_##k##_is_amo == (rtlc::u64)m.queue.get_c<k>().uop.is_amo); \
    FORMAL_ASSERT(rq.reg_queue_uops_##k##_pdst == m.queue.get_c<k>().uop.pdst); \
    FORMAL_ASSERT(rq.reg_queue_uops_##k##_rob_idx == m.queue.get_c<k>().uop.rob_idx); \
    FORMAL_ASSERT(rq.reg_queue_uops_##k##_stq_idx == m.queue.get_c<k>().uop.stq_idx); \
    FORMAL_ASSERT(rq.reg_queue_uops_##k##_uopc == m.queue.get_c<k>().uop.uopc); \
    FORMAL_ASSERT(rq.reg_queue_uops_##k##_uses_stq == (rtlc::u64)m.queue.get_c<k>().uop.uses_stq); \
    if (alu1_in_queue(k, m.enq_ptr, m.deq_ptr, m.maybe_full)) { \
      FORMAL_ASSERT(rq.mem0[k] == alu1_pack_ram(m.queue.get_c<k>())); \
    }
    CHK_Q(0) CHK_Q(1) CHK_Q(2) CHK_Q(3) CHK_Q(4) CHK_Q(5)
    CHK_Q(6) CHK_Q(7) CHK_Q(8) CHK_Q(9) CHK_Q(10) CHK_Q(11)
#undef CHK_Q
    if (!(m.enq_ptr == m.deq_ptr && !m.maybe_full)) {
      FORMAL_ASSERT(rq.mem0_rd0 == alu1_pack_ram(m.queue.get(m.deq_ptr)));
    }
  }
}

static inline void formal_check_state_equiv(const ALUExeUnit_1::Q& m, const Rtl_ALUExeUnit_1::State& rq) {
  formal_check_state_slice(m, rq, 0);
  formal_check_state_slice(m, rq, 1);
  formal_check_state_slice(m, rq, 2);
}
