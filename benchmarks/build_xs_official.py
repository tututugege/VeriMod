#!/usr/bin/env python3
"""Build XiangShan kunminghu-v2 official test suites for VeriMod:
  rv64/xs_official/        OpenXiangShan/riscv-tests (F16 Zfh/Zfhmin, hd-misaligned, Svnapot, ASID, access, xtvec, xret_clear_mprv)
                           + OpenXiangShan/nexus-am (33 cputest, amtest hello/intr/soft_intr/extintr/pmp, crosspage-fetch, fma-wakeup, zacas)
  rv64/xs/                 xs_os_irq_mmu_stress (CLINT MSIP/MTIP, Sstc STIP, PLIC MEIP/SEIP+WFI, UART, Sv48+ASID+Svpbmt+Svinval+CoW+U-syscall)
  rv64/xs_official_bench/  OpenXiangShan/ready-to-run (microbench.bin, coremark-2-iteration.bin)
"""
import os
import shutil
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent.parent
TP = HERE / 'third_party'
COM = HERE / 'common'
OUT = HERE / 'rv64/xs_official'
OUT_BENCH = HERE / 'rv64/xs_official_bench'
OUT_XS = HERE / 'rv64/xs'


def run(cmd, cwd=None, env=None):
    r = subprocess.run(cmd, cwd=cwd, env=env, capture_output=True, text=True)
    if r.returncode != 0:
        raise RuntimeError(f'Command failed ({r.returncode}): {cmd}\n{r.stdout[-1500:]}\n{r.stderr[-1500:]}')
    return r


def ensure_repo(name, url):
    dst = TP / name
    if not dst.exists():
        TP.mkdir(parents=True, exist_ok=True)
        run(['git', 'clone', '--depth', '1', url, str(dst)])
    return dst


def build_xs_riscv_tests():
    repo = ensure_repo('xs-riscv-tests', 'https://github.com/OpenXiangShan/riscv-tests.git')
    # Ensure verimod_pass / verimod_fail global labels exist in env/xs/riscv_test.h
    hdr = repo / 'env/xs/riscv_test.h'
    txt = hdr.read_text()
    if 'verimod_pass' not in txt:
        txt = txt.replace(
            '  write_tohost:',
            '  .global verimod_pass; \\\n  verimod_pass: \\\n        fence; li TESTNUM, 1; sw TESTNUM, tohost, t5; NEMU_TRAP(0); j verimod_pass; \\\n'
            '  .global verimod_fail; \\\n  verimod_fail: \\\n        fence; sll TESTNUM, TESTNUM, 1; or TESTNUM, TESTNUM, 1; sw TESTNUM, tohost, t5; NEMU_TRAP(1); j verimod_fail; \\\n'
            '  write_tohost:',
            1,
        )
        txt = txt.replace('#define RVTEST_CODE_END                                                 \\\n        NEMU_TRAP(0)', '#define RVTEST_CODE_END j verimod_pass')
        txt = txt.replace('#define RVTEST_PASS                                                     \\\n        NEMU_TRAP(0)', '#define RVTEST_PASS j verimod_pass')
        txt = txt.replace('#define RVTEST_FAIL                                                     \\\n        NEMU_TRAP(1)', '#define RVTEST_FAIL j verimod_fail')
        hdr.write_text(txt)

    isa_dir = repo / 'isa'
    run(['make', '-C', str(isa_dir), 'ENV=xs', '-j8', 'rv64mi', 'rv64ssvnapot', 'rv64uzfh', 'rv64uzfhmin'])
    bdir = isa_dir / 'build'
    keep = [
        'rv64mi-p-access', 'rv64mi-p-asid', 'rv64mi-p-xret_clear_mprv', 'rv64mi-p-xtvec',
        'rv64mi-p-ld-hd-misaligned', 'rv64mi-p-lw-hd-misaligned', 'rv64mi-p-lh-hd-misaligned',
        'rv64mi-p-sd-hd-misaligned', 'rv64mi-p-sw-hd-misaligned', 'rv64mi-p-sh-hd-misaligned',
        'rv64ssvnapot-p-napot',
        'rv64uzfh-p-fadd', 'rv64uzfh-p-fclass', 'rv64uzfh-p-fcmp', 'rv64uzfh-p-fcvt',
        'rv64uzfh-p-fcvt_w', 'rv64uzfh-p-fdiv', 'rv64uzfh-p-fmadd', 'rv64uzfh-p-fmin',
        'rv64uzfh-p-ldst', 'rv64uzfh-p-move', 'rv64uzfh-p-recoding', 'rv64uzfhmin-p-fzfhmincvt',
    ]
    for name in keep:
        shutil.copy2(bdir / name, OUT / name)
    print(f'  xs-riscv-tests: {len(keep)} tests')


