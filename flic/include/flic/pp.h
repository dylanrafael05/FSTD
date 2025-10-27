#pragma once

// Repeatedly invoke the preprocessor on some token input //
// Has a maximum recursion depth of 4^4 = 256 //
#define PP_DeepEvaluate_Depth 256
#define _PP_4(...) __VA_ARGS__
#define _PP_3(...) _PP_4(_PP_4(_PP_4(_PP_4(__VA_ARGS__))))
#define _PP_2(...) _PP_3(_PP_3(_PP_3(_PP_3(__VA_ARGS__))))
#define _PP_1(...) _PP_2(_PP_2(_PP_2(_PP_2(__VA_ARGS__))))
#define PP_(...) _PP_1(_PP_1(_PP_1(_PP_1(__VA_ARGS__))))

// Stringify tokens //
#define PP_SimpleString(...) #__VA_ARGS__
#define PP_String(...) PP_SimpleString(__VA_ARGS__)
#define stringify(...) PP_SimpleString(__VA_ARGS__)

// Alternate spelling for parentheses, used to indirectly call macros //
#define PP_l (
#define PP_r )
#define PP_lr ()
#define PP_c ,
#define PP_null

// Remove parentheses when evaluated in front of them //
#define PP_Unwrap(...) __VA_ARGS__
#define _PP_Eval(...) __VA_ARGS__
#define PP_Eval(...) _PP_Eval(__VA_ARGS__)

// Merge tokens //
#define _PP_Merge3(a,b,c,d,e,f,g,h,i) a##b##c##d##e##f##g##h##i
#define _PP_Merge2(a,b,c,d,e,f,g,h,i) _PP_Merge3(a,b,c,d,e,f,g,h,i)
#define _PP_Merge(a,b,c,d,e,f,g,h,i, ...) _PP_Merge2(PP_Unwrap(a),PP_Unwrap(b),PP_Unwrap(c),PP_Unwrap(d),PP_Unwrap(e),PP_Unwrap(f),PP_Unwrap(g),PP_Unwrap(h),PP_Unwrap(i))
#define PP_Merge(...) _PP_Merge(__VA_ARGS__,,,,,,,,,)
#define merge_idents(...) PP_Merge(__VA_ARGS__)

// Add a comma after the first element of a sequence when evaluated //
// in front of it //
#define PP_SplitFirst(...) (__VA_ARGS__),
// Paste just the first argument provided (assuming at least 2 provided) //
#define PP_TakeFirst(x, ...) x

// "Eat" the inputs to this function, evaluating to nothing //
#define PP_Eat(...)

// "Eat" the inputs to this function, evaluating to a single underscore //
// This is useful when trying to detect the presence of parentheses, //
// since it is illegal to paste against parentheses //
#define PP_Eat_(...) _
#define PP_Eat_c(...) ,

// Get the nth item in a sequence //
#define PP_Arg0(x) PP_Unwrap PP_TakeFirst PP_l PP_SplitFirst x PP_r
#define PP_Arg1(x) PP_Arg0(PP_Eat x)
#define PP_Arg2(x) PP_Arg1(PP_Eat x)
#define PP_Arg3(x) PP_Arg2(PP_Eat x)
#define PP_Arg4(x) PP_Arg3(PP_Eat x)
#define PP_Arg5(x) PP_Arg4(PP_Eat x)
#define PP_Arg6(x) PP_Arg5(PP_Eat x)
#define PP_Arg7(x) PP_Arg6(PP_Eat x)

#define _PP_NVO(value) value
#define _PP_NVO_(value)
#define PP_NVO(cond, value) _PP_NVO##cond (value)

// Pop the first item in a list //
#define _PP_Vpop(x, ...) __VA_ARGS__
#define PP_Vpop(...) __VA_OPT__(_PP_Vpop(__VA_ARGS__))

// Get the nth item in a list //
#define _PP_Varg0(x, ...) x
#define PP_Varg0(...) __VA_OPT__(_PP_Varg0(__VA_ARGS__))
#define PP_Varg1(...) PP_Varg0(PP_Vpop(__VA_ARGS__))
#define PP_Varg2(...) PP_Varg1(PP_Vpop(__VA_ARGS__))
#define PP_Varg3(...) PP_Varg2(PP_Vpop(__VA_ARGS__))
#define PP_Varg4(...) PP_Varg3(PP_Vpop(__VA_ARGS__))
#define PP_Varg5(...) PP_Varg4(PP_Vpop(__VA_ARGS__))
#define PP_Varg6(...) PP_Varg5(PP_Vpop(__VA_ARGS__))
#define PP_Varg7(...) PP_Varg6(PP_Vpop(__VA_ARGS__))

// Conditionally select between two values based on if the provided //
// sequence is non-empty //
#define _PP_CommaIfSeq(...) ,
#define _PP_Sel3(_0, x, y, ...) y
#define PP_IfSeqNonempty(seq, _true, _false) \
    PP_Eval(_PP_Sel3 PP_l _PP_CommaIfSeq seq, _true, _false PP_r)

#define PP_CommaIfSeqNonempty(seq) \
    PP_IfSeqNonempty(seq, PP_Eat_c, PP_Eat) PP_lr

// Remove the first element in a sequence //
// Returns an empty sequence if given an empty or one-length sequence //
#define PP_Pop(seq) PP_IfSeqNonempty(seq, PP_Eat,) seq

