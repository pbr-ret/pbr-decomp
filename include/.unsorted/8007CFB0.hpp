#pragma once

#include <revolution/types.h>

struct Unk8025402C;
struct Unk802540F8;

// Copy of the last 0x10 bytes of Unk8015F690, the settings.
// size: 0x10
struct Unk8047A968 {
    /* 0x0 */ u8 _0; // set when the screen can be closed
    /* 0x1 */ u8 _1;
    /* 0x2 */ u8 _unk2[0x1];
    /* 0x3 */ u8 _3;
    /* 0x4 */ u8 _4;
    /* 0x5 */ u8 _5; // announcer's voice
    /* 0x6 */ u8 _unk6[0x2];
    /* 0x8 */ s32 _8;
    /* 0xC */ s32 _C; // controls: how the Wii Remote is held
};

BOOL fn_8007CFB0(u32 arg0);
void fn_8007CFB8();
void fn_8007D224();
void fn_8007D27C();
void fn_8007D2C0();
void fn_8007D3CC();
u8 fn_8007D3EC();
void fn_8007D3F8(f32 deltaTime);
void fn_8007EA80();
void fn_8007ED00(s16 handle);
void fn_8007ED44(s16 handle, Unk8025402C *element);
void fn_8007EE34(s16 handle, Unk8025402C *element);
void fn_8007EFB4(s16 handle, Unk8025402C *element);
void fn_8007F0A8(s16 handle, Unk8025402C *element);
void fn_8007F0AC(s16 handle, Unk8025402C *element);
void fn_8007F1DC(s16 handle, Unk8025402C *element);
void fn_8007F328(s16 handle, Unk802540F8 *element);
void fn_8007F3D8(s16 handle, Unk802540F8 *element);
void fn_8007F478(s16 handle, Unk802540F8 *element);
void fn_8007F590(s16 handle, Unk802540F8 *element);
void fn_8007F674(s16 handle, Unk802540F8 *element);
void fn_8007F714(s16 handle, Unk802540F8 *element);
BOOL fn_8007F81C();
