#pragma once

#include ".unsorted/8021D0E0.hpp"
#include "gs/GScolor.hpp"
#include "gs/GSmath.hpp"

#include <revolution.h>

class GSobject;

// Name known from RTTI.
// size: 0x28
class Needles : public GSeffect {
public:
    /* 0x10 */ GSobject *_10;
    /* 0x14 */ u32 _14;
    /* 0x18 */ GScolor<u8> _18;
    /* 0x1C */ GSvec2 _1c;
    /* 0x24 */ u32 _24;

    Needles(GSobject *object, u32 arg1);
};
