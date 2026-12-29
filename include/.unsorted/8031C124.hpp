#pragma once

#include ".unsorted/8033F008.hpp"

#include <revolution/nand.h>
#include <revolution/nhttp.h>
#include <revolution/os.h>
#include <revolution/types.h>

struct Unk8033D5AC;

typedef void *(*Unk8033408CAlloc)(u32 arg0, u32 size);
typedef void *(*Unk8031C598Alloc)(u32 arg0, u32 size, s32 align);
typedef void (*Unk8031C598Free)(u32 arg0, void *block, u32 size);
typedef void (*Unk8031D0E8Callback)(const char *data, s32 size, s32 result, void *param);
typedef void (*Unk8031D510Callback)(u32 idx, void *data, s32 size);
typedef void (*Unk8031D51CCallback)(s32 size, u32 idx);
typedef void (*Unk8031DFFCCallback)(s32 result);
typedef void (*Unk8031F484Callback)(s32 idx, void *param);
typedef void (*Unk80322260Callback)(s32 result, s32 arg1, void *param);
typedef void (*Unk803223C4UpdateCallback)(s32 result, s32 arg1, void *param);
typedef void (*Unk803223C4StatusCallback)(s32 idx, u8 status, const char *text, void *param);
typedef void (*Unk803223C4SameFriendCallback)(s32 arg0, s32 arg1, void *param);
typedef void (*Unk803224B0Callback)(s32 result, s32 arg1, void *param);
typedef s32 (*Unk803224B0EvalCallback)(s32 idx, void *param);
typedef void (*Unk803225B8Callback)(s32 result, s32 arg1, s32 arg2, s32 arg3, s32 idx, void *param);
typedef void (*Unk803225B8NewClientCallback)(s32 idx, void *param);
typedef void (*Unk80322950Callback)(s32 result, s32 arg1, s32 arg2, u8 aid, s32 idx, void *param);
typedef void (*Unk803254A8Callback)(void *param);
typedef void (*Unk80330F94Callback)(s32 size, u8 aid);
typedef void (*Unk80330FB4Callback)(u8 aid, void *data, s32 size);
typedef void (*Unk80330FD4Callback)(s32 latency, u8 aid);
typedef void (*Unk80331798Callback)(u8 aid);

// Levels of fn_8031CB34, which prints the name of each.
enum Unk8031CB34 {
    DWC_INFO        = 0x1,
    DWC_ERROR       = 0x2,
    DWC_DEBUG       = 0x4,
    DWC_WARN        = 0x8,
    DWC_ACHECK      = 0x10,
    DWC_LOGIN       = 0x20,
    DWC_MATCH_NN    = 0x40,
    DWC_MATCH_GT2   = 0x80,
    DWC_TRANSPORT   = 0x100,
    DWC_QR2_REQ     = 0x200,
    DWC_SB_UPDATE   = 0x400,
    DWC_SEND        = 0x8000,
    DWC_RECV        = 0x10000,
    DWC_UPDATE_SV   = 0x20000,
    DWC_CONNECTINET = 0x40000,
    DWC_AUTH        = 0x1000000,
    DWC_AC          = 0x2000000,
    DWC_BM          = 0x4000000,
    DWC_UTIL        = 0x8000000,
    DWC_OPTION_CF   = 0x10000000,
    DWC_GAMESPY     = 0x80000000
};

// Element of the friend list passed to fn_80321BFC, and ids of the login.
// size: 0xC
struct Unk803331D0 {
    // "UserID" of fn_80332B0C, 43 bits
    struct {
        /* 0x0 */ u32 _0; // bits 0 to 10 above _4, then flags
        /* 0x4 */ u32 _4;
    };
    /* 0x8 */ u32 _8;
};

// Pseudo and authentic ids of the login, as fn_80320E98 prints them.
// size: 0x40
struct Unk80333578 {
    /* 0x00 */ u32 _00;
    /* 0x04 */ Unk803331D0 _04; // pseudo
    /* 0x10 */ Unk803331D0 _10; // authentic
    /* 0x1C */ s32 _1C;
    /* 0x20 */ u32 _20;
    /* 0x24 */ u32 _24;
    /* 0x28 */ u8 _unk28[0x14];
    /* 0x3C */ u32 _3C; // CRC-32 of what comes before
};

// Value of option 0 of fn_8032488C.
// size: 0x8
struct Unk8032488C {
    /* 0x0 */ u8 _0;
    /* 0x1 */ u8 _1;
    /* 0x4 */ s32 _4;
};

