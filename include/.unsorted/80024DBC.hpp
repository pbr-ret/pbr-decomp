#pragma once

#include <revolution/types.h>

class AppScript;

namespace GSscript {
class Tiga;
}

// size: 0x10E
struct Unk80024914_10 {
    /* 0x00 */ u8 _00;
    /* 0x02 */ u16 _02;
    /* 0x04 */ u16 _04;
    /* 0x06 */ u16 _06;
    /* 0x08 */ u16 _08;
    /* 0x0A */ u8 _0A;
    /* 0x0B */ u8 _0B;
    /* 0x0C */ u8 _0C;
    /* 0x0D */ u8 _0D;
    /* 0x0E */ u8 _unk0E[0x100];
};

// Owner of two of the script objects.
// size: 0x448
struct Unk80024914 {
    /* 0x000 */ AppScript *_00; // number 2 of fn_800250E8
    /* 0x004 */ AppScript *_04; // number 0 of fn_800250E8
    /* 0x008 */ u8 _08;
    /* 0x00C */ u32 _0C; // id of the archive that the scripts are from
    /* 0x010 */ Unk80024914_10 _10[4];

    Unk80024914();
};

/* 0x8063E9B0 */ extern Unk80024914 *lbl_8063E9B0;

AppScript *fn_80024DBC();
void fn_80024E04();
void fn_80024E40();
void fn_80024E54();
void fn_80024FC0(Unk80024914 *obj, f32 deltaTime);
void fn_80025024(Unk80024914 *obj);
void fn_80025048(Unk80024914 *obj, int arg1, u32 fsysId, u32 fileId);
GSscript::Tiga *fn_800250E8(Unk80024914 *obj, int arg1);
void fn_80025120(Unk80024914 *obj, int arg1);
u32 fn_80025178(Unk80024914 *obj, int arg1, u32 function, u32 arg3, u32 arg4, u32 arg5, u32 arg6);
u32 fn_800251F8(Unk80024914 *obj, int arg1, u32 function, u32 arg3, u32 arg4, u32 arg5, u32 arg6);
u32 fn_80025278(Unk80024914 *obj, int arg1, const char *name, u32 arg3, u32 arg4, u32 arg5, u32 arg6);
u32 fn_800252EC(Unk80024914 *obj, int arg1, const char *name, u32 arg3, u32 arg4, u32 arg5, u32 arg6);
void fn_80025360(Unk80024914 *obj, u32 fsysId);
u32 fn_80025368(Unk80024914 *obj);
