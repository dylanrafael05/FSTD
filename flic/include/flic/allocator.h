#pragma once
#include "core.h"
#include <memory.h>

typedef void *(*AllocatorFunction)(void *userdata, usize size);
typedef void (*DeallocatorFunction)(void *userdata, void *ptr);
typedef void *(*ReallocatorFunction)(void *userdata, void *ptr, usize size);
typedef void (*FreeFunction)(void *userdata);
typedef usize (*SizeFunction)(void *userdata, void *ptr);

typedef struct Allocator
{
    /// @brief An untyped pointer to the underlying 
    /// data held by this allocator. Managing this 
    /// pointer is expected to be performed by the 
    /// user.
    void *userdata;

    /// @brief A function pointer to the allocation
    /// function for this allocator instance.
    AllocatorFunction alloc;
    /// @brief A function pointer to the 
    /// deallocation function for this instance.
    /// @note This field may be set to null to indicate
    /// that there is no deallocator for this allocator.
    nullable DeallocatorFunction dealloc;
    /// @brief A function pointer to the 
    /// reallocation function for this instance.
    /// @note This field may be set to null to indicate
    /// that there is no reallocator for this allocator.
    nullable ReallocatorFunction realloc;
    /// @brief A function pointer to the allocation
    /// sizer function for this allocator
    SizeFunction size;
    /// @brief A function pointer to the free
    /// function for this allocator instance.
    FreeFunction free;
} 
Allocator;

/// @brief Allocate a pointer of the provided size from this allocator
/// @param size The size, in bytes, of the block to allocate
/// @return A pointer to this allocation block
function void *Allocator_alloc(Allocator *self, usize size);

#define Allocator_alloc_for(self, type) \
    (cast(type *) Allocator_alloc((self), sizeof(type)))
#define Allocator_copy(self, value) ({ \
    let _value = (value); \
    var _allocated = cast(typeof_unqual(_value) *) Allocator_alloc((self), sizeof _value); \
    memcpy(_allocated, &_value, sizeof _value); \
    _allocated; \
})

/// @brief Deallocate a pointer stored within this allocator
/// @param ptr The pointer to deallocate
/// @note This operation is not required to be implemented, and
/// may be a no-op in allocators which do not require it
function void Allocator_dealloc(Allocator *self, void *ptr);

/// @brief Reallocate a pointer stored within this allocator
/// @param ptr The pointer to reallocate
/// @param size The size to reallocate to
/// @return The reallocated pointer value
/// @note This operation is not required to be fully supported, and
/// may be implemented as an allocation then a deallocation
function void *Allocator_realloc(Allocator *self, void *ptr, usize size);

/// @brief Get the size of the provided allocation
function usize Allocator_get_size(Allocator *self, void *ptr);

/// @brief Free all memory associated with this allocator
function void Allocator_free(Allocator *self);

/// @brief Create a heap-based allocator which frees all allocated 
/// memory when freed itself.
/// @return The created allocator.
function Allocator heap_allocator();
/// @brief Create a temporary heap-based allocator which allocated
/// all of its memory at once.
/// @param arena_size The size of the arena to allocate. This is not
/// guaranteed to be the actual size.
/// @return The created allocator.
function Allocator temp_allocator(usize arena_size);

/// @brief Get a reference to the global heap allocator
function Allocator *global_heap_allocator();

/// @brief Helper constant to denote a desire for the default temporary
/// allocator size.
constexpr usize TempAllocatorDefaultSize = 0;