// Copy of the value of option 0, made by fn_8032488C in lbl_80640324.
// size: 0x20
struct Unk80640324 {
    /* 0x00 */ u8 _00;
    /* 0x01 */ u8 _01;
    /* 0x02 */ u8 _02;
    /* 0x03 */ u8 _03;
    /* 0x04 */ s32 _04;
    /* 0x08 */ s32 _08;
    /* 0x0C */ s32 _0C;
    /* 0x10 */ OSTime _10;
    /* 0x18 */ OSTime _18;
};

// Option 1 of fn_8032488C, in lbl_8064032C.
// size: 0x4
struct Unk8064032C {
    /* 0x0 */ u8 _0;
    /* 0x1 */ u8 _1;
    /* 0x2 */ u16 _2;
};

// Key that fn_8032FE24 lists after its own ones.
// size: 0xC
struct Unk80324440 {
    /* 0x0 */ u8 _0;
    /* 0x1 */ u8 _1; // set when _8 is a text, which fn_8032FBE8 tests
    /* 0x4 */ char *_4;
    /* 0x8 */ const void *_8;
};

// Errors returned by fn_8031D0E8. Names from src/http/http.c (pokeplatinum).
enum {
    DWC_GHTTP_IN_ERROR            = 0,
    DWC_GHTTP_UNSPECIFIED_ERROR   = -1,
    DWC_GHTTP_INVALID_URL         = -2,
    DWC_GHTTP_INVALID_BUFFER_SIZE = -3,
    DWC_GHTTP_INVALID_FILE_NAME   = -4,
    DWC_GHTTP_INSUFFICIENT_MEMORY = -5,
    DWC_GHTTP_INVALID_POST        = -6
};

// Header of the blocks of fn_8031C8EC.
// size: 0x20
struct Unk8031C8EC {
    /* 0x00 */ u32 _00; // 'DWCM'
    /* 0x04 */ u32 _04;
    /* 0x08 */ u8 _unk8[0x18];
};

// Start of an entry of the list lbl_806402F0.
// size: 0x10
struct Unk8031D0E8 {
    /* 0x0 */ void *_0;
    /* 0x4 */ Unk8031D0E8Callback _4;
    /* 0x8 */ s32 _8;
    /* 0xC */ BOOL _C;
};

// ghttp entry of the list lbl_806402F0.
// size: 0x1C
struct Unk8031CF8C {
    /* 0x00 */ Unk8031D0E8 _00;
    /* 0x10 */ void *_10;
    /* 0x14 */ s32 _14;
    /* 0x18 */ Unk8031CF8C *_18;
};

// size: 0x8
struct Unk8031E340 {
    /* 0x0 */ Unk80349DB8 *_0;
    /* 0x4 */ s32 _4;
};

// Connections of the LAN match.
// size: 0xD8
struct Unk8031E1E8 {
    /* 0x00 */ Unk80349DE8 *_00;
    /* 0x04 */ Unk80349A8C _04;
    /* 0x14 */ Unk8031E340 _14[16];
    /* 0x94 */ s32 _94[16];
    /* 0xD4 */ s32 _D4;
};

// Address list sent to the other connections of the LAN match.
// size: 0x44
struct Unk8031E5BC {
    /* 0x00 */ s32 _00;
    /* 0x04 */ u32 _04[16];
};

// size: 0x8
struct Unk8031E444 {
    /* 0x0 */ u32 _0;
    /* 0x4 */ BOOL _4;
};

// Servers found by the LAN match.
// size: 0x4C
struct Unk8031D528 {
    /* 0x00 */ Unk8035E8B0 *_00;
    /* 0x04 */ BOOL _04;
    /* 0x08 */ BOOL _08;
    /* 0x0C */ u32 _0C[16];
};

// State of the LAN match.
// size: 0x210
struct Unk8031D4B0 {
    /* 0x000 */ s32 _000;
    /* 0x004 */ u8 _unk4[0x4];
    /* 0x008 */ Unk8031D528 _008;
    /* 0x054 */ Unk8031E1E8 _054;
    /* 0x12C */ Unk8031E5BC _12C;
    /* 0x170 */ u32 _170;
    /* 0x174 */ s32 _174;
    /* 0x178 */ s32 _178;
    /* 0x17C */ Unk8031E444 _17C[16];
    /* 0x1FC */ Unk8031DFFCCallback _1FC;
    /* 0x200 */ Unk8031D510Callback _200;
    /* 0x204 */ Unk8031D51CCallback _204;
    /* 0x208 */ OSTime _208;
};

