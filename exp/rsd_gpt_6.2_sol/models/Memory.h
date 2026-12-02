// Memory model, skeleton v3. Generated frame (scripts/rtl_skel3.py): edit ONLY between the >>> and <<< markers.
// Behaviour: the SV module Memory, cycle-exact on every output, every cycle.
// The phases are the unit's contract in the composed tile: each runs once per cycle in this order; ph_<k> sees only
// the inputs ready by then (its In_<k> type) and writes only its own outputs. Same-cycle dependencies: gen/Memory_deps.txt
#pragma once
#include "llmcpp3_rt.h"
#include "gen/Memory_ports.h"
#include "rsd_cfg.h"
#include "rsd_types.h"
#include "gen/Memory_io.h"
struct Memory {
  using In = Memory_In; using Out = Memory_Out; using Care = Memory_Care; using Out_S = Memory_Out_S;
  static constexpr bool kFrameV3 = true;
  struct Q {
      // >>> YOUR REGISTERS: small registers as plain fields (default 0); every array as llmcpp::DArr<Elem, N> (read q.a[i], write d.a.at(i) = v)
      using Request = rsd::pk::MemoryLatencySimRequestPath;
      using MemAccessSerial = rsd_cfg::uint_for_t<rsd_cfg::MEM_ACCESS_SERIAL_BIT_SIZE>;
      using MemWriteSerial = rsd_cfg::uint_for_t<rsd_cfg::MEM_WRITE_SERIAL_BIT_SIZE>;
      using MemoryRandPath = rsd_cfg::uint_for_t<rsd_cfg::MEM_LATENCY_SIM_RAND_BIT_WIDTH>;

      // Each packed stage holds a MemAccessResult above a MemAccessResponse.
      llmcpp::DArr<llmcpp::u128, rsd_cfg::MEMORY_READ_PIPELINE_DEPTH> memPipeReg;
      unsigned nextPipeSlot{};
      unsigned processLatencyCount{};
      bool prevMemReadAccessAck{}, prevMemWriteAccessAck{};
      MemAccessSerial nextMemReadSerial{};
      MemWriteSerial nextMemWriteSerial{};
      // Only the request's serials and flags feed the response pipeline.
      struct {
          MemAccessSerial nextMemReadSerial{};
          MemWriteSerial nextMemWriteSerial{};
          bool isRead{}, wr{};
      } requestDataReg;
      bool hasRequestReg{};

