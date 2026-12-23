#include ".unsorted/801A5A54.hpp"

#include ".unsorted/8017E3F4.hpp"
#include ".unsorted/8017E954.hpp"
#include ".unsorted/80185AE0.hpp"
#include ".unsorted/8018777C.hpp"
#include ".unsorted/8019BEC4.hpp"
#include ".unsorted/801A0C34.hpp"
#include ".unsorted/801BF200.hpp"
#include ".unsorted/8038F1CC.hpp"
#include "ds/battle/battle_lib.hpp"
#include "ds/battle/battle_script.hpp"
#include "ds/battle/battle_system.hpp"
#include "ds/constants/abilities.hpp"
#include "ds/constants/items.hpp"
#include "ds/constants/moves.hpp"
#include "ds/constants/species.hpp"
#include "ds/constants/types.hpp"

extern Unk8063F248 *lbl_8063F248;
extern Unk8063F24C *lbl_8063F24C;
extern Unk801C6798 lbl_804225D8[198];

// TODO Hold effects of the berries eaten at a quarter of the HP or less
static const u16 lbl_803FC6A0[7] = {
    HOLD_EFFECT_PINCH_ATK_UP,
    HOLD_EFFECT_PINCH_DEF_UP,
    HOLD_EFFECT_PINCH_SPEED_UP,
    HOLD_EFFECT_PINCH_SPATK_UP,
    HOLD_EFFECT_PINCH_SPDEF_UP,
    HOLD_EFFECT_PINCH_CRITRATE_UP,
    HOLD_EFFECT_PINCH_RANDOM_UP,
};

// TODO Abilities that raise the power of the moves of a type when the HP is low
static const u16 lbl_806416D0[4] = {
    ABILITY_BLAZE,
    ABILITY_OVERGROW,
    ABILITY_SWARM,
    ABILITY_TORRENT,
};

// TODO Moves that confuse their target
u16 lbl_80421808[5] = {
    MOVE_SUPERSONIC,
    MOVE_CONFUSE_RAY,
    MOVE_SWEET_KISS,
    MOVE_TEETER_DANCE,
    MOVE_SWAGGER,
};

// TODO Moves that put their target to sleep, poison, paralyze or burn it
u16 lbl_80421812[14] = {
    MOVE_SING,
    MOVE_SLEEP_POWDER,
    MOVE_HYPNOSIS,
    MOVE_LOVELY_KISS,
    MOVE_SPORE,
    MOVE_GRASS_WHISTLE,
    MOVE_DARK_VOID,
    MOVE_POISON_POWDER,
    MOVE_POISON_GAS,
    MOVE_TOXIC,
    MOVE_STUN_SPORE,
    MOVE_THUNDER_WAVE,
    MOVE_GLARE,
    MOVE_WILL_O_WISP,
};

// TODO Moves with a high critical-hit ratio
u16 lbl_8042182E[19] = {
    MOVE_RAZOR_WIND,  MOVE_KARATE_CHOP, MOVE_RAZOR_LEAF,  MOVE_CRABHAMMER,   MOVE_SLASH,
    MOVE_AEROBLAST,   MOVE_CROSS_CHOP,  MOVE_AIR_CUTTER,  MOVE_LEAF_BLADE,   MOVE_NIGHT_SLASH,
    MOVE_SHADOW_CLAW, MOVE_PSYCHO_CUT,  MOVE_STONE_EDGE,  MOVE_ATTACK_ORDER, MOVE_SPACIAL_REND,
    MOVE_SKY_ATTACK,  MOVE_BLAZE_KICK,  MOVE_POISON_TAIL, MOVE_CROSS_POISON,
};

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
s32 fn_801A5B34(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
s32 fn_801A5BD8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    s32 score = 0;
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(0, 30);
    }
    return score;
}

// TODO Entry 2 of lbl_804225D8
s32 fn_801A5C38(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *battlers[8];
    s32 score = 0;
    s32 evasionScore;
    u8 accuracyStage;
    fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    evasionScore = (fn_80181878(trainer, defender) - 6) * 5;
    if (evasionScore > 0) {
        score = fn_8017F244(0, evasionScore);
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

// TODO Entry 3 of lbl_804225D8
s32 fn_801A5D5C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *battlers[8];
    s32 score;
    Unk8017CDD8 *side;
    s32 x;
    fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE, attacker);
    score = fn_8017F244(0, 5);
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    x = (fn_801817F0(trainer, defender) - 6) * 2;
    if (x > 0) {
        score = fn_8017F244(score, x);
    }
    if (fn_8017EB98(side) & SIDE_CONDITION_REFLECT) {
        score = fn_8017F244(score, 5);
    }
    if (fn_80180618(trainer, attacker, ABILITY_SUPER_LUCK) == TRUE ||
        fn_80180618(trainer, attacker, ABILITY_SNIPER) == TRUE) {
        score = fn_8017F244(score, 15);
    }
    if ((fn_8017EB98(side) & SIDE_CONDITION_LUCKY_CHANT) ||
        fn_80180618(trainer, defender, ABILITY_SHELL_ARMOR) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_BATTLE_ARMOR) == TRUE) {
        score = fn_8017F244(score, -5);
    }
    return score;
}

// TODO Entry 4 of lbl_804225D8
s32 fn_801A5EDC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    s32 score;
    u8 spDefenseStage;
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE, attacker);
    score = fn_8017F244(0, 5);
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    spDefenseStage = fn_80181830(trainer, defender);
    if (spDefenseStage > 6) {
        score = fn_8017F244(score, (spDefenseStage - 6) * 2);
    }
    if (fn_8017EB98(side) & SIDE_CONDITION_LIGHT_SCREEN) {
        score = fn_8017F244(score, 5);
    }
    if (fn_80180618(trainer, attacker, ABILITY_SUPER_LUCK) == TRUE ||
        fn_80180618(trainer, attacker, ABILITY_SNIPER) == TRUE) {
        score = fn_8017F244(score, 15);
    }
    if ((fn_8017EB98(side) & SIDE_CONDITION_LUCKY_CHANT) ||
        fn_80180618(trainer, defender, ABILITY_SHELL_ARMOR) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_BATTLE_ARMOR) == TRUE) {
        score = fn_8017F244(score, -5);
    }
    return score;
}

// TODO Entry 5 of lbl_804225D8
s32 fn_801A6044(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    s32 score = 0;
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(0, 30);
    }
    if (fn_80180D1C(trainer, defender, attacker) > 0) {
        score = fn_8017F244(score, 5);
    }
    return score;
}

// TODO Entry 6 of lbl_804225D8
s32 fn_801A60E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8017F244(0, 5);
}

// TODO Entry 7 of lbl_804225D8
s32 fn_801A60EC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    s32 score = 0;
    u16 attack = fn_801800D0(NULL, defender);
    u16 spAttack = fn_80180190(NULL, defender);
    u16 defense = fn_80180130(NULL, defender);
    u16 spDefense = fn_801801F0(NULL, defender);
    u16 lastMove = fn_80181380(trainer, defender);
    if (lastMove != 0 && lastMove != UNK_801C2D80_INVALID_MOVE && lastMove != UNK_8019BEC4_NO_MOVE &&
        lastMove != UNK_8019BEC4_NO_MOVE && fn_8017F630(trainer, lastMove, 1) == TRUE) {
        score = fn_8017F244(0, 20);
    }
    if (attack + spAttack > defense + spDefense) {
        score = fn_8017F244(score, 10);
    }
    return fn_8017F244(score, -5);
}

// TODO Entry 8 of lbl_804225D8
s32 fn_801A61EC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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

// TODO Entry 9 of lbl_804225D8
s32 fn_801A6284(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *battlers[8];
    u16 knownMove;
    s32 score = 0;
    u8 trapped = fn_80181554(trainer, NULL, defender, NULL);
    u16 battlerCount = fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    u16 i;
    u32 j;
    u8 count;
    if (fn_80181380(trainer, attacker) == MOVE_REVENGE) {
        score = fn_8017F244(0, 30);
    }
    for (i = 0; i < battlerCount; i++) {
        if (fn_8017EBC8(battlers[i]) & MON_CONDITION_SLEEP) {
            score = fn_8017F244(score, 30);
            break;
        }
    }
    for (i = 0; i < battlerCount; i++) {
        if (fn_8017EBC8(battlers[i]) & MON_CONDITION_FREEZE) {
            score = fn_8017F244(score, 30);
            break;
        }
    }
    if ((fn_80181700(defender) & MOVE_EFFECT_YAWN) && trapped == 0) {
        score = fn_8017F244(score, 5);
    }
    if (fn_8017EBB0(attacker) & VOLATILE_CONDITION_SUBSTITUTE) {
        score = fn_8017F244(score, 10);
    }
    score = fn_8017F244(score, 0);
    count = 0;
    for (i = 0; i < battlerCount; i++) {
        for (j = 0; j < 28; j++) {
            if (fn_80182624(trainer, defender, &knownMove, j) == 1 &&
                (lbl_8063CE34.moveData.fn_80392CA4(knownMove) == RANGE_ADJACENT_OPPONENTS ||
                 lbl_8063CE34.moveData.fn_80392CA4(knownMove) == RANGE_ALL_ADJACENT)) {
                count++;
            }
        }
    }
    score = fn_8017F244(score, count * -5);
    count = 0;
    for (i = 0; i < battlerCount; i++) {
        for (j = 0; j < 28; j++) {
            if (fn_80182624(trainer, battlers[i], &knownMove, j) == 2 &&
                (lbl_8063CE34.moveData.fn_80392CA4(knownMove) == RANGE_ADJACENT_OPPONENTS ||
                 lbl_8063CE34.moveData.fn_80392CA4(knownMove) == RANGE_ALL_ADJACENT)) {
                count++;
            }
        }
    }
    return fn_8017F244(score, count * -10);
}

// TODO Entry 10 of lbl_804225D8
s32 fn_801A6544(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *battlers[8];
    s32 score = 0;
    u16 battlerCount = fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    s32 stages;
    Unk8017CDD8 *side;
    u16 i;
    side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE, attacker);
    stages = 0;
    for (i = 0; i < battlerCount; i++) {
        stages += (fn_80181830(trainer, battlers[i]) - 6) * 2;
    }
    if (stages > 0) {
        score = fn_8017F244(0, stages);
    }
    if (fn_8017EB98(side) & SIDE_CONDITION_LIGHT_SCREEN) {
        score = fn_8017F244(score, 5);
    }
    if (fn_801804B8(trainer, attacker) == HOLD_EFFECT_CHARGE_SKIP) {
        score = fn_8017F244(score, 20);
    }
    score = fn_8017F244(score, -5);
    if (fn_8017EB98(side) & SIDE_CONDITION_LUCKY_CHANT) {
        score = fn_8017F244(score, -5);
    }
    for (i = 0; i < battlerCount; i++) {
        if (fn_80180618(trainer, battlers[i], ABILITY_SHELL_ARMOR) == TRUE ||
            fn_80180618(trainer, battlers[i], ABILITY_BATTLE_ARMOR) == TRUE) {
            score = fn_8017F244(score, -5);
        }
    }
    return score;
}

// TODO Entry 11 of lbl_804225D8
s32 fn_801A66E4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
s32 fn_801A678C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    u16 attackerHP = fn_80180A9C(trainer, attacker);
    s32 score;
    s32 damage = fn_8019C308(trainer, attacker, move, defender, 1);
    score = fn_8017F244(0, damage / 2 * 100 / attackerHP / 5);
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
s32 fn_801A6898(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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

// TODO Entry 14 of lbl_804225D8
s32 fn_801A6960(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    u16 moves[28];
    Unk8048DFB8 *battlers[8];
    s32 score = 0;
    u32 semiInvulnerable = 0;
    u16 battlerCount = fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    u16 i;
    u16 j;
    u32 found;
    u32 faster;
    u32 noGuard;
    if (fn_8017EBC8(defender) & MON_CONDITION_POISON) {
        score = fn_8017F244(0, 10);
    }
    if (fn_8017EBC8(defender) & MON_CONDITION_TOXIC) {
        score = fn_8017F244(score, 15);
    }
    if (fn_8017EBC8(defender) & MON_CONDITION_BURN) {
        score = fn_8017F244(score, 10);
    }
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_CURSE) {
        score = fn_8017F244(score, 20);
    }
    if (fn_80181700(defender) & MOVE_EFFECT_PERISH_SONG) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80181700(defender) & MOVE_EFFECT_LEECH_SEED) {
        score = fn_8017F244(score, 10);
    }
    faster = 0;
    for (i = 0; i < battlerCount; i++) {
        if (fn_80180D1C(trainer, battlers[i], attacker) > 0) {
            faster = 1;
        }
    }
    if (faster == 0) {
        score = fn_8017F244(score, 10);
    }
    if (fn_801804B8(trainer, attacker) == HOLD_EFFECT_CHARGE_SKIP) {
        score = fn_8017F244(score, 20);
    }
    if (fn_8017EBC8(attacker) & MON_CONDITION_POISON) {
        score = fn_8017F244(score, -10);
    }
    if (fn_8017EBC8(attacker) & MON_CONDITION_TOXIC) {
        score = fn_8017F244(score, -15);
    }
    if (fn_8017EBC8(attacker) & MON_CONDITION_BURN) {
        score = fn_8017F244(score, -10);
    }
    if (fn_8017EBC8(attacker) & MON_CONDITION_PARALYSIS) {
        score = fn_8017F244(score, -20);
    }
    if (fn_8017EBB0(attacker) & VOLATILE_CONDITION_CONFUSION) {
        score = fn_8017F244(score, -10);
    }
    if (fn_8017EBB0(attacker) & VOLATILE_CONDITION_ATTRACT) {
        score = fn_8017F244(score, -30);
    }
    if (fn_8017EBB0(attacker) & VOLATILE_CONDITION_CURSE) {
        score = fn_8017F244(score, -20);
    }
    if (fn_80181700(attacker) & MOVE_EFFECT_PERISH_SONG) {
        score = fn_8017F244(score, -30);
    }
    if (fn_80181700(attacker) & MOVE_EFFECT_LEECH_SEED) {
        score = fn_8017F244(score, -10);
    }
    if (move == MOVE_FLY || move == MOVE_BOUNCE) {
        semiInvulnerable = MOVE_EFFECT_AIRBORNE;
    } else if (move == MOVE_DIG) {
        semiInvulnerable = MOVE_EFFECT_UNDERGROUND;
    } else if (move == MOVE_DIVE) {
        semiInvulnerable = MOVE_EFFECT_UNDERWATER;
    } else if (move == MOVE_SHADOW_FORCE) {
        semiInvulnerable = MOVE_EFFECT_SHADOW_FORCE;
    }
    for (i = 0; i < battlerCount; i++) {
        u16 moveCount = fn_801810F4(trainer, battlers[i], moves, NULL, 0);
        if (moveCount == 0) {
            continue;
        }
        found = 0;
        for (j = 0; j < moveCount; j++) {
            if (fn_8018610C(trainer, semiInvulnerable, moves[j]) == TRUE) {
                score = fn_8017F244(score, -20);
                found = 1;
                break;
            }
        }
        if (found == 1) {
            break;
        }
    }
    if (fn_80181700(attacker) & MOVE_EFFECT_LOCK_ON) {
        score = fn_8017F244(score, -20);
    }
    noGuard = 0;
    for (i = 0; i < battlerCount; i++) {
        if (fn_80180618(trainer, battlers[i], ABILITY_NO_GUARD) == TRUE) {
            noGuard = 1;
            break;
        }
    }
    if (fn_80180618(trainer, attacker, ABILITY_NO_GUARD) == TRUE || noGuard) {
        score = fn_8017F244(score, -10);
    }
    return score;
}

// TODO Entry 15 of lbl_804225D8
s32 fn_801A6DA4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    u16 moves[28];
    Unk8048DFB8 *battlers[8];
    s32 score = 0;
    u16 battlerCount = fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE, attacker);
    u16 i;
    u16 j;
    u32 found;
    u32 faster;
    u32 noGuard;
    if (fn_8017EBC8(defender) & MON_CONDITION_POISON) {
        score = fn_8017F244(0, 10);
    }
    if (fn_8017EBC8(defender) & MON_CONDITION_TOXIC) {
        score = fn_8017F244(score, 15);
    }
    if (fn_8017EBC8(defender) & MON_CONDITION_BURN) {
        score = fn_8017F244(score, 10);
    }
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_CURSE) {
        score = fn_8017F244(score, 20);
    }
    if (fn_80181700(defender) & MOVE_EFFECT_PERISH_SONG) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80181700(defender) & MOVE_EFFECT_LEECH_SEED) {
        score = fn_8017F244(score, 10);
    }
    faster = 0;
    for (i = 0; i < battlerCount; i++) {
        if (fn_80180D1C(trainer, battlers[i], attacker) > 0) {
            faster = 1;
        }
    }
    if (faster == 0) {
        score = fn_8017F244(score, 10);
    }
    score = fn_8017F244(score, 10);
    if (fn_801804B8(trainer, attacker) == HOLD_EFFECT_CHARGE_SKIP) {
        score = fn_8017F244(score, 20);
    }
    if (fn_8017EBC8(attacker) & MON_CONDITION_POISON) {
        score = fn_8017F244(score, -10);
    }
    if (fn_8017EBC8(attacker) & MON_CONDITION_TOXIC) {
        score = fn_8017F244(score, -15);
    }
    if (fn_8017EBC8(attacker) & MON_CONDITION_BURN) {
        score = fn_8017F244(score, -10);
    }
    if (fn_8017EBC8(attacker) & MON_CONDITION_PARALYSIS) {
        score = fn_8017F244(score, -20);
    }
    if (fn_8017EBB0(attacker) & VOLATILE_CONDITION_CONFUSION) {
        score = fn_8017F244(score, -10);
    }
    if (fn_8017EBB0(attacker) & VOLATILE_CONDITION_ATTRACT) {
        score = fn_8017F244(score, -30);
    }
    if (fn_8017EBB0(attacker) & VOLATILE_CONDITION_CURSE) {
        score = fn_8017F244(score, -20);
    }
    if (fn_80181700(attacker) & MOVE_EFFECT_PERISH_SONG) {
        score = fn_8017F244(score, -30);
    }
    if (fn_80181700(attacker) & MOVE_EFFECT_LEECH_SEED) {
        score = fn_8017F244(score, -10);
    }
    for (i = 0; i < battlerCount; i++) {
        u16 moveCount = fn_801810F4(trainer, battlers[i], moves, NULL, 0);
        if (moveCount == 0) {
            continue;
        }
        found = 0;
        for (j = 0; j < moveCount; j++) {
            if (fn_8018610C(trainer, MOVE_EFFECT_AIRBORNE, moves[j]) == TRUE) {
                score = fn_8017F244(score, -20);
                found = 1;
                break;
            }
        }
        if (found == 1) {
            break;
        }
    }
    if (fn_80181700(attacker) & MOVE_EFFECT_LOCK_ON) {
        score = fn_8017F244(score, -20);
    }
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
        score = fn_8017F244(score, -10);
    }
    noGuard = 0;
    for (i = 0; i < battlerCount; i++) {
        if (fn_80180618(trainer, battlers[i], ABILITY_NO_GUARD) == TRUE) {
            noGuard = 1;
            break;
        }
    }
    if (fn_80180618(trainer, attacker, ABILITY_NO_GUARD) == TRUE || noGuard) {
        score = fn_8017F244(score, -10);
    }
    if (fn_8017EB98(side) & SIDE_CONDITION_SAFEGUARD) {
        score = fn_8017F244(score, -10);
    }
    if (fn_80180618(trainer, defender, ABILITY_LIMBER) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_SHIELD_DUST) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_GUTS) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_QUICK_FEET) == TRUE) {
        score = fn_8017F244(score, -10);
    }
    if (fn_80180B9C(trainer, defender) == FALSE) {
        score = fn_8017F244(score, -10);
    }
    return score;
}

// TODO Entry 16 of lbl_804225D8
s32 fn_801A7290(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8017CE00 *members[24];
    u16 moves[28];
    Unk8048DFB8 *allies[8];
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    u32 moveType = fn_8017F464(trainer, move, attacker);
    u16 allyCount;
    u16 opponentCount;
    u16 i;
    u16 j;
    fn_801C05F0(NULL, trainer, members, TRUE, TRUE);
    allyCount = fn_801C03A0(lbl_8063F248, trainer, allies, TRUE, TRUE);
    opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    for (i = 0; i < allyCount; i++) {
        if (attacker != allies[i]) {
            s16 power = fn_8017F5C8(trainer, attacker, move);
            if (fn_801808E8(trainer, allies[i], moveType, power) == TYPE_EFFECTIVENESS_NONE) {
                score = fn_8017F244(score, 20);
            }
        }
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker != allies[i]) {
            s16 power = fn_8017F5C8(trainer, attacker, move);
            if (fn_801808E8(trainer, allies[i], moveType, power) == TYPE_EFFECTIVENESS_NOT_VERY) {
                score = fn_8017F244(score, 10);
            }
        }
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker != allies[i]) {
            u16 moveCount = fn_801810F4(trainer, allies[i], moves, NULL, 1);
            if (moveCount == 0) {
                continue;
            }
            for (j = 0; j < moveCount; j++) {
                if (moves[j] == MOVE_PROTECT || moves[j] == MOVE_DETECT || moves[j] == MOVE_ENDURE) {
                    score = fn_8017F244(score, 10);
                    break;
                }
            }
            if (j < moveCount) {
                break;
            }
        }
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_PROTECT, NULL) == TRUE ||
        fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_ENDURE, NULL) == TRUE ||
        fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_DETECT, NULL) == TRUE) {
        score = fn_8017F244(score, 70);
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker != allies[i] && (fn_8017EBB0(allies[i]) & VOLATILE_CONDITION_SUBSTITUTE)) {
            score = fn_8017F244(score, 50);
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_8017EBB0(opponents[i]) & VOLATILE_CONDITION_SUBSTITUTE) {
            score = fn_8017F244(score, -30);
        }
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker != allies[i]) {
            u16 lastMove = fn_80181380(trainer, allies[i]);
            if (lastMove == MOVE_PROTECT || lastMove == MOVE_DETECT || lastMove == MOVE_ENDURE) {
                score = fn_8017F244(score, -20);
            }
        }
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker != allies[i]) {
            u16 hp = fn_80180A9C(trainer, allies[i]);
            if (hp <= fn_8019C308(trainer, attacker, move, allies[i], 0)) {
                score = fn_8017F244(score, -50);
            }
        }
    }
    return score;
}

// TODO Entry 17 of lbl_804225D8
s32 fn_801A76A0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *battlers[8];
    s32 score = 0;
    fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    if (fn_8017EBB0(attacker) & VOLATILE_CONDITION_DEFENSE_CURL) {
        score = fn_8017F244(0, 20);
    }
    score = fn_8017F244(score, fn_80180050(trainer, attacker) / 5);
    score = fn_8017F244(score, -10);
    if (fn_80182350(trainer, defender, MOVE_PROTECT) == 2 || fn_80182350(trainer, defender, MOVE_DETECT) == 2 ||
        fn_80182350(trainer, defender, MOVE_FLY) == 2 || fn_80182350(trainer, defender, MOVE_BOUNCE) == 2 ||
        fn_80182350(trainer, defender, MOVE_DIG) == 2 || fn_80182350(trainer, defender, MOVE_DIVE) == 2 ||
        fn_80182350(trainer, defender, MOVE_SHADOW_FORCE) == 2) {
        score = fn_8017F244(score, -20);
    }
    return score;
}

// TODO Entry 18 of lbl_804225D8
s32 fn_801A7814(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    s32 score = 0;
    u8 trapped = fn_80181554(trainer, NULL, defender, NULL);
    Unk8048DFA8 *defenderTrainer = fn_801BF694(NULL, defender);
    u16 partySlot = 0;
    if (fn_801C116C(defenderTrainer, &partySlot) == NULL) {
        trapped = 1;
    }
    if (trapped == 0) {
        score = fn_8017F244(0, 10);
    }
    if (fn_8017EBC8(defender) & MON_CONDITION_POISON) {
        score = fn_8017F244(score, 10);
    }
    if (fn_8017EBC8(defender) & MON_CONDITION_TOXIC) {
        score = fn_8017F244(score, 15);
    }
    if (fn_8017EBC8(defender) & MON_CONDITION_BURN) {
        score = fn_8017F244(score, 10);
    }
    if (fn_80181700(defender) & MOVE_EFFECT_LEECH_SEED) {
        score = fn_8017F244(score, 10);
    }
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_CONFUSION) {
        score = fn_8017F244(score, 10);
    }
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_ATTRACT) {
        score = fn_8017F244(score, 10);
    }
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_CURSE) {
        score = fn_8017F244(score, 10);
    }
    if (fn_80181700(defender) & MOVE_EFFECT_PERISH_SONG) {
        score = fn_8017F244(score, 10);
    }
    if (fn_801804B8(trainer, attacker) == HOLD_EFFECT_EXTEND_TRAPPING) {
        score = fn_8017F244(score, 5);
    }
    if (trapped) {
        score = fn_8017F244(score, -40);
    }
    if (fn_80180618(trainer, defender, ABILITY_MAGIC_GUARD) == TRUE) {
        score = fn_8017F244(score, -5);
    }
    return score;
}

// TODO Entry 19 of lbl_804225D8
s32 fn_801A7A10(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8017CE00 *members[24];
    u16 moves[28];
    Unk8048DFB8 *allies[8];
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    u16 allyCount;
    u16 i;
    u16 j;
    u32 moveType = fn_8017F464(trainer, move, attacker);
    fn_801C05F0(NULL, trainer, members, TRUE, TRUE);
    allyCount = fn_801C03A0(lbl_8063F248, trainer, allies, TRUE, TRUE);
    fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    for (i = 0; i < allyCount; i++) {
        if (attacker != allies[i] && fn_801807FC(trainer, allies[i], TYPE_FLYING) == TRUE) {
            score = fn_8017F244(score, 20);
        }
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker != allies[i]) {
            s16 power = fn_8017F5C8(trainer, attacker, move);
            if (fn_801808E8(trainer, allies[i], moveType, power) == TYPE_EFFECTIVENESS_NOT_VERY) {
                score = fn_8017F244(score, 0);
            }
        }
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker != allies[i]) {
            u16 moveCount = fn_801810F4(trainer, allies[i], moves, NULL, 1);
            if (moveCount == 0) {
                continue;
            }
            for (j = 0; j < moveCount; j++) {
                if (moves[j] == MOVE_PROTECT || moves[j] == MOVE_DETECT || moves[j] == MOVE_ENDURE) {
                    score = fn_8017F244(score, 10);
                    break;
                }
            }
            if (j < moveCount) {
                break;
            }
        }
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_PROTECT, NULL) == TRUE ||
        fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_DETECT, NULL) == TRUE ||
        fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_ENDURE, NULL) == TRUE) {
        score = fn_8017F244(score, 70);
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker != allies[i] && (fn_8017EBB0(allies[i]) & VOLATILE_CONDITION_SUBSTITUTE)) {
            score = fn_8017F244(score, 50);
        }
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker != allies[i] && fn_80180618(trainer, allies[i], ABILITY_LEVITATE) == TRUE) {
            score = fn_8017F244(score, 20);
            break;
        }
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_FLY, NULL) == TRUE ||
        fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_BOUNCE, NULL) == TRUE ||
        fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_DIVE, NULL) == TRUE ||
        fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_SHADOW_FORCE, NULL) == TRUE) {
        score = fn_8017F244(score, 50);
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker != allies[i]) {
            u16 lastMove = fn_80181380(trainer, allies[i]);
            if (lastMove == MOVE_PROTECT || lastMove == MOVE_DETECT || lastMove == MOVE_ENDURE) {
                score = fn_8017F244(score, -30);
            }
        }
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker != allies[i]) {
            u16 hp = fn_80180A9C(trainer, allies[i]);
            if (hp <= fn_8019C308(trainer, attacker, move, allies[i], 0)) {
                score = fn_8017F244(score, -50);
            }
        }
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_ROOST, NULL) == TRUE) {
        score = fn_8017F244(score, -30);
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_DIG, NULL) == TRUE) {
        score = fn_8017F244(score, -50);
    }
    return score;
}

