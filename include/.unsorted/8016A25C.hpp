#pragma once

#include <revolution/types.h>

struct BattlePartyContext;
struct Pokemon;
struct Unk803AA178;
struct Unk8048D068;

// In Unk8048CD90::flags. Set by fn_8016A25C; without it, the functions that read the fields return default values.
#define UNK_8048CD90_ENABLED (1 << 31)

// A record of the file that fn_8016A25C chooses; the functions from fn_801C16A0 to fn_801C1B78 read its fields.
// size: 0x24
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
    /* 0x1F */ u8 _unk1F[0x5];
};

extern s32 lbl_8063F170;
extern Unk8048CD90 lbl_8048CD90;
extern s32 lbl_8048CDD8[4];
extern s32 lbl_8063F1CC;

void fn_8016A25C();
void fn_8016A640();
void fn_8016A6BC(s32 arg0);
void *fn_8016A7E0(void *arg0);
s32 fn_8016C100();
s32 fn_8016C178();
s32 fn_8016C244();
s32 fn_8016C478(u8 battler, s32 request, s32 arg2);
u32 fn_8016C8A4(u8 trainer);
void fn_8016C914();
void fn_8016C980(u8 battler);
u8 fn_8016CE10(s32 battler, Unk803AA178 *request);
void fn_8016CE24();
void fn_8016CEB0(Unk8048D068 *mon);
void fn_8016CFB0(Pokemon *mon, s32 battler);
void fn_8016D1C0(u8 arg0);
void fn_8016D1C8(u32 battler, u8 arg1);
void fn_8016D1D4(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void fn_8016D258();
void fn_8016D360(s32 arg0);
void fn_8016D5B0(s32 event, s32 battler);
u32 fn_8016D850();
s32 fn_8016D948(s32 slot, BattlePartyContext *battlePartyCtx);
s32 fn_8016DA58(s32 slot, BattlePartyContext *battlePartyCtx);
void fn_8016DBD4(s32 trainer);
void fn_8016DC10(s32 arg0, s32 arg1, s32 arg2);
void fn_8016DC8C();
void fn_8016DDD8(s32 turns);
s32 fn_8016DE2C();
void *fn_8016DF70(u32 heapId, u32 size);
void *fn_8016E008(u32 heapId, u32 size);
void fn_8016E0A0(void *ptr);
BOOL fn_8016E0EC();
