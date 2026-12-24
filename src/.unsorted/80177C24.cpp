#include ".unsorted/80177C24.hpp"

#include ".unsorted/8006E554.hpp"
#include ".unsorted/800E4234.hpp"
#include ".unsorted/8015D390.hpp"
#include ".unsorted/80162784.hpp"
#include ".unsorted/8016A25C.hpp"
#include ".unsorted/801BF200.hpp"
#include ".unsorted/80249B7C.hpp"
#include ".unsorted/80249D38.hpp"
#include ".unsorted/8038F1CC.hpp"
#include "decomp.h"
#include "ds/constants/items.hpp"
#include "ds/constants/moves.hpp"
#include "ds/constants/species.hpp"
#include "ds/pokemon.hpp"
#include "gs/GScache.hpp"
#include "gs/GSmath.hpp"

#include <revolution/mem.h>
#include <revolution/os.h>
#include <string.h>

#include "common.hpp"

#define TRAINER_DECK_FSYS 0xC8
#define MAX_LIST_ENTRIES 500
#define MAX_KNOWN_TRAINERS 16
#define ANY_TYPE 0xFF
#define MAX_EV 252
#define LEVEL_UP_MOVES_MAX 20

// What depends on the rank of the opponent.
// size: 0x7
struct Unk80420FB0 {
    /* 0x0 */ u8 _0;    // highest rank of a random TM move
    /* 0x1 */ u8 _1;    // lowest random IV
    /* 0x2 */ u8 _2;    // number of values of a random IV
    /* 0x3 */ u8 _3[4]; // index of the held item, by number of items
};

// Moves that a Pokemon can be given.
// size: 0x3AC
struct Unk80178A00 {
    /* 0x0 */ s32 _0; // number of moves
    /* 0x4 */ u16 _4[MOVE_SHADOW_FORCE + 1];

    Unk80178A00() {
        _0 = 0;
        memset(_4, 0, sizeof(_4));
    }

    void add(u16 move) {
        if (move <= MOVE_SHADOW_FORCE) {
            _4[_0++] = move;
        }
    }
};

/* 0x803FC4D8 */ static const Unk803FC4D8 lbl_803FC4D8[MAX_PARTY_SIZE][4] = {
    {{3, 0x0F}, {3, 0x30}},
    {{3, 0x0F}, {2, 0x30}},
    {{2, 0x0F}, {2, 0x30}},
    {{2, 0x0F}, {1, 0x30}},
    {{1, 0x0E}, {1, 0x31}},
    {{1, 0x03}},
};
/* 0x803FC508 */ static const Unk803FC4D8 lbl_803FC508[MAX_PARTY_SIZE][4] = {
    {{3, 0x02}, {1, 0x2D}, {2, 0x30}},
    {{2, 0x02}, {2, 0x2D}, {2, 0x30}},
    {{1, 0x02}, {2, 0x2D}, {1, 0x30}},
    {{1, 0x02}, {1, 0x2D}, {1, 0x30}},
    {{1, 0x02}, {1, 0x3F}},
    {{1, 0x02}},
};
/* 0x803FC538 */ static const Unk803FC4D8 lbl_803FC538[MAX_PARTY_SIZE][4] = {
    {{3, 0x04}, {1, 0x2B}, {2, 0x30}},
    {{2, 0x04}, {2, 0x2B}, {1, 0x30}},
    {{1, 0x04}, {2, 0x2B}, {1, 0x30}},
    {{1, 0x04}, {1, 0x2F}, {1, 0x30}},
    {{1, 0x04}, {1, 0x3F}},
    {{1, 0x04}},
};
/* 0x803FC568 */ static const Unk803FC4D8 lbl_803FC568[MAX_PARTY_SIZE][4] = {
    {{3, 0x08}, {1, 0x27}, {2, 0x30}},
    {{2, 0x08}, {1, 0x27}, {2, 0x30}},
    {{1, 0x08}, {2, 0x2F}, {1, 0x30}},
    {{1, 0x08}, {1, 0x2F}, {1, 0x30}},
    {{1, 0x08}, {1, 0x3F}},
    {{1, 0x08}},
};
/* 0x803FC598 */ static const Unk803FC4D8 lbl_803FC598[MAX_PARTY_SIZE][4] = {
    {{3, 0x10}, {2, 0x0F}, {1, 0x20}},
    {{2, 0x10}, {2, 0x0F}, {1, 0x20}},
    {{1, 0x10}, {1, 0x30}, {2, 0x0F}},
    {{1, 0x10}, {1, 0x30}, {1, 0x0F}},
    {{1, 0x10}, {1, 0x3F}},
    {{1, 0x10}},
};
/* 0x803FC5C8 */ static const Unk803FC4D8 lbl_803FC5C8[MAX_PARTY_SIZE][4] = {
    {{3, 0x20}, {2, 0x0F}, {1, 0x10}},
    {{2, 0x20}, {2, 0x0F}, {1, 0x10}},
    {{1, 0x20}, {1, 0x30}, {2, 0x0F}},
    {{1, 0x20}, {1, 0x30}, {1, 0x0F}},
    {{1, 0x20}, {1, 0x3F}},
    {{1, 0x20}},
};
/* 0x803FC5F8 */ static const u16 lbl_803FC5F8[8] = {
    MON_DATA_HP_IV,
    MON_DATA_ATK_IV,
    MON_DATA_DEF_IV,
    MON_DATA_SPEED_IV,
    MON_DATA_SPATK_IV,
    MON_DATA_SPDEF_IV,
};
/* 0x803FC608 */ static const u16 lbl_803FC608[8] = {
    MON_DATA_HP_EV,
    MON_DATA_ATK_EV,
    MON_DATA_DEF_EV,
    MON_DATA_SPEED_EV,
    MON_DATA_SPATK_EV,
    MON_DATA_SPDEF_EV,
};
// Total of the EVs by rank.
/* 0x803FC618 */ static const u16 lbl_803FC618[] = {1, 100, 200, 300, 400, 500, 510, 510};
/* 0x803FC628 */ static const u16 lbl_803FC628[] = L"0123456789";

/* 0x80420FB0 */ static Unk80420FB0 lbl_80420FB0[8] = {
    {1,  1, 6, {0, 0, 0, 0}},
    {1,  5, 6, {0, 0, 0, 0}},
    {2,  9, 6, {0, 0, 0, 1}},
    {2, 13, 6, {0, 0, 1, 1}},
    {2, 17, 6, {0, 1, 1, 2}},
    {3, 21, 5, {0, 1, 2, 2}},
    {3, 24, 5, {0, 1, 2, 3}},
    {3, 27, 4, {0, 1, 2, 3}},
};
/* 0x80420FE8 */ static const Unk803FC4D8 (*lbl_80420FE8[])[4] = {
    lbl_803FC4D8,
    lbl_803FC508,
    lbl_803FC538,
    lbl_803FC568,
    lbl_803FC598,
    lbl_803FC5C8,
};