// TODO Entry 20 of lbl_804225D8
s32 fn_801A7F50(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *battlers[8];
    s32 score = 0;
    fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    if (fn_80180D1C(trainer, attacker, defender) > 0) {
        score = fn_8017F244(0, (u8)fn_8017F5C0(trainer, move) / 10);
        if (fn_8017EBC8(defender) & MON_CONDITION_POISON) {
            score = fn_8017F244(score, 10);
        }
        if (fn_8017EBC8(defender) & MON_CONDITION_TOXIC) {
            score = fn_8017F244(score, 15);
        }
        if (fn_80181700(defender) & MOVE_EFFECT_LEECH_SEED) {
            score = fn_8017F244(score, 10);
        }
        if (fn_8017EBB0(defender) & VOLATILE_CONDITION_CURSE) {
            score = fn_8017F244(score, 10);
        }
        if (fn_8017EBC8(defender) & MON_CONDITION_PARALYSIS) {
            score = fn_8017F244(score, 10);
        }
        if (fn_8017EBB0(defender) & VOLATILE_CONDITION_CONFUSION) {
            score = fn_8017F244(score, 10);
        }
        if (fn_8017EBB0(defender) & VOLATILE_CONDITION_ATTRACT) {
            score = fn_8017F244(score, 10);
        }
        if (fn_80181700(defender) & MOVE_EFFECT_PERISH_SONG) {
            score = fn_8017F244(score, 10);
        }
        if (fn_8017EBC8(defender) & MON_CONDITION_BURN) {
            score = fn_8017F244(score, 10);
        }
        if (fn_8017EBB0(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
            score = fn_8017F244(score, -5);
        }
        // The original tests Steadfast twice
        if (fn_80180618(trainer, defender, ABILITY_STEADFAST) == TRUE ||
            fn_80180618(trainer, defender, ABILITY_STEADFAST) == TRUE ||
            fn_80180618(trainer, defender, ABILITY_INNER_FOCUS) == TRUE) {
            score = fn_8017F244(score, -5);
        }
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_801804B8(trainer, attacker) == HOLD_EFFECT_PRIORITY_DOWN) {
        score = fn_8017F244(score, -10);
    }
    return score;
}

// TODO Entry 21 of lbl_804225D8
s32 fn_801A81DC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    s32 score = 0;
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE, attacker);
    if (fn_80180D1C(trainer, attacker, defender) > 0) {
        score = fn_8017F244(0, 10);
        if (fn_8017EBB0(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
            score = fn_8017F244(score, -10);
        }
        if (fn_80180618(trainer, defender, ABILITY_STEADFAST) == TRUE ||
            fn_80180618(trainer, defender, ABILITY_INNER_FOCUS) == TRUE ||
            fn_80180618(trainer, defender, ABILITY_SHIELD_DUST) == TRUE) {
            score = fn_8017F244(score, -5);
        }
    }
    if (fn_801804B8(trainer, attacker) == HOLD_EFFECT_CHARGE_SKIP) {
        score = fn_8017F244(score, 20);
    }
    if (fn_8017EB98(side) & SIDE_CONDITION_REFLECT) {
        score = fn_8017F244(score, 5);
    }
    if (fn_80180618(trainer, attacker, ABILITY_SUPER_LUCK) == TRUE ||
        fn_80180618(trainer, attacker, ABILITY_SNIPER) == TRUE) {
        score = fn_8017F244(score, 10);
    }
    score = fn_8017F244(score, -5);
    if ((fn_8017EB98(side) & SIDE_CONDITION_LUCKY_CHANT) ||
        fn_80180618(trainer, defender, ABILITY_SHELL_ARMOR) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_BATTLE_ARMOR) == TRUE) {
        score = fn_8017F244(score, -5);
    }
    if (fn_801804B8(trainer, attacker) == HOLD_EFFECT_PRIORITY_DOWN) {
        score = fn_8017F244(score, -10);
    }
    return score;
}

// TODO Entry 22 of lbl_804225D8
s32 fn_801A83D8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
s32 fn_801A8568(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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

// TODO Entry 24 of lbl_804225D8
s32 fn_801A86C4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    s32 score;
    s32 x;
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE, attacker);
    score = fn_8017F244(0, (u8)fn_8017F5C0(trainer, move) / 5);
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_801817F0(trainer, defender) == 0) {
        score = fn_8017F244(score, (u8)fn_8017F5C0(trainer, move) / -5);
    }
    if (fn_80180618(trainer, defender, ABILITY_CLEAR_BODY) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_SHIELD_DUST) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_WHITE_SMOKE) == TRUE) {
        score = fn_8017F244(score, (u8)fn_8017F5C0(trainer, move) / -5);
    }
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
        x = (u8)fn_8017F5C0(trainer, move) / -5;
        score = fn_8017F244(score, x);
        score = fn_8017F244(score, x);
    }
    if (fn_8017EB98(side) & SIDE_CONDITION_MIST) {
        score = fn_8017F244(score, -5);
    }
    return score;
}

// TODO Entry 25 of lbl_804225D8
s32 fn_801A8868(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *battlers[8];
    s32 score;
    u16 battlerCount = fn_801C03A0(lbl_8063F248, trainer, battlers, TRUE, TRUE);
    u16 i;
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE, attacker);
    score = fn_8017F244(0, (u8)fn_8017F5C0(trainer, move) / 5);
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_8017EBC8(defender) & MON_CONDITION_PARALYSIS) {
        score = fn_8017F244(score, -10);
    }
    if (fn_80181850(trainer, defender) == 0) {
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
    for (i = 0; i < battlerCount; i++) {
        if (battlers[i] != NULL && fn_80180D1C(trainer, defender, battlers[i]) > 0) {
            break;
        }
    }
    if (i >= battlerCount) {
        score = fn_8017F244(score, -5);
    }
    if (fn_8018E388(lbl_8063F248) & FIELD_CONDITION_TRICK_ROOM) {
        score = fn_8017F244(score, -10);
    }
    if (fn_8017EB98(side) & SIDE_CONDITION_MIST) {
        score = fn_8017F244(score, -5);
    }
    return score;
}

// TODO Entry 26 of lbl_804225D8
s32 fn_801A8A8C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *allies[8];
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE, attacker);
    fn_801C03A0(lbl_8063F248, trainer, allies, TRUE, TRUE);
    fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    if (fn_80180D1C(trainer, defender, attacker) > 0) {
        score = fn_8017F244(0, 20);
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80181850(trainer, defender) == 0) {
        score = fn_8017F244(score, -30);
    }
    if (fn_80180618(trainer, defender, ABILITY_CLEAR_BODY) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_SHIELD_DUST) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_WHITE_SMOKE) == TRUE) {
        score = fn_8017F244(score, -10);
    }
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
        score = fn_8017F244(score, -10);
    }
    if (fn_8018E388(lbl_8063F248) & FIELD_CONDITION_TRICK_ROOM) {
        score = fn_8017F244(score, -20);
    }
    if (fn_8017EB98(side) & SIDE_CONDITION_MIST) {
        score = fn_8017F244(score, -20);
    }
    return score;
}

// TODO Entry 27 of lbl_804225D8
s32 fn_801A8C40(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *allies[8];
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE, attacker);
    u16 allyCount = fn_801C03A0(lbl_8063F248, trainer, allies, TRUE, TRUE);
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u16 i;
    u16 j;
    for (i = 0; i < opponentCount; i++) {
        Unk8048DFB8 *opponent = opponents[i];
        if (opponent != NULL) {
            for (j = 0; j < allyCount; j++) {
                if (allies[j] != NULL && fn_80180D1C(trainer, opponent, allies[j]) > 0) {
                    score = fn_8017F244(score, 5);
                }
            }
        }
    }
    if (BattleSystem_GetBattleType(fn_803AC828()) & BATTLE_TYPE_DOUBLES) {
        score = fn_8017F244(score, 0);
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    for (i = 0; i < allyCount; i++) {
        if (allies[i] != NULL && fn_80180D1C(trainer, defender, allies[i]) < 0) {
            break;
        }
    }
    if (i < allyCount) {
        score = fn_8017F244(score, 0);
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_80180618(trainer, opponents[i], ABILITY_CLEAR_BODY) == TRUE ||
            fn_80180618(trainer, opponents[i], ABILITY_SHIELD_DUST) == TRUE ||
            fn_80180618(trainer, opponents[i], ABILITY_WHITE_SMOKE) == TRUE) {
            score = fn_8017F244(score, -20);
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_8017EBB0(opponents[i]) & VOLATILE_CONDITION_SUBSTITUTE) {
            score = fn_8017F244(score, -20);
        }
    }
    if (fn_8018E388(lbl_8063F248) & FIELD_CONDITION_TRICK_ROOM) {
        score = fn_8017F244(score, -20);
    }
    if (fn_8017EB98(side) & SIDE_CONDITION_MIST) {
        score = fn_8017F244(score, -20);
    }
    return score;
}

// TODO Entry 28 of lbl_804225D8
s32 fn_801A8EFC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
s32 fn_801A9040(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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

// TODO Entry 30 of lbl_804225D8
s32 fn_801A919C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *battlers[8];
    u16 knownMove;
    s32 score;
    s32 x;
    u8 count;
    u16 battlerCount = fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE, attacker);
    u16 i;
    u32 j;
    x = (u8)fn_8017F5C0(trainer, move) / 5;
    score = fn_8017F244(0, x);
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80181858(trainer, defender) == 0) {
        score = fn_8017F244(score, -5);
    }
    if (fn_80180618(trainer, defender, ABILITY_CLEAR_BODY) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_SHIELD_DUST) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_WHITE_SMOKE) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_KEEN_EYE) == TRUE) {
        score = fn_8017F244(score, x);
    }
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
        score = fn_8017F244(score, -5);
    }
    if (fn_80180618(trainer, attacker, ABILITY_NO_GUARD) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_NO_GUARD) == TRUE) {
        score = fn_8017F244(score, -5);
    }
    count = 0;
    for (i = 0; i < battlerCount; i++) {
        for (j = 0; j < 28; j++) {
            if (fn_80182624(trainer, battlers[i], &knownMove, j) == 1 &&
                (lbl_8063CE34._58.fn_803975B4(knownMove) == 2 || lbl_8063CE34._58.fn_803975B4(knownMove) == 189)) {
                count++;
            }
        }
    }
    score = fn_8017F244(score, count * -5);
    count = 0;
    for (i = 0; i < battlerCount; i++) {
        for (j = 0; j < 28; j++) {
            if (fn_80182624(trainer, battlers[i], &knownMove, j) == 2 &&
                (lbl_8063CE34._58.fn_803975B4(knownMove) == 2 || lbl_8063CE34._58.fn_803975B4(knownMove) == 189)) {
                count++;
            }
        }
    }
    score = fn_8017F244(score, count * -10);
    if (fn_8017EB98(side) & SIDE_CONDITION_MIST) {
        score = fn_8017F244(score, -5);
    }
    return score;
}

// TODO Entry 31 of lbl_804225D8
s32 fn_801A94C8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *battlers[8];
    u16 knownMove;
    s32 score;
    u16 battlerCount = fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE, attacker);
    u16 i;
    u32 j;
    u8 count;
    score = fn_8017F244(0, 10);
    if (fn_80181858(trainer, defender) == 0) {
        score = fn_8017F244(score, -30);
    }
    if (fn_80180618(trainer, defender, ABILITY_CLEAR_BODY) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_SHIELD_DUST) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_WHITE_SMOKE) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_KEEN_EYE) == TRUE) {
        score = fn_8017F244(score, -20);
    }
    if (fn_80181858(trainer, defender) <= 4) {
        score = fn_8017F244(score, -20);
    }
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
        score = fn_8017F244(score, -10);
    }
    if (fn_80180618(trainer, attacker, ABILITY_NO_GUARD) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_NO_GUARD) == TRUE) {
        score = fn_8017F244(score, -20);
    }
    if (fn_8017EB98(side) & SIDE_CONDITION_MIST) {
        score = fn_8017F244(score, -10);
    }
    count = 0;
    for (i = 0; i < battlerCount; i++) {
        for (j = 0; j < 28; j++) {
            if (fn_80182624(trainer, battlers[i], &knownMove, j) == 1 &&
                (lbl_8063CE34._58.fn_803975B4(knownMove) == 2 || lbl_8063CE34._58.fn_803975B4(knownMove) == 189)) {
                count++;
            }
        }
    }
    score = fn_8017F244(score, count * -5);
    count = 0;
    for (i = 0; i < battlerCount; i++) {
        for (j = 0; j < 28; j++) {
            if (fn_80182624(trainer, battlers[i], &knownMove, j) == 2 &&
                (lbl_8063CE34._58.fn_803975B4(knownMove) == 2 || lbl_8063CE34._58.fn_803975B4(knownMove) == 189)) {
                count++;
            }
        }
    }
    return fn_8017F244(score, count * -10);
}

// TODO Entry 32 of lbl_804225D8
s32 fn_801A97C4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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

// TODO Entry 33 of lbl_804225D8
s32 fn_801A991C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *battlers[8];
    u8 weather = fn_80181718(trainer, NULL, 1);
    s32 score;
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE, attacker);
    fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    score = fn_8017F244(0, (u8)fn_8017F5C0(trainer, move) / 5);
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_8017EBC8(defender) & MON_CONDITION_FREEZE) {
        score = fn_8017F244(score, -30);
    }
    if (fn_80180B9C(trainer, defender) == FALSE || fn_80180618(trainer, defender, ABILITY_WATER_VEIL) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_SHIELD_DUST) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_GUTS) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_QUICK_FEET) == TRUE) {
        score = fn_8017F244(score, -5);
    }
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
        score = fn_8017F244(score, -2);
    }
    if (fn_80180618(trainer, defender, ABILITY_MAGIC_GUARD) == TRUE) {
        score = fn_8017F244(score, -3);
    }
    if (fn_8017EB98(side) & SIDE_CONDITION_SAFEGUARD) {
        score = fn_8017F244(score, -5);
    }
    if ((fn_80180618(trainer, defender, ABILITY_LEAF_GUARD) == TRUE && weather == BATTLE_WEATHER_SUNNY) ||
        (fn_80180618(trainer, defender, ABILITY_HYDRATION) == TRUE && weather == BATTLE_WEATHER_RAINING)) {
        score = fn_8017F244(score, -5);
    }
    return score;
}

// TODO Entry 34 of lbl_804225D8
s32 fn_801A9B50(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    s32 score = 0;
    u8 trapped = fn_80181554(trainer, NULL, defender, NULL);
    Unk8048DFA8 *defenderTrainer = fn_801BF694(NULL, defender);
    u16 partySlot = 0;
    if (fn_801C116C(defenderTrainer, &partySlot) == NULL) {
        trapped = 1;
    }
    if (trapped == 0) {
        score = fn_8017F244(0, 10);
    }
    if (fn_8017EBC8(defender) & MON_CONDITION_POISON) {
        score = fn_8017F244(score, 10);
    }
    if (fn_8017EBC8(defender) & MON_CONDITION_TOXIC) {
        score = fn_8017F244(score, 15);
    }
    if (fn_8017EBC8(defender) & MON_CONDITION_BURN) {
        score = fn_8017F244(score, 10);
    }
    if (fn_80181700(defender) & MOVE_EFFECT_LEECH_SEED) {
        score = fn_8017F244(score, 10);
    }
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_CONFUSION) {
        score = fn_8017F244(score, 10);
    }
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_ATTRACT) {
        score = fn_8017F244(score, 10);
    }
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_CURSE) {
        score = fn_8017F244(score, 10);
    }
    if (fn_80181700(defender) & MOVE_EFFECT_PERISH_SONG) {
        score = fn_8017F244(score, 10);
    }
    if (fn_801804B8(trainer, attacker) == HOLD_EFFECT_EXTEND_TRAPPING) {
        score = fn_8017F244(score, 10);
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_8017EBC8(defender) & MON_CONDITION_FREEZE) {
        score = fn_8017F244(score, -20);
    }
    if (trapped) {
        score = fn_8017F244(score, -5);
    }
    if (fn_80180618(trainer, defender, ABILITY_MAGIC_GUARD) == TRUE) {
        score = fn_8017F244(score, -3);
    }
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
        score = fn_8017F244(score, -10);
    }
    return score;
}

// TODO Entry 35 of lbl_804225D8
s32 fn_801A9DC0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *battlers[8];
    u8 weather;
    s32 score = 0;
    Unk8017CDD8 *side;
    weather = fn_80181718(trainer, NULL, 1);
    fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE, attacker);
    if (fn_8017EBC8(attacker) & MON_CONDITION_FREEZE) {
        score = fn_8017F244(0, 50);
    }
    score = fn_8017F244(score, (u8)fn_8017F5C0(trainer, move) / 5);
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_8017EBC8(defender) & MON_CONDITION_FREEZE) {
        score = fn_8017F244(score, -30);
    }
    if (fn_80180B9C(trainer, defender) == FALSE || fn_80180618(trainer, defender, ABILITY_WATER_VEIL) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_SHIELD_DUST) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_MAGIC_GUARD) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_GUTS) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_QUICK_FEET) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_FLASH_FIRE) == TRUE ||
        fn_801807FC(trainer, defender, TYPE_FIRE) == TRUE) {
        score = fn_8017F244(score, -5);
    }
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
        score = fn_8017F244(score, -5);
    }
    if (fn_8017EB98(side) & SIDE_CONDITION_SAFEGUARD) {
        score = fn_8017F244(score, -5);
    }
    if ((fn_80180618(trainer, defender, ABILITY_LEAF_GUARD) == TRUE && weather == BATTLE_WEATHER_SUNNY) ||
        (fn_80180618(trainer, defender, ABILITY_HYDRATION) == TRUE && weather == BATTLE_WEATHER_RAINING)) {
        score = fn_8017F244(score, -5);
    }
    return score;
}

// TODO Entry 36 of lbl_804225D8
s32 fn_801AA038(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    u8 weather = fn_80181718(trainer, NULL, 1);
    s32 score;
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE, attacker);
    score = fn_8017F244(0, 5);
    score = fn_8017F244(score, 2);
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_8017EB98(side) & SIDE_CONDITION_REFLECT) {
        score = fn_8017F244(score, 5);
    }
    if (fn_80180618(trainer, attacker, ABILITY_SUPER_LUCK) == TRUE ||
        fn_80180618(trainer, attacker, ABILITY_SNIPER) == TRUE) {
        score = fn_8017F244(score, 10);
    }
    if (fn_8017EBC8(defender) & MON_CONDITION_FREEZE) {
        score = fn_8017F244(score, -20);
    }
    if (fn_80180B9C(trainer, defender) == FALSE || fn_80180618(trainer, defender, ABILITY_WATER_VEIL) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_SHIELD_DUST) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_MAGIC_GUARD) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_GUTS) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_QUICK_FEET) == TRUE ||
        fn_801807FC(trainer, defender, TYPE_FIRE) == TRUE) {
        score = fn_8017F244(score, -2);
    }
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
        score = fn_8017F244(score, -2);
    }
    if ((fn_8017EB98(side) & SIDE_CONDITION_LUCKY_CHANT) ||
        fn_80180618(trainer, defender, ABILITY_SHELL_ARMOR) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_BATTLE_ARMOR) == TRUE) {
        score = fn_8017F244(score, -5);
    }
    if (fn_8017EB98(side) & SIDE_CONDITION_SAFEGUARD) {
        score = fn_8017F244(score, -2);
    }
    if ((fn_80180618(trainer, defender, ABILITY_LEAF_GUARD) == TRUE && weather == BATTLE_WEATHER_SUNNY) ||
        (fn_80180618(trainer, defender, ABILITY_HYDRATION) == TRUE && weather == BATTLE_WEATHER_RAINING)) {
        score = fn_8017F244(score, -2);
    }
    return score;
}

// TODO Entry 37 of lbl_804225D8
s32 fn_801AA2FC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8017CE00 *members[24];
    Unk8048DFB8 *battlers[8];
    s32 score;
    u16 i;
    u8 weather;
    u16 memberCount;
    u32 found;
    Unk8017CDD8 *side;
    weather = fn_80181718(trainer, NULL, 1);
    side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE, attacker);
    fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    memberCount = fn_801C05F0(NULL, trainer, members, TRUE, TRUE);
    score = fn_8017F244(0, (u8)fn_8017F5C0(trainer, move) / 3);
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    found = 0;
    for (i = 0; i < memberCount; i++) {
        if ((defender == NULL ? NULL : defender->_004) != members[i] &&
            (fn_801AA548(members[i]) & MON_CONDITION_FREEZE)) {
            found = 1;
            break;
        }
    }
    if (found || weather == BATTLE_WEATHER_SUNNY) {
        score = fn_8017F244(score, -3);
    }
    if (fn_80180B9C(trainer, defender) == FALSE || fn_801807FC(trainer, defender, TYPE_ICE) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_MAGMA_ARMOR) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_SHIELD_DUST) == TRUE) {
        score = fn_8017F244(score, -3);
    }
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
        score = fn_8017F244(score, -3);
    }
    if (fn_8017EB98(side) & SIDE_CONDITION_SAFEGUARD) {
        score = fn_8017F244(score, -3);
    }
    if (fn_80180618(trainer, defender, ABILITY_HYDRATION) == TRUE && weather == BATTLE_WEATHER_RAINING) {
        score = fn_8017F244(score, -2);
    }
    return score;
}

// TODO Entry 38 of lbl_804225D8
s32 fn_801AA57C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    u8 weather = fn_80181718(trainer, NULL, 1);
    s32 score;
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE, attacker);
    score = fn_8017F244(0, (u8)fn_8017F5C0(trainer, move) / 5);
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80180B9C(trainer, defender) == FALSE || fn_80180618(trainer, defender, ABILITY_LIMBER) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_SHIELD_DUST) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_GUTS) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_QUICK_FEET) == TRUE) {
        score = fn_8017F244(score, -5);
    }
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
        score = fn_8017F244(score, -5);
    }
    if (fn_8018E388(lbl_8063F248) & FIELD_CONDITION_TRICK_ROOM) {
        score = fn_8017F244(score, -5);
    }
    if (fn_8017EB98(side) & SIDE_CONDITION_SAFEGUARD) {
        score = fn_8017F244(score, -5);
    }
    if ((fn_80180618(trainer, defender, ABILITY_LEAF_GUARD) == TRUE && weather == BATTLE_WEATHER_SUNNY) ||
        (fn_80180618(trainer, defender, ABILITY_HYDRATION) == TRUE && weather == BATTLE_WEATHER_RAINING)) {
        score = fn_8017F244(score, -2);
    }
    return score;
}

// TODO Entry 39 of lbl_804225D8
s32 fn_801AA770(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *allies[8];
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    u8 battler;
    u8 weather;
    u16 opponentCount;
    Unk8017CDD8 *side;
    u16 allyCount;
    u8 j;
    u16 i;
    u32 found;
    fn_8017D100(lbl_8063F24C);
    battler = fn_8017E954(attacker);
    weather = fn_80181718(trainer, NULL, 1);
    opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE, attacker);
    allyCount = fn_801C03A0(lbl_8063F248, trainer, allies, TRUE, TRUE);
    for (j = 0; j < allyCount; j++) {
        if (allies[j] != NULL && fn_80180D1C(trainer, defender, allies[j]) > 0) {
            break;
        }
    }
    // Does not match yet: the original tests i, which is not set yet, instead of j. The compiler warns about it.
    if (j < allyCount) {
        score = fn_8017F244(0, 10);
    }
    if ((fn_80181700(defender) & MOVE_EFFECT_LOCK_ON) && battler == fn_801AAB28(defender)) {
        score = fn_8017F244(score, 20);
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80180618(trainer, attacker, ABILITY_NO_GUARD) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_NO_GUARD) == TRUE) {
        score = fn_8017F244(score, 20);
    }
    score = fn_8017F244(score, 10);
    if (fn_80180B9C(trainer, defender) == FALSE || fn_80180618(trainer, defender, ABILITY_LIMBER) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_SHIELD_DUST) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_GUTS) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_QUICK_FEET) == TRUE) {
        score = fn_8017F244(score, -10);
    }
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
        score = fn_8017F244(score, -10);
    }
    if ((fn_80180618(trainer, defender, ABILITY_LEAF_GUARD) == TRUE && weather == BATTLE_WEATHER_SUNNY) ||
        (fn_80180618(trainer, defender, ABILITY_HYDRATION) == TRUE && weather == BATTLE_WEATHER_RAINING)) {
        score = fn_8017F244(score, -3);
    }
    found = 0;
    for (i = 0; i < allyCount; i++) {
        if (attacker != allies[i] && fn_80180618(trainer, allies[i], ABILITY_LIGHTNING_ROD) == TRUE) {
            found = 1;
            break;
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_80180618(trainer, opponents[i], ABILITY_LIGHTNING_ROD) == TRUE) {
            found = 1;
            break;
        }
    }
    if (found) {
        score = fn_8017F244(score, -200);
    }
    if (fn_8017EB98(side) & SIDE_CONDITION_SAFEGUARD) {
        score = fn_8017F244(score, -10);
    }
    if (fn_8018E388(lbl_8063F248) & FIELD_CONDITION_TRICK_ROOM) {
        score = fn_8017F244(score, -20);
    }
    return score;
}

// TODO Entry 40 of lbl_804225D8
s32 fn_801AAB48(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
s32 fn_801AAD20(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8017CE00 *members[24];
    u16 memberCount = fn_801C05F0(NULL, trainer, members, TRUE, TRUE);
    s32 effectChance = (u8)fn_8017F5C0(trainer, move);
    s32 score = fn_8017F244(0, effectChance / 2);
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

// TODO Entry 42 of lbl_804225D8
s32 fn_801AAE50(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    s32 score = 0;
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(0, 30);
    }
    if (fn_80180618(trainer, attacker, ABILITY_TRUANT) == TRUE) {
        score = fn_8017F244(score, 15);
    }
    return fn_8017F244(score, -5);
}

// TODO Entry 43 of lbl_804225D8
s32 fn_801AAEF0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    u8 weather = fn_80181718(trainer, NULL, 1);
    s32 score;
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE, attacker);
    score = fn_8017F244(0, (u8)fn_8017F5C0(trainer, move) / 5);
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80180B9C(trainer, defender) == FALSE || fn_80180618(trainer, defender, ABILITY_IMMUNITY) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_SHIELD_DUST) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_POISON_HEAL) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_MAGIC_GUARD) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_GUTS) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_QUICK_FEET) == TRUE ||
        fn_801807FC(trainer, defender, TYPE_POISON) == TRUE) {
        score = fn_8017F244(score, (u8)fn_8017F5C0(trainer, move) / -5);
    }
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
        score = fn_8017F244(score, -5);
    }
    if ((fn_80180618(trainer, defender, ABILITY_LEAF_GUARD) == TRUE && weather == BATTLE_WEATHER_SUNNY) ||
        (fn_80180618(trainer, defender, ABILITY_HYDRATION) == TRUE && weather == BATTLE_WEATHER_RAINING)) {
        score = fn_8017F244(score, -3);
    }
    if (fn_8017EB98(side) & SIDE_CONDITION_SAFEGUARD) {
        score = fn_8017F244(score, -5);
    }
    return score;
}

// TODO Entry 44 of lbl_804225D8
s32 fn_801AB120(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    u8 weather = fn_80181718(trainer, NULL, 1);
    s32 score;
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE, attacker);
    score = fn_8017F244(0, 2);
    score = fn_8017F244(score, 5);
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_8017EB98(side) & SIDE_CONDITION_REFLECT) {
        score = fn_8017F244(score, 5);
    }
    if (fn_80180B9C(trainer, defender) == FALSE || fn_80180618(trainer, defender, ABILITY_IMMUNITY) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_SHIELD_DUST) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_POISON_HEAL) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_MAGIC_GUARD) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_GUTS) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_QUICK_FEET) == TRUE ||
        fn_801807FC(trainer, defender, TYPE_POISON) == TRUE) {
        score = fn_8017F244(score, -2);
    }
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
        score = fn_8017F244(score, -2);
    }
    if ((fn_8017EB98(side) & SIDE_CONDITION_LUCKY_CHANT) ||
        fn_80180618(trainer, defender, ABILITY_SHELL_ARMOR) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_BATTLE_ARMOR) == TRUE) {
        score = fn_8017F244(score, -5);
    }
    if ((fn_80180618(trainer, defender, ABILITY_LEAF_GUARD) == TRUE && weather == BATTLE_WEATHER_SUNNY) ||
        (fn_80180618(trainer, defender, ABILITY_HYDRATION) == TRUE && weather == BATTLE_WEATHER_RAINING)) {
        score = fn_8017F244(score, -3);
    }
    if (fn_8017EB98(side) & SIDE_CONDITION_SAFEGUARD) {
        score = fn_8017F244(score, -2);
    }
    return score;
}

// TODO Entry 45 of lbl_804225D8
s32 fn_801AB39C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    u8 weather = fn_80181718(trainer, NULL, 1);
    s32 score;
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE, attacker);
    score = fn_8017F244(0, 5);
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80180B9C(trainer, defender) == FALSE || fn_80180618(trainer, defender, ABILITY_IMMUNITY) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_SHIELD_DUST) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_POISON_HEAL) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_MAGIC_GUARD) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_GUTS) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_QUICK_FEET) == TRUE ||
        fn_801807FC(trainer, defender, TYPE_POISON) == TRUE) {
        score = fn_8017F244(score, -5);
    }
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
        score = fn_8017F244(score, -5);
    }
    if ((fn_80180618(trainer, defender, ABILITY_LEAF_GUARD) == TRUE && weather == BATTLE_WEATHER_SUNNY) ||
        (fn_80180618(trainer, defender, ABILITY_HYDRATION) == TRUE && weather == BATTLE_WEATHER_RAINING)) {
        score = fn_8017F244(score, -3);
    }
    if (fn_8017EB98(side) & SIDE_CONDITION_SAFEGUARD) {
        score = fn_8017F244(score, -5);
    }
    return score;
}

