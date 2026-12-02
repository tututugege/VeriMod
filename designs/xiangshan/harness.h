// Pure C++ TileLink-C (256-bit) DRAM + TileLink-UL (64-bit) MMIO + ELF64 + N-Trace/tohost harness for XiangShan XSTile.
// Shared identically by the Verilator RTL reference (VXSTile) and the composed pure-C++ VeriMod model (Tile).
#pragma once
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <elf.h>
#include <fstream>
#include <string>
#include <vector>

struct Harness {
  static constexpr uint64_t kRamBase = 0x80000000ULL;
  static constexpr size_t   kRamSize = 64ULL << 20;   // 64 MB DRAM
  static constexpr int      kResetCycles = 50;

  std::vector<uint8_t> ram;
  uint64_t sym_pass = 0, sym_fail = 0, sym_tohost = 0x80001000ULL;
  uint64_t sym_exit = 0, sym_trap = 0, sym_term = 0, sym_wth = 0;
  uint64_t w_pass = 0, w_fail = 0, w_exit = 0, w_trap = 0;
  uint64_t w_pass_va = 0, w_fail_va = 0;

  long max_cycles = 4000000;
  long done_cycle = -1;
  long last_ret_cyc = -1;
  uint64_t last_pc = 0;
  uint8_t last_crit = 0;
  bool finished = false, passed = false, trace_dbg = false;

  // 256-bit TileLink-C Channel D response beat
  struct MemDBeat {
    uint8_t opcode, param, size, sink;
    uint16_t source;
    uint64_t data[4];
  };
  std::deque<MemDBeat> mem_dq;
  uint8_t next_sink = 0;

  // Multi-beat Channel A (PutFull/PutPartial > 32B) and Channel C (ReleaseData / ProbeAckData) tracking
  int a_beats_left = 0;
  uint64_t a_base_addr = 0;
  uint8_t a_op_cur = 0, a_size_cur = 0;
  uint16_t a_src_cur = 0;

  int c_beats_left = 0;
  uint64_t c_base_addr = 0;
  uint8_t c_op_cur = 0, c_size_cur = 0;
  uint16_t c_src_cur = 0;

  // 64-bit TileLink-UL MMIO Channel D response beat
  struct MmioDBeat {
    uint8_t opcode, size, source;
    uint64_t data;
  };
  std::deque<MmioDBeat> mmio_dq;

  // Sampled pre-edge signals
  bool s_ma_valid = false, s_mc_valid = false, s_md_ready = false, s_me_valid = false;
  uint8_t s_ma_op = 0, s_ma_param = 0, s_ma_size = 0;
  uint16_t s_ma_src = 0;
  uint64_t s_ma_addr = 0;
  uint32_t s_ma_mask = 0;
  uint64_t s_ma_data[4]{};

  uint8_t s_mc_op = 0, s_mc_size = 0;
  uint16_t s_mc_src = 0;
  uint64_t s_mc_addr = 0;
  uint64_t s_mc_data[4]{};

  bool s_pa_valid = false, s_pd_ready = false;
  uint8_t s_pa_op = 0, s_pa_size = 0, s_pa_src = 0, s_pa_mask = 0;
  uint64_t s_pa_addr = 0, s_pa_data = 0;

  long cur_k = 0;

  Harness() : ram(kRamSize, 0) {
    trace_dbg = std::getenv("XS_TRACE") != nullptr;
  }

  // Uniform 256-bit helpers for both Verilator VlWide<8> and VeriMod llmcpp::BV<256>
  template <class T> static inline void read256(const T& src, uint64_t out[4]) {
    if constexpr (requires { src.w[0]; }) {
      for (int i = 0; i < 4; ++i) out[i] = src.w[i];
    } else {
      for (int i = 0; i < 4; ++i)
        out[i] = (uint64_t)src[2 * i] | ((uint64_t)src[2 * i + 1] << 32);
    }
  }
  template <class T> static inline void write256(T& dst, const uint64_t in[4]) {
    if constexpr (requires { dst.w[0]; }) {
      for (int i = 0; i < 4; ++i) dst.w[i] = in[i];
    } else {
      for (int i = 0; i < 4; ++i) {
        dst[2 * i]     = (uint32_t)(in[i] & 0xffffffffu);
        dst[2 * i + 1] = (uint32_t)(in[i] >> 32);
      }
    }
  }

