#pragma once

#include ".unsorted/8025B6E8.hpp"
#include ".unsorted/8026138C.hpp"
#include ".unsorted/80262E90.hpp"
#include ".unsorted/80263CBC.hpp"

#include <revolution/mem.h>
#include <revolution/types.h>

// Owner of the three gsapi::WiFi objects, of which one is active at a time.
// size: 0x18
class Unk8025DF80 {
public:
    static void fn_8025DF80(MEMHeapHandle heap);
    void *fn_8025DFC0(u32 size);
    void fn_8025DFC8(void *block);
    static Unk8025DF80 *fn_8025DFD0();
    s32 fn_8025DFD8();
    s32 fn_8025E0A8();
    s32 fn_8025E0B0();
    s32 fn_8025E0F0();
    s32 fn_8025E124();
    s32 fn_8025E158();
    void fn_8025E18C();
    gsapi::WiFi *fn_8025E2B8();
    Unk8025CEF8 *fn_8025E304();
    gsapi::WiFiMP *fn_8025E30C();
    gsapi::WiFiMPDL *fn_8025E314();
    gsapi::WiFiNetwork *fn_8025E31C();
    u32 fn_8025E324();

    /* 0x00 */ void *_00;
    /* 0x04 */ s32 _04; // active object: 0 none, 1 _08, 2 _0C, 3 _10
    /* 0x08 */ gsapi::WiFiMP *_08;
    /* 0x0C */ gsapi::WiFiMPDL *_0C;
    /* 0x10 */ gsapi::WiFiNetwork *_10;
    /* 0x14 */ Unk8025CEF8 *_14;
};
