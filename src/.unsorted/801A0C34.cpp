#include ".unsorted/801A0C34.hpp"

#include ".unsorted/8017E954.hpp"
#include ".unsorted/80185AE0.hpp"
#include ".unsorted/8018777C.hpp"
#include ".unsorted/8019BEC4.hpp"
#include ".unsorted/801A5A54.hpp"
#include ".unsorted/801BF200.hpp"
#include ".unsorted/8038F1CC.hpp"
#include "ds/battle/battle_lib.hpp"
#include "ds/battle/battle_script.hpp"
#include "ds/battle/battle_system.hpp"
#include "ds/constants/abilities.hpp"
#include "ds/constants/items.hpp"
#include "ds/constants/moves.hpp"
#include "ds/constants/types.hpp"

extern Unk8063F248 *lbl_8063F248;
extern Unk8063F24C *lbl_8063F24C;

inline Unk8017DB9C *Unk8017CE00_Get004(Unk8017CE00 *member) {
    if (member == NULL) {
        return NULL;
    }
    return &member->_004;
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

inline BOOL Unk8048DFB8_IsAsleep(Unk8048DFB8 *battler) {
    if (Unk8048DFB8_GetStatus(battler) & MON_CONDITION_SLEEP) {
        return TRUE;
    }
    return FALSE;
}

inline u8 Unk8048DFB8_GetLastResortCount(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->moveEffectsData->lastResortCount;
}

inline u32 Unk8017CDD8_GetSideConditions(Unk8017CDD8 *side) {
    if (side == NULL) {
        return 0;
    }
    return side->sideConditionsMask;
}

s32 fn_801A0C34(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender, u32 effectMask) {
    Unk8048DFB8 *battlers[8];
    u16 i;
    u8 first;
    u16 count;
    u32 moveType;
    u16 attackerIndex;
    u16 defenderIndex;
    Unk8048DFB8 *redirectTarget;
    u32 range;
    u16 effect;
    u8 battler = fn_8017E954(attacker);
    u8 weather = fn_80181718(trainer, NULL, 1);
    effect = fn_801C6728(move);
    if (defender == NULL) {
        return 1;
    }
    count = fn_801C0278(NULL, 1, 0, NULL, battlers);
    fn_801BF868(lbl_8063F248, battlers, 8, FALSE);
    range = fn_801C66AC(move);
    if (range == RANGE_SINGLE_TARGET || range == RANGE_RANDOM_OPPONENT) {
        moveType = fn_8017F464(trainer, move, attacker);
        redirectTarget = NULL;
        for (i = 0; i < count; i++) {
            if (attacker != battlers[i]) {
                if (((Unk8048DFB8_GetVolatileStatus(battlers[i]) & VOLATILE_CONDITION_MOVE_LOCKED) == 0 &&
                     moveType == TYPE_ELECTRIC && fn_80180618(trainer, battlers[i], ABILITY_LIGHTNING_ROD) == TRUE) ||
                    (moveType == TYPE_WATER && fn_80180618(trainer, battlers[i], ABILITY_STORM_DRAIN) == TRUE)) {
                    redirectTarget = battlers[i];
                    break;
                }
            }
        }
        if (redirectTarget != NULL && redirectTarget != defender) {
            return 0;
        }
    }
    attackerIndex = 0;
    defenderIndex = 0;
    for (i = 0; i < count; i++) {
        if (battlers[i] != NULL) {
            if (attacker == battlers[i]) {
                attackerIndex = i;
            }
            if (defender == battlers[i]) {
                defenderIndex = i;
            }
        }
    }
    first = attackerIndex < defenderIndex;
    if (effectMask == UNK_801A0C34_NO_LOCK_ON || effectMask == UNK_801A0C34_LOCK_ON) {
        if (effectMask == UNK_801A0C34_LOCK_ON && (fn_80181700(defender) & MOVE_EFFECT_LOCK_ON) &&
            battler == fn_801AAB28(defender)) {
            return -1;
        }
        if (fn_80180BD8(trainer, attacker) == TRUE && first == TRUE) {
            return 0;
        }
        if (fn_80185D20(trainer, defender, move) == TRUE) {
            return 0;
        }
        return 1;
    }
    if (fn_80185D20(trainer, defender, move) == TRUE) {
        return 0;
    }
    if (fn_80181700(defender) & MOVE_EFFECT_LOCK_ON) {
        u8 lockOnTarget = fn_801AAB28(defender);
        if (lockOnTarget == battler) {
            return -1;
        }
    }
    if (first == TRUE) {
        if ((fn_80181700(defender) & MOVE_EFFECT_AIRBORNE) &&
            effect != 146 /* BATTLE_EFFECT_FLINCH_DOUBLE_DAMAGE_FLY_OR_BOUNCE */ &&
            effect != 149 /* BATTLE_EFFECT_DOUBLE_DAMAGE_FLY_OR_BOUNCE */ && effect != BATTLE_EFFECT_THUNDER &&
            effect != 207 /* BATTLE_EFFECT_HIT_FLY */) {
            return 0;
        }
        if ((fn_80181700(defender) & MOVE_EFFECT_UNDERGROUND) && effect != 147 /* BATTLE_EFFECT_DOUBLE_DAMAGE_DIG */) {
            return 0;
        }
        if ((fn_80181700(defender) & MOVE_EFFECT_UNDERWATER) && move != MOVE_SURF && move != MOVE_WHIRLPOOL) {
            return 0;
        }
        if (fn_80181700(defender) & MOVE_EFFECT_SHADOW_FORCE) {
            return 0;
        }
    }
    if (fn_801C2418(move) == TRUE) {
        return -1;
    }
    if (fn_801C2474(move) == TRUE) {
        return -1;
    }
    return 1;
}

BOOL fn_801A1040(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u32 statusMask) {
    if (fn_80180618(trainer, battler, ABILITY_IMMUNITY) == TRUE) {
        if (statusMask == MON_CONDITION_POISON || statusMask == MON_CONDITION_TOXIC) {
            return FALSE;
        }
    } else if (fn_80180618(trainer, battler, ABILITY_OWN_TEMPO) == TRUE) {
        if (statusMask == VOLATILE_CONDITION_CONFUSION) {
            return FALSE;
        }
    } else if (fn_80180618(trainer, battler, ABILITY_LIMBER) == TRUE) {
        if (statusMask == MON_CONDITION_PARALYSIS) {
            return FALSE;
        }
    } else if (fn_80180618(trainer, battler, ABILITY_INSOMNIA) == TRUE ||
               fn_80180618(trainer, battler, ABILITY_VITAL_SPIRIT) == TRUE) {
        if (statusMask == MON_CONDITION_SLEEP) {
            return FALSE;
        }
    } else if (fn_80180618(trainer, battler, ABILITY_WATER_VEIL) == TRUE) {
        if (statusMask == MON_CONDITION_BURN) {
            return FALSE;
        }
    } else if (fn_80180618(trainer, battler, ABILITY_MAGMA_ARMOR) == TRUE) {
        if (statusMask == MON_CONDITION_FREEZE) {
            return FALSE;
        }
    } else if (fn_80180618(trainer, battler, ABILITY_OBLIVIOUS) == TRUE) {
        if (statusMask == VOLATILE_CONDITION_ATTRACT) {
            return FALSE;
        }
    }
    return TRUE;
}

u32 fn_801A11B8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 1;
}

// TODO BATTLE_EFFECT_HIT
u32 fn_801A11C0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    s32 result;
    u32 moveType = fn_8017F464(trainer, move, attacker);
    result = fn_801A0C34(trainer, attacker, move, defender, 0);
    s16 power = fn_8017F5C8(trainer, attacker, move);
    if (fn_801808E8(trainer, defender, moveType, power) == TYPE_EFFECTIVENESS_NONE) {
        result = 0;
    }
    if (result == 0) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_STATUS_SLEEP