  void read32B(uint64_t addr, uint64_t out[4]) const {
    addr &= ~31ULL;
    if (addr >= kRamBase && addr - kRamBase + 32 <= kRamSize) {
      std::memcpy(out, &ram[addr - kRamBase], 32);
    } else {
      out[0] = out[1] = out[2] = out[3] = 0;
    }
  }

  void write32B(uint64_t addr, const uint64_t in[4], uint32_t mask) {
    addr &= ~31ULL;
    if (addr < kRamBase || addr - kRamBase + 32 > kRamSize) return;
    uint8_t bytes[32];
    std::memcpy(bytes, in, 32);
    uint8_t* dst = &ram[addr - kRamBase];
    if (mask == 0xffffffffu) {
      std::memcpy(dst, bytes, 32);
    } else {
      for (int i = 0; i < 32; ++i)
        if ((mask >> i) & 1u) dst[i] = bytes[i];
    }
  }

  uint64_t read64(uint64_t addr) const {
    addr &= ~7ULL;
    if (addr >= kRamBase && addr - kRamBase + 8 <= kRamSize) {
      uint64_t v = 0; std::memcpy(&v, &ram[addr - kRamBase], 8); return v;
    }
    return 0;
  }

  void write64(uint64_t addr, uint64_t data, uint8_t mask) {
    addr &= ~7ULL;
    if (addr < kRamBase || addr - kRamBase + 8 > kRamSize) return;
    uint8_t* dst = &ram[addr - kRamBase];
    for (int i = 0; i < 8; ++i)
      if ((mask >> i) & 1u) dst[i] = (uint8_t)(data >> (8 * i));
  }

  uint16_t read16(uint64_t addr) const {
    if (addr >= kRamBase && addr - kRamBase + 2 <= kRamSize) {
      uint16_t v = 0; std::memcpy(&v, &ram[addr - kRamBase], 2); return v;
    }
    return 0;
  }

