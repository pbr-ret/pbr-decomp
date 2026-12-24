#pragma once

#include <revolution/types.h>

struct Unk8025402C;
struct Unk802540F8;

// A line of a category of the shop, or a gift.
// size: 0xC
struct Unk8013A930_054 {
    /* 0x0 */ u32 _0; // price
    /* 0x4 */ u16 _4; // message with the name, 0 for none
    /* 0x6 */ u8 _unk6[0x1];
    /* 0x7 */ u8 _7;  // whether it can be bought
    /* 0x8 */ u16 _8; // bit n: element 9 + n of layout 6 is shown bright
    /* 0xA */ u16 _A; // index in its category
};

// The shop and the gifts to the DS. lbl_80482CE0 is the only object.
// size: 0x710
struct Unk8013A930 {
    /* 0x000 */ BOOL _000;      // 0 for the shop, 1 for the gifts
    /* 0x004 */ void *_004[13]; // files of the layouts
    /* 0x038 */ s16 _038[13];   // handles of the layouts, -1 for none
    /* 0x054 */ Unk8013A930_054 _054[0x80];
    /* 0x654 */ s32 _654;     // number of lines of _054
    /* 0x658 */ s32 _658[10]; // number of lines of each category
    /* 0x680 */ s32 _680;     // index of the callbacks, from fn_80253F6C
    /* 0x684 */ u32 _684;     // 0x4000 until the end, then 0xC000
    /* 0x688 */ s32 _688;     // button or category, see fn_8013B2EC; 99 for the gifts
    /* 0x68C */ s32 _68C;     // current button of the list of categories, 0 for the return
    /* 0x690 */ u32 _690;     // state of fn_8013D0F0
    /* 0x694 */ u8 _unk694[0x4];
    /* 0x698 */ u32 _698; // money at the start
    /* 0x69C */ u32 _69C; // money
    /* 0x6A0 */ s32 _6A0;
    /* 0x6A4 */ s32 _6A4; // layout whose animation state 46 waits for
    /* 0x6A8 */ u32 _6A8; // state after 46 or 47
    /* 0x6AC */ s32 _6AC; // title of the screen: a category, or -1 to -5
    /* 0x6B0 */ s32 _6B0; // first line shown, minus 1
    /* 0x6B4 */ u16 _6B4; // last button of the list
    /* 0x6B6 */ u16 _6B6;
    /* 0x6B8 */ s32 _6B8; // number of lines to scroll in the next frame
    /* 0x6BC */ s32 _6BC;
    /* 0x6C0 */ BOOL _6C0;   // whether layout 5 plays animation 0 or 1, the scrolling of the list
    /* 0x6C4 */ s32 _6C4;    // current line of _054
    /* 0x6C8 */ u16 _6C8;    // Unk8013A930_054::_8 of the current line
    /* 0x6CA */ u8 _6CA;     // whether there are lines before
    /* 0x6CB */ u8 _6CB;     // whether there are lines after
    /* 0x6CC */ s32 _6CC;    // current button of the list
    /* 0x6D0 */ s32 _6D0;    // current button of the page of a line
    /* 0x6D4 */ s32 _6D4;    // page of the explanation, 0 to 5
    /* 0x6D8 */ u32 _6D8;    // help message, 0 for none
    /* 0x6DC */ s32 _6DC;    // window of the help message
    /* 0x6E0 */ s32 _6E0;    // frames left in state 47
    /* 0x6E4 */ BOOL _6E4;   // whether state 47 waits for a button
    /* 0x6E8 */ u32 _6E8;    // frames left to send the gift
    /* 0x6EC */ s32 _6EC;    // frames before the gift can be stopped
    /* 0x6F0 */ s32 _6F0;    // state of fn_8013EE8C
    /* 0x6F4 */ s32 _6F4;    // frames since the start of the session
    /* 0x6F8 */ s32 _6F8;    // number of sessions
    /* 0x6FC */ u8 _6FC[13]; // whether each layout is closing
    /* 0x709 */ u8 _unk709[0x7];
};

void fn_8013A930();
void fn_8013A9BC();
void fn_8013AEE0(BOOL arg0);
void fn_8013AF6C();
BOOL fn_8013B030();
u32 fn_8013B03C();
u16 fn_8013B048(const u16 *data, int size);
void fn_8013B094(void *data, int size);
void fn_8013B2D8(s32 arg0, u32 message);
u32 fn_8013B2EC(s32 value, int kind);
void fn_8013B478(s16 handle, Unk802540F8 *element);
void fn_8013B550(s16 handle, Unk8025402C *element);
void fn_8013B66C(s16 handle, Unk802540F8 *element);
void fn_8013B768(s16 handle, Unk8025402C *element);
void fn_8013B820(s16 handle, Unk802540F8 *element);
void fn_8013B9C8(s16 handle, Unk8025402C *element);
void fn_8013BA8C(s16 handle, Unk802540F8 *element);
void fn_8013BD3C(s16 handle, Unk8025402C *element);
void fn_8013BE0C(s16 handle, Unk802540F8 *element);
void fn_8013BF80(s16 handle, Unk8025402C *element);
void fn_8013BF84(s16 handle, Unk802540F8 *element);
void fn_8013C3AC(s16 handle, Unk8025402C *element);
void fn_8013C434(s16 handle, Unk802540F8 *element);
void fn_8013C59C(s16 handle, Unk8025402C *element);
void fn_8013C6E4(s16 handle, Unk802540F8 *element);
void fn_8013C75C(s16 handle, Unk8025402C *element);
void fn_8013C7E4(s16 handle, Unk802540F8 *element);
void fn_8013C8D4(s16 handle, Unk8025402C *element);
void fn_8013CAF0(s16 handle, Unk802540F8 *element);
void fn_8013CAF4(s32 layout, u32 arg1, u32 arg2, u32 arg3);
void fn_8013CB5C(s32 layout);
void fn_8013CBCC(s32 layout);
void fn_8013CC50();
void fn_8013CCC8(s32 layout, u32 state);
void fn_8013CCFC(s32 frameCount, u32 state);
void fn_8013CD30();
void fn_8013CDD4(s32 category);
s32 fn_8013CF60(s32 offset);
BOOL fn_8013CF84(s32 category, s32 index);
void fn_8013D004(BOOL arg0);
void fn_8013D0F0(f32);
void fn_8013EE50();
BOOL fn_8013EE8C(int arg0);
