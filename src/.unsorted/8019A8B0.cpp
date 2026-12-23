#include ".unsorted/8019A8B0.hpp"

#include ".unsorted/8017E954.hpp"
#include ".unsorted/8019BEC4.hpp"
#include ".unsorted/801BF200.hpp"
#include ".unsorted/8038F1CC.hpp"
#include "ds/battle/battle_constants.hpp"
#include "ds/constants/abilities.hpp"
#include "ds/constants/moves.hpp"
#include "ds/constants/types.hpp"
#include "ds/move_table.hpp"
#include "gs/GSmath.hpp"

#include "common.hpp"

extern Unk8063F248 *lbl_8063F248;

// Advances the random seed and returns its high half.
inline u16 randomNumber() {
    u32 *seed = GSmath::getRandSeed();
    *seed = *seed * 0x343FD + 0x269EC3;
    return *seed >> 16;
}

// Returns a random number between -range and range.
inline s32 randomDelta(u8 range) {
    u16 count = range * 2 + 1;
    if (count != 0) {
        return randomNumber() % count - range;
    }
    return 0;
}

inline u32 Unk8048DFB8_GetMoveEffectsMask(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->moveEffectsMask;
}

inline u8 Unk8048DFB8_GetPerishSongTurns(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->moveEffectsData->perishSongTurns;
}

inline u8 Unk8048DFB8_GetDisabledTurns(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->moveEffectsData->disabledTurns;
}

inline u8 Unk8048DFB8_GetEncoredTurns(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->moveEffectsData->encoredTurns;
}

inline u8 Unk8048DFB8_GetTauntedTurns(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->moveEffectsData->tauntedTurns;
}

inline u16 Unk8048DFB8_GetLockedMove(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return fn_8019DE78(battler)->move;
}

inline u8 Unk8017CE00_Get070(Unk8017CE00 *member) {
    if (member == NULL) {
        return 0;
    }
    return member->_070;
}

inline Unk8017DB9C *Unk8017CE00_Get004(Unk8017CE00 *member) {
    if (member == NULL) {
        return NULL;
    }
    return &member->_004;
}

inline u16 Unk8017DB9C_GetCurHP(Unk8017DB9C *mon) {
    if (mon == NULL) {
        return 0;
    }
    return mon->curHP;
}

inline u16 Unk8017DB9C_Get60(Unk8017DB9C *mon) {
    if (mon == NULL) {
        return 0;
    }
    return mon->_60;
}

// TODO Returns the row of lbl_8063CE34._08 with the score of the first bad state of the battler, or 0
u16 fn_8019A8B0(Unk8048DFA8 *trainer, Unk8048DFB8 *battler) {
    u8 turns;
    if (Unk8048DFB8_GetVolatileStatus(battler) & VOLATILE_CONDITION_CONFUSION) {
        return 9;
    }
    if (Unk8048DFB8_GetVolatileStatus(battler) & VOLATILE_CONDITION_ATTRACT) {
        return 10;
    }
    turns = Unk8048DFB8_GetPerishSongTurns(battler);
    if ((Unk8048DFB8_GetMoveEffectsMask(battler) & MOVE_EFFECT_PERISH_SONG) && fn_80180B04(trainer, battler) == 0 &&
        turns - 1 == 0) {
        return 11;
    }
    if (Unk8048DFB8_GetVolatileStatus(battler) & VOLATILE_CONDITION_BIND) {
        return 12;
    }
    if (Unk8048DFB8_GetVolatileStatus(battler) & VOLATILE_CONDITION_NIGHTMARE) {
        return 13;
    }
    if (Unk8048DFB8_GetVolatileStatus(battler) & VOLATILE_CONDITION_CURSE) {
        return 14;
    }
    if (Unk8048DFB8_GetVolatileStatus(battler) & VOLATILE_CONDITION_FORESIGHT) {
        return 15;
    }
    if (Unk8048DFB8_GetVolatileStatus(battler) & VOLATILE_CONDITION_TORMENT) {
        return 16;
    }
    if (Unk8048DFB8_GetMoveEffectsMask(battler) & MOVE_EFFECT_LEECH_SEED) {
        return 17;
    }
    if (Unk8048DFB8_GetMoveEffectsMask(battler) & MOVE_EFFECT_LOCK_ON) {
        return 18;
    }
    if (Unk8048DFB8_GetMoveEffectsMask(battler) & MOVE_EFFECT_YAWN) {
        return 19;
    }
    if (Unk8048DFB8_GetMoveEffectsMask(battler) & MOVE_EFFECT_IMPRISON) {
        return 20;
    }
    if (Unk8048DFB8_GetMoveEffectsMask(battler) & MOVE_EFFECT_GRUDGE) {
        return 21;
    }
    if (Unk8048DFB8_GetDisabledTurns(battler) != 0) {
        return 22;
    }
    if (Unk8048DFB8_GetEncoredTurns(battler) != 0) {
        return 23;
    }
    if (Unk8048DFB8_GetTauntedTurns(battler) != 0) {
        return 24;
    }
    return 0;
}

