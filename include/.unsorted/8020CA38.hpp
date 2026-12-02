#pragma once

#include "gs/GSmath.hpp"

// A translation/rotation/scale transform. fn_8020B9A4 and fn_8020FE14 build
// them on the stack.
struct Unk8020D130 {
    /* 0x00 */ GSvec mTranslation;
    /* 0x0C */ GSquat mRotation;
    /* 0x1C */ GSvec mScale;
    // size: 0x28
};

void fn_8020D130(Unk8020D130 *dst, Unk8020D130 *parent, Unk8020D130 *local);
