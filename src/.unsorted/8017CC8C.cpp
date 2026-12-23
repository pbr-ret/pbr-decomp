#include ".unsorted/8017CC8C.hpp"

#include ".unsorted/8017C980.hpp"
#include ".unsorted/8019BEC4.hpp"
#include ".unsorted/801E07E8.hpp"
#include "ds/battle/battle_lib.hpp"
#include "ds/battle/battle_system.hpp"
#include "ds/party.hpp"
#include "gs/GSthread.hpp"

#include "common.hpp"

// TODO Called by fn_803D9C18 when a battle starts, to fill the objects that fn_8017C980 allocated.
void fn_8017CC8C(u32 battleType) {
    u8 trainer;
    u8 slot;
    u8 i;

    Unk8011C974 *setup = fn_8011C974();

    fn_8017D230(battleType);
    Unk8063F248_SetBattleType(lbl_8063F248, battleType);
    Unk8017CDD8_Set0000(fn_8017CDD8(lbl_8063F248, 0), 2);
    Unk8017CDD8_Set0000(fn_8017CDD8(lbl_8063F248, 1), 1);
    fn_8017D2A8(battleType);
    fn_8017D2DC(battleType);

    for (trainer = 0; trainer < 4; trainer++) {
        lbl_8048DFA8[trainer]->_0000 = 1;
        for (slot = 0; slot < MAX_PARTY_SIZE; slot++) {
            Unk8017CE00_Set070(fn_8017CE00(lbl_8048DFA8[trainer], slot), trainer + slot * MAX_PARTY_SIZE);
        }
    }

    for (trainer = 0; trainer < 4; trainer++) {
        Unk80058EA0 *source = fn_8017CE20(setup, trainer);
        for (i = 0; i < 96; i++) {
            lbl_8048DFA8[trainer]->_49DA[i] = source->_604[i];
        }
    }
}

// TODO Called by fn_8016A7E0. Writes back the values that fn_8017CC8C copied from _604. battleSys is not used.
void fn_8017CE50(BattleSystem *battleSys) {
    u8 trainer;
    u8 i;

    Unk8011C974 *setup = fn_8011C974();

    for (trainer = 0; trainer < 4; trainer++) {
        Unk80058EA0 *dest = fn_8017CE20(setup, trainer);
        for (i = 0; i < 96; i++) {
            dest->_604[i] = lbl_8048DFA8[trainer]->_49DA[i];
        }
    }
}

// TODO Copies the current state of the battle to lbl_8063F248, before an opponent chooses.
void fn_8017CED8(BattleSystem *battleSys) {
    BattleContext *battleCtx;
    Unk8017CDD8 *side;
    Unk8048DFB8 *battleMon;
    u8 i;
    Unk8017DB9C *mon;
    u8 battler;

    while (TRUE) {
        if (!fn_801E07E8()) {
            break;
        }
        GSthreadManager::sInstance->sleepCurrentThread();
    }

    battleCtx = BattleSystem_GetBattleContext(battleSys);
    Unk8063F248_SetFieldConditionsMask(lbl_8063F248, fn_803C9158());
    Unk8063F248_SetFieldConditions(lbl_8063F248, fn_803C9108(battleCtx));
    Unk8063F248_SetTotalTurns(lbl_8063F248, BattleContext_Get(battleSys, battleCtx, BATTLECTX_TOTAL_TURNS, 0));

    for (i = 0; i < 2; i++) {
        side = fn_8017CDD8(lbl_8063F248, i);
        Unk8017CDD8_SetSideConditionsMask(side,
                                          BattleContext_Get(battleSys, battleCtx, BATTLECTX_SIDE_CONDITIONS_MASK, i));
        Unk8017CDD8_SetSideConditions(side, fn_803C90E8(battleCtx, i));
    }

    fn_8017D530(battleSys);
    fn_8017D568(battleSys);
    fn_8017DBBC(battleSys);
    fn_8017DAE0(battleSys);
    fn_8017D100(lbl_8063F24C);

    for (battler = 0; battler < MAX_BATTLERS; battler++) {
        battleMon = lbl_8048DFB8[battler];
        mon = fn_8017D118(Unk8048DFB8_Get008(battleMon));
        for (i = 0; i < LEARNED_MOVES_MAX; i++) {
            fn_8017D130(mon, i, Unk8048DFB8_GetMove(battleMon, i));
            fn_8017D1B0(mon, i, Unk8048DFB8_GetPp(battleMon, i));
            fn_8017D1F0(mon, i, Unk8048DFB8_GetPpUps(battleMon, i));
        }
    }
}

