#ifndef DISASSEMBLER_H
#define DISASSEMBLER_H

#include <stdint.h>
#include <stdio.h>

void disassemble(FILE *out, uint32_t *source, size_t size);

#endif
