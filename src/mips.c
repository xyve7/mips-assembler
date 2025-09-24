#include <mips.h>
#include <stdint.h>

// I know all opcode for rtype instructions are 0, however i kept it here just cuz
uint32_t r_type(uint8_t opcode, uint8_t rs, uint8_t rt, uint8_t rd, uint8_t shamt, uint8_t funct) {
    return (opcode << 26) | (rs << 21) | (rt << 16) | (rd << 11) | (shamt << 6) | (funct);
}
uint32_t i_type(uint8_t opcode, uint8_t rs, uint8_t rt, uint16_t immediate) {
    return (opcode << 26) | (rs << 21) | (rt << 16) | (immediate);
}
uint32_t j_type(uint8_t opcode, uint32_t address) {
    return (opcode << 26) | (address & 0x03FFFFFF);
}
uint32_t add(uint8_t rs, uint8_t rt, uint8_t rd) {
    return r_type(0, rs, rt, rd, 0, 0x20);
}
uint32_t addu(uint8_t rs, uint8_t rt, uint8_t rd) {
    return r_type(0, rs, rt, rd, 0, 0x21);
}

uint32_t addi(uint8_t rs, uint8_t rt, uint16_t immediate) {
    return i_type(0x8, rs, rt, immediate);
}
uint32_t addiu(uint8_t rs, uint8_t rt, uint16_t immediate) {
    return i_type(0x9, rs, rt, immediate);
}

uint32_t and (uint8_t rs, uint8_t rt, uint8_t rd) {
    return r_type(0, rs, rt, rd, 0, 0x24);
}
uint32_t andi(uint8_t rs, uint8_t rt, uint16_t immediate) {
    return i_type(0xc, rs, rt, immediate);
}

uint32_t beq(uint8_t rs, uint8_t rt, uint16_t immediate) {
    return i_type(0x4, rs, rt, immediate);
}
uint32_t bne(uint8_t rs, uint8_t rt, uint16_t immediate) {
    return i_type(0x5, rs, rt, immediate);
}

uint32_t j(uint32_t address) {
    return j_type(0x2, address);
}
uint32_t jal(uint32_t address) {
    return j_type(0x3, address);
}
uint32_t jr(uint8_t rs) {
    return r_type(0, rs, 0, 0, 0, 0x8);
}

uint32_t lbu(uint8_t rs, uint8_t rt, uint16_t immediate) {
    return i_type(0x24, rs, rt, immediate);
}
uint32_t lhu(uint8_t rs, uint8_t rt, uint16_t immediate) {
    return i_type(0x25, rs, rt, immediate);
}
uint32_t ll(uint8_t rs, uint8_t rt, uint16_t immediate) {
    return i_type(0x30, rs, rt, immediate);
}
uint32_t lui(uint8_t rs, uint8_t rt, uint16_t immediate) {
    return i_type(0xf, rs, rt, immediate);
}
uint32_t lw(uint8_t rs, uint8_t rt, uint16_t immediate) {
    return i_type(0x23, rs, rt, immediate);
}

uint32_t nor(uint8_t rs, uint8_t rt, uint8_t rd) {
    return r_type(0, rs, rt, rd, 0, 0x27);
}
uint32_t or (uint8_t rs, uint8_t rt, uint8_t rd) {
    return r_type(0, rs, rt, rd, 0, 0x25);
}

uint32_t ori(uint8_t rs, uint8_t rt, uint16_t immediate) {
    return i_type(0xd, rs, rt, immediate);
}

uint32_t slt(uint8_t rs, uint8_t rt, uint8_t rd) {
    return r_type(0, rs, rt, rd, 0, 0x2a);
}
uint32_t slti(uint8_t rs, uint8_t rt, uint16_t immediate) {
    return i_type(0xa, rs, rt, immediate);
}
uint32_t sltiu(uint8_t rs, uint8_t rt, uint16_t immediate) {
    return i_type(0xb, rs, rt, immediate);
}
uint32_t sltu(uint8_t rs, uint8_t rt, uint8_t rd) {
    return r_type(0, rs, rt, rd, 0, 0x2b);
}

uint32_t sll(uint8_t rt, uint8_t rd, uint8_t shamt) {
    return r_type(0, 0, rt, rd, shamt, 0);
}
uint32_t srl(uint8_t rt, uint8_t rd, uint8_t shamt) {
    return r_type(0, 0, rt, rd, shamt, 0x02);
}

uint32_t sb(uint8_t rs, uint8_t rt, uint16_t immediate) {
    return i_type(0x28, rs, rt, immediate);
}
uint32_t sc(uint8_t rs, uint8_t rt, uint16_t immediate) {
    return i_type(0x38, rs, rt, immediate);
}
uint32_t sh(uint8_t rs, uint8_t rt, uint16_t immediate) {
    return i_type(0x29, rs, rt, immediate);
}
uint32_t sw(uint8_t rs, uint8_t rt, uint16_t immediate) {
    return i_type(0x2b, rs, rt, immediate);
}

uint32_t sub(uint8_t rs, uint8_t rt, uint8_t rd) {
    return r_type(0, rs, rt, rd, 0, 0x22);
}
uint32_t subu(uint8_t rs, uint8_t rt, uint8_t rd) {
    return r_type(0, rs, rt, rd, 0, 0x23);
}
