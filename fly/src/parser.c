#include "fly/parser.h"
#include "flic/algorithms.h"
#include "flic/untyped_slice.h"
#include "fly/context.h"
#include "flic/allocator.h"

#define cur Vector_get(*parser->tokens, parser->loc)
#define consume(n) ({ parser->loc += n; })

typedef Expr (*ParserFunction)(Parser *, FlyContext *);

typedef struct BinOpData
{
    TokenKind tok;
    BinaryOperator op;
}
BinOpData;

#define SliceT BinOpData
#include "flic/slice.h"

function Expr parse_expr(Parser *parser, FlyContext *ctx);
function Expr parse_term(Parser *parser, FlyContext *ctx);

function Expr parse_bin_op(Parser *parser, FlyContext *ctx, ParserFunction lowerParser, BinOpDataSlice ops)
{
    var val = lowerParser(parser, ctx);

    while(slice_any(to_untyped_slice(ops), Predicate pred))
    {
        consume(1);
        var rhs = lowerParser(parser, ctx);

        val = Expr_BinaryOperator(BinOp_Mul, 
            Allocator_copy(ctx->alloc, val), 
            Allocator_copy(ctx->alloc, rhs));
    }
}

function Expr parse_multiplicative(Parser *parser, FlyContext *ctx)
{
    var val = parse_term(parser, ctx);
    while(cur->type == TokenKind_Star)
    {
        consume(1);
        var rhs = parse_term(parser, ctx);

        val = Expr_BinaryOperator(BinOp_Mul, 
            Allocator_copy(ctx->alloc, val), 
            Allocator_copy(ctx->alloc, rhs));
    }
}

function Expr parse_term(Parser *parser, FlyContext *ctx)
{
    Expr result;

    if(cur->type == TokenKind_Integer)
    {
        result = Expr_IntLiteral(cur->Integer.value);
        consume(1);
    }
    else if(cur->type == TokenKind_Float)
    {
        result = Expr_FloatLiteral(cur->Float.value);
        consume(1);
    }
    else if(cur->type == TokenKind_Identifier)
    {
        result = Expr_Variable(cur->content);
        consume(1);
    }
    else if(cur->type == TokenKind_LeftParen)
    {
        consume(1);
        result = parse_expr(parser, ctx);

        if(cur->type != TokenKind_RightParen)
        {
            DiagnosticVector_push(
                &ctx->diagnostics,
                Diagnostic_err(str("Expected a closing parenthesis to match open parenthesis"), ctx->source)
            );
        }
        consume(1);
    }
    else 
    {
        DiagnosticVector_push(
            &ctx->diagnostics,
            Diagnostic_err(str("Expected a term"), ctx->source)
        );

        result = Expr_Error();
        consume(1);
    }

    return result;
}


function Parser fly_parse(Allocator *alloc, Lexer lexer, FlyContext *ctx)
{
    var parser = (Parser)
    {
        .alloc = alloc,
        .tokens = &lexer.tokens,
        .loc = 0
    };

    // parser.ast = Parse

    return parser;
}