static inline u16 random(u32 *seed) {
    *seed = *seed * 0x343FD + 0x269EC3;
    return *seed >> 16;
}

static inline u32 random32(u32 *seed) {
    u32 low = random(seed);
    u32 high = random(seed);
    return (high << 16) | low;
}

static inline u32 random32() {
    u32 low = random(GSmath::getRandSeed());
    u32 high = random(GSmath::getRandSeed());
    return (high << 16) | low;
}

inline Unk80177DEC::Unk80177DEC() {
    _4 = false;
    _0 = fn_80249B7C();
}

inline s32 Unk80177DEC::random() {
    _0 = _0 * 0x343FD + 0x269EC3;
    return _0 >> 16;
}

inline u32 Unk80177DEC::random32() {
    return ::random32(&_0);
}

inline void Unk80177EA4::allocate(s32 capacity) {
    _4 = 0;
    _0 = capacity;
    _8 = new PokemonDeckEntry *[capacity];
}

inline void Unk80177EA4::add(PokemonDeckEntry *entry) {
    if (_4 < _0) {
        _8[_4++] = entry;
    }
}

inline PokemonDeckEntry *Unk80177EA4::get(s32 index) {
    return _8[index];
}

static inline void clearPokemon(Unk80058EA0_1FC *mon) {
    u32 species = SPECIES_NONE;
    BoxPokemon_SetValue(mon->boxMon(), MON_DATA_SPECIES, &species);
    mon->_88 = 0;
    mon->_89 = 0;
    mon->_8a_7 = FALSE;
}

// TODO Whether the rank of an entry is at most one away from a rank.
BOOL Battle::fn_80177C24(PokemonDeckEntry *entry, s32 rank) {
    s32 lowest = entry->_0E - 1;
    s32 highest = entry->_0E + 1;
    if (_00._00 && lbl_8063CE34._60.fn_8039809C(_7C)) {
        rank++;
    }
    if (lowest <= rank && highest >= rank) {
        return TRUE;
    }
    return FALSE;
}

// TODO Whether a species is in the first count entries.
static BOOL fn_80177CB0(PokemonDeckEntry **entries, s32 count, s32 species) {
    for (s32 i = 0; i < count; i++) {
        if (species == entries[i]->mSpecies) {
            return TRUE;
        }
    }
    return FALSE;
}

// TODO Takes the first type of a trainer that an entry has and that is not taken yet.
static BOOL fn_80177CE4(const TrainerDeckEntry *trainer, const PokemonDeckEntry *entry, u8 *taken) {
    for (s32 i = 0; i < 4; i++) {
        if (trainer->_60[i] != ANY_TYPE && (entry->_08 == trainer->_60[i] || entry->_09 == trainer->_60[i]) &&
            !taken[i]) {
            taken[i] = TRUE;
            return TRUE;
        }
    }
    return FALSE;
}

static inline BOOL isNature(u32 personality, s32 nature) {
    BOOL matches = TRUE;
    if (nature >= 0 && personality % 25 != nature) {
        matches = FALSE;
    }
    return matches;
}

static inline BOOL isGender(s32 personalityGender, s32 gender) {
    BOOL matches = TRUE;
    if (gender >= 0 && personalityGender != gender) {
        matches = FALSE;
    }
    return matches;
}

static inline BOOL isForm(u32 personality, s32 species, s32 form) {
    BOOL matches = TRUE;
    if (form >= 0) {
        BOOL isUnownForm = FALSE;
        if (species == SPECIES_UNOWN && form == Pokemon_GetUnownLetterOf(personality)) {
            isUnownForm = TRUE;
        }
        if (!isUnownForm) {
            matches = FALSE;
        }
    }
    return matches;
}

// TODO
Battle::Battle() {
    _B0 = 0;
    _B4 = 0;
    _70 = 0;
    _74 = 0;
    for (s32 i = 0; i < 4; i++) {
        _B8[i].allocate(MAX_LIST_ENTRIES);
    }
}

// TODO
Battle::~Battle() {}

// TODO Looks for a personality with the given gender, nature and form, each of which can be negative for any. It is
// shiny when shiny is positive, not shiny when it is 0, and either when it is negative. Returns 0 when none is found.
static u32 fn_80177F88(s32 species, u32 otId, s32 shiny, s32 gender, s32 nature, s32 form) {
    u32 personality;
    u32 otXor = (otId >> 16) ^ (otId & 0xFFFF);
    u8 genderRatio = lbl_8063CE34.speciesData.fn_80391C4C(species);
    if (genderRatio == GENDER_RATIO_MALE_ONLY || genderRatio == GENDER_RATIO_FEMALE_ONLY ||
        genderRatio == GENDER_RATIO_NO_GENDER || gender == GENDER_NONE) {
        gender = -1;
    }
    if (species != SPECIES_UNOWN) {
        form = -1;
    }
    if (shiny > 0) {
        u32 bits = random32() & 0x1FFF;
        u32 lowBits = random(GSmath::getRandSeed()) & 0x1F;
        for (s32 i = 0; i < 0x20; i++) {
            u32 lowStart = lowBits & 7;
            u32 highStart = (lowBits >> 3) & 7;
            lowBits++;
            lowBits &= 0x1F;
            for (u32 j = 0; j < 0x2000; j++) {
                u32 mask;
                u32 lowHalf;
                u32 highHalf;
                u32 remaining = bits;
                lowHalf = lowStart;
                highHalf = highStart;
                bits = (bits + 1) & 0x1FFF;
                for (s32 k = 3; k < 16; k++) {
                    mask = 1 << k;
                    if (otXor & mask) {
                        if (remaining & 1) {
                            lowHalf |= mask;
                        } else {
                            highHalf |= mask;
                        }
                    } else if (remaining & 1) {
                        lowHalf |= mask;
                        highHalf |= mask;
                    }
                    remaining >>= 1;
                }
                personality = lowHalf | (highHalf << 16);
                // This compares with the gender itself, not with the gender ratio of the species.
                s32 personalityGender = (personality & 0xFF) < gender;
                BOOL natureMatches = isNature(personality, nature);
                BOOL genderMatches = isGender(personalityGender, gender);
                BOOL formMatches = isForm(personality, species, form);
                if (natureMatches && genderMatches && formMatches) {
                    return personality;
                }
            }
        }
        return 0;
    }
    personality = random32(GSmath::getRandSeed());
    for (u32 i = 0; i < 0x10000; i++, personality++) {
        if (shiny == 0 && Pokemon_IsPersonalityShiny(otId, personality)) {
            continue;
        }
        s32 personalityGender = (personality & 0xFF) < gender;
        BOOL natureMatches = isNature(personality, nature);
        BOOL genderMatches = isGender(personalityGender, gender);
        BOOL formMatches = isForm(personality, species, form);
        if (natureMatches && genderMatches && formMatches) {
            return personality;
        }
    }
    return 0;
}

