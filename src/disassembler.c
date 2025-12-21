#include <disassembler.h>
#include <mips.h>
#include <stdio.h>

const char *get_reg_name(int r) {
    switch (r) {
    case zero:
        return "$zero";
    case at:
        return "$at";
    case v0:
        return "$v0";
    case v1:
        return "$v1";
    case a0:
        return "$a0";
    case a1:
        return "$a1";
    case a2:
        return "$a2";
    case a3:
        return "$a3";
    case t0:
        return "$t0";
    case t1:
        return "$t1";
    case t2:
        return "$t2";
    case t3:
        return "$t3";
    case t4:
        return "$t4";
    case t5:
        return "$t5";
    case t6:
        return "$t6";
    case t7:
        return "$t7";
    case s0:
        return "$s0";
    case s1:
        return "$s1";
    case s2:
        return "$s2";
    case s3:
        return "$s3";
    case s4:
        return "$s4";
    case s5:
        return "$s5";
    case s6:
        return "$s6";
    case s7:
        return "$s7";
    case t8:
        return "$t8";
    case t9:
        return "$t9";
    case k0:
        return "$k0";
    case k1:
        return "$k1";
    case gp:
        return "$gp";
    case sp:
        return "$sp";
    case fp:
        return "$fp";
    case ra:
        return "$ra";
    default:
        return "unknown";
    }
}

void disasm_inst_i_type(FILE *out, uint32_t inst) {
    // Extract all of the instruction data
    uint8_t opcode = OPCODE(inst);
    uint16_t imm = IMM(inst);
    uint8_t rt = RT(inst);
    uint8_t rs = RS(inst);

    // Get the string representation of all the registers
    const char *rt_s = get_reg_name(rt);
    const char *rs_s = get_reg_name(rs);

    // Write to the file
    switch (opcode) {
    case 0x8:
        fprintf(out, "addi %s, %s, %hd\n", rt_s, rs_s, imm);
        break;
    case 0x9:
        fprintf(out, "addiu %s, %s, %hd\n", rt_s, rs_s, imm);
        break;
    case 0xC:
        fprintf(out, "andi %s, %s, %hu\n", rt_s, rs_s, imm);
        break;
    case 0x4:
        fprintf(out, "beq %s, %s, %hu\n", rt_s, rs_s, imm);
        break;
    case 0x5:
        fprintf(out, "bne %s, %s, %hu\n", rt_s, rs_s, imm);
        break;
    case 0x24:
        fprintf(out, "lbu %s, %hu(%s)\n", rt_s, imm, rs_s);
        break;
    case 0x25:
        fprintf(out, "lhu %s, %hu(%s)\n", rt_s, imm, rs_s);
        break;
    case 0x30:
        fprintf(out, "ll %s, %hu(%s)\n", rt_s, imm, rs_s);
        break;
    case 0xF:
        fprintf(out, "lui %s, %hu\n", rt_s, imm);
        break;
    case 0x23:
        fprintf(out, "lw %s, %hu(%s)\n", rt_s, imm, rs_s);
        break;
    case 0xA:
        fprintf(out, "slti %s, %s, %hd\n", rt_s, rs_s, imm);
        break;
    case 0xB:
        fprintf(out, "slti %s, %s, %hu\n", rt_s, rs_s, imm);
        break;
    case 0x28:
        fprintf(out, "sw %s, %hu(%s)\n", rt_s, imm, rs_s);
        break;
    case 0x38:
        fprintf(out, "sc %s, %hu(%s)\n", rt_s, imm, rs_s);
        break;
    case 0x29:
        fprintf(out, "sh %s, %hu(%s)\n", rt_s, imm, rs_s);
        break;
    case 0x2B:
        fprintf(out, "sw %s, %hu(%s)\n", rt_s, imm, rs_s);
        break;
    }
}
void disasm_inst_r_type(FILE *out, uint32_t inst) {
    // Extract all of the instruction data
    uint8_t funct = FUNCT(inst);
    uint8_t shamt = SHAMT(inst);
    uint8_t rd = RD(inst);
    uint8_t rt = RT(inst);
    uint8_t rs = RS(inst);

    // Get the string representation of all the registers
    const char *rd_s = get_reg_name(rd);
    const char *rt_s = get_reg_name(rt);
    const char *rs_s = get_reg_name(rs);

    // Write to the file
    switch (funct) {
    case 0x20:
        fprintf(out, "add %s, %s, %s\n", rd_s, rs_s, rt_s);
        break;
    case 0x21:
        fprintf(out, "addu %s, %s, %s\n", rd_s, rs_s, rt_s);
        break;
    case 0x24:
        fprintf(out, "and %s, %s, %s\n", rd_s, rs_s, rt_s);
        break;
    case 0x08:
        fprintf(out, "jr %s\n", rs_s);
        break;
    case 0x27:
        fprintf(out, "nor %s, %s, %s\n", rd_s, rs_s, rt_s);
        break;
    case 0x25:
        fprintf(out, "or %s, %s, %s\n", rd_s, rs_s, rt_s);
        break;
    case 0x2A:
        fprintf(out, "slt %s, %s, %s\n", rd_s, rs_s, rt_s);
        break;
    case 0x2B:
        fprintf(out, "sltu %s, %s, %s\n", rd_s, rs_s, rt_s);
        break;
    case 0x00:
        fprintf(out, "sll %s, %s, %d\n", rd_s, rt_s, shamt);
        break;
    case 0x02:
        fprintf(out, "srl %s, %s, %d\n", rd_s, rt_s, shamt);
        break;
    case 0x22:
        fprintf(out, "sub %s, %s, %s\n", rd_s, rs_s, rt_s);
        break;
    case 0x23:
        fprintf(out, "subu %s, %s, %s\n", rd_s, rs_s, rt_s);
        break;
    }
}
void disasm_inst_j_type(FILE *out, uint32_t inst) {
    // Extract all of the instruction data
    uint8_t opcode = OPCODE(inst);
    uint8_t addr = ADDR(inst);

    // Write to the file
    switch (opcode) {
    case 0x2:
        fprintf(out, "j %X\n", addr);
        break;
    case 0x3:
        fprintf(out, "jal %X\n", addr);
        break;
    }
}
void disasm_inst(FILE *out, uint32_t inst) {
    uint8_t opcode = OPCODE(inst);
    // All r type instructions have opcode 0
    if (opcode == 0) {
        disasm_inst_r_type(out, inst);
        return;
    }
    switch (opcode) {
    case 0x0:
        disasm_inst_r_type(out, inst);
        break;
    case 0x2:
    case 0x3:
        disasm_inst_j_type(out, inst);
        break;
    default:
        disasm_inst_i_type(out, inst);
        break;
    }
}
void disassemble(FILE *out, uint32_t *source, size_t size) {
    // We divide by 4
    size = size / 4;
    for (size_t i = 0; i < size; i++) {
        disasm_inst(out, source[i]);
    }
}
