// Pure C++ AXI4 DRAM + ELF64 + Trace-Port completion testbench for XiangShan XSTop (VeriMod DPI & RTL reference).
// Runs standard RV64GC ELFs (riscv-tests, CoreMark, Dhrystone, Embench-IoT) at 0x80000000.
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <elf.h>
#include <fstream>
#include <string>
#include <vector>
#include "verilated.h"
#include "VXSTop.h"

double sc_time_stamp() { return 0; }

struct AXI4Dram {
  static constexpr uint64_t kRamBase = 0x80000000ULL;
  static constexpr size_t   kRamSize = 64ULL << 20;
  std::vector<uint8_t> ram;

  struct RBeat { uint16_t id; uint64_t w[4]; bool last; };
  struct BBeat { uint16_t id; };
  std::deque<RBeat> rq;
  std::deque<BBeat> bq;

  bool aw_active = false;
  uint16_t aw_id = 0; uint64_t aw_addr = 0; uint8_t aw_size = 5; uint8_t aw_burst = 1; uint32_t aw_beat = 0;

  // Pre-edge sampled inputs from XSTop
  bool s_arvalid = false, s_arready = false, s_rready = false;
  uint16_t s_arid = 0; uint64_t s_araddr = 0; uint8_t s_arlen = 0, s_arsize = 0, s_arburst = 0;
  bool s_awvalid = false, s_awready = false, s_wvalid = false, s_wready = false, s_wlast = false, s_bready = false;
  uint16_t s_awid = 0; uint64_t s_awaddr = 0; uint8_t s_awsize = 0, s_awburst = 0;
  uint32_t s_wdata[8]{}; uint32_t s_wstrb = 0;

  AXI4Dram() : ram(kRamSize, 0) {}

  void write_bytes(uint64_t addr, const uint8_t* src, uint32_t mask, int nbytes) {
    if (addr < kRamBase || addr - kRamBase + (size_t)nbytes > kRamSize) return;
    uint8_t* dst = &ram[addr - kRamBase];
    for (int i = 0; i < nbytes; ++i)
      if ((mask >> i) & 1u) dst[i] = src[i];
  }

  void read32B(uint64_t addr, uint64_t out[4]) const {
    addr &= ~31ULL;
    if (addr >= kRamBase && addr - kRamBase + 32 <= kRamSize) {
      std::memcpy(out, &ram[addr - kRamBase], 32);
    } else {
      out[0] = out[1] = out[2] = out[3] = 0;
    }
  }

  uint64_t read64(uint64_t addr) const {
    addr &= ~7ULL;
    if (addr >= kRamBase && addr - kRamBase + 8 <= kRamSize) {
      uint64_t v = 0; std::memcpy(&v, &ram[addr - kRamBase], 8); return v;
    }
    return 0;
  }

  uint16_t read16(uint64_t addr) const {
    if (addr >= kRamBase && addr - kRamBase + 2 <= kRamSize) {
      uint16_t v = 0; std::memcpy(&v, &ram[addr - kRamBase], 2); return v;
    }
    return 0;
  }

  // XiangShan V3 traceCoreInterface reports iaddr = last halfword of the first retired inst in the group
  // (pc+2 for 4-byte inst, pc for 2-byte RVC). Watching sym+2 (for 4B inst) or the second inst's last halfword
  // (for 2B inst) guarantees no preceding branch/jump ending at sym can falsely overlap.
  uint64_t watch_hw(uint64_t sym) const {
    if (!sym) return 0;
    if ((read16(sym) & 3u) == 3u) return sym + 2;
    return ((read16(sym + 2) & 3u) == 3u) ? (sym + 4) : (sym + 2);
  }

