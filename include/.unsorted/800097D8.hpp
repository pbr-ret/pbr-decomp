#pragma once

#include ".unsorted/8039A068.hpp"

#include <revolution/mem.h>
#include <revolution/os.h>
#include <revolution/tpl.h>
#include <revolution/types.h>
#include <revolution/wpad.h>

class HomeButtonListener;

// TODO Opens the HOME menu, or shows its icon for a moment when the menu is not allowed.
// size: 0xD4
struct Unk800097D8 {
    Unk800097D8();

    /* 0x00 */ u8 _00; // set once the files are loaded
    /* 0x01 */ u8 _01; // set while the menu is open
    /* 0x02 */ u8 _02; // set in 16:9
    /* 0x03 */ u8 _03;
    /* 0x04 */ u8 _04;
    /* 0x05 */ u8 _05;
    /* 0x06 */ u8 _06;
    /* 0x07 */ u8 _07;
    /* 0x08 */ u8 _08;
    /* 0x09 */ u8 _unk09[3];
    /* 0x0C */ u8 _0C; // set while the icon is shown
    /* 0x0D */ u8 _0D;
    /* 0x0E */ s8 _0E;     // 0: the icon fades in, 1: stays, 2: fades out
    /* 0x10 */ OSTick _10; // start of the step of _0E
    /* 0x14 */ u8 _14;     // alpha of the icon
    /* 0x18 */ f32 _18;    // volume of the group 2 before the menu opened
    /* 0x1C */ TPLPalette *_1C;
    /* 0x20 */ Unk80009E04 _20;
    /* 0x60 */ Unk8039A258 _60[WPAD_MAX_CONTROLLERS];
    /* 0xA0 */ MEMAllocator _A0;
    /* 0xB0 */ s32 _B0[WPAD_MAX_CONTROLLERS]; // WPADProbe results
    /* 0xC0 */ u32 _C0[WPAD_MAX_CONTROLLERS]; // WPAD device types
    /* 0xD0 */ HomeButtonListener *_D0;
};

u8 fn_800097D8();
u8 fn_800097F0();
void fn_80009808(u8 arg0);
u32 fn_8000981C();
u32 fn_80009838();
BOOL fn_80009854();
void fn_800098FC(BOOL arg0);
void fn_800099EC(Unk800097D8 *obj, u8 arg1);
void fn_80009A78(Unk800097D8 *obj);
void fn_80009B44(Unk800097D8 *obj, u8 alpha);
u8 fn_80009D78(Unk800097D8 *obj);
u8 fn_80009D94(Unk800097D8 *obj);
s32 fn_80009DB0(s32 arg0, s32 arg1);
void fn_80009DC8(Unk800097D8 *obj);
void fn_80009E04(Unk800097D8 *obj, Unk80009E04 *info);
void fn_8000A008(Unk800097D8 *obj);
void fn_8000A060(Unk800097D8 *obj);
void fn_8000A0F0(Unk800097D8 *obj);
void fn_8000A54C(Unk800097D8 *obj);
void fn_8000A72C(Unk800097D8 *obj, HomeButtonListener *arg1);
Unk800097D8 *fn_8000A734();
void fn_8000A73C();
void fn_8000A77C();
void fn_8000A790();
