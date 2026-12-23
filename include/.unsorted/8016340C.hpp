#pragma once

#include <revolution/types.h>

typedef void (*Unk8016358C)(void *arg0, void *arg1);

// One-shot timer in the list that fn_801634F4 checks.
// size: 0x1C
struct Unk80163614 {
    /* 0x00 */ Unk80163614 *_00; // previous
    /* 0x04 */ Unk80163614 *_04; // next
    /* 0x08 */ Unk8016358C _08;
    /* 0x0C */ void *_0C; // first argument of _08
    /* 0x10 */ void *_10; // second argument of _08
    /* 0x14 */ u32 _14;   // time of the call, on the clock of fn_80163434
    /* 0x18 */ u32 _18;   // 0 outside the list, 1 waiting in the list, 2 called
};

void fn_8016340C();
u32 fn_80163434();
void fn_80163498(Unk80163614 *arg0);
void fn_801634C0(Unk80163614 *arg0);
void fn_801634F4();
void fn_80163580(Unk80163614 *arg0);
void fn_8016358C(Unk80163614 *arg0, s32 arg1, Unk8016358C arg2, void *arg3, void *arg4);
void fn_8016359C(Unk80163614 *arg0, s32 arg1);
void fn_80163614(Unk80163614 *arg0);
