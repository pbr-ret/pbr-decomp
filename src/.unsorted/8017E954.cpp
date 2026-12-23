#include ".unsorted/8017E954.hpp"

#include ".unsorted/80185AE0.hpp"
#include ".unsorted/8018777C.hpp"
#include ".unsorted/8019BEC4.hpp"
#include ".unsorted/8038F1CC.hpp"
#include "ds/battle/battle_lib.hpp"
#include "ds/battle/battle_system.hpp"
#include "ds/constants/abilities.hpp"
#include "ds/constants/moves.hpp"
#include "ds/constants/types.hpp"

#include "common.hpp"

// size: 0x14
struct Unk801813C8 {
    /* 0x00 */ u32 ability;
    /* 0x04 */ Unk8048DFB8 *battler;
    /* 0x08 */ int relation;
    /* 0x0C */ Unk8048DFB8 *reference;
    /* 0x10 */ Unk8048DFA8 *trainer;
};

// size: 0x8
struct Unk80421000 {
    /* 0x0 */ int _0;
    /* 0x4 */ u16 _4;
};

extern Unk8063F248 *lbl_8063F248;
extern Unk8063F24C *lbl_8063F24C;
extern Unk8048DFA8 *lbl_8048DFA8[4];
extern Unk8048DFB8 *lbl_8048DFB8[4];
extern Unk80182A74 lbl_8048DFE0[64];
extern u8 lbl_8063F266;

extern Unk80421000 lbl_80421000[56];
extern u16 lbl_80641688;
extern u16 lbl_8064168A;
extern u16 lbl_8064168C;
extern u16 lbl_8064168E;

// TODO Move to the headers of 8017CC8C and 8017E3F4 once these units have C++ linkage
extern "C" {
Unk8017CE00 *fn_8017CE00(Unk8048DFA8 *arg0, u8 partySlot);
u32 fn_8017D100(Unk8063F24C *arg0);
Unk8017DB9C *fn_8017D118(Unk8017CE00 *arg0);
Unk8017D170 *fn_8017D170(Unk8017DB9C *arg0, u16 moveSlot);
Unk8017E398 *fn_8017E398(Unk8017DB9C *arg0);
u16 fn_8017E900(void);
}

#pragma push
#pragma optimize_for_size on // The unit is built for size without inlining, unlike the default flags
#pragma dont_inline on       // see above

// TODO Returns the index of a battler.
u8 fn_8017E954(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    u8 i;
    for (i = 0; i < 4; i++) {
        if (lbl_8048DFB8[i] == battler) {
            return i;
        }
    }
    return 0;
}

// TODO Returns the index of a trainer.
u8 fn_8017E9A0(Unk8048DFA8 *trainer) {
    u8 i;
    for (i = 0; i < 4; i++) {
        if (lbl_8048DFA8[i] == trainer) {
            return i;
        }
    }
    return 0;
}

// TODO Returns the slot of a member in its party.
u8 fn_8017E9DC(Unk8017CE00 *member) {
    u8 j, i;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 6; j++) {
            if (fn_8017CE00(lbl_8048DFA8[i], j) == member) {
                return j;
            }
        }
    }
    return 0;
}

// TODO Returns the index of the partner of a battler.
int fn_8017EA58(int battler) {
    return battler ^ 2;
}

// TODO Returns the index of the trainer that has a member, looked for by address, then by species or personality.
u8 fn_8017EA60(Unk8017CE00 *member) {
    u8 i, j;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 6; j++) {
            if (fn_8017CE00(lbl_8048DFA8[i], j) == member) {
                return i;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 6; j++) {
            Unk8017DB9C *mon = fn_8017D118(fn_8017CE00(lbl_8048DFA8[i], j));
            if (fn_8017EB68(mon) == fn_8017EB68(fn_8017D118(member)) ||
                fn_8017EB80(mon) == fn_8017EB80(fn_8017D118(member))) {
                return i;
            }
        }
    }
    return 0;
}

// TODO Returns the conditions of a side.
u32 fn_8017EB98(Unk8017CDD8 *side) {
    if (side == NULL) {
        return 0;
    }
    return side->sideConditionsMask;
}

// TODO Returns the status of a battler.
u32 fn_8017EBC8(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    Unk8017DB9C *mon = fn_8017D118(battler == NULL ? NULL : battler->_008);
    if (mon == NULL) {
        return 0;
    }
    return mon->status;
}

// TODO Called by the player battle controller before the pre-move checks; nothing here uses battlerActions.
void fn_8017EC1C(BattleSystem *battleSys, u32 *battlerActions) {
    BattleSystem_GetBattleContext(battleSys);
    BattleSystem_GetBattleType(battleSys);
}

void fn_8017EC50(u16 *arg0) {
    for (u16 i = 0; i < 0x51; i++) {
        arg0[i] = 0;
    }
}

// TODO Give this one the types of 8017CC8C.hpp, then drop these prototypes: they are for void pointers
extern "C" {
void fn_8017EF38(void *p);
void fn_8017F074(void *p);
void **fn_80181BE4(void *t, void **arr, u16 *cnt);
u32 fn_80181B88(void *p);
void fn_80181DF4(void *p, u32 a);
void fn_80183720(void *p, void **list, u8 n);
void fn_801861E0(void *p, void *e, void *q);
void fn_801862C4(void *p, void **list, u8 m, void *q);
void fn_80187348(void *p, void *q);
void fn_8019BE08(void *p, void *e, void *q);
void fn_8019C6E8(void *p, void *e, void *q);
void fn_801BF868(void *a, void **list, u32 n, u32 b);
u8 fn_801BFFB4(void *a, void *e, u32 b);
u16 fn_801C03A0(void *a, void *p, void **buf, u32 b, u32 c);
void *fn_801C0F7C(void *p, u8 i);
void *fn_801C12B0(void *p, u8 i);
void fn_801C39A8(void *e, u32 a);
u8 fn_801C4D0C(void *e, u32 a);

void fn_8017EC74(void *p, void *q) {
    u16 cnt;
    void *list[8];
    int n;
    u8 m;
    u8 i;
    void *e;
    fn_8017EF38(p);
    fn_8017F074(p);
    n = fn_801C20F0();
    for (i = 0; i < n; i++) {
        e = fn_801C0F7C(p, i);
        if (e != 0) {
            fn_801C39A8(e, 0);
        }
    }
    fn_80187348(p, q);
    cnt = fn_801C03A0(lbl_8063F248, p, list, 1, 1);
    fn_80183720(p, fn_80181BE4(p, list, &cnt), cnt);
    for (i = 0; i < n; i++) {
        e = fn_801C12B0(p, i);
        if (e != 0) {
            fn_801861E0(p, e, q);
        }
    }
    fn_80181DF4(p, 0);
    if (fn_80181B88(p) == 1) {
        for (i = 0; i < n; i++) {
            e = fn_801C12B0(p, i);
            if (e != 0 && fn_801BFFB4(lbl_8063F248, e, 0) == 0) {
                fn_8019BE08(p, e, q);
            }
        }
    }
    for (i = 0; i < 8; i++) {
        list[i] = 0;
    }
    m = 0;
    for (i = 0; i < n; i++) {
        e = fn_801C12B0(p, i);
        if (e != 0) {
            list[m++] = e;
        }
    }
    if (m != 0) {
        fn_801862C4(p, list, m, q);
    }
    for (i = 0; i < 8; i++) {
        list[i] = 0;
    }
    m = 0;
    for (i = 0; i < n; i++) {
        e = fn_801C12B0(p, i);
        if (e != 0 && fn_801C4D0C(e, 1) == 0) {
            list[m++] = e;
        }
    }
    if (m != 0) {
        fn_801BF868(lbl_8063F248, list, 8, 0);
        for (i = 0; i < m; i++) {
            if (list[i] != 0) {
                fn_8019C6E8(p, list[i], q);
            }
        }
    }
}
}

// TODO Notes in the records of the battle what the trainer can guess of the battlers of the other side: ability and
// moves.
// TODO Does not match yet: register allocation
void fn_8017EF38(Unk8048DFA8 *trainer) {
    Unk8048DFB8 *battlers[8];
    u16 battlerCount;
    u8 trainerId;
    u16 species;
    u8 recordSlot;
    Unk803C940C *record;
    u8 partySlot;
    u16 move;
    u16 i;
    Unk8048DFB8 *battler;
    u32 j;
    battlerCount = fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    for (i = 0; i < battlerCount; i++) {
        battler = battlers[i];
        if (battler == NULL) {
            continue;
        }
        fn_801829A0(battler, trainer);
        trainerId = fn_8017E9A0((Unk8048DFA8 *)fn_801C0AAC(UNK_801C0AAC_OWN_TRAINER, battler));
        partySlot = fn_8017E9DC(fn_8017F05C(battler));
        recordSlot = fn_803C91C0(trainerId, partySlot);
        record = fn_803C940C(fn_803AC828(), 0, trainerId, recordSlot);
        species = fn_8017EB80(fn_801C3AC8(battler));
        for (j = 0; j < 28; j++) {
            move = lbl_8063CE34._74.fn_80399524(species, (u16)j);
            record->_0C[(u8)j] = move;
            if (move != MOVE_NONE) {
                record->_03 = battlerCount;
            }
        }
    }
}

// TODO Works out the damage each move of the battlers of the other side does to each member of the party.
// TODO Does not match yet: register allocation
void fn_8017F074(Unk8048DFA8 *trainer) {
    Unk8048DFB8 *battlers[8];
    u16 moves[28];
    Unk8017CE00 *members[24];
    u16 battlerCount;
    Unk8048DFB8 *battler;
    Unk8017CE00 *member;
    u16 i;
    u16 j;
    u16 k;
    int score;
    u16 maxHP;
    u16 move;
    u16 memberCount;
    u16 moveCount;
    u16 index;
    battlerCount = fn_801C03A0(lbl_8063F248, trainer, battlers, FALSE, TRUE);
    memberCount = fn_801C05F0(lbl_8063F248, trainer, members, TRUE, TRUE);
    for (i = 0; i < memberCount; i++) {
        member = members[i];
        if (member == NULL) {
            continue;
        }
        for (j = 0; j < battlerCount; j++) {
            battler = battlers[j];
            if (battler == NULL) {
                continue;
            }
            moveCount = fn_801810F4(trainer, battler, moves, NULL, FALSE);
            maxHP = fn_801C43B8(battler, 1);
            for (k = 0; k < moveCount; k++) {
                score = 0;
                move = moves[k];
                if (move == MOVE_NONE || move == UNK_8019BEC4_NO_MOVE) {
                    continue;
                }
                if (fn_8017F464(trainer, move, battler) == TYPE_MYSTERY) {
                    continue;
                }
                if (fn_801C65B4(move, 1) == TRUE) {
                    score = fn_8019C4E8(trainer, battler, move, member, 0);
                }
                index = j + k;
                fn_8017F224(member, index, 0, score * 100 / maxHP);
                fn_8017F224(member, index, 1, move);
            }
        }
    }
}

