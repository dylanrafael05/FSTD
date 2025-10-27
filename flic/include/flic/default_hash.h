#pragma once
#include "core.h"

#ifndef DefaultHashFunction
    #define DefaultHashFunction static inline
#endif

#define _def_hash(ty) _def_hash_n(ty, ty)
#define _def_hash_n(ty, name) \
    DefaultHashFunction u64 name##_hash(const ty *self) \
    {\
        return cast(u64) *self;\
    }

_def_hash(i8);
_def_hash(i16);
_def_hash(i32);
_def_hash(i64);

_def_hash(u8);
_def_hash(u16);
_def_hash(u32);
_def_hash(u64);

_def_hash(char);
_def_hash(schar);
_def_hash(uchar);

_def_hash_n(void *, ptr);

#undef _def_hash
#undef _def_hash_n
#undef DefaultHashFunction