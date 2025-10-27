#include "flic/string_builder.h"
#include "flic/format.h"
#include <stdarg.h>
#include <stdio.h>

function void StringBuilder_push_printf_args(StringBuilder *self, const char *str, va_list va)
{
    va_list va_copy;
    va_copy(va_copy, va);

    let sz = vsnprintf(nullptr, 0, str, va);
    StringBuilder_reserve_for(self, sz + 1);
    
    vsnprintf(self->data + self->len, sz + 1, str, va_copy);
    self->len += sz;
}

function void StringBuilder_push_printf(StringBuilder *self, const char *fmt, ...)
{
    va_list va;
    va_start(va);

    StringBuilder_push_printf_args(self, fmt, va);

    va_end(va);
}

function void StringBuilder_push_fmt_args(StringBuilder *sb, FormatArgs args)
{
    var fmtr = Formatter_str(sb);
    Formatter_write_args(&fmtr, args);
    Formatter_free(&fmtr);
}