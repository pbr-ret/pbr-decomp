#include ".unsorted/8005CEAC.hpp"

#include ".unsorted/800559D4.hpp"
#include ".unsorted/800598F8.hpp"
#include ".unsorted/8005A588.hpp"
#include ".unsorted/8005B4A4.hpp"
#include ".unsorted/8006A878.hpp"
#include ".unsorted/8006E554.hpp"
#include ".unsorted/800F8AC4.hpp"
#include ".unsorted/8011C954.hpp"
#include ".unsorted/8011C974.hpp"
#include ".unsorted/80158E50.hpp"
#include ".unsorted/8015D390.hpp"
#include ".unsorted/80162784.hpp"
#include ".unsorted/80164FA0.hpp"
#include ".unsorted/80226364.hpp"
#include ".unsorted/80249D38.hpp"
#include ".unsorted/80250F18.hpp"
#include ".unsorted/8038F1CC.hpp"
#include "ds/battle/battle_lib.hpp"
#include "ds/battle/battle_main.hpp"
#include "ds/battle/battle_system.hpp"
#include "ds/pokemon.hpp"
#include "gs/GScache.hpp"
#include "gs/GSfsys.hpp"
#include "gs/GSrender.hpp"

#include "common.hpp"

// Archives of the textures of the player labels and badges, for each language.
/* 0x803FB938 */ static const u32 lbl_803FB938[5] = {1240, 1242, 1244, 1241, 1243};

/* 0x8040B768 */ s16 lbl_8040B768[32] = {
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
};
// The value of lbl_8063EBDE for each value of lbl_8063EBD0: in fn_8005F9BC, then in fn_800600B4.
/* 0x8040B7A8 */ static u16 lbl_8040B7A8[5] = {0, 0, 1, 2, 3};
/* 0x8040B7B2 */ static u16 lbl_8040B7B2[10] = {0, 1, 2, 4, 8, 14, 11, 10, 15, 5};

/* 0x80478388 */ void *lbl_80478388[32];
/* 0x80478408 */ Unk80478408 lbl_80478408;
/* 0x804784C4 */ Unk80062A7C lbl_804784C4[24];
/* 0x80479964 */ Pokemon *lbl_80479964[6];
/* 0x8047997C */ u16 lbl_8047997C[34];

/* 0x8063D4B8 */ static u8 lbl_8063D4B8 = 1;
/* 0x8063D4BC */ static s32 lbl_8063D4BC = -1;
/* 0x8063D4C0 */ static s32 lbl_8063D4C0 = -1;
/* 0x8063D4C4 */ static s32 lbl_8063D4C4 = -1;
/* 0x8063D4C8 */ static s32 lbl_8063D4C8 = -1;
/* 0x8063D4CC */ static s32 lbl_8063D4CC = -1;

/* 0x8063EBD0 */ static u32 lbl_8063EBD0;
/* 0x8063EBD4 */ static u16 lbl_8063EBD4;
/* 0x8063EBD6 */ static u16 lbl_8063EBD6;
/* 0x8063EBD8 */ static u8 lbl_8063EBD8;
/* 0x8063EBD9 */ static u8 lbl_8063EBD9[2];
/* 0x8063EBDC */ static u16 lbl_8063EBDC;
/* 0x8063EBDE */ static u16 lbl_8063EBDE;
/* 0x8063EBE0 */ static u16 lbl_8063EBE0;
/* 0x8063EBE2 */ static u8 lbl_8063EBE2;
/* 0x8063EBE8 */ static f64 lbl_8063EBE8;
/* 0x8063EBF0 */ static f64 lbl_8063EBF0;
/* 0x8063EBF8 */ static bool lbl_8063EBF8;
/* 0x8063EC00 */ static f64 lbl_8063EC00;
/* 0x8063EC08 */ static f64 lbl_8063EC08;
/* 0x8063EC10 */ static bool lbl_8063EC10;
/* 0x8063EC18 */ static f64 lbl_8063EC18;
/* 0x8063EC20 */ static f64 lbl_8063EC20;
/* 0x8063EC28 */ static bool lbl_8063EC28;
/* 0x8063EC30 */ static f64 lbl_8063EC30;
/* 0x8063EC38 */ static u32 lbl_8063EC38;
/* 0x8063EC3C */ static u32 lbl_8063EC3C;
/* 0x8063EC40 */ static u32 lbl_8063EC40;
/* 0x8063EC44 */ static u32 lbl_8063EC44;
/* 0x8063EC48 */ static u32 lbl_8063EC48;
/* 0x8063EC4C */ static u32 lbl_8063EC4C;
/* 0x8063EC50 */ static u32 lbl_8063EC50;
/* 0x8063EC54 */ static u32 lbl_8063EC54;
/* 0x8063EC58 */ static u32 lbl_8063EC58;
/* 0x8063EC5C */ static u32 lbl_8063EC5C;

// TODO Probably an inline destructor of 8005B4A4: only the static initializer of that unit uses it, and the game has it
// right after that initializer.
Unk80478178::~Unk80478178() {}

// TODO Name: loads the archive 1015 and clears the fields of lbl_80478408 from 0x64 to 0xA2.
void fn_8005CEEC() {
    fn_8005983C(0);
    GSfsys::loadFsys(1015);
    fn_8006E554();
    for (int i = 0; i < 0x20; i++) {
        lbl_80478408._064[i] = 0;
    }
    fn_80250ECC(0.6f);
}

// TODO Name: makes the interface of a battle: archives, layouts and callbacks. fn_8005D640 undoes it.
void fn_8005CF4C() {
    fn_8005841C();
    lbl_8063EBE2 = 22;
    for (u32 i = 0; i < 4; i++) {
        for (u32 j = 0; j < 6; j++) {
            switch (i) {
                case 0: lbl_80478408._004[0][j] = reinterpret_cast<Pokemon *>(&lbl_804784C4[j]); break;
                case 1: lbl_80478408._004[2][j] = reinterpret_cast<Pokemon *>(&lbl_804784C4[j + 6]); break;
                case 2: lbl_80478408._004[1][j] = reinterpret_cast<Pokemon *>(&lbl_804784C4[j + 12]); break;
                case 3: lbl_80478408._004[3][j] = reinterpret_cast<Pokemon *>(&lbl_804784C4[j + 18]); break;
            }
        }
    }
    lbl_8063EBD9[0] = lbl_8063EBD9[1] = 0;
    lbl_80478408._0B2_3 = 0;
    GSfsys::loadFsys(lbl_803FB938[fn_80058BA4()]);
    GSfsys::loadFsys(1002);
    GSfsys::loadFsys(1014);
    GSfsys::loadFsys(1023);
    Unk8015F690 *unk = fn_8015F690();
    lbl_80478408._0B4 = fn_8011C974();
    lbl_80478408._0A4 = unk->_4c;
    fn_8006E728();
    lbl_80478408._0B2_2 = 1;
    lbl_80478388[0] = fn_80055D98(1014, 0x05F91A00);
    lbl_80478388[1] = fn_80055D98(1014, 0x05FA1A00);
    lbl_80478388[2] = fn_80055D98(1014, 0x05FB1A00);
    lbl_80478388[3] = fn_80055D98(14, 0x044B1A00);
    lbl_80478388[4] = fn_80055D98(1014, 0x05FC1A00);
    lbl_80478388[5] = fn_80055D98(14, 0x044C1A00);
    lbl_80478388[6] = fn_80055D98(1014, 0x1BAE1A00);
    lbl_80478388[10] = fn_80055D98(14, 0x04501A00);
    lbl_8040B768[0] = fn_80253C38(lbl_80478388[0], NULL, fn_8006A878, fn_8006BE3C, -1, 0, TRUE, 0);
    lbl_8040B768[1] = fn_80253C38(lbl_80478388[1], NULL, fn_8006AAB4, fn_8006BF58, -1, 0, TRUE, 0);
    lbl_8040B768[2] = fn_80253C38(lbl_80478388[2], NULL, fn_8006B5F0, fn_8006C128, -1, 0, TRUE, 0);
    lbl_8040B768[3] = fn_80253C38(lbl_80478388[3], fn_8006BC5C, fn_8006BCBC, NULL, -1, 0, TRUE, 0);
    lbl_8040B768[4] = fn_80253C38(lbl_80478388[4], NULL, fn_8006C3F0, fn_8006CE28, -1, 0, TRUE, 0);
    lbl_8040B768[5] = fn_80253C38(lbl_80478388[5], NULL, fn_8006E234, fn_8006E2A0, -1, 0, TRUE, 0);
    lbl_8040B768[6] = fn_80253C38(lbl_80478388[6], fn_8006318C, fn_800631B0, fn_80063510, -1, 0, TRUE, 0);
    lbl_8040B768[10] = fn_80253C38(lbl_80478388[10], fn_8006E340, fn_8006E350, fn_8006E494, -1, 0, TRUE, 0);
    lbl_80478388[16] = fn_80055D98(1014, 0x1CC71A00);
    lbl_80478388[17] = fn_80055D98(1014, 0x1CC81A00);
    lbl_80478388[18] = fn_80055D98(1014, 0x1CC91A00);
    lbl_80478388[19] = fn_80055D98(1014, 0x1CCA1A00);
    lbl_80478388[20] = fn_80055D98(1014, 0x1CCB1A00);
    lbl_80478388[21] = fn_80055D98(1014, 0x1CCC1A00);
    lbl_8040B768[16] = fn_80253C38(lbl_80478388[16], fn_80063514, fn_800635A8, fn_80063B20, -1, 0, TRUE, 0);
    lbl_8040B768[17] = fn_80253C38(lbl_80478388[17], fn_80064558, fn_8006455C, fn_80064900, -1, 0, TRUE, 0);
    lbl_8040B768[18] = fn_80253C38(lbl_80478388[18], fn_800649CC, fn_80064A1C, fn_800654FC, -1, 0, TRUE, 0);
    lbl_8040B768[19] = fn_80253C38(lbl_80478388[19], fn_80066B40, fn_80066B6C, fn_80066DBC, -1, 0, TRUE, 0);
    lbl_8040B768[20] = fn_80253C38(lbl_80478388[20], fn_800675A0, fn_800675CC, fn_80067B50, -1, 0, TRUE, 0);
    lbl_8040B768[21] = fn_80253C38(lbl_80478388[21], fn_80067FD8, fn_8006806C, fn_80068338, -1, 0, TRUE, 0);
    lbl_80478388[26] = fn_80055D98(1014, 0x21C01A00);
    lbl_80478388[27] = fn_80055D98(1014, 0x21C11A00);
    lbl_8040B768[26] = fn_80253C38(lbl_80478388[26], NULL, fn_80068F34, fn_80068FEC, -1, 1, TRUE, 0);
    lbl_8040B768[27] = fn_80253C38(lbl_80478388[27], fn_80069130, fn_80069230, fn_800692D8, -1, 1, TRUE, 0);
    lbl_80478388[28] = fn_80055D98(1014, 0x27541A00);
    lbl_8040B768[28] = fn_80253C38(lbl_80478388[28], fn_80069510, fn_80069600, fn_80069668, -1, 0, TRUE, 0);
    lbl_8063D4BC = fn_80253F6C(NULL, NULL, -1);
    lbl_8063D4C0 = fn_80253F6C(NULL, NULL, -1);
    lbl_8063D4C4 = fn_80253F6C(NULL, NULL, -1);
    lbl_8063D4C8 = fn_80253F6C(NULL, NULL, -1);
    lbl_8063D4CC = fn_80253F6C(NULL, NULL, -1);
    fn_800F8BF4(0);
    GSfsys::fn_80249890(1023);
    GScache::freeFsysCacheEntries(1023);
    GSfsys::fn_80249890(1014);
    GScache::freeFsysCacheEntries(1014);
    lbl_80478408._0B0[0] = 3;
    lbl_80478408._0B0[1] = 3;
    lbl_80478408._0B2_0 = 0;
    lbl_80478408._0B2_1 = 0;
    lbl_8063EBE8 = lbl_8063EBF0 = lbl_8063EC00 = lbl_8063EC08 = lbl_8063EC18 = lbl_8063EC20 = 0.0;
    lbl_8063EBF8 = lbl_8063EC10 = lbl_8063EC28 = true;
}

// TODO Name: frees what fn_8005CF4C makes.
void fn_8005D640() {
    fn_8015D340(0);
    if (lbl_8040B768[0] == -1) {
        return;
    }
    fn_8006F13C();
    fn_8006F308();
    for (u16 i = 0; i < 0x20; i++) {
        if (lbl_80478388[i] != NULL) {
            fn_80253CCC(lbl_8040B768[i]);
            fn_80055E30(lbl_80478388[i]);
            lbl_8040B768[i] = -1;
            lbl_80478388[i] = NULL;
        }
    }
    lbl_8063EBD4 = 0;
    lbl_8063EBD6 = 0;
    fn_80253F8C(lbl_8063D4BC);
    lbl_8063D4BC = -1;
    fn_80253F8C(lbl_8063D4C0);
    lbl_8063D4C0 = -1;
    fn_80253F8C(lbl_8063D4C4);
    lbl_8063D4C4 = -1;
    fn_80253F8C(lbl_8063D4C8);
    lbl_8063D4C8 = -1;
    fn_80253F8C(lbl_8063D4CC);
    lbl_8063D4CC = -1;
    fn_8006EE10();
    GSfsys::fn_80249890(1002);
    GScache::freeFsysCacheEntries(1002);
    GSfsys::fn_80249890(lbl_803FB938[fn_80058BA4()]);
    GScache::freeFsysCacheEntries(lbl_803FB938[fn_80058BA4()]);
    fn_800F92D8();
    GSfsys::fn_80249890(1015);
    GScache::freeFsysCacheEntries(1015);
    fn_80059884(0);
    lbl_8063EBE2 = 22;
    fn_80250ED4();
}

// TODO Name: asks the player arg0 for the choice arg1. 9 shows the message arg2 for the Pokemon arg3.
void fn_8005D78C(u8 arg0, u32 arg1, u16 arg2, u16 arg3) {
    if (arg1 == 9) {
        lbl_80478408._064[16] = arg2;
        lbl_80478408._064[17] = arg3;
        lbl_80478408._0B8 = NULL;
    }
    fn_8005D7D0(arg0, arg1, arg2, 1);
}

// TODO Name: shows a text to the player arg0, with the choice 9.
void fn_8005D7B4(u8 arg0, u16 *text) {
    lbl_80478408._0B8 = text;
    fn_8005D7D0(arg0, 9, 15, 1);
}

