#include ".unsorted/8018777C.hpp"

#include ".unsorted/8017E3F4.hpp"
#include ".unsorted/80185AE0.hpp"
#include ".unsorted/8019A8B0.hpp"
#include ".unsorted/8019BEC4.hpp"
#include ".unsorted/801A5A54.hpp"
#include ".unsorted/801BF200.hpp"
#include ".unsorted/8038F1CC.hpp"
#include "ds/battle/battle_constants.hpp"
#include "ds/battle/battle_lib.hpp"
#include "ds/battle/battle_mon.hpp"
#include "ds/constants/abilities.hpp"
#include "ds/constants/items.hpp"
#include "ds/constants/moves.hpp"
#include "ds/constants/types.hpp"
#include "ds/pokemon.hpp"

extern Unk8063F248 *lbl_8063F248;
extern Unk8063F24C *lbl_8063F24C;

// TODO Returns the index of one of the moves with the best score, or -1 when none is above the minimum
s8 fn_8018777C(u8 *scores, s16 *moveSlots, u16 count, u8 minimum) {
    u8 bestIndexes[64];
    u8 best = minimum;
    u8 bestCount;
    u8 i;
    u32 *seed;
    s8 index;
    for (i = 0; i < count; i++) {
        if (scores[moveSlots[i]] > best) {
            bestIndexes[0] = i;
            best = scores[moveSlots[i]];
            bestCount = 1;
        } else if (best == scores[moveSlots[i]] && best > minimum) {
            bestIndexes[bestCount++] = i;
        }
    }
    seed = GSmath::getRandSeed();
    *seed = *seed * 0x343FD + 0x269EC3;
    index = bestIndexes[(u16)(*seed >> 16) % bestCount];
    if (best <= minimum) {
        return -1;
    }
    return index;
}

// TODO Second function of most entries of lbl_804211E0
BOOL fn_80187868(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, Unk8048DFB8 **opponents, u16 opponentCount) {
    return FALSE;
}

// TODO Uses Blizzard or Rock Slide when the evasion of an opponent is at its lowest
BOOL fn_80187870(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, Unk8048DFB8 **opponents, u16 opponentCount) {
    u16 moves[LEARNED_MOVES_MAX];
    s16 moveSlots[LEARNED_MOVES_MAX];
    u8 scores[LEARNED_MOVES_MAX];
    s8 index;
    Unk8048DFB8 *target;
    u8 targetCount;
    u16 moveCount;
    u8 i;
    moveCount = fn_801810F4(trainer, battler, moves, moveSlots, 1);
    targetCount = 0;
    for (i = 0; i < opponentCount; i++) {
        if (opponents[i] != NULL && fn_80181B40(trainer, opponents[i]) == TRUE) {
            targetCount++;
        }
    }
    if (targetCount == 0) {
        return FALSE;
    }
    for (i = 0; i < moveCount; i++) {
        scores[moveSlots[i]] = 50;
        if (fn_80182D00(trainer, battler, moves[i]) == 0) {
            scores[moveSlots[i]] = 0;
        }
        if (moves[i] != MOVE_BLIZZARD && moves[i] != MOVE_ROCK_SLIDE) {
            scores[moveSlots[i]] = 0;
        }
    }
    index = fn_8018777C(scores, moveSlots, moveCount, 0);
    if (index < 0) {
        return FALSE;
    }
    if (targetCount >= 2) {
        target = fn_80185074(trainer, battler, opponents, opponentCount, moves[index], -1);
    } else {
        for (i = 0; i < opponentCount; i++) {
            if (opponents[i] != NULL && fn_80181B40(trainer, opponents[i]) == TRUE) {
                target = opponents[i];
                break;
            }
        }
    }
    if (target == NULL) {
        return FALSE;
    }
    fn_801858D0(battler, target, moves[index], moveSlots[index]);
    return TRUE;
}

// TODO Switches a battler whose ability was replaced by Truant or Slow Start
BOOL fn_80187A60(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, Unk8048DFB8 **opponents, u16 opponentCount) {
    u16 moves[LEARNED_MOVES_MAX];
    s16 moveSlots[LEARNED_MOVES_MAX];
    u32 battleType;
    Unk8017CE00 *member;
    if (lbl_8063F24C == NULL) {
        battleType = 0;
    } else {
        battleType = lbl_8063F24C->battleType;
    }
    fn_801810F4(trainer, battler, moves, moveSlots, 1);
    if (fn_80182848(trainer, battler, ABILITY_TRUANT) != 2 && fn_80182848(trainer, battler, ABILITY_SLOW_START) != 2) {
        return FALSE;
    }
    if (fn_8017FB0C(trainer, fn_8017F05C(battler), ABILITY_TRUANT) == TRUE) {
        return FALSE;
    }
    if (fn_8017FB0C(trainer, fn_8017F05C(battler), ABILITY_SLOW_START) == TRUE) {
        return FALSE;
    }
    if (fn_80182350(trainer, battler, MOVE_TRANSFORM) == 2) {
        return FALSE;
    }
    member = fn_8019B130(trainer, battleType, 1, battler);
    if (member == NULL) {
        return FALSE;
    }
    fn_801859A8(battler, member);
    return TRUE;
}

// TODO Uses Protect, then Baton Pass, once the stages of the battler are high
BOOL fn_80187BAC(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, Unk8048DFB8 **opponents, u16 opponentCount) {
    u16 moves[LEARNED_MOVES_MAX];
    s16 moveSlots[LEARNED_MOVES_MAX];
    u8 scores[LEARNED_MOVES_MAX];
    u32 wantedMove = MOVE_NONE;
    s8 index;
    u8 i;
    u16 moveCount = fn_801810F4(trainer, battler, moves, moveSlots, 1);
    u16 lastMove = fn_80181380(trainer, battler);
    u8 attackStage = fn_801817D0(trainer, battler);
    u8 speedStage = fn_80181850(trainer, battler);
    if (lastMove == MOVE_PROTECT && speedStage >= 7) {
        wantedMove = MOVE_BATON_PASS;
    }
    if (lastMove != MOVE_PROTECT && attackStage >= 7 && speedStage >= 7) {
        wantedMove = MOVE_PROTECT;
    }
    for (i = 0; i < moveCount; i++) {
        scores[moveSlots[i]] = 50;
        if (fn_80182D00(trainer, battler, moves[i]) == 0) {
            scores[moveSlots[i]] = 0;
        }
        if (wantedMove != moves[i] || wantedMove == MOVE_NONE) {
            scores[moveSlots[i]] = 0;
        }
    }
    index = fn_8018777C(scores, moveSlots, moveCount, 0);
    if (index < 0) {
        return FALSE;
    }
    if (battler == NULL) {
        return FALSE;
    }
    fn_801858D0(battler, battler, moves[index], moveSlots[index]);
    return TRUE;
}

// TODO Uses Protect, Baton Pass or Psych Up, chosen from the last move and the stages of the two battlers
BOOL fn_80187D38(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, Unk8048DFB8 **opponents, u16 opponentCount) {
    u16 moves[LEARNED_MOVES_MAX];
    s16 moveSlots[LEARNED_MOVES_MAX];
    u8 scores[LEARNED_MOVES_MAX];
    u8 i;
    u32 wantedMove = MOVE_NONE;
    s8 index;
    Unk8048DFB8 *target;
    u16 moveCount = fn_801810F4(trainer, battler, moves, moveSlots, 1);
    u16 lastMove = fn_80181380(trainer, battler);
    Unk8048DFB8 *partner = (Unk8048DFB8 *)fn_801C0AAC(UNK_801C0AAC_PARTNER_BATTLER, battler);
    u8 attackStage = fn_801817D0(trainer, battler);
    u8 speedStage = fn_80181850(trainer, battler);
    u8 partnerSpeedStage = fn_80181850(trainer, partner);
    switch (lastMove) {
        case MOVE_PROTECT:
            if (speedStage >= 7) {
                wantedMove = MOVE_BATON_PASS;
            }
            break;
        case MOVE_PSYCH_UP:
            if (speedStage >= 7) {
                wantedMove = MOVE_BATON_PASS;
            }
            break;
        case MOVE_FAKE_OUT:
            if (partnerSpeedStage >= 7) {
                wantedMove = MOVE_PSYCH_UP;
            }
            break;
        default:
            if (attackStage >= 7 && speedStage >= 7) {
                wantedMove = MOVE_PROTECT;
            }
            break;
    }
    for (i = 0; i < moveCount; i++) {
        scores[moveSlots[i]] = 50;
        if (fn_80182D00(trainer, battler, moves[i]) == 0) {
            scores[moveSlots[i]] = 0;
        }
        if (wantedMove != moves[i] || wantedMove == MOVE_NONE) {
            scores[moveSlots[i]] = 0;
        }
    }
    index = fn_8018777C(scores, moveSlots, moveCount, 0);
    if (index < 0) {
        return FALSE;
    }
    target = wantedMove == MOVE_PSYCH_UP ? partner : battler;
    if (target == NULL) {
        return FALSE;
    }
    fn_801858D0(battler, target, moves[index], moveSlots[index]);
    return TRUE;
}

// TODO Returns the index of the other half of a pair, or -1
s8 fn_80187F34(u8 arg0) {
    if (arg0 == 0) {
        return 1;
    }
    if (arg0 == 1) {
        return 0;
    }
    return -1;
}

// TODO First function of entry 0 of lbl_804211E0
u32 fn_80187F54(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    return FALSE;
}

