#pragma once

#include <revolution/os.h>
#include <revolution/types.h>

struct Unk8033D5AC;
struct Unk80349DB8;
struct Unk80349DE8;
struct Unk8035E8B0;

typedef void *(*Unk8031C598Alloc)(u32 arg0, u32 size, s32 align);
typedef void (*Unk8031C598Free)(u32 arg0, void *block, u32 size);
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
typedef void (*Unk80330F94Callback)(s32 size, u8 aid);
typedef void (*Unk80330FB4Callback)(u8 aid, void *data, s32 size);
typedef void (*Unk80330FD4Callback)(s32 latency, u8 aid);
typedef void (*Unk80331798Callback)(u8 aid);
typedef void (*Unk8033D13CCallback)(void **arg0, void *arg1, void *param);
typedef void (*Unk803499F0Callback)(Unk80349DE8 *socket);
typedef void (*Unk80349A88Callback)(
    Unk80349DE8 *socket, Unk80349DB8 *connection, u32 address, u16 port, s32 latency, void *message, s32 size);
typedef BOOL (*Unk80349DF0Callback)(Unk80349DE8 *socket, u32 address, u16 port, void *message, s32 size);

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

// Pseudo and authentic ids of the login, as fn_80320E98 prints them.
// size: 0x40
struct Unk80333578 {
    /* 0x00 */ u8 _unk0[0x20];
    /* 0x20 */ u32 _20;
    /* 0x24 */ u8 _unk24[0x1C];
};

// Element of the friend list passed to fn_80321BFC.
// size: 0xC
struct Unk803331D0 {
    /* 0x0 */ u32 _0;
    /* 0x4 */ u32 _4;
    /* 0x8 */ u32 _8;
};

// Value of option 0 of fn_8032488C.
// size: 0x8
struct Unk8032488C {
    /* 0x0 */ u8 _0;
    /* 0x1 */ u8 _1;
    /* 0x4 */ s32 _4;
};

// Header of the blocks of fn_8031C8EC.
// size: 0x20
struct Unk8031C8EC {
    /* 0x00 */ u32 _00; // 'DWCM'
    /* 0x04 */ u32 _04;
    /* 0x08 */ u8 _unk8[0x18];
};

// ghttp entry of the list lbl_806402F0.
// size: 0x1C
struct Unk8031CF8C {
    /* 0x00 */ u8 _unk0[0x10];
    /* 0x10 */ void *_10;
    /* 0x14 */ u8 _unk14[0x4];
    /* 0x18 */ Unk8031CF8C *_18;
};

// size: 0x8
struct Unk8031E340 {
    /* 0x0 */ Unk80349DB8 *_0;
    /* 0x4 */ s32 _4;
};

