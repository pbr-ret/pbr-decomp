#pragma once

#include ".unsorted/80253FEC.hpp"

#include <revolution/types.h>

class GSrender;
struct BoxPokemon;

/* 0x80416AB8 */ extern Unk802540F8_38 lbl_80416AB8[5];
/* 0x80416B58 */ extern Unk802540F8_38 lbl_80416B58;
/* 0x8047D0D8 */ extern Unk802540F8_38 lbl_8047D0D8[8];
/* 0x8047D1D8 */ extern u16 lbl_8047D1D8[16][32]; // texts of the layouts
/* 0x8047D5D8 */ extern Unk802540F8_38 lbl_8047D5D8;
/* 0x8063EEEE */ extern u16 lbl_8063EEEE; // elements of the layout 12 that are shown
/* 0x8063EEF0 */ extern u8 lbl_8063EEF0;  // given to fn_800D149C
/* 0x8063EEF1 */ extern u8 lbl_8063EEF1;
/* 0x8063EEF2 */ extern s8 lbl_8063EEF2;
/* 0x8063EEF3 */ extern u8 lbl_8063EEF3;

s32 fn_800C5968();
s32 fn_800CACF8();
void fn_800D13FC();
void fn_800D149C(u8 arg0);
void fn_800D14A4(s16 handle);
void fn_800D1BB4(s16 handle);
void fn_800D1E50(s16 handle, Unk8025402C *element);
void fn_800D2508(s16 handle, Unk8025402C *element);
void fn_800D2A1C(s16 handle, Unk8025402C *element);
void fn_800D2A20(s16 handle, Unk8025402C *element);
void fn_800D2BF4(s16 handle, Unk802540F8 *element);
void fn_800D4300(s16 handle, Unk802540F8 *element);
void fn_800D642C(GSrender *render, bool colorEnable, bool alphaEnable, bool zEnable);
f32 fn_800D64BC(s16 value);
f32 fn_800D64D0(u16 value);
u16 fn_800D64E4(f32 value);
void fn_800D6550(s16 handle, Unk802540F8 *element);
void fn_800D6DA8(s16 handle, Unk802540F8 *element);
void fn_800D6F90(s16 handle, Unk802540F8 *element);
void fn_800D740C(s16 handle, Unk802540F8 *element);
void fn_800D755C(s16 handle, Unk802540F8 *element);
BoxPokemon *fn_800D75FC(BoxPokemon *boxMon, u32 *index, BOOL previous);
void fn_800D7704();
u32 fn_800D7BF8(u32 flags, int arg1);
