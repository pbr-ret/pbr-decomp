#pragma once

#include "gs/GScolor.hpp"

#include <revolution.h>

struct _UnkHierModuleClass_1;
class GScamera;
class GSobject;

// TODO The parts of a trainer model: 10 slots with up to 5 objects each.
// size: 0x6D0
struct Unk8003E910 {
    /* 0x000 */ u8 _000;
    /* 0x001 */ u8 _001;
    /* 0x002 */ u8 _002;
    /* 0x003 */ u8 _003;
    /* 0x004 */ u32 _004;
    /* 0x008 */ u8 _unk008[0x6C8];

    Unk8003E910();
    ~Unk8003E910();
};

// TODO Name; clears every slot, without freeing anything
void fn_8003E9A0(Unk8003E910 *arg0);
// TODO Name; frees the objects of every slot
void fn_8003EAB0(Unk8003E910 *arg0);
// TODO Name; loads the parts of trainer model arg1; parts has 10 entries and may be NULL
BOOL fn_8003F29C(Unk8003E910 *arg0, u32 arg1, u32 arg2, s8 arg3, u8 *parts, u32 arg5);
// TODO Name; selects part of slot
BOOL fn_8003F528(Unk8003E910 *arg0, u32 slot, u32 part);
// TODO Name; selects the part of all 10 slots
BOOL fn_8003F604(Unk8003E910 *arg0, u8 *parts);
BOOL fn_8003F6F4(Unk8003E910 *arg0, GSobject *object, bool arg2);
// TODO Name; adds the objects of every slot to the render list of arg1, or removes them
void fn_8003FD78(Unk8003E910 *arg0, _UnkHierModuleClass_1 *arg1, BOOL add);
// TODO Name; sets or clears flag 1 of the objects of every slot
void fn_8003FEF0(Unk8003E910 *arg0, BOOL set);
// TODO Name; GSobject::fn_801F620C for the objects of every slot
void fn_8003FF5C(Unk8003E910 *arg0, const GScolor<u8> &color);
// TODO Name; GSobject::fn_801F6194 for the objects of every slot
void fn_8003FFD8(Unk8003E910 *arg0, const GScolor<u8> &color);
// TODO Name; sets the camera of the objects of every slot
void fn_80040054(Unk8003E910 *arg0, GScamera *camera);
