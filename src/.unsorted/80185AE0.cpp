#include ".unsorted/80185AE0.hpp"

#include ".unsorted/8017E3F4.hpp"
#include ".unsorted/8018777C.hpp"
#include ".unsorted/8019BEC4.hpp"
#include "ds/battle/battle_constants.hpp"
#include "ds/battle/battle_lib.hpp"
#include "ds/constants/abilities.hpp"
#include "ds/constants/moves.hpp"
#include "ds/move_table.hpp"
#include "gs/GSmath.hpp"

#include "common.hpp"

typedef u32 (*Unk801862C4)(Unk8048DFA8 *trainer,
                           Unk8048DFB8 **battlers,
                           u16 count,
                           Unk8048DFB8 **opponents,
                           u16 opponentCount,
                           Unk80182A74 *arg5,
                           u8 arg6);
typedef BOOL (*Unk801861E0)(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, Unk8048DFB8 **opponents, u16 opponentCount);

// size: 0x8
struct Unk80185AE0 {
    /* 0x0 */ Unk8048DFA8 *trainer;
    /* 0x4 */ Unk8048DFB8 *battler;
};

// size: 0x4
struct Unk80185BB4 {
    /* 0x0 */ Unk8048DFA8 *trainer;
};

// size: 0x8
struct Unk80186010 {
    /* 0x0 */ Unk8048DFA8 *trainer;
    /* 0x4 */ u32 count;
};

// size: 0xC
struct Unk804211E0 {
    /* 0x0 */ u8 _0;
    /* 0x1 */ u8 _1;
    /* 0x4 */ Unk801862C4 _4;
    /* 0x8 */ Unk801861E0 _8;
};

// size: 0x6
struct Unk8042157C {
    /* 0x0 */ u16 move;
    /* 0x2 */ u16 stat;
    /* 0x4 */ u16 stages;
};

// The actions of the two battlers of a trainer, two bytes for each turn: what fn_80187588 and fn_80187614 take.
// size: 0xC
struct Unk8042163C {
    /* 0x0 */ u8 _0;
    /* 0x4 */ u8 *actions[2];
};

extern Unk8063F248 *lbl_8063F248;
extern Unk8063F24C *lbl_8063F24C;

// TODO Move to the header of 8017E3F4 once that unit has C++ linkage
extern "C" {
u16 fn_8017E900(void);
}

// Advances the random seed and returns its high half.
inline u16 randomNumber() {
    u32 *seed = GSmath::getRandSeed();
    *seed = *seed * 0x343FD + 0x269EC3;
    return *seed >> 16;
}

inline u16 Unk8017D170_GetMove(Unk8017D170 *arg0) {
    if (arg0 == NULL) {
        return 0;
    }
    return arg0->move;
}

inline Unk8017D170 *Unk8017DB9C_GetMoveSlot(Unk8017DB9C *mon, u16 moveSlot) {
    if (mon == NULL) {
        return NULL;
    }
    return &mon->moves[moveSlot];
}

inline u16 Unk8017DB9C_GetCurHP(Unk8017DB9C *mon) {
    if (mon == NULL) {
        return 0;
    }
    return mon->curHP;
}

inline u32 Unk8048DFB8_GetVolatileStatus(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->volatileStatus;
}

inline u32 Unk8048DFB8_GetMoveEffectsMask(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->moveEffectsMask;
}

inline u16 Unk8048DFB8_GetMoveCopied(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->moveCopied;
}

inline u8 Unk8048DFB8_GetAttackStage(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->attackStage;
}

inline u8 Unk8048DFB8_GetDefenseStage(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->defenseStage;
}

inline u8 Unk8048DFB8_GetSpAttackStage(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->spAttackStage;
}

inline u8 Unk8048DFB8_GetSpDefenseStage(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->spDefenseStage;
}

inline u8 Unk8048DFB8_GetSpeedStage(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->speedStage;
}

inline u8 Unk8048DFB8_GetAccuracyStage(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->accuracyStage;
}

inline u8 Unk8048DFB8_GetEvasionStage(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->evasionStage;
}

inline u8 Unk8048DFB8_Get84C(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->_84C;
}

inline void Unk8048DFB8_Set84C(Unk8048DFB8 *battler, u8 arg1) {
    if (battler != NULL) {
        battler->_84C = arg1;
    }
}

inline u8 Unk8048DFB8_Get84D(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->_84D;
}

inline void Unk8048DFB8_Set84D(Unk8048DFB8 *battler, u8 arg1) {
    if (battler != NULL) {
        battler->_84D = arg1;
    }
}

inline void Unk8048DFB8_Set84E(Unk8048DFB8 *battler, u8 arg1) {
    if (battler != NULL) {
        battler->_84E = arg1;
    }
}

// TODO Callback of fn_80185B6C. Stops at a battler in an uproar, unless the given one has Soundproof.
BOOL fn_80185AE0(Unk8048DFB8 *battler, u32 battleType, void *arg) {
    Unk80185AE0 *context = (Unk80185AE0 *)arg;
    Unk8048DFA8 *trainer = context->trainer;
    Unk8048DFB8 *target = context->battler;
    if (fn_801C38C0(battler) == 0) {
        return TRUE;
    }
    if ((Unk8048DFB8_GetVolatileStatus(battler) & VOLATILE_CONDITION_UPROAR) &&
        fn_80180618(trainer, target, ABILITY_SOUNDPROOF) == FALSE) {
        return FALSE;
    }
    return TRUE;
}

// TODO Whether an uproar keeps the battler awake.
u32 fn_80185B6C(Unk8048DFA8 *trainer, Unk8048DFB8 *battler) {
    Unk80185AE0 context;
    context.trainer = trainer;
    context.battler = battler;
    return fn_801BFAE0(NULL, fn_80185AE0, &context, 0) != TRUE;
}

// TODO Callback of fn_80185C18
BOOL fn_80185BB4(Unk8048DFB8 *battler, u32 battleType, void *arg) {
    Unk8048DFA8 *trainer = ((Unk80185BB4 *)arg)->trainer;
    if (fn_801C38C0(battler) == 0) {
        return TRUE;
    }
    return fn_80180618(trainer, battler, ABILITY_DAMP) != TRUE;
}

