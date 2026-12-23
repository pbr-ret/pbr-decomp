#pragma once

#include ".unsorted/8017CC8C.hpp"
#include ".unsorted/8017E954.hpp"

#include <revolution/types.h>

// TODO The flags of fn_80185D28
enum Unk80185D28Flags {
    UNK_80185D28_ATTACKER = 0x40, // the stage of the attacker changes, not that of the defender
    UNK_80185D28_CERTAIN  = 0x80, // the abilities that keep the stages do not count
};

// TODO What fn_80186514 looks for. Some of the values are also used as a mask of conditions.
enum Unk80186514 {
    UNK_80186514_SLEEP     = 1,
    UNK_80186514_PARALYSIS = 2,
    UNK_80186514_CONFUSION = 3,
    UNK_80186514_POISON    = 4,
    UNK_80186514_BURN      = 5,
};

BOOL fn_80185AE0(Unk8048DFB8 *battler, u32 battleType, void *arg);
u32 fn_80185B6C(Unk8048DFA8 *trainer, Unk8048DFB8 *battler);
BOOL fn_80185BB4(Unk8048DFB8 *battler, u32 battleType, void *arg);
u32 fn_80185C18(Unk8048DFA8 *trainer);
u16 fn_80185C5C(Unk8048DFA8 *trainer, Unk8048DFB8 *battler);
u32 fn_80185D20(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u32 move);
u32 fn_80185D28(
    Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, Unk8048DFB8 *defender, u32 move, u32 arg4, u32 stat, u32 flags);
BOOL fn_80185FB4(Unk8048DFA8 *trainer, Unk8048DFB8 *battler);
BOOL fn_80186010(Unk8048DFB8 *battler, u32 battleType, void *arg);
u16 fn_801860C4(Unk8048DFA8 *trainer);
u32 fn_8018610C(Unk8048DFA8 *trainer, u32 moveEffectsMask, u32 move);
BOOL fn_801861E0(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u32 battleType);
BOOL fn_801862C4(Unk8048DFA8 *trainer, Unk8048DFB8 **battlers, u8 count, u32 battleType);
s16 fn_801863B8(Unk80182A74 *pairs,
                u8 count,
                s32 percent,
                Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                Unk8048DFB8 **opponents,
                Unk80182A74 *best,
                s8 arg7);
s16 fn_801864F8(
    Unk80182A74 *pair, s32 percent, Unk8048DFA8 *trainer, Unk8048DFB8 **battlers, Unk8048DFB8 **opponents, s8 arg5);
void fn_80186514(Unk8048DFA8 *trainer, Unk8048DFB8 **opponents, Unk80182A74 *pair, s16 *score, u32 kind);
s16 fn_801868AC(Unk8048DFA8 *trainer, Unk8048DFB8 **opponents, Unk80182A74 *pair, s32 percent, s32 arg4);
s16 fn_80187060(Unk8048DFB8 **battlers, u16 count, Unk8048DFB8 **opponents, u16 opponentCount);
void fn_80187348(Unk8048DFA8 *trainer, u32 battleType);
u8 fn_80187570(Unk8063F24C *arg0);
u16 fn_80187588(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, s32 arg2);
Unk8048DFB8 *fn_80187614(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, s32 arg2);
u32 fn_80187694(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u16 move, Unk8048DFB8 *target);
