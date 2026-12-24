// Imported from SMGCommunity/Petari (CC0), src/RVL_SDK/os/OSExec.c
#include ".unsorted/8026BB40.hpp"

#include <cstring>
#include <revolution/dvd.h>
#include <revolution/os.h>

#define BOOT_ARGS_SIZE 0x2000

extern "C" {

// Static variable of OSExec.c.
/* 0x8063FAA4 */ extern volatile BOOL Prepared;

BOOL PackArgs(void *addr, s32 argc, char *argv[]) {
    s32 numArgs;
    char *bootInfo2;
    char *ptr;
    char **list;
    u32 i;

    bootInfo2 = (char *)addr;
    memset(bootInfo2, 0, BOOT_ARGS_SIZE);

    if (argc == 0) {
        *(u32 *)&bootInfo2[8] = 0;
    } else {
        numArgs = argc;
        ptr = bootInfo2 + BOOT_ARGS_SIZE;
        while (--argc >= 0) {
            ptr -= (strlen(argv[argc]) + 1);
            strcpy(ptr, argv[argc]);
            argv[argc] = (char *)(ptr - bootInfo2);
        }

        list = (char **)(bootInfo2 + ((ptr - bootInfo2) & ~3));
        list -= numArgs + 1;

        for (i = 0; i < numArgs + 1; i++) {
            list[i] = argv[i];
        }

        *(s32 *)(list - 1) = numArgs;
        *(u32 *)&bootInfo2[8] = (u32)((char *)(list - 1) - bootInfo2);
    }

    return TRUE;
}

// clang-format off
asm void Run(register void *entryPoint) {
    fralloc
    bl      ICFlashInvalidate
    sync
    isync
    mtctr   entryPoint
    bctr
    frfree
    blr
}
// clang-format on

void Callback(s32 result, DVDCommandBlock *block) {
    Prepared = TRUE;
}

} // extern "C"
