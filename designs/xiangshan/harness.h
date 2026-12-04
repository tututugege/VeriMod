// Pure C++ TileLink-C (256-bit) DRAM + TileLink-UL (64-bit) MMIO (CLINT/PLIC/IntrGen/UARTLite/UART16550)
// + ELF64/raw-bin + N-Trace/tohost/UART harness for XiangShan XSTile.
// Shared identically by the Verilator RTL reference (VXSTile) and the composed pure-C++ VeriMod model (Tile).
#pragma once
#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <elf.h>
#include <fstream>
#include <string>
#include <sys/mman.h>
#include <vector>

struct Harness {
  static constexpr uint64_t kRamBase = 0x80000000ULL;
  static constexpr size_t   kDefaultRamSize = 2ULL << 30;  // 2 GiB sparse demand-paged DRAM (covers 0x80000000..0x100000000)
  static constexpr int      kResetCycles = 50;

  // XiangShan kunminghu-v2 SoC / SimMMIO peripheral address map
  static constexpr uint64_t kFlashBase    = 0x10000000ULL;
  static constexpr uint64_t kFlashSize    = 0x10000000ULL;
  static constexpr uint64_t kClintBase    = 0x38000000ULL;
  static constexpr uint64_t kClintSize    = 0x00010000ULL;
  static constexpr uint64_t kPlicBase     = 0x3c000000ULL;
  static constexpr uint64_t kPlicSize     = 0x04000000ULL;
  static constexpr uint64_t kUart16550Base = 0x310b0000ULL;
  static constexpr uint64_t kUart16550Size = 0x00000080ULL;
  static constexpr uint64_t kUartLiteBase = 0x40600000ULL;
  static constexpr uint64_t kUartLiteSize = 0x00001000ULL;
  static constexpr uint64_t kIntrGenBase  = 0x40070000ULL;
  static constexpr uint64_t kIntrGenSize  = 0x00010000ULL;

  // Official XiangShan kunminghu-v2 default Flash BootROM (difftest/flash.cpp):
  //   csrrsi x0, mnstatus, 8   # set mnstatus.NMIE = 1 (required by Smrnmi/Smdbltrp)
  //   addiw  t0, zero, 1
  //   slli   t1, t0, 42
  //   csrrc  x0, mstatus, t1   # clear mstatus.MDT = 0
  //   slli   t0, t0, 31        # t0 = 0x80000000
  //   jr     t0                # jump to DRAM entry
  static constexpr uint32_t kDefaultFlashRom[6] = {
    0x74446073u, 0x0010029bu, 0x02a29313u,
    0x30033073u, 0x01f29293u, 0x00028067u
  };

  static constexpr int kPlicMaxSrc = 95;  // sources 1..95 (64 external + internal)

  size_t kRamSize = kDefaultRamSize;
  uint64_t reset_vector = kFlashBase;
  uint8_t* ram = nullptr;
  std::vector<uint8_t> flash;
  uint64_t sym_pass = 0, sym_fail = 0, sym_tohost = 0;
  uint64_t sym_exit = 0, sym_trap = 0, sym_term = 0, sym_wth = 0;
  uint64_t w_pass = 0, w_fail = 0, w_exit = 0, w_trap = 0;
  uint64_t w_pass_va = 0, w_fail_va = 0;
  bool is_elf = false;

  long max_cycles = 4000000;
  long done_cycle = -1;
  long last_ret_cyc = -1;
  uint64_t last_pc = 0;
  uint8_t last_crit = 0;
  bool finished = false, passed = false, trace_dbg = false;

  // UART & completion options
  bool uart_echo = false;
  std::string uart_buf;
  std::string uart_pass;
  std::string uart_fail;

  // CLINT state (TIMER.scala: 0x0 msip, 0x4000 mtimecmp, 0xbff8 mtime)
  uint32_t clint_msip = 0;
  uint64_t clint_mtimecmp = ~0ULL;  // reset to UINT64_MAX so mtip=0 unless programmed
  int64_t  clint_mtime_off = 0;

