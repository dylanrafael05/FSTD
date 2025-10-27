#pragma once

#include "flic/allocator.h"
#include "source.h"
#include "diagnostics.h"

typedef struct FlyContext
{
    Allocator *alloc;
    Source source;
    DiagnosticVector diagnostics;
}
FlyContext;