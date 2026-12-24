#pragma once

#include <revolution/types.h>

// The screen that shows the names of the two sides for 7.5 seconds, or until a button is pressed.
// size: 0x28
struct Unk801581B8 {
    /* 0x00 */ f64 _00;   // time when the state became 2, in seconds
    /* 0x08 */ void *_08; // layout file
    /* 0x0C */ s32 _0C;   // index of the callbacks of the screen, or -1
    /* 0x10 */ u8 _10;
    /* 0x12 */ s16 _12; // handle of the layout, or -1
    /* 0x14 */ const u16 *_14;
    /* 0x18 */ s32 _18;       // title, 0 to 3
    /* 0x1C */ u8 _1C;        // state
    /* 0x1D */ u32 _1D_7 : 1; // set while the sound plays
    /* 0x1E */ u8 _unk1E[0xA];
};

void fn_801581B8();
void fn_80158208(s32 arg0, const u16 *arg1, u8 arg2);
void fn_801582DC();
void fn_80158364();
BOOL fn_80158438();
