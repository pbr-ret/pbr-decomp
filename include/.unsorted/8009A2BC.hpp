#pragma once

#include "ds/pokemon.hpp"

#include <revolution/types.h>

struct Unk8011C974;
struct Unk8025402C;
struct Unk802540F8;

void fn_8009A2BC(Unk8011C974 *arg0);
BOOL fn_8009A5A8();
void fn_8009B6B4(s16 handle, Unk8025402C *element);
void fn_8009BC1C(s16 handle, Unk802540F8 *element);
BoxPokemon *fn_8009C0F0(BoxPokemon *boxMon, u32 *index, BOOL previous);
