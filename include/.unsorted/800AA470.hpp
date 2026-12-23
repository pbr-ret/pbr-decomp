#pragma once

#include ".unsorted/800559D4.hpp"

#include <revolution/types.h>

class GSrender;
class GStexture;
struct GSvertexFormat;
struct Unk8025402C;
struct Unk802540F8;

// The scene that edits a text, or the profile of the player.
// size: 0x504
struct Unk8047C1F8 {
    // The layouts and their handles. lbl_8040F450 tells which ones each mode uses.
    /* 0x000 */ void *_000[32];
    /* 0x080 */ s16 _080[32];
    // Indexes of the callbacks given to fn_80253F6C, or -1.
    /* 0x0C0 */ s32 _0c0;
    /* 0x0C4 */ s32 _0c4;
    /* 0x0C8 */ u32 _0c8;       // state of the input, 0 once it ends
    /* 0x0CC */ u32 _0cc;       // last button, given by fn_80059A6C or set by the inputs
    /* 0x0D0 */ u32 _0d0;       // mode of the scene, 0 once it ends
    /* 0x0D4 */ u32 _0d4;       // step of the mode
    /* 0x0D8 */ u16 *_0d8;      // edited text
    /* 0x0DC */ u16 *_0dc;      // text given to fn_800AA508
    /* 0x0E0 */ u16 _0e0;       // largest length of the edited text
    /* 0x0E2 */ u8 _0e2;        // kind of the input, given to fn_800AAE4C
    /* 0x0E4 */ u32 _0e4;       // page of keys
    /* 0x0E8 */ u32 _0e8;       // key that is selected first
    /* 0x0EC */ u32 _0ec;       // enabled buttons
    /* 0x0F0 */ u32 _0f0;       // key whose characters are shown, or -1 for the digits
    /* 0x0F4 */ u8 _0f4;        // length of the edited text
    /* 0x0F6 */ u16 _0f6[0x40]; // edited text when the caller gives none
    /* 0x176 */ u8 _176;        // cursor
    /* 0x177 */ u16 _177_7 : 1; // the text is empty
    /* 0x177 */ u16 _177_6 : 1; // the cursor is at the start
    /* 0x177 */ u16 _177_5 : 1; // the cursor is at the end
    /* 0x177 */ u16 _177_4 : 1; // the text is full
    /* 0x177 */ u16 _177_3 : 1; // the text only has spaces
    /* 0x177 */ u16 _177_2 : 1; // the input was cancelled
    /* 0x177 */ u16 _177_1 : 1;
    /* 0x177 */ u16 _177_0 : 1;  // the cursor is on the character 0xFEDC
    /* 0x178 */ u16 _178_15 : 1; // the text is not edited yet
    /* 0x178 */ u16 _178_14 : 1;
    /* 0x178 */ u16 _178_13_0 : 14;
    /* 0x17A */ u16 _17a; // first row that is shown
    /* 0x17C */ u16 _17c; // the same after the scrolling
    /* 0x17E */ u16 _17e; // number of rows
    /* 0x180 */ u16 _180; // row that is pointed at, from 1
    /* 0x182 */ u16 _182;
    /* 0x184 */ int _184; // language of the default names
    /* 0x188 */ f32 _188; // offset of the layouts 0 and 1
    /* 0x18C */ u8 _unk18C[0x4];
    /* 0x190 */ Unk80058EA0_548 _190; // edited profile
    /* 0x248 */ Unk80058EA0_548 _248; // the profile before the edition
    /* 0x300 */ u16 _300[0x100];      // rows of lbl_8063CE34._34 or regions, in the order they are listed
    /* 0x500 */ u16 _500;             // number of countries in _300
    /* 0x502 */ u8 _502;              // index in lbl_8063D504 of the shown part of the world
};

/* 0x8047C1F8 */ extern Unk8047C1F8 lbl_8047C1F8;
/* 0x8063D500 */ extern Unk8047C1F8 *lbl_8063D500;

