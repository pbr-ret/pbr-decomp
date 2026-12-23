#include ".unsorted/8011C974.hpp"

#include ".unsorted/8015D390.hpp"
#include ".unsorted/8038F1CC.hpp"
#include "ds/pokemon.hpp"
#include "gs/GSmem.hpp"

#include "common.hpp"

// TODO Name: called by most scenes
Unk8011C974 *fn_8011C974() {
    return &fn_8015F6E0()->_585ec;
}

// TODO Name: the callers pass 1, 2, 4 or 8 for the first or the second team of each side
void fn_8011C99C(s32 arg0, const Unk80058EA0 *team) {
    Unk8015F6E0 *save = fn_8015F6E0();
    switch (arg0) {
        case 1:
            save->_585ec._044c[0] = *team;
            save->_585ec._1ffc[0] = *team;
            save->_585ec._3bac[0] = *team;
            break;
        case 2:
            save->_585ec._1224[0] = *team;
            save->_585ec._2dd4[0] = *team;
            save->_585ec._4984[0] = *team;
            break;
        case 4:
            save->_585ec._044c[1] = *team;
            save->_585ec._1ffc[1] = *team;
            save->_585ec._3bac[1] = *team;
            break;
        case 8:
            save->_585ec._1224[1] = *team;
            save->_585ec._2dd4[1] = *team;
            save->_585ec._4984[1] = *team;
            break;
    }
}

// TODO Name: only called by 8007F8C4
void fn_8011DBC0(u8 arg0) {
    fn_8011C974()->_0014 = arg0;
}

// TODO Name: called by the scenes 0x834, 0xAF1 and 0xAF2 and mostly followed by fn_8011DDA8
void fn_8011DBF0(s32 arg0, s32 arg1, u8 arg2, u32 arg3, u8 arg4, u8 arg5) {
    Unk8011C974 *rules = fn_8011C974();
    rules->_0008 = arg0;
    rules->_000c = arg1;
    rules->_0014 = arg2;
    rules->_0010 = arg3;
    rules->_0019 = arg4;
    rules->_001b = arg5;
    rules->_0016 = 1;
    rules->_0018 = 1;
    rules->_001a = 0;
    for (u16 i = 0; i < ARRAY_LENGTH(rules->_001c); i++) {
        rules->_001c[i] = 0xFF;
    }
    for (u16 i = 0; i < ARRAY_LENGTH(rules->_0080); i++) {
        rules->_0080[i] = 0xFF;
    }
    rules->_0000_30_28 = 0;
    rules->_0000_27 = 0;
    rules->_0000_26_25 = 0;
    rules->_0000_24 = 0;
    rules->_0004_31_28 = 0;
    rules->_0004_27_24 = 0;
    rules->_0004_23 = 0;
    rules->_0004_22 = 0;
}

