#pragma once

#include ".unsorted/8017CC8C.hpp"
#include "ds/battle/battle_mon.hpp"

#include <revolution/types.h>

/*
 * The functions that read and change the objects of 8017CC8C.hpp, and those that call the tables of functions by the
 * effect of a move.
 */

// Value that these functions take for a slot without a move.
#define UNK_8019BEC4_NO_MOVE 468
// Another value that is not a move, tested by fn_801A60EC, fn_801C2D80 and fn_801C2DB8.
#define UNK_801C2D80_INVALID_MOVE 0xFFFF

// In Unk8048CD90::flags
#define UNK_8048CD90_ENABLED (1 << 31)

enum BattleWeather {
    BATTLE_WEATHER_NONE,
    BATTLE_WEATHER_SUNNY,
    BATTLE_WEATHER_RAINING,
    BATTLE_WEATHER_SANDSTORM,
    BATTLE_WEATHER_HAILING,
};

// What fn_801C69A0 makes of the effectiveness of a move against the types of its target.
enum TypeEffectiveness {
    TYPE_EFFECTIVENESS_NORMAL   = 0x3F,
    TYPE_EFFECTIVENESS_SUPER    = 0x41,
    TYPE_EFFECTIVENESS_NOT_VERY = 0x42,
    TYPE_EFFECTIVENESS_NONE     = 0x43,
};

// Which battlers a search takes, as seen from a given one.
enum Unk801BF2F0 {
    UNK_801BF2F0_ALL,
    UNK_801BF2F0_SAME_SIDE,
    UNK_801BF2F0_OTHER_SIDE,
    UNK_801BF2F0_ALL_BUT_SELF,
};

// The same for fn_801BFC48, fn_801BFDDC and fn_801BFF68.
enum Unk801BFC48 {
    UNK_801BFC48_ALL_BUT_SELF,
    UNK_801BFC48_SAME_SIDE,
    UNK_801BFC48_OTHER_SIDE,
};

// What fn_801C106C says of a member of a party.
enum Unk801C106C {
    UNK_801C106C_AVAILABLE,
    UNK_801C106C_UNAVAILABLE,
    UNK_801C106C_IN_BATTLE,
};

// What fn_801C0AAC looks for. The values that are not listed give NULL.
enum Unk801C0AAC {
    UNK_801C0AAC_OWN_SIDE                  = 2,
    UNK_801C0AAC_OTHER_SIDE                = 3,
    UNK_801C0AAC_FIRST_SIDE                = 4,
    UNK_801C0AAC_PARTNER_TRAINER           = 8,
    UNK_801C0AAC_FIRST_TRAINER             = 11,
    UNK_801C0AAC_OWN_SIDE_FIRST_BATTLER    = 12,
    UNK_801C0AAC_OWN_SIDE_SECOND_BATTLER   = 13,
    UNK_801C0AAC_PARTNER_BATTLER           = 14,
    UNK_801C0AAC_OTHER_SIDE_FIRST_BATTLER  = 15,
    UNK_801C0AAC_OTHER_SIDE_SECOND_BATTLER = 16,
    UNK_801C0AAC_OWN_TRAINER               = 30,
};

// size: 0x20
struct Unk8048CD90 {
    union {
        /* 0x00 */ u32 flags;
        /* 0x00 */ s32 options;
    };
    /* 0x04 */ u8 _04_7_4 : 4;
    /* 0x04 */ u8 _04_3_0 : 4;
    /* 0x05 */ u8 _05_7_4 : 4;
    /* 0x05 */ u8 _05_3_0 : 4;
    /* 0x06 */ u8 _06_7_4 : 4;
    /* 0x06 */ u8 _06_3_0 : 4;
    /* 0x07 */ u8 _07_7_4 : 4;
    /* 0x07 */ u8 _07_3_0 : 4;
    /* 0x08 */ u8 _08_7_4 : 4;
    /* 0x08 */ u8 _08_3_0 : 4;
    /* 0x09 */ u8 _unk9[0x1];
    /* 0x0A */ u8 _0A_7_4 : 4;
    /* 0x0A */ u8 _0A_3_0 : 4;
    /* 0x0B */ u8 _unkB[0x1];
    /* 0x0C */ u8 _0C;
    /* 0x0D */ u8 _0D;
    /* 0x0E */ u8 _0E;
    /* 0x0F */ u8 _0F;
    /* 0x10 */ u8 _10;
    /* 0x11 */ u8 _11;
    /* 0x12 */ u8 _12;
    /* 0x13 */ u8 _13;
    /* 0x14 */ u8 _14[2];
    /* 0x16 */ u8 _16[2];
    /* 0x18 */ u16 _18[2];
    /* 0x1C */ u8 _1C[2];
    /* 0x1E */ u8 _1E;
};

