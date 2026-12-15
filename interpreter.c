#include <stdint.h>

uint16_t Mem[65536];

uint16_t Regs[16];

void simulate(uint16_t* Mem, uint16_t* Regs);
void PrintString(const char* str);
void Exit();

void init_mem(uint16_t* Mem) { // just an example. Will print fib(20). You can put a different MiniRISC program here.
    Mem[0] = 0xF200;
    Mem[1] = 0x0014;
    Mem[2] = 0xF10A;
    Mem[3] = 0x000D;
    Mem[4] = 0xF700;
    Mem[5] = 0x000B;
    Mem[6] = 0xA000;
    Mem[7] = 0xF700;
    Mem[8] = 0x000C;
    Mem[9] = 0xA000;
    Mem[10] = 0xF700;
    Mem[11] = 0x000A;
    Mem[12] = 0xA000;
    Mem[13] = 0xF300;
    Mem[14] = 0x0002;
    Mem[15] = 0xE223;
    Mem[16] = 0x002A;
    Mem[17] = 0xFFF1;
    Mem[18] = 0x0003;
    Mem[19] = 0xF1F9;
    Mem[20] = 0x0000;
    Mem[21] = 0xF2F9;
    Mem[22] = 0x0001;
    Mem[23] = 0xF221;
    Mem[24] = 0x0001;
    Mem[25] = 0xF10A;
    Mem[26] = 0x000D;
    Mem[27] = 0xF2F9;
    Mem[28] = 0x0002;
    Mem[29] = 0xF2F8;
    Mem[30] = 0x0001;
    Mem[31] = 0xF221;
    Mem[32] = 0x0002;
    Mem[33] = 0xF10A;
    Mem[34] = 0x000D;
    Mem[35] = 0xF3F8;
    Mem[36] = 0x0002;
    Mem[37] = 0x0223;
    Mem[38] = 0xF1F8;
    Mem[39] = 0x0000;
    Mem[40] = 0xFFF0;
    Mem[41] = 0x0003;
    Mem[42] = 0xF01A;
    Mem[43] = 0x0000;
}

void init_regs(uint16_t* Regs) {
  Regs[0] = 0;       // should appear always as 0
  Regs[15] = 0xFFFF; // stack pointer, should point to end of memory
}

void main() {
  init_mem(Mem);
  init_regs(Regs);
  simulate(Mem, Regs);
  // don't come her, but if we do
  PrintString("Simulation went to 0\n");
  Exit();
}

// little helpers
void syscall();
int eval_condition(int condition, uint16_t x, uint16_t y);

// Called one insn at a time to simulate it.
uint16_t simulate_insn(uint16_t PC, uint16_t* Mem, uint16_t* Regs) {

    uint16_t IR = Mem[PC];
    int d = 0xF & (IR >> 8);
    int a = 0xF & (IR >> 4);
    int b = 0xF & IR;
    int c = d;
    uint16_t NextPC = PC + 1;
    switch (IR >> 12) {
      case 0: Regs[d] = Regs[a] + Regs[b]; break;
      case 1: Regs[d] = Regs[a] - Regs[b]; break;
      case 2: Regs[d] = Regs[a] & Regs[b]; break;
      case 3: Regs[d] = Regs[a] | Regs[b]; break;
      case 4: Regs[d] = Regs[a] ^ Regs[b]; break;
      case 5: Regs[d] = Regs[a] << Regs[b]; break;
      case 6: Regs[d] = ((int16_t)Regs[a]) >>  Regs[b]; break;;
      case 7: Regs[d] = Regs[a] >> Regs[b]; break;
      case 8: Regs[d] = Mem[Regs[a] + Regs[b]]; break;
      case 9: Mem[Regs[a] + Regs[b]] = Regs[d]; break;
      case 0xA: syscall();
      case 0xB: case 0xC: break; case 0xD: break; // nop
      case 0xE: 
        NextPC = PC+2;
        if (eval_condition(c, Regs[a], Regs[b])) {
          uint16_t IR2 = Mem[PC+1];
          NextPC = IR2;
        }
        break;
      case 0xF: {
        uint16_t IR2 = Mem[PC+1]; NextPC = PC+2;
        switch (b) {
          case 0: Regs[d] = Regs[a] + IR2; break;
          case 1: Regs[d] = Regs[a] - IR2; break;
          case 2: Regs[d] = Regs[a] & IR2; break;
          case 3: Regs[d] = Regs[a] | IR2; break;
          case 4: Regs[d] = Regs[a] ^ IR2; break;
          case 5: Regs[d] = Regs[a] << IR2; break;
          case 6: Regs[d] = ((int16_t)Regs[a]) >> IR2; break;
          case 7: Regs[d] = Regs[a] >> IR2; break;
          case 8: Regs[d] = Mem[Regs[a] + IR2]; break;
          case 9: Mem[Regs[a] + IR2] = Regs[d]; break;
          case 0xA: if (d) Regs[d] = NextPC; NextPC = Regs[a] + IR2; break;
        }
      }
    }
    Regs[0] = 0; // r0 is always zero!
    return NextPC;
}