  // Check whether a trace group starting at iaddr=pc with iret halfwords actually reaches target last-halfword `tgt`.
  // Stops walking at any unconditional direct/indirect jump (c.j, jal, jalr, c.jr/c.jalr) because N-Trace compresses
  // across direct jumps (e.g. tight backward loops whose pc+iret*2 would otherwise overshoot a nearby symbol).
  bool group_hits(uint64_t pc, uint64_t iret, uint64_t tgt) const {
    if (!tgt || iret == 0) return false;
    if (pc == tgt) return true;
    uint64_t hi = pc + iret * 2;
    if (tgt < pc || tgt >= hi) return false;
    // If VA (outside DRAM), fall back to linear range check (only happens for rv64*-v-* user VA where no loop precedes pass/fail)
    if (pc < kRamBase || pc >= kRamBase + kRamSize) return true;
    uint64_t a = pc + 2;
    for (int step = 0; step < 32 && a < hi; ++step) {
      uint16_t h = read16(a);
      bool is4 = (h & 3u) == 3u;
      uint64_t lhw = is4 ? (a + 2) : a;
      if (lhw == tgt) return true;
      bool is_uncond_jmp = is4
        ? ((h & 0x7fu) == 0x6fu || (h & 0x7fu) == 0x67u)
        : (((h & 0xe003u) == 0xa001u) || ((h & 0xf07fu) == 0x8002u) || ((h & 0xf07fu) == 0x9002u));
      if (is_uncond_jmp) return false;
      a += is4 ? 4 : 2;
    }
    return false;
  }

  void drive(VXSTop* t) const {
    t->memory_arready = 1;
    t->memory_awready = aw_active ? 0 : 1;
    t->memory_wready  = aw_active ? 1 : 0;
    if (!rq.empty()) {
      const auto& r = rq.front();
      t->memory_rvalid = 1;
      t->memory_rid    = r.id;
      t->memory_rresp  = 0;
      t->memory_rlast  = r.last ? 1 : 0;
      for (int i = 0; i < 4; ++i) {
        t->memory_rdata[2 * i]     = (uint32_t)(r.w[i] & 0xffffffffu);
        t->memory_rdata[2 * i + 1] = (uint32_t)(r.w[i] >> 32);
      }
    } else {
      t->memory_rvalid = 0; t->memory_rid = 0; t->memory_rresp = 0; t->memory_rlast = 0;
      for (int i = 0; i < 8; ++i) t->memory_rdata[i] = 0;
    }
    if (!bq.empty()) {
      t->memory_bvalid = 1; t->memory_bid = bq.front().id; t->memory_bresp = 0;
    } else {
      t->memory_bvalid = 0; t->memory_bid = 0; t->memory_bresp = 0;
    }
  }

  void sample(const VXSTop* t) {
    s_arvalid = t->memory_arvalid; s_arready = t->memory_arready;
    s_arid = t->memory_arid; s_araddr = t->memory_araddr;
    s_arlen = t->memory_arlen; s_arsize = t->memory_arsize; s_arburst = t->memory_arburst;
    s_rready = t->memory_rready;
    s_awvalid = t->memory_awvalid; s_awready = t->memory_awready;
    s_awid = t->memory_awid; s_awaddr = t->memory_awaddr;
    s_awsize = t->memory_awsize; s_awburst = t->memory_awburst;
    s_wvalid = t->memory_wvalid; s_wready = t->memory_wready;
    s_wlast = t->memory_wlast; s_wstrb = t->memory_wstrb;
    for (int i = 0; i < 8; ++i) s_wdata[i] = t->memory_wdata[i];
    s_bready = t->memory_bready;
  }

  void edge() {
    if (!rq.empty() && s_rready) rq.pop_front();
    if (!bq.empty() && s_bready) bq.pop_front();
    if (s_arvalid && s_arready) {
      uint64_t base = s_araddr;
      int len = (int)s_arlen + 1;
      uint64_t step = 1ULL << s_arsize;
      uint64_t wrap_mask = (s_arburst == 2 && len > 1) ? ((uint64_t)len * step - 1ULL) : 0ULL;
      uint64_t wrap_base = base & ~wrap_mask;
      uint64_t cur = base;
      for (int i = 0; i < len; ++i) {
        RBeat b{}; b.id = s_arid; b.last = (i + 1 == len);
        read32B(cur, b.w);
        rq.push_back(b);
        if (s_arburst == 2 && wrap_mask) cur = wrap_base | ((cur + step) & wrap_mask);
        else if (s_arburst == 1) cur += step;
      }
    }
    if (!aw_active && s_awvalid && s_awready) {
      aw_active = true; aw_id = s_awid; aw_addr = s_awaddr;
      aw_size = s_awsize; aw_burst = s_awburst; aw_beat = 0;
    }
    if (aw_active && s_wvalid && s_wready) {
      uint8_t bytes[32];
      for (int i = 0; i < 8; ++i) std::memcpy(bytes + i * 4, &s_wdata[i], 4);
      uint64_t line_addr = (aw_addr & ~31ULL) + (uint64_t)aw_beat * (1ULL << aw_size);
      write_bytes(line_addr & ~31ULL, bytes, s_wstrb, 32);
      aw_beat++;
      if (s_wlast) {
        bq.push_back(BBeat{aw_id});
        aw_active = false;
      }
    }
  }
};

