#pragma once

#include ".unsorted/80253FEC.hpp"
#include "gs/GSmath.hpp"

#include <revolution/types.h>

struct GSchannelData;
class GSvertexFormat;

struct Unk80250F18;
typedef void (*Unk80250F18Callback)(Unk80250F18 *obj);
typedef void (*Unk80253F6CCallback0)(f32 deltaTime);
typedef void (*Unk80253F6CCallback1)();

// The three callbacks of a layout, called by fn_80251CC8, fn_802520C4 and fn_80253124.
typedef void (*Unk80253C38Callback0)(s16 handle);
typedef void (*Unk80253C38Callback1)(s16 handle, Unk8025402C *element);
typedef void (*Unk80253C38Callback2)(s16 handle, Unk802540F8 *element);

// A node of a layout file. Its elements are drawn with the matrix of the node, which its children inherit.
// size: 0xA0
struct Unk802519F4 {
    /* 0x00 */ u16 _0;
    /* 0x02 */ u8 _unk2[0x2];
    /* 0x04 */ u16 _4;           // number of elements
    /* 0x06 */ u16 _6;           // number of children
    /* 0x08 */ u16 *_8;          // for each animation, index of its channels in the layout, 0xFFFF for none
    /* 0x0C */ u16 *_C;          // for each element, index in the layout
    /* 0x10 */ Unk802519F4 *_10; // children
    /* 0x14 */ f32 _14;          // pivot
    /* 0x18 */ f32 _18;
    /* 0x1C */ u16 _1C; // draw order, from 0 to 31
    /* 0x1E */ u8 _unk1E[0x2];
    /* 0x20 */ f32 _20; // translation
    /* 0x24 */ f32 _24;
    /* 0x28 */ f32 _28; // rotation
    /* 0x2C */ f32 _2C; // scale
    /* 0x30 */ f32 _30;
    /* 0x34 */ u8 _unk34[0x60];
    /* 0x94 */ u16 _94; // flags, which of the above to apply
    /* 0x96 */ u8 _unk96[0xA];
};

// The channels that an animation of a layout has for one node.
// size: 0x20
struct Unk80250F18_04_14 {
    /* 0x00 */ u8 _unk00[0xA];
    /* 0x0A */ u16 _A; // number of channels of the node
    /* 0x0C */ GSchannelData *_C;
    /* 0x10 */ u16 _10; // number of channels of the elements
    /* 0x12 */ u8 _unk12[0x2];
    /* 0x14 */ GSchannelData *_14;
    /* 0x18 */ u8 _unk18[0x8];
};

// An animation of a layout.
// size: 0x14
struct Unk80250F18_04_18 {
    /* 0x00 */ f32 _0; // length
    /* 0x04 */ u16 _4; // flags, 0x8000 to loop
    /* 0x06 */ u8 _unk6[0x2];
    /* 0x08 */ void *_8;
    /* 0x0C */ u8 _unkC[0x8];
};

// The header of a layout file.
// size: 0x2C
struct Unk80250F18_04 {
    /* 0x00 */ u32 _0; // always 4
    /* 0x04 */ u16 _4; // flags, 0x8000 once the pointers are relocated
    /* 0x06 */ u16 _6; // number of _14
    /* 0x08 */ u16 _8; // number of elements
    /* 0x0A */ u16 _A; // number of textures
    /* 0x0C */ u16 _C;
    /* 0x0E */ u16 _0E; // number of animations
    /* 0x10 */ Unk802519F4 *_10;
    /* 0x14 */ Unk80250F18_04_14 *_14;
    /* 0x18 */ Unk80250F18_04_18 *_18;
    /* 0x1C */ Unk8025402C *_1C;
    /* 0x20 */ GStexture **_20;
    /* 0x24 */ u32 _24[2];
};