// TODO Returns the file of the Pokemon of a colosseum.
u32 Battle::fn_8017831C(s32 coloId) {
    u32 index = _00._08 == 1 ? 2 : 0;
    index |= _00._14 == 2;
    return lbl_8063CE34._60.fn_8039822C(coloId, index);
}

// TODO Returns the index of a random trainer, from start on, whose rank is not too high and that was not met yet.
s32 Battle::fn_80178354(s32 coloId, u32 random, s32 start, Unk80177C24 *arg3) {
    s32 knownCount = MAX_KNOWN_TRAINERS;
    if (_00._18 < MAX_KNOWN_TRAINERS) {
        knownCount = _00._18;
    }
    s32 count = 0;
    s32 end = 0;
    s32 *trainers = new s32[_AC->mHeader.mCount + 1];
    for (TrainerDeckEntry *trainer = &_AC->mEntries[start]; start < _AC->mHeader.mCount; start++, trainer++) {
        BOOL known = FALSE;
        for (s32 i = 0; i < knownCount; i++) {
            if (!_00._00 && start == _78[i]) {
                known = TRUE;
                break;
            }
        }
        if (!known && trainer->_5D <= arg3->_10) {
            trainers[end++] = start;
            count++;
        }
    }
    trainers[end] = -1;
    if (count == 0) {
        delete[] trainers;
        return -1;
    }
    s32 result = trainers[random % count];
    delete[] trainers;
    return result;
}

// TODO Chooses the trainer of a colosseum. Returns NULL when there is none.
TrainerDeckEntry *Battle::fn_80178494(s32 coloId, Unk80177C24 *arg1) {
    s32 index;
    u32 fileId = lbl_8063CE34._60.fn_8039817C(coloId, _00._04);
    _AC = (TrainerDeck *)GScache::getCachedFile(TRAINER_DECK_FSYS, fileId);
    if (!_AC) {
        return NULL;
    }

    switch (arg1->_0C) {
        case 1: {
            _94._0 = lbl_8063CE34._60.fn_80398128(coloId, _00._04);
            arg1->_28 = _94.random32();
            u32 value = _94.random32();
            for (s32 i = 0; i < arg1->_18; i++) {
                value = _94.random32();
            }
            index = fn_80178354(coloId, value, 0, arg1);
            if (_00._18 < MAX_KNOWN_TRAINERS) {
                _78[_00._18] = index;
            }
            break;
        }
        case 0: {
            arg1->_28 = random32(GSmath::getRandSeed());
            u32 value = random(GSmath::getRandSeed());
            index = fn_80178354(coloId, value, lbl_8063CE34._60.fn_80398128(coloId, _00._04), arg1);
            if (_00._18 < MAX_KNOWN_TRAINERS) {
                _78[_00._18] = index;
            }
            break;
        }
        case 2:
            arg1->_28 = (coloId + 2) * 12345;
            if (arg1->_00) {
                index = lbl_8063CE34._60.fn_80398128(coloId, _00._04);
                if (lbl_8063CE34._60.fn_80397E78(coloId) == 0x3F1 &&
                    (lbl_8063CE34._60.fn_80397EAC(coloId) == 4 || lbl_8063CE34._60.fn_80397EAC(coloId) == 8)) {
                    switch (fn_8007C6D4()) {
                        case 1: break;
                        case 2: index += 1; break;
                        case 0: index += 2; break;
                    }
                }
            } else {
                index = arg1->_18 + lbl_8063CE34._60.fn_80398128(coloId, _00._04);
            }
            break;
        default: return NULL;
    }
    if (index < 0 || index == 0xFF) {
        return NULL;
    }
    TrainerDeckEntry *trainer = &_AC->mEntries[index];
    if (arg1->_0C == 1) {
        trainer->_0C = fileId + index;
    }
    return trainer;
}

// TODO Fills the record of the opponent from its entry.
void Battle::fn_801787A8(s32 coloId, Unk80058EA0 *arg1, const TrainerDeckEntry *trainer) {
    fn_800E4874((u8)trainer->_10._0, arg1, 0);
    arg1->_000._000 = _00._28;
    arg1->_000._01c = trainer->_08;
    arg1->_000._01e = 0;
    arg1->_000._020 = trainer->_10;
    arg1->_000._1ee = trainer->_5C_4_3;

    s32 variant = 0;
    if (_00._00) {
        u8 count = lbl_8063CE34._60.fn_803982EC(coloId, 1);
        if (count) {
            variant = _94.random() % count;
        }
        if (coloId == 0x1D) {
            if (_00._24 == 50) {
                variant = 1;
            }
            if (_00._24 == 100) {
                variant = 2;
            }
        }
        s32 special = lbl_8063CE34._60.fn_803982B8(coloId);
        if (special && fn_8017B378()) {
            variant = special - 1;
        }
    } else {
        u8 count = lbl_8063CE34._60.fn_803982EC(coloId, 0);
        if (count) {
            variant = _94.random() % count;
        }
    }
    fn_800E46A4(arg1->_000._004, trainer->_04, ARRAY_LENGTH(arg1->_000._004));
    fn_800E46A4(arg1->_000._02c, trainer->_1C[variant], ARRAY_LENGTH(arg1->_000._02c));
    fn_800E46A4(arg1->_000._060, trainer->_2C[variant], ARRAY_LENGTH(arg1->_000._060));
    fn_800E46A4(arg1->_000._168, trainer->_3C[variant], ARRAY_LENGTH(arg1->_000._168));
    fn_800E46A4(arg1->_000._100, trainer->_4C[variant], ARRAY_LENGTH(arg1->_000._100));
    arg1->_000._1f0[0] = trainer->_1C[variant];
    arg1->_000._1f0[1] = trainer->_2C[variant];
    arg1->_000._1f0[5] = trainer->_3C[variant];
    arg1->_000._1f0[4] = trainer->_4C[variant];
    arg1->_000._1ef = 0xFF;
}

