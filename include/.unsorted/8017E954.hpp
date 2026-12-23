#pragma once

#include ".unsorted/8017CC8C.hpp"
#include "decomp.h"

#include <revolution/types.h>

struct BattleSystem;

// TODO Two moves used one after the other, with their users and targets. fn_80182A74 clears one and fn_801859DC copies
// it. size: 0x2C
struct Unk80182A74 {
    /* 0x00 */ Unk8048DFB8 *battlers[2];
    /* 0x08 */ Unk8048DFB8 *targets[2];
    /* 0x10 */ u16 moves[2];
    /* 0x14 */ u8 moveSlots[2];
    /* 0x16 */ u8 _16[2];
    /* 0x18 */ u8 _18[2];
    /* 0x1A */ u8 _1A;
    /* 0x1C */ u16 _1C[2][2];
    /* 0x24 */ u8 _24[2];
    /* 0x26 */ u8 _26;
    /* 0x28 */ u16 _28;
};

u8 fn_8017E954(Unk8048DFB8 *battler);
u8 fn_8017E9A0(Unk8048DFA8 *trainer);
u8 fn_8017E9DC(Unk8017CE00 *member);
int fn_8017EA58(int battler);
u8 fn_8017EA60(Unk8017CE00 *member);
u32 fn_8017EB98(Unk8017CDD8 *side);
u32 fn_8017EBB0(Unk8048DFB8 *battler);
u32 fn_8017EBC8(Unk8048DFB8 *battler);
void fn_8017EC1C(BattleSystem *battleSys, u32 *battlerActions);
void fn_8017EC50(u16 *arg0);
// 8017C980 calls it by its plain name.
extern "C" void fn_8017EC74(Unk8048DFA8 *trainer, u32 battleType);
void fn_8017EF38(Unk8048DFA8 *trainer);
void fn_8017F074(Unk8048DFA8 *trainer);
void fn_8017F224(Unk8017CE00 *member, u16 arg1, u16 arg2, u32 arg3);
s32 fn_8017F244(s32 score, s32 delta);
s32 fn_8017F280(s32 score, s32 percent, s32 delta);
s32 fn_8017F2A8(s32 score, Unk8048DFA8 *trainer, u32 arg2);
s32 fn_8017F2F0(s32 score, s32 percent, Unk8048DFA8 *trainer, u32 arg3);
int fn_8017F348(s32 *scores, u16 count, u32 arg2);
u8 fn_8017F464(Unk8048DFA8 *trainer, u32 move, Unk8048DFB8 *battler);
u8 fn_8017F5C0(Unk8048DFA8 *trainer, u32 move);
s16 fn_8017F5C8(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u32 move);
u8 fn_8017F624(Unk8048DFA8 *trainer, u32 move, u32 arg2);
u32 fn_8017F630(Unk8048DFA8 *trainer, u32 move, u32 arg2);
u8 fn_8017F63C(Unk8048DFA8 *trainer, u32 move);
int fn_8017F69C(Unk8048DFA8 *trainer, u32 move);
int fn_8017F6E0(Unk8048DFA8 *trainer, u32 move);
u8 fn_8017F6E8(Unk8048DFA8 *trainer, u32 move);
u8 fn_8017F6F0(Unk8048DFA8 *trainer, u32 move);
u16 fn_8017F740(Unk8048DFA8 *trainer, Unk8017CE00 *member);
u16 fn_8017F778(Unk8048DFA8 *trainer, Unk8017CE00 *member);
u16 fn_8017F7B0(Unk8017DB9C *mon, u16 moveSlot);
u8 fn_8017F7F4(Unk8017DB9C *mon, u16 moveSlot);
u32 fn_8017F838(Unk8048DFA8 *trainer, Unk8017CE00 *member, u16 moveSlot);
u16 fn_8017F8DC(Unk8048DFA8 *trainer, Unk8017CE00 *member, u32 typeIdx);
u16 fn_8017F9F0(Unk8048DFA8 *trainer, Unk8017CE00 *member);
u32 fn_8017FB0C(Unk8048DFA8 *trainer, Unk8017CE00 *member, u32 ability);
void fn_8017FB58(int arg0, u8 battlerId);
u32 fn_8017FC1C(Unk8048DFA8 *trainer, Unk8017CE00 *member, u32 type);
u16 fn_8017FC90(Unk8048DFA8 *trainer, Unk8017CE00 *member, u16 *types);
u16 fn_8017FD08(Unk8048DFA8 *trainer, Unk8017CE00 *member, u32 moveType, s32 power);
int fn_8017FDD8(Unk8048DFA8 *trainer, Unk8017CE00 *member, u32 arg2);
u16 fn_8017FE6C(Unk8048DFA8 *trainer, Unk8017CE00 *member);
u8 fn_8017FE74(Unk8048DFA8 *trainer, Unk8017CE00 *member);
u16 fn_8017FE7C(Unk8017DB9C *mon);
u16 fn_8017FE94(Unk8048DFA8 *trainer, Unk8017CE00 *member);
int fn_8017FEE0(Unk8048DFA8 *trainer, Unk8017CE00 *member);
u32 fn_8017FF5C(Unk8048DFA8 *trainer, Unk8017CE00 *member, s8 arg2, f32 ratio);
int fn_80180050(Unk8048DFA8 *trainer, Unk8048DFB8 *battler);
int fn_80180058(Unk8048DFA8 *trainer, Unk8017CE00 *member);
u16 fn_801800D0(Unk8048DFA8 *trainer, Unk8048DFB8 *battler);
u16 fn_80180130(Unk8048DFA8 *trainer, Unk8048DFB8 *battler);
u16 fn_80180190(Unk8048DFA8 *trainer, Unk8048DFB8 *battler);
u16 fn_801801F0(Unk8048DFA8 *trainer, Unk8048DFB8 *battler);
u16 fn_80180250(Unk8048DFA8 *trainer, Unk8017CE00 *member);
u16 fn_8018028C(Unk8017DB9C *mon);
u16 fn_801802D0(Unk8048DFA8 *trainer, Unk8017CE00 *member);
u16 fn_80180328(Unk8048DFA8 *trainer, Unk8017CE00 *member);
u16 fn_80180380(Unk8048DFA8 *trainer, Unk8017CE00 *member);
u8 fn_801803D8(Unk8048DFA8 *trainer, Unk8017CE00 *member);
u16 fn_8018043C(Unk8048DFA8 *trainer, Unk8048DFB8 *battler);
u16 fn_80180478(Unk8048DFA8 *trainer, Unk8048DFB8 *battler);
u16 fn_801804B8(Unk8048DFA8 *trainer, Unk8048DFB8 *battler);
// The original calls it where the compiler would inline it.
u16 fn_801804F8(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u16 moveSlot) NO_INLINE;
u32 fn_80180554(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u16 moveSlot);
u16 fn_801805A0(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u32 typeIdx);
u32 fn_80180618(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u32 ability);
u32 fn_801807FC(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u32 type);
u16 fn_80180870(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u16 *types);
u32 fn_801808E8(Unk8048DFA8 *trainer, Unk8048DFB8 *defender, u32 moveType, s32 power);
u8 fn_80180A10(Unk8048DFA8 *trainer, Unk8048DFB8 *battler);
u16 fn_80180A4C(Unk8048DFA8 *trainer, Unk8048DFB8 *battler);
u8 fn_80180A74(Unk8048DFA8 *trainer, Unk8048DFB8 *battler);
u16 fn_80180A9C(Unk8048DFA8 *trainer, Unk8048DFB8 *battler);
u16 fn_80180AC8(Unk8048DFA8 *trainer, Unk8048DFB8 *battler);
int fn_80180B04(Unk8048DFA8 *trainer, Unk8048DFB8 *battler);
u32 fn_80180B40(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, f32 ratio, s8 arg3);
u32 fn_80180B9C(Unk8048DFA8 *trainer, Unk8048DFB8 *battler);
u32 fn_80180BD8(Unk8048DFA8 *trainer, Unk8048DFB8 *battler);
u32 fn_80180C24(Unk8048DFA8 *trainer, Unk8048DFB8 *battler);
u16 fn_80180C68(Unk8048DFA8 *trainer, Unk8048DFB8 *battler);
u16 fn_80180CA4(Unk8048DFA8 *trainer, Unk8048DFB8 *battler);
u16 fn_80180CE0(Unk8048DFA8 *trainer, Unk8048DFB8 *battler);
int fn_80180D1C(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *arg2);
u8 fn_80180DA8(Unk8048DFB8 *battler);
u32 fn_80180DC0(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u32 statusMask);
u32 fn_80180E1C(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u32 volatileStatusMask);
// The original calls it where the compiler would inline it.
u32 fn_80180E78(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u16 moveSlot) NO_INLINE;
u16 fn_80180ED4(Unk8048DFA8 *trainer, Unk8017CE00 *member, u16 *moves, s16 *moveSlots, u32 arg4);
u16 fn_801810F4(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u16 *moves, s16 *moveSlots, u32 arg4);
int fn_801812F0(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u32 move, s16 *moveSlot, u32 arg4);
u16 fn_80181380(Unk8048DFA8 *trainer, Unk8048DFB8 *battler);
u16 fn_80181398(Unk8048DFA8 *trainer, Unk8048DFB8 *battler);
u16 fn_801813B0(Unk8048DFA8 *trainer, Unk8048DFB8 *battler);
BOOL fn_801813C8(void *object, u32 battleType, void *arg);
Unk8048DFB8 *fn_80181504(
    Unk8048DFA8 *trainer, Unk8063F248 *field, u32 ability, BOOL onlyActive, u32 relation, Unk8048DFB8 *reference);
