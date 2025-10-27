# Library Features and Practices

## Code Style

The following guides are applied generally throughout _flic_, and is highly recommended for all code that relies on _flic_:
1. Use `let` and `var` instead of explicit variable types. `let` acts as `const auto` and `var` as `auto`, leveraging C23's features to create more expressive code.
2. Prefix functions with `function` or an appropriate function specifier, like `MyTypeFunction`. This will make your code easier to read, and will make it more general.
3. Use the shorthand spellings provided by `core.h`. The core import file contains various helpful `typedef`s for basic types, like `i32`, `f64`, `usize`, and `schar`. These should be preferred over `int32_t` or `int` when applicable.
4. Use predefined structures (like `String`, `TSlice`, or `TVector`) when possible. These types are made with safety in mind, and provide the macros `String_get` and `Slice_get` to ensure indexing out-of-bounds gets caught early.
5. `panic` often. The `panic` macro defined in `core.h` behaves much like the one from `Rust`. Use it as you would in `Rust`.
6. Write allocator-aware code. The `allocator.h` header provides facilities for simple allocations that are easy to clean up all at once. Rather than depending on `malloc` or `free` directly, use either `global_heap_allocator()` or custom `heap_allocator()` instances.

## Object Orientation

To simulate object-oriented programming, _flic_ will often define "member functions" of a type. The convention for this is that a "member function" of some type `Type` will start with `Type_`. If the "member function" is non-static, it will take in either `Type`, `const Type*`, or `Type*` as its first argument. To distinguish this prefix from the rest of the function name, _flic_ uses `snake_case` for all function names and `CamelCase` for all type names, resulting in function names that read like `MyType_my_method` (i.e. `Allocator_alloc`).

## Modern Formatting Library

Rather than relying the brittle, error-prone, and inflexible `printf` family of functions, *flic* implements a modern formatting library which takes advantage of its preprocessor library to abstract away most of the type information, while adding support for user-created types to be formatted, defined in `flic/format.h`. Macro functions like `print_fmt`, `String_fmt`, and `fprint_fmt` are exposed in order to simulate the `printf` family without the headaches that they can cause. For finer-grained usage of string construction, the `Formatter` type can be used to implement custom sinks for format operations which utilize the standard `printf` format under the hood.

In order to use the formatting library, it is important to understand the structure of how it handles format arguments. The type `FormatArgs` wraps a stack-allocated list of formattable arguments, defined by the type `FormatArg`. Each of these arguments store a reference to the function they use for formatting, as well as the data they will format. Most builtin types are automatically converted to stack-allocated `FormatArg`s by the `fmt_args`/`xxx_fmt` macros, but custom types can also be provided as format arguments by calling the `fmt_arg` macro with the formatter function and value to format.

When declaring a custom formatter function, its signature must match `(const MyType *, Formatter *) -> void`, and it is suggested that it be named `MyType_fmt`.

## Macro Functions and Metaprogramming

### Convention

_flic_ depends heavily on complex metaprogramming facilitated through the preprocessor and _deep evaluation_ (repeatedly running the preprocessor on some set of tokens), which is an expensive and, importantly, **non-recursable** operation.

As such, there are two 'flavors' of macros defined by _flic_:
1. Macros which require deep evaluation and are intended for metaprogramming (i.e. `PP_Foreach`)
2. Macros which do not require deep evaluation and are intended for 'user' code to use (i.e. `define_enum`)

Metaprogramming macros typically need to be wrapped in a call to `PP_()` in order to evaluate fully.

To keep these macros seperate, it is expected that _all_ metaprogramming macros be defined starting with `PP_` (post-processing) and be in `CamelCase`, and all other macros be defined in `snake_case`.

When writing an end-user macro that calls into the metaprogramming library (see `define_adt`), it is expected that _two versions_ of your macro exist: one in metaprogramming form and a user variant which calls the metaprogramming form inside the `PP_()` context. For example, if you wish to define some metaprogramming-heavy macro `my_macro(x)`, it is expected that it is implemented through `PP_MyMacro(x)` and that `my_macro(x)` is defined as `PP_(PP_MyMacro(x))`.

