#include ".unsorted/80294B5C.hpp"

#include <revolution/axfx.h>

#include "common.hpp"

void AXFXReverbStdCallback(void *chans, void *context) {
    AXFXReverbStdExpCallback(chans, static_cast<AXFX_REVERBSTD_EXP *>(context));
}
