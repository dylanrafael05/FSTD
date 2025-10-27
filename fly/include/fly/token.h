#pragma once

#include "flic/format.h"
#include "flic/string.h"
#include "flic/adt.h"

define_adt(
    Token, 
    TokenKind,

    adt_fields(
        adt_field(String, content)
    ),

    adt_cases(
        adt_case(LeftParen),
        adt_case(RightParen),
        
        adt_case(LeftBrace),
        adt_case(RightBrace),
        
        adt_case(LeftCurly),
        adt_case(RightCurly),
        
        adt_case(Equal),
        adt_case(Identifier),

        adt_case(Integer, adt_field(u64, value)),
        adt_case(Float, adt_field(f64, value)),
        adt_case(String, adt_field(String, value)),

        adt_case(Plus),
        adt_case(Minus),
        adt_case(Star),
        adt_case(Slash),
        adt_case(Ampersand),
        adt_case(Dot),
        
        adt_case(DoubleEqual),
        adt_case(NotEqual),

        adt_case(Greater),
        adt_case(GreatEq),
        adt_case(Less),
        adt_case(LessEq),

        adt_case(Bang),
        
        adt_case(Let),
        adt_case(Var),
        
        adt_case(Fn),
        adt_case(If),
        adt_case(While),
        adt_case(Return),

        adt_case(EndOfInput),
        adt_case(Error)
    )
)

function void Token_fmt(const Token *tok, Formatter *fmtr);

#define VectorT Token
#include "flic/vector.h"