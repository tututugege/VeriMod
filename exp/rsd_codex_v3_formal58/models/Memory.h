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
      static constexpr auto queueSize = rsd_cfg::MEM_LATENCY_SIM_QUEUE_SIZE;
      static constexpr auto readDepth = rsd_cfg::MEMORY_READ_PIPELINE_DEPTH;
      static constexpr auto writeDepth = rsd_cfg::MEMORY_WRITE_PROCESS_LATENCY;
      using Request = rsd::MemoryLatencySimRequestPath;
      using MemoryData = rsd_cfg::uint_for_t<rsd_cfg::MEMORY_ENTRY_BIT_NUM>;
      using ReadSerial = rsd_cfg::uint_for_t<rsd_cfg::MEM_ACCESS_SERIAL_BIT_SIZE>;
      using WriteSerial = rsd_cfg::uint_for_t<rsd_cfg::MEM_WRITE_SERIAL_BIT_SIZE>;
      using Random = rsd_cfg::uint_for_t<rsd_cfg::MEM_LATENCY_SIM_RAND_BIT_WIDTH>;
      llmcpp::DArr<Request, queueSize> memoryRequestQueue{};
      unsigned headPtr{}, tailPtr{}, queueCount{}, countReg{};
      Random randReg{};
      unsigned processLatencyCount{};
      bool prevMemReadAccessAck{}, prevMemWriteAccessAck{};
      ReadSerial nextMemReadSerial{}, requestReadSerial{};
      WriteSerial nextMemWriteSerial{}, requestWriteSerial{};
      bool requestRead{}, requestWrite{};

      struct ReadStage {
        MemoryData data{};
        ReadSerial serial{};
      };
      llmcpp::DArr<ReadStage, readDepth> readPipe{};
      llmcpp::DArr<WriteSerial, writeDepth> writePipe{};
      rsd_cfg::uint_for_t<readDepth> readValid{};
      rsd_cfg::uint_for_t<writeDepth> writeValid{};
      // <<< END OF YOUR REGISTERS
  };
  using D = Q;
  struct Tmp {
      // >>> YOUR PER-CYCLE VALUES: reset every cycle before ph_state; written by a phase, read by later phases / ph_next
      bool hasRequest{};
      // <<< END OF YOUR PER-CYCLE VALUES
  };
    // >>> YOUR HELPERS: static functions shared by the phases
    // Memory, MemoryLatencySimulator and QueuePointer. State exposes the queue
    // head and pipeline taps. Next advances the queue and samples the RAM port.

    static constexpr auto queueSize = Q::queueSize;
    static constexpr auto readDepth = Q::readDepth;
    static constexpr auto writeDepth = Q::writeDepth;
    using Request = Q::Request;
    using ReadSerial = Q::ReadSerial;
    using WriteSerial = Q::WriteSerial;
    using Random = Q::Random;

    // Primitives/Queue.sv:45 Advance a queue pointer with wraparound.
    LLMCPP_HELPER unsigned advancePointer(unsigned pointer) {
      return pointer + 1 == queueSize ? 0 : pointer + 1;
    }

    // Memory/MemoryLatencySimulator.sv:72 Advance the random generator on pop.
    LLMCPP_HELPER Random advanceRandom(Random value) {
      constexpr auto width = rsd_cfg::MEM_LATENCY_SIM_RAND_BIT_WIDTH;
      value = sv::bits(uint64_t{value} ^ (uint64_t{value} << 13), 0, width);
      value ^= value >> 17;
      return sv::bits(uint64_t{value} ^ (uint64_t{value} << 5), 0, width);
    }
    // <<< END OF YOUR HELPERS
  static inline __attribute__((always_inline)) void ph_state(const Q& q, Tmp& t, Out_S& out) {
    // >>> YOUR STATE OUTPUTS: from q only (no inputs); write exactly these 11 outputs:
    //   main_memory_body_ra main_memory_body_wa main_memory_body_we main_memory_body_wv memAccessBusy
    //   memAccessResponse memReadData memReadDataReady memReadSerial nextMemReadSerial nextMemWriteSerial
    const auto& requestData = q.memoryRequestQueue[q.headPtr];
    t.hasRequest = q.queueCount != 0 &&
        q.countReg == q.randReg % rsd_cfg::MEM_LATENCY_SIM_LATENCY_FLUCTUATION_RANGE;

    // The RAM address and write payload follow the head even when it cannot pop.
    out.main_memory_body_ra = sv::bits(requestData.memAccessAddr,
        rsd_cfg::MEMORY_ADDR_LSB, rsd_cfg::MEMORY_INDEX_BIT_WIDTH);
    out.main_memory_body_wa = out.main_memory_body_ra;
    out.main_memory_body_we = t.hasRequest && requestData.isWrite;
    out.main_memory_body_wv = requestData.memAccessWriteData;

    const auto& read = q.readPipe[readDepth - 1];
    out.memReadData = read.data;
    out.memReadSerial = read.serial;
    out.memReadDataReady = (q.readValid >> (readDepth - 1)) & 1;
    out.memAccessResponse = 0;
    Memory_io::memAccessResponse_t::set_valid(
        out.memAccessResponse, (q.writeValid >> (writeDepth - 1)) & 1);
    Memory_io::memAccessResponse_t::set_serial(
        out.memAccessResponse, q.writePipe[writeDepth - 1]);
    out.memAccessBusy = q.processLatencyCount != 0;
    out.nextMemReadSerial = q.nextMemReadSerial;
    out.nextMemWriteSerial = q.nextMemWriteSerial;
    // <<< END OF YOUR STATE OUTPUTS
  }
  static inline __attribute__((always_inline)) void ph_next(const In& in, const Q& q, const Tmp& t, D& d) {
    // >>> YOUR NEXT STATE: d == q on entry; write only the registers that change (arrays: d.a.at(i) = v); read q, not d
    const bool busy = q.processLatencyCount != 0;
    const bool readAck = in.memAccessRE && !busy;
    const bool writeAck = in.memAccessWE && !busy;
    const bool push = readAck || writeAck;
    const ReadSerial nextReadSerial = sv::bits(
        unsigned{q.nextMemReadSerial} + q.prevMemReadAccessAck, 0,
        rsd_cfg::MEM_ACCESS_SERIAL_BIT_SIZE);
    const WriteSerial nextWriteSerial = sv::bits(
        unsigned{q.nextMemWriteSerial} + q.prevMemWriteAccessAck, 0,
        rsd_cfg::MEM_WRITE_SERIAL_BIT_SIZE);

    // Queue entries are written independently of the reset on their pointers.
    if (push) {
      d.memoryRequestQueue.set(q.tailPtr, Request{
          in.memAccessRE, in.memAccessWE, in.memAccessAddr, in.memAccessWriteData,
          nextReadSerial, nextWriteSerial, writeAck});
    }

    if (in.rst) {
      d.headPtr = d.tailPtr = d.queueCount = d.countReg = 0;
      d.randReg = rsd_cfg::MEM_LATENCY_SIM_RAND_SEED;
      d.processLatencyCount = 0;
      d.prevMemReadAccessAck = d.prevMemWriteAccessAck = false;
      d.nextMemReadSerial = d.requestReadSerial = 0;
      d.nextMemWriteSerial = d.requestWriteSerial = 0;
      d.requestRead = d.requestWrite = false;
      d.readValid = d.writeValid = 0;
      for (unsigned i = 0; i < readDepth; ++i) d.readPipe.set(i, {});
      for (unsigned i = 0; i < writeDepth; ++i) d.writePipe.set(i, 0);
      return;
    }

    if (push) d.tailPtr = advancePointer(q.tailPtr);
    if (t.hasRequest) {
      d.headPtr = advancePointer(q.headPtr);
      d.countReg = 0;
      d.randReg = advanceRandom(q.randReg);
    } else if (q.queueCount != 0) {
      d.countReg = q.countReg + 1;
    }
    d.queueCount = q.queueCount + push - t.hasRequest;

    d.processLatencyCount = busy ? q.processLatencyCount - 1
        : readAck ? rsd_cfg::MEMORY_READ_PROCESS_LATENCY
        : writeAck ? rsd_cfg::MEMORY_WRITE_PROCESS_LATENCY : 0;
    d.prevMemReadAccessAck = readAck;
    d.prevMemWriteAccessAck = writeAck;
    d.nextMemReadSerial = nextReadSerial;
    d.nextMemWriteSerial = nextWriteSerial;

    // Capture serials every cycle, including when the queue head cannot pop.
    const auto& requestData = q.memoryRequestQueue[q.headPtr];
    d.requestReadSerial = requestData.nextMemReadSerial;
    d.requestWriteSerial = requestData.nextMemWriteSerial;
    d.requestRead = t.hasRequest && requestData.isRead;
    d.requestWrite = t.hasRequest && requestData.wr;

    d.readPipe.at(0) = {in.main_memory_body_rv, q.requestReadSerial};
    d.writePipe.at(0) = q.requestWriteSerial;
    d.readValid = sv::bits((uint64_t{q.readValid} << 1) | q.requestRead, 0, readDepth);
    d.writeValid = sv::bits((uint64_t{q.writeValid} << 1) | q.requestWrite, 0, writeDepth);
    for (unsigned i = 1; i < readDepth; ++i) d.readPipe.set(i, q.readPipe[i - 1]);
    for (unsigned i = 1; i < writeDepth; ++i) d.writePipe.set(i, q.writePipe[i - 1]);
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