void fn_800AA470();
void fn_800AA508(int arg0, u16 *arg1, int arg2);
void fn_800AAE2C(s32 arg0);
void fn_800AAE4C(u32 arg0, u16 *text, BOOL arg2, BOOL arg3, BOOL arg4);
void fn_800AB9EC();
BOOL fn_800ABAE8();
void fn_800ABAFC(f32 deltaTime);
void fn_800ACD60(f32 deltaTime);
void fn_800AF058(f32 deltaTime);
void fn_800AF21C(f32 deltaTime);
void fn_800AFE90(f32 deltaTime);
void fn_800B09A8(f32 deltaTime);
void fn_800B0C88(f32 deltaTime);
void fn_800B0F10();
void fn_800B0F44(s16 handle, Unk8025402C *element, u32 message, u16 *text, BOOL arg4);
void fn_800B0FFC(s16 handle, Unk8025402C *element, u16 arg2, BOOL arg3);
void fn_800B10C4(s16 handle, Unk8025402C *element);
void fn_800B18B0(s16 handle, Unk802540F8 *element);
void fn_800B1E40(s16 handle, Unk8025402C *element);
void fn_800B25F0(s16 handle, Unk802540F8 *element);
void fn_800B2D00(s16 handle, Unk8025402C *element);
void fn_800B326C(s16 handle, Unk802540F8 *element);
void fn_800B345C(s16 handle, Unk8025402C *element);
void fn_800B3A10(s16 handle, Unk802540F8 *element);
void fn_800B3BA8(s16 handle, Unk8025402C *element);
void fn_800B3FC8(s16 handle, Unk802540F8 *element);
void fn_800B40E0(s16 handle);
void fn_800B4108(s16 handle, Unk8025402C *element);
void fn_800B4404(s16 handle, Unk802540F8 *element);
void fn_800B45A4(s16 handle, Unk8025402C *element);
void fn_800B48BC(s16 handle, Unk802540F8 *element);
void fn_800B49B4(s16 handle, Unk8025402C *element);
void fn_800B4CC0(s16 handle, Unk802540F8 *element);
void fn_800B4DD8(s16 handle, Unk8025402C *element);
void fn_800B4F5C(s16 handle, Unk802540F8 *element);
void fn_800B501C(s16 handle, Unk8025402C *element);
void fn_800B50FC(s16 handle, Unk802540F8 *element);
void fn_800B519C(s16 handle, Unk8025402C *element);
void fn_800B527C(s16 handle, Unk802540F8 *element);
void fn_800B5324(s16 handle, Unk8025402C *element);
void fn_800B5770(s16 handle, Unk802540F8 *element);
void fn_800B58C8(s16 handle, Unk8025402C *element);
void fn_800B5EA8(s16 handle, Unk802540F8 *element);
void fn_800B6000(s16 handle, Unk8025402C *element);
void fn_800B6834(s16 handle, Unk802540F8 *element);
void fn_800B6A4C(s16 handle, Unk8025402C *element);
void fn_800B6BDC(s16 handle, Unk802540F8 *element);
void fn_800B6CAC(s16 handle, Unk8025402C *element);
void fn_800B6ED4(s16 handle, Unk802540F8 *element);
void fn_800B7298(s16 handle, Unk8025402C *element);
void fn_800B7304(s16 handle, Unk802540F8 *element);
void fn_800B7374(s16 handle, Unk802540F8 *element);
void fn_800B73E4(s16 handle, Unk8025402C *element);
void fn_800B7480(s16 handle, Unk802540F8 *element);
void fn_800B75BC(s16 handle, Unk8025402C *element);
void fn_800B7664(s16 handle, Unk802540F8 *element);
void fn_800B7704(s16 handle);
void fn_800B7714(s16 handle, Unk802540F8 *element);
void fn_800B77F8(s16 handle, Unk8025402C *element);
void fn_800B78C0(s16 handle, Unk802540F8 *element);
void fn_800B7960(s16 handle, Unk8025402C *element);
void fn_800B7A24(s16 handle, Unk802540F8 *element);
void fn_800B7E74(u32 arg0);
void fn_800B8088(s16 handle, Unk802540F8 *element, u16 arg2);
void fn_800B8254(u16 arg0);
void fn_800B837C();
void fn_800B8484();
void fn_800B84F8();
void fn_800B86D4(s16 handle, Unk8025402C *element, u16 arg2);
void fn_800B87F4();
void fn_800B8A14();
void fn_800B8C64();
void fn_800B8D50();
BOOL fn_800B8E3C();
BOOL fn_800B8E50();
void fn_800B8FE0(u16 *text, s32 length, s32 arg2);
void fn_800B90E0(u16 *text, s32 length, s32 arg2);
void fn_800B91E8(u16 *text, s32 length);
void fn_800B9334(u16 *text, s32 length);
BOOL fn_800B9410();
void fn_800B9458();
BOOL fn_800B9494(s32 index);
void fn_800B94C8(s16 handle, Unk802540F8 *element, u16 arg2, u16 arg3);
void fn_800B98FC(GSrender *render, f32 x, f32 y);
void fn_800B990C(GSrender *render, f32 s, f32 t);
u16 fn_800B991C();
u16 fn_800B99F4();
void fn_800B9A64(s16 handle, Unk8025402C *element, s32 arg2, u16 *text, s32 arg4);
void fn_800B9A6C(s16 handle, Unk8025402C *element);
void fn_800B9AD0(s16 handle, Unk802540F8 *element);
BOOL fn_800B9BC8(u32 arg0);
u8 fn_800B9C4C(u16 rowIndex);
u8 fn_800B9D24(u16 rowIndex);
