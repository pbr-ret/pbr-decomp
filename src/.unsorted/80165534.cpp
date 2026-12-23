#include ".unsorted/80165534.hpp"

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
void fn_80166C14(u8 *p, u32 v) {
    *(u32 *)(p + 0x1968) = v;
}
u32 fn_80166C1C(u8 *p) {
    return *(u32 *)(p + 0x1968);
}
void fn_80166D3C(u8 *p, u32 v) {
    *(u32 *)(p + 0x860) = v;
}
}

// TODO Name
s32 fn_80166D44(Unk80165894 *arg0) {
    return arg0->_860;
}