// A layout in use. Its index is the handle that the functions below take.
// size: 0xC0
struct Unk80250F18_08 {
    /* 0x00 */ Unk80250F18_04 *_00; // the file
    /* 0x04 */ s16 _04;             // handle, -1 when unused
    /* 0x06 */ u8 _06;              // 3 to free the layout in the next frame
    /* 0x07 */ u8 _07;              // layer, 0 to 2, or 3 to draw after the rest
    /* 0x08 */ u32 _08;             // number of frames
    /* 0x0C */ f32 _0C;             // time
    /* 0x10 */ u16 _10;             // animation, 0xFFFF for none
    /* 0x12 */ u16 _12;             // state of the animation, 1 to start it, 2 when it plays, 3 at its end
    /* 0x14 */ f32 _14;             // time of the animation
    /* 0x18 */ f32 _18;             // length of the animation
    /* 0x1C */ u16 _1C;             // flags of the animation
    /* 0x1E */ u16 _1E;             // speed of the animation, 1 for 1/8, 2, 4 or 8 for that factor
    /* 0x20 */ u8 _20;
    /* 0x21 */ u8 _21;
    /* 0x22 */ u8 _22;
    /* 0x23 */ u8 _23;
    /* 0x24 */ f32 _24;
    /* 0x28 */ f32 _28;
    /* 0x2C */ f32 _2C;
    /* 0x30 */ f32 _30;
    /* 0x34 */ f32 _34;
    /* 0x38 */ GSmtx _38;
    /* 0x68 */ u32 _68[8];
    /* 0x88 */ Unk80250F18_88 _88;
    /* 0x94 */ GStexture *_94;
    /* 0x98 */ s32 _98;
    /* 0x9C */ u16 _9C;
    /* 0x9E */ u8 _9E;
    /* 0x9F */ u8 _9F;
    /* 0xA0 */ u8 _A0; // the file is freed with the layout
    /* 0xA1 */ u8 _A1;
    /* 0xA2 */ u8 _unkA2[0x2];
    /* 0xA4 */ void *_A4;
    /* 0xA8 */ u32 _A8;
    /* 0xAC */ u32 _AC;
    /* 0xB0 */ u8 _unkB0[0x10];
};

// The callbacks of a layout.
// size: 0xC
struct Unk80250F18_0C {
    /* 0x0 */ Unk80253C38Callback0 _0;
    /* 0x4 */ Unk80253C38Callback1 _4;
    /* 0x8 */ Unk80253C38Callback2 _8;
};

// The layouts of the scenes and menus. lbl_804FDAB0 is the only object.
// size: 0x170
struct Unk80250F18 {
    /* 0x000 */ u16 _00; // number of handles
    /* 0x002 */ u16 _02; // handle to try first
    /* 0x004 */ Unk80250F18_04 *_04;
    /* 0x008 */ Unk80250F18_08 *_08;
    /* 0x00C */ Unk80250F18_0C *_0C;
    /* 0x010 */ s16 *_10; // handles in the order they are drawn
    /* 0x014 */ GSvertexFormat *_14;
    /* 0x018 */ Unk802540F8 *_18; // elements to draw
    /* 0x01C */ u32 _1C;          // number of elements to draw
    /* 0x020 */ u32 _20;          // capacity of _18
    /* 0x024 */ Unk80253F6CCallback0 _24;
    /* 0x028 */ Unk80253F6CCallback1 _28;
    /* 0x02C */ Unk80253F6CCallback0 _2C[32];
    /* 0x0AC */ Unk80253F6CCallback1 _AC[32];
    /* 0x12C */ u8 _12C[32];
    /* 0x14C */ Unk80253F6CCallback0 _14C;
    /* 0x150 */ Unk80253F6CCallback1 _150;
    /* 0x154 */ Unk80250F18Callback _154;
    /* 0x158 */ u8 _unk158[0x18];

