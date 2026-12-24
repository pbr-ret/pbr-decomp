#pragma once

#include <revolution/types.h>

struct Party;
struct Unk80177458;
struct Unk80177580;

s32 fn_801679F8(u8 arg0, s32 player);
s32 fn_80167A30(u32 arg0);
void fn_80167A60();
s32 fn_80167AA0(s32 arg0);
void fn_80167B30(u8 arg0, u32 arg1);
void fn_80167BAC(u8 arg0, u32 arg1, u32 arg2);
u32 fn_80167C4C(u8 arg0);
u8 fn_80167C94(u8 arg0, Unk80177458 *arg1);
s32 fn_80167D60(u8 arg0, Party *party, const char *name);
u8 fn_80167E20(u8 arg0, Unk80177580 *arg1);
u8 fn_80167EEC(u8 arg0, u16 *text, const char *name);
u8 fn_80167FB8(u8 arg0, u16 *text);
u8 fn_80167FC4(u8 arg0, u16 *text);
u8 fn_80167FD0(u8 arg0, u16 *text, s32 arg2);
u8 fn_80167FDC(u8 arg0, u16 value, const char *name);
u8 fn_80168054(u8 arg0);
u8 fn_80168064(u8 arg0);
u8 fn_80168074(u8 arg0);
u8 fn_80168084(u8 arg0, Party *party);
s32 fn_801680B0(u8 arg0, void *data);
s32 fn_80168100(u8 arg0, const void *data);
void *fn_80168148(u8 arg0, void *dst);
s32 fn_801681D4(u8 arg0, void *data);
void *fn_80168224(u8 arg0, void *dst);