// TODO Whether a battler has Damp.
u32 fn_80185C18(Unk8048DFA8 *trainer) {
    Unk80185BB4 context;
    context.trainer = trainer;
    return fn_801BFAE0(NULL, fn_80185BB4, &context, 0) != TRUE;
}

// TODO Returns the move that Mirror Move would use, or 0.
u16 fn_80185C5C(Unk8048DFA8 *trainer, Unk8048DFB8 *battler) {
    u16 moves[4];
    u32 count;
    u16 move = Unk8048DFB8_GetMoveCopied(battler);
    if (move != MOVE_NONE && move != MAX_MOVES && move != 0xFFFF) {
        return move;
    }
    count = fn_801C46C0(battler, moves);
    if ((u8)count != 0) {
        move = moves[(u8)(randomNumber() % (u8)count)];
        if (move != MOVE_NONE && move != MAX_MOVES) {
            return move;
        }
    }
    return MOVE_NONE;
}

// TODO Called by fn_801AFD9C and others; the move is not read.
u32 fn_80185D20(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u32 move) {
    return 0;
}

// TODO Whether a move can change a stage of the attacker or of the defender. arg4 is a code of fn_801C2994.
u32 fn_80185D28(
    Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, Unk8048DFB8 *defender, u32 move, u32 arg4, u32 stat, u32 flags) {
    u8 statFlags;
    Unk8048DFB8 *battler;
    Unk8017CDD8 *side;
    u32 statCode;
    BOOL isCertain = FALSE;
    u32 stage;
    if (flags & UNK_80185D28_ATTACKER) {
        battler = attacker;
    } else {
        battler = defender;
    }
    side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OWN_SIDE, battler);
    statFlags = flags & 0xBF;
    if (statFlags & UNK_80185D28_CERTAIN) {
        isCertain = TRUE;
    }
    statFlags &= 0x7F;
    switch (stat) {
        case BATTLE_STAT_ATTACK:
            stage = Unk8048DFB8_GetAttackStage(battler);
            statCode = 230;
            break;
        case BATTLE_STAT_DEFENSE:
            stage = Unk8048DFB8_GetDefenseStage(battler);
            statCode = 231;
            break;
        case BATTLE_STAT_SPEED:
            stage = Unk8048DFB8_GetSpeedStage(battler);
            statCode = 234;
            break;
        case BATTLE_STAT_SP_ATTACK:
            stage = Unk8048DFB8_GetSpAttackStage(battler);
            statCode = 232;
            break;
        case BATTLE_STAT_SP_DEFENSE:
            stage = Unk8048DFB8_GetSpDefenseStage(battler);
            statCode = 233;
            break;
        case BATTLE_STAT_ACCURACY:
            stage = Unk8048DFB8_GetAccuracyStage(battler);
            statCode = 235;
            break;
        case BATTLE_STAT_EVASION:
            stage = Unk8048DFB8_GetEvasionStage(battler);
            statCode = 236;
            break;
    }
    if (fn_801C2994(arg4) < 0) {
        if (fn_801C0A4C(side, SIDE_CONDITION_MIST) == TRUE && !isCertain && move != MOVE_CURSE) {
            return FALSE;
        }
        if ((fn_80180618(trainer, battler, ABILITY_CLEAR_BODY) == TRUE ||
             fn_80180618(trainer, battler, ABILITY_WHITE_SMOKE) == TRUE) &&
            !isCertain && move != MOVE_CURSE) {
            return FALSE;
        }
        if (fn_80180618(trainer, battler, ABILITY_KEEN_EYE) == TRUE && !isCertain && statCode == 235) {
            return FALSE;
        }
        if (fn_80180618(trainer, battler, ABILITY_HYPER_CUTTER) == TRUE && !isCertain && statCode == 230) {
            return FALSE;
        }
        if (fn_80180618(trainer, battler, ABILITY_SHIELD_DUST) == TRUE && (statFlags & 0xDF) == 0) {
            return FALSE;
        }
        if (stage == 0) {
            return FALSE;
        }
    } else if (stage >= 12) {
        return FALSE;
    }
    return TRUE;
}

// TODO Whether the battler has a move of a type that it is not, as Conversion needs.
BOOL fn_80185FB4(Unk8048DFA8 *trainer, Unk8048DFB8 *battler) {
    s32 types[LEARNED_MOVES_MAX];
    if (fn_801C1754() == TRUE) {
        return (u8)fn_801C29EC(battler, types) >= 1;
    }
    return TRUE;
}

// TODO Callback of fn_801860C4
BOOL fn_80186010(Unk8048DFB8 *battler, u32 battleType, void *arg) {
    Unk80186010 *context = (Unk80186010 *)arg;
    // The cast makes a copy of the pointer that the registers need. The type of the parameter may be another one.
    Unk8048DFB8 *target = (Unk8048DFB8 *)battler;
    Unk8048DFA8 *trainer = context->trainer;
    if (fn_801C38C0(target) == 0) {
        return TRUE;
    }
    if (fn_801C133C(trainer, target, battleType) == TRUE) {
        return TRUE;
    }
    if (!(Unk8048DFB8_GetMoveEffectsMask(target) & MOVE_EFFECT_PERISH_SONG) &&
        fn_80180618(trainer, target, ABILITY_SOUNDPROOF) != TRUE) {
        context->count++;
    }
    return TRUE;
}

// TODO Counts the battlers of the other trainers that Perish Song would reach.
u16 fn_801860C4(Unk8048DFA8 *trainer) {
    Unk80186010 context;
    context.trainer = trainer;
    context.count = 0;
    fn_801BFAE0(NULL, fn_80186010, &context, 0);
    return context.count;
}

