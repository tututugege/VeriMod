
#define LLMCPP_DEPS_PROBE 1
#define LLMCPP_FORMAL_MODE 1
#define LLMCPP_FORMAL_ESBMC 1
#include "Rob.h"
#include "rtl_Rob_hot_b0_c0.h"
#include "probe_common.h"

int main() {
  static Rob m{};
  Rtl_Rob rtl{};
  Rob_Out ref{};
  m.q.enq = sym_ptr();
  m.q.allow = nondet_bool();
  m.q.backward = nondet_bool();
  m.q.rab.allow = nondet_bool();
  m.q.rab.state = nondet_uchar() & 3u; __ESBMC_assume(m.q.rab.state < 3u);
  m.q.vt.allow = nondet_bool();
  m.q.vt.state = nondet_uchar() & 3u; __ESBMC_assume(m.q.vt.state < 3u);
  m.q.mmioMask = nondet_uchar() & 15u;
  for (int i = 0; i < 4; ++i) m.q.mmioSlot[i] = nondet_uchar();
  m.q.valid[0] = nondet_uint() & 0xfffffu;
  m.q.needFlush[0] = nondet_uint() & 0xfffffu;
  m.q.mmio[0] = nondet_uint() & 0xfffffu;
  m.q.vxsat[0] = nondet_uint() & 0xfffffu;
  for (int b = 0; b < 5; ++b) m.q.fflags[b][0] = nondet_uint() & 0xfffffu;
  for (unsigned r = 0; r < 5u; ++r) {
    Rob::Q::HotEntry h{};
    h.uops = nondet_uchar() & 127u; h.realDestSize = nondet_uchar() & 127u;
    h.itype = nondet_uchar() & 15u; h.stdDone = nondet_bool();
    static_cast<Rob::Q::EntryBank<0>&>(m.q.banks).hot.set(r, h);
  }
  sym_in(m.in);
  rtl.q.reg_allowEnqueue = m.q.allow;
  rtl.q.reg_hasBlockBackward = m.q.backward;
  rtl.q.reg_rab_allowEnqueue_last_REG = m.q.rab.allow;
  rtl.q.reg_rab_state = m.q.rab.state;
  rtl.q.reg_vtypeBuffer_allowEnqueue_last_REG = m.q.vt.allow;
  rtl.q.reg_vtypeBuffer_state = m.q.vt.state;
  rtl.q.reg_REG_3 = (m.q.mmioMask >> 0) & 1u;
  rtl.q.reg_REG_4 = (m.q.mmioMask >> 1) & 1u;
  rtl.q.reg_REG_5 = (m.q.mmioMask >> 2) & 1u;
  rtl.q.reg_REG_6 = (m.q.mmioMask >> 3) & 1u;
  rtl.q.reg_r_value = m.q.mmioSlot[0];
  rtl.q.reg_r_1_value = m.q.mmioSlot[1];
  rtl.q.reg_r_2_value = m.q.mmioSlot[2];
  rtl.q.reg_r_3_value = m.q.mmioSlot[3];
  rtl.q.reg_enqPtrGenModule_enqPtrVec_0_value = Rob::index(Rob::advance(m.q.enq, 0));
  rtl.q.reg_enqPtrGenModule_enqPtrVec_1_value = Rob::index(Rob::advance(m.q.enq, 1));
  rtl.q.reg_enqPtrGenModule_enqPtrVec_2_value = Rob::index(Rob::advance(m.q.enq, 2));
  rtl.q.reg_enqPtrGenModule_enqPtrVec_3_value = Rob::index(Rob::advance(m.q.enq, 3));
  rtl.q.reg_enqPtrGenModule_enqPtrVec_4_value = Rob::index(Rob::advance(m.q.enq, 4));
  rtl.q.reg_enqPtrGenModule_enqPtrVec_5_value = Rob::index(Rob::advance(m.q.enq, 5));
  rtl.q.reg_robEntries_0_valid = (m.q.valid[0] >> 0) & 1u;
  rtl.q.reg_robEntries_0_needFlush = (m.q.needFlush[0] >> 0) & 1u;
  rtl.q.reg_robEntries_0_mmio = (m.q.mmio[0] >> 0) & 1u;
  rtl.q.reg_robEntries_0_vxsat = (m.q.vxsat[0] >> 0) & 1u;
  rtl.q.reg_robEntries_0_fflags = (((m.q.fflags[0][0]>>0)&1u) | (((m.q.fflags[1][0]>>0)&1u)<<1) | (((m.q.fflags[2][0]>>0)&1u)<<2) | (((m.q.fflags[3][0]>>0)&1u)<<3) | (((m.q.fflags[4][0]>>0)&1u)<<4));
  rtl.q.reg_robEntries_0_uopNum = static_cast<Rob::Q::EntryBank<0>&>(m.q.banks).hot.get_c<0>().uops;
  rtl.q.reg_robEntries_0_realDestSize = static_cast<Rob::Q::EntryBank<0>&>(m.q.banks).hot.get_c<0>().realDestSize;
  rtl.q.reg_robEntries_0_traceBlockInPipe_itype = static_cast<Rob::Q::EntryBank<0>&>(m.q.banks).hot.get_c<0>().itype;
  rtl.q.reg_robEntries_0_stdWritebacked = static_cast<Rob::Q::EntryBank<0>&>(m.q.banks).hot.get_c<0>().stdDone;
  rtl.q.reg_robEntries_8_valid = (m.q.valid[0] >> 1) & 1u;
  rtl.q.reg_robEntries_8_needFlush = (m.q.needFlush[0] >> 1) & 1u;
  rtl.q.reg_robEntries_8_mmio = (m.q.mmio[0] >> 1) & 1u;
  rtl.q.reg_robEntries_8_vxsat = (m.q.vxsat[0] >> 1) & 1u;
  rtl.q.reg_robEntries_8_fflags = (((m.q.fflags[0][0]>>1)&1u) | (((m.q.fflags[1][0]>>1)&1u)<<1) | (((m.q.fflags[2][0]>>1)&1u)<<2) | (((m.q.fflags[3][0]>>1)&1u)<<3) | (((m.q.fflags[4][0]>>1)&1u)<<4));
  rtl.q.reg_robEntries_8_uopNum = static_cast<Rob::Q::EntryBank<0>&>(m.q.banks).hot.get_c<1>().uops;
  rtl.q.reg_robEntries_8_realDestSize = static_cast<Rob::Q::EntryBank<0>&>(m.q.banks).hot.get_c<1>().realDestSize;
  rtl.q.reg_robEntries_8_traceBlockInPipe_itype = static_cast<Rob::Q::EntryBank<0>&>(m.q.banks).hot.get_c<1>().itype;
  rtl.q.reg_robEntries_8_stdWritebacked = static_cast<Rob::Q::EntryBank<0>&>(m.q.banks).hot.get_c<1>().stdDone;
  rtl.q.reg_robEntries_16_valid = (m.q.valid[0] >> 2) & 1u;
  rtl.q.reg_robEntries_16_needFlush = (m.q.needFlush[0] >> 2) & 1u;
  rtl.q.reg_robEntries_16_mmio = (m.q.mmio[0] >> 2) & 1u;
  rtl.q.reg_robEntries_16_vxsat = (m.q.vxsat[0] >> 2) & 1u;
  rtl.q.reg_robEntries_16_fflags = (((m.q.fflags[0][0]>>2)&1u) | (((m.q.fflags[1][0]>>2)&1u)<<1) | (((m.q.fflags[2][0]>>2)&1u)<<2) | (((m.q.fflags[3][0]>>2)&1u)<<3) | (((m.q.fflags[4][0]>>2)&1u)<<4));
  rtl.q.reg_robEntries_16_uopNum = static_cast<Rob::Q::EntryBank<0>&>(m.q.banks).hot.get_c<2>().uops;
  rtl.q.reg_robEntries_16_realDestSize = static_cast<Rob::Q::EntryBank<0>&>(m.q.banks).hot.get_c<2>().realDestSize;
  rtl.q.reg_robEntries_16_traceBlockInPipe_itype = static_cast<Rob::Q::EntryBank<0>&>(m.q.banks).hot.get_c<2>().itype;
  rtl.q.reg_robEntries_16_stdWritebacked = static_cast<Rob::Q::EntryBank<0>&>(m.q.banks).hot.get_c<2>().stdDone;
  rtl.q.reg_robEntries_24_valid = (m.q.valid[0] >> 3) & 1u;
  rtl.q.reg_robEntries_24_needFlush = (m.q.needFlush[0] >> 3) & 1u;
  rtl.q.reg_robEntries_24_mmio = (m.q.mmio[0] >> 3) & 1u;
  rtl.q.reg_robEntries_24_vxsat = (m.q.vxsat[0] >> 3) & 1u;
  rtl.q.reg_robEntries_24_fflags = (((m.q.fflags[0][0]>>3)&1u) | (((m.q.fflags[1][0]>>3)&1u)<<1) | (((m.q.fflags[2][0]>>3)&1u)<<2) | (((m.q.fflags[3][0]>>3)&1u)<<3) | (((m.q.fflags[4][0]>>3)&1u)<<4));
  rtl.q.reg_robEntries_24_uopNum = static_cast<Rob::Q::EntryBank<0>&>(m.q.banks).hot.get_c<3>().uops;
  rtl.q.reg_robEntries_24_realDestSize = static_cast<Rob::Q::EntryBank<0>&>(m.q.banks).hot.get_c<3>().realDestSize;
  rtl.q.reg_robEntries_24_traceBlockInPipe_itype = static_cast<Rob::Q::EntryBank<0>&>(m.q.banks).hot.get_c<3>().itype;
  rtl.q.reg_robEntries_24_stdWritebacked = static_cast<Rob::Q::EntryBank<0>&>(m.q.banks).hot.get_c<3>().stdDone;
  rtl.q.reg_robEntries_32_valid = (m.q.valid[0] >> 4) & 1u;
  rtl.q.reg_robEntries_32_needFlush = (m.q.needFlush[0] >> 4) & 1u;
  rtl.q.reg_robEntries_32_mmio = (m.q.mmio[0] >> 4) & 1u;
  rtl.q.reg_robEntries_32_vxsat = (m.q.vxsat[0] >> 4) & 1u;
  rtl.q.reg_robEntries_32_fflags = (((m.q.fflags[0][0]>>4)&1u) | (((m.q.fflags[1][0]>>4)&1u)<<1) | (((m.q.fflags[2][0]>>4)&1u)<<2) | (((m.q.fflags[3][0]>>4)&1u)<<3) | (((m.q.fflags[4][0]>>4)&1u)<<4));
  rtl.q.reg_robEntries_32_uopNum = static_cast<Rob::Q::EntryBank<0>&>(m.q.banks).hot.get_c<4>().uops;
  rtl.q.reg_robEntries_32_realDestSize = static_cast<Rob::Q::EntryBank<0>&>(m.q.banks).hot.get_c<4>().realDestSize;
  rtl.q.reg_robEntries_32_traceBlockInPipe_itype = static_cast<Rob::Q::EntryBank<0>&>(m.q.banks).hot.get_c<4>().itype;
  rtl.q.reg_robEntries_32_stdWritebacked = static_cast<Rob::Q::EntryBank<0>&>(m.q.banks).hot.get_c<4>().stdDone;

  m.t = Rob::Tmp{};
  m.ph_state(m.q, m.t, m.out);
  m.ph_0(m.in, m.q, m.t, m.out);
  { llmcpp::DArrSync s_; m.d = m.q; }
  const Rob::Request req[6] = {Rob::request0(m.in, m.t.accept), Rob::request1(m.in, m.t.accept),
                               Rob::request2(m.in, m.t.accept), Rob::request3(m.in, m.t.accept),
                               Rob::request4(m.in, m.t.accept), Rob::request5(m.in, m.t.accept)};
  const auto pre = Rob::computePre(m.in, m.q, m.t, req);
  Rob::nextEntryPlanesBank<0>(m.q, pre, m.d);
  Rob::nextEntryHotChunk<0, 0, 5>(m.q, pre, m.d);
  rtl.eval_and_step(m.in, ref, true);
  __ESBMC_assert(((m.d.needFlush[0] >> 0) & 1u) == (unsigned)rtl.q.reg_robEntries_0_needFlush, "nf_0");
  __ESBMC_assert(((m.d.mmio[0] >> 0) & 1u) == (unsigned)rtl.q.reg_robEntries_0_mmio, "mmio_0");
  __ESBMC_assert(((m.d.vxsat[0] >> 0) & 1u) == (unsigned)rtl.q.reg_robEntries_0_vxsat, "vxsat_0");
  __ESBMC_assert((((m.d.fflags[0][0]>>0)&1u) | (((m.d.fflags[1][0]>>0)&1u)<<1) | (((m.d.fflags[2][0]>>0)&1u)<<2) | (((m.d.fflags[3][0]>>0)&1u)<<3) | (((m.d.fflags[4][0]>>0)&1u)<<4)) == (unsigned)rtl.q.reg_robEntries_0_fflags, "ff_0");
  __ESBMC_assert((unsigned)static_cast<Rob::Q::EntryBank<0>&>(m.d.banks).hot.get_c<0>().uops == (unsigned)rtl.q.reg_robEntries_0_uopNum, "uop_0");
  __ESBMC_assert((unsigned)static_cast<Rob::Q::EntryBank<0>&>(m.d.banks).hot.get_c<0>().realDestSize == (unsigned)rtl.q.reg_robEntries_0_realDestSize, "rds_0");
  __ESBMC_assert((unsigned)static_cast<Rob::Q::EntryBank<0>&>(m.d.banks).hot.get_c<0>().itype == (unsigned)rtl.q.reg_robEntries_0_traceBlockInPipe_itype, "itype_0");
  __ESBMC_assert((unsigned)static_cast<Rob::Q::EntryBank<0>&>(m.d.banks).hot.get_c<0>().stdDone == (unsigned)rtl.q.reg_robEntries_0_stdWritebacked, "std_0");
  __ESBMC_assert(((m.d.needFlush[0] >> 1) & 1u) == (unsigned)rtl.q.reg_robEntries_8_needFlush, "nf_8");
  __ESBMC_assert(((m.d.mmio[0] >> 1) & 1u) == (unsigned)rtl.q.reg_robEntries_8_mmio, "mmio_8");
  __ESBMC_assert(((m.d.vxsat[0] >> 1) & 1u) == (unsigned)rtl.q.reg_robEntries_8_vxsat, "vxsat_8");
  __ESBMC_assert((((m.d.fflags[0][0]>>1)&1u) | (((m.d.fflags[1][0]>>1)&1u)<<1) | (((m.d.fflags[2][0]>>1)&1u)<<2) | (((m.d.fflags[3][0]>>1)&1u)<<3) | (((m.d.fflags[4][0]>>1)&1u)<<4)) == (unsigned)rtl.q.reg_robEntries_8_fflags, "ff_8");
  __ESBMC_assert((unsigned)static_cast<Rob::Q::EntryBank<0>&>(m.d.banks).hot.get_c<1>().uops == (unsigned)rtl.q.reg_robEntries_8_uopNum, "uop_8");
  __ESBMC_assert((unsigned)static_cast<Rob::Q::EntryBank<0>&>(m.d.banks).hot.get_c<1>().realDestSize == (unsigned)rtl.q.reg_robEntries_8_realDestSize, "rds_8");
  __ESBMC_assert((unsigned)static_cast<Rob::Q::EntryBank<0>&>(m.d.banks).hot.get_c<1>().itype == (unsigned)rtl.q.reg_robEntries_8_traceBlockInPipe_itype, "itype_8");
  __ESBMC_assert((unsigned)static_cast<Rob::Q::EntryBank<0>&>(m.d.banks).hot.get_c<1>().stdDone == (unsigned)rtl.q.reg_robEntries_8_stdWritebacked, "std_8");
  __ESBMC_assert(((m.d.needFlush[0] >> 2) & 1u) == (unsigned)rtl.q.reg_robEntries_16_needFlush, "nf_16");
  __ESBMC_assert(((m.d.mmio[0] >> 2) & 1u) == (unsigned)rtl.q.reg_robEntries_16_mmio, "mmio_16");
  __ESBMC_assert(((m.d.vxsat[0] >> 2) & 1u) == (unsigned)rtl.q.reg_robEntries_16_vxsat, "vxsat_16");
  __ESBMC_assert((((m.d.fflags[0][0]>>2)&1u) | (((m.d.fflags[1][0]>>2)&1u)<<1) | (((m.d.fflags[2][0]>>2)&1u)<<2) | (((m.d.fflags[3][0]>>2)&1u)<<3) | (((m.d.fflags[4][0]>>2)&1u)<<4)) == (unsigned)rtl.q.reg_robEntries_16_fflags, "ff_16");
  __ESBMC_assert((unsigned)static_cast<Rob::Q::EntryBank<0>&>(m.d.banks).hot.get_c<2>().uops == (unsigned)rtl.q.reg_robEntries_16_uopNum, "uop_16");
  __ESBMC_assert((unsigned)static_cast<Rob::Q::EntryBank<0>&>(m.d.banks).hot.get_c<2>().realDestSize == (unsigned)rtl.q.reg_robEntries_16_realDestSize, "rds_16");
  __ESBMC_assert((unsigned)static_cast<Rob::Q::EntryBank<0>&>(m.d.banks).hot.get_c<2>().itype == (unsigned)rtl.q.reg_robEntries_16_traceBlockInPipe_itype, "itype_16");
  __ESBMC_assert((unsigned)static_cast<Rob::Q::EntryBank<0>&>(m.d.banks).hot.get_c<2>().stdDone == (unsigned)rtl.q.reg_robEntries_16_stdWritebacked, "std_16");
  __ESBMC_assert(((m.d.needFlush[0] >> 3) & 1u) == (unsigned)rtl.q.reg_robEntries_24_needFlush, "nf_24");
  __ESBMC_assert(((m.d.mmio[0] >> 3) & 1u) == (unsigned)rtl.q.reg_robEntries_24_mmio, "mmio_24");
  __ESBMC_assert(((m.d.vxsat[0] >> 3) & 1u) == (unsigned)rtl.q.reg_robEntries_24_vxsat, "vxsat_24");
  __ESBMC_assert((((m.d.fflags[0][0]>>3)&1u) | (((m.d.fflags[1][0]>>3)&1u)<<1) | (((m.d.fflags[2][0]>>3)&1u)<<2) | (((m.d.fflags[3][0]>>3)&1u)<<3) | (((m.d.fflags[4][0]>>3)&1u)<<4)) == (unsigned)rtl.q.reg_robEntries_24_fflags, "ff_24");
  __ESBMC_assert((unsigned)static_cast<Rob::Q::EntryBank<0>&>(m.d.banks).hot.get_c<3>().uops == (unsigned)rtl.q.reg_robEntries_24_uopNum, "uop_24");
  __ESBMC_assert((unsigned)static_cast<Rob::Q::EntryBank<0>&>(m.d.banks).hot.get_c<3>().realDestSize == (unsigned)rtl.q.reg_robEntries_24_realDestSize, "rds_24");
  __ESBMC_assert((unsigned)static_cast<Rob::Q::EntryBank<0>&>(m.d.banks).hot.get_c<3>().itype == (unsigned)rtl.q.reg_robEntries_24_traceBlockInPipe_itype, "itype_24");
  __ESBMC_assert((unsigned)static_cast<Rob::Q::EntryBank<0>&>(m.d.banks).hot.get_c<3>().stdDone == (unsigned)rtl.q.reg_robEntries_24_stdWritebacked, "std_24");
  __ESBMC_assert(((m.d.needFlush[0] >> 4) & 1u) == (unsigned)rtl.q.reg_robEntries_32_needFlush, "nf_32");
  __ESBMC_assert(((m.d.mmio[0] >> 4) & 1u) == (unsigned)rtl.q.reg_robEntries_32_mmio, "mmio_32");
  __ESBMC_assert(((m.d.vxsat[0] >> 4) & 1u) == (unsigned)rtl.q.reg_robEntries_32_vxsat, "vxsat_32");
  __ESBMC_assert((((m.d.fflags[0][0]>>4)&1u) | (((m.d.fflags[1][0]>>4)&1u)<<1) | (((m.d.fflags[2][0]>>4)&1u)<<2) | (((m.d.fflags[3][0]>>4)&1u)<<3) | (((m.d.fflags[4][0]>>4)&1u)<<4)) == (unsigned)rtl.q.reg_robEntries_32_fflags, "ff_32");
  __ESBMC_assert((unsigned)static_cast<Rob::Q::EntryBank<0>&>(m.d.banks).hot.get_c<4>().uops == (unsigned)rtl.q.reg_robEntries_32_uopNum, "uop_32");
  __ESBMC_assert((unsigned)static_cast<Rob::Q::EntryBank<0>&>(m.d.banks).hot.get_c<4>().realDestSize == (unsigned)rtl.q.reg_robEntries_32_realDestSize, "rds_32");
  __ESBMC_assert((unsigned)static_cast<Rob::Q::EntryBank<0>&>(m.d.banks).hot.get_c<4>().itype == (unsigned)rtl.q.reg_robEntries_32_traceBlockInPipe_itype, "itype_32");
  __ESBMC_assert((unsigned)static_cast<Rob::Q::EntryBank<0>&>(m.d.banks).hot.get_c<4>().stdDone == (unsigned)rtl.q.reg_robEntries_32_stdWritebacked, "std_32");
  return 0;
}
