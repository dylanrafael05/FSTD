#include <memory.h>
#include <stdatomic.h>
#include <string.h>
#include "flic/allocator.h"

function void *Allocator_alloc(Allocator *self, usize size)
{
    return self->alloc(
        self->userdata, size);
}

function void Allocator_free(Allocator *self)
{
    self->free(
        self->userdata);
}

function void Allocator_dealloc(Allocator *self, void *ptr)
{
    if(self->dealloc)
        self->dealloc(
            self->userdata, ptr);
}

function usize Allocator_get_size(Allocator *self, void *ptr)
{
    return self->size(self->userdata, ptr);
}

function void *Allocator_realloc(Allocator *self, void *ptr, usize size)
{
    if(self->realloc)
        return self->realloc(
            self->userdata, ptr, size);

    let alloc = Allocator_alloc(self, size);
    
    memcpy(alloc, ptr, Allocator_get_size(self, ptr));
    Allocator_dealloc(self, ptr);

    return alloc;
}

// Heap allocator //
typedef struct HeapAllocationHeader
{
    usize size;
    struct HeapAllocationHeader *previous;
    struct HeapAllocationHeader *nullable next;
}
HeapAllocationHeader;

typedef struct HeapAllocator
{
    HeapAllocationHeader *first;
}
HeapAllocator;

function void *heap_allocator_allocate(void *userdata, usize size)
{
    let allocator = (HeapAllocator *) userdata;

    let rawPtr = malloc(size + sizeof(HeapAllocationHeader));
    let header = (HeapAllocationHeader *) rawPtr;

    header->size = size;
    header->previous = allocator->first;
    header->next = nullptr;

    // Set up the allocator linked list //
    if(allocator->first == nullptr)
    {
        allocator->first = header;
    }
    else 
    {
        allocator->first->next = header;
    }

    // Return a pointer into the heap allocation past the header //
    return header + 1;
}

function usize heap_allocator_get_size(void *, void *ptr)
{
    let header = cast(HeapAllocationHeader *) ptr - 1;
    return header->size;
}

function void heap_allocator_deallocate(void *userdata, void *ptr)
{
    let allocator = cast(HeapAllocator *) userdata;

    let header = cast(HeapAllocationHeader *) ptr - 1;

    if(header->previous)
    {
        header->previous = header->next;
    }

    free(header);
}

function void *heap_allocator_reallocate(void *userdata, void *ptr, usize size)
{
    let allocator = cast(HeapAllocator *) userdata;
    var header = cast(HeapAllocationHeader *) ptr - 1;

    header = realloc(header, sizeof(HeapAllocationHeader) + size);

    if(header->previous)
    {
        header->previous->next = header;
    }
    else 
    {
        allocator->first = header;
    }

    if(header->next)
    {
        header->next->previous = header;
    }

    return header + 1;
}

function void heap_allocator_free(void *userdata)
{
    let allocator = cast(HeapAllocator *) userdata;
    var block = allocator->first;

    while(block)
    {
        let next = block->next;
        free(block);

        block = next;
    }

    free(allocator);
}

function Allocator heap_allocator()
{
    let heap = (HeapAllocator *) malloc(sizeof(HeapAllocator));
    heap->first = nullptr;

    return (Allocator)
    {
        .alloc = &heap_allocator_allocate,
        .dealloc = &heap_allocator_deallocate,
        .realloc = &heap_allocator_reallocate,
        .free = &heap_allocator_free,
        .size = &heap_allocator_get_size,
        .userdata = heap
    };
}

// Temp (linear) allocator //
typedef struct TempAllocationHeader
{
    usize size;
}
TempAllocationHeader;

typedef struct TempAllocator
{
    void *buffer_ptr;
    void *cur_ptr;
    usize block_size;
}
TempAllocator;

function void *temp_allocator_allocate(void *userdata, usize size)
{
    size += sizeof(TempAllocationHeader);
    let allocator = cast(TempAllocator *)userdata;

    if(allocator->cur_ptr + size >= allocator->buffer_ptr + allocator->block_size)
    {
        panic("attempt to allocate beyond the range of a temporary allocator of size %zu!", allocator->block_size);
    }

    (pun_cast(TempAllocationHeader) allocator->cur_ptr)->size = size;

    let result = allocator->cur_ptr + sizeof(TempAllocationHeader);
    *pun_cast(char *) allocator->cur_ptr += size;

    return result;
}

function usize temp_allocator_get_size(void *, void *ptr)
{
    let header = cast(TempAllocationHeader *) ptr - 1;
    return header->size;
}

function void temp_allocator_free(void *userdata)
{
    let allocator = cast(TempAllocator *) userdata;
    
    free(allocator->buffer_ptr);
    free(allocator);
}

constexpr usize MinArenaSize = 256;

function Allocator temp_allocator(usize arena_size)
{
    let allocator = cast(TempAllocator *) malloc(get_max(MinArenaSize, arena_size + sizeof(TempAllocationHeader)));

    return (Allocator)
    {
        .alloc = &temp_allocator_allocate,
        .dealloc = nullptr,
        .realloc = nullptr,
        .free = &temp_allocator_free,
        .size = &temp_allocator_get_size,
        .userdata = allocator
    };
}

// Global allocator //
function Allocator *global_heap_allocator()
{
    static thread_local Allocator alloc;
    static thread_local var allocCreated = false;
    
    if(!allocCreated)
    {
        allocCreated = true;
        alloc = heap_allocator();
    }

    return &alloc;
}