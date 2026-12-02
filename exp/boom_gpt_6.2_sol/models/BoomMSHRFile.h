// BoomMSHRFile model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module BoomMSHRFile, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/BoomMSHRFile_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/BoomMSHRFile_ports.h"
#include "chisel_util.h"
#include "fp_soft.h"
#include "boom_cfg.h"
#include "boom_consts.h"
#include "boom_types.h"
#include "gen/BoomMSHRFile_io.h"
struct BoomMSHRFile {
  using In = BoomMSHRFile_In; using Out = BoomMSHRFile_Out; using Care = BoomMSHRFile_Care; using Out_S = BoomMSHRFile_Out_S;
  using In_0 = BoomMSHRFile_In_0; using Out_0 = BoomMSHRFile_Out_0;
  using In_1 = BoomMSHRFile_In_1; using Out_1 = BoomMSHRFile_Out_1;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
    static constexpr unsigned nMSHRs = boom_cfg::kNMSHRs;
    static constexpr unsigned nIOMSHRs = 1;
    static constexpr unsigned nRPQ = 16, nSDQ = 17, nResp = 4;
    static constexpr unsigned blockBytes = 64, rowBytes = boom_cfg::kRowBits / 8;
    static constexpr unsigned cacheDataBeats = blockBytes / rowBytes;
    static constexpr unsigned blockOffBits = chisel::log2ceil(blockBytes);
    static constexpr unsigned untagBits = blockOffBits + chisel::log2ceil(boom_cfg::kNSets);
    enum State : uint8_t {
      s_invalid, s_refill_req, s_refill_resp, s_drain_rpq_loads, s_meta_read,
      s_meta_resp_1, s_meta_resp_2, s_meta_clear, s_wb_meta_read, s_wb_req,
      s_wb_resp, s_commit_line, s_drain_rpq, s_meta_write_req, s_mem_finish_1,
      s_mem_finish_2, s_prefetched, s_prefetch
    };
    enum IOState : uint8_t { s_idle, s_mem_access, s_mem_ack, s_resp };
    struct Replay {
      boom::MicroOp uop;
      uint8_t offset{}, sdq_id{};
      bool is_hella{};
    };
    struct Resp {
      uint64_t data{};
      uint16_t br_mask{};
      uint8_t ldq_idx{}, stq_idx{};
      bool is_hella{}, is_amo{}, uses_ldq{}, uses_stq{};
    };
    template<unsigned N> struct Queue {
      unsigned enq_ptr{}, deq_ptr{};
      boom_cfg::uint_for_t<N> valids{};
      bool maybe_full{};
    };
    struct MSHR {
      Queue<nRPQ> rpq;
      uint64_t addr{};
      uint32_t old_tag{};
      uint8_t way_en{}, mem_cmd{}, old_coh{}, new_coh{};
      State state{};
      uint8_t meta_hazard{}, grantack_sink{}, refill_ctr{};
      uint16_t grant_beats_left{};
      bool grantack_valid{}, grant_had_data{}, commit_line{}, finish_to_prefetch{};
    };
    struct IOMSHR {
      uint64_t addr{}, data{}, grant_word{};
      Resp resp;
      IOState state{};
      uint8_t mem_cmd{}, mem_size{};
      bool mem_signed{};
    };
    llmcpp::DArr<MSHR, nMSHRs> mshrs;
    IOMSHR mmio;
    Queue<nResp> respq;
    llmcpp::DArr<Replay, nMSHRs * nRPQ> rpq_ram;
    llmcpp::DArr<Resp, nResp> respq_ram;
    llmcpp::DArr<uint64_t, nSDQ> sdq;
    llmcpp::DArr<uint64_t, nMSHRs * cacheDataBeats> lb;
    boom_cfg::uint_for_t<nSDQ> sdq_val{};
    unsigned mshr_head{}, mshr_alloc_idx{};
    unsigned acquire_owner{}, acquire_beats_left{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
    unsigned pri_mask{}, idx_matches{}, sec_mask{};
    bool cacheable{}, tag_match{}, req_ready{};
    unsigned sdq_alloc_id{};
    unsigned acquire{}, finish{}, meta_write{}, wb_req{}, meta_read{}, replay{}, lb_read{}, refill{};
    bool acquire_valid{}, finish_valid{}, meta_write_valid{}, wb_req_valid{}, meta_read_valid{}, replay_valid{};
    unsigned rpq_deq_valid{}, drain_loads{};
    unsigned lb_read_valid{}, lb_read_ready{};
    uint64_t lb_read_data{};
    bool lb_write{}, grant_ready{}, refill_valid{};
    unsigned lb_write_addr{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // mshrs.scala: BoomMSHR, BoomIOMSHR and BoomMSHRFile, including their queues.
    // State selects registered payloads; ph_0 matches addresses and checks branch kills;
    // ph_1 resolves grant/refill and request handshakes; ph_next clocks the subtree.
    // Cache defaults not exported by boom_cfg.h come from HellaCache.scala:37–40.
    static constexpr unsigned nMSHRs = Q::nMSHRs, nIOMSHRs = Q::nIOMSHRs;
    static constexpr unsigned nRPQ = Q::nRPQ, nSDQ = Q::nSDQ, nResp = Q::nResp;
    static constexpr unsigned rowBytes = Q::rowBytes, blockBytes = Q::blockBytes;
    static constexpr unsigned cacheDataBeats = Q::cacheDataBeats;
    static constexpr unsigned untagBits = Q::untagBits, blockOffBits = Q::blockOffBits;
    static constexpr unsigned ioSource = nMSHRs + 1;
    static constexpr unsigned nAcquire = nMSHRs + nIOMSHRs;

    // mshrs.scala:111 Address fields and Rocket ClientMetadata permissions.
    enum MemCmd : uint8_t {
      M_XRD = 0, M_XWR = 1, M_PFR = 2, M_PFW = 3, M_XA_SWAP = 4,
      M_XLR = 6, M_XSC = 7, M_XA_ADD = 8, M_XA_XOR = 9, M_XA_OR = 10,
      M_XA_AND = 11, M_XA_MIN = 12, M_XA_MAX = 13, M_XA_MINU = 14,
      M_XA_MAXU = 15, M_HLVX = 16, M_PWR = 17
    };
    enum Coh : uint8_t { Invalid, Branch, Trunk, Dirty };
    LLMCPP_HELPER bool is_amo(unsigned cmd) { return cmd == M_XA_SWAP || (cmd >= M_XA_ADD && cmd <= M_XA_MAXU); }
    LLMCPP_HELPER bool is_write(unsigned cmd) { return cmd == M_XWR || cmd == M_PWR || cmd == M_XSC || is_amo(cmd); }
    LLMCPP_HELPER bool is_read(unsigned cmd) { return cmd == M_XRD || cmd == M_HLVX || cmd == M_XLR || cmd == M_XSC || is_amo(cmd); }
    LLMCPP_HELPER bool write_intent(unsigned cmd) { return is_write(cmd) || cmd == M_XLR || cmd == M_PFW; }
    LLMCPP_HELPER unsigned idx(uint64_t addr) { return (addr >> blockOffBits) & (boom_cfg::kNSets - 1); }
    LLMCPP_HELPER unsigned tag(uint64_t addr) { return (addr >> untagBits) & chisel::low_mask(32 - untagBits); }
    LLMCPP_HELPER uint64_t block_addr(uint64_t addr) { return addr & ~chisel::low_mask(blockOffBits); }
    LLMCPP_HELPER bool on_hit(unsigned coh, unsigned cmd) { return coh >= (write_intent(cmd) ? Trunk : Branch); }
    LLMCPP_HELPER unsigned hit_coh(unsigned coh, unsigned cmd) { return is_write(cmd) ? unsigned{Dirty} : coh; }
    LLMCPP_HELPER unsigned grow_param(unsigned coh, unsigned cmd) {
      if (is_write(cmd)) return coh == Invalid ? 1 : coh == Branch ? 2 : coh == Trunk ? 2 : 3;
      if (write_intent(cmd)) return coh == Invalid ? 1 : coh == Branch ? 2 : coh;
      return coh;
    }
    LLMCPP_HELPER unsigned grant_coh(unsigned cmd, unsigned param) {
      return param == 0 ? (is_write(cmd) ? Dirty : Trunk) : param == 1 && !write_intent(cmd) ? Branch : Invalid;
    }
    LLMCPP_HELPER unsigned beats_after_first(unsigned size) {
      const unsigned bytes = 1u << size;
      return bytes > rowBytes ? ((bytes / rowBytes) - 1) & chisel::low_mask(9) : 0;
    }
    LLMCPP_HELPER uint64_t load_data(uint64_t word, unsigned size, bool sign, uint64_t addr) {
      const unsigned bytes = 1u << size;
      const unsigned offset = (addr & (rowBytes - 1)) & ~(bytes - 1);
      const uint64_t value = (word >> (offset * 8)) & chisel::low_mask(bytes * 8);
      return sign && chisel::bit(value, bytes * 8 - 1) ? value | ~chisel::low_mask(bytes * 8) : value;
    }

    // util.scala:448 BranchKillableQueue (flow=false). A killed slot stays in
    // the pointer interval until it reaches the head and is skipped.
    LLMCPP_HELPER unsigned br_mask(const Q::Replay& entry) { return entry.uop.br_mask; }
    LLMCPP_HELPER unsigned br_mask(const Q::Resp& entry) { return entry.br_mask; }
    LLMCPP_HELPER bool uses_ldq(const Q::Replay& entry) { return entry.uop.uses_ldq; }
    LLMCPP_HELPER bool uses_ldq(const Q::Resp& entry) { return entry.uses_ldq; }
    LLMCPP_HELPER void resolve(Q::Replay& entry, unsigned mask) { entry.uop.br_mask &= ~mask; }
    LLMCPP_HELPER void resolve(Q::Resp& entry, unsigned mask) { entry.br_mask &= ~mask; }
    template<unsigned N> LLMCPP_HELPER bool empty(const Q::Queue<N>& queue) {
      return queue.enq_ptr == queue.deq_ptr && !queue.maybe_full;
    }
    template<unsigned N> LLMCPP_HELPER bool enq_ready(const Q::Queue<N>& queue) {
      return queue.enq_ptr != queue.deq_ptr || !queue.maybe_full;
    }
    template<class Entry> LLMCPP_HELPER bool killed(const In_0& in, const Entry& entry) {
      return (br_mask(entry) & in.io_brupdate_b1_mispredict_mask) || (in.io_exception && uses_ldq(entry));
    }
    template<unsigned N, class Entry> LLMCPP_HELPER bool deq_valid(const In_0& in, const Q::Queue<N>& queue, const Entry& entry) {
      return !empty(queue) && chisel::bit(queue.valids, queue.deq_ptr) && !killed(in, entry);
    }
    template<unsigned N, class Entry, int M, class Fill>
    LLMCPP_HELPER void queue_next(const In& in, const Q::Queue<N>& queue, Q::Queue<N>& next,
                                  const llmcpp::DArr<Entry, M>& ram, llmcpp::DArr<Entry, M>& next_ram,
                                  unsigned base, bool enq, bool ready, Fill fill) {
      const bool deq = !empty(queue) && (ready || !chisel::bit(queue.valids, queue.deq_ptr));
      unsigned valids = queue.valids;
      const unsigned resolved = in.io_brupdate_b1_resolve_mask;
      if (resolved || in.io_brupdate_b1_mispredict_mask || in.io_exception) {
        chisel::for_each_set(queue.valids, [&](unsigned slot) {
          const auto& entry = ram[base + slot];
          if (killed(in, entry)) valids &= ~chisel::onehot(slot);
          if (br_mask(entry) & resolved) resolve(next_ram.at(base + slot), resolved);
        });
      }
      if (enq) {
        auto& entry = next_ram.at(base + queue.enq_ptr);
        fill(entry);
        resolve(entry, resolved);
        valids |= chisel::onehot(queue.enq_ptr);
        next.enq_ptr = (queue.enq_ptr + 1) % N;
      }
      if (deq) {
        valids &= ~chisel::onehot(queue.deq_ptr);
        next.deq_ptr = (queue.deq_ptr + 1) % N;
      }
      next.valids = valids;
      if (enq != deq) next.maybe_full = enq;
      if (in.reset) next = {};
    }
    LLMCPP_HELPER const Q::Replay& rpq_head(const Q& q, unsigned id) {
      return q.rpq_ram[id * nRPQ + q.mshrs[id].rpq.deq_ptr];
    }

    // mshrs.scala:403 Uncached requests select Get, full Put, or a TL atomic.
    LLMCPP_HELPER void mmio_access(const Q::IOMSHR& mmio, Out_S& out) {
      const unsigned cmd = mmio.mem_cmd;
      const bool amo = is_amo(cmd);
      const bool logical = cmd == M_XA_SWAP || (cmd >= M_XA_XOR && cmd <= M_XA_AND);
      constexpr unsigned atomic_param[] = {0, 0, 0, 0, 3, 0, 0, 0, 4, 0, 1, 2, 0, 1, 2, 3};
      const unsigned bytes = 1u << mmio.mem_size;
      out.io_mem_acquire_bits_opcode = amo ? (logical ? 3 : 2) : is_read(cmd) ? 4 : 0;
      out.io_mem_acquire_bits_param = amo ? atomic_param[cmd] : 0;
      out.io_mem_acquire_bits_size = mmio.mem_size;
      out.io_mem_acquire_bits_source = ioSource;
      out.io_mem_acquire_bits_address = mmio.addr & chisel::low_mask(32);
      out.io_mem_acquire_bits_mask = chisel::low_mask(bytes) << ((mmio.addr & (rowBytes - 1)) & ~(bytes - 1));
      out.io_mem_acquire_bits_data = amo || !is_read(cmd) ? mmio.data : 0;
    }

    // mshrs.scala:602 Match a live slot by set before comparing tag and way.
    LLMCPP_HELPER void match_request(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
      const uint64_t addr = in.io_req_0_bits_addr;
      // The manager address decoder permits DRAM and the cacheable on-chip region.
      t.cacheable = chisel::bit(addr, 31) || (((addr >> 26) & 3) == 2 && !chisel::bit(addr, 16));
      bool way_match = false;
      out.io_probe_rdy = true;
      for (unsigned id = 0; id < nMSHRs; ++id) {
        const auto& m = q.mshrs[id];
        if (m.state == Q::s_invalid || idx(m.addr) != idx(addr)) continue;
        t.idx_matches |= chisel::onehot(id);
        t.tag_match |= (m.addr >> untagBits) == (addr >> untagBits);
        way_match |= m.state != Q::s_prefetch && m.way_en == in.io_req_0_bits_way_en;
        const bool probe_rdy = !m.meta_hazard && (m.state <= Q::s_drain_rpq_loads ||
                                                  (m.state == Q::s_meta_read && m.grantack_valid));
        if (in.io_req_is_probe_0 && !probe_rdy) out.io_probe_rdy = false;
        const bool second_acquire = write_intent(in.io_req_0_bits_uop_mem_cmd) && !write_intent(m.mem_cmd);
        if (!second_acquire && !in.io_req_is_probe_0 && m.state != Q::s_meta_write_req &&
            m.state != Q::s_mem_finish_1 && m.state != Q::s_mem_finish_2 && enq_ready(m.rpq))
          t.sec_mask |= chisel::onehot(id);
      }
      out.io_secondary_miss_0 = way_match && !t.tag_match;
      out.io_block_hit_0 = t.tag_match;
    }

    // mshrs.scala:191 A primary miss snapshots the line and eviction metadata.
    LLMCPP_HELPER void handle_pri_req(const In& in, Q::MSHR& next) {
      next.addr = in.io_req_0_bits_addr;
      next.way_en = in.io_req_0_bits_way_en;
      next.mem_cmd = in.io_req_0_bits_uop_mem_cmd;
      next.old_tag = in.io_req_0_bits_old_meta_tag;
      next.old_coh = in.io_req_0_bits_old_meta_coh_state;
      next.grantack_valid = false;
      next.refill_ctr = 0;
      const unsigned coh = in.io_req_0_bits_tag_match ? next.old_coh : unsigned{Invalid};
      const bool hit = in.io_req_0_bits_tag_match && on_hit(coh, next.mem_cmd);
      next.new_coh = hit ? hit_coh(coh, next.mem_cmd) : coh;
      next.state = hit ? Q::s_drain_rpq : Q::s_refill_req;
    }

    // mshrs.scala:215 Cached miss/refill, metadata and replay sequencing.
    LLMCPP_HELPER void mshr_next(const In& in, const Q& q, const Tmp& t, D& d, unsigned id,
                                 bool primary, bool secondary, bool resp_ready) {
      const auto& m = q.mshrs[id];
      if (m.state == Q::s_invalid && !primary && !m.meta_hazard && !m.grant_had_data && empty(m.rpq) && !in.reset) return;
      auto& next = d.mshrs.at(id);
      const unsigned cmd = in.io_req_0_bits_uop_mem_cmd;
      const bool enq_valid = (primary || secondary) && cmd != M_PFR && cmd != M_PFW;
      const bool enq = enq_valid && enq_ready(m.rpq);
      const bool replay_ready = in.io_replay_ready && id <= t.replay;
      const bool drain_load = chisel::bit(t.drain_loads, id);
      const bool deq_ready = (m.state == Q::s_drain_rpq && replay_ready) ||
        (m.state == Q::s_drain_rpq_loads && resp_ready && chisel::bit(t.lb_read_ready, id) && drain_load);
      const bool valid = chisel::bit(t.rpq_deq_valid, id);
      const bool meta_write_fire = t.meta_write_valid && t.meta_write == id && in.io_meta_write_ready;
      if (meta_write_fire) next.meta_hazard = 1;
      else if (m.meta_hazard) next.meta_hazard = (m.meta_hazard + 1) & 3;
      if (secondary) {
        if (is_write(cmd)) next.mem_cmd = cmd;
        if (on_hit(m.new_coh, m.mem_cmd) && on_hit(m.new_coh, cmd))
          next.new_coh = hit_coh(m.new_coh, is_write(cmd) ? cmd : m.mem_cmd);
      }
      switch (m.state) {
        case Q::s_invalid:
          next.grant_had_data = false;
          if (primary) handle_pri_req(in, next);
          break;
        case Q::s_refill_req:
          if (t.acquire_valid && t.acquire == id && in.io_mem_acquire_ready) next.state = Q::s_refill_resp;
          break;
        case Q::s_refill_resp:
          if (t.grant_ready && in.io_mem_grant_valid && in.io_mem_grant_bits_source == id) {
            const unsigned opcode = in.io_mem_grant_bits_opcode;
            const bool data = chisel::bit(opcode, 0);
            const unsigned beats1 = data ? beats_after_first(in.io_mem_grant_bits_size) : 0;
            next.grant_beats_left = m.grant_beats_left ? m.grant_beats_left - 1 : beats1;
            next.grant_had_data = data;
            if (m.grant_beats_left == 1 || !beats1) {
              next.grantack_valid = (opcode & 6) == 4;
              next.grantack_sink = in.io_mem_grant_bits_sink;
              next.state = m.grant_had_data ? Q::s_drain_rpq_loads : Q::s_drain_rpq;
              next.commit_line = false;
              next.new_coh = grant_coh(m.mem_cmd, in.io_mem_grant_bits_param);
            }
          }
          break;
        case Q::s_drain_rpq_loads:
          if (valid && deq_ready) next.commit_line = true;
          else if (empty(m.rpq) && !m.commit_line) {
            if (!enq) {
              next.state = Q::s_mem_finish_1;
              next.finish_to_prefetch = boom_cfg::kEnablePrefetching;
            }
          } else if (empty(m.rpq) || (valid && !drain_load)) next.state = Q::s_meta_read;
          break;
        case Q::s_meta_read:
          if (t.meta_read_valid && t.meta_read == id && in.io_meta_read_ready) next.state = Q::s_meta_resp_1;
          break;
        case Q::s_meta_resp_1:
          next.state = Q::s_meta_resp_2;
          break;
        case Q::s_meta_resp_2:
          next.state = !in.io_meta_resp_valid ? Q::s_meta_read :
            in.io_meta_resp_bits_coh_state == Dirty ? Q::s_meta_clear : Q::s_commit_line;
          break;
        case Q::s_meta_clear:
          if (meta_write_fire) next.state = Q::s_wb_req;
          break;
        case Q::s_wb_req:
          if (t.wb_req_valid && t.wb_req == id && in.io_wb_req_ready) next.state = Q::s_wb_resp;
          break;
        case Q::s_wb_resp:
          if (in.io_wb_resp) next.state = Q::s_commit_line;
          break;
        case Q::s_commit_line:
          if (t.refill_valid && t.refill == id && in.io_refill_ready) {
            next.refill_ctr = (m.refill_ctr + 1) % cacheDataBeats;
            if (m.refill_ctr == cacheDataBeats - 1) next.state = Q::s_drain_rpq;
          }
          break;
        case Q::s_drain_rpq:
          if (valid && deq_ready && is_write(rpq_head(q, id).uop.mem_cmd)) next.new_coh = Dirty;
          if (empty(m.rpq) && !enq_valid) next.state = Q::s_meta_write_req;
          break;
        case Q::s_meta_write_req:
          if (meta_write_fire) {
            next.state = Q::s_mem_finish_1;
            next.finish_to_prefetch = false;
          }
          break;
        case Q::s_mem_finish_1:
          if (!m.grantack_valid || (t.finish_valid && t.finish == id && in.io_mem_finish_ready)) {
            next.grantack_valid = false;
            next.state = Q::s_mem_finish_2;
          }
          break;
        case Q::s_mem_finish_2:
          next.state = m.finish_to_prefetch ? Q::s_prefetch : Q::s_invalid;
          break;
        case Q::s_prefetch: {
          const bool idx_match = chisel::bit(t.idx_matches, id);
          const bool clear = (in.io_clear_all && !in.io_req_0_valid) ||
            (idx_match && ((in.io_req_0_valid && t.cacheable && !t.tag_match) || in.io_req_is_probe_0));
          const bool sec_val = in.io_req_0_valid && t.cacheable && t.tag_match && idx_match && q.sdq_val != chisel::low_mask(nSDQ);
          if (clear || (sec_val && !secondary)) next.state = Q::s_invalid;
          else if (secondary) {
            const bool hit = on_hit(m.new_coh, cmd);
            next.new_coh = hit ? hit_coh(m.new_coh, cmd) : unsigned{Invalid};
            next.state = hit ? Q::s_meta_read : Q::s_refill_req;
          } else if (primary) {
            next.grant_had_data = false;
            handle_pri_req(in, next);
          }
          break;
        }
        default: break;
      }
      queue_next(in, m.rpq, next.rpq, q.rpq_ram, d.rpq_ram, id * nRPQ, enq, deq_ready, [&](Q::Replay& entry) {
        BoomMSHRFile_io::load_io_req_0_bits_uop(in, entry.uop);
        entry.offset = in.io_req_0_bits_addr & chisel::low_mask(blockOffBits);
        entry.is_hella = in.io_req_0_bits_is_hella;
        entry.sdq_id = t.sdq_alloc_id;
      });
      if (in.reset) {
        next.state = Q::s_invalid;
        next.new_coh = Invalid;
        next.meta_hazard = 0;
        next.grant_beats_left = 0;
      }
    }

    // mshrs.scala:467 MMIO accepts one uncached transaction at a time.
    LLMCPP_HELPER void mmio_next(const In& in, const Q& q, const Tmp& t, D& d, bool resp_ready) {
      const auto& mmio = q.mmio;
      auto& next = d.mmio;
      switch (mmio.state) {
        case Q::s_idle:
          if (in.io_req_0_valid && !t.cacheable) {
            next.addr = in.io_req_0_bits_addr;
            next.data = in.io_req_0_bits_data;
            next.mem_cmd = in.io_req_0_bits_uop_mem_cmd;
            next.mem_size = in.io_req_0_bits_uop_mem_size;
            next.mem_signed = in.io_req_0_bits_uop_mem_signed;
            next.resp.br_mask = in.io_req_0_bits_uop_br_mask;
            next.resp.ldq_idx = in.io_req_0_bits_uop_ldq_idx;
            next.resp.stq_idx = in.io_req_0_bits_uop_stq_idx;
            next.resp.uses_ldq = in.io_req_0_bits_uop_uses_ldq;
            next.resp.uses_stq = in.io_req_0_bits_uop_uses_stq;
            next.resp.is_amo = in.io_req_0_bits_uop_is_amo;
            next.resp.is_hella = in.io_req_0_bits_is_hella;
            next.state = Q::s_mem_access;
          }
          break;
        case Q::s_mem_access:
          if (t.acquire_valid && t.acquire == nMSHRs && in.io_mem_acquire_ready) next.state = Q::s_mem_ack;
          break;
        case Q::s_mem_ack:
          if (in.io_mem_grant_valid && in.io_mem_grant_bits_source == ioSource) {
            if (is_read(mmio.mem_cmd)) next.grant_word = in.io_mem_grant_bits_data;
            next.state = Q::s_resp;
          }
          break;
        case Q::s_resp:
          if (!is_read(mmio.mem_cmd) || resp_ready) next.state = Q::s_idle;
          break;
      }
      if (in.reset) next.state = Q::s_idle;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 29 outputs:
    //   io_fence_rdy io_mem_acquire_bits_address io_mem_acquire_bits_data io_mem_acquire_bits_mask
    //   io_mem_acquire_bits_opcode io_mem_acquire_bits_param io_mem_acquire_bits_size io_mem_acquire_bits_source
    //   io_mem_acquire_valid io_mem_finish_bits_sink io_mem_finish_valid io_meta_write_bits_data_coh_state
    //   io_meta_write_bits_data_tag io_meta_write_bits_idx io_meta_write_bits_way_en io_meta_write_valid
    //   io_resp_bits_data io_resp_bits_is_hella io_resp_bits_uop_is_amo io_resp_bits_uop_ldq_idx
    //   io_resp_bits_uop_stq_idx io_resp_bits_uop_uses_ldq io_resp_bits_uop_uses_stq io_wb_req_bits_idx
    //   io_wb_req_bits_param io_wb_req_bits_tag io_wb_req_bits_voluntary io_wb_req_bits_way_en io_wb_req_valid
    unsigned acquire_valid = 0, finish_valid = 0, meta_write_valid = 0, wb_valid = 0;
    for (unsigned id = 0; id < nMSHRs; ++id) {
      const auto& m = q.mshrs[id];
      const unsigned slot = chisel::onehot(id);
      if (m.state == Q::s_invalid || m.state == Q::s_prefetch) t.pri_mask |= slot;
      if (m.state == Q::s_refill_req) acquire_valid |= slot;
      if (m.state == Q::s_mem_finish_1 && m.grantack_valid) finish_valid |= slot;
      if (m.state == Q::s_meta_clear || m.state == Q::s_meta_write_req) meta_write_valid |= slot;
      if (m.state == Q::s_wb_req) wb_valid |= slot;
    }
    out.io_fence_rdy = t.pri_mask == chisel::low_mask(nMSHRs) && q.mmio.state == Q::s_idle;
    if (q.mmio.state == Q::s_mem_access) acquire_valid |= chisel::onehot(nMSHRs);
    t.acquire = q.acquire_beats_left ? q.acquire_owner : chisel::PriorityEncoder<nAcquire>(acquire_valid);
    out.io_mem_acquire_valid = t.acquire_valid = chisel::bit(acquire_valid, t.acquire);
    if (t.acquire == nMSHRs && (t.acquire_valid || q.acquire_beats_left)) {
      mmio_access(q.mmio, out);
    } else if (t.acquire_valid) {
      const auto& m = q.mshrs[t.acquire];
      out.io_mem_acquire_bits_opcode = 6;
      out.io_mem_acquire_bits_param = grow_param(m.new_coh, m.mem_cmd);
      out.io_mem_acquire_bits_size = blockOffBits;
      out.io_mem_acquire_bits_source = t.acquire;
      out.io_mem_acquire_bits_address = block_addr(m.addr) & chisel::low_mask(32);
      out.io_mem_acquire_bits_mask = chisel::low_mask(rowBytes);
      out.io_mem_acquire_bits_data = 0;
    } else {
      out.io_mem_acquire_bits_opcode = 0;
      out.io_mem_acquire_bits_param = 0;
      out.io_mem_acquire_bits_size = 0;
      out.io_mem_acquire_bits_source = 0;
      out.io_mem_acquire_bits_address = 0;
      out.io_mem_acquire_bits_mask = 0;
      out.io_mem_acquire_bits_data = 0;
    }
    t.finish = chisel::PriorityEncoder<nMSHRs>(finish_valid);
    out.io_mem_finish_valid = t.finish_valid = finish_valid != 0;
    out.io_mem_finish_bits_sink = t.finish_valid ? q.mshrs[t.finish].grantack_sink : 0;

    // Chisel arbiters select the last input's payload even with no valid inputs.
    t.meta_write = chisel::PriorityEncoder<nMSHRs>(meta_write_valid);
    const auto& meta = q.mshrs[t.meta_write];
    out.io_meta_write_valid = t.meta_write_valid = meta_write_valid != 0;
    out.io_meta_write_bits_idx = idx(meta.addr);
    out.io_meta_write_bits_way_en = meta.way_en;
    out.io_meta_write_bits_data_tag = tag(meta.addr);
    out.io_meta_write_bits_data_coh_state = meta.state == Q::s_meta_clear ? unsigned{Invalid} : meta.new_coh;

    t.wb_req = chisel::PriorityEncoder<nMSHRs>(wb_valid);
    const auto& wb = q.mshrs[t.wb_req];
    out.io_wb_req_valid = t.wb_req_valid = wb_valid != 0;
    out.io_wb_req_bits_idx = idx(wb.addr);
    out.io_wb_req_bits_param = wb.old_coh >= Trunk ? 1 : wb.old_coh == Branch ? 2 : 5;
    out.io_wb_req_bits_tag = wb.old_tag;
    out.io_wb_req_bits_way_en = wb.way_en;
    out.io_wb_req_bits_voluntary = true;

    const auto& resp = q.respq_ram[q.respq.deq_ptr];
    out.io_resp_bits_data = resp.data;
    out.io_resp_bits_is_hella = resp.is_hella;
    out.io_resp_bits_uop_is_amo = resp.is_amo;
    out.io_resp_bits_uop_ldq_idx = resp.ldq_idx;
    out.io_resp_bits_uop_stq_idx = resp.stq_idx;
    out.io_resp_bits_uop_uses_ldq = resp.uses_ldq;
    out.io_resp_bits_uop_uses_stq = resp.uses_stq;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_0(const In_0& in, const Q& q, Tmp& t, Out_0& out) {
    // >>> YOUR PHASE 0 OUTPUTS: write exactly these 93 outputs:
    //   io_block_hit_0 io_meta_read_bits_idx io_meta_read_bits_tag io_meta_read_bits_way_en io_meta_read_valid
    //   io_probe_rdy io_replay_bits_addr io_replay_bits_data io_replay_bits_is_hella io_replay_bits_uop_bp_debug_if
    //   io_replay_bits_uop_bp_xcpt_if io_replay_bits_uop_br_mask io_replay_bits_uop_br_tag
    //   io_replay_bits_uop_bypassable io_replay_bits_uop_csr_addr io_replay_bits_uop_ctrl_br_type
    //   io_replay_bits_uop_ctrl_csr_cmd io_replay_bits_uop_ctrl_fcn_dw io_replay_bits_uop_ctrl_imm_sel
    //   io_replay_bits_uop_ctrl_is_load io_replay_bits_uop_ctrl_is_sta io_replay_bits_uop_ctrl_is_std
    //   io_replay_bits_uop_ctrl_op1_sel io_replay_bits_uop_ctrl_op2_sel io_replay_bits_uop_ctrl_op_fcn
    //   io_replay_bits_uop_debug_fsrc io_replay_bits_uop_debug_inst io_replay_bits_uop_debug_pc
    //   io_replay_bits_uop_debug_tsrc io_replay_bits_uop_dst_rtype io_replay_bits_uop_edge_inst
    //   io_replay_bits_uop_exc_cause io_replay_bits_uop_exception io_replay_bits_uop_flush_on_commit
    //   io_replay_bits_uop_fp_single io_replay_bits_uop_fp_val io_replay_bits_uop_frs3_en io_replay_bits_uop_ftq_idx
    //   io_replay_bits_uop_fu_code io_replay_bits_uop_imm_packed io_replay_bits_uop_inst io_replay_bits_uop_iq_type
    //   io_replay_bits_uop_is_amo io_replay_bits_uop_is_br io_replay_bits_uop_is_fence io_replay_bits_uop_is_fencei
    //   io_replay_bits_uop_is_jal io_replay_bits_uop_is_jalr io_replay_bits_uop_is_rvc io_replay_bits_uop_is_sfb
    //   io_replay_bits_uop_is_sys_pc2epc io_replay_bits_uop_is_unique io_replay_bits_uop_iw_p1_poisoned
    //   io_replay_bits_uop_iw_p2_poisoned io_replay_bits_uop_iw_state io_replay_bits_uop_ldq_idx
    //   io_replay_bits_uop_ldst io_replay_bits_uop_ldst_is_rs1 io_replay_bits_uop_ldst_val io_replay_bits_uop_lrs1
    //   io_replay_bits_uop_lrs1_rtype io_replay_bits_uop_lrs2 io_replay_bits_uop_lrs2_rtype io_replay_bits_uop_lrs3
    //   io_replay_bits_uop_mem_cmd io_replay_bits_uop_mem_signed io_replay_bits_uop_mem_size
    //   io_replay_bits_uop_pc_lob io_replay_bits_uop_pdst io_replay_bits_uop_ppred io_replay_bits_uop_ppred_busy
    //   io_replay_bits_uop_prs1 io_replay_bits_uop_prs1_busy io_replay_bits_uop_prs2 io_replay_bits_uop_prs2_busy
    //   io_replay_bits_uop_prs3 io_replay_bits_uop_prs3_busy io_replay_bits_uop_rob_idx io_replay_bits_uop_rxq_idx
    //   io_replay_bits_uop_stale_pdst io_replay_bits_uop_stq_idx io_replay_bits_uop_taken io_replay_bits_uop_uopc
    //   io_replay_bits_uop_uses_ldq io_replay_bits_uop_uses_stq io_replay_bits_uop_xcpt_ae_if
    //   io_replay_bits_uop_xcpt_ma_if io_replay_bits_uop_xcpt_pf_if io_replay_bits_way_en io_replay_valid
    //   io_resp_bits_uop_br_mask io_resp_valid io_secondary_miss_0
    //   inputs that become readable at this phase (108):
    //     io_brupdate_b1_mispredict_mask io_brupdate_b1_resolve_mask io_exception io_mem_acquire_ready
    //     io_mem_finish_ready io_mem_grant_bits_data io_mem_grant_bits_opcode io_mem_grant_bits_param
    //     io_mem_grant_bits_sink io_mem_grant_bits_size io_mem_grant_bits_source io_meta_resp_bits_coh_state
    //     io_meta_resp_valid io_meta_write_ready io_prober_state_bits io_prober_state_valid io_refill_ready
    //     io_replay_ready io_req_0_bits_addr io_req_0_bits_data io_req_0_bits_is_hella
    //     io_req_0_bits_old_meta_coh_state io_req_0_bits_old_meta_tag io_req_0_bits_tag_match
    //     io_req_0_bits_uop_bp_debug_if io_req_0_bits_uop_bp_xcpt_if io_req_0_bits_uop_br_mask
    //     io_req_0_bits_uop_br_tag io_req_0_bits_uop_bypassable io_req_0_bits_uop_csr_addr
    //     io_req_0_bits_uop_ctrl_br_type io_req_0_bits_uop_ctrl_csr_cmd io_req_0_bits_uop_ctrl_fcn_dw
    //     io_req_0_bits_uop_ctrl_imm_sel io_req_0_bits_uop_ctrl_is_load io_req_0_bits_uop_ctrl_is_sta
    //     io_req_0_bits_uop_ctrl_is_std io_req_0_bits_uop_ctrl_op1_sel io_req_0_bits_uop_ctrl_op2_sel
    //     io_req_0_bits_uop_ctrl_op_fcn io_req_0_bits_uop_debug_fsrc io_req_0_bits_uop_debug_inst
    //     io_req_0_bits_uop_debug_pc io_req_0_bits_uop_debug_tsrc io_req_0_bits_uop_dst_rtype
    //     io_req_0_bits_uop_edge_inst io_req_0_bits_uop_exc_cause io_req_0_bits_uop_exception
    //     io_req_0_bits_uop_flush_on_commit io_req_0_bits_uop_fp_single io_req_0_bits_uop_fp_val
    //     io_req_0_bits_uop_frs3_en io_req_0_bits_uop_ftq_idx io_req_0_bits_uop_fu_code io_req_0_bits_uop_imm_packed
    //     io_req_0_bits_uop_inst io_req_0_bits_uop_iq_type io_req_0_bits_uop_is_amo io_req_0_bits_uop_is_br
    //     io_req_0_bits_uop_is_fence io_req_0_bits_uop_is_fencei io_req_0_bits_uop_is_jal io_req_0_bits_uop_is_jalr
    //     io_req_0_bits_uop_is_rvc io_req_0_bits_uop_is_sfb io_req_0_bits_uop_is_sys_pc2epc
    //     io_req_0_bits_uop_is_unique io_req_0_bits_uop_iw_p1_poisoned io_req_0_bits_uop_iw_p2_poisoned
    //     io_req_0_bits_uop_iw_state io_req_0_bits_uop_ldq_idx io_req_0_bits_uop_ldst io_req_0_bits_uop_ldst_is_rs1
    //     io_req_0_bits_uop_ldst_val io_req_0_bits_uop_lrs1 io_req_0_bits_uop_lrs1_rtype io_req_0_bits_uop_lrs2
    //     io_req_0_bits_uop_lrs2_rtype io_req_0_bits_uop_lrs3 io_req_0_bits_uop_mem_cmd io_req_0_bits_uop_mem_signed
    //     io_req_0_bits_uop_mem_size io_req_0_bits_uop_pc_lob io_req_0_bits_uop_pdst io_req_0_bits_uop_ppred
    //     io_req_0_bits_uop_ppred_busy io_req_0_bits_uop_prs1 io_req_0_bits_uop_prs1_busy io_req_0_bits_uop_prs2
    //     io_req_0_bits_uop_prs2_busy io_req_0_bits_uop_prs3 io_req_0_bits_uop_prs3_busy io_req_0_bits_uop_rob_idx
    //     io_req_0_bits_uop_rxq_idx io_req_0_bits_uop_stale_pdst io_req_0_bits_uop_stq_idx io_req_0_bits_uop_taken
    //     io_req_0_bits_uop_uopc io_req_0_bits_uop_uses_ldq io_req_0_bits_uop_uses_stq io_req_0_bits_uop_xcpt_ae_if
    //     io_req_0_bits_uop_xcpt_ma_if io_req_0_bits_uop_xcpt_pf_if io_req_0_bits_way_en io_req_is_probe_0
    //     io_wb_req_ready io_wb_resp reset
    match_request(in, q, t, out);
    unsigned meta_read_valid = 0, replay_valid = 0;
    for (unsigned id = 0; id < nMSHRs; ++id) {
      const auto& m = q.mshrs[id];
      const auto& head = rpq_head(q, id);
      const unsigned slot = chisel::onehot(id);
      const bool valid = deq_valid(in, m.rpq, head);
      if (valid) t.rpq_deq_valid |= slot;
      if (m.state == Q::s_meta_read && (!in.io_prober_state_valid || !m.grantack_valid ||
                                       idx(in.io_prober_state_bits) != idx(m.addr))) meta_read_valid |= slot;
      if (m.state == Q::s_drain_rpq && valid) replay_valid |= slot;
      if (m.state == Q::s_drain_rpq_loads && (head.uop.mem_cmd == M_XRD || head.uop.mem_cmd == M_HLVX)) {
        t.drain_loads |= slot;
        if (valid) t.lb_read_valid |= slot;
      }
      if (m.state == Q::s_commit_line) t.lb_read_valid |= slot;
    }
    t.meta_read = chisel::PriorityEncoder<nMSHRs>(meta_read_valid);
    const auto& meta = q.mshrs[t.meta_read];
    out.io_meta_read_valid = t.meta_read_valid = meta_read_valid != 0;
    out.io_meta_read_bits_idx = idx(meta.addr);
    out.io_meta_read_bits_tag = tag(meta.addr);
    out.io_meta_read_bits_way_en = meta.way_en;

    t.replay = chisel::PriorityEncoder<nMSHRs>(replay_valid);
    const auto& head = rpq_head(q, t.replay);
    out.io_replay_valid = t.replay_valid = replay_valid != 0;
    out.io_replay_bits_addr = block_addr(q.mshrs[t.replay].addr) | head.offset;
    out.io_replay_bits_way_en = q.mshrs[t.replay].way_en;
    out.io_replay_bits_is_hella = head.is_hella;
    out.io_replay_bits_data = q.sdq[head.sdq_id];
    BoomMSHRFile_io::store_io_replay_bits_uop(out, head.uop);
    out.io_replay_bits_uop_br_mask &= ~in.io_brupdate_b1_resolve_mask;

    const auto& resp = q.respq_ram[q.respq.deq_ptr];
    out.io_resp_valid = deq_valid(in, q.respq, resp);
    out.io_resp_bits_uop_br_mask = resp.br_mask & ~in.io_brupdate_b1_resolve_mask;
    // <<< END OF YOUR PHASE 0 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_1(const In_1& in, const Q& q, Tmp& t, Out_1& out) {
    // >>> YOUR PHASE 1 OUTPUTS: write exactly these 6 outputs:
    //   io_mem_grant_ready io_refill_bits_addr io_refill_bits_data io_refill_bits_way_en io_refill_valid
    //   io_req_0_ready
    //   inputs that become readable at this phase (3):
    //     io_mem_grant_valid io_meta_read_ready io_req_0_valid
    const unsigned source = in.io_mem_grant_bits_source;
    const bool has_data = chisel::bit(in.io_mem_grant_bits_opcode, 0);
    t.grant_ready = source == ioSource || (source < nMSHRs && q.mshrs[source].state == Q::s_refill_resp);
    out.io_mem_grant_ready = t.grant_ready;
    // Only the addressed MSHR can write the line buffer, so it always wins.
    t.lb_write = source < nMSHRs && t.grant_ready && has_data && in.io_mem_grant_valid;
    if (t.lb_write) {
      const auto& m = q.mshrs[source];
      const unsigned beats1 = beats_after_first(in.io_mem_grant_bits_size);
      const unsigned offset = beats1 & ~(m.grant_beats_left - 1u) & (cacheDataBeats - 1);
      t.lb_write_addr = source * cacheDataBeats + offset;
    }
    t.lb_read = chisel::PriorityEncoder<nMSHRs>(t.lb_read_valid);
    if (!t.lb_write) {
      t.lb_read_ready = chisel::low_mask(t.lb_read + 1);
      if (t.lb_read_valid) {
        const auto& m = q.mshrs[t.lb_read];
        const unsigned offset = m.state == Q::s_commit_line ? m.refill_ctr : rpq_head(q, t.lb_read).offset / rowBytes;
        t.lb_read_data = q.lb[t.lb_read * cacheDataBeats + offset];
      }
    }
    const bool refill = !t.lb_write && t.lb_read_valid && q.mshrs[t.lb_read].state == Q::s_commit_line;
    t.refill = refill ? t.lb_read : nMSHRs - 1;
    const auto& m = q.mshrs[t.refill];
    out.io_refill_valid = t.refill_valid = refill;
    out.io_refill_bits_addr = idx(m.addr) * blockBytes + m.refill_ctr * rowBytes;
    out.io_refill_bits_data = t.lb_read_data;
    out.io_refill_bits_way_en = m.way_en;

    const unsigned sdq_free = ~q.sdq_val & chisel::low_mask(nSDQ);
    t.sdq_alloc_id = chisel::PriorityEncoder<nSDQ>(sdq_free);
    const bool pri_rdy = chisel::bit(t.pri_mask, q.mshr_alloc_idx);
    const bool sec_rdy = t.tag_match && t.sec_mask && in.io_req_0_valid;
    t.req_ready = t.cacheable ? sdq_free && (t.idx_matches ? sec_rdy : pri_rdy) : q.mmio.state == Q::s_idle;
    out.io_req_0_ready = t.req_ready;
    // <<< END OF YOUR PHASE 1 OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    // mshrs.scala:568 Store data is allocated on input fire and freed on replay.
    const bool accepted = in.io_req_0_valid && t.req_ready;
    const bool sdq_enq = accepted && t.cacheable && is_write(in.io_req_0_bits_uop_mem_cmd);
    if (sdq_enq) {
      d.sdq.at(t.sdq_alloc_id) = in.io_req_0_bits_data;
      d.sdq_val = q.sdq_val | chisel::onehot(t.sdq_alloc_id);
    }
    if (in.io_replay_ready && t.replay_valid) {
      const auto& head = rpq_head(q, t.replay);
      if (is_write(head.uop.mem_cmd)) d.sdq_val &= ~chisel::onehot(head.sdq_id);
    }
    if (t.lb_write) d.lb.at(t.lb_write_addr) = in.io_mem_grant_bits_data;

    // mshrs.scala:706 Age-priority allocation uses the previous cycle's ready mask.
    const unsigned from_head = t.pri_mask & ~chisel::low_mask(q.mshr_head);
    d.mshr_alloc_idx = chisel::PriorityEncoder<nMSHRs>(from_head ? from_head : t.pri_mask);
    const bool primary = accepted && t.cacheable && !t.idx_matches;
    if (primary) d.mshr_head = (q.mshr_head + 1) % nMSHRs;
    const unsigned secondary = accepted && t.cacheable && t.tag_match ? t.idx_matches & t.sec_mask : 0;

    // mshrs.scala:747 TileLink A locks the winner for a multibeat message.
    if (!q.acquire_beats_left) d.acquire_owner = t.acquire;
    if (t.acquire_valid && in.io_mem_acquire_ready) {
      if (q.acquire_beats_left) d.acquire_beats_left = q.acquire_beats_left - 1;
      else if (t.acquire == nMSHRs && (!is_read(q.mmio.mem_cmd) || is_amo(q.mmio.mem_cmd)))
        d.acquire_beats_left = beats_after_first(q.mmio.mem_size);
    }

    // mshrs.scala:750 The line-buffer reader can supply one load response.
    const unsigned loads = t.drain_loads & t.lb_read_valid & t.lb_read_ready;
    const bool load_response = loads != 0;
    const bool mmio_response = q.mmio.state == Q::s_resp && is_read(q.mmio.mem_cmd);
    const unsigned cached_winner = chisel::PriorityEncoder<nMSHRs>(loads);
    const bool resp_ready = enq_ready(q.respq);
    for (unsigned id = 0; id < nMSHRs; ++id) {
      mshr_next(in, q, t, d, id, primary && id == q.mshr_alloc_idx, chisel::bit(secondary, id),
                resp_ready && (!load_response || id <= cached_winner));
    }
    mmio_next(in, q, t, d, resp_ready && !load_response);
    queue_next(in, q.respq, d.respq, q.respq_ram, d.respq_ram, 0,
               resp_ready && (load_response || mmio_response), in.io_resp_ready, [&](Q::Resp& entry) {
      if (load_response) {
        const auto& head = rpq_head(q, cached_winner);
        const auto& uop = head.uop;
        entry.data = load_data(t.lb_read_data, uop.mem_size, uop.mem_signed, head.offset);
        entry.br_mask = uop.br_mask;
        entry.ldq_idx = uop.ldq_idx;
        entry.stq_idx = uop.stq_idx;
        entry.is_amo = uop.is_amo;
        entry.uses_ldq = uop.uses_ldq;
        entry.uses_stq = uop.uses_stq;
        entry.is_hella = head.is_hella;
      } else {
        entry = q.mmio.resp;
        entry.data = load_data(q.mmio.grant_word, q.mmio.mem_size, q.mmio.mem_signed, q.mmio.addr);
      }
    });
    if (in.reset) {
      d.sdq_val = 0;
      d.mshr_head = 0;
      d.acquire_owner = 0;
      d.acquire_beats_left = 0;
    }
    // <<< END OF YOUR NEXT STATE
  }
  // one cycle as the composed tile runs it (the unit check uses this): in/out/q/d/t are the members below
  In in; Out out; Q q, d; Tmp t;
  void cycle() {
    t = Tmp{}; ph_state(q, t, out);
    ph_0(in, q, t, out);
    ph_1(in, q, t, out);
    { llmcpp::DArrSync s_; d = q; }
    ph_next(in, q, t, d);
  }
  void seq() { llmcpp::DArrSync s_; q = d; }
  // >>> OPTIONAL care rule: payload outputs compared only while their valid is set (never valids/readies/control)
  // static void care(const Out& ref, Care& c) { if (!ref.x_valid) c.x_bits_y = false; }
  // <<< END OF OPTIONAL care rule
};
static_assert(std::is_same_v<BoomMSHRFile::In, BoomMSHRFile_In> && std::is_same_v<BoomMSHRFile::Out, BoomMSHRFile_Out> && BoomMSHRFile::kFrameV3, "BoomMSHRFile: the generated frame was changed");