// State of the friend list.
// size: 0x60
struct Unk8031F4AC {
    /* 0x00 */ s32 _00;
    /* 0x04 */ Unk8033DB54 **_04;
    /* 0x08 */ u32 _08;
    /* 0x10 */ OSTime _10;
    /* 0x18 */ s32 _18;
    /* 0x1C */ Unk803331D0 *_1C;
    /* 0x20 */ u8 _20;
    /* 0x21 */ u8 _21;
    /* 0x22 */ u8 _22;
    /* 0x23 */ u8 _23;
    /* 0x24 */ s32 _24;
    /* 0x28 */ s32 _28;
    /* 0x2C */ const u16 *_2C;
    /* 0x30 */ Unk803223C4UpdateCallback _30;
    /* 0x34 */ void *_34;
    /* 0x38 */ Unk803223C4StatusCallback _38;
    /* 0x3C */ void *_3C;
    /* 0x40 */ Unk803223C4SameFriendCallback _40;
    /* 0x44 */ void *_44;
    /* 0x48 */ Unk8031F484Callback _48;
    /* 0x4C */ void *_4C;
    /* 0x50 */ Unk8031F484Callback _50;
    /* 0x54 */ void *_54;
    /* 0x58 */ s32 _58;
    /* 0x5C */ s32 _5C;
};

// size: 0x40C
struct Unk8031F888 {
    /* 0x000 */ s32 _000;
    /* 0x004 */ u8 _unk4[0x408];
};

// State of the login.
// size: 0x268
struct Unk80320E98 {
    /* 0x000 */ u8 _unk0[0x4];
    /* 0x004 */ s32 _04;
    /* 0x008 */ s32 _08;
    /* 0x00C */ u8 _unkC[0x8];
    /* 0x014 */ Unk80322260Callback _14;
    /* 0x018 */ void *_18;
    /* 0x01C */ Unk80333578 *_1C;
    /* 0x020 */ u8 _unk20[0x10];
    /* 0x030 */ s32 _30;
    /* 0x034 */ u8 _unk34[0x18];
    /* 0x04C */ char _04C[0x100];
    /* 0x14C */ char _14C[0x100];
    /* 0x24C */ u8 _unk24C[0x1C];
};

// Data attached to a gt2 connection.
// size: 0x8
struct Unk803231FC {
    /* 0x0 */ u8 _0;
    /* 0x1 */ u8 _1;
    /* 0x2 */ u8 _unk2[0x6];
};

// Last command 2, 6, 8 or 9 that fn_80328944 sent, which it keeps in lbl_80640328.
// size: 0x98
struct Unk80327F64 {
    /* 0x00 */ u8 _00; // command
    /* 0x01 */ u8 _01;
    /* 0x02 */ u16 _02; // port
    /* 0x04 */ u32 _04; // address
    /* 0x08 */ u32 _08[32];
    /* 0x88 */ s32 _88; // profile id
    /* 0x8C */ s32 _8C; // number of values in _08
    /* 0x90 */ OSTime _90;
};

// Peer of an NN ("Send NN cookie"), which fn_8032854C gives to fn_803302A0 as its last parameter.
// size: 0xC
struct Unk803302A0 {
    /* 0x0 */ u8 _0;
    /* 0x1 */ u8 _1;
    /* 0x2 */ u16 _2; // port
    /* 0x4 */ u32 _4; // address
    /* 0x8 */ s32 _8; // cookie
};

