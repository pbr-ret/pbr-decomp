#pragma once

#include "ds/pokemon.hpp"

#include <revolution/types.h>

class GStexture;
struct Unk80058FD4;
struct Unk8025402C;
struct Unk802540F8;

// size: 0x20
struct Unk8005AF78 {
    /* 0x00 */ f32 _0[4][2];
};

void fn_8005A588();
void fn_8005A994();
GStexture *fn_8005A9F8(int id);
GStexture *fn_8005AC60(u32 fsysId, u32 fileId);
void fn_8005AC64(s16 handle, Unk802540F8 *element, int arg2, u32 hp, u32 maxHp);
GStexture *fn_8005ADC4(u32 status);
GStexture *fn_8005AE1C(BoxPokemon *boxMon);
void fn_8005AEA0(GStexture *texture, Unk80058FD4 *quad, u32 count, u32 index, BOOL isColumn, u8 alpha);
void fn_8005AF78(GStexture *texture, Unk80058FD4 *quad, u32 color, Unk8005AF78 *texCoords);
void fn_8005B294(s16 handle, Unk8025402C *element, BoxPokemon *boxMon);
void fn_8005B328(s16 handle, Unk802540F8 *element, BoxPokemon *boxMon, int arg3);
void fn_8005B3BC(s16 handle, Unk8025402C *element, Pokemon *mon);
