#pragma once

#include ".unsorted/8021D0E0.hpp"
#include "gs/GScolor.hpp"
#include "gs/GSmath.hpp"

#include <revolution.h>

class GSobject;
class GStexture;

// Name known from RTTI.
// size: 0x28
class Needles : public GSeffect {
public:
    /* 0x10 */ GSobject *_10;
    /* 0x14 */ GStexture *_14;
    /* 0x18 */ GScolor<u8> _18;
    /* 0x1C */ GSvec2 _1c;
    /* 0x24 */ u32 _24;

    Needles(GSobject *object, GStexture *texture);

    /* 0x18 */ virtual ~Needles();

    // TODO Name
    void set_18(const GScolor<u8> &value) {
        _18 = value;
    }
};
