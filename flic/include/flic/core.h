#pragma once

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>

/// Type Definitions ///

// 64-bit signed integer
typedef int64_t i64;
// 32-bit signed integer
typedef int32_t i32;
// 16-bit signed integer
typedef int16_t i16;
// 8-bit signed integer
typedef int8_t i8;
// Pointer sized signed integer
typedef ptrdiff_t isize;

// 64-bit unsigned integer
typedef uint64_t u64;
// 32-bit unsigned integer
typedef uint32_t u32;
// 16-bit unsigned integer
typedef uint16_t u16;
// 8-bit unsigned integer
typedef uint8_t u8;
// Pointer sized unsigned integer
typedef size_t usize;

// Signed character
typedef signed char schar;
// Unsigned character
typedef unsigned char uchar;

// 32-bit floating point number
typedef float f32;
// 64-bit floating point number
typedef double f64;

/// Macro definitions -- "fake" keywords //
#define var auto
#define let const auto
#define function
#define self self
#ifdef __CLANG__
    #define nullable _Nullable
    #define branch_likely [[clang::likely]]
    #define branch_unlikely [[clang::unlikely]]
#else
    #define nullable
    #define branch_likely
    #define branch_unlikely
#endif

/// Casting macros ///
#define cast(...) (__VA_ARGS__)
#define pun_cast(...) (__VA_ARGS__ *)

/// Helper functional macros ///
#define get_min(x, y)       \
    ({                      \
        var a = (x);        \
        var b = (y);        \
        a > b ? b : a;      \
    })
    
#define get_max(x, y)       \
    ({                      \
        var a = (x);        \
        var b = (y);        \
        a < b ? b : a;      \
    })

#define swap_ptrs(x, y)     \
    ({                      \
        var a = (x);        \
        var b = (y);        \
        var tmp = *a;       \
        *a = *b;            \
        *b = tmp;           \
    })

#define const_ref(x)\
    (const typeof(((void)0, x))*)(typeof(((void)0, x))[]){x}

/// Helper macros for generic and header-only programming ///
#define declval(type) (*((typeof(type)*)nullptr))

/// Panic functionality ///
[[noreturn, gnu::format(printf, 1, 5)]]
void panic_impl(const char *message, const char *filepath, u32 line, const char *func, ...);
[[gnu::format(printf, 1, 5)]]
void debug_impl(const char *message, const char *filepath, u32 line, const char *func, ...);

// TODO: format variants of these functions
#define panic(message, ...) panic_impl(message, ((void)0, __FILE__), ((void)0, __LINE__), ((void)0, __FUNCTION__) __VA_OPT__(, __VA_ARGS__))
#define panic_unreachable panic("unreachable code was executed")
#define panic_todo panic("not yet implemented")
#define panic_unimplemented panic("not implemented")
#define panic_assert(message, value) ({ if(!(value)) { panic(message " (%s was false)", #value); } })

#define debug_print(message, ...) debug_impl(message "\n", ((void)0, __FILE__), ((void)0, __LINE__), ((void)0, __FUNCTION__) __VA_OPT__(, __VA_ARGS__))

// Publicly include the post-processing utilities in pp.h //
#include "pp.h" // IWYU pragma: keep