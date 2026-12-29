// Not in the imported sources: written from the original binary.
#include ".unsorted/801CA0F4.hpp"

#include "cstdio"
#include "file_struct.h"

// The original unit has exception tables, although the library is compiled without exceptions.
#pragma exceptions on

// TODO Same behaviour as rewind.
void fn_801CA0F4(FILE *file) {
    file->state.error = 0;
    _fseek(file, 0, 0);
    file->state.error = 0;
}
