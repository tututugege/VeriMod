// Pure C++ TileLink-C Linux SoC Harness for BoomTile (BootROM + 256MB DRAM + CLINT + NS16550A UART + SiFive Test)
#pragma once
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <fstream>
#include <string>
#include <vector>

struct Harness {
  static constexpr uint32_t kRamBase   = 0x80000000u;
  static constexpr size_t   kRamSize   = 256u << 20;   // 256 MB DRAM
  static constexpr uint32_t kRomBase   = 0x00010000u;
  static constexpr size_t   kRomSize   = 64u << 10;
  static constexpr uint32_t kTestBase  = 0x00100000u;  // sifive,test0 (finisher)
  static constexpr uint32_t kClintBase = 0x02000000u;  // riscv,clint0
  static constexpr uint32_t kUartBase  = 0x10020000u;  // ns16550a (matches BoomTile PMA!)
  static constexpr int      kResetCycles = 20;

  std::vector<uint8_t> ram, rom;
  long max_cycles = 200000000L; // default 200M cycles
  long cur_k = 0;
  bool finished = false, passed = false;
  std::string stop_reason;

  // CLINT state
  uint32_t msip = 0;
  uint64_t mtimecmp = ~0ull;
  uint64_t mtime_div = 1; // mtime = cur_k / mtime_div

  // NS16550A UART state
  uint8_t uart_ier = 0, uart_fcr = 0, uart_lcr = 0, uart_mcr = 0, uart_scr = 0;
  uint8_t uart_dll = 0, uart_dlm = 0;
  std::deque<uint8_t> rx_q;
  std::string tx_tail;
  int auto_stage = 0;
  long auto_delay_until = 0;
  bool interactive_auto = true;

  // TileLink-C Channel D / C / E state
  struct DBeat { uint8_t opcode, param, size, source, sink; uint64_t data; };
  std::deque<DBeat> d_q;
  uint8_t next_sink = 0;
  int c_beats_left = 0;
  uint32_t c_addr = 0;
  uint8_t c_op_cur = 0, c_size = 0, c_source = 0;

  // Sampled outputs
  bool s_a_valid = false, s_b_ready = false, s_c_valid = false, s_d_ready = false, s_e_valid = false;
  uint8_t s_a_op = 0, s_a_param = 0, s_a_size = 0, s_a_src = 0, s_a_mask = 0;
  uint32_t s_a_addr = 0; uint64_t s_a_data = 0;
  uint8_t s_c_op = 0, s_c_size = 0, s_c_src = 0;
  uint32_t s_c_addr = 0; uint64_t s_c_data = 0;

  Harness() : ram(kRamSize, 0), rom(kRomSize, 0) {
    // BootROM at 0x10000 & 0x10040:
    //   a0 = 0 (hartid)
    //   a1 = 0x0000000082200000 (DTB address, zero-extended!)
    //   t0 = 0x0000000080000000 (OpenSBI entry, zero-extended!)
    //   jalr x0, 0(t0)
    auto put32 = [&](uint32_t off, uint32_t insn) { std::memcpy(&rom[off], &insn, 4); };
    for (uint32_t base : {0x0u, 0x40u}) {
      put32(base +  0, 0x00000513u);  // addi a0, x0, 0
      put32(base +  4, 0x000825b7u);  // lui  a1, 0x82
      put32(base +  8, 0x20058593u);  // addi a1, a1, 0x200   (= 0x82200)
      put32(base + 12, 0x00c59593u);  // slli a1, a1, 12      (= 0x82200000)
      put32(base + 16, 0x00100293u);  // addi t0, x0, 1
      put32(base + 20, 0x01f29293u);  // slli t0, t0, 31      (= 0x80000000)
      put32(base + 24, 0x00028067u);  // jalr x0, 0(t0)
    }
  }

  bool load_bin_at(const std::string& path, uint32_t off) {
    std::ifstream f(path, std::ios::binary);
    if (!f) { std::fprintf(stderr, "cannot open: %s\n", path.c_str()); return false; }
    std::vector<uint8_t> buf((std::istreambuf_iterator<char>(f)), {});
    if ((size_t)off + buf.size() > kRamSize) {
      std::fprintf(stderr, "image too large at 0x%x: %zu bytes\n", off, buf.size());
      return false;
    }
    std::memcpy(&ram[off], buf.data(), buf.size());
    std::fprintf(stderr, "[boot] loaded %s (%zu bytes) -> 0x%08x\n", path.c_str(), buf.size(), kRamBase + off);
    return true;
  }

