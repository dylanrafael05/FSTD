#include "flic/core.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

void panic_impl(const char *message, const char *filepath, u32 line, const char *func, ...)
{
    va_list va;
    va_start(va);

    fprintf(stderr, "panic: ");
    vfprintf(stderr, message, va);
    fprintf(stderr, "\npanic at %s, line %d, in function %s\n",
        filepath, line, func);

    va_end(va);
    abort();
}