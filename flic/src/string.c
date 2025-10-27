#include "flic/string.h"
#include "flic/allocator.h"
#include "flic/core.h"
#include <ctype.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <inttypes.h>

function String String_repeat(Allocator *alloc, String str, u32 count)
{
    if(count == 0)
        return String_empty();

    let reslen = str.len * count;
    let res = cast(char *) Allocator_alloc(alloc, reslen + 1);

    for(usize i = 0; i < count; i++)
        memcpy(res + str.len * i, str.ptr, str.len);
    
    res[reslen] = '\0';

    return String_new(res, reslen);
}

function String String_copy(Allocator *alloc, String ptr)
{
    let res = cast(char *) Allocator_alloc(alloc, ptr.len + 1);
    
    memcpy(res, ptr.ptr, ptr.len);
    res[ptr.len] = '\0';

    return String_new(res, ptr.len);
}

function String String_concat(Allocator *alloc, String lhs, String rhs)
{
    let reslen = lhs.len + rhs.len + 1;
    let res = cast(char *) Allocator_alloc(alloc, reslen);

    memcpy(res, lhs.ptr, lhs.len);
    memcpy(res + lhs.len, rhs.ptr, rhs.len);
    res[reslen - 1] = '\0';

    return String_new(res, reslen - 1);
}

function char String_get(String self, usize n)
{
    branch_unlikely if(n < 0 || n >= self.len)
        panic("Attempt to access outside the bounds of a string");

    return self.ptr[n];
}

function String String_substr(String self, usize start, usize len)
{
    if(start + len > self.len)
        panic("Attempt to take a substring whose maximum index is %zu from a string whose maximum index is %zu", 
            start + len, self.len);

    return String_new(self.ptr + start, len);
}

function i32 String_compare(const String *lhs, const String *rhs)
{
    return strncmp(lhs->ptr, rhs->ptr, get_min(lhs->len, rhs->len));
}

function bool String_eq(const String *lhs, const String *rhs)
{
    return String_compare(lhs, rhs) == 0;
}

constexpr var StringHashMediumPrime = cast(u64) 51;

function u64 String_hash(const String *self)
{
    var result = cast(u64) 0;
    var fact = cast(u64) 1;

    for(var i = cast(u64) 0; i < self->len; i++)
    {
        result += fact * self->ptr[i];
        fact *= StringHashMediumPrime;
    }

    return result;
}

function String String_printf(Allocator *alloc, const char *fmt, ...)
{
    va_list va;
    va_start(va);
    
    va_list va_cp;
    va_copy(va_cp, va);

    let reslen= vsnprintf(nullptr, 0, fmt, va);
    let res = cast(char *) Allocator_alloc(alloc, reslen + 1);

    vsnprintf(res, reslen + 1, fmt, va_cp);

    va_end(va);
    va_end(va_cp);

    return String_new(res, reslen);
}

function bool String_to_f64(String self, f64 *value)
{
    var sign = 1;
    var result = cast(f64) 0;
    var after_dot = false;
    var fac = cast(f64) 1;

    for(var i = cast(usize) 0; i < self.len; i++)
    {
        if(i == 0)
        {
            if(self.ptr[i] == '+')
            {
                continue;
            }
            else if(self.ptr[i] == '-')
            {
                sign = -1;
                continue;
            }
        }

        if(i != 0 && self.ptr[i] == '_')
            continue;

        if(self.ptr[i] == '.')
        {
            if (after_dot)
                return false;

            after_dot = true;
            continue;
        }

        if(!isdigit(self.ptr[i]))
            return false;

        if(!after_dot) result *= 10;
        else fac *= .1;

        result += (self.ptr[i] - '0') * fac;
    }

    if(value)
        *value = result * sign;

    return true;
}

function bool String_to_f32(String self, f32 *value)
{
    f64 result;
    if(!String_to_f64(self, &result))
        return false;

    *value = cast(f32) result;
    return true;
}

function bool String_to_u64(String self, u64 *value)
{
    var result = cast(u64) 0;

    for(var i = cast(usize) 0; i < self.len; i++)
    {
        if(i != 0 && self.ptr[i] == '_')
            continue;

        if(!isdigit(self.ptr[i]))
            return false;

        result *= 10;
        result += self.ptr[i] - '0';
    }

    if(value)
        *value = result;

    return true;
}

#define ucast(BW) \
    function bool PP_Merge(String_to_u, BW)(String self, PP_Merge(u, BW) *value) \
    { \
        u64 result; \
        if(!String_to_u64(self, &result)) \
            return false; \
        \
        if(result > PP_Merge(UINT, BW, _MAX)) \
            return false; \
        \
        *value = result; \
        return true; \
    } \

ucast(32)
ucast(16)
ucast(8)

#undef ucast

function bool String_to_i64(String self, i64 *value)
{
    var neg = false;

    if(self.len > 0)
    {
        if(self.ptr[0] == '+')
        {
            self = String_substr(self, 1, self.len - 1);
        }
        else if(self.ptr[0] == '-')
        {
            self = String_substr(self, 1, self.len - 1);
            neg = true;
        }
    }

    u64 result;
    if(!String_to_u64(self, &result))
        return false;

    if(!neg && result > INT64_MAX)
        return false;

    if(neg && result > cast(u64) INT64_MIN)
        return false;

    *value = cast(i64) result;
    if(neg)
        *value = -*value;

    return true;
}

#define icast(BW) \
    function bool PP_Merge(String_to_i, BW)(String self, PP_Merge(i, BW) *value) \
    { \
        i64 result; \
        if(!String_to_i64(self, &result)) \
            return false; \
        \
        if(result > PP_Merge(INT, BW, _MAX)) \
            return false; \
        if(result < PP_Merge(INT, BW, _MIN)) \
            return false; \
        \
        *value = result; \
        return true; \
    } \

icast(32)
icast(16)
icast(8)

#undef icast