// TODO Name: opens the screen of the choice arg1. arg3 is FALSE when fn_8005EC20 opens one that was put off.
void fn_8005D7D0(u8 arg0, u32 arg1, u16 arg2, u8 arg3) {
    if (arg0 >= 2) {
        switch (arg1) {
            case 13:
            case 14:
            case 15:
            case 16:
            case 20: break;
            default: return;
        }
    }
    if (lbl_80478408._0B4->_000c == 3) {
        if (arg1 == 18) {
            fn_80253DF0(lbl_8040B768[28], 8, 1);
            return;
        } else if (arg1 == 19) {
            fn_80253DF0(lbl_8040B768[28], 8, 0);
            return;
        } else if (arg1 == 17) {
            fn_80253DF0(lbl_8040B768[3], 8, 0);
            return;
        }
    }
    if (lbl_80478408._0B4->_000c == 1 && lbl_80478408._0B4->_001b == 2 && arg3 != 0) {
        if (arg1 == 21) {
            if (lbl_80478408._064[5] == 0) {
                fn_80253DF0(lbl_8040B768[10], 8, 0);
                fn_80253DF0(lbl_8040B768[16], 8, 0);
                fn_80253DF0(lbl_8040B768[17], 8, 0);
                fn_80253DF0(lbl_8040B768[18], 8, 0);
                fn_80253DF0(lbl_8040B768[19], 8, 0);
                fn_80253DF0(lbl_8040B768[20], 8, 0);
                fn_80253DF0(lbl_8040B768[21], 8, 0);
                lbl_80478408._064[22] = 8;
                fn_802502D4(lbl_80478408._064[16]);
                lbl_80478408._0B0[0] = 0;
                lbl_80478408._0B2_0 = 0;
                lbl_80478408._0B2_1 = 0;
                lbl_80478408._064[21] = 0;
            }
        } else {
            lbl_80478408._0A6[arg0] = arg0;
            lbl_80478408._0A8[arg0] = arg1;
            lbl_80478408._0AC[arg0] = arg2;
            lbl_80478408._0B0[arg0] = 15;
            if (arg0 == 1) {
                lbl_80478408._0B0[arg0] = 17;
            }
        }
        return;
    }
    u32 isShown;
    lbl_80478408._064[5] = arg0;
    fn_80253E4C(lbl_8040B768[3], 8, &isShown);
    lbl_8063EBE2 = arg1;
    switch (arg1) {
        case 13:
            if (lbl_80478408._064[30] != 38) {
                fn_8006EFC8();
                switch (lbl_80478408._0B4->_0008) {
                    case 1:  lbl_80478408._064[28] = 2; break;
                    case 2:  lbl_80478408._064[28] = 2; break;
                    case 4:  lbl_80478408._064[28] = 4; break;
                    case 3:
                    default: lbl_80478408._064[28] = 2; break;
                }
                if (arg2 & 0x10) {
                    lbl_80478408._064[20] |= arg2;
                } else {
                    lbl_80478408._064[20] = arg2;
                }
                lbl_80478408._064[3] = 0x800;
                lbl_80478408._064[29] = 0;
                lbl_80478408._064[30] = 37;
                lbl_8063D4C4 = fn_80253F6C(fn_80062F08, fn_80062FF8, lbl_8063D4C4);
                if (isShown == 0) {
                    fn_80253DF0(lbl_8040B768[3], 8, 1);
                    fn_80253DB0(lbl_8040B768[3], 0, 0);
                }
                fn_80062494(TRUE);
            } else if (arg2 & 0x10) {
                lbl_80478408._064[20] |= arg2;
            }
            return;
        case 14:
            switch (arg0) {
                case 0: lbl_80478408._064[29] |= 1; break;
                case 1: lbl_80478408._064[29] |= 2; break;
                case 2: lbl_80478408._064[29] |= 4; break;
                case 3: lbl_80478408._064[29] |= 8; break;
            }
            return;
        case 15:
            lbl_80478408._064[30] = 39;
            lbl_8063EBD4 = 29;
            lbl_8063D4BC = fn_80253F6C(fn_80060B30, fn_80060E04, lbl_8063D4BC);
            return;
        case 16:
        case 20:
            if (lbl_80478408._064[27] == 0) {
                lbl_80478408._064[27] = 1;
                lbl_8063D4C8 = fn_80253F6C(fn_80062FFC, fn_8006314C, lbl_8063D4C8);
            }
            return;
    }
    lbl_8063EBE2 = arg1;
    lbl_8063EBD6 = 0;
    switch (arg1) {
        case 9:
        case 10:
        case 11:
        case 12: break;
        default:
            fn_80062494(TRUE);
            Pokemon *mon;
            u32 i;
            for (i = 0; i < 6; i++) {
                mon = lbl_80478408._004[0][i];
                if (fn_80056C4C(mon)) {
                    fn_8005CA00(Pokemon_GetBoxPokemon(mon));
                }
            }
            for (i = 0; i < 6; i++) {
                mon = lbl_80478408._004[1][i];
                if (fn_80056C4C(mon)) {
                    fn_8005CA00(Pokemon_GetBoxPokemon(mon));
                }
            }
            for (i = 0; i < 6; i++) {
                mon = lbl_80478408._004[2][i];
                if (fn_80056C4C(mon)) {
                    fn_8005CA00(Pokemon_GetBoxPokemon(mon));
                }
            }
            for (i = 0; i < 6; i++) {
                mon = lbl_80478408._004[3][i];
                if (fn_80056C4C(mon)) {
                    fn_8005CA00(Pokemon_GetBoxPokemon(mon));
                }
            }
            break;
    }
    if (arg1 != 9 && arg1 != 11) {
        lbl_8063D4B8 = 1;
    }
    if (lbl_80478408._064[5] == 0) {
        if (lbl_8063EBE2 == 3 && arg2 == 1) {
            lbl_8063D4B8 = 0;
        }
        if (lbl_8063EBE2 == 8 && arg2 == 1) {
            lbl_8063D4B8 = 0;
        }
    } else {
        if (lbl_8063EBE2 == 3 && arg2 == 1) {
            lbl_8063D4B8 = 0;
        }
        if (lbl_8063EBE2 == 8 && arg2 == 1) {
            lbl_8063D4B8 = 0;
        }
    }
    if (lbl_80478408._0B4->_000c == 1 && lbl_80478408._0B4->_001b == 2) {
        switch (arg1) {
            case 0:
                fn_8006EFC8();
                lbl_80478408._064[0] = 0;
                fn_80060E34(0);
                lbl_80478408._064[19] = arg2;
                lbl_80478408._0B2_0 = 0;
                lbl_80478408._0B2_1 = 0;
                break;
            case 4:
                fn_8006EFC8();
                lbl_80478408._064[0] = 1;
                fn_80060E34(2);
                lbl_80478408._064[19] = arg2;
                lbl_80478408._0B2_0 = 0;
                lbl_80478408._0B2_1 = 0;
                break;
            case 1:
                fn_8006EFC8();
                lbl_80478408._064[0] = 0;
                break;
            case 2:
                fn_8006EFC8();
                lbl_80478408._064[31] = arg2;
                lbl_80478408._064[0] = 0;
                break;
            case 6:
                fn_8006EFC8();
                lbl_80478408._064[0] = 1;
                break;
            case 7:
                fn_8006EFC8();
                lbl_80478408._064[31] = arg2;
                lbl_80478408._064[0] = 1;
                break;
            case 3:
            case 8:
                fn_8006EFC8();
                lbl_8063EBDE = 255;
                if (arg1 == 3) {
                    lbl_8063EBE0 = 1;
                    lbl_80478408._064[0] = 0;
                } else {
                    lbl_8063EBE0 = 2;
                    lbl_80478408._064[0] = 1;
                }
                break;
            case 12: {
                lbl_8063EBD4 = 29;
                lbl_8063D4BC = fn_80253F6C(fn_80060B30, fn_80060E04, lbl_8063D4BC);
                u32 isShown;
                fn_80253E4C(lbl_8040B768[16], 8, &isShown);
                if (isShown != 0) {
                    fn_80253DF0(lbl_8040B768[16], 8, 0);
                }
                fn_80253E4C(lbl_8040B768[17], 8, &isShown);
                if (isShown != 0) {
                    fn_80253DF0(lbl_8040B768[17], 8, 0);
                }
                fn_80253E4C(lbl_8040B768[18], 8, &isShown);
                if (isShown != 0) {
                    fn_80253DF0(lbl_8040B768[18], 8, 0);
                }
                fn_80253E4C(lbl_8040B768[19], 8, &isShown);
                if (isShown != 0) {
                    fn_80253DF0(lbl_8040B768[19], 8, 0);
                }
                fn_80253E4C(lbl_8040B768[20], 8, &isShown);
                if (isShown != 0) {
                    fn_80253DF0(lbl_8040B768[20], 8, 0);
                }
                fn_80253E4C(lbl_8040B768[21], 8, &isShown);
                if (isShown != 0) {
                    fn_80253DF0(lbl_8040B768[21], 8, 0);
                }
                fn_80253E4C(lbl_8040B768[10], 8, &isShown);
                if (isShown != 0) {
                    fn_80253DF0(lbl_8040B768[10], 8, 0);
                }
                for (u32 i = 0; i < 0x20; i++) {
                    if (i != 16) {
                        lbl_80478408._064[i] = 0;
                    }
                }
                fn_802502D4(lbl_80478408._064[16]);
                lbl_80478408._064[22] = 8;
                lbl_80478408._0B2_0 = 0;
                lbl_80478408._0B2_1 = 0;
                lbl_80478408._0B0[0] = 3;
                lbl_80478408._0B0[1] = 3;
                lbl_80478408._064[21] = 1;
            } break;
        }
        if (lbl_80478408._064[21] != 1) {
            switch (arg1) {
                case 0:
                case 4:
                    lbl_8063EBD4 = 0;
                    lbl_80478408._064[22] = 1;
                    lbl_80478408._064[23] = 255;
                    lbl_80478408._064[24] = 255;
                    lbl_80478408._064[25] = 255;
                    lbl_8063D4C0 = fn_80253F6C(fn_8006966C, fn_8006A74C, lbl_8063D4C0);
                    lbl_80478408._064[21] = 1;
                    break;
                case 1:
                case 6:
                    if (lbl_80478408._0B2_1) {
                        lbl_80478408._064[23] = 255;
                        lbl_80478408._064[24] = 255;
                        lbl_80478408._064[25] = 255;
                        lbl_80478408._064[22] = 3;
                        lbl_80478408._064[21] = 1;
                    }
                    break;
                case 3:
                case 8:
                    if (lbl_80478408._0B2_0) {
                        lbl_80478408._064[22] = 5;
                        lbl_80478408._064[23] = 253;
                        lbl_80478408._064[24] = 255;
                        lbl_80478408._064[25] = 255;
                        lbl_80478408._064[21] = 1;
                    } else if (lbl_8063D4B8 == 0) {
                        lbl_80478408._064[22] = 5;
                        lbl_80478408._064[23] = 253;
                        lbl_80478408._064[24] = 255;
                        lbl_80478408._064[25] = 255;
                        fn_80253DF0(lbl_8040B768[16], 8, 1);
                        fn_80253DF0(lbl_8040B768[17], 8, 1);
                        fn_80253DF0(lbl_8040B768[19], 8, 1);
                        fn_80253DB0(lbl_8040B768[16], 2, 0);
                        fn_80253DB0(lbl_8040B768[17], 2, 0);
                        fn_80253DB0(lbl_8040B768[19], 2, 0);
                        lbl_8063D4C0 = fn_80253F6C(fn_8006966C, fn_8006A74C, lbl_8063D4C0);
                        lbl_80478408._064[21] = 1;
                    }
                    break;
                case 2:
                case 7: {
                    lbl_80478408._064[22] = 5;
                    lbl_80478408._064[25] = 255;
                    u32 isShown;
                    fn_80253E4C(lbl_8040B768[16], 8, &isShown);
                    if (isShown == 0 || fn_80253DE0(lbl_8040B768[16]) != 2) {
                        fn_80253DF0(lbl_8040B768[16], 8, 1);
                        fn_80253DB0(lbl_8040B768[16], 2, 0);
                    }
                    fn_80253E4C(lbl_8040B768[17], 8, &isShown);
                    if (isShown == 0 || fn_80253DE0(lbl_8040B768[17]) != 2) {
                        fn_80253DF0(lbl_8040B768[17], 8, 1);
                        fn_80253DB0(lbl_8040B768[17], 2, 0);
                    }
                    fn_80253E4C(lbl_8040B768[19], 8, &isShown);
                    if (isShown == 0 || fn_80253DE0(lbl_8040B768[19]) != 2) {
                        fn_80253DF0(lbl_8040B768[19], 8, 1);
                        fn_80253DB0(lbl_8040B768[19], 2, 0);
                    }
                    lbl_8063D4C0 = fn_80253F6C(fn_8006966C, fn_8006A74C, lbl_8063D4C0);
                    lbl_80478408._064[21] = 1;
                } break;
                case 9:
                    lbl_8063EBD4 = 32;
                    lbl_8063D4BC = fn_80253F6C(fn_80060B30, fn_80060E04, lbl_8063D4BC);
                    lbl_80478408._064[21] = 1;
                    break;
                case 11:
                    fn_80253DB0(lbl_8040B768[16], 1, 0);
                    fn_80253DB0(lbl_8040B768[17], 1, 0);
                    fn_80253DB0(lbl_8040B768[19], 1, 0);
                    lbl_80478408._064[22] = 6;
                    lbl_80478408._064[21] = 1;
                    break;
            }
        } else {
            switch (arg1) {
                case 9:
                    lbl_8063EBD4 = 32;
                    lbl_8063D4BC = fn_80253F6C(fn_80060B30, fn_80060E04, lbl_8063D4BC);
                    lbl_80478408._064[21] = 1;
                    break;
                case 10: {
                    u32 isShown;
                    fn_80253E4C(lbl_8040B768[20], 8, &isShown);
                    if (isShown != 0) {
                        fn_80253DB0(lbl_8040B768[20], 1, 0);
                        lbl_80478408._064[22] = 4;
                        lbl_80478408._064[21] = 1;
                    }
                } break;
                case 11:
                    fn_80253DB0(lbl_8040B768[16], 1, 0);
                    fn_80253DB0(lbl_8040B768[17], 1, 0);
                    fn_80253DB0(lbl_8040B768[19], 1, 0);
                    lbl_80478408._064[22] = 6;
                    lbl_80478408._064[21] = 1;
                    break;
                case 0:
                case 4:
                    lbl_8063EBD4 = 0;
                    lbl_80478408._064[22] = 1;
                    lbl_80478408._064[23] = 255;
                    lbl_80478408._064[24] = 255;
                    lbl_80478408._064[25] = 255;
                    lbl_8063D4C0 = fn_80253F6C(fn_8006966C, fn_8006A74C, lbl_8063D4C0);
                    lbl_80478408._064[21] = 1;
                    break;
            }
        }
        return;
    }
    switch (arg1) {
        case 0:
            fn_8006EFC8();
            lbl_8063EBD4 = 1;
            if (isShown == 0) {
                fn_80253DF0(lbl_8040B768[3], 8, 1);
                fn_80253DB0(lbl_8040B768[3], 0, 0);
            }
            fn_80060E34(0);
            lbl_80478408._064[0] = 0;
            lbl_8063D4BC = fn_80253F6C(fn_8005F310, fn_80060E04, lbl_8063D4BC);
            break;
        case 4:
            fn_8006EFC8();
            lbl_8063EBD4 = 1;
            if (isShown == 0) {
                fn_80253DF0(lbl_8040B768[3], 8, 1);
                fn_80253DB0(lbl_8040B768[3], 0, 0);
            }
            fn_80060E34(2);
            lbl_80478408._064[0] = 1;
            lbl_80478408._064[8] = arg2;
            lbl_8063D4BC = fn_80253F6C(fn_8005F310, fn_80060E04, lbl_8063D4BC);
            break;
        case 1:
            fn_8006EFC8();
            lbl_8063EBD4 = 10;
            if (isShown == 0) {
                fn_80253DF0(lbl_8040B768[3], 8, 1);
                fn_80253DB0(lbl_8040B768[3], 0, 0);
            }
            fn_80060E34(0);
            lbl_80478408._064[0] = 0;
            if (lbl_80478408._0B2_1) {
                lbl_8063EBD4 = 11;
            }
            lbl_8063D4BC = fn_80253F6C(fn_8005F9BC, fn_80060E04, lbl_8063D4BC);
            break;
        case 2:
            fn_8006EFC8();
            lbl_8063EBD4 = 16;
            if (isShown == 0) {
                fn_80253DF0(lbl_8040B768[3], 8, 1);
                fn_80253DB0(lbl_8040B768[3], 0, 0);
            }
            fn_80060E34(1);
            lbl_80478408._064[0] = 0;
            lbl_80478408._064[31] = arg2;
            lbl_8063D4BC = fn_80253F6C(fn_800600B4, fn_80060E04, lbl_8063D4BC);
            break;
        case 6:
            fn_8006EFC8();
            lbl_8063EBD4 = 10;
            if (isShown == 0) {
                fn_80253DF0(lbl_8040B768[3], 8, 1);
                fn_80253DB0(lbl_8040B768[3], 0, 0);
            }
            fn_80060E34(2);
            lbl_80478408._064[0] = 1;
            if (lbl_80478408._0B2_1) {
                lbl_8063EBD4 = 11;
            }
            lbl_8063D4BC = fn_80253F6C(fn_8005F9BC, fn_80060E04, lbl_8063D4BC);
            break;
        case 7:
            fn_8006EFC8();
            lbl_8063EBD4 = 16;
            if (isShown == 0) {
                fn_80253DF0(lbl_8040B768[3], 8, 1);
                fn_80253DB0(lbl_8040B768[3], 0, 0);
            }
            fn_80060E34(3);
            lbl_80478408._064[0] = 1;
            lbl_80478408._064[31] = arg2;
            lbl_8063D4BC = fn_80253F6C(fn_800600B4, fn_80060E04, lbl_8063D4BC);
            break;
        case 3:
        case 8:
            if (lbl_80478408._0B2_0) {
                lbl_8063EBD4 = 40;
                lbl_8063D4BC = fn_80253F6C(fn_80060E84, fn_80060E04, lbl_8063D4BC);
                return;
            }
            lbl_8063EBD4 = 22;
            if (isShown == 0) {
                fn_80253DF0(lbl_8040B768[3], 8, 1);
                fn_80253DB0(lbl_8040B768[3], 0, 0);
            }
            fn_8006F134();
            fn_80060E34(4);
            lbl_8063EBDE = 255;
            if (arg1 == 3) {
                lbl_8063EBE0 = 1;
                lbl_80478408._064[0] = 0;
            } else {
                lbl_8063EBE0 = 2;
                lbl_80478408._064[0] = 1;
            }
            lbl_8063D4BC = fn_80253F6C(fn_80060E84, fn_80060E04, lbl_8063D4BC);
            break;
        case 12: {
            lbl_8063EBD4 = 29;
            lbl_8063D4BC = fn_80253F6C(fn_80060B30, fn_80060E04, lbl_8063D4BC);
            u32 isShown;
            fn_80253E4C(lbl_8040B768[0], 8, &isShown);
            if (isShown != 0) {
                fn_80253DF0(lbl_8040B768[0], 8, 0);
            }
            fn_80253E4C(lbl_8040B768[1], 8, &isShown);
            if (isShown != 0) {
                fn_80253DF0(lbl_8040B768[1], 8, 0);
            }
            fn_80253E4C(lbl_8040B768[2], 8, &isShown);
            if (isShown != 0) {
                fn_80253DF0(lbl_8040B768[2], 8, 0);
            }
            fn_80253E4C(lbl_8040B768[3], 8, &isShown);
            if (isShown != 0) {
                fn_80253DF0(lbl_8040B768[3], 8, 0);
            }
            fn_80253E4C(lbl_8040B768[4], 8, &isShown);
            if (isShown != 0) {
                fn_80253DF0(lbl_8040B768[4], 8, 0);
            }
            fn_80253E4C(lbl_8040B768[5], 8, &isShown);
            if (isShown != 0) {
                fn_80253DF0(lbl_8040B768[5], 8, 0);
            }
            fn_80253E4C(lbl_8040B768[10], 8, &isShown);
            if (isShown != 0) {
                fn_80253DF0(lbl_8040B768[10], 8, 0);
            }
            fn_800F962C();
            fn_802502D4(lbl_80478408._064[16]);
            lbl_80478408._0B2_0 = 0;
            lbl_80478408._0B2_1 = 0;
            lbl_80478408._0B0[0] = 3;
            lbl_80478408._0B0[1] = 3;
        } break;
        case 9:
            lbl_8063EBD4 = 32;
            lbl_8063D4BC = fn_80253F6C(fn_80060B30, fn_80060E04, lbl_8063D4BC);
            break;
        case 11:
            lbl_8063EBD4 = 34;
            if (lbl_80478408._0B2_0) {
                lbl_8063EBD9[lbl_80478408._064[0]] = 0;
            }
            lbl_8063D4BC = fn_80253F6C(fn_80060B30, fn_80060E04, lbl_8063D4BC);
            break;
        case 10:
            lbl_8063EBD4 = 14;
            fn_80253DB0(lbl_8040B768[1], 9, 0);
            lbl_8063D4BC = fn_80253F6C(fn_8005F9BC, fn_80060E04, lbl_8063D4BC);
            break;
    }
}

// TODO Name: returns the answer of the player arg0, or 0xFFFFFFFF while there is none.
u32 fn_8005EC20(u32 arg0) {
    if (arg0 >= 2) {
        switch (lbl_8063EBE2) {
            case 13:
            case 14:
            case 15:
            case 16: break;
            default: return 0xF4FA;
        }
    }
    lbl_80478408._064[6] = arg0;
    if (lbl_80478408._0B4->_000c == 1 && lbl_80478408._0B4->_001b == 2) {
        if (lbl_80478408._0B0[0] == 15) {
            fn_8005D7D0(lbl_80478408._0A6[0], lbl_80478408._0A8[0], lbl_80478408._0AC[0], 0);
            lbl_80478408._0B0[0] = 14;
        } else {
            if (lbl_80478408._0B0[0] == 0) {
                switch (lbl_80478408._0B0[1]) {
                    case 16:
                    case 17:
                    case 18:
                    case 19:
                    case 20:
                    case 21:
                    case 22:
                    case 23:
                    case 24:
                    case 25: lbl_80478408._0B0[1]--; break;
                    case 15:
                        fn_8005D7D0(lbl_80478408._0A6[1], lbl_80478408._0A8[1], lbl_80478408._0AC[1], 0);
                        lbl_80478408._0B0[1] = 14;
                        break;
                }
            }
            switch (lbl_80478408._0B0[0]) {
                case 0:
                case 14: break;
                default: lbl_80478408._0B0[0]--; break;
            }
        }
        switch (lbl_80478408._0B0[arg0]) {
            case 14: break;
            default: return -1;
        }
        u32 value;
        switch (lbl_8063EBE2) {
            case 0:
            case 4:
                fn_80253E4C(lbl_8040B768[20], 8, &value);
                if (value != 0 && lbl_80478408._064[22] != 8) {
                    return -1;
                }
                break;
            case 2:
            case 3:
            case 7:
            case 8:
                fn_80253E4C(lbl_8040B768[19], 8, &value);
                if (value != 0 && lbl_80478408._064[22] != 8) {
                    return -1;
                }
                break;
        }
    }
    if (lbl_80478408._064[21] != 0) {
        if (lbl_80478408._064[21] == 2) {
            return -1;
        }
        switch (lbl_8063EBE2) {
            case 0:
            case 4:
                if (lbl_80478408._064[23] != 255) {
                    if (lbl_80478408._064[23] == 251) {
                        lbl_80478408._064[21] = 2;
                    }
                    lbl_80478408._0B0[arg0] = 13;
                    return lbl_80478408._064[23] | 0xF000;
                }
                fn_8006EFC8();
                return -1;
            case 1:
            case 6:
                if (lbl_80478408._064[24] != 255) {
                    if (lbl_80478408._064[24] == 251) {
                        lbl_80478408._064[21] = 2;
                    }
                    lbl_80478408._0B0[arg0] = 13;
                    return lbl_80478408._064[24] | 0xF100;
                }
                fn_8006EFC8();
                return -1;
            case 2:
            case 7:
                if (lbl_80478408._064[25] != 255) {
                    if (lbl_80478408._064[24] != 251) {
                        lbl_80478408._064[21] = 2;
                    }
                    lbl_80478408._0B0[arg0] = 13;
                    return lbl_80478408._064[25] | 0xF200;
                }
                fn_8006EFC8();
                return -1;
            case 3:
            case 8:
                if (lbl_80478408._064[25] != 255) {
                    lbl_80478408._064[21] = 2;
                    lbl_80478408._0B0[arg0] = 13;
                    return lbl_80478408._064[25] | 0xF300;
                }
                fn_8006EFC8();
                return -1;
            case 12:
                if (lbl_8063EBDE == 250) {
                    lbl_80478408._064[23] = 255;
                    lbl_80478408._064[24] = 255;
                    lbl_80478408._064[25] = 255;
                    lbl_80478408._064[21] = 2;
                    lbl_80478408._0B0[arg0] = 13;
                }
                return static_cast<u8>(lbl_8063EBDE) | 0xF400;
            case 9:
                if (lbl_8063EBD4 != 21) {
                    return -1;
                }
                lbl_80478408._064[21] = 2;
                lbl_80478408._0B0[arg0] = 13;
                return 0xF5FA;
            case 11: {
                u32 value;
                fn_80253E4C(lbl_8040B768[19], 8, &value);
                if (value != 0) {
                    return -1;
                }
                lbl_80478408._064[21] = 2;
                lbl_80478408._0B0[arg0] = 13;
                return 0xF5FA;
            }
            case 10: {
                u32 value;
                fn_80253E4C(lbl_8040B768[20], 8, &value);
                if (value != 0) {
                    return -1;
                }
                lbl_80478408._064[21] = 2;
                lbl_80478408._0B0[arg0] = 13;
                return 0xF5FA;
            }
        }
        return -1;
    }
    switch (lbl_8063EBE2) {
        case 0:
        case 1:
        case 2:
        case 4:
        case 6:
        case 7:  fn_8006EFC8(); break;
        case 13:
        case 14: return 0xF4FA;
        case 15:
            if (lbl_8063EBD4 != 21) {
                return -1;
            }
            return static_cast<u8>(lbl_8063EBDE) | 0xF400;
    }
    if (lbl_8063EBD4 != 21) {
        return -1;
    }
    switch (lbl_8063EBE2) {
        case 0:
        case 4:  return static_cast<u8>(lbl_8063EBDE) | 0xF000;
        case 1:
        case 6:  return static_cast<u8>(lbl_8063EBDE) | 0xF100;
        case 2:
        case 7:  return static_cast<u8>(lbl_8063EBDE) | 0xF200;
        case 3:
        case 8:  return static_cast<u8>(lbl_8063EBDE) | 0xF300;
        case 12: return static_cast<u8>(lbl_8063EBDE) | 0xF400;
        case 9:  return 0xF5FA;
        case 11: return 0xF5FA;
        case 10: return 0xF5FA;
    }
    return -1;
}

// TODO Name: returns _064[5], the player who has to choose, or 255. For the choices 13 to 15 it is a mask of the
// players.
u8 fn_8005F198() {
    if (lbl_8063EBE2 == 22) {
        return 255;
    }
    switch (lbl_8063EBE2) {
        case 13:
        case 14:
        case 15: {
            u8 flags = 0;
            if (!(lbl_80478408._064[29] & (1 << 0))) {
                flags |= (1 << 0);
            }
            if (!(lbl_80478408._064[29] & (1 << 1))) {
                flags |= (1 << 1);
            }
            if (lbl_80478408._064[28] == 4) {
                if (!(lbl_80478408._064[29] & (1 << 2))) {
                    flags |= (1 << 2);
                }
                if (!(lbl_80478408._064[29] & (1 << 3))) {
                    flags |= (1 << 3);
                }
            }
            if (flags == 0) {
                return 255;
            }
            return flags;
        }
    }
    if (lbl_8063EBD4 != 21) {
        if ((lbl_8063EBE2 == 3 || lbl_8063EBE2 == 8) && lbl_8063D4B8 == 0) {
            return 255;
        }
        if (lbl_8063EBE2 == 12 && fn_8006F0EC()) {
            return 255;
        }
        return lbl_80478408._064[5];
    }
    switch (lbl_8063EBE2) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 6:
        case 7:
        case 8:
        case 9:
        case 11:
        case 12: return 255;
    }
    if (lbl_8063EBE2 == 12 && fn_8006F0EC()) {
        return 255;
    }
    return lbl_80478408._064[5];
}

// TODO Name: update for the choices 0 and 4, on the layout 0. lbl_8063EBD4 is its step.
void fn_8005F310(f32) {
    switch (lbl_8063EBD4) {
        case 0: break;
        case 1:
            fn_80253DF0(lbl_8040B768[0], 8, 1);
            fn_80253DB0(lbl_8040B768[0], 12, 0);
            lbl_8063EBD4 = 2;
            if (lbl_80478408._064[0] == 0) {
                fn_80060E34(0);
            } else {
                fn_80060E34(2);
            }
            break;
        case 2:
            if (fn_80253DD0(lbl_8040B768[0]) == 3) {
                fn_800598F8(0, 0);
                if (lbl_80478408._064[0] == 0) {
                    fn_800599C8(1, 0, 0, 0, 2, 0);
                    fn_800599C8(2, 1, 0, 3, 0, 0);
                    fn_800599C8(3, 1, 2, 0, 0, 0);
                } else if (lbl_80478408._064[8] == 1) {
                    fn_800599C8(1, 0, 0, 0, 2, 0);
                    fn_800599C8(2, 1, 0, 3, 0, 0);
                    fn_800599C8(3, 1, 2, 0, 0, 0);
                } else {
                    fn_800599C0(4);
                    fn_800599C8(1, 0, 0, 4, 2, 0);
                    fn_800599C8(2, 1, 0, 3, 0, 0);
                    fn_800599C8(3, 1, 2, 4, 0, 0);
                    fn_800599C8(4, 0, 1, 0, 0, 0);
                }
                lbl_8063EBD4 = 3;
            }
            break;
        case 3: {
            u32 result;
            if (lbl_80478408._064[0] == 0) {
                result = fn_80059A6C(0, 1, 0, 1);
            } else if (lbl_80478408._064[8] == 1) {
                result = fn_80059A6C(0, 1, 0, 1);
            } else {
                result = fn_80059A6C(1, 1, 0, 1);
            }
            if (result & 0x80000000) {
                switch (result & 0xFFFF) {
                    case 1:
                        fn_80253DB0(lbl_8040B768[0], 4, 0);
                        lbl_8063EBD4 = 4;
                        lbl_8063EBD0 = 1;
                        break;
                    case 2:
                        fn_80253DB0(lbl_8040B768[0], 5, 0);
                        lbl_8063EBD4 = 4;
                        lbl_8063EBD0 = 2;
                        break;
                    case 3:
                        fn_80253DB0(lbl_8040B768[0], 6, 0);
                        lbl_8063EBD4 = 4;
                        lbl_8063EBD0 = 3;
                        break;
                    case 4:
                    case 0xFFFF:
                        fn_80253DB0(lbl_8040B768[0], 7, 0);
                        lbl_8063EBD4 = 4;
                        lbl_8063EBD0 = 4;
                        break;
                }
            } else {
                switch (result) {
                    case 1: fn_80253DB0(lbl_8040B768[0], 0, 0); break;
                    case 2: fn_80253DB0(lbl_8040B768[0], 1, 0); break;
                    case 3: fn_80253DB0(lbl_8040B768[0], 2, 0); break;
                    case 4: fn_80253DB0(lbl_8040B768[0], 3, 0); break;
                }
            }
            break;
        }
        case 4:
            if (fn_80253DD0(lbl_8040B768[0]) == 3) {
                lbl_8063EBD4 = 5;
                fn_80253DB0(lbl_8040B768[0], 9, 0);
                switch (lbl_8063EBD0) {
                    case 2:  lbl_8063EBDE = 253; break;
                    case 3:  lbl_8063EBDE = 254; break;
                    case 4:  lbl_8063EBDE = 251; break;
                    default: lbl_8063EBDE = 252; break;
                }
            }
            break;
        case 5:
            if (fn_80253DD0(lbl_8040B768[0]) == 3) {
                fn_80253DF0(lbl_8040B768[0], 8, 0);
                if (lbl_8063EBDE == 254) {
                    lbl_8063EBD4 = 6;
                    fn_80253DF0(lbl_8040B768[10], 8, 1);
                    fn_80253DB0(lbl_8040B768[10], 6, 0);
                    fn_80060E34(8);
                } else {
                    lbl_8063EBD4 = 21;
                }
            }
            break;
        case 6:
            if (fn_80253DD0(lbl_8040B768[10]) == 3) {
                fn_800598F8(0, 0);
                fn_800599C8(1, 0, 0, 2, 0, 0);
                fn_800599C8(2, 0, 1, 0, 0, 0);
                lbl_8063EBD4 = 7;
            }
            break;
        case 7: {
            u32 result = fn_80059A6C(0, 2, 0, 1);
            if (result & 0x80000000) {
                switch (result & 0xFFFF) {
                    case 1:
                        fn_80253DB0(lbl_8040B768[10], 2, 0);
                        lbl_8063EBD4 = 8;
                        lbl_8063EBD0 = 1;
                        break;
                    case 2:
                        fn_80253DB0(lbl_8040B768[10], 3, 0);
                        lbl_8063EBD4 = 8;
                        lbl_8063EBD0 = 2;
                        break;
                }
            } else {
                switch (result) {
                    case 1: fn_80253DB0(lbl_8040B768[10], 0, 0); break;
                    case 2: fn_80253DB0(lbl_8040B768[10], 1, 0); break;
                }
            }
            break;
        }
        case 8:
            if (fn_80253DD0(lbl_8040B768[10]) == 3) {
                fn_80253DB0(lbl_8040B768[10], 5, 0);
                lbl_8063EBD4 = 9;
            }
            break;
        case 9:
            if (fn_80253DD0(lbl_8040B768[10]) == 3) {
                fn_80253DF0(lbl_8040B768[10], 8, 0);
                lbl_8063EBD4 = lbl_8063EBD0 == 1 ? 21 : 1;
            }
            break;
    }
}

