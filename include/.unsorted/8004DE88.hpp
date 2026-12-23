#pragma once

#include ".unsorted/80050324.hpp"
#include "gs/GSmath.hpp"

#include <revolution/types.h>

class GSnull;
class GSparticle;
class GSvolume;

// Particle effect. The base animates its position.
// size: 0x68
class Unk8004DE88 {
public:
    /* 0x00 */ eftseq::AnimNode<GSvec> _00; // moves _5c
    /* 0x34 */ u32 _34;                     // flags, bit 0: in use, bit 1: _3c is freed with the entry
    /* 0x38 */ void *_38;                   // file, when it does not come from GScache
    /* 0x3C */ void *_3c;                   // particle data
    /* 0x40 */ GSparticle *_40;
    /* 0x44 */ u32 _44; // fsys ID in GScache
    /* 0x48 */ u32 _48; // file ID in GScache
    /* 0x4C */ f32 _4c; // time left
    /* 0x50 */ u32 _50; // handle, a new one for each use
    /* 0x54 */ u32 _54; // decal left where the particles hit something
    /* 0x58 */ u32 _58; // frame of the last decal
    /* 0x5C */ GSvec _5c;

    Unk8004DE88();
    ~Unk8004DE88();

    void fn_8004DF4C();
    void fn_8004DF78();
    BOOL fn_8004E044(const char *name);
    void fn_8004E168(GSnull *node, u32 inheritFlags);
    BOOL fn_8004E234(u32 fsysId, u32 fileId, BOOL addRef);
    void fn_8004E354(s32 sizeClass, f32 scale);
    GSvec fn_8004E504();
    void fn_8004E540(const GSvec &position, u32 easing, f32 duration);
    void fn_8004E5D4(f32 deltaTime);
    void fn_8004E678(BOOL left, BOOL right);
    void fn_8004E780(u32 decal);
    void fn_8004E794();
    void fn_8004E7C8(f32 delay);
    void fn_8004E85C(GSvolume *volume, GSvec *hitNormal, GSvec *hitPos, f32 hitRatio);
};

f32 fn_8004E49C(s32 sizeClass, f32 scale);
void fn_8004E920();