// TODO Stores the damage a move does to a member (arg2 is 0), or the move (1).
void fn_8017F224(Unk8017CE00 *member, u16 arg1, u16 arg2, u32 arg3) {
    if (member == NULL) {
        return;
    }
    member->_074[arg1][arg2] = arg3;
}

// TODO Adds to a score and keeps the result from -200 to 200.
// TODO Does not match yet: the shape of the end
s32 fn_8017F244(s32 score, s32 delta) {
    if (delta > 0) {
        score += delta;
        if (score > 200) {
            score = 200;
        }
        return score;
    } else if (delta < 0) {
        int newScore = score + delta;
        if (newScore < -200) {
            return -200;
        }
        return newScore;
    }
    return score;
}

// TODO Adds to a score a change of up to delta, by how far percent is from 50.
s32 fn_8017F280(s32 score, s32 percent, s32 delta) {
    s16 value = (percent * 100) / 100;
    s16 change = ((value - 50) * delta) / 50;
    return fn_8017F244(score, change);
}

s32 fn_8017F2A8(s32 score, u32 arg1, u32 arg2) {
    return fn_8017F244(score, lbl_8063CE34._08.fn_8038F86C(arg2));
}

s32 fn_8017F2F0(s32 score, s32 percent, u32 arg2, u32 arg3) {
    return fn_8017F280(score, percent, lbl_8063CE34._08.fn_8038F86C(arg3));
}

// TODO Returns the index of the highest score, or -1. With arg2 set, ties are settled at random.
int fn_8017F348(s32 *scores, u16 count, u32 arg2) {
    u32 bestIndexes[16];
    u16 i;
    int bestScore = -200;
    u16 bestCount = 0;
    u16 choice;
    for (i = 0; i < 16; i++) {
        bestIndexes[i] = -1;
    }
    for (i = 0; i < count; i++) {
        if (bestScore < scores[i]) {
            bestScore = scores[i];
        }
    }
    for (i = 0; i < count; i++) {
        if (bestScore <= scores[i]) {
            bestIndexes[bestCount++] = i;
        }
        if (bestCount >= 16) {
            break;
        }
    }
    if (bestCount == 0) {
        return -1;
    }
    if (bestCount == 1) {
        choice = 0;
    } else if (arg2 == TRUE) {
        choice = fn_8017E900() % bestCount;
    } else {
        choice = 0;
    }
    return bestIndexes[choice];
}

// TODO Returns the type a move has when a battler uses it.
u8 fn_8017F464(Unk8048DFA8 *trainer, u32 move, Unk8048DFB8 *battler) {
    u8 weather = fn_80181718(trainer, NULL, 1);
    u16 item = fn_801C4260(battler);
    u8 type = lbl_8063CE34.itemData.fn_8038FEB0(item);
    if (fn_801C1754() == TRUE) {
        if (fn_80180618(trainer, battler, ABILITY_NORMALIZE) == TRUE) {
            return TYPE_NORMAL;
        }
        if (move == MOVE_STRUGGLE || move == MOVE_FUTURE_SIGHT || move == MOVE_DOOM_DESIRE) {
            return TYPE_MYSTERY;
        }
        if (move == MOVE_HIDDEN_POWER) {
            u8 hiddenPower[8];
            fn_801C6270(fn_801C3AC8(battler), NULL, hiddenPower);
            return hiddenPower[0];
        }
        if (move == MOVE_WEATHER_BALL) {
            int weatherBallType;
            if (weather == BATTLE_WEATHER_RAINING) {
                weatherBallType = TYPE_WATER;
            } else if (weather == BATTLE_WEATHER_SANDSTORM) {
                weatherBallType = TYPE_ROCK;
            } else if (weather == BATTLE_WEATHER_SUNNY) {
                weatherBallType = TYPE_FIRE;
            } else if (weather == BATTLE_WEATHER_HAILING) {
                weatherBallType = TYPE_ICE;
            } else {
                weatherBallType = TYPE_NORMAL;
            }
            return weatherBallType;
        }
        if (move == MOVE_NATURAL_GIFT) {
            if (type > TYPE_DARK) {
                return TYPE_MYSTERY;
            }
            return type;
        }
        return fn_801C6664(move);
    }
    return TYPE_MYSTERY;
}

// TODO Returns the accuracy of a move.
u8 fn_8017F5C0(Unk8048DFA8 *trainer, u32 move) {
    return fn_801C673C(move);
}

// TODO Returns the power of a move when a battler uses it.
s16 fn_8017F5C8(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u32 move) {
    u16 item = fn_801C4260(battler);
    if (move == MOVE_NATURAL_GIFT) {
        return lbl_8063CE34.itemData.fn_8038FE7C(item);
    }
    return fn_801C66F4(move);
}

u8 fn_8017F624(Unk8048DFA8 *trainer, u32 move, u32 arg2) {
    return fn_801C6780(move, arg2);
}

u32 fn_8017F630(Unk8048DFA8 *trainer, u32 move, u32 arg2) {
    return fn_801C65B4(move, arg2);
}

// TODO Returns the accuracy of a move, 100 for those that cannot miss.
u8 fn_8017F63C(Unk8048DFA8 *trainer, u32 move) {
    if (fn_801C2418(move) == TRUE) {
        return 100;
    }
    if (fn_801C2474(move) == TRUE) {
        return 100;
    }
    return fn_801C66E0(move);
}

// TODO Whether a move is accurate enough for the trainer.
int fn_8017F69C(Unk8048DFA8 *trainer, u32 move) {
    u8 accuracy = fn_8017F63C(trainer, move);
    u8 minAccuracy = fn_801C1A40();
    return accuracy >= minAccuracy;
}

// TODO Returns the range of a move.
int fn_8017F6E0(Unk8048DFA8 *trainer, u32 move) {
    return fn_801C66AC(move);
}

// TODO Returns the PP of a move.
u8 fn_8017F6E8(Unk8048DFA8 *trainer, u32 move) {
    return fn_801C6650(move);
}

u8 fn_8017F6F0(Unk8048DFA8 *trainer, u32 move) {
    if (fn_801C1874() == 1) {
        return lbl_8063CE34._58.fn_8039763C(move);
    }
    return 0;
}

// TODO Returns the friendship of a member.
u16 fn_8017F740(Unk8048DFA8 *trainer, Unk8017CE00 *member) {
    Unk8017DB9C *mon = fn_801C3AA4(member);
    if (mon == NULL) {
        return 0;
    }
    return mon->friendship;
}

u16 fn_8017F778(Unk8048DFA8 *trainer, Unk8017CE00 *member) {
    fn_8017D100(lbl_8063F24C);
    return fn_801C4184(member);
}

// TODO Returns the move in a slot of a Pokemon.
u16 fn_8017F7B0(Unk8017DB9C *mon, u16 moveSlot) {
    if (mon == NULL) {
        return 0;
    }
    Unk8017D170 *slot = fn_8017D170(mon, moveSlot);
    if (slot == NULL) {
        return 0;
    }
    return slot->move;
}

// TODO Returns the PP left in a slot of a Pokemon.
u8 fn_8017F7F4(Unk8017DB9C *mon, u16 moveSlot) {
    if (mon == NULL) {
        return 0;
    }
    Unk8017D170 *slot = fn_8017D170(mon, moveSlot);
    if (slot == NULL) {
        return 0;
    }
    return slot->pp;
}

// TODO Whether a move of a member has few PP left.
u32 fn_8017F838(Unk8048DFA8 *trainer, Unk8017CE00 *member, u16 moveSlot) {
    fn_8017D100(lbl_8063F24C);
    fn_801C3AA4(member);
    u8 pp = fn_8017F7F4(fn_801C3AA4(member), moveSlot);
    fn_8017D100(lbl_8063F24C);
    fn_801C3AA4(member);
    u8 maxPP = fn_801C5AC0(fn_801C3AA4(member), moveSlot);
    u8 lowPPPercent = fn_801C1AAC();
    return (pp * 100) / maxPP <= lowPPPercent;
}

// TODO Returns one of the types of a member, as the trainer knows it.
// TODO Does not match yet: register allocation
u16 fn_8017F8DC(Unk8048DFA8 *trainer, Unk8017CE00 *member, u32 typeIdx) {
    u32 battleType = fn_8017D100(lbl_8063F24C);
    u16 species = fn_8017EB80(fn_801C3AA4(member));
    if (fn_801C1754() == 1) {
        if (fn_801C133C(trainer, member, battleType) == 0) {
            if (typeIdx == 0) {
                return lbl_8063CE34.speciesData.fn_803919C4(species);
            }
            if (typeIdx == 1) {
                return lbl_8063CE34.speciesData.fn_803919F8(species);
            }
        } else {
            if (typeIdx == 0) {
                return lbl_8063CE34.speciesData.fn_803919C4(species);
            }
            if (typeIdx == 1) {
                return lbl_8063CE34.speciesData.fn_803919F8(species);
            }
        }
        return TYPE_MYSTERY;
    }
    return TYPE_MYSTERY;
}

// TODO Returns the ability of a member. For the other side it is the one the trainer noted, else the likeliest of the
// species.
u16 fn_8017F9F0(Unk8048DFA8 *trainer, Unk8017CE00 *member) {
    Unk8017DB9C *mon;
    u16 speciesAbility;
    u16 ability1;
    u16 ability2;
    fn_8017D100(lbl_8063F24C);
    mon = fn_801C3AA4(member);
    ability1 = lbl_8063CE34.speciesData.fn_80391D84(fn_8017EB80(fn_8017D118(member)));
    ability2 = lbl_8063CE34.speciesData.fn_80391DB8(fn_8017EB80(fn_8017D118(member)));
    if (fn_801C1778() == 1) {
        if (fn_801BF5D8(NULL, member) != trainer) {
            u16 ability = fn_801C1EB0(trainer, member);
            if (ability != 0) {
                return ability;
            }
            switch (lbl_8063CE34._74.fn_80399578(fn_8017EB80(fn_8017D118(member)))) {
                case 1:  speciesAbility = ability1; break;
                case 2:  speciesAbility = ability2; break;
                default: speciesAbility = 0; break;
            }
            return speciesAbility;
        }
        return fn_801C59C4(mon);
    }
    return 0;
}

