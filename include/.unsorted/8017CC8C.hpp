#pragma once

#include ".unsorted/800559D4.hpp"
#include ".unsorted/8011C974.hpp"
#include "ds/pokemon.hpp"

#include <revolution/types.h>

struct BattleSystem;
struct FieldConditions;
struct MoveEffectsData;
struct SideConditions;

/*
 * The state of the battle as the game code that chooses the moves of the opponents sees it. The functions below that
 * take one of its objects accept NULL.
 */

// size: 0x4
struct Unk8017D170 {
    /* 0x0 */ u16 move;
    /* 0x2 */ u8 pp;
    /* 0x3 */ u8 ppUps;
};

// size: 0xC
struct Unk8017E398 {
    /* 0x0 */ u16 hp;
    /* 0x2 */ u16 attack;
    /* 0x4 */ u16 defense;
    /* 0x6 */ u16 spAttack;
    /* 0x8 */ u16 spDefense;
    /* 0xA */ u16 speed;
};

// The data of a Pokemon. fn_801C4E9C copies one.
// size: 0x6C
struct Unk8017DB9C {
    /* 0x00 */ u16 species;
    /* 0x02 */ u16 heldItem;
    /* 0x04 */ u16 curHP;
    /* 0x06 */ u16 friendship;
    /* 0x08 */ u16 _08;
    /* 0x0A */ u8 _0A;
    /* 0x0B */ u8 _0B;
    /* 0x0C */ u8 _0C;
    /* 0x0D */ u8 level;
    /* 0x10 */ u32 status;
    /* 0x14 */ u8 _14;
    /* 0x15 */ u8 _15;
    /* 0x16 */ u16 _16_15_8 : 8;
    /* 0x16 */ u16 isEgg : 1;
    /* 0x16 */ u16 _16_6 : 1;
    /* 0x16 */ u16 _16_5_0 : 6;
    /* 0x18 */ u16 _18;
    /* 0x1A */ u8 ability;
    /* 0x1C */ u32 exp;
    /* 0x20 */ u32 otID;
    /* 0x24 */ u32 personality;
    /* 0x28 */ u32 _28;
    /* 0x2C */ Unk8017D170 moves[LEARNED_MOVES_MAX];
    /* 0x3C */ Unk8017E398 stats;
    /* 0x48 */ Unk8017E398 evs;
    /* 0x54 */ Unk8017E398 ivs;
    /* 0x60 */ u16 _60;
    /* 0x62 */ u8 _62;
    /* 0x63 */ u8 _63;
    /* 0x64 */ u8 _64;
    /* 0x65 */ u8 _65;
    /* 0x68 */ u32 _68;
};

// A member of a party.
// size: 0x774
struct Unk8017CE00 {
    /* 0x000 */ Unk8017DB9C *_000;
    /* 0x004 */ Unk8017DB9C _004;
    /* 0x070 */ u8 _070;
    /* 0x074 */ u32 _074[224][2];
};

// A move of a battler, with the power and the type worked out for it. fn_801C64B0 initializes it.
// size: 0x20
struct Unk8019DE78 {
    /* 0x00 */ s8 _00;
    /* 0x02 */ u16 move;
    /* 0x04 */ u16 _04;
    /* 0x06 */ u16 _06;
    /* 0x08 */ u8 _unk8[0x4];
    /* 0x0C */ u8 _0C;
    /* 0x0D */ u8 _0D;
    /* 0x10 */ s32 _10;
    /* 0x14 */ s32 _14;
    /* 0x18 */ u16 power;
    /* 0x1A */ u16 type;
    /* 0x1C */ u8 _1C;
    /* 0x1D */ u8 _1D;
};

// size: 0xC
struct Unk801C46C0 {
    /* 0x0 */ u32 _0;
    /* 0x4 */ u16 move;
    /* 0x6 */ u8 _unk6[0x6];
};

