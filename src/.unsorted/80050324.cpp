#include ".unsorted/80050324.hpp"

#include ".unsorted/80226364.hpp"
#include "gs/GSmath.hpp"

#include "common.hpp"

template <>
void eftseq::AnimNode<f32>::fn_80050388() {
    _00 = 0;
}

template <>
void eftseq::AnimNode<GSvec>::fn_80050388() {
    _00 = 0;
}

template <>
void eftseq::AnimNode<GScolor<f32> >::fn_80050388() {
    _00 = 0;
}

extern "C" {

extern u8 lbl_8040AEA4[];

void fn_80052060(u8 *p) {
    *(u8 **)(p + 0x0) = lbl_8040AEA4;
}
void fn_800520B0(void) {}
void fn_8005376C(void) {}
void fn_80054154(void) {}
void fn_80054490(void) {}
void fn_80054494(void) {}
u32 fn_800547F4(u8 *p) {
    return *(u32 *)(p + 0x38);
}
u32 fn_8005498C(u8 *p) {
    return *(u32 *)(p + 0x40);
}
u32 fn_80055278(u8 *p) {
    return *(u32 *)(p + 0x3c);
}
}

// TODO Name: returns the name of the module. The modules of the game do not override it.
const char *gsapi::FloorModuleInterface::fn_8000AA98() {
    return NULL;
}