// TODO Whether a move hits a battler that one of the semi-invulnerable moves hides.
u32 fn_8018610C(Unk8048DFA8 *trainer, u32 moveEffectsMask, u32 move) {
    u16 effect = fn_801C6728(move);
    if (moveEffectsMask == MOVE_EFFECT_AIRBORNE &&
        (effect == BATTLE_EFFECT_FLINCH_DOUBLE_DAMAGE_FLY_OR_BOUNCE ||
         effect == BATTLE_EFFECT_DOUBLE_DAMAGE_FLY_OR_BOUNCE || effect == BATTLE_EFFECT_THUNDER ||
         effect == BATTLE_EFFECT_HIT_FLY)) {
        return TRUE;
    }
    if (moveEffectsMask == MOVE_EFFECT_UNDERGROUND && effect == BATTLE_EFFECT_DOUBLE_DAMAGE_DIG) {
        return TRUE;
    }
    if (moveEffectsMask == MOVE_EFFECT_UNDERWATER && (move == MOVE_SURF || move == MOVE_WHIRLPOOL)) {
        return TRUE;
    }
    if (moveEffectsMask == MOVE_EFFECT_SHADOW_FORCE) {
        return TRUE;
    }
    return effect == BATTLE_EFFECT_NEXT_ATTACK_ALWAYS_HITS;
}

// By Unk8048DFB8::_84C and by the numbers of fn_8017E3F4
/* 0x804211E0 */ Unk804211E0 lbl_804211E0[76] = {
    {0, 0, fn_80187F54, fn_80187868},
    {2, 0, fn_80187F5C, fn_80187868},
    {2, 0, fn_80188330, fn_80187868},
    {2, 0, fn_80188730, fn_80187868},
    {2, 0, fn_80188AE0, fn_80187868},
    {2, 0, fn_80188EB8, fn_80187868},
    {2, 0, fn_80189294, fn_80187868},
    {2, 0, fn_80189648, fn_80187868},
    {2, 0, fn_80189978, fn_80187868},
    {2, 0, fn_80189CD4, fn_80187868},
    {2, 0, fn_80189EAC, fn_80187868},
    {2, 0, fn_8018A1C8, fn_80187868},
    {2, 0, fn_8018A8F0, fn_80187868},
    {2, 0, fn_8018AC84, fn_80187868},
    {2, 0, fn_8018B230, fn_80187868},
    {2, 0, fn_8018B584, fn_80187868},
    {2, 1, fn_8018B994, fn_80187868},
    {2, 1, fn_8018BF30, fn_80187868},
    {2, 1, fn_8018C510, fn_80187868},
    {1, 0, fn_8018CB34, fn_80187868},
    {2, 0, fn_801927B0, fn_80187BAC},
    {2, 0, fn_8019306C, fn_80187D38},
    {2, 0, fn_8018CEB8, fn_80187868},
    {2, 0, fn_8018D0E8, fn_80187868},
    {2, 0, fn_8018D880, fn_80187870},
    {2, 0, fn_8018DDD8, fn_80187868},
    {2, 1, fn_8018E3A0, fn_80187868},
    {2, 1, fn_8018EAC0, fn_80187868},
    {2, 1, fn_8018F1B4, fn_80187868},
    {2, 0, fn_8018F824, fn_80187A60},
    {2, 0, fn_8018FE38, fn_80187868},
    {2, 0, fn_801900C4, fn_80187868},
    {2, 1, fn_8019024C, fn_80187868},
    {2, 0, fn_80190748, fn_80187868},
    {2, 1, fn_80190B28, fn_80187868},
    {2, 1, fn_80191088, fn_80187868},
    {2, 1, fn_8019153C, fn_80187868},
    {2, 0, fn_80191B00, fn_80187868},
    {2, 0, fn_80191F40, fn_80187868},
    {1, 0, fn_801922A4, fn_80187868},
    {1, 0, fn_801925A8, fn_80187868},
    {1, 0, fn_8018D54C, fn_80187868},
    {1, 0, fn_8018DB64, fn_80187868},
    {1, 0, fn_8018FBE4, fn_80187A60},
    {2, 0, fn_801938AC, fn_80187868},
    {2, 1, fn_80193C20, fn_80187868},
    {2, 1, fn_80194164, fn_80187868},
    {2, 1, fn_80194704, fn_80187868},
    {2, 1, fn_80194BE8, fn_80187868},
    {2, 0, fn_8019512C, fn_80187868},
    {2, 0, fn_8019591C, fn_80187868},
    {2, 0, fn_80195BE8, fn_80187868},
    {2, 0, fn_80195ED0, fn_80187868},
    {2, 0, fn_801961EC, fn_80187868},
    {2, 0, fn_80196468, fn_80187868},
    {2, 0, fn_80196790, fn_80187868},
    {2, 0, fn_80196A10, fn_80187868},
    {2, 0, fn_80196D1C, fn_80187868},
    {2, 0, fn_8019702C, fn_80187868},
    {2, 0, fn_801973F4, fn_80187868},
    {2, 0, fn_80197714, fn_80187868},
    {2, 0, fn_80197CC4, fn_80187868},
    {2, 0, fn_80197FF0, fn_80187868},
    {2, 0, fn_801982F0, fn_80187868},
    {2, 0, fn_80198584, fn_80187868},
    {2, 0, fn_8019889C, fn_80187868},
    {2, 0, fn_80198AB0, fn_80187868},
    {2, 0, fn_80198D84, fn_80187868},
    {2, 0, fn_80198FB0, fn_80187868},
    {2, 0, fn_80199338, fn_80187868},
    {2, 0, fn_80199634, fn_80187868},
    {2, 0, fn_80199920, fn_80187868},
    {2, 0, fn_80199CC8, fn_80187868},
    {2, 0, fn_80199F08, fn_80187868},
    {2, 0, fn_8019A214, fn_80187868},
    {2, 0, fn_8019A554, fn_80187868},
};

// TODO Calls the second function of the entry of lbl_804211E0 that the battler has, and clears it if that fails.
BOOL fn_801861E0(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u32 battleType) {
    Unk8048DFB8 *opponents[8];
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u32 entry = Unk8048DFB8_Get84C(battler);
    Unk801861E0 callback = lbl_804211E0[entry]._8;
    if (entry == 0) {
        return FALSE;
    }
    if (callback == NULL) {
        Unk8048DFB8_Set84C(battler, 0);
        return FALSE;
    }
    if (callback(trainer, battler, opponents, opponentCount) == FALSE) {
        Unk8048DFB8_Set84C(battler, 0);
        return FALSE;
    }
    return TRUE;
}

