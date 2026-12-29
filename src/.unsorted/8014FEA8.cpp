#include ".unsorted/8014FEA8.hpp"

#include ".unsorted/800559D4.hpp"
#include ".unsorted/8011C974.hpp"
#include "ds/constants/moves.hpp"
#include "ds/constants/species.hpp"
#include "ds/move_table.hpp"
#include "ds/party.hpp"
#include "ds/pokemon.hpp"

#include "common.hpp"

static void fn_801510B8(Pokemon *mon, u32 field, BOOL arg2);

// The flag of each Pokemon of the team in the result of fn_801502A0.
/* 0x803FC3D0 */ static const u32 lbl_803FC3D0[MAX_PARTY_SIZE] = {
    0x04000000,
    0x08000000,
    0x10000000,
    0x20000000,
    0x40000000,
    0x80000000,
};
// The flag of each Pokemon of the team in the argument of fn_80150FA8.
/* 0x8041E210 */ static u32 lbl_8041E210[MAX_PARTY_SIZE] = {1, 2, 4, 8, 16, 32};
// The flag of each Pokemon of the team in a selection.
/* 0x80641480 */ static const u8 lbl_80641480[MAX_PARTY_SIZE] = {2, 4, 8, 16, 32, 64};
/* 0x804872A0 */ static Unk8011C974_575C_004 lbl_804872A0;
/* 0x8063D588 */ static Unk8011C974_575C_004 *lbl_8063D588 = &lbl_804872A0;

// TODO Checks a Pokemon. Returns 0 if it can be used, or flags that tell what is wrong with it.
u32 fn_8014FEA8(BoxPokemon *boxMon) {
    if (fn_80056BD4(boxMon)) {
        Unk8011C974 *rules = fn_8011C974();
        u32 result = 0;
        u32 move1 = BoxPokemon_GetValue(boxMon, MON_DATA_MOVE1, NULL);
        u32 move2 = BoxPokemon_GetValue(boxMon, MON_DATA_MOVE2, NULL);
        u32 move3 = BoxPokemon_GetValue(boxMon, MON_DATA_MOVE3, NULL);
        u32 move4 = BoxPokemon_GetValue(boxMon, MON_DATA_MOVE4, NULL);
        if (move1 > NUM_VALID_MOVES || move2 > NUM_VALID_MOVES || move3 > NUM_VALID_MOVES || move4 > NUM_VALID_MOVES) {
            result |= 0x22;
        }
        if (move1 == move2 && move1 != 0) {
            result |= 2;
        }
        if (move1 == move3 && move1 != 0) {
            result |= 2;
        }
        if (move1 == move4 && move1 != 0) {
            result |= 2;
        }
        if (move2 == move3 && move2 != 0) {
            result |= 2;
        }
        if (move2 == move4 && move2 != 0) {
            result |= 2;
        }
        if (move3 == move4 && move3 != 0) {
            result |= 2;
        }
        if (rules->_008a._0c_7 == 3) {
            if (rules->_008a._00 > BoxPokemon_GetValue(boxMon, MON_DATA_LEVEL, NULL)) {
                result |= 0xC;
            }
            if (rules->_008a._02 < BoxPokemon_GetValue(boxMon, MON_DATA_LEVEL, NULL)) {
                result |= 0x14;
            }
        }
        u32 effortValues = BoxPokemon_GetValue(boxMon, MON_DATA_HP_EV, NULL);
        effortValues += BoxPokemon_GetValue(boxMon, MON_DATA_ATK_EV, NULL);
        effortValues += BoxPokemon_GetValue(boxMon, MON_DATA_DEF_EV, NULL);
        effortValues += BoxPokemon_GetValue(boxMon, MON_DATA_SPEED_EV, NULL);
        effortValues += BoxPokemon_GetValue(boxMon, MON_DATA_SPATK_EV, NULL);
        effortValues += BoxPokemon_GetValue(boxMon, MON_DATA_SPDEF_EV, NULL);
        if (effortValues > MAX_EVS_ALL_STATS) {
            result |= 2;
        }
        u32 gender = BoxPokemon_GetGender(boxMon);
        BoxPokemon_SetValue(boxMon, MON_DATA_GENDER, &gender);
        if (BoxPokemon_GetValue(boxMon, MON_DATA_SANITY_IS_EGG, NULL)) {
            result |= 0x40;
            if (BoxPokemon_GetValue(boxMon, MON_DATA_CHECKSUM_FAILED, NULL)) {
                result |= 0x80000002;
            }
        }
        if (BoxPokemon_GetValue(boxMon, MON_DATA_POKEBALL, NULL) > 16 ||
            BoxPokemon_GetValue(boxMon, MON_DATA_POKEBALL, NULL) == 0) {
            result |= 2;
        }
        switch (BoxPokemon_GetValue(boxMon, MON_DATA_SPECIES, NULL)) {
            case SPECIES_BURMY:
            case SPECIES_WORMADAM:
                if (BoxPokemon_GetValue(boxMon, MON_DATA_FORM, NULL) > 2) {
                    result |= 2;
                }
                break;
            case SPECIES_MOTHIM:
                if (BoxPokemon_GetValue(boxMon, MON_DATA_FORM, NULL) > 2) {
                    result |= 2;
                } else {
                    u32 form = 0;
                    BoxPokemon_SetValue(boxMon, MON_DATA_FORM, &form);
                }
                break;
            case SPECIES_UNOWN:
                if (BoxPokemon_GetValue(boxMon, MON_DATA_FORM, NULL) > 27) {
                    result |= 2;
                }
                break;
            case SPECIES_DEOXYS:
                if (BoxPokemon_GetValue(boxMon, MON_DATA_FORM, NULL) > 3) {
                    result |= 2;
                }
                break;
            case SPECIES_SHELLOS:
            case SPECIES_GASTRODON:
                if (BoxPokemon_GetValue(boxMon, MON_DATA_FORM, NULL) > 1) {
                    result |= 2;
                }
                break;
            case SPECIES_ARCEUS:
                if (BoxPokemon_GetValue(boxMon, MON_DATA_FORM, NULL) > 17) {
                    result |= 2;
                }
                break;
            default:
                if (BoxPokemon_GetValue(boxMon, MON_DATA_FORM, NULL) != 0) {
                    result |= 2;
                }
                break;
        }
        return result;
    }
    return 1;
}