// TODO Entry 46 of lbl_804225D8
s32 fn_801AB5A0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    u8 weather = fn_80181718(trainer, NULL, 1);
    s32 score;
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE, attacker);
    score = fn_8017F244(0, 5);
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80180B9C(trainer, defender) == FALSE) {
        score = fn_8017F244(score, -5);
    }
    if (fn_80180618(trainer, defender, ABILITY_SHIELD_DUST) == TRUE) {
        score = fn_8017F244(score, -5);
    }
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
        score = fn_8017F244(score, -5);
    }
    if ((fn_80180618(trainer, defender, ABILITY_LEAF_GUARD) == TRUE && weather == BATTLE_WEATHER_SUNNY) ||
        (fn_80180618(trainer, defender, ABILITY_HYDRATION) == TRUE && weather == BATTLE_WEATHER_RAINING)) {
        score = fn_8017F244(score, -5);
    }
    if (fn_8017EB98(side) & SIDE_CONDITION_SAFEGUARD) {
        score = fn_8017F244(score, -5);
    }
    return score;
}

// TODO Entry 47 of lbl_804225D8
s32 fn_801AB724(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
s32 fn_801AB820(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
s32 fn_801AB8F8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
s32 fn_801AB9AC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
s32 fn_801ABA9C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
s32 fn_801ABB68(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
s32 fn_801ABC34(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
s32 fn_801ABCD8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    s32 score = fn_8017F244(0, (u8)fn_8017F5C0(trainer, move) / 5);
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_801817D0(trainer, attacker) >= 12) {
        score = fn_8017F244(score, (u8)fn_8017F5C0(trainer, move) / -5);
    }
    return score;
}

// TODO Entry 55 of lbl_804225D8
s32 fn_801ABDA4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    s32 score = fn_8017F244(0, 10);
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    return score;
}

// TODO Entry 56 of lbl_804225D8
s32 fn_801ABE1C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
s32 fn_801ABEF0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    u8 terrain = fn_801ABF54(lbl_8063F24C);
    if (terrain == 8 || terrain == 6 || terrain == 2 || terrain == 3) {
        return fn_8017F244(0, 20);
    }
    return fn_8017F244(0, 10);
}

// TODO Entry 58 of lbl_804225D8
s32 fn_801ABF6C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    u16 calledMove = fn_803D5004(fn_801ABF54(lbl_8063F24C));
    if (calledMove != move) {
        return fn_8019BEC4(trainer, attacker, calledMove, defender);
    }
    return 0;
}

// TODO Entry 59 of lbl_804225D8
s32 fn_801ABFDC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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

// TODO Entry 60 of lbl_804225D8
s32 fn_801AC0E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *battlers[8];
    u16 partySlot;
    s32 score = 0;
    u16 battlerCount = fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    u16 i;
    u8 trapped;
    for (i = 0; i < battlerCount; i++) {
        if (fn_8017EBC8(battlers[i]) & MON_CONDITION_POISON) {
            score = fn_8017F244(0, 10);
            break;
        }
    }
    for (i = 0; i < battlerCount; i++) {
        if (fn_8017EBC8(battlers[i]) & MON_CONDITION_TOXIC) {
            score = fn_8017F244(score, 15);
            break;
        }
    }
    for (i = 0; i < battlerCount; i++) {
        if (fn_8017EBC8(battlers[i]) & MON_CONDITION_BURN) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    for (i = 0; i < battlerCount; i++) {
        if (fn_80181700(battlers[i]) & MOVE_EFFECT_LEECH_SEED) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    for (i = 0; i < battlerCount; i++) {
        if (fn_8017EBB0(battlers[i]) & VOLATILE_CONDITION_CONFUSION) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    for (i = 0; i < battlerCount; i++) {
        if (fn_8017EBB0(battlers[i]) & VOLATILE_CONDITION_ATTRACT) {
            score = fn_8017F244(score, 20);
            break;
        }
    }
    for (i = 0; i < battlerCount; i++) {
        if (fn_8017EBB0(battlers[i]) & VOLATILE_CONDITION_CURSE) {
            score = fn_8017F244(score, 20);
            break;
        }
    }
    for (i = 0; i < battlerCount; i++) {
        if (fn_80181700(battlers[i]) & MOVE_EFFECT_PERISH_SONG) {
            score = fn_8017F244(score, 20);
            break;
        }
    }
    for (i = 0; i < battlerCount; i++) {
        if (fn_80181700(battlers[i]) & MOVE_EFFECT_YAWN) {
            score = fn_8017F244(score, 20);
            break;
        }
    }
    for (i = 0; i < battlerCount; i++) {
        if (fn_801AC4CC(battlers[i]) != 0) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    for (i = 0; i < battlerCount; i++) {
        if (fn_801AC4E8(battlers[i]) != 0) {
            score = fn_8017F244(score, 5);
            break;
        }
    }
    for (i = 0; i < battlerCount; i++) {
        Unk8048DFA8 *battlerTrainer;
        trapped = fn_80181554(trainer, NULL, battlers[i], NULL);
        battlerTrainer = fn_801BF694(NULL, battlers[i]);
        partySlot = 0;
        if (fn_801C116C(battlerTrainer, &partySlot) == NULL) {
            trapped = 1;
        }
        if (trapped) {
            score = fn_8017F244(score, -10);
            break;
        }
    }
    return score;
}

// TODO Entry 61 of lbl_804225D8
s32 fn_801AC504(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
s32 fn_801AC590(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
s32 fn_801AC6B4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
s32 fn_801AC78C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
    if (fn_80180618(trainer, attacker, ABILITY_HYDRATION) == TRUE && (weather & BATTLE_WEATHER_RAINING)) {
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

// TODO Entry 65 of lbl_804225D8
s32 fn_801AC900(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8017CE00 *members[24];
    Unk8017CE00 *opposingMembers[24];
    Unk8048DFB8 *opponents[8];
    Unk8048DFB8 *allies[8];
    s32 score = 0;
    u8 weather = fn_80181718(trainer, NULL, TRUE);
    u16 opposingMemberCount = fn_801C05F0(NULL, trainer, opposingMembers, FALSE, TRUE);
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u16 allyCount = fn_801C03A0(lbl_8063F248, trainer, allies, TRUE, TRUE);
    u16 i;
    fn_801C05F0(NULL, trainer, members, TRUE, TRUE);
    if (fn_80180B9C(trainer, defender) == TRUE) {
        score = fn_8017F244(score, 10);
    }
    for (i = 0; i < allyCount; i++) {
        if (fn_80182350(trainer, allies[i], MOVE_NIGHTMARE) == 2 ||
            fn_80182350(trainer, allies[i], MOVE_DREAM_EATER) == 2) {
            score = fn_8017F244(score, 5);
            break;
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    for (i = 0; i < opposingMemberCount; i++) {
        if (fn_801AA548(opposingMembers[i]) & MON_CONDITION_SLEEP) {
            score = fn_8017F244(score, -200);
            break;
        }
    }
    for (i = 0; i < 14; i++) {
        if (fn_801C06CC(NULL, trainer, TRUE, TRUE, lbl_80421812[i], defender) == TRUE) {
            score = fn_8017F244(score, -100);
            break;
        }
    }
    if ((fn_80180618(trainer, defender, ABILITY_LEAF_GUARD) == TRUE && weather == BATTLE_WEATHER_SUNNY) ||
        (fn_80180618(trainer, defender, ABILITY_HYDRATION) == TRUE && weather == BATTLE_WEATHER_RAINING)) {
        score = fn_8017F244(score, -10);
    }
    return score;
}

// TODO Entry 66 of lbl_804225D8
s32 fn_801ACB94(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8017CE00 *members[24];
    Unk8017CE00 *opposingMembers[24];
    u16 moves[28];
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    u8 weather = fn_80181718(trainer, NULL, FALSE);
    u16 opposingMemberCount = fn_801C05F0(NULL, trainer, opposingMembers, FALSE, TRUE);
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u16 memberCount = fn_801C05F0(NULL, trainer, members, TRUE, TRUE);
    u8 weatherBallCount;
    BOOL hasCastform;
    s32 weatherBallScore;
    u16 i;
    u16 j;
    if (weather != BATTLE_WEATHER_RAINING) {
        score = fn_8017F244(score, 30);
    }
    for (i = 0; i < memberCount; i++) {
        if (fn_8017FC1C(trainer, members[i], TYPE_WATER) == TRUE ||
            fn_8017FB0C(trainer, members[i], ABILITY_SWIFT_SWIM) == TRUE ||
            fn_8017FB0C(trainer, members[i], ABILITY_RAIN_DISH) == TRUE ||
            fn_8017FB0C(trainer, members[i], ABILITY_HYDRATION) == TRUE ||
            fn_8017FB0C(trainer, members[i], ABILITY_DRY_SKIN) == TRUE) {
            score = fn_8017F244(score, 5);
        }
    }
    hasCastform = FALSE;
    for (i = 0, weatherBallCount = 1; i < memberCount; i++) {
        u16 moveCount;
        if (fn_8017FE6C(trainer, members[i]) == SPECIES_CASTFORM) {
            hasCastform = TRUE;
            continue;
        }
        moveCount = fn_80180ED4(trainer, members[i], moves, NULL, 1);
        if (moveCount == 0) {
            continue;
        }
        for (j = 0; j < moveCount; j++) {
            if (moves[j] == MOVE_WEATHER_BALL) {
                weatherBallCount++;
                break;
            }
        }
    }
    weatherBallScore = hasCastform ? 5 : weatherBallCount * 5;
    if (weatherBallScore != 0) {
        score = fn_8017F244(score, weatherBallScore);
    }
    if (fn_801804B8(trainer, attacker) == HOLD_EFFECT_EXTEND_RAIN) {
        score = fn_8017F244(score, 5);
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    if (weather == BATTLE_WEATHER_RAINING) {
        score = fn_8017F244(score, 0);
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_RAIN_DANCE, NULL) == TRUE) {
        score = fn_8017F244(score, -40);
    }
    for (i = 0; i < opposingMemberCount; i++) {
        if (fn_8017FB0C(trainer, opposingMembers[i], ABILITY_CLOUD_NINE) == TRUE ||
            fn_8017FB0C(trainer, opposingMembers[i], ABILITY_AIR_LOCK) == TRUE) {
            score = fn_8017F244(score, -60);
            break;
        }
    }
    return score;
}

// TODO Entry 67 of lbl_804225D8
s32 fn_801ACEFC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8017CE00 *members[24];
    Unk8017CE00 *opposingMembers[24];
    u16 moves[28];
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    u8 weather = fn_80181718(trainer, NULL, FALSE);
    u16 opposingMemberCount = fn_801C05F0(NULL, trainer, opposingMembers, FALSE, TRUE);
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u16 memberCount = fn_801C05F0(NULL, trainer, members, TRUE, TRUE);
    u8 weatherBallCount;
    BOOL hasCastform;
    s32 weatherBallScore;
    u16 i;
    u16 j;
    if (weather != BATTLE_WEATHER_SUNNY) {
        score = fn_8017F244(score, 30);
    }
    for (i = 0; i < memberCount; i++) {
        if (fn_8017FC1C(trainer, members[i], TYPE_FIRE) == TRUE ||
            fn_8017FC1C(trainer, members[i], TYPE_GRASS) == TRUE ||
            fn_8017FB0C(trainer, members[i], ABILITY_CHLOROPHYLL) == TRUE ||
            fn_8017FB0C(trainer, members[i], ABILITY_SOLAR_POWER) == TRUE ||
            fn_8017FB0C(trainer, members[i], ABILITY_LEAF_GUARD) == TRUE ||
            fn_8017FB0C(trainer, members[i], ABILITY_FLOWER_GIFT) == TRUE) {
            score = fn_8017F244(score, 10);
        }
    }
    hasCastform = FALSE;
    for (i = 0, weatherBallCount = 1; i < memberCount; i++) {
        u16 moveCount;
        if (fn_8017FE6C(trainer, members[i]) == SPECIES_CASTFORM) {
            hasCastform = TRUE;
            continue;
        }
        moveCount = fn_80180ED4(trainer, members[i], moves, NULL, 1);
        if (moveCount == 0) {
            continue;
        }
        for (j = 0; j < moveCount; j++) {
            if (moves[j] == MOVE_WEATHER_BALL) {
                weatherBallCount++;
                break;
            }
        }
    }
    weatherBallScore = hasCastform ? 5 : weatherBallCount * 5;
    if (weatherBallScore != 0) {
        score = fn_8017F244(score, weatherBallScore);
    }
    if (fn_801804B8(trainer, attacker) == HOLD_EFFECT_EXTEND_SUN) {
        score = fn_8017F244(score, 5);
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    if (weather == BATTLE_WEATHER_SUNNY) {
        score = fn_8017F244(score, 0);
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_SUNNY_DAY, NULL) == TRUE) {
        score = fn_8017F244(score, -40);
    }
    for (i = 0; i < opposingMemberCount; i++) {
        if (fn_8017FB0C(trainer, opposingMembers[i], ABILITY_CLOUD_NINE) == TRUE ||
            fn_8017FB0C(trainer, opposingMembers[i], ABILITY_AIR_LOCK) == TRUE) {
            score = fn_8017F244(score, -60);
            break;
        }
    }
    return score;
}

// TODO Entry 68 of lbl_804225D8
s32 fn_801AD27C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8017CE00 *members[24];
    Unk8017CE00 *opposingMembers[24];
    u16 moves[28];
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    u8 weather = fn_80181718(trainer, NULL, FALSE);
    u16 memberCount = fn_801C05F0(NULL, trainer, members, TRUE, TRUE);
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u16 opposingMemberCount = fn_801C05F0(NULL, trainer, opposingMembers, FALSE, TRUE);
    u8 weatherBallCount;
    BOOL hasCastform;
    s32 weatherBallScore;
    u16 j;
    u16 i;
    if (weather != BATTLE_WEATHER_HAILING) {
        score = fn_8017F244(score, 30);
    }
    for (i = 0; i < memberCount; i++) {
        if (fn_8017FC1C(trainer, members[i], TYPE_ICE) == TRUE ||
            fn_8017FB0C(trainer, members[i], ABILITY_ICE_BODY) == TRUE ||
            fn_8017FB0C(trainer, members[i], ABILITY_SNOW_CLOAK) == TRUE) {
            score = fn_8017F244(score, 5);
        }
    }
    for (j = 0; j < opposingMemberCount; j++) {
        if (fn_8017FE6C(trainer, opposingMembers[j]) == SPECIES_SHEDINJA) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    if (fn_801804B8(trainer, attacker) == HOLD_EFFECT_EXTEND_HAIL) {
        score = fn_8017F244(score, 5);
    }
    hasCastform = FALSE;
    for (i = 0, weatherBallCount = 1; i < memberCount; i++) {
        u16 moveCount;
        if (fn_8017FE6C(trainer, members[i]) == SPECIES_CASTFORM) {
            hasCastform = TRUE;
            continue;
        }
        moveCount = fn_80180ED4(trainer, members[i], moves, NULL, 1);
        if (moveCount == 0) {
            continue;
        }
        for (j = 0; j < moveCount; j++) {
            if (moves[j] == MOVE_WEATHER_BALL) {
                weatherBallCount++;
                break;
            }
        }
    }
    weatherBallScore = hasCastform ? 5 : weatherBallCount * 5;
    if (weatherBallScore != 0) {
        score = fn_8017F244(score, weatherBallScore);
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    if (weather == BATTLE_WEATHER_HAILING) {
        score = fn_8017F244(score, 0);
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HAIL, NULL) == TRUE) {
        score = fn_8017F244(score, -50);
    }
    for (i = 0; i < opposingMemberCount; i++) {
        if (fn_8017FB0C(trainer, opposingMembers[i], ABILITY_CLOUD_NINE) == TRUE ||
            fn_8017FB0C(trainer, opposingMembers[i], ABILITY_AIR_LOCK) == TRUE) {
            score = fn_8017F244(score, -60);
            break;
        }
    }
    return score;
}

// TODO Entry 69 of lbl_804225D8
s32 fn_801AD604(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8017CE00 *members[24];
    Unk8017CE00 *opposingMembers[24];
    u16 moves[28];
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    u8 weather = fn_80181718(trainer, NULL, FALSE);
    u16 memberCount = fn_801C05F0(NULL, trainer, members, TRUE, TRUE);
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u16 opposingMemberCount = fn_801C05F0(NULL, trainer, opposingMembers, FALSE, TRUE);
    u8 weatherBallCount;
    BOOL hasCastform;
    s32 weatherBallScore;
    u16 i;
    u16 j;
    if (weather != BATTLE_WEATHER_SANDSTORM) {
        score = fn_8017F244(score, 30);
    }
    for (i = 0; i < memberCount; i++) {
        if (fn_8017FC1C(trainer, members[i], TYPE_GROUND) == TRUE ||
            fn_8017FC1C(trainer, members[i], TYPE_STEEL) == TRUE ||
            fn_8017FB0C(trainer, members[i], ABILITY_SAND_VEIL) == TRUE) {
            score = fn_8017F244(score, 5);
            break;
        }
    }
    for (i = 0; i < opposingMemberCount; i++) {
        if (fn_8017FE6C(trainer, opposingMembers[i]) == SPECIES_SHEDINJA) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    hasCastform = FALSE;
    for (i = 0, weatherBallCount = 1; i < memberCount; i++) {
        u16 moveCount;
        if (fn_8017FE6C(trainer, members[i]) == SPECIES_CASTFORM) {
            hasCastform = TRUE;
            continue;
        }
        moveCount = fn_80180ED4(trainer, members[i], moves, NULL, 1);
        if (moveCount == 0) {
            continue;
        }
        for (j = 0; j < moveCount; j++) {
            if (moves[j] == MOVE_WEATHER_BALL) {
                weatherBallCount++;
                break;
            }
        }
    }
    weatherBallScore = hasCastform ? 5 : weatherBallCount * 5;
    if (weatherBallScore != 0) {
        score = fn_8017F244(score, 5);
    }
    for (i = 0; i < memberCount; i++) {
        if (fn_8017FC1C(trainer, members[i], TYPE_ROCK) == TRUE) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    if (fn_801804B8(trainer, attacker) == HOLD_EFFECT_EXTEND_SANDSTORM) {
        score = fn_8017F244(score, 5);
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    if (weather == BATTLE_WEATHER_SANDSTORM) {
        score = fn_8017F244(score, 0);
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_SANDSTORM, NULL) == TRUE) {
        score = fn_8017F244(score, -50);
    }
    for (i = 0; i < opposingMemberCount; i++) {
        if (fn_8017FB0C(trainer, opposingMembers[i], ABILITY_CLOUD_NINE) == TRUE ||
            fn_8017FB0C(trainer, opposingMembers[i], ABILITY_AIR_LOCK) == TRUE) {
            score = fn_8017F244(score, -60);
            break;
        }
    }
    return score;
}

// TODO Entry 70 of lbl_804225D8
s32 fn_801AD9E4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    u8 weather = fn_80181718(trainer, NULL, TRUE);
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u16 i;
    if ((fn_8017EBC8(attacker) & MON_CONDITION_POISON) || (fn_8017EBC8(attacker) & MON_CONDITION_TOXIC) ||
        (fn_8017EBC8(attacker) & MON_CONDITION_PARALYSIS) || (fn_8017EBC8(attacker) & MON_CONDITION_BURN)) {
        score = fn_8017F244(score, 20);
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    if (fn_80180618(trainer, attacker, ABILITY_HYDRATION) == TRUE && (weather & BATTLE_WEATHER_RAINING)) {
        score = fn_8017F244(score, -10);
    }
    if (fn_80180618(trainer, attacker, ABILITY_GUTS) == TRUE ||
        fn_80180618(trainer, attacker, ABILITY_QUICK_FEET) == TRUE ||
        fn_80180618(trainer, attacker, ABILITY_MARVEL_SCALE) == TRUE ||
        fn_80180618(trainer, attacker, ABILITY_MAGIC_GUARD) == TRUE) {
        score = fn_8017F244(score, -10);
    }
    return score;
}

// TODO Entry 71 of lbl_804225D8
s32 fn_801ADB90(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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

// TODO Entry 72 of lbl_804225D8
s32 fn_801ADC98(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
s32 fn_801ADE20(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
s32 fn_801ADF78(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *battlers[8];
    fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    return 0;
}

// TODO Entry 75 of lbl_804225D8
s32 fn_801ADFB0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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

// TODO Entry 76 of lbl_804225D8.
s32 fn_801AE0CC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    u16 moves[28];
    Unk8048DFB8 *allies[8];
    Unk8048DFB8 *opponents[8];
    u16 types[2];
    u16 knownMove;
    u16 i;
    u32 j;
    u32 isAfflicted;
    u16 k;
    s32 score = 0;
    u16 opponentCount;
    BOOL allyKnocksOut;
    u16 opponentIndex;
    u32 moveIndex;
    u16 moveCount;
    u8 knockOutMoveCount;
    u16 lastMove;
    u16 holdEffect;
    u8 weather = fn_80181718(trainer, NULL, TRUE);
    u16 attackerHP = fn_80180A9C(trainer, attacker);
    u16 allyCount;
    fn_801C0AAC(UNK_801C0AAC_PARTNER_BATTLER, attacker);
    opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    allyCount = fn_801C03A0(lbl_8063F248, trainer, allies, TRUE, TRUE);
    fn_80180870(trainer, defender, types);
    lastMove = fn_80181380(trainer, attacker);
    holdEffect = fn_801804B8(trainer, attacker);
    knockOutMoveCount = 0;
    for (opponentIndex = 0; opponentIndex < opponentCount; opponentIndex++) {
        for (moveIndex = 0; moveIndex < 28; moveIndex++) {
            if (fn_80182624(trainer, opponents[opponentIndex], &knownMove, moveIndex) == 1) {
                s32 damage = fn_8019C308(trainer, opponents[opponentIndex], knownMove, attacker, FALSE);
                if (attackerHP <= damage) {
                    knockOutMoveCount++;
                }
            }
        }
    }
    score = fn_8017F244(score, knockOutMoveCount * 3);
    knockOutMoveCount = 0;
    for (i = 0; i < opponentCount; i++) {
        for (j = 0; j < 28; j++) {
            if (fn_80182624(trainer, opponents[i], &knownMove, j) == 2) {
                s32 damage = fn_8019C308(trainer, opponents[i], knownMove, attacker, FALSE);
                if (attackerHP <= damage) {
                    knockOutMoveCount++;
                }
            }
        }
    }
    score = fn_8017F244(score, knockOutMoveCount * 5);
    if (fn_80180B40(trainer, attacker, 0.5f, -1) == TRUE) {
        score = fn_8017F244(score, 15);
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker != allies[i]) {
            moveCount = fn_801810F4(trainer, allies[i], moves, NULL, 1);
            break;
        }
    }
    for (u16 k = 0; k < moveCount; k++) {
        if (lbl_8063CE34._58.fn_803975B4(moves[k]) == 16) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    allyKnocksOut = FALSE;
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_SELFDESTRUCT, NULL) == TRUE) {
        for (i = 0; i < allyCount; i++) {
            if (attacker != allies[i]) {
                s32 damage = fn_8019C308(trainer, allies[i], MOVE_SELFDESTRUCT, attacker, FALSE);
                if (attackerHP <= damage) {
                    allyKnocksOut = TRUE;
                }
            }
        }
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_EXPLOSION, NULL) == TRUE) {
        for (i = 0; i < allyCount; i++) {
            if (attacker != allies[i]) {
                s32 damage = fn_8019C308(trainer, allies[i], MOVE_EXPLOSION, attacker, FALSE);
                if (attackerHP <= damage) {
                    allyKnocksOut = TRUE;
                }
            }
        }
    }
    if (allyKnocksOut) {
        score = fn_8017F244(score, 20);
    }
    for (i = 0; i < allyCount; i++) {
        u16 allyMoveCount;
        if (attacker == allies[i]) {
            continue;
        }
        allyMoveCount = fn_801810F4(trainer, allies[i], moves, NULL, 1);
        if (allyMoveCount == 0) {
            continue;
        }
        for (k = 0; k < allyMoveCount; k++) {
            if (moves[k] == MOVE_SURF || moves[k] == MOVE_EARTHQUAKE || moves[k] == MOVE_MAGNITUDE) {
                score = fn_8017F244(score, 10);
                break;
            }
        }
        if (k < allyMoveCount) {
            break;
        }
    }
    allyKnocksOut = FALSE;
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_EARTHQUAKE, NULL) == TRUE) {
        for (i = 0; i < allyCount; i++) {
            if (attacker != allies[i]) {
                s32 damage = fn_8019C308(trainer, allies[i], MOVE_EARTHQUAKE, attacker, FALSE);
                if (attackerHP <= damage) {
                    allyKnocksOut = TRUE;
                }
            }
        }
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_MAGNITUDE, NULL) == TRUE) {
        for (i = 0; i < allyCount; i++) {
            if (attacker != allies[i]) {
                s32 damage = fn_8019C308(trainer, allies[i], MOVE_MAGNITUDE, attacker, FALSE);
                if (attackerHP <= damage) {
                    allyKnocksOut = TRUE;
                }
            }
        }
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_SURF, NULL) == TRUE) {
        for (i = 0; i < allyCount; i++) {
            if (attacker != allies[i]) {
                s32 damage = fn_8019C308(trainer, allies[i], MOVE_SURF, attacker, FALSE);
                if (attackerHP <= damage) {
                    allyKnocksOut = TRUE;
                }
            }
        }
    }
    if (allyKnocksOut) {
        score = fn_8017F244(score, 20);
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
    isAfflicted = FALSE;
    if (fn_8017EBC8(attacker) & MON_CONDITION_BURN) {
        isAfflicted = TRUE;
    }
    if (fn_8017EBC8(attacker) & MON_CONDITION_POISON) {
        isAfflicted = TRUE;
    }
    if (fn_8017EBC8(attacker) & MON_CONDITION_TOXIC) {
        isAfflicted = TRUE;
    }
    if (fn_8017EBC8(attacker) & MON_CONDITION_PARALYSIS) {
        isAfflicted = TRUE;
    }
    if (fn_8017EBB0(attacker) & VOLATILE_CONDITION_CURSE) {
        isAfflicted = TRUE;
    }
    if (fn_80181700(attacker) & MOVE_EFFECT_LEECH_SEED) {
        isAfflicted = TRUE;
    }
    if (isAfflicted == TRUE) {
        score = fn_8017F244(score, -50);
    }
    if (lastMove == MOVE_ENDURE) {
        score = fn_8017F244(score, -20);
    }
    if (holdEffect != HOLD_EFFECT_PINCH_SPEED_UP && holdEffect != HOLD_EFFECT_PINCH_ATK_UP) {
        score = fn_8017F244(score, 0);
    }
    if (fn_80180A9C(trainer, attacker) == 1) {
        score = fn_8017F244(score, -50);
    }
    if (weather == BATTLE_WEATHER_SANDSTORM || weather == BATTLE_WEATHER_HAILING) {
        score = fn_8017F244(score, -20);
    }
    return score;
}

// TODO Entry 77 of lbl_804225D8
s32 fn_801AE8B4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_8017F244(0, 0);
}

// TODO Entry 78 of lbl_804225D8
s32 fn_801AE8C0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    u32 isGhost = fn_801807FC(trainer, attacker, TYPE_GHOST);
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u16 i;
    if (isGhost == TRUE && fn_80180B40(trainer, attacker, 0.5f, 1) == TRUE) {
        score = fn_8017F244(score, 10);
    } else if (isGhost == TRUE && fn_80180B40(trainer, attacker, 0.25f, -1) == TRUE) {
        score = fn_8017F244(score, 0);
    }
    if (isGhost == FALSE && fn_801818F8(trainer, attacker) == FALSE) {
        score = fn_8017F244(score, 20);
    }
    if (isGhost == FALSE && (fn_8018E388(lbl_8063F248) & FIELD_CONDITION_TRICK_ROOM)) {
        score = fn_8017F244(score, 10);
    }
    if (isGhost == TRUE && fn_801804B8(trainer, attacker) == HOLD_EFFECT_HP_PCT_RESTORE) {
        score = fn_8017F244(score, 20);
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    if (isGhost == TRUE) {
        score = fn_8017F244(score, -5);
    }
    if (isGhost == FALSE && fn_801818F8(trainer, attacker) == TRUE) {
        score = fn_8017F244(score, -20);
    }
    return score;
}

// TODO Entry 79 of lbl_804225D8
s32 fn_801AEAAC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    u16 moves[28];
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    u8 battler;
    u16 opponentCount;
    u16 moveCount;
    u16 i;
    fn_8017D100(lbl_8063F24C);
    battler = fn_8017E954(attacker);
    opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    if (!(fn_80181700(defender) & MOVE_EFFECT_LOCK_ON)) {
        score = fn_8017F244(score, 10);
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    moveCount = fn_801810F4(trainer, attacker, moves, NULL, 1);
    for (i = 0; i < moveCount; i++) {
        // Does not match yet: the original reads moves[j], with j never set. The compiler warns about it.
        if (lbl_8063CE34.moveData.fn_80392C08(moves[i]) < fn_801C1A40()) {
            score = fn_8017F244(score, 15);
            break;
        }
    }
    if ((fn_80181700(defender) & MOVE_EFFECT_LOCK_ON) && battler == fn_801AAB28(defender)) {
        score = fn_8017F244(score, -10);
    }
    if (fn_80180618(trainer, attacker, ABILITY_NO_GUARD) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_NO_GUARD) == TRUE) {
        score = fn_8017F244(score, -40);
    }
    return score;
}

// TODO Entry 80 of lbl_804225D8
s32 fn_801AEC80(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    s32 score = 0;
    u8 trapped = fn_80181554(trainer, NULL, defender, NULL);
    if (!(fn_8017EBB0(defender) & VOLATILE_CONDITION_NIGHTMARE)) {
        score = fn_8017F244(0, 20);
    }
    if ((u32)(fn_8017EBC8(defender) & MON_CONDITION_SLEEP) >= 3) {
        score = fn_8017F244(score, 10);
    }
    if (trapped == 0) {
        score = fn_8017F244(score, -5);
    }
    if ((u32)(fn_8017EBC8(defender) & MON_CONDITION_SLEEP) <= 2) {
        score = fn_8017F244(score, -20);
    }
    return score;
}

// TODO Entry 81 of lbl_804225D8
s32 fn_801AED4C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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

// TODO Entry 82 of lbl_804225D8
s32 fn_801AEE94(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    u16 knownMove;
    u16 attackerMaxHP = fn_801C43B8(attacker, 1);
    u16 attackerHP = fn_80180A9C(trainer, attacker);
    u16 defenderHP = fn_80180A9C(trainer, defender);
    s32 score = fn_8017F244(0, defenderHP / attackerHP);
    u32 i;
    if (fn_80180D1C(trainer, attacker, defender) > 0 && fn_801804B8(trainer, attacker) == HOLD_EFFECT_ENDURE &&
        attackerHP == attackerMaxHP) {
        for (i = 0; i < 28; i++) {
            if (fn_80182624(trainer, defender, &knownMove, i) == 2) {
                s32 damage = fn_8019C308(trainer, defender, knownMove, attacker, FALSE);
                if (attackerHP <= damage) {
                    score = fn_8017F244(score, 100);
                    break;
                }
            }
        }
        for (i = 0; i < 28; i++) {
            if (fn_80182624(trainer, defender, &knownMove, i) == 1) {
                s32 damage = fn_8019C308(trainer, defender, knownMove, attacker, FALSE);
                if (attackerHP <= damage) {
                    score = fn_8017F244(score, 30);
                    break;
                }
            }
        }
    }
    return score;
}

// TODO Entry 83 of lbl_804225D8
s32 fn_801AF020(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *allies[8];
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    u32 found = 0;
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u16 allyCount = fn_801C03A0(lbl_8063F248, trainer, allies, TRUE, TRUE);
    u16 i;
    for (i = 0; i < allyCount; i++) {
        if (fn_80180D1C(trainer, defender, allies[i]) > 0) {
            found = 1;
            break;
        }
    }
    if (found == 1) {
        score = fn_8017F244(0, 10);
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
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
s32 fn_801AF164(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
s32 fn_801AF28C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
s32 fn_801AF3BC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
s32 fn_801AF4CC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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

// TODO Entry 88 of lbl_804225D8
s32 fn_801AF5E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    u16 moves[28];
    Unk8048DFB8 *allies[8];
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    u16 opponentCount;
    u16 allyCount;
    u8 accuracy;
    u16 i;
    u16 j;
    BOOL hasNoGuard;
    fn_801C0AAC(UNK_801C0AAC_PARTNER_BATTLER, attacker);
    opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    allyCount = fn_801C03A0(lbl_8063F248, trainer, allies, TRUE, TRUE);
    accuracy = fn_801C1A40();
    if (fn_80181878(trainer, defender) >= 7) {
        score = fn_8017F244(score, 0);
    }
    for (i = 0; i < allyCount; i++) {
        u16 moveCount = fn_801810F4(trainer, allies[i], moves, NULL, 1);
        if (moveCount == 0) {
            continue;
        }
        for (j = 0; j < moveCount; j++) {
            if (fn_801C66E0(moves[j]) < accuracy) {
                score = fn_8017F244(score, 10);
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
    if (fn_80181878(trainer, defender) <= 4) {
        score = fn_8017F244(score, -20);
    }
    hasNoGuard = FALSE;
    for (i = 0; i < allyCount; i++) {
        if (fn_80180618(trainer, allies[i], ABILITY_NO_GUARD) == TRUE) {
            hasNoGuard = TRUE;
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_80180618(trainer, opponents[i], ABILITY_NO_GUARD) == TRUE) {
            hasNoGuard = TRUE;
        }
    }
    if (hasNoGuard) {
        score = fn_8017F244(score, -50);
    }
    return score;
}

// TODO Entry 89 of lbl_804225D8
s32 fn_801AF834(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
s32 fn_801AF9A0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    s32 score = 0;
    if (fn_80180B40(trainer, defender, 0.5f, 1) == TRUE) {
        score = fn_8017F244(0, 10);
    }
    return score;
}

// TODO Entry 91 of lbl_804225D8
s32 fn_801AF9F4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *opponents[8];
    Unk8048DFB8 *allies[8];
    s32 score = 0;
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u16 allyCount = fn_801C03A0(lbl_8063F248, trainer, allies, TRUE, TRUE);
    u16 lastMove = fn_80181398(trainer, defender);
    u16 i;
    if (fn_80180D1C(trainer, attacker, defender) > 0 && lastMove != 0 && lastMove != UNK_801C2D80_INVALID_MOVE &&
        lastMove != UNK_8019BEC4_NO_MOVE && lastMove != UNK_8019BEC4_NO_MOVE &&
        fn_8017F630(trainer, lastMove, 1) == FALSE) {
        score = fn_8017F244(score, 20);
    }
    for (i = 0; i < allyCount; i++) {
        if (fn_80182350(trainer, allies[i], MOVE_DISABLE) == 2) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    if (fn_80180D1C(trainer, defender, attacker) > 0) {
        for (i = 0; i < allyCount; i++) {
            if (attacker == allies[i]) {
                continue;
            }
            if (fn_80180D1C(trainer, allies[i], defender) > 0 &&
                fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_DISABLE, defender) == TRUE) {
                score = fn_8017F244(score, -50);
                break;
            }
        }
    }
    if (fn_80180D1C(trainer, attacker, defender) > 0 && fn_80181380(trainer, defender) == 0) {
        score = fn_8017F244(score, -50);
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_ENCORE, defender) == TRUE) {
        score = fn_8017F244(score, -100);
    }
    return score;
}

// TODO Entry 92 of lbl_804225D8
s32 fn_801AFC80(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE, attacker);
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u16 spAttack = fn_80180190(trainer, defender);
    u16 attack = fn_801800D0(trainer, defender);
    u16 defense = fn_80180130(trainer, defender);
    u8 i;
    if (spAttack > attack) {
        score = fn_8017F244(score, 10);
    }
    if (attack > defense) {
        score = fn_8017F244(score, 0);
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    if (fn_80180618(trainer, defender, ABILITY_OWN_TEMPO) == TRUE) {
        score = fn_8017F244(score, -50);
    }
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_CONFUSION) {
        score = fn_8017F244(score, -50);
    }
    for (i = 0; i < 5; i++) {
        if (fn_801C06CC(NULL, trainer, TRUE, TRUE, lbl_80421808[i], defender) == TRUE) {
            score = fn_8017F244(score, -100);
            break;
        }
    }
    if (fn_80180618(trainer, defender, ABILITY_TANGLED_FEET) == TRUE) {
        score = fn_8017F244(score, -20);
    }
    if (fn_8017EB98(side) & SIDE_CONDITION_SAFEGUARD) {
        score = fn_8017F244(score, -20);
    }
    return score;
}

// TODO Entry 93 of lbl_804225D8
s32 fn_801AFE8C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE, attacker);
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u16 spAttack = fn_80180190(trainer, defender);
    u16 attack = fn_801800D0(trainer, defender);
    u16 defense = fn_80180130(trainer, defender);
    u8 i;
    if (attack > spAttack) {
        score = fn_8017F244(score, 10);
    }
    if (attack > defense) {
        score = fn_8017F244(score, 0);
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    if (fn_80180618(trainer, defender, ABILITY_OWN_TEMPO) == TRUE) {
        score = fn_8017F244(score, -50);
    }
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_CONFUSION) {
        score = fn_8017F244(score, -50);
    }
    for (i = 0; i < 5; i++) {
        if (fn_801C06CC(NULL, trainer, TRUE, TRUE, lbl_80421808[i], defender) == TRUE) {
            score = fn_8017F244(score, -100);
            break;
        }
    }
    if (fn_80180618(trainer, defender, ABILITY_TANGLED_FEET) == TRUE) {
        score = fn_8017F244(score, -20);
    }
    if (fn_8017EB98(side) & SIDE_CONDITION_SAFEGUARD) {
        score = fn_8017F244(score, -20);
    }
    return score;
}

// TODO Entry 94 of lbl_804225D8
s32 fn_801B0098(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u16 lastMove = fn_80181380(trainer, defender);
    u16 attackerLastMove = fn_80181380(trainer, attacker);
    u16 i;
    if (lastMove != 0 && lastMove != UNK_801C2D80_INVALID_MOVE && lastMove != UNK_8019BEC4_NO_MOVE &&
        lastMove != UNK_8019BEC4_NO_MOVE && fn_80180D1C(trainer, attacker, defender) > 0) {
        u8 pp = fn_8017F6E8(trainer, lastMove);
        if (pp <= 5) {
            score = fn_8017F244(score, 20);
        } else if (pp <= 10) {
            score = fn_8017F244(score, 10);
        }
    }
    if (attackerLastMove == MOVE_PROTECT) {
        score = fn_8017F244(score, 5);
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    if (fn_80180D1C(trainer, attacker, defender) > 0 && fn_80181380(trainer, defender) == 0) {
        score = fn_8017F244(score, -50);
    }
    return score;
}

// TODO Entry 95 of lbl_804225D8
s32 fn_801B0238(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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

// TODO Entry 96 of lbl_804225D8
s32 fn_801B0370(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u16 lastMove = fn_80181380(trainer, defender);
    u16 i;
    if (fn_80180D1C(trainer, attacker, defender) > 0 && lastMove != 0 && lastMove != UNK_801C2D80_INVALID_MOVE &&
        lastMove != UNK_8019BEC4_NO_MOVE && lastMove != UNK_8019BEC4_NO_MOVE &&
        fn_8017F630(trainer, lastMove, 1) == TRUE) {
        score = fn_8017F244(score, 10);
    }
    if (fn_801AC4CC(defender) || fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_ENCORE, defender) == TRUE) {
        score = fn_8017F244(score, 10);
    }
    if (fn_801804B8(trainer, defender) == HOLD_EFFECT_CHOICE_ATK ||
        fn_801804B8(trainer, defender) == HOLD_EFFECT_CHOICE_SPEED ||
        fn_801804B8(trainer, defender) == HOLD_EFFECT_CHOICE_SPATK) {
        score = fn_8017F244(score, 10);
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    if (fn_80180D1C(trainer, attacker, defender) > 0 && fn_80181380(trainer, defender) == 0) {
        score = fn_8017F244(score, -50);
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_DISABLE, defender) == TRUE) {
        score = fn_8017F244(score, -100);
    }
    return score;
}

// TODO Entry 97 of lbl_804225D8
s32 fn_801B0594(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    u8 isTrapped = fn_80181554(trainer, NULL, defender, NULL);
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u16 i;
    if (fn_8017EBC8(defender) & MON_CONDITION_POISON) {
        score = fn_8017F244(score, 10);
    }
    if (fn_8017EBC8(defender) & MON_CONDITION_TOXIC) {
        score = fn_8017F244(score, 15);
    }
    if (fn_8017EBC8(defender) & MON_CONDITION_BURN) {
        score = fn_8017F244(score, 10);
    }
    if (fn_8017EBC8(defender) & MON_CONDITION_PARALYSIS) {
        score = fn_8017F244(score, 20);
    }
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_CONFUSION) {
        score = fn_8017F244(score, 10);
    }
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_ATTRACT) {
        score = fn_8017F244(score, 30);
    }
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_CURSE) {
        score = fn_8017F244(score, 20);
    }
    if (fn_80181700(defender) & MOVE_EFFECT_PERISH_SONG) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80181700(defender) & MOVE_EFFECT_LEECH_SEED) {
        score = fn_8017F244(score, 10);
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    if (fn_801AC4CC(defender)) {
        score = fn_8017F244(score, 10);
    }
    if (fn_801AC4E8(defender)) {
        score = fn_8017F244(score, 10);
    }
    if (fn_801804B8(trainer, defender) == HOLD_EFFECT_SWITCH) {
        score = fn_8017F244(score, -3);
    }
    if (isTrapped) {
        score = fn_8017F244(score, -100);
    }
    return score;
}

// TODO Entry 98 of lbl_804225D8
s32 fn_801B07F4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *allies[8];
    Unk8048DFB8 *opponents[8];
    u16 knownMove = 0;
    s32 score = 0;
    u16 allyCount = fn_801C03A0(lbl_8063F248, trainer, allies, TRUE, TRUE);
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u16 i;
    u8 superEffectiveCount;
    u16 k;
    u32 j;
    superEffectiveCount = 0;
    for (i = 0; i < opponentCount; i++) {
        for (j = 0; j < 28; j++) {
            if (fn_80182624(trainer, opponents[i], &knownMove, j) == 1) {
                u8 moveType = fn_8017F464(trainer, knownMove, opponents[i]);
                if (moveType != TYPE_MYSTERY) {
                    s16 power = fn_8017F5C8(trainer, opponents[i], knownMove);
                    if (fn_801808E8(trainer, attacker, moveType, power) == TYPE_EFFECTIVENESS_SUPER) {
                        superEffectiveCount++;
                    }
                }
            }
        }
    }
    score = fn_8017F244(score, superEffectiveCount * 5);
    superEffectiveCount = 0;
    for (i = 0; i < opponentCount; i++) {
        for (j = 0; j < 28; j++) {
            if (fn_80182624(trainer, opponents[i], &knownMove, j) == 2) {
                u8 moveType = fn_8017F464(trainer, knownMove, opponents[i]);
                if (moveType != TYPE_MYSTERY) {
                    s16 power = fn_8017F5C8(trainer, opponents[i], knownMove);
                    if (fn_801808E8(trainer, attacker, moveType, power) == TYPE_EFFECTIVENESS_SUPER) {
                        superEffectiveCount++;
                    }
                }
            }
        }
    }
    score = fn_8017F244(score, superEffectiveCount * 10);
    for (k = 0; k < allyCount; k++) {
        if (attacker == allies[k]) {
            continue;
        }
        if (fn_80180A10(trainer, allies[k]) == 2) {
            score = fn_8017F244(score, 30);
            break;
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_BATON_PASS) == 1) {
            score = fn_8017F244(score, -10);
            break;
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_80182350(trainer, opponents[i], MOVE_BATON_PASS) == 2) {
            score = fn_8017F244(score, -20);
            break;
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SELFDESTRUCT) == 1 ||
            fn_801824F8(trainer, opponents[i], MOVE_EXPLOSION) == 1) {
            score = fn_8017F244(score, -10);
            break;
        }
    }
    return score;
}

