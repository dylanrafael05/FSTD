#include "fly/ast.h"
#include "flic/format_util.h"
#include <inttypes.h>

function void fmt_indent(Formatter *fmtr, u32 depth)
{
    Formatter_write(fmtr, fmt_util_repeat(mfmt_arg("\t"), depth));
}

function void Expr_fmt_depth(const Expr *self, Formatter *fmtr, u32 depth)
{
    fmt_indent(fmtr, depth);

    if(self == nullptr)
    {
        Formatter_write(fmtr, "<null>\n");
        return;
    }

    Formatter_write(fmtr, 
        ExprKind_to_str(self->type), ":\n");

    fmt_indent(fmtr, depth + 1);

    if(self->type == ExprKind_IntLiteral)
    {
        Formatter_write(fmtr, self->IntLiteral.value, "\n");
    }
    else if(self->type == ExprKind_FloatLiteral)
    {
        Formatter_write(fmtr, self->FloatLiteral.value, "\n");
    }
    else if(self->type == ExprKind_Variable)
    {
        Formatter_write(fmtr, self->Variable.value, "\n");
    }
    else if(self->type == ExprKind_UnaryOperator)
    {
        Formatter_write(fmtr, UnaryOperator_to_str(self->UnaryOperator.op), "\n");
        
        Expr_fmt_depth(self->UnaryOperator.operand, fmtr, depth + 1);
    }
    else if(self->type == ExprKind_BinaryOperator)
    {
        Formatter_write(fmtr, BinaryOperator_to_str(self->BinaryOperator.op), "\n");

        Expr_fmt_depth(self->BinaryOperator.lhs, fmtr, depth + 1);
        Expr_fmt_depth(self->BinaryOperator.rhs, fmtr, depth + 1);
    }
    else 
    {
        Formatter_write(fmtr, "<error>\n");
    }
}

function void AST_fmt_depth(const AST *self, Formatter *fmtr, u32 depth)
{
    if(self == nullptr)
    {
        fmt_indent(fmtr, depth);
        Formatter_write(fmtr, "<null>\n");

        return;
    }

    if(self->type == ASTKind_Group)
    {
        fmt_indent(fmtr, depth);
        Formatter_write(fmtr, "AST Group:\n");

        for(u32 i = 0; i < self->Group.elements.len; i++)
        {
            let child = Vector_get(self->Group.elements, i);
            AST_fmt_depth(child, fmtr, depth + 1);
        }
    }
    else if(self->type == ASTKind_Expr)
    {
        Expr_fmt(&self->Expr.expr, fmtr);
    }
}

function void Expr_fmt(const Expr *self, Formatter *fmtr)
{
    Expr_fmt_depth(self, fmtr, 0);
}

function void AST_fmt(const AST *self, Formatter *fmtr)
{
    AST_fmt_depth(self, fmtr, 0);
}