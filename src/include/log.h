#ifndef LOG_H
#define LOG_H

#include <stdarg.h>
#include <stdio.h>

static inline void error(const char *restrict format, ...) {
    va_list args;
    va_start(args, format);

    fprintf(stderr, "mipsasm: ");
    vfprintf(stderr, format, args);
    putc('\n', stderr);

    va_end(args);
}

#endif
