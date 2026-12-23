#pragma once

#include ".unsorted/8011C974.hpp"
#include "types/pokemonDeck.hpp"
#include "types/trainerDeck.hpp"

#include <revolution/types.h>

// The choices for one opponent, first part of Battle.
// size: 0x60
struct Unk80177C24 {
    /* 0x00 */ u8 _00;
    /* 0x04 */ BOOL _04; // set when _00 is not
    /* 0x08 */ s32 _08;
    /* 0x0C */ u8 _0C;  // how fn_80178494 chooses the trainer: 0 to 2
    /* 0x10 */ s32 _10; // rank
    /* 0x14 */ s32 _14; // 1, 2 or 6
    /* 0x18 */ s32 _18;
    /* 0x1C */ s32 _1C; // highest level in _30
    /* 0x20 */ s32 _20; // size of the team, 0 for the one of the trainer
    /* 0x24 */ s32 _24;
    /* 0x28 */ u32 _28; // id of the trainer
    /* 0x2C */ Unk80058EA0 *_2C;
    /* 0x30 */ Unk80058EA0_1FC *_30[MAX_PARTY_SIZE];
    /* 0x48 */ Unk80058EA0_1FC *_48[MAX_PARTY_SIZE];
};

// A random number generator, seeded with the current tick.
// size: 0xC
struct Unk80177DEC {
    /* 0x0 */ u32 _0;
    /* 0x4 */ bool _4;
    /* 0x8 */ u8 _unk8[0x4];

    Unk80177DEC();
    s32 random();
    u32 random32();
};

// A list of at most _0 entries.
// size: 0xC
struct Unk80177EA4 {
    /* 0x0 */ s32 _0;
    /* 0x4 */ s32 _4; // number of entries
    /* 0x8 */ PokemonDeckEntry **_8;

    // TODO
    Unk80177EA4() {
        _4 = 0;
        _0 = 0;
        _8 = NULL;
    }

    // TODO
    ~Unk80177EA4() {
        if (_8) {
            delete[] _8;
        }
        _8 = NULL;
    }

    void allocate(s32 capacity);
    void add(PokemonDeckEntry *entry);
    PokemonDeckEntry *get(s32 index);
    s32 count() const {
        return _4;
    }
};

// How many Pokemon a team takes from those whose _0F is in a mask.
// size: 0x2
struct Unk803FC4D8 {
    /* 0x0 */ u8 _0;
    /* 0x1 */ u8 _1; // mask of 1 << _0F
};

// size: 0xE8
class Battle {
public:
    Battle();
    ~Battle();

    BOOL fn_8017AB4C(s32 coloId, s32 arg1, s32 arg2, s32 teamSize, s32 arg4, Unk8011C974 *settings);
    BOOL fn_8017AC3C(s32 coloId, s32 arg1, s32 arg2, s32 teamSize, s32 arg4, BOOL arg5, Unk8011C974 *settings);

private:
    BOOL fn_80177C24(PokemonDeckEntry *entry, s32 rank);
    u32 fn_8017831C(s32 coloId);
    s32 fn_80178354(s32 coloId, u32 random, s32 start, Unk80177C24 *arg3);
    TrainerDeckEntry *fn_80178494(s32 coloId, Unk80177C24 *arg1);
    void fn_801787A8(s32 coloId, Unk80058EA0 *arg1, const TrainerDeckEntry *trainer);
    u16 fn_80178A00(Pokemon *mon, s32 rank, u16 *knownMoves, s32 kind, BOOL hasPower);
    void fn_80178D40(const PokemonDeckEntry *entry, u32 personality, Pokemon *mon);
    void fn_80178E10(Unk80058EA0_1FC *dest, const PokemonDeckEntry *entry, Unk80177C24 *arg2, s32 slot);
    s32 fn_8017991C(Unk80177EA4 *dest, Unk80177EA4 *source, s32 start, s32 end, u8 *types);
    void fn_801799EC(u8 rank, PokemonDeckEntry *begin, PokemonDeckEntry *end, Unk80177EA4 *dest);
    BOOL
    fn_80179C7C(PokemonDeckEntry *begin, PokemonDeckEntry *end, PokemonDeckEntry **result, const Unk803FC4D8 *counts);
    BOOL fn_8017A028(
        PokemonDeck *pokeDeck, PokemonDeckEntry **entries, PokemonDeckEntry **result, s32 count, s32 start, s32 end);
    BOOL fn_8017A330(s32 coloId, TrainerDeckTeam *team, Unk80177C24 *arg2);
    BOOL fn_8017A754(s32 coloId, TrainerDeckTeam *team, Unk80177C24 *arg2);
    BOOL fn_8017A8CC(s32 coloId, TrainerDeckEntry *trainer, Unk80177C24 *arg2, Unk8011C974 *settings);
    BOOL fn_8017B378();

private:
    /* 0x00 */ Unk80177C24 _00;
    /* 0x60 */ TrainerDeckEntry *_60;
    /* 0x64 */ s32 _64; // size of the team
    /* 0x68 */ s32 _68; // number of failed choices of the team
    /* 0x6C */ s32 _6C; // level of the Pokemon
    /* 0x70 */ u8 _70;
    /* 0x71 */ u8 _71;
    /* 0x74 */ s32 _74;
    /* 0x78 */ u8 *_78; // trainers already met
    /* 0x7C */ s32 _7C; // colosseum
    /* 0x80 */ u8 _80;
    /* 0x84 */ u8 _unk84[0x10];
    /* 0x94 */ Unk80177DEC _94; // chooses the trainer
    /* 0xA0 */ Unk80177DEC _A0; // chooses the Pokemon
    /* 0xAC */ TrainerDeck *_AC;
    /* 0xB0 */ s32 _B0;
    /* 0xB4 */ s32 _B4;
    /* 0xB8 */ Unk80177EA4 _B8[4];
};