// TODO Name: update for the choices 1 and 6, a move, on the layout 1.
void fn_8005F9BC(f32) {
    switch (lbl_8063EBD4) {
        case 10:
            fn_80253DF0(lbl_8040B768[1], 8, 1);
            fn_80253DB0(lbl_8040B768[1], 12, 0);
            lbl_8063EBD4 = 11;
            if (lbl_80478408._064[0] == 0) {
                fn_80060E34(0);
            } else {
                fn_80060E34(2);
            }
            break;
        case 11:
            if (fn_80253DD0(lbl_8040B768[1]) == 3) {
                lbl_8063EBD4 = 12;
                u8 mask = 0;
                if (Pokemon_GetValue(lbl_80478408._004[0][lbl_80478408._064[0]], MON_DATA_MOVE1, NULL) != 0) {
                    mask |= (1 << 0);
                }
                if (Pokemon_GetValue(lbl_80478408._004[0][lbl_80478408._064[0]], MON_DATA_MOVE2, NULL) != 0) {
                    mask |= (1 << 1);
                }
                if (Pokemon_GetValue(lbl_80478408._004[0][lbl_80478408._064[0]], MON_DATA_MOVE3, NULL) != 0) {
                    mask |= (1 << 2);
                }
                if (Pokemon_GetValue(lbl_80478408._004[0][lbl_80478408._064[0]], MON_DATA_MOVE4, NULL) != 0) {
                    mask |= (1 << 3);
                }
                fn_800598F8(0, 0);
                fn_800599C0(5);
                if (lbl_80478408._0B2_1) {
                    fn_80061B9C(mask);
                } else if (lbl_8063EBD9[lbl_80478408._064[0]] == 0) {
                    lbl_8063EBD8 = fn_80061B9C(mask);
                } else {
                    fn_80061B9C(mask);
                    lbl_8063EBD8 = lbl_8063EBD9[lbl_80478408._064[0]];
                    if (lbl_8063EBD8 == 4 && !(mask & (1 << 3))) {
                        lbl_8063EBD8--;
                    }
                    if (lbl_8063EBD8 == 3 && !(mask & (1 << 2))) {
                        lbl_8063EBD8--;
                    }
                    if (lbl_8063EBD8 == 2 && !(mask & (1 << 1))) {
                        lbl_8063EBD8--;
                    }
                }
            }
            break;
        case 12: {
            u32 result = fn_80059A6C(1, lbl_8063EBD8, 0, 1);
            if (result & 0x80000000) {
                switch (result & 0xFFFF) {
                    case 1:
                        fn_80253DB0(lbl_8040B768[1], 4, 0);
                        lbl_8063EBD4 = 13;
                        lbl_8063EBD0 = 1;
                        break;
                    case 2:
                        fn_80253DB0(lbl_8040B768[1], 5, 0);
                        lbl_8063EBD4 = 13;
                        lbl_8063EBD0 = 2;
                        break;
                    case 3:
                        fn_80253DB0(lbl_8040B768[1], 6, 0);
                        lbl_8063EBD4 = 13;
                        lbl_8063EBD0 = 3;
                        break;
                    case 4:
                        fn_80253DB0(lbl_8040B768[1], 14, 0);
                        lbl_8063EBD4 = 13;
                        lbl_8063EBD0 = 4;
                        break;
                    case 5:
                    case 0xFFFF:
                        fn_80253DB0(lbl_8040B768[1], 7, 0);
                        lbl_8063EBD4 = 13;
                        lbl_8063EBD0 = 5;
                        break;
                }
            } else {
                switch (result) {
                    case 1: fn_80253DB0(lbl_8040B768[1], 0, 0); break;
                    case 2: fn_80253DB0(lbl_8040B768[1], 1, 0); break;
                    case 3: fn_80253DB0(lbl_8040B768[1], 2, 0); break;
                    case 4: fn_80253DB0(lbl_8040B768[1], 13, 0); break;
                    case 5: fn_80253DB0(lbl_8040B768[1], 3, 0); break;
                }
            }
            break;
        }
        case 13:
            if (fn_80253DD0(lbl_8040B768[1]) == 3) {
                lbl_8063EBD4 = 14;
                switch (lbl_8063EBD0) {
                    case 5:  lbl_8063EBDE = 251; break;
                    default: {
                        s32 move;
                        lbl_8063EBD9[lbl_80478408._064[0]] = lbl_8063EBD0;
                        switch (lbl_8063EBD0) {
                            case 1:
                                move =
                                    Pokemon_GetValue(lbl_80478408._004[0][lbl_80478408._064[0]], MON_DATA_MOVE1, NULL);
                                break;
                            case 2:
                                move =
                                    Pokemon_GetValue(lbl_80478408._004[0][lbl_80478408._064[0]], MON_DATA_MOVE2, NULL);
                                break;
                            case 3:
                                move =
                                    Pokemon_GetValue(lbl_80478408._004[0][lbl_80478408._064[0]], MON_DATA_MOVE3, NULL);
                                break;
                            case 4:
                                move =
                                    Pokemon_GetValue(lbl_80478408._004[0][lbl_80478408._064[0]], MON_DATA_MOVE4, NULL);
                                break;
                        }
                        lbl_8063EBDC = lbl_8063CE34.moveData.fn_80392D40(move);
                        lbl_8063EBDE = lbl_8040B7A8[lbl_8063EBD0];
                        lbl_80478408._0B2_1 = 1;
                        lbl_8063EBD8 = lbl_8063EBD0;
                        fn_80253DB0(lbl_8040B768[1], 8, 0);
                        lbl_8063EBD4 = 21;
                        break;
                    }
                }
                if (lbl_8063EBD4 != 21) {
                    fn_80253DB0(lbl_8040B768[1], 9, 0);
                }
            }
            break;
        case 14:
            if (fn_80253DD0(lbl_8040B768[1]) == 3) {
                fn_80253DF0(lbl_8040B768[1], 8, 0);
                lbl_8063EBD4 = 21;
                lbl_80478408._0B2_1 = 0;
            }
            break;
        case 15:
            if (!fn_802502E4(0x2ED7)) {
                lbl_8063EBD4 = 12;
                switch (lbl_8063EBD0) {
                    case 1: fn_80253DB0(lbl_8040B768[1], 0, 0); break;
                    case 2: fn_80253DB0(lbl_8040B768[1], 1, 0); break;
                    case 3: fn_80253DB0(lbl_8040B768[1], 2, 0); break;
                    case 4: fn_80253DB0(lbl_8040B768[1], 13, 0); break;
                    case 5: fn_80253DB0(lbl_8040B768[1], 3, 0); break;
                }
            }
            break;
    }
}

// TODO Name: update for the choices 2 and 7, a target, on the layout 2.
void fn_800600B4(f32) {
    switch (lbl_8063EBD4) {
        case 16:
            fn_80253DF0(lbl_8040B768[2], 8, 1);
            fn_80253DB0(lbl_8040B768[2], 12, 0);
            lbl_8063EBD4 = 17;
            if (lbl_80478408._064[0] == 0) {
                fn_80060E34(1);
            } else {
                fn_80060E34(3);
            }
            break;
        case 17:
            if (fn_80253DD0(lbl_8040B768[2]) == 3) {
                lbl_8063EBD4 = 18;
                fn_800598F8(0, 0);
                fn_800599C0(5);
                switch (lbl_80478408._064[31]) {
                    case 15: lbl_8063EBD8 = fn_80061D7C(TRUE, TRUE, TRUE, TRUE); break;
                    case 138:
                        fn_800599C8(2, 0, 0, 5, 0, 2);
                        fn_800599C8(4, 0, 0, 5, 0, 2);
                        fn_800599C8(5, 0, 2, 0, 0, 0);
                        lbl_8063EBD8 = 2;
                        break;
                    case 206:
                        fn_800599C8(2, 0, 0, 5, 0, 2);
                        fn_800599C8(3, 0, 0, 5, 0, 2);
                        fn_800599C8(4, 0, 0, 5, 0, 2);
                        fn_800599C8(5, 0, 2, 0, 0, 0);
                        lbl_8063EBD8 = 2;
                        break;
                    case 255:
                        fn_800599C8(1, 0, 0, 5, 0, 2);
                        fn_800599C8(2, 0, 0, 5, 0, 2);
                        fn_800599C8(3, 0, 0, 5, 0, 2);
                        fn_800599C8(4, 0, 0, 5, 0, 2);
                        fn_800599C8(5, 0, 2, 0, 0, 0);
                        lbl_8063EBD8 = 2;
                        break;
                    case 1:
                        fn_800599C8(1, 0, 0, 5, 0, 0);
                        fn_800599C8(5, 0, 1, 0, 0, 0);
                        lbl_8063EBD8 = 1;
                        break;
                    case 37:
                        fn_800599C8(1, 0, 0, 5, 0, 1);
                        fn_800599C8(3, 0, 0, 5, 0, 1);
                        fn_800599C8(5, 0, 1, 0, 0, 0);
                        lbl_8063EBD8 = 1;
                        break;
                    case 4:
                        fn_800599C8(3, 0, 0, 5, 0, 0);
                        fn_800599C8(5, 0, 3, 0, 0, 0);
                        lbl_8063EBD8 = 3;
                        break;
                    case 155:
                        fn_800599C8(1, 0, 0, 5, 0, 2);
                        fn_800599C8(2, 0, 0, 5, 0, 2);
                        fn_800599C8(4, 0, 0, 5, 0, 2);
                        fn_800599C8(5, 0, 2, 0, 0, 0);
                        lbl_8063EBD8 = 2;
                        break;
                    case 14: lbl_8063EBD8 = fn_80061D7C(FALSE, TRUE, TRUE, TRUE); break;
                    case 11: lbl_8063EBD8 = fn_80061D7C(TRUE, TRUE, FALSE, TRUE); break;
                    case 5:  lbl_8063EBD8 = fn_80061D7C(TRUE, FALSE, TRUE, FALSE); break;
                    case 10: lbl_8063EBD8 = fn_80061D7C(FALSE, TRUE, FALSE, TRUE); break;
                }
            }
            break;
        case 18: {
            u32 result = fn_80059A6C(1, lbl_8063EBD8, 0, 1);
            if (result & 0x80000000) {
                switch (result & 0xFFFF) {
                    case 1:
                        switch (lbl_80478408._064[31]) {
                            case 37:
                                fn_80253DB0(lbl_8040B768[2], 18, 0);
                                lbl_8063EBD4 = 19;
                                lbl_8063EBD0 = 9;
                                break;
                            default:
                                fn_80253DB0(lbl_8040B768[2], 4, 0);
                                lbl_8063EBD4 = 19;
                                lbl_8063EBD0 = 1;
                                break;
                        }
                        break;
                    case 2:
                        switch (lbl_80478408._064[31]) {
                            case 206:
                                fn_80253DB0(lbl_8040B768[2], 22, 0);
                                lbl_8063EBD4 = 19;
                                lbl_8063EBD0 = 5;
                                break;
                            case 155:
                                fn_80253DB0(lbl_8040B768[2], 20, 0);
                                lbl_8063EBD4 = 19;
                                lbl_8063EBD0 = 6;
                                break;
                            case 138:
                                fn_80253DB0(lbl_8040B768[2], 16, 0);
                                lbl_8063EBD4 = 19;
                                lbl_8063EBD0 = 7;
                                break;
                            case 255:
                                fn_80253DB0(lbl_8040B768[2], 24, 0);
                                lbl_8063EBD4 = 19;
                                lbl_8063EBD0 = 8;
                                break;
                            default:
                                fn_80253DB0(lbl_8040B768[2], 5, 0);
                                lbl_8063EBD4 = 19;
                                lbl_8063EBD0 = 2;
                                break;
                        }
                        break;
                    case 3:
                        fn_80253DB0(lbl_8040B768[2], 14, 0);
                        lbl_8063EBD4 = 19;
                        lbl_8063EBD0 = 3;
                        break;
                    case 4:
                        fn_80253DB0(lbl_8040B768[2], 6, 0);
                        lbl_8063EBD4 = 19;
                        lbl_8063EBD0 = 4;
                        break;
                    case 5:
                    case 0xFFFF:
                        fn_80253DB0(lbl_8040B768[2], 7, 0);
                        lbl_8063EBD4 = 19;
                        lbl_8063EBD0 = -1;
                        break;
                }
            } else {
                switch (result) {
                    case 1:
                        switch (lbl_80478408._064[31]) {
                            case 37: fn_80253DB0(lbl_8040B768[2], 17, 0); break;
                            default: fn_80253DB0(lbl_8040B768[2], 0, 0); break;
                        }
                        break;
                    case 2:
                        switch (lbl_80478408._064[31]) {
                            case 155: fn_80253DB0(lbl_8040B768[2], 19, 0); break;
                            case 206: fn_80253DB0(lbl_8040B768[2], 21, 0); break;
                            case 138: fn_80253DB0(lbl_8040B768[2], 15, 0); break;
                            case 255: fn_80253DB0(lbl_8040B768[2], 23, 0); break;
                            default:  fn_80253DB0(lbl_8040B768[2], 1, 0); break;
                        }
                        break;
                    case 3: fn_80253DB0(lbl_8040B768[2], 13, 0); break;
                    case 4: fn_80253DB0(lbl_8040B768[2], 2, 0); break;
                    case 5: fn_80253DB0(lbl_8040B768[2], 3, 0); break;
                }
            }
            break;
        }
        case 19:
            if (fn_80253DD0(lbl_8040B768[2]) == 3) {
                lbl_8063EBD4 = 20;
                fn_80253DB0(lbl_8040B768[2], 9, 0);
                switch (lbl_8063EBD0) {
                    case -1: lbl_8063EBDE = 251; break;
                    default:
                        lbl_8063EBDE = lbl_8040B7B2[lbl_8063EBD0];
                        if (!fn_80056C4C(lbl_80478408._004[0][0]) ||
                            Pokemon_GetValue(lbl_80478408._004[0][0], MON_DATA_HP, NULL) == 0) {
                            lbl_8063EBDE &= 0xFE;
                        }
                        if (!fn_80056C4C(lbl_80478408._004[1][0]) ||
                            Pokemon_GetValue(lbl_80478408._004[1][0], MON_DATA_HP, NULL) == 0) {
                            lbl_8063EBDE &= 0xFD;
                        }
                        if (!fn_80056C4C(lbl_80478408._004[0][1]) ||
                            Pokemon_GetValue(lbl_80478408._004[0][1], MON_DATA_HP, NULL) == 0) {
                            lbl_8063EBDE &= 0xFB;
                        }
                        if (!fn_80056C4C(lbl_80478408._004[1][1]) ||
                            Pokemon_GetValue(lbl_80478408._004[1][1], MON_DATA_HP, NULL) == 0) {
                            lbl_8063EBDE &= 0xF7;
                        }
                        break;
                }
            }
            break;
        case 20:
            if (fn_80253DD0(lbl_8040B768[2]) == 3) {
                fn_80253DF0(lbl_8040B768[2], 8, 0);
                lbl_8063EBD4 = 21;
            }
            break;
    }
}

// TODO Name: update for the steps 29 to 35: closes the layout 3, shows a message, or ends the status screen.
void fn_80060B30(f32) {
    switch (lbl_8063EBD4) {
        case 29:
            fn_800583B8();
            fn_800583F4();
            fn_8006F134();
            fn_80253DB0(lbl_8040B768[3], 2, 0);
            lbl_8063EBD4 = 30;
            break;
        case 30: {
            u32 value;
            fn_80253E4C(lbl_8040B768[3], 8, &value);
            if (value != 0) {
                if (fn_80253DD0(lbl_8040B768[3]) == 3) {
                    fn_80253DF0(lbl_8040B768[3], 8, 0);
                    lbl_8063EBD4 = 31;
                }
            } else {
                lbl_8063EBD4 = 31;
            }
            break;
        }
        case 31:
            if (fn_8006F088()) {
                lbl_8063EBD4 = 21;
                lbl_8063EBDE = 250;
            }
            break;
        case 32:
            if (lbl_80478408._0B8 == NULL) {
                const u16 *nickname;
                if (lbl_80478408._064[5] == 0) {
                    nickname = fn_800569EC(lbl_80478408._004[0][lbl_80478408._064[17]]);
                } else {
                    nickname = fn_800569EC(lbl_80478408._004[1][lbl_80478408._064[17]]);
                }
                for (u16 i = 0; i < 0x20; i++) {
                    lbl_8047997C[i] = 0;
                }
                for (u16 i = 0; i < 0x20; i++) {
                    if (nickname[i] == 0 || (nickname[i] == 0xFFFF && nickname[i + 1] == 0xFFFF)) {
                        break;
                    }
                    lbl_8047997C[i] = nickname[i];
                }
                fn_8015C308(29, lbl_8047997C);
                fn_8025009C(lbl_80478408._064[16], 100, 220, 440, 120, -1, 0, 1);
            } else {
                fn_8015C308(16, lbl_80478408._0B8);
                lbl_80478408._064[16] = 0x5089;
                fn_8025009C(lbl_80478408._064[16], 100, 220, 440, 120, -1, 0, 1);
            }
            if (!lbl_80478408._0B4->_0000_24) {
                fn_8015D340(0);
            } else {
                fn_8015D340(static_cast<u8>(lbl_80478408._064[5]));
            }
            lbl_8063EBD4 = 33;
            break;
        case 33:
            if (!fn_802502E4(lbl_80478408._064[16])) {
                lbl_8063EBD4 = 21;
                fn_8015D340(0);
            }
            break;
        case 34:
            fn_800F959C();
            lbl_8063EBD4 = 35;
            lbl_80478408._0B2_0 = 0;
            break;
        case 35: {
            int result = fn_800F95AC();
            if (result >= 0 || result < -2) {
                lbl_8063EBD4 = 21;
            }
            break;
        }
    }
}

// TODO Name: drawing callback of the updates above, and of fn_80060E84.
void fn_80060E04() {
    switch (lbl_8063EBD4) {
        case 3:
        case 7:
        case 11:
        case 12:
        case 18:
        case 24: fn_8005A44C(); break;
    }
}

// TODO Name: sets _064[3]: 0 and 2 for the first and second Pokemon of the player, 1 and 3 for their targets.
void fn_80060E34(u16 arg0) {
    lbl_80478408._064[3] = arg0;
    switch (lbl_80478408._064[3]) {
        case 0: break;
        case 1: lbl_80478408._064[4] = lbl_8063EBDC; break;
        case 2: break;
        case 3: lbl_80478408._064[4] = lbl_8063EBDC; break;
    }
}

// TODO Name: update for the choices 3 and 8, a Pokemon, on the layout 4.
void fn_80060E84(f32) {
    switch (lbl_8063EBD4) {
        case 22:
            fn_80253DF0(lbl_8040B768[4], 8, 1);
            fn_80253DB0(lbl_8040B768[4], 16, 0);
            if (lbl_8063D4B8 != 0) {
                fn_80253DF0(lbl_8040B768[5], 8, 1);
                fn_80253DB0(lbl_8040B768[5], 5, 0);
            }
            lbl_8063EBD4 = 23;
            fn_80060E34(4);
            break;
        case 23:
            if (fn_80253DD0(lbl_8040B768[4]) == 3) {
                fn_800598F8(0, 0);
                u32 count;
                for (count = 0; count < 6; count++) {
                    if (!fn_80056C4C(lbl_80478408._004[0][count])) {
                        break;
                    }
                }
                fn_800599C0(30);
                if (lbl_8063D4B8 != 0) {
                    switch (count) {
                        case 0: lbl_8063EBE0 = 30; break;
                        case 1:
                            fn_800599C8(1, 0, 0, 30, 0, 0);
                            fn_800599C8(30, 0, 1, 0, 0, 0);
                            break;
                        case 2:
                            fn_800599C8(1, 0, 0, 2, 0, 0);
                            fn_800599C8(2, 0, 1, 30, 0, 0);
                            fn_800599C8(30, 0, 2, 0, 0, 0);
                            break;
                        case 3:
                            fn_800599C8(1, 0, 0, 2, 3, 0);
                            fn_800599C8(2, 0, 1, 0, 0, 0);
                            fn_800599C8(3, 1, 0, 30, 0, 0);
                            fn_800599C8(30, 0, 3, 0, 0, 0);
                            break;
                        case 4:
                            fn_800599C8(1, 0, 0, 2, 3, 0);
                            fn_800599C8(2, 0, 1, 0, 4, 0);
                            fn_800599C8(3, 1, 0, 4, 0, 0);
                            fn_800599C8(4, 2, 3, 30, 0, 0);
                            fn_800599C8(30, 0, 4, 0, 0, 0);
                            break;
                        case 5:
                            fn_800599C8(1, 0, 0, 2, 3, 0);
                            fn_800599C8(2, 0, 1, 0, 4, 0);
                            fn_800599C8(3, 1, 0, 4, 5, 0);
                            fn_800599C8(4, 2, 3, 0, 0, 0);
                            fn_800599C8(5, 3, 0, 30, 0, 0);
                            fn_800599C8(30, 0, 5, 0, 0, 0);
                            break;
                        case 6:
                            fn_800599C8(1, 0, 0, 2, 3, 0);
                            fn_800599C8(2, 0, 1, 0, 4, 0);
                            fn_800599C8(3, 1, 0, 4, 5, 0);
                            fn_800599C8(4, 2, 3, 0, 6, 0);
                            fn_800599C8(5, 3, 0, 6, 0, 0);
                            fn_800599C8(6, 4, 5, 30, 0, 0);
                            fn_800599C8(30, 0, 6, 0, 0, 0);
                            break;
                    }
                } else {
                    switch (count) {
                        case 0: lbl_8063EBE0 = 30; break;
                        case 1: fn_800599C8(1, 0, 0, 0, 0, 0); break;
                        case 2:
                            fn_800599C8(1, 0, 0, 2, 0, 0);
                            fn_800599C8(2, 0, 1, 0, 0, 0);
                            break;
                        case 3:
                            fn_800599C8(1, 0, 0, 2, 3, 0);
                            fn_800599C8(2, 0, 1, 0, 0, 0);
                            fn_800599C8(3, 1, 0, 0, 0, 0);
                            break;
                        case 4:
                            fn_800599C8(1, 0, 0, 2, 3, 0);
                            fn_800599C8(2, 0, 1, 0, 4, 0);
                            fn_800599C8(3, 1, 0, 4, 0, 0);
                            fn_800599C8(4, 2, 3, 0, 0, 0);
                            break;
                        case 5:
                            fn_800599C8(1, 0, 0, 2, 3, 0);
                            fn_800599C8(2, 0, 1, 0, 4, 0);
                            fn_800599C8(3, 1, 0, 4, 5, 0);
                            fn_800599C8(4, 2, 3, 0, 0, 0);
                            fn_800599C8(5, 3, 0, 0, 0, 0);
                            break;
                        case 6:
                            fn_800599C8(1, 0, 0, 2, 3, 0);
                            fn_800599C8(2, 0, 1, 0, 4, 0);
                            fn_800599C8(3, 1, 0, 4, 5, 0);
                            fn_800599C8(4, 2, 3, 0, 6, 0);
                            fn_800599C8(5, 3, 0, 6, 0, 0);
                            fn_800599C8(6, 4, 5, 0, 0, 0);
                            break;
                    }
                }
                lbl_8063EBD4 = 24;
            }
            break;
        case 24: {
            u32 result = fn_80059A6C(1, static_cast<u8>(lbl_8063EBE0), 0, 1);
            if (result & 0x80000000) {
                switch (result & 0xFFFF) {
                    case 1:
                        fn_80253DB0(lbl_8040B768[4], 6, 0);
                        fn_80253DB0(lbl_8040B768[5], 6, 0);
                        lbl_8063EBD4 = 27;
                        lbl_80478408._064[1] = 0;
                        break;
                    case 2:
                        fn_80253DB0(lbl_8040B768[4], 7, 0);
                        fn_80253DB0(lbl_8040B768[5], 6, 0);
                        lbl_8063EBD4 = 27;
                        lbl_80478408._064[1] = 1;
                        break;
                    case 3:
                        fn_80253DB0(lbl_8040B768[4], 8, 0);
                        fn_80253DB0(lbl_8040B768[5], 6, 0);
                        lbl_8063EBD4 = 27;
                        lbl_80478408._064[1] = 2;
                        break;
                    case 4:
                        fn_80253DB0(lbl_8040B768[4], 9, 0);
                        fn_80253DB0(lbl_8040B768[5], 6, 0);
                        lbl_8063EBD4 = 27;
                        lbl_80478408._064[1] = 3;
                        break;
                    case 5:
                        fn_80253DB0(lbl_8040B768[4], 10, 0);
                        fn_80253DB0(lbl_8040B768[5], 6, 0);
                        lbl_8063EBD4 = 27;
                        lbl_80478408._064[1] = 4;
                        break;
                    case 6:
                        fn_80253DB0(lbl_8040B768[4], 11, 0);
                        fn_80253DB0(lbl_8040B768[5], 6, 0);
                        lbl_8063EBD4 = 27;
                        lbl_80478408._064[1] = 5;
                        break;
                    case 30:
                    case 0xFFFF:
                        if (lbl_8063D4B8 != 0) {
                            fn_80253DB0(lbl_8040B768[4], 12, 0);
                            fn_80253DB0(lbl_8040B768[5], 1, 0);
                            lbl_8063EBD4 = 25;
                            lbl_8063EBDE = 251;
                        }
                        break;
                }
            } else {
                switch (result) {
                    case 1:
                        fn_80253DB0(lbl_8040B768[4], 0, 0);
                        fn_80253DB0(lbl_8040B768[5], 6, 0);
                        break;
                    case 2:
                        fn_80253DB0(lbl_8040B768[4], 1, 0);
                        fn_80253DB0(lbl_8040B768[5], 6, 0);
                        break;
                    case 3:
                        fn_80253DB0(lbl_8040B768[4], 2, 0);
                        fn_80253DB0(lbl_8040B768[5], 6, 0);
                        break;
                    case 4:
                        fn_80253DB0(lbl_8040B768[4], 3, 0);
                        fn_80253DB0(lbl_8040B768[5], 6, 0);
                        break;
                    case 5:
                        fn_80253DB0(lbl_8040B768[4], 4, 0);
                        fn_80253DB0(lbl_8040B768[5], 6, 0);
                        break;
                    case 6:
                        fn_80253DB0(lbl_8040B768[4], 5, 0);
                        fn_80253DB0(lbl_8040B768[5], 6, 0);
                        break;
                    case 30:
                        fn_80253DB0(lbl_8040B768[4], 12, 0);
                        fn_80253DB0(lbl_8040B768[5], 0, 0);
                        break;
                }
            }
            break;
        }
        case 25:
            if (fn_80253DD0(lbl_8040B768[4]) == 3) {
                fn_80253DB0(lbl_8040B768[3], 2, 0);
                fn_80253DB0(lbl_8040B768[4], 15, 0);
                fn_80253DB0(lbl_8040B768[5], 4, 0);
                lbl_8063EBD4 = 26;
            }
            break;
        case 26:
            if (fn_80253DD0(lbl_8040B768[4]) == 3) {
                fn_80253DF0(lbl_8040B768[3], 8, 0);
                fn_80253DF0(lbl_8040B768[4], 8, 0);
                fn_80253DF0(lbl_8040B768[5], 8, 0);
                lbl_8063EBD4 = 21;
            }
            break;
        case 27:
            if (fn_80253DD0(lbl_8040B768[4]) == 3) {
                fn_80253DB0(lbl_8040B768[3], 2, 0);
                fn_80253DB0(lbl_8040B768[4], 15, 0);
                fn_80253DB0(lbl_8040B768[5], 4, 0);
                lbl_8063EBD4 = 28;
            }
            break;
        case 28:
            if (fn_80253DD0(lbl_8040B768[4]) == 3) {
                fn_80253DF0(lbl_8040B768[3], 8, 0);
                fn_80253DF0(lbl_8040B768[4], 8, 0);
                fn_80253DF0(lbl_8040B768[5], 8, 0);
                fn_800F94E0(lbl_80479964[lbl_80478408._064[1]],
                            lbl_80479964[lbl_80478408._064[0]],
                            lbl_80478408._064[1],
                            fn_80062D74);
                lbl_8063EBD4 = 40;
            }
            break;
        case 40:
            switch (fn_800F95AC()) {
                case -1: break;
                case -2:
                    fn_80253DF0(lbl_8040B768[3], 8, 1);
                    fn_80253DF0(lbl_8040B768[4], 8, 1);
                    fn_80253DB0(lbl_8040B768[3], 0, 0);
                    fn_80253DB0(lbl_8040B768[4], 16, 0);
                    if (lbl_8063D4B8 != 0) {
                        fn_80253DF0(lbl_8040B768[5], 8, 1);
                        fn_80253DB0(lbl_8040B768[5], 5, 0);
                    }
                    lbl_80478408._0B2_0 = 0;
                    lbl_8063EBE0 = lbl_80478408._064[1] + 1;
                    fn_80060E34(4);
                    lbl_8063EBD4 = 23;
                    break;
                default:
                    lbl_8063EBD4 = 21;
                    lbl_8063EBDE = lbl_80478408._064[1];
                    break;
            }
            break;
    }
}