  bool load(int argc, char** argv) {
    std::string fw = "/home/houruyao/rv64spec/linux_rv64gc/fw_jump.bin";
    std::string img = "/home/houruyao/rv64spec/linux_rv64gc/Image";
    std::string dtb = "runs/boom_linux/boom.dtb";
    std::string rfs = "/home/houruyao/rv64spec/linux_rv64gc/rootfs.cpio";
    for (int i = 1; i < argc; ++i) {
      std::string a = argv[i];
      if (a.rfind("+max-cycles=", 0) == 0) max_cycles = std::stol(a.substr(12));
      else if (a.rfind("+fw=", 0) == 0) fw = a.substr(4);
      else if (a.rfind("+img=", 0) == 0) img = a.substr(5);
      else if (a.rfind("+dtb=", 0) == 0) dtb = a.substr(5);
      else if (a.rfind("+rfs=", 0) == 0) rfs = a.substr(5);
      else if (a.rfind("+mtime-div=", 0) == 0) mtime_div = std::stoull(a.substr(11));
      else if (a == "+no-auto") interactive_auto = false;
    }
    if (!load_bin_at(fw,  0x00000000u)) return false;
    if (!load_bin_at(img, 0x00200000u)) return false;
    if (!load_bin_at(dtb, 0x02200000u)) return false;
    if (!load_bin_at(rfs, 0x04400000u)) return false;
    return true;
  }

  uint64_t mtime_now() const { return (uint64_t)cur_k / (mtime_div ? mtime_div : 1ull); }

  void push_rx(const char* s) {
    while (*s) rx_q.push_back((uint8_t)*s++);
  }

  long stop_after_cycle = -1;

  void on_uart_tx(uint8_t ch) {
    std::fputc(ch, stdout);
    std::fflush(stdout);
    tx_tail.push_back((char)ch);
    if (tx_tail.size() > 512) tx_tail.erase(0, tx_tail.size() - 512);
    if (!interactive_auto) return;
    if (auto_stage == 0 && tx_tail.find("login:") != std::string::npos) {
      auto_stage = 1;
      auto_delay_until = cur_k + 200000;
      tx_tail.clear();
      std::fprintf(stderr, "\n[boot] >>> Reached login prompt at cycle %ld! Auto-logging in as root...\n", cur_k);
    } else if (auto_stage == 2 && tx_tail.size() >= 2 && tx_tail.compare(tx_tail.size() - 2, 2, "# ") == 0) {
      auto_stage = 3;
      auto_delay_until = cur_k + 200000;
      tx_tail.clear();
      std::fprintf(stderr, "\n[boot] >>> Reached shell prompt at cycle %ld! Running smoke commands...\n", cur_k);
    } else if (auto_stage == 4 && tx_tail.find("BOOM_LINUX_BOOT_SUCCESS") != std::string::npos && stop_after_cycle < 0) {
      stop_after_cycle = cur_k + 300000;
      std::fprintf(stderr, "\n[boot] >>> Shell verification completed at cycle %ld!\n", cur_k);
    }
  }

  uint8_t uart_read8(uint32_t off, bool side_effect) {
    switch (off & 7u) {
      case 0:
        if (uart_lcr & 0x80) return uart_dll;
        if (!rx_q.empty()) {
          uint8_t v = rx_q.front();
          if (side_effect) rx_q.pop_front();
          return v;
        }
        return 0;
      case 1: return (uart_lcr & 0x80) ? uart_dlm : uart_ier;
      case 2: return (!rx_q.empty() && (uart_ier & 1)) ? 0x04u : ((uart_ier & 2) ? 0x02u : 0x01u);
      case 3: return uart_lcr;
      case 4: return uart_mcr;
      case 5: return (uint8_t)(0x60u | (rx_q.empty() ? 0x00u : 0x01u)); // THRE|TEMT | DR
      case 6: return 0x00u;
      case 7: return uart_scr;
    }
    return 0;
  }