// TODO Returns a random move that a Pokemon can learn and that is not among its four known moves. A kind from 1 to 4
// is the highest rank of a TM, 5 takes that rank from the table, 0 is a move learned by level and 6 is any of these.
u16 Battle::fn_80178A00(Pokemon *mon, s32 rank, u16 *knownMoves, s32 kind, BOOL hasPower) {
    s32 species = Pokemon_GetValue(mon, MON_DATA_SPECIES, NULL);
    s32 form = Pokemon_GetValue(mon, MON_DATA_FORM, NULL);
    Unk80178A00 *moves = new Unk80178A00;
    s32 tmCount = lbl_8063CE34._68.fn_8039891C();
    u16 move;
    if (kind > 0) {
        s32 highestRank = -1;
        switch (kind) {
            case 1:
            case 2:
            case 3:
            case 4: highestRank = kind; break;
            case 5: highestRank = lbl_80420FB0[rank]._0; break;
        }
        for (s32 i = 0; i < tmCount; i++) {
            if (!Pokemon_CanLearnTM(mon, i)) {
                continue;
            }
            s32 moveRank = lbl_8063CE34._68.fn_8039896C(i);
            move = lbl_8063CE34._68.fn_80398938(i);
            if (moveRank != 0 && (highestRank > 3 || moveRank <= highestRank)) {
                BOOL moveHasPower = lbl_8063CE34.moveData.fn_80392BA0(move) != 0;
                if ((hasPower && moveHasPower) || (!hasPower && !moveHasPower)) {
                    moves->add(move);
                }
            }
        }
    }
    if (kind == 0 || kind == 6) {
        u16 levelUpMoves[LEVEL_UP_MOVES_MAX + 2];
        Pokemon_LoadLevelUpMovesOf(species, form, levelUpMoves);
        for (s32 i = 0; i < LEVEL_UP_MOVES_MAX; i++) {
            if (levelUpMoves[i] == 0xFFFF) {
                break;
            }
            move = levelUpMoves[i] & 0x1FF;
            u16 level = (levelUpMoves[i] & 0xFE00) >> 9;
            if ((_00._14 == 1 || _00._14 == 6) && _6C < level) {
                continue;
            }
            BOOL moveHasPower = lbl_8063CE34.moveData.fn_80392BA0(move) != 0;
            if ((hasPower && moveHasPower) || (!hasPower && !moveHasPower)) {
                moves->add(move);
            }
        }
    }
    u16 result = MOVE_NONE;
    s32 index = _A0.random() % moves->_0;
    for (s32 i = 0; i < moves->_0; i++) {
        BOOL known = FALSE;
        result = moves->_4[index];
        for (s32 j = 0; j < LEARNED_MOVES_MAX; j++) {
            if (result == knownMoves[j]) {
                result = MOVE_NONE;
                known = TRUE;
                break;
            }
        }
        if (!known) {
            break;
        }
        index++;
        if (index >= moves->_0) {
            index = 0;
        }
    }
    if (result == MOVE_NONE || result > MOVE_SHADOW_FORCE) {
        result = MOVE_NONE;
    }
    delete moves;
    return result;
}

// TODO Gives a random form to a Pokemon, taken from its personality.
void Battle::fn_80178D40(const PokemonDeckEntry *entry, u32 personality, Pokemon *mon) {
    u32 form = 0;
    switch (entry->mSpecies) {
        case SPECIES_UNOWN:     form = personality % 28; break;
        case SPECIES_BURMY:     form = personality % 3; break;
        case SPECIES_SHELLOS:
        case SPECIES_GASTRODON: form = personality % 2; break;
        case SPECIES_DEOXYS:    form = personality % 4; break;
    }
    Pokemon_SetValue(mon, MON_DATA_FORM, &form);
}