// TODO Name: links the buttons of the moves in mask, and the button 5.
u32 fn_80061B9C(u32 mask) {
    switch (mask) {
        case 1:
            fn_800599C8(1, 0, 0, 5, 0, 0);
            fn_800599C8(5, 0, 1, 0, 0, 0);
            return 1;
        case 3:
            fn_800599C8(1, 0, 0, 2, 0, 0);
            fn_800599C8(2, 0, 1, 5, 0, 0);
            fn_800599C8(5, 0, 2, 0, 0, 0);
            return 1;
        case 7:
            fn_800599C8(1, 0, 0, 2, 3, 0);
            fn_800599C8(2, 0, 1, 5, 0, 0);
            fn_800599C8(3, 1, 0, 5, 0, 0);
            fn_800599C8(5, 0, 2, 0, 0, 0);
            return 1;
        case 15:
            fn_800599C8(1, 0, 0, 2, 3, 0);
            fn_800599C8(2, 0, 1, 5, 4, 0);
            fn_800599C8(3, 1, 0, 4, 0, 0);
            fn_800599C8(4, 2, 3, 5, 0, 0);
            fn_800599C8(5, 0, 4, 0, 0, 0);
            return 1;
    }
    return mask;
}

// TODO Name: links the buttons of the targets that are allowed and not fainted. Returns one of them, or 5.
u32 fn_80061D7C(BOOL arg0, BOOL arg1, BOOL arg2, BOOL arg3) {
    u8 mask = 0;
    if (arg0 && fn_80056C4C(lbl_80478408._004[0][0]) &&
        Pokemon_GetValue(lbl_80478408._004[0][0], MON_DATA_HP, NULL) != 0) {
        mask |= (1 << 0);
    }
    if (arg2 && fn_80056C4C(lbl_80478408._004[0][1]) &&
        Pokemon_GetValue(lbl_80478408._004[0][1], MON_DATA_HP, NULL) != 0) {
        mask |= (1 << 2);
    }
    if (arg1 && fn_80056C4C(lbl_80478408._004[1][0]) &&
        Pokemon_GetValue(lbl_80478408._004[1][0], MON_DATA_HP, NULL) != 0) {
        mask |= (1 << 1);
    }
    if (arg3 && fn_80056C4C(lbl_80478408._004[1][1]) &&
        Pokemon_GetValue(lbl_80478408._004[1][1], MON_DATA_HP, NULL) != 0) {
        mask |= (1 << 3);
    }
    switch (mask) {
        case 1:
            fn_800599C8(1, 0, 0, 5, 0, 0);
            fn_800599C8(5, 0, 1, 0, 0, 0);
            return 1;
        case 2:
            fn_800599C8(2, 0, 0, 5, 0, 0);
            fn_800599C8(5, 0, 2, 0, 0, 0);
            return 2;
        case 3:
            fn_800599C8(1, 0, 0, 2, 0, 0);
            fn_800599C8(2, 0, 1, 5, 0, 0);
            fn_800599C8(5, 0, 2, 0, 0, 0);
            return 2;
        case 4:
            fn_800599C8(3, 0, 0, 5, 0, 0);
            fn_800599C8(5, 0, 3, 0, 0, 0);
            return 3;
        case 5:
            fn_800599C8(1, 0, 0, 5, 3, 0);
            fn_800599C8(3, 1, 0, 5, 0, 0);
            fn_800599C8(5, 0, 1, 0, 0, 0);
            return 1;
        case 6:
            fn_800599C8(2, 0, 3, 5, 3, 0);
            fn_800599C8(3, 2, 0, 5, 0, 0);
            fn_800599C8(5, 0, 2, 0, 0, 0);
            return 2;
        case 7:
            fn_800599C8(1, 0, 0, 2, 3, 0);
            fn_800599C8(2, 0, 1, 5, 0, 0);
            fn_800599C8(3, 1, 0, 5, 0, 0);
            fn_800599C8(5, 0, 2, 0, 0, 0);
            return 2;
        case 8:
            fn_800599C8(4, 0, 0, 5, 0, 0);
            fn_800599C8(5, 0, 4, 0, 0, 0);
            return 4;
        case 9:
            fn_800599C8(1, 0, 0, 4, 4, 0);
            fn_800599C8(4, 1, 1, 5, 0, 0);
            fn_800599C8(5, 0, 4, 0, 0, 0);
            return 4;
        case 10:
            fn_800599C8(2, 0, 0, 5, 4, 0);
            fn_800599C8(4, 2, 0, 5, 0, 0);
            fn_800599C8(5, 0, 2, 0, 0, 0);
            return 2;
        case 11:
            fn_800599C8(1, 0, 0, 2, 4, 0);
            fn_800599C8(2, 0, 1, 5, 4, 0);
            fn_800599C8(4, 2, 1, 5, 0, 0);
            fn_800599C8(5, 0, 4, 0, 0, 0);
            return 2;
        case 12:
            fn_800599C8(3, 0, 0, 4, 0, 0);
            fn_800599C8(4, 0, 3, 5, 0, 0);
            fn_800599C8(5, 0, 4, 0, 0, 0);
            return 4;
        case 13:
            fn_800599C8(1, 0, 0, 4, 3, 0);
            fn_800599C8(3, 1, 0, 4, 0, 0);
            fn_800599C8(4, 0, 3, 5, 0, 0);
            fn_800599C8(5, 0, 4, 0, 0, 0);
            return 4;
        case 14:
            fn_800599C8(2, 0, 3, 5, 4, 0);
            fn_800599C8(3, 2, 0, 4, 0, 0);
            fn_800599C8(4, 2, 3, 5, 0, 0);
            fn_800599C8(5, 0, 4, 0, 0, 0);
            return 2;
        case 15:
            fn_800599C8(1, 0, 0, 2, 3, 0);
            fn_800599C8(2, 0, 1, 5, 4, 0);
            fn_800599C8(3, 1, 0, 4, 0, 0);
            fn_800599C8(4, 2, 3, 5, 0, 0);
            fn_800599C8(5, 0, 4, 0, 0, 0);
            return 2;
        case 0:
        default: fn_800599C8(5, 0, 5, 0, 0, 0); return 5;
    }
}

// TODO Name: copies the parties of the battle to lbl_804784C4. With arg0, the fighting Pokemon keep their moves and PP.
void fn_80062494(BOOL arg0) {
    BattleSystem *battleSystem;
    u8 i;
    u8 battlerCount = fn_803AC78C();
    if (arg0) {
        if (battlerCount == 2) {
            if (lbl_80478408._0B4->_0008 == 2) {
                fn_80062AC8(0, fn_803C91C0(0, 0), 0);
                fn_80062AC8(0, fn_803C91C0(1, 0), 1);
                for (i = 1; i < 6; i++) {
                    fn_8006296C(i, fn_803C91C0(0, i), 0);
                    fn_8006296C(i, fn_803C91C0(1, i), 1);
                    battleSystem = fn_803AC828();
                    *reinterpret_cast<Unk80062A7C *>(lbl_80478408._004[2][i]) =
                        *reinterpret_cast<Unk80062A7C *>(BattleSystem_GetPartyPokemon(battleSystem, 2, 0));
                    battleSystem = fn_803AC828();
                    *reinterpret_cast<Unk80062A7C *>(lbl_80478408._004[3][i]) =
                        *reinterpret_cast<Unk80062A7C *>(BattleSystem_GetPartyPokemon(battleSystem, 3, 0));
                }
            } else {
                fn_80062AC8(0, fn_803C91C0(0, 0), 0);
                fn_80062AC8(0, fn_803C91C0(1, 0), 1);
                fn_80062AC8(1, fn_803C91C0(0, 1), 0);
                fn_80062AC8(1, fn_803C91C0(1, 1), 1);
                for (i = 2; i < 6; i++) {
                    fn_8006296C(i, fn_803C91C0(0, i), 0);
                    fn_8006296C(i, fn_803C91C0(1, i), 1);
                    battleSystem = fn_803AC828();
                    *reinterpret_cast<Unk80062A7C *>(lbl_80478408._004[2][i]) =
                        *reinterpret_cast<Unk80062A7C *>(BattleSystem_GetPartyPokemon(battleSystem, 2, 0));
                    battleSystem = fn_803AC828();
                    *reinterpret_cast<Unk80062A7C *>(lbl_80478408._004[3][i]) =
                        *reinterpret_cast<Unk80062A7C *>(BattleSystem_GetPartyPokemon(battleSystem, 3, 0));
                }
            }
        } else {
            fn_80062AC8(0, fn_803C91C0(0, 0), 0);
            fn_80062AC8(0, fn_803C91C0(2, 0), 2);
            fn_80062AC8(0, fn_803C91C0(1, 0), 1);
            fn_80062AC8(0, fn_803C91C0(3, 0), 3);
            for (i = 1; i < 6; i++) {
                fn_8006296C(i, fn_803C91C0(0, i), 0);
                fn_8006296C(i, fn_803C91C0(2, i), 2);
                fn_8006296C(i, fn_803C91C0(1, i), 1);
                fn_8006296C(i, fn_803C91C0(3, i), 3);
            }
        }
        battleSystem = fn_803AC828();
        for (i = 0; i < 6; i++) {
            lbl_80479964[i] = BattleSystem_GetPartyPokemon(battleSystem, 0, fn_803C91C0(0, i));
        }
    } else if (battlerCount == 2) {
        for (i = 0; i < 6; i++) {
            fn_8006296C(i, fn_803C91C0(0, i), 0);
            fn_8006296C(i, fn_803C91C0(1, i), 1);
            battleSystem = fn_803AC828();
            *reinterpret_cast<Unk80062A7C *>(lbl_80478408._004[2][i]) =
                *reinterpret_cast<Unk80062A7C *>(BattleSystem_GetPartyPokemon(battleSystem, 2, 0));
            battleSystem = fn_803AC828();
            *reinterpret_cast<Unk80062A7C *>(lbl_80478408._004[3][i]) =
                *reinterpret_cast<Unk80062A7C *>(BattleSystem_GetPartyPokemon(battleSystem, 3, 0));
        }
    } else {
        for (i = 0; i < 6; i++) {
            fn_8006296C(i, fn_803C91C0(0, i), 0);
            fn_8006296C(i, fn_803C91C0(2, i), 2);
            fn_8006296C(i, fn_803C91C0(1, i), 1);
            fn_8006296C(i, fn_803C91C0(3, i), 3);
        }
    }
}

// TODO Name: copies a Pokemon of the party of battler.
void fn_8006296C(u8 index, u8 slot, int battler) {
    BattleSystem *battleSystem = fn_803AC828();
    switch (battler) {
        case 0:
            *reinterpret_cast<Unk80062A7C *>(lbl_80478408._004[0][index]) =
                *reinterpret_cast<Unk80062A7C *>(BattleSystem_GetPartyPokemon(battleSystem, battler, slot));
            break;
        case 1:
            *reinterpret_cast<Unk80062A7C *>(lbl_80478408._004[1][index]) =
                *reinterpret_cast<Unk80062A7C *>(BattleSystem_GetPartyPokemon(battleSystem, battler, slot));
            break;
        case 2:
            *reinterpret_cast<Unk80062A7C *>(lbl_80478408._004[2][index]) =
                *reinterpret_cast<Unk80062A7C *>(BattleSystem_GetPartyPokemon(battleSystem, battler, slot));
            break;
        case 3:
            *reinterpret_cast<Unk80062A7C *>(lbl_80478408._004[3][index]) =
                *reinterpret_cast<Unk80062A7C *>(BattleSystem_GetPartyPokemon(battleSystem, battler, slot));
            break;
    }
}

Unk80062A7C &Unk80062A7C::operator=(const Unk80062A7C &source) {
    _00 = source._00;
    _88 = source._88;
    return *this;
}

// TODO Name: copies a Pokemon as fn_8006296C, with the moves and PP that it has in the battle.
void fn_80062AC8(u8 index, u8 slot, int side) {
    BattleSystem *battleSystem = fn_803AC828();
    BattleContext *battleContext = BattleSystem_GetBattleContext(battleSystem);
    Pokemon *mon;
    switch (side) {
        case 0:
            mon = lbl_80478408._004[0][index];
            *reinterpret_cast<Unk80062A7C *>(mon) =
                *reinterpret_cast<Unk80062A7C *>(BattleSystem_GetPartyPokemon(battleSystem, side, slot));
            if (index == 0) {
                side = 0;
            } else {
                side = 2;
            }
            break;
        case 1:
            mon = lbl_80478408._004[1][index];
            *reinterpret_cast<Unk80062A7C *>(mon) =
                *reinterpret_cast<Unk80062A7C *>(BattleSystem_GetPartyPokemon(battleSystem, side, slot));
            if (index == 0) {
                side = 1;
            } else {
                side = 3;
            }
            break;
        case 2:
            mon = lbl_80478408._004[2][index];
            *reinterpret_cast<Unk80062A7C *>(mon) =
                *reinterpret_cast<Unk80062A7C *>(BattleSystem_GetPartyPokemon(battleSystem, side, slot));
            side = 2;
            break;
        case 3:
            mon = lbl_80478408._004[3][index];
            *reinterpret_cast<Unk80062A7C *>(mon) =
                *reinterpret_cast<Unk80062A7C *>(BattleSystem_GetPartyPokemon(battleSystem, side, slot));
            side = 3;
            break;
    }
    u32 value;
    value = BattleMon_Get(battleContext, side, BATTLEMON_MOVE_1, NULL);
    Pokemon_SetValue(mon, MON_DATA_MOVE1, &value);
    value = BattleMon_Get(battleContext, side, BATTLEMON_MOVE_2, NULL);
    Pokemon_SetValue(mon, MON_DATA_MOVE2, &value);
    value = BattleMon_Get(battleContext, side, BATTLEMON_MOVE_3, NULL);
    Pokemon_SetValue(mon, MON_DATA_MOVE3, &value);
    value = BattleMon_Get(battleContext, side, BATTLEMON_MOVE_4, NULL);
    Pokemon_SetValue(mon, MON_DATA_MOVE4, &value);
    value = BattleMon_Get(battleContext, side, BATTLEMON_CUR_PP_1, NULL);
    Pokemon_SetValue(mon, MON_DATA_MOVE1_PP, &value);
    value = BattleMon_Get(battleContext, side, BATTLEMON_CUR_PP_2, NULL);
    Pokemon_SetValue(mon, MON_DATA_MOVE2_PP, &value);
    value = BattleMon_Get(battleContext, side, BATTLEMON_CUR_PP_3, NULL);
    Pokemon_SetValue(mon, MON_DATA_MOVE3_PP, &value);
    value = BattleMon_Get(battleContext, side, BATTLEMON_CUR_PP_4, NULL);
    Pokemon_SetValue(mon, MON_DATA_MOVE4_PP, &value);
}

// TODO Name: callback of the status screen. 0 gives the previous Pokemon of the party, 1 the next one, -1 chooses
// the shown Pokemon, -2 tells whether the screen can go on.
Pokemon *fn_80062D74(Pokemon *mon, u32 *index, s32 arg2) {
    switch (arg2) {
        case 0:
            for (u32 i = 0; i < 6; i++) {
                if (lbl_80478408._064[1] == 0) {
                    lbl_80478408._064[1] = 6;
                }
                lbl_80478408._064[1]--;
                if (fn_80056C4C(lbl_80478408._004[0][lbl_80478408._064[1]])) {
                    break;
                }
            }
            *index = lbl_80478408._064[1];
            return lbl_80479964[lbl_80478408._064[1]];
        case 1:
            for (u32 i = 0; i < 6; i++) {
                lbl_80478408._064[1]++;
                if (lbl_80478408._064[1] == 6) {
                    lbl_80478408._064[1] = 0;
                }
                if (fn_80056C4C(lbl_80478408._004[0][lbl_80478408._064[1]])) {
                    break;
                }
            }
            *index = lbl_80478408._064[1];
            return lbl_80479964[lbl_80478408._064[1]];
        case -2:
            if (lbl_8063EBD4 == 40) {
                return mon;
            }
            return NULL;
        case -1:
            lbl_8063EBD4 = 21;
            lbl_80478408._0B2_0 = 1;
            lbl_8063EBDE = lbl_80478408._064[1];
            return NULL;
    }
    return NULL;
}

// TODO Name: update for the choices 13 to 15, on the layout 6. _064[30] is its step.
void fn_80062F08(f32) {
    switch (lbl_80478408._064[30]) {
        case 37:
            fn_80253DF0(lbl_8040B768[6], 8, 1);
            fn_80253DB0(lbl_8040B768[6], 2, 0);
            lbl_80478408._064[30] = 38;
            break;
        case 38:
            if (fn_80253DD0(lbl_8040B768[6]) == 3) {
                fn_80253DB0(lbl_8040B768[6], 0, 0);
            }
            fn_80062494(1);
            break;
        case 39:
            fn_80253DF0(lbl_8040B768[3], 8, 0);
            fn_80253DF0(lbl_8040B768[6], 8, 0);
            break;
    }
}

// TODO Name: drawing callback of fn_80062F08.
void fn_80062FF8() {}

// TODO Name: update for the choices 16 and 20: waits, then asks for the floor 2801 or 2802.
void fn_80062FFC(f32) {
    switch (lbl_80478408._064[27]) {
        case 1:
            lbl_8063EC30 = fn_8015F7A0();
            lbl_80478408._064[27]++;
            break;
        case 2:
            if (fn_8015F7A0() - lbl_8063EC30 >= 5.0) {
                lbl_80478408._064[27]++;
            }
            break;
        case 3:
            fn_80056274();
            lbl_80478408._064[27]++;
            break;
        case 4:
            if (fn_800562F8()) {
                lbl_80478408._064[27]++;
                if (lbl_80478408._0B4->_000c == 2) {
                    fn_80162940(82, 3, TRUE);
                    lbl_8063F640->fn_802267A8(2801);
                } else {
                    switch (static_cast<s32>(fn_80162A90(616))) {
                        case 0:
                            fn_80162940(606, 7, TRUE);
                            fn_8016532C();
                            break;
                        case 1:
                            fn_80162940(606, 12, TRUE);
                            fn_8016532C();
                            break;
                    }
                    lbl_8063F640->fn_802267A8(2802);
                }
            }
            break;
    }
}

// TODO Name: drawing callback of fn_80062FFC: shows a message.
void fn_8006314C() {
    switch (lbl_80478408._064[27]) {
        case 2:
            if (lbl_80478408._0B4->_000c == 3) {
                fn_8015C4F4(1, 0x3068);
            } else {
                fn_8015C4F4(1, 0x52FE);
            }
            break;
    }
}

// TODO Name: first callback of the layout 6: moves it when there are two players.
void fn_8006318C(s16 handle) {
    if (lbl_80478408._064[28] == 2) {
        fn_80253E10(handle, 4, -72.0f);
    }
}

// TODO Name: element callback of the layout 6: shows the players that are in _064[20], by whether they are in _064[29].
void fn_800631B0(s16 handle, Unk8025402C *element) {
    int id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 3: fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8006A7B0(3))); break;
        case 7: fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8006A7B0(4))); break;
        case 1: fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8006A7B0(5))); break;
        case 5: fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8006A7B0(6))); break;
    }
    switch (id) {
        case 3:
        case 7:
            if (!(lbl_80478408._064[20] & (1 << 0))) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 1:
        case 5:
            if (!(lbl_80478408._064[20] & (1 << 1))) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 2:
        case 6:
            if (!(lbl_80478408._064[20] & (1 << 2))) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0:
        case 4:
            if (!(lbl_80478408._064[20] & (1 << 3))) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
    }
    switch (id) {
        case 3:
            if (lbl_80478408._064[29] & (1 << 0)) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 1:
            if (lbl_80478408._064[29] & (1 << 1)) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 2:
            if ((lbl_80478408._064[29] & (1 << 2)) || lbl_80478408._064[28] == 2) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0:
            if ((lbl_80478408._064[29] & (1 << 3)) || lbl_80478408._064[28] == 2) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 7:
            if (!(lbl_80478408._064[29] & (1 << 0))) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 5:
            if (!(lbl_80478408._064[29] & (1 << 1))) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 6:
            if (!(lbl_80478408._064[29] & (1 << 2)) || lbl_80478408._064[28] == 2) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 4:
            if (!(lbl_80478408._064[29] & (1 << 3)) || lbl_80478408._064[28] == 2) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
    }
}

// TODO Name: other element callback of the layout 6.
void fn_80063510(s16, Unk802540F8 *) {}

static inline void moveLayout(s16 handle, f32 position) {
    if (lbl_80478408._064[5] == 0) {
        fn_80253E10(handle, 3, 0.0f);
    } else {
        fn_80253E10(handle, 3, position);
    }
}

// TODO Name: first callback of the layout 16: changes the page every 3 seconds.
void fn_80063514(s16 handle) {
    f64 time = fn_8015F7A0();
    lbl_8063EBF0 = time - lbl_8063EBE8;
    if (lbl_8063EBF0 >= 3.0) {
        lbl_8063EBE8 = time;
        lbl_8063EBF8 = !lbl_8063EBF8;
    }
    moveLayout(handle, -410.0f);
}