// State of the matching.
// size: 0x498
struct Unk8032708C {
    /* 0x000 */ Unk8033DB54 **_000;
    /* 0x004 */ Unk80349DE8 **_004;
    /* 0x008 */ const Unk80349A8C *_008;
    /* 0x00C */ u8 _00C;
    /* 0x00D */ u8 _00D;
    /* 0x00E */ u8 _00E;
    /* 0x00F */ u8 _00F;
    /* 0x010 */ Unk8034E5C0 *_010;
    // The game keeps the address of this structure in a register, and still reads _014, _015 and _020 again at each
    // use. A plain member is read once for two uses in a row.
    /* 0x014 */ volatile u8 _014;
    /* 0x015 */ volatile u8 _015;
    /* 0x016 */ u8 _016;
    /* 0x017 */ u8 _017;
    /* 0x018 */ u8 _018;
    /* 0x019 */ u8 _019;
    /* 0x01A */ u16 _01A;
    /* 0x01C */ u32 _01C;
    /* 0x020 */ volatile s32 _020;
    /* 0x024 */ u32 _024[32];
    /* 0x0A4 */ u16 _0A4[32];
    /* 0x0E4 */ Unk8035E8B0 *_0E4;
    /* 0x0E8 */ s32 _0E8;
    /* 0x0EC */ u8 _unkEC[0xC];
    /* 0x0F8 */ s32 _0F8[32];
    /* 0x178 */ OSTime _178;
    /* 0x180 */ u8 _180;
    /* 0x181 */ u8 _181;
    /* 0x182 */ u16 _182;
    /* 0x184 */ s32 _184;
    /* 0x188 */ OSTime _188;
    /* 0x190 */ OSTime _190;
    /* 0x198 */ Unk803302A0 _198;
    /* 0x1A4 */ s32 _1A4;
    /* 0x1A8 */ u8 _1A8;
    /* 0x1A9 */ u8 _1A9;
    /* 0x1AA */ u8 _1AA;
    /* 0x1AB */ u8 _1AB;
    /* 0x1AC */ u8 _1AC;
    /* 0x1AD */ u8 _1AD;
    /* 0x1AE */ u8 _1AE;
    /* 0x1AF */ u8 _1AF;
    /* 0x1B0 */ u8 _1B0;
    /* 0x1B1 */ u8 _1B1;
    /* 0x1B2 */ u8 _1B2;
    /* 0x1B3 */ u8 _1B3;
    /* 0x1B4 */ u16 _1B4;
    /* 0x1B6 */ u16 _1B6;
    /* 0x1B8 */ u16 _1B8;
    /* 0x1BA */ u16 _1BA;
    /* 0x1BC */ u32 _1BC;
    /* 0x1C0 */ s32 _1C0;
    /* 0x1C8 */ OSTime _1C8;
    /* 0x1D0 */ u32 _1D0;
    /* 0x1D8 */ OSTime _1D8;
    /* 0x1E0 */ u32 _1E0;
    /* 0x1E4 */ u32 _1E4;
    /* 0x1E8 */ s32 _1E8;
    /* 0x1F0 */ OSTime _1F0;
    /* 0x1F8 */ OSTime _1F8;
    /* 0x200 */ OSTime _200;
    /* 0x208 */ OSTime _208;
    /* 0x210 */ s32 _210;
    /* 0x214 */ s32 _214;
    /* 0x218 */ s32 _218;
    /* 0x21C */ s32 _21C;
    /* 0x220 */ u8 _220[0x80];
    /* 0x2A0 */ u8 _2A0[0x40];
    /* 0x2E0 */ u8 _2E0[32];
    /* 0x300 */ u32 _300;
    /* 0x304 */ const char *_304;
    /* 0x308 */ const char *_308;
    /* 0x30C */ Unk803331D0 *_30C;
    /* 0x310 */ s32 _310;
    /* 0x314 */ u8 _314[64];
    /* 0x354 */ s32 _354;
    /* 0x358 */ u8 _358[0x84];
    /* 0x3DC */ u8 _unk3DC[0x4];
    /* 0x3E0 */ Unk80327F64 _3E0;
    /* 0x478 */ Unk803225B8Callback _478;
    /* 0x47C */ void *_47C;
    /* 0x480 */ Unk803225B8NewClientCallback _480;
    /* 0x484 */ void *_484;
    /* 0x488 */ Unk803224B0EvalCallback _488;
    /* 0x48C */ void *_48C;
    /* 0x490 */ Unk803254A8Callback _490;
    /* 0x494 */ void *_494;
};

// Message of fn_80328B6C.
// size: 0x94
struct Unk80328B6C {
    /* 0x00 */ char _00[4]; // "SBCM"
    /* 0x04 */ u32 _04;     // version
    /* 0x08 */ u8 _08;
    /* 0x09 */ u8 _09; // size of the data in _14
    /* 0x0A */ u16 _0A;
    /* 0x0C */ u32 _0C;
    /* 0x10 */ u32 _10;
    /* 0x14 */ u8 _14[0x80];
};

// Transfers with an aid.
// size: 0x38
struct Unk80330E7C {
    /* 0x00 */ const u8 *_00;
    /* 0x04 */ u8 *_04;
    /* 0x08 */ s32 _08;
    /* 0x0C */ s32 _0C;
    /* 0x10 */ s32 _10;
    /* 0x14 */ s32 _14;
    /* 0x18 */ s32 _18;
    /* 0x1C */ u8 _1C;
    /* 0x1D */ u8 _1D;
    /* 0x1E */ u8 _1E;
    /* 0x1F */ u8 _unk1F[0x3];
    /* 0x22 */ u16 _22;
    /* 0x24 */ u8 _unk24[0x4];
    /* 0x28 */ OSTime _28;
    /* 0x30 */ s32 _30;
    /* 0x34 */ u8 _unk34[0x4];
};

// Header sent before data. The numbers are in little-endian.
// size: 0x8
struct Unk80331618 {
    /* 0x0 */ u32 _0;     // size of the data
    /* 0x4 */ u16 _4;     // type: 1 for data, 2 to 4 for the messages of fn_803270BC
    /* 0x6 */ char _6[2]; // "DT"
};

// State of the transport.
// size: 0x718
struct Unk80330FF4 {
    /* 0x000 */ Unk80330E7C _000[32];
    /* 0x700 */ Unk80330F94Callback _700;
    /* 0x704 */ Unk80330FB4Callback _704;
    /* 0x708 */ Unk80331798Callback _708;
    /* 0x70C */ Unk80330FD4Callback _70C;
    /* 0x710 */ u16 _710;
    /* 0x712 */ u8 _unk712[0x6];
};

