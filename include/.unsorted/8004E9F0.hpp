#pragma once

#include ".unsorted/80050324.hpp"
#include "gs/GScolor.hpp"
#include "gs/GSmath.hpp"

#include <revolution.h>

class Decal;
struct Unk801FB80C;

// Color of an entry of 801E0810, fixed or animated; one belongs to 8004D724.
// size: 0x50
class Unk8004E9F0 {
public:
    /* 0x00 */ Unk801FB80C *_00;
    /* 0x04 */ GScolor<f32> _04;
    /* 0x14 */ eftseq::AnimNode<GScolor<f32> > _14; // moves _04

    Unk8004E9F0();
    ~Unk8004E9F0();

    void fn_8004EA94();
    void fn_8004EAD8(const GXColor *in, GScolor<f32> *out);
    void fn_8004EB44(const GScolor<f32> *in, GXColor *out);
    void fn_8004EBA0(GXColor *color);
    void fn_8004EC0C(GXColor *color, u32 easing, f32 duration);
    void fn_8004ECD8();
    void fn_8004ECE0(f32 deltaTime);
};

// One of the decals of Unk8004F0BC.
// size: 0x8
class Unk8004ED4C {
public:
    /* 0x0 */ bool _0; // in use
    /* 0x4 */ Decal *_4;

    Unk8004ED4C();
    ~Unk8004ED4C();

    void fn_8004EDB0();
    bool fn_8004EE68();
    bool fn_8004EE70(u32 fsysId, u32 fileId, const GSvec &position, const GSvec2 &size, f32 duration);
    void fn_8004EFE4(f32 deltaTime);
};

// Decals shown for a time, and the textures they can have; one belongs to 8004D724.
// size: 0x184
class Unk8004F0BC {
public:
    // size: 0x8
    struct Unk_100 {
        /* 0x0 */ u32 _0; // fsys id, 0 for a free slot
        /* 0x4 */ u32 _4; // file id
    };

    /* 0x000 */ Unk8004ED4C _000[32];
    /* 0x100 */ Unk_100 _100[16];
    /* 0x180 */ f32 _180; // duration of the next decals

    Unk8004F0BC();

    void fn_8004F12C();
    u32 fn_8004F190(u32 fsysId, u32 fileId);
    u32 fn_8004F1D8(u32 texture, const GSvec &position, const GSvec2 &size);
    void fn_8004F2A4(f32 deltaTime);
    void fn_8004F300();
};
