#pragma once

#include <revolution/types.h>

class GSparticle;

// Particle effect.
// size: 0x68
class Unk8004DE88 {
public:
    /* 0x00 */ u8 _unk00[0x34];
    /* 0x34 */ u32 _34; // flags, bit 0: in use
    /* 0x38 */ void *_38;
    /* 0x3C */ void *_3c;
    /* 0x40 */ GSparticle *_40;
    /* 0x44 */ u32 _44; // fsys ID in GScache
    /* 0x48 */ u32 _48; // file ID in GScache
    /* 0x4C */ f32 _4c;
    /* 0x50 */ u32 _50; // handle, a new one for each use
    /* 0x54 */ u32 _54;
    /* 0x58 */ u32 _58;
    /* 0x5C */ f32 _5c;
    /* 0x60 */ f32 _60;
    /* 0x64 */ f32 _64;

    Unk8004DE88();
    ~Unk8004DE88();

    void fn_8004DF4C();
    void fn_8004DF78();
    BOOL fn_8004E234(u32 fsysId, u32 fileId, BOOL addRef);
    void fn_8004E354(s32 sizeClass, f32 scale);
    void fn_8004E5D4(f32 deltaTime);
    void fn_8004E678(BOOL left, BOOL right);
    void fn_8004E7C8(f32 delay);
};

f32 fn_8004E49C(s32 sizeClass, f32 scale);
void fn_8004E920();
