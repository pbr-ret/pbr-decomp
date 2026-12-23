#include ".unsorted/80165534.hpp"

#include <string.h>

#include "common.hpp"

// TODO Name: called by 8016A25C, and by fn_80164518 when data could not be sent to the connection
void fn_80166AA0(Unk80165894 *arg0) {
    arg0->_864 = TRUE;
}

// TODO Name: the address that fn_80165A74 reads from the gsapi::WiFi object
u8 *fn_80166AAC(Unk80165894 *arg0) {
    return arg0->_02;
}

// TODO Name
u32 fn_80166AB4(Unk80165894 *arg0) {
    return arg0->_854;
}

// TODO Name
u32 fn_80166ABC(Unk80165894 *arg0) {
    return arg0->_84C;
}

// TODO Name
u32 fn_80166AC4(Unk80165894 *arg0) {
    return arg0->_858;
}

// TODO Name
u32 fn_80166ACC(Unk80165894 *arg0) {
    return arg0->_85C;
}

extern "C" {
BOOL fn_80166AF0(u8 *p) {
    return *(u32 *)(p + 0x1884) != 0;
}
}

// TODO Name: called by fn_80167820 with the received value, and by fn_80167BAC with -1 before a command is sent
void fn_80166C14(Unk80165894 *arg0, u32 arg1) {
    arg0->_1968 = arg1;
}

// TODO Name: only called by fn_80167C4C
u32 fn_80166C1C(Unk80165894 *arg0) {
    return arg0->_1968;
}

// TODO Name: called by fn_80168148 and fn_80165960
void fn_80166C24(Unk80165894 *arg0) {
    arg0->_18C4 = FALSE;
    memset(arg0->_18C8, 0, sizeof(arg0->_18C8));
}

// TODO Name: called by fn_80167874 and fn_80167994
void fn_80166C3C(Unk80165894 *arg0, const void *arg1) {
    memcpy(arg0->_18C8, arg1, sizeof(arg0->_18C8));
    arg0->_18C4 = TRUE;
}

// TODO Name: only called by fn_80168148
u8 *fn_80166C78(Unk80165894 *arg0) {
    if (arg0->_18C4) {
        return arg0->_18C8;
    }
    return NULL;
}

// TODO Name: called by fn_80168224 and fn_80165960
void fn_80166C94(Unk80165894 *arg0) {
    arg0->_18D4 = FALSE;
    memset(arg0->_18D8, 0, sizeof(arg0->_18D8));
}

// TODO Name: only called by fn_801678B4
void fn_80166CAC(Unk80165894 *arg0, const void *arg1) {
    memcpy(arg0->_18D8, arg1, sizeof(arg0->_18D8));
    arg0->_18D4 = TRUE;
}

// TODO Name: only called by fn_80168224
u8 *fn_80166CE8(Unk80165894 *arg0) {
    if (arg0->_18D4) {
        return arg0->_18D8;
    }
    return NULL;
}

// TODO Name: only called by fn_801678F4
void fn_80166D14(Unk80165894 *arg0, const void *arg1) {
    memcpy(arg0->_1958, arg1, sizeof(arg0->_1958));
}

// TODO Name: called by fn_80167934 with the received result of the check started by fn_80163CB4
void fn_80166D3C(Unk80165894 *arg0, s32 arg1) {
    arg0->_860 = arg1;
}

// TODO Name
s32 fn_80166D44(Unk80165894 *arg0) {
    return arg0->_860;
}
