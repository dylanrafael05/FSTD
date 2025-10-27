#include "flic/allocator.h"
#include "flic/core.h"
#include "flic/adt.h"
#include "flic/format.h"

struct Expr;
struct AST;

// Declare all vector functions and types //
#define VectorT Expr, struct Expr
#define VectorDeclOnly
#include "flic/vector.h"

#define VectorT AST, struct AST
#define VectorDeclOnly
#include "flic/vector.h"

define_enum(
    BinaryOperator, BinOp,
    enum_values(
        Add,
        Sub,
        Mul,
        Div,
        Modulo,
        
        GEqual,
        Greater,
        LEqual,
        Less,
        Equal,
        NotEqual,

        BitAnd,
        BitOr,

        And,
        Or,
    )
)

define_enum(
    UnaryOperator, UnOp,
    enum_values(
        Neg,
        Not,
        Address,
        Deref
    )
)

define_adt(
    Expr, ExprKind,
    adt_fields(),
    adt_cases(
        adt_case(
            BinaryOperator,
            adt_field(BinaryOperator, op),
            adt_field(struct Expr *, lhs),
            adt_field(struct Expr *, rhs)
        ),
        adt_case(
            UnaryOperator,
            adt_field(UnaryOperator, op),
            adt_field(struct Expr *, operand)
        ),
        adt_case(IntLiteral, adt_field(u64, value)),
        adt_case(FloatLiteral, adt_field(f64, value)),
        adt_case(Variable, adt_field(String, value)),
        adt_case(Error)
    )
)

define_adt(
    AST, ASTKind,
    adt_fields(),
    adt_cases(
        adt_case(Expr, adt_field(Expr, expr)),
        adt_case(Group, adt_field(ASTVector, elements))
    )
)

// Now, actually define all vector functions and types //
#define VectorT Expr, struct Expr
#define VectorDefnOnly
#include "flic/vector.h"

#define VectorT AST, struct AST
#define VectorDefnOnly
#include "flic/vector.h"

function void AST_fmt(const AST *self, Formatter *fmtr);
function void Expr_fmt(const Expr *self, Formatter *fmtr);