#pragma once

#include ".unsorted/80253FEC.hpp"

#include <revolution/types.h>

struct Unk80250F18;
typedef void (*Unk80250F18Callback)(Unk80250F18 *obj);
typedef void (*Unk80253F6CCallback0)(f32 deltaTime);
typedef void (*Unk80253F6CCallback1)();

// size: 0x2C
struct Unk80250F18_04 {
    /* 0x00 */ u8 unk00[0xE];
    /* 0x0E */ u16 _0E;
    /* 0x10 */ u8 unk10[0x1C];
};

// size: 0xC0
struct Unk80250F18_08 {
    /* 0x00 */ u8 unk00[6];
    /* 0x06 */ u8 _06;
    /* 0x07 */ u8 _07;
    /* 0x08 */ u32 _08;
    /* 0x0C */ u32 _0C;
    /* 0x10 */ s16 _10;
    /* 0x12 */ u16 _12;
    /* 0x14 */ u8 unk14[0xA];
    /* 0x1E */ s16 _1E;
    /* 0x20 */ u8 _20;
    /* 0x21 */ u8 _21;
    /* 0x22 */ u8 _22;
    /* 0x23 */ u8 _23;
    /* 0x24 */ f32 _24;
    /* 0x28 */ f32 _28;
    /* 0x2C */ f32 _2C;
    /* 0x30 */ f32 _30;
    /* 0x34 */ f32 _34;
    /* 0x38 */ u8 _unk38[0x50];
    /* 0x88 */ Unk80250F18_88 _88;
    /* 0x94 */ GStexture *_94;
    /* 0x98 */ s32 _98;
    /* 0x9C */ u8 _unk9C[0x3];
    /* 0x9F */ u8 _9F;
    /* 0xA0 */ u8 _unkA0[0x1];
    /* 0xA1 */ u8 _A1;
    /* 0xA2 */ u8 _unkA2[0x1E];
};

// size: 0x170
struct Unk80250F18 {
    /* 0x000 */ u16 _00;
    /* 0x002 */ u16 _02;
    /* 0x004 */ Unk80250F18_04 *_04;
    /* 0x008 */ Unk80250F18_08 *_08;
    /* 0x00C */ void *_0C;
    /* 0x010 */ u8 unk010[0x14];
    /* 0x024 */ u32 _24;
    /* 0x028 */ u32 _28;
    /* 0x02C */ Unk80253F6CCallback0 _2C[32];
    /* 0x0AC */ Unk80253F6CCallback1 _AC[32];
    /* 0x12C */ u8 _12C[32];
    /* 0x14C */ u32 _14C;
    /* 0x150 */ u32 _150;
    /* 0x154 */ Unk80250F18Callback _154;
    /* 0x158 */ u8 unk158[0x18];

    ~Unk80250F18();
    void fn_8025402C(s32 handle, const Unk8025402C *element, s32 arg2, void *value);
    void fn_80254080(s32 handle, Unk8025402C *element, s32 arg2, u32 value);
    void fn_802540F8(s32 handle, Unk802540F8 *element, s32 arg2, void *value);
    void fn_80254188(s32 handle, Unk802540F8 *element, s32 arg2, void *value);
};

/* lbl_804FDAB0 */ extern Unk80250F18 lbl_804FDAB0;

extern "C" {
// TODO Replace with proper imports
void fn_80250FF8(Unk80250F18 *obj, u16 count);
void fn_80251AF8(Unk80250F18 *obj, s16 a);
}

struct Unk8025402C;
struct Unk802540F8;

// The three callbacks of a layout, called by fn_80251CC8, fn_802520C4 and fn_80253124.
typedef void (*Unk80253C38Callback0)(s16 handle);
typedef void (*Unk80253C38Callback1)(s16 handle, Unk8025402C *element);
typedef void (*Unk80253C38Callback2)(s16 handle, Unk802540F8 *element);

s16 fn_80253C38(void *layout,
                Unk80253C38Callback0 callback0,
                Unk80253C38Callback1 callback1,
                Unk80253C38Callback2 callback2,
                u32 color,
                u8 arg5,
                BOOL arg6,
                u8 arg7);
void fn_80253CCC(u16 handle);
void fn_80253DA0(Unk80250F18Callback callback);
void fn_80253DB0(s16 handle, u32 arg1, u32 arg2);
u16 fn_80253DD0(s16 handle);
u16 fn_80253DE0(s16 handle);
void fn_80253DF0(s16 handle, u32 arg1, u32 arg2);
void fn_80253E10(s16 handle, u32 arg1, f32 arg2);
void fn_80253E4C(s16 handle, u32 arg1, void *value);
void fn_80253E8C(s16 handle, const Unk8025402C *element, s32 arg2, void *value);
void fn_80253EB4(s16 handle, Unk8025402C *element, s32 arg2, u32 value);
void fn_80253EDC(s16 handle, const Unk802540F8 *element, s32 arg2, void *value);
void fn_80253F04(s16 handle, Unk802540F8 *element, s32 arg2, void *value);
s32 fn_80253F6C(Unk80253F6CCallback0 callback0, Unk80253F6CCallback1 callback1, s32 index);
void fn_80253F8C(s32 index);
