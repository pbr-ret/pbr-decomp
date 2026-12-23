#include ".unsorted/8019BEC4.hpp"

#include ".unsorted/8017E3F4.hpp"
#include ".unsorted/8017E954.hpp"
#include ".unsorted/80185AE0.hpp"
#include ".unsorted/801A0C34.hpp"
#include ".unsorted/801A5A54.hpp"
#include ".unsorted/801BF200.hpp"
#include ".unsorted/8038F1CC.hpp"
#include "ds/battle/battle_script.hpp"
#include "ds/constants/abilities.hpp"
#include "ds/constants/items.hpp"
#include "ds/constants/moves.hpp"
#include "ds/constants/types.hpp"

extern Unk8063F248 *lbl_8063F248;
extern Unk8063F24C *lbl_8063F24C;

s32 fn_8019BEC4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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

BOOL fn_8019BF4C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    s16 power = fn_8017F5C8(trainer, attacker, move);
    u32 moveType = fn_8017F464(trainer, move, attacker);
    u32 range = fn_8017F6E0(trainer, move);
    u32 result = 1;
    if (fn_801C38C0(defender) == FALSE) {
        return 0;
    }
    if (move != 0 && move != UNK_8019BEC4_NO_MOVE && range != RANGE_FIELD && range != RANGE_USER) {
        if (fn_80180618(trainer, defender, ABILITY_VOLT_ABSORB) == TRUE && moveType == TYPE_ELECTRIC && power != 0) {
            result = 0;
        }
        if (fn_80180618(trainer, defender, ABILITY_WATER_ABSORB) == TRUE && moveType == TYPE_WATER && power != 0) {
            result = 0;
        }
        if (fn_80180618(trainer, defender, ABILITY_FLASH_FIRE) == TRUE && moveType == TYPE_FIRE) {
            u32 status;
            if (defender == NULL) {
                status = 0;
            } else {
                Unk8017DB9C *mon = fn_8017D118(fn_8017F05C(defender));
                status = mon == NULL ? 0 : mon->status;
            }
            if ((status & MON_CONDITION_FREEZE) == 0) {
                result = 0;
            }
        }
        if (fn_80180618(trainer, defender, ABILITY_SOUNDPROOF) == TRUE && fn_801C6750(move) == TRUE) {
            result = 0;
        }
    }
    return result;
}

u32 fn_8019C0D4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *battlers[8];
    Unk801C67D8 canUse;
    u16 count;
    u32 result;
    int range;
    u16 i;
    if (fn_801C1850() == TRUE) {
        canUse = fn_801C67D8(move);
        if (canUse == NULL) {
            canUse = fn_801A11B8;
        }
    } else {
        return 1;
    }
    count = fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    range = fn_801C66AC(move);
    result = 0;
    switch (range) {
        case RANGE_SINGLE_TARGET:
        case RANGE_RANDOM_OPPONENT:
            if (fn_8019BF4C(trainer, attacker, move, defender) == FALSE) {
                result = 0;
                break;
            }
            result = canUse(trainer, attacker, move, defender);
            break;
        case RANGE_ADJACENT_OPPONENTS:
        case RANGE_ALL_ADJACENT:
            for (i = 0; i < count; i++) {
                u32 usable;
                if (fn_8019BF4C(trainer, attacker, move, defender) == FALSE) {
                    usable = 0;
                } else {
                    usable = canUse(trainer, attacker, move, battlers[i]);
                }
                if (usable == 1) {
                    result = usable;
                    break;
                }
                result = usable;
            }
            break;
        case RANGE_SINGLE_TARGET_SPECIAL:
        case RANGE_USER:
        case RANGE_USER_SIDE:
        case RANGE_FIELD:
        case RANGE_OPPONENT_SIDE:
        case RANGE_ALLY:
        case RANGE_USER_OR_ALLY:
        case RANGE_SINGLE_TARGET_ME_FIRST:
            if (fn_8019BF4C(trainer, attacker, move, defender) == FALSE) {
                result = 0;
            } else {
                result = canUse(trainer, attacker, move, defender);
            }
            break;
    }
    return result;
}

s32 fn_8019C308(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender, u32 allTargets) {
    Unk8048DFB8 *battlers[8];
    Unk801C6798 getDamage;
    u16 count;
    u16 i;
    s32 damage;
    int range;
    if (fn_801C179C() == TRUE) {
        getDamage = fn_801C6818(move);
        if (getDamage == NULL) {
            getDamage = fn_8019D908;
        }
    } else {
        return 0;
    }
    count = fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    range = fn_801C66AC(move);
    damage = 0;
    if (allTargets == TRUE) {
        switch (range) {
            case RANGE_SINGLE_TARGET:
            case RANGE_RANDOM_OPPONENT:    damage = getDamage(trainer, attacker, move, defender); break;
            case RANGE_ADJACENT_OPPONENTS:
            case RANGE_ALL_ADJACENT:
                for (i = 0; i < count; i++) {
                    damage += getDamage(trainer, attacker, move, defender);
                }
                break;
            case RANGE_SINGLE_TARGET_SPECIAL:
            case RANGE_USER:
            case RANGE_USER_SIDE:
            case RANGE_FIELD:
            case RANGE_OPPONENT_SIDE:
            case RANGE_ALLY:
            case RANGE_USER_OR_ALLY:
            case RANGE_SINGLE_TARGET_ME_FIRST: damage = getDamage(trainer, attacker, move, defender); break;
        }
    } else {
        damage = getDamage(trainer, attacker, move, defender);
    }
    return damage;
}

