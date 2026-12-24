#pragma once

#include ".unsorted/8015AAF0.hpp"
#include "gs/GScolor.hpp"
#include "gs/GSmath.hpp"

#include <revolution/types.h>

class GStexture;
struct GSvertexFormat;

// A text ID: the table and the entry that hold its text.
// size: 0x4
struct Unk80249D38_D38 {
    /* 0x0 */ u16 _00; // table
    /* 0x2 */ u16 _02; // entry, from 1
};

// A vertex of a strip of triangles.
// size: 0x6
struct Unk80249D38_Vertex {
    /* 0x0 */ s16 _0; // position, in 1/32
    /* 0x2 */ s16 _2;
    /* 0x4 */ u16 _4 : 8; // texel
    /* 0x5 */ u16 _5 : 8;
};

// The shape of a glyph: strips of triangles, then the same shape as line strips.
// size: >= 0xC
struct Unk80249D38_D40_8 {
    /* 0x0 */ s16 _0; // left, in 1/32
    /* 0x2 */ s16 _2; // right
    /* 0x4 */ s16 _4;
    /* 0x6 */ s16 _6;
    /* 0x8 */ u16 _8;    // number of strips
    /* 0xA */ u16 _A[1]; // for each strip, the number of vertices and the vertices
};

// A glyph made of polygons.
// size: 0xC
struct Unk80249D38_D40 {
    /* 0x0 */ u16 _0;                // UTF-16 unit
    /* 0x4 */ u32 _4;                // size of the shape, 0 for none
    /* 0x8 */ Unk80249D38_D40_8 *_8; // NULL for none
};

// size: 0x8
struct Unk80249D38_D44 {
    /* 0x0 */ s16 _0; // left
    /* 0x2 */ s16 _2; // right
    /* 0x4 */ s16 _4;
    /* 0x6 */ s16 _6;
};

// size: 0x8
struct Unk80249D38_D94_4 {
    /* 0x0 */ const u8 *_0; // pixels, two in a byte, NULL until a file has the glyph
    /* 0x4 */ u8 _4;        // width
    /* 0x5 */ u8 _5;        // first row
    /* 0x6 */ u8 _6;        // row after the last one
    /* 0x7 */ u8 _7;        // row of the base line
};

// The glyphs of a bitmap font.
// size: 0xA004
struct Unk80249D38_D94 {
    /* 0x0000 */ u8 _0;
    /* 0x0001 */ u8 _1;
    /* 0x0002 */ u8 unk2[2];
    /* 0x0004 */ Unk80249D38_D94_4 _4[0x1000];
    /* 0x8004 */ u16 _8004[0x1000]; // for each glyph, one bit for each font file that has had it
};

// A glyph in a font file. The offset of its pixels is not aligned.
// size: 0xA
struct Unk8024AA80_8 {
    /* 0x0 */ u16 _0; // UTF-16 unit
    /* 0x2 */ u8 _2;  // width
    /* 0x3 */ u8 _3;  // first row, from 1
    /* 0x4 */ u8 _4;  // last row
    /* 0x5 */ u8 _5;  // base line, from 1
    /* 0x6 */ u16 _6[2];
};

// A font in a font file.
// size: >= 0x12
struct Unk8024AA80 {
    /* 0x0 */ u8 unk0[4];
    /* 0x4 */ s16 _4; // number of glyphs
    /* 0x6 */ u8 _6;
    /* 0x7 */ u8 _7;
    /* 0x8 */ Unk8024AA80_8 _8[1]; // _4 of them
};

typedef void (*Unk80249D38Callback0)(Unk8015AAF0 *track);
typedef void (*Unk80249D38Callback1)(s32 id, const void *data);
typedef u32 (*Unk80249D38Callback2)(s32 id);