// TODO Calls the first function of up to four entries of lbl_804211E0 and applies the first pair of moves found.
BOOL fn_801862C4(Unk8048DFA8 *trainer, Unk8048DFB8 **battlers, u8 count, u32 battleType) {
    Unk8048DFB8 *opponents[8];
    Unk80182A74 pair;
    u16 opponentCount;
    Unk801862C4 callback;
    u8 i;
    fn_8017E9A0(trainer);
    if (trainer == NULL) {
        return FALSE;
    }
    opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    for (i = 0; i < 4; i++) {
        callback = lbl_804211E0[fn_8017E3F4(i)]._4;
        u8 chance = fn_8017E428(i);
        if (chance != 0 && callback != NULL &&
            callback(trainer, battlers, count, opponents, opponentCount, &pair, chance) == TRUE) {
            fn_80184014(trainer, &pair);
            return TRUE;
        }
    }
    return FALSE;
}

// TODO Copies into best one of the pairs of these battlers with the highest score, and returns that score.
s16 fn_801863B8(Unk80182A74 *pairs,
                u8 count,
                s32 percent,
                Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                Unk8048DFB8 **opponents,
                Unk80182A74 *best,
                s8 arg7) {
    s16 scores[64];
    u8 bestIndexes[64];
    s16 bestScore = 0;
    u8 i;
    u8 bestCount;
    for (i = 0; i < count; i++) {
        Unk80182A74 *pair;
        if (pairs == NULL) {
            continue;
        }
        pair = &pairs[i];
        if (((pair->battlers[0] == battlers[0] || pair->battlers[0] == battlers[1]) &&
             pair->battlers[1] == battlers[0]) ||
            pair->battlers[1] == battlers[1]) {
            scores[i] = fn_801868AC(trainer, opponents, pair, percent, arg7);
            if (bestScore < scores[i]) {
                bestIndexes[0] = i;
                bestScore = scores[i];
                bestCount = 1;
            } else if (bestScore == scores[i] && bestScore > 0) {
                bestIndexes[bestCount++] = i;
            }
        }
        fn_801859DC(best, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    }
    return bestScore;
}

// TODO fn_801868AC with the arguments in another order; battlers is not read.
s16 fn_801864F8(
    Unk80182A74 *pair, s32 percent, Unk8048DFA8 *trainer, Unk8048DFB8 **battlers, Unk8048DFB8 **opponents, s8 arg5) {
    return fn_801868AC(trainer, opponents, pair, percent, arg5);
}

/* 0x80421570 */ u16 lbl_80421570[6] = {
    MOVE_SING,
    MOVE_SLEEP_POWDER,
    MOVE_HYPNOSIS,
    MOVE_LOVELY_KISS,
    MOVE_SPORE,
    MOVE_GRASS_WHISTLE,
};
/* 0x8063D630 */ u16 lbl_8063D630[3] = {MOVE_POISON_POWDER, MOVE_POISON_GAS, MOVE_TOXIC};
/* 0x8063D636 */ u16 lbl_8063D636[4] = {MOVE_SUPERSONIC, MOVE_CONFUSE_RAY, MOVE_SWEET_KISS, MOVE_TEETER_DANCE};
/* 0x8063D63E */ u16 lbl_8063D63E[3] = {MOVE_STUN_SPORE, MOVE_THUNDER_WAVE, MOVE_GLARE};
/* 0x8063D644 */ u16 lbl_8063D644[1] = {MOVE_WILL_O_WISP};

// TODO Lowers the score of a pair whose moves only give a status that the targets have or cannot have.
void fn_80186514(Unk8048DFA8 *trainer, Unk8048DFB8 **opponents, Unk80182A74 *pair, s16 *score, u32 kind) {
    u16 moves[20];
    u16 abilities[2];
    u8 i;
    u8 m;
    u8 j;
    u8 n;
    s16 newScore = *score;
    u8 moveCount;
    u8 k;
    u8 immuneCount;
    u8 abilityCount;
    u32 volatileStatusMask = 0;
    switch (kind) {
        case UNK_80186514_SLEEP:
            moveCount = 6;
            for (i = 0; i < moveCount; i++) {
                moves[i] = lbl_80421570[i];
            }
            abilities[0] = ABILITY_INSOMNIA;
            abilities[1] = ABILITY_VITAL_SPIRIT;
            abilityCount = 2;
            break;
        case UNK_80186514_PARALYSIS:
            moveCount = 3;
            for (i = 0; i < moveCount; i++) {
                moves[i] = lbl_8063D63E[i];
            }
            abilities[0] = ABILITY_LIMBER;
            abilityCount = 1;
            break;
        case UNK_80186514_CONFUSION:
            moveCount = 4;
            for (i = 0; i < moveCount; i++) {
                moves[i] = lbl_8063D636[i];
            }
            abilities[0] = ABILITY_OWN_TEMPO;
            volatileStatusMask = kind;
            abilityCount = 1;
            break;
        case UNK_80186514_POISON:
            moveCount = 3;
            for (i = 0; i < moveCount; i++) {
                moves[i] = lbl_8063D630[i];
            }
            abilities[0] = ABILITY_IMMUNITY;
            abilityCount = 1;
            break;
        case UNK_80186514_BURN:
            moveCount = 1;
            for (i = 0; i < moveCount; i++) {
                moves[i] = lbl_8063D644[i];
            }
            abilities[0] = ABILITY_WATER_VEIL;
            abilityCount = 1;
            break;
    }
    for (i = 0; i < 2; i++) {
        if (pair->battlers[i] == NULL) {
            continue;
        }
        for (j = 0; j < moveCount; j++) {
            if (pair->moves[i] != moves[j]) {
                continue;
            }
            switch (pair->_16[i]) {
                case 3: break;
                case 0:
                case 1:
                    if (pair->targets[i] == NULL) {
                        break;
                    }
                    if (volatileStatusMask != 0) {
                        if (fn_80180E1C(trainer, pair->targets[i], volatileStatusMask) == TRUE) {
                            newScore = 0;
                        }
                    } else if (fn_80180DC0(trainer, pair->targets[i], kind) == TRUE) {
                        newScore = 0;
                    }
                    for (k = 0; k < abilityCount; k++) {
                        if (fn_80182848(trainer, pair->targets[i], abilities[k]) >= 1) {
                            newScore = 0;
                        }
                    }
                    break;
                case 2:
                    immuneCount = 0;
                    for (n = 0; n < 2; n++) {
                        if (opponents[n] == NULL) {
                            continue;
                        }
                        if (volatileStatusMask != 0) {
                            if (fn_80180E1C(trainer, opponents[n], volatileStatusMask) == TRUE) {
                                immuneCount++;
                                break;
                            }
                        } else if (fn_80180DC0(trainer, opponents[n], kind) == TRUE) {
                            immuneCount++;
                            break;
                        }
                        for (m = 0; m < abilityCount; m++) {
                            // The index is that of the move, not that of the opponent.
                            if (fn_80182848(trainer, opponents[i], abilities[m]) >= 1) {
                                immuneCount++;
                                break;
                            }
                        }
                    }
                    if (immuneCount >= 2) {
                        newScore = 0;
                    } else if (immuneCount == 1) {
                        newScore *= 0.5;
                    }
                    break;
            }
        }
    }
    *score = newScore;
}

// The moves that raise a stage of their user
/* 0x8042157C */ Unk8042157C lbl_8042157C[16] = {
    {    MOVE_MEDITATE,     BATTLE_STAT_ATTACK, 1},
    {     MOVE_SHARPEN,     BATTLE_STAT_ATTACK, 1},
    {        MOVE_HOWL,     BATTLE_STAT_ATTACK, 1},
    {      MOVE_HARDEN,    BATTLE_STAT_DEFENSE, 1},
    {    MOVE_WITHDRAW,    BATTLE_STAT_DEFENSE, 1},
    {      MOVE_GROWTH,  BATTLE_STAT_SP_ATTACK, 1},
    { MOVE_DOUBLE_TEAM,    BATTLE_STAT_EVASION, 1},
    {MOVE_SWORDS_DANCE,     BATTLE_STAT_ATTACK, 2},
    {     MOVE_BARRIER,    BATTLE_STAT_DEFENSE, 2},
    {  MOVE_ACID_ARMOR,    BATTLE_STAT_DEFENSE, 2},
    {MOVE_IRON_DEFENSE,    BATTLE_STAT_DEFENSE, 2},
    {     MOVE_AGILITY,      BATTLE_STAT_SPEED, 2},
    { MOVE_ROCK_POLISH,      BATTLE_STAT_SPEED, 2},
    {   MOVE_TAIL_GLOW,  BATTLE_STAT_SP_ATTACK, 2},
    {  MOVE_NASTY_PLOT,  BATTLE_STAT_SP_ATTACK, 2},
    {     MOVE_AMNESIA, BATTLE_STAT_SP_DEFENSE, 2},
};

// The moves that lower a stage of their targets
/* 0x804215DC */ Unk8042157C lbl_804215DC[16] = {
    {        MOVE_GROWL,     BATTLE_STAT_ATTACK, 1},
    {    MOVE_TAIL_WHIP,    BATTLE_STAT_DEFENSE, 1},
    {         MOVE_LEER,    BATTLE_STAT_DEFENSE, 1},
    {  MOVE_STRING_SHOT,      BATTLE_STAT_SPEED, 1},
    {  MOVE_SAND_ATTACK,   BATTLE_STAT_ACCURACY, 1},
    { MOVE_SMOKE_SCREEN,   BATTLE_STAT_ACCURACY, 1},
    {      MOVE_KINESIS,   BATTLE_STAT_ACCURACY, 1},
    {        MOVE_FLASH,   BATTLE_STAT_ACCURACY, 1},
    {  MOVE_SWEET_SCENT,    BATTLE_STAT_EVASION, 1},
    {        MOVE_CHARM,     BATTLE_STAT_ATTACK, 2},
    {MOVE_FEATHER_DANCE,     BATTLE_STAT_ATTACK, 2},
    {      MOVE_SCREECH,    BATTLE_STAT_DEFENSE, 2},
    { MOVE_COTTON_SPORE,      BATTLE_STAT_SPEED, 2},
    {   MOVE_SCARY_FACE,      BATTLE_STAT_SPEED, 2},
    {   MOVE_FAKE_TEARS,  BATTLE_STAT_SP_ATTACK, 2},
    {  MOVE_METAL_SOUND, BATTLE_STAT_SP_DEFENSE, 2},
};

// The table comes before the lists in the file.
extern u8 lbl_80421708[9];
extern u8 lbl_80421711[11];
extern u8 lbl_8042171C[11];
extern u8 lbl_80421727[11];
extern u8 lbl_8063D646[5];
extern u8 lbl_8063D64B[5];
extern u8 lbl_8063D650[5];
extern u8 lbl_8063D655[7];
extern u8 lbl_8063D65C[5];
extern u8 lbl_8063D661[3];
extern u8 lbl_8063D664[5];
extern u8 lbl_8063D669[5];
extern u8 lbl_8063D66E[7];
extern u8 lbl_8063D675[7];
extern u8 lbl_8063D67C[5];
extern u8 lbl_8063D681[5];
extern u8 lbl_8063D686[7];
extern u8 lbl_8063D68D[7];
extern u8 lbl_8063D694[3];

// By Unk8063F24C::_C
/* 0x8042163C */ Unk8042163C lbl_8042163C[17] = {
    {0,                 {NULL, NULL}},
    {0,         {lbl_8063D646, NULL}},
    {0, {lbl_8063D64B, lbl_8063D650}},
    {0,         {lbl_80421708, NULL}},
    {0,         {lbl_8063D655, NULL}},
    {0,         {lbl_8063D661, NULL}},
    {0,         {lbl_8063D664, NULL}},
    {1, {lbl_8063D669, lbl_8063D669}},
    {0, {lbl_8063D66E, lbl_8063D675}},
    {1, {lbl_8063D67C, lbl_8063D67C}},
    {0, {lbl_8063D681, lbl_8063D681}},
    {0, {lbl_8063D686, lbl_8063D686}},
    {1, {lbl_80421711, lbl_8042171C}},
    {0,         {lbl_80421727, NULL}},
    {0,         {lbl_8063D68D, NULL}},
    {0,         {lbl_8063D694, NULL}},
    {0,         {lbl_8063D65C, NULL}},
};

/* 0x80421708 */ u8 lbl_80421708[9] = {1, 3, 2, 3, 3, 3, 4, 3, 6};
/* 0x80421711 */ u8 lbl_80421711[11] = {4, 4, 3, 5, 2, 5, 4, 5, 4, 5, 6};
/* 0x8042171C */ u8 lbl_8042171C[11] = {1, 5, 3, 4, 3, 3, 3, 3, 3, 3, 6};
/* 0x80421727 */ u8 lbl_80421727[11] = {1, 5, 1, 5, 1, 5, 1, 5, 2, 5, 6};
/* 0x8063D646 */ u8 lbl_8063D646[5] = {1, 3, 2, 3, 7};
/* 0x8063D64B */ u8 lbl_8063D64B[5] = {1, 5, 1, 5, 6};
/* 0x8063D650 */ u8 lbl_8063D650[5] = {1, 5, 2, 5, 6};
/* 0x8063D655 */ u8 lbl_8063D655[7] = {1, 5, 2, 3, 3, 3, 6};
/* 0x8063D65C */ u8 lbl_8063D65C[5] = {1, 4, 2, 3, 6};
/* 0x8063D661 */ u8 lbl_8063D661[3] = {1, 3, 7};
/* 0x8063D664 */ u8 lbl_8063D664[5] = {1, 3, 2, 5, 6};
/* 0x8063D669 */ u8 lbl_8063D669[5] = {1, 5, 2, 5, 7};
/* 0x8063D66E */ u8 lbl_8063D66E[7] = {1, 5, 2, 5, 3, 5, 6};
/* 0x8063D675 */ u8 lbl_8063D675[7] = {1, 5, 2, 5, 2, 5, 6};
/* 0x8063D67C */ u8 lbl_8063D67C[5] = {1, 5, 2, 5, 7};
/* 0x8063D681 */ u8 lbl_8063D681[5] = {1, 5, 2, 5, 6};
/* 0x8063D686 */ u8 lbl_8063D686[7] = {1, 5, 2, 5, 3, 5, 7};
/* 0x8063D68D */ u8 lbl_8063D68D[7] = {1, 5, 2, 5, 3, 5, 7};
/* 0x8063D694 */ u8 lbl_8063D694[3] = {1, 2, 6};

// TODO Lowers the score of a pair whose moves do not work on their targets, by fn_801846D4.
inline void lowerScoreOfUselessMoves(Unk8048DFA8 *trainer, Unk8048DFB8 **opponents, Unk80182A74 *pair, s16 *score) {
    u8 i;
    s16 newScore = *score;
    u8 j;
    u8 uselessCount;
    for (i = 0; i < 2; i++) {
        if (pair->battlers[i] == NULL || fn_801C65B4(pair->moves[i], 1) != TRUE) {
            continue;
        }
        switch (pair->_16[i]) {
            case 3: break;
            case 0:
            case 1:
                if (pair->targets[i] != NULL &&
                    fn_801846D4(trainer, pair->battlers[i], pair->targets[i], pair->moves[i]) == 0) {
                    newScore = 0;
                }
                break;
            case 2:
                uselessCount = 0;
                for (j = 0; j < 2; j++) {
                    if (opponents[j] != NULL &&
                        fn_801846D4(trainer, pair->battlers[i], opponents[j], pair->moves[i]) == 0) {
                        uselessCount++;
                        break;
                    }
                }
                if (uselessCount >= 2) {
                    newScore = 0;
                } else if (uselessCount == 1) {
                    newScore *= 0.5;
                }
                break;
        }
    }
    *score = newScore;
}

// TODO Clears the score of a pair whose moves lower a stage that cannot go lower.
inline void lowerScoreOfStageDrops(Unk8048DFA8 *trainer, Unk8048DFB8 **opponents, Unk80182A74 *pair, s16 *score) {
    u16 abilities[3];
    s16 newScore = *score;
    u8 i;
    u8 j;
    u8 m;
    u8 abilityCount;
    u8 stage;
    u8 k;
    abilities[0] = ABILITY_CLEAR_BODY;
    abilities[1] = ABILITY_WHITE_SMOKE;
    for (i = 0; i < 2; i++) {
        if (pair->battlers[i] == NULL) {
            continue;
        }
        for (j = 0; j < 16; j++) {
            if (pair->moves[i] != lbl_804215DC[j].move) {
                continue;
            }
            switch (pair->_16[i]) {
                case 3: break;
                case 0:
                case 1:
                    if (pair->targets[i] == NULL) {
                        break;
                    }
                    switch (lbl_804215DC[j].stat) {
                        case BATTLE_STAT_ATTACK:
                            stage = fn_801817D0(trainer, pair->targets[i]);
                            abilities[2] = ABILITY_HYPER_CUTTER;
                            abilityCount = 3;
                            break;
                        case BATTLE_STAT_DEFENSE:
                            stage = fn_801817F0(trainer, pair->targets[i]);
                            abilityCount = 2;
                            break;
                        case BATTLE_STAT_SPEED:
                            stage = fn_80181850(trainer, pair->targets[i]);
                            abilityCount = 2;
                            break;
                        case BATTLE_STAT_SP_ATTACK:
                            stage = fn_80181810(trainer, pair->targets[i]);
                            abilityCount = 2;
                            break;
                        case BATTLE_STAT_SP_DEFENSE:
                            stage = fn_80181830(trainer, pair->targets[i]);
                            abilityCount = 2;
                            break;
                        case BATTLE_STAT_ACCURACY:
                            stage = fn_80181858(trainer, pair->targets[i]);
                            abilities[2] = ABILITY_KEEN_EYE;
                            abilityCount = 3;
                            break;
                        case BATTLE_STAT_EVASION:
                            stage = fn_80181878(trainer, pair->targets[i]);
                            abilityCount = 2;
                            break;
                    }
                    if (stage - (lbl_804215DC[j].stages - 1) <= 0) {
                        newScore = 0;
                    }
                    for (k = 0; k < abilityCount; k++) {
                        if (fn_80182848(trainer, pair->targets[i], abilities[k]) >= 1) {
                            newScore = 0;
                        }
                    }
                    break;
                case 2:
                    for (k = 0; k < 2; k++) {
                        if (opponents[k] == NULL) {
                            continue;
                        }
                        switch (lbl_804215DC[j].stat) {
                            case BATTLE_STAT_ATTACK:
                                stage = fn_801817D0(trainer, opponents[k]);
                                abilities[2] = ABILITY_HYPER_CUTTER;
                                abilityCount = 3;
                                break;
                            case BATTLE_STAT_DEFENSE:
                                stage = fn_801817F0(trainer, opponents[k]);
                                abilityCount = 2;
                                break;
                            case BATTLE_STAT_SPEED:
                                stage = fn_80181850(trainer, opponents[k]);
                                abilityCount = 2;
                                break;
                            case BATTLE_STAT_SP_ATTACK:
                                stage = fn_80181810(trainer, opponents[k]);
                                abilityCount = 2;
                                break;
                            case BATTLE_STAT_SP_DEFENSE:
                                stage = fn_80181830(trainer, opponents[k]);
                                abilityCount = 2;
                                break;
                            case BATTLE_STAT_ACCURACY:
                                stage = fn_80181858(trainer, opponents[k]);
                                abilities[2] = ABILITY_KEEN_EYE;
                                abilityCount = 3;
                                break;
                            case BATTLE_STAT_EVASION:
                                stage = fn_80181878(trainer, opponents[k]);
                                abilityCount = 2;
                                break;
                        }
                        if (stage - (lbl_804215DC[j].stages - 1) <= 0) {
                            newScore = 0;
                        }
                        for (m = 0; m < abilityCount; m++) {
                            // The abilities are those of the target of the move, not of each opponent.
                            if (fn_80182848(trainer, pair->targets[i], abilities[m]) >= 1) {
                                newScore = 0;
                            }
                        }
                    }
                    break;
            }
        }
    }
    *score = newScore;
}

// TODO Clears the score of a pair whose moves raise a stage that cannot go higher.
inline void lowerScoreOfStageRises(Unk8048DFA8 *trainer, Unk80182A74 *pair, s16 *score) {
    s16 newScore = *score;
    u8 stage;
    u8 i;
    u8 j;
    for (i = 0; i < 2; i++) {
        if (pair->battlers[i] == NULL) {
            continue;
        }
        for (j = 0; j < 16; j++) {
            if (pair->moves[i] != lbl_8042157C[j].move || pair->battlers[i] == NULL) {
                continue;
            }
            switch (lbl_8042157C[j].stat) {
                case BATTLE_STAT_ATTACK:     stage = fn_801817D0(trainer, pair->battlers[i]); break;
                case BATTLE_STAT_DEFENSE:    stage = fn_801817F0(trainer, pair->battlers[i]); break;
                case BATTLE_STAT_SPEED:      stage = fn_80181850(trainer, pair->battlers[i]); break;
                case BATTLE_STAT_SP_ATTACK:  stage = fn_80181810(trainer, pair->battlers[i]); break;
                case BATTLE_STAT_SP_DEFENSE: stage = fn_80181830(trainer, pair->battlers[i]); break;
                case BATTLE_STAT_ACCURACY:   stage = fn_80181858(trainer, pair->battlers[i]); break;
                case BATTLE_STAT_EVASION:    stage = fn_80181878(trainer, pair->battlers[i]); break;
            }
            if (stage + lbl_8042157C[j].stages > 12) {
                newScore = 0;
            }
        }
    }
    *score = newScore;
}

// TODO Rates a pair of moves.
s16 fn_801868AC(Unk8048DFA8 *trainer, Unk8048DFB8 **opponents, Unk80182A74 *pair, s32 percent, s32 arg4) {
    Unk8048DFB8 *activeOpponents[8];
    s16 score;
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, activeOpponents, FALSE, TRUE);
    u8 i;
    u8 j;
    score = (u8)(percent * ((pair->_18[0] + pair->_18[1]) / 2) / 100);
    lowerScoreOfUselessMoves(trainer, opponents, pair, &score);
    fn_80186514(trainer, opponents, pair, &score, UNK_80186514_SLEEP);
    fn_80186514(trainer, opponents, pair, &score, UNK_80186514_PARALYSIS);
    fn_80186514(trainer, opponents, pair, &score, UNK_80186514_CONFUSION);
    fn_80186514(trainer, opponents, pair, &score, UNK_80186514_POISON);
    fn_80186514(trainer, opponents, pair, &score, UNK_80186514_BURN);
    lowerScoreOfStageDrops(trainer, opponents, pair, &score);
    lowerScoreOfStageRises(trainer, pair, &score);
    if (score <= 0) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        s32 damage;
        if (opponentCount >= 2) {
            if (pair->battlers[i] == NULL) {
                continue;
            }
            if (fn_801C65B4(pair->moves[i], 1) == TRUE) {
                s16 firstScore = fn_801848F4(trainer, pair->battlers[i], activeOpponents[0], arg4, FALSE, -1, -1);
                s16 secondScore = fn_801848F4(trainer, pair->battlers[i], activeOpponents[1], arg4, FALSE, -1, -1);
                switch (pair->_16[i]) {
                    case 0: score += firstScore - secondScore; break;
                    case 1: score += secondScore - firstScore; break;
                }
            }
        }
        damage = 0;
        for (j = 0; j < 2; j++) {
            damage += pair->_1C[j][i];
        }
        if (pair->targets[i] != NULL) {
            u16 curHP = Unk8017DB9C_GetCurHP(fn_801C3AC8(pair->targets[i]));
            if (curHP != 0) {
                score += damage * 100 / curHP / 10;
            }
        }
    }
    if (score < 0) {
        score = 0;
    }
    return score;
}