// TODO Entry 99 of lbl_804225D8
s32 fn_801B0BB0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    u16 attackerLastMove = fn_80181380(trainer, attacker);
    u16 attackerMove = fn_80181398(trainer, attacker);
    u16 lastMove = fn_80181380(trainer, defender);
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u16 i;
    if (lastMove != 0 && lastMove != UNK_801C2D80_INVALID_MOVE && lastMove != UNK_8019BEC4_NO_MOVE &&
        lastMove != UNK_8019BEC4_NO_MOVE && fn_8017F630(trainer, lastMove, 4) == TRUE) {
        score = fn_8017F244(score, 20);
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_BATON_PASS) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    if (attackerLastMove == MOVE_SNATCH || attackerMove == MOVE_SNATCH) {
        score = fn_8017F244(score, -30);
    }
    return score;
}

// TODO Entry 100 of lbl_804225D8
s32 fn_801B0D44(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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

// TODO -1 when a battler is awake, otherwise whether its sleep is about to end. The result of the test for Early Bird
// is not used.
s8 fn_801B0F30(Unk8048DFA8 *trainer, Unk8048DFB8 *battler) {
    if (!(fn_8017EBC8(battler) & MON_CONDITION_SLEEP)) {
        return -1;
    }
    fn_80180618(trainer, battler, ABILITY_EARLY_BIRD);
    return (u32)(fn_8017EBC8(battler) & MON_CONDITION_SLEEP) <= 1;
}

// TODO Entry 101 of lbl_804225D8
s32 fn_801B0FAC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    u16 moves[28];
    Unk8048DFB8 *allies[8];
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u16 allyCount = fn_801C03A0(lbl_8063F248, trainer, allies, TRUE, TRUE);
    u16 knownMove;
    u16 i;
    u16 j;
    u32 allyAttacks = FALSE;
    for (knownMove = 0; knownMove < MAX_MOVES; knownMove++) {
        if (knownMove != 0 && knownMove != UNK_8019BEC4_NO_MOVE && knownMove != UNK_8019BEC4_NO_MOVE &&
            fn_8017F630(trainer, knownMove, 1) && fn_801C06CC(NULL, trainer, TRUE, TRUE, knownMove, NULL) == TRUE) {
            allyAttacks = TRUE;
        }
    }
    if (allyAttacks == TRUE) {
        score = fn_8017F244(score, 20);
    } else {
        for (i = 0; i < allyCount; i++) {
            if (attacker == allies[i]) {
                continue;
            }
            if (fn_80180D1C(trainer, allies[i], attacker) > 0) {
                score = fn_8017F244(score, -50);
                break;
            }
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
            if (fn_8017F630(trainer, moves[j], 1)) {
                score = fn_8017F244(score, 10);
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
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        if (fn_8017EBB0(allies[i]) & VOLATILE_CONDITION_RECHARGING) {
            score = fn_8017F244(score, -50);
            break;
        }
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        if (fn_80180618(trainer, allies[i], ABILITY_TRUANT) == TRUE) {
            u8 truantTurn = allies[i] == NULL ? 0 : allies[i]->_864;
            u16 totalTurns = lbl_8063F248 == NULL ? 0 : lbl_8063F248->totalTurns;
            if (truantTurn != totalTurns) {
                score = fn_8017F244(score, -50);
                break;
            }
        }
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        if (fn_801B0F30(trainer, allies[i]) == 0) {
            score = fn_8017F244(score, -50);
            break;
        }
    }
    return score;
}

u32 fn_801B1318(Unk8048DFA8 *trainer, Unk8048DFB8 **battlers, u32 count, u32 minStage, u32 maxStage) {
    u16 i;
    for (i = 0; i < count; i++) {
        if (fn_801A5A54(trainer, battlers[i], minStage, maxStage) == TRUE) {
            return 1;
        }
    }
    return 0;
}

// TODO Entry 102 of lbl_804225D8
s32 fn_801B139C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *allies[8];
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    u16 allyCount = fn_801C03A0(lbl_8063F248, trainer, allies, TRUE, TRUE);
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u8 i;
    if (fn_801B1318(trainer, opponents, opponentCount, 8, 9) == TRUE) {
        score = fn_8017F244(score, 10);
    }
    if (fn_801B1318(trainer, allies, allyCount, 3, 4) == TRUE) {
        score = fn_8017F244(score, 10);
    }
    if (fn_801B1318(trainer, opponents, opponentCount, 10, 12) == TRUE) {
        score = fn_8017F244(score, 20);
    }
    if (fn_801B1318(trainer, allies, allyCount, 0, 2) == TRUE) {
        score = fn_8017F244(score, 20);
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    if (fn_801B1318(trainer, allies, allyCount, 8, 9) == TRUE) {
        score = fn_8017F244(score, -10);
    }
    if (fn_801B1318(trainer, opponents, opponentCount, 3, 4) == TRUE) {
        score = fn_8017F244(score, -10);
    }
    if (fn_801B1318(trainer, allies, allyCount, 10, 12) == TRUE) {
        score = fn_8017F244(score, -20);
    }
    if (fn_801B1318(trainer, opponents, opponentCount, 0, 2) == TRUE) {
        score = fn_8017F244(score, -20);
    }
    return score;
}

// TODO Entry 103 of lbl_804225D8
s32 fn_801B15E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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

// TODO Entry 104 of lbl_804225D8
s32 fn_801B173C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u16 i;
    for (i = 0; i < opponentCount; i++) {
        u16 lastMove = fn_80181380(trainer, opponents[i]);
        if (lastMove != 0 && lastMove != UNK_801C2D80_INVALID_MOVE && lastMove != UNK_8019BEC4_NO_MOVE &&
            lastMove != UNK_8019BEC4_NO_MOVE &&
            (lbl_8063CE34._58.fn_803975B4(lastMove) == 83 || lbl_8063CE34._58.fn_803975B4(lastMove) == 84 ||
             lbl_8063CE34._58.fn_803975B4(lastMove) == 85 || lbl_8063CE34._58.fn_803975B4(lastMove) == 86 ||
             lbl_8063CE34._58.fn_803975B4(lastMove) == 87 || lbl_8063CE34._58.fn_803975B4(lastMove) == 88 ||
             lbl_8063CE34._58.fn_803975B4(lastMove) == 89)) {
            score = fn_8017F244(score, 20);
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_80182350(trainer, opponents[i], MOVE_DEFOG) == 2) {
            score = fn_8017F244(score, -10);
            break;
        }
    }
    return score;
}

// TODO Entry 105 of lbl_804225D8
s32 fn_801B1944(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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

// TODO Entry 106 of lbl_804225D8
s32 fn_801B1A38(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *opponents[8];
    Unk8048DFB8 *allies[8];
    s32 score = 0;
    u16 partySlot = 0;
    u16 allyCount = fn_801C03A0(lbl_8063F248, trainer, allies, TRUE, TRUE);
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE, attacker);
    s16 spikesLayers = fn_801C0A4C(side, SIDE_CONDITION_SPIKES) ? fn_801B0EF0(side) : 0;
    u16 i;
    if (spikesLayers == 0) {
        score = fn_8017F244(score, 15);
    } else if (spikesLayers == 1) {
        score = fn_8017F244(score, 10);
    } else if (spikesLayers == 2) {
        score = fn_8017F244(score, 5);
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        if (fn_80182350(trainer, allies[i], MOVE_DEFOG) == 2) {
            score = fn_8017F244(score, -5);
            break;
        }
    }
    for (i = 0; i < opponentCount; i++) {
        Unk8048DFA8 *opponent = fn_801BF694(NULL, opponents[i]);
        if (fn_80181554(trainer, NULL, opponents[i], NULL) || fn_801C116C(opponent, &partySlot) == NULL) {
            score = fn_8017F244(score, -30);
            break;
        }
    }
    return score;
}

// TODO Entry 107 of lbl_804225D8
s32 fn_801B1C5C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *allies[8];
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    u16 opponentCount;
    u16 allyCount;
    Unk8017CDD8 *ownSide;
    Unk8017CDD8 *otherSide;
    BattleContext *battleCtx = BattleSystem_GetBattleContext(fn_803AC828());
    u16 i;
    fn_801C0AAC(UNK_801C0AAC_PARTNER_BATTLER, attacker);
    opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    ownSide = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OWN_SIDE, attacker);
    otherSide = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE, attacker);
    allyCount = fn_801C03A0(lbl_8063F248, trainer, allies, TRUE, TRUE);
    if ((u8)fn_801C087C(NULL) >= 2) {
        score = fn_8017F244(score, 10);
    }
    for (i = 0; i < allyCount; i++) {
        u16 holdEffect;
        if (attacker == allies[i]) {
            continue;
        }
        holdEffect = fn_801804B8(trainer, allies[i]);
        if (holdEffect == HOLD_EFFECT_CONFUSE_RESTORE || holdEffect == HOLD_EFFECT_STATUS_RESTORE) {
            score = fn_8017F244(score, 5);
            break;
        }
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        if (fn_80180618(trainer, allies[i], ABILITY_OWN_TEMPO) == TRUE) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    if (fn_8017EB98(ownSide) & SIDE_CONDITION_SAFEGUARD) {
        score = fn_8017F244(score, 5);
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        if (fn_80180D1C(trainer, attacker, allies[i]) > 0 &&
            ((BattleMon_Get(battleCtx, fn_8017E954(allies[i]), BATTLEMON_MOVE_EFFECTS_MASK, NULL) &
              MOVE_EFFECT_AIRBORNE) ||
             (BattleMon_Get(battleCtx, fn_8017E954(allies[i]), BATTLEMON_MOVE_EFFECTS_MASK, NULL) &
              MOVE_EFFECT_UNDERGROUND) ||
             (BattleMon_Get(battleCtx, fn_8017E954(allies[i]), BATTLEMON_MOVE_EFFECTS_MASK, NULL) &
              MOVE_EFFECT_UNDERWATER) ||
             (BattleMon_Get(battleCtx, fn_8017E954(allies[i]), BATTLEMON_MOVE_EFFECTS_MASK, NULL) &
              MOVE_EFFECT_SHADOW_FORCE))) {
            score = fn_8017F244(score, 5);
            break;
        }
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        if (fn_8017EBB0(allies[i]) & VOLATILE_CONDITION_SUBSTITUTE) {
            score = fn_8017F244(score, 5);
        }
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker != allies[i]) {
            score = fn_8017F244(score, -5);
            break;
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_80180618(trainer, opponents[i], ABILITY_TANGLED_FEET) == TRUE) {
            score = fn_8017F244(score, -5);
            break;
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_80180618(trainer, opponents[i], ABILITY_OWN_TEMPO) == TRUE) {
            score = fn_8017F244(score, -5);
            break;
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_8017EBB0(opponents[i]) & VOLATILE_CONDITION_SUBSTITUTE) {
            score = fn_8017F244(score, -5);
        }
    }
    if (fn_8017EB98(otherSide) & SIDE_CONDITION_SAFEGUARD) {
        score = fn_8017F244(score, -10);
    }
    for (i = 0; i < opponentCount; i++) {
        if (attacker == opponents[i]) {
            continue;
        }
        if (fn_80180D1C(trainer, attacker, opponents[i]) > 0 &&
            ((BattleMon_Get(battleCtx, fn_8017E954(opponents[i]), BATTLEMON_MOVE_EFFECTS_MASK, NULL) &
              MOVE_EFFECT_AIRBORNE) ||
             (BattleMon_Get(battleCtx, fn_8017E954(opponents[i]), BATTLEMON_MOVE_EFFECTS_MASK, NULL) &
              MOVE_EFFECT_UNDERGROUND) ||
             (BattleMon_Get(battleCtx, fn_8017E954(opponents[i]), BATTLEMON_MOVE_EFFECTS_MASK, NULL) &
              MOVE_EFFECT_UNDERWATER) ||
             (BattleMon_Get(battleCtx, fn_8017E954(opponents[i]), BATTLEMON_MOVE_EFFECTS_MASK, NULL) &
              MOVE_EFFECT_SHADOW_FORCE))) {
            score = fn_8017F244(score, -5);
        }
    }
    return score;
}

// TODO Entry 108 of lbl_804225D8
s32 fn_801B21B8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
s32 fn_801B2280(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    u16 calledMove = fn_80185C5C(trainer, attacker);
    if (calledMove != move && calledMove != 0) {
        return fn_8019BEC4(trainer, attacker, calledMove, defender);
    }
    return 0;
}

// TODO Entry 110 of lbl_804225D8
s32 fn_801B22EC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    u16 moves[28];
    Unk8048DFB8 *allies[8];
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u16 allyCount = fn_801C03A0(lbl_8063F248, trainer, allies, TRUE, TRUE);
    u16 i;
    u16 j;
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        if (fn_801B0F30(trainer, allies[i]) == 0) {
            score = fn_8017F244(score, 30);
            break;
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
            if (moves[j] == MOVE_REST) {
                score = fn_8017F244(score, -10);
                break;
            }
        }
        if (j < moveCount) {
            break;
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801B0F30(trainer, opponents[i]) == 0) {
            score = fn_8017F244(score, -10);
            break;
        }
    }
    return score;
}

