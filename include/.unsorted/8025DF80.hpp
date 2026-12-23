#pragma once

#include <revolution/types.h>

namespace gsapi {
class WiFiNetwork;
}

struct Unk8025DF80 {
    /* 0x00 */ u8 unk00[4];
    /* 0x04 */ u32 _04;
    /* 0x08 */ u32 _08;
    /* 0x0C */ u32 _0C;
    /* 0x10 */ gsapi::WiFiNetwork *_10;
    /* 0x14 */ u32 _14;
    // size: unknown
};

/* lbl_8063F998 */ extern Unk8025DF80 *lbl_8063F998;

void *fn_8025DFC0(Unk8025DF80 *arg0, u32 arg1);
void fn_8025DFC8(Unk8025DF80 *arg0, void *block);
Unk8025DF80 *fn_8025DFD0();
gsapi::WiFiNetwork *fn_8025E31C(Unk8025DF80 *obj);
