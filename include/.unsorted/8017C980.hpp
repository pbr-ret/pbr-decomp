#pragma once

#include ".unsorted/8017CC8C.hpp"

#include <revolution/types.h>

struct BattleSystem;

extern Unk8063F248 *lbl_8063F248;
extern Unk8063F24C *lbl_8063F24C;
extern Unk8048DFA8 *lbl_8048DFA8[4];
extern Unk8048DFB8 *lbl_8048DFB8[4];
extern u8 lbl_8048DFC8[4][MAX_PARTY_SIZE];

void fn_8017C980();
void fn_8017C9E0(BattleSystem *battleSys, u8 battler);
u8 fn_8017CB14(BattleSystem *battleSys, u8 battler);