// TODO Whether a member has an ability.
u32 fn_8017FB0C(Unk8048DFA8 *trainer, Unk8017CE00 *member, u32 ability) {
    if (ability == 0) {
        return 0;
    }
    return fn_8017F9F0(trainer, member) == ability;
}

// TODO Notes that the ability of a battler has been seen, from the message that shows it.
void fn_8017FB58(int arg0, u8 battlerId) {
    u16 ability;
    Unk8048DFA8 *trainer;
    Unk8048DFB8 *battler;
    u16 i;
    BattleContext *battleCtx;
    battleCtx = BattleSystem_GetBattleContext(fn_803AC828());
    if (battlerId <= 3) {
        battler = lbl_8048DFB8[battlerId];
        trainer = (Unk8048DFA8 *)fn_801C0AAC(UNK_801C0AAC_OWN_TRAINER, battler);
        for (i = 0; i < 56; i++) {
            if (arg0 == lbl_80421000[i]._0) {
                ability = lbl_80421000[i]._4;
                if (ability == BattleMon_Get(battleCtx, battlerId, BATTLEMON_ABILITY, NULL)) {
                    fn_801C2040(trainer, battler, ability);
                }
            }
        }
    }
}

// TODO Whether a member has a type.
u32 fn_8017FC1C(Unk8048DFA8 *trainer, Unk8017CE00 *member, u32 type) {
    if (type == fn_8017F8DC(trainer, member, 0) || type == fn_8017F8DC(trainer, member, 1)) {
        return 1;
    }
    return 0;
}

// TODO Lists the types of a member and returns their number.
u16 fn_8017FC90(Unk8048DFA8 *trainer, Unk8017CE00 *member, u16 *types) {
    u16 typeCount = 0;
    for (u8 i = 0; i < 2; i++) {
        u16 type = fn_8017F8DC(trainer, member, i);
        if (type != TYPE_MYSTERY) {
            types[typeCount++] = type;
        }
    }
    return typeCount;
}

// TODO Returns the effectiveness of a type against a member (enum TypeEffectiveness).
u16 fn_8017FD08(Unk8048DFA8 *trainer, Unk8017CE00 *member, u32 moveType, s32 power) {
    u16 types[2];
    if (moveType == TYPE_MYSTERY) {
        return TYPE_EFFECTIVENESS_NORMAL;
    }
    if (fn_8017FB0C(trainer, member, ABILITY_LEVITATE) == TRUE && moveType == TYPE_GROUND) {
        return TYPE_EFFECTIVENESS_NONE;
    }
    u16 typeCount = fn_8017FC90(trainer, member, types);
    if (typeCount == 0) {
        return TYPE_EFFECTIVENESS_NORMAL;
    }
    u32 effectiveness = fn_801C69A0(moveType, types, typeCount);
    if (fn_8017FB0C(trainer, member, ABILITY_WONDER_GUARD) == TRUE && effectiveness != TYPE_EFFECTIVENESS_SUPER &&
        power > 0) {
        return TYPE_EFFECTIVENESS_NONE;
    }
    return effectiveness;
}

int fn_8017FDD8(Unk8048DFA8 *trainer, Unk8017CE00 *member, u32 arg2) {
    u8 i;
    int sum;
    u16 previousType;
    previousType = TYPE_MYSTERY;
    sum = 0;
    for (i = 0; i < 2; i++) {
        u16 type = fn_8017F8DC(trainer, member, i);
        if (type != TYPE_MYSTERY) {
            if (previousType == type) {
                break;
            }
            previousType = type;
            sum += fn_801C6A48(type, 0, arg2);
        }
    }
    return sum;
}

// TODO Returns the HP of a member in percent.
u16 fn_8017FE6C(Unk8048DFA8 *trainer, Unk8017CE00 *member) {
    return fn_801C42E8(member);
}

u8 fn_8017FE74(Unk8048DFA8 *trainer, Unk8017CE00 *member) {
    return fn_801C42A8(member);
}

// TODO Returns the maximum HP of a member.
u16 fn_8017FE94(Unk8048DFA8 *trainer, Unk8017CE00 *member) {
    Unk8017DB9C *mon = fn_801C3AA4(member);
    if (mon == NULL) {
        return 0;
    }
    Unk8017E398 *stats = fn_8017E398(mon);
    if (stats == NULL) {
        return 0;
    }
    return stats->hp;
}

// TODO Whether a member has few HP left.
int fn_8017FEE0(Unk8048DFA8 *trainer, Unk8017CE00 *member) {
    u16 curHP = fn_8017FE7C(fn_801C3AA4(member));
    u16 maxHP = fn_8017FE94(trainer, member);
    u8 lowHPPercent = fn_801C1A88();
    return (curHP * 100) / maxHP <= lowHPPercent;
}

int fn_80180050(Unk8048DFA8 *trainer, Unk8048DFB8 *battler) {
    return fn_801C4470(battler);
}

// TODO Whether a member has no status.
// TODO Does not match yet: one branch at the end
int fn_80180058(Unk8048DFA8 *trainer, Unk8017CE00 *member) {
    Unk8017DB9C *mon = fn_801C3AA4(member);
    if (fn_801C1898() == 1) {
        if ((u8)fn_801800B8(mon) != 0) {
            return 0;
        } else {
            return 1;
        }
    }
    return 1;
}

// TODO Returns the attack of a battler.
u16 fn_801800D0(Unk8048DFA8 *trainer, Unk8048DFB8 *battler) {
    fn_8017D100(lbl_8063F24C);
    Unk8017DB9C *mon = fn_801C3AC8(battler);
    if (mon == NULL) {
        return 0;
    }
    Unk8017E398 *stats = fn_8017E398(mon);
    if (stats == NULL) {
        return 0;
    }
    return stats->attack;
}

// TODO Returns the defense of a battler.
u16 fn_80180130(Unk8048DFA8 *trainer, Unk8048DFB8 *battler) {
    fn_8017D100(lbl_8063F24C);
    Unk8017DB9C *mon = fn_801C3AC8(battler);
    if (mon == NULL) {
        return 0;
    }
    Unk8017E398 *stats = fn_8017E398(mon);
    if (stats == NULL) {
        return 0;
    }
    return stats->defense;
}

// TODO Returns the special attack of a battler.
u16 fn_80180190(Unk8048DFA8 *trainer, Unk8048DFB8 *battler) {
    fn_8017D100(lbl_8063F24C);
    Unk8017DB9C *mon = fn_801C3AC8(battler);
    if (mon == NULL) {
        return 0;
    }
    Unk8017E398 *stats = fn_8017E398(mon);
    if (stats == NULL) {
        return 0;
    }
    return stats->spAttack;
}

// TODO Returns the special defense of a battler.
u16 fn_801801F0(Unk8048DFA8 *trainer, Unk8048DFB8 *battler) {
    fn_8017D100(lbl_8063F24C);
    Unk8017DB9C *mon = fn_801C3AC8(battler);
    if (mon == NULL) {
        return 0;
    }
    Unk8017E398 *stats = fn_8017E398(mon);
    if (stats == NULL) {
        return 0;
    }
    return stats->spDefense;
}

// TODO Returns the speed of a member.
u16 fn_80180250(Unk8048DFA8 *trainer, Unk8017CE00 *member) {
    fn_8017D100(lbl_8063F24C);
    return fn_8018028C(fn_801C3AA4(member));
}

// TODO Returns the speed of a Pokemon.
u16 fn_8018028C(Unk8017DB9C *mon) {
    if (mon == NULL) {
        return 0;
    }
    Unk8017E398 *stats = fn_8017E398(mon);
    if (stats == NULL) {
        return 0;
    }
    return stats->speed;
}

u16 fn_801802D0(Unk8048DFA8 *trainer, Unk8017CE00 *member) {
    fn_8017D100(lbl_8063F24C);
    u16 species = fn_8017EB80(fn_801C3AA4(member));
    return lbl_8063CE34.speciesData.fn_803918C0(species);
}

u16 fn_80180328(Unk8048DFA8 *trainer, Unk8017CE00 *member) {
    fn_8017D100(lbl_8063F24C);
    u16 species = fn_8017EB80(fn_801C3AA4(member));
    return lbl_8063CE34.speciesData.fn_8039195C(species);
}

u16 fn_80180380(Unk8048DFA8 *trainer, Unk8017CE00 *member) {
    fn_8017D100(lbl_8063F24C);
    u16 species = fn_8017EB80(fn_801C3AA4(member));
    return lbl_8063CE34.speciesData.fn_80391928(species);
}

u8 fn_801803D8(Unk8048DFA8 *trainer, Unk8017CE00 *member) {
    fn_8017D100(lbl_8063F24C);
    Unk8017DB9C *mon = fn_801C3AA4(member);
    if (fn_801C1730() == 1) {
        if (mon == NULL) {
            return 0;
        }
        return mon->_63;
    }
    return 0;
}

// TODO Returns the friendship of a battler.
u16 fn_8018043C(Unk8048DFA8 *trainer, Unk8048DFB8 *battler) {
    return fn_8017F740(trainer, fn_8017F05C(battler));
}

u16 fn_80180478(Unk8048DFA8 *trainer, Unk8048DFB8 *battler) {
    Unk8017CE00 *member = fn_8017F05C(battler);
    fn_8017D100(lbl_8063F24C);
    return fn_801C4150(member);
}

u16 fn_801804B8(Unk8048DFA8 *trainer, Unk8048DFB8 *battler) {
    Unk8017CE00 *member = fn_8017F05C(battler);
    fn_8017D100(lbl_8063F24C);
    return fn_801C4184(member);
}

// TODO Returns the move in a slot of a battler.
u16 fn_801804F8(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u16 moveSlot) {
    Unk8017CE00 *member = fn_8017F05C(battler);
    fn_8017D100(lbl_8063F24C);
    fn_801C3AA4(member);
    return fn_8017F7B0(fn_801C3AA4(member), moveSlot);
}

// TODO Whether a move of a battler has few PP left.
u32 fn_80180554(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u16 moveSlot) {
    return fn_8017F838(trainer, fn_8017F05C(battler), moveSlot);
}

// TODO Returns one of the types of a battler.
u16 fn_801805A0(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u32 typeIdx) {
    u32 battleType = fn_8017D100(lbl_8063F24C);
    if (fn_801C1754() == 1) {
        fn_801C133C(trainer, battler, battleType);
        return fn_801C2F40(battler, typeIdx);
    }
    return TYPE_MYSTERY;
}

