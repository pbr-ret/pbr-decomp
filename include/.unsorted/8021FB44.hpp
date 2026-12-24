#pragma once

#include ".unsorted/8021D0E0.hpp"
#include "gs/GSmath.hpp"

#include <revolution.h>

class GStexture;

// Name known from RTTI.
// size: 0x78
class Decal : public GSeffect {
public:
    /* 0x10 */ GStexture *_10;
    /* 0x14 */ GSvec _14; // position
    /* 0x20 */ GSvec _20; // normal; fn_80220504 sets the two other axes from it
    /* 0x2C */ GSvec _2c;
    /* 0x38 */ GSvec _38;
    /* 0x44 */ f32 _44;
    /* 0x48 */ GSvec2 _48; // size
    /* 0x50 */ u8 _unk50[0x20];
    /* 0x70 */ f32 _70; // time left, set to _74 when the effect starts
    /* 0x74 */ f32 _74; // duration

    Decal(GStexture *texture);

    /* 0x08 */ virtual bool _unkVirtual_1();
    /* 0x0C */ virtual void _unkVirtual_2();
    /* 0x10 */ virtual bool _unkVirtual_3(f32 deltaTime);
    /* 0x14 */ virtual void _unkVirtual_4(GScamera *camera);
    /* 0x18 */ virtual ~Decal();

    // TODO Name; sets _20 to the normal, and _2c and _38 to the two axes of the plane
    void fn_80220504(const GSvec &normal);
};
