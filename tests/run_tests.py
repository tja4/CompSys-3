#!/usr/bin/env python3
"""
Runs every MiniRISC test program in tests/*.s twice on the RISC-V simulator:
  1. WITHOUT the JIT (the original interpreter, simulate_insn only) -> the correct answer
  2. WITH the JIT (jit_compile)
and checks that both print exactly the same. It also prints how many RISC-V
instructions each run took, which gives the speed measurements for the report.

Usage (from the repo folder):   python3 tests/run_tests.py
Needs riscv-none-elf-gcc on PATH (or set RISCV_GCC) and sim-linux in the repo folder.
"""
import os, re, subprocess, sys, glob

ROOT  = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TESTS = os.path.join(ROOT, "tests")
BUILD = os.path.join(TESTS, "build")
GCC   = os.environ.get("RISCV_GCC", "riscv-none-elf-gcc")
SIM   = os.path.join(ROOT, "sim-linux")
FLAGS = ["-march=rv32im", "-mabi=ilp32", "-fno-tree-loop-distribute-patterns",
         "-static", "-nostartfiles", "-nostdlib", "-I" + ROOT, "-O1"]

def assemble(path):
    """MiniRISC assembly -> the 'Mem[i] = 0x....;' lines from assembler.py"""
    r = subprocess.run([sys.executable, os.path.join(ROOT, "assembler.py"), path],
                       capture_output=True, text=True)
    if r.returncode != 0:
        raise RuntimeError("assembler: " + (r.stderr or r.stdout).strip())
    return "\n".join(l for l in r.stdout.splitlines() if l.strip().startswith("Mem["))

def make_source(mem_lines, use_jit):
    """A copy of interpreter.c where init_mem loads the test program instead of fib."""
    src = open(os.path.join(ROOT, "interpreter.c")).read()
    i = src.index("void init_mem")
    j = src.index("\n}\n", i)
    src = src[:i] + "void init_mem(uint16_t* Mem) {\n" + mem_lines + src[j:]
    if not use_jit:
        src = src.replace("&jit_compile", "&simulate_insn")   # plain interpreter
    return "#define RISCV 1\n" + src

def build_and_run(name, mem_lines, use_jit):
    tag = "jit" if use_jit else "nojit"
    c_file   = os.path.join(BUILD, f"{name}_{tag}.c")
    elf_file = os.path.join(BUILD, f"{name}_{tag}.elf")
    summary  = os.path.join(BUILD, f"{name}_{tag}_summary.txt")
    open(c_file, "w").write(make_source(mem_lines, use_jit))
    r = subprocess.run([GCC] + FLAGS + [c_file, os.path.join(ROOT, "lib.c"), "-o", elf_file],
                       capture_output=True, text=True)
    if r.returncode != 0:
        raise RuntimeError("compile error:\n" + r.stderr)
    try:
        r = subprocess.run([SIM, elf_file, "-s", summary], capture_output=True, text=True, timeout=60)
    except subprocess.TimeoutExpired:
        return "TIMEOUT (infinite loop?)\n", None
    out = r.stdout
    if r.returncode < 0:
        out += f"\nCRASHED (signal {-r.returncode})\n"
    m = re.search(r"Simulated (\d+) instructions", open(summary).read() if os.path.exists(summary) else "")
    return out, (int(m.group(1)) if m else None)

def main():
    os.makedirs(BUILD, exist_ok=True)
    files = sorted(glob.glob(os.path.join(TESTS, "*.s")))
    print(f"{'test':<16} {'result':<6} {'insns without JIT':>18} {'insns with JIT':>15} {'speedup':>8}")
    failed = 0
    for path in files:
        name = os.path.basename(path).split(".")[0]
        try:
            mem = assemble(path)
            want, n_ref = build_and_run(name, mem, use_jit=False)
            got,  n_jit = build_and_run(name, mem, use_jit=True)
        except RuntimeError as e:
            print(f"{name:<16} ERROR  {e}")
            failed += 1
            continue
        ok = (want == got)
        speed = f"{n_ref / n_jit:.2f}x" if n_ref and n_jit else "-"
        print(f"{name:<16} {'ok' if ok else 'FAIL':<6} {n_ref or '-':>18} {n_jit or '-':>15} {speed:>8}")
        if not ok:
            failed += 1
            w, g = want.splitlines(), got.splitlines()
            for k in range(max(len(w), len(g))):
                a = w[k] if k < len(w) else "(nothing)"
                b = g[k] if k < len(g) else "(nothing)"
                if a != b:
                    print(f"    line {k+1}: expected {a!r}, JIT printed {b!r}")
    print(f"\n{len(files) - failed} passed, {failed} failed")
    sys.exit(1 if failed else 0)

main()