// TODO Returns the row of lbl_8063CE34._08 with the score of a member for its ability, or 0
u16 fn_8019AB74(Unk8048DFA8 *trainer, Unk8017CE00 *member) {
    Unk8048DFB8 *battlers[8];
    u8 weather = fn_80181718(trainer, NULL, TRUE);
    // The abilities that Trace has no use for
    u16 abilities[] = {
        ABILITY_STENCH,
        ABILITY_DRIZZLE,
        ABILITY_ILLUMINATE,
        ABILITY_TRACE,
        ABILITY_SAND_STREAM,
        ABILITY_RUN_AWAY,
        ABILITY_PICKUP,
        ABILITY_TRUANT,
        ABILITY_FORECAST,
        ABILITY_DROUGHT,
    };
    u16 battlerCount = fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    u16 i;
    u16 j;
    u16 attack;
    u16 defense;
    u32 isUseless;
    if (fn_8017FB0C(trainer, member, ABILITY_INTIMIDATE) == TRUE) {
        for (i = 0; i < battlerCount; i++) {
            attack = fn_80180C68(trainer, battlers[i]);
            defense = fn_80180CA4(trainer, battlers[i]);
            if (attack >= defense) {
                return 40;
            }
        }
    }
    if (fn_8017FB0C(trainer, member, ABILITY_TRACE) == TRUE) {
        for (i = 0; i < battlerCount; i++) {
            isUseless = FALSE;
            for (j = 0; j < ARRAY_LENGTH(abilities); j++) {
                if (fn_80180618(trainer, battlers[i], abilities[j]) == TRUE) {
                    isUseless = TRUE;
                    break;
                }
            }
            if (isUseless != TRUE) {
                return 41;
            }
        }
    }
    if (weather != BATTLE_WEATHER_NONE) {
        if (fn_8017FB0C(trainer, member, ABILITY_AIR_LOCK) == TRUE) {
            return 42;
        }
        if (fn_8017FB0C(trainer, member, ABILITY_CLOUD_NINE) == TRUE) {
            return 43;
        }
    }
    return 0;
}

