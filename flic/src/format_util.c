#include "flic/format_util.h"

function void FormatUtil_Repeat_fmt(const FormatUtil_Repeat *self, Formatter *fmtr)
{
    for(u32 i = 0; i < self->count; i++)
        Formatter_write(fmtr, self->arg);
}