// TODO Makes the Pokemon of an entry. The first two slots can take the items of the trainer.
void Battle::fn_80178E10(Unk80058EA0_1FC *dest, const PokemonDeckEntry *entry, Unk80177C24 *arg2, s32 slot) {
    Unk800570E8 origin;
    OSCalendarTime time;
    u8 evs[6];
    u8 ivs[6];
    u16 knownMoves[LEARNED_MOVES_MAX];
    u16 moves[LEARNED_MOVES_MAX];
    u32 value;
    u32 item;
    Pokemon *mon;
    Unk80420FB0 *rankData;
    s32 i;
    if (_00._10 < (s32)ARRAY_LENGTH(lbl_80420FB0)) {
        rankData = &lbl_80420FB0[_00._10];
    }
    mon = Pokemon_New(0);
    u32 personality = fn_80177F88(entry->mSpecies,
                                  arg2->_28,
                                  (entry->_02 & POKEMON_DECK_NOT_SHINY ? 1 : 0) - 1,
                                  entry->_02 & POKEMON_DECK_RANDOM_GENDER ? -1 : entry->_0B,
                                  entry->_02 & POKEMON_DECK_RANDOM_NATURE ? -1 : entry->_0C,
                                  entry->_02 & POKEMON_DECK_RANDOM_FORM ? -1 : entry->_0D);
    Pokemon_InitWith(mon, entry->mSpecies, 100, 32, TRUE, personality, 1, arg2->_28);
    value = entry->_0D;
    Pokemon_SetValue(mon, MON_DATA_FORM, &value);
    if (entry->_02 & POKEMON_DECK_RANDOM_FORM) {
        fn_80178D40(entry, personality, mon);
    }
    value = 4;
    Pokemon_SetValue(mon, MON_DATA_POKEBALL, &value);
    value = SpeciesData_GetSpeciesValue(entry->mSpecies, SPECIES_DATA_ABILITY_1);
    u32 secondAbility = SpeciesData_GetSpeciesValue(entry->mSpecies, SPECIES_DATA_ABILITY_2);
    if (secondAbility && (entry->_02 & POKEMON_DECK_SECOND_ABILITY)) {
        value = secondAbility;
    }
    Pokemon_SetValue(mon, MON_DATA_ABILITY, &value);
    value = 0xFF;
    Pokemon_SetValue(mon, MON_DATA_FRIENDSHIP, &value);

    // The random moves come after the others, so that they do not repeat them.
    memset(moves, 0, sizeof(moves));
    s32 moveCount = 0;
    for (i = 0; i < LEARNED_MOVES_MAX; i++) {
        if (entry->_20[i] && !(entry->_20[i] & 0x8000)) {
            moves[moveCount++] = entry->_20[i];
            if (moveCount == LEARNED_MOVES_MAX) {
                break;
            }
        }
    }
    for (i = 0; i < LEARNED_MOVES_MAX; i++) {
        if (entry->_20[i] && (entry->_20[i] & 0x8000)) {
            moves[moveCount++] = entry->_20[i];
            if (moveCount == LEARNED_MOVES_MAX) {
                break;
            }
        }
    }
    memset(knownMoves, 0, sizeof(knownMoves));
    for (i = 0; i < LEARNED_MOVES_MAX; i++) {
        Pokemon_SetMoveSlot(mon, MOVE_NONE, i);
    }
    u8 knownCount = 0;
    for (i = 0; i < LEARNED_MOVES_MAX; i++) {
        u16 move = moves[i];
        if (move <= MOVE_SHADOW_FORCE) {
            knownMoves[knownCount] = move;
            if (move) {
                Pokemon_SetMoveSlot(mon, move, knownCount);
                knownCount++;
            }
        } else if (move & 0x8000) {
            knownMoves[knownCount] = fn_80178A00(mon, entry->_0E, knownMoves, move & 0xF, ((move >> 4) & 1) ^ 1);
            if (knownMoves[knownCount]) {
                Pokemon_SetMoveSlot(mon, knownMoves[knownCount], knownCount);
                knownCount++;
            }
        }
    }
    if (knownCount == 0) {
        knownMoves[knownCount] = lbl_8063CE34.levelUpMoveData.fn_80392878(entry->mSpecies, 0);
        Pokemon_SetMoveSlot(mon, lbl_8063CE34.levelUpMoveData.fn_80392878(entry->mSpecies, 0), knownCount);
    }

    if (entry->_02 & POKEMON_DECK_RANDOM_IVS) {
        for (i = 0; i < 6; i++) {
            ivs[i] = rankData->_1 + (u8)(_A0.random() % rankData->_2);
        }
    } else {
        for (i = 0; i < 6; i++) {
            ivs[i] = entry->_10[i];
        }
    }
    for (i = 0; i < 6; i++) {
        value = ivs[i];
        Pokemon_SetValue(mon, lbl_803FC5F8[i], &value);
    }

    item = ITEM_NONE;
    switch ((entry->_02 & POKEMON_DECK_ITEM_MODE) >> 12) {
        case 0: break;
        case 1: item = entry->_28[0]; break;
        case 2: {
            s32 index = _A0.random() & 3;
            for (i = 0; i < 4; i++) {
                if (entry->_28[index]) {
                    item = entry->_28[index];
                    break;
                }
                index++;
                index &= 3;
            }
            break;
        }
        case 3:
        case 4: {
            if ((entry->_02 & POKEMON_DECK_ITEM_MODE) >> 12 == 3) {
                rankData = &lbl_80420FB0[_60->_5D];
            }
            s32 itemCount = 0;
            for (i = 0; i < 4; i++) {
                if (entry->_28[i]) {
                    itemCount++;
                }
            }
            if (itemCount) {
                itemCount--;
                item = entry->_28[rankData->_3[itemCount]];
            }
            break;
        }
    }
    if (slot == 0 && _60->_84[0]) {
        item = _60->_84[0];
    }
    if (slot == 1 && _60->_84[1]) {
        item = _60->_84[1];
    }
    if (item) {
        Pokemon_SetValue(mon, MON_DATA_HELD_ITEM, &item);
    }

    memset(evs, 0, sizeof(evs));
    s32 share;
    s32 firstCount = 0;
    s32 secondCount = 0;
    s32 total;
    if (arg2->_0C) {
        total = entry->_16;
    } else {
        total = lbl_803FC618[arg2->_10];
    }
    for (i = 0; i < 6; i++) {
        if (entry->_18[i] == 2) {
            firstCount++;
        }
        if (entry->_18[i] == 1) {
            secondCount++;
        }
    }
    switch (entry->_02 & POKEMON_DECK_EV_MODE) {
        case 0:
            if (firstCount) {
                share = total / firstCount;
                if (share > MAX_EV) {
                    share = MAX_EV;
                }
                for (i = 0; i < 6; i++) {
                    if (entry->_18[i] == 2) {
                        evs[i] = share;
                        total -= share;
                    }
                }
            }
        case 1:
            if (secondCount && total) {
                share = total / secondCount;
                if (share > MAX_EV) {
                    share = MAX_EV;
                }
                for (i = 0; i < 6; i++) {
                    if (entry->_18[i] == 1) {
                        evs[i] = share;
                    }
                }
            }
            break;
        case 2:
            for (i = 0; i < 6; i++) {
                evs[i] = entry->_18[i];
            }
            break;
    }
    for (i = 0; i < 6; i++) {
        value = evs[i];
        Pokemon_SetValue(mon, lbl_803FC608[i], &value);
    }

    s32 level = _6C;
    if (level) {
        value = Pokemon_GetSpeciesBaseExpAt(Pokemon_GetValue(mon, MON_DATA_SPECIES, NULL), level);
        Pokemon_SetValue(mon, MON_DATA_EXPERIENCE, &value);
        Pokemon_CalcLevelAndStats(mon);
    }
    BoxPokemon_Copy(&mon->box, dest->boxMon());

    OSTicksToCalendarTime(OSGetTime(), &time);
    origin._0 = time.year - 2000;
    origin._2 = time.mon + 1;
    origin._4 = time.mday;
    origin._6 = BoxPokemon_GetValue(dest->boxMon(), MON_DATA_LEVEL, NULL);
    origin._8 = arg2->_28;
    fn_802503D8(0x5316, origin._c);
    fn_800570E8(dest->boxMon(), &origin);
    fn_8016E0A0(mon);
    dest->_88 = -1;
    dest->_89 = 0;
    dest->_8a_7 = TRUE;
    dest->_8b = entry->_30;
}

// TODO Adds to a list the entries of another one that have one of the four types. Returns how many it found.
s32 Battle::fn_8017991C(Unk80177EA4 *dest, Unk80177EA4 *source, s32 start, s32 end, u8 *types) {
    s32 count = 0;
    if (end == 0) {
        return 0;
    }
    for (s32 i = start; i < end; i++) {
        PokemonDeckEntry *entry = source->get(i);
        for (s32 j = 0; j < 4; j++) {
            if (entry->_08 == types[j] || entry->_09 == types[j] || types[j] == ANY_TYPE) {
                entry->_1E = FALSE;
                entry->_1F = j;
                dest->add(entry);
                count++;
                break;
            }
        }
    }
    return count;
}

// TODO Lists the entries that the opponent can use, by groups of _0F. Each failed choice of a team widens the types.
void Battle::fn_801799EC(u8 rank, PokemonDeckEntry *begin, PokemonDeckEntry *end, Unk80177EA4 *dest) {
    TrainerDeckEntry *trainer = _60;
    Unk80177EA4 lists[3];
    for (s32 i = 0; i < 3; i++) {
        lists[i].allocate(MAX_LIST_ENTRIES);
    }
    for (PokemonDeckEntry *entry = begin; entry != end; entry++) {
        if (!fn_80177C24(entry, rank) || entry->_04 > _6C) {
            continue;
        }
        if (_00._14 == 1 && !(entry->_02 & POKEMON_DECK_MODE_1)) {
            continue;
        }
        if (_00._14 == 2 && !(entry->_02 & POKEMON_DECK_MODE_2)) {
            continue;
        }
        if (_00._14 == 6 && !(entry->_02 & POKEMON_DECK_MODE_6)) {
            continue;
        }
        u8 mask = 1 << entry->_0F;
        if (mask & 0x0F) {
            lists[0].add(entry);
        } else if (mask & 0x10) {
            lists[1].add(entry);
        } else {
            lists[2].add(entry);
        }
    }

    u8 types[4];
    memcpy(types, trainer->_60, sizeof(types));
    switch (_68) {
        case 4: types[0] = types[1] = ANY_TYPE;
        case 3: types[2] = types[3] = ANY_TYPE;
    }
    dest->_4 = 0;
    fn_8017991C(dest, &lists[0], 0, lists[0]._4, types);
    fn_8017991C(dest, &lists[1], 0, lists[1]._4, types);
    fn_8017991C(dest, &lists[2], 0, lists[2]._4, types);
}

