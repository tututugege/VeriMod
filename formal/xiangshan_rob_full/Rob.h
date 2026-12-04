// Rob model, skeleton v3 (Dual-Mode: Fast Sim <-> Formal ESBMC, zero #ifdef).
// Behaviour: the SV module Rob, cycle-exact on every output, every cycle.
#pragma once
#include "llmcpp3_rt.h"
#include "llmcpp_dual.h"
#include "gen/Rob_ports.h"
#include "chisel_util.h"
#include "fp_soft.h"
#include "xs_cfg.h"
#include "xs_consts.h"
#include "gen/Rob_io.h"
struct Rob {
  using In = Rob_In; using Out = Rob_Out; using Care = Rob_Care; using Out_S = Rob_Out_S;
  using In_0 = Rob_In_0; using Out_0 = Rob_Out_0;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: dual-mode bank-split Sram/SmallTab + bitmasks, zero #ifdef
    struct Rename {
      uint8_t ldest, pdest, rfWen, fpWen, vecWen, v0Wen, vlWen, isMove;
    };
    struct VType {
      uint8_t illegal, vlmul, vma, vsew, vta, isVsetvl;
    };
    struct VtWrite {
      uint8_t addr;
      VType data;
    };
    struct ColdEntry {
      uint8_t ftq, ftqOffset, commitType, instrSize, iretire, ilastsize;
      bool interruptSafe, isRVC, isVset, isHls, dirtyFs, dirtyVs, wflags;
    };
    struct HotEntry {
      uint8_t realDestSize, uops, itype;
      bool stdDone;
    };
    struct Entry {
      uint8_t ftq, ftqOffset, commitType, instrSize, itype, iretire, ilastsize;
      uint8_t realDestSize, uops, fflags;
      bool valid, stdDone, needFlush, mmio, interruptSafe, isRVC, isVset, isHls;
      bool vls, dirtyFs, dirtyVs, wflags, vxsat;
    };
    struct Exception {
      unsigned ptr, ftq, ftqOffset, vector, trigger, vuop, nf, vsew, veew, vlmul;
      uint64_t vstart;
      bool valid, hasException, flushPipe, satp, replay, singleStep, crossPageIPFFix;
      bool isFetchMalAddr, satpFlushFirstFetchFault, isVset, isEnq, vstartEn;
      bool isVecLoad, isVlm, isStride, isIndexed, isWhole;
    };
    struct Queue {
      unsigned enq, deq, walk, state, commitSize, walkSize, specialSize;
      bool full, dispatchFull, robWalkEnd;
    };
    struct Snapshot {
      unsigned rob, rab, vtype;
      VType spec;
    };
    struct Perf {
      uint16_t event[19];
    };

    template <int B> struct ColdTag {};
    template <int B> struct HotTag {};
    template <int B> struct RenTag {};
    template <int B> struct VtBankTag {};
    struct GroupTag {};
    struct RenOutTag {};
    struct MapOutTag {};
    struct VtWTag {};
    struct SnapTag {};
    struct Wb0Tag {};

    uint32_t entry_valid[8]{};
    uint32_t entry_needFlush[8]{};
    uint32_t entry_mmio[8]{};
    uint32_t entry_vxsat[8]{};
    uint32_t entry_vls[8]{};
    uint32_t entry_ff0[8]{}, entry_ff1[8]{}, entry_ff2[8]{}, entry_ff3[8]{}, entry_ff4[8]{};
    llmcpp::Sram<ColdEntry, 20, 1, ColdTag<0>> cold0;
    llmcpp::Sram<ColdEntry, 20, 1, ColdTag<1>> cold1;
    llmcpp::Sram<ColdEntry, 20, 1, ColdTag<2>> cold2;
    llmcpp::Sram<ColdEntry, 20, 1, ColdTag<3>> cold3;
    llmcpp::Sram<ColdEntry, 20, 1, ColdTag<4>> cold4;
    llmcpp::Sram<ColdEntry, 20, 1, ColdTag<5>> cold5;
    llmcpp::Sram<ColdEntry, 20, 1, ColdTag<6>> cold6;
    llmcpp::Sram<ColdEntry, 20, 1, ColdTag<7>> cold7;
    llmcpp::SmallTab<HotEntry, 20, HotTag<0>> hot0;
    llmcpp::SmallTab<HotEntry, 20, HotTag<1>> hot1;
    llmcpp::SmallTab<HotEntry, 20, HotTag<2>> hot2;
    llmcpp::SmallTab<HotEntry, 20, HotTag<3>> hot3;
    llmcpp::SmallTab<HotEntry, 20, HotTag<4>> hot4;
    llmcpp::SmallTab<HotEntry, 20, HotTag<5>> hot5;
    llmcpp::SmallTab<HotEntry, 20, HotTag<6>> hot6;
    llmcpp::SmallTab<HotEntry, 20, HotTag<7>> hot7;

    llmcpp::SmallTab<Entry, 8, GroupTag> group;

    llmcpp::Sram<Rename, 32, 1, RenTag<0>> ren0;
    llmcpp::Sram<Rename, 32, 1, RenTag<1>> ren1;
    llmcpp::Sram<Rename, 32, 1, RenTag<2>> ren2;
    llmcpp::Sram<Rename, 32, 1, RenTag<3>> ren3;
    llmcpp::Sram<Rename, 32, 1, RenTag<4>> ren4;
    llmcpp::Sram<Rename, 32, 1, RenTag<5>> ren5;
    llmcpp::Sram<Rename, 32, 1, RenTag<6>> ren6;
    llmcpp::Sram<Rename, 32, 1, RenTag<7>> ren7;
    llmcpp::SmallTab<Rename, 6, RenOutTag> renameOut;
    llmcpp::SmallTab<Rename, 6, MapOutTag> mapOut;

    llmcpp::SmallTab<VType, 16, VtBankTag<0>> vtBank0;
    llmcpp::SmallTab<VType, 16, VtBankTag<1>> vtBank1;
    llmcpp::SmallTab<VType, 16, VtBankTag<2>> vtBank2;
    llmcpp::SmallTab<VType, 16, VtBankTag<3>> vtBank3;
    llmcpp::SmallTab<VtWrite, 6, VtWTag> vtW;
    uint8_t vtWMask{};

    llmcpp::SmallTab<Snapshot, 4, SnapTag> snapshots;
    llmcpp::SmallTab<Exception, 5, Wb0Tag> wb0;