// TODO Name: element callback of the layout 16, the Pokemon of the other player.
void fn_800635A8(s16 handle, Unk8025402C *element) {
    int id;
    fn_80253E8C(handle, element, 3, &id);
    Pokemon *mon0;
    Pokemon *mon1;
    if (lbl_80478408._064[5] == 0) {
        mon0 = lbl_80478408._004[1][0];
        mon1 = lbl_80478408._004[1][1];
    } else {
        mon0 = lbl_80478408._004[0][0];
        mon1 = lbl_80478408._004[0][1];
    }
    if (lbl_80478408._0B4->_0008 == 2) {
        switch (id) {
            case 15:
            case 16:
            case 17:
            case 18:
            case 19:
            case 20:
            case 21:
            case 22:
            case 23:
            case 24:
            case 25: fn_80253EB4(handle, element, 1, 0); return;
        }
    }
    switch (id) {
        case 9:
            if (lbl_80478408._064[5] == 0) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 7:
            if (lbl_80478408._064[5] != 0) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 10:
            if (lbl_80478408._064[5] != 0) {
                fn_80253EB4(handle, element, 2, 0x3116);
            }
            break;
        case 8:
            if (lbl_80478408._064[5] == 0) {
                fn_80253EB4(handle, element, 2, 0x3117);
            }
            break;
        case 2:
            if (lbl_8063EBF8) {
                fn_80253EB4(handle, element, 1, 0);
                break;
            }
            if (!fn_80056C4C(mon0) || Pokemon_GetValue(mon0, MON_DATA_HP, NULL) == 0) {
                fn_80253EB4(handle, element, 1, 0);
                break;
            }
            fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(lbl_8041BFE0[fn_80056F34(mon0, 0)])));
            break;
        case 3:
            if (lbl_8063EBF8) {
                fn_80253EB4(handle, element, 1, 0);
                break;
            }
            if (!fn_80056C4C(mon0) || Pokemon_GetValue(mon0, MON_DATA_HP, NULL) == 0) {
                fn_80253EB4(handle, element, 1, 0);
                break;
            }
            if (fn_80056F34(mon0, 0) != fn_80056F34(mon0, 1)) {
                fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(lbl_8041BFE0[fn_80056F34(mon0, 1)])));
            }
            break;
        case 17:
            if (lbl_8063EBF8) {
                fn_80253EB4(handle, element, 1, 0);
                break;
            }
            if (!fn_80056C4C(mon1) || Pokemon_GetValue(mon1, MON_DATA_HP, NULL) == 0) {
                fn_80253EB4(handle, element, 1, 0);
                break;
            }
            fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(lbl_8041BFE0[fn_80056F34(mon1, 0)])));
            break;
        case 18:
            if (lbl_8063EBF8) {
                fn_80253EB4(handle, element, 1, 0);
                break;
            }
            if (!fn_80056C4C(mon1) || Pokemon_GetValue(mon1, MON_DATA_HP, NULL) == 0) {
                fn_80253EB4(handle, element, 1, 0);
                break;
            }
            if (fn_80056F34(mon1, 0) != fn_80056F34(mon1, 1)) {
                fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(lbl_8041BFE0[fn_80056F34(mon1, 1)])));
            }
            break;
        case 4:
            if (lbl_8063EBF8) {
                fn_80253EB4(handle, element, 1, 0);
                break;
            }
            if (!fn_80056C4C(mon0) || Pokemon_GetValue(mon0, MON_DATA_HP, NULL) == 0) {
                fn_80253EB4(handle, element, 1, 0);
            }
            if (Pokemon_GetValue(mon0, MON_DATA_HELD_ITEM, NULL) == 0) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 19:
            if (lbl_8063EBF8) {
                fn_80253EB4(handle, element, 1, 0);
                break;
            }
            if (!fn_80056C4C(mon1) || Pokemon_GetValue(mon1, MON_DATA_HP, NULL) == 0) {
                fn_80253EB4(handle, element, 1, 0);
            }
            if (Pokemon_GetValue(mon1, MON_DATA_HELD_ITEM, NULL) == 0) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 5:
        case 6:
        case 20:
        case 21:
            if (lbl_8063EBF8) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 11:
        case 12:
        case 13:
        case 14:
        case 22:
        case 23:
        case 24:
        case 25:
            if (!lbl_8063EBF8) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
    }
}

// TODO Name: other element callback of the layout 16.
void fn_80063B20(s16 handle, Unk802540F8 *element) {
    int id;
    fn_80253EDC(handle, element, 3, &id);
    if (lbl_80478408._0B4->_0008 == 2) {
        switch (id) {
            case 15:
            case 16:
            case 17:
            case 18:
            case 19:
            case 20:
            case 21:
            case 22:
            case 23:
            case 24:
            case 25: return;
        }
    }
    switch (id) {
        case 4:
        case 19:
            element->_38[0] -= 1.0f;
            element->_38[1] -= 1.0f;
            element->_38[2] -= 1.0f;
            element->_38[3] -= 1.0f;
            element->_38[4] += 3.0f;
            element->_38[5] += 3.0f;
            element->_38[6] += 3.0f;
            element->_38[7] += 3.0f;
            break;
    }
    switch (id) {
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
            if (lbl_8063EBF8) {
                return;
            }
            break;
        case 11:
        case 12:
        case 13:
        case 14:
        case 22:
        case 23:
        case 24:
        case 25:
            if (!lbl_8063EBF8) {
                return;
            }
            break;
    }
    Pokemon *mon0;
    Pokemon *mon1;
    if (lbl_80478408._064[5] == 0) {
        mon0 = lbl_80478408._004[1][0];
        mon1 = lbl_80478408._004[1][1];
    } else {
        mon0 = lbl_80478408._004[0][0];
        mon1 = lbl_80478408._004[0][1];
    }
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 6, &quad);
    u32 color = element->_0c._5 | 0xFFFFFF00;
    s32 x = quad._00[0];
    s32 y = quad._10[0];
    s32 width = quad._00[1] - quad._00[0];
    s32 height = quad._10[2] - quad._10[0];
    switch (id) {
        case 1:
            if (fn_80056C4C(mon0) && Pokemon_GetValue(mon0, MON_DATA_HP, NULL) != 0) {
                fn_8015C308(21, fn_800569EC(mon0));
                fn_80250134(0x3125, x, y, width, height, color);
                x += static_cast<u16>(fn_80250398(0x3125, 1, 0));
                fn_80250134(fn_8006A750(fn_80056B18(mon0)), x, y, width, height, color);
            }
            break;
        case 16:
            if (fn_80056C4C(mon1) && Pokemon_GetValue(mon1, MON_DATA_HP, NULL) != 0) {
                fn_8015C308(21, fn_800569EC(mon1));
                fn_80250134(0x3125, x, y, width, height, color);
                x += static_cast<u16>(fn_80250398(0x3125, 1, 0));
                fn_80250134(fn_8006A750(fn_80056B18(mon1)), x, y, width, height, color);
            }
            break;
        case 11:
            if (fn_80056C4C(mon0) && Pokemon_GetValue(mon0, MON_DATA_HP, NULL) != 0 &&
                Pokemon_GetValue(mon0, MON_DATA_MOVE1, NULL) != 0) {
                fn_8015C308(
                    14,
                    fn_802502F4(lbl_8063CE34.moveData.fn_80392D40(Pokemon_GetValue(mon0, MON_DATA_MOVE1, NULL))));
                fn_80250134(0x3128, x, y, width, height, color);
            }
            break;
        case 12:
            if (fn_80056C4C(mon0) && Pokemon_GetValue(mon0, MON_DATA_HP, NULL) != 0 &&
                Pokemon_GetValue(mon0, MON_DATA_MOVE2, NULL) != 0) {
                fn_8015C308(
                    14,
                    fn_802502F4(lbl_8063CE34.moveData.fn_80392D40(Pokemon_GetValue(mon0, MON_DATA_MOVE2, NULL))));
                fn_80250134(0x3128, x, y, width, height, color);
            }
            break;
        case 13:
            if (fn_80056C4C(mon0) && Pokemon_GetValue(mon0, MON_DATA_HP, NULL) != 0 &&
                Pokemon_GetValue(mon0, MON_DATA_MOVE3, NULL) != 0) {
                fn_8015C308(
                    14,
                    fn_802502F4(lbl_8063CE34.moveData.fn_80392D40(Pokemon_GetValue(mon0, MON_DATA_MOVE3, NULL))));
                fn_80250134(0x3128, x, y, width, height, color);
            }
            break;
        case 14:
            if (fn_80056C4C(mon0) && Pokemon_GetValue(mon0, MON_DATA_HP, NULL) != 0 &&
                Pokemon_GetValue(mon0, MON_DATA_MOVE4, NULL) != 0) {
                fn_8015C308(
                    14,
                    fn_802502F4(lbl_8063CE34.moveData.fn_80392D40(Pokemon_GetValue(mon0, MON_DATA_MOVE4, NULL))));
                fn_80250134(0x3128, x, y, width, height, color);
            }
            break;
        case 22:
            if (fn_80056C4C(mon1) && Pokemon_GetValue(mon1, MON_DATA_HP, NULL) != 0 &&
                Pokemon_GetValue(mon1, MON_DATA_MOVE1, NULL) != 0) {
                fn_8015C308(
                    14,
                    fn_802502F4(lbl_8063CE34.moveData.fn_80392D40(Pokemon_GetValue(mon1, MON_DATA_MOVE1, NULL))));
                fn_80250134(0x3128, x, y, width, height, color);
            }
            break;
        case 23:
            if (fn_80056C4C(mon1) && Pokemon_GetValue(mon1, MON_DATA_HP, NULL) != 0 &&
                Pokemon_GetValue(mon1, MON_DATA_MOVE2, NULL) != 0) {
                fn_8015C308(
                    14,
                    fn_802502F4(lbl_8063CE34.moveData.fn_80392D40(Pokemon_GetValue(mon1, MON_DATA_MOVE2, NULL))));
                fn_80250134(0x3128, x, y, width, height, color);
            }
            break;
        case 24:
            if (fn_80056C4C(mon1) && Pokemon_GetValue(mon1, MON_DATA_HP, NULL) != 0 &&
                Pokemon_GetValue(mon1, MON_DATA_MOVE3, NULL) != 0) {
                fn_8015C308(
                    14,
                    fn_802502F4(lbl_8063CE34.moveData.fn_80392D40(Pokemon_GetValue(mon1, MON_DATA_MOVE3, NULL))));
                fn_80250134(0x3128, x, y, width, height, color);
            }
            break;
        case 25:
            if (fn_80056C4C(mon1) && Pokemon_GetValue(mon1, MON_DATA_HP, NULL) != 0 &&
                Pokemon_GetValue(mon1, MON_DATA_MOVE4, NULL) != 0) {
                fn_8015C308(
                    14,
                    fn_802502F4(lbl_8063CE34.moveData.fn_80392D40(Pokemon_GetValue(mon1, MON_DATA_MOVE4, NULL))));
                fn_80250134(0x3128, x, y, width, height, color);
            }
            break;
        case 6:
            if (fn_80056C4C(mon0) && Pokemon_GetValue(mon0, MON_DATA_HP, NULL) != 0) {
                fn_8015C308(14,
                            fn_802502F4(lbl_8063CE34._20.fn_8039038C(Pokemon_GetValue(mon0, MON_DATA_ABILITY, NULL))));
                fn_80250134(0x3129, x, y, width, height, color);
            }
            break;
        case 21:
            if (fn_80056C4C(mon1) && Pokemon_GetValue(mon1, MON_DATA_HP, NULL) != 0) {
                fn_8015C308(14,
                            fn_802502F4(lbl_8063CE34._20.fn_8039038C(Pokemon_GetValue(mon1, MON_DATA_ABILITY, NULL))));
                fn_80250134(0x3129, x, y, width, height, color);
            }
            break;
        case 5:
            if (fn_80056C4C(mon0) && Pokemon_GetValue(mon0, MON_DATA_HP, NULL) != 0 &&
                Pokemon_GetValue(mon0, MON_DATA_HELD_ITEM, NULL) != 0) {
                fn_8015C308(
                    14,
                    fn_802502F4(lbl_8063CE34.itemData.fn_803900EC(Pokemon_GetValue(mon0, MON_DATA_HELD_ITEM, NULL))));
                fn_80250134(0x312A, x, y, width, height, color);
            }
            break;
        case 20:
            if (fn_80056C4C(mon1) && Pokemon_GetValue(mon1, MON_DATA_HP, NULL) != 0 &&
                Pokemon_GetValue(mon1, MON_DATA_HELD_ITEM, NULL) != 0) {
                fn_8015C308(
                    14,
                    fn_802502F4(lbl_8063CE34.itemData.fn_803900EC(Pokemon_GetValue(mon1, MON_DATA_HELD_ITEM, NULL))));
                fn_80250134(0x312A, x, y, width, height, color);
            }
            break;
    }
}

// TODO Name: first callback of the layout 17.
void fn_80064558(s16) {}

// TODO Name: element callback of the layout 17.
void fn_8006455C(s16 handle, Unk8025402C *element) {
    int id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13: {
            u32 value;
            fn_80253E4C(lbl_8040B768[19], 8, &value);
            if (value == 0) {
                fn_80253EB4(handle, element, 1, 0);
                return;
            }
            break;
        }
        case 1: {
            u32 value;
            fn_80253E4C(lbl_8040B768[19], 8, &value);
            if (value != 0) {
                fn_80253EB4(handle, element, 1, 0);
                return;
            }
            break;
        }
    }
    if (lbl_8063D4B8 == 0) {
        switch (id) {
            case 6:
            case 8:
            case 10:
            case 12: fn_80253EB4(handle, element, 1, 0); return;
        }
    }
    switch (id) {
        case 6:
        case 7:
            if (lbl_80478408._064[5] != 0) {
                fn_80253EB4(handle, element, 1, 0);
                return;
            }
            break;
        case 10:
        case 11:
            if (lbl_80478408._064[5] == 0) {
                fn_80253EB4(handle, element, 1, 0);
                return;
            }
            break;
    }
    switch (id) {
        case 1: {
            u32 message = 0;
            switch (lbl_80478408._064[3]) {
                case 0: message = 0x2ECB; break;
                case 1: break;
                case 2: message = 0x2ECB; break;
            }
            u32 value;
            fn_80253E4C(lbl_8040B768[10], 8, &value);
            if (value != 0) {
                message = 0x2ED8;
            }
            fn_80253EB4(handle, element, 2, message);
            break;
        }
        case 2:
            if (lbl_80478408._064[5] != 0) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 4:
            if (lbl_80478408._064[5] == 0) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 3:
            if (lbl_80478408._064[5] == 0) {
                fn_80253EB4(handle, element, 2, 0x3116);
            }
            break;
        case 5:
            if (lbl_80478408._064[5] != 0) {
                fn_80253EB4(handle, element, 2, 0x3117);
            }
            break;
        case 8:
            if (lbl_80478408._064[5] == 0) {
                fn_80253EB4(handle, element, 2, 0x3123);
            }
            break;
        case 9:
            if (lbl_80478408._064[5] == 0) {
                fn_80253EB4(handle, element, 2, 0x3124);
            }
            break;
        case 12:
            if (lbl_80478408._064[5] != 0) {
                fn_80253EB4(handle, element, 2, 0x3123);
            }
            break;
        case 13:
            if (lbl_80478408._064[5] != 0) {
                fn_80253EB4(handle, element, 2, 0x3124);
            }
            break;
    }
}

// TODO Name: other element callback of the layout 17: gives the name of the Pokemon that chooses to its text.
void fn_80064900(s16 handle, Unk802540F8 *element) {
    Pokemon *mon0;
    Pokemon *mon1;
    if (lbl_80478408._064[5] == 0) {
        mon0 = lbl_80478408._004[0][0];
        mon1 = lbl_80478408._004[0][1];
    } else {
        mon0 = lbl_80478408._004[1][0];
        mon1 = lbl_80478408._004[1][1];
    }
    int id;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 1:
            switch (lbl_80478408._064[3]) {
                case 0: fn_8015C308(21, fn_800569EC(mon0)); break;
                case 1: break;
                case 2: fn_8015C308(21, fn_800569EC(mon1)); break;
            }
            break;
    }
}

// TODO Name: first callback of the layout 18: changes the page every 3 seconds.
void fn_800649CC(s16) {
    f64 time = fn_8015F7A0();
    lbl_8063EC08 = time - lbl_8063EC00;
    if (lbl_8063EC08 >= 3.0) {
        lbl_8063EC00 = time;
        lbl_8063EC10 = !lbl_8063EC10;
    }
}

// TODO Name: element callback of the layout 18.
void fn_80064A1C(s16 handle, Unk8025402C *element) {
    int id;
    fn_80253E8C(handle, element, 3, &id);
    Pokemon *mon0;
    Pokemon *mon1;
    Pokemon *mon2;
    Pokemon *mon3;
    Pokemon *mon4;
    Pokemon *mon5;
    if (lbl_80478408._064[5] == 0) {
        mon0 = lbl_80478408._004[0][0];
        mon1 = lbl_80478408._004[0][1];
        mon2 = lbl_80478408._004[0][2];
        mon3 = lbl_80478408._004[0][3];
        mon4 = lbl_80478408._004[0][4];
        mon5 = lbl_80478408._004[0][5];
    } else {
        mon0 = lbl_80478408._004[1][0];
        mon1 = lbl_80478408._004[1][1];
        mon2 = lbl_80478408._004[1][2];
        mon3 = lbl_80478408._004[1][3];
        mon4 = lbl_80478408._004[1][4];
        mon5 = lbl_80478408._004[1][5];
    }
    switch (id) {
        case 2:
            if (lbl_8063EC10) {
                fn_80253EB4(handle, element, 1, 0);
                break;
            }
            if (!fn_80056C4C(mon0)) {
                fn_80253EB4(handle, element, 1, 0);
                break;
            }
            fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(lbl_8041BFE0[fn_80056F34(mon0, 0)])));
            break;
        case 3:
            if (lbl_8063EC10) {
                fn_80253EB4(handle, element, 1, 0);
                break;
            }
            if (!fn_80056C4C(mon0)) {
                fn_80253EB4(handle, element, 1, 0);
                break;
            }
            if (fn_80056F34(mon0, 0) != fn_80056F34(mon0, 1)) {
                fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(lbl_8041BFE0[fn_80056F34(mon0, 1)])));
            }
            break;
        case 13:
            if (lbl_8063EC10) {
                fn_80253EB4(handle, element, 1, 0);
                break;
            }
            if (!fn_80056C4C(mon1)) {
                fn_80253EB4(handle, element, 1, 0);
                break;
            }
            fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(lbl_8041BFE0[fn_80056F34(mon1, 0)])));
            break;
        case 14:
            if (lbl_8063EC10) {
                fn_80253EB4(handle, element, 1, 0);
                break;
            }
            if (!fn_80056C4C(mon1)) {
                fn_80253EB4(handle, element, 1, 0);
                break;
            }
            if (fn_80056F34(mon1, 0) != fn_80056F34(mon1, 1)) {
                fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(lbl_8041BFE0[fn_80056F34(mon1, 1)])));
            }
            break;
        case 24:
            if (lbl_8063EC10) {
                fn_80253EB4(handle, element, 1, 0);
                break;
            }
            if (!fn_80056C4C(mon2)) {
                fn_80253EB4(handle, element, 1, 0);
                break;
            }
            fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(lbl_8041BFE0[fn_80056F34(mon2, 0)])));
            break;
        case 25:
            if (lbl_8063EC10) {
                fn_80253EB4(handle, element, 1, 0);
                break;
            }
            if (!fn_80056C4C(mon2)) {
                fn_80253EB4(handle, element, 1, 0);
                break;
            }
            if (fn_80056F34(mon2, 0) != fn_80056F34(mon2, 1)) {
                fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(lbl_8041BFE0[fn_80056F34(mon2, 1)])));
            }
            break;
        case 35:
            if (lbl_8063EC10) {
                fn_80253EB4(handle, element, 1, 0);
                break;
            }
            if (!fn_80056C4C(mon3)) {
                fn_80253EB4(handle, element, 1, 0);
                break;
            }
            fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(lbl_8041BFE0[fn_80056F34(mon3, 0)])));
            break;
        case 36:
            if (lbl_8063EC10) {
                fn_80253EB4(handle, element, 1, 0);
                break;
            }
            if (!fn_80056C4C(mon3)) {
                fn_80253EB4(handle, element, 1, 0);
                break;
            }
            if (fn_80056F34(mon3, 0) != fn_80056F34(mon3, 1)) {
                fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(lbl_8041BFE0[fn_80056F34(mon3, 1)])));
            }
            break;
        case 46:
            if (lbl_8063EC10) {
                fn_80253EB4(handle, element, 1, 0);
                break;
            }
            if (!fn_80056C4C(mon4)) {
                fn_80253EB4(handle, element, 1, 0);
                break;
            }
            fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(lbl_8041BFE0[fn_80056F34(mon4, 0)])));
            break;
        case 47:
            if (lbl_8063EC10) {
                fn_80253EB4(handle, element, 1, 0);
                break;
            }
            if (!fn_80056C4C(mon4)) {
                fn_80253EB4(handle, element, 1, 0);
                break;
            }
            if (fn_80056F34(mon4, 0) != fn_80056F34(mon4, 1)) {
                fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(lbl_8041BFE0[fn_80056F34(mon4, 1)])));
            }
            break;
        case 57:
            if (lbl_8063EC10) {
                fn_80253EB4(handle, element, 1, 0);
                break;
            }
            if (!fn_80056C4C(mon5)) {
                fn_80253EB4(handle, element, 1, 0);
                break;
            }
            fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(lbl_8041BFE0[fn_80056F34(mon5, 0)])));
            break;
        case 58:
            if (lbl_8063EC10) {
                fn_80253EB4(handle, element, 1, 0);
                break;
            }
            if (!fn_80056C4C(mon5)) {
                fn_80253EB4(handle, element, 1, 0);
                break;
            }
            if (fn_80056F34(mon5, 0) != fn_80056F34(mon5, 1)) {
                fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(lbl_8041BFE0[fn_80056F34(mon5, 1)])));
            }
            break;
        case 4:
            if (lbl_8063EC10) {
                fn_80253EB4(handle, element, 1, 0);
                break;
            }
            if (!fn_80056C4C(mon0)) {
                fn_80253EB4(handle, element, 1, 0);
            }
            if (Pokemon_GetValue(mon0, MON_DATA_HELD_ITEM, NULL) == 0) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 15:
            if (lbl_8063EC10) {
                fn_80253EB4(handle, element, 1, 0);
                break;
            }
            if (!fn_80056C4C(mon1)) {
                fn_80253EB4(handle, element, 1, 0);
            }
            if (Pokemon_GetValue(mon1, MON_DATA_HELD_ITEM, NULL) == 0) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 26:
            if (lbl_8063EC10) {
                fn_80253EB4(handle, element, 1, 0);
                break;
            }
            if (!fn_80056C4C(mon2)) {
                fn_80253EB4(handle, element, 1, 0);
            }
            if (Pokemon_GetValue(mon2, MON_DATA_HELD_ITEM, NULL) == 0) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 37:
            if (lbl_8063EC10) {
                fn_80253EB4(handle, element, 1, 0);
                break;
            }
            if (!fn_80056C4C(mon3)) {
                fn_80253EB4(handle, element, 1, 0);
            }
            if (Pokemon_GetValue(mon3, MON_DATA_HELD_ITEM, NULL) == 0) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 48:
            if (lbl_8063EC10) {
                fn_80253EB4(handle, element, 1, 0);
                break;
            }
            if (!fn_80056C4C(mon4)) {
                fn_80253EB4(handle, element, 1, 0);
            }
            if (Pokemon_GetValue(mon4, MON_DATA_HELD_ITEM, NULL) == 0) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 59:
            if (lbl_8063EC10) {
                fn_80253EB4(handle, element, 1, 0);
                break;
            }
            if (!fn_80056C4C(mon5)) {
                fn_80253EB4(handle, element, 1, 0);
            }
            if (Pokemon_GetValue(mon5, MON_DATA_HELD_ITEM, NULL) == 0) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 5:
        case 6:
        case 16:
        case 17:
        case 27:
        case 28:
        case 38:
        case 39:
        case 49:
        case 50:
        case 60:
        case 61:
            if (lbl_8063EC10) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 7:
        case 8:
        case 9:
        case 10:
        case 18:
        case 19:
        case 20:
        case 21:
        case 29:
        case 30:
        case 31:
        case 32:
        case 40:
        case 41:
        case 42:
        case 43:
        case 51:
        case 52:
        case 53:
        case 54:
        case 62:
        case 63:
        case 64:
        case 65:
            if (!lbl_8063EC10) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
    }
}