// The texts of the game: the tables of texts, the bitmap fonts with a cache of their glyphs in a texture, the font made
// of polygons, and the texts on screen.
struct Unk80249D38 {
    /* 0x00000 */ GStexture *_00[2];
    /* 0x00008 */ u8 _08; // texture of this frame
    /* 0x00009 */ u8 unk00009[3];
    /* 0x0000C */ const u8 *_0C[256][2]; // pixels of the glyph in each cell of the two textures
    /* 0x0080C */ u16 _80C[256][2];      // position of each cell
    /* 0x00C0C */ u8 _C0C[256];          // cells in use in this frame
    /* 0x00D0C */ GStexture *_D0C;       // corner of the window of a text
    /* 0x00D10 */ GStexture *_D10;       // edge
    /* 0x00D14 */ GStexture *_D14;       // middle
    /* 0x00D18 */ GSvertexFormat *_D18;
    /* 0x00D1C */ GSvertexFormat *_D1C;
    /* 0x00D20 */ GSvertexFormat *_D20;
    /* 0x00D24 */ GSvertexFormat *_D24;
    /* 0x00D28 */ u8 unk00D28[4];
    /* 0x00D2C */ u16 *_D2C; // glyph of each UTF-16 unit, 0xFFFF for none
    /* 0x00D30 */ u32 _D30;
    /* 0x00D34 */ u32 _D34; // number of text IDs
    /* 0x00D38 */ Unk80249D38_D38 *_D38;
    /* 0x00D3C */ u16 _D3C; // number of glyphs made of polygons
    /* 0x00D40 */ Unk80249D38_D40 *_D40;
    /* 0x00D44 */ Unk80249D38_D44 *_D44;
    /* 0x00D48 */ GScolor<u8> _D48;
    /* 0x00D4C */ GScolor<u8> _D4C;
    /* 0x00D50 */ GScolor<u8> _D50;
    /* 0x00D54 */ s16 _D54; // space between two glyphs, in 1/32
    /* 0x00D58 */ GStexture *_D58;
    /* 0x00D5C */ f32 _D5C;
    /* 0x00D60 */ f32 _D60;
    /* 0x00D64 */ f32 _D64;
    /* 0x00D68 */ f32 _D68;
    /* 0x00D6C */ s16 _D6C[10]; // line height of each font
    /* 0x00D80 */ u16 _D80[10]; // height of each font
    /* 0x00D94 */ Unk80249D38_D94 _D94[10];
    /* 0x64DBC */ u8 *_64DBC;
    /* 0x64DC0 */ Unk80249D38Callback0 _64DC0;
    /* 0x64DC4 */ Unk80249D38Callback1 _64DC4;
    /* 0x64DC8 */ Unk80249D38Callback2 _64DC8;
    /* 0x64DCC */ Unk8024AA80 *_64DCC[8][10]; // the ten fonts of each font file
    /* 0x64F0C */ u8 _64F0C[8];
    /* 0x64F14 */ const void *_64F14[8]; // font files
    /* 0x64F34 */ u32 *_64F34[8];        // tables of texts
    /* 0x64F54 */ u32 _64F54[8];         // number of each table
    /* 0x64F74 */ u32 _64F74[8];         // language of each table
    /* 0x64F94 */ Unk8015AAF0 _64F94[8]; // texts on screen
    // size: 0x654B4

    ~Unk80249D38();

    void fn_80249D38(const u16 *glyphs,
                     u32 *messageIndex,
                     Unk80249D38Callback0 arg2,
                     Unk80249D38Callback1 arg3,
                     Unk80249D38Callback2 arg4,
                     u16 *heights,
                     const s16 *lineHeights);
    void fn_8024A464(void *file);
    s32 fn_8024A758(void *file);
    s32 fn_8024A978();
    void fn_8024AA80(Unk8024AA80 *table, u32 font, u8 slot);
    void fn_8024AB50(const void *file);
    void fn_8024AB88(s32 slot);
    void fn_8024AD04();
    s32 fn_8024AE58(u32 *file);
    s32 fn_8024AEC0();
    void fn_8024AFA4(const void *file);
    void fn_8024AFDC(s32 slot);
    const void *fn_8024AFFC(u32 textID);
    u32 fn_8024B084(u32 textID, u8 arg1, u8 arg2);
    u32 fn_8024B11C(const void *text, u8 arg1, u8 arg2);
    u32 fn_8024B180(Unk8015AAF0 *track, u8 font, s16 arg2, u8 arg3, u8 arg4, s32 arg5, s32 arg6, s32 arg7, u8 arg8);
    s16 fn_8024B364(u32 textID, u16 *arg1);
    void fn_8024B3D4();
    u32 fn_8024B440(u32 textID);
    BOOL fn_8024B4B0(u32 textID);
    u32 fn_8024B4B4(u32 textID, s32 x, s32 y, s16 width, s16 height, u32 color, u8 arg6, u8 arg7, s16 arg8);
    u32 fn_8024B8FC(const u16 *text, u32 arg1, s32 x, s32 y, s16 width, s16 height, u32 color);
    void fn_8024B9C4(Unk8015AAF0 *track, const void *arg1, const void *arg2);
    BOOL fn_8024BB74(u32 textID);
    void fn_8024BC58();
    void fn_8024BEA4(Unk8015AAF0 *track);
    void fn_8024BED0(u32 slot);
    void fn_8024C19C(u32 slot);
    void fn_8024C42C(u32);
    void fn_8024C430(u32);
    void fn_8024C434(u32);
    void fn_8024C438(u32);
    void fn_8024C43C(u32);
    void fn_8024C440(Unk8015AAF0 *track);
    void fn_8024C504(Unk8015AAF0 *track);
    u8 *fn_8024D228(s32 x, s32 y);
    void fn_8024D270(Unk8015AAF0 *track, u16 glyph);
    u32 fn_8024D918(const u16 *text, s32 x, s32 y, u16 scale, const GScolor<u8> &color, u8 flags, BOOL arg6);
    void fn_8024E7F8(u16 code, s16 dx, s16 dy, s16 scale, u8 flags, BOOL arg5);
    void fn_8024F86C(u32 index, GScolor<u8> color);
    void fn_8024F8C8(GStexture *texture, f32 u, f32 v, f32 uScale, f32 vScale);
    void fn_8024F958(u8 spacing);
    u8 fn_8024F964();
    void fn_8024F970(Unk8015AAF0 *track, u8 font);
    void fn_8024F9B8(Unk8015AAF0 *track, s8 arg1);
    void fn_8024F9C4(Unk8015AAF0 *track);
    void fn_8024FA5C(Unk8015AAF0 *track);
    void fn_8024FA74(Unk8015AAF0 *track);
    void fn_8024FC4C();
    void *fn_8024FF3C(u32 size);
    void fn_8024FF4C(void *block);
    void fn_8024FF60(u16 *src, u16 *dst);
    bool fn_80250670(f32 left, f32 right, f32 top, f32 bottom);
};

