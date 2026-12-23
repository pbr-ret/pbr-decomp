#pragma once

#include ".unsorted/80050324.hpp"
#include "gs/GScolor.hpp"
#include "gs/GSmath.hpp"

#include <revolution/types.h>

class GSlight;
class GSnull;
struct Unk80036F88;

// A light for objects, whose values can be animated.
// size: 0x174
class Unk8004F4D4 {
public:
    /* 0x000 */ GSlight *_00;
    /* 0x004 */ GScolor<f32> _04;                     // color, 0 to 255
    /* 0x014 */ GSvec _14;                            // position
    /* 0x020 */ GSvec _20;                            // direction
    /* 0x02C */ Unk80036F88 *_2c[8];                  // objects that the light is set in
    /* 0x04C */ eftseq::AnimNode<f32> _4c[6];         // animate _14 and _20
    /* 0x124 */ eftseq::AnimNode<GScolor<f32> > _124; // animates _04
    /* 0x160 */ s32 _160;                             // type of the light, or -1
    /* 0x164 */ GSvec _164;                           // rotation in radians
    /* 0x170 */ bool _170;                            // whether the light is on

    void fn_8004F62C(s32 type);
    void fn_8004FA38(bool on);
    void fn_8004FA7C(Unk80036F88 *object);
    void fn_8004FB10();
    void fn_8004FBB0(Unk80036F88 *object);
    void fn_8004FC14(GSnull *parent, u32 flags);
    void fn_8004FCE0(const GSvec &position);
    void fn_8004FD5C(const GSvec &position, f32 duration, u32 easing);
    void fn_8004FDF8(const GSvec &direction);
    void fn_8004FE58(const GSvec &direction, f32 duration, u32 easing);
    void fn_8004FEF4(const GScolor<u8> &color);
    void fn_8004FF8C(const GScolor<u8> &color, f32 duration, u32 easing);
    void fn_80050020(const GSvec &rotation);
};

// size: 0x8
class Unk8004F424 {
public:
    /* 0x0 */ u32 _0;
    /* 0x4 */ Unk8004F4D4 *_4;

    Unk8004F4D4 *fn_8004F4C4();
};

Unk8004F424 *fn_8004F41C();