// TODO Called by fn_8017CC8C.
void fn_8017D230(u32 battleType) {
    Unk8011C974 *setup = fn_8011C974();

    Unk8063F24C_SetBattleType(lbl_8063F24C, battleType);
    Unk8063F24C_SetD(lbl_8063F24C, setup->_0144);
    Unk8063F24C_SetC(lbl_8063F24C, 0);
    Unk8063F24C_SetE(lbl_8063F24C, setup->_0019);
}

// TODO Called by fn_8017CC8C to point lbl_8048DFA8 at the four trainers: 0 and 2 on one side, 1 and 3 on the other.
void fn_8017D2A8(u32 battleType) {
    lbl_8048DFA8[0] = &lbl_8063F248->_0000C[0]._000C[0];
    lbl_8048DFA8[1] = &lbl_8063F248->_0000C[1]._000C[0];
    lbl_8048DFA8[2] = &lbl_8063F248->_0000C[0]._000C[1];
    lbl_8048DFA8[3] = &lbl_8063F248->_0000C[1]._000C[1];
}

// TODO Called by fn_8017CC8C to point lbl_8048DFB8 at the four battlers and those at their party members.
void fn_8017D2DC(u32 battleType) {
    if (battleType & BATTLE_TYPE_2vs2) {
        for (u8 i = 0; i < 4; i++) {
            lbl_8048DFB8[i] = fn_8017D510(lbl_8048DFA8[i], 0);
            Unk8048DFB8_Set008(lbl_8048DFB8[i], fn_8017CE00(lbl_8048DFA8[i], 0));
            Unk8048DFB8_Set004(lbl_8048DFB8[i], fn_8017CE00(lbl_8048DFA8[i], 0));
        }
    } else {
        lbl_8048DFB8[0] = fn_8017D510(lbl_8048DFA8[0], 0);
        lbl_8048DFB8[2] = fn_8017D510(lbl_8048DFA8[0], 1);
        lbl_8048DFB8[1] = fn_8017D510(lbl_8048DFA8[1], 0);
        lbl_8048DFB8[3] = fn_8017D510(lbl_8048DFA8[1], 1);
        Unk8048DFB8_Set008(lbl_8048DFB8[0], fn_8017CE00(lbl_8048DFA8[0], 0));
        Unk8048DFB8_Set008(lbl_8048DFB8[2], fn_8017CE00(lbl_8048DFA8[0], 1));
        Unk8048DFB8_Set008(lbl_8048DFB8[1], fn_8017CE00(lbl_8048DFA8[1], 0));
        Unk8048DFB8_Set008(lbl_8048DFB8[3], fn_8017CE00(lbl_8048DFA8[1], 1));
        Unk8048DFB8_Set004(lbl_8048DFB8[0], fn_8017CE00(lbl_8048DFA8[0], 0));
        Unk8048DFB8_Set004(lbl_8048DFB8[2], fn_8017CE00(lbl_8048DFA8[0], 1));
        Unk8048DFB8_Set004(lbl_8048DFB8[1], fn_8017CE00(lbl_8048DFA8[1], 0));
        Unk8048DFB8_Set004(lbl_8048DFB8[3], fn_8017CE00(lbl_8048DFA8[1], 1));
    }
}

// TODO Called by fn_8017CED8. Name
void fn_8017D530(BattleSystem *battleSys) {
    for (u8 i = 0; i < 4; i++) {
        lbl_8048DFA8[i]->_49D8 = 0;
        lbl_8048DFA8[i]->_49D9 = 0;
    }
}

