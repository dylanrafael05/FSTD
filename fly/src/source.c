#include "fly/source.h"
#include "flic/allocator.h"
#include "flic/files.h"
#include <stdio.h>

function Source Source_read_from(Allocator *alloc, String filename)
{
    var temp = temp_allocator(filename.len);

    let filename_copy = String_copy(&temp, filename);

    FILE *file = fopen(filename_copy.ptr, "r");
    if(!file)
    {
        panic("Unable to open provided source file %s.", filename_copy.ptr);
    }

    let content = File_read_as_string(alloc, file);

    fclose(file);
    Allocator_free(&temp);

    return (Source)
    {
        .contents = content,
        .filename = filename
    };
}

function Source Source_literal(String contents)
{
    return (Source)
    {
        .contents = contents,
        .filename = str("<literal>")
    };
}