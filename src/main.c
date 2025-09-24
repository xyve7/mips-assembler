#include <assembler.h>
#include <lexer.h>
#include <mips.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

void write_inst(FILE *out, uint32_t inst) {
    fwrite(&inst, sizeof(inst), 1, out);
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        perror("Insufficent number of arguments");
        return 1;
    }

    FILE *in = fopen(argv[1], "r");
    fseek(in, 0, SEEK_END);
    long size = ftell(in);
    fseek(in, 0, SEEK_SET);

    char *buffer = malloc(size + 1);
    fread(buffer, 1, size, in);
    buffer[size] = '\0';

    fclose(in);

    FILE *out = fopen(argv[2], "wb");
    assemble(out, buffer);
    fclose(out);
}
