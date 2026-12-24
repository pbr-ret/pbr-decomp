#pragma once

#include <revolution/types.h>

struct BoxPokemon;
struct Party;
struct Pokemon;
struct Unk80058EA0;

u32 fn_8014FEA8(BoxPokemon *boxMon);
u32 fn_801502A0(Unk80058EA0 *team, u32 selection, u32 slot);
void fn_80150910(Party *party);
void fn_8015097C(Pokemon *mon);
void fn_80150D24(Pokemon *mon);
void fn_80150FA8(u32 flags, BOOL arg1);