    unsigned enq{}, deq{}, bank{}, committed{}, skipWalk{};
    unsigned walk{}, walkTrue{}, walking{}, lastWalk{}, walkLow{};
    unsigned redirectBegin{}, redirectEnd{};
    bool redirectDelayed{}, redirectAll{}, walkingState{}, enqFull{}, dispatchFull{};
    bool blockBackward{}, waitForward{}, empty{}, wfi{}, wfiPrevious{}, wfiEvent{}, wfiEventDelayed{};
    unsigned wfiCycles{}, mispredBlock{}, flushBlock{}, redirectHit{}, stuck{};
    unsigned snapEnq{}, snapDeq{}, snapValid{};
    bool initialized{}, walkInit{}, walkingInit{}, intr{}, flushed{}, lastFlush{}, readyDelay{};
    Exception exception{}, enqException{}, wb1{}, exceptionOut{}, vecException{};
    bool exceptionValid{}, exceptionInterrupt{}, exceptionHls{}, exceptionPcBkpt{};
    unsigned exceptionCommitType{};
    bool vectorCommit{}, vectorLock{}, vectorReady{}, vectorLoadException{}, rabVecException{};
    unsigned vectorCommitSize{}, vectorReadyPipe{};
    bool vsetDelay{}, vsetDelay2{};
    Queue rab{}, vt{};
    unsigned renameCommitMask{}, renameWalkMask{}, mapMask{};
    bool renameCommit{}, renameWalk{};
    VType resumeType{}, snapshotType{};
    bool resumeValid{}, useSnapshot{}, walkToArch{};
    unsigned vtPrevious{};
    unsigned vtRead{};
    bool csrFflagsValid{}, csrDirtyFs{}, csrDirtyVs{}, csrVxsatValid{}, csrVxsat{}, csrVstartValid{};
    unsigned csrFflags{};
    uint64_t csrVstart{};
    bool isCommitReg{};
    uint16_t trueCommitCnt{};
    uint8_t perfFuseMask{}, perfLoadMask{}, perfBranchMask{}, perfStoreMask{};
    bool pendingMMIOld{}, pendingst{}, errorStage{}, errorOut{};
    unsigned pendingPtr{}, storeCommit{};
    unsigned mmio0{}, mmio1{}, mmio2{}, mmio3{}, mmioMask{};
    Perf perf0{}, perf1{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES
    unsigned commitMask, lineMask, diffPtr, vtCommitCount;
    bool interrupt, needFlush, hasException, hasFlushPipe, replay, vlsException, vlsFlush;
    bool exceptionHappen, flush, flushLevel, commit, accept, deqEnable;
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
  using Entry = Q::Entry;
  using ColdEntry = Q::ColdEntry;
  using HotEntry = Q::HotEntry;
  using Exception = Q::Exception;
  using Rename = Q::Rename;
  using VType = Q::VType;
  using VtWrite = Q::VtWrite;
  using Queue = Q::Queue;

  static constexpr unsigned kRobSize = 160;
  static constexpr unsigned kRenameSize = 256;
  static constexpr unsigned kVTypeSize = 64;
  static unsigned advance(unsigned ptr, unsigned n, unsigned size = kRobSize) {
    const unsigned m = 2u * size;
    const unsigned s = ptr + n;
    return s >= m ? (s - m) : s;
  }
  static unsigned index(unsigned ptr) { return ptr >= kRobSize ? (ptr - kRobSize) : ptr; }
  static unsigned flag(unsigned ptr) { return ptr >= kRobSize; }
  static unsigned distance(unsigned a, unsigned b, unsigned size = kRobSize) {
    const unsigned m = 2u * size;
    const unsigned d = a + m - b;
    return d >= m ? (d - m) : d;
  }
  static unsigned wrapRob(unsigned x) { return x >= kRobSize ? (x - kRobSize) : x; }
  static bool after(unsigned a, unsigned b) {
    return ((flag(a) ^ flag(b)) ^ (index(a) > index(b))) != 0;
  }
  static bool bit(unsigned mask, unsigned i) { return (mask >> i) & 1; }
  static unsigned min(unsigned a, unsigned b) { return a < b ? a : b; }
  static bool ready(const Entry& e) { return e.uops == 0 && e.stdDone; }
  static bool traps(const Exception& e) { return e.vector || e.singleStep || e.trigger == 1; }
  static bool hasExceptionEvent(const Exception& e) {
    return e.hasException || e.flushPipe || e.replay || e.singleStep || e.trigger == 1;
  }
  static bool older(const Exception& a, const Exception& b) {
    return !b.valid || (a.valid && (after(b.ptr, a.ptr) || (a.ptr == b.ptr && a.vuop < b.vuop)));
  }
  static bool killed(const Exception& e, bool redirect, unsigned ptr, bool self, bool flush) {
    return flush || (redirect && (after(e.ptr, ptr) || (self && e.ptr == ptr)));
  }
  static bool writes(const Rename& x) {
    return x.rfWen || x.fpWen || x.vecWen || x.v0Wen || x.vlWen;
  }

  // Banked storage helpers
  static bool entryValid(const Q& q, unsigned b, unsigned r) {
    return ((q.entry_valid[b] >> r) & 1u) != 0;
  }
  static bool entryNeedFlush(const Q& q, unsigned b, unsigned r) {
    return ((q.entry_needFlush[b] >> r) & 1u) != 0;
  }
  static bool entryMmio(const Q& q, unsigned b, unsigned r) {
    return ((q.entry_mmio[b] >> r) & 1u) != 0;
  }
  static bool entryVxsat(const Q& q, unsigned b, unsigned r) {
    return ((q.entry_vxsat[b] >> r) & 1u) != 0;
  }
  static bool entryVls(const Q& q, unsigned b, unsigned r) {
    return ((q.entry_vls[b] >> r) & 1u) != 0;
  }
  static uint8_t entryFflags(const Q& q, unsigned b, unsigned r) {
    return (uint8_t)((((q.entry_ff0[b] >> r) & 1u) << 0) |
                     (((q.entry_ff1[b] >> r) & 1u) << 1) |
                     (((q.entry_ff2[b] >> r) & 1u) << 2) |
                     (((q.entry_ff3[b] >> r) & 1u) << 3) |
                     (((q.entry_ff4[b] >> r) & 1u) << 4));
  }
  template <int B> static ColdEntry getColdC(const Q& q, unsigned r) {
    if constexpr (B == 0) return q.cold0[r];
    else if constexpr (B == 1) return q.cold1[r];
    else if constexpr (B == 2) return q.cold2[r];
    else if constexpr (B == 3) return q.cold3[r];
    else if constexpr (B == 4) return q.cold4[r];
    else if constexpr (B == 5) return q.cold5[r];
    else if constexpr (B == 6) return q.cold6[r];
    else return q.cold7[r];
  }
  template <int B> static void writeColdC(D& d, unsigned r, const ColdEntry& v) {
    if constexpr (B == 0) d.cold0.write(r, v);
    else if constexpr (B == 1) d.cold1.write(r, v);
    else if constexpr (B == 2) d.cold2.write(r, v);
    else if constexpr (B == 3) d.cold3.write(r, v);
    else if constexpr (B == 4) d.cold4.write(r, v);
    else if constexpr (B == 5) d.cold5.write(r, v);
    else if constexpr (B == 6) d.cold6.write(r, v);
    else d.cold7.write(r, v);
  }
  static ColdEntry getCold(const Q& q, unsigned b, unsigned r) {
    switch (b) {
      case 0: return q.cold0[r];
      case 1: return q.cold1[r];
      case 2: return q.cold2[r];
      case 3: return q.cold3[r];
      case 4: return q.cold4[r];
      case 5: return q.cold5[r];
      case 6: return q.cold6[r];
      default: return q.cold7[r];
    }
  }
  template <int B> static HotEntry getHotC(const Q& q, unsigned r) {
    if constexpr (B == 0) return q.hot0[r];
    else if constexpr (B == 1) return q.hot1[r];
    else if constexpr (B == 2) return q.hot2[r];
    else if constexpr (B == 3) return q.hot3[r];
    else if constexpr (B == 4) return q.hot4[r];
    else if constexpr (B == 5) return q.hot5[r];
    else if constexpr (B == 6) return q.hot6[r];
    else return q.hot7[r];
  }
  template <int B> static void setHotC(D& d, unsigned r, const HotEntry& v) {
    if constexpr (B == 0) d.hot0.set(r, v);
    else if constexpr (B == 1) d.hot1.set(r, v);
    else if constexpr (B == 2) d.hot2.set(r, v);
    else if constexpr (B == 3) d.hot3.set(r, v);
    else if constexpr (B == 4) d.hot4.set(r, v);
    else if constexpr (B == 5) d.hot5.set(r, v);
    else if constexpr (B == 6) d.hot6.set(r, v);
    else d.hot7.set(r, v);
  }
  static HotEntry getHot(const Q& q, unsigned b, unsigned r) {
    switch (b) {
      case 0: return q.hot0[r];
      case 1: return q.hot1[r];
      case 2: return q.hot2[r];
      case 3: return q.hot3[r];
      case 4: return q.hot4[r];
      case 5: return q.hot5[r];
      case 6: return q.hot6[r];
      default: return q.hot7[r];
    }
  }
  static Rename getRen(const Q& q, unsigned idx) {
    const unsigned b = idx & 7u, r = (idx >> 3) & 31u;
    switch (b) {
      case 0: return q.ren0[r];
      case 1: return q.ren1[r];
      case 2: return q.ren2[r];
      case 3: return q.ren3[r];
      case 4: return q.ren4[r];
      case 5: return q.ren5[r];
      case 6: return q.ren6[r];
      default: return q.ren7[r];
    }
  }
  template <int B> static void writeRenC(D& d, unsigned r, const Rename& v) {
    if constexpr (B == 0) d.ren0.write(r, v);
    else if constexpr (B == 1) d.ren1.write(r, v);
    else if constexpr (B == 2) d.ren2.write(r, v);
    else if constexpr (B == 3) d.ren3.write(r, v);
    else if constexpr (B == 4) d.ren4.write(r, v);
    else if constexpr (B == 5) d.ren5.write(r, v);
    else if constexpr (B == 6) d.ren6.write(r, v);
    else d.ren7.write(r, v);
  }
  static VType getVt(const Q& q, unsigned idx) {
    if (q.vtWMask) {
      bool hit = false;
      VType byp{};
      LLMCPP_FOR_EACH_BIT(p, 6, q.vtWMask) {
        const VtWrite w = q.vtW[(unsigned)p];
        if (w.addr == idx) {
          hit = true;
          byp.illegal |= w.data.illegal;
          byp.vma |= w.data.vma;
          byp.vta |= w.data.vta;
          byp.vsew |= w.data.vsew;
          byp.vlmul |= w.data.vlmul;
          byp.isVsetvl |= w.data.isVsetvl;
        }
      }
      if (hit) return byp;
    }
    const unsigned b = (idx >> 4) & 3u, r = idx & 15u;
    switch (b) {
      case 0: return q.vtBank0[r];
      case 1: return q.vtBank1[r];
      case 2: return q.vtBank2[r];
      default: return q.vtBank3[r];
    }
  }
  template <int B> static void setVtC(D& d, unsigned r, const VType& v) {
    if constexpr (B == 0) d.vtBank0.set(r, v);
    else if constexpr (B == 1) d.vtBank1.set(r, v);
    else if constexpr (B == 2) d.vtBank2.set(r, v);
    else d.vtBank3.set(r, v);
  }
  static bool getVtIsVsetvl(const Q& q, unsigned idx) {
    if (q.vtWMask) {
      bool hit = false, val = false;
      LLMCPP_FOR_EACH_BIT(p, 6, q.vtWMask) {
        const VtWrite w = q.vtW[(unsigned)p];
        if (w.addr == idx) { hit = true; val |= (w.data.isVsetvl != 0); }
      }
      if (hit) return val;
    }
    const unsigned b = (idx >> 4) & 3u, r = idx & 15u;
    switch (b) {
      case 0: return q.vtBank0[r].isVsetvl != 0;
      case 1: return q.vtBank1[r].isVsetvl != 0;
      case 2: return q.vtBank2[r].isVsetvl != 0;
      default: return q.vtBank3[r].isVsetvl != 0;
    }
  }
  template <int B> static Entry assembleEntryC(const Q& q, unsigned r) {
    const ColdEntry c = getColdC<B>(q, r);
    const HotEntry h = getHotC<B>(q, r);
    Entry e{};
    e.ftq = c.ftq;
    e.ftqOffset = c.ftqOffset;
    e.commitType = c.commitType;
    e.instrSize = c.instrSize;
    e.iretire = c.iretire;
    e.ilastsize = c.ilastsize;
    e.interruptSafe = c.interruptSafe;
    e.isRVC = c.isRVC;
    e.isVset = c.isVset;
    e.isHls = c.isHls;
    e.vls = entryVls(q, B, r);
    e.dirtyFs = c.dirtyFs;
    e.dirtyVs = c.dirtyVs;
    e.wflags = c.wflags;
    e.realDestSize = h.realDestSize;
    e.uops = h.uops;
    e.fflags = entryFflags(q, B, r);
    e.itype = h.itype;
    e.valid = entryValid(q, B, r);
    e.stdDone = h.stdDone;
    e.needFlush = entryNeedFlush(q, B, r);
    e.mmio = entryMmio(q, B, r);
    e.vxsat = entryVxsat(q, B, r);
    return e;
  }

  struct Request {
    Entry entry;
    Exception exception;
    Rename rename;
    VType vtype, spec;
    bool valid, first, last, snapshot, block, wait, wfi, store;
  };
  struct Writeback {
    unsigned index, count, fflags;
    bool valid, taken, vxsat, std;
  };
  struct ExceptionWriteback {
    Exception event;
    bool needFlush;
    unsigned group;
  };
  struct EntryEvents {
    unsigned wbCount, destinations, first, flags;
    bool stdDone, flush, taken, sat, mmio;
  };

  static EntryEvents gatherEvents(unsigned slot, uint8_t reqMask, uint32_t wbMask,
                                  uint16_t excMask, const Request (&req)[6],
                                  const Writeback (&wb)[27], const ExceptionWriteback (&exceptionWb)[10],
                                  const unsigned (&mmio)[4], unsigned mmioMask) {
    EntryEvents ev{};
    LLMCPP_FOR_EACH_BIT(i, 6, reqMask) {
      const auto& r = req[(unsigned)i];
      if (index(r.exception.ptr) == slot) {
        ev.destinations += writes(r.rename);
        if (r.first && !ev.first) ev.first = (unsigned)i + 1u;
      }
    }
    LLMCPP_FOR_EACH_BIT(i, 27, wbMask) {
      const auto& w = wb[(unsigned)i];
      if (w.index == slot) {
        ev.wbCount |= w.count;
        ev.flags |= w.fflags;
        ev.stdDone |= w.std;
        ev.taken |= w.taken;
        ev.sat |= w.vxsat;
      }
    }
    LLMCPP_FOR_EACH_BIT(i, 10, excMask) {
      const auto& w = exceptionWb[(unsigned)i];
      if (index(w.event.ptr) == slot) ev.flush = true;
    }
    LLMCPP_FOR_EACH_BIT(i, 4, mmioMask) {
      if (mmio[(unsigned)i] == slot) ev.mmio = true;
    }
    return ev;
  }

  static HotEntry updateHot(const HotEntry& old, bool oldValid, bool oldNeedFlush, bool oldVxsat,
                            uint8_t oldFflags, bool& newNeedFlush, bool& newVxsat, uint8_t& newFflags,
                            const EntryEvents& ev, const Request (&req)[6], bool bankRead) {
    HotEntry dst = old;
    newNeedFlush = oldNeedFlush;
    newVxsat = oldVxsat;
    newFflags = oldFflags;
    const bool first = ev.first != 0;
    if (!oldValid && first) {
      dst.realDestSize = (uint8_t)ev.destinations;
      dst.uops = (uint8_t)req[ev.first - 1].entry.uops;
      dst.stdDone = !req[ev.first - 1].store;
      newFflags = 0;
      newVxsat = false;
    } else {
      if (oldValid) {
        if (!bankRead || first)
          dst.realDestSize = (uint8_t)((old.realDestSize + ev.destinations) & 127u);
        newNeedFlush = oldNeedFlush || ev.flush;
        dst.uops = (uint8_t)((old.uops - ev.wbCount) & 127u);
        dst.stdDone = old.stdDone || newNeedFlush || ev.stdDone;
      }
      newFflags = (uint8_t)(oldFflags | ev.flags);
      newVxsat = oldVxsat || ev.sat;
    }
    if (oldValid && old.itype == 4 && ev.taken) dst.itype = 5;
    return dst;
  }

  static void updateStatus(Entry& dst, const Entry& old, const EntryEvents& ev,
                           const Request (&req)[6], bool bankRead) {
    const bool first = ev.first != 0;
    if (!old.valid && first) {
      dst.realDestSize = ev.destinations;
      dst.uops = req[ev.first - 1].entry.uops;
      dst.stdDone = !req[ev.first - 1].store;
      dst.fflags = 0;
      dst.vxsat = false;
    } else {
      if (old.valid) {
        if (!bankRead || first)
          dst.realDestSize = (old.realDestSize + ev.destinations) & 127;
        dst.needFlush = old.needFlush || ev.flush;
        dst.uops = (old.uops - ev.wbCount) & 127;
        dst.stdDone = old.stdDone || dst.needFlush || ev.stdDone;
      }
      dst.fflags = old.fflags | ev.flags;
      dst.vxsat = old.vxsat || ev.sat;
    }
    if (old.valid && old.itype == 4 && ev.taken) dst.itype = 5;
  }

  static unsigned queueCount(const Queue& q, unsigned state, unsigned width) {
    if (q.state != state) return 0;
    return min(state == 0 ? q.commitSize : state == 1 ? q.specialSize : q.walkSize, width);
  }
  static bool capacity(const Queue& q, bool dispatch = false) {
    return q.state == 0 && !(dispatch ? q.dispatchFull : q.full);
  }

  static bool stepQueue(const Queue& q, Queue& d, unsigned size, unsigned width,
                        unsigned enq, unsigned commit, unsigned walk, bool robEnd,
                        bool redirect, bool useSnap, unsigned snapshot) {
    const bool vector = size == kVTypeSize;
    const unsigned mask = vector ? 15 : 255;
    const unsigned commitCount = queueCount(q, 0, width);
    const unsigned specialCount = queueCount(q, 1, width);
    const unsigned walkCount = queueCount(q, 2, width);
    const unsigned commitNext = (q.commitSize + commit - commitCount) & mask;
    const unsigned walkNext = (q.walkSize + walk - walkCount) & mask;
    const bool specialRedirect = redirect && !useSnap;
    d.commitSize = specialRedirect ? 0 : commitNext;
    d.walkSize = redirect ? 0 : walkNext;
    d.specialSize = (q.specialSize + (specialRedirect ? commitNext : 0) - specialCount) & mask;
    d.state = q.state;
    if (redirect) d.state = useSnap ? 2 : 1;
    else if (q.state == 1 && (vector ? d.specialSize == 0 : q.specialSize <= width)) d.state = 2;
    else if (q.state == 2 &&
             (vector ? (robEnd || q.robWalkEnd) && walkNext == 0
                     : (q.robWalkEnd || (robEnd && walk == 0)) && q.walkSize <= width))
      d.state = 0;
    d.deq = advance(q.deq, commitCount + specialCount, size);
    d.walk = q.walk;
    if ((q.state == 0 && d.state == 2) || (q.state == 2 && redirect && useSnap))
      d.walk = snapshot;
    else if (q.state == 1 && d.state == 2)
      d.walk = d.deq;
    else if (q.state == 2)
      d.walk = advance(q.walk, walkCount, size);
    d.enq = q.state == 2 && d.state == 0 ? d.walk : advance(q.enq, enq, size);
    const unsigned ev = q.enq & (size - 1u), dv = q.deq & (size - 1u);
    const unsigned ef = q.enq >= size, df = q.deq >= size;
    const unsigned validCnt = (ef == df) ? ((ev - dv) & (size - 1u)) : ((ev + size - dv) & (2u * size - 1u));
    const unsigned used = (validCnt + enq) & (2u * size - 1u);
    d.full = used > size - 6;
    d.dispatchFull = used > size - 12;
    d.robWalkEnd = !redirect && (q.robWalkEnd || robEnd);
    return walkNext == 0;
  }

  static void readRequests(const In& in, Request (&req)[6]) {
    if (in.io_enq_req_0_valid) {
      auto& r = req[0];
      r.valid = true;
      r.entry.ftqOffset = in.io_enq_req_0_bits_ftqOffset;
      r.entry.commitType = in.io_enq_req_0_bits_commitType;
      r.entry.instrSize = in.io_enq_req_0_bits_instrSize;
      r.entry.isVset = in.io_enq_req_0_bits_isVset;
      r.entry.itype = in.io_enq_req_0_bits_traceBlockInPipe_itype;
      r.entry.iretire = in.io_enq_req_0_bits_traceBlockInPipe_iretire;
      r.entry.ilastsize = in.io_enq_req_0_bits_traceBlockInPipe_ilastsize;
      r.entry.dirtyFs = in.io_enq_req_0_bits_dirtyFs;
      r.entry.dirtyVs = in.io_enq_req_0_bits_dirtyVs;
      r.entry.wflags = in.io_enq_req_0_bits_wfflags;
      r.entry.vls = in.io_enq_req_0_bits_vlsInstr;
      r.entry.isRVC = in.io_enq_req_0_bits_preDecodeInfo_isRVC;
      r.entry.uops = in.io_enq_req_0_bits_numWB;
      r.rename.ldest = in.io_enq_req_0_bits_ldest;
      r.rename.pdest = in.io_enq_req_0_bits_pdest;
      r.rename.rfWen = in.io_enq_req_0_bits_rfWen;
      r.rename.fpWen = in.io_enq_req_0_bits_fpWen;
      r.rename.vecWen = in.io_enq_req_0_bits_vecWen;
      r.rename.v0Wen = in.io_enq_req_0_bits_v0Wen;
      r.rename.vlWen = in.io_enq_req_0_bits_vlWen;
      r.rename.isMove = in.io_enq_req_0_bits_isMove;
      r.first = in.io_enq_req_0_bits_firstUop;
      r.last = in.io_enq_req_0_bits_lastUop;
      r.snapshot = in.io_enq_req_0_bits_snapshot;
      r.block = in.io_enq_req_0_bits_blockBackward;
      r.wait = in.io_enq_req_0_bits_waitForward;
      r.exception.hasException = in.io_enq_req_0_bits_hasException;
      r.exception.flushPipe = in.io_enq_req_0_bits_flushPipe;
      r.exception.singleStep = in.io_enq_req_0_bits_singleStep;
      r.exception.crossPageIPFFix = in.io_enq_req_0_bits_crossPageIPFFix;
      r.exception.isFetchMalAddr = in.io_enq_req_0_bits_isFetchMalAddr;
      r.exception.satpFlushFirstFetchFault = in.io_enq_req_0_bits_satpFlushFirstFetchFault;
      r.exception.isVset = in.io_enq_req_0_bits_isVset;
      r.exception.trigger = in.io_enq_req_0_bits_trigger;
      r.exception.ftqOffset = in.io_enq_req_0_bits_ftqOffset;
      r.exception.ptr = in.io_enq_req_0_bits_robIdx_value + kRobSize * in.io_enq_req_0_bits_robIdx_flag;
      r.exception.ftq = in.io_enq_req_0_bits_ftqPtr_value | (in.io_enq_req_0_bits_ftqPtr_flag << 6);
      r.exception.vector = (in.io_enq_req_0_bits_exceptionVec_0 << 0) | (in.io_enq_req_0_bits_exceptionVec_1 << 1) | (in.io_enq_req_0_bits_exceptionVec_2 << 2) | (in.io_enq_req_0_bits_exceptionVec_3 << 3) | (in.io_enq_req_0_bits_exceptionVec_12 << 12) | (in.io_enq_req_0_bits_exceptionVec_20 << 20) | (in.io_enq_req_0_bits_exceptionVec_22 << 22);
      r.entry.ftq = r.exception.ftq;
      r.entry.needFlush = r.exception.hasException || r.exception.flushPipe;
      r.entry.isHls = (in.io_enq_req_0_bits_fuType == 0x8000 || in.io_enq_req_0_bits_fuType == 0x10000) &&
                      (in.io_enq_req_0_bits_fuOpType & 0x1b0) == 0x10;
      r.entry.interruptSafe = (r.entry.commitType & 6) != 2 && !r.entry.isVset && !(in.io_enq_req_0_bits_fuType & ((1u << 9) | (1u << 5) | (1u << 17)));
      r.store = (in.io_enq_req_0_bits_fuType >> 16) & 1;
      r.wfi = in.io_enq_req_0_bits_fuType == 32 && in.io_enq_req_0_bits_fuOpType == 32 && !r.exception.vector && r.exception.trigger != 1;
      r.vtype.illegal = in.io_enq_req_0_bits_vpu_vill;
      r.vtype.vlmul = in.io_enq_req_0_bits_vpu_vlmul;
      r.vtype.vma = in.io_enq_req_0_bits_vpu_vma;
      r.vtype.vsew = in.io_enq_req_0_bits_vpu_vsew;
      r.vtype.vta = in.io_enq_req_0_bits_vpu_vta;
      r.spec.illegal = in.io_enq_req_0_bits_vpu_specVill;
      r.spec.vlmul = in.io_enq_req_0_bits_vpu_specVlmul;
      r.spec.vma = in.io_enq_req_0_bits_vpu_specVma;
      r.spec.vsew = in.io_enq_req_0_bits_vpu_specVsew;
      r.spec.vta = in.io_enq_req_0_bits_vpu_specVta;
      r.vtype.isVsetvl = (in.io_enq_req_0_bits_fuOpType >> 6) & 1;
    }
    if (in.io_enq_req_1_valid) {
      auto& r = req[1];
      r.valid = true;
      r.entry.ftqOffset = in.io_enq_req_1_bits_ftqOffset;
      r.entry.commitType = in.io_enq_req_1_bits_commitType;
      r.entry.instrSize = in.io_enq_req_1_bits_instrSize;
      r.entry.isVset = in.io_enq_req_1_bits_isVset;
      r.entry.itype = in.io_enq_req_1_bits_traceBlockInPipe_itype;
      r.entry.iretire = in.io_enq_req_1_bits_traceBlockInPipe_iretire;
      r.entry.ilastsize = in.io_enq_req_1_bits_traceBlockInPipe_ilastsize;
      r.entry.dirtyFs = in.io_enq_req_1_bits_dirtyFs;
      r.entry.dirtyVs = in.io_enq_req_1_bits_dirtyVs;
      r.entry.wflags = in.io_enq_req_1_bits_wfflags;
      r.entry.vls = in.io_enq_req_1_bits_vlsInstr;
      r.entry.isRVC = in.io_enq_req_1_bits_preDecodeInfo_isRVC;
      r.entry.uops = in.io_enq_req_1_bits_numWB;
      r.rename.ldest = in.io_enq_req_1_bits_ldest;
      r.rename.pdest = in.io_enq_req_1_bits_pdest;
      r.rename.rfWen = in.io_enq_req_1_bits_rfWen;
      r.rename.fpWen = in.io_enq_req_1_bits_fpWen;
      r.rename.vecWen = in.io_enq_req_1_bits_vecWen;
      r.rename.v0Wen = in.io_enq_req_1_bits_v0Wen;
      r.rename.vlWen = in.io_enq_req_1_bits_vlWen;
      r.rename.isMove = in.io_enq_req_1_bits_isMove;
      r.first = in.io_enq_req_1_bits_firstUop;
      r.last = in.io_enq_req_1_bits_lastUop;
      r.snapshot = in.io_enq_req_1_bits_snapshot;
      r.block = in.io_enq_req_1_bits_blockBackward;
      r.wait = in.io_enq_req_1_bits_waitForward;
      r.exception.hasException = in.io_enq_req_1_bits_hasException;
      r.exception.flushPipe = in.io_enq_req_1_bits_flushPipe;
      r.exception.singleStep = in.io_enq_req_1_bits_singleStep;
      r.exception.crossPageIPFFix = in.io_enq_req_1_bits_crossPageIPFFix;
      r.exception.isFetchMalAddr = in.io_enq_req_1_bits_isFetchMalAddr;
      r.exception.satpFlushFirstFetchFault = in.io_enq_req_1_bits_satpFlushFirstFetchFault;
      r.exception.isVset = in.io_enq_req_1_bits_isVset;
      r.exception.trigger = in.io_enq_req_1_bits_trigger;
      r.exception.ftqOffset = in.io_enq_req_1_bits_ftqOffset;
      r.exception.ptr = in.io_enq_req_1_bits_robIdx_value + kRobSize * in.io_enq_req_1_bits_robIdx_flag;
      r.exception.ftq = in.io_enq_req_1_bits_ftqPtr_value | (in.io_enq_req_1_bits_ftqPtr_flag << 6);
      r.exception.vector = (in.io_enq_req_1_bits_exceptionVec_0 << 0) | (in.io_enq_req_1_bits_exceptionVec_1 << 1) | (in.io_enq_req_1_bits_exceptionVec_2 << 2) | (in.io_enq_req_1_bits_exceptionVec_3 << 3) | (in.io_enq_req_1_bits_exceptionVec_12 << 12) | (in.io_enq_req_1_bits_exceptionVec_20 << 20) | (in.io_enq_req_1_bits_exceptionVec_22 << 22);
      r.entry.ftq = r.exception.ftq;
      r.entry.needFlush = r.exception.hasException || r.exception.flushPipe;
      r.entry.isHls = (in.io_enq_req_1_bits_fuType == 0x8000 || in.io_enq_req_1_bits_fuType == 0x10000) &&
                      (in.io_enq_req_1_bits_fuOpType & 0x1b0) == 0x10;
      r.entry.interruptSafe = (r.entry.commitType & 6) != 2 && !r.entry.isVset && !(in.io_enq_req_1_bits_fuType & ((1u << 9) | (1u << 5) | (1u << 17)));
      r.store = (in.io_enq_req_1_bits_fuType >> 16) & 1;
      r.wfi = in.io_enq_req_1_bits_fuType == 32 && in.io_enq_req_1_bits_fuOpType == 32 && !r.exception.vector && r.exception.trigger != 1;
      r.vtype.illegal = in.io_enq_req_1_bits_vpu_vill;
      r.vtype.vlmul = in.io_enq_req_1_bits_vpu_vlmul;
      r.vtype.vma = in.io_enq_req_1_bits_vpu_vma;
      r.vtype.vsew = in.io_enq_req_1_bits_vpu_vsew;
      r.vtype.vta = in.io_enq_req_1_bits_vpu_vta;
      r.spec.illegal = in.io_enq_req_1_bits_vpu_specVill;
      r.spec.vlmul = in.io_enq_req_1_bits_vpu_specVlmul;
      r.spec.vma = in.io_enq_req_1_bits_vpu_specVma;
      r.spec.vsew = in.io_enq_req_1_bits_vpu_specVsew;
      r.spec.vta = in.io_enq_req_1_bits_vpu_specVta;
      r.vtype.isVsetvl = (in.io_enq_req_1_bits_fuOpType >> 6) & 1;
    }
    if (in.io_enq_req_2_valid) {
      auto& r = req[2];
      r.valid = true;
      r.entry.ftqOffset = in.io_enq_req_2_bits_ftqOffset;
      r.entry.commitType = in.io_enq_req_2_bits_commitType;
      r.entry.instrSize = in.io_enq_req_2_bits_instrSize;
      r.entry.isVset = in.io_enq_req_2_bits_isVset;
      r.entry.itype = in.io_enq_req_2_bits_traceBlockInPipe_itype;
      r.entry.iretire = in.io_enq_req_2_bits_traceBlockInPipe_iretire;
      r.entry.ilastsize = in.io_enq_req_2_bits_traceBlockInPipe_ilastsize;
      r.entry.dirtyFs = in.io_enq_req_2_bits_dirtyFs;
      r.entry.dirtyVs = in.io_enq_req_2_bits_dirtyVs;
      r.entry.wflags = in.io_enq_req_2_bits_wfflags;
      r.entry.vls = in.io_enq_req_2_bits_vlsInstr;
      r.entry.isRVC = in.io_enq_req_2_bits_preDecodeInfo_isRVC;
      r.entry.uops = in.io_enq_req_2_bits_numWB;
      r.rename.ldest = in.io_enq_req_2_bits_ldest;
      r.rename.pdest = in.io_enq_req_2_bits_pdest;
      r.rename.rfWen = in.io_enq_req_2_bits_rfWen;
      r.rename.fpWen = in.io_enq_req_2_bits_fpWen;
      r.rename.vecWen = in.io_enq_req_2_bits_vecWen;
      r.rename.v0Wen = in.io_enq_req_2_bits_v0Wen;
      r.rename.vlWen = in.io_enq_req_2_bits_vlWen;
      r.rename.isMove = in.io_enq_req_2_bits_isMove;
      r.first = in.io_enq_req_2_bits_firstUop;
      r.last = in.io_enq_req_2_bits_lastUop;
      r.snapshot = in.io_enq_req_2_bits_snapshot;
      r.block = in.io_enq_req_2_bits_blockBackward;
      r.wait = in.io_enq_req_2_bits_waitForward;
      r.exception.hasException = in.io_enq_req_2_bits_hasException;
      r.exception.flushPipe = in.io_enq_req_2_bits_flushPipe;
      r.exception.singleStep = in.io_enq_req_2_bits_singleStep;
      r.exception.crossPageIPFFix = in.io_enq_req_2_bits_crossPageIPFFix;
      r.exception.isFetchMalAddr = in.io_enq_req_2_bits_isFetchMalAddr;
      r.exception.satpFlushFirstFetchFault = in.io_enq_req_2_bits_satpFlushFirstFetchFault;
      r.exception.isVset = in.io_enq_req_2_bits_isVset;
      r.exception.trigger = in.io_enq_req_2_bits_trigger;
      r.exception.ftqOffset = in.io_enq_req_2_bits_ftqOffset;
      r.exception.ptr = in.io_enq_req_2_bits_robIdx_value + kRobSize * in.io_enq_req_2_bits_robIdx_flag;
      r.exception.ftq = in.io_enq_req_2_bits_ftqPtr_value | (in.io_enq_req_2_bits_ftqPtr_flag << 6);
      r.exception.vector = (in.io_enq_req_2_bits_exceptionVec_0 << 0) | (in.io_enq_req_2_bits_exceptionVec_1 << 1) | (in.io_enq_req_2_bits_exceptionVec_2 << 2) | (in.io_enq_req_2_bits_exceptionVec_3 << 3) | (in.io_enq_req_2_bits_exceptionVec_12 << 12) | (in.io_enq_req_2_bits_exceptionVec_20 << 20) | (in.io_enq_req_2_bits_exceptionVec_22 << 22);
      r.entry.ftq = r.exception.ftq;
      r.entry.needFlush = r.exception.hasException || r.exception.flushPipe;
      r.entry.isHls = (in.io_enq_req_2_bits_fuType == 0x8000 || in.io_enq_req_2_bits_fuType == 0x10000) &&
                      (in.io_enq_req_2_bits_fuOpType & 0x1b0) == 0x10;
      r.entry.interruptSafe = (r.entry.commitType & 6) != 2 && !r.entry.isVset && !(in.io_enq_req_2_bits_fuType & ((1u << 9) | (1u << 5) | (1u << 17)));
      r.store = (in.io_enq_req_2_bits_fuType >> 16) & 1;
      r.wfi = in.io_enq_req_2_bits_fuType == 32 && in.io_enq_req_2_bits_fuOpType == 32 && !r.exception.vector && r.exception.trigger != 1;
      r.vtype.illegal = in.io_enq_req_2_bits_vpu_vill;
      r.vtype.vlmul = in.io_enq_req_2_bits_vpu_vlmul;
      r.vtype.vma = in.io_enq_req_2_bits_vpu_vma;
      r.vtype.vsew = in.io_enq_req_2_bits_vpu_vsew;
      r.vtype.vta = in.io_enq_req_2_bits_vpu_vta;
      r.spec.illegal = in.io_enq_req_2_bits_vpu_specVill;
      r.spec.vlmul = in.io_enq_req_2_bits_vpu_specVlmul;
      r.spec.vma = in.io_enq_req_2_bits_vpu_specVma;
      r.spec.vsew = in.io_enq_req_2_bits_vpu_specVsew;
      r.spec.vta = in.io_enq_req_2_bits_vpu_specVta;
      r.vtype.isVsetvl = (in.io_enq_req_2_bits_fuOpType >> 6) & 1;
    }
    if (in.io_enq_req_3_valid) {
      auto& r = req[3];
      r.valid = true;
      r.entry.ftqOffset = in.io_enq_req_3_bits_ftqOffset;
      r.entry.commitType = in.io_enq_req_3_bits_commitType;
      r.entry.instrSize = in.io_enq_req_3_bits_instrSize;
      r.entry.isVset = in.io_enq_req_3_bits_isVset;
      r.entry.itype = in.io_enq_req_3_bits_traceBlockInPipe_itype;
      r.entry.iretire = in.io_enq_req_3_bits_traceBlockInPipe_iretire;
      r.entry.ilastsize = in.io_enq_req_3_bits_traceBlockInPipe_ilastsize;
      r.entry.dirtyFs = in.io_enq_req_3_bits_dirtyFs;
      r.entry.dirtyVs = in.io_enq_req_3_bits_dirtyVs;
      r.entry.wflags = in.io_enq_req_3_bits_wfflags;
      r.entry.vls = in.io_enq_req_3_bits_vlsInstr;
      r.entry.isRVC = in.io_enq_req_3_bits_preDecodeInfo_isRVC;
      r.entry.uops = in.io_enq_req_3_bits_numWB;
      r.rename.ldest = in.io_enq_req_3_bits_ldest;
      r.rename.pdest = in.io_enq_req_3_bits_pdest;
      r.rename.rfWen = in.io_enq_req_3_bits_rfWen;
      r.rename.fpWen = in.io_enq_req_3_bits_fpWen;
      r.rename.vecWen = in.io_enq_req_3_bits_vecWen;
      r.rename.v0Wen = in.io_enq_req_3_bits_v0Wen;
      r.rename.vlWen = in.io_enq_req_3_bits_vlWen;
      r.rename.isMove = in.io_enq_req_3_bits_isMove;
      r.first = in.io_enq_req_3_bits_firstUop;
      r.last = in.io_enq_req_3_bits_lastUop;
      r.snapshot = in.io_enq_req_3_bits_snapshot;
      r.block = in.io_enq_req_3_bits_blockBackward;
      r.wait = in.io_enq_req_3_bits_waitForward;
      r.exception.hasException = in.io_enq_req_3_bits_hasException;
      r.exception.flushPipe = in.io_enq_req_3_bits_flushPipe;
      r.exception.singleStep = in.io_enq_req_3_bits_singleStep;
      r.exception.crossPageIPFFix = in.io_enq_req_3_bits_crossPageIPFFix;
      r.exception.isFetchMalAddr = in.io_enq_req_3_bits_isFetchMalAddr;
      r.exception.satpFlushFirstFetchFault = in.io_enq_req_3_bits_satpFlushFirstFetchFault;
      r.exception.isVset = in.io_enq_req_3_bits_isVset;
      r.exception.trigger = in.io_enq_req_3_bits_trigger;
      r.exception.ftqOffset = in.io_enq_req_3_bits_ftqOffset;
      r.exception.ptr = in.io_enq_req_3_bits_robIdx_value + kRobSize * in.io_enq_req_3_bits_robIdx_flag;
      r.exception.ftq = in.io_enq_req_3_bits_ftqPtr_value | (in.io_enq_req_3_bits_ftqPtr_flag << 6);
      r.exception.vector = (in.io_enq_req_3_bits_exceptionVec_0 << 0) | (in.io_enq_req_3_bits_exceptionVec_1 << 1) | (in.io_enq_req_3_bits_exceptionVec_2 << 2) | (in.io_enq_req_3_bits_exceptionVec_3 << 3) | (in.io_enq_req_3_bits_exceptionVec_12 << 12) | (in.io_enq_req_3_bits_exceptionVec_20 << 20) | (in.io_enq_req_3_bits_exceptionVec_22 << 22);
      r.entry.ftq = r.exception.ftq;
      r.entry.needFlush = r.exception.hasException || r.exception.flushPipe;
      r.entry.isHls = (in.io_enq_req_3_bits_fuType == 0x8000 || in.io_enq_req_3_bits_fuType == 0x10000) &&
                      (in.io_enq_req_3_bits_fuOpType & 0x1b0) == 0x10;
      r.entry.interruptSafe = (r.entry.commitType & 6) != 2 && !r.entry.isVset && !(in.io_enq_req_3_bits_fuType & ((1u << 9) | (1u << 5) | (1u << 17)));
      r.store = (in.io_enq_req_3_bits_fuType >> 16) & 1;
      r.wfi = in.io_enq_req_3_bits_fuType == 32 && in.io_enq_req_3_bits_fuOpType == 32 && !r.exception.vector && r.exception.trigger != 1;
      r.vtype.illegal = in.io_enq_req_3_bits_vpu_vill;
      r.vtype.vlmul = in.io_enq_req_3_bits_vpu_vlmul;
      r.vtype.vma = in.io_enq_req_3_bits_vpu_vma;
      r.vtype.vsew = in.io_enq_req_3_bits_vpu_vsew;
      r.vtype.vta = in.io_enq_req_3_bits_vpu_vta;
      r.spec.illegal = in.io_enq_req_3_bits_vpu_specVill;
      r.spec.vlmul = in.io_enq_req_3_bits_vpu_specVlmul;
      r.spec.vma = in.io_enq_req_3_bits_vpu_specVma;
      r.spec.vsew = in.io_enq_req_3_bits_vpu_specVsew;
      r.spec.vta = in.io_enq_req_3_bits_vpu_specVta;
      r.vtype.isVsetvl = (in.io_enq_req_3_bits_fuOpType >> 6) & 1;
    }
    if (in.io_enq_req_4_valid) {
      auto& r = req[4];
      r.valid = true;
      r.entry.ftqOffset = in.io_enq_req_4_bits_ftqOffset;
      r.entry.commitType = in.io_enq_req_4_bits_commitType;
      r.entry.instrSize = in.io_enq_req_4_bits_instrSize;
      r.entry.isVset = in.io_enq_req_4_bits_isVset;
      r.entry.itype = in.io_enq_req_4_bits_traceBlockInPipe_itype;
      r.entry.iretire = in.io_enq_req_4_bits_traceBlockInPipe_iretire;
      r.entry.ilastsize = in.io_enq_req_4_bits_traceBlockInPipe_ilastsize;
      r.entry.dirtyFs = in.io_enq_req_4_bits_dirtyFs;
      r.entry.dirtyVs = in.io_enq_req_4_bits_dirtyVs;
      r.entry.wflags = in.io_enq_req_4_bits_wfflags;
      r.entry.vls = in.io_enq_req_4_bits_vlsInstr;
      r.entry.isRVC = in.io_enq_req_4_bits_preDecodeInfo_isRVC;
      r.entry.uops = in.io_enq_req_4_bits_numWB;
      r.rename.ldest = in.io_enq_req_4_bits_ldest;
      r.rename.pdest = in.io_enq_req_4_bits_pdest;
      r.rename.rfWen = in.io_enq_req_4_bits_rfWen;
      r.rename.fpWen = in.io_enq_req_4_bits_fpWen;
      r.rename.vecWen = in.io_enq_req_4_bits_vecWen;
      r.rename.v0Wen = in.io_enq_req_4_bits_v0Wen;
      r.rename.vlWen = in.io_enq_req_4_bits_vlWen;
      r.rename.isMove = in.io_enq_req_4_bits_isMove;
      r.first = in.io_enq_req_4_bits_firstUop;
      r.last = in.io_enq_req_4_bits_lastUop;
      r.snapshot = in.io_enq_req_4_bits_snapshot;
      r.block = in.io_enq_req_4_bits_blockBackward;
      r.wait = in.io_enq_req_4_bits_waitForward;
      r.exception.hasException = in.io_enq_req_4_bits_hasException;
      r.exception.flushPipe = in.io_enq_req_4_bits_flushPipe;
      r.exception.singleStep = in.io_enq_req_4_bits_singleStep;
      r.exception.crossPageIPFFix = in.io_enq_req_4_bits_crossPageIPFFix;
      r.exception.isFetchMalAddr = in.io_enq_req_4_bits_isFetchMalAddr;
      r.exception.satpFlushFirstFetchFault = in.io_enq_req_4_bits_satpFlushFirstFetchFault;
      r.exception.isVset = in.io_enq_req_4_bits_isVset;
      r.exception.trigger = in.io_enq_req_4_bits_trigger;
      r.exception.ftqOffset = in.io_enq_req_4_bits_ftqOffset;
      r.exception.ptr = in.io_enq_req_4_bits_robIdx_value + kRobSize * in.io_enq_req_4_bits_robIdx_flag;
      r.exception.ftq = in.io_enq_req_4_bits_ftqPtr_value | (in.io_enq_req_4_bits_ftqPtr_flag << 6);
      r.exception.vector = (in.io_enq_req_4_bits_exceptionVec_0 << 0) | (in.io_enq_req_4_bits_exceptionVec_1 << 1) | (in.io_enq_req_4_bits_exceptionVec_2 << 2) | (in.io_enq_req_4_bits_exceptionVec_3 << 3) | (in.io_enq_req_4_bits_exceptionVec_12 << 12) | (in.io_enq_req_4_bits_exceptionVec_20 << 20) | (in.io_enq_req_4_bits_exceptionVec_22 << 22);
      r.entry.ftq = r.exception.ftq;
      r.entry.needFlush = r.exception.hasException || r.exception.flushPipe;
      r.entry.isHls = (in.io_enq_req_4_bits_fuType == 0x8000 || in.io_enq_req_4_bits_fuType == 0x10000) &&
                      (in.io_enq_req_4_bits_fuOpType & 0x1b0) == 0x10;
      r.entry.interruptSafe = (r.entry.commitType & 6) != 2 && !r.entry.isVset && !(in.io_enq_req_4_bits_fuType & ((1u << 9) | (1u << 5) | (1u << 17)));
      r.store = (in.io_enq_req_4_bits_fuType >> 16) & 1;
      r.wfi = in.io_enq_req_4_bits_fuType == 32 && in.io_enq_req_4_bits_fuOpType == 32 && !r.exception.vector && r.exception.trigger != 1;
      r.vtype.illegal = in.io_enq_req_4_bits_vpu_vill;
      r.vtype.vlmul = in.io_enq_req_4_bits_vpu_vlmul;
      r.vtype.vma = in.io_enq_req_4_bits_vpu_vma;
      r.vtype.vsew = in.io_enq_req_4_bits_vpu_vsew;
      r.vtype.vta = in.io_enq_req_4_bits_vpu_vta;
      r.spec.illegal = in.io_enq_req_4_bits_vpu_specVill;
      r.spec.vlmul = in.io_enq_req_4_bits_vpu_specVlmul;
      r.spec.vma = in.io_enq_req_4_bits_vpu_specVma;
      r.spec.vsew = in.io_enq_req_4_bits_vpu_specVsew;
      r.spec.vta = in.io_enq_req_4_bits_vpu_specVta;
      r.vtype.isVsetvl = (in.io_enq_req_4_bits_fuOpType >> 6) & 1;
    }
    if (in.io_enq_req_5_valid) {
      auto& r = req[5];
      r.valid = true;
      r.entry.ftqOffset = in.io_enq_req_5_bits_ftqOffset;
      r.entry.commitType = in.io_enq_req_5_bits_commitType;
      r.entry.instrSize = in.io_enq_req_5_bits_instrSize;
      r.entry.isVset = in.io_enq_req_5_bits_isVset;
      r.entry.itype = in.io_enq_req_5_bits_traceBlockInPipe_itype;
      r.entry.iretire = in.io_enq_req_5_bits_traceBlockInPipe_iretire;
      r.entry.ilastsize = in.io_enq_req_5_bits_traceBlockInPipe_ilastsize;
      r.entry.dirtyFs = in.io_enq_req_5_bits_dirtyFs;
      r.entry.dirtyVs = in.io_enq_req_5_bits_dirtyVs;
      r.entry.wflags = in.io_enq_req_5_bits_wfflags;
      r.entry.vls = in.io_enq_req_5_bits_vlsInstr;
      r.entry.isRVC = in.io_enq_req_5_bits_preDecodeInfo_isRVC;
      r.entry.uops = in.io_enq_req_5_bits_numWB;
      r.rename.ldest = in.io_enq_req_5_bits_ldest;
      r.rename.pdest = in.io_enq_req_5_bits_pdest;
      r.rename.rfWen = in.io_enq_req_5_bits_rfWen;
      r.rename.fpWen = in.io_enq_req_5_bits_fpWen;
      r.rename.vecWen = in.io_enq_req_5_bits_vecWen;
      r.rename.v0Wen = in.io_enq_req_5_bits_v0Wen;
      r.rename.vlWen = in.io_enq_req_5_bits_vlWen;
      r.rename.isMove = in.io_enq_req_5_bits_isMove;
      r.first = in.io_enq_req_5_bits_firstUop;
      r.last = in.io_enq_req_5_bits_lastUop;
      r.snapshot = in.io_enq_req_5_bits_snapshot;
      r.block = in.io_enq_req_5_bits_blockBackward;
      r.wait = in.io_enq_req_5_bits_waitForward;
      r.exception.hasException = in.io_enq_req_5_bits_hasException;
      r.exception.flushPipe = in.io_enq_req_5_bits_flushPipe;
      r.exception.singleStep = in.io_enq_req_5_bits_singleStep;
      r.exception.crossPageIPFFix = in.io_enq_req_5_bits_crossPageIPFFix;
      r.exception.isFetchMalAddr = in.io_enq_req_5_bits_isFetchMalAddr;
      r.exception.satpFlushFirstFetchFault = in.io_enq_req_5_bits_satpFlushFirstFetchFault;
      r.exception.isVset = in.io_enq_req_5_bits_isVset;
      r.exception.trigger = in.io_enq_req_5_bits_trigger;
      r.exception.ftqOffset = in.io_enq_req_5_bits_ftqOffset;
      r.exception.ptr = in.io_enq_req_5_bits_robIdx_value + kRobSize * in.io_enq_req_5_bits_robIdx_flag;
      r.exception.ftq = in.io_enq_req_5_bits_ftqPtr_value | (in.io_enq_req_5_bits_ftqPtr_flag << 6);
      r.exception.vector = (in.io_enq_req_5_bits_exceptionVec_0 << 0) | (in.io_enq_req_5_bits_exceptionVec_1 << 1) | (in.io_enq_req_5_bits_exceptionVec_2 << 2) | (in.io_enq_req_5_bits_exceptionVec_3 << 3) | (in.io_enq_req_5_bits_exceptionVec_12 << 12) | (in.io_enq_req_5_bits_exceptionVec_20 << 20) | (in.io_enq_req_5_bits_exceptionVec_22 << 22);
      r.entry.ftq = r.exception.ftq;
      r.entry.needFlush = r.exception.hasException || r.exception.flushPipe;
      r.entry.isHls = (in.io_enq_req_5_bits_fuType == 0x8000 || in.io_enq_req_5_bits_fuType == 0x10000) &&
                      (in.io_enq_req_5_bits_fuOpType & 0x1b0) == 0x10;
      r.entry.interruptSafe = (r.entry.commitType & 6) != 2 && !r.entry.isVset && !(in.io_enq_req_5_bits_fuType & ((1u << 9) | (1u << 5) | (1u << 17)));
      r.store = (in.io_enq_req_5_bits_fuType >> 16) & 1;
      r.wfi = in.io_enq_req_5_bits_fuType == 32 && in.io_enq_req_5_bits_fuOpType == 32 && !r.exception.vector && r.exception.trigger != 1;
      r.vtype.illegal = in.io_enq_req_5_bits_vpu_vill;
      r.vtype.vlmul = in.io_enq_req_5_bits_vpu_vlmul;
      r.vtype.vma = in.io_enq_req_5_bits_vpu_vma;
      r.vtype.vsew = in.io_enq_req_5_bits_vpu_vsew;
      r.vtype.vta = in.io_enq_req_5_bits_vpu_vta;
      r.spec.illegal = in.io_enq_req_5_bits_vpu_specVill;
      r.spec.vlmul = in.io_enq_req_5_bits_vpu_specVlmul;
      r.spec.vma = in.io_enq_req_5_bits_vpu_specVma;
      r.spec.vsew = in.io_enq_req_5_bits_vpu_specVsew;
      r.spec.vta = in.io_enq_req_5_bits_vpu_specVta;
      r.vtype.isVsetvl = (in.io_enq_req_5_bits_fuOpType >> 6) & 1;
    }
  }
  static void readWritebacks(const In& in, Writeback (&wb)[27]) {
    wb[0] = {in.io_exuWriteback_0_bits_robIdx_value, in.io_writebackNums_0_bits, 0u, in.io_exuWriteback_0_valid != 0, false, false, false};
    wb[1] = {in.io_exuWriteback_1_bits_robIdx_value, in.io_writebackNums_1_bits, 0u, in.io_exuWriteback_1_valid != 0, in.io_exuWriteback_1_bits_redirect_bits_cfiUpdate_taken != 0, false, false};
    wb[2] = {in.io_exuWriteback_2_bits_robIdx_value, in.io_writebackNums_2_bits, 0u, in.io_exuWriteback_2_valid != 0, false, false, false};
    wb[3] = {in.io_exuWriteback_3_bits_robIdx_value, in.io_writebackNums_3_bits, 0u, in.io_exuWriteback_3_valid != 0, in.io_exuWriteback_3_bits_redirect_bits_cfiUpdate_taken != 0, false, false};
    wb[4] = {in.io_exuWriteback_4_bits_robIdx_value, in.io_writebackNums_4_bits, 0u, in.io_exuWriteback_4_valid != 0, false, false, false};
    wb[5] = {in.io_exuWriteback_5_bits_robIdx_value, in.io_writebackNums_5_bits, (in.io_exuWriteback_5_bits_wflags ? in.io_exuWriteback_5_bits_fflags : 0u), in.io_exuWriteback_5_valid != 0, in.io_exuWriteback_5_bits_redirect_bits_cfiUpdate_taken != 0, false, false};
    wb[6] = {in.io_exuWriteback_6_bits_robIdx_value, in.io_writebackNums_6_bits, 0u, in.io_exuWriteback_6_valid != 0, false, false, false};
    wb[7] = {in.io_exuWriteback_7_bits_robIdx_value, in.io_writebackNums_7_bits, 0u, in.io_exuWriteback_7_valid != 0, false, false, false};
    wb[8] = {in.io_exuWriteback_8_bits_robIdx_value, in.io_writebackNums_8_bits, (in.io_exuWriteback_8_bits_wflags ? in.io_exuWriteback_8_bits_fflags : 0u), in.io_exuWriteback_8_valid != 0, false, false, false};
    wb[9] = {in.io_exuWriteback_9_bits_robIdx_value, in.io_writebackNums_9_bits, (in.io_exuWriteback_9_bits_wflags ? in.io_exuWriteback_9_bits_fflags : 0u), in.io_exuWriteback_9_valid != 0, false, false, false};
    wb[10] = {in.io_exuWriteback_10_bits_robIdx_value, in.io_writebackNums_10_bits, (in.io_exuWriteback_10_bits_wflags ? in.io_exuWriteback_10_bits_fflags : 0u), in.io_exuWriteback_10_valid != 0, false, false, false};
    wb[11] = {in.io_exuWriteback_11_bits_robIdx_value, in.io_writebackNums_11_bits, (in.io_exuWriteback_11_bits_wflags ? in.io_exuWriteback_11_bits_fflags : 0u), in.io_exuWriteback_11_valid != 0, false, false, false};
    wb[12] = {in.io_exuWriteback_12_bits_robIdx_value, in.io_writebackNums_12_bits, (in.io_exuWriteback_12_bits_wflags ? in.io_exuWriteback_12_bits_fflags : 0u), in.io_exuWriteback_12_valid != 0, false, false, false};
    wb[13] = {in.io_exuWriteback_13_bits_robIdx_value, in.io_writebackNums_13_bits, (in.io_exuWriteback_13_bits_wflags ? in.io_exuWriteback_13_bits_fflags : 0u), in.io_exuWriteback_13_valid != 0, false, in.io_exuWriteback_13_bits_vxsat != 0, false};
    wb[14] = {in.io_exuWriteback_14_bits_robIdx_value, in.io_writebackNums_14_bits, (in.io_exuWriteback_14_bits_wflags ? in.io_exuWriteback_14_bits_fflags : 0u), in.io_exuWriteback_14_valid != 0, false, false, false};
    wb[15] = {in.io_exuWriteback_15_bits_robIdx_value, in.io_writebackNums_15_bits, (in.io_exuWriteback_15_bits_wflags ? in.io_exuWriteback_15_bits_fflags : 0u), in.io_exuWriteback_15_valid != 0, false, in.io_exuWriteback_15_bits_vxsat != 0, false};
    wb[16] = {in.io_exuWriteback_16_bits_robIdx_value, in.io_writebackNums_16_bits, (in.io_exuWriteback_16_bits_wflags ? in.io_exuWriteback_16_bits_fflags : 0u), in.io_exuWriteback_16_valid != 0, false, false, false};
    wb[17] = {in.io_exuWriteback_17_bits_robIdx_value, in.io_writebackNums_17_bits, (in.io_exuWriteback_17_bits_wflags ? in.io_exuWriteback_17_bits_fflags : 0u), in.io_exuWriteback_17_valid != 0, false, false, false};
    wb[18] = {in.io_exuWriteback_18_bits_robIdx_value, in.io_writebackNums_18_bits, 0u, in.io_exuWriteback_18_valid != 0, false, false, false};
    wb[19] = {in.io_exuWriteback_19_bits_robIdx_value, in.io_writebackNums_19_bits, 0u, in.io_exuWriteback_19_valid != 0, false, false, false};
    wb[20] = {in.io_exuWriteback_20_bits_robIdx_value, in.io_writebackNums_20_bits, 0u, in.io_exuWriteback_20_valid != 0, false, false, false};
    wb[21] = {in.io_exuWriteback_21_bits_robIdx_value, in.io_writebackNums_21_bits, 0u, in.io_exuWriteback_21_valid != 0, false, false, false};
    wb[22] = {in.io_exuWriteback_22_bits_robIdx_value, in.io_writebackNums_22_bits, 0u, in.io_exuWriteback_22_valid != 0, false, false, false};
    wb[23] = {in.io_exuWriteback_23_bits_robIdx_value, in.io_writebackNums_23_bits, 0u, in.io_exuWriteback_23_valid != 0, false, false, false};
    wb[24] = {in.io_exuWriteback_24_bits_robIdx_value, in.io_writebackNums_24_bits, 0u, in.io_exuWriteback_24_valid != 0, false, false, false};
    wb[25] = {in.io_exuWriteback_25_bits_robIdx_value, 0, 0u, in.io_exuWriteback_25_valid != 0, false, false, true};
    wb[26] = {in.io_exuWriteback_26_bits_robIdx_value, 0, 0u, in.io_exuWriteback_26_valid != 0, false, false, true};
  }
  static void readExceptionWritebacks(const In& in, ExceptionWriteback (&wb)[10]) {
    wb[0].group = 0;
    if (in.io_writeback_7_valid) {
      auto& e = wb[0].event;
      e.valid = true;
      e.flushPipe = in.io_writeback_7_bits_flushPipe;
      e.satp = in.io_writeback_7_bits_satpFlushPipe;
      e.trigger = 15;
      e.ptr = in.io_writeback_7_bits_robIdx_value + kRobSize * in.io_writeback_7_bits_robIdx_flag;
      e.vector = (in.io_writeback_7_bits_exceptionVec_2 << 2) | (in.io_writeback_7_bits_exceptionVec_3 << 3) | (in.io_writeback_7_bits_exceptionVec_8 << 8) | (in.io_writeback_7_bits_exceptionVec_9 << 9) | (in.io_writeback_7_bits_exceptionVec_10 << 10) | (in.io_writeback_7_bits_exceptionVec_11 << 11) | (in.io_writeback_7_bits_exceptionVec_22 << 22);
      e.hasException = e.vector != 0;
      wb[0].needFlush = in.io_writebackNeedFlush_0;
    }
    wb[1].group = 3;
    if (in.io_writeback_13_valid) {
      auto& e = wb[1].event;
      e.valid = true;
      e.trigger = 15;
      e.ptr = in.io_writeback_13_bits_robIdx_value + kRobSize * in.io_writeback_13_bits_robIdx_flag;
      e.vector = (in.io_writeback_13_bits_exceptionVec_2 << 2);
      e.hasException = e.vector != 0;
      wb[1].needFlush = in.io_writebackNeedFlush_1;
    }
    wb[2].group = 3;
    if (in.io_writeback_14_valid) {
      auto& e = wb[2].event;
      e.valid = true;
      e.trigger = 15;
      e.ptr = in.io_writeback_14_bits_robIdx_value + kRobSize * in.io_writeback_14_bits_robIdx_flag;
      e.vector = (in.io_writeback_14_bits_exceptionVec_2 << 2);
      e.hasException = e.vector != 0;
      wb[2].needFlush = in.io_writebackNeedFlush_2;
    }
    wb[3].group = 2;
    if (in.io_writeback_18_valid) {
      auto& e = wb[3].event;
      e.valid = true;
      e.flushPipe = in.io_writeback_18_bits_flushPipe;
      e.trigger = in.io_writeback_18_bits_trigger;
      e.ptr = in.io_writeback_18_bits_robIdx_value + kRobSize * in.io_writeback_18_bits_robIdx_flag;
      e.vector = (in.io_writeback_18_bits_exceptionVec_0 << 0) | (in.io_writeback_18_bits_exceptionVec_1 << 1) | (in.io_writeback_18_bits_exceptionVec_2 << 2) | (in.io_writeback_18_bits_exceptionVec_3 << 3) | (in.io_writeback_18_bits_exceptionVec_4 << 4) | (in.io_writeback_18_bits_exceptionVec_5 << 5) | (in.io_writeback_18_bits_exceptionVec_6 << 6) | (in.io_writeback_18_bits_exceptionVec_7 << 7) | (in.io_writeback_18_bits_exceptionVec_8 << 8) | (in.io_writeback_18_bits_exceptionVec_9 << 9) | (in.io_writeback_18_bits_exceptionVec_10 << 10) | (in.io_writeback_18_bits_exceptionVec_11 << 11) | (in.io_writeback_18_bits_exceptionVec_12 << 12) | (in.io_writeback_18_bits_exceptionVec_13 << 13) | (in.io_writeback_18_bits_exceptionVec_14 << 14) | (in.io_writeback_18_bits_exceptionVec_15 << 15) | (in.io_writeback_18_bits_exceptionVec_16 << 16) | (in.io_writeback_18_bits_exceptionVec_17 << 17) | (in.io_writeback_18_bits_exceptionVec_18 << 18) | (in.io_writeback_18_bits_exceptionVec_19 << 19) | (in.io_writeback_18_bits_exceptionVec_20 << 20) | (in.io_writeback_18_bits_exceptionVec_21 << 21) | (in.io_writeback_18_bits_exceptionVec_22 << 22) | (in.io_writeback_18_bits_exceptionVec_23 << 23);
      e.hasException = e.vector != 0;
      wb[3].needFlush = in.io_writebackNeedFlush_6;
    }
    wb[4].group = 2;
    if (in.io_writeback_19_valid) {
      auto& e = wb[4].event;
      e.valid = true;
      e.trigger = in.io_writeback_19_bits_trigger;
      e.ptr = in.io_writeback_19_bits_robIdx_value + kRobSize * in.io_writeback_19_bits_robIdx_flag;
      e.vector = (in.io_writeback_19_bits_exceptionVec_3 << 3) | (in.io_writeback_19_bits_exceptionVec_6 << 6) | (in.io_writeback_19_bits_exceptionVec_7 << 7) | (in.io_writeback_19_bits_exceptionVec_15 << 15) | (in.io_writeback_19_bits_exceptionVec_19 << 19) | (in.io_writeback_19_bits_exceptionVec_23 << 23);
      e.hasException = e.vector != 0;
      wb[4].needFlush = in.io_writebackNeedFlush_7;
    }
    wb[5].group = 1;
    if (in.io_writeback_20_valid) {
      auto& e = wb[5].event;
      e.valid = true;
      e.flushPipe = in.io_writeback_20_bits_flushPipe;
      e.trigger = in.io_writeback_20_bits_trigger;
      e.replay = in.io_writeback_20_bits_replay;
      e.ptr = in.io_writeback_20_bits_robIdx_value + kRobSize * in.io_writeback_20_bits_robIdx_flag;
      e.vector = (in.io_writeback_20_bits_exceptionVec_0 << 0) | (in.io_writeback_20_bits_exceptionVec_1 << 1) | (in.io_writeback_20_bits_exceptionVec_2 << 2) | (in.io_writeback_20_bits_exceptionVec_3 << 3) | (in.io_writeback_20_bits_exceptionVec_4 << 4) | (in.io_writeback_20_bits_exceptionVec_5 << 5) | (in.io_writeback_20_bits_exceptionVec_6 << 6) | (in.io_writeback_20_bits_exceptionVec_7 << 7) | (in.io_writeback_20_bits_exceptionVec_8 << 8) | (in.io_writeback_20_bits_exceptionVec_9 << 9) | (in.io_writeback_20_bits_exceptionVec_10 << 10) | (in.io_writeback_20_bits_exceptionVec_11 << 11) | (in.io_writeback_20_bits_exceptionVec_12 << 12) | (in.io_writeback_20_bits_exceptionVec_13 << 13) | (in.io_writeback_20_bits_exceptionVec_14 << 14) | (in.io_writeback_20_bits_exceptionVec_15 << 15) | (in.io_writeback_20_bits_exceptionVec_16 << 16) | (in.io_writeback_20_bits_exceptionVec_17 << 17) | (in.io_writeback_20_bits_exceptionVec_18 << 18) | (in.io_writeback_20_bits_exceptionVec_19 << 19) | (in.io_writeback_20_bits_exceptionVec_20 << 20) | (in.io_writeback_20_bits_exceptionVec_21 << 21) | (in.io_writeback_20_bits_exceptionVec_22 << 22) | (in.io_writeback_20_bits_exceptionVec_23 << 23);
      e.hasException = e.vector != 0;
      wb[5].needFlush = in.io_writebackNeedFlush_8;
    }
    wb[6].group = 1;
    if (in.io_writeback_21_valid) {
      auto& e = wb[6].event;
      e.valid = true;
      e.flushPipe = in.io_writeback_21_bits_flushPipe;
      e.trigger = in.io_writeback_21_bits_trigger;
      e.replay = in.io_writeback_21_bits_replay;
      e.ptr = in.io_writeback_21_bits_robIdx_value + kRobSize * in.io_writeback_21_bits_robIdx_flag;
      e.vector = (in.io_writeback_21_bits_exceptionVec_3 << 3) | (in.io_writeback_21_bits_exceptionVec_4 << 4) | (in.io_writeback_21_bits_exceptionVec_5 << 5) | (in.io_writeback_21_bits_exceptionVec_13 << 13) | (in.io_writeback_21_bits_exceptionVec_19 << 19) | (in.io_writeback_21_bits_exceptionVec_21 << 21);
      e.hasException = e.vector != 0;
      wb[6].needFlush = in.io_writebackNeedFlush_9;
    }
    wb[7].group = 1;
    if (in.io_writeback_22_valid) {
      auto& e = wb[7].event;
      e.valid = true;
      e.flushPipe = in.io_writeback_22_bits_flushPipe;
      e.trigger = in.io_writeback_22_bits_trigger;
      e.replay = in.io_writeback_22_bits_replay;
      e.ptr = in.io_writeback_22_bits_robIdx_value + kRobSize * in.io_writeback_22_bits_robIdx_flag;
      e.vector = (in.io_writeback_22_bits_exceptionVec_3 << 3) | (in.io_writeback_22_bits_exceptionVec_4 << 4) | (in.io_writeback_22_bits_exceptionVec_5 << 5) | (in.io_writeback_22_bits_exceptionVec_13 << 13) | (in.io_writeback_22_bits_exceptionVec_19 << 19) | (in.io_writeback_22_bits_exceptionVec_21 << 21);
      e.hasException = e.vector != 0;
      wb[7].needFlush = in.io_writebackNeedFlush_10;
    }
    wb[8].group = 4;
    if (in.io_writeback_23_valid) {
      auto& e = wb[8].event;
      e.valid = true;
      e.flushPipe = in.io_writeback_23_bits_flushPipe;
      e.trigger = in.io_writeback_23_bits_trigger;
      e.replay = in.io_writeback_23_bits_replay;
      e.vstart = in.io_writeback_23_bits_vls_vpu_vstart;
      e.vuop = in.io_writeback_23_bits_vls_vpu_vuopIdx;
      e.nf = in.io_writeback_23_bits_vls_vpu_nf;
      e.vsew = in.io_writeback_23_bits_vls_vpu_vsew;
      e.veew = in.io_writeback_23_bits_vls_vpu_veew;
      e.vlmul = in.io_writeback_23_bits_vls_vpu_vlmul;
      e.isVecLoad = in.io_writeback_23_bits_vls_isVecLoad;
      e.isVlm = in.io_writeback_23_bits_vls_isVlm;
      e.isStride = in.io_writeback_23_bits_vls_isStrided;
      e.isIndexed = in.io_writeback_23_bits_vls_isIndexed;
      e.isWhole = in.io_writeback_23_bits_vls_isWhole;
      e.ptr = in.io_writeback_23_bits_robIdx_value + kRobSize * in.io_writeback_23_bits_robIdx_flag;
      e.vector = (in.io_writeback_23_bits_exceptionVec_0 << 0) | (in.io_writeback_23_bits_exceptionVec_1 << 1) | (in.io_writeback_23_bits_exceptionVec_2 << 2) | (in.io_writeback_23_bits_exceptionVec_3 << 3) | (in.io_writeback_23_bits_exceptionVec_4 << 4) | (in.io_writeback_23_bits_exceptionVec_5 << 5) | (in.io_writeback_23_bits_exceptionVec_6 << 6) | (in.io_writeback_23_bits_exceptionVec_7 << 7) | (in.io_writeback_23_bits_exceptionVec_8 << 8) | (in.io_writeback_23_bits_exceptionVec_9 << 9) | (in.io_writeback_23_bits_exceptionVec_10 << 10) | (in.io_writeback_23_bits_exceptionVec_11 << 11) | (in.io_writeback_23_bits_exceptionVec_12 << 12) | (in.io_writeback_23_bits_exceptionVec_13 << 13) | (in.io_writeback_23_bits_exceptionVec_14 << 14) | (in.io_writeback_23_bits_exceptionVec_15 << 15) | (in.io_writeback_23_bits_exceptionVec_16 << 16) | (in.io_writeback_23_bits_exceptionVec_17 << 17) | (in.io_writeback_23_bits_exceptionVec_18 << 18) | (in.io_writeback_23_bits_exceptionVec_19 << 19) | (in.io_writeback_23_bits_exceptionVec_20 << 20) | (in.io_writeback_23_bits_exceptionVec_21 << 21) | (in.io_writeback_23_bits_exceptionVec_22 << 22) | (in.io_writeback_23_bits_exceptionVec_23 << 23);
      e.hasException = e.vector != 0;
      e.vstartEn = e.hasException || e.trigger == 1;
      wb[8].needFlush = in.io_writebackNeedFlush_11;
    }
    wb[9].group = 4;
    if (in.io_writeback_24_valid) {
      auto& e = wb[9].event;
      e.valid = true;
      e.flushPipe = in.io_writeback_24_bits_flushPipe;
      e.trigger = in.io_writeback_24_bits_trigger;
      e.replay = in.io_writeback_24_bits_replay;
      e.vstart = in.io_writeback_24_bits_vls_vpu_vstart;
      e.vuop = in.io_writeback_24_bits_vls_vpu_vuopIdx;
      e.nf = in.io_writeback_24_bits_vls_vpu_nf;
      e.vsew = in.io_writeback_24_bits_vls_vpu_vsew;
      e.veew = in.io_writeback_24_bits_vls_vpu_veew;
      e.vlmul = in.io_writeback_24_bits_vls_vpu_vlmul;
      e.isVecLoad = in.io_writeback_24_bits_vls_isVecLoad;
      e.isVlm = in.io_writeback_24_bits_vls_isVlm;
      e.isStride = in.io_writeback_24_bits_vls_isStrided;
      e.isIndexed = in.io_writeback_24_bits_vls_isIndexed;
      e.isWhole = in.io_writeback_24_bits_vls_isWhole;
      e.ptr = in.io_writeback_24_bits_robIdx_value + kRobSize * in.io_writeback_24_bits_robIdx_flag;
      e.vector = (in.io_writeback_24_bits_exceptionVec_3 << 3) | (in.io_writeback_24_bits_exceptionVec_4 << 4) | (in.io_writeback_24_bits_exceptionVec_5 << 5) | (in.io_writeback_24_bits_exceptionVec_6 << 6) | (in.io_writeback_24_bits_exceptionVec_7 << 7) | (in.io_writeback_24_bits_exceptionVec_13 << 13) | (in.io_writeback_24_bits_exceptionVec_15 << 15) | (in.io_writeback_24_bits_exceptionVec_19 << 19) | (in.io_writeback_24_bits_exceptionVec_21 << 21) | (in.io_writeback_24_bits_exceptionVec_23 << 23);
      e.hasException = e.vector != 0;
      e.vstartEn = e.hasException || e.trigger == 1;
      wb[9].needFlush = in.io_writebackNeedFlush_12;
    }
  }

  // Pure read-only pre-computation shared across all disjoint next_* submodule helpers
  struct PreNext {
    bool reset, redirect, self, useSnap, allCommitted, walkFinished, robWalkEnd;
    bool anyReq, snapshotEnqueue, rabEnd, vtEnd;
    bool blockBackwardNext, waitForwardNext, wfiNextPre;
    unsigned redirectPtr, headIndex, commitMask, nextDeq, used, walkMask;
    unsigned allFirst, dispatched, renameAllocations, typeAllocations;
    unsigned commitDestinations, walkDestinations, commitTypes, walkTypes;
    unsigned rabCommit, rabSpecial, rabWalk, rabCommitSize;
    unsigned bankRow, bypassBank, bypassRow;
    Q::Snapshot snapshot;
    VType specType;
    Queue rabNext, vtNext;
    int8_t dispReq[8], renReq[8];
    uint8_t dispRow[8], renRow[8];
    uint8_t reqActiveMask, nextVtWMask;
  };

  static inline PreNext computePre(const In& in, const Q& q, const Tmp& t, const Request (&req)[6]) {
    PreNext p{};
    p.reset = in.reset;
    p.redirect = in.io_redirect_valid;
    p.self = in.io_redirect_bits_level;
    p.redirectPtr = in.io_redirect_bits_robIdx_value + kRobSize * in.io_redirect_bits_robIdx_flag;
    p.useSnap = in.io_snpt_useSnpt;
    p.snapshot = q.snapshots[in.io_snpt_snptSelect];
    p.headIndex = index(q.deq);
    p.commitMask = t.commit ? t.commitMask : 0;
    p.allCommitted = t.commit && bit(t.lineMask, 7);
    p.walkFinished = after(q.walkTrue, q.lastWalk);
    p.robWalkEnd = q.walkingState && p.walkFinished;

    bool single = q.intr;
    unsigned eligible = q.committed;
    for (unsigned i = 0; i < 8; ++i) {
      const auto& e = q.group[i];
      single |= e.valid && e.needFlush;
      if (e.valid && ready(e)) eligible |= 1u << i;
    }
    p.nextDeq = q.deq;
    if (t.commit && t.deqEnable) {
      const unsigned pos = p.headIndex & 7;
      if (single) {
        if (bit(eligible, pos)) p.nextDeq = advance(q.deq, 1);
      } else {
        const unsigned stop = chisel::lowest_set((~eligible & 255u) | 256u);
        p.nextDeq = advance(q.deq - pos, stop);
      }
    }

    p.blockBackwardNext = q.enq != q.deq && q.blockBackward;
    p.waitForwardNext = false;
    p.wfiNextPre = q.wfi && !(q.wfiEventDelayed || t.flush || q.wfiCycles == 0xfffff);
    for (unsigned b = 0; b < 8; ++b) { p.dispReq[b] = -1; p.renReq[b] = -1; }

    bool hasSpec = false;
    for (unsigned i = 0; i < 6; ++i) {
      const auto& r = req[i];
      if (!r.valid) continue;
      p.anyReq = true;
      p.allFirst += r.first;
      if (!t.accept) continue;
      p.reqActiveMask |= (uint8_t)(1u << i);
      if (!hasSpec) { p.specType = r.spec; hasSpec = true; }
      p.snapshotEnqueue |= r.snapshot;
      p.blockBackwardNext |= r.block;
      if (r.first) {
        const unsigned slot = index(advance(q.enq, p.dispatched));
        const unsigned sb = slot & 7u;
        p.dispReq[sb] = (int8_t)i;
        p.dispRow[sb] = (uint8_t)(slot >> 3);
        ++p.dispatched;
        p.waitForwardNext |= r.wait;
        p.wfiNextPre |= r.wfi;
      }
      if (writes(r.rename)) {
        const unsigned ridx = (q.rab.enq + p.renameAllocations) & 255u;
        const unsigned rb = ridx & 7u;
        p.renReq[rb] = (int8_t)i;
        p.renRow[rb] = (uint8_t)(ridx >> 3);
        ++p.renameAllocations;
      }
      if (r.entry.isVset && r.last) {
        p.nextVtWMask |= (uint8_t)(1u << i);
        ++p.typeAllocations;
      }
    }
    const unsigned ev = index(q.enq), dv = index(q.deq);
    p.used = (flag(q.enq) == flag(q.deq)) ? ((ev - dv) & 255u) : ((ev + kRobSize - dv) & 255u);

    const unsigned bank = wrapRob(q.bank + (p.allCommitted ? 8u : 0u));
    p.bankRow = bank >> 3;
    p.bypassBank = wrapRob((p.headIndex & ~7u) + (p.allCommitted ? 8u : 0u));
    p.bypassRow = p.bypassBank >> 3;

    for (unsigned i = 0; i < 8; ++i) {
      const auto& commit = q.group[(p.headIndex + i) & 7];
      const auto& walk = q.group[(index(q.walk) + i) & 7];
      if (bit(p.commitMask, i)) p.commitTypes += commit.isVset;
      if (!p.redirect && !q.redirectDelayed && q.walkingState &&
          !after(advance(q.walking, i), q.lastWalk) && !bit(q.skipWalk, i)) {
        p.walkMask |= 1u << i;
        p.walkTypes += walk.isVset;
      }
    }
    // Exact Rob.sv prefix-sum priority mux for RAB commitSize & walkSize
    {
      unsigned csum = 0, wsum = 0;
      for (unsigned i = 0; i < 8; ++i) {
        if (!bit(q.committed, i)) csum = (csum + q.group[i].realDestSize) & 255u;
        if (t.commit && (bit(t.lineMask, i) || bit(q.committed, i))) p.commitDestinations = csum;
        if (!bit(q.skipWalk, i)) wsum = (wsum + q.group[i].realDestSize) & 255u;
        if (q.walkingState && (bit(p.walkMask, i) || bit(q.skipWalk, i))) p.walkDestinations = wsum;
      }
    }
    p.waitForwardNext = (q.waitForward && !p.commitMask && !(q.walkingState && p.walkMask != 0)) || p.waitForwardNext;
    p.rabCommit = queueCount(q.rab, 0, 6);
    p.rabSpecial = queueCount(q.rab, 1, 6);
    p.rabWalk = queueCount(q.rab, 2, 6);
    p.rabCommitSize = q.vectorCommit ? q.vectorCommitSize : p.commitDestinations;
    p.rabEnd = stepQueue(q.rab, p.rabNext, kRenameSize, 6, p.renameAllocations,
                         p.rabCommitSize, p.walkDestinations, p.robWalkEnd,
                         p.redirect, p.useSnap, p.snapshot.rab);
    p.vtEnd = stepQueue(q.vt, p.vtNext, kVTypeSize, 8, p.typeAllocations,
                        p.commitTypes, p.walkTypes, p.robWalkEnd,
                        p.redirect, p.useSnap, p.snapshot.vtype);
    return p;
  }

  // --- Disjoint Submodule Next-State Helpers (each writes ONLY its own disjoint fields of d) ---

  static inline void nextPtrsCtrl(const In& in, const Q& q, const Tmp& t, const PreNext& p, D& d) {
    d.initialized = true;
    d.walkingInit = q.walkInit;
    d.walkInit = q.walkInit || p.redirect || (q.walkingState && !p.walkFinished);
    d.deq = p.reset ? 0 : p.nextDeq;
    d.committed = p.reset || p.allCommitted ? 0 : q.committed | (t.commit ? t.lineMask : 0);
    d.walking = q.walk;
    d.redirectDelayed = p.redirect;
    if (p.redirect) {
      d.redirectBegin = (index(p.redirectPtr) - p.self) & 255;
      d.redirectEnd = index(q.enq);
      d.redirectAll = p.self && index(p.redirectPtr) == index(q.enq) && flag(p.redirectPtr) != flag(q.enq);
      d.lastWalk = advance(p.redirectPtr, p.self ? 319 : 0);
      d.walkTrue = p.useSnap ? p.snapshot.rob : p.nextDeq;
      d.walkLow = index(d.walkTrue) & 7;
      d.walk = d.walkTrue - d.walkLow;
    } else if (q.walkingState && !p.walkFinished) {
      d.walk = advance(q.walk, 8);
      d.walkTrue = d.walk;
    }
    d.skipWalk = p.reset ? 0 : p.redirect ? 255 : q.redirectDelayed ? (1u << q.walkLow) - 1 : 0;
    d.bank = q.bank;
    if (p.reset) d.bank = 0;
    else if (p.redirect) d.bank = index(d.walk) & ~7u;
    else if (p.allCommitted || (q.walkingState && !after(advance(q.walk, 8), q.lastWalk)))
      d.bank = wrapRob(q.bank + 8u);
    else if (q.walkingState) d.bank = p.headIndex & ~7u;

    d.empty = q.enq == q.deq && !p.anyReq;
    const unsigned enqStep = !q.enqFull && !q.blockBackward && capacity(q.rab) &&
                             !in.io_fromVecExcpMod_busy ? p.allFirst : 0;
    d.enq = p.reset ? 0 : p.redirect ? advance(p.redirectPtr, !p.self) : advance(q.enq, enqStep);
    d.enqFull = !p.reset && ((p.used + p.dispatched) & 255u) > 154;
    d.dispatchFull = !p.reset && ((p.used + p.dispatched) & 255u) > 148;
    d.blockBackward = !p.reset && p.blockBackwardNext;
    d.waitForward = !p.reset && p.waitForwardNext;
    d.walkingState = !p.reset && (p.redirect || q.redirectDelayed ||
                                  (q.walkingState && !(p.walkFinished && p.rabEnd && p.vtEnd)));
    if (p.reset) d.redirectAll = false;
  }

  static inline void nextWfiStuckBlock(const In& in, const Q& q, const Tmp& t, const PreNext& p, D& d) {
    const auto& head = q.group[p.headIndex & 7];
    d.wfi = !p.reset && in.io_wfi_enable && p.wfiNextPre;
    d.wfiEvent = in.io_csr_wfiEvent;
    d.wfiEventDelayed = q.wfiEvent;
    d.wfiPrevious = q.wfi;
    d.wfiCycles = p.reset ? 0 : q.wfi ? (q.wfiCycles + 1) & 0xfffff : q.wfiPrevious ? 0 : q.wfiCycles;
    d.intr = in.io_csr_intrBitSet;
    d.lastFlush = t.flush;
    d.readyDelay = ready(head);
    d.redirectHit = ((q.redirectHit << 1) | (p.redirect && p.redirectPtr == q.deq)) & 3;
    d.flushBlock = t.needFlush && q.redirectHit ? 7 : q.flushBlock >> 1;
    const bool mispred =
      (in.io_writeback_1_valid && in.io_writeback_1_bits_redirect_valid && in.io_writeback_1_bits_redirect_bits_cfiUpdate_isMisPred) ||
      (in.io_writeback_3_valid && in.io_writeback_3_bits_redirect_valid && in.io_writeback_3_bits_redirect_bits_cfiUpdate_isMisPred) ||
      (in.io_writeback_5_valid && in.io_writeback_5_bits_redirect_valid && in.io_writeback_5_bits_redirect_bits_cfiUpdate_isMisPred) ||
      (in.io_writeback_7_valid && in.io_writeback_7_bits_redirect_valid && in.io_writeback_7_bits_redirect_bits_cfiUpdate_isMisPred);
    d.mispredBlock = mispred ? 7 : q.mispredBlock >> 1;
    d.flushed = !p.reset && !p.commitMask && (q.flushed || (t.needFlush && t.flush && !t.flushLevel));
    d.vsetDelay = ready(head) && q.flushed && q.exception.isVset;
    d.vsetDelay2 = q.vsetDelay;
    d.vectorReadyPipe = ((q.vectorReadyPipe << 1) | ((t.vlsException || t.vlsFlush) && ready(head))) & 3;
    d.vectorReady = !p.reset && bit(q.vectorReadyPipe, 1) && ((q.rab.commitSize + p.rabCommitSize - p.rabCommit) & 255) == 0;
    const bool handleVector = t.vlsException && q.vectorReady && !q.vectorLock && !q.walkingState;
    d.vectorLock = !p.reset && (handleVector || (q.vectorLock && p.nextDeq == q.deq));
    d.vectorCommit = !p.reset && !q.vectorCommit && handleVector;
    if (d.vectorCommit) d.vectorCommitSize = head.realDestSize;
    if (p.reset) d.vectorCommitSize = 0;
    const bool headRawValid = entryValid(q, p.headIndex & 7u, p.headIndex >> 3);
    const bool headRawMmio = entryMmio(q, p.headIndex & 7u, p.headIndex >> 3);
    d.stuck = !p.reset && in.io_commit_stuck_check_enable && !p.commitMask &&
              !(headRawValid && headRawMmio) ? (q.stuck + 1) & 0x1fffff : 0;
    d.errorStage = q.stuck == 0x1fffff;
    d.errorOut = q.errorStage;
  }

  static inline void nextSnapshots(const In& in, const Q& q, const Request (&req)[6], const PreNext& p, D& d) {
    const unsigned snapFlush = in.io_snpt_flushVec_0 | (in.io_snpt_flushVec_1 << 1) |
                               (in.io_snpt_flushVec_2 << 2) | (in.io_snpt_flushVec_3 << 3);
    const bool doEnq = !p.redirect && p.snapshotEnqueue && (q.snapEnq ^ q.snapDeq) != 4;
    const bool doDeq = !p.redirect && in.io_snpt_snptDeq;
    if (doEnq) {
      const unsigned snapRob = in.io_enq_req_0_bits_robIdx_value + kRobSize * in.io_enq_req_0_bits_robIdx_flag;
      d.snapshots.set(q.snapEnq & 3, Q::Snapshot{snapRob, q.rab.enq, q.vt.enq, p.specType});
    }
    if (snapFlush & q.snapValid) {
      const unsigned d0 = q.snapDeq & 3u;
      const unsigned d1 = (q.snapDeq + 1u) & 3u;
      const unsigned d2 = (q.snapDeq + 2u) & 3u;
      if (!bit(q.snapValid, d0) || bit(snapFlush, d0)) d.snapEnq = q.snapDeq;
      else if (bit(q.snapValid, d1) && bit(snapFlush, d1)) d.snapEnq = (q.snapDeq + 1u) & 7u;
      else if (bit(q.snapValid, d2) && bit(snapFlush, d2)) d.snapEnq = (q.snapDeq + 2u) & 7u;
      else d.snapEnq = (q.snapDeq + 3u) & 7u;
    } else if (doEnq) {
      d.snapEnq = (q.snapEnq + 1u) & 7u;
    }
    if (doDeq) d.snapDeq = (q.snapDeq + 1u) & 7u;
    unsigned v = q.snapValid;
    if (doEnq) v |= (1u << (q.snapEnq & 3u));
    if (doDeq) v &= ~(1u << (q.snapDeq & 3u));
    v &= ~snapFlush;
    d.snapValid = v;
    if (p.reset) d.snapEnq = d.snapDeq = d.snapValid = 0;
  }

  static inline void nextCsrLsqMmio(const In& in, const Q& q, const Tmp& t, const PreNext& p, D& d) {
    const auto& head = q.group[p.headIndex & 7];
    if (in.io_lsq_loadMmio_0) d.mmio0 = in.io_lsq_loadMmioUop_0_robIdx_value;
    if (in.io_lsq_loadMmio_1) d.mmio1 = in.io_lsq_loadMmioUop_1_robIdx_value;
    if (in.io_lsq_loadMmio_2) d.mmio2 = in.io_lsq_loadMmioUop_2_robIdx_value;
    if (in.io_lsq_storeMmio)  d.mmio3 = in.io_lsq_storeMmioUop_robIdx_value;
    d.mmioMask = in.io_lsq_loadMmio_0 | (in.io_lsq_loadMmio_1 << 1) |
                 (in.io_lsq_loadMmio_2 << 2) | (in.io_lsq_storeMmio << 3);

    unsigned flags = 0, scalarStores = 0;
    bool flagsValid = false, dirtyFs = false, dirtyVs = false, sat = false;
    const unsigned pos = p.headIndex & 7u;
    const unsigned row0 = p.headIndex >> 3;
    const unsigned row1 = (row0 == 19u) ? 0u : (row0 + 1u);
    auto accumBank = [&](auto tag_b) {
      constexpr int B = decltype(tag_b)::value;
      const unsigned lane = ((unsigned)B - pos) & 7u;
      if (bit(p.commitMask, lane)) {
        const unsigned r = ((unsigned)B >= pos) ? row0 : row1;
        const auto& e = q.group.get_c<B>();
        scalarStores += (e.commitType == 3 && !entryVls(q, B, r));
        dirtyFs |= e.dirtyFs;
        dirtyVs |= e.dirtyVs;
        sat |= entryVxsat(q, B, r);
        flagsValid |= e.wflags;
        if (e.wflags) flags |= entryFflags(q, B, r);
      }
    };
    accumBank(std::integral_constant<int, 0>{});
    accumBank(std::integral_constant<int, 1>{});
    accumBank(std::integral_constant<int, 2>{});
    accumBank(std::integral_constant<int, 3>{});
    accumBank(std::integral_constant<int, 4>{});
    accumBank(std::integral_constant<int, 5>{});
    accumBank(std::integral_constant<int, 6>{});
    accumBank(std::integral_constant<int, 7>{});
    d.csrFflagsValid = !p.reset && flagsValid;
    if (flagsValid) d.csrFflags = flags;
    d.csrVxsatValid = !p.reset && sat;
    if (sat) d.csrVxsat = true;
    d.csrDirtyFs = !p.reset && dirtyFs;
    d.csrDirtyVs = !p.reset && dirtyVs;
    d.csrVstartValid = t.exceptionHappen && t.hasException ? q.exception.vstartEn : dirtyVs && !in.io_vstartIsZero;
    d.csrVstart = t.exceptionHappen && t.hasException ? q.exception.vstart : 0;
    d.pendingMMIOld = t.commit && head.valid && head.commitType == 2 && head.mmio;
    d.pendingst = t.commit && head.valid && head.commitType == 3;
    d.pendingPtr = q.deq;
    d.storeCommit = scalarStores;
  }

  static inline void nextPerfPipe(const In& in, const Q& q, const Tmp& t, const PreNext& p, D& d) {
    const auto& head = q.group[p.headIndex & 7];
    uint16_t trueCnt = 0;
    uint8_t fuseM = 0, loadM = 0, branchM = 0, storeM = 0;
    LLMCPP_FOR_EACH_BIT(i, 8, p.commitMask) {
      const unsigned ptr = index(advance(q.deq, (unsigned)i));
      const auto& e = q.group[ptr & 7];
      const bool fusion = (e.commitType & 4) != 0;
      trueCnt = (uint16_t)((trueCnt + e.instrSize) & 0x3ffu);
      if (fusion) fuseM |= (uint8_t)(1u << i);
      if (e.commitType == 2) loadM |= (uint8_t)(1u << i);
      if (e.commitType == 1) branchM |= (uint8_t)(1u << i);
      if (e.commitType == 3) storeM |= (uint8_t)(1u << i);
    }
    d.isCommitReg = !p.reset && t.commit;
    if (t.commit) {
      d.trueCommitCnt = trueCnt;
      d.perfFuseMask = fuseM;
      d.perfLoadMask = loadM;
      d.perfBranchMask = branchM;
      d.perfStoreMask = storeM;
    }
    const unsigned prevFused = q.isCommitReg ? chisel::PopCount<8>(q.perfFuseMask) : 0;
    const unsigned prevRetire = q.isCommitReg ? ((q.trueCommitCnt + prevFused) & 0x7ffu) : 0;
    const bool flushPipe = (t.hasFlushPipe || t.replay) && ready(head);
    d.perf0 = {{(uint16_t)(t.flush && t.interrupt),
                (uint16_t)(t.flush && t.hasException),
                (uint16_t)(t.flush && flushPipe),
                (uint16_t)(t.flush && flushPipe && t.replay),
                (uint16_t)chisel::PopCount<8>(p.commitMask),
                (uint16_t)prevRetire,
                (uint16_t)prevFused,
                (uint16_t)(q.isCommitReg ? chisel::PopCount<8>(q.perfLoadMask) : 0),
                (uint16_t)(q.isCommitReg ? chisel::PopCount<8>(q.perfBranchMask) : 0),
                (uint16_t)(q.isCommitReg ? chisel::PopCount<8>(q.perfStoreMask) : 0),
                (uint16_t)chisel::PopCount<8>(p.walkMask),
                (uint16_t)q.walkingState,
                (uint16_t)(p.used <= 40),
                (uint16_t)(p.used > 40 && p.used <= 80),
                (uint16_t)(p.used > 80 && p.used <= 120),
                (uint16_t)(p.used > 120),
                (uint16_t)(2u * ((unsigned)(in.io_exuWriteback_1_valid != 0) +
                                 (unsigned)(in.io_exuWriteback_3_valid != 0) +
                                 (unsigned)(in.io_exuWriteback_5_valid != 0))),
                (uint16_t)(p.redirect && in.io_redirect_bits_cfiUpdate_isMisPred),
                (uint16_t)p.redirect}};
    d.perf1 = q.perf0;
  }

  static inline void nextRabCtrl(const Q& q, const PreNext& p, D& d) {
    if (p.reset) { d.rab = Queue{}; d.rab.walk = p.rabNext.walk; }
    else d.rab = p.rabNext;
    d.vectorLoadException = q.exception.valid && q.exception.isVecLoad;
    if (p.redirect) {
      if (!p.useSnap) d.rabVecException = q.vectorLoadException;
    } else if (q.rab.state == 1 && p.rabNext.state == 2) {
      d.rabVecException = false;
    }
  }

  static inline void nextRabOut(const Q& q, const PreNext& p, D& d) {
    d.renameCommit = q.rab.state != 2;
    d.renameWalk = q.rab.state != 0;
    d.renameCommitMask = (1u << (p.rabCommit + p.rabSpecial)) - 1;
    d.renameWalkMask = (1u << (p.rabWalk + p.rabSpecial)) - 1;
    d.mapMask = q.rabVecException ? (1u << p.rabSpecial) - 1 : 0;
    const unsigned rabRead = q.rab.state == 2 ? q.rab.walk : q.rab.deq;
    for (unsigned i = 0; i < 6; ++i) {
      const Rename info = getRen(q, (rabRead + i) & 255u);
      d.renameOut.set(i, info);
      if (bit(d.mapMask, i)) d.mapOut.set(i, info);
    }
  }

  template <int B>
  static inline void nextRabBufBank(const Request (&req)[6], const PreNext& p, D& d) {
    if (p.renReq[B] >= 0) writeRenC<B>(d, p.renRow[B], req[(unsigned)p.renReq[B]].rename);
  }

  static inline void nextVtCtrl(const Q& q, const Tmp& t, const PreNext& p, D& d) {
    if (p.reset) { d.vt = Queue{}; d.vt.walk = p.vtNext.walk; }
    else d.vt = p.vtNext;
    const unsigned vtWalk = queueCount(q.vt, 2, 8);
    d.vtRead = (p.vtNext.state == 2 ? p.vtNext.walk : p.vtNext.deq) & 63;
    d.useSnapshot = (q.vt.state == 0 && p.vtNext.state == 2) ||
                    (q.vt.state == 2 && p.redirect && p.useSnap);
    if (d.useSnapshot) d.snapshotType = p.snapshot.spec;
    d.vtPrevious = q.vt.state;
    d.walkToArch = false;
    d.resumeValid = false;
    if (q.vt.state == 1) {
      d.resumeValid = t.vtCommitCount != 0;
      d.resumeType = getVt(q, (q.vtRead + (t.vtCommitCount ? t.vtCommitCount - 1 : 0)) & 63);
    } else if (q.useSnapshot) {
      d.resumeValid = true;
      d.resumeType = q.snapshotType;
    } else if (vtWalk) {
      d.resumeValid = true;
      d.resumeType = getVt(q, (q.vtRead + vtWalk - 1) & 63);
    } else if (q.vt.state == 2 && q.vtPrevious != 2) {
      d.walkToArch = true;
    }
    if (p.reset) {
      d.resumeValid = d.walkToArch = false;
      d.resumeType = {};
    }
  }

  static inline void nextVtPipe(const Q& q, const Tmp& t, const Request (&req)[6], const PreNext& p, D& d) {
    unsigned alloc = 0;
    for (unsigned i = 0; i < 6; ++i) {
      const auto& r = req[i];
      if (r.valid && t.accept && r.entry.isVset && r.last) {
        d.vtW.set(i, VtWrite{(uint8_t)((q.vt.enq + alloc) & 63u), r.vtype});
        ++alloc;
      }
    }
    d.vtWMask = p.reset ? 0 : p.nextVtWMask;
  }

  template <int B>
  static inline void nextVtBank(const Q& q, D& d) {
    if (!q.vtWMask) return;
    uint16_t dirty = 0;
    for (unsigned p = 0; p < 6; ++p) {
      if (bit(q.vtWMask, p)) {
        const uint8_t a = q.vtW[p].addr;
        if (((a >> 4) & 3u) == (unsigned)B) dirty |= (uint16_t)(1u << (a & 15u));
      }
    }
    LLMCPP_FOR_EACH_BIT(r, 16, dirty) {
      const unsigned addr = (unsigned)B * 16u + (unsigned)r;
      VType v{};
      for (unsigned p = 0; p < 6; ++p) {
        if (bit(q.vtWMask, p)) {
          const VtWrite w = q.vtW[p];
          if (w.addr == addr) {
            v.illegal |= w.data.illegal;
            v.vma |= w.data.vma;
            v.vta |= w.data.vta;
            v.vsew |= w.data.vsew;
            v.vlmul |= w.data.vlmul;
            v.isVsetvl |= w.data.isVsetvl;
          }
        }
      }
      setVtC<B>(d, (unsigned)r, v);
    }
  }

  static inline void nextExcpEnq(const Q& q, const Tmp& t, const Request (&req)[6], const PreNext& p, D& d) {
    Exception enqEvent{};
    for (unsigned i = 0; i < 6; ++i) {
      const auto& r = req[i];
      if (!r.valid || !t.accept) continue;
      if (!enqEvent.valid && !q.lastFlush && !p.redirect && !t.flush &&
          hasExceptionEvent(r.exception)) {
        enqEvent = r.exception;
        enqEvent.valid = true;
        enqEvent.flushPipe &= !enqEvent.hasException;
      }
    }
    if (enqEvent.valid) d.enqException = enqEvent;
    d.enqException.valid = enqEvent.valid;
    d.lastFlush = t.flush;
  }

  static inline Exception pickOldest(const Exception& left, const Exception& right) {
    return (!right.valid || (left.valid && older(left, right))) ? left : right;
  }

  static inline void nextExcpS0(const Q& q, const Tmp& t, const ExceptionWriteback (&exceptionWb)[10],
                                const PreNext& p, D& d) {
    auto filt = [&](unsigned idx) -> Exception {
      const auto& e = exceptionWb[idx].event;
      if (!e.valid || q.lastFlush || !hasExceptionEvent(e)) return Exception{};
      return e;
    };
    auto ok = [&](const Exception& e) -> bool {
      return e.valid && !killed(e, p.redirect, p.redirectPtr, p.self, t.flush);
    };
    // Group 0: wb[0] (io_writeback_7)
    {
      Exception e0 = filt(0);
      bool v = ok(e0);
      Exception nxt = v ? e0 : q.wb0[0]; nxt.valid = v; d.wb0.set_c<0>(nxt);
    }
    // Group 1: wb[5]=wb8, wb[6]=wb9, wb[7]=wb10 -> pickOldest(wb8, pickOldest(wb9, wb10))
    {
      Exception e5 = filt(5), e6 = filt(6), e7 = filt(7);
      bool v = ok(e5) || ok(e6) || ok(e7);
      Exception w = pickOldest(e5, pickOldest(e6, e7));
      Exception nxt = v ? w : q.wb0[1]; nxt.valid = v; d.wb0.set_c<1>(nxt);
    }
    // Group 2: wb[3]=wb6, wb[4]=wb7 -> pickOldest(wb6, wb7)
    {
      Exception e3 = filt(3), e4 = filt(4);
      bool v = ok(e3) || ok(e4);
      Exception w = pickOldest(e3, e4);
      Exception nxt = v ? w : q.wb0[2]; nxt.valid = v; d.wb0.set_c<2>(nxt);
    }
    // Group 3: wb[1]=wb1, wb[2]=wb2 -> pickOldest(wb1, wb2)
    {
      Exception e1 = filt(1), e2 = filt(2);
      bool v = ok(e1) || ok(e2);
      Exception w = pickOldest(e1, e2);
      Exception nxt = v ? w : q.wb0[3]; nxt.valid = v; d.wb0.set_c<3>(nxt);
    }
    // Group 4: wb[8]=wb11, wb[9]=wb12 -> pickOldest(wb11, wb12)
    {
      Exception e8 = filt(8), e9 = filt(9);
      bool v = ok(e8) || ok(e9);
      Exception w = pickOldest(e8, e9);
      Exception nxt = v ? w : q.wb0[4]; nxt.valid = v; d.wb0.set_c<4>(nxt);
    }
  }

  static inline void nextExcpS1Cur(const Q& q, const Tmp& t, const PreNext& p, D& d) {
    Exception s0 = q.wb0[0]; s0.trigger = 15;
    const Exception s1 = q.wb0[1], s2 = q.wb0[2];
    Exception s3 = q.wb0[3]; s3.trigger = 15;
    const Exception s4 = q.wb0[4];
    auto ok = [&](const Exception& e) -> bool {
      return e.valid && !killed(e, p.redirect, p.redirectPtr, p.self, t.flush);
    };
    const bool validOldest = ok(s0) || ok(s1) || ok(s2) || ok(s3) || ok(s4);
    const Exception oldest = pickOldest(pickOldest(s0, s1), pickOldest(s2, pickOldest(s3, s4)));
    if (validOldest) d.wb1 = oldest;
    d.wb1.valid = validOldest;

    const bool wbAllowed = q.wb1.valid && !killed(q.wb1, p.redirect, p.redirectPtr, p.self, t.flush);
    if (q.exception.valid) {
      if (killed(q.exception, p.redirect, p.redirectPtr, p.self, t.flush)) d.exception.valid = wbAllowed;
      if (wbAllowed && after(q.exception.ptr, q.wb1.ptr)) {
        const bool valid = d.exception.valid;
        d.exception = q.wb1;
        d.exception.isEnq = false;
        d.exception.valid = valid;
      } else if (wbAllowed && q.exception.ptr == q.wb1.ptr) {
        auto& e = d.exception;
        const auto& w = q.wb1;
        if (w.vstart < q.exception.vstart || !q.exception.vstartEn) {
          e.vector = w.vector;
          e.hasException = w.hasException;
          e.trigger = w.trigger;
          e.vstart = w.vstart;
          e.vstartEn = w.vstartEn;
          e.isVecLoad = w.isVecLoad;
          e.isVlm = w.isVlm;
          e.isStride = w.isStride;
          e.isIndexed = w.isIndexed;
          e.isWhole = w.isWhole;
          e.nf = w.nf;
          e.vsew = w.vsew;
          e.veew = w.veew;
          e.vlmul = w.vlmul;
        }
        e.flushPipe = (q.exception.flushPipe || w.flushPipe) && !w.vector;
        e.satp = q.exception.satp || w.satp;
        e.replay = q.exception.replay || w.replay;
        e.singleStep = q.exception.singleStep || w.singleStep;
        e.isEnq = false;
      }
    } else if (wbAllowed) {
      d.exception = q.wb1;
      d.exception.isEnq = false;
    } else if (q.enqException.valid && !p.redirect && !t.flush) {
      d.exception = q.enqException;
      d.exception.isEnq = true;
    }
    if (p.reset) d.exception.valid = false;
  }

  static inline void nextIoExcpVec(const Q& q, const Tmp& t, const PreNext& p, D& d) {
    const auto& head = q.group[p.headIndex & 7];
    d.exceptionValid = t.exceptionHappen;
    if (t.exceptionHappen) {
      d.exceptionOut = q.exception;
      d.exceptionOut.isFetchMalAddr &= t.hasException;
      d.exceptionOut.satpFlushFirstFetchFault &= t.hasException;
      d.exceptionInterrupt = t.interrupt;
      d.exceptionCommitType = head.commitType;
      d.exceptionHls = head.isHls;
      d.exceptionPcBkpt = bit(q.exception.vector, 3) && (q.exception.isEnq || q.exception.trigger == 15);
      d.vecException = q.exception;
    }
    d.vecException.valid = !p.reset && t.exceptionHappen && !t.interrupt && q.exception.vstartEn &&
                           q.exception.isVecLoad && !q.exception.isEnq;
  }

  template <int B>
  static inline void nextEntryValidBank(const Q& q, const PreNext& p, D& d) {
    uint32_t vm = q.entry_valid[B];
    if (p.reset || (q.redirectDelayed && q.redirectAll)) {
      vm = 0;
    } else if (q.redirectDelayed) {
      const unsigned min_gt = (q.redirectBegin + 8u - (unsigned)B) >> 3;
      const unsigned max_lt = (q.redirectEnd + 7u - (unsigned)B) >> 3;
      const uint32_t mask_gt = 0xfffffu & ~(min_gt >= 20u ? 0xfffffu : ((1u << min_gt) - 1u));
      const uint32_t mask_lt = max_lt >= 20u ? 0xfffffu : ((1u << max_lt) - 1u);
      const uint32_t flush_m = (q.redirectEnd > q.redirectBegin) ? (mask_gt & mask_lt) : (mask_gt | mask_lt);
      vm &= ~flush_m;
    }
    if (p.dispReq[B] >= 0 && !p.redirect) {
      if (!p.reset) vm |= (1u << p.dispRow[B]);
      else vm &= ~(1u << p.dispRow[B]);
    }
    LLMCPP_FOR_EACH_BIT(k, 8, p.commitMask) {
      const unsigned s = index(advance(q.deq, (unsigned)k));
      if ((s & 7u) == (unsigned)B) vm &= ~(1u << (s >> 3));
    }
    d.entry_valid[B] = vm;
  }

  template <int B>
  static inline void nextEntryColdBank(const Q& q, const Request (&req)[6], const PreNext& p, D& d) {
    if (p.dispReq[B] < 0) return;
    const auto& dr = req[(unsigned)p.dispReq[B]];
    ColdEntry ce = p.redirect ? getColdC<B>(q, p.dispRow[B]) : ColdEntry{};
    ce.interruptSafe = dr.entry.interruptSafe;
    if (dr.entry.vls) d.entry_vls[B] |= (1u << p.dispRow[B]);
    else d.entry_vls[B] &= ~(1u << p.dispRow[B]);
    if (!p.redirect) {
      ce.ftq = dr.entry.ftq;
      ce.ftqOffset = dr.entry.ftqOffset;
      ce.commitType = dr.entry.commitType;
      ce.instrSize = dr.entry.instrSize;
      ce.isRVC = dr.entry.isRVC;
      ce.isVset = dr.entry.isVset;
      ce.isHls = dr.entry.isHls;
      ce.dirtyFs = dr.entry.dirtyFs;
      ce.dirtyVs = dr.entry.dirtyVs;
      ce.wflags = dr.entry.wflags;
      ce.iretire = dr.entry.iretire;
      ce.ilastsize = dr.entry.ilastsize;
    }
    writeColdC<B>(d, p.dispRow[B], ce);
  }

  template <int B, int R0, int R1>
  static inline void nextEntryHotChunk(const Q& q, const Request (&req)[6], const Writeback (&wb)[27],
                                       const ExceptionWriteback (&exceptionWb)[10], const PreNext& p,
                                       uint32_t wbMask, uint16_t excMask, uint32_t bankChangedMask,
                                       const unsigned (&mmio)[4], D& d) {
    constexpr unsigned kCount = (unsigned)(R1 - R0);
    const uint32_t subMask = (bankChangedMask >> R0) & ((1u << kCount) - 1u);
    uint32_t nfMask = d.entry_needFlush[B];
    uint32_t mmioM = d.entry_mmio[B];
    uint32_t vxsatM = d.entry_vxsat[B];
    uint32_t ff0 = d.entry_ff0[B], ff1 = d.entry_ff1[B], ff2 = d.entry_ff2[B], ff3 = d.entry_ff3[B], ff4 = d.entry_ff4[B];
    LLMCPP_FOR_EACH_BIT(off, kCount, subMask) {
      const unsigned r = (unsigned)R0 + (unsigned)off;
      const unsigned slot = r * 8u + (unsigned)B;
      const EntryEvents ev = gatherEvents(slot, p.reqActiveMask, wbMask, excMask, req, wb, exceptionWb, mmio, q.mmioMask);
      const HotEntry cur = getHotC<B>(q, r);
      const bool oldValid = entryValid(q, B, r);
      const bool oldNF = entryNeedFlush(q, B, r);
      const bool oldVxsat = entryVxsat(q, B, r);
      const uint8_t oldFf = entryFflags(q, B, r);
      bool newNF = oldNF, newVxsat = oldVxsat;
      uint8_t newFf = oldFf;
      bool newMmio = entryMmio(q, B, r) || ev.mmio;
      HotEntry nxt = updateHot(cur, oldValid, oldNF, oldVxsat, oldFf, newNF, newVxsat, newFf, ev, req, false);
      if (p.dispReq[B] >= 0 && r == (unsigned)p.dispRow[B]) {
        const auto& dr = req[(unsigned)p.dispReq[B]];
        newMmio = ev.mmio;
        if (!p.redirect) {
          if (!(oldValid && cur.itype == 4 && ev.taken)) nxt.itype = dr.entry.itype;
          if (!oldValid) newNF = dr.entry.needFlush;
        }
      }
      const uint32_t bm = 1u << r;
      if (newNF) nfMask |= bm; else nfMask &= ~bm;
      if (newMmio) mmioM |= bm; else mmioM &= ~bm;
      if (newVxsat) vxsatM |= bm; else vxsatM &= ~bm;
      if (newFf & 1u) ff0 |= bm; else ff0 &= ~bm;
      if (newFf & 2u) ff1 |= bm; else ff1 &= ~bm;
      if (newFf & 4u) ff2 |= bm; else ff2 &= ~bm;
      if (newFf & 8u) ff3 |= bm; else ff3 &= ~bm;
      if (newFf & 16u) ff4 |= bm; else ff4 &= ~bm;
      setHotC<B>(d, r, nxt);
    }
    d.entry_needFlush[B] = nfMask;
    d.entry_mmio[B] = mmioM;
    d.entry_vxsat[B] = vxsatM;
    d.entry_ff0[B] = ff0; d.entry_ff1[B] = ff1; d.entry_ff2[B] = ff2; d.entry_ff3[B] = ff3; d.entry_ff4[B] = ff4;
  }

  template <int B>
  static inline void nextDeqGroupLane(const Q& q, const Request (&req)[6], const Writeback (&wb)[27],
                                      const ExceptionWriteback (&exceptionWb)[10], const PreNext& p,
                                      uint32_t wbMask, uint16_t excMask, uint32_t bankChangedMask,
                                      const unsigned (&mmio)[4], D& d) {
    const Entry old = assembleEntryC<B>(q, p.bankRow);
    Entry e = old;
    e.dirtyFs = old.dirtyFs || old.wflags;
    if (((bankChangedMask >> p.bypassRow) & 1u) || (old.valid && old.needFlush)) {
      const EntryEvents ev = gatherEvents(p.bypassBank + (unsigned)B, p.reqActiveMask, wbMask, excMask, req, wb, exceptionWb, mmio, q.mmioMask);
      updateStatus(e, old, ev, req, true);
    }
    d.group.set_c<B>(e);
  }

  template <int B>
  static inline uint32_t buildBankEventMask(const Q& q, const Request (&req)[6], const Writeback (&wb)[27],
                                            const ExceptionWriteback (&exceptionWb)[10],
                                            const PreNext& p, uint32_t wbMask, uint16_t excMask,
                                            const unsigned (&mmio)[4]) {
    uint32_t m = q.entry_valid[B] & q.entry_needFlush[B];
    if (p.dispReq[B] >= 0) m |= (1u << p.dispRow[B]);
    LLMCPP_FOR_EACH_BIT(i, 6, p.reqActiveMask) {
      const unsigned target = index(req[(unsigned)i].exception.ptr);
      if (target < kRobSize && (target & 7u) == (unsigned)B) m |= (1u << (target >> 3));
    }
    LLMCPP_FOR_EACH_BIT(i, 27, wbMask) {
      const unsigned idx = wb[(unsigned)i].index;
      if ((idx & 7u) == (unsigned)B) m |= (1u << (idx >> 3));
    }
    LLMCPP_FOR_EACH_BIT(i, 10, excMask) {
      const unsigned s = index(exceptionWb[(unsigned)i].event.ptr);
      if (s < kRobSize && (s & 7u) == (unsigned)B) m |= (1u << (s >> 3));
    }
    LLMCPP_FOR_EACH_BIT(i, 4, q.mmioMask) {
      const unsigned idx = mmio[(unsigned)i];
      if (idx < kRobSize && (idx & 7u) == (unsigned)B) m |= (1u << (idx >> 3));
    }
    return m;
  }

  static inline void buildEventMasks(const Q& q, const Request (&req)[6], const Writeback (&wb)[27],
                                     const ExceptionWriteback (&exceptionWb)[10],
                                     const PreNext& p, uint32_t& wbMask, uint16_t& excMask,
                                     uint32_t (&bankChanged)[8], unsigned (&mmio)[4]) {
    wbMask = 0;
    for (unsigned i = 0; i < 27; ++i) {
      if (wb[i].valid && wb[i].index < kRobSize) wbMask |= (1u << i);
    }
    excMask = 0;
    for (unsigned i = 0; i < 10; ++i) {
      if (exceptionWb[i].needFlush) excMask |= (uint16_t)(1u << i);
    }
    mmio[0] = q.mmio0; mmio[1] = q.mmio1; mmio[2] = q.mmio2; mmio[3] = q.mmio3;
    bankChanged[0] = buildBankEventMask<0>(q, req, wb, exceptionWb, p, wbMask, excMask, mmio);
    bankChanged[1] = buildBankEventMask<1>(q, req, wb, exceptionWb, p, wbMask, excMask, mmio);
    bankChanged[2] = buildBankEventMask<2>(q, req, wb, exceptionWb, p, wbMask, excMask, mmio);
    bankChanged[3] = buildBankEventMask<3>(q, req, wb, exceptionWb, p, wbMask, excMask, mmio);
    bankChanged[4] = buildBankEventMask<4>(q, req, wb, exceptionWb, p, wbMask, excMask, mmio);
    bankChanged[5] = buildBankEventMask<5>(q, req, wb, exceptionWb, p, wbMask, excMask, mmio);
    bankChanged[6] = buildBankEventMask<6>(q, req, wb, exceptionWb, p, wbMask, excMask, mmio);
    bankChanged[7] = buildBankEventMask<7>(q, req, wb, exceptionWb, p, wbMask, excMask, mmio);
  }


    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS
    const auto& head = q.group[index(q.deq) & 7];
    const auto& exc = q.exception;
    t.interrupt = q.intr && !q.waitForward && head.interruptSafe && !q.flushed;
    t.needFlush = head.valid && ready(head) && head.needFlush;
    const bool hit = t.needFlush && exc.valid && exc.ptr == q.deq;
    t.hasException = hit && traps(exc) && q.readyDelay;
    t.hasFlushPipe = hit && exc.flushPipe && !t.hasException && q.readyDelay;
    t.replay = hit && exc.replay;
    t.vlsException = t.hasException && head.vls && !exc.isEnq;
    t.vlsFlush = t.hasFlushPipe && head.vls;
    const bool canException = t.hasException && (!t.vlsException || q.vectorReady);
    const bool canFlushPipe = t.hasFlushPipe && (!t.vlsFlush || q.vectorReady);
    const bool flushReady = !q.walkingState && head.valid && !q.lastFlush;
    t.flush = flushReady && (t.interrupt || canException || canFlushPipe);
    t.exceptionHappen = flushReady && (t.interrupt || canException);
    t.flushLevel = t.replay || t.interrupt || t.hasException;

    bool single = q.intr;
    for (unsigned i = 0; i < 8; ++i) {
      const auto& gi = q.group[i];
      single |= gi.valid && gi.needFlush;
    }
    bool olderReady = true;
    bool olderCommitted = true;
    for (unsigned i = 0; i < 8; ++i) {
      const auto& e = q.group[i];
      const bool already = bit(q.committed, i);
      olderReady &= ready(e) || already;
      if (e.valid && ready(e) && !already && !t.interrupt && !(t.needFlush && !q.flushed) &&
          (i == 0 || (olderReady && (!single || olderCommitted))))
        t.lineMask |= 1u << i;
      olderCommitted &= already;
    }
    t.commitMask = t.lineMask ? (t.lineMask >> chisel::lowest_set(t.lineMask)) : 0;
    t.diffPtr = q.deq;
    if (t.commitMask && !q.vectorCommit) {
      unsigned hi = 0;
      for (unsigned i = 0; i < 8; ++i) if (bit(t.commitMask, i)) hi = i;
      t.diffPtr = advance(q.deq, hi);
    }
    t.deqEnable = !head.valid || (!(q.intr && !q.waitForward && head.interruptSafe) &&
                  !(ready(head) && exc.valid && exc.ptr == q.deq &&
                    (exc.hasException || exc.replay || exc.singleStep || exc.trigger == 1)));

    t.vtCommitCount = queueCount(q.vt, 0, 8) + queueCount(q.vt, 1, 8);
    const VType archType = getVt(q, (q.vtRead + (t.vtCommitCount ? t.vtCommitCount - 1 : 0)) & 63);
    bool hasVsetvl = false;
    for (unsigned i = 0; i < 8; ++i) {
      if (i < t.vtCommitCount) hasVsetvl |= getVtIsVsetvl(q, (q.vtRead + i) & 63);
    }
    const VType walkType = q.resumeValid ? q.resumeType : VType{};
    const unsigned fusedCnt = q.isCommitReg ? chisel::PopCount<8>(q.perfFuseMask) : 0;
    const unsigned retireCounter = q.isCommitReg ? ((q.trueCommitCnt + fusedCnt) & 0x7ffu) : 0;

    const unsigned p0 = advance(q.deq, 0);
    const auto& entry0 = q.group[index(p0) & 7];
    const unsigned p1 = q.initialized ? advance(q.deq, 1) : 0;
    const auto& entry1 = q.group[index(p1) & 7];
    const unsigned p2 = q.initialized ? advance(q.deq, 2) : 0;
    const auto& entry2 = q.group[index(p2) & 7];
    const unsigned p3 = q.initialized ? advance(q.deq, 3) : 0;
    const auto& entry3 = q.group[index(p3) & 7];
    const unsigned p4 = q.initialized ? advance(q.deq, 4) : 0;
    const auto& entry4 = q.group[index(p4) & 7];
    const unsigned p5 = q.initialized ? advance(q.deq, 5) : 0;
    const auto& entry5 = q.group[index(p5) & 7];
    const unsigned p6 = q.initialized ? advance(q.deq, 6) : 0;
    const auto& entry6 = q.group[index(p6) & 7];
    const unsigned p7 = q.initialized ? advance(q.deq, 7) : 0;
    const auto& entry7 = q.group[index(p7) & 7];

    out.io_commits_commitValid_0 = bit(t.commitMask, 0);
    out.io_commits_commitValid_1 = bit(t.commitMask, 1);
    out.io_commits_commitValid_2 = bit(t.commitMask, 2);
    out.io_commits_commitValid_3 = bit(t.commitMask, 3);
    out.io_commits_commitValid_4 = bit(t.commitMask, 4);
    out.io_commits_commitValid_5 = bit(t.commitMask, 5);
    out.io_commits_commitValid_6 = bit(t.commitMask, 6);
    out.io_commits_commitValid_7 = bit(t.commitMask, 7);
    out.io_commits_info_0_commitType = entry0.commitType;
    out.io_commits_info_0_ftqIdx_flag = (entry0.ftq >> 6);
    out.io_commits_info_0_ftqIdx_value = (entry0.ftq & 63);
    out.io_commits_info_0_ftqOffset = (entry0.commitType & 4) ? entry0.ftqOffset : (entry0.ftqOffset + entry0.iretire - (1u << entry0.ilastsize)) & 15;
    out.io_commits_info_1_commitType = entry1.commitType;
    out.io_commits_info_1_ftqIdx_flag = (entry1.ftq >> 6);
    out.io_commits_info_1_ftqIdx_value = (entry1.ftq & 63);
    out.io_commits_info_1_ftqOffset = (entry1.commitType & 4) ? entry1.ftqOffset : (entry1.ftqOffset + entry1.iretire - (1u << entry1.ilastsize)) & 15;
    out.io_commits_info_2_commitType = entry2.commitType;
    out.io_commits_info_2_ftqIdx_flag = (entry2.ftq >> 6);
    out.io_commits_info_2_ftqIdx_value = (entry2.ftq & 63);
    out.io_commits_info_2_ftqOffset = (entry2.commitType & 4) ? entry2.ftqOffset : (entry2.ftqOffset + entry2.iretire - (1u << entry2.ilastsize)) & 15;
    out.io_commits_info_3_commitType = entry3.commitType;
    out.io_commits_info_3_ftqIdx_flag = (entry3.ftq >> 6);
    out.io_commits_info_3_ftqIdx_value = (entry3.ftq & 63);
    out.io_commits_info_3_ftqOffset = (entry3.commitType & 4) ? entry3.ftqOffset : (entry3.ftqOffset + entry3.iretire - (1u << entry3.ilastsize)) & 15;
    out.io_commits_info_4_commitType = entry4.commitType;
    out.io_commits_info_4_ftqIdx_flag = (entry4.ftq >> 6);
    out.io_commits_info_4_ftqIdx_value = (entry4.ftq & 63);
    out.io_commits_info_4_ftqOffset = (entry4.commitType & 4) ? entry4.ftqOffset : (entry4.ftqOffset + entry4.iretire - (1u << entry4.ilastsize)) & 15;
    out.io_commits_info_5_commitType = entry5.commitType;
    out.io_commits_info_5_ftqIdx_flag = (entry5.ftq >> 6);
    out.io_commits_info_5_ftqIdx_value = (entry5.ftq & 63);
    out.io_commits_info_5_ftqOffset = (entry5.commitType & 4) ? entry5.ftqOffset : (entry5.ftqOffset + entry5.iretire - (1u << entry5.ilastsize)) & 15;
    out.io_commits_info_6_commitType = entry6.commitType;
    out.io_commits_info_6_ftqIdx_flag = (entry6.ftq >> 6);
    out.io_commits_info_6_ftqIdx_value = (entry6.ftq & 63);
    out.io_commits_info_6_ftqOffset = (entry6.commitType & 4) ? entry6.ftqOffset : (entry6.ftqOffset + entry6.iretire - (1u << entry6.ilastsize)) & 15;
    out.io_commits_info_7_commitType = entry7.commitType;
    out.io_commits_info_7_ftqIdx_flag = (entry7.ftq >> 6);
    out.io_commits_info_7_ftqIdx_value = (entry7.ftq & 63);
    out.io_commits_info_7_ftqOffset = (entry7.commitType & 4) ? entry7.ftqOffset : (entry7.ftqOffset + entry7.iretire - (1u << entry7.ilastsize)) & 15;
    out.io_commits_robIdx_0_flag = flag(p0);
    out.io_commits_robIdx_0_value = index(p0);
    out.io_commits_robIdx_1_flag = flag(p1);
    out.io_commits_robIdx_1_value = index(p1);
    out.io_commits_robIdx_2_flag = flag(p2);
    out.io_commits_robIdx_2_value = index(p2);
    out.io_commits_robIdx_3_flag = flag(p3);
    out.io_commits_robIdx_3_value = index(p3);
    out.io_commits_robIdx_4_flag = flag(p4);
    out.io_commits_robIdx_4_value = index(p4);
    out.io_commits_robIdx_5_flag = flag(p5);
    out.io_commits_robIdx_5_value = index(p5);
    out.io_commits_robIdx_6_flag = flag(p6);
    out.io_commits_robIdx_6_value = index(p6);
    out.io_commits_robIdx_7_flag = flag(p7);
    out.io_commits_robIdx_7_value = index(p7);
    out.io_csr_dirty_fs = q.csrDirtyFs;
    out.io_csr_dirty_vs = q.csrDirtyVs;
    out.io_csr_fflags_bits = q.csrFflags;
    out.io_csr_fflags_valid = q.csrFflagsValid;
    out.io_csr_perfinfo_retiredInstr = retireCounter & 127;
    out.io_csr_vstart_bits = q.csrVstart;
    out.io_csr_vstart_valid = q.csrVstartValid;
    out.io_csr_vxsat_bits = q.csrVxsat;
    out.io_csr_vxsat_valid = q.csrVxsatValid;
    out.io_diffRatCommitRobIdx_bits_flag = flag(t.diffPtr);
    out.io_diffRatCommitRobIdx_bits_value = index(t.diffPtr);
    out.io_enq_isEmpty = q.empty;
    out.io_error_0 = q.errorOut;
    out.io_exception_bits_commitType = q.exceptionCommitType;
    out.io_exception_bits_crossPageIPFFix = q.exceptionOut.crossPageIPFFix;
    out.io_exception_bits_exceptionVec_0 = bit(q.exceptionOut.vector, 0);
    out.io_exception_bits_exceptionVec_1 = bit(q.exceptionOut.vector, 1);
    out.io_exception_bits_exceptionVec_10 = bit(q.exceptionOut.vector, 10);
    out.io_exception_bits_exceptionVec_11 = bit(q.exceptionOut.vector, 11);
    out.io_exception_bits_exceptionVec_12 = bit(q.exceptionOut.vector, 12);
    out.io_exception_bits_exceptionVec_13 = bit(q.exceptionOut.vector, 13);
    out.io_exception_bits_exceptionVec_14 = bit(q.exceptionOut.vector, 14);
    out.io_exception_bits_exceptionVec_15 = bit(q.exceptionOut.vector, 15);
    out.io_exception_bits_exceptionVec_16 = bit(q.exceptionOut.vector, 16);
    out.io_exception_bits_exceptionVec_17 = bit(q.exceptionOut.vector, 17);
    out.io_exception_bits_exceptionVec_18 = bit(q.exceptionOut.vector, 18);
    out.io_exception_bits_exceptionVec_19 = bit(q.exceptionOut.vector, 19);
    out.io_exception_bits_exceptionVec_2 = bit(q.exceptionOut.vector, 2);
    out.io_exception_bits_exceptionVec_20 = bit(q.exceptionOut.vector, 20);
    out.io_exception_bits_exceptionVec_21 = bit(q.exceptionOut.vector, 21);
    out.io_exception_bits_exceptionVec_22 = bit(q.exceptionOut.vector, 22);
    out.io_exception_bits_exceptionVec_23 = bit(q.exceptionOut.vector, 23);
    out.io_exception_bits_exceptionVec_3 = bit(q.exceptionOut.vector, 3);
    out.io_exception_bits_exceptionVec_4 = bit(q.exceptionOut.vector, 4);
    out.io_exception_bits_exceptionVec_5 = bit(q.exceptionOut.vector, 5);
    out.io_exception_bits_exceptionVec_6 = bit(q.exceptionOut.vector, 6);
    out.io_exception_bits_exceptionVec_7 = bit(q.exceptionOut.vector, 7);
    out.io_exception_bits_exceptionVec_8 = bit(q.exceptionOut.vector, 8);
    out.io_exception_bits_exceptionVec_9 = bit(q.exceptionOut.vector, 9);
    out.io_exception_bits_isFetchMalAddr = q.exceptionOut.isFetchMalAddr;
    out.io_exception_bits_isHls = q.exceptionHls;
    out.io_exception_bits_isInterrupt = q.exceptionInterrupt;
    out.io_exception_bits_isPcBkpt = q.exceptionPcBkpt;
    out.io_exception_bits_satpFlushFirstFetchFault = q.exceptionOut.satpFlushFirstFetchFault;
    out.io_exception_bits_singleStep = q.exceptionOut.singleStep;
    out.io_exception_bits_trigger = q.exceptionOut.trigger;
    out.io_exception_valid = q.exceptionValid;
    out.io_flushOut_bits_ftqIdx_flag = (head.ftq >> 6);
    out.io_flushOut_bits_ftqIdx_value = (head.ftq & 63);
    out.io_flushOut_bits_ftqOffset = head.ftqOffset;
    out.io_flushOut_bits_isRVC = head.isRVC;
    out.io_flushOut_bits_isVlsException = t.vlsException;
    out.io_flushOut_bits_level = t.flushLevel;
    out.io_flushOut_bits_robIdx_flag = flag(q.deq);
    out.io_flushOut_bits_robIdx_value = index(q.deq);
    out.io_flushOut_bits_satpFlush = (t.hasFlushPipe || t.replay) && ready(head) && exc.satp;
    out.io_flushOut_valid = t.flush;
    out.io_lsq_pendingMMIOld = q.pendingMMIOld;
    out.io_lsq_pendingPtr_flag = flag(q.pendingPtr);
    out.io_lsq_pendingPtr_value = index(q.pendingPtr);
    out.io_lsq_pendingst = q.pendingst;
    out.io_lsq_scommit = q.storeCommit;
    out.io_perf_0_value = q.perf1.event[0] & 63;
    out.io_perf_10_value = q.perf1.event[10] & 63;
    out.io_perf_11_value = q.perf1.event[11] & 63;
    out.io_perf_12_value = q.perf1.event[12] & 63;
    out.io_perf_13_value = q.perf1.event[13] & 63;
    out.io_perf_14_value = q.perf1.event[14] & 63;
    out.io_perf_15_value = q.perf1.event[15] & 63;
    out.io_perf_16_value = q.perf1.event[16] & 63;
    out.io_perf_17_value = q.perf1.event[17] & 63;
    out.io_perf_18_value = q.perf1.event[18] & 63;
    out.io_perf_1_value = q.perf1.event[1] & 63;
    out.io_perf_2_value = q.perf1.event[2] & 63;
    out.io_perf_3_value = q.perf1.event[3] & 63;
    out.io_perf_4_value = q.perf1.event[4] & 63;
    out.io_perf_5_value = q.perf1.event[5] & 63;
    out.io_perf_6_value = q.perf1.event[6] & 63;
    out.io_perf_7_value = q.perf1.event[7] & 63;
    out.io_perf_8_value = q.perf1.event[8] & 63;
    out.io_perf_9_value = q.perf1.event[9] & 63;
    out.io_rabCommits_commitValid_0 = bit(q.renameCommitMask, 0);
    out.io_rabCommits_commitValid_1 = bit(q.renameCommitMask, 1);
    out.io_rabCommits_commitValid_2 = bit(q.renameCommitMask, 2);
    out.io_rabCommits_commitValid_3 = bit(q.renameCommitMask, 3);
    out.io_rabCommits_commitValid_4 = bit(q.renameCommitMask, 4);
    out.io_rabCommits_commitValid_5 = bit(q.renameCommitMask, 5);
    out.io_rabCommits_info_0_fpWen = q.renameOut[0].fpWen;
    out.io_rabCommits_info_0_isMove = q.renameOut[0].isMove;
    out.io_rabCommits_info_0_ldest = q.renameOut[0].ldest;
    out.io_rabCommits_info_0_pdest = q.renameOut[0].pdest;
    out.io_rabCommits_info_0_rfWen = q.renameOut[0].rfWen;
    out.io_rabCommits_info_0_v0Wen = q.renameOut[0].v0Wen;
    out.io_rabCommits_info_0_vecWen = q.renameOut[0].vecWen;
    out.io_rabCommits_info_0_vlWen = q.renameOut[0].vlWen;
    out.io_rabCommits_info_1_fpWen = q.renameOut[1].fpWen;
    out.io_rabCommits_info_1_isMove = q.renameOut[1].isMove;
    out.io_rabCommits_info_1_ldest = q.renameOut[1].ldest;
    out.io_rabCommits_info_1_pdest = q.renameOut[1].pdest;
    out.io_rabCommits_info_1_rfWen = q.renameOut[1].rfWen;
    out.io_rabCommits_info_1_v0Wen = q.renameOut[1].v0Wen;
    out.io_rabCommits_info_1_vecWen = q.renameOut[1].vecWen;
    out.io_rabCommits_info_1_vlWen = q.renameOut[1].vlWen;
    out.io_rabCommits_info_2_fpWen = q.renameOut[2].fpWen;
    out.io_rabCommits_info_2_isMove = q.renameOut[2].isMove;
    out.io_rabCommits_info_2_ldest = q.renameOut[2].ldest;
    out.io_rabCommits_info_2_pdest = q.renameOut[2].pdest;
    out.io_rabCommits_info_2_rfWen = q.renameOut[2].rfWen;
    out.io_rabCommits_info_2_v0Wen = q.renameOut[2].v0Wen;
    out.io_rabCommits_info_2_vecWen = q.renameOut[2].vecWen;
    out.io_rabCommits_info_2_vlWen = q.renameOut[2].vlWen;
    out.io_rabCommits_info_3_fpWen = q.renameOut[3].fpWen;
    out.io_rabCommits_info_3_isMove = q.renameOut[3].isMove;
    out.io_rabCommits_info_3_ldest = q.renameOut[3].ldest;
    out.io_rabCommits_info_3_pdest = q.renameOut[3].pdest;
    out.io_rabCommits_info_3_rfWen = q.renameOut[3].rfWen;
    out.io_rabCommits_info_3_v0Wen = q.renameOut[3].v0Wen;
    out.io_rabCommits_info_3_vecWen = q.renameOut[3].vecWen;
    out.io_rabCommits_info_3_vlWen = q.renameOut[3].vlWen;
    out.io_rabCommits_info_4_fpWen = q.renameOut[4].fpWen;
    out.io_rabCommits_info_4_isMove = q.renameOut[4].isMove;
    out.io_rabCommits_info_4_ldest = q.renameOut[4].ldest;
    out.io_rabCommits_info_4_pdest = q.renameOut[4].pdest;
    out.io_rabCommits_info_4_rfWen = q.renameOut[4].rfWen;
    out.io_rabCommits_info_4_v0Wen = q.renameOut[4].v0Wen;
    out.io_rabCommits_info_4_vecWen = q.renameOut[4].vecWen;
    out.io_rabCommits_info_4_vlWen = q.renameOut[4].vlWen;
    out.io_rabCommits_info_5_fpWen = q.renameOut[5].fpWen;
    out.io_rabCommits_info_5_isMove = q.renameOut[5].isMove;
    out.io_rabCommits_info_5_ldest = q.renameOut[5].ldest;
    out.io_rabCommits_info_5_pdest = q.renameOut[5].pdest;
    out.io_rabCommits_info_5_rfWen = q.renameOut[5].rfWen;
    out.io_rabCommits_info_5_v0Wen = q.renameOut[5].v0Wen;
    out.io_rabCommits_info_5_vecWen = q.renameOut[5].vecWen;
    out.io_rabCommits_info_5_vlWen = q.renameOut[5].vlWen;
    out.io_rabCommits_isCommit = q.renameCommit;
    out.io_rabCommits_isWalk = q.renameWalk;
    out.io_rabCommits_walkValid_0 = bit(q.renameWalkMask, 0);
    out.io_rabCommits_walkValid_1 = bit(q.renameWalkMask, 1);
    out.io_rabCommits_walkValid_2 = bit(q.renameWalkMask, 2);
    out.io_rabCommits_walkValid_3 = bit(q.renameWalkMask, 3);
    out.io_rabCommits_walkValid_4 = bit(q.renameWalkMask, 4);
    out.io_rabCommits_walkValid_5 = bit(q.renameWalkMask, 5);
    out.io_readGPAMemAddr_bits_ftqOffset = exc.ftqOffset;
    out.io_readGPAMemAddr_bits_ftqPtr_value = exc.ftq & 63;
    out.io_readGPAMemAddr_valid = t.exceptionHappen;
    out.io_robDeqPtr_flag = flag(q.deq);
    out.io_robDeqPtr_value = index(q.deq);
    out.io_toDecode_commitVType_hasVsetvl = hasVsetvl;
    out.io_toDecode_commitVType_vtype_bits_illegal = archType.illegal;
    out.io_toDecode_commitVType_vtype_bits_vlmul = archType.vlmul;
    out.io_toDecode_commitVType_vtype_bits_vma = archType.vma;
    out.io_toDecode_commitVType_vtype_bits_vsew = archType.vsew;
    out.io_toDecode_commitVType_vtype_bits_vta = archType.vta;
    out.io_toDecode_commitVType_vtype_valid = t.vtCommitCount != 0;
    out.io_toDecode_isResumeVType = q.vt.state != 0 || q.resumeValid || q.vsetDelay || q.vsetDelay2;
    out.io_toDecode_walkToArchVType = q.walkToArch;
    out.io_toDecode_walkVType_bits_illegal = walkType.illegal;
    out.io_toDecode_walkVType_bits_vlmul = walkType.vlmul;
    out.io_toDecode_walkVType_bits_vma = walkType.vma;
    out.io_toDecode_walkVType_bits_vsew = walkType.vsew;
    out.io_toDecode_walkVType_bits_vta = walkType.vta;
    out.io_toDecode_walkVType_valid = q.resumeValid;
    out.io_toVecExcpMod_excpInfo_bits_isIndexed = q.vecException.isIndexed;
    out.io_toVecExcpMod_excpInfo_bits_isStride = q.vecException.isStride;
    out.io_toVecExcpMod_excpInfo_bits_isVlm = q.vecException.isVlm;
    out.io_toVecExcpMod_excpInfo_bits_isWhole = q.vecException.isWhole;
    out.io_toVecExcpMod_excpInfo_bits_nf = q.vecException.nf;
    out.io_toVecExcpMod_excpInfo_bits_veew = q.vecException.veew;
    out.io_toVecExcpMod_excpInfo_bits_vlmul = q.vecException.vlmul;
    out.io_toVecExcpMod_excpInfo_bits_vsew = q.vecException.vsew;
    out.io_toVecExcpMod_excpInfo_bits_vstart = q.vecException.vstart & 127;
    out.io_toVecExcpMod_excpInfo_valid = q.vecException.valid;
    out.io_toVecExcpMod_logicPhyRegMap_0_bits_lreg = q.mapOut[0].ldest;
    out.io_toVecExcpMod_logicPhyRegMap_0_bits_preg = q.mapOut[0].pdest & 0x7fu;
    out.io_toVecExcpMod_logicPhyRegMap_0_valid = bit(q.mapMask, 0);
    out.io_toVecExcpMod_logicPhyRegMap_1_bits_lreg = q.mapOut[1].ldest;
    out.io_toVecExcpMod_logicPhyRegMap_1_bits_preg = q.mapOut[1].pdest & 0x7fu;
    out.io_toVecExcpMod_logicPhyRegMap_1_valid = bit(q.mapMask, 1);
    out.io_toVecExcpMod_logicPhyRegMap_2_bits_lreg = q.mapOut[2].ldest;
    out.io_toVecExcpMod_logicPhyRegMap_2_bits_preg = q.mapOut[2].pdest & 0x7fu;
    out.io_toVecExcpMod_logicPhyRegMap_2_valid = bit(q.mapMask, 2);
    out.io_toVecExcpMod_logicPhyRegMap_3_bits_lreg = q.mapOut[3].ldest;
    out.io_toVecExcpMod_logicPhyRegMap_3_bits_preg = q.mapOut[3].pdest & 0x7fu;
    out.io_toVecExcpMod_logicPhyRegMap_3_valid = bit(q.mapMask, 3);
    out.io_toVecExcpMod_logicPhyRegMap_4_bits_lreg = q.mapOut[4].ldest;
    out.io_toVecExcpMod_logicPhyRegMap_4_bits_preg = q.mapOut[4].pdest & 0x7fu;
    out.io_toVecExcpMod_logicPhyRegMap_4_valid = bit(q.mapMask, 4);
    out.io_toVecExcpMod_logicPhyRegMap_5_bits_lreg = q.mapOut[5].ldest;
    out.io_toVecExcpMod_logicPhyRegMap_5_bits_preg = q.mapOut[5].pdest & 0x7fu;
    out.io_toVecExcpMod_logicPhyRegMap_5_valid = bit(q.mapMask, 5);
    out.io_trace_traceCommitInfo_blocks_0_bits_ftqIdx_value = entry0.ftq & 63;
    out.io_trace_traceCommitInfo_blocks_0_bits_ftqOffset = entry0.ftqOffset;
    out.io_trace_traceCommitInfo_blocks_0_bits_tracePipe_ilastsize = entry0.ilastsize;
    out.io_trace_traceCommitInfo_blocks_0_bits_tracePipe_iretire = q.exceptionValid ? 0 : entry0.iretire;
    out.io_trace_traceCommitInfo_blocks_0_bits_tracePipe_itype = q.exceptionValid ? (q.exceptionInterrupt ? 2 : 1) : entry0.itype;
    out.io_trace_traceCommitInfo_blocks_1_bits_ftqIdx_value = entry1.ftq & 63;
    out.io_trace_traceCommitInfo_blocks_1_bits_ftqOffset = entry1.ftqOffset;
    out.io_trace_traceCommitInfo_blocks_1_bits_tracePipe_ilastsize = entry1.ilastsize;
    out.io_trace_traceCommitInfo_blocks_1_bits_tracePipe_iretire = entry1.iretire;
    out.io_trace_traceCommitInfo_blocks_1_bits_tracePipe_itype = entry1.itype;
    out.io_trace_traceCommitInfo_blocks_2_bits_ftqIdx_value = entry2.ftq & 63;
    out.io_trace_traceCommitInfo_blocks_2_bits_ftqOffset = entry2.ftqOffset;
    out.io_trace_traceCommitInfo_blocks_2_bits_tracePipe_ilastsize = entry2.ilastsize;
    out.io_trace_traceCommitInfo_blocks_2_bits_tracePipe_iretire = entry2.iretire;
    out.io_trace_traceCommitInfo_blocks_2_bits_tracePipe_itype = entry2.itype;
    out.io_trace_traceCommitInfo_blocks_3_bits_ftqIdx_value = entry3.ftq & 63;
    out.io_trace_traceCommitInfo_blocks_3_bits_ftqOffset = entry3.ftqOffset;
    out.io_trace_traceCommitInfo_blocks_3_bits_tracePipe_ilastsize = entry3.ilastsize;
    out.io_trace_traceCommitInfo_blocks_3_bits_tracePipe_iretire = entry3.iretire;
    out.io_trace_traceCommitInfo_blocks_3_bits_tracePipe_itype = entry3.itype;
    out.io_trace_traceCommitInfo_blocks_4_bits_ftqIdx_value = entry4.ftq & 63;
    out.io_trace_traceCommitInfo_blocks_4_bits_ftqOffset = entry4.ftqOffset;
    out.io_trace_traceCommitInfo_blocks_4_bits_tracePipe_ilastsize = entry4.ilastsize;
    out.io_trace_traceCommitInfo_blocks_4_bits_tracePipe_iretire = entry4.iretire;
    out.io_trace_traceCommitInfo_blocks_4_bits_tracePipe_itype = entry4.itype;
    out.io_trace_traceCommitInfo_blocks_5_bits_ftqIdx_value = entry5.ftq & 63;
    out.io_trace_traceCommitInfo_blocks_5_bits_ftqOffset = entry5.ftqOffset;
    out.io_trace_traceCommitInfo_blocks_5_bits_tracePipe_ilastsize = entry5.ilastsize;
    out.io_trace_traceCommitInfo_blocks_5_bits_tracePipe_iretire = entry5.iretire;
    out.io_trace_traceCommitInfo_blocks_5_bits_tracePipe_itype = entry5.itype;
    out.io_trace_traceCommitInfo_blocks_6_bits_ftqIdx_value = entry6.ftq & 63;
    out.io_trace_traceCommitInfo_blocks_6_bits_ftqOffset = entry6.ftqOffset;
    out.io_trace_traceCommitInfo_blocks_6_bits_tracePipe_ilastsize = entry6.ilastsize;
    out.io_trace_traceCommitInfo_blocks_6_bits_tracePipe_iretire = entry6.iretire;
    out.io_trace_traceCommitInfo_blocks_6_bits_tracePipe_itype = entry6.itype;
    out.io_trace_traceCommitInfo_blocks_7_bits_ftqIdx_value = entry7.ftq & 63;
    out.io_trace_traceCommitInfo_blocks_7_bits_ftqOffset = entry7.ftqOffset;
    out.io_trace_traceCommitInfo_blocks_7_bits_tracePipe_ilastsize = entry7.ilastsize;
    out.io_trace_traceCommitInfo_blocks_7_bits_tracePipe_iretire = entry7.iretire;
    out.io_trace_traceCommitInfo_blocks_7_bits_tracePipe_itype = entry7.itype;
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
    t.commit = !q.walkingState && !((q.mispredBlock & 1) || q.lastFlush || q.wfi ||
               in.io_redirect_valid || (t.needFlush && !q.flushed) ||
               (q.flushBlock & 1) || in.io_csr_criticalErrorState || in.io_trace_blockCommit);
    t.accept = q.initialized && !q.enqFull && !q.blockBackward && capacity(q.rab) && capacity(q.vt) &&
               !in.io_fromVecExcpMod_busy;
    out.io_commits_isCommit = t.commit;
    out.io_enq_canAccept = t.accept;
    out.io_enq_canAcceptForDispatch = q.initialized && !q.dispatchFull && !q.blockBackward &&
      capacity(q.rab, true) && capacity(q.vt, true) && !in.io_fromVecExcpMod_busy;
    out.io_cpu_halt = q.wfi && in.io_wfi_safeFromMem && in.io_wfi_safeFromFrontend;
    out.io_diffRatCommitRobIdx_valid = (t.commit && t.commitMask) || q.vectorCommit;
    out.io_exception_bits_gpaddr = in.io_readGPAMemData_gpaddr;
    out.io_trace_traceCommitInfo_blocks_0_valid = (t.commit && bit(t.commitMask, 0)) || q.exceptionValid;
    out.io_trace_traceCommitInfo_blocks_1_valid = (t.commit && bit(t.commitMask, 1));
    out.io_trace_traceCommitInfo_blocks_2_valid = (t.commit && bit(t.commitMask, 2));
    out.io_trace_traceCommitInfo_blocks_3_valid = (t.commit && bit(t.commitMask, 3));
    out.io_trace_traceCommitInfo_blocks_4_valid = (t.commit && bit(t.commitMask, 4));
    out.io_trace_traceCommitInfo_blocks_5_valid = (t.commit && bit(t.commitMask, 5));
    out.io_trace_traceCommitInfo_blocks_6_valid = (t.commit && bit(t.commitMask, 6));
    out.io_trace_traceCommitInfo_blocks_7_valid = (t.commit && bit(t.commitMask, 7));
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: composition of all disjoint submodule helpers (zero #ifdef)
    Request req[6]{};
    Writeback wb[27]{};
    ExceptionWriteback exceptionWb[10]{};
    readRequests(in, req);
    readWritebacks(in, wb);
    readExceptionWritebacks(in, exceptionWb);

    const PreNext pre = computePre(in, q, t, req);
    uint32_t wbMask = 0, bankChanged[8]{};
    uint16_t excMask = 0;
    unsigned mmio[4]{};
    buildEventMasks(q, req, wb, exceptionWb, pre, wbMask, excMask, bankChanged, mmio);

    nextPtrsCtrl(in, q, t, pre, d);
    nextWfiStuckBlock(in, q, t, pre, d);
    nextSnapshots(in, q, req, pre, d);
    nextCsrLsqMmio(in, q, t, pre, d);
    nextPerfPipe(in, q, t, pre, d);

    nextRabCtrl(q, pre, d);
    nextRabOut(q, pre, d);
    nextRabBufBank<0>(req, pre, d);
    nextRabBufBank<1>(req, pre, d);
    nextRabBufBank<2>(req, pre, d);
    nextRabBufBank<3>(req, pre, d);
    nextRabBufBank<4>(req, pre, d);
    nextRabBufBank<5>(req, pre, d);
    nextRabBufBank<6>(req, pre, d);
    nextRabBufBank<7>(req, pre, d);

    nextVtCtrl(q, t, pre, d);
    nextVtPipe(q, t, req, pre, d);
    nextVtBank<0>(q, d);
    nextVtBank<1>(q, d);
    nextVtBank<2>(q, d);
    nextVtBank<3>(q, d);

    nextExcpEnq(q, t, req, pre, d);
    nextExcpS0(q, t, exceptionWb, pre, d);
    nextExcpS1Cur(q, t, pre, d);
    nextIoExcpVec(q, t, pre, d);

    nextEntryValidBank<0>(q, pre, d);
    nextEntryValidBank<1>(q, pre, d);
    nextEntryValidBank<2>(q, pre, d);
    nextEntryValidBank<3>(q, pre, d);
    nextEntryValidBank<4>(q, pre, d);
    nextEntryValidBank<5>(q, pre, d);
    nextEntryValidBank<6>(q, pre, d);
    nextEntryValidBank<7>(q, pre, d);

    nextEntryColdBank<0>(q, req, pre, d);
    nextEntryColdBank<1>(q, req, pre, d);
    nextEntryColdBank<2>(q, req, pre, d);
    nextEntryColdBank<3>(q, req, pre, d);
    nextEntryColdBank<4>(q, req, pre, d);
    nextEntryColdBank<5>(q, req, pre, d);
    nextEntryColdBank<6>(q, req, pre, d);
    nextEntryColdBank<7>(q, req, pre, d);

    nextEntryHotChunk<0, 0, 20>(q, req, wb, exceptionWb, pre, wbMask, excMask, bankChanged[0], mmio, d);
    nextEntryHotChunk<1, 0, 20>(q, req, wb, exceptionWb, pre, wbMask, excMask, bankChanged[1], mmio, d);
    nextEntryHotChunk<2, 0, 20>(q, req, wb, exceptionWb, pre, wbMask, excMask, bankChanged[2], mmio, d);
    nextEntryHotChunk<3, 0, 20>(q, req, wb, exceptionWb, pre, wbMask, excMask, bankChanged[3], mmio, d);
    nextEntryHotChunk<4, 0, 20>(q, req, wb, exceptionWb, pre, wbMask, excMask, bankChanged[4], mmio, d);
    nextEntryHotChunk<5, 0, 20>(q, req, wb, exceptionWb, pre, wbMask, excMask, bankChanged[5], mmio, d);
    nextEntryHotChunk<6, 0, 20>(q, req, wb, exceptionWb, pre, wbMask, excMask, bankChanged[6], mmio, d);
    nextEntryHotChunk<7, 0, 20>(q, req, wb, exceptionWb, pre, wbMask, excMask, bankChanged[7], mmio, d);

    nextDeqGroupLane<0>(q, req, wb, exceptionWb, pre, wbMask, excMask, bankChanged[0], mmio, d);
    nextDeqGroupLane<1>(q, req, wb, exceptionWb, pre, wbMask, excMask, bankChanged[1], mmio, d);
    nextDeqGroupLane<2>(q, req, wb, exceptionWb, pre, wbMask, excMask, bankChanged[2], mmio, d);
    nextDeqGroupLane<3>(q, req, wb, exceptionWb, pre, wbMask, excMask, bankChanged[3], mmio, d);
    nextDeqGroupLane<4>(q, req, wb, exceptionWb, pre, wbMask, excMask, bankChanged[4], mmio, d);
    nextDeqGroupLane<5>(q, req, wb, exceptionWb, pre, wbMask, excMask, bankChanged[5], mmio, d);
    nextDeqGroupLane<6>(q, req, wb, exceptionWb, pre, wbMask, excMask, bankChanged[6], mmio, d);
    nextDeqGroupLane<7>(q, req, wb, exceptionWb, pre, wbMask, excMask, bankChanged[7], mmio, d);
    // <<< END OF YOUR NEXT STATE
  }
  static inline uint8_t extra_io_exception_bits_isForVSnonLeafPTE(const In& in) {
    return in.io_readGPAMemData_isForVSnonLeafPTE & 1u;
  }
  In in; Out out; Q q, d; Tmp t;
  void cycle() {
    t = Tmp{}; ph_state(q, t, out);
    ph_0(in, q, t, out);
    { llmcpp::DArrSync s_; d = q; }
    ph_next(in, q, t, d);
  }
  void seq() { llmcpp::DArrSync s_; q = d; }
};
static_assert(std::is_same_v<Rob::In, Rob_In> && std::is_same_v<Rob::Out, Rob_Out> && Rob::kFrameV3, "Rob: the generated frame was changed");