// TODO Entry 111 of lbl_804225D8
s32 fn_801B24A0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    u16 moves[28];
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    u16 attackerHP;
    u16 substituteHP;
    u16 opponentCount;
    u16 holdEffect;
    u16 moveCount;
    u8 j;
    s32 hpLeft;
    u8 i;
    fn_801C43B8(attacker, 1);
    attackerHP = fn_801C43FC(attacker, 1);
    substituteHP = fn_801C43B8(attacker, 4);
    opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    holdEffect = fn_801804B8(trainer, attacker);
    moveCount = fn_801810F4(trainer, attacker, moves, NULL, 1);
    if (fn_80180B40(trainer, attacker, 0.8f, 1) == TRUE) {
        score = fn_8017F244(score, 20);
    }
    for (i = 0; i < 4; i++) {
        if (fn_80180618(trainer, attacker, lbl_806416D0[i]) == TRUE) {
            hpLeft = attackerHP - substituteHP;
            if (hpLeft <= fn_801C43B8(attacker, 3) && attackerHP > fn_801C43B8(attacker, 3) && hpLeft > 0) {
                score = fn_8017F244(score, 20);
            }
            break;
        }
    }
    hpLeft = attackerHP - substituteHP;
    if (hpLeft <= fn_801C43B8(attacker, 5) && hpLeft > 0) {
        for (j = 0; j < moveCount; j++) {
            if (moves[j] == MOVE_FLAIL || moves[j] == MOVE_REVERSAL) {
                score = fn_8017F244(score, 20);
            }
        }
    }
    if (hpLeft <= fn_801C43B8(attacker, 4) && hpLeft > 0) {
        for (i = 0; i < 7; i++) {
            if (holdEffect == lbl_803FC6A0[i]) {
                score = fn_8017F244(score, 20);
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
        if ((fn_801824F8(trainer, opponents[i], MOVE_SELFDESTRUCT) == 1 ||
             fn_801824F8(trainer, opponents[i], MOVE_EXPLOSION) == 1) &&
            fn_80180D1C(trainer, attacker, opponents[i]) > 0) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    return score;
}

// TODO Entry 112 of lbl_804225D8
s32 fn_801B27BC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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

// TODO Entry 113 of lbl_804225D8
s32 fn_801B2854(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    u16 moves[28];
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u16 moveCount = fn_801810F4(trainer, attacker, moves, NULL, 1);
    u16 j;
    u16 i;
    for (j = 0; j < moveCount; j++) {
        if (moves[j] != MOVE_CHARGE && fn_8017F464(trainer, moves[j], attacker) == TYPE_ELECTRIC) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    if (fn_80181A68(trainer, attacker) == FALSE) {
        score = fn_8017F244(score, 10);
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    if (fn_80181700(attacker) & MOVE_EFFECT_CHARGE) {
        score = fn_8017F244(score, -50);
    }
    if (fn_80181A68(trainer, attacker) == TRUE) {
        score = fn_8017F244(score, -10);
    }
    return score;
}

// TODO Entry 114 of lbl_804225D8
s32 fn_801B29DC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    u16 moves[28];
    Unk8048DFB8 *opponents[8];
    Unk8048DFB8 *allies[8];
    s32 score = 0;
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u16 allyCount = fn_801C03A0(lbl_8063F248, trainer, allies, TRUE, TRUE);
    s16 stockpileCount = fn_8019E89C(attacker) ? fn_8019E89C(attacker) : 0;
    u16 i;
    u16 j;
    if (stockpileCount == 0) {
        score = fn_8017F244(score, 10);
    } else if (stockpileCount == 1) {
        score = fn_8017F244(score, 5);
    } else if (stockpileCount == 2) {
        score = fn_8017F244(score, 2);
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
                score = fn_8017F244(score, 10);
                break;
            }
        }
        if (j < moveCount) {
            break;
        }
    }
    if (fn_801819D8(trainer, attacker) == FALSE && fn_80181A68(trainer, attacker) == FALSE) {
        score = fn_8017F244(score, 20);
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    if (fn_801819D8(trainer, attacker) == TRUE && fn_80181A68(trainer, attacker) == TRUE) {
        score = fn_8017F244(score, -30);
    }
    return score;
}

// TODO Entry 115 of lbl_804225D8
s32 fn_801B2C28(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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

// TODO Entry 116 of lbl_804225D8
s32 fn_801B3804(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u16 i;
    if (fn_80180618(trainer, attacker, ABILITY_TRUANT) == TRUE ||
        fn_80180618(trainer, attacker, ABILITY_COLOR_CHANGE) == TRUE ||
        fn_80180618(trainer, attacker, ABILITY_SLOW_START) == TRUE ||
        fn_80180618(trainer, attacker, ABILITY_KLUTZ) == TRUE ||
        fn_80180618(trainer, attacker, ABILITY_STALL) == TRUE) {
        score = fn_8017F244(0, 10);
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    if (fn_80180618(trainer, defender, ABILITY_TRUANT) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_COLOR_CHANGE) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_SLOW_START) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_KLUTZ) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_STALL) == TRUE) {
        score = fn_8017F244(score, -10);
    }
    return score;
}

// TODO Entry 117 of lbl_804225D8
s32 fn_801B39C4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u16 holdEffect = fn_801804B8(trainer, attacker);
    u16 i;
    // The original tests the first two twice
    if (holdEffect == HOLD_EFFECT_CHOICE_ATK || holdEffect == HOLD_EFFECT_EVS_UP_SPEED_DOWN ||
        holdEffect == HOLD_EFFECT_CHOICE_ATK || holdEffect == HOLD_EFFECT_EVS_UP_SPEED_DOWN ||
        holdEffect == HOLD_EFFECT_SPEED_DOWN_GROUNDED || holdEffect == HOLD_EFFECT_LVLUP_ATK_EV_UP ||
        holdEffect == HOLD_EFFECT_LVLUP_DEF_EV_UP || holdEffect == HOLD_EFFECT_LVLUP_SPATK_EV_UP ||
        holdEffect == HOLD_EFFECT_LVLUP_SPDEF_EV_UP || holdEffect == HOLD_EFFECT_LVLUP_SPEED_EV_UP ||
        holdEffect == HOLD_EFFECT_LVLUP_HP_EV_UP || holdEffect == HOLD_EFFECT_PRIORITY_DOWN ||
        holdEffect == HOLD_EFFECT_CHOICE_SPATK || holdEffect == HOLD_EFFECT_CHOICE_SPEED ||
        holdEffect == HOLD_EFFECT_DMG_USER_CONTACT_XFR) {
        score = fn_8017F244(0, 20);
    }
    if (holdEffect == HOLD_EFFECT_PSN_USER || holdEffect == HOLD_EFFECT_BRN_USER ||
        holdEffect == HOLD_EFFECT_HP_RESTORE_PSN_TYPE) {
        score = fn_8017F244(score, 20);
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    if (fn_80180618(trainer, defender, ABILITY_STICKY_HOLD) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_MULTITYPE) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_KLUTZ) == TRUE) {
        score = fn_8017F244(score, -20);
    }
    if ((holdEffect == HOLD_EFFECT_PSN_USER || holdEffect == HOLD_EFFECT_BRN_USER) &&
        (fn_80180618(trainer, defender, ABILITY_GUTS) == TRUE ||
         fn_80180618(trainer, defender, ABILITY_QUICK_FEET) == TRUE ||
         fn_80180618(trainer, defender, ABILITY_MARVEL_SCALE) == TRUE)) {
        score = fn_8017F244(score, -30);
    }
    if (holdEffect == HOLD_EFFECT_BRN_USER && (fn_801807FC(trainer, defender, TYPE_FIRE) == TRUE ||
                                               fn_80180618(trainer, defender, ABILITY_WATER_VEIL) == TRUE)) {
        score = fn_8017F244(score, -30);
    }
    if (holdEffect == HOLD_EFFECT_PSN_USER &&
        (fn_801807FC(trainer, defender, TYPE_POISON) == TRUE || fn_801807FC(trainer, defender, TYPE_STEEL) == TRUE ||
         fn_80180618(trainer, defender, ABILITY_IMMUNITY) == TRUE ||
         fn_80180618(trainer, defender, ABILITY_POISON_HEAL) == TRUE)) {
        score = fn_8017F244(score, -30);
    }
    if (holdEffect == HOLD_EFFECT_HP_RESTORE_PSN_TYPE && fn_801807FC(trainer, defender, TYPE_POISON) == TRUE) {
        score = fn_8017F244(score, -20);
    }
    if ((holdEffect == HOLD_EFFECT_EVS_UP_SPEED_DOWN || holdEffect == HOLD_EFFECT_LVLUP_ATK_EV_UP) &&
        (fn_8018E388(lbl_8063F248) & FIELD_CONDITION_TRICK_ROOM)) {
        score = fn_8017F244(score, -20);
    }
    if (fn_801804B8(trainer, defender) == HOLD_EFFECT_CHOICE_ATK ||
        fn_801804B8(trainer, defender) == HOLD_EFFECT_CHOICE_SPATK ||
        fn_801804B8(trainer, defender) == HOLD_EFFECT_CHOICE_SPEED ||
        fn_801804B8(trainer, defender) == HOLD_EFFECT_LVLUP_ATK_EV_UP ||
        fn_801804B8(trainer, defender) == HOLD_EFFECT_LVLUP_DEF_EV_UP ||
        fn_801804B8(trainer, defender) == HOLD_EFFECT_LVLUP_SPATK_EV_UP ||
        fn_801804B8(trainer, defender) == HOLD_EFFECT_LVLUP_SPDEF_EV_UP ||
        fn_801804B8(trainer, defender) == HOLD_EFFECT_LVLUP_SPEED_EV_UP ||
        fn_801804B8(trainer, defender) == HOLD_EFFECT_LVLUP_HP_EV_UP ||
        fn_801804B8(trainer, defender) == HOLD_EFFECT_BRN_USER ||
        fn_801804B8(trainer, defender) == HOLD_EFFECT_PSN_USER ||
        fn_801804B8(trainer, defender) == HOLD_EFFECT_DMG_USER_CONTACT_XFR ||
        fn_801804B8(trainer, defender) == HOLD_EFFECT_EVS_UP_SPEED_DOWN ||
        fn_801804B8(trainer, defender) == HOLD_EFFECT_PRIORITY_DOWN ||
        fn_801804B8(trainer, defender) == HOLD_EFFECT_SPEED_DOWN_GROUNDED) {
        score = fn_8017F244(score, -20);
    }
    return score;
}

// TODO Entry 118 of lbl_804225D8
s32 fn_801B3EA4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *opponents[8];
    Unk8048DFB8 *allies[8];
    s32 score = 0;
    u16 allyCount = fn_801C03A0(lbl_8063F248, trainer, allies, TRUE, TRUE);
    u16 opponentCount;
    u16 i;
    s32 stages;
    fn_801C0AAC(UNK_801C0AAC_PARTNER_BATTLER, attacker);
    opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    if (fn_80181990(trainer, attacker) == FALSE) {
        score = fn_8017F244(0, 30);
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        if (fn_80182350(trainer, allies[i], MOVE_FOLLOW_ME) == 2) {
            score = fn_8017F244(score, 10);
        }
    }
    if (fn_80181990(trainer, attacker) == TRUE) {
        score = fn_8017F244(score, -30);
    }
    stages = fn_801817D0(trainer, attacker) - 6;
    if (stages < 0) {
        stages = 0;
    }
    score = fn_8017F244(score, stages * -5);
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_80180618(trainer, opponents[i], ABILITY_UNAWARE) == TRUE) {
            score = fn_8017F244(score, -5);
            break;
        }
    }
    return score;
}

// TODO Entry 119 of lbl_804225D8
s32 fn_801B4094(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *opponents[8];
    Unk8048DFB8 *allies[8];
    s32 score = 0;
    u16 allyCount = fn_801C03A0(lbl_8063F248, trainer, allies, TRUE, TRUE);
    u16 opponentCount;
    u16 i;
    s32 stages;
    fn_801C0AAC(UNK_801C0AAC_PARTNER_BATTLER, attacker);
    opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    if (fn_801819D8(trainer, attacker) == FALSE) {
        score = fn_8017F244(0, 30);
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        if (fn_80182350(trainer, allies[i], MOVE_FOLLOW_ME) == 2) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    if (fn_801819D8(trainer, attacker) == TRUE) {
        score = fn_8017F244(score, -30);
    }
    stages = fn_801817F0(trainer, attacker) - 6;
    if (stages < 0) {
        stages = 0;
    }
    score = fn_8017F244(score, stages * -5);
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_80180618(trainer, opponents[i], ABILITY_UNAWARE) == TRUE) {
            score = fn_8017F244(score, -5);
            break;
        }
    }
    return score;
}

// TODO Entry 120 of lbl_804225D8
s32 fn_801B4288(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *opponents[8];
    Unk8048DFB8 *allies[8];
    s32 score = 0;
    u16 allyCount = fn_801C03A0(lbl_8063F248, trainer, allies, TRUE, TRUE);
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u16 i;
    s32 stages;
    fn_801C0AAC(UNK_801C0AAC_PARTNER_BATTLER, attacker);
    if (fn_80181AB0(trainer, attacker) == FALSE) {
        score = fn_8017F244(0, 35);
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        if (fn_80182350(trainer, allies[i], MOVE_FOLLOW_ME) == 2) {
            score = fn_8017F244(score, 10);
        }
    }
    if (fn_80181AB0(trainer, attacker) == TRUE) {
        score = fn_8017F244(score, -30);
    }
    stages = fn_80181850(trainer, attacker) - 6;
    if (stages < 0) {
        stages = 0;
    }
    score = fn_8017F244(score, stages * -5);
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    if (fn_8018E388(lbl_8063F248) & FIELD_CONDITION_TRICK_ROOM) {
        score = fn_8017F244(score, -30);
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_TRICK_ROOM) == 1) {
            score = fn_8017F244(score, -5);
            break;
        }
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        if (fn_80182350(trainer, allies[i], MOVE_TRICK_ROOM) == 2) {
            score = fn_8017F244(score, -10);
        }
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_TRICK_ROOM, NULL) == TRUE) {
        score = fn_8017F244(score, -50);
    }
    if (fn_8017EBC8(attacker) & MON_CONDITION_PARALYSIS) {
        score = fn_8017F244(score, -30);
    }
    return score;
}

// TODO Entry 121 of lbl_804225D8
s32 fn_801B4548(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *opponents[8];
    Unk8048DFB8 *allies[8];
    s32 score = 0;
    u16 allyCount = fn_801C03A0(lbl_8063F248, trainer, allies, TRUE, TRUE);
    u16 opponentCount;
    u16 i;
    s32 stages;
    fn_801C0AAC(UNK_801C0AAC_PARTNER_BATTLER, attacker);
    opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    if (fn_80181A20(trainer, attacker) == FALSE) {
        score = fn_8017F244(0, 30);
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        if (fn_80182350(trainer, allies[i], MOVE_FOLLOW_ME) == 2) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    if (fn_80181A20(trainer, attacker) == TRUE) {
        score = fn_8017F244(score, -30);
    }
    stages = fn_80181810(trainer, attacker) - 6;
    if (stages < 0) {
        stages = 0;
    }
    score = fn_8017F244(score, stages * -5);
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_80180618(trainer, opponents[i], ABILITY_UNAWARE) == TRUE) {
            score = fn_8017F244(score, -5);
            break;
        }
    }
    return score;
}

// TODO Entry 122 of lbl_804225D8
s32 fn_801B473C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *opponents[8];
    Unk8048DFB8 *allies[8];
    s32 score = 0;
    u16 allyCount = fn_801C03A0(lbl_8063F248, trainer, allies, TRUE, TRUE);
    u16 opponentCount;
    u16 i;
    s32 stages;
    fn_801C0AAC(UNK_801C0AAC_PARTNER_BATTLER, attacker);
    opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    if (fn_80181A68(trainer, attacker) == FALSE) {
        score = fn_8017F244(0, 32);
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        if (fn_80182350(trainer, allies[i], MOVE_FOLLOW_ME) == 2) {
            score = fn_8017F244(score, 10);
        }
    }
    if (fn_80181A68(trainer, attacker) == TRUE) {
        score = fn_8017F244(score, -30);
    }
    stages = fn_80181830(trainer, attacker) - 6;
    if (stages < 0) {
        stages = 0;
    }
    score = fn_8017F244(score, stages * -5);
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_80180618(trainer, opponents[i], ABILITY_UNAWARE) == TRUE) {
            score = fn_8017F244(score, -5);
            break;
        }
    }
    return score;
}

// TODO Entry 123 of lbl_804225D8
s32 fn_801B492C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *opponents[8];
    Unk8048DFB8 *allies[8];
    s32 score = 0;
    u16 allyCount = fn_801C03A0(lbl_8063F248, trainer, allies, TRUE, TRUE);
    u16 opponentCount;
    u16 i;
    s32 stages;
    BOOL found;
    fn_801C0AAC(UNK_801C0AAC_PARTNER_BATTLER, attacker);
    opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    if (fn_80181AF8(trainer, attacker) == FALSE) {
        score = fn_8017F244(0, 30);
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        if (fn_80182350(trainer, allies[i], MOVE_FOLLOW_ME) == 2) {
            score = fn_8017F244(score, 10);
        }
    }
    if (fn_80181AF8(trainer, attacker) == TRUE) {
        score = fn_8017F244(score, -30);
    }
    stages = fn_80181878(trainer, attacker) - 6;
    if (stages < 0) {
        stages = 0;
    }
    score = fn_8017F244(score, stages * -5);
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    found = FALSE;
    for (i = 0; i < opponentCount; i++) {
        if (fn_80180618(trainer, opponents[i], ABILITY_NO_GUARD) == TRUE) {
            found = TRUE;
            break;
        }
    }
    if (fn_80180618(trainer, attacker, ABILITY_NO_GUARD) == TRUE || found) {
        score = fn_8017F244(score, -30);
    }
    return score;
}

// TODO Entry 124 of lbl_804225D8
s32 fn_801B4B44(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *opponents[8];
    Unk8048DFB8 *allies[8];
    s32 score = 0;
    u16 allyCount = fn_801C03A0(lbl_8063F248, trainer, allies, TRUE, TRUE);
    u16 opponentCount;
    u16 i;
    s32 stages;
    fn_801C0AAC(UNK_801C0AAC_PARTNER_BATTLER, attacker);
    opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    if (fn_801819D8(trainer, attacker) == FALSE && fn_80181A68(trainer, attacker) == FALSE) {
        score = fn_8017F244(0, 30);
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        if (fn_80182350(trainer, allies[i], MOVE_FOLLOW_ME) == 2) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    if (fn_801819D8(trainer, attacker) == TRUE && fn_80181A68(trainer, attacker) == TRUE) {
        score = fn_8017F244(score, -30);
    }
    stages = fn_80181830(trainer, attacker) - 6;
    if (stages < 0) {
        stages = 0;
    }
    score = fn_8017F244(score, stages * -5);
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_80180618(trainer, opponents[i], ABILITY_UNAWARE) == TRUE) {
            score = fn_8017F244(score, -5);
            break;
        }
    }
    return score;
}

// TODO Entry 125 of lbl_804225D8
s32 fn_801B4D60(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *opponents[8];
    Unk8048DFB8 *allies[8];
    s32 score = 0;
    u16 allyCount = fn_801C03A0(lbl_8063F248, trainer, allies, TRUE, TRUE);
    u16 opponentCount;
    u16 i;
    s32 stages;
    fn_801C0AAC(UNK_801C0AAC_PARTNER_BATTLER, attacker);
    opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    if (fn_80181990(trainer, attacker) == FALSE && fn_801819D8(trainer, attacker) == FALSE) {
        score = fn_8017F244(0, 30);
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        if (fn_80182350(trainer, allies[i], MOVE_FOLLOW_ME) == 2) {
            score = fn_8017F244(score, 10);
        }
    }
    if (fn_80181990(trainer, attacker) == TRUE && fn_801819D8(trainer, attacker) == TRUE) {
        score = fn_8017F244(score, -30);
    }
    stages = fn_801817D0(trainer, attacker) - 6;
    if (stages < 0) {
        stages = 0;
    }
    score = fn_8017F244(score, stages * -5);
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_80180618(trainer, opponents[i], ABILITY_UNAWARE) == TRUE) {
            score = fn_8017F244(score, -5);
            break;
        }
    }
    return score;
}

// TODO Entry 126 of lbl_804225D8
s32 fn_801B4F78(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *opponents[8];
    Unk8048DFB8 *allies[8];
    s32 score = 0;
    u16 allyCount = fn_801C03A0(lbl_8063F248, trainer, allies, TRUE, TRUE);
    u16 opponentCount;
    u16 i;
    s32 stages;
    fn_801C0AAC(UNK_801C0AAC_PARTNER_BATTLER, attacker);
    opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    if (fn_80181990(trainer, attacker) == FALSE && fn_80181AB0(trainer, attacker) == FALSE) {
        score = fn_8017F244(0, 30);
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        if (fn_80182350(trainer, allies[i], MOVE_FOLLOW_ME) == 2) {
            score = fn_8017F244(score, 10);
        }
    }
    if (fn_80181990(trainer, attacker) == TRUE && fn_80181AB0(trainer, attacker) == TRUE) {
        score = fn_8017F244(score, -30);
    }
    stages = fn_80181850(trainer, attacker) - 6;
    if (stages < 0) {
        stages = 0;
    }
    score = fn_8017F244(score, stages * -5);
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    if (fn_8018E388(lbl_8063F248) & FIELD_CONDITION_TRICK_ROOM) {
        score = fn_8017F244(score, -15);
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_TRICK_ROOM) == 1) {
            score = fn_8017F244(score, -5);
            break;
        }
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        if (fn_80182350(trainer, allies[i], MOVE_TRICK_ROOM) == 2) {
            score = fn_8017F244(score, -5);
        }
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_TRICK_ROOM, NULL) == TRUE) {
        score = fn_8017F244(score, -20);
    }
    if (fn_8017EBC8(attacker) & MON_CONDITION_PARALYSIS) {
        score = fn_8017F244(score, -30);
    }
    return score;
}

// TODO Entry 127 of lbl_804225D8
s32 fn_801B5260(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *opponents[8];
    Unk8048DFB8 *allies[8];
    s32 score = 0;
    u16 allyCount = fn_801C03A0(lbl_8063F248, trainer, allies, TRUE, TRUE);
    u16 opponentCount;
    u16 i;
    s32 stages;
    fn_801C0AAC(UNK_801C0AAC_PARTNER_BATTLER, attacker);
    opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    if (fn_80181A20(trainer, attacker) == FALSE && fn_80181A68(trainer, attacker) == FALSE) {
        score = fn_8017F244(0, 30);
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        if (fn_80182350(trainer, allies[i], MOVE_FOLLOW_ME) == 2) {
            score = fn_8017F244(score, 10);
        }
    }
    if (fn_80181A20(trainer, attacker) == TRUE && fn_80181A68(trainer, attacker) == TRUE) {
        score = fn_8017F244(score, -30);
    }
    stages = fn_80181830(trainer, attacker) - 6;
    if (stages < 0) {
        stages = 0;
    }
    score = fn_8017F244(score, stages * -5);
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_80180618(trainer, opponents[i], ABILITY_UNAWARE) == TRUE) {
            score = fn_8017F244(score, -5);
            break;
        }
    }
    return score;
}

// TODO Entry 128 of lbl_804225D8
s32 fn_801B5478(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    u16 moves[28];
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    u16 opponentCount;
    u16 moveCount;
    u16 i;
    u16 j;
    s32 stages;
    fn_801C0AAC(UNK_801C0AAC_PARTNER_BATTLER, attacker);
    opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    moveCount = fn_801810F4(trainer, attacker, moves, NULL, 1);
    if (fn_801819D8(trainer, attacker) == FALSE) {
        score = fn_8017F244(0, 30);
    }
    if (fn_801819D8(trainer, attacker) == TRUE) {
        score = fn_8017F244(score, -30);
    }
    stages = fn_801817F0(trainer, attacker) - 6;
    if (stages < 0) {
        stages = 0;
    }
    score = fn_8017F244(score, stages * -5);
    for (j = 0; j < moveCount; j++) {
        if (moves[j] == MOVE_ROLLOUT || moves[j] == MOVE_ICE_BALL) {
            score = fn_8017F244(score, 20);
            break;
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    return score;
}

// TODO Entry 129 of lbl_804225D8
s32 fn_801B5608(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *opponents[8];
    Unk8048DFB8 *allies[8];
    s32 score = 0;
    u16 allyCount = fn_801C03A0(lbl_8063F248, trainer, allies, TRUE, TRUE);
    u16 opponentCount;
    u16 i;
    fn_801C0AAC(UNK_801C0AAC_PARTNER_BATTLER, attacker);
    opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    if (fn_80181990(trainer, attacker) == FALSE) {
        score = fn_8017F244(0, 30);
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        if (fn_80182350(trainer, allies[i], MOVE_FOLLOW_ME) == 2) {
            score = fn_8017F244(score, 10);
        }
    }
    if (fn_80181990(trainer, attacker) == TRUE) {
        score = fn_8017F244(score, -30);
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    if (fn_80180B40(trainer, attacker, 0.5f, -1) == TRUE) {
        score = fn_8017F244(score, -30);
    }
    return score;
}

// TODO Entry 130 of lbl_804225D8
s32 fn_801B57A8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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

// TODO Entry 131 of lbl_804225D8
s32 fn_801B5878(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    u8 weather = fn_80181718(trainer, NULL, TRUE);
    u16 attack = fn_801800D0(NULL, defender);
    u16 spAttack = fn_80180190(NULL, defender);
    u16 defense = fn_80180130(NULL, defender);
    u16 spDefense = fn_801801F0(NULL, defender);
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u16 species;
    u32 moveIdx;
    u16 i;
    fn_80181380(trainer, defender);
    species = fn_80180A4C(trainer, defender);
    if (species == SPECIES_WOBBUFFET || species == SPECIES_WYNAUT || species == SPECIES_SHEDINJA ||
        species == SPECIES_SHUCKLE) {
        score = fn_8017F244(0, 10);
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    if (defense + spDefense > attack + spAttack) {
        score = fn_8017F244(score, 10);
    }
    if (fn_80182350(trainer, defender, MOVE_REFRESH) == 2) {
        score = fn_8017F244(score, -10);
    }
    for (moveIdx = 0; moveIdx < 14; moveIdx++) {
        if (fn_801C06CC(NULL, trainer, TRUE, TRUE, lbl_80421812[(u16)moveIdx], defender) == TRUE) {
            score = fn_8017F244(score, -100);
            break;
        }
    }
    if (fn_80180618(trainer, defender, ABILITY_POISON_HEAL) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_GUTS) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_QUICK_FEET) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_MARVEL_SCALE) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_MAGIC_GUARD) == TRUE) {
        score = fn_8017F244(score, -50);
    }
    if (fn_80180618(trainer, defender, ABILITY_HYDRATION) == TRUE && (weather & BATTLE_WEATHER_RAINING)) {
        score = fn_8017F244(score, 20);
    }
    return score;
}

// TODO Entry 132 of lbl_804225D8
s32 fn_801B5B28(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    u8 weather = fn_80181718(trainer, NULL, TRUE);
    u16 spAttack = fn_80180190(trainer, defender);
    u16 attack = fn_801800D0(trainer, defender);
    u16 opponentCount;
    u16 species;
    u32 moveIdx;
    u16 i;
    fn_80181380(trainer, defender);
    opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    species = fn_80180A4C(trainer, defender);
    if (species == SPECIES_WOBBUFFET || species == SPECIES_WYNAUT || species == SPECIES_SHEDINJA ||
        species == SPECIES_SHUCKLE) {
        score = fn_8017F244(0, 10);
    }
    if (attack > spAttack) {
        score = fn_8017F244(score, 20);
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    if (fn_80182350(trainer, defender, MOVE_REFRESH) == 2) {
        score = fn_8017F244(score, -10);
    }
    for (moveIdx = 0; moveIdx < 14; moveIdx++) {
        if (fn_801C06CC(NULL, trainer, TRUE, TRUE, lbl_80421812[(u16)moveIdx], defender) == TRUE) {
            score = fn_8017F244(score, -100);
            break;
        }
    }
    if (fn_80180618(trainer, defender, ABILITY_FLASH_FIRE) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_GUTS) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_QUICK_FEET) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_MARVEL_SCALE) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_MAGIC_GUARD) == TRUE) {
        score = fn_8017F244(score, -50);
    }
    if (fn_80180618(trainer, defender, ABILITY_HYDRATION) == TRUE && (weather & BATTLE_WEATHER_RAINING)) {
        score = fn_8017F244(score, -20);
    }
    return score;
}