// A Pokemon in battle.
// size: 0x8CC
struct Unk8048DFB8 {
    /* 0x000 */ u32 _000;
    /* 0x004 */ Unk8017CE00 *_004;
    /* 0x008 */ Unk8017CE00 *_008;
    /* 0x00C */ Unk8017CE00 _00C;
    /* 0x780 */ Unk8017D170 moves[LEARNED_MOVES_MAX];
    /* 0x790 */ u32 volatileStatus;
    /* 0x794 */ u32 moveEffectsMask;
    /* 0x798 */ MoveEffectsData *moveEffectsData;
    /* 0x79C */ Unk8019DE78 _79C;
    /* 0x7BC */ Unk8019DE78 _7BC;
    /* 0x7DC */ u32 _7DC[2];
    /* 0x7E4 */ u32 _7E4;
    /* 0x7E8 */ u32 _7E8;
    /* 0x7EC */ u8 attackStage;
    /* 0x7ED */ u8 defenseStage;
    /* 0x7EE */ u8 spAttackStage;
    /* 0x7EF */ u8 spDefenseStage;
    /* 0x7F0 */ u8 speedStage;
    /* 0x7F1 */ u8 accuracyStage;
    /* 0x7F2 */ u8 evasionStage;
    /* 0x7F3 */ u8 _7F3;
    /* 0x7F4 */ u16 _7F4;
    /* 0x7F6 */ u16 _7F6;
    /* 0x7F8 */ u16 _7F8;
    /* 0x7FA */ s16 _7FA[12];
    /* 0x814 */ u32 _814[12];
    /* 0x844 */ u8 type1;
    /* 0x845 */ u8 type2;
    /* 0x846 */ u16 ability;
    /* 0x848 */ u32 _848;
    /* 0x84C */ u8 _84C;
    /* 0x84D */ u8 _84D;
    /* 0x84E */ u8 _84E;
    /* 0x84F */ u8 _84F;
    /* 0x850 */ u16 moveSketched;
    /* 0x852 */ u16 movePrev;
    /* 0x854 */ u16 _854;
    /* 0x856 */ u16 _856;
    /* 0x858 */ u16 _858;
    /* 0x85A */ u16 _85A;
    /* 0x85C */ s16 _85C;
    /* 0x85E */ u16 _85E;
    /* 0x860 */ u16 moveCopied;
    /* 0x862 */ u16 _862;
    /* 0x864 */ u8 _864;
    /* 0x866 */ u16 _866;
    /* 0x868 */ u16 _868;
    /* 0x86A */ u16 _86A;
    /* 0x86C */ s16 _86C;
    /* 0x86E */ u16 _86E;
    /* 0x870 */ s16 _870;
    /* 0x872 */ u16 _872;
    /* 0x874 */ u8 _874;
    /* 0x875 */ u8 _875;
    /* 0x876 */ u8 _876;
    /* 0x877 */ u8 _877;
    /* 0x878 */ u8 _878;
    /* 0x879 */ u8 _879;
    /* 0x87A */ u8 _87A;
    /* 0x87B */ u8 _87B;
    /* 0x87C */ u8 _87C;
    /* 0x87D */ u8 _87D;
    /* 0x87E */ u8 _87E;
    /* 0x87F */ u8 _87F;
    /* 0x880 */ u8 _880;
    /* 0x881 */ u8 _881;
    /* 0x882 */ u8 _882;
    /* 0x883 */ u8 _883;
    /* 0x884 */ u8 _884;
    /* 0x885 */ u8 _885;
    /* 0x886 */ u8 _886;
    /* 0x887 */ u8 _887;
    /* 0x888 */ u8 _888;
    /* 0x88C */ u32 _88C;
    /* 0x890 */ s16 _890;
    /* 0x892 */ u16 _892;
    /* 0x894 */ s16 _894;
    /* 0x896 */ u16 _896;
    /* 0x898 */ u8 _898;
    /* 0x899 */ u8 _899;
    /* 0x89A */ s16 _89A;
    /* 0x89C */ Unk801C46C0 _89C[4];
};

// A trainer: its party, then the battlers it sent out.
// size: 0x4A9C
struct Unk8048DFA8 {
    /* 0x0000 */ u16 _0000;
    /* 0x0004 */ Unk8017DB9C _0004[MAX_PARTY_SIZE];
    /* 0x028C */ Unk8017CE00 _028C[MAX_PARTY_SIZE];
    /* 0x2F44 */ Unk8048DFB8 _2F44[2];
    /* 0x40DC */ u8 _unk40DC[0x8FC];
    /* 0x49D8 */ u8 _49D8;
    /* 0x49D9 */ u8 _49D9;
    /* 0x49DA */ u16 _49DA[96];
};

// A side of the battle.
// size: 0x9544
struct Unk8017CDD8 {
    /* 0x0000 */ u16 _0000;
    /* 0x0004 */ u32 sideConditionsMask;
    /* 0x0008 */ SideConditions *sideConditions;
    /* 0x000C */ Unk8048DFA8 _000C[2];
};

