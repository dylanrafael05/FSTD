#pragma once

#include "core.h"
#include "allocator.h"
#include "string.h"
#include <stdio.h>

function String File_read_as_string(Allocator *alloc, FILE *file);