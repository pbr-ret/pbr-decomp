#pragma once

#include "common.hpp"

struct Unk80058EA0_1FC;
struct Unk8011C974;

/* 0x8047A9B0 */ extern u8 lbl_8047A9B0[14]; // whether each button of the menu can be chosen
/* 0x8047AA60 */ extern s16 lbl_8047AA60[7];
/* 0x8047AA70 */ extern s16 lbl_8047AA70[12];
/* 0x8047AA88 */ extern s16 lbl_8047AA88[20];
/* 0x8047AAC8 */ extern s32 lbl_8047AAC8[12]; // rank of each Pokemon in the order in which the player chose them
/* 0x8047AAF8 */ extern u8 lbl_8047AAF8[12];  // whether the player chose each Pokemon
/* 0x8047B018 */ extern s32 lbl_8047B018[18]; // frames since each of the two elements of fn_80094974 began to move
/* 0x8047B060 */ extern u16 lbl_8047B060[32]; // name of the Pokemon that fn_8008B3FC heals
/* 0x8047B100 */ extern Unk80058EA0_1FC lbl_8047B100[12];
/* 0x8063ECE2 */ extern u16 lbl_8063ECE2; // state of scene 0x898
/* 0x8063ECE4 */ extern u16 lbl_8063ECE4;
/* 0x8063ECE8 */ extern u32 lbl_8063ECE8; // result of fn_80059A6C
/* 0x8063ECEC */ extern s32 lbl_8063ECEC; // the button in lbl_8063ECE8
/* 0x8063ECFC */ extern u8 lbl_8063ECFC;
/* 0x8063ED04 */ extern s32 lbl_8063ED04; // frames left in the state
/* 0x8063ED0C */ extern u8 lbl_8063ED0C;
/* 0x8063ED10 */ extern u8 lbl_8063ED10;
/* 0x8063ED11 */ extern u8 lbl_8063ED11;
/* 0x8063ED18 */ extern s32 lbl_8063ED18; // Pokemon chosen
/* 0x8063ED1C */ extern s32 lbl_8063ED1C;
/* 0x8063ED23 */ extern u8 lbl_8063ED23;
/* 0x8063ED24 */ extern u8 lbl_8063ED24;
/* 0x8063ED2C */ extern s32 lbl_8063ED2C;
/* 0x8063ED31 */ extern u8 lbl_8063ED31;
/* 0x8063ED32 */ extern u8 lbl_8063ED32;
/* 0x8063ED34 */ extern s32 lbl_8063ED34;
/* 0x8063ED38 */ extern s32 lbl_8063ED38; // Unk8015F690::_4c
/* 0x8063ED3C */ extern s32 lbl_8063ED3C;
/* 0x8063ED40 */ extern u32 lbl_8063ED40; // Pokemon of the player in the battle
/* 0x8063ED44 */ extern u32 lbl_8063ED44; // Pokemon of the opponent in the battle
/* 0x8063ED48 */ extern u32 lbl_8063ED48; // Pokemon to choose
/* 0x8063ED4C */ extern u32 lbl_8063ED4C;
/* 0x8063ED5C */ extern s32 lbl_8063ED5C;
/* 0x8063ED88 */ extern u8 lbl_8063ED88;
/* 0x8063ED90 */ extern Unk8011C974 *lbl_8063ED90;
/* 0x8063ED9C */ extern s32 lbl_8063ED9C;
/* 0x8063EDA0 */ extern s32 lbl_8063EDA0;
/* 0x8063EDA8 */ extern u8 lbl_8063EDA8[8];
/* 0x8063EDB0 */ extern u8 lbl_8063EDB0[8];
/* 0x8063EDB8 */ extern s32 lbl_8063EDB8;
/* 0x8063EDBD */ extern u8 lbl_8063EDBD;
/* 0x8063EDD4 */ extern s32 lbl_8063EDD4;
/* 0x8063EDE0 */ extern u8 lbl_8063EDE0;
/* 0x8063EDE4 */ extern s32 lbl_8063EDE4;
/* 0x8063EDE8 */ extern s32 lbl_8063EDE8;
/* 0x8063EDEC */ extern s32 lbl_8063EDEC;
/* 0x8063EDF0 */ extern s32 lbl_8063EDF0;
/* 0x8063EDF4 */ extern s32 lbl_8063EDF4;
/* 0x8063EDF8 */ extern s32 lbl_8063EDF8;
/* 0x8063EE30 */ extern s16 lbl_8063EE30;
/* 0x8063EE32 */ extern u16 lbl_8063EE32; // message of the reward of fn_8008B3FC
/* 0x8063EE3C */ extern u8 lbl_8063EE3C;

u8 fn_80082CA0(u8 arg0);
u8 fn_80083184(u8 arg0);
void fn_80089C20();
void fn_80089F50(u32 arg0);

void fn_80080B58();
void fn_80080F0C();
void fn_80081268();
void fn_80081308();
