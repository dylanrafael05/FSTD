#include "pp.h"

// Throw an error for instantiations of this which omit SliceType
#ifndef SliceT
    #error Type/name parameter SliceT must be defined when including slice.h
    #define SliceT ptr, void *
#else

#define SliceTType gen_type(SliceT)
#define SliceTName gen_name(SliceT)

#ifndef SliceAlias
    #define Slice_ merge_idents(SliceTName, Slice)
#else
    #define Slice_ SliceAlias
#endif

#ifndef SliceFunction
    #define SliceFunction static inline
#endif

#define SliceM(x) gen_method(Slice_, x)

// Includes
#include "core.h"
#include "untyped_slice.h"

// Handle general includes that should only appear once
#ifndef _SliceGeneralIncludes
#define _SliceGeneralIncludes

    #define slice_type(slice) \
        typeof(*((typeof(slice) *)nullptr)->ptr)

    #define slice(type, ...) \
        (type) \
        { \
            (slice_type(type)[]) { __VA_ARGS__ }, \
            sizeof((slice_type(type)[]) { __VA_ARGS__ }) / sizeof(slice_type(type)) \
        }

    constexpr var SliceHashBigPrime = cast(u64) 87178291199;

    #define define_Slice_hash(type, name, hash_fn) \
        SliceFunction u64 name(const type *self)\
        {\
            var result = cast(u64) 0;\
            var fact = cast(u64) 1;\
            for(u64 i = 0; i < self->len; i++) \
            { \
                result += hash_fn(&self->ptr[i]) * fact; \
                fact *= SliceHashBigPrime; \
            } \
            return result; \
        }

    #define define_Slice_compare(type, name, compare_fn) \
        SliceFunction i32 name(\
            const type *lhs,\
            const type *rhs\
        )\
        {\
            let minlen = get_min(lhs->len, rhs->len);\
            for(u64 i = 0; i < minlen; i++)\
            {\
                let comp = compare_fn(Slice_get(*lhs, i), Slice_get(*rhs, i));\
                if(comp != 0) return comp;\
            }\
            \
            if(lhs->len > rhs->len) return 1;\
            else if(lhs->len < rhs->len) return -1;\
            else return 0;\
        }

    #define define_Slice_hash_compare(type, hash_name, compare_name, hash_fn, compare_fn) \
        define_Slice_hash(type, hash_name, hash_fn); \
        define_Slice_compare(type, compare_name, compare_fn);

#endif

// Forward declarations 
typedef struct Slice_ Slice_;

SliceFunction Slice_ SliceM(new)(SliceTType *ptr, usize len);
SliceFunction Slice_ SliceM(empty)();

#ifndef SliceDefnOnly
struct Slice_
{
    SliceTType *ptr;
    usize len;
};
#endif

// Definitions
#ifndef SliceDeclOnly

SliceFunction Slice_ SliceM(new)(SliceTType *ptr, usize len)
{
    return (Slice_){ .ptr = ptr, .len = len };
}

SliceFunction Slice_ SliceM(empty)()
{
    return (Slice_){ .ptr = nullptr, .len = 0 };
}
#endif

// Cleanup created macros
#undef SliceTName
#undef SliceTType
#undef Slice_
#undef SliceM

#endif
#undef SliceDefnOnly
#undef SliceDeclOnly
#undef SliceT
#undef SliceAlias