#if 0
    PP_(PP_Pop((a)(b)(c)(d)))
    PP_(PP_Pop((a)))
    PP_(PP_Pop())
    PP_(PP_Pop((a)(0)))
#endif

// Get the length of a provided list //
#define _PP_ListLen(x, ...) +1 __VA_OPT__(_PP_ListLen_Again PP_lr (__VA_ARGS__))
#define _PP_ListLen_Again() _PP_ListLen
#define PP_ListLen(...) 0 __VA_OPT__(_PP_ListLen(__VA_ARGS__))

#define _PP_ListForeach(m, x, ...) m(x) __VA_OPT__(, _PP_ListForeach_Again PP_lr (m, __VA_ARGS__))
#define _PP_ListForeach_Again() _PP_ListForeach
#define PP_ListForeach(m, ...) __VA_OPT__(_PP_ListForeach(m, __VA_ARGS__))

// Create a sequence from a list //
#define _PP_MakeSeq(x, ...) (x) __VA_OPT__(_PP_MakeSeq_Again PP_lr (__VA_ARGS__))
#define _PP_MakeSeq_Again() _PP_MakeSeq
#define PP_MakeSeq(...) __VA_OPT__(_PP_MakeSeq(__VA_ARGS__))

// Apply a 'closure' of the form (macro)(injected_args)
#define _PP_ApplyClose_HandleArgs(...) \
    __VA_OPT__(, PP_Unwrap __VA_ARGS__)
#define PP_ApplyClosure(c, ...) \
    PP_Arg0(c) PP_l __VA_ARGS__ _PP_ApplyClose_HandleArgs(PP_Pop(c)) PP_r

// Apply the provided macro to each item in the provided sequence //
#define _PP_Foreach_Idx0(m, sep, state, step, ...) \
    PP_ApplyClosure(m, PP_Arg0(__VA_ARGS__), state) \
    PP_IfSeqNonempty(PP_Pop(__VA_ARGS__), _PP_Foreach_rest_a, PP_Eat) \
        PP_l m, sep, PP_ApplyClosure(step, PP_Arg0(__VA_ARGS__), state), step, PP_Pop(__VA_ARGS__) PP_r
    
#define _PP_Foreach_rest_a(m, sep, state, step, ...) \
    PP_ApplyClosure(sep, PP_Arg0(__VA_ARGS__), state) \
    PP_ApplyClosure(m, PP_Arg0(__VA_ARGS__), state) \
    PP_IfSeqNonempty(PP_Pop(__VA_ARGS__), _PP_Foreach_rest_b, PP_Eat) \
        PP_l m, sep, PP_ApplyClosure(step, PP_Arg0(__VA_ARGS__), state), step, PP_Pop(__VA_ARGS__) PP_r

#define _PP_Foreach_rest_b(m, sep, state, step, ...) \
    PP_ApplyClosure(sep, PP_Arg0(__VA_ARGS__), state) \
    PP_ApplyClosure(m, PP_Arg0(__VA_ARGS__), state) \
    PP_IfSeqNonempty(PP_Pop(__VA_ARGS__), _PP_Foreach_rest_a, PP_Eat) \
        PP_l m, sep, PP_ApplyClosure(step, PP_Arg0(__VA_ARGS__), state), step, PP_Pop(__VA_ARGS__) PP_r

#define _PP_Foreach(m, sep, state, step, ...) PP_IfSeqNonempty(__VA_ARGS__, _PP_Foreach_Idx0, PP_Eat) PP_l m, sep, state, step, __VA_ARGS__ PP_r
#define PP_Foreach(m, sep, state, step, ...) _PP_Foreach(m, sep, state, step, PP_Unwrap(__VA_ARGS__))
#define PP_KeepState(_, s, ...) s

#if 0
    #define TERM(x, s) x+s
    PP_(PP_Foreach(
        (TERM), 
        (PP_Eat_c), 
        0, 
        (PP_KeepState), 
        (0)(1)(2))
    )
    #undef TERM
#endif

// Convert the provided sequence to a comma-seperated list //
#define _PP_SeqToList_A(...)    , __VA_ARGS__ _PP_SeqToList_B
#define _PP_SeqToList_A_End
#define _PP_SeqToList_B(...)    , __VA_ARGS__ _PP_SeqToList_A
#define _PP_SeqToList_B_End
#define _PP_SeqToList_Begin(...) __VA_ARGS__ _PP_SeqToList_A
#define PP_SeqToList(...) PP_Foreach((PP_Varg0), (PP_Eat_c),, (PP_Eat), __VA_ARGS__)

#if 0
    PP_(PP_SeqToList((a)(b)(c)(d)))
#endif

// Macros to get the name and type of a generic definition //
// Generic definitions are of the form name, <ty1>, <ty2>...
#define _PP_Gen_Type_A0(...) PP_Varg0(__VA_ARGS__)
#define _PP_Gen_Type_A1(...) PP_Varg1(__VA_ARGS__)
#define gen_type(...) PP_(\
    PP_IfSeqNonempty(PP_Pop(PP_MakeSeq(__VA_ARGS__)), _PP_Gen_Type_A1, _PP_Gen_Type_A0) PP_l __VA_ARGS__ PP_r)
#define gen_name(...)  PP_(PP_Varg0(__VA_ARGS__))
#define gen_method(Type, Name) merge_idents(Type, _, Name)
#define gen_private_method(Type, Name) merge_idents(_, Type, _, Name)