// TODO Name: other element callback of the layout 18.
void fn_800654FC(s16 handle, Unk802540F8 *element) {
    int id;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 2:
        case 3:
        case 5:
        case 6:
        case 13:
        case 14:
        case 16:
        case 17:
        case 24:
        case 25:
        case 27:
        case 28:
        case 35:
        case 36:
        case 38:
        case 39:
        case 46:
        case 47:
        case 49:
        case 50:
        case 57:
        case 58:
        case 60:
        case 61:
            if (lbl_8063EBF8) {
                return;
            }
            break;
        case 4:
        case 15:
        case 26:
        case 37:
        case 48:
        case 59:
            element->_38[0] -= 2.0f;
            element->_38[1] -= 2.0f;
            element->_38[2] -= 2.0f;
            element->_38[3] -= 2.0f;
            element->_38[4] += 3.0f;
            element->_38[5] += 3.0f;
            element->_38[6] += 3.0f;
            element->_38[7] += 3.0f;
            return;
        case 7:
        case 8:
        case 9:
        case 10:
        case 18:
        case 19:
        case 20:
        case 21:
        case 29:
        case 30:
        case 31:
        case 32:
        case 40:
        case 41:
        case 42:
        case 43:
        case 51:
        case 52:
        case 53:
        case 54:
        case 62:
        case 63:
        case 64:
        case 65:
            if (!lbl_8063EBF8) {
                return;
            }
            break;
    }
    Pokemon *mon0;
    Pokemon *mon1;
    Pokemon *mon2;
    Pokemon *mon3;
    Pokemon *mon4;
    Pokemon *mon5;
    if (lbl_80478408._064[5] == 0) {
        mon0 = lbl_80478408._004[0][0];
        mon1 = lbl_80478408._004[0][1];
        mon2 = lbl_80478408._004[0][2];
        mon3 = lbl_80478408._004[0][3];
        mon4 = lbl_80478408._004[0][4];
        mon5 = lbl_80478408._004[0][5];
    } else {
        mon0 = lbl_80478408._004[1][0];
        mon1 = lbl_80478408._004[1][1];
        mon2 = lbl_80478408._004[1][2];
        mon3 = lbl_80478408._004[1][3];
        mon4 = lbl_80478408._004[1][4];
        mon5 = lbl_80478408._004[1][5];
    }
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 6, &quad);
    u32 color = element->_0c._5 | 0xFFFFFF00;
    s32 x = quad._00[0];
    s32 y = quad._10[0];
    s32 width = quad._00[1] - quad._00[0];
    s32 height = quad._10[2] - quad._10[0];
    switch (id) {
        case 1:
            if (fn_80056C4C(mon0)) {
                fn_8015C308(21, fn_800569EC(mon0));
                fn_80250134(0x3125, x, y, width, height, color);
                x += static_cast<u16>(fn_80250398(0x3125, 1, 0));
                fn_80250134(fn_8006A750(fn_80056B18(mon0)), x, y, width, height, color);
            }
            break;
        case 12:
            if (fn_80056C4C(mon1)) {
                fn_8015C308(21, fn_800569EC(mon1));
                fn_80250134(0x3125, x, y, width, height, color);
                x += static_cast<u16>(fn_80250398(0x3125, 1, 0));
                fn_80250134(fn_8006A750(fn_80056B18(mon1)), x, y, width, height, color);
            }
            break;
        case 23:
            if (fn_80056C4C(mon2)) {
                fn_8015C308(21, fn_800569EC(mon2));
                fn_80250134(0x3125, x, y, width, height, color);
                x += static_cast<u16>(fn_80250398(0x3125, 1, 0));
                fn_80250134(fn_8006A750(fn_80056B18(mon2)), x, y, width, height, color);
            }
            break;
        case 34:
            if (fn_80056C4C(mon3)) {
                fn_8015C308(21, fn_800569EC(mon3));
                fn_80250134(0x3125, x, y, width, height, color);
                x += static_cast<u16>(fn_80250398(0x3125, 1, 0));
                fn_80250134(fn_8006A750(fn_80056B18(mon3)), x, y, width, height, color);
            }
            break;
        case 45:
            if (fn_80056C4C(mon4)) {
                fn_8015C308(21, fn_800569EC(mon4));
                fn_80250134(0x3125, x, y, width, height, color);
                x += static_cast<u16>(fn_80250398(0x3125, 1, 0));
                fn_80250134(fn_8006A750(fn_80056B18(mon4)), x, y, width, height, color);
            }
            break;
        case 56:
            if (fn_80056C4C(mon5)) {
                fn_8015C308(21, fn_800569EC(mon5));
                fn_80250134(0x3125, x, y, width, height, color);
                x += static_cast<u16>(fn_80250398(0x3125, 1, 0));
                fn_80250134(fn_8006A750(fn_80056B18(mon5)), x, y, width, height, color);
            }
            break;
        case 7:
            if (fn_80056C4C(mon0) && Pokemon_GetValue(mon0, MON_DATA_MOVE1, NULL) != 0) {
                fn_8015C308(
                    14,
                    fn_802502F4(lbl_8063CE34.moveData.fn_80392D40(Pokemon_GetValue(mon0, MON_DATA_MOVE1, NULL))));
                fn_80250134(0x3128, x, y, width, height, color);
            }
            break;
        case 8:
            if (fn_80056C4C(mon0) && Pokemon_GetValue(mon0, MON_DATA_MOVE2, NULL) != 0) {
                fn_8015C308(
                    14,
                    fn_802502F4(lbl_8063CE34.moveData.fn_80392D40(Pokemon_GetValue(mon0, MON_DATA_MOVE2, NULL))));
                fn_80250134(0x3128, x, y, width, height, color);
            }
            break;
        case 9:
            if (fn_80056C4C(mon0) && Pokemon_GetValue(mon0, MON_DATA_MOVE3, NULL) != 0) {
                fn_8015C308(
                    14,
                    fn_802502F4(lbl_8063CE34.moveData.fn_80392D40(Pokemon_GetValue(mon0, MON_DATA_MOVE3, NULL))));
                fn_80250134(0x3128, x, y, width, height, color);
            }
            break;
        case 10:
            if (fn_80056C4C(mon0) && Pokemon_GetValue(mon0, MON_DATA_MOVE4, NULL) != 0) {
                fn_8015C308(
                    14,
                    fn_802502F4(lbl_8063CE34.moveData.fn_80392D40(Pokemon_GetValue(mon0, MON_DATA_MOVE4, NULL))));
                fn_80250134(0x3128, x, y, width, height, color);
            }
            break;
        case 18:
            if (fn_80056C4C(mon1) && Pokemon_GetValue(mon1, MON_DATA_MOVE1, NULL) != 0) {
                fn_8015C308(
                    14,
                    fn_802502F4(lbl_8063CE34.moveData.fn_80392D40(Pokemon_GetValue(mon1, MON_DATA_MOVE1, NULL))));
                fn_80250134(0x3128, x, y, width, height, color);
            }
            break;
        case 19:
            if (fn_80056C4C(mon1) && Pokemon_GetValue(mon1, MON_DATA_MOVE2, NULL) != 0) {
                fn_8015C308(
                    14,
                    fn_802502F4(lbl_8063CE34.moveData.fn_80392D40(Pokemon_GetValue(mon1, MON_DATA_MOVE2, NULL))));
                fn_80250134(0x3128, x, y, width, height, color);
            }
            break;
        case 20:
            if (fn_80056C4C(mon1) && Pokemon_GetValue(mon1, MON_DATA_MOVE3, NULL) != 0) {
                fn_8015C308(
                    14,
                    fn_802502F4(lbl_8063CE34.moveData.fn_80392D40(Pokemon_GetValue(mon1, MON_DATA_MOVE3, NULL))));
                fn_80250134(0x3128, x, y, width, height, color);
            }
            break;
        case 21:
            if (fn_80056C4C(mon1) && Pokemon_GetValue(mon1, MON_DATA_MOVE4, NULL) != 0) {
                fn_8015C308(
                    14,
                    fn_802502F4(lbl_8063CE34.moveData.fn_80392D40(Pokemon_GetValue(mon1, MON_DATA_MOVE4, NULL))));
                fn_80250134(0x3128, x, y, width, height, color);
            }
            break;
        case 29:
            if (fn_80056C4C(mon2) && Pokemon_GetValue(mon2, MON_DATA_MOVE1, NULL) != 0) {
                fn_8015C308(
                    14,
                    fn_802502F4(lbl_8063CE34.moveData.fn_80392D40(Pokemon_GetValue(mon2, MON_DATA_MOVE1, NULL))));
                fn_80250134(0x3128, x, y, width, height, color);
            }
            break;
        case 30:
            if (fn_80056C4C(mon2) && Pokemon_GetValue(mon2, MON_DATA_MOVE2, NULL) != 0) {
                fn_8015C308(
                    14,
                    fn_802502F4(lbl_8063CE34.moveData.fn_80392D40(Pokemon_GetValue(mon2, MON_DATA_MOVE2, NULL))));
                fn_80250134(0x3128, x, y, width, height, color);
            }
            break;
        case 31:
            if (fn_80056C4C(mon2) && Pokemon_GetValue(mon2, MON_DATA_MOVE3, NULL) != 0) {
                fn_8015C308(
                    14,
                    fn_802502F4(lbl_8063CE34.moveData.fn_80392D40(Pokemon_GetValue(mon2, MON_DATA_MOVE3, NULL))));
                fn_80250134(0x3128, x, y, width, height, color);
            }
            break;
        case 32:
            if (fn_80056C4C(mon2) && Pokemon_GetValue(mon2, MON_DATA_MOVE4, NULL) != 0) {
                fn_8015C308(
                    14,
                    fn_802502F4(lbl_8063CE34.moveData.fn_80392D40(Pokemon_GetValue(mon2, MON_DATA_MOVE4, NULL))));
                fn_80250134(0x3128, x, y, width, height, color);
            }
            break;
        case 40:
            if (fn_80056C4C(mon3) && Pokemon_GetValue(mon3, MON_DATA_MOVE1, NULL) != 0) {
                fn_8015C308(
                    14,
                    fn_802502F4(lbl_8063CE34.moveData.fn_80392D40(Pokemon_GetValue(mon3, MON_DATA_MOVE1, NULL))));
                fn_80250134(0x3128, x, y, width, height, color);
            }
            break;
        case 41:
            if (fn_80056C4C(mon3) && Pokemon_GetValue(mon3, MON_DATA_MOVE2, NULL) != 0) {
                fn_8015C308(
                    14,
                    fn_802502F4(lbl_8063CE34.moveData.fn_80392D40(Pokemon_GetValue(mon3, MON_DATA_MOVE2, NULL))));
                fn_80250134(0x3128, x, y, width, height, color);
            }
            break;
        case 42:
            if (fn_80056C4C(mon3) && Pokemon_GetValue(mon3, MON_DATA_MOVE3, NULL) != 0) {
                fn_8015C308(
                    14,
                    fn_802502F4(lbl_8063CE34.moveData.fn_80392D40(Pokemon_GetValue(mon3, MON_DATA_MOVE3, NULL))));
                fn_80250134(0x3128, x, y, width, height, color);
            }
            break;
        case 43:
            if (fn_80056C4C(mon3) && Pokemon_GetValue(mon3, MON_DATA_MOVE4, NULL) != 0) {
                fn_8015C308(
                    14,
                    fn_802502F4(lbl_8063CE34.moveData.fn_80392D40(Pokemon_GetValue(mon3, MON_DATA_MOVE4, NULL))));
                fn_80250134(0x3128, x, y, width, height, color);
            }
            break;
        case 51:
            if (fn_80056C4C(mon4) && Pokemon_GetValue(mon4, MON_DATA_MOVE1, NULL) != 0) {
                fn_8015C308(
                    14,
                    fn_802502F4(lbl_8063CE34.moveData.fn_80392D40(Pokemon_GetValue(mon4, MON_DATA_MOVE1, NULL))));
                fn_80250134(0x3128, x, y, width, height, color);
            }
            break;
        case 52:
            if (fn_80056C4C(mon4) && Pokemon_GetValue(mon4, MON_DATA_MOVE2, NULL) != 0) {
                fn_8015C308(
                    14,
                    fn_802502F4(lbl_8063CE34.moveData.fn_80392D40(Pokemon_GetValue(mon4, MON_DATA_MOVE2, NULL))));
                fn_80250134(0x3128, x, y, width, height, color);
            }
            break;
        case 53:
            if (fn_80056C4C(mon4) && Pokemon_GetValue(mon4, MON_DATA_MOVE3, NULL) != 0) {
                fn_8015C308(
                    14,
                    fn_802502F4(lbl_8063CE34.moveData.fn_80392D40(Pokemon_GetValue(mon4, MON_DATA_MOVE3, NULL))));
                fn_80250134(0x3128, x, y, width, height, color);
            }
            break;
        case 54:
            if (fn_80056C4C(mon4) && Pokemon_GetValue(mon4, MON_DATA_MOVE4, NULL) != 0) {
                fn_8015C308(
                    14,
                    fn_802502F4(lbl_8063CE34.moveData.fn_80392D40(Pokemon_GetValue(mon4, MON_DATA_MOVE4, NULL))));
                fn_80250134(0x3128, x, y, width, height, color);
            }
            break;
        case 62:
            if (fn_80056C4C(mon5) && Pokemon_GetValue(mon5, MON_DATA_MOVE1, NULL) != 0) {
                fn_8015C308(
                    14,
                    fn_802502F4(lbl_8063CE34.moveData.fn_80392D40(Pokemon_GetValue(mon5, MON_DATA_MOVE1, NULL))));
                fn_80250134(0x3128, x, y, width, height, color);
            }
            break;
        case 63:
            if (fn_80056C4C(mon5) && Pokemon_GetValue(mon5, MON_DATA_MOVE2, NULL) != 0) {
                fn_8015C308(
                    14,
                    fn_802502F4(lbl_8063CE34.moveData.fn_80392D40(Pokemon_GetValue(mon5, MON_DATA_MOVE2, NULL))));
                fn_80250134(0x3128, x, y, width, height, color);
            }
            break;
        case 64:
            if (fn_80056C4C(mon5) && Pokemon_GetValue(mon5, MON_DATA_MOVE3, NULL) != 0) {
                fn_8015C308(
                    14,
                    fn_802502F4(lbl_8063CE34.moveData.fn_80392D40(Pokemon_GetValue(mon5, MON_DATA_MOVE3, NULL))));
                fn_80250134(0x3128, x, y, width, height, color);
            }
            break;
        case 65:
            if (fn_80056C4C(mon5) && Pokemon_GetValue(mon5, MON_DATA_MOVE4, NULL) != 0) {
                fn_8015C308(
                    14,
                    fn_802502F4(lbl_8063CE34.moveData.fn_80392D40(Pokemon_GetValue(mon5, MON_DATA_MOVE4, NULL))));
                fn_80250134(0x3128, x, y, width, height, color);
            }
            break;
        case 6:
            if (fn_80056C4C(mon0)) {
                fn_8015C308(14,
                            fn_802502F4(lbl_8063CE34._20.fn_8039038C(Pokemon_GetValue(mon0, MON_DATA_ABILITY, NULL))));
                fn_80250134(0x3129, x, y, width, height, color);
            }
            break;
        case 17:
            if (fn_80056C4C(mon1)) {
                fn_8015C308(14,
                            fn_802502F4(lbl_8063CE34._20.fn_8039038C(Pokemon_GetValue(mon1, MON_DATA_ABILITY, NULL))));
                fn_80250134(0x3129, x, y, width, height, color);
            }
            break;
        case 28:
            if (fn_80056C4C(mon2)) {
                fn_8015C308(14,
                            fn_802502F4(lbl_8063CE34._20.fn_8039038C(Pokemon_GetValue(mon2, MON_DATA_ABILITY, NULL))));
                fn_80250134(0x3129, x, y, width, height, color);
            }
            break;
        case 39:
            if (fn_80056C4C(mon3)) {
                fn_8015C308(14,
                            fn_802502F4(lbl_8063CE34._20.fn_8039038C(Pokemon_GetValue(mon3, MON_DATA_ABILITY, NULL))));
                fn_80250134(0x3129, x, y, width, height, color);
            }
            break;
        case 50:
            if (fn_80056C4C(mon4)) {
                fn_8015C308(14,
                            fn_802502F4(lbl_8063CE34._20.fn_8039038C(Pokemon_GetValue(mon4, MON_DATA_ABILITY, NULL))));
                fn_80250134(0x3129, x, y, width, height, color);
            }
            break;
        case 61:
            if (fn_80056C4C(mon5)) {
                fn_8015C308(14,
                            fn_802502F4(lbl_8063CE34._20.fn_8039038C(Pokemon_GetValue(mon5, MON_DATA_ABILITY, NULL))));
                fn_80250134(0x3129, x, y, width, height, color);
            }
            break;
        case 5:
            if (fn_80056C4C(mon0) && Pokemon_GetValue(mon0, MON_DATA_HELD_ITEM, NULL) != 0) {
                fn_8015C308(
                    14,
                    fn_802502F4(lbl_8063CE34.itemData.fn_803900EC(Pokemon_GetValue(mon0, MON_DATA_HELD_ITEM, NULL))));
                fn_80250134(0x312A, x, y, width, height, color);
            }
            break;
        case 16:
            if (fn_80056C4C(mon1) && Pokemon_GetValue(mon1, MON_DATA_HELD_ITEM, NULL) != 0) {
                fn_8015C308(
                    14,
                    fn_802502F4(lbl_8063CE34.itemData.fn_803900EC(Pokemon_GetValue(mon1, MON_DATA_HELD_ITEM, NULL))));
                fn_80250134(0x312A, x, y, width, height, color);
            }
            break;
        case 27:
            if (fn_80056C4C(mon2) && Pokemon_GetValue(mon2, MON_DATA_HELD_ITEM, NULL) != 0) {
                fn_8015C308(
                    14,
                    fn_802502F4(lbl_8063CE34.itemData.fn_803900EC(Pokemon_GetValue(mon2, MON_DATA_HELD_ITEM, NULL))));
                fn_80250134(0x312A, x, y, width, height, color);
            }
            break;
        case 38:
            if (fn_80056C4C(mon3) && Pokemon_GetValue(mon3, MON_DATA_HELD_ITEM, NULL) != 0) {
                fn_8015C308(
                    14,
                    fn_802502F4(lbl_8063CE34.itemData.fn_803900EC(Pokemon_GetValue(mon3, MON_DATA_HELD_ITEM, NULL))));
                fn_80250134(0x312A, x, y, width, height, color);
            }
            break;
        case 49:
            if (fn_80056C4C(mon4) && Pokemon_GetValue(mon4, MON_DATA_HELD_ITEM, NULL) != 0) {
                fn_8015C308(
                    14,
                    fn_802502F4(lbl_8063CE34.itemData.fn_803900EC(Pokemon_GetValue(mon4, MON_DATA_HELD_ITEM, NULL))));
                fn_80250134(0x312A, x, y, width, height, color);
            }
            break;
        case 60:
            if (fn_80056C4C(mon5) && Pokemon_GetValue(mon5, MON_DATA_HELD_ITEM, NULL) != 0) {
                fn_8015C308(
                    14,
                    fn_802502F4(lbl_8063CE34.itemData.fn_803900EC(Pokemon_GetValue(mon5, MON_DATA_HELD_ITEM, NULL))));
                fn_80250134(0x312A, x, y, width, height, color);
            }
            break;
    }
}

// TODO Name: first callback of the layout 19.
void fn_80066B40(s16 handle) {
    moveLayout(handle, 183.0f);
}

// TODO Name: element callback of the layout 19: the buttons for the control type _0A4.
void fn_80066B6C(s16 handle, Unk8025402C *element) {
    int id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 25:
            switch (lbl_80478408._0A4) {
                case 0:
                default: fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(61))); break;
                case 1:  fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(61))); break;
                case 2:  fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(60))); break;
            }
            break;
        case 29:
            switch (lbl_80478408._0A4) {
                case 0:
                default: fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(62))); break;
                case 1:  fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(62))); break;
                case 2:  fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(59))); break;
            }
            break;
        case 33:
            if (lbl_8063D4B8 != 0) {
                switch (lbl_80478408._0A4) {
                    case 0:
                    default: fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(60))); break;
                    case 1:  fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(60))); break;
                    case 2:  fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(63))); break;
                }
            }
            break;
        case 34:
            if (lbl_8063D4B8 != 0) {
                fn_80253EB4(handle, element, 2, 0x311C);
            }
            break;
        case 4:
        case 10:
        case 16:
        case 22:
            if (lbl_8063D4B8 == 0) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
    }
}

// TODO Name: other element callback of the layout 19.
void fn_80066DBC(s16 handle, Unk802540F8 *element) {
    u32 alpha;
    u32 color;
    s32 x;
    s32 y;
    s32 width;
    s32 height;
    Pokemon *mon0;
    Pokemon *mon2;
    Pokemon *mon1;
    Pokemon *mon3;
    mon0 = lbl_80478408._004[0][0];
    mon1 = lbl_80478408._004[0][1];
    mon2 = lbl_80478408._004[1][0];
    mon3 = lbl_80478408._004[1][1];
    if (!fn_80056C4C(mon0) || Pokemon_GetValue(mon0, MON_DATA_HP, NULL) == 0) {
        mon0 = NULL;
    }
    if (!fn_80056C4C(mon1) || Pokemon_GetValue(mon1, MON_DATA_HP, NULL) == 0) {
        mon1 = NULL;
    }
    if (!fn_80056C4C(mon2) || Pokemon_GetValue(mon2, MON_DATA_HP, NULL) == 0) {
        mon2 = NULL;
    }
    if (!fn_80056C4C(mon3) || Pokemon_GetValue(mon3, MON_DATA_HP, NULL) == 0) {
        mon3 = NULL;
    }
    Pokemon *party0;
    Pokemon *party1;
    Pokemon *party2;
    Pokemon *party3;
    Pokemon *party4;
    Pokemon *party5;
    if (lbl_80478408._064[5] == 0) {
        party0 = lbl_80478408._004[0][0];
        party1 = lbl_80478408._004[0][1];
        party2 = lbl_80478408._004[0][2];
        party3 = lbl_80478408._004[0][3];
        party4 = lbl_80478408._004[0][4];
        party5 = lbl_80478408._004[0][5];
    } else {
        party0 = lbl_80478408._004[1][0];
        party1 = lbl_80478408._004[1][1];
        party2 = lbl_80478408._004[1][2];
        party3 = lbl_80478408._004[1][3];
        party4 = lbl_80478408._004[1][4];
        party5 = lbl_80478408._004[1][5];
    }
    if (lbl_8063D4B8 == 0) {
        mon0 = NULL;
        mon1 = NULL;
        mon2 = NULL;
        mon3 = NULL;
    }
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 6, &quad);
    x = quad._00[0];
    y = quad._10[0];
    width = quad._00[1] - quad._00[0];
    height = quad._10[2] - quad._10[0];
    alpha = element->_0c._5;
    color = alpha | 0xFFFFFF00;
    int id;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 2:
            if (fn_80056C4C(mon0)) {
                fn_8015C308(21, fn_800569EC(mon0));
                fn_80250134(0x3125, x, y, width, height, color);
                x += static_cast<u16>(fn_80250398(0x3125, 1, 0));
                fn_80250134(fn_8006A750(fn_80056B18(mon0)), x, y, width, height, color);
            }
            break;
        case 8:
            if (fn_80056C4C(mon2)) {
                fn_8015C308(21, fn_800569EC(mon2));
                fn_80250134(0x3125, x, y, width, height, color);
                x += static_cast<u16>(fn_80250398(0x3125, 1, 0));
                fn_80250134(fn_8006A750(fn_80056B18(mon2)), x, y, width, height, color);
            }
            break;
        case 14:
            if (fn_80056C4C(mon1)) {
                fn_8015C308(21, fn_800569EC(mon1));
                fn_80250134(0x3125, x, y, width, height, color);
                x += static_cast<u16>(fn_80250398(0x3125, 1, 0));
                fn_80250134(fn_8006A750(fn_80056B18(mon1)), x, y, width, height, color);
            }
            break;
        case 20:
            if (fn_80056C4C(mon3)) {
                fn_8015C308(21, fn_800569EC(mon3));
                fn_80250134(0x3125, x, y, width, height, color);
                x += static_cast<u16>(fn_80250398(0x3125, 1, 0));
                fn_80250134(fn_8006A750(fn_80056B18(mon3)), x, y, width, height, color);
            }
            break;
        case 3:
            if (fn_80056C4C(party0)) {
                if (Pokemon_GetValue(party0, MON_DATA_HP, NULL) == 0) {
                    color = alpha | 0x3F3F3F00;
                }
                fn_8015C308(21, fn_800569EC(party0));
                fn_80250134(0x3125, x, y, width, height, color);
                x += static_cast<u16>(fn_80250398(0x3125, 1, 0));
                fn_80250134(fn_8006A750(fn_80056B18(party0)), x, y, width, height, color);
            }
            break;
        case 9:
            if (fn_80056C4C(party1)) {
                if (Pokemon_GetValue(party1, MON_DATA_HP, NULL) == 0) {
                    color = alpha | 0x3F3F3F00;
                }
                fn_8015C308(21, fn_800569EC(party1));
                fn_80250134(0x3125, x, y, width, height, color);
                x += static_cast<u16>(fn_80250398(0x3125, 1, 0));
                fn_80250134(fn_8006A750(fn_80056B18(party1)), x, y, width, height, color);
            }
            break;
        case 15:
            if (fn_80056C4C(party2)) {
                if (Pokemon_GetValue(party2, MON_DATA_HP, NULL) == 0) {
                    color = alpha | 0x3F3F3F00;
                }
                fn_8015C308(21, fn_800569EC(party2));
                fn_80250134(0x3125, x, y, width, height, color);
                x += static_cast<u16>(fn_80250398(0x3125, 1, 0));
                fn_80250134(fn_8006A750(fn_80056B18(party2)), x, y, width, height, color);
            }
            break;
        case 21:
            if (fn_80056C4C(party3)) {
                if (Pokemon_GetValue(party3, MON_DATA_HP, NULL) == 0) {
                    color = alpha | 0x3F3F3F00;
                }
                fn_8015C308(21, fn_800569EC(party3));
                fn_80250134(0x3125, x, y, width, height, color);
                x += static_cast<u16>(fn_80250398(0x3125, 1, 0));
                fn_80250134(fn_8006A750(fn_80056B18(party3)), x, y, width, height, color);
            }
            break;
        case 26:
            if (fn_80056C4C(party4)) {
                if (Pokemon_GetValue(party4, MON_DATA_HP, NULL) == 0) {
                    color = alpha | 0x3F3F3F00;
                }
                fn_8015C308(21, fn_800569EC(party4));
                fn_80250134(0x3125, x, y, width, height, color);
                x += static_cast<u16>(fn_80250398(0x3125, 1, 0));
                fn_80250134(fn_8006A750(fn_80056B18(party4)), x, y, width, height, color);
            }
            break;
        case 30:
            if (fn_80056C4C(party5)) {
                if (Pokemon_GetValue(party5, MON_DATA_HP, NULL) == 0) {
                    color = alpha | 0x3F3F3F00;
                }
                fn_8015C308(21, fn_800569EC(party5));
                fn_80250134(0x3125, x, y, width, height, color);
                x += static_cast<u16>(fn_80250398(0x3125, 1, 0));
                fn_80250134(fn_8006A750(fn_80056B18(party5)), x, y, width, height, color);
            }
            break;
        case 34: break;
    }
}