// State of the functions that the game calls.
// size: 0xF10
struct Unk80322E90 {
    /* 0x000 */ Unk80349DE8 *_000;
    /* 0x004 */ Unk80349A8C _004;
    /* 0x014 */ s32 _014;
    /* 0x018 */ s32 _018;
    /* 0x01C */ Unk8033DB54 *_01C;
    /* 0x020 */ Unk80333578 *_020;
    /* 0x024 */ s32 _024; // state
    /* 0x028 */ s32 _028; // state before _024
    /* 0x02C */ u8 _02C;
    /* 0x02D */ u8 _02D;      // set while fn_80322978 closes the connections
    /* 0x02E */ u16 _02E[26]; // ingamesn
    /* 0x064 */ s32 _064;
    /* 0x068 */ const char *_068;
    /* 0x06C */ const char *_06C;
    /* 0x070 */ Unk80322260Callback _070;
    /* 0x074 */ void *_074;
    /* 0x078 */ Unk803223C4UpdateCallback _078;
    /* 0x07C */ void *_07C;
    /* 0x080 */ Unk803224B0Callback _080;
    /* 0x084 */ void *_084;
    /* 0x088 */ Unk803225B8Callback _088;
    /* 0x08C */ void *_08C;
    /* 0x090 */ Unk80322950Callback _090;
    /* 0x094 */ void *_094;
    /* 0x098 */ Unk80320E98 _098;
    /* 0x300 */ Unk8031F4AC _300;
    /* 0x360 */ Unk8032708C _360;
    /* 0x7F8 */ Unk80330FF4 _7F8;
};

// Result of the authentication, in lbl_806104E0.
// size: 0x1D0
struct Unk8033401C {
    /* 0x000 */ s32 _000;
    /* 0x004 */ char _004[0x12D];
    /* 0x131 */ char _131[0x7F];
    /* 0x1B0 */ u64 _1B0;
    /* 0x1B8 */ s32 _1B8;
    /* 0x1BC */ u8 _unk1BC[0xC];
    /* 0x1C8 */ NHTTPResponse *_1C8;
    /* 0x1CC */ u8 _unk1CC[0x4];
};

// State of the authentication while it runs.
// size: 0x5730
struct Unk8033408C {
    /* 0x0000 */ u8 _unk0[0x55C8];
    /* 0x55C8 */ s32 _55C8;
    /* 0x55CC */ s32 _55CC;
    /* 0x55D0 */ NHTTPConnection _55D0;
    /* 0x55D4 */ u8 _unk55D4[0x148];
    /* 0x571C */ Unk8033408CAlloc _571C;
    /* 0x5720 */ Unk8031C598Free _5720;
    /* 0x5724 */ u8 _unk5724[0xC];
};

// size: >= 0x8
struct Unk8033CDDC {
    /* 0x0 */ char *_0; // data to send
    /* 0x4 */ s32 _4;   // length of _0
};