// TODO Whether a battler has an ability, as far as the trainer knows.
// TODO Does not match yet: the last comparison and registers
u32 fn_80180618(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u32 ability) {
    u16 battlerAbility;
    u16 ability2;
    u16 ability1;
    Unk8017DB9C *mon;
    Unk8017CE00 *member;
    u32 battleType;
    BattleContext *battleCtx;
    if (ability == 0) {
        return 0;
    }
    battleCtx = BattleSystem_GetBattleContext(fn_803AC828());
    battleType = fn_8017D100(lbl_8063F24C);
    member = fn_8017F05C(battler);
    mon = fn_801C3AC8(battler);
    ability1 = lbl_8063CE34.speciesData.fn_80391D84(fn_8017EB80(mon));
    ability2 = lbl_8063CE34.speciesData.fn_80391DB8(fn_8017EB80(mon));
    if (fn_801C1778() == 1) {
        if (fn_801C133C(trainer, battler, battleType) == 0) {
            u16 noted = fn_801C1EB0(trainer, member);
            if (noted != 0) {
                battlerAbility = (u8)noted;
            } else {
                switch (lbl_8063CE34._74.fn_80399578(fn_8017EB80(mon))) {
                    case 1:  noted = ability1; break;
                    case 2:  noted = ability2; break;
                    default: noted = 0; break;
                }
                battlerAbility = (u8)noted;
            }
        } else {
            battlerAbility = (u8)fn_801C2E3C(battler);
        }
    } else {
        battlerAbility = 0;
        goto done; // Testing the conditions in the branch above moves the code after it
    }
    if (battlerAbility == ABILITY_LEVITATE) {
        if (((lbl_8063F248 == NULL ? 0 : lbl_8063F248->fieldConditionsMask) & FIELD_CONDITION_GRAVITY) ||
            (BattleMon_Get(battleCtx, fn_8017E954(battler), BATTLEMON_MOVE_EFFECTS_MASK, NULL) & MOVE_EFFECT_INGRAIN)) {
            battlerAbility = 0;
        }
    }
    if ((BattleMon_Get(battleCtx, fn_8017E954(battler), BATTLEMON_MOVE_EFFECTS_MASK, NULL) &
         MOVE_EFFECT_ABILITY_SUPPRESSED) &&
        battlerAbility != ABILITY_MULTITYPE) {
        battlerAbility = 0;
    }
done:
    if (ability != battlerAbility) {
        return 0;
    }
    return 1;
}

// TODO Whether a battler has a type.
u32 fn_801807FC(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u32 type) {
    if (type == fn_801805A0(trainer, battler, 0) || type == fn_801805A0(trainer, battler, 1)) {
        return 1;
    }
    return 0;
}

// TODO Lists the types of a battler and returns their number.
u16 fn_80180870(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u16 *types) {
    u16 typeCount = 0;
    for (u8 i = 0; i < 2; i++) {
        u16 type = fn_801805A0(trainer, battler, i);
        if (type != TYPE_MYSTERY) {
            types[typeCount++] = type;
        }
    }
    return typeCount;
}

// TODO Returns the effectiveness of a type against a battler (enum TypeEffectiveness).
u32 fn_801808E8(Unk8048DFA8 *trainer, Unk8048DFB8 *defender, u32 moveType, s32 power) {
    u16 types[4];
    if (moveType == TYPE_MYSTERY) {
        return TYPE_EFFECTIVENESS_NORMAL;
    }
    if (fn_80180618(trainer, defender, ABILITY_LEVITATE) == TRUE && moveType == TYPE_GROUND) {
        return TYPE_EFFECTIVENESS_NONE;
    }
    u16 typeCount = fn_80180870(trainer, defender, types);
    if (typeCount == 0) {
        return TYPE_EFFECTIVENESS_NORMAL;
    }
    u32 effectiveness = fn_801C69A0(moveType, types, typeCount);
    if (moveType <= TYPE_FIGHTING && (fn_8017EBB0(defender) & VOLATILE_CONDITION_FORESIGHT)) {
        for (u16 i = 0; i < typeCount; i++) {
            if (types[i] != TYPE_MYSTERY && types[i] == TYPE_GHOST) {
                effectiveness = TYPE_EFFECTIVENESS_NORMAL;
            }
        }
    }
    if (fn_80180618(trainer, defender, ABILITY_WONDER_GUARD) == TRUE && effectiveness != TYPE_EFFECTIVENESS_SUPER &&
        power > 0) {
        return TYPE_EFFECTIVENESS_NONE;
    }
    return effectiveness;
}

u8 fn_80180A10(Unk8048DFA8 *trainer, Unk8048DFB8 *battler) {
    return fn_801803D8(trainer, fn_8017F05C(battler));
}

u16 fn_80180A4C(Unk8048DFA8 *trainer, Unk8048DFB8 *battler) {
    return fn_801C42E8(fn_8017F05C(battler));
}

u8 fn_80180A74(Unk8048DFA8 *trainer, Unk8048DFB8 *battler) {
    return fn_801C42A8(fn_8017F05C(battler));
}

// TODO Returns the HP of a battler.
u16 fn_80180A9C(Unk8048DFA8 *trainer, Unk8048DFB8 *battler) {
    return fn_8017FE7C(fn_801C3AA4(fn_8017F05C(battler)));
}

// TODO Returns the maximum HP of a battler.
u16 fn_80180AC8(Unk8048DFA8 *trainer, Unk8048DFB8 *battler) {
    return fn_8017FE94(trainer, fn_8017F05C(battler));
}

// TODO Whether a battler has few HP left.
int fn_80180B04(Unk8048DFA8 *trainer, Unk8048DFB8 *battler) {
    return fn_8017FEE0(trainer, fn_8017F05C(battler));
}

u32 fn_80180B40(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, f32 ratio, s8 arg3) {
    return fn_8017FF5C(trainer, fn_8017F05C(battler), arg3, ratio);
}

// TODO Whether a battler has no status.
u32 fn_80180B9C(Unk8048DFA8 *trainer, Unk8048DFB8 *battler) {
    return fn_80180058(trainer, fn_8017F05C(battler));
}

u32 fn_80180BD8(Unk8048DFA8 *trainer, Unk8048DFB8 *battler) {
    if (fn_801C1898() == 1) {
        return fn_801C47A0(battler) != 0;
    }
    return 0;
}

u32 fn_80180C24(Unk8048DFA8 *trainer, Unk8048DFB8 *battler) {
    if (fn_801C1898() == 1) {
        return fn_801C4340(battler);
    }
    return 0;
}

u16 fn_80180C68(Unk8048DFA8 *trainer, Unk8048DFB8 *battler) {
    return fn_801802D0(trainer, fn_8017F05C(battler));
}

u16 fn_80180CA4(Unk8048DFA8 *trainer, Unk8048DFB8 *battler) {
    return fn_80180328(trainer, fn_8017F05C(battler));
}

u16 fn_80180CE0(Unk8048DFA8 *trainer, Unk8048DFB8 *battler) {
    return fn_80180380(trainer, fn_8017F05C(battler));
}

// TODO Returns how much faster arg1 is than arg2.
int fn_80180D1C(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *arg2) {
    int speed1 = fn_8018028C(fn_801C3AC8(arg1));
    int speed2 = fn_8018028C(fn_801C3AC8(arg2));
    u8 stage1 = fn_80180DA8(arg1);
    u8 stage2 = fn_80180DA8(arg2);
    return ApplyStatStage(stage1, speed1) - ApplyStatStage(stage2, speed2);
}

// TODO Returns the speed stage of a battler.
u8 fn_80180DA8(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->speedStage;
}

// TODO Whether a battler has one of the given statuses.
u32 fn_80180DC0(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u32 statusMask) {
    if (fn_801C1898() == 1) {
        return (statusMask & fn_8017EBC8(battler)) != 0;
    }
    return 0;
}

// TODO Whether a battler has one of the given volatile statuses.
u32 fn_80180E1C(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u32 volatileStatusMask) {
    if (fn_801C1898() == 1) {
        return (volatileStatusMask & fn_8017EBB0(battler)) != 0;
    }
    return 0;
}

// TODO Whether a battler can use the move in a slot.
u32 fn_80180E78(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u16 moveSlot) {
    fn_8017D100(lbl_8063F24C);
    return fn_801C4858(battler, moveSlot, 0, NULL) == 0;
}

// TODO Lists the moves of a member with their slots and returns their number. With arg4 set, only those with PP left.
u16 fn_80180ED4(Unk8048DFA8 *trainer, Unk8017CE00 *member, u16 *moves, s16 *moveSlots, u32 arg4) {
    u16 count;
    u16 move;
    u32 j;
    u16 i;
    u32 battleType = fn_8017D100(lbl_8063F24C);
    if (member == NULL) {
        return 0;
    }
    if (fn_801C133C(trainer, member, battleType) == 0) {
        count = 0;
        for (i = 0; i < 28; i++) {
            if (moves != NULL) {
                moves[i] = 0;
            }
            if (moveSlots != NULL) {
                moveSlots[i] = -1;
            }
        }
        for (j = 0; j < 28; j++) {
            move = fn_801C1D10(trainer, member, j);
            if (move == MOVE_NONE || move == UNK_8019BEC4_NO_MOVE || move == UNK_8019BEC4_NO_MOVE) {
                continue;
            }
            if (arg4 == 1) {
                fn_8017D100(lbl_8063F24C);
                fn_801C3AA4(member);
                if (fn_8017F7F4(fn_801C3AA4(member), (u8)j) == 0) {
                    continue;
                }
            }
            if (moves != NULL) {
                moves[count] = move;
            }
            if (moveSlots != NULL) {
                moveSlots[count] = j;
            }
            count++;
        }
    } else {
        count = 0;
        for (i = 0; i < 4; i++) {
            if (moves != NULL) {
                moves[i] = 0;
            }
            if (moveSlots != NULL) {
                moveSlots[i] = -1;
            }
        }
        for (j = 0; j < 4; j++) {
            fn_8017D100(lbl_8063F24C);
            fn_801C3AA4(member);
            move = fn_8017F7B0(fn_801C3AA4(member), (u8)j);
            if (move == MOVE_NONE || move == UNK_8019BEC4_NO_MOVE || move == UNK_8019BEC4_NO_MOVE) {
                continue;
            }
            if (arg4 == 1) {
                fn_8017D100(lbl_8063F24C);
                fn_801C3AA4(member);
                if (fn_8017F7F4(fn_801C3AA4(member), (u8)j) == 0) {
                    continue;
                }
            }
            if (moves != NULL) {
                moves[count] = move;
            }
            if (moveSlots != NULL) {
                moveSlots[count] = j;
            }
            count++;
        }
    }
    return count;
}

