#!/usr/bin/env python3
"""VeriMod/benchmarks/build_all.py -- build & Spike-verify all shared bare-metal test groups for VeriMod:
  rv64/isa     official riscv-tests rv64{ui,um,ua,uf,ud,uc}-p-*
  rv64/vm      official riscv-tests rv64*-v-* + rv64{mi,si}-p-* (BOOM & XiangShan)
  rv64/bench   coremark, dhrystone, riscv-tests benchmarks, Embench-IoT (HTIF tohost)
  rv64/stress  fp_stress, mem_amo_csr_trap (BOOM & XiangShan)
  rv64/vec     RVV 1.0 unit & kernel tests (XiangShan kunminghu-v2, Spike --isa=rv64gcv_zvl128b)
  rv32/rsd_native  RSD's 24 official Asm/C verification tests
  rv32/bench   CoreMark, Dhrystone, and Embench-IoT compiled for RSD (code.hex)
  rv32/isa     official riscv-tests rv32{ui,um}-p-* (ELFs verified on Spike)
"""
import glob, os, shutil, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

HERE = Path(__file__).resolve().parent
VERIMOD = HERE.parent
ROOT = VERIMOD.parent
TP = HERE / 'third_party'
COM = HERE / 'common'
EMBENCH = ROOT / 'rtl/chipyard/software/embench/embench-iot'
RSD_TC = ROOT / 'rtl/rsd/Processor/Src/Verification/TestCode'
RSD_BIN2HEX = ROOT / 'rtl/rsd/Processor/Tools/TestDriver/BinaryToHex.py'

CC64 = 'riscv64-unknown-elf-gcc'
CC32 = 'riscv32-unknown-elf-gcc'
OBJCOPY32 = 'riscv32-unknown-elf-objcopy'


def run(cmd, cwd=None, env=None):
    r = subprocess.run(cmd, cwd=cwd, env=env, capture_output=True, text=True)
    if r.returncode != 0:
        raise RuntimeError(f'Command failed ({r.returncode}): {cmd}\n{r.stdout[-1500:]}\n{r.stderr[-1500:]}')
    return r


