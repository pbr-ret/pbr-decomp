#pragma once

#include <revolution/types.h>

struct Unk80104354 {
    /* 0x000 */ u8 unk000[0x220];
    /* 0x220 */ u16 mFlags;
    // size: unknown
};

/* lbl_8063D540 */ extern Unk80104354 *lbl_8063D540;

void fn_80104354();
void fn_801043E0();
void fn_80105190();
void fn_80105298();
