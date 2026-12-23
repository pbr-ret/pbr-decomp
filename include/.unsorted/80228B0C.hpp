#pragma once

#include "gs/GSthread.hpp"

#include <revolution/types.h>

struct Unk80025390;

namespace gsapi {
class GSfloor;
}

// size: 0x8
struct Unk80228B0C_20 {
    /* 0x0 */ u32 mFsysId; // 0 if unused
    /* 0x4 */ u32 mFileId;
};

// A floor, with its script and thread.
// size: 0x224
struct Unk80228B0C {
    /* 0x000 */ u32 _00; // id of the thread
    /* 0x004 */ u32 _04; // id of the floor
    /* 0x008 */ u32 _08;
    /* 0x00C */ u32 _0C;
    /* 0x010 */ u8 _10; // set when the floor is entered
    /* 0x011 */ u8 _11; // set when the floor is left
    /* 0x014 */ Unk80025390 *_14;
    /* 0x018 */ u32 _18;
    /* 0x01C */ GSthreadHandle *_1C;
    /* 0x020 */ Unk80228B0C_20 _20[64]; // files to free
    /* 0x220 */ u32 _220;

    Unk80228B0C();

    void fn_80228B48();
    Unk80025390 *fn_80228B84();
    void fn_80228B8C();
    void fn_80228BC0();
    void fn_80228BD4();
    void fn_80228BE8();
    u32 fn_80228BF8();
    void fn_80228C24(u32 floorId);
    void fn_80228C34(u32 id);
    void fn_80228C50(u32 x, u32 y);
    void fn_80228C5C();
    void fn_80228C70();
    void fn_80228C84();
    void fn_80228CF8();
};

// The stack of the floors.
// size: 0xC
struct Unk80228D38 {
    /* 0x0 */ Unk80228B0C *_00;
    /* 0x4 */ u32 _04; // index of the current floor
    /* 0x8 */ u32 _08; // number of floors

    Unk80228D38(u32 count);
    ~Unk80228D38();

    Unk80228B0C *fn_80228E44(u32 floorId);
    Unk80228B0C *fn_80228EAC();
    s32 fn_80228EF4();
    gsapi::GSfloor *fn_80228F80();
    u32 fn_80228FC0();
    void fn_80228FD4(u32 value);
    void fn_80228FEC(u32 x, u32 y);
    void fn_80229000(u32 id);
    void fn_80229044();
    void fn_80229098();

    Unk80228B0C *getCurrent() const {
        return &_00[_04];
    }
};
