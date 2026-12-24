// Imported from koopthekoopa/wii-ipl (CC0), libs/RVL_SDK/src/pad/Pad.c; only __PADSpec and __PADDisableRecalibration
#include ".unsorted/802A5B28.hpp"

#include <private/os.h>
#include <private/pad.h>
#include <revolution/os.h>

extern "C" {

/* 0x806400F0 */ u32 __PADSpec;

BOOL __PADDisableRecalibration(BOOL disable) {
    BOOL enabled;
    BOOL prev;

    enabled = OSDisableInterrupts();
    prev = (__OSPADButton & 0x40) ? TRUE : FALSE;
    __OSPADButton &= ~0x40;
    if (disable) {
        __OSPADButton |= 0x40;
    }

    OSRestoreInterrupts(enabled);
    return prev;
}

} // extern "C"
