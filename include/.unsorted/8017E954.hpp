#pragma once

#include <revolution/types.h>

struct BattleSystem;

void fn_8017EC1C(BattleSystem *battleSys, u32 *battlerActions);

// TODO Records a move used by a battler in its Unk803C940C; arg1 is not read.
void fn_8018273C(u8 battler, u8 arg1, u16 move);

u32 fn_80180618(void *party, void *mon, u32 ability);
