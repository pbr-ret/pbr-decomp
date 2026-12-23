#include ".unsorted/8004F37C.hpp"

#include "common.hpp"

/* 0x8063EB10 */ extern Unk8004F424 *lbl_8063EB10;

extern "C" {
void fn_8004F418(void) {}
}

// TODO Name
Unk8004F424 *fn_8004F41C() {
    return lbl_8063EB10;
}

// TODO Name
Unk8004F4D4 *Unk8004F424::fn_8004F4C4() {
    return _4;
}

extern "C" {
void fn_8004F900(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);

void fn_8004F4CC(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    fn_8004F900(*(u32 *)(a0 + 0x4), a1, a2, a3, a4, a5, a6, a7);
}
}
