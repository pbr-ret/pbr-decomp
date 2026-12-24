#pragma once

#include <revolution/types.h>

struct BattleSystem;
struct Party;
struct Pokemon;

s32 fn_80176EB4(u16 *dst, const u16 *src, u32 maxLength);
// TODO Name; converts a text of at most length characters, terminator included, and returns the number of characters
u32 fn_80177080(u16 *dst, const u16 *src, u32 length);
s32 fn_8017714C(char *dst, const u16 *src, s32 size);
s32 fn_8017722C(char *dst, const u16 *src, s32 size);
u8 fn_80177458(u32 battleType, u8 trainer, Party *party);
u8 fn_80177580(BattleSystem *battleSys, u8 battler, s32 arg2, s32 arg3, u32 arg4);
u8 fn_80177A48(u8 arg0, u16 *text, s32 arg2);
u8 fn_80177A5C(BattleSystem *battleSys, s32 battler, u16 message, Pokemon *mon);
void fn_80177BD4(s32 arg0, u32 arg1);
u8 fn_80177BDC(s32 arg0, s32 arg1);