def patch_nexus_am(am: Path):
    """Apply minimal toolchain & finite-termination patches to OpenXiangShan/nexus-am."""
    # 1) Use riscv64-unknown-elf- with explicit lp64d ABI + zicsr/zifencei
    f = am / 'am/arch/isa/riscv64.mk'
    t = f.read_text()
    if 'CROSS_COMPILE ?= riscv64-unknown-elf-' not in t:
        t = t.replace('MARCH ?= rv64gc\n', 'MARCH ?= rv64gc_zicsr_zifencei\n')
        t = t.replace(
            'ifeq ($(LINUX_GNU_TOOLCHAIN),1)\nCROSS_COMPILE := riscv64-linux-gnu-\nelse\nCROSS_COMPILE := riscv64-unknown-linux-gnu-\nendif\n',
            'CROSS_COMPILE ?= riscv64-unknown-elf-\n',
        )
        t = t.replace(
            'COMMON_FLAGS  := -fno-pic -march=$(MARCH) -mcmodel=medany',
            'COMMON_FLAGS  := -fno-pic -march=$(MARCH) -mabi=lp64d -mcmodel=medany',
        )
        f.write_text(t)

    f = am / 'am/arch/riscv64-xs.mk'
    t = f.read_text()
    if 'zicsr_zifencei' not in t:
        t = t.replace('MARCH ?= rv64gc_zba_', 'MARCH ?= rv64gc_zicsr_zifencei_zba_')
    if '-print-libgcc-file-name' not in t:
        t = t.replace(
            '--start-group $(LINK_FILES) --end-group',
            '--start-group $(LINK_FILES) $(shell $(CC) $(COMMON_FLAGS) -print-libgcc-file-name) --end-group',
        )
    f.write_text(t)

    # 2) Avoid emutls __thread dependency in bare-metal mpe.c
    f = am / 'am/src/xs/isa/riscv/mpe.c'
    t = f.read_text()
    if '__thread intptr_t threadsense;' in t:
        t = t.replace(
            '  static __thread intptr_t threadsense;\n\n  asm volatile("fence;");\n\n  threadsense = !threadsense;\n  if (_atomic_add(&count, 1) == _ncpu()-1) {\n    count = 0;\n    sense = threadsense;\n  }\n  else while(sense != threadsense)',
            '  static intptr_t threadsense_arr[64] = {0};\n  intptr_t *ts = &threadsense_arr[_cpu() & 63];\n\n  asm volatile("fence;");\n\n  *ts = !(*ts);\n  if (_atomic_add(&count, 1) == _ncpu()-1) {\n    count = 0;\n    sense = *ts;\n  }\n  else while(sense != *ts)',
        )
        f.write_text(t)

    # 3) Make amtest_intr finite (7 ticks) and amtest_extintr concise & cleanly silenced on exit
    f = am / 'tests/amtest/src/tests/intr.c'
    t = f.read_text()
    if 'while (1)' in t:
        t = t.replace(
            'void hello_intr() {\n  printf("Hello, AM World @ " __ISA__ "\\n");\n  printf("  t = timer, d = device, y = yield\\n");\n  _intr_write(1);\n  // printf("hello intr written\\n");\n#if defined(__ARCH_RISCV64_XS_SOUTHLAKE) || defined(__ARCH_RISCV64_XS_SOUTHLAKE_FLASH)\n  for (volatile int i = 0; i < 512; i++) ;\n  _yield();\n#else\n  while (1) {\n    for (volatile int i = 0; i < 10000000; i++) ;\n    _yield();\n  }\n#endif\n}',
            'void hello_n(int n);\nvoid hello_intr_n(int n);\n\nvoid hello_intr() {\n  hello_intr_n(7);\n}',
        )
        f.write_text(t)

    f = am / 'tests/amtest/src/tests/extintr.c'
    t = f.read_text()
    if 'const uint32_t MAX_RAND_ITER = 50;' in t:
        t = t.replace('const uint32_t MAX_RAND_ITER = 50;', 'const uint32_t MAX_RAND_ITER = 4;')
        t = t.replace(
            '  hello_intr_n(10);\n  while (claim_count_all < MAX_RAND_ITER);',
            '  hello_intr_n(3);\n  while (claim_count_all < MAX_RAND_ITER);\n  for (int i = 0; i < (MAX_EXTERNAL_INTR + 31) / 32; i++) {\n    WRITE_WORD(INTR_RANDOM_ADDR(i), 0);\n    WRITE_INTR_REG(i, 0);\n  }\n  asm volatile("csrc sstatus, 2");',
        )
        f.write_text(t)


