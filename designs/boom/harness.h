// Pure C++ TileLink-C DRAM + BootROM + ELF64 + HTIF tohost/fromhost harness for BoomTile (VeriMod native mode).
// Shared identically by the Verilator RTL reference and the composed C++ model.
#pragma once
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
  static constexpr uint32_t kRamBase = 0x80000000u;
  static constexpr size_t   kRamSize = 64u << 20;   // 64 MB DRAM
  static constexpr uint32_t kRomBase = 0x00010000u;
  static constexpr size_t   kRomSize = 64u << 10;
  static constexpr int      kResetCycles = 20;

  std::vector<uint8_t> ram, rom;
  uint32_t tohost_addr = 0x80001000u;
  uint32_t fromhost_addr = 0x80001040u;
  long max_cycles = 4000000;
  long done_cycle = -1;
  uint64_t exit_tohost = 0;
  bool finished = false, passed = false;

  struct DBeat { uint8_t opcode, param, size, source, sink; uint64_t data; };
  std::deque<DBeat> d_q;
  uint8_t next_sink = 0;

  // Channel B ProbeBlock state (flushes dirty tohost/fromhost lines from L1 D-cache)
  bool b_valid = false;
  uint32_t b_addr = 0;
  bool probe_in_flight = false;
  bool tohost_cached = false;
  bool fromhost_cached = false;
  bool pending_fromhost_probe = false;
  bool pending_fromhost_write = false;
  int pending_e = 0;

  // Multi-beat Channel C tracking
  int c_beats_left = 0;
  uint32_t c_addr = 0;
  uint8_t c_op_cur = 0, c_size = 0, c_source = 0;

  // Sampled outputs from current cycle (applied in edge())
  bool s_a_valid = false, s_b_ready = false, s_c_valid = false, s_d_ready = false, s_e_valid = false;
  uint8_t s_a_op = 0, s_a_param = 0, s_a_size = 0, s_a_src = 0, s_a_mask = 0;
  uint32_t s_a_addr = 0; uint64_t s_a_data = 0;
  uint8_t s_c_op = 0, s_c_size = 0, s_c_src = 0;
  uint32_t s_c_addr = 0; uint64_t s_c_data = 0;
  long cur_k = 0;

  Harness() : ram(kRamSize, 0), rom(kRomSize, 0) {
    // BootROM at 0x10000 & 0x10040: jump to 0x80000000 (unsigned)
    auto put32 = [&](uint32_t off, uint32_t insn) { std::memcpy(&rom[off], &insn, 4); };
    for (uint32_t base : {0x0u, 0x40u}) {
      put32(base + 0, 0x00100293u);  // addi t0, x0, 1
      put32(base + 4, 0x01f29293u);  // slli t0, t0, 31  (= 0x80000000)
      put32(base + 8, 0x00028067u);  // jalr x0, 0(t0)
    }
  }

  bool load_elf(const std::string& path) {
    std::ifstream f(path, std::ios::binary);
    if (!f) { std::fprintf(stderr, "cannot open ELF: %s\n", path.c_str()); return false; }
    std::vector<uint8_t> buf((std::istreambuf_iterator<char>(f)), {});
    if (buf.size() < sizeof(Elf64_Ehdr)) return false;
    Elf64_Ehdr eh; std::memcpy(&eh, buf.data(), sizeof(eh));
    if (std::memcmp(eh.e_ident, ELFMAG, SELFMAG) != 0 || eh.e_ident[EI_CLASS] != ELFCLASS64) {
      // Fallback: raw binary at kRamBase
      if (buf.size() > kRamSize) return false;
      std::memcpy(ram.data(), buf.data(), buf.size());
      return true;
    }
    for (int i = 0; i < eh.e_phnum; ++i) {
      Elf64_Phdr ph;
      std::memcpy(&ph, buf.data() + eh.e_phoff + (size_t)i * eh.e_phentsize, sizeof(ph));
      if (ph.p_type != PT_LOAD || ph.p_memsz == 0) continue;
      uint64_t pa = ph.p_paddr ? ph.p_paddr : ph.p_vaddr;
      if (pa < kRamBase || pa - kRamBase + ph.p_memsz > kRamSize) continue;
      if (ph.p_filesz > 0) std::memcpy(&ram[pa - kRamBase], buf.data() + ph.p_offset, ph.p_filesz);
      if (ph.p_memsz > ph.p_filesz) std::memset(&ram[pa - kRamBase + ph.p_filesz], 0, ph.p_memsz - ph.p_filesz);
    }
    // Locate tohost / fromhost symbols from SHT_SYMTAB
    if (eh.e_shoff && eh.e_shnum) {
      for (int i = 0; i < eh.e_shnum; ++i) {
        Elf64_Shdr sh;
        std::memcpy(&sh, buf.data() + eh.e_shoff + (size_t)i * eh.e_shentsize, sizeof(sh));
        if (sh.sh_type != SHT_SYMTAB || sh.sh_link >= eh.e_shnum) continue;
        Elf64_Shdr strsh;
        std::memcpy(&strsh, buf.data() + eh.e_shoff + (size_t)sh.sh_link * eh.e_shentsize, sizeof(strsh));
        const char* strs = (const char*)(buf.data() + strsh.sh_offset);
        size_t nsym = sh.sh_size / sizeof(Elf64_Sym);
        for (size_t j = 0; j < nsym; ++j) {
          Elf64_Sym sym;
          std::memcpy(&sym, buf.data() + sh.sh_offset + j * sizeof(Elf64_Sym), sizeof(sym));
          if (sym.st_name < strsh.sh_size) {
            const char* name = strs + sym.st_name;
            if (std::strcmp(name, "tohost") == 0) tohost_addr = (uint32_t)sym.st_value;
            else if (std::strcmp(name, "fromhost") == 0) fromhost_addr = (uint32_t)sym.st_value;
          }
        }
      }
    }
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

  uint64_t read64(uint32_t addr) const {
    addr &= ~7u;
    if (addr >= kRamBase && addr - kRamBase + 8 <= kRamSize) {
      uint64_t v = 0; std::memcpy(&v, &ram[addr - kRamBase], 8); return v;
    }
    if (addr >= kRomBase && addr - kRomBase + 8 <= kRomSize) {
      uint64_t v = 0; std::memcpy(&v, &rom[addr - kRomBase], 8); return v;
    }
    return 0;
  }

  void write64(uint32_t addr, uint64_t data, uint8_t mask) {
    addr &= ~7u;
    if (addr >= kRamBase && addr - kRamBase + 8 <= kRamSize) {
      for (int i = 0; i < 8; ++i)
        if ((mask >> i) & 1u) ram[addr - kRamBase + i] = (uint8_t)(data >> (8 * i));
    }
  }

  void check_tohost(long k) {
    uint64_t v = read64(tohost_addr);
    if (v == 0) return;
    uint8_t dev = (uint8_t)(v >> 56);
    if (dev == 0 && (v & 1ull)) {
      finished = true;
      done_cycle = k;
      exit_tohost = v;
      passed = (v == 1ull);
      return;
    }
    // HTIF syscall or console putc: clear tohost and ack via fromhost = 1
    write64(tohost_addr, 0, 0xff);
    if ((fromhost_addr & ~63u) != (tohost_addr & ~63u)) {
      pending_fromhost_probe = true;
      pending_fromhost_write = true;
    } else {
      write64(fromhost_addr, 1, 0xff);
    }
  }

  template <class I> void drive(I& in, long k) {
    cur_k = k;
    DBeat d = d_q.empty() ? DBeat{0, 0, 0, 0, 0, 0} : d_q.front();
    in.reset = (k < kResetCycles) ? 1 : 0;
    in.auto_buffer_out_a_ready = 1;
    in.auto_buffer_out_b_valid = b_valid ? 1 : 0;
    in.auto_buffer_out_b_bits_opcode = 6;  // ProbeBlock
    in.auto_buffer_out_b_bits_param = 2;   // toN
    in.auto_buffer_out_b_bits_size = 6;    // 64B cache line
    in.auto_buffer_out_b_bits_source = 0;
    in.auto_buffer_out_b_bits_address = b_addr;
    in.auto_buffer_out_b_bits_mask = 0xff;
    in.auto_buffer_out_b_bits_corrupt = 0;
    in.auto_buffer_out_c_ready = 1;
    in.auto_buffer_out_d_valid = d_q.empty() ? 0 : 1;
    in.auto_buffer_out_d_bits_opcode = d.opcode;
    in.auto_buffer_out_d_bits_param = d.param;
    in.auto_buffer_out_d_bits_size = d.size;
    in.auto_buffer_out_d_bits_source = d.source;
    in.auto_buffer_out_d_bits_sink = d.sink;
    in.auto_buffer_out_d_bits_denied = 0;
    in.auto_buffer_out_d_bits_data = d.data;
    in.auto_buffer_out_d_bits_corrupt = 0;
    in.auto_buffer_out_e_ready = 1;
    in.auto_int_local_in_3_0 = 0;
    in.auto_int_local_in_2_0 = 0;
    in.auto_int_local_in_1_0 = 0;
    in.auto_int_local_in_1_1 = 0;
    in.auto_int_local_in_0_0 = 0;
    in.auto_hartid_in = 0;
  }

  template <class O> bool sample(const O& out, long k) {
    s_a_valid = out.auto_buffer_out_a_valid;
    s_a_op    = out.auto_buffer_out_a_bits_opcode;
    s_a_param = out.auto_buffer_out_a_bits_param;
    s_a_size  = out.auto_buffer_out_a_bits_size;
    s_a_src   = out.auto_buffer_out_a_bits_source;
    s_a_addr  = out.auto_buffer_out_a_bits_address;
    s_a_mask  = out.auto_buffer_out_a_bits_mask;
    s_a_data  = out.auto_buffer_out_a_bits_data;
    s_b_ready = out.auto_buffer_out_b_ready;
    s_c_valid = out.auto_buffer_out_c_valid;
    s_c_op    = out.auto_buffer_out_c_bits_opcode;
    s_c_size  = out.auto_buffer_out_c_bits_size;
    s_c_src   = out.auto_buffer_out_c_bits_source;
    s_c_addr  = out.auto_buffer_out_c_bits_address;
    s_c_data  = out.auto_buffer_out_c_bits_data;
    s_d_ready = out.auto_buffer_out_d_ready;
    s_e_valid = out.auto_buffer_out_e_valid;
    return finished || k >= max_cycles;
  }

  void edge() {
    if (cur_k < kResetCycles) {
      d_q.clear(); c_beats_left = 0; next_sink = 0; pending_e = 0;
      b_valid = false; probe_in_flight = false;
      return;
    }
    if (!d_q.empty() && s_d_ready) d_q.pop_front();
    if (s_e_valid && pending_e > 0) pending_e--;
    if (b_valid && s_b_ready) b_valid = false;

    // Channel C: ProbeAck(4), ProbeAckData(5), Release(6), ReleaseData(7)
    if (s_c_valid) {
      if (s_c_op == 7 || s_c_op == 5) {  // ReleaseData or ProbeAckData
        int total_beats = (s_c_size >= 3) ? (1 << (s_c_size - 3)) : 1;
        if (c_beats_left == 0) {
          c_beats_left = total_beats; c_op_cur = s_c_op;
          c_addr = s_c_addr; c_size = s_c_size; c_source = s_c_src;
        }
        int beat_idx = total_beats - c_beats_left;
        write64(c_addr + (uint32_t)beat_idx * 8u, s_c_data, 0xff);
        c_beats_left--;
        if (c_beats_left == 0) {
          if (c_op_cur == 7) {
            d_q.push_back(DBeat{6, 0, c_size, c_source, 0, 0});  // ReleaseAck
            if ((c_addr & ~63u) == (tohost_addr & ~63u)) check_tohost(cur_k);
          } else {  // ProbeAckData done
            probe_in_flight = false;
            if ((c_addr & ~63u) == (tohost_addr & ~63u)) { tohost_cached = false; check_tohost(cur_k); }
            if ((c_addr & ~63u) == (fromhost_addr & ~63u)) {
              fromhost_cached = false;
              if (pending_fromhost_write) { write64(fromhost_addr, 1, 0xff); pending_fromhost_write = false; }
            }
          }
        }
      } else if (s_c_op == 6) {  // Release (no data)
        if ((s_c_addr & ~63u) == (tohost_addr & ~63u)) tohost_cached = false;
        if ((s_c_addr & ~63u) == (fromhost_addr & ~63u)) fromhost_cached = false;
        d_q.push_back(DBeat{6, 0, s_c_size, s_c_src, 0, 0});
      } else if (s_c_op == 4) {  // ProbeAck (no data)
        probe_in_flight = false;
        if ((s_c_addr & ~63u) == (tohost_addr & ~63u)) { tohost_cached = false; check_tohost(cur_k); }
        if ((s_c_addr & ~63u) == (fromhost_addr & ~63u)) {
          fromhost_cached = false;
          if (pending_fromhost_write) { write64(fromhost_addr, 1, 0xff); pending_fromhost_write = false; }
        }
      }
    }

    // Channel A
    if (s_a_valid) {
      int beats = (s_a_size >= 3) ? (1 << (s_a_size - 3)) : 1;
      if (s_a_op == 4) {  // Get -> AccessAckData(1)
        uint32_t base = s_a_addr & ~((1u << s_a_size) - 1u);
        for (int b = 0; b < beats; ++b)
          d_q.push_back(DBeat{1, 0, s_a_size, s_a_src, 0, read64(base + (uint32_t)b * 8u)});
      } else if (s_a_op == 0 || s_a_op == 1) {  // PutFull/PutPartial -> AccessAck(0)
        write64(s_a_addr, s_a_data, s_a_mask);
        if ((s_a_addr & ~7u) == (tohost_addr & ~7u)) check_tohost(cur_k);
        d_q.push_back(DBeat{0, 0, s_a_size, s_a_src, 0, 0});
      } else if (s_a_op == 6) {  // AcquireBlock -> GrantData(5)
        uint32_t base = s_a_addr & ~((1u << s_a_size) - 1u);
        if ((base & ~63u) == (tohost_addr & ~63u)) tohost_cached = true;
        if ((base & ~63u) == (fromhost_addr & ~63u)) fromhost_cached = true;
        uint8_t sink = next_sink++ & 7u;
        uint8_t grant_param = (s_a_param == 0) ? 1 : 0;  // NtoB->toB(1), NtoT/BtoT->toT(0)
        pending_e++;
        for (int b = 0; b < beats; ++b)
          d_q.push_back(DBeat{5, grant_param, s_a_size, s_a_src, sink, read64(base + (uint32_t)b * 8u)});
      } else if (s_a_op == 7) {  // AcquirePerm -> Grant(4)
        if ((s_a_addr & ~63u) == (tohost_addr & ~63u)) tohost_cached = true;
        if ((s_a_addr & ~63u) == (fromhost_addr & ~63u)) fromhost_cached = true;
        uint8_t sink = next_sink++ & 7u;
        pending_e++;
        d_q.push_back(DBeat{4, 0, s_a_size, s_a_src, sink, 0});
      }
    }

    // Periodic probe of tohost (only when no GrantAck/Probe/Release is in flight!)
    if (pending_e == 0 && !probe_in_flight && !b_valid && c_beats_left == 0 && d_q.empty()) {
      if (pending_fromhost_probe) {
        b_valid = true; b_addr = fromhost_addr & ~63u;
        probe_in_flight = true; pending_fromhost_probe = false;
      } else if ((cur_k & 511) == 0 && cur_k >= 256) {
        b_valid = true; b_addr = tohost_addr & ~63u;
        probe_in_flight = true;
      }
    }
  }

  void report() const {
    if (finished && passed) std::printf("*** PASSED *** after %ld cycles\n", done_cycle);
    else if (finished) std::printf("*** FAILED *** (tohost=0x%llx) after %ld cycles\n", (unsigned long long)exit_tohost, done_cycle);
    else std::printf("*** TIMEOUT *** after %ld cycles\n", cur_k);
  }
};
