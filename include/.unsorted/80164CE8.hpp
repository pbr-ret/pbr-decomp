#pragma once

#include <revolution/types.h>
#include <string.h>

// Data being sent to a connection, in the array of 80163674.
// size: 0x50
struct Unk80164CE8 {
    Unk80164CE8();

    BOOL isFree() const {
        return _02 == 0 && _08 == NULL;
    }

    void clear() {
        _00 = 0;
        _02 = 0;
        _4C = 0;
        _08 = NULL;
        memset(_0C, 0, sizeof(_0C));
    }

    /* 0x00 */ u16 _00; // connection
    /* 0x02 */ u16 _02; // transfer of the gsapi::WiFi object, 0 for none
    /* 0x04 */ s32 _04; // size of _08
    /* 0x08 */ void *_08;
    /* 0x0C */ char _0C[0x40]; // name of the data
    /* 0x4C */ u16 _4C;        // never set; when it is not 0, fn_80164518 retries a transfer that fails
    /* 0x4E */ u8 _unk4E[0x2];
};

s32 fn_80164D04();
BOOL fn_80164D78();
s32 fn_80164DA8();