def build_nexus_am():
    am = ensure_repo('nexus-am', 'https://github.com/OpenXiangShan/nexus-am.git')
    patch_nexus_am(am)
    env = dict(os.environ, AM_HOME=str(am))

    # Build amtest variants
    n_am = 0
    for arg, name in [('h', 'hello'), ('i', 'intr'), ('z', 'soft_intr'), ('e', 'extintr'), ('c', 'pmp')]:
        shutil.rmtree(am / 'tests/amtest/build', ignore_errors=True)
        run(['make', '-C', str(am / 'tests/amtest'), 'ARCH=riscv64-xs', f'mainargs={arg}', '-j8'], env=env)
        shutil.copy2(am / 'tests/amtest/build/amtest-riscv64-xs.elf', OUT / f'amtest_{name}')
        n_am += 1

    # Standalone XiangShan nexus-am tests
    for t in ('crosspage-fetch', 'fma-wakeup', 'zacas'):
        tdir = am / 'tests' / t
        shutil.rmtree(tdir / 'build', ignore_errors=True)
        run(['make', '-C', str(tdir), 'ARCH=riscv64-xs', '-j8'], env=env)
        elf = next((tdir / 'build').glob('*.elf'))
        shutil.copy2(elf, OUT / f'am_{t}')
        n_am += 1

    # All 33 official cputest workloads
    n_cpu = 0
    for src in sorted((am / 'tests/cputest/tests').glob('*.c')):
        t = src.stem
        run(['make', '-C', str(am / 'tests/cputest'), 'ARCH=riscv64-xs', f'ALL={t}', '-j8'], env=env)
        shutil.copy2(am / f'tests/cputest/build/{t}-riscv64-xs.elf', OUT / f'cputest_{t}')
        n_cpu += 1
    print(f'  nexus-am: {n_am} amtest/standalone + {n_cpu} cputest')


def build_xs_os_stress_and_r2r():
    OUT_XS.mkdir(parents=True, exist_ok=True)
    run([
        'riscv64-unknown-elf-gcc', '-march=rv64gc_zicsr_zifencei', '-mabi=lp64d', '-mcmodel=medany',
        '-O2', '-std=gnu11', '-nostdlib', '-nostartfiles', '-ffreestanding', '-fno-builtin',
        '-T', str(COM / 'rv64_link.ld'), '-I', str(COM),
        str(COM / 'rv64_crt0.S'), str(COM / 'xs/xs_os_irq_mmu_stress.c'),
        '-lgcc', '-o', str(OUT_XS / 'xs_os_irq_mmu_stress'),
    ])
    print('  built rv64/xs/xs_os_irq_mmu_stress')

    r2r = ROOT / 'rtl/xiangshan/ready-to-run'
    OUT_BENCH.mkdir(parents=True, exist_ok=True)
    for b in ('microbench.bin', 'coremark-2-iteration.bin'):
        if (r2r / b).exists():
            shutil.copy2(r2r / b, OUT_BENCH / b)
    print('  copied ready-to-run workloads to rv64/xs_official_bench/')


if __name__ == '__main__':
    OUT.mkdir(parents=True, exist_ok=True)
    build_xs_riscv_tests()
    build_nexus_am()
    build_xs_os_stress_and_r2r()
    print(f'DONE: {len(list(OUT.iterdir()))} official tests in {OUT}')