// TODO Chooses the team of the opponent. Returns whether every group had enough entries.
BOOL Battle::fn_80179C7C(PokemonDeckEntry *begin,
                         PokemonDeckEntry *end,
                         PokemonDeckEntry **result,
                         const Unk803FC4D8 *counts) {
    s32 j;
    s32 i;
    s32 chosen = 0;
    PokemonDeckEntry *entry;
    BOOL none;
    s32 wanted;
    BOOL complete = TRUE;
    Unk80177EA4 entries;
    entries.allocate(MAX_LIST_ENTRIES);
    u8 takenTypes[6];
    memset(takenTypes, 0, sizeof(takenTypes));
    fn_801799EC(_00._10, begin, end, &entries);
    for (i = 0; i < 4; i++) {
        _B8[i]._4 = 0;
    }
    s32 entryCount = entries.count();
    if (_64 > entryCount) {
        return FALSE;
    }
    for (i = 0; i < 4; i++, counts++) {
        for (s32 j = 0; j < entryCount; j++) {
            PokemonDeckEntry *entry = entries.get(j);
            if (chosen) {
                BOOL found = FALSE;
                for (s32 k = 0; k < chosen; k++) {
                    if (result[k] == entry) {
                        found = TRUE;
                        break;
                    }
                }
                if (found) {
                    continue;
                }
            }
            u8 mask = 1 << entry->_0F;
            if (_68 >= 1 && (mask & 0x0F)) {
                mask |= 0x0F;
            }
            if (_68 >= 2 && (mask & 0x30)) {
                mask |= 0x30;
            }
            if (_68 >= 2) {
                mask |= 0x3F;
            }
            if (counts->_1 & mask) {
                entry->_1E = FALSE;
                _B8[i].add(entry);
            }
        }
        wanted = counts->_0;
        if (_B8[i]._4 < wanted) {
            complete = FALSE;
            break;
        }

        // First the entries that have a type of the trainer.
        none = FALSE;
        for (j = 0; j < wanted; j++) {
            s32 index = _A0.random() % _B8[i]._4;
            s32 first = index;
            entry = _B8[i].get(index);
            while (fn_80177CB0(result, chosen, entry->mSpecies) || !fn_80177CE4(_60, entry, takenTypes)) {
                index++;
                if (index == _B8[i]._4) {
                    index = 0;
                }
                if (first == index) {
                    none = TRUE;
                    break;
                }
                entry = _B8[i].get(index);
            }
            if (none) {
                break;
            }
            result[chosen++] = entry;
            entry->_1E = TRUE;
            wanted--;
        }
        for (s32 j = 0; j < wanted; j++) {
            PokemonDeckEntry *entry;
            s32 index = _A0.random() % _B8[i]._4;
            s32 first = index;
            entry = _B8[i].get(index);
            while (fn_80177CB0(result, chosen, entry->mSpecies)) {
                index++;
                if (index == _B8[i]._4) {
                    index = 0;
                }
                if (first == index) {
                    return FALSE;
                }
                entry = _B8[i].get(index);
            }
            result[chosen++] = entry;
            entry->_1E = TRUE;
        }
    }
    return complete;
}

// TODO Chooses count entries with an index from start to end, whose species are not among those of the six entries.
BOOL Battle::fn_8017A028(
    PokemonDeck *pokeDeck, PokemonDeckEntry **entries, PokemonDeckEntry **result, s32 count, s32 start, s32 end) {
    if (_00._0C == 1) {
        _A0._0 = _60->_0C;
        for (s32 i = 0; i < 6; i++) {
            _A0.random();
        }
    } else {
        _A0._0 = random32(GSmath::getRandSeed());
    }

    PokemonDeckEntry *entry;
    PokemonDeckEntry *deckEntries = pokeDeck->mEntries;
    s32 deckCount;
    s32 chosen;
    for (s32 i = 0; i < MAX_PARTY_SIZE; i++) {
        result[i] = NULL;
    }
    chosen = 0;
    deckCount = pokeDeck->mHeader.mCount;
    s32 index = _A0.random() % pokeDeck->mHeader.mCount;
    for (s32 i = 0; i < deckCount * 4; i++, index++) {
        if (index == deckCount) {
            index = 0;
        }
        entry = &deckEntries[index];
        if (index < start || index > end) {
            continue;
        }
        if (!fn_80177C24(entry, _00._10) || entry->_04 > _6C) {
            continue;
        }
        if (i < deckCount * 2 && (random(GSmath::getRandSeed()) & 1)) {
            continue;
        }
        BOOL found = FALSE;
        for (s32 j = 0; j < MAX_PARTY_SIZE; j++) {
            if (entry->mSpecies == entries[j]->mSpecies) {
                found = TRUE;
                break;
            }
        }
        if (found) {
            continue;
        }
        found = FALSE;
        for (s32 j = 0; j < chosen; j++) {
            if (entry->mSpecies == result[j]->mSpecies) {
                found = TRUE;
                break;
            }
        }
        if (found) {
            continue;
        }
        result[chosen++] = entry;
        if (chosen == count) {
            break;
        }
    }
    if (chosen != count) {
        for (s32 i = 0; i < MAX_PARTY_SIZE; i++) {
            result[i] = &deckEntries[i];
        }
    }
    return TRUE;
}

