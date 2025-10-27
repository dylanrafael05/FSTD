#include "pp.h"

#if !defined(HashMapK) || !defined(HashMapV)
    #error HashMapKey and HashMapValue must be defined when including hash_map.h
#else

#define HashMapK_Type gen_type(HashMapK)
#define HashMapK_Name gen_name(HashMapK)

#define HashMapV_Type gen_type(HashMapV)
#define HashMapV_Name gen_name(HashMapV)

#ifndef HashMapFunction
    #define HashMapFunction static inline
#endif

#include "core.h"
#include "allocator.h"

#ifndef _HashMapGeneralIncludes
#define _HashMapGeneralIncludes

    constexpr var HashMapStartSize = cast(usize) 10;
    constexpr var HashMapLoadFactor = 0.9;

#endif

#ifndef HashMapAlias
    #define HashMap_ merge_idents(HashMapK_Name, HashMapV_Name, HashMap)
#else
    #define HashMap_ HashMapAlias
#endif


#define HashMapM(x) gen_method(HashMap_, x)
#define HashMapPM(x) gen_private_method(HashMap_, x)
#define HashMapElement_ merge_idents(HashMap_, _Element)
#define HashMapSearchResult_ merge_idents(HashMap_, _SearchResult)
#define HashMapInsertResult_ merge_idents(HashMap_, _InsertResult)
#define HashFn_ merge_idents(HashMap_, _HashFn)
#define EqFn_ merge_idents(HashMap_, _EqFn)

typedef bool (*EqFn_)(const HashMapK_Type *lhs, const HashMapK_Type *rhs);
typedef u64 (*HashFn_)(const HashMapK_Type *value);

// Forward declarations //
typedef struct HashMapElement_ HashMapElement_;
typedef struct HashMapSearchResult_ HashMapSearchResult_;
typedef struct HashMapInsertResult_ HashMapInsertResult_;
typedef struct HashMap_ HashMap_;

HashMapFunction HashMap_ HashMapM(empty)(Allocator *alloc, HashFn_ hash, EqFn_ eq);
HashMapFunction void HashMapM(search)(HashMap_ *self, const HashMapK_Type *key, HashMapSearchResult_ *result);
HashMapFunction HashMapElement_ *nullable HashMapM(find)(HashMap_ *self, const HashMapK_Type *key);
HashMapFunction HashMapV_Type *nullable HashMapM(get)(HashMap_ *self, const HashMapK_Type *key);
HashMapFunction HashMapInsertResult_ HashMapM(insert)(HashMap_ *self, HashMapK_Type key, HashMapV_Type value);
HashMapFunction HashMapV_Type HashMapM(remove)(HashMap_ *self, HashMapElement_ *element);
HashMapFunction void HashMapM(free)(HashMap_ *self);
HashMapFunction void HashMapPM(grow)(HashMap_ *self);

// Definitions //
#ifndef HashMapDefnOnly
struct HashMapElement_
{
    bool isLive;
    u64 realHash;

    HashMapK_Type key;
    HashMapV_Type value;
};

struct HashMapSearchResult_
{
    HashMapElement_ *nullable element;
    bool found;
    u64 hash;
};

struct HashMapInsertResult_
{
    HashMapElement_ *element;
    bool already_existed;
    HashMapV_Type previous_value;
};

struct HashMap_
{
    HashMapElement_ *elements;
    usize len;
    usize cap;

    Allocator *alloc;

    HashFn_ hash;
    EqFn_ eq;
};
#endif

#ifndef HashMapDeclOnly
HashMapFunction HashMap_ HashMapM(empty)(Allocator *alloc, HashFn_ hash, EqFn_ eq)
{
    return (HashMap_)
    {
        .elements = nullptr,
        .len = 0,
        .cap = 0,
        .alloc = alloc,
        .hash = hash,
        .eq = eq
    };
}

