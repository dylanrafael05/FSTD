#ifndef _FuncRefGeneralIncludes
#define _FuncRefGeneralIncludes

#include "pp.h"
#define func_ref_ty(ret, ...) (ret) PP_MakeSeq(__VA_ARGS__)
#define func_ref_param(type, name) (type)(name)

//! Safety: the provided function type is expected to be compatible or pointer-compatible
//!         with the expected function type
#define func_ref(type, function) gen_method(type, new)(\
    cast(typeof((pun_cast(type) nullptr)->fn)) function)
#define func_ref_state(type, function, state) gen_method(type, new_state)(\
    cast(typeof((pun_cast(type) nullptr)->fn)) function,\
    cast(void*) state)

#endif

#if defined(FuncRefName) && defined(FuncRefType)

#include "core.h"

#define FuncM(x) gen_method(FuncRefName, x)
#define FuncPM(x) gen_private_method(FuncRefName, x)

#define _fn_ref_arg_def(arg, _) \
    PP_Arg0(arg) PP_Arg1(arg)
#define _fn_ref_arg_def_c(arg, _) \
    PP_Arg0(arg) PP_Arg1(arg),
#define _fn_ref_arg_use(arg, _) \
    PP_Arg1(arg)
#define _fn_ref_arg_use_c(arg, _) \
    PP_Arg1(arg),

#define FuncRefRetTy PP_Eval(PP_Arg0(FuncRefType))
#define FuncRefFnTy(x, ...) PP_( \
        PP_Arg0(FuncRefType) (*x) ( \
            PP_Foreach((_fn_ref_arg_def), (PP_Eat_c),,(PP_Eat), PP_Pop(FuncRefType) __VA_OPT__(__VA_ARGS__)) \
        ) \
    )

#ifndef FuncRefFunction
    #define FuncRefFunction static inline
#endif

typedef struct FuncRefName FuncRefName;

FuncRefFunction FuncRefRetTy FuncM(call)(
    FuncRefName func_ref,
    PP_(PP_Foreach((_fn_ref_arg_def), (PP_Eat_c),,(PP_Eat), PP_Pop(FuncRefType)))
);
FuncRefFunction FuncRefName FuncM(new)(FuncRefFnTy(func));
FuncRefFunction FuncRefName FuncM(new_state)(FuncRefFnTy(func, ((void *)(state))), void *state);

#ifndef FuncRefDefnOnly
struct FuncRefName
{
    void *state;    
    FuncRefFnTy(fn, ((void *)(state)));
};
#endif

#ifndef FuncRefDeclOnly
//! Yes, this is undefined behavior !//
//! No, I do not give a shit !//

FuncRefFunction FuncRefRetTy FuncPM(fwd)(
    PP_(PP_Foreach((_fn_ref_arg_def_c), (PP_Eat),,(PP_Eat), PP_Pop(FuncRefType)))
    void *state
)
{
    let fn = cast(FuncRefFnTy()) state;
    return fn(PP_(PP_Foreach((_fn_ref_arg_use), (PP_Eat_c),,(PP_Eat), PP_Pop(FuncRefType))));
}

FuncRefFunction FuncRefRetTy FuncM(call)(
    FuncRefName func_ref,
    PP_(PP_Foreach((_fn_ref_arg_def), (PP_Eat_c),,(PP_Eat), PP_Pop(FuncRefType)))
)
{
    return func_ref.fn(
        PP_(PP_Foreach((_fn_ref_arg_use_c), (PP_Eat),,(PP_Eat), PP_Pop(FuncRefType))) 
        func_ref.state
    );
}

FuncRefFunction FuncRefName FuncM(new)(FuncRefFnTy(func))
{
    return (FuncRefName)
    {
        .fn = &FuncPM(fwd),
        .state = cast(void*)func
    };
}

FuncRefFunction FuncRefName FuncM(new_state)(FuncRefFnTy(func, ((void *)(state))), void *state)
{
    return (FuncRefName)
    {
        .fn = func,
        .state = state,
    };
}
#endif

#undef _fn_ref_arg_def
#undef _fn_ref_arg_def_c
#undef _fn_ref_arg_use
#undef _fn_ref_arg_use_c

#undef FuncM
#undef FuncPM
#undef FuncRefRetTy
#undef FuncRefFnTy

#endif
#undef FuncRefName
#undef FuncRefType