#include "flic/format.h"

typedef struct FormatUtil_Repeat
{
    FormatArg arg;
    usize count;
}
FormatUtil_Repeat;

function void FormatUtil_Repeat_fmt(const FormatUtil_Repeat *self, Formatter *fmtr);

#define fmt_util_repeat(arg_val, count_val) \
    fmt_arg(FormatUtil_Repeat_fmt, ((FormatUtil_Repeat){ .arg = (arg_val), .count = (count_val) }))