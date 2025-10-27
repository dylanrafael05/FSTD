#pragma once

#include "flic/core.h"
#include "flic/allocator.h"
#include "flic/adt.h"
#include "string.h"
#include <stdarg.h>
#include <stdio.h>
#include <inttypes.h>

struct StringBuilder;

typedef struct Formatter
{
    void *userdata;
    void (*free)(struct Formatter *);
    void (*write)(void*, const char *, va_list);
}
Formatter;

/// @brief Create a formatter which builds onto an existing in-memory string builder
function Formatter Formatter_str(struct StringBuilder *str);
/// @brief Create a formatter which writes to the provided file
function Formatter Formatter_file(FILE *file);
/// @brief Free the provided formatter
function void Formatter_free(Formatter *self);

/// @brief Append to the formatter using printf format rules
[[gnu::format(printf, 2, 3)]]
function void Formatter_printf(Formatter *self, const char *fmt, ...);

typedef void (*FormatFunction)(const void *, Formatter *);

/// @brief All the information needed for a single format argument
typedef struct FormatArg
{
    FormatFunction format_fn;
    const void *format_val;
    // TODO: add custom format argument support here
}
FormatArg;

#define SliceT FormatArg
#define SliceAlias FormatArgs
#include "flic/slice.h"

#define define_fmtr(name, ty, spec, ...) \
    static inline void merge_idents(format_, name)(const ty *val, Formatter *fmtr)\
    {\
        Formatter_printf(fmtr, spec, PP_(__VA_OPT__(__VA_ARGS__ PP_l) *val __VA_OPT__(PP_r))); \
    }

#define _bool_str(x) (x) ? "true" : "false"

define_fmtr(cstr, char *, "%s");
define_fmtr(str, String, "%.*s", str_printf_fmt);
define_fmtr(i8, i8, "%" PRId8);
define_fmtr(i16, i16, "%" PRId16);
define_fmtr(i32, i32, "%" PRId32);
define_fmtr(i64, i64, "%" PRId64);
define_fmtr(u8, u8, "%" PRIu8);
define_fmtr(u16, u16, "%" PRIu16);
define_fmtr(u32, u32, "%" PRIu32);
define_fmtr(u64, u64, "%" PRIu64);
define_fmtr(f32, f32, "%f");
define_fmtr(f64, f64, "%lf");
define_fmtr(ptr, void *, "%p");
define_fmtr(char, char, "%c");
define_fmtr(bool, bool, "%s", _bool_str);

#undef _bool_str
#undef define_fmtr

#define fmt_arg(fn, val) \
    ((FormatArg) { \
        .format_fn = cast(FormatFunction) &fn, \
        .format_val = cast(typeof(((void)0, (val)))[]) {val}, \
    })

struct __Error___Format_Arg_Invalid_Type__ {};

#define mfmt_arg(val) ((FormatArg){ \
    .format_fn = _Generic((val), \
        void *     : cast(FormatFunction) &format_ptr, \
        char *     : cast(FormatFunction) &format_cstr, \
        String     : cast(FormatFunction) &format_str, \
        i8         : cast(FormatFunction) &format_i8, \
        i16        : cast(FormatFunction) &format_i16, \
        i32        : cast(FormatFunction) &format_i32, \
        i64        : cast(FormatFunction) &format_i64, \
        u8         : cast(FormatFunction) &format_u8, \
        u16        : cast(FormatFunction) &format_u16, \
        u32        : cast(FormatFunction) &format_u32, \
        u64        : cast(FormatFunction) &format_u64, \
        f32        : cast(FormatFunction) &format_f32, \
        f64        : cast(FormatFunction) &format_f64, \
        char       : cast(FormatFunction) &format_char, \
        bool       : cast(FormatFunction) &format_bool, \
        FormatArgs : cast(FormatFunction) &Formatter_write_args_ref, \
        FormatArg  : ((pun_cast(FormatArg) (typeof(val)[]) { val })->format_fn), \
        default    : (struct __Error___Format_Arg_Invalid_Type__){} \
    ), \
    .format_val = _Generic((val), \
        FormatArg : ((pun_cast(FormatArg) (typeof(val)[]) { val })->format_val), \
        default : (typeof(((void)0, (val)))[]) { val } \
    ) \
})

#define PP_FmtArgs(...) \
    ((FormatArgs){ \
        .ptr = (FormatArg[]) {\
            PP_ListForeach(mfmt_arg, __VA_ARGS__) \
        }, \
        .len = PP_ListLen(__VA_ARGS__) \
    })

#define fmt_args(...) PP_(PP_FmtArgs(__VA_ARGS__))

/// @brief Write all the provided arguments to the provided formatter
function void Formatter_write_args_ref(Formatter *fmtr, const FormatArgs *args);

/// @brief Write all the provided arguments to the provided formatter
function void Formatter_write_args(Formatter *fmtr, FormatArgs args);

#define Formatter_write(formatter, ...) \
    Formatter_write_args((formatter), fmt_args(__VA_ARGS__))

/// @brief Create a string from the provided arguments
function String String_fmt_args(Allocator *alloc, FormatArgs args);

#define String_fmt(alloc, ...) \
    String_fmt_args((alloc), fmt_args(__VA_ARGS__))

/// @brief Write the provided format arguments to the given file
function void fprint_fmt_args(FILE *file, FormatArgs args);

#define fprint_fmt(file, ...) \
    fprint_fmt_args((file), fmt_args(__VA_ARGS__))

/// @brief Print the provided format arguments to standard output
function void print_fmt_args(FormatArgs args);

#define print_fmt(...) \
    print_fmt_args(fmt_args(__VA_ARGS__))
