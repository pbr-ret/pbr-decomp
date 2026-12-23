#pragma once

#include <revolution/types.h>

// Argument of a script function.
// size: 0x8
struct Unk8022898C {
    /* 0x0 */ u16 _00;
    /* 0x4 */ u32 _04;
};

// Runs the functions of a script file.
// size: 0x98C
struct Unk80228A54 {
    void fn_80229F44();
    u32 fn_8022A2B4(u32 function, Unk8022898C *args, s32 count, BOOL arg3);
    void fn_8022A9AC(u32 arg0);
    void fn_8022ABA8(f32 deltaTime);
    u32 fn_8022D02C(const char *name); // id of a function
    void fn_8022D6C0();

    /* 0x000 */ u8 _unk000[0x93C];
    /* 0x93C */ u8 _93C;
    /* 0x940 */ u32 _940; // number of functions
    /* 0x944 */ u8 _unk944[0x44];
    /* 0x988 */ void *_988; // vtable
};