// TODO Checks a team, or one slot of it, against the rules and the Pokemon selected so far.
u32 fn_801502A0(Unk80058EA0 *team, u32 selection, u32 slot) {
    u32 result = 0;
    BoxPokemon *mons[MAX_PARTY_SIZE];
    u16 species[MAX_PARTY_SIZE];
    u16 items[MAX_PARTY_SIZE];
    Unk8011C974 *rules = fn_8011C974();
    u32 numUsable = 0;
    u16 totalLevel = 0;
    for (u8 i = 0; i < MAX_PARTY_SIZE; i++) {
        mons[i] = team->_1fc[i].boxMon();
        u32 error;
        if (team->_1fc[i]._8a_7) {
            error = fn_8014FEA8(mons[i]);
        } else {
            error = 1;
        }
        if (error) {
            result |= lbl_803FC3D0[i];
            if (slot == i) {
                result |= 0x10;
            }
        } else {
            numUsable++;
        }
        species[i] = 0;
        items[i] = 0;
        if (selection & lbl_80641480[i]) {
            species[i] = BoxPokemon_GetValue(mons[i], MON_DATA_SPECIES, NULL);
            items[i] = BoxPokemon_GetValue(mons[i], MON_DATA_HELD_ITEM, NULL);
            totalLevel += BoxPokemon_GetValue(mons[i], MON_DATA_LEVEL, NULL);
        }
    }

    if (selection & 1) {
        u32 tooFew = 0;
        if (numUsable == 0) {
            tooFew |= 1;
        }
        switch (rules->_008a._06) {
            case 0:
                if (rules->_0008 == 1) {
                    if (numUsable < 2) {
                        tooFew |= 1;
                    }
                } else {
                    if (numUsable < 1) {
                        tooFew |= 1;
                    }
                }
                break;
            case 7:
                if (rules->_0008 == 1) {
                    if (numUsable < 4) {
                        tooFew |= 1;
                    }
                } else {
                    if (numUsable < 3) {
                        tooFew |= 1;
                    }
                }
                break;
            default:
                if (numUsable < rules->_008a._06) {
                    tooFew |= 1;
                }
                break;
        }
        return tooFew;
    }

    u8 index;
    u32 error = 0;
    if (!rules->_008a._0c_0) {
        for (index = 0; index < MAX_PARTY_SIZE; index++) {
            if (slot != 0xFF && slot != index) {
                continue;
            }
            if (fn_80056BD4(mons[index]) && !(selection & lbl_80641480[index])) {
                u16 monSpecies = BoxPokemon_GetValue(mons[index], MON_DATA_SPECIES, NULL);
                for (u8 j = 0; j < MAX_PARTY_SIZE; j++) {
                    if (monSpecies == species[j]) {
                        error |= lbl_803FC3D0[index];
                        if (slot != 0xFF) {
                            error |= 2;
                        }
                        if (selection & 0x800) {
                            return 2;
                        }
                    }
                }
            }
        }
        result |= error;
    }

    error = 0;
    if (!rules->_008a._0c_1) {
        for (u8 i = 0; i < MAX_PARTY_SIZE; i++) {
            if (slot != 0xFF && slot != i) {
                continue;
            }
            if (fn_80056BD4(mons[i]) && !(selection & lbl_80641480[i])) {
                u16 item = BoxPokemon_GetValue(mons[i], MON_DATA_HELD_ITEM, NULL);
                if (item != 0) {
                    for (u8 j = 0; j < MAX_PARTY_SIZE; j++) {
                        if (item == items[j]) {
                            error |= lbl_803FC3D0[i];
                            if (slot != 0xFF) {
                                error |= 4;
                            }
                            if (selection & 0x1000) {
                                return 4;
                            }
                        }
                    }
                }
            }
        }
        result |= error;
    }

    error = 0;
    if (rules->_008a._0c_7 == 3) {
        for (u8 i = 0; i < MAX_PARTY_SIZE; i++) {
            if (slot != 0xFF && slot != i) {
                continue;
            }
            if (fn_80056BD4(mons[i]) && !(selection & lbl_80641480[i])) {
                if (rules->_008a._04 < totalLevel + BoxPokemon_GetValue(mons[i], MON_DATA_LEVEL, NULL)) {
                    error |= lbl_803FC3D0[i];
                    if (slot != 0xFF) {
                        error |= 8;
                    }
                    if (selection & 0x400) {
                        return 8;
                    }
                }
            }
        }
        result |= error;
    }

    u32 numSelected = 0;
    u32 notSelected = 0;
    for (u8 i = 0; i < MAX_PARTY_SIZE; i++) {
        if (selection & lbl_80641480[i]) {
            numSelected++;
        }
        if (!(selection & lbl_80641480[i])) {
            notSelected |= lbl_803FC3D0[i];
        }
    }
    if ((selection & 0x8000) && numSelected != 0) {
        result |= 0x400;
        result |= notSelected;
        return result;
    }
    switch (rules->_008a._06) {
        case 0:
            if (rules->_0008 == 1) {
                if (numSelected > 1) {
                    result |= 0x400;
                }
            } else {
                if (numSelected != 0) {
                    result |= 0x400;
                }
            }
            break;
        case 7:
            if (rules->_0008 == 1) {
                if (numSelected == 4) {
                    result |= 0x400;
                    result |= notSelected;
                }
            } else {
                if (numSelected == 3) {
                    result |= 0x400;
                    result |= notSelected;
                }
            }
            break;
        default:
            if (rules->_008a._06 == 1) {
                rules->_0008 = 2;
            }
            if (numSelected == rules->_008a._06) {
                result |= 0x400;
                result |= notSelected;
            }
            break;
    }
    return result;
}

