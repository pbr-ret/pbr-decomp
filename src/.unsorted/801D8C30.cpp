// Imported from koopthekoopa/wii-ipl (CC0), libs/MetroTRK/src/Export/targsupp.c; one function for each entry point
#include "ppc/Export/targsupp.h"

#pragma force_active on

// The file is aligned to 16 bytes, its functions follow each other.
// clang-format off
#pragma function_align 16
asm u32 TRKAccessFile(u32, u32, u32*, u8*) {
    nofralloc
    twi 31, r0, 0
    blr
}

#pragma function_align 4
asm u32 TRKOpenFile(u32, u32, u32*, u8*) {
    nofralloc
    twi 31, r0, 0
    blr
}

asm u32 TRKCloseFile(u32, u32) {
    nofralloc
    twi 31, r0, 0
    blr
}

asm u32 TRKPositionFile(u32, u32, u32*, u8*) {
    nofralloc
    twi 31, r0, 0
    blr
}
// clang-format on
