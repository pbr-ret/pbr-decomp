#include ".unsorted/8031C124.hpp"

#include "common.hpp"

extern "C" {

extern u32 lbl_806402D8;
extern u32 lbl_806402E8;
extern u32 lbl_80640364;
void fn_8033102C();
void fn_80333588(Unk80333578 *userData);
s32 fn_80334A88();
void fn_80349498();
void fn_8034953C();
void fn_8034CC6C();
void fn_8035A5CC();
extern u32 lbl_80640308;
extern u32 lbl_80640330;
void fn_80349848(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);
void fn_8034994C(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);
void fn_80339338(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);
void fn_8035F028(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);
void fn_8035F020(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);

u32 fn_8031C8D8(void) {
    return lbl_806402D8;
}
void fn_8031CB2C(s32 v) {
    lbl_806402E8 = v;
}
void fn_8031E1CC(void) {}
void fn_8031E1D0(void) {}
void fn_8031E1D4(void) {}
void fn_8031E1D8(void) {}
s32 fn_8031E1DC(void) {
    return 0;
}
void fn_8031E1E4(void) {}
void fn_80323E20(void) {
    fn_8033102C();
}
void fn_8032FE1C(void) {}
void fn_8032FE20(void) {}
s32 fn_8032FF14(void) {
    return 0;
}
u32 fn_80332B1C(u8 *p) {
    return *(u32 *)(p + 0x8);
}
void fn_80332B44(u8 *p, u32 v) {
    *(u32 *)(p + 0x8) = v;
}
void fn_80333584(Unk80333578 *userData) {
    fn_80333588(userData);
}
s32 fn_80335DB4(void) {
    return fn_80334A88();
}
u32 fn_80335EE8(u8 *p) {
    return *(u32 *)(p + 0x0);
}
u32 fn_80337FA8(void) {
    return lbl_80640364;
}
void fn_80338FD0(void) {}
void fn_80338FD4(void) {}
void fn_80339020(void) {}
u32 fn_8033CDDC(u8 *p) {
    return *(u32 *)(p + 0x0);
}
u32 fn_8033CDE4(u8 *p) {
    return *(u32 *)(p + 0x4);
}
void fn_80349A8C(void) {
    fn_80349498();
}
void fn_80349A90(void) {
    fn_8034953C();
}
void fn_80349D38(void) {
    fn_8034CC6C();
}
u32 fn_80349DB8(u8 *p) {
    return *(u32 *)(p + 0x0);
}
u16 fn_80349DC0(u8 *p) {
    return *(u16 *)(p + 0x8);
}
u32 fn_80349DE8(u8 *p) {
    return *(u32 *)(p + 0x0);
}
void fn_80349DF0(u8 *p, u32 v) {
    *(u32 *)(p + 0x30) = v;
}
void fn_80349DF8(u8 *p, u32 v) {
    *(u32 *)(p + 0x40) = v;
}
u32 fn_80349E00(u8 *p) {
    return *(u32 *)(p + 0x40);
}
void fn_8034D300(u8 *p, u32 v) {
    *(u32 *)(p + 0x20) = v;
}
void fn_803512E4(void) {}
void fn_803512E8(void) {}
void fn_803512EC(void) {}
void fn_803512F0(void) {}
u32 fn_80354240(u8 *p) {
    return *(u32 *)(p + 0x18);
}
void fn_8035A8F0(void) {
    fn_8035A5CC();
}
void fn_8035CCBC(u8 *p, u32 v) {
    *(u32 *)(p + 0x28) = v;
}
u32 fn_8035D824(u8 *p) {
    return *(u32 *)(p + 0x0);
}
u16 fn_8035D834(u8 *p) {
    return *(u16 *)(p + 0x4);
}
u32 fn_8035D874(u8 *p) {
    return *(u32 *)(p + 0x8);
}
void fn_8035D884(u8 *p, u32 v) {
    *(u32 *)(p + 0x24) = v;
}
u32 fn_8035D88C(u8 *p) {
    return *(u32 *)(p + 0x24);
}
void fn_8035E044(u8 *p, u8 v) {
    *(u8 *)(p + 0x15) = v;
}
void fn_8035E058(u8 *p, u32 v) {
    *(u32 *)(p + 0x10) = v;
}
void fn_8035E060(u8 *p, u8 v) {
    *(u8 *)(p + 0x14) = v;
}
u8 fn_8035E068(u8 *p) {
    return *(u8 *)(p + 0x14);
}
u32 fn_8035E940(u8 *p) {
    return *(u32 *)(p + 0x6f0);
}
void fn_8031FD68(void) {
    lbl_80640308 = 0x0;
}
void fn_80331450(void) {
    lbl_80640330 = 0x0;
}
void fn_80349D3C(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    fn_80349848(a0, 0x1, a2, a3, a4, a5, a6, a7);
}
void fn_8034D00C(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    fn_8034994C(*(u32 *)(a0 + 0x0), a1, a2, a3, a4, a5, a6, a7);
}
void fn_8035D454(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    fn_80339338(*(u32 *)(a0 + 0x0), a1, a2, a3, a4, a5, a6, a7);
}
void fn_8035E04C(u8 *p, u32 x, u16 y) {
    *(u32 *)(p + 0x8) = x;
    *(u16 *)(p + 0xc) = y;
}
void fn_8035E8B0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    fn_8035F028(a0 + 0x4c, a1, a2, a3, a4, a5, a6, a7);
}
void fn_8035E8B8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    fn_8035F020(a0 + 0x4c, a1, a2, a3, a4, a5, a6, a7);
}
u32 fn_80332B70(u8 *p) {
    return (*(u32 *)(p + 0x0) >> 11) & 0x3;
}
s32 fn_80333578(const Unk80333578 *userData) {
    return userData->_20 & 0x1;
}
u32 fn_8035D83C(u8 *p) {
    return (*(u8 *)(p + 0x15) >> 1) & 0x1;
}
}
