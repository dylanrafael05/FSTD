#pragma once

#include "flic/enum.h"
#include "flic/string.h"
#include "source.h"

define_enum(
    DiagnosticLevel, Diag,
    enum_values(
        Note,
        Warning,
        Error,
        Fatal
    )
)

typedef struct Diagnostic
{
    DiagnosticLevel level;
    String message;
    Source source;
    // TODO: add location information here
}
Diagnostic;

#define VectorT Diagnostic
#include "flic/vector.h"

function Diagnostic Diagnostic_new(DiagnosticLevel level, String message, Source source);

function Diagnostic Diagnostic_note(String message, Source source);
function Diagnostic Diagnostic_warn(String message, Source source);
function Diagnostic Diagnostic_err(String message, Source source);
function Diagnostic Diagnostic_fatal(String message, Source source);