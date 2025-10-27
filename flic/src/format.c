#include "flic/format.h"
#include "flic/allocator.h"
#include "flic/string_builder.h"
#include <stdarg.h>
#include <stdio.h>

function void Formatter_no_free(Formatter *fmtr) {}

function void StringFormatter_write(void *data, const char *fmt, va_list va)
{
    var sb = cast(StringBuilder *)data;
    StringBuilder_push_printf_args(sb, fmt, va);
}

function Formatter Formatter_str(StringBuilder *str)
{
    return (Formatter)
    {
        .userdata = str,
        .free = Formatter_no_free,
        .write = StringFormatter_write
    };
}

function void FileFormatter_write(void *data, const char *fmt, va_list va)
{
    var file = cast(FILE *) data;
    vfprintf(file, fmt, va);
}

function Formatter Formatter_file(FILE *file)
{
    return (Formatter)
    {
        .userdata = file,
        .free = Formatter_no_free,
        .write = FileFormatter_write
    };
}

function void Formatter_free(Formatter *self)
{
    self->free(self);
}

function void Formatter_printf(Formatter *fmtr, const char *fmt, ...)
{
    va_list va;
    va_start(va);

    fmtr->write(fmtr->userdata, fmt, va);

    va_end(va);
}

function void Formatter_write_args_ref(Formatter *fmtr, const FormatArgs *args)
{
    Formatter_write_args(fmtr, *args);
}

function void Formatter_write_args(Formatter *fmtr, FormatArgs args)
{
    for(usize i = 0; i < args.len; i++)
    {
        let arg = args.ptr[i];
        arg.format_fn(arg.format_val, fmtr);
    }
}

function String String_format_args(Allocator *alloc, FormatArgs args)
{
    var sb = StringBuilder_empty(alloc);
    var fmtr = Formatter_str(&sb);
    Formatter_write_args(&fmtr, args);
    Formatter_free(&fmtr);

    //? Should we somehow return an 'owned' string ?//
    return StringBuilder_slice(&sb);
}

function void fprint_format_args(FILE *file, FormatArgs args)
{
    var fmtr = Formatter_file(file);
    Formatter_write_args(&fmtr, args);
    Formatter_free(&fmtr);
}

function void print_format_args(FormatArgs args)
{
    fprint_format_args(stdout, args);
}