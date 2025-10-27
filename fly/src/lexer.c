#include "fly/lexer.h"
#include "flic/core.h"
#include "flic/string.h"
#include "flic/string_builder.h"
#include "fly/context.h"
#include <ctype.h>

constexpr char EndOfInput = '\1';

function char fly_lex_cur(Lexer *lexer, usize off)
{
    if(lexer->curLoc + off >= lexer->source.contents.len)
        return EndOfInput;

    return String_get(lexer->source.contents, lexer->curLoc + off);
}

function String fly_lex_curstr(Lexer *lexer, usize length)
{
    let start = get_min(lexer->curLoc, lexer->source.contents.len);
    let end = get_min(lexer->curLoc + length, lexer->source.contents.len);

    let result = String_substr(lexer->source.contents, start, end - start);
    return result;
}

function bool is_identc(char c)
{
    return isalnum(c) || c == '_';
}

function Token fly_lex_one(Lexer *lexer, FlyContext *ctx)
{
    #define if_cur(c) if(cur == c)
    #define if_peek(n, c) if(peek(n) == c)
    #define cur peek(0)
    #define peek(n) fly_lex_cur(lexer, n)
    #define tok(l, Type, ...) \
        return ({ \
            let _l = l; \
            let _tok = Token_##Type (fly_lex_curstr(lexer, _l) __VA_OPT__(, __VA_ARGS__)); \
            lexer->curLoc += _l; \
            _tok; \
        })


    while(isspace(fly_lex_cur(lexer, 0)))
        lexer->curLoc++;

    if_cur(EndOfInput) tok(1, EndOfInput);

    if_cur('+') tok(1, Plus);
    if_cur('-') tok(1, Minus);
    if_cur('*') tok(1, Star);
    if_cur('/') tok(1, Slash);

    if_cur('(') tok(1, LeftParen);
    if_cur(')') tok(1, RightParen);
    
    if_cur('[') tok(1, LeftBrace);
    if_cur(']') tok(1, RightBrace);
    
    if_cur('{') tok(1, LeftCurly);
    if_cur('}') tok(1, RightCurly);

    if_cur('.') tok(1, Dot);
    
    if_cur('=')
    {
        if_peek(1, '=') tok(2, DoubleEqual);
        else tok(1, Equal);
    }

    if_cur('!')
    {
        if_peek(1, '=') tok(2, NotEqual);
        else tok(1, Bang);
    }

    if_cur('>')
    {
        if_peek(1, '=') tok(2, GreatEq);
        else tok(1, Greater);
    }
    
    if_cur('<')
    {
        if_peek(1, '=') tok(2, LessEq);
        else tok(1, Less);
    }

    if(isdigit(cur))
    {
        var len = cast(usize) 0;
        var dot = false;

        do 
        {
        loop_start:
            len++;
            if(peek(len) == '.' && !dot)
            {
                dot = true;
                goto loop_start;
            }
        } 
        while(isdigit(peek(len)) || peek(len) == '_');

        let curstr = fly_lex_curstr(lexer, len);

        if(dot)
        {
            f64 f;
            panic_assert("float conversion should not fail", 
                String_to_f64(curstr, &f));

            tok(len, Float, f);
        }
        else 
        {
            u64 i;
            panic_assert("integer conversion should not fail", 
                String_to_u64(curstr, &i));

            tok(len, Integer, i);
        }
    }

    if(is_identc(cur))
    {
        var len = cast(usize) 0;
        do { len++; } while(is_identc(peek(len)));

        tok(len, Identifier);
    }

    if_cur('"')
    {
        var str = StringBuilder_empty(lexer->alloc);
        var len = cast(usize) 1;

        do 
        {
            if_peek(len, EndOfInput)
            {
                DiagnosticVector_push(&ctx->diagnostics,
                    Diagnostic_err(
                        str("Unterminated string literal"), 
                        ctx->source
                    )
                );
                tok(len, Error);
            }

            var real = peek(len);

            if_peek(len, '\\')
            {
                len++;
                
                if_peek(len, 'n')  real = '\n';
                else if_peek(len, 'r')  real = '\r';
                else if_peek(len, 't')  real = '\t';
                else if_peek(len, '\\') real = '\\';
                else if_peek(len, '"')  real = '"';
                else if_peek(len, '0')  real = '\0';
                else 
                {
                    DiagnosticVector_push(&ctx->diagnostics,
                        Diagnostic_err(
                            String_fmt(lexer->alloc, "Unknown escape sequence \\", cur), 
                            ctx->source
                        )
                    );
                    real = '\0';
                }
            }

            StringBuilder_push(&str, real);
            
            len++;
        } 
        while(peek(len) != '"');

        tok(len, String, StringBuilder_slice(&str));
    }

    DiagnosticVector_push(&ctx->diagnostics,
        Diagnostic_err(
            String_fmt(lexer->alloc, "Unknown character ", cur), 
            ctx->source
        )
    );
    tok(1, Error);

    #undef tok
    #undef cur
    #undef peek
    #undef is_cur
    #undef is_peek
}

function Lexer fly_lex(Allocator *alloc, FlyContext *ctx)
{
    var lexer = (Lexer)
    {
        .source = ctx->source,
        .alloc = alloc,
        .tokens = vector(TokenVector, alloc),

        .curLoc = 0,
    };

    var tok = (Token){ .type = TokenKind_Error };
    while(tok.type != TokenKind_EndOfInput)
    {
        tok = fly_lex_one(&lexer, ctx);
        TokenVector_push(&lexer.tokens, tok);
    }

    return lexer;
}