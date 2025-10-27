#include "flic/files.h"
#include "flic/string_builder.h"

function String File_read_as_string(Allocator *alloc, FILE *file)
{
    constexpr usize ChunkSize = 256;
    char buffer[ChunkSize] = {0};

    var output = StringBuilder_empty(alloc);

    while(true)
    {
        let read = fread(
            buffer, 
            ChunkSize,
            ChunkSize, 
            file);

        StringBuilder_push_many(&output, String_new(buffer, read));

        if(read != ChunkSize)
            break;
    }

    let result = String_copy(alloc, StringBuilder_slice(&output));
    StringBuilder_free(&output);

    return result;
}