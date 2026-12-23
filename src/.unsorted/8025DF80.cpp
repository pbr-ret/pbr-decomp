#include ".unsorted/8025DF80.hpp"

#include ".unsorted/8025E348.hpp"

#include "common.hpp"

// TODO Name: allocates arg1 bytes, set to zero, from the heap lbl_8063F9B0
void *fn_8025DFC0(Unk8025DF80 *arg0, u32 arg1) {
    return fn_8025E474(arg1);
}

// TODO Name: frees a block of fn_8025DFC0
void fn_8025DFC8(Unk8025DF80 *arg0, void *block) {
    fn_8025E4D0(block);
}

Unk8025DF80 *fn_8025DFD0() {
    return lbl_8063F998;
}

extern "C" {
u32 fn_8025E0A8(Unk8025DF80 *obj) {
    return obj->_04;
}
void fn_8025E120(void) {}
void fn_8025E154(void) {}
void fn_8025E188(void) {}
u32 fn_8025E304(Unk8025DF80 *obj) {
    return obj->_14;
}
u32 fn_8025E30C(Unk8025DF80 *obj) {
    return obj->_08;
}
u32 fn_8025E314(Unk8025DF80 *obj) {
    return obj->_0C;
}
}
gsapi::WiFiNetwork *fn_8025E31C(Unk8025DF80 *obj) {
    return obj->_10;
}
extern "C" {
void fn_8025E324(void) {
    fn_8025E370();
}
}
