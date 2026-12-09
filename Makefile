# CompSys A3 - MiniRISC simulator / JIT
#
#   make run-native PROG=fib   build for your own PC and run (plain interpreter only!)
#   make run PROG=fib          build for RISC-V (gcc.py, needs eduroam/VPN) and run in the simulator
#   make test                  run every tests/*.s natively and compare with tests/*.expected
#   make clean
#
# PROG=name picks tests/name.s or tests/name.<anything>.s. Without PROG the built-in fib(20) is used.
# The RISC-V simulator is not in the repo: point SIM at it, e.g.  make run SIM=~/compSys-e2026/tools/riscv-sim/sim-linux

PROG     ?=
SIM      ?= ./sim-linux
SIMFLAGS ?=
OPT      ?= -O1
PYTHON   ?= python3
CC       ?= gcc
CFLAGS   ?= -O2 -Wall -Wno-main -Wno-implicit-fallthrough

BUILD := build

ifneq ($(PROG),)
  SRC := $(firstword $(wildcard tests/$(PROG).s tests/$(PROG).*.s))
  ifeq ($(SRC),)
    $(error No test program found for PROG=$(PROG) - expected tests/$(PROG).s)
  endif
  INC    := $(BUILD)/$(PROG).inc
  NAME   := $(PROG)
else
  INC    :=
  NAME   := default
endif

NATIVE := $(BUILD)/$(NAME)_native
ELF    := $(BUILD)/$(NAME).elf

.PHONY: native riscv run-native run test clean
.SECONDARY:

native: $(NATIVE)
riscv:  $(ELF)

# MiniRISC assembly -> lines of "Mem[i] = 0x....;" (grep drops the label table the assembler prints)
$(BUILD)/%.inc: $(SRC) assembler.py | $(BUILD)
	$(PYTHON) assembler.py $< | grep 'Mem\[' > $@

# Native build: quick testing of the plain interpreter on your own machine
$(NATIVE): interpreter.c $(INC) | $(BUILD)
	$(CC) $(CFLAGS) $(if $(INC),-DPROGRAM='"$(INC)"') interpreter.c -o $@

# RISC-V build: gcc.py preprocesses on your machine and cannot take -D flags,
# so the defines are put at the top of a temporary copy of interpreter.c.
$(ELF): interpreter.c lib.c lib.h $(INC) | $(BUILD)
	{ echo '#define RISCV 1'; \
	  $(if $(INC),echo '#define PROGRAM "$(INC)"';) \
	  echo '#line 1 "interpreter.c"'; cat interpreter.c; } > $(BUILD)/$(NAME)_riscv.c
	riscv-none-elf-gcc -march=rv32im -mabi=ilp32 -fno-tree-loop-distribute-patterns -static -nostartfiles -nostdlib -I. $(OPT) $(BUILD)/$(NAME)_riscv.c lib.c -o $@

run-native: $(NATIVE)
	-./$(NATIVE)   # "-": Exit() returns -1, which is normal

run: $(ELF)
	-$(SIM) $(SIMFLAGS) $(ELF)

# Every tests/X.s that has a tests/X.expected is run natively and its output compared.
TESTS := $(patsubst tests/%.expected,%,$(wildcard tests/*.expected))
test:
	@pass=0; fail=0; \
	for t in $(TESTS); do \
	  $(MAKE) -s native PROG=$$t >/dev/null || { echo "BUILD FAIL $$t"; fail=$$((fail+1)); continue; }; \
	  if ./$(BUILD)/$${t}_native 2>&1 | diff -q - tests/$$t.expected >/dev/null; \
	    then echo "ok   $$t"; pass=$$((pass+1)); \
	    else echo "FAIL $$t"; fail=$$((fail+1)); fi; \
	done; echo "$$pass passed, $$fail failed"; [ $$fail -eq 0 ]

$(BUILD):
	mkdir -p $@

clean:
	rm -rf $(BUILD)