// TODO Makes a team that is chosen at random in the range of the trainer.
BOOL Battle::fn_8017A330(s32 coloId, TrainerDeckTeam *team, Unk80177C24 *arg2) {
    TrainerDeckEntry *trainer = _60;
    PokemonDeck *pokeDeck = (PokemonDeck *)GScache::getCachedFile(TRAINER_DECK_FSYS, fn_8017831C(coloId));
    if (!pokeDeck) {
        return FALSE;
    }
    PokemonDeckEntry *deckEntries = pokeDeck->mEntries;
    Unk80058EA0_1FC *mon;
    _64 = arg2->_20;
    if (_64 == 0) {
        _64 = team->mTeamSize;
    }
    if (_64 == 0) {
        _64 = MAX_PARTY_SIZE;
    }
    if (_64 == 0) {
        return FALSE;
    }

    const Unk803FC4D8 *counts = lbl_80420FE8[trainer->_5E][0];
    counts += (MAX_PARTY_SIZE - _64) * 4;
    u16 end = team->mPokeDeckEnd;
    if (end == 0xFFFF || end == 0) {
        end = pokeDeck->mHeader.mCount;
    }
    PokemonDeckEntry *rangeBegin = &deckEntries[team->mPokeDeckStart];
    PokemonDeckEntry *rangeEnd = &deckEntries[end];
    PokemonDeckEntry *entries[MAX_PARTY_SIZE];
    BOOL complete;
    for (s32 i = 0; i < 5; i++) {
        memset(entries, 0, sizeof(entries));
        _68 = i;
        complete = fn_80179C7C(rangeBegin, rangeEnd, entries, counts);
        if (complete) {
            break;
        }
    }
    if (_00._00 && lbl_8063CE34._60.fn_8039809C(_7C) && lbl_8063CE34._60.fn_80398014(_7C, 0)) {
        u32 slot;
        if (_00._10 < 3) {
            slot = 0;
        } else if (_00._10 < 6) {
            slot = 1;
        } else {
            slot = 2;
        }
        s32 index = lbl_8063CE34._60.fn_80398014(_7C, slot) - 1;
        if (index >= 0) {
            s32 last = _64 - 1;
            entries[last] = &deckEntries[index];
        }
    }
    if (!complete) {
        memset(entries, 0, sizeof(entries));
        s32 index = _A0.random() % pokeDeck->mHeader.mCount;
        for (s32 i = 0; i < _64; i++) {
            entries[i] = &deckEntries[index];
            index++;
            if (index >= pokeDeck->mHeader.mCount) {
                index = 0;
            }
        }
    }

    s32 previous = -1;
    for (s32 i = 0; i < 2; i++) {
        s32 found = -1;
        u8 type = _60->_60[i];
        for (s32 j = 0; j < _64; j++) {
            if (type == ANY_TYPE || type == entries[j]->_08 || type == entries[j]->_09) {
                if (previous != j) {
                    found = j;
                    break;
                }
            }
        }
        if (found >= 0) {
            if (i == 0) {
                arg2->_48[found]->_8a_6 = TRUE;
            } else {
                arg2->_48[found]->_8a_5 = TRUE;
            }
        }
        previous = found;
    }

    for (s32 i = 0; i < _64; i++) {
        mon = arg2->_48[i];
        fn_80178E10(mon, entries[i], arg2, entries[i]->_1F);
    }
    for (s32 i = _64; i < MAX_PARTY_SIZE; i++) {
        mon = arg2->_48[i];
        clearPokemon(mon);
    }
    if (_71) {
        PokemonDeckEntry *rentals[MAX_PARTY_SIZE];
        fn_8017A028(pokeDeck, entries, rentals, MAX_PARTY_SIZE, 0x54, 0x18C);
        for (s32 i = 0; i < MAX_PARTY_SIZE; i++) {
            mon = arg2->_30[i];
            fn_80178E10(mon, rentals[i], arg2, 0xFF);
        }
    }
    return TRUE;
}

// TODO Makes a team that is the entries from the start of its range on.
BOOL Battle::fn_8017A754(s32 coloId, TrainerDeckTeam *team, Unk80177C24 *arg2) {
    PokemonDeck *pokeDeck = (PokemonDeck *)GScache::getCachedFile(TRAINER_DECK_FSYS, fn_8017831C(coloId));
    if (!pokeDeck) {
        return FALSE;
    }
    PokemonDeckEntry *deckEntries = pokeDeck->mEntries;
    if (!deckEntries) {
        return FALSE;
    }

    PokemonDeckEntry *entries[MAX_PARTY_SIZE];
    Unk80058EA0_1FC *mon;
    for (s32 i = 0; i < team->teamSize(); i++) {
        mon = arg2->_48[i];
        entries[i] = deckEntries + team->mPokeDeckStart + i;
        fn_80178E10(mon, entries[i], arg2, 0xFF);
    }
    for (s32 i = team->teamSize(); i < MAX_PARTY_SIZE; i++) {
        mon = arg2->_48[i];
        clearPokemon(mon);
    }
    if (_71) {
        PokemonDeckEntry *rentals[MAX_PARTY_SIZE];
        fn_8017A028(pokeDeck, entries, rentals, MAX_PARTY_SIZE, 0x54, 0x18C);
        for (s32 i = 0; i < MAX_PARTY_SIZE; i++) {
            mon = arg2->_30[i];
            fn_80178E10(mon, rentals[i], arg2, 0xFF);
        }
    }
    return TRUE;
}

// TODO Makes the team of the trainer.
BOOL Battle::fn_8017A8CC(s32 coloId, TrainerDeckEntry *trainer, Unk80177C24 *arg2, Unk8011C974 *settings) {
    if (arg2->_0C == 1) {
        _A0._0 = trainer->_0C;
        for (s32 i = 0; i < _00._18; i++) {
            _A0.random();
        }
    } else {
        _A0._0 = random32(GSmath::getRandSeed());
    }

    u32 index = arg2->_08 == 1 ? 1 : 0;
    index |= arg2->_14 == 2 ? 2 : 0;
    TrainerDeckTeam *team = &trainer->_64[index];

    for (u8 i = 0; i < 2; i++) {
        for (s32 j = 0; j < MAX_PARTY_SIZE; j++) {
            settings->_4984[i]._1fc[j]._8a_6 = FALSE;
            settings->_4984[i]._1fc[j]._8a_5 = FALSE;
            settings->_4984[i]._1fc[j]._8a_4 = FALSE;
            settings->_4984[i]._1fc[j]._8b = 0;
        }
    }
    if (team->_1) {
        if (trainer->_60[0] != 0xFF) {
            settings->_4984[0]._1fc[trainer->_60[0]]._8a_6 = TRUE;
        }
        if (trainer->_60[1] != 0xFF) {
            settings->_4984[0]._1fc[trainer->_60[1]]._8a_6 = TRUE;
        }
        if (trainer->_60[2] != 0xFF) {
            settings->_4984[0]._1fc[trainer->_60[2]]._8a_5 = TRUE;
        }
        if (trainer->_60[3] != 0xFF) {
            settings->_4984[0]._1fc[trainer->_60[3]]._8a_5 = TRUE;
        }
        return fn_8017A754(coloId, team, arg2);
    }
    return fn_8017A330(coloId, team, arg2);
}

// TODO Prepares the opponent of a colosseum, arg4 being the number of those already beaten.
BOOL Battle::fn_8017AB4C(s32 coloId, s32 arg1, s32 arg2, s32 teamSize, s32 arg4, Unk8011C974 *settings) {
    BOOL isLast = arg4 >= lbl_8063CE34._60.fn_80397FE0(coloId);
    if (coloId == 0x1D) {
        isLast = FALSE;
        s32 round = arg4 % 10;
        if (round == 9) {
            isLast = TRUE;
        }
        if (round == 0) {
            memset(settings->_0118._0f, 0xFF, sizeof(settings->_0118._0f));
        }
    } else if (isLast) {
        arg4 = 0;
    }
    return fn_8017AC3C(coloId, arg1, arg2, teamSize, arg4, isLast, settings);
}