// size: 0x12A98
struct Unk8063F248 {
    /* 0x00000 */ u32 fieldConditionsMask;
    /* 0x00004 */ FieldConditions *fieldConditions;
    /* 0x00008 */ u16 totalTurns;
    /* 0x0000C */ Unk8017CDD8 _0000C[2];
    /* 0x12A94 */ u32 battleType;
};

// size: 0x10
struct Unk8063F24C {
    /* 0x0 */ u8 _unk0[0x8];
    /* 0x8 */ u32 battleType;
    /* 0xC */ u8 _C;
    /* 0xD */ u8 _D;
    /* 0xE */ u8 _E;
    /* 0xF */ u8 _unkF[0x1];
};

void fn_8017CC8C(u32 battleType);
void fn_8017CE50(BattleSystem *battleSys);
void fn_8017CED8(BattleSystem *battleSys);
void fn_8017D230(u32 battleType);
void fn_8017D2A8(u32 battleType);
void fn_8017D2DC(u32 battleType);
void fn_8017D530(BattleSystem *battleSys);
void fn_8017D568(BattleSystem *battleSys);
void fn_8017DAE0(BattleSystem *battleSys);
void fn_8017DBBC(BattleSystem *battleSys);

inline void Unk8063F248_SetFieldConditionsMask(Unk8063F248 *arg0, u32 fieldConditionsMask) {
    if (arg0 != NULL) {
        arg0->fieldConditionsMask = fieldConditionsMask;
    }
}

inline void Unk8063F248_SetFieldConditions(Unk8063F248 *arg0, FieldConditions *fieldConditions) {
    if (arg0 != NULL) {
        arg0->fieldConditions = fieldConditions;
    }
}

inline void Unk8063F248_SetTotalTurns(Unk8063F248 *arg0, u16 totalTurns) {
    if (arg0 != NULL) {
        arg0->totalTurns = totalTurns;
    }
}

inline void Unk8063F248_SetBattleType(Unk8063F248 *arg0, u32 battleType) {
    if (arg0 != NULL) {
        arg0->battleType = battleType;
    }
}

inline u16 Unk8063F248_GetTotalTurns(Unk8063F248 *arg0) {
    if (arg0 == NULL) {
        return 0;
    }
    return arg0->totalTurns;
}

inline void Unk8063F24C_SetBattleType(Unk8063F24C *arg0, u32 battleType) {
    if (arg0 != NULL) {
        arg0->battleType = battleType;
    }
}

inline void Unk8063F24C_SetC(Unk8063F24C *arg0, u8 _C) {
    if (arg0 != NULL) {
        arg0->_C = _C;
    }
}

inline void Unk8063F24C_SetD(Unk8063F24C *arg0, u8 _D) {
    if (arg0 != NULL) {
        arg0->_D = _D;
    }
}

inline void Unk8063F24C_SetE(Unk8063F24C *arg0, u8 _E) {
    if (arg0 != NULL) {
        arg0->_E = _E;
    }
}

inline void Unk8017CDD8_Set0000(Unk8017CDD8 *arg0, u16 _0000) {
    if (arg0 != NULL) {
        arg0->_0000 = _0000;
    }
}

inline void Unk8017CDD8_SetSideConditionsMask(Unk8017CDD8 *arg0, u32 sideConditionsMask) {
    if (arg0 != NULL) {
        arg0->sideConditionsMask = sideConditionsMask;
    }
}

inline void Unk8017CDD8_SetSideConditions(Unk8017CDD8 *arg0, SideConditions *sideConditions) {
    if (arg0 != NULL) {
        arg0->sideConditions = sideConditions;
    }
}

inline void Unk8017CE00_Set000(Unk8017CE00 *arg0, Unk8017DB9C *_000) {
    if (arg0 != NULL) {
        arg0->_000 = _000;
    }
}

inline void Unk8017CE00_Set070(Unk8017CE00 *arg0, u8 _070) {
    if (arg0 != NULL) {
        arg0->_070 = _070;
    }
}

inline void Unk8017D170_SetMove(Unk8017D170 *arg0, u16 move) {
    if (arg0 != NULL) {
        arg0->move = move;
    }
}

