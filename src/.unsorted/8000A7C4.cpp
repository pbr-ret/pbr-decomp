#include ".unsorted/8000A7C4.hpp"

#include ".unsorted/80226364.hpp"

#include "common.hpp"

extern "C" {

extern u8 lbl_80405F20[];

void fn_8000A810(void) {}
void fn_8000A9B4(void) {}
}

namespace gsapi {

// TODO Name
u32 FloorModuleInterface::fn_8000AA80() {
    return 0;
}

// TODO Name
s32 FloorModuleInterface::fn_8000AA88(s32) {
    return 0;
}

// TODO Name
void FloorModuleInterface::fn_8000AA90(s32, void *, u32) {}

// TODO Name
void FloorModuleInterface::fn_8000AA94(s32, void *, u32) {}

} // namespace gsapi

extern "C" {

u8 *fn_8000AA98(void) {
    return lbl_80405F20;
}
}
