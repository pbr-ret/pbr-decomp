#pragma once

#include <nw4r/snd.h>
#include <revolution/types.h>

// The 0x100-byte object passed to fn_802565C0, fn_80256850 and the other functions of this unit.
// size: 0x100
struct Unk80256850 {
    Unk80256850();
    ~Unk80256850();

    /* 0x00 */ int _00;
    /* 0x04 */ u8 _unk04[0xF0];
    /* 0xF4 */ u8 _f4;
    /* 0xF5 */ u8 _unkf5[0x3];
    /* 0xF8 */ f32 _f8;
    /* 0xFC */ int _fc;
};

void fn_802544D8(nw4r::snd::OutputMode mode);
void fn_80256880(Unk80256850 *arg0, u8 arg1, f32 arg2, int arg3);
int fn_80256C34(Unk80256850 *arg0);