inline void Unk8017D170_SetPp(Unk8017D170 *arg0, u8 pp) {
    if (arg0 != NULL) {
        arg0->pp = pp;
    }
}

inline void Unk8017D170_SetPpUps(Unk8017D170 *arg0, u8 ppUps) {
    if (arg0 != NULL) {
        arg0->ppUps = ppUps;
    }
}

inline void Unk8017E398_SetHp(Unk8017E398 *arg0, u16 hp) {
    if (arg0 != NULL) {
        arg0->hp = hp;
    }
}

inline void Unk8017E398_SetAttack(Unk8017E398 *arg0, u16 attack) {
    if (arg0 != NULL) {
        arg0->attack = attack;
    }
}

inline void Unk8017E398_SetDefense(Unk8017E398 *arg0, u16 defense) {
    if (arg0 != NULL) {
        arg0->defense = defense;
    }
}

inline void Unk8017E398_SetSpAttack(Unk8017E398 *arg0, u16 spAttack) {
    if (arg0 != NULL) {
        arg0->spAttack = spAttack;
    }
}

inline void Unk8017E398_SetSpDefense(Unk8017E398 *arg0, u16 spDefense) {
    if (arg0 != NULL) {
        arg0->spDefense = spDefense;
    }
}

inline void Unk8017E398_SetSpeed(Unk8017E398 *arg0, u16 speed) {
    if (arg0 != NULL) {
        arg0->speed = speed;
    }
}

inline void Unk8017DB9C_SetSpecies(Unk8017DB9C *arg0, u16 species) {
    if (arg0 != NULL) {
        arg0->species = species;
    }
}

inline void Unk8017DB9C_SetHeldItem(Unk8017DB9C *arg0, u16 heldItem) {
    if (arg0 != NULL) {
        arg0->heldItem = heldItem;
    }
}

inline void Unk8017DB9C_SetCurHP(Unk8017DB9C *arg0, u16 curHP) {
    if (arg0 != NULL) {
        arg0->curHP = curHP;
    }
}

inline void Unk8017DB9C_SetFriendship(Unk8017DB9C *arg0, u16 friendship) {
    if (arg0 != NULL) {
        arg0->friendship = friendship;
    }
}

inline void Unk8017DB9C_SetLevel(Unk8017DB9C *arg0, u8 level) {
    if (arg0 != NULL) {
        arg0->level = level;
    }
}

inline void Unk8017DB9C_SetStatus(Unk8017DB9C *arg0, u32 status) {
    if (arg0 != NULL) {
        arg0->status = status;
    }
}

inline void Unk8017DB9C_SetIsEgg(Unk8017DB9C *arg0, BOOL isEgg) {
    if (arg0 != NULL) {
        arg0->isEgg = isEgg;
    }
}

inline void Unk8017DB9C_SetAbility(Unk8017DB9C *arg0, u8 ability) {
    if (arg0 != NULL) {
        arg0->ability = ability;
    }
}

inline void Unk8017DB9C_SetExp(Unk8017DB9C *arg0, u32 exp) {
    if (arg0 != NULL) {
        arg0->exp = exp;
    }
}

inline void Unk8017DB9C_SetOtID(Unk8017DB9C *arg0, u32 otID) {
    if (arg0 != NULL) {
        arg0->otID = otID;
    }
}

inline void Unk8017DB9C_SetPersonality(Unk8017DB9C *arg0, u32 personality) {
    if (arg0 != NULL) {
        arg0->personality = personality;
    }
}

inline void Unk8017DB9C_Set63(Unk8017DB9C *arg0, u8 _63) {
    if (arg0 != NULL) {
        arg0->_63 = _63;
    }
}

inline void Unk8017DB9C_Set64(Unk8017DB9C *arg0, u8 _64) {
    if (arg0 != NULL) {
        arg0->_64 = _64;
    }
}

inline void Unk8048DFB8_Set004(Unk8048DFB8 *arg0, Unk8017CE00 *_004) {
    if (arg0 != NULL) {
        arg0->_004 = _004;
    }
}

inline void Unk8048DFB8_Set008(Unk8048DFB8 *arg0, Unk8017CE00 *_008) {
    if (arg0 != NULL) {
        arg0->_008 = _008;
    }
}

inline void Unk8048DFB8_SetVolatileStatus(Unk8048DFB8 *arg0, u32 volatileStatus) {
    if (arg0 != NULL) {
        arg0->volatileStatus = volatileStatus;
    }
}