u32 fn_801A1270(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    s32 result;
    if (Unk8048DFB8_GetVolatileStatus(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
        return 0;
    }
    if (Unk8048DFB8_GetStatus(defender) & MON_CONDITION_SLEEP) {
        return 0;
    }
    if (fn_80185B6C(trainer, defender) == TRUE) {
        return 0;
    }
    if (fn_80180B9C(trainer, defender) == FALSE) {
        return 0;
    }
    if (fn_801A1040(trainer, defender, MON_CONDITION_SLEEP) == FALSE) {
        return 0;
    }
    result = fn_801A0C34(trainer, attacker, move, defender, 0);
    if (fn_801C0A4C((Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OWN_SIDE, defender), SIDE_CONDITION_SAFEGUARD) == TRUE) {
        return 0;
    }
    return result != 0;
}

// TODO BATTLE_EFFECT_POISON_HIT
u32 fn_801A13DC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_RECOVER_HALF_DAMAGE_DEALT
u32 fn_801A13E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_BURN_HIT
u32 fn_801A13E4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_FREEZE_HIT
u32 fn_801A13E8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_PARALYZE_HIT
u32 fn_801A13EC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_HALVE_DEFENSE
u32 fn_801A13F0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
u32 fn_801A14DC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    s32 result;
    u32 moveType;
    u32 status;
    s16 power;
    moveType = fn_8017F464(trainer, move, attacker);
    if (Unk8048DFB8_GetVolatileStatus(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
        return 0;
    }
    status = Unk8048DFB8_GetStatus(defender);
    if ((status & MON_CONDITION_SLEEP) == 0) {
        return 0;
    }
    result = fn_801A0C34(trainer, attacker, move, defender, 0);
    power = fn_8017F5C8(trainer, attacker, move);
    if (fn_801808E8(trainer, defender, moveType, power) == TYPE_EFFECTIVENESS_NONE) {
        return 0;
    }
    return result != 0;
}

// TODO BATTLE_EFFECT_COPY_MOVE
u32 fn_801A1604(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    BattleSystem *battleSys = fn_803AC828();
    BattleContext *battleCtx = BattleSystem_GetBattleContext(fn_803AC828());
    if (fn_801A854C(attacker) ==
        BattleContext_Get(battleSys, battleCtx, BATTLECTX_TOTAL_TURNS, fn_8017E954(attacker))) {
        return 1;
    }
    return fn_80185C5C(trainer, attacker) != 0;
}

u32 fn_801A16AC(
    Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, Unk8048DFB8 *defender, u16 move, u32 arg4, u32 arg5, u32 arg6) {
    s32 result;
    if (fn_801C2994(arg4) < 0) {
        if (Unk8048DFB8_GetVolatileStatus(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
            return 0;
        }
        result = fn_801A0C34(trainer, attacker, move, defender, 0);
    }
    if (fn_80185D28(trainer, attacker, defender, move, arg4, arg5, arg6) == 0) {
        return 0;
    }
    if (fn_801C2994(arg4) < 0) {
        if (fn_80180618(trainer, defender, ABILITY_CLEAR_BODY) == TRUE) {
            return 0;
        }
        if (fn_80180618(trainer, defender, ABILITY_WHITE_SMOKE) == TRUE) {
            return 0;
        }
        return result != 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_ATK_UP
u32 fn_801A17D8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A16AC(trainer, attacker, defender, move, 16, 1, 65);
}

// TODO BATTLE_EFFECT_DEF_UP
u32 fn_801A17F4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A16AC(trainer, attacker, defender, move, 16, 2, 65);
}

// TODO BATTLE_EFFECT_SP_ATK_UP
u32 fn_801A1810(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A16AC(trainer, attacker, defender, move, 16, 4, 65);
}

// TODO BATTLE_EFFECT_EVA_UP
u32 fn_801A182C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A16AC(trainer, attacker, defender, move, 16, 7, 65);
}

// TODO BATTLE_EFFECT_BYPASS_ACCURACY
u32 fn_801A1848(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_ATK_DOWN
u32 fn_801A184C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A16AC(trainer, attacker, defender, move, 144, 1, 1);
}

// TODO BATTLE_EFFECT_DEF_DOWN
u32 fn_801A1868(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A16AC(trainer, attacker, defender, move, 144, 2, 1);
}

// TODO BATTLE_EFFECT_SPEED_DOWN
u32 fn_801A1884(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A16AC(trainer, attacker, defender, move, 144, 3, 1);
}

// TODO BATTLE_EFFECT_ACC_DOWN
u32 fn_801A18A0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A16AC(trainer, attacker, defender, move, 144, 6, 1);
}

// TODO BATTLE_EFFECT_EVA_DOWN
u32 fn_801A18BC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A16AC(trainer, attacker, defender, move, 144, 7, 1);
}

// TODO BATTLE_EFFECT_RESET_STAT_CHANGES
u32 fn_801A18D8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 1;
}

// TODO BATTLE_EFFECT_BIDE
u32 fn_801A18E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A1E50(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_CONTINUE_AND_CONFUSE_SELF
u32 fn_801A18E4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_FORCE_SWITCH
u32 fn_801A18E8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8017CE00 *members[6];
    s32 result;
    Unk8048DFA8 *defenderTrainer;
    defenderTrainer = fn_801BF694(NULL, defender);
    if (fn_80180618(trainer, defender, ABILITY_SUCTION_CUPS) == TRUE) {
        return 0;
    }
    if (fn_80181700(defender) & MOVE_EFFECT_INGRAIN) {
        return 0;
    }
    result = fn_801A0C34(trainer, attacker, move, defender, 0);
    if (fn_801C121C(defenderTrainer, members) == 0) {
        result = 0;
    }
    if (result == 0) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_MULTI_HIT
u32 fn_801A19C0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_CONVERSION
u32 fn_801A19C4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_80185FB4(trainer, attacker) != 0;
}

// TODO BATTLE_EFFECT_FLINCH_HIT
u32 fn_801A19F0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_RESTORE_HALF_HP
u32 fn_801A19F4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_80180B40(trainer, attacker, 1.0f, 0) != TRUE;
}

// TODO BATTLE_EFFECT_STATUS_BADLY_POISON
u32 fn_801A1A2C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    s32 result;
    if (fn_80180618(trainer, defender, ABILITY_IMMUNITY) == TRUE) {
        return 0;
    }
    if (Unk8048DFB8_GetVolatileStatus(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
        return 0;
    }
    if (Unk8048DFB8_GetStatus(defender) & MON_CONDITION_POISON) {
        return 0;
    }
    if (Unk8048DFB8_GetStatus(defender) & MON_CONDITION_TOXIC) {
        return 0;
    }
    if (fn_80180B9C(trainer, defender) == FALSE) {
        return 0;
    }
    if (fn_801807FC(trainer, defender, TYPE_POISON) == TRUE) {
        return 0;
    }
    if (fn_801807FC(trainer, defender, TYPE_STEEL) == TRUE) {
        return 0;
    }
    if (fn_801A1040(trainer, defender, MON_CONDITION_TOXIC) == FALSE) {
        return 0;
    }
    result = fn_801A0C34(trainer, attacker, move, defender, 0);
    if (fn_801C0A4C((Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OWN_SIDE, defender), SIDE_CONDITION_SAFEGUARD) == TRUE) {
        return 0;
    }
    return result != 0;
}

