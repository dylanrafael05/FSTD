#include "fly/diagnostics.h"

function Diagnostic Diagnostic_new(DiagnosticLevel level, String message, Source source)
{
    return (Diagnostic)
    {
        .level = level,
        .message = message,
        .source = source
    };
}

function Diagnostic Diagnostic_note(String message, Source source)
{
    return Diagnostic_new(Diag_Note, message, source);
}
function Diagnostic Diagnostic_warn(String message, Source source)
{
    return Diagnostic_new(Diag_Warning, message, source);
}
function Diagnostic Diagnostic_err(String message, Source source)
{
    return Diagnostic_new(Diag_Error, message, source);
}
function Diagnostic Diagnostic_fatal(String message, Source source)
{
    return Diagnostic_new(Diag_Fatal, message, source);
}