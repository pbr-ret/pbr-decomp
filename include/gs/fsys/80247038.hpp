#pragma once

#include <revolution/types.h>

// A set of file ids, with 0 after the last one.
// size: 0x8
class UnkClass1 {
public:
    /* 0x0 */ s32 mCapacity;
    /* 0x4 */ u32 *mFileIds;

    UnkClass1(u32 param1);
    ~UnkClass1();

    bool fn_802470E8();
    bool fn_80247110(u32 param1);
    u32 *fn_80247180();
    void fn_80247188(u32 param1);
    void fn_802471F4(u32 param1);
};