struct AXI4PeriphStub {
  struct RBeat { uint8_t id; bool last; };
  std::deque<RBeat> rq;
  std::deque<uint8_t> bq;
  bool aw_active = false; uint8_t aw_id = 0;
  bool s_arvalid = false, s_arready = false, s_rready = false, s_awvalid = false, s_awready = false, s_wvalid = false, s_wready = false, s_wlast = false, s_bready = false;
  uint8_t s_arid = 0, s_arlen = 0, s_awid = 0;

  void drive(VXSTop* t) const {
    t->peripheral_arready = 1;
    t->peripheral_awready = aw_active ? 0 : 1;
    t->peripheral_wready  = aw_active ? 1 : 0;
    t->peripheral_rvalid  = !rq.empty();
    t->peripheral_rid     = rq.empty() ? 0 : rq.front().id;
    t->peripheral_rdata   = 0; t->peripheral_rresp = 0;
    t->peripheral_rlast   = rq.empty() ? 0 : (rq.front().last ? 1 : 0);
    t->peripheral_bvalid  = !bq.empty();
    t->peripheral_bid     = bq.empty() ? 0 : bq.front();
    t->peripheral_bresp   = 0;
  }
  void sample(const VXSTop* t) {
    s_arvalid = t->peripheral_arvalid; s_arready = t->peripheral_arready;
    s_arid = t->peripheral_arid; s_arlen = t->peripheral_arlen; s_rready = t->peripheral_rready;
    s_awvalid = t->peripheral_awvalid; s_awready = t->peripheral_awready; s_awid = t->peripheral_awid;
    s_wvalid = t->peripheral_wvalid; s_wready = t->peripheral_wready; s_wlast = t->peripheral_wlast;
    s_bready = t->peripheral_bready;
  }
  void edge() {
    if (!rq.empty() && s_rready) rq.pop_front();
    if (!bq.empty() && s_bready) bq.pop_front();
    if (s_arvalid && s_arready) {
      int len = (int)s_arlen + 1;
      for (int i = 0; i < len; ++i) rq.push_back(RBeat{s_arid, i + 1 == len});
    }
    if (!aw_active && s_awvalid && s_awready) { aw_active = true; aw_id = s_awid; }
    if (aw_active && s_wvalid && s_wready && s_wlast) { bq.push_back(aw_id); aw_active = false; }
  }
};

static uint64_t extract_bits150(const uint32_t w[5], int lo, int width) {
  uint64_t out = 0;
  for (int i = 0; i < width; ++i) {
    int b = lo + i;
    if ((w[b / 32] >> (b % 32)) & 1u) out |= (1ULL << i);
  }
  return out;
}

