#pragma once

#include <revolution/dvd.h>
#include <revolution/types.h>

// The library is C code.
extern "C" {
BOOL PackArgs(void *addr, s32 argc, char *argv[]);
void Run(void *entryPoint);
void Callback(s32 result, DVDCommandBlock *block);
}
