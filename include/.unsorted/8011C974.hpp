#pragma once

#include ".unsorted/800559D4.hpp"
#include ".unsorted/8038F424.hpp"

#include <revolution/types.h>

// size: 0x2C
struct Unk8011C974_0118 {
    /* 0x00 */ u16 _00[2];
    /* 0x04 */ u8 _04[4];
    /* 0x08 */ u8 _08[4];
    /* 0x0C */ u8 _0c;
    /* 0x0D */ u8 _0d;
    /* 0x0E */ u8 _0e;
    /* 0x0F */ u8 _0f[0x10]; // trainers already met
    /* 0x1F */ u8 _1f;
    /* 0x20 */ u32 _20[3];
};

// Opponents that fn_8008AFB4 draws. Each array is the winners of the previous one, and 0 is the player.
// size: 0x10
struct Unk8011C974_0148 {
    /* 0x0 */ u8 _0[8];
    /* 0x8 */ u8 _8[4];
    /* 0xC */ u8 _c[2];
    /* 0xE */ u8 _unkE[0x2];
};

// size: 0xE
struct Unk8011C974_0158 {
    /* 0x0 */ u16 _0;
    /* 0x2 */ u16 _2;
    /* 0x4 */ u8 _4[4];
    /* 0x8 */ u8 _8[4];
    /* 0xC */ u16 _c;
};

// Storage of a Pokemon that is copied byte by byte: the BoxPokemon, then the rest.
// size: 0xDC
struct Unk8011C974_575C_004 {
    /* 0x00 */ Unk80058EA0_1FC_00 _00;
    /* 0x88 */ u8 _88[0x54];

    Pokemon *mon() {
        return (Pokemon *)this;
    }
};

// The Pokemon of a team.
// size: 0x52C
struct Unk8011C974_575C {
    /* 0x000 */ u32 _000;
    /* 0x004 */ Unk8011C974_575C_004 _004[MAX_PARTY_SIZE];
};

// The object returned by fn_8011C974: the rules of the battle and the teams.
// size: 0xDACC
struct Unk8011C974 {
    /* 0x0000 */ u32 _0000_31 : 1;
    /* 0x0000 */ u32 _0000_30_28 : 3;
    /* 0x0000 */ u32 _0000_27 : 1;
    /* 0x0000 */ u32 _0000_26_25 : 2;
    /* 0x0000 */ u32 _0000_24 : 1;
    /* 0x0000 */ u32 _0000_23_0 : 24;
    /* 0x0004 */ u32 _0004_31_28 : 4;
    /* 0x0004 */ u32 _0004_27_24 : 4;
    /* 0x0004 */ u32 _0004_23 : 1;
    /* 0x0004 */ u32 _0004_22 : 1;
    /* 0x0004 */ u32 _0004_21 : 1;
    /* 0x0004 */ u32 _0004_20 : 1;
    /* 0x0004 */ u32 _0004_19_0 : 20;
    /* 0x0008 */ s32 _0008;
    /* 0x000C */ s32 _000c;
    /* 0x0010 */ u32 _0010;
    /* 0x0014 */ u8 _0014;
    /* 0x0016 */ u16 _0016;
    /* 0x0018 */ u8 _0018;
    /* 0x0019 */ u8 _0019;
    /* 0x001A */ u8 _001a;
    /* 0x001B */ u8 _001b;
    // The entries from 50 are the winners of the battles of the knockout mode: 0 or 1, or 0xFF when there is none.
    /* 0x001C */ u8 _001c[0x64];
    /* 0x0080 */ u8 _0080[0xA];
    /* 0x008A */ Unk803978A8 _008a;
    /* 0x0098 */ u16 _0098;
    /* 0x009A */ u16 _009a;
    /* 0x009C */ u16 _009c;
    /* 0x009E */ u16 _unk009E[61];
    /* 0x0118 */ Unk8011C974_0118 _0118;
    /* 0x0144 */ u8 _0144;
    /* 0x0145 */ u8 _0145;
    /* 0x0146 */ u8 _0146;
    /* 0x0147 */ u8 _0147;
    /* 0x0148 */ Unk8011C974_0148 _0148;
    /* 0x0158 */ Unk8011C974_0158 _0158[16];
    /* 0x0238 */ u8 _unk0238[0x210];
    /* 0x0448 */ u32 _0448;
    // Two teams of each side, in three copies.
    /* 0x044C */ Unk80058EA0 _044c[2];
    /* 0x1224 */ Unk80058EA0 _1224[2];
    /* 0x1FFC */ Unk80058EA0 _1ffc[2];
    /* 0x2DD4 */ Unk80058EA0 _2dd4[2];
    /* 0x3BAC */ Unk80058EA0 _3bac[2];
    /* 0x4984 */ Unk80058EA0 _4984[2];
    /* 0x575C */ Unk8011C974_575C _575c[2];
    /* 0x61B4 */ Unk8011C974_575C _61b4[2];
    /* 0x6C0C */ Unk80058EA0 _6c0c[16];
};

Unk8011C974 *fn_8011C974();
void fn_8011C99C(s32 arg0, const Unk80058EA0 *team);
void fn_8011DBC0(u8 arg0);
void fn_8011DBF0(s32 arg0, s32 arg1, u8 arg2, u32 arg3, u8 arg4, u8 arg5);
void fn_8011DDA8(u16 arg0);
void fn_8011DFFC(BoxPokemon *boxMon, s32 level);
void fn_8011E0AC(int level);
void fn_8011E158(int level);

// TODO Messages of the default names of the player, for each language of the game.
/* 0x8041C028 */ extern u16 lbl_8041C028[6][8];