// TODO Sunny Day, then Solar Beam
u32 fn_80187F5C(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 pairCount = 0;
    u8 i;
    s16 chance;
    s16 score;
    for (i = 0; i < 64; i++) {
        fn_80182A74(&pairs[i]);
    }
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    if (fn_801BF4C0(NULL, FALSE) == BATTLE_WEATHER_SUNNY) {
        return FALSE;
    }
    for (i = 0; i < count; i++) {
        if (battlers[i] != NULL && (fn_80180618(trainer, battlers[i], ABILITY_AIR_LOCK) == TRUE ||
                                    fn_80180618(trainer, battlers[i], ABILITY_CLOUD_NINE) == TRUE)) {
            return FALSE;
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (opponents[i] != NULL && (fn_80182848(trainer, opponents[i], ABILITY_AIR_LOCK) >= 1 ||
                                     fn_80182848(trainer, opponents[i], ABILITY_CLOUD_NINE) >= 1)) {
            return FALSE;
        }
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_SUNNY_DAY, 1, MOVE_SOLAR_BEAM);
    fn_8018563C(trainer, pairs, &pairCount, MOVE_SUNNY_DAY, 1);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    for (i = 0; i < opponentCount; i++) {
        if (opponents[i] == NULL) {
            continue;
        }
        if (fn_801807FC(trainer, opponents[i], TYPE_FIRE) == TRUE) {
            chance = fn_8017F244(chance, -10);
        }
        if (fn_80182848(trainer, opponents[i], ABILITY_CHLOROPHYLL) >= 1) {
            chance = fn_8017F244(chance, -10);
        }
        if (fn_80182848(trainer, opponents[i], ABILITY_SOLAR_POWER) >= 1) {
            chance = fn_8017F244(chance, -10);
        }
        if (fn_80182848(trainer, opponents[i], ABILITY_LEAF_GUARD) >= 1) {
            chance = fn_8017F244(chance, -10);
        }
        if (fn_80182848(trainer, opponents[i], ABILITY_FLOWER_GIFT) >= 1) {
            chance = fn_8017F244(chance, -10);
        }
        if (fn_80182848(trainer, opponents[i], ABILITY_DRY_SKIN) >= 1) {
            chance = fn_8017F244(chance, 10);
        }
        if (fn_80182350(trainer, opponents[i], MOVE_THUNDER) >= 1) {
            chance = fn_8017F244(chance, 10);
        }
    }
    score = fn_801863B8(pairs, pairCount, chance, trainer, battlers, opponents, arg5, BATTLE_WEATHER_SUNNY);
    if (score > 0 && score + arg6 * 100 / 255 > (u8)(fn_8017E900() % 100)) {
        for (i = 0; i < count; i++) {
            if (battlers[i] != NULL) {
                battlers[i]->_84C = 0;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// TODO Sunny Day, then a Fire move or one of fn_801C65B4
u32 fn_80188330(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 pairCount = 0;
    u8 i;
    s16 chance;
    s16 score;
    for (i = 0; i < 64; i++) {
        fn_80182A74(&pairs[i]);
    }
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    if (fn_801BF4C0(NULL, FALSE) == BATTLE_WEATHER_SUNNY) {
        return FALSE;
    }
    for (i = 0; i < count; i++) {
        if (battlers[i] != NULL && (fn_80182848(trainer, battlers[i], ABILITY_AIR_LOCK) == 2 ||
                                    fn_80182848(trainer, battlers[i], ABILITY_CLOUD_NINE) == 2)) {
            return FALSE;
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (opponents[i] != NULL && (fn_80182848(trainer, opponents[i], ABILITY_AIR_LOCK) >= 1 ||
                                     fn_80182848(trainer, opponents[i], ABILITY_CLOUD_NINE) >= 1)) {
            return FALSE;
        }
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_SUNNY_DAY, 3, TYPE_FIRE);
    fn_801843B0(trainer, pairs, &pairCount, 1, MOVE_SUNNY_DAY, 2, 1, 1);
    fn_8018563C(trainer, pairs, &pairCount, MOVE_SUNNY_DAY, 1);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    for (i = 0; i < opponentCount; i++) {
        if (opponents[i] == NULL) {
            continue;
        }
        if (fn_801807FC(trainer, opponents[i], TYPE_FIRE) == TRUE) {
            chance = fn_8017F244(chance, -10);
        }
        if (fn_80182848(trainer, opponents[i], ABILITY_CHLOROPHYLL) >= 1) {
            chance = fn_8017F244(chance, -10);
        }
        if (fn_80182848(trainer, opponents[i], ABILITY_SOLAR_POWER) >= 1) {
            chance = fn_8017F244(chance, -10);
        }
        if (fn_80182848(trainer, opponents[i], ABILITY_LEAF_GUARD) >= 1) {
            chance = fn_8017F244(chance, -10);
        }
        if (fn_80182848(trainer, opponents[i], ABILITY_FLOWER_GIFT) >= 1) {
            chance = fn_8017F244(chance, -10);
        }
        if (fn_80182848(trainer, opponents[i], ABILITY_DRY_SKIN) >= 1) {
            chance = fn_8017F244(chance, 10);
        }
        if (fn_80182350(trainer, opponents[i], MOVE_THUNDER) >= 1) {
            chance = fn_8017F244(chance, 10);
        }
    }
    score = fn_801863B8(pairs, pairCount, chance, trainer, battlers, opponents, arg5, BATTLE_WEATHER_SUNNY);
    if (score > 0 && score + arg6 * 100 / 255 > (u8)(fn_8017E900() % 100)) {
        for (i = 0; i < count; i++) {
            if (battlers[i] != NULL) {
                battlers[i]->_84C = 0;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// TODO Rain Dance, then Thunder
u32 fn_80188730(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 pairCount = 0;
    u8 i;
    s16 chance;
    s16 score;
    for (i = 0; i < 64; i++) {
        fn_80182A74(&pairs[i]);
    }
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    if (fn_801BF4C0(NULL, FALSE) == BATTLE_WEATHER_RAINING) {
        return FALSE;
    }
    for (i = 0; i < count; i++) {
        if (battlers[i] != NULL && (fn_80182848(trainer, battlers[i], ABILITY_AIR_LOCK) == 2 ||
                                    fn_80182848(trainer, battlers[i], ABILITY_CLOUD_NINE) == 2)) {
            return FALSE;
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (opponents[i] != NULL && (fn_80182848(trainer, opponents[i], ABILITY_AIR_LOCK) >= 1 ||
                                     fn_80182848(trainer, opponents[i], ABILITY_CLOUD_NINE) >= 1)) {
            return FALSE;
        }
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_RAIN_DANCE, 1, MOVE_THUNDER);
    fn_8018563C(trainer, pairs, &pairCount, MOVE_RAIN_DANCE, 1);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    for (i = 0; i < opponentCount; i++) {
        if (opponents[i] == NULL) {
            continue;
        }
        if (fn_801807FC(trainer, opponents[i], TYPE_WATER) == TRUE) {
            chance = fn_8017F244(chance, -10);
        }
        if (fn_80182848(trainer, opponents[i], ABILITY_RAIN_DISH) >= 1) {
            chance = fn_8017F244(chance, -10);
        }
        if (fn_80182848(trainer, opponents[i], ABILITY_SWIFT_SWIM) >= 1) {
            chance = fn_8017F244(chance, -10);
        }
        if (fn_80182848(trainer, opponents[i], ABILITY_DRY_SKIN) >= 1) {
            chance = fn_8017F244(chance, -10);
        }
        if (fn_80182848(trainer, opponents[i], ABILITY_HYDRATION) >= 1) {
            chance = fn_8017F244(chance, -10);
        }
        if (fn_80182350(trainer, opponents[i], MOVE_THUNDER) >= 1) {
            chance = fn_8017F244(chance, -10);
        }
    }
    score = fn_801863B8(pairs, pairCount, chance, trainer, battlers, opponents, arg5, BATTLE_WEATHER_RAINING);
    if (score > 0 && score + arg6 * 100 / 255 > (u8)(fn_8017E900() % 100)) {
        for (i = 0; i < count; i++) {
            if (battlers[i] != NULL) {
                battlers[i]->_84C = 0;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// TODO Rain Dance, then a Water move or one of fn_801C65B4
u32 fn_80188AE0(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 pairCount = 0;
    u8 i;
    s16 chance;
    s16 score;
    for (i = 0; i < 64; i++) {
        fn_80182A74(&pairs[i]);
    }
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    if (fn_801BF4C0(NULL, FALSE) == BATTLE_WEATHER_RAINING) {
        return FALSE;
    }
    for (i = 0; i < count; i++) {
        if (battlers[i] != NULL && (fn_80182848(trainer, battlers[i], ABILITY_AIR_LOCK) == 2 ||
                                    fn_80182848(trainer, battlers[i], ABILITY_CLOUD_NINE) == 2)) {
            return FALSE;
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (opponents[i] != NULL && (fn_80182848(trainer, opponents[i], ABILITY_AIR_LOCK) >= 1 ||
                                     fn_80182848(trainer, opponents[i], ABILITY_CLOUD_NINE) >= 1)) {
            return FALSE;
        }
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_RAIN_DANCE, 3, TYPE_WATER);
    fn_801843B0(trainer, pairs, &pairCount, 1, MOVE_RAIN_DANCE, 2, 1, 1);
    fn_8018563C(trainer, pairs, &pairCount, MOVE_RAIN_DANCE, 1);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    for (i = 0; i < opponentCount; i++) {
        if (opponents[i] == NULL) {
            continue;
        }
        if (fn_801807FC(trainer, opponents[i], TYPE_WATER) == TRUE) {
            chance = fn_8017F244(chance, -10);
        }
        if (fn_80182848(trainer, opponents[i], ABILITY_RAIN_DISH) >= 1) {
            chance = fn_8017F244(chance, -10);
        }
        if (fn_80182848(trainer, opponents[i], ABILITY_SWIFT_SWIM) >= 1) {
            chance = fn_8017F2A8(chance, trainer, 1203);
        }
        if (fn_80182848(trainer, opponents[i], ABILITY_DRY_SKIN) >= 1) {
            chance = fn_8017F244(chance, -10);
        }
        if (fn_80182848(trainer, opponents[i], ABILITY_HYDRATION) >= 1) {
            chance = fn_8017F244(chance, -10);
        }
        if (fn_80182350(trainer, opponents[i], MOVE_THUNDER) >= 1) {
            chance = fn_8017F244(chance, -10);
        }
    }
    score = fn_801863B8(pairs, pairCount, chance, trainer, battlers, opponents, arg5, BATTLE_WEATHER_RAINING);
    if (score > 0 && score + arg6 * 100 / 255 > (u8)(fn_8017E900() % 100)) {
        for (i = 0; i < count; i++) {
            if (battlers[i] != NULL) {
                battlers[i]->_84C = 0;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// TODO Sunny Day, then Weather Ball
u32 fn_80188EB8(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 pairCount = 0;
    u8 i;
    s16 chance;
    s16 score;
    for (i = 0; i < 64; i++) {
        fn_80182A74(&pairs[i]);
    }
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    if (fn_801BF4C0(NULL, FALSE) == BATTLE_WEATHER_SUNNY) {
        return FALSE;
    }
    for (i = 0; i < count; i++) {
        if (battlers[i] != NULL && (fn_80182848(trainer, battlers[i], ABILITY_AIR_LOCK) == 2 ||
                                    fn_80182848(trainer, battlers[i], ABILITY_CLOUD_NINE) == 2)) {
            return FALSE;
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (opponents[i] != NULL && (fn_80182848(trainer, opponents[i], ABILITY_AIR_LOCK) >= 1 ||
                                     fn_80182848(trainer, opponents[i], ABILITY_CLOUD_NINE) >= 1)) {
            return FALSE;
        }
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_SUNNY_DAY, 1, MOVE_WEATHER_BALL);
    fn_8018563C(trainer, pairs, &pairCount, MOVE_SUNNY_DAY, 1);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    for (i = 0; i < opponentCount; i++) {
        if (opponents[i] == NULL) {
            continue;
        }
        if (fn_801807FC(trainer, opponents[i], TYPE_FIRE) == TRUE) {
            chance = fn_8017F244(chance, -10);
        }
        if (fn_80182848(trainer, opponents[i], ABILITY_CHLOROPHYLL) >= 1) {
            chance = fn_8017F244(chance, -10);
        }
        if (fn_80182848(trainer, opponents[i], ABILITY_SOLAR_POWER) >= 1) {
            chance = fn_8017F244(chance, -10);
        }
        if (fn_80182848(trainer, opponents[i], ABILITY_LEAF_GUARD) >= 1) {
            chance = fn_8017F244(chance, -10);
        }
        if (fn_80182848(trainer, opponents[i], ABILITY_FLOWER_GIFT) >= 1) {
            chance = fn_8017F244(chance, -10);
        }
        if (fn_80182848(trainer, opponents[i], ABILITY_DRY_SKIN) >= 1) {
            chance = fn_8017F244(chance, 10);
        }
        if (fn_80182350(trainer, opponents[i], MOVE_THUNDER) >= 1) {
            chance = fn_8017F244(chance, 10);
        }
    }
    score = fn_801863B8(pairs, pairCount, chance, trainer, battlers, opponents, arg5, BATTLE_WEATHER_SUNNY);
    if (score > 0 && score + arg6 * 100 / 255 > (u8)(fn_8017E900() % 100)) {
        for (i = 0; i < count; i++) {
            if (battlers[i] != NULL) {
                battlers[i]->_84C = 0;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// TODO Rain Dance, then Weather Ball
u32 fn_80189294(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 pairCount = 0;
    u8 i;
    s16 chance;
    s16 score;
    for (i = 0; i < 64; i++) {
        fn_80182A74(&pairs[i]);
    }
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    if (fn_801BF4C0(NULL, FALSE) == BATTLE_WEATHER_RAINING) {
        return FALSE;
    }
    for (i = 0; i < count; i++) {
        if (battlers[i] != NULL && (fn_80182848(trainer, battlers[i], ABILITY_AIR_LOCK) == 2 ||
                                    fn_80182848(trainer, battlers[i], ABILITY_CLOUD_NINE) == 2)) {
            return FALSE;
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (opponents[i] != NULL && (fn_80182848(trainer, opponents[i], ABILITY_AIR_LOCK) >= 1 ||
                                     fn_80182848(trainer, opponents[i], ABILITY_CLOUD_NINE) >= 1)) {
            return FALSE;
        }
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_RAIN_DANCE, 1, MOVE_WEATHER_BALL);
    fn_8018563C(trainer, pairs, &pairCount, MOVE_RAIN_DANCE, 1);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    for (i = 0; i < opponentCount; i++) {
        if (opponents[i] == NULL) {
            continue;
        }
        if (fn_801807FC(trainer, opponents[i], TYPE_WATER) == TRUE) {
            chance = fn_8017F244(chance, -10);
        }
        if (fn_80182848(trainer, opponents[i], ABILITY_RAIN_DISH) >= 1) {
            chance = fn_8017F244(chance, -10);
        }
        if (fn_80182848(trainer, opponents[i], ABILITY_SWIFT_SWIM) >= 1) {
            chance = fn_8017F2A8(chance, trainer, 1208);
        }
        if (fn_80182848(trainer, opponents[i], ABILITY_DRY_SKIN) >= 1) {
            chance = fn_8017F244(chance, -10);
        }
        if (fn_80182848(trainer, opponents[i], ABILITY_HYDRATION) >= 1) {
            chance = fn_8017F244(chance, -10);
        }
        if (fn_80182350(trainer, opponents[i], MOVE_THUNDER) >= 1) {
            chance = fn_8017F244(chance, -10);
        }
    }
    score = fn_801863B8(pairs, pairCount, chance, trainer, battlers, opponents, arg5, BATTLE_WEATHER_RAINING);
    if (score > 0 && score + arg6 * 100 / 255 > (u8)(fn_8017E900() % 100)) {
        for (i = 0; i < count; i++) {
            if (battlers[i] != NULL) {
                battlers[i]->_84C = 0;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// TODO Sandstorm, then Weather Ball. The original tests for sun, not for this weather.
u32 fn_80189648(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 pairCount = 0;
    u8 i;
    s16 chance;
    s16 score;
    for (i = 0; i < 64; i++) {
        fn_80182A74(&pairs[i]);
    }
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    if (fn_801BF4C0(NULL, FALSE) == BATTLE_WEATHER_SUNNY) {
        return FALSE;
    }
    for (i = 0; i < count; i++) {
        if (battlers[i] != NULL && (fn_80182848(trainer, battlers[i], ABILITY_AIR_LOCK) == 2 ||
                                    fn_80182848(trainer, battlers[i], ABILITY_CLOUD_NINE) == 2)) {
            return FALSE;
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (opponents[i] != NULL && (fn_80182848(trainer, opponents[i], ABILITY_AIR_LOCK) >= 1 ||
                                     fn_80182848(trainer, opponents[i], ABILITY_CLOUD_NINE) >= 1)) {
            return FALSE;
        }
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_SANDSTORM, 1, MOVE_WEATHER_BALL);
    fn_8018563C(trainer, pairs, &pairCount, MOVE_SANDSTORM, 1);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    for (i = 0; i < opponentCount; i++) {
        if (opponents[i] == NULL) {
            continue;
        }
        if (fn_801807FC(trainer, opponents[i], TYPE_ROCK) == TRUE ||
            fn_801807FC(trainer, opponents[i], TYPE_STEEL) == TRUE ||
            fn_801807FC(trainer, opponents[i], TYPE_GROUND) == TRUE) {
            chance = fn_8017F244(chance, -10);
        }
        if (fn_80182848(trainer, opponents[i], ABILITY_SAND_VEIL) >= 1) {
            chance = fn_8017F244(chance, -10);
        }
    }
    score = fn_801863B8(pairs, pairCount, chance, trainer, battlers, opponents, arg5, BATTLE_WEATHER_SANDSTORM);
    if (score > 0 && score + arg6 * 100 / 255 > (u8)(fn_8017E900() % 100)) {
        for (i = 0; i < count; i++) {
            if (battlers[i] != NULL) {
                battlers[i]->_84C = 0;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// TODO Hail, then Weather Ball. The original tests for sun, not for this weather.
u32 fn_80189978(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 pairCount = 0;
    u8 i;
    s16 chance;
    s16 score;
    for (i = 0; i < 64; i++) {
        fn_80182A74(&pairs[i]);
    }
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    if (fn_801BF4C0(NULL, FALSE) == BATTLE_WEATHER_SUNNY) {
        return FALSE;
    }
    for (i = 0; i < count; i++) {
        if (battlers[i] != NULL && (fn_80182848(trainer, battlers[i], ABILITY_AIR_LOCK) == 2 ||
                                    fn_80182848(trainer, battlers[i], ABILITY_CLOUD_NINE) == 2)) {
            return FALSE;
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (opponents[i] != NULL && (fn_80182848(trainer, opponents[i], ABILITY_AIR_LOCK) >= 1 ||
                                     fn_80182848(trainer, opponents[i], ABILITY_CLOUD_NINE) >= 1)) {
            return FALSE;
        }
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_HAIL, 1, MOVE_WEATHER_BALL);
    fn_8018563C(trainer, pairs, &pairCount, MOVE_HAIL, 1);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    for (i = 0; i < opponentCount; i++) {
        if (opponents[i] == NULL) {
            continue;
        }
        if (fn_801807FC(trainer, opponents[i], TYPE_ICE) == TRUE) {
            chance = fn_8017F2A8(chance, trainer, 1211);
        }
        if (fn_80182848(trainer, opponents[i], ABILITY_SNOW_CLOAK) >= 1) {
            chance = fn_8017F244(chance, -10);
        }
        if (fn_80182848(trainer, opponents[i], ABILITY_ICE_BODY) >= 1) {
            chance = fn_8017F244(chance, -10);
        }
        if (fn_80182350(trainer, opponents[i], MOVE_BLIZZARD) >= 1) {
            chance = fn_8017F244(chance, -10);
        }
    }
    score = fn_801863B8(pairs, pairCount, chance, trainer, battlers, opponents, arg5, BATTLE_WEATHER_HAILING);
    if (score > 0 && score + arg6 * 100 / 255 > (u8)(fn_8017E900() % 100)) {
        for (i = 0; i < count; i++) {
            if (battlers[i] != NULL) {
                battlers[i]->_84C = 0;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// TODO Spore, then Focus Punch
u32 fn_80189CD4(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 pairCount = 0;
    u8 i;
    u8 awakeCount;
    s16 score;
    for (i = 0; i < 64; i++) {
        fn_80182A74(&pairs[i]);
    }
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    awakeCount = 0;
    for (i = 0; i < opponentCount; i++) {
        if (opponents[i] != NULL && (fn_8017EBC8(opponents[i]) & MON_CONDITION_SLEEP) == 0) {
            awakeCount++;
        }
    }
    if (awakeCount == 0) {
        return FALSE;
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_SPORE, 1, MOVE_FOCUS_PUNCH);
    if (pairCount == 0) {
        return FALSE;
    }
    score = fn_80187060(battlers, count, opponents, opponentCount);
    score = fn_801863B8(pairs, pairCount, score, trainer, battlers, opponents, arg5, -1);
    if (score > 0 && score + arg6 * 100 / 255 > (u8)(fn_8017E900() % 100)) {
        for (i = 0; i < count; i++) {
            if (battlers[i] != NULL) {
                battlers[i]->_84C = 0;
            }
        }
        return TRUE;
    }
    return FALSE;
}

/* 0x80421798 */ u16 lbl_80421798[6] = {
    MOVE_SING,
    MOVE_SLEEP_POWDER,
    MOVE_HYPNOSIS,
    MOVE_LOVELY_KISS,
    MOVE_SPORE,
    MOVE_GRASS_WHISTLE,
};

// TODO A move that puts to sleep, then Dream Eater
u32 fn_80189EAC(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    u8 pairCount = 0;
    s16 chance;
    Unk80182A74 *pair;
    u8 j;
    u8 slot;
    s16 best;
    u8 k;
    u8 awakeCount;
    s16 score;
    u8 bestCount = 0;
    u8 i;
    u8 roll;
    for (i = 0; i < 64; i++) {
        fn_80182A74(&pairs[i]);
    }
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    awakeCount = 0;
    for (i = 0; i < opponentCount; i++) {
        if (opponents[i] != NULL && (fn_8017EBC8(opponents[i]) & MON_CONDITION_SLEEP) == 0) {
            awakeCount++;
        }
    }
    if (awakeCount == 0) {
        return FALSE;
    }
    for (k = 0; k < ARRAY_LENGTH(lbl_80421798); k++) {
        fn_80184108(trainer, pairs, &pairCount, 1, lbl_80421798[k], 1, MOVE_DREAM_EATER);
        fn_8018563C(trainer, pairs, &pairCount, lbl_80421798[k], 1);
    }
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    best = 0;
    for (j = 0; j < pairCount; j++) {
        pair = &pairs[j];
        score = fn_801864F8(pair, chance, trainer, battlers, opponents, -1);
        for (slot = 0; slot < lbl_8063F266._0; slot++) {
            if (pair->targets[slot] != pair->targets[fn_80187F34(slot)] && pair->_16[slot] != 2 &&
                pair->_16[fn_80187F34(slot)] != 2) {
                score = 0;
            }
        }
        if (best < score) {
            bestIndexes[0] = j;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = j;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (i = 0; i < count; i++) {
            if (battlers[i] != NULL) {
                battlers[i]->_84C = 0;
            }
        }
        return TRUE;
    }
    return FALSE;
}

/* 0x803FC640 */ const u16 lbl_803FC640[7] = {
    HOLD_EFFECT_PINCH_ATK_UP,
    HOLD_EFFECT_PINCH_DEF_UP,
    HOLD_EFFECT_PINCH_SPEED_UP,
    HOLD_EFFECT_PINCH_SPATK_UP,
    HOLD_EFFECT_PINCH_SPDEF_UP,
    HOLD_EFFECT_PINCH_CRITRATE_UP,
    HOLD_EFFECT_PINCH_RANDOM_UP,
};
/* 0x806416B0 */ const u16 lbl_806416B0[4] = {ABILITY_BLAZE, ABILITY_OVERGROW, ABILITY_SWARM, ABILITY_TORRENT};

// TODO A move that hits all the battlers, then Endure
u32 fn_8018A1C8(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    u8 pairCount = 0;
    u8 j;
    u8 slot;
    s16 best;
    s16 score;
    u8 bestCount;
    u8 k;
    u8 i;
    u8 roll;
    s16 chance;
    for (i = 0; i < 64; i++) {
        fn_80182A74(&pairs[i]);
    }
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_EXPLOSION, 1, MOVE_ENDURE);
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_SELFDESTRUCT, 1, MOVE_ENDURE);
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_EARTHQUAKE, 1, MOVE_ENDURE);
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_MAGNITUDE, 1, MOVE_ENDURE);
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_SURF, 1, MOVE_ENDURE);
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_LAVA_PLUME, 1, MOVE_ENDURE);
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_DISCHARGE, 1, MOVE_ENDURE);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    best = 0;
    for (j = 0; j < pairCount; j++) {
        score = fn_801864F8(&pairs[j], chance, trainer, battlers, opponents, -1);
        for (slot = 0; slot < lbl_8063F266._0; slot++) {
            if (pairs[j].moves[slot] == MOVE_ENDURE) {
                for (i = 0; i < ARRAY_LENGTH(lbl_806416B0); i++) {
                    if (fn_80182848(trainer, pairs[j].battlers[slot], lbl_806416B0[i]) == 2) {
                        score += 10;
                    }
                }
                if (fn_80182350(trainer, pairs[j].battlers[slot], MOVE_REVERSAL) == 2 ||
                    fn_80182350(trainer, pairs[j].battlers[slot], MOVE_FLAIL) == 2) {
                    score += 10;
                }
                for (i = 0; i < ARRAY_LENGTH(lbl_803FC640); i++) {
                    if (lbl_803FC640[i] == fn_801804B8(trainer, pairs[j].battlers[slot])) {
                        score += 10;
                    }
                }
                if (fn_8018A8D8(pairs[j].battlers[slot]) == MOVE_ENDURE) {
                    score = 0;
                }
            }
            if (pairs[j].moves[slot] == MOVE_EARTHQUAKE || pairs[j].moves[slot] == MOVE_MAGNITUDE) {
                for (i = 0; i < opponentCount; i++) {
                    if (fn_801807FC(trainer, opponents[i], TYPE_FLYING) == TRUE) {
                        score -= 10;
                    }
                }
            }
            if (pairs[j].moves[slot] == MOVE_EXPLOSION || pairs[j].moves[slot] == MOVE_SELFDESTRUCT) {
                // The second test repeats the first.
                if (fn_80180618(trainer, pairs[j].battlers[slot], ABILITY_DAMP) == TRUE ||
                    fn_80180618(trainer, pairs[j].battlers[slot], ABILITY_DAMP) == TRUE) {
                    score = 0;
                }
                for (i = 0; i < opponentCount; i++) {
                    if (fn_801807FC(trainer, opponents[i], TYPE_GHOST) == TRUE) {
                        score -= 30;
                    }
                    if (fn_801807FC(trainer, opponents[i], TYPE_ROCK) == TRUE ||
                        fn_801807FC(trainer, opponents[i], TYPE_STEEL) == TRUE) {
                        score -= 10;
                    }
                    if (fn_80182848(trainer, opponents[i], ABILITY_DAMP) >= 1) {
                        score = 0;
                    }
                }
            }
            if (pairs[j].moves[slot] == MOVE_SURF) {
                if (fn_80182848(trainer, pairs[j].battlers[slot], ABILITY_WATER_ABSORB) >= 1 ||
                    fn_80182848(trainer, pairs[j].battlers[slot], ABILITY_DRY_SKIN) >= 1) {
                    score -= 10;
                }
                for (i = 0; i < opponentCount; i++) {
                    if (fn_80182848(trainer, opponents[i], ABILITY_WATER_ABSORB) >= 1 ||
                        fn_80182848(trainer, opponents[i], ABILITY_DRY_SKIN) >= 1) {
                        score -= 10;
                    }
                }
            }
            if (pairs[j].moves[slot] == MOVE_LAVA_PLUME) {
                if (fn_80182848(trainer, pairs[j].battlers[slot], ABILITY_FLASH_FIRE) >= 1) {
                    score -= 10;
                }
                for (i = 0; i < opponentCount; i++) {
                    if (fn_80182848(trainer, opponents[i], ABILITY_FLASH_FIRE) >= 1) {
                        score -= 10;
                    }
                }
            }
            // The move is Surf again, not Discharge.
            if (pairs[j].moves[slot] == MOVE_SURF) {
                if (fn_80182848(trainer, pairs[j].battlers[slot], ABILITY_VOLT_ABSORB) >= 1 ||
                    fn_80182848(trainer, pairs[j].battlers[slot], ABILITY_MOTOR_DRIVE) >= 1 ||
                    fn_801807FC(trainer, pairs[j].battlers[slot], TYPE_GROUND) == TRUE) {
                    score -= 10;
                }
                for (k = 0; k < opponentCount; k++) {
                    if (fn_80182848(trainer, opponents[k], ABILITY_VOLT_ABSORB) >= 1 ||
                        fn_80182848(trainer, opponents[k], ABILITY_MOTOR_DRIVE) >= 1 ||
                        fn_801807FC(trainer, opponents[k], TYPE_GROUND) == TRUE) {
                        score -= 10;
                    }
                }
            }
        }
        if (best < score) {
            bestIndexes[0] = j;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = j;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (i = 0; i < count; i++) {
            if (battlers[i] != NULL) {
                battlers[i]->_84C = 0;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// TODO Helping Hand, then an attack that needs it to make the target faint
u32 fn_8018A8F0(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    u8 pairCount = 0;
    u8 j;
    u8 slot;
    s16 best;
    s16 chance;
    s16 score;
    u8 bestCount;
    u8 k;
    u8 i;
    u16 curHP;
    s32 damage;
    u8 roll;
    for (i = 0; i < 64; i++) {
        fn_80182A74(&pairs[i]);
    }
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_HELPING_HAND, 2, 1);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    for (i = 0; i < pairCount; i++) {
        for (k = 0; k < lbl_8063F266._0; k++) {
            if (pairs[i].moves[k] == MOVE_HELPING_HAND &&
                fn_801BF6F0(NULL, pairs[i].battlers[k], pairs[i].targets[k], TRUE) == TRUE &&
                fn_801BF6F0(NULL, pairs[i].battlers[fn_80187F34(k)], pairs[i].targets[k], TRUE) == FALSE) {
                chance = fn_8017F244(chance, 10);
            }
        }
    }
    best = 0;
    for (j = 0; j < pairCount; j++) {
        score = fn_801864F8(&pairs[j], chance, trainer, battlers, opponents, -1);
        for (slot = 0; slot < lbl_8063F266._0; slot++) {
            if (pairs[j].moves[slot] != MOVE_HELPING_HAND) {
                curHP = fn_8017FE7C(fn_8017D118(fn_8017F05C(pairs[j].targets[slot])));
                damage = fn_8019C308(trainer, pairs[j].battlers[slot], pairs[j].moves[slot], pairs[j].targets[slot], 0);
                if (damage > curHP) {
                    score = 0;
                }
                curHP = fn_8017FE7C(fn_8017D118(fn_8017F05C(pairs[j].targets[slot])));
                damage = fn_8019C308(trainer, pairs[j].battlers[slot], pairs[j].moves[slot], pairs[j].targets[slot], 0);
                if (damage * 150 / 100 < curHP) {
                    score = 0;
                }
            }
        }
        if (best < score) {
            bestIndexes[0] = j;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = j;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (i = 0; i < count; i++) {
            if (battlers[i] != NULL) {
                battlers[i]->_84C = 0;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// TODO A move that hits all the battlers, then Protect
u32 fn_8018AC84(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    u8 pairCount = 0;
    u8 slot;
    s16 best;
    s16 score;
    u8 bestCount;
    s16 chance;
    u8 j;
    u8 i;
    u8 roll;
    for (j = 0; j < 64; j++) {
        fn_80182A74(&pairs[j]);
    }
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_EXPLOSION, 1, MOVE_PROTECT);
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_SELFDESTRUCT, 1, MOVE_PROTECT);
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_EARTHQUAKE, 1, MOVE_PROTECT);
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_MAGNITUDE, 1, MOVE_PROTECT);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    best = 0;
    for (j = 0; j < pairCount; j++) {
        score = fn_801864F8(&pairs[j], chance, trainer, battlers, opponents, -1);
        if (pairs[j]._24[0] == 3) {
            score += 150;
        }
        if (pairs[j]._24[1] == 3) {
            score += 150;
        }
        for (slot = 0; slot < lbl_8063F266._0; slot++) {
            if (pairs[j].moves[slot] == MOVE_PROTECT && fn_8018A8D8(pairs[j].battlers[slot]) == MOVE_PROTECT) {
                score = 0;
            }
            if (pairs[j].moves[slot] == MOVE_EARTHQUAKE || pairs[j].moves[slot] == MOVE_MAGNITUDE) {
                for (i = 0; i < opponentCount; i++) {
                    if (fn_801807FC(trainer, opponents[i], TYPE_FLYING) == TRUE) {
                        score -= 200;
                    }
                }
                for (i = 0; i < opponentCount; i++) {
                    if (fn_80182848(trainer, opponents[i], ABILITY_LEVITATE) == 2) {
                        score -= 200;
                    }
                }
                for (i = 0; i < opponentCount; i++) {
                    if (fn_801807FC(trainer, opponents[i], TYPE_GRASS) == TRUE ||
                        fn_801807FC(trainer, opponents[i], TYPE_BUG) == TRUE) {
                        score -= 60;
                    }
                }
                for (i = 0; i < opponentCount; i++) {
                    if (fn_801807FC(trainer, opponents[i], TYPE_ROCK) == TRUE ||
                        fn_801807FC(trainer, opponents[i], TYPE_STEEL) == TRUE ||
                        fn_801807FC(trainer, opponents[i], TYPE_ELECTRIC) == TRUE ||
                        fn_801807FC(trainer, opponents[i], TYPE_POISON) == TRUE ||
                        fn_801807FC(trainer, opponents[i], TYPE_FIRE) == TRUE) {
                        score += 60;
                    }
                }
                if (fn_801807FC(trainer, pairs[j].battlers[fn_80187F34(slot)], TYPE_FLYING) == TRUE) {
                    score = 0;
                }
                if (fn_80182848(trainer, pairs[j].battlers[fn_80187F34(slot)], ABILITY_LEVITATE) == 2) {
                    score = 0;
                }
            }
            if (pairs[j].moves[slot] == MOVE_EXPLOSION || pairs[j].moves[slot] == MOVE_SELFDESTRUCT) {
                // The second test repeats the first.
                if (fn_80180618(trainer, pairs[j].battlers[slot], ABILITY_DAMP) == TRUE ||
                    fn_80180618(trainer, pairs[j].battlers[slot], ABILITY_DAMP) == TRUE) {
                    score = 0;
                }
                for (i = 0; i < opponentCount; i++) {
                    if (fn_801807FC(trainer, opponents[i], TYPE_GHOST) == TRUE) {
                        score -= 200;
                    }
                    if (fn_801807FC(trainer, opponents[i], TYPE_ROCK) == TRUE ||
                        fn_801807FC(trainer, opponents[i], TYPE_STEEL) == TRUE) {
                        score -= 60;
                    }
                    if (fn_80182848(trainer, opponents[i], ABILITY_DAMP) >= 1) {
                        score = 0;
                    }
                }
            }
        }
        if (best < score) {
            bestIndexes[0] = j;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = j;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (i = 0; i < count; i++) {
            if (battlers[i] != NULL) {
                battlers[i]->_84C = 0;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// TODO Belly Drum, then Psych Up
u32 fn_8018B230(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    u8 pairCount = 0;
    s16 chance;
    Unk80182A74 *pair;
    u8 j;
    u8 slot;
    u8 k;
    s16 best;
    s16 score;
    u8 bestCount;
    u8 i;
    u8 attackStage;
    Unk801C67D8 function;
    u8 roll;
    for (i = 0; i < 64; i++) {
        fn_80182A74(&pairs[i]);
    }
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    for (i = 0; i < lbl_8063F266._0; i++) {
        if (battlers[i] != NULL) {
            if (battlers[i] == NULL) {
                attackStage = 0;
            } else {
                attackStage = battlers[i]->attackStage;
            }
            if (attackStage >= 12) {
                return FALSE;
            }
        }
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_BELLY_DRUM, 1, MOVE_PSYCH_UP);
    fn_8018563C(trainer, pairs, &pairCount, MOVE_BELLY_DRUM, 1);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    best = 0;
    for (j = 0; j < pairCount; j++) {
        pair = &pairs[j];
        for (k = 0; k < lbl_8063F266._0; k++) {
            if (pair->moves[k] == MOVE_PSYCH_UP) {
                pair->targets[k] = pair->battlers[fn_80187F34(k)];
            }
        }
        score = fn_801864F8(pair, chance, trainer, battlers, opponents, -1);
        for (slot = 0; slot < lbl_8063F266._0; slot++) {
            if (pair->moves[slot] == MOVE_PSYCH_UP) {
                function = fn_801C67D8(pair->moves[slot]);
                if (function(trainer, pair->battlers[slot], pair->moves[slot], pair->targets[slot]) == 0) {
                    score = 0;
                }
            }
            if (pair->moves[slot] == MOVE_BELLY_DRUM && fn_801C4470(pair->battlers[slot]) <= 50) {
                score = 0;
            }
        }
        if (best < score) {
            bestIndexes[0] = j;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = j;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (i = 0; i < count; i++) {
            if (battlers[i] != NULL) {
                battlers[i]->_84C = 0;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// TODO Self-Destruct or Explosion twice
u32 fn_8018B584(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    u8 pairCount = 0;
    Unk80182A74 *pair;
    u8 j;
    u8 slot;
    s16 best;
    s16 chance;
    s16 score;
    u8 bestCount;
    u8 k;
    u8 i;
    u16 curHP;
    s32 damage;
    u8 roll;
    for (i = 0; i < 64; i++) {
        fn_80182A74(&pairs[i]);
    }
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    for (i = 0; i < count; i++) {
        if (battlers[i] != NULL && fn_80182848(trainer, battlers[i], ABILITY_DAMP) == 2) {
            return FALSE;
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (opponents[i] != NULL && fn_80182848(trainer, opponents[i], ABILITY_DAMP) >= 1) {
            return FALSE;
        }
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_EXPLOSION, 1, MOVE_EXPLOSION);
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_SELFDESTRUCT, 1, MOVE_EXPLOSION);
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_SELFDESTRUCT, 1, MOVE_SELFDESTRUCT);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    for (i = 0; i < opponentCount; i++) {
        if (opponents[i] == NULL) {
            continue;
        }
        if (fn_801807FC(trainer, opponents[i], TYPE_GHOST) == TRUE) {
            chance = fn_8017F244(chance, -10);
        }
        if (fn_801807FC(trainer, opponents[i], TYPE_ROCK) == TRUE ||
            fn_801807FC(trainer, opponents[i], TYPE_STEEL) == TRUE) {
            chance = fn_8017F244(chance, -10);
        }
    }
    best = 0;
    for (j = 0; j < pairCount; j++) {
        pair = &pairs[j];
        score = fn_801864F8(pair, chance, trainer, battlers, opponents, -1);
        for (slot = 0; slot < lbl_8063F266._0; slot++) {
            if (fn_801BF6F0(NULL, pair->battlers[slot], pair->battlers[fn_80187F34(slot)], FALSE) == FALSE &&
                fn_801807FC(trainer, pair->battlers[slot], TYPE_GHOST) == FALSE &&
                fn_801807FC(trainer, pair->battlers[slot], TYPE_ROCK) == FALSE &&
                fn_801807FC(trainer, pair->battlers[slot], TYPE_STEEL) == FALSE) {
                score = 0;
            }
        }
        if (best < score) {
            bestIndexes[0] = j;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = j;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (i = 0; i < count; i++) {
            if (battlers[i] != NULL) {
                battlers[i]->_84C = 0;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// TODO Teeter Dance, while the other battler switches with a member that has Own Tempo
u32 fn_8018B994(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    Unk8017CE00 *members[6];
    u8 pairCount = 0;
    u16 memberCount;
    Unk80182A74 *pair;
    u8 i;
    u8 slot;
    s16 best;
    s16 chance;
    u8 k;
    s16 score;
    u8 bestCount;
    s8 other;
    u32 hasMagnetPull;
    u32 hasArenaTrap;
    u8 m;
    BOOL found = FALSE;
    u8 n;
    u8 targetCount;
    u8 roll;
    s32 position;
    for (m = 0; m < 64; m++) {
        fn_80182A74(&pairs[m]);
    }
    memberCount = fn_801C121C(trainer, members);
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    for (k = 0; k < memberCount; k++) {
        if (fn_8017FB0C(trainer, members[k], ABILITY_OWN_TEMPO) == TRUE) {
            found = TRUE;
            break;
        }
    }
    if (!found) {
        return FALSE;
    }
    targetCount = 0;
    for (n = 0; n < opponentCount; n++) {
        if (opponents[n] != NULL && (fn_8017EBB0(opponents[n]) & VOLATILE_CONDITION_CONFUSION) == 0) {
            targetCount++;
        }
    }
    if (targetCount == 0) {
        return FALSE;
    }
    for (n = 0; n < opponentCount; n++) {
        if (opponents[n] != NULL && fn_80182848(trainer, opponents[n], ABILITY_SHADOW_TAG) >= 1) {
            return FALSE;
        }
    }
    hasMagnetPull = FALSE;
    for (n = 0; n < opponentCount; n++) {
        if (opponents[n] != NULL && fn_80182848(trainer, opponents[n], ABILITY_MAGNET_PULL) >= 1) {
            hasMagnetPull = TRUE;
            break;
        }
    }
    hasArenaTrap = FALSE;
    for (n = 0; n < opponentCount; n++) {
        if (opponents[n] != NULL && fn_80182848(trainer, opponents[n], ABILITY_ARENA_TRAP) >= 1) {
            hasArenaTrap = TRUE;
            break;
        }
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_TEETER_DANCE, 0, 0);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    for (n = 0; n < opponentCount; n++) {
        if (opponents[n] != NULL && fn_80182848(trainer, opponents[n], ABILITY_OWN_TEMPO) >= 1) {
            chance = fn_8017F244(chance, -10);
        }
    }
    best = 0;
    for (i = 0; i < pairCount; i++) {
        pair = &pairs[i];
        score = fn_801864F8(pair, chance, trainer, battlers, opponents, -1);
        for (slot = 0; slot < lbl_8063F266._0; slot++) {
            if (pair->moves[slot] == MOVE_TEETER_DANCE) {
                other = fn_80187F34(slot);
                if (fn_80182848(trainer, pair->battlers[fn_80187F34(slot)], ABILITY_OWN_TEMPO) == 2) {
                    score = 0;
                }
                if (hasMagnetPull == TRUE &&
                    fn_801807FC(trainer, pair->battlers[fn_80187F34(slot)], TYPE_STEEL) == TRUE) {
                    score = 0;
                }
                if (hasArenaTrap == TRUE &&
                    fn_801807FC(trainer, pair->battlers[fn_80187F34(slot)], TYPE_FLYING) == FALSE &&
                    fn_80182848(trainer, pair->battlers[fn_80187F34(slot)], ABILITY_LEVITATE) != 2) {
                    score = 0;
                }
            }
        }
        if (best < score) {
            bestIndexes[0] = i;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = i;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (m = 0; m < memberCount; m++) {
            if (fn_8017FB0C(trainer, members[m], ABILITY_OWN_TEMPO) == FALSE) {
                continue;
            }
            position = fn_8018BF18(members[m]);
            if (position < 0) {
                continue;
            }
            if (fn_801BFFB4(lbl_8063F248, arg5->battlers[other], NULL) != 0) {
                return FALSE;
            }
            fn_801C3B64(arg5->battlers[other], members[m]);
            for (slot = 0; slot < count; slot++) {
                if (battlers[slot] != NULL) {
                    battlers[slot]->_84C = 0;
                }
            }
            return TRUE;
        }
    }
    return FALSE;
}

// TODO Earthquake or Magnitude, while the other battler switches with a member that the move does not reach
u32 fn_8018BF30(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    Unk8017CE00 *members[6];
    u8 pairCount = 0;
    u16 memberCount;
    Unk80182A74 *pair;
    u8 i;
    u8 slot;
    s16 best;
    s16 chance;
    u8 k;
    s16 score;
    u8 bestCount;
    s8 other;
    u32 hasMagnetPull;
    u32 hasArenaTrap;
    u8 m;
    BOOL found = FALSE;
    u8 n;
    u8 roll;
    s32 position;
    for (m = 0; m < 64; m++) {
        fn_80182A74(&pairs[m]);
    }
    memberCount = fn_801C121C(trainer, members);
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    for (k = 0; k < memberCount; k++) {
        if (fn_8017FC1C(trainer, members[k], TYPE_FLYING) == TRUE ||
            fn_8017FB0C(trainer, members[k], ABILITY_LEVITATE) == TRUE) {
            found = TRUE;
            break;
        }
    }
    if (!found) {
        return FALSE;
    }
    for (n = 0; n < opponentCount; n++) {
        if (opponents[n] != NULL && fn_80182848(trainer, opponents[n], ABILITY_SHADOW_TAG) >= 1) {
            return FALSE;
        }
    }
    hasMagnetPull = FALSE;
    for (n = 0; n < opponentCount; n++) {
        if (opponents[n] != NULL && fn_80182848(trainer, opponents[n], ABILITY_MAGNET_PULL) >= 1) {
            hasMagnetPull = TRUE;
            break;
        }
    }
    hasArenaTrap = FALSE;
    for (n = 0; n < opponentCount; n++) {
        if (opponents[n] != NULL && fn_80182848(trainer, opponents[n], ABILITY_ARENA_TRAP) >= 1) {
            hasArenaTrap = TRUE;
            break;
        }
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_EARTHQUAKE, 0, 0);
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_MAGNITUDE, 0, 0);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    for (k = 0; k < opponentCount; k++) {
        if (opponents[k] == NULL) {
            continue;
        }
        if (fn_801807FC(trainer, opponents[k], TYPE_FLYING) == TRUE) {
            chance = fn_8017F244(chance, -10);
        }
        if (fn_80182848(trainer, opponents[k], ABILITY_LEVITATE) >= 1) {
            chance = fn_8017F244(chance, -10);
        }
    }
    best = 0;
    for (i = 0; i < pairCount; i++) {
        pair = &pairs[i];
        score = fn_801864F8(pair, chance, trainer, battlers, opponents, -1);
        for (slot = 0; slot < lbl_8063F266._0; slot++) {
            if (pair->moves[slot] == MOVE_EARTHQUAKE || pair->moves[slot] == MOVE_MAGNITUDE) {
                other = fn_80187F34(slot);
                if (fn_80182848(trainer, pair->battlers[fn_80187F34(slot)], ABILITY_LEVITATE) == 2) {
                    score = 0;
                }
                if (fn_801807FC(trainer, pair->battlers[fn_80187F34(slot)], TYPE_FLYING) == TRUE) {
                    score = 0;
                }
                if (hasMagnetPull == TRUE &&
                    fn_801807FC(trainer, pair->battlers[fn_80187F34(slot)], TYPE_STEEL) == TRUE) {
                    score = 0;
                }
                if (hasArenaTrap == TRUE &&
                    fn_801807FC(trainer, pair->battlers[fn_80187F34(slot)], TYPE_FLYING) == FALSE &&
                    fn_80182848(trainer, pair->battlers[fn_80187F34(slot)], ABILITY_LEVITATE) != 2) {
                    score = 0;
                }
            }
        }
        if (best < score) {
            bestIndexes[0] = i;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = i;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (m = 0; m < memberCount; m++) {
            if (fn_8017FB0C(trainer, members[m], ABILITY_LEVITATE) == FALSE &&
                fn_8017FC1C(trainer, members[m], TYPE_FLYING) == FALSE) {
                continue;
            }
            position = fn_8018BF18(members[m]);
            if (position < 0) {
                continue;
            }
            if (fn_801BFFB4(lbl_8063F248, arg5->battlers[other], NULL) != 0) {
                return FALSE;
            }
            fn_801C3B64(arg5->battlers[other], members[m]);
            for (slot = 0; slot < count; slot++) {
                if (battlers[slot] != NULL) {
                    battlers[slot]->_84C = 0;
                }
            }
            return TRUE;
        }
    }
    return FALSE;
}

// size: 0x6
struct Unk804217A4 {
    /* 0x0 */ u16 move;
    /* 0x2 */ u16 stat;
    /* 0x4 */ u16 stages;
};

// The moves that raise a stage of their user
/* 0x804217A4 */ Unk804217A4 lbl_804217A4[16] = {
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

// TODO Explosion or Self-Destruct, while a Ghost member of the party takes the place of the other battler
u32 fn_8018C510(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    Unk8017CE00 *members[6];
    u8 pairCount = 0;
    u16 memberCount;
    Unk80182A74 *pair;
    u8 i;
    u8 j;
    s16 best;
    s16 chance;
    u8 k;
    s16 score;
    u8 bestCount;
    s8 other;
    u32 hasMagnetPull;
    u32 hasArenaTrap;
    u8 m;
    BOOL found = FALSE;
    u8 n;
    u8 roll;
    s32 position;
    for (m = 0; m < 64; m++) {
        fn_80182A74(&pairs[m]);
    }
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    memberCount = fn_801C121C(trainer, members);
    for (k = 0; k < memberCount; k++) {
        if (fn_8017FC1C(trainer, members[k], TYPE_GHOST) == TRUE) {
            found = TRUE;
            break;
        }
    }
    if (!found) {
        return FALSE;
    }
    for (n = 0; n < opponentCount; n++) {
        if (opponents[n] != NULL && fn_80182848(trainer, opponents[n], ABILITY_SHADOW_TAG) >= 1) {
            return FALSE;
        }
    }
    for (n = 0; n < count; n++) {
        if (battlers[n] != NULL && fn_80182848(trainer, battlers[n], ABILITY_DAMP) == 2) {
            return FALSE;
        }
    }
    for (n = 0; n < opponentCount; n++) {
        if (opponents[n] != NULL && fn_80182848(trainer, opponents[n], ABILITY_DAMP) >= 1) {
            return FALSE;
        }
    }
    hasMagnetPull = FALSE;
    for (n = 0; n < opponentCount; n++) {
        if (opponents[n] != NULL && fn_80182848(trainer, opponents[n], ABILITY_MAGNET_PULL) >= 1) {
            hasMagnetPull = TRUE;
            break;
        }
    }
    hasArenaTrap = FALSE;
    for (n = 0; n < opponentCount; n++) {
        if (opponents[n] != NULL && fn_80182848(trainer, opponents[n], ABILITY_ARENA_TRAP) >= 1) {
            hasArenaTrap = TRUE;
            break;
        }
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_EXPLOSION, 0, 0);
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_SELFDESTRUCT, 0, 0);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    for (k = 0; k < opponentCount; k++) {
        if (opponents[k] == NULL) {
            continue;
        }
        if (fn_801807FC(trainer, opponents[k], TYPE_GHOST) == TRUE) {
            chance = fn_8017F244(chance, -10);
        }
        if (fn_801807FC(trainer, opponents[k], TYPE_ROCK) == TRUE ||
            fn_801807FC(trainer, opponents[k], TYPE_STEEL) == TRUE) {
            chance = fn_8017F244(chance, -10);
        }
    }
    best = 0;
    for (i = 0; i < pairCount; i++) {
        pair = &pairs[i];
        score = fn_801864F8(pair, chance, trainer, battlers, opponents, -1);
        for (j = 0; j < lbl_8063F266._0; j++) {
            if (pair->moves[j] == MOVE_EXPLOSION || pair->moves[j] == MOVE_SELFDESTRUCT) {
                other = fn_80187F34(j);
                if (fn_801807FC(trainer, pair->battlers[fn_80187F34(j)], TYPE_GHOST) == TRUE) {
                    score = 0;
                }
                if (hasMagnetPull == TRUE && fn_801807FC(trainer, pair->battlers[fn_80187F34(j)], TYPE_STEEL) == TRUE) {
                    score = 0;
                }
                if (hasArenaTrap == TRUE &&
                    fn_801807FC(trainer, pair->battlers[fn_80187F34(j)], TYPE_FLYING) == FALSE &&
                    fn_80182848(trainer, pair->battlers[fn_80187F34(j)], ABILITY_LEVITATE) != 2) {
                    score = 0;
                }
            }
        }
        if (best < score) {
            bestIndexes[0] = i;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = i;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (m = 0; m < memberCount; m++) {
            if (fn_8017FC1C(trainer, members[m], TYPE_GHOST) == FALSE) {
                continue;
            }
            position = fn_8018BF18(members[m]);
            if (position < 0) {
                continue;
            }
            if (fn_801BFFB4(lbl_8063F248, arg5->battlers[other], NULL) != 0) {
                return FALSE;
            }
            fn_801C3B64(arg5->battlers[other], members[m]);
            for (j = 0; j < count; j++) {
                if (battlers[j] != NULL) {
                    battlers[j]->_84C = 0;
                }
            }
            return TRUE;
        }
    }
    return FALSE;
}

// TODO A move that raises a stat, for a battler that has already used Baton Pass; one battler at a time
u32 fn_8018CB34(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    u8 pairCount = 0;
    u8 j;
    s16 chance;
    u8 l;
    u8 i;
    s16 best;
    s16 score;
    u32 isOtherMove;
    u8 bestCount;
    u8 k;
    u8 roll;
    u8 trainerCount;
    u32 partySize;
    u8 battlerCount;
    trainerCount = fn_801C083C(NULL);
    partySize = fn_801C0860(NULL);
    battlerCount = fn_801C087C(NULL);
    if (fn_801C09BC((Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OWN_SIDE, trainer),
                    trainerCount,
                    partySize,
                    battlerCount) == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    for (i = 0; i < count; i++) {
        for (k = 0; k < 64; k++) {
            fn_80182A74(&pairs[k]);
        }
        pairCount = 0;
        for (k = 0; k < 16; k++) {
            fn_80184108(trainer, pairs, &pairCount, 1, lbl_804217A4[k].move, 0, 0);
        }
        if (pairCount == 0) {
            return FALSE;
        }
        best = 0;
        for (j = 0; j < pairCount; j++) {
            isOtherMove = TRUE;
            for (k = 0; k < 16; k++) {
                if (lbl_804217A4[k].move == pairs[j].moves[i]) {
                    pairs[j].targets[i] = pairs[j].battlers[i];
                }
            }
            score = fn_801864F8(&pairs[j], chance, trainer, battlers, opponents, -1);
            pairs[j].battlers[fn_80187F34(i)] = NULL;
            for (l = 0; l < 16; l++) {
                if (lbl_804217A4[l].move == pairs[j].moves[i]) {
                    Unk801C67D8 canUse = fn_801C67D8(pairs[j].moves[i]);
                    if (canUse(trainer, pairs[j].battlers[i], pairs[j].moves[i], pairs[j].targets[i]) == 0) {
                        score = 0;
                    }
                    isOtherMove = FALSE;
                    if (fn_80182350(trainer, pairs[j].battlers[i], MOVE_BATON_PASS) != 2) {
                        score = 0;
                    }
                }
            }
            if (isOtherMove == TRUE) {
                score = 0;
            }
            if (best < score) {
                bestIndexes[0] = j;
                best = score;
                bestCount = 1;
            } else if (best == score && best > 0) {
                bestIndexes[bestCount++] = j;
            }
        }
        fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
        roll = fn_8017E900() % 100;
        if (best != 0 && best + arg6 * 100 / 255 > roll) {
            if (battlers[i] != NULL) {
                battlers[i]->_84C = 0;
            }
            fn_80184014(trainer, arg5);
        }
    }
    return FALSE;
}

// TODO Spikes, then Roar or Whirlwind
u32 fn_8018CEB8(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 i;
    u8 trainerCount;
    u8 pairCount = 0;
    Unk8017CDD8 *side;
    u32 partySize;
    u8 battlerCount;
    s16 score;
    trainerCount = fn_801C083C(NULL);
    partySize = fn_801C0860(NULL);
    battlerCount = fn_801C087C(NULL);
    for (i = 0; i < 64; i++) {
        fn_80182A74(&pairs[i]);
    }
    side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE, trainer);
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    if (fn_801C0A4C(side, SIDE_CONDITION_SPIKES) == TRUE) {
        return FALSE;
    }
    if (fn_801C09BC(side, trainerCount, partySize, battlerCount) == 0) {
        return FALSE;
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_SPIKES, 1, MOVE_ROAR);
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_SPIKES, 1, MOVE_WHIRLWIND);
    fn_8018563C(trainer, pairs, &pairCount, MOVE_SPIKES, 1);
    if (pairCount == 0) {
        return FALSE;
    }
    score = fn_80187060(battlers, count, opponents, opponentCount);
    score = fn_801863B8(pairs, pairCount, score, trainer, battlers, opponents, arg5, -1);
    if (score > 0 && score + arg6 * 100 / 255 > (u8)(fn_8017E900() % 100)) {
        for (i = 0; i < count; i++) {
            if (battlers[i] != NULL) {
                battlers[i]->_84C = 0;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// TODO A move that confuses, then one that lowers the Defense
u32 fn_8018D0E8(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    u8 pairCount = 0;
    s16 chance;
    u8 i;
    u8 j;
    s16 best;
    s16 score;
    u8 bestCount;
    u8 clearCount;
    u8 k;
    u8 roll;
    for (k = 0; k < 64; k++) {
        fn_80182A74(&pairs[k]);
    }
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    clearCount = 0;
    for (k = 0; k < opponentCount; k++) {
        if (opponents[k] != NULL && !(fn_8017EBB0(opponents[k]) & VOLATILE_CONDITION_CONFUSION)) {
            clearCount++;
        }
    }
    if (clearCount == 0) {
        return FALSE;
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_TEETER_DANCE, 1, MOVE_TAIL_WHIP);
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_TEETER_DANCE, 1, MOVE_LEER);
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_TEETER_DANCE, 1, MOVE_SCREECH);
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_SWAGGER, 1, MOVE_TAIL_WHIP);
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_SWAGGER, 1, MOVE_LEER);
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_SWAGGER, 1, MOVE_SCREECH);
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_CONFUSE_RAY, 1, MOVE_TAIL_WHIP);
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_CONFUSE_RAY, 1, MOVE_LEER);
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_CONFUSE_RAY, 1, MOVE_SCREECH);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    best = 0;
    for (i = 0; i < pairCount; i++) {
        score = fn_801864F8(&pairs[i], chance, trainer, battlers, opponents, -1);
        for (j = 0; j < lbl_8063F266._0; j++) {
            if (pairs[i].moves[j] == MOVE_TEETER_DANCE &&
                fn_80182848(trainer, pairs[i].battlers[fn_80187F34(j)], ABILITY_OWN_TEMPO) != 2 &&
                fn_801804B8(trainer, pairs[i].battlers[fn_80187F34(j)]) != HOLD_EFFECT_CONFUSE_RESTORE) {
                score = 0;
            }
            if ((pairs[i].moves[j] == MOVE_SWAGGER || pairs[i].moves[j] == MOVE_CONFUSE_RAY) &&
                pairs[i].targets[j] != pairs[i].targets[fn_80187F34(j)] && pairs[i]._16[j] != 2 &&
                pairs[i]._16[fn_80187F34(j)] != 2) {
                score = 0;
            }
        }
        if (best < score) {
            bestIndexes[0] = i;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = i;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (k = 0; k < count; k++) {
            if (battlers[k] != NULL) {
                battlers[k]->_84C = 0;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// TODO A move that confuses, for a battler that has already used a move that lowers the Defense; one battler at a time
u32 fn_8018D54C(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    u8 pairCount = 0;
    s16 chance;
    u8 j;
    u8 i;
    s16 best;
    s16 score;
    u8 bestCount;
    u8 k;
    u8 roll;
    u8 clearCount;
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    clearCount = 0;
    for (k = 0; k < opponentCount; k++) {
        if (opponents[k] != NULL && !(fn_8017EBB0(opponents[k]) & VOLATILE_CONDITION_CONFUSION)) {
            clearCount++;
        }
    }
    if (clearCount == 0) {
        return FALSE;
    }
    for (i = 0; i < count; i++) {
        for (k = 0; k < 64; k++) {
            fn_80182A74(&pairs[k]);
        }
        pairCount = 0;
        fn_80184108(trainer, pairs, &pairCount, 1, MOVE_TEETER_DANCE, 0, 0);
        fn_80184108(trainer, pairs, &pairCount, 1, MOVE_SWAGGER, 0, 0);
        fn_80184108(trainer, pairs, &pairCount, 1, MOVE_CONFUSE_RAY, 0, 0);
        if (pairCount == 0) {
            return FALSE;
        }
        best = 0;
        for (j = 0; j < pairCount; j++) {
            score = fn_801864F8(&pairs[j], chance, trainer, battlers, opponents, -1);
            pairs[j].battlers[fn_80187F34(i)] = NULL;
            if ((pairs[j].moves[i] == MOVE_TEETER_DANCE || pairs[j].moves[i] == MOVE_SWAGGER ||
                 pairs[j].moves[i] == MOVE_CONFUSE_RAY) &&
                fn_80182350(trainer, pairs[j].battlers[i], MOVE_TAIL_WHIP) != 2 &&
                fn_80182350(trainer, pairs[j].battlers[i], MOVE_LEER) != 2 &&
                fn_80182350(trainer, pairs[j].battlers[i], MOVE_SCREECH) != 2) {
                score = 0;
            }
            if (best < score) {
                bestIndexes[0] = j;
                best = score;
                bestCount = 1;
            } else if (best == score && best > 0) {
                bestIndexes[bestCount++] = j;
            }
        }
        fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
        roll = fn_8017E900() % 100;
        if (best != 0 && best + arg6 * 100 / 255 > roll) {
            if (battlers[i] != NULL) {
                battlers[i]->_84C = 0;
            }
            fn_80184014(trainer, arg5);
        }
    }
    return FALSE;
}

// TODO Sweet Scent, then Blizzard or Rock Slide
u32 fn_8018D880(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    u8 pairCount = 0;
    s16 chance;
    u8 i;
    u8 j;
    s16 best;
    s16 score;
    u8 bestCount;
    u8 k;
    u8 roll;
    for (k = 0; k < 64; k++) {
        fn_80182A74(&pairs[k]);
    }
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_SWEET_SCENT, 1, MOVE_BLIZZARD);
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_SWEET_SCENT, 1, MOVE_ROCK_SLIDE);
    fn_8018563C(trainer, pairs, &pairCount, MOVE_SWEET_SCENT, 1);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    best = 0;
    for (i = 0; i < pairCount; i++) {
        score = fn_801864F8(&pairs[i], chance, trainer, battlers, opponents, -1);
        for (j = 0; j < lbl_8063F266._0; j++) {
            if (pairs[i].targets[j] != pairs[i].targets[fn_80187F34(j)] && pairs[i]._16[j] != 2 &&
                pairs[i]._16[fn_80187F34(j)] != 2) {
                score = 0;
            }
            if (fn_80181B40(trainer, pairs[i].targets[j]) == TRUE) {
                score = 0;
            }
        }
        if (best < score) {
            bestIndexes[0] = i;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = i;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (k = 0; k < count; k++) {
            if (battlers[k] != NULL) {
                battlers[k]->_84C = 24;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// TODO Sweet Scent, for a battler that has already used Blizzard or Rock Slide; one battler at a time
u32 fn_8018DB64(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    u8 pairCount = 0;
    s16 chance;
    u8 j;
    u8 i;
    s16 best;
    s16 score;
    u8 bestCount;
    u8 k;
    u8 roll;
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    for (i = 0; i < count; i++) {
        for (k = 0; k < 64; k++) {
            fn_80182A74(&pairs[k]);
        }
        pairCount = 0;
        fn_80184108(trainer, pairs, &pairCount, 1, MOVE_SWEET_SCENT, 0, 0);
        if (pairCount == 0) {
            return FALSE;
        }
        best = 0;
        for (j = 0; j < pairCount; j++) {
            score = fn_801864F8(&pairs[j], chance, trainer, battlers, opponents, -1);
            pairs[j].battlers[fn_80187F34(i)] = NULL;
            if (pairs[j].moves[i] == MOVE_SWEET_SCENT &&
                fn_80182350(trainer, pairs[j].battlers[i], MOVE_BLIZZARD) != 2 &&
                fn_80182350(trainer, pairs[j].battlers[i], MOVE_ROCK_SLIDE) != 2) {
                score = 0;
            }
            if (best < score) {
                bestIndexes[0] = j;
                best = score;
                bestCount = 1;
            } else if (best == score && best > 0) {
                bestIndexes[bestCount++] = j;
            }
        }
        fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
        roll = fn_8017E900() % 100;
        if (best != 0 && best + arg6 * 100 / 255 > roll) {
            if (battlers[i] != NULL) {
                battlers[i]->_84C = 42;
            }
            fn_80184014(trainer, arg5);
        }
    }
    return FALSE;
}

// TODO Sunny Day, then Morning Sun, Moonlight or Synthesis
u32 fn_8018DDD8(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    u8 pairCount = 0;
    s16 best;
    s16 chance;
    u8 i;
    u8 j;
    s16 score;
    u8 bestCount;
    u8 k;
    u8 roll;
    for (i = 0; i < 64; i++) {
        fn_80182A74(&pairs[i]);
    }
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    if (fn_801BF4C0(NULL, FALSE) == BATTLE_WEATHER_SUNNY) {
        return FALSE;
    }
    for (k = 0; k < count; k++) {
        if (battlers[k] != NULL && (fn_80182848(trainer, battlers[k], ABILITY_AIR_LOCK) == 2 ||
                                    fn_80182848(trainer, battlers[k], ABILITY_CLOUD_NINE) == 2)) {
            return FALSE;
        }
    }
    for (k = 0; k < opponentCount; k++) {
        if (opponents[k] != NULL && (fn_80182848(trainer, opponents[k], ABILITY_AIR_LOCK) >= 1 ||
                                     fn_80182848(trainer, opponents[k], ABILITY_CLOUD_NINE) >= 1)) {
            return FALSE;
        }
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_SUNNY_DAY, 1, MOVE_MORNING_SUN);
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_SUNNY_DAY, 1, MOVE_MOONLIGHT);
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_SUNNY_DAY, 1, MOVE_SYNTHESIS);
    fn_8018563C(trainer, pairs, &pairCount, MOVE_SUNNY_DAY, 1);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    for (i = 0; i < opponentCount; i++) {
        if (opponents[i] == NULL) {
            continue;
        }
        if (fn_801807FC(trainer, opponents[i], TYPE_FIRE) == TRUE) {
            chance = fn_8017F244(chance, -10);
        }
        if (fn_80182848(trainer, opponents[i], ABILITY_CHLOROPHYLL) >= 1) {
            chance = fn_8017F2A8(chance, trainer, 1225);
        }
        if (fn_80182848(trainer, opponents[i], ABILITY_SOLAR_POWER) >= 1) {
            chance = fn_8017F244(chance, -10);
        }
        if (fn_80182848(trainer, opponents[i], ABILITY_LEAF_GUARD) >= 1) {
            chance = fn_8017F244(chance, -10);
        }
        if (fn_80182848(trainer, opponents[i], ABILITY_FLOWER_GIFT) >= 1) {
            chance = fn_8017F244(chance, -10);
        }
        if (fn_80182848(trainer, opponents[i], ABILITY_DRY_SKIN) >= 1) {
            chance = fn_8017F244(chance, 10);
        }
        if (fn_80182350(trainer, opponents[i], MOVE_THUNDER) >= 1) {
            chance = fn_8017F244(chance, 10);
        }
        if (fn_8018E388(lbl_8063F248) & FIELD_CONDITION_GRAVITY ||
            fn_8018E388(lbl_8063F248) & FIELD_CONDITION_TRICK_ROOM ||
            fn_8018E388(lbl_8063F248) & FIELD_CONDITION_UPROAR) {
            chance = fn_8017F244(chance, -10);
        }
    }
    best = 0;
    for (i = 0; i < pairCount; i++) {
        for (j = 0; j < lbl_8063F266._0; j++) {
            pairs[i].targets[j] = pairs[i].battlers[j];
        }
        score = fn_801864F8(&pairs[i], chance, trainer, battlers, opponents, -1);
        for (j = 0; j < lbl_8063F266._0; j++) {
            Unk801C67D8 canUse = fn_801C67D8(pairs[i].moves[j]);
            if (canUse(trainer, pairs[i].battlers[j], pairs[i].moves[j], pairs[i].targets[j]) == 0) {
                score = 0;
            }
            if (pairs[i].moves[j] == MOVE_SUNNY_DAY && fn_80180B04(trainer, pairs[i].battlers[fn_80187F34(j)]) == 0) {
                score = 0;
            }
        }
        if (best < score) {
            bestIndexes[0] = i;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = i;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (k = 0; k < count; k++) {
            if (battlers[k] != NULL) {
                battlers[k]->_84C = 0;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// TODO Sunny Day, while a member that has Chlorophyll takes the place of the other battler
u32 fn_8018E3A0(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    Unk8017CE00 *members[6];
    u8 pairCount = 0;
    u16 memberCount;
    Unk80182A74 *pair;
    u8 i;
    u8 j;
    s16 best;
    s16 chance;
    u8 k;
    s16 score;
    u8 bestCount;
    s8 other;
    u8 l;
    u32 hasMagnetPull;
    u32 hasArenaTrap;
    u8 m;
    BOOL found = FALSE;
    u8 n;
    u8 roll;
    s32 position;
    for (m = 0; m < 64; m++) {
        fn_80182A74(&pairs[m]);
    }
    memberCount = fn_801C121C(trainer, members);
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    if (fn_801BF4C0(NULL, FALSE) == BATTLE_WEATHER_SUNNY) {
        return FALSE;
    }
    for (l = 0; l < count; l++) {
        if (battlers[l] != NULL && (fn_80182848(trainer, battlers[l], ABILITY_AIR_LOCK) == 2 ||
                                    fn_80182848(trainer, battlers[l], ABILITY_CLOUD_NINE) == 2)) {
            return FALSE;
        }
    }
    for (l = 0; l < opponentCount; l++) {
        if (opponents[l] != NULL && (fn_80182848(trainer, opponents[l], ABILITY_AIR_LOCK) >= 1 ||
                                     fn_80182848(trainer, opponents[l], ABILITY_CLOUD_NINE) >= 1)) {
            return FALSE;
        }
    }
    for (k = 0; k < memberCount; k++) {
        if (fn_8017FB0C(trainer, members[k], ABILITY_CHLOROPHYLL) == TRUE) {
            found = TRUE;
            break;
        }
    }
    if (!found) {
        return FALSE;
    }
    for (n = 0; n < opponentCount; n++) {
        if (opponents[n] != NULL && fn_80182848(trainer, opponents[n], ABILITY_SHADOW_TAG) >= 1) {
            return FALSE;
        }
    }
    hasMagnetPull = FALSE;
    for (n = 0; n < opponentCount; n++) {
        if (opponents[n] != NULL && fn_80182848(trainer, opponents[n], ABILITY_MAGNET_PULL) >= 1) {
            hasMagnetPull = TRUE;
            break;
        }
    }
    hasArenaTrap = FALSE;
    for (n = 0; n < opponentCount; n++) {
        if (opponents[n] != NULL && fn_80182848(trainer, opponents[n], ABILITY_ARENA_TRAP) >= 1) {
            hasArenaTrap = TRUE;
            break;
        }
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_SUNNY_DAY, 0, 0);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    for (k = 0; k < opponentCount; k++) {
        if (opponents[k] == NULL) {
            continue;
        }
        if (fn_801807FC(trainer, opponents[k], TYPE_FIRE) == TRUE) {
            chance = fn_8017F244(chance, -10);
        }
        if (fn_80182848(trainer, opponents[k], ABILITY_CHLOROPHYLL) >= 1) {
            chance = fn_8017F2A8(chance, trainer, 1227);
        }
        if (fn_80182848(trainer, opponents[k], ABILITY_SOLAR_POWER) >= 1) {
            chance = fn_8017F244(chance, -10);
        }
        if (fn_80182848(trainer, opponents[k], ABILITY_LEAF_GUARD) >= 1) {
            chance = fn_8017F244(chance, -10);
        }
        if (fn_80182848(trainer, opponents[k], ABILITY_FLOWER_GIFT) >= 1) {
            chance = fn_8017F244(chance, -10);
        }
        if (fn_80182848(trainer, opponents[k], ABILITY_DRY_SKIN) >= 1) {
            chance = fn_8017F244(chance, 10);
        }
        if (fn_80182350(trainer, opponents[k], MOVE_THUNDER) >= 1) {
            chance = fn_8017F244(chance, 10);
        }
    }
    best = 0;
    for (i = 0; i < pairCount; i++) {
        pair = &pairs[i];
        score = fn_801864F8(pair, chance, trainer, battlers, opponents, -1);
        for (j = 0; j < lbl_8063F266._0; j++) {
            if (pair->moves[j] == MOVE_SUNNY_DAY) {
                other = fn_80187F34(j);
                if (fn_80182848(trainer, pair->battlers[fn_80187F34(j)], ABILITY_CHLOROPHYLL) == 0) {
                    score = 0;
                }
                if (hasMagnetPull == TRUE && fn_801807FC(trainer, pair->battlers[fn_80187F34(j)], TYPE_STEEL) == TRUE) {
                    score = 0;
                }
                if (hasArenaTrap == TRUE &&
                    fn_801807FC(trainer, pair->battlers[fn_80187F34(j)], TYPE_FLYING) == FALSE &&
                    fn_80182848(trainer, pair->battlers[fn_80187F34(j)], ABILITY_LEVITATE) != 2) {
                    score = 0;
                }
            }
        }
        if (best < score) {
            bestIndexes[0] = i;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = i;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (m = 0; m < memberCount; m++) {
            if (fn_8017FB0C(trainer, members[m], ABILITY_CHLOROPHYLL) == FALSE) {
                continue;
            }
            position = fn_8018BF18(members[m]);
            if (position < 0) {
                continue;
            }
            if (fn_801BFFB4(lbl_8063F248, arg5->battlers[other], NULL) != 0) {
                return FALSE;
            }
            fn_801C3B64(arg5->battlers[other], members[m]);
            for (j = 0; j < count; j++) {
                if (battlers[j] != NULL) {
                    battlers[j]->_84C = 0;
                }
            }
            return TRUE;
        }
    }
    return FALSE;
}

// TODO Rain Dance, while a member that has Swift Swim takes the place of the other battler
u32 fn_8018EAC0(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    Unk8017CE00 *members[6];
    u8 pairCount = 0;
    u16 memberCount;
    Unk80182A74 *pair;
    u8 i;
    u8 j;
    s16 best;
    s16 chance;
    u8 k;
    s16 score;
    u8 bestCount;
    s8 other;
    u8 l;
    u32 hasMagnetPull;
    u32 hasArenaTrap;
    u8 m;
    BOOL found = FALSE;
    u8 n;
    u8 roll;
    s32 position;
    for (m = 0; m < 64; m++) {
        fn_80182A74(&pairs[m]);
    }
    memberCount = fn_801C121C(trainer, members);
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    if (fn_801BF4C0(NULL, FALSE) == BATTLE_WEATHER_RAINING) {
        return FALSE;
    }
    for (l = 0; l < count; l++) {
        if (battlers[l] != NULL && (fn_80182848(trainer, battlers[l], ABILITY_AIR_LOCK) == 2 ||
                                    fn_80182848(trainer, battlers[l], ABILITY_CLOUD_NINE) == 2)) {
            return FALSE;
        }
    }
    for (l = 0; l < opponentCount; l++) {
        if (opponents[l] != NULL && (fn_80182848(trainer, opponents[l], ABILITY_AIR_LOCK) >= 1 ||
                                     fn_80182848(trainer, opponents[l], ABILITY_CLOUD_NINE) >= 1)) {
            return FALSE;
        }
    }
    for (k = 0; k < memberCount; k++) {
        if (fn_8017FB0C(trainer, members[k], ABILITY_SWIFT_SWIM) == TRUE) {
            found = TRUE;
            break;
        }
    }
    if (!found) {
        return FALSE;
    }
    for (n = 0; n < opponentCount; n++) {
        if (opponents[n] != NULL && fn_80182848(trainer, opponents[n], ABILITY_SHADOW_TAG) >= 1) {
            return FALSE;
        }
    }
    hasMagnetPull = FALSE;
    for (n = 0; n < opponentCount; n++) {
        if (opponents[n] != NULL && fn_80182848(trainer, opponents[n], ABILITY_MAGNET_PULL) >= 1) {
            hasMagnetPull = TRUE;
            break;
        }
    }
    hasArenaTrap = FALSE;
    for (n = 0; n < opponentCount; n++) {
        if (opponents[n] != NULL && fn_80182848(trainer, opponents[n], ABILITY_ARENA_TRAP) >= 1) {
            hasArenaTrap = TRUE;
            break;
        }
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_RAIN_DANCE, 0, 0);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    for (k = 0; k < opponentCount; k++) {
        if (opponents[k] == NULL) {
            continue;
        }
        if (fn_801807FC(trainer, opponents[k], TYPE_WATER) == TRUE) {
            chance = fn_8017F244(chance, -10);
        }
        if (fn_80182848(trainer, opponents[k], ABILITY_RAIN_DISH) >= 1) {
            chance = fn_8017F244(chance, -10);
        }
        if (fn_80182848(trainer, opponents[k], ABILITY_SWIFT_SWIM) >= 1) {
            chance = fn_8017F2A8(chance, trainer, 1230);
        }
        if (fn_80182848(trainer, opponents[k], ABILITY_DRY_SKIN) >= 1) {
            chance = fn_8017F244(chance, -10);
        }
        if (fn_80182848(trainer, opponents[k], ABILITY_HYDRATION) >= 1) {
            chance = fn_8017F244(chance, -10);
        }
        if (fn_80182350(trainer, opponents[k], MOVE_THUNDER) >= 1) {
            chance = fn_8017F244(chance, -10);
        }
    }
    best = 0;
    for (i = 0; i < pairCount; i++) {
        pair = &pairs[i];
        score = fn_801864F8(pair, chance, trainer, battlers, opponents, -1);
        for (j = 0; j < lbl_8063F266._0; j++) {
            if (pair->moves[j] == MOVE_RAIN_DANCE) {
                other = fn_80187F34(j);
                if (fn_80182848(trainer, pair->battlers[fn_80187F34(j)], ABILITY_SWIFT_SWIM) == 0) {
                    score = 0;
                }
                if (hasMagnetPull == TRUE && fn_801807FC(trainer, pair->battlers[fn_80187F34(j)], TYPE_STEEL) == TRUE) {
                    score = 0;
                }
                if (hasArenaTrap == TRUE &&
                    fn_801807FC(trainer, pair->battlers[fn_80187F34(j)], TYPE_FLYING) == FALSE &&
                    fn_80182848(trainer, pair->battlers[fn_80187F34(j)], ABILITY_LEVITATE) != 2) {
                    score = 0;
                }
            }
        }
        if (best < score) {
            bestIndexes[0] = i;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = i;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (m = 0; m < memberCount; m++) {
            if (fn_8017FB0C(trainer, members[m], ABILITY_SWIFT_SWIM) == FALSE) {
                continue;
            }
            position = fn_8018BF18(members[m]);
            if (position < 0) {
                continue;
            }
            if (fn_801BFFB4(lbl_8063F248, arg5->battlers[other], NULL) != 0) {
                return FALSE;
            }
            fn_801C3B64(arg5->battlers[other], members[m]);
            for (j = 0; j < count; j++) {
                if (battlers[j] != NULL) {
                    battlers[j]->_84C = 0;
                }
            }
            return TRUE;
        }
    }
    return FALSE;
}

// TODO Sandstorm, while a member that has Sand Veil takes the place of the other battler
u32 fn_8018F1B4(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    Unk8017CE00 *members[6];
    u8 pairCount = 0;
    u16 memberCount;
    Unk80182A74 *pair;
    u8 i;
    u8 j;
    s16 best;
    s16 chance;
    u8 k;
    s16 score;
    u8 bestCount;
    s8 other;
    u8 l;
    u32 hasMagnetPull;
    u32 hasArenaTrap;
    u8 m;
    BOOL found = FALSE;
    u8 n;
    u8 roll;
    s32 position;
    for (m = 0; m < 64; m++) {
        fn_80182A74(&pairs[m]);
    }
    memberCount = fn_801C121C(trainer, members);
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    if (fn_801BF4C0(NULL, FALSE) == BATTLE_WEATHER_SANDSTORM) {
        return FALSE;
    }
    for (l = 0; l < count; l++) {
        if (battlers[l] != NULL && (fn_80182848(trainer, battlers[l], ABILITY_AIR_LOCK) == 2 ||
                                    fn_80182848(trainer, battlers[l], ABILITY_CLOUD_NINE) == 2)) {
            return FALSE;
        }
    }
    for (l = 0; l < opponentCount; l++) {
        if (opponents[l] != NULL && (fn_80182848(trainer, opponents[l], ABILITY_AIR_LOCK) >= 1 ||
                                     fn_80182848(trainer, opponents[l], ABILITY_CLOUD_NINE) >= 1)) {
            return FALSE;
        }
    }
    for (k = 0; k < memberCount; k++) {
        if (fn_8017FB0C(trainer, members[k], ABILITY_SAND_VEIL) == TRUE) {
            found = TRUE;
            break;
        }
    }
    if (!found) {
        return FALSE;
    }
    for (n = 0; n < opponentCount; n++) {
        if (opponents[n] != NULL && fn_80182848(trainer, opponents[n], ABILITY_SHADOW_TAG) >= 1) {
            return FALSE;
        }
    }
    hasMagnetPull = FALSE;
    for (n = 0; n < opponentCount; n++) {
        if (opponents[n] != NULL && fn_80182848(trainer, opponents[n], ABILITY_MAGNET_PULL) >= 1) {
            hasMagnetPull = TRUE;
            break;
        }
    }
    hasArenaTrap = FALSE;
    for (n = 0; n < opponentCount; n++) {
        if (opponents[n] != NULL && fn_80182848(trainer, opponents[n], ABILITY_ARENA_TRAP) >= 1) {
            hasArenaTrap = TRUE;
            break;
        }
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_SANDSTORM, 0, 0);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    for (k = 0; k < opponentCount; k++) {
        if (opponents[k] == NULL) {
            continue;
        }
        if (fn_801807FC(trainer, opponents[k], TYPE_ROCK) == TRUE ||
            fn_801807FC(trainer, opponents[k], TYPE_STEEL) == TRUE ||
            fn_801807FC(trainer, opponents[k], TYPE_GROUND) == TRUE) {
            chance = fn_8017F244(chance, -10);
        }
        if (fn_80182848(trainer, opponents[k], ABILITY_SAND_VEIL) >= 1) {
            chance = fn_8017F244(chance, -10);
        }
    }
    best = 0;
    for (i = 0; i < pairCount; i++) {
        pair = &pairs[i];
        score = fn_801864F8(pair, chance, trainer, battlers, opponents, -1);
        for (j = 0; j < lbl_8063F266._0; j++) {
            if (pair->moves[j] == MOVE_SANDSTORM) {
                other = fn_80187F34(j);
                if (fn_80182848(trainer, pair->battlers[fn_80187F34(j)], ABILITY_SAND_VEIL) == 0) {
                    score = 0;
                }
                if (hasMagnetPull == TRUE && fn_801807FC(trainer, pair->battlers[fn_80187F34(j)], TYPE_STEEL) == TRUE) {
                    score = 0;
                }
                if (hasArenaTrap == TRUE &&
                    fn_801807FC(trainer, pair->battlers[fn_80187F34(j)], TYPE_FLYING) == FALSE &&
                    fn_80182848(trainer, pair->battlers[fn_80187F34(j)], ABILITY_LEVITATE) != 2) {
                    score = 0;
                }
            }
        }
        if (best < score) {
            bestIndexes[0] = i;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = i;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (m = 0; m < memberCount; m++) {
            if (fn_8017FB0C(trainer, members[m], ABILITY_SAND_VEIL) == FALSE) {
                continue;
            }
            position = fn_8018BF18(members[m]);
            if (position < 0) {
                continue;
            }
            if (fn_801BFFB4(lbl_8063F248, arg5->battlers[other], NULL) != 0) {
                return FALSE;
            }
            fn_801C3B64(arg5->battlers[other], members[m]);
            for (j = 0; j < count; j++) {
                if (battlers[j] != NULL) {
                    battlers[j]->_84C = 0;
                }
            }
            return TRUE;
        }
    }
    return FALSE;
}

// TODO Skill Swap on a battler that has Truant or Slow Start
u32 fn_8018F824(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    u8 pairCount = 0;
    s16 chance;
    u8 i;
    u8 j;
    u8 l;
    s16 best;
    s16 score;
    u8 bestCount;
    u8 k;
    u8 roll;
    for (k = 0; k < 64; k++) {
        fn_80182A74(&pairs[k]);
    }
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_SKILL_SWAP, 0, 0);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    best = 0;
    for (i = 0; i < pairCount; i++) {
        for (l = 0; l < lbl_8063F266._0; l++) {
            if (pairs[i].moves[l] == MOVE_SKILL_SWAP) {
                pairs[i].targets[l] = pairs[i].battlers[fn_80187F34(l)];
            }
        }
        score = fn_801864F8(&pairs[i], chance, trainer, battlers, opponents, -1);
        for (j = 0; j < lbl_8063F266._0; j++) {
            if (pairs[i].moves[j] != MOVE_SKILL_SWAP) {
                if (fn_80182848(trainer, pairs[i].battlers[j], ABILITY_TRUANT) != 2 &&
                    fn_80182848(trainer, pairs[i].battlers[j], ABILITY_SLOW_START) != 2) {
                    score = 0;
                }
                if (fn_8017FB0C(trainer, fn_8017F05C(pairs[i].battlers[j]), ABILITY_TRUANT) == FALSE &&
                    fn_8017FB0C(trainer, fn_8017F05C(pairs[i].battlers[j]), ABILITY_SLOW_START) == FALSE) {
                    score = 0;
                }
            }
            if (pairs[i].moves[j] == MOVE_SKILL_SWAP) {
                Unk801C67D8 canUse = fn_801C67D8(pairs[i].moves[j]);
                if (canUse(trainer, pairs[i].battlers[j], pairs[i].moves[j], pairs[i].targets[j]) == 0) {
                    score = 0;
                }
                if (pairs[i].moves[fn_80187F34(j)] == MOVE_SKILL_SWAP) {
                    score = 0;
                }
                if (fn_80182848(trainer, pairs[i].battlers[j], ABILITY_TRUANT) == 2 ||
                    fn_80182848(trainer, pairs[i].battlers[j], ABILITY_SLOW_START) == 2) {
                    score = 0;
                }
            }
        }
        if (best < score) {
            bestIndexes[0] = i;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = i;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (k = 0; k < count; k++) {
            if (battlers[k] != NULL) {
                battlers[k]->_84C = 29;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// TODO Skill Swap, for a battler that has Truant; one battler at a time
u32 fn_8018FBE4(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    u8 pairCount = 0;
    s16 chance;
    u8 j;
    u8 i;
    s16 best;
    s16 score;
    u8 bestCount;
    u8 k;
    u8 roll;
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    for (i = 0; i < count; i++) {
        for (k = 0; k < 64; k++) {
            fn_80182A74(&pairs[k]);
        }
        pairCount = 0;
        fn_80184108(trainer, pairs, &pairCount, 1, MOVE_SKILL_SWAP, 0, 0);
        if (pairCount == 0) {
            return FALSE;
        }
        best = 0;
        for (j = 0; j < pairCount; j++) {
            score = fn_801864F8(&pairs[j], chance, trainer, battlers, opponents, -1);
            pairs[j].battlers[fn_80187F34(i)] = NULL;
            if (pairs[j].moves[i] == MOVE_SKILL_SWAP &&
                fn_80182848(trainer, pairs[j].battlers[i], ABILITY_TRUANT) != 2) {
                score = 0;
            }
            if (best < score) {
                bestIndexes[0] = j;
                best = score;
                bestCount = 1;
            } else if (best == score && best > 0) {
                bestIndexes[bestCount++] = j;
            }
        }
        fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
        roll = fn_8017E900() % 100;
        if (best != 0 && best + arg6 * 100 / 255 > roll) {
            if (battlers[i] != NULL) {
                battlers[i]->_84C = 0;
            }
            fn_80184014(trainer, arg5);
        }
    }
    return FALSE;
}

// TODO Follow Me, then a move that raises a stat
u32 fn_8018FE38(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    u8 pairCount = 0;
    s16 chance;
    u8 i;
    u8 j;
    u8 l;
    s16 best;
    s16 score;
    u8 bestCount;
    u8 k;
    u8 roll;
    for (k = 0; k < 64; k++) {
        fn_80182A74(&pairs[k]);
    }
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_FOLLOW_ME, 2, 4);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    best = 0;
    for (i = 0; i < pairCount; i++) {
        score = fn_801864F8(&pairs[i], chance, trainer, battlers, opponents, -1);
        for (j = 0; j < lbl_8063F266._0; j++) {
            for (l = 0; l < 16; l++) {
                if (lbl_804217A4[l].move == pairs[i].moves[j] && fn_801818F8(trainer, pairs[i].battlers[j]) == TRUE) {
                    score = 0;
                }
            }
        }
        if (best < score) {
            bestIndexes[0] = i;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = i;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (k = 0; k < count; k++) {
            if (battlers[k] != NULL) {
                battlers[k]->_84C = 0;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// TODO Follow Me, then Focus Punch
u32 fn_801900C4(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 pairCount = 0;
    u8 i;
    s16 score;
    for (i = 0; i < 64; i++) {
        fn_80182A74(&pairs[i]);
    }
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_FOLLOW_ME, 1, MOVE_FOCUS_PUNCH);
    if (pairCount == 0) {
        return FALSE;
    }
    score = fn_80187060(battlers, count, opponents, opponentCount);
    score = fn_801863B8(pairs, pairCount, score, trainer, battlers, opponents, arg5, -1);
    if (score > 0 && score + arg6 * 100 / 255 > (u8)(fn_8017E900() % 100)) {
        for (i = 0; i < count; i++) {
            if (battlers[i] != NULL) {
                battlers[i]->_84C = 0;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// TODO Perish Song, while a member that has Shadow Tag takes the place of the other battler
u32 fn_8019024C(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    Unk8017CE00 *members[6];
    u8 pairCount = 0;
    s16 chance;
    u16 memberCount;
    Unk80182A74 *pair;
    u8 i;
    u8 j;
    s16 best;
    s8 other;
    u8 k;
    u32 hasMagnetPull;
    u32 hasArenaTrap;
    s16 score;
    u8 bestCount;
    u8 m;
    BOOL found = FALSE;
    u8 n;
    u8 roll;
    s32 position;
    for (m = 0; m < 64; m++) {
        fn_80182A74(&pairs[m]);
    }
    memberCount = fn_801C121C(trainer, members);
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    for (m = 0; m < count; m++) {
        if (battlers[m] != NULL && fn_80182848(trainer, battlers[m], ABILITY_SHADOW_TAG) == 2) {
            return FALSE;
        }
    }
    for (m = 0; m < opponentCount; m++) {
        if (opponents[m] != NULL && fn_80182848(trainer, opponents[m], ABILITY_SHADOW_TAG) >= 1) {
            return FALSE;
        }
    }
    for (k = 0; k < memberCount; k++) {
        if (fn_8017FB0C(trainer, members[k], ABILITY_SHADOW_TAG) == TRUE) {
            found = TRUE;
            break;
        }
    }
    if (!found) {
        return FALSE;
    }
    hasMagnetPull = FALSE;
    for (n = 0; n < opponentCount; n++) {
        if (opponents[n] != NULL && fn_80182848(trainer, opponents[n], ABILITY_MAGNET_PULL) >= 1) {
            hasMagnetPull = TRUE;
            break;
        }
    }
    hasArenaTrap = FALSE;
    for (n = 0; n < opponentCount; n++) {
        if (opponents[n] != NULL && fn_80182848(trainer, opponents[n], ABILITY_ARENA_TRAP) >= 1) {
            hasArenaTrap = TRUE;
            break;
        }
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_PERISH_SONG, 0, 0);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    best = 0;
    for (i = 0; i < pairCount; i++) {
        pair = &pairs[i];
        score = fn_801864F8(pair, chance, trainer, battlers, opponents, -1);
        for (j = 0; j < lbl_8063F266._0; j++) {
            if (pair->moves[j] == MOVE_PERISH_SONG) {
                other = fn_80187F34(j);
                if (hasMagnetPull == TRUE && fn_801807FC(trainer, pair->battlers[fn_80187F34(j)], TYPE_STEEL) == TRUE) {
                    score = 0;
                }
                if (hasArenaTrap == TRUE &&
                    fn_801807FC(trainer, pair->battlers[fn_80187F34(j)], TYPE_FLYING) == FALSE &&
                    fn_80182848(trainer, pair->battlers[fn_80187F34(j)], ABILITY_LEVITATE) != 2) {
                    score = 0;
                }
            }
        }
        if (best < score) {
            bestIndexes[0] = i;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = i;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (m = 0; m < memberCount; m++) {
            if (fn_8017FB0C(trainer, members[m], ABILITY_SHADOW_TAG) == FALSE) {
                continue;
            }
            position = fn_8018BF18(members[m]);
            if (position < 0) {
                continue;
            }
            if (fn_801BFFB4(lbl_8063F248, arg5->battlers[other], NULL) != 0) {
                return FALSE;
            }
            fn_801C3B64(arg5->battlers[other], members[m]);
            for (j = 0; j < count; j++) {
                if (battlers[j] != NULL) {
                    battlers[j]->_84C = 0;
                }
            }
            return TRUE;
        }
    }
    return FALSE;
}

// TODO Toxic or Will-O-Wisp on the partner, which then uses Facade
u32 fn_80190748(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    u8 pairCount = 0;
    s16 chance;
    u8 i;
    u8 j;
    s16 best;
    s16 score;
    u8 bestCount;
    u8 k;
    u8 roll;
    for (i = 0; i < 64; i++) {
        fn_80182A74(&pairs[i]);
    }
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_TOXIC, 1, MOVE_FACADE);
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_WILL_O_WISP, 1, MOVE_FACADE);
    fn_8018563C(trainer, pairs, &pairCount, MOVE_TOXIC, 1);
    fn_8018563C(trainer, pairs, &pairCount, MOVE_WILL_O_WISP, 1);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    best = 0;
    for (i = 0; i < pairCount; i++) {
        for (j = 0; j < lbl_8063F266._0; j++) {
            if (pairs[i].moves[j] == MOVE_FACADE) {
                pairs[i].targets[fn_80187F34(j)] = pairs[i].battlers[j];
            }
        }
        score = fn_801864F8(&pairs[i], chance, trainer, battlers, opponents, -1);
        for (j = 0; j < lbl_8063F266._0; j++) {
            if (pairs[i].moves[j] == MOVE_FACADE) {
                if (fn_80182848(trainer, pairs[i].battlers[j], ABILITY_GUTS) == 2 ||
                    fn_80182848(trainer, pairs[i].battlers[j], ABILITY_MARVEL_SCALE) == 2 ||
                    fn_80182848(trainer, pairs[i].battlers[j], ABILITY_QUICK_FEET) == 2) {
                    score += 10;
                }
                if (fn_801C4340(pairs[i].battlers[j]) == TRUE) {
                    score = 0;
                }
                Unk801C67D8 canUse = fn_801C67D8(pairs[i].moves[fn_80187F34(j)]);
                if (canUse(trainer,
                           pairs[i].battlers[fn_80187F34(j)],
                           pairs[i].moves[fn_80187F34(j)],
                           pairs[i].targets[fn_80187F34(j)]) == 0) {
                    score = 0;
                }
            }
        }
        if (best < score) {
            bestIndexes[0] = i;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = i;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (k = 0; k < count; k++) {
            if (battlers[k] != NULL) {
                battlers[k]->_84C = 0;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// TODO A Fire move, while a member that has Flash Fire takes the place of the other battler
u32 fn_80190B28(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    Unk8017CE00 *members[6];
    u8 pairCount = 0;
    s16 chance;
    u8 i;
    u8 j;
    s16 best;
    s16 score;
    BOOL hasDamagingMove;
    u8 bestCount;
    u8 k;
    u32 hasMagnetPull;
    u32 hasArenaTrap;
    u16 memberCount;
    u8 m;
    BOOL found = FALSE;
    s8 other;
    u8 n;
    u8 roll;
    s32 position;
    for (m = 0; m < 64; m++) {
        fn_80182A74(&pairs[m]);
    }
    memberCount = fn_801C121C(trainer, members);
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    for (m = 0; m < opponentCount; m++) {
        if (opponents[m] != NULL && fn_80182848(trainer, opponents[m], ABILITY_SHADOW_TAG) >= 1) {
            return FALSE;
        }
    }
    for (k = 0; k < memberCount; k++) {
        if (fn_8017FB0C(trainer, members[k], ABILITY_FLASH_FIRE) == TRUE) {
            found = TRUE;
            break;
        }
    }
    if (!found) {
        return FALSE;
    }
    hasMagnetPull = FALSE;
    for (n = 0; n < opponentCount; n++) {
        if (opponents[n] != NULL && fn_80182848(trainer, opponents[n], ABILITY_MAGNET_PULL) >= 1) {
            hasMagnetPull = TRUE;
            break;
        }
    }
    hasArenaTrap = FALSE;
    for (n = 0; n < opponentCount; n++) {
        if (opponents[n] != NULL && fn_80182848(trainer, opponents[n], ABILITY_ARENA_TRAP) >= 1) {
            hasArenaTrap = TRUE;
            break;
        }
    }
    fn_80184108(trainer, pairs, &pairCount, 3, TYPE_FIRE, 0, 0);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    best = 0;
    for (i = 0; i < pairCount; i++) {
        score = fn_801864F8(&pairs[i], chance, trainer, battlers, opponents, -1);
        hasDamagingMove = FALSE;
        for (j = 0; j < lbl_8063F266._0; j++) {
            if (fn_8017F464(trainer, pairs[i].moves[j], pairs[i].battlers[j]) == TYPE_FIRE) {
                other = fn_80187F34(j);
                if (fn_801C65B4(pairs[i].moves[j], 1) == 1) {
                    hasDamagingMove = TRUE;
                }
                if (fn_8017F464(trainer, pairs[i].moves[fn_80187F34(j)], pairs[i].battlers[fn_80187F34(j)]) ==
                        TYPE_FIRE &&
                    fn_801C65B4(pairs[i].moves[fn_80187F34(j)], 1) == 1) {
                    hasDamagingMove = TRUE;
                }
                if (!hasDamagingMove) {
                    score = 0;
                }
                if (hasMagnetPull == TRUE &&
                    fn_801807FC(trainer, pairs[i].battlers[fn_80187F34(j)], TYPE_STEEL) == TRUE) {
                    score = 0;
                }
                if (hasArenaTrap == TRUE &&
                    fn_801807FC(trainer, pairs[i].battlers[fn_80187F34(j)], TYPE_FLYING) == FALSE &&
                    fn_80182848(trainer, pairs[i].battlers[fn_80187F34(j)], ABILITY_LEVITATE) != 2) {
                    score = 0;
                }
            }
        }
        if (best < score) {
            bestIndexes[0] = i;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = i;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (m = 0; m < memberCount; m++) {
            if (fn_8017FB0C(trainer, members[m], ABILITY_FLASH_FIRE) == FALSE) {
                continue;
            }
            position = fn_8018BF18(members[m]);
            if (position < 0) {
                continue;
            }
            if (fn_801BFFB4(lbl_8063F248, arg5->battlers[other], NULL) != 0) {
                return FALSE;
            }
            fn_801C3B64(arg5->battlers[other], members[m]);
            for (j = 0; j < count; j++) {
                if (battlers[j] != NULL) {
                    battlers[j]->_84C = 0;
                }
            }
            return TRUE;
        }
    }
    return FALSE;
}

// TODO Perish Song, while a member that has Soundproof takes the place of the other battler
u32 fn_80191088(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    Unk8017CE00 *members[6];
    u8 pairCount = 0;
    s16 chance;
    u16 memberCount;
    u8 i;
    u8 j;
    s16 best;
    u8 k;
    s16 score;
    u8 bestCount;
    s8 other;
    u32 hasMagnetPull;
    u32 hasArenaTrap;
    u8 m;
    BOOL found = FALSE;
    u8 n;
    u8 roll;
    s32 position;
    for (m = 0; m < 64; m++) {
        fn_80182A74(&pairs[m]);
    }
    memberCount = fn_801C121C(trainer, members);
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    for (m = 0; m < opponentCount; m++) {
        if (opponents[m] != NULL && fn_80182848(trainer, opponents[m], ABILITY_SHADOW_TAG) >= 1) {
            return FALSE;
        }
    }
    for (k = 0; k < memberCount; k++) {
        if (fn_8017FB0C(trainer, members[k], ABILITY_SOUNDPROOF) == TRUE) {
            found = TRUE;
            break;
        }
    }
    if (!found) {
        return FALSE;
    }
    hasMagnetPull = FALSE;
    for (n = 0; n < opponentCount; n++) {
        if (opponents[n] != NULL && fn_80182848(trainer, opponents[n], ABILITY_MAGNET_PULL) >= 1) {
            hasMagnetPull = TRUE;
            break;
        }
    }
    hasArenaTrap = FALSE;
    for (n = 0; n < opponentCount; n++) {
        if (opponents[n] != NULL && fn_80182848(trainer, opponents[n], ABILITY_ARENA_TRAP) >= 1) {
            hasArenaTrap = TRUE;
            break;
        }
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_PERISH_SONG, 0, 0);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    best = 0;
    for (i = 0; i < pairCount; i++) {
        score = fn_801864F8(&pairs[i], chance, trainer, battlers, opponents, -1);
        for (j = 0; j < lbl_8063F266._0; j++) {
            if (pairs[i].moves[j] == MOVE_PERISH_SONG) {
                other = fn_80187F34(j);
                if (hasMagnetPull == TRUE &&
                    fn_801807FC(trainer, pairs[i].battlers[fn_80187F34(j)], TYPE_STEEL) == TRUE) {
                    score = 0;
                }
                if (hasArenaTrap == TRUE &&
                    fn_801807FC(trainer, pairs[i].battlers[fn_80187F34(j)], TYPE_FLYING) == FALSE &&
                    fn_80182848(trainer, pairs[i].battlers[fn_80187F34(j)], ABILITY_LEVITATE) != 2) {
                    score = 0;
                }
            }
        }
        if (best < score) {
            bestIndexes[0] = i;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = i;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (m = 0; m < memberCount; m++) {
            if (fn_8017FB0C(trainer, members[m], ABILITY_SOUNDPROOF) == FALSE) {
                continue;
            }
            position = fn_8018BF18(members[m]);
            if (position < 0) {
                continue;
            }
            if (fn_801BFFB4(lbl_8063F248, arg5->battlers[other], NULL) != 0) {
                return FALSE;
            }
            fn_801C3B64(arg5->battlers[other], members[m]);
            for (j = 0; j < count; j++) {
                if (battlers[j] != NULL) {
                    battlers[j]->_84C = 0;
                }
            }
            return TRUE;
        }
    }
    return FALSE;
}

// TODO Swagger on the partner, whose place is taken by a member that cannot be confused
u32 fn_8019153C(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    Unk8017CE00 *members[6];
    u8 pairCount = 0;
    s16 chance;
    u16 memberCount;
    u8 i;
    u8 j;
    s16 best;
    u8 k;
    s16 score;
    u8 bestCount;
    s8 other;
    u32 hasMagnetPull;
    u32 hasArenaTrap;
    u8 m;
    BOOL found = FALSE;
    u8 n;
    u8 roll;
    s32 position;
    for (m = 0; m < 64; m++) {
        fn_80182A74(&pairs[m]);
    }
    memberCount = fn_801C121C(trainer, members);
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    for (m = 0; m < opponentCount; m++) {
        if (opponents[m] != NULL && fn_80182848(trainer, opponents[m], ABILITY_SHADOW_TAG) >= 1) {
            return FALSE;
        }
    }
    for (k = 0; k < memberCount; k++) {
        if (fn_8017FB0C(trainer, members[k], ABILITY_OWN_TEMPO) == TRUE ||
            fn_8017F778(trainer, members[k]) == HOLD_EFFECT_CONFUSE_RESTORE) {
            found = TRUE;
            break;
        }
    }
    if (!found) {
        return FALSE;
    }
    hasMagnetPull = FALSE;
    for (n = 0; n < opponentCount; n++) {
        if (opponents[n] != NULL && fn_80182848(trainer, opponents[n], ABILITY_MAGNET_PULL) >= 1) {
            hasMagnetPull = TRUE;
            break;
        }
    }
    hasArenaTrap = FALSE;
    for (n = 0; n < opponentCount; n++) {
        if (opponents[n] != NULL && fn_80182848(trainer, opponents[n], ABILITY_ARENA_TRAP) >= 1) {
            hasArenaTrap = TRUE;
            break;
        }
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_SWAGGER, 0, 0);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    best = 0;
    for (i = 0; i < pairCount; i++) {
        for (k = 0; k < lbl_8063F266._0; k++) {
            if (pairs[i].moves[k] == MOVE_SWAGGER) {
                other = fn_80187F34(k);
                pairs[i].targets[k] = pairs[i].battlers[fn_80187F34(k)];
            }
        }
        score = fn_801864F8(&pairs[i], chance, trainer, battlers, opponents, -1);
        for (j = 0; j < lbl_8063F266._0; j++) {
            if (pairs[i].moves[j] == MOVE_SWAGGER) {
                Unk801C67D8 canUse = fn_801C67D8(pairs[i].moves[j]);
                if (canUse(trainer, pairs[i].battlers[j], pairs[i].moves[j], pairs[i].targets[j]) == 0) {
                    score = 0;
                }
                if (fn_80180618(trainer, pairs[i].targets[fn_80187F34(j)], ABILITY_OWN_TEMPO) == TRUE ||
                    fn_801804B8(trainer, pairs[i].targets[fn_80187F34(j)]) == HOLD_EFFECT_CONFUSE_RESTORE) {
                    score = 0;
                }
                if (hasMagnetPull == TRUE &&
                    fn_801807FC(trainer, pairs[i].battlers[fn_80187F34(j)], TYPE_STEEL) == TRUE) {
                    score = 0;
                }
                if (hasArenaTrap == TRUE &&
                    fn_801807FC(trainer, pairs[i].battlers[fn_80187F34(j)], TYPE_FLYING) == FALSE &&
                    fn_80182848(trainer, pairs[i].battlers[fn_80187F34(j)], ABILITY_LEVITATE) != 2) {
                    score = 0;
                }
            }
        }
        if (best < score) {
            bestIndexes[0] = i;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = i;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (m = 0; m < memberCount; m++) {
            if (fn_8017FB0C(trainer, members[m], ABILITY_OWN_TEMPO) == FALSE &&
                fn_8017F778(trainer, members[m]) != HOLD_EFFECT_CONFUSE_RESTORE) {
                continue;
            }
            position = fn_8018BF18(members[m]);
            if (position < 0) {
                continue;
            }
            if (fn_801BFFB4(lbl_8063F248, arg5->battlers[other], NULL) != 0) {
                return FALSE;
            }
            fn_801C3B64(arg5->battlers[other], members[m]);
            for (j = 0; j < count; j++) {
                if (battlers[j] != NULL) {
                    battlers[j]->_84C = 0;
                }
            }
            return TRUE;
        }
    }
    return FALSE;
}

// TODO A move that needs a turn of rest, then Roar or Whirlwind on the battler that used it; better with a member that
// has Intimidate
u32 fn_80191B00(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    Unk8017CE00 *members[6];
    u8 pairCount = 0;
    u8 i;
    u8 j;
    s16 best;
    s16 chance;
    s16 score;
    u8 bestCount;
    BOOL found;
    u8 k;
    u16 memberCount;
    u8 roll;
    for (i = 0; i < 64; i++) {
        fn_80182A74(&pairs[i]);
    }
    memberCount = fn_801C121C(trainer, members);
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    if (memberCount == 0) {
        return FALSE;
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_HYPER_BEAM, 1, MOVE_ROAR);
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_FRENZY_PLANT, 1, MOVE_ROAR);
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_HYDRO_CANNON, 1, MOVE_ROAR);
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_BLAST_BURN, 1, MOVE_ROAR);
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_HYPER_BEAM, 1, MOVE_WHIRLWIND);
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_FRENZY_PLANT, 1, MOVE_WHIRLWIND);
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_HYDRO_CANNON, 1, MOVE_WHIRLWIND);
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_BLAST_BURN, 1, MOVE_WHIRLWIND);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    found = FALSE;
    for (i = 0; i < memberCount; i++) {
        if (fn_8017FB0C(trainer, members[i], ABILITY_INTIMIDATE) == TRUE) {
            found = TRUE;
            break;
        }
    }
    if (!found) {
        chance = fn_8017F244(chance, -10);
    }
    best = 0;
    for (i = 0; i < pairCount; i++) {
        for (j = 0; j < lbl_8063F266._0; j++) {
            if (pairs[i].moves[j] == MOVE_ROAR || pairs[i].moves[j] == MOVE_WHIRLWIND) {
                pairs[i].targets[j] = pairs[i].battlers[fn_80187F34(j)];
            }
        }
        score = fn_801864F8(&pairs[i], chance, trainer, battlers, opponents, -1);
        for (j = 0; j < lbl_8063F266._0; j++) {
            if (pairs[i].moves[j] == MOVE_ROAR || pairs[i].moves[j] == MOVE_WHIRLWIND) {
                Unk801C67D8 canUse = fn_801C67D8(pairs[i].moves[j]);
                if (canUse(trainer, pairs[i].battlers[j], pairs[i].moves[j], pairs[i].targets[j]) == 0) {
                    score = 0;
                }
            }
        }
        if (best < score) {
            bestIndexes[0] = i;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = i;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (k = 0; k < count; k++) {
            if (battlers[k] != NULL) {
                battlers[k]->_84C = 0;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// TODO Explosion or Self-Destruct with Perish Song, when no battler has Damp
u32 fn_80191F40(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    u8 pairCount = 0;
    s16 chance;
    u8 i;
    u8 j;
    s16 best;
    s16 score;
    u8 bestCount;
    u8 k;
    u8 roll;
    for (k = 0; k < 64; k++) {
        fn_80182A74(&pairs[k]);
    }
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    for (k = 0; k < count; k++) {
        if (battlers[k] != NULL && fn_80182848(trainer, battlers[k], ABILITY_DAMP) >= 1) {
            return FALSE;
        }
    }
    for (k = 0; k < opponentCount; k++) {
        if (opponents[k] != NULL && fn_80182848(trainer, opponents[k], ABILITY_DAMP) >= 1) {
            return FALSE;
        }
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_EXPLOSION, 1, MOVE_PERISH_SONG);
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_SELFDESTRUCT, 1, MOVE_PERISH_SONG);
    fn_8018563C(trainer, pairs, &pairCount, MOVE_PERISH_SONG, 0);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    best = 0;
    for (i = 0; i < pairCount; i++) {
        score = fn_801864F8(&pairs[i], chance, trainer, battlers, opponents, -1);
        for (j = 0; j < lbl_8063F266._0; j++) {
            if (pairs[i].moves[j] == MOVE_PERISH_SONG) {
                if (fn_801807FC(trainer, pairs[i].battlers[j], TYPE_GHOST) == FALSE &&
                    fn_801807FC(trainer, pairs[i].battlers[j], TYPE_ROCK) == FALSE &&
                    fn_801807FC(trainer, pairs[i].battlers[j], TYPE_STEEL) == FALSE) {
                    score = 0;
                }
            }
        }
        if (best < score) {
            bestIndexes[0] = i;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = i;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (k = 0; k < count; k++) {
            if (battlers[k] != NULL) {
                battlers[k]->_84C = 0;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// TODO Substitute, for a battler that gains from low HP; one battler at a time
u32 fn_801922A4(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    u8 pairCount = 0;
    s16 chance;
    u8 i;
    u8 j;
    s16 best;
    s16 score;
    u8 bestCount;
    u8 l;
    u8 roll;
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    for (i = 0; i < count; i++) {
        for (j = 0; j < 64; j++) {
            fn_80182A74(&pairs[j]);
        }
        pairCount = 0;
        fn_80184108(trainer, pairs, &pairCount, 1, MOVE_SUBSTITUTE, 0, 0);
        if (pairCount == 0) {
            return FALSE;
        }
        best = 0;
        for (j = 0; j < pairCount; j++) {
            score = fn_801864F8(&pairs[j], chance, trainer, battlers, opponents, -1);
            pairs[j].battlers[fn_80187F34(i)] = NULL;
            if (pairs[j].moves[i] == MOVE_SUBSTITUTE) {
                for (l = 0; l < 4; l++) {
                    if (fn_80182848(trainer, pairs[j].battlers[i], lbl_806416B0[l]) == 2) {
                        score += 10;
                    }
                }
                for (l = 0; l < 7; l++) {
                    if (lbl_803FC640[l] == fn_801804B8(trainer, pairs[j].battlers[i])) {
                        score += 10;
                    }
                }
                if (fn_80182350(trainer, pairs[j].battlers[i], MOVE_REVERSAL) != 2 &&
                    fn_80182350(trainer, pairs[j].battlers[i], MOVE_FLAIL) != 2) {
                    score = 0;
                }
                if (fn_8017EBB0(pairs[j].battlers[i]) & VOLATILE_CONDITION_SUBSTITUTE) {
                    score = 0;
                }
            }
            if (best < score) {
                bestIndexes[0] = j;
                best = score;
                bestCount = 1;
            } else if (best == score && best > 0) {
                bestIndexes[bestCount++] = j;
            }
        }
        fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
        roll = fn_8017E900() % 100;
        if (best != 0 && best + arg6 * 100 / 255 > roll) {
            if (battlers[i] != NULL) {
                battlers[i]->_84C = 0;
            }
            fn_80184014(trainer, arg5);
        }
    }
    return FALSE;
}

// TODO Trick; one battler at a time
u32 fn_801925A8(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    u8 pairCount = 0;
    s16 chance;
    Unk80182A74 *pair;
    u8 j;
    u8 i;
    s16 best;
    u8 k;
    s16 score;
    u8 bestCount;
    u8 roll;
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    for (i = 0; i < count; i++) {
        for (k = 0; k < 64; k++) {
            fn_80182A74(&pairs[k]);
        }
        pairCount = 0;
        fn_80184108(trainer, pairs, &pairCount, 1, MOVE_TRICK, 0, 0);
        if (pairCount == 0) {
            return FALSE;
        }
        best = 0;
        for (j = 0; j < pairCount; j++) {
            pair = &pairs[j];
            score = fn_801864F8(pair, chance, trainer, battlers, opponents, -1);
            pair->battlers[fn_80187F34(i)] = NULL;
            if (best < score) {
                bestIndexes[0] = j;
                best = score;
                bestCount = 1;
            } else if (best == score && best > 0) {
                bestIndexes[bestCount++] = j;
            }
        }
        fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
        roll = fn_8017E900() % 100;
        if (best != 0 && best + arg6 * 100 / 255 > roll) {
            if (battlers[i] != NULL) {
                battlers[i]->_84C = 0;
            }
            fn_80184014(trainer, arg5);
        }
    }
    return FALSE;
}

// TODO Same as fn_8019306C, with the four moves of each opponent and the 28 of its record
u32 fn_801927B0(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    u16 memberMoves[28];
    Unk8017CE00 *members[6];
    u8 pairCount = 0;
    u8 i;
    u8 j;
    s32 recordDamage;
    u8 k;
    u8 l;
    u16 move;
    s16 chance;
    s16 best;
    u8 bestCount = 0;
    u8 roll;
    u8 noEffectCount;
    u8 total;
    u8 memberCount;
    u8 moveCount;
    u8 firstType;
    u8 noFlinchCount;
    Unk8048DFB8 *target = NULL;
    s32 bestDamage = 0;
    Unk8048DFB8 *partner;
    u8 moveType;
    u8 secondType;
    u8 m;
    u8 n;
    u8 p;
    memberCount = fn_801C121C(trainer, members);
    if (memberCount == 0) {
        return FALSE;
    }
    noEffectCount = 0;
    total = 0;
    for (i = 0; i < memberCount; i++) {
        moveCount = fn_80180ED4(trainer, members[i], memberMoves, NULL, 1);
        for (j = 0; j < moveCount; j++) {
            for (k = 0; k < opponentCount; k++) {
                total++;
                moveType = fn_801851A0(memberMoves[j], 0);
                firstType = fn_801805A0(trainer, opponents[k], 0);
                secondType = fn_801805A0(trainer, opponents[k], 1);
                if (BattleSystem_TypeMatchupMultiplier(moveType, firstType, secondType) == 0) {
                    noEffectCount++;
                }
            }
        }
    }
    if (noEffectCount >= total) {
        return FALSE;
    }
    noFlinchCount = 0;
    for (i = 0; i < opponentCount; i++) {
        if (fn_80182848(trainer, opponents[i], ABILITY_INNER_FOCUS) >= 1 ||
            fn_801807FC(trainer, opponents[i], TYPE_GHOST) == TRUE) {
            noFlinchCount++;
        }
    }
    for (j = 0; j < count; j++) {
        if (fn_801C4328(battlers[j]) == SPECIES_SABLEYE) {
            for (k = 0; k < opponentCount; k++) {
                fn_8018BF18(fn_8017F05C(opponents[k]));
                for (i = 0; i < 4; i++) {
                    move = fn_801C1C40(trainer, opponents[k], i);
                    s32 damage = fn_8019C308(trainer, opponents[k], move, battlers[j], 0);
                    if (bestDamage < damage && fn_80182848(trainer, opponents[k], ABILITY_INNER_FOCUS) == 0 &&
                        fn_801807FC(trainer, opponents[k], TYPE_GHOST) == FALSE) {
                        bestDamage = damage;
                        target = opponents[k];
                    }
                }
                for (l = 0; l < 28; l++) {
                    fn_80182624(trainer, opponents[k], &move, l + 4);
                    recordDamage = fn_8019C308(trainer, opponents[k], move, battlers[j], 0);
                    if (bestDamage < recordDamage && fn_80182848(trainer, opponents[k], ABILITY_INNER_FOCUS) == 0 &&
                        fn_801807FC(trainer, opponents[k], TYPE_GHOST) == FALSE) {
                        bestDamage = recordDamage;
                        target = opponents[k];
                    }
                }
            }
        }
    }
    if (noFlinchCount >= opponentCount) {
        s16 score;
        chance = fn_80187060(battlers, count, opponents, opponentCount);
        for (k = 0; k < count; k++) {
            for (m = 0; m < 64; m++) {
                fn_80182A74(&pairs[m]);
            }
            pairCount = 0;
            fn_80184108(trainer, pairs, &pairCount, 1, MOVE_PROTECT, 0, 0);
            if (pairCount == 0) {
                return FALSE;
            }
            best = 0;
            for (j = 0; j < pairCount; j++) {
                pairs[j].battlers[fn_80187F34(k)] = NULL;
                if (pairs[j].moves[k] == MOVE_PROTECT) {
                    pairs[j].targets[k] = pairs[j].battlers[k];
                }
                score = fn_801864F8(&pairs[j], chance, trainer, battlers, opponents, -1);
                if (pairs[j].moves[k] == MOVE_PROTECT) {
                    Unk801C67D8 canUse = fn_801C67D8(pairs[j].moves[k]);
                    if (canUse(trainer, pairs[j].battlers[k], pairs[j].moves[k], pairs[j].targets[k]) == 0) {
                        score = 0;
                    }
                    if (fn_80182350(trainer, pairs[j].battlers[k], MOVE_BATON_PASS) != 2) {
                        score = 0;
                    }
                }
                if (best < score) {
                    bestIndexes[0] = j;
                    best = score;
                    bestCount = 1;
                } else if (best == score && best > 0) {
                    bestIndexes[bestCount++] = j;
                }
            }
            fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
            roll = fn_8017E900() % 100;
            if (best != 0 && best + arg6 * 100 / 255 > roll) {
                if (battlers[k] != NULL) {
                    battlers[k]->_84C = 20;
                }
                fn_80184014(trainer, arg5);
            }
        }
    } else {
        s16 score;
        for (p = 0; p < 64; p++) {
            fn_80182A74(&pairs[p]);
        }
        if (lbl_8063F266._0 < 2) {
            return FALSE;
        }
        if (count < 2) {
            return FALSE;
        }
        fn_80184108(trainer, pairs, &pairCount, 1, MOVE_FAKE_OUT, 1, MOVE_SWORDS_DANCE);
        if (pairCount == 0) {
            return FALSE;
        }
        chance = fn_80187060(battlers, count, opponents, opponentCount);
        best = 0;
        for (p = 0; p < pairCount; p++) {
            for (n = 0; n < lbl_8063F266._0; n++) {
                if (pairs[p].moves[n] == MOVE_FAKE_OUT) {
                    if (target != NULL) {
                        pairs[p].targets[n] = target;
                    }
                    if (fn_80182848(trainer, pairs[p].targets[n], ABILITY_INNER_FOCUS) >= 1 ||
                        fn_801807FC(trainer, opponents[n], TYPE_GHOST) == TRUE) {
                        partner = (Unk8048DFB8 *)fn_801C0AAC(UNK_801C0AAC_PARTNER_BATTLER, pairs[p].targets[n]);
                        if (partner != NULL && fn_80182848(trainer, partner, ABILITY_INNER_FOCUS) == 0 &&
                            fn_801807FC(trainer, partner, TYPE_GHOST) == FALSE) {
                            pairs[p].targets[n] = partner;
                        }
                    }
                }
            }
            score = fn_801864F8(&pairs[p], chance, trainer, battlers, opponents, -1);
            for (n = 0; n < lbl_8063F266._0; n++) {
                if (pairs[p].moves[n] == MOVE_SWORDS_DANCE &&
                    fn_80182350(trainer, pairs[p].battlers[n], MOVE_BATON_PASS) != 2) {
                    score = 0;
                }
                if (pairs[p].moves[n] == MOVE_FAKE_OUT) {
                    Unk801C67D8 canUse = fn_801C67D8(pairs[p].moves[n]);
                    if (canUse(trainer, pairs[p].battlers[n], pairs[p].moves[n], pairs[p].targets[n]) == 0) {
                        score = 0;
                    }
                }
            }
            if (best < score) {
                bestIndexes[0] = p;
                best = score;
                bestCount = 1;
            } else if (best == score && best > 0) {
                bestIndexes[bestCount++] = p;
            }
        }
        fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
        roll = fn_8017E900() % 100;
        if (best != 0 && best + arg6 * 100 / 255 > roll) {
            for (k = 0; k < count; k++) {
                if (battlers[k] != NULL) {
                    battlers[k]->_84C = 20;
                }
            }
            return TRUE;
        }
    }
    return FALSE;
}

// TODO Protect when no opponent can flinch, else Fake Out with Swords Dance; for battlers that can use Baton Pass
u32 fn_8019306C(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    u16 memberMoves[28];
    u16 opponentMoves[28];
    Unk8017CE00 *members[6];
    u8 pairCount = 0;
    u8 n;
    s16 chance;
    u8 i;
    u8 j;
    u8 k;
    u8 noEffectCount;
    s16 best;
    u8 bestCount = 0;
    u8 roll;
    u8 protectedCount;
    u8 memberCount;
    Unk8048DFB8 *partner;
    s32 damage;
    u8 total;
    Unk8048DFB8 *target = NULL;
    s32 bestDamage = 0;
    u8 moveType;
    u8 opponentMoveCount;
    u8 moveCount;
    u8 type1;
    u8 type2;
    u8 m;
    u8 p;
    memberCount = fn_801C121C(trainer, members);
    if (memberCount == 0) {
        return FALSE;
    }
    noEffectCount = 0;
    total = 0;
    for (i = 0; i < memberCount; i++) {
        moveCount = fn_80180ED4(trainer, members[i], memberMoves, NULL, 1);
        for (j = 0; j < moveCount; j++) {
            for (k = 0; k < opponentCount; k++) {
                total++;
                moveType = fn_801851A0(memberMoves[j], 0);
                type1 = fn_801805A0(trainer, opponents[k], 0);
                type2 = fn_801805A0(trainer, opponents[k], 1);
                if (BattleSystem_TypeMatchupMultiplier(moveType, type1, type2) == 0) {
                    noEffectCount++;
                }
            }
        }
    }
    if (noEffectCount >= total) {
        return FALSE;
    }
    protectedCount = 0;
    for (i = 0; i < opponentCount; i++) {
        if (fn_80182848(trainer, opponents[i], ABILITY_INNER_FOCUS) >= 1 ||
            fn_801807FC(trainer, opponents[i], TYPE_GHOST) == TRUE) {
            protectedCount++;
        }
    }
    for (i = 0; i < count; i++) {
        if (fn_801C4328(battlers[i]) == SPECIES_SABLEYE) {
            for (j = 0; j < opponentCount; j++) {
                opponentMoveCount = fn_801810F4(trainer, opponents[j], opponentMoves, NULL, 0);
                for (k = 0; k < opponentMoveCount; k++) {
                    damage = fn_8019C308(trainer, opponents[j], opponentMoves[k], battlers[i], 0);
                    if (bestDamage < damage && fn_80182848(trainer, opponents[j], ABILITY_INNER_FOCUS) == 0 &&
                        fn_801807FC(trainer, opponents[j], TYPE_GHOST) == FALSE) {
                        bestDamage = damage;
                        target = opponents[j];
                    }
                }
            }
        }
    }
    if (protectedCount >= opponentCount) {
        s16 score;
        chance = fn_80187060(battlers, count, opponents, opponentCount);
        for (k = 0; k < count; k++) {
            for (m = 0; m < 64; m++) {
                fn_80182A74(&pairs[m]);
            }
            pairCount = 0;
            fn_80184108(trainer, pairs, &pairCount, 1, MOVE_PROTECT, 0, 0);
            if (pairCount == 0) {
                return FALSE;
            }
            best = 0;
            for (j = 0; j < pairCount; j++) {
                pairs[j].battlers[fn_80187F34(k)] = NULL;
                if (pairs[j].moves[k] == MOVE_PROTECT) {
                    pairs[j].targets[k] = pairs[j].battlers[k];
                }
                score = fn_801864F8(&pairs[j], chance, trainer, battlers, opponents, -1);
                if (pairs[j].moves[k] == MOVE_PROTECT) {
                    Unk801C67D8 canUse = fn_801C67D8(pairs[j].moves[k]);
                    if (canUse(trainer, pairs[j].battlers[k], pairs[j].moves[k], pairs[j].targets[k]) == 0) {
                        score = 0;
                    }
                    if (fn_80182350(trainer, pairs[j].battlers[k], MOVE_BATON_PASS) != 2) {
                        score = 0;
                    }
                }
                if (best < score) {
                    bestIndexes[0] = j;
                    best = score;
                    bestCount = 1;
                } else if (best == score && best > 0) {
                    bestIndexes[bestCount++] = j;
                }
            }
            fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
            roll = fn_8017E900() % 100;
            if (best != 0 && best + arg6 * 100 / 255 > roll) {
                if (battlers[k] != NULL) {
                    battlers[k]->_84C = 21;
                }
                fn_80184014(trainer, arg5);
            }
        }
    } else {
        s16 score;
        for (p = 0; p < 64; p++) {
            fn_80182A74(&pairs[p]);
        }
        if (lbl_8063F266._0 < 2) {
            return FALSE;
        }
        if (count < 2) {
            return FALSE;
        }
        fn_80184108(trainer, pairs, &pairCount, 1, MOVE_FAKE_OUT, 1, MOVE_SWORDS_DANCE);
        if (pairCount == 0) {
            return FALSE;
        }
        chance = fn_80187060(battlers, count, opponents, opponentCount);
        best = 0;
        for (p = 0; p < pairCount; p++) {
            for (n = 0; n < lbl_8063F266._0; n++) {
                if (pairs[p].moves[n] == MOVE_FAKE_OUT) {
                    if (target != NULL) {
                        pairs[p].targets[n] = target;
                    }
                    if (fn_80182848(trainer, pairs[p].targets[n], ABILITY_INNER_FOCUS) >= 1 ||
                        fn_801807FC(trainer, opponents[n], TYPE_GHOST) == TRUE) {
                        partner = (Unk8048DFB8 *)fn_801C0AAC(UNK_801C0AAC_PARTNER_BATTLER, pairs[p].targets[n]);
                        if (partner != NULL && fn_80182848(trainer, partner, ABILITY_INNER_FOCUS) == 0 &&
                            fn_801807FC(trainer, partner, TYPE_GHOST) == FALSE) {
                            pairs[p].targets[n] = partner;
                        }
                    }
                }
            }
            score = fn_801864F8(&pairs[p], chance, trainer, battlers, opponents, -1);
            for (n = 0; n < lbl_8063F266._0; n++) {
                if (pairs[p].moves[n] == MOVE_SWORDS_DANCE &&
                    fn_80182350(trainer, pairs[p].battlers[n], MOVE_BATON_PASS) != 2) {
                    score = 0;
                }
                if (pairs[p].moves[n] == MOVE_FAKE_OUT) {
                    Unk801C67D8 canUse = fn_801C67D8(pairs[p].moves[n]);
                    if (canUse(trainer, pairs[p].battlers[n], pairs[p].moves[n], pairs[p].targets[n]) == 0) {
                        score = 0;
                    }
                }
            }
            if (best < score) {
                bestIndexes[0] = p;
                best = score;
                bestCount = 1;
            } else if (best == score && best > 0) {
                bestIndexes[bestCount++] = p;
            }
        }
        fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
        roll = fn_8017E900() % 100;
        if (best != 0 && best + arg6 * 100 / 255 > roll) {
            for (k = 0; k < count; k++) {
                if (battlers[k] != NULL) {
                    battlers[k]->_84C = 21;
                }
            }
            return TRUE;
        }
    }
    return FALSE;
}

// TODO A move that traps the target, with one that weakens it over time or hinders it
u32 fn_801938AC(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    u8 pairCount = 0;
    s16 chance;
    u8 i;
    u8 j;
    s16 best;
    s16 score;
    u8 bestCount;
    u8 k;
    u8 roll;
    for (k = 0; k < 64; k++) {
        fn_80182A74(&pairs[k]);
    }
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    u16 trappingMoves[8] = {MOVE_BIND,
                            MOVE_WRAP,
                            MOVE_FIRE_SPIN,
                            MOVE_CLAMP,
                            MOVE_WHIRLPOOL,
                            MOVE_SAND_TOMB,
                            MOVE_MAGMA_STORM,
                            MOVE_MEAN_LOOK};
    u16 hinderingMoves[7] =
        {MOVE_TOXIC, MOVE_LEECH_SEED, MOVE_ATTRACT, MOVE_YAWN, MOVE_TEETER_DANCE, MOVE_SWAGGER, MOVE_CONFUSE_RAY};
    for (i = 0; i < 8; i++) {
        for (k = 0; k < 7; k++) {
            fn_80184108(trainer, pairs, &pairCount, 1, trappingMoves[i], 1, hinderingMoves[k]);
        }
    }
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    best = 0;
    for (i = 0; i < pairCount; i++) {
        score = fn_801864F8(&pairs[i], chance, trainer, battlers, opponents, -1);
        for (j = 0; j < lbl_8063F266._0; j++) {
            if (pairs[i].moves[j] == MOVE_TOXIC && fn_8017EBC8(pairs[i].targets[j]) != 0) {
                score = 0;
            }
            if ((pairs[i].moves[j] == MOVE_SWAGGER || pairs[i].moves[j] == MOVE_CONFUSE_RAY) &&
                pairs[i].targets[j] != pairs[i].targets[fn_80187F34(j)] && pairs[i]._16[j] != 2) {
                fn_80187F34(j);
            }
        }
        if (best < score) {
            bestIndexes[0] = i;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = i;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (k = 0; k < count; k++) {
            if (battlers[k] != NULL) {
                battlers[k]->_84C = 0;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// TODO Surf, while a member that has Water Absorb or Dry Skin takes the place of the other battler
u32 fn_80193C20(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    Unk8017CE00 *members[6];
    u8 pairCount = 0;
    s16 chance;
    u16 memberCount;
    u8 i;
    u8 j;
    s16 best;
    u8 k;
    s16 score;
    u8 bestCount;
    s8 other;
    u32 hasMagnetPull;
    u32 hasArenaTrap;
    u8 m;
    BOOL found = FALSE;
    u8 n;
    u8 roll;
    s32 position;
    for (m = 0; m < 64; m++) {
        fn_80182A74(&pairs[m]);
    }
    memberCount = fn_801C121C(trainer, members);
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    for (k = 0; k < memberCount; k++) {
        if (fn_8017FB0C(trainer, members[k], ABILITY_WATER_ABSORB) == TRUE ||
            fn_8017FB0C(trainer, members[k], ABILITY_DRY_SKIN) == TRUE) {
            found = TRUE;
            break;
        }
    }
    if (!found) {
        return FALSE;
    }
    for (n = 0; n < opponentCount; n++) {
        if (opponents[n] != NULL && fn_80182848(trainer, opponents[n], ABILITY_SHADOW_TAG) >= 1) {
            return FALSE;
        }
    }
    hasMagnetPull = FALSE;
    for (n = 0; n < opponentCount; n++) {
        if (opponents[n] != NULL && fn_80182848(trainer, opponents[n], ABILITY_MAGNET_PULL) >= 1) {
            hasMagnetPull = TRUE;
            break;
        }
    }
    hasArenaTrap = FALSE;
    for (n = 0; n < opponentCount; n++) {
        if (opponents[n] != NULL && fn_80182848(trainer, opponents[n], ABILITY_ARENA_TRAP) >= 1) {
            hasArenaTrap = TRUE;
            break;
        }
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_SURF, 0, 0);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    best = 0;
    for (i = 0; i < pairCount; i++) {
        score = fn_801864F8(&pairs[i], chance, trainer, battlers, opponents, -1);
        for (j = 0; j < lbl_8063F266._0; j++) {
            if (pairs[i].moves[j] == MOVE_SURF) {
                other = fn_80187F34(j);
                if (fn_80182848(trainer, pairs[i].battlers[fn_80187F34(j)], ABILITY_WATER_ABSORB) == 2) {
                    score = 0;
                }
                if (fn_80182848(trainer, pairs[i].battlers[fn_80187F34(j)], ABILITY_DRY_SKIN) == 2) {
                    score = 0;
                }
                if (hasMagnetPull == TRUE &&
                    fn_801807FC(trainer, pairs[i].battlers[fn_80187F34(j)], TYPE_STEEL) == TRUE) {
                    score = 0;
                }
                if (hasArenaTrap == TRUE &&
                    fn_801807FC(trainer, pairs[i].battlers[fn_80187F34(j)], TYPE_FLYING) == FALSE &&
                    fn_80182848(trainer, pairs[i].battlers[fn_80187F34(j)], ABILITY_LEVITATE) != 2) {
                    score = 0;
                }
            }
        }
        if (best < score) {
            bestIndexes[0] = i;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = i;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (m = 0; m < memberCount; m++) {
            if (fn_8017FB0C(trainer, members[m], ABILITY_WATER_ABSORB) == FALSE &&
                fn_8017FB0C(trainer, members[m], ABILITY_DRY_SKIN) == FALSE) {
                continue;
            }
            position = fn_8018BF18(members[m]);
            if (position < 0) {
                continue;
            }
            if (fn_801BFFB4(lbl_8063F248, arg5->battlers[other], NULL) != 0) {
                return FALSE;
            }
            fn_801C3B64(arg5->battlers[other], members[m]);
            for (j = 0; j < count; j++) {
                if (battlers[j] != NULL) {
                    battlers[j]->_84C = 0;
                }
            }
            return TRUE;
        }
    }
    return FALSE;
}

// TODO Discharge, while a member that is immune to Electric moves takes the place of the other battler
u32 fn_80194164(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    Unk8017CE00 *members[6];
    u8 pairCount = 0;
    s16 chance;
    u16 memberCount;
    u8 i;
    u8 j;
    s16 best;
    u8 k;
    s16 score;
    u8 bestCount;
    s8 other;
    u32 hasMagnetPull;
    u32 hasArenaTrap;
    u8 m;
    BOOL found = FALSE;
    u8 n;
    u8 roll;
    s32 position;
    for (m = 0; m < 64; m++) {
        fn_80182A74(&pairs[m]);
    }
    memberCount = fn_801C121C(trainer, members);
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    for (k = 0; k < memberCount; k++) {
        if (fn_8017FB0C(trainer, members[k], ABILITY_MOTOR_DRIVE) == TRUE ||
            fn_8017FB0C(trainer, members[k], ABILITY_VOLT_ABSORB) == TRUE ||
            fn_8017FC1C(trainer, members[k], TYPE_GROUND)) {
            found = TRUE;
            break;
        }
    }
    if (!found) {
        return FALSE;
    }
    for (n = 0; n < opponentCount; n++) {
        if (opponents[n] != NULL && fn_80182848(trainer, opponents[n], ABILITY_SHADOW_TAG) >= 1) {
            return FALSE;
        }
    }
    hasMagnetPull = FALSE;
    for (n = 0; n < opponentCount; n++) {
        if (opponents[n] != NULL && fn_80182848(trainer, opponents[n], ABILITY_MAGNET_PULL) >= 1) {
            hasMagnetPull = TRUE;
            break;
        }
    }
    hasArenaTrap = FALSE;
    for (n = 0; n < opponentCount; n++) {
        if (opponents[n] != NULL && fn_80182848(trainer, opponents[n], ABILITY_ARENA_TRAP) >= 1) {
            hasArenaTrap = TRUE;
            break;
        }
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_DISCHARGE, 0, 0);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    best = 0;
    for (i = 0; i < pairCount; i++) {
        score = fn_801864F8(&pairs[i], chance, trainer, battlers, opponents, -1);
        for (j = 0; j < lbl_8063F266._0; j++) {
            if (pairs[i].moves[j] == MOVE_DISCHARGE) {
                other = fn_80187F34(j);
                if (fn_80182848(trainer, pairs[i].battlers[fn_80187F34(j)], ABILITY_MOTOR_DRIVE) == 2) {
                    score = 0;
                }
                if (fn_80182848(trainer, pairs[i].battlers[fn_80187F34(j)], ABILITY_VOLT_ABSORB) == 2) {
                    score = 0;
                }
                if (fn_801807FC(trainer, pairs[i].battlers[fn_80187F34(j)], TYPE_GROUND) == TRUE) {
                    score = 0;
                }
                if (hasMagnetPull == TRUE &&
                    fn_801807FC(trainer, pairs[i].battlers[fn_80187F34(j)], TYPE_STEEL) == TRUE) {
                    score = 0;
                }
                if (hasArenaTrap == TRUE &&
                    fn_801807FC(trainer, pairs[i].battlers[fn_80187F34(j)], TYPE_FLYING) == FALSE &&
                    fn_80182848(trainer, pairs[i].battlers[fn_80187F34(j)], ABILITY_LEVITATE) != 2) {
                    score = 0;
                }
            }
        }
        if (best < score) {
            bestIndexes[0] = i;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = i;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (m = 0; m < memberCount; m++) {
            if (fn_8017FB0C(trainer, members[m], ABILITY_MOTOR_DRIVE) == FALSE &&
                fn_8017FB0C(trainer, members[m], ABILITY_VOLT_ABSORB) == FALSE &&
                fn_8017FC1C(trainer, members[m], TYPE_GROUND) == FALSE) {
                continue;
            }
            position = fn_8018BF18(members[m]);
            if (position < 0) {
                continue;
            }
            if (fn_801BFFB4(lbl_8063F248, arg5->battlers[other], NULL) != 0) {
                return FALSE;
            }
            fn_801C3B64(arg5->battlers[other], members[m]);
            for (j = 0; j < count; j++) {
                if (battlers[j] != NULL) {
                    battlers[j]->_84C = 0;
                }
            }
            return TRUE;
        }
    }
    return FALSE;
}

// TODO Lava Plume, while a member that has Flash Fire takes the place of the other battler
u32 fn_80194704(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    Unk8017CE00 *members[6];
    u8 pairCount = 0;
    s16 chance;
    u16 memberCount;
    u8 i;
    u8 j;
    s16 best;
    u8 k;
    s16 score;
    u8 bestCount;
    s8 other;
    u32 hasMagnetPull;
    u32 hasArenaTrap;
    u8 m;
    BOOL found = FALSE;
    u8 n;
    u8 roll;
    s32 position;
    for (m = 0; m < 64; m++) {
        fn_80182A74(&pairs[m]);
    }
    memberCount = fn_801C121C(trainer, members);
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    for (k = 0; k < memberCount; k++) {
        if (fn_8017FB0C(trainer, members[k], ABILITY_FLASH_FIRE) == TRUE) {
            found = TRUE;
            break;
        }
    }
    if (!found) {
        return FALSE;
    }
    for (n = 0; n < opponentCount; n++) {
        if (opponents[n] != NULL && fn_80182848(trainer, opponents[n], ABILITY_SHADOW_TAG) >= 1) {
            return FALSE;
        }
    }
    hasMagnetPull = FALSE;
    for (n = 0; n < opponentCount; n++) {
        if (opponents[n] != NULL && fn_80182848(trainer, opponents[n], ABILITY_MAGNET_PULL) >= 1) {
            hasMagnetPull = TRUE;
            break;
        }
    }
    hasArenaTrap = FALSE;
    for (n = 0; n < opponentCount; n++) {
        if (opponents[n] != NULL && fn_80182848(trainer, opponents[n], ABILITY_ARENA_TRAP) >= 1) {
            hasArenaTrap = TRUE;
            break;
        }
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_LAVA_PLUME, 0, 0);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    best = 0;
    for (i = 0; i < pairCount; i++) {
        score = fn_801864F8(&pairs[i], chance, trainer, battlers, opponents, -1);
        for (j = 0; j < lbl_8063F266._0; j++) {
            if (pairs[i].moves[j] == MOVE_LAVA_PLUME) {
                other = fn_80187F34(j);
                if (fn_80182848(trainer, pairs[i].battlers[fn_80187F34(j)], ABILITY_FLASH_FIRE) == 2) {
                    score = 0;
                }
                if (hasMagnetPull == TRUE &&
                    fn_801807FC(trainer, pairs[i].battlers[fn_80187F34(j)], TYPE_STEEL) == TRUE) {
                    score = 0;
                }
                if (hasArenaTrap == TRUE &&
                    fn_801807FC(trainer, pairs[i].battlers[fn_80187F34(j)], TYPE_FLYING) == FALSE &&
                    fn_80182848(trainer, pairs[i].battlers[fn_80187F34(j)], ABILITY_LEVITATE) != 2) {
                    score = 0;
                }
            }
        }
        if (best < score) {
            bestIndexes[0] = i;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = i;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (m = 0; m < memberCount; m++) {
            if (fn_8017FB0C(trainer, members[m], ABILITY_FLASH_FIRE) == FALSE) {
                continue;
            }
            position = fn_8018BF18(members[m]);
            if (position < 0) {
                continue;
            }
            if (fn_801BFFB4(lbl_8063F248, arg5->battlers[other], NULL) != 0) {
                return FALSE;
            }
            fn_801C3B64(arg5->battlers[other], members[m]);
            for (j = 0; j < count; j++) {
                if (battlers[j] != NULL) {
                    battlers[j]->_84C = 0;
                }
            }
            return TRUE;
        }
    }
    return FALSE;
}

// TODO Skill Swap, while a member that has Snow Cloak or Ice Body takes the place of the other battler
u32 fn_80194BE8(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    Unk8017CE00 *members[6];
    u8 pairCount = 0;
    s16 chance;
    u16 memberCount;
    u8 i;
    u8 j;
    s16 best;
    u8 k;
    s16 score;
    u8 bestCount;
    s8 other;
    u32 hasMagnetPull;
    u32 hasArenaTrap;
    u8 m;
    BOOL found = FALSE;
    u8 n;
    u8 roll;
    s32 position;
    for (m = 0; m < 64; m++) {
        fn_80182A74(&pairs[m]);
    }
    memberCount = fn_801C121C(trainer, members);
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    for (k = 0; k < memberCount; k++) {
        if (fn_8017FB0C(trainer, members[k], ABILITY_SNOW_CLOAK) == TRUE ||
            fn_8017FB0C(trainer, members[k], ABILITY_ICE_BODY) == TRUE) {
            found = TRUE;
            break;
        }
    }
    if (!found) {
        return FALSE;
    }
    for (n = 0; n < opponentCount; n++) {
        if (opponents[n] != NULL && fn_80182848(trainer, opponents[n], ABILITY_SHADOW_TAG) >= 1) {
            return FALSE;
        }
    }
    hasMagnetPull = FALSE;
    for (n = 0; n < opponentCount; n++) {
        if (opponents[n] != NULL && fn_80182848(trainer, opponents[n], ABILITY_MAGNET_PULL) >= 1) {
            hasMagnetPull = TRUE;
            break;
        }
    }
    hasArenaTrap = FALSE;
    for (n = 0; n < opponentCount; n++) {
        if (opponents[n] != NULL && fn_80182848(trainer, opponents[n], ABILITY_ARENA_TRAP) >= 1) {
            hasArenaTrap = TRUE;
            break;
        }
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_SKILL_SWAP, 0, 0);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    best = 0;
    for (i = 0; i < pairCount; i++) {
        score = fn_801864F8(&pairs[i], chance, trainer, battlers, opponents, -1);
        for (j = 0; j < lbl_8063F266._0; j++) {
            if (pairs[i].moves[j] == MOVE_SKILL_SWAP) {
                other = fn_80187F34(j);
                if (fn_80182848(trainer, pairs[i].battlers[fn_80187F34(j)], ABILITY_SNOW_CLOAK) == 2) {
                    score = 0;
                }
                if (fn_80182848(trainer, pairs[i].battlers[fn_80187F34(j)], ABILITY_ICE_BODY) == 2) {
                    score = 0;
                }
                if (hasMagnetPull == TRUE &&
                    fn_801807FC(trainer, pairs[i].battlers[fn_80187F34(j)], TYPE_STEEL) == TRUE) {
                    score = 0;
                }
                if (hasArenaTrap == TRUE &&
                    fn_801807FC(trainer, pairs[i].battlers[fn_80187F34(j)], TYPE_FLYING) == FALSE &&
                    fn_80182848(trainer, pairs[i].battlers[fn_80187F34(j)], ABILITY_LEVITATE) != 2) {
                    score = 0;
                }
            }
        }
        if (best < score) {
            bestIndexes[0] = i;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = i;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (m = 0; m < memberCount; m++) {
            if (fn_8017FB0C(trainer, members[m], ABILITY_SNOW_CLOAK) == FALSE &&
                fn_8017FB0C(trainer, members[m], ABILITY_ICE_BODY) == FALSE) {
                continue;
            }
            position = fn_8018BF18(members[m]);
            if (position < 0) {
                continue;
            }
            if (fn_801BFFB4(lbl_8063F248, arg5->battlers[other], NULL) != 0) {
                return FALSE;
            }
            fn_801C3B64(arg5->battlers[other], members[m]);
            for (j = 0; j < count; j++) {
                if (battlers[j] != NULL) {
                    battlers[j]->_84C = 0;
                }
            }
            return TRUE;
        }
    }
    return FALSE;
}

// TODO Surf, Discharge or Lava Plume with Protect
u32 fn_8019512C(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    u8 pairCount = 0;
    u8 j;
    s16 best;
    s16 score;
    u8 bestCount;
    s16 chance;
    u8 i;
    u8 k;
    u8 roll;
    for (i = 0; i < 64; i++) {
        fn_80182A74(&pairs[i]);
    }
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_SURF, 1, MOVE_PROTECT);
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_DISCHARGE, 1, MOVE_PROTECT);
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_LAVA_PLUME, 1, MOVE_PROTECT);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    best = 0;
    for (i = 0; i < pairCount; i++) {
        score = fn_801864F8(&pairs[i], chance, trainer, battlers, opponents, -1);
        if (pairs[i]._24[0] == 3) {
            score += 150;
        }
        if (pairs[i]._24[1] == 3) {
            score += 150;
        }
        for (j = 0; j < lbl_8063F266._0; j++) {
            if (pairs[i].moves[j] == MOVE_PROTECT && fn_8018A8D8(pairs[i].battlers[j]) == MOVE_PROTECT) {
                score = 0;
            }
            if (pairs[i].moves[j] == MOVE_SURF &&
                fn_80182848(trainer, pairs[i].battlers[fn_80187F34(j)], ABILITY_WATER_ABSORB) == 2) {
                score = 0;
            }
            if (pairs[i].moves[j] == MOVE_DISCHARGE &&
                (fn_80182848(trainer, pairs[i].battlers[fn_80187F34(j)], ABILITY_VOLT_ABSORB) == 2 ||
                 fn_80182848(trainer, pairs[i].battlers[fn_80187F34(j)], ABILITY_MOTOR_DRIVE) == 2 ||
                 fn_801807FC(trainer, pairs[i].battlers[fn_80187F34(j)], TYPE_GROUND) == TRUE)) {
                score = 0;
            }
            if (pairs[i].moves[j] == MOVE_LAVA_PLUME &&
                fn_80182848(trainer, pairs[i].battlers[fn_80187F34(j)], ABILITY_FLASH_FIRE) == 2) {
                score = 0;
            }
            if (pairs[i].moves[j] == MOVE_SURF) {
                for (k = 0; k < opponentCount; k++) {
                    if (fn_801807FC(trainer, opponents[k], TYPE_FIRE) == TRUE ||
                        fn_801807FC(trainer, opponents[k], TYPE_GROUND) == TRUE ||
                        fn_801807FC(trainer, opponents[k], TYPE_ROCK) == TRUE) {
                        score += 60;
                    }
                    if (fn_80182848(trainer, opponents[k], ABILITY_WATER_ABSORB) == 2) {
                        score -= 200;
                    }
                    if (fn_80182848(trainer, opponents[k], ABILITY_DRY_SKIN) == 2) {
                        score -= 200;
                    }
                    if (fn_801807FC(trainer, pairs[i].battlers[fn_80187F34(j)], TYPE_WATER) == TRUE ||
                        fn_801807FC(trainer, pairs[i].battlers[fn_80187F34(j)], TYPE_GRASS) == TRUE ||
                        fn_801807FC(trainer, pairs[i].battlers[fn_80187F34(j)], TYPE_DRAGON) == TRUE) {
                        score -= 60;
                    }
                }
            }
            if (pairs[i].moves[j] == MOVE_LAVA_PLUME) {
                for (k = 0; k < opponentCount; k++) {
                    if (fn_80182848(trainer, opponents[k], ABILITY_DRY_SKIN) == 2) {
                        score += 10;
                    }
                    if (fn_801807FC(trainer, opponents[k], TYPE_GRASS) == TRUE ||
                        fn_801807FC(trainer, opponents[k], TYPE_BUG) == TRUE ||
                        fn_801807FC(trainer, opponents[k], TYPE_ICE) == TRUE ||
                        fn_801807FC(trainer, opponents[k], TYPE_STEEL) == TRUE) {
                        score += 60;
                    }
                    if (fn_80182848(trainer, opponents[k], ABILITY_FLASH_FIRE) == 2) {
                        score -= 200;
                    }
                    if (fn_801807FC(trainer, pairs[i].battlers[fn_80187F34(j)], TYPE_FIRE) == TRUE ||
                        fn_801807FC(trainer, pairs[i].battlers[fn_80187F34(j)], TYPE_WATER) == TRUE ||
                        fn_801807FC(trainer, pairs[i].battlers[fn_80187F34(j)], TYPE_DRAGON) == TRUE ||
                        fn_801807FC(trainer, pairs[i].battlers[fn_80187F34(j)], TYPE_ROCK) == TRUE) {
                        score -= 60;
                    }
                }
            }
            if (pairs[i].moves[j] == MOVE_DISCHARGE) {
                for (k = 0; k < opponentCount; k++) {
                    if (fn_801807FC(trainer, opponents[k], TYPE_FLYING) == TRUE ||
                        fn_801807FC(trainer, opponents[k], TYPE_WATER) == TRUE) {
                        score += 60;
                    }
                    if (fn_80182848(trainer, opponents[k], ABILITY_MOTOR_DRIVE) == 2) {
                        score -= 200;
                    }
                    if (fn_80182848(trainer, opponents[k], ABILITY_VOLT_ABSORB) == 2) {
                        score -= 200;
                    }
                    if (fn_801807FC(trainer, pairs[i].battlers[fn_80187F34(j)], TYPE_GROUND) == TRUE) {
                        score -= 200;
                    }
                    if (fn_801807FC(trainer, pairs[i].battlers[fn_80187F34(j)], TYPE_GRASS) == TRUE ||
                        fn_801807FC(trainer, pairs[i].battlers[fn_80187F34(j)], TYPE_ELECTRIC) == TRUE ||
                        fn_801807FC(trainer, pairs[i].battlers[fn_80187F34(j)], TYPE_DRAGON) == TRUE) {
                        score -= 60;
                    }
                }
            }
        }
        if (best < score) {
            bestIndexes[0] = i;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = i;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (k = 0; k < count; k++) {
            if (battlers[k] != NULL) {
                battlers[k]->_84C = 0;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// TODO Earthquake with Magnet Rise
u32 fn_8019591C(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    u8 pairCount = 0;
    s16 chance;
    u8 i;
    u8 j;
    s16 best;
    s16 score;
    u8 bestCount;
    u8 k;
    u8 roll;
    u8 magnetRiseTurns;
    for (k = 0; k < 64; k++) {
        fn_80182A74(&pairs[k]);
    }
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_EARTHQUAKE, 1, MOVE_MAGNET_RISE);
    fn_8018563C(trainer, pairs, &pairCount, MOVE_MAGNET_RISE, 1);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    best = 0;
    for (i = 0; i < pairCount; i++) {
        score = fn_801864F8(&pairs[i], chance, trainer, battlers, opponents, -1);
        for (j = 0; j < lbl_8063F266._0; j++) {
            if (pairs[i].moves[j] == MOVE_MAGNET_RISE) {
                magnetRiseTurns =
                    pairs[i].battlers[j] == NULL ? 0 : pairs[i].battlers[j]->moveEffectsData->magnetRiseTurns;
                if (magnetRiseTurns != 0) {
                    score = 0;
                }
                if (fn_801807FC(trainer, pairs[i].battlers[j], TYPE_FLYING) == TRUE) {
                    score = 0;
                }
                if (fn_80182848(trainer, pairs[i].battlers[j], ABILITY_LEVITATE) == 2) {
                    score = 0;
                }
            }
        }
        if (best < score) {
            bestIndexes[0] = i;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = i;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (k = 0; k < count; k++) {
            if (battlers[k] != NULL) {
                battlers[k]->_84C = 0;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// TODO Focus Energy, then Psych Up
u32 fn_80195BE8(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    u8 pairCount = 0;
    s16 chance;
    u8 i;
    u8 j;
    u8 m;
    s16 best;
    s16 score;
    u8 bestCount;
    u8 k;
    u8 roll;
    for (k = 0; k < 64; k++) {
        fn_80182A74(&pairs[k]);
    }
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_FOCUS_ENERGY, 1, MOVE_PSYCH_UP);
    fn_8018563C(trainer, pairs, &pairCount, MOVE_FOCUS_ENERGY, 1);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    best = 0;
    for (i = 0; i < pairCount; i++) {
        for (m = 0; m < lbl_8063F266._0; m++) {
            if (pairs[i].moves[m] == MOVE_PSYCH_UP) {
                pairs[i].targets[m] = pairs[i].battlers[fn_80187F34(m)];
            }
        }
        score = fn_801864F8(&pairs[i], chance, trainer, battlers, opponents, -1);
        for (j = 0; j < lbl_8063F266._0; j++) {
            if (pairs[i].moves[j] == MOVE_PSYCH_UP) {
                Unk801C67D8 canUse = fn_801C67D8(pairs[i].moves[j]);
                if (canUse(trainer, pairs[i].battlers[j], pairs[i].moves[j], pairs[i].targets[j]) == FALSE) {
                    score = 0;
                }
            }
        }
        if (best < score) {
            bestIndexes[0] = i;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = i;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (i = 0; i < count; i++) {
            if (battlers[i] != NULL) {
                battlers[i]->_84C = 0;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// TODO A move that puts to sleep, then Nightmare
u32 fn_80195ED0(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    u8 pairCount = 0;
    s16 chance;
    u8 i;
    u8 j;
    u8 m;
    s16 best;
    s16 score;
    u8 bestCount = 0;
    u8 awakeCount;
    u8 k;
    u8 roll;
    for (k = 0; k < 64; k++) {
        fn_80182A74(&pairs[k]);
    }
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    awakeCount = 0;
    for (k = 0; k < opponentCount; k++) {
        if (opponents[k] != NULL && !(fn_8017EBC8(opponents[k]) & MON_CONDITION_SLEEP)) {
            awakeCount++;
        }
    }
    if (awakeCount == 0) {
        return FALSE;
    }
    for (m = 0; m < ARRAY_LENGTH(lbl_80421798); m++) {
        fn_80184108(trainer, pairs, &pairCount, 1, lbl_80421798[m], 1, MOVE_NIGHTMARE);
        fn_8018563C(trainer, pairs, &pairCount, lbl_80421798[m], 1);
    }
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    best = 0;
    for (i = 0; i < pairCount; i++) {
        score = fn_801864F8(&pairs[i], chance, trainer, battlers, opponents, -1);
        for (j = 0; j < lbl_8063F266._0; j++) {
            if (pairs[i].targets[j] != pairs[i].targets[fn_80187F34(j)] && pairs[i]._16[j] != 2 &&
                pairs[i]._16[fn_80187F34(j)] != 2) {
                score = 0;
            }
        }
        if (best < score) {
            bestIndexes[0] = i;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = i;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (i = 0; i < count; i++) {
            if (battlers[i] != NULL) {
                battlers[i]->_84C = 0;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// TODO Spite twice on the same target
u32 fn_801961EC(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    u8 pairCount = 0;
    s16 chance;
    u8 i;
    u8 j;
    s16 best;
    s16 score;
    u8 bestCount = 0;
    u8 k;
    u8 roll;
    for (k = 0; k < 64; k++) {
        fn_80182A74(&pairs[k]);
    }
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    for (k = 0; k < 6; k++) {
        fn_80184108(trainer, pairs, &pairCount, 1, MOVE_SPITE, 1, MOVE_SPITE);
    }
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    best = 0;
    for (i = 0; i < pairCount; i++) {
        score = fn_801864F8(&pairs[i], chance, trainer, battlers, opponents, -1);
        for (j = 0; j < lbl_8063F266._0; j++) {
            if (pairs[i].targets[j] != pairs[i].targets[fn_80187F34(j)]) {
                score = 0;
            }
        }
        if (best < score) {
            bestIndexes[0] = i;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = i;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (i = 0; i < count; i++) {
            if (battlers[i] != NULL) {
                battlers[i]->_84C = 0;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// TODO Protect, then Psych Up
u32 fn_80196468(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    u8 pairCount = 0;
    s16 chance;
    u8 i;
    u8 j;
    u8 m;
    s16 best;
    s16 score;
    u8 bestCount;
    u8 k;
    u8 roll;
    for (k = 0; k < 64; k++) {
        fn_80182A74(&pairs[k]);
    }
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_PROTECT, 1, MOVE_PSYCH_UP);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    best = 0;
    for (i = 0; i < pairCount; i++) {
        for (m = 0; m < lbl_8063F266._0; m++) {
            if (pairs[i].moves[m] == MOVE_PSYCH_UP) {
                pairs[i].targets[m] = pairs[i].battlers[fn_80187F34(m)];
            }
        }
        score = fn_801864F8(&pairs[i], chance, trainer, battlers, opponents, -1);
        for (j = 0; j < lbl_8063F266._0; j++) {
            if (pairs[i].moves[j] == MOVE_PSYCH_UP) {
                Unk801C67D8 canUse = fn_801C67D8(pairs[i].moves[j]);
                if (canUse(trainer, pairs[i].battlers[j], pairs[i].moves[j], pairs[i].targets[j]) == FALSE) {
                    score = 0;
                }
                if (fn_801818F8(trainer, pairs[i].battlers[j]) == TRUE) {
                    score = 0;
                }
            }
            if (pairs[i].moves[j] == MOVE_PROTECT) {
                if (fn_8018A8D8(pairs[i].battlers[j]) == MOVE_PROTECT) {
                    score = 0;
                }
                if (fn_801818F8(trainer, pairs[i].battlers[j]) == FALSE) {
                    score = 0;
                }
            }
        }
        if (best < score) {
            bestIndexes[0] = i;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = i;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (i = 0; i < count; i++) {
            if (battlers[i] != NULL) {
                battlers[i]->_84C = 0;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// TODO Protect, then Trick Room
u32 fn_80196790(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    u8 pairCount = 0;
    s16 chance;
    u8 i;
    u8 j;
    s16 best;
    s16 score;
    u8 bestCount;
    u8 k;
    u8 roll;
    for (k = 0; k < 64; k++) {
        fn_80182A74(&pairs[k]);
    }
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    if (fn_8018E388(lbl_8063F248) & FIELD_CONDITION_TRICK_ROOM) {
        return FALSE;
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_PROTECT, 1, MOVE_TRICK_ROOM);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    best = 0;
    for (i = 0; i < pairCount; i++) {
        score = fn_801864F8(&pairs[i], chance, trainer, battlers, opponents, -1);
        for (j = 0; j < lbl_8063F266._0; j++) {
            if (pairs[i].moves[j] == MOVE_PROTECT && fn_8018A8D8(pairs[i].battlers[j]) == MOVE_PROTECT) {
                score = 0;
            }
        }
        if (best < score) {
            bestIndexes[0] = i;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = i;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (i = 0; i < count; i++) {
            if (battlers[i] != NULL) {
                battlers[i]->_84C = 0;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// TODO Swagger on the partner, then Safeguard
u32 fn_80196A10(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    u8 pairCount = 0;
    s16 chance;
    u8 i;
    u8 j;
    u8 m;
    s16 best;
    s16 score;
    u8 bestCount;
    Unk8017CDD8 *side;
    u8 k;
    u8 roll;
    for (k = 0; k < 64; k++) {
        fn_80182A74(&pairs[k]);
    }
    side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OWN_SIDE, trainer);
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    if (fn_801C0A4C(side, SIDE_CONDITION_SAFEGUARD) == TRUE) {
        return FALSE;
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_SWAGGER, 1, MOVE_SAFEGUARD);
    fn_8018563C(trainer, pairs, &pairCount, MOVE_SAFEGUARD, 1);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    best = 0;
    for (i = 0; i < pairCount; i++) {
        for (m = 0; m < lbl_8063F266._0; m++) {
            if (pairs[i].moves[m] == MOVE_SWAGGER) {
                pairs[i].targets[m] = pairs[i].battlers[fn_80187F34(m)];
            }
        }
        score = fn_801864F8(&pairs[i], chance, trainer, battlers, opponents, -1);
        for (j = 0; j < lbl_8063F266._0; j++) {
            if (pairs[i].moves[j] == MOVE_SWAGGER) {
                Unk801C67D8 canUse = fn_801C67D8(pairs[i].moves[j]);
                if (canUse(trainer, pairs[i].battlers[j], pairs[i].moves[j], pairs[i].targets[j]) == FALSE) {
                    score = 0;
                }
            }
        }
        if (best < score) {
            bestIndexes[0] = i;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = i;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (i = 0; i < count; i++) {
            if (battlers[i] != NULL) {
                battlers[i]->_84C = 0;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// TODO Psych Up on the partner, with any move
u32 fn_80196D1C(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    u8 pairCount = 0;
    s16 chance;
    u8 i;
    u8 j;
    u8 m;
    s16 best;
    s16 score;
    u8 bestCount;
    u8 k;
    u8 roll;
    for (k = 0; k < 64; k++) {
        fn_80182A74(&pairs[k]);
    }
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_PSYCH_UP, 0, 0);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    best = 0;
    for (i = 0; i < pairCount; i++) {
        for (m = 0; m < lbl_8063F266._0; m++) {
            if (pairs[i].moves[m] == MOVE_PSYCH_UP) {
                pairs[i].targets[m] = pairs[i].battlers[fn_80187F34(m)];
            }
        }
        score = fn_801864F8(&pairs[i], chance, trainer, battlers, opponents, -1);
        for (j = 0; j < lbl_8063F266._0; j++) {
            if (pairs[i].moves[j] == MOVE_PSYCH_UP) {
                Unk801C67D8 canUse = fn_801C67D8(pairs[i].moves[j]);
                if (canUse(trainer, pairs[i].battlers[j], pairs[i].moves[j], pairs[i].targets[j]) == FALSE) {
                    score = 0;
                }
                if (fn_80181944(trainer, pairs[i].battlers[j]) == FALSE) {
                    score = 0;
                }
                if (fn_801818F8(trainer, pairs[i].battlers[fn_80187F34(j)]) == FALSE) {
                    score = 0;
                }
            }
        }
        if (best < score) {
            bestIndexes[0] = i;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = i;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (i = 0; i < count; i++) {
            if (battlers[i] != NULL) {
                battlers[i]->_84C = 0;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// TODO Trick or Switcheroo, then Fling. The pairs never have Facade, so nothing sets a score to 0
u32 fn_8019702C(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    u8 pairCount = 0;
    s16 chance;
    u8 i;
    u8 j;
    u8 m;
    s16 best;
    s16 score;
    u8 bestCount;
    u8 k;
    u8 roll;
    for (k = 0; k < 64; k++) {
        fn_80182A74(&pairs[k]);
    }
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_TRICK, 1, MOVE_FLING);
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_SWITCHEROO, 1, MOVE_FLING);
    fn_8018563C(trainer, pairs, &pairCount, MOVE_TRICK, 1);
    fn_8018563C(trainer, pairs, &pairCount, MOVE_SWITCHEROO, 1);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    best = 0;
    for (i = 0; i < pairCount; i++) {
        for (m = 0; m < lbl_8063F266._0; m++) {
            if (pairs[i].moves[m] == MOVE_FLING) {
                pairs[i].targets[fn_80187F34(m)] = pairs[i].battlers[m];
            }
        }
        score = fn_801864F8(&pairs[i], chance, trainer, battlers, opponents, -1);
        for (j = 0; j < lbl_8063F266._0; j++) {
            if (pairs[i].moves[j] == MOVE_FACADE) {
                Unk801C67D8 canUse = fn_801C67D8(pairs[i].moves[fn_80187F34(j)]);
                if (canUse(trainer,
                           pairs[i].battlers[fn_80187F34(j)],
                           pairs[i].moves[fn_80187F34(j)],
                           pairs[i].targets[fn_80187F34(j)]) == FALSE) {
                    score = 0;
                }
                if (fn_80182848(trainer, pairs[i].battlers[fn_80187F34(j)], ABILITY_KLUTZ) != 2) {
                    score = 0;
                }
                if (fn_801804B8(trainer, pairs[i].battlers[fn_80187F34(j)]) != HOLD_EFFECT_SPEED_DOWN_GROUNDED) {
                    score = 0;
                }
            }
        }
        if (best < score) {
            bestIndexes[0] = i;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = i;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (i = 0; i < count; i++) {
            if (battlers[i] != NULL) {
                battlers[i]->_84C = 0;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// TODO Skill Swap on a partner that has Slow Start, with any move
u32 fn_801973F4(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    u8 pairCount = 0;
    s16 chance;
    u8 i;
    u8 j;
    u8 m;
    s16 best;
    s16 score;
    u8 bestCount;
    u8 k;
    u8 roll;
    for (k = 0; k < 64; k++) {
        fn_80182A74(&pairs[k]);
    }
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_SKILL_SWAP, 0, 0);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    best = 0;
    for (i = 0; i < pairCount; i++) {
        for (m = 0; m < lbl_8063F266._0; m++) {
            if (pairs[i].moves[m] == MOVE_SKILL_SWAP) {
                pairs[i].targets[m] = pairs[i].battlers[fn_80187F34(m)];
            }
        }
        score = fn_801864F8(&pairs[i], chance, trainer, battlers, opponents, -1);
        for (j = 0; j < lbl_8063F266._0; j++) {
            if (pairs[i].moves[j] == MOVE_SKILL_SWAP) {
                Unk801C67D8 canUse = fn_801C67D8(pairs[i].moves[j]);
                if (canUse(trainer, pairs[i].battlers[j], pairs[i].moves[j], pairs[i].targets[j]) == FALSE) {
                    score = 0;
                }
                if (fn_80182848(trainer, pairs[i].battlers[j], ABILITY_SLOW_START) == 2) {
                    score = 0;
                }
                if (fn_80182848(trainer, pairs[i].battlers[fn_80187F34(j)], ABILITY_SLOW_START) != 2) {
                    score = 0;
                }
            }
        }
        if (best < score) {
            bestIndexes[0] = i;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = i;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (i = 0; i < count; i++) {
            if (battlers[i] != NULL) {
                battlers[i]->_84C = 0;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// TODO Skill Swap on the partner, then Sandstorm or Hail
u32 fn_80197714(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    u8 pairCount = 0;
    s16 chance;
    u8 i;
    u8 j;
    u8 m;
    s16 best;
    s16 score;
    u8 bestCount;
    u8 k;
    u8 roll;
    for (k = 0; k < 64; k++) {
        fn_80182A74(&pairs[k]);
    }
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    if (fn_801BF4C0(NULL, FALSE) == BATTLE_WEATHER_SANDSTORM || fn_801BF4C0(NULL, FALSE) == BATTLE_WEATHER_HAILING) {
        return FALSE;
    }
    for (k = 0; k < count; k++) {
        if (battlers[k] != NULL && (fn_80180618(trainer, battlers[k], ABILITY_AIR_LOCK) == TRUE ||
                                    fn_80180618(trainer, battlers[k], ABILITY_CLOUD_NINE) == TRUE)) {
            return FALSE;
        }
    }
    for (k = 0; k < opponentCount; k++) {
        if (opponents[k] != NULL && (fn_80182848(trainer, opponents[k], ABILITY_AIR_LOCK) >= 1 ||
                                     fn_80182848(trainer, opponents[k], ABILITY_CLOUD_NINE) >= 1)) {
            return FALSE;
        }
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_SKILL_SWAP, 1, MOVE_SANDSTORM);
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_SKILL_SWAP, 1, MOVE_HAIL);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    best = 0;
    for (i = 0; i < pairCount; i++) {
        for (m = 0; m < lbl_8063F266._0; m++) {
            if (pairs[i].moves[m] == MOVE_SKILL_SWAP) {
                pairs[i].targets[m] = pairs[i].battlers[fn_80187F34(m)];
            }
        }
        score = fn_801864F8(&pairs[i], chance, trainer, battlers, opponents, -1);
        for (j = 0; j < lbl_8063F266._0; j++) {
            if (pairs[i].moves[j] == MOVE_SKILL_SWAP) {
                Unk801C67D8 canUse = fn_801C67D8(pairs[i].moves[j]);
                if (canUse(trainer, pairs[i].battlers[j], pairs[i].moves[j], pairs[i].targets[j]) == FALSE) {
                    score = 0;
                }
            }
            if (pairs[i].moves[j] == MOVE_HAIL) {
                if (fn_80182848(trainer, pairs[i].battlers[fn_80187F34(j)], ABILITY_SNOW_CLOAK) == 2) {
                    score = 0;
                }
                if (fn_801807FC(trainer, pairs[i].battlers[fn_80187F34(j)], TYPE_ICE) == TRUE) {
                    score = 0;
                }
                if (fn_80182848(trainer, pairs[i].battlers[j], ABILITY_SNOW_CLOAK) != 2 &&
                    fn_801807FC(trainer, pairs[i].battlers[j], TYPE_ICE) == FALSE) {
                    score = 0;
                }
            }
            if (pairs[i].moves[j] == MOVE_SANDSTORM) {
                if (fn_80182848(trainer, pairs[i].battlers[fn_80187F34(j)], ABILITY_SAND_VEIL) == 2) {
                    score = 0;
                }
                if (fn_801807FC(trainer, pairs[i].battlers[fn_80187F34(j)], TYPE_ROCK) == TRUE ||
                    fn_801807FC(trainer, pairs[i].battlers[fn_80187F34(j)], TYPE_STEEL) == TRUE ||
                    fn_801807FC(trainer, pairs[i].battlers[fn_80187F34(j)], TYPE_GROUND) == TRUE) {
                    score = 0;
                }
                if (fn_80182848(trainer, pairs[i].battlers[j], ABILITY_SAND_VEIL) != 2 &&
                    fn_801807FC(trainer, pairs[i].battlers[j], TYPE_ROCK) == FALSE &&
                    fn_801807FC(trainer, pairs[i].battlers[j], TYPE_STEEL) == FALSE &&
                    fn_801807FC(trainer, pairs[i].battlers[j], TYPE_GROUND) == FALSE) {
                    score = 0;
                }
            }
        }
        if (best < score) {
            bestIndexes[0] = i;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = i;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (i = 0; i < count; i++) {
            if (battlers[i] != NULL) {
                battlers[i]->_84C = 0;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// TODO Gastro Acid on a partner that has Slow Start or Truant, with any move
u32 fn_80197CC4(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    u8 pairCount = 0;
    s16 chance;
    u8 i;
    u8 j;
    u8 m;
    s16 best;
    s16 score;
    u8 bestCount;
    u8 k;
    u8 roll;
    for (k = 0; k < 64; k++) {
        fn_80182A74(&pairs[k]);
    }
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_GASTRO_ACID, 0, 0);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    best = 0;
    for (i = 0; i < pairCount; i++) {
        for (m = 0; m < lbl_8063F266._0; m++) {
            if (pairs[i].moves[m] == MOVE_GASTRO_ACID) {
                pairs[i].targets[m] = pairs[i].battlers[fn_80187F34(m)];
            }
        }
        score = fn_801864F8(&pairs[i], chance, trainer, battlers, opponents, -1);
        for (j = 0; j < lbl_8063F266._0; j++) {
            if (pairs[i].moves[j] == MOVE_GASTRO_ACID) {
                Unk801C67D8 canUse = fn_801C67D8(pairs[i].moves[j]);
                if (canUse(trainer, pairs[i].battlers[j], pairs[i].moves[j], pairs[i].targets[j]) == FALSE) {
                    score = 0;
                }
                if (fn_80182848(trainer, pairs[i].battlers[fn_80187F34(j)], ABILITY_SLOW_START) != 2 &&
                    fn_80182848(trainer, pairs[i].battlers[fn_80187F34(j)], ABILITY_TRUANT) != 2) {
                    score = 0;
                }
            }
        }
        if (best < score) {
            bestIndexes[0] = i;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = i;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (i = 0; i < count; i++) {
            if (battlers[i] != NULL) {
                battlers[i]->_84C = 0;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// TODO Worry Seed on a partner that has Slow Start, with any move
u32 fn_80197FF0(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    u8 pairCount = 0;
    s16 chance;
    u8 i;
    u8 j;
    u8 m;
    s16 best;
    s16 score;
    u8 bestCount;
    u8 k;
    u8 roll;
    for (k = 0; k < 64; k++) {
        fn_80182A74(&pairs[k]);
    }
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_WORRY_SEED, 0, 0);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    best = 0;
    for (i = 0; i < pairCount; i++) {
        for (m = 0; m < lbl_8063F266._0; m++) {
            if (pairs[i].moves[m] == MOVE_WORRY_SEED) {
                pairs[i].targets[m] = pairs[i].battlers[fn_80187F34(m)];
            }
        }
        score = fn_801864F8(&pairs[i], chance, trainer, battlers, opponents, -1);
        for (j = 0; j < lbl_8063F266._0; j++) {
            if (pairs[i].moves[j] == MOVE_WORRY_SEED) {
                Unk801C67D8 canUse = fn_801C67D8(pairs[i].moves[j]);
                if (canUse(trainer, pairs[i].battlers[j], pairs[i].moves[j], pairs[i].targets[j]) == FALSE) {
                    score = 0;
                }
                if (fn_80182848(trainer, pairs[i].battlers[fn_80187F34(j)], ABILITY_SLOW_START) != 2) {
                    score = 0;
                }
            }
        }
        if (best < score) {
            bestIndexes[0] = i;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = i;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (i = 0; i < count; i++) {
            if (battlers[i] != NULL) {
                battlers[i]->_84C = 0;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// TODO Lava Plume with a partner that has Flash Fire, then a Fire move
u32 fn_801982F0(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    u8 pairCount = 0;
    s16 chance;
    u8 i;
    s16 best;
    s16 score;
    u8 j;
    u8 bestCount;
    u8 k;
    u8 roll;
    for (k = 0; k < 64; k++) {
        fn_80182A74(&pairs[k]);
    }
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_LAVA_PLUME, 3, TYPE_FIRE);
    fn_8018563C(trainer, pairs, &pairCount, MOVE_LAVA_PLUME, 1);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    best = 0;
    for (i = 0; i < pairCount; i++) {
        score = fn_801864F8(&pairs[i], chance, trainer, battlers, opponents, -1);
        for (j = 0; j < lbl_8063F266._0; j++) {
            if (pairs[i].moves[j] == MOVE_LAVA_PLUME &&
                fn_80182848(trainer, pairs[i].battlers[fn_80187F34(j)], ABILITY_FLASH_FIRE) != 2) {
                score = 0;
            }
        }
        if (best < score) {
            bestIndexes[0] = i;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = i;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (i = 0; i < count; i++) {
            if (battlers[i] != NULL) {
                battlers[i]->_84C = 0;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// TODO Acupressure on the partner, with Protect or Detect
u32 fn_80198584(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    u8 pairCount = 0;
    s16 chance;
    u8 i;
    u8 j;
    u8 m;
    s16 best;
    s16 score;
    u8 bestCount;
    u8 k;
    u8 roll;
    for (k = 0; k < 64; k++) {
        fn_80182A74(&pairs[k]);
    }
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_ACUPRESSURE, 1, MOVE_PROTECT);
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_ACUPRESSURE, 1, MOVE_DETECT);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    best = 0;
    for (i = 0; i < pairCount; i++) {
        for (m = 0; m < lbl_8063F266._0; m++) {
            if (pairs[i].moves[m] == MOVE_ACUPRESSURE) {
                pairs[i].targets[m] = pairs[i].battlers[fn_80187F34(m)];
            }
        }
        score = fn_801864F8(&pairs[i], chance, trainer, battlers, opponents, -1);
        for (j = 0; j < lbl_8063F266._0; j++) {
            if (pairs[i].moves[j] == MOVE_ACUPRESSURE) {
                Unk801C67D8 canUse = fn_801C67D8(pairs[i].moves[j]);
                if (canUse(trainer, pairs[i].battlers[j], pairs[i].moves[j], pairs[i].targets[j]) == FALSE) {
                    score = 0;
                }
            }
            if (pairs[i].moves[j] == MOVE_PROTECT && fn_8018A8D8(pairs[i].battlers[j]) == MOVE_PROTECT) {
                score = 0;
            }
        }
        if (best < score) {
            bestIndexes[0] = i;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = i;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (i = 0; i < count; i++) {
            if (battlers[i] != NULL) {
                battlers[i]->_84C = 64;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// TODO Fake Out, then Tailwind
u32 fn_8019889C(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    u8 pairCount = 0;
    s16 chance;
    u8 i;
    s16 best;
    s16 score;
    u8 bestCount;
    u8 k;
    u8 roll;
    for (k = 0; k < 64; k++) {
        fn_80182A74(&pairs[k]);
    }
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_FAKE_OUT, 1, MOVE_TAILWIND);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    best = 0;
    for (i = 0; i < pairCount; i++) {
        score = fn_801864F8(&pairs[i], chance, trainer, battlers, opponents, -1);
        if (best < score) {
            bestIndexes[0] = i;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = i;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (i = 0; i < count; i++) {
            if (battlers[i] != NULL) {
                battlers[i]->_84C = 0;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// TODO Fake Out, then a move that raises a stat or Acupressure
u32 fn_80198AB0(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    u8 pairCount = 0;
    s16 chance;
    u8 i;
    u8 j;
    u8 m;
    s16 best;
    s16 score;
    u8 bestCount;
    u8 k;
    u8 roll;
    for (k = 0; k < 64; k++) {
        fn_80182A74(&pairs[k]);
    }
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    for (k = 0; k < ARRAY_LENGTH(lbl_804217A4); k++) {
        fn_80184108(trainer, pairs, &pairCount, 1, MOVE_FAKE_OUT, 1, lbl_804217A4[k].move);
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_FAKE_OUT, 1, MOVE_ACUPRESSURE);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    best = 0;
    for (i = 0; i < pairCount; i++) {
        score = fn_801864F8(&pairs[i], chance, trainer, battlers, opponents, -1);
        for (j = 0; j < lbl_8063F266._0; j++) {
            for (m = 0; m < ARRAY_LENGTH(lbl_804217A4); m++) {
                if ((lbl_804217A4[m].move == pairs[i].moves[j] || pairs[i].moves[j] == MOVE_ACUPRESSURE) &&
                    fn_801818F8(trainer, pairs[i].battlers[j]) == TRUE) {
                    score = 0;
                }
            }
        }
        if (best < score) {
            bestIndexes[0] = i;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = i;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (i = 0; i < count; i++) {
            if (battlers[i] != NULL) {
                battlers[i]->_84C = 0;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// TODO Fake Out, then Gravity
u32 fn_80198D84(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    u8 pairCount = 0;
    s16 chance;
    u8 i;
    s16 best;
    s16 score;
    u8 bestCount;
    u8 k;
    u8 roll;
    for (k = 0; k < 64; k++) {
        fn_80182A74(&pairs[k]);
    }
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    if (fn_8018E388(lbl_8063F248) & FIELD_CONDITION_GRAVITY) {
        return FALSE;
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_FAKE_OUT, 1, MOVE_GRAVITY);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    best = 0;
    for (i = 0; i < pairCount; i++) {
        score = fn_801864F8(&pairs[i], chance, trainer, battlers, opponents, -1);
        if (best < score) {
            bestIndexes[0] = i;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = i;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (i = 0; i < count; i++) {
            if (battlers[i] != NULL) {
                battlers[i]->_84C = 0;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// TODO Swagger on a partner that does not get confused, with any move
u32 fn_80198FB0(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    u8 pairCount = 0;
    s16 chance;
    u8 i;
    u8 j;
    s16 best;
    s16 score;
    u8 bestCount;
    u8 m;
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OWN_SIDE, trainer);
    u8 k;
    u8 roll;
    for (k = 0; k < 64; k++) {
        fn_80182A74(&pairs[k]);
    }
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_SWAGGER, 0, 0);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    best = 0;
    for (i = 0; i < pairCount; i++) {
        for (m = 0; m < lbl_8063F266._0; m++) {
            if (pairs[i].moves[m] == MOVE_SWAGGER) {
                pairs[i].targets[m] = pairs[i].battlers[fn_80187F34(m)];
            }
        }
        score = fn_801864F8(&pairs[i], chance, trainer, battlers, opponents, -1);
        for (j = 0; j < lbl_8063F266._0; j++) {
            if (pairs[i].moves[j] == MOVE_SWAGGER) {
                if (fn_80180618(trainer, pairs[i].battlers[fn_80187F34(j)], ABILITY_OWN_TEMPO) == FALSE &&
                    fn_801804B8(trainer, pairs[i].battlers[fn_80187F34(j)]) != HOLD_EFFECT_CONFUSE_RESTORE &&
                    fn_801804B8(trainer, pairs[i].battlers[fn_80187F34(j)]) != HOLD_EFFECT_STATUS_RESTORE &&
                    fn_801C0A4C(side, SIDE_CONDITION_SAFEGUARD) == 0) {
                    score = 0;
                }
                if (fn_80180190(NULL, pairs[i].battlers[fn_80187F34(j)]) >
                    fn_801800D0(NULL, pairs[i].battlers[fn_80187F34(j)])) {
                    score = 0;
                }
            }
        }
        if (best < score) {
            bestIndexes[0] = i;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = i;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (i = 0; i < count; i++) {
            if (battlers[i] != NULL) {
                battlers[i]->_84C = 0;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// TODO Fling on the partner of a berry that raises a stat, with any move
u32 fn_80199338(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    u8 pairCount = 0;
    s16 chance;
    u8 i;
    u8 j;
    s16 best;
    s16 score;
    u8 bestCount;
    u8 k;
    u8 roll;
    for (k = 0; k < 64; k++) {
        fn_80182A74(&pairs[k]);
    }
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_FLING, 0, 0);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    best = 0;
    for (i = 0; i < pairCount; i++) {
        score = fn_801864F8(&pairs[i], chance, trainer, battlers, opponents, -1);
        for (j = 0; j < lbl_8063F266._0; j++) {
            if (pairs[i].moves[j] == MOVE_FLING) {
                if (fn_801C4260(pairs[i].battlers[j]) != ITEM_LANSAT_BERRY &&
                    fn_801C4260(pairs[i].battlers[j]) != ITEM_STARF_BERRY &&
                    fn_801C4260(pairs[i].battlers[j]) != ITEM_LIECHI_BERRY &&
                    fn_801C4260(pairs[i].battlers[j]) != ITEM_PETAYA_BERRY &&
                    fn_801C4260(pairs[i].battlers[j]) != ITEM_SALAC_BERRY &&
                    fn_801C4260(pairs[i].battlers[j]) != ITEM_GANLON_BERRY &&
                    fn_801C4260(pairs[i].battlers[j]) != ITEM_APICOT_BERRY) {
                    score = 0;
                }
                pairs[i].targets[j] = pairs[i].battlers[fn_80187F34(j)];
            }
        }
        if (best < score) {
            bestIndexes[0] = i;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = i;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (i = 0; i < count; i++) {
            if (battlers[i] != NULL) {
                battlers[i]->_84C = 0;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// TODO Safeguard, then Flatter on the partner
u32 fn_80199634(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    u8 pairCount = 0;
    s16 chance;
    u8 i;
    s16 best;
    s16 score;
    u8 j;
    u8 bestCount;
    u8 k;
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OWN_SIDE, trainer);
    u8 roll;
    for (k = 0; k < 64; k++) {
        fn_80182A74(&pairs[k]);
    }
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    if (fn_801C0A4C(side, SIDE_CONDITION_SAFEGUARD) == TRUE) {
        return FALSE;
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_SAFEGUARD, 1, MOVE_FLATTER);
    fn_8018563C(trainer, pairs, &pairCount, MOVE_SAFEGUARD, 1);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    best = 0;
    for (i = 0; i < pairCount; i++) {
        score = fn_801864F8(&pairs[i], chance, trainer, battlers, opponents, -1);
        for (j = 0; j < lbl_8063F266._0; j++) {
            if (pairs[i].moves[j] == MOVE_SAFEGUARD &&
                fn_801800D0(NULL, pairs[i].battlers[j]) > fn_80180190(NULL, pairs[i].battlers[j])) {
                score = 0;
            }
            if (pairs[i].moves[j] == MOVE_FLATTER) {
                pairs[i].targets[j] = pairs[i].battlers[fn_80187F34(j)];
            }
        }
        if (best < score) {
            bestIndexes[0] = i;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = i;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (i = 0; i < count; i++) {
            if (battlers[i] != NULL) {
                battlers[i]->_84C = 0;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// TODO Flatter on a partner that does not get confused, with any move
u32 fn_80199920(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    u8 pairCount = 0;
    s16 chance;
    u8 i;
    u8 j;
    u8 m;
    s16 best;
    s16 score;
    u8 bestCount;
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OWN_SIDE, trainer);
    u8 k;
    u8 roll;
    for (k = 0; k < 64; k++) {
        fn_80182A74(&pairs[k]);
    }
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_FLATTER, 0, 0);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    best = 0;
    for (i = 0; i < pairCount; i++) {
        for (m = 0; m < lbl_8063F266._0; m++) {
            if (pairs[i].moves[m] == MOVE_FLATTER) {
                pairs[i].targets[m] = pairs[i].battlers[fn_80187F34(m)];
            }
        }
        score = fn_801864F8(&pairs[i], chance, trainer, battlers, opponents, -1);
        for (j = 0; j < lbl_8063F266._0; j++) {
            if (pairs[i].moves[j] == MOVE_FLATTER) {
                pairs[i].targets[j] = pairs[i].battlers[fn_80187F34(j)];
                if (fn_80180618(trainer, pairs[i].battlers[fn_80187F34(j)], ABILITY_OWN_TEMPO) == FALSE &&
                    fn_801804B8(trainer, pairs[i].battlers[fn_80187F34(j)]) != HOLD_EFFECT_CONFUSE_RESTORE &&
                    fn_801804B8(trainer, pairs[i].battlers[fn_80187F34(j)]) != HOLD_EFFECT_STATUS_RESTORE &&
                    fn_801C0A4C(side, SIDE_CONDITION_SAFEGUARD) == 0) {
                    score = 0;
                }
                if (fn_801800D0(NULL, pairs[i].battlers[fn_80187F34(j)]) >
                    fn_80180190(NULL, pairs[i].battlers[fn_80187F34(j)])) {
                    score = 0;
                }
            }
        }
        if (best < score) {
            bestIndexes[0] = i;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = i;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (i = 0; i < count; i++) {
            if (battlers[i] != NULL) {
                battlers[i]->_84C = 0;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// TODO Protect, then Tailwind
u32 fn_80199CC8(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    u8 pairCount = 0;
    s16 chance;
    u8 i;
    s16 best;
    s16 score;
    u8 bestCount;
    u8 k;
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OWN_SIDE, trainer);
    u8 roll;
    for (k = 0; k < 64; k++) {
        fn_80182A74(&pairs[k]);
    }
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    if (fn_801C0A4C(side, SIDE_CONDITION_TAILWIND) == TRUE) {
        return FALSE;
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_PROTECT, 1, MOVE_TAILWIND);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    best = 0;
    for (i = 0; i < pairCount; i++) {
        score = fn_801864F8(&pairs[i], chance, trainer, battlers, opponents, -1);
        if (best < score) {
            bestIndexes[0] = i;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = i;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (i = 0; i < count; i++) {
            if (battlers[i] != NULL) {
                battlers[i]->_84C = 0;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// TODO Fake Out, then Swagger on a partner that does not get confused
u32 fn_80199F08(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    u8 pairCount = 0;
    s16 chance;
    u8 i;
    u8 j;
    s16 best;
    s16 score;
    u8 bestCount;
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OWN_SIDE, trainer);
    u8 k;
    u8 roll;
    for (k = 0; k < 64; k++) {
        fn_80182A74(&pairs[k]);
    }
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_FAKE_OUT, 1, MOVE_SWAGGER);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    best = 0;
    for (i = 0; i < pairCount; i++) {
        score = fn_801864F8(&pairs[i], chance, trainer, battlers, opponents, -1);
        for (j = 0; j < lbl_8063F266._0; j++) {
            if (pairs[i].moves[j] == MOVE_SWAGGER) {
                pairs[i].targets[j] = pairs[i].battlers[fn_80187F34(j)];
                if (fn_80180618(trainer, pairs[i].battlers[fn_80187F34(j)], ABILITY_OWN_TEMPO) == FALSE &&
                    fn_801804B8(trainer, pairs[i].battlers[fn_80187F34(j)]) != HOLD_EFFECT_CONFUSE_RESTORE &&
                    fn_801804B8(trainer, pairs[i].battlers[fn_80187F34(j)]) != HOLD_EFFECT_STATUS_RESTORE &&
                    fn_801C0A4C(side, SIDE_CONDITION_SAFEGUARD) == 0) {
                    score = 0;
                }
            }
        }
        if (best < score) {
            bestIndexes[0] = i;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = i;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (i = 0; i < count; i++) {
            if (battlers[i] != NULL) {
                battlers[i]->_84C = 0;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// TODO Feint on the target of the partner, with any move
u32 fn_8019A214(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    u8 pairCount = 0;
    s16 chance;
    u8 i;
    u8 j;
    s16 best;
    s16 score;
    u8 bestCount;
    BattleSystem *battleSys;
    BattleContext *battleCtx;
    u8 k;
    u8 roll;
    fn_801C0AAC(UNK_801C0AAC_OWN_SIDE, trainer);
    battleSys = fn_803AC828();
    battleCtx = BattleSystem_GetBattleContext(battleSys);
    for (k = 0; k < 64; k++) {
        fn_80182A74(&pairs[k]);
    }
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_FEINT, 0, 0);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    best = 0;
    for (i = 0; i < pairCount; i++) {
        score = fn_801864F8(&pairs[i], chance, trainer, battlers, opponents, -1);
        for (j = 0; j < lbl_8063F266._0; j++) {
            if (pairs[i].moves[j] == MOVE_FEINT) {
                if (fn_801A854C(pairs[i].battlers[j]) !=
                    BattleContext_Get(battleSys, battleCtx, BATTLECTX_TOTAL_TURNS, fn_8017E954(pairs[i].battlers[j]))) {
                    score = 0;
                }
                if (lbl_8063CE34.moveData.fn_80392B6C(pairs[i].moves[fn_80187F34(j)]) == CLASS_STATUS) {
                    score = 0;
                }
            }
            if (pairs[i].targets[j] != pairs[i].targets[fn_80187F34(j)] && pairs[i]._16[j] != 2 &&
                pairs[i]._16[fn_80187F34(j)] != 2) {
                score = 0;
            }
        }
        if (best < score) {
            bestIndexes[0] = i;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = i;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (i = 0; i < count; i++) {
            if (battlers[i] != NULL) {
                battlers[i]->_84C = 0;
            }
        }
        return TRUE;
    }
    return FALSE;
}

// TODO Transform into a partner whose Truant or Slow Start was replaced, with any move
u32 fn_8019A554(Unk8048DFA8 *trainer,
                Unk8048DFB8 **battlers,
                u16 count,
                Unk8048DFB8 **opponents,
                u16 opponentCount,
                Unk80182A74 *arg5,
                u8 arg6) {
    Unk80182A74 pairs[64];
    u8 bestIndexes[64];
    u8 pairCount = 0;
    s16 chance;
    u8 i;
    u8 j;
    u8 m;
    s16 best;
    s16 score;
    u8 bestCount;
    u8 k;
    u8 roll;
    for (k = 0; k < 64; k++) {
        fn_80182A74(&pairs[k]);
    }
    if (lbl_8063F266._0 < 2) {
        return FALSE;
    }
    if (count < 2) {
        return FALSE;
    }
    fn_80184108(trainer, pairs, &pairCount, 1, MOVE_TRANSFORM, 0, 0);
    if (pairCount == 0) {
        return FALSE;
    }
    chance = fn_80187060(battlers, count, opponents, opponentCount);
    best = 0;
    for (i = 0; i < pairCount; i++) {
        for (m = 0; m < lbl_8063F266._0; m++) {
            if (pairs[i].moves[m] == MOVE_TRANSFORM) {
                pairs[i].targets[m] = pairs[i].battlers[fn_80187F34(m)];
            }
        }
        score = fn_801864F8(&pairs[i], chance, trainer, battlers, opponents, -1);
        for (j = 0; j < lbl_8063F266._0; j++) {
            if (pairs[i].moves[j] == MOVE_TRANSFORM) {
                if (fn_8017FB0C(trainer, fn_8017F05C(pairs[i].battlers[fn_80187F34(j)]), ABILITY_TRUANT) == FALSE &&
                    fn_8017FB0C(trainer, fn_8017F05C(pairs[i].battlers[fn_80187F34(j)]), ABILITY_SLOW_START) == FALSE) {
                    score = 0;
                }
                if (fn_80182848(trainer, pairs[i].battlers[fn_80187F34(j)], ABILITY_SLOW_START) == 2 ||
                    fn_80182848(trainer, pairs[i].battlers[fn_80187F34(j)], ABILITY_TRUANT) == 2) {
                    score = 0;
                }
            }
        }
        if (best < score) {
            bestIndexes[0] = i;
            best = score;
            bestCount = 1;
        } else if (best == score && best > 0) {
            bestIndexes[bestCount++] = i;
        }
    }
    fn_801859DC(arg5, &pairs[bestIndexes[fn_8017E900() % bestCount]]);
    roll = fn_8017E900() % 100;
    if (best != 0 && best + arg6 * 100 / 255 > roll) {
        for (i = 0; i < count; i++) {
            if (battlers[i] != NULL) {
                battlers[i]->_84C = 0;
            }
        }
        return TRUE;
    }
    return FALSE;
}
