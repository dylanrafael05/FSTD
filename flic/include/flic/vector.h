#include "pp.h"

// Throw an error if the user attempts to use this 
// file without providing the vector type
#ifndef VectorT
    #error VectorType must be defined when including vector.h
#else

#ifndef VectorFunction
    #define VectorFunction static inline
#endif

#define VectorTType gen_type(VectorT)
#define VectorTName gen_name(VectorT)

// Includes
#include <memory.h>
#include <string.h>
#include <inttypes.h>
#include "allocator.h"
#include "core.h"
#include "bit.h"

// Import associated slice implementation
#ifdef VectorDeclOnly
    #define SliceDeclOnly
#endif

#ifdef VectorDefnOnly
    #define SliceDefnOnly
#endif

#ifndef VectorSlice
    #define SliceT VectorT
    #include "slice.h"

    #define Slice_ merge_idents(VectorTName, Slice)
#else 
    #define Slice_ VectorSlice
#endif

#ifndef VectorAlias
    #define Vector_ merge_idents(VectorTName, Vector)
#else 
    #define Vector_ VectorAlias
#endif

#define VectorM(x) gen_method(Vector_, x)

// Define generic macros and globals that apply to all vectors
#ifndef _VectorGeneralIncludes
#define _VectorGeneralIncludes

    #define Vector_ensure_in_bounds(vector, i) ({               \
        var _vec_ = vector;                                     \
        var _idx_ = i;                                          \
                                                                \
        branch_unlikely if(_idx_ < 0 || _idx_ >= _vec_.len)     \
            panic("Attempt to index a vector out-of-bounds");   \
                                                                \
        (void)0;                                                \
    })

    #define Vector_get(vector, i) ({                            \
        var _vec = vector;                                      \
        var _idx = i;                                           \
                                                                \
        Vector_ensure_in_bounds(_vec, _idx);                    \
                                                                \
        &_vec.data[_idx];                                       \
    })

    #define vector(type, __alloc, ...) ({                       \
        type result;                                            \
        typeof(*result.data) initializer[] = { __VA_ARGS__ };   \
        result.alloc = __alloc;                                 \
        result.len = sizeof(initializer) /                      \
                     sizeof(initializer[0]);                    \
        result.cap = result.len;                                \
        result.data = Allocator_alloc(                          \
            result.alloc, sizeof(initializer));                 \
        for(u64 idx = 0; idx < result.len; idx++)               \
            result.data[idx] = initializer[idx];                \
        result;                                                 \
    })
    
    constexpr usize VectorMinSize = 4;

#endif

// Declare the generic data structure
typedef struct Vector_ Vector_;

VectorFunction Vector_ VectorM(empty)(Allocator *alloc);
VectorFunction void VectorM(reserve_for)(Vector_ *self, usize extra_elements);
VectorFunction void VectorM(reserve_one)(Vector_ *self);
VectorFunction void VectorM(push)(Vector_ *self, VectorTType value);
VectorFunction VectorTType VectorM(remove)(Vector_ *self, usize index);
VectorFunction void VectorM(insert)(Vector_ *self, VectorTType value, usize index);
VectorFunction Slice_ VectorM(slice)(Vector_ *self);
VectorFunction Vector_ VectorM(from_slice)(Allocator *alloc, Slice_ slice);
VectorFunction Vector_ VectorM(clone)(Vector_ *self);
VectorFunction void VectorM(free)(Vector_ *self);

#ifndef VectorDefnOnly
struct Vector_
{
    VectorTType *data;
    usize len;
    usize cap;
    Allocator *alloc;
};
#endif

// Define the generic data structure
#ifndef VectorDeclOnly

/// @brief Create an empty vector which will inhabit the provided allocator's memory
VectorFunction Vector_ VectorM(empty)(Allocator *alloc)
{
    return (Vector_) 
    { 
        .data = nullptr, 
        .len = 0, 
        .cap = 0, 
        .alloc = alloc 
    };
}

/// @brief Reserve enough room for at least some number of extra elements
VectorFunction void VectorM(reserve_for)(Vector_ *self, usize extra_elements)
{
    let needed = self->len + extra_elements;

    if(self->cap >= needed)
        return;

    let new_cap = get_max(next_power_of_2(needed), VectorMinSize);
    
    if(self->cap == 0)
    {
        self->data = Allocator_alloc(self->alloc, sizeof(VectorTType) * new_cap);
    }
    else
    {
        self->data = Allocator_realloc(self->alloc, self->data, sizeof(VectorTType) * new_cap);
    }
    
    self->cap = new_cap;
}

/// @brief Ensure that the vector is able to accomodate one more element
VectorFunction void VectorM(reserve_one)(Vector_ *self)
{
    VectorM(reserve_for)(self, 1);
}

/// @brief Add the provided value to the end of this
VectorFunction void VectorM(push)(Vector_ *self, VectorTType value)
{
    VectorM(reserve_one)(self);
    self->len++;

    self->data[self->len - 1] = value;
}

VectorFunction void VectorM(push_many)(Vector_ *self, Slice_ values)
{
    VectorM(reserve_for)(self, values.len);

    memcpy(self->data + self->len, values.ptr, values.len);
    self->len += values.len;
}

/// @brief Remove the value at the provided index from this
VectorFunction VectorTType VectorM(remove)(Vector_ *self, usize index)
{
    let value = *Vector_get(*self, index);
    memmove(self->data + index, self->data + index + 1, self->len - index - 1);
    self->len--;

    return value;
}

/// @brief Insert a value at the provided index from this
VectorFunction void VectorM(insert)(Vector_ *self, VectorTType value, usize index)
{
    VectorM(reserve_one)(self);
    self->len++;

    Vector_ensure_in_bounds(*self, index);

    memmove(self->data + index + 1, self->data + index, self->len - index);
    self->data[index] = value;
}

/// @brief Get a slice representing this vector
VectorFunction Slice_ VectorM(slice)(Vector_ *self)
{
    return PP_Merge(Slice_, _new)(self->data, self->len);
}

/// @brief Create a vector wrapping the provided slice
VectorFunction Vector_ VectorM(from_slice)(Allocator *alloc, Slice_ slice)
{
    if(slice.len == 0)
        return VectorM(empty)(alloc);

    var data = Allocator_alloc(alloc, slice.len);
    memcpy(data, slice.ptr, slice.len);

    return (Vector_)
    {
        .alloc = alloc,
        .data = data,
        .cap = slice.len,
        .len = slice.len
    };
}

/// @brief Clone the provided vector
VectorFunction Vector_ VectorM(clone)(Vector_ *self)
{
    if(self->len == 0)
        return VectorM(empty)(self->alloc);

    var data = Allocator_alloc(self->alloc, self->len);
    memcpy(data, self->data, self->len);

    return (Vector_)
    {
        .alloc = self->alloc,
        .data = data,
        .cap = self->len,
        .len = self->len
    };
}

/// @brief Attempt to free this vector, if the provided allocator supports
/// freeing particular memory
VectorFunction void VectorM(free)(Vector_ *self)
{
    if(self->data)
        Allocator_dealloc(self->alloc, self->data);
}

#endif

// Undefine all macros used above
#undef Vector_
#undef Slice_
#undef VectorM
#undef VectorTName
#undef VectorTType

#endif
#undef VectorDefnOnly
#undef VectorDeclOnly
#undef VectorSlice
#undef VectorT
#undef VectorAlias