#pragma once

#include "gs/GSmath.hpp"

#include <revolution.h>

class GSnull;
class GSparticle;

// TODO An entry of the particle pool of unit 8004D724.
// size: 0x68
struct Unk8004DF4C {
    /* 0x00 */ u8 _unk00[0x34];
    /* 0x34 */ u32 _34;
    /* 0x38 */ u8 _unk38[0x8];
    /* 0x40 */ GSparticle *_40;
    /* 0x44 */ u32 _44;
    /* 0x48 */ u32 _48;
    /* 0x4C */ f32 _4C;
    /* 0x50 */ u32 _50;
    /* 0x54 */ u32 _54; // texture of the decals, set by fn_8004E780
    /* 0x58 */ u32 _58;
    /* 0x5C */ u8 _unk5C[0xC];
};

// TODO Name; frees the particle
void fn_8004DF78(Unk8004DF4C *entry);
// TODO Name; creates the particle from a file of the disc
BOOL fn_8004E044(Unk8004DF4C *entry, const char *name);
// TODO Name; attaches the particle to a node
void fn_8004E168(Unk8004DF4C *entry, GSnull *parent, u32 inheritFlags);
// TODO Name; creates the particle from a cached file
BOOL fn_8004E234(Unk8004DF4C *entry, u32 fsysId, u32 fileId, BOOL arg3);
// TODO Name; scales the particle by scale times the factor of a size class (1 to 6)
void fn_8004E354(Unk8004DF4C *entry, s32 sizeClass, f32 scale);
// TODO Name; scale times the factor of a size class (1 to 6)
f32 fn_8004E49C(s32 sizeClass, f32 scale);
// TODO Name; position of the particle, or zero
GSvec fn_8004E504(Unk8004DF4C *entry);
// TODO Name; moves the particle to a position
void fn_8004E540(Unk8004DF4C *entry, const GSvec &position, f32 duration, u32 easing);
// TODO Name; chooses the viewports that show the particle
void fn_8004E678(Unk8004DF4C *entry, BOOL arg1, BOOL arg2);
// TODO Name; the particle leaves a decal with this texture where it hits the field, until fn_8004E794
void fn_8004E780(Unk8004DF4C *entry, u32 texture);
void fn_8004E794(Unk8004DF4C *entry);
// TODO Name; starts the particle after delay
void fn_8004E7C8(Unk8004DF4C *entry, f32 delay);