// The score of a move, or the damage it does to a battler
typedef s32 (*Unk801C6798)(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
// Whether a move can work against a battler
typedef u32 (*Unk801C67D8)(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
// The damage a move does to a member of a party that is not in battle
typedef s32 (*Unk801C6858)(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
// Called for the battlers in turn, until it returns FALSE
typedef BOOL (*Unk801BFAE0)(Unk8048DFB8 *battler, u32 battleType, void *arg);
typedef BOOL (*Unk801C0420)(Unk8048DFA8 *trainer, u32 battleType, void *arg);
// Chooses the target of a move
typedef Unk8048DFB8 *(*Unk801C2120)(Unk8048DFB8 *attacker, u32 move, u32 battleType);
// Changes the power or the type of the move the attacker is about to use
typedef void (*Unk801C256C)(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker);

void fn_801BF200(Unk8048DFB8 **battlers);
s16 fn_801BF228(Unk8048DFB8 **battlers, Unk8048DFB8 *battler);
u16 fn_801BF2F0(Unk8063F248 *field, Unk8048DFB8 **battlers, u32 onlyActive, u32 relation, Unk8048DFB8 *battler);
Unk8017CDD8 *fn_801BF47C(Unk8063F248 *field, u16 side);
u8 fn_801BF4C0(Unk8063F248 *field, u32 checkAbilities);
Unk8048DFA8 *fn_801BF5D8(Unk8063F248 *field, Unk8017CE00 *member);
Unk8048DFA8 *fn_801BF694(Unk8063F248 *field, Unk8048DFB8 *battler);
u32 fn_801BF6F0(Unk8063F248 *field, Unk8048DFB8 *battler1, Unk8048DFB8 *battler2, BOOL useMoves);
void fn_801BF868(Unk8063F248 *field, Unk8048DFB8 **battlers, u16 count, BOOL arg3);
BOOL fn_801BF9AC(Unk8048DFB8 *arg0, Unk8048DFB8 *arg1);
Unk8048DFB8 *fn_801BFA6C(Unk8063F248 *field, u16 side, u16 trainer, u16 battler);
BOOL fn_801BFAE0(Unk8063F248 *field, Unk801BFAE0 callback, void *arg, u32 onlyActive);
BOOL fn_801BFC40(Unk8048DFB8 *battler, u32 battleType, void *arg);
u16 fn_801BFC48(Unk8063F248 *field, u32 ability, u32 relation, Unk8048DFB8 *reference);
BOOL fn_801BFC94(Unk8048DFB8 *battler, u32 battleType, void *arg);
Unk8048DFB8 *fn_801BFDDC(Unk8063F248 *field, u32 ability, BOOL onlyActive, u32 relation, Unk8048DFB8 *reference);
BOOL fn_801BFE24(Unk8048DFB8 *battler, u32 battleType, void *arg);
u16 fn_801BFF68(Unk8063F248 *field, u32 relation, Unk8048DFB8 *reference, BOOL onlyActive);
u8 fn_801BFFB4(Unk8063F248 *field, Unk8048DFB8 *battler, Unk8048DFB8 **arg2);
BOOL fn_801C0168(Unk8048DFB8 *battler, u32 battleType, void *arg);
u32 fn_801C0228(Unk8063F248 *field, Unk8048DFB8 *battler, u32 move);
u16 fn_801C0278(Unk8063F248 *field, u32 onlyActive, u32 relation, Unk8048DFB8 *battler, Unk8048DFB8 **battlers);
BOOL fn_801C02D8(Unk8048DFB8 *battler, u32 battleType, void *arg);
u16 fn_801C03A0(Unk8063F248 *field, Unk8048DFA8 *trainer, Unk8048DFB8 **battlers, BOOL own, BOOL onlyActive);
void fn_801C0420(Unk8063F248 *field, Unk801C0420 callback, void *arg, u32 arg3);
BOOL fn_801C04E4(Unk8048DFA8 *trainer, u32 battleType, void *arg);
u16 fn_801C05F0(Unk8063F248 *field, Unk8048DFA8 *trainer, Unk8017CE00 **members, BOOL own, BOOL onlyAlive);
u32 fn_801C06CC(Unk8063F248 *field, Unk8048DFA8 *trainer, BOOL own, BOOL onlyActive, u32 move, Unk8048DFB8 *target);
Unk8048DFB8 *fn_801C075C(Unk8063F248 *field, u32 onlyActive, u32 relation, Unk8048DFB8 *battler);
u32 fn_801C083C(Unk8063F248 *field);
u8 fn_801C0860(Unk8063F248 *field);
u32 fn_801C087C(Unk8063F248 *field);
u32 fn_801C08A0(Unk8063F248 *field);
Unk8017CDD8 *fn_801C08C8(Unk8063F248 *field, u16 side);
BOOL fn_801C090C(Unk8017CDD8 *side);
Unk8048DFA8 *fn_801C0978(Unk8017CDD8 *side, u16 trainer);
u16 fn_801C09BC(Unk8017CDD8 *side, u32 trainerCount, u32 partySize, u32 battlerCount);
u32 fn_801C0A4C(Unk8017CDD8 *side, u32 sideConditionsMask);
u16 fn_801C0A64(Unk8017CDD8 *side);
Unk8048DFA8 *fn_801C0A7C(Unk8017CDD8 *side, u16 trainer);
void *fn_801C0AAC(u32 kind, void *object);
void *fn_801C0DD0(u32 kind, u32 battleType);
BOOL fn_801C0E2C(Unk8048DFA8 *trainer);
Unk8017CE00 *fn_801C0E98(Unk8048DFA8 *trainer, Unk8017DB9C *mon);
Unk8017CE00 *fn_801C0F38(Unk8048DFA8 *trainer, u16 partySlot);
Unk8048DFB8 *fn_801C0F7C(Unk8048DFA8 *trainer, u16 battler);
Unk8048DFB8 *fn_801C0FC0(Unk8048DFA8 *trainer, Unk8017CE00 *member);
u8 fn_801C106C(Unk8048DFA8 *trainer, Unk8017CE00 *member);
Unk8017CE00 *fn_801C116C(Unk8048DFA8 *trainer, u16 *partySlot);
u16 fn_801C121C(Unk8048DFA8 *trainer, Unk8017CE00 **members);
Unk8048DFB8 *fn_801C12B0(Unk8048DFA8 *trainer, u16 battler);
u32 fn_801C133C(Unk8048DFA8 *trainer, void *object, u32 battleType);
u16 fn_801C15A8(Unk8048DFA8 *trainer, u32 partySize, u32 battlerCount);
u8 fn_801C1688(u32 arg0, u32 arg1);
u32 fn_801C16A0();
u32 fn_801C16C4();
u32 fn_801C16E8();
u32 fn_801C170C();
u32 fn_801C1730();
u32 fn_801C1754();
u32 fn_801C1778();
u32 fn_801C179C();
u32 fn_801C17C0();
u32 fn_801C17E4();
u32 fn_801C1808();
u32 fn_801C182C();
u32 fn_801C1850();
u32 fn_801C1874();
u32 fn_801C1898();
u8 fn_801C18BC();
u8 fn_801C18E4();
u8 fn_801C190C();
u8 fn_801C1934();
u8 fn_801C195C();
u8 fn_801C1984();
u8 fn_801C19AC();
u8 fn_801C19D4();
u8 fn_801C19F8();
u8 fn_801C1A1C();
u8 fn_801C1A40();
u8 fn_801C1A64();
u8 fn_801C1A88();
u8 fn_801C1AAC();
u8 fn_801C1AD0(u32 arg0);
u8 fn_801C1AF8(u32 arg0);
u8 fn_801C1B20(u8 arg0);
u8 fn_801C1B50(u32 arg0);
u8 fn_801C1B78();
u16 fn_801C1B9C(Unk8048DFA8 *trainer);
Unk8017CE00 *fn_801C1BC0(Unk8048DFA8 *trainer, u16 partySlot);
Unk8048DFB8 *fn_801C1C00(Unk8048DFA8 *trainer, u16 battler);
u16 fn_801C1C40(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u8 moveSlot);
u16 fn_801C1D10(Unk8048DFA8 *trainer, Unk8017CE00 *member, u8 arg2);
u8 fn_801C1E04(Unk8048DFA8 *trainer, Unk8048DFB8 *battler);
u16 fn_801C1EB0(Unk8048DFA8 *trainer, Unk8017CE00 *member);
void fn_801C1F90(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u8 arg2);
void fn_801C2040(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u16 ability);
u8 fn_801C20F0();
Unk8048DFB8 *fn_801C2120(
    Unk8048DFB8 *attacker, u32 move, u32 battleType, Unk801C2120 chooser, u32 arg4, u32 checkAbilities, s8 range);
u32 fn_801C2418(u32 move);
u32 fn_801C2474(u32 move);
s32 fn_801C24B4(u32 move, u16 species, u16 level, u16 defenderSpecies, u8 defenderLevel);
s32 fn_801C256C(Unk8048DFA8 *trainer,
                u32 move,
                Unk8048DFB8 *attacker,
                Unk8048DFB8 *defender,
                BOOL critical,
                Unk801C256C callback,
                u32 arg6);
s32 fn_801C297C(Unk8048DFA8 *trainer,
                u32 move,
                Unk8048DFB8 *attacker,
                Unk8017CE00 *member,
                BOOL critical,
                Unk801C256C callback,
                u32 arg6);
s32 fn_801C2984(Unk8048DFB8 *attacker, Unk8017CE00 *member, Unk8017CDD8 *side, u32 move, u16 power, u8 type);
s32 fn_801C298C(Unk8048DFB8 *attacker, Unk8048DFB8 *defender, Unk8017CDD8 *side, u32 move, u16 power, u8 type);
s8 fn_801C2994(u32 arg0);
u32 fn_801C29EC(Unk8048DFB8 *battler, s32 *types);
int fn_801C2B04(Unk8048DFA8 *trainer, u16 *moves, u32 count, Unk8048DFB8 *battler);
BOOL fn_801C2CDC(u32 move);
BOOL fn_801C2D3C(u16 move);
BOOL fn_801C2D80(u32 move);
BOOL fn_801C2DB8(u32 move);
BOOL fn_801C2DE8(u16 item);
u16 fn_801C2E3C(Unk8048DFB8 *battler);
void fn_801C2F30(Unk8048DFB8 *battler, u8 ability);
u8 fn_801C2F40(Unk8048DFB8 *battler, u32 typeIdx);
void fn_801C2F5C(Unk8048DFB8 *battler, u8 typeIdx, u8 type);
u32 fn_801C2F70(Unk8048DFB8 *battler, u8 type);
void fn_801C2FDC(Unk8017CE00 *member);
void fn_801C3104(Unk8048DFB8 *battler);
void fn_801C3218(Unk8048DFB8 *battler);
void fn_801C32EC(Unk8048DFB8 *battler);
BOOL fn_801C3620(Unk8017CE00 *member);
void fn_801C36D4(Unk8048DFB8 *battler, Unk8017CE00 *member);
BOOL fn_801C37C4(Unk8048DFB8 *battler);
BOOL fn_801C384C(Unk8017CE00 *member);
u32 fn_801C38C0(Unk8048DFB8 *battler);
Unk8048DFB8 *fn_801C395C(Unk8048DFB8 *attacker, u32 move, u32 battleType);
u32 fn_801C39A8(Unk8048DFB8 *battler, BOOL arg1);
Unk8017DB9C *fn_801C3AA4(Unk8017CE00 *member);
Unk8017DB9C *fn_801C3AC8(Unk8048DFB8 *battler);
void fn_801C3AEC();
int fn_801C3AF0(Unk8048DFB8 *battler);
u16 fn_801C3B34(Unk8048DFB8 *battler);
u16 fn_801C3B60(Unk8048DFB8 *battler);
void fn_801C3B64(Unk8048DFB8 *battler, Unk8017CE00 *member);
void fn_801C3CF8(Unk8048DFB8 *attacker, Unk8048DFB8 *defender, s8 moveSlot);
u32 fn_801C3E94(Unk8048DFB8 *battler, s32 move, Unk8048DFB8 *target);
u32 fn_801C3FD4(Unk8017CE00 *member, Unk8048DFB8 *battler);
u32 fn_801C4000(Unk8048DFB8 *battler, u32 arg1, u8 weather, u8 arg3);
u16 fn_801C4150(Unk8017CE00 *member);
u16 fn_801C4184(Unk8017CE00 *member);
u16 fn_801C41F0(Unk8017CE00 *member);
u16 fn_801C4260(Unk8048DFB8 *battler);
u16 fn_801C4278(Unk8048DFB8 *battler);
u16 fn_801C4290(Unk8048DFB8 *battler);
u8 fn_801C42A8(Unk8017CE00 *member);
u16 fn_801C42E8(Unk8017CE00 *member);
u16 fn_801C4328(Unk8048DFB8 *battler);
u32 fn_801C4340(Unk8048DFB8 *battler);
u32 fn_801C4374(Unk8048DFB8 *battler, s32 divisor);
u16 fn_801C43B8(Unk8048DFB8 *battler, s32 divisor);
u16 fn_801C43FC(Unk8048DFB8 *battler, s32 divisor);
int fn_801C4470(Unk8048DFB8 *battler);
BOOL fn_801C44A4(Unk8048DFB8 *battler);
BOOL fn_801C4510(Unk8048DFB8 *arg0, Unk8048DFB8 *arg1);
u32 fn_801C45C8(Unk8017CE00 *member, u32 arg1);
u8 fn_801C45CC(Unk8017CE00 *member);
u8 fn_801C4600(Unk8048DFB8 *battler);
s32 fn_801C4618(Unk8048DFB8 *battler);
u32 fn_801C46C0(Unk8048DFB8 *battler, u16 *moves);
u32 fn_801C47A0(Unk8048DFB8 *battler);
u8 fn_801C4858(Unk8048DFB8 *battler, u16 moveSlot, u32 arg2, u16 *arg3);
u32 fn_801C4B2C(Unk8048DFB8 *battler, u16 *moveSlots);
u32 fn_801C4C70(Unk8048DFB8 *battler);
u8 fn_801C4D0C(Unk8048DFB8 *battler, BOOL arg1);
void fn_801C4E9C(Unk8017DB9C *dest, const Unk8017DB9C *src);
void fn_801C5048(Unk8048DFB8 *dest, const Unk8048DFB8 *src);
BOOL fn_801C54C8(void *arg0);
u32 fn_801C54D0(u32 arg0, u32 arg1);
u32 fn_801C5504(u32 arg0, u32 arg1);
void fn_801C5508(Unk8017DB9C *mon, u16 moveSlot);
void fn_801C55A0(Unk8017DB9C *mon, u32 count);
void fn_801C5608(Unk8017DB9C *mon);
void fn_801C562C(Unk8017DB9C *mon);
u16 fn_801C59C4(Unk8017DB9C *mon);
BOOL fn_801C5A60(Unk8017DB9C *mon);
u8 fn_801C5AC0(Unk8017DB9C *mon, u16 moveSlot);
void fn_801C5B4C();
u32 fn_801C5B50(Unk8017DB9C *mon, u16 moveSlot);
s32 fn_801C5BFC(Unk8017DB9C *mon, u32 move);
BOOL fn_801C5CC4(Unk8017DB9C *mon);
s8 fn_801C5D88(Unk8017DB9C *mon);
u8 fn_801C5E08(Unk8017DB9C *mon, u32 personality);
u8 fn_801C5E98(Unk8017DB9C *mon);
void fn_801C5EBC();
u16 fn_801C5EC0(Unk8017DB9C *mon, u16 item, BOOL give);
u16 fn_801C5F28(Unk8017DB9C *mon);
u16 fn_801C5F40(Unk8017DB9C *mon);
u32 fn_801C5F84(Unk8017DB9C *mon);
u32 fn_801C5FC8(Unk8017DB9C *mon);
u32 fn_801C6068(Unk8017DB9C *mon, s32 divisor);
u16 fn_801C60E8(Unk8017DB9C *mon, s32 divisor);
u16 fn_801C614C(Unk8017DB9C *mon, s32 divisor, u16 arg2);
int fn_801C6188(Unk8017DB9C *mon);
u32 fn_801C61E8(Unk8017DB9C *mon, u32 statusMask);
BOOL fn_801C6210(u32 arg0, u16 species);
void fn_801C6270(Unk8017DB9C *mon, u16 *power, u8 *type);
void fn_801C6474(Unk8019DE78 *arg0);
void fn_801C64B0(Unk8019DE78 *arg0);
u8 fn_801C655C(u32 move, s32 ppUps);
u32 fn_801C65B4(u32 move, u32 arg1);
u8 fn_801C6650(u32 move);
u8 fn_801C6664(u32 move);
s8 fn_801C6678(u32 move);
int fn_801C66AC(u32 move);
u8 fn_801C66E0(u32 move);
s16 fn_801C66F4(u32 move);
u16 fn_801C6728(u32 move);
u8 fn_801C673C(u32 move);
u32 fn_801C6750(u32 move);
u8 fn_801C6780(u32 move, u32 arg1);
Unk801C6798 fn_801C6798(u32 move);
Unk801C67D8 fn_801C67D8(u32 move);
Unk801C6798 fn_801C6818(u32 move);
Unk801C6858 fn_801C6858(u32 move);
u16 fn_801C6898(Unk8019DE78 *arg0);
u16 fn_801C68B0(Unk8019DE78 *arg0);
u16 fn_801C68C8(Unk8019DE78 *arg0);
void fn_801C68E0(Unk8019DE78 *arg0, s8 arg1);
void fn_801C68F0(Unk8019DE78 *arg0, u16 move);
void fn_801C6900(Unk8019DE78 *arg0, u16 arg1);
void fn_801C6910(Unk8019DE78 *arg0, u16 arg1);
void fn_801C6920(Unk8019DE78 *arg0, u8 arg1);
void fn_801C6930(Unk8019DE78 *arg0, u8 arg1);
void fn_801C6940(Unk8019DE78 *arg0, s32 arg1);
void fn_801C6950(Unk8019DE78 *arg0, s32 arg1);
void fn_801C6960(Unk8019DE78 *arg0, u16 power);
void fn_801C6970(Unk8019DE78 *arg0, u16 type);
void fn_801C6980(Unk8019DE78 *arg0, u8 arg1);
void fn_801C6990(Unk8019DE78 *arg0, u8 arg1);
u16 fn_801C69A0(u8 moveType, u16 *types, u16 count);
int fn_801C6A48(u32 type, u32 arg1, u32 arg2);

// TODO fn_8017D100 does the same.
inline u32 Unk8063F24C_GetBattleType(Unk8063F24C *arg0) {
    if (arg0 == NULL) {
        return 0;
    }
    return arg0->battleType;
}

// TODO fn_8017EBB0 does the same.
inline u32 Unk8048DFB8_GetVolatileStatus(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->volatileStatus;
}
