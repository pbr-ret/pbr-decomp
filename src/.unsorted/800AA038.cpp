#include ".unsorted/800AA038.hpp"

#include ".unsorted/800559D4.hpp"
#include ".unsorted/800F8AC4.hpp"
#include ".unsorted/80158E50.hpp"
#include ".unsorted/8015D390.hpp"
#include ".unsorted/80249D38.hpp"
#include ".unsorted/80250F18.hpp"
#include "decomp.h"
#include "ds/pokemon.hpp"
#include "gs/GSinput.hpp"
#include "gs/GSmath.hpp"

#include "common.hpp"

/* 0x8063EEA6 */ static u8 lbl_8063EEA6;
/* 0x8063EEA8 */ static s32 lbl_8063EEA8;
/* 0x8063EEAC */ static u32 lbl_8063EEAC; // species of the shown Pokemon
/* 0x8063EEB0 */ static s32 lbl_8063EEB0;
/* 0x8063EEB4 */ static u8 lbl_8063EEB4;

// TODO Name: starts scene 0xB54
void fn_800AA038() {
    lbl_8063EEB4 = 1;
    fn_800F8BF4(1);
    lbl_8063EEA6 = 1;
    lbl_8063EEA8 = 0;
    fn_800579FC(1);
}

// TODO Name: ends scene 0xB54
void fn_800AA080() {
    fn_800F92D8();
}

// TODO Name: updates scene 0xB54
void fn_800AA084() {
    if (lbl_8063EEA6) {
        switch (lbl_8063EEA8) {
            case 0: {
                Unk8015F6E0 *save = fn_8015F6E0();
                for (u32 i = 0; i < SPECIES_EGG; i++) {
                    u32 *seed = GSmath::getRandSeed();
                    *seed = *seed * 0x343FD + 0x269EC3;
                    BoxPokemon *boxMon = save->_005f8[(u16)i].boxMon();
                    BoxPokemon_InitWith(boxMon, (u16)i + 1, (s32)(*seed >> 16) % 100 + 1, 32, FALSE, 0, 0, 0);
                    BoxPokemon_SetDefaultMoves(boxMon);
                }
                lbl_8063EEAC = BoxPokemon_GetValue(save->_005f8[0].boxMon(), MON_DATA_SPECIES, NULL);
                lbl_8063EEB0 = fn_80253F6C(NULL, fn_800AA2E8, -1);
                fn_800F9404(save->_005f8[0].boxMon(), save->_005f8[0].boxMon(), 0, fn_800AA354, NULL);
                lbl_8063EEA8++;
                break;
            }
            case 1: {
                fn_800F95AC();
                GSinputDevice *device = GSinput::getDevice(0);
                u32 down = device->mButtonsDown;
                if (device->mButtons & 0x10000) {
                    if (device->mButtons & 0x40000) {
                        down |= 0x40000;
                    } else if (device->mButtons & 0x80000) {
                        down |= 0x80000;
                    }
                }
                if (down & 0x40000) {
                    lbl_80418508[lbl_8063EEAC]._c += 0.01f;
                }
                if (down & 0x80000) {
                    lbl_80418508[lbl_8063EEAC]._c -= 0.01f;
                }
                break;
            }
        }
    } else if (lbl_8063EEB4) {
        u32 down = 0;
        GSinputDevice *device = GSinput::getDevice(0);
        if (device != NULL) {
            down = device->mButtonsDown;
        }
        if ((down & WPAD_BUTTON_B) && fn_8015E610()) {
            fn_8015E634(3, 1);
            lbl_8063EEB4 = 0;
            lbl_8063EEB0 = fn_80253F6C(NULL, fn_800AA2E8, -1);
        }
    } else if (fn_8015E784()) {
        lbl_8063EEB4 = 1;
        fn_80253F8C(lbl_8063EEB0);
        lbl_8063EEB0 = -1;
    }
}

// TODO Name: shows the value that the buttons change
void fn_800AA2E8() {
    fn_8015CC78((u32)(100.0f * lbl_80418508[lbl_8063EEAC]._c), 5, 14, 1);
    fn_80250134(0x2D73, 400, 330, 0, 0, 0xFFFFFFFF);
}

// TODO Name: next or previous Pokemon of the storage, for the status screen
BoxPokemon *fn_800AA354(BoxPokemon *, u32 *index, BOOL previous) {
    BoxPokemon *boxMon;
    u32 slot = *index;
    Unk8015F6E0 *save = fn_8015F6E0();
    if (previous) {
        do {
            if (slot == 0) {
                slot = ARRAY_LENGTH(save->_005f8);
            }
            slot--;
            boxMon = save->_005f8[slot].boxMon();
        } while (BoxPokemon_GetValue(boxMon, MON_DATA_SPECIES, NULL) == SPECIES_NONE);
        *index = slot;
        lbl_8063EEAC = BoxPokemon_GetValue(boxMon, MON_DATA_SPECIES, NULL);
        return boxMon;
    }
    do {
        slot++;
        if (slot == ARRAY_LENGTH(save->_005f8)) {
            slot = 0;
        }
        boxMon = save->_005f8[slot].boxMon();
    } while (BoxPokemon_GetValue(boxMon, MON_DATA_SPECIES, NULL) == SPECIES_NONE);
    *index = slot;
    lbl_8063EEAC = BoxPokemon_GetValue(boxMon, MON_DATA_SPECIES, NULL);
    return boxMon;
}
