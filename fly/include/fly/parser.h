#pragma once

#include "flic/allocator.h"
#include "fly/ast.h"
#include "fly/lexer.h"

typedef struct Parser
{
    Allocator *alloc;
    TokenVector *tokens;
    usize loc;

    AST ast;
}
Parser;

function Parser fly_parse(Allocator *alloc, Lexer lexer, FlyContext *ctx);