#include ".unsorted/8017C588.hpp"

#include ".unsorted/8011C974.hpp"
#include ".unsorted/80162784.hpp"
#include ".unsorted/80163674.hpp"
#include ".unsorted/80165534.hpp"
#include ".unsorted/8016EFCC.hpp"
#include ".unsorted/80176EB4.hpp"
#include ".unsorted/80249D38.hpp"
#include ".unsorted/8038F424.hpp"
#include "ds/DSbridge.hpp"
#include "ds/battle/battle_lib.hpp"
#include "ds/party.hpp"

#include <string.h>

#include "common.hpp"

extern Unk8063CE34 lbl_8063CE34;

/* 0x8063F238 */ Unk8017C604 *lbl_8063F238;

// TODO Name
Unk8017C604 *fn_8017C588() {
    return lbl_8063F238;
}

// TODO Called by fn_801698C0, before fn_8017C6D8.
void fn_8017C590() {
    if (lbl_8063F238 == NULL) {
        lbl_8063F238 = new Unk8017C604;
    }
}

// TODO Called by fn_80169E8C.
void fn_8017C5D0() {
    if (lbl_8063F238 != NULL) {
        delete lbl_8063F238;
        lbl_8063F238 = NULL;
    }
}

Unk8017C604::Unk8017C604() {
    _00 = FALSE;
    memset(_02, 0, sizeof(_02));
}

// TODO Name
u8 Unk8017C604::fn_8017C648() {
    return _00;
}

// TODO Called by fn_8016F73C on its copy of the records at 0x8048D068.
void Unk8017C604::fn_8017C650(Unk8048D068 *arg0, s32 count) {
    if (_00) {
        Unk8048D068 *record = arg0;
        for (s32 i = 0; i < count; i++, record++) {
            memcpy(record->nickname, fn_8017C8FC(record->species), sizeof(record->nickname));
        }
    }
}

// TODO Called by fn_801698C0 with the object of fn_8011C974. The nicknames become the species names.
void Unk8017C604::fn_8017C6D8(Unk8011C974 *arg0) {
    Unk80165894 *obj = fn_80164C6C(0);

    if (arg0->_000c == 3 && obj != NULL && !fn_80166ABC(obj) && fn_80162A90(0x268) == 0) {
        _00 = TRUE;
    } else {
        _00 = FALSE;
        return;
    }

    for (s32 i = 0; i < MAX_PARTY_SIZE; i++) {
        BoxPokemon *boxMon = &arg0->_044c[2]._1fc[i]._00;
        char text[0x20];
        u16 name[0x20];

        BoxPokemon_GetValue(boxMon, MON_DATA_NICKNAME, _02[i]);
        fn_8017722C(text, _02[i], sizeof(text));
        fn_80176EB4(
            name,
            fn_802502F4(fn_80391F94(&lbl_8063CE34.speciesData, BoxPokemon_GetValue(boxMon, MON_DATA_SPECIES, NULL))),
            0x10);
        BoxPokemon_SetValue(boxMon, MON_DATA_NICKNAME, name);
    }
}

// TODO Called by unit 8017B4B8 with its copy of the party of each side.
void Unk8017C604::fn_8017C7F0(s32 arg0, Party *party) {
    if (_00) {
        _B4[arg0] = party;
        for (s32 i = 0; i < MAX_PARTY_SIZE; i++) {
            Pokemon *mon = Party_GetPokemonBySlotIndex(party, i);
            u16 *name = fn_8017C8FC(Pokemon_GetValue(mon, MON_DATA_SPECIES, NULL));
            if (name != NULL) {
                Pokemon_SetValue(mon, MON_DATA_NICKNAME, name);
            }
        }
    }
}

// TODO Called by unit 8017B4B8 with its copy of each BattleMon.
void Unk8017C604::fn_8017C89C(s32 arg0, BattleMon *battleMon, s32 partySlot) {
    if (_00) {
        u16 name[16];
        Pokemon_GetValue(Party_GetPokemonBySlotIndex(_B4[arg0], partySlot), MON_DATA_NICKNAME, name);
        fn_803C9490(battleMon, name);
    }
}

// TODO Name
u16 *Unk8017C604::fn_8017C8FC(s32 species) {
    const u16 *text = fn_802502F4(fn_80391FC8(&lbl_8063CE34.speciesData, species));
    if (text != NULL) {
        fn_80176EB4(_92, text, ARRAY_LENGTH(_92));
        return _92;
    }
    return NULL;
}
