#pragma once

#include "ds/pokemon.hpp"

#include <revolution/types.h>

class GStexture;
struct Unk8005AF78;

void fn_8005BCA0(void *arg0);
void fn_8005C5DC(void *arg0);
void fn_8005C9A8(u32 arg0);
void fn_8005C9B8(u32 arg0);
void fn_8005C9C8();
GStexture *fn_8005CB24(BoxPokemon *boxMon, int isSecond, Unk8005AF78 *texCoords);
