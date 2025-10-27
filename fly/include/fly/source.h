#pragma once

#include "flic/string.h"

typedef struct Source
{
    String contents;
    String filename;
}
Source;

function Source Source_read_from(Allocator *alloc, String filename);
function Source Source_literal(String contents);

typedef struct Location
{
    usize line;
    usize column;
    usize index;
}
Location;

typedef struct SourceLocation
{
    Source source;
    Location location;
}
SourceLocation;