// Callbacks of a connection.
// size: 0x10
struct Unk80349A8C {
    /* 0x0 */ void (*_0)(Unk80349DB8 *connection, s32 result, void *message, s32 size);
    /* 0x4 */ void (*_4)(Unk80349DB8 *connection, void *message, s32 size, s32 arg3);
    /* 0x8 */ void (*_8)(Unk80349DB8 *connection, s32 reason);
    /* 0xC */ void (*_C)(Unk80349DB8 *connection, s32 latency);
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
    /* 0x04 */ void **_04;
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
    /* 0x008 */ u8 _unk8[0xC];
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

// State of the matching.
// size: 0x498
struct Unk8032708C {
    /* 0x000 */ u8 _unk0[0xD];
    /* 0x00D */ u8 _00D;
    /* 0x00E */ u8 _00E;
    /* 0x00F */ u8 _unkF[0x1];
    /* 0x010 */ void *_010;
    /* 0x014 */ u8 _014;
    // Read again for each of two tests in a row everywhere, where a plain u8 gives a single range test.
    /* 0x015 */ volatile u8 _015;
    /* 0x016 */ u8 _016;
    /* 0x017 */ u8 _unk17[0x3];
    /* 0x01A */ u16 _01A;
    /* 0x01C */ u32 _01C;
    /* 0x020 */ u8 _unk20[0xC4];
    /* 0x0E4 */ Unk8035E8B0 *_0E4;
    /* 0x0E8 */ u8 _unkE8[0xC4];
    /* 0x1AC */ u8 _1AC;
    /* 0x1AD */ u8 _1AD;
    /* 0x1AE */ u8 _unk1AE[0x62];
    /* 0x210 */ s32 _210;
    /* 0x214 */ u8 _unk214[0xCC];
    /* 0x2E0 */ u8 _2E0[32];
    /* 0x300 */ u32 _300;
    /* 0x304 */ u8 _unk304[0x194];
};

// Transfers with an aid.
// size: 0x38
struct Unk80330E7C {
    /* 0x00 */ u8 _unk0[0x4];
    /* 0x04 */ u8 *_04;
    /* 0x08 */ s32 _08;
    /* 0x0C */ s32 _0C;
    /* 0x10 */ s32 _10;
    /* 0x14 */ s32 _14;
    /* 0x18 */ s32 _18;
    /* 0x1C */ u8 _1C;
    /* 0x1D */ u8 _1D;
    /* 0x1E */ u8 _unk1E[0x4];
    /* 0x22 */ u16 _22;
    /* 0x24 */ u8 _unk24[0x4];
    /* 0x28 */ OSTime _28;
    /* 0x30 */ s32 _30;
    /* 0x34 */ u8 _unk34[0x4];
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
    /* 0x01C */ u8 _unk1C[0x8];
    /* 0x024 */ s32 _024;
    /* 0x028 */ s32 _028;
    /* 0x02C */ u8 _02C;
    /* 0x02D */ u8 _unk2D[0x37];
    /* 0x064 */ s32 _064;
    /* 0x068 */ u8 _unk68[0x8];
    /* 0x070 */ Unk80322260Callback _070;
    /* 0x074 */ void *_074;
    /* 0x078 */ Unk803223C4UpdateCallback _078;
    /* 0x07C */ void *_07C;
    /* 0x080 */ u8 _unk80[0x10];
    /* 0x090 */ Unk80322950Callback _090;
    /* 0x094 */ void *_094;
    /* 0x098 */ Unk80320E98 _098;
    /* 0x300 */ Unk8031F4AC _300;
    /* 0x360 */ Unk8032708C _360;
    /* 0x7F8 */ Unk80330FF4 _7F8;
};

// Array with its length.
// size: 0x18
struct Unk80335EE8 {
    /* 0x00 */ s32 _00;
    /* 0x04 */ u8 _unk4[0x14];
};

// size: >= 0x8
struct Unk8033CDDC {
    /* 0x0 */ u32 _0;
    /* 0x4 */ u32 _4;
};

// Status of a friend.
// size: 0x210
struct Unk8033D5AC {
    /* 0x000 */ s32 _000;
    /* 0x004 */ s32 _004;
    /* 0x008 */ char _008[0x100];
    /* 0x108 */ char _108[0x100];
    /* 0x208 */ u8 _unk208[0x8];
};

// gt2 connection.
// size: 0xA0
struct Unk80349DB8 {
    /* 0x00 */ u32 _00;
    /* 0x04 */ u8 _unk4[0x3C];
    /* 0x40 */ Unk803231FC *_40;
    /* 0x44 */ u8 _unk44[0x5C];
};

// gt2 socket.
// size: 0x4C
struct Unk80349DE8 {
    /* 0x00 */ s32 _00;
    /* 0x04 */ u8 _unk4[0x2C];
    /* 0x30 */ Unk80349DF0Callback _30;
    /* 0x34 */ u8 _unk34[0x18];
};

// Server in the list of fn_8035E8B0.
// size: 0x2C
struct Unk8035D660 {
    /* 0x00 */ u8 _unk0[0x2C];
};

// size: 0x7DC
struct Unk8035F028 {
    /* 0x000 */ u8 _unk0[0x4];
    /* 0x004 */ Unk80335EE8 *_004;
    /* 0x008 */ u8 _unk8[0x7D4];
};

// size: 0x840
struct Unk8035E8B0 {
    /* 0x000 */ u8 _unk0[0x4C];
    /* 0x04C */ Unk8035F028 _04C;
    /* 0x828 */ u8 _unk828[0x18];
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
void fn_8031C8E0(Unk8031C598Alloc alloc, Unk8031C598Free free);
void *fn_8031C8EC(u32 arg0, u32 size);
void *fn_8031C93C(u32 arg0, u32 size, s32 align);
void fn_8031C988(u32 arg0, void *block, u32 size);
void fn_8031CB2C(s32 arg0);
void fn_8031CB34(s32 level, const char *format, ...);
BOOL fn_8031CE5C(void *arg0);
BOOL fn_8031CEA0();
BOOL fn_8031CF54();
void fn_8031D4B0(u32 *arg0);
void fn_8031D510(Unk8031D510Callback callback);
void fn_8031D51C(Unk8031D51CCallback callback);
void fn_8031D528();
s32 fn_8031DFFC(u8 arg0, Unk8031DFFCCallback callback);
void fn_8031E014();
s32 fn_8031E08C();
s32 fn_8031E0B0(s32 idx, void *data, s32 size, s32 arg3);
void fn_8031E144(Unk80349DE8 *socket);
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
void fn_8031F4AC(Unk8031F4AC *control, void **arg1, const u16 *ingamesn, Unk803331D0 *friendList, s32 friendCount);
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
void fn_8031F888(void **arg0, Unk8031F888 *arg1);
s32 fn_8031FADC(s32 idx);
void fn_8031FC10();
s32 fn_8031FC50(s32 status, const char *statusString, const char *locationString);
void fn_8031FD74(Unk803331D0 *friendList, s32 friendCount);
s32 fn_803203F0(const Unk803331D0 *friendData, Unk8033D5AC *status);
void fn_80320A10(void **arg0, void *arg1, void *param);
BOOL fn_80320FEC();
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
s32 fn_80323404(s32 result);
void fn_803234D4(s32 error, s32 profileId, void *param);
void fn_80323574(s32 error, s32 changed, void *param);
void fn_80323E20(Unk80349DB8 *connection, void *message, s32 size, s32 arg3);
void fn_80324278(Unk80349DB8 *connection, s32 latency);
void fn_803242D0(Unk80349DE8 *socket);
BOOL fn_8032432C();
s32 fn_803243B0();
u8 fn_80324440(u8 keyId, const char *name, const s32 *value);
s32 fn_80324800(s32 idx, const char *name, s32 defaultValue);
s32 fn_8032488C(s32 option, const void *value, s32 size);
s32 fn_80324B90(s32 arg0);
BOOL fn_8032639C(Unk80349DE8 *socket, u32 address, u16 port, void *message, s32 size);
void fn_80326510(
    Unk80349DE8 *socket, Unk80349DB8 *connection, u32 address, u16 port, s32 latency, void *message, s32 size);
void fn_8032708C();
void fn_80327860(s32 arg0);
s32 fn_80327BC0();
s32 fn_80327BDC();
void fn_80327BF8();
s32 fn_80327CD4(u8 **aidList);
s32 fn_80327D00(u8 **aidList);
BOOL fn_80327F54();
void fn_8032B4BC(s32 arg0);
void fn_8032C540();
s32 fn_8032E6C4(s32 error);
void fn_8032FF1C(s32 error, const char *message);
void fn_8032FF84(u32 address, u16 port);
void fn_80330288(s32 state);
s32 fn_80330D88(u8 aid, void *data, s32 size);
s32 fn_80330E7C(u8 aid, void *buffer, u32 size);
BOOL fn_80330EEC(u8 aid);
s32 fn_80330F94(Unk80330F94Callback callback);
s32 fn_80330FB4(Unk80330FB4Callback callback);
s32 fn_80330FD4(Unk80330FD4Callback callback);
void fn_80330FF4(Unk80330FF4 *control);
void fn_8033102C(Unk80349DB8 *connection, void *message, s32 size, s32 arg3);
void fn_80331168(Unk80349DB8 *connection, s32 latency);
void fn_803313D4(s32 aid);
void fn_80331798(u8 aid, const void *data, s32 size);
s32 fn_803331D0(const Unk803331D0 *friendData);
s32 fn_80333578(const Unk80333578 *loginIds);
void fn_80333584(Unk80333578 *loginIds);
void fn_80333588(Unk80333578 *loginIds);
s32 fn_803336FC(const Unk80333578 *loginIds, const Unk803331D0 *friendData);
u64 fn_803338A4(const Unk80333578 *loginIds);
void fn_80334238();
s32 fn_803349C8();
s32 fn_80334A88();
s32 fn_80335DB4();
s32 fn_80337FA8(s32 arg0);
s32 fn_8033CE38(void **arg0);
s32 fn_8033D13C(void **arg0, s32 arg1, s32 arg2, s32 arg3, Unk8033D13CCallback callback, void *param);
s32 fn_8033D794(void **arg0, s32 profileId);
s32 fn_8033D80C(void **arg0, s32 profileId);
void fn_80349848(Unk80349DB8 *connection, s32 arg1);
s32 fn_803499F0(Unk80349DE8 **socket, const char *address, s32 arg2, s32 arg3, Unk803499F0Callback callback);
void fn_803499F8(Unk80349DE8 *socket);
void fn_80349A88(Unk80349DE8 *socket, Unk80349A88Callback callback);
s32 fn_80349C3C(Unk80349DB8 *connection, const void *message, s32 size, s32 arg3);
void fn_80349D38(Unk80349DB8 *connection);
void fn_80349D3C(Unk80349DB8 *connection);
void fn_80349D50(Unk80349DE8 *socket);
s32 fn_80349D84(const Unk80349DB8 *connection);
u32 fn_80349DB8(const Unk80349DB8 *connection);
s32 fn_80349DC8(const Unk80349DB8 *connection);
s32 fn_80349DE8(const Unk80349DE8 *socket);
void fn_80349DF0(Unk80349DE8 *socket, Unk80349DF0Callback callback);
Unk803231FC *fn_80349E00(const Unk80349DB8 *connection);
void fn_8034CC6C(Unk80349DB8 *connection);
const char *fn_8034DB4C(u32 address, u16 port, char *text);
void fn_8034E5C0(void *arg0);
void fn_8034E634(void *arg0);
void fn_80353EC8();
void fn_80353F18();
void fn_803541D0();
s32 fn_8035858C();
s32 fn_803585A4();
s32 fn_8035D660(Unk8035D660 *server, const char *name, s32 defaultValue);
void fn_8035E49C(Unk8035E8B0 *arg0);
Unk8035D660 *fn_8035E8B0(Unk8035E8B0 *arg0, s32 idx);
Unk8035D660 *fn_8035F028(Unk8035F028 *arg0, s32 idx);
}