// TODO Lists the moves of a battler with their slots and returns their number. With arg4 set, only those it can use.
u16 fn_801810F4(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u16 *moves, s16 *moveSlots, u32 arg4) {
    u16 count;
    u16 move;
    u32 j;
    u32 battleType;
    u16 i;
    battleType = fn_8017D100(lbl_8063F24C);
    fn_8017F05C(battler);
    if (battler == NULL) {
        return 0;
    }
    if (fn_801C133C(trainer, battler, battleType) == 0) {
        count = 0;
        for (i = 0; i < 28; i++) {
            if (moves != NULL) {
                moves[i] = 0;
            }
            if (moveSlots != NULL) {
                moveSlots[i] = -1;
            }
        }
        for (j = 0; j < 4; j++) {
            move = fn_801C1C40(trainer, battler, j);
            if (move == MOVE_NONE || move == UNK_8019BEC4_NO_MOVE || move == UNK_8019BEC4_NO_MOVE) {
                continue;
            }
            if (arg4 == 1 && fn_80180E78(trainer, battler, (u8)j) == 0) {
                continue;
            }
            if (moves != NULL) {
                moves[count] = move;
            }
            if (moveSlots != NULL) {
                moveSlots[count] = j;
            }
            count++;
        }
    } else {
        count = 0;
        for (i = 0; i < 4; i++) {
            if (moves != NULL) {
                moves[i] = 0;
            }
            if (moveSlots != NULL) {
                moveSlots[i] = -1;
            }
        }
        for (j = 0; j < 4; j++) {
            move = fn_801804F8(trainer, battler, (u8)j);
            if (move == MOVE_NONE || move == UNK_8019BEC4_NO_MOVE || move == UNK_8019BEC4_NO_MOVE) {
                continue;
            }
            if (arg4 == 1 && fn_80180E78(trainer, battler, (u8)j) == 0) {
                continue;
            }
            if (moves != NULL) {
                moves[count] = move;
            }
            if (moveSlots != NULL) {
                moveSlots[count] = j;
            }
            count++;
        }
    }
    return count;
}

// TODO Whether a battler has a move; moveSlot receives its slot.
int fn_801812F0(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u32 move, s16 *moveSlot, u32 arg4) {
    u16 knownMoves[28];
    s16 knownSlots[28];
    u16 count = fn_801810F4(trainer, battler, knownMoves, knownSlots, arg4);
    for (u16 i = 0; i < count; i++) {
        if (move == knownMoves[i]) {
            if (moveSlot != NULL) {
                *moveSlot = knownSlots[i];
            }
            return 1;
        }
    }
    return 0;
}

u16 fn_80181380(Unk8048DFA8 *trainer, Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->_854;
}

// TODO Returns the last move of a battler.
u16 fn_80181398(Unk8048DFA8 *trainer, Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->movePrev;
}

u16 fn_801813B0(Unk8048DFA8 *trainer, Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->moveSketched;
}

// TODO Callback of fn_80181504.
// TODO Does not match yet: register allocation
BOOL fn_801813C8(Unk8048DFB8 *battler, u32 battleType, void *arg) {
    Unk8017CDD8 *side;
    Unk8017CDD8 *battlerSide;
    Unk801813C8 *search = (Unk801813C8 *)arg;
    Unk8048DFB8 *reference = search->reference;
    Unk8048DFA8 *trainer = search->trainer;
    if (fn_801C38C0(battler) == FALSE) {
        return TRUE;
    }
    if (reference == NULL) {
        side = NULL;
    } else if (search->relation == UNK_801BFC48_SAME_SIDE) {
        side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OWN_SIDE, reference);
    } else if (search->relation == UNK_801BFC48_OTHER_SIDE) {
        side = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OTHER_SIDE, reference);
    } else {
        side = NULL;
    }
    battlerSide = (Unk8017CDD8 *)fn_801C0AAC(UNK_801C0AAC_OWN_SIDE, battler);
    if ((search->relation == UNK_801BFC48_SAME_SIDE || search->relation == UNK_801BFC48_OTHER_SIDE) && side == NULL) {
        return TRUE;
    }
    if (search->relation == UNK_801BFC48_ALL_BUT_SELF) {
        if (reference != NULL && reference == battler) {
            return TRUE;
        }
    } else if (search->relation == UNK_801BFC48_SAME_SIDE || search->relation == UNK_801BFC48_OTHER_SIDE) {
        if (side != battlerSide) {
            return TRUE;
        }
    } else {
        return TRUE;
    }
    if (fn_80180618(trainer, battler, (u16)search->ability) == TRUE) {
        search->battler = battler;
        return FALSE;
    }
    return TRUE;
}

// TODO Returns the first battler with an ability that stands in a given relation (enum Unk801BFC48) to another, or
// NULL.
Unk8048DFB8 *fn_80181504(
    Unk8048DFA8 *trainer, Unk8063F248 *field, u32 ability, BOOL onlyActive, u32 relation, Unk8048DFB8 *reference) {
    Unk801813C8 search;
    Unk8048DFA8 *searchTrainer = trainer;
    search.ability = ability;
    search.battler = NULL;
    search.relation = relation;
    search.reference = reference;
    search.trainer = searchTrainer;
    fn_801BFAE0(field, fn_801813C8, &search, onlyActive);
    return search.battler;
}

// TODO Whether a battler is held in battle: 1 by a move, 2 by an ability, whose owner goes into arg3.
u8 fn_80181554(Unk8048DFA8 *trainer, Unk8063F248 *field, Unk8048DFB8 *battler, Unk8048DFB8 **arg3) {
    u8 isAirborne = 0;
    u8 isSteel = 0;
    if (fn_801C37C4(battler) == 0) {
        return 0;
    }
    Unk8048DFB8 *shadowTagBattler =
        fn_80181504(trainer, field, ABILITY_SHADOW_TAG, FALSE, UNK_801BFC48_OTHER_SIDE, battler);
    Unk8048DFB8 *arenaTrapBattler =
        fn_80181504(trainer, field, ABILITY_ARENA_TRAP, FALSE, UNK_801BFC48_OTHER_SIDE, battler);
    Unk8048DFB8 *magnetPullBattler =
        fn_80181504(trainer, field, ABILITY_MAGNET_PULL, FALSE, UNK_801BFC48_ALL_BUT_SELF, battler);
    if (fn_801807FC(trainer, battler, TYPE_FLYING) == TRUE || fn_80180618(trainer, battler, ABILITY_LEVITATE) == TRUE) {
        isAirborne = 1;
    }
    if (fn_801807FC(trainer, battler, TYPE_STEEL) == TRUE) {
        isSteel = 1;
    }
    if ((fn_8017EBB0(battler) & VOLATILE_CONDITION_MEAN_LOOK) || (fn_8017EBB0(battler) & VOLATILE_CONDITION_BIND) ||
        (fn_80181700(battler) & MOVE_EFFECT_INGRAIN)) {
        return 1;
    }
    if (shadowTagBattler != NULL) {
        if (arg3 != NULL) {
            *arg3 = shadowTagBattler;
        }
        return 2;
    }
    if (arenaTrapBattler != NULL && isAirborne == 0) {
        if (arg3 != NULL) {
            *arg3 = arenaTrapBattler;
        }
        return 2;
    }
    if (magnetPullBattler != NULL && isSteel == 1) {
        if (arg3 != NULL) {
            *arg3 = magnetPullBattler;
        }
        return 2;
    }
    return 0;
}

// TODO Returns the weather (enum BattleWeather), none if an ability cancels it and checkAbilities is set.
u8 fn_80181718(Unk8048DFA8 *trainer, Unk8063F248 *field, u32 checkAbilities) {
    if (field == NULL) {
        field = lbl_8063F248;
    }
    u8 weather = fn_801BF4C0(field, 0);
    if (checkAbilities == TRUE) {
        if (fn_80181504(trainer, field, ABILITY_CLOUD_NINE, FALSE, UNK_801BFC48_ALL_BUT_SELF, NULL)) {
            return BATTLE_WEATHER_NONE;
        }
        if (fn_80181504(trainer, field, ABILITY_AIR_LOCK, FALSE, UNK_801BFC48_ALL_BUT_SELF, NULL)) {
            return BATTLE_WEATHER_NONE;
        }
    }
    return weather;
}

u8 fn_801817D0(Unk8048DFA8 *trainer, Unk8048DFB8 *battler) {
    return fn_801817D8(battler);
}

u8 fn_801817F0(Unk8048DFA8 *trainer, Unk8048DFB8 *battler) {
    return fn_801817F8(battler);
}

u8 fn_80181810(Unk8048DFA8 *trainer, Unk8048DFB8 *battler) {
    return fn_80181818(battler);
}

u8 fn_80181830(Unk8048DFA8 *trainer, Unk8048DFB8 *battler) {
    return fn_80181838(battler);
}

u8 fn_80181850(Unk8048DFA8 *trainer, Unk8048DFB8 *battler) {
    return fn_80180DA8(battler);
}

// TODO Returns the accuracy stage of a battler.
// TODO Does not match yet: the order of the NULL check
u8 fn_80181858(Unk8048DFA8 *trainer, Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->accuracyStage;
}

// TODO Returns the evasion stage of a battler, at most normal when Foresight is on it.
u8 fn_80181878(Unk8048DFA8 *trainer, Unk8048DFB8 *battler) {
    u8 stage = fn_801818D8(battler);
    if ((fn_8017EBB0(battler) & VOLATILE_CONDITION_FORESIGHT) && stage > 6) {
        stage = 6;
    }
    return stage;
}

// TODO Returns the sum of the stages of a battler.
s32 fn_801818F0(Unk8048DFA8 *trainer, Unk8048DFB8 *battler) {
    return fn_801C4618(battler);
}

u32 fn_801818F8(Unk8048DFA8 *trainer, Unk8048DFB8 *battler) {
    s32 percent = fn_801C4618(battler);
    u8 threshold = fn_801C19D4();
    return threshold <= (u16)percent;
}

int fn_80181944(Unk8048DFA8 *trainer, Unk8048DFB8 *battler) {
    s32 percent = fn_801C4618(battler);
    u8 threshold = fn_801C19F8();
    return threshold >= (u16)percent;
}

int fn_80181990(Unk8048DFA8 *trainer, Unk8048DFB8 *battler) {
    int stage = fn_801817D8(battler);
    return stage >= fn_801C18BC();
}