u8 fn_80181554(Unk8048DFA8 *trainer, Unk8063F248 *field, Unk8048DFB8 *battler, Unk8048DFB8 **arg3);
u8 fn_80181718(Unk8048DFA8 *trainer, Unk8063F248 *field, u32 checkAbilities);
u8 fn_801817D0(Unk8048DFA8 *trainer, Unk8048DFB8 *battler);
u8 fn_801817F0(Unk8048DFA8 *trainer, Unk8048DFB8 *battler);
u8 fn_80181810(Unk8048DFA8 *trainer, Unk8048DFB8 *battler);
u8 fn_80181830(Unk8048DFA8 *trainer, Unk8048DFB8 *battler);
u8 fn_80181850(Unk8048DFA8 *trainer, Unk8048DFB8 *battler);
u8 fn_80181858(Unk8048DFA8 *trainer, Unk8048DFB8 *battler);
u8 fn_80181878(Unk8048DFA8 *trainer, Unk8048DFB8 *battler);
s32 fn_801818F0(Unk8048DFA8 *trainer, Unk8048DFB8 *battler);
u32 fn_801818F8(Unk8048DFA8 *trainer, Unk8048DFB8 *battler);
u32 fn_80181944(Unk8048DFA8 *trainer, Unk8048DFB8 *battler);
u32 fn_80181990(Unk8048DFA8 *trainer, Unk8048DFB8 *battler);
u32 fn_801819D8(Unk8048DFA8 *trainer, Unk8048DFB8 *battler);
u32 fn_80181A20(Unk8048DFA8 *trainer, Unk8048DFB8 *battler);
u32 fn_80181A68(Unk8048DFA8 *trainer, Unk8048DFB8 *battler);
u32 fn_80181AB0(Unk8048DFA8 *trainer, Unk8048DFB8 *battler);
u32 fn_80181AF8(Unk8048DFA8 *trainer, Unk8048DFB8 *battler);
u32 fn_80181B40(Unk8048DFA8 *trainer, Unk8048DFB8 *battler);
u32 fn_80181B88(Unk8048DFA8 *trainer);
Unk8048DFB8 **fn_80181BE4(Unk8048DFA8 *trainer, Unk8048DFB8 **battlers, u16 *count);
int fn_80181D94(u32 arg0);
void fn_80181DF4(Unk8048DFA8 *trainer, u32 arg1);
u8 fn_80182350(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u32 move);
u8 fn_801824F8(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u32 move);
u8 fn_80182624(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u16 *move, u8 arg3);
// TODO Records a move used by a battler in its Unk803C940C; arg1 is not read.
void fn_8018273C(u8 battler, u8 arg1, u16 move);
u8 fn_80182848(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u32 ability);
void fn_801829A0(Unk8048DFB8 *battler, Unk8048DFA8 *trainer);
void fn_80182A74(Unk80182A74 *arg0);
void fn_80182AF4(void);
u8 fn_80182B50(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, Unk8048DFB8 **battlers, u32 move);
u8 fn_80182D00(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u32 move);
u8 fn_8018316C(Unk8048DFB8 **battlers, u16 (*damages)[2], u8 *accuracies);
u8 fn_801833DC(Unk8048DFA8 *trainer, Unk8048DFB8 *defender, u32 move1, u32 move2, u32 damage);
u8 fn_80183638(u32 move, u8 arg1);
void fn_80183720(Unk8048DFA8 *trainer, Unk8048DFB8 **battlers, u8 count);
void fn_80184014(Unk8048DFA8 *trainer, Unk80182A74 *arg1);
void fn_80184108(Unk8048DFA8 *trainer, Unk80182A74 *arg1, u8 *count, u8 kind0, int value0, u8 kind1, int value1);
void fn_801843B0(Unk8048DFA8 *trainer, Unk80182A74 *arg1, u8 *count, u8 arg3, int arg4, u8 arg5, int arg6, u8 arg7);
u32 fn_801846D4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, Unk8048DFB8 *defender, u32 move);
s16 fn_801848F4(
    Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, Unk8048DFB8 *defender, s32 arg3, BOOL arg4, s8 arg5, s8 arg6);
