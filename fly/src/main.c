#include "flic/allocator.h"
#include "flic/format.h"
#include "fly/context.h"
#include "fly/source.h"
#include "fly/token.h"
#include "fly/lexer.h"
#include <stdarg.h>
#include <inttypes.h>

int main()
{
    var alloc = heap_allocator();

    var source = Source_literal(str(
        "100 + 1 + fn(0)\n"
        "a == [b = c] {d + _d + d0d + 0.0 + 0..0}"
    ));

    var ctx = (FlyContext)
    {
        .alloc = &alloc,
        .diagnostics = DiagnosticVector_empty(&alloc),
        .source = source
    };

    var lexer = fly_lex(&alloc, &ctx);

    print_fmt("Tokens:\n");
    for(var i = cast(usize) 0; i < lexer.tokens.len; i++)
    {
        let tok = *Vector_get(lexer.tokens, i);
        print_fmt("\t", fmt_arg(Token_fmt, tok), "\n");
    }

    Allocator_free(&alloc);
}