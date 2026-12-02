.section .text.init
.globl _start
_start:
  # Enable FP unit (mstatus.FS = 0b11 at bits 14:13) and clear mstatus.MDT (bit 42, Smdbltrp)
  li t0, (3 << 13)
  csrs mstatus, t0
  li t0, (1 << 42)
  csrc mstatus, t0
  # Enable Smrnmi NMIE (mnstatus 0x744 bit 3) if implemented (required on XiangShan v3 for M-mode traps);
  # on CPUs without Smrnmi (BOOM/Spike), temporary trap handler skips the 4-byte CSR instruction cleanly.
  la t0, .Lskip_nmie
  csrw mtvec, t0
  csrsi 0x744, 8
.Lafter_nmie:
  csrwi fcsr, 0
  # Install default trap handler
  la t0, trap_entry
  csrw mtvec, t0
  # Set up stack
  la sp, _stack_top
  # Zero BSS
  la t0, __bss_start
  la t1, __bss_end
1:
  bgeu t0, t1, 2f
  sd zero, 0(t0)
  addi t0, t0, 8
  j 1b
2:
  call main
  # Encode HTIF tohost: 0 -> 1 (PASS), non-zero rc -> (rc << 1) | 1 (FAIL)
  bnez a0, .Lfail
.globl verimod_pass
verimod_pass:
  li a0, 1
  j .Lhalt
.Lfail:
.globl verimod_fail
verimod_fail:
  slli a0, a0, 1
  ori a0, a0, 1
.Lhalt:
  fence rw, rw
  la t0, tohost
  sd a0, 0(t0)
  fence rw, rw
3:
  j 3b

.align 4
.Lskip_nmie:
  la t0, .Lafter_nmie
  csrw mepc, t0
  mret

.weak c_trap_handler
.align 4
trap_entry:
  addi sp, sp, -128
  sd ra, 0(sp); sd a0, 8(sp); sd a1, 16(sp); sd a2, 24(sp)
  sd t0, 32(sp); sd t1, 40(sp); sd t2, 48(sp)
  csrr a0, mcause
  csrr a1, mepc
  csrr a2, mtval
  la t0, c_trap_handler
  beqz t0, .Ldefault_trap
  jalr t0
  csrw mepc, a0
  j .Ltrap_ret
.Ldefault_trap:
  li t1, 0xdead0000
  or a0, t1, a0
  slli a0, a0, 1
  ori a0, a0, 1
  j .Lhalt
.Ltrap_ret:
  ld ra, 0(sp); ld a0, 8(sp); ld a1, 16(sp); ld a2, 24(sp)
  ld t0, 32(sp); ld t1, 40(sp); ld t2, 48(sp)
  addi sp, sp, 128
  mret

.section .tohost,"aw",@progbits
.align 6
.globl tohost
tohost: .dword 0
.align 6
.globl fromhost
fromhost: .dword 0
