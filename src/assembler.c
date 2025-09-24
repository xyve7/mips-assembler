#include <assembler.h>
#include <lexer.h>
#include <mips.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define REG_COUNT 32

typedef struct {
    const char *name;
    uint8_t value;
} reg;

typedef enum {
    R_TYPE,
    S_TYPE,
    I_TYPE,
    J_TYPE,
    JR_TYPE,
} inst_kind;

typedef struct {
    const char *name;
    inst_kind kind;
    union {
        uint32_t (*rtype)(uint8_t rs, uint8_t rt, uint8_t rd);
        uint32_t (*stype)(uint8_t rt, uint8_t rd, uint8_t shamt);
        uint32_t (*itype)(uint8_t rs, uint8_t rt, uint16_t immediate);
        uint32_t (*jtype)(uint32_t address);
        uint32_t (*jrtype)(uint8_t rs);
    } call;
} instruction;

reg regs[REG_COUNT] = {
    {"$zero", zero},
    {"$at",   at  },
    {"$v0",   v0  },
    {"$v1",   v1  },
    {"$a0",   a0  },
    {"$a1",   a1  },
    {"$a2",   a2  },
    {"$a3",   a3  },
    {"$t0",   t0  },
    {"$t1",   t1  },
    {"$t2",   t2  },
    {"$t3",   t3  },
    {"$t4",   t4  },
    {"$t5",   t5  },
    {"$t6",   t6  },
    {"$t7",   t7  },
    {"$s0",   s0  },
    {"$s1",   s1  },
    {"$s2",   s2  },
    {"$s3",   s3  },
    {"$s4",   s4  },
    {"$s5",   s5  },
    {"$s6",   s6  },
    {"$s7",   s7  },
    {"$t8",   t8  },
    {"$t9",   t9  },
    {"$k0",   k0  },
    {"$k1",   k1  },
    {"$gp",   gp  },
    {"$sp",   sp  },
    {"$fp",   fp  },
    {"$ra",   ra  },
};

instruction instructions[] = {
    {"add",   R_TYPE,  .call.rtype = add  },
    {"addu",  R_TYPE,  .call.rtype = addu },
    {"and",   R_TYPE,  .call.rtype = and  },
    {"nor",   R_TYPE,  .call.rtype = nor  },
    {"or",    R_TYPE,  .call.rtype = or   },
    {"slt",   R_TYPE,  .call.rtype = slt  },
    {"sltu",  R_TYPE,  .call.rtype = sltu },
    {"sub",   R_TYPE,  .call.rtype = sub  },
    {"subu",  R_TYPE,  .call.rtype = subu },

    {"sll",   S_TYPE,  .call.rtype = sll  },
    {"srl",   S_TYPE,  .call.rtype = srl  },

    {"sb",    I_TYPE,  .call.itype = sb   },
    {"sc",    I_TYPE,  .call.itype = sc   },
    {"sh",    I_TYPE,  .call.itype = sh   },
    {"sw",    I_TYPE,  .call.itype = sw   },
    {"addi",  I_TYPE,  .call.itype = addi },
    {"addiu", I_TYPE,  .call.itype = addiu},
    {"andi",  I_TYPE,  .call.itype = andi },
    {"beq",   I_TYPE,  .call.itype = beq  },
    {"bne",   I_TYPE,  .call.itype = bne  },
    {"lbu",   I_TYPE,  .call.itype = lbu  },
    {"lhu",   I_TYPE,  .call.itype = lhu  },
    {"ll",    I_TYPE,  .call.itype = ll   },
    {"lui",   I_TYPE,  .call.itype = lui  },
    {"lw",    I_TYPE,  .call.itype = lw   },
    {"ori",   I_TYPE,  .call.itype = ori  },
    {"slti",  I_TYPE,  .call.itype = slti },

    {"j",     J_TYPE,  .call.jtype = j    },
    {"jal",   J_TYPE,  .call.jtype = jal  },

    {"jr",    JR_TYPE, .call.jrtype = jr  },
};

uint8_t reg_val(const char *s) {
    for (size_t i = 0; i < REG_COUNT; i++) {
        if (strcmp(s, regs[i].name) == 0) {
            return regs[i].value;
        }
    }
    printf("Unknown register: %s\n", s);
    exit(1);
}

uint32_t parse_r_type(lexer *self, size_t i) {
    char *rd = lexer_next(self);
    char *rs = lexer_next(self);
    char *rt = lexer_next(self);

    return instructions[i].call.rtype(reg_val(rs), reg_val(rt), reg_val(rd));
}
uint32_t parse_i_type(lexer *self, size_t i) {
    char *rt = lexer_next(self);
    char *rs = lexer_next(self);
    char *immediate = lexer_next(self);

    return instructions[i].call.itype(reg_val(rs), reg_val(rt), strtoul(immediate, NULL, 10));
}
uint32_t parse_s_type(lexer *self, size_t i) {
    char *rd = lexer_next(self);
    char *rt = lexer_next(self);
    char *shamt = lexer_next(self);

    return instructions[i].call.stype(reg_val(rt), reg_val(rd), strtoul(shamt, NULL, 10));
}
uint32_t parse_j_type(lexer *self, size_t i) {
    char *address = lexer_next(self);

    return instructions[i].call.jtype(strtoul(address, NULL, 10));
}
uint32_t parse_jr_type(lexer *self, size_t i) {
    char *rs = lexer_next(self);

    return instructions[i].call.jrtype(reg_val(rs));
}

void parse_inst(FILE *out, lexer *self, char *inst) {
    uint32_t encoded = 0;
    for (size_t i = 0; i < sizeof(instructions) / sizeof(instruction); i++) {
        if (strcmp(inst, instructions[i].name) == 0) {
            switch (instructions[i].kind) {
            case R_TYPE:
                encoded = parse_r_type(self, i);
                break;
            case I_TYPE:
                encoded = parse_i_type(self, i);
                break;
            case S_TYPE:
                encoded = parse_s_type(self, i);
                break;
            case J_TYPE:
                encoded = parse_j_type(self, i);
                break;
            case JR_TYPE:
                encoded = parse_jr_type(self, i);
                break;
            }
            break;
        }
    }
    fwrite(&encoded, sizeof(encoded), 1, out);
}

void assemble(FILE *out, char *source) {
    lexer lex = lexer_new(source);
    char *inst = lexer_next(&lex);
    while (inst != NULL) {
        parse_inst(out, &lex, inst);
        inst = lexer_next(&lex);
    }
}
