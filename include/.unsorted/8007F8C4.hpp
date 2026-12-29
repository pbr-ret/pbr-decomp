#pragma once

#include "gs/GScolor.hpp"
#include "gs/GSmath.hpp"

#include "common.hpp"

struct BoxPokemon;
struct Unk80058EA0_1FC;
struct Unk8011C974;

/* 0x8040CFF8 */ extern u32 lbl_8040CFF8[5]; // archive of the textures of each language
/* 0x8047A9B0 */ extern u8 lbl_8047A9B0[14]; // whether each button of the menu can be chosen
/* 0x8047AA60 */ extern s16 lbl_8047AA60[7];
/* 0x8047AA70 */ extern s16 lbl_8047AA70[12];
/* 0x8047AA88 */ extern s16 lbl_8047AA88[20];
/* 0x8047AAB0 */ extern u8 lbl_8047AAB0[20];  // whether the player pressed the button in each step of state 0x4A
/* 0x8047AAC8 */ extern s32 lbl_8047AAC8[12]; // rank of each Pokemon in the order in which the player chose them
/* 0x8047AAF8 */ extern u8 lbl_8047AAF8[12];  // whether the player chose each Pokemon
/* 0x8047AB08 */ extern s32 lbl_8047AB08[12]; // darts on each part of the wheel of twelve Pokemon
/* 0x8047ABB8 */ extern Unk80058EA0_1FC lbl_8047ABB8[4]; // Pokemon drawn on the wheel by the player
/* 0x8047ADE8 */ extern Unk80058EA0_1FC lbl_8047ADE8[4]; // Pokemon drawn on the wheel by the opponent
/* 0x8047B018 */ extern s32 lbl_8047B018[10]; // frames since each of the two elements of fn_80094974 began to move
/* 0x8047B060 */ extern u16 lbl_8047B060[32]; // name of the Pokemon that fn_8008B3FC heals
/* 0x8047B0A0 */ extern GScolor<u8> lbl_8047B0A0[12][2]; // colors of the types of the Pokemon of each part of the wheel
/* 0x8047B100 */ extern Unk80058EA0_1FC lbl_8047B100[12];
/* 0x8063ECE0 */ extern s16 lbl_8063ECE0[1];
/* 0x8063ECE2 */ extern u16 lbl_8063ECE2; // state of scene 0x898
/* 0x8063ECE4 */ extern u16 lbl_8063ECE4;
/* 0x8063ECE8 */ extern u32 lbl_8063ECE8; // result of fn_80059A6C
/* 0x8063ECEC */ extern u32 lbl_8063ECEC; // the button in lbl_8063ECE8
/* 0x8063ECF4 */ extern s32 lbl_8063ECF4;
/* 0x8063ECF8 */ extern s32 lbl_8063ECF8;
/* 0x8063ECFC */ extern u8 lbl_8063ECFC;
/* 0x8063ED04 */ extern s32 lbl_8063ED04; // frames left in the state
/* 0x8063ED08 */ extern s32 lbl_8063ED08;
/* 0x8063ED0C */ extern u8 lbl_8063ED0C;
/* 0x8063ED10 */ extern u8 lbl_8063ED10;
/* 0x8063ED11 */ extern u8 lbl_8063ED11;
/* 0x8063ED14 */ extern s32 lbl_8063ED14; // Pokemon that each side draws on the wheel
/* 0x8063ED18 */ extern s32 lbl_8063ED18; // Pokemon chosen
/* 0x8063ED1C */ extern s32 lbl_8063ED1C;
/* 0x8063ED23 */ extern u8 lbl_8063ED23;
/* 0x8063ED24 */ extern u8 lbl_8063ED24;
/* 0x8063ED2C */ extern s32 lbl_8063ED2C;
/* 0x8063ED31 */ extern u8 lbl_8063ED31;
/* 0x8063ED32 */ extern u8 lbl_8063ED32;
/* 0x8063ED33 */ extern u8 lbl_8063ED33;
/* 0x8063ED34 */ extern s32 lbl_8063ED34;
/* 0x8063ED38 */ extern s32 lbl_8063ED38; // Unk8015F690::_4c
/* 0x8063ED3C */ extern s32 lbl_8063ED3C;
/* 0x8063ED40 */ extern u32 lbl_8063ED40; // Pokemon of the player in the battle
/* 0x8063ED44 */ extern u32 lbl_8063ED44; // Pokemon of the opponent in the battle
/* 0x8063ED48 */ extern u32 lbl_8063ED48; // Pokemon to choose
/* 0x8063ED4C */ extern u32 lbl_8063ED4C;
/* 0x8063ED50 */ extern f32 lbl_8063ED50; // angle of the wheel, in radians
/* 0x8063ED54 */ extern f32 lbl_8063ED54; // previous lbl_8063ED50
/* 0x8063ED58 */ extern u8 lbl_8063ED58;  // whether the wheel turns
/* 0x8063ED5C */ extern s32 lbl_8063ED5C;
/* 0x8063ED60 */ extern s32 lbl_8063ED60; // part of the wheel on which the dart is
/* 0x8063ED88 */ extern u8 lbl_8063ED88;
/* 0x8063ED90 */ extern Unk8011C974 *lbl_8063ED90;
/* 0x8063ED94 */ extern s32 lbl_8063ED94;
/* 0x8063ED9C */ extern s32 lbl_8063ED9C;
/* 0x8063EDA0 */ extern s32 lbl_8063EDA0;
/* 0x8063EDA8 */ extern u8 lbl_8063EDA8[8];
/* 0x8063EDB0 */ extern u8 lbl_8063EDB0[8];
/* 0x8063EDB8 */ extern s32 lbl_8063EDB8;
/* 0x8063EDBD */ extern u8 lbl_8063EDBD;
/* 0x8063EDC8 */ extern GSvec2 lbl_8063EDC8;
/* 0x8063EDD4 */ extern s32 lbl_8063EDD4;
/* 0x8063EDDC */ extern f32 lbl_8063EDDC;
/* 0x8063EDE0 */ extern u8 lbl_8063EDE0;
/* 0x8063EDE1 */ extern u8 lbl_8063EDE1;
/* 0x8063EDE4 */ extern s32 lbl_8063EDE4;
/* 0x8063EDE8 */ extern s32 lbl_8063EDE8;
/* 0x8063EDEC */ extern s32 lbl_8063EDEC;
/* 0x8063EDF0 */ extern s32 lbl_8063EDF0;
/* 0x8063EDF4 */ extern s32 lbl_8063EDF4;
/* 0x8063EDF8 */ extern s32 lbl_8063EDF8;
/* 0x8063EE28 */ extern GSvec2 lbl_8063EE28; // position of the dart from the center of the wheel
/* 0x8063EE30 */ extern s16 lbl_8063EE30;
/* 0x8063EE32 */ extern u16 lbl_8063EE32; // message of the reward of fn_8008B3FC
/* 0x8063EE3C */ extern u8 lbl_8063EE3C;

s32 fn_8007F8C4(u16 arg0);
void fn_8007F90C();
void fn_8007FA58();
void fn_8007FF20();
void fn_8007FFFC();
void fn_800800E8();
void fn_800801D4();
void fn_8008029C();
void fn_80080658();
void fn_80080B58();
void fn_80080D90();
void fn_80080F0C();
void fn_80081268();
void fn_80081308();
u8 fn_80082B58(u32 arg0);
u8 fn_80082CA0(u8 arg0);
u8 fn_80083184(u8 arg0);
void fn_800834E0(f32 deltaTime);
void fn_80089BE8();
void fn_80089C20();
void fn_80089C24(u16 arg0, s32 index);
BoxPokemon *fn_80089D50(BoxPokemon *boxMon, u32 *index, BOOL isPrevious);
BoxPokemon *fn_80089E24(BoxPokemon *boxMon, u32 *index, BOOL isPrevious);
void fn_80089F50(u32 arg0);
BOOL fn_8008A124(s32 step);
void fn_8008A27C();
