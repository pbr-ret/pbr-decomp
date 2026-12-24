#pragma once

#include <revolution/types.h>

namespace GSscript {
class Tiga;
}

struct Unk80024914 {
    /* 0x00 */ void *_00;
    /* 0x04 */ u8 unk04[4];
    /* 0x08 */ u8 _08;
    /* 0x09 */ u8 unk09[3];
    /* 0x0C */ u32 _0C;
    // size: unknown
};

/* lbl_8063E9B0 */ extern Unk80024914 *lbl_8063E9B0;

int fn_80024960(int arg0);
int fn_80024970(int arg0);
int fn_80024C88(int arg0, int arg1);
int fn_80024D04(int arg0, int arg1);
void fn_80024E54();
void fn_80025048(Unk80024914 *obj, int arg1, u32 arg2, u32 arg3);
GSscript::Tiga *fn_800250E8(Unk80024914 *obj, int arg1);
void fn_80025120(Unk80024914 *obj, int arg1);
// TODO Name; runs a function of a script
u32 fn_800252EC(Unk80024914 *obj, int arg1, const char *name, u32 arg3, u32 arg4, u32 arg5, u32 arg6);
void fn_80025360(Unk80024914 *obj, u32 arg1);
u32 fn_80025368(Unk80024914 *obj);

extern "C" {
// TODO Replace with proper imports
void fn_80025024(Unk80024914 *obj);
}
