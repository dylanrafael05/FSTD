#pragma once
#include "core.h"

#ifndef DefaultEqFunction
    #define DefaultEqFunction static inline
#endif

#define _def_eq(ty) _def_eq_n(ty, ty)
#define _def_eq_n(ty, name) \
    DefaultEqFunction bool name##_eq(const ty *lhs, const ty *rhs) \
    {\
        return (*lhs == *rhs);\
    }

_def_eq(i8);
_def_eq(i16);
_def_eq(i32);
_def_eq(i64);

_def_eq(u8);
_def_eq(u16);
_def_eq(u32);
_def_eq(u64);

_def_eq(char);
_def_eq(schar);
_def_eq(uchar);

_def_eq_n(void *, ptr);

#undef _def_eq
#undef _def_eq_n
#undef DefaultEqFunction