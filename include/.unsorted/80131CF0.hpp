#pragma once

#include <revolution/types.h>

struct Unk80058EA0;
struct Unk8015F6E0;
struct Unk8025402C;
struct Unk802540F8;

// The screen that lists the records of a team: its battles and the Colosseums it cleared.
// size: 0xB0
struct Unk80131CF0 {
    /* 0x00 */ void *_00[16]; // files of the layouts
    /* 0x40 */ s16 _40[16];   // handles of the layouts, -1 for none
    /* 0x60 */ s32 _60;       // entry given by fn_80253F6C, -1 for none
    /* 0x64 */ Unk8015F6E0 *_64;
    /* 0x68 */ Unk80058EA0 *_68;
    /* 0x6C */ s32 _6c;    // mode, 0 or 1
    /* 0x70 */ s32 _70;    // state of fn_8013213C, 0 when the screen is closed
    /* 0x74 */ u8 _74[16]; // 1 when a file is requested, 2 when it is loaded
    /* 0x84 */ u8 _84;     // channel of the Wii Remote
    /* 0x86 */ u16 _86;    // first line shown
    /* 0x88 */ u16 _88;    // first line to show when the animation _8c starts
    /* 0x8A */ u16 _8a;    // number of lines
    /* 0x8C */ u16 _8c;
    /* 0x90 */ u32 _90;     // last button
    /* 0x94 */ u16 _94[13]; // kind of each line, 0xFFFF for none
    /* 0xAE */ u16 _ae;     // number of lines of _94
};

/* 0x8063D568 */ extern Unk80131CF0 *lbl_8063D568;

void fn_80131CF0();
void fn_80131E48(s32 mode, Unk80058EA0 *team);
BOOL fn_80131FC4();
void fn_80131FD8(u32, u32, u32 arg2);
void fn_8013213C(f32);
void fn_80132700();
void fn_8013271C(s16 handle, Unk8025402C *element);
void fn_80132810(s16 handle, Unk802540F8 *element);
void fn_80132B28(s16 handle, Unk8025402C *element);
void fn_80132B94(s16 handle, Unk802540F8 *element);
void fn_80132C04(s16 handle, Unk8025402C *element);
void fn_80132CCC(s16 handle, Unk802540F8 *element);
void fn_80132D6C();
u32 fn_8013314C(u16 *arg0, u8 group, u8 length);
void fn_801332E8(u32 arg0);
void fn_80133344();
u32 fn_8013373C();
u32 fn_80133B84();
u32 fn_80135568(u16 *arg0, u16 *arg1);
u16 fn_80136604(u32 arg0);
BOOL fn_801371A8(u32 arg0);
void fn_80137448();
u32 fn_8013A51C();
BOOL fn_8013A6CC();
BOOL fn_8013A818(u8 index);
