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
      // Memory.sv: the response pipeline, accepted-request register, and serials.
      struct MemoryPipeReg {
        uint8_t valid{};
        uint64_t data{};
        uint8_t serial{};
        uint8_t wserial{};
        uint8_t wr{};
      };
      llmcpp::DArr<MemoryPipeReg, rsd_cfg::MEMORY_READ_PIPELINE_DEPTH> memPipeReg{};
      llmcpp::u128 requestDataReg{};
      uint8_t processLatencyCount{};
      uint8_t prevMemReadAccessAck{}, prevMemWriteAccessAck{};
      uint8_t nextMemReadSerial{}, nextMemWriteSerial{};
      uint8_t hasRequestReg{};

      // MemoryLatencySimulator.sv and QueuePointer: request RAM and pointers.
      llmcpp::DArr<llmcpp::u128, rsd_cfg::MEM_LATENCY_SIM_QUEUE_SIZE> memoryRequestQueue{};
      uint8_t headPtr{}, tailPtr{};
      uint8_t regCount{};
      uint8_t countReg{};
      uint32_t randReg{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      // Combinational outputs of MemoryLatencySimulator, shared by both phases.
      llmcpp::u128 requestData{};
      uint32_t randNext{};
      uint8_t count{};
      uint8_t hasRequest{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Memory.sv, MemoryLatencySimulator.sv, and Primitives/Queue.sv.
    // ph_state exposes the current queue head and response pipeline. ph_next
    // accepts requests, advances the latency model and pointers, and shifts the
    // response pipeline. Requests remain packed as in MemoryTypes.sv.
    using RequestPath = rsd::pk::MemoryLatencySimRequestPath;
    static constexpr uint8_t READ_SERIAL_MASK =
        (1u << rsd_cfg::MEM_ACCESS_SERIAL_BIT_SIZE) - 1;
    static constexpr uint8_t WRITE_SERIAL_MASK =
        (1u << rsd_cfg::MEM_WRITE_SERIAL_BIT_SIZE) - 1;

    // MemoryLatencySimulator.sv:66-94: select a request after its random delay.
    LLMCPP_HELPER void MemoryLatencySimulator(const Q& q, Tmp& t) {
      t.requestData = q.memoryRequestQueue[q.headPtr];
      t.randNext = q.randReg;
      t.count = q.countReg;
      t.hasRequest = false;
      if (q.regCount != 0) {
        if (q.countReg == q.randReg % rsd_cfg::MEM_LATENCY_SIM_LATENCY_FLUCTUATION_RANGE) {
          t.hasRequest = true;
          t.count = 0;
          t.randNext = t.randNext ^ (t.randNext << 13);
          t.randNext = t.randNext ^ (t.randNext >> 17);
          t.randNext = t.randNext ^ (t.randNext << 5);
        }
        else {
          t.count++;
        }
      }
    }

    // Primitives/Queue.sv:47-97: QueuePointer state update (push and pop may coincide).
    LLMCPP_HELPER void AdvanceQueuePointer(bool rst, bool push, const Q& q,
                                            const Tmp& t, D& d) {
      if (rst) {
        d.headPtr = 0;
        d.tailPtr = 0;
        d.regCount = 0;
        return;
      }
      if (push)
        d.tailPtr = q.tailPtr == rsd_cfg::MEM_LATENCY_SIM_QUEUE_SIZE - 1 ? 0 : q.tailPtr + 1;
      if (t.hasRequest)
        d.headPtr = q.headPtr == rsd_cfg::MEM_LATENCY_SIM_QUEUE_SIZE - 1 ? 0 : q.headPtr + 1;
      if (push && !t.hasRequest)
        d.regCount = q.regCount + 1;
      else if (!push && t.hasRequest)
        d.regCount = q.regCount - 1;
    }

    // Memory.sv:184-200: form the next pipeline entry and queued request.
    LLMCPP_HELPER Q::MemoryPipeReg NextMemPipeReg(const In& in, const Q& q) {
      Q::MemoryPipeReg next{};
      next.valid = q.hasRequestReg ? RequestPath::isRead(q.requestDataReg) : 0;
      next.data = in.main_memory_body_rv;
      next.serial = RequestPath::nextMemReadSerial(q.requestDataReg);
      next.wserial = RequestPath::nextMemWriteSerial(q.requestDataReg);
      next.wr = q.hasRequestReg && RequestPath::wr(q.requestDataReg);
      return next;
    }

    LLMCPP_HELPER llmcpp::u128 PushedData(const In& in, bool memWriteAccessAck,
                                           uint8_t nextNextMemReadSerial,
                                           uint8_t nextNextMemWriteSerial) {
      llmcpp::u128 pushedData = 0;
      RequestPath::set_isRead(pushedData, in.memAccessRE);
      RequestPath::set_isWrite(pushedData, in.memAccessWE);
      RequestPath::set_memAccessAddr(pushedData, in.memAccessAddr);
      RequestPath::set_memAccessWriteData(pushedData, in.memAccessWriteData);
      RequestPath::set_nextMemReadSerial(pushedData, nextNextMemReadSerial);
      RequestPath::set_nextMemWriteSerial(pushedData, nextNextMemWriteSerial);
      RequestPath::set_wr(pushedData, memWriteAccessAck);
      return pushedData;
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 11 outputs:
    //   main_memory_body_ra main_memory_body_wa main_memory_body_we main_memory_body_wv memAccessBusy
    //   memAccessResponse memReadData memReadDataReady memReadSerial nextMemReadSerial nextMemWriteSerial
    MemoryLatencySimulator(q, t);

    // Memory.sv:201-206: the block RAM sees the currently dequeued queue head.
    out.main_memory_body_we = t.hasRequest ? RequestPath::isWrite(t.requestData) : 0;
    out.main_memory_body_wa = RequestPath::memAccessAddr(t.requestData) >> rsd_cfg::MEMORY_ADDR_LSB;
    out.main_memory_body_wv = RequestPath::memAccessWriteData(t.requestData);
    out.main_memory_body_ra = RequestPath::memAccessAddr(t.requestData) >> rsd_cfg::MEMORY_ADDR_LSB;

    // Memory.sv:208-216: registered read and write responses.
    const auto& readPipe = q.memPipeReg[rsd_cfg::MEMORY_READ_PIPELINE_DEPTH - 1];
    out.memReadDataReady = readPipe.valid;
    out.memReadData = readPipe.data;
    out.memReadSerial = readPipe.serial;
    const auto& writePipe = q.memPipeReg[rsd_cfg::MEMORY_WRITE_PROCESS_LATENCY - 1];
    uint8_t memAccessResponse = 0;
    Memory_io::memAccessResponse_t::set_valid(memAccessResponse, writePipe.wr);
    Memory_io::memAccessResponse_t::set_serial(memAccessResponse, writePipe.wserial);
    out.memAccessResponse = memAccessResponse;
    out.memAccessBusy = q.processLatencyCount != 0;
    out.nextMemReadSerial = q.nextMemReadSerial;
    out.nextMemWriteSerial = q.nextMemWriteSerial;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    const bool memAccessBusy = q.processLatencyCount != 0;
    const bool memReadAccessAck = in.memAccessRE && !memAccessBusy;
    const bool memWriteAccessAck = in.memAccessWE && !memAccessBusy;
    const bool pushRequestQueue = memReadAccessAck || memWriteAccessAck;

    // Memory.sv:137-167: busy countdown and serial allocation use old state.
    uint8_t nextProcessLatencyCount;
    if (memAccessBusy)
      nextProcessLatencyCount = q.processLatencyCount - 1;
    else if (in.memAccessRE)
      nextProcessLatencyCount = rsd_cfg::MEMORY_READ_PROCESS_LATENCY;
    else if (in.memAccessWE)
      nextProcessLatencyCount = rsd_cfg::MEMORY_WRITE_PROCESS_LATENCY;
    else
      nextProcessLatencyCount = 0;

    const uint8_t nextNextMemReadSerial = q.prevMemReadAccessAck ?
        (q.nextMemReadSerial + 1) & READ_SERIAL_MASK : q.nextMemReadSerial;
    const uint8_t nextNextMemWriteSerial = q.prevMemWriteAccessAck ?
        (q.nextMemWriteSerial + 1) & WRITE_SERIAL_MASK : q.nextMemWriteSerial;

    // Memory.sv:106-135: the main registers and response pipeline.
    if (in.rst) {
      d.processLatencyCount = 0;
      d.prevMemReadAccessAck = 0;
      d.prevMemWriteAccessAck = 0;
      d.nextMemReadSerial = 0;
      d.nextMemWriteSerial = 0;
      d.requestDataReg = 0;
      d.hasRequestReg = 0;
      for (unsigned i = 0; i < rsd_cfg::MEMORY_READ_PIPELINE_DEPTH; i++)
        d.memPipeReg.at(i) = Q::MemoryPipeReg{};
    }
    else {
      d.processLatencyCount = nextProcessLatencyCount;
      d.prevMemReadAccessAck = memReadAccessAck;
      d.prevMemWriteAccessAck = memWriteAccessAck;
      d.nextMemReadSerial = nextNextMemReadSerial;
      d.nextMemWriteSerial = nextNextMemWriteSerial;
      d.requestDataReg = t.requestData;
      d.hasRequestReg = t.hasRequest;
      d.memPipeReg.at(0) = NextMemPipeReg(in, q);
      for (unsigned i = 1; i < rsd_cfg::MEMORY_READ_PIPELINE_DEPTH; i++)
        d.memPipeReg.at(i) = q.memPipeReg[i - 1];
    }

    // MemoryLatencySimulator.sv:54-91: queue RAM writes even during reset;
    // its pointers, delay counter, and xorshift generator have their own reset.
    if (pushRequestQueue)
      d.memoryRequestQueue.at(q.tailPtr) =
          PushedData(in, memWriteAccessAck, nextNextMemReadSerial, nextNextMemWriteSerial);
    AdvanceQueuePointer(in.rst, pushRequestQueue, q, t, d);
    if (in.rst) {
      d.countReg = 0;
      d.randReg = rsd_cfg::MEM_LATENCY_SIM_RAND_SEED;
    }
    else {
      d.countReg = t.count;
      d.randReg = t.randNext;
    }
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
