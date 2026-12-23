#include ".unsorted/8019BEC4.hpp"

#include ".unsorted/8017E954.hpp"
#include ".unsorted/80185AE0.hpp"
#include ".unsorted/8018777C.hpp"
#include ".unsorted/8038F1CC.hpp"
#include "ds/battle/battle_lib.hpp"
#include "ds/battle/battle_script.hpp"
#include "ds/battle/battle_system.hpp"
#include "ds/constants/abilities.hpp"
#include "ds/constants/items.hpp"
#include "ds/constants/moves.hpp"
#include "ds/constants/species.hpp"
#include "ds/constants/types.hpp"
#include "gs/GSmath.hpp"

#include "common.hpp"

// size: 0x10
struct Unk801BFC94 {
    /* 0x0 */ u32 ability;
    /* 0x4 */ Unk8048DFB8 *battler;
    /* 0x8 */ u32 relation;
    /* 0xC */ Unk8048DFB8 *reference;
};

// size: 0x10
struct Unk801BFE24 {
    /* 0x0 */ Unk8048DFB8 *reference;
    /* 0x4 */ u32 count;
    /* 0x8 */ u32 relation;
    /* 0xC */ BOOL onlyActive;
};

// size: 0xC
struct Unk801C0168 {
    /* 0x0 */ Unk8048DFB8 *battler;
    /* 0x4 */ u32 move;
    /* 0x8 */ BOOL found;
};

// size: 0x14
struct Unk801C02D8 {
    /* 0x00 */ Unk8048DFA8 *trainer;
    /* 0x04 */ Unk8048DFB8 **battlers;
    /* 0x08 */ u32 count;
    /* 0x0C */ BOOL own;
    /* 0x10 */ BOOL onlyActive;
};

// size: 0x18
struct Unk801C04E4 {
    /* 0x00 */ Unk8048DFA8 *trainer;
    /* 0x04 */ BOOL own;
    /* 0x08 */ u32 count;
    /* 0x0C */ Unk8017CE00 **members;
    /* 0x10 */ u32 partySize;
    /* 0x14 */ BOOL onlyAlive;
};

extern Unk8063F248 *lbl_8063F248;
extern Unk8063F24C *lbl_8063F24C;
extern Unk8048DFA8 *lbl_8048DFA8[4];
extern Unk8048DFB8 *lbl_8048DFB8[4];
extern Unk8048CD90 lbl_8048CD90;

extern u16 lbl_80421808[5];

// Tables of functions, by the effect of the move
extern Unk801C67D8 lbl_804218D8[277];
extern Unk801C6798 lbl_80421D2C[277];
extern Unk801C6858 lbl_80422180[278];
extern Unk801C6798 lbl_804225D8[198];

// TODO Move to the headers of 8017CC8C and 8017E3F4 once these units have C++ linkage
extern "C" {
u32 fn_8017D100(Unk8063F24C *arg0);
Unk8017DB9C *fn_8017D118(Unk8017CE00 *arg0);
u16 fn_8017E900(void);
}

// Advances the random seed and returns its high half.
inline u16 randomNumber() {
    u32 *seed = GSmath::getRandSeed();
    *seed = *seed * 0x343FD + 0x269EC3;
    return *seed >> 16;
}

inline void setEntry(u16 *entries, u8 idx, u16 value) {
    if (entries != NULL) {
        entries[idx] = value;
    }
}

inline BOOL Unk8048CD90_IsEnabled(const Unk8048CD90 *options) {
    if (options->flags & UNK_8048CD90_ENABLED) {
        return TRUE;
    }
    return FALSE;
}

inline Unk8017CDD8 *Unk8063F248_GetSide(Unk8063F248 *field, u8 side) {
    if (field == NULL) {
        return NULL;
    }
    return &field->_0000C[side];
}

inline Unk8048DFA8 *Unk8017CDD8_GetTrainer(Unk8017CDD8 *side, u8 trainer) {
    if (side == NULL) {
        return NULL;
    }
    return &side->_000C[trainer];
}

inline u16 Unk8048DFA8_Get0000(Unk8048DFA8 *trainer) {
    if (trainer == NULL) {
        return 0;
    }
    return trainer->_0000;
}

inline Unk8017DB9C *Unk8048DFA8_GetMon(Unk8048DFA8 *trainer, u8 partySlot) {
    if (trainer == NULL) {
        return NULL;
    }
    return &trainer->_0004[partySlot];
}

inline Unk8017CE00 *Unk8048DFA8_GetMember(Unk8048DFA8 *trainer, u8 partySlot) {
    if (trainer == NULL) {
        return NULL;
    }
    return &trainer->_028C[partySlot];
}

inline Unk8048DFB8 *Unk8048DFA8_GetBattler(Unk8048DFA8 *trainer, u8 battler) {
    if (trainer == NULL) {
        return NULL;
    }
    return &trainer->_2F44[battler];
}

inline Unk8017DB9C *Unk8017CE00_Get000(Unk8017CE00 *member) {
    if (member == NULL) {
        return NULL;
    }
    return member->_000;
}

inline Unk8017DB9C *Unk8017CE00_Get004(Unk8017CE00 *member) {
    if (member == NULL) {
        return NULL;
    }
    return &member->_004;
}

inline u8 Unk8017CE00_Get070(Unk8017CE00 *member) {
    if (member == NULL) {
        return 0;
    }
    return member->_070;
}

inline Unk8017CE00 *Unk8048DFB8_Get004(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return NULL;
    }
    return battler->_004;
}

inline Unk8017CE00 *Unk8048DFB8_Get008(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return NULL;
    }
    return battler->_008;
}

inline u32 Unk8048DFB8_GetStatus(Unk8048DFB8 *battler) {
    Unk8017DB9C *mon;
    if (battler == NULL) {
        return 0;
    }
    mon = Unk8017CE00_Get004(Unk8048DFB8_Get008(battler));
    if (mon == NULL) {
        return 0;
    }
    return mon->status;
}

inline u8 Unk8048DFB8_GetQuickClaw(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->moveEffectsData->quickClaw;
}

inline Unk8019DE78 *Unk8048DFB8_Get7BC(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return NULL;
    }
    return &battler->_7BC;
}

inline u8 Unk8048DFB8_GetStage(Unk8048DFB8 *battler, u32 stat) {
    if (battler == NULL) {
        return 0;
    }
    return (&battler->attackStage)[stat];
}

inline u8 Unk8048DFB8_Get84C(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->_84C;
}

inline u8 Unk8048DFB8_Get898(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->_898;
}

inline Unk801C46C0 *Unk8048DFB8_Get89C(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return NULL;
    }
    return battler->_89C;
}

inline Unk8017D170 *Unk8017DB9C_GetMoveSlot(Unk8017DB9C *mon, u16 moveSlot) {
    if (mon == NULL) {
        return NULL;
    }
    return &mon->moves[moveSlot];
}

inline u16 Unk8017D170_GetMove(Unk8017D170 *arg0) {
    if (arg0 == NULL) {
        return 0;
    }
    return arg0->move;
}

inline u8 Unk8017D170_GetPpUps(Unk8017D170 *arg0) {
    if (arg0 == NULL) {
        return 0;
    }
    return arg0->ppUps;
}

inline u16 Unk8017DB9C_GetMove(Unk8017DB9C *mon, u16 moveSlot) {
    if (mon == NULL) {
        return 0;
    }
    return Unk8017D170_GetMove(Unk8017DB9C_GetMoveSlot(mon, moveSlot));
}

inline u8 Unk8017DB9C_GetPpUps(Unk8017DB9C *mon, u16 moveSlot) {
    if (mon == NULL) {
        return 0;
    }
    return Unk8017D170_GetPpUps(Unk8017DB9C_GetMoveSlot(mon, moveSlot));
}

inline Unk8017E398 *Unk8017DB9C_GetStats(Unk8017DB9C *mon) {
    if (mon == NULL) {
        return NULL;
    }
    return &mon->stats;
}

inline u16 Unk8017E398_GetHP(Unk8017E398 *arg0) {
    if (arg0 == NULL) {
        return 0;
    }
    return arg0->hp;
}

inline u16 Unk8017DB9C_GetMaxHP(Unk8017DB9C *mon) {
    if (mon == NULL) {
        return 0;
    }
    return Unk8017E398_GetHP(Unk8017DB9C_GetStats(mon));
}

inline u32 Unk8017DB9C_GetIsEgg(Unk8017DB9C *mon) {
    if (mon == NULL) {
        return 0;
    }
    return mon->isEgg != 0;
}

inline u32 Unk8017DB9C_IsFainted(Unk8017DB9C *mon) {
    if (mon == NULL) {
        return FALSE;
    }
    return mon->curHP == 0;
}

inline u8 Unk8017DB9C_GetAbility(Unk8017DB9C *mon) {
    if (mon == NULL) {
        return 0;
    }
    return mon->ability;
}

inline u32 Unk8017CDD8_GetSideConditions(Unk8017CDD8 *side) {
    if (side == NULL) {
        return 0;
    }
    return side->sideConditionsMask;
}

inline u8 Unk8017DB9C_GetLevel(Unk8017DB9C *mon) {
    if (mon == NULL) {
        return 0;
    }
    return mon->level;
}
#pragma push
#pragma optimize_for_size on // The damage functions are built for size without inlining, unlike the code after them:
#pragma dont_inline on       // probably another source file

s32 fn_8019BEC4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk801C6798 callback;
    if (fn_801C1808() == 1) {
        callback = fn_801C6798(move);
        if (callback == NULL) {
            callback = fn_801A5B34;
        }
    } else {
        return 0;
    }
    return callback(trainer, attacker, move, defender);
}

Unk8048DFB8 *fn_8019C6C8(Unk8048DFB8 *attacker, u32 move, u32 battleType) {
    return 0;
}

u8 fn_8019C6D0(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->_84D;
}

s32 fn_8019D8E4(Unk8048DFA8 *trainer, u32 move, Unk8048DFB8 *attacker, Unk8048DFB8 *defender) {
    if (move == 0) {
        return 0;
    }
    return fn_801C256C(trainer, move, attacker, defender, FALSE, NULL, 0);
}