// TODO Entry 133 of lbl_804225D8
s32 fn_801B5DA8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u16 i;
    fn_80180190(trainer, defender);
    fn_801800D0(trainer, defender);
    fn_80181380(trainer, defender);
    if (fn_8019C0D4(trainer, attacker, move, defender) == TRUE) {
        score = fn_8017F244(0, 0);
    }
    for (i = 0; i < opponentCount; i++) {
        u16 attack = fn_801800D0(NULL, opponents[i]);
        u16 spAttack = fn_80180190(NULL, opponents[i]);
        if (attack > spAttack) {
            score = fn_8017F244(score, 10);
        }
    }
    if (fn_801804B8(trainer, attacker) == HOLD_EFFECT_EXTEND_SCREENS) {
        score = fn_8017F244(score, 5);
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_80182350(trainer, opponents[i], MOVE_BRICK_BREAK) == 2 ||
            fn_80182350(trainer, opponents[i], MOVE_DEFOG) == 2) {
            score = fn_8017F244(score, -20);
            break;
        }
    }
    return score;
}

// TODO Entry 134 of lbl_804225D8
s32 fn_801B5FA4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u16 i;
    fn_80180190(trainer, defender);
    fn_801800D0(trainer, defender);
    fn_80181380(trainer, defender);
    if (fn_8019C0D4(trainer, attacker, move, defender) == TRUE) {
        score = fn_8017F244(0, 0);
    }
    for (i = 0; i < opponentCount; i++) {
        u16 attack = fn_801800D0(NULL, opponents[i]);
        u16 spAttack = fn_80180190(NULL, opponents[i]);
        if (spAttack > attack) {
            score = fn_8017F244(score, 10);
        }
    }
    if (fn_801804B8(trainer, attacker) == HOLD_EFFECT_EXTEND_SCREENS) {
        score = fn_8017F244(score, 5);
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_80182350(trainer, opponents[i], MOVE_BRICK_BREAK) == 2 ||
            fn_80182350(trainer, opponents[i], MOVE_DEFOG) == 2) {
            score = fn_8017F244(score, -20);
            break;
        }
    }
    return score;
}

// TODO Entry 135 of lbl_804225D8
s32 fn_801B61A0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    s32 score = 0;
    if (fn_80180A4C(trainer, defender) == SPECIES_SHUCKLE) {
        score = fn_8017F244(0, 10);
    }
    return score;
}

// TODO Entry 136 of lbl_804225D8
s32 fn_801B61F0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
s32 fn_801B629C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    s32 score;
    u16 attackerMaxHP;
    s32 damagePercent;
    fn_80180A9C(trainer, attacker);
    attackerMaxHP = fn_80180AC8(trainer, attacker);
    damagePercent = fn_8019C308(trainer, attacker, move, defender, 1) / 2 * 100 / attackerMaxHP;
    if (damagePercent > 100) {
        damagePercent = 100;
    }
    score = fn_8017F244(0, damagePercent / 5);
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    return score;
}

// TODO Entry 138 of lbl_804225D8
s32 fn_801B6370(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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

// TODO Entry 139 of lbl_804225D8
s32 fn_801B6494(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *opponents[8];
    Unk8048DFB8 *allies[8];
    s32 score = 0;
    u8 weather = fn_80181718(trainer, NULL, TRUE);
    u16 allyCount = fn_801C03A0(lbl_8063F248, trainer, allies, TRUE, TRUE);
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u32 moveIdx;
    u16 i;
    u32 isFaster;
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(0, 10);
            break;
        }
    }
    isFaster = FALSE;
    for (i = 0; i < allyCount; i++) {
        if (fn_80180D1C(trainer, defender, allies[i]) > 0) {
            isFaster = TRUE;
            break;
        }
    }
    if (isFaster == TRUE) {
        score = fn_8017F244(score, 10);
    }
    for (moveIdx = 0; moveIdx < 14; moveIdx++) {
        if (fn_801C06CC(NULL, trainer, TRUE, TRUE, lbl_80421812[(u16)moveIdx], defender) == TRUE) {
            score = fn_8017F244(score, -100);
            break;
        }
    }
    if (fn_80180618(trainer, defender, ABILITY_GUTS) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_QUICK_FEET) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_MARVEL_SCALE) == TRUE) {
        score = fn_8017F244(score, -30);
    }
    if (fn_80180618(trainer, defender, ABILITY_HYDRATION) == TRUE && (weather & BATTLE_WEATHER_RAINING)) {
        score = fn_8017F244(score, -20);
    }
    if (fn_8018E388(lbl_8063F248) & FIELD_CONDITION_TRICK_ROOM) {
        score = fn_8017F244(score, -5);
    }
    return score;
}

// TODO Entry 140 of lbl_804225D8
s32 fn_801B66C4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *opponents[8];
    u16 knownMove;
    s32 score = 0;
    BattleSystem *battleSys = fn_803AC828();
    BattleContext *battleCtx = BattleSystem_GetBattleContext(fn_803AC828());
    u16 opponentCount;
    s32 totalTurns;
    s32 fakeOutTurnNumber;
    u8 i;
    u32 moveIdx;
    BOOL found;
    knownMove = 0;
    opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    totalTurns = BattleContext_Get(battleSys, battleCtx, BATTLECTX_TOTAL_TURNS, fn_8017E954(attacker));
    fakeOutTurnNumber = fn_801A854C(attacker);
    if (fakeOutTurnNumber == totalTurns) {
        score = fn_8017F244(0, 100);
    }
    for (i = 0; i < opponentCount; i++) {
        totalTurns = BattleContext_Get(battleSys, battleCtx, BATTLECTX_TOTAL_TURNS, fn_8017E954(opponents[i]));
        fakeOutTurnNumber = fn_801A854C(opponents[i]);
        if (fakeOutTurnNumber == totalTurns) {
            score = fn_8017F244(score, 100);
        }
        break;
    }
    for (i = 0; i < opponentCount; i++) {
        for (moveIdx = 0; moveIdx < 28; moveIdx++) {
            if (fn_80182624(trainer, opponents[i], &knownMove, moveIdx) == 2 &&
                fn_80182350(trainer, attacker, knownMove) == 2) {
                score = fn_8017F244(score, 50);
                break;
            }
        }
    }
    found = FALSE;
    for (i = 0; i < opponentCount; i++) {
        for (moveIdx = 0; moveIdx < 28; moveIdx++) {
            if (fn_80182624(trainer, opponents[i], &knownMove, moveIdx) == 1 &&
                fn_80182350(trainer, attacker, knownMove) == 2) {
                score = fn_8017F244(score, 20);
                found = TRUE;
                break;
            }
        }
    }
    if (!found) {
        score = fn_8017F244(score, -50);
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    if (fn_80181380(trainer, attacker) == MOVE_IMPRISON) {
        score = fn_8017F244(score, -50);
    }
    return score;
}

// TODO Entry 141 of lbl_804225D8
s32 fn_801B696C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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

// TODO Entry 142 of lbl_804225D8
s32 fn_801B6A48(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *opponents[8];
    Unk8048DFB8 *allies[8];
    s32 score = 0;
    u16 allyCount = fn_801C03A0(lbl_8063F248, trainer, allies, TRUE, TRUE);
    u16 opponentCount;
    u16 i;
    fn_801C0AAC(UNK_801C0AAC_PARTNER_BATTLER, attacker);
    opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    if (fn_80180B40(trainer, attacker, 0.5f, -1) == TRUE) {
        score = fn_8017F244(0, 30);
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        if (fn_80182350(trainer, allies[i], MOVE_EARTHQUAKE) == 2 ||
            fn_80182350(trainer, allies[i], MOVE_MAGNITUDE) == 2) {
            score = fn_8017F244(score, -10);
            break;
        }
    }
    return score;
}

// TODO Entry 143 of lbl_804225D8
s32 fn_801B6BC0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
s32 fn_801B70D8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
s32 fn_801B71FC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
s32 fn_801B7288(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
s32 fn_801B733C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
s32 fn_801B7494(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
s32 fn_801B75C0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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

// TODO Entry 150 of lbl_804225D8
s32 fn_801B76C4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *opponents[8];
    Unk8048DFB8 *allies[8];
    s32 score = 0;
    u16 allyCount = fn_801C03A0(lbl_8063F248, trainer, allies, TRUE, TRUE);
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u16 j;
    u16 i;
    BOOL isSlower = TRUE;
    BOOL isFaster;
    for (i = 0; i < allyCount; i++) {
        for (j = 0; j < opponentCount; j++) {
            if (fn_80180D1C(trainer, allies[i], opponents[j]) > 0) {
                isSlower = FALSE;
                break;
            }
        }
    }
    if (isSlower) {
        score = fn_8017F244(0, 20);
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    isFaster = TRUE;
    for (i = 0; i < allyCount; i++) {
        for (j = 0; j < opponentCount; j++) {
            if (fn_80180D1C(trainer, opponents[j], allies[i]) > 0) {
                isFaster = FALSE;
                break;
            }
        }
    }
    if (isFaster) {
        score = fn_8017F244(score, -20);
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_TAILWIND, NULL) == TRUE) {
        score = fn_8017F244(score, -20);
    }
    if (fn_8018E388(lbl_8063F248) & FIELD_CONDITION_TRICK_ROOM) {
        score = fn_8017F244(score, -40);
    }
    return score;
}

// TODO Entry 151 of lbl_804225D8
s32 fn_801B78E4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *opponents[8];
    Unk8048DFB8 *allies[8];
    s32 score = 0;
    u16 opponentCount;
    u16 i;
    fn_801C03A0(lbl_8063F248, trainer, allies, TRUE, TRUE);
    opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    if (fn_801818F8(trainer, attacker) == 0) {
        score = fn_8017F244(0, 20);
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    if (fn_801818F8(trainer, attacker) == 1) {
        score = fn_8017F244(score, -10);
    }
    return score;
}

// TODO Entry 152 of lbl_804225D8
s32 fn_801B79F0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    u16 moves[28];
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    u16 lastMove = fn_80181380(trainer, defender);
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u16 i;
    u16 j;
    if (lbl_8063CE34.moveData.fn_80392B6C(lastMove) != CLASS_STATUS) {
        score = fn_8017F244(0, 10);
    }
    for (i = 0; i < opponentCount; i++) {
        u16 attack = fn_801800D0(NULL, opponents[i]);
        u16 spAttack = fn_80180190(NULL, opponents[i]);
        u16 defense = fn_80180130(NULL, opponents[i]);
        u16 spDefense = fn_801801F0(NULL, opponents[i]);
        if (attack + spAttack > defense + spDefense) {
            score = fn_8017F244(score, 10);
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_80180D1C(trainer, attacker, opponents[i]) > 0) {
            score = fn_8017F244(score, -20);
        }
    }
    for (i = 0; i < opponentCount; i++) {
        u16 moveCount = fn_801810F4(trainer, opponents[i], moves, NULL, 1);
        if (moveCount == 0) {
            continue;
        }
        for (j = 0; j < moveCount; j++) {
            if (fn_8017F630(trainer, moves[j], 1) == TRUE || (s8)lbl_8063CE34.moveData.fn_80392CD8(moves[j]) < 0) {
                score = fn_8017F244(score, -10);
            }
        }
    }
    return score;
}

// TODO Entry 153 of lbl_804225D8
s32 fn_801B7C08(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    s32 score = 0;
    u8 trapped = fn_80181554(trainer, NULL, attacker, NULL);
    u16 stages = fn_801818F0(trainer, attacker);
    if (stages < 42) {
        score = fn_8017F244(0, (42 - stages) * 5);
    }
    if (trapped) {
        score = fn_8017F244(score, 5);
    }
    if (fn_8017EBB0(attacker) & VOLATILE_CONDITION_ATTRACT) {
        score = fn_8017F244(score, 5);
    }
    if (fn_8017EBB0(attacker) & VOLATILE_CONDITION_CONFUSION) {
        score = fn_8017F244(score, 5);
    }
    if (fn_80181700(attacker) & MOVE_EFFECT_LEECH_SEED) {
        score = fn_8017F244(score, 5);
    }
    if (fn_8017EBB0(attacker) & VOLATILE_CONDITION_CURSE) {
        score = fn_8017F244(score, 5);
    }
    if (fn_80181700(attacker) & MOVE_EFFECT_YAWN) {
        score = fn_8017F244(score, 5);
    }
    if (fn_80181700(attacker) & MOVE_EFFECT_PERISH_SONG) {
        score = fn_8017F244(score, 5);
    }
    if (!trapped) {
        score = fn_8017F244(score, 5);
    }
    stages = fn_801818F0(trainer, attacker);
    if (stages > 42) {
        score = fn_8017F244(score, (stages - 42) * -5);
    }
    return score;
}

// TODO Entry 154 of lbl_804225D8
s32 fn_801B7DA0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
s32 fn_801B7E34(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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

// TODO Entry 156 of lbl_804225D8
s32 fn_801B7F10(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *allies[8];
    s32 score = 0;
    u16 allyCount = fn_801C03A0(lbl_8063F248, trainer, allies, TRUE, TRUE);
    u32 knownMove;
    u16 i;
    fn_801C0AAC(UNK_801C0AAC_PARTNER_BATTLER, attacker);
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        if (fn_80180D1C(trainer, allies[i], attacker) > 0) {
            for (knownMove = 0; knownMove < MAX_MOVES; knownMove++) {
                if (lbl_8063CE34.moveData.fn_80392BA0((u16)knownMove) &&
                    fn_801C06CC(NULL, trainer, TRUE, TRUE, (u16)knownMove, defender) == TRUE) {
                    score = fn_8017F244(score, 10);
                    break;
                }
            }
        }
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        if (fn_80180D1C(trainer, attacker, allies[i]) > 0) {
            score = fn_8017F244(score, -5);
        }
    }
    return score;
}

// TODO Entry 157 of lbl_804225D8
s32 fn_801B8074(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    s32 score = 0;
    u16 item = fn_80180478(trainer, attacker);
    if (lbl_8063CE34.itemData.fn_8038FD78(item)) {
        score = fn_8017F244(0, 10);
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    return score;
}

// TODO Entry 158 of lbl_804225D8
s32 fn_801B8114(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    u16 attack = fn_801800D0(NULL, defender);
    u16 spAttack = fn_80180190(NULL, defender);
    u16 defense = fn_80180130(NULL, defender);
    u16 spDefense = fn_801801F0(NULL, defender);
    u8 weather = fn_80181718(trainer, NULL, TRUE);
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u32 moveIdx;
    u16 i;
    if (fn_80180B9C(trainer, attacker) == FALSE) {
        score = fn_8017F244(0, 30);
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    if ((fn_8017EBC8(attacker) & MON_CONDITION_ANY_POISON) && defense + spDefense > attack + spAttack) {
        score = fn_8017F244(score, 10);
    }
    if ((fn_8017EBC8(attacker) & MON_CONDITION_BURN) && attack > spAttack) {
        score = fn_8017F244(score, 10);
    }
    if (fn_80180B9C(trainer, defender) == FALSE) {
        score = fn_8017F244(score, -30);
    }
    for (moveIdx = 0; moveIdx < 14; moveIdx++) {
        if (fn_801C06CC(NULL, trainer, TRUE, TRUE, lbl_80421812[(u16)moveIdx], defender) == TRUE) {
            score = fn_8017F244(score, -30);
            break;
        }
    }
    if (fn_80180618(trainer, defender, ABILITY_HYDRATION) == TRUE && (weather & BATTLE_WEATHER_RAINING)) {
        score = fn_8017F244(score, -20);
    }
    return score;
}

// TODO Entry 159 of lbl_804225D8
s32 fn_801B8354(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u16 i;
    for (i = 0; i < opponentCount; i++) {
        u16 lastMove = fn_80181380(trainer, opponents[i]);
        // Entries 62 and 63 of lbl_804225D8 are fn_801AC590 and fn_801AC6B4
        if (lastMove != 0 && lastMove != UNK_801C2D80_INVALID_MOVE && lastMove != UNK_8019BEC4_NO_MOVE &&
            lastMove != UNK_8019BEC4_NO_MOVE &&
            (lbl_8063CE34._58.fn_803975B4(lastMove) == 62 || lbl_8063CE34._58.fn_803975B4(lastMove) == 63 ||
             lastMove == MOVE_REST || lastMove == MOVE_ROOST)) {
            score = fn_8017F244(score, 10);
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HEAL_BLOCK, NULL) == TRUE) {
        score = fn_8017F244(score, -20);
    }
    return score;
}

// TODO Entry 160 of lbl_804225D8
s32 fn_801B84D8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u16 i;
    if (fn_80180618(trainer, defender, ABILITY_SWIFT_SWIM) == TRUE) {
        score = fn_8017F244(0, 30);
    }
    if (fn_80180618(trainer, defender, ABILITY_NO_GUARD) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80180618(trainer, defender, ABILITY_CHLOROPHYLL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80180618(trainer, defender, ABILITY_SPEED_BOOST) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80180618(trainer, defender, ABILITY_VOLT_ABSORB) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80180618(trainer, defender, ABILITY_WATER_ABSORB) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80180618(trainer, defender, ABILITY_FLASH_FIRE) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80180618(trainer, defender, ABILITY_WONDER_GUARD) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80180618(trainer, defender, ABILITY_LEVITATE) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80180618(trainer, defender, ABILITY_LIGHTNING_ROD) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80180618(trainer, defender, ABILITY_FLOWER_GIFT) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80180618(trainer, defender, ABILITY_STORM_DRAIN) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80180618(trainer, defender, ABILITY_PURE_POWER) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80180618(trainer, defender, ABILITY_HUGE_POWER) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80180618(trainer, defender, ABILITY_ADAPTABILITY) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80180618(trainer, defender, ABILITY_QUICK_FEET) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    if (fn_80180618(trainer, defender, ABILITY_MULTITYPE) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_TRUANT) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_SLOW_START) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_FRISK) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_HONEY_GATHER) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_STENCH) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_INTIMIDATE) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_SAND_STREAM) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_ILLUMINATE) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_DRIZZLE) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_RUN_AWAY) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_PICKUP) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_DROUGHT) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_DOWNLOAD) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_KLUTZ) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_ANTICIPATION) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_FOREWARN) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_SNOW_WARNING) == TRUE) {
        score = fn_8017F244(score, -30);
    }
    if (fn_80180618(trainer, defender, ABILITY_INSOMNIA) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_VITAL_SPIRIT) == TRUE) {
        score = fn_8017F244(score, 0);
    }
    return score;
}

// TODO Entry 161 of lbl_804225D8
s32 fn_801B8A04(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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

// TODO Entry 162 of lbl_804225D8
s32 fn_801B8C64(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u8 stages = fn_801817D0(trainer, defender);
    u16 i;
    stages += fn_80181810(trainer, defender);
    if (stages > 12) {
        score = fn_8017F244(0, (stages - 12) * 10);
    }
    stages = fn_801817D0(trainer, attacker);
    stages += fn_80181810(trainer, attacker);
    if (stages < 12) {
        score = fn_8017F244(score, (12 - stages) * 10);
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    stages = fn_801817D0(trainer, defender);
    stages += fn_80181810(trainer, defender);
    if (stages < 12) {
        score = fn_8017F244(score, (12 - stages) * -10);
    }
    stages = fn_801817D0(trainer, attacker);
    stages += fn_80181810(trainer, attacker);
    if (stages > 12) {
        score = fn_8017F244(score, (stages - 12) * -10);
    }
    return score;
}

// TODO Entry 163 of lbl_804225D8
s32 fn_801B8E14(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u16 stages = 0;
    u16 i;
    stages += fn_801817F0(trainer, defender);
    stages += fn_80181830(trainer, defender);
    if (stages > 12) {
        score = fn_8017F244(0, (stages - 12) * 10);
    }
    stages = 0;
    stages += fn_801817F0(trainer, attacker);
    stages += fn_80181830(trainer, attacker);
    if (stages < 12) {
        score = fn_8017F244(score, (12 - stages) * 10);
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    stages = 0;
    stages += fn_801817F0(trainer, defender);
    stages += fn_80181830(trainer, defender);
    if (stages < 12) {
        score = fn_8017F244(score, (12 - stages) * -10);
    }
    stages = 0;
    stages += fn_801817F0(trainer, attacker);
    stages += fn_80181830(trainer, attacker);
    if (stages > 12) {
        score = fn_8017F244(score, (stages - 12) * -10);
    }
    return score;
}

// TODO Entry 164 of lbl_804225D8
s32 fn_801B8FD4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *opponents[8];
    Unk8048DFB8 *allies[8];
    s32 score = 0;
    u16 partySlot = 0;
    u16 allyCount = fn_801C03A0(lbl_8063F248, trainer, allies, TRUE, TRUE);
    u16 opponentCount;
    u8 layers;
    u16 i;
    fn_801C0AAC(UNK_801C0AAC_PARTNER_BATTLER, attacker);
    layers = fn_801B0F10((Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE, attacker));
    opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    if (layers == 0) {
        score = fn_8017F244(0, 15);
    }
    if (layers == 1) {
        score = fn_8017F244(score, 10);
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        if (fn_80182350(trainer, allies[i], MOVE_DEFOG) == 2) {
            score = fn_8017F244(score, -5);
        }
    }
    for (i = 0; i < opponentCount; i++) {
        Unk8048DFA8 *opponent = fn_801BF694(NULL, opponents[i]);
        if (fn_80181554(trainer, NULL, opponents[i], NULL) || fn_801C116C(opponent, &partySlot) == NULL) {
            score = fn_8017F244(score, -30);
            break;
        }
    }
    return score;
}

// TODO Entry 165 of lbl_804225D8
s32 fn_801B91C4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u16 i;
    u8 attackerTotal;
    u8 defenderTotal;
    attackerTotal = fn_801818F0(trainer, attacker);
    if (fn_801804B8(trainer, attacker) == HOLD_EFFECT_CRITRATE_UP) {
        attackerTotal++;
    }
    if (fn_801804B8(trainer, attacker) == HOLD_EFFECT_CHANSEY_CRITRATE_UP &&
        fn_80180A4C(trainer, attacker) == SPECIES_CHANSEY) {
        attackerTotal += 2;
    }
    if (fn_801804B8(trainer, attacker) == HOLD_EFFECT_FARFETCHD_CRITRATE_UP &&
        fn_80180A4C(trainer, attacker) == SPECIES_FARFETCHD) {
        attackerTotal += 2;
    }
    if (fn_80180618(trainer, attacker, ABILITY_SHIELD_DUST) == TRUE) {
        attackerTotal++;
    }
    defenderTotal = fn_801818F0(trainer, defender);
    if (fn_801804B8(trainer, defender) == HOLD_EFFECT_CRITRATE_UP) {
        defenderTotal++;
    }
    if (fn_801804B8(trainer, defender) == HOLD_EFFECT_CHANSEY_CRITRATE_UP &&
        fn_80180A4C(trainer, defender) == SPECIES_CHANSEY) {
        defenderTotal += 2;
    }
    if (fn_801804B8(trainer, defender) == HOLD_EFFECT_FARFETCHD_CRITRATE_UP &&
        fn_80180A4C(trainer, defender) == SPECIES_FARFETCHD) {
        defenderTotal += 2;
    }
    if (fn_80180618(trainer, defender, ABILITY_SHIELD_DUST) == TRUE) {
        defenderTotal++;
    }
    if (defenderTotal > 42) {
        score = fn_8017F244(0, (defenderTotal - 42) * 10);
    }
    if (attackerTotal < 42) {
        score = fn_8017F244(score, (42 - attackerTotal) * 10);
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    if (defenderTotal < 42) {
        score = fn_8017F244(score, (42 - defenderTotal) * -10);
    }
    if (attackerTotal > 42) {
        score = fn_8017F244(score, (attackerTotal - 42) * -10);
    }
    return score;
}

// TODO Entry 166 of lbl_804225D8
s32 fn_801B9464(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    u16 moves[28];
    Unk8048DFB8 *opponents[8];
    Unk8048DFB8 *allies[8];
    s32 score = 0;
    u16 opponentCount;
    u16 allyCount;
    u16 i;
    u16 j;
    fn_801C0AAC(UNK_801C0AAC_PARTNER_BATTLER, attacker);
    opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    allyCount = fn_801C03A0(lbl_8063F248, trainer, allies, TRUE, TRUE);
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        if (fn_80182350(trainer, allies[i], MOVE_EARTHQUAKE) == 2) {
            score = fn_8017F244(score, 10);
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_EARTHQUAKE) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_GRAVITY, NULL) == TRUE) {
        score = fn_8017F244(score, -40);
    }
    if (fn_8018E388(lbl_8063F248) & FIELD_CONDITION_GRAVITY) {
        score = fn_8017F244(score, -40);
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
            if (moves[j] == MOVE_GRAVITY) {
                score = fn_8017F244(score, -10);
                break;
            }
        }
        if (j < moveCount) {
            break;
        }
    }
    return score;
}

// TODO Entry 167 of lbl_804225D8
s32 fn_801B96D4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *allies[8];
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE, attacker);
    u16 allyCount = fn_801C03A0(lbl_8063F248, trainer, allies, TRUE, TRUE);
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u16 i;
    BOOL found;
    u32 effectChance;
    if (fn_80180D1C(trainer, attacker, defender) > 0) {
        effectChance = fn_8017F5C0(trainer, move);
        score = fn_8017F244(0, effectChance / 5);
        if (fn_8017EBC8(defender) & MON_CONDITION_POISON) {
            score = fn_8017F244(score, 10);
        }
        if (fn_8017EBC8(defender) & MON_CONDITION_TOXIC) {
            score = fn_8017F244(score, 15);
        }
        if (fn_8017EBC8(defender) & MON_CONDITION_BURN) {
            score = fn_8017F244(score, 10);
        }
        if (fn_80181700(defender) & MOVE_EFFECT_LEECH_SEED) {
            score = fn_8017F244(score, 10);
        }
        if (fn_8017EBB0(defender) & VOLATILE_CONDITION_CURSE) {
            score = fn_8017F244(score, 10);
        }
        if (fn_8017EBC8(defender) & MON_CONDITION_PARALYSIS) {
            score = fn_8017F244(score, 10);
        }
        if (fn_8017EBB0(defender) & VOLATILE_CONDITION_CONFUSION) {
            score = fn_8017F244(score, 10);
        }
        if (fn_8017EBB0(defender) & VOLATILE_CONDITION_ATTRACT) {
            score = fn_8017F244(score, 10);
        }
        if (fn_80181700(defender) & MOVE_EFFECT_PERISH_SONG) {
            score = fn_8017F244(score, 10);
        }
    }
    effectChance = fn_8017F5C0(trainer, move);
    score = fn_8017F244(score, effectChance / 5);
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80180D1C(trainer, attacker, defender) > 0 && ((fn_8017EBB0(defender) & VOLATILE_CONDITION_SUBSTITUTE) ||
                                                         fn_80180618(trainer, defender, ABILITY_SHIELD_DUST) == TRUE)) {
        score = fn_8017F244(score, -10);
    }
    if (fn_80180D1C(trainer, attacker, defender) > 0 && (fn_80180618(trainer, defender, ABILITY_STEADFAST) == TRUE ||
                                                         fn_80180618(trainer, defender, ABILITY_INNER_FOCUS) == TRUE)) {
        score = fn_8017F244(score, -5);
    }
    if (fn_801804B8(trainer, attacker) == HOLD_EFFECT_PRIORITY_DOWN) {
        score = fn_8017F244(score, -10);
    }
    found = FALSE;
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        if (fn_80180618(trainer, allies[i], ABILITY_LIGHTNING_ROD) == TRUE) {
            found = TRUE;
            break;
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_80180618(trainer, opponents[i], ABILITY_LIGHTNING_ROD) == TRUE) {
            found = TRUE;
            break;
        }
    }
    if (found) {
        score = fn_8017F244(score, -200);
    }
    if (fn_80180D1C(trainer, defender, attacker) > 0 && (fn_8017EBB0(defender) & VOLATILE_CONDITION_SUBSTITUTE)) {
        score = fn_8017F244(score, -5);
    }
    if (fn_80180618(trainer, defender, ABILITY_LIMBER) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_MOTOR_DRIVE) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_VOLT_ABSORB) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_GUTS) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_QUICK_FEET) == TRUE || fn_80180B9C(trainer, defender) == FALSE) {
        score = fn_8017F244(score, -15);
    }
    if (fn_8017EB98(side) & SIDE_CONDITION_SAFEGUARD) {
        score = fn_8017F244(score, -5);
    }
    return score;
}

