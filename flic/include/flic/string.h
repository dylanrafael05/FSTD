#pragma once

#include "allocator.h"
#include "core.h"

#define SliceT Char, char
#define SliceAlias String
#include "slice.h"

/// @brief Repeat the provided string <count> times
function String String_repeat(Allocator *alloc, String str, u32 count);

/// @brief Create a copy of the provided string in the given allocator
/// @param alloc The allocator to use
/// @param str The string to copy
/// @return The newly allocated copy of the provided string. The copy is
/// guaranteed to have a null-terminating character
function String String_copy(Allocator *alloc, String str);

/// @brief Create a string from a literal
#define str(x) ((String){ .ptr = x, .len = sizeof(x)-1 })
#define str_printf_fmt(x) (int)(x).len, (x).ptr

/// @brief Get the nth element of the provided string
function char String_get(String self, usize n);

/// @brief Get a substring from a string
function String String_substr(String self, usize start, usize len);
/// @brief Concatenate two strings, returning a new string
/// allocated using the provided allocator
/// @param alloc The allocator to use
/// @param lhs The first string
/// @param rhs The second string
/// @return A newly allocated, null-terminated string containing lhs and rhs
function String String_concat(Allocator *alloc, String lhs, String rhs);

/// @brief Compare two strings lexicographically
function i32 String_compare(const String *lhs, const String *rhs);
/// @brief Check if two strings are equal
function bool String_eq(const String *lhs, const String *rhs);

/// @brief Compute a simplistic hash for the provided string
function u64 String_hash(const String *self);

/// @brief Get an allocated string created using the provided format (a-la printf)
[[gnu::format(printf, 2, 3)]]
function String String_printf(Allocator *alloc, const char *fmt, ...);

// Parser functions //
function bool String_to_f64(String self, f64 *value);
function bool String_to_f32(String self, f32 *value);
function bool String_to_u64(String self, u64 *value);
function bool String_to_u32(String self, u32 *value);
function bool String_to_u16(String self, u16 *value);
function bool String_to_u8 (String self, u8  *value);
function bool String_to_i64(String self, i64 *value);
function bool String_to_i32(String self, i32 *value);
function bool String_to_i16(String self, i16 *value);
function bool String_to_i8 (String self, i8  *value);