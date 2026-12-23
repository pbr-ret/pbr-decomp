#include ".unsorted/8025DF80.hpp"

#include ".unsorted/8025E348.hpp"

#include "common.hpp"

/* 0x8063F998 */ extern Unk8025DF80 *lbl_8063F998;

// TODO Name: allocates from the heap given to fn_8025DF80
void *Unk8025DF80::fn_8025DFC0(u32 size) {
    return fn_8025E474(size);
}

// TODO Name: frees a block of fn_8025DFC0
void Unk8025DF80::fn_8025DFC8(void *block) {
    fn_8025E4D0(block);
}

// TODO Name: instance getter, called before every use of the class
Unk8025DF80 *Unk8025DF80::fn_8025DFD0() {
    return lbl_8063F998;
}

// TODO Name: 80162B70, 80164CE8 and 80165534 branch on the result
s32 Unk8025DF80::fn_8025E0A8() {
    return _04;
}

extern "C" {
void fn_8025E120(void) {}
void fn_8025E154(void) {}
void fn_8025E188(void) {}
}

// TODO Name: only called by 8025EC68
Unk8025CEF8 *Unk8025DF80::fn_8025E304() {
    return _14;
}

// TODO Name
gsapi::WiFiMP *Unk8025DF80::fn_8025E30C() {
    return _08;
}

// TODO Name
gsapi::WiFiMPDL *Unk8025DF80::fn_8025E314() {
    return _0C;
}

// TODO Name
gsapi::WiFiNetwork *Unk8025DF80::fn_8025E31C() {
    return _10;
}

// TODO Name: only called by 80166D6C, which ignores the result
u32 Unk8025DF80::fn_8025E324() {
    return fn_8025E370();
}