// TODO Entry 168 of lbl_804225D8
s32 fn_801B9B80(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8017CE00 *members[24];
    s32 score = 0;
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE, attacker);
    u8 weather = fn_80181718(trainer, NULL, TRUE);
    u16 memberCount = fn_801C05F0(NULL, trainer, members, FALSE, TRUE);
    u16 i;
    u32 effectChance;
    if (fn_80180D1C(trainer, attacker, defender) > 0) {
        effectChance = fn_8017F5C0(trainer, move);
        score = fn_8017F244(0, effectChance / 5);
        if (fn_8017EBC8(defender) & MON_CONDITION_POISON) {
            score = fn_8017F244(score, 10);
        }
        if (fn_8017EBC8(defender) & MON_CONDITION_TOXIC) {
            score = fn_8017F244(score, 15);
        }
        if (fn_8017EBC8(defender) & MON_CONDITION_BURN) {
            score = fn_8017F244(score, 10);
        }
        if (fn_80181700(defender) & MOVE_EFFECT_LEECH_SEED) {
            score = fn_8017F244(score, 10);
        }
        if (fn_8017EBB0(defender) & VOLATILE_CONDITION_CURSE) {
            score = fn_8017F244(score, 10);
        }
        if (fn_8017EBC8(defender) & MON_CONDITION_PARALYSIS) {
            score = fn_8017F244(score, 10);
        }
        if (fn_8017EBB0(defender) & VOLATILE_CONDITION_CONFUSION) {
            score = fn_8017F244(score, 10);
        }
        if (fn_8017EBB0(defender) & VOLATILE_CONDITION_ATTRACT) {
            score = fn_8017F244(score, 10);
        }
        if (fn_80181700(defender) & MOVE_EFFECT_PERISH_SONG) {
            score = fn_8017F244(score, 10);
        }
    }
    effectChance = fn_8017F5C0(trainer, move);
    score = fn_8017F244(score, effectChance / 5);
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80180D1C(trainer, attacker, defender) > 0 && ((fn_8017EBB0(defender) & VOLATILE_CONDITION_SUBSTITUTE) ||
                                                         fn_80180618(trainer, defender, ABILITY_SHIELD_DUST) == TRUE)) {
        score = fn_8017F244(score, -10);
    }
    if (fn_80180D1C(trainer, attacker, defender) > 0 && (fn_80180618(trainer, defender, ABILITY_STEADFAST) == TRUE ||
                                                         fn_80180618(trainer, defender, ABILITY_INNER_FOCUS) == TRUE)) {
        score = fn_8017F244(score, -5);
    }
    for (i = 0; i < memberCount; i++) {
        if (fn_801AA548(members[i]) & MON_CONDITION_FREEZE) {
            score = fn_8017F244(score, -3);
            break;
        }
    }
    if (fn_801804B8(trainer, attacker) == HOLD_EFFECT_PRIORITY_DOWN) {
        score = fn_8017F244(score, -10);
    }
    if (fn_80180D1C(trainer, defender, attacker) > 0 && (fn_8017EBB0(defender) & VOLATILE_CONDITION_SUBSTITUTE)) {
        score = fn_8017F244(score, -5);
    }
    if (fn_80180618(trainer, defender, ABILITY_MAGMA_ARMOR) == TRUE || fn_80180B9C(trainer, defender) == FALSE ||
        fn_801807FC(trainer, defender, TYPE_ICE) == TRUE) {
        score = fn_8017F244(score, -15);
    }
    if (fn_8017EB98(side) & SIDE_CONDITION_SAFEGUARD) {
        score = fn_8017F244(score, -5);
    }
    if (weather == BATTLE_WEATHER_SUNNY) {
        score = fn_8017F244(score, -5);
    }
    return score;
}

// TODO Entry 169 of lbl_804225D8
s32 fn_801B9F94(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    s32 score = 0;
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE, attacker);
    u8 weather = fn_80181718(trainer, NULL, TRUE);
    u32 effectChance;
    if (fn_80180D1C(trainer, attacker, defender) > 0) {
        effectChance = fn_8017F5C0(trainer, move);
        score = fn_8017F244(0, effectChance / 5);
        if (fn_8017EBC8(defender) & MON_CONDITION_POISON) {
            score = fn_8017F244(score, 10);
        }
        if (fn_8017EBC8(defender) & MON_CONDITION_TOXIC) {
            score = fn_8017F244(score, 15);
        }
        if (fn_8017EBC8(defender) & MON_CONDITION_BURN) {
            score = fn_8017F244(score, 10);
        }
        if (fn_80181700(defender) & MOVE_EFFECT_LEECH_SEED) {
            score = fn_8017F244(score, 10);
        }
        if (fn_8017EBB0(defender) & VOLATILE_CONDITION_CURSE) {
            score = fn_8017F244(score, 10);
        }
        if (fn_8017EBC8(defender) & MON_CONDITION_PARALYSIS) {
            score = fn_8017F244(score, 10);
        }
        if (fn_8017EBB0(defender) & VOLATILE_CONDITION_CONFUSION) {
            score = fn_8017F244(score, 10);
        }
        if (fn_8017EBB0(defender) & VOLATILE_CONDITION_ATTRACT) {
            score = fn_8017F244(score, 10);
        }
        if (fn_80181700(defender) & MOVE_EFFECT_PERISH_SONG) {
            score = fn_8017F244(score, 10);
        }
    }
    effectChance = fn_8017F5C0(trainer, move);
    score = fn_8017F244(score, effectChance / 5);
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80180D1C(trainer, attacker, defender) > 0 && ((fn_8017EBB0(defender) & VOLATILE_CONDITION_SUBSTITUTE) ||
                                                         fn_80180618(trainer, defender, ABILITY_SHIELD_DUST) == TRUE)) {
        score = fn_8017F244(score, -10);
    }
    if (fn_80180D1C(trainer, attacker, defender) > 0 && (fn_80180618(trainer, defender, ABILITY_STEADFAST) == TRUE ||
                                                         fn_80180618(trainer, defender, ABILITY_INNER_FOCUS) == TRUE)) {
        score = fn_8017F244(score, -5);
    }
    if (fn_8017EBC8(defender) & MON_CONDITION_FREEZE) {
        score = fn_8017F244(score, -10);
    }
    if (fn_801804B8(trainer, attacker) == HOLD_EFFECT_PRIORITY_DOWN) {
        score = fn_8017F244(score, -10);
    }
    if (fn_80180D1C(trainer, defender, attacker) > 0 && (fn_8017EBB0(defender) & VOLATILE_CONDITION_SUBSTITUTE)) {
        score = fn_8017F244(score, -5);
    }
    if (fn_80180618(trainer, defender, ABILITY_WATER_VEIL) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_FLASH_FIRE) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_GUTS) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_QUICK_FEET) == TRUE || fn_80180B9C(trainer, defender) == FALSE ||
        fn_801807FC(trainer, defender, TYPE_FIRE) == TRUE) {
        score = fn_8017F244(score, -15);
    }
    if (fn_8017EB98(side) & SIDE_CONDITION_SAFEGUARD) {
        score = fn_8017F244(score, -5);
    }
    if (fn_80180618(trainer, defender, ABILITY_LEAF_GUARD) == TRUE && weather == BATTLE_WEATHER_SUNNY) {
        score = fn_8017F244(score, -5);
    }
    return score;
}

// TODO Entry 170 of lbl_804225D8
s32 fn_801BA3C4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE, attacker);
    u16 i;
    s32 stages;
    if (fn_8017EB98(side) & SIDE_CONDITION_LIGHT_SCREEN) {
        score = fn_8017F244(0, 10);
    }
    if (fn_8017EB98(side) & SIDE_CONDITION_REFLECT) {
        score = fn_8017F244(score, 10);
    }
    if (fn_8017EB98(side) & SIDE_CONDITION_SAFEGUARD) {
        score = fn_8017F244(score, 10);
    }
    if (fn_8017EB98(side) & SIDE_CONDITION_MIST) {
        score = fn_8017F244(score, 10);
    }
    stages = 0;
    for (i = 0; i < opponentCount; i++) {
        stages += (fn_80181878(trainer, opponents[i]) - 6) * 10;
    }
    if (stages > 0) {
        score = fn_8017F244(score, stages);
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    if (fn_8017EB98(side) & SIDE_CONDITION_SPIKES) {
        score = fn_8017F244(score, -10);
    }
    if (fn_8017EB98(side) & SIDE_CONDITION_TOXIC_SPIKES) {
        score = fn_8017F244(score, -10);
    }
    if (fn_8017EB98(side) & SIDE_CONDITION_STEALTH_ROCK) {
        score = fn_8017F244(score, -10);
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_SPIKES, NULL) == TRUE ||
        fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_TOXIC_SPIKES, NULL) == TRUE ||
        fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_STEALTH_ROCK, NULL) == TRUE) {
        score = fn_8017F244(score, -30);
    }
    return score;
}

// TODO Entry 171 of lbl_804225D8
s32 fn_801BA634(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *opponents[8];
    Unk8048DFB8 *allies[8];
    s32 score = 0;
    u16 allyCount = fn_801C03A0(lbl_8063F248, trainer, allies, TRUE, TRUE);
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u16 i;
    u16 j;
    BOOL isFaster = TRUE;
    for (i = 0; i < opponentCount; i++) {
        if (fn_80180D1C(trainer, opponents[i], attacker) > 0) {
            isFaster = FALSE;
        }
    }
    if (isFaster && (fn_8018E388(lbl_8063F248) & FIELD_CONDITION_TRICK_ROOM)) {
        score = fn_8017F244(0, 20);
    }
    if (!(fn_8018E388(lbl_8063F248) & FIELD_CONDITION_TRICK_ROOM)) {
        score = fn_8017F244(score, 40);
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_80180618(trainer, opponents[i], ABILITY_SPEED_BOOST) == TRUE) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    for (i = 0; i < allyCount; i++) {
        for (j = 0; j < opponentCount; j++) {
            if (fn_80180D1C(trainer, allies[i], opponents[j]) > 0) {
                score = fn_8017F244(score, -50);
                break;
            }
        }
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_TRICK_ROOM, NULL) == TRUE) {
        score = fn_8017F244(score, -30);
    }
    return score;
}

// TODO Entry 172 of lbl_804225D8
s32 fn_801BA82C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    u16 moves[28];
    Unk8048DFB8 *allies[8];
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    u16 i;
    u16 j;
    u16 lastMove;
    Unk8017CDD8 *ownSide = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OWN_SIDE, attacker);
    Unk8017CDD8 *otherSide = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE, attacker);
    u8 weather = fn_80181718(trainer, NULL, TRUE);
    u32 moveType = fn_8017F464(trainer, move, attacker);
    BattleSystem *battleSys = fn_803AC828();
    BattleContext *battleCtx = BattleSystem_GetBattleContext(fn_803AC828());
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u16 allyCount = fn_801C03A0(lbl_8063F248, trainer, allies, TRUE, TRUE);
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        lastMove = fn_80181380(trainer, allies[i]);
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        if (fn_80180618(trainer, allies[i], ABILITY_VOLT_ABSORB) == TRUE ||
            fn_80180618(trainer, allies[i], ABILITY_MOTOR_DRIVE) == TRUE) {
            score = fn_8017F244(0, 20);
            break;
        }
    }
    for (i = 0; i < allyCount; i++) {
        s16 power;
        if (attacker == allies[i]) {
            continue;
        }
        power = fn_8017F5C8(trainer, attacker, move);
        if (fn_801808E8(trainer, allies[i], moveType, power) == TYPE_EFFECTIVENESS_NOT_VERY) {
            score = fn_8017F244(score, 0);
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
            if (moves[j] == MOVE_PROTECT || moves[j] == MOVE_DETECT || moves[j] == MOVE_ENDURE) {
                score = fn_8017F244(score, 10);
                break;
            }
        }
        if (j < moveCount) {
            break;
        }
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_PROTECT, NULL) == TRUE ||
        fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_DETECT, NULL) == TRUE ||
        fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_ENDURE, NULL) == TRUE) {
        score = fn_8017F244(score, 70);
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        if (fn_8017EBB0(allies[i]) & VOLATILE_CONDITION_SUBSTITUTE) {
            score = fn_8017F244(score, 50);
        }
    }
    score = fn_8017F244(score, fn_8017F5C0(trainer, move) / 10);
    for (i = 0; i < allyCount; i++) {
        s16 power;
        if (attacker == allies[i]) {
            continue;
        }
        power = fn_8017F5C8(trainer, attacker, move);
        if (fn_801808E8(trainer, allies[i], moveType, power) == TYPE_EFFECTIVENESS_NONE) {
            score = fn_8017F244(score, 20);
        }
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        // The speed is that of the ally, but the move effects are read from the opponent of the same index.
        if (fn_80180D1C(trainer, attacker, allies[i]) > 0 &&
            ((BattleMon_Get(battleCtx, fn_8017E954(opponents[i]), BATTLEMON_MOVE_EFFECTS_MASK, NULL) &
              MOVE_EFFECT_AIRBORNE) ||
             (BattleMon_Get(battleCtx, fn_8017E954(opponents[i]), BATTLEMON_MOVE_EFFECTS_MASK, NULL) &
              MOVE_EFFECT_UNDERGROUND) ||
             (BattleMon_Get(battleCtx, fn_8017E954(opponents[i]), BATTLEMON_MOVE_EFFECTS_MASK, NULL) &
              MOVE_EFFECT_UNDERWATER) ||
             (BattleMon_Get(battleCtx, fn_8017E954(opponents[i]), BATTLEMON_MOVE_EFFECTS_MASK, NULL) &
              MOVE_EFFECT_SHADOW_FORCE))) {
            score = fn_8017F244(score, 20);
        }
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        if (fn_80180618(trainer, allies[i], ABILITY_LIMBER) == TRUE ||
            fn_80180618(trainer, allies[i], ABILITY_SHIELD_DUST) == TRUE ||
            fn_80180618(trainer, allies[i], ABILITY_GUTS) == TRUE ||
            fn_80180618(trainer, allies[i], ABILITY_QUICK_FEET) == TRUE || fn_80180B9C(trainer, allies[i]) == FALSE) {
            score = fn_8017F244(score, 20);
            break;
        }
    }
    if (fn_8017EB98(ownSide) & SIDE_CONDITION_SAFEGUARD) {
        score = fn_8017F244(score, 5);
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        if (fn_80180618(trainer, allies[i], ABILITY_LEAF_GUARD) == TRUE && weather == BATTLE_WEATHER_SUNNY) {
            score = fn_8017F244(score, 5);
        }
    }
    if (lastMove == MOVE_PROTECT || lastMove == MOVE_DETECT || lastMove == MOVE_ENDURE) {
        score = fn_8017F244(score, -30);
    }
    for (i = 0; i < allyCount; i++) {
        u16 curHP;
        if (attacker == allies[i]) {
            continue;
        }
        curHP = fn_80180A9C(trainer, allies[i]);
        if (curHP <= fn_8019C308(trainer, attacker, move, allies[i], 0)) {
            score = fn_8017F244(score, -50);
        }
    }
    score = fn_8017F244(score, fn_8017F5C0(trainer, move) / -5);
    for (i = 0; i < opponentCount; i++) {
        if (fn_80180618(trainer, opponents[i], ABILITY_VOLT_ABSORB) == TRUE ||
            fn_80180618(trainer, opponents[i], ABILITY_MOTOR_DRIVE) == TRUE ||
            fn_801807FC(trainer, opponents[i], TYPE_GROUND) == TRUE) {
            score = fn_8017F244(score, -30);
        }
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        if (fn_80180D1C(trainer, allies[i], attacker) > 0 &&
            ((BattleMon_Get(battleCtx, fn_8017E954(opponents[i]), BATTLEMON_MOVE_EFFECTS_MASK, NULL) &
              MOVE_EFFECT_AIRBORNE) ||
             (BattleMon_Get(battleCtx, fn_8017E954(opponents[i]), BATTLEMON_MOVE_EFFECTS_MASK, NULL) &
              MOVE_EFFECT_UNDERGROUND) ||
             (BattleMon_Get(battleCtx, fn_8017E954(opponents[i]), BATTLEMON_MOVE_EFFECTS_MASK, NULL) &
              MOVE_EFFECT_UNDERWATER) ||
             (BattleMon_Get(battleCtx, fn_8017E954(opponents[i]), BATTLEMON_MOVE_EFFECTS_MASK, NULL) &
              MOVE_EFFECT_SHADOW_FORCE))) {
            score = fn_8017F244(score, -30);
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_80180618(trainer, opponents[i], ABILITY_LIMBER) == TRUE ||
            fn_80180618(trainer, opponents[i], ABILITY_SHIELD_DUST) == TRUE ||
            fn_80180618(trainer, opponents[i], ABILITY_GUTS) == TRUE ||
            fn_80180618(trainer, opponents[i], ABILITY_QUICK_FEET) == TRUE ||
            fn_80180B9C(trainer, opponents[i]) == FALSE ||
            (fn_8017EBB0(opponents[i]) & VOLATILE_CONDITION_SUBSTITUTE)) {
            score = fn_8017F244(score, -5);
        }
    }
    if (fn_8017EB98(otherSide) & SIDE_CONDITION_SAFEGUARD) {
        score = fn_8017F244(score, -10);
    }
    for (i = 0; i < opponentCount; i++) {
        if ((fn_80180618(trainer, opponents[i], ABILITY_LEAF_GUARD) == TRUE && weather == BATTLE_WEATHER_SUNNY) ||
            (fn_80180618(trainer, opponents[i], ABILITY_HYDRATION) == TRUE && weather == BATTLE_WEATHER_RAINING)) {
            score = fn_8017F244(score, -5);
        }
    }
    return score;
}

// TODO Entry 173 of lbl_804225D8
s32 fn_801BB1E8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    u16 moves[28];
    Unk8048DFB8 *allies[8];
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    u16 lastMove;
    u16 i;
    u16 j;
    Unk8017CDD8 *ownSide = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OWN_SIDE, attacker);
    Unk8017CDD8 *otherSide = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE, attacker);
    u8 weather = fn_80181718(trainer, NULL, TRUE);
    u32 moveType = fn_8017F464(trainer, move, attacker);
    BattleSystem *battleSys = fn_803AC828();
    BattleContext *battleCtx = BattleSystem_GetBattleContext(fn_803AC828());
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u16 allyCount;
    fn_801C0AAC(UNK_801C0AAC_PARTNER_BATTLER, attacker);
    allyCount = fn_801C03A0(lbl_8063F248, trainer, allies, TRUE, TRUE);
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        lastMove = fn_80181380(trainer, allies[i]);
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        if (fn_80180618(trainer, allies[i], ABILITY_FLASH_FIRE) == TRUE) {
            score = fn_8017F244(0, 20);
            break;
        }
    }
    for (i = 0; i < allyCount; i++) {
        s16 power;
        if (attacker == allies[i]) {
            continue;
        }
        power = fn_8017F5C8(trainer, attacker, move);
        if (fn_801808E8(trainer, allies[i], moveType, power) == TYPE_EFFECTIVENESS_NOT_VERY) {
            score = fn_8017F244(score, 0);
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
            if (moves[j] == MOVE_PROTECT || moves[j] == MOVE_DETECT || moves[j] == MOVE_ENDURE) {
                score = fn_8017F244(score, 10);
                break;
            }
        }
        if (j < moveCount) {
            break;
        }
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_PROTECT, NULL) == TRUE ||
        fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_DETECT, NULL) == TRUE ||
        fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_ENDURE, NULL) == TRUE) {
        score = fn_8017F244(score, 70);
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        if (fn_8017EBB0(allies[i]) & VOLATILE_CONDITION_SUBSTITUTE) {
            score = fn_8017F244(score, 50);
        }
    }
    score = fn_8017F244(score, fn_8017F5C0(trainer, move) / 10);
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        // The speed is that of the ally, but the move effects are read from the opponent of the same index.
        if (fn_80180D1C(trainer, attacker, allies[i]) > 0 &&
            ((BattleMon_Get(battleCtx, fn_8017E954(opponents[i]), BATTLEMON_MOVE_EFFECTS_MASK, NULL) &
              MOVE_EFFECT_AIRBORNE) ||
             (BattleMon_Get(battleCtx, fn_8017E954(opponents[i]), BATTLEMON_MOVE_EFFECTS_MASK, NULL) &
              MOVE_EFFECT_UNDERGROUND) ||
             (BattleMon_Get(battleCtx, fn_8017E954(opponents[i]), BATTLEMON_MOVE_EFFECTS_MASK, NULL) &
              MOVE_EFFECT_UNDERWATER) ||
             (BattleMon_Get(battleCtx, fn_8017E954(opponents[i]), BATTLEMON_MOVE_EFFECTS_MASK, NULL) &
              MOVE_EFFECT_SHADOW_FORCE))) {
            score = fn_8017F244(score, 20);
        }
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        if (fn_80180618(trainer, allies[i], ABILITY_WATER_VEIL) == TRUE ||
            fn_80180618(trainer, allies[i], ABILITY_SHIELD_DUST) == TRUE ||
            fn_80180618(trainer, allies[i], ABILITY_GUTS) == TRUE ||
            fn_80180618(trainer, allies[i], ABILITY_QUICK_FEET) == TRUE || fn_80180B9C(trainer, allies[i]) == FALSE ||
            fn_801807FC(trainer, allies[i], TYPE_FIRE) == TRUE) {
            score = fn_8017F244(score, 5);
        }
    }
    if (fn_8017EB98(ownSide) & SIDE_CONDITION_SAFEGUARD) {
        score = fn_8017F244(score, 5);
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        if (fn_80180618(trainer, allies[i], ABILITY_LEAF_GUARD) == TRUE && weather == BATTLE_WEATHER_SUNNY) {
            score = fn_8017F244(score, 5);
        }
    }
    if (lastMove == MOVE_PROTECT || lastMove == MOVE_DETECT || lastMove == MOVE_ENDURE) {
        score = fn_8017F244(score, -30);
    }
    for (i = 0; i < allyCount; i++) {
        u16 curHP;
        if (attacker == allies[i]) {
            continue;
        }
        curHP = fn_80180A9C(trainer, allies[i]);
        if (curHP <= fn_8019C308(trainer, attacker, move, allies[i], 0)) {
            score = fn_8017F244(score, -50);
        }
    }
    score = fn_8017F244(score, fn_8017F5C0(trainer, move) / -5);
    for (i = 0; i < opponentCount; i++) {
        if (fn_80180618(trainer, opponents[i], ABILITY_FLASH_FIRE) == TRUE) {
            score = fn_8017F244(score, -30);
            break;
        }
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        if (fn_80180D1C(trainer, allies[i], attacker) > 0 &&
            ((BattleMon_Get(battleCtx, fn_8017E954(opponents[i]), BATTLEMON_MOVE_EFFECTS_MASK, NULL) &
              MOVE_EFFECT_AIRBORNE) ||
             (BattleMon_Get(battleCtx, fn_8017E954(opponents[i]), BATTLEMON_MOVE_EFFECTS_MASK, NULL) &
              MOVE_EFFECT_UNDERGROUND) ||
             (BattleMon_Get(battleCtx, fn_8017E954(opponents[i]), BATTLEMON_MOVE_EFFECTS_MASK, NULL) &
              MOVE_EFFECT_UNDERWATER) ||
             (BattleMon_Get(battleCtx, fn_8017E954(opponents[i]), BATTLEMON_MOVE_EFFECTS_MASK, NULL) &
              MOVE_EFFECT_SHADOW_FORCE))) {
            score = fn_8017F244(score, -30);
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_80180618(trainer, opponents[i], ABILITY_WATER_VEIL) == TRUE ||
            fn_80180618(trainer, opponents[i], ABILITY_SHIELD_DUST) == TRUE ||
            fn_80180618(trainer, opponents[i], ABILITY_GUTS) == TRUE ||
            fn_80180618(trainer, opponents[i], ABILITY_QUICK_FEET) == TRUE ||
            fn_80180B9C(trainer, opponents[i]) == FALSE ||
            (fn_8017EBB0(opponents[i]) & VOLATILE_CONDITION_SUBSTITUTE)) {
            score = fn_8017F244(score, -5);
        }
    }
    if (fn_8017EB98(otherSide) & SIDE_CONDITION_SAFEGUARD) {
        score = fn_8017F244(score, -10);
    }
    for (i = 0; i < opponentCount; i++) {
        if ((fn_80180618(trainer, opponents[i], ABILITY_LEAF_GUARD) == TRUE && weather == BATTLE_WEATHER_SUNNY) ||
            (fn_80180618(trainer, opponents[i], ABILITY_HYDRATION) == TRUE && weather == BATTLE_WEATHER_RAINING)) {
            score = fn_8017F244(score, -5);
        }
    }
    return score;
}

// TODO Entry 174 of lbl_804225D8
s32 fn_801BBB10(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    u16 i;
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE, attacker);
    u8 attackerGender = fn_801C4600(attacker);
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    for (i = 0; i < opponentCount; i++) {
        u16 attack = fn_801800D0(NULL, opponents[i]);
        u16 spAttack = fn_80180190(NULL, opponents[i]);
        u8 gender = fn_801C4600(opponents[i]);
        if (spAttack > attack && ((attackerGender == GENDER_MALE && gender == GENDER_FEMALE) ||
                                  (attackerGender == GENDER_FEMALE && gender == GENDER_MALE))) {
            score = fn_8017F244(score, 10);
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    for (i = 0; i < opponentCount; i++) {
        u8 gender = fn_801C4600(opponents[i]);
        if ((fn_80180618(trainer, opponents[i], ABILITY_OBLIVIOUS) == TRUE ||
             fn_80180618(trainer, opponents[i], ABILITY_WHITE_SMOKE) == TRUE ||
             fn_80180618(trainer, opponents[i], ABILITY_CLEAR_BODY) == TRUE ||
             (fn_8017EBB0(opponents[i]) & VOLATILE_CONDITION_SUBSTITUTE)) &&
            ((attackerGender == GENDER_MALE && gender == GENDER_FEMALE) ||
             (attackerGender == GENDER_FEMALE && gender == GENDER_MALE))) {
            score = fn_8017F244(score, -10);
        }
    }
    if (fn_8017EB98(side) & SIDE_CONDITION_MIST) {
        score = fn_8017F244(score, -20);
    }
    for (i = 0; i < opponentCount; i++) {
        u8 gender = fn_801C4600(opponents[i]);
        if (fn_80181810(trainer, opponents[i]) == 0 && ((attackerGender == GENDER_MALE && gender == GENDER_FEMALE) ||
                                                        (attackerGender == GENDER_FEMALE && gender == GENDER_MALE))) {
            score = fn_8017F244(score, -10);
        }
    }
    return score;
}

// TODO Entry 175 of lbl_804225D8
s32 fn_801BBDC4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *opponents[8];
    Unk8048DFB8 *allies[8];
    s32 score = 0;
    u16 partySlot = 0;
    u16 allyCount = fn_801C03A0(lbl_8063F248, trainer, allies, TRUE, TRUE);
    u16 opponentCount;
    u16 i;
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE, attacker);
    fn_801C0AAC(UNK_801C0AAC_PARTNER_BATTLER, attacker);
    opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    if (!(fn_8017EB98(side) & SIDE_CONDITION_STEALTH_ROCK)) {
        score = fn_8017F244(0, 20);
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        if (fn_80182350(trainer, allies[i], MOVE_DEFOG) == 2) {
            score = fn_8017F244(score, -5);
        }
    }
    for (i = 0; i < opponentCount; i++) {
        Unk8048DFA8 *opponent = fn_801BF694(NULL, opponents[i]);
        if (fn_80181554(trainer, NULL, opponents[i], NULL) || fn_801C116C(opponent, &partySlot) == NULL) {
            score = fn_8017F244(score, -50);
            break;
        }
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_STEALTH_ROCK, NULL) == TRUE) {
        score = fn_8017F244(score, -100);
    }
    return score;
}

// TODO Entry 176 of lbl_804225D8
s32 fn_801BBFD0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *allies[8];
    Unk8048DFB8 *opponents[8];
    u16 allyCount = fn_801C03A0(lbl_8063F248, trainer, allies, TRUE, TRUE);
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    s32 score = fn_8017F244(0, 10);
    u16 i;
    BOOL found;
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80181810(trainer, attacker) >= 12) {
        score = fn_8017F244(score, -10);
    }
    found = FALSE;
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        if (fn_80180618(trainer, allies[i], ABILITY_LIGHTNING_ROD) == TRUE) {
            found = TRUE;
            break;
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_80180618(trainer, opponents[i], ABILITY_LIGHTNING_ROD) == TRUE) {
            found = TRUE;
            break;
        }
    }
    if (found) {
        score = fn_8017F244(score, -200);
    }
    return score;
}