inline void Unk8048DFB8_SetMoveEffectsMask(Unk8048DFB8 *arg0, u32 moveEffectsMask) {
    if (arg0 != NULL) {
        arg0->moveEffectsMask = moveEffectsMask;
    }
}

inline void Unk8048DFB8_SetMoveEffectsData(Unk8048DFB8 *arg0, MoveEffectsData *moveEffectsData) {
    if (arg0 != NULL) {
        arg0->moveEffectsData = moveEffectsData;
    }
}

inline void Unk8048DFB8_SetAttackStage(Unk8048DFB8 *arg0, u8 attackStage) {
    if (arg0 != NULL) {
        arg0->attackStage = attackStage;
    }
}

inline void Unk8048DFB8_SetDefenseStage(Unk8048DFB8 *arg0, u8 defenseStage) {
    if (arg0 != NULL) {
        arg0->defenseStage = defenseStage;
    }
}

inline void Unk8048DFB8_SetSpAttackStage(Unk8048DFB8 *arg0, u8 spAttackStage) {
    if (arg0 != NULL) {
        arg0->spAttackStage = spAttackStage;
    }
}

inline void Unk8048DFB8_SetSpDefenseStage(Unk8048DFB8 *arg0, u8 spDefenseStage) {
    if (arg0 != NULL) {
        arg0->spDefenseStage = spDefenseStage;
    }
}

inline void Unk8048DFB8_SetSpeedStage(Unk8048DFB8 *arg0, u8 speedStage) {
    if (arg0 != NULL) {
        arg0->speedStage = speedStage;
    }
}

inline void Unk8048DFB8_SetAccuracyStage(Unk8048DFB8 *arg0, u8 accuracyStage) {
    if (arg0 != NULL) {
        arg0->accuracyStage = accuracyStage;
    }
}

inline void Unk8048DFB8_SetEvasionStage(Unk8048DFB8 *arg0, u8 evasionStage) {
    if (arg0 != NULL) {
        arg0->evasionStage = evasionStage;
    }
}

inline void Unk8048DFB8_SetType1(Unk8048DFB8 *arg0, u8 type1) {
    if (arg0 != NULL) {
        arg0->type1 = type1;
    }
}

inline void Unk8048DFB8_SetType2(Unk8048DFB8 *arg0, u8 type2) {
    if (arg0 != NULL) {
        arg0->type2 = type2;
    }
}

inline void Unk8048DFB8_SetAbility(Unk8048DFB8 *arg0, u16 ability) {
    if (arg0 != NULL) {
        arg0->ability = ability;
    }
}

inline void Unk8048DFB8_SetMoveSketched(Unk8048DFB8 *arg0, u16 moveSketched) {
    if (arg0 != NULL) {
        arg0->moveSketched = moveSketched;
    }
}

inline void Unk8048DFB8_SetMovePrev(Unk8048DFB8 *arg0, u16 movePrev) {
    if (arg0 != NULL) {
        arg0->movePrev = movePrev;
    }
}

inline void Unk8048DFB8_Set854(Unk8048DFB8 *arg0, u16 _854) {
    if (arg0 != NULL) {
        arg0->_854 = _854;
    }
}

inline void Unk8048DFB8_SetMoveCopied(Unk8048DFB8 *arg0, u16 moveCopied) {
    if (arg0 != NULL) {
        arg0->moveCopied = moveCopied;
    }
}

inline void Unk8048DFB8_Set864(Unk8048DFB8 *arg0, BOOL _864) {
    if (arg0 != NULL) {
        arg0->_864 = _864;
    }
}

inline Unk8017CE00 *Unk8048DFB8_Get008(Unk8048DFB8 *arg0) {
    if (arg0 == NULL) {
        return NULL;
    }
    return arg0->_008;
}

inline Unk8017CDD8 *fn_8017CDD8(Unk8063F248 *arg0, u32 side) {
    if (arg0 == NULL) {
        return NULL;
    }
    return &arg0->_0000C[side];
}

inline Unk8017CE00 *fn_8017CE00(Unk8048DFA8 *arg0, u32 idx) {
    if (arg0 == NULL) {
        return NULL;
    }
    return &arg0->_028C[idx];
}

inline Unk80058EA0 *fn_8017CE20(Unk8011C974 *arg0, u32 trainer) {
    if (trainer & 1) {
        return &arg0->_044c[1][(trainer >> 1) & 1];
    }
    return &arg0->_044c[0][(trainer >> 1) & 1];
}

