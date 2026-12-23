#pragma once

#include <revolution/types.h>

typedef void *(*Unk8031C598Alloc)(u32 name, u32 size, s32 align);
typedef void (*Unk8031C598Free)(u32 name, void *block, u32 size);
typedef void (*Unk8031D510Callback)(u32 idx, void *data, s32 size);
typedef void (*Unk8031D51CCallback)(s32 size, u32 idx);
typedef void (*Unk8031DFFCCallback)(s32 result);
typedef void (*Unk8031F484Callback)(s32 idx, void *param);
typedef void (*Unk80322260Callback)(s32 result, s32 arg1, void *param);
typedef void (*Unk803223C4UpdateCallback)(s32 result, s32 changed, void *param);
typedef void (*Unk803223C4StatusCallback)(s32 idx, u8 status, const char *statusString, void *param);
typedef void (*Unk803223C4DeleteCallback)(s32 arg0, s32 arg1, void *param);
typedef void (*Unk803224B0Callback)(s32 result, s32 cancel, void *param);
typedef s32 (*Unk803224B0EvalCallback)(s32 idx, void *param);
typedef void (*Unk803225B8Callback)(s32 result, s32 cancel, s32 arg2, s32 arg3, s32 idx, void *param);
typedef void (*Unk803225B8NewClientCallback)(s32 idx, void *param);
typedef void (*Unk80322950Callback)(s32 result, s32 arg1, s32 arg2, u8 aid, s32 idx, void *param);
typedef void (*Unk80330F94Callback)(s32 size, u8 aid);
typedef void (*Unk80330FB4Callback)(u8 aid, void *data, s32 size);
typedef void (*Unk80330FD4Callback)(s32 latency, u8 aid);

// User data passed to fn_80321BFC.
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
    /* 0x4 */ u8 _unk4[0x8];
};

// Value of option 0 of fn_8032488C.
// size: 0x8
struct Unk8032488C {
    /* 0x0 */ u8 _0;
    /* 0x1 */ u8 _1;
    /* 0x4 */ s32 _4;
};

// The library is C code.
extern "C" {
s32 fn_8031C2B4(const char *src, u32 srcSize, void *dst, u32 dstSize);
s32 fn_8031C48C(s32 *code);
s32 fn_8031C4A4(s32 *code, s32 *type);
void fn_8031C550();
s32 fn_8031C598(s32 arg0, const char *gameName, u32 gameCode, Unk8031C598Alloc alloc, Unk8031C598Free free);
void fn_8031C890();
void fn_8031CB2C(s32 arg0);
void fn_8031D4B0(u32 *arg0);
void fn_8031D510(Unk8031D510Callback callback);
void fn_8031D51C(Unk8031D51CCallback callback);
void fn_8031D528();
s32 fn_8031DFFC(u8 arg0, Unk8031DFFCCallback callback);
void fn_8031E014();
s32 fn_8031E08C();
s32 fn_8031E0B0(u16 idx, void *data, s32 size, s32 arg3);
u8 fn_8031F198(const Unk803331D0 *friendData, u8 *maxEntry, u8 *numEntry, char *statusString);
s32 fn_8031F2E4(const void *data, u32 size);
BOOL fn_8031F484(Unk8031F484Callback callback, void *param);
void fn_80321BFC(void *control,
                 Unk80333578 *userData,
                 s32 productId,
                 const char *gameName,
                 const char *secretKey,
                 s32 sendBufferSize,
                 s32 recvBufferSize,
                 Unk803331D0 *friendList,
                 s32 friendListLength);
void fn_80321E84();
void fn_80321FEC();
s32 fn_80322260(const u16 *playerName, s32 arg1, Unk80322260Callback callback, void *param);
s32 fn_803223C4(s32 arg0,
                Unk803223C4UpdateCallback updateCallback,
                void *updateParam,
                Unk803223C4StatusCallback statusCallback,
                void *statusParam,
                Unk803223C4DeleteCallback deleteCallback,
                void *deleteParam);
s32 fn_803224B0(u8 numEntry,
                const char *filter,
                Unk803224B0Callback callback,
                void *param,
                Unk803224B0EvalCallback evalCallback,
                void *evalParam);
s32 fn_803225B8(u8 numEntry,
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
u32 fn_80322C58();
s32 fn_80322DC8(u8 aid);
s32 fn_80322E74();
BOOL fn_8032432C();
s32 fn_803243B0();
u8 fn_80324440(u8 keyId, const char *name, const s32 *value);
s32 fn_80324800(s32 idx, const char *name, s32 defaultValue);
s32 fn_8032488C(s32 option, const void *value, s32 size);
s32 fn_80330D88(u8 aid, void *data, s32 size);
s32 fn_80330E7C(u8 aid, void *buffer, u32 size);
BOOL fn_80330EEC(u8 aid);
s32 fn_80330F94(Unk80330F94Callback callback);
s32 fn_80330FB4(Unk80330FB4Callback callback);
s32 fn_80330FD4(Unk80330FD4Callback callback);
s32 fn_803331D0(const Unk803331D0 *friendData);
s32 fn_80333578(const Unk80333578 *userData);
void fn_80333584(Unk80333578 *userData);
u64 fn_803338A4(const Unk80333578 *userData);
s32 fn_80335DB4();
}
