#pragma once

#include "ds/pokemon.hpp"

#include <revolution/types.h>

// Texts about a Pokemon, filled by fn_80177458.
// size: 0x3B0
struct Unk8016850C {
    /* 0x000 */ u16 _000[0x20];    // text found from its ability
    /* 0x040 */ u16 _040[4][0x6E]; // texts found from its moves
};

// Argument of fn_80167C94, which sends the party and the texts separately.
// size: 0x1624
struct Unk80177458 {
    /* 0x0000 */ Party *party;
    /* 0x0004 */ Unk8016850C _0004[MAX_PARTY_SIZE];
};

// A move of a Pokemon, filled by fn_80177580.
// size: 0x26
struct Unk801685E4 {
    /* 0x00 */ u16 _00[0x10]; // text found from the move
    /* 0x20 */ u8 curPP;
    /* 0x21 */ u8 maxPP;
    /* 0x22 */ u8 _22;
    /* 0x23 */ u8 _23;
    /* 0x24 */ u8 _24;
    /* 0x25 */ u8 _25;
};

// A battler, filled by fn_80177580.
// size: 0x1E
struct Unk80168654 {
    /* 0x00 */ u16 species;
    /* 0x02 */ u16 nickname[0xC];
    /* 0x1A */ u8 gender;
    /* 0x1B */ u8 _1B; // 0 for a Nidoran without a nickname
    /* 0x1C */ u8 _1C; // 1 when the battler is present and has HP left
    /* 0x1D */ u8 form;
};

// Sent as "pseudo:fight/turn_pokedata.lz".
// size: 0x408
struct Unk801686CC {
    /* 0x000 */ Unk801685E4 _000[MAX_PARTY_SIZE][4];
    /* 0x390 */ Unk80168654 _390[4];
};

// Argument of fn_80167E20, which sends the party and the rest separately.
// size: 0x40C
struct Unk80177580 {
    /* 0x000 */ Party *party;
    /* 0x004 */ Unk801686CC _004;
};

// The data goes to and comes from a DS (fn_80167D60 sends the party with Party_ToDS), which is little-endian.
static inline u16 swapBytes(u16 value) {
    return ((value & 0xFF) << 8) + ((value >> 8) & 0xFF);
}

static inline u32 swapBytes(u32 value) {
    return ((value & 0xFF) << 24) | ((value & 0xFF00) << 8) | ((value & 0xFF0000) >> 8) | ((value >> 24) & 0xFF);
}

void fn_801682D0(u16 *src, s32 count, u16 *dst);
void fn_80168418(u16 *src, s32 count, u16 *dst);
s32 fn_80168470(u16 *text);
s32 fn_8016849C(u16 *src, u16 *dst, s32 size);
void fn_8016850C(Unk8016850C *src, Unk8016850C *dst);
void fn_80168584(Unk80177458 *src, Unk8016850C *dst);
void fn_801685E4(Unk801685E4 *src, Unk801685E4 *dst);
void fn_80168654(Unk80168654 *src, Unk80168654 *dst);
void fn_801686CC(Unk80177580 *src, Unk801686CC *dst);