// little helper function for conditional jumps
int eval_condition(int condition, uint16_t x, uint16_t y) {
  switch(condition) {
    case 0 : return x == y;
    case 1 : return x != y;
    case 2 : return (int16_t)x < (int16_t)y;
    case 3 : return (int16_t)x >= (int16_t)y;
    case 4 : return x < y;
    case 5 : return x >= y;
  }
  return 0;
}

// Type of function simulating an instruction
typedef uint16_t (*sim_func)(uint16_t, uint16_t*, uint16_t*);

// Installed simulator functions - one entry for each possible instruction start address
sim_func simulators[65536];

uint32_t code_buffer[65536]; // buffer for code
int code_buffer_index = 0; // size of code buffer

// emit helper function
void emit (uint32_t insn) {
  code_buffer[code_buffer_index++] = insn;
}

// immediate instructions: lhu, addi, jalr (ret)
uint32_t encode_I(int imm, int rs1, int funct3, int rd, int opcode) {
  return ((imm & 0xFFF) << 20) | (rs1 << 15) | (funct3 << 12) | (rd << 7) | opcode;
}

// register instructions: add, sub, and, or, xor, sll, sra, srl
uint32_t encode_R(int funct7, int rs2, int rs1, int funct3, int rd, int opcode) {
  return (funct7 << 25) | (rs2 << 20) | (rs1 << 15) | (funct3 << 12) | (rd << 7) | opcode;
}

// store instructions: sh
uint32_t encode_S(int imm, int rs2, int rs1, int funct3, int opcode) {
  return (((imm >> 5) & 0x7F) << 25) | (rs2 << 20) | (rs1 << 15)
       | (funct3 << 12) | ((imm & 0x1F) << 7) | opcode;
}

// b type: jcc
uint32_t encode_B(int imm, int rs2, int rs1, int funct3, int opcode) {
  return (((imm >> 12) & 1) << 31) | (((imm >> 5) & 0x3F) << 25)
       | (rs2 << 20) | (rs1 << 15) | (funct3 << 12)
       | (((imm >> 1) & 0xF) << 8) | (((imm >> 11) & 1) << 7) | opcode;
}

// u type: lui
uint32_t encode_U(int imm20, int rd, int opcode) {
  return ((imm20 & 0xFFFFF) << 12) | (rd << 7) | opcode;
}

// vores definationer
#define ZERO 0
#define RA   1
#define T0   5
#define T1   6
#define A0  10
#define A1  11
#define A2  12

void emit_ret() { emit(encode_I(0, RA, 0, ZERO, 0x67)); } // return

void emit_ret_next(int n) { // return PC+n
  emit(encode_I(n, A0, 0, A0, 0x13)); // addi a0,a0,n
  emit_ret();
}

void emit_li(int rd, int value) { // load immediate, helps load the 16-bit value
  int hi = (value + 0x800) >> 12;
  int lo = value - (hi << 12);
  if (hi == 0) {
    emit(encode_I(lo, ZERO, 0, rd, 0x13));  // addi rd,zero,lo
  } else {
    emit(encode_U(hi, rd, 0x37)); // lui  rd,hi
    emit(encode_I(lo, rd, 0, rd, 0x13));  // addi rd,rd,lo
  }
}
// buffers to make add sub and or xor sll sra srl shorter
static const int buf1[8] = {0, 0, 7, 6, 4, 1, 5, 5};   
static const int buf2[8] = {0, 32, 0, 0, 0, 0, 32, 0};