/// @note Results of this function are passed through the result variable.
/// result->hash will be assigned to the computed hash of the key.
/// result->first_deleted_elem will be assigned to the first deleted slot 
///                            whose hash matches the key's, or nullptr if nonexistant.
/// result->terminating_elem will be assigned to the first dead
HashMapFunction void HashMapM(search)(
    HashMap_ *self, 
    const HashMapK_Type *key, 
    HashMapSearchResult_ *result
) 
{
    result->found = false;
    result->hash = self->hash(key);
    let sidx = result->hash % cast(u64) self->cap;

    var entry = self->elements + sidx;

    while(({
        var advance = cast(bool)(entry->isLive && entry->realHash == result->hash);

        if(advance)
        {
            if(self->eq(key, &entry->key))
            {
                result->found = true;
                advance = false;
            }
        }

        advance;
    }))
    {
        entry++;

        if(entry >= self->elements + self->cap)
            entry = self->elements;
    }

    result->element = entry;
}

HashMapFunction HashMapElement_ *nullable HashMapM(find)(HashMap_ *self, const HashMapK_Type *key)
{
    HashMapSearchResult_ result;
    HashMapM(search)(self, key, &result);

    if(result.found)
        return result.element;

    return nullptr;
}

HashMapFunction HashMapV_Type *nullable HashMapM(get)(HashMap_ *self, const HashMapK_Type *key)
{
    let element = HashMapM(find)(self, key);

    if(element)
        return &element->value;

    return nullptr;
}

/// @return A pointer to the inserted or found element, and a bool
/// indicating if the element was inserted or found. If the element
/// was found, and not inserted, its previous value is copied to the
/// result of this function to permit the user to perform clean up on it
HashMapFunction HashMapInsertResult_ HashMapM(insert)(HashMap_ *self, HashMapK_Type key, HashMapV_Type value)
{
    HashMapPM(grow)(self);

    HashMapSearchResult_ result;
    HashMapM(search)(self, &key, &result);

    if(result.found)
    {
        return (HashMapInsertResult_)
        {
            .element = result.element, 
            .already_existed = true, 
            .previous_value = result.element->value
        };
    }

    result.element->isLive = true;
    result.element->key = key;
    result.element->realHash = result.hash;
    result.element->value = value;

    return (HashMapInsertResult_)
    {
        .element = result.element, 
        .already_existed = false,
    };
}

HashMapFunction HashMapV_Type HashMapM(remove)(HashMap_ *self, HashMapElement_ *element)
{
    if(element == nullptr)
        panic("nullptr passed to hash_map_remove");

    if(element < self->elements || self->elements + self->cap < element)
        panic("Attempt to remove a element from a hash map that is not in that hash map.");

    let value = element->value;

    element->isLive = false;

    var next = element + 1;
    if(next >= self->elements + self->cap)
        next = self->elements;
    
    // move out-of-place items upwards
    while(next->isLive && next->realHash % self->cap != element - self->elements)
    {
        swap_ptrs(element, next);
        element = next;
        
        next++;
        if(next >= self->elements + self->cap)
            next = self->elements;
    }

    self->len--;
    return value;
}

HashMapFunction void HashMapPM(grow)(HashMap_ *self)
{
    self->len++;

    if(self->cap * HashMapLoadFactor < self->len || self->cap < HashMapStartSize)
    {
        var new = *self;
        new.cap = get_max(HashMapStartSize, new.cap * 2);

        new.elements = Allocator_alloc(new.alloc, new.cap * sizeof(HashMapElement_));
        for(var i = cast(u64) 0; i < new.cap; i++)
            new.elements[i].isLive = true;

        for(var i = cast(u64) 0; i < self->cap; i++)
        {
            let el = &self->elements[i];

            if(el->isLive)
                HashMapM(insert)(&new, el->key, el->value);
        }

        Allocator_dealloc(self->alloc, self->elements);
        *self = new;
    }
}

HashMapFunction void HashMapM(free)(HashMap_ *self)
{
    if(self->elements)
        Allocator_dealloc(self->alloc, self->elements);
}

#endif

#undef HashMapK_Name
#undef HashMapK_Type
#undef HashMapV_Name
#undef HashMapV_Type
#undef HashMap_
#undef HashMapElement_
#undef HashMapInsertResult_
#undef HashMapSearchResult_
#undef HashFn_
#undef CmpFn_
#undef HashMapM
#undef HashMapPM

#endif
#undef HashMapDefnOnly
#undef HashMapDeclOnly
#undef HashMapK
#undef HashMapV
#undef HashMapAlias