  // PLIC state (AXI4Plic.scala / standard RISC-V PLIC, 64 sources, 2 contexts: 0=M, 1=S)
  std::array<uint32_t, kPlicMaxSrc + 1> plic_prio{};
  std::array<uint32_t, 3> plic_pending{};
  std::array<std::array<uint32_t, 3>, 2> plic_enable{};
  std::array<uint32_t, 2> plic_thresh{};
  std::array<bool, kPlicMaxSrc + 1> plic_claimed{};

  // SimMMIO IntrGenerator state (AXI4IntrGenerator.scala @ 0x40070000)
  std::array<uint32_t, 8> intrgen_regs{};
  uint64_t intrgen_lfsr = 0x123456789abcdef1ULL;
  struct DelayedIntrWrite {
    long fire_cycle;
    uint32_t idx;
    uint32_t val;
  };
  std::deque<DelayedIntrWrite> intrgen_dq;
  uint64_t intrgen_vec = 0;

  // UARTLite (0x40600000) & UART16550 (0x310b0000) state
  uint32_t uartlite_ctrl = 0;
  uint8_t  u16550_ier = 0, u16550_lcr = 0, u16550_mcr = 0, u16550_dll = 0, u16550_dlm = 0, u16550_scr = 0;

  // Optional deterministic TileLink-C Channel B (Probe) injector (+probe-period=N)
  long probe_period = 0;
  std::array<uint64_t, 16> acq_ring{};
  int acq_ring_count = 0, acq_ring_head = 0, probe_pick = 0;
  bool probe_valid = false;
  uint8_t probe_param = 2;  // 2=toN, 1=toB
  uint64_t probe_addr = 0;
  bool s_mb_ready = false;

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

