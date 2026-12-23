#pragma once

#include <revolution/types.h>

class GStexture;
struct Unk80058FD4;

// size: 0x20
struct Unk8005AF78 {
    /* 0x00 */ f32 _0[4][2];
};

void fn_8005A588();
void fn_8005A994();
GStexture *fn_8005AC60(u32 fsysId, u32 fileId);
void fn_8005AF78(GStexture *texture, Unk80058FD4 *quad, u32 color, Unk8005AF78 *texCoords);
