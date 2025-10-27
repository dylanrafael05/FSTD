#include "pp.h"
#include "string.h"

#ifndef enum_function
    #define enum_function static inline
#endif

#define _enum_decl(name, state, prefix) PP_Merge(prefix, _, name),
#define _enum_tostr(name, state, prefix) if(value == PP_Merge(prefix, _, name)) return str(PP_String(name));
#define _enum_fromstr(name, state, prefix) if(String_eq(&value, const_ref(str(PP_String(PP_Merge(name)))))) return PP_Merge(prefix, _, name);

#define PP_DeclareEnum(Name, Prefix, Names) \
    typedef enum Name \
    {\
        PP_Foreach((_enum_decl)(Prefix), (PP_Eat),,(PP_Eat), Names)\
        PP_Merge(Prefix, _Count)\
    } Name; \
    enum_function String PP_Merge(Name, _to_str)(Name value); \
    enum_function Name PP_Merge(Name, _from_str)(String value); 

#define PP_DefineEnumMethods(Name, Prefix, Names) \
    enum_function String PP_Merge(Name, _to_str)(Name value) \
    {\
        PP_Foreach((_enum_tostr)(Prefix), (PP_Eat),,(PP_Eat), Names)\
        return str("<unknown>");\
    }\
    enum_function Name PP_Merge(Name, _from_str)(String value) \
    {\
        PP_Foreach((_enum_fromstr)(Prefix), (PP_Eat),,(PP_Eat), Names)\
        return PP_Merge(Prefix, _Count);\
    }

#define PP_DefineEnum(Name, Prefix, Names) \
    PP_DeclareEnum(Name, Prefix, Names) \
    PP_DefineEnumMethods(Name, Prefix, Names) \

#define declare_enum(Name, Prefix, Names) PP_(PP_DeclareEnum(Name, Prefix, Names))
#define define_enum_methods(Name, Prefix, Names) PP_(PP_DefineEnumMethods(Name, Prefix, Names))
#define define_enum(Name, Prefix, Names) PP_(PP_DefineEnum(Name, Prefix, Names))

#define enum_values(...) PP_MakeSeq(__VA_ARGS__)