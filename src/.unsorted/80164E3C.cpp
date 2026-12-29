#include ".unsorted/80164E3C.hpp"

#include ".unsorted/8015D390.hpp"
#include ".unsorted/8025DF80.hpp"
#include ".unsorted/802674CC.hpp"

#include <string.h>

#include "common.hpp"

/* lbl_8063F0A0 */ s32 lbl_8063F0A0;

// TODO role: copies the buffer from fn_8015F704 into the one fn_802674CC returns, then calls fn_802676A8
void fn_80164E3C(void) {
    void *source = fn_8015F704();
    void *dest = Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_802674CC();
    u32 size = Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_802674D4();
    memcpy(dest, source, size);
    Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_802676A8();
}

// TODO role: copies the buffer the other way when fn_80267688 allows it; returns 1 when it did something
s32 fn_80164EA8(void) {
    if (Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_80267688() == 0) {
        if (lbl_8063F0A0 != 0) {
            lbl_8063F0A0 = 0;
            return 1;
        }
        return 0;
    }
    void *dest = fn_8015F704();
    void *source = Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_802674CC();
    u32 size = Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_802674D4();
    memcpy(dest, source, size);
    Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_802676A8();
    lbl_8063F0A0 = 0;
    return 1;
}

// TODO role: forwards to fn_802677F8
u64 fn_80164F58(void) {
    return Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_802677F8();
}
