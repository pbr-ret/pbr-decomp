#pragma once

#include <revolution/types.h>

struct BattlePartyContext;
struct Pokemon;
struct Unk803AA178;
struct Unk8048D068;

// A record of the file that fn_8016A25C chooses; the functions from fn_801C16A0 to fn_801C1B78 read its fields.
// size: 0x24
struct Unk8048CD90 {
    /* 0x00 */ union {
        u32 flags;
        struct {
            u32 b0 : 1; // Set by fn_8016A25C; without it, those functions return default values
            u32 b1_16 : 16;
            u32 b17 : 1;
            u32 b18 : 1;
            u32 b19 : 1;
            u32 b20 : 1;
            u32 b21 : 1;
            u32 b22 : 1;
            u32 b23 : 1;
            u32 b24 : 1;
            u32 b25 : 1;
            u32 b26 : 1;
            u32 b27 : 1;
            u32 b28 : 1;
            u32 b29 : 1;
            u32 b30 : 1;
            u32 b31 : 1;
        };
    };
    /* 0x04 */ u8 n4h : 4;
    /* 0x04 */ u8 n4l : 4;
    /* 0x05 */ u8 n5h : 4;
    /* 0x05 */ u8 n5l : 4;
    /* 0x06 */ u8 n6h : 4;
    /* 0x06 */ u8 n6l : 4;
    /* 0x07 */ u8 n7h : 4;
    /* 0x07 */ u8 n7l : 4;
    /* 0x08 */ u8 n8h : 4;
    /* 0x08 */ u8 n8l : 4;
    /* 0x09 */ u8 _unk09[0x1];
    /* 0x0A */ u8 nah : 4;
    /* 0x0A */ u8 nal : 4;
    /* 0x0B */ u8 _unk0B[0x1];
    /* 0x0C */ u8 c0c;
    /* 0x0D */ u8 c0d;
    /* 0x0E */ u8 c0e;
    /* 0x0F */ u8 c0f;
    /* 0x10 */ u8 c10;
    /* 0x11 */ u8 c11;
    /* 0x12 */ u8 c12;
    /* 0x13 */ u8 _unk13[0x1];
    /* 0x14 */ u8 a14[2];
    /* 0x16 */ u8 a16[2];
    /* 0x18 */ u16 a18[2];
    /* 0x1C */ u8 a1c[2];
    /* 0x1E */ u8 c1e;
    /* 0x1F */ u8 _unk1F[0x5];
};

extern s32 lbl_8063F170;
extern Unk8048CD90 lbl_8048CD90;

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
