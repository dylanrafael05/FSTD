#include "pp.h"
#include "core.h"
#include "enum.h"

#ifndef adt_function
    #define adt_function static inline
#endif

#define adt_case(name, ...) (name) PP_MakeSeq(__VA_ARGS__)
#define adt_field(type, name) (type)(name)

#define _adt_field_type(_fld) PP_Arg0(_fld)
#define _adt_field_name(_fld) PP_Arg1(_fld)

#define _adt_case_name(_case) PP_Arg0(_case)
#define _adt_case_fields(_case) PP_Pop(_case)

#define _adt_field_dcl(_fld, ...) _adt_field_type(_fld) _adt_field_name(_fld);
#define _adt_field_arg_dcl(_fld, ...) _adt_field_type(_fld) _adt_field_name(_fld)
#define _adt_field_cpy_arg(_fld, ...) ._adt_field_name(_fld) = _adt_field_name(_fld),  

#define _define_adt_case(_case, _state, type_name, enum_name) \
    struct \
    { \
        PP_Foreach( \
            (_adt_field_dcl), \
            (PP_Eat),, \
            (PP_Eat), \
            _adt_case_fields(_case)) \
    } \
    _adt_case_name(_case);

#define _define_adt_enum(_case, _state, EnumName) \
    PP_Merge(EnumName, _, _adt_case_name(_case))

#define _define_adt_case_constructor(_case, _state, type_name, enum_name, fields) \
    adt_function type_name PP_Merge(type_name, _, _adt_case_name(_case))(\
        PP_Foreach((_adt_field_arg_dcl), (PP_Eat_c),, (PP_Eat), fields) \
        PP_IfSeqNonempty(_adt_case_fields(_case), PP_IfSeqNonempty(fields, PP_Eat_c, PP_Eat), PP_Eat) PP_lr \
        PP_Foreach((_adt_field_arg_dcl), (PP_Eat_c),, (PP_Eat), _adt_case_fields(_case)) \
    ) \
    { \
        type_name result; \
        result = (type_name){ \
            ._adt_case_name(_case) = (typeof(result._adt_case_name(_case))){\
                PP_Foreach((_adt_field_cpy_arg), (PP_Eat),, (PP_Eat), _adt_case_fields(_case)) \
            }, \
            PP_Foreach((_adt_field_cpy_arg), (PP_Eat),, (PP_Eat), fields)\
            .type = PP_Merge(enum_name, _, _adt_case_name(_case))\
        }; \
        return result; \
    }

#define _adt_case_tostr(_case, _state, enum_name) \
    if(type == PP_Merge(enum_name, _, _adt_case_name(_case))) return str(PP_String(PP_Eval(_adt_case_name(_case))));

#define _enum_unwrap(_case, ...) \
    (_adt_case_name(_case))

#define define_adt(TypeName, EnumName, Fields, Cases) PP_(\
    PP_DefineEnum(EnumName, EnumName, PP_(PP_Foreach((_enum_unwrap), (PP_Eat),, (PP_Eat), Cases))) \
    typedef struct TypeName \
    { \
        PP_Foreach((_adt_field_dcl), (PP_Eat),, (PP_Eat), Fields) \
        union { \
            PP_Foreach((_define_adt_case)(TypeName, EnumName), (PP_Eat), 0, (_define_adt_case_advance_state), Cases) \
        }; \
        EnumName type; \
    } TypeName; \
    PP_Foreach((_define_adt_case_constructor)(TypeName, EnumName, Fields), (PP_Eat),, (PP_Eat), Cases)\
)

#define adt_cases(...) PP_MakeSeq(__VA_ARGS__)
#define adt_fields(...) PP_MakeSeq(__VA_ARGS__)

// TODO: support declaration only and PP_ variants