  void uart_write8(uint32_t off, uint8_t val) {
    switch (off & 7u) {
      case 0:
        if (uart_lcr & 0x80) uart_dll = val;
        else on_uart_tx(val);
        break;
      case 1:
        if (uart_lcr & 0x80) uart_dlm = val;
        else uart_ier = val;
        break;
      case 2: uart_fcr = val; break;
      case 3: uart_lcr = val; break;
      case 4: uart_mcr = val; break;
      case 7: uart_scr = val; break;
      default: break;
    }
  }

  uint64_t mmio_read64(uint32_t addr, uint8_t size) {
    uint32_t aligned = addr & ~7u;
    if (aligned >= kRamBase && aligned - kRamBase + 8 <= kRamSize) {
      uint64_t v = 0; std::memcpy(&v, &ram[aligned - kRamBase], 8); return v;
    }
    if (aligned >= kRomBase && aligned - kRomBase + 8 <= kRomSize) {
      uint64_t v = 0; std::memcpy(&v, &rom[aligned - kRomBase], 8); return v;
    }
    if (aligned >= kUartBase && aligned < kUartBase + 0x1000u) {
      uint32_t nbytes = 1u << size;
      uint32_t lane = addr & 7u;
      uint64_t v = 0;
      for (uint32_t i = 0; i < 8; ++i) {
        bool hit = (i >= lane && i < lane + nbytes);
        uint8_t b = uart_read8((aligned - kUartBase) + i, hit);
        v |= ((uint64_t)b) << (8u * i);
      }
      return v;
    }
    if (aligned >= kClintBase && aligned < kClintBase + 0x10000u) {
      uint32_t off = aligned - kClintBase;
      if (off == 0x0000u) return (uint64_t)msip;
      if (off == 0x4000u) return mtimecmp;
      if (off == 0xbff8u) return mtime_now();
      return 0;
    }
    return 0;
  }

  void mmio_write64(uint32_t addr, uint64_t data, uint8_t mask) {
    uint32_t aligned = addr & ~7u;
    if (aligned >= kRamBase && aligned - kRamBase + 8 <= kRamSize) {
      for (int i = 0; i < 8; ++i)
        if ((mask >> i) & 1u) ram[aligned - kRamBase + i] = (uint8_t)(data >> (8 * i));
      return;
    }
    if (aligned >= kUartBase && aligned < kUartBase + 0x1000u) {
      for (int i = 0; i < 8; ++i)
        if ((mask >> i) & 1u) uart_write8((aligned - kUartBase) + (uint32_t)i, (uint8_t)(data >> (8 * i)));
      return;
    }
    if (aligned >= kClintBase && aligned < kClintBase + 0x10000u) {
      uint32_t off = aligned - kClintBase;
      if (off == 0x0000u) {
        if (mask & 0x1u) msip = (uint32_t)(data & 1u);
      } else if (off == 0x4000u) {
        uint64_t v = mtimecmp;
        for (int i = 0; i < 8; ++i)
          if ((mask >> i) & 1u) {
            v &= ~(0xffull << (8 * i));
            v |= ((data >> (8 * i)) & 0xffull) << (8 * i);
          }
        mtimecmp = v;
      }
      return;
    }
    if (aligned == kTestBase) {
      uint32_t code = (uint32_t)(data & 0xffffu);
      if (code == 0x5555u || code == 0x7777u || code == 0x3333u) {
        finished = true; passed = (code == 0x5555u); stop_reason = "sifive_test_poweroff";
      }
      return;
    }
  }