// TODO Name: called by fn_8016E72C.
void fn_80150910(Party *party) {
    for (s32 i = 0; i < MAX_PARTY_SIZE; i++) {
        Pokemon *mon = Party_GetPokemonBySlotIndex(party, i);
        if (fn_80056C4C(mon)) {
            fn_80150D24(mon);
        }
    }
}

// TODO Stores the HP, PP, status and item of a Pokemon in its copy in _575c, which is added if there is none.
void fn_8015097C(Pokemon *mon) {
    Unk8011C974 *rules = fn_8011C974();
    u32 species = Pokemon_GetValue(mon, MON_DATA_SPECIES, NULL);
    u32 personality = Pokemon_GetValue(mon, MON_DATA_PERSONALITY, NULL);
    u32 attack = Pokemon_GetValue(mon, MON_DATA_ATK, NULL);
    u32 defense = Pokemon_GetValue(mon, MON_DATA_DEF, NULL);
    u32 speed = Pokemon_GetValue(mon, MON_DATA_SPEED, NULL);
    u32 spAttack = Pokemon_GetValue(mon, MON_DATA_SP_ATK, NULL);
    u32 spDefense = Pokemon_GetValue(mon, MON_DATA_SP_DEF, NULL);
    for (u32 i = 0; i < MAX_PARTY_SIZE; i++) {
        Pokemon *copy = rules->_575c[0]._004[i].mon();
        if (species == Pokemon_GetValue(copy, MON_DATA_SPECIES, NULL) &&
            personality == Pokemon_GetValue(copy, MON_DATA_PERSONALITY, NULL) &&
            attack == Pokemon_GetValue(copy, MON_DATA_ATK, NULL) &&
            defense == Pokemon_GetValue(copy, MON_DATA_DEF, NULL) &&
            speed == Pokemon_GetValue(copy, MON_DATA_SPEED, NULL) &&
            spAttack == Pokemon_GetValue(copy, MON_DATA_SP_ATK, NULL) &&
            spDefense == Pokemon_GetValue(copy, MON_DATA_SP_DEF, NULL)) {
            u32 hp = Pokemon_GetValue(mon, MON_DATA_HP, NULL);
            u32 pp1 = Pokemon_GetValue(mon, MON_DATA_MOVE1_PP, NULL);
            u32 pp2 = Pokemon_GetValue(mon, MON_DATA_MOVE2_PP, NULL);
            u32 pp3 = Pokemon_GetValue(mon, MON_DATA_MOVE3_PP, NULL);
            u32 pp4 = Pokemon_GetValue(mon, MON_DATA_MOVE4_PP, NULL);
            u32 status = Pokemon_GetValue(mon, MON_DATA_STATUS, NULL);
            u32 item = Pokemon_GetValue(mon, MON_DATA_HELD_ITEM, NULL);
            if (Pokemon_GetValue(copy, MON_DATA_MOVE1, NULL) == MOVE_SKETCH &&
                Pokemon_GetValue(mon, MON_DATA_MOVE1, NULL) != MOVE_SKETCH) {
                pp1 = 0;
            }
            if (Pokemon_GetValue(copy, MON_DATA_MOVE2, NULL) == MOVE_SKETCH &&
                Pokemon_GetValue(mon, MON_DATA_MOVE2, NULL) != MOVE_SKETCH) {
                pp2 = 0;
            }
            if (Pokemon_GetValue(copy, MON_DATA_MOVE3, NULL) == MOVE_SKETCH &&
                Pokemon_GetValue(mon, MON_DATA_MOVE3, NULL) != MOVE_SKETCH) {
                pp3 = 0;
            }
            if (Pokemon_GetValue(copy, MON_DATA_MOVE4, NULL) == MOVE_SKETCH &&
                Pokemon_GetValue(mon, MON_DATA_MOVE4, NULL) != MOVE_SKETCH) {
                pp4 = 0;
            }
            Pokemon_SetValue(copy, MON_DATA_HP, &hp);
            Pokemon_SetValue(copy, MON_DATA_MOVE1_PP, &pp1);
            Pokemon_SetValue(copy, MON_DATA_MOVE2_PP, &pp2);
            Pokemon_SetValue(copy, MON_DATA_MOVE3_PP, &pp3);
            Pokemon_SetValue(copy, MON_DATA_MOVE4_PP, &pp4);
            Pokemon_SetValue(copy, MON_DATA_STATUS, &status);
            Pokemon_SetValue(copy, MON_DATA_HELD_ITEM, &item);
            return;
        }
    }
    for (u32 i = 0; i < MAX_PARTY_SIZE; i++) {
        Pokemon *copy = rules->_575c[0]._004[i].mon();
        if (!fn_80056C4C(copy)) {
            Pokemon_FromBoxPokemon(Pokemon_GetBoxPokemon(mon), copy);
            fn_8015097C(mon);
            return;
        }
    }
}