/* lbl_80497FEC */ extern Unk80249D38 lbl_80497FEC;

bool fn_8024A410(u32 textID);
void fn_8024C4C0(u16 code);
void fn_8024E338(
    s16 *outline, const GSvec2 &position, const GScolor<u8> &color, const GSvec2 &scale, const GSvec2 &offset);
void fn_8024FFC4(const u16 *glyphs,
                 u32 *messageIndex,
                 Unk80249D38Callback0 arg2,
                 Unk80249D38Callback1 arg3,
                 Unk80249D38Callback2 arg4,
                 u16 *heights,
                 const s16 *lineHeights);
void fn_8025004C(void *file);
void fn_8025005C(void *file);
void fn_8025006C(u32 *file);
void fn_8025007C(void *file);
void fn_8025008C(void *file);
u32 fn_8025009C(u32 message, s32 x, s32 y, s16 arg3, s16 arg4, u32 color, u8 arg6, s16 arg7);
void fn_80250134(u32 message, s32 x, s32 y, s16 arg3, s16 arg4, u32 color);
void fn_802501AC(const u16 *text, u32 arg1, s32 x, s32 y, s16 arg4, s16 arg5, u32 color);
void fn_80250220(u32 message, s32 x, s32 y, s16 arg3, s16 arg4, u32 color);
void fn_802502BC();
void fn_802502C8();
u32 fn_802502D4(u32 value);
BOOL fn_802502E4(u32 value);
const u16 *fn_802502F4(u32 textID);
void fn_8025032C(Unk8015AAF0 *track);
void *fn_8025033C(u32 size);
void fn_80250360(void *block);
void fn_80250370(Unk8015AAF0 *track, u8 font);
void fn_80250388(Unk8015AAF0 *track);
u32 fn_80250398(u32 key, u8 flag, u8 arg2);
u32 fn_802503B8(const void *text, u8 arg1, u8 arg2);
s16 fn_802503D8(u32 key, u16 *out);
void fn_802503F0(Unk8015AAF0 *track);
void fn_80250400(Unk8015AAF0 *track, const void *arg1, const void *arg2);
void fn_80250420(const u16 *text, s16 x, s16 y, GScolor<u8> color, f32 scale, u8 arg5);
void fn_802504A0(u32 message, s16 x, s16 y, GScolor<u8> color, f32 scale, u8 arg5);
u16 fn_80250560(const u16 *text, f32 scale);
u32 fn_80250584(const u16 *text, f32 scale);
void fn_802505F0(u32 index, GScolor<u8> color);
void fn_80250644(GStexture *texture, f32 arg1, f32 arg2, f32 arg3, f32 arg4);
void fn_80250654(u8 arg0);
u8 fn_80250664();
void fn_80250ECC(f32 arg0);
void fn_80250ED4();