int main(int argc, char** argv) {
  Verilated::commandArgs(argc, argv);
  std::string prog;
  long max_cycles = 4000000;
  for (int i = 1; i < argc; ++i) {
    std::string a = argv[i];
    if (a.rfind("+max-cycles=", 0) == 0) max_cycles = std::stol(a.substr(12));
    else if (a.rfind("+loadmem=", 0) == 0) prog = a.substr(9);
    else if (a[0] != '+' && a[0] != '-') prog = a;
  }
  if (prog.empty()) { std::fprintf(stderr, "usage: VXSTop [+max-cycles=N] <elf>\n"); return 1; }

  AXI4Dram dram;
  AXI4PeriphStub periph;
  uint64_t sym_pass = 0, sym_fail = 0, sym_tohost = 0x80001000ULL, sym_exit = 0, sym_trap = 0, sym_term = 0, sym_wth = 0;
  {
    std::ifstream f(prog, std::ios::binary);
    if (!f) { std::fprintf(stderr, "cannot open ELF: %s\n", prog.c_str()); return 1; }
    std::vector<uint8_t> buf((std::istreambuf_iterator<char>(f)), {});
    Elf64_Ehdr eh; std::memcpy(&eh, buf.data(), sizeof(eh));
    if (std::memcmp(eh.e_ident, ELFMAG, SELFMAG) == 0 && eh.e_ident[EI_CLASS] == ELFCLASS64) {
      for (int i = 0; i < eh.e_phnum; ++i) {
        Elf64_Phdr ph; std::memcpy(&ph, buf.data() + eh.e_phoff + (size_t)i * eh.e_phentsize, sizeof(ph));
        if (ph.p_type != PT_LOAD || ph.p_memsz == 0) continue;
        uint64_t pa = ph.p_paddr ? ph.p_paddr : ph.p_vaddr;
        if (pa < AXI4Dram::kRamBase || pa - AXI4Dram::kRamBase + ph.p_memsz > AXI4Dram::kRamSize) continue;
        if (ph.p_filesz > 0) std::memcpy(&dram.ram[pa - AXI4Dram::kRamBase], buf.data() + ph.p_offset, ph.p_filesz);
        if (ph.p_memsz > ph.p_filesz) std::memset(&dram.ram[pa - AXI4Dram::kRamBase + ph.p_filesz], 0, ph.p_memsz - ph.p_filesz);
      }
      if (eh.e_shoff && eh.e_shnum) {
        for (int i = 0; i < eh.e_shnum; ++i) {
          Elf64_Shdr sh; std::memcpy(&sh, buf.data() + eh.e_shoff + (size_t)i * eh.e_shentsize, sizeof(sh));
          if (sh.sh_type != SHT_SYMTAB || sh.sh_link >= eh.e_shnum) continue;
          Elf64_Shdr strsh; std::memcpy(&strsh, buf.data() + eh.e_shoff + (size_t)sh.sh_link * eh.e_shentsize, sizeof(strsh));
          const char* strs = (const char*)(buf.data() + strsh.sh_offset);
          for (size_t j = 0; j < sh.sh_size / sizeof(Elf64_Sym); ++j) {
            Elf64_Sym sym; std::memcpy(&sym, buf.data() + sh.sh_offset + j * sizeof(Elf64_Sym), sizeof(sym));
            if (sym.st_name >= strsh.sh_size) continue;
            const char* n = strs + sym.st_name;
            if (std::strcmp(n, "pass") == 0 || std::strcmp(n, "verimod_pass") == 0 || std::strcmp(n, "r2m_pass") == 0) sym_pass = sym.st_value;
            else if (std::strcmp(n, "fail") == 0 || std::strcmp(n, "verimod_fail") == 0 || std::strcmp(n, "r2m_fail") == 0) sym_fail = sym.st_value;
            else if (std::strcmp(n, "tohost_exit") == 0) sym_exit = sym.st_value;
            else if (std::strcmp(n, "handle_trap") == 0 || std::strcmp(n, "handle_exception") == 0) sym_trap = sym.st_value;
            else if (std::strcmp(n, "terminate") == 0) sym_term = sym.st_value;
            else if (std::strcmp(n, "write_tohost") == 0) sym_wth = sym.st_value;
            else if (std::strcmp(n, "tohost") == 0) sym_tohost = sym.st_value;
          }
        }
      }
    } else {
      std::memcpy(dram.ram.data(), buf.data(), std::min(buf.size(), dram.ram.size()));
    }
  }
  if (!sym_pass && !sym_fail && !sym_exit && sym_wth) sym_exit = sym_wth;
  uint64_t w_pass = dram.watch_hw(sym_pass);
  uint64_t w_fail = dram.watch_hw(sym_fail);
  uint64_t w_exit = dram.watch_hw(sym_exit);
  uint64_t w_trap = dram.watch_hw(sym_trap);
  uint64_t w_pass_va = (sym_term && w_pass >= AXI4Dram::kRamBase) ? (w_pass - AXI4Dram::kRamBase) : 0;
  uint64_t w_fail_va = (sym_term && w_fail >= AXI4Dram::kRamBase) ? (w_fail - AXI4Dram::kRamBase) : 0;

  auto* t = new VXSTop;
  t->nmi_0_0 = 0; t->nmi_0_1 = 0;
  t->io_sram_config = 0; t->io_extIntrs = 0; t->io_pll0_lock = 1;
  t->io_systemjtag_jtag_TCK = 0; t->io_systemjtag_jtag_TMS = 1; t->io_systemjtag_jtag_TDI = 0;
  t->io_systemjtag_reset = 1; t->io_systemjtag_mfr_id = 0; t->io_systemjtag_part_number = 0; t->io_systemjtag_version = 0;
  t->io_cacheable_check_req_0_valid = 0; t->io_cacheable_check_req_1_valid = 0;
  t->io_riscv_rst_vec_0 = AXI4Dram::kRamBase;
  t->io_traceCoreInterface_0_fromEncoder_enable = 1;
  t->io_traceCoreInterface_0_fromEncoder_stall = 0;
  t->imsic_axi4_awvalid = 0; t->imsic_axi4_wvalid = 0; t->imsic_axi4_bready = 1;
  t->imsic_axi4_arvalid = 0; t->imsic_axi4_rready = 1;

  bool trace_dbg = std::getenv("XS_TRACE") != nullptr;
  bool finished = false, passed = false;
  uint64_t last_pc = 0; long last_ret_cyc = -1;
  long k = 0;
  auto t0 = std::chrono::steady_clock::now();
  for (; k < max_cycles; ++k) {
    t->io_reset = (k < 50) ? 1 : 0;
    t->io_systemjtag_reset = (k < 50) ? 1 : 0;
    dram.drive(t);
    periph.drive(t);
    t->io_clock = 0; t->io_rtc_clock = 0; t->eval();
    if (k >= 50) {
      dram.sample(t);
      periph.sample(t);
      uint32_t vmask = t->io_traceCoreInterface_0_toEncoder_valid;
      uint32_t iret_all = t->io_traceCoreInterface_0_toEncoder_iretire;
      for (int g = 0; g < 3; ++g) {
        if ((vmask >> g) & 1u) {
          uint64_t pc = extract_bits150(t->io_traceCoreInterface_0_toEncoder_iaddr.data(), g * 50, 50);
          uint64_t iret = (iret_all >> (g * 8)) & 0xffu;
          if (trace_dbg && iret > 0)
            std::fprintf(stderr, "cyc=%ld g=%d pc=0x%lx iret=%lu\n", k, g, (unsigned long)pc, (unsigned long)iret);
          if (iret == 0) continue;
          last_pc = pc; last_ret_cyc = k;
          if (dram.group_hits(pc, iret, w_pass) || dram.group_hits(pc, iret, w_pass_va)) { finished = true; passed = true; break; }
          if (dram.group_hits(pc, iret, w_fail) || dram.group_hits(pc, iret, w_fail_va)) { finished = true; passed = false; break; }
          if (dram.group_hits(pc, iret, w_trap)) { finished = true; passed = false; break; }
          if (dram.group_hits(pc, iret, w_exit)) { finished = true; passed = true; break; }
        }
      }
      if (!finished) {
        uint64_t th = dram.read64(sym_tohost);
        if (th & 1ULL) { finished = true; passed = (th == 1ULL); }
      }
    }
    if (finished) break;
    t->io_clock = 1; t->io_rtc_clock = ((k & 15) == 0) ? 1 : 0; t->eval();
    if (k >= 50) { dram.edge(); periph.edge(); }
  }
  double s = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
  if (finished && passed) std::printf("*** PASSED *** after %ld cycles\n", k);
  else if (finished) std::printf("*** FAILED *** after %ld cycles (pc=0x%lx)\n", k, (unsigned long)last_pc);
  else std::printf("*** TIMEOUT *** after %ld cycles (last_pc=0x%lx at cyc=%ld crit=%u)\n", k, (unsigned long)last_pc, last_ret_cyc, (unsigned)t->io_riscv_critical_error_0);
  std::printf("VERIMOD_SIM_SECONDS=%.6f (%ld cycles, %.1f ns/cycle)\n", s, k, 1e9 * s / (k ? k : 1));
  t->final(); delete t;
  return (finished && passed) ? 0 : 1;
}
