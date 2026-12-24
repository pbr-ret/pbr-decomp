#include ".unsorted/80044F28.hpp"

#include "common.hpp"

extern "C" {

extern Unk8063EAB8 *lbl_8063EAB8;

u8 fn_80044FB0(u8 *p) {
    return *(u8 *)(p + 0x3f);
}
}

Unk8063EAB8 *fn_80045590() {
    return lbl_8063EAB8;
}

// TODO Name; script command 0x79 of fn_8002CB00, removes the particles at 0x15C
void fn_8004746C(Unk8063EAB8 *arg0) {
    fn_800470B4(arg0, 0);
}