// TODO Sets the HP, PP, status and item of a Pokemon from its copy in _575c.
void fn_80150D24(Pokemon *mon) {
    Unk8011C974 *rules = fn_8011C974();
    u32 species = Pokemon_GetValue(mon, MON_DATA_SPECIES, NULL);
    u32 personality = Pokemon_GetValue(mon, MON_DATA_PERSONALITY, NULL);
    u32 attack = Pokemon_GetValue(mon, MON_DATA_ATK, NULL);
    u32 defense = Pokemon_GetValue(mon, MON_DATA_DEF, NULL);
    u32 speed = Pokemon_GetValue(mon, MON_DATA_SPEED, NULL);
    u32 spAttack = Pokemon_GetValue(mon, MON_DATA_SP_ATK, NULL);
    u32 spDefense = Pokemon_GetValue(mon, MON_DATA_SP_DEF, NULL);
    for (u32 i = 0; i < MAX_PARTY_SIZE; i++) {
        Pokemon *copy = rules->_575c[0]._004[i].mon();
        if (species == Pokemon_GetValue(copy, MON_DATA_SPECIES, NULL) &&
            personality == Pokemon_GetValue(copy, MON_DATA_PERSONALITY, NULL) &&
            attack == Pokemon_GetValue(copy, MON_DATA_ATK, NULL) &&
            defense == Pokemon_GetValue(copy, MON_DATA_DEF, NULL) &&
            speed == Pokemon_GetValue(copy, MON_DATA_SPEED, NULL) &&
            spAttack == Pokemon_GetValue(copy, MON_DATA_SP_ATK, NULL) &&
            spDefense == Pokemon_GetValue(copy, MON_DATA_SP_DEF, NULL)) {
            u32 hp = Pokemon_GetValue(copy, MON_DATA_HP, NULL);
            u32 pp1 = Pokemon_GetValue(copy, MON_DATA_MOVE1_PP, NULL);
            u32 pp2 = Pokemon_GetValue(copy, MON_DATA_MOVE2_PP, NULL);
            u32 pp3 = Pokemon_GetValue(copy, MON_DATA_MOVE3_PP, NULL);
            u32 pp4 = Pokemon_GetValue(copy, MON_DATA_MOVE4_PP, NULL);
            u32 status = Pokemon_GetValue(copy, MON_DATA_STATUS, NULL);
            u32 item = Pokemon_GetValue(copy, MON_DATA_HELD_ITEM, NULL);
            Pokemon_SetValue(mon, MON_DATA_HP, &hp);
            Pokemon_SetValue(mon, MON_DATA_MOVE1_PP, &pp1);
            Pokemon_SetValue(mon, MON_DATA_MOVE2_PP, &pp2);
            Pokemon_SetValue(mon, MON_DATA_MOVE3_PP, &pp3);
            Pokemon_SetValue(mon, MON_DATA_MOVE4_PP, &pp4);
            Pokemon_SetValue(mon, MON_DATA_STATUS, &status);
            Pokemon_SetValue(mon, MON_DATA_HELD_ITEM, &item);
            return;
        }
    }
}

