#pragma once

#include "common.hpp"

struct Unk8011C974;

/* 0x8047AA60 */ extern s16 lbl_8047AA60[7];
/* 0x8047AA70 */ extern s16 lbl_8047AA70[12];
/* 0x8063ECE2 */ extern u16 lbl_8063ECE2; // state of scene 0x898
/* 0x8063ECE4 */ extern u16 lbl_8063ECE4;
/* 0x8063ECE8 */ extern u32 lbl_8063ECE8; // result of fn_80059A6C
/* 0x8063ECEC */ extern s32 lbl_8063ECEC; // the button in lbl_8063ECE8
/* 0x8063ED04 */ extern s32 lbl_8063ED04; // frames left in the state
/* 0x8063ED0C */ extern u8 lbl_8063ED0C;
/* 0x8063ED10 */ extern u8 lbl_8063ED10;
/* 0x8063ED11 */ extern u8 lbl_8063ED11;
/* 0x8063ED31 */ extern u8 lbl_8063ED31;
/* 0x8063ED90 */ extern Unk8011C974 *lbl_8063ED90;
/* 0x8063EDA8 */ extern u8 lbl_8063EDA8[8];
/* 0x8063EDB0 */ extern u8 lbl_8063EDB0[8];
/* 0x8063EDB8 */ extern s32 lbl_8063EDB8;

u8 fn_80082CA0(u8 arg0);
u8 fn_80083184(u8 arg0);
