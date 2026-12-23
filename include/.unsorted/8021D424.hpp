#pragma once

#include ".unsorted/8021D0E0.hpp"
#include "gs/GScolor.hpp"
#include "gs/GSmath.hpp"

#include <revolution.h>

class GSobject;

// Name known from RTTI.
// size: 0x70
class ModelBreak : public GSeffect {
public:
    /* 0x10 */ GSobject *_10;
    /* 0x14 */ u32 _14;
    /* 0x18 */ u32 _18;
    /* 0x1C */ u16 _1c;
    /* 0x1E */ u8 _1e;
    /* 0x1F */ u8 _1f;
    /* 0x20 */ u8 _20;
    /* 0x21 */ u8 _21;
    /* 0x24 */ f32 _24;
    /* 0x28 */ GScolor<u8> _28;
    /* 0x2C */ GSvec _2c;
    /* 0x38 */ GSvec _38;
    /* 0x44 */ f32 _44;
    /* 0x48 */ f32 _48;
    /* 0x4C */ f32 _4c;
    /* 0x50 */ f32 _50;
    /* 0x54 */ f32 _54;
    /* 0x58 */ f32 _58;
    /* 0x5C */ GSvec _5c;
    /* 0x68 */ f32 _68;
    // Duration
    /* 0x6C */ f32 _6c;

    ModelBreak(GSobject *object);

    /* 0x18 */ virtual ~ModelBreak();

    // TODO Names
    void set_28(const GScolor<u8> &value) {
        _28 = value;
    }

    void set_2c(const GSvec &value) {
        _2c = value;
    }

    void set_38(const GSvec &value) {
        _38 = value;
    }

    void set_4c(const GSvec &value) {
        _4c = value.x;
        _50 = value.y;
        _54 = value.z;
    }

    void set_5c(const GSvec &value) {
        _5c = value;
    }
};