// TODO Name: 8011E1FC passes Unk8011C974::_0004_31_28, and the other scenes mostly 0. fn_8014F2F8 shows the names of
// the rules 3 to 5 with Unk8015F6E0::_660e2.
void fn_8011DDA8(u16 arg0) {
    Unk8011C974 *rules = fn_8011C974();
    u32 saved = 3;
    switch (arg0) {
        case 3: saved = 0; break;
        case 4: saved = 1; break;
        case 5: saved = 2; break;
    }
    if (saved == 3) {
        rules->_008a._00 = lbl_8063CE34._5c.fn_803978DC(arg0);
        rules->_008a._02 = lbl_8063CE34._5c.fn_80397910(arg0);
        rules->_008a._04 = lbl_8063CE34._5c.fn_80397944(arg0);
        rules->_008a._06 = lbl_8063CE34._5c.fn_80397978(arg0);
        rules->_008a._08 = lbl_8063CE34._5c.fn_803979AC(arg0);
        rules->_008a._0a = lbl_8063CE34._5c.fn_803979E0(arg0);
        rules->_008a._0c_0 = lbl_8063CE34._5c.fn_80397A14(arg0);
        rules->_008a._0c_1 = lbl_8063CE34._5c.fn_80397A4C(arg0);
        rules->_008a._0c_2 = lbl_8063CE34._5c.fn_80397A84(arg0);
        rules->_008a._0c_3 = lbl_8063CE34._5c.fn_80397ABC(arg0);
        rules->_008a._0c_4 = lbl_8063CE34._5c.fn_80397AF4(arg0);
        rules->_008a._0c_5 = lbl_8063CE34._5c.fn_80397B2C(arg0);
        rules->_008a._0c_6 = lbl_8063CE34._5c.fn_80397B64(arg0);
        rules->_008a._0c_7 = lbl_8063CE34._5c.fn_80397B9C(arg0);
    } else {
        Unk8015F6E0 *save = fn_8015F6E0();
        rules->_008a._00 = save->_660b8[saved]._00;
        rules->_008a._02 = save->_660b8[saved]._02;
        rules->_008a._04 = save->_660b8[saved]._04;
        rules->_008a._06 = save->_660b8[saved]._06;
        rules->_008a._08 = save->_660b8[saved]._08;
        rules->_008a._0a = save->_660b8[saved]._0a;
        rules->_008a._0c_0 = save->_660b8[saved]._0c_0;
        rules->_008a._0c_1 = save->_660b8[saved]._0c_1;
        rules->_008a._0c_2 = save->_660b8[saved]._0c_2;
        rules->_008a._0c_3 = save->_660b8[saved]._0c_3;
        rules->_008a._0c_4 = save->_660b8[saved]._0c_4;
        rules->_008a._0c_5 = save->_660b8[saved]._0c_5;
        rules->_008a._0c_6 = save->_660b8[saved]._0c_6;
        rules->_008a._0c_7 = save->_660b8[saved]._0c_7;
    }
}

// TODO Name: only called by the two functions below
void fn_8011DFFC(BoxPokemon *boxMon, s32 level) {
    if (BoxPokemon_GetValue(boxMon, MON_DATA_SPECIES, NULL) == 0) {
        return;
    }
    Pokemon *mon = (Pokemon *)GSmem::alloc(Pokemon_StructSize());
    Pokemon_FromBoxPokemon(boxMon, mon);
    u32 experience = Pokemon_GetSpeciesBaseExpAt(Pokemon_GetValue(mon, MON_DATA_SPECIES, NULL), level);
    Pokemon_SetValue(mon, MON_DATA_EXPERIENCE, &experience);
    Pokemon_CalcLevelAndStats(mon);
    BoxPokemon_Copy(&mon->box, boxMon);
    GSmem::free(mon);
}

// TODO Name: fn_8009A5A8 passes 30 or 50 for the rule 1 or 2 of Unk8011C974::_009a
void fn_8011E0AC(int level) {
    Unk8011C974 *rules = fn_8011C974();
    for (s32 i = 0; i < 4; i++) {
        Unk80058EA0 *team;
        if (i & 2) {
            team = &rules->_1ffc[i & 1];
        } else {
            team = &rules->_2dd4[i & 1];
        }
        for (s32 j = 0; j < MAX_PARTY_SIZE; j++) {
            if (team->_1fc[j]._8a_7) {
                fn_8011DFFC(team->_1fc[j].boxMon(), level);
            }
        }
    }
}

// TODO Name: fn_8009A5A8 passes 5 for the rule 4 of Unk8011C974::_009a
void fn_8011E158(int level) {
    Unk8011C974 *rules = fn_8011C974();
    for (s32 i = 0; i < 2; i++) {
        Unk80058EA0 *team = &rules->_2dd4[i];
        for (s32 j = 0; j < MAX_PARTY_SIZE; j++) {
            if (team->_1fc[j]._8a_7) {
                fn_8011DFFC(team->_1fc[j].boxMon(), level);
            }
        }
    }
}
