#include "fly/token.h"

function void Token_fmt(const Token *self, Formatter *fmtr)
{
    Formatter_write(
        fmtr, 
        TokenKind_to_str(self->type), "[", self->content, "]"
    );

    if(self->type == TokenKind_Integer)
    {
        Formatter_write(fmtr, "(", self->Integer.value, ")");
    }
    else if(self->type == TokenKind_Float)
    {
        Formatter_write(fmtr, "(", self->Float.value, ")");
    }
    else if(self->type == TokenKind_String)
    {
        Formatter_write(fmtr, "(", self->String.value, ")");
    }
}