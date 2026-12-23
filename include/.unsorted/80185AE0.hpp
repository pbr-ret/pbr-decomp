#pragma once

#include ".unsorted/8017CC8C.hpp"

#include <revolution/types.h>

u32 fn_80185B6C(Unk8048DFA8 *trainer, Unk8048DFB8 *battler);
u32 fn_80185C18(Unk8048DFA8 *trainer);
u16 fn_80185C5C(Unk8048DFA8 *trainer, Unk8048DFB8 *battler);
u32 fn_80185D20(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u32 move);
u32 fn_80185D28(
    Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, Unk8048DFB8 *defender, u32 move, u32 arg4, u32 arg5, u32 arg6);
BOOL fn_80185FB4(Unk8048DFA8 *trainer, Unk8048DFB8 *battler);
u16 fn_801860C4(Unk8048DFA8 *trainer);
u32 fn_8018610C(Unk8048DFA8 *trainer, u32 arg1, u32 move);
BOOL fn_801861E0(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u32 battleType);
BOOL fn_801862C4(Unk8048DFA8 *trainer, Unk8048DFB8 **battlers, u8 count, u32 battleType);
void fn_80187348(Unk8048DFA8 *trainer, u32 battleType);
u16 fn_80187588(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u32 arg2);
Unk8048DFB8 *fn_80187614(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u32 arg2);
u32 fn_80187694(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender);
