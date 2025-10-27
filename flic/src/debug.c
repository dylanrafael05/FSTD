#include "flic/core.h"
#include <stdarg.h>
#include <stdio.h>

void debug_impl(const char *message, const char *filepath, u32 line, const char *func, ...)
{
    va_list va;
    va_start(va);

    fprintf(stderr, "[%s:%d, fn %s] :: ",
        filepath, line, func);
    vfprintf(stderr, message, va);

    va_end(va);
}