s32 fn_8019C4E8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member, u32 allTargets) {
    Unk8048DFB8 *battlers[8];
    Unk801C6858 getDamage;
    u16 count;
    u16 i;
    s32 damage;
    int range;
    if (fn_801C179C() == TRUE) {
        getDamage = fn_801C6858(move);
        if (getDamage == NULL) {
            getDamage = fn_8019F1F8;
        }
    } else {
        return 0;
    }
    count = fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    range = fn_801C66AC(move);
    damage = 0;
    if (allTargets == TRUE) {
        switch (range) {
            case RANGE_SINGLE_TARGET:
            case RANGE_RANDOM_OPPONENT:    damage = getDamage(trainer, attacker, move, member); break;
            case RANGE_ADJACENT_OPPONENTS:
            case RANGE_ALL_ADJACENT:
                for (i = 0; i < count; i++) {
                    damage += getDamage(trainer, attacker, move, member);
                }
                break;
            case RANGE_SINGLE_TARGET_SPECIAL:
            case RANGE_USER:
            case RANGE_USER_SIDE:
            case RANGE_FIELD:
            case RANGE_OPPONENT_SIDE:
            case RANGE_ALLY:
            case RANGE_USER_OR_ALLY:
            case RANGE_SINGLE_TARGET_ME_FIRST: damage = getDamage(trainer, attacker, move, member); break;
        }
    } else {
        damage = getDamage(trainer, attacker, move, member);
    }
    return damage;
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

inline u8 Unk8048DFB8_Get84E(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->_84E;
}

inline void Unk8048DFB8_Set84D(Unk8048DFB8 *battler, u8 value) {
    if (battler != NULL) {
        battler->_84D = value;
    }
}

inline u8 Unk8048DFB8_GetFlashFire(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->moveEffectsData->flashFire;
}

inline u8 Unk8017DB9C_Get64(Unk8017DB9C *mon) {
    if (mon == NULL) {
        return 0;
    }
    return mon->_64;
}

// Returns the index of the battler that the move is aimed at, or -1. When the ally has something to gain from a move,
// returns -1 and stores the ally and the slot of that move.
inline s32 chooseTarget(Unk8048DFA8 *trainer,
                        Unk8048DFB8 *battler,
                        Unk8048DFB8 **battlers,
                        u16 count,
                        u16 *moves,
                        u16 moveCount,
                        Unk8048DFB8 **outTarget,
                        s16 *outSlot) {
    u8 lethal[8];
    u8 usable[8];
    s32 scores[8];
    s32 damages[8];
    Unk8048DFB8 *allies[8];
    s16 moveSlot;
    u16 fireMove;
    u8 choice;
    u16 i;
    u16 j;
    s16 slotCount;
    u16 allyCount;
    u8 spread;
    s32 index;
    s32 maxDamage;
    s32 bestDamage;
    Unk8048DFB8 *target;
    spread = fn_801C1B78();
    u16 fireMoves[11] = {MOVE_EMBER,
                         MOVE_FIRE_SPIN,
                         MOVE_FLAME_WHEEL,
                         MOVE_FLAMETHROWER,
                         MOVE_FIRE_BLAST,
                         MOVE_BLAZE_KICK,
                         MOVE_FIRE_PUNCH,
                         MOVE_OVERHEAT,
                         MOVE_BLAST_BURN,
                         MOVE_SACRED_FIRE,
                         MOVE_HIDDEN_POWER};
    u16 statusMoves[4] = {MOVE_TOXIC, MOVE_WILL_O_WISP, MOVE_POISON_POWDER, MOVE_POISON_GAS};
    s16 slots[28];
    choice = fn_8019C6D0(battler);
    allyCount = fn_801C03A0(lbl_8063F248, trainer, allies, TRUE, TRUE);
    fn_801BF694(NULL, battler);
    if (choice == 6) {
        for (i = 0; i < allyCount; i++) {
            u32 found;
            Unk8048DFB8 *ally;
            ally = allies[i];
            if (ally == NULL || fn_801C38C0(ally) == FALSE || battler == ally) {
                continue;
            }
            if (fn_80180618(trainer, ally, ABILITY_FLASH_FIRE) == TRUE && Unk8048DFB8_GetFlashFire(ally) == 0) {
                slotCount = 0;
                for (j = 0; j < 11; j++) {
                    fireMove = fireMoves[j];
                    if (fireMove == MOVE_HIDDEN_POWER) {
                        u16 power;
                        u8 type;
                        fn_801C6270(fn_801C3AC8(battler), &power, &type);
                        if (type != TYPE_FIRE) {
                            continue;
                        }
                    }
                    if (fn_801812F0(trainer, battler, fireMove, &moveSlot, 1) && moveSlot >= 0) {
                        slots[slotCount++] = moveSlot;
                    }
                }
                if (slotCount > 0) {
                    moveSlot = slots[fn_8017E900() % slotCount];
                    if (outTarget != NULL) {
                        *outTarget = ally;
                    }
                    if (outSlot != NULL) {
                        *outSlot = moveSlot;
                    }
                    return -1;
                }
            }
            if ((fn_80180618(trainer, ally, ABILITY_GUTS) == TRUE ||
                 fn_80180618(trainer, ally, ABILITY_MARVEL_SCALE) == TRUE) &&
                fn_80180B9C(trainer, ally) == TRUE) {
                slotCount = 0;
                for (j = 0; j < 4; j++) {
                    if (fn_801812F0(trainer, battler, statusMoves[j], &moveSlot, 1) && moveSlot >= 0) {
                        slots[slotCount++] = moveSlot;
                    }
                }
                if (slotCount > 0) {
                    moveSlot = slots[fn_8017E900() % slotCount];
                    if (outTarget != NULL) {
                        *outTarget = ally;
                    }
                    if (outSlot != NULL) {
                        *outSlot = moveSlot;
                    }
                    return -1;
                }
            }
            found = FALSE;
            if (fn_80180618(trainer, ally, ABILITY_TRUANT) == TRUE) {
                found = TRUE;
            }
            if (fn_80180A10(trainer, ally) == 2 && (fn_80180618(trainer, ally, ABILITY_HUGE_POWER) == TRUE ||
                                                    fn_80180618(trainer, ally, ABILITY_PURE_POWER) == TRUE)) {
                found = TRUE;
            }
            if (fn_80180A10(trainer, ally) == 3 && (fn_80180618(trainer, battler, ABILITY_HUGE_POWER) == TRUE ||
                                                    fn_80180618(trainer, battler, ABILITY_PURE_POWER) == TRUE)) {
                found = TRUE;
            }
            if (found == TRUE && fn_801812F0(trainer, battler, MOVE_SKILL_SWAP, &moveSlot, 1) && moveSlot >= 0) {
                if (outTarget != NULL) {
                    *outTarget = ally;
                }
                if (outSlot != NULL) {
                    *outSlot = moveSlot;
                }
                return -1;
            }
            found = FALSE;
            if (fn_801818F8(trainer, ally) == FALSE) {
                if (fn_80180618(trainer, ally, ABILITY_OWN_TEMPO) == TRUE) {
                    found = TRUE;
                }
                u16 holdEffect = fn_801804B8(trainer, ally);
                if (holdEffect == HOLD_EFFECT_CONFUSE_RESTORE || holdEffect == HOLD_EFFECT_STATUS_RESTORE) {
                    found = TRUE;
                }
            }
            if (found == TRUE && fn_801812F0(trainer, battler, MOVE_SWAGGER, &moveSlot, 1) && moveSlot >= 0) {
                if (outTarget != NULL) {
                    *outTarget = ally;
                }
                if (outSlot != NULL) {
                    *outSlot = moveSlot;
                }
                return -1;
            }
            if (fn_801818F8(trainer, ally) == TRUE && fn_801818F8(trainer, battler) == FALSE &&
                fn_801812F0(trainer, battler, MOVE_PSYCH_UP, &moveSlot, 1) && moveSlot >= 0) {
                if (outTarget != NULL) {
                    *outTarget = ally;
                }
                if (outSlot != NULL) {
                    *outSlot = moveSlot;
                }
                return -1;
            }
        }
    }
    for (u16 k = 0; k < 8; k++) {
        scores[k] = 0;
        damages[k] = 0;
        lethal[k] = 0;
        usable[k] = 0;
    }
    bestDamage = 0;
    for (j = 0; j < count; j++) {
        u16 hp;
        u16 move;
        u32 canUse;
        target = battlers[j];
        if (target != NULL && (s16)fn_801C3AF0(target) >= 0) {
            hp = fn_80180A9C(trainer, target);
            maxDamage = 0;
            for (i = 0; i < moveCount; i++) {
                move = moves[i];
                if (move != 0 && move != UNK_8019BEC4_NO_MOVE) {
                    canUse = fn_8019C0D4(trainer, battler, move, target);
                    if (canUse == TRUE) {
                        usable[j] = TRUE;
                    }
                    if (fn_8017F630(trainer, move, 1)) {
                        s32 damage = fn_8019C308(trainer, battler, move, target, TRUE);
                        if (maxDamage < damage) {
                            maxDamage = damage;
                        }
                        if (hp < fn_8019C308(trainer, battler, move, target, FALSE) && canUse == TRUE) {
                            lethal[j] = TRUE;
                        }
                    }
                }
            }
            damages[j] = maxDamage;
            if (bestDamage < damages[j]) {
                bestDamage = damages[j];
            }
        }
    }
    for (i = 0; i < count; i++) {
        target = battlers[i];
        if (target != NULL && (s16)fn_801C3AF0(target) >= 0) {
            fn_801BF694(NULL, target);
            scores[i] = fn_801848F4(trainer, battler, target, -1, TRUE, usable[i], lethal[i]);
            u16 spreadRange = spread * 2 + 1;
            s32 noise;
            if (spreadRange != 0) {
                noise = fn_8017E900() % spreadRange - spread;
            } else {
                noise = 0;
            }
            scores[i] = fn_8017F244(scores[i], noise);
        }
    }
    index = fn_8017F348(scores, count, 1);
    if (index < 0) {
        return -1;
    }
    fn_801BF694(NULL, battlers[index]);
    return index;
}

// Returns the index of the move with the best score against the target, or -1.
inline s32
chooseMove(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, Unk8048DFB8 *target, u16 *moves, s16 *moveSlots, u16 moveCount) {
    s32 scores[28];
    s32 damages[28];
    s32 remainingHPs[28];
    s32 hits[28];
    s16 moveSlot;
    Unk8017CDD8 *side;
    u8 trainerCount;
    Unk8017DB9C *mon;
    u16 partySize;
    u8 battlerCount;
    u16 hp;
    u8 spread;
    s32 index;
    u16 i;
    u8 j;
    u8 k;
    u32 moveType;
    u16 move;
    s32 bestDamage;
    s32 bestRemainingHP;
    s32 bestHit;
    side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE, trainer);
    trainerCount = fn_801C083C(NULL);
    partySize = fn_801C0860(NULL);
    battlerCount = fn_801C087C(NULL);
    spread = fn_801C1B78();
    fn_801BF694(NULL, battler);
    mon = fn_8017D118(fn_8017F05C(battler));
    fn_801C09BC(side, trainerCount, partySize, battlerCount);
    for (i = 0; i < 28; i++) {
        scores[i] = 0;
        damages[i] = 0;
        remainingHPs[i] = 0;
        hits[i] = 0;
    }
    hp = fn_80180A9C(trainer, target);
    bestDamage = -65535;
    bestRemainingHP = -65535;
    bestHit = 0;
    for (i = 0; i < moveCount; i++) {
        move = moves[i];
        if (move != 0 && move != UNK_8019BEC4_NO_MOVE) {
            damages[i] = fn_8019C308(trainer, battler, move, target, FALSE);
            s32 damage = damages[i];
            remainingHPs[i] = hp - damages[i];
            if (fn_8017F630(trainer, move, 1) == TRUE) {
                if (bestDamage < damage && damage != 0) {
                    bestDamage = damage;
                }
                if (remainingHPs[i] <= 0) {
                    if (bestRemainingHP < remainingHPs[i]) {
                        bestRemainingHP = remainingHPs[i];
                    }
                    hits[i] = fn_8017F63C(trainer, move);
                    if (bestHit < hits[i]) {
                        bestHit = hits[i];
                    }
                }
            }
        }
    }
    for (i = 0; i < moveCount; i++) {
        move = moves[i];
        if (move == 0) {
            continue;
        }
        moveSlot = moveSlots[i];
        if (moveSlot < 0) {
            continue;
        }
        moveType = fn_8017F464(trainer, move, battler);
        u32 range = fn_8017F6E0(trainer, move);
        Unk801C6798 callback = fn_801C6798(move);
        scores[i] = fn_8019BEC4(trainer, battler, move, target);
        if (fn_8019C0D4(trainer, battler, move, target) == TRUE) {
            if (callback == fn_801AE8B4) {
                scores[i] = fn_8017F2A8(scores[i], trainer, 58);
            } else {
                scores[i] = fn_8017F2A8(scores[i], trainer, 56);
            }
        } else {
            scores[i] = fn_8017F2A8(scores[i], trainer, 57);
        }
        if (moveType != TYPE_MYSTERY && fn_8017F630(trainer, move, 1) == TRUE) {
            s16 power = fn_8017F5C8(trainer, battler, move);
            if (fn_801808E8(trainer, target, moveType, power) == TYPE_EFFECTIVENESS_NOT_VERY) {
                scores[i] = fn_8017F2A8(scores[i], trainer, 59);
            }
            power = fn_8017F5C8(trainer, battler, move);
            if (fn_801808E8(trainer, target, moveType, power) == TYPE_EFFECTIVENESS_NONE) {
                scores[i] = fn_8017F2A8(scores[i], trainer, 60);
            }
        }
        if (fn_801C182C()) {
            for (j = 0; j < 3; j++) {
                u8 flag = fn_8017F624(trainer, move, j);
                if (flag != 0) {
                    u8 nature = Unk8017DB9C_Get64(mon);
                    u8 percent = fn_801C1688(nature, flag);
                    scores[i] = fn_8017F2F0(scores[i], percent, trainer, 61);
                }
            }
        }
        if (moveType != TYPE_MYSTERY) {
            for (u8 typeIndex = 0; typeIndex < 2; typeIndex++) {
                u8 type = fn_801C1AD0(typeIndex);
                if (type != TYPE_MYSTERY && moveType == type) {
                    u8 percent = fn_801C1AF8(typeIndex);
                    scores[i] = fn_8017F2F0(scores[i], percent, trainer, 62);
                }
            }
        }
        for (j = 0; j < 3; j++) {
            u8 flag = fn_8017F624(trainer, move, j);
            if (flag != 0) {
                for (k = 0; k < 2; k++) {
                    u8 other = fn_801C1B20(k);
                    if (other != 0 && flag == other) {
                        u8 percent = fn_801C1B50(k);
                        scores[i] = fn_8017F2F0(scores[i], percent, trainer, 63);
                    }
                }
            }
        }
        if (fn_8017F630(trainer, move, 1) == TRUE) {
            if (bestDamage <= damages[i]) {
                scores[i] = fn_8017F2A8(scores[i], trainer, 64);
            }
            if (remainingHPs[i] < 0) {
                scores[i] = fn_8017F2A8(scores[i], trainer, 65);
            }
            if (remainingHPs[i] <= 0) {
                scores[i] = fn_8017F2A8(scores[i], trainer, 66);
            }
            if (remainingHPs[i] <= 0 && bestHit <= hits[i]) {
                scores[i] = fn_8017F2A8(scores[i], trainer, 67);
            }
        }
        if (fn_8017F630(trainer, move, 2) == TRUE && fn_80180B04(trainer, battler) == TRUE) {
            scores[i] = fn_8017F2A8(scores[i], trainer, 68);
        }
        if (fn_8017F69C(trainer, move) == TRUE) {
            scores[i] = fn_8017F2A8(scores[i], trainer, 69);
        }
        if (range == RANGE_ADJACENT_OPPONENTS && fn_801BFF68(NULL, 1, target, TRUE) >= 2) {
            scores[i] = fn_8017F2A8(scores[i], trainer, 70);
        }
        if (fn_80180554(trainer, battler, (u8)moveSlot) == TRUE) {
            scores[i] = fn_8017F2A8(scores[i], trainer, 71);
        }
        if (fn_8017F6F0(trainer, move) == TRUE) {
            scores[i] = fn_8017F2A8(scores[i], trainer, 72);
        }
        u16 spreadRange = spread * 2 + 1;
        s32 noise;
        if (spreadRange != 0) {
            noise = fn_8017E900() % spreadRange - spread;
        } else {
            noise = 0;
        }
        scores[i] = fn_8017F244(scores[i], noise);
    }
    index = fn_8017F348(scores, moveCount, 1);
    if (index < 0) {
        return -1;
    }
    return index;
}