// again, just a helper function to make the cases shorter
void emit_alu(int op, int d, int a) {
  emit(encode_I(2*a, A2, op == 6 ? 1 : 5, T0, 0x03)); // ensures lh for asr and lhu for all others
  emit(encode_R(buf2[op], T1, T0, buf1[op], T0, 0x33));
  if (d != 0) emit(encode_S(2*d, T0, A2, 1, 0x23)); // sh t0, 2d(a2)
}

// helper functions for memory access
void emit_mem_addr() {
  emit(encode_R(0, T0, T0, 0, T0, 0x33)); // t0 += t0   (*2 for bytes)
  emit(encode_R(0, T0, A1, 0, T0, 0x33)); // t0 += Mem
}
void emit_load(int d) { // Regs[d] = Mem[t0]
  emit_mem_addr();
  emit(encode_I(0, T0, 5, T1, 0x03)); // lhu t1,0(t0)
  if (d != 0) emit(encode_S(2*d, T1, A2, 1, 0x23));
}
void emit_store(int d) {  // Mem[t0] = Regs[d]
  emit_mem_addr();
  emit(encode_I(2*d, A2, 5, T1, 0x03)); // lhu t1,2d(a2)
  emit(encode_S(0, T1, T0, 1, 0x23)); // sh t1,0(t0)
}

//Jit compile function
uint16_t jit_compile(uint16_t PC, uint16_t* Mem, uint16_t* Regs) {

  uint16_t IR = Mem[PC];  // IR stands for instruction register. its the instruction were about to run
  uint16_t d = 0xF & (IR >> 8); //vi shifter 8 bit til højre, compare 0xF med upcoden og dermed får vi hvad D er
  uint16_t a = 0xF & (IR >> 4);//vi shifter 4 bit til højre, compare 0xF med upcoden og dermed får vi hvad A er 
  uint16_t b = 0xF & IR; //vi sammenligner 0xF med IR og dermed får vi hvad B er
  uint16_t c = d; // not sure if we need this

  uint32_t* start = &code_buffer[code_buffer_index];


  switch (IR >> 12) {

    default:  // not translated: the interpreter takes this address from now on
      simulators[PC] = &simulate_insn;
      return simulate_insn(PC, Mem, Regs);

    case 0:   // add d,a,b
      emit(encode_I(2*b, A2, 5, T1, 0x03)); // lhu t1, 2b(a2)
      emit_alu(IR >> 12, d, a);
      emit_ret_next(1);
      break;
    case 1: // sub  d,a,b 
      emit(encode_I(2*b, A2, 5, T1, 0x03)); // lhu t1, 2b(a2)
      emit_alu(IR >> 12, d, a);
      emit_ret_next(1);
      break;
    case 2: // and D a b
      emit(encode_I(2*b, A2, 5, T1, 0x03)); // lhu t1, 2b(a2)
      emit_alu(IR >> 12, d, a);
      emit_ret_next(1);
      break;
    case 3: // or
      emit(encode_I(2*b, A2, 5, T1, 0x03));
      emit_alu(IR >> 12, d, a);
      emit_ret_next(1);
      break;
    case 4: // xor
      emit(encode_I(2*b, A2, 5, T1, 0x03));
      emit_alu(IR >> 12, d, a);
      emit_ret_next(1);
      break;
    case 5: // sl
      emit(encode_I(2*b, A2, 5, T1, 0x03));
      emit_alu(IR >> 12, d, a);
      emit_ret_next(1);
      break;
    case 6: // asr
      emit(encode_I(2*b, A2, 5, T1, 0x03));
      emit_alu(IR >> 12, d, a);
      emit_ret_next(1);
      break;
    case 7: // lsr
      emit(encode_I(2*b, A2, 5, T1, 0x03));
      emit_alu(IR >> 12, d, a);
      emit_ret_next(1);
      break;
    case 8: // ld
      emit(encode_I(2*b, A2, 5, T1, 0x03));
      emit(encode_I(2*b, A2, 5, T1, 0x03));
      emit(encode_R(0, T1, T0, 0, T0, 0x33));
      emit_load(d);
      emit_ret_next(1);
      break;
    case 9: // st
      emit(encode_I(2*a, A2, 5, T0, 0x03));
      emit(encode_I(2*b, A2, 5, T1, 0x03));
      emit(encode_R(0, T1, T0, 0, T0, 0x33));
      emit_store(d);
      emit_ret_next(1);
      break;
    case 0xA: // sys
      simulators[PC] = &simulate_insn;
      return simulate_insn(PC, Mem, Regs);
    case 0xB: case 0xC: case 0xD: emit_ret_next(1); break; // nop
    case 0xE: { // jcc
      uint16_t target = Mem[PC+1];
      static const int bf3[6] = {0, 1, 4, 5, 6, 7}; // hhv. beq bne blt bge bltu bgeu
      if (c > 5) { emit_ret_next(2); break; }
      int ldf3 = (c == 2 || c == 3) ? 1 : 5;
      emit(encode_I(2*a, A2, ldf3, T0, 0x03));
      emit(encode_I(2*b, A2, ldf3, T1, 0x03));
      emit(encode_B(12, T1, T0, bf3[c], 0x63));
      emit_ret_next(2); // since NextPC = PC+2
      emit_li(A0, target);
      emit_ret();
      break;
    }
    case 0xF: {
        uint16_t imm = Mem[PC+1];
        switch (b) {
          case 0: // add
            emit_li(T1, imm);
            emit_alu(b, d, a);
            break;
          case 1: // sub
            emit_li(T1, imm);
            emit_alu(b, d, a);
            break;
          case 2: // and
            emit_li(T1, imm);
            emit_alu(b, d, a);
            break;
          case 3: // or
            emit_li(T1, imm);
            emit_alu(b, d, a);
            break;
          case 4: // xor
            emit_li(T1, imm);
            emit_alu(b, d, a);
            break;
          case 5: // sl
            emit_li(T1, imm);
            emit_alu(b, d, a);
            break;
          case 6: // asr
            emit_li(T1, imm);
            emit_alu(b, d, a);
            break;
          case 7: // lsr
            emit_li(T1, imm);
            emit_alu(b, d, a);
            break;
          case 8: // ld
            emit_li(T1, imm);
            emit(encode_I(2*a, A2, 5, T0, 0x03));
            emit(encode_R(0, T1, T0, 0, T0, 0x33));
            emit_load(d);
            break;
          case 9: // st
            emit_li(T1, imm);
            emit(encode_I(2*a, A2, 5, T0, 0x03));
            emit(encode_R(0, T1, T0, 0, T0, 0x33));
            emit_store(d);
          break; 
          case 0xA: // jmp, d = nextPC; PC = a+i
            if (d != 0) {
            emit(encode_I(2, A0, 0, T0, 0x13));
            emit(encode_S(2*d, T0, A2, 1, 0x23));
          }
          emit(encode_I(2*a, A2, 5, T0, 0x03));
          emit_li(T1, imm);
          emit(encode_R(0, T1, T0, 0, A0, 0x33));
          emit(encode_I(16, A0, 1, A0, 0x13));
          emit(encode_I(16, A0, 5, A0, 0x13));
          emit_ret();
          break;
        default: break;
      }
      if (b != 0xA) emit_ret_next(2);
      break;
    }
  }

  simulators[PC] = (sim_func)start;
  return simulators[PC](PC, Mem, Regs);

}


