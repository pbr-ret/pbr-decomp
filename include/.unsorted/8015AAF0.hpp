#pragma once

#include <revolution/types.h>

// State of a text while 80249D38 lays it out or draws it: the text, where it starts, the font, and the position of the
// next glyph. A text can include up to eight others, each with its own state.
struct Unk8015AAF0 {
    /* 0x00 */ const void *_00; // text: UTF-16 units, 0xFFFF starts a control code
    /* 0x04 */ u32 _04;         // text ID, 0 when the slot is free, -1 for a text given by address
    /* 0x08 */ s32 _08;         // left
    /* 0x0C */ s32 _0C;         // top
    /* 0x10 */ s16 _10;         // width
    /* 0x12 */ s16 _12;         // height
    /* 0x14 */ u32 _14;         // color
    /* 0x18 */ u8 _18;          // font, 0 to 9
    /* 0x19 */ u8 _19;
    /* 0x1A */ u8 _1A; // alignment of a line: 1 or 3 right, 2 centered, else left
    /* 0x1B */ u8 _1B;
    /* 0x1C */ u16 _1C; // number of glyphs shown so far
    /* 0x1E */ s16 _1E; // frames between two glyphs, -1 to show the whole text at once
    /* 0x20 */ s16 _20; // frames left before the next glyph
    /* 0x22 */ s16 _22;
    /* 0x24 */ s16 _24;
    /* 0x26 */ s16 _26; // line height
    /* 0x28 */ u8 _28;  // selects the table that line heights come from
    /* 0x29 */ u8 unk29[3];
    /* 0x2C */ s32 _2C; // position of the next glyph
    /* 0x30 */ s32 _30;
    /* 0x34 */ s32 _34; // extra width of a glyph
    /* 0x38 */ s32 _38; // space between two glyphs
    /* 0x3C */ s32 _3C; // space between two lines
    /* 0x40 */ u32 _40; // color multiplied with that of the text
    /* 0x44 */ u8 _44;  // 1 for proportional glyphs, 0 for fixed ones
    /* 0x45 */ u8 unk45[3];
    // _34 to _44 when the text was opened
    /* 0x48 */ s32 _48;
    /* 0x4C */ s32 _4C;
    /* 0x50 */ s32 _50;
    /* 0x54 */ u32 _54;
    /* 0x58 */ u8 _58;
    /* 0x59 */ u8 _59; // 0 to draw at half size
    /* 0x5A */ u8 _5A; // 1 to draw, 0 to measure
    /* 0x5B */ u8 unk5B[1];
    /* 0x5C */ s32 _5C; // right and bottom of the measured text
    /* 0x60 */ s32 _60;
    /* 0x64 */ u8 _64; // 0 once the text has ended
    /* 0x65 */ u8 unk65[3];
    /* 0x68 */ Unk8015AAF0 *_68[8]; // included texts
    /* 0x88 */ u8 _88;              // number of included texts that have ended
    /* 0x89 */ u8 unk89[3];
    /* 0x8C */ u16 *_8C; // arguments of the control code
    /* 0x90 */ u16 _90;  // control code
    /* 0x92 */ u16 _92;  // number of arguments, set by the handler of the code
    /* 0x94 */ u16 _94;  // number of glyphs before the code
    /* 0x96 */ bool _96; // 0 when the handler stops the text for this frame
    /* 0x97 */ u8 unk97[1];
    /* 0x98 */ u8 _98; // style of the window behind the text
    /* 0x99 */ u8 unk99[0xB];
    // size: 0xA4 (allocation size in fn_8015AAF0)
};