// TODO Chooses the move and the target of a battler. Returns 1 if the battler has a move to use.
int fn_8019C6E8(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u32 battleType) {
    u16 moves[28];
    s16 moveSlots[28];
    Unk8048DFB8 *battlers[8];
    u8 choice;
    u16 move;
    Unk8048DFB8 *plannedTarget;
    Unk8048DFB8 *forcedTarget;
    s16 forcedSlot;
    Unk8048DFB8 *target;
    u8 targetChoice;
    s32 moveSlot;
    s32 index;
    u16 battlerCount;
    u16 moveCount;
    choice = fn_8019C6D0(battler);
    targetChoice = Unk8048DFB8_Get84E(battler);
    move = fn_80187588(trainer, battler, choice);
    plannedTarget = fn_80187614(trainer, battler, targetChoice);
    moveCount = fn_801810F4(trainer, battler, moves, moveSlots, 1);
    if (moveCount == 0) {
        return 0;
    }
    battlerCount = fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    if (battlerCount == 0) {
        return 0;
    }
    // Left as soon as the target and the move are known.
    do {
        if (choice != 6 && move != 0 && move != UNK_8019BEC4_NO_MOVE && plannedTarget != NULL) {
            if (fn_80187694(trainer, battler, move, plannedTarget) == TRUE) {
                target = plannedTarget;
                moveSlot = choice - 1;
                break;
            }
            Unk8048DFB8_Set84D(battler, 6);
            choice = 6;
        }
        if (fn_801C17C0() == TRUE) {
            index = fn_8017E900() % battlerCount;
        } else {
            forcedTarget = NULL;
            forcedSlot = -1;
            index =
                chooseTarget(trainer, battler, battlers, battlerCount, moves, moveCount, &forcedTarget, &forcedSlot);
        }
        if (index < 0) {
            target = forcedTarget;
            if (target != NULL && forcedSlot >= 0) {
                if (fn_801804F8(trainer, battler, (u8)forcedSlot)) {
                    fn_801C3CF8(battler, target, forcedSlot);
                    return 1;
                } else {
                    return 0;
                }
            }
            return 0;
        }
        target = battlers[index];
        if (target == NULL) {
            return 0;
        }
        if (choice != 6) {
            if (move != 0 && move != UNK_8019BEC4_NO_MOVE && plannedTarget == NULL) {
                plannedTarget = target;
                if ((u32)fn_801C66AC(move) == RANGE_USER) {
                    plannedTarget = battler;
                }
                if (fn_80187694(trainer, battler, move, plannedTarget) == TRUE) {
                    target = plannedTarget;
                    moveSlot = choice - 1;
                    break;
                }
                // Never true: the original compares a battler to a trainer.
                if (plannedTarget == fn_801C0AAC(UNK_801C0AAC_PARTNER_TRAINER, battler)) {
                    Unk8048DFB8_Set84D(battler, 6);
                } else {
                    Unk8048DFB8 *partner = (Unk8048DFB8 *)fn_801C0AAC(UNK_801C0AAC_PARTNER_BATTLER, plannedTarget);
                    if (partner != NULL && fn_80187694(trainer, battler, move, partner) == TRUE) {
                        target = partner;
                        moveSlot = choice - 1;
                        break;
                    }
                    Unk8048DFB8_Set84D(battler, 6);
                }
            }
            if ((move == 0 || move == UNK_8019BEC4_NO_MOVE) && plannedTarget != NULL) {
                target = plannedTarget;
            }
        }
        if (fn_801C17E4() == TRUE) {
            index = fn_8017E900() % moveCount;
        } else {
            index = chooseMove(trainer, battler, target, moves, moveSlots, moveCount);
        }
        if (index < 0) {
            return 0;
        }
        move = moves[index];
        if (move == 0) {
            return 0;
        }
        moveSlot = moveSlots[index];
        if (moveSlot < 0) {
            return 0;
        }
    } while (0);
    {
        Unk8048DFB8 *chosen = fn_801C2120(battler, move, battleType, fn_8019C6C8, 1, 0, -1);
        if (chosen != NULL) {
            target = chosen;
        }
        if (target == NULL) {
            return 0;
        }
        fn_801C3CF8(battler, target, moveSlot);
        return 1;
    }
}

s32 fn_8019D8E4(Unk8048DFA8 *trainer, u32 move, Unk8048DFB8 *attacker, Unk8048DFB8 *defender) {
    s32 damage;
    if (move == 0) {
        return 0;
    }
    damage = fn_801C256C(trainer, move, attacker, defender, FALSE, NULL, 0);
    return damage;
}