// TODO Entry 177 of lbl_804225D8
s32 fn_801BC158(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    u16 moves[28];
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u16 i;
    u16 j;
    if (fn_8017EBC8(defender) & MON_CONDITION_POISON) {
        score = fn_8017F244(0, 10);
    }
    if (fn_8017EBC8(defender) & MON_CONDITION_TOXIC) {
        score = fn_8017F244(score, 15);
    }
    if (fn_8017EBC8(defender) & MON_CONDITION_BURN) {
        score = fn_8017F244(score, 10);
    }
    if (fn_8017EBC8(defender) & MON_CONDITION_PARALYSIS) {
        score = fn_8017F244(score, 20);
    }
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_CONFUSION) {
        score = fn_8017F244(score, 10);
    }
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_ATTRACT) {
        score = fn_8017F244(score, 30);
    }
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_CURSE) {
        score = fn_8017F244(score, 20);
    }
    if (fn_80181700(defender) & MOVE_EFFECT_PERISH_SONG) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80181700(defender) & MOVE_EFFECT_LEECH_SEED) {
        score = fn_8017F244(score, 10);
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_80180D1C(trainer, attacker, opponents[i]) > 0) {
            score = fn_8017F244(score, 10);
        }
    }
    if (fn_801804B8(trainer, attacker) == HOLD_EFFECT_CHARGE_SKIP) {
        score = fn_8017F244(score, 20);
    }
    for (i = 0; i < opponentCount; i++) {
        u32 found;
        u16 moveCount = fn_801810F4(trainer, opponents[i], moves, NULL, 0);
        if (moveCount == 0) {
            continue;
        }
        found = FALSE;
        for (j = 0; j < moveCount; j++) {
            if (moves[j] == MOVE_SELFDESTRUCT || moves[j] == MOVE_EXPLOSION) {
                score = fn_8017F244(score, 10);
                found = TRUE;
                break;
            }
        }
        if (found == TRUE) {
            break;
        }
    }
    if (fn_8017EBC8(attacker) & MON_CONDITION_POISON) {
        score = fn_8017F244(score, -10);
    }
    if (fn_8017EBC8(attacker) & MON_CONDITION_TOXIC) {
        score = fn_8017F244(score, -15);
    }
    if (fn_8017EBC8(attacker) & MON_CONDITION_BURN) {
        score = fn_8017F244(score, -10);
    }
    if (fn_8017EBC8(attacker) & MON_CONDITION_PARALYSIS) {
        score = fn_8017F244(score, -20);
    }
    if (fn_8017EBB0(attacker) & VOLATILE_CONDITION_CONFUSION) {
        score = fn_8017F244(score, -10);
    }
    if (fn_8017EBB0(attacker) & VOLATILE_CONDITION_ATTRACT) {
        score = fn_8017F244(score, -30);
    }
    if (fn_8017EBB0(attacker) & VOLATILE_CONDITION_CURSE) {
        score = fn_8017F244(score, -20);
    }
    if (fn_80181700(attacker) & MOVE_EFFECT_PERISH_SONG) {
        score = fn_8017F244(score, -30);
    }
    if (fn_80181700(attacker) & MOVE_EFFECT_LEECH_SEED) {
        score = fn_8017F244(score, -10);
    }
    if (fn_80181700(attacker) & MOVE_EFFECT_LOCK_ON) {
        score = fn_8017F244(score, -20);
    }
    return score;
}

// TODO Entry 178 of lbl_804225D8
s32 fn_801BC524(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    u16 moves[28];
    Unk8048DFB8 *allies[8];
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    u16 lastMove;
    u32 moveType = fn_8017F464(trainer, move, attacker);
    BattleSystem *battleSys = fn_803AC828();
    BattleContext *battleCtx = BattleSystem_GetBattleContext(fn_803AC828());
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u16 allyCount;
    u16 i;
    u16 j;
    fn_801C0AAC(UNK_801C0AAC_PARTNER_BATTLER, attacker);
    allyCount = fn_801C03A0(lbl_8063F248, trainer, allies, TRUE, TRUE);
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        lastMove = fn_80181380(trainer, allies[i]);
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        if (fn_80180618(trainer, allies[i], ABILITY_WATER_ABSORB) == TRUE ||
            fn_80180618(trainer, allies[i], ABILITY_DRY_SKIN) == TRUE) {
            score = fn_8017F244(0, 20);
            break;
        }
    }
    for (i = 0; i < allyCount; i++) {
        s16 power;
        if (attacker == allies[i]) {
            continue;
        }
        power = fn_8017F5C8(trainer, attacker, move);
        if (fn_801808E8(trainer, allies[i], moveType, power) == TYPE_EFFECTIVENESS_NOT_VERY) {
            score = fn_8017F244(score, 0);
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
            if (moves[j] == MOVE_PROTECT || moves[j] == MOVE_DETECT || moves[j] == MOVE_ENDURE) {
                score = fn_8017F244(score, 10);
                break;
            }
        }
        if (j < moveCount) {
            break;
        }
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_PROTECT, NULL) == TRUE ||
        fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_DETECT, NULL) == TRUE ||
        fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_ENDURE, NULL) == TRUE) {
        score = fn_8017F244(score, 70);
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        if (fn_8017EBB0(allies[i]) & VOLATILE_CONDITION_SUBSTITUTE) {
            score = fn_8017F244(score, 50);
        }
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        // The speed is that of the ally, but the move effects are read from the opponent of the same index.
        if (fn_80180D1C(trainer, attacker, allies[i]) > 0 &&
            ((BattleMon_Get(battleCtx, fn_8017E954(opponents[i]), BATTLEMON_MOVE_EFFECTS_MASK, NULL) &
              MOVE_EFFECT_AIRBORNE) ||
             (BattleMon_Get(battleCtx, fn_8017E954(opponents[i]), BATTLEMON_MOVE_EFFECTS_MASK, NULL) &
              MOVE_EFFECT_UNDERGROUND) ||
             (BattleMon_Get(battleCtx, fn_8017E954(opponents[i]), BATTLEMON_MOVE_EFFECTS_MASK, NULL) &
              MOVE_EFFECT_SHADOW_FORCE))) {
            score = fn_8017F244(score, 20);
        }
    }
    if (lastMove == MOVE_PROTECT || lastMove == MOVE_DETECT || lastMove == MOVE_ENDURE) {
        score = fn_8017F244(score, -30);
    }
    for (i = 0; i < allyCount; i++) {
        u16 curHP;
        if (attacker == allies[i]) {
            continue;
        }
        curHP = fn_80180A9C(trainer, allies[i]);
        if (curHP <= fn_8019C308(trainer, attacker, move, allies[i], 0)) {
            score = fn_8017F244(score, -50);
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_80180618(trainer, opponents[i], ABILITY_WATER_ABSORB) == TRUE ||
            fn_80180618(trainer, opponents[i], ABILITY_DRY_SKIN) == TRUE) {
            score = fn_8017F244(score, -30);
            break;
        }
    }
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        if (fn_80180D1C(trainer, allies[i], attacker) > 0 &&
            ((BattleMon_Get(battleCtx, fn_8017E954(opponents[i]), BATTLEMON_MOVE_EFFECTS_MASK, NULL) &
              MOVE_EFFECT_AIRBORNE) ||
             (BattleMon_Get(battleCtx, fn_8017E954(opponents[i]), BATTLEMON_MOVE_EFFECTS_MASK, NULL) &
              MOVE_EFFECT_UNDERGROUND) ||
             (BattleMon_Get(battleCtx, fn_8017E954(opponents[i]), BATTLEMON_MOVE_EFFECTS_MASK, NULL) &
              MOVE_EFFECT_SHADOW_FORCE))) {
            score = fn_8017F244(score, -30);
        }
    }
    return score;
}

// TODO Entry 179 of lbl_804225D8
s32 fn_801BCB1C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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

// TODO Entry 180 of lbl_804225D8
s32 fn_801BCBF0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    u16 moves[28];
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u16 moveCount = fn_801810F4(trainer, attacker, moves, NULL, 1);
    u16 i;
    u16 j;
    if (fn_80181380(trainer, attacker) == MOVE_IMPRISON) {
        score = fn_8017F244(0, 20);
    }
    score = fn_8017F244(score, (u16)fn_8017E900() % 21);
    for (i = 0; i < opponentCount; i++) {
        for (j = 0; j < moveCount; j++) {
            if (moves[j] == fn_80181380(trainer, defender)) {
                score = fn_8017F244(score, -30);
                break;
            }
        }
    }
    if (fn_80180D1C(trainer, attacker, defender) > 0 && fn_80181380(trainer, defender) == MOVE_NONE) {
        score = fn_8017F244(score, -50);
    }
    return score;
}

// TODO Entry 181 of lbl_804225D8
s32 fn_801BCD60(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u16 i;
    if (fn_80180D1C(trainer, attacker, defender) > 0 &&
        (fn_801824F8(trainer, defender, MOVE_RAIN_DANCE) == 1 || fn_801824F8(trainer, defender, MOVE_SUNNY_DAY) == 1 ||
         fn_801824F8(trainer, defender, MOVE_HAIL) == 1 || fn_801824F8(trainer, defender, MOVE_SANDSTORM) == 1)) {
        score = fn_8017F244(0, 30);
    }
    if (fn_801824F8(trainer, defender, MOVE_FOLLOW_ME) == 1) {
        score = fn_8017F244(score, 30);
    }
    score = fn_8017F244(score, (u16)fn_8017E900() % 11);
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    return score;
}

// TODO Entry 182 of lbl_804225D8
s32 fn_801BCEF8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *allies[8];
    Unk8048DFB8 *opponents[8];
    u16 allyCount = fn_801C03A0(lbl_8063F248, trainer, allies, TRUE, TRUE);
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    s32 score = fn_8017F244(0, fn_8017F5C0(trainer, move) / 5);
    u16 i;
    BOOL found;
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80181718(trainer, NULL, TRUE) == BATTLE_WEATHER_RAINING) {
        score = fn_8017F244(score, 5);
    }
    if (fn_80180B9C(trainer, defender) == FALSE || fn_80180618(trainer, defender, ABILITY_LIMBER) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_SHIELD_DUST) == TRUE) {
        score = fn_8017F244(score, -5);
    }
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
        score = fn_8017F244(score, -5);
    }
    if (fn_8018E388(lbl_8063F248) & FIELD_CONDITION_TRICK_ROOM) {
        score = fn_8017F244(score, -5);
    }
    found = FALSE;
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        if (fn_80180618(trainer, allies[i], ABILITY_LIGHTNING_ROD) == TRUE) {
            found = TRUE;
            break;
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_80180618(trainer, opponents[i], ABILITY_LIGHTNING_ROD) == TRUE) {
            found = TRUE;
            break;
        }
    }
    if (found) {
        score = fn_8017F244(score, -200);
    }
    return score;
}

// TODO Entry 183 of lbl_804225D8
s32 fn_801BD134(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8017CE00 *members[24];
    s32 score;
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE, attacker);
    u8 weather = fn_80181718(trainer, NULL, TRUE);
    u16 memberCount = fn_801C05F0(NULL, trainer, members, FALSE, TRUE);
    u8 i;
    score = fn_8017F244(0, fn_8017F5C0(trainer, move) / 6);
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80181718(trainer, NULL, TRUE) == BATTLE_WEATHER_HAILING) {
        score = fn_8017F244(score, 5);
    }
    for (i = 0; i < memberCount; i++) {
        if (fn_801AA548(members[i]) & MON_CONDITION_FREEZE) {
            score = fn_8017F244(score, -5);
            break;
        }
    }
    if (fn_80180B9C(trainer, defender) == FALSE || fn_80180618(trainer, defender, ABILITY_MAGMA_ARMOR) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_SHIELD_DUST) == TRUE ||
        fn_801807FC(trainer, defender, TYPE_ICE) == TRUE) {
        score = fn_8017F244(score, -3);
    }
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
        score = fn_8017F244(score, -3);
    }
    if (fn_8017EB98(side) & SIDE_CONDITION_SAFEGUARD) {
        score = fn_8017F244(score, -6);
    }
    if ((fn_80180618(trainer, defender, ABILITY_LEAF_GUARD) == TRUE && weather == BATTLE_WEATHER_SUNNY) ||
        (fn_80180618(trainer, defender, ABILITY_HYDRATION) == TRUE && weather == BATTLE_WEATHER_RAINING)) {
        score = fn_8017F244(score, -3);
    }
    return score;
}

// TODO Entry 184 of lbl_804225D8
s32 fn_801BD37C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u16 i;
    if (fn_80180618(trainer, defender, ABILITY_SPEED_BOOST) == TRUE) {
        score = fn_8017F244(0, 30);
    }
    if (fn_80180618(trainer, defender, ABILITY_VOLT_ABSORB) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_MOTOR_DRIVE) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80180618(trainer, defender, ABILITY_WATER_ABSORB) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80180618(trainer, defender, ABILITY_INTIMIDATE) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_DOWNLOAD) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80180618(trainer, defender, ABILITY_FLASH_FIRE) == TRUE) {
        score = fn_8017F244(score, 20);
    }
    if (fn_80180618(trainer, defender, ABILITY_SWIFT_SWIM) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_CHLOROPHYLL) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_FLOWER_GIFT) == TRUE) {
        score = fn_8017F244(score, 20);
    }
    if (fn_80180618(trainer, defender, ABILITY_SNIPER) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_SUPER_LUCK) == TRUE) {
        score = fn_8017F244(score, 20);
    }
    if (fn_80180618(trainer, defender, ABILITY_HUGE_POWER) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_PURE_POWER) == TRUE) {
        score = fn_8017F244(score, 20);
    }
    if (fn_80180618(trainer, defender, ABILITY_THICK_FAT) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80180618(trainer, defender, ABILITY_MAGIC_GUARD) == TRUE) {
        score = fn_8017F244(score, 20);
    }
    if (fn_80180618(trainer, defender, ABILITY_LEVITATE) == TRUE) {
        score = fn_8017F244(score, 20);
    }
    if (fn_80180618(trainer, defender, ABILITY_ADAPTABILITY) == TRUE) {
        score = fn_8017F244(score, 20);
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    if (fn_80180618(trainer, defender, ABILITY_STENCH) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_COLOR_CHANGE) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_LIGHTNING_ROD) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_ILLUMINATE) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_RUN_AWAY) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_PICKUP) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_TRUANT) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_PLUS) == TRUE || fn_80180618(trainer, defender, ABILITY_MINUS) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_STALL) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_FORECAST) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_KLUTZ) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_SLOW_START) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_STORM_DRAIN) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_HONEY_GATHER) == TRUE) {
        score = fn_8017F244(score, -30);
    }
    return score;
}

// TODO Entry 185 of lbl_804225D8
s32 fn_801BD810(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *opponents[8];
    u16 knownMove;
    s32 score = 0;
    u16 attack = fn_801800D0(NULL, defender);
    u16 spAttack = fn_80180190(NULL, defender);
    u16 defense = fn_80180130(NULL, defender);
    u16 spDefense = fn_801801F0(NULL, defender);
    u16 opponentCount;
    u16 lastMove;
    u8 statusMoveCount;
    u16 i;
    u32 moveIdx;
    knownMove = 0;
    opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    lastMove = fn_80181380(trainer, defender);
    if (fn_80181554(trainer, NULL, defender, NULL)) {
        score = fn_8017F244(0, 10);
    }
    if (fn_801AC4CC(defender)) {
        u16 lockedMove = fn_801AC4CC(defender);
        if (fn_8017F630(trainer, lockedMove, 1) == TRUE) {
            score = fn_8017F244(score, 10);
        }
    }
    if ((fn_801804B8(trainer, defender) == HOLD_EFFECT_CHOICE_ATK ||
         fn_801804B8(trainer, defender) == HOLD_EFFECT_CHOICE_SPEED ||
         fn_801804B8(trainer, defender) == HOLD_EFFECT_CHOICE_SPATK) &&
        lbl_8063CE34.moveData.fn_80392BA0(lastMove)) {
        score = fn_8017F244(score, 10);
    }
    if (fn_801B8C44(defender)) {
        score = fn_8017F244(score, 10);
    }
    statusMoveCount = 0;
    for (i = 0; i < opponentCount; i++) {
        for (moveIdx = 0; moveIdx < 28; moveIdx++) {
            if (fn_80182624(trainer, opponents[i], &knownMove, moveIdx) == 2 &&
                fn_8017F630(trainer, knownMove, 1) == TRUE) {
                statusMoveCount++;
            }
        }
    }
    score = fn_8017F244(score, statusMoveCount * 10);
    if (attack + spAttack > defense + spDefense) {
        score = fn_8017F244(score, 10);
    }
    if (defense + spDefense > attack + spAttack) {
        score = fn_8017F244(score, -40);
    }
    if (fn_801AC4CC(defender) && lbl_8063CE34.moveData.fn_80392BA0(fn_801AC4CC(defender)) == 0) {
        score = fn_8017F244(score, -150);
    }
    if ((fn_801804B8(trainer, defender) == HOLD_EFFECT_CHOICE_ATK ||
         fn_801804B8(trainer, defender) == HOLD_EFFECT_CHOICE_SPEED ||
         fn_801804B8(trainer, defender) == HOLD_EFFECT_CHOICE_SPATK) &&
        lbl_8063CE34.moveData.fn_80392BA0(lastMove) == 0) {
        score = fn_8017F244(score, -150);
    }
    return score;
}

// TODO Entry 186 of lbl_804225D8
s32 fn_801BDB48(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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

// TODO Entry 187 of lbl_804225D8
s32 fn_801BDC24(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *opponents[8];
    Unk8048DFB8 *allies[8];
    s32 score = 0;
    u8 weather = fn_80181718(trainer, NULL, TRUE);
    u16 allyCount = fn_801C03A0(lbl_8063F248, trainer, allies, TRUE, TRUE);
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u16 i;
    u32 isFaster;
    BOOL found;
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(0, 10);
            break;
        }
    }
    isFaster = FALSE;
    for (i = 0; i < allyCount; i++) {
        if (fn_80180D1C(trainer, defender, allies[i]) > 0) {
            isFaster = TRUE;
            break;
        }
    }
    if (isFaster == TRUE) {
        score = fn_8017F244(score, 10);
    }
    for (i = 0; i < 14; i++) {
        if (fn_801C06CC(NULL, trainer, TRUE, TRUE, lbl_80421812[i], defender) == TRUE) {
            score = fn_8017F244(score, -100);
            break;
        }
    }
    if (fn_80180618(trainer, defender, ABILITY_GUTS) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_QUICK_FEET) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_MARVEL_SCALE) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_VOLT_ABSORB) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_MOTOR_DRIVE) == TRUE) {
        score = fn_8017F244(score, -30);
    }
    if (fn_80180618(trainer, defender, ABILITY_HYDRATION) == TRUE && (weather & BATTLE_WEATHER_RAINING)) {
        score = fn_8017F244(score, -20);
    }
    found = FALSE;
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        if (fn_80180618(trainer, allies[i], ABILITY_LIGHTNING_ROD) == TRUE) {
            found = TRUE;
            break;
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_80180618(trainer, opponents[i], ABILITY_LIGHTNING_ROD) == TRUE) {
            found = TRUE;
            break;
        }
    }
    if (found) {
        score = fn_8017F244(score, -200);
    }
    if (fn_8018E388(lbl_8063F248) & FIELD_CONDITION_TRICK_ROOM) {
        score = fn_8017F244(score, -5);
    }
    return score;
}

// TODO Entry 188 of lbl_804225D8
s32 fn_801BDF38(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *allies[8];
    Unk8048DFB8 *opponents[8];
    s32 score;
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE, attacker);
    u16 allyCount = fn_801C03A0(lbl_8063F248, trainer, allies, TRUE, TRUE);
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u16 i;
    BOOL found;
    score = fn_8017F244(0, fn_8017F5C0(trainer, move) / 5);
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80180B9C(trainer, defender) == FALSE || fn_80180618(trainer, defender, ABILITY_LIMBER) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_SHIELD_DUST) == TRUE) {
        score = fn_8017F244(score, -5);
    }
    if (fn_8017EBB0(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
        score = fn_8017F244(score, -5);
    }
    if (fn_8018E388(lbl_8063F248) & FIELD_CONDITION_TRICK_ROOM) {
        score = fn_8017F244(score, -5);
    }
    found = FALSE;
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        if (fn_80180618(trainer, allies[i], ABILITY_LIGHTNING_ROD) == TRUE) {
            found = TRUE;
            break;
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_80180618(trainer, opponents[i], ABILITY_LIGHTNING_ROD) == TRUE) {
            found = TRUE;
            break;
        }
    }
    if (found) {
        score = fn_8017F244(score, -200);
    }
    if (fn_8017EB98(side) & SIDE_CONDITION_SAFEGUARD) {
        score = fn_8017F244(score, -5);
    }
    return score;
}

// TODO Entry 189 of lbl_804225D8
s32 fn_801BE174(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *allies[8];
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    u16 allyCount = fn_801C03A0(lbl_8063F248, trainer, allies, TRUE, TRUE);
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u8 evasionStage = fn_80181878(trainer, defender);
    u8 accuracyStage;
    u16 i;
    BOOL found;
    if (evasionStage > 6) {
        score = fn_8017F244(0, (evasionStage - 6) * 5);
    }
    accuracyStage = fn_80181858(trainer, attacker);
    if (accuracyStage < 6) {
        score = fn_8017F244(score, (accuracyStage - 6) * 5);
    }
    if (fn_801C06CC(NULL, trainer, TRUE, TRUE, MOVE_HELPING_HAND, NULL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    found = FALSE;
    for (i = 0; i < allyCount; i++) {
        if (attacker == allies[i]) {
            continue;
        }
        if (fn_80180618(trainer, allies[i], ABILITY_LIGHTNING_ROD) == TRUE) {
            found = TRUE;
            break;
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_80180618(trainer, opponents[i], ABILITY_LIGHTNING_ROD) == TRUE) {
            found = TRUE;
            break;
        }
    }
    if (found) {
        score = fn_8017F244(score, -200);
    }
    return score;
}

// TODO Entry 190 of lbl_804225D8
s32 fn_801BE324(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8017CE00 *members[24];
    u16 moves[28];
    Unk8048DFB8 *opponents[8];
    s32 score;
    u16 i;
    u8 memberCount = fn_801C05F0(NULL, trainer, members, TRUE, TRUE);
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u16 j;
    u8 count = 0;
    for (i = 0; i < memberCount; i++) {
        u16 moveCount = fn_80180ED4(trainer, members[i], moves, NULL, 1);
        if (moveCount == 0) {
            continue;
        }
        for (j = 0; j < moveCount; j++) {
            if (moves[j] == MOVE_VITAL_THROW || moves[j] == MOVE_ROAR || moves[j] == MOVE_WHIRLWIND ||
                moves[j] == MOVE_TRICK_ROOM) {
                count++;
                break;
            }
        }
    }
    score = fn_8017F244(0, count * 10);
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    return score;
}

// TODO Entry 191 of lbl_804225D8
s32 fn_801BE488(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u16 i;
    if (fn_80180618(trainer, defender, ABILITY_SWIFT_SWIM) == TRUE) {
        score = fn_8017F244(0, 30);
    }
    if (fn_80180618(trainer, defender, ABILITY_NO_GUARD) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80180618(trainer, defender, ABILITY_CHLOROPHYLL) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80180618(trainer, defender, ABILITY_SPEED_BOOST) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80180618(trainer, defender, ABILITY_VOLT_ABSORB) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80180618(trainer, defender, ABILITY_WATER_ABSORB) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80180618(trainer, defender, ABILITY_FLASH_FIRE) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80180618(trainer, defender, ABILITY_WONDER_GUARD) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80180618(trainer, defender, ABILITY_LEVITATE) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80180618(trainer, defender, ABILITY_LIGHTNING_ROD) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80180618(trainer, defender, ABILITY_FLOWER_GIFT) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80180618(trainer, defender, ABILITY_STORM_DRAIN) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80180618(trainer, defender, ABILITY_PURE_POWER) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80180618(trainer, defender, ABILITY_HUGE_POWER) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80180618(trainer, defender, ABILITY_ADAPTABILITY) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    if (fn_80180618(trainer, defender, ABILITY_QUICK_FEET) == TRUE) {
        score = fn_8017F244(score, 30);
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    if (fn_80180618(trainer, defender, ABILITY_MULTITYPE) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_TRUANT) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_SLOW_START) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_FRISK) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_HONEY_GATHER) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_STENCH) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_INTIMIDATE) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_SAND_STREAM) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_ILLUMINATE) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_DRIZZLE) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_RUN_AWAY) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_PICKUP) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_DROUGHT) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_DOWNLOAD) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_KLUTZ) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_ANTICIPATION) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_FOREWARN) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_SNOW_WARNING) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_INSOMNIA) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_VITAL_SPIRIT) == TRUE) {
        score = fn_8017F244(score, -30);
    }
    return score;
}

// TODO Entry 192 of lbl_804225D8
s32 fn_801BE9A4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8017CE00 *members[24];
    u16 moves[28];
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    u16 knownMove = 0;
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OWN_SIDE, attacker);
    u16 opponentCount;
    u16 i;
    u16 j;
    u32 moveIdx;
    u8 knownCount;
    u8 count;
    u8 memberCount;
    memberCount = fn_801C05F0(NULL, trainer, members, TRUE, TRUE);
    opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    if (!(fn_8017EB98(side) & SIDE_CONDITION_SAFEGUARD)) {
        score = fn_8017F244(0, 20);
    }
    knownCount = 0;
    for (i = 0; i < opponentCount; i++) {
        for (moveIdx = 0; moveIdx < 28; moveIdx++) {
            if (fn_80182624(trainer, opponents[i], &knownMove, moveIdx) == 2) {
                for (j = 0; j < 14; j++) {
                    if (knownMove == lbl_80421812[j]) {
                        knownCount++;
                        break;
                    }
                }
                for (j = 0; j < 5; j++) {
                    if (knownMove == lbl_80421808[j]) {
                        knownCount++;
                    }
                }
            }
        }
    }
    score = fn_8017F244(score, knownCount * 10);
    count = 0;
    for (i = 0; i < memberCount; i++) {
        u16 moveCount = fn_80180ED4(trainer, members[i], moves, NULL, 1);
        if (moveCount == 0) {
            continue;
        }
        for (j = 0; j < moveCount; j++) {
            if (moves[j] == MOVE_SWAGGER || moves[j] == MOVE_FLATTER) {
                count++;
                break;
            }
        }
    }
    score = fn_8017F244(score, count * 5);
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_80182350(trainer, opponents[i], MOVE_DEFOG) == 2) {
            score = fn_8017F244(score, -20);
            break;
        }
    }
    return score;
}

// TODO Entry 193 of lbl_804225D8
s32 fn_801BEC5C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *opponents[8];
    Unk8048DFB8 *allies[8];
    s32 score = 0;
    u16 allyCount = fn_801C03A0(lbl_8063F248, trainer, allies, TRUE, TRUE);
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u16 i;
    for (i = 0; i < allyCount; i++) {
        if (fn_80180618(trainer, allies[i], ABILITY_SOUNDPROOF) == TRUE) {
            score = fn_8017F244(score, 10);
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_80180618(trainer, opponents[i], ABILITY_SOUNDPROOF) == TRUE) {
            score = fn_8017F244(score, -10);
        }
    }
    return score;
}

// TODO Entry 194 of lbl_804225D8
s32 fn_801BED64(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8048DFB8 *opponents[8];
    s32 score = 0;
    u16 opponentCount = fn_801C03A0(lbl_8063F248, trainer, opponents, FALSE, TRUE);
    u16 i;
    u32 moveIdx;
    u8 count;
    for (i = 0; i < opponentCount; i++) {
        if (fn_80180618(trainer, opponents[i], ABILITY_SUPER_LUCK) == TRUE ||
            fn_80180618(trainer, opponents[i], ABILITY_SNIPER) == TRUE) {
            score = fn_8017F244(score, 10);
        }
    }
    count = 0;
    for (i = 0; i < opponentCount; i++) {
        for (moveIdx = 0; moveIdx < 19; moveIdx++) {
            if (fn_80182350(trainer, opponents[i], lbl_8042182E[(u16)moveIdx]) == 2) {
                count++;
            }
        }
    }
    score = fn_8017F244(score, count * 10);
    for (i = 0; i < opponentCount; i++) {
        if (fn_801824F8(trainer, opponents[i], MOVE_SUCKER_PUNCH) == 1) {
            score = fn_8017F244(score, 10);
            break;
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if (fn_801804B8(trainer, opponents[i]) == HOLD_EFFECT_CRITRATE_UP) {
            score = fn_8017F244(score, 10);
        }
    }
    for (i = 0; i < opponentCount; i++) {
        if ((fn_801804B8(trainer, opponents[i]) == HOLD_EFFECT_CHANSEY_CRITRATE_UP &&
             fn_80180A4C(trainer, opponents[i]) == SPECIES_CHANSEY) ||
            (fn_801804B8(trainer, opponents[i]) == HOLD_EFFECT_FARFETCHD_CRITRATE_UP &&
             fn_80180A4C(trainer, opponents[i]) == SPECIES_FARFETCHD)) {
            score = fn_8017F244(score, 15);
        }
    }
    return score;
}

// TODO Entry 195 of lbl_804225D8
s32 fn_801BEFC8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    s32 score = 0;
    if (fn_80180618(trainer, defender, ABILITY_LIQUID_OOZE) == TRUE ||
        fn_80180618(trainer, defender, ABILITY_MAGIC_GUARD) == TRUE) {
        score = fn_8017F244(0, -20);
    }
    return score;
}

// TODO Entry 196 of lbl_804225D8
s32 fn_801BF040(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
s32 fn_801BF114(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
