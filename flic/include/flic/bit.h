#pragma once

#include "core.h"

#define GENERIC_MAX(x) _Generic((x), \
    char:  CHAR_MAX, \
    schar: SCHAR_MAX, \
    uchar: UCHAR_MAX, \
    u8:    UINT8_MAX, \
    u16:   UINT16_MAX, \
    u32:   UINT32_MAX, \
    u64:   UINT64_MAX, \
    i8:    INT8_MAX, \
    i16:   INT16_MAX, \
    i32:   INT32_MAX, \
    i64:   INT64_MAX \
)

#define GENERIC_MIN(x) _Generic((x), \
    char:  CHAR_MIN, \
    schar: SCHAR_MIN, \
    uchar: cast(uchar) 0, \
    u8:    cast(u8) 0, \
    u16:   cast(u16) 0, \
    u32:   cast(u32) 0, \
    u64:   cast(u64) 0, \
    i8:    INT8_MIN, \
    i16:   INT16_MIN, \
    i32:   INT32_MIN, \
    i64:   INT64_MIN \
)

#define next_power_of_2(x) ({\
    var _x = (x) - 1;\
    _x |= _x >> 1;\
    _x |= _x >> 2;\
    _x |= _x >> 4;\
    _x |= cast(typeof(_x))(cast(u64) _x >> 8);\
    _x |= cast(typeof(_x))(cast(u64) _x >> 16);\
    _x |= cast(typeof(_x))(cast(u64) _x >> 32);\
    _x + 1; \
})
