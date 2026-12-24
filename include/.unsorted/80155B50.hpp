#pragma once

#include "gs/GSmath.hpp"

#include <revolution/types.h>

// TODO Shows Pokemon in front of the scene, with its own camera and light.
// size: 0x1F8
class Unk80155B50 {
public:
    Unk80155B50(const u32 *fileIds);
    ~Unk80155B50();

    BOOL fn_80155CBC(f32 x, f32 y, GSvec rotation, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, GSvec scale);
    BOOL fn_80156B60();
    BOOL fn_8015718C();

private:
    /* 0x000 */ u8 _unk000[0x1F8];
};

u32 fn_801577C4();
