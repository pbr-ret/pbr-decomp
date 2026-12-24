#pragma once

#include "gs/GScolor.hpp"

#include <revolution.h>

struct _UnkHierModuleClass_1;
class GScamera;
class GSmaterial;
class GSobject;

// The files that fn_8003F29C has to load. Both lists end with 0.
// size: 0x1A0
struct Unk8003E854 {
    /* 0x000 */ u32 _000;     // number of ids in _008
    /* 0x004 */ u32 _004;     // number of ids in _0D4
    /* 0x008 */ u32 _008[51]; // every file
    /* 0x0D4 */ u32 _0D4[51]; // the files that are not cached, each one once
};

// An object or a material of a part.
// size: 0x20
struct Unk8003EDEC {
    // The model or material file and the texture file in use
    /* 0x00 */ u32 _00;
    /* 0x04 */ u32 _04;
    // Node or mesh of the trainer that the object or the material goes to
    /* 0x08 */ u8 _08;
    // The model or material file and the texture file that fn_8003F6F4 will use
    /* 0x0C */ u32 _0C;
    /* 0x10 */ u32 _10;
    /* 0x14 */ GSobject *_14;
    /* 0x18 */ GSmaterial *_18;
    /* 0x1C */ const char *_1C; // name of the material that _18 replaces
};

// One of the 10 slots of a trainer model.
// size: 0xAC
struct Unk8003E9A0 {
    /* 0x00 */ bool _00;  // fn_8003F6F4 has to create the objects
    /* 0x01 */ u8 _01;    // selected part, or 0xFF
    /* 0x04 */ u32 _04;   // fsys id
    /* 0x08 */ u8 _08[4]; // nodes of the trainer that the part hides, or 0xFF
    /* 0x0C */ Unk8003EDEC _0C[5];
};

// TODO The parts of a trainer model: 10 slots with up to 5 objects each.
// size: 0x6D0
struct Unk8003E910 {
    /* 0x000 */ bool _000;
    /* 0x001 */ u8 _001;
    /* 0x002 */ bool _002; // files are being loaded
    /* 0x003 */ s8 _003;
    /* 0x004 */ u32 _004; // row of the table lbl_8063CE34._28
    /* 0x008 */ u32 _008;
    // A texture of the trainer: the mesh, the fsys id and the file id
    /* 0x00C */ struct {
        /* 0x0 */ u16 _0;
        /* 0x4 */ u32 _4;
        /* 0x8 */ u32 _8;
    } _00C;
    /* 0x018 */ Unk8003E9A0 _018[10];

    Unk8003E910();
    ~Unk8003E910();
};

// TODO Name; empties the list
void fn_8003E854(Unk8003E854 *list);
// TODO Name; adds a file to the list
void fn_8003E86C(Unk8003E854 *list, u32 fileId, BOOL load);
u32 fn_8003E8F8(Unk8003E854 *list);
u32 *fn_8003E900(Unk8003E854 *list);
u32 *fn_8003E908(Unk8003E854 *list);
// TODO Name; clears every slot, without freeing anything
void fn_8003E9A0(Unk8003E910 *arg0);
// TODO Name; frees the objects of every slot
void fn_8003EAB0(Unk8003E910 *arg0);
// TODO Name; the texture of the material file fileId for the variant _003, or 0
u32 fn_8003EBCC(Unk8003E910 *arg0, u32 fileId);
// TODO Name; finds the texture _00C and adds it to the list, returns its file id or 0
u32 fn_8003ECA4(Unk8003E910 *arg0, s32 model, u32 fsysId, Unk8003E854 *list);
// TODO Name; prepares the files of a part, and loads them when list is NULL
void fn_8003EDEC(Unk8003E910 *arg0, s32 rowIndex, Unk8003E9A0 *slot, BOOL arg3, Unk8003E854 *list);
// TODO Name; loads the parts of trainer model arg1; parts has 10 entries and may be NULL
BOOL fn_8003F29C(Unk8003E910 *arg0, u32 arg1, u32 arg2, s8 arg3, u8 *parts, u32 arg5);
void fn_8003F51C(u32 arg0, u32 arg1, u32 arg2);
// TODO Name; selects part of slot
BOOL fn_8003F528(Unk8003E910 *arg0, u32 slot, u32 part);
// TODO Name; selects the part of all 10 slots
BOOL fn_8003F604(Unk8003E910 *arg0, u8 *parts);
// TODO Name; creates the objects of the parts that changed and attaches them to the trainer
BOOL fn_8003F6F4(Unk8003E910 *arg0, GSobject *object, bool arg2);
// TODO Name; adds the objects of every slot to the render list of arg1, or removes them
void fn_8003FD78(Unk8003E910 *arg0, _UnkHierModuleClass_1 *arg1, BOOL add);
void fn_8003FE04(Unk8003E910 *arg0, u16 arg1, u16 arg2, u16 arg3, u16 arg4);
// TODO Name; sets or clears flag 1 of the objects of every slot
void fn_8003FEF0(Unk8003E910 *arg0, BOOL set);
// TODO Name; GSobject::fn_801F620C for the objects of every slot
void fn_8003FF5C(Unk8003E910 *arg0, const GScolor<u8> &color);
// TODO Name; GSobject::fn_801F6194 for the objects of every slot
void fn_8003FFD8(Unk8003E910 *arg0, const GScolor<u8> &color);
// TODO Name; sets the camera of the objects of every slot
void fn_80040054(Unk8003E910 *arg0, GScamera *camera);