### Constructs
In _flic_ metaprogramming, there are _three_ main data structures and constructs which are important to understand:
1. Sequences
2. Vararg Lists
3. Closures

#### Sequence
A _sequence_ is a sequence of adjacent items wrapped in parentheses, i.e. `(1)(2)(3)`.

Sequences can be acted on by metaprogramming macros like `PP_Arg0`, `PP_Pop`, `PP_IfSeqNonempty`, and most importantly `PP_Foreach`.

#### Vararg List
A _vararg list_ is a sequence of adjacent items seperated by commas, i.e. `1, 2, 3`. These are more limited internally and are usually operated on using only `PP_Varg0-7` and `PP_Vpop`. The main way of interacting with these objects is by passing them to `PP_MakeSeq`, which converts them to a sequence i.e. `1, 2 -> (1)(2)`

#### Closure
A _closure_ is a special construct which encapsulates a metaprogramming macro to invoke as well as a set of arguments to inject into its invocation. A closure is defined as `(macro)(args...)` or, in the case where there are no arguments to inject, just `(macro)`. This syntax is most often used when calling `PP_Foreach`, since each of its parameters expect a closure object. To invoke a closure, use `PP_ApplyClosure(closure, args...)`. 

As an example of this invocation, the following expressions are equivalent:

- `PP_ApplyClosure((PP_Unwrap)(3, 4), 1, 2)`
- `PP_Unwrap(1, 2, 3, 4)`
- `1, 2, 3, 4`

### Foreach -- Iterating a Sequence

The most common use-case for the preprocessing framework is to transform lots of tokens in the same way. This is faciliated by the `PP_Foreach` macro.

The arguments to the `PP_Foreach` macro are as follows
- `PP_Foreach(fn: closure, seperator: closure, state: any, state_advancer: closure, seq: sequence)`

Lets break these down one-by-one:

#### `fn` -- The function to execute for each element
The `fn` parameter is invoked as though `fn(current_item, current_state, injections...)` for every item in `seq`

#### `sep` -- The seperator between all elements
The `sep` parameter is invoked as though `seq(next_item, next_state, injections...)` between each pair of items in `seq`

#### `state`/`state_advancer` -- The state to hold for iteration
This can be any valid C tokens, and is often used to track a counter between iterations. The start value is "iterated" on by repeatedly calling the `state_advancer` as though `new_state = state_advancer(current_item, current_state, injections...)`

#### `seq` -- The sequence to iterate

This one is pretty self-explanatory


Commonly, iterating a sequence does not require any state or seperators. In this case, it is common to see `(PP_Eat),,(PP_Eat)` provided as the `sep`, `state`, and `state_advancer` arguments.

## Generic Headers

To emulate the "modern" (come on guys its 2025 what are we doing with `void*` type erasure) ideas of generic programming, _flic_ employs "generic" header files.

When `#include`-ing these header files, the user is expected to supply definitions for the types associated with the implementation to include, as well as to mark if only declarations are desired. By default, all functions are defined as `static inline`.

When importing a header, the expectations are as follows:

- The user must define all needed generic parameters. These will be of the form `TypeName[some letter]`.
  - When providing types which are not spelled as a single `CamelCase` identifier, the user is expected to pass them as `FriendlyName, real type` i.e. `Pointer, void *`.
- The user is allowed to define `TypeNameAlias` to override the default naming behaviour.
- The user is allowed to define `TypeNameDeclOnly` to skip definitions. The file can then safely be included again later with identical parameters and `TypeNameDeclOnly` undefined to include definitions.
- The user is allowed to define `TypeNameFunction` to override the specifiers used by all functions defined in the header. The default is `static inline`.

By default, type names will be derived from the 'name' of all generic types provided. If types are defined as a single identifier, that identifier is used for both the type and its name. If types are provided in `name, type` form, then the name is as provided.

For example, a type analogous to the rust type `Vec<i32>` should be named `I32Vec` (the user would write `#define VecT I32, i32` before importing `vec.h`).