int fn_801819D8(Unk8048DFA8 *trainer, Unk8048DFB8 *battler) {
    int stage = fn_801817F8(battler);
    return stage >= fn_801C18E4();
}

int fn_80181A20(Unk8048DFA8 *trainer, Unk8048DFB8 *battler) {
    int stage = fn_80181818(battler);
    return stage >= fn_801C190C();
}

int fn_80181A68(Unk8048DFA8 *trainer, Unk8048DFB8 *battler) {
    int stage = fn_80181838(battler);
    return stage >= fn_801C1934();
}

int fn_80181AB0(Unk8048DFA8 *trainer, Unk8048DFB8 *battler) {
    int stage = fn_80180DA8(battler);
    return stage >= fn_801C195C();
}

int fn_80181AF8(Unk8048DFA8 *trainer, Unk8048DFB8 *battler) {
    int stage = fn_801818D8(battler);
    return stage >= fn_801C1984();
}

int fn_80181B40(Unk8048DFA8 *trainer, Unk8048DFB8 *battler) {
    int stage = fn_801818D8(battler);
    return stage <= fn_801C19AC();
}

// TODO Does not match yet: the order of the comparison
u32 fn_80181B88(Unk8048DFA8 *trainer) {
    u8 percent = fn_801C1A1C();
    u16 random = fn_8017E900();
    return percent < (random % 100);
}

// TODO Takes out of a list the battlers that cannot act freely this turn.
Unk8048DFB8 **fn_80181BE4(Unk8048DFA8 *trainer, Unk8048DFB8 **battlers, u16 *count) {
    u8 i;
    u16 battlerCount = *count;
    if (battlers == NULL) {
        return 0;
    }
    for (i = 0; i < battlerCount; i++) {
        if (battlers[i] == NULL) {
            continue;
        }
        if ((fn_8017EBB0(battlers[i]) & VOLATILE_CONDITION_RECHARGING) ||
            (fn_8017EBB0(battlers[i]) & VOLATILE_CONDITION_MOVE_LOCKED)) {
            battlers[i] = NULL;
            (*count)--;
            continue;
        }
        if ((fn_8017EBC8(battlers[i]) & MON_CONDITION_SLEEP) || (fn_8017EBC8(battlers[i]) & MON_CONDITION_FREEZE)) {
            battlers[i] = NULL;
            (*count)--;
            continue;
        }
        if (fn_801BF694(lbl_8063F248, battlers[i]) != trainer) {
            battlers[i] = NULL;
            (*count)--;
            continue;
        }
        if (fn_80182848(trainer, battlers[i], ABILITY_TRUANT) == 2 && fn_80181D7C(battlers[i]) == 1) {
            battlers[i] = NULL;
            (*count)--;
        }
    }
    for (i = 0; i < battlerCount; i++) {
        if (battlers[i] == NULL && i + 1 < battlerCount && battlers[i + 1] != NULL) {
            battlers[i] = battlers[i + 1];
            battlers[i + 1] = NULL;
        }
    }
    return battlers;
}

int fn_80181D94(u32 arg0) {
    u16 values[4] = {lbl_80641688, lbl_8064168A, lbl_8064168C, lbl_8064168E};
    for (u8 i = 0; i < 4; i++) {
        if (arg0 == values[i]) {
            return 1;
        }
    }
    return 0;
}