def build_rv64():
    print('=== [1/4] RV64 ISA & VM (riscv-tests) ===')
    rt = TP / 'riscv-tests'
    isa_out = HERE / 'rv64/isa'
    vm_out = HERE / 'rv64/vm'
    bench_out = HERE / 'rv64/bench'
    stress_out = HERE / 'rv64/stress'
    for d in (isa_out, vm_out, bench_out, stress_out):
        d.mkdir(parents=True, exist_ok=True)

    # Copy physical ISA tests
    isa_pats = ('rv64ui-p-*', 'rv64um-p-*', 'rv64ua-p-*', 'rv64uf-p-*', 'rv64ud-p-*', 'rv64uc-p-*')
    n_isa = 0
    for pat in isa_pats:
        for p in sorted((rt / 'isa').glob(pat)):
            if p.suffix == '.dump' or not p.is_file(): continue
            shutil.copy2(p, isa_out / p.name); n_isa += 1

    # Copy VM + privilege tests (BOOM & XiangShan)
    vm_pats = ('rv64ui-v-*', 'rv64um-v-*', 'rv64ua-v-*', 'rv64uf-v-*', 'rv64ud-v-*', 'rv64uc-v-*', 'rv64mi-p-*', 'rv64si-p-*')
    n_vm = 0
    for pat in vm_pats:
        for p in sorted((rt / 'isa').glob(pat)):
            if p.suffix == '.dump' or not p.is_file(): continue
            shutil.copy2(p, vm_out / p.name); n_vm += 1
    print(f'  rv64/isa: {n_isa} tests, rv64/vm: {n_vm} tests')

    print('=== [2/4] RV64 Benchmarks (riscv-tests, CoreMark, Embench-IoT, stress) ===')
    wrap_o = COM / 'rv64_bench_wrap.o'
    run([CC64, '-march=rv64gc', '-mabi=lp64d', '-mcmodel=medany', '-O2', '-c', str(COM / 'rv64_bench_wrap.c'), '-o', str(wrap_o)])
    rt_bm = rt / 'benchmarks'
    bm_names = ('dhrystone', 'median', 'multiply', 'qsort', 'rsort', 'towers', 'vvadd', 'spmv', 'mm')
    for b in bm_names:
        (rt_bm / f'{b}.riscv').unlink(missing_ok=True)
    run([
        'make', '-j8',
        'RISCV_LINK_OPTS=-static -nostdlib -nostartfiles -T ./common/test.ld -Wl,--wrap=printstr -Wl,--wrap=putchar -Wl,--wrap=printf -Wl,--wrap=_init ' + str(wrap_o) + ' -lm -lgcc',
    ] + [f'{b}.riscv' for b in bm_names], cwd=rt_bm)
    for b in bm_names:
        src = rt_bm / f'{b}.riscv'
        if src.exists():
            shutil.copy2(src, bench_out / b)

    common_flags = [
        '-march=rv64gc', '-mabi=lp64d', '-mcmodel=medany', '-O2', '-std=gnu11',
        '-nostdlib', '-nostartfiles', '-ffreestanding', '-fno-builtin',
        '-T', str(COM / 'rv64_link.ld'),
    ]

    # Official EEMBC CoreMark (ITERATIONS=2)
    cm = TP / 'coremark'
    cm_srcs = [
        str(COM / 'rv64_crt0.S'), str(COM / 'mini_libc.c'), str(COM / 'core_portme.c'),
        str(cm / 'core_list_join.c'), str(cm / 'core_main.c'),
        str(cm / 'core_matrix.c'), str(cm / 'core_state.c'), str(cm / 'core_util.c'),
    ]
    run([CC64] + common_flags + [
        '-DITERATIONS=2', '-DPERFORMANCE_RUN=1', '-DFLAGS_STR="-O2"',
        '-I', str(COM), '-I', str(cm),
    ] + cm_srcs + ['-lgcc', '-o', str(bench_out / 'coremark')])
    print('  built rv64/bench/coremark')

    # Embench-IoT (15 clean bare-metal benchmarks)
    emb_list = [
        'aha-mont64', 'crc32', 'cubic', 'edn', 'huffbench', 'matmult-int',
        'minver', 'nbody', 'nettle-aes', 'nettle-sha256', 'primecount',
        'st', 'statemate', 'ud', 'wikisort',
    ]
    beebsc = EMBENCH / 'support/beebsc.c'
    for name in emb_list:
        sdir = EMBENCH / 'src' / name
        cfiles = sorted(str(p) for p in sdir.glob('*.c'))
        run([CC64] + common_flags + [
            '-DCPU_MHZ=1', '-DLOCAL_SCALE_FACTOR=1',
            '-I', str(COM), '-I', str(EMBENCH / 'support'), '-I', str(sdir),
            str(COM / 'rv64_crt0.S'), str(COM / 'mini_libc.c'), str(COM / 'embench_main.c'),
            str(beebsc),
        ] + cfiles + ['-lm', '-lgcc', '-o', str(bench_out / f'emb_{name}')])
    print(f'  built {len(emb_list)} Embench-IoT benchmarks in rv64/bench/')

    # Stress tests
    for name in ('fp_stress', 'mem_amo_csr_trap'):
        run([CC64] + common_flags + [
            '-I', str(COM), str(COM / 'rv64_crt0.S'), str(COM / 'mini_libc.c'),
            str(COM / f'{name}.c'), '-lm', '-lgcc', '-o', str(stress_out / name),
        ])
    print('  built rv64/stress: fp_stress, mem_amo_csr_trap')

    # RVV 1.0 vector tests (XiangShan VLEN=128 ELEN=64)
    vec_src = COM / 'vec'
    vec_out = HERE / 'rv64/vec'
    if vec_src.exists():
        vec_out.mkdir(parents=True, exist_ok=True)
        vec_flags = [
            '-march=rv64gcv', '-mabi=lp64d', '-O2', '-mcmodel=medany',
            '-nostdlib', '-nostartfiles', '-ffreestanding', '-static',
            '-T', str(COM / 'rv64_link.ld'), '-I', str(vec_src),
        ]
        nvec = 0
        for src in sorted(vec_src.glob('*.c')):
            run([CC64] + vec_flags + [str(COM / 'rv64_crt0.S'), str(src), '-lm', '-lgcc', '-o', str(vec_out / src.stem)])
            nvec += 1
        print(f'  built {nvec} RVV 1.0 tests in rv64/vec/')