// TODO BATTLE_EFFECT_INCREASE_PRIZE_MONEY
u32 fn_801A1C30(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_SET_LIGHT_SCREEN
u32 fn_801A1C34(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OWN_SIDE, attacker);
    if (Unk8017CDD8_GetSideConditions(side) & SIDE_CONDITION_LIGHT_SCREEN) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_TRI_ATTACK
u32 fn_801A1C80(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_REST
u32 fn_801A1C84(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    if (Unk8048DFB8_GetStatus(attacker) & MON_CONDITION_SLEEP) {
        return 0;
    }
    if (fn_80185B6C(trainer, attacker) == 1) {
        return 0;
    }
    return fn_80180B40(trainer, attacker, 1.0f, 0) != TRUE;
}

// TODO BATTLE_EFFECT_ONE_HIT_KO
u32 fn_801A1D50(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    s32 result;
    u32 moveType;
    u8 attackerLevel = fn_80180A74(trainer, attacker);
    u8 defenderLevel = fn_80180A74(trainer, defender);
    s16 power;
    moveType = fn_8017F464(trainer, move, attacker);
    result = fn_801A0C34(trainer, attacker, move, defender, UNK_801A0C34_LOCK_ON);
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
u32 fn_801A1E50(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_HALVE_HP
u32 fn_801A1E54(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_40_DAMAGE_FLAT
u32 fn_801A1E58(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_BIND_HIT
u32 fn_801A1E5C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_HIGH_CRITICAL
u32 fn_801A1E60(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_HIT_TWICE
u32 fn_801A1E64(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A19C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_CRASH_ON_MISS
u32 fn_801A1E68(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_PREVENT_STAT_REDUCTION
u32 fn_801A1E6C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OWN_SIDE, attacker);
    if (Unk8017CDD8_GetSideConditions(side) & SIDE_CONDITION_MIST) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_CRIT_UP_2
u32 fn_801A1EB8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    if (Unk8048DFB8_GetVolatileStatus(attacker) & VOLATILE_CONDITION_FOCUS_ENERGY) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_RECOIL_QUARTER
u32 fn_801A1EE4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_STATUS_CONFUSE
u32 fn_801A1EE8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OWN_SIDE, defender);
    s32 result;
    if (fn_80180618(trainer, defender, ABILITY_OWN_TEMPO) == TRUE) {
        return 0;
    }
    if (Unk8048DFB8_GetVolatileStatus(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
        return 0;
    }
    if (Unk8048DFB8_GetVolatileStatus(defender) & VOLATILE_CONDITION_CONFUSION) {
        return 0;
    }
    if (fn_801A1040(trainer, defender, VOLATILE_CONDITION_CONFUSION) == 0) {
        return 0;
    }
    result = fn_801A0C34(trainer, attacker, move, defender, 0);
    if (fn_801C0A4C(side, SIDE_CONDITION_SAFEGUARD) == 1) {
        return 0;
    }
    return result != 0;
}

// TODO BATTLE_EFFECT_ATK_UP_2
u32 fn_801A2000(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A16AC(trainer, attacker, defender, move, 32, 1, 65);
}

// TODO BATTLE_EFFECT_DEF_UP_2
u32 fn_801A201C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A16AC(trainer, attacker, defender, move, 32, 2, 65);
}

// TODO BATTLE_EFFECT_SPEED_UP_2
u32 fn_801A2038(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A16AC(trainer, attacker, defender, move, 32, 3, 65);
}

// TODO BATTLE_EFFECT_SP_ATK_UP_2
u32 fn_801A2054(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A16AC(trainer, attacker, defender, move, 32, 4, 65);
}

// TODO BATTLE_EFFECT_SP_DEF_UP_2
u32 fn_801A2070(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A16AC(trainer, attacker, defender, move, 32, 5, 65);
}

// TODO BATTLE_EFFECT_TRANSFORM
u32 fn_801A208C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    u32 volatileStatus;
    volatileStatus = Unk8048DFB8_GetVolatileStatus(defender);
    if ((volatileStatus & VOLATILE_CONDITION_TRANSFORM) || fn_80180BD8(trainer, defender) == TRUE) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_ATK_DOWN_2
u32 fn_801A20E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A16AC(trainer, attacker, defender, move, 160, 1, 1);
}

// TODO BATTLE_EFFECT_DEF_DOWN_2
u32 fn_801A20FC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A16AC(trainer, attacker, defender, move, 160, 2, 1);
}

// TODO BATTLE_EFFECT_SPEED_DOWN_2
u32 fn_801A2118(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A16AC(trainer, attacker, defender, move, 160, 3, 1);
}

// TODO BATTLE_EFFECT_SP_DEF_DOWN_2
u32 fn_801A2134(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A16AC(trainer, attacker, defender, move, 160, 5, 1);
}

// TODO BATTLE_EFFECT_SET_REFLECT
u32 fn_801A2150(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OWN_SIDE, attacker);
    if (Unk8017CDD8_GetSideConditions(side) & SIDE_CONDITION_REFLECT) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_STATUS_POISON
u32 fn_801A219C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    s32 result;
    if (fn_80180618(trainer, defender, ABILITY_IMMUNITY) == TRUE) {
        return 0;
    }
    if (Unk8048DFB8_GetVolatileStatus(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
        return 0;
    }
    if (Unk8048DFB8_GetStatus(defender) & MON_CONDITION_POISON) {
        return 0;
    }
    if (Unk8048DFB8_GetStatus(defender) & MON_CONDITION_TOXIC) {
        return 0;
    }
    if (fn_801807FC(trainer, defender, TYPE_POISON) == TRUE) {
        return 0;
    }
    if (fn_801807FC(trainer, defender, TYPE_STEEL) == TRUE) {
        return 0;
    }
    if (fn_80180B9C(trainer, defender) == FALSE) {
        return 0;
    }
    if (fn_801A1040(trainer, defender, MON_CONDITION_TOXIC) == FALSE) {
        return 0;
    }
    result = fn_801A0C34(trainer, attacker, move, defender, 0);
    if (fn_801C0A4C((Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OWN_SIDE, defender), SIDE_CONDITION_SAFEGUARD) == TRUE) {
        return 0;
    }
    return result != 0;
}

// TODO BATTLE_EFFECT_STATUS_PARALYZE
u32 fn_801A23A0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OWN_SIDE, defender);
    u32 moveType = fn_8017F464(trainer, move, attacker);
    s32 result;
    if (fn_80180618(trainer, defender, ABILITY_LIMBER) == TRUE) {
        return 0;
    }
    if (fn_801A1040(trainer, defender, MON_CONDITION_PARALYSIS) == FALSE) {
        return 0;
    }
    if (Unk8048DFB8_GetVolatileStatus(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
        return 0;
    }
    s16 power = fn_8017F5C8(trainer, attacker, move);
    if (fn_801808E8(trainer, defender, moveType, power) == TYPE_EFFECTIVENESS_NONE) {
        return 0;
    }
    if (Unk8048DFB8_GetStatus(defender) & MON_CONDITION_PARALYSIS) {
        return 0;
    }
    if (fn_80180B9C(trainer, defender) == FALSE) {
        return 0;
    }
    result = fn_801A0C34(trainer, attacker, move, defender, 0);
    if (fn_801C0A4C(side, SIDE_CONDITION_SAFEGUARD) == TRUE) {
        return 0;
    }
    return result != 0;
}

// TODO BATTLE_EFFECT_LOWER_ATTACK_HIT
u32 fn_801A2554(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_LOWER_DEFENSE_HIT
u32 fn_801A2558(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_LOWER_SPEED_HIT
u32 fn_801A255C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_LOWER_SP_ATK_HIT
u32 fn_801A2560(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_LOWER_SP_DEF_HIT
u32 fn_801A2564(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_LOWER_ACCURACY_HIT
u32 fn_801A2568(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_CHARGE_TURN_HIGH_CRIT_FLINCH
u32 fn_801A256C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A1E50(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_CONFUSE_HIT
u32 fn_801A2570(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_POISON_MULTI_HIT
u32 fn_801A2574(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A19C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_PRIORITY_NEG_1_BYPASS_ACCURACY
u32 fn_801A2578(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_SET_SUBSTITUTE
u32 fn_801A257C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    if (Unk8048DFB8_GetVolatileStatus(attacker) & VOLATILE_CONDITION_SUBSTITUTE) {
        return 0;
    }
    return fn_80180B40(trainer, attacker, 0.25f, -1) != TRUE;
}

// TODO BATTLE_EFFECT_RECHARGE_AFTER
u32 fn_801A25D8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_RAISE_ATK_WHEN_HIT
u32 fn_801A25DC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_COPY_MOVE_FOR_BATTLE
u32 fn_801A25E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    u16 moves[28];
    u16 moveCount = fn_801810F4(trainer, attacker, moves, NULL, 0);
    u16 lastMove = fn_80181398(trainer, defender);
    s32 result;
    u16 i;
    if (Unk8048DFB8_GetVolatileStatus(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
        return 0;
    }
    result = fn_801A0C34(trainer, attacker, move, defender, UNK_801A0C34_LOCK_ON);
    if (Unk8048DFB8_GetVolatileStatus(attacker) & VOLATILE_CONDITION_TRANSFORM) {
        return 0;
    }
    BattleSystem *battleSys = fn_803AC828();
    BattleContext *battleCtx = BattleSystem_GetBattleContext(fn_803AC828());
    if (fn_801A854C(attacker) ==
        BattleContext_Get(battleSys, battleCtx, BATTLECTX_TOTAL_TURNS, fn_8017E954(attacker))) {
        return 1;
    }
    if (Move_CanBeMimicked(lastMove) == FALSE) {
        return 0;
    }
    if (lastMove == 0 || lastMove == UNK_801C2D80_INVALID_MOVE || lastMove == UNK_8019BEC4_NO_MOVE) {
        return 0;
    }
    for (i = 0; i < moveCount; i++) {
        if (lastMove == moves[i]) {
            return 0;
        }
    }
    return result != 0;
}

// TODO BATTLE_EFFECT_CALL_RANDOM_MOVE
u32 fn_801A277C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 1;
}

// TODO BATTLE_EFFECT_STATUS_LEECH_SEED
u32 fn_801A2784(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    s32 result = fn_801A0C34(trainer, attacker, move, defender, 0);
    if (fn_80181700(defender) & MOVE_EFFECT_LEECH_SEED) {
        return 0;
    }
    if (fn_801807FC(trainer, defender, TYPE_GRASS) == TRUE) {
        return 0;
    }
    if (Unk8048DFB8_GetVolatileStatus(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
        return 0;
    }
    return result != 0;
}

// TODO BATTLE_EFFECT_DO_NOTHING
u32 fn_801A2840(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 1;
}

// TODO BATTLE_EFFECT_DISABLE
u32 fn_801A2848(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    u16 moves[28];
    s16 moveSlots[28];
    u16 lastMove;
    s32 result;
    BattleSystem *battleSys = fn_803AC828();
    BattleContext *battleCtx = BattleSystem_GetBattleContext(fn_803AC828());
    fn_801810F4(trainer, defender, moves, moveSlots, 0);
    lastMove = fn_80181398(trainer, defender);
    result = fn_801A0C34(trainer, attacker, move, defender, 0);
    if (fn_801A854C(attacker) !=
            BattleContext_Get(battleSys, battleCtx, BATTLECTX_TOTAL_TURNS, fn_8017E954(attacker)) &&
        lastMove == 0) {
        return 0;
    }
    if (fn_801AC4E8(defender) != 0) {
        return 0;
    }
    return result != 0;
}

// TODO BATTLE_EFFECT_LEVEL_DAMAGE_FLAT
u32 fn_801A295C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_RANDOM_DAMAGE_1_TO_150_LEVEL
u32 fn_801A2960(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_COUNTER
u32 fn_801A2964(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_ENCORE
u32 fn_801A2968(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    u16 moves[28];
    s16 moveSlots[28];
    BattleSystem *battleSys = fn_803AC828();
    BattleContext *battleCtx = BattleSystem_GetBattleContext(fn_803AC828());
    u16 lastMove;
    s32 result;
    fn_801810F4(trainer, defender, moves, moveSlots, 0);
    lastMove = fn_80181398(trainer, defender);
    result = fn_801A0C34(trainer, attacker, move, defender, 0);
    if (fn_801C2DB8(lastMove) == TRUE) {
        return 0;
    }
    if (fn_801A854C(attacker) !=
            BattleContext_Get(battleSys, battleCtx, BATTLECTX_TOTAL_TURNS, fn_8017E954(attacker)) &&
        lastMove == 0) {
        return 0;
    }
    if (fn_801AC4CC(defender) != 0) {
        return 0;
    }
    return result != 0;
}

// TODO BATTLE_EFFECT_AVERAGE_HP
u32 fn_801A2A94(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    s32 result = fn_801A0C34(trainer, attacker, move, defender, UNK_801A0C34_LOCK_ON);
    if (Unk8048DFB8_GetVolatileStatus(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
        return 0;
    }
    return result != 0;
}

// TODO BATTLE_EFFECT_DAMAGE_WHILE_ASLEEP
u32 fn_801A2AF8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    s32 result;
    u32 moveType;
    u32 status;
    s16 power;
    moveType = fn_8017F464(trainer, move, attacker);
    status = Unk8048DFB8_GetStatus(attacker);
    if ((status & MON_CONDITION_SLEEP) == 0) {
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
u32 fn_801A2C00(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 1;
}

// TODO BATTLE_EFFECT_NEXT_ATTACK_ALWAYS_HITS
u32 fn_801A2C08(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    s32 result = fn_801A0C34(trainer, attacker, move, defender, UNK_801A0C34_LOCK_ON);
    if (Unk8048DFB8_GetVolatileStatus(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
        return 0;
    }
    return result != 0;
}

// TODO BATTLE_EFFECT_LEARN_MOVE_PERMANENT
u32 fn_801A2C6C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    u16 moves[28];
    u16 moveCount = fn_801810F4(trainer, attacker, moves, NULL, 0);
    u16 lastMove = fn_801813B0(trainer, defender);
    BattleSystem *battleSys = fn_803AC828();
    BattleContext *battleCtx = BattleSystem_GetBattleContext(fn_803AC828());
    u16 i;
    if (fn_801A854C(attacker) ==
        BattleContext_Get(battleSys, battleCtx, BATTLECTX_TOTAL_TURNS, fn_8017E954(attacker))) {
        return 1;
    }
    if (Unk8048DFB8_GetVolatileStatus(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
        return 0;
    }
    if ((Unk8048DFB8_GetVolatileStatus(attacker) & VOLATILE_CONDITION_TRANSFORM) || fn_801C2D80(lastMove) == TRUE) {
        return 0;
    }
    for (i = 0; i < moveCount; i++) {
        if (lastMove == moves[i]) {
            return 0;
        }
    }
    return 1;
}

// TODO BATTLE_EFFECT_USE_RANDOM_LEARNED_MOVE_SLEEP
u32 fn_801A2DB8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    u16 moves[28];
    u16 moveCount = fn_801810F4(trainer, attacker, moves, NULL, 1);
    u16 i;
    if ((Unk8048DFB8_GetStatus(attacker) & MON_CONDITION_SLEEP) == 0) {
        return 0;
    }
    for (i = 0; i < moveCount; i++) {
        u16 candidate = moves[i];
        if (candidate != UNK_8019BEC4_NO_MOVE && candidate != UNK_8019BEC4_NO_MOVE && fn_801C2D3C(candidate) == FALSE &&
            candidate != MOVE_FOCUS_PUNCH && candidate != MOVE_UPROAR && fn_801C2CDC(candidate) == FALSE) {
            break;
        }
    }
    if (i >= moveCount) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_KO_MON_THAT_DEFEATED_USER
u32 fn_801A2ED4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
u32 fn_801A2F5C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_DECREASE_LAST_MOVE_PP
u32 fn_801A2F60(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    u16 moves[28];
    s16 moveSlots[28];
    BattleSystem *battleSys = fn_803AC828();
    BattleContext *battleCtx = BattleSystem_GetBattleContext(fn_803AC828());
    s32 result = fn_801A0C34(trainer, attacker, move, defender, UNK_801A0C34_LOCK_ON);
    u16 lastMove;
    fn_801810F4(trainer, defender, moves, moveSlots, 0);
    lastMove = fn_80181398(trainer, defender);
    if (fn_801A854C(attacker) !=
            BattleContext_Get(battleSys, battleCtx, BATTLECTX_TOTAL_TURNS, fn_8017E954(attacker)) &&
        (lastMove == 0 || lastMove == UNK_8019BEC4_NO_MOVE || lastMove == UNK_801C2D80_INVALID_MOVE ||
         fn_80180BD8(trainer, defender) == TRUE)) {
        return 0;
    }
    if (lastMove == 0) {
        return 0;
    }
    return result != 0;
}

// TODO BATTLE_EFFECT_LEAVE_WITH_1_HP
u32 fn_801A3084(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_CURE_PARTY_STATUS
u32 fn_801A3088(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
u32 fn_801A3154(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_HIT_THREE_TIMES
u32 fn_801A3158(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_STEAL_HELD_ITEM
u32 fn_801A315C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_PREVENT_ESCAPE
u32 fn_801A3160(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    s32 result = fn_801A0C34(trainer, attacker, move, defender, UNK_801A0C34_NO_LOCK_ON);
    if (Unk8048DFB8_GetVolatileStatus(defender) & VOLATILE_CONDITION_MEAN_LOOK) {
        return 0;
    }
    return result != 0;
}

// TODO BATTLE_EFFECT_STATUS_NIGHTMARE
u32 fn_801A31C4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    if (Unk8048DFB8_GetVolatileStatus(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
        return 0;
    }
    if (Unk8048DFB8_GetVolatileStatus(defender) & VOLATILE_CONDITION_NIGHTMARE) {
        return 0;
    }
    if (Unk8048DFB8_IsAsleep(defender) == FALSE) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_EVA_UP_2_MINIMIZE
u32 fn_801A326C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A16AC(trainer, attacker, defender, move, 16, 7, 65);
}

// TODO BATTLE_EFFECT_CURSE
u32 fn_801A3288(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    u8 attackStage = fn_801817D0(trainer, defender);
    u8 defenseStage = fn_801817F0(trainer, defender);
    u8 speedStage = fn_80181850(trainer, defender);
    if (fn_801807FC(trainer, attacker, TYPE_GHOST) == TRUE) {
        if (Unk8048DFB8_GetVolatileStatus(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
            return 0;
        }
        if ((Unk8048DFB8_GetVolatileStatus(defender) & VOLATILE_CONDITION_CURSE) ||
            fn_80180BD8(trainer, defender) == TRUE) {
            return 0;
        }
    } else {
        if (speedStage == 0 && attackStage >= 12 && defenseStage >= 12) {
            return 0;
        }
        if (fn_80185D28(trainer, attacker, defender, move, 144, 3, 65) == 0 &&
            fn_80185D28(trainer, attacker, defender, move, 16, 1, 65) == 0 &&
            fn_80185D28(trainer, attacker, defender, move, 16, 2, 65) == 0) {
            return 0;
        }
    }
    return 1;
}

// TODO BATTLE_EFFECT_PROTECT
u32 fn_801A3410(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 1;
}

// TODO BATTLE_EFFECT_SET_SPIKES
u32 fn_801A3418(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
u32 fn_801A349C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A0C34(trainer, attacker, move, defender, 0) != 0;
}

// TODO BATTLE_EFFECT_ALL_FAINT_3_TURNS
u32 fn_801A34CC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
u32 fn_801A3578(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_80181718(trainer, NULL, 1) != BATTLE_WEATHER_SANDSTORM;
}

// TODO BATTLE_EFFECT_SURVIVE_WITH_1_HP
u32 fn_801A35B4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A3410(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_DOUBLE_POWER_EACH_TURN_LOCK_INTO
u32 fn_801A35B8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_ATK_UP_2_STATUS_CONFUSION
u32 fn_801A35BC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OWN_SIDE, defender);
    u8 attackStage = fn_801817D0(trainer, defender);
    s32 result;
    if (Unk8048DFB8_GetVolatileStatus(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
        return 0;
    }
    result = fn_801A0C34(trainer, attacker, move, defender, 0);
    if ((Unk8048DFB8_GetVolatileStatus(defender) & VOLATILE_CONDITION_CONFUSION) && attackStage >= 12 &&
        fn_80185D28(trainer, attacker, defender, move, 32, 1, 1) == 0) {
        return 0;
    }
    if (fn_801A1040(trainer, defender, VOLATILE_CONDITION_CONFUSION) == FALSE) {
        return 0;
    }
    if (fn_801C0A4C(side, SIDE_CONDITION_SAFEGUARD) == TRUE) {
        return 0;
    }
    return result != 0;
}

// TODO BATTLE_EFFECT_DOUBLE_POWER_EACH_TURN
u32 fn_801A36F8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_INFATUATE
u32 fn_801A36FC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
        (Unk8048DFB8_GetVolatileStatus(defender) & VOLATILE_CONDITION_ATTRACT) || attackerGender == GENDER_NONE ||
        defenderGender == GENDER_NONE) {
        result = 0;
    }
    if (result == 0) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_POWER_BASED_ON_FRIENDSHIP
u32 fn_801A3818(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_RANDOM_POWER_MAYBE_HEAL
u32 fn_801A381C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_POWER_BASED_ON_LOW_FRIENDSHIP
u32 fn_801A3820(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A3818(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_PREVENT_STATUS
u32 fn_801A3824(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OWN_SIDE, attacker);
    if (Unk8017CDD8_GetSideConditions(side) & SIDE_CONDITION_SAFEGUARD) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_THAW_AND_BURN_HIT
u32 fn_801A3870(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

u32 fn_801A3874(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_PSYWAVE
u32 fn_801A3878(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A3874(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_PASS_STATS_AND_STATUS
u32 fn_801A387C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    u16 aliveCount = 0;
    return fn_801C116C(trainer, &aliveCount) != 0;
}

// TODO BATTLE_EFFECT_HIT_BEFORE_SWITCH
u32 fn_801A38B4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    u32 moveType = fn_8017F464(trainer, move, attacker);
    s16 power = fn_8017F5C8(trainer, attacker, move);
    u32 effectiveness = fn_801808E8(trainer, defender, moveType, power);
    return effectiveness != TYPE_EFFECTIVENESS_NONE;
}

// TODO BATTLE_EFFECT_REMOVE_HAZARDS_AND_BINDING
u32 fn_801A3938(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_20_DAMAGE_FLAT
u32 fn_801A393C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

u32 fn_801A3940(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker) {
    return fn_80180B40(trainer, attacker, 1.0f, 0) != TRUE;
}

// TODO BATTLE_EFFECT_HEAL_HALF_MORE_IN_SUN
u32 fn_801A3978(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A3940(trainer, attacker);
}

// TODO BATTLE_EFFECT_UNUSED_133
u32 fn_801A397C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A3940(trainer, attacker);
}

// TODO BATTLE_EFFECT_UNUSED_134
u32 fn_801A3980(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A3940(trainer, attacker);
}

// TODO BATTLE_EFFECT_RANDOM_POWER_BASED_ON_IVS
u32 fn_801A3984(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    u16 power;
    u8 type;
    s32 result;
    fn_801C6270(fn_801C3AC8(attacker), &power, &type);
    result = fn_801A0C34(trainer, attacker, move, defender, 0);
    if (fn_801808E8(trainer, defender, type, (s16)power) == TYPE_EFFECTIVENESS_NONE) {
        result = 0;
    }
    if (result == 0) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_WEATHER_RAIN
u32 fn_801A3A34(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_80181718(trainer, NULL, 1) != BATTLE_WEATHER_RAINING;
}

// TODO BATTLE_EFFECT_WEATHER_SUN
u32 fn_801A3A70(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_80181718(trainer, NULL, 1) != BATTLE_WEATHER_SUNNY;
}

// TODO BATTLE_EFFECT_RAISE_DEF_HIT
u32 fn_801A3AAC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_RAISE_ATTACK_HIT
u32 fn_801A3AB0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_RAISE_ALL_STATS_HIT
u32 fn_801A3AB4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_MAX_ATK_LOSE_HALF_MAX_HP
u32 fn_801A3AB8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    if (fn_801817D0(trainer, attacker) >= 12 || fn_80180B40(trainer, attacker, 0.5f, -1) != FALSE) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_COPY_STAT_CHANGES
u32 fn_801A3B24(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 1;
}

// TODO BATTLE_EFFECT_MIRROR_COAT
u32 fn_801A3B2C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_CHARGE_TURN_DEF_UP
u32 fn_801A3B30(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A1E50(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_FLINCH_DOUBLE_DAMAGE_FLY_OR_BOUNCE
u32 fn_801A3B34(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_DOUBLE_DAMAGE_DIG
u32 fn_801A3B38(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A3874(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_HIT_IN_3_TURNS
u32 fn_801A3B3C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OWN_SIDE, defender);
    if (Unk8017CDD8_GetSideConditions(side) & SIDE_CONDITION_FUTURE_SIGHT) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_DOUBLE_DAMAGE_FLY_OR_BOUNCE
u32 fn_801A3B8C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_FLINCH_MINIMIZE_DOUBLE_HIT
u32 fn_801A3B90(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A3B34(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_SKIP_CHARGE_TURN_IN_SUN
u32 fn_801A3B94(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A1E50(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_THUNDER
u32 fn_801A3B98(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_FLEE_FROM_WILD_BATTLE
u32 fn_801A3B9C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 0;
}

// TODO BATTLE_EFFECT_BEAT_UP
u32 fn_801A3BA4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A0C34(trainer, attacker, move, defender, 0) != 0;
}

// TODO BATTLE_EFFECT_FLY
u32 fn_801A3BD4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_DEF_UP_DOUBLE_ROLLOUT_POWER
u32 fn_801A3BD8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_80185D28(trainer, attacker, defender, move, 16, 2, 65) != 0;
}

// TODO BATTLE_EFFECT_UNUSED_157
u32 fn_801A3C1C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_80180B40(trainer, attacker, 1.0f, 0) != TRUE;
}

// TODO BATTLE_EFFECT_ALWAYS_FLINCH_FIRST_TURN_ONLY
u32 fn_801A3C54(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
u32 fn_801A3D04(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_STOCKPILE
u32 fn_801A3D08(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    s16 stockpileCount = fn_8019E89C(attacker) == 0 ? 0 : fn_8019E89C(attacker);
    if (stockpileCount >= 3) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_SPIT_UP
u32 fn_801A3D70(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
u32 fn_801A3E48(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    if (fn_8019E89C(attacker) == 0) {
        return 0;
    }
    return fn_80180B40(trainer, attacker, 1.0f, 0) != TRUE;
}

// TODO BATTLE_EFFECT_WEATHER_HAIL
u32 fn_801A3EAC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_80181718(trainer, NULL, 1) != BATTLE_WEATHER_HAILING;
}

// TODO BATTLE_EFFECT_TORMENT
u32 fn_801A3EE8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    s32 result = fn_801A0C34(trainer, attacker, move, defender, 0);
    if (Unk8048DFB8_GetVolatileStatus(defender) & VOLATILE_CONDITION_TORMENT) {
        return 0;
    }
    return result != 0;
}

// TODO BATTLE_EFFECT_SP_ATK_UP_CAUSE_CONFUSION
u32 fn_801A3F48(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OWN_SIDE, defender);
    // The original tests the Speed, not the Sp. Atk that the move raises.
    u8 speedStage = fn_80181850(trainer, defender);
    s32 result = fn_801A0C34(trainer, attacker, move, defender, 0);
    if ((Unk8048DFB8_GetVolatileStatus(defender) & VOLATILE_CONDITION_CONFUSION) && speedStage >= 12 &&
        fn_80185D28(trainer, attacker, defender, move, 16, 4, 1) == 0) {
        return 0;
    }
    if (fn_80180618(trainer, defender, ABILITY_OWN_TEMPO) == TRUE) {
        return 0;
    }
    if (fn_801A1040(trainer, defender, VOLATILE_CONDITION_CONFUSION) == FALSE) {
        return 0;
    }
    if (fn_801C0A4C(side, SIDE_CONDITION_SAFEGUARD) == TRUE) {
        return 0;
    }
    return result != 0;
}

// TODO BATTLE_EFFECT_STATUS_BURN
u32 fn_801A4080(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    s32 result;
    if (Unk8048DFB8_GetVolatileStatus(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
        return 0;
    }
    if (Unk8048DFB8_GetStatus(defender) & MON_CONDITION_BURN) {
        return 0;
    }
    if (fn_801807FC(trainer, defender, TYPE_FIRE) == TRUE) {
        return 0;
    }
    if (fn_80180618(trainer, defender, ABILITY_WATER_VEIL) == TRUE) {
        return 0;
    }
    if (fn_801A1040(trainer, defender, MON_CONDITION_BURN) == FALSE) {
        return 0;
    }
    if (fn_80180B9C(trainer, defender) == FALSE) {
        return 0;
    }
    result = fn_801A0C34(trainer, attacker, move, defender, 0);
    if (fn_801C0A4C((Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OWN_SIDE, defender), SIDE_CONDITION_SAFEGUARD) == TRUE) {
        return 0;
    }
    return result != 0;
}

// TODO BATTLE_EFFECT_FAINT_AND_ATK_SP_ATK_DOWN_2
u32 fn_801A4210(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
    if (Unk8048DFB8_GetVolatileStatus(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_DOUBLE_POWER_WHEN_STATUSED
u32 fn_801A4320(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_HIT_LAST_WHIFF_IF_HIT
u32 fn_801A4324(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_DOUBLE_POWER_AND_CURE_PARALYSIS
u32 fn_801A4328(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_MAKE_GLOBAL_TARGET
u32 fn_801A432C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 1;
}

// TODO BATTLE_EFFECT_NATURE_POWER
u32 fn_801A4334(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    u16 terrainMove = fn_803D5004(fn_801ABF54(lbl_8063F24C));
    if (fn_801C6728(terrainMove) != fn_801C6728(move)) {
        return fn_8019C0D4(trainer, attacker, terrainMove, defender);
    }
    return 1;
}

// TODO BATTLE_EFFECT_SP_DEF_UP_DOUBLE_ELECTRIC_POWER
u32 fn_801A43D0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 1;
}

// TODO BATTLE_EFFECT_TAUNT
u32 fn_801A43D8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    s32 result = fn_801A0C34(trainer, attacker, move, defender, 0);
    if (fn_801B8C44(defender)) {
        return 0;
    }
    return result != 0;
}

// TODO BATTLE_EFFECT_BOOST_ALLY_POWER_BY_50_PERCENT
u32 fn_801A4440(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
u32 fn_801A44F8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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

// TODO BATTLE_EFFECT_COPY_ABILITY
u32 fn_801A45D4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    s32 result = fn_801A0C34(trainer, attacker, move, defender, UNK_801A0C34_LOCK_ON);
    if (fn_80180618(trainer, defender, ABILITY_WONDER_GUARD) == TRUE) {
        return 0;
    }
    return result != 0;
}

// TODO BATTLE_EFFECT_HEAL_IN_3_TURNS
u32 fn_801A464C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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

// TODO BATTLE_EFFECT_USE_RANDOM_ALLY_MOVE
u32 fn_801A46B8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    u16 moves[24];
    return fn_801C2B04(trainer, moves, 24, attacker) > 0;
}

// TODO BATTLE_EFFECT_GROUND_TRAP_USER_CONTINUOUS_HEAL
u32 fn_801A46F0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    if (fn_80181700(attacker) & MOVE_EFFECT_INGRAIN) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_LOWER_OWN_ATK_AND_DEF
u32 fn_801A471C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_APPLY_MAGIC_COAT
u32 fn_801A4720(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 1;
}

// TODO BATTLE_EFFECT_RECYCLE
u32 fn_801A4728(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    BattleSystem *battleSys = fn_803AC828();
    BattleContext *battleCtx = BattleSystem_GetBattleContext(fn_803AC828());
    return BattleContext_Get(battleSys, battleCtx, BATTLECTX_RECYCLE_ITEM_FOR, fn_8017E954(attacker)) != 0;
}

// TODO BATTLE_EFFECT_DOUBLE_POWER_IF_HIT
u32 fn_801A479C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_REMOVE_SCREENS
u32 fn_801A47A0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_STATUS_SLEEP_NEXT_TURN
u32 fn_801A47A4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    s32 result;
    if (fn_80180618(trainer, defender, ABILITY_VITAL_SPIRIT) == TRUE) {
        return 0;
    }
    if (fn_80180618(trainer, defender, ABILITY_INSOMNIA) == TRUE) {
        return 0;
    }
    if (Unk8048DFB8_GetVolatileStatus(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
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
u32 fn_801A48F8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_SET_HP_EQUAL_TO_USER
u32 fn_801A48FC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
u32 fn_801A49E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_SWITCH_ABILITIES
u32 fn_801A49E4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    s32 result = fn_801A0C34(trainer, attacker, move, defender, UNK_801A0C34_LOCK_ON);
    if (fn_80180618(trainer, attacker, ABILITY_WONDER_GUARD) == TRUE) {
        return 0;
    }
    if (fn_80180618(trainer, defender, ABILITY_WONDER_GUARD) == TRUE) {
        return 0;
    }
    return result != 0;
}

// TODO BATTLE_EFFECT_MAKE_SHARED_MOVES_UNUSEABLE
u32 fn_801A4A88(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
u32 fn_801A4B0C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_80180C24(trainer, attacker) == TRUE;
}

// TODO BATTLE_EFFECT_REMOVE_ALL_PP_ON_DEFEAT
u32 fn_801A4B38(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    if (fn_80181700(defender) & MOVE_EFFECT_GRUDGE) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_STEAL_STATUS_MOVE
u32 fn_801A4B64(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 1;
}

// TODO BATTLE_EFFECT_INCREASE_POWER_WITH_WEIGHT
u32 fn_801A4B6C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_SECRET_POWER
u32 fn_801A4B70(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_RECOIL_THIRD
u32 fn_801A4B74(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_CONFUSE_ALL
u32 fn_801A4B78(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OWN_SIDE, defender);
    s32 result;
    if (fn_80180618(trainer, defender, ABILITY_OWN_TEMPO) == TRUE) {
        return 0;
    }
    if (fn_801A1040(trainer, defender, VOLATILE_CONDITION_CONFUSION) == FALSE) {
        return 0;
    }
    if (Unk8048DFB8_GetVolatileStatus(defender) & VOLATILE_CONDITION_SUBSTITUTE) {
        return 0;
    }
    if (Unk8048DFB8_GetVolatileStatus(defender) & VOLATILE_CONDITION_CONFUSION) {
        return 0;
    }
    result = fn_801A0C34(trainer, attacker, move, defender, 0);
    if (fn_801C0A4C(side, SIDE_CONDITION_SAFEGUARD) == TRUE) {
        return 0;
    }
    return result != 0;
}

// TODO BATTLE_EFFECT_HIGH_CRITICAL_BURN_HIT
u32 fn_801A4C90(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A13E4(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_HALVE_ELECTRIC_DAMAGE
u32 fn_801A4C94(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    if (fn_80181700(attacker) & MOVE_EFFECT_MUD_SPORT) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_BADLY_POISON_HIT
u32 fn_801A4CC0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_CHANGE_TYPE_WITH_WEATHER
u32 fn_801A4CC4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
u32 fn_801A4DB8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_ATK_DEF_DOWN
u32 fn_801A4DBC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
u32 fn_801A4E84(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
u32 fn_801A4F50(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_ATK_DEF_UP
u32 fn_801A4F54(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
u32 fn_801A5020(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A13DC(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_HALVE_FIRE_DAMAGE
u32 fn_801A5024(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    if (fn_80181700(attacker) & MOVE_EFFECT_WATER_SPORT) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_SP_ATK_SP_DEF_UP
u32 fn_801A5050(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
u32 fn_801A511C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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

// TODO BATTLE_EFFECT_CAMOUFLAGE
u32 fn_801A51E8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    u8 type = fn_803D4EE8(fn_801ABF54(lbl_8063F24C));
    if (fn_801807FC(trainer, attacker, type) == TRUE) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_HEAL_HALF_REMOVE_FLYING_TYPE
u32 fn_801A5264(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_80180B40(trainer, attacker, 1.0f, 0) != TRUE;
}

// TODO BATTLE_EFFECT_GRAVITY
u32 fn_801A529C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    if (fn_8018E388(lbl_8063F248) & FIELD_CONDITION_GRAVITY) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_IGNORE_EVATION_REMOVE_DARK_IMMUNE
u32 fn_801A52CC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 1;
}

// TODO BATTLE_EFFECT_DOUBLE_POWER_HEAL_SLEEP
u32 fn_801A52D4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_SPEED_DOWN_HIT
u32 fn_801A52D8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_POWER_BASED_ON_LOW_SPEED
u32 fn_801A52DC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_FAINT_AND_FULL_HEAL_NEXT_MON
u32 fn_801A52E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8017CE00 *members[24];
    return fn_801C05F0(NULL, trainer, members, TRUE, TRUE) != 0;
}

// TODO BATTLE_EFFECT_DOUBLE_POWER_WHEN_BELOW_HALF
u32 fn_801A5324(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_NATURAL_GIFT
u32 fn_801A5328(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    u16 attackerItem = fn_80180478(trainer, attacker);
    return lbl_8063CE34.itemData.fn_8038FE7C(attackerItem) != 0;
}

// TODO BATTLE_EFFECT_REMOVE_PROTECT
u32 fn_801A5370(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_EAT_BERRY
u32 fn_801A5374(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_DOUBLE_SPEED_3_TURNS
u32 fn_801A5378(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE, defender);
    if (Unk8017CDD8_GetSideConditions(side) & SIDE_CONDITION_TAILWIND) {
        return 0;
    }
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_RANDOM_STAT_UP_2
u32 fn_801A5408(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_METAL_BURST
u32 fn_801A540C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_SWITCH_HIT
u32 fn_801A5410(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_DEF_SPD_DOWN_HIT
u32 fn_801A5414(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_DOUBLE_POWER_IF_MOVING_SECOND
u32 fn_801A5418(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_DOUBLE_POWER_IF_TARGET_HIT
u32 fn_801A541C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_PREVENT_ITEM_USE
u32 fn_801A5420(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    if (fn_80181700(defender) & MOVE_EFFECT_EMBARGO) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_FLING
u32 fn_801A544C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_80180478(trainer, attacker) != 0;
}

// TODO BATTLE_EFFECT_TRANSFER_STATUS
u32 fn_801A547C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_80180B9C(trainer, attacker) != TRUE;
}

// TODO BATTLE_EFFECT_HIGHER_POWER_WHEN_LOW_PP
u32 fn_801A54AC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_PREVENT_HEALING
u32 fn_801A54B0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    if (fn_80181700(defender) & MOVE_EFFECT_HEAL_BLOCK) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_INCREASE_POWER_WITH_MORE_HP
u32 fn_801A54DC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_SWAP_ATK_DEF
u32 fn_801A54E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 1;
}

// TODO BATTLE_EFFECT_SUPRESS_ABILITY
u32 fn_801A54E8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 1;
}

// TODO BATTLE_EFFECT_PREVENT_CRITS
u32 fn_801A54F0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OWN_SIDE, attacker);
    if (Unk8017CDD8_GetSideConditions(side) & SIDE_CONDITION_LUCKY_CHANT) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_USE_MOVE_FIRST
u32 fn_801A553C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_USE_LAST_USED_MOVE
u32 fn_801A5540(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    u16 lastMove = fn_80181398(trainer, defender);
    BattleSystem *battleSys = fn_803AC828();
    BattleContext *battleCtx = BattleSystem_GetBattleContext(fn_803AC828());
    if (fn_801A854C(attacker) ==
        BattleContext_Get(battleSys, battleCtx, BATTLECTX_TOTAL_TURNS, fn_8017E954(attacker))) {
        return 1;
    }
    return lastMove != 0;
}

// TODO BATTLE_EFFECT_SWAP_ATK_SP_ATK_STAT_CHANGES
u32 fn_801A55E4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 1;
}

// TODO BATTLE_EFFECT_SWAP_DEF_SP_DEF_STAT_CHANGES
u32 fn_801A55EC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return 1;
}

// TODO BATTLE_EFFECT_INCREASE_POWER_WITH_MORE_STAT_UP
u32 fn_801A55F4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_FAIL_IF_NOT_USED_ALL_OTHER_MOVES
u32 fn_801A55F8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    BattleContext *battleCtx;
    int battler = fn_8017E954(attacker);
    battleCtx = BattleSystem_GetBattleContext(fn_803AC828());
    u8 moveCount = Battler_CountMoves(fn_803AC828(), battleCtx, battler);
    if (Unk8048DFB8_GetLastResortCount(attacker) < moveCount - 1 || moveCount < 2) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_SET_ABILITY_TO_INSOMNIA
u32 fn_801A569C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    s32 result = fn_801A0C34(trainer, attacker, move, defender, UNK_801A0C34_LOCK_ON);
    if (fn_80180618(trainer, defender, ABILITY_TRUANT) == TRUE) {
        return 0;
    }
    return result != 0;
}

// TODO BATTLE_EFFECT_HIT_FIRST_IF_TARGET_ATTACKING
u32 fn_801A5714(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_TOXIC_SPIKES
u32 fn_801A5718(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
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
u32 fn_801A579C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_RESTORE_HP_EVERY_TURN
u32 fn_801A57A0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    if (fn_80181700(attacker) & MOVE_EFFECT_AQUA_RING) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_GIVE_GROUND_IMMUNITY
u32 fn_801A57CC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    if (fn_801B70B8(attacker)) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_RECOIL_BURN_HIT
u32 fn_801A5800(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_STRUGGLE
u32 fn_801A5804(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_DIVE
u32 fn_801A5808(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_DIG
u32 fn_801A580C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_DOUBLE_DAMAGE_DIVE
u32 fn_801A5810(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_REMOVE_HAZARDS_SCREENS_EVA_DOWN
u32 fn_801A5814(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_TRICK_ROOM
u32 fn_801A5818(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_BLIZZARD
u32 fn_801A581C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_WHIRLPOOL
u32 fn_801A5820(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_RECOIL_PARALYZE_HIT
u32 fn_801A5824(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_BOUNCE
u32 fn_801A5828(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_UNUSED_264
u32 fn_801A582C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_SP_ATK_DOWN_2_OPPOSITE_GENDER
u32 fn_801A5830(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    u8 partnerGender = 255;
    Unk8048DFB8 *partner = (Unk8048DFB8 *)fn_801C0AAC(UNK_801C0AAC_PARTNER_BATTLER, defender);
    u8 attackerGender = fn_801C4600(attacker);
    u8 defenderGender = fn_801C4600(defender);
    s32 result;
    if (partner != NULL) {
        partnerGender = fn_801C4600(partner);
    }
    result = fn_801A0C34(trainer, attacker, move, defender, 0);
    if (partnerGender != 255) {
        if (attackerGender == defenderGender && attackerGender == partnerGender) {
            result = 0;
        }
        if (attackerGender == defenderGender && partnerGender == GENDER_NONE) {
            result = 0;
        }
        if (attackerGender == partnerGender && defenderGender == GENDER_NONE) {
            result = 0;
        }
        if (fn_80180BD8(trainer, defender) == TRUE && fn_80180BD8(trainer, partner) == TRUE) {
            result = 0;
        }
        if (attackerGender == GENDER_NONE) {
            result = 0;
        }
        if (defenderGender == GENDER_NONE && partnerGender == GENDER_NONE) {
            result = 0;
        }
    } else {
        if (attackerGender == defenderGender) {
            result = 0;
        }
        if (fn_80180BD8(trainer, defender) == TRUE) {
            result = 0;
        }
        if (attackerGender == GENDER_NONE || defenderGender == GENDER_NONE) {
            result = 0;
        }
    }
    return result != 0;
}

// TODO BATTLE_EFFECT_STEALTH_ROCK
u32 fn_801A59E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    Unk8017CDD8 *side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE, attacker);
    if (Unk8017CDD8_GetSideConditions(side) & SIDE_CONDITION_STEALTH_ROCK) {
        return 0;
    }
    return 1;
}

// TODO BATTLE_EFFECT_CHATTER
u32 fn_801A5A2C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_JUDGEMENT
u32 fn_801A5A30(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_RECOIL_HALF
u32 fn_801A5A34(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_FAINT_FULL_RESTORE_NEXT_MON
u32 fn_801A5A38(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_LOWER_SP_DEF_2_HIT
u32 fn_801A5A3C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_SHADOW_FORCE
u32 fn_801A5A40(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_FLINCH_BURN_HIT
u32 fn_801A5A44(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_FLINCH_FREEZE_HIT
u32 fn_801A5A48(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_FLINCH_PARALYZE_HIT
u32 fn_801A5A4C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}

// TODO BATTLE_EFFECT_RAISE_SP_ATK_HIT
u32 fn_801A5A50(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u16 move, Unk8048DFB8 *defender) {
    return fn_801A11C0(trainer, attacker, move, defender);
}
