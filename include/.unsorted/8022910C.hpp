#pragma once

#include <revolution/types.h>

namespace GSscript {

// A script, that runs its functions in threads. The name is the RTTI name of the base class of AppScript.
// size: >= 0x98C
class Tiga {
public:
    // TODO Name; stops the thread arg0
    void fn_8022A8A8(s32 arg0);
    // TODO Name; whether the thread arg0 still runs
    BOOL fn_8022A900(s32 arg0);
    // TODO Name; stops all the threads
    void fn_8022A940();

private:
    /* 0x000 */ u8 _unk000[0x98C]; // The vtable pointer is at 0x988
};

} // namespace GSscript
