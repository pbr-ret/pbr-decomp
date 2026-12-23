#pragma once

#include ".unsorted/8025D7CC.hpp"
#include ".unsorted/802ED204.hpp"

#include <revolution/types.h>

struct DSPokemon;

struct Unk80424F60 {
    /* 0x00 */ u8 unk00[0x10];
    /* 0x10 */ u32 _10;
    /* 0x14 */ u32 _14;
    /* 0x18 */ u32 _18;
    /* 0x1C */ u8 unk1C[4];
    /* 0x20 */ u32 _20;
    /* 0x24 */ u32 _24;
    /* 0x28 */ u32 _28;
    /* 0x2C */ u32 _2C;
    /* 0x30 */ u8 unk30[8];
    /* 0x38 */ u32 _38;
    /* 0x3C */ u8 unk3C[0x104];
    // size: 0x140
};

struct Unk80425110 {
    /* 0x00 */ u8 unk00[8];
    /* 0x08 */ u32 _08;
    /* 0x0C */ u32 _0C;
    /* 0x10 */ u8 unk10[0x24];
    // size: 0x34
};

// Outgoing and incoming packet queues.
// size: 0x605C
class Unk8025CEF8 {
public:
    void fn_8025CF50();
    void fn_8025CF9C();
    s32 fn_8025D000(const void *data, u16 size, u8 arg2, BOOL encrypted);
    s32 fn_8025D0D0(void *data, u16 size, BOOL encrypt, u16 tag);
    void *fn_8025D218(u16 *size, u16 *tag);
    s32 fn_8025D2CC();
    s32 fn_8025D2E8();
    void fn_8025D304(void *ptr);
    void *fn_8025D31C(u16 *size, u8 *arg1);
    s32 fn_8025D390();

    /* 0x0000 */ u8 _unk0[0x6030];
    /* 0x6030 */ Unk8025D7CC _6030;
    /* 0x6050 */ u32 _6050;
    /* 0x6054 */ u32 _6054;
    /* 0x6058 */ u32 _6058;
};

void fn_8025B6E8();
s32 fn_8025B6EC(u32 index, Unk802F0588Callback callback);
s32 fn_8025B720(Unk802F13A0Callback callback);
s32 fn_8025B768(u16 arg0, u32 arg1, void *data, u32 size);
s32 fn_8025B7F0(Unk802F13A0Callback callback);
s32 fn_8025B838(const void *data, u32 size);
void fn_8025B8B4(u32 arg0);
void fn_8025B8C4(u32 arg0);
void fn_8025B8D4(u32 arg0);
void fn_8025B8E4(u32 arg0);
s32 fn_8025B8F4();
void fn_8025B904(BOOL arg0, BOOL arg1);
void fn_8025B948(u32 arg0);
void fn_8025B958(u16 arg0);
void fn_8025B968(const void *data, u32 size);
void fn_8025B9DC(u32 arg0);
s32 fn_8025B9EC();
s32 fn_8025B9F8();
s32 fn_8025B9FC(u32 arg0);
s32 fn_8025BBFC(char *dst, s32 arg1, s32 arg2);
s32 fn_8025BD9C();
BOOL fn_8025BDA4();
void fn_8025BEB4();
void fn_8025CAA8(u64 arg0);
void fn_8025CACC();
void fn_8025CC38();
BOOL fn_8025CC48();
s32 fn_8025CC94();
void fn_8025CCA4(const DSPokemon *pokemon, s32 count);