int initialization_limit = 0;
void simulate(uint16_t* Mem, uint16_t* Regs) {
  uint16_t PC = 0;
  do {
    // initialize any needed part of the 'simulators' table
    while (initialization_limit <= PC) {
      simulators[initialization_limit++] = &jit_compile;
    }
    PC = (*simulators[PC])(PC, Mem, Regs);
  } while (PC); // jumping to 0 terminates...
}


//-------- Syscalls ------------

#ifdef RISCV
// variant for CompSys simulator compiled with CompSys cross-compiler

#include "lib.h"
void PrintString(const char* str) { print_string(str);  }
void PrintNL() { PrintString("\n"); }
void PrintInt(int n) {
    char buffer[20]; // more than plenty
    uns_to_str(buffer, n);
    print_string(buffer);
}
void Exit() { terminate(-1); }

#else

// variant for running without simulation
#include <stdlib.h>
#include <stdio.h>
void PrintNL() { printf("\n"); }
void PrintInt(int num) { printf("%d", num); }
void PrintString(const char* str) { printf("%s", str); }
void Exit() { exit(-1); }
#endif


void syscall() {
  switch (Regs[7]) {
    case 12: PrintNL(); break;
    case 11: PrintInt(Regs[2]); break;
    case 10: PrintString("Exit called\n"); Exit(); break;
    default: PrintString("Unknown syscall\n"); Exit(); break;
  }
}

