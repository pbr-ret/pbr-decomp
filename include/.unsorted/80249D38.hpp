#pragma once

#include ".unsorted/8015AAF0.hpp"
#include "gs/GScolor.hpp"

#include <revolution/types.h>

class GStexture;

struct Unk80249D38_D38 {
    /* 0x0 */ u16 _00;
    /* 0x2 */ u16 _02;
    // size: 0x4
};

struct Unk80249D38 {
    /* 0x00000 */ u8 unk00000[8];
    /* 0x00008 */ u8 _08;
    /* 0x00009 */ u8 unk00009[3];
    /* 0x0000C */ u32 _0C[256][2];
    /* 0x0080C */ u8 unk0080C[0x400];
    /* 0x00C0C */ u8 _C0C[256];
    /* 0x00D0C */ u8 unk00D0C[0x28];
    /* 0x00D34 */ u32 _D34;
    /* 0x00D38 */ Unk80249D38_D38 *_D38;
    /* 0x00D3C */ u8 unk00D3C[0x18];
    /* 0x00D54 */ s16 _D54;
    /* 0x00D56 */ u8 unk00D56[0x16];
    /* 0x00D6C */ s16 _D6C[10];
    /* 0x00D80 */ u16 _D80[10]; // indexed like _D6C
    /* 0x00D94 */ u8 unk00D94[0x64030];
    /* 0x64DC4 */ void (*_64DC4)(u32 id, void *data);
    /* 0x64DC8 */ u32 (*_64DC8)(u32 id);
    /* 0x64DCC */ u8 unk64DCC[0x140];
    /* 0x64F0C */ u8 unk64F0C[0x28];
    /* 0x64F34 */ u32 *_64F34[8];
    /* 0x64F54 */ u32 _64F54[8];
    /* 0x64F74 */ u32 _64F74[8];
    /* 0x64F94 */ Unk8015AAF0 _64F94[8];
    // size: 0x654B4

    ~Unk80249D38();
};

/* lbl_80497FEC */ extern Unk80249D38 lbl_80497FEC;

extern "C" {
s32 fn_8024AEC0(Unk80249D38 *obj);
void *fn_8024AFFC(Unk80249D38 *obj, u32 index);
u32 fn_8024B084(Unk80249D38 *obj, u32 key, u8 flag, u8 c);
u32 fn_8024B11C(Unk80249D38 *obj, void *table, u8 flag, u8 c);
u32 fn_8024B180(Unk80249D38 *obj, Unk8015AAF0 *track, u8 a, s16 b, u8 c, u8 d, u32 e, u32 f, u32 g, u8 h);
s16 fn_8024B364(Unk80249D38 *obj, u32 key, u16 *out);
BOOL fn_8024BB74(Unk80249D38 *obj, u32 value);
void fn_8024BEA4(Unk80249D38 *obj, Unk8015AAF0 *track);
void fn_8024C42C(Unk80249D38 *obj, u32 index);
void fn_8024C430(Unk80249D38 *obj, u32 index);
void fn_8024C434(Unk80249D38 *obj, u32 index);
void fn_8024C438(Unk80249D38 *obj, u32 index);
void fn_8024C43C(Unk80249D38 *obj, u32 index);
void fn_8024C440(Unk80249D38 *obj, Unk8015AAF0 *track);
void fn_8024FA74(Unk80249D38 *obj, Unk8015AAF0 *track);
void fn_8024FC4C(Unk80249D38 *obj);
void fn_8024FF4C(Unk80249D38 *obj, void *block);
void fn_8024FF60(Unk80249D38 *obj, const u16 *src, u16 *dst);
void fn_8025032C(Unk8015AAF0 *track);
void *fn_8025033C(u32 size);
void fn_80250388(Unk8015AAF0 *track);

// TODO Replace with proper imports (methods of the object above, not decompiled yet)
void fn_8024A464(Unk80249D38 *obj, u32 a);
void fn_8024A758(Unk80249D38 *obj, void *file);
void fn_8024AB50(Unk80249D38 *obj, void *file);
void fn_8024AFA4(Unk80249D38 *obj, void *file);
void fn_8024B9C4(Unk80249D38 *obj, u32 a, u32 b, u32 c);
void fn_8024BED0(Unk80249D38 *obj, u32 index);
void fn_8024C19C(Unk80249D38 *obj, u32 index);
void fn_8024C504(Unk80249D38 *obj, Unk8015AAF0 *track);
void fn_8024F8C8(Unk80249D38 *obj, GStexture *texture, f32 arg2, f32 arg3, f32 arg4, f32 arg5);
}

void fn_8025005C(void *file);
void fn_8025006C(u32 *file);
// TODO Name; closes a file that fn_8025005C opened
void fn_8025007C(void *file);
// TODO Name; closes a file that fn_8025006C opened
void fn_8025008C(void *file);
u32 fn_8025009C(u32 message, s32 x, s32 y, s16 arg3, s16 arg4, u32 color, u32 arg6, u32 arg7);
void fn_80250134(u32 message, s32 x, s32 y, s16 arg3, s16 arg4, u32 color);
void fn_802501AC(const u16 *text, u32 arg1, s32 x, s32 y, s16 arg4, s16 arg5, u32 color);
void fn_80250220(u32 message, s32 x, s32 y, s16 arg3, s16 arg4, u32 color);
void fn_802502BC();
void fn_802502C8();
u32 fn_802502D4(u32 value);
BOOL fn_802502E4(u32 value);
const u16 *fn_802502F4(u32 textID);
void fn_80250360(void *block);
u32 fn_80250398(u32 key, u8 flag, u8 arg2);
s16 fn_802503D8(u32 key, u16 *out);
void fn_80250420(const u16 *text, s16 x, s16 y, GScolor<u8> color, f32 scale, u8 arg5);
void fn_802504A0(u32 message, s16 x, s16 y, GScolor<u8> color, f32 scale, u8 arg5);
u16 fn_80250560(const u16 *text, f32 scale);
void fn_802505F0(u32 index, GScolor<u8> color);
void fn_80250644(GStexture *texture, f32 arg1, f32 arg2, f32 arg3, f32 arg4);
void fn_80250654(u8 v);
u8 fn_80250664();
void fn_80250ECC(f32 v);
void fn_80250ED4();
