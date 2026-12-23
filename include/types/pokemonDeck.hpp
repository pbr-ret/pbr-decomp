#pragma once

#include <revolution/types.h>

// size: 0x10
struct PokemonDeckHeader {
    /* 0x0 */ u8 _unk0[0x8];
    /* 0x8 */ u32 mCount;
    /* 0xC */ u8 _unkC[0x4];
};

// The flags of PokemonDeckEntry::_02.
enum {
    POKEMON_DECK_EV_MODE        = 0x0003, // how the EVs are taken from _18
    POKEMON_DECK_RANDOM_GENDER  = 0x0004,
    POKEMON_DECK_RANDOM_NATURE  = 0x0010,
    POKEMON_DECK_RANDOM_FORM    = 0x0020,
    POKEMON_DECK_RANDOM_IVS     = 0x0040,
    POKEMON_DECK_NOT_SHINY      = 0x0080,
    POKEMON_DECK_MODE_1         = 0x0100, // allowed when Unk80177C24::_14 is 1
    POKEMON_DECK_MODE_2         = 0x0200, // allowed when Unk80177C24::_14 is 2
    POKEMON_DECK_MODE_6         = 0x0400, // allowed when Unk80177C24::_14 is 6
    POKEMON_DECK_SECOND_ABILITY = 0x0800,
    POKEMON_DECK_ITEM_MODE      = 0x7000, // how the held item is taken from _28
};

// size: 0x38
struct PokemonDeckEntry {
    /* 0x00 */ u8 _unk00[0x2];
    /* 0x02 */ u16 _02; // flags
    /* 0x04 */ u16 _04; // level
    /* 0x06 */ u16 mSpecies;
    /* 0x08 */ u8 _08; // types
    /* 0x09 */ u8 _09;
    /* 0x0A */ u8 _unk0A[0x1];
    /* 0x0B */ u8 _0B;     // gender
    /* 0x0C */ u8 _0C;     // nature
    /* 0x0D */ u8 _0D;     // form
    /* 0x0E */ u8 _0E;     // rank
    /* 0x0F */ u8 _0F;     // bit of the mask in Unk803FC4D8
    /* 0x10 */ u8 _10[6];  // IVs
    /* 0x16 */ u16 _16;    // total of the EVs
    /* 0x18 */ u8 _18[6];  // EVs, or how each one takes a share of the total
    /* 0x1E */ u8 _1E;     // set once picked
    /* 0x1F */ u8 _1F;     // index of the matching type in TrainerDeckEntry::_60
    /* 0x20 */ u16 _20[4]; // moves; bit 15 marks the description of a random one
    /* 0x28 */ u16 _28[4]; // items
    /* 0x30 */ u8 _30;
    /* 0x31 */ u8 _unk31[0x7];
};

// size: >= 0x10
struct PokemonDeck {
    /* 0x00 */ PokemonDeckHeader mHeader;
    /* 0x10 */ PokemonDeckEntry mEntries[];
};