  bool load_elf(const std::string& path) {
    std::ifstream f(path, std::ios::binary);
    if (!f) { std::fprintf(stderr, "cannot open ELF: %s\n", path.c_str()); return false; }
    std::vector<uint8_t> buf((std::istreambuf_iterator<char>(f)), {});
    if (buf.size() < sizeof(Elf64_Ehdr)) return false;
    Elf64_Ehdr eh; std::memcpy(&eh, buf.data(), sizeof(eh));
    if (std::memcmp(eh.e_ident, ELFMAG, SELFMAG) == 0 && eh.e_ident[EI_CLASS] == ELFCLASS64) {
      for (int i = 0; i < eh.e_phnum; ++i) {
        Elf64_Phdr ph;
        std::memcpy(&ph, buf.data() + eh.e_phoff + (size_t)i * eh.e_phentsize, sizeof(ph));
        if (ph.p_type != PT_LOAD || ph.p_memsz == 0) continue;
        uint64_t pa = ph.p_paddr ? ph.p_paddr : ph.p_vaddr;
        if (pa < kRamBase || pa - kRamBase + ph.p_memsz > kRamSize) continue;
        if (ph.p_filesz > 0) std::memcpy(&ram[pa - kRamBase], buf.data() + ph.p_offset, ph.p_filesz);
        if (ph.p_memsz > ph.p_filesz) std::memset(&ram[pa - kRamBase + ph.p_filesz], 0, ph.p_memsz - ph.p_filesz);
      }
      if (eh.e_shoff && eh.e_shnum) {
        for (int i = 0; i < eh.e_shnum; ++i) {
          Elf64_Shdr sh;
          std::memcpy(&sh, buf.data() + eh.e_shoff + (size_t)i * eh.e_shentsize, sizeof(sh));
          if (sh.sh_type != SHT_SYMTAB || sh.sh_link >= eh.e_shnum) continue;
          Elf64_Shdr strsh;
          std::memcpy(&strsh, buf.data() + eh.e_shoff + (size_t)sh.sh_link * eh.e_shentsize, sizeof(strsh));
          const char* strs = (const char*)(buf.data() + strsh.sh_offset);
          for (size_t j = 0; j < sh.sh_size / sizeof(Elf64_Sym); ++j) {
            Elf64_Sym sym;
            std::memcpy(&sym, buf.data() + sh.sh_offset + j * sizeof(Elf64_Sym), sizeof(sym));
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
      std::memcpy(ram.data(), buf.data(), std::min(buf.size(), ram.size()));
    }
    if (!sym_pass && !sym_fail && !sym_exit && sym_wth) sym_exit = sym_wth;
    w_pass = sym_pass; w_fail = sym_fail; w_exit = sym_exit; w_trap = sym_trap;
    w_pass_va = (sym_term && w_pass >= kRamBase) ? (w_pass - kRamBase) : 0;
    w_fail_va = (sym_term && w_fail >= kRamBase) ? (w_fail - kRamBase) : 0;
    return true;
  }

  bool load(int argc, char** argv) {
    std::string prog;
    for (int i = 1; i < argc; ++i) {
      std::string a = argv[i];
      if (a.rfind("+max-cycles=", 0) == 0) max_cycles = std::stol(a.substr(12));
      else if (a.rfind("+loadmem=", 0) == 0) prog = a.substr(9);
      else if (a[0] != '+' && a[0] != '-') prog = a;
    }
    if (prog.empty()) { std::fprintf(stderr, "usage: sim [+max-cycles=N] <elf>\n"); return false; }
    return load_elf(prog);
  }

  // XiangShan kunminghu-v2 N-Trace group matcher (iaddr = start PC, iretire = 7-bit retired halfwords).
  bool group_hits(uint64_t pc, uint64_t iret, uint64_t tgt) const {
    if (!tgt || iret == 0) return false;
    if (pc == tgt) return true;
    uint64_t hi = pc + iret * 2;
    if (tgt < pc || tgt >= hi) return false;
    if (pc < kRamBase || pc >= kRamBase + kRamSize) return true;
    uint64_t a = pc;
    for (int step = 0; step < 32 && a < hi; ++step) {
      if (a == tgt) return true;
      uint16_t h = read16(a);
      bool is4 = (h & 3u) == 3u;
      bool is_uncond_jmp = is4
        ? ((h & 0x7fu) == 0x6fu || (h & 0x7fu) == 0x67u)
        : (((h & 0xe003u) == 0xa001u) || ((h & 0xf07fu) == 0x8002u) || ((h & 0xf07fu) == 0x9002u));
      if (is_uncond_jmp) return false;
      a += is4 ? 4 : 2;
    }
    return false;
  }

  template <class I> void drive(I& in, long k) {
    cur_k = k;
    static constexpr uint64_t kZero4[4] = {0, 0, 0, 0};

    in.reset = (k < kResetCycles) ? 1 : 0;
    in.io_hartId = 0;
    in.io_reset_vector = kRamBase;
    in.io_l3Miss = 0;
    in.io_msiInfo_valid = 0;
    in.io_msiInfo_bits = 0;
    in.io_clintTime_valid = 1;
    in.io_clintTime_bits = (uint64_t)(k / 16);
    in.io_traceCoreInterface_fromEncoder_enable = 1;
    in.io_traceCoreInterface_fromEncoder_stall = 0;

    // Interrupts & DFT tied low
    in.auto_l2top_inner_nmi_int_in_0 = 0;
    in.auto_l2top_inner_nmi_int_in_1 = 0;
    in.auto_l2top_inner_plic_int_in_0_0 = 0;
    in.auto_l2top_inner_plic_int_in_1_0 = 0;
    in.auto_l2top_inner_debug_int_in_0 = 0;
    in.auto_l2top_inner_clint_int_in_0 = 0;
    in.auto_l2top_inner_clint_int_in_1 = 0;
    in.io_dft_ram_hold = 0;
    in.io_dft_ram_bypass = 0;
    in.io_dft_ram_bp_clken = 0;
    in.io_dft_ram_aux_clk = 0;
    in.io_dft_ram_aux_ckbp = 0;
    in.io_dft_ram_mcp_hold = 0;
    in.io_dft_ram_ctl = 0;
    in.io_dft_cgen = 0;
    in.io_dft_reset_lgc_rst_n = 0;
    in.io_dft_reset_mode = 0;
    in.io_dft_reset_scan_mode = 0;

    // L2 TP meta port (no L3 TP store)
    in.auto_l2top_inner_l2cache_tpmeta_sink_in_valid = 0;
    in.auto_l2top_inner_l2cache_tpmeta_sink_in_bits_hartid = 0;
    in.auto_l2top_inner_l2cache_tpmeta_sink_in_bits_rawData_0 = 0;
    in.auto_l2top_inner_l2cache_tpmeta_sink_in_bits_rawData_1 = 0;
    in.auto_l2top_inner_l2cache_tpmeta_sink_in_bits_rawData_2 = 0;
    in.auto_l2top_inner_l2cache_tpmeta_sink_in_bits_rawData_3 = 0;
    in.auto_l2top_inner_l2cache_tpmeta_sink_in_bits_rawData_4 = 0;
    in.auto_l2top_inner_l2cache_tpmeta_sink_in_bits_rawData_5 = 0;
    in.auto_l2top_inner_l2cache_tpmeta_sink_in_bits_rawData_6 = 0;
    in.auto_l2top_inner_l2cache_tpmeta_sink_in_bits_rawData_7 = 0;
    in.auto_l2top_inner_l2cache_tpmeta_sink_in_bits_rawData_8 = 0;
    in.auto_l2top_inner_l2cache_tpmeta_sink_in_bits_rawData_9 = 0;
    in.auto_l2top_inner_l2cache_tpmeta_sink_in_bits_rawData_10 = 0;
    in.auto_l2top_inner_l2cache_tpmeta_sink_in_bits_rawData_11 = 0;
    in.auto_l2top_inner_l2cache_tpmeta_source_out_ready = 1;

    // TileLink-C Memory Port (256-bit)
    in.auto_l2top_inner_memory_port_out_a_ready = 1;
    in.auto_l2top_inner_memory_port_out_b_valid = 0;
    in.auto_l2top_inner_memory_port_out_b_bits_opcode = 0;
    in.auto_l2top_inner_memory_port_out_b_bits_param = 0;
    in.auto_l2top_inner_memory_port_out_b_bits_size = 0;
    in.auto_l2top_inner_memory_port_out_b_bits_address = 0;
    in.auto_l2top_inner_memory_port_out_b_bits_mask = 0;
    write256(in.auto_l2top_inner_memory_port_out_b_bits_data, kZero4);
    in.auto_l2top_inner_memory_port_out_b_bits_corrupt = 0;
    in.auto_l2top_inner_memory_port_out_c_ready = 1;
    in.auto_l2top_inner_memory_port_out_e_ready = 1;

    if (!mem_dq.empty()) {
      const auto& d = mem_dq.front();
      in.auto_l2top_inner_memory_port_out_d_valid = 1;
      in.auto_l2top_inner_memory_port_out_d_bits_opcode = d.opcode;
      in.auto_l2top_inner_memory_port_out_d_bits_param = d.param;
      in.auto_l2top_inner_memory_port_out_d_bits_size = d.size;
      in.auto_l2top_inner_memory_port_out_d_bits_source = d.source;
      in.auto_l2top_inner_memory_port_out_d_bits_sink = d.sink;
      in.auto_l2top_inner_memory_port_out_d_bits_denied = 0;
      in.auto_l2top_inner_memory_port_out_d_bits_echo_blockisdirty = 0;
      write256(in.auto_l2top_inner_memory_port_out_d_bits_data, d.data);
      in.auto_l2top_inner_memory_port_out_d_bits_corrupt = 0;
    } else {
      in.auto_l2top_inner_memory_port_out_d_valid = 0;
      in.auto_l2top_inner_memory_port_out_d_bits_opcode = 0;
      in.auto_l2top_inner_memory_port_out_d_bits_param = 0;
      in.auto_l2top_inner_memory_port_out_d_bits_size = 0;
      in.auto_l2top_inner_memory_port_out_d_bits_source = 0;
      in.auto_l2top_inner_memory_port_out_d_bits_sink = 0;
      in.auto_l2top_inner_memory_port_out_d_bits_denied = 0;
      in.auto_l2top_inner_memory_port_out_d_bits_echo_blockisdirty = 0;
      write256(in.auto_l2top_inner_memory_port_out_d_bits_data, kZero4);
      in.auto_l2top_inner_memory_port_out_d_bits_corrupt = 0;
    }

    // TileLink-UL MMIO Port (64-bit)
    in.auto_l2top_inner_mmio_port_out_a_ready = 1;
    if (!mmio_dq.empty()) {
      const auto& d = mmio_dq.front();
      in.auto_l2top_inner_mmio_port_out_d_valid = 1;
      in.auto_l2top_inner_mmio_port_out_d_bits_opcode = d.opcode;
      in.auto_l2top_inner_mmio_port_out_d_bits_param = 0;
      in.auto_l2top_inner_mmio_port_out_d_bits_size = d.size;
      in.auto_l2top_inner_mmio_port_out_d_bits_source = d.source;
      in.auto_l2top_inner_mmio_port_out_d_bits_sink = 0;
      in.auto_l2top_inner_mmio_port_out_d_bits_denied = 0;
      in.auto_l2top_inner_mmio_port_out_d_bits_data = d.data;
      in.auto_l2top_inner_mmio_port_out_d_bits_corrupt = 0;
    } else {
      in.auto_l2top_inner_mmio_port_out_d_valid = 0;
      in.auto_l2top_inner_mmio_port_out_d_bits_opcode = 0;
      in.auto_l2top_inner_mmio_port_out_d_bits_param = 0;
      in.auto_l2top_inner_mmio_port_out_d_bits_size = 0;
      in.auto_l2top_inner_mmio_port_out_d_bits_source = 0;
      in.auto_l2top_inner_mmio_port_out_d_bits_sink = 0;
      in.auto_l2top_inner_mmio_port_out_d_bits_denied = 0;
      in.auto_l2top_inner_mmio_port_out_d_bits_data = 0;
      in.auto_l2top_inner_mmio_port_out_d_bits_corrupt = 0;
    }
  }

  template <class O> bool sample(const O& out, long k) {
    s_ma_valid = out.auto_l2top_inner_memory_port_out_a_valid;
    s_ma_op    = out.auto_l2top_inner_memory_port_out_a_bits_opcode;
    s_ma_param = out.auto_l2top_inner_memory_port_out_a_bits_param;
    s_ma_size  = out.auto_l2top_inner_memory_port_out_a_bits_size;
    s_ma_src   = out.auto_l2top_inner_memory_port_out_a_bits_source;
    s_ma_addr  = out.auto_l2top_inner_memory_port_out_a_bits_address;
    s_ma_mask  = out.auto_l2top_inner_memory_port_out_a_bits_mask;
    read256(out.auto_l2top_inner_memory_port_out_a_bits_data, s_ma_data);

    s_mc_valid = out.auto_l2top_inner_memory_port_out_c_valid;
    s_mc_op    = out.auto_l2top_inner_memory_port_out_c_bits_opcode;
    s_mc_size  = out.auto_l2top_inner_memory_port_out_c_bits_size;
    s_mc_src   = out.auto_l2top_inner_memory_port_out_c_bits_source;
    s_mc_addr  = out.auto_l2top_inner_memory_port_out_c_bits_address;
    read256(out.auto_l2top_inner_memory_port_out_c_bits_data, s_mc_data);

    s_md_ready = out.auto_l2top_inner_memory_port_out_d_ready;
    s_me_valid = out.auto_l2top_inner_memory_port_out_e_valid;

    s_pa_valid = out.auto_l2top_inner_mmio_port_out_a_valid;
    s_pa_op    = out.auto_l2top_inner_mmio_port_out_a_bits_opcode;
    s_pa_size  = out.auto_l2top_inner_mmio_port_out_a_bits_size;
    s_pa_src   = out.auto_l2top_inner_mmio_port_out_a_bits_source;
    s_pa_addr  = out.auto_l2top_inner_mmio_port_out_a_bits_address;
    s_pa_mask  = out.auto_l2top_inner_mmio_port_out_a_bits_mask;
    s_pa_data  = out.auto_l2top_inner_mmio_port_out_a_bits_data;
    s_pd_ready = out.auto_l2top_inner_mmio_port_out_d_ready;

    last_crit = out.io_cpu_crtical_error;

    if (k >= kResetCycles && !finished) {
      const bool gv[3] = {
        (bool)(out.io_traceCoreInterface_toEncoder_groups_0_valid & 1),
        (bool)(out.io_traceCoreInterface_toEncoder_groups_1_valid & 1),
        (bool)(out.io_traceCoreInterface_toEncoder_groups_2_valid & 1),
      };
      const uint64_t gpc[3] = {
        (uint64_t)out.io_traceCoreInterface_toEncoder_groups_0_bits_iaddr,
        (uint64_t)out.io_traceCoreInterface_toEncoder_groups_1_bits_iaddr,
        (uint64_t)out.io_traceCoreInterface_toEncoder_groups_2_bits_iaddr,
      };
      const uint64_t giret[3] = {
        (uint64_t)out.io_traceCoreInterface_toEncoder_groups_0_bits_iretire,
        (uint64_t)out.io_traceCoreInterface_toEncoder_groups_1_bits_iretire,
        (uint64_t)out.io_traceCoreInterface_toEncoder_groups_2_bits_iretire,
      };
      for (int g = 0; g < 3; ++g) {
        if (!gv[g] || giret[g] == 0) continue;
        if (trace_dbg)
          std::fprintf(stderr, "cyc=%ld g=%d pc=0x%lx iret=%lu\n", k, g, (unsigned long)gpc[g], (unsigned long)giret[g]);
        last_pc = gpc[g]; last_ret_cyc = k;
        if (group_hits(gpc[g], giret[g], w_pass) || group_hits(gpc[g], giret[g], w_pass_va)) { finished = true; passed = true; done_cycle = k; break; }
        if (group_hits(gpc[g], giret[g], w_fail) || group_hits(gpc[g], giret[g], w_fail_va)) { finished = true; passed = false; done_cycle = k; break; }
        if (group_hits(gpc[g], giret[g], w_trap)) { finished = true; passed = false; done_cycle = k; break; }
        if (group_hits(gpc[g], giret[g], w_exit)) { finished = true; passed = true; done_cycle = k; break; }
      }
      if (!finished) {
        uint64_t th = read64(sym_tohost);
        if (th & 1ULL) { finished = true; passed = (th == 1ULL); done_cycle = k; }
      }
    }
    return finished || k >= max_cycles;
  }

  void edge() {
    if (cur_k < kResetCycles) {
      mem_dq.clear(); mmio_dq.clear();
      a_beats_left = 0; c_beats_left = 0; next_sink = 0;
      return;
    }

    if (!mem_dq.empty() && s_md_ready) mem_dq.pop_front();
    if (!mmio_dq.empty() && s_pd_ready) mmio_dq.pop_front();

    // TileLink-C Memory Channel C: Release(6), ReleaseData(7), ProbeAck(4), ProbeAckData(5)
    if (s_mc_valid) {
      if (s_mc_op == 7 || s_mc_op == 5) {
        int total_beats = (s_mc_size >= 5) ? (1 << (s_mc_size - 5)) : 1;
        if (c_beats_left == 0) {
          c_beats_left = total_beats; c_op_cur = s_mc_op;
          c_base_addr = s_mc_addr & ~((1ULL << std::max<int>(s_mc_size, 5)) - 1ULL);
          c_size_cur = s_mc_size; c_src_cur = s_mc_src;
        }
        int beat_idx = total_beats - c_beats_left;
        write32B(c_base_addr + (uint64_t)beat_idx * 32ULL, s_mc_data, 0xffffffffu);
        c_beats_left--;
        if (c_beats_left == 0 && c_op_cur == 7) {
          MemDBeat d{}; d.opcode = 6; d.size = c_size_cur; d.source = c_src_cur;  // ReleaseAck
          mem_dq.push_back(d);
        }
      } else if (s_mc_op == 6) {
        MemDBeat d{}; d.opcode = 6; d.size = s_mc_size; d.source = s_mc_src;  // ReleaseAck
        mem_dq.push_back(d);
      }
    }

    // TileLink-C Memory Channel A
    if (s_ma_valid) {
      int beats = (s_ma_size >= 5) ? (1 << (s_ma_size - 5)) : 1;
      uint64_t aligned = s_ma_addr & ~((1ULL << std::max<int>(s_ma_size, 5)) - 1ULL);
      if (s_ma_op == 4) {  // Get -> AccessAckData(1)
        for (int b = 0; b < beats; ++b) {
          MemDBeat d{}; d.opcode = 1; d.size = s_ma_size; d.source = s_ma_src;
          read32B(aligned + (uint64_t)b * 32ULL, d.data);
          mem_dq.push_back(d);
        }
      } else if (s_ma_op == 0 || s_ma_op == 1) {  // PutFullData / PutPartialData -> AccessAck(0)
        if (a_beats_left == 0) {
          a_beats_left = beats; a_op_cur = s_ma_op;
          a_base_addr = aligned; a_size_cur = s_ma_size; a_src_cur = s_ma_src;
        }
        int beat_idx = beats - a_beats_left;
        write32B(a_base_addr + (uint64_t)beat_idx * 32ULL, s_ma_data, s_ma_mask);
        a_beats_left--;
        if (a_beats_left == 0) {
          MemDBeat d{}; d.opcode = 0; d.size = a_size_cur; d.source = a_src_cur;
          mem_dq.push_back(d);
        }
      } else if (s_ma_op == 5) {  // Hint -> HintAck(2)
        MemDBeat d{}; d.opcode = 2; d.size = s_ma_size; d.source = s_ma_src;
        mem_dq.push_back(d);
      } else if (s_ma_op == 6) {  // AcquireBlock -> GrantData(5)
        uint8_t sink = next_sink++ & 63u;
        uint8_t gparam = (s_ma_param == 0) ? 1 : 0;  // NtoB->toB(1), NtoT/BtoT->toT(0)
        for (int b = 0; b < beats; ++b) {
          MemDBeat d{}; d.opcode = 5; d.param = gparam; d.size = s_ma_size; d.source = s_ma_src; d.sink = sink;
          read32B(aligned + (uint64_t)b * 32ULL, d.data);
          mem_dq.push_back(d);
        }
      } else if (s_ma_op == 7) {  // AcquirePerm -> Grant(4)
        uint8_t sink = next_sink++ & 63u;
        MemDBeat d{}; d.opcode = 4; d.param = 0; d.size = s_ma_size; d.source = s_ma_src; d.sink = sink;
        mem_dq.push_back(d);
      }
    }

    // TileLink-UL MMIO Channel A (64-bit): CLINT mtime + stub peripherals
    if (s_pa_valid) {
      if (s_pa_op == 4) {  // Get -> AccessAckData(1)
        uint64_t val = 0;
        if ((s_pa_addr & ~7ULL) == 0x3800bff8ULL) val = (uint64_t)(cur_k / 16);
        mmio_dq.push_back(MmioDBeat{1, s_pa_size, s_pa_src, val});
      } else if (s_pa_op == 0 || s_pa_op == 1) {  // PutFull / PutPartial -> AccessAck(0)
        mmio_dq.push_back(MmioDBeat{0, s_pa_size, s_pa_src, 0});
      } else {
        mmio_dq.push_back(MmioDBeat{1, s_pa_size, s_pa_src, 0});
      }
    }
  }

  void report() const {
    if (finished && passed) std::printf("*** PASSED *** after %ld cycles\n", done_cycle);
    else if (finished) std::printf("*** FAILED *** after %ld cycles (pc=0x%lx)\n", done_cycle, (unsigned long)last_pc);
    else std::printf("*** TIMEOUT *** after %ld cycles (last_pc=0x%lx at cyc=%ld crit=%u)\n",
                     cur_k, (unsigned long)last_pc, last_ret_cyc, (unsigned)last_crit);
  }
};
