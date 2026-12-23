#include ".unsorted/801A5A54.hpp"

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
extern u16 lbl_80421808[5];
extern Unk801C6798 lbl_804225D8[198];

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

// TODO Entry 40 of lbl_804225D8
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
    u8 terrain = fn_801ABF54(lbl_8063F24C);
    if (terrain == 8 || terrain == 6 || terrain == 2 || terrain == 3) {
        return fn_8017F244(0, 20);
    }
    return fn_8017F244(0, 10);
}

// TODO Entry 58 of lbl_804225D8
s32 fn_801ABF6C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender) {
    u16 calledMove = fn_803D5004(fn_801ABF54(lbl_8063F24C));
    if (calledMove != move) {
        return fn_8019BEC4(trainer, attacker, calledMove, defender);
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

// TODO Entry 72 of lbl_804225D8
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

// TODO Entry 100 of lbl_804225D8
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

u32 fn_801B1318(Unk8048DFA8 *trainer, Unk8048DFB8 **battlers, u32 count, u32 minStage, u32 maxStage) {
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
    u16 calledMove = fn_80185C5C(trainer, attacker);
    if (calledMove != move && calledMove != 0) {
        return fn_8019BEC4(trainer, attacker, calledMove, defender);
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

// TODO Entry 115 of lbl_804225D8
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

// TODO Entry 143 of lbl_804225D8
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

// TODO Entry 161 of lbl_804225D8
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
