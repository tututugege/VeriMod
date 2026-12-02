// RSD's test harness for VeriMod's pure C++ runs (2026-12-01): everything around the design top Main_Zynq_Wrapper that the
// original test bench (SysDeps/Verilator/TestMain.cpp) provides, with the same timing, shared by the RTL reference
// (Verilator) and the C++ model so both run in exactly the same environment:
//   - the main memory (InitializedBlockRAM, cut out of the design: main.memory.body): 64-bit entries, registered read
//     address, read from the array after the edge's write; filled with 0xcdcdcdcd, then code.hex (128 bits per line)
//   - reset: negResetIn low for the first 7 rising edges (TestMain releases it at main_time 128 = before edge 7)
//   - cycle count, PC goal through ledOut, serial output: as TestMain counts them after each rising edge
// Per cycle k (k = 0, 1, ...): drive(in, k); evaluate the design; if (sample(out, k)) stop; rising edge; edge().
#pragma once
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <regex>
#include <string>
#include <vector>
struct Harness {
  static constexpr uint32_t PC_GOAL = 0x80001004;   // Memory/MemoryMapTypes.sv PC_GOAL
  static constexpr int RESET_EDGES = 7;
  std::vector<uint64_t> mem;                        // 64-bit entries, index = main_memory_body_wa / __ra
  uint32_t raReg = 0; bool we = false; uint32_t wa = 0, ra = 0; uint64_t wv = 0;
  int64_t cycle = -1, max_cycles = 100; bool start = false, show_serial = false, pc_goal = true; std::string serial;
  bool load(int argc, char** argv) {
    std::string code = "code";
    std::regex re("([^=+]+)=([^=]+)");
    for (int i = 1; i < argc; i++) {
      std::cmatch r; if (!std::regex_match(argv[i], r, re)) continue;
      std::string n = r[1].str(), v = r[2].str();
      if (n == "TEST_CODE") code = v; else if (n == "MAX_TEST_CYCLES") max_cycles = std::stoll(v);
      else if (n == "SHOW_SERIAL_OUT") show_serial = std::stoi(v) != 0; else if (n == "ENABLE_PC_GOAL") pc_goal = std::stoi(v) != 0;
    }
    mem.assign(1u << 22, 0xcdcdcdcdcdcdcdcdull);
    std::ifstream f(code + "/code.hex"); if (f.fail()) { std::printf("Fail to load \"%s/code.hex\".\n", code.c_str()); return false; }
    std::string line; size_t e = 0;
    while (std::getline(f, line)) {   // a line: 128 bits, most significant first; entry 2j = bits 63:0, 2j+1 = bits 127:64
      if (line.size() < 32) continue;
      if (e + 1 >= mem.size()) { std::printf("code.hex is too large.\n"); return false; }
      mem[e] = std::strtoull(line.substr(16, 16).c_str(), nullptr, 16); mem[e + 1] = std::strtoull(line.substr(0, 16).c_str(), nullptr, 16); e += 2;
    }
    return true;
  }
  template <class I> void drive(I& in, long k) {
    in.negResetIn = k >= RESET_EDGES; in.rxd = 0;
    in.main_memory_body_rv = mem[raReg & (mem.size() - 1)];
  }
  template <class O> bool sample(const O& out, long k) {   // outputs of cycle k = TestMain's view after rising edge k-1
    we = out.main_memory_body_we; wa = out.main_memory_body_wa; wv = out.main_memory_body_wv; ra = out.main_memory_body_ra;
    if (k == 0) return false;
    if (start) {
      cycle++;
      if (out.serialWE) { char c = (char)out.serialWriteData; serial += c; if (show_serial) std::putchar(c); }
      if (pc_goal && (uint64_t)out.ledOut == (PC_GOAL & 0xffff)) { std::printf("PC reached PC_GOAL: %08x\n", PC_GOAL); return true; }
    }
    start = !out.posResetOut;
    return cycle + 1 >= max_cycles;
  }
  void edge() {   // the memory at the rising edge
    if (we) mem[wa & (mem.size() - 1)] = wv;
    raReg = ra;
  }
  void report() { std::printf("Elapsed cycles: %d\n", (int32_t)cycle); }
};
