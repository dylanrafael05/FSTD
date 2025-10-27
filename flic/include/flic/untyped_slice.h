#pragma once

#include "core.h"

typedef struct UntypedSlice
{
    void *ptr;
    usize len;
    usize elem_size;
}
UntypedSlice;

#define untyped_slice(type, ...) \
    ((UntypedSlice){ \
        .ptr = (type []){ __VA_ARGS__ }, \
        .len = sizeof((type []){ __VA_ARGS__ }) / sizeof(type), \
        .elem_size = sizeof(type)\
    })

#define to_untyped_slice(slice) ({\
    let _slice = (slice); \
    (UntypedSlice){\
        .ptr = _slice.ptr,\
        .len = _slice.len,\
        .elem_size = sizeof(*_slice.ptr) \
    };\
})

#define to_typed_slice(type, slice) ({\
    let _slice = (slice);\
    panic_assert("Attempt to cast an untyped slice to a typed slice with a different element size",\
        _slice.elem_size == sizeof(type)); \
    (type){.ptr = _slice.ptr, .len = _slice.len };\
})

#define Slice_element_size(slice) (_Generic((slice), \
    UntypedSlice: (pun_cast(UntypedSlice) const_ref(slice))->elem_size, \
    default: sizeof *(slice).ptr \
))

#define Slice_ensure_in_bounds(slice, idx) ({ \
    var _slice_ = slice; \
    var _idx_ = idx; \
    \
    branch_unlikely if(_idx < 0 || _idx >= _slice_.len) \
        panic("Attempt to index out of range of a slice"); \
        \
    (void)0;\
})

#define Slice_get(slice, idx) ({ \
    var _slice = slice; \
    var _idx = idx;  \
    \
    Slice_ensure_in_bounds(_slice, _idx); \
    \
    (typeof(_slice.ptr))((char*)_slice.ptr + (Slice_element_size(_slice)) * _idx); \
})

#define Slice_subslice(slice, start, len) ({ \
    var _slice = slice; \
    var _start = start; \
    var _len = len; \
    \
    Slice_ensure_in_bounds(_slice, _start + _len); \
    \
    var _result = (typeof(_slice)) {Slice_get(_slice, _start), _len}; \
    _Generic(_result, \
        UntypedSlice: (pun_cast(UntypedSlice) &_result)->elem_size = Slice_element_size(_slice), \
        default: (void)0 \
    ); \
    _result; \
})