// TODO Whether the trainer knows a move of a battler: 2 it was used, 1 the species can have it.
u8 fn_80182350(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u32 move) {
    Unk803C940C *record;
    Unk8017CE00 *member;
    Unk8017DB9C *mon;
    u32 battleType;
    u8 trainerId;
    u8 partySlot;
    u8 recordSlot;
    u8 i;
    battleType = fn_8017D100(lbl_8063F24C);
    fn_8017E954(battler);
    fn_8017E9A0(trainer);
    trainerId = fn_8017E9A0((Unk8048DFA8 *)fn_801C0AAC(UNK_801C0AAC_OWN_TRAINER, battler));
    partySlot = fn_8017E9DC(fn_8017F05C(battler));
    recordSlot = fn_803C91C0(trainerId, partySlot);
    record = fn_803C940C(fn_803AC828(), 0, trainerId, recordSlot);
    if (trainer == NULL) {
        return 0;
    }
    if (battler == NULL) {
        return 0;
    }
    if (move == MOVE_NONE) {
        return 0;
    }
    member = fn_8017F05C(battler);
    mon = fn_8017D118(member);
    if (fn_801C133C(trainer, member, battleType) == 0) {
        for (i = 0; i < 4; i++) {
            if (move == record->_04[i]) {
                return 2;
            }
        }
        for (i = 0; i < 28; i++) {
            if (move == record->_0C[i]) {
                return 1;
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (fn_801C5B50(mon, i) != 0 && move == fn_8017F7B0(mon, i)) {
                return 2;
            }
        }
    }
    return 0;
}

// TODO The second case of fn_80182350 only.
u8 fn_801824F8(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u32 move) {
    u32 battleType = fn_8017D100(lbl_8063F24C);
    fn_8017E954(battler);
    fn_8017E9A0(trainer);
    u8 trainerId = fn_8017E9A0((Unk8048DFA8 *)fn_801C0AAC(UNK_801C0AAC_OWN_TRAINER, battler));
    u8 partySlot = fn_8017E9DC(fn_8017F05C(battler));
    u8 recordSlot = fn_803C91C0(trainerId, partySlot);
    Unk803C940C *record = fn_803C940C(fn_803AC828(), 0, trainerId, recordSlot);
    if (trainer == NULL) {
        return 0;
    }
    if (battler == NULL) {
        return 0;
    }
    if (move == MOVE_NONE) {
        return 0;
    }
    Unk8017CE00 *member = fn_8017F05C(battler);
    fn_8017D118(member);
    if (fn_801C133C(trainer, member, battleType) == 0) {
        for (u8 i = 0; i < 28; i++) {
            if (move == record->_0C[i]) {
                return 1;
            }
        }
    }
    return 0;
}

// TODO Reads one of the moves the trainer knows of a battler: 2 it was used, 1 the species can have it, 0 none.
u8 fn_80182624(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u16 *move, u8 arg3) {
    fn_8017E9A0(trainer);
    fn_8017E954(battler);
    u8 trainerId = fn_8017E9A0((Unk8048DFA8 *)fn_801C0AAC(UNK_801C0AAC_OWN_TRAINER, battler));
    u8 partySlot = fn_8017E9DC(fn_8017F05C(battler));
    u8 recordSlot = fn_803C91C0(trainerId, partySlot);
    Unk803C940C *record = fn_803C940C(fn_803AC828(), 0, trainerId, recordSlot);
    if (arg3 < 4) {
        u16 recordedMove = record->_04[arg3];
        *move = recordedMove;
        if (recordedMove == MOVE_NONE) {
            return 0;
        }
        if (recordedMove > UNK_8019BEC4_NO_MOVE) {
            return 0;
        }
        return 2;
    } else if (arg3 >= 4 && arg3 < 32) {
        u16 recordedMove = record->_0C[(u8)(arg3 - 4)];
        *move = recordedMove;
        if (recordedMove == MOVE_NONE) {
            return 0;
        }
        return recordedMove <= UNK_8019BEC4_NO_MOVE;
    }
    return 0;
}

// TODO Records a move used by a battler in its Unk803C940C; arg1 is not read.
void fn_8018273C(u8 battler, u8 arg1, u16 move) {
    fn_803C92C8(BattleSystem_GetBattleType(fn_803AC828()), battler);
    u8 trainerId = fn_8017E9A0((Unk8048DFA8 *)fn_801C0AAC(UNK_801C0AAC_OWN_TRAINER, lbl_8048DFB8[battler]));
    u8 partySlot = fn_8017E9DC(fn_8017F05C(lbl_8048DFB8[battler]));
    u8 recordSlot = fn_803C91C0(trainerId, partySlot);
    Unk803C940C *record = fn_803C940C(fn_803AC828(), 0, trainerId, recordSlot);
    u8 i;
    for (i = 0; i < 4; i++) {
        if (move == record->_04[i]) {
            break;
        }
        if (record->_04[i] == 0) {
            record->_04[i] = move;
            record->_02++;
            break;
        }
    }
    if (record->_02 >= 4) {
        for (i = 0; i < 28; i++) {
            record->_0C[i] = 0;
        }
    }
}

// TODO Whether a battler has an ability: 2 yes, 1 it is the likeliest of the species, 0 no.
u8 fn_80182848(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u32 ability) {
    Unk8017DB9C *mon;
    u16 ability1;
    u16 ability2;
    u32 battleType;
    u16 speciesAbility;
    battleType = fn_8017D100(lbl_8063F24C);
    if (battler == NULL) {
        return 0;
    }
    if (trainer == NULL) {
        return 0;
    }
    mon = fn_8017D118(fn_8017F05C(battler));
    ability1 = lbl_8063CE34.speciesData.fn_80391D84(fn_8017EB80(mon));
    ability2 = lbl_8063CE34.speciesData.fn_80391DB8(fn_8017EB80(mon));
    fn_80182988(battler);
    switch (lbl_8063CE34._74.fn_80399578(fn_8017EB80(mon))) {
        case 1:  speciesAbility = ability1; break;
        case 2:  speciesAbility = ability2; break;
        default: speciesAbility = 0; break;
    }
    if (fn_80180618(trainer, battler, ability) == TRUE) {
        return 2;
    }
    if (fn_801C133C(trainer, battler, battleType) == 0 && speciesAbility == ability) {
        return 1;
    }
    return 0;
}

// TODO Notes the ability of a battler when its species has only one.
void fn_801829A0(Unk8048DFB8 *battler, Unk8048DFA8 *trainer) {
    u16 ability;
    u32 ability1;
    u32 ability2;
    Unk8017DB9C *mon;
    if (battler != NULL && trainer != NULL) {
        mon = fn_8017D118(fn_8017F05C(battler));
        ability1 = lbl_8063CE34.speciesData.fn_80391D84(fn_8017EB80(mon));
        ability2 = lbl_8063CE34.speciesData.fn_80391DB8(fn_8017EB80(mon));
        ability = fn_80182988(battler);
        if (fn_801C1E04(trainer, battler) == 0) {
            if (ability2 == 0 || ability1 == ability2) {
                fn_801C1F90(trainer, battler, 1);
                fn_801C2040(trainer, battler, ability);
            }
        }
    }
}

// TODO Clears a pair of moves.
void fn_80182A74(Unk80182A74 *arg0) {
    if (arg0 == NULL) {
        return;
    }
    for (u8 i = 0; i < 2; i++) {
        for (u8 j = 0; j < 2; j++) {
            arg0->battlers[i] = 0;
            arg0->targets[i] = 0;
            arg0->moves[i] = 0;
            arg0->moveSlots[i] = 0;
            arg0->_16[i] = 0;
            arg0->_18[i] = 0;
            arg0->_1A = 0;
            arg0->_1C[i][j] = 0;
            arg0->_24[j] = 0;
        }
    }
}

// TODO Clears all pairs of moves.
void fn_80182AF4(void) {
    lbl_8063F266 = 0;
    for (u32 i = 0; i < 64; i++) {
        fn_80182A74(&lbl_8048DFE0[(u8)i]);
    }
}

// TODO Returns the accuracy of a move, lowered for each target that is faster than its user.
// TODO Does not match yet: one branch in the last switch
u8 fn_80182B50(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, Unk8048DFB8 **battlers, u32 move) {
    u16 speeds[2];
    u16 speed;
    u8 accuracy;
    u8 i;
    Unk8017DB9C *mon;
    u8 fasterCount;
    fasterCount = 0;
    if (attacker == NULL) {
        return 0;
    }
    if (trainer == NULL) {
        return 0;
    }
    if (move == MOVE_NONE) {
        return 0;
    }
    mon = fn_8017D118(fn_8017F05C(attacker));
    accuracy = fn_801C66E0(move);
    if (accuracy == 0) {
        accuracy = 100;
    }
    speed = fn_8018028C(mon);
    for (i = 0; i < 2; i++) {
        if (battlers[i] != NULL) {
            speeds[i] = fn_8018028C(fn_8017D118(fn_8017F05C(battlers[i])));
        } else {
            speeds[i] = 0;
        }
        if (speed < speeds[i]) {
            fasterCount++;
        }
    }
    if (fasterCount == 1) {
        accuracy = accuracy * 75 / 100;
    } else if (fasterCount == 2) {
        accuracy = accuracy * 50 / 100;
    }
    switch (fn_80182D00(trainer, attacker, move)) {
        case 0:  accuracy = 0; break;
        case 1:
        case 2:  accuracy = accuracy * 50 / 100; break;
        case 3:  accuracy = accuracy * 75 / 100; break;
        default: break;
    }
    return accuracy;
}

// TODO Whether a pair of moves fails or defeats a battler: 0 neither, 1 it is immune, 2 it is out of reach, 3 defeated.
u8 fn_801833DC(Unk8048DFA8 *trainer, Unk8048DFB8 *defender, u32 move1, u32 move2, u32 damage) {
    Unk8048DFB8 *battlers[8];
    if (defender == NULL) {
        return 0;
    }
    Unk8017CE00 *member = fn_8017F05C(defender);
    Unk8017DB9C *mon = fn_8017D118(member);
    u8 type1 = fn_801C2F40(defender, 0);
    u8 type2 = fn_801C2F40(defender, 1);
    u8 moveType1 = fn_801C6664(move1);
    u8 moveType2 = fn_801C6664(move2);
    fn_801C03A0(lbl_8063F248, trainer, battlers, TRUE, TRUE);
    if (fn_801C1754() == TRUE && BattleSystem_TypeMatchupMultiplier(moveType1, type1, type2) == 0 &&
        BattleSystem_TypeMatchupMultiplier(moveType2, type1, type2) == 0) {
        return 1;
    }
    if (fn_801C1898() == TRUE) {
        if (!(fn_80181700(defender) & MOVE_EFFECT_LOCK_ON) && move1 != MOVE_PERISH_SONG && move2 != MOVE_PERISH_SONG &&
            fn_80185540(battlers, defender) != 1) {
            if ((fn_80181700(defender) & MOVE_EFFECT_AIRBORNE) && move1 != MOVE_THUNDER && move1 != MOVE_SKY_UPPERCUT &&
                move1 != MOVE_GUST && move1 != MOVE_TWISTER && move2 != MOVE_THUNDER && move2 != MOVE_SKY_UPPERCUT &&
                move2 != MOVE_GUST && move2 != MOVE_TWISTER) {
                return 2;
            }
            if (fn_80181700(defender) & MOVE_EFFECT_UNDERGROUND) {
                if (move1 != MOVE_EARTHQUAKE && move1 != MOVE_MAGNITUDE && move2 != MOVE_EARTHQUAKE &&
                    move2 != MOVE_MAGNITUDE) {
                    return 2;
                }
                if (fn_8017F9F0(trainer, member) == ABILITY_LEVITATE) {
                    return 2;
                }
                if (type1 == TYPE_FLYING || type2 == TYPE_FLYING) {
                    return 2;
                }
            }
            if ((fn_80181700(defender) & MOVE_EFFECT_UNDERWATER) && move1 != MOVE_WHIRLPOOL && move1 != MOVE_SURF &&
                move2 != MOVE_WHIRLPOOL && move2 != MOVE_SURF) {
                return 2;
            }
        }
    }
    u16 curHP = fn_8017FE7C(mon);
    return (curHP <= damage) ? 3 : 0;
}

// TODO Returns a rank from the range of a move.
u8 fn_80183638(u32 move, u8 arg1) {
    switch (fn_801C66AC(move)) {
        case RANGE_SINGLE_TARGET:
        case RANGE_USER_OR_ALLY:           return arg1;
        case RANGE_ADJACENT_OPPONENTS:
        case RANGE_ALL_ADJACENT:           return 2;
        case RANGE_SINGLE_TARGET_SPECIAL:
        case RANGE_FIELD:
        case RANGE_OPPONENT_SIDE:
        case RANGE_SINGLE_TARGET_ME_FIRST: return 3;
        case RANGE_USER:
        case RANGE_USER_SIDE:
        case RANGE_ALLY:                   return 4;
        case RANGE_RANDOM_OPPONENT:        return 5;
    }
    return 0;
}

// TODO Sets the targets of a pair of moves.
void fn_80184014(Unk8048DFA8 *trainer, Unk80182A74 *arg1) {
    u8 battlerId;
    u8 i;
    u32 battleType;
    Unk8048DFB8 *battler;
    Unk8048DFB8 *target;
    u16 move;
    u8 moveSlot;
    battleType = fn_8017D100(lbl_8063F24C);
    for (i = 0; i < 2; i++) {
        battler = arg1->battlers[i];
        move = arg1->moves[i];
        moveSlot = arg1->moveSlots[i];
        target = arg1->targets[i];
        if (battler != NULL && target != NULL) {
            battlerId = fn_8017E954(battler);
            if (fn_803C93C4(fn_803AC828(), battlerId, 0) == 0xff) {
                Unk8048DFB8 *newTarget = fn_801C2120(battler, move, battleType, fn_8019C6C8, 1, 0, -1);
                if (newTarget != NULL) {
                    target = newTarget;
                }
                if (target == NULL) {
                    return;
                }
                fn_801C3CF8(battler, target, moveSlot);
            }
        }
    }
}

// TODO Adds to a list the pairs of moves that meet two conditions: a kind (1 move, 2 effect, 3 type) and a value.
// TODO Does not match yet: register allocation
void fn_80184108(Unk8048DFA8 *trainer, Unk80182A74 *arg1, u8 *count, u8 kind0, int value0, u8 kind1, int value1) {
    u8 kinds[2];
    u8 count2;
    u8 count1;
    Unk80182A74 *entry;
    int value;
    u8 i;
    u8 j;
    u8 entryCount;
    int values[2];
    kinds[0] = kind0;
    kinds[1] = kind1;
    values[0] = value0;
    values[1] = value1;
    entryCount = *count;
    for (i = 0; i < 64; i++) {
        entry = &lbl_8048DFE0[i];
        count1 = 0;
        count2 = 0;
        for (j = 0; j < 2; j++) {
            switch (kinds[j]) {
                case 0:
                    count1++;
                    count2++;
                    break;
                case 1: {
                    int value = values[j];
                    if (value == 0) {
                        break;
                    }
                    if (entry->moves[0] == value) {
                        if (j == 0) {
                            count1++;
                        }
                        if (j == 1) {
                            count2++;
                        }
                    }
                    if (entry->moves[1] == value) {
                        if (j == 0) {
                            count2++;
                        }
                        if (j == 1) {
                            count1++;
                        }
                    }
                    break;
                }
                case 2: {
                    value = values[j];
                    if (value == 0) {
                        break;
                    }
                    if (fn_801C65B4(entry->moves[0], (u8)value) == 1) {
                        if (j == 0) {
                            count1++;
                        }
                        if (j == 1) {
                            count2++;
                        }
                    }
                    if (fn_801C65B4(entry->moves[1], (u8)value) == 1) {
                        if (j == 0) {
                            count2++;
                        }
                        if (j == 1) {
                            count1++;
                        }
                    }
                    break;
                }
                case 3: {
                    value = values[j];
                    if (value == -1) {
                        break;
                    }
                    if (value == fn_8017F464(trainer, entry->moves[0], entry->battlers[0])) {
                        if (j == 0) {
                            count1++;
                        }
                        if (j == 1) {
                            count2++;
                        }
                    }
                    if (value == fn_8017F464(trainer, entry->moves[1], entry->battlers[1])) {
                        if (j == 0) {
                            count2++;
                        }
                        if (j == 1) {
                            count1++;
                        }
                    }
                    break;
                }
            }
        }
        if (count1 == 2 || count2 == 2) {
            fn_801859DC(&arg1[entryCount], entry);
            entryCount++;
        }
    }
    *count = entryCount;
}

// TODO Whether a move can hit a battler.
u32 fn_801846D4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, Unk8048DFB8 *defender, u32 move) {
    Unk8048DFB8 *battlers[8];
    if (trainer == NULL) {
        return 0;
    }
    if (attacker == NULL) {
        return 0;
    }
    if (defender == NULL) {
        return 0;
    }
    if (move == MOVE_NONE) {
        return 0;
    }
    Unk8017CE00 *attackerMember = fn_8017F05C(attacker);
    Unk8017CE00 *defenderMember = fn_8017F05C(defender);
    fn_8017D118(attackerMember);
    fn_8017D118(defenderMember);
    u8 type1 = fn_801C2F40(defender, 0);
    u8 type2 = fn_801C2F40(defender, 1);
    u8 moveType = fn_8017F464(trainer, move, attacker);
    fn_801C03A0(lbl_8063F248, trainer, battlers, TRUE, TRUE);
    if (fn_801C1898() == TRUE) {
        if (!(fn_80181700(defender) & MOVE_EFFECT_LOCK_ON) && move != MOVE_PERISH_SONG &&
            fn_80185540(battlers, defender) != 1) {
            if ((fn_80181700(defender) & MOVE_EFFECT_AIRBORNE) &&
                (move != MOVE_THUNDER || move != MOVE_SKY_UPPERCUT || move != MOVE_GUST || move != MOVE_TWISTER)) {
                return 0;
            }
            if (fn_80181700(defender) & MOVE_EFFECT_UNDERGROUND) {
                if (move != MOVE_EARTHQUAKE || move != MOVE_MAGNITUDE) {
                    return 0;
                }
                if (fn_8017F9F0(trainer, defenderMember) == ABILITY_LEVITATE) {
                    return 0;
                }
                if (type1 == TYPE_FLYING || type2 == TYPE_FLYING) {
                    return 0;
                }
            }
            if ((fn_80181700(defender) & MOVE_EFFECT_UNDERWATER) && (move != MOVE_WHIRLPOOL || move != MOVE_SURF)) {
                return 0;
            }
        }
    }
    if (fn_801C1754() == TRUE && BattleSystem_TypeMatchupMultiplier(moveType, type1, type2) == 0) {
        return 0;
    }
    return 1;
}