  void alloc_ram(size_t sz) {
    if (ram) { munmap(ram, kRamSize); ram = nullptr; }
    kRamSize = sz;
    void* p = mmap(nullptr, kRamSize, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (p == MAP_FAILED) { std::perror("mmap ram"); std::abort(); }
    ram = static_cast<uint8_t*>(p);
  }

  Harness() {
    alloc_ram(kDefaultRamSize);
    trace_dbg = std::getenv("XS_TRACE") != nullptr;
    uart_echo = std::getenv("XS_UART") != nullptr;
  }

  ~Harness() {
    if (ram) { munmap(ram, kRamSize); ram = nullptr; }
  }
  Harness(const Harness&) = delete;
  Harness& operator=(const Harness&) = delete;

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

  static inline uint32_t apply_mask32(uint32_t oldv, uint32_t newv, uint8_t m4) {
    uint32_t bm = 0;
    for (int i = 0; i < 4; ++i)
      if ((m4 >> i) & 1u) bm |= (0xffu << (8 * i));
    return (oldv & ~bm) | (newv & bm);
  }

  inline uint64_t current_mtime(long k) const {
    return (uint64_t)((int64_t)(k / 16) + clint_mtime_off);
  }

  uint32_t plic_best_irq(int ctx) const {
    uint32_t best_id = 0;
    uint32_t best_prio = plic_thresh[ctx];
    for (int id = 1; id <= kPlicMaxSrc; ++id) {
      int w = id >> 5, b = id & 31;
      if (plic_claimed[id]) continue;
      if (!((plic_pending[w] >> b) & 1u)) continue;
      if (!((plic_enable[ctx][w] >> b) & 1u)) continue;
      if (plic_prio[id] > best_prio) {
        best_prio = plic_prio[id];
        best_id = (uint32_t)id;
      }
    }
    return best_id;
  }

  void plic_sync_pending() {
    for (int i = 0; i < kPlicMaxSrc; ++i) {
      int id = i + 1;
      int w = id >> 5, b = id & 31;
      if (!plic_claimed[id] && ((intrgen_vec >> i) & 1ULL)) {
        plic_pending[w] |= (1u << b);
      } else if (plic_claimed[id]) {
        plic_pending[w] &= ~(1u << b);
      }
    }
    plic_pending[0] &= ~1u;  // source 0 does not exist
  }

  void uart_putc(uint8_t ch) {
    if (uart_echo) { std::fputc((int)ch, stderr); std::fflush(stderr); }
    if (uart_buf.size() < (1u << 20)) uart_buf.push_back((char)ch);
    if (!finished) {
      if (!uart_fail.empty() && uart_buf.size() >= uart_fail.size() &&
          uart_buf.compare(uart_buf.size() - uart_fail.size(), uart_fail.size(), uart_fail) == 0) {
        finished = true; passed = false; done_cycle = cur_k;
      } else if (!uart_pass.empty() && uart_buf.size() >= uart_pass.size() &&
                 uart_buf.compare(uart_buf.size() - uart_pass.size(), uart_pass.size(), uart_pass) == 0) {
        finished = true; passed = true; done_cycle = cur_k;
      } else if (ch == '\n' && !w_pass && !w_fail && !w_exit) {
        // nexus-am _halt(code) prints "Exit with code = <N>\n" after nemu_trap
        static constexpr const char kAmPrefix[] = "Exit with code = ";
        size_t pos = uart_buf.rfind(kAmPrefix);
        if (pos != std::string::npos && pos + sizeof(kAmPrefix) - 1 < uart_buf.size()) {
          const char* p = uart_buf.c_str() + pos + sizeof(kAmPrefix) - 1;
          char* endp = nullptr;
          long code = std::strtol(p, &endp, 10);
          if (endp != p && (*endp == '\n' || *endp == '\r')) {
            finished = true; passed = (code == 0); done_cycle = cur_k;
          }
        }
      }
    }
  }

  uint32_t mmio_read32(uint64_t addr) {
    addr &= ~3ULL;
    // Flash BootROM (0x10000000)
    if (addr >= kFlashBase && addr < kFlashBase + kFlashSize) {
      uint64_t off = addr - kFlashBase;
      if (!flash.empty()) {
        if (off + 4 <= flash.size()) {
          uint32_t v = 0; std::memcpy(&v, &flash[off], 4); return v;
        }
        return 0;
      }
      if ((off >> 2) < 6) return kDefaultFlashRom[off >> 2];
      return 0;
    }
    // CLINT
    if (addr >= kClintBase && addr < kClintBase + kClintSize) {
      uint64_t off = addr - kClintBase;
      if (off == 0x0000) return clint_msip & 1u;
      if (off == 0x4000) return (uint32_t)(clint_mtimecmp & 0xffffffffULL);
      if (off == 0x4004) return (uint32_t)(clint_mtimecmp >> 32);
      if (off == 0xbff8) return (uint32_t)(current_mtime(cur_k) & 0xffffffffULL);
      if (off == 0xbffc) return (uint32_t)(current_mtime(cur_k) >> 32);
      return 0;
    }
    // PLIC
    if (addr >= kPlicBase && addr < kPlicBase + kPlicSize) {
      uint64_t off = addr - kPlicBase;
      if (off >= 0x000004 && off <= (uint64_t)kPlicMaxSrc * 4) {
        return plic_prio[off >> 2];
      }
      if (off >= 0x001000 && off < 0x00100c) {
        return plic_pending[(off - 0x001000) >> 2];
      }
      if (off >= 0x002000 && off < 0x00200c) {
        return plic_enable[0][(off - 0x002000) >> 2];
      }
      if (off >= 0x002080 && off < 0x00208c) {
        return plic_enable[1][(off - 0x002080) >> 2];
      }
      if (off == 0x200000) return plic_thresh[0];
      if (off == 0x201000) return plic_thresh[1];
      if (off == 0x200004 || off == 0x201004) {
        int ctx = (off == 0x201004) ? 1 : 0;
        uint32_t id = plic_best_irq(ctx);
        if (id != 0 && id <= (uint32_t)kPlicMaxSrc) {
          plic_claimed[id] = true;
          plic_pending[id >> 5] &= ~(1u << (id & 31));
        }
        return id;
      }
      return 0;
    }
    // UARTLite (0x40600000)
    if (addr >= kUartLiteBase && addr < kUartLiteBase + kUartLiteSize) {
      uint64_t off = addr & 0xfULL;
      if (off == 0x0) return 0;          // RX FIFO empty
      if (off == 0x8) return 0x00000004; // STAT: TX_EMPTY=1, TX_FULL=0, RX_VALID=0
      if (off == 0xc) return uartlite_ctrl;
      return 0;
    }
    // UART16550 (0x310b0000, 4-byte stride matching AXI4UART16550.scala)
    if (addr >= kUart16550Base && addr < kUart16550Base + kUart16550Size) {
      uint64_t off = addr - kUart16550Base;
      switch (off) {
        case 0x00: return (u16550_lcr & 0x80u) ? u16550_dll : 0u;
        case 0x04: return (u16550_lcr & 0x80u) ? u16550_dlm : u16550_ier;
        case 0x08: return 0x01u;  // IIR: no pending interrupt
        case 0x0c: return u16550_lcr;
        case 0x10: return u16550_mcr;
        case 0x14: return 0x60u;  // LSR: TEMT | THRE
        case 0x18: return 0x00u;  // MSR
        case 0x1c: return u16550_scr;
        default:   return 0u;
      }
    }
    // SimMMIO IntrGenerator (0x40070000)
    if (addr >= kIntrGenBase && addr < kIntrGenBase + kIntrGenSize) {
      uint64_t off = (addr - kIntrGenBase) & 0x1cULL;
      uint32_t idx = (uint32_t)(off >> 2);
      if (idx < intrgen_regs.size()) return intrgen_regs[idx];
      return 0;
    }
    // Uncached MMIO-port access to DRAM (e.g. Svpbmt IO/NC)
    if (addr >= kRamBase && addr - kRamBase + 4 <= kRamSize) {
      uint32_t v = 0; std::memcpy(&v, &ram[addr - kRamBase], 4); return v;
    }
    return 0;
  }

  void mmio_write32(uint64_t addr, uint32_t wdata, uint8_t m4) {
    if (m4 == 0) return;
    addr &= ~3ULL;
    // CLINT
    if (addr >= kClintBase && addr < kClintBase + kClintSize) {
      uint64_t off = addr - kClintBase;
      if (off == 0x0000) {
        clint_msip = apply_mask32(clint_msip, wdata, m4) & 1u;
      } else if (off == 0x4000) {
        uint32_t lo = apply_mask32((uint32_t)(clint_mtimecmp & 0xffffffffULL), wdata, m4);
        clint_mtimecmp = (clint_mtimecmp & 0xffffffff00000000ULL) | lo;
      } else if (off == 0x4004) {
        uint32_t hi = apply_mask32((uint32_t)(clint_mtimecmp >> 32), wdata, m4);
        clint_mtimecmp = (clint_mtimecmp & 0x00000000ffffffffULL) | ((uint64_t)hi << 32);
      } else if (off == 0xbff8 || off == 0xbffc) {
        uint64_t cur = current_mtime(cur_k);
        uint32_t lo = (uint32_t)(cur & 0xffffffffULL);
        uint32_t hi = (uint32_t)(cur >> 32);
        if (off == 0xbff8) lo = apply_mask32(lo, wdata, m4);
        else               hi = apply_mask32(hi, wdata, m4);
        uint64_t target = ((uint64_t)hi << 32) | lo;
        clint_mtime_off = (int64_t)target - (int64_t)(cur_k / 16);
      }
      return;
    }
    // PLIC
    if (addr >= kPlicBase && addr < kPlicBase + kPlicSize) {
      uint64_t off = addr - kPlicBase;
      if (off >= 0x000004 && off <= (uint64_t)kPlicMaxSrc * 4) {
        uint32_t id = (uint32_t)(off >> 2);
        plic_prio[id] = apply_mask32(plic_prio[id], wdata, m4) & 0x7u;
      } else if (off >= 0x002000 && off < 0x00200c) {
        uint32_t w = (uint32_t)((off - 0x002000) >> 2);
        plic_enable[0][w] = apply_mask32(plic_enable[0][w], wdata, m4);
        if (w == 0) plic_enable[0][0] &= ~1u;
      } else if (off >= 0x002080 && off < 0x00208c) {
        uint32_t w = (uint32_t)((off - 0x002080) >> 2);
        plic_enable[1][w] = apply_mask32(plic_enable[1][w], wdata, m4);
        if (w == 0) plic_enable[1][0] &= ~1u;
      } else if (off == 0x200000) {
        plic_thresh[0] = apply_mask32(plic_thresh[0], wdata, m4) & 0x7u;
      } else if (off == 0x201000) {
        plic_thresh[1] = apply_mask32(plic_thresh[1], wdata, m4) & 0x7u;
      } else if (off == 0x200004 || off == 0x201004) {
        uint32_t id = wdata;
        if (id >= 1 && id <= (uint32_t)kPlicMaxSrc) {
          plic_claimed[id] = false;
        }
      }
      return;
    }
    // UARTLite (0x40600000)
    if (addr >= kUartLiteBase && addr < kUartLiteBase + kUartLiteSize) {
      uint64_t off = addr & 0xfULL;
      if (off == 0x4 && (m4 & 1u)) {
        uart_putc((uint8_t)(wdata & 0xffu));
      } else if (off == 0xc) {
        uartlite_ctrl = apply_mask32(uartlite_ctrl, wdata, m4);
      }
      return;
    }
    // UART16550 (0x310b0000)
    if (addr >= kUart16550Base && addr < kUart16550Base + kUart16550Size) {
      uint64_t off = addr - kUart16550Base;
      uint8_t b = (uint8_t)(wdata & 0xffu);
      switch (off) {
        case 0x00:
          if (u16550_lcr & 0x80u) u16550_dll = b;
          else                    uart_putc(b);
          break;
        case 0x04:
          if (u16550_lcr & 0x80u) u16550_dlm = b;
          else                    u16550_ier = b & 0x0fu;
          break;
        case 0x0c: u16550_lcr = b; break;
        case 0x10: u16550_mcr = b; break;
        case 0x1c: u16550_scr = b; break;
        default: break;
      }
      return;
    }
    // SimMMIO IntrGenerator (0x40070000, AXI4IntrGenerator.scala: non-zero delayed 1000 cycles, zero immediate)
    if (addr >= kIntrGenBase && addr < kIntrGenBase + kIntrGenSize) {
      uint32_t idx = (uint32_t)(((addr - kIntrGenBase) & 0x1cULL) >> 2);
      if (idx < intrgen_regs.size()) {
        uint32_t nv = apply_mask32(intrgen_regs[idx], wdata, m4);
        if (nv == 0) {
          intrgen_regs[idx] = 0;
          if (idx < 2) intrgen_vec = (uint64_t)intrgen_regs[0] | ((uint64_t)intrgen_regs[1] << 32);
          intrgen_regs[5] = 0;
          intrgen_regs[6] = (uint32_t)(intrgen_lfsr & intrgen_regs[4]);
        } else {
          intrgen_dq.push_back(DelayedIntrWrite{cur_k + 1000, idx, nv});
        }
      }
      return;
    }
    // Uncached MMIO-port write to DRAM (e.g. Svpbmt IO/NC)
    if (addr >= kRamBase && addr - kRamBase + 4 <= kRamSize) {
      uint32_t oldv = 0; std::memcpy(&oldv, &ram[addr - kRamBase], 4);
      uint32_t nv = apply_mask32(oldv, wdata, m4);
      std::memcpy(&ram[addr - kRamBase], &nv, 4);
      return;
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

  uint32_t read32(uint64_t addr) const {
    if (addr >= kRamBase && addr - kRamBase + 4 <= kRamSize) {
      uint32_t v = 0; std::memcpy(&v, &ram[addr - kRamBase], 4); return v;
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
    if (buf.size() < 4) return false;
    is_elf = false;
    if (buf.size() >= sizeof(Elf64_Ehdr)) {
      Elf64_Ehdr eh; std::memcpy(&eh, buf.data(), sizeof(eh));
      if (std::memcmp(eh.e_ident, ELFMAG, SELFMAG) == 0 && eh.e_ident[EI_CLASS] == ELFCLASS64) {
        is_elf = true;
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
      }
    }
    if (!is_elf) {
      std::memcpy(ram, buf.data(), std::min(buf.size(), kRamSize));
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
      else if (a.rfind("+uart-pass=", 0) == 0) uart_pass = a.substr(11);
      else if (a.rfind("+uart-fail=", 0) == 0) uart_fail = a.substr(11);
      else if (a == "+uart") uart_echo = true;
      else if (a.rfind("+probe-period=", 0) == 0) probe_period = std::stol(a.substr(14));
      else if (a.rfind("+reset-vec=", 0) == 0) reset_vector = std::stoull(a.substr(11), nullptr, 0);
      else if (a.rfind("+flash=", 0) == 0) {
        std::ifstream ff(a.substr(7), std::ios::binary);
        if (!ff) { std::fprintf(stderr, "cannot open flash bin: %s\n", a.substr(7).c_str()); return false; }
        flash.assign((std::istreambuf_iterator<char>(ff)), {});
      }
      else if (a.rfind("+ram-mb=", 0) == 0) {
        size_t mb = (size_t)std::stoul(a.substr(8));
        if (mb >= 16 && mb <= 8192) { alloc_ram(mb << 20); }
      } else if (a[0] != '+' && a[0] != '-') prog = a;
    }
    if (prog.empty()) { std::fprintf(stderr, "usage: sim [+max-cycles=N] [+uart] [+uart-pass=STR] [+probe-period=N] <elf|bin>\n"); return false; }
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

  // Detect XiangShan custom trap instruction (0x0005006b / 0x0000006b) in raw .bin workloads.
  bool group_hits_xstrap(uint64_t pc, uint64_t iret) const {
    if (iret == 0 || pc < kRamBase || pc >= kRamBase + kRamSize) return false;
    uint64_t hi = pc + iret * 2;
    uint64_t a = pc;
    for (int step = 0; step < 32 && a < hi; ++step) {
      uint16_t h = read16(a);
      bool is4 = (h & 3u) == 3u;
      if (is4) {
        uint32_t inst = read32(a);
        if (inst == 0x0005006bu || inst == 0x0000006bu) return true;
        if ((h & 0x7fu) == 0x6fu || (h & 0x7fu) == 0x67u) return false;
        a += 4;
      } else {
        if (((h & 0xe003u) == 0xa001u) || ((h & 0xf07fu) == 0x8002u) || ((h & 0xf07fu) == 0x9002u)) return false;
        a += 2;
      }
    }
    return false;
  }

  template <class I> void drive(I& in, long k) {
    cur_k = k;
    static constexpr uint64_t kZero4[4] = {0, 0, 0, 0};

    const bool in_rst = (k < kResetCycles);
    const uint64_t mtime = current_mtime(k);

    in.reset = in_rst ? 1 : 0;
    in.io_hartId = 0;
    in.io_reset_vector = reset_vector;
    in.io_l3Miss = 0;
    in.io_msiInfo_valid = 0;
    in.io_msiInfo_bits = 0;
    in.io_clintTime_valid = 1;
    in.io_clintTime_bits = mtime;
    in.io_traceCoreInterface_fromEncoder_enable = 1;
    in.io_traceCoreInterface_fromEncoder_stall = 0;

    // Real CLINT & PLIC interrupts (all 0 by default unless programmed by guest)
    in.auto_l2top_inner_nmi_int_in_0 = 0;
    in.auto_l2top_inner_nmi_int_in_1 = 0;
    in.auto_l2top_inner_debug_int_in_0 = 0;
    in.auto_l2top_inner_clint_int_in_0 = in_rst ? 0 : (clint_msip & 1u);
    in.auto_l2top_inner_clint_int_in_1 = in_rst ? 0 : ((mtime >= clint_mtimecmp) ? 1 : 0);
    in.auto_l2top_inner_plic_int_in_0_0 = in_rst ? 0 : (plic_best_irq(0) != 0 ? 1 : 0);  // MEIP
    in.auto_l2top_inner_plic_int_in_1_0 = in_rst ? 0 : (plic_best_irq(1) != 0 ? 1 : 0);  // SEIP

    // DFT tied low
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
    if (!in_rst && probe_valid) {
      in.auto_l2top_inner_memory_port_out_b_valid = 1;
      in.auto_l2top_inner_memory_port_out_b_bits_opcode = 6;  // ProbeBlock
      in.auto_l2top_inner_memory_port_out_b_bits_param = probe_param;
      in.auto_l2top_inner_memory_port_out_b_bits_size = 6;    // 64B cacheline
      in.auto_l2top_inner_memory_port_out_b_bits_address = probe_addr;
      in.auto_l2top_inner_memory_port_out_b_bits_mask = 0xffffffffu;
      write256(in.auto_l2top_inner_memory_port_out_b_bits_data, kZero4);
      in.auto_l2top_inner_memory_port_out_b_bits_corrupt = 0;
    } else {
      in.auto_l2top_inner_memory_port_out_b_valid = 0;
      in.auto_l2top_inner_memory_port_out_b_bits_opcode = 0;
      in.auto_l2top_inner_memory_port_out_b_bits_param = 0;
      in.auto_l2top_inner_memory_port_out_b_bits_size = 0;
      in.auto_l2top_inner_memory_port_out_b_bits_address = 0;
      in.auto_l2top_inner_memory_port_out_b_bits_mask = 0;
      write256(in.auto_l2top_inner_memory_port_out_b_bits_data, kZero4);
      in.auto_l2top_inner_memory_port_out_b_bits_corrupt = 0;
    }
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

    s_mb_ready = out.auto_l2top_inner_memory_port_out_b_ready;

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
      if (!finished && sym_tohost) {
        uint64_t th = read64(sym_tohost);
        if (th & 1ULL) { finished = true; passed = (th == 1ULL); done_cycle = k; }
      }
    }
    return finished || k >= max_cycles;
  }

  void edge() {
    if (cur_k < kResetCycles) {
      mem_dq.clear(); mmio_dq.clear(); intrgen_dq.clear();
      a_beats_left = 0; c_beats_left = 0; next_sink = 0;
      clint_msip = 0; clint_mtimecmp = ~0ULL; clint_mtime_off = 0;
      plic_prio.fill(0); plic_pending.fill(0);
      plic_enable[0].fill(0); plic_enable[1].fill(0);
      plic_thresh.fill(0); plic_claimed.fill(false);
      intrgen_regs.fill(0); intrgen_vec = 0; intrgen_lfsr = 0x123456789abcdef1ULL;
      probe_valid = false; acq_ring_count = 0; acq_ring_head = 0; probe_pick = 0;
      return;
    }

    if (!mem_dq.empty() && s_md_ready) mem_dq.pop_front();
    if (!mmio_dq.empty() && s_pd_ready) mmio_dq.pop_front();

    // Advance IntrGenerator LFSR, random trigger, delayed writes & sync PLIC pending bits
    uint64_t lfsr_bit = ((intrgen_lfsr >> 63) ^ (intrgen_lfsr >> 62) ^ (intrgen_lfsr >> 60) ^ (intrgen_lfsr >> 59)) & 1ULL;
    intrgen_lfsr = (intrgen_lfsr << 1) | lfsr_bit;
    uint32_t rand_pos = (uint32_t)(intrgen_lfsr & 63ULL);
    uint32_t rand_en_w = intrgen_regs[2 + (rand_pos >> 5)];
    if (intrgen_regs[5] == intrgen_regs[6] && ((rand_en_w >> (rand_pos & 31u)) & 1u)) {
      intrgen_regs[rand_pos >> 5] |= (1u << (rand_pos & 31u));
      intrgen_vec = (uint64_t)intrgen_regs[0] | ((uint64_t)intrgen_regs[1] << 32);
      intrgen_regs[5] = 0;
      intrgen_regs[6] = (uint32_t)(intrgen_lfsr & intrgen_regs[4]);
    } else {
      intrgen_regs[5]++;
    }
    while (!intrgen_dq.empty() && intrgen_dq.front().fire_cycle <= cur_k) {
      const auto& w = intrgen_dq.front();
      intrgen_regs[w.idx] = w.val;
      if (w.idx < 2) intrgen_vec = (uint64_t)intrgen_regs[0] | ((uint64_t)intrgen_regs[1] << 32);
      intrgen_regs[5] = 0;
      intrgen_regs[6] = (uint32_t)(intrgen_lfsr & intrgen_regs[4]);
      intrgen_dq.pop_front();
    }
    plic_sync_pending();

    // TileLink-C Probe Channel B handshake & periodic deterministic injection
    if (probe_valid && s_mb_ready) probe_valid = false;
    if (probe_period > 0 && !probe_valid && acq_ring_count > 0 && (cur_k % probe_period == 0)) {
      int idx = probe_pick % acq_ring_count;
      probe_addr = acq_ring[idx];
      probe_param = (probe_pick & 1) ? 1 : 2;  // alternate toB(1) and toN(2)
      probe_valid = true;
      probe_pick++;
    }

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
        if (probe_period > 0 && aligned >= kRamBase && aligned < kRamBase + kRamSize) {
          acq_ring[acq_ring_head] = aligned & ~63ULL;
          acq_ring_head = (acq_ring_head + 1) & 15;
          if (acq_ring_count < 16) acq_ring_count++;
        }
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

    // TileLink-UL MMIO Channel A (64-bit, lane-accurate CLINT / PLIC / IntrGen / UARTLite / UART16550)
    if (s_pa_valid) {
      if (trace_dbg)
        std::fprintf(stderr, "MMIO cyc=%ld op=%u sz=%u addr=0x%lx mask=0x%x data=0x%lx\n",
                     cur_k, (unsigned)s_pa_op, (unsigned)s_pa_size, (unsigned long)s_pa_addr,
                     (unsigned)s_pa_mask, (unsigned long)s_pa_data);
      uint64_t base8 = s_pa_addr & ~7ULL;
      if (s_pa_op == 4) {  // Get -> AccessAckData(1)
        uint32_t lo = 0, hi = 0;
        if (s_pa_size >= 3) {
          lo = mmio_read32(base8);
          hi = mmio_read32(base8 + 4);
        } else if ((s_pa_addr & 4ULL) == 0) {
          lo = mmio_read32(base8);
        } else {
          hi = mmio_read32(base8 + 4);
        }
        uint64_t val = (uint64_t)lo | ((uint64_t)hi << 32);
        mmio_dq.push_back(MmioDBeat{1, s_pa_size, s_pa_src, val});
      } else if (s_pa_op == 0 || s_pa_op == 1) {  // PutFull / PutPartial -> AccessAck(0)
        uint8_t lo_m = s_pa_mask & 0xfu;
        uint8_t hi_m = (s_pa_mask >> 4) & 0xfu;
        if (lo_m) mmio_write32(base8, (uint32_t)(s_pa_data & 0xffffffffULL), lo_m);
        if (hi_m) mmio_write32(base8 + 4, (uint32_t)(s_pa_data >> 32), hi_m);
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