  template <class I> void drive(I& in, long k) {
    cur_k = k;
    DBeat d = d_q.empty() ? DBeat{0, 0, 0, 0, 0, 0} : d_q.front();
    in.reset = (k < kResetCycles) ? 1 : 0;
    in.auto_buffer_out_a_ready = 1;
    in.auto_buffer_out_b_valid = 0;
    in.auto_buffer_out_b_bits_opcode = 0;
    in.auto_buffer_out_b_bits_param = 0;
    in.auto_buffer_out_b_bits_size = 0;
    in.auto_buffer_out_b_bits_source = 0;
    in.auto_buffer_out_b_bits_address = 0;
    in.auto_buffer_out_b_bits_mask = 0;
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
    in.auto_int_local_in_0_0 = 0;                          // debug
    in.auto_int_local_in_1_0 = (msip & 1u) ? 1 : 0;        // msip
    in.auto_int_local_in_1_1 = (mtime_now() >= mtimecmp) ? 1 : 0; // mtip
    in.auto_int_local_in_2_0 = 0;                          // meip
    in.auto_int_local_in_3_0 = 0;                          // seip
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
      d_q.clear(); c_beats_left = 0; next_sink = 0;
      return;
    }
    if (cur_k > 0 && (cur_k % 10000000L) == 0) {
      std::fprintf(stderr, "[boot] progress: %ldM cycles\n", cur_k / 1000000L);
    }
    if (interactive_auto) {
      if (auto_stage == 1 && cur_k >= auto_delay_until) {
        push_rx("root\n");
        auto_stage = 2;
      } else if (auto_stage == 3 && cur_k >= auto_delay_until) {
        push_rx("uname -a; cat /proc/cpuinfo; free -m; ls /; echo BOOM_LINUX\"\"_BOOT_SUCCESS\n");
        auto_stage = 4;
      } else if (stop_after_cycle > 0 && cur_k >= stop_after_cycle && !finished) {
        finished = true; passed = true; stop_reason = "shell_ok";
      }
    }
    if (!d_q.empty() && s_d_ready) d_q.pop_front();

    // Channel C: Release(6), ReleaseData(7)
    if (s_c_valid) {
      if (s_c_op == 7 || s_c_op == 5) {
        int total_beats = (s_c_size >= 3) ? (1 << (s_c_size - 3)) : 1;
        if (c_beats_left == 0) {
          c_beats_left = total_beats; c_op_cur = s_c_op;
          c_addr = s_c_addr; c_size = s_c_size; c_source = s_c_src;
        }
        int beat_idx = total_beats - c_beats_left;
        mmio_write64(c_addr + (uint32_t)beat_idx * 8u, s_c_data, 0xff);
        c_beats_left--;
        if (c_beats_left == 0 && c_op_cur == 7) {
          d_q.push_back(DBeat{6, 0, c_size, c_source, 0, 0}); // ReleaseAck
        }
      } else if (s_c_op == 6) {
        d_q.push_back(DBeat{6, 0, s_c_size, s_c_src, 0, 0});
      }
    }

    // Channel A
    if (s_a_valid) {
      int beats = (s_a_size >= 3) ? (1 << (s_a_size - 3)) : 1;
      if (s_a_op == 4) { // Get -> AccessAckData(1)
        uint32_t base = s_a_addr & ~((1u << s_a_size) - 1u);
        for (int b = 0; b < beats; ++b)
          d_q.push_back(DBeat{1, 0, s_a_size, s_a_src, 0, mmio_read64((beats == 1 ? s_a_addr : base + (uint32_t)b * 8u), s_a_size)});
      } else if (s_a_op == 0 || s_a_op == 1) { // PutFull/PutPartial -> AccessAck(0)
        mmio_write64(s_a_addr, s_a_data, s_a_mask);
        d_q.push_back(DBeat{0, 0, s_a_size, s_a_src, 0, 0});
      } else if (s_a_op == 6) { // AcquireBlock -> GrantData(5)
        uint32_t base = s_a_addr & ~((1u << s_a_size) - 1u);
        uint8_t sink = next_sink++ & 7u;
        uint8_t grant_param = (s_a_param == 0) ? 1 : 0;
        for (int b = 0; b < beats; ++b)
          d_q.push_back(DBeat{5, grant_param, s_a_size, s_a_src, sink, mmio_read64(base + (uint32_t)b * 8u, 3)});
      } else if (s_a_op == 7) { // AcquirePerm -> Grant(4)
        uint8_t sink = next_sink++ & 7u;
        d_q.push_back(DBeat{4, 0, s_a_size, s_a_src, sink, 0});
      }
    }
  }

  void report() const {
    std::fprintf(stderr, "\n=== BOOM Linux Boot Report: finished=%d passed=%d reason=%s cycles=%ld ===\n",
                 (int)finished, (int)passed, stop_reason.c_str(), cur_k);
  }
};