// TODO Returns the level of a Pokemon.
u8 fn_8018505C(Unk8017DB9C *mon) {
    if (mon == NULL) {
        return 0;
    }
    return mon->level;
}

// TODO Returns the best target of a move.
Unk8048DFB8 *
fn_80185074(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, Unk8048DFB8 **defenders, int count, u32 move, s8 arg5) {
    u8 bestIndexes[64];
    u8 i;
    s16 bestScore;
    u32 battleType;
    u8 bestCount;
    battleType = fn_8017D100(lbl_8063F24C);
    switch (fn_801C66AC(move)) {
        case RANGE_SINGLE_TARGET:
            bestScore = -255;
            for (i = 0; i < count; i++) {
                s16 score = fn_801848F4(trainer, attacker, defenders[i], arg5, FALSE, -1, -1);
                if (bestScore < score) {
                    bestIndexes[0] = i;
                    bestScore = score;
                    bestCount = 1;
                } else if (bestScore == score && bestScore > -255) {
                    bestIndexes[bestCount++] = i;
                }
            }
            return defenders[bestIndexes[fn_8017E900() % bestCount]];
        default: return fn_801C2120(attacker, move, battleType, NULL, 1, 1, -1);
    }
}

// TODO Returns the type of a move under a weather.
u8 fn_801851A0(u32 move, int weather) {
    u8 moveType = fn_801C6664(move);
    if (move == MOVE_WEATHER_BALL) {
        switch (weather) {
            case BATTLE_WEATHER_SUNNY:     moveType = TYPE_FIRE; break;
            case BATTLE_WEATHER_RAINING:   moveType = TYPE_WATER; break;
            case BATTLE_WEATHER_SANDSTORM: moveType = TYPE_ROCK; break;
            case 5:                        moveType = TYPE_NORMAL; break;
            case BATTLE_WEATHER_HAILING:   moveType = TYPE_ICE; break;
        }
    }
    return moveType;
}

// TODO Whether a battler has an ability that strengthens a type at low HP: 2 yes, 1 likely, 0 no.
u8 fn_80185230(Unk8048DFB8 *battler) {
    Unk8048DFA8 *trainer = fn_801BF5D8(NULL, fn_8017F05C(battler));
    if (fn_801C4374(battler, 3) == TRUE) {
        if (fn_80182848(trainer, battler, ABILITY_BLAZE) == 2 || fn_80182848(trainer, battler, ABILITY_SWARM) == 2 ||
            fn_80182848(trainer, battler, ABILITY_OVERGROW) == 2 ||
            fn_80182848(trainer, battler, ABILITY_TORRENT) == 2) {
            return 2;
        }
        if (fn_80182848(trainer, battler, ABILITY_BLAZE) == TRUE ||
            fn_80182848(trainer, battler, ABILITY_SWARM) == TRUE ||
            fn_80182848(trainer, battler, ABILITY_OVERGROW) == TRUE ||
            fn_80182848(trainer, battler, ABILITY_TORRENT) == TRUE) {
            return 1;
        }
    }
    return 0;
}

// TODO Whether damage defeats one of the battlers.
u32 fn_8018537C(Unk8048DFB8 **battlers, s32 damage) {
    for (u8 i = 0; i < 8; i++) {
        Unk8048DFB8 *battler = battlers[i];
        if (battler != NULL && damage >= fn_8017FE7C(fn_801C3AC8(battler))) {
            return 1;
        }
    }
    return 0;
}

// TODO Returns the effectiveness of a type against the attacker when the defender has that type, else 0.
u8 fn_801853F0(Unk8048DFB8 *attacker, Unk8048DFB8 *defender, u8 type) {
    u8 attackerTypes[2];
    u8 defenderTypes[2];
    if (attacker == NULL) {
        return 0;
    }
    if (defender == NULL) {
        return 0;
    }
    for (u8 i = 0; i < 2; i++) {
        attackerTypes[i] = fn_80185524(attacker, i);
        defenderTypes[i] = fn_80185524(defender, i);
    }
    if (defenderTypes[0] == type || defenderTypes[1] == type) {
        switch ((u16)BattleSystem_TypeMatchupMultiplier(type, attackerTypes[0], attackerTypes[1])) {
            case TYPE_MULTI_IMMUNE:           return TYPE_EFFECTIVENESS_NONE;
            case TYPE_MULTI_QUARTER_DAMAGE:
            case TYPE_MULTI_HALF_DAMAGE:      return TYPE_EFFECTIVENESS_NOT_VERY;
            case TYPE_MULTI_BASE_DAMAGE:      return TYPE_EFFECTIVENESS_NORMAL;
            case TYPE_MULTI_DOUBLE_DAMAGE:
            case TYPE_MULTI_QUADRUPLE_DAMAGE: return TYPE_EFFECTIVENESS_SUPER;
            default:                          return TYPE_EFFECTIVENESS_NORMAL;
        }
    }
    return 0;
}

// TODO Whether all battlers of a list act before another one.
u32 fn_80185540(Unk8048DFB8 **battlers, Unk8048DFB8 *battler) {
    if (battlers[0] == NULL && battlers[1] == NULL) {
    } else if (battlers[0] != NULL && battlers[1] != NULL) {
        if (fn_801BF6F0(NULL, battlers[0], battler, TRUE) == 1 && fn_801BF6F0(NULL, battlers[1], battler, TRUE) == 1) {
            return 1;
        }
    } else if (battlers[0] != NULL) {
        if (fn_801BF6F0(NULL, battlers[0], battler, TRUE) == 1) {
            return 1;
        }
    } else if (battlers[1] != NULL) {
        if (fn_801BF6F0(NULL, battlers[1], battler, TRUE) == 1) {
            return 1;
        }
    }
    return 0;
}

#pragma push
#pragma dont_inline off // Else the copy of an entry is a call
// TODO Takes out of a list the pairs where a given move comes first (arg4 is 1) or last.
void fn_8018563C(Unk8048DFA8 *trainer, Unk80182A74 *arg1, u8 *count, u32 move, u32 arg4) {
    int speeds[2];
    int stagedSpeeds[2];
    u8 stages[2];
    s8 k;
    Unk80182A74 *entry;
    s8 i;
    s8 j;
    u8 remove;
    for (i = 0; i < *count; i++) {
        entry = &arg1[i];
        remove = 0;
        for (j = 0; j < 2; j++) {
            speeds[j] = fn_8018028C(fn_801C3AC8(entry->battlers[j]));
            u8 stage = fn_80180DA8(entry->battlers[j]);
            stages[j] = stage;
            if (stages[j] != 6) {
                stagedSpeeds[j] = ApplyStatStage(stages[j], speeds[j]);
            } else {
                stagedSpeeds[j] = speeds[j];
            }
        }
        if (arg4 == 1) {
            if (move == entry->moves[0] && stagedSpeeds[0] < stagedSpeeds[1]) {
                remove = 1;
            } else if (move == entry->moves[1] && stagedSpeeds[0] > stagedSpeeds[1]) {
                remove = 1;
            }
        } else {
            if (move == entry->moves[0] && stagedSpeeds[0] > stagedSpeeds[1]) {
                remove = 1;
            } else if (move == entry->moves[1] && stagedSpeeds[0] < stagedSpeeds[1]) {
                remove = 1;
            }
        }
        if (remove == 1) {
            fn_80182A74(entry);
            i--;
            (*count)--;
            for (k = 0; k < *count; k++) {
                arg1[k] = arg1[k + 1];
                fn_801859DC(&arg1[k], &arg1[k + 1]);
            }
        }
    }
    for (i = *count; i < 64; i++) {
        fn_80182A74(&arg1[i]);
    }
}
#pragma pop

// TODO Makes a battler use a move.
int fn_801858D0(Unk8048DFB8 *attacker, Unk8048DFB8 *defender, u32 move, s32 moveSlot) {
    u32 battleType = fn_8017D100(lbl_8063F24C);
    if (attacker == NULL) {
        return 0;
    }
    if (defender == NULL) {
        return 0;
    }
    if (move == MOVE_NONE) {
        return 0;
    }
    if (moveSlot < 0) {
        return 0;
    }
    Unk8048DFB8 *newTarget = fn_801C2120(attacker, move, battleType, fn_8019C6C8, 1, 0, -1);
    if (newTarget != NULL) {
        defender = newTarget;
    }
    if (defender == NULL) {
        return 0;
    }
    fn_801C3CF8(attacker, defender, moveSlot);
    return 1;
}

// TODO Makes a battler switch with a member.
int fn_801859A8(Unk8048DFB8 *battler, Unk8017CE00 *member) {
    if (battler == NULL) {
        return 0;
    }
    fn_801C3B64(battler, member);
    return 1;
}

// TODO Copies a pair of moves.
int fn_801859DC(Unk80182A74 *dest, Unk80182A74 *src) {
    if (dest == NULL || src == NULL) {
        return 0;
    }
    for (u8 i = 0; i < 2; i++) {
        for (u8 j = 0; j < 2; j++) {
            dest->battlers[i] = src->battlers[i];
            dest->targets[i] = src->targets[i];
            dest->moves[i] = src->moves[i];
            dest->moveSlots[i] = src->moveSlots[i];
            dest->_16[i] = src->_16[i];
            dest->_18[i] = src->_18[i];
            dest->_1A = src->_1A;
            dest->_1C[i][j] = src->_1C[i][j];
            dest->_24[j] = src->_24[j];
        }
    }
    return 1;
}

#pragma pop
