#pragma once

#include ".unsorted/800559D4.hpp"

#include <revolution/types.h>

// size: 0x10
struct TrainerDeckHeader {
    /* 0x0 */ u8 _unk0[0x8];
    /* 0x8 */ u32 mCount;
    /* 0xC */ u8 _unkC[0x4];
};

// size: 0x8
struct TrainerDeckTeam {
    /* 0x0 */ u8 _unk0[0x1];
    /* 0x1 */ u8 _1; // the team is the entries from mPokeDeckStart on instead of a random choice
    /* 0x2 */ u8 mTeamSize;
    /* 0x3 */ u8 _unk3[0x1];
    /* 0x4 */ u16 mPokeDeckStart;
    /* 0x6 */ u16 mPokeDeckEnd;

    s32 teamSize() const {
        return mTeamSize;
    }
};

// size: 0x98
struct TrainerDeckEntry {
    /* 0x00 */ u8 _unk00[0x2];
    /* 0x02 */ u16 _02;
    /* 0x04 */ u32 _04; // message of the name
    /* 0x08 */ u32 _08;
    /* 0x0C */ u32 _0C; // random seed of the team
    /* 0x10 */ Unk80058EA0_020 _10;
    // Messages; each array has one for each variant of the trainer.
    /* 0x1C */ u32 _1C[4];
    /* 0x2C */ u32 _2C[4];
    /* 0x3C */ u32 _3C[4];
    /* 0x4C */ u32 _4C[4];
    /* 0x5C */ u8 _5C_7_5 : 3;
    /* 0x5C */ u8 _5C_4_3 : 2;
    /* 0x5C */ u8 _5C_2_0 : 3;
    /* 0x5D */ u8 _5D; // rank
    /* 0x5E */ u8 _5E; // index into lbl_80420FE8
    /* 0x5F */ u8 _5F;
    /* 0x60 */ u8 _60[4]; // types of the Pokemon, 0xFF for any
    /* 0x64 */ TrainerDeckTeam _64[4];
    /* 0x84 */ u16 _84[2]; // items of the first two Pokemon
    /* 0x88 */ u16 _88[2];
    /* 0x8C */ u8 _8C[4];
    /* 0x90 */ u8 _90[4];
    /* 0x94 */ u8 _unk94[0x4];
};

// size: >= 0x10
struct TrainerDeck {
    /* 0x00 */ TrainerDeckHeader mHeader;
    /* 0x10 */ TrainerDeckEntry mEntries[];
};
