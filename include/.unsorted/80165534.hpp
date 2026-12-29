#pragma once

#include ".unsorted/80163674.hpp"
#include ".unsorted/80167298.hpp"
#include "ds/trainer_info.hpp"

#include <revolution/mem.h>
#include <revolution/types.h>

struct Bag;
struct Party;
struct PCStorage;
struct Unk80058EA0;

// Data received from another console, one for each connection of gsapi::WiFi.
// size: 0x196C
struct Unk80165894 {
    /* 0x0000 */ u16 _00;          // connection
    /* 0x0002 */ Unk801639A0 _02;  // from fn_802672E0 of the active gsapi::WiFi
    /* 0x0008 */ u8 _008[0x840];   // only cleared
    /* 0x0848 */ s32 _848;         // date of "pseudo:config/version" as a number, or -1
    /* 0x084C */ s32 _84C;         // region of "pseudo:config/version": 1 for US, 2 for EU, 0 for others, -1 without
    /* 0x0850 */ s32 _850;         // language of "pseudo:config/version"
    /* 0x0854 */ u32 _854;         // "pseudo:config/protocol"
    /* 0x0858 */ Unk80167430 _858; // "pseudo:battle/params"
    /* 0x0860 */ s32 _860;
    /* 0x0864 */ BOOL _864;       // whether the connection has to be closed
    /* 0x0868 */ s32 _868;        // frames left before the first request
    /* 0x086C */ u16 _86C;        // state of fn_8016615C, fn_80166210 and fn_80166630
    /* 0x0870 */ s32 _870;        // number of the requested data
    /* 0x0874 */ s32 _874;        // reception from fn_802604FC, 0 for none
    /* 0x0878 */ void *_878;      // buffer for "pseudo:savedata/BOXDATA"
    /* 0x087C */ u8 _87C[0x1000]; // buffer for the other data
    /* 0x187C */ BOOL _187C;      // whether _1880 has been received
    /* 0x1880 */ Unk80058EA0 *_1880;
    /* 0x1884 */ u32 _1884;  // valid Pokemon in _188C
    /* 0x1888 */ BOOL _1888; // whether _188C has been received
    /* 0x188C */ Party *_188C;
    /* 0x1890 */ BOOL _1890; // whether _1894 has been received
    /* 0x1894 */ Bag *_1894;
    /* 0x1898 */ BOOL _1898; // whether _189C has been received
    /* 0x189C */ TrainerInfo *_189C;
    /* 0x18A0 */ BOOL _18A0;       // whether _18A4 has been received
    /* 0x18A4 */ PCStorage *_18A4; // lbl_8063F0C0
    /* 0x18A8 */ u8 _unk18A8[0x1C];
    /* 0x18C4 */ BOOL _18C4;     // whether _18C8 has been received
    /* 0x18C8 */ u8 _18C8[0xC];  // data of "pseudo:fight/battleselect"
    /* 0x18D4 */ BOOL _18D4;     // whether _18D8 has been received
    /* 0x18D8 */ u8 _18D8[0x80]; // data of "pseudo:fight/usermsg"
    /* 0x1958 */ u8 _1958[0x10]; // data of "pseudo:fight/userstat"
    /* 0x1968 */ u32 _1968;      // value of "pseudo:fight/result"
};

// Trainer of a console, kept while its connection is closed.
// size: 0x2C
struct Unk80165534 {
    /* 0x00 */ u32 _00; // seconds, for the choice of the oldest entry
    /* 0x04 */ Unk801639A0 _04;
    /* 0x0C */ TrainerInfo _0C;
};

Unk80165534 *fn_80165534(Unk801639A0 *address);
Unk80165534 *fn_801657F0(Unk801639A0 *address);
void fn_80165894(Unk80165894 *arg0, MEMHeapHandle heap);
BOOL fn_8016592C(Unk80165894 *arg0);
void fn_80165960(Unk80165894 *arg0);
void fn_80165A74(Unk80165894 *arg0, u16 arg1);
void fn_80165B24(Unk80165894 *arg0);
s32 fn_80165BA4(const char *text, s32 *region, s32 *language);
const char *fn_80165DDC(Unk80165894 *arg0, s32 arg1, BOOL arg2);
const char *fn_80165F80(Unk80165894 *arg0, s32 arg1, BOOL arg2);
const char *fn_80166000(Unk80165894 *arg0, s32 arg1, BOOL arg2);
void fn_801660D8(Unk80165894 *arg0);
void fn_8016615C(Unk80165894 *arg0);
void fn_80166210(Unk80165894 *arg0);
void fn_80166630(Unk80165894 *arg0);
void fn_80166AA0(Unk80165894 *arg0);
Unk801639A0 *fn_80166AAC(Unk80165894 *arg0);
u32 fn_80166AB4(Unk80165894 *arg0);
u32 fn_80166ABC(Unk80165894 *arg0);
u32 fn_80166AC4(Unk80165894 *arg0);
u32 fn_80166ACC(Unk80165894 *arg0);
Party *fn_80166AD4(Unk80165894 *arg0);
BOOL fn_80166AF0(Unk80165894 *arg0);
TrainerInfo *fn_80166B04(Unk80165894 *arg0);
PCStorage *fn_80166B20(Unk80165894 *arg0);
void fn_80166B3C(Unk80165894 *arg0);
void fn_80166B84(Unk80165894 *arg0);
void fn_80166BCC(Unk80165894 *arg0);
void fn_80166C14(Unk80165894 *arg0, u32 arg1);
u32 fn_80166C1C(Unk80165894 *arg0);
void fn_80166C24(Unk80165894 *arg0);
void fn_80166C3C(Unk80165894 *arg0, const void *arg1);
u8 *fn_80166C78(Unk80165894 *arg0);
void fn_80166C94(Unk80165894 *arg0);
void fn_80166CAC(Unk80165894 *arg0, const void *arg1);
u8 *fn_80166CE8(Unk80165894 *arg0);
void fn_80166D04(Unk80165894 *arg0);
void fn_80166D14(Unk80165894 *arg0, const void *arg1);
Unk80058EA0 *fn_80166D20(Unk80165894 *arg0);
void fn_80166D3C(Unk80165894 *arg0, s32 arg1);
s32 fn_80166D44(Unk80165894 *arg0);