// TODO Returns how much a battler gains by leaving; it leaves when the score is above 0
s32 fn_8019AD6C(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u32 battleType) {
    u16 moves[28];
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    u16 speed;
    u16 moveCount;
    u16 opponentCount;
    u16 i;
    u16 move;
    u16 j;
    Unk8048DFB8 *opponent;
    u16 curHP;
    u32 isEffective;
    u32 canDefeat;
    BOOL canHit;
    u16 row;
    u16 lockedMove;
    s32 damage;
    fn_801BF694(NULL, battler);
    speed = fn_80180CE0(trainer, battler);
    moveCount = fn_801810F4(trainer, battler, moves, NULL, 1);
    opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    canDefeat = FALSE;
    canHit = FALSE;
    for (i = 0; i < opponentCount; i++) {
        opponent = opponents[i];
        if (opponent == NULL) {
            continue;
        }
        curHP = fn_80180A9C(trainer, opponent);
        for (j = 0; j < moveCount; j++) {
            move = moves[j];
            if (move == MOVE_NONE || move == MAX_MOVES) {
                continue;
            }
            isEffective = fn_8019C0D4(trainer, battler, move, opponent);
            if (isEffective == TRUE) {
                canHit = TRUE;
            }
            if (fn_80180BD8(trainer, opponent) == TRUE) {
                canHit = TRUE;
            }
            if (fn_8017F630(trainer, move, 1) != 0 && curHP < fn_8019C308(trainer, battler, move, opponent, 0) &&
                isEffective == TRUE) {
                canDefeat = TRUE;
            }
        }
    }
    if (fn_80180A10(trainer, battler) != 0) {
        score = fn_8017F244(0, -10);
    }
    if (fn_80180B04(trainer, battler) == 0) {
        score = fn_8017F244(score, 0);
    } else if (fn_80180A10(trainer, battler) != 0) {
        score = fn_8017F244(score, 0);
    }
    if (fn_801818F8(trainer, battler) == TRUE) {
        score = fn_8017F244(score, -10);
    }
    if (fn_80181944(trainer, battler) == TRUE) {
        score = fn_8017F244(score, 10);
    }
    if (!canHit) {
        score = fn_8017F244(score, 20);
    }
    if (canDefeat == TRUE) {
        score = fn_8017F244(score, -30);
    }
    if (fn_80180B04(trainer, battler) == TRUE) {
        for (i = 0; i < opponentCount; i++) {
            if (opponents[i] != NULL && fn_80180CE0(trainer, opponents[i]) > speed) {
                score = fn_8017F244(score, 0);
            }
        }
    }
    row = fn_8019A8B0(trainer, battler);
    if (row != 0) {
        score = fn_8017F244(score, lbl_8063CE34._08.fn_8038F86C(row));
    }
    for (i = 0; i < opponentCount; i++) {
        if (opponents[i] != NULL && (Unk8048DFB8_GetVolatileStatus(opponents[i]) & VOLATILE_CONDITION_MOVE_LOCKED)) {
            lockedMove = Unk8048DFB8_GetLockedMove(opponents[i]);
            damage = fn_8019C308(trainer, battler, lockedMove, opponents[i], 0);
            if (damage >= fn_801C43FC(battler, 1)) {
                score = fn_8017F244(score, 0);
            }
        }
    }
    return score;
}

