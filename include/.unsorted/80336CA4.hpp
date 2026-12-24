#pragma once

#include ".unsorted/8033F008.hpp"

#include <revolution/so/SOBasic.h>
#include <revolution/types.h>

// Errors of the functions of an Unk8033C430.
enum Unk8033C430Error {
    UNK_8033C430_NONE       = 0,
    UNK_8033C430_NO_POINTER = 1, // a parameter is NULL, or the number of bits is too high
    UNK_8033C430_ENDED      = 3  // data is added after the end
};

// What fn_80339694 encrypts.
// size: 0x80
struct Unk80339694Block {
    /* 0x00 */ u8 _00;
    /* 0x01 */ u8 _01;
    /* 0x02 */ u8 _02[0x7E]; // random bytes that are not 0, a byte 0, and the data
};

// Status of a friend.
// size: 0x210
struct Unk8033D5AC {
    /* 0x000 */ s32 _000; // profile id
    /* 0x004 */ s32 _004;
    /* 0x008 */ char _008[0x100];
    /* 0x108 */ char _108[0x100];
    /* 0x208 */ u32 _208; // IP address
    /* 0x20C */ s32 _20C; // port
};

// Functions given to fn_803392F8.
// size: 0x10
struct Unk80610928 {
    /* 0x0 */ void *(*mAllocate)(u32 size);
    /* 0x4 */ void (*mFree)(void *block);
    /* 0x8 */ void *(*mReallocate)(void *block, u32 size);
    /* 0xC */ void *(*mAllocateAligned)(u32 align, u32 size);
};

// Question that fn_80339358 sends to "%s.available.gs.nintendowifi.net".
// size: 0x58
struct Unk80610B78 {
    /* 0x00 */ s32 _00;          // socket, or -1
    /* 0x04 */ SOSockAddrIn _04; // address of the server
    /* 0x0C */ u8 _0C[0x40];     // question
    /* 0x4C */ s32 _4C;          // length of the question
    /* 0x50 */ u32 _50;          // time in ms at which the question was sent last
    /* 0x54 */ s32 _54;          // number of times it was sent again
};

// Time that a function takes.
// size: 0x10
struct Unk80610BD0 {
    /* 0x0 */ u32 _0; // time of the start
    /* 0x4 */ u32 _4; // total time
    /* 0x8 */ s32 _8; // number of starts
    /* 0xC */ u32 _C; // 1 between the start and the end
};

