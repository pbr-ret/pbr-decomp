#pragma once

#include ".unsorted/8017CC8C.hpp"
#include "ds/battle/battle_context.hpp"
#include "ds/battle/battle_mon.hpp"

#include <revolution/types.h>

/*
 * The score of a move, the damage it does and whether it can work, each through a table of functions, then the
 * functions that read and change the objects of 8017CC8C.hpp.
 */

// Value that the functions of this unit take for a slot without a move.
#define UNK_8019BEC4_NO_MOVE 468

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

s32 fn_8019BEC4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
BOOL fn_8019BF4C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_8019C0D4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019C308(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender, u32 allTargets);
s32 fn_8019C4E8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member, u32 allTargets);
Unk8048DFB8 *fn_8019C6C8(Unk8048DFB8 *attacker, u32 move, u32 battleType);
u8 fn_8019C6D0(Unk8048DFB8 *battler);
int fn_8019C6E8(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u32 battleType);
s32 fn_8019D8E4(Unk8048DFA8 *trainer, u32 move, Unk8048DFB8 *attacker, Unk8048DFB8 *defender);
s32 fn_8019D908(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019D910(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019D978(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019D980(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019D984(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019D994(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019D998(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019D99C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019D9A0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019D9B0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019D9C0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019D9C8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019D9D0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019D9D8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019D9E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019D9E8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019D9EC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019D9F4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019D9FC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DA04(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DA0C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DA14(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DA1C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DA24(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DA34(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DA3C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DA6C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DA74(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DA78(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DAA0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DAA8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DAAC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DAB4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DAB8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DAE0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DB08(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DB18(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DB28(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DB30(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DB98(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DB9C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DBCC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DBD0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DBD8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DBE0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DBE4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DBEC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DBF4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DBFC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DC04(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DC0C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DC14(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DC1C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DC24(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DC2C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DC34(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DC3C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DC44(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DC4C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DC54(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DC58(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DC5C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DC60(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DC64(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DC68(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DC6C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DC7C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DC80(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DCB0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DCB4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DCBC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DCC0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DCC8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DCD0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DCD8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DCE0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DCE8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DCF0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DD14(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DD38(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DD40(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DD48(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DDA4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DDB4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DDBC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DDC4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DDCC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DDD4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
void fn_8019DDFC(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker);
s32 fn_8019DE90(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DEB0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DEB8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DF24(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019DF2C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
void fn_8019DF30(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker);
void fn_8019DF5C(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker);
void fn_8019DF88(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker);
s32 fn_8019DFB4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E060(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E064(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E06C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E074(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E07C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E084(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E08C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E094(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E09C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E0A4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E0AC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
void fn_8019E0B4(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker);
s32 fn_8019E124(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E144(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E14C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E15C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
void fn_8019E164(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker);
s32 fn_8019E1D0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
void fn_8019E1F0(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker);
s32 fn_8019E21C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
void fn_8019E23C(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker);
s32 fn_8019E2AC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E2CC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E2D4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
void fn_8019E2D8(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker);
s32 fn_8019E304(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E324(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E32C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E33C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E340(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E348(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E3E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E3E4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
void fn_8019E3E8(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker);
s32 fn_8019E450(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E470(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E478(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E480(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E484(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E488(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E48C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E494(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E49C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E4A4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E4B4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E510(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E56C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E618(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E674(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E6D0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E6E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E6E4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E6EC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E7C4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E7D4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E7DC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E804(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E80C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E81C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E824(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E8BC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E944(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E94C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E954(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E95C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E964(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E96C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E9CC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019E9D0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EA2C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EA34(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EAD4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EADC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EAE4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EAEC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EAF4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EAFC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EB04(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EB0C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EB14(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EB18(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EB20(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EB28(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EB38(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EB48(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EB50(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EB54(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
void fn_8019EBB8(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker);
s32 fn_8019EC48(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EC68(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EC70(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EC78(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EC80(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EC88(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
void fn_8019EC90(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker);
s32 fn_8019ED0C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019ED2C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019ED30(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019ED34(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019ED3C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019ED40(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019ED48(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
void fn_8019ED4C(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker);
s32 fn_8019EDE0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EE5C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EE60(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EE68(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EE70(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EE74(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EE7C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EE80(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EE88(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EE90(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EE98(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EEA0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EEA8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EEB0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EEB4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EF10(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EF20(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EF30(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EF38(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EF48(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EF58(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EF68(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EF78(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EF80(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EF88(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EF98(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EFA8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EFB8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EFC8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EFD8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EFE0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EFF0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019EFF8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019F008(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019F010(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019F020(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019F028(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019F030(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019F038(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019F040(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019F048(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019F050(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019F058(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019F068(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019F078(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019F080(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019F090(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019F098(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019F0A0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019F0A8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019F0B0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019F0C0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019F0D0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019F0E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019F0F0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019F100(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019F108(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019F110(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019F120(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019F128(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019F138(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019F148(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019F150(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019F158(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019F160(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019F170(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019F180(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019F190(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019F198(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019F1A8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019F1B8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019F1C8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019F1D8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019F1E8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_8019F1F8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F200(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F21C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F224(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F240(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F25C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F278(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F294(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F2B0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F2CC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F2E8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F2F0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F2F8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F300(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F308(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F310(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F32C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F334(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F33C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F344(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F34C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F354(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F35C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F364(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F380(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F388(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F3C4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F3CC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F3E8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F410(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F418(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F434(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F43C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F458(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F480(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F4AC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F4C8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F4E4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F4EC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F508(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F524(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F560(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F57C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F584(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F58C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F5A8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F5B0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F5B8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F5C0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F5C8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F5D0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F5D8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F5E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F5E8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F5F0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F5F8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F600(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F608(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F610(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F618(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F634(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F650(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F66C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F688(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F6A4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F6C0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F6DC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F6F8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F734(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F750(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F758(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F774(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F77C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F784(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F78C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F794(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F79C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F7A4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F7C8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F7EC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F7F4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F7FC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F854(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F870(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F878(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F880(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F888(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F890(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
void fn_8019F8BC(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker);
s32 fn_8019F938(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F958(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F960(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F9DC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019F9E4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
void fn_8019FA00(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker);
void fn_8019FA2C(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker);
void fn_8019FA58(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker);
s32 fn_8019FA84(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019FB30(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019FB4C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019FB54(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019FB5C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019FB64(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019FB6C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019FB74(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019FB7C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019FB84(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019FB8C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019FB94(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
void fn_8019FB9C(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker);
s32 fn_8019FC0C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019FC2C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019FC34(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019FC50(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
void fn_8019FC58(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker);
s32 fn_8019FCC4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
void fn_8019FCE4(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker);
s32 fn_8019FD10(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
void fn_8019FD30(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker);
s32 fn_8019FDA0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019FDC0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019FDC8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
void fn_8019FDE4(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker);
s32 fn_8019FE10(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019FE30(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019FE38(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019FE74(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019FE90(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019FE98(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019FF30(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019FF34(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
void fn_8019FF38(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker);
s32 fn_8019FFA0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019FFC0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019FFC8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019FFD0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_8019FFEC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0008(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0024(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A002C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0034(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A003C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0058(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0074(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0090(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A013C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0158(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0174(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0190(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A01AC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A01B4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A028C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A02A8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A02B0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A02D8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A02E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A02FC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0304(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0388(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0410(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0418(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0420(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0428(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0430(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0438(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A04A4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A04C0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A04DC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A04E4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0584(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A058C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0594(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A059C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A05A4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A05AC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A05B4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A05BC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A05C4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A05E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A05E8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A05F0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A060C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0628(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0630(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A064C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
void fn_801A06AC(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker);
s32 fn_801A073C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A075C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0764(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A076C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0774(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A077C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
void fn_801A0784(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker);
s32 fn_801A0800(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0820(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A083C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0858(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0860(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A087C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0884(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
void fn_801A08A0(Unk8048DFA8 *trainer, Unk8048DFB8 *arg1, Unk8048DFB8 *attacker);
s32 fn_801A0934(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A09B0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A09CC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A09D4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A09DC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A09F8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0A00(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0A1C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0A24(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0A2C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0A34(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0A3C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0A44(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0A4C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0A54(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0A5C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0A64(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0A6C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0A74(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0A7C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0A84(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0A8C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0A94(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0A9C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0AA4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0AAC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0AB4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0ABC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0AC4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0ACC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0AD4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0ADC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0AE4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0AEC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0AF4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0AFC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0B04(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0B0C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0B14(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0B1C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0B24(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0B2C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0B34(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0B3C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0B44(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0B4C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0B54(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0B5C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0B64(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0B6C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0B74(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0B7C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0B84(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0B8C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0B94(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0B9C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0BA4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0BAC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0BB4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0BBC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0BC4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0BCC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0BD4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0BDC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0BE4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0BEC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0BF4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0BFC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0C04(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0C0C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0C14(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0C1C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0C24(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0C2C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8017CE00 *member);
s32 fn_801A0C34(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender, u32 effectMask);
BOOL fn_801A1040(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u32 statusMask);
u32 fn_801A11B8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A11C0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A1270(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A13DC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A13E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A13E4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A13E8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A13EC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A13F0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A14DC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A1604(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A16AC(
    Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, Unk8048DFB8 *defender, u32 move, u32 arg4, u32 arg5, u32 arg6);
u32 fn_801A17D8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A17F4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A1810(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A182C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A1848(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A184C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A1868(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A1884(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A18A0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A18BC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A18D8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A18E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A18E4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A18E8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A19C0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A19C4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A19F0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A19F4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A1A2C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A1C30(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A1C34(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A1C80(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A1C84(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A1D50(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A1E50(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A1E54(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A1E58(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A1E5C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A1E60(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A1E64(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A1E68(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A1E6C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A1EB8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A1EE4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A1EE8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A2000(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A201C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A2038(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A2054(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A2070(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A208C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A20E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A20FC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A2118(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A2134(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A2150(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A219C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A23A0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A2554(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A2558(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A255C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A2560(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A2564(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A2568(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A256C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A2570(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A2574(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A2578(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A257C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A25D8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A25DC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A25E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A277C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A2784(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A2840(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A2848(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A295C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A2960(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A2964(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A2968(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A2A94(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A2AF8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A2C00(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A2C08(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A2C6C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A2DB8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A2ED4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A2F5C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A2F60(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A3084(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A3088(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A3154(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A3158(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A315C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A3160(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A31C4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A326C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A3288(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A3410(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A3418(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A349C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A34CC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A3578(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A35B4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A35B8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A35BC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A36F8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A36FC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A3818(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A381C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A3820(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A3824(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A3870(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A3874(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A3878(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A387C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A38B4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A3938(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A393C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A3940(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker);
u32 fn_801A3978(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A397C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A3980(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A3984(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A3A34(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A3A70(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A3AAC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A3AB0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A3AB4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A3AB8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A3B24(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A3B2C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A3B30(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A3B34(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A3B38(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A3B3C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A3B8C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A3B90(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A3B94(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A3B98(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A3B9C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A3BA4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A3BD4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A3BD8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A3C1C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A3C54(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A3D04(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A3D08(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A3D70(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A3E48(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A3EAC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A3EE8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A3F48(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A4080(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A4210(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A4320(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A4324(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A4328(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A432C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A4334(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A43D0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A43D8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A4440(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A44F8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A45D4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A464C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A46B8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A46F0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A471C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A4720(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A4728(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A479C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A47A0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A47A4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A48F8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A48FC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A49E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A49E4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A4A88(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A4B0C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A4B38(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A4B64(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A4B6C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A4B70(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A4B74(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A4B78(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A4C90(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A4C94(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A4CC0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A4CC4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A4DB8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A4DBC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A4E84(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A4F50(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A4F54(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A5020(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A5024(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A5050(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A511C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A51E8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A5264(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A529C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A52CC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A52D4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A52D8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A52DC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A52E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A5324(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A5328(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A5370(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A5374(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A5378(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A5408(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A540C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A5410(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A5414(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A5418(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A541C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A5420(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A544C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A547C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A54AC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A54B0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A54DC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A54E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A54E8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A54F0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A553C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A5540(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A55E4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A55EC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A55F4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A55F8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A569C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A5714(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A5718(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A579C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A57A0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A57CC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A5800(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A5804(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A5808(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A580C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A5810(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A5814(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A5818(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A581C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A5820(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A5824(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A5828(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A582C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A5830(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A59E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A5A2C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A5A30(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A5A34(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A5A38(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A5A3C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A5A40(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A5A44(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A5A48(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A5A4C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A5A50(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801A5A54(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u32 minStage, u32 maxStage);
s32 fn_801A5B34(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801A5BD8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801A5C38(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801A5D5C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801A5EDC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801A6044(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801A60E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801A60EC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801A61EC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801A6284(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801A6544(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801A66E4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801A678C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801A6898(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801A6960(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801A6DA4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801A7290(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801A76A0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801A7814(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801A7A10(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801A7F50(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801A81DC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801A83D8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801A8568(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801A86C4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801A8868(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801A8A8C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801A8C40(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801A8EFC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801A9040(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801A919C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801A94C8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801A97C4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801A991C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801A9B50(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801A9DC0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801AA038(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801AA2FC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
u32 fn_801AA548(Unk8017CE00 *member);
s32 fn_801AA57C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801AA770(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801AAB48(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801AAD20(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801AAE50(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801AAEF0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801AB120(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801AB39C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801AB5A0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801AB724(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801AB820(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801AB8F8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801AB9AC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801ABA9C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801ABB68(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801ABC34(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801ABCD8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801ABDA4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801ABE1C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801ABEF0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801ABF6C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801ABFDC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801AC0E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801AC504(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801AC590(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801AC6B4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801AC78C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801AC900(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801ACB94(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801ACEFC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801AD27C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801AD604(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801AD9E4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801ADB90(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801ADC98(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801ADE20(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801ADF78(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801ADFB0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801AE0CC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801AE8B4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801AE8C0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801AEAAC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801AEC80(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801AED4C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801AEE94(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801AF020(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801AF164(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801AF28C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801AF3BC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801AF4CC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801AF5E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801AF834(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801AF9A0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801AF9F4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801AFC80(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801AFE8C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B0098(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B0238(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B0370(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B0594(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B07F4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B0BB0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B0D44(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s8 fn_801B0F30(Unk8048DFA8 *trainer, Unk8048DFB8 *battler);
s32 fn_801B0FAC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
BOOL fn_801B1318(Unk8048DFA8 *trainer, Unk8048DFB8 **battlers, u32 count, u32 minStage, u32 maxStage);
s32 fn_801B139C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B15E0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B173C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B1944(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B1A38(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B1C5C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B21B8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B2280(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B22EC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B24A0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B27BC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B2854(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B29DC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B2C28(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B3804(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B39C4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B3EA4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B4094(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B4288(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B4548(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B473C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B492C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B4B44(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B4D60(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B4F78(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B5260(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B5478(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B5608(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B57A8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B5878(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B5B28(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B5DA8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B5FA4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B61A0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B61F0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B629C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B6370(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B6494(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B66C4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B696C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B6A48(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B6BC0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B70D8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B71FC(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B7288(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B733C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B7494(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B75C0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B76C4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B78E4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B79F0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B7C08(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B7DA0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B7E34(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B7F10(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B8074(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B8114(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B8354(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B84D8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B8A04(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B8C64(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B8E14(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B8FD4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B91C4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B9464(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B96D4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B9B80(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801B9F94(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801BA3C4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801BA634(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801BA82C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801BB1E8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801BBB10(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801BBDC4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801BBFD0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801BC158(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801BC524(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801BCB1C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801BCBF0(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801BCD60(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801BCEF8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801BD134(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801BD37C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801BD810(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801BDB48(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801BDC24(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801BDF38(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801BE174(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801BE324(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801BE488(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801BE9A4(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801BEC5C(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801BED64(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801BEFC8(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801BF040(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
s32 fn_801BF114(Unk8048DFA8 *trainer, Unk8048DFB8 *attacker, u32 move, Unk8048DFB8 *defender);
void fn_801BF200(Unk8048DFB8 **battlers);
s16 fn_801BF228(Unk8048DFB8 **battlers, Unk8048DFB8 *battler);
u16 fn_801BF2F0(Unk8063F248 *field, Unk8048DFB8 **battlers, u32 onlyActive, u32 arg3, Unk8048DFB8 *battler);
Unk8017CDD8 *fn_801BF47C(Unk8063F248 *field, u16 side);
u8 fn_801BF4C0(Unk8063F248 *field, u32 checkAbilities);
Unk8048DFA8 *fn_801BF5D8(Unk8063F248 *field, Unk8017CE00 *member);
Unk8048DFA8 *fn_801BF694(Unk8063F248 *field, Unk8048DFB8 *battler);
u32 fn_801BF6F0(Unk8063F248 *field, Unk8048DFB8 *arg1, Unk8048DFB8 *arg2, BOOL arg3);
void fn_801BF868(Unk8063F248 *field, Unk8048DFB8 **battlers, u16 count, BOOL arg3);
BOOL fn_801BF9AC(Unk8048DFB8 *arg0, Unk8048DFB8 *arg1);
Unk8048DFB8 *fn_801BFA6C(Unk8063F248 *field, u16 side, u16 trainer, u16 battler);
BOOL fn_801BFAE0(Unk8063F248 *field, Unk801BFAE0 callback, void *arg, u32 onlyActive);
BOOL fn_801BFC40(Unk8048DFB8 *battler, u32 battleType, void *arg);
u16 fn_801BFC48(Unk8063F248 *field, u32 ability, u32 arg2, Unk8048DFB8 *arg3);
BOOL fn_801BFC94(Unk8048DFB8 *battler, u32 battleType, void *arg);
Unk8048DFB8 *fn_801BFDDC(Unk8063F248 *field, u32 ability, BOOL onlyActive, u32 arg3, Unk8048DFB8 *arg4);
BOOL fn_801BFE24(Unk8048DFB8 *battler, u32 battleType, void *arg);
u16 fn_801BFF68(Unk8063F248 *field, u32 arg1, Unk8048DFB8 *arg2, BOOL onlyActive);
u8 fn_801BFFB4(Unk8063F248 *field, Unk8048DFB8 *battler, Unk8048DFB8 **arg2);
BOOL fn_801C0168(Unk8048DFB8 *battler, u32 battleType, void *arg);
u32 fn_801C0228(Unk8063F248 *field, Unk8048DFB8 *battler, u32 move);
u16 fn_801C0278(Unk8063F248 *field, u32 onlyActive, u32 arg2, Unk8048DFB8 *arg3, Unk8048DFB8 **battlers);
BOOL fn_801C02D8(Unk8048DFB8 *battler, u32 battleType, void *arg);
u16 fn_801C03A0(Unk8063F248 *field, Unk8048DFA8 *trainer, Unk8048DFB8 **battlers, BOOL own, BOOL onlyActive);
void fn_801C0420(Unk8063F248 *field, Unk801C0420 callback, void *arg, u32 arg3);
BOOL fn_801C04E4(Unk8048DFA8 *trainer, u32 battleType, void *arg);
u16 fn_801C05F0(Unk8063F248 *field, Unk8048DFA8 *trainer, Unk8017CE00 **members, BOOL own, BOOL onlyAlive);
u32 fn_801C06CC(Unk8063F248 *field, Unk8048DFA8 *trainer, BOOL own, BOOL onlyActive, u32 move, Unk8048DFB8 *target);
Unk8048DFB8 *fn_801C075C(Unk8063F248 *field, u32 onlyActive, u32 arg2, Unk8048DFB8 *arg3);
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
Unk8048DFB8 *
fn_801C2120(Unk8048DFB8 *attacker, u32 move, u32 battleType, Unk801C2120 chooser, u32 arg4, u32 arg5, s8 range);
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
u32 fn_801C45C8(Unk8017CE00 *member, u32 ability);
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
u16 fn_801C5EC0(Unk8017DB9C *mon, u16 item, BOOL arg2);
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

inline Unk8019DE78 *fn_8019DE78(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return NULL;
    }
    return &battler->_79C;
}

inline u8 fn_8019E89C(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->moveEffectsData->stockpileCount;
}

inline s32 fn_801A854C(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->moveEffectsData->fakeOutTurnNumber;
}

inline u8 fn_801AAB28(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->moveEffectsData->lockOnTarget;
}

inline u8 fn_801ABF54(Unk8063F24C *arg0) {
    if (arg0 == NULL) {
        return 0;
    }
    return arg0->_D;
}

inline u16 fn_801AC4CC(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->moveEffectsData->encoredMove;
}

inline u16 fn_801AC4E8(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->moveEffectsData->disabledMove;
}

inline u8 fn_801B0EF0(Unk8017CDD8 *side) {
    if (side == NULL) {
        return 0;
    }
    return side->sideConditions->spikesLayers;
}

inline u8 fn_801B0F10(Unk8017CDD8 *side) {
    if (side == NULL) {
        return 0;
    }
    return side->sideConditions->toxicSpikesLayers;
}

inline u8 fn_801B37E4(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->moveEffectsData->protectSuccessTurns;
}

inline u8 fn_801B70B8(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->moveEffectsData->magnetRiseTurns;
}

inline u8 fn_801B8C44(Unk8048DFB8 *battler) {
    if (battler == NULL) {
        return 0;
    }
    return battler->moveEffectsData->tauntedTurns;
}