// TODO Returns the member of the party that is the best to send out in place of a battler, or NULL
Unk8017CE00 *fn_8019B130(Unk8048DFA8 *trainer, u32 battleType, u32 arg2, Unk8048DFB8 *battler) {
    Unk8048DFB8 savedBattler;
    Unk8017CE00 *otherMembers[24];
    u16 moves[28];
    Unk8017CE00 *members[MAX_PARTY_SIZE];
    u32 highestSpeed;
    s32 highestTotal;
    u8 randomRange = fn_801C1B78();
    u8 hasHealingWish = FALSE;
    u8 hasLunarDance = FALSE;
    u8 weather = fn_80181718(trainer, NULL, TRUE);
    s32 scores[MAX_PARTY_SIZE] = {0};
    Unk8048DFB8 *opponents[8];
    Unk8048DFB8 *ownBattlers[8];
    u8 status;
    u16 k;
    u16 lowest60;
    u8 i;
    s32 damage;
    Unk8017CE00 *otherMember;
    u16 moveCount;
    u16 memberCount;
    u32 speed;
    Unk8048DFA8 *otherTrainer;
    u8 j;
    u16 otherMemberCount;
    Unk8048DFB8 *opponent;
    u32 canHit;
    u16 opponentCount;
    u16 type;
    s16 power;
    u32 isProtected;
    u16 row;
    s32 position;
    s32 total;
    u8 rank;
    u8 percent;
    Unk8017CE00 *member;
    s32 index;
    fn_801C5048(&savedBattler, battler);
    if (fn_801C3E94(battler, MOVE_HEALING_WISH, NULL) == TRUE) {
        hasHealingWish = TRUE;
    }
    if (fn_801C3E94(battler, MOVE_LUNAR_DANCE, NULL) == TRUE) {
        hasLunarDance = TRUE;
    }
    if (fn_801C38C0(battler) == TRUE) {
        fn_801C3E94(battler, MOVE_BATON_PASS, NULL);
    }
    memberCount = fn_801C121C(trainer, members);
    opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    otherMemberCount = fn_801C05F0(NULL, trainer, otherMembers, TRUE, TRUE);
    fn_801C03A0(lbl_8063F248, trainer, ownBattlers, TRUE, TRUE);
    if (memberCount == 0) {
        return NULL;
    }
    if (fn_801C16A0() == TRUE) {
        member = members[(u16)(randomNumber() % memberCount)];
        if (member != NULL) {
            fn_801BF5D8(NULL, member);
            return member;
        }
    }
    highestTotal = -65535;
    lowest60 = 65535;
    highestSpeed = 0;
    for (i = 0; i < memberCount; i++) {
        member = members[i];
        if (member == NULL) {
            continue;
        }
        position = Unk8017CE00_Get070(member);
        if (position < 0) {
            continue;
        }
        speed = fn_80180250(trainer, member);
        total = fn_8017FDD8(trainer, member, 2);
        u16 value = Unk8017DB9C_Get60(fn_801C3AA4(member));
        if (highestSpeed < speed) {
            highestSpeed = speed;
        }
        if (highestTotal < total) {
            highestTotal = total;
        }
        if (lowest60 > value) {
            lowest60 = value;
        }
    }
    if (fn_801C16E8() == TRUE) {
        for (i = 0; i < memberCount; i++) {
            Unk8017CE00 *candidate = members[i];
            if (candidate == NULL) {
                continue;
            }
            position = Unk8017CE00_Get070(candidate);
            if (position < 0) {
                continue;
            }
            fn_801BF5D8(NULL, candidate);
            if (lowest60 >= Unk8017DB9C_Get60(fn_801C3AA4(candidate))) {
                fn_801BF5D8(NULL, candidate);
                return candidate;
            }
        }
    }
    for (i = 0; i < memberCount; i++) {
        member = members[i];
        if (member == NULL) {
            continue;
        }
        position = Unk8017CE00_Get070(member);
        if (position < 0) {
            continue;
        }
        fn_801BF5D8(NULL, member);
        fn_801C36D4(battler, member, 0);
        moveCount = fn_801810F4(trainer, battler, moves, NULL, 1);
        canHit = FALSE;
        for (j = 0; j < opponentCount; j++) {
            opponent = opponents[j];
            if (opponent == NULL) {
                continue;
            }
            for (k = 0; k < moveCount; k++) {
                if (moves[k] == MOVE_NONE || moves[k] == MAX_MOVES) {
                    continue;
                }
                if (fn_8019C0D4(trainer, battler, moves[k], opponent) == TRUE) {
                    canHit = TRUE;
                    break;
                }
            }
            if (canHit == TRUE) {
                break;
            }
        }
        fn_801C5048(battler, &savedBattler);
        moveCount = fn_80180ED4(trainer, member, moves, NULL, 1);
        rank = fn_801803D8(trainer, member);
        if (rank == 1) {
            scores[i] = fn_8017F2A8(scores[i], trainer, 29);
        }
        if (rank == 2) {
            scores[i] = fn_8017F2A8(scores[i], trainer, 30);
        }
        if (rank == 3) {
            scores[i] = fn_8017F2A8(scores[i], trainer, 31);
        }
        for (j = 0; j < 2; j++) {
            u32 moveType = fn_801C1AD0(j);
            if (moveType != TYPE_MYSTERY && fn_8017FC1C(trainer, member, moveType) == TRUE) {
                percent = fn_801C1AF8(j);
                scores[i] = fn_8017F2F0(scores[i], percent, trainer, 32);
            }
        }
        if (fn_8017FEE0(trainer, member) == TRUE) {
            scores[i] = fn_8017F2A8(scores[i], trainer, 33);
        }
        if (canHit == FALSE) {
            scores[i] = fn_8017F2A8(scores[i], trainer, 34);
        }
        if (highestSpeed <= fn_80180250(trainer, member)) {
            scores[i] = fn_8017F2A8(scores[i], trainer, 36);
        }
        if (highestTotal <= fn_8017FDD8(trainer, member, 2)) {
            scores[i] = fn_8017F2A8(scores[i], trainer, 35);
        }
        for (j = 0; j < opponentCount; j++) {
            opponent = opponents[j];
            if (opponent == NULL) {
                continue;
            }
            for (k = 0; k < moveCount; k++) {
                u16 move = moves[k];
                if (move == MOVE_NONE) {
                    continue;
                }
                u32 moveType = fn_8017F464(trainer, move, battler);
                if (moveType == TYPE_MYSTERY || fn_8017F630(trainer, move, 1) == 0) {
                    continue;
                }
                power = fn_8017F5C8(trainer, battler, move);
                if (fn_801808E8(trainer, opponent, moveType, power) == TYPE_EFFECTIVENESS_SUPER) {
                    scores[i] = fn_8017F2A8(scores[i], trainer, 37);
                }
            }
        }
        for (j = 0; j < opponentCount; j++) {
            opponent = opponents[j];
            if (opponent == NULL) {
                continue;
            }
            u16 opponentMoveCount = fn_801810F4(trainer, opponent, moves, NULL, 0);
            for (k = 0; k < opponentMoveCount; k++) {
                u16 move = moves[k];
                if (move == MOVE_NONE) {
                    continue;
                }
                u32 moveType = fn_8017F464(trainer, move, opponent);
                if (moveType == TYPE_MYSTERY || fn_8017F630(trainer, move, 1) == 0) {
                    continue;
                }
                power = fn_8017F5C8(trainer, battler, move);
                if (fn_8017FD08(trainer, member, moveType, power) == TYPE_EFFECTIVENESS_SUPER) {
                    scores[i] = fn_8017F2A8(scores[i], trainer, 38);
                }
            }
        }
        if (fn_801C16C4() == TRUE) {
            for (type = 0; type < TYPE_DARK + 1; type++) {
                if (type == TYPE_MYSTERY || fn_8017FD08(trainer, member, type, 1) != TYPE_EFFECTIVENESS_SUPER) {
                    continue;
                }
                for (j = 0; j < otherMemberCount; j++) {
                    otherMember = otherMembers[j];
                    if (otherMember == NULL) {
                        continue;
                    }
                    otherTrainer = fn_801BF5D8(NULL, otherMember);
                    if (otherTrainer == NULL) {
                        continue;
                    }
                    status = fn_801C106C(otherTrainer, otherMember);
                    if (status != UNK_801C106C_UNAVAILABLE && (status == UNK_801C106C_IN_BATTLE || status == 3) &&
                        fn_8017FD08(trainer, otherMember, type, 1) == TYPE_EFFECTIVENESS_SUPER) {
                        scores[i] = fn_8017F2A8(scores[i], trainer, 39);
                    }
                }
            }
        }
        row = fn_8019AB74(trainer, member);
        if (row != 0) {
            scores[i] = fn_8017F2A8(scores[i], trainer, row);
        }
        if (weather == BATTLE_WEATHER_RAINING) {
            if (fn_8017FB0C(trainer, member, ABILITY_SWIFT_SWIM) == TRUE ||
                fn_8017FB0C(trainer, member, ABILITY_RAIN_DISH) == TRUE) {
                scores[i] = fn_8017F2A8(scores[i], trainer, 44);
            }
        } else if (weather == BATTLE_WEATHER_SUNNY) {
            if (fn_8017FB0C(trainer, member, ABILITY_CHLOROPHYLL) == TRUE) {
                scores[i] = fn_8017F2A8(scores[i], trainer, 45);
            }
        } else if (weather == BATTLE_WEATHER_SANDSTORM) {
            isProtected = FALSE;
            if (fn_8017FB0C(trainer, member, ABILITY_SAND_VEIL) == TRUE) {
                isProtected = TRUE;
            }
            if (fn_8017FC1C(trainer, member, TYPE_STEEL) == TRUE || fn_8017FC1C(trainer, member, TYPE_ROCK) == TRUE ||
                fn_8017FC1C(trainer, member, TYPE_GROUND) == TRUE) {
                isProtected = TRUE;
            }
            if (isProtected == TRUE) {
                scores[i] = fn_8017F2A8(scores[i], trainer, 46);
            }
        } else if (weather == BATTLE_WEATHER_HAILING) {
            if (fn_8017FC1C(trainer, member, TYPE_ICE) == TRUE) {
                scores[i] = fn_8017F2A8(scores[i], trainer, 47);
            }
        }
        for (j = 0; j < opponentCount; j++) {
            if (opponents[j] != NULL &&
                (Unk8048DFB8_GetVolatileStatus(opponents[j]) & VOLATILE_CONDITION_MOVE_LOCKED)) {
                damage = fn_8019C4E8(trainer, opponents[j], Unk8048DFB8_GetLockedMove(opponents[j]), member, 0);
                if (damage >= Unk8017DB9C_GetCurHP(Unk8017CE00_Get004(member))) {
                    scores[i] = fn_8017F2A8(scores[i], trainer, 49);
                }
            }
        }
        if (hasHealingWish || hasLunarDance) {
            if (fn_8017FEE0(trainer, member) == TRUE) {
                scores[i] = fn_8017F244(scores[i], 10);
            }
            if (fn_80180058(trainer, member) == 0) {
                scores[i] = fn_8017F244(scores[i], 10);
            }
        }
        if (fn_8017FB0C(trainer, member, ABILITY_TRACE) == TRUE) {
            for (j = 0; j < opponentCount; j++) {
                if (fn_80180618(trainer, opponents[j], ABILITY_TRUANT) == TRUE) {
                    scores[i] = fn_8017F244(scores[i], -10);
                    break;
                }
            }
            for (j = 0; j < opponentCount; j++) {
                if (fn_80180618(trainer, opponents[j], ABILITY_SLOW_START) == TRUE) {
                    scores[i] = fn_8017F244(scores[i], -10);
                    break;
                }
            }
            for (j = 0; j < opponentCount; j++) {
                if (fn_80180618(trainer, opponents[j], ABILITY_STALL) == TRUE) {
                    scores[i] = fn_8017F244(scores[i], -10);
                    break;
                }
            }
        }
        scores[i] = fn_8017F244(scores[i], randomDelta(randomRange));
    }
    index = fn_8017F348(scores, memberCount, 1);
    if (index < 0) {
        return NULL;
    }
    member = members[index];
    if (member == NULL) {
        return NULL;
    }
    fn_801BF5D8(NULL, member);
    return member;
}

// TODO Switches a battler with a member of its party when it gains by leaving
BOOL fn_8019BE08(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u32 battleType) {
    Unk8017CE00 *member;
    fn_801BF694(NULL, battler);
    if (fn_8019AD6C(trainer, battler, battleType) <= 0) {
        return FALSE;
    }
    member = fn_8019B130(trainer, battleType, 1, battler);
    if (member == NULL) {
        return FALSE;
    }
    fn_801C3B64(battler, member);
    return TRUE;
}
