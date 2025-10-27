#pragma once

#include "flic/string.h" // IWYU pragma: keep
#include "flic/format.h"
#include "core.h"
#include <stdarg.h>

#define VectorT Char, char
#define VectorAlias StringBuilder
#define VectorSlice String
#include "flic/vector.h"

function void StringBuilder_push_printf_args(StringBuilder *sb, const char *fmt, va_list va);

[[gnu::format(printf, 2, 3)]]
function void StringBuilder_push_printf(StringBuilder *sb, const char *fmt, ...);

function void StringBuilder_push_fmt_args(StringBuilder *sb, FormatArgs args);

#define StringBuilder_push_fmt(sb, ...) \
    StringBuilder_push_fmt_args((sb), fmt_args(__VA_ARGS__))
