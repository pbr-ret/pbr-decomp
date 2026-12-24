#pragma once

#include <revolution/so/SOBasic.h>
#include <revolution/types.h>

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
s32 fn_803394D4();
}
