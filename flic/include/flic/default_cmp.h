#pragma once
#include "core.h"

#ifndef DefaultCmpFunction
    #define DefaultCmpFunction static inline
#endif

#define _def_comp(ty) _def_comp_n(ty, ty)
#define _def_comp_n(ty, name) \
    DefaultCmpFunction i32 name##_compare(const ty *lhs, const ty *rhs) \
    {\
        return (*lhs > *rhs) ? 1 : (*lhs < *rhs) ? -1 : 0;\
    }

_def_comp(i8);
_def_comp(i16);
_def_comp(i32);
_def_comp(i64);

_def_comp(u8);
_def_comp(u16);
_def_comp(u32);
_def_comp(u64);

_def_comp(char);
_def_comp(schar);
_def_comp(uchar);

_def_comp_n(void *, ptr);

#undef _def_comp
#undef _def_comp_n
#undef DefaultCmpFunction