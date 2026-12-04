// Rob model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module Rob, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/Rob_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/Rob_ports.h"
#include "chisel_util.h"
#include "fp_soft.h"
#include "xs_cfg.h"
#include "xs_consts.h"
#include "gen/Rob_io.h"
#include "llmcpp_dual.h"
struct Rob {
  using In = Rob_In; using Out = Rob_Out; using Care = Rob_Care; using Out_S = Rob_Out_S;
  using In_0 = Rob_In_0; using Out_0 = Rob_Out_0;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      struct ColdEntry {
        uint8_t commitType{}, ftq{}, offset{}, retire{}, lastSize{}, size{};
        bool rvc{}, vset{}, hls{}, dirtyFs{}, flags{}, dirtyVs{};
      };
      struct HotEntry { uint8_t uops{}, realDestSize{}, itype{}; bool stdDone{}; };
      struct Rename {
        uint8_t ldest{}, pdest{}, rfWen{}, fpWen{}, vecWen{}, v0Wen{}, vlWen{}, isMove{};
      };
      struct VType { uint8_t illegal{}, vma{}, vta{}, vsew{}, vlmul{}, vsetvl{}; };
      struct VtWrite { unsigned addr{}; VType value{}; };
      struct Group {
        ColdEntry cold{};
        uint8_t realDestSize{}, itype{};
        bool valid{}, done{}, needFlush{}, safe{}, mmio{}, vls{};
      };
      struct Exception {
        unsigned ptr{}, vec{};
        uint8_t ftq{}, offset{}, trigger{}, vstart{}, vuop{}, nf{}, vsew{}, veew{}, vlmul{};
        bool has{}, enq{}, fetchMal{}, fetchFault{}, flush{}, satp{}, vset{}, replay{},
             step{}, cross{}, startEn{}, vecLoad{}, vlm{}, stride{}, indexed{}, whole{};
      };
      struct Snapshot { unsigned data[4]{}, enq{}, deq{}, valid{}; };
      struct Buffer {
        unsigned enq{}, deq{}, walk{}, state{}, commitSize{}, walkSize{}, specialSize{};
        bool allow{true}, allowDispatch{true}, robWalkEnd{};
      };
      template<int B> struct ColdTag {};
      template<int B> struct HotTag {};
      template<int B> struct RenTag {};
      template<int B> struct VtBankTag {};
      struct VtWTag {};
      template<int B> struct EntryBank {
        llmcpp::Sram<ColdEntry, 20, 1, ColdTag<B>> cold;
        llmcpp::SmallTab<HotEntry, 20, HotTag<B>> hot;
        llmcpp::Sram<Rename, 32, 1, RenTag<B>> ren;
        Group group{};
      };
      template<int B> struct VtBank {
        llmcpp::SmallTab<VType, 16, VtBankTag<B>> data;
      };
      struct Banks : EntryBank<0>, EntryBank<1>, EntryBank<2>, EntryBank<3>,
                     EntryBank<4>, EntryBank<5>, EntryBank<6>, EntryBank<7>,
                     VtBank<0>, VtBank<1>, VtBank<2>, VtBank<3> {};
      Banks banks;
      uint32_t valid[8]{}, needFlush[8]{}, mmio[8]{}, vxsat[8]{}, vls[8]{}, safe[8]{}, fflags[5][8]{};
      unsigned enq{}, deq{}, walk{}, walkTrue{}, walking{}, lastWalk{}, row{}, committed{}, skipWalk{}, walkLow{};
      unsigned redirectBegin{}, redirectEnd{};
      bool walkingState{}, redirected{}, redirectAll{}, allow{true}, allowDispatch{true};
      bool backward{}, forward{}, empty{}, intr{}, flushed{}, lastFlush{}, commitW{};
      bool hitRedirect{}, hitRedirect2{}, vlsDelay1{}, vlsDelay2{}, vlsCan{}, vlsLock{}, vlsCommit{};
      uint8_t vlsSize{}, misBlock{}, flushBlock{};
      Snapshot robSnap{}, rabSnap{}, vtSnap{}, vtTypeSnap{};
      bool wfi{}, wfiPrev{}, wfiEvent{}, wfiEvent2{};
      unsigned wfiCycles{}, stuck{};
      bool stuckPipe{}, stuckError{};
      unsigned mmioMask{}, mmioSlot[4]{};
      bool fflagsValid{}, fs{}, vs{}, satValid{}, satBits{}, vstartValid{}, stPending{}, mmioPending{};
      uint8_t csrFlags{}, vstart{}, stores{};
      unsigned pending{};
      bool commitReg{}, vsetFlush1{}, vsetFlush2{};
      uint8_t retired{}, fused{}, loads{}, branches{}, storeCount{}, perf[19]{}, perfPipe[19]{};
      Exception excCurrent{}, excEnq{}, excS0[5]{}, excS1{}, ioExc{}, vecExc{};
      bool excValid{}, excEnqValid{}, excS1Valid{}, ioExcValid{}, vecExcValid{}, ioExcIntr{};
      unsigned excS0Mask{};
      uint8_t ioExcType{};
      bool ioExcHls{}, rabVecLoad{}, rabSpecialVec{};
      Buffer rab{}, vt{};
      Rename rabOut[6]{}, vecMap[6]{};
      unsigned rabCommitMask{}, rabWalkMask{}, vecMapMask{};
      bool rabIsCommit{}, rabIsWalk{};
      llmcpp::SmallTab<VtWrite, 6, VtWTag> vtWrites;
      uint8_t vtWMask{};
      unsigned vtRead{}, vtSnapshotValue{};
      bool vtUseSnapshot{}, vtResumeValid{}, vtArch{}, vtWasWalking{};
      VType vtResume{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
    unsigned commitLine{}, commitMask{}, occupied{};
    bool intr{}, needFlush{}, hasException{}, hasFlush{}, replay{}, vlsException{}, vlsFlush{};
    bool flush{}, exception{}, flushLevel{}, flushPipe{};
    bool accept{}, dispatchAccept{}, commit{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
  using ColdEntry = Q::ColdEntry;
  using HotEntry = Q::HotEntry;
  using Rename = Q::Rename;
  using VType = Q::VType;
  using Group = Q::Group;
  using Exception = Q::Exception;
  using Buffer = Q::Buffer;
  using Snapshot = Q::Snapshot;

  struct Request {
    ColdEntry cold{};
    Rename rename{};
    Exception exc{};
    VType vt{}, spec{};
    uint8_t uops{}, itype{};
    bool valid{}, first{}, last{}, vls{}, safe{}, store{}, wfi{}, backward{}, forward{}, snap{};
  };
  struct Writeback {
    unsigned slot{}, count{}, flags{};
    bool stdDone{}, taken{}, sat{};
  };
  struct ExceptionWriteback { Exception exc{}; bool valid{}, flush{}; };
  struct BufferNext {
    Buffer ctrl{};
    bool walkEnd{}, commitEnd{}, useSnapshot{};
    unsigned commitCount{}, walkCount{}, specialCount{}, readAddr{};
  };
  struct PreNext {
    Request req[6]{};
    Writeback wb[27]{};
    ExceptionWriteback excWb[10]{};
    unsigned wbMask{}, excWbMask{};
    unsigned alloc[6]{}, renAddr[6]{}, vtAddr[6]{};
    unsigned accepted{}, first{}, renMask{}, vtMask{};
    unsigned redirectPtr{}, deq{}, enq{}, walk{}, walkTrue{}, lastWalk{}, row{};
    unsigned walkMask{}, commitMask{}, commitLine{};
    bool reset{}, redirect{}, level{}, useSnapshot{}, walking{}, walkEnd{}, allCommitted{};
    bool snapshotEnq{}, snapshotDeq{};
    unsigned snapshotFlush{}, snapshotSelect{};
    VType snapshotType{};
    BufferNext rab{}, vt{};
  };

  // Keep the wrap flag above the 8-bit RTL index, including across the 159-to-0 boundary.
  static constexpr unsigned index(unsigned ptr) { return ptr & 255u; }
  static constexpr unsigned flag(unsigned ptr) { return ptr >> 8; }
  static constexpr unsigned pointer(unsigned f, unsigned i) { return (f << 8) | i; }
  static constexpr unsigned advance(unsigned ptr, unsigned n) {
    const unsigned sum = index(ptr) + n;
    return pointer(flag(ptr) ^ (sum >= 160u), sum >= 160u ? sum - 160u : sum);
  }
  static constexpr unsigned previous(unsigned ptr) {
    return index(ptr) ? ptr - 1 : pointer(flag(ptr) ^ 1u, 159u);
  }
  static constexpr unsigned distance(unsigned a, unsigned b) {
    return (index(a) + (flag(a) != flag(b) ? 160u : 0u) - index(b)) & 255u;
  }
  static constexpr bool after(unsigned a, unsigned b) {
    return (flag(a) != flag(b)) != (index(a) > index(b));
  }
  static constexpr unsigned lineHead(unsigned ptr) { return ptr & ~7u; }
  static constexpr bool bit(unsigned mask, unsigned i) { return chisel::bit(mask, i); }
  static constexpr unsigned low(unsigned n) { return chisel::low_mask(n); }
  static constexpr unsigned last(unsigned mask) {
    unsigned lane = 0;
    LLMCPP_FOR_EACH_BIT(i, 8, mask) { lane = i; }
    return lane;
  }
  static constexpr unsigned atMost(unsigned n, unsigned max) { return n < max ? n : max; }

  template<int B> static inline const Q::EntryBank<B>& bank(const Q& q) { return q.banks; }
  template<int B> static inline Q::EntryBank<B>& bankWrite(D& d) { return d.banks; }
  template<int B> static inline const Q::VtBank<B>& vtBank(const Q& q) { return q.banks; }
  template<int B> static inline Q::VtBank<B>& vtBankWrite(D& d) { return d.banks; }
  static inline const Group& group(const Q& q, unsigned i) {
    switch (i & 7u) {
      case 0: return bank<0>(q).group;
      case 1: return bank<1>(q).group;
      case 2: return bank<2>(q).group;
      case 3: return bank<3>(q).group;
      case 4: return bank<4>(q).group;
      case 5: return bank<5>(q).group;
      case 6: return bank<6>(q).group;
      default: return bank<7>(q).group;
    }
  }
  static inline Rename renameRead(const Q& q, unsigned addr) {
    const unsigned row = (addr & 255u) >> 3;
    switch (addr & 7u) {
      case 0: return bank<0>(q).ren.read(row);
      case 1: return bank<1>(q).ren.read(row);
      case 2: return bank<2>(q).ren.read(row);
      case 3: return bank<3>(q).ren.read(row);
      case 4: return bank<4>(q).ren.read(row);
      case 5: return bank<5>(q).ren.read(row);
      case 6: return bank<6>(q).ren.read(row);
      default: return bank<7>(q).ren.read(row);
    }
  }
  template<int B> static inline VType readVtBank(const Q& q, unsigned row) {
    const auto& value = vtBank<B>(q).data.get(row);
    return value;
  }
  static inline VType readVt(const Q& q, unsigned addr) {
    addr &= 63u;
    LLMCPP_FOR_EACH_BIT(i, 6, q.vtWMask) {
      const auto& w = q.vtWrites.get(i);
      if (w.addr == addr) return w.value;
    }
    switch (addr >> 4) {
      case 0: return readVtBank<0>(q, addr & 15u);
      case 1: return readVtBank<1>(q, addr & 15u);
      case 2: return readVtBank<2>(q, addr & 15u);
      default: return readVtBank<3>(q, addr & 15u);
    }
  }
  static constexpr unsigned packVt(const VType& v) {
    return v.illegal | (v.vma << 1) | (v.vta << 2) | (v.vsew << 3) | (v.vlmul << 5);
  }
  static inline VType unpackVt(unsigned v) {
    VType result{};
    result.illegal = bit(v, 0);
    result.vma = bit(v, 1);
    result.vta = bit(v, 2);
    result.vsew = (v >> 3) & 3u;
    result.vlmul = v >> 5;
    return result;
  }
  static inline unsigned pendingCount(const Buffer& b, bool commit, unsigned width) {
    return atMost(b.state == 1 ? b.specialSize :
                  b.state == (commit ? 0u : 2u) ? (commit ? b.commitSize : b.walkSize) : 0, width);
  }
  static inline void stateControl(const Q& q, Tmp& t) {
    const auto& h = group(q, q.deq);
    const auto& e = q.excCurrent;
    t.occupied = distance(q.enq, q.deq);
    t.intr = q.intr && !q.forward && h.safe && !q.flushed;
    t.needFlush = h.needFlush && h.valid && h.done;
    const bool match = t.needFlush && q.excValid && e.ptr == q.deq;
    t.hasException = match && (e.vec || e.step || e.trigger == 1) && q.commitW;
    t.hasFlush = match && e.flush && !t.hasException && q.commitW;
    t.replay = match && e.replay;
    t.vlsException = t.hasException && h.vls && !e.enq;
    t.vlsFlush = t.hasFlush && h.vls;
    const bool canExc = t.hasException && (!t.vlsException || q.vlsCan);
    const bool canFlush = t.hasFlush && (!t.vlsFlush || q.vlsCan);
    const bool canSignal = !q.walkingState && h.valid && !q.lastFlush;
    t.flush = canSignal && (t.intr || canExc || canFlush);
    t.exception = canSignal && (t.intr || canExc);
    t.flushLevel = t.replay || t.intr || t.hasException;
    t.flushPipe = h.done && (t.hasFlush || t.replay);
    bool one = q.intr;
    for (unsigned i = 0; i < 8; ++i) {
      const auto& g = group(q, i);
      one |= g.valid && g.needFlush;
    }
    bool older = false;
    for (unsigned i = 0; i < 8; ++i) {
      const auto& g = group(q, i);
      const bool committed = bit(q.committed, i);
      older |= !g.done && !committed;
      if (g.valid && g.done && !t.intr && (!t.needFlush || q.flushed) && !committed &&
          (i == 0 || (!older && (!one || (q.committed & low(i)) == low(i)))))
        t.commitLine |= 1u << i;
    }
    t.commitMask = t.commitLine >> chisel::PriorityEncoder<8>(t.commitLine);
  }

  static inline void phaseControl(const In_0& in, const Q& q, Tmp& t) {
    const bool base = !q.backward && !q.rab.state && !q.vt.state && !in.io_fromVecExcpMod_busy;
    t.accept = base && q.allow && q.rab.allow && q.vt.allow;
    t.dispatchAccept = base && q.allowDispatch && q.rab.allowDispatch && q.vt.allowDispatch;
    t.commit = !q.walkingState && !(q.misBlock & 1u) && !q.lastFlush && !q.wfi &&
               !in.io_redirect_valid && (!t.needFlush || q.flushed) && !(q.flushBlock & 1u) &&
               !in.io_csr_criticalErrorState && !in.io_trace_blockCommit;
  }

  static inline BufferNext bufferNext(const Buffer& b, unsigned newCommit, unsigned newWalk,
                                      unsigned enqueues, unsigned snapshot, unsigned width,
                                      unsigned size, const PreNext& p, bool vt) {
    BufferNext n{};
    n.ctrl = b;
    auto& d = n.ctrl;
    n.commitCount = b.state == 0 ? atMost(b.commitSize, width) : 0;
    n.walkCount = b.state == 2 ? atMost(b.walkSize, width) : 0;
    n.specialCount = b.state == 1 ? atMost(b.specialSize, width) : 0;
    const unsigned updateMask = vt ? 15u : 255u;
    const unsigned commit = (b.commitSize + newCommit - n.commitCount) & updateMask;
    const unsigned walk = (b.walkSize + newWalk - n.walkCount) & updateMask;
    const bool special = p.redirect && !p.useSnapshot;
    d.commitSize = special ? 0 : commit;
    d.walkSize = p.redirect ? 0 : walk;
    d.specialSize = (b.specialSize + (special ? commit : 0) - n.specialCount) & (vt ? 15u : 255u);
    d.robWalkEnd = !p.redirect && (p.walkEnd || b.robWalkEnd);
    n.walkEnd = walk == 0;
    n.commitEnd = commit == 0;
    if (p.redirect) d.state = p.useSnapshot ? 2 : 1;
    else if (b.state == 1 && (vt ? ((d.specialSize & 15u) == 0) : b.specialSize <= width)) d.state = 2;
    else if (b.state == 2 &&
             (vt ? ((p.walkEnd || b.robWalkEnd) && n.walkEnd)
                 : ((b.robWalkEnd || (p.walkEnd && newWalk == 0)) && b.walkSize <= width))) d.state = 0;
    const unsigned ptrMask = (size << 1) - 1;
    d.deq = (b.deq + n.commitCount + n.specialCount) & ptrMask;
    n.useSnapshot = (b.state == 0 && d.state == 2) || (b.state == 2 && p.redirect && p.useSnapshot);
    if (n.useSnapshot) d.walk = snapshot;
    else if (b.state == 1 && d.state == 2) d.walk = d.deq;
    else if (b.state == 2) d.walk = (b.walk + n.walkCount) & ptrMask;
    d.enq = b.state == 2 && d.state == 0 ? d.walk : (b.enq + enqueues) & ptrMask;
    const unsigned occupied = ((b.enq ^ b.deq) & size) ?
        (b.enq - b.deq) & ptrMask : (b.enq - b.deq) & (size - 1);
    const unsigned queued = (occupied + enqueues) & ptrMask;
    d.allow = queued <= size - 6;
    d.allowDispatch = queued <= size - 12;
    n.readAddr = d.state == 2 ? d.walk : d.deq;
    if (p.reset) {
      d.enq = d.deq = d.state = d.commitSize = d.walkSize = d.specialSize = 0;
      d.allow = d.allowDispatch = true;
      d.robWalkEnd = false;
    }
    return n;
  }
  static inline Request request0(const In& in, bool accept) {
    Request r{};
    r.valid = in.io_enq_req_0_valid;
    r.first = in.io_enq_req_0_bits_firstUop;
    r.exc.ptr = pointer(in.io_enq_req_0_bits_robIdx_flag, in.io_enq_req_0_bits_robIdx_value);
    if (!r.valid || !accept) return r;
    r.last = in.io_enq_req_0_bits_lastUop;
    r.vls = in.io_enq_req_0_bits_vlsInstr;
    r.uops = in.io_enq_req_0_bits_numWB;
    r.itype = in.io_enq_req_0_bits_traceBlockInPipe_itype;
    r.backward = in.io_enq_req_0_bits_blockBackward;
    r.forward = in.io_enq_req_0_bits_waitForward;
    r.snap = in.io_enq_req_0_bits_snapshot;
    r.cold.commitType = in.io_enq_req_0_bits_commitType;
    r.cold.offset = in.io_enq_req_0_bits_ftqOffset;
    r.cold.retire = in.io_enq_req_0_bits_traceBlockInPipe_iretire;
    r.cold.lastSize = in.io_enq_req_0_bits_traceBlockInPipe_ilastsize;
    r.cold.size = in.io_enq_req_0_bits_instrSize;
    r.cold.rvc = in.io_enq_req_0_bits_preDecodeInfo_isRVC;
    r.cold.vset = in.io_enq_req_0_bits_isVset;
    r.cold.dirtyFs = in.io_enq_req_0_bits_dirtyFs;
    r.cold.flags = in.io_enq_req_0_bits_wfflags;
    r.cold.dirtyVs = in.io_enq_req_0_bits_dirtyVs;
    r.cold.ftq = in.io_enq_req_0_bits_ftqPtr_value | (in.io_enq_req_0_bits_ftqPtr_flag << 6);
    r.rename.ldest = in.io_enq_req_0_bits_ldest;
    r.rename.pdest = in.io_enq_req_0_bits_pdest;
    r.rename.rfWen = in.io_enq_req_0_bits_rfWen;
    r.rename.fpWen = in.io_enq_req_0_bits_fpWen;
    r.rename.vecWen = in.io_enq_req_0_bits_vecWen;
    r.rename.v0Wen = in.io_enq_req_0_bits_v0Wen;
    r.rename.vlWen = in.io_enq_req_0_bits_vlWen;
    r.rename.isMove = in.io_enq_req_0_bits_isMove;
    r.exc.offset = in.io_enq_req_0_bits_ftqOffset;
    r.exc.trigger = in.io_enq_req_0_bits_trigger;
    r.exc.has = in.io_enq_req_0_bits_hasException;
    r.exc.enq = in.io_enq_req_0_bits_hasException;
    r.exc.fetchMal = in.io_enq_req_0_bits_isFetchMalAddr;
    r.exc.fetchFault = in.io_enq_req_0_bits_satpFlushFirstFetchFault;
    r.exc.flush = in.io_enq_req_0_bits_flushPipe;
    r.exc.vset = in.io_enq_req_0_bits_isVset;
    r.exc.step = in.io_enq_req_0_bits_singleStep;
    r.exc.cross = in.io_enq_req_0_bits_crossPageIPFFix;
    r.exc.vec = (in.io_enq_req_0_bits_exceptionVec_0 << 0) | (in.io_enq_req_0_bits_exceptionVec_1 << 1) | (in.io_enq_req_0_bits_exceptionVec_2 << 2) | (in.io_enq_req_0_bits_exceptionVec_3 << 3) | (in.io_enq_req_0_bits_exceptionVec_12 << 12) | (in.io_enq_req_0_bits_exceptionVec_20 << 20) | (in.io_enq_req_0_bits_exceptionVec_22 << 22);
    r.exc.ftq = in.io_enq_req_0_bits_ftqPtr_value;
    r.vt.illegal = in.io_enq_req_0_bits_vpu_vill;
    r.vt.vma = in.io_enq_req_0_bits_vpu_vma;
    r.vt.vta = in.io_enq_req_0_bits_vpu_vta;
    r.vt.vsew = in.io_enq_req_0_bits_vpu_vsew;
    r.vt.vlmul = in.io_enq_req_0_bits_vpu_vlmul;
    r.spec.illegal = in.io_enq_req_0_bits_vpu_specVill;
    r.spec.vma = in.io_enq_req_0_bits_vpu_specVma;
    r.spec.vta = in.io_enq_req_0_bits_vpu_specVta;
    r.spec.vsew = in.io_enq_req_0_bits_vpu_specVsew;
    r.spec.vlmul = in.io_enq_req_0_bits_vpu_specVlmul;
    r.vt.vsetvl = bit(in.io_enq_req_0_bits_fuOpType, 6);
    const auto fu = in.io_enq_req_0_bits_fuType;
    const auto op = in.io_enq_req_0_bits_fuOpType;
    r.safe = (r.cold.commitType & 6u) != 2u && !r.cold.vset && !(fu & 0x20220u);
    r.store = bit(fu, 16);
    r.wfi = fu == 32 && op == 32 && !r.exc.vec && r.exc.trigger != 1;
    r.cold.hls = (fu == 0x8000u || fu == 0x10000u) && ((op >> 4) & 27u) == 1u;
    return r;
  }
  static inline Request request1(const In& in, bool accept) {
    Request r{};
    r.valid = in.io_enq_req_1_valid;
    r.first = in.io_enq_req_1_bits_firstUop;
    if (!r.valid || !accept) return r;
    r.last = in.io_enq_req_1_bits_lastUop;
    r.vls = in.io_enq_req_1_bits_vlsInstr;
    r.uops = in.io_enq_req_1_bits_numWB;
    r.itype = in.io_enq_req_1_bits_traceBlockInPipe_itype;
    r.backward = in.io_enq_req_1_bits_blockBackward;
    r.forward = in.io_enq_req_1_bits_waitForward;
    r.snap = in.io_enq_req_1_bits_snapshot;
    r.cold.commitType = in.io_enq_req_1_bits_commitType;
    r.cold.offset = in.io_enq_req_1_bits_ftqOffset;
    r.cold.retire = in.io_enq_req_1_bits_traceBlockInPipe_iretire;
    r.cold.lastSize = in.io_enq_req_1_bits_traceBlockInPipe_ilastsize;
    r.cold.size = in.io_enq_req_1_bits_instrSize;
    r.cold.rvc = in.io_enq_req_1_bits_preDecodeInfo_isRVC;
    r.cold.vset = in.io_enq_req_1_bits_isVset;
    r.cold.dirtyFs = in.io_enq_req_1_bits_dirtyFs;
    r.cold.flags = in.io_enq_req_1_bits_wfflags;
    r.cold.dirtyVs = in.io_enq_req_1_bits_dirtyVs;
    r.cold.ftq = in.io_enq_req_1_bits_ftqPtr_value | (in.io_enq_req_1_bits_ftqPtr_flag << 6);
    r.rename.ldest = in.io_enq_req_1_bits_ldest;
    r.rename.pdest = in.io_enq_req_1_bits_pdest;
    r.rename.rfWen = in.io_enq_req_1_bits_rfWen;
    r.rename.fpWen = in.io_enq_req_1_bits_fpWen;
    r.rename.vecWen = in.io_enq_req_1_bits_vecWen;
    r.rename.v0Wen = in.io_enq_req_1_bits_v0Wen;
    r.rename.vlWen = in.io_enq_req_1_bits_vlWen;
    r.rename.isMove = in.io_enq_req_1_bits_isMove;
    r.exc.offset = in.io_enq_req_1_bits_ftqOffset;
    r.exc.trigger = in.io_enq_req_1_bits_trigger;
    r.exc.has = in.io_enq_req_1_bits_hasException;
    r.exc.enq = in.io_enq_req_1_bits_hasException;
    r.exc.fetchMal = in.io_enq_req_1_bits_isFetchMalAddr;
    r.exc.fetchFault = in.io_enq_req_1_bits_satpFlushFirstFetchFault;
    r.exc.flush = in.io_enq_req_1_bits_flushPipe;
    r.exc.vset = in.io_enq_req_1_bits_isVset;
    r.exc.step = in.io_enq_req_1_bits_singleStep;
    r.exc.cross = in.io_enq_req_1_bits_crossPageIPFFix;
    r.exc.vec = (in.io_enq_req_1_bits_exceptionVec_0 << 0) | (in.io_enq_req_1_bits_exceptionVec_1 << 1) | (in.io_enq_req_1_bits_exceptionVec_2 << 2) | (in.io_enq_req_1_bits_exceptionVec_3 << 3) | (in.io_enq_req_1_bits_exceptionVec_12 << 12) | (in.io_enq_req_1_bits_exceptionVec_20 << 20) | (in.io_enq_req_1_bits_exceptionVec_22 << 22);
    r.exc.ftq = in.io_enq_req_1_bits_ftqPtr_value;
    r.exc.ptr = pointer(in.io_enq_req_1_bits_robIdx_flag, in.io_enq_req_1_bits_robIdx_value);
    r.vt.illegal = in.io_enq_req_1_bits_vpu_vill;
    r.vt.vma = in.io_enq_req_1_bits_vpu_vma;
    r.vt.vta = in.io_enq_req_1_bits_vpu_vta;
    r.vt.vsew = in.io_enq_req_1_bits_vpu_vsew;
    r.vt.vlmul = in.io_enq_req_1_bits_vpu_vlmul;
    r.spec.illegal = in.io_enq_req_1_bits_vpu_specVill;
    r.spec.vma = in.io_enq_req_1_bits_vpu_specVma;
    r.spec.vta = in.io_enq_req_1_bits_vpu_specVta;
    r.spec.vsew = in.io_enq_req_1_bits_vpu_specVsew;
    r.spec.vlmul = in.io_enq_req_1_bits_vpu_specVlmul;
    r.vt.vsetvl = bit(in.io_enq_req_1_bits_fuOpType, 6);
    const auto fu = in.io_enq_req_1_bits_fuType;
    const auto op = in.io_enq_req_1_bits_fuOpType;
    r.safe = (r.cold.commitType & 6u) != 2u && !r.cold.vset && !(fu & 0x20220u);
    r.store = bit(fu, 16);
    r.wfi = fu == 32 && op == 32 && !r.exc.vec && r.exc.trigger != 1;
    r.cold.hls = (fu == 0x8000u || fu == 0x10000u) && ((op >> 4) & 27u) == 1u;
    return r;
  }
  static inline Request request2(const In& in, bool accept) {
    Request r{};
    r.valid = in.io_enq_req_2_valid;
    r.first = in.io_enq_req_2_bits_firstUop;
    if (!r.valid || !accept) return r;
    r.last = in.io_enq_req_2_bits_lastUop;
    r.vls = in.io_enq_req_2_bits_vlsInstr;
    r.uops = in.io_enq_req_2_bits_numWB;
    r.itype = in.io_enq_req_2_bits_traceBlockInPipe_itype;
    r.backward = in.io_enq_req_2_bits_blockBackward;
    r.forward = in.io_enq_req_2_bits_waitForward;
    r.snap = in.io_enq_req_2_bits_snapshot;
    r.cold.commitType = in.io_enq_req_2_bits_commitType;
    r.cold.offset = in.io_enq_req_2_bits_ftqOffset;
    r.cold.retire = in.io_enq_req_2_bits_traceBlockInPipe_iretire;
    r.cold.lastSize = in.io_enq_req_2_bits_traceBlockInPipe_ilastsize;
    r.cold.size = in.io_enq_req_2_bits_instrSize;
    r.cold.rvc = in.io_enq_req_2_bits_preDecodeInfo_isRVC;
    r.cold.vset = in.io_enq_req_2_bits_isVset;
    r.cold.dirtyFs = in.io_enq_req_2_bits_dirtyFs;
    r.cold.flags = in.io_enq_req_2_bits_wfflags;
    r.cold.dirtyVs = in.io_enq_req_2_bits_dirtyVs;
    r.cold.ftq = in.io_enq_req_2_bits_ftqPtr_value | (in.io_enq_req_2_bits_ftqPtr_flag << 6);
    r.rename.ldest = in.io_enq_req_2_bits_ldest;
    r.rename.pdest = in.io_enq_req_2_bits_pdest;
    r.rename.rfWen = in.io_enq_req_2_bits_rfWen;
    r.rename.fpWen = in.io_enq_req_2_bits_fpWen;
    r.rename.vecWen = in.io_enq_req_2_bits_vecWen;
    r.rename.v0Wen = in.io_enq_req_2_bits_v0Wen;
    r.rename.vlWen = in.io_enq_req_2_bits_vlWen;
    r.rename.isMove = in.io_enq_req_2_bits_isMove;
    r.exc.offset = in.io_enq_req_2_bits_ftqOffset;
    r.exc.trigger = in.io_enq_req_2_bits_trigger;
    r.exc.has = in.io_enq_req_2_bits_hasException;
    r.exc.enq = in.io_enq_req_2_bits_hasException;
    r.exc.fetchMal = in.io_enq_req_2_bits_isFetchMalAddr;
    r.exc.fetchFault = in.io_enq_req_2_bits_satpFlushFirstFetchFault;
    r.exc.flush = in.io_enq_req_2_bits_flushPipe;
    r.exc.vset = in.io_enq_req_2_bits_isVset;
    r.exc.step = in.io_enq_req_2_bits_singleStep;
    r.exc.cross = in.io_enq_req_2_bits_crossPageIPFFix;
    r.exc.vec = (in.io_enq_req_2_bits_exceptionVec_0 << 0) | (in.io_enq_req_2_bits_exceptionVec_1 << 1) | (in.io_enq_req_2_bits_exceptionVec_2 << 2) | (in.io_enq_req_2_bits_exceptionVec_3 << 3) | (in.io_enq_req_2_bits_exceptionVec_12 << 12) | (in.io_enq_req_2_bits_exceptionVec_20 << 20) | (in.io_enq_req_2_bits_exceptionVec_22 << 22);
    r.exc.ftq = in.io_enq_req_2_bits_ftqPtr_value;
    r.exc.ptr = pointer(in.io_enq_req_2_bits_robIdx_flag, in.io_enq_req_2_bits_robIdx_value);
    r.vt.illegal = in.io_enq_req_2_bits_vpu_vill;
    r.vt.vma = in.io_enq_req_2_bits_vpu_vma;
    r.vt.vta = in.io_enq_req_2_bits_vpu_vta;
    r.vt.vsew = in.io_enq_req_2_bits_vpu_vsew;
    r.vt.vlmul = in.io_enq_req_2_bits_vpu_vlmul;
    r.spec.illegal = in.io_enq_req_2_bits_vpu_specVill;
    r.spec.vma = in.io_enq_req_2_bits_vpu_specVma;
    r.spec.vta = in.io_enq_req_2_bits_vpu_specVta;
    r.spec.vsew = in.io_enq_req_2_bits_vpu_specVsew;
    r.spec.vlmul = in.io_enq_req_2_bits_vpu_specVlmul;
    r.vt.vsetvl = bit(in.io_enq_req_2_bits_fuOpType, 6);
    const auto fu = in.io_enq_req_2_bits_fuType;
    const auto op = in.io_enq_req_2_bits_fuOpType;
    r.safe = (r.cold.commitType & 6u) != 2u && !r.cold.vset && !(fu & 0x20220u);
    r.store = bit(fu, 16);
    r.wfi = fu == 32 && op == 32 && !r.exc.vec && r.exc.trigger != 1;
    r.cold.hls = (fu == 0x8000u || fu == 0x10000u) && ((op >> 4) & 27u) == 1u;
    return r;
  }
  static inline Request request3(const In& in, bool accept) {
    Request r{};
    r.valid = in.io_enq_req_3_valid;
    r.first = in.io_enq_req_3_bits_firstUop;
    if (!r.valid || !accept) return r;
    r.last = in.io_enq_req_3_bits_lastUop;
    r.vls = in.io_enq_req_3_bits_vlsInstr;
    r.uops = in.io_enq_req_3_bits_numWB;
    r.itype = in.io_enq_req_3_bits_traceBlockInPipe_itype;
    r.backward = in.io_enq_req_3_bits_blockBackward;
    r.forward = in.io_enq_req_3_bits_waitForward;
    r.snap = in.io_enq_req_3_bits_snapshot;
    r.cold.commitType = in.io_enq_req_3_bits_commitType;
    r.cold.offset = in.io_enq_req_3_bits_ftqOffset;
    r.cold.retire = in.io_enq_req_3_bits_traceBlockInPipe_iretire;
    r.cold.lastSize = in.io_enq_req_3_bits_traceBlockInPipe_ilastsize;
    r.cold.size = in.io_enq_req_3_bits_instrSize;
    r.cold.rvc = in.io_enq_req_3_bits_preDecodeInfo_isRVC;
    r.cold.vset = in.io_enq_req_3_bits_isVset;
    r.cold.dirtyFs = in.io_enq_req_3_bits_dirtyFs;
    r.cold.flags = in.io_enq_req_3_bits_wfflags;
    r.cold.dirtyVs = in.io_enq_req_3_bits_dirtyVs;
    r.cold.ftq = in.io_enq_req_3_bits_ftqPtr_value | (in.io_enq_req_3_bits_ftqPtr_flag << 6);
    r.rename.ldest = in.io_enq_req_3_bits_ldest;
    r.rename.pdest = in.io_enq_req_3_bits_pdest;
    r.rename.rfWen = in.io_enq_req_3_bits_rfWen;
    r.rename.fpWen = in.io_enq_req_3_bits_fpWen;
    r.rename.vecWen = in.io_enq_req_3_bits_vecWen;
    r.rename.v0Wen = in.io_enq_req_3_bits_v0Wen;
    r.rename.vlWen = in.io_enq_req_3_bits_vlWen;
    r.rename.isMove = in.io_enq_req_3_bits_isMove;
    r.exc.offset = in.io_enq_req_3_bits_ftqOffset;
    r.exc.trigger = in.io_enq_req_3_bits_trigger;
    r.exc.has = in.io_enq_req_3_bits_hasException;
    r.exc.enq = in.io_enq_req_3_bits_hasException;
    r.exc.fetchMal = in.io_enq_req_3_bits_isFetchMalAddr;
    r.exc.fetchFault = in.io_enq_req_3_bits_satpFlushFirstFetchFault;
    r.exc.flush = in.io_enq_req_3_bits_flushPipe;
    r.exc.vset = in.io_enq_req_3_bits_isVset;
    r.exc.step = in.io_enq_req_3_bits_singleStep;
    r.exc.cross = in.io_enq_req_3_bits_crossPageIPFFix;
    r.exc.vec = (in.io_enq_req_3_bits_exceptionVec_0 << 0) | (in.io_enq_req_3_bits_exceptionVec_1 << 1) | (in.io_enq_req_3_bits_exceptionVec_2 << 2) | (in.io_enq_req_3_bits_exceptionVec_3 << 3) | (in.io_enq_req_3_bits_exceptionVec_12 << 12) | (in.io_enq_req_3_bits_exceptionVec_20 << 20) | (in.io_enq_req_3_bits_exceptionVec_22 << 22);
    r.exc.ftq = in.io_enq_req_3_bits_ftqPtr_value;
    r.exc.ptr = pointer(in.io_enq_req_3_bits_robIdx_flag, in.io_enq_req_3_bits_robIdx_value);
    r.vt.illegal = in.io_enq_req_3_bits_vpu_vill;
    r.vt.vma = in.io_enq_req_3_bits_vpu_vma;
    r.vt.vta = in.io_enq_req_3_bits_vpu_vta;
    r.vt.vsew = in.io_enq_req_3_bits_vpu_vsew;
    r.vt.vlmul = in.io_enq_req_3_bits_vpu_vlmul;
    r.spec.illegal = in.io_enq_req_3_bits_vpu_specVill;
    r.spec.vma = in.io_enq_req_3_bits_vpu_specVma;
    r.spec.vta = in.io_enq_req_3_bits_vpu_specVta;
    r.spec.vsew = in.io_enq_req_3_bits_vpu_specVsew;
    r.spec.vlmul = in.io_enq_req_3_bits_vpu_specVlmul;
    r.vt.vsetvl = bit(in.io_enq_req_3_bits_fuOpType, 6);
    const auto fu = in.io_enq_req_3_bits_fuType;
    const auto op = in.io_enq_req_3_bits_fuOpType;
    r.safe = (r.cold.commitType & 6u) != 2u && !r.cold.vset && !(fu & 0x20220u);
    r.store = bit(fu, 16);
    r.wfi = fu == 32 && op == 32 && !r.exc.vec && r.exc.trigger != 1;
    r.cold.hls = (fu == 0x8000u || fu == 0x10000u) && ((op >> 4) & 27u) == 1u;
    return r;
  }
  static inline Request request4(const In& in, bool accept) {
    Request r{};
    r.valid = in.io_enq_req_4_valid;
    r.first = in.io_enq_req_4_bits_firstUop;
    if (!r.valid || !accept) return r;
    r.last = in.io_enq_req_4_bits_lastUop;
    r.vls = in.io_enq_req_4_bits_vlsInstr;
    r.uops = in.io_enq_req_4_bits_numWB;
    r.itype = in.io_enq_req_4_bits_traceBlockInPipe_itype;
    r.backward = in.io_enq_req_4_bits_blockBackward;
    r.forward = in.io_enq_req_4_bits_waitForward;
    r.snap = in.io_enq_req_4_bits_snapshot;
    r.cold.commitType = in.io_enq_req_4_bits_commitType;
    r.cold.offset = in.io_enq_req_4_bits_ftqOffset;
    r.cold.retire = in.io_enq_req_4_bits_traceBlockInPipe_iretire;
    r.cold.lastSize = in.io_enq_req_4_bits_traceBlockInPipe_ilastsize;
    r.cold.size = in.io_enq_req_4_bits_instrSize;
    r.cold.rvc = in.io_enq_req_4_bits_preDecodeInfo_isRVC;
    r.cold.vset = in.io_enq_req_4_bits_isVset;
    r.cold.dirtyFs = in.io_enq_req_4_bits_dirtyFs;
    r.cold.flags = in.io_enq_req_4_bits_wfflags;
    r.cold.dirtyVs = in.io_enq_req_4_bits_dirtyVs;
    r.cold.ftq = in.io_enq_req_4_bits_ftqPtr_value | (in.io_enq_req_4_bits_ftqPtr_flag << 6);
    r.rename.ldest = in.io_enq_req_4_bits_ldest;
    r.rename.pdest = in.io_enq_req_4_bits_pdest;
    r.rename.rfWen = in.io_enq_req_4_bits_rfWen;
    r.rename.fpWen = in.io_enq_req_4_bits_fpWen;
    r.rename.vecWen = in.io_enq_req_4_bits_vecWen;
    r.rename.v0Wen = in.io_enq_req_4_bits_v0Wen;
    r.rename.vlWen = in.io_enq_req_4_bits_vlWen;
    r.rename.isMove = in.io_enq_req_4_bits_isMove;
    r.exc.offset = in.io_enq_req_4_bits_ftqOffset;
    r.exc.trigger = in.io_enq_req_4_bits_trigger;
    r.exc.has = in.io_enq_req_4_bits_hasException;
    r.exc.enq = in.io_enq_req_4_bits_hasException;
    r.exc.fetchMal = in.io_enq_req_4_bits_isFetchMalAddr;
    r.exc.fetchFault = in.io_enq_req_4_bits_satpFlushFirstFetchFault;
    r.exc.flush = in.io_enq_req_4_bits_flushPipe;
    r.exc.vset = in.io_enq_req_4_bits_isVset;
    r.exc.step = in.io_enq_req_4_bits_singleStep;
    r.exc.cross = in.io_enq_req_4_bits_crossPageIPFFix;
    r.exc.vec = (in.io_enq_req_4_bits_exceptionVec_0 << 0) | (in.io_enq_req_4_bits_exceptionVec_1 << 1) | (in.io_enq_req_4_bits_exceptionVec_2 << 2) | (in.io_enq_req_4_bits_exceptionVec_3 << 3) | (in.io_enq_req_4_bits_exceptionVec_12 << 12) | (in.io_enq_req_4_bits_exceptionVec_20 << 20) | (in.io_enq_req_4_bits_exceptionVec_22 << 22);
    r.exc.ftq = in.io_enq_req_4_bits_ftqPtr_value;
    r.exc.ptr = pointer(in.io_enq_req_4_bits_robIdx_flag, in.io_enq_req_4_bits_robIdx_value);
    r.vt.illegal = in.io_enq_req_4_bits_vpu_vill;
    r.vt.vma = in.io_enq_req_4_bits_vpu_vma;
    r.vt.vta = in.io_enq_req_4_bits_vpu_vta;
    r.vt.vsew = in.io_enq_req_4_bits_vpu_vsew;
    r.vt.vlmul = in.io_enq_req_4_bits_vpu_vlmul;
    r.spec.illegal = in.io_enq_req_4_bits_vpu_specVill;
    r.spec.vma = in.io_enq_req_4_bits_vpu_specVma;
    r.spec.vta = in.io_enq_req_4_bits_vpu_specVta;
    r.spec.vsew = in.io_enq_req_4_bits_vpu_specVsew;
    r.spec.vlmul = in.io_enq_req_4_bits_vpu_specVlmul;
    r.vt.vsetvl = bit(in.io_enq_req_4_bits_fuOpType, 6);
    const auto fu = in.io_enq_req_4_bits_fuType;
    const auto op = in.io_enq_req_4_bits_fuOpType;
    r.safe = (r.cold.commitType & 6u) != 2u && !r.cold.vset && !(fu & 0x20220u);
    r.store = bit(fu, 16);
    r.wfi = fu == 32 && op == 32 && !r.exc.vec && r.exc.trigger != 1;
    r.cold.hls = (fu == 0x8000u || fu == 0x10000u) && ((op >> 4) & 27u) == 1u;
    return r;
  }
  static inline Request request5(const In& in, bool accept) {
    Request r{};
    r.valid = in.io_enq_req_5_valid;
    r.first = in.io_enq_req_5_bits_firstUop;
    if (!r.valid || !accept) return r;
    r.last = in.io_enq_req_5_bits_lastUop;
    r.vls = in.io_enq_req_5_bits_vlsInstr;
    r.uops = in.io_enq_req_5_bits_numWB;
    r.itype = in.io_enq_req_5_bits_traceBlockInPipe_itype;
    r.backward = in.io_enq_req_5_bits_blockBackward;
    r.forward = in.io_enq_req_5_bits_waitForward;
    r.snap = in.io_enq_req_5_bits_snapshot;
    r.cold.commitType = in.io_enq_req_5_bits_commitType;
    r.cold.offset = in.io_enq_req_5_bits_ftqOffset;
    r.cold.retire = in.io_enq_req_5_bits_traceBlockInPipe_iretire;
    r.cold.lastSize = in.io_enq_req_5_bits_traceBlockInPipe_ilastsize;
    r.cold.size = in.io_enq_req_5_bits_instrSize;
    r.cold.rvc = in.io_enq_req_5_bits_preDecodeInfo_isRVC;
    r.cold.vset = in.io_enq_req_5_bits_isVset;
    r.cold.dirtyFs = in.io_enq_req_5_bits_dirtyFs;
    r.cold.flags = in.io_enq_req_5_bits_wfflags;
    r.cold.dirtyVs = in.io_enq_req_5_bits_dirtyVs;
    r.cold.ftq = in.io_enq_req_5_bits_ftqPtr_value | (in.io_enq_req_5_bits_ftqPtr_flag << 6);
    r.rename.ldest = in.io_enq_req_5_bits_ldest;
    r.rename.pdest = in.io_enq_req_5_bits_pdest;
    r.rename.rfWen = in.io_enq_req_5_bits_rfWen;
    r.rename.fpWen = in.io_enq_req_5_bits_fpWen;
    r.rename.vecWen = in.io_enq_req_5_bits_vecWen;
    r.rename.v0Wen = in.io_enq_req_5_bits_v0Wen;
    r.rename.vlWen = in.io_enq_req_5_bits_vlWen;
    r.rename.isMove = in.io_enq_req_5_bits_isMove;
    r.exc.offset = in.io_enq_req_5_bits_ftqOffset;
    r.exc.trigger = in.io_enq_req_5_bits_trigger;
    r.exc.has = in.io_enq_req_5_bits_hasException;
    r.exc.enq = in.io_enq_req_5_bits_hasException;
    r.exc.fetchMal = in.io_enq_req_5_bits_isFetchMalAddr;
    r.exc.fetchFault = in.io_enq_req_5_bits_satpFlushFirstFetchFault;
    r.exc.flush = in.io_enq_req_5_bits_flushPipe;
    r.exc.vset = in.io_enq_req_5_bits_isVset;
    r.exc.step = in.io_enq_req_5_bits_singleStep;
    r.exc.cross = in.io_enq_req_5_bits_crossPageIPFFix;
    r.exc.vec = (in.io_enq_req_5_bits_exceptionVec_0 << 0) | (in.io_enq_req_5_bits_exceptionVec_1 << 1) | (in.io_enq_req_5_bits_exceptionVec_2 << 2) | (in.io_enq_req_5_bits_exceptionVec_3 << 3) | (in.io_enq_req_5_bits_exceptionVec_12 << 12) | (in.io_enq_req_5_bits_exceptionVec_20 << 20) | (in.io_enq_req_5_bits_exceptionVec_22 << 22);
    r.exc.ftq = in.io_enq_req_5_bits_ftqPtr_value;
    r.exc.ptr = pointer(in.io_enq_req_5_bits_robIdx_flag, in.io_enq_req_5_bits_robIdx_value);
    r.vt.illegal = in.io_enq_req_5_bits_vpu_vill;
    r.vt.vma = in.io_enq_req_5_bits_vpu_vma;
    r.vt.vta = in.io_enq_req_5_bits_vpu_vta;
    r.vt.vsew = in.io_enq_req_5_bits_vpu_vsew;
    r.vt.vlmul = in.io_enq_req_5_bits_vpu_vlmul;
    r.spec.illegal = in.io_enq_req_5_bits_vpu_specVill;
    r.spec.vma = in.io_enq_req_5_bits_vpu_specVma;
    r.spec.vta = in.io_enq_req_5_bits_vpu_specVta;
    r.spec.vsew = in.io_enq_req_5_bits_vpu_specVsew;
    r.spec.vlmul = in.io_enq_req_5_bits_vpu_specVlmul;
    r.vt.vsetvl = bit(in.io_enq_req_5_bits_fuOpType, 6);
    const auto fu = in.io_enq_req_5_bits_fuType;
    const auto op = in.io_enq_req_5_bits_fuOpType;
    r.safe = (r.cold.commitType & 6u) != 2u && !r.cold.vset && !(fu & 0x20220u);
    r.store = bit(fu, 16);
    r.wfi = fu == 32 && op == 32 && !r.exc.vec && r.exc.trigger != 1;
    r.cold.hls = (fu == 0x8000u || fu == 0x10000u) && ((op >> 4) & 27u) == 1u;
    return r;
  }
  static inline void readWritebacks(const In& in, PreNext& p) {
    if (in.io_exuWriteback_0_valid) {
      p.wbMask |= 1u << 0;
      p.wb[0] = {in.io_exuWriteback_0_bits_robIdx_value, in.io_writebackNums_0_bits,
                  0 ? unsigned(0) : 0u, false, 0 != 0, 0 != 0};
    }
    if (in.io_exuWriteback_1_valid) {
      p.wbMask |= 1u << 1;
      p.wb[1] = {in.io_exuWriteback_1_bits_robIdx_value, in.io_writebackNums_1_bits,
                  0 ? unsigned(0) : 0u, false, in.io_exuWriteback_1_bits_redirect_bits_cfiUpdate_taken != 0, 0 != 0};
    }
    if (in.io_exuWriteback_2_valid) {
      p.wbMask |= 1u << 2;
      p.wb[2] = {in.io_exuWriteback_2_bits_robIdx_value, in.io_writebackNums_2_bits,
                  0 ? unsigned(0) : 0u, false, 0 != 0, 0 != 0};
    }
    if (in.io_exuWriteback_3_valid) {
      p.wbMask |= 1u << 3;
      p.wb[3] = {in.io_exuWriteback_3_bits_robIdx_value, in.io_writebackNums_3_bits,
                  0 ? unsigned(0) : 0u, false, in.io_exuWriteback_3_bits_redirect_bits_cfiUpdate_taken != 0, 0 != 0};
    }
    if (in.io_exuWriteback_4_valid) {
      p.wbMask |= 1u << 4;
      p.wb[4] = {in.io_exuWriteback_4_bits_robIdx_value, in.io_writebackNums_4_bits,
                  0 ? unsigned(0) : 0u, false, 0 != 0, 0 != 0};
    }
    if (in.io_exuWriteback_5_valid) {
      p.wbMask |= 1u << 5;
      p.wb[5] = {in.io_exuWriteback_5_bits_robIdx_value, in.io_writebackNums_5_bits,
                  in.io_exuWriteback_5_bits_wflags ? unsigned(in.io_exuWriteback_5_bits_fflags) : 0u, false, in.io_exuWriteback_5_bits_redirect_bits_cfiUpdate_taken != 0, 0 != 0};
    }
    if (in.io_exuWriteback_6_valid) {
      p.wbMask |= 1u << 6;
      p.wb[6] = {in.io_exuWriteback_6_bits_robIdx_value, in.io_writebackNums_6_bits,
                  0 ? unsigned(0) : 0u, false, 0 != 0, 0 != 0};
    }
    if (in.io_exuWriteback_7_valid) {
      p.wbMask |= 1u << 7;
      p.wb[7] = {in.io_exuWriteback_7_bits_robIdx_value, in.io_writebackNums_7_bits,
                  0 ? unsigned(0) : 0u, false, 0 != 0, 0 != 0};
    }
    if (in.io_exuWriteback_8_valid) {
      p.wbMask |= 1u << 8;
      p.wb[8] = {in.io_exuWriteback_8_bits_robIdx_value, in.io_writebackNums_8_bits,
                  in.io_exuWriteback_8_bits_wflags ? unsigned(in.io_exuWriteback_8_bits_fflags) : 0u, false, 0 != 0, 0 != 0};
    }
    if (in.io_exuWriteback_9_valid) {
      p.wbMask |= 1u << 9;
      p.wb[9] = {in.io_exuWriteback_9_bits_robIdx_value, in.io_writebackNums_9_bits,
                  in.io_exuWriteback_9_bits_wflags ? unsigned(in.io_exuWriteback_9_bits_fflags) : 0u, false, 0 != 0, 0 != 0};
    }
    if (in.io_exuWriteback_10_valid) {
      p.wbMask |= 1u << 10;
      p.wb[10] = {in.io_exuWriteback_10_bits_robIdx_value, in.io_writebackNums_10_bits,
                  in.io_exuWriteback_10_bits_wflags ? unsigned(in.io_exuWriteback_10_bits_fflags) : 0u, false, 0 != 0, 0 != 0};
    }
    if (in.io_exuWriteback_11_valid) {
      p.wbMask |= 1u << 11;
      p.wb[11] = {in.io_exuWriteback_11_bits_robIdx_value, in.io_writebackNums_11_bits,
                  in.io_exuWriteback_11_bits_wflags ? unsigned(in.io_exuWriteback_11_bits_fflags) : 0u, false, 0 != 0, 0 != 0};
    }
    if (in.io_exuWriteback_12_valid) {
      p.wbMask |= 1u << 12;
      p.wb[12] = {in.io_exuWriteback_12_bits_robIdx_value, in.io_writebackNums_12_bits,
                  in.io_exuWriteback_12_bits_wflags ? unsigned(in.io_exuWriteback_12_bits_fflags) : 0u, false, 0 != 0, 0 != 0};
    }
    if (in.io_exuWriteback_13_valid) {
      p.wbMask |= 1u << 13;
      p.wb[13] = {in.io_exuWriteback_13_bits_robIdx_value, in.io_writebackNums_13_bits,
                  in.io_exuWriteback_13_bits_wflags ? unsigned(in.io_exuWriteback_13_bits_fflags) : 0u, false, 0 != 0, in.io_exuWriteback_13_bits_vxsat != 0};
    }
    if (in.io_exuWriteback_14_valid) {
      p.wbMask |= 1u << 14;
      p.wb[14] = {in.io_exuWriteback_14_bits_robIdx_value, in.io_writebackNums_14_bits,
                  in.io_exuWriteback_14_bits_wflags ? unsigned(in.io_exuWriteback_14_bits_fflags) : 0u, false, 0 != 0, 0 != 0};
    }
    if (in.io_exuWriteback_15_valid) {
      p.wbMask |= 1u << 15;
      p.wb[15] = {in.io_exuWriteback_15_bits_robIdx_value, in.io_writebackNums_15_bits,
                  in.io_exuWriteback_15_bits_wflags ? unsigned(in.io_exuWriteback_15_bits_fflags) : 0u, false, 0 != 0, in.io_exuWriteback_15_bits_vxsat != 0};
    }
    if (in.io_exuWriteback_16_valid) {
      p.wbMask |= 1u << 16;
      p.wb[16] = {in.io_exuWriteback_16_bits_robIdx_value, in.io_writebackNums_16_bits,
                  in.io_exuWriteback_16_bits_wflags ? unsigned(in.io_exuWriteback_16_bits_fflags) : 0u, false, 0 != 0, 0 != 0};
    }
    if (in.io_exuWriteback_17_valid) {
      p.wbMask |= 1u << 17;
      p.wb[17] = {in.io_exuWriteback_17_bits_robIdx_value, in.io_writebackNums_17_bits,
                  in.io_exuWriteback_17_bits_wflags ? unsigned(in.io_exuWriteback_17_bits_fflags) : 0u, false, 0 != 0, 0 != 0};
    }
    if (in.io_exuWriteback_18_valid) {
      p.wbMask |= 1u << 18;
      p.wb[18] = {in.io_exuWriteback_18_bits_robIdx_value, in.io_writebackNums_18_bits,
                  0 ? unsigned(0) : 0u, false, 0 != 0, 0 != 0};
    }
    if (in.io_exuWriteback_19_valid) {
      p.wbMask |= 1u << 19;
      p.wb[19] = {in.io_exuWriteback_19_bits_robIdx_value, in.io_writebackNums_19_bits,
                  0 ? unsigned(0) : 0u, false, 0 != 0, 0 != 0};
    }
    if (in.io_exuWriteback_20_valid) {
      p.wbMask |= 1u << 20;
      p.wb[20] = {in.io_exuWriteback_20_bits_robIdx_value, in.io_writebackNums_20_bits,
                  0 ? unsigned(0) : 0u, false, 0 != 0, 0 != 0};
    }
    if (in.io_exuWriteback_21_valid) {
      p.wbMask |= 1u << 21;
      p.wb[21] = {in.io_exuWriteback_21_bits_robIdx_value, in.io_writebackNums_21_bits,
                  0 ? unsigned(0) : 0u, false, 0 != 0, 0 != 0};
    }
    if (in.io_exuWriteback_22_valid) {
      p.wbMask |= 1u << 22;
      p.wb[22] = {in.io_exuWriteback_22_bits_robIdx_value, in.io_writebackNums_22_bits,
                  0 ? unsigned(0) : 0u, false, 0 != 0, 0 != 0};
    }
    if (in.io_exuWriteback_23_valid) {
      p.wbMask |= 1u << 23;
      p.wb[23] = {in.io_exuWriteback_23_bits_robIdx_value, in.io_writebackNums_23_bits,
                  0 ? unsigned(0) : 0u, false, 0 != 0, 0 != 0};
    }
    if (in.io_exuWriteback_24_valid) {
      p.wbMask |= 1u << 24;
      p.wb[24] = {in.io_exuWriteback_24_bits_robIdx_value, in.io_writebackNums_24_bits,
                  0 ? unsigned(0) : 0u, false, 0 != 0, 0 != 0};
    }
    if (in.io_exuWriteback_25_valid) {
      p.wbMask |= 1u << 25;
      p.wb[25] = {in.io_exuWriteback_25_bits_robIdx_value, 0,
                  0 ? unsigned(0) : 0u, true, 0 != 0, 0 != 0};
    }
    if (in.io_exuWriteback_26_valid) {
      p.wbMask |= 1u << 26;
      p.wb[26] = {in.io_exuWriteback_26_bits_robIdx_value, 0,
                  0 ? unsigned(0) : 0u, true, 0 != 0, 0 != 0};
    }
    if (in.io_writeback_7_valid) {
      p.excWbMask |= 1u << 0;
      auto& w = p.excWb[0];
      auto& x = w.exc;
      w.flush = in.io_writebackNeedFlush_0;
      x.trigger = 15;
      x.ptr = pointer(in.io_writeback_7_bits_robIdx_flag, in.io_writeback_7_bits_robIdx_value);
      x.vec = (in.io_writeback_7_bits_exceptionVec_2 << 2) | (in.io_writeback_7_bits_exceptionVec_3 << 3) | (in.io_writeback_7_bits_exceptionVec_8 << 8) | (in.io_writeback_7_bits_exceptionVec_9 << 9) | (in.io_writeback_7_bits_exceptionVec_10 << 10) | (in.io_writeback_7_bits_exceptionVec_11 << 11) | (in.io_writeback_7_bits_exceptionVec_22 << 22);
      x.has = x.vec != 0;
      x.flush = in.io_writeback_7_bits_flushPipe;
      x.satp = in.io_writeback_7_bits_satpFlushPipe;
      w.valid = x.has || x.flush || x.replay || x.trigger == 1;
    }
    if (in.io_writeback_13_valid) {
      p.excWbMask |= 1u << 1;
      auto& w = p.excWb[1];
      auto& x = w.exc;
      w.flush = in.io_writebackNeedFlush_1;
      x.trigger = 15;
      x.ptr = pointer(in.io_writeback_13_bits_robIdx_flag, in.io_writeback_13_bits_robIdx_value);
      x.vec = (in.io_writeback_13_bits_exceptionVec_2 << 2);
      x.has = x.vec != 0;
      w.valid = x.has || x.flush || x.replay || x.trigger == 1;
    }
    if (in.io_writeback_14_valid) {
      p.excWbMask |= 1u << 2;
      auto& w = p.excWb[2];
      auto& x = w.exc;
      w.flush = in.io_writebackNeedFlush_2;
      x.trigger = 15;
      x.ptr = pointer(in.io_writeback_14_bits_robIdx_flag, in.io_writeback_14_bits_robIdx_value);
      x.vec = (in.io_writeback_14_bits_exceptionVec_2 << 2);
      x.has = x.vec != 0;
      w.valid = x.has || x.flush || x.replay || x.trigger == 1;
    }
    if (in.io_writeback_18_valid) {
      p.excWbMask |= 1u << 3;
      auto& w = p.excWb[3];
      auto& x = w.exc;
      w.flush = in.io_writebackNeedFlush_6;
      x.ptr = pointer(in.io_writeback_18_bits_robIdx_flag, in.io_writeback_18_bits_robIdx_value);
      x.vec = (in.io_writeback_18_bits_exceptionVec_0 << 0) | (in.io_writeback_18_bits_exceptionVec_1 << 1) | (in.io_writeback_18_bits_exceptionVec_2 << 2) | (in.io_writeback_18_bits_exceptionVec_3 << 3) | (in.io_writeback_18_bits_exceptionVec_4 << 4) | (in.io_writeback_18_bits_exceptionVec_5 << 5) | (in.io_writeback_18_bits_exceptionVec_6 << 6) | (in.io_writeback_18_bits_exceptionVec_7 << 7) | (in.io_writeback_18_bits_exceptionVec_8 << 8) | (in.io_writeback_18_bits_exceptionVec_9 << 9) | (in.io_writeback_18_bits_exceptionVec_10 << 10) | (in.io_writeback_18_bits_exceptionVec_11 << 11) | (in.io_writeback_18_bits_exceptionVec_12 << 12) | (in.io_writeback_18_bits_exceptionVec_13 << 13) | (in.io_writeback_18_bits_exceptionVec_14 << 14) | (in.io_writeback_18_bits_exceptionVec_15 << 15) | (in.io_writeback_18_bits_exceptionVec_16 << 16) | (in.io_writeback_18_bits_exceptionVec_17 << 17) | (in.io_writeback_18_bits_exceptionVec_18 << 18) | (in.io_writeback_18_bits_exceptionVec_19 << 19) | (in.io_writeback_18_bits_exceptionVec_20 << 20) | (in.io_writeback_18_bits_exceptionVec_21 << 21) | (in.io_writeback_18_bits_exceptionVec_22 << 22) | (in.io_writeback_18_bits_exceptionVec_23 << 23);
      x.has = x.vec != 0;
      x.trigger = in.io_writeback_18_bits_trigger;
      x.flush = in.io_writeback_18_bits_flushPipe;
      w.valid = x.has || x.flush || x.replay || x.trigger == 1;
    }
    if (in.io_writeback_19_valid) {
      p.excWbMask |= 1u << 4;
      auto& w = p.excWb[4];
      auto& x = w.exc;
      w.flush = in.io_writebackNeedFlush_7;
      x.ptr = pointer(in.io_writeback_19_bits_robIdx_flag, in.io_writeback_19_bits_robIdx_value);
      x.vec = (in.io_writeback_19_bits_exceptionVec_3 << 3) | (in.io_writeback_19_bits_exceptionVec_6 << 6) | (in.io_writeback_19_bits_exceptionVec_7 << 7) | (in.io_writeback_19_bits_exceptionVec_15 << 15) | (in.io_writeback_19_bits_exceptionVec_19 << 19) | (in.io_writeback_19_bits_exceptionVec_23 << 23);
      x.has = x.vec != 0;
      x.trigger = in.io_writeback_19_bits_trigger;
      w.valid = x.has || x.flush || x.replay || x.trigger == 1;
    }
    if (in.io_writeback_20_valid) {
      p.excWbMask |= 1u << 5;
      auto& w = p.excWb[5];
      auto& x = w.exc;
      w.flush = in.io_writebackNeedFlush_8;
      x.ptr = pointer(in.io_writeback_20_bits_robIdx_flag, in.io_writeback_20_bits_robIdx_value);
      x.vec = (in.io_writeback_20_bits_exceptionVec_0 << 0) | (in.io_writeback_20_bits_exceptionVec_1 << 1) | (in.io_writeback_20_bits_exceptionVec_2 << 2) | (in.io_writeback_20_bits_exceptionVec_3 << 3) | (in.io_writeback_20_bits_exceptionVec_4 << 4) | (in.io_writeback_20_bits_exceptionVec_5 << 5) | (in.io_writeback_20_bits_exceptionVec_6 << 6) | (in.io_writeback_20_bits_exceptionVec_7 << 7) | (in.io_writeback_20_bits_exceptionVec_8 << 8) | (in.io_writeback_20_bits_exceptionVec_9 << 9) | (in.io_writeback_20_bits_exceptionVec_10 << 10) | (in.io_writeback_20_bits_exceptionVec_11 << 11) | (in.io_writeback_20_bits_exceptionVec_12 << 12) | (in.io_writeback_20_bits_exceptionVec_13 << 13) | (in.io_writeback_20_bits_exceptionVec_14 << 14) | (in.io_writeback_20_bits_exceptionVec_15 << 15) | (in.io_writeback_20_bits_exceptionVec_16 << 16) | (in.io_writeback_20_bits_exceptionVec_17 << 17) | (in.io_writeback_20_bits_exceptionVec_18 << 18) | (in.io_writeback_20_bits_exceptionVec_19 << 19) | (in.io_writeback_20_bits_exceptionVec_20 << 20) | (in.io_writeback_20_bits_exceptionVec_21 << 21) | (in.io_writeback_20_bits_exceptionVec_22 << 22) | (in.io_writeback_20_bits_exceptionVec_23 << 23);
      x.has = x.vec != 0;
      x.trigger = in.io_writeback_20_bits_trigger;
      x.flush = in.io_writeback_20_bits_flushPipe;
      x.replay = in.io_writeback_20_bits_replay;
      w.valid = x.has || x.flush || x.replay || x.trigger == 1;
    }
    if (in.io_writeback_21_valid) {
      p.excWbMask |= 1u << 6;
      auto& w = p.excWb[6];
      auto& x = w.exc;
      w.flush = in.io_writebackNeedFlush_9;
      x.ptr = pointer(in.io_writeback_21_bits_robIdx_flag, in.io_writeback_21_bits_robIdx_value);
      x.vec = (in.io_writeback_21_bits_exceptionVec_3 << 3) | (in.io_writeback_21_bits_exceptionVec_4 << 4) | (in.io_writeback_21_bits_exceptionVec_5 << 5) | (in.io_writeback_21_bits_exceptionVec_13 << 13) | (in.io_writeback_21_bits_exceptionVec_19 << 19) | (in.io_writeback_21_bits_exceptionVec_21 << 21);
      x.has = x.vec != 0;
      x.trigger = in.io_writeback_21_bits_trigger;
      x.flush = in.io_writeback_21_bits_flushPipe;
      x.replay = in.io_writeback_21_bits_replay;
      w.valid = x.has || x.flush || x.replay || x.trigger == 1;
    }
    if (in.io_writeback_22_valid) {
      p.excWbMask |= 1u << 7;
      auto& w = p.excWb[7];
      auto& x = w.exc;
      w.flush = in.io_writebackNeedFlush_10;
      x.ptr = pointer(in.io_writeback_22_bits_robIdx_flag, in.io_writeback_22_bits_robIdx_value);
      x.vec = (in.io_writeback_22_bits_exceptionVec_3 << 3) | (in.io_writeback_22_bits_exceptionVec_4 << 4) | (in.io_writeback_22_bits_exceptionVec_5 << 5) | (in.io_writeback_22_bits_exceptionVec_13 << 13) | (in.io_writeback_22_bits_exceptionVec_19 << 19) | (in.io_writeback_22_bits_exceptionVec_21 << 21);
      x.has = x.vec != 0;
      x.trigger = in.io_writeback_22_bits_trigger;
      x.flush = in.io_writeback_22_bits_flushPipe;
      x.replay = in.io_writeback_22_bits_replay;
      w.valid = x.has || x.flush || x.replay || x.trigger == 1;
    }
    if (in.io_writeback_23_valid) {
      p.excWbMask |= 1u << 8;
      auto& w = p.excWb[8];
      auto& x = w.exc;
      w.flush = in.io_writebackNeedFlush_11;
      x.ptr = pointer(in.io_writeback_23_bits_robIdx_flag, in.io_writeback_23_bits_robIdx_value);
      x.vec = (in.io_writeback_23_bits_exceptionVec_0 << 0) | (in.io_writeback_23_bits_exceptionVec_1 << 1) | (in.io_writeback_23_bits_exceptionVec_2 << 2) | (in.io_writeback_23_bits_exceptionVec_3 << 3) | (in.io_writeback_23_bits_exceptionVec_4 << 4) | (in.io_writeback_23_bits_exceptionVec_5 << 5) | (in.io_writeback_23_bits_exceptionVec_6 << 6) | (in.io_writeback_23_bits_exceptionVec_7 << 7) | (in.io_writeback_23_bits_exceptionVec_8 << 8) | (in.io_writeback_23_bits_exceptionVec_9 << 9) | (in.io_writeback_23_bits_exceptionVec_10 << 10) | (in.io_writeback_23_bits_exceptionVec_11 << 11) | (in.io_writeback_23_bits_exceptionVec_12 << 12) | (in.io_writeback_23_bits_exceptionVec_13 << 13) | (in.io_writeback_23_bits_exceptionVec_14 << 14) | (in.io_writeback_23_bits_exceptionVec_15 << 15) | (in.io_writeback_23_bits_exceptionVec_16 << 16) | (in.io_writeback_23_bits_exceptionVec_17 << 17) | (in.io_writeback_23_bits_exceptionVec_18 << 18) | (in.io_writeback_23_bits_exceptionVec_19 << 19) | (in.io_writeback_23_bits_exceptionVec_20 << 20) | (in.io_writeback_23_bits_exceptionVec_21 << 21) | (in.io_writeback_23_bits_exceptionVec_22 << 22) | (in.io_writeback_23_bits_exceptionVec_23 << 23);
      x.has = x.vec != 0;
      x.trigger = in.io_writeback_23_bits_trigger;
      x.flush = in.io_writeback_23_bits_flushPipe;
      x.replay = in.io_writeback_23_bits_replay;
      x.vecLoad = in.io_writeback_23_bits_vls_isVecLoad;
      x.vlm = in.io_writeback_23_bits_vls_isVlm;
      x.stride = in.io_writeback_23_bits_vls_isStrided;
      x.indexed = in.io_writeback_23_bits_vls_isIndexed;
      x.whole = in.io_writeback_23_bits_vls_isWhole;
      x.nf = in.io_writeback_23_bits_vls_vpu_nf;
      x.vsew = in.io_writeback_23_bits_vls_vpu_vsew;
      x.veew = in.io_writeback_23_bits_vls_vpu_veew;
      x.vlmul = in.io_writeback_23_bits_vls_vpu_vlmul;
      x.vstart = in.io_writeback_23_bits_vls_vpu_vstart;
      x.vuop = in.io_writeback_23_bits_vls_vpu_vuopIdx;
      x.startEn = x.has || x.trigger == 1;
      w.valid = x.has || x.flush || x.replay || x.trigger == 1;
    }
    if (in.io_writeback_24_valid) {
      p.excWbMask |= 1u << 9;
      auto& w = p.excWb[9];
      auto& x = w.exc;
      w.flush = in.io_writebackNeedFlush_12;
      x.ptr = pointer(in.io_writeback_24_bits_robIdx_flag, in.io_writeback_24_bits_robIdx_value);
      x.vec = (in.io_writeback_24_bits_exceptionVec_3 << 3) | (in.io_writeback_24_bits_exceptionVec_4 << 4) | (in.io_writeback_24_bits_exceptionVec_5 << 5) | (in.io_writeback_24_bits_exceptionVec_6 << 6) | (in.io_writeback_24_bits_exceptionVec_7 << 7) | (in.io_writeback_24_bits_exceptionVec_13 << 13) | (in.io_writeback_24_bits_exceptionVec_15 << 15) | (in.io_writeback_24_bits_exceptionVec_19 << 19) | (in.io_writeback_24_bits_exceptionVec_21 << 21) | (in.io_writeback_24_bits_exceptionVec_23 << 23);
      x.has = x.vec != 0;
      x.trigger = in.io_writeback_24_bits_trigger;
      x.flush = in.io_writeback_24_bits_flushPipe;
      x.replay = in.io_writeback_24_bits_replay;
      x.vecLoad = in.io_writeback_24_bits_vls_isVecLoad;
      x.vlm = in.io_writeback_24_bits_vls_isVlm;
      x.stride = in.io_writeback_24_bits_vls_isStrided;
      x.indexed = in.io_writeback_24_bits_vls_isIndexed;
      x.whole = in.io_writeback_24_bits_vls_isWhole;
      x.nf = in.io_writeback_24_bits_vls_vpu_nf;
      x.vsew = in.io_writeback_24_bits_vls_vpu_vsew;
      x.veew = in.io_writeback_24_bits_vls_vpu_veew;
      x.vlmul = in.io_writeback_24_bits_vls_vpu_vlmul;
      x.vstart = in.io_writeback_24_bits_vls_vpu_vstart;
      x.vuop = in.io_writeback_24_bits_vls_vpu_vuopIdx;
      x.startEn = x.has || x.trigger == 1;
      w.valid = x.has || x.flush || x.replay || x.trigger == 1;
    }
  }

  static inline bool writesRename(const Rename& r) {
    return r.rfWen || r.fpWen || r.vecWen || r.v0Wen || r.vlWen;
  }
  static inline unsigned computeDeq(const Q& q, const Tmp& t) {
    const auto& h = group(q, q.deq);
    const auto& e = q.excCurrent;
    const bool irq = q.intr && !q.forward && h.safe;
    const bool exc = h.done && q.excValid && e.ptr == q.deq &&
                     (e.has || e.step || e.replay || e.trigger == 1);
    if (!t.commit || (h.valid && (irq || exc))) return q.deq;
    bool one = q.intr;
    unsigned ready = q.committed;
    for (unsigned i = 0; i < 8; ++i) {
      const auto& g = group(q, i);
      one |= g.valid && g.needFlush;
      ready |= (g.valid && g.done) ? 1u << i : 0u;
    }
    const unsigned lane = q.deq & 7u;
    if (one && !bit(ready, lane)) return q.deq;
    const unsigned steps = one ? lane + 1 : chisel::PriorityEncoder<9>((~ready & 255u) | 256u);
    return advance(lineHead(q.deq), steps);
  }

  static inline PreNext computePre(const In& in, const Q& q, const Tmp& t, const Request (&req)[6]) {
    PreNext p{};
    p.reset = in.reset;
    p.redirect = in.io_redirect_valid;
    p.level = in.io_redirect_bits_level;
    p.redirectPtr = pointer(in.io_redirect_bits_robIdx_flag, in.io_redirect_bits_robIdx_value);
    p.useSnapshot = in.io_snpt_useSnpt;
    p.snapshotSelect = in.io_snpt_snptSelect;
    p.snapshotDeq = in.io_snpt_snptDeq;
    p.snapshotFlush = in.io_snpt_flushVec_0 | (in.io_snpt_flushVec_1 << 1) |
                      (in.io_snpt_flushVec_2 << 2) | (in.io_snpt_flushVec_3 << 3);
    p.commitMask = t.commit ? t.commitMask : 0;
    p.commitLine = t.commit ? t.commitLine : 0;
    p.allCommitted = bit(p.commitLine, 7);
    unsigned dispatch = 0, firstCount = 0, renCount = 0, vtCount = 0;
    for (unsigned i = 0; i < 6; ++i) {
      const auto& r = req[i];
      p.req[i] = r;
      firstCount += r.valid && r.first;
      if (!t.accept || !r.valid) continue;
      p.accepted |= 1u << i;
      if (r.snap) p.snapshotEnq = true;
      if (r.first) {
        p.first |= 1u << i;
        p.alloc[i] = index(advance(q.enq, dispatch++));
      }
      if (writesRename(r.rename)) {
        p.renMask |= 1u << i;
        p.renAddr[i] = (q.rab.enq + renCount++) & 255u;
      }
      if (r.cold.vset && r.last) {
        p.vtMask |= 1u << i;
        p.vtAddr[i] = (q.vt.enq + vtCount++) & 63u;
      }
    }
    if (p.accepted) p.snapshotType = req[chisel::PriorityEncoder<6>(p.accepted)].spec;
    readWritebacks(in, p);
    p.deq = computeDeq(q, t);
    const bool ptrAccept = q.allow && q.rab.allow && !q.rab.state &&
                           !q.backward && !in.io_fromVecExcpMod_busy;
    p.enq = p.redirect ? advance(p.redirectPtr, !p.level) : advance(q.enq, ptrAccept ? firstCount : 0u);
    const bool finished = after(q.walkTrue, q.lastWalk);
    p.walkEnd = q.walkingState && finished;
    p.walk = q.walk;
    p.walkTrue = q.walkTrue;
    p.lastWalk = q.lastWalk;
    if (p.redirect) {
      p.walkTrue = p.useSnapshot ? q.robSnap.data[p.snapshotSelect] : p.deq;
      p.walk = lineHead(p.walkTrue);
      p.lastWalk = p.level ? previous(p.redirectPtr) : p.redirectPtr;
    } else if (q.walkingState && !finished) {
      p.walk = advance(q.walk, 8);
      p.walkTrue = p.walk;
    }
    if (!p.redirect && !q.redirected && q.walkingState) {
      for (unsigned i = 0; i < 8; ++i) {
        if (!bit(q.skipWalk, i) && !after(advance(q.walking, i), q.lastWalk)) p.walkMask |= 1u << i;
      }
    }
    unsigned rdCommit = 0, rdWalk = 0, vtCommit = 0, vtWalk = 0;
    const unsigned commitEnd = p.commitLine ? last(p.commitLine | q.committed) + 1 : 0;
    const unsigned walkEnd = q.walkingState && (p.walkMask | q.skipWalk) ? last(p.walkMask | q.skipWalk) + 1 : 0;
    for (unsigned i = 0; i < 8; ++i) {
      const auto& g = group(q, i);
      if (i < commitEnd && !bit(q.committed, i)) rdCommit += g.realDestSize;
      if (i < walkEnd && !bit(q.skipWalk, i)) rdWalk += g.realDestSize;
      vtCommit += bit(p.commitMask, i) && group(q, advance(q.deq, i)).cold.vset;
      vtWalk += bit(p.walkMask, i) && group(q, advance(q.walk, i)).cold.vset;
    }
    if (q.vlsCommit) rdCommit = q.vlsSize;
    p.rab = bufferNext(q.rab, rdCommit & 255u, rdWalk & 255u, renCount, q.rabSnap.data[p.snapshotSelect], 6, 256, p, false);
    p.vt = bufferNext(q.vt, vtCommit, vtWalk, vtCount, q.vtSnap.data[p.snapshotSelect], 8, 64, p, true);
    p.walking = p.redirect || q.redirected || (q.walkingState && !(finished && p.rab.walkEnd && p.vt.walkEnd));
    p.row = q.row;
    if (p.redirect) p.row = index(p.walk) >> 3;
    else if (q.walkingState && after(advance(q.walk, 8), q.lastWalk)) p.row = index(q.deq) >> 3;
    else if (p.allCommitted || q.walkingState) p.row = q.row == 19 ? 0 : q.row + 1;
    return p;
  }

  template<int B> static constexpr unsigned rowBit(unsigned slot) {
    return (slot & 7u) == B && slot < 160 ? 1u << (slot >> 3) : 0;
  }
  template<int B> static constexpr unsigned beforeSlot(unsigned slot) {
    return low(atMost((slot + 7u - B) >> 3, 20));
  }
  template<int B> static inline unsigned allocationMask(const PreNext& p) {
    unsigned mask = 0;
    LLMCPP_FOR_EACH_BIT(i, 6, p.first) { mask |= rowBit<B>(p.alloc[i]); }
    return mask;
  }
  template<int B> static inline unsigned flushWbMask(const PreNext& p) {
    unsigned mask = 0;
    LLMCPP_FOR_EACH_BIT(i, 10, p.excWbMask) {
      if (p.excWb[i].flush) mask |= rowBit<B>(index(p.excWb[i].exc.ptr));
    }
    return mask;
  }
  template<int B> static inline void nextEntryValidBank(const Q& q, const PreNext& p, D& d) {
    const unsigned alloc = p.redirect ? 0 : allocationMask<B>(p);
    unsigned commits = 0;
    LLMCPP_FOR_EACH_BIT(i, 8, p.commitMask) { commits |= rowBit<B>(index(advance(q.deq, i))); }
    unsigned redirect = 0;
    if (q.redirected) {
      const unsigned afterBegin = ~beforeSlot<B>(q.redirectBegin + 1) & 0xfffffu;
      const unsigned beforeEnd = beforeSlot<B>(q.redirectEnd);
      redirect = q.redirectAll ? 0xfffffu :
                 q.redirectEnd > q.redirectBegin ? afterBegin & beforeEnd : afterBegin | beforeEnd;
    }
    d.valid[B] = p.reset ? 0 : ((q.valid[B] & ~redirect) | alloc) & ~commits;
  }
  template<int B> static inline void nextEntryColdBank(const Q&, const PreNext& p, D& d) {
    if (p.redirect) return;
    LLMCPP_FOR_EACH_BIT(i, 6, p.first) {
      if (rowBit<B>(p.alloc[i])) bankWrite<B>(d).cold.write(p.alloc[i] >> 3, p.req[i].cold);
    }
  }
  template<int B> static inline void nextEntryPlanesBank(const Q& q, const PreNext& p, D& d) {
    unsigned mmio = q.mmio[B], vls = q.vls[B], safe = q.safe[B];
    unsigned flushAlloc = 0, clearFlush = 0, first = 0;
    LLMCPP_FOR_EACH_BIT(i, 6, p.first) {
      const auto& r = p.req[i];
      const unsigned alloc = rowBit<B>(p.alloc[i]);
      mmio &= ~alloc;
      vls = (vls & ~alloc) | (r.vls ? alloc : 0u);
      safe = (safe & ~alloc) | (r.safe ? alloc : 0u);
      if (!p.redirect) {
        clearFlush |= alloc;
        if (r.exc.has || r.exc.flush) flushAlloc |= alloc;
      }
      first |= rowBit<B>(index(r.exc.ptr));
    }
    LLMCPP_FOR_EACH_BIT(i, 4, q.mmioMask) { mmio |= rowBit<B>(q.mmioSlot[i]); }
    d.mmio[B] = mmio;
    d.vls[B] = vls;
    d.safe[B] = safe;
    d.needFlush[B] = (q.needFlush[B] & ~(clearFlush & ~q.valid[B])) |
                     (flushAlloc & ~q.valid[B]) | (flushWbMask<B>(p) & q.valid[B]);
    const unsigned resetFlags = first & ~q.valid[B];
    unsigned f0 = 0, f1 = 0, f2 = 0, f3 = 0, f4 = 0, sat = 0;
    LLMCPP_FOR_EACH_BIT(i, 27, p.wbMask) {
      const auto& w = p.wb[i];
      const unsigned at = rowBit<B>(w.slot);
      if (w.sat) sat |= at;
      f0 |= bit(w.flags, 0) ? at : 0;
      f1 |= bit(w.flags, 1) ? at : 0;
      f2 |= bit(w.flags, 2) ? at : 0;
      f3 |= bit(w.flags, 3) ? at : 0;
      f4 |= bit(w.flags, 4) ? at : 0;
    }
    d.fflags[0][B] = (q.fflags[0][B] | f0) & ~resetFlags;
    d.fflags[1][B] = (q.fflags[1][B] | f1) & ~resetFlags;
    d.fflags[2][B] = (q.fflags[2][B] | f2) & ~resetFlags;
    d.fflags[3][B] = (q.fflags[3][B] | f3) & ~resetFlags;
    d.fflags[4][B] = (q.fflags[4][B] | f4) & ~resetFlags;
    d.vxsat[B] = (q.vxsat[B] | sat) & ~resetFlags;
  }

  struct EntryEvent {
    unsigned destinations{}, count{};
    const Request* first{};
    bool stdDone{}, taken{}, flush{};
  };
  static inline EntryEvent entryEvent(const PreNext& p, unsigned slot) {
    EntryEvent e{};
    LLMCPP_FOR_EACH_BIT(i, 6, p.accepted) {
      const auto& r = p.req[i];
      if (index(r.exc.ptr) != slot) continue;
      e.destinations += writesRename(r.rename);
      if (!e.first && r.first) e.first = &r;
    }
    LLMCPP_FOR_EACH_BIT(i, 27, p.wbMask) {
      const auto& w = p.wb[i];
      if (w.slot != slot) continue;
      e.count |= w.count;
      e.stdDone |= w.stdDone;
      e.taken |= w.taken;
    }
    LLMCPP_FOR_EACH_BIT(i, 10, p.excWbMask) {
      e.flush |= p.excWb[i].flush && index(p.excWb[i].exc.ptr) == slot;
    }
    return e;
  }
  static inline HotEntry updateHot(const HotEntry& old, const EntryEvent& e, bool valid,
                                   bool needFlush, bool bypass) {
    HotEntry value = old;
    if (valid) {
      value.uops = (old.uops - e.count) & 127u;
      value.stdDone = old.stdDone || e.stdDone || needFlush || e.flush;
      if (!bypass || e.first) value.realDestSize = (old.realDestSize + e.destinations) & 127u;
      if (old.itype == 4 && e.taken) value.itype = 5;
    } else if (e.first) {
      value.uops = e.first->uops;
      value.stdDone = !e.first->store;
      value.realDestSize = e.destinations;
    }
    return value;
  }
  template<int B> static inline unsigned hotDirty(const Q& q, const PreNext& p) {
    unsigned events = flushWbMask<B>(p);
    LLMCPP_FOR_EACH_BIT(i, 27, p.wbMask) {
      const auto& w = p.wb[i];
      if (w.count || w.stdDone || w.taken) events |= rowBit<B>(w.slot);
    }
    events = (events | q.needFlush[B]) & q.valid[B];
    LLMCPP_FOR_EACH_BIT(i, 6, p.accepted) {
      const auto& r = p.req[i];
      if (r.first || writesRename(r.rename)) events |= rowBit<B>(index(r.exc.ptr));
    }
    if (!p.redirect) events |= allocationMask<B>(p);
    return events;
  }
  template<int B, int R0, int R1>
  static inline void nextEntryHotChunk(const Q& q, const PreNext& p, D& d) {
    const unsigned dirty = hotDirty<B>(q, p) & (low(R1) ^ low(R0));
    if (!dirty) return;
    LLMCPP_FOR_EACH_BIT(row, 20, dirty) {
      const unsigned slot = (row << 3) | B;
      const auto& old = bank<B>(q).hot.get(row);
      const bool valid = bit(q.valid[B], row);
      const auto e = entryEvent(p, slot);
      auto updated = updateHot(old, e, valid, bit(q.needFlush[B], row), false);
      if (!p.redirect && !(valid && old.itype == 4 && e.taken)) {
        LLMCPP_FOR_EACH_BIT(i, 6, p.first) {
          if (p.alloc[i] == slot) updated.itype = p.req[i].itype;
        }
      }
      if (updated.uops != old.uops || updated.stdDone != old.stdDone ||
          updated.realDestSize != old.realDestSize || updated.itype != old.itype)
        bankWrite<B>(d).hot.set(row, updated);
    }
  }
  template<int B> static inline void nextDeqGroupLane(const Q& q, const PreNext& p, D& d) {
    // The read row follows the walk controller. The bypass comparators use the dequeue line.
    unsigned readRow = q.row;
    unsigned matchRow = index(q.deq) >> 3;
    if (p.allCommitted) {
      readRow = readRow == 19 ? 0 : readRow + 1;
      matchRow = matchRow == 19 ? 0 : matchRow + 1;
    }
    Group g{};
    HotEntry hot{};
    if (readRow < 20) {
      const auto& stored = bank<B>(q).hot.get(readRow);
      hot = stored;
      g.cold = bank<B>(q).cold.read(readRow);
      g.valid = bit(q.valid[B], readRow);
      g.mmio = bit(q.mmio[B], readRow);
      g.vls = bit(q.vls[B], readRow);
      g.safe = bit(q.safe[B], readRow);
      g.needFlush = bit(q.needFlush[B], readRow);
    }
    const auto e = entryEvent(p, (matchRow << 3) | B);
    const auto next = updateHot(hot, e, g.valid, g.needFlush, true);
    g.needFlush |= g.valid && e.flush;
    g.done = next.uops == 0 && next.stdDone;
    g.realDestSize = next.realDestSize;
    g.itype = next.itype;
    bankWrite<B>(d).group = g;
  }

  static inline void nextPtrsCtrl(const In& in, const Q& q, const Tmp& t, const PreNext& p, D& d) {
    d.deq = p.reset ? 0 : p.deq;
    d.enq = p.reset ? 0 : p.enq;
    d.walk = p.walk;
    d.walkTrue = p.walkTrue;
    d.walking = q.walk;
    d.lastWalk = p.lastWalk;
    d.row = p.reset ? 0 : p.row;
    d.walkingState = !p.reset && p.walking;
    d.committed = p.reset || p.allCommitted ? 0 : q.committed | p.commitLine;
    if (p.redirect) d.walkLow = p.walkTrue & 7u;
    d.skipWalk = p.reset ? 0 : p.redirect ? 255u : q.redirected ? low(q.walkLow) : 0;
    d.redirected = p.redirect;
    if (p.redirect) {
      d.redirectBegin = (index(p.redirectPtr) - p.level) & 255u;
      d.redirectEnd = index(q.enq);
      d.redirectAll = p.level && index(q.enq) == index(p.redirectPtr) && flag(q.enq) != flag(p.redirectPtr);
    }
    if (p.reset) d.redirectAll = false;
    const unsigned occupancy = (t.occupied + chisel::PopCount<6>(p.first)) & 255u;
    d.allow = p.reset || occupancy <= 154;
    d.allowDispatch = p.reset || occupancy <= 148;
    bool enq = false, backward = false, forward = false;
    for (unsigned i = 0; i < 6; ++i) {
      enq |= p.req[i].valid;
      backward |= bit(p.accepted, i) && p.req[i].backward;
      forward |= bit(p.first, i) && p.req[i].forward;
    }
    d.empty = q.enq == q.deq && !enq;
    d.backward = !p.reset && (backward || (q.enq != q.deq && q.backward));
    d.forward = !p.reset && (forward || (q.forward && !p.commitMask && !p.walkMask));
    d.intr = in.io_csr_intrBitSet;
    d.lastFlush = t.flush;
    d.commitW = group(q, q.deq).done;
    d.flushed = !p.reset && !p.commitMask && (q.flushed || (t.needFlush && t.flush && !t.flushLevel));
    d.hitRedirect = p.redirect && p.redirectPtr == q.deq;
    d.hitRedirect2 = q.hitRedirect;
    const bool mispredict =
        (in.io_writeback_1_valid && in.io_writeback_1_bits_redirect_valid && in.io_writeback_1_bits_redirect_bits_cfiUpdate_isMisPred) ||
        (in.io_writeback_3_valid && in.io_writeback_3_bits_redirect_valid && in.io_writeback_3_bits_redirect_bits_cfiUpdate_isMisPred) ||
        (in.io_writeback_5_valid && in.io_writeback_5_bits_redirect_valid && in.io_writeback_5_bits_redirect_bits_cfiUpdate_isMisPred) ||
        (in.io_writeback_7_valid && in.io_writeback_7_bits_redirect_valid && in.io_writeback_7_bits_redirect_bits_cfiUpdate_isMisPred);
    d.misBlock = mispredict ? 7 : q.misBlock >> 1;
    d.flushBlock = t.needFlush && (q.hitRedirect || q.hitRedirect2) ? 7 : q.flushBlock >> 1;
    d.vlsDelay1 = (t.vlsException || t.vlsFlush) && group(q, q.deq).done;
    d.vlsDelay2 = q.vlsDelay1;
    d.vlsCan = !p.reset && q.vlsDelay2 && p.rab.commitEnd;
    const bool handle = t.vlsException && q.vlsCan && !q.vlsLock && !q.walkingState;
    d.vlsLock = !p.reset && (handle || (q.deq == p.deq && q.vlsLock));
    d.vlsCommit = !p.reset && !q.vlsCommit && handle;
    if (p.reset) d.vlsSize = 0;
    else if (!q.vlsCommit && handle) d.vlsSize = group(q, q.deq).realDestSize;
    d.vsetFlush1 = group(q, q.deq).done && q.flushed && q.excCurrent.vset;
    d.vsetFlush2 = q.vsetFlush1;
  }
  static inline void nextWfiStuck(const In& in, const Q& q, const Tmp& t, const PreNext& p, D& d) {
    bool wfi = q.wfi && !(q.wfiEvent2 || t.flush || q.wfiCycles == 0xfffffu);
    LLMCPP_FOR_EACH_BIT(i, 6, p.first) { wfi |= p.req[i].wfi; }
    d.wfi = !p.reset && in.io_wfi_enable && wfi;
    d.wfiEvent = in.io_csr_wfiEvent;
    d.wfiEvent2 = q.wfiEvent;
    d.wfiPrev = q.wfi;
    if (p.reset || (!q.wfi && q.wfiPrev)) d.wfiCycles = 0;
    else if (q.wfi) d.wfiCycles = (q.wfiCycles + 1) & 0xfffffu;
    const unsigned slot = index(q.deq);
    const bool mmio = slot < 160 && bit(q.valid[slot & 7u] & q.mmio[slot & 7u], slot >> 3);
    d.stuck = !p.reset && in.io_commit_stuck_check_enable && !p.commitMask && !mmio ?
              (q.stuck + 1) & 0x1fffffu : 0;
    d.stuckPipe = q.stuck == 0x1fffffu;
    d.stuckError = q.stuckPipe;
  }
  static inline Snapshot computeSnapshot(const Snapshot& s, const PreNext& p, unsigned data) {
    Snapshot n = s;
    const bool enqueue = !p.redirect && p.snapshotEnq && (s.enq ^ s.deq) != 4u;
    if (enqueue) {
      n.data[s.enq & 3u] = data;
      n.valid |= 1u << (s.enq & 3u);
      n.enq = (s.enq + 1) & 7u;
    }
    if (!p.redirect && p.snapshotDeq) {
      n.valid &= ~(1u << (s.deq & 3u));
      n.deq = (s.deq + 1) & 7u;
    }
    n.valid &= ~p.snapshotFlush;
    if (s.valid & p.snapshotFlush) {
      n.enq = (s.deq + 3) & 7u;
      for (unsigned i = 0; i < 3; ++i) {
        const unsigned slot = (s.deq + i) & 3u;
        if (i == 0 ? (!bit(s.valid, slot) || bit(p.snapshotFlush, slot))
                   : (bit(s.valid & p.snapshotFlush, slot))) {
          n.enq = (s.deq + i) & 7u;
          break;
        }
      }
    }
    if (p.reset) n.valid = n.enq = n.deq = 0;
    return n;
  }
  static inline void nextSnapshots(const Q& q, const PreNext& p, D& d) {
    d.robSnap = computeSnapshot(q.robSnap, p, p.req[0].exc.ptr);
    d.rabSnap = computeSnapshot(q.rabSnap, p, q.rab.enq);
    d.vtSnap = computeSnapshot(q.vtSnap, p, q.vt.enq);
    d.vtTypeSnap = computeSnapshot(q.vtTypeSnap, p, packVt(p.snapshotType));
  }

  static inline void nextCsrLsqMmio(const In& in, const Q& q, const Tmp& t, const PreNext& p, D& d) {
    bool fs = false, vs = false, ff = false, sat = false;
    unsigned flags = 0, stores = 0;
    LLMCPP_FOR_EACH_BIT(i, 8, p.commitMask) {
      const unsigned slot = index(advance(q.deq, i));
      const unsigned bank = slot & 7u, row = slot >> 3;
      const auto& g = group(q, slot).cold;
      fs |= g.dirtyFs || g.flags;
      vs |= g.dirtyVs;
      ff |= g.flags;
      if (g.flags) {
        for (unsigned f = 0; f < 5; ++f) flags |= bit(q.fflags[f][bank], row) ? (1u << f) : 0;
      }
      sat |= bit(q.vxsat[bank], row);
      stores += g.commitType == 3 && !bit(q.vls[bank], row);
    }
    d.fs = !p.reset && fs;
    d.vs = !p.reset && vs;
    d.fflagsValid = !p.reset && ff;
    d.satValid = !p.reset && sat;
    if (ff) d.csrFlags = flags;
    if (sat) d.satBits = true;
    d.vstartValid = t.exception && t.hasException ? q.excCurrent.startEn : vs && !in.io_vstartIsZero;
    d.vstart = t.exception && t.hasException ? q.excCurrent.vstart : 0;
    d.stores = stores;
    const auto& h = group(q, q.deq);
    d.stPending = t.commit && h.valid && h.cold.commitType == 3;
    d.mmioPending = t.commit && h.valid && h.cold.commitType == 2 && h.mmio;
    d.pending = q.deq;
    d.mmioMask = in.io_lsq_loadMmio_0 | (in.io_lsq_loadMmio_1 << 1) |
                 (in.io_lsq_loadMmio_2 << 2) | (in.io_lsq_storeMmio << 3);
    if (in.io_lsq_loadMmio_0) d.mmioSlot[0] = in.io_lsq_loadMmioUop_0_robIdx_value;
    if (in.io_lsq_loadMmio_1) d.mmioSlot[1] = in.io_lsq_loadMmioUop_1_robIdx_value;
    if (in.io_lsq_loadMmio_2) d.mmioSlot[2] = in.io_lsq_loadMmioUop_2_robIdx_value;
    if (in.io_lsq_storeMmio) d.mmioSlot[3] = in.io_lsq_storeMmioUop_robIdx_value;
  }
  static inline void nextPerfPipe(const In& in, const Q& q, const Tmp& t, const PreNext& p, D& d) {
    unsigned size = 0, fused = 0, loads = 0, branches = 0, stores = 0;
    LLMCPP_FOR_EACH_BIT(i, 8, p.commitMask) {
      const auto& c = group(q, advance(q.deq, i)).cold;
      size += c.size;
      fused += bit(c.commitType, 2);
      loads += c.commitType == 2;
      branches += c.commitType == 1;
      stores += c.commitType == 3;
    }
    d.commitReg = !p.reset && t.commit;
    if (t.commit) {
      d.retired = size + fused;
      d.fused = fused;
      d.loads = loads;
      d.branches = branches;
      d.storeCount = stores;
    }
    for (unsigned i = 0; i < 19; ++i) d.perf[i] = q.perfPipe[i];
    d.perfPipe[0] = t.flush && t.intr;
    d.perfPipe[1] = t.flush && t.hasException;
    d.perfPipe[2] = t.flush && t.flushPipe;
    d.perfPipe[3] = t.flush && t.flushPipe && t.replay;
    d.perfPipe[4] = chisel::PopCount<8>(p.commitMask);
    d.perfPipe[5] = q.commitReg ? q.retired & 63u : 0;
    d.perfPipe[6] = q.commitReg ? q.fused : 0;
    d.perfPipe[7] = q.commitReg ? q.loads : 0;
    d.perfPipe[8] = q.commitReg ? q.branches : 0;
    d.perfPipe[9] = q.commitReg ? q.storeCount : 0;
    d.perfPipe[10] = chisel::PopCount<8>(p.walkMask);
    d.perfPipe[11] = q.walkingState;
    d.perfPipe[12] = t.occupied <= 40;
    d.perfPipe[13] = t.occupied > 40 && t.occupied <= 80;
    d.perfPipe[14] = t.occupied > 80 && t.occupied <= 120;
    d.perfPipe[15] = t.occupied > 120;
    d.perfPipe[16] = 2 * chisel::PopCount<27>(p.wbMask & 42u);
    d.perfPipe[17] = p.redirect && in.io_redirect_bits_cfiUpdate_isMisPred;
    d.perfPipe[18] = p.redirect;
  }
  static inline void nextIoExcpVec(const Q& q, const Tmp& t, const PreNext& p, D& d) {
    d.ioExcValid = t.exception;
    const auto& e = q.excCurrent;
    d.vecExcValid = !p.reset && t.exception && !t.intr && e.startEn && e.vecLoad && !e.enq;
    if (t.exception) {
      const auto& c = group(q, q.deq).cold;
      d.ioExc = e;
      d.ioExc.fetchMal = e.fetchMal && t.hasException;
      d.ioExc.fetchFault = e.fetchFault && t.hasException;
      d.ioExcType = c.commitType;
      d.ioExcHls = c.hls;
      d.ioExcIntr = t.intr;
      d.vecExc = e;
    }
  }

  static inline bool killed(const Exception& e, const PreNext& p, const Tmp& t) {
    return t.flush || (p.redirect && ((p.level && e.ptr == p.redirectPtr) || after(e.ptr, p.redirectPtr)));
  }
  static inline const Exception* oldestException(const Exception* a, const Exception* b) {
    if (!b) return a;
    if (!a) return b;
    return after(b->ptr, a->ptr) || (a->ptr == b->ptr && a->vuop < b->vuop) ? a : b;
  }
  static inline void nextExcpEnq(const Q& q, const Tmp& t, const PreNext& p, D& d) {
    d.excEnqValid = false;
    if (q.lastFlush || p.redirect || t.flush) return;
    LLMCPP_FOR_EACH_BIT(i, 6, p.accepted) {
      auto e = p.req[i].exc;
      if (!(e.has || e.flush || e.step || e.trigger == 1)) continue;
      e.flush &= !e.has;
      d.excEnq = e;
      d.excEnqValid = true;
      break;
    }
  }
  static inline void nextExcpS0(const Q& q, const Tmp& t, const PreNext& p, D& d) {
    constexpr unsigned first[5] = {0, 5, 3, 1, 8};
    constexpr unsigned count[5] = {1, 3, 2, 2, 2};
    unsigned valid = 0;
    if (!q.lastFlush && !t.flush) {
      for (unsigned g = 0; g < 5; ++g) {
        const Exception* candidates[3]{};
        bool any = false;
        for (unsigned i = 0; i < count[g]; ++i) {
          const unsigned port = first[g] + i;
          const auto& wb = p.excWb[port];
          if (!bit(p.excWbMask, port) || !wb.valid) continue;
          any |= !killed(wb.exc, p, t);
          candidates[i] = &wb.exc;
        }
        const auto* oldest = oldestException(candidates[0], oldestException(candidates[1], candidates[2]));
        if (any && oldest) {
          valid |= 1u << g;
          d.excS0[g] = *oldest;
        }
      }
    }
    d.excS0Mask = valid;
  }
  static inline Exception mergeException(const Exception& current, const Exception& wb) {
    const bool update = wb.vstart < current.vstart || !current.startEn;
    Exception e = update ? wb : current;
    e.ptr = current.ptr;
    e.ftq = current.ftq;
    e.offset = current.offset;
    e.enq = false;
    e.fetchMal = current.fetchMal;
    e.fetchFault = current.fetchFault;
    e.vset = current.vset;
    e.cross = current.cross;
    e.flush = (wb.flush || current.flush) && !wb.vec;
    e.satp = wb.satp || current.satp;
    e.replay = wb.replay || current.replay;
    e.step = wb.step || current.step;
    return e;
  }
  static inline void nextExcpS1Cur(const Q& q, const Tmp& t, const PreNext& p, D& d) {
    const Exception* candidates[5]{};
    bool any = false;
    LLMCPP_FOR_EACH_BIT(i, 5, q.excS0Mask) {
      const auto& e = q.excS0[i];
      any |= !killed(e, p, t);
      candidates[i] = &e;
    }
    const auto* oldest = oldestException(oldestException(candidates[0], candidates[1]),
        oldestException(candidates[2], oldestException(candidates[3], candidates[4])));
    d.excS1Valid = any;
    if (any && oldest) d.excS1 = *oldest;

    const auto& wb = q.excS1;
    const auto& cur = q.excCurrent;
    const bool keepWb = q.excS1Valid && !killed(wb, p, t);
    bool valid = q.excValid;
    if (q.excValid) {
      if (killed(cur, p, t)) valid = keepWb;
      if (keepWb && after(cur.ptr, wb.ptr)) d.excCurrent = wb;
      else if (keepWb && cur.ptr == wb.ptr) d.excCurrent = mergeException(cur, wb);
    } else if (keepWb) {
      d.excCurrent = wb;
      valid = true;
    } else if (q.excEnqValid && !p.redirect && !t.flush) {
      d.excCurrent = q.excEnq;
      d.excCurrent.enq = true;
      valid = true;
    }
    d.excValid = !p.reset && valid;
  }

  static inline void nextRabCtrl(const Q& q, const PreNext& p, D& d) {
    d.rab = p.rab.ctrl;
    d.rabVecLoad = q.excValid && q.excCurrent.vecLoad;
    if (p.redirect && !p.useSnapshot) d.rabSpecialVec = q.rabVecLoad;
    else if (!p.redirect && q.rab.state == 1 && p.rab.ctrl.state == 2) d.rabSpecialVec = false;
  }
  static inline void nextRabOut(const Q& q, const PreNext&, D& d) {
    const auto& r = q.rab;
    const unsigned c = pendingCount(r, true, 6), w = pendingCount(r, false, 6);
    d.rabIsCommit = r.state != 2;
    d.rabIsWalk = r.state != 0;
    d.rabCommitMask = low(c);
    d.rabWalkMask = low(w);
    const unsigned base = r.state == 2 ? r.walk : r.deq;
    const unsigned map = r.state == 1 && q.rabSpecialVec ? low(c) : 0;
    d.vecMapMask = map;
    for (unsigned i = 0; i < 6; ++i) {
      const auto data = renameRead(q, base + i);
      d.rabOut[i] = data;
      if (bit(map, i)) d.vecMap[i] = data;
    }
  }
  template<int B> static inline void nextRabBufBank(const Q&, const PreNext& p, D& d) {
    LLMCPP_FOR_EACH_BIT(i, 6, p.renMask) {
      const unsigned address = p.renAddr[i];
      if ((address & 7u) == B) bankWrite<B>(d).ren.write(address >> 3, p.req[i].rename);
    }
  }
  static inline void nextVtCtrl(const Q& q, const PreNext& p, D& d) {
    d.vt = p.vt.ctrl;
    d.vtWasWalking = q.vt.state == 2;
    d.vtUseSnapshot = p.vt.useSnapshot;
    if (p.vt.useSnapshot) d.vtSnapshotValue = q.vtTypeSnap.data[p.snapshotSelect];
    d.vtArch = !p.reset && q.vt.state == 2 && !q.vtWasWalking && !q.vtUseSnapshot && !p.vt.walkCount;
    d.vtResumeValid = false;
    if (q.vt.state == 1) {
      const unsigned n = p.vt.specialCount;
      d.vtResume = readVt(q, q.vtRead + (n ? n - 1 : 0));
      d.vtResumeValid = n != 0;
    } else if (q.vtUseSnapshot) {
      d.vtResume = unpackVt(q.vtSnapshotValue);
      d.vtResumeValid = true;
    } else if (p.vt.walkCount) {
      d.vtResume = readVt(q, q.vtRead + p.vt.walkCount - 1);
      d.vtResumeValid = true;
    }
    if (p.reset) {
      d.vtResumeValid = false;
      d.vtResume = {};
    }
  }
  static inline void nextVtPipe(const Q&, const PreNext& p, D& d) {
    d.vtRead = (p.vt.readAddr & 63u);
    d.vtWMask = p.reset ? 0 : p.vtMask;
    LLMCPP_FOR_EACH_BIT(i, 6, p.vtMask) { d.vtWrites.set(i, {p.vtAddr[i], p.req[i].vt}); }
  }
  template<int B> static inline void nextVtBank(const Q& q, const PreNext&, D& d) {
    LLMCPP_FOR_EACH_BIT(i, 6, q.vtWMask) {
      const auto& w = q.vtWrites.get(i);
      if ((w.addr >> 4) == B) vtBankWrite<B>(d).data.set(w.addr & 15u, w.value);
    }
  }
  template<int B> static inline void nextBank(const Q& q, const PreNext& p, D& d) {
    nextEntryValidBank<B>(q, p, d);
    nextEntryPlanesBank<B>(q, p, d);
    nextEntryColdBank<B>(q, p, d);
    nextEntryHotChunk<B, 0, 20>(q, p, d);
    nextDeqGroupLane<B>(q, p, d);
    nextRabBufBank<B>(q, p, d);
    if constexpr (B < 4) nextVtBank<B>(q, p, d);
  }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 288 outputs:
    //   io_commits_commitValid_0 io_commits_commitValid_1 io_commits_commitValid_2 io_commits_commitValid_3
    //   io_commits_commitValid_4 io_commits_commitValid_5 io_commits_commitValid_6 io_commits_commitValid_7
    //   io_commits_info_0_commitType io_commits_info_0_ftqIdx_flag io_commits_info_0_ftqIdx_value
    //   io_commits_info_0_ftqOffset io_commits_info_1_commitType io_commits_info_1_ftqIdx_flag
    //   io_commits_info_1_ftqIdx_value io_commits_info_1_ftqOffset io_commits_info_2_commitType
    //   io_commits_info_2_ftqIdx_flag io_commits_info_2_ftqIdx_value io_commits_info_2_ftqOffset
    //   io_commits_info_3_commitType io_commits_info_3_ftqIdx_flag io_commits_info_3_ftqIdx_value
    //   io_commits_info_3_ftqOffset io_commits_info_4_commitType io_commits_info_4_ftqIdx_flag
    //   io_commits_info_4_ftqIdx_value io_commits_info_4_ftqOffset io_commits_info_5_commitType
    //   io_commits_info_5_ftqIdx_flag io_commits_info_5_ftqIdx_value io_commits_info_5_ftqOffset
    //   io_commits_info_6_commitType io_commits_info_6_ftqIdx_flag io_commits_info_6_ftqIdx_value
    //   io_commits_info_6_ftqOffset io_commits_info_7_commitType io_commits_info_7_ftqIdx_flag
    //   io_commits_info_7_ftqIdx_value io_commits_info_7_ftqOffset io_commits_robIdx_0_flag
    //   io_commits_robIdx_0_value io_commits_robIdx_1_flag io_commits_robIdx_1_value io_commits_robIdx_2_flag
    //   io_commits_robIdx_2_value io_commits_robIdx_3_flag io_commits_robIdx_3_value io_commits_robIdx_4_flag
    //   io_commits_robIdx_4_value io_commits_robIdx_5_flag io_commits_robIdx_5_value io_commits_robIdx_6_flag
    //   io_commits_robIdx_6_value io_commits_robIdx_7_flag io_commits_robIdx_7_value io_csr_dirty_fs io_csr_dirty_vs
    //   io_csr_fflags_bits io_csr_fflags_valid io_csr_perfinfo_retiredInstr io_csr_vstart_bits io_csr_vstart_valid
    //   io_csr_vxsat_bits io_csr_vxsat_valid io_diffRatCommitRobIdx_bits_flag io_diffRatCommitRobIdx_bits_value
    //   io_enq_isEmpty io_error_0 io_exception_bits_commitType io_exception_bits_crossPageIPFFix
    //   io_exception_bits_exceptionVec_0 io_exception_bits_exceptionVec_1 io_exception_bits_exceptionVec_10
    //   io_exception_bits_exceptionVec_11 io_exception_bits_exceptionVec_12 io_exception_bits_exceptionVec_13
    //   io_exception_bits_exceptionVec_14 io_exception_bits_exceptionVec_15 io_exception_bits_exceptionVec_16
    //   io_exception_bits_exceptionVec_17 io_exception_bits_exceptionVec_18 io_exception_bits_exceptionVec_19
    //   io_exception_bits_exceptionVec_2 io_exception_bits_exceptionVec_20 io_exception_bits_exceptionVec_21
    //   io_exception_bits_exceptionVec_22 io_exception_bits_exceptionVec_23 io_exception_bits_exceptionVec_3
    //   io_exception_bits_exceptionVec_4 io_exception_bits_exceptionVec_5 io_exception_bits_exceptionVec_6
    //   io_exception_bits_exceptionVec_7 io_exception_bits_exceptionVec_8 io_exception_bits_exceptionVec_9
    //   io_exception_bits_isFetchMalAddr io_exception_bits_isHls io_exception_bits_isInterrupt
    //   io_exception_bits_isPcBkpt io_exception_bits_satpFlushFirstFetchFault io_exception_bits_singleStep
    //   io_exception_bits_trigger io_exception_valid io_flushOut_bits_ftqIdx_flag io_flushOut_bits_ftqIdx_value
    //   io_flushOut_bits_ftqOffset io_flushOut_bits_isRVC io_flushOut_bits_isVlsException io_flushOut_bits_level
    //   io_flushOut_bits_robIdx_flag io_flushOut_bits_robIdx_value io_flushOut_bits_satpFlush io_flushOut_valid
    //   io_lsq_pendingMMIOld io_lsq_pendingPtr_flag io_lsq_pendingPtr_value io_lsq_pendingst io_lsq_scommit
    //   io_perf_0_value io_perf_10_value io_perf_11_value io_perf_12_value io_perf_13_value io_perf_14_value
    //   io_perf_15_value io_perf_16_value io_perf_17_value io_perf_18_value io_perf_1_value io_perf_2_value
    //   io_perf_3_value io_perf_4_value io_perf_5_value io_perf_6_value io_perf_7_value io_perf_8_value
    //   io_perf_9_value io_rabCommits_commitValid_0 io_rabCommits_commitValid_1 io_rabCommits_commitValid_2
    //   io_rabCommits_commitValid_3 io_rabCommits_commitValid_4 io_rabCommits_commitValid_5
    //   io_rabCommits_info_0_fpWen io_rabCommits_info_0_isMove io_rabCommits_info_0_ldest io_rabCommits_info_0_pdest
    //   io_rabCommits_info_0_rfWen io_rabCommits_info_0_v0Wen io_rabCommits_info_0_vecWen io_rabCommits_info_0_vlWen
    //   io_rabCommits_info_1_fpWen io_rabCommits_info_1_isMove io_rabCommits_info_1_ldest io_rabCommits_info_1_pdest
    //   io_rabCommits_info_1_rfWen io_rabCommits_info_1_v0Wen io_rabCommits_info_1_vecWen io_rabCommits_info_1_vlWen
    //   io_rabCommits_info_2_fpWen io_rabCommits_info_2_isMove io_rabCommits_info_2_ldest io_rabCommits_info_2_pdest
    //   io_rabCommits_info_2_rfWen io_rabCommits_info_2_v0Wen io_rabCommits_info_2_vecWen io_rabCommits_info_2_vlWen
    //   io_rabCommits_info_3_fpWen io_rabCommits_info_3_isMove io_rabCommits_info_3_ldest io_rabCommits_info_3_pdest
    //   io_rabCommits_info_3_rfWen io_rabCommits_info_3_v0Wen io_rabCommits_info_3_vecWen io_rabCommits_info_3_vlWen
    //   io_rabCommits_info_4_fpWen io_rabCommits_info_4_isMove io_rabCommits_info_4_ldest io_rabCommits_info_4_pdest
    //   io_rabCommits_info_4_rfWen io_rabCommits_info_4_v0Wen io_rabCommits_info_4_vecWen io_rabCommits_info_4_vlWen
    //   io_rabCommits_info_5_fpWen io_rabCommits_info_5_isMove io_rabCommits_info_5_ldest io_rabCommits_info_5_pdest
    //   io_rabCommits_info_5_rfWen io_rabCommits_info_5_v0Wen io_rabCommits_info_5_vecWen io_rabCommits_info_5_vlWen
    //   io_rabCommits_isCommit io_rabCommits_isWalk io_rabCommits_walkValid_0 io_rabCommits_walkValid_1
    //   io_rabCommits_walkValid_2 io_rabCommits_walkValid_3 io_rabCommits_walkValid_4 io_rabCommits_walkValid_5
    //   io_readGPAMemAddr_bits_ftqOffset io_readGPAMemAddr_bits_ftqPtr_value io_readGPAMemAddr_valid
    //   io_robDeqPtr_flag io_robDeqPtr_value io_toDecode_commitVType_hasVsetvl
    //   io_toDecode_commitVType_vtype_bits_illegal io_toDecode_commitVType_vtype_bits_vlmul
    //   io_toDecode_commitVType_vtype_bits_vma io_toDecode_commitVType_vtype_bits_vsew
    //   io_toDecode_commitVType_vtype_bits_vta io_toDecode_commitVType_vtype_valid io_toDecode_isResumeVType
    //   io_toDecode_walkToArchVType io_toDecode_walkVType_bits_illegal io_toDecode_walkVType_bits_vlmul
    //   io_toDecode_walkVType_bits_vma io_toDecode_walkVType_bits_vsew io_toDecode_walkVType_bits_vta
    //   io_toDecode_walkVType_valid io_toVecExcpMod_excpInfo_bits_isIndexed io_toVecExcpMod_excpInfo_bits_isStride
    //   io_toVecExcpMod_excpInfo_bits_isVlm io_toVecExcpMod_excpInfo_bits_isWhole io_toVecExcpMod_excpInfo_bits_nf
    //   io_toVecExcpMod_excpInfo_bits_veew io_toVecExcpMod_excpInfo_bits_vlmul io_toVecExcpMod_excpInfo_bits_vsew
    //   io_toVecExcpMod_excpInfo_bits_vstart io_toVecExcpMod_excpInfo_valid
    //   io_toVecExcpMod_logicPhyRegMap_0_bits_lreg io_toVecExcpMod_logicPhyRegMap_0_bits_preg
    //   io_toVecExcpMod_logicPhyRegMap_0_valid io_toVecExcpMod_logicPhyRegMap_1_bits_lreg
    //   io_toVecExcpMod_logicPhyRegMap_1_bits_preg io_toVecExcpMod_logicPhyRegMap_1_valid
    //   io_toVecExcpMod_logicPhyRegMap_2_bits_lreg io_toVecExcpMod_logicPhyRegMap_2_bits_preg
    //   io_toVecExcpMod_logicPhyRegMap_2_valid io_toVecExcpMod_logicPhyRegMap_3_bits_lreg
    //   io_toVecExcpMod_logicPhyRegMap_3_bits_preg io_toVecExcpMod_logicPhyRegMap_3_valid
    //   io_toVecExcpMod_logicPhyRegMap_4_bits_lreg io_toVecExcpMod_logicPhyRegMap_4_bits_preg
    //   io_toVecExcpMod_logicPhyRegMap_4_valid io_toVecExcpMod_logicPhyRegMap_5_bits_lreg
    //   io_toVecExcpMod_logicPhyRegMap_5_bits_preg io_toVecExcpMod_logicPhyRegMap_5_valid
    //   io_trace_traceCommitInfo_blocks_0_bits_ftqIdx_value io_trace_traceCommitInfo_blocks_0_bits_ftqOffset
    //   io_trace_traceCommitInfo_blocks_0_bits_tracePipe_ilastsize
    //   io_trace_traceCommitInfo_blocks_0_bits_tracePipe_iretire
    //   io_trace_traceCommitInfo_blocks_0_bits_tracePipe_itype io_trace_traceCommitInfo_blocks_1_bits_ftqIdx_value
    //   io_trace_traceCommitInfo_blocks_1_bits_ftqOffset io_trace_traceCommitInfo_blocks_1_bits_tracePipe_ilastsize
    //   io_trace_traceCommitInfo_blocks_1_bits_tracePipe_iretire
    //   io_trace_traceCommitInfo_blocks_1_bits_tracePipe_itype io_trace_traceCommitInfo_blocks_2_bits_ftqIdx_value
    //   io_trace_traceCommitInfo_blocks_2_bits_ftqOffset io_trace_traceCommitInfo_blocks_2_bits_tracePipe_ilastsize
    //   io_trace_traceCommitInfo_blocks_2_bits_tracePipe_iretire
    //   io_trace_traceCommitInfo_blocks_2_bits_tracePipe_itype io_trace_traceCommitInfo_blocks_3_bits_ftqIdx_value
    //   io_trace_traceCommitInfo_blocks_3_bits_ftqOffset io_trace_traceCommitInfo_blocks_3_bits_tracePipe_ilastsize
    //   io_trace_traceCommitInfo_blocks_3_bits_tracePipe_iretire
    //   io_trace_traceCommitInfo_blocks_3_bits_tracePipe_itype io_trace_traceCommitInfo_blocks_4_bits_ftqIdx_value
    //   io_trace_traceCommitInfo_blocks_4_bits_ftqOffset io_trace_traceCommitInfo_blocks_4_bits_tracePipe_ilastsize
    //   io_trace_traceCommitInfo_blocks_4_bits_tracePipe_iretire
    //   io_trace_traceCommitInfo_blocks_4_bits_tracePipe_itype io_trace_traceCommitInfo_blocks_5_bits_ftqIdx_value
    //   io_trace_traceCommitInfo_blocks_5_bits_ftqOffset io_trace_traceCommitInfo_blocks_5_bits_tracePipe_ilastsize
    //   io_trace_traceCommitInfo_blocks_5_bits_tracePipe_iretire
    //   io_trace_traceCommitInfo_blocks_5_bits_tracePipe_itype io_trace_traceCommitInfo_blocks_6_bits_ftqIdx_value
    //   io_trace_traceCommitInfo_blocks_6_bits_ftqOffset io_trace_traceCommitInfo_blocks_6_bits_tracePipe_ilastsize
    //   io_trace_traceCommitInfo_blocks_6_bits_tracePipe_iretire
    //   io_trace_traceCommitInfo_blocks_6_bits_tracePipe_itype io_trace_traceCommitInfo_blocks_7_bits_ftqIdx_value
    //   io_trace_traceCommitInfo_blocks_7_bits_ftqOffset io_trace_traceCommitInfo_blocks_7_bits_tracePipe_ilastsize
    //   io_trace_traceCommitInfo_blocks_7_bits_tracePipe_iretire
    //   io_trace_traceCommitInfo_blocks_7_bits_tracePipe_itype io_wfi_wfiReq
    stateControl(q, t);
    const unsigned diffPtr = q.vlsCommit ? q.deq : advance(q.deq, last(t.commitMask));
    const unsigned archCount = pendingCount(q.vt, true, 8);
    auto archVt = readVt(q, q.vtRead);
    const auto resumeVt = q.vtResumeValid ? q.vtResume : VType{};
    bool hasVsetvl = archCount && archVt.vsetvl;
    for (unsigned i = 1; i < archCount; ++i) {
      archVt = readVt(q, q.vtRead + i);
      hasVsetvl |= archVt.vsetvl;
    }

    const unsigned ptr0 = q.deq;
    const auto& g0 = group(q, ptr0);
    const unsigned ptr1 = advance(q.deq, 1);
    const auto& g1 = group(q, ptr1);
    const unsigned ptr2 = advance(q.deq, 2);
    const auto& g2 = group(q, ptr2);
    const unsigned ptr3 = advance(q.deq, 3);
    const auto& g3 = group(q, ptr3);
    const unsigned ptr4 = advance(q.deq, 4);
    const auto& g4 = group(q, ptr4);
    const unsigned ptr5 = advance(q.deq, 5);
    const auto& g5 = group(q, ptr5);
    const unsigned ptr6 = advance(q.deq, 6);
    const auto& g6 = group(q, ptr6);
    const unsigned ptr7 = advance(q.deq, 7);
    const auto& g7 = group(q, ptr7);

    out.io_commits_commitValid_0 = bit(t.commitMask, 0);
    out.io_commits_commitValid_1 = bit(t.commitMask, 1);
    out.io_commits_commitValid_2 = bit(t.commitMask, 2);
    out.io_commits_commitValid_3 = bit(t.commitMask, 3);
    out.io_commits_commitValid_4 = bit(t.commitMask, 4);
    out.io_commits_commitValid_5 = bit(t.commitMask, 5);
    out.io_commits_commitValid_6 = bit(t.commitMask, 6);
    out.io_commits_commitValid_7 = bit(t.commitMask, 7);
    out.io_commits_info_0_commitType = g0.cold.commitType;
    out.io_commits_info_0_ftqIdx_flag = bit(g0.cold.ftq, 6);
    out.io_commits_info_0_ftqIdx_value = g0.cold.ftq & 63u;
    out.io_commits_info_0_ftqOffset = (bit(g0.cold.commitType, 2) ? g0.cold.offset : (g0.cold.offset + g0.cold.retire - (1u << g0.cold.lastSize))) & 15u;
    out.io_commits_info_1_commitType = g1.cold.commitType;
    out.io_commits_info_1_ftqIdx_flag = bit(g1.cold.ftq, 6);
    out.io_commits_info_1_ftqIdx_value = g1.cold.ftq & 63u;
    out.io_commits_info_1_ftqOffset = (bit(g1.cold.commitType, 2) ? g1.cold.offset : (g1.cold.offset + g1.cold.retire - (1u << g1.cold.lastSize))) & 15u;
    out.io_commits_info_2_commitType = g2.cold.commitType;
    out.io_commits_info_2_ftqIdx_flag = bit(g2.cold.ftq, 6);
    out.io_commits_info_2_ftqIdx_value = g2.cold.ftq & 63u;
    out.io_commits_info_2_ftqOffset = (bit(g2.cold.commitType, 2) ? g2.cold.offset : (g2.cold.offset + g2.cold.retire - (1u << g2.cold.lastSize))) & 15u;
    out.io_commits_info_3_commitType = g3.cold.commitType;
    out.io_commits_info_3_ftqIdx_flag = bit(g3.cold.ftq, 6);
    out.io_commits_info_3_ftqIdx_value = g3.cold.ftq & 63u;
    out.io_commits_info_3_ftqOffset = (bit(g3.cold.commitType, 2) ? g3.cold.offset : (g3.cold.offset + g3.cold.retire - (1u << g3.cold.lastSize))) & 15u;
    out.io_commits_info_4_commitType = g4.cold.commitType;
    out.io_commits_info_4_ftqIdx_flag = bit(g4.cold.ftq, 6);
    out.io_commits_info_4_ftqIdx_value = g4.cold.ftq & 63u;
    out.io_commits_info_4_ftqOffset = (bit(g4.cold.commitType, 2) ? g4.cold.offset : (g4.cold.offset + g4.cold.retire - (1u << g4.cold.lastSize))) & 15u;
    out.io_commits_info_5_commitType = g5.cold.commitType;
    out.io_commits_info_5_ftqIdx_flag = bit(g5.cold.ftq, 6);
    out.io_commits_info_5_ftqIdx_value = g5.cold.ftq & 63u;
    out.io_commits_info_5_ftqOffset = (bit(g5.cold.commitType, 2) ? g5.cold.offset : (g5.cold.offset + g5.cold.retire - (1u << g5.cold.lastSize))) & 15u;
    out.io_commits_info_6_commitType = g6.cold.commitType;
    out.io_commits_info_6_ftqIdx_flag = bit(g6.cold.ftq, 6);
    out.io_commits_info_6_ftqIdx_value = g6.cold.ftq & 63u;
    out.io_commits_info_6_ftqOffset = (bit(g6.cold.commitType, 2) ? g6.cold.offset : (g6.cold.offset + g6.cold.retire - (1u << g6.cold.lastSize))) & 15u;
    out.io_commits_info_7_commitType = g7.cold.commitType;
    out.io_commits_info_7_ftqIdx_flag = bit(g7.cold.ftq, 6);
    out.io_commits_info_7_ftqIdx_value = g7.cold.ftq & 63u;
    out.io_commits_info_7_ftqOffset = (bit(g7.cold.commitType, 2) ? g7.cold.offset : (g7.cold.offset + g7.cold.retire - (1u << g7.cold.lastSize))) & 15u;
    out.io_commits_robIdx_0_flag = flag(ptr0);
    out.io_commits_robIdx_0_value = index(ptr0);
    out.io_commits_robIdx_1_flag = flag(ptr1);
    out.io_commits_robIdx_1_value = index(ptr1);
    out.io_commits_robIdx_2_flag = flag(ptr2);
    out.io_commits_robIdx_2_value = index(ptr2);
    out.io_commits_robIdx_3_flag = flag(ptr3);
    out.io_commits_robIdx_3_value = index(ptr3);
    out.io_commits_robIdx_4_flag = flag(ptr4);
    out.io_commits_robIdx_4_value = index(ptr4);
    out.io_commits_robIdx_5_flag = flag(ptr5);
    out.io_commits_robIdx_5_value = index(ptr5);
    out.io_commits_robIdx_6_flag = flag(ptr6);
    out.io_commits_robIdx_6_value = index(ptr6);
    out.io_commits_robIdx_7_flag = flag(ptr7);
    out.io_commits_robIdx_7_value = index(ptr7);
    out.io_csr_dirty_fs = q.fs;
    out.io_csr_dirty_vs = q.vs;
    out.io_csr_fflags_bits = q.csrFlags;
    out.io_csr_fflags_valid = q.fflagsValid;
    out.io_csr_perfinfo_retiredInstr = q.commitReg ? q.retired : 0;
    out.io_csr_vstart_bits = q.vstart;
    out.io_csr_vstart_valid = q.vstartValid;
    out.io_csr_vxsat_bits = q.satBits;
    out.io_csr_vxsat_valid = q.satValid;
    out.io_diffRatCommitRobIdx_bits_flag = flag(diffPtr);
    out.io_diffRatCommitRobIdx_bits_value = index(diffPtr);
    out.io_enq_isEmpty = q.empty;
    out.io_error_0 = q.stuckError;
    out.io_exception_bits_commitType = q.ioExcType;
    out.io_exception_bits_crossPageIPFFix = q.ioExc.cross;
    out.io_exception_bits_exceptionVec_0 = bit(q.ioExc.vec, 0);
    out.io_exception_bits_exceptionVec_1 = bit(q.ioExc.vec, 1);
    out.io_exception_bits_exceptionVec_10 = bit(q.ioExc.vec, 10);
    out.io_exception_bits_exceptionVec_11 = bit(q.ioExc.vec, 11);
    out.io_exception_bits_exceptionVec_12 = bit(q.ioExc.vec, 12);
    out.io_exception_bits_exceptionVec_13 = bit(q.ioExc.vec, 13);
    out.io_exception_bits_exceptionVec_14 = bit(q.ioExc.vec, 14);
    out.io_exception_bits_exceptionVec_15 = bit(q.ioExc.vec, 15);
    out.io_exception_bits_exceptionVec_16 = bit(q.ioExc.vec, 16);
    out.io_exception_bits_exceptionVec_17 = bit(q.ioExc.vec, 17);
    out.io_exception_bits_exceptionVec_18 = bit(q.ioExc.vec, 18);
    out.io_exception_bits_exceptionVec_19 = bit(q.ioExc.vec, 19);
    out.io_exception_bits_exceptionVec_2 = bit(q.ioExc.vec, 2);
    out.io_exception_bits_exceptionVec_20 = bit(q.ioExc.vec, 20);
    out.io_exception_bits_exceptionVec_21 = bit(q.ioExc.vec, 21);
    out.io_exception_bits_exceptionVec_22 = bit(q.ioExc.vec, 22);
    out.io_exception_bits_exceptionVec_23 = bit(q.ioExc.vec, 23);
    out.io_exception_bits_exceptionVec_3 = bit(q.ioExc.vec, 3);
    out.io_exception_bits_exceptionVec_4 = bit(q.ioExc.vec, 4);
    out.io_exception_bits_exceptionVec_5 = bit(q.ioExc.vec, 5);
    out.io_exception_bits_exceptionVec_6 = bit(q.ioExc.vec, 6);
    out.io_exception_bits_exceptionVec_7 = bit(q.ioExc.vec, 7);
    out.io_exception_bits_exceptionVec_8 = bit(q.ioExc.vec, 8);
    out.io_exception_bits_exceptionVec_9 = bit(q.ioExc.vec, 9);
    out.io_exception_bits_isFetchMalAddr = q.ioExc.fetchMal;
    out.io_exception_bits_isHls = q.ioExcHls;
    out.io_exception_bits_isInterrupt = q.ioExcIntr;
    out.io_exception_bits_isPcBkpt = bit(q.ioExc.vec, 3) && (q.ioExc.enq || q.ioExc.trigger == 15);
    out.io_exception_bits_satpFlushFirstFetchFault = q.ioExc.fetchFault;
    out.io_exception_bits_singleStep = q.ioExc.step;
    out.io_exception_bits_trigger = q.ioExc.trigger;
    out.io_exception_valid = q.ioExcValid;
    out.io_flushOut_bits_ftqIdx_flag = bit(g0.cold.ftq, 6);
    out.io_flushOut_bits_ftqIdx_value = g0.cold.ftq & 63u;
    out.io_flushOut_bits_ftqOffset = g0.cold.offset;
    out.io_flushOut_bits_isRVC = g0.cold.rvc;
    out.io_flushOut_bits_isVlsException = t.vlsException;
    out.io_flushOut_bits_level = t.flushLevel;
    out.io_flushOut_bits_robIdx_flag = flag(q.deq);
    out.io_flushOut_bits_robIdx_value = index(q.deq);
    out.io_flushOut_bits_satpFlush = t.flushPipe && q.excCurrent.satp;
    out.io_flushOut_valid = t.flush;
    out.io_lsq_pendingMMIOld = q.mmioPending;
    out.io_lsq_pendingPtr_flag = flag(q.pending);
    out.io_lsq_pendingPtr_value = index(q.pending);
    out.io_lsq_pendingst = q.stPending;
    out.io_lsq_scommit = q.stores;
    out.io_perf_0_value = q.perf[0];
    out.io_perf_10_value = q.perf[10];
    out.io_perf_11_value = q.perf[11];
    out.io_perf_12_value = q.perf[12];
    out.io_perf_13_value = q.perf[13];
    out.io_perf_14_value = q.perf[14];
    out.io_perf_15_value = q.perf[15];
    out.io_perf_16_value = q.perf[16];
    out.io_perf_17_value = q.perf[17];
    out.io_perf_18_value = q.perf[18];
    out.io_perf_1_value = q.perf[1];
    out.io_perf_2_value = q.perf[2];
    out.io_perf_3_value = q.perf[3];
    out.io_perf_4_value = q.perf[4];
    out.io_perf_5_value = q.perf[5];
    out.io_perf_6_value = q.perf[6];
    out.io_perf_7_value = q.perf[7];
    out.io_perf_8_value = q.perf[8];
    out.io_perf_9_value = q.perf[9];
    out.io_rabCommits_commitValid_0 = bit(q.rabCommitMask, 0);
    out.io_rabCommits_commitValid_1 = bit(q.rabCommitMask, 1);
    out.io_rabCommits_commitValid_2 = bit(q.rabCommitMask, 2);
    out.io_rabCommits_commitValid_3 = bit(q.rabCommitMask, 3);
    out.io_rabCommits_commitValid_4 = bit(q.rabCommitMask, 4);
    out.io_rabCommits_commitValid_5 = bit(q.rabCommitMask, 5);
    out.io_rabCommits_info_0_fpWen = q.rabOut[0].fpWen;
    out.io_rabCommits_info_0_isMove = q.rabOut[0].isMove;
    out.io_rabCommits_info_0_ldest = q.rabOut[0].ldest;
    out.io_rabCommits_info_0_pdest = q.rabOut[0].pdest;
    out.io_rabCommits_info_0_rfWen = q.rabOut[0].rfWen;
    out.io_rabCommits_info_0_v0Wen = q.rabOut[0].v0Wen;
    out.io_rabCommits_info_0_vecWen = q.rabOut[0].vecWen;
    out.io_rabCommits_info_0_vlWen = q.rabOut[0].vlWen;
    out.io_rabCommits_info_1_fpWen = q.rabOut[1].fpWen;
    out.io_rabCommits_info_1_isMove = q.rabOut[1].isMove;
    out.io_rabCommits_info_1_ldest = q.rabOut[1].ldest;
    out.io_rabCommits_info_1_pdest = q.rabOut[1].pdest;
    out.io_rabCommits_info_1_rfWen = q.rabOut[1].rfWen;
    out.io_rabCommits_info_1_v0Wen = q.rabOut[1].v0Wen;
    out.io_rabCommits_info_1_vecWen = q.rabOut[1].vecWen;
    out.io_rabCommits_info_1_vlWen = q.rabOut[1].vlWen;
    out.io_rabCommits_info_2_fpWen = q.rabOut[2].fpWen;
    out.io_rabCommits_info_2_isMove = q.rabOut[2].isMove;
    out.io_rabCommits_info_2_ldest = q.rabOut[2].ldest;
    out.io_rabCommits_info_2_pdest = q.rabOut[2].pdest;
    out.io_rabCommits_info_2_rfWen = q.rabOut[2].rfWen;
    out.io_rabCommits_info_2_v0Wen = q.rabOut[2].v0Wen;
    out.io_rabCommits_info_2_vecWen = q.rabOut[2].vecWen;
    out.io_rabCommits_info_2_vlWen = q.rabOut[2].vlWen;
    out.io_rabCommits_info_3_fpWen = q.rabOut[3].fpWen;
    out.io_rabCommits_info_3_isMove = q.rabOut[3].isMove;
    out.io_rabCommits_info_3_ldest = q.rabOut[3].ldest;
    out.io_rabCommits_info_3_pdest = q.rabOut[3].pdest;
    out.io_rabCommits_info_3_rfWen = q.rabOut[3].rfWen;
    out.io_rabCommits_info_3_v0Wen = q.rabOut[3].v0Wen;
    out.io_rabCommits_info_3_vecWen = q.rabOut[3].vecWen;
    out.io_rabCommits_info_3_vlWen = q.rabOut[3].vlWen;
    out.io_rabCommits_info_4_fpWen = q.rabOut[4].fpWen;
    out.io_rabCommits_info_4_isMove = q.rabOut[4].isMove;
    out.io_rabCommits_info_4_ldest = q.rabOut[4].ldest;
    out.io_rabCommits_info_4_pdest = q.rabOut[4].pdest;
    out.io_rabCommits_info_4_rfWen = q.rabOut[4].rfWen;
    out.io_rabCommits_info_4_v0Wen = q.rabOut[4].v0Wen;
    out.io_rabCommits_info_4_vecWen = q.rabOut[4].vecWen;
    out.io_rabCommits_info_4_vlWen = q.rabOut[4].vlWen;
    out.io_rabCommits_info_5_fpWen = q.rabOut[5].fpWen;
    out.io_rabCommits_info_5_isMove = q.rabOut[5].isMove;
    out.io_rabCommits_info_5_ldest = q.rabOut[5].ldest;
    out.io_rabCommits_info_5_pdest = q.rabOut[5].pdest;
    out.io_rabCommits_info_5_rfWen = q.rabOut[5].rfWen;
    out.io_rabCommits_info_5_v0Wen = q.rabOut[5].v0Wen;
    out.io_rabCommits_info_5_vecWen = q.rabOut[5].vecWen;
    out.io_rabCommits_info_5_vlWen = q.rabOut[5].vlWen;
    out.io_rabCommits_isCommit = q.rabIsCommit;
    out.io_rabCommits_isWalk = q.rabIsWalk;
    out.io_rabCommits_walkValid_0 = bit(q.rabWalkMask, 0);
    out.io_rabCommits_walkValid_1 = bit(q.rabWalkMask, 1);
    out.io_rabCommits_walkValid_2 = bit(q.rabWalkMask, 2);
    out.io_rabCommits_walkValid_3 = bit(q.rabWalkMask, 3);
    out.io_rabCommits_walkValid_4 = bit(q.rabWalkMask, 4);
    out.io_rabCommits_walkValid_5 = bit(q.rabWalkMask, 5);
    out.io_readGPAMemAddr_bits_ftqOffset = q.excCurrent.offset;
    out.io_readGPAMemAddr_bits_ftqPtr_value = q.excCurrent.ftq;
    out.io_readGPAMemAddr_valid = t.exception;
    out.io_robDeqPtr_flag = flag(q.deq);
    out.io_robDeqPtr_value = index(q.deq);
    out.io_toDecode_commitVType_hasVsetvl = hasVsetvl;
    out.io_toDecode_commitVType_vtype_bits_illegal = archVt.illegal;
    out.io_toDecode_commitVType_vtype_bits_vlmul = archVt.vlmul;
    out.io_toDecode_commitVType_vtype_bits_vma = archVt.vma;
    out.io_toDecode_commitVType_vtype_bits_vsew = archVt.vsew;
    out.io_toDecode_commitVType_vtype_bits_vta = archVt.vta;
    out.io_toDecode_commitVType_vtype_valid = archCount != 0;
    out.io_toDecode_isResumeVType = q.vt.state || q.vtResumeValid || q.vsetFlush1 || q.vsetFlush2;
    out.io_toDecode_walkToArchVType = q.vtArch;
    out.io_toDecode_walkVType_bits_illegal = resumeVt.illegal;
    out.io_toDecode_walkVType_bits_vlmul = resumeVt.vlmul;
    out.io_toDecode_walkVType_bits_vma = resumeVt.vma;
    out.io_toDecode_walkVType_bits_vsew = resumeVt.vsew;
    out.io_toDecode_walkVType_bits_vta = resumeVt.vta;
    out.io_toDecode_walkVType_valid = q.vtResumeValid;
    out.io_toVecExcpMod_excpInfo_bits_isIndexed = q.vecExc.indexed;
    out.io_toVecExcpMod_excpInfo_bits_isStride = q.vecExc.stride;
    out.io_toVecExcpMod_excpInfo_bits_isVlm = q.vecExc.vlm;
    out.io_toVecExcpMod_excpInfo_bits_isWhole = q.vecExc.whole;
    out.io_toVecExcpMod_excpInfo_bits_nf = q.vecExc.nf;
    out.io_toVecExcpMod_excpInfo_bits_veew = q.vecExc.veew;
    out.io_toVecExcpMod_excpInfo_bits_vlmul = q.vecExc.vlmul;
    out.io_toVecExcpMod_excpInfo_bits_vsew = q.vecExc.vsew;
    out.io_toVecExcpMod_excpInfo_bits_vstart = q.vecExc.vstart & 127u;
    out.io_toVecExcpMod_excpInfo_valid = q.vecExcValid;
    out.io_toVecExcpMod_logicPhyRegMap_0_bits_lreg = q.vecMap[0].ldest;
    out.io_toVecExcpMod_logicPhyRegMap_0_bits_preg = q.vecMap[0].pdest & 127u;
    out.io_toVecExcpMod_logicPhyRegMap_0_valid = bit(q.vecMapMask, 0);
    out.io_toVecExcpMod_logicPhyRegMap_1_bits_lreg = q.vecMap[1].ldest;
    out.io_toVecExcpMod_logicPhyRegMap_1_bits_preg = q.vecMap[1].pdest & 127u;
    out.io_toVecExcpMod_logicPhyRegMap_1_valid = bit(q.vecMapMask, 1);
    out.io_toVecExcpMod_logicPhyRegMap_2_bits_lreg = q.vecMap[2].ldest;
    out.io_toVecExcpMod_logicPhyRegMap_2_bits_preg = q.vecMap[2].pdest & 127u;
    out.io_toVecExcpMod_logicPhyRegMap_2_valid = bit(q.vecMapMask, 2);
    out.io_toVecExcpMod_logicPhyRegMap_3_bits_lreg = q.vecMap[3].ldest;
    out.io_toVecExcpMod_logicPhyRegMap_3_bits_preg = q.vecMap[3].pdest & 127u;
    out.io_toVecExcpMod_logicPhyRegMap_3_valid = bit(q.vecMapMask, 3);
    out.io_toVecExcpMod_logicPhyRegMap_4_bits_lreg = q.vecMap[4].ldest;
    out.io_toVecExcpMod_logicPhyRegMap_4_bits_preg = q.vecMap[4].pdest & 127u;
    out.io_toVecExcpMod_logicPhyRegMap_4_valid = bit(q.vecMapMask, 4);
    out.io_toVecExcpMod_logicPhyRegMap_5_bits_lreg = q.vecMap[5].ldest;
    out.io_toVecExcpMod_logicPhyRegMap_5_bits_preg = q.vecMap[5].pdest & 127u;
    out.io_toVecExcpMod_logicPhyRegMap_5_valid = bit(q.vecMapMask, 5);
    out.io_trace_traceCommitInfo_blocks_0_bits_ftqIdx_value = g0.cold.ftq & 63u;
    out.io_trace_traceCommitInfo_blocks_0_bits_ftqOffset = g0.cold.offset;
    out.io_trace_traceCommitInfo_blocks_0_bits_tracePipe_ilastsize = g0.cold.lastSize;
    out.io_trace_traceCommitInfo_blocks_0_bits_tracePipe_iretire = q.ioExcValid ? 0 : g0.cold.retire;
    out.io_trace_traceCommitInfo_blocks_0_bits_tracePipe_itype = q.ioExcValid ? (q.ioExcIntr ? 2 : 1) : g0.itype;
    out.io_trace_traceCommitInfo_blocks_1_bits_ftqIdx_value = g1.cold.ftq & 63u;
    out.io_trace_traceCommitInfo_blocks_1_bits_ftqOffset = g1.cold.offset;
    out.io_trace_traceCommitInfo_blocks_1_bits_tracePipe_ilastsize = g1.cold.lastSize;
    out.io_trace_traceCommitInfo_blocks_1_bits_tracePipe_iretire = g1.cold.retire;
    out.io_trace_traceCommitInfo_blocks_1_bits_tracePipe_itype = g1.itype;
    out.io_trace_traceCommitInfo_blocks_2_bits_ftqIdx_value = g2.cold.ftq & 63u;
    out.io_trace_traceCommitInfo_blocks_2_bits_ftqOffset = g2.cold.offset;
    out.io_trace_traceCommitInfo_blocks_2_bits_tracePipe_ilastsize = g2.cold.lastSize;
    out.io_trace_traceCommitInfo_blocks_2_bits_tracePipe_iretire = g2.cold.retire;
    out.io_trace_traceCommitInfo_blocks_2_bits_tracePipe_itype = g2.itype;
    out.io_trace_traceCommitInfo_blocks_3_bits_ftqIdx_value = g3.cold.ftq & 63u;
    out.io_trace_traceCommitInfo_blocks_3_bits_ftqOffset = g3.cold.offset;
    out.io_trace_traceCommitInfo_blocks_3_bits_tracePipe_ilastsize = g3.cold.lastSize;
    out.io_trace_traceCommitInfo_blocks_3_bits_tracePipe_iretire = g3.cold.retire;
    out.io_trace_traceCommitInfo_blocks_3_bits_tracePipe_itype = g3.itype;
    out.io_trace_traceCommitInfo_blocks_4_bits_ftqIdx_value = g4.cold.ftq & 63u;
    out.io_trace_traceCommitInfo_blocks_4_bits_ftqOffset = g4.cold.offset;
    out.io_trace_traceCommitInfo_blocks_4_bits_tracePipe_ilastsize = g4.cold.lastSize;
    out.io_trace_traceCommitInfo_blocks_4_bits_tracePipe_iretire = g4.cold.retire;
    out.io_trace_traceCommitInfo_blocks_4_bits_tracePipe_itype = g4.itype;
    out.io_trace_traceCommitInfo_blocks_5_bits_ftqIdx_value = g5.cold.ftq & 63u;
    out.io_trace_traceCommitInfo_blocks_5_bits_ftqOffset = g5.cold.offset;
    out.io_trace_traceCommitInfo_blocks_5_bits_tracePipe_ilastsize = g5.cold.lastSize;
    out.io_trace_traceCommitInfo_blocks_5_bits_tracePipe_iretire = g5.cold.retire;
    out.io_trace_traceCommitInfo_blocks_5_bits_tracePipe_itype = g5.itype;
    out.io_trace_traceCommitInfo_blocks_6_bits_ftqIdx_value = g6.cold.ftq & 63u;
    out.io_trace_traceCommitInfo_blocks_6_bits_ftqOffset = g6.cold.offset;
    out.io_trace_traceCommitInfo_blocks_6_bits_tracePipe_ilastsize = g6.cold.lastSize;
    out.io_trace_traceCommitInfo_blocks_6_bits_tracePipe_iretire = g6.cold.retire;
    out.io_trace_traceCommitInfo_blocks_6_bits_tracePipe_itype = g6.itype;
    out.io_trace_traceCommitInfo_blocks_7_bits_ftqIdx_value = g7.cold.ftq & 63u;
    out.io_trace_traceCommitInfo_blocks_7_bits_ftqOffset = g7.cold.offset;
    out.io_trace_traceCommitInfo_blocks_7_bits_tracePipe_ilastsize = g7.cold.lastSize;
    out.io_trace_traceCommitInfo_blocks_7_bits_tracePipe_iretire = g7.cold.retire;
    out.io_trace_traceCommitInfo_blocks_7_bits_tracePipe_itype = g7.itype;
    out.io_wfi_wfiReq = q.wfi;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 14 outputs:
    //   io_commits_isCommit io_cpu_halt io_diffRatCommitRobIdx_valid io_enq_canAccept io_enq_canAcceptForDispatch
    //   io_exception_bits_gpaddr io_trace_traceCommitInfo_blocks_0_valid io_trace_traceCommitInfo_blocks_1_valid
    //   io_trace_traceCommitInfo_blocks_2_valid io_trace_traceCommitInfo_blocks_3_valid
    //   io_trace_traceCommitInfo_blocks_4_valid io_trace_traceCommitInfo_blocks_5_valid
    //   io_trace_traceCommitInfo_blocks_6_valid io_trace_traceCommitInfo_blocks_7_valid
    //   inputs that become readable at this phase (724):
    //     io_commit_stuck_check_enable io_csr_criticalErrorState io_csr_intrBitSet io_enq_req_0_bits_blockBackward
    //     io_enq_req_0_bits_commitType io_enq_req_0_bits_crossPageIPFFix io_enq_req_0_bits_dirtyFs
    //     io_enq_req_0_bits_dirtyVs io_enq_req_0_bits_eliminatedMove io_enq_req_0_bits_exceptionVec_0
    //     io_enq_req_0_bits_exceptionVec_1 io_enq_req_0_bits_exceptionVec_12 io_enq_req_0_bits_exceptionVec_2
    //     io_enq_req_0_bits_exceptionVec_20 io_enq_req_0_bits_exceptionVec_22 io_enq_req_0_bits_exceptionVec_3
    //     io_enq_req_0_bits_firstUop io_enq_req_0_bits_flushPipe io_enq_req_0_bits_fpWen io_enq_req_0_bits_ftqOffset
    //     io_enq_req_0_bits_ftqPtr_flag io_enq_req_0_bits_ftqPtr_value io_enq_req_0_bits_fuOpType
    //     io_enq_req_0_bits_fuType io_enq_req_0_bits_hasException io_enq_req_0_bits_instr
    //     io_enq_req_0_bits_instrSize io_enq_req_0_bits_isFetchMalAddr io_enq_req_0_bits_isMove
    //     io_enq_req_0_bits_isVset io_enq_req_0_bits_isXSTrap io_enq_req_0_bits_lastUop io_enq_req_0_bits_ldest
    //     io_enq_req_0_bits_numWB io_enq_req_0_bits_pdest io_enq_req_0_bits_preDecodeInfo_isRVC
    //     io_enq_req_0_bits_rfWen io_enq_req_0_bits_robIdx_flag io_enq_req_0_bits_robIdx_value
    //     io_enq_req_0_bits_satpFlushFirstFetchFault io_enq_req_0_bits_singleStep io_enq_req_0_bits_snapshot
    //     io_enq_req_0_bits_traceBlockInPipe_ilastsize io_enq_req_0_bits_traceBlockInPipe_iretire
    //     io_enq_req_0_bits_traceBlockInPipe_itype io_enq_req_0_bits_trigger io_enq_req_0_bits_v0Wen
    //     io_enq_req_0_bits_vecWen io_enq_req_0_bits_vlWen io_enq_req_0_bits_vlsInstr io_enq_req_0_bits_vpu_specVill
    //     io_enq_req_0_bits_vpu_specVlmul io_enq_req_0_bits_vpu_specVma io_enq_req_0_bits_vpu_specVsew
    //     io_enq_req_0_bits_vpu_specVta io_enq_req_0_bits_vpu_vill io_enq_req_0_bits_vpu_vlmul
    //     io_enq_req_0_bits_vpu_vma io_enq_req_0_bits_vpu_vsew io_enq_req_0_bits_vpu_vta
    //     io_enq_req_0_bits_waitForward io_enq_req_0_bits_wfflags io_enq_req_0_valid io_enq_req_1_bits_blockBackward
    //     io_enq_req_1_bits_commitType io_enq_req_1_bits_crossPageIPFFix io_enq_req_1_bits_dirtyFs
    //     io_enq_req_1_bits_dirtyVs io_enq_req_1_bits_eliminatedMove io_enq_req_1_bits_exceptionVec_0
    //     io_enq_req_1_bits_exceptionVec_1 io_enq_req_1_bits_exceptionVec_12 io_enq_req_1_bits_exceptionVec_2
    //     io_enq_req_1_bits_exceptionVec_20 io_enq_req_1_bits_exceptionVec_22 io_enq_req_1_bits_exceptionVec_3
    //     io_enq_req_1_bits_firstUop io_enq_req_1_bits_flushPipe io_enq_req_1_bits_fpWen io_enq_req_1_bits_ftqOffset
    //     io_enq_req_1_bits_ftqPtr_flag io_enq_req_1_bits_ftqPtr_value io_enq_req_1_bits_fuOpType
    //     io_enq_req_1_bits_fuType io_enq_req_1_bits_hasException io_enq_req_1_bits_instr
    //     io_enq_req_1_bits_instrSize io_enq_req_1_bits_isFetchMalAddr io_enq_req_1_bits_isMove
    //     io_enq_req_1_bits_isVset io_enq_req_1_bits_isXSTrap io_enq_req_1_bits_lastUop io_enq_req_1_bits_ldest
    //     io_enq_req_1_bits_numWB io_enq_req_1_bits_pdest io_enq_req_1_bits_preDecodeInfo_isRVC
    //     io_enq_req_1_bits_rfWen io_enq_req_1_bits_robIdx_flag io_enq_req_1_bits_robIdx_value
    //     io_enq_req_1_bits_satpFlushFirstFetchFault io_enq_req_1_bits_singleStep io_enq_req_1_bits_snapshot
    //     io_enq_req_1_bits_traceBlockInPipe_ilastsize io_enq_req_1_bits_traceBlockInPipe_iretire
    //     io_enq_req_1_bits_traceBlockInPipe_itype io_enq_req_1_bits_trigger io_enq_req_1_bits_v0Wen
    //     io_enq_req_1_bits_vecWen io_enq_req_1_bits_vlWen io_enq_req_1_bits_vlsInstr io_enq_req_1_bits_vpu_specVill
    //     io_enq_req_1_bits_vpu_specVlmul io_enq_req_1_bits_vpu_specVma io_enq_req_1_bits_vpu_specVsew
    //     io_enq_req_1_bits_vpu_specVta io_enq_req_1_bits_vpu_vill io_enq_req_1_bits_vpu_vlmul
    //     io_enq_req_1_bits_vpu_vma io_enq_req_1_bits_vpu_vsew io_enq_req_1_bits_vpu_vta
    //     io_enq_req_1_bits_waitForward io_enq_req_1_bits_wfflags io_enq_req_1_valid io_enq_req_2_bits_blockBackward
    //     io_enq_req_2_bits_commitType io_enq_req_2_bits_crossPageIPFFix io_enq_req_2_bits_dirtyFs
    //     io_enq_req_2_bits_dirtyVs io_enq_req_2_bits_eliminatedMove io_enq_req_2_bits_exceptionVec_0
    //     io_enq_req_2_bits_exceptionVec_1 io_enq_req_2_bits_exceptionVec_12 io_enq_req_2_bits_exceptionVec_2
    //     io_enq_req_2_bits_exceptionVec_20 io_enq_req_2_bits_exceptionVec_22 io_enq_req_2_bits_exceptionVec_3
    //     io_enq_req_2_bits_firstUop io_enq_req_2_bits_flushPipe io_enq_req_2_bits_fpWen io_enq_req_2_bits_ftqOffset
    //     io_enq_req_2_bits_ftqPtr_flag io_enq_req_2_bits_ftqPtr_value io_enq_req_2_bits_fuOpType
    //     io_enq_req_2_bits_fuType io_enq_req_2_bits_hasException io_enq_req_2_bits_instr
    //     io_enq_req_2_bits_instrSize io_enq_req_2_bits_isFetchMalAddr io_enq_req_2_bits_isMove
    //     io_enq_req_2_bits_isVset io_enq_req_2_bits_isXSTrap io_enq_req_2_bits_lastUop io_enq_req_2_bits_ldest
    //     io_enq_req_2_bits_numWB io_enq_req_2_bits_pdest io_enq_req_2_bits_preDecodeInfo_isRVC
    //     io_enq_req_2_bits_rfWen io_enq_req_2_bits_robIdx_flag io_enq_req_2_bits_robIdx_value
    //     io_enq_req_2_bits_satpFlushFirstFetchFault io_enq_req_2_bits_singleStep io_enq_req_2_bits_snapshot
    //     io_enq_req_2_bits_traceBlockInPipe_ilastsize io_enq_req_2_bits_traceBlockInPipe_iretire
    //     io_enq_req_2_bits_traceBlockInPipe_itype io_enq_req_2_bits_trigger io_enq_req_2_bits_v0Wen
    //     io_enq_req_2_bits_vecWen io_enq_req_2_bits_vlWen io_enq_req_2_bits_vlsInstr io_enq_req_2_bits_vpu_specVill
    //     io_enq_req_2_bits_vpu_specVlmul io_enq_req_2_bits_vpu_specVma io_enq_req_2_bits_vpu_specVsew
    //     io_enq_req_2_bits_vpu_specVta io_enq_req_2_bits_vpu_vill io_enq_req_2_bits_vpu_vlmul
    //     io_enq_req_2_bits_vpu_vma io_enq_req_2_bits_vpu_vsew io_enq_req_2_bits_vpu_vta
    //     io_enq_req_2_bits_waitForward io_enq_req_2_bits_wfflags io_enq_req_2_valid io_enq_req_3_bits_blockBackward
    //     io_enq_req_3_bits_commitType io_enq_req_3_bits_crossPageIPFFix io_enq_req_3_bits_dirtyFs
    //     io_enq_req_3_bits_dirtyVs io_enq_req_3_bits_eliminatedMove io_enq_req_3_bits_exceptionVec_0
    //     io_enq_req_3_bits_exceptionVec_1 io_enq_req_3_bits_exceptionVec_12 io_enq_req_3_bits_exceptionVec_2
    //     io_enq_req_3_bits_exceptionVec_20 io_enq_req_3_bits_exceptionVec_22 io_enq_req_3_bits_exceptionVec_3
    //     io_enq_req_3_bits_firstUop io_enq_req_3_bits_flushPipe io_enq_req_3_bits_fpWen io_enq_req_3_bits_ftqOffset
    //     io_enq_req_3_bits_ftqPtr_flag io_enq_req_3_bits_ftqPtr_value io_enq_req_3_bits_fuOpType
    //     io_enq_req_3_bits_fuType io_enq_req_3_bits_hasException io_enq_req_3_bits_instr
    //     io_enq_req_3_bits_instrSize io_enq_req_3_bits_isFetchMalAddr io_enq_req_3_bits_isMove
    //     io_enq_req_3_bits_isVset io_enq_req_3_bits_isXSTrap io_enq_req_3_bits_lastUop io_enq_req_3_bits_ldest
    //     io_enq_req_3_bits_numWB io_enq_req_3_bits_pdest io_enq_req_3_bits_preDecodeInfo_isRVC
    //     io_enq_req_3_bits_rfWen io_enq_req_3_bits_robIdx_flag io_enq_req_3_bits_robIdx_value
    //     io_enq_req_3_bits_satpFlushFirstFetchFault io_enq_req_3_bits_singleStep io_enq_req_3_bits_snapshot
    //     io_enq_req_3_bits_traceBlockInPipe_ilastsize io_enq_req_3_bits_traceBlockInPipe_iretire
    //     io_enq_req_3_bits_traceBlockInPipe_itype io_enq_req_3_bits_trigger io_enq_req_3_bits_v0Wen
    //     io_enq_req_3_bits_vecWen io_enq_req_3_bits_vlWen io_enq_req_3_bits_vlsInstr io_enq_req_3_bits_vpu_specVill
    //     io_enq_req_3_bits_vpu_specVlmul io_enq_req_3_bits_vpu_specVma io_enq_req_3_bits_vpu_specVsew
    //     io_enq_req_3_bits_vpu_specVta io_enq_req_3_bits_vpu_vill io_enq_req_3_bits_vpu_vlmul
    //     io_enq_req_3_bits_vpu_vma io_enq_req_3_bits_vpu_vsew io_enq_req_3_bits_vpu_vta
    //     io_enq_req_3_bits_waitForward io_enq_req_3_bits_wfflags io_enq_req_3_valid io_enq_req_4_bits_blockBackward
    //     io_enq_req_4_bits_commitType io_enq_req_4_bits_crossPageIPFFix io_enq_req_4_bits_dirtyFs
    //     io_enq_req_4_bits_dirtyVs io_enq_req_4_bits_eliminatedMove io_enq_req_4_bits_exceptionVec_0
    //     io_enq_req_4_bits_exceptionVec_1 io_enq_req_4_bits_exceptionVec_12 io_enq_req_4_bits_exceptionVec_2
    //     io_enq_req_4_bits_exceptionVec_20 io_enq_req_4_bits_exceptionVec_22 io_enq_req_4_bits_exceptionVec_3
    //     io_enq_req_4_bits_firstUop io_enq_req_4_bits_flushPipe io_enq_req_4_bits_fpWen io_enq_req_4_bits_ftqOffset
    //     io_enq_req_4_bits_ftqPtr_flag io_enq_req_4_bits_ftqPtr_value io_enq_req_4_bits_fuOpType
    //     io_enq_req_4_bits_fuType io_enq_req_4_bits_hasException io_enq_req_4_bits_instr
    //     io_enq_req_4_bits_instrSize io_enq_req_4_bits_isFetchMalAddr io_enq_req_4_bits_isMove
    //     io_enq_req_4_bits_isVset io_enq_req_4_bits_isXSTrap io_enq_req_4_bits_lastUop io_enq_req_4_bits_ldest
    //     io_enq_req_4_bits_numWB io_enq_req_4_bits_pdest io_enq_req_4_bits_preDecodeInfo_isRVC
    //     io_enq_req_4_bits_rfWen io_enq_req_4_bits_robIdx_flag io_enq_req_4_bits_robIdx_value
    //     io_enq_req_4_bits_satpFlushFirstFetchFault io_enq_req_4_bits_singleStep io_enq_req_4_bits_snapshot
    //     io_enq_req_4_bits_traceBlockInPipe_ilastsize io_enq_req_4_bits_traceBlockInPipe_iretire
    //     io_enq_req_4_bits_traceBlockInPipe_itype io_enq_req_4_bits_trigger io_enq_req_4_bits_v0Wen
    //     io_enq_req_4_bits_vecWen io_enq_req_4_bits_vlWen io_enq_req_4_bits_vlsInstr io_enq_req_4_bits_vpu_specVill
    //     io_enq_req_4_bits_vpu_specVlmul io_enq_req_4_bits_vpu_specVma io_enq_req_4_bits_vpu_specVsew
    //     io_enq_req_4_bits_vpu_specVta io_enq_req_4_bits_vpu_vill io_enq_req_4_bits_vpu_vlmul
    //     io_enq_req_4_bits_vpu_vma io_enq_req_4_bits_vpu_vsew io_enq_req_4_bits_vpu_vta
    //     io_enq_req_4_bits_waitForward io_enq_req_4_bits_wfflags io_enq_req_4_valid io_enq_req_5_bits_blockBackward
    //     io_enq_req_5_bits_commitType io_enq_req_5_bits_crossPageIPFFix io_enq_req_5_bits_dirtyFs
    //     io_enq_req_5_bits_dirtyVs io_enq_req_5_bits_eliminatedMove io_enq_req_5_bits_exceptionVec_0
    //     io_enq_req_5_bits_exceptionVec_1 io_enq_req_5_bits_exceptionVec_12 io_enq_req_5_bits_exceptionVec_2
    //     io_enq_req_5_bits_exceptionVec_20 io_enq_req_5_bits_exceptionVec_22 io_enq_req_5_bits_exceptionVec_3
    //     io_enq_req_5_bits_firstUop io_enq_req_5_bits_flushPipe io_enq_req_5_bits_fpWen io_enq_req_5_bits_ftqOffset
    //     io_enq_req_5_bits_ftqPtr_flag io_enq_req_5_bits_ftqPtr_value io_enq_req_5_bits_fuOpType
    //     io_enq_req_5_bits_fuType io_enq_req_5_bits_hasException io_enq_req_5_bits_instr
    //     io_enq_req_5_bits_instrSize io_enq_req_5_bits_isFetchMalAddr io_enq_req_5_bits_isMove
    //     io_enq_req_5_bits_isVset io_enq_req_5_bits_isXSTrap io_enq_req_5_bits_lastUop io_enq_req_5_bits_ldest
    //     io_enq_req_5_bits_numWB io_enq_req_5_bits_pdest io_enq_req_5_bits_preDecodeInfo_isRVC
    //     io_enq_req_5_bits_rfWen io_enq_req_5_bits_robIdx_flag io_enq_req_5_bits_robIdx_value
    //     io_enq_req_5_bits_satpFlushFirstFetchFault io_enq_req_5_bits_singleStep io_enq_req_5_bits_snapshot
    //     io_enq_req_5_bits_traceBlockInPipe_ilastsize io_enq_req_5_bits_traceBlockInPipe_iretire
    //     io_enq_req_5_bits_traceBlockInPipe_itype io_enq_req_5_bits_trigger io_enq_req_5_bits_v0Wen
    //     io_enq_req_5_bits_vecWen io_enq_req_5_bits_vlWen io_enq_req_5_bits_vlsInstr io_enq_req_5_bits_vpu_specVill
    //     io_enq_req_5_bits_vpu_specVlmul io_enq_req_5_bits_vpu_specVma io_enq_req_5_bits_vpu_specVsew
    //     io_enq_req_5_bits_vpu_specVta io_enq_req_5_bits_vpu_vill io_enq_req_5_bits_vpu_vlmul
    //     io_enq_req_5_bits_vpu_vma io_enq_req_5_bits_vpu_vsew io_enq_req_5_bits_vpu_vta
    //     io_enq_req_5_bits_waitForward io_enq_req_5_bits_wfflags io_enq_req_5_valid
    //     io_exuWriteback_0_bits_robIdx_value io_exuWriteback_0_valid io_exuWriteback_10_bits_fflags
    //     io_exuWriteback_10_bits_robIdx_value io_exuWriteback_10_bits_wflags io_exuWriteback_10_valid
    //     io_exuWriteback_11_bits_fflags io_exuWriteback_11_bits_robIdx_value io_exuWriteback_11_bits_wflags
    //     io_exuWriteback_11_valid io_exuWriteback_12_bits_fflags io_exuWriteback_12_bits_robIdx_value
    //     io_exuWriteback_12_bits_wflags io_exuWriteback_12_valid io_exuWriteback_13_bits_fflags
    //     io_exuWriteback_13_bits_robIdx_value io_exuWriteback_13_bits_vxsat io_exuWriteback_13_bits_wflags
    //     io_exuWriteback_13_valid io_exuWriteback_14_bits_fflags io_exuWriteback_14_bits_robIdx_value
    //     io_exuWriteback_14_bits_wflags io_exuWriteback_14_valid io_exuWriteback_15_bits_fflags
    //     io_exuWriteback_15_bits_robIdx_value io_exuWriteback_15_bits_vxsat io_exuWriteback_15_bits_wflags
    //     io_exuWriteback_15_valid io_exuWriteback_16_bits_fflags io_exuWriteback_16_bits_robIdx_value
    //     io_exuWriteback_16_bits_wflags io_exuWriteback_16_valid io_exuWriteback_17_bits_fflags
    //     io_exuWriteback_17_bits_robIdx_value io_exuWriteback_17_bits_wflags io_exuWriteback_17_valid
    //     io_exuWriteback_18_bits_debug_isMMIO io_exuWriteback_18_bits_debug_isNCIO
    //     io_exuWriteback_18_bits_debug_isPerfCnt io_exuWriteback_18_bits_robIdx_value io_exuWriteback_18_valid
    //     io_exuWriteback_19_bits_debug_isMMIO io_exuWriteback_19_bits_debug_isNCIO
    //     io_exuWriteback_19_bits_robIdx_value io_exuWriteback_19_valid
    //     io_exuWriteback_1_bits_redirect_bits_cfiUpdate_taken io_exuWriteback_1_bits_robIdx_value
    //     io_exuWriteback_1_valid io_exuWriteback_20_bits_debug_isMMIO io_exuWriteback_20_bits_debug_isNCIO
    //     io_exuWriteback_20_bits_debug_isPerfCnt io_exuWriteback_20_bits_robIdx_value io_exuWriteback_20_valid
    //     io_exuWriteback_21_bits_debug_isMMIO io_exuWriteback_21_bits_debug_isNCIO
    //     io_exuWriteback_21_bits_debug_isPerfCnt io_exuWriteback_21_bits_robIdx_value io_exuWriteback_21_valid
    //     io_exuWriteback_22_bits_debug_isMMIO io_exuWriteback_22_bits_debug_isNCIO
    //     io_exuWriteback_22_bits_debug_isPerfCnt io_exuWriteback_22_bits_robIdx_value io_exuWriteback_22_valid
    //     io_exuWriteback_23_bits_debug_isMMIO io_exuWriteback_23_bits_debug_isNCIO
    //     io_exuWriteback_23_bits_debug_isPerfCnt io_exuWriteback_23_bits_robIdx_value io_exuWriteback_23_valid
    //     io_exuWriteback_24_bits_debug_isMMIO io_exuWriteback_24_bits_debug_isNCIO
    //     io_exuWriteback_24_bits_debug_isPerfCnt io_exuWriteback_24_bits_robIdx_value io_exuWriteback_24_valid
    //     io_exuWriteback_25_bits_robIdx_value io_exuWriteback_25_valid io_exuWriteback_26_bits_robIdx_value
    //     io_exuWriteback_26_valid io_exuWriteback_2_bits_robIdx_value io_exuWriteback_2_valid
    //     io_exuWriteback_3_bits_redirect_bits_cfiUpdate_taken io_exuWriteback_3_bits_robIdx_value
    //     io_exuWriteback_3_valid io_exuWriteback_4_bits_robIdx_value io_exuWriteback_4_valid
    //     io_exuWriteback_5_bits_fflags io_exuWriteback_5_bits_redirect_bits_cfiUpdate_taken
    //     io_exuWriteback_5_bits_robIdx_value io_exuWriteback_5_bits_wflags io_exuWriteback_5_valid
    //     io_exuWriteback_6_bits_robIdx_value io_exuWriteback_6_valid io_exuWriteback_7_bits_debug_isPerfCnt
    //     io_exuWriteback_7_bits_robIdx_value io_exuWriteback_7_valid io_exuWriteback_8_bits_fflags
    //     io_exuWriteback_8_bits_robIdx_value io_exuWriteback_8_bits_wflags io_exuWriteback_8_valid
    //     io_exuWriteback_9_bits_fflags io_exuWriteback_9_bits_robIdx_value io_exuWriteback_9_bits_wflags
    //     io_exuWriteback_9_valid io_fromVecExcpMod_busy io_lsq_loadMmioUop_0_robIdx_value
    //     io_lsq_loadMmioUop_1_robIdx_value io_lsq_loadMmioUop_2_robIdx_value io_lsq_loadMmio_0 io_lsq_loadMmio_1
    //     io_lsq_loadMmio_2 io_lsq_storeMmioUop_robIdx_value io_readGPAMemData_gpaddr
    //     io_readGPAMemData_isForVSnonLeafPTE io_redirect_bits_cfiUpdate_isMisPred io_redirect_bits_level
    //     io_redirect_bits_robIdx_flag io_redirect_bits_robIdx_value io_redirect_valid io_snpt_flushVec_0
    //     io_snpt_flushVec_1 io_snpt_flushVec_2 io_snpt_flushVec_3 io_snpt_snptSelect io_snpt_useSnpt
    //     io_trace_blockCommit io_wfi_enable io_wfi_safeFromFrontend io_wfi_safeFromMem io_writebackNeedFlush_0
    //     io_writebackNeedFlush_1 io_writebackNeedFlush_10 io_writebackNeedFlush_11 io_writebackNeedFlush_12
    //     io_writebackNeedFlush_2 io_writebackNeedFlush_6 io_writebackNeedFlush_7 io_writebackNeedFlush_8
    //     io_writebackNeedFlush_9 io_writebackNums_0_bits io_writebackNums_10_bits io_writebackNums_11_bits
    //     io_writebackNums_12_bits io_writebackNums_13_bits io_writebackNums_14_bits io_writebackNums_15_bits
    //     io_writebackNums_16_bits io_writebackNums_17_bits io_writebackNums_18_bits io_writebackNums_19_bits
    //     io_writebackNums_1_bits io_writebackNums_20_bits io_writebackNums_21_bits io_writebackNums_22_bits
    //     io_writebackNums_23_bits io_writebackNums_24_bits io_writebackNums_2_bits io_writebackNums_3_bits
    //     io_writebackNums_4_bits io_writebackNums_5_bits io_writebackNums_6_bits io_writebackNums_7_bits
    //     io_writebackNums_8_bits io_writebackNums_9_bits io_writeback_13_bits_exceptionVec_2
    //     io_writeback_13_bits_robIdx_flag io_writeback_13_bits_robIdx_value io_writeback_13_valid
    //     io_writeback_14_bits_exceptionVec_2 io_writeback_14_bits_robIdx_flag io_writeback_14_bits_robIdx_value
    //     io_writeback_14_valid io_writeback_15_bits_robIdx_flag io_writeback_15_bits_robIdx_value
    //     io_writeback_16_bits_robIdx_flag io_writeback_16_bits_robIdx_value io_writeback_17_bits_robIdx_flag
    //     io_writeback_17_bits_robIdx_value io_writeback_18_bits_exceptionVec_0 io_writeback_18_bits_exceptionVec_1
    //     io_writeback_18_bits_exceptionVec_10 io_writeback_18_bits_exceptionVec_11
    //     io_writeback_18_bits_exceptionVec_12 io_writeback_18_bits_exceptionVec_13
    //     io_writeback_18_bits_exceptionVec_14 io_writeback_18_bits_exceptionVec_15
    //     io_writeback_18_bits_exceptionVec_16 io_writeback_18_bits_exceptionVec_17
    //     io_writeback_18_bits_exceptionVec_18 io_writeback_18_bits_exceptionVec_19
    //     io_writeback_18_bits_exceptionVec_2 io_writeback_18_bits_exceptionVec_20
    //     io_writeback_18_bits_exceptionVec_21 io_writeback_18_bits_exceptionVec_22
    //     io_writeback_18_bits_exceptionVec_23 io_writeback_18_bits_exceptionVec_3
    //     io_writeback_18_bits_exceptionVec_4 io_writeback_18_bits_exceptionVec_5
    //     io_writeback_18_bits_exceptionVec_6 io_writeback_18_bits_exceptionVec_7
    //     io_writeback_18_bits_exceptionVec_8 io_writeback_18_bits_exceptionVec_9 io_writeback_18_bits_flushPipe
    //     io_writeback_18_bits_robIdx_flag io_writeback_18_bits_robIdx_value io_writeback_18_bits_trigger
    //     io_writeback_18_valid io_writeback_19_bits_exceptionVec_15 io_writeback_19_bits_exceptionVec_19
    //     io_writeback_19_bits_exceptionVec_23 io_writeback_19_bits_exceptionVec_3
    //     io_writeback_19_bits_exceptionVec_6 io_writeback_19_bits_exceptionVec_7 io_writeback_19_bits_robIdx_flag
    //     io_writeback_19_bits_robIdx_value io_writeback_19_bits_trigger io_writeback_19_valid
    //     io_writeback_1_bits_redirect_bits_cfiUpdate_isMisPred io_writeback_1_bits_redirect_valid
    //     io_writeback_1_valid io_writeback_20_bits_exceptionVec_0 io_writeback_20_bits_exceptionVec_1
    //     io_writeback_20_bits_exceptionVec_10 io_writeback_20_bits_exceptionVec_11
    //     io_writeback_20_bits_exceptionVec_12 io_writeback_20_bits_exceptionVec_13
    //     io_writeback_20_bits_exceptionVec_14 io_writeback_20_bits_exceptionVec_15
    //     io_writeback_20_bits_exceptionVec_16 io_writeback_20_bits_exceptionVec_17
    //     io_writeback_20_bits_exceptionVec_18 io_writeback_20_bits_exceptionVec_19
    //     io_writeback_20_bits_exceptionVec_2 io_writeback_20_bits_exceptionVec_20
    //     io_writeback_20_bits_exceptionVec_21 io_writeback_20_bits_exceptionVec_22
    //     io_writeback_20_bits_exceptionVec_23 io_writeback_20_bits_exceptionVec_3
    //     io_writeback_20_bits_exceptionVec_4 io_writeback_20_bits_exceptionVec_5
    //     io_writeback_20_bits_exceptionVec_6 io_writeback_20_bits_exceptionVec_7
    //     io_writeback_20_bits_exceptionVec_8 io_writeback_20_bits_exceptionVec_9 io_writeback_20_bits_flushPipe
    //     io_writeback_20_bits_replay io_writeback_20_bits_robIdx_flag io_writeback_20_bits_robIdx_value
    //     io_writeback_20_bits_trigger io_writeback_20_valid io_writeback_21_bits_exceptionVec_13
    //     io_writeback_21_bits_exceptionVec_19 io_writeback_21_bits_exceptionVec_21
    //     io_writeback_21_bits_exceptionVec_3 io_writeback_21_bits_exceptionVec_4
    //     io_writeback_21_bits_exceptionVec_5 io_writeback_21_bits_flushPipe io_writeback_21_bits_replay
    //     io_writeback_21_bits_robIdx_flag io_writeback_21_bits_robIdx_value io_writeback_21_bits_trigger
    //     io_writeback_21_valid io_writeback_22_bits_exceptionVec_13 io_writeback_22_bits_exceptionVec_19
    //     io_writeback_22_bits_exceptionVec_21 io_writeback_22_bits_exceptionVec_3
    //     io_writeback_22_bits_exceptionVec_4 io_writeback_22_bits_exceptionVec_5 io_writeback_22_bits_flushPipe
    //     io_writeback_22_bits_replay io_writeback_22_bits_robIdx_flag io_writeback_22_bits_robIdx_value
    //     io_writeback_22_bits_trigger io_writeback_22_valid io_writeback_23_bits_exceptionVec_0
    //     io_writeback_23_bits_exceptionVec_1 io_writeback_23_bits_exceptionVec_10
    //     io_writeback_23_bits_exceptionVec_11 io_writeback_23_bits_exceptionVec_12
    //     io_writeback_23_bits_exceptionVec_13 io_writeback_23_bits_exceptionVec_14
    //     io_writeback_23_bits_exceptionVec_15 io_writeback_23_bits_exceptionVec_16
    //     io_writeback_23_bits_exceptionVec_17 io_writeback_23_bits_exceptionVec_18
    //     io_writeback_23_bits_exceptionVec_19 io_writeback_23_bits_exceptionVec_2
    //     io_writeback_23_bits_exceptionVec_20 io_writeback_23_bits_exceptionVec_21
    //     io_writeback_23_bits_exceptionVec_22 io_writeback_23_bits_exceptionVec_23
    //     io_writeback_23_bits_exceptionVec_3 io_writeback_23_bits_exceptionVec_4
    //     io_writeback_23_bits_exceptionVec_5 io_writeback_23_bits_exceptionVec_6
    //     io_writeback_23_bits_exceptionVec_7 io_writeback_23_bits_exceptionVec_8
    //     io_writeback_23_bits_exceptionVec_9 io_writeback_23_bits_flushPipe io_writeback_23_bits_replay
    //     io_writeback_23_bits_robIdx_flag io_writeback_23_bits_robIdx_value io_writeback_23_bits_trigger
    //     io_writeback_23_bits_vls_isIndexed io_writeback_23_bits_vls_isStrided io_writeback_23_bits_vls_isVecLoad
    //     io_writeback_23_bits_vls_isVlm io_writeback_23_bits_vls_isWhole io_writeback_23_bits_vls_vpu_nf
    //     io_writeback_23_bits_vls_vpu_veew io_writeback_23_bits_vls_vpu_vlmul io_writeback_23_bits_vls_vpu_vsew
    //     io_writeback_23_bits_vls_vpu_vstart io_writeback_23_bits_vls_vpu_vuopIdx io_writeback_23_valid
    //     io_writeback_24_bits_exceptionVec_13 io_writeback_24_bits_exceptionVec_15
    //     io_writeback_24_bits_exceptionVec_19 io_writeback_24_bits_exceptionVec_21
    //     io_writeback_24_bits_exceptionVec_23 io_writeback_24_bits_exceptionVec_3
    //     io_writeback_24_bits_exceptionVec_4 io_writeback_24_bits_exceptionVec_5
    //     io_writeback_24_bits_exceptionVec_6 io_writeback_24_bits_exceptionVec_7 io_writeback_24_bits_flushPipe
    //     io_writeback_24_bits_replay io_writeback_24_bits_robIdx_flag io_writeback_24_bits_robIdx_value
    //     io_writeback_24_bits_trigger io_writeback_24_bits_vls_isIndexed io_writeback_24_bits_vls_isStrided
    //     io_writeback_24_bits_vls_isVecLoad io_writeback_24_bits_vls_isVlm io_writeback_24_bits_vls_isWhole
    //     io_writeback_24_bits_vls_vpu_nf io_writeback_24_bits_vls_vpu_veew io_writeback_24_bits_vls_vpu_vlmul
    //     io_writeback_24_bits_vls_vpu_vsew io_writeback_24_bits_vls_vpu_vstart io_writeback_24_bits_vls_vpu_vuopIdx
    //     io_writeback_24_valid io_writeback_3_bits_redirect_bits_cfiUpdate_isMisPred
    //     io_writeback_3_bits_redirect_valid io_writeback_3_valid
    //     io_writeback_5_bits_redirect_bits_cfiUpdate_isMisPred io_writeback_5_bits_redirect_valid
    //     io_writeback_5_valid io_writeback_7_bits_exceptionVec_10 io_writeback_7_bits_exceptionVec_11
    //     io_writeback_7_bits_exceptionVec_2 io_writeback_7_bits_exceptionVec_22 io_writeback_7_bits_exceptionVec_3
    //     io_writeback_7_bits_exceptionVec_8 io_writeback_7_bits_exceptionVec_9 io_writeback_7_bits_flushPipe
    //     io_writeback_7_bits_redirect_bits_cfiUpdate_isMisPred io_writeback_7_bits_redirect_valid
    //     io_writeback_7_bits_robIdx_flag io_writeback_7_bits_robIdx_value io_writeback_7_bits_satpFlushPipe
    //     io_writeback_7_valid reset
    phaseControl(in, q, t);
    out.io_commits_isCommit = t.commit;
    out.io_cpu_halt = q.wfi && in.io_wfi_safeFromFrontend && in.io_wfi_safeFromMem;
    out.io_diffRatCommitRobIdx_valid = (t.commit && t.commitMask) || q.vlsCommit;
    out.io_enq_canAccept = t.accept;
    out.io_enq_canAcceptForDispatch = t.dispatchAccept;
    out.io_exception_bits_gpaddr = in.io_readGPAMemData_gpaddr;
    out.io_trace_traceCommitInfo_blocks_0_valid = q.ioExcValid || (t.commit && bit(t.commitMask, 0));
    out.io_trace_traceCommitInfo_blocks_1_valid = t.commit && bit(t.commitMask, 1);
    out.io_trace_traceCommitInfo_blocks_2_valid = t.commit && bit(t.commitMask, 2);
    out.io_trace_traceCommitInfo_blocks_3_valid = t.commit && bit(t.commitMask, 3);
    out.io_trace_traceCommitInfo_blocks_4_valid = t.commit && bit(t.commitMask, 4);
    out.io_trace_traceCommitInfo_blocks_5_valid = t.commit && bit(t.commitMask, 5);
    out.io_trace_traceCommitInfo_blocks_6_valid = t.commit && bit(t.commitMask, 6);
    out.io_trace_traceCommitInfo_blocks_7_valid = t.commit && bit(t.commitMask, 7);
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    const Request req[6] = {request0(in, t.accept), request1(in, t.accept), request2(in, t.accept),
                            request3(in, t.accept), request4(in, t.accept), request5(in, t.accept)};
    const auto p = computePre(in, q, t, req);
    nextPtrsCtrl(in, q, t, p, d);
    nextWfiStuck(in, q, t, p, d);
    nextSnapshots(q, p, d);
    nextCsrLsqMmio(in, q, t, p, d);
    nextPerfPipe(in, q, t, p, d);
    nextIoExcpVec(q, t, p, d);
    nextExcpEnq(q, t, p, d);
    nextExcpS0(q, t, p, d);
    nextExcpS1Cur(q, t, p, d);
    nextRabCtrl(q, p, d);
    nextRabOut(q, p, d);
    nextVtCtrl(q, p, d);
    nextVtPipe(q, p, d);
    nextBank<0>(q, p, d);
    nextBank<1>(q, p, d);
    nextBank<2>(q, p, d);
    nextBank<3>(q, p, d);
    nextBank<4>(q, p, d);
    nextBank<5>(q, p, d);
    nextBank<6>(q, p, d);
    nextBank<7>(q, p, d);
    // <<< END OF YOUR NEXT STATE
  }
  // one cycle as the composed tile runs it (the unit check uses this): in/out/q/d/t are the members below
  In in; Out out; Q q, d; Tmp t;
  void cycle() {
    t = Tmp{}; ph_state(q, t, out);
    ph_0(in, q, t, out);
    { llmcpp::DArrSync s_; d = q; }
    ph_next(in, q, t, d);
  }
  void seq() { llmcpp::DArrSync s_; q = d; }
  // >>> OPTIONAL care rule: payload outputs compared only while their valid is set (never valids/readies/control)
  // static void care(const Out& ref, Care& c) { if (!ref.x_valid) c.x_bits_y = false; }
  // <<< END OF OPTIONAL care rule
};
static_assert(std::is_same_v<Rob::In, Rob_In> && std::is_same_v<Rob::Out, Rob_Out> && Rob::kFrameV3, "Rob: the generated frame was changed");