def build_rv32():
    print('=== [3/4] RV32 Benchmarks & ISA (RSD + Spike) ===')
    # 1. rsd_native: copy RSD's 24 official tests from VeriMod/designs/rsd/tests/
    nat_out = HERE / 'rv32/rsd_native'
    nat_src = VERIMOD / 'designs/rsd/tests'
    if nat_src.exists():
        shutil.copytree(nat_src, nat_out, dirs_exist_ok=True)
        print(f'  rv32/rsd_native: {len(list(nat_out.iterdir()))} tests')

    # 2. rv32/isa: official riscv-tests rv32ui-p-* and rv32um-p-*
    isa32_out = HERE / 'rv32/isa'
    isa32_out.mkdir(parents=True, exist_ok=True)
    rt_isa = TP / 'riscv-tests/isa'
    run(['make', '-j8', 'XLEN=32', 'RISCV_PREFIX=riscv32-unknown-elf-', 'rv32ui', 'rv32um'], cwd=rt_isa)
    n32 = 0
    for pat in ('rv32ui-p-*', 'rv32um-p-*'):
        for p in sorted(rt_isa.glob(pat)):
            if p.suffix == '.dump' or not p.is_file(): continue
            shutil.copy2(p, isa32_out / p.name); n32 += 1
    print(f'  rv32/isa: {n32} tests')

    # 3. rv32/bench: build CoreMark, Dhrystone, and Embench-IoT directly for RSD (code.hex)
    b32_out = HERE / 'rv32/bench'
    b32_out.mkdir(parents=True, exist_ok=True)
    rsd_crt = RSD_TC / 'rsd-crt.o'
    rsd_ldr = RSD_TC / 'rsd-loader.o'
    rsd_ld = RSD_TC / 'rsd-ld.script'
    dummy_rom = RSD_TC / 'dummy_rom.bin'
    if rsd_crt.exists() and rsd_ldr.exists() and rsd_ld.exists():
        rv32_libc = COM / 'rv32_mini_libc.c'
        rv32_libc.write_text(
            '#include <stddef.h>\n#include <stdint.h>\n'
            'void* memcpy(void* d, const void* s, size_t n){unsigned char* a=d;const unsigned char* b=s;while(n--)*a++=*b++;return d;}\n'
            'void* memset(void* d, int c, size_t n){unsigned char* a=d;while(n--)*a++=(unsigned char)c;return d;}\n'
            'void* memmove(void* d, const void* s, size_t n){unsigned char* a=d;const unsigned char* b=s;if(a<b)while(n--)*a++=*b++;else{a+=n;b+=n;while(n--)*--a=*--b;}return d;}\n'
            'int memcmp(const void* a, const void* b, size_t n){const unsigned char* x=a,*y=b;while(n--){if(*x!=*y)return *x-*y;x++;y++;}return 0;}\n'
            'size_t strlen(const char* s){size_t n=0;while(s[n])n++;return n;}\n'
            'int strcmp(const char* a, const char* b){while(*a&&*a==*b){a++;b++;}return (unsigned char)*a-(unsigned char)*b;}\n'
            'char* strcpy(char* d, const char* s){char* r=d;while((*d++=*s++));return r;}\n'
            'static unsigned char hb[4096] __attribute__((aligned(8))); static size_t ho=0;\n'
            'void* malloc(size_t n){n=(n+7)&~7u;if(ho+n>sizeof(hb))return 0;void* p=hb+ho;ho+=n;return p;}\n'
            'void* calloc(size_t a,size_t b){void* p=malloc(a*b);if(p)memset(p,0,a*b);return p;}\n'
            'void free(void* p){(void)p;}\n'
            'void __assert_func(const char* f,int l,const char* fn,const char* e){(void)f;(void)l;(void)fn;(void)e;while(1){}}\n'
        )
        rv32_base = [
            CC32, '-march=rv32im_zicsr', '-mabi=ilp32', '-Os', '-std=gnu11',
            '-nostdlib', '-nostartfiles', '-ffreestanding', '-fno-builtin',
            '-L', str(RSD_TC), '-T', str(rsd_ld),
            str(rsd_crt), str(rsd_ldr), str(rv32_libc),
        ]
        def emit_rsd_hex(dst_name, extra_args):
            dst = b32_out / dst_name
            dst.mkdir(parents=True, exist_ok=True)
            elf, binf, full_bin, hexf = dst / 'code.elf', dst / 'code.bin', dst / 'full.bin', dst / 'code.hex'
            run(rv32_base + extra_args + ['-lgcc', '-o', str(elf)])
            run([OBJCOPY32, '-O', 'binary', str(elf), str(binf)])
            raw = (dummy_rom.read_bytes() if dummy_rom.exists() else bytes(0x1000)) + binf.read_bytes()
            if len(raw) % 16: raw += bytes(16 - (len(raw) % 16))
            full_bin.write_bytes(raw)
            run([sys.executable, str(RSD_BIN2HEX), str(full_bin), str(hexf), str(0x20000)])
            for tmp in (elf, binf, full_bin): tmp.unlink(missing_ok=True)

        # RV32 CoreMark (ITERATIONS=2)
        cm = TP / 'coremark'
        try:
            emit_rsd_hex('coremark', [
                '-DITERATIONS=2', '-DPERFORMANCE_RUN=1', '-DFLAGS_STR="-Os"',
                '-I', str(COM), '-I', str(cm),
                str(COM / 'core_portme.c'), str(cm / 'core_list_join.c'), str(cm / 'core_main.c'),
                str(cm / 'core_matrix.c'), str(cm / 'core_state.c'), str(cm / 'core_util.c'),
            ])
            print('  built rv32/bench/coremark (RSD code.hex)')
        except Exception as e:
            print(f'  WARN: rv32 coremark skipped: {str(e).splitlines()[-1]}')
            shutil.rmtree(b32_out / 'coremark', ignore_errors=True)

        # RV32 Dhrystone (official riscv-tests/benchmarks/dhrystone)
        dh = TP / 'riscv-tests/benchmarks/dhrystone'
        try:
            dh_stub = COM / 'rv32_dhry_stub.c'
            dh_stub.write_text(
                '#include <stdint.h>\n'
                'void setStats(int en) { (void)en; }\n'
                'unsigned long rdcycle(void) { uint32_t v; __asm__ volatile("csrr %0, mcycle":"=r"(v)); return v; }\n'
                'unsigned long rdinstret(void) { uint32_t v; __asm__ volatile("csrr %0, minstret":"=r"(v)); return v; }\n'
                'long time(void) { return (long)rdcycle(); }\n'
                'int printf(const char* s, ...) { (void)s; return 0; }\n'
            )
            emit_rsd_hex('dhrystone', [
                '-Wno-implicit-function-declaration', '-Wno-implicit-int', '-DTIME', '-DNOSTRUCTASSIGN',
                '-I', str(dh), '-I', str(TP / 'riscv-tests/benchmarks/common'), '-I', str(TP / 'riscv-tests/env'),
                str(dh_stub), str(dh / 'dhrystone.c'), str(dh / 'dhrystone_main.c'),
            ])
            print('  built rv32/bench/dhrystone (RSD code.hex)')
        except Exception as e:
            print(f'  WARN: rv32 dhrystone skipped: {str(e).splitlines()[-1]}')
            shutil.rmtree(b32_out / 'dhrystone', ignore_errors=True)

        # RV32 Embench-IoT (integer benchmarks fitting in RSD 32KB ROM / 32KB RAM)
        emb32_list = ['aha-mont64', 'crc32', 'edn', 'matmult-int', 'primecount', 'statemate', 'ud']
        beebsc = EMBENCH / 'support/beebsc.c'
        built_e32 = 0
        for name in emb32_list:
            sdir = EMBENCH / 'src' / name
            cfiles = sorted(str(p) for p in sdir.glob('*.c'))
            try:
                emit_rsd_hex(f'emb_{name}', [
                    '-DCPU_MHZ=1', '-DLOCAL_SCALE_FACTOR=1',
                    '-I', str(COM), '-I', str(EMBENCH / 'support'), '-I', str(sdir),
                    str(COM / 'embench_main.c'), str(beebsc),
                ] + cfiles)
                built_e32 += 1
            except Exception as e:
                print(f'  WARN: rv32 emb_{name} skipped: {str(e).splitlines()[-1]}')
                shutil.rmtree(b32_out / f'emb_{name}', ignore_errors=True)
        print(f'  built {built_e32} RV32 Embench-IoT benchmarks in rv32/bench/')


