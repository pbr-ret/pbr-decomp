#pragma once

#include ".unsorted/8022D72C.hpp"

#include <revolution/types.h>

class CChank;
struct Unk8002A3F4;

// TODO Name; receives the messages of the conversion errors and does nothing with them
void fn_8022910C(const char *message);

namespace GSscript {

// A script. The name is the RTTI name of the base class of AppScript.
// size: 0x98C
class Tiga {
public:
    /* 0x000 */ u8 _unk000[0x914];
    /* 0x914 */ Unk8002A3F4 *_914;
    /* 0x918 */ u8 _unk918[0x24];
    /* 0x93C */ u8 _93C;
    /* 0x940 */ s32 _940;
    /* 0x944 */ u8 _unk944[0x14];
    // The string table of the script, the data of its STRG block. fn_80027B4C also converts values
    // to strings in it, which overwrites the table. The game does this.
    /* 0x958 */ char *_958;
    /* 0x95C */ u8 _unk95C[0x10];
    // Number of entries of _970
    /* 0x96C */ s32 _96C;
    /* 0x970 */ void **_970;
    /* 0x974 */ u8 _unk974[0x14];

    // vtable pointer: 0x988
    /* 0x08 */ virtual s32 fn_80229E94(s32 arg0, s32 arg1, Unk8022DD34 *arg2, Unk8022DD34 *arg3);
    /* 0x0C */ virtual s32 fn_80229E9C(s32 arg0, Unk8022DD34 *arg1, Unk8022DD34 *arg2);
    /* 0x10 */ virtual s32 fn_80229EA4(Unk8022DD34 *arg0, s32 arg1);
    /* 0x14 */ virtual s32 fn_80229EAC();
    /* 0x18 */ virtual void fn_8022D708(CChank *blocks);
    /* 0x1C */ virtual void fn_8022D704();
    /* 0x20 */ virtual ~Tiga();

    Tiga();
    void fn_80229EB4(void *file);
    // TODO Name; runs a function of the script, with argCount arguments
    s32 fn_8022A2B4(s32 function, Unk8022DD34 *args, s32 argCount, s32 arg3);
    // TODO Name; stops the thread arg0
    void fn_8022A8A8(s32 arg0);
    // TODO Name; whether the thread arg0 still runs
    s32 fn_8022A900(s32 arg0);
    // TODO Name; stops all the threads
    void fn_8022A940();
    // TODO Name; returns the id of a function of the script
    s32 fn_8022D02C(const char *name);
};

} // namespace GSscript
