#include ".unsorted/80204058.hpp"

#include "gs/GShierarchyModule.hpp"

#include "common.hpp"

extern Unk802054E0Callback lbl_8063F494;

// TODO Sets the function called when a particle hits a volume.
void fn_802054E0(Unk802054E0Callback callback) {
    lbl_8063F494 = callback;
}

extern "C" {

GSrenderLight **fn_802054E8(u8 *count) {
    *count = GShierarchyModule::lbl_8063F46D;
    return GShierarchyModule::lbl_804920B0;
}

void fn_80205914(u8 *p, u32 v) {
    p[0] = v >> 24;
    p[1] = v >> 16;
    p[2] = v >> 8;
    p[3] = v;
}
}
