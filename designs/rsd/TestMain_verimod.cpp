// RSD test bench main for VeriMod (2026-12-01): RSD's SysDeps/Verilator/TestMain.cpp reduced to what does not look inside
// Core (Core may be the C++ model behind a DPI shim): load code.hex into the memory model, the same clock / reset
// timing, the PC goal through ledOut, serial output. Prints "PC reached PC_GOAL: ..." and "Elapsed cycles: N" exactly
// like the original, so the cycle count is the original's.
#include "VMain_Zynq_Wrapper.h"
#include "VMain_Zynq_Wrapper__Syms.h"
#include <verilated.h>
#include <cstdio>
#include <cstdint>
#include <fstream>
#include <limits>
#include <regex>
#include <string>
using namespace std;
unsigned int main_time = 0;
double sc_time_stamp() { return main_time; }
int main(int argc, char** argv) {
    Verilated::commandArgs(argc, argv);
    auto* top = new VMain_Zynq_Wrapper();
    int64_t MAX_TEST_CYCLES = 100; bool ENABLE_PC_GOAL = true, SHOW_SERIAL_OUT = false;
    string TEST_CODE = "Verification/TestCode/C/Fibonacci";
    regex re("([^=]+)=([^=]+)");
    for (int i = 1; i < argc; i++) {
        cmatch r;
        if (!regex_match(argv[i], r, re)) continue;        // (+plusargs go to Verilated::commandArgs)
        auto n = r[1].str(), v = r[2].str();
        if (n == "MAX_TEST_CYCLES") MAX_TEST_CYCLES = stoll(v);
        else if (n == "ENABLE_PC_GOAL") ENABLE_PC_GOAL = stoi(v) != 0;
        else if (n == "SHOW_SERIAL_OUT") SHOW_SERIAL_OUT = stoi(v) != 0;
        else if (n == "TEST_CODE") TEST_CODE = v;
    }
    const uint32_t PC_GOAL = 0x80001004;    // (the original: VerilatorHelper.h / BasicTypes.sv PC_GOAL)
    auto& arr = top->rootp->Main_Zynq_Wrapper__DOT__main__DOT__memory__DOT__body__DOT__array;
    size_t words = sizeof(arr) / sizeof(uint32_t);
    uint32_t* mem = reinterpret_cast<uint32_t*>(&arr);
    for (size_t i = 0; i < words; i++) mem[i] = 0xcdcdcdcd;
    {
        ifstream f(TEST_CODE + "/code.hex"); if (f.fail()) { printf("Fail to load \"%s/code.hex\".\n", TEST_CODE.c_str()); return 1; }
        string line; uint32_t a = 0;
        while (getline(f, line)) {
            if (a >= words) { printf("code.hex is too large.\n"); return 1; }
            for (int i = 0; i < 4; i++) mem[a + i] = strtoul(line.substr((3 - i) * 8, 8).c_str(), nullptr, 16);
            a += 4;
        }
    }
    const int RSD_STEP = 8, RSD_INITIALIZATION_CYCLE = 8;
    int64_t cycle = -1; bool start = false; string serial;
    top->negResetIn = 0; top->clk_p = 0; top->clk_n = 1; top->rxd = 0; top->eval();
    main_time += RSD_STEP * 2;
    while (!Verilated::gotFinish()) {
        top->clk_p = !top->clk_p; top->clk_n = !top->clk_n; top->eval();
        if (top->clk_p && start) {
            cycle++;
            if (top->serialWE) { char c = (char)top->serialWriteData; serial += c; if (SHOW_SERIAL_OUT) putchar(c); }
            if (ENABLE_PC_GOAL && (uint64_t)top->ledOut == (PC_GOAL & ((1ull << (8 * sizeof(top->ledOut))) - 1))) { printf("PC reached PC_GOAL: %08x\n", PC_GOAL); break; }
        }
        start = !top->posResetOut;
        main_time += RSD_STEP;
        if (main_time == RSD_INITIALIZATION_CYCLE * RSD_STEP * 2) top->negResetIn = 1;
        if (cycle + 1 >= MAX_TEST_CYCLES) break;
    }
    printf("Elapsed cycles: %d\n", (int32_t)cycle);
    top->final(); delete top; return 0;
}
