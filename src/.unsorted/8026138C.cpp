#include ".unsorted/8026138C.hpp"

#include ".unsorted/8025E348.hpp"

#include "common.hpp"

extern "C" {

void fn_802F1CD4();

s32 fn_8026138C(void) {
    return 200;
}
s32 fn_80261394(void) {
    return 5;
}
s32 fn_8026139C(void) {
    return 1;
}
}

// TODO Name: 80162B70 passes the ID it also gives to fn_8026321C of WiFiMPDL, chosen by language
void gsapi::WiFiMP::fn_802615A0(u32 arg0) {
    _1000 = arg0;
}

extern "C" {
u32 fn_802615A8(u8 *p) {
    return *(u32 *)(p + 0xfc4);
}
s32 fn_802624C4(void) {
    return 0;
}
}

// TODO Name: fn_80162C78 passes the value given to fn_80162C70
void gsapi::WiFiMP::fn_80262548(u32 arg0) {
    _1004 = arg0;
}

extern "C" {
u32 fn_802625C8(u8 *p) {
    return *(u32 *)(p + 0xfac);
}
void fn_802625E0(void) {
    fn_802F1CD4();
}
u32 fn_80262790(u8 *p) {
    return *(u32 *)(p + 0xfe4);
}
u32 fn_8026283C(u8 *p) {
    return *(u32 *)(p + 0xf04);
}
s32 fn_80262844(void) {
    return 0;
}
}

#include "common.hpp"

extern "C" {

BOOL fn_802615B0(u8 *p) {
    return *(u32 *)(p + 0xfac) != 0;
}
void fn_80262734(u8 *p, u32 x, u32 y) {
    *(u32 *)(p + 0xff0) = x;
    *(u32 *)(p + 0xfec) = y;
}
void fn_80262740(u8 *p) {
    *(u32 *)(p + 0xfe4) = 0x1;
}
}

// TODO Name: returns the text of the last error
char *gsapi::WiFiMP::fn_802640DC() {
    return fn_8025E6C0(_FEC);
}