inline u32 fn_8017D100(Unk8063F24C *arg0) {
    if (arg0 == NULL) {
        return 0;
    }
    return arg0->battleType;
}

inline Unk8017DB9C *fn_8017D118(Unk8017CE00 *arg0) {
    if (arg0 == NULL) {
        return NULL;
    }
    return &arg0->_004;
}

Unk8017D170 *fn_8017D170(Unk8017DB9C *arg0, u16 idx);

inline void fn_8017D130(Unk8017DB9C *arg0, u16 idx, u16 move) {
    if (arg0 != NULL) {
        Unk8017D170_SetMove(fn_8017D170(arg0, idx), move);
    }
}

inline Unk8017D170 *fn_8017D170(Unk8017DB9C *arg0, u16 idx) {
    if (arg0 == NULL) {
        return NULL;
    }
    return &arg0->moves[idx];
}

inline Unk8017D170 *fn_8017D190(Unk8048DFB8 *arg0, u16 idx) {
    if (arg0 == NULL) {
        return NULL;
    }
    return &arg0->moves[idx];
}

inline void fn_8017D1B0(Unk8017DB9C *arg0, u16 idx, u8 pp) {
    if (arg0 != NULL) {
        Unk8017D170_SetPp(fn_8017D170(arg0, idx), pp);
    }
}

inline void fn_8017D1F0(Unk8017DB9C *arg0, u16 idx, u8 ppUps) {
    if (arg0 != NULL) {
        Unk8017D170_SetPpUps(fn_8017D170(arg0, idx), ppUps);
    }
}

inline Unk8048DFB8 *fn_8017D510(Unk8048DFA8 *arg0, u32 idx) {
    if (arg0 == NULL) {
        return NULL;
    }
    return &arg0->_2F44[idx];
}

inline void fn_8017DA20(Unk8048DFB8 *arg0, u16 idx, u16 move) {
    if (arg0 != NULL) {
        Unk8017D170_SetMove(fn_8017D190(arg0, idx), move);
    }
}

inline void fn_8017DA60(Unk8048DFB8 *arg0, u16 idx, u8 pp) {
    if (arg0 != NULL) {
        Unk8017D170_SetPp(fn_8017D190(arg0, idx), pp);
    }
}

inline void fn_8017DAA0(Unk8048DFB8 *arg0, u16 idx, u8 ppUps) {
    if (arg0 != NULL) {
        Unk8017D170_SetPpUps(fn_8017D190(arg0, idx), ppUps);
    }
}

inline u16 Unk8048DFB8_GetMove(Unk8048DFB8 *arg0, u16 idx) {
    if (arg0 == NULL) {
        return 0;
    }
    Unk8017D170 *slot = fn_8017D190(arg0, idx);
    if (slot == NULL) {
        return 0;
    }
    return slot->move;
}

inline u8 Unk8048DFB8_GetPp(Unk8048DFB8 *arg0, u16 idx) {
    if (arg0 == NULL) {
        return 0;
    }
    Unk8017D170 *slot = fn_8017D190(arg0, idx);
    if (slot == NULL) {
        return 0;
    }
    return slot->pp;
}

inline u8 Unk8048DFB8_GetPpUps(Unk8048DFB8 *arg0, u16 idx) {
    if (arg0 == NULL) {
        return 0;
    }
    Unk8017D170 *slot = fn_8017D190(arg0, idx);
    if (slot == NULL) {
        return 0;
    }
    return slot->ppUps;
}

inline Unk8017DB9C *fn_8017DB9C(Unk8048DFA8 *arg0, u32 idx) {
    if (arg0 == NULL) {
        return NULL;
    }
    return &arg0->_0004[idx];
}

inline Unk8017E398 *fn_8017E398(Unk8017DB9C *arg0) {
    if (arg0 == NULL) {
        return NULL;
    }
    return &arg0->stats;
}

inline Unk8017E398 *fn_8017E3B0(Unk8017DB9C *arg0) {
    if (arg0 == NULL) {
        return NULL;
    }
    return &arg0->evs;
}

inline Unk8017E398 *fn_8017E3C8(Unk8017DB9C *arg0) {
    if (arg0 == NULL) {
        return NULL;
    }
    return &arg0->ivs;
}