// TODO A score of 50 changed by which of the slowest battlers and which of the fastest ones moves first.
s16 fn_80187060(Unk8048DFB8 **battlers, u16 count, Unk8048DFB8 **opponents, u16 opponentCount) {
    s16 score = 50;
    Unk8048DFB8 *fastest = NULL;
    Unk8048DFB8 *slowest = NULL;
    Unk8048DFB8 *fastestOpponent = NULL;
    Unk8048DFB8 *slowestOpponent = NULL;
    u8 i;
    for (i = 0; i < count; i++) {
        if (battlers[i] == NULL && battlers[fn_80187F34(i)] != NULL) {
            fastest = battlers[fn_80187F34(i)];
            slowest = battlers[fn_80187F34(i)];
        } else if (battlers[i] != NULL && battlers[fn_80187F34(i)] == NULL) {
            fastest = battlers[i];
            slowest = battlers[i];
        } else if (fn_801BF6F0(NULL, battlers[i], battlers[fn_80187F34(i)], FALSE) == TRUE) {
            fastest = battlers[i];
            slowest = battlers[fn_80187F34(i)];
        } else {
            fastest = battlers[fn_80187F34(i)];
            slowest = battlers[i];
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (opponents[i] == NULL && opponents[fn_80187F34(i)] != NULL) {
            fastestOpponent = opponents[fn_80187F34(i)];
            slowestOpponent = opponents[fn_80187F34(i)];
        } else if (opponents[i] != NULL && opponents[fn_80187F34(i)] == NULL) {
            fastestOpponent = opponents[i];
            slowestOpponent = opponents[i];
        } else if (fn_801BF6F0(NULL, opponents[i], opponents[fn_80187F34(i)], FALSE) == TRUE) {
            fastestOpponent = opponents[i];
            slowestOpponent = opponents[fn_80187F34(i)];
        } else {
            fastestOpponent = opponents[fn_80187F34(i)];
            slowestOpponent = opponents[i];
        }
    }
    if (fn_801BF6F0(NULL, slowestOpponent, slowest, FALSE) == FALSE) {
        score = fn_8017F2A8(score, fn_801BF694(NULL, slowest), 0x4A5);
    }
    if (fn_801BF6F0(NULL, fastestOpponent, fastest, FALSE) == TRUE) {
        score = fn_8017F2A8(score, fn_801BF694(NULL, slowest), 0x4A6);
    }
    fn_801BF6F0(NULL, slowest, fastestOpponent, FALSE);
    return score;
}

// TODO Gives the battlers of a trainer their action of this turn, from lbl_8042163C.
void fn_80187348(Unk8048DFA8 *trainer, u32 battleType) {
    u8 lengths[2];
    u8 *actions[2];
    u8 entry = fn_80187570(lbl_8063F24C);
    s32 turn = fn_803C9110();
    u8 action;
    u8 i;
    u8 j;
    lengths[0] = 0;
    lengths[1] = 0;
    actions[0] = lbl_8042163C[entry].actions[0];
    actions[1] = lbl_8042163C[entry].actions[1];
    for (i = 0; i < 2; i++) {
        if (actions[i] == NULL) {
            continue;
        }
        for (j = 0; j < 10; j++) {
            lengths[i]++;
            action = actions[i][j];
            if (action == 6 || action == 7) {
                break;
            }
        }
    }
    for (i = 0; i < 2; i++) {
        Unk8048DFB8 *battler = fn_801C1C00(trainer, i);
        s32 last;
        u8 current;
        u8 lastAction;
        u8 action;
        u8 target;
        if (Unk8048DFB8_Get84D(battler) == 6) {
            continue;
        }
        Unk8048DFB8_Set84E(battler, 0);
        if (actions[i] == NULL) {
            continue;
        }
        last = lengths[i] - 1;
        if ((turn - 1) * 2 < last) {
            current = (turn - 1) * 2;
        } else if (last == (turn - 1) * 2) {
            current = (turn - 1) * 2;
            lastAction = actions[i][current];
            if (lastAction == 6) {
                Unk8048DFB8_Set84D(battler, 6);
                continue;
            }
            if (lastAction == 7) {
                current = (turn - 1) * 2 % last;
            }
        } else {
            current = (turn - 1) * 2 % last;
        }
        action = actions[i][current];
        target = actions[i][current + 1];
        switch (action) {
            case 6:
            case 7: break;
            case 0: Unk8048DFB8_Set84D(battler, 6); break;
            case 1:
            case 2:
            case 3:
            case 4:
            case 5: Unk8048DFB8_Set84D(battler, action); break;
        }
        switch (target) {
            case 0: Unk8048DFB8_Set84D(battler, 6); break;
            case 1:
            case 2:
            case 3:
            case 4:
            case 5: Unk8048DFB8_Set84E(battler, target); break;
        }
    }
}

u8 fn_80187570(Unk8063F24C *arg0) {
    if (arg0 == NULL) {
        return 0;
    }
    return arg0->_C;
}

// TODO Returns the move of a battler that a number of lbl_8042163C stands for.
u16 fn_80187588(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, s32 arg2) {
    switch (arg2) {
        case 1:
        case 2:
        case 3:
        case 4: {
            Unk8017DB9C *mon = fn_801C3AC8(battler);
            if (mon == NULL) {
                return MOVE_NONE;
            }
            return Unk8017D170_GetMove(Unk8017DB9C_GetMoveSlot(mon, arg2 - 1));
        }
        default: return MOVE_NONE;
    }
}

// TODO Returns the target that a number of lbl_8042163C stands for.
Unk8048DFB8 *fn_80187614(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, s32 arg2) {
    Unk8048DFB8 *target;
    switch (arg2) {
        case 1:  target = battler; break;
        case 2:  target = (Unk8048DFB8 *)fn_801C0AAC(UNK_801C0AAC_PARTNER_BATTLER, battler); break;
        case 3:  target = (Unk8048DFB8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE_FIRST_BATTLER, battler); break;
        case 4:  target = (Unk8048DFB8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE_SECOND_BATTLER, battler); break;
        default: target = NULL; break;
    }
    return target;
}

// TODO Whether a move can work and hit.
u32 fn_80187694(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u32 move, Unk8048DFB8 *target) {
    Unk801C67D8 canWork = fn_801C67D8(move);
    if (trainer == NULL) {
        return FALSE;
    }
    if (battler == NULL) {
        return FALSE;
    }
    if (target == NULL) {
        return FALSE;
    }
    if (canWork(trainer, battler, move, target) == FALSE) {
        return FALSE;
    }
    if (fn_801C44A4(target) == TRUE) {
        return FALSE;
    }
    return fn_80182D00(trainer, battler, move) != 0;
}
