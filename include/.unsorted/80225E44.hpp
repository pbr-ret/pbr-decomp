#pragma once

#include ".unsorted/80226364.hpp"

#include <revolution/types.h>

typedef void (*Unk80225E94)(u32 id, u32 arg1);

// TODO Entry of a list sorted by id (lbl_8063F630). It gives an id either a module or three callbacks.
// size: 0x1C
class Unk80225E44 {
public:
    Unk80225E44(u32 id, gsapi::FloorModuleInterface *module);
    Unk80225E44(u32 id, Unk80225E94 arg1, Unk80225E94 arg2, Unk80225E94 arg3);
    ~Unk80225E44();

private:
    /* 0x00 */ u32 _00; // 1 with a module, 0 with callbacks
    /* 0x04 */ u32 _04;
    /* 0x08 */ Unk80225E94 _08;
    /* 0x0C */ Unk80225E94 _0C;
    /* 0x10 */ Unk80225E94 _10;
    /* 0x14 */ Unk80225E44 *_14;
    /* 0x18 */ gsapi::FloorModuleInterface *_18;
};
