#pragma once

#include "gs/GScolor.hpp"

#include <revolution/types.h>

class GStexture;

// The four corners of an element. The positions hold the x of each corner, then the y of each corner; the texture
// coordinates hold the pairs.
// size: 0x20
struct Unk802540F8_38 {
    /* 0x00 */ f32 _00;
    /* 0x04 */ f32 _04;
    /* 0x08 */ f32 _08;
    /* 0x0C */ f32 _0C;
    /* 0x10 */ f32 _10;
    /* 0x14 */ f32 _14;
    /* 0x18 */ f32 _18;
    /* 0x1C */ f32 _1C;

    f32 &operator[](s32 index) {
        return (&_00)[index];
    }
};

// An element of a layout file. fn_802520C4 passes a copy of it to the second callback of the layout.
// size: 0x2C
struct Unk8025402C {
    /* 0x00 */ u16 _0;
    /* 0x02 */ u8 _2; // red
    /* 0x03 */ u8 _3; // green
    /* 0x04 */ u8 _4; // blue
    /* 0x05 */ u8 _5; // alpha
    /* 0x06 */ u16 _6;
    /* 0x08 */ s16 _8; // index of a texture of the layout, -1 for none
    /* 0x0A */ u16 _A;
    /* 0x0C */ f32 _C;
    /* 0x10 */ f32 _10;
    /* 0x14 */ f32 _14;
    /* 0x18 */ f32 _18;
    /* 0x1C */ f32 _1C;
    /* 0x20 */ Unk802540F8_38 *_20; // texture coordinates, NULL for the whole texture
    /* 0x24 */ f32 *_24;            // x, y, width and height, or the x and y of each corner when _A has 0x8000
    /* 0x28 */ u32 _28;
};

// The text of an element, returned by fn_8025402C and fn_80253E8C for id 5.
// size: 0xC
struct Unk80250F18_88 {
    /* 0x0 */ const u16 *_0;
    /* 0x4 */ GScolor<u8> _4;
    /* 0x8 */ u8 _8;
    /* 0x9 */ u8 _9;
    /* 0xA */ u16 _A;
};

// An element ready to be drawn. fn_80252BE4 fills it, and fn_80253124 passes it to the third callback of the layout.
// size: 0x98
struct Unk802540F8 {
    /* 0x00 */ u16 _00;
    /* 0x02 */ u16 _02;
    /* 0x04 */ u16 _04;
    /* 0x06 */ u16 _06;
    /* 0x08 */ s32 _08;
    /* 0x0C */ Unk8025402C _0c;
    // The positions on the screen. The callbacks index them, 80250F18 and 80253FEC copy them as a structure.
    union {
        /* 0x38 */ f32 _38[8];
        /* 0x38 */ Unk802540F8_38 _38Corners;
    };
    /* 0x58 */ Unk802540F8_38 _58; // texture coordinates
    /* 0x78 */ Unk80250F18_88 _78;
    /* 0x84 */ GStexture *_84;
    /* 0x88 */ u32 _88;
    /* 0x8C */ u8 _unk8C[0xC];
};