s32 fn_8019D908(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_HIT
s32 fn_8019D910(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 damage = fn_8019D8E4(trainer, move, attacker, defender);
    if ((fn_80181700(defender) & MOVE_EFFECT_UNDERWATER) && move == MOVE_SURF) {
        damage *= 2;
    }
    return damage;
}

// TODO BATTLE_EFFECT_STATUS_SLEEP
s32 fn_8019D978(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_POISON_HIT
s32 fn_8019D980(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_RECOVER_HALF_DAMAGE_DEALT
s32 fn_8019D984(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_BURN_HIT
s32 fn_8019D994(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_FREEZE_HIT
s32 fn_8019D998(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_PARALYZE_HIT
s32 fn_8019D99C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_HALVE_DEFENSE
s32 fn_8019D9A0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_RECOVER_DAMAGE_SLEEP
s32 fn_8019D9B0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_COPY_MOVE
s32 fn_8019D9C0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_ATK_UP
s32 fn_8019D9C8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_DEF_UP
s32 fn_8019D9D0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_SP_ATK_UP
s32 fn_8019D9D8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_EVA_UP
s32 fn_8019D9E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_BYPASS_ACCURACY
s32 fn_8019D9E8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_ATK_DOWN
s32 fn_8019D9EC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_DEF_DOWN
s32 fn_8019D9F4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_SPEED_DOWN
s32 fn_8019D9FC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_ACC_DOWN
s32 fn_8019DA04(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_EVA_DOWN
s32 fn_8019DA0C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_RESET_STAT_CHANGES
s32 fn_8019DA14(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_BIDE
s32 fn_8019DA1C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_CONTINUE_AND_CONFUSE_SELF
s32 fn_8019DA24(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_FORCE_SWITCH
s32 fn_8019DA34(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_CONVERSION
s32 fn_8019DA6C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_FLINCH_HIT
s32 fn_8019DA74(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_RESTORE_HALF_HP
s32 fn_8019DA78(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return -(fn_80180AC8(trainer, attacker) >> 1);
}

// TODO BATTLE_EFFECT_STATUS_BADLY_POISON
s32 fn_8019DAA0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_INCREASE_PRIZE_MONEY
s32 fn_8019DAA8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_SET_LIGHT_SCREEN
s32 fn_8019DAAC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_TRI_ATTACK
s32 fn_8019DAB4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_REST
s32 fn_8019DAB8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return -fn_80180AC8(trainer, attacker);
}

// TODO BATTLE_EFFECT_ONE_HIT_KO
s32 fn_8019DAE0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return (u16)fn_80180A9C(trainer, defender);
}

// TODO BATTLE_EFFECT_CHARGE_TURN_HIGH_CRIT
s32 fn_8019DB08(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_HALVE_HP
s32 fn_8019DB18(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_40_DAMAGE_FLAT
s32 fn_8019DB28(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 40;
}

// TODO BATTLE_EFFECT_BIND_HIT
s32 fn_8019DB30(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 damage = fn_8019D8E4(trainer, move, attacker, defender);
    if ((fn_80181700(defender) & MOVE_EFFECT_UNDERWATER) && move == MOVE_WHIRLPOOL) {
        damage *= 2;
    }
    return damage;
}

// TODO BATTLE_EFFECT_HIGH_CRITICAL
s32 fn_8019DB98(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_HIT_TWICE
s32 fn_8019DB9C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender) * 2;
}

// TODO BATTLE_EFFECT_CRASH_ON_MISS
s32 fn_8019DBCC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_PREVENT_STAT_REDUCTION
s32 fn_8019DBD0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_CRIT_UP_2
s32 fn_8019DBD8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_RECOIL_QUARTER
s32 fn_8019DBE0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_STATUS_CONFUSE
s32 fn_8019DBE4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_ATK_UP_2
s32 fn_8019DBEC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_DEF_UP_2
s32 fn_8019DBF4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_SPEED_UP_2
s32 fn_8019DBFC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_SP_ATK_UP_2
s32 fn_8019DC04(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_SP_DEF_UP_2
s32 fn_8019DC0C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_TRANSFORM
s32 fn_8019DC14(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_ATK_DOWN_2
s32 fn_8019DC1C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_DEF_DOWN_2
s32 fn_8019DC24(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_SPEED_DOWN_2
s32 fn_8019DC2C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_SP_DEF_DOWN_2
s32 fn_8019DC34(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_SET_REFLECT
s32 fn_8019DC3C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_STATUS_POISON
s32 fn_8019DC44(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_STATUS_PARALYZE
s32 fn_8019DC4C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_LOWER_ATTACK_HIT
s32 fn_8019DC54(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_LOWER_DEFENSE_HIT
s32 fn_8019DC58(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_LOWER_SPEED_HIT
s32 fn_8019DC5C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_LOWER_SP_ATK_HIT
s32 fn_8019DC60(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_LOWER_SP_DEF_HIT
s32 fn_8019DC64(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_LOWER_ACCURACY_HIT
s32 fn_8019DC68(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_CHARGE_TURN_HIGH_CRIT_FLINCH
s32 fn_8019DC6C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_CONFUSE_HIT
s32 fn_8019DC7C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_POISON_MULTI_HIT
s32 fn_8019DC80(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender) * 2;
}

// TODO BATTLE_EFFECT_PRIORITY_NEG_1_BYPASS_ACCURACY
s32 fn_8019DCB0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_SET_SUBSTITUTE
s32 fn_8019DCB4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_RECHARGE_AFTER
s32 fn_8019DCBC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_RAISE_ATK_WHEN_HIT
s32 fn_8019DCC0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_COPY_MOVE_FOR_BATTLE
s32 fn_8019DCC8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_CALL_RANDOM_MOVE
s32 fn_8019DCD0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_STATUS_LEECH_SEED
s32 fn_8019DCD8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_DO_NOTHING
s32 fn_8019DCE0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_DISABLE
s32 fn_8019DCE8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_LEVEL_DAMAGE_FLAT
s32 fn_8019DCF0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_80180A74(trainer, attacker);
}

// TODO BATTLE_EFFECT_RANDOM_DAMAGE_1_TO_150_LEVEL
s32 fn_8019DD14(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_80180A74(trainer, attacker);
}

// TODO BATTLE_EFFECT_COUNTER
s32 fn_8019DD38(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_ENCORE
s32 fn_8019DD40(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_AVERAGE_HP
s32 fn_8019DD48(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 attackerHP = fn_80180A9C(trainer, attacker);
    s32 defenderHP = fn_80180A9C(trainer, defender);
    return defenderHP - (attackerHP + defenderHP) / 2;
}

// TODO BATTLE_EFFECT_DAMAGE_WHILE_ASLEEP
s32 fn_8019DDA4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_CONVERSION2
s32 fn_8019DDB4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_NEXT_ATTACK_ALWAYS_HITS
s32 fn_8019DDBC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_LEARN_MOVE_PERMANENT
s32 fn_8019DDC4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_USE_RANDOM_LEARNED_MOVE_SLEEP
s32 fn_8019DDCC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_KO_MON_THAT_DEFEATED_USER
s32 fn_8019DDD4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return (u16)fn_80180A9C(trainer, defender);
}

void fn_8019DDFC(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker) {
    Unk8019DE78 *moveData = fn_8019DE78(attacker);
    u16 attackerHP = fn_80180A9C(trainer, attacker);
    u16 attackerMaxHP = fn_80180AC8(trainer, attacker);
    s32 damage = fn_803D01BC(attackerHP, attackerMaxHP);
    fn_801C6960(moveData, damage);
}

// TODO BATTLE_EFFECT_INCREASE_POWER_WITH_LESS_HP
s32 fn_8019DE90(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801C256C(trainer, move, attacker, defender, FALSE, fn_8019DDFC, 0);
}

// TODO BATTLE_EFFECT_DECREASE_LAST_MOVE_PP
s32 fn_8019DEB0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 5;
}

// TODO BATTLE_EFFECT_LEAVE_WITH_1_HP
s32 fn_8019DEB8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    u16 defenderHP = fn_80180A9C(trainer, defender);
    s32 damage = fn_8019D8E4(trainer, move, attacker, defender);
    if (defenderHP <= damage) {
        damage = defenderHP - 1;
    }
    return damage;
}

// TODO BATTLE_EFFECT_CURE_PARTY_STATUS
s32 fn_8019DF24(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_PRIORITY_1
s32 fn_8019DF2C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

void fn_8019DF30(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker) {
    fn_801C6960(fn_8019DE78(attacker), 10);
}

void fn_8019DF5C(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker) {
    fn_801C6960(fn_8019DE78(attacker), 20);
}

void fn_8019DF88(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker) {
    fn_801C6960(fn_8019DE78(attacker), 30);
}

// TODO BATTLE_EFFECT_HIT_THREE_TIMES
s32 fn_8019DFB4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 damage = fn_801C256C(trainer, move, attacker, defender, FALSE, fn_8019DF30, 0);
    damage += fn_801C256C(trainer, move, attacker, defender, FALSE, fn_8019DF5C, 0);
    return damage + fn_801C256C(trainer, move, attacker, defender, FALSE, fn_8019DF88, 0);
}

// TODO BATTLE_EFFECT_STEAL_HELD_ITEM
s32 fn_8019E060(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_PREVENT_ESCAPE
s32 fn_8019E064(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_STATUS_NIGHTMARE
s32 fn_8019E06C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_EVA_UP_2_MINIMIZE
s32 fn_8019E074(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_CURSE
s32 fn_8019E07C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_PROTECT
s32 fn_8019E084(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_SET_SPIKES
s32 fn_8019E08C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_FORESIGHT
s32 fn_8019E094(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_ALL_FAINT_3_TURNS
s32 fn_8019E09C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_WEATHER_SANDSTORM
s32 fn_8019E0A4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_SURVIVE_WITH_1_HP
s32 fn_8019E0AC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

void fn_8019E0B4(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker) {
    Unk8019DE78 *moveData = fn_8019DE78(attacker);
    u16 power = fn_801C68C8(moveData);
    if ((attacker == NULL ? 0 : attacker->volatileStatus) & VOLATILE_CONDITION_DEFENSE_CURL) {
        power *= 2;
    }
    fn_801C6960(moveData, power);
}

// TODO BATTLE_EFFECT_DOUBLE_POWER_EACH_TURN_LOCK_INTO
s32 fn_8019E124(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801C256C(trainer, move, attacker, defender, FALSE, fn_8019E0B4, 0);
}

// TODO BATTLE_EFFECT_ATK_UP_2_STATUS_CONFUSION
s32 fn_8019E144(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_DOUBLE_POWER_EACH_TURN
s32 fn_8019E14C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_INFATUATE
s32 fn_8019E15C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

void fn_8019E164(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker) {
    Unk8019DE78 *moveData = fn_8019DE78(attacker);
    u16 friendship;
    fn_801C68C8(moveData);
    friendship = fn_8018043C(trainer, attacker);
    fn_801C6960(moveData, friendship * 10 / 25);
}

// TODO BATTLE_EFFECT_POWER_BASED_ON_FRIENDSHIP
s32 fn_8019E1D0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801C256C(trainer, move, attacker, defender, FALSE, fn_8019E164, 0);
}

void fn_8019E1F0(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker) {
    fn_801C6960(fn_8019DE78(attacker), 40);
}

// TODO BATTLE_EFFECT_RANDOM_POWER_MAYBE_HEAL
s32 fn_8019E21C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801C256C(trainer, move, attacker, defender, FALSE, fn_8019E1F0, 0);
}

void fn_8019E23C(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker) {
    Unk8019DE78 *moveData = fn_8019DE78(attacker);
    u16 friendship;
    fn_801C68C8(moveData);
    friendship = fn_8018043C(trainer, attacker);
    fn_801C6960(moveData, (255 - friendship) * 10 / 25);
}

// TODO BATTLE_EFFECT_POWER_BASED_ON_LOW_FRIENDSHIP
s32 fn_8019E2AC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801C256C(trainer, move, attacker, defender, FALSE, fn_8019E23C, 0);
}

// TODO BATTLE_EFFECT_PREVENT_STATUS
s32 fn_8019E2CC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_THAW_AND_BURN_HIT
s32 fn_8019E2D4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

void fn_8019E2D8(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker) {
    fn_801C6960(fn_8019DE78(attacker), 70);
}

// TODO BATTLE_EFFECT_PSYWAVE
s32 fn_8019E304(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801C256C(trainer, move, attacker, defender, FALSE, fn_8019E2D8, 0);
}

// TODO BATTLE_EFFECT_PASS_STATS_AND_STATUS
s32 fn_8019E324(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_HIT_BEFORE_SWITCH
s32 fn_8019E32C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_REMOVE_HAZARDS_AND_BINDING
s32 fn_8019E33C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_20_DAMAGE_FLAT
s32 fn_8019E340(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 20;
}

// TODO BATTLE_EFFECT_HEAL_HALF_MORE_IN_SUN
s32 fn_8019E348(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    u8 weather = fn_80181718(trainer, NULL, 1);
    s32 x;
    if (weather == BATTLE_WEATHER_NONE) {
        x = fn_80180AC8(trainer, attacker) >> 1;
    } else if (weather == BATTLE_WEATHER_SUNNY) {
        x = fn_80180AC8(trainer, attacker) * 20 / 30;
    } else {
        x = fn_80180AC8(trainer, attacker) >> 2;
    }
    return -x;
}

// TODO BATTLE_EFFECT_UNUSED_133
s32 fn_8019E3E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019E348(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_UNUSED_134
s32 fn_8019E3E4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019E348(trainer, attacker, move, defender);
}

void fn_8019E3E8(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker) {
    Unk8019DE78 *moveData = fn_8019DE78(attacker);
    u8 l;
    u16 h;
    fn_801C6270(fn_801C3AC8(attacker), &h, &l);
    fn_801C6960(moveData, h);
    fn_801C6970(moveData, l);
}

// TODO BATTLE_EFFECT_RANDOM_POWER_BASED_ON_IVS
s32 fn_8019E450(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801C256C(trainer, move, attacker, defender, FALSE, fn_8019E3E8, 0);
}

// TODO BATTLE_EFFECT_WEATHER_RAIN
s32 fn_8019E470(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_WEATHER_SUN
s32 fn_8019E478(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_RAISE_DEF_HIT
s32 fn_8019E480(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_RAISE_ATTACK_HIT
s32 fn_8019E484(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_RAISE_ALL_STATS_HIT
s32 fn_8019E488(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_MAX_ATK_LOSE_HALF_MAX_HP
s32 fn_8019E48C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_COPY_STAT_CHANGES
s32 fn_8019E494(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_MIRROR_COAT
s32 fn_8019E49C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_CHARGE_TURN_DEF_UP
s32 fn_8019E4A4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_FLINCH_DOUBLE_DAMAGE_FLY_OR_BOUNCE
s32 fn_8019E4B4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 damage = fn_8019D8E4(trainer, move, attacker, defender);
    if (fn_80181700(defender) & MOVE_EFFECT_AIRBORNE) {
        damage *= 2;
    }
    return damage;
}

// TODO BATTLE_EFFECT_DOUBLE_DAMAGE_DIG
s32 fn_8019E510(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 damage = fn_8019D8E4(trainer, move, attacker, defender);
    if (fn_80181700(defender) & MOVE_EFFECT_UNDERGROUND) {
        damage *= 2;
    }
    return damage;
}

// TODO BATTLE_EFFECT_HIT_IN_3_TURNS
// TODO Does not match yet: the order in which the arguments are saved
s32 fn_8019E56C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 damage;
    u16 power = fn_8017F5C8(trainer, attacker, move);
    u32 moveType = fn_8017F464(trainer, move, attacker);
    damage = fn_801C298C(attacker,
                         defender,
                         (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OWN_SIDE, defender),
                         move,
                         power,
                         moveType);
    if (fn_80180E1C(trainer, attacker, 50) == TRUE) {
        damage = damage * 15 / 10;
    }
    return damage;
}

// TODO BATTLE_EFFECT_DOUBLE_DAMAGE_FLY_OR_BOUNCE
s32 fn_8019E618(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 damage = fn_8019D8E4(trainer, move, attacker, defender);
    if (fn_80181700(defender) & MOVE_EFFECT_AIRBORNE) {
        damage *= 2;
    }
    return damage;
}

// TODO BATTLE_EFFECT_FLINCH_MINIMIZE_DOUBLE_HIT
s32 fn_8019E674(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 damage = fn_8019D8E4(trainer, move, attacker, defender);
    if (fn_80181700(defender) & MOVE_EFFECT_MINIMIZE) {
        damage *= 2;
    }
    return damage;
}

// TODO BATTLE_EFFECT_SKIP_CHARGE_TURN_IN_SUN
s32 fn_8019E6D0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_THUNDER
s32 fn_8019E6E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_FLEE_FROM_WILD_BATTLE
s32 fn_8019E6E4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_BEAT_UP
s32 fn_8019E6EC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8017CE00 *members[24];
    s32 sum = 0;
    u16 memberCount = fn_801C05F0(NULL, trainer, members, TRUE, TRUE);
    u16 i;
    for (i = 0; i < memberCount; i++) {
        u16 memberSpecies = fn_8017FE6C(trainer, members[i]);
        u8 memberLevel = fn_8017FE74(trainer, members[i]);
        u16 species = fn_80180A4C(trainer, defender);
        u8 defenderLevel = fn_80180A74(trainer, defender);
        sum += fn_801C24B4(move, memberSpecies, memberLevel, species, defenderLevel);
    }
    return sum;
}

// TODO BATTLE_EFFECT_FLY
s32 fn_8019E7C4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_DEF_UP_DOUBLE_ROLLOUT_POWER
s32 fn_8019E7D4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_UNUSED_157
s32 fn_8019E7DC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return -(fn_80180AC8(trainer, attacker) >> 1);
}

// TODO BATTLE_EFFECT_ALWAYS_FLINCH_FIRST_TURN_ONLY
s32 fn_8019E804(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_UPROAR
s32 fn_8019E80C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_STOCKPILE
s32 fn_8019E81C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_SWALLOW
s32 fn_8019E8BC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    u32 stockpileCount = 1;
    s16 shift;
    s16 divisor = 1;
    if (fn_8019E89C(attacker)) {
        stockpileCount = fn_8019E89C(attacker);
    }
    shift = 3 - stockpileCount;
    if (shift < 0) {
        shift = 0;
    }
    divisor <<= shift;
    return -(fn_80180AC8(trainer, attacker) / divisor);
}

// TODO BATTLE_EFFECT_WEATHER_HAIL
s32 fn_8019E944(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_TORMENT
s32 fn_8019E94C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_SP_ATK_UP_CAUSE_CONFUSION
s32 fn_8019E954(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_STATUS_BURN
s32 fn_8019E95C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_FAINT_AND_ATK_SP_ATK_DOWN_2
s32 fn_8019E964(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_DOUBLE_POWER_WHEN_STATUSED
s32 fn_8019E96C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 damage = fn_8019D8E4(trainer, move, attacker, defender);
    if (fn_80180C24(trainer, attacker) == TRUE) {
        damage *= 2;
    }
    return damage;
}

// TODO BATTLE_EFFECT_HIT_LAST_WHIFF_IF_HIT
s32 fn_8019E9CC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_DOUBLE_POWER_AND_CURE_PARALYSIS
s32 fn_8019E9D0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 damage = fn_8019D8E4(trainer, move, attacker, defender);
    if (fn_8017EBC8(defender) & MON_CONDITION_PARALYSIS) {
        damage *= 2;
    }
    return damage;
}

// TODO BATTLE_EFFECT_MAKE_GLOBAL_TARGET
s32 fn_8019EA2C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_SP_DEF_UP_DOUBLE_ELECTRIC_POWER
s32 fn_8019EAD4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_TAUNT
s32 fn_8019EADC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_BOOST_ALLY_POWER_BY_50_PERCENT
s32 fn_8019EAE4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_SWITCH_HELD_ITEMS
s32 fn_8019EAEC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_COPY_ABILITY
s32 fn_8019EAF4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_HEAL_IN_3_TURNS
s32 fn_8019EAFC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_USE_RANDOM_ALLY_MOVE
s32 fn_8019EB04(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_GROUND_TRAP_USER_CONTINUOUS_HEAL
s32 fn_8019EB0C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_LOWER_OWN_ATK_AND_DEF
s32 fn_8019EB14(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_APPLY_MAGIC_COAT
s32 fn_8019EB18(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_RECYCLE
s32 fn_8019EB20(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_DOUBLE_POWER_IF_HIT
s32 fn_8019EB28(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_REMOVE_SCREENS
s32 fn_8019EB38(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_STATUS_SLEEP_NEXT_TURN
s32 fn_8019EB48(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_REMOVE_HELD_ITEM
s32 fn_8019EB50(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_SET_HP_EQUAL_TO_USER
s32 fn_8019EB54(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 attackerHP = fn_80180A9C(trainer, attacker);
    s32 defenderHP = fn_80180A9C(trainer, defender);
    return (defenderHP <= attackerHP) ? 0 : defenderHP - attackerHP;
}

void fn_8019EBB8(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker) {
    Unk8019DE78 *moveData = fn_8019DE78(attacker);
    u16 attackerHP = fn_80180A9C(trainer, attacker);
    u16 attackerMaxHP = fn_80180AC8(trainer, attacker);
    u16 power = fn_801C68C8(moveData);
    u16 v = power * attackerHP / attackerMaxHP;
    if (v == 0) {
        v = 1;
    }
    fn_801C6960(moveData, v);
}

// TODO BATTLE_EFFECT_DECREASE_POWER_WITH_LESS_USER_HP
s32 fn_8019EC48(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801C256C(trainer, move, attacker, defender, FALSE, fn_8019EBB8, 0);
}

// TODO BATTLE_EFFECT_SWITCH_ABILITIES
s32 fn_8019EC68(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_MAKE_SHARED_MOVES_UNUSEABLE
s32 fn_8019EC70(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_HEAL_STATUS
s32 fn_8019EC78(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_REMOVE_ALL_PP_ON_DEFEAT
s32 fn_8019EC80(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_STEAL_STATUS_MOVE
s32 fn_8019EC88(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

void fn_8019EC90(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker) {
    Unk8019DE78 *moveData = fn_8019DE78(attacker);
    u16 attackerSpecies = fn_80180A4C(trainer, attacker);
    s32 damage = fn_803D3400(lbl_8063CE34.speciesData.fn_80391DEC(attackerSpecies));
    fn_801C6960(moveData, damage);
}

// TODO BATTLE_EFFECT_INCREASE_POWER_WITH_WEIGHT
s32 fn_8019ED0C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801C256C(trainer, move, attacker, defender, FALSE, fn_8019EC90, 0);
}

// TODO BATTLE_EFFECT_SECRET_POWER
s32 fn_8019ED2C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_RECOIL_THIRD
s32 fn_8019ED30(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_CONFUSE_ALL
s32 fn_8019ED34(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_HIGH_CRITICAL_BURN_HIT
s32 fn_8019ED3C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_HALVE_ELECTRIC_DAMAGE
s32 fn_8019ED40(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_BADLY_POISON_HIT
s32 fn_8019ED48(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

void fn_8019ED4C(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker) {
    u8 weather = fn_80181718(trainer, NULL, 1);
    Unk8019DE78 *moveData = fn_8019DE78(attacker);
    u16 type;
    if (weather == BATTLE_WEATHER_RAINING) {
        type = TYPE_WATER;
    } else if (weather == BATTLE_WEATHER_SANDSTORM) {
        type = TYPE_ROCK;
    } else if (weather == BATTLE_WEATHER_SUNNY) {
        type = TYPE_FIRE;
    } else if (weather == BATTLE_WEATHER_HAILING) {
        type = TYPE_ICE;
    } else {
        type = TYPE_NORMAL;
    }
    fn_801C6970(moveData, type);
}

// TODO BATTLE_EFFECT_USER_SP_ATK_DOWN_2
s32 fn_8019EE5C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_ATK_DEF_DOWN
s32 fn_8019EE60(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_DEF_SPD_UP
s32 fn_8019EE68(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_HIT_FLY
s32 fn_8019EE70(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_ATK_DEF_UP
s32 fn_8019EE74(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_HIGH_CRITICAL_POISON_HIT
s32 fn_8019EE7C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_HALVE_FIRE_DAMAGE
s32 fn_8019EE80(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_SP_ATK_SP_DEF_UP
s32 fn_8019EE88(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_ATK_SPD_UP
s32 fn_8019EE90(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_CAMOUFLAGE
s32 fn_8019EE98(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_HEAL_HALF_REMOVE_FLYING_TYPE
s32 fn_8019EEA0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_GRAVITY
s32 fn_8019EEA8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_IGNORE_EVATION_REMOVE_DARK_IMMUNE
s32 fn_8019EEB0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_DOUBLE_POWER_HEAL_SLEEP
s32 fn_8019EEB4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 damage = fn_8019D8E4(trainer, move, attacker, defender);
    if (fn_8017EBC8(defender) & MON_CONDITION_SLEEP) {
        damage *= 2;
    }
    return damage;
}

// TODO BATTLE_EFFECT_SPEED_DOWN_HIT
s32 fn_8019EF10(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_POWER_BASED_ON_LOW_SPEED
s32 fn_8019EF20(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_FAINT_AND_FULL_HEAL_NEXT_MON
s32 fn_8019EF30(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_DOUBLE_POWER_WHEN_BELOW_HALF
s32 fn_8019EF38(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_NATURAL_GIFT
s32 fn_8019EF48(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_REMOVE_PROTECT
s32 fn_8019EF58(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_EAT_BERRY
s32 fn_8019EF68(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_DOUBLE_SPEED_3_TURNS
s32 fn_8019EF78(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_RANDOM_STAT_UP_2
s32 fn_8019EF80(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_METAL_BURST
s32 fn_8019EF88(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_SWITCH_HIT
s32 fn_8019EF98(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_DEF_SPD_DOWN_HIT
s32 fn_8019EFA8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_DOUBLE_POWER_IF_MOVING_SECOND
s32 fn_8019EFB8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_DOUBLE_POWER_IF_TARGET_HIT
s32 fn_8019EFC8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_PREVENT_ITEM_USE
s32 fn_8019EFD8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_FLING
s32 fn_8019EFE0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_TRANSFER_STATUS
s32 fn_8019EFF0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_HIGHER_POWER_WHEN_LOW_PP
s32 fn_8019EFF8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_PREVENT_HEALING
s32 fn_8019F008(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_INCREASE_POWER_WITH_MORE_HP
s32 fn_8019F010(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_SWAP_ATK_DEF
s32 fn_8019F020(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_SUPRESS_ABILITY
s32 fn_8019F028(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_PREVENT_CRITS
s32 fn_8019F030(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_USE_MOVE_FIRST
s32 fn_8019F038(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_USE_LAST_USED_MOVE
s32 fn_8019F040(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_SWAP_ATK_SP_ATK_STAT_CHANGES
s32 fn_8019F048(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_SWAP_DEF_SP_DEF_STAT_CHANGES
s32 fn_8019F050(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_INCREASE_POWER_WITH_MORE_STAT_UP
s32 fn_8019F058(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_FAIL_IF_NOT_USED_ALL_OTHER_MOVES
s32 fn_8019F068(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_SET_ABILITY_TO_INSOMNIA
s32 fn_8019F078(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_HIT_FIRST_IF_TARGET_ATTACKING
s32 fn_8019F080(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_TOXIC_SPIKES
s32 fn_8019F090(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_SWAP_STAT_CHANGES
s32 fn_8019F098(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_RESTORE_HP_EVERY_TURN
s32 fn_8019F0A0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_GIVE_GROUND_IMMUNITY
s32 fn_8019F0A8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_RECOIL_BURN_HIT
s32 fn_8019F0B0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_STRUGGLE
s32 fn_8019F0C0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_DIVE
s32 fn_8019F0D0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_DIG
s32 fn_8019F0E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_DOUBLE_DAMAGE_DIVE
s32 fn_8019F0F0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_REMOVE_HAZARDS_SCREENS_EVA_DOWN
s32 fn_8019F100(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_TRICK_ROOM
s32 fn_8019F108(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_BLIZZARD
s32 fn_8019F110(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_WHIRLPOOL
s32 fn_8019F120(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_RECOIL_PARALYZE_HIT
s32 fn_8019F128(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_BOUNCE
s32 fn_8019F138(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_UNUSED_264
s32 fn_8019F148(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_SP_ATK_DOWN_2_OPPOSITE_GENDER
s32 fn_8019F150(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_STEALTH_ROCK
s32 fn_8019F158(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_CHATTER
s32 fn_8019F160(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_JUDGEMENT
s32 fn_8019F170(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_RECOIL_HALF
s32 fn_8019F180(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_FAINT_FULL_RESTORE_NEXT_MON
s32 fn_8019F190(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_LOWER_SP_DEF_2_HIT
s32 fn_8019F198(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_SHADOW_FORCE
s32 fn_8019F1A8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_FLINCH_BURN_HIT
s32 fn_8019F1B8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_FLINCH_FREEZE_HIT
s32 fn_8019F1C8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_FLINCH_PARALYZE_HIT
s32 fn_8019F1D8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_RAISE_SP_ATK_HIT
s32 fn_8019F1E8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

s32 fn_8019F1F8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_HIT
s32 fn_8019F200(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_STATUS_SLEEP
s32 fn_8019F21C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_POISON_HIT
s32 fn_8019F224(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_RECOVER_HALF_DAMAGE_DEALT
s32 fn_8019F240(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_BURN_HIT
s32 fn_8019F25C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_FREEZE_HIT
s32 fn_8019F278(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_PARALYZE_HIT
s32 fn_8019F294(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_HALVE_DEFENSE
s32 fn_8019F2B0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_RECOVER_DAMAGE_SLEEP
s32 fn_8019F2CC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_COPY_MOVE
s32 fn_8019F2E8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_ATK_UP
s32 fn_8019F2F0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_DEF_UP
s32 fn_8019F2F8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_SP_ATK_UP
s32 fn_8019F300(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_EVA_UP
s32 fn_8019F308(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_BYPASS_ACCURACY
s32 fn_8019F310(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_ATK_DOWN
s32 fn_8019F32C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_DEF_DOWN
s32 fn_8019F334(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_SPEED_DOWN
s32 fn_8019F33C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_ACC_DOWN
s32 fn_8019F344(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_EVA_DOWN
s32 fn_8019F34C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_RESET_STAT_CHANGES
s32 fn_8019F354(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_BIDE
s32 fn_8019F35C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_CONTINUE_AND_CONFUSE_SELF
s32 fn_8019F364(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_FORCE_SWITCH
s32 fn_8019F380(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_CONVERSION
s32 fn_8019F3C4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_FLINCH_HIT
s32 fn_8019F3CC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_RESTORE_HALF_HP
s32 fn_8019F3E8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return -(fn_80180AC8(trainer, attacker) >> 1);
}

// TODO BATTLE_EFFECT_STATUS_BADLY_POISON
s32 fn_8019F410(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_INCREASE_PRIZE_MONEY
s32 fn_8019F418(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_SET_LIGHT_SCREEN
s32 fn_8019F434(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_TRI_ATTACK
s32 fn_8019F43C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_REST
s32 fn_8019F458(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return -fn_80180AC8(trainer, attacker);
}

// TODO BATTLE_EFFECT_ONE_HIT_KO
s32 fn_8019F480(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_8017FE7C(fn_8017D118(member));
}

// TODO BATTLE_EFFECT_CHARGE_TURN_HIGH_CRIT
s32 fn_8019F4AC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_HALVE_HP
s32 fn_8019F4C8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_40_DAMAGE_FLAT
s32 fn_8019F4E4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 40;
}

// TODO BATTLE_EFFECT_BIND_HIT
s32 fn_8019F4EC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_HIGH_CRITICAL
s32 fn_8019F508(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_HIT_TWICE
s32 fn_8019F524(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0) * 2;
}

// TODO BATTLE_EFFECT_CRASH_ON_MISS
s32 fn_8019F560(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_PREVENT_STAT_REDUCTION
s32 fn_8019F57C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_CRIT_UP_2
s32 fn_8019F584(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_RECOIL_QUARTER
s32 fn_8019F58C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_STATUS_CONFUSE
s32 fn_8019F5A8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_ATK_UP_2
s32 fn_8019F5B0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_DEF_UP_2
s32 fn_8019F5B8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_SPEED_UP_2
s32 fn_8019F5C0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_SP_ATK_UP_2
s32 fn_8019F5C8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_SP_DEF_UP_2
s32 fn_8019F5D0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_TRANSFORM
s32 fn_8019F5D8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_ATK_DOWN_2
s32 fn_8019F5E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_DEF_DOWN_2
s32 fn_8019F5E8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_SPEED_DOWN_2
s32 fn_8019F5F0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_SP_DEF_DOWN_2
s32 fn_8019F5F8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_SET_REFLECT
s32 fn_8019F600(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_STATUS_POISON
s32 fn_8019F608(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_STATUS_PARALYZE
s32 fn_8019F610(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_LOWER_ATTACK_HIT
s32 fn_8019F618(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_LOWER_DEFENSE_HIT
s32 fn_8019F634(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_LOWER_SPEED_HIT
s32 fn_8019F650(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_LOWER_SP_ATK_HIT
s32 fn_8019F66C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_LOWER_SP_DEF_HIT
s32 fn_8019F688(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_LOWER_ACCURACY_HIT
s32 fn_8019F6A4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_CHARGE_TURN_HIGH_CRIT_FLINCH
s32 fn_8019F6C0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_CONFUSE_HIT
s32 fn_8019F6DC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_POISON_MULTI_HIT
s32 fn_8019F6F8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0) * 2;
}

// TODO BATTLE_EFFECT_PRIORITY_NEG_1_BYPASS_ACCURACY
s32 fn_8019F734(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_SET_SUBSTITUTE
s32 fn_8019F750(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_RECHARGE_AFTER
s32 fn_8019F758(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_RAISE_ATK_WHEN_HIT
s32 fn_8019F774(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_COPY_MOVE_FOR_BATTLE
s32 fn_8019F77C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_CALL_RANDOM_MOVE
s32 fn_8019F784(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_STATUS_LEECH_SEED
s32 fn_8019F78C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_DO_NOTHING
s32 fn_8019F794(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_DISABLE
s32 fn_8019F79C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_LEVEL_DAMAGE_FLAT
s32 fn_8019F7A4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_80180A74(trainer, attacker);
}

// TODO BATTLE_EFFECT_RANDOM_DAMAGE_1_TO_150_LEVEL
s32 fn_8019F7C8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_80180A74(trainer, attacker);
}

// TODO BATTLE_EFFECT_COUNTER
s32 fn_8019F7EC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_ENCORE
s32 fn_8019F7F4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_AVERAGE_HP
s32 fn_8019F7FC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    s32 attackerHP = fn_80180A9C(trainer, attacker);
    s32 memberHP = fn_8017FE7C(fn_8017D118(member));
    return memberHP - (attackerHP + memberHP) / 2;
}

// TODO BATTLE_EFFECT_DAMAGE_WHILE_ASLEEP
s32 fn_8019F854(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_CONVERSION2
s32 fn_8019F870(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_NEXT_ATTACK_ALWAYS_HITS
s32 fn_8019F878(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_LEARN_MOVE_PERMANENT
s32 fn_8019F880(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_USE_RANDOM_LEARNED_MOVE_SLEEP
s32 fn_8019F888(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_KO_MON_THAT_DEFEATED_USER
s32 fn_8019F890(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_8017FE7C(fn_8017D118(member));
}

void fn_8019F8BC(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker) {
    Unk8019DE78 *moveData = fn_8019DE78(attacker);
    u16 attackerHP = fn_80180A9C(trainer, attacker);
    u16 attackerMaxHP = fn_80180AC8(trainer, attacker);
    s32 damage = fn_803D01BC(attackerHP, attackerMaxHP);
    fn_801C6960(moveData, damage);
}

// TODO BATTLE_EFFECT_INCREASE_POWER_WITH_LESS_HP
s32 fn_8019F938(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, fn_8019F8BC, 0);
}

// TODO BATTLE_EFFECT_DECREASE_LAST_MOVE_PP
s32 fn_8019F958(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 5;
}

// TODO BATTLE_EFFECT_CURE_PARTY_STATUS
s32 fn_8019F9DC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_PRIORITY_1
s32 fn_8019F9E4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

void fn_8019FA00(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker) {
    fn_801C6960(fn_8019DE78(attacker), 10);
}

void fn_8019FA2C(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker) {
    fn_801C6960(fn_8019DE78(attacker), 20);
}

void fn_8019FA58(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker) {
    fn_801C6960(fn_8019DE78(attacker), 30);
}

// TODO BATTLE_EFFECT_HIT_THREE_TIMES
s32 fn_8019FA84(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    s32 damage = fn_801C297C(trainer, move, attacker, member, FALSE, fn_8019FA00, 0);
    damage += fn_801C297C(trainer, move, attacker, member, FALSE, fn_8019FA2C, 0);
    return damage + fn_801C297C(trainer, move, attacker, member, FALSE, fn_8019FA58, 0);
}

// TODO BATTLE_EFFECT_STEAL_HELD_ITEM
s32 fn_8019FB30(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_PREVENT_ESCAPE
s32 fn_8019FB4C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_STATUS_NIGHTMARE
s32 fn_8019FB54(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_EVA_UP_2_MINIMIZE
s32 fn_8019FB5C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_CURSE
s32 fn_8019FB64(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_PROTECT
s32 fn_8019FB6C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_SET_SPIKES
s32 fn_8019FB74(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_FORESIGHT
s32 fn_8019FB7C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_ALL_FAINT_3_TURNS
s32 fn_8019FB84(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_WEATHER_SANDSTORM
s32 fn_8019FB8C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_SURVIVE_WITH_1_HP
s32 fn_8019FB94(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

void fn_8019FB9C(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker) {
    Unk8019DE78 *moveData = fn_8019DE78(attacker);
    u16 power = fn_801C68C8(moveData);
    if ((attacker == NULL ? 0 : attacker->volatileStatus) & VOLATILE_CONDITION_DEFENSE_CURL) {
        power *= 2;
    }
    fn_801C6960(moveData, power);
}

// TODO BATTLE_EFFECT_DOUBLE_POWER_EACH_TURN_LOCK_INTO
s32 fn_8019FC0C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, fn_8019FB9C, 0);
}

// TODO BATTLE_EFFECT_ATK_UP_2_STATUS_CONFUSION
s32 fn_8019FC2C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_DOUBLE_POWER_EACH_TURN
s32 fn_8019FC34(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_INFATUATE
s32 fn_8019FC50(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

void fn_8019FC58(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker) {
    Unk8019DE78 *moveData = fn_8019DE78(attacker);
    u16 friendship;
    fn_801C68C8(moveData);
    friendship = fn_8018043C(trainer, attacker);
    fn_801C6960(moveData, friendship * 10 / 25);
}

// TODO BATTLE_EFFECT_POWER_BASED_ON_FRIENDSHIP
s32 fn_8019FCC4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, fn_8019FC58, 0);
}

void fn_8019FCE4(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker) {
    fn_801C6960(fn_8019DE78(attacker), 40);
}

// TODO BATTLE_EFFECT_RANDOM_POWER_MAYBE_HEAL
s32 fn_8019FD10(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, fn_8019FCE4, 0);
}

void fn_8019FD30(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker) {
    Unk8019DE78 *moveData = fn_8019DE78(attacker);
    u16 friendship;
    fn_801C68C8(moveData);
    friendship = fn_8018043C(trainer, attacker);
    fn_801C6960(moveData, (255 - friendship) * 10 / 25);
}

// TODO BATTLE_EFFECT_POWER_BASED_ON_LOW_FRIENDSHIP
s32 fn_8019FDA0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, fn_8019FD30, 0);
}

// TODO BATTLE_EFFECT_PREVENT_STATUS
s32 fn_8019FDC0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_THAW_AND_BURN_HIT
s32 fn_8019FDC8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

void fn_8019FDE4(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker) {
    fn_801C6960(fn_8019DE78(attacker), 70);
}

// TODO BATTLE_EFFECT_PSYWAVE
s32 fn_8019FE10(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, fn_8019FDE4, 0);
}

// TODO BATTLE_EFFECT_PASS_STATS_AND_STATUS
s32 fn_8019FE30(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_HIT_BEFORE_SWITCH
s32 fn_8019FE38(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0) * 2;
}

// TODO BATTLE_EFFECT_REMOVE_HAZARDS_AND_BINDING
s32 fn_8019FE74(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_20_DAMAGE_FLAT
s32 fn_8019FE90(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 20;
}

// TODO BATTLE_EFFECT_HEAL_HALF_MORE_IN_SUN
s32 fn_8019FE98(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    u8 weather = fn_80181718(trainer, NULL, 1);
    s32 x;
    if (weather == BATTLE_WEATHER_NONE) {
        x = fn_80180AC8(trainer, attacker) >> 1;
    } else if (weather == BATTLE_WEATHER_SUNNY) {
        x = fn_80180AC8(trainer, attacker) * 20 / 30;
    } else {
        x = fn_80180AC8(trainer, attacker) >> 2;
    }
    return -x;
}

// TODO BATTLE_EFFECT_UNUSED_133
s32 fn_8019FF30(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_8019FE98(trainer, attacker, move, member);
}

// TODO BATTLE_EFFECT_UNUSED_134
s32 fn_8019FF34(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_8019FE98(trainer, attacker, move, member);
}

void fn_8019FF38(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker) {
    Unk8019DE78 *moveData = fn_8019DE78(attacker);
    u8 l;
    u16 h;
    fn_801C6270(fn_801C3AC8(attacker), &h, &l);
    fn_801C6960(moveData, h);
    fn_801C6970(moveData, l);
}

// TODO BATTLE_EFFECT_RANDOM_POWER_BASED_ON_IVS
s32 fn_8019FFA0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, fn_8019FF38, 0);
}

// TODO BATTLE_EFFECT_WEATHER_RAIN
s32 fn_8019FFC0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_WEATHER_SUN
s32 fn_8019FFC8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_RAISE_DEF_HIT
s32 fn_8019FFD0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_RAISE_ATTACK_HIT
s32 fn_8019FFEC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_RAISE_ALL_STATS_HIT
s32 fn_801A0008(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_MAX_ATK_LOSE_HALF_MAX_HP
s32 fn_801A0024(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_COPY_STAT_CHANGES
s32 fn_801A002C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_MIRROR_COAT
s32 fn_801A0034(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_CHARGE_TURN_DEF_UP
s32 fn_801A003C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_FLINCH_DOUBLE_DAMAGE_FLY_OR_BOUNCE
s32 fn_801A0058(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_DOUBLE_DAMAGE_DIG
s32 fn_801A0074(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_HIT_IN_3_TURNS
// TODO Does not match yet: the order in which the arguments are saved
s32 fn_801A0090(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    u16 power = fn_8017F5C8(trainer, attacker, move);
    u32 moveType = fn_8017F464(trainer, move, attacker);
    s32 damage =
        fn_801C2984(attacker, member, (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OWN_SIDE, member), move, power, moveType);
    if (fn_80180E1C(trainer, attacker, 50) == TRUE) {
        damage = damage * 15 / 10;
    }
    return damage;
}

// TODO BATTLE_EFFECT_DOUBLE_DAMAGE_FLY_OR_BOUNCE
s32 fn_801A013C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_FLINCH_MINIMIZE_DOUBLE_HIT
s32 fn_801A0158(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_SKIP_CHARGE_TURN_IN_SUN
s32 fn_801A0174(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_THUNDER
s32 fn_801A0190(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_FLEE_FROM_WILD_BATTLE
s32 fn_801A01AC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_BEAT_UP
s32 fn_801A01B4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    Unk8017CE00 *members[24];
    s32 sum = 0;
    u16 memberCount = fn_801C05F0(NULL, trainer, members, TRUE, TRUE);
    u16 i;
    for (i = 0; i < memberCount; i++) {
        u16 memberSpecies = fn_8017FE6C(trainer, members[i]);
        u8 memberLevel = fn_8017FE74(trainer, members[i]);
        u16 z = fn_8017FE6C(trainer, member);
        u8 memberMemberLevel = fn_8017FE74(trainer, member);
        sum += fn_801C24B4(move, memberSpecies, memberLevel, z, memberMemberLevel);
    }
    return sum;
}

// TODO BATTLE_EFFECT_FLY
s32 fn_801A028C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_DEF_UP_DOUBLE_ROLLOUT_POWER
s32 fn_801A02A8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_UNUSED_157
s32 fn_801A02B0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return -(fn_80180AC8(trainer, attacker) >> 1);
}

// TODO BATTLE_EFFECT_ALWAYS_FLINCH_FIRST_TURN_ONLY
s32 fn_801A02D8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_UPROAR
s32 fn_801A02E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_STOCKPILE
s32 fn_801A02FC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_SPIT_UP
s32 fn_801A0304(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    s16 stockpileCount = 1;
    if (fn_8019E89C(attacker)) {
        stockpileCount = fn_8019E89C(attacker);
    }
    return stockpileCount * fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_SWALLOW
s32 fn_801A0388(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    u32 stockpileCount = 1;
    s16 shift;
    s16 divisor = 1;
    if (fn_8019E89C(attacker)) {
        stockpileCount = fn_8019E89C(attacker);
    }
    shift = 3 - stockpileCount;
    if (shift < 0) {
        shift = 0;
    }
    divisor <<= shift;
    return -(fn_80180AC8(trainer, attacker) / divisor);
}

// TODO BATTLE_EFFECT_WEATHER_HAIL
s32 fn_801A0410(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_TORMENT
s32 fn_801A0418(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_SP_ATK_UP_CAUSE_CONFUSION
s32 fn_801A0420(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_STATUS_BURN
s32 fn_801A0428(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_FAINT_AND_ATK_SP_ATK_DOWN_2
s32 fn_801A0430(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_DOUBLE_POWER_WHEN_STATUSED
s32 fn_801A0438(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    s32 damage = fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
    if (fn_80180C24(trainer, attacker) == TRUE) {
        damage *= 2;
    }
    return damage;
}

// TODO BATTLE_EFFECT_HIT_LAST_WHIFF_IF_HIT
s32 fn_801A04A4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_DOUBLE_POWER_AND_CURE_PARALYSIS
s32 fn_801A04C0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_MAKE_GLOBAL_TARGET
s32 fn_801A04DC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_SP_DEF_UP_DOUBLE_ELECTRIC_POWER
s32 fn_801A0584(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_TAUNT
s32 fn_801A058C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_BOOST_ALLY_POWER_BY_50_PERCENT
s32 fn_801A0594(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_SWITCH_HELD_ITEMS
s32 fn_801A059C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_COPY_ABILITY
s32 fn_801A05A4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_HEAL_IN_3_TURNS
s32 fn_801A05AC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_USE_RANDOM_ALLY_MOVE
s32 fn_801A05B4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_GROUND_TRAP_USER_CONTINUOUS_HEAL
s32 fn_801A05BC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_LOWER_OWN_ATK_AND_DEF
s32 fn_801A05C4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_APPLY_MAGIC_COAT
s32 fn_801A05E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_RECYCLE
s32 fn_801A05E8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_DOUBLE_POWER_IF_HIT
s32 fn_801A05F0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_REMOVE_SCREENS
s32 fn_801A060C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_STATUS_SLEEP_NEXT_TURN
s32 fn_801A0628(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_REMOVE_HELD_ITEM
s32 fn_801A0630(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_SET_HP_EQUAL_TO_USER
s32 fn_801A064C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    s32 attackerHP = fn_80180A9C(trainer, attacker);
    s32 memberHP = fn_8017FE7C(fn_8017D118(member));
    return (memberHP <= attackerHP) ? 0 : memberHP - attackerHP;
}

void fn_801A06AC(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker) {
    Unk8019DE78 *moveData = fn_8019DE78(attacker);
    u16 attackerHP = fn_80180A9C(trainer, attacker);
    u16 attackerMaxHP = fn_80180AC8(trainer, attacker);
    u16 power = fn_801C68C8(moveData);
    u16 v = power * attackerHP / attackerMaxHP;
    if (v == 0) {
        v = 1;
    }
    fn_801C6960(moveData, v);
}

// TODO BATTLE_EFFECT_DECREASE_POWER_WITH_LESS_USER_HP
s32 fn_801A073C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, fn_801A06AC, 0);
}

// TODO BATTLE_EFFECT_SWITCH_ABILITIES
s32 fn_801A075C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_MAKE_SHARED_MOVES_UNUSEABLE
s32 fn_801A0764(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_HEAL_STATUS
s32 fn_801A076C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_REMOVE_ALL_PP_ON_DEFEAT
s32 fn_801A0774(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_STEAL_STATUS_MOVE
s32 fn_801A077C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

void fn_801A0784(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker) {
    Unk8019DE78 *moveData = fn_8019DE78(attacker);
    u16 attackerSpecies = fn_80180A4C(trainer, attacker);
    s32 damage = fn_803D3400(lbl_8063CE34.speciesData.fn_80391DEC(attackerSpecies));
    fn_801C6960(moveData, damage);
}

// TODO BATTLE_EFFECT_INCREASE_POWER_WITH_WEIGHT
s32 fn_801A0800(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, fn_801A0784, 0);
}

// TODO BATTLE_EFFECT_SECRET_POWER
s32 fn_801A0820(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_RECOIL_THIRD
s32 fn_801A083C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_CONFUSE_ALL
s32 fn_801A0858(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_HIGH_CRITICAL_BURN_HIT
s32 fn_801A0860(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_HALVE_ELECTRIC_DAMAGE
s32 fn_801A087C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_BADLY_POISON_HIT
s32 fn_801A0884(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

void fn_801A08A0(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker) {
    u8 weather = fn_80181718(trainer, NULL, 1);
    Unk8019DE78 *moveData = fn_8019DE78(attacker);
    u16 type;
    if (weather == BATTLE_WEATHER_RAINING) {
        type = TYPE_WATER;
    } else if (weather == BATTLE_WEATHER_SANDSTORM) {
        type = TYPE_ROCK;
    } else if (weather == BATTLE_WEATHER_SUNNY) {
        type = TYPE_FIRE;
    } else if (weather == BATTLE_WEATHER_HAILING) {
        type = TYPE_ICE;
    } else {
        type = TYPE_NORMAL;
    }
    fn_801C6970(moveData, type);
}

// TODO BATTLE_EFFECT_USER_SP_ATK_DOWN_2
s32 fn_801A09B0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_ATK_DEF_DOWN
s32 fn_801A09CC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_DEF_SPD_UP
s32 fn_801A09D4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_HIT_FLY
s32 fn_801A09DC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_ATK_DEF_UP
s32 fn_801A09F8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_HIGH_CRITICAL_POISON_HIT
s32 fn_801A0A00(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_HALVE_FIRE_DAMAGE
s32 fn_801A0A1C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_SP_ATK_SP_DEF_UP
s32 fn_801A0A24(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_ATK_SPD_UP
s32 fn_801A0A2C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_CAMOUFLAGE
s32 fn_801A0A34(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_HEAL_HALF_REMOVE_FLYING_TYPE
s32 fn_801A0A3C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_GRAVITY
s32 fn_801A0A44(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_IGNORE_EVATION_REMOVE_DARK_IMMUNE
s32 fn_801A0A4C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_DOUBLE_POWER_HEAL_SLEEP
s32 fn_801A0A54(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_SPEED_DOWN_HIT
s32 fn_801A0A5C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_POWER_BASED_ON_LOW_SPEED
s32 fn_801A0A64(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_FAINT_AND_FULL_HEAL_NEXT_MON
s32 fn_801A0A6C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_DOUBLE_POWER_WHEN_BELOW_HALF
s32 fn_801A0A74(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_NATURAL_GIFT
s32 fn_801A0A7C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_REMOVE_PROTECT
s32 fn_801A0A84(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_EAT_BERRY
s32 fn_801A0A8C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_DOUBLE_SPEED_3_TURNS
s32 fn_801A0A94(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_RANDOM_STAT_UP_2
s32 fn_801A0A9C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_METAL_BURST
s32 fn_801A0AA4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_SWITCH_HIT
s32 fn_801A0AAC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_DEF_SPD_DOWN_HIT
s32 fn_801A0AB4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_DOUBLE_POWER_IF_MOVING_SECOND
s32 fn_801A0ABC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_DOUBLE_POWER_IF_TARGET_HIT
s32 fn_801A0AC4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_PREVENT_ITEM_USE
s32 fn_801A0ACC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_FLING
s32 fn_801A0AD4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_TRANSFER_STATUS
s32 fn_801A0ADC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_HIGHER_POWER_WHEN_LOW_PP
s32 fn_801A0AE4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_PREVENT_HEALING
s32 fn_801A0AEC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_INCREASE_POWER_WITH_MORE_HP
s32 fn_801A0AF4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_SWAP_ATK_DEF
s32 fn_801A0AFC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_SUPRESS_ABILITY
s32 fn_801A0B04(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_PREVENT_CRITS
s32 fn_801A0B0C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_USE_MOVE_FIRST
s32 fn_801A0B14(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_USE_LAST_USED_MOVE
s32 fn_801A0B1C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_SWAP_ATK_SP_ATK_STAT_CHANGES
s32 fn_801A0B24(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_SWAP_DEF_SP_DEF_STAT_CHANGES
s32 fn_801A0B2C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_INCREASE_POWER_WITH_MORE_STAT_UP
s32 fn_801A0B34(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_FAIL_IF_NOT_USED_ALL_OTHER_MOVES
s32 fn_801A0B3C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_SET_ABILITY_TO_INSOMNIA
s32 fn_801A0B44(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_HIT_FIRST_IF_TARGET_ATTACKING
s32 fn_801A0B4C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_TOXIC_SPIKES
s32 fn_801A0B54(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_SWAP_STAT_CHANGES
s32 fn_801A0B5C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_RESTORE_HP_EVERY_TURN
s32 fn_801A0B64(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_GIVE_GROUND_IMMUNITY
s32 fn_801A0B6C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_RECOIL_BURN_HIT
s32 fn_801A0B74(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_STRUGGLE
s32 fn_801A0B7C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_DIVE
s32 fn_801A0B84(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_DIG
s32 fn_801A0B8C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_DOUBLE_DAMAGE_DIVE
s32 fn_801A0B94(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_REMOVE_HAZARDS_SCREENS_EVA_DOWN
s32 fn_801A0B9C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_TRICK_ROOM
s32 fn_801A0BA4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_BLIZZARD
s32 fn_801A0BAC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_WHIRLPOOL
s32 fn_801A0BB4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_RECOIL_PARALYZE_HIT
s32 fn_801A0BBC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_BOUNCE
s32 fn_801A0BC4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_UNUSED_264
s32 fn_801A0BCC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_SP_ATK_DOWN_2_OPPOSITE_GENDER
s32 fn_801A0BD4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_STEALTH_ROCK
s32 fn_801A0BDC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_CHATTER
s32 fn_801A0BE4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_JUDGEMENT
s32 fn_801A0BEC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_RECOIL_HALF
s32 fn_801A0BF4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_FAINT_FULL_RESTORE_NEXT_MON
s32 fn_801A0BFC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_LOWER_SP_DEF_2_HIT
s32 fn_801A0C04(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_SHADOW_FORCE
s32 fn_801A0C0C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_FLINCH_BURN_HIT
s32 fn_801A0C14(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_FLINCH_FREEZE_HIT
s32 fn_801A0C1C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_FLINCH_PARALYZE_HIT
s32 fn_801A0C24(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_RAISE_SP_ATK_HIT
s32 fn_801A0C2C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member) {
    return 0;
}

#pragma pop

u32 fn_801A11B8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 1;
}

// TODO BATTLE_EFFECT_POISON_HIT
u32 fn_801A13DC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_RECOVER_HALF_DAMAGE_DEALT
u32 fn_801A13E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_BURN_HIT
u32 fn_801A13E4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_FREEZE_HIT
u32 fn_801A13E8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_PARALYZE_HIT
u32 fn_801A13EC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_HALVE_DEFENSE
u32 fn_801A13F0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8017CE00 *members[24];
    u32 moveType = fn_8017F464(trainer, move, attacker);
    if (fn_801C05F0(NULL, trainer, members, TRUE, TRUE) <= 1) {
        return 0;
    }
    if (fn_80185C18(trainer) == 1) {
        return 0;
    }
    s16 power = fn_8017F5C8(trainer, attacker, move);
    if (fn_801808E8(trainer, defender, moveType, power) == TYPE_EFFECTIVENESS_NONE) {
        return 0;
    }
    s32 result = fn_801A0C34(trainer, attacker, move, defender, 0);
    return result != 0;
}

// TODO BATTLE_EFFECT_RECOVER_DAMAGE_SLEEP
u32 fn_801A14DC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 result;
    u32 moveType;
    u32 m;
    s16 power;
    moveType = fn_8017F464(trainer, move, attacker);
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
        return 0;
    }
    m = Unk8048DFB8_GetStatus(defender);
    if ((m & MON_CONDITION_SLEEP) == 0) {
        return 0;
    }
    result = fn_801A0C34(trainer, attacker, move, defender, 0);
    power = fn_8017F5C8(trainer, attacker, move);
    if (fn_801808E8(trainer, defender, moveType, power) == TYPE_EFFECTIVENESS_NONE) {
        return 0;
    }
    return result != 0;
}

// TODO BATTLE_EFFECT_ATK_UP
u32 fn_801A17D8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A16AC(trainer, attacker, defender, move, 16, 1, 65);
}

// TODO BATTLE_EFFECT_DEF_UP
u32 fn_801A17F4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A16AC(trainer, attacker, defender, move, 16, 2, 65);
}

// TODO BATTLE_EFFECT_SP_ATK_UP
u32 fn_801A1810(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A16AC(trainer, attacker, defender, move, 16, 4, 65);
}

// TODO BATTLE_EFFECT_EVA_UP
u32 fn_801A182C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A16AC(trainer, attacker, defender, move, 16, 7, 65);
}

// TODO BATTLE_EFFECT_BYPASS_ACCURACY
u32 fn_801A1848(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_ATK_DOWN
u32 fn_801A184C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A16AC(trainer, attacker, defender, move, 144, 1, 1);
}

// TODO BATTLE_EFFECT_DEF_DOWN
u32 fn_801A1868(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A16AC(trainer, attacker, defender, move, 144, 2, 1);
}

// TODO BATTLE_EFFECT_SPEED_DOWN
u32 fn_801A1884(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A16AC(trainer, attacker, defender, move, 144, 3, 1);
}

// TODO BATTLE_EFFECT_ACC_DOWN
u32 fn_801A18A0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A16AC(trainer, attacker, defender, move, 144, 6, 1);
}

// TODO BATTLE_EFFECT_EVA_DOWN
u32 fn_801A18BC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A16AC(trainer, attacker, defender, move, 144, 7, 1);
}

// TODO BATTLE_EFFECT_RESET_STAT_CHANGES
u32 fn_801A18D8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 1;
}

// TODO BATTLE_EFFECT_BIDE
u32 fn_801A18E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A1E50(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_CONTINUE_AND_CONFUSE_SELF
u32 fn_801A18E4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_FORCE_SWITCH
u32 fn_801A18E8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8017CE00 *members[6];
    s32 result;
    Unk8048DFA8 *q;
    q = fn_801BF694(NULL, defender);
    if (fn_80180618(trainer, defender, ABILITY_SUCTION_CUPS) == TRUE) {
        return 0;
    }
    if (fn_80181700(defender) & MOVE_EFFECT_INGRAIN) {
        return 0;
    }
    result = fn_801A0C34(trainer, attacker, move, defender, 0);
    if (fn_801C121C(q, members) == 0) {
        result = 0;
    }
    if (result == 0) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_MULTI_HIT
u32 fn_801A19C0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_CONVERSION
u32 fn_801A19C4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_80185FB4(trainer, attacker) != 0;
}

// TODO BATTLE_EFFECT_FLINCH_HIT
u32 fn_801A19F0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_RESTORE_HALF_HP
u32 fn_801A19F4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_80180B40(trainer, attacker, 1.0f, 0) != TRUE;
}

// TODO BATTLE_EFFECT_INCREASE_PRIZE_MONEY
u32 fn_801A1C30(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_SET_LIGHT_SCREEN
u32 fn_801A1C34(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OWN_SIDE, attacker);
    if (Unk8017CDD8_GetSideConditions(side) & SIDE_CONDITION_LIGHT_SCREEN) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_TRI_ATTACK
u32 fn_801A1C80(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_REST
u32 fn_801A1C84(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    if (Unk8048DFB8_GetStatus(attacker) & MON_CONDITION_SLEEP) {
        return 0;
    }
    if (fn_80185B6C(trainer, attacker) == 1) {
        return 0;
    }
    return fn_80180B40(trainer, attacker, 1.0f, 0) != TRUE;
}

// TODO BATTLE_EFFECT_ONE_HIT_KO
u32 fn_801A1D50(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 result;
    u32 moveType;
    u8 attackerLevel = fn_80180A74(trainer, attacker);
    u8 defenderLevel = fn_80180A74(trainer, defender);
    s16 power;
    moveType = fn_8017F464(trainer, move, attacker);
    result = fn_801A0C34(trainer, attacker, move, defender, 0xffff);
    power = fn_8017F5C8(trainer, attacker, move);
    if (fn_801808E8(trainer, defender, moveType, power) == TYPE_EFFECTIVENESS_NONE) {
        result = 0;
    }
    if (fn_80180618(trainer, defender, ABILITY_STURDY) == TRUE) {
        result = 0;
    }
    if (attackerLevel < defenderLevel) {
        result = 0;
    }
    if (result == 0) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_CHARGE_TURN_HIGH_CRIT
u32 fn_801A1E50(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_HALVE_HP
u32 fn_801A1E54(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_40_DAMAGE_FLAT
u32 fn_801A1E58(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_BIND_HIT
u32 fn_801A1E5C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_HIGH_CRITICAL
u32 fn_801A1E60(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_HIT_TWICE
u32 fn_801A1E64(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A19C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_CRASH_ON_MISS
u32 fn_801A1E68(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_PREVENT_STAT_REDUCTION
u32 fn_801A1E6C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OWN_SIDE, attacker);
    if (Unk8017CDD8_GetSideConditions(side) & SIDE_CONDITION_MIST) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_CRIT_UP_2
u32 fn_801A1EB8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    if (fn_8017EBB0(attacker) & VOLATILE_CONDITION_FOCUS_ENERGY) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_RECOIL_QUARTER
u32 fn_801A1EE4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_STATUS_CONFUSE
u32 fn_801A1EE8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OWN_SIDE, defender);
    s32 result;
    if (fn_80180618(trainer, defender, ABILITY_OWN_TEMPO) == TRUE) {
        return 0;
    }
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
        return 0;
    }
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_CONFUSION) {
        return 0;
    }
    if (fn_801A1040(trainer, defender, MON_CONDITION_SLEEP) == 0) {
        return 0;
    }
    result = fn_801A0C34(trainer, attacker, move, defender, 0);
    if (fn_801C0A4C(side, SIDE_CONDITION_SAFEGUARD) == 1) {
        return 0;
    }
    return result != 0;
}

// TODO BATTLE_EFFECT_ATK_UP_2
u32 fn_801A2000(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A16AC(trainer, attacker, defender, move, 32, 1, 65);
}

// TODO BATTLE_EFFECT_DEF_UP_2
u32 fn_801A201C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A16AC(trainer, attacker, defender, move, 32, 2, 65);
}

// TODO BATTLE_EFFECT_SPEED_UP_2
u32 fn_801A2038(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A16AC(trainer, attacker, defender, move, 32, 3, 65);
}

// TODO BATTLE_EFFECT_SP_ATK_UP_2
u32 fn_801A2054(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A16AC(trainer, attacker, defender, move, 32, 4, 65);
}

// TODO BATTLE_EFFECT_SP_DEF_UP_2
u32 fn_801A2070(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A16AC(trainer, attacker, defender, move, 32, 5, 65);
}

// TODO BATTLE_EFFECT_TRANSFORM
u32 fn_801A208C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    u32 v;
    v = fn_8017EBB0(defender);
    if ((v & VOLATILE_CONDITION_TRANSFORM) || fn_80180BD8(trainer, defender) == TRUE) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_ATK_DOWN_2
u32 fn_801A20E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A16AC(trainer, attacker, defender, move, 160, 1, 1);
}

// TODO BATTLE_EFFECT_DEF_DOWN_2
u32 fn_801A20FC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A16AC(trainer, attacker, defender, move, 160, 2, 1);
}

// TODO BATTLE_EFFECT_SPEED_DOWN_2
u32 fn_801A2118(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A16AC(trainer, attacker, defender, move, 160, 3, 1);
}

// TODO BATTLE_EFFECT_SP_DEF_DOWN_2
u32 fn_801A2134(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A16AC(trainer, attacker, defender, move, 160, 5, 1);
}

// TODO BATTLE_EFFECT_SET_REFLECT
u32 fn_801A2150(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OWN_SIDE, attacker);
    if (Unk8017CDD8_GetSideConditions(side) & SIDE_CONDITION_REFLECT) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_LOWER_ATTACK_HIT
u32 fn_801A2554(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_LOWER_DEFENSE_HIT
u32 fn_801A2558(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_LOWER_SPEED_HIT
u32 fn_801A255C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_LOWER_SP_ATK_HIT
u32 fn_801A2560(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_LOWER_SP_DEF_HIT
u32 fn_801A2564(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_LOWER_ACCURACY_HIT
u32 fn_801A2568(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_CHARGE_TURN_HIGH_CRIT_FLINCH
u32 fn_801A256C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A1E50(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_CONFUSE_HIT
u32 fn_801A2570(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_POISON_MULTI_HIT
u32 fn_801A2574(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A19C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_PRIORITY_NEG_1_BYPASS_ACCURACY
u32 fn_801A2578(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_SET_SUBSTITUTE
u32 fn_801A257C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    if (fn_8017EBB0(attacker) & VOLATILE_CONDITION_SUBSTITUTE) {
        return 0;
    }
    return fn_80180B40(trainer, attacker, 0.25f, -1) != TRUE;
}

// TODO BATTLE_EFFECT_RECHARGE_AFTER
u32 fn_801A25D8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_RAISE_ATK_WHEN_HIT
u32 fn_801A25DC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_CALL_RANDOM_MOVE
u32 fn_801A277C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 1;
}

// TODO BATTLE_EFFECT_STATUS_LEECH_SEED
u32 fn_801A2784(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 result = fn_801A0C34(trainer, attacker, move, defender, 0);
    if (fn_80181700(defender) & MOVE_EFFECT_LEECH_SEED) {
        return 0;
    }
    if (fn_801807FC(trainer, defender, TYPE_GRASS) == TRUE) {
        return 0;
    }
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
        return 0;
    }
    return result != 0;
}

// TODO BATTLE_EFFECT_DO_NOTHING
u32 fn_801A2840(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 1;
}

// TODO BATTLE_EFFECT_DISABLE
u32 fn_801A2848(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    u16 moves[28];
    s16 moveSlots[28];
    u16 encoredMove;
    s32 result;
    BattleSystem *battleSys = fn_803AC828();
    BattleContext *battleCtx = BattleSystem_GetBattleContext(fn_803AC828());
    fn_801810F4(trainer, defender, moves, moveSlots, 0);
    encoredMove = fn_80181398(trainer, defender);
    result = fn_801A0C34(trainer, attacker, move, defender, 0);
    if (fn_801A854C(attacker) !=
            BattleContext_Get(battleSys, battleCtx, BATTLECTX_TOTAL_TURNS, fn_8017E954(attacker)) &&
        encoredMove == 0) {
        return 0;
    }
    if (fn_801AC4E8(defender) != 0) {
        return 0;
    }
    return result != 0;
}

// TODO BATTLE_EFFECT_LEVEL_DAMAGE_FLAT
u32 fn_801A295C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_RANDOM_DAMAGE_1_TO_150_LEVEL
u32 fn_801A2960(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_COUNTER
u32 fn_801A2964(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_AVERAGE_HP
u32 fn_801A2A94(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 result = fn_801A0C34(trainer, attacker, move, defender, 0xffff);
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
        return 0;
    }
    return result != 0;
}

// TODO BATTLE_EFFECT_DAMAGE_WHILE_ASLEEP
u32 fn_801A2AF8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 result;
    u32 moveType;
    u32 m;
    s16 power;
    moveType = fn_8017F464(trainer, move, attacker);
    m = Unk8048DFB8_GetStatus(attacker);
    if ((m & MON_CONDITION_SLEEP) == 0) {
        return 0;
    }
    result = fn_801A0C34(trainer, attacker, move, defender, 0);
    power = fn_8017F5C8(trainer, attacker, move);
    if (fn_801808E8(trainer, defender, moveType, power) == TYPE_EFFECTIVENESS_NONE) {
        result = 0;
    }
    if (result == 0) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_CONVERSION2
u32 fn_801A2C00(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 1;
}

// TODO BATTLE_EFFECT_NEXT_ATTACK_ALWAYS_HITS
u32 fn_801A2C08(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 result = fn_801A0C34(trainer, attacker, move, defender, 0xffff);
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
        return 0;
    }
    return result != 0;
}

// TODO BATTLE_EFFECT_KO_MON_THAT_DEFEATED_USER
u32 fn_801A2ED4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    u32 battleType;
    Unk8017CE00 *members[24];
    u16 memberCount;
    battleType = Unk8063F24C_GetBattleType(lbl_8063F24C);
    memberCount = fn_801C05F0(NULL, trainer, members, TRUE, TRUE);
    if (battleType & BATTLE_TYPE_DOUBLES) {
        if (memberCount <= 2) {
            return 0;
        }
    } else {
        if (memberCount <= 1) {
            return 0;
        }
    }
    return 1;
}

// TODO BATTLE_EFFECT_INCREASE_POWER_WITH_LESS_HP
u32 fn_801A2F5C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_LEAVE_WITH_1_HP
u32 fn_801A3084(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_CURE_PARTY_STATUS
u32 fn_801A3088(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8017CE00 *members[24];
    u16 memberCount = fn_801C05F0(NULL, trainer, members, TRUE, TRUE);
    u16 i;
    BOOL found = FALSE;
    for (i = 0; i < memberCount; i++) {
        if (members[i] != NULL) {
            if (move == MOVE_HEAL_BELL && fn_8017FB0C(trainer, members[i], ABILITY_SOUNDPROOF) == TRUE) {
                continue;
            }
            if (fn_80180058(trainer, members[i]) == FALSE) {
                found = TRUE;
                break;
            }
        }
    }
    if (found == FALSE) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_PRIORITY_1
u32 fn_801A3154(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_HIT_THREE_TIMES
u32 fn_801A3158(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_STEAL_HELD_ITEM
u32 fn_801A315C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_PREVENT_ESCAPE
u32 fn_801A3160(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 result = fn_801A0C34(trainer, attacker, move, defender, 0xfffe);
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_MEAN_LOOK) {
        return 0;
    }
    return result != 0;
}

// TODO BATTLE_EFFECT_STATUS_NIGHTMARE
// TODO Does not match yet: the last test should branch
u32 fn_801A31C4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    u32 v;
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
        return 0;
    }
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_NIGHTMARE) {
        return 0;
    }
    v = Unk8048DFB8_GetStatus(defender);
    if ((v & MON_CONDITION_SLEEP) == 0) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_EVA_UP_2_MINIMIZE
u32 fn_801A326C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A16AC(trainer, attacker, defender, move, 16, 7, 65);
}

// TODO BATTLE_EFFECT_PROTECT
u32 fn_801A3410(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 1;
}

// TODO BATTLE_EFFECT_SET_SPIKES
u32 fn_801A3418(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE, attacker);
    s16 layers = 0;
    if (fn_801C0A4C(side, SIDE_CONDITION_SPIKES) == 1) {
        layers = (u8)fn_801B0EF0(side);
    }
    if (layers >= 3) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_FORESIGHT
u32 fn_801A349C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A0C34(trainer, attacker, move, defender, 0) != 0;
}

// TODO BATTLE_EFFECT_ALL_FAINT_3_TURNS
u32 fn_801A34CC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    u32 battleType;
    Unk8017CE00 *members[24];
    u16 memberCount;
    battleType = Unk8063F24C_GetBattleType(lbl_8063F24C);
    memberCount = fn_801C05F0(NULL, trainer, members, TRUE, TRUE);
    if (battleType & BATTLE_TYPE_DOUBLES) {
        if (memberCount <= 2) {
            return 0;
        }
    } else {
        if (memberCount <= 1) {
            return 0;
        }
    }
    if ((u16)fn_801860C4(trainer) == 0) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_WEATHER_SANDSTORM
u32 fn_801A3578(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_80181718(trainer, NULL, 1) != BATTLE_WEATHER_SANDSTORM;
}

// TODO BATTLE_EFFECT_SURVIVE_WITH_1_HP
u32 fn_801A35B4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A3410(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_DOUBLE_POWER_EACH_TURN_LOCK_INTO
u32 fn_801A35B8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_DOUBLE_POWER_EACH_TURN
u32 fn_801A36F8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_INFATUATE
u32 fn_801A36FC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    u8 attackerGender = fn_801C4600(attacker);
    u8 defenderGender = fn_801C4600(defender);
    s32 result = fn_801A0C34(trainer, attacker, move, defender, 0);
    if (fn_80180618(trainer, defender, ABILITY_OBLIVIOUS) == TRUE) {
        result = 0;
    }
    if (fn_801A1040(trainer, defender, VOLATILE_CONDITION_ATTRACT) == 0) {
        return 0;
    }
    if (attackerGender == defenderGender || fn_80180BD8(trainer, defender) == TRUE ||
        (fn_8017EBB0(defender) & VOLATILE_CONDITION_ATTRACT) || attackerGender == 2 || defenderGender == 2) {
        result = 0;
    }
    if (result == 0) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_POWER_BASED_ON_FRIENDSHIP
u32 fn_801A3818(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_RANDOM_POWER_MAYBE_HEAL
u32 fn_801A381C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_POWER_BASED_ON_LOW_FRIENDSHIP
u32 fn_801A3820(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A3818(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_PREVENT_STATUS
u32 fn_801A3824(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OWN_SIDE, attacker);
    if (Unk8017CDD8_GetSideConditions(side) & SIDE_CONDITION_SAFEGUARD) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_THAW_AND_BURN_HIT
u32 fn_801A3870(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

u32 fn_801A3874(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_PSYWAVE
u32 fn_801A3878(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A3874(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_PASS_STATS_AND_STATUS
u32 fn_801A387C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    u16 aliveCount = 0;
    return fn_801C116C(trainer, &aliveCount) != 0;
}

// TODO BATTLE_EFFECT_HIT_BEFORE_SWITCH
u32 fn_801A38B4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    u32 moveType = fn_8017F464(trainer, move, attacker);
    s16 power = fn_8017F5C8(trainer, attacker, move);
    u32 r = fn_801808E8(trainer, defender, moveType, power);
    return r != TYPE_EFFECTIVENESS_NONE;
}

// TODO BATTLE_EFFECT_REMOVE_HAZARDS_AND_BINDING
u32 fn_801A3938(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_20_DAMAGE_FLAT
u32 fn_801A393C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

u32 fn_801A3940(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker) {
    return fn_80180B40(trainer, attacker, 1.0f, 0) != TRUE;
}

// TODO BATTLE_EFFECT_HEAL_HALF_MORE_IN_SUN
u32 fn_801A3978(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A3940(trainer, attacker);
}

// TODO BATTLE_EFFECT_UNUSED_133
u32 fn_801A397C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A3940(trainer, attacker);
}

// TODO BATTLE_EFFECT_UNUSED_134
u32 fn_801A3980(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A3940(trainer, attacker);
}

// TODO BATTLE_EFFECT_WEATHER_RAIN
u32 fn_801A3A34(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_80181718(trainer, NULL, 1) != BATTLE_WEATHER_RAINING;
}

// TODO BATTLE_EFFECT_WEATHER_SUN
u32 fn_801A3A70(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_80181718(trainer, NULL, 1) != BATTLE_WEATHER_SUNNY;
}

// TODO BATTLE_EFFECT_RAISE_DEF_HIT
u32 fn_801A3AAC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_RAISE_ATTACK_HIT
u32 fn_801A3AB0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_RAISE_ALL_STATS_HIT
u32 fn_801A3AB4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_MAX_ATK_LOSE_HALF_MAX_HP
u32 fn_801A3AB8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    if (fn_801817D0(trainer, attacker) >= 12 || fn_80180B40(trainer, attacker, 0.5f, -1) != FALSE) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_COPY_STAT_CHANGES
u32 fn_801A3B24(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 1;
}

// TODO BATTLE_EFFECT_MIRROR_COAT
u32 fn_801A3B2C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_CHARGE_TURN_DEF_UP
u32 fn_801A3B30(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A1E50(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_FLINCH_DOUBLE_DAMAGE_FLY_OR_BOUNCE
u32 fn_801A3B34(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_DOUBLE_DAMAGE_DIG
u32 fn_801A3B38(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A3874(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_HIT_IN_3_TURNS
u32 fn_801A3B3C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OWN_SIDE, defender);
    if (Unk8017CDD8_GetSideConditions(side) & SIDE_CONDITION_FUTURE_SIGHT) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_DOUBLE_DAMAGE_FLY_OR_BOUNCE
u32 fn_801A3B8C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_FLINCH_MINIMIZE_DOUBLE_HIT
u32 fn_801A3B90(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A3B34(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_SKIP_CHARGE_TURN_IN_SUN
u32 fn_801A3B94(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A1E50(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_THUNDER
u32 fn_801A3B98(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_FLEE_FROM_WILD_BATTLE
u32 fn_801A3B9C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_BEAT_UP
u32 fn_801A3BA4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A0C34(trainer, attacker, move, defender, 0) != 0;
}

// TODO BATTLE_EFFECT_FLY
u32 fn_801A3BD4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_DEF_UP_DOUBLE_ROLLOUT_POWER
u32 fn_801A3BD8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_80185D28(trainer, attacker, defender, move, 16, 2, 65) != 0;
}

// TODO BATTLE_EFFECT_UNUSED_157
u32 fn_801A3C1C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_80180B40(trainer, attacker, 1.0f, 0) != TRUE;
}

// TODO BATTLE_EFFECT_ALWAYS_FLINCH_FIRST_TURN_ONLY
u32 fn_801A3C54(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    BattleSystem *battleSys;
    BattleContext *battleCtx;
    battleSys = fn_803AC828();
    battleCtx = BattleSystem_GetBattleContext(fn_803AC828());
    if (fn_801A854C(attacker) !=
        BattleContext_Get(battleSys, battleCtx, BATTLECTX_TOTAL_TURNS, fn_8017E954(attacker))) {
        return 0;
    }
    u32 r = fn_801807FC(trainer, defender, TYPE_GHOST);
    return r != TRUE;
}

// TODO BATTLE_EFFECT_UPROAR
u32 fn_801A3D04(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_SPIT_UP
u32 fn_801A3D70(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 result;
    u32 moveType;
    s16 power;
    moveType = fn_8017F464(trainer, move, attacker);
    result = fn_801A0C34(trainer, attacker, move, defender, 0);
    if (fn_8019E89C(attacker) == 0) {
        result = 0;
    }
    power = fn_8017F5C8(trainer, attacker, move);
    if (fn_801808E8(trainer, defender, moveType, power) == TYPE_EFFECTIVENESS_NONE) {
        result = 0;
    }
    if (result == 0) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_SWALLOW
u32 fn_801A3E48(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    if (fn_8019E89C(attacker) == 0) {
        return 0;
    }
    return fn_80180B40(trainer, attacker, 1.0f, 0) != TRUE;
}

// TODO BATTLE_EFFECT_WEATHER_HAIL
u32 fn_801A3EAC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_80181718(trainer, NULL, 1) != BATTLE_WEATHER_HAILING;
}

// TODO BATTLE_EFFECT_TORMENT
u32 fn_801A3EE8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 result = fn_801A0C34(trainer, attacker, move, defender, 0);
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_TORMENT) {
        return 0;
    }
    return result != 0;
}

// TODO BATTLE_EFFECT_FAINT_AND_ATK_SP_ATK_DOWN_2
u32 fn_801A4210(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    u8 attackStage = fn_801817D0(trainer, defender);
    u8 spAttackStage = fn_80181810(trainer, defender);
    if (fn_80185D20(trainer, defender, move) == 1) {
        return 0;
    }
    if (attackStage == 0 && spAttackStage == 0) {
        return 0;
    }
    if (fn_80185D28(trainer, attacker, defender, move, 160, 1, 1) == 0 &&
        fn_80185D28(trainer, attacker, defender, move, 160, 4, 1) == 0) {
        return 0;
    }
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_DOUBLE_POWER_WHEN_STATUSED
u32 fn_801A4320(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_HIT_LAST_WHIFF_IF_HIT
u32 fn_801A4324(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_DOUBLE_POWER_AND_CURE_PARALYSIS
u32 fn_801A4328(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_MAKE_GLOBAL_TARGET
u32 fn_801A432C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 1;
}

// TODO BATTLE_EFFECT_SP_DEF_UP_DOUBLE_ELECTRIC_POWER
u32 fn_801A43D0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 1;
}

// TODO BATTLE_EFFECT_TAUNT
u32 fn_801A43D8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 result = fn_801A0C34(trainer, attacker, move, defender, 0);
    if (fn_801B8C44(defender)) {
        return 0;
    }
    return result != 0;
}

// TODO BATTLE_EFFECT_BOOST_ALLY_POWER_BY_50_PERCENT
u32 fn_801A4440(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *partner = (Unk8048DFB8 *)fn_801C0AAC(UNK_801C0AAC_PARTNER_BATTLER, attacker);
    if (partner == NULL) {
        return 0;
    }
    if ((u16)fn_801C08A0(NULL) < 2 || fn_801C38C0(partner) != TRUE || fn_80180E1C(trainer, attacker, 50) != FALSE ||
        fn_80180E1C(trainer, partner, 50) != FALSE) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_SWITCH_HELD_ITEMS
u32 fn_801A44F8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    u16 attackerItem = fn_80180478(trainer, attacker);
    u16 defenderItem = fn_80180478(trainer, defender);
    if ((attackerItem == 0 && defenderItem == 0) || attackerItem == ITEM_ENIGMA_BERRY ||
        defenderItem == ITEM_ENIGMA_BERRY || (attackerItem != 0 && fn_801C2DE8(attackerItem) == FALSE) ||
        (defenderItem != 0 && fn_801C2DE8(defenderItem) == FALSE)) {
        return 0;
    }
    if (fn_80180618(trainer, defender, ABILITY_STICKY_HOLD) == TRUE) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_HEAL_IN_3_TURNS
u32 fn_801A464C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    u8 battler = fn_8017E954(attacker);
    u8 wishTurns;
    if (battler > 3) {
        return 0;
    }
    if (lbl_8063F248 == NULL) {
        wishTurns = 0;
    } else {
        wishTurns = lbl_8063F248->fieldConditions->wishTurns[battler];
    }
    if (wishTurns) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_GROUND_TRAP_USER_CONTINUOUS_HEAL
u32 fn_801A46F0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    if (fn_80181700(attacker) & MOVE_EFFECT_INGRAIN) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_LOWER_OWN_ATK_AND_DEF
u32 fn_801A471C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_APPLY_MAGIC_COAT
u32 fn_801A4720(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 1;
}

// TODO BATTLE_EFFECT_DOUBLE_POWER_IF_HIT
u32 fn_801A479C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_REMOVE_SCREENS
u32 fn_801A47A0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_STATUS_SLEEP_NEXT_TURN
u32 fn_801A47A4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 result;
    if (fn_80180618(trainer, defender, ABILITY_VITAL_SPIRIT) == TRUE) {
        return 0;
    }
    if (fn_80180618(trainer, defender, ABILITY_INSOMNIA) == TRUE) {
        return 0;
    }
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
        return 0;
    }
    if (fn_801C0A4C((Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OWN_SIDE, defender), SIDE_CONDITION_SAFEGUARD) == 1) {
        return 0;
    }
    result = fn_801A0C34(trainer, attacker, move, defender, 0);
    if (fn_80185B6C(trainer, defender) == 1) {
        return 0;
    }
    if (fn_80181700(defender) & MOVE_EFFECT_YAWN) {
        return 0;
    }
    if (fn_80180B9C(trainer, defender) == FALSE) {
        return 0;
    }
    return result != 0;
}

// TODO BATTLE_EFFECT_REMOVE_HELD_ITEM
u32 fn_801A48F8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_SET_HP_EQUAL_TO_USER
u32 fn_801A48FC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 result;
    u32 moveType = fn_8017F464(trainer, move, attacker);
    u16 attackerHP = fn_80180A9C(trainer, attacker);
    s16 power;
    if (fn_80180A9C(trainer, defender) <= attackerHP) {
        return 0;
    }
    result = fn_801A0C34(trainer, attacker, move, defender, 0);
    power = fn_8017F5C8(trainer, attacker, move);
    if (fn_801808E8(trainer, defender, moveType, power) == TYPE_EFFECTIVENESS_NONE) {
        result = 0;
    }
    if (result == 0) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_DECREASE_POWER_WITH_LESS_USER_HP
u32 fn_801A49E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_SWITCH_ABILITIES
u32 fn_801A49E4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 result = fn_801A0C34(trainer, attacker, move, defender, 0xffff);
    if (fn_80180618(trainer, attacker, ABILITY_WONDER_GUARD) == TRUE) {
        return 0;
    }
    if (fn_80180618(trainer, defender, ABILITY_WONDER_GUARD) == TRUE) {
        return 0;
    }
    return result != 0;
}

// TODO BATTLE_EFFECT_MAKE_SHARED_MOVES_UNUSEABLE
u32 fn_801A4A88(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *battlers[8];
    u16 moves[28];
    fn_801810F4(trainer, attacker, moves, NULL, 0);
    fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    if (fn_80181700(attacker) & MOVE_EFFECT_IMPRISON) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_HEAL_STATUS
u32 fn_801A4B0C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_80180C24(trainer, attacker) == TRUE;
}

// TODO BATTLE_EFFECT_REMOVE_ALL_PP_ON_DEFEAT
u32 fn_801A4B38(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    if (fn_80181700(defender) & MOVE_EFFECT_GRUDGE) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_STEAL_STATUS_MOVE
u32 fn_801A4B64(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 1;
}

// TODO BATTLE_EFFECT_INCREASE_POWER_WITH_WEIGHT
u32 fn_801A4B6C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_SECRET_POWER
u32 fn_801A4B70(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_RECOIL_THIRD
u32 fn_801A4B74(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_HIGH_CRITICAL_BURN_HIT
u32 fn_801A4C90(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A13E4(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_HALVE_ELECTRIC_DAMAGE
u32 fn_801A4C94(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    if (fn_80181700(attacker) & MOVE_EFFECT_MUD_SPORT) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_BADLY_POISON_HIT
u32 fn_801A4CC0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_CHANGE_TYPE_WITH_WEATHER
u32 fn_801A4CC4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    u8 weather = fn_80181718(trainer, NULL, 1);
    s32 result;
    u16 type;
    s16 power;
    if (weather == BATTLE_WEATHER_RAINING) {
        type = TYPE_WATER;
    } else if (weather == BATTLE_WEATHER_SANDSTORM) {
        type = TYPE_ROCK;
    } else if (weather == BATTLE_WEATHER_SUNNY) {
        type = TYPE_FIRE;
    } else if (weather == BATTLE_WEATHER_HAILING) {
        type = TYPE_ICE;
    } else {
        type = TYPE_NORMAL;
    }
    result = fn_801A0C34(trainer, attacker, move, defender, 0);
    power = fn_8017F5C8(trainer, attacker, move);
    if (fn_801808E8(trainer, defender, type, power) == TYPE_EFFECTIVENESS_NONE) {
        result = 0;
    }
    if (result == 0) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_USER_SP_ATK_DOWN_2
u32 fn_801A4DB8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_ATK_DEF_DOWN
u32 fn_801A4DBC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    u8 attackStage = fn_801817D0(trainer, defender);
    u8 defenseStage = fn_801817F0(trainer, defender);
    if (attackStage == 0 && defenseStage == 0) {
        return 0;
    }
    if (fn_80185D28(trainer, attacker, defender, move, 144, 1, 1) == 0 &&
        fn_80185D28(trainer, attacker, defender, move, 144, 2, 1) == 0) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_DEF_SPD_UP
u32 fn_801A4E84(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    u8 defenseStage = fn_801817F0(trainer, attacker);
    u8 spDefenseStage = fn_80181830(trainer, attacker);
    if (defenseStage >= MAX_STAT_STAGE && spDefenseStage >= MAX_STAT_STAGE) {
        return 0;
    }
    if (fn_80185D28(trainer, attacker, defender, move, 16, 2, 65) == 0 &&
        fn_80185D28(trainer, attacker, defender, move, 16, 5, 65) == 0) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_HIT_FLY
u32 fn_801A4F50(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_ATK_DEF_UP
u32 fn_801A4F54(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    u8 attackStage = fn_801817D0(trainer, attacker);
    u8 defenseStage = fn_801817F0(trainer, attacker);
    if (attackStage >= MAX_STAT_STAGE && defenseStage >= MAX_STAT_STAGE) {
        return 0;
    }
    if (fn_80185D28(trainer, attacker, defender, move, 16, 1, 65) == 0 &&
        fn_80185D28(trainer, attacker, defender, move, 16, 2, 65) == 0) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_HIGH_CRITICAL_POISON_HIT
u32 fn_801A5020(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A13DC(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_HALVE_FIRE_DAMAGE
u32 fn_801A5024(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    if (fn_80181700(attacker) & MOVE_EFFECT_WATER_SPORT) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_SP_ATK_SP_DEF_UP
u32 fn_801A5050(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    u8 spAttackStage = fn_80181810(trainer, attacker);
    u8 spDefenseStage = fn_80181830(trainer, attacker);
    if (spAttackStage >= MAX_STAT_STAGE && spDefenseStage >= MAX_STAT_STAGE) {
        return 0;
    }
    if (fn_80185D28(trainer, attacker, defender, move, 16, 4, 65) == 0 &&
        fn_80185D28(trainer, attacker, defender, move, 16, 5, 65) == 0) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_ATK_SPD_UP
u32 fn_801A511C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    u8 attackStage = fn_801817D0(trainer, attacker);
    u8 speedStage = fn_80181850(trainer, attacker);
    if (attackStage >= MAX_STAT_STAGE && speedStage >= MAX_STAT_STAGE) {
        return 0;
    }
    if (fn_80185D28(trainer, attacker, defender, move, 16, 1, 65) == 0 &&
        fn_80185D28(trainer, attacker, defender, move, 16, 3, 65) == 0) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_HEAL_HALF_REMOVE_FLYING_TYPE
u32 fn_801A5264(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_80180B40(trainer, attacker, 1.0f, 0) != TRUE;
}

// TODO BATTLE_EFFECT_GRAVITY
u32 fn_801A529C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    if (fn_8018E388(lbl_8063F248) & FIELD_CONDITION_GRAVITY) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_IGNORE_EVATION_REMOVE_DARK_IMMUNE
u32 fn_801A52CC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 1;
}

// TODO BATTLE_EFFECT_DOUBLE_POWER_HEAL_SLEEP
u32 fn_801A52D4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_SPEED_DOWN_HIT
u32 fn_801A52D8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_POWER_BASED_ON_LOW_SPEED
u32 fn_801A52DC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_FAINT_AND_FULL_HEAL_NEXT_MON
u32 fn_801A52E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8017CE00 *members[24];
    return fn_801C05F0(NULL, trainer, members, TRUE, TRUE) != 0;
}

// TODO BATTLE_EFFECT_DOUBLE_POWER_WHEN_BELOW_HALF
u32 fn_801A5324(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_NATURAL_GIFT
u32 fn_801A5328(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    u16 attackerItem = fn_80180478(trainer, attacker);
    return lbl_8063CE34.itemData.fn_8038FE7C(attackerItem) != 0;
}

// TODO BATTLE_EFFECT_REMOVE_PROTECT
u32 fn_801A5370(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_EAT_BERRY
u32 fn_801A5374(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_RANDOM_STAT_UP_2
u32 fn_801A5408(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_METAL_BURST
u32 fn_801A540C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_SWITCH_HIT
u32 fn_801A5410(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_DEF_SPD_DOWN_HIT
u32 fn_801A5414(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_DOUBLE_POWER_IF_MOVING_SECOND
u32 fn_801A5418(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_DOUBLE_POWER_IF_TARGET_HIT
u32 fn_801A541C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_PREVENT_ITEM_USE
u32 fn_801A5420(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    if (fn_80181700(defender) & MOVE_EFFECT_EMBARGO) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_FLING
u32 fn_801A544C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_80180478(trainer, attacker) != 0;
}

// TODO BATTLE_EFFECT_TRANSFER_STATUS
u32 fn_801A547C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_80180B9C(trainer, attacker) != TRUE;
}

// TODO BATTLE_EFFECT_HIGHER_POWER_WHEN_LOW_PP
u32 fn_801A54AC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_PREVENT_HEALING
u32 fn_801A54B0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    if (fn_80181700(defender) & MOVE_EFFECT_HEAL_BLOCK) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_INCREASE_POWER_WITH_MORE_HP
u32 fn_801A54DC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_SWAP_ATK_DEF
u32 fn_801A54E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 1;
}

// TODO BATTLE_EFFECT_SUPRESS_ABILITY
u32 fn_801A54E8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 1;
}

// TODO BATTLE_EFFECT_PREVENT_CRITS
u32 fn_801A54F0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OWN_SIDE, attacker);
    if (Unk8017CDD8_GetSideConditions(side) & SIDE_CONDITION_LUCKY_CHANT) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_USE_MOVE_FIRST
u32 fn_801A553C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_SWAP_ATK_SP_ATK_STAT_CHANGES
u32 fn_801A55E4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 1;
}

// TODO BATTLE_EFFECT_SWAP_DEF_SP_DEF_STAT_CHANGES
u32 fn_801A55EC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return 1;
}

// TODO BATTLE_EFFECT_INCREASE_POWER_WITH_MORE_STAT_UP
u32 fn_801A55F4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_HIT_FIRST_IF_TARGET_ATTACKING
u32 fn_801A5714(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_TOXIC_SPIKES
u32 fn_801A5718(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE, attacker);
    s16 layers = 0;
    if (fn_801C0A4C(side, SIDE_CONDITION_TOXIC_SPIKES) == 1) {
        layers = (u8)fn_801B0F10(side);
    }
    if (layers >= 2) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_SWAP_STAT_CHANGES
u32 fn_801A579C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_RESTORE_HP_EVERY_TURN
u32 fn_801A57A0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    if (fn_80181700(attacker) & MOVE_EFFECT_AQUA_RING) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_GIVE_GROUND_IMMUNITY
u32 fn_801A57CC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    if (fn_801B70B8(attacker)) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_RECOIL_BURN_HIT
u32 fn_801A5800(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_STRUGGLE
u32 fn_801A5804(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_DIVE
u32 fn_801A5808(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_DIG
u32 fn_801A580C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_DOUBLE_DAMAGE_DIVE
u32 fn_801A5810(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_REMOVE_HAZARDS_SCREENS_EVA_DOWN
u32 fn_801A5814(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_TRICK_ROOM
u32 fn_801A5818(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_BLIZZARD
u32 fn_801A581C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_WHIRLPOOL
u32 fn_801A5820(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_RECOIL_PARALYZE_HIT
u32 fn_801A5824(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_BOUNCE
u32 fn_801A5828(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_UNUSED_264
u32 fn_801A582C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_STEALTH_ROCK
u32 fn_801A59E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE, attacker);
    if (Unk8017CDD8_GetSideConditions(side) & SIDE_CONDITION_STEALTH_ROCK) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_CHATTER
u32 fn_801A5A2C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_JUDGEMENT
u32 fn_801A5A30(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_RECOIL_HALF
u32 fn_801A5A34(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_FAINT_FULL_RESTORE_NEXT_MON
u32 fn_801A5A38(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_LOWER_SP_DEF_2_HIT
u32 fn_801A5A3C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_SHADOW_FORCE
u32 fn_801A5A40(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_FLINCH_BURN_HIT
u32 fn_801A5A44(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_FLINCH_FREEZE_HIT
u32 fn_801A5A48(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_FLINCH_PARALYZE_HIT
u32 fn_801A5A4C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_RAISE_SP_ATK_HIT
u32 fn_801A5A50(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

#pragma push
#pragma optimize_for_size on // The score functions are built for size without inlining, unlike the code after them:
#pragma dont_inline on       // probably another source file

u32 fn_801A5A54(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u32 minStage, u32 maxStage) {
    u8 stages[7];
    u32 i;
    stages[0] = fn_801817D0(trainer, battler);
    stages[1] = fn_801817F0(trainer, battler);
    stages[2] = fn_80181810(trainer, battler);
    stages[3] = fn_80181830(trainer, battler);
    stages[4] = fn_80181850(trainer, battler);
    stages[5] = fn_80181858(trainer, battler);
    stages[6] = fn_80181878(trainer, battler);
    for (i = 0; i < 7; i++) {
        if (stages[(u8)i] >= minStage && stages[(u8)i] <= maxStage) {
            return 1;
        }
    }
    return 0;
}

// TODO Entry 0 of lbl_804225D8
s32 fn_801A5B34(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *battlers[8];
    s32 score = 0;
    u16 battlerCount = fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    u16 i;
    for (i = 0; i < battlerCount; i++) {
        if (fn_801824F8(trainer, battlers[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(0, 10);
            break;
        }
    }
    return score;
}

// TODO Entry 1 of lbl_804225D8
s32 fn_801A5BD8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 score = 0;
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(0, 30);
    }
    return score;
}

// TODO Entry 2 of lbl_804225D8
s32 fn_801A5C38(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *battlers[8];
    s32 score = 0;
    s32 x;
    u8 accuracyStage;
    fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    x = (fn_80181878(trainer, defender) - 6) * 5;
    if (x > 0) {
        score = fn_8017F244(0, x);
    }
    accuracyStage = fn_80181858(trainer, attacker);
    if (accuracyStage < 6) {
        score = fn_8017F244(score, (6 - accuracyStage) * 5);
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80180618(trainer, attacker, ABILITY_NO_GUARD) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_NO_GUARD) == TRUE) {
        score = fn_8017F244(score, -10);
    }
    return score;
}

// TODO Entry 6 of lbl_804225D8
s32 fn_801A60E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8017F244(0, 5);
}

// TODO Entry 7 of lbl_804225D8
s32 fn_801A60EC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 score = 0;
    u16 attack = fn_801800D0(NULL, defender);
    u16 spAttack = fn_80180190(NULL, defender);
    u16 defense = fn_80180130(NULL, defender);
    u16 spDefense = fn_801801F0(NULL, defender);
    u16 lastMove = fn_80181380(trainer, defender);
    if (lastMove != 0 && lastMove != 0xffff && lastMove != UNK_8019BEC4_NO_MOVE && lastMove != UNK_8019BEC4_NO_MOVE &&
        fn_8017F630(trainer, lastMove, 1) == TRUE) {
        score = fn_8017F244(0, 20);
    }
    if (attack + spAttack > defense + spDefense) {
        score = fn_8017F244(score, 10);
    }
    return fn_8017F244(score, -5);
}

// TODO Entry 8 of lbl_804225D8
s32 fn_801A61EC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 score = 0;
    u8 evasionStage = fn_80181878(trainer, defender);
    u8 accuracyStage;
    if (evasionStage > 6) {
        score = fn_8017F244(0, (evasionStage - 6) * 5);
    }
    accuracyStage = fn_80181858(trainer, attacker);
    if (accuracyStage < 6) {
        score = fn_8017F244(score, (6 - accuracyStage) * 5);
    }
    return fn_8017F244(score, -5);
}

// TODO Entry 11 of lbl_804225D8
s32 fn_801A66E4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 score = fn_8017F244(0, 5);
    if (fn_801804B8(trainer, attacker) == HOLD_EFFECT_CHARGE_SKIP) {
        score = fn_8017F244(score, 20);
    }
    score = fn_8017F244(score, -5);
    if (fn_801817F0(trainer, attacker) >= 12) {
        score = fn_8017F244(score, -5);
    }
    return score;
}

// TODO Entry 12 of lbl_804225D8
s32 fn_801A678C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    u16 attackerHP = fn_80180A9C(trainer, attacker);
    s32 score;
    s32 x = fn_8019C308(trainer, attacker, move, defender, 1);
    score = fn_8017F244(0, x / 2 * 100 / attackerHP / 5);
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_801804B8(trainer, attacker) == HOLD_EFFECT_LEECH_BOOST) {
        score = fn_8017F244(score, 5);
    }
    if (fn_80180618(trainer, defender, ABILITY_LIQUID_OOZE) == TRUE) {
        score = fn_8017F244(score, -50);
    }
    return score;
}

// TODO Entry 13 of lbl_804225D8
s32 fn_801A6898(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 score = 0;
    u16 holdEffect;
    if (fn_80180618(trainer, attacker, ABILITY_OWN_TEMPO) == TRUE) {
        score = fn_8017F244(0, 20);
    }
    holdEffect = fn_801804B8(trainer, attacker);
    if (holdEffect == HOLD_EFFECT_CONFUSE_RESTORE || holdEffect == HOLD_EFFECT_STATUS_RESTORE) {
        score = fn_8017F244(score, 20);
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    return fn_8017F244(score, -10);
}

// TODO Entry 22 of lbl_804225D8
s32 fn_801A83D8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 score = 0;
    BattleSystem *battleSys = fn_803AC828();
    BattleContext *battleCtx = BattleSystem_GetBattleContext(fn_803AC828());
    s32 totalTurns = BattleContext_Get(battleSys, battleCtx, BATTLECTX_TOTAL_TURNS, fn_8017E954(attacker));
    s32 fakeOutTurnNumber = fn_801A854C(attacker);
    if (fakeOutTurnNumber == totalTurns) {
        score = fn_8017F244(0, 150);
    }
    if (fn_80180618(trainer, defender, ABILITY_INNER_FOCUS) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_SHIELD_DUST) == TRUE) {
        score = fn_8017F244(score, -150);
    }
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
        score = fn_8017F244(score, -150);
    }
    if (fn_80180618(trainer, defender, ABILITY_STEADFAST) == TRUE) {
        score = fn_8017F244(score, -40);
    }
    if ((u32)(fn_8017EBC8(defender) & MON_CONDITION_SLEEP) >= 2) {
        score = fn_8017F244(score, -200);
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_FAKE_OUT, NULL) == TRUE) {
        score = fn_8017F244(score, -200);
    }
    return score;
}

// TODO Entry 23 of lbl_804225D8
s32 fn_801A8568(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 score;
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE, attacker);
    score = fn_8017F244(0, 2);
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_801817D0(trainer, defender) == 0) {
        score = fn_8017F244(score, -2);
    }
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
        score = fn_8017F244(score, -2);
    }
    if (fn_80180618(trainer, defender, ABILITY_CLEAR_BODY) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_SHIELD_DUST) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_WHITE_SMOKE) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_HYPER_CUTTER) == TRUE) {
        score = fn_8017F244(score, -2);
    }
    if (fn_8017EB98(side) & SIDE_CONDITION_MIST) {
        score = fn_8017F244(score, -2);
    }
    return score;
}

// TODO Entry 28 of lbl_804225D8
s32 fn_801A8EFC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 score;
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE, attacker);
    score = fn_8017F244(0, 10);
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80181810(trainer, defender) == 0) {
        score = fn_8017F244(score, -10);
    }
    if (fn_80180618(trainer, defender, ABILITY_CLEAR_BODY) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_SHIELD_DUST) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_WHITE_SMOKE) == TRUE) {
        score = fn_8017F244(score, -10);
    }
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
        score = fn_8017F244(score, -10);
    }
    if (fn_8017EB98(side) & SIDE_CONDITION_MIST) {
        score = fn_8017F244(score, -10);
    }
    return score;
}

// TODO Entry 29 of lbl_804225D8
s32 fn_801A9040(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 score;
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE, attacker);
    score = fn_8017F244(0, (u8)fn_8017F5C0(trainer, move) / 5);
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80181830(trainer, defender) == 0) {
        score = fn_8017F244(score, -5);
    }
    if (fn_80180618(trainer, defender, ABILITY_CLEAR_BODY) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_SHIELD_DUST) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_WHITE_SMOKE) == TRUE) {
        score = fn_8017F244(score, -5);
    }
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
        score = fn_8017F244(score, -5);
    }
    if (fn_8017EB98(side) & SIDE_CONDITION_MIST) {
        score = fn_8017F244(score, -5);
    }
    return score;
}

// TODO Entry 32 of lbl_804225D8
s32 fn_801A97C4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 score;
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE, attacker);
    score = fn_8017F244(0, (u8)fn_8017F5C0(trainer, move) / 5);
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_CONFUSION) {
        score = fn_8017F244(score, -5);
    }
    if (fn_80180618(trainer, defender, ABILITY_SHIELD_DUST) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_OWN_TEMPO) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_TANGLED_FEET) == TRUE) {
        score = fn_8017F244(score, -5);
    }
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
        score = fn_8017F244(score, -5);
    }
    if (fn_8017EB98(side) & SIDE_CONDITION_SAFEGUARD) {
        score = fn_8017F244(score, -5);
    }
    return score;
}

u32 fn_801AA548(Unk8017CE00 *member) {
    if (member == 0) {
        return 0;
    }
    return fn_801800B8(fn_8017D118(member));
}

s32 fn_801AAB48(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 score = 0;
    u8 battler;
    Unk8017CDD8 *side;
    fn_8017D100(lbl_8063F24C);
    battler = fn_8017E954(attacker);
    fn_80181718(trainer, NULL, 1);
    side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE, attacker);
    if ((fn_80181700(defender) & MOVE_EFFECT_LOCK_ON) && battler == fn_801AAB28(defender)) {
        score = fn_8017F244(0, 20);
    }
    score = fn_8017F244(score, 10);
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80180618(trainer, attacker, ABILITY_NO_GUARD) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_NO_GUARD) == TRUE) {
        score = fn_8017F244(score, 20);
    }
    if ((fn_8017EBB0(defender) & VOLATILE_CONDITION_CONFUSION) ||
        fn_80180618(trainer, defender, ABILITY_OWN_TEMPO) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_TANGLED_FEET) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_SHIELD_DUST) == TRUE) {
        score = fn_8017F244(score, -10);
    }
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
        score = fn_8017F244(score, -10);
    }
    if (fn_8017EB98(side) & SIDE_CONDITION_SAFEGUARD) {
        score = fn_8017F244(score, -10);
    }
    return score;
}

// TODO Entry 41 of lbl_804225D8
s32 fn_801AAD20(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8017CE00 *members[24];
    u16 memberCount = fn_801C05F0(NULL, trainer, members, TRUE, TRUE);
    s32 t = (u8)fn_8017F5C0(trainer, move);
    s32 score = fn_8017F244(0, t / 2);
    u16 i;
    for (i = 0; i < memberCount; i++) {
        if (fn_801AA548(members[i]) & MON_CONDITION_SLEEP) {
            score = fn_8017F244(score, -2);
            break;
        }
    }
    if (fn_80180B9C(trainer, defender) == FALSE || fn_80180618(trainer, defender, ABILITY_INSOMNIA) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_VITAL_SPIRIT) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_SHIELD_DUST) == TRUE) {
        score = fn_8017F244(score, -2);
    }
    return score;
}

// TODO Entry 47 of lbl_804225D8
s32 fn_801AB724(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 score = 0;
    u8 weather = fn_80181718(trainer, NULL, 1);
    if (weather == BATTLE_WEATHER_SUNNY) {
        score = fn_8017F244(0, 5);
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_801804B8(trainer, attacker) == HOLD_EFFECT_CHARGE_SKIP) {
        score = fn_8017F244(score, 20);
    }
    if (weather == BATTLE_WEATHER_RAINING || weather == BATTLE_WEATHER_SANDSTORM || weather == BATTLE_WEATHER_HAILING) {
        score = fn_8017F244(score, -30);
    }
    if (weather == BATTLE_WEATHER_NONE) {
        score = fn_8017F244(score, -15);
    }
    return score;
}

// TODO Entry 48 of lbl_804225D8
s32 fn_801AB820(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 score = 0;
    u16 attackerItem = fn_80180478(trainer, attacker);
    u16 defenderItem = fn_80180478(trainer, defender);
    u32 ok = 1;
    if (attackerItem != 0 || defenderItem == ITEM_ENIGMA_BERRY || defenderItem == 0 ||
        fn_801C2DE8(defenderItem) == FALSE) {
        ok = 0;
    }
    if (ok == 1) {
        score = fn_8017F244(0, 10);
    }
    if (fn_80180618(trainer, defender, ABILITY_STICKY_HOLD) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_MULTITYPE) == TRUE) {
        score = fn_8017F244(score, -10);
    }
    return score;
}

// TODO Entry 49 of lbl_804225D8
s32 fn_801AB8F8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 score = 0;
    if (fn_80180E1C(trainer, defender, 0x3d) == FALSE && fn_80180478(trainer, defender) != 0) {
        score = fn_8017F244(0, 10);
    }
    if (fn_80180618(trainer, defender, ABILITY_STICKY_HOLD) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_MULTITYPE) == TRUE) {
        score = fn_8017F244(score, -10);
    }
    return score;
}

// TODO Entry 50 of lbl_804225D8
s32 fn_801AB9AC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 score = 0;
    u8 spAttackStage;
    if (fn_801804B8(trainer, attacker) == HOLD_EFFECT_STATDOWN_RESTORE) {
        score = fn_8017F244(0, 10);
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    score = fn_8017F244(score, -5);
    if (fn_8017EBC8(defender) & MON_CONDITION_FREEZE) {
        score = fn_8017F244(score, -30);
    }
    spAttackStage = fn_80181810(trainer, attacker);
    if (spAttackStage < 6) {
        score = fn_8017F244(score, (6 - spAttackStage) * -5);
    }
    return score;
}

// TODO Entry 51 of lbl_804225D8
s32 fn_801ABA9C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 score = 0;
    u8 attackStage;
    if (fn_801804B8(trainer, attacker) == HOLD_EFFECT_STATDOWN_RESTORE) {
        score = fn_8017F244(0, 10);
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    score = fn_8017F244(score, -5);
    attackStage = fn_801817D0(trainer, attacker);
    if (attackStage < 6) {
        score = fn_8017F244(score, (6 - attackStage) * -5);
    }
    return score;
}

// TODO Entry 52 of lbl_804225D8
s32 fn_801ABB68(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 score = 0;
    u8 spAttackStage;
    if (fn_801804B8(trainer, attacker) == HOLD_EFFECT_STATDOWN_RESTORE) {
        score = fn_8017F244(0, 10);
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    score = fn_8017F244(score, -5);
    spAttackStage = fn_80181810(trainer, attacker);
    if (spAttackStage < 6) {
        score = fn_8017F244(score, (6 - spAttackStage) * -5);
    }
    return score;
}

// TODO Entry 53 of lbl_804225D8
s32 fn_801ABC34(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 score = fn_8017F244(0, 4);
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_801817F0(trainer, attacker) >= 12) {
        score = fn_8017F244(score, -4);
    }
    return score;
}

// TODO Entry 54 of lbl_804225D8
s32 fn_801ABCD8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 score = fn_8017F244(0, (u8)fn_8017F5C0(trainer, move) / 5);
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_801817D0(trainer, attacker) >= 12) {
        score = fn_8017F244(score, (u8)fn_8017F5C0(trainer, move) / -5);
    }
    return score;
}

// TODO Entry 56 of lbl_804225D8
s32 fn_801ABE1C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 score = fn_8017F244(0, 10);
    if (fn_80180618(trainer, attacker, ABILITY_NO_GUARD) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_NO_GUARD) == TRUE) {
        score = fn_8017F244(score, 100);
    }
    if (fn_801804B8(trainer, attacker) == HOLD_EFFECT_SOMETIMES_PRIORITY) {
        score = fn_8017F244(score, 10);
    }
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
        score = fn_8017F244(score, -10);
    }
    return score;
}

// TODO Entry 57 of lbl_804225D8
s32 fn_801ABEF0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    u8 v = fn_801ABF54(lbl_8063F24C);
    if (v == 8 || v == 6 || v == 2 || v == 3) {
        return fn_8017F244(0, 20);
    }
    return fn_8017F244(0, 10);
}

// TODO Entry 58 of lbl_804225D8
s32 fn_801ABF6C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    u16 s = fn_803D5004(fn_801ABF54(lbl_8063F24C));
    if (s != move) {
        return fn_8019BEC4(trainer, attacker, s, defender);
    }
    return 0;
}

// TODO Entry 59 of lbl_804225D8
s32 fn_801ABFDC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 score = 0;
    u8 weather = fn_80181718(trainer, NULL, 1);
    if (weather == BATTLE_WEATHER_SUNNY || weather == BATTLE_WEATHER_RAINING) {
        score = fn_8017F244(0, 20);
    }
    if (weather == BATTLE_WEATHER_HAILING) {
        score = fn_8017F244(score, 15);
    }
    if (weather == BATTLE_WEATHER_SANDSTORM) {
        score = fn_8017F244(score, 10);
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (weather == BATTLE_WEATHER_SUNNY && (fn_8017EBC8(defender) & MON_CONDITION_FREEZE)) {
        score = fn_8017F244(score, -50);
    }
    return score;
}

// TODO Entry 61 of lbl_804225D8
s32 fn_801AC504(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 score = 0;
    if (fn_8017EBC8(defender) & MON_CONDITION_PARALYSIS) {
        score = fn_8017F244(0, 10);
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    return score;
}

// TODO Entry 62 of lbl_804225D8
s32 fn_801AC590(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *battlers[8];
    s32 score = 0;
    u8 weather = fn_80181718(trainer, NULL, 1);
    u16 battlerCount = fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    u16 i;
    if (weather == BATTLE_WEATHER_SUNNY) {
        score = fn_8017F244(0, 10);
    }
    if (fn_80180B40(trainer, attacker, 0.5f, -1) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    for (i = 0; i < battlerCount; i++) {
        if (fn_801824F8(trainer, battlers[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    if (weather == BATTLE_WEATHER_RAINING || weather == BATTLE_WEATHER_SANDSTORM || weather == BATTLE_WEATHER_HAILING) {
        score = fn_8017F244(score, -10);
    }
    return score;
}

// TODO Entry 63 of lbl_804225D8
s32 fn_801AC6B4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *battlers[8];
    s32 score = 0;
    u16 battlerCount = fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    u16 i;
    if (fn_80180B40(trainer, attacker, 0.5f, -1) == TRUE) {
        score = fn_8017F244(0, 30);
    }
    for (i = 0; i < battlerCount; i++) {
        if (fn_801824F8(trainer, battlers[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    return score;
}

// TODO Entry 64 of lbl_804225D8
s32 fn_801AC78C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *battlers[8];
    s32 score = 0;
    u8 weather = fn_80181718(trainer, NULL, 0);
    u16 battlerCount = fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    u16 holdEffect;
    u16 i;
    holdEffect = fn_801804B8(trainer, attacker);
    if (holdEffect == HOLD_EFFECT_SLP_RESTORE || holdEffect == HOLD_EFFECT_STATUS_RESTORE) {
        score = fn_8017F244(0, 20);
    }
    if (fn_80180B40(trainer, attacker, 0.5f, -1) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80180B9C(trainer, attacker) == FALSE) {
        score = fn_8017F244(score, 5);
    }
    if (fn_80180618(trainer, attacker, ABILITY_HYDRATION) == TRUE && (weather & 2)) {
        score = fn_8017F244(score, 20);
    }
    for (i = 0; i < battlerCount; i++) {
        if (fn_801824F8(trainer, battlers[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    return fn_8017F244(score, -20);
}

// TODO Entry 71 of lbl_804225D8
s32 fn_801ADB90(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8017CE00 *members[24];
    Unk8048DFB8 *battlers[8];
    s32 score = 0;
    u16 battlerCount = fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    u16 memberCount = fn_801C05F0(NULL, trainer, members, TRUE, TRUE);
    u16 i;
    for (i = 0; i < memberCount; i++) {
        if (fn_80180058(trainer, members[i]) == FALSE) {
            score = fn_8017F244(score, 10);
        }
    }
    for (i = 0; i < battlerCount; i++) {
        if (fn_801824F8(trainer, battlers[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    return score;
}

s32 fn_801ADC98(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *battlers[8];
    s32 score = 0;
    u16 battlerCount = fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    u16 i;
    fn_80181380(trainer, defender);
    for (i = 0; i < battlerCount; i++) {
        u16 attack = fn_801800D0(trainer, battlers[i]);
        u16 spAttack = fn_80180190(trainer, battlers[i]);
        if (attack > spAttack) {
            score = fn_8017F244(0, 5);
            break;
        }
    }
    for (i = 0; i < battlerCount; i++) {
        u16 attack = fn_801800D0(NULL, battlers[i]);
        u16 spAttack = fn_80180190(NULL, battlers[i]);
        u16 defense = fn_80180130(NULL, battlers[i]);
        u16 spDefense = fn_801801F0(NULL, battlers[i]);
        if (attack + spAttack > defense + spDefense) {
            score = fn_8017F244(score, 5);
        }
    }
    if (fn_801AC4CC(defender) && fn_801AC4E8(defender)) {
        score = fn_8017F244(score, 20);
    }
    return score;
}

// TODO Entry 73 of lbl_804225D8
s32 fn_801ADE20(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *battlers[8];
    s32 score = 0;
    u16 battlerCount = fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    u16 i;
    fn_80181380(trainer, defender);
    for (i = 0; i < battlerCount; i++) {
        u16 attack = fn_801800D0(trainer, battlers[i]);
        u16 spAttack = fn_80180190(trainer, battlers[i]);
        if (attack < spAttack) {
            score = fn_8017F244(0, 5);
            break;
        }
    }
    for (i = 0; i < battlerCount; i++) {
        u16 w0 = fn_801800D0(NULL, battlers[i]);
        u16 w1 = fn_80180190(NULL, battlers[i]);
        u16 defense = fn_80180130(NULL, battlers[i]);
        u16 spDefense = fn_801801F0(NULL, battlers[i]);
        if (w0 + w1 > defense + spDefense) {
            score = fn_8017F244(score, 5);
        }
    }
    return score;
}

// TODO Entry 74 of lbl_804225D8
s32 fn_801ADF78(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *battlers[8];
    fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    return 0;
}

// TODO Entry 75 of lbl_804225D8
s32 fn_801ADFB0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *battlers[8];
    s32 score = 0;
    u16 battlerCount = fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    u16 i;
    if (fn_801807FC(trainer, defender, TYPE_GHOST) == TRUE) {
        score = fn_8017F244(0, 30);
    }
    if (fn_80181878(trainer, defender) >= 8) {
        score = fn_8017F244(score, 20);
    }
    for (i = 0; i < battlerCount; i++) {
        if (fn_801824F8(trainer, battlers[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_FORESIGHT) {
        score = fn_8017F244(score, -30);
    }
    return score;
}

// TODO Entry 77 of lbl_804225D8
s32 fn_801AE8B4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    return fn_8017F244(0, 0);
}

// TODO Entry 80 of lbl_804225D8
s32 fn_801AEC80(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 score = 0;
    u8 v = fn_80181554(trainer, NULL, defender, NULL);
    if (!(fn_8017EBB0(defender) & VOLATILE_CONDITION_NIGHTMARE)) {
        score = fn_8017F244(0, 20);
    }
    if ((u32)(fn_8017EBC8(defender) & MON_CONDITION_SLEEP) >= 3) {
        score = fn_8017F244(score, 10);
    }
    if (v == 0) {
        score = fn_8017F244(score, -5);
    }
    if ((u32)(fn_8017EBC8(defender) & MON_CONDITION_SLEEP) <= 2) {
        score = fn_8017F244(score, -20);
    }
    return score;
}

// TODO Entry 81 of lbl_804225D8
s32 fn_801AED4C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *battlers[8];
    s32 score = 0;
    u16 battlerCount = fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    int speed = fn_80180050(trainer, attacker);
    int defenderSpeed = fn_80180050(trainer, defender);
    u16 i;
    if (speed * 3 <= defenderSpeed) {
        score = fn_8017F244(0, 20);
    } else if (speed * 2 <= defenderSpeed) {
        score = fn_8017F244(0, 10);
    }
    if (defenderSpeed * 3 <= speed) {
        score = fn_8017F244(score, -20);
    } else if (defenderSpeed * 2 <= speed) {
        score = fn_8017F244(score, -10);
    }
    for (i = 0; i < battlerCount; i++) {
        if (fn_801824F8(trainer, battlers[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    return score;
}

// TODO Entry 83 of lbl_804225D8
s32 fn_801AF020(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *battlers[8];
    Unk8048DFB8 *battlers2[8];
    s32 score = 0;
    u32 found = 0;
    u16 battlerCount = fn_801C03A0(lbl_8063F248, trainer, battlers2, FALSE, TRUE);
    u16 n2 = fn_801C03A0(lbl_8063F248, trainer, battlers, TRUE, TRUE);
    u16 i;
    for (i = 0; i < n2; i++) {
        if (fn_80180D1C(trainer, defender, battlers[i]) > 0) {
            found = 1;
            break;
        }
    }
    if (found == 1) {
        score = fn_8017F244(0, 10);
    }
    for (i = 0; i < battlerCount; i++) {
        if (fn_801824F8(trainer, battlers2[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    if (fn_8018E388(lbl_8063F248) & FIELD_CONDITION_TRICK_ROOM) {
        score = fn_8017F244(score, -40);
    }
    return score;
}

// TODO Entry 84 of lbl_804225D8
s32 fn_801AF164(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *battlers[8];
    s32 score = 0;
    u16 battlerCount = fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    u16 attack;
    u16 spAttack;
    u16 i;
    fn_801800D0(trainer, defender);
    fn_80180190(trainer, defender);
    attack = fn_801800D0(trainer, defender);
    spAttack = fn_80180190(trainer, defender);
    if (attack > spAttack) {
        score = fn_8017F244(0, 10);
    }
    for (i = 0; i < battlerCount; i++) {
        if (fn_801824F8(trainer, battlers[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    if (fn_801817D0(trainer, defender) <= 4) {
        score = fn_8017F244(score, -20);
    }
    return score;
}

// TODO Entry 85 of lbl_804225D8
s32 fn_801AF28C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *battlers[8];
    s32 score = 0;
    u16 battlerCount = fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    u16 defense = fn_80180130(trainer, defender);
    u16 spDefense = fn_801801F0(trainer, defender);
    u8 i;
    if (defense > spDefense) {
        score = fn_8017F244(0, 10);
    }
    for (i = 0; i < battlerCount; i++) {
        if (fn_801824F8(trainer, battlers[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_CONFUSION) {
        score = fn_8017F244(score, 5);
    }
    if (fn_801817F0(trainer, defender) <= 4) {
        score = fn_8017F244(score, -20);
    }
    return score;
}

// TODO Entry 86 of lbl_804225D8
s32 fn_801AF3BC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *battlers[8];
    s32 score = 0;
    u16 battlerCount = fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    u16 defense = fn_80180130(trainer, defender);
    u16 spDefense = fn_801801F0(trainer, defender);
    u16 i;
    if (defense < spDefense) {
        score = fn_8017F244(0, 10);
    }
    for (i = 0; i < battlerCount; i++) {
        if (fn_801824F8(trainer, battlers[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    if (fn_80181830(trainer, defender) <= 4) {
        score = fn_8017F244(score, -20);
    }
    return score;
}

// TODO Entry 87 of lbl_804225D8
s32 fn_801AF4CC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *battlers[8];
    s32 score = 0;
    u16 battlerCount = fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    u16 i;
    for (i = 0; i < battlerCount; i++) {
        if (fn_801824F8(trainer, battlers[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(0, 10);
            break;
        }
    }
    if (fn_80181858(trainer, defender) <= 4) {
        score = fn_8017F244(score, -20);
    }
    if (fn_80180618(trainer, attacker, ABILITY_NO_GUARD) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_NO_GUARD) == TRUE) {
        score = fn_8017F244(score, -50);
    }
    return score;
}

// TODO Entry 89 of lbl_804225D8
s32 fn_801AF834(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *battlers[8];
    s32 score = 0;
    u16 battlerCount = fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    u16 attack = fn_801800D0(trainer, defender);
    u16 spAttack = fn_80180190(trainer, defender);
    u16 defense = fn_80180130(trainer, defender);
    u16 spDefense = fn_801801F0(trainer, defender);
    u16 i;
    if (attack > spAttack) {
        score = fn_8017F244(0, 10);
    }
    if (defense > spDefense) {
        score = fn_8017F244(score, 10);
    }
    for (i = 0; i < battlerCount; i++) {
        if (fn_801824F8(trainer, battlers[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    if (fn_801817D0(trainer, defender) <= 4 && fn_801817F0(trainer, defender) <= 4) {
        score = fn_8017F244(score, -20);
    }
    return score;
}

// TODO Entry 90 of lbl_804225D8
s32 fn_801AF9A0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 score = 0;
    if (fn_80180B40(trainer, defender, 0.5f, 1) == TRUE) {
        score = fn_8017F244(0, 10);
    }
    return score;
}

// TODO Entry 95 of lbl_804225D8
s32 fn_801B0238(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *battlers[8];
    s32 score = 0;
    u16 battlerCount = fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    u16 i;
    if (fn_80180B40(trainer, attacker, 0.1f, -1) == TRUE) {
        score = fn_8017F244(0, 30);
    } else if (fn_80180B40(trainer, attacker, 0.3f, -1) == TRUE) {
        score = fn_8017F244(0, 20);
    } else if (fn_80180B40(trainer, attacker, 0.5f, -1) == TRUE) {
        score = fn_8017F244(0, 10);
    }
    for (i = 0; i < battlerCount; i++) {
        if (fn_801824F8(trainer, battlers[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    return score;
}

s32 fn_801B0D44(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *battlers[8];
    s32 score = 0;
    u16 battlerCount = fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE, attacker);
    s16 spikesLayers = fn_801B0EF0(side);
    s16 toxicSpikesLayers = fn_801B0F10(side);
    u16 i;
    if (fn_801A5A54(trainer, defender, 8, 12) == TRUE) {
        score = fn_8017F244(0, 20);
    }
    if (spikesLayers == 1) {
        score = fn_8017F244(score, 5);
    } else if (spikesLayers == 2) {
        score = fn_8017F244(score, 10);
    } else if (spikesLayers == 3) {
        score = fn_8017F244(score, 15);
    }
    if (toxicSpikesLayers == 1) {
        score = fn_8017F244(score, 5);
    } else if (toxicSpikesLayers == 2) {
        score = fn_8017F244(score, 10);
    }
    if (fn_8017EB98(side) & SIDE_CONDITION_STEALTH_ROCK) {
        score = fn_8017F244(score, 10);
    }
    for (i = 0; i < battlerCount; i++) {
        if (fn_801824F8(trainer, battlers[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    return score;
}

BOOL fn_801B1318(Unk8048DFA8 *trainer, Unk8048DFB8 **battlers, u32 count, u32 minStage, u32 maxStage) {
    u16 i;
    for (i = 0; i < count; i++) {
        if (fn_801A5A54(trainer, battlers[i], minStage, maxStage) == TRUE) {
            return 1;
        }
    }
    return 0;
}

// TODO Entry 103 of lbl_804225D8
s32 fn_801B15E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *battlers[8];
    s32 score = 0;
    u16 battlerCount = fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    u16 i;
    if (fn_801A5A54(trainer, defender, 8, 9) == TRUE) {
        score = fn_8017F244(0, 0);
    }
    if (fn_801A5A54(trainer, defender, 10, 12) == TRUE) {
        score = fn_8017F244(score, 0);
    }
    for (i = 0; i < battlerCount; i++) {
        if (fn_801824F8(trainer, battlers[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    if (fn_801A5A54(trainer, defender, 3, 4) == TRUE) {
        score = fn_8017F244(score, -10);
    }
    if (fn_801A5A54(trainer, defender, 0, 2) == TRUE) {
        score = fn_8017F244(score, -20);
    }
    return score;
}

// TODO Entry 105 of lbl_804225D8
s32 fn_801B1944(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *battlers[8];
    s32 score = 0;
    BattleContext *battleCtx;
    BattleSystem *battleSys;
    u16 battlerCount;
    u16 i;
    battleSys = fn_803AC828();
    battleCtx = BattleSystem_GetBattleContext(fn_803AC828());
    battlerCount = fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    if (BattleContext_Get(battleSys, battleCtx, BATTLECTX_RECYCLE_ITEM_FOR, fn_8017E954(attacker)) != 0) {
        score = fn_8017F244(0, 20);
    }
    for (i = 0; i < battlerCount; i++) {
        if (fn_801824F8(trainer, battlers[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    return score;
}

// TODO Entry 108 of lbl_804225D8
s32 fn_801B21B8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *battlers[8];
    u16 battlerCount = fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    s32 score = fn_8017F244(0, (u16)fn_8017E900() % 21);
    u16 i;
    for (i = 0; i < battlerCount; i++) {
        if (fn_801824F8(trainer, battlers[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    return score;
}

// TODO Entry 109 of lbl_804225D8
s32 fn_801B2280(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    u16 s = fn_80185C5C(trainer, attacker);
    if (s != move && s != 0) {
        return fn_8019BEC4(trainer, attacker, s, defender);
    }
    return 0;
}

// TODO Entry 112 of lbl_804225D8
s32 fn_801B27BC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 score = 0;
    if (fn_8017EBC8(attacker) & MON_CONDITION_SLEEP) {
        if (fn_801B0F30(trainer, attacker) == 0) {
            score = fn_8017F244(0, 100);
        }
        if (fn_801B0F30(trainer, attacker) == 1) {
            score = fn_8017F244(score, -10);
        }
    }
    return score;
}

s32 fn_801B2C28(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *allies[8];
    Unk8048DFB8 *opponents[8];
    u16 moves[28];
    s32 score = 0;
    u16 partySlot = 0;
    u16 i;
    u16 j;
    u32 allyHasEarthquake = FALSE;
    u32 allyHasExplosion = FALSE;
    u32 allyUsesEarthquake = FALSE;
    u32 allyUsesExplosion = FALSE;
    BattleSystem *battleSys = fn_803AC828();
    BattleContext *battleCtx = BattleSystem_GetBattleContext(battleSys);
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u16 allyCount;
    u16 lastMove;
    u32 knownMove;
    BOOL found;
    fn_801C0AAC(UNK_801C0AAC_PARTNER_BATTLER, attacker);
    allyCount = fn_801C03A0(lbl_8063F248, trainer, allies, TRUE, TRUE);
    lastMove = fn_80181380(trainer, attacker);
    fn_80181380(trainer, defender);
    for (i = 0; i < allyCount; i++) {
        u16 moveCount;
        if (attacker == allies[i]) {
            continue;
        }
        moveCount = fn_801810F4(trainer, allies[i], moves, NULL, 1);
        if (moveCount == 0) {
            continue;
        }
        for (j = 0; j < moveCount; j++) {
            Unk801C6798 callback = fn_801C6798(moves[j]);
            if (callback == NULL) {
                callback = fn_801A5B34;
            }
            if (callback == fn_801A7A10) {
                allyHasEarthquake = TRUE;
            }
            if (callback == fn_801A7290) {
                allyHasExplosion = TRUE;
            }
        }
    }
    for (knownMove = 0; knownMove < MAX_MOVES; knownMove++) {
        Unk801C6798 callback = fn_801C6798((u16)knownMove);
        if (callback == NULL) {
            callback = fn_801A5B34;
        }
        if (callback == fn_801A7A10 || callback == fn_801A7290) {
            if (fn_801C06CC(NULL, trainer, TRUE, TRUE, (u16)knownMove, NULL) == TRUE) {
                if (callback == fn_801A7A10) {
                    allyUsesEarthquake = TRUE;
                }
                if (callback == fn_801A7290) {
                    allyUsesExplosion = TRUE;
                }
            }
        }
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        if (allyHasEarthquake == TRUE || allyHasExplosion == TRUE || fn_80182350(trainer, allies[i], MOVE_SURF) == 2 ||
            fn_80182350(trainer, allies[i], MOVE_DISCHARGE) == 2 ||
            fn_80182350(trainer, allies[i], MOVE_LAVA_PLUME) == 2) {
            score = fn_8017F244(score, 10);
        }
    }
    if (allyUsesEarthquake == TRUE || allyUsesExplosion == TRUE ||
        fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_SURF, NULL) == TRUE ||
        fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_DISCHARGE, NULL) == TRUE ||
        fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_LAVA_PLUME, NULL) == TRUE) {
        score = fn_8017F244(score, 60);
    }
    if (fn_80180618(trainer, attacker, ABILITY_SPEED_BOOST) == TRUE && fn_8017F630(trainer, lastMove, 4) == TRUE) {
        score = fn_8017F244(score, 10);
    }
    if (fn_80180B9C(trainer, attacker) == TRUE &&
        (fn_80180618(trainer, attacker, ABILITY_QUICK_FEET) == TRUE ||
         fn_80180618(trainer, attacker, ABILITY_GUTS) == TRUE) &&
        (fn_801804B8(trainer, attacker) == HOLD_EFFECT_PSN_USER ||
         fn_801804B8(trainer, attacker) == HOLD_EFFECT_BRN_USER)) {
        score = fn_8017F244(score, 50);
    }
    found = FALSE;
    for (i = 0; i < opponentCount; i++) {
        Unk8048DFA8 *opponent = fn_801BF694(NULL, opponents[i]);
        if (fn_80181554(trainer, NULL, opponents[i], NULL) || fn_801C116C(opponent, &partySlot) == NULL) {
            found = TRUE;
            break;
        }
    }
    if (found) {
        for (i = 0; i < opponentCount; i++) {
            if (fn_80181700(opponents[i]) & MOVE_EFFECT_YAWN) {
                score = fn_8017F244(score, 50);
                break;
            }
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SELFDESTRUCT) == 1 ||
            fn_801824F8(trainer, opponents[i], MOVE_EXPLOSION) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    if ((u16)BattleContext_Get(battleSys, battleCtx, BATTLECTX_MOVE_PREV_FOR, fn_8017E954(attacker)) == MOVE_PROTECT ||
        (u16)BattleContext_Get(battleSys, battleCtx, BATTLECTX_MOVE_PREV_FOR, fn_8017E954(attacker)) == MOVE_DETECT) {
        if (fn_801B37E4(attacker)) {
            score = fn_8017F244(score, fn_801B37E4(attacker) * -30);
        }
    }
    if (fn_801807FC(trainer, attacker, TYPE_GHOST) == TRUE) {
        if (allyHasExplosion == TRUE) {
            score = fn_8017F244(score, -10);
        }
        if (allyUsesExplosion == TRUE) {
            score = fn_8017F244(score, -60);
        }
    }
    if (fn_801807FC(trainer, attacker, TYPE_FLYING) == TRUE ||
        fn_80180618(trainer, attacker, ABILITY_LEVITATE) == TRUE ||
        fn_80180618(trainer, attacker, ABILITY_WONDER_GUARD) == TRUE) {
        if (allyHasEarthquake == TRUE) {
            score = fn_8017F244(score, -10);
        }
        if (allyUsesEarthquake == TRUE) {
            score = fn_8017F244(score, -60);
        }
    }
    for (i = 0; i < allyCount; i++) {
        u16 moveCount;
        if (attacker == allies[i]) {
            continue;
        }
        moveCount = fn_801810F4(trainer, allies[i], moves, NULL, 1);
        if (moveCount == 0) {
            continue;
        }
        for (j = 0; j < moveCount; j++) {
            if (moves[j] == MOVE_FOLLOW_ME) {
                score = fn_8017F244(score, -30);
                break;
            }
        }
        if (j < moveCount) {
            break;
        }
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_FOLLOW_ME, NULL) == TRUE) {
        score = fn_8017F244(score, -50);
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        if (fn_80180618(trainer, attacker, ABILITY_FLASH_FIRE) == TRUE &&
            fn_80182350(trainer, allies[i], MOVE_LAVA_PLUME) == 2) {
            score = fn_8017F244(score, -10);
            break;
        }
    }
    if (fn_80180618(trainer, attacker, ABILITY_FLASH_FIRE) == TRUE &&
        fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_LAVA_PLUME, NULL) == TRUE) {
        score = fn_8017F244(score, -60);
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        if ((fn_80180618(trainer, attacker, ABILITY_VOLT_ABSORB) == TRUE ||
             fn_80180618(trainer, attacker, ABILITY_MOTOR_DRIVE) == TRUE ||
             fn_801807FC(trainer, attacker, TYPE_GROUND) == TRUE) &&
            fn_80182350(trainer, allies[i], MOVE_DISCHARGE) == 2) {
            score = fn_8017F244(score, -10);
        }
    }
    if ((fn_80180618(trainer, attacker, ABILITY_VOLT_ABSORB) == TRUE ||
         fn_80180618(trainer, attacker, ABILITY_MOTOR_DRIVE) == TRUE ||
         fn_801807FC(trainer, attacker, TYPE_GROUND) == TRUE) &&
        fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_DISCHARGE, NULL) == TRUE) {
        score = fn_8017F244(score, -60);
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        if ((fn_80180618(trainer, attacker, ABILITY_WATER_ABSORB) == TRUE ||
             fn_80180618(trainer, attacker, ABILITY_DRY_SKIN) == TRUE) &&
            fn_80182350(trainer, allies[i], MOVE_SURF) == 2) {
            score = fn_8017F244(score, -10);
            break;
        }
    }
    if ((fn_80180618(trainer, attacker, ABILITY_WATER_ABSORB) == TRUE ||
         fn_80180618(trainer, attacker, ABILITY_DRY_SKIN) == TRUE) &&
        fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_SURF, NULL) == TRUE) {
        score = fn_8017F244(score, -60);
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_FEINT) == 1 ||
            fn_801824F8(trainer, opponents[i], MOVE_SHADOW_FORCE) == 1) {
            score = fn_8017F244(score, -10);
            break;
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801AC4CC(opponents[i]) && fn_801AC4E8(opponents[i])) {
            score = fn_8017F244(score, -50);
        }
    }
    if ((fn_80180618(trainer, attacker, ABILITY_GUTS) == TRUE ||
         fn_80180618(trainer, attacker, ABILITY_QUICK_FEET) == TRUE) &&
        fn_80180B9C(trainer, attacker) == FALSE) {
        score = fn_8017F244(score, -50);
    }
    if ((fn_8017EBC8(attacker) & MON_CONDITION_ANY_POISON) || (fn_8017EBC8(attacker) & MON_CONDITION_BURN) ||
        (fn_8017EBB0(attacker) & VOLATILE_CONDITION_CURSE) || (fn_80181700(attacker) & MOVE_EFFECT_LEECH_SEED)) {
        score = fn_8017F244(score, -50);
    }
    return score;
}

// TODO Entry 130 of lbl_804225D8
s32 fn_801B57A8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *battlers[8];
    s32 score = 0;
    u16 battlerCount = fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    u16 i;
    if (fn_801818F8(trainer, attacker) == 1) {
        score = fn_8017F244(0, 30);
    }
    for (i = 0; i < battlerCount; i++) {
        if (fn_801824F8(trainer, battlers[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    return score;
}

// TODO Entry 135 of lbl_804225D8
s32 fn_801B61A0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 score = 0;
    if (fn_80180A4C(trainer, defender) == SPECIES_SHUCKLE) {
        score = fn_8017F244(0, 10);
    }
    return score;
}

// TODO Entry 136 of lbl_804225D8
s32 fn_801B61F0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 score = 0;
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE, attacker);
    if (fn_801C0A4C(side, SIDE_CONDITION_LIGHT_SCREEN) != 0 || fn_801C0A4C(side, SIDE_CONDITION_REFLECT) != 0) {
        score = fn_8017F244(0, 10);
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    return score;
}

// TODO Entry 137 of lbl_804225D8
s32 fn_801B629C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 score;
    u16 attackerMaxHP;
    s32 x;
    fn_80180A9C(trainer, attacker);
    attackerMaxHP = fn_80180AC8(trainer, attacker);
    x = fn_8019C308(trainer, attacker, move, defender, 1) / 2 * 100 / attackerMaxHP;
    if (x > 100) {
        x = 100;
    }
    score = fn_8017F244(0, x / 5);
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    return score;
}

// TODO Entry 138 of lbl_804225D8
s32 fn_801B6370(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *battlers[8];
    s32 score = 0;
    u16 battlerCount = fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    u32 moveIdx;
    u16 i;
    for (i = 0; i < battlerCount; i++) {
        if (fn_801824F8(trainer, battlers[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(0, 10);
            break;
        }
    }
    for (moveIdx = 0; moveIdx < 5; moveIdx++) {
        if (fn_801C06CC(NULL, trainer, TRUE, TRUE, lbl_80421808[(u16)moveIdx], defender) == TRUE) {
            score = fn_8017F244(score, -100);
            break;
        }
    }
    if (fn_80180618(trainer, defender, ABILITY_TANGLED_FEET) == TRUE) {
        score = fn_8017F244(score, -20);
    }
    return score;
}

// TODO Entry 141 of lbl_804225D8
s32 fn_801B696C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *battlers[8];
    s32 score = 0;
    u16 battlerCount = fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    u16 i;
    for (i = 0; i < battlerCount; i++) {
        if (fn_801824F8(trainer, battlers[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(0, 10);
            break;
        }
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_ATTRACT, defender) == TRUE) {
        score = fn_8017F244(score, -100);
    }
    return score;
}

s32 fn_801B6BC0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *opponents[8];
    Unk8048DFB8 *allies[8];
    u16 moves[28];
    s32 score = 0;
    u16 allyCount = fn_801C03A0(lbl_8063F248, trainer, allies, TRUE, TRUE);
    u16 opponentCount;
    u8 inaccurateMoveCount;
    u16 i;
    u16 j;
    u8 groundMoveCount;
    s32 stages;
    fn_801C0AAC(UNK_801C0AAC_PARTNER_BATTLER, attacker);
    opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    for (i = 0; i < opponentCount; i++) {
        if (fn_801807FC(trainer, opponents[i], TYPE_FLYING) == TRUE ||
            fn_80180618(trainer, opponents[i], ABILITY_LEVITATE) == TRUE || fn_801B70B8(opponents[i])) {
            score = fn_8017F244(score, 5);
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_80180618(trainer, opponents[i], ABILITY_TANGLED_FEET) == TRUE ||
            fn_80180618(trainer, opponents[i], ABILITY_SAND_VEIL) == TRUE ||
            fn_80180618(trainer, opponents[i], ABILITY_SNOW_CLOAK) == TRUE) {
            score = fn_8017F244(score, 5);
        }
    }
    stages = 0;
    for (i = 0; i < opponentCount; i++) {
        stages += (fn_80181878(trainer, opponents[i]) - 6) * 5;
    }
    if (stages > 0) {
        score = fn_8017F244(score, stages);
    }
    if (!(fn_8018E388(lbl_8063F248) & FIELD_CONDITION_GRAVITY)) {
        score = fn_8017F244(score, 10);
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    groundMoveCount = 0;
    for (i = 0; i < allyCount; i++) {
        u16 moveCount = fn_801810F4(trainer, allies[i], moves, NULL, 1);
        if (moveCount == 0) {
            continue;
        }
        for (j = 0; j < moveCount; j++) {
            if (fn_8017F630(trainer, moves[j], 1) == TRUE &&
                lbl_8063CE34.moveData.fn_80392BD4(moves[j]) == TYPE_GROUND) {
                score = fn_8017F244(score, 5);
                groundMoveCount++;
                break;
            }
        }
    }
    if (groundMoveCount == 0) {
        score = fn_8017F244(score, -10);
    }
    inaccurateMoveCount = 0;
    for (i = 0; i < allyCount; i++) {
        u16 moveCount = fn_801810F4(trainer, allies[i], moves, NULL, 1);
        if (moveCount == 0) {
            continue;
        }
        for (j = 0; j < moveCount; j++) {
            if (lbl_8063CE34.moveData.fn_80392C08(moves[j]) < fn_801C1A40() &&
                fn_8017F630(trainer, moves[j], 1) == TRUE) {
                score = fn_8017F244(score, 10);
                inaccurateMoveCount++;
                break;
            }
        }
    }
    if (inaccurateMoveCount == 0) {
        score = fn_8017F244(score, -20);
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        if (fn_801807FC(trainer, allies[i], TYPE_FLYING) == TRUE ||
            fn_80180618(trainer, allies[i], ABILITY_LEVITATE) == TRUE || fn_801B70B8(allies[i])) {
            score = fn_8017F244(score, -10);
            break;
        }
    }
    stages = 0;
    for (i = 0; i < allyCount; i++) {
        stages += (fn_80181878(trainer, allies[i]) - 6) * -10;
    }
    if (stages < 0) {
        score = fn_8017F244(score, stages);
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_GRAVITY, NULL) == TRUE) {
        score = fn_8017F244(score, -20);
    }
    return score;
}

// TODO Entry 144 of lbl_804225D8
s32 fn_801B70D8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *battlers[8];
    s32 score = 0;
    u16 battlerCount;
    u16 i;
    fn_801C0AAC(UNK_801C0AAC_PARTNER_BATTLER, attacker);
    battlerCount = fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    if (fn_801807FC(trainer, defender, TYPE_DARK) == TRUE) {
        score = fn_8017F244(0, 30);
    }
    if (fn_80181878(trainer, defender) >= 8) {
        score = fn_8017F244(score, 20);
    }
    for (i = 0; i < battlerCount; i++) {
        if (fn_801824F8(trainer, battlers[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    if (fn_80181700(defender) & MOVE_EFFECT_MIRACLE_EYE) {
        score = fn_8017F244(score, -30);
    }
    return score;
}

// TODO Entry 145 of lbl_804225D8
s32 fn_801B71FC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 score = 0;
    if (fn_8017EBC8(defender) & MON_CONDITION_SLEEP) {
        score = fn_8017F244(0, 10);
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    return score;
}

// TODO Entry 146 of lbl_804225D8
s32 fn_801B7288(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 score = 0;
    if (fn_801804B8(trainer, attacker) == HOLD_EFFECT_STATDOWN_RESTORE) {
        score = fn_8017F244(0, 10);
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_8018E388(lbl_8063F248) & FIELD_CONDITION_TRICK_ROOM) {
        score = fn_8017F244(score, 10);
    }
    return fn_8017F244(score, 0);
}

// TODO Entry 147 of lbl_804225D8
s32 fn_801B733C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 score = 0;
    u8 weather = fn_80181718(trainer, NULL, 1);
    u8 speedStage;
    if (fn_80180D1C(trainer, defender, attacker) > 0) {
        score = fn_8017F244(0, 10);
    }
    if ((fn_80180618(trainer, defender, ABILITY_CHLOROPHYLL) == TRUE && weather == BATTLE_WEATHER_SUNNY) ||
        (fn_80180618(trainer, defender, ABILITY_SWIFT_SWIM) == TRUE && weather == BATTLE_WEATHER_RAINING)) {
        score = fn_8017F244(score, 10);
    }
    speedStage = fn_80181850(trainer, attacker);
    if (speedStage < 6) {
        score = fn_8017F244(score, (6 - speedStage) * 10);
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80180D1C(trainer, attacker, defender) > 0) {
        score = fn_8017F244(score, -20);
    }
    return score;
}

// TODO Entry 148 of lbl_804225D8
s32 fn_801B7494(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8017CE00 *members[24];
    s32 score = 0;
    u8 memberCount = fn_801C05F0(NULL, trainer, members, TRUE, TRUE);
    if (fn_80180B40(trainer, attacker, 0.1f, -1) == TRUE) {
        score = fn_8017F244(0, 30);
    } else if (fn_80180B40(trainer, attacker, 0.3f, -1) == TRUE) {
        score = fn_8017F244(0, 20);
    } else if (fn_80180B40(trainer, attacker, 0.5f, -1) == TRUE) {
        score = fn_8017F244(0, 10);
    }
    if (((u8)fn_801C087C(NULL) == 2 && memberCount <= 2) || ((u8)fn_801C087C(NULL) == 1 && memberCount <= 1)) {
        score = fn_8017F244(score, -150);
    }
    return score;
}

// TODO Entry 149 of lbl_804225D8
s32 fn_801B75C0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *battlers[8];
    s32 score = 0;
    u16 battlerCount = fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    u16 i;
    for (i = 0; i < battlerCount; i++) {
        if (fn_801824F8(trainer, battlers[i], MOVE_SELFDESTRUCT) == 1 ||
            fn_801824F8(trainer, battlers[i], MOVE_EXPLOSION) == 1) {
            score = fn_8017F244(0, 30);
            break;
        }
    }
    if (fn_80181380(trainer, defender) == MOVE_PROTECT || fn_80181380(trainer, defender) == MOVE_DETECT) {
        score = fn_8017F244(score, -30);
    }
    return score;
}

// TODO Entry 151 of lbl_804225D8
s32 fn_801B78E4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *battlers[8];
    Unk8048DFB8 *battlers2[8];
    s32 score = 0;
    u16 battlerCount;
    u16 i;
    fn_801C03A0(lbl_8063F248, trainer, battlers2, TRUE, TRUE);
    battlerCount = fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    if (fn_801818F8(trainer, attacker) == 0) {
        score = fn_8017F244(0, 20);
    }
    for (i = 0; i < battlerCount; i++) {
        if (fn_801824F8(trainer, battlers[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    if (fn_801818F8(trainer, attacker) == 1) {
        score = fn_8017F244(score, -10);
    }
    return score;
}

// TODO Entry 154 of lbl_804225D8
s32 fn_801B7DA0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 score = 0;
    if (fn_801804B8(trainer, attacker) == HOLD_EFFECT_STATDOWN_RESTORE) {
        score = fn_8017F244(0, 10);
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    return fn_8017F244(score, 0);
}

// TODO Entry 155 of lbl_804225D8
s32 fn_801B7E34(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *battlers[8];
    s32 score = 0;
    fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    if (fn_80180D1C(trainer, defender, attacker) > 0) {
        score = fn_8017F244(0, 10);
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80180D1C(trainer, attacker, defender) > 0) {
        score = fn_8017F244(score, -5);
    }
    return score;
}

s32 fn_801B8A04(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *battlers[8];
    s32 score = 0;
    u16 attack = fn_801800D0(NULL, defender);
    u16 spAttack = fn_80180190(NULL, defender);
    u16 defense = fn_80180130(NULL, defender);
    u16 spDefense = fn_801801F0(NULL, defender);
    u16 knownMove = 0;
    u16 battlerCount = fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    u32 moveIdx;
    u16 i;
    u8 statusMoveCount;
    if (fn_80180D1C(trainer, attacker, defender) > 0) {
        score = fn_8017F244(0, 20);
    }
    for (i = 0; i < battlerCount; i++) {
        if (fn_801824F8(trainer, battlers[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    if (attack + spAttack > defense + spDefense) {
        score = fn_8017F244(score, 10);
    }
    if (fn_801B8C44(defender)) {
        score = fn_8017F244(score, 10);
    }
    if (fn_801AC4CC(defender)) {
        u16 encoredMove = fn_801AC4CC(defender);
        if (fn_8017F630(trainer, encoredMove, 1) == TRUE) {
            score = fn_8017F244(score, 10);
        }
    }
    if (fn_801804B8(trainer, attacker) == HOLD_EFFECT_PRIORITY_DOWN) {
        score = fn_8017F244(score, -10);
    }
    statusMoveCount = 0;
    for (moveIdx = 0; moveIdx < 28; moveIdx++) {
        if (fn_80182624(trainer, defender, &knownMove, moveIdx) == 2 &&
            lbl_8063CE34.moveData.fn_80392B6C(knownMove) == CLASS_STATUS) {
            statusMoveCount++;
        }
    }
    return fn_8017F244(score, statusMoveCount * -10);
}

// TODO Entry 179 of lbl_804225D8
s32 fn_801BCB1C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *battlers[8];
    s32 score = 0;
    fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    if (fn_80180618(trainer, attacker, ABILITY_SKILL_LINK) == TRUE) {
        score = fn_8017F244(0, 10);
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
        score = fn_8017F244(score, 5);
    }
    return score;
}

// TODO Entry 186 of lbl_804225D8
s32 fn_801BDB48(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    s32 score = 0;
    u16 defenderItem = fn_80180478(trainer, defender);
    if (fn_80180618(trainer, defender, ABILITY_GLUTTONY) == TRUE) {
        score = fn_8017F244(0, 5);
    }
    if (lbl_8063CE34.itemData.fn_8038FDE0(defenderItem)) {
        score = fn_8017F244(score, 20);
    }
    if (fn_80180618(trainer, defender, ABILITY_STICKY_HOLD) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_MULTITYPE) == TRUE) {
        score = fn_8017F244(score, -5);
    }
    return score;
}

// TODO Entry 193 of lbl_804225D8
s32 fn_801BEC5C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *battlers[8];
    Unk8048DFB8 *battlers2[8];
    s32 score = 0;
    u16 battlerCount = fn_801C03A0(lbl_8063F248, trainer, battlers2, TRUE, TRUE);
    u16 n2 = fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    u16 i;
    for (i = 0; i < battlerCount; i++) {
        if (fn_80180618(trainer, battlers2[i], ABILITY_SOUNDPROOF) == TRUE) {
            score = fn_8017F244(score, 10);
        }
    }
    for (i = 0; i < n2; i++) {
        if (fn_80180618(trainer, battlers[i], ABILITY_SOUNDPROOF) == TRUE) {
            score = fn_8017F244(score, -10);
        }
    }
    return score;
}

// TODO Entry 196 of lbl_804225D8
s32 fn_801BF040(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *battlers[8];
    s32 score = 0;
    u16 battlerCount = fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    u16 i;
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(0, 30);
    }
    for (i = 0; i < battlerCount; i++) {
        if (fn_80180618(trainer, battlers[i], ABILITY_FLASH_FIRE) == TRUE) {
            score = fn_8017F244(score, -20);
        }
    }
    return score;
}

// TODO Entry 197 of lbl_804225D8
s32 fn_801BF114(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *battlers[8];
    s32 score = 0;
    u16 battlerCount = fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    u16 i;
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(0, 30);
    }
    for (i = 0; i < battlerCount; i++) {
        if (fn_80180618(trainer, battlers[i], ABILITY_WATER_ABSORB) == TRUE ||
            fn_80180618(trainer, battlers[i], ABILITY_DRY_SKIN) == TRUE) {
            score = fn_8017F244(score, -20);
        }
    }
    return score;
}

#pragma pop

// TODO Empties an array of battlers.
void fn_801BF200(Unk8048DFB8 **battlers) {
    battlers[0] = NULL;
    battlers[1] = NULL;
    battlers[2] = NULL;
    battlers[3] = NULL;
    battlers[4] = NULL;
    battlers[5] = NULL;
    battlers[6] = NULL;
    battlers[7] = NULL;
}

// TODO Puts a battler in the first free entry of an array and returns its index, or -1 if the array is full.
s16 fn_801BF228(Unk8048DFB8 **battlers, Unk8048DFB8 *battler) {
    if (battlers[0] == NULL) {
        battlers[0] = battler;
        return 0;
    }
    if (battlers[1] == NULL) {
        battlers[1] = battler;
        return 1;
    }
    if (battlers[2] == NULL) {
        battlers[2] = battler;
        return 2;
    }
    if (battlers[3] == NULL) {
        battlers[3] = battler;
        return 3;
    }
    if (battlers[4] == NULL) {
        battlers[4] = battler;
        return 4;
    }
    if (battlers[5] == NULL) {
        battlers[5] = battler;
        return 5;
    }
    if (battlers[6] == NULL) {
        battlers[6] = battler;
        return 6;
    }
    if (battlers[7] == NULL) {
        battlers[7] = battler;
        return 7;
    }
    return -1;
}

// TODO Lists the battlers that stand in a given relation (enum Unk801BF2F0) to one of them, and returns their number.
// TODO Does not match yet: register allocation
u16 fn_801BF2F0(Unk8063F248 *field, Unk8048DFB8 **battlers, u32 onlyActive, u32 relation, Unk8048DFB8 *battler) {
    Unk8017CDD8 *ownSide;
    Unk8017CDD8 *side;
    Unk8048DFA8 *trainer;
    Unk8048DFB8 *other;
    u16 count;
    u32 trainerCount;
    u32 battlerCount;
    u32 i, j, k;

    fn_801BF200(battlers);
    count = 0;
    trainerCount = (u8)fn_801C083C(field);
    battlerCount = (u8)fn_801C087C(field);
    if (relation != UNK_801BF2F0_ALL) {
        if (!fn_801C37C4(battler)) {
            return 0;
        }
        ownSide = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OWN_SIDE, battler);
    } else {
        ownSide = NULL;
    }
    for (i = 0; i < 2; i++) {
        side = fn_801BF47C(field, i);
        if (side == NULL) {
            continue;
        }
        if (relation == UNK_801BF2F0_SAME_SIDE) {
            if (ownSide != side) {
                continue;
            }
        } else if (relation == UNK_801BF2F0_OTHER_SIDE && ownSide == side) {
            continue;
        }
        for (j = 0; (u16)j < trainerCount; j++) {
            trainer = fn_801C0978(side, j);
            if (trainer == NULL) {
                continue;
            }
            for (k = 0; (u16)k < battlerCount; k++) {
                other = fn_801C0F7C(trainer, k);
                if (other == NULL) {
                    continue;
                }
                if (onlyActive == TRUE && !fn_801C38C0(other)) {
                    continue;
                }
                if (relation == UNK_801BF2F0_ALL_BUT_SELF && other == battler) {
                    continue;
                }
                if (fn_801BF228(battlers, other) >= 0) {
                    count++;
                }
            }
        }
    }
    return count;
}

// TODO Returns a side, or NULL if fn_801C090C refuses it.
Unk8017CDD8 *fn_801BF47C(Unk8063F248 *field, u16 side) {
    Unk8017CDD8 *result = fn_801C08C8(field, side);
    if (fn_801C090C(result) == FALSE) {
        return NULL;
    }
    return result;
}

// TODO Returns the weather (enum BattleWeather). With checkAbilities, Cloud Nine and Air Lock hide it.
u8 fn_801BF4C0(Unk8063F248 *field, u32 checkAbilities) {
    if (field == NULL) {
        field = lbl_8063F248;
    }
    if (checkAbilities == TRUE) {
        if (fn_801BFC48(field, ABILITY_CLOUD_NINE, UNK_801BFC48_ALL_BUT_SELF, NULL) != 0) {
            return BATTLE_WEATHER_NONE;
        }
        if (fn_801BFC48(field, ABILITY_AIR_LOCK, UNK_801BFC48_ALL_BUT_SELF, NULL) != 0) {
            return BATTLE_WEATHER_NONE;
        }
    }
    if (fn_8018E388(field) & FIELD_CONDITION_SUNNY) {
        return BATTLE_WEATHER_SUNNY;
    }
    if (fn_8018E388(field) & FIELD_CONDITION_RAINING) {
        return BATTLE_WEATHER_RAINING;
    }
    if (fn_8018E388(field) & FIELD_CONDITION_SANDSTORM) {
        return BATTLE_WEATHER_SANDSTORM;
    }
    if (fn_8018E388(field) & FIELD_CONDITION_HAILING) {
        return BATTLE_WEATHER_HAILING;
    }
    return BATTLE_WEATHER_NONE;
}

// TODO Returns the trainer whose party holds a member.
// TODO Does not match yet: register allocation
Unk8048DFA8 *fn_801BF5D8(Unk8063F248 *field, Unk8017CE00 *member) {
    u32 i, j, k;
    for (i = 0; i < 2; i++) {
        Unk8017CDD8 *side = fn_801C08C8(field, i);
        if (side != NULL) {
            for (j = 0; j < 2; j++) {
                Unk8048DFA8 *trainer = fn_801C0A7C(side, j);
                if (trainer != NULL) {
                    for (k = 0; k < MAX_PARTY_SIZE; k++) {
                        Unk8017CE00 *other = fn_801C1BC0(trainer, k);
                        if (other != NULL && member == other) {
                            return trainer;
                        }
                    }
                }
            }
        }
    }
    return NULL;
}

// TODO Returns the trainer of a battler. The value of the last call is returned without a return statement.
Unk8048DFA8 *fn_801BF694(Unk8063F248 *field, Unk8048DFB8 *battler) {
    Unk8017CE00 *member;
    if (battler == NULL) {
        return NULL;
    }
    member = Unk8048DFB8_Get004(battler);
    if (member == NULL) {
        return NULL;
    }
    if (fn_801BF5D8(field, member) == NULL) {
        return NULL;
    }
}

// TODO Whether the first of two battlers acts before the second: by the priority of their moves if useMoves is set,
// then by speed, then at random.
// TODO Does not match yet: register allocation
u32 fn_801BF6F0(Unk8063F248 *field, Unk8048DFB8 *battler1, Unk8048DFB8 *battler2, BOOL useMoves) {
    u8 weather;
    u32 speed1, speed2;
    u16 move1, move2;
    s8 priority1, priority2;

    if (battler1 == NULL || battler2 == NULL) {
        return 1;
    }
    weather = fn_801BF4C0(field, TRUE);
    speed1 = fn_801C4000(battler1, 0, weather, Unk8048DFB8_GetQuickClaw(battler1));
    speed2 = fn_801C4000(battler2, 0, weather, Unk8048DFB8_GetQuickClaw(battler2));
    if (!useMoves) {
        move1 = 0;
        move2 = 0;
    } else {
        move1 = fn_801C3B60(battler1);
        move2 = fn_801C3B60(battler2);
    }
    priority1 = fn_801C6678(move1);
    priority2 = fn_801C6678(move2);
    if (priority1 != 0 || priority2 != 0) {
        if (priority1 > priority2) {
            return 1;
        }
        if (priority1 < priority2) {
            return 0;
        }
    }
    if (speed1 > speed2) {
        return 1;
    }
    if (speed1 < speed2) {
        return 0;
    }
    return randomNumber() & 1;
}

// TODO Whether arg1 comes after arg0 in the order in which the battlers of the two sides alternate.
// TODO Does not match yet: register allocation
BOOL fn_801BF9AC(Unk8048DFB8 *arg0, Unk8048DFB8 *arg1) {
    u8 kinds[4] = {
        UNK_801C0AAC_OWN_SIDE_FIRST_BATTLER,
        UNK_801C0AAC_OTHER_SIDE_FIRST_BATTLER,
        UNK_801C0AAC_OWN_SIDE_SECOND_BATTLER,
        UNK_801C0AAC_OTHER_SIDE_SECOND_BATTLER,
    };
    Unk8048DFA8 *trainer = (Unk8048DFA8 *)fn_801C0AAC(UNK_801C0AAC_FIRST_TRAINER, NULL);
    u32 order0, order1;
    u32 i;
    for (i = 0; i < 4; i++) {
        u32 kind = kinds[(u8)i];
        if (arg0 == fn_801C0AAC(kind, trainer)) {
            order0 = i;
        }
        if (arg1 == fn_801C0AAC(kind, trainer)) {
            order1 = i;
        }
    }
    return (u8)order1 < (u8)order0;
}

// TODO Returns a battler from its place.
Unk8048DFB8 *fn_801BFA6C(Unk8063F248 *field, u16 side, u16 trainer, u16 battler) {
    Unk8017CDD8 *battleSide = fn_801BF47C(field, side);
    Unk8048DFA8 *battleTrainer;
    Unk8048DFB8 *result;
    if (battleSide == NULL) {
        return NULL;
    }
    battleTrainer = fn_801C0978(battleSide, trainer);
    if (battleTrainer == NULL) {
        return NULL;
    }
    result = fn_801C0F7C(battleTrainer, battler);
    if (result == NULL) {
        return NULL;
    }
    return result;
}

// TODO Calls a function for each battler until it returns FALSE, and returns whether it never did.
// TODO Does not match yet: register allocation
BOOL fn_801BFAE0(Unk8063F248 *field, Unk801BFAE0 callback, void *arg, u32 onlyActive) {
    BOOL result = TRUE;
    u32 battleType = Unk8063F24C_GetBattleType(lbl_8063F24C);
    u32 trainerCount = (u8)fn_801C083C(field);
    u32 battlerCount = (u8)fn_801C087C(field);
    Unk8048DFB8 *battler;
    u32 i, j, k;

    if (onlyActive == TRUE) {
        for (i = 0; i < 4; i++) {
            battler = lbl_8048DFB8[(u16)i];
            if (battler != NULL && fn_801C37C4(battler) && !callback(battler, battleType, arg)) {
                result = FALSE;
                break;
            }
        }
    } else {
        for (i = 0; (u16)i < battlerCount; i++) {
            for (j = 0; (u16)j < trainerCount; j++) {
                for (k = 0; k < 2; k++) {
                    battler = fn_801BFA6C(field, k, j, i);
                    if (battler != NULL && !callback(battler, battleType, arg)) {
                        return FALSE;
                    }
                }
            }
        }
    }
    return result;
}

BOOL fn_801BFC40(Unk8048DFB8 *battler, u32 battleType, void *arg) {
    return TRUE;
}

// TODO Always returns 0, as fn_801BFC40 counts nothing.
u16 fn_801BFC48(Unk8063F248 *field, u32 ability, u32 relation, Unk8048DFB8 *reference) {
    Unk801BFC94 arg;
    arg.ability = ability;
    arg.battler = NULL;
    arg.relation = relation;
    arg.reference = reference;
    fn_801BFAE0(field, fn_801BFC40, &arg, FALSE);
    return (u32)arg.battler;
}

// TODO Callback of fn_801BFDDC.
// TODO Does not match yet: register allocation and a signed comparison
BOOL fn_801BFC94(Unk8048DFB8 *battler, u32 battleType, void *arg) {
    Unk801BFC94 *search = (Unk801BFC94 *)arg;
    Unk8048DFB8 *reference = search->reference;
    Unk8017CDD8 *wantedSide;
    Unk8017CDD8 *side;

    if (!fn_801C38C0(battler)) {
        return TRUE;
    }
    if (reference == NULL) {
        wantedSide = NULL;
    } else if (search->relation == UNK_801BFC48_SAME_SIDE) {
        wantedSide = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OWN_SIDE, reference);
    } else {
        wantedSide = search->relation == UNK_801BFC48_OTHER_SIDE ?
                         (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE, reference) :
                         NULL;
    }
    side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OWN_SIDE, battler);
    if ((search->relation == UNK_801BFC48_SAME_SIDE || search->relation == UNK_801BFC48_OTHER_SIDE) &&
        wantedSide == NULL) {
        return TRUE;
    }
    if (search->relation == UNK_801BFC48_ALL_BUT_SELF) {
        if (reference != NULL && reference == battler) {
            return TRUE;
        }
    } else if (search->relation == UNK_801BFC48_SAME_SIDE || search->relation == UNK_801BFC48_OTHER_SIDE) {
        if (wantedSide != side) {
            return TRUE;
        }
    } else {
        return TRUE;
    }
    if ((u16)search->ability == fn_801C2E3C(battler)) {
        search->battler = battler;
        return FALSE;
    }
    return TRUE;
}

// TODO Returns a battler that has an ability, among those in a given relation (enum Unk801BFC48) to another.
Unk8048DFB8 *fn_801BFDDC(Unk8063F248 *field, u32 ability, BOOL onlyActive, u32 relation, Unk8048DFB8 *reference) {
    Unk801BFC94 arg;
    arg.ability = ability;
    arg.battler = NULL;
    arg.relation = relation;
    arg.reference = reference;
    fn_801BFAE0(field, fn_801BFC94, &arg, onlyActive);
    return arg.battler;
}

// TODO Callback of fn_801BFF68.
// TODO Does not match yet: the count should be tested through a boolean
BOOL fn_801BFE24(Unk8048DFB8 *battler, u32 battleType, void *arg) {
    Unk801BFE24 *search = (Unk801BFE24 *)arg;
    Unk8048DFB8 *reference = search->reference;
    Unk8017CDD8 *wantedSide;
    Unk8017CDD8 *side;

    if ((search->onlyActive != 0) == TRUE && !fn_801C38C0(battler)) {
        return TRUE;
    }
    if (reference == NULL) {
        wantedSide = NULL;
    } else if (search->relation == UNK_801BFC48_SAME_SIDE) {
        wantedSide = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OWN_SIDE, reference);
    } else {
        wantedSide = search->relation == UNK_801BFC48_OTHER_SIDE ?
                         (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE, reference) :
                         NULL;
    }
    side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OWN_SIDE, battler);
    if ((search->relation == UNK_801BFC48_SAME_SIDE || search->relation == UNK_801BFC48_OTHER_SIDE) &&
        wantedSide == NULL) {
        return TRUE;
    }
    if (search->relation == UNK_801BFC48_ALL_BUT_SELF) {
        if (reference != NULL && reference == battler) {
            return TRUE;
        }
    } else if (search->relation == UNK_801BFC48_SAME_SIDE || search->relation == UNK_801BFC48_OTHER_SIDE) {
        if (wantedSide != side) {
            return TRUE;
        }
    } else {
        return TRUE;
    }
    search->count++;
    return TRUE;
}

// TODO Counts the battlers in a given relation (enum Unk801BFC48) to another.
u16 fn_801BFF68(Unk8063F248 *field, u32 relation, Unk8048DFB8 *reference, BOOL onlyActive) {
    Unk801BFE24 arg;
    arg.reference = reference;
    arg.count = 0;
    arg.relation = relation;
    arg.onlyActive = onlyActive;
    fn_801BFAE0(field, fn_801BFE24, &arg, FALSE);
    return arg.count;
}

// TODO Whether a battler can not leave the battle: 1 for a condition of its own, 2 for the ability of the battler
// written to arg2.
u8 fn_801BFFB4(Unk8063F248 *field, Unk8048DFB8 *battler, Unk8048DFB8 **arg2) {
    Unk8048DFB8 *shadowTag;
    Unk8048DFB8 *arenaTrap;
    Unk8048DFB8 *magnetPull;
    u32 isUngrounded = FALSE;
    u32 isSteel = FALSE;

    if (!fn_801C37C4(battler)) {
        return 0;
    }
    shadowTag = fn_801BFDDC(field, ABILITY_SHADOW_TAG, FALSE, UNK_801BFC48_OTHER_SIDE, battler);
    arenaTrap = fn_801BFDDC(field, ABILITY_ARENA_TRAP, FALSE, UNK_801BFC48_OTHER_SIDE, battler);
    magnetPull = fn_801BFDDC(field, ABILITY_MAGNET_PULL, FALSE, UNK_801BFC48_ALL_BUT_SELF, battler);
    if (fn_801C2F70(battler, TYPE_FLYING) == TRUE || fn_801C2E3C(battler) == ABILITY_LEVITATE) {
        isUngrounded = TRUE;
    }
    if (fn_801C2F70(battler, TYPE_STEEL) == TRUE) {
        isSteel = TRUE;
    }
    if (fn_8017EBB0(battler) & VOLATILE_CONDITION_MEAN_LOOK || fn_8017EBB0(battler) & VOLATILE_CONDITION_BIND ||
        fn_80181700(battler) & MOVE_EFFECT_INGRAIN) {
        return 1;
    }
    if (shadowTag != NULL) {
        if (arg2 != NULL) {
            *arg2 = shadowTag;
        }
        return 2;
    }
    if (arenaTrap != NULL && !isUngrounded) {
        if (arg2 != NULL) {
            *arg2 = arenaTrap;
        }
        return 2;
    }
    if (magnetPull != NULL && isSteel == TRUE) {
        if (arg2 != NULL) {
            *arg2 = magnetPull;
        }
        return 2;
    }
    return 0;
}

// TODO Callback of fn_801C0228.
// TODO Does not match yet: register allocation
BOOL fn_801C0168(Unk8048DFB8 *battler, u32 battleType, void *arg) {
    Unk801C0168 *search = (Unk801C0168 *)arg;
    u16 move = search->move;
    Unk8048DFB8 *reference = search->battler;
    if (!fn_801C38C0(battler)) {
        return TRUE;
    }
    if (!fn_801C4510(battler, reference) && fn_80181700(battler) & MOVE_EFFECT_IMPRISON &&
        (s8)fn_801C5BFC(fn_801C3AC8(battler), move) >= 0) {
        search->found = TRUE;
        return FALSE;
    }
    return TRUE;
}

// TODO Whether an opponent of a battler imprisons a move.
u32 fn_801C0228(Unk8063F248 *field, Unk8048DFB8 *battler, u32 move) {
    Unk801C0168 arg;
    arg.battler = battler;
    arg.move = move;
    arg.found = FALSE;
    fn_801BFAE0(field, fn_801C0168, &arg, FALSE);
    return arg.found != FALSE;
}

u16 fn_801C0278(Unk8063F248 *field, u32 onlyActive, u32 relation, Unk8048DFB8 *battler, Unk8048DFB8 **battlers) {
    fn_801BF200(battlers);
    return fn_801BF2F0(field, battlers, onlyActive, relation, battler);
}

// TODO Callback of fn_801C03A0.
// TODO Does not match yet: register allocation
BOOL fn_801C02D8(Unk8048DFB8 *battler, u32 battleType, void *arg) {
    Unk801C02D8 *search = (Unk801C02D8 *)arg;
    Unk8048DFA8 *trainer = search->trainer;
    Unk8048DFB8 **battlers = search->battlers;
    if (search->onlyActive == TRUE && !fn_801C38C0(battler)) {
        return TRUE;
    }
    if (!search->own) {
        if (fn_801C133C(trainer, battler, battleType) == TRUE) {
            return TRUE;
        }
    } else {
        if (!fn_801C133C(trainer, battler, battleType)) {
            return TRUE;
        }
    }
    battlers[search->count] = battler;
    search->count++;
    return TRUE;
}

// TODO Lists the battlers on the side of a trainer, or those on the other side, and returns their number.
u16 fn_801C03A0(Unk8063F248 *field, Unk8048DFA8 *trainer, Unk8048DFB8 **battlers, BOOL own, BOOL onlyActive) {
    Unk801C02D8 arg;
    fn_801BF200(battlers);
    arg.trainer = trainer;
    arg.battlers = battlers;
    arg.count = 0;
    arg.own = own;
    arg.onlyActive = onlyActive;
    fn_801BFAE0(field, fn_801C02D8, &arg, FALSE);
    return arg.count;
}

// TODO Calls a function for each trainer.
// TODO Does not match yet: register allocation
void fn_801C0420(Unk8063F248 *field, Unk801C0420 callback, void *arg, u32 arg3) {
    u32 battleType = Unk8063F24C_GetBattleType(lbl_8063F24C);
    u32 trainerCount = (u8)fn_801C083C(NULL);
    u32 i, j;
    for (i = 0; i < 2; i++) {
        Unk8017CDD8 *side = fn_801BF47C(field, i);
        if (side != NULL) {
            for (j = 0; (u16)j < trainerCount; j++) {
                Unk8048DFA8 *trainer = fn_801C0978(side, j);
                if (trainer != NULL) {
                    callback(trainer, battleType, arg);
                }
            }
        }
    }
}

// TODO Callback of fn_801C05F0.
// TODO Does not match yet: register allocation
BOOL fn_801C04E4(Unk8048DFA8 *trainer, u32 battleType, void *arg) {
    Unk801C04E4 *search = (Unk801C04E4 *)arg;
    Unk8048DFA8 *reference = search->trainer;
    Unk8017CE00 **members = search->members;
    u16 partySize;
    u32 i;
    if (!fn_801C0E2C(trainer)) {
        return TRUE;
    }
    if (!search->own) {
        if (fn_801C133C(trainer, reference, battleType) == TRUE) {
            return TRUE;
        }
    } else {
        if (!fn_801C133C(trainer, reference, battleType)) {
            return TRUE;
        }
    }
    partySize = search->partySize;
    for (i = 0; (u16)i < partySize; i++) {
        Unk8017CE00 *member = fn_801C0F38(trainer, i);
        if (member != NULL && (search->onlyAlive != TRUE || fn_801C384C(member))) {
            members[search->count] = member;
            search->count++;
        }
    }
    return TRUE;
}

// TODO Lists the members of the parties on the side of a trainer, or on the other side, and returns their number.
u16 fn_801C05F0(Unk8063F248 *field, Unk8048DFA8 *trainer, Unk8017CE00 **members, BOOL own, BOOL onlyAlive) {
    Unk801C04E4 arg;
    u32 i;
    for (i = 0; i < 24; i++) {
        members[i] = NULL;
    }
    arg.trainer = trainer;
    arg.own = own;
    arg.count = 0;
    arg.members = members;
    arg.partySize = fn_801C0860(NULL);
    arg.onlyAlive = onlyAlive;
    fn_801C0420(field, fn_801C04E4, &arg, 0);
    return arg.count;
}

// TODO Whether a battler that fn_801C03A0 lists has chosen a move, against a target if there is one.
u32 fn_801C06CC(Unk8063F248 *field, Unk8048DFA8 *trainer, BOOL own, BOOL onlyActive, u32 move, Unk8048DFB8 *target) {
    Unk8048DFB8 *battlers[8];
    u16 count = fn_801C03A0(field, trainer, battlers, own, onlyActive);
    u16 i;
    for (i = 0; i < count; i++) {
        if (fn_801C3E94(battlers[i], move, target) == TRUE) {
            return TRUE;
        }
    }
    return FALSE;
}

// TODO Returns one of the battlers that fn_801BF2F0 lists, at random.
Unk8048DFB8 *fn_801C075C(Unk8063F248 *field, u32 onlyActive, u32 relation, Unk8048DFB8 *battler) {
    Unk8048DFB8 *battlers[8];
    u16 count;
    u16 idx;
    fn_801BF200(battlers);
    count = fn_801BF2F0(field, battlers, onlyActive, relation, battler);
    if (count == 0) {
        return NULL;
    }
    idx = randomNumber() % count;
    if (idx >= 8) {
        return NULL;
    }
    if (battlers[idx] == NULL) {
        return NULL;
    }
    return battlers[idx];
}

// TODO Returns the number of trainers on a side.
u32 fn_801C083C(Unk8063F248 *field) {
    if (lbl_8063F24C == NULL) {
        return 0;
    }
    return ((lbl_8063F24C->battleType >> 3) & 1) + 1;
}

// TODO Returns the size of a party.
u8 fn_801C0860(Unk8063F248 *field) {
    if (lbl_8063F24C == NULL) {
        return 0;
    }
    return lbl_8063F24C->_E;
}

// TODO Returns the number of battlers of a trainer.
u32 fn_801C087C(Unk8063F248 *field) {
    if (lbl_8063F24C == NULL) {
        return 0;
    }
    return ((lbl_8063F24C->battleType >> 1) & 1) + 1;
}

// TODO Returns the number of battlers on a side.
u32 fn_801C08A0(Unk8063F248 *field) {
    u32 count;
    if (lbl_8063F24C == NULL) {
        count = 0;
    } else {
        count = ((lbl_8063F24C->battleType >> 1) & 1) + 1;
    }
    return (u8)count;
}

Unk8017CDD8 *fn_801C08C8(Unk8063F248 *field, u16 side) {
    if (field == NULL && (field = lbl_8063F248) == NULL) {
        return NULL;
    }
    if (side >= 2) {
        return NULL;
    }
    return &field->_0000C[side];
}

// TODO Whether a side is in use and the battle is not won.
BOOL fn_801C090C(Unk8017CDD8 *side) {
    if (side == NULL) {
        return FALSE;
    }
    if (BattleSystem_GetResultMask(fn_803AC828()) == BATTLE_RESULT_WIN) {
        return FALSE;
    }
    return fn_801C0A64(side) != 0;
}

// TODO Returns a trainer of a side, or NULL if fn_801C0E2C refuses it.
Unk8048DFA8 *fn_801C0978(Unk8017CDD8 *side, u16 trainer) {
    Unk8048DFA8 *result = fn_801C0A7C(side, trainer);
    if (fn_801C0E2C(result) == FALSE) {
        return NULL;
    }
    return result;
}

u16 fn_801C09BC(Unk8017CDD8 *side, u32 trainerCount, u32 partySize, u32 battlerCount) {
    Unk8048DFA8 *trainer;
    u16 i;
    u16 count = 0;
    for (i = 0; i < trainerCount; i++) {
        trainer = fn_801C0A7C(side, i);
        if (fn_801C0E2C(trainer)) {
            count += fn_801C15A8(trainer, partySize, battlerCount);
        }
    }
    return count;
}

u32 fn_801C0A4C(Unk8017CDD8 *side, u32 sideConditionsMask) {
    return (side->sideConditionsMask & sideConditionsMask) != 0;
}

u16 fn_801C0A64(Unk8017CDD8 *side) {
    if (side == NULL) {
        return 0;
    }
    return side->_0000;
}

Unk8048DFA8 *fn_801C0A7C(Unk8017CDD8 *side, u16 trainer) {
    if (side == NULL) {
        return NULL;
    }
    if (trainer >= 2) {
        return NULL;
    }
    return &side->_000C[trainer];
}

// TODO Returns a side, a trainer or a battler from its relation (enum Unk801C0AAC) to an object, which is a trainer, a
// battler or a member of a party.
// TODO Does not match yet: the search of the slots should stay a loop
void *fn_801C0AAC(u32 kind, void *object) {
    Unk8048DFA8 *trainer = NULL;
    Unk8017CDD8 *ownSide = NULL;
    Unk8017CDD8 *otherSide = NULL;
    u8 battler = 0;
    u32 i, j;

    for (i = 0; i < 4; i++) {
        if (object == lbl_8048DFA8[(u8)i]) {
            trainer = (Unk8048DFA8 *)object;
            battler = i;
        }
        if (object == Unk8048DFA8_GetBattler(lbl_8048DFA8[(u8)i], 0)) {
            battler = i & 3;
            trainer = lbl_8048DFA8[(u8)i];
        }
        if (object == Unk8048DFA8_GetBattler(lbl_8048DFA8[(u8)i], 1)) {
            trainer = lbl_8048DFA8[(u8)i];
            battler = (i + 2) & 3;
        }
        for (j = 0; j < MAX_PARTY_SIZE; j++) {
            if (object == Unk8048DFA8_GetMember(lbl_8048DFA8[(u8)i], j)) {
                battler = i;
                trainer = lbl_8048DFA8[(u8)i];
            }
        }
    }
    for (i = 0; i < 2; i++) {
        Unk8017CDD8 *side = Unk8063F248_GetSide(lbl_8063F248, i);
        if (Unk8017CDD8_GetTrainer(side, 0) == trainer || Unk8017CDD8_GetTrainer(side, 1) == trainer) {
            ownSide = side;
            otherSide = Unk8063F248_GetSide(lbl_8063F248, i ^ 1);
            break;
        }
    }
    switch (kind) {
        case UNK_801C0AAC_OWN_TRAINER:               return trainer;
        case UNK_801C0AAC_PARTNER_TRAINER:           return lbl_8048DFA8[battler ^ 2];
        case UNK_801C0AAC_FIRST_TRAINER:             return lbl_8048DFA8[0];
        case UNK_801C0AAC_OWN_SIDE_FIRST_BATTLER:    return lbl_8048DFB8[battler & 1];
        case UNK_801C0AAC_OWN_SIDE_SECOND_BATTLER:   return lbl_8048DFB8[battler | 2];
        case UNK_801C0AAC_PARTNER_BATTLER:           return lbl_8048DFB8[battler ^ 2];
        case UNK_801C0AAC_OTHER_SIDE_FIRST_BATTLER:  return lbl_8048DFB8[(battler ^ 1) & 1];
        case UNK_801C0AAC_OTHER_SIDE_SECOND_BATTLER: return lbl_8048DFB8[(battler ^ 1) | 2];
        case UNK_801C0AAC_OWN_SIDE:                  return ownSide;
        case UNK_801C0AAC_OTHER_SIDE:                return otherSide;
        case UNK_801C0AAC_FIRST_SIDE:                return Unk8063F248_GetSide(lbl_8063F248, 0);
    }
    return NULL;
}

// TODO fn_801C0AAC for the first side.
void *fn_801C0DD0(u32 kind, u32 battleType) {
    void *side = fn_801C0AAC(UNK_801C0AAC_FIRST_SIDE, NULL);
    void *result;
    if (side == NULL) {
        return NULL;
    }
    result = fn_801C0AAC(kind, side);
    if (result == NULL) {
        return NULL;
    }
    return result;
}

// TODO Whether a trainer is in use and the battle is not won.
BOOL fn_801C0E2C(Unk8048DFA8 *trainer) {
    if (trainer == NULL) {
        return FALSE;
    }
    if (BattleSystem_GetResultMask(fn_803AC828()) == BATTLE_RESULT_WIN) {
        return FALSE;
    }
    return fn_801C1B9C(trainer) != 0;
}

// TODO Returns the member of a party that points to a Pokemon.
Unk8017CE00 *fn_801C0E98(Unk8048DFA8 *trainer, Unk8017DB9C *mon) {
    u32 i;
    for (i = 0; i < MAX_PARTY_SIZE; i++) {
        Unk8017CE00 *member = fn_801C1BC0(trainer, i);
        if (fn_801C3620(member)) {
            Unk8017DB9C *other = Unk8017CE00_Get000(member);
            if (other != NULL && mon == other) {
                return member;
            }
        }
    }
    return NULL;
}

// TODO Returns a member of a party, or NULL if fn_801C3620 refuses it.
Unk8017CE00 *fn_801C0F38(Unk8048DFA8 *trainer, u16 partySlot) {
    Unk8017CE00 *member = fn_801C1BC0(trainer, partySlot);
    if (fn_801C3620(member) == FALSE) {
        return NULL;
    }
    return member;
}

// TODO Returns a battler of a trainer, or NULL if fn_801C37C4 refuses it.
Unk8048DFB8 *fn_801C0F7C(Unk8048DFA8 *trainer, u16 battler) {
    Unk8048DFB8 *result = fn_801C1C00(trainer, battler);
    if (fn_801C37C4(result) == FALSE) {
        return NULL;
    }
    return result;
}

// TODO Returns the battler that a member of a party is.
Unk8048DFB8 *fn_801C0FC0(Unk8048DFA8 *trainer, Unk8017CE00 *member) {
    u32 i;
    if (trainer == NULL) {
        return NULL;
    }
    if (member == NULL) {
        return NULL;
    }
    for (i = 0; i < 2; i++) {
        Unk8048DFB8 *battler = fn_801C0F7C(trainer, i);
        if (battler != NULL && fn_801C3FD4(member, battler) == TRUE) {
            return battler;
        }
    }
    return NULL;
}

// TODO Whether a member of a party can be sent out (enum Unk801C106C).
u8 fn_801C106C(Unk8048DFA8 *trainer, Unk8017CE00 *member) {
    BattleSystem *battleSys = fn_803AC828();
    u32 i;
    if (!fn_801C384C(member)) {
        return UNK_801C106C_UNAVAILABLE;
    }
    if (fn_801C0FC0(trainer, member) != NULL) {
        return UNK_801C106C_IN_BATTLE;
    }
    for (i = 0; i < 4; i++) {
        if ((u8)i != 0 && (u8)i != 2 && fn_803C93C4(battleSys, i, 0) == 3) {
            u8 slot = fn_803C93C4(battleSys, i, 2);
            u8 partySlot = fn_8017E9DC(member);
            if (slot == fn_803C91C0((u8)i, partySlot)) {
                return UNK_801C106C_UNAVAILABLE;
            }
        }
    }
    return UNK_801C106C_AVAILABLE;
}

// TODO Returns the first member of a party that can be sent out from a slot on, and moves the slot to it.
Unk8017CE00 *fn_801C116C(Unk8048DFA8 *trainer, u16 *partySlot) {
    Unk8017CE00 *member;
    if (trainer == NULL) {
        return NULL;
    }
    if (partySlot == NULL) {
        return NULL;
    }
    while (*partySlot < MAX_PARTY_SIZE) {
        member = fn_801C1BC0(trainer, *partySlot);
        if (fn_801C106C(trainer, member) == UNK_801C106C_AVAILABLE) {
            break;
        }
        (*partySlot)++;
    }
    if (*partySlot >= MAX_PARTY_SIZE) {
        return NULL;
    }
    return member;
}

// TODO Lists the members of a party that can be sent out, and returns their number.
// TODO Does not match yet: the zero should not be shared
u16 fn_801C121C(Unk8048DFA8 *trainer, Unk8017CE00 **members) {
    u16 count = 0;
    u16 partySlot;
    members[0] = NULL;
    members[1] = NULL;
    members[2] = NULL;
    members[3] = NULL;
    members[4] = NULL;
    members[5] = NULL;
    partySlot = 0;
    for (;;) {
        Unk8017CE00 *member = fn_801C116C(trainer, &partySlot);
        if (member == NULL) {
            break;
        }
        members[count++] = member;
        partySlot++;
    }
    return count;
}

// TODO Returns a battler that can still choose what it does this turn.
Unk8048DFB8 *fn_801C12B0(Unk8048DFA8 *trainer, u16 battler) {
    Unk8048DFB8 *result = fn_801C0F7C(trainer, battler);
    u8 battlerIdx;
    if (result == NULL) {
        return NULL;
    }
    if (fn_801C38C0(result) == FALSE) {
        return NULL;
    }
    battlerIdx = fn_8017E954(result);
    if (fn_803C93C4(fn_803AC828(), battlerIdx, 0) != 0xFF) {
        return NULL;
    }
    return result;
}

// TODO Whether an object belongs to the side of a trainer. The object is a trainer, a battler, a member of a party or
// its Pokemon.
// TODO Does not match yet: the loops over the slots should not be unrolled
u32 fn_801C133C(Unk8048DFA8 *trainer, void *object, u32 battleType) {
    Unk8048DFA8 *partner;
    u8 partnerIdx;
    u32 i;
    if (trainer == NULL) {
        return FALSE;
    }
    if (object == NULL) {
        return FALSE;
    }
    if (fn_801C0AAC(UNK_801C0AAC_OWN_SIDE, trainer) == fn_801C0AAC(UNK_801C0AAC_OWN_SIDE, object)) {
        return TRUE;
    }
    partnerIdx = fn_8017EA58(fn_8017E9A0(trainer));
    if (trainer == object) {
        return TRUE;
    }
    partner = lbl_8048DFA8[partnerIdx];
    for (i = 0; i < MAX_PARTY_SIZE; i++) {
        if (Unk8048DFA8_GetMon(trainer, i) == object) {
            return TRUE;
        }
        if (Unk8048DFA8_GetMember(trainer, i) == object) {
            return TRUE;
        }
        if (Unk8048DFA8_GetMon(partner, i) == object) {
            return TRUE;
        }
        if (Unk8048DFA8_GetMember(partner, i) == object) {
            return TRUE;
        }
    }
    partner = lbl_8048DFA8[partnerIdx];
    for (i = 0; i < 2; i++) {
        if (Unk8048DFA8_GetBattler(trainer, i) == object) {
            return TRUE;
        }
        if (Unk8048DFA8_GetBattler(partner, i) == object) {
            return TRUE;
        }
    }
    return FALSE;
}

// TODO Counts the members of a party that can fight once battlerCount of them are in battle.
u16 fn_801C15A8(Unk8048DFA8 *trainer, u32 partySize, u32 battlerCount) {
    u32 i;
    u16 available;
    u16 inBattle;
    if (trainer == NULL) {
        return 0;
    }
    available = 0;
    inBattle = 0;
    for (i = 0; (u16)i < partySize; i++) {
        Unk8017CE00 *member = fn_801C0F38(trainer, i);
        if (member != NULL) {
            u8 state = fn_801C106C(trainer, member);
            if (state != UNK_801C106C_UNAVAILABLE) {
                if (state == UNK_801C106C_IN_BATTLE) {
                    inBattle++;
                }
                if (state != UNK_801C106C_IN_BATTLE) {
                    available++;
                }
            }
        }
    }
    for (;;) {
        if (inBattle >= battlerCount || available < 1) {
            break;
        }
        available--;
        inBattle++;
    }
    return available;
}

u8 fn_801C1688(u32 arg0, u32 arg1) {
    return lbl_8063CE34._7c.fn_80399C58(arg0, arg1);
}

u32 fn_801C16A0() {
    s32 options = lbl_8048CD90.options;
    if (!Unk8048CD90_IsEnabled(&lbl_8048CD90)) {
        return 1;
    }
    return options & 1;
}

u32 fn_801C16C4() {
    s32 options = lbl_8048CD90.options;
    if (!Unk8048CD90_IsEnabled(&lbl_8048CD90)) {
        return 0;
    }
    return (options >> 1) & 1;
}

u32 fn_801C16E8() {
    s32 options = lbl_8048CD90.options;
    if (!Unk8048CD90_IsEnabled(&lbl_8048CD90)) {
        return 1;
    }
    return (options >> 2) & 1;
}

u32 fn_801C170C() {
    s32 options = lbl_8048CD90.options;
    if (!Unk8048CD90_IsEnabled(&lbl_8048CD90)) {
        return 0;
    }
    return (options >> 3) & 1;
}

u32 fn_801C1730() {
    s32 options = lbl_8048CD90.options;
    if (!Unk8048CD90_IsEnabled(&lbl_8048CD90)) {
        return 0;
    }
    return (options >> 4) & 1;
}

u32 fn_801C1754() {
    s32 options = lbl_8048CD90.options;
    if (!Unk8048CD90_IsEnabled(&lbl_8048CD90)) {
        return 0;
    }
    return (options >> 5) & 1;
}

u32 fn_801C1778() {
    s32 options = lbl_8048CD90.options;
    if (!Unk8048CD90_IsEnabled(&lbl_8048CD90)) {
        return 0;
    }
    return (options >> 6) & 1;
}

u32 fn_801C179C() {
    s32 options = lbl_8048CD90.options;
    if (!Unk8048CD90_IsEnabled(&lbl_8048CD90)) {
        return 0;
    }
    return (options >> 7) & 1;
}

u32 fn_801C17C0() {
    s32 options = lbl_8048CD90.options;
    if (!Unk8048CD90_IsEnabled(&lbl_8048CD90)) {
        return 1;
    }
    return (options >> 8) & 1;
}

u32 fn_801C17E4() {
    s32 options = lbl_8048CD90.options;
    if (!Unk8048CD90_IsEnabled(&lbl_8048CD90)) {
        return 1;
    }
    return (options >> 9) & 1;
}

u32 fn_801C1808() {
    s32 options = lbl_8048CD90.options;
    if (!Unk8048CD90_IsEnabled(&lbl_8048CD90)) {
        return 0;
    }
    return (options >> 10) & 1;
}

u32 fn_801C182C() {
    s32 options = lbl_8048CD90.options;
    if (!Unk8048CD90_IsEnabled(&lbl_8048CD90)) {
        return 0;
    }
    return (options >> 11) & 1;
}

u32 fn_801C1850() {
    s32 options = lbl_8048CD90.options;
    if (!Unk8048CD90_IsEnabled(&lbl_8048CD90)) {
        return 0;
    }
    return (options >> 12) & 1;
}

u32 fn_801C1874() {
    s32 options = lbl_8048CD90.options;
    if (!Unk8048CD90_IsEnabled(&lbl_8048CD90)) {
        return 0;
    }
    return (options >> 13) & 1;
}

u32 fn_801C1898() {
    s32 options = lbl_8048CD90.options;
    if (!Unk8048CD90_IsEnabled(&lbl_8048CD90)) {
        return 0;
    }
    return (options >> 14) & 1;
}

u8 fn_801C18BC() {
    if (!Unk8048CD90_IsEnabled(&lbl_8048CD90)) {
        return 12;
    }
    return lbl_8048CD90._04_3_0;
}

u8 fn_801C18E4() {
    if (!Unk8048CD90_IsEnabled(&lbl_8048CD90)) {
        return 0;
    }
    return lbl_8048CD90._05_3_0;
}

u8 fn_801C190C() {
    if (!Unk8048CD90_IsEnabled(&lbl_8048CD90)) {
        return 12;
    }
    return lbl_8048CD90._06_3_0;
}

u8 fn_801C1934() {
    if (!Unk8048CD90_IsEnabled(&lbl_8048CD90)) {
        return 12;
    }
    return lbl_8048CD90._07_3_0;
}

u8 fn_801C195C() {
    if (!Unk8048CD90_IsEnabled(&lbl_8048CD90)) {
        return 12;
    }
    return lbl_8048CD90._08_3_0;
}

u8 fn_801C1984() {
    if (!Unk8048CD90_IsEnabled(&lbl_8048CD90)) {
        return 12;
    }
    return lbl_8048CD90._0A_3_0;
}

u8 fn_801C19AC() {
    if (!Unk8048CD90_IsEnabled(&lbl_8048CD90)) {
        return 0;
    }
    return lbl_8048CD90._0A_7_4;
}

u8 fn_801C19D4() {
    if (!Unk8048CD90_IsEnabled(&lbl_8048CD90)) {
        return 12;
    }
    return lbl_8048CD90._0C;
}

u8 fn_801C19F8() {
    if (!Unk8048CD90_IsEnabled(&lbl_8048CD90)) {
        return 0;
    }
    return lbl_8048CD90._0D;
}

u8 fn_801C1A1C() {
    if (!Unk8048CD90_IsEnabled(&lbl_8048CD90)) {
        return 0;
    }
    return lbl_8048CD90._0E;
}

u8 fn_801C1A40() {
    if (!Unk8048CD90_IsEnabled(&lbl_8048CD90)) {
        return 0;
    }
    return lbl_8048CD90._0F;
}

u8 fn_801C1A64() {
    if (!Unk8048CD90_IsEnabled(&lbl_8048CD90)) {
        return 0;
    }
    return lbl_8048CD90._10;
}

u8 fn_801C1A88() {
    if (!Unk8048CD90_IsEnabled(&lbl_8048CD90)) {
        return 0;
    }
    return lbl_8048CD90._11;
}

u8 fn_801C1AAC() {
    if (!Unk8048CD90_IsEnabled(&lbl_8048CD90)) {
        return 0;
    }
    return lbl_8048CD90._12;
}

u8 fn_801C1AD0(u32 arg0) {
    if (!Unk8048CD90_IsEnabled(&lbl_8048CD90)) {
        return 0;
    }
    return lbl_8048CD90._14[arg0];
}

u8 fn_801C1AF8(u32 arg0) {
    if (!Unk8048CD90_IsEnabled(&lbl_8048CD90)) {
        return 0;
    }
    return lbl_8048CD90._16[arg0];
}

u8 fn_801C1B20(u8 arg0) {
    if (!Unk8048CD90_IsEnabled(&lbl_8048CD90)) {
        return 0;
    }
    return lbl_8048CD90._18[arg0];
}

u8 fn_801C1B50(u32 arg0) {
    if (!Unk8048CD90_IsEnabled(&lbl_8048CD90)) {
        return 0;
    }
    return lbl_8048CD90._1C[arg0];
}

u8 fn_801C1B78() {
    if (!Unk8048CD90_IsEnabled(&lbl_8048CD90)) {
        return 0;
    }
    return lbl_8048CD90._1E;
}

u16 fn_801C1B9C(Unk8048DFA8 *trainer) {
    if (trainer == NULL) {
        return 0;
    }
    return Unk8048DFA8_Get0000(trainer);
}

Unk8017CE00 *fn_801C1BC0(Unk8048DFA8 *trainer, u16 partySlot) {
    if (trainer == NULL) {
        return NULL;
    }
    if (partySlot >= MAX_PARTY_SIZE) {
        return NULL;
    }
    return Unk8048DFA8_GetMember(trainer, partySlot);
}

Unk8048DFB8 *fn_801C1C00(Unk8048DFA8 *trainer, u16 battler) {
    if (trainer == NULL) {
        return NULL;
    }
    if (battler >= 2) {
        return NULL;
    }
    return Unk8048DFA8_GetBattler(trainer, battler);
}

// TODO Returns a move that a battler was seen to use.
u16 fn_801C1C40(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u8 moveSlot) {
    u32 idx;
    u8 trainerIdx;
    u8 partySlot;
    if (trainer == NULL) {
        return 0;
    }
    if (moveSlot >= LEARNED_MOVES_MAX) {
        return 0;
    }
    idx = fn_8017E954(battler);
    trainerIdx = fn_8017E9A0((Unk8048DFA8 *)fn_801C0AAC(UNK_801C0AAC_OWN_TRAINER, lbl_8048DFB8[idx]));
    partySlot = fn_8017E9DC(fn_8017F05C(lbl_8048DFB8[idx]));
    partySlot = fn_803C91C0(trainerIdx, partySlot);
    return fn_803C940C(fn_803AC828(), 0, trainerIdx, partySlot)->_04[(u8)moveSlot];
}

u16 fn_801C1D10(Unk8048DFA8 *trainer, Unk8017CE00 *member, u8 arg2) {
    u8 idx;
    u8 trainerIdx;
    u8 partySlot;
    if (trainer == NULL) {
        return 0;
    }
    trainerIdx = fn_8017EA60(member);
    partySlot = fn_8017E9DC(member);
    idx = fn_803C922C(trainerIdx, partySlot);
    if (idx == 0xFF) {
        return 0;
    }
    trainerIdx = fn_8017E9A0((Unk8048DFA8 *)fn_801C0AAC(UNK_801C0AAC_OWN_TRAINER, lbl_8048DFB8[idx]));
    partySlot = fn_8017E9DC(fn_8017F05C(lbl_8048DFB8[idx]));
    partySlot = fn_803C91C0(trainerIdx, partySlot);
    return fn_803C940C(fn_803AC828(), 0, trainerIdx, partySlot)->_0C[(u8)arg2];
}

u8 fn_801C1E04(Unk8048DFA8 *trainer, Unk8048DFB8 *battler) {
    u32 idx;
    u8 trainerIdx;
    u8 partySlot;
    if (trainer == NULL) {
        return 0;
    }
    idx = fn_8017E954(battler);
    trainerIdx = fn_8017E9A0((Unk8048DFA8 *)fn_801C0AAC(UNK_801C0AAC_OWN_TRAINER, lbl_8048DFB8[idx]));
    partySlot = fn_8017E9DC(fn_8017F05C(lbl_8048DFB8[idx]));
    partySlot = fn_803C91C0(trainerIdx, partySlot);
    return fn_803C940C(fn_803AC828(), 0, trainerIdx, partySlot)->_44;
}

u16 fn_801C1EB0(Unk8048DFA8 *trainer, Unk8017CE00 *member) {
    u8 idx;
    u8 trainerIdx;
    u8 partySlot;
    if (trainer == NULL) {
        return 0;
    }
    trainerIdx = fn_8017EA60(member);
    partySlot = fn_8017E9DC(member);
    idx = fn_803C922C(trainerIdx, partySlot);
    if (idx == 0xFF) {
        return 0;
    }
    trainerIdx = fn_8017E9A0((Unk8048DFA8 *)fn_801C0AAC(UNK_801C0AAC_OWN_TRAINER, lbl_8048DFB8[idx]));
    partySlot = fn_8017E9DC(fn_8017F05C(lbl_8048DFB8[idx]));
    partySlot = fn_803C91C0(trainerIdx, partySlot);
    return fn_803C940C(fn_803AC828(), 0, trainerIdx, partySlot)->_46;
}

void fn_801C1F90(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u8 arg2) {
    u32 idx;
    u8 trainerIdx;
    u8 partySlot;
    if (trainer == NULL) {
        return;
    }
    idx = fn_8017E954(battler);
    trainerIdx = fn_8017E9A0((Unk8048DFA8 *)fn_801C0AAC(UNK_801C0AAC_OWN_TRAINER, lbl_8048DFB8[idx]));
    partySlot = fn_8017E9DC(fn_8017F05C(lbl_8048DFB8[idx]));
    partySlot = fn_803C91C0(trainerIdx, partySlot);
    fn_803C940C(fn_803AC828(), 0, trainerIdx, partySlot)->_44 = arg2;
}

void fn_801C2040(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u16 ability) {
    u32 idx;
    u8 trainerIdx;
    u8 partySlot;
    if (trainer == NULL) {
        return;
    }
    idx = fn_8017E954(battler);
    trainerIdx = fn_8017E9A0((Unk8048DFA8 *)fn_801C0AAC(UNK_801C0AAC_OWN_TRAINER, lbl_8048DFB8[idx]));
    partySlot = fn_8017E9DC(fn_8017F05C(lbl_8048DFB8[idx]));
    partySlot = fn_803C91C0(trainerIdx, partySlot);
    fn_803C940C(fn_803AC828(), 0, trainerIdx, partySlot)->_46 = ability;
}

// TODO Returns the number of battlers on a side.
u8 fn_801C20F0() {
    if (Unk8063F24C_GetBattleType(lbl_8063F24C) & BATTLE_TYPE_DOUBLES) {
        return 2;
    }
    return 1;
}

// TODO Returns the target of a move from its range. chooser picks it when the move takes one opponent; without it, the
// target is random. Lightning Rod and Storm Drain draw the move to them if checkAbilities is set. range replaces the
// range of the move, unless it is negative.
// TODO Does not match yet: moveRange is narrowed again before the switch
Unk8048DFB8 *fn_801C2120(
    Unk8048DFB8 *attacker, u32 move, u32 battleType, Unk801C2120 chooser, u32 arg4, u32 checkAbilities, s8 range) {
    Unk8048DFB8 *target = NULL;
    u32 moveRange = range < 0 ? fn_801C66AC(move) : (u8)range;
    u32 moveType;
    u16 opponentCount, lightningRodCount, stormDrainCount;

    if (move == MOVE_CURSE && !fn_801C2F70(attacker, TYPE_GHOST)) {
        moveRange = RANGE_USER;
    }
    moveType = fn_801C6664(move);
    opponentCount = fn_801BFF68(NULL, UNK_801BFC48_ALL_BUT_SELF, attacker, TRUE);
    lightningRodCount = fn_801BFC48(NULL, ABILITY_LIGHTNING_ROD, UNK_801BFC48_OTHER_SIDE, attacker);
    stormDrainCount = fn_801BFC48(NULL, ABILITY_STORM_DRAIN, UNK_801BFC48_OTHER_SIDE, attacker);
    switch (moveRange) {
        case RANGE_SINGLE_TARGET:
            if (opponentCount >= 2) {
                if (arg4 == TRUE) {
                    if (chooser != NULL) {
                        target = chooser(attacker, move, battleType);
                    } else {
                        target = fn_801C075C(NULL, TRUE, UNK_801BF2F0_OTHER_SIDE, attacker);
                    }
                }
                if (checkAbilities == TRUE) {
                    u16 ability = fn_801C2E3C(target);
                    if (ability != ABILITY_LIGHTNING_ROD && moveType == TYPE_ELECTRIC && lightningRodCount != 0) {
                        target = fn_801BFDDC(NULL, ABILITY_LIGHTNING_ROD, TRUE, UNK_801BFC48_OTHER_SIDE, attacker);
                    } else if (ability != ABILITY_STORM_DRAIN && moveType == TYPE_WATER && stormDrainCount != 0) {
                        target = fn_801BFDDC(NULL, ABILITY_STORM_DRAIN, TRUE, UNK_801BFC48_OTHER_SIDE, attacker);
                    }
                }
            } else if (arg4 == TRUE) {
                target = fn_801C075C(NULL, TRUE, UNK_801BF2F0_ALL_BUT_SELF, attacker);
            }
            break;
        case RANGE_SINGLE_TARGET_SPECIAL:
        case RANGE_ADJACENT_OPPONENTS:
        case RANGE_ALL_ADJACENT:
        case RANGE_FIELD:
        case RANGE_OPPONENT_SIDE:
            if (arg4 == TRUE) {
                target = (Unk8048DFB8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE_FIRST_BATTLER, attacker);
                if (!fn_801C38C0(target)) {
                    target = (Unk8048DFB8 *)fn_801C0AAC(UNK_801C0AAC_PARTNER_BATTLER, target);
                }
            }
            break;
        case RANGE_RANDOM_OPPONENT:
            if (arg4 == TRUE) {
                target = fn_801C075C(NULL, TRUE, UNK_801BF2F0_OTHER_SIDE, attacker);
            }
            break;
        case RANGE_USER:
        case RANGE_USER_SIDE:
            if (arg4 == TRUE) {
                target = attacker;
            }
            break;
        case RANGE_USER_OR_ALLY:
            if (arg4 == TRUE && Unk8048DFB8_Get84C(attacker) != 0x40) {
                target = fn_801C075C(NULL, TRUE, UNK_801BF2F0_SAME_SIDE, attacker);
            }
            break;
    }
    return target;
}

// TODO Whether the weather makes a move always hit.
u32 fn_801C2418(u32 move) {
    u16 effect = fn_801C6728(move);
    if (fn_801BF4C0(NULL, TRUE) == BATTLE_WEATHER_RAINING && effect == BATTLE_EFFECT_THUNDER) {
        return 1;
    }
    return 0;
}

// TODO Whether a move never misses.
u32 fn_801C2474(u32 move) {
    u16 effect = fn_801C6728(move);
    if (effect == BATTLE_EFFECT_BYPASS_ACCURACY || effect == BATTLE_EFFECT_PRIORITY_NEG_1_BYPASS_ACCURACY) {
        return 1;
    }
    return 0;
}

// TODO Estimates the damage of a move from the base stats of two species. fn_8019E6EC adds it up for a whole party.
// TODO Does not match yet: the order of two instructions and one branch
s32 fn_801C24B4(u32 move, u16 species, u16 level, u16 defenderSpecies, u8 defenderLevel) {
    s32 defense;
    s32 damage = lbl_8063CE34.speciesData.fn_803918C0(species);
    damage *= (u16)fn_801C66F4(move);
    damage *= level * 2 / 5 + 2;
    defense = lbl_8063CE34.speciesData.fn_803918F4(defenderSpecies);
    if (defense == 0) {
        defense = 1;
    }
    damage /= defense;
    return damage / 50 + 2;
}

s32 fn_801C297C(Unk8048DFA8 *trainer,
                u32 move,
                Unk8048DFB8 *attacker,
                Unk8017CE00 *member,
                BOOL critical,
                Unk801C256C callback,
                u32 arg6) {
    return 0;
}

s32 fn_801C2984(Unk8048DFB8 *attacker, Unk8017CE00 *member, Unk8017CDD8 *side, u32 move, u16 power, u8 type) {
    return 0;
}

s32 fn_801C298C(Unk8048DFB8 *attacker, Unk8048DFB8 *defender, Unk8017CDD8 *side, u32 move, u16 power, u8 type) {
    return 0;
}

// TODO Returns the stages that a code of fn_80185D28 and fn_801A16AC stands for.
s8 fn_801C2994(u32 arg0) {
    switch (arg0) {
        case 0x10: return 1;
        case 0x20: return 2;
        case 0x90: return -1;
        case 0xA0: return -2;
    }
    return 0;
}

// TODO Lists the types of the moves of a battler that it does not have itself, and returns their number.
// TODO Does not match yet: one selection should have no branch
u32 fn_801C29EC(Unk8048DFB8 *battler, s32 *types) {
    Unk8017DB9C *mon = fn_801C3AC8(battler);
    u32 count = 0;
    u32 i;
    types[0] = -1;
    types[1] = -1;
    types[2] = -1;
    types[3] = -1;
    for (i = 0; i < LEARNED_MOVES_MAX; i++) {
        if (fn_801C5B50(mon, (u8)i) == TRUE) {
            u16 move = Unk8017DB9C_GetMove(mon, (u8)i);
            if (move != MOVE_STRUGGLE) {
                u8 moveType = fn_801C6664(move);
                if (moveType == TYPE_MYSTERY) {
                    moveType = fn_801C2F70(battler, TYPE_GHOST) == TRUE ? TYPE_NORMAL : TYPE_GHOST;
                }
                if (!fn_801C2F70(battler, moveType)) {
                    types[(u8)count] = (u8)moveType;
                    count++;
                }
            }
        }
    }
    return count;
}

BOOL fn_801C2CDC(u32 move) {
    u16 effect = fn_801C6728(move);
    if (effect == BATTLE_EFFECT_CHARGE_TURN_DEF_UP || effect == BATTLE_EFFECT_CHARGE_TURN_HIGH_CRIT ||
        effect == BATTLE_EFFECT_CHARGE_TURN_HIGH_CRIT_FLINCH || effect == BATTLE_EFFECT_SKIP_CHARGE_TURN_IN_SUN ||
        effect == BATTLE_EFFECT_FLY || effect == BATTLE_EFFECT_BIDE) {
        return TRUE;
    }
    return FALSE;
}

// TODO Whether Assist can not call a move.
BOOL fn_801C2D3C(u16 move) {
    if (move == 0 || move == UNK_8019BEC4_NO_MOVE || move == MOVE_SLEEP_TALK || move == MOVE_ASSIST ||
        move == MOVE_METRONOME || move == MOVE_MIRROR_MOVE) {
        return TRUE;
    }
    return FALSE;
}

// TODO Whether Sketch fails on a move.
BOOL fn_801C2D80(u32 move) {
    if (move == MOVE_STRUGGLE || move == MOVE_SKETCH || move == 0xFFFF || move == 0 || move == UNK_8019BEC4_NO_MOVE) {
        return TRUE;
    }
    return FALSE;
}

// TODO Whether Encore fails on a move.
BOOL fn_801C2DB8(u32 move) {
    if (move == MOVE_STRUGGLE || move == MOVE_ENCORE || move == MOVE_MIRROR_MOVE || move == 0xFFFF) {
        return TRUE;
    }
    return FALSE;
}

BOOL fn_801C2DE8(u16 item) {
    if (lbl_8063CE34.itemData.fn_803900EC(item) == 0) {
        return FALSE;
    }
    return item < 464;
}

// TODO Returns the ability of a battler, or 0 if Gastro Acid suppresses it or if gravity or Ingrain cancel Levitate.
u16 fn_801C2E3C(Unk8048DFB8 *battler) {
    u16 ability = fn_80182988(battler);
    BattleContext *battleCtx = BattleSystem_GetBattleContext(fn_803AC828());
    if (BattleMon_Get(battleCtx, fn_8017E954(battler), BATTLEMON_MOVE_EFFECTS_MASK, NULL) &
            MOVE_EFFECT_ABILITY_SUPPRESSED &&
        ability != ABILITY_MULTITYPE) {
        return ABILITY_NONE;
    }
    if (fn_8018E388(lbl_8063F248) & FIELD_CONDITION_GRAVITY && ability == ABILITY_LEVITATE) {
        return ABILITY_NONE;
    }
    if (BattleMon_Get(battleCtx, fn_8017E954(battler), BATTLEMON_MOVE_EFFECTS_MASK, NULL) & MOVE_EFFECT_INGRAIN &&
        ability == ABILITY_LEVITATE) {
        return ABILITY_NONE;
    }
    return ability;
}

void fn_801C2F30(Unk8048DFB8 *battler, u8 ability) {
    if (battler != NULL) {
        battler->ability = ability;
    }
}

u8 fn_801C2F40(Unk8048DFB8 *battler, u32 typeIdx) {
    if (battler == NULL) {
        return 0;
    }
    return (&battler->type1)[typeIdx];
}

void fn_801C2F5C(Unk8048DFB8 *battler, u8 typeIdx, u8 type) {
    if (battler != NULL) {
        (&battler->type1)[typeIdx] = type;
    }
}

// TODO Whether a battler has a type.
u32 fn_801C2F70(Unk8048DFB8 *battler, u8 type) {
    if (type == fn_801C2F40(battler, 0) || type == fn_801C2F40(battler, 1)) {
        return TRUE;
    }
    return FALSE;
}

void fn_801C3104(Unk8048DFB8 *battler) {
    if (battler != NULL) {
        battler->_86C = 0;
    }
    if (battler != NULL) {
        battler->_86E = 0;
    }
    if (battler != NULL) {
        battler->_870 = 0;
    }
    if (battler != NULL) {
        battler->_872 = 0;
    }
    if (battler != NULL) {
        battler->_874 = 0;
    }
    if (battler != NULL) {
        battler->_875 = 0;
    }
    if (battler != NULL) {
        battler->_876 = 0;
    }
    if (battler != NULL) {
        battler->_877 = 0;
    }
    if (battler != NULL) {
        battler->_878 = 0;
    }
    if (battler != NULL) {
        battler->_879 = 0;
    }
    if (battler != NULL) {
        battler->_87A = 0;
    }
    if (battler != NULL) {
        battler->_87B = 0;
    }
    if (battler != NULL) {
        battler->_87C = 0;
    }
    if (battler != NULL) {
        battler->_87D = 0;
    }
    if (battler != NULL) {
        battler->_87E = 0;
    }
    if (battler != NULL) {
        battler->_87F = 0;
    }
    if (battler != NULL) {
        battler->_880 = 0;
    }
}

void fn_801C3218(Unk8048DFB8 *battler) {
    if (battler != NULL) {
        battler->_881 = 0;
    }
    if (battler != NULL) {
        battler->_882 = 0;
    }
    if (battler != NULL) {
        battler->_883 = 0;
    }
    if (battler != NULL) {
        battler->_884 = 0;
    }
    if (battler != NULL) {
        battler->_885 = 0;
    }
    if (battler != NULL) {
        battler->_886 = 0;
    }
    if (battler != NULL) {
        battler->_887 = 0;
    }
    if (battler != NULL) {
        battler->_888 = 0;
    }
    if (battler != NULL) {
        battler->_88C = 0;
    }
    if (battler != NULL) {
        battler->_890 = 0;
    }
    if (battler != NULL) {
        battler->_892 = 0;
    }
    if (battler != NULL) {
        battler->_894 = 0;
    }
    if (battler != NULL) {
        battler->_896 = 0;
    }
}

// TODO Whether a member of a party has a Pokemon and the battle is not won.
BOOL fn_801C3620(Unk8017CE00 *member) {
    Unk8017DB9C *mon;
    if (member == NULL) {
        return FALSE;
    }
    if (BattleSystem_GetResultMask(fn_803AC828()) == BATTLE_RESULT_WIN) {
        return FALSE;
    }
    mon = Unk8017CE00_Get000(member);
    if (mon == NULL) {
        return FALSE;
    }
    if (!fn_801C5A60(mon)) {
        return FALSE;
    }
    mon = fn_801C3AA4(member);
    if (mon == NULL) {
        return FALSE;
    }
    return fn_801C5A60(mon) != 0;
}

// TODO Makes a battler of a member of a party.
// TODO Does not match yet: one branch and the order of two moves
void fn_801C36D4(Unk8048DFB8 *battler, Unk8017CE00 *member) {
    Unk8017DB9C *mon;
    u16 species;
    u8 type;
    if (battler == NULL || member == NULL) {
        return;
    }
    mon = fn_801C3AA4(member);
    fn_801C32EC(battler);
    if (battler != NULL) {
        battler->_004 = member;
    }
    if (battler != NULL) {
        battler->_008 = member;
    }
    species = fn_8017EB80(mon);
    type = lbl_8063CE34.speciesData.fn_803919C4(species);
    fn_801C2F5C(battler, 0, type);
    type = lbl_8063CE34.speciesData.fn_803919F8(species);
    fn_801C2F5C(battler, 1, type);
    fn_801C2F30(battler, fn_801C59C4(mon));
}

// TODO Whether a battler has a Pokemon and the battle is not won.
BOOL fn_801C37C4(Unk8048DFB8 *battler) {
    Unk8017CE00 *member;
    if (battler == NULL) {
        return FALSE;
    }
    if (BattleSystem_GetResultMask(fn_803AC828()) == BATTLE_RESULT_WIN) {
        return FALSE;
    }
    member = fn_8017F05C(battler);
    if (member == NULL) {
        return FALSE;
    }
    return fn_801C3620(member) != 0;
}

// TODO Whether a member of a party can fight.
BOOL fn_801C384C(Unk8017CE00 *member) {
    Unk8017DB9C *mon;
    if (member == NULL) {
        return FALSE;
    }
    if (!fn_801C3620(member)) {
        return FALSE;
    }
    mon = fn_801C3AA4(member);
    if (mon == NULL) {
        return FALSE;
    }
    return fn_801C5CC4(mon) != 0;
}

// TODO Whether a battler can fight.
u32 fn_801C38C0(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return FALSE;
    }
    if (!fn_801C37C4(battler)) {
        return FALSE;
    }
    if (Unk8048DFB8_Get898(battler) == TRUE) {
        return FALSE;
    }
    if (!fn_801C384C(fn_8017F05C(battler))) {
        return FALSE;
    }
    return TRUE;
}

// TODO Returns the target that the battler already chose.
Unk8048DFB8 *fn_801C395C(Unk8048DFB8 *attacker, u32 move, u32 battleType) {
    return (Unk8048DFB8 *)fn_801C0DD0(fn_801C68B0(Unk8048DFB8_Get7BC(attacker)), battleType);
}

// TODO Whether a battler can choose what it does this turn. If it must repeat its move, chooses it when arg1 is set.
u32 fn_801C39A8(Unk8048DFB8 *battler, BOOL arg1) {
    u32 battleType = Unk8063F24C_GetBattleType(lbl_8063F24C);
    if (battler == NULL) {
        return FALSE;
    }
    if (!fn_801C38C0(battler)) {
        return FALSE;
    }
    if (fn_8017EBB0(battler) & VOLATILE_CONDITION_RECHARGING || fn_8017EBB0(battler) & VOLATILE_CONDITION_MOVE_LOCKED) {
        if (arg1) {
            fn_801C3CF8(battler, fn_801C2120(battler, (u16)battleType, battleType, fn_801C395C, 1, 0, -1), 0);
        }
        return FALSE;
    }
    return TRUE;
}

Unk8017DB9C *fn_801C3AA4(Unk8017CE00 *member) {
    if (member == NULL) {
        return NULL;
    }
    return Unk8017CE00_Get004(member);
}

// TODO Does not match yet: the shape of the end
Unk8017DB9C *fn_801C3AC8(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return NULL;
    }
    return fn_801C3AA4(fn_8017F05C(battler));
}

void fn_801C3AEC() {}

int fn_801C3AF0(Unk8048DFB8 *battler) {
    Unk8017CE00 *member;
    if (battler == NULL) {
        return -1;
    }
    member = Unk8048DFB8_Get004(battler);
    if (member == NULL) {
        return -1;
    }
    return Unk8017CE00_Get070(member);
}

u16 fn_801C3B34(Unk8048DFB8 *battler) {
    Unk8019DE78 *arg0 = fn_8019DE78(battler);
    if (arg0 == NULL) {
        return 0;
    }
    return fn_801C6898(arg0);
}

u16 fn_801C3B60(Unk8048DFB8 *battler) {
    return fn_801C3B34(battler);
}

// TODO Whether a battler is a member of a party.
u32 fn_801C3FD4(Unk8017CE00 *member, Unk8048DFB8 *battler) {
    if (Unk8048DFB8_Get004(battler) == member) {
        return TRUE;
    }
    return FALSE;
}

u16 fn_801C4150(Unk8017CE00 *member) {
    Unk8017DB9C *mon = fn_801C3AA4(member);
    if (mon == NULL) {
        return 0;
    }
    return fn_801C5F28(mon);
}

// TODO Returns the hold effect of the item of a member of a party.
u16 fn_801C4184(Unk8017CE00 *member) {
    Unk8017DB9C *mon = fn_801C3AA4(member);
    if (mon == NULL) {
        return 0;
    }
    if (fn_801C45C8(member, 0x3D) == TRUE) {
        return 0;
    }
    return fn_801C5F40(mon);
}

// TODO Returns the parameter of the hold effect of the item of a member of a party.
u16 fn_801C41F0(Unk8017CE00 *member) {
    Unk8017DB9C *mon = fn_801C3AA4(member);
    if (mon == NULL) {
        return 0;
    }
    if (fn_801C45C8(member, 0x3D) == TRUE) {
        return 0;
    }
    return fn_801C5F84(mon);
}

u16 fn_801C4260(Unk8048DFB8 *battler) {
    return fn_801C4150(fn_8017F05C(battler));
}

u16 fn_801C4278(Unk8048DFB8 *battler) {
    return fn_801C4184(fn_8017F05C(battler));
}

u16 fn_801C4290(Unk8048DFB8 *battler) {
    return fn_801C41F0(fn_8017F05C(battler));
}

u8 fn_801C42A8(Unk8017CE00 *member) {
    Unk8017DB9C *mon = fn_801C3AA4(member);
    if (mon == NULL) {
        return 0;
    }
    return Unk8017DB9C_GetLevel(mon);
}

u16 fn_801C42E8(Unk8017CE00 *member) {
    Unk8017DB9C *mon = fn_801C3AA4(member);
    if (mon == NULL) {
        return 0;
    }
    return fn_8017EB80(mon);
}

u16 fn_801C4328(Unk8048DFB8 *battler) {
    return fn_801C42E8(fn_8017F05C(battler));
}

u32 fn_801C4340(Unk8048DFB8 *battler) {
    Unk8017DB9C *mon = fn_801C3AC8(battler);
    if (mon == NULL) {
        return 0;
    }
    return fn_801C5FC8(mon);
}

u32 fn_801C4374(Unk8048DFB8 *battler, s32 divisor) {
    Unk8017DB9C *mon = fn_801C3AC8(battler);
    if (mon == NULL) {
        return 0;
    }
    return fn_801C6068(mon, divisor);
}

u16 fn_801C43B8(Unk8048DFB8 *battler, s32 divisor) {
    Unk8017DB9C *mon = fn_801C3AC8(battler);
    if (mon == NULL) {
        return 0;
    }
    return fn_801C60E8(mon, divisor);
}

u16 fn_801C43FC(Unk8048DFB8 *battler, s32 divisor) {
    u16 arg2 = battler == NULL ? 0 : fn_8019DE78(battler)->_04;
    Unk8017DB9C *mon = fn_801C3AC8(battler);
    if (mon == NULL) {
        return 0;
    }
    return fn_801C614C(mon, divisor, arg2);
}

int fn_801C4470(Unk8048DFB8 *battler) {
    Unk8017DB9C *mon = fn_801C3AC8(battler);
    if (mon == NULL) {
        return 0;
    }
    return fn_801C6188(mon);
}

BOOL fn_801C44A4(Unk8048DFB8 *battler) {
    Unk8017DB9C *mon;
    if (!fn_801C37C4(battler)) {
        return TRUE;
    }
    mon = fn_801C3AC8(battler);
    if (mon == NULL) {
        return TRUE;
    }
    return Unk8017DB9C_IsFainted(mon);
}

// TODO Whether two battlers are on the same side.
BOOL fn_801C4510(Unk8048DFB8 *arg0, Unk8048DFB8 *arg1) {
    u32 i, idx0;
    s32 idx1;
    if (arg0 == NULL) {
        return FALSE;
    }
    if (arg1 == NULL) {
        return FALSE;
    }
    for (i = 0; i < 4; i++) {
        if (lbl_8048DFB8[i] == arg0) {
            idx0 = i;
        }
        if (lbl_8048DFB8[i] == arg1) {
            idx1 = i;
        }
    }
    if (idx0 == idx1 || (s32)(idx0 ^ 2) == idx1) {
        return TRUE;
    }
    return FALSE;
}

// TODO Does not return anything; its callers compare the result.
u32 fn_801C45C8(Unk8017CE00 *member, u32 ability) {}

u8 fn_801C45CC(Unk8017CE00 *member) {
    Unk8017DB9C *mon = fn_801C3AA4(member);
    if (mon == NULL) {
        return 0;
    }
    return fn_801C5E98(mon);
}

u8 fn_801C4600(Unk8048DFB8 *battler) {
    return fn_801C45CC(fn_8017F05C(battler));
}

// TODO Returns the sum of the stat stages of a battler.
s32 fn_801C4618(Unk8048DFB8 *battler) {
    s32 sum = Unk8048DFB8_GetStage(battler, 0);
    sum += Unk8048DFB8_GetStage(battler, 1);
    sum += Unk8048DFB8_GetStage(battler, 2);
    sum += Unk8048DFB8_GetStage(battler, 3);
    sum += Unk8048DFB8_GetStage(battler, 4);
    sum += Unk8048DFB8_GetStage(battler, 5);
    return sum + Unk8048DFB8_GetStage(battler, 6);
}

// TODO Lists the moves of the _89C entries of a battler, and returns their number.
// TODO Does not match yet: the stores of the first loop
u32 fn_801C46C0(Unk8048DFB8 *battler, u16 *moves) {
    Unk801C46C0 *entries;
    u32 count;
    u32 i;
    if (battler == NULL) {
        return 0;
    }
    entries = Unk8048DFB8_Get89C(battler);
    setEntry(moves, 0, 0);
    setEntry(moves, 1, 0);
    setEntry(moves, 2, 0);
    setEntry(moves, 3, 0);
    count = 0;
    for (i = 0; i < 4; i++) {
        Unk801C46C0 *entry = &entries[(u8)i];
        if (fn_801C54C8(entry)) {
            u16 move = entry->move;
            if (move != 0 && move != UNK_8019BEC4_NO_MOVE) {
                setEntry(moves, count, move);
                count++;
            }
        }
    }
    return count;
}

// TODO Returns the bit of the move effects that makes a battler semi-invulnerable, or 0.
u32 fn_801C47A0(Unk8048DFB8 *battler) {
    u32 masks[4] = {
        MOVE_EFFECT_AIRBORNE,
        MOVE_EFFECT_UNDERGROUND,
        MOVE_EFFECT_UNDERWATER,
        MOVE_EFFECT_SHADOW_FORCE,
    };
    u32 i;
    if (battler == NULL) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (masks[i] & fn_80181700(battler)) {
            return masks[i];
        }
    }
    return 0;
}

// TODO Lists the slots of the moves that a battler can use, and returns their number.
// TODO Does not match yet: the stores of the first loop
u32 fn_801C4B2C(Unk8048DFB8 *battler, u16 *moveSlots) {
    u32 count;
    u32 i;
    if (battler == NULL) {
        return 0;
    }
    setEntry(moveSlots, 0, -1);
    setEntry(moveSlots, 1, -1);
    setEntry(moveSlots, 2, -1);
    setEntry(moveSlots, 3, -1);
    count = 0;
    for (i = 0; i < LEARNED_MOVES_MAX; i++) {
        if (fn_801C5B50(fn_801C3AC8(battler), (u8)i)) {
            u16 move = Unk8017DB9C_GetMove(fn_801C3AC8(battler), (u8)i);
            if (move != 0 && move != UNK_8019BEC4_NO_MOVE && fn_801C4858(battler, (u8)i, 0, NULL) == 0) {
                setEntry(moveSlots, count, (u8)i);
                count++;
            }
        }
    }
    return count;
}

BOOL fn_801C54C8(void *arg0) {
    return TRUE;
}

// TODO Whether the personality and the trainer IDs of a Pokemon make it shiny.
u32 fn_801C54D0(u32 arg0, u32 arg1) {
    return ((u16)arg1 ^ (arg1 >> 16) ^ ((arg0 >> 16) ^ (u16)arg0)) < 8;
}

u32 fn_801C5504(u32 arg0, u32 arg1) {
    return fn_801C54D0(arg0, arg1);
}

void fn_801C55A0(Unk8017DB9C *mon, u32 count) {
    u16 i;
    if (mon != NULL) {
        for (i = 0; i < count; i++) {
            fn_801C5508(mon, i);
        }
    }
}

void fn_801C5608(Unk8017DB9C *mon) {
    if (mon != NULL) {
        mon->status = MON_CONDITION_NONE;
    }
    if (mon != NULL) {
        mon->status = MON_CONDITION_NONE;
    }
}

// TODO Returns the ability of a Pokemon, from its species when that has only one.
u16 fn_801C59C4(Unk8017DB9C *mon) {
    u16 species;
    if (mon == NULL) {
        return 0;
    }
    species = fn_8017EB80(mon);
    return (u8)(lbl_8063CE34.speciesData.fn_80391DB8(species) == 0 ? lbl_8063CE34.speciesData.fn_80391D84(species) :
                                                                     Unk8017DB9C_GetAbility(mon));
}

BOOL fn_801C5A60(Unk8017DB9C *mon) {
    u16 species;
    if (mon == NULL) {
        return FALSE;
    }
    species = fn_8017EB80(mon);
    if (species == SPECIES_NONE) {
        return FALSE;
    }
    return fn_801C6210(0, species) != 0;
}

// TODO Returns the maximum PP of a move of a Pokemon.
// TODO Does not match yet: the shape of the end
u8 fn_801C5AC0(Unk8017DB9C *mon, u16 moveSlot) {
    if (mon == NULL) {
        return 0;
    }
    return fn_801C655C(Unk8017DB9C_GetMove(mon, moveSlot), Unk8017DB9C_GetPpUps(mon, moveSlot));
}

void fn_801C5B4C() {}

// TODO Whether a move slot of a Pokemon holds a move.
u32 fn_801C5B50(Unk8017DB9C *mon, u16 moveSlot) {
    if (mon == NULL) {
        return FALSE;
    }
    if (Unk8017DB9C_GetMove(mon, moveSlot) == 0) {
        return FALSE;
    }
    if (Unk8017DB9C_GetMove(mon, moveSlot) == UNK_8019BEC4_NO_MOVE) {
        return FALSE;
    }
    return TRUE;
}

// TODO Returns the slot of a move of a Pokemon, or -1 if it does not know the move.
// TODO Does not match yet: register allocation
s32 fn_801C5BFC(Unk8017DB9C *mon, u32 move) {
    s32 i;
    if (mon == NULL) {
        return -1;
    }
    for (i = 0; i < LEARNED_MOVES_MAX; i++) {
        if (fn_801C5B50(mon, (s8)i) && move == Unk8017DB9C_GetMove(mon, (s8)i)) {
            return i;
        }
    }
    return -1;
}

// TODO Whether a Pokemon can fight.
BOOL fn_801C5CC4(Unk8017DB9C *mon) {
    if (!fn_801C5A60(mon)) {
        return FALSE;
    }
    if (fn_8017EB80(mon) == 412) {
        return FALSE;
    }
    if (Unk8017DB9C_GetIsEgg(mon) == TRUE) {
        return FALSE;
    }
    if (Unk8017DB9C_IsFainted(mon) == TRUE) {
        return FALSE;
    }
    return TRUE;
}

// TODO Returns the gender that the species of a Pokemon gives it, or -1 if its personality decides.
s8 fn_801C5D88(Unk8017DB9C *mon) {
    u8 ratio;
    if (mon == NULL) {
        return GENDER_NONE;
    }
    ratio = lbl_8063CE34.speciesData.fn_80391C4C(fn_8017EB80(mon));
    if (ratio == GENDER_RATIO_MALE_ONLY) {
        return GENDER_MALE;
    }
    if (ratio == GENDER_RATIO_FEMALE_ONLY) {
        return GENDER_FEMALE;
    }
    if (ratio == GENDER_RATIO_NO_GENDER) {
        return GENDER_NONE;
    }
    return -1;
}

// TODO Does not match yet: the comparison should give the ratio or 0
u8 fn_801C5E08(Unk8017DB9C *mon, u32 personality) {
    u8 ratio = lbl_8063CE34.speciesData.fn_80391C4C(fn_8017EB80(mon));
    s8 gender = fn_801C5D88(mon);
    if (gender < 0) {
        gender = ratio > (u8)personality;
    }
    return gender;
}

// TODO Does not match yet: the shape of the end
u8 fn_801C5E98(Unk8017DB9C *mon) {
    if (mon == NULL) {
        return GENDER_NONE;
    }
    return fn_801C5E08(mon, fn_8017EB68(mon));
}

void fn_801C5EBC() {}

// TODO Gives an item to a Pokemon, or takes its item away, and returns the item.
u16 fn_801C5EC0(Unk8017DB9C *mon, u16 item, BOOL give) {
    if (mon == NULL) {
        return 0;
    }
    if (!give) {
        item = fn_801C5F28(mon);
        if (mon != NULL) {
            mon->heldItem = 0;
        }
    } else if (mon != NULL) {
        mon->heldItem = item;
    }
    return item;
}

u16 fn_801C5F28(Unk8017DB9C *mon) {
    if (mon == NULL) {
        return 0;
    }
    return mon->heldItem;
}

// TODO Returns the hold effect of the item of a Pokemon.
u16 fn_801C5F40(Unk8017DB9C *mon) {
    u16 item = fn_801C5F28(mon);
    if (item == 0) {
        return 0;
    }
    return lbl_8063CE34.itemData.fn_8038FD78(item);
}

// TODO Returns the parameter of the hold effect of the item of a Pokemon.
u32 fn_801C5F84(Unk8017DB9C *mon) {
    u16 item = fn_801C5F28(mon);
    if (item == 0) {
        return 0;
    }
    return lbl_8063CE34.itemData.fn_8038FDAC(item);
}

// TODO Whether a Pokemon is poisoned, burned or paralyzed.
u32 fn_801C5FC8(Unk8017DB9C *mon) {
    if (mon == NULL) {
        return FALSE;
    }
    if (fn_801C61E8(mon, MON_CONDITION_POISON) == TRUE) {
        return TRUE;
    }
    if (fn_801C61E8(mon, MON_CONDITION_PARALYSIS) == TRUE) {
        return TRUE;
    }
    if (fn_801C61E8(mon, MON_CONDITION_BURN) == TRUE) {
        return TRUE;
    }
    return fn_801C61E8(mon, MON_CONDITION_TOXIC) == TRUE;
}

// TODO Whether the HP of a Pokemon are at most a fraction of its maximum HP.
u32 fn_801C6068(Unk8017DB9C *mon, s32 divisor) {
    if (divisor == 0) {
        return FALSE;
    }
    if (mon == NULL) {
        return FALSE;
    }
    if (fn_8017FE7C(mon) <= Unk8017DB9C_GetMaxHP(mon) / divisor) {
        return TRUE;
    }
    return FALSE;
}

// TODO Returns a fraction of the maximum HP of a Pokemon, at least 1.
u16 fn_801C60E8(Unk8017DB9C *mon, s32 divisor) {
    u16 amount;
    if (mon == NULL) {
        return 0;
    }
    if (divisor == 0) {
        return 0;
    }
    amount = Unk8017DB9C_GetMaxHP(mon) / divisor;
    if (amount == 0) {
        amount = 1;
    }
    return amount;
}

// TODO Returns a fraction of the HP of a Pokemon. arg2 is not read.
u16 fn_801C614C(Unk8017DB9C *mon, s32 divisor, u16 arg2) {
    if (mon == NULL) {
        return 0;
    }
    if (divisor == 0) {
        return 0;
    }
    return fn_8017FE7C(mon) / divisor;
}

// TODO Returns the HP of a Pokemon in percent of its maximum HP.
int fn_801C6188(Unk8017DB9C *mon) {
    if (mon == NULL) {
        return 0;
    }
    return fn_8017FE7C(mon) * 100 / Unk8017DB9C_GetMaxHP(mon);
}

u32 fn_801C61E8(Unk8017DB9C *mon, u32 statusMask) {
    return (statusMask & fn_801800B8(mon)) != 0;
}

BOOL fn_801C6210(u32 arg0, u16 species) {
    if (species == SPECIES_NONE) {
        return FALSE;
    }
    if (lbl_8063CE34.speciesData.fn_80391F94(species) == 0) {
        return FALSE;
    }
    return species < SPECIES_BAD_EGG;
}

void fn_801C6474(Unk8019DE78 *arg0) {
    fn_801C6920(arg0, 1);
    fn_801C6930(arg0, 1);
}

void fn_801C64B0(Unk8019DE78 *arg0) {
    if (arg0 != NULL) {
        fn_801C68E0(arg0, -1);
        fn_801C68F0(arg0, 0);
        fn_801C6900(arg0, 0);
        fn_801C6910(arg0, 0);
        fn_801C6474(arg0);
        fn_801C6940(arg0, 0);
        fn_801C6950(arg0, 0);
        fn_801C6960(arg0, 0);
        fn_801C6970(arg0, TYPE_MYSTERY);
        fn_801C6980(arg0, 0);
        fn_801C6990(arg0, 0);
    }
}

// TODO Returns the maximum PP of a move.
u8 fn_801C655C(u32 move, s32 ppUps) {
    u8 pp = fn_801C6650(move);
    return pp + ppUps * pp * 20 / 100;
}

// TODO Whether one of the three values that _58 has for a move is arg1.
// TODO Does not match yet: one branch
u32 fn_801C65B4(u32 move, u32 arg1) {
    u32 i;
    if (move == 0 && move == UNK_8019BEC4_NO_MOVE) {
        return FALSE;
    }
    if (arg1 == 0) {
        return FALSE;
    }
    for (i = 0; i < 3; i++) {
        if (arg1 == (u8)fn_801C6780(move, (u8)i)) {
            return TRUE;
        }
    }
    return FALSE;
}

u8 fn_801C6650(u32 move) {
    return lbl_8063CE34.moveData.fn_80392C3C(move);
}

u8 fn_801C6664(u32 move) {
    return lbl_8063CE34.moveData.fn_80392BD4(move);
}

s8 fn_801C6678(u32 move) {
    return lbl_8063CE34.moveData.fn_80392CD8(move);
}

int fn_801C66AC(u32 move) {
    return lbl_8063CE34.moveData.fn_80392CA4(move);
}

u8 fn_801C66E0(u32 move) {
    return lbl_8063CE34.moveData.fn_80392C08(move);
}

s16 fn_801C66F4(u32 move) {
    return lbl_8063CE34.moveData.fn_80392BA0(move);
}

u16 fn_801C6728(u32 move) {
    return lbl_8063CE34.moveData.fn_80392B38(move);
}

u8 fn_801C673C(u32 move) {
    return lbl_8063CE34.moveData.fn_80392C70(move);
}

u32 fn_801C6750(u32 move) {
    return (u8)fn_803C06DC(move) != 0;
}

u8 fn_801C6780(u32 move, u32 arg1) {
    return lbl_8063CE34._58.fn_803975E8(move, arg1);
}

// TODO Returns the function that gives a move its score.
Unk801C6798 fn_801C6798(u32 move) {
    return lbl_804225D8[lbl_8063CE34._58.fn_803975B4(move)];
}

// TODO Returns the function that tells whether a move can work.
Unk801C67D8 fn_801C67D8(u32 move) {
    return lbl_804218D8[lbl_8063CE34.moveData.fn_80392B38(move)];
}

// TODO Returns the function that computes the damage a move does to a battler.
Unk801C6798 fn_801C6818(u32 move) {
    return lbl_80421D2C[lbl_8063CE34.moveData.fn_80392B38(move)];
}

// TODO Returns the function that computes the damage a move does to a member of a party.
Unk801C6858 fn_801C6858(u32 move) {
    return lbl_80422180[lbl_8063CE34.moveData.fn_80392B38(move)];
}

u16 fn_801C6898(Unk8019DE78 *arg0) {
    if (arg0 == NULL) {
        return 0;
    }
    return arg0->move;
}

u16 fn_801C68B0(Unk8019DE78 *arg0) {
    if (arg0 == NULL) {
        return 0;
    }
    return arg0->_06;
}

u16 fn_801C68C8(Unk8019DE78 *arg0) {
    if (arg0 == NULL) {
        return 0;
    }
    return arg0->power;
}

void fn_801C68E0(Unk8019DE78 *arg0, s8 arg1) {
    if (arg0 != NULL) {
        arg0->_00 = arg1;
    }
}

void fn_801C68F0(Unk8019DE78 *arg0, u16 move) {
    if (arg0 != NULL) {
        arg0->move = move;
    }
}

void fn_801C6900(Unk8019DE78 *arg0, u16 arg1) {
    if (arg0 != NULL) {
        arg0->_04 = arg1;
    }
}

void fn_801C6910(Unk8019DE78 *arg0, u16 arg1) {
    if (arg0 != NULL) {
        arg0->_06 = arg1;
    }
}

void fn_801C6920(Unk8019DE78 *arg0, u8 arg1) {
    if (arg0 != NULL) {
        arg0->_0C = arg1;
    }
}

void fn_801C6930(Unk8019DE78 *arg0, u8 arg1) {
    if (arg0 != NULL) {
        arg0->_0D = arg1;
    }
}

void fn_801C6940(Unk8019DE78 *arg0, s32 arg1) {
    if (arg0 != NULL) {
        arg0->_10 = arg1;
    }
}

void fn_801C6950(Unk8019DE78 *arg0, s32 arg1) {
    if (arg0 != NULL) {
        arg0->_14 = arg1;
    }
}

void fn_801C6960(Unk8019DE78 *arg0, u16 power) {
    if (arg0 != NULL) {
        arg0->power = power;
    }
}

void fn_801C6970(Unk8019DE78 *arg0, u16 type) {
    if (arg0 != NULL) {
        arg0->type = type;
    }
}

void fn_801C6980(Unk8019DE78 *arg0, u8 arg1) {
    if (arg0 != NULL) {
        arg0->_1C = arg1;
    }
}

void fn_801C6990(Unk8019DE78 *arg0, u8 arg1) {
    if (arg0 != NULL) {
        arg0->_1D = arg1;
    }
}

// TODO Returns how effective a type is against the types of a target (enum TypeEffectiveness). count is not read.
u16 fn_801C69A0(u8 moveType, u16 *types, u16 count) {
    switch (BattleSystem_TypeMatchupMultiplier(moveType, types[0], types[1])) {
        case 0:   return TYPE_EFFECTIVENESS_NONE;
        case 40:  return TYPE_EFFECTIVENESS_NORMAL;
        case 60:
        case 80:
        case 160: return TYPE_EFFECTIVENESS_SUPER;
        case 10:
        case 20:  return TYPE_EFFECTIVENESS_NOT_VERY;
    }
    return 0;
}

// TODO Adds up how good a type is against the others: with arg1, as the type of a move, otherwise as the type of its
// target. arg2 restricts the sum to the good (1) or to the bad (2) results.
int fn_801C6A48(u32 type, u32 arg1, u32 arg2) {
    u32 i;
    int score = 0;
    for (i = 0; i < TYPE_DARK + 1; i++) {
        u8 effectiveness;
        if ((u16)i == TYPE_MYSTERY) {
            continue;
        }
        if (arg1 == TRUE) {
            effectiveness = lbl_8063CE34._24.fn_80390660(type, (u16)i);
            if (effectiveness == 3) {
                if (arg2 != 1) {
                    score -= 10;
                }
            } else if (effectiveness == 2) {
                if (arg2 != 1) {
                    score -= 10;
                }
            } else if (effectiveness == 0) {
                if (arg2 != 2) {
                    score += 10;
                }
            }
        } else {
            effectiveness = lbl_8063CE34._24.fn_80390660((u16)i, type);
            if (effectiveness == 3) {
                if (arg2 != 2) {
                    score += 10;
                }
            } else if (effectiveness == 2) {
                if (arg2 != 2) {
                    score += 10;
                }
            } else if (effectiveness == 0) {
                if (arg2 != 1) {
                    score -= 10;
                }
            }
        }
    }
    return score;
}