u8 fn_8018505C(Unk8017DB9C *mon);
Unk8048DFB8 *
fn_80185074(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, Unk8048DFB8 **defenders, int count, u32 move, s8 arg5);
u8 fn_801851A0(u32 move, int weather);
u8 fn_80185230(Unk8048DFB8 *battler);
u32 fn_8018537C(Unk8048DFB8 **battlers, s32 damage);
u8 fn_801853F0(Unk8048DFB8 *attacker, Unk8048DFB8 *defender, u8 type);
u32 fn_80185540(Unk8048DFB8 **battlers, Unk8048DFB8 *battler);
void fn_8018563C(Unk8048DFA8 *trainer, Unk80182A74 *arg1, u8 *count, u32 move, u32 arg4);
int fn_801858D0(Unk8048DFB8 *attacker, Unk8048DFB8 *defender, u32 move, s32 moveSlot);
int fn_801859A8(Unk8048DFB8 *battler, Unk8017CE00 *member);
int fn_801859DC(Unk80182A74 *dest, Unk80182A74 *src);

inline u32 fn_8017EB68(Unk8017DB9C *mon) {
    if (mon == NULL) {
        return 0;
    }
    return mon->personality;
}

inline u16 fn_8017EB80(Unk8017DB9C *mon) {
    if (mon == NULL) {
        return 0;
    }
    return mon->species;
}

