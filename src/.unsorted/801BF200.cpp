#include ".unsorted/801BF200.hpp"

#include ".unsorted/8017E954.hpp"
#include ".unsorted/8018777C.hpp"
#include ".unsorted/8019BEC4.hpp"
#include ".unsorted/801A5A54.hpp"
#include ".unsorted/8038F1CC.hpp"
#include "ds/DSbridge.hpp"
#include "ds/battle/battle_lib.hpp"
#include "ds/battle/battle_script.hpp"
#include "ds/battle/battle_system.hpp"
#include "ds/constants/abilities.hpp"
#include "ds/constants/moves.hpp"
#include "ds/constants/species.hpp"
#include "ds/constants/types.hpp"
#include "ds/move_table.hpp"
#include "gs/GSmath.hpp"

// size: 0x10
struct Unk801BFC40 {
    /* 0x0 */ u32 ability;
    /* 0x4 */ u32 count;
    /* 0x8 */ int relation;
    /* 0xC */ Unk8048DFB8 *reference;
};

// size: 0x10
struct Unk801BFC94 {
    /* 0x0 */ u32 ability;
    /* 0x4 */ Unk8048DFB8 *battler;
    /* 0x8 */ int relation;
    /* 0xC */ Unk8048DFB8 *reference;
};

// size: 0x10
struct Unk801BFE24 {
    /* 0x0 */ Unk8048DFB8 *reference;
    /* 0x4 */ u32 count;
    /* 0x8 */ int relation;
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
extern Unk801C67D8 lbl_804218D8[277];
extern Unk801C6798 lbl_80421D2C[277];
extern Unk801C6858 lbl_80422180[278];
extern Unk801C6798 lbl_804225D8[198];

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

inline u16 Unk8017DB9C_GetCurHP(Unk8017DB9C *mon) {
    if (mon == NULL) {
        return 0;
    }
    return mon->curHP;
}

inline u32 Unk8017DB9C_GetStatus(Unk8017DB9C *mon) {
    if (mon == NULL) {
        return 0;
    }
    return mon->status;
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

inline u8 Unk8017DB9C_GetLevel(Unk8017DB9C *mon) {
    if (mon == NULL) {
        return 0;
    }
    return mon->level;
}

inline Unk8017CE00 *Unk8048DFB8_Get008(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return NULL;
    }
    return battler->_008;
}

inline Unk8017CE00 *Unk8048DFB8_Get00C(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return NULL;
    }
    return &battler->_00C;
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

inline u16 Unk8048DFB8_GetMovePrev(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->movePrev;
}

inline u32 Unk8048DFB8_GetEncoredMoveSlot(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->moveEffectsData->encoredMoveSlot;
}

inline u16 Unk8048DFB8_GetChoiceLockedMove(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->moveEffectsData->choiceLockedMove;
}

inline u8 Unk8017D170_GetPp(Unk8017D170 *arg0) {
    if (arg0 == NULL) {
        return 0;
    }
    return arg0->pp;
}

inline u8 Unk8017DB9C_GetPp(Unk8017DB9C *mon, u16 moveSlot) {
    if (mon == NULL) {
        return 0;
    }
    return Unk8017D170_GetPp(Unk8017DB9C_GetMoveSlot(mon, moveSlot));
}

inline u16 Unk8017E398_GetSpeed(Unk8017E398 *arg0) {
    if (arg0 == NULL) {
        return 0;
    }
    return arg0->speed;
}

inline u16 Unk8017DB9C_GetSpeed(Unk8017DB9C *mon) {
    if (mon == NULL) {
        return 0;
    }
    return Unk8017E398_GetSpeed(Unk8017DB9C_GetStats(mon));
}

inline u16 Unk8017E398_GetAttack(Unk8017E398 *arg0) {
    if (arg0 == NULL) {
        return 0;
    }
    return arg0->attack;
}

inline u16 Unk8017E398_GetDefense(Unk8017E398 *arg0) {
    if (arg0 == NULL) {
        return 0;
    }
    return arg0->defense;
}

inline u16 Unk8017E398_GetSpAttack(Unk8017E398 *arg0) {
    if (arg0 == NULL) {
        return 0;
    }
    return arg0->spAttack;
}

inline u16 Unk8017E398_GetSpDefense(Unk8017E398 *arg0) {
    if (arg0 == NULL) {
        return 0;
    }
    return arg0->spDefense;
}

inline Unk8017E398 *Unk8017DB9C_GetIvs(Unk8017DB9C *mon) {
    if (mon == NULL) {
        return NULL;
    }
    return &mon->ivs;
}

inline u8 Unk8017DB9C_GetHPIv(Unk8017DB9C *mon) {
    if (mon == NULL) {
        return 0;
    }
    return Unk8017E398_GetHP(Unk8017DB9C_GetIvs(mon));
}

inline u8 Unk8017DB9C_GetAttackIv(Unk8017DB9C *mon) {
    if (mon == NULL) {
        return 0;
    }
    return Unk8017E398_GetAttack(Unk8017DB9C_GetIvs(mon));
}

inline u8 Unk8017DB9C_GetDefenseIv(Unk8017DB9C *mon) {
    if (mon == NULL) {
        return 0;
    }
    return Unk8017E398_GetDefense(Unk8017DB9C_GetIvs(mon));
}

inline u8 Unk8017DB9C_GetSpAttackIv(Unk8017DB9C *mon) {
    if (mon == NULL) {
        return 0;
    }
    return Unk8017E398_GetSpAttack(Unk8017DB9C_GetIvs(mon));
}

inline u8 Unk8017DB9C_GetSpDefenseIv(Unk8017DB9C *mon) {
    if (mon == NULL) {
        return 0;
    }
    return Unk8017E398_GetSpDefense(Unk8017DB9C_GetIvs(mon));
}

inline u8 Unk8017DB9C_GetSpeedIv(Unk8017DB9C *mon) {
    if (mon == NULL) {
        return 0;
    }
    return Unk8017E398_GetSpeed(Unk8017DB9C_GetIvs(mon));
}

// TODO Empties an array of battlers.
void fn_801BF200(Unk8048DFB8 **battlers) {
    for (u16 i = 0; i < 8; i++) {
        battlers[i] = NULL;
    }
}

// TODO Puts a battler in the first free entry of an array and returns its index, or -1 if the array is full.
s16 fn_801BF228(Unk8048DFB8 **battlers, Unk8048DFB8 *battler) {
    for (u16 i = 0; i < 8; i++) {
        if (battlers[i] == NULL) {
            battlers[i] = battler;
            return i;
        }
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

// TODO Returns the weather (enum BattleWeather). checkAbilities is there for Cloud Nine and Air Lock to
// hide it, but fn_801BFC48 never finds them.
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

// TODO Returns the trainer of a battler.
Unk8048DFA8 *fn_801BF694(Unk8063F248 *field, Unk8048DFB8 *battler) {
    Unk8017CE00 *member;
    Unk8048DFA8 *trainer;
    if (battler == NULL) {
        return NULL;
    }
    member = Unk8048DFB8_Get004(battler);
    if (member == NULL) {
        return NULL;
    }
    trainer = fn_801BF5D8(field, member);
    if (trainer == NULL) {
        return NULL;
    }
    return trainer;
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

// TODO Sorts battlers by the order in which they act; NULL entries go to the end.
// TODO Does not match yet: the priorities
void fn_801BF868(Unk8063F248 *field, Unk8048DFB8 **battlers, u16 count, BOOL arg3) {
    s32 priority1;
    s32 priority2;
    u16 j;
    u16 i;
    for (i = 0; i < count - 1; i++) {
        for (j = i + 1; j < count; j++) {
            if (battlers[i] == NULL && battlers[j] == NULL) {
                continue;
            }
            if (battlers[i] == NULL) {
                Unk8048DFB8 *battler = battlers[i];
                battlers[i] = battlers[j];
                battlers[j] = battler;
                continue;
            }
            if (battlers[j] == NULL) {
                continue;
            }
            // Both are always 0 in this game, whatever arg3 is
            priority1 = 0;
            priority2 = 0;
            if (arg3) {
                priority1 = 0;
                priority2 = 0;
            }
            if (priority1 < priority2) {
                continue;
            }
            if (priority1 > priority2) {
                Unk8048DFB8 *battler = battlers[i];
                battlers[i] = battlers[j];
                battlers[j] = battler;
                continue;
            }
            if ((priority1 == 2 && priority2 == 2) || (priority1 == 3 && priority2 == 3)) {
                if (fn_801BF9AC(battlers[i], battlers[j])) {
                    Unk8048DFB8 *battler = battlers[i];
                    battlers[i] = battlers[j];
                    battlers[j] = battler;
                }
            } else if (fn_801BF6F0(field, battlers[i], battlers[j], arg3) == 0) {
                Unk8048DFB8 *battler = battlers[i];
                battlers[i] = battlers[j];
                battlers[j] = battler;
            }
        }
    }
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

// TODO Counts the battlers that have an ability, among those in a given relation (enum Unk801BFC48) to another. Its
// callback fn_801BFC40 counts nothing, so the count is always 0: neither the abilities that hide the weather in
// fn_801BF4C0 nor those that draw a move in fn_801C2120 have an effect.
u16 fn_801BFC48(Unk8063F248 *field, u32 ability, u32 relation, Unk8048DFB8 *reference) {
    Unk801BFC40 arg;
    arg.ability = ability;
    arg.count = 0;
    arg.relation = relation;
    arg.reference = reference;
    fn_801BFAE0(field, fn_801BFC40, &arg, FALSE);
    return arg.count;
}

// TODO Callback of fn_801BFDDC.
// TODO Does not match yet: register allocation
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
// TODO Does not match yet: register allocation
BOOL fn_801BFE24(Unk8048DFB8 *battler, u32 battleType, void *arg) {
    Unk801BFE24 *search = (Unk801BFE24 *)arg;
    u32 onlyActive = search->onlyActive != 0;
    Unk8048DFB8 *reference = search->reference;
    Unk8017CDD8 *wantedSide;
    Unk8017CDD8 *side;

    if (onlyActive == TRUE && !fn_801C38C0(battler)) {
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
    if (Unk8048DFB8_GetVolatileStatus(battler) & VOLATILE_CONDITION_MEAN_LOOK ||
        Unk8048DFB8_GetVolatileStatus(battler) & VOLATILE_CONDITION_BIND ||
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
    return fn_803C940C(fn_803AC828(), 0, trainerIdx, partySlot)->_04[moveSlot];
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
    return fn_803C940C(fn_803AC828(), 0, trainerIdx, partySlot)->_0C[arg2];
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
// range of the move, unless it is negative. As fn_801BFC48 counts nothing, no ability draws a move.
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
s32 fn_801C24B4(u32 move, u16 species, u16 level, u16 defenderSpecies, u8 defenderLevel) {
    s32 defense;
    s32 damage = lbl_8063CE34.speciesData.fn_803918C0(species);
    damage *= (u16)fn_801C66F4(move);
    damage *= level * 2 / 5 + 2;
    defense = lbl_8063CE34.speciesData.fn_803918F4(defenderSpecies);
    if (defense <= 0) {
        defense = 1;
    }
    damage /= defense;
    return damage / 50 + 2;
}

// TODO Works out the damage of a move with the battle code, or 0 if it has no effect; callback and arg6 are not read.
s32 fn_801C256C(Unk8048DFA8 *trainer,
                u32 move,
                Unk8048DFB8 *attacker,
                Unk8048DFB8 *defender,
                BOOL critical,
                Unk801C256C callback,
                u32 arg6) {
    BattleSystem *battleSys = fn_803AC828();
    BattleContext *battleCtx = BattleSystem_GetBattleContext(battleSys);
    u8 attackerId = fn_8017E954(attacker);
    u8 defenderId = fn_8017E954(defender);
    u32 sideConditions = BattleContext_Get(battleSys, battleCtx, BATTLECTX_SIDE_CONDITIONS_MASK, attackerId);
    u32 fieldConditions = fn_803C9158();
    u8 power = 0;
    u8 type = 0;
    u8 criticalMul = 1;
    u8 friendship;
    s32 damage;
    u32 moveStatus;
    if (critical) {
        criticalMul = 2;
    }
    if (move == MOVE_HIDDEN_POWER) {
        s32 powerBits = ((BattleMon_Get(battleCtx, attackerId, BATTLEMON_HP_IV, NULL) & 2) >> 1) |
                        ((BattleMon_Get(battleCtx, attackerId, BATTLEMON_ATTACK_IV, NULL) & 2) >> 0) |
                        ((BattleMon_Get(battleCtx, attackerId, BATTLEMON_DEFENSE_IV, NULL) & 2) << 1) |
                        ((BattleMon_Get(battleCtx, attackerId, BATTLEMON_SPEED_IV, NULL) & 2) << 2) |
                        ((BattleMon_Get(battleCtx, attackerId, BATTLEMON_SP_ATTACK_IV, NULL) & 2) << 3) |
                        ((BattleMon_Get(battleCtx, attackerId, BATTLEMON_SP_DEFENSE_IV, NULL) & 2) << 4);
        s32 typeBits = ((BattleMon_Get(battleCtx, attackerId, BATTLEMON_HP_IV, NULL) & 1) >> 0) |
                       ((BattleMon_Get(battleCtx, attackerId, BATTLEMON_ATTACK_IV, NULL) & 1) << 1) |
                       ((BattleMon_Get(battleCtx, attackerId, BATTLEMON_DEFENSE_IV, NULL) & 1) << 2) |
                       ((BattleMon_Get(battleCtx, attackerId, BATTLEMON_SPEED_IV, NULL) & 1) << 3) |
                       ((BattleMon_Get(battleCtx, attackerId, BATTLEMON_SP_ATTACK_IV, NULL) & 1) << 4) |
                       ((BattleMon_Get(battleCtx, attackerId, BATTLEMON_SP_DEFENSE_IV, NULL) & 1) << 5);
        power = powerBits * 40 / 63 + 30;
        type = typeBits * 15 / 63 + 1;
        if (type >= TYPE_MYSTERY) {
            type++;
        }
    }
    if (move == MOVE_NATURAL_GIFT) {
        power = Battler_NaturalGiftPower(battleCtx, attackerId);
        type = Battler_NaturalGiftType(battleCtx, attackerId);
    }
    if (move == MOVE_REVERSAL || move == MOVE_FLAIL) {
        u16 curHP = fn_80180A9C(trainer, attacker);
        power = fn_803D01BC(curHP, fn_80180AC8(trainer, attacker));
    }
    friendship = BattleMon_Get(battleCtx, attackerId, BATTLEMON_FRIENDSHIP, NULL);
    if (move == MOVE_RETURN) {
        power = friendship;
        if (power != 0) {
            power = friendship * 10 / 25;
        }
    }
    if (move == MOVE_FRUSTRATION) {
        power = 255 - friendship;
        if (power != 0) {
            power = power * 10 / 25;
        }
    }
    if (move == MOVE_LOW_KICK || move == MOVE_GRASS_KNOT) {
        power = fn_803D3400(
            lbl_8063CE34.speciesData.fn_80391DEC(BattleMon_Get(battleCtx, defenderId, BATTLEMON_SPECIES, NULL)));
    }
    damage = fn_803C72E0(battleSys,
                         battleCtx,
                         move,
                         sideConditions,
                         fieldConditions,
                         power,
                         type,
                         attackerId,
                         defenderId,
                         criticalMul);
    BattleMon_Get(battleCtx, defenderId, BATTLEMON_TYPE_1, NULL);
    BattleMon_Get(battleCtx, defenderId, BATTLEMON_TYPE_2, NULL);
    moveStatus = 0;
    damage = fn_803BED40(battleSys, battleCtx, move, type, attackerId, defenderId, damage, &moveStatus);
    if (moveStatus & MOVE_STATUS_INEFFECTIVE) {
        return 0;
    }
    return damage;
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

// TODO Lists the moves of the other members of the party that can be called, and returns how many.
int fn_801C2B04(Unk8048DFA8 *trainer, u16 *moves, u16 count, Unk8048DFB8 *battler) {
    Unk8017CE00 *battlerMember = Unk8048DFB8_Get004(battler);
    u8 i;
    Unk8017DB9C *mon;
    int moveCount;
    for (u16 j = 0; j < count; j++) {
        moves[j] = MOVE_NONE;
    }
    moveCount = 0;
    for (i = 0; i < MAX_PARTY_SIZE; i++) {
        Unk8017CE00 *member = fn_801C0E98(trainer, Unk8048DFA8_GetMon(trainer, i));
        if (member == NULL || battlerMember == member) {
            continue;
        }
        mon = fn_801C3AA4(member);
        for (u16 j = 0; j < LEARNED_MOVES_MAX; j++) {
            if (!fn_801C5B50(mon, j)) {
                continue;
            }
            u16 move = Unk8017DB9C_GetMove(mon, j);
            if (!fn_801C2D3C(move) && Move_CanBeMetronomed(move) && move != MOVE_NONE && move != UNK_8019BEC4_NO_MOVE &&
                moveCount < count) {
                moves[moveCount] = move;
                moveCount++;
            }
        }
    }
    return moveCount;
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
u32 fn_801C2D80(u32 move) {
    if (move == MOVE_STRUGGLE || move == MOVE_SKETCH || move == UNK_801C2D80_INVALID_MOVE || move == 0 ||
        move == UNK_8019BEC4_NO_MOVE) {
        return TRUE;
    }
    return FALSE;
}

// TODO Whether Encore fails on a move.
u32 fn_801C2DB8(u32 move) {
    if (move == MOVE_STRUGGLE || move == MOVE_ENCORE || move == MOVE_MIRROR_MOVE || move == UNK_801C2D80_INVALID_MOVE) {
        return TRUE;
    }
    return FALSE;
}

BOOL fn_801C2DE8(u16 item) {
    if (lbl_8063CE34.itemData.fn_803900EC(item) == 0) {
        return FALSE;
    }
    return item < NUM_ITEMS;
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

// TODO Clears a member of a party.
void fn_801C2FDC(Unk8017CE00 *member) {
    u8 i;
    if (member != NULL) {
        Unk8017CE00_Set000(member, NULL);
        fn_801C562C(Unk8017CE00_Get004(member));
        Unk8017CE00_Set070(member, 0xff);
        for (i = 0; i < ARRAY_LENGTH(member->_074); i++) {
            if (member != NULL) {
                member->_074[i][0] = 0;
            }
            if (member != NULL) {
                member->_074[i][1] = 0;
            }
        }
    }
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

// TODO Clears a battler.
// TODO Does not match yet: _7FA is an array of s16
void fn_801C32EC(Unk8048DFB8 *battler) {
    u8 i;
    if (battler != NULL) {
        Unk8048DFB8_Set004(battler, NULL);
        Unk8048DFB8_Set008(battler, NULL);
        fn_801C2FDC(Unk8048DFB8_Get00C(battler));
        Unk8048DFB8_SetVolatileStatus(battler, 0);
        Unk8048DFB8_SetAttackStage(battler, 0);
        Unk8048DFB8_SetDefenseStage(battler, 0);
        Unk8048DFB8_SetSpAttackStage(battler, 0);
        Unk8048DFB8_SetSpDefenseStage(battler, 0);
        Unk8048DFB8_SetSpeedStage(battler, 0);
        Unk8048DFB8_SetAccuracyStage(battler, 0);
        Unk8048DFB8_SetEvasionStage(battler, 0);
        if (battler != NULL) {
            battler->_7F8 = 2;
        }
        if (battler != NULL) {
            battler->_7E8 = 0;
        }
        for (i = 0; i < ARRAY_LENGTH(battler->_7FA); i++) {
            if (battler != NULL) {
                battler->_7FA[i] = -1;
            }
        }
        fn_801C64B0(Unk8048DFB8_Get7BC(battler));
        for (i = 0; i < 2; i++) {
            fn_801C2F5C(battler, i, TYPE_MYSTERY);
        }
        fn_801C2F30(battler, ABILITY_NONE);
        Unk8048DFB8_SetMoveSketched(battler, MOVE_NONE);
        Unk8048DFB8_SetMovePrev(battler, MOVE_NONE);
        Unk8048DFB8_Set854(battler, 0);
        if (battler != NULL) {
            battler->_856 = 0;
        }
        if (battler != NULL) {
            battler->_858 = 0;
        }
        if (battler != NULL) {
            battler->_85A = TYPE_MYSTERY;
        }
        if (battler != NULL) {
            battler->_85C = 0;
        }
        if (battler != NULL) {
            battler->_85E = 0;
        }
        Unk8048DFB8_SetMoveCopied(battler, MOVE_NONE);
        if (battler != NULL) {
            battler->_862 = 0;
        }
        if (battler != NULL) {
            battler->_84C = 0;
        }
        if (battler != NULL) {
            battler->_84D = 0;
        }
        if (battler != NULL) {
            battler->_84E = 0;
        }
        if (battler != NULL) {
            battler->_84C = 0;
        }
        Unk8048DFB8_Set864(battler, FALSE);
        if (battler != NULL) {
            battler->_868 = 0;
        }
        fn_801C3104(battler);
        fn_801C3218(battler);
        if (battler != NULL) {
            battler->_898 = 0;
        }
        if (battler != NULL) {
            battler->_899 = 0;
        }
        if (battler != NULL) {
            battler->_89A = -1;
        }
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
    if (Unk8048DFB8_GetVolatileStatus(battler) & VOLATILE_CONDITION_RECHARGING ||
        Unk8048DFB8_GetVolatileStatus(battler) & VOLATILE_CONDITION_MOVE_LOCKED) {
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

// TODO Makes a battler switch with a member, unless it already has something else to do.
void fn_801C3B64(Unk8048DFB8 *battler, Unk8017CE00 *member) {
    u8 partySlot = MAX_PARTY_SIZE;
    u8 battlerId;
    BattleSystem *battleSys = fn_803AC828();
    u8 i;
    u32 battleType = BattleSystem_GetBattleType(battleSys);
    if (battler == NULL || member == NULL) {
        partySlot = 0xff;
    } else {
        for (i = 0; i < 4; i++) {
            if (lbl_8048DFB8[i] == battler) {
                battlerId = i;
                break;
            }
        }
        for (i = 0; i < MAX_PARTY_SIZE; i++) {
            if (Unk8048DFA8_GetMember(lbl_8048DFA8[fn_803C92C8(battleType, battlerId)], i) == member) {
                partySlot = i;
            }
        }
    }
    if (fn_803C93C4(battleSys, battlerId, 0) == 0xff) {
        fn_803C9378(battleSys, battlerId, 0, 3);
    }
    if (fn_803C93C4(battleSys, battlerId, 0) == 3 && fn_803C93C4(battleSys, battlerId, 2) == 0xff) {
        fn_803C9378(battleSys, battlerId, 2, fn_803C91C0(battlerId, partySlot));
    }
}

// TODO Makes a battler use a move, unless it already has something else to do.
void fn_801C3CF8(Unk8048DFB8 *attacker, Unk8048DFB8 *defender, s8 moveSlot) {
    u8 attackerId;
    u8 defenderId;
    BattleSystem *battleSys = fn_803AC828();
    u8 i;
    for (i = 0; i < 4; i++) {
        if (lbl_8048DFB8[i] == attacker) {
            attackerId = i;
            break;
        }
    }
    for (i = 0; i < 4; i++) {
        if (lbl_8048DFB8[i] == defender) {
            defenderId = i;
            break;
        }
    }
    if (fn_803C93C4(battleSys, attackerId, 0) == 0xff) {
        fn_803C9378(battleSys, attackerId, 0, 1);
    }
    if (fn_803C93C4(battleSys, attackerId, 0) == 1) {
        if (fn_803C93C4(battleSys, attackerId, 1) == 0xff) {
            fn_803C9378(battleSys, attackerId, 1, defenderId);
        }
        if (fn_803C93C4(battleSys, attackerId, 2) == 0xff) {
            fn_803C9378(battleSys, attackerId, 2, moveSlot);
        }
    }
}

// TODO Whether a battler is about to use a move, on a given target if there is one.
u32 fn_801C3E94(Unk8048DFB8 *battler, s32 move, Unk8048DFB8 *target) {
    u8 battlerId = fn_8017E954(battler);
    u8 targetId = target != NULL ? fn_8017E954(target) : (u8)0xff;
    u8 moveSlot;
    u8 chosenTargetId;
    if (fn_803C93C4(fn_803AC828(), battlerId, 0) != 1) {
        return FALSE;
    }
    moveSlot = fn_803C93C4(fn_803AC828(), battlerId, 2);
    if (move != BattleMon_Get(BattleSystem_GetBattleContext(fn_803AC828()),
                              battlerId,
                              (BattleMonParam)(BATTLEMON_MOVE_1 + moveSlot),
                              NULL)) {
        return FALSE;
    }
    chosenTargetId = fn_803C93C4(fn_803AC828(), battlerId, 1);
    if (fn_801C6728(move) == BATTLE_EFFECT_BOOST_ALLY_POWER_BY_50_PERCENT) {
        Unk8048DFB8 *partner = (Unk8048DFB8 *)fn_801C0AAC(UNK_801C0AAC_PARTNER_BATTLER, battler);
        if (partner == NULL) {
            return FALSE;
        }
        if (battlerId == fn_8017E954(partner)) {
            targetId = 0xff;
        }
    }
    if (targetId != chosenTargetId && targetId != 0xff) {
        return FALSE;
    }
    return TRUE;
}

// TODO Whether a battler is a member of a party.
u32 fn_801C3FD4(Unk8017CE00 *member, Unk8048DFB8 *battler) {
    if (Unk8048DFB8_Get004(battler) == member) {
        return TRUE;
    }
    return FALSE;
}

// TODO Returns the speed of a battler under a weather; arg1 and arg3 are not read.
u32 fn_801C4000(Unk8048DFB8 *battler, u32 arg1, u8 weather, u8 arg3) {
    Unk8017DB9C *mon = fn_801C3AC8(battler);
    u16 ability;
    u16 holdEffect;
    u8 stage;
    u32 speed;
    if (mon == NULL) {
        return 0;
    }
    ability = fn_801C2E3C(battler);
    holdEffect = fn_801C4278(battler);
    fn_801C4290(battler);
    stage = Unk8048DFB8_GetStage(battler, 4);
    speed = Unk8017DB9C_GetSpeed(mon);
    if (ability == ABILITY_SWIFT_SWIM && weather == BATTLE_WEATHER_RAINING) {
        speed *= 2;
    } else if (ability == ABILITY_CHLOROPHYLL && weather == BATTLE_WEATHER_SUNNY) {
        speed *= 2;
    }
    speed = ApplyStatStage(stage, speed);
    if (holdEffect == HOLD_EFFECT_EVS_UP_SPEED_DOWN) {
        speed /= 2;
    }
    if (Unk8048DFB8_GetStatus(battler) & MON_CONDITION_PARALYSIS) {
        speed /= 4;
    }
    return speed;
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

// TODO Only returns its first argument, which its callers compare to TRUE: the test never succeeds.
u32 fn_801C45C8(Unk8017CE00 *member, u32 arg1) {
    return (u32)member;
}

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

// TODO Why a battler cannot use a move, or 0 if it can; arg3 gets the move its Choice item holds it to.
u8 fn_801C4858(Unk8048DFB8 *battler, u16 moveSlot, u32 arg2, u16 *arg3) {
    Unk8017DB9C *mon;
    u16 move;
    u8 pp;
    u16 power;
    u16 holdEffect;
    u16 movePrev;
    u16 disabledMove;
    u8 reason = 0;
    u16 encoredMove;
    if (battler == NULL) {
        return 6;
    }
    mon = fn_801C3AC8(battler);
    move = Unk8017DB9C_GetMove(mon, moveSlot);
    power = fn_801C66F4(move);
    pp = Unk8017DB9C_GetPp(mon, moveSlot);
    holdEffect = fn_801C4278(battler);
    movePrev = Unk8048DFB8_GetMovePrev(battler);
    disabledMove = fn_801AC4E8(battler);
    if (disabledMove != MOVE_NONE && disabledMove == move && disabledMove != UNK_8019BEC4_NO_MOVE) {
        reason = 1;
    }
    if (fn_8017EBB0(battler) & VOLATILE_CONDITION_TORMENT && move == movePrev && move != MOVE_STRUGGLE) {
        reason = 2;
    }
    if (fn_801B8C44(battler) != 0 && power == 0) {
        reason = 3;
    }
    if (fn_801C0228(NULL, battler, move) == TRUE) {
        reason = 4;
    }
    if (Move_FailsInHighGravity(fn_803AC828(),
                                BattleSystem_GetBattleContext(fn_803AC828()),
                                fn_8017E954(battler),
                                move)) {
        reason = 9;
    }
    if (Move_HealBlocked(fn_803AC828(), BattleSystem_GetBattleContext(fn_803AC828()), fn_8017E954(battler), move)) {
        reason = 8;
    }
    encoredMove = fn_801AC4CC(battler);
    if (encoredMove != MOVE_NONE && encoredMove == move && encoredMove != UNK_8019BEC4_NO_MOVE) {
        reason = 7;
    }
    if (holdEffect == HOLD_EFFECT_CHOICE_ATK || holdEffect == HOLD_EFFECT_CHOICE_SPEED ||
        holdEffect == HOLD_EFFECT_CHOICE_SPATK) {
        u16 choiceLockedMove = Unk8048DFB8_GetChoiceLockedMove(battler);
        if (choiceLockedMove != MOVE_NONE && choiceLockedMove != UNK_8019BEC4_NO_MOVE && choiceLockedMove != 0xffff &&
            choiceLockedMove != move) {
            reason = 5;
        }
        if (arg3 != NULL) {
            *arg3 = choiceLockedMove;
        }
    }
    if (!fn_801C5B50(mon, moveSlot) || pp == 0) {
        reason = 6;
    }
    return reason;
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

// TODO Whether a battler has no move left but Struggle.
u32 fn_801C4C70(Unk8048DFB8 *battler) {
    if ((u8)fn_801C4B2C(battler, NULL) == 0) {
        return TRUE;
    }
    if (fn_801AC4CC(battler) != MOVE_NONE &&
        fn_801C4858(battler, Unk8048DFB8_GetEncoredMoveSlot(battler), 0, NULL) != 0) {
        return TRUE;
    }
    return FALSE;
}

// TODO Whether a battler has no choice of move: 1 it can only use Struggle, 2 it is held by Encore. With arg1 set,
// makes it use that move.
u8 fn_801C4D0C(Unk8048DFB8 *battler, BOOL arg1) {
    u16 moveSlot;
    Unk8017DB9C *mon;
    u32 battleType = Unk8063F24C_GetBattleType(lbl_8063F24C);
    if (battler == NULL) {
        return 0;
    }
    if (!fn_801C38C0(battler)) {
        return 0;
    }
    mon = fn_801C3AC8(battler);
    if (fn_801C4C70(battler) == TRUE) {
        if (arg1) {
            fn_801C3CF8(battler, fn_801C2120(battler, MOVE_STRUGGLE, battleType, NULL, 1, 1, -1), -1);
        }
        return 1;
    }
    if (fn_801AC4CC(battler) != MOVE_NONE) {
        moveSlot = Unk8048DFB8_GetEncoredMoveSlot(battler);
        u16 move = Unk8017DB9C_GetMove(mon, moveSlot);
        fn_801C6678(move);
        if (arg1) {
            fn_801C3CF8(battler, fn_801C2120(battler, move, battleType, NULL, 1, 1, -1), moveSlot);
        }
        return 2;
    }
    return 0;
}

// TODO Copies the data of a Pokemon.
void fn_801C4E9C(Unk8017DB9C *dest, const Unk8017DB9C *src) {
    if (dest != NULL && src != NULL) {
        *dest = *src;
    }
}

// TODO Copies a battler.
// TODO Does not match yet: the first field of Unk801C46C0 is a u32
void fn_801C5048(Unk8048DFB8 *dest, const Unk8048DFB8 *src) {
    if (dest != NULL && src != NULL) {
        *dest = *src;
    }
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

// TODO Clears a move of a Pokemon.
void fn_801C5508(Unk8017DB9C *mon, u16 moveSlot) {
    if (mon != NULL) {
        fn_8017D130(mon, moveSlot, MOVE_NONE);
        fn_8017D1B0(mon, moveSlot, 0);
        fn_8017D1F0(mon, moveSlot, 0);
    }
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

// TODO Clears the data of a Pokemon.
// TODO Does not match yet: the bit after isEgg is a field of its own
void fn_801C562C(Unk8017DB9C *mon) {
    if (mon != NULL) {
        mon->_60 = 0;
        Unk8017DB9C_SetSpecies(mon, SPECIES_NONE);
        Unk8017DB9C_SetPersonality(mon, 0);
        Unk8017DB9C_SetExp(mon, 0);
        Unk8017DB9C_SetLevel(mon, 0);
        fn_801C5608(mon);
        fn_801C55A0(mon, LEARNED_MOVES_MAX);
        fn_801C5EC0(mon, 0, FALSE);
        Unk8017DB9C_SetCurHP(mon, 0);
        Unk8017DB9C_SetHpStat(mon, 0);
        Unk8017DB9C_SetAttackStat(mon, 0);
        Unk8017DB9C_SetDefenseStat(mon, 0);
        Unk8017DB9C_SetSpAttackStat(mon, 0);
        Unk8017DB9C_SetSpDefenseStat(mon, 0);
        Unk8017DB9C_SetSpeedStat(mon, 0);
        Unk8017DB9C_SetHpEV(mon, 0);
        Unk8017DB9C_SetAttackEV(mon, 0);
        Unk8017DB9C_SetDefenseEV(mon, 0);
        Unk8017DB9C_SetSpAttackEV(mon, 0);
        Unk8017DB9C_SetSpDefenseEV(mon, 0);
        Unk8017DB9C_SetSpeedEV(mon, 0);
        Unk8017DB9C_SetHpIV(mon, 0);
        Unk8017DB9C_SetAttackIV(mon, 0);
        Unk8017DB9C_SetDefenseIV(mon, 0);
        Unk8017DB9C_SetSpAttackIV(mon, 0);
        Unk8017DB9C_SetSpDefenseIV(mon, 0);
        Unk8017DB9C_SetSpeedIV(mon, 0);
        Unk8017DB9C_SetFriendship(mon, 0);
        if (mon != NULL) {
            mon->_16_6 = 0;
        }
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
s8 fn_801C5BFC(Unk8017DB9C *mon, u32 move) {
    s8 i;
    if (mon == NULL) {
        return -1;
    }
    for (i = 0; i < LEARNED_MOVES_MAX; i++) {
        if (fn_801C5B50(mon, i) && move == Unk8017DB9C_GetMove(mon, i)) {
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
    // 412 stands for an egg in the numbering of the GBA games; in this one it is a species like the others.
    if (fn_8017EB80(mon) == SPECIES_BURMY) {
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

u8 fn_801C5E08(Unk8017DB9C *mon, u32 personality) {
    u8 ratio = lbl_8063CE34.speciesData.fn_80391C4C(fn_8017EB80(mon));
    s8 gender = fn_801C5D88(mon);
    if (gender < 0) {
        gender = (u32)ratio > (u8)personality;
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
    if (Unk8017DB9C_GetCurHP(mon) <= Unk8017DB9C_GetMaxHP(mon) / divisor) {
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
    return Unk8017DB9C_GetCurHP(mon) / divisor;
}

// TODO Returns the HP of a Pokemon in percent of its maximum HP.
int fn_801C6188(Unk8017DB9C *mon) {
    if (mon == NULL) {
        return 0;
    }
    return Unk8017DB9C_GetCurHP(mon) * 100 / Unk8017DB9C_GetMaxHP(mon);
}

u32 fn_801C61E8(Unk8017DB9C *mon, u32 statusMask) {
    return (statusMask & Unk8017DB9C_GetStatus(mon)) != 0;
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

// TODO Works out the power and the type of the Hidden Power of a Pokemon.
void fn_801C6270(Unk8017DB9C *mon, u16 *power, u8 *type) {
    u8 hp = Unk8017DB9C_GetHPIv(mon);
    u8 attack = Unk8017DB9C_GetAttackIv(mon);
    u8 defense = Unk8017DB9C_GetDefenseIv(mon);
    u8 spAttack = Unk8017DB9C_GetSpAttackIv(mon);
    u8 spDefense = Unk8017DB9C_GetSpDefenseIv(mon);
    u8 speed = Unk8017DB9C_GetSpeedIv(mon);
    s32 powerBits = ((hp & 2) >> 1) | (attack & 2) | ((defense & 2) << 1) | ((speed & 2) << 2) | ((spAttack & 2) << 3) |
                    ((spDefense & 2) << 4);
    s32 typeBits = (hp & 1) | ((attack & 1) << 1) | ((defense & 1) << 2) | ((speed & 1) << 3) | ((spAttack & 1) << 4) |
                   ((spDefense & 1) << 5);
    u16 hiddenPower = powerBits * 40 / 63 + 30;
    u8 hiddenType = typeBits * 15 / 63 + 1;
    if (hiddenType >= TYPE_MYSTERY) {
        hiddenType++;
    }
    if (power != NULL) {
        *power = hiddenPower;
    }
    if (type != NULL) {
        *type = hiddenType;
    }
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
u32 fn_801C65B4(u32 move, u32 arg1) {
    u32 i;
    if (move == 0 && move == UNK_8019BEC4_NO_MOVE && move == UNK_8019BEC4_NO_MOVE) {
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