inline void Unk8017DB9C_SetHpStat(Unk8017DB9C *arg0, u16 hp) {
    if (arg0 != NULL) {
        Unk8017E398_SetHp(fn_8017E398(arg0), hp);
    }
}

inline void Unk8017DB9C_SetAttackStat(Unk8017DB9C *arg0, u16 attack) {
    if (arg0 != NULL) {
        Unk8017E398_SetAttack(fn_8017E398(arg0), attack);
    }
}

inline void Unk8017DB9C_SetDefenseStat(Unk8017DB9C *arg0, u16 defense) {
    if (arg0 != NULL) {
        Unk8017E398_SetDefense(fn_8017E398(arg0), defense);
    }
}

inline void Unk8017DB9C_SetSpAttackStat(Unk8017DB9C *arg0, u16 spAttack) {
    if (arg0 != NULL) {
        Unk8017E398_SetSpAttack(fn_8017E398(arg0), spAttack);
    }
}

inline void Unk8017DB9C_SetSpDefenseStat(Unk8017DB9C *arg0, u16 spDefense) {
    if (arg0 != NULL) {
        Unk8017E398_SetSpDefense(fn_8017E398(arg0), spDefense);
    }
}

inline void Unk8017DB9C_SetSpeedStat(Unk8017DB9C *arg0, u16 speed) {
    if (arg0 != NULL) {
        Unk8017E398_SetSpeed(fn_8017E398(arg0), speed);
    }
}

inline void Unk8017DB9C_SetHpEV(Unk8017DB9C *arg0, u8 hp) {
    if (arg0 != NULL) {
        Unk8017E398_SetHp(fn_8017E3B0(arg0), hp);
    }
}

inline void Unk8017DB9C_SetAttackEV(Unk8017DB9C *arg0, u8 attack) {
    if (arg0 != NULL) {
        Unk8017E398_SetAttack(fn_8017E3B0(arg0), attack);
    }
}

inline void Unk8017DB9C_SetDefenseEV(Unk8017DB9C *arg0, u8 defense) {
    if (arg0 != NULL) {
        Unk8017E398_SetDefense(fn_8017E3B0(arg0), defense);
    }
}

inline void Unk8017DB9C_SetSpAttackEV(Unk8017DB9C *arg0, u8 spAttack) {
    if (arg0 != NULL) {
        Unk8017E398_SetSpAttack(fn_8017E3B0(arg0), spAttack);
    }
}

inline void Unk8017DB9C_SetSpDefenseEV(Unk8017DB9C *arg0, u8 spDefense) {
    if (arg0 != NULL) {
        Unk8017E398_SetSpDefense(fn_8017E3B0(arg0), spDefense);
    }
}

inline void Unk8017DB9C_SetSpeedEV(Unk8017DB9C *arg0, u8 speed) {
    if (arg0 != NULL) {
        Unk8017E398_SetSpeed(fn_8017E3B0(arg0), speed);
    }
}

inline void Unk8017DB9C_SetHpIV(Unk8017DB9C *arg0, u8 hp) {
    if (arg0 != NULL) {
        Unk8017E398_SetHp(fn_8017E3C8(arg0), hp);
    }
}

inline void Unk8017DB9C_SetAttackIV(Unk8017DB9C *arg0, u8 attack) {
    if (arg0 != NULL) {
        Unk8017E398_SetAttack(fn_8017E3C8(arg0), attack);
    }
}

inline void Unk8017DB9C_SetDefenseIV(Unk8017DB9C *arg0, u8 defense) {
    if (arg0 != NULL) {
        Unk8017E398_SetDefense(fn_8017E3C8(arg0), defense);
    }
}

inline void Unk8017DB9C_SetSpAttackIV(Unk8017DB9C *arg0, u8 spAttack) {
    if (arg0 != NULL) {
        Unk8017E398_SetSpAttack(fn_8017E3C8(arg0), spAttack);
    }
}

inline void Unk8017DB9C_SetSpDefenseIV(Unk8017DB9C *arg0, u8 spDefense) {
    if (arg0 != NULL) {
        Unk8017E398_SetSpDefense(fn_8017E3C8(arg0), spDefense);
    }
}

inline void Unk8017DB9C_SetSpeedIV(Unk8017DB9C *arg0, u8 speed) {
    if (arg0 != NULL) {
        Unk8017E398_SetSpeed(fn_8017E3C8(arg0), speed);
    }
}