// TODO Name: first callback of the layout 20.
void fn_800675A0(s16 handle) {
    moveLayout(handle, 183.0f);
}

// TODO Name: element callback of the layout 20, the moves of the Pokemon that chooses.
void fn_800675CC(s16 handle, Unk8025402C *element) {
    int id;
    fn_80253E8C(handle, element, 3, &id);
    Pokemon *mon;
    if (lbl_80478408._064[5] == 0) {
        mon = lbl_80478408._004[0][lbl_80478408._064[0]];
    } else {
        mon = lbl_80478408._004[1][lbl_80478408._064[0]];
    }
    switch (id) {
        case 3:
            if (Pokemon_GetValue(mon, MON_DATA_MOVE1, NULL) != 0) {
                fn_80253EB4(
                    handle,
                    element,
                    1,
                    reinterpret_cast<u32>(fn_8005A9F8(
                        lbl_8041BFE0[lbl_8063CE34.moveData.fn_80392BD4(Pokemon_GetValue(mon, MON_DATA_MOVE1, NULL))])));
            } else {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 8:
            if (Pokemon_GetValue(mon, MON_DATA_MOVE2, NULL) != 0) {
                fn_80253EB4(
                    handle,
                    element,
                    1,
                    reinterpret_cast<u32>(fn_8005A9F8(
                        lbl_8041BFE0[lbl_8063CE34.moveData.fn_80392BD4(Pokemon_GetValue(mon, MON_DATA_MOVE2, NULL))])));
            } else {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 13:
            if (Pokemon_GetValue(mon, MON_DATA_MOVE3, NULL) != 0) {
                fn_80253EB4(
                    handle,
                    element,
                    1,
                    reinterpret_cast<u32>(fn_8005A9F8(
                        lbl_8041BFE0[lbl_8063CE34.moveData.fn_80392BD4(Pokemon_GetValue(mon, MON_DATA_MOVE3, NULL))])));
            } else {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 18:
            if (Pokemon_GetValue(mon, MON_DATA_MOVE4, NULL) != 0) {
                fn_80253EB4(
                    handle,
                    element,
                    1,
                    reinterpret_cast<u32>(fn_8005A9F8(
                        lbl_8041BFE0[lbl_8063CE34.moveData.fn_80392BD4(Pokemon_GetValue(mon, MON_DATA_MOVE4, NULL))])));
            } else {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 21:
            switch (lbl_80478408._0A4) {
                case 0:
                default: fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(61))); break;
                case 1:  fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(61))); break;
                case 2:  fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(60))); break;
            }
            break;
        case 22:
            element->_24[0] = -77.0f;
            fn_80253EB4(handle, element, 2, 0x311D);
            break;
        case 24:
            switch (lbl_80478408._0A4) {
                case 0:
                default: fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(63))); break;
                case 1:  fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(63))); break;
                case 2:  fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(62))); break;
            }
            break;
        case 28:
            element->_24[0] = -77.0f;
            fn_80253EB4(handle, element, 2, 0x311E);
            break;
        case 25:
            switch (lbl_80478408._0A4) {
                case 0:
                default: fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(60))); break;
                case 1:  fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(60))); break;
                case 2:  fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(63))); break;
            }
            break;
        case 27:
            if (lbl_80478408._064[19] == 0) {
                element->_24[0] = -77.0f;
                fn_80253EB4(handle, element, 2, 0x311B);
            } else {
                element->_24[0] = -77.0f;
                fn_80253EB4(handle, element, 2, 0x311C);
            }
            break;
        case 26:
            switch (lbl_80478408._0A4) {
                case 0:
                default: fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(64))); break;
                case 1:  fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(64))); break;
                case 2:  fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(61))); break;
            }
            break;
        case 29:
            element->_24[0] = -77.0f;
            fn_80253EB4(handle, element, 2, 0x311F);
            break;
    }
}

// TODO Name: other element callback of the layout 20.
void fn_80067B50(s16 handle, Unk802540F8 *element) {
    Pokemon *mon;
    if (lbl_80478408._064[5] == 0) {
        mon = lbl_80478408._004[0][lbl_80478408._064[0]];
    } else {
        mon = lbl_80478408._004[1][lbl_80478408._064[0]];
    }
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 6, &quad);
    u32 color = element->_0c._5 | 0xFFFFFF00;
    s32 x = quad._00[0];
    s32 y = quad._10[0];
    s32 width = quad._00[1] - quad._00[0];
    s32 height = quad._10[2] - quad._10[0];
    int id;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 2:
            if (Pokemon_GetValue(mon, MON_DATA_MOVE1, NULL) != 0) {
                fn_8015C308(
                    14,
                    fn_802502F4(lbl_8063CE34.moveData.fn_80392D40(Pokemon_GetValue(mon, MON_DATA_MOVE1, NULL))));
                fn_80250134(0x3119, x, y, width, height, color);
            }
            break;
        case 7:
            if (Pokemon_GetValue(mon, MON_DATA_MOVE2, NULL) != 0) {
                fn_8015C308(
                    14,
                    fn_802502F4(lbl_8063CE34.moveData.fn_80392D40(Pokemon_GetValue(mon, MON_DATA_MOVE2, NULL))));
                fn_80250134(0x3119, x, y, width, height, color);
            }
            break;
        case 12:
            if (Pokemon_GetValue(mon, MON_DATA_MOVE3, NULL) != 0) {
                fn_8015C308(
                    14,
                    fn_802502F4(lbl_8063CE34.moveData.fn_80392D40(Pokemon_GetValue(mon, MON_DATA_MOVE3, NULL))));
                fn_80250134(0x3119, x, y, width, height, color);
            }
            break;
        case 17:
            if (Pokemon_GetValue(mon, MON_DATA_MOVE4, NULL) != 0) {
                fn_8015C308(
                    14,
                    fn_802502F4(lbl_8063CE34.moveData.fn_80392D40(Pokemon_GetValue(mon, MON_DATA_MOVE4, NULL))));
                fn_80250134(0x3119, x, y, width, height, color);
            }
            break;
        case 4:
            if (Pokemon_GetValue(mon, MON_DATA_MOVE1, NULL) != 0) {
                fn_8015C308(8, reinterpret_cast<const void *>(Pokemon_GetValue(mon, MON_DATA_MOVE1_PP, NULL)));
                fn_8015C308(31, reinterpret_cast<const void *>(Pokemon_GetValue(mon, MON_DATA_MOVE1_MAX_PP, NULL)));
                fn_80250134(0x311A, x, y, width, height, color);
            }
            break;
        case 9:
            if (Pokemon_GetValue(mon, MON_DATA_MOVE2, NULL) != 0) {
                fn_8015C308(8, reinterpret_cast<const void *>(Pokemon_GetValue(mon, MON_DATA_MOVE2_PP, NULL)));
                fn_8015C308(31, reinterpret_cast<const void *>(Pokemon_GetValue(mon, MON_DATA_MOVE2_MAX_PP, NULL)));
                fn_80250134(0x311A, x, y, width, height, color);
            }
            break;
        case 14:
            if (Pokemon_GetValue(mon, MON_DATA_MOVE3, NULL) != 0) {
                fn_8015C308(8, reinterpret_cast<const void *>(Pokemon_GetValue(mon, MON_DATA_MOVE3_PP, NULL)));
                fn_8015C308(31, reinterpret_cast<const void *>(Pokemon_GetValue(mon, MON_DATA_MOVE3_MAX_PP, NULL)));
                fn_80250134(0x311A, x, y, width, height, color);
            }
            break;
        case 19:
            if (Pokemon_GetValue(mon, MON_DATA_MOVE4, NULL) != 0) {
                fn_8015C308(8, reinterpret_cast<const void *>(Pokemon_GetValue(mon, MON_DATA_MOVE4_PP, NULL)));
                fn_8015C308(31, reinterpret_cast<const void *>(Pokemon_GetValue(mon, MON_DATA_MOVE4_MAX_PP, NULL)));
                fn_80250134(0x311A, x, y, width, height, color);
            }
            break;
    }
}

// TODO Name: first callback of the layout 21: changes the page every 6 seconds.
void fn_80067FD8(s16 handle) {
    f64 time = fn_8015F7A0();
    lbl_8063EC20 = time - lbl_8063EC18;
    if (lbl_8063EC20 >= 6.0) {
        lbl_8063EC18 = time;
        lbl_8063EC28 = !lbl_8063EC28;
    }
    moveLayout(handle, 183.0f);
}

// TODO Name: element callback of the layout 21, the details of the moves.
void fn_8006806C(s16 handle, Unk8025402C *element) {
    int id;
    fn_80253E8C(handle, element, 3, &id);
    Pokemon *mon;
    if (lbl_80478408._064[5] == 0) {
        mon = lbl_80478408._004[0][lbl_80478408._064[0]];
    } else {
        mon = lbl_80478408._004[1][lbl_80478408._064[0]];
    }
    switch (id) {
        case 5:
            if (lbl_8063EC28) {
                if (Pokemon_GetValue(mon, MON_DATA_MOVE1, NULL) != 0) {
                    fn_80253EB4(handle,
                                element,
                                1,
                                reinterpret_cast<u32>(fn_8005A9F8(lbl_8041BFE0[lbl_8063CE34.moveData.fn_80392BD4(
                                    Pokemon_GetValue(mon, MON_DATA_MOVE1, NULL))])));
                } else {
                    fn_80253EB4(handle, element, 1, 0);
                }
            }
            break;
        case 13:
            if (lbl_8063EC28) {
                if (Pokemon_GetValue(mon, MON_DATA_MOVE2, NULL) != 0) {
                    fn_80253EB4(handle,
                                element,
                                1,
                                reinterpret_cast<u32>(fn_8005A9F8(lbl_8041BFE0[lbl_8063CE34.moveData.fn_80392BD4(
                                    Pokemon_GetValue(mon, MON_DATA_MOVE2, NULL))])));
                } else {
                    fn_80253EB4(handle, element, 1, 0);
                }
            }
            break;
        case 21:
            if (lbl_8063EC28) {
                if (Pokemon_GetValue(mon, MON_DATA_MOVE3, NULL) != 0) {
                    fn_80253EB4(handle,
                                element,
                                1,
                                reinterpret_cast<u32>(fn_8005A9F8(lbl_8041BFE0[lbl_8063CE34.moveData.fn_80392BD4(
                                    Pokemon_GetValue(mon, MON_DATA_MOVE3, NULL))])));
                } else {
                    fn_80253EB4(handle, element, 1, 0);
                }
            }
            break;
        case 29:
            if (lbl_8063EC28) {
                if (Pokemon_GetValue(mon, MON_DATA_MOVE4, NULL) != 0) {
                    fn_80253EB4(handle,
                                element,
                                1,
                                reinterpret_cast<u32>(fn_8005A9F8(lbl_8041BFE0[lbl_8063CE34.moveData.fn_80392BD4(
                                    Pokemon_GetValue(mon, MON_DATA_MOVE4, NULL))])));
                } else {
                    fn_80253EB4(handle, element, 1, 0);
                }
            }
            break;
    }
}

// TODO Name: other element callback of the layout 21.
void fn_80068338(s16 handle, Unk802540F8 *element) {
    Pokemon *mon;
    if (lbl_80478408._064[5] == 0) {
        mon = lbl_80478408._004[0][lbl_80478408._064[0]];
    } else {
        mon = lbl_80478408._004[1][lbl_80478408._064[0]];
    }
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 6, &quad);
    u32 color = element->_0c._5 | 0xFFFFFF00;
    s32 x = quad._00[0];
    s32 y = quad._10[0];
    s32 width = quad._00[1] - quad._00[0];
    s32 height = quad._10[2] - quad._10[0];
    int id;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 2:
        case 10:
        case 18:
        case 26:
            if (lbl_8063EC28) {
                return;
            }
            break;
        case 3:
        case 4:
        case 6:
        case 7:
        case 11:
        case 12:
        case 14:
        case 15:
        case 19:
        case 20:
        case 22:
        case 23:
        case 27:
        case 28:
        case 30:
        case 31:
            if (!lbl_8063EC28) {
                return;
            }
            break;
    }
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 3:
            if (Pokemon_GetValue(mon, MON_DATA_MOVE1, NULL) != 0) {
                fn_8015C308(
                    14,
                    fn_802502F4(lbl_8063CE34.moveData.fn_80392D40(Pokemon_GetValue(mon, MON_DATA_MOVE1, NULL))));
                fn_80250134(0x3128, x, y, width, height, color);
            }
            break;
        case 11:
            if (Pokemon_GetValue(mon, MON_DATA_MOVE2, NULL) != 0) {
                fn_8015C308(
                    14,
                    fn_802502F4(lbl_8063CE34.moveData.fn_80392D40(Pokemon_GetValue(mon, MON_DATA_MOVE2, NULL))));
                fn_80250134(0x3128, x, y, width, height, color);
            }
            break;
        case 19:
            if (Pokemon_GetValue(mon, MON_DATA_MOVE3, NULL) != 0) {
                fn_8015C308(
                    14,
                    fn_802502F4(lbl_8063CE34.moveData.fn_80392D40(Pokemon_GetValue(mon, MON_DATA_MOVE3, NULL))));
                fn_80250134(0x3128, x, y, width, height, color);
            }
            break;
        case 27:
            if (Pokemon_GetValue(mon, MON_DATA_MOVE4, NULL) != 0) {
                fn_8015C308(
                    14,
                    fn_802502F4(lbl_8063CE34.moveData.fn_80392D40(Pokemon_GetValue(mon, MON_DATA_MOVE4, NULL))));
                fn_80250134(0x3128, x, y, width, height, color);
            }
            break;
        case 4:
            if (Pokemon_GetValue(mon, MON_DATA_MOVE1, NULL) != 0) {
                fn_8015C308(8, reinterpret_cast<const void *>(Pokemon_GetValue(mon, MON_DATA_MOVE1_PP, NULL)));
                fn_8015C308(31, reinterpret_cast<const void *>(Pokemon_GetValue(mon, MON_DATA_MOVE1_MAX_PP, NULL)));
                fn_80250134(0x311A, x, y, width, height, color);
            }
            break;
        case 12:
            if (Pokemon_GetValue(mon, MON_DATA_MOVE2, NULL) != 0) {
                fn_8015C308(8, reinterpret_cast<const void *>(Pokemon_GetValue(mon, MON_DATA_MOVE2_PP, NULL)));
                fn_8015C308(31, reinterpret_cast<const void *>(Pokemon_GetValue(mon, MON_DATA_MOVE2_MAX_PP, NULL)));
                fn_80250134(0x311A, x, y, width, height, color);
            }
            break;
        case 20:
            if (Pokemon_GetValue(mon, MON_DATA_MOVE3, NULL) != 0) {
                fn_8015C308(8, reinterpret_cast<const void *>(Pokemon_GetValue(mon, MON_DATA_MOVE3_PP, NULL)));
                fn_8015C308(31, reinterpret_cast<const void *>(Pokemon_GetValue(mon, MON_DATA_MOVE3_MAX_PP, NULL)));
                fn_80250134(0x311A, x, y, width, height, color);
            }
            break;
        case 28:
            if (Pokemon_GetValue(mon, MON_DATA_MOVE4, NULL) != 0) {
                fn_8015C308(8, reinterpret_cast<const void *>(Pokemon_GetValue(mon, MON_DATA_MOVE4_PP, NULL)));
                fn_8015C308(31, reinterpret_cast<const void *>(Pokemon_GetValue(mon, MON_DATA_MOVE4_MAX_PP, NULL)));
                fn_80250134(0x311A, x, y, width, height, color);
            }
            break;
        case 6:
            if (Pokemon_GetValue(mon, MON_DATA_MOVE1, NULL) != 0) {
                fn_80250134(0x3120, x, y, width, height, color);
                u8 power = lbl_8063CE34.moveData.fn_80392BA0(Pokemon_GetValue(mon, MON_DATA_MOVE1, NULL));
                if (power <= 1) {
                    fn_80250134(0x5170, x, y, width, height, color);
                } else {
                    fn_8015C308(23, reinterpret_cast<const void *>(power));
                    fn_80250134(0x43F7, x, y, width, height, color);
                }
            }
            break;
        case 14:
            if (Pokemon_GetValue(mon, MON_DATA_MOVE2, NULL) != 0) {
                fn_80250134(0x3120, x, y, width, height, color);
                u8 power = lbl_8063CE34.moveData.fn_80392BA0(Pokemon_GetValue(mon, MON_DATA_MOVE2, NULL));
                if (power <= 1) {
                    fn_80250134(0x5170, x, y, width, height, color);
                } else {
                    fn_8015C308(23, reinterpret_cast<const void *>(power));
                    fn_80250134(0x43F7, x, y, width, height, color);
                }
            }
            break;
        case 22:
            if (Pokemon_GetValue(mon, MON_DATA_MOVE3, NULL) != 0) {
                fn_80250134(0x3120, x, y, width, height, color);
                u8 power = lbl_8063CE34.moveData.fn_80392BA0(Pokemon_GetValue(mon, MON_DATA_MOVE3, NULL));
                if (power <= 1) {
                    fn_80250134(0x5170, x, y, width, height, color);
                } else {
                    fn_8015C308(23, reinterpret_cast<const void *>(power));
                    fn_80250134(0x43F7, x, y, width, height, color);
                }
            }
            break;
        case 30:
            if (Pokemon_GetValue(mon, MON_DATA_MOVE4, NULL) != 0) {
                fn_80250134(0x3120, x, y, width, height, color);
                u8 power = lbl_8063CE34.moveData.fn_80392BA0(Pokemon_GetValue(mon, MON_DATA_MOVE4, NULL));
                if (power <= 1) {
                    fn_80250134(0x5170, x, y, width, height, color);
                } else {
                    fn_8015C308(23, reinterpret_cast<const void *>(power));
                    fn_80250134(0x43F7, x, y, width, height, color);
                }
            }
            break;
        case 7:
            if (Pokemon_GetValue(mon, MON_DATA_MOVE1, NULL) != 0) {
                fn_80250134(0x3121, x, y, width, height, color);
                u8 accuracy = lbl_8063CE34.moveData.fn_80392C08(Pokemon_GetValue(mon, MON_DATA_MOVE1, NULL));
                if (accuracy <= 1) {
                    fn_80250134(0x5170, x, y, width, height, color);
                } else {
                    fn_8015C308(23, reinterpret_cast<const void *>(accuracy));
                    fn_80250134(0x43F8, x, y, width, height, color);
                }
            }
            break;
        case 15:
            if (Pokemon_GetValue(mon, MON_DATA_MOVE2, NULL) != 0) {
                fn_80250134(0x3121, x, y, width, height, color);
                u8 accuracy = lbl_8063CE34.moveData.fn_80392C08(Pokemon_GetValue(mon, MON_DATA_MOVE2, NULL));
                if (accuracy <= 1) {
                    fn_80250134(0x5170, x, y, width, height, color);
                } else {
                    fn_8015C308(23, reinterpret_cast<const void *>(accuracy));
                    fn_80250134(0x43F8, x, y, width, height, color);
                }
            }
            break;
        case 23:
            if (Pokemon_GetValue(mon, MON_DATA_MOVE3, NULL) != 0) {
                fn_80250134(0x3121, x, y, width, height, color);
                u8 accuracy = lbl_8063CE34.moveData.fn_80392C08(Pokemon_GetValue(mon, MON_DATA_MOVE3, NULL));
                if (accuracy <= 1) {
                    fn_80250134(0x5170, x, y, width, height, color);
                } else {
                    fn_8015C308(23, reinterpret_cast<const void *>(accuracy));
                    fn_80250134(0x43F8, x, y, width, height, color);
                }
            }
            break;
        case 31:
            if (Pokemon_GetValue(mon, MON_DATA_MOVE4, NULL) != 0) {
                fn_80250134(0x3121, x, y, width, height, color);
                u8 accuracy = lbl_8063CE34.moveData.fn_80392C08(Pokemon_GetValue(mon, MON_DATA_MOVE4, NULL));
                if (accuracy <= 1) {
                    fn_80250134(0x5170, x, y, width, height, color);
                } else {
                    fn_8015C308(23, reinterpret_cast<const void *>(accuracy));
                    fn_80250134(0x43F8, x, y, width, height, color);
                }
            }
            break;
        case 2:
            if (Pokemon_GetValue(mon, MON_DATA_MOVE1, NULL) != 0) {
                fn_8015C308(
                    14,
                    fn_802502F4(lbl_8063CE34.moveData.fn_80392DA8(Pokemon_GetValue(mon, MON_DATA_MOVE1, NULL))));
                fn_80250134(0x3122, x, y - 2, width, height, color);
            }
            break;
        case 10:
            if (Pokemon_GetValue(mon, MON_DATA_MOVE2, NULL) != 0) {
                fn_8015C308(
                    14,
                    fn_802502F4(lbl_8063CE34.moveData.fn_80392DA8(Pokemon_GetValue(mon, MON_DATA_MOVE2, NULL))));
                fn_80250134(0x3122, x, y - 2, width, height, color);
            }
            break;
        case 18:
            if (Pokemon_GetValue(mon, MON_DATA_MOVE3, NULL) != 0) {
                fn_8015C308(
                    14,
                    fn_802502F4(lbl_8063CE34.moveData.fn_80392DA8(Pokemon_GetValue(mon, MON_DATA_MOVE3, NULL))));
                fn_80250134(0x3122, x, y - 2, width, height, color);
            }
            break;
        case 26:
            if (Pokemon_GetValue(mon, MON_DATA_MOVE4, NULL) != 0) {
                fn_8015C308(
                    14,
                    fn_802502F4(lbl_8063CE34.moveData.fn_80392DA8(Pokemon_GetValue(mon, MON_DATA_MOVE4, NULL))));
                fn_80250134(0x3122, x, y - 2, width, height, color);
            }
            break;
    }
}

// TODO Name: element callback of the layout 26, shown when fn_80058480 and fn_80058490 are true.
void fn_80068F34(s16 handle, Unk8025402C *element) {
    int id;
    fn_80253E8C(handle, element, 3, &id);
    if (!fn_80058480() || !fn_80058490()) {
        fn_80253EB4(handle, element, 1, 0);
        return;
    }
    if (fn_8006F0EC()) {
        fn_80253EB4(handle, element, 1, 0);
        return;
    }
    switch (id) {
        case 1: fn_80253EB4(handle, element, 2, 0x51CF); break;
    }
}

// TODO Name: other element callback of the layout 26: draws fn_800586B0.
void fn_80068FEC(s16 handle, Unk802540F8 *element) {
    if (!fn_80058480() || !fn_80058490()) {
        return;
    }
    if (fn_8006F0EC()) {
        return;
    }
    int id;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 2: {
            Unk80058FD4 quad;
            fn_80253EDC(handle, element, 6, &quad);
            fn_8015C308(6, reinterpret_cast<const void *>(static_cast<u16>(fn_800586B0()) * 60));
            u16 textWidth = fn_80250398(0x2E23, 1, 0);
            s16 width = quad._00[1] - quad._00[0];
            s16 height = quad._10[2] - quad._10[0];
            fn_80250134(0x2E23,
                        quad._00[0] + (width - textWidth) / 2u,
                        quad._10[0],
                        width,
                        height,
                        element->_0c._5 | 0xFFFFFF00);
            break;
        }
    }
}