    void fn_80250F58(bool arg0);
    void fn_80250FF8(u16 count);
    s16 fn_80251268(Unk80250F18_04 *layout,
                    Unk80253C38Callback0 callback0,
                    Unk80253C38Callback1 callback1,
                    Unk80253C38Callback2 callback2,
                    u32 color,
                    u8 arg5,
                    BOOL arg6,
                    u8 arg7);
    void fn_802519F4(Unk802519F4 *node, Unk80250F18_04 *layout);
    void fn_80251AD4(u32 handle);
    void fn_80251AF8(s16 handle);
    bool fn_80251CC8(f32 deltaTime);
    void fn_802520C4(s32 handle, Unk802519F4 *node, u16 animation, GSmtx parent, f32 time);
    void fn_80252BE4(s32 handle, Unk802519F4 *node, Unk8025402C *element, Unk802540F8_38 *positions);
    void fn_80253124(bool arg0, bool arg1);
    void fn_80253A74(s32 handle, u32 arg1, u32 arg2);
    u16 fn_80253ABC(s16 handle);
    u16 fn_80253AEC(s16 handle);
    void fn_80253B20(Unk80253F6CCallback0 callback0, Unk80253F6CCallback1 callback1);
    s32 fn_80253B2C(Unk80253F6CCallback0 callback0, Unk80253F6CCallback1 callback1, s32 index);
    void fn_80253BC8(s32 index);
    void fn_80253BFC(Unk80253F6CCallback0 callback0, Unk80253F6CCallback1 callback1);
    void fn_80253C08(Unk80250F18Callback callback);
    void fn_80253C10();
    ~Unk80250F18();
    void fn_8025402C(s32 handle, const Unk8025402C *element, s32 arg2, void *value);
    void fn_80254080(s32 handle, Unk8025402C *element, s32 arg2, u32 value);
    void fn_802540F8(s32 handle, Unk802540F8 *element, s32 arg2, void *value);
    void fn_80254188(s32 handle, Unk802540F8 *element, s32 arg2, void *value);
};

/* 0x804FDAB0 */ extern Unk80250F18 lbl_804FDAB0;

void fn_80253C28(u16 count);
s16 fn_80253C38(void *layout,
                Unk80253C38Callback0 callback0,
                Unk80253C38Callback1 callback1,
                Unk80253C38Callback2 callback2,
                u32 color,
                u8 arg5,
                BOOL arg6,
                u8 arg7);
void fn_80253CBC(u32 handle);
void fn_80253CCC(u16 handle);
bool fn_80253CE0(f32 deltaTime);
void fn_80253D2C(bool arg0);
void fn_80253D98(f32 deltaTime);
void fn_80253D9C();
void fn_80253DA0(Unk80250F18Callback callback);
void fn_80253DB0(s16 handle, u32 arg1, u32 arg2);
u16 fn_80253DD0(s16 handle);
u16 fn_80253DE0(s16 handle);
void fn_80253DF0(s16 handle, u32 arg1, u32 arg2);
void fn_80253E10(s16 handle, u32 arg1, f32 arg2);
void fn_80253E4C(s16 handle, u32 arg1, void *value);
void fn_80253E6C(s16 handle, u32 arg1, f32 *value);
void fn_80253E8C(s16 handle, const Unk8025402C *element, s32 arg2, void *value);
void fn_80253EB4(s16 handle, Unk8025402C *element, s32 arg2, u32 value);
void fn_80253EDC(s16 handle, Unk802540F8 *element, s32 arg2, void *value);
void fn_80253F04(s16 handle, Unk802540F8 *element, s32 arg2, void *value);
void fn_80253F2C(s16 handle, Unk802540F8 *element, s32 arg2, void *value);
void fn_80253F54(Unk80253F6CCallback0 callback0, Unk80253F6CCallback1 callback1);
s32 fn_80253F6C(Unk80253F6CCallback0 callback0, Unk80253F6CCallback1 callback1, s32 index);
void fn_80253F8C(s32 index);
void fn_80253F9C(Unk80253F6CCallback0 callback0, Unk80253F6CCallback1 callback1);
