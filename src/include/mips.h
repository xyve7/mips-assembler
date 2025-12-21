#ifndef MIPS_H
#define MIPS_H

#include <stdint.h>

// Register values
#define zero 0b00000 // 0
#define at 0b00001   // 1
#define v0 0b00010   // 2
#define v1 0b00011   // 3
#define a0 0b00100   // 4
#define a1 0b00101   // 5
#define a2 0b00110   // 6
#define a3 0b00111   // 7
#define t0 0b01000   // 8
#define t1 0b01001   // 9
#define t2 0b01010   // 10
#define t3 0b01011   // 11
#define t4 0b01100   // 12
#define t5 0b01101   // 13
#define t6 0b01110   // 14
#define t7 0b01111   // 15
#define s0 0b10000   // 16
#define s1 0b10001   // 17
#define s2 0b10010   // 18
#define s3 0b10011   // 19
#define s4 0b10100   // 20
#define s5 0b10101   // 21
#define s6 0b10110   // 22
#define s7 0b10111   // 23
#define t8 0b11000   // 24
#define t9 0b11001   // 25
#define k0 0b11010   // 26
#define k1 0b11011   // 27
#define gp 0b11100   // 28
#define sp 0b11101   // 29
#define fp 0b11110   // 30
#define ra 0b11111   // 31

// Masks to extract stuff
#define OPCODE(INST) (((INST) >> 26) & 0x3F)
#define RS(INST) (((INST) >> 21) & 0x1F)
#define RT(INST) (((INST) >> 16) & 0x1F)
#define RD(INST) (((INST) >> 11) & 0x1F)
#define SHAMT(INST) (((INST) >> 6) & 0x1F)
#define FUNCT(INST) ((INST) & 0x3F)
#define IMM(INST) ((INST) & 0xFFFF)
#define ADDR(INST) ((INST) & 0x3FFFFF)

// These integers aren't exactly 26, 6, or 5 bits, so they are approximated
uint32_t r_type(uint8_t opcode, uint8_t rs, uint8_t rt, uint8_t rd, uint8_t shamt, uint8_t funct);
uint32_t i_type(uint8_t opcode, uint8_t rs, uint8_t rt, uint16_t immediate);
uint32_t j_type(uint8_t opcode, uint32_t address);

uint32_t add(uint8_t rs, uint8_t rt, uint8_t rd);
uint32_t addu(uint8_t rs, uint8_t rt, uint8_t rd);
uint32_t and(uint8_t rs, uint8_t rt, uint8_t rd);
uint32_t nor(uint8_t rs, uint8_t rt, uint8_t rd);
uint32_t or (uint8_t rs, uint8_t rt, uint8_t rd);
uint32_t slt(uint8_t rs, uint8_t rt, uint8_t rd);
uint32_t sltu(uint8_t rs, uint8_t rt, uint8_t rd);
uint32_t sub(uint8_t rs, uint8_t rt, uint8_t rd);
uint32_t subu(uint8_t rs, uint8_t rt, uint8_t rd);
uint32_t sll(uint8_t rt, uint8_t rd, uint8_t shamt);
uint32_t srl(uint8_t rt, uint8_t rd, uint8_t shamt);
uint32_t sb(uint8_t rs, uint8_t rt, uint16_t immediate);
uint32_t sc(uint8_t rs, uint8_t rt, uint16_t immediate);
uint32_t sh(uint8_t rs, uint8_t rt, uint16_t immediate);
uint32_t sw(uint8_t rs, uint8_t rt, uint16_t immediate);
uint32_t addi(uint8_t rs, uint8_t rt, uint16_t immediate);
uint32_t addiu(uint8_t rs, uint8_t rt, uint16_t immediate);
uint32_t andi(uint8_t rs, uint8_t rt, uint16_t immediate);
uint32_t beq(uint8_t rs, uint8_t rt, uint16_t immediate);
uint32_t bne(uint8_t rs, uint8_t rt, uint16_t immediate);
uint32_t lbu(uint8_t rs, uint8_t rt, uint16_t immediate);
uint32_t lhu(uint8_t rs, uint8_t rt, uint16_t immediate);
uint32_t ll(uint8_t rs, uint8_t rt, uint16_t immediate);
uint32_t lui(uint8_t rs, uint8_t rt, uint16_t immediate);
uint32_t lw(uint8_t rs, uint8_t rt, uint16_t immediate);
uint32_t ori(uint8_t rs, uint8_t rt, uint16_t immediate);
uint32_t slti(uint8_t rs, uint8_t rt, uint16_t immediate);
uint32_t sltiu(uint8_t rs, uint8_t rt, uint16_t immediate);
uint32_t j(uint32_t address);
uint32_t jal(uint32_t address);
uint32_t jr(uint8_t rs);

#endif