// TODO Prepares the opponent of a colosseum. arg5 is set for the last one.
BOOL Battle::fn_8017AC3C(s32 coloId, s32 arg1, s32 arg2, s32 teamSize, s32 arg4, BOOL arg5, Unk8011C974 *settings) {
    memset(&_00, 0, sizeof(_00));
    if (coloId <= 0 && coloId > 0x32) {
        return FALSE;
    }
    if (coloId >= 0x27 && coloId < 0x32) {
        _80 = TRUE;
    } else {
        _80 = FALSE;
    }
    _60 = NULL;
    if (!arg5 && arg4 == 0 && lbl_8063CE34._60.fn_80397FE0(coloId) > 1) {
        memset(settings->_0118._0f, 0xFF, sizeof(settings->_0118._0f));
    }
    _00._00 = arg5;
    _78 = settings->_0118._0f;
    _7C = coloId;
    _00._18 = arg4;
    _00._14 = arg1;
    _00._08 = arg2;
    _00._24 = settings->_0016;
    if (teamSize < 0) {
        teamSize = 0;
    }
    if (teamSize > MAX_PARTY_SIZE) {
        teamSize = MAX_PARTY_SIZE;
    }
    _00._20 = teamSize;
    _00._2C = &settings->_4984[0];
    for (s32 i = 0; i < MAX_PARTY_SIZE; i++) {
        _00._48[i] = &settings->_4984[0]._1fc[i];
    }
    settings->_0019 = lbl_8063CE34._60.fn_80397F8C(coloId, _00._08 == 1);
    settings->_0008 = _00._08;
    settings->_000c = 0;
    settings->_001b = 1;
    _00._04 = _00._00 == 0;
    if (coloId >= 0x18 && coloId <= 0x1A) {
        _71 = TRUE;
    } else {
        _71 = FALSE;
    }

    _00._1C = 0;
    Pokemon *mon = Pokemon_New(0);
    for (s32 i = 0; i < MAX_PARTY_SIZE; i++) {
        Unk80058EA0_1FC *member = &settings->_1ffc[0]._1fc[i];
        _00._30[i] = member;
        if (member->_8a_7) {
            s32 level = BoxPokemon_GetValue(member->boxMon(), MON_DATA_LEVEL, NULL);
            if (level > _00._1C) {
                _00._1C = level;
            }
            if (arg1 == 2) {
                _00._1C = 50;
                Pokemon_FromBoxPokemon(member->boxMon(), mon);
                u32 experience = Pokemon_GetSpeciesBaseExpAt(Pokemon_GetValue(mon, MON_DATA_SPECIES, NULL), 50);
                Pokemon_SetValue(mon, MON_DATA_EXPERIENCE, &experience);
                Pokemon_CalcLevelAndStats(mon);
                BoxPokemon_Copy(&mon->box, member->boxMon());
            }
        }
    }
    fn_8016E0A0(mon);

    _00._0C = lbl_8063CE34._60.fn_803980D0(coloId, _00._04);
    switch (arg1) {
        case 1: {
            u16 id = lbl_8063CE34._60.fn_80397F34(coloId, 0);
            _00._10 = id ? fn_80162A90(id) : 0;
            if (_71 || _00._1C < 30) {
                _6C = 30;
            } else {
                _6C = _00._1C;
            }
            break;
        }
        case 2: {
            u16 id = lbl_8063CE34._60.fn_80397F34(coloId, 1);
            _00._10 = id ? fn_80162A90(id) : 0;
            _6C = 50;
            break;
        }
        case 6: {
            u16 id = lbl_8063CE34._60.fn_80397F34(coloId, 0);
            _00._10 = id ? fn_80162A90(id) : 0;
            _6C = 5;
            break;
        }
    }
    if (coloId == 0x1D) {
        if (arg4 < 9) {
            _00._10 = 0;
        } else if (arg4 < 19) {
            _00._10 = 1;
        } else if (arg4 < 29) {
            _00._10 = 2;
        } else if (arg4 < 49) {
            _00._10 = 3;
        } else if (arg4 < 69) {
            _00._10 = 4;
        } else if (arg4 < 89) {
            _00._10 = 5;
        } else {
            _00._10 = 6;
        }
    }
    if (coloId == 0x1D) {
        arg4 %= 10;
        _00._18 = arg4;
    }

    TrainerDeckEntry *trainer = fn_80178494(coloId, &_00);
    if (!trainer) {
        return FALSE;
    }
    _60 = trainer;
    fn_801787A8(coloId, _00._2C, trainer);
    if (lbl_8063CE34._60.fn_80398284(coloId) && !arg5) {
        s32 rank = _00._10;
        if (rank < 0) {
            rank = 0;
        }
        if (rank > 7) {
            rank = 7;
        }
        if (arg1 == 1) {
            trainer->_88[0] = rank;
            trainer->_88[1] = rank + 0x20;
        } else if (arg1 == 2) {
            trainer->_88[0] = rank + 8;
            trainer->_88[1] = rank + 0x28;
        }
    }
    settings->_4984[0]._544_7_1 = _60->_02;
    settings->_4984[0]._545_4 = TRUE;
    settings->_4984[0]._544_0 = TRUE;
    settings->_0118._0c = _60->_5F;
    settings->_0118._0d = coloId;
    settings->_0118._0e = _00._04;
    for (s32 i = 0; i < 2; i++) {
        settings->_0118._00[i] = trainer->_88[i];
    }
    for (s32 i = 0; i < 4; i++) {
        settings->_0118._04[i] = trainer->_8C[i];
    }
    for (s32 i = 0; i < 4; i++) {
        settings->_0118._08[i] = trainer->_90[i];
    }
    settings->_0118._1f = _60->_60[0];
    BOOL result = fn_8017A8CC(coloId, trainer, &_00, settings);
    if (_71) {
        settings->_3bac[0] = settings->_1ffc[0];
    }
    if (_00._00 && fn_801C5504(fn_80162A90(0x3B), _00._28)) {
        fn_800E9554(&settings->_4984[0]._000._020);
    }
    return result;
}

static inline s32 parseDigits(const u16 *text) {
    s32 value = 0;
    for (s32 i = 0; i < 4; i++) {
        if (text[i] == 0) {
            break;
        }
        for (s32 digit = 0; digit < 10; digit++) {
            if (text[i] == lbl_803FC628[digit]) {
                value *= 10;
                value += digit;
                break;
            }
        }
    }
    return value;
}

// TODO Whether today is the date of the object returned by fn_8015F6E0.
BOOL Battle::fn_8017B378() {
    Unk8015F6E0 *object = fn_8015F6E0();
    s32 month = parseDigits(object->_00010._20);
    s32 day = parseDigits(&object->_00010._20[4]);
    OSCalendarTime time;
    OSTicksToCalendarTime(OSGetTime(), &time);
    if (time.mday == day && time.mon + 1 == month) {
        return TRUE;
    }
    return FALSE;
}