// The library is C code.
extern "C" {
s32 fn_8031C124(const u8 *src, u32 srcSize, char *dst, u32 dstSize);
s32 fn_8031C2B4(const char *src, u32 srcSize, void *dst, u32 dstSize);
s32 fn_8031C48C(s32 *code);
s32 fn_8031C4A4(s32 *code, s32 *type);
void fn_8031C550();
BOOL fn_8031C56C();
void fn_8031C580(s32 error, s32 code);
s32 fn_8031C598(s32 arg0, const char *arg1, u32 gameCode, Unk8031C598Alloc alloc, Unk8031C598Free free);
void fn_8031C890();
u32 fn_8031C8D8();
void fn_8031C8E0(Unk8031C598Alloc alloc, Unk8031C598Free free);
void *fn_8031C8EC(u32 arg0, u32 size);
void *fn_8031C93C(u32 arg0, u32 size, s32 align);
void fn_8031C988(u32 arg0, void *block, u32 size);
void *fn_8031C9A4(u32 size);
void *fn_8031C9F8(void *block, u32 size);
void fn_8031CAB4(void *block);
void *fn_8031CAD8(u32 align, u32 size);
void fn_8031CB2C(s32 arg0);
void fn_8031CB34(s32 level, const char *format, ...);
BOOL fn_8031CE5C(void *arg0);
BOOL fn_8031CEA0();
BOOL fn_8031CF54();
BOOL fn_8031CF8C(s32 arg0, Unk80353C6CResult result, const char *data, s32 size, void *param);
s32 fn_8031D0E8(const char *address, Unk8031D0E8Callback callback, void *param);
void fn_8031D280(s32 id);
s32 fn_8031D2FC(s32 result);
void fn_8031D424(Unk8031CF8C *entry);
void fn_8031D4B0(u32 *arg0);
void fn_8031D510(Unk8031D510Callback callback);
void fn_8031D51C(Unk8031D51CCallback callback);
void fn_8031D528();
s32 fn_8031DFFC(u8 arg0, Unk8031DFFCCallback callback);
void fn_8031E014();
s32 fn_8031E08C();
s32 fn_8031E0B0(s32 idx, void *data, s32 size, s32 arg3);
void fn_8031E144(Unk80349DE8 *socket);
void fn_8031E160(Unk8035E8B0 *browser, Unk8035E3B8Event event, Unk8035D660 *server, void *param);
void fn_8031E1E8(u32 address);
void fn_8031E340(Unk80349DB8 *connection, s32 result, void *message, s32 size);
void fn_8031E444(Unk80349DB8 *connection, void *data, s32 size, s32 arg3);
void fn_8031E5A4(Unk80349DB8 *connection, s32 reason);
void fn_8031E5BC(
    Unk80349DE8 *socket, Unk80349DB8 *connection, u32 address, u16 port, s32 latency, void *message, s32 size);
s32 fn_8031EDEC(const char *key, const char *value, char *text, char separator);
s32 fn_8031EE44(const char *key, const char *value, char *text, char separator);
s32 fn_8031EED4(const char *key, char *value, const char *text, char separator);
u32 fn_8031F02C(u32 max);
s32 fn_8031F174(const u16 *text);
u8 fn_8031F198(const Unk803331D0 *friendData, u8 *scm, u8 *scn, char *text);
s32 fn_8031F2E4(const void *data, u32 size);
BOOL fn_8031F37C();
void fn_8031F3AC(Unk803331D0 *friendData);
BOOL fn_8031F484(Unk8031F484Callback callback, void *param);
void fn_8031F4AC(
    Unk8031F4AC *control, Unk8033DB54 **arg1, const u16 *ingamesn, Unk803331D0 *friendList, s32 friendCount);
void fn_8031F57C();
void fn_8031F760(const char *arg0,
                 const char *arg1,
                 Unk803223C4UpdateCallback updateCallback,
                 void *updateParam,
                 Unk803223C4StatusCallback statusCallback,
                 void *statusParam,
                 Unk803223C4SameFriendCallback sameFriendCallback,
                 void *sameFriendParam);
void fn_8031F7F0(s32 error, s32 code);
void fn_8031F888(Unk8033DB54 **arg0, void *arg1, void *param);
void fn_8031F9C0(Unk8033DB54 **arg0, void *arg1, void *param);
s32 fn_8031FADC(s32 idx);
s32 fn_8031FB48(s32 profileId);
void fn_8031FC10();
s32 fn_8031FC50(s32 status, const char *statusString, const char *locationString);
void fn_8031FD68();
void fn_8031FD74(Unk803331D0 *friendList, s32 friendCount);
BOOL fn_803203F0(const Unk803331D0 *friendData, Unk8033D5AC *status);
s32 fn_803205E4(s32 error);
void fn_80320A10(Unk8033DB54 **arg0, void *arg1, void *param);
void fn_80320E98(Unk80320E98 *control,
                 Unk80333578 *loginIds,
                 Unk8033DB54 **arg2,
                 s32 arg3,
                 u32 gameCode,
                 const u16 *arg5,
                 Unk80322260Callback callback,
                 void *param);
BOOL fn_80320FEC();
void fn_80321038();
Unk80333578 *fn_803211B4();
void fn_803211D0(s32 error, s32 code);
void fn_80321254();
s32 fn_80321554();
BOOL fn_80321BD4();
void fn_80321BFC(void *control,
                 Unk80333578 *loginIds,
                 s32 arg2,
                 const char *arg3,
                 const char *arg4,
                 s32 arg5,
                 s32 arg6,
                 Unk803331D0 *friendList,
                 s32 friendCount);
void fn_80321E84();
void fn_80321FEC();
s32 fn_80322260(const u16 *ingamesn, s32 arg1, Unk80322260Callback callback, void *param);
s32 fn_803223C4(s32 arg0,
                Unk803223C4UpdateCallback updateCallback,
                void *updateParam,
                Unk803223C4StatusCallback statusCallback,
                void *statusParam,
                Unk803223C4SameFriendCallback sameFriendCallback,
                void *sameFriendParam);
s32 fn_803224B0(u8 arg0,
                const char *filter,
                Unk803224B0Callback callback,
                void *param,
                Unk803224B0EvalCallback evalCallback,
                void *evalParam);
s32 fn_803225B8(u8 arg0,
                Unk803225B8Callback callback,
                void *param,
                Unk803225B8NewClientCallback newClientCallback,
                void *newClientParam);
s32 fn_803226C4(s32 idx,
                Unk803225B8Callback callback,
                void *param,
                Unk803225B8NewClientCallback newClientCallback,
                void *newClientParam);
BOOL fn_80322950(Unk80322950Callback callback, void *param);
s32 fn_80322978();
s32 fn_80322A70(u8 aid);
s32 fn_80322B9C();
u8 fn_80322BF8();
s32 fn_80322C14(u8 **aidList);
u32 fn_80322C58();
s32 fn_80322DC8(u8 aid);
s32 fn_80322E74();
s32 fn_80322E90();
Unk80349DB8 *fn_80322F88(u8 aid);
u8 fn_80323024(Unk80349DB8 *connection);
s32 fn_80323048();
Unk80349DB8 **fn_803230EC(s32 idx);
Unk803231FC *fn_803231FC(s32 idx);
BOOL fn_80323210(u8 aid);
s32 fn_8032328C(s32 result);
s32 fn_80323404(s32 result);
void fn_803234D4(s32 error, s32 profileId, void *param);
void fn_80323574(s32 error, s32 changed, void *param);
void fn_803235A8(s32 result, s32 arg1, s32 arg2, s32 arg3, s32 idx, void *param);
void fn_80323834(Unk8033DB54 **arg0, void *arg1, void *param);
void fn_80323CA4(Unk8033DB54 **arg0, void *arg1, void *param);
void fn_80323E20(Unk80349DB8 *connection, void *message, s32 size, s32 arg3);
void fn_80323E24(Unk80349DB8 *connection, s32 reason);
void fn_80324278(Unk80349DB8 *connection, s32 latency);
void fn_803242D0(Unk80349DE8 *socket);
BOOL fn_8032432C();
s32 fn_803243B0();
u8 fn_80324440(u8 keyId, const char *name, const s32 *value);
s32 fn_80324800(s32 idx, const char *name, s32 defaultValue);
s32 fn_8032488C(s32 option, const void *value, s32 size);
void fn_80324A0C(Unk8032708C *control,
                 Unk8033DB54 **arg1,
                 Unk80349DE8 **socket,
                 const Unk80349A8C *callbacks,
                 const char *arg4,
                 const char *arg5,
                 Unk803331D0 *friendList,
                 s32 friendCount);
s32 fn_80324B90(s32 arg0);
void fn_80324D14(u8 arg0,
                 const char *filter,
                 Unk803225B8Callback callback,
                 void *param,
                 Unk803224B0EvalCallback evalCallback,
                 void *evalParam);
void fn_803250F8(u8 arg0,
                 Unk803225B8Callback callback,
                 void *param,
                 Unk803225B8NewClientCallback newClientCallback,
                 void *newClientParam);
void fn_803254A8(BOOL isActive);
BOOL fn_8032639C(Unk80349DE8 *socket, u32 address, u16 port, void *message, s32 size);
void fn_80326510(
    Unk80349DE8 *socket, Unk80349DB8 *connection, u32 address, u16 port, s32 latency, void *message, s32 size);
void fn_80326A5C(Unk80349DB8 *connection, s32 result, void *message, s32 length);
void fn_80326E3C(s32 arg0, s32 profileId, char *text);
void fn_80326F00(s32 error, s32 code);
void fn_8032708C();
void fn_803270BC(u8 aid, u16 type, u8 *data);
void fn_80327860(s32 arg0);
s32 fn_80327BC0();
s32 fn_80327BDC();
void fn_80327BF8();
s32 fn_80327CD4(u8 **aidList);
s32 fn_80327D00(u8 **aidList);
s32 fn_80327DB8();
void fn_80327E8C();
BOOL fn_80327F54();
void fn_80327F64(s32 level);
s32 fn_80328240(s32 profileId);
s32 fn_8032854C(s32 arg0, s32 cookie, s32 arg2);
s32 fn_80328944(u8 command, s32 profileId, u32 address, u16 port, const u32 *values, s32 count);
s32 fn_80328B6C(u8 command, u32 address, u16 port, const void *data, s32 count);
s32 fn_80328CAC(char *dst, const char *text, s32 idx);
s32 fn_80328D70(u8 command, s32 profileId, u32 address, u16 port, const void *data, s32 count);
u8 fn_8032A7A8(s32 profileId, u32 address, u16 port, u32 type, BOOL arg4);
s32 fn_8032AAFC(s32 profileId, u32 address, u16 port);
s32 fn_8032AE08(s32 profileId, s32 arg1);
s32 fn_8032AFF4(s32 arg0, s32 arg1, s32 arg2);
void fn_8032B4BC(s32 arg0);
void fn_8032BB1C(s32 step);
void fn_8032C540();
void fn_8032CB70(s32 level);
s32 fn_8032CDC0();
s32 fn_8032CEA4(u32 aidMask);
void fn_8032D05C(u8 aid, u16 type);
s32 fn_8032D888();
s32 fn_8032E290(s32 result);
s32 fn_8032E498(s32 result);
s32 fn_8032E6C4(s32 error);
s32 fn_8032E940(s32 result);
BOOL fn_8032F848(BOOL isSorted);
void fn_8032FA30();
void fn_8032FBE8(s32 keyId, Unk8034E714 *arg1, void *);
void fn_8032FE1C(s32, s32, Unk8034E714 *, void *);
void fn_8032FE20(s32, s32, Unk8034E714 *, void *);
void fn_8032FE24(Unk8034EEB4Type keyType, Unk8034E6D4 *keys, void *);
s32 fn_8032FF14(Unk8034EEB4Type, void *);
void fn_8032FF1C(s32 error, const char *message, void *);
void fn_8032FF84(u32 address, u16 port, void *);
void fn_8032FFE4(s32 cookie, void *);
void fn_803300D0(char *data, s32 length, void *);
void fn_80330288(s32 state);
void fn_80330B0C(u16 type, u8 aid, const void *data, s32 size);
s32 fn_80330D88(u8 aid, void *data, s32 size);
s32 fn_80330E7C(u8 aid, void *buffer, u32 size);
BOOL fn_80330EEC(u8 aid);
s32 fn_80330F94(Unk80330F94Callback callback);
s32 fn_80330FB4(Unk80330FB4Callback callback);
s32 fn_80330FD4(Unk80330FD4Callback callback);
void fn_80330FF4(Unk80330FF4 *control);
void fn_8033102C(Unk80349DB8 *connection, void *message, s32 size, s32 arg3);
void fn_80331168(Unk80349DB8 *connection, s32 latency);
void fn_803311C0();
void fn_803313D4(s32 aid);
void fn_80331450();
void fn_8033145C(Unk80349DB8 *connection, void *message, s32 size);
void fn_80331618(u8 aid, const void *data, s32 size);
void fn_80331798(u8 aid, const void *data, s32 size);
void fn_80331A4C(u8 *digest, const u8 *data, u32 size);
u64 fn_80332B0C(const Unk803331D0 *ids);
void fn_80332B24(Unk803331D0 *ids, u64 id);
BOOL fn_80332B4C(const Unk803331D0 *friendData);
void fn_80332B7C(Unk803331D0 *friendData);
void fn_80332BB4(Unk803331D0 *friendData);
BOOL fn_80332BE8(const Unk80333578 *loginIds, u64 friendKey);
void fn_80332E30(Unk80333578 *loginIds, u32 gameCode);
BOOL fn_803331A0(const Unk803331D0 *ids);
BOOL fn_803331B8(const Unk80333578 *loginIds);
s32 fn_803331D0(const Unk803331D0 *friendData);
BOOL fn_803331E8(const Unk803331D0 *friendData);
void fn_80333200(Unk80333578 *loginIds);
BOOL fn_80333238(const Unk80333578 *loginIds);
BOOL fn_803333B4(const Unk80333578 *loginIds);
void fn_803333E8(Unk80333578 *loginIds, const Unk803331D0 *ids, s32 profileId);
s32 fn_80333578(const Unk80333578 *loginIds);
void fn_80333584(Unk80333578 *loginIds);
void fn_80333588(Unk80333578 *loginIds);
s32 fn_803336FC(const Unk80333578 *loginIds, const Unk803331D0 *friendData);
u64 fn_803338A4(const Unk80333578 *loginIds);
void fn_80333948(Unk803331D0 *friendData, u64 arg1);
void fn_803339C0(const Unk80333578 *loginIds, Unk803331D0 *friendData);
void fn_80333A5C(Unk803331D0 *friendData, s32 profileId);
BOOL fn_80333C4C(const Unk803331D0 *friendData1, const Unk803331D0 *friendData2);
void fn_80333F58(Unk80333578 *loginIds);
void fn_8033401C(s32 arg0);
void fn_80334238();
s32 fn_803349C8();
BOOL fn_80334A04();
s32 fn_80334A1C();
void fn_80334A28(char *arg0, char *arg1);
u64 fn_80334A74();
s32 fn_80334A88();
void *fn_80334A98(u32 size);
void fn_80334AB0(void *block);
void fn_80334ACC(s32 result, NANDCommandBlock *block);
void fn_80335C34();
s32 fn_80335DB4();
s32 fn_80337FA8(s32 arg0);
void fn_803392F8(void *(*allocate)(u32 size),
                 void (*free)(void *block),
                 void *(*reallocate)(void *block, u32 size),
                 void *(*allocateAligned)(u32 align, u32 size));
s32 fn_8035858C();
s32 fn_803585A4();
}