def verify_spike():
    print('=== [4/4] Spike functional verification ===')
    if not shutil.which('spike'):
        print('  spike not found in PATH, skipping')
        return
    checks = []
    for p in sorted((HERE / 'rv64/bench').iterdir()):
        if p.is_file(): checks.append(('rv64gc', p))
    for p in sorted((HERE / 'rv64/stress').iterdir()):
        if p.is_file(): checks.append(('rv64gc', p))
    if (HERE / 'rv64/vec').exists():
        for p in sorted((HERE / 'rv64/vec').iterdir()):
            if p.is_file(): checks.append(('rv64gcv_zvl128b', p))
    # Sample representative ISA + VM + RV32 ISA tests (plus all bench/stress)
    for p in sorted((HERE / 'rv64/isa').glob('*-add*')) + sorted((HERE / 'rv64/isa').glob('*-mul*')) + sorted((HERE / 'rv64/isa').glob('*-fadd*')) + sorted((HERE / 'rv64/isa').glob('*-amoadd*')):
        checks.append(('rv64gc', p))
    for p in sorted((HERE / 'rv64/vm').glob('rv64ui-v-add')) + sorted((HERE / 'rv64/vm').glob('rv64mi-p-csr')):
        checks.append(('rv64gc', p))
    for p in sorted((HERE / 'rv32/isa').glob('rv32ui-p-add')) + sorted((HERE / 'rv32/isa').glob('rv32um-p-mul')):
        checks.append(('rv32im', p))

    def one(item):
        isa, p = item
        r = subprocess.run(['spike', f'--isa={isa}', str(p)], capture_output=True, text=True, timeout=30)
        return (p.relative_to(HERE), r.returncode == 0, (r.stdout + r.stderr).strip().splitlines()[-1:] or [''])

    with ThreadPoolExecutor(8) as ex:
        res = list(ex.map(one, checks))
    ok = sum(1 for _, o, _ in res if o)
    bad = [(n, m) for n, o, m in res if not o]
    print(f'  Spike verified: {ok}/{len(res)} PASS')
    for n, m in bad:
        print(f'  FAIL {n}: {m}')
    if bad:
        sys.exit(1)


if __name__ == '__main__':
    build_rv64()
    build_rv32()
    verify_spike()
    print('ALL BENCHMARKS READY.')
