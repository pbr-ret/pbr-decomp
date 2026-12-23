#pragma once

#include <revolution/types.h>

typedef void (*Unk80225E94)(u32 floorId, u32);

// Callbacks of a floor. The objects are in a list, in the order of the floor ids.
// size: 0x1C
struct Unk80225E44 {
    Unk80225E44(u32 floorId, Unk80225E94 arg1, Unk80225E94 arg2, Unk80225E94 arg3);
    ~Unk80225E44();

    /* 0x00 */ u32 _00; // 1: call the object at _18, 0: call the functions
    /* 0x04 */ u32 _04; // floor id
    /* 0x08 */ Unk80225E94 _08;
    /* 0x0C */ Unk80225E94 _0C;
    /* 0x10 */ Unk80225E94 _10;
    /* 0x14 */ Unk80225E44 *_14; // next
    /* 0x18 */ void *_18;
};