// TODO Updates the copies in _575c and _61b4 of the Pokemon of a team. The flags select the Pokemon and the fields.
void fn_80150FA8(u32 flags, BOOL arg1) {
    Unk8011C974 *rules = fn_8011C974();
    BoxPokemon *boxMon;
    for (u32 i = 0; i < MAX_PARTY_SIZE; i++) {
        if (arg1) {
            boxMon = rules->_4984[0]._1fc[i].boxMon();
        } else {
            boxMon = rules->_1ffc[0]._1fc[i].boxMon();
        }
        if (!fn_80056BD4(boxMon)) {
            continue;
        }
        Pokemon_FromBoxPokemon(boxMon, lbl_8063D588->mon());
        if (flags & lbl_8041E210[i]) {
            if (flags & 0x100) {
                fn_801510B8(lbl_8063D588->mon(), 0x100, arg1);
            }
            if (flags & 0x200) {
                fn_801510B8(lbl_8063D588->mon(), 0x200, arg1);
            }
            if (flags & 0x400) {
                fn_801510B8(lbl_8063D588->mon(), 0x400, arg1);
            }
            if (flags & 0x800) {
                fn_801510B8(lbl_8063D588->mon(), 0x800, arg1);
            }
        }
    }
}

// TODO Sets the HP, the PP, the status or the item of the copy of a Pokemon in _575c and _61b4.
static void fn_801510B8(Pokemon *mon, u32 field, BOOL arg2) {
    Unk8011C974 *rules = fn_8011C974();
    u32 species = Pokemon_GetValue(mon, MON_DATA_SPECIES, NULL);
    u32 personality = Pokemon_GetValue(mon, MON_DATA_PERSONALITY, NULL);
    u32 attack = Pokemon_GetValue(mon, MON_DATA_ATK, NULL);
    u32 defense = Pokemon_GetValue(mon, MON_DATA_DEF, NULL);
    u32 speed = Pokemon_GetValue(mon, MON_DATA_SPEED, NULL);
    u32 spAttack = Pokemon_GetValue(mon, MON_DATA_SP_ATK, NULL);
    u32 spDefense = Pokemon_GetValue(mon, MON_DATA_SP_DEF, NULL);
    u32 otID = Pokemon_GetValue(mon, MON_DATA_OT_ID, NULL);
    Pokemon *copy;
    for (u32 i = 0; i < MAX_PARTY_SIZE; i++) {
        if (arg2) {
            copy = rules->_61b4[0]._004[i].mon();
        } else {
            copy = rules->_575c[0]._004[i].mon();
        }
        if (species == Pokemon_GetValue(copy, MON_DATA_SPECIES, NULL) &&
            personality == Pokemon_GetValue(copy, MON_DATA_PERSONALITY, NULL) &&
            attack == Pokemon_GetValue(copy, MON_DATA_ATK, NULL) &&
            defense == Pokemon_GetValue(copy, MON_DATA_DEF, NULL) &&
            speed == Pokemon_GetValue(copy, MON_DATA_SPEED, NULL) &&
            spAttack == Pokemon_GetValue(copy, MON_DATA_SP_ATK, NULL) &&
            spDefense == Pokemon_GetValue(copy, MON_DATA_SP_DEF, NULL) &&
            otID == Pokemon_GetValue(copy, MON_DATA_OT_ID, NULL)) {
            u32 hp = Pokemon_GetValue(copy, MON_DATA_HP, NULL);
            u32 pp1 = Pokemon_GetValue(copy, MON_DATA_MOVE1_PP, NULL);
            u32 pp2 = Pokemon_GetValue(copy, MON_DATA_MOVE2_PP, NULL);
            u32 pp3 = Pokemon_GetValue(copy, MON_DATA_MOVE3_PP, NULL);
            u32 pp4 = Pokemon_GetValue(copy, MON_DATA_MOVE4_PP, NULL);
            u32 status = Pokemon_GetValue(copy, MON_DATA_STATUS, NULL);
            u32 item = Pokemon_GetValue(copy, MON_DATA_HELD_ITEM, NULL);
            switch (field) {
                case 0x100: hp = Pokemon_GetValue(mon, MON_DATA_HP, NULL); break;
                case 0x200:
                    pp1 = Pokemon_GetValue(mon, MON_DATA_MOVE1_PP, NULL);
                    pp2 = Pokemon_GetValue(mon, MON_DATA_MOVE2_PP, NULL);
                    pp3 = Pokemon_GetValue(mon, MON_DATA_MOVE3_PP, NULL);
                    pp4 = Pokemon_GetValue(mon, MON_DATA_MOVE4_PP, NULL);
                    break;
                case 0x400: status = Pokemon_GetValue(mon, MON_DATA_STATUS, NULL); break;
                case 0x800: item = Pokemon_GetValue(mon, MON_DATA_HELD_ITEM, NULL); break;
            }
            Pokemon_SetValue(copy, MON_DATA_HP, &hp);
            Pokemon_SetValue(copy, MON_DATA_MOVE1_PP, &pp1);
            Pokemon_SetValue(copy, MON_DATA_MOVE2_PP, &pp2);
            Pokemon_SetValue(copy, MON_DATA_MOVE3_PP, &pp3);
            Pokemon_SetValue(copy, MON_DATA_MOVE4_PP, &pp4);
            Pokemon_SetValue(copy, MON_DATA_STATUS, &status);
            Pokemon_SetValue(copy, MON_DATA_HELD_ITEM, &item);
            return;
        }
    }
}
