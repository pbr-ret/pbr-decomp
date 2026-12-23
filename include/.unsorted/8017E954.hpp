#pragma once

#include <revolution/types.h>

struct BattleSystem;
struct Unk8048DFA8;

void fn_8017EC1C(BattleSystem *battleSys, u32 *battlerActions);
void fn_8017EC74(Unk8048DFA8 *arg0, u32 battleType);

// TODO Records a move used by a battler in its Unk803C940C; arg1 is not read.
void fn_8018273C(u8 battler, u8 arg1, u16 move);

u32 fn_80180618(void *party, void *mon, u32 ability);
