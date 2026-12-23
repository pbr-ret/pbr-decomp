#include ".unsorted/8016EFCC.hpp"

#include "common.hpp"

extern "C" {

extern u8 *lbl_8063F1E8;
extern u8 *lbl_8063F1EC;
extern u32 lbl_8063F1F0;
extern u32 lbl_8063F1F4;
extern u32 lbl_8063F1FC;
extern u32 lbl_8063F200;
extern u8 lbl_8048CE68[];
void fn_8016E2B8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);
}

// TODO Role of _A0
Unk8016EFCC::Unk8016EFCC() {
    _A0 = 1;
}

// TODO Name: returns the battle log and its size
u8 *fn_8016F3FC(u32 *size) {
    *size = lbl_8063F1F4;
    return lbl_8063F1E8;
}

extern "C" {

u32 fn_8016F40C(u32 *out) {
    *out = lbl_8063F1FC;
    return lbl_8063F1F0;
}
}

const u16 *fn_8016F628(u16 offset) {
    return (const u16 *)(lbl_8063F1EC + offset);
}

// TODO Name: fn_8016A25C calls it before a battle
void fn_8016FA30() {
    lbl_8063F200 = 0;
}

extern "C" {

u32 fn_8016FA3C(void) {
    return lbl_8063F200;
}
}

// TODO Name: fn_8016A7E0 passes the turn number of the next turn
void fn_8016FA44(u32 arg0) {
    lbl_8063F200 = arg0;
}

extern "C" {

void fn_801700D0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    fn_8016E2B8((u32)lbl_8048CE68, a1, a2, a3, a4, a5, a6, a7);
}
}