      llmcpp::DArr<llmcpp::u128, rsd_cfg::MEM_LATENCY_SIM_QUEUE_SIZE> memoryRequestQueue;
      unsigned regHeadStorage{}, regTailStorage{}, regCount{};
      unsigned countReg{};
      MemoryRandPath randReg{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      bool hasRequest{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Memory and its latency FIFO with QueuePointer. ph_state drives the RAM
    // boundary and response ports. ph_next advances the FIFO and pipeline.
    using Request = Q::Request;
    using ReadResult = rsd::pk::MemAccessResult;
    using WriteResponse = Memory_io::memAccessResponse_t;
    static constexpr unsigned pipeDepth = rsd_cfg::MEMORY_READ_PIPELINE_DEPTH;
    static constexpr unsigned queueSize = rsd_cfg::MEM_LATENCY_SIM_QUEUE_SIZE;

    // Memory.sv:77 RAM port wiring. Address and data follow the head even when idle.
    LLMCPP_HELPER void memoryBodyPorts(const llmcpp::u128& requestData, bool hasRequest, Out_S& out) {
        out.main_memory_body_ra = sv::bits(Request::memAccessAddr(requestData),
            rsd_cfg::MEMORY_ADDR_LSB, rsd_cfg::MEMORY_INDEX_BIT_WIDTH);
        out.main_memory_body_wa = out.main_memory_body_ra;
        out.main_memory_body_wv = Request::memAccessWriteData(requestData);
        out.main_memory_body_we = hasRequest && Request::isWrite(requestData);
    }

    // Memory.sv:108 Register the queue head and sample the synchronous RAM response.
    LLMCPP_HELPER void advanceMemPipe(const In& in, const Q& q, bool hasRequest, D& d) {
        if (in.rst) {
            d.requestDataReg = {};
            d.hasRequestReg = false;
            d.nextPipeSlot = 0;
            for (unsigned i = 0; i < pipeDepth; ++i) d.memPipeReg.at(i) = 0;
            return;
        }

        const auto& requestData = q.memoryRequestQueue[q.regHeadStorage];
        d.requestDataReg.nextMemReadSerial = Request::nextMemReadSerial(requestData);
        d.requestDataReg.nextMemWriteSerial = Request::nextMemWriteSerial(requestData);
        d.requestDataReg.isRead = Request::isRead(requestData);
        d.requestDataReg.wr = Request::wr(requestData);
        d.hasRequestReg = hasRequest;

        // The ring overwrites the oldest stage. Data and serial advance on bubbles too.
        llmcpp::u128 nextMemPipeReg = 0;
        ReadResult::set_valid(nextMemPipeReg, q.hasRequestReg && q.requestDataReg.isRead, WriteResponse::W);
        ReadResult::set_data(nextMemPipeReg, in.main_memory_body_rv, WriteResponse::W);
        ReadResult::set_serial(nextMemPipeReg, q.requestDataReg.nextMemReadSerial, WriteResponse::W);
        WriteResponse::set_valid(nextMemPipeReg, q.hasRequestReg && q.requestDataReg.wr);
        WriteResponse::set_serial(nextMemPipeReg, q.requestDataReg.nextMemWriteSerial);
        d.memPipeReg.at(q.nextPipeSlot) = nextMemPipeReg;
        d.nextPipeSlot = q.nextPipeSlot + 1 == pipeDepth ? 0 : q.nextPipeSlot + 1;
    }

    // Memory.sv:138 Accept requests when idle and assign serials after the previous acknowledgments.
    LLMCPP_HELPER bool acceptAccess(const In& in, const Q& q, D& d) {
        const bool memAccessBusy = q.processLatencyCount != 0;
        const bool memReadAccessAck = !memAccessBusy && in.memAccessRE;
        const bool memWriteAccessAck = !memAccessBusy && in.memAccessWE;
        const Q::MemAccessSerial nextNextMemReadSerial = sv::bits(
            q.nextMemReadSerial + q.prevMemReadAccessAck, 0, rsd_cfg::MEM_ACCESS_SERIAL_BIT_SIZE);
        const Q::MemWriteSerial nextNextMemWriteSerial = sv::bits(
            q.nextMemWriteSerial + q.prevMemWriteAccessAck, 0, rsd_cfg::MEM_WRITE_SERIAL_BIT_SIZE);

        d.processLatencyCount = in.rst ? 0 : memAccessBusy ? q.processLatencyCount - 1 :
            memReadAccessAck ? rsd_cfg::MEMORY_READ_PROCESS_LATENCY :
            memWriteAccessAck ? rsd_cfg::MEMORY_WRITE_PROCESS_LATENCY : 0;
        d.prevMemReadAccessAck = !in.rst && memReadAccessAck;
        d.prevMemWriteAccessAck = !in.rst && memWriteAccessAck;
        d.nextMemReadSerial = in.rst ? 0 : nextNextMemReadSerial;
        d.nextMemWriteSerial = in.rst ? 0 : nextNextMemWriteSerial;

        const bool pushRequestQueue = memReadAccessAck || memWriteAccessAck;
        if (pushRequestQueue) {
            // MemoryLatencySimulator.sv:50 Queue storage can be written during reset.
            llmcpp::u128 pushedData = 0;
            Request::set_isRead(pushedData, in.memAccessRE);
            Request::set_isWrite(pushedData, in.memAccessWE);
            Request::set_memAccessAddr(pushedData, in.memAccessAddr);
            Request::set_memAccessWriteData(pushedData, in.memAccessWriteData);
            Request::set_nextMemReadSerial(pushedData, nextNextMemReadSerial);
            Request::set_nextMemWriteSerial(pushedData, nextNextMemWriteSerial);
            Request::set_wr(pushedData, memWriteAccessAck);
            d.memoryRequestQueue.at(q.regTailStorage) = pushedData;
        }
        return pushRequestQueue;
    }

    // Memory.sv:209 Read the two pipeline taps and report the admission state.
    LLMCPP_HELPER void memoryOutputs(const Q& q, Out_S& out) {
        const auto& readStage = q.memPipeReg[q.nextPipeSlot];
        constexpr unsigned writeLatency = rsd_cfg::MEMORY_WRITE_PROCESS_LATENCY;
        const unsigned writeSlot = q.nextPipeSlot >= writeLatency ? q.nextPipeSlot - writeLatency :
            q.nextPipeSlot + pipeDepth - writeLatency;
        const auto& writeStage = q.memPipeReg[writeSlot];
        out.memReadDataReady = ReadResult::valid(readStage, WriteResponse::W);
        out.memReadData = ReadResult::data(readStage, WriteResponse::W);
        out.memReadSerial = ReadResult::serial(readStage, WriteResponse::W);
        out.memAccessResponse = sv::bits(writeStage, 0, WriteResponse::W);
        out.memAccessBusy = q.processLatencyCount != 0;
        out.nextMemReadSerial = q.nextMemReadSerial;
        out.nextMemWriteSerial = q.nextMemWriteSerial;
    }

    // MemoryLatencySimulator.sv:50 Advance the wait counter and step the PRNG on a pop.
    LLMCPP_HELPER void advanceLatency(const Q& q, bool rst, bool pop, D& d) {
        if (rst) {
            d.countReg = 0;
            d.randReg = rsd_cfg::MEM_LATENCY_SIM_RAND_SEED;
        } else if (pop) {
            constexpr int randWidth = rsd_cfg::MEM_LATENCY_SIM_RAND_BIT_WIDTH;
            uint64_t randNext = q.randReg;
            randNext = sv::bits(randNext ^ (randNext << 13), 0, randWidth);
            randNext ^= randNext >> 17;
            d.randReg = sv::bits(randNext ^ (randNext << 5), 0, randWidth);
            d.countReg = 0;
        } else if (q.regCount != 0) {
            d.countReg = q.countReg + 1;
        }
    }

    // MemoryLatencySimulator.sv:65 A queued request becomes ready when its delay expires.
    LLMCPP_HELPER bool requestReady(const Q& q) {
        return q.regCount != 0 &&
            q.countReg == q.randReg % rsd_cfg::MEM_LATENCY_SIM_LATENCY_FLUCTUATION_RANGE;
    }

    // Queue.sv:43 Reset or advance the FIFO pointers and occupancy.
    LLMCPP_HELPER void advanceQueuePointer(const Q& q, bool rst, bool push, bool pop, D& d) {
        if (rst) {
            d.regHeadStorage = d.regTailStorage = d.regCount = 0;
            return;
        }
        if (pop) d.regHeadStorage = q.regHeadStorage + 1 == queueSize ? 0 : q.regHeadStorage + 1;
        if (push) d.regTailStorage = q.regTailStorage + 1 == queueSize ? 0 : q.regTailStorage + 1;
        if (push != pop) {
            constexpr int countWidth = 65 - __builtin_clzll(queueSize - 1ull);
            d.regCount = sv::bits(q.regCount + push - pop, 0, countWidth);
        }
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 11 outputs:
    //   main_memory_body_ra main_memory_body_wa main_memory_body_we main_memory_body_wv memAccessBusy
    //   memAccessResponse memReadData memReadDataReady memReadSerial nextMemReadSerial nextMemWriteSerial
    t.hasRequest = requestReady(q);
    memoryBodyPorts(q.memoryRequestQueue[q.regHeadStorage], t.hasRequest, out);
    memoryOutputs(q, out);
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    const bool pushRequestQueue = acceptAccess(in, q, d);
    advanceMemPipe(in, q, t.hasRequest, d);
    advanceLatency(q, in.rst, t.hasRequest, d);
    advanceQueuePointer(q, in.rst, pushRequestQueue, t.hasRequest, d);
    // <<< END OF YOUR NEXT STATE
  }
  // one cycle as the composed tile runs it (the unit check uses this): in/out/q/d/t are the members below
  In in; Out out; Q q, d; Tmp t;
  void cycle() {
    t = Tmp{}; ph_state(q, t, out);
    { llmcpp::DArrSync s_; d = q; }
    ph_next(in, q, t, d);
  }
  void seq() { llmcpp::DArrSync s_; q = d; }
  // >>> OPTIONAL care rule: payload outputs compared only while their valid is set (never valids/readies/control)
  // static void care(const Out& ref, Care& c) { if (!ref.x_valid) c.x_bits_y = false; }
  // <<< END OF OPTIONAL care rule
};
static_assert(std::is_same_v<Memory::In, Memory_In> && std::is_same_v<Memory::Out, Memory_Out> && Memory::kFrameV3, "Memory: the generated frame was changed");