s32 fn_8019D908(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_HIT
s32 fn_8019D910(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    s32 damage = fn_8019D8E4(trainer, move, attacker, defender);
    if ((fn_80181700(defender) & MOVE_EFFECT_UNDERWATER) && move == MOVE_SURF) {
        damage *= 2;
    }
    return damage;
}

// TODO BATTLE_EFFECT_STATUS_SLEEP
s32 fn_8019D978(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_POISON_HIT
s32 fn_8019D980(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_RECOVER_HALF_DAMAGE_DEALT
s32 fn_8019D984(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_BURN_HIT
s32 fn_8019D994(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_FREEZE_HIT
s32 fn_8019D998(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_PARALYZE_HIT
s32 fn_8019D99C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_HALVE_DEFENSE
s32 fn_8019D9A0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_RECOVER_DAMAGE_SLEEP
s32 fn_8019D9B0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_COPY_MOVE
s32 fn_8019D9C0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_ATK_UP
s32 fn_8019D9C8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_DEF_UP
s32 fn_8019D9D0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_SP_ATK_UP
s32 fn_8019D9D8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_EVA_UP
s32 fn_8019D9E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_BYPASS_ACCURACY
s32 fn_8019D9E8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_ATK_DOWN
s32 fn_8019D9EC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_DEF_DOWN
s32 fn_8019D9F4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_SPEED_DOWN
s32 fn_8019D9FC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_ACC_DOWN
s32 fn_8019DA04(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_EVA_DOWN
s32 fn_8019DA0C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_RESET_STAT_CHANGES
s32 fn_8019DA14(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_BIDE
s32 fn_8019DA1C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_CONTINUE_AND_CONFUSE_SELF
s32 fn_8019DA24(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_FORCE_SWITCH
s32 fn_8019DA34(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_MULTI_HIT
s32 fn_8019DA3C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender) * 3;
}

// TODO BATTLE_EFFECT_CONVERSION
s32 fn_8019DA6C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_FLINCH_HIT
s32 fn_8019DA74(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_RESTORE_HALF_HP
s32 fn_8019DA78(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return -(fn_80180AC8(trainer, attacker) >> 1);
}

// TODO BATTLE_EFFECT_STATUS_BADLY_POISON
s32 fn_8019DAA0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_INCREASE_PRIZE_MONEY
s32 fn_8019DAA8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_SET_LIGHT_SCREEN
s32 fn_8019DAAC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_TRI_ATTACK
s32 fn_8019DAB4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_REST
s32 fn_8019DAB8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return -fn_80180AC8(trainer, attacker);
}

// TODO BATTLE_EFFECT_ONE_HIT_KO
s32 fn_8019DAE0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return (u16)fn_80180A9C(trainer, defender);
}

// TODO BATTLE_EFFECT_CHARGE_TURN_HIGH_CRIT
s32 fn_8019DB08(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_HALVE_HP
s32 fn_8019DB18(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_40_DAMAGE_FLAT
s32 fn_8019DB28(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 40;
}

// TODO BATTLE_EFFECT_BIND_HIT
s32 fn_8019DB30(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    s32 damage = fn_8019D8E4(trainer, move, attacker, defender);
    if ((fn_80181700(defender) & MOVE_EFFECT_UNDERWATER) && move == MOVE_WHIRLPOOL) {
        damage *= 2;
    }
    return damage;
}

// TODO BATTLE_EFFECT_HIGH_CRITICAL
s32 fn_8019DB98(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_HIT_TWICE
s32 fn_8019DB9C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender) * 2;
}

// TODO BATTLE_EFFECT_CRASH_ON_MISS
s32 fn_8019DBCC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_PREVENT_STAT_REDUCTION
s32 fn_8019DBD0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_CRIT_UP_2
s32 fn_8019DBD8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_RECOIL_QUARTER
s32 fn_8019DBE0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_STATUS_CONFUSE
s32 fn_8019DBE4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_ATK_UP_2
s32 fn_8019DBEC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_DEF_UP_2
s32 fn_8019DBF4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_SPEED_UP_2
s32 fn_8019DBFC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_SP_ATK_UP_2
s32 fn_8019DC04(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_SP_DEF_UP_2
s32 fn_8019DC0C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_TRANSFORM
s32 fn_8019DC14(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_ATK_DOWN_2
s32 fn_8019DC1C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_DEF_DOWN_2
s32 fn_8019DC24(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_SPEED_DOWN_2
s32 fn_8019DC2C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_SP_DEF_DOWN_2
s32 fn_8019DC34(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_SET_REFLECT
s32 fn_8019DC3C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_STATUS_POISON
s32 fn_8019DC44(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_STATUS_PARALYZE
s32 fn_8019DC4C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_LOWER_ATTACK_HIT
s32 fn_8019DC54(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_LOWER_DEFENSE_HIT
s32 fn_8019DC58(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_LOWER_SPEED_HIT
s32 fn_8019DC5C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_LOWER_SP_ATK_HIT
s32 fn_8019DC60(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_LOWER_SP_DEF_HIT
s32 fn_8019DC64(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_LOWER_ACCURACY_HIT
s32 fn_8019DC68(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_CHARGE_TURN_HIGH_CRIT_FLINCH
s32 fn_8019DC6C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_CONFUSE_HIT
s32 fn_8019DC7C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_POISON_MULTI_HIT
s32 fn_8019DC80(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender) * 2;
}

// TODO BATTLE_EFFECT_PRIORITY_NEG_1_BYPASS_ACCURACY
s32 fn_8019DCB0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_SET_SUBSTITUTE
s32 fn_8019DCB4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_RECHARGE_AFTER
s32 fn_8019DCBC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_RAISE_ATK_WHEN_HIT
s32 fn_8019DCC0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_COPY_MOVE_FOR_BATTLE
s32 fn_8019DCC8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_CALL_RANDOM_MOVE
s32 fn_8019DCD0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_STATUS_LEECH_SEED
s32 fn_8019DCD8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_DO_NOTHING
s32 fn_8019DCE0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_DISABLE
s32 fn_8019DCE8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_LEVEL_DAMAGE_FLAT
s32 fn_8019DCF0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_80180A74(trainer, attacker);
}

// TODO BATTLE_EFFECT_RANDOM_DAMAGE_1_TO_150_LEVEL
s32 fn_8019DD14(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_80180A74(trainer, attacker);
}

// TODO BATTLE_EFFECT_COUNTER
s32 fn_8019DD38(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_ENCORE
s32 fn_8019DD40(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_AVERAGE_HP
s32 fn_8019DD48(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    s32 attackerHP = fn_80180A9C(trainer, attacker);
    s32 defenderHP = fn_80180A9C(trainer, defender);
    return defenderHP - (attackerHP + defenderHP) / 2;
}

// TODO BATTLE_EFFECT_DAMAGE_WHILE_ASLEEP
s32 fn_8019DDA4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_CONVERSION2
s32 fn_8019DDB4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_NEXT_ATTACK_ALWAYS_HITS
s32 fn_8019DDBC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_LEARN_MOVE_PERMANENT
s32 fn_8019DDC4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_USE_RANDOM_LEARNED_MOVE_SLEEP
s32 fn_8019DDCC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_KO_MON_THAT_DEFEATED_USER
s32 fn_8019DDD4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
s32 fn_8019DE90(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801C256C(trainer, move, attacker, defender, FALSE, fn_8019DDFC, 0);
}

// TODO BATTLE_EFFECT_DECREASE_LAST_MOVE_PP
s32 fn_8019DEB0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 5;
}

// TODO BATTLE_EFFECT_LEAVE_WITH_1_HP
s32 fn_8019DEB8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    u16 defenderHP = fn_80180A9C(trainer, defender);
    s32 damage = fn_8019D8E4(trainer, move, attacker, defender);
    if (defenderHP <= damage) {
        damage = defenderHP - 1;
    }
    return damage;
}

// TODO BATTLE_EFFECT_CURE_PARTY_STATUS
s32 fn_8019DF24(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_PRIORITY_1
s32 fn_8019DF2C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
s32 fn_8019DFB4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    s32 damage = fn_801C256C(trainer, move, attacker, defender, FALSE, fn_8019DF30, 0);
    damage += fn_801C256C(trainer, move, attacker, defender, FALSE, fn_8019DF5C, 0);
    return damage + fn_801C256C(trainer, move, attacker, defender, FALSE, fn_8019DF88, 0);
}

// TODO BATTLE_EFFECT_STEAL_HELD_ITEM
s32 fn_8019E060(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_PREVENT_ESCAPE
s32 fn_8019E064(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_STATUS_NIGHTMARE
s32 fn_8019E06C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_EVA_UP_2_MINIMIZE
s32 fn_8019E074(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_CURSE
s32 fn_8019E07C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_PROTECT
s32 fn_8019E084(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_SET_SPIKES
s32 fn_8019E08C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_FORESIGHT
s32 fn_8019E094(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_ALL_FAINT_3_TURNS
s32 fn_8019E09C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_WEATHER_SANDSTORM
s32 fn_8019E0A4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_SURVIVE_WITH_1_HP
s32 fn_8019E0AC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
s32 fn_8019E124(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801C256C(trainer, move, attacker, defender, FALSE, fn_8019E0B4, 0);
}

// TODO BATTLE_EFFECT_ATK_UP_2_STATUS_CONFUSION
s32 fn_8019E144(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_DOUBLE_POWER_EACH_TURN
s32 fn_8019E14C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_INFATUATE
s32 fn_8019E15C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
s32 fn_8019E1D0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801C256C(trainer, move, attacker, defender, FALSE, fn_8019E164, 0);
}

void fn_8019E1F0(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker) {
    fn_801C6960(fn_8019DE78(attacker), 40);
}

// TODO BATTLE_EFFECT_RANDOM_POWER_MAYBE_HEAL
s32 fn_8019E21C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
s32 fn_8019E2AC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801C256C(trainer, move, attacker, defender, FALSE, fn_8019E23C, 0);
}

// TODO BATTLE_EFFECT_PREVENT_STATUS
s32 fn_8019E2CC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_THAW_AND_BURN_HIT
s32 fn_8019E2D4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

void fn_8019E2D8(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker) {
    fn_801C6960(fn_8019DE78(attacker), 70);
}

// TODO BATTLE_EFFECT_PSYWAVE
s32 fn_8019E304(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801C256C(trainer, move, attacker, defender, FALSE, fn_8019E2D8, 0);
}

// TODO BATTLE_EFFECT_PASS_STATS_AND_STATUS
s32 fn_8019E324(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_HIT_BEFORE_SWITCH
s32 fn_8019E32C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_REMOVE_HAZARDS_AND_BINDING
s32 fn_8019E33C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_20_DAMAGE_FLAT
s32 fn_8019E340(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 20;
}

// TODO BATTLE_EFFECT_HEAL_HALF_MORE_IN_SUN
s32 fn_8019E348(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    u8 weather = fn_80181718(trainer, NULL, 1);
    s32 healedHP;
    if (weather == BATTLE_WEATHER_NONE) {
        healedHP = fn_80180AC8(trainer, attacker) >> 1;
    } else if (weather == BATTLE_WEATHER_SUNNY) {
        healedHP = fn_80180AC8(trainer, attacker) * 20 / 30;
    } else {
        healedHP = fn_80180AC8(trainer, attacker) >> 2;
    }
    return -healedHP;
}

// TODO BATTLE_EFFECT_UNUSED_133
s32 fn_8019E3E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019E348(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_UNUSED_134
s32 fn_8019E3E4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019E348(trainer, attacker, move, defender);
}

void fn_8019E3E8(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker) {
    Unk8019DE78 *moveData = fn_8019DE78(attacker);
    u8 type;
    u16 power;
    fn_801C6270(fn_801C3AC8(attacker), &power, &type);
    fn_801C6960(moveData, power);
    fn_801C6970(moveData, type);
}

// TODO BATTLE_EFFECT_RANDOM_POWER_BASED_ON_IVS
s32 fn_8019E450(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801C256C(trainer, move, attacker, defender, FALSE, fn_8019E3E8, 0);
}

// TODO BATTLE_EFFECT_WEATHER_RAIN
s32 fn_8019E470(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_WEATHER_SUN
s32 fn_8019E478(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_RAISE_DEF_HIT
s32 fn_8019E480(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_RAISE_ATTACK_HIT
s32 fn_8019E484(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_RAISE_ALL_STATS_HIT
s32 fn_8019E488(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_MAX_ATK_LOSE_HALF_MAX_HP
s32 fn_8019E48C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_COPY_STAT_CHANGES
s32 fn_8019E494(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_MIRROR_COAT
s32 fn_8019E49C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_CHARGE_TURN_DEF_UP
s32 fn_8019E4A4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_FLINCH_DOUBLE_DAMAGE_FLY_OR_BOUNCE
s32 fn_8019E4B4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    s32 damage = fn_8019D8E4(trainer, move, attacker, defender);
    if (fn_80181700(defender) & MOVE_EFFECT_AIRBORNE) {
        damage *= 2;
    }
    return damage;
}

// TODO BATTLE_EFFECT_DOUBLE_DAMAGE_DIG
s32 fn_8019E510(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    s32 damage = fn_8019D8E4(trainer, move, attacker, defender);
    if (fn_80181700(defender) & MOVE_EFFECT_UNDERGROUND) {
        damage *= 2;
    }
    return damage;
}

// TODO BATTLE_EFFECT_HIT_IN_3_TURNS
s32 fn_8019E56C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
s32 fn_8019E618(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    s32 damage = fn_8019D8E4(trainer, move, attacker, defender);
    if (fn_80181700(defender) & MOVE_EFFECT_AIRBORNE) {
        damage *= 2;
    }
    return damage;
}

// TODO BATTLE_EFFECT_FLINCH_MINIMIZE_DOUBLE_HIT
s32 fn_8019E674(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    s32 damage = fn_8019D8E4(trainer, move, attacker, defender);
    if (fn_80181700(defender) & MOVE_EFFECT_MINIMIZE) {
        damage *= 2;
    }
    return damage;
}

// TODO BATTLE_EFFECT_SKIP_CHARGE_TURN_IN_SUN
s32 fn_8019E6D0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_THUNDER
s32 fn_8019E6E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_FLEE_FROM_WILD_BATTLE
s32 fn_8019E6E4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_BEAT_UP
s32 fn_8019E6EC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
s32 fn_8019E7C4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_DEF_UP_DOUBLE_ROLLOUT_POWER
s32 fn_8019E7D4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_UNUSED_157
s32 fn_8019E7DC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return -(fn_80180AC8(trainer, attacker) >> 1);
}

// TODO BATTLE_EFFECT_ALWAYS_FLINCH_FIRST_TURN_ONLY
s32 fn_8019E804(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_UPROAR
s32 fn_8019E80C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_STOCKPILE
s32 fn_8019E81C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_SPIT_UP
s32 fn_8019E824(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    s16 stockpileCount = 1;
    if (fn_8019E89C(attacker)) {
        stockpileCount = fn_8019E89C(attacker);
    }
    return fn_8019D8E4(trainer, move, attacker, defender) * stockpileCount;
}

// TODO BATTLE_EFFECT_SWALLOW
s32 fn_8019E8BC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
s32 fn_8019E944(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_TORMENT
s32 fn_8019E94C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_SP_ATK_UP_CAUSE_CONFUSION
s32 fn_8019E954(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_STATUS_BURN
s32 fn_8019E95C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_FAINT_AND_ATK_SP_ATK_DOWN_2
s32 fn_8019E964(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_DOUBLE_POWER_WHEN_STATUSED
s32 fn_8019E96C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    s32 damage = fn_8019D8E4(trainer, move, attacker, defender);
    if (fn_80180C24(trainer, attacker) == TRUE) {
        damage *= 2;
    }
    return damage;
}

// TODO BATTLE_EFFECT_HIT_LAST_WHIFF_IF_HIT
s32 fn_8019E9CC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_DOUBLE_POWER_AND_CURE_PARALYSIS
s32 fn_8019E9D0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    s32 damage = fn_8019D8E4(trainer, move, attacker, defender);
    if (fn_8017EBC8(defender) & MON_CONDITION_PARALYSIS) {
        damage *= 2;
    }
    return damage;
}

// TODO BATTLE_EFFECT_MAKE_GLOBAL_TARGET
s32 fn_8019EA2C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_NATURE_POWER
s32 fn_8019EA34(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    u8 terrain;
    u16 terrainMove;
    if (lbl_8063F24C == NULL) {
        terrain = 0;
    } else {
        terrain = lbl_8063F24C->_D;
    }
    terrainMove = fn_803D5004(terrain);
    if (fn_801C6728(terrainMove) != fn_801C6728(move)) {
        return fn_8019C308(trainer, attacker, terrainMove, defender, TRUE);
    }
    return 0;
}

// TODO BATTLE_EFFECT_SP_DEF_UP_DOUBLE_ELECTRIC_POWER
s32 fn_8019EAD4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_TAUNT
s32 fn_8019EADC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_BOOST_ALLY_POWER_BY_50_PERCENT
s32 fn_8019EAE4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_SWITCH_HELD_ITEMS
s32 fn_8019EAEC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_COPY_ABILITY
s32 fn_8019EAF4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_HEAL_IN_3_TURNS
s32 fn_8019EAFC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_USE_RANDOM_ALLY_MOVE
s32 fn_8019EB04(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_GROUND_TRAP_USER_CONTINUOUS_HEAL
s32 fn_8019EB0C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_LOWER_OWN_ATK_AND_DEF
s32 fn_8019EB14(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_APPLY_MAGIC_COAT
s32 fn_8019EB18(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_RECYCLE
s32 fn_8019EB20(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_DOUBLE_POWER_IF_HIT
s32 fn_8019EB28(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_REMOVE_SCREENS
s32 fn_8019EB38(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_STATUS_SLEEP_NEXT_TURN
s32 fn_8019EB48(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_REMOVE_HELD_ITEM
s32 fn_8019EB50(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_SET_HP_EQUAL_TO_USER
s32 fn_8019EB54(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    s32 attackerHP = fn_80180A9C(trainer, attacker);
    s32 defenderHP = fn_80180A9C(trainer, defender);
    return (defenderHP <= attackerHP) ? 0 : defenderHP - attackerHP;
}

void fn_8019EBB8(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker) {
    Unk8019DE78 *moveData = fn_8019DE78(attacker);
    u16 attackerHP = fn_80180A9C(trainer, attacker);
    u16 attackerMaxHP = fn_80180AC8(trainer, attacker);
    u16 power = fn_801C68C8(moveData);
    u16 scaledPower = power * attackerHP / attackerMaxHP;
    if (scaledPower == 0) {
        scaledPower = 1;
    }
    fn_801C6960(moveData, scaledPower);
}

// TODO BATTLE_EFFECT_DECREASE_POWER_WITH_LESS_USER_HP
s32 fn_8019EC48(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801C256C(trainer, move, attacker, defender, FALSE, fn_8019EBB8, 0);
}

// TODO BATTLE_EFFECT_SWITCH_ABILITIES
s32 fn_8019EC68(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_MAKE_SHARED_MOVES_UNUSEABLE
s32 fn_8019EC70(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_HEAL_STATUS
s32 fn_8019EC78(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_REMOVE_ALL_PP_ON_DEFEAT
s32 fn_8019EC80(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_STEAL_STATUS_MOVE
s32 fn_8019EC88(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

void fn_8019EC90(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker) {
    Unk8019DE78 *moveData = fn_8019DE78(attacker);
    u16 attackerSpecies = fn_80180A4C(trainer, attacker);
    s32 damage = fn_803D3400(lbl_8063CE34.speciesData.fn_80391DEC(attackerSpecies));
    fn_801C6960(moveData, damage);
}

// TODO BATTLE_EFFECT_INCREASE_POWER_WITH_WEIGHT
s32 fn_8019ED0C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801C256C(trainer, move, attacker, defender, FALSE, fn_8019EC90, 0);
}

// TODO BATTLE_EFFECT_SECRET_POWER
s32 fn_8019ED2C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_RECOIL_THIRD
s32 fn_8019ED30(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_CONFUSE_ALL
s32 fn_8019ED34(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_HIGH_CRITICAL_BURN_HIT
s32 fn_8019ED3C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_HALVE_ELECTRIC_DAMAGE
s32 fn_8019ED40(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_BADLY_POISON_HIT
s32 fn_8019ED48(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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

// TODO BATTLE_EFFECT_CHANGE_TYPE_WITH_WEATHER
s32 fn_8019EDE0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    u8 weather = fn_80181718(trainer, NULL, 1);
    s32 damage = fn_801C256C(trainer, move, attacker, defender, FALSE, fn_8019ED4C, 0);
    if (weather != 0) {
        damage *= 2;
    }
    return damage;
}

// TODO BATTLE_EFFECT_USER_SP_ATK_DOWN_2
s32 fn_8019EE5C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_ATK_DEF_DOWN
s32 fn_8019EE60(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_DEF_SPD_UP
s32 fn_8019EE68(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_HIT_FLY
s32 fn_8019EE70(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_ATK_DEF_UP
s32 fn_8019EE74(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_HIGH_CRITICAL_POISON_HIT
s32 fn_8019EE7C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_HALVE_FIRE_DAMAGE
s32 fn_8019EE80(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_SP_ATK_SP_DEF_UP
s32 fn_8019EE88(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_ATK_SPD_UP
s32 fn_8019EE90(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_CAMOUFLAGE
s32 fn_8019EE98(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_HEAL_HALF_REMOVE_FLYING_TYPE
s32 fn_8019EEA0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_GRAVITY
s32 fn_8019EEA8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_IGNORE_EVATION_REMOVE_DARK_IMMUNE
s32 fn_8019EEB0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D910(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_DOUBLE_POWER_HEAL_SLEEP
s32 fn_8019EEB4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    s32 damage = fn_8019D8E4(trainer, move, attacker, defender);
    if (fn_8017EBC8(defender) & MON_CONDITION_SLEEP) {
        damage *= 2;
    }
    return damage;
}

// TODO BATTLE_EFFECT_SPEED_DOWN_HIT
s32 fn_8019EF10(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_POWER_BASED_ON_LOW_SPEED
s32 fn_8019EF20(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_FAINT_AND_FULL_HEAL_NEXT_MON
s32 fn_8019EF30(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_DOUBLE_POWER_WHEN_BELOW_HALF
s32 fn_8019EF38(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_NATURAL_GIFT
s32 fn_8019EF48(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_REMOVE_PROTECT
s32 fn_8019EF58(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_EAT_BERRY
s32 fn_8019EF68(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_DOUBLE_SPEED_3_TURNS
s32 fn_8019EF78(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_RANDOM_STAT_UP_2
s32 fn_8019EF80(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_METAL_BURST
s32 fn_8019EF88(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_SWITCH_HIT
s32 fn_8019EF98(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_DEF_SPD_DOWN_HIT
s32 fn_8019EFA8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_DOUBLE_POWER_IF_MOVING_SECOND
s32 fn_8019EFB8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_DOUBLE_POWER_IF_TARGET_HIT
s32 fn_8019EFC8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_PREVENT_ITEM_USE
s32 fn_8019EFD8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_FLING
s32 fn_8019EFE0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_TRANSFER_STATUS
s32 fn_8019EFF0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_HIGHER_POWER_WHEN_LOW_PP
s32 fn_8019EFF8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_PREVENT_HEALING
s32 fn_8019F008(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_INCREASE_POWER_WITH_MORE_HP
s32 fn_8019F010(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_SWAP_ATK_DEF
s32 fn_8019F020(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_SUPRESS_ABILITY
s32 fn_8019F028(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_PREVENT_CRITS
s32 fn_8019F030(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_USE_MOVE_FIRST
s32 fn_8019F038(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_USE_LAST_USED_MOVE
s32 fn_8019F040(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_SWAP_ATK_SP_ATK_STAT_CHANGES
s32 fn_8019F048(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_SWAP_DEF_SP_DEF_STAT_CHANGES
s32 fn_8019F050(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_INCREASE_POWER_WITH_MORE_STAT_UP
s32 fn_8019F058(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_FAIL_IF_NOT_USED_ALL_OTHER_MOVES
s32 fn_8019F068(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_SET_ABILITY_TO_INSOMNIA
s32 fn_8019F078(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_HIT_FIRST_IF_TARGET_ATTACKING
s32 fn_8019F080(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_TOXIC_SPIKES
s32 fn_8019F090(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_SWAP_STAT_CHANGES
s32 fn_8019F098(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_RESTORE_HP_EVERY_TURN
s32 fn_8019F0A0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_GIVE_GROUND_IMMUNITY
s32 fn_8019F0A8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_RECOIL_BURN_HIT
s32 fn_8019F0B0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_STRUGGLE
s32 fn_8019F0C0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_DIVE
s32 fn_8019F0D0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_DIG
s32 fn_8019F0E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_DOUBLE_DAMAGE_DIVE
s32 fn_8019F0F0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_REMOVE_HAZARDS_SCREENS_EVA_DOWN
s32 fn_8019F100(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_TRICK_ROOM
s32 fn_8019F108(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_BLIZZARD
s32 fn_8019F110(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_WHIRLPOOL
s32 fn_8019F120(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_RECOIL_PARALYZE_HIT
s32 fn_8019F128(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_BOUNCE
s32 fn_8019F138(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_UNUSED_264
s32 fn_8019F148(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_SP_ATK_DOWN_2_OPPOSITE_GENDER
s32 fn_8019F150(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_STEALTH_ROCK
s32 fn_8019F158(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_CHATTER
s32 fn_8019F160(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_JUDGEMENT
s32 fn_8019F170(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_RECOIL_HALF
s32 fn_8019F180(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_FAINT_FULL_RESTORE_NEXT_MON
s32 fn_8019F190(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_LOWER_SP_DEF_2_HIT
s32 fn_8019F198(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_SHADOW_FORCE
s32 fn_8019F1A8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_FLINCH_BURN_HIT
s32 fn_8019F1B8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_FLINCH_FREEZE_HIT
s32 fn_8019F1C8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_FLINCH_PARALYZE_HIT
s32 fn_8019F1D8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

// TODO BATTLE_EFFECT_RAISE_SP_ATK_HIT
s32 fn_8019F1E8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8019D8E4(trainer, move, attacker, defender);
}

s32 fn_8019F1F8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_HIT
s32 fn_8019F200(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_STATUS_SLEEP
s32 fn_8019F21C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_POISON_HIT
s32 fn_8019F224(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_RECOVER_HALF_DAMAGE_DEALT
s32 fn_8019F240(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_BURN_HIT
s32 fn_8019F25C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_FREEZE_HIT
s32 fn_8019F278(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_PARALYZE_HIT
s32 fn_8019F294(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_HALVE_DEFENSE
s32 fn_8019F2B0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_RECOVER_DAMAGE_SLEEP
s32 fn_8019F2CC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_COPY_MOVE
s32 fn_8019F2E8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_ATK_UP
s32 fn_8019F2F0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_DEF_UP
s32 fn_8019F2F8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_SP_ATK_UP
s32 fn_8019F300(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_EVA_UP
s32 fn_8019F308(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_BYPASS_ACCURACY
s32 fn_8019F310(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_ATK_DOWN
s32 fn_8019F32C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_DEF_DOWN
s32 fn_8019F334(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_SPEED_DOWN
s32 fn_8019F33C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_ACC_DOWN
s32 fn_8019F344(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_EVA_DOWN
s32 fn_8019F34C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_RESET_STAT_CHANGES
s32 fn_8019F354(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_BIDE
s32 fn_8019F35C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_CONTINUE_AND_CONFUSE_SELF
s32 fn_8019F364(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_FORCE_SWITCH
s32 fn_8019F380(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_MULTI_HIT
s32 fn_8019F388(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0) * 3;
}

// TODO BATTLE_EFFECT_CONVERSION
s32 fn_8019F3C4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_FLINCH_HIT
s32 fn_8019F3CC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_RESTORE_HALF_HP
s32 fn_8019F3E8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return -(fn_80180AC8(trainer, attacker) >> 1);
}

// TODO BATTLE_EFFECT_STATUS_BADLY_POISON
s32 fn_8019F410(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_INCREASE_PRIZE_MONEY
s32 fn_8019F418(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_SET_LIGHT_SCREEN
s32 fn_8019F434(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_TRI_ATTACK
s32 fn_8019F43C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_REST
s32 fn_8019F458(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return -fn_80180AC8(trainer, attacker);
}

// TODO BATTLE_EFFECT_ONE_HIT_KO
s32 fn_8019F480(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_8017FE7C(fn_8017D118(member));
}

// TODO BATTLE_EFFECT_CHARGE_TURN_HIGH_CRIT
s32 fn_8019F4AC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_HALVE_HP
s32 fn_8019F4C8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_40_DAMAGE_FLAT
s32 fn_8019F4E4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 40;
}

// TODO BATTLE_EFFECT_BIND_HIT
s32 fn_8019F4EC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_HIGH_CRITICAL
s32 fn_8019F508(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_HIT_TWICE
s32 fn_8019F524(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0) * 2;
}

// TODO BATTLE_EFFECT_CRASH_ON_MISS
s32 fn_8019F560(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_PREVENT_STAT_REDUCTION
s32 fn_8019F57C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_CRIT_UP_2
s32 fn_8019F584(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_RECOIL_QUARTER
s32 fn_8019F58C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_STATUS_CONFUSE
s32 fn_8019F5A8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_ATK_UP_2
s32 fn_8019F5B0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_DEF_UP_2
s32 fn_8019F5B8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_SPEED_UP_2
s32 fn_8019F5C0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_SP_ATK_UP_2
s32 fn_8019F5C8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_SP_DEF_UP_2
s32 fn_8019F5D0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_TRANSFORM
s32 fn_8019F5D8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_ATK_DOWN_2
s32 fn_8019F5E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_DEF_DOWN_2
s32 fn_8019F5E8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_SPEED_DOWN_2
s32 fn_8019F5F0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_SP_DEF_DOWN_2
s32 fn_8019F5F8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_SET_REFLECT
s32 fn_8019F600(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_STATUS_POISON
s32 fn_8019F608(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_STATUS_PARALYZE
s32 fn_8019F610(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_LOWER_ATTACK_HIT
s32 fn_8019F618(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_LOWER_DEFENSE_HIT
s32 fn_8019F634(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_LOWER_SPEED_HIT
s32 fn_8019F650(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_LOWER_SP_ATK_HIT
s32 fn_8019F66C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_LOWER_SP_DEF_HIT
s32 fn_8019F688(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_LOWER_ACCURACY_HIT
s32 fn_8019F6A4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_CHARGE_TURN_HIGH_CRIT_FLINCH
s32 fn_8019F6C0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_CONFUSE_HIT
s32 fn_8019F6DC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_POISON_MULTI_HIT
s32 fn_8019F6F8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0) * 2;
}

// TODO BATTLE_EFFECT_PRIORITY_NEG_1_BYPASS_ACCURACY
s32 fn_8019F734(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_SET_SUBSTITUTE
s32 fn_8019F750(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_RECHARGE_AFTER
s32 fn_8019F758(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_RAISE_ATK_WHEN_HIT
s32 fn_8019F774(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_COPY_MOVE_FOR_BATTLE
s32 fn_8019F77C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_CALL_RANDOM_MOVE
s32 fn_8019F784(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_STATUS_LEECH_SEED
s32 fn_8019F78C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_DO_NOTHING
s32 fn_8019F794(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_DISABLE
s32 fn_8019F79C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_LEVEL_DAMAGE_FLAT
s32 fn_8019F7A4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_80180A74(trainer, attacker);
}

// TODO BATTLE_EFFECT_RANDOM_DAMAGE_1_TO_150_LEVEL
s32 fn_8019F7C8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_80180A74(trainer, attacker);
}

// TODO BATTLE_EFFECT_COUNTER
s32 fn_8019F7EC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_ENCORE
s32 fn_8019F7F4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_AVERAGE_HP
s32 fn_8019F7FC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    s32 attackerHP = fn_80180A9C(trainer, attacker);
    s32 memberHP = fn_8017FE7C(fn_8017D118(member));
    return memberHP - (attackerHP + memberHP) / 2;
}

// TODO BATTLE_EFFECT_DAMAGE_WHILE_ASLEEP
s32 fn_8019F854(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_CONVERSION2
s32 fn_8019F870(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_NEXT_ATTACK_ALWAYS_HITS
s32 fn_8019F878(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_LEARN_MOVE_PERMANENT
s32 fn_8019F880(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_USE_RANDOM_LEARNED_MOVE_SLEEP
s32 fn_8019F888(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_KO_MON_THAT_DEFEATED_USER
s32 fn_8019F890(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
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
s32 fn_8019F938(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, fn_8019F8BC, 0);
}

// TODO BATTLE_EFFECT_DECREASE_LAST_MOVE_PP
s32 fn_8019F958(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 5;
}

// TODO BATTLE_EFFECT_LEAVE_WITH_1_HP
s32 fn_8019F960(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    u16 hp = fn_8017FE7C(fn_8017D118(member));
    s32 damage = fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
    if (hp <= damage) {
        damage = hp - 1;
    }
    return damage;
}

// TODO BATTLE_EFFECT_CURE_PARTY_STATUS
s32 fn_8019F9DC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_PRIORITY_1
s32 fn_8019F9E4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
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
s32 fn_8019FA84(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    s32 damage = fn_801C297C(trainer, move, attacker, member, FALSE, fn_8019FA00, 0);
    damage += fn_801C297C(trainer, move, attacker, member, FALSE, fn_8019FA2C, 0);
    return damage + fn_801C297C(trainer, move, attacker, member, FALSE, fn_8019FA58, 0);
}

// TODO BATTLE_EFFECT_STEAL_HELD_ITEM
s32 fn_8019FB30(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_PREVENT_ESCAPE
s32 fn_8019FB4C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_STATUS_NIGHTMARE
s32 fn_8019FB54(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_EVA_UP_2_MINIMIZE
s32 fn_8019FB5C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_CURSE
s32 fn_8019FB64(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_PROTECT
s32 fn_8019FB6C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_SET_SPIKES
s32 fn_8019FB74(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_FORESIGHT
s32 fn_8019FB7C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_ALL_FAINT_3_TURNS
s32 fn_8019FB84(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_WEATHER_SANDSTORM
s32 fn_8019FB8C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_SURVIVE_WITH_1_HP
s32 fn_8019FB94(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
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
s32 fn_8019FC0C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, fn_8019FB9C, 0);
}

// TODO BATTLE_EFFECT_ATK_UP_2_STATUS_CONFUSION
s32 fn_8019FC2C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_DOUBLE_POWER_EACH_TURN
s32 fn_8019FC34(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_INFATUATE
s32 fn_8019FC50(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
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
s32 fn_8019FCC4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, fn_8019FC58, 0);
}

void fn_8019FCE4(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker) {
    fn_801C6960(fn_8019DE78(attacker), 40);
}

// TODO BATTLE_EFFECT_RANDOM_POWER_MAYBE_HEAL
s32 fn_8019FD10(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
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
s32 fn_8019FDA0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, fn_8019FD30, 0);
}

// TODO BATTLE_EFFECT_PREVENT_STATUS
s32 fn_8019FDC0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_THAW_AND_BURN_HIT
s32 fn_8019FDC8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

void fn_8019FDE4(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker) {
    fn_801C6960(fn_8019DE78(attacker), 70);
}

// TODO BATTLE_EFFECT_PSYWAVE
s32 fn_8019FE10(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, fn_8019FDE4, 0);
}

// TODO BATTLE_EFFECT_PASS_STATS_AND_STATUS
s32 fn_8019FE30(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_HIT_BEFORE_SWITCH
s32 fn_8019FE38(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0) * 2;
}

// TODO BATTLE_EFFECT_REMOVE_HAZARDS_AND_BINDING
s32 fn_8019FE74(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_20_DAMAGE_FLAT
s32 fn_8019FE90(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 20;
}

// TODO BATTLE_EFFECT_HEAL_HALF_MORE_IN_SUN
s32 fn_8019FE98(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    u8 weather = fn_80181718(trainer, NULL, 1);
    s32 healedHP;
    if (weather == BATTLE_WEATHER_NONE) {
        healedHP = fn_80180AC8(trainer, attacker) >> 1;
    } else if (weather == BATTLE_WEATHER_SUNNY) {
        healedHP = fn_80180AC8(trainer, attacker) * 20 / 30;
    } else {
        healedHP = fn_80180AC8(trainer, attacker) >> 2;
    }
    return -healedHP;
}

// TODO BATTLE_EFFECT_UNUSED_133
s32 fn_8019FF30(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_8019FE98(trainer, attacker, move, member);
}

// TODO BATTLE_EFFECT_UNUSED_134
s32 fn_8019FF34(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_8019FE98(trainer, attacker, move, member);
}

void fn_8019FF38(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker) {
    Unk8019DE78 *moveData = fn_8019DE78(attacker);
    u8 type;
    u16 power;
    fn_801C6270(fn_801C3AC8(attacker), &power, &type);
    fn_801C6960(moveData, power);
    fn_801C6970(moveData, type);
}

// TODO BATTLE_EFFECT_RANDOM_POWER_BASED_ON_IVS
s32 fn_8019FFA0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, fn_8019FF38, 0);
}

// TODO BATTLE_EFFECT_WEATHER_RAIN
s32 fn_8019FFC0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_WEATHER_SUN
s32 fn_8019FFC8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_RAISE_DEF_HIT
s32 fn_8019FFD0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_RAISE_ATTACK_HIT
s32 fn_8019FFEC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_RAISE_ALL_STATS_HIT
s32 fn_801A0008(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_MAX_ATK_LOSE_HALF_MAX_HP
s32 fn_801A0024(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_COPY_STAT_CHANGES
s32 fn_801A002C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_MIRROR_COAT
s32 fn_801A0034(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_CHARGE_TURN_DEF_UP
s32 fn_801A003C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_FLINCH_DOUBLE_DAMAGE_FLY_OR_BOUNCE
s32 fn_801A0058(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_DOUBLE_DAMAGE_DIG
s32 fn_801A0074(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_HIT_IN_3_TURNS
s32 fn_801A0090(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    s32 damage;
    u16 power = fn_8017F5C8(trainer, attacker, move);
    u32 moveType = fn_8017F464(trainer, move, attacker);
    damage =
        fn_801C2984(attacker, member, (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OWN_SIDE, member), move, power, moveType);
    if (fn_80180E1C(trainer, attacker, 50) == TRUE) {
        damage = damage * 15 / 10;
    }
    return damage;
}

// TODO BATTLE_EFFECT_DOUBLE_DAMAGE_FLY_OR_BOUNCE
s32 fn_801A013C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_FLINCH_MINIMIZE_DOUBLE_HIT
s32 fn_801A0158(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_SKIP_CHARGE_TURN_IN_SUN
s32 fn_801A0174(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_THUNDER
s32 fn_801A0190(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_FLEE_FROM_WILD_BATTLE
s32 fn_801A01AC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_BEAT_UP
s32 fn_801A01B4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    Unk8017CE00 *members[24];
    s32 sum = 0;
    u16 memberCount = fn_801C05F0(NULL, trainer, members, TRUE, TRUE);
    u16 i;
    for (i = 0; i < memberCount; i++) {
        u16 species = fn_8017FE6C(trainer, members[i]);
        u8 level = fn_8017FE74(trainer, members[i]);
        u16 targetSpecies = fn_8017FE6C(trainer, member);
        u8 targetLevel = fn_8017FE74(trainer, member);
        sum += fn_801C24B4(move, species, level, targetSpecies, targetLevel);
    }
    return sum;
}

// TODO BATTLE_EFFECT_FLY
s32 fn_801A028C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_DEF_UP_DOUBLE_ROLLOUT_POWER
s32 fn_801A02A8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_UNUSED_157
s32 fn_801A02B0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return -(fn_80180AC8(trainer, attacker) >> 1);
}

// TODO BATTLE_EFFECT_ALWAYS_FLINCH_FIRST_TURN_ONLY
s32 fn_801A02D8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_UPROAR
s32 fn_801A02E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_STOCKPILE
s32 fn_801A02FC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_SPIT_UP
s32 fn_801A0304(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    s16 stockpileCount = 1;
    if (fn_8019E89C(attacker)) {
        stockpileCount = fn_8019E89C(attacker);
    }
    return stockpileCount * fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_SWALLOW
s32 fn_801A0388(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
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
s32 fn_801A0410(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_TORMENT
s32 fn_801A0418(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_SP_ATK_UP_CAUSE_CONFUSION
s32 fn_801A0420(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_STATUS_BURN
s32 fn_801A0428(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_FAINT_AND_ATK_SP_ATK_DOWN_2
s32 fn_801A0430(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_DOUBLE_POWER_WHEN_STATUSED
s32 fn_801A0438(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    s32 damage = fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
    if (fn_80180C24(trainer, attacker) == TRUE) {
        damage *= 2;
    }
    return damage;
}

// TODO BATTLE_EFFECT_HIT_LAST_WHIFF_IF_HIT
s32 fn_801A04A4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_DOUBLE_POWER_AND_CURE_PARALYSIS
s32 fn_801A04C0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_MAKE_GLOBAL_TARGET
s32 fn_801A04DC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_NATURE_POWER
s32 fn_801A04E4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    u8 terrain;
    u16 terrainMove;
    if (lbl_8063F24C == NULL) {
        terrain = 0;
    } else {
        terrain = lbl_8063F24C->_D;
    }
    terrainMove = fn_803D5004(terrain);
    if (fn_801C6728(terrainMove) != fn_801C6728(move)) {
        return fn_8019C4E8(trainer, attacker, terrainMove, member, TRUE);
    }
    return 0;
}

// TODO BATTLE_EFFECT_SP_DEF_UP_DOUBLE_ELECTRIC_POWER
s32 fn_801A0584(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_TAUNT
s32 fn_801A058C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_BOOST_ALLY_POWER_BY_50_PERCENT
s32 fn_801A0594(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_SWITCH_HELD_ITEMS
s32 fn_801A059C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_COPY_ABILITY
s32 fn_801A05A4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_HEAL_IN_3_TURNS
s32 fn_801A05AC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_USE_RANDOM_ALLY_MOVE
s32 fn_801A05B4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_GROUND_TRAP_USER_CONTINUOUS_HEAL
s32 fn_801A05BC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_LOWER_OWN_ATK_AND_DEF
s32 fn_801A05C4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_APPLY_MAGIC_COAT
s32 fn_801A05E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_RECYCLE
s32 fn_801A05E8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_DOUBLE_POWER_IF_HIT
s32 fn_801A05F0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_REMOVE_SCREENS
s32 fn_801A060C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_STATUS_SLEEP_NEXT_TURN
s32 fn_801A0628(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_REMOVE_HELD_ITEM
s32 fn_801A0630(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_SET_HP_EQUAL_TO_USER
s32 fn_801A064C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    s32 attackerHP = fn_80180A9C(trainer, attacker);
    s32 memberHP = fn_8017FE7C(fn_8017D118(member));
    return (memberHP <= attackerHP) ? 0 : memberHP - attackerHP;
}

void fn_801A06AC(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker) {
    Unk8019DE78 *moveData = fn_8019DE78(attacker);
    u16 attackerHP = fn_80180A9C(trainer, attacker);
    u16 attackerMaxHP = fn_80180AC8(trainer, attacker);
    u16 power = fn_801C68C8(moveData);
    u16 scaledPower = power * attackerHP / attackerMaxHP;
    if (scaledPower == 0) {
        scaledPower = 1;
    }
    fn_801C6960(moveData, scaledPower);
}

// TODO BATTLE_EFFECT_DECREASE_POWER_WITH_LESS_USER_HP
s32 fn_801A073C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, fn_801A06AC, 0);
}

// TODO BATTLE_EFFECT_SWITCH_ABILITIES
s32 fn_801A075C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_MAKE_SHARED_MOVES_UNUSEABLE
s32 fn_801A0764(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_HEAL_STATUS
s32 fn_801A076C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_REMOVE_ALL_PP_ON_DEFEAT
s32 fn_801A0774(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_STEAL_STATUS_MOVE
s32 fn_801A077C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

void fn_801A0784(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker) {
    Unk8019DE78 *moveData = fn_8019DE78(attacker);
    u16 attackerSpecies = fn_80180A4C(trainer, attacker);
    s32 damage = fn_803D3400(lbl_8063CE34.speciesData.fn_80391DEC(attackerSpecies));
    fn_801C6960(moveData, damage);
}

// TODO BATTLE_EFFECT_INCREASE_POWER_WITH_WEIGHT
s32 fn_801A0800(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, fn_801A0784, 0);
}

// TODO BATTLE_EFFECT_SECRET_POWER
s32 fn_801A0820(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_RECOIL_THIRD
s32 fn_801A083C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_CONFUSE_ALL
s32 fn_801A0858(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_HIGH_CRITICAL_BURN_HIT
s32 fn_801A0860(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_HALVE_ELECTRIC_DAMAGE
s32 fn_801A087C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_BADLY_POISON_HIT
s32 fn_801A0884(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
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

// TODO BATTLE_EFFECT_CHANGE_TYPE_WITH_WEATHER
s32 fn_801A0934(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    u8 weather = fn_80181718(trainer, NULL, 1);
    s32 damage = fn_801C297C(trainer, move, attacker, member, FALSE, fn_801A08A0, 0);
    if (weather != 0) {
        damage *= 2;
    }
    return damage;
}

// TODO BATTLE_EFFECT_USER_SP_ATK_DOWN_2
s32 fn_801A09B0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_ATK_DEF_DOWN
s32 fn_801A09CC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_DEF_SPD_UP
s32 fn_801A09D4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_HIT_FLY
s32 fn_801A09DC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_ATK_DEF_UP
s32 fn_801A09F8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_HIGH_CRITICAL_POISON_HIT
s32 fn_801A0A00(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return fn_801C297C(trainer, move, attacker, member, FALSE, NULL, 0);
}

// TODO BATTLE_EFFECT_HALVE_FIRE_DAMAGE
s32 fn_801A0A1C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_SP_ATK_SP_DEF_UP
s32 fn_801A0A24(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_ATK_SPD_UP
s32 fn_801A0A2C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_CAMOUFLAGE
s32 fn_801A0A34(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_HEAL_HALF_REMOVE_FLYING_TYPE
s32 fn_801A0A3C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_GRAVITY
s32 fn_801A0A44(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_IGNORE_EVATION_REMOVE_DARK_IMMUNE
s32 fn_801A0A4C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_DOUBLE_POWER_HEAL_SLEEP
s32 fn_801A0A54(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_SPEED_DOWN_HIT
s32 fn_801A0A5C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_POWER_BASED_ON_LOW_SPEED
s32 fn_801A0A64(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_FAINT_AND_FULL_HEAL_NEXT_MON
s32 fn_801A0A6C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_DOUBLE_POWER_WHEN_BELOW_HALF
s32 fn_801A0A74(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_NATURAL_GIFT
s32 fn_801A0A7C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_REMOVE_PROTECT
s32 fn_801A0A84(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_EAT_BERRY
s32 fn_801A0A8C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_DOUBLE_SPEED_3_TURNS
s32 fn_801A0A94(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_RANDOM_STAT_UP_2
s32 fn_801A0A9C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_METAL_BURST
s32 fn_801A0AA4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_SWITCH_HIT
s32 fn_801A0AAC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_DEF_SPD_DOWN_HIT
s32 fn_801A0AB4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_DOUBLE_POWER_IF_MOVING_SECOND
s32 fn_801A0ABC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_DOUBLE_POWER_IF_TARGET_HIT
s32 fn_801A0AC4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_PREVENT_ITEM_USE
s32 fn_801A0ACC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_FLING
s32 fn_801A0AD4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_TRANSFER_STATUS
s32 fn_801A0ADC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_HIGHER_POWER_WHEN_LOW_PP
s32 fn_801A0AE4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_PREVENT_HEALING
s32 fn_801A0AEC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_INCREASE_POWER_WITH_MORE_HP
s32 fn_801A0AF4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_SWAP_ATK_DEF
s32 fn_801A0AFC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_SUPRESS_ABILITY
s32 fn_801A0B04(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_PREVENT_CRITS
s32 fn_801A0B0C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_USE_MOVE_FIRST
s32 fn_801A0B14(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_USE_LAST_USED_MOVE
s32 fn_801A0B1C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_SWAP_ATK_SP_ATK_STAT_CHANGES
s32 fn_801A0B24(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_SWAP_DEF_SP_DEF_STAT_CHANGES
s32 fn_801A0B2C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_INCREASE_POWER_WITH_MORE_STAT_UP
s32 fn_801A0B34(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_FAIL_IF_NOT_USED_ALL_OTHER_MOVES
s32 fn_801A0B3C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_SET_ABILITY_TO_INSOMNIA
s32 fn_801A0B44(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_HIT_FIRST_IF_TARGET_ATTACKING
s32 fn_801A0B4C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_TOXIC_SPIKES
s32 fn_801A0B54(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_SWAP_STAT_CHANGES
s32 fn_801A0B5C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_RESTORE_HP_EVERY_TURN
s32 fn_801A0B64(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_GIVE_GROUND_IMMUNITY
s32 fn_801A0B6C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_RECOIL_BURN_HIT
s32 fn_801A0B74(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_STRUGGLE
s32 fn_801A0B7C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_DIVE
s32 fn_801A0B84(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_DIG
s32 fn_801A0B8C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_DOUBLE_DAMAGE_DIVE
s32 fn_801A0B94(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_REMOVE_HAZARDS_SCREENS_EVA_DOWN
s32 fn_801A0B9C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_TRICK_ROOM
s32 fn_801A0BA4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_BLIZZARD
s32 fn_801A0BAC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_WHIRLPOOL
s32 fn_801A0BB4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_RECOIL_PARALYZE_HIT
s32 fn_801A0BBC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_BOUNCE
s32 fn_801A0BC4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_UNUSED_264
s32 fn_801A0BCC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_SP_ATK_DOWN_2_OPPOSITE_GENDER
s32 fn_801A0BD4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_STEALTH_ROCK
s32 fn_801A0BDC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_CHATTER
s32 fn_801A0BE4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_JUDGEMENT
s32 fn_801A0BEC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_RECOIL_HALF
s32 fn_801A0BF4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_FAINT_FULL_RESTORE_NEXT_MON
s32 fn_801A0BFC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_LOWER_SP_DEF_2_HIT
s32 fn_801A0C04(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_SHADOW_FORCE
s32 fn_801A0C0C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_FLINCH_BURN_HIT
s32 fn_801A0C14(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_FLINCH_FREEZE_HIT
s32 fn_801A0C1C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_FLINCH_PARALYZE_HIT
s32 fn_801A0C24(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}

// TODO BATTLE_EFFECT_RAISE_SP_ATK_HIT
s32 fn_801A0C2C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8017CE00 *member) {
    return 0;
}
