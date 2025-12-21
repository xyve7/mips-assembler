#include "disassembler.h"
#include <assembler.h>
#include <bits/getopt_core.h>
#include <lexer.h>
#include <log.h>
#include <mips.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void write_inst(FILE *out, uint32_t inst) {
    fwrite(&inst, sizeof(inst), 1, out);
}

void disassembler(const char *input, const char *output) {
    FILE *in = fopen(input, "r");
    if (in == NULL) {
        error("Unable to open source file");
        exit(EXIT_FAILURE);
    }

    fseek(in, 0, SEEK_END);
    long size = ftell(in);
    fseek(in, 0, SEEK_SET);

    // We make a bit of an assumption, which is that the data is only instructions
    // This will change later
    uint32_t *buffer = malloc(size);
    if (fread(buffer, 1, size, in) < (size_t)size) {
        error("Error reading file");
        exit(EXIT_FAILURE);
    }
    fclose(in);

    // Send it over to be disassembled
    FILE *out = fopen(output, "wb");
    disassemble(out, buffer, size);

    fclose(out);
}
void assembler(const char *input, const char *output) {
    FILE *in = fopen(input, "r");
    fseek(in, 0, SEEK_END);
    long size = ftell(in);
    fseek(in, 0, SEEK_SET);

    char *buffer = malloc(size + 1);
    fread(buffer, 1, size, in);
    buffer[size] = '\0';

    fclose(in);

    FILE *out = fopen(output, "wb");
    assemble(out, buffer);
    fclose(out);
}

int main(int argc, char *argv[]) {

    // Handle the command line arguments
    int opt;
    int mode = -1;
    char *output = NULL;
    char *input = NULL;
    while ((opt = getopt(argc, argv, "adi:o:")) != -1) {
        switch (opt) {
        case 'a':
            mode = 0;
            break;
        case 'd':
            mode = 1;
            break;
        case 'o':
            output = optarg;
            break;
        case 'i':
            input = optarg;
            break;
        case '?':
        default:
            return EXIT_FAILURE;
        }
    }

    // Catch some errors
    if (mode == -1) {
        error("No mode given");
        return EXIT_FAILURE;
    }
    if (input == NULL) {
        error("No input given");
        return EXIT_FAILURE;
    }

    // Which mode (disassemble or assemble)
    switch (mode) {
    case 0:
        assembler(input, output);
        break;
    case 1:
        disassembler(input, output);
        break;
    default:
        error("Unknown mode: %d", mode);
        return EXIT_FAILURE;
    }
}