// TODO Name: first callback of the layout 27: moves it when the status screen is shown.
void fn_80069130(s16 handle) {
    BOOL isShown = TRUE;
    if (fn_800F95DC()) {
        isShown = FALSE;
    }
    if (!isShown) {
        lbl_80478408._0B2_2 = 0;
        fn_80253E10(handle, 4, 0.0f);
    } else {
        lbl_80478408._0B2_2 = 1;
        fn_8006BC5C(handle);
    }
    if (lbl_80478408._0B4->_000c == 1 && lbl_80478408._0B4->_001b == 2) {
        lbl_80478408._0B2_2 = 1;
        fn_80253E10(handle, 4, 24.0f);
        if (lbl_80478408._064[5] == 0) {
            fn_80253E10(handle, 3, 20.0f);
        } else {
            fn_80253E10(handle, 3, -520.0f);
        }
    }
}

// TODO Name: element callback of the layout 27.
void fn_80069230(s16 handle, Unk8025402C *element) {
    int id;
    fn_80253E8C(handle, element, 3, &id);
    if (!fn_800584A0() || !fn_800584B0()) {
        fn_80253EB4(handle, element, 1, 0);
        return;
    }
    switch (id) {
        case 1:
            if (lbl_80478408._0B2_2) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
    }
}

// TODO Name: other element callback of the layout 27: draws the number that fn_80058714 returns.
void fn_800692D8(s16 handle, Unk802540F8 *element) {
    if (!fn_800584A0() || !fn_800584B0()) {
        return;
    }
    int id;
    fn_80253EDC(handle, element, 3, &id);
    Unk80058FD4 quad;
    switch (id) {
        case 0:
            if (lbl_80478408._0B2_2) {
                fn_80253EDC(handle, element, 6, &quad);
                fn_8015C308(8, reinterpret_cast<const void *>(static_cast<u16>(fn_80058714())));
                u16 textWidth = fn_80250398(0x3ED, 1, 0);
                s16 width = quad._00[1] - quad._00[0];
                s16 height = quad._10[2] - quad._10[0];
                fn_80250134(0x3ED,
                            quad._00[0] + (width - textWidth) / 2u,
                            quad._10[0],
                            width,
                            height,
                            element->_0c._5 | 0xFFFFFF00);
            }
            break;
        case 1: break;
        case 2:
            if (!lbl_80478408._0B2_2) {
                fn_80253EDC(handle, element, 6, &quad);
                fn_8015C308(8, reinterpret_cast<const void *>(static_cast<u16>(fn_80058714())));
                u16 textWidth = fn_80250398(0x3ED, 1, 0);
                s16 width = quad._00[1] - quad._00[0];
                s16 height = quad._10[2] - quad._10[0];
                fn_80250134(0x3ED,
                            quad._00[0] + (width - textWidth) / 2u,
                            quad._10[0],
                            width,
                            height,
                            element->_0c._5 | 0xFFFFFF00);
            }
            break;
    }
}

// TODO Name: first callback of the layout 28: moves it when the layout 10 or the status screen is shown.
void fn_80069510(s16 handle) {
    BOOL isShown = TRUE;
    u32 value;
    fn_80253E4C(lbl_8040B768[10], 8, &value);
    if (value != 0) {
        isShown = FALSE;
    }
    if (fn_800F95DC()) {
        isShown = FALSE;
    }
    if (!isShown) {
        fn_80253E10(handle, 3, -438.0f);
        fn_80253E10(handle, 4, -127.0f);
    } else {
        fn_80253E10(handle, 3, 0.0f);
        fn_80253E10(handle, 4, 0.0f);
    }
    if (lbl_80478408._0B2_3 == 15) {
        fn_80253E10(handle, 3, -30.0f);
        fn_80253E10(handle, 4, 150.0f);
    }
}

// TODO Name: element callback of the layout 28.
void fn_80069600(s16 handle, Unk8025402C *element) {
    int id;
    fn_80253E8C(handle, element, 3, &id);
    if (id == 0) {
        fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8006A7B0(7)));
    }
}

// TODO Name: other element callback of the layout 28.
void fn_80069668(s16, Unk802540F8 *) {}

// TODO Name: update for all the choices when _0B4->_000c is 1 and _0B4->_001b is 2. _064[22] is its step.
// TODO Does not match yet: mHomeMenuActive is read twice, because _unkCondition1 is not const (0x10E8 bytes instead of
// 0x10E0).
void fn_8006966C(f32) {
    if (GSrender::sInstance->getHomeMenuActive() || GSrender::sInstance->_unkCondition1()) {
        return;
    }
    u32 held;
    u32 pressed;
    if (!lbl_80478408._0B4->_0000_24) {
        held = fn_80059A6C(0x40000000, 0, 0, 1);
        pressed = fn_80059A6C(0x80000000, 0, 0, 1);
    } else {
        held = fn_80059A6C(0x40000000, static_cast<u8>(lbl_80478408._064[5]), 0, 1);
        pressed = fn_80059A6C(0x80000000, static_cast<u8>(lbl_80478408._064[5]), 0, 1);
    }
    switch (lbl_80478408._064[22]) {
        case 1: {
            u32 isShown;
            fn_80253E4C(lbl_8040B768[16], 8, &isShown);
            if (isShown == 0) {
                fn_80253DF0(lbl_8040B768[16], 8, 1);
                fn_80253DB0(lbl_8040B768[16], 2, 0);
            }
            fn_80253E4C(lbl_8040B768[17], 8, &isShown);
            if (isShown == 0) {
                fn_80253DF0(lbl_8040B768[17], 8, 1);
                fn_80253DB0(lbl_8040B768[17], 2, 0);
            }
            fn_80253DF0(lbl_8040B768[20], 8, 1);
            fn_80253DB0(lbl_8040B768[20], 2, 0);
            lbl_80478408._064[22] = 2;
            fn_80253DF0(lbl_8040B768[19], 8, 0);
            fn_8006EFC8();
            switch (lbl_80478408._0A4) {
                default:
                case 0:
                    lbl_8063EC38 = 0x1;
                    lbl_8063EC3C = 0x2;
                    lbl_8063EC40 = 0x8;
                    lbl_8063EC44 = 0x4;
                    lbl_8063EC48 = 0x800;
                    lbl_8063EC4C = 0x400;
                    lbl_8063EC50 = 0x200;
                    lbl_8063EC54 = 0x100;
                    lbl_8063EC58 = 0x10;
                    lbl_8063EC5C = 0x1000;
                    break;
                case 1:
                    lbl_8063EC38 = 0x1;
                    lbl_8063EC3C = 0x2;
                    lbl_8063EC40 = 0x8;
                    lbl_8063EC44 = 0x4;
                    lbl_8063EC48 = 0x800;
                    lbl_8063EC4C = 0x400;
                    lbl_8063EC50 = 0x200;
                    lbl_8063EC54 = 0x100;
                    lbl_8063EC58 = 0x10;
                    lbl_8063EC5C = 0x1000;
                    break;
                case 2:
                    lbl_8063EC38 = 0x8;
                    lbl_8063EC3C = 0x4;
                    lbl_8063EC40 = 0x2;
                    lbl_8063EC44 = 0x1;
                    lbl_8063EC48 = 0x100;
                    lbl_8063EC4C = 0x200;
                    lbl_8063EC50 = 0x10;
                    lbl_8063EC54 = 0x1000;
                    lbl_8063EC58 = 0x800;
                    lbl_8063EC5C = 0x400;
                    break;
            }
            break;
        }
        case 2:
            if (fn_80253DD0(lbl_8040B768[20]) == 3) {
                lbl_80478408._064[22] = 3;
            }
            break;
        case 3:
            fn_80253DF0(lbl_8040B768[16], 8, 1);
            fn_80253DF0(lbl_8040B768[20], 8, 1);
            fn_80253DF0(lbl_8040B768[18], 8, 0);
            fn_80253DF0(lbl_8040B768[21], 8, 0);
            if (held & lbl_8063EC58) {
                fn_80253DF0(lbl_8040B768[16], 8, 0);
                fn_80253DF0(lbl_8040B768[20], 8, 0);
                fn_80253DF0(lbl_8040B768[18], 8, 1);
            } else if (held & lbl_8063EC5C) {
                fn_80253DF0(lbl_8040B768[20], 8, 0);
                fn_80253DF0(lbl_8040B768[21], 8, 1);
            } else if (pressed &
                       (lbl_8063EC40 | lbl_8063EC44 | lbl_8063EC38 | lbl_8063EC3C | lbl_8063EC48 | lbl_8063EC54)) {
                Pokemon *mon;
                if (lbl_80478408._064[5] == 0) {
                    mon = lbl_80478408._004[0][lbl_80478408._064[0]];
                } else {
                    mon = lbl_80478408._004[1][lbl_80478408._064[0]];
                }
                if (pressed & lbl_8063EC44) {
                    if (Pokemon_GetValue(mon, MON_DATA_MOVE4, NULL) != 0) {
                        lbl_80478408._064[23] = 252;
                        lbl_80478408._064[24] = 3;
                    } else {
                        fn_8005A4CC(2);
                        return;
                    }
                }
                if (pressed & lbl_8063EC38) {
                    if (Pokemon_GetValue(mon, MON_DATA_MOVE3, NULL) != 0) {
                        lbl_80478408._064[23] = 252;
                        lbl_80478408._064[24] = 2;
                    } else {
                        fn_8005A4CC(2);
                        return;
                    }
                }
                if (pressed & lbl_8063EC3C) {
                    if (Pokemon_GetValue(mon, MON_DATA_MOVE2, NULL) != 0) {
                        lbl_80478408._064[23] = 252;
                        lbl_80478408._064[24] = 1;
                    } else {
                        fn_8005A4CC(2);
                        return;
                    }
                }
                if (pressed & lbl_8063EC40) {
                    if (Pokemon_GetValue(mon, MON_DATA_MOVE1, NULL) != 0) {
                        lbl_80478408._064[23] = 252;
                        lbl_80478408._064[24] = 0;
                    } else {
                        fn_8005A4CC(2);
                        return;
                    }
                }
                if (lbl_80478408._064[23] == 255 && (pressed & lbl_8063EC48)) {
                    lbl_80478408._064[23] = 253;
                }
                if (lbl_80478408._064[23] == 255 && (pressed & lbl_8063EC54)) {
                    if (lbl_80478408._064[19] == 0) {
                        lbl_80478408._064[23] = 254;
                    } else {
                        lbl_80478408._064[23] = 251;
                        fn_8005A4CC(2);
                        lbl_80478408._0B2_1 = 1;
                        lbl_80478408._064[22] = 8;
                        return;
                    }
                }
                if (lbl_80478408._064[23] != 255) {
                    if (lbl_80478408._064[23] == 252) {
                        switch (lbl_80478408._064[24]) {
                            case 0:
                                Pokemon_GetValue(mon, MON_DATA_MOVE1_PP, NULL);
                                Pokemon_GetValue(mon, MON_DATA_MOVE1, NULL);
                                break;
                            case 1:
                                Pokemon_GetValue(mon, MON_DATA_MOVE2_PP, NULL);
                                Pokemon_GetValue(mon, MON_DATA_MOVE2, NULL);
                                break;
                            case 2:
                                Pokemon_GetValue(mon, MON_DATA_MOVE3_PP, NULL);
                                Pokemon_GetValue(mon, MON_DATA_MOVE3, NULL);
                                break;
                            case 3:
                                Pokemon_GetValue(mon, MON_DATA_MOVE4_PP, NULL);
                                Pokemon_GetValue(mon, MON_DATA_MOVE4, NULL);
                                break;
                        }
                    }
                    fn_8005A4CC(1);
                    if (lbl_80478408._064[23] == 254) {
                        lbl_80478408._064[23] = 255;
                        fn_80253DB0(lbl_8040B768[16], 1, 0);
                    }
                    if (lbl_80478408._064[23] != 252) {
                        fn_80253DB0(lbl_8040B768[20], 1, 0);
                        lbl_80478408._064[22] = 4;
                    } else {
                        lbl_80478408._0B2_1 = 1;
                        lbl_80478408._064[22] = 8;
                    }
                }
            }
            break;
        case 4:
            if (fn_80253DD0(lbl_8040B768[20]) == 3) {
                fn_80253DF0(lbl_8040B768[20], 8, 0);
                if (lbl_80478408._064[23] == 251) {
                    lbl_80478408._064[22] = 7;
                } else if (lbl_80478408._064[23] == 255) {
                    fn_80253DF0(lbl_8040B768[16], 8, 0);
                    lbl_80478408._064[22] = 9;
                } else if (lbl_80478408._0B4->_0008 != 2 || lbl_80478408._064[23] == 253) {
                    fn_80253DF0(lbl_8040B768[19], 8, 1);
                    fn_80253DB0(lbl_8040B768[19], 2, 0);
                    lbl_80478408._064[22] = 5;
                }
            }
            break;
        case 5:
            if (fn_80253DD0(lbl_8040B768[19]) == 3) {
                if (lbl_80478408._064[23] == 253) {
                    if (pressed & (lbl_8063EC40 | lbl_8063EC44 | lbl_8063EC38 | lbl_8063EC3C | lbl_8063EC48 |
                                   lbl_8063EC4C | lbl_8063EC54)) {
                        if (lbl_8063D4B8 != 0) {
                            if (pressed & lbl_8063EC54) {
                                fn_8005A4CC(2);
                                fn_80253DB0(lbl_8040B768[19], 1, 0);
                                lbl_80478408._064[22] = 14;
                                lbl_80478408._064[23] = 255;
                                lbl_80478408._064[24] = 251;
                                lbl_80478408._064[25] = 251;
                                return;
                            }
                        } else {
                            if (pressed & lbl_8063EC54) {
                                fn_8005A4CC(2);
                                return;
                            }
                        }
                        u16 index;
                        if (pressed & lbl_8063EC4C) {
                            index = 5;
                        }
                        if (pressed & lbl_8063EC48) {
                            index = 4;
                        }
                        if (pressed & lbl_8063EC44) {
                            index = 3;
                        }
                        if (pressed & lbl_8063EC38) {
                            index = 2;
                        }
                        if (pressed & lbl_8063EC3C) {
                            index = 1;
                        }
                        if (pressed & lbl_8063EC40) {
                            index = 0;
                        }
                        Pokemon *mon;
                        if (lbl_80478408._064[5] == 0) {
                            mon = lbl_80478408._004[0][index];
                        } else {
                            mon = lbl_80478408._004[1][index];
                        }
                        if (!fn_80056C4C(mon)) {
                            fn_8005A4CC(2);
                            return;
                        }
                        lbl_80478408._064[25] = index;
                        fn_8005A4CC(1);
                        lbl_80478408._0B2_0 = 1;
                        lbl_80478408._064[22] = 8;
                    }
                } else if (pressed & (lbl_8063EC40 | lbl_8063EC44 | lbl_8063EC38 | lbl_8063EC3C)) {
                    Pokemon *mon0;
                    Pokemon *mon1;
                    Pokemon *mon2;
                    Pokemon *mon3;
                    if (lbl_80478408._064[5] == 0) {
                        mon0 = lbl_80478408._004[0][0];
                        mon1 = lbl_80478408._004[1][0];
                        mon2 = lbl_80478408._004[0][1];
                        mon3 = lbl_80478408._004[1][1];
                    } else {
                        mon0 = lbl_80478408._004[1][0];
                        mon1 = lbl_80478408._004[0][0];
                        mon2 = lbl_80478408._004[1][1];
                        mon3 = lbl_80478408._004[0][1];
                    }
                    if (pressed & lbl_8063EC44) {
                        if (lbl_80478408._064[5] == 0) {
                            lbl_80478408._064[25] = 8;
                        } else {
                            lbl_80478408._064[25] = 4;
                        }
                    }
                    if (pressed & lbl_8063EC38) {
                        if (lbl_80478408._064[5] == 0) {
                            lbl_80478408._064[25] = 4;
                        } else {
                            lbl_80478408._064[25] = 8;
                        }
                    }
                    if (pressed & lbl_8063EC3C) {
                        if (lbl_80478408._064[5] == 0) {
                            lbl_80478408._064[25] = 2;
                        } else {
                            lbl_80478408._064[25] = 1;
                        }
                    }
                    if (pressed & lbl_8063EC40) {
                        if (lbl_80478408._064[5] == 0) {
                            lbl_80478408._064[25] = 1;
                        } else {
                            lbl_80478408._064[25] = 2;
                        }
                    }
                    switch (lbl_80478408._064[31]) {
                        case 15: lbl_80478408._064[25] &= 0xF; break;
                        case 138:
                            lbl_80478408._064[25] &= 0xA;
                            if (lbl_80478408._064[25] != 0) {
                                lbl_80478408._064[25] = 0xA;
                            }
                            break;
                        case 206:
                            lbl_80478408._064[25] &= 0xE;
                            if (lbl_80478408._064[25] != 0) {
                                lbl_80478408._064[25] = 0xE;
                            }
                            break;
                        case 255:
                            lbl_80478408._064[25] &= 0xF;
                            if (lbl_80478408._064[25] != 0) {
                                lbl_80478408._064[25] = 0xF;
                            }
                            break;
                        case 1: lbl_80478408._064[25] &= 0x1; break;
                        case 37:
                            lbl_80478408._064[25] &= 0x5;
                            if (lbl_80478408._064[25] != 0) {
                                lbl_80478408._064[25] = 0x5;
                            }
                            break;
                        case 4: lbl_80478408._064[25] &= 0x4; break;
                        case 155:
                            lbl_80478408._064[25] &= 0xB;
                            if (lbl_80478408._064[25] != 0) {
                                lbl_80478408._064[25] = 0xB;
                            }
                            break;
                        case 14: lbl_80478408._064[25] &= 0xE; break;
                        case 11: lbl_80478408._064[25] &= 0xB; break;
                        case 5:  lbl_80478408._064[25] &= 0x5; break;
                        case 10: lbl_80478408._064[25] &= 0xA; break;
                    }
                    if (!fn_80056C4C(mon0) || Pokemon_GetValue(mon0, MON_DATA_HP, NULL) == 0) {
                        lbl_80478408._064[25] &= 0xFE;
                    }
                    if (!fn_80056C4C(mon1) || Pokemon_GetValue(mon1, MON_DATA_HP, NULL) == 0) {
                        lbl_80478408._064[25] &= 0xFD;
                    }
                    if (!fn_80056C4C(mon2) || Pokemon_GetValue(mon2, MON_DATA_HP, NULL) == 0) {
                        lbl_80478408._064[25] &= 0xFB;
                    }
                    if (!fn_80056C4C(mon3) || Pokemon_GetValue(mon3, MON_DATA_HP, NULL) == 0) {
                        lbl_80478408._064[25] &= 0xF7;
                    }
                    if (lbl_80478408._064[25] == 0) {
                        lbl_80478408._064[25] = 255;
                        fn_8005A4CC(2);
                    } else {
                        fn_8005A4CC(1);
                        lbl_80478408._064[22] = 6;
                        fn_80253DB0(lbl_8040B768[16], 1, 0);
                        fn_80253DB0(lbl_8040B768[17], 1, 0);
                        fn_80253DB0(lbl_8040B768[19], 1, 0);
                    }
                } else if (pressed & lbl_8063EC54) {
                    fn_8005A4CC(2);
                    fn_80253DB0(lbl_8040B768[19], 1, 0);
                    lbl_80478408._064[22] = 14;
                    lbl_80478408._064[23] = 255;
                    lbl_80478408._064[24] = 251;
                    lbl_80478408._064[25] = 251;
                }
            }
            break;
        case 6:
            if (fn_80253DD0(lbl_8040B768[19]) == 3) {
                fn_80253DF0(lbl_8040B768[16], 8, 0);
                fn_80253DF0(lbl_8040B768[17], 8, 0);
                fn_80253DF0(lbl_8040B768[19], 8, 0);
                lbl_80478408._064[22] = 7;
            }
            break;
        case 7:
            lbl_80478408._0B2_0 = 0;
            lbl_80478408._064[22] = 8;
            break;
        case 14:
            if (fn_80253DD0(lbl_8040B768[19]) == 3) {
                fn_80253DF0(lbl_8040B768[19], 8, 0);
                lbl_80478408._064[22] = 7;
            }
            break;
        case 9:
            fn_80253DF0(lbl_8040B768[10], 8, 1);
            fn_80253DB0(lbl_8040B768[10], 6, 0);
            lbl_80478408._064[22] = 10;
            break;
        case 10:
            if (fn_80253DD0(lbl_8040B768[10]) == 3) {
                fn_800598F8(0, 0);
                fn_800599C8(1, 0, 0, 2, 0, 0);
                fn_800599C8(2, 0, 1, 0, 0, 0);
                lbl_80478408._064[22] = 11;
            }
            break;
        case 11: {
            u32 result;
            if (lbl_80478408._0B4->_0000_24 == 0) {
                result = fn_80059A6C(0, 2, 0, 1);
            } else {
                result = fn_80059A6C(0, 2, static_cast<u8>(lbl_80478408._064[5]), 1);
            }
            if (result & 0x80000000) {
                switch (result & 0xFFFF) {
                    case 1:
                        fn_80253DB0(lbl_8040B768[10], 2, 0);
                        lbl_80478408._064[22] = 12;
                        lbl_8063EBD0 = 1;
                        break;
                    case 2:
                        fn_80253DB0(lbl_8040B768[10], 3, 0);
                        lbl_80478408._064[22] = 12;
                        lbl_8063EBD0 = 2;
                        break;
                }
            } else {
                switch (result) {
                    case 1: fn_80253DB0(lbl_8040B768[10], 0, 0); break;
                    case 2: fn_80253DB0(lbl_8040B768[10], 1, 0); break;
                }
            }
            break;
        }
        case 12:
            if (fn_80253DD0(lbl_8040B768[10]) == 3) {
                fn_80253DB0(lbl_8040B768[10], 5, 0);
                lbl_80478408._064[22] = 13;
            }
            break;
        case 13:
            if (fn_80253DD0(lbl_8040B768[10]) == 3) {
                fn_80253DF0(lbl_8040B768[10], 8, 0);
                if (lbl_8063EBD0 == 1) {
                    lbl_80478408._064[22] = 8;
                    lbl_80478408._064[23] = 254;
                    fn_80253DF0(lbl_8040B768[17], 8, 0);
                } else {
                    lbl_80478408._064[22] = 1;
                }
            }
            break;
    }
}

// TODO Name: drawing callback of fn_8006966C.
void fn_8006A74C() {}

// TODO Name: returns the message of the sign of a gender, or 0.
u32 fn_8006A750(int arg0) {
    switch (arg0) {
        case 0:  return 0x3126;
        case 1:  return 0x3127;
        default: return 0;
    }
}

// TODO Name: clears the answers _064[24] and _064[25]. With arg1, _0B0 of the player arg0 too.
void fn_8006A780(s32 arg0, BOOL arg1) {
    lbl_80478408._064[21] = 0;
    lbl_80478408._064[24] = 255;
    lbl_80478408._064[25] = 255;
    if (arg1) {
        lbl_80478408._0B0[arg0] = 0;
    }
}

/* 0x8040C354 */ static u32 lbl_8040C354[5][8] = {
    {0x2B560C00, 0x2B570C00, 0x2B580C00, 0x2B660C00, 0x2B670C00, 0x2B680C00, 0x2B690C00, 0x2B6A0C00},
    {0x2B5C0C00, 0x2B5D0C00, 0x2B5E0C00, 0x2BBD0C00, 0x2BBE0C00, 0x2BBF0C00, 0x2BC00C00, 0x2BB00C00},
    {0x2B620C00, 0x2B630C00, 0x2B640C00, 0x2BB90C00, 0x2BBA0C00, 0x2BBB0C00, 0x2BBC0C00, 0x2BAF0C00},
    {0x2B590C00, 0x2B5A0C00, 0x2B5B0C00, 0x2BB10C00, 0x2BB20C00, 0x2BB30C00, 0x2BB40C00, 0x2BAD0C00},
    {0x2B5F0C00, 0x2B600C00, 0x2B610C00, 0x2BB50C00, 0x2BB60C00, 0x2BB70C00, 0x2BB80C00, 0x2BAE0C00},
};

// TODO Name: returns one of 8 textures of the archive of the language.
GStexture *fn_8006A7B0(u32 arg0) {
    if (arg0 >= 8) {
        return NULL;
    }
    return fn_8005AC60(lbl_803FB938[fn_80058BA4()], lbl_8040C354[fn_80058BA4()][static_cast<u8>(arg0)]);
}

// TODO Name: clears lbl_8063EBD9[0] for 0 and [1] for 2. Called once, by fn_8002DE7C, with an argument it reads.
void fn_8006A824(int arg0) {
    switch (arg0) {
        case 0: lbl_8063EBD9[0] = 0; break;
        case 1: break;
        case 2: lbl_8063EBD9[1] = 0; break;
    }
}
