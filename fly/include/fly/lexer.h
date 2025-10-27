#pragma once

#include "fly/context.h"
#include "source.h"
#include "token.h"

typedef struct Lexer
{
    Source source;
    usize curLoc;

    Allocator *alloc;
    TokenVector tokens;
}
Lexer;

function Lexer fly_lex(Allocator *alloc, FlyContext *ctx);