#pragma once

#include "core.h"
#include "untyped_slice.h"
#include "funcref.h"

#define FuncRefName Predicate
#define FuncRefType func_ref_ty(bool, func_ref_param(void *, value))
#include "funcref.h"

function static inline bool _Predicate_negate_eval(void *value, const Predicate *inner)
{
    return Predicate_call(*inner, value);
}

function static inline Predicate Predicate_negate(const Predicate *value)
{
    return func_ref_state(Predicate, _Predicate_negate_eval, value);
}

function static inline bool slice_any(UntypedSlice slice, Predicate pred)
{
    for(usize i = 0; i < slice.len; i++)
    {
        if(Predicate_call(pred, Slice_get(slice, i)))
        {
            return true;
        }
    }

    return false;
}

function static inline bool slice_all(UntypedSlice slice, Predicate pred)
{
    for(usize i = 0; i < slice.len; i++)
    {
        if(!Predicate_call(pred, Slice_get(slice, i)))
        {
            return false;
        }
    }

    return true;
}

constexpr var Algo_NotFound = cast(usize)(~0);

function static inline usize slice_find(UntypedSlice slice, Predicate pred)
{
    for(usize i = 0; i < slice.len; i++)
    {
        if(Predicate_call(pred, Slice_get(slice, i)))
        {
            return i;
        }
    }

    return Algo_NotFound;
}