// TODO Called by fn_8017CED8 to copy the four battlers.
void fn_8017D568(BattleSystem *battleSys) {
    BattleContext *battleCtx;
    Unk8048DFB8 *mon;
    u8 i;
    u8 battler;

    battleCtx = BattleSystem_GetBattleContext(battleSys);
    fn_8017D100(lbl_8063F24C);

    // The original refreshes the four battlers four times.
    for (i = 0; i < 4; i++) {
        for (battler = 0; battler < MAX_BATTLERS; battler++) {
            mon = lbl_8048DFB8[battler];

            fn_8017DA20(mon, 0, BattleMon_Get(battleCtx, battler, BATTLEMON_MOVE_1, NULL));
            fn_8017DA20(mon, 1, BattleMon_Get(battleCtx, battler, BATTLEMON_MOVE_2, NULL));
            fn_8017DA20(mon, 2, BattleMon_Get(battleCtx, battler, BATTLEMON_MOVE_3, NULL));
            fn_8017DA20(mon, 3, BattleMon_Get(battleCtx, battler, BATTLEMON_MOVE_4, NULL));
            fn_8017DA60(mon, 0, BattleMon_Get(battleCtx, battler, BATTLEMON_CUR_PP_1, NULL));
            fn_8017DA60(mon, 1, BattleMon_Get(battleCtx, battler, BATTLEMON_CUR_PP_2, NULL));
            fn_8017DA60(mon, 2, BattleMon_Get(battleCtx, battler, BATTLEMON_CUR_PP_3, NULL));
            fn_8017DA60(mon, 3, BattleMon_Get(battleCtx, battler, BATTLEMON_CUR_PP_4, NULL));
            fn_8017DAA0(mon, 0, BattleMon_Get(battleCtx, battler, BATTLEMON_PP_UPS_1, NULL));
            fn_8017DAA0(mon, 1, BattleMon_Get(battleCtx, battler, BATTLEMON_PP_UPS_2, NULL));
            fn_8017DAA0(mon, 2, BattleMon_Get(battleCtx, battler, BATTLEMON_PP_UPS_3, NULL));
            fn_8017DAA0(mon, 3, BattleMon_Get(battleCtx, battler, BATTLEMON_PP_UPS_4, NULL));
            Unk8048DFB8_SetVolatileStatus(mon, BattleMon_Get(battleCtx, battler, BATTLEMON_VOLATILE_STATUS, NULL));
            Unk8048DFB8_SetMoveEffectsData(mon, fn_803C90F8(battleCtx, battler));
            Unk8048DFB8_SetMoveEffectsMask(mon, BattleMon_Get(battleCtx, battler, BATTLEMON_MOVE_EFFECTS_MASK, NULL));
            Unk8048DFB8_SetAttackStage(mon, BattleMon_Get(battleCtx, battler, BATTLEMON_ATTACK_STAGE, NULL));
            Unk8048DFB8_SetDefenseStage(mon, BattleMon_Get(battleCtx, battler, BATTLEMON_DEFENSE_STAGE, NULL));
            Unk8048DFB8_SetSpAttackStage(mon, BattleMon_Get(battleCtx, battler, BATTLEMON_SP_ATTACK_STAGE, NULL));
            Unk8048DFB8_SetSpDefenseStage(mon, BattleMon_Get(battleCtx, battler, BATTLEMON_SP_DEFENSE_STAGE, NULL));
            Unk8048DFB8_SetSpeedStage(mon, BattleMon_Get(battleCtx, battler, BATTLEMON_SPEED_STAGE, NULL));
            Unk8048DFB8_SetAccuracyStage(mon, BattleMon_Get(battleCtx, battler, BATTLEMON_ACCURACY_STAGE, NULL));
            Unk8048DFB8_SetEvasionStage(mon, BattleMon_Get(battleCtx, battler, BATTLEMON_EVASION_STAGE, NULL));
            Unk8048DFB8_SetMoveSketched(mon,
                                        BattleContext_Get(battleSys, battleCtx, BATTLECTX_MOVE_SKETCHED_FOR, battler));
            Unk8048DFB8_SetMovePrev(mon, BattleContext_Get(battleSys, battleCtx, BATTLECTX_MOVE_PREV_FOR, battler));
            Unk8048DFB8_Set854(mon, BattleContext_Get(battleSys, battleCtx, BATTLECTX_MOVE_PREV_FOR, battler));
            Unk8048DFB8_SetMoveCopied(mon, BattleContext_Get(battleSys, battleCtx, BATTLECTX_MOVE_COPIED_FOR, battler));
            Unk8048DFB8_Set864(mon,
                               BattleMon_Get(battleCtx, battler, BATTLEMON_TRUANT, NULL) !=
                                   (Unk8063F248_GetTotalTurns(lbl_8063F248) & 1));
            Unk8048DFB8_SetType1(mon, BattleMon_Get(battleCtx, battler, BATTLEMON_TYPE_1, NULL));
            Unk8048DFB8_SetType2(mon, BattleMon_Get(battleCtx, battler, BATTLEMON_TYPE_2, NULL));
            Unk8048DFB8_SetAbility(mon, BattleMon_Get(battleCtx, battler, BATTLEMON_ABILITY, NULL));
        }
    }
}