inline Unk8017CE00 *fn_8017F05C(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return NULL;
    }
    return battler->_008;
}

// The compiler inlines an accessor with a single caller in the file. The original calls this one, so it had another
// caller that the linker removed.
u32 fn_801800B8(Unk8017DB9C *mon) NO_INLINE;
inline u32 fn_801800B8(Unk8017DB9C *mon) {
    if (mon == NULL) {
        return 0;
    }
    return mon->status;
}

inline u32 fn_80181700(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->moveEffectsMask;
}

inline u8 fn_801817D8(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->attackStage;
}

inline u8 fn_801817F8(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->defenseStage;
}

inline u8 fn_80181818(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->spAttackStage;
}

inline u8 fn_80181838(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->spDefenseStage;
}

// The compiler inlines an accessor with a single caller in the file. The original calls this one, so it had another
// caller that the linker removed.
u8 fn_80181860(Unk8048DFB8 *battler) NO_INLINE;
inline u8 fn_80181860(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->accuracyStage;
}

inline u8 fn_801818D8(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->evasionStage;
}

// The compiler inlines an accessor with a single caller in the file. TODO Remove NO_INLINE once its other caller is
// written.
u32 fn_80181D7C(Unk8048DFB8 *battler) NO_INLINE;
inline u32 fn_80181D7C(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->_864;
}

inline u16 fn_80182988(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->ability;
}

inline u8 fn_80185524(Unk8048DFB8 *battler, int typeIdx) {
    if (battler == NULL) {
        return 0;
    }
    return (&battler->type1)[typeIdx];
}