// The library is C code. 8033F008.hpp has the other prototypes of this range.
extern "C" {
void fn_80336F54(u32 *state, u8 *block);
s32 fn_80337D40(s32 socket, s32 arg1);
s32 fn_80337D74(s32 socket, SOSockAddrIn *address, s32 *length);
BOOL fn_80338728(s32 socket, s32 size);
s32 fn_80338784(s32 socket);
s32 fn_803387E8(s32 socket);
BOOL fn_80338894(s32 socket);
BOOL fn_80338A90(SOInAddr *address);
char *fn_80338F74(char *text);
u32 fn_80339020();
s32 fn_803394D4();
s32 fn_80339694(const Unk80339694 *key, const u8 *data, u32 length, u8 *destination);
BOOL fn_803397B0(Unk8033BF10 *number, u32 count);
BOOL fn_80339868(const Unk8033BF10 *number0, const Unk8033BF10 *number1, u32 *count);
s32 fn_80339904(const u32 *words0, u32 count0, const u32 *words1, u32 count1);
BOOL fn_803399C0(
    const u32 *words0, u32 count0, const u32 *words1, u32 count1, u32 *result, u32 *resultCount, u32 limit);
BOOL fn_80339C48(const u32 *words0, u32 count0, const u32 *words1, u32 count1, u32 *result, u32 *resultCount);
BOOL fn_80339F94(
    const u32 *words0, u32 count0, const u32 *words1, u32 count1, u32 *result, u32 *resultCount, u32 limit);
BOOL fn_8033A1CC(
    const u32 *words, u32 count, const Unk8033BF10 *divisor, Unk8033BF10 *quotient, Unk8033BF10 *remainder);
BOOL fn_8033A67C(u32 *words, u32 count, const u32 *divisor, u32 divisorCount, s32, u32 *digit);
BOOL fn_8033A8DC(const Unk8033BF10 *number0, const Unk8033BF10 *number1, Unk8033BF10 *result);
BOOL fn_8033AB70(const u32 *words0, const u32 *words1, u32 count, u32 *result, u32 *resultCount, u32 limit);
BOOL fn_8033ADE8(const Unk8033BF10 *number, const Unk8033BF10 *modulus, Unk8033BF10 *result);
BOOL fn_8033B3E8(const Unk8033BF10 *base, const Unk8033BF10 *exponent, const Unk8033BF10 *modulus, Unk8033BF10 *result);
BOOL fn_8033BA0C(
    Unk8033BF10 *number0, Unk8033BF10 *number1, const Unk8033BF10 *modulus, u32 inverse, Unk8033BF10 *result);
BOOL fn_8033BF10(Unk8033BF10 *number);
void fn_8033BF60(Unk8033C2A4 *cipher, const u8 *key, s32 length);
void fn_8033C2A4(Unk8033C2A4 *cipher, const u8 *source, u8 *destination, s32 length);
s32 fn_8033C430(Unk8033C430 *state);
s32 fn_8033C49C(Unk8033C430 *state, u8 *hash);
s32 fn_8033C68C(Unk8033C430 *state, const u8 *data, u32 size);
void fn_8033C7A0(Unk8033C430 *state);
void fn_8033CCB4(Unk8033C430 *state);
Unk8033FC68Result fn_8033CDEC(Unk8033DB54 **connection, s32 arg1, s32 arg2, s32 arg3);
void fn_8033CE18(Unk8033DB54 **connection);
Unk8033FC68Result fn_8033CE38(Unk8033DB54 **connection);
Unk8033FC68Result fn_8033CE74(Unk8033DB54 **connection, s32 index, Unk8033CE74Callback callback, void *param);
Unk8033FC68Result fn_8033CEE4(Unk8033DB54 **connection,
                              const char *arg1,
                              const char *arg2,
                              s32 arg3,
                              BOOL wait,
                              Unk8033CE74Callback callback,
                              void *param);
void fn_8033D010(Unk8033DB54 **connection);
Unk8033FC68Result fn_8033D06C(Unk8033DB54 **connection,
                              const char *arg1,
                              const char *arg2,
                              const char *arg3,
                              const char *arg4,
                              const char *arg5,
                              s32 arg6,
                              BOOL wait,
                              Unk8033CE74Callback callback,
                              void *param);
Unk8033FC68Result
fn_8033D13C(Unk8033DB54 **connection, s32 profileId, s32 arg2, BOOL wait, Unk8033CE74Callback callback, void *param);
Unk8033FC68Result fn_8033D21C(Unk8033DB54 **connection, s32 arg1, const char *arg2);
Unk8033FC68Result fn_8033D3FC(Unk8033DB54 **connection, s32 profileId);
Unk8033FC68Result fn_8033D46C(Unk8033DB54 **connection, s32 profileId);
Unk8033FC68Result fn_8033D564(Unk8033DB54 **connection, s32 *count);
Unk8033FC68Result fn_8033D5AC(Unk8033DB54 **connection, s32 index, Unk8033D5AC *status);
Unk8033FC68Result fn_8033D6FC(Unk8033DB54 **connection, s32 profileId, s32 *index);
BOOL fn_8033D794(Unk8033DB54 **connection, s32 profileId);
Unk8033FC68Result fn_8033D80C(Unk8033DB54 **connection, s32 profileId);
Unk8033FC68Result fn_8033DABC(Unk8033DB54 **connection, s32 profileId, const char *message);
Unk8033FC68Result fn_8033DB54(Unk8033DB54 **connection, s32 arg1, s32 arg2, s32 arg3);
void fn_8033DD18(Unk8033DB54 **connection);
BOOL fn_8033DD6C(Unk8033DB54 **, Unk80345578 *profile, void *);
Unk8033FC68Result fn_8033DD88(Unk8033DB54 **connection);
Unk8033FC68Result fn_8033DEC8(Unk8033DB54 **connection);
Unk8033FC68Result fn_8033E1AC(Unk8033DB54 **connection, s32 id);
Unk8033FC68Result fn_8033EDDC(Unk8033DB54 **connection, s32 profileId, s32 type, const char *message);
Unk8033FC68Result fn_8033EED0(Unk8033DB54 **connection, s32 profileId, s32 type, const char *message, s32 arg4);
Unk8033FC68Result fn_8033F008(Unk8033DB54 **connection, s32 profileId);
Unk8033FC68Result fn_80340000(Unk8033DB54 **connection, s32 id);
Unk8033FC68Result fn_8034046C(Unk8033DB54 **connection,
                              const char *arg1,
                              const char *arg2,
                              const char *arg3,
                              const char *arg4,
                              const char *arg5,
                              const char *arg6,
                              const char *arg7,
                              s32 arg8,
                              s32 arg9,
                              BOOL wait,
                              Unk8033CE74Callback callback,
                              void *param);
Unk8033FC68Result fn_80342C80(Unk8033DB54 **connection, s32 arg1, const char *arg2);
Unk8033FC68Result
fn_80343854(Unk8033DB54 **connection, s32 profileId, s32 arg2, BOOL wait, Unk8033CE74Callback callback, void *param);
Unk8033FC68Result fn_80344C7C(Unk8033DB54 **connection);
Unk8033FC68Result fn_80345098(Unk8033DB54 **connection, Unk80344F40 *peer);
Unk80345578 *fn_80345C68(Unk8033DB54 **connection, s32 index);
Unk8033FC68Result fn_80345FD0(Unk8033DB54 **connection,
                              const char *arg1,
                              const char *arg2,
                              const char *arg3,
                              const char *arg4,
                              const char *arg5,
                              s32 arg6,
                              s32 arg7,
                              BOOL wait,
                              Unk8033CE74Callback callback,
                              void *param);
}