// TODO Called by fn_8017CED8 to copy the Pokemon that fn_8017DBBC read to the party members.
void fn_8017DAE0(BattleSystem *battleSys) {
    for (u8 trainer = 0; trainer < 4; trainer++) {
        for (u8 slot = 0; slot < MAX_PARTY_SIZE; slot++) {
            Unk8017CE00 *member = fn_8017CE00(lbl_8048DFA8[trainer], slot);
            Unk8017CE00_Set000(member, fn_8017DB9C(lbl_8048DFA8[trainer], slot));
            Unk8017CE00_Set070(member, slot + trainer * MAX_PARTY_SIZE);
            Unk8017DB9C *mon = fn_8017D118(member);
            fn_801C4E9C(mon, fn_8017DB9C(lbl_8048DFA8[trainer], slot));
        }
    }
}

// TODO Called by fn_8017CED8 to read the parties. fn_803C91C0 gives the party slot of the slot-th Pokemon.
void fn_8017DBBC(BattleSystem *battleSys) {
    Unk80058EA0 *source;
    Party *party;
    Pokemon *pokemon;
    u8 trainer;
    u8 slot;
    Unk8017DB9C *mon;
    Unk8011C974 *setup;

    setup = fn_8011C974();

    for (trainer = 0; trainer < 4; trainer++) {
        party = BattleSystem_GetParty(battleSys, trainer);
        source = fn_8017CE20(setup, trainer);

        for (slot = 0; slot < MAX_PARTY_SIZE; slot++) {
            pokemon = Party_GetPokemonBySlotIndex(party, fn_803C91C0(trainer, slot));
            mon = fn_8017DB9C(lbl_8048DFA8[trainer], slot);

            Unk8017DB9C_SetSpecies(mon, Pokemon_GetValue(pokemon, MON_DATA_SPECIES, NULL));
            Unk8017DB9C_SetHeldItem(mon, Pokemon_GetValue(pokemon, MON_DATA_HELD_ITEM, NULL));
            Unk8017DB9C_SetCurHP(mon, Pokemon_GetValue(pokemon, MON_DATA_HP, NULL));
            Unk8017DB9C_SetFriendship(mon, Pokemon_GetValue(pokemon, MON_DATA_FRIENDSHIP, NULL));
            Unk8017DB9C_SetLevel(mon, Pokemon_GetValue(pokemon, MON_DATA_LEVEL, NULL));
            Unk8017DB9C_SetStatus(mon, Pokemon_GetValue(pokemon, MON_DATA_STATUS, NULL));
            Unk8017DB9C_SetIsEgg(mon, Pokemon_GetValue(pokemon, MON_DATA_SANITY_IS_EGG, NULL) != 0);
            Unk8017DB9C_SetAbility(mon, Pokemon_GetValue(pokemon, MON_DATA_ABILITY, NULL));
            Unk8017DB9C_SetExp(mon, Pokemon_GetValue(pokemon, MON_DATA_EXPERIENCE, NULL));
            Unk8017DB9C_SetOtID(mon, Pokemon_GetValue(pokemon, MON_DATA_OT_ID, NULL));
            Unk8017DB9C_SetPersonality(mon, Pokemon_GetValue(pokemon, MON_DATA_PERSONALITY, NULL));
            fn_8017D130(mon, 0, Pokemon_GetValue(pokemon, MON_DATA_MOVE1, NULL));
            fn_8017D130(mon, 1, Pokemon_GetValue(pokemon, MON_DATA_MOVE2, NULL));
            fn_8017D130(mon, 2, Pokemon_GetValue(pokemon, MON_DATA_MOVE3, NULL));
            fn_8017D130(mon, 3, Pokemon_GetValue(pokemon, MON_DATA_MOVE4, NULL));
            fn_8017D1B0(mon, 0, Pokemon_GetValue(pokemon, MON_DATA_MOVE1_PP, NULL));
            fn_8017D1B0(mon, 1, Pokemon_GetValue(pokemon, MON_DATA_MOVE2_PP, NULL));
            fn_8017D1B0(mon, 2, Pokemon_GetValue(pokemon, MON_DATA_MOVE3_PP, NULL));
            fn_8017D1B0(mon, 3, Pokemon_GetValue(pokemon, MON_DATA_MOVE4_PP, NULL));
            fn_8017D1F0(mon, 0, Pokemon_GetValue(pokemon, MON_DATA_MOVE1_PP_UPS, NULL));
            fn_8017D1F0(mon, 1, Pokemon_GetValue(pokemon, MON_DATA_MOVE2_PP_UPS, NULL));
            fn_8017D1F0(mon, 2, Pokemon_GetValue(pokemon, MON_DATA_MOVE3_PP_UPS, NULL));
            fn_8017D1F0(mon, 3, Pokemon_GetValue(pokemon, MON_DATA_MOVE4_PP_UPS, NULL));
            Unk8017DB9C_SetHpStat(mon, Pokemon_GetValue(pokemon, MON_DATA_MAX_HP, NULL));
            Unk8017DB9C_SetAttackStat(mon, Pokemon_GetValue(pokemon, MON_DATA_ATK, NULL));
            Unk8017DB9C_SetDefenseStat(mon, Pokemon_GetValue(pokemon, MON_DATA_DEF, NULL));
            Unk8017DB9C_SetSpAttackStat(mon, Pokemon_GetValue(pokemon, MON_DATA_SP_ATK, NULL));
            Unk8017DB9C_SetSpDefenseStat(mon, Pokemon_GetValue(pokemon, MON_DATA_SP_DEF, NULL));
            Unk8017DB9C_SetSpeedStat(mon, Pokemon_GetValue(pokemon, MON_DATA_SPEED, NULL));
            Unk8017DB9C_SetHpEV(mon, Pokemon_GetValue(pokemon, MON_DATA_HP_EV, NULL));
            Unk8017DB9C_SetAttackEV(mon, Pokemon_GetValue(pokemon, MON_DATA_ATK_EV, NULL));
            Unk8017DB9C_SetDefenseEV(mon, Pokemon_GetValue(pokemon, MON_DATA_DEF_EV, NULL));
            Unk8017DB9C_SetSpAttackEV(mon, Pokemon_GetValue(pokemon, MON_DATA_SPATK_EV, NULL));
            Unk8017DB9C_SetSpDefenseEV(mon, Pokemon_GetValue(pokemon, MON_DATA_SPDEF_EV, NULL));
            Unk8017DB9C_SetSpeedEV(mon, Pokemon_GetValue(pokemon, MON_DATA_SPEED_EV, NULL));
            Unk8017DB9C_SetHpIV(mon, Pokemon_GetValue(pokemon, MON_DATA_HP_IV, NULL));
            Unk8017DB9C_SetAttackIV(mon, Pokemon_GetValue(pokemon, MON_DATA_ATK_IV, NULL));
            Unk8017DB9C_SetDefenseIV(mon, Pokemon_GetValue(pokemon, MON_DATA_DEF_IV, NULL));
            Unk8017DB9C_SetSpAttackIV(mon, Pokemon_GetValue(pokemon, MON_DATA_SPATK_IV, NULL));
            Unk8017DB9C_SetSpDefenseIV(mon, Pokemon_GetValue(pokemon, MON_DATA_SPDEF_IV, NULL));
            Unk8017DB9C_SetSpeedIV(mon, Pokemon_GetValue(pokemon, MON_DATA_SPEED_IV, NULL));

            if (source->_1fc[lbl_8048DFC8[trainer][fn_803C91C0(trainer, slot)]]._8a_4) {
                Unk8017DB9C_Set63(mon, 1);
            } else if (source->_1fc[lbl_8048DFC8[trainer][fn_803C91C0(trainer, slot)]]._8a_6) {
                Unk8017DB9C_Set63(mon, 2);
            } else if (source->_1fc[lbl_8048DFC8[trainer][fn_803C91C0(trainer, slot)]]._8a_5) {
                Unk8017DB9C_Set63(mon, 3);
            }
            Unk8017DB9C_Set64(mon, source->_1fc[lbl_8048DFC8[trainer][fn_803C91C0(trainer, slot)]]._8b);
        }
    }
}
