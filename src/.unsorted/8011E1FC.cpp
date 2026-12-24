#include ".unsorted/8011E1FC.hpp"

#include ".unsorted/8000748C.hpp"
#include ".unsorted/800097D8.hpp"
#include ".unsorted/8000ADC0.hpp"
#include ".unsorted/8005018C.hpp"
#include ".unsorted/80050324.hpp"
#include ".unsorted/800559D4.hpp"
#include ".unsorted/800598F8.hpp"
#include ".unsorted/8005A588.hpp"
#include ".unsorted/8009F6C4.hpp"
#include ".unsorted/800E4234.hpp"
#include ".unsorted/80104354.hpp"
#include ".unsorted/8011C974.hpp"
#include ".unsorted/8012F0D8.hpp"
#include ".unsorted/8014FEA8.hpp"
#include ".unsorted/801581B8.hpp"
#include ".unsorted/80158E50.hpp"
#include ".unsorted/8015D390.hpp"
#include ".unsorted/80162784.hpp"
#include ".unsorted/80162B70.hpp"
#include ".unsorted/80163674.hpp"
#include ".unsorted/80164CE8.hpp"
#include ".unsorted/80165534.hpp"
#include ".unsorted/801679F8.hpp"
#include ".unsorted/80176EB4.hpp"
#include ".unsorted/80226364.hpp"
#include ".unsorted/80249D38.hpp"
#include ".unsorted/80250F18.hpp"
#include ".unsorted/80253FEC.hpp"
#include "decomp.h"
#include "ds/constants/items.hpp"
#include "ds/convert_save.hpp"
#include "ds/trainer_info.hpp"
#include "gs/GScache.hpp"
#include "gs/GSfsys.hpp"
#include "gs/GSmem.hpp"
#include "gs/GSrender.hpp"

#include <cstring>

#include "common.hpp"

/* 0x80481060 */ Unk8011E1FC lbl_80481060;
/* 0x80482B40 */ static u16 lbl_80482B40[16];
/* 0x8063D558 */ Unk8011E1FC *lbl_8063D558 = &lbl_80481060;

/* 0x8063EF86 */ static u16 lbl_8063EF86; // whether a storage is received instead of scene 0xAF1
/* 0x8063EF88 */ static u8 lbl_8063EF88;  // whether the archives of the scene 0xAF1 are loaded

/* 0x8063D988 */ extern f32 lbl_8063D988;

#define SAVE_SIZE 0x6FF00 // distance between the saves, of which Unk8015F6E0 is the start

// TODO Clears the layouts and the save copies of the object.
void fn_8011E1FC() {
    for (u32 i = 0; i < ARRAY_LENGTH(lbl_8063D558->_000); i++) {
        lbl_8063D558->_000[i] = NULL;
        lbl_8063D558->_0c0[i] = -1;
    }
    lbl_8063D558->_124 = -1;
    lbl_8063D558->_1ac4 = NULL;
    lbl_8063D558->_1ac8 = NULL;
}

// TODO Starts scene 0xAF1.
void fn_8011E258() {
    fn_8012ED9C();
    lbl_8063EF88 = TRUE;
    fn_8005983C(0);
    GSfsys::loadFsys(0x3FE);
    GSfsys::loadFsys(0x3F7);
    GSfsys::loadFsys(0x3F8);
    GSfsys::loadFsys(0x3FF);
    lbl_8063D558->_974_13 = FALSE;
    lbl_8063D558->_974_12 = FALSE;
    lbl_8063D558->_000[0] = fn_80055D98(0xE, 0x19A51A00);
    lbl_8063D558->_000[1] = fn_80055D98(0xE, 0x044E1A00);
    lbl_8063D558->_000[2] = fn_80055D98(0x3F8, 0x1BA01A00);
    lbl_8063D558->_000[3] = fn_80055D98(0x3F8, 0x1B9D1A00);
    lbl_8063D558->_000[4] = fn_80055D98(0x3F8, 0x1B9F1A00);
    lbl_8063D558->_000[31] = fn_80055D98(0x3F8, 0x1B9E1A00);
    lbl_8063D558->_000[6] = fn_80055D98(0x3F8, 0x21841A00);
    lbl_8063D558->_000[7] = fn_80055D98(0x3F8, 0x21851A00);
    lbl_8063D558->_000[8] = fn_80055D98(0x3F8, 0x21831A00);
    lbl_8063D558->_000[9] = fn_80055D98(0x3F8, 0x21891A00);
    lbl_8063D558->_000[10] = fn_80055D98(0x3F8, 0x21891A00);
    lbl_8063D558->_000[11] = fn_80055D98(0x3F8, 0x236A1A00);
    lbl_8063D558->_000[12] = fn_80055D98(0xE, 0x044F1A00);
    lbl_8063D558->_000[13] = fn_80055D98(0x3F8, 0x23771A00);
    lbl_8063D558->_000[14] = fn_80055D98(0x3F8, 0x23951A00);
    lbl_8063D558->_000[20] = fn_80055D98(0x3FF, 0x1CE81A00);
    lbl_8063D558->_000[21] = fn_80055D98(0xE, 0x19A51A00);
    lbl_8063D558->_000[39] = fn_80055D98(0x3F8, 0x27591A00);
    lbl_8063D558->_000[40] = fn_80055D98(0x3F8, 0x275A1A00);
    lbl_8063D558->_000[46] = fn_80055D98(0x3F8, 0x275F1A00);
    lbl_8063D558->_0c0[0] = fn_80253C38(lbl_8063D558->_000[0], NULL, fn_801266B4, fn_801266E0, -1, 0, TRUE, 0);
    lbl_8063D558->_0c0[1] = fn_80253C38(lbl_8063D558->_000[1], NULL, fn_80126934, fn_801269A0, -1, 0, TRUE, 0);
    lbl_8063D558->_0c0[2] = fn_80253C38(lbl_8063D558->_000[2], NULL, fn_80126A10, fn_80126B88, -1, 0, TRUE, 0);
    lbl_8063D558->_0c0[3] = fn_80253C38(lbl_8063D558->_000[3], fn_80126BF8, fn_80126CAC, fn_80126E40, -1, 0, TRUE, 0);
    lbl_8063D558->_0c0[4] = fn_80253C38(lbl_8063D558->_000[4], NULL, fn_8012760C, fn_801278B0, -1, 0, TRUE, 0);
    lbl_8063D558->_0c0[6] = fn_80253C38(lbl_8063D558->_000[6], fn_8012D8BC, fn_80127F9C, fn_801280D8, -1, 0, TRUE, 0);
    lbl_8063D558->_0c0[7] = fn_80253C38(lbl_8063D558->_000[7], NULL, fn_801282B4, fn_801283C0, -1, 0, TRUE, 0);
    lbl_8063D558->_0c0[8] = fn_80253C38(lbl_8063D558->_000[8], fn_80126BF8, fn_80128430, fn_80128A14, -1, 0, TRUE, 0);
    lbl_8063D558->_0c0[9] = fn_80253C38(lbl_8063D558->_000[9], NULL, fn_801293D8, fn_80129560, -1, 0, TRUE, 0);
    lbl_8063D558->_0c0[10] = fn_80253C38(lbl_8063D558->_000[10], NULL, fn_8012949C, fn_80129560, -1, 0, TRUE, 0);
    lbl_8063D558->_0c0[11] = fn_80253C38(lbl_8063D558->_000[11], NULL, fn_80129600, fn_80129800, -1, 0, TRUE, 0);
    lbl_8063D558->_0c0[12] = fn_80253C38(lbl_8063D558->_000[12], NULL, fn_80129B50, fn_80129C18, -1, 0, TRUE, 0);
    lbl_8063D558->_0c0[13] = fn_80253C38(lbl_8063D558->_000[13], fn_80129CB8, fn_80129CC8, fn_80129E30, -1, 0, TRUE, 0);
    lbl_8063D558->_0c0[14] = fn_80253C38(lbl_8063D558->_000[14], NULL, fn_8012A22C, fn_8012A2D8, -1, 0, TRUE, 0);
    lbl_8063D558->_0c0[20] = fn_80253C38(lbl_8063D558->_000[20], NULL, fn_8012A6AC, fn_8012A7E8, -1, 0, TRUE, 0);
    lbl_8063D558->_0c0[21] = fn_80253C38(lbl_8063D558->_000[21], NULL, fn_8012B0D0, fn_8012B0D4, -1, 0, TRUE, 0);
    lbl_8063D558->_0c0[31] = fn_80253C38(lbl_8063D558->_000[31], NULL, fn_8012B2E4, fn_8012B310, 0, 0, TRUE, 0);
    lbl_8063D558->_0c0[39] = fn_80253C38(lbl_8063D558->_000[39], fn_8012D74C, fn_8012B388, fn_8012B504, -1, 0, TRUE, 0);
    lbl_8063D558->_0c0[40] = fn_80253C38(lbl_8063D558->_000[40], fn_8012D74C, fn_8012B60C, fn_8012B7E0, -1, 0, TRUE, 0);
    lbl_8063D558->_0c0[46] = fn_80253C38(lbl_8063D558->_000[46], fn_8012D74C, fn_8012B99C, fn_8012BCFC, -1, 0, TRUE, 0);
    lbl_8063D564 = 1;
    lbl_8063D558->_159 = FALSE;
    fn_800576B0();
    switch (fn_80162A90(0x52)) {
        case 0: lbl_8063D558->_128 = 1; break;
        case 1:
            lbl_8063D558->_128 = 0x41;
            fn_80056358(TRUE, TRUE, TRUE, (u8)lbl_8063D558->_240, FALSE);
            fn_800579FC(1);
            lbl_8063D558->_159 = TRUE;
            break;
        case 2:
            lbl_8063D558->_128 = 0x56;
            fn_80056358(TRUE, TRUE, TRUE, (u8)lbl_8063D558->_240, FALSE);
            fn_800579FC(1);
            lbl_8063D558->_159 = TRUE;
            if (!GSrender::sInstance->_unkCondition1()) {
                if (fn_801630CC() || (lbl_8063D558->_974_10 && !fn_80162B70())) {
                    fn_800562BC();
                }
            }
            break;
        case 3:
            lbl_8063D558->_128 = 0x16;
            fn_80056358(TRUE, TRUE, TRUE, (u8)lbl_8063D558->_240, FALSE);
            fn_800579FC(1);
            lbl_8063D558->_159 = TRUE;
            lbl_8063D558->_240 = 0;
            for (u32 i = 0; i < 8; i++) {
                if (lbl_8063D558->_1d0[(u16)i] != NULL) {
                    fn_80166B3C(lbl_8063D558->_1d0[(u16)i]);
                    lbl_8063D558->_240++;
                }
            }
            break;
        case 4:
            lbl_8063D558->_128 = 0x51;
            fn_80056358(TRUE, TRUE, TRUE, (u8)lbl_8063D558->_240, FALSE);
            fn_800579FC(1);
            lbl_8063D558->_159 = TRUE;
            break;
        case 5:
            lbl_8063D558->_128 = 0x4A;
            fn_80056358(TRUE, TRUE, TRUE, (u8)lbl_8063D558->_240, FALSE);
            fn_800579FC(1);
            lbl_8063D558->_159 = TRUE;
            break;
        case 6:
            lbl_8063D558->_128 = 0x1E;
            fn_8012DA40();
            fn_80056358(TRUE, TRUE, TRUE, (u8)lbl_8063D558->_240, FALSE);
            fn_800579FC(1);
            lbl_8063D558->_159 = TRUE;
            break;
    }
    lbl_8063D558->_970 = -1;
    lbl_8063D558->_974_25_18 = 0;
    lbl_8063D558->_974_17 = FALSE;
    lbl_8063D558->_124 = fn_80253F6C(NULL, fn_80125B80, -1);
    lbl_8063D558->_12c = 0;
    GSfsys::fn_80249890(0x3FF);
    GScache::freeFsysCacheEntries(0x3FF);
    GSfsys::fn_80249890(0x3F8);
    GScache::freeFsysCacheEntries(0x3F8);
    if (lbl_8063D558->_128 != 0x56) {
        fn_800562BC();
    }
    lbl_8063EF86 = 0;
    fn_80162940(0x261, 3, TRUE);
    lbl_8063D558->_974_15 = TRUE;
    lbl_8063D558->_974_11 = FALSE;
    lbl_8063D558->_974_9 = FALSE;
}

// TODO Starts the reception of the storage of a Nintendo DS game, which fn_8012C274 updates.
void fn_8011EC4C() {
    GSfsys::loadFsys(0x3F8);
    lbl_8063D558->_974_13 = FALSE;
    lbl_8063D558->_974_12 = FALSE;
    lbl_8063D558->_000[0] = fn_80055D98(0xE, 0x19A51A00);
    lbl_8063D558->_000[1] = fn_80055D98(0xE, 0x044E1A00);
    lbl_8063D558->_000[2] = fn_80055D98(0x3F8, 0x1BA01A00);
    lbl_8063D558->_000[3] = fn_80055D98(0x3F8, 0x1B9D1A00);
    lbl_8063D558->_000[4] = fn_80055D98(0x3F8, 0x1B9F1A00);
    lbl_8063D558->_000[5] = fn_80055D98(0x3F8, 0x1CCD1A00);
    lbl_8063D558->_000[29] = fn_80055D98(0x3F8, 0x1CCE1A00);
    lbl_8063D558->_000[30] = fn_80055D98(0x3F8, 0x1CCE1A00);
    lbl_8063D558->_000[31] = fn_80055D98(0x3F8, 0x1B9E1A00);
    lbl_8063D558->_0c0[0] = fn_80253C38(lbl_8063D558->_000[0], NULL, fn_801266B4, fn_801266E0, -1, 0, TRUE, 0);
    lbl_8063D558->_0c0[1] = fn_80253C38(lbl_8063D558->_000[1], NULL, fn_80126934, fn_801269A0, -1, 0, TRUE, 0);
    lbl_8063D558->_0c0[2] = fn_80253C38(lbl_8063D558->_000[2], NULL, fn_80126A10, fn_80126B88, -1, 0, TRUE, 0);
    lbl_8063D558->_0c0[3] = fn_80253C38(lbl_8063D558->_000[3], fn_80126BF8, fn_80126CAC, fn_80126E40, -1, 0, TRUE, 0);
    lbl_8063D558->_0c0[5] = fn_80253C38(lbl_8063D558->_000[5], NULL, fn_80127970, fn_80127D90, -1, 0, TRUE, 0);
    lbl_8063D558->_0c0[4] = fn_80253C38(lbl_8063D558->_000[4], NULL, fn_8012760C, fn_801278B0, -1, 0, TRUE, 0);
    lbl_8063D558->_0c0[29] = fn_80253C38(lbl_8063D558->_000[29], fn_8012B19C, fn_8012B1E8, fn_8012B214, -1, 0, TRUE, 0);
    lbl_8063D558->_0c0[30] = fn_80253C38(lbl_8063D558->_000[30], fn_8012B240, fn_8012B28C, fn_8012B2B8, -1, 0, TRUE, 0);
    lbl_8063D558->_0c0[31] = fn_80253C38(lbl_8063D558->_000[31], NULL, fn_8012B2E4, fn_8012B310, 0, 0, TRUE, 0);
    lbl_8063D558->_128 = 0x9F;
    lbl_8063D558->_130 = 0;
    lbl_8063D558->_970 = -1;
    lbl_8063D558->_974_26 = TRUE;
    lbl_8063D558->_974_25_18 = 0;
    lbl_8063D558->_974_17 = FALSE;
    lbl_8063D558->_974_10 = FALSE;
    lbl_8063D558->_1d0[0] = NULL;
    lbl_8063D558->_124 = fn_80253F6C(NULL, fn_80125B80, -1);
    lbl_8063D558->_12c = 0;
    GSfsys::fn_80249890(0x3F8);
    GScache::freeFsysCacheEntries(0x3F8);
    lbl_8063D558->_148 = fn_8015F6E0();
    fn_800562BC();
    lbl_8063D558->_159 = FALSE;
    lbl_8063EF86 = 1;
    lbl_8063D558->_974_11 = FALSE;
    lbl_8063D558->_974_9 = FALSE;
}

// TODO Ends scene 0xAF1. 80104354 also calls it after fn_8012C274 and fn_8012F684, which use the same object.
void fn_8011F050() {
    if (lbl_8063D558->_159) {
        fn_80057FB4(1);
    }
    for (u32 i = 0; i < ARRAY_LENGTH(lbl_8063D558->_000); i++) {
        if (lbl_8063D558->_000[(u16)i] != NULL) {
            if (lbl_8063D558->_0c0[(u16)i] != -1) {
                fn_80253CCC(lbl_8063D558->_0c0[(u16)i]);
            }
            if (lbl_8063D558->_000[(u16)i] != NULL) {
                fn_80055E30(lbl_8063D558->_000[(u16)i]);
            }
            lbl_8063D558->_0c0[(u16)i] = -1;
            lbl_8063D558->_000[(u16)i] = NULL;
        }
    }
    fn_80056358(FALSE, FALSE, FALSE, 0, FALSE);
    fn_80253F8C(lbl_8063D558->_124);
    lbl_8063D558->_124 = -1;
    if (lbl_8063EF88) {
        GSfsys::fn_80249890(0x3F7);
        GScache::freeFsysCacheEntries(0x3F7);
        GSfsys::fn_80249890(0x3FE);
        GScache::freeFsysCacheEntries(0x3FE);
        fn_80059884(0);
    }
    lbl_8063EF88 = FALSE;
    if (lbl_8063D558->_974_11) {
        fn_8009FC9C();
    }
    if (lbl_8063D558->_974_9) {
        fn_80158364();
    }
    fn_802502C8();
    lbl_8063D558->_266 = 0;
    lbl_8063D558->_974_13 = FALSE;
    lbl_8063D558->_974_12 = FALSE;
}

// TODO Updates scene 0xAF1.
void fn_8011F1C8() {
    if (lbl_8063D558->_974_13) {
        if (lbl_8063D558->_974_12) {
            lbl_8063D558->_974_10 = FALSE;
            fn_80162FD4();
            lbl_8063D558->_974_17 = FALSE;
            fn_80056358(FALSE, FALSE, FALSE, 0, FALSE);
            fn_8012EE00();
            lbl_8063F640->fn_802267A8(0x7D0);
        }
        return;
    }
    switch (lbl_8063D558->_128) {
        // Reads the saves; when there is none, the choice of the save is skipped.
        case 1:
            lbl_8063EB6E = TRUE;
            lbl_8063D558->_158 = FALSE;
            lbl_8063D558->_138[0] = fn_8015F6B0(0);
            lbl_8063D558->_138[1] = fn_8015F6B0(1);
            lbl_8063D558->_138[2] = fn_8015F6B0(2);
            lbl_8063D558->_138[3] = fn_8015F6B0(3);
            for (u32 i = 0; i < 4; i++) {
                if (lbl_8063D558->_138[(u16)i]->_0_31) {
                    lbl_8063D558->_158 = TRUE;
                }
            }
            if (lbl_8063D558->_158) {
                lbl_8063D558->_128 = 2;
            } else {
                lbl_8063D558->_128 = 7;
                lbl_80475338.fn_80055064();
                lbl_8063D558->_148 = fn_8015F6E0();
                *lbl_8063D558->_1ac4 = *lbl_8063D558->_148;
            }
            break;
        // The choice of the save.
        case 2:
            fn_80253DF0(lbl_8063D558->_0c0[20], 8, TRUE);
            fn_80253DB0(lbl_8063D558->_0c0[20], 10, 0);
            fn_80253DF0(lbl_8063D558->_0c0[1], 8, TRUE);
            fn_80253DB0(lbl_8063D558->_0c0[1], 4, 0);
            fn_80253DF0(lbl_8063D558->_0c0[21], 8, TRUE);
            fn_80253DB0(lbl_8063D558->_0c0[21], 2, 0);
            lbl_8063D558->_128 = 3;
            lbl_8063D558->_15a = (u8)fn_8015F748();
            break;
        case 3:
            if (fn_80253DD0(lbl_8063D558->_0c0[20]) == 3) {
                lbl_8063D558->_128 = 4;
                fn_800598F8(0, 0);
                fn_800599C8(1, 0, 0, 2, 3, 0);
                fn_800599C8(2, 0, 1, 0, 4, 0);
                fn_800599C8(3, 1, 0, 4, 0x63, 0);
                fn_800599C8(4, 2, 3, 0, 0x63, 0);
                fn_800599C8(0x63, 4, 3, 0, 0, 0);
                lbl_8063D558->_15c = fn_8015F748() + 1;
            }
            break;
        case 4: {
            u32 button = fn_80059A6C(0x29, lbl_8063D558->_15c, 0, 1);
            if (button != 0) {
                if (button & 0x80000000) {
                    int sound = 0;
                    switch (button & 0xFFFF) {
                        case 1:
                            if (fn_8012F070(0)) {
                                fn_80253DB0(lbl_8063D558->_0c0[20], 4, 0);
                                fn_80253DB0(lbl_8063D558->_0c0[1], 2, 0);
                                fn_8015F72C(0);
                                lbl_8063D558->_128 = 5;
                                lbl_8063D558->_120 = 1;
                                sound = 1;
                            } else {
                                fn_8000B170(0x222, 0, 1.0f);
                            }
                            lbl_8063D558->_15a = 0;
                            break;
                        case 2:
                            if (fn_8012F070(1)) {
                                fn_80253DB0(lbl_8063D558->_0c0[20], 5, 0);
                                fn_80253DB0(lbl_8063D558->_0c0[1], 2, 0);
                                fn_8015F72C(1);
                                lbl_8063D558->_128 = 5;
                                lbl_8063D558->_120 = 2;
                                sound = 1;
                            } else {
                                fn_8000B170(0x222, 0, 1.0f);
                            }
                            lbl_8063D558->_15a = 1;
                            break;
                        case 3:
                            if (fn_8012F070(2)) {
                                fn_80253DB0(lbl_8063D558->_0c0[20], 6, 0);
                                fn_80253DB0(lbl_8063D558->_0c0[1], 2, 0);
                                fn_8015F72C(2);
                                lbl_8063D558->_128 = 5;
                                lbl_8063D558->_120 = 3;
                                sound = 1;
                            } else {
                                fn_8000B170(0x222, 0, 1.0f);
                            }
                            lbl_8063D558->_15a = 2;
                            break;
                        case 4:
                            if (fn_8012F070(3)) {
                                fn_80253DB0(lbl_8063D558->_0c0[20], 7, 0);
                                fn_80253DB0(lbl_8063D558->_0c0[1], 2, 0);
                                fn_8015F72C(3);
                                lbl_8063D558->_128 = 5;
                                lbl_8063D558->_120 = 4;
                                sound = 1;
                            } else {
                                fn_8000B170(0x222, 0, 1.0f);
                            }
                            lbl_8063D558->_15a = 3;
                            break;
                        case 0xFFFF:
                        case 0x63:
                            fn_80253DB0(lbl_8063D558->_0c0[20], 8, 0);
                            fn_80253DB0(lbl_8063D558->_0c0[1], 1, 0);
                            lbl_8063D558->_128 = 5;
                            sound = 2;
                            lbl_8063D558->_120 = 0;
                            lbl_8063D558->_15a = 4;
                            break;
                    }
                    if (sound != 0) {
                        fn_8005A4CC(sound);
                    }
                } else {
                    switch (button) {
                        // The buttons 1 and 2 animate the layout 7 where the others animate the back button, in the
                        // layout 1.
                        case 1:
                            fn_80253DB0(lbl_8063D558->_0c0[20], 0, 0);
                            fn_80253DB0(lbl_8063D558->_0c0[7], 2, 0);
                            lbl_8063D558->_15a = 0;
                            break;
                        case 2:
                            fn_80253DB0(lbl_8063D558->_0c0[20], 1, 0);
                            fn_80253DB0(lbl_8063D558->_0c0[7], 2, 0);
                            lbl_8063D558->_15a = 1;
                            break;
                        case 3:
                            fn_80253DB0(lbl_8063D558->_0c0[20], 2, 0);
                            fn_80253DB0(lbl_8063D558->_0c0[1], 2, 0);
                            lbl_8063D558->_15a = 2;
                            break;
                        case 4:
                            fn_80253DB0(lbl_8063D558->_0c0[20], 3, 0);
                            fn_80253DB0(lbl_8063D558->_0c0[1], 2, 0);
                            lbl_8063D558->_15a = 3;
                            break;
                        case 0x63:
                            fn_80253DB0(lbl_8063D558->_0c0[20], 8, 0);
                            fn_80253DB0(lbl_8063D558->_0c0[1], 0, 0);
                            lbl_8063D558->_15a = 4;
                            break;
                    }
                }
            }
            break;
        }
        case 5:
            if (lbl_8063D558->_120 == 0) {
                if (fn_80253DD0(lbl_8063D558->_0c0[1]) == 3) {
                    lbl_8063D558->_128 = 6;
                }
            } else if (fn_80253DD0(lbl_8063D558->_0c0[20]) == 3) {
                fn_80057688();
                lbl_8063D558->_128 = 6;
            }
            if (lbl_8063D558->_128 == 6) {
                fn_80253DB0(lbl_8063D558->_0c0[20], 9, 0);
                fn_80253DB0(lbl_8063D558->_0c0[1], 3, 0);
                fn_80253DB0(lbl_8063D558->_0c0[21], 1, 0);
                lbl_8063D558->_15a = 0xFF;
            }
            break;
        case 6:
            if (fn_80253DD0(lbl_8063D558->_0c0[20]) == 3 && fn_8005769C() == 0) {
                fn_80253DF0(lbl_8063D558->_0c0[20], 8, FALSE);
                fn_80253DF0(lbl_8063D558->_0c0[1], 8, FALSE);
                fn_80253DF0(lbl_8063D558->_0c0[21], 8, FALSE);
                lbl_80475338.fn_80055064();
                if (lbl_8063D558->_120 == 0) {
                    fn_80056274();
                    lbl_8063D558->_128 = 0x91;
                } else {
                    lbl_8063D558->_128 = 7;
                    lbl_8063D558->_148 = fn_8015F6E0();
                    *lbl_8063D558->_1ac4 = *lbl_8063D558->_148;
                }
            }
            break;
        // The explanation of the connection, with a button to start it.
        case 7: {
            lbl_8063D558->_974_10 = FALSE;
            fn_80162FD4();
            lbl_8063D558->_974_17 = FALSE;
            fn_80056358(FALSE, FALSE, FALSE, 0, FALSE);
            fn_800563EC(14, FALSE);
            lbl_8063D558->_148 = fn_8015F6E0();
            lbl_8063D558->_14c = fn_8011C974();
            fn_80162940(0x261, 3, TRUE);
            fn_80055EB4(TRUE);
            fn_800579FC(1);
            lbl_8063D558->_159 = TRUE;
            lbl_8063D558->_974_14 = FALSE;
            lbl_8063D558->_12c = 1;
            u32 isVisible;
            fn_80253E4C(lbl_8063D558->_0c0[0], 8, &isVisible);
            if (!isVisible) {
                fn_80253DF0(lbl_8063D558->_0c0[0], 8, TRUE);
                fn_80253DB0(lbl_8063D558->_0c0[0], 2, 0);
            }
            fn_80253E4C(lbl_8063D558->_0c0[1], 8, &isVisible);
            if (!isVisible) {
                fn_80253DF0(lbl_8063D558->_0c0[1], 8, TRUE);
                fn_80253DB0(lbl_8063D558->_0c0[1], 4, 0);
            }
            fn_80253E4C(lbl_8063D558->_0c0[2], 8, &isVisible);
            if (!isVisible) {
                fn_80253DF0(lbl_8063D558->_0c0[2], 8, TRUE);
                fn_80253DB0(lbl_8063D558->_0c0[2], 4, 0);
            }

            lbl_8063D558->_128 = 8;
            break;
        }
        case 8:
            if (fn_80253DD0(lbl_8063D558->_0c0[2]) == 3) {
                lbl_8063D558->_128 = 9;
                fn_800598F8(0, 0);
                fn_800599C0(0x63);
                fn_800599C8(1, 0, 0, 0x63, 0, 0);
                fn_800599C8(0x63, 0, 1, 0, 0, 0);
                for (u32 i = 0; i < 8; i++) {
                    lbl_8063D558->_1d0[i] = NULL;
                    lbl_8063D558->_1f0[i] = NULL;
                }
                lbl_8063D558->_240 = 0;
                lbl_8063D558->_23c = 0;
            }
            break;
        case 9: {
            u32 button = fn_80059A6C(1, 1, 0, 1);
            if (button != 0) {
                if (button & 0x80000000) {
                    switch (button & 0xFFFF) {
                        case 1:
                            fn_80253DB0(lbl_8063D558->_0c0[1], 2, 0);
                            fn_80253DB0(lbl_8063D558->_0c0[2], 1, 0);
                            lbl_8063D558->_128 = 10;
                            lbl_8063D558->_120 = 1;
                            break;
                        case 0x63:
                        case 0xFFFF:
                            fn_80253DB0(lbl_8063D558->_0c0[1], 1, 0);
                            fn_80253DB0(lbl_8063D558->_0c0[2], 2, 0);
                            lbl_8063D558->_128 = 10;
                            lbl_8063D558->_120 = 2;
                            break;
                    }
                } else {
                    switch (button) {
                        case 1:
                            fn_80253DB0(lbl_8063D558->_0c0[1], 2, 0);
                            fn_80253DB0(lbl_8063D558->_0c0[2], 0, 0);
                            break;
                        case 0x63:
                            fn_80253DB0(lbl_8063D558->_0c0[1], 0, 0);
                            fn_80253DB0(lbl_8063D558->_0c0[2], 2, 0);
                            break;
                    }
                }
            }
            break;
        }
        case 10:
            if (lbl_8063D558->_120 == 1) {
                if (fn_80253DD0(lbl_8063D558->_0c0[2]) == 3) {
                    lbl_8063D558->_128 = 11;
                }
            } else if (fn_80253DD0(lbl_8063D558->_0c0[1]) == 3) {
                fn_80056274();
                lbl_8063D558->_128 = 11;
            }
            if (lbl_8063D558->_128 == 11) {
                fn_80253DB0(lbl_8063D558->_0c0[1], 3, 0);
                fn_80253DB0(lbl_8063D558->_0c0[2], 3, 0);
            }
            break;
        case 11:
            if (fn_80253DD0(lbl_8063D558->_0c0[2]) == 3) {
                if (lbl_8063D558->_120 == 2) {
                    fn_80056274();
                    lbl_8063D558->_128 = 0x91;
                } else {
                    fn_80253DF0(lbl_8063D558->_0c0[2], 8, FALSE);
                    fn_80253DF0(lbl_8063D558->_0c0[1], 8, FALSE);
                    for (u32 i = 0; i < 8; i++) {
                        lbl_8063D558->_1d0[i] = NULL;
                        lbl_8063D558->_1f0[i] = NULL;
                    }
                    lbl_8063D558->_240 = 0;
                    lbl_8063D558->_23c = 0;
                    fn_80163000();
                    lbl_8063D558->_974_10 = TRUE;
                    lbl_8063D558->_128 = 12;
                    lbl_8063D558->_23c = 0;
                }
            }
            break;
        // The list of the connected players. The first button is chosen by itself once their number is stable for 30
        // seconds.
        case 12:
            lbl_8063D558->_12c = 2;
            fn_80253DF0(lbl_8063D558->_0c0[3], 8, TRUE);
            fn_80253DF0(lbl_8063D558->_0c0[31], 8, TRUE);
            fn_80253DB0(lbl_8063D558->_0c0[3], 6, 0);
            fn_80056358(TRUE, TRUE, FALSE, 0, FALSE);
            lbl_8063D558->_128 = 13;
            break;
        case 13:
            if (fn_80253DD0(lbl_8063D558->_0c0[3]) == 3) {
                fn_800598F8(0, 0);
                fn_800599C8(1, 0, 0, 0, 0, 0);
                fn_800599C8(2, 0, 0, 0, 0, 0);
                lbl_8063D558->_248 = TRUE;
                lbl_8063D558->_128 = 14;
            }
            break;
        case 14: {
            int first = 2;
            if (lbl_8063D558->_240 >= 2) {
                first = 1;
                fn_800599C8(1, 0, 0, 0, 2, 0);
                fn_800599C8(2, 1, 0, 0, 0, 0);
            } else {
                if (lbl_8063D558->_244 >= 2) {
                    fn_800598F8(0, 0);
                }
                fn_800599C8(1, 0, 0, 0, 0, 0);
                fn_800599C8(2, 0, 0, 0, 0, 0);
            }
            u32 button = fn_80059A6C(0x28, first, 0, 1);
            if (lbl_8063D558->_240 >= 2) {
                if (lbl_8063D558->_248) {
                    lbl_8063D558->_248 = FALSE;
                    lbl_8063D558->_150 = fn_8015F7A0();
                    lbl_8063D558->_244 = lbl_8063D558->_240;
                } else {
                    if (fn_8015F7A0() - lbl_8063D558->_150 >= 30.0) {
                        button = 0x80000001;
                    }
                    if (lbl_8063D558->_244 != lbl_8063D558->_240) {
                        lbl_8063D558->_248 = TRUE;
                    }
                }
            } else {
                lbl_8063D558->_248 = TRUE;
            }
            if (button != 0) {
                if (button & 0x80000000) {
                    int sound = 0;
                    switch (button & 0xFFFF) {
                        case 1:
                            if (lbl_8063D558->_240 >= 2) {
                                fn_80253DB0(lbl_8063D558->_0c0[3], 1, 0);
                                lbl_8063D558->_128 = 15;
                                lbl_8063D558->_120 = 1;
                                sound = 1;
                            } else {
                                fn_8000B170(0x222, 0, 1.0f);
                            }
                            break;
                        case 2:
                        case 0xFFFF:
                            fn_80253DB0(lbl_8063D558->_0c0[3], 3, 0);
                            sound = 1;
                            lbl_8063D558->_128 = 0x92;
                            lbl_8063D558->_120 = 2;
                            break;
                    }
                    if (sound != 0) {
                        fn_8005A4CC(sound);
                    }
                } else {
                    switch (button) {
                        case 1: fn_80253DB0(lbl_8063D558->_0c0[3], 0, 0); break;
                        case 2: fn_80253DB0(lbl_8063D558->_0c0[3], 2, 0); break;
                    }
                }
            }
            break;
        }
        // The question whether everybody is connected. The list comes back when a player joins or leaves.
        case 15:
            if (lbl_8063D558->_244 != lbl_8063D558->_240) {
                lbl_8063D558->_128 = 0x14;
            } else if (fn_80253DD0(lbl_8063D558->_0c0[3]) == 3) {
                fn_80253DB0(lbl_8063D558->_0c0[3], 4, 0);
                lbl_8063D558->_974_30_27 = 2;
                fn_80253DF0(lbl_8063D558->_0c0[4], 8, TRUE);
                fn_80253DB0(lbl_8063D558->_0c0[4], 6, 0);
                lbl_8063D558->_128 = 0x10;
            }
            break;
        case 0x10:
            if (lbl_8063D558->_244 != lbl_8063D558->_240) {
                lbl_8063D558->_128 = 0x14;
            } else if (fn_80253DD0(lbl_8063D558->_0c0[4]) == 3) {
                fn_800598F8(0, 0);
                fn_800599C8(1, 0, 0, 2, 0, 0);
                fn_800599C8(2, 0, 1, 0, 0, 0);
                lbl_8063D558->_128 = 0x11;
            }
            break;
        case 0x11:
            if (lbl_8063D558->_244 != lbl_8063D558->_240) {
                lbl_8063D558->_128 = 0x14;
            } else {
                u32 button = fn_80059A6C(0, 1, 0, 1);
                if (button & 0x80000000) {
                    switch (button & 0xFFFF) {
                        case 1:
                            lbl_8063D558->_974_17 = TRUE;
                            if (fn_80164D04() < 0) {
                                lbl_8063D558->_974_10 = FALSE;
                                fn_80162FD4();
                                lbl_8063D558->_974_17 = FALSE;
                                fn_80056358(FALSE, FALSE, FALSE, 0, FALSE);
                            }
                            lbl_8063D558->_240 = lbl_8063D558->_244;
                            fn_80056358(TRUE, TRUE, TRUE, (u8)lbl_8063D558->_244, TRUE);
                            fn_80253DB0(lbl_8063D558->_0c0[4], 2, 0);
                            lbl_8063D558->_128 = 0x12;
                            lbl_8063D558->_120 = 1;
                            break;
                        case 2:
                            fn_80253DB0(lbl_8063D558->_0c0[4], 3, 0);
                            lbl_8063D558->_128 = 0x12;
                            lbl_8063D558->_120 = 2;
                            break;
                    }
                } else {
                    switch (button) {
                        case 1: fn_80253DB0(lbl_8063D558->_0c0[4], 0, 0); break;
                        case 2: fn_80253DB0(lbl_8063D558->_0c0[4], 1, 0); break;
                    }
                }
            }
            break;
        case 0x12:
            if (lbl_8063D558->_244 != lbl_8063D558->_240 && lbl_8063D558->_120 != 1) {
                lbl_8063D558->_128 = 0x14;
            } else if (fn_80253DD0(lbl_8063D558->_0c0[4]) == 3) {
                lbl_8063D558->_128 = 0x13;
                fn_80253DB0(lbl_8063D558->_0c0[4], 5, 0);
                if (lbl_8063D558->_120 == 1) {
                    fn_80253DB0(lbl_8063D558->_0c0[3], 5, 0);
                }
            }
            break;
        case 0x13:
            if (lbl_8063D558->_120 != 1) {
                if (fn_80253DD0(lbl_8063D558->_0c0[4]) == 3) {
                    lbl_8063D558->_128 = 0x14;
                }
            } else {
                lbl_8063D558->_128 = 0x15;
            }
            break;
        case 0x14:
            fn_80253DF0(lbl_8063D558->_0c0[4], 8, FALSE);
            fn_80253DB0(lbl_8063D558->_0c0[3], 0, 0);
            fn_800598F8(0, 0);
            fn_800599C8(1, 0, 0, 0, 2, 0);
            fn_800599C8(2, 1, 0, 0, 0, 0);
            lbl_8063D558->_248 = TRUE;
            lbl_8063D558->_128 = 14;
            break;
        case 0x15:
            fn_80253DF0(lbl_8063D558->_0c0[3], 8, FALSE);
            fn_80253DF0(lbl_8063D558->_0c0[4], 8, FALSE);
            lbl_8063D558->_128 = 0x16;
            break;
        // The menu of the modes.
        case 0x16: {
            lbl_8063D558->_12e = 0x46D3;
            lbl_8063D558->_12c = 5;
            fn_800563EC(14, FALSE);
            u32 isVisible;
            fn_80253E4C(lbl_8063D558->_0c0[0], 8, &isVisible);
            if (!isVisible) {
                fn_80253DF0(lbl_8063D558->_0c0[0], 8, TRUE);
                fn_80253DB0(lbl_8063D558->_0c0[0], 2, 0);
            }

            fn_80253DF0(lbl_8063D558->_0c0[6], 8, TRUE);
            fn_80253DB0(lbl_8063D558->_0c0[6], 10, 0);
            lbl_8063D558->_128 = 0x17;
            fn_8011DBF0(1, 2, 14, 0x3F2, 6, 1);
            fn_80131134();
            break;
        }
        case 0x17:
            if (fn_80253DD0(lbl_8063D558->_0c0[6]) == 3) {
                fn_800598F8(0, 0);
                fn_800599C8(1, 0, 0, 3, 4, 0);
                fn_800599C8(3, 0, 1, 0, 5, 0);
                fn_800599C8(4, 1, 0, 5, 0, 0);
                fn_800599C8(5, 3, 4, 0, 0, 0);
                lbl_8063D558->_128 = 0x18;
            }
            break;
        case 0x18:
            if (lbl_8063D558->_240 < 2) {
                lbl_8063D558->_128 = 0x1B;
            } else {
                u32 button = fn_80059A6C(0x28, 1, 0, 1);
                if (button != 0) {
                    if (button & 0x80000000) {
                        int sound = 0;
                        lbl_8063D558->_160 = button & 0xFFFF;
                        switch (lbl_8063D558->_160) {
                            case 1:
                                if (lbl_8063D558->_240 >= 2) {
                                    fn_80253DB0(lbl_8063D558->_0c0[6], 1, 0);
                                    sound = 1;
                                    lbl_8063D558->_128 = 0x19;
                                } else {
                                    fn_8000B170(0x222, 0, 1.0f);
                                }
                                break;
                            case 3:
                                if (lbl_8063D558->_240 >= 3) {
                                    fn_80253DB0(lbl_8063D558->_0c0[6], 3, 0);
                                    sound = 1;
                                    lbl_8063D558->_128 = 0x19;
                                } else {
                                    fn_8000B170(0x222, 0, 1.0f);
                                }
                                break;
                            case 4:
                                fn_80253DB0(lbl_8063D558->_0c0[6], 5, 0);
                                sound = 1;
                                lbl_8063D558->_128 = 0x19;
                                break;
                            case 5:
                                fn_80253DB0(lbl_8063D558->_0c0[6], 7, 0);
                                sound = 1;
                                lbl_8063D558->_128 = 0x19;
                                break;
                        }
                        if (sound != 0) {
                            fn_8005A4CC(sound);
                        }
                    } else {
                        switch (button) {
                            case 1:
                                fn_80253DB0(lbl_8063D558->_0c0[6], 0, 0);
                                lbl_8063D558->_12e = 0x46D3;
                                break;
                            case 3:
                                fn_80253DB0(lbl_8063D558->_0c0[6], 2, 0);
                                lbl_8063D558->_12e = 0x46D5;
                                break;
                            case 4:
                                fn_80253DB0(lbl_8063D558->_0c0[6], 4, 0);
                                lbl_8063D558->_12e = 0x46D6;
                                break;
                            case 5:
                                fn_80253DB0(lbl_8063D558->_0c0[6], 6, 0);
                                lbl_8063D558->_12e = 0x46D7;
                                break;
                        }
                    }
                }
            }
            break;
        case 0x19:
            if (fn_80253DD0(lbl_8063D558->_0c0[6]) == 3) {
                fn_80253DB0(lbl_8063D558->_0c0[6], 9, 0);
                switch (lbl_8063D558->_160) {
                    case 1:
                    case 2:
                    case 3: fn_80253DB0(lbl_8063D558->_0c0[0], 1, 0); break;
                }
                lbl_8063D558->_128 = 0x1A;
            }
            break;
        case 0x1A:
            if (fn_80253DD0(lbl_8063D558->_0c0[6]) == 3) {
                fn_80253DF0(lbl_8063D558->_0c0[6], 8, FALSE);
                switch (lbl_8063D558->_160) {
                    case 1:
                    case 2:
                    case 3:
                        fn_80253DF0(lbl_8063D558->_0c0[0], 8, FALSE);
                        lbl_8063D558->_128 = 0x1E;
                        lbl_8063D558->_12c = 0;
                        lbl_8063D558->_1938 = lbl_8063D558->_160;
                        lbl_8063D558->_18e = 1;
                        for (u32 i = 0; i < 8; i++) {
                            memset(&lbl_8063D558->_14c->_6c0c[(u16)i], 0, sizeof(Unk80058EA0));
                        }
                        fn_8011DBF0(1, 2, 14, 0x3F2, 6, 1);
                        fn_8011DDA8(lbl_8063D558->_14c->_0004_31_28);
                        lbl_8063D558->_14c->_0004_23 = FALSE;
                        switch (lbl_8063D558->_160) {
                            case 1:
                                lbl_8063D558->_14c->_0008 = 1;
                                lbl_8063D558->_14c->_001b = 2;
                                break;
                            case 2:
                                lbl_8063D558->_14c->_0008 = 4;
                                lbl_8063D558->_14c->_001b = 4;
                                break;
                            case 3:
                                lbl_8063D558->_14c->_0008 = 1;
                                lbl_8063D558->_14c->_001b = 2;
                                lbl_8063D558->_1939 = 0;
                                lbl_8063D558->_24c = 3;
                                lbl_8063D558->_14c->_0004_27_24 = 0;
                                lbl_8063D558->_14c->_0004_23 = TRUE;
                                break;
                        }
                        for (u32 i = 0; i < 8; i++) {
                            for (u32 j = 0; j < 10; j++) {
                                lbl_8063D558->_14c->_6c0c[(u16)i]._000._020._2[j] = 0;
                            }
                        }
                        break;
                    case 4: lbl_8063D558->_128 = 0x83; break;
                    case 5: lbl_8063D558->_128 = 0x88; break;
                }
            }
            break;
        // fn_80125B80 shows that a player is missing, and this step closes the menu.
        case 0x1C:
            if (fn_80253DD0(lbl_8063D558->_0c0[6]) == 3) {
                fn_80253DF0(lbl_8063D558->_0c0[0], 8, FALSE);
                fn_80253DF0(lbl_8063D558->_0c0[6], 8, FALSE);
                lbl_8063D558->_128 = 0x1D;
            }
            break;
        // The question whether to connect the players again.
        case 0x83:
            fn_8000B170(0x25F, 0, 1.0f);
            lbl_8063D558->_12c = 6;
            fn_80253DF0(lbl_8063D558->_0c0[9], 8, TRUE);
            fn_80253DB0(lbl_8063D558->_0c0[9], 6, 0);
            lbl_8063D558->_128 = 0x84;
            break;
        case 0x84:
            if (fn_80253DD0(lbl_8063D558->_0c0[9]) == 3) {
                fn_800598F8(0, 0);
                fn_800599C8(1, 0, 0, 2, 0, 0);
                fn_800599C8(2, 0, 1, 0, 0, 0);
                lbl_8063D558->_128 = 0x85;
            }
            break;
        case 0x85: {
            u32 button = fn_80059A6C(0, 2, 0, 1);
            if (button != 0) {
                if (button & 0x80000000) {
                    lbl_8063D558->_160 = button & 0xFFFF;
                    switch (lbl_8063D558->_160) {
                        case 1:
                            fn_80253DB0(lbl_8063D558->_0c0[9], 2, 0);
                            lbl_8063D558->_128 = 0x86;
                            break;
                        case 2:
                            fn_80253DB0(lbl_8063D558->_0c0[9], 3, 0);
                            lbl_8063D558->_128 = 0x86;
                            break;
                    }
                } else {
                    switch (button) {
                        case 1: fn_80253DB0(lbl_8063D558->_0c0[9], 0, 0); break;
                        case 2: fn_80253DB0(lbl_8063D558->_0c0[9], 1, 0); break;
                    }
                }
            }
            break;
        }
        case 0x86:
            if (fn_80253DD0(lbl_8063D558->_0c0[9]) == 3) {
                fn_80253DB0(lbl_8063D558->_0c0[9], 5, 0);
                lbl_8063D558->_128 = 0x87;
            }
            break;
        case 0x87:
            if (fn_80253DD0(lbl_8063D558->_0c0[9]) == 3) {
                fn_80253DF0(lbl_8063D558->_0c0[9], 8, FALSE);
                if (lbl_8063D558->_160 == 2) {
                    lbl_8063D558->_128 = 0x16;
                } else {
                    lbl_8063D558->_128 = 7;
                }
            }
            break;
        // The question whether to leave, then the message shown after the consoles are told to exit.
        case 0x88:
            fn_8000B170(0x25F, 0, 1.0f);
            lbl_8063D558->_12c = 7;
            fn_80253DF0(lbl_8063D558->_0c0[10], 8, TRUE);
            fn_80253DB0(lbl_8063D558->_0c0[10], 6, 0);
            lbl_8063D558->_128 = 0x89;
            break;
        case 0x89:
            if (fn_80253DD0(lbl_8063D558->_0c0[10]) == 3) {
                fn_800598F8(0, 0);
                fn_800599C8(1, 0, 0, 2, 0, 0);
                fn_800599C8(2, 0, 1, 0, 0, 0);
                lbl_8063D558->_128 = 0x8A;
            }
            break;
        case 0x8A: {
            u32 button = fn_80059A6C(0, 2, 0, 1);
            if (button != 0) {
                if (button & 0x80000000) {
                    lbl_8063D558->_160 = button & 0xFFFF;
                    switch (lbl_8063D558->_160) {
                        case 1:
                            fn_80253DB0(lbl_8063D558->_0c0[10], 2, 0);
                            lbl_8063D558->_128 = 0x8B;
                            break;
                        case 2:
                            fn_80253DB0(lbl_8063D558->_0c0[10], 3, 0);
                            lbl_8063D558->_128 = 0x8B;
                            break;
                    }
                } else {
                    switch (button) {
                        case 1: fn_80253DB0(lbl_8063D558->_0c0[10], 0, 0); break;
                        case 2: fn_80253DB0(lbl_8063D558->_0c0[10], 1, 0); break;
                    }
                }
            }
            break;
        }
        case 0x8B:
            if (fn_80253DD0(lbl_8063D558->_0c0[10]) == 3) {
                fn_80253DB0(lbl_8063D558->_0c0[10], 5, 0);
                lbl_8063D558->_128 = 0x8C;
            }
            break;
        case 0x8C:
            if (fn_80253DD0(lbl_8063D558->_0c0[10]) == 3) {
                fn_80253DF0(lbl_8063D558->_0c0[10], 8, FALSE);
                if (lbl_8063D558->_160 == 2) {
                    lbl_8063D558->_128 = 0x16;
                } else {
                    lbl_8063D558->_128 = 0x8D;
                }
            }
            break;
        case 0x8D:
            for (s32 i = 0; i < 8; i++) {
                Unk80165894 *connection = fn_80164C6C(i);
                if (connection != NULL) {
                    fn_80166B84(connection);
                }
            }
            lbl_8063D558->_12c = 8;
            fn_80253DF0(lbl_8063D558->_0c0[7], 8, TRUE);
            fn_80253DB0(lbl_8063D558->_0c0[7], 4, 0);
            lbl_8063D558->_128 = 0x8E;
            break;
        case 0x8E:
            if (fn_80253DD0(lbl_8063D558->_0c0[7]) == 3) {
                fn_80253DB0(lbl_8063D558->_0c0[7], 0, 0);
                lbl_8063D558->_128 = 0x8F;
            }
            break;
        case 0x8F:
            if (fn_80059A6C(0x4000000, 0, 0, 1) != 0) {
                fn_8000B170(0x21F, 0, 1.0f);
                fn_80253DB0(lbl_8063D558->_0c0[7], 1, 0);
                lbl_8063D558->_128 = 0x90;
            }
            break;
        case 0x90:
            if (fn_80253DD0(lbl_8063D558->_0c0[7]) == 3) {
                fn_80056274();
                lbl_8063D558->_128 = 0x91;
            }
            break;
        case 0x91:
            if (fn_800562F8()) {
                lbl_8063D558->_974_10 = FALSE;
                fn_80162FD4();
                lbl_8063D558->_974_17 = FALSE;
                fn_80056358(FALSE, FALSE, FALSE, 0, FALSE);
                fn_8012EE00();
                lbl_8063F640->fn_802267A8(0x7D0);
            }
            break;
        // The players take their seats.
        case 0x41:
            fn_80162940(0x25F, 1, TRUE);
            lbl_8063D558->_978[0] = lbl_8063D558->_978[1] = lbl_8063D558->_978[2] = lbl_8063D558->_978[3] =
                UNK_8011E1FC_TEAM_UNKNOWN;
            fn_800563EC(14, FALSE);
            lbl_8063D558->_12c = 9;
            fn_80253DF0(lbl_8063D558->_0c0[0], 8, TRUE);
            fn_80253DB0(lbl_8063D558->_0c0[0], 2, 0);
            fn_80253DF0(lbl_8063D558->_0c0[1], 8, TRUE);
            fn_80253DB0(lbl_8063D558->_0c0[1], 4, 0);
            fn_80253DF0(lbl_8063D558->_0c0[8], 8, TRUE);
            fn_80253DB0(lbl_8063D558->_0c0[8], 4, 0);
            fn_80253DF0(lbl_8063D558->_0c0[31], 8, TRUE);
            lbl_8063D558->_128 = 0x42;
            for (u32 i = 0; i < 8; i++) {
                lbl_8063D558->_250[(u8)i] = 0xFF;
                lbl_8063D558->_1f0[(u8)i] = NULL;
                lbl_8063D558->_218[(u8)i] = NULL;
            }
            lbl_8063D558->_23c = 0;
            break;
        case 0x42:
            if (fn_80253DD0(lbl_8063D558->_0c0[8]) == 3) {
                fn_800598F8(0, 0);
                if (lbl_8063D558->_1938 != UNK_8011E1FC_MODE_KNOCKOUT) {
                    fn_800599C8(1, 0, 0, 2, 3, 0);
                    fn_800599C8(2, 0, 1, 0, 4, 0);
                    fn_800599C8(3, 1, 0, 4, 0x63, 0);
                    fn_800599C8(4, 2, 3, 0, 0x63, 0);
                    fn_800599C8(0x63, 4, 3, 0, 0, 0);
                } else {
                    fn_800599C8(1, 0, 0, 2, 3, 0);
                    fn_800599C8(2, 0, 1, 0, 4, 0);
                    fn_800599C8(3, 1, 0, 4, 0x63, 0);
                    fn_800599C8(4, 2, 3, 0, 0x63, 0);
                    fn_800599C8(0x5A, 0, 0, 0, 0, 0);
                    fn_800599C8(0x63, 0, 4, 0, 0, 0);
                }
                lbl_8063D558->_128 = 0x43;
                lbl_8063D558->_120 = 0;
                lbl_8063D558->_974_7_0 = 0;
            }
            break;
        case 0x43: {
            for (u32 i = 0; i < 4; i++) {
                if (lbl_8063D558->_1d0[(u8)i] == NULL && lbl_8063D558->_250[(u8)i] != 0xFF) {
                    fn_80126420((u8)i);
                }
            }
            u32 button = fn_80059A6C(0x29, 1, 0, 1);
            if (button & 0x80000000) {
                int sound = 0;
                switch (button & 0xFFFF) {
                    case 1:
                        if (lbl_8063D558->_1f0[0] != NULL) {
                            fn_80253DB0(lbl_8063D558->_0c0[8], 6, 0);
                            fn_80253DB0(lbl_8063D558->_0c0[1], 2, 0);
                            if (lbl_8063D558->_1d0[0] == NULL) {
                                fn_80253DB0(lbl_8063D558->_0c0[8], 2, 0);
                                lbl_8063D558->_266 = 0x5258;
                                lbl_8063D558->_26a = 5;
                                lbl_8063D558->_26c = 8;
                                lbl_8063D558->_268 = 0x43;
                                lbl_8063D558->_128 = 0x44;
                                fn_8000B170(0x222, 0, 1.0f);
                            } else {
                                fn_8012D2E8(0);
                                if (!fn_8012EA0C(&lbl_8063D558->_14c->_6c0c[0])) {
                                    fn_80253DB0(lbl_8063D558->_0c0[8], 2, 0);
                                    lbl_8063D558->_266 = 0x51D2;
                                    lbl_8063D558->_26a = 5;
                                    lbl_8063D558->_26c = 8;
                                    lbl_8063D558->_268 = 0x43;
                                    lbl_8063D558->_128 = 0x44;
                                    fn_8000B170(0x222, 0, 1.0f);
                                } else {
                                    sound = 1;
                                    fn_80126420(0);
                                }
                            }
                        } else if (lbl_8063D558->_1d0[0] == NULL) {
                            fn_8000B170(0x222, 0, 1.0f);
                        }
                        break;
                    case 2:
                        if (lbl_8063D558->_1f0[1] != NULL) {
                            fn_80253DB0(lbl_8063D558->_0c0[8], 8, 0);
                            fn_80253DB0(lbl_8063D558->_0c0[1], 2, 0);
                            if (lbl_8063D558->_1d0[1] == NULL) {
                                fn_80253DB0(lbl_8063D558->_0c0[8], 2, 0);
                                lbl_8063D558->_266 = 0x5258;
                                lbl_8063D558->_26a = 7;
                                lbl_8063D558->_26c = 8;
                                lbl_8063D558->_268 = 0x43;
                                lbl_8063D558->_128 = 0x44;
                                fn_8000B170(0x222, 0, 1.0f);
                            } else {
                                fn_8012D2E8(1);
                                if (!fn_8012EA0C(&lbl_8063D558->_14c->_6c0c[1])) {
                                    fn_80253DB0(lbl_8063D558->_0c0[8], 2, 0);
                                    lbl_8063D558->_266 = 0x51D2;
                                    lbl_8063D558->_26a = 7;
                                    lbl_8063D558->_26c = 8;
                                    lbl_8063D558->_268 = 0x43;
                                    lbl_8063D558->_128 = 0x44;
                                    fn_8000B170(0x222, 0, 1.0f);
                                } else {
                                    sound = 1;
                                    fn_80126420(1);
                                }
                            }
                        } else if (lbl_8063D558->_1d0[1] == NULL) {
                            fn_8000B170(0x222, 0, 1.0f);
                        }
                        break;
                    case 3:
                        if (lbl_8063D558->_1f0[2] != NULL) {
                            fn_80253DB0(lbl_8063D558->_0c0[8], 10, 0);
                            fn_80253DB0(lbl_8063D558->_0c0[1], 2, 0);
                            if (lbl_8063D558->_1d0[2] == NULL) {
                                fn_80253DB0(lbl_8063D558->_0c0[8], 2, 0);
                                lbl_8063D558->_266 = 0x5258;
                                lbl_8063D558->_26a = 9;
                                lbl_8063D558->_26c = 8;
                                lbl_8063D558->_268 = 0x43;
                                lbl_8063D558->_128 = 0x44;
                                fn_8000B170(0x222, 0, 1.0f);
                            } else {
                                fn_8012D2E8(2);
                                if (!fn_8012EA0C(&lbl_8063D558->_14c->_6c0c[2])) {
                                    fn_80253DB0(lbl_8063D558->_0c0[8], 2, 0);
                                    lbl_8063D558->_266 = 0x51D2;
                                    lbl_8063D558->_26a = 9;
                                    lbl_8063D558->_26c = 8;
                                    lbl_8063D558->_268 = 0x43;
                                    lbl_8063D558->_128 = 0x44;
                                    fn_8000B170(0x222, 0, 1.0f);
                                } else {
                                    sound = 1;
                                    fn_80126420(2);
                                }
                            }
                        } else if (lbl_8063D558->_1d0[2] == NULL) {
                            fn_8000B170(0x222, 0, 1.0f);
                        }
                        break;
                    case 4:
                        if (lbl_8063D558->_1f0[3] != NULL) {
                            fn_80253DB0(lbl_8063D558->_0c0[8], 12, 0);
                            fn_80253DB0(lbl_8063D558->_0c0[1], 2, 0);
                            if (lbl_8063D558->_1d0[3] == NULL) {
                                fn_80253DB0(lbl_8063D558->_0c0[8], 2, 0);
                                lbl_8063D558->_266 = 0x5258;
                                lbl_8063D558->_26a = 11;
                                lbl_8063D558->_26c = 8;
                                lbl_8063D558->_268 = 0x43;
                                lbl_8063D558->_128 = 0x44;
                                fn_8000B170(0x222, 0, 1.0f);
                            } else {
                                fn_8012D2E8(3);
                                if (!fn_8012EA0C(&lbl_8063D558->_14c->_6c0c[3])) {
                                    fn_80253DB0(lbl_8063D558->_0c0[8], 2, 0);
                                    lbl_8063D558->_266 = 0x51D2;
                                    lbl_8063D558->_26a = 11;
                                    lbl_8063D558->_26c = 8;
                                    lbl_8063D558->_268 = 0x43;
                                    lbl_8063D558->_128 = 0x44;
                                    fn_8000B170(0x222, 0, 1.0f);
                                } else {
                                    sound = 1;
                                    fn_80126420(3);
                                }
                            }
                        } else if (lbl_8063D558->_1d0[3] == NULL) {
                            fn_8000B170(0x222, 0, 1.0f);
                        }
                        break;
                    case 0x5A:
                        if (lbl_8063D558->_1938 == UNK_8011E1FC_MODE_KNOCKOUT) {
                            if (fn_801264C4() >= 3) {
                                fn_80253DB0(lbl_8063D558->_0c0[8], 1, 0);
                                fn_80253DB0(lbl_8063D558->_0c0[1], 2, 0);
                                lbl_8063D558->_120 = fn_801264C4();
                                sound = 1;
                                lbl_8063D558->_24c = lbl_8063D558->_120;
                                lbl_8063D558->_128 = 0x46;
                            } else {
                                fn_8000B170(0x222, 0, 1.0f);
                            }
                        }
                        break;
                    case 0xFFFF:
                    case 0x63:
                        fn_80253DB0(lbl_8063D558->_0c0[8], 2, 0);
                        fn_80253DB0(lbl_8063D558->_0c0[1], 1, 0);
                        sound = 2;
                        lbl_8063D558->_128 = 0x46;
                        lbl_8063D558->_120 = 0xFF;
                        break;
                }
                if (sound != 0) {
                    fn_8005A4CC(sound);
                }
            } else {
                switch (button) {
                    case 1:
                        fn_80253DB0(lbl_8063D558->_0c0[8], 5, 0);
                        fn_80253DB0(lbl_8063D558->_0c0[1], 2, 0);
                        break;
                    case 2:
                        fn_80253DB0(lbl_8063D558->_0c0[8], 7, 0);
                        fn_80253DB0(lbl_8063D558->_0c0[1], 2, 0);
                        break;
                    case 3:
                        fn_80253DB0(lbl_8063D558->_0c0[8], 9, 0);
                        fn_80253DB0(lbl_8063D558->_0c0[1], 2, 0);
                        break;
                    case 4:
                        fn_80253DB0(lbl_8063D558->_0c0[8], 11, 0);
                        fn_80253DB0(lbl_8063D558->_0c0[1], 2, 0);
                        break;
                    case 0x5A:
                        fn_80253DB0(lbl_8063D558->_0c0[8], 0, 0);
                        fn_80253DB0(lbl_8063D558->_0c0[1], 2, 0);
                        break;
                    case 0x63:
                        fn_80253DB0(lbl_8063D558->_0c0[8], 2, 0);
                        fn_80253DB0(lbl_8063D558->_0c0[1], 0, 0);
                        break;
                }
            }
            if (lbl_8063D558->_120 == 0) {
                switch (lbl_8063D558->_1938) {
                    case UNK_8011E1FC_MODE_TWO_PLAYERS:
                        if (fn_801264C4() == 2) {
                            lbl_8063D558->_120 = fn_801264C4();
                            lbl_8063D558->_24c = lbl_8063D558->_120;
                            lbl_8063D558->_128 = 0x46;
                        }
                        break;
                    case UNK_8011E1FC_MODE_MULTI:
                        if (fn_801264C4() == 4) {
                            lbl_8063D558->_120 = fn_801264C4();
                            lbl_8063D558->_24c = lbl_8063D558->_120;
                            lbl_8063D558->_128 = 0x46;
                        }
                        break;
                }
            }
            fn_8012DBA8(0x48);
            break;
        }
        // A message box over the seats.
        case 0x44:
            fn_8025009C(lbl_8063D558->_266, 100, 220, 440, 120, -1, 0, 1);
            lbl_8063D558->_128 = 0x45;
            break;
        case 0x45:
            if (!fn_802502E4(lbl_8063D558->_266)) {
                lbl_8063D558->_128 = lbl_8063D558->_268;
                fn_8012D4CC(lbl_8063D558->_26c, lbl_8063D558->_26a);
            }
            break;
        case 0x46:
            if (lbl_8063D558->_120 == 0xFF) {
                if (fn_80253DD0(lbl_8063D558->_0c0[1]) == 3) {
                    lbl_8063D558->_128 = 0x47;
                }
            } else {
                fn_8012D2E8(0xFF);
                fn_8012D098();
                lbl_8063D558->_128 = 0x47;
            }
            if (lbl_8063D558->_128 == 0x47) {
                fn_80253DB0(lbl_8063D558->_0c0[0], 1, 0);
                fn_80253DB0(lbl_8063D558->_0c0[1], 3, 0);
                fn_80253DB0(lbl_8063D558->_0c0[8], 3, 0);
            }
            break;
        case 0x47:
            if (fn_80253DD0(lbl_8063D558->_0c0[8]) == 3) {
                fn_80253DF0(lbl_8063D558->_0c0[0], 8, FALSE);
                fn_80253DF0(lbl_8063D558->_0c0[1], 8, FALSE);
                fn_80253DF0(lbl_8063D558->_0c0[8], 8, FALSE);
                fn_80253DF0(lbl_8063D558->_0c0[31], 8, FALSE);
                if (lbl_8063D558->_120 == 0xFF) {
                    lbl_8063D558->_128 = 0x24;
                    break;
                }
                switch (lbl_8063D558->_1938) {
                    case UNK_8011E1FC_MODE_TWO_PLAYERS:
                        for (u32 i = 0; i < 8; i++) {
                            if (lbl_8063D558->_250[(u8)i] == 1) {
                                fn_8011C99C(1, &lbl_8063D558->_14c->_6c0c[(u8)i]);
                            }
                            if (lbl_8063D558->_250[(u8)i] == 2) {
                                fn_8011C99C(2, &lbl_8063D558->_14c->_6c0c[(u8)i]);
                            }
                        }
                        if (lbl_8063D558->_14c->_008a._0c_7 == 2) {
                            fn_8011E0AC(50);
                            lbl_8063D558->_14c->_044c[0] = lbl_8063D558->_14c->_1ffc[0];
                            lbl_8063D558->_14c->_1224[0] = lbl_8063D558->_14c->_2dd4[0];
                        }
                        lbl_8063D558->_128 = 0x56;
                        break;
                    case UNK_8011E1FC_MODE_MULTI:    lbl_8063D558->_128 = 0x51; break;
                    case UNK_8011E1FC_MODE_KNOCKOUT: lbl_8063D558->_128 = 0x4A; break;
                }
            }
            lbl_8063D558->_12c = 0;
            break;
        case 0x48:
            fn_80253DB0(lbl_8063D558->_0c0[1], 3, 0);
            fn_80253DB0(lbl_8063D558->_0c0[8], 3, 0);
            lbl_8063D558->_128 = 0x49;
            break;
        case 0x49:
            if (fn_80253DD0(lbl_8063D558->_0c0[8]) == 3) {
                fn_80253DF0(lbl_8063D558->_0c0[1], 8, FALSE);
                fn_80253DF0(lbl_8063D558->_0c0[8], 8, FALSE);
                lbl_8063D558->_128 = 0x16;
            }
            break;
        // The start of the battle.
        case 0x7E:
            fn_80115F6C();
            lbl_8063D558->_128 = 0x7F;
            break;
        case 0x7F:
            if (fn_800502BC()) {
                lbl_8063D558->_974_15 = FALSE;
                lbl_8063D558->_12c = 4;
                fn_80056358(TRUE, FALSE, FALSE, 0, FALSE);
                fn_80162940(0x52, 1, TRUE);
                lbl_8063D558->_128 = 0;
                fn_800578BC();
                lbl_8063F640->fn_802267A8(lbl_8063D558->_14c->_0010);
            }
            break;
        // The question whether to stop the connection, then its message.
        case 0x92:
            if (fn_80253DD0(lbl_8063D558->_0c0[3]) == 3) {
                if (lbl_8063D558->_240 != 0) {
                    fn_80253DB0(lbl_8063D558->_0c0[3], 4, 0);
                    lbl_8063D558->_974_30_27 = 1;
                    fn_80253DF0(lbl_8063D558->_0c0[4], 8, TRUE);
                    fn_80253DB0(lbl_8063D558->_0c0[4], 6, 0);
                    lbl_8063D558->_128 = 0x93;
                } else {
                    fn_80253DB0(lbl_8063D558->_0c0[3], 5, 0);
                    lbl_8063D558->_128 = 0x9B;
                }
            }
            break;
        case 0x9B:
            if (fn_80253DD0(lbl_8063D558->_0c0[3]) == 3) {
                lbl_8063D558->_128 = 0x9C;
            }
            break;
        case 0x9C:
            fn_80253DF0(lbl_8063D558->_0c0[3], 8, FALSE);
            fn_80253DF0(lbl_8063D558->_0c0[31], 8, FALSE);
            lbl_8063D558->_128 = 7;
            break;
        case 0x93:
            if (fn_80253DD0(lbl_8063D558->_0c0[4]) == 3) {
                fn_800598F8(0, 0);
                fn_800599C8(1, 0, 0, 2, 0, 0);
                fn_800599C8(2, 0, 1, 0, 0, 0);
                lbl_8063D558->_128 = 0x94;
            }
            break;
        case 0x94: {
            u32 button = fn_80059A6C(0, 2, 0, 1);
            if (button & 0x80000000) {
                switch (button & 0xFFFF) {
                    case 1:
                        fn_80253DB0(lbl_8063D558->_0c0[4], 2, 0);
                        lbl_8063D558->_128 = 0x95;
                        lbl_8063D558->_120 = 1;
                        break;
                    case 2:
                        fn_80253DB0(lbl_8063D558->_0c0[4], 3, 0);
                        lbl_8063D558->_128 = 0x95;
                        lbl_8063D558->_120 = 2;
                        break;
                }
            } else {
                switch (button) {
                    case 1: fn_80253DB0(lbl_8063D558->_0c0[4], 0, 0); break;
                    case 2: fn_80253DB0(lbl_8063D558->_0c0[4], 1, 0); break;
                }
            }
            break;
        }
        case 0x95:
            if (fn_80253DD0(lbl_8063D558->_0c0[4]) == 3) {
                lbl_8063D558->_128 = 0x96;
                if (lbl_8063D558->_120 == 1) {
                    fn_80253DB0(lbl_8063D558->_0c0[4], 7, 0);
                    lbl_8063D558->_974_10 = FALSE;
                    fn_80162FD4();
                    lbl_8063D558->_974_17 = FALSE;
                    fn_80056358(FALSE, FALSE, FALSE, 0, FALSE);
                    for (u32 i = 0; i < 8; i++) {
                        lbl_8063D558->_1d0[i] = NULL;
                        lbl_8063D558->_1f0[i] = NULL;
                    }
                    lbl_8063D558->_240 = 0;
                    lbl_8063D558->_23c = 0;
                    lbl_8063D558->_12c = 3;
                } else {
                    fn_80253DB0(lbl_8063D558->_0c0[4], 5, 0);
                }
            }
            break;
        case 0x96:
            if (fn_80253DD0(lbl_8063D558->_0c0[4]) == 3) {
                if (lbl_8063D558->_120 == 1) {
                    fn_80253DB0(lbl_8063D558->_0c0[4], 8, 0);
                } else {
                    fn_80253DF0(lbl_8063D558->_0c0[4], 8, FALSE);
                }
                lbl_8063D558->_128 = 0x97;
            }
            break;
        case 0x97:
            if (lbl_8063D558->_120 == 2) {
                fn_80253DB0(lbl_8063D558->_0c0[3], 2, 0);
                fn_800598F8(0, 0);
                lbl_8063D558->_248 = TRUE;
                fn_800599C8(1, 0, 0, 0, 2, 0);
                fn_800599C8(2, 1, 0, 0, 0, 0);
                lbl_8063D558->_128 = 14;
            } else if (fn_80253DD0(lbl_8063D558->_0c0[4]) == 3) {
                if (fn_80059A6C(0x80, 0, 0, 1) != 0) {
                    fn_80253DB0(lbl_8063D558->_0c0[4], 10, 0);
                    lbl_8063D558->_128 = 0x98;
                }
            }
            break;
        case 0x98:
            if (fn_80253DD0(lbl_8063D558->_0c0[4]) == 3) {
                fn_80253DF0(lbl_8063D558->_0c0[4], 8, FALSE);
                lbl_8063D558->_128 = 0x9C;
            }
            break;
        // The list of the stadiums.
        case 0x1E:
            fn_800563EC(14, FALSE);
            fn_80253DF0(lbl_8063D558->_0c0[11], 8, TRUE);
            fn_80253DB0(lbl_8063D558->_0c0[11], 14, 0);
            fn_80253DF0(lbl_8063D558->_0c0[1], 8, TRUE);
            fn_80253DB0(lbl_8063D558->_0c0[1], 4, 0);
            fn_80253DF0(lbl_8063D558->_0c0[12], 8, TRUE);
            fn_80253DB0(lbl_8063D558->_0c0[12], 6, 0);
            lbl_8063D558->_128 = 0x1F;
            lbl_8063D558->_160 = lbl_8063D558->_18e;
            lbl_8063D558->_16a = 1;
            break;
        case 0x1F:
            if (fn_80253DD0(lbl_8063D558->_0c0[11]) == 3) {
                lbl_8063D558->_128 = 0x20;
                lbl_8063D558->_974_16 = FALSE;
                fn_800598F8(0, 0);
                fn_800599C8(1, 0x50, 0, 7, 2, 0);
                fn_800599C8(2, 1, 0, 7, 3, 0);
                fn_800599C8(3, 2, 0, 8, 4, 0);
                fn_800599C8(4, 3, 0, 8, 5, 0);
                fn_800599C8(5, 4, 0, 8, 6, 0);
                fn_800599C8(6, 5, 0, 0x63, 0x5A, 0);
                fn_800599C8(7, 0, 2, 0, 8, 0);
                fn_800599C8(8, 7, 4, 0, 0x63, 0);
                fn_800599C8(0x63, 8, 6, 0, 0, 0);
                fn_800599C8(0x50, 0, 0, 0, 0, 0);
                fn_800599C8(0x5A, 0, 0, 0, 0, 0);
            }
            break;
        case 0x20: {
            u32 button = fn_80059A6C(0x3F, (u8)lbl_8063D558->_160, 0, 1);
            if (button != 0) {
                lbl_8063D558->_160 = button & 0xFFFF;
                if (button & 0x80000000) {
                    int sound = 0;
                    switch (lbl_8063D558->_160) {
                        case 1:
                            if (lbl_8063D558->_168 >= 1) {
                                fn_80253DB0(lbl_8063D558->_0c0[11], 6, 0);
                                fn_80253DB0(lbl_8063D558->_0c0[1], 2, 0);
                                fn_80253DB0(lbl_8063D558->_0c0[12], 4, 0);
                                sound = 1;
                                lbl_8063D558->_128 = 0x21;
                                lbl_8063D558->_16a = 1;
                            }
                            break;
                        case 2:
                            if (lbl_8063D558->_168 >= 2) {
                                fn_80253DB0(lbl_8063D558->_0c0[11], 7, 0);
                                fn_80253DB0(lbl_8063D558->_0c0[1], 2, 0);
                                fn_80253DB0(lbl_8063D558->_0c0[12], 4, 0);
                                sound = 1;
                                lbl_8063D558->_128 = 0x21;
                                lbl_8063D558->_16a = 2;
                            }
                            break;
                        case 3:
                            if (lbl_8063D558->_168 >= 3) {
                                fn_80253DB0(lbl_8063D558->_0c0[11], 8, 0);
                                fn_80253DB0(lbl_8063D558->_0c0[1], 2, 0);
                                fn_80253DB0(lbl_8063D558->_0c0[12], 4, 0);
                                sound = 1;
                                lbl_8063D558->_128 = 0x21;
                                lbl_8063D558->_16a = 3;
                            }
                            break;
                        case 4:
                            if (lbl_8063D558->_168 >= 4) {
                                fn_80253DB0(lbl_8063D558->_0c0[11], 9, 0);
                                fn_80253DB0(lbl_8063D558->_0c0[1], 2, 0);
                                fn_80253DB0(lbl_8063D558->_0c0[12], 4, 0);
                                sound = 1;
                                lbl_8063D558->_128 = 0x21;
                                lbl_8063D558->_16a = 4;
                            }
                            break;
                        case 5:
                            if (lbl_8063D558->_168 >= 5) {
                                fn_80253DB0(lbl_8063D558->_0c0[11], 10, 0);
                                fn_80253DB0(lbl_8063D558->_0c0[1], 2, 0);
                                fn_80253DB0(lbl_8063D558->_0c0[12], 4, 0);
                                sound = 1;
                                lbl_8063D558->_128 = 0x21;
                                lbl_8063D558->_16a = 5;
                            }
                            break;
                        case 6:
                            if (lbl_8063D558->_168 >= 6) {
                                fn_80253DB0(lbl_8063D558->_0c0[11], 11, 0);
                                fn_80253DB0(lbl_8063D558->_0c0[1], 2, 0);
                                fn_80253DB0(lbl_8063D558->_0c0[12], 4, 0);
                                sound = 1;
                                lbl_8063D558->_128 = 0x21;
                                lbl_8063D558->_16a = 6;
                            }
                            break;
                        case 7:
                            if (lbl_8063D558->_164 != 0) {
                                fn_80253DB0(lbl_8063D558->_0c0[11], 15, 0);
                                fn_80253DB0(lbl_8063D558->_0c0[1], 2, 0);
                                fn_80253DB0(lbl_8063D558->_0c0[12], 4, 0);
                                lbl_8063D558->_128 = 0x22;
                                fn_8000B170(0x223, 0, 1.0f);
                            } else {
                                fn_8000B170(0x222, 0, 1.0f);
                            }
                            break;
                        case 8:
                            if (lbl_8063D558->_164 + 6 < lbl_8063D558->_168) {
                                fn_80253DB0(lbl_8063D558->_0c0[11], 16, 0);
                                fn_80253DB0(lbl_8063D558->_0c0[1], 2, 0);
                                fn_80253DB0(lbl_8063D558->_0c0[12], 4, 0);
                                lbl_8063D558->_128 = 0x22;
                                lbl_8063D558->_166 = lbl_8063D558->_164 + 1;
                                lbl_8063D558->_16c = 16;
                                fn_8000B170(0x223, 0, 1.0f);
                            } else {
                                fn_8000B170(0x222, 0, 1.0f);
                            }
                            break;
                        case 0x63:
                        case 0xFFFF:
                            fn_80253DB0(lbl_8063D558->_0c0[11], 12, 0);
                            fn_80253DB0(lbl_8063D558->_0c0[1], 1, 0);
                            fn_80253DB0(lbl_8063D558->_0c0[12], 4, 0);
                            sound = 2;
                            lbl_8063D558->_128 = 0x21;
                            lbl_8063D558->_160 = 0x63;
                            break;
                    }
                    if (sound != 0) {
                        fn_8005A4CC(sound);
                    }
                } else {
                    int sound = 0;
                    switch (button) {
                        case 1:
                            fn_80253DB0(lbl_8063D558->_0c0[11], 0, 0);
                            fn_80253DB0(lbl_8063D558->_0c0[1], 2, 0);
                            fn_80253DB0(lbl_8063D558->_0c0[12], 4, 0);
                            sound = 3;
                            if (lbl_8063D558->_168 >= 1) {
                                lbl_8063D558->_16a = 1;
                            }
                            break;
                        case 2:
                            fn_80253DB0(lbl_8063D558->_0c0[11], 1, 0);
                            fn_80253DB0(lbl_8063D558->_0c0[1], 2, 0);
                            fn_80253DB0(lbl_8063D558->_0c0[12], 4, 0);
                            if (lbl_8063D558->_168 >= 2) {
                                lbl_8063D558->_16a = 2;
                            }
                            sound = 3;
                            break;
                        case 3:
                            fn_80253DB0(lbl_8063D558->_0c0[11], 2, 0);
                            fn_80253DB0(lbl_8063D558->_0c0[1], 2, 0);
                            fn_80253DB0(lbl_8063D558->_0c0[12], 4, 0);
                            if (lbl_8063D558->_168 >= 3) {
                                lbl_8063D558->_16a = 3;
                            }
                            sound = 3;
                            break;
                        case 4:
                            fn_80253DB0(lbl_8063D558->_0c0[11], 3, 0);
                            fn_80253DB0(lbl_8063D558->_0c0[1], 2, 0);
                            fn_80253DB0(lbl_8063D558->_0c0[12], 4, 0);
                            if (lbl_8063D558->_168 >= 4) {
                                lbl_8063D558->_16a = 4;
                            }
                            sound = 3;
                            break;
                        case 5:
                            fn_80253DB0(lbl_8063D558->_0c0[11], 4, 0);
                            fn_80253DB0(lbl_8063D558->_0c0[1], 2, 0);
                            fn_80253DB0(lbl_8063D558->_0c0[12], 4, 0);
                            if (lbl_8063D558->_168 >= 5) {
                                lbl_8063D558->_16a = 5;
                            }
                            sound = 3;
                            break;
                        case 6:
                            fn_80253DB0(lbl_8063D558->_0c0[11], 5, 0);
                            fn_80253DB0(lbl_8063D558->_0c0[1], 2, 0);
                            fn_80253DB0(lbl_8063D558->_0c0[12], 4, 0);
                            if (lbl_8063D558->_168 >= 6) {
                                lbl_8063D558->_16a = 6;
                            }
                            sound = 3;
                            break;
                        case 7:
                            fn_80253DB0(lbl_8063D558->_0c0[11], 12, 0);
                            fn_80253DB0(lbl_8063D558->_0c0[1], 2, 0);
                            fn_80253DB0(lbl_8063D558->_0c0[12], 0, 0);
                            sound = 3;
                            break;
                        case 8:
                            fn_80253DB0(lbl_8063D558->_0c0[11], 12, 0);
                            fn_80253DB0(lbl_8063D558->_0c0[1], 2, 0);
                            fn_80253DB0(lbl_8063D558->_0c0[12], 1, 0);
                            sound = 3;
                            break;
                        case 0x63:
                            fn_80253DB0(lbl_8063D558->_0c0[11], 12, 0);
                            fn_80253DB0(lbl_8063D558->_0c0[1], 0, 0);
                            fn_80253DB0(lbl_8063D558->_0c0[12], 4, 0);
                            sound = 3;
                            break;
                        case 0x50:
                            if (lbl_8063D558->_164 != 0) {
                                fn_80253DB0(lbl_8063D558->_0c0[11], 15, 0);
                                fn_80253DB0(lbl_8063D558->_0c0[1], 2, 0);
                                fn_80253DB0(lbl_8063D558->_0c0[12], 4, 0);
                                lbl_8063D558->_128 = 0x22;
                                fn_8000B170(0x223, 0, 1.0f);
                            } else {
                                fn_8000B170(0x222, 0, 1.0f);
                                fn_80253DB0(lbl_8063D558->_0c0[11], 0, 0);
                                fn_80253DB0(lbl_8063D558->_0c0[1], 2, 0);
                                fn_80253DB0(lbl_8063D558->_0c0[12], 4, 0);
                                if (lbl_8063D558->_168 >= 1) {
                                    lbl_8063D558->_16a = 1;
                                }
                            }
                            fn_8005A438(1);
                            break;
                        case 0x5A:
                            if (lbl_8063D558->_164 + 6 < lbl_8063D558->_168) {
                                fn_80253DB0(lbl_8063D558->_0c0[11], 16, 0);
                                fn_80253DB0(lbl_8063D558->_0c0[1], 2, 0);
                                fn_80253DB0(lbl_8063D558->_0c0[12], 4, 0);
                                lbl_8063D558->_128 = 0x22;
                                lbl_8063D558->_166 = lbl_8063D558->_164 + 1;
                                lbl_8063D558->_16c = 16;
                                fn_8000B170(0x223, 0, 1.0f);
                            } else {
                                fn_8000B170(0x222, 0, 1.0f);
                                fn_80253DB0(lbl_8063D558->_0c0[11], 5, 0);
                                fn_80253DB0(lbl_8063D558->_0c0[1], 2, 0);
                                fn_80253DB0(lbl_8063D558->_0c0[12], 4, 0);
                                if (lbl_8063D558->_168 >= 6) {
                                    lbl_8063D558->_16a = 6;
                                }
                            }
                            fn_8005A438(6);
                            break;
                    }
                    if (sound != 0) {
                        if (lbl_8063D558->_974_16) {
                            fn_8005A4CC(sound);
                        } else {
                            lbl_8063D558->_974_16 = TRUE;
                        }
                    }
                }
            }
            break;
        }
        case 0x22:
            if (fn_80253DD0(lbl_8063D558->_0c0[11]) == 3) {
                fn_80253DB0(lbl_8063D558->_0c0[11], 12, 0);
                switch (lbl_8063D558->_160) {
                    case 7:
                        fn_80253DB0(lbl_8063D558->_0c0[12], 0, 0);
                        lbl_8063D558->_166 = lbl_8063D558->_164 - 1;
                        lbl_8063D558->_16c = 12;
                        break;
                    case 8: fn_80253DB0(lbl_8063D558->_0c0[12], 1, 0); break;
                    case 0x50:
                        fn_80253DB0(lbl_8063D558->_0c0[11], 0, 0);
                        lbl_8063D558->_166 = lbl_8063D558->_164 - 1;
                        lbl_8063D558->_16c = 0;
                        break;
                    case 0x5A: fn_80253DB0(lbl_8063D558->_0c0[11], 5, 0); break;
                }
                lbl_8063D558->_128 = 0x20;
            }
            break;
        case 0x21:
            if (lbl_8063D558->_160 == 0x63) {
                if (fn_80253DD0(lbl_8063D558->_0c0[1]) == 3) {
                    lbl_8063D558->_128 = 0x23;
                }
            } else if (fn_80253DD0(lbl_8063D558->_0c0[11]) == 3) {
                lbl_8063D558->_128 = 0x23;
            }
            if (lbl_8063D558->_128 == 0x23) {
                fn_80253DB0(lbl_8063D558->_0c0[11], 13, 0);
                fn_80253DB0(lbl_8063D558->_0c0[1], 3, 0);
                fn_80253DB0(lbl_8063D558->_0c0[12], 5, 0);
            }
            break;
        case 0x23:
            if (fn_80253DD0(lbl_8063D558->_0c0[11]) == 3) {
                fn_80253DF0(lbl_8063D558->_0c0[11], 8, FALSE);
                fn_80253DF0(lbl_8063D558->_0c0[1], 8, FALSE);
                fn_80253DF0(lbl_8063D558->_0c0[12], 8, FALSE);
                if (lbl_8063D558->_160 == 0x63) {
                    lbl_8063D558->_128 = 0x16;
                } else {
                    lbl_8063D558->_128 = 0x24;
                    switch (lbl_8063D558->_16e[lbl_8063D558->_164 + lbl_8063D558->_160 - 1]) {
                        case 0x29C6: lbl_8063D558->_14c->_0010 = 0x3E8; break;
                        case 0x29C7: lbl_8063D558->_14c->_0010 = 0x3E9; break;
                        case 0x29C8: lbl_8063D558->_14c->_0010 = 0x3EA; break;
                        case 0x29C9: lbl_8063D558->_14c->_0010 = 0x3EB; break;
                        case 0x29CA: lbl_8063D558->_14c->_0010 = 0x3EC; break;
                        case 0x29CB: lbl_8063D558->_14c->_0010 = 0x3ED; break;
                        case 0x29CC: lbl_8063D558->_14c->_0010 = 0x3EE; break;
                        case 0x29CD: lbl_8063D558->_14c->_0010 = 0x3F0; break;
                        case 0x29CE: lbl_8063D558->_14c->_0010 = 0x3EF; break;
                        case 0x29CF: lbl_8063D558->_14c->_0010 = 0x3F1; break;
                        default:     lbl_8063D558->_14c->_0010 = 0x3F2; break;
                    }
                    lbl_8063D558->_18e = lbl_8063D558->_160;
                }
            }
            break;
        // The settings of the battle.
        case 0x24: {
            u32 isVisible;
            fn_80253E4C(lbl_8063D558->_0c0[0], 8, &isVisible);
            if (!isVisible) {
                fn_80253DF0(lbl_8063D558->_0c0[0], 8, TRUE);
                fn_80253DB0(lbl_8063D558->_0c0[0], 2, 0);
            }

            fn_800563EC(14, FALSE);
            lbl_8063D558->_12c = 10;
            fn_80253DF0(lbl_8063D558->_0c0[13], 8, TRUE);
            fn_80253DB0(lbl_8063D558->_0c0[13], 8, 0);
            fn_80253DF0(lbl_8063D558->_0c0[1], 8, TRUE);
            fn_80253DB0(lbl_8063D558->_0c0[1], 4, 0);
            lbl_8063D558->_128 = 0x25;
            lbl_8063D558->_160 = 3;
            if (lbl_8063D558->_974_14) {
                lbl_8063D558->_14c->_0008 = 2;
                lbl_8063D558->_14c->_0004_31_28 = 0;
                fn_8011DDA8(0);
                lbl_8063D558->_14c->_008a._06 = 7;
            }
            break;
        }
        case 0x25:
            if (fn_80253DD0(lbl_8063D558->_0c0[13]) == 3) {
                lbl_8063D558->_128 = 0x26;
                fn_800598F8(0, 0);
                fn_800599C8(1, 0, 0, 2, 3, 0);
                fn_800599C8(2, 0, 1, 0, 3, 0);
                fn_800599C8(3, 1, 0, 0, 0x63, 0);
                fn_800599C8(0x63, 3, 3, 0, 0, 0);
                if (lbl_8063D558->_974_14) {
                    fn_800598F8(0, 0);
                    fn_800599C8(2, 0, 0, 0, 3, 0);
                    fn_800599C8(3, 2, 0, 0, 0x63, 0);
                    fn_800599C8(0x63, 3, 3, 0, 0, 0);
                }
            }
            break;
        case 0x26: {
            u32 button = fn_80059A6C(0x29, 3, 0, 1);
            if (button != 0) {
                lbl_8063D558->_160 = button & 0xFFFF;
                if (button & 0x80000000) {
                    int sound = 0;
                    switch (lbl_8063D558->_160) {
                        case 1:
                            fn_80253DB0(lbl_8063D558->_0c0[13], 3, 0);
                            fn_80253DB0(lbl_8063D558->_0c0[1], 2, 0);
                            lbl_8063D558->_128 = 0x27;
                            sound = 1;
                            break;
                        case 2:
                            if (lbl_8063D558->_14c->_0008 != 4) {
                                fn_80253DB0(lbl_8063D558->_0c0[13], 4, 0);
                                fn_80253DB0(lbl_8063D558->_0c0[1], 2, 0);
                                lbl_8063D558->_128 = 0x27;
                                sound = 1;
                            }
                            break;
                        case 3:
                            fn_80253DB0(lbl_8063D558->_0c0[13], 5, 0);
                            fn_80253DB0(lbl_8063D558->_0c0[1], 2, 0);
                            lbl_8063D558->_128 = 0x27;
                            sound = 1;
                            break;
                        case 0x63:
                        case 0xFFFF:
                            fn_80253DB0(lbl_8063D558->_0c0[13], 6, 0);
                            fn_80253DB0(lbl_8063D558->_0c0[1], 1, 0);
                            lbl_8063D558->_128 = 0x27;
                            lbl_8063D558->_160 = 0x63;
                            sound = 2;
                            break;
                    }
                    if (sound != 0) {
                        fn_8005A4CC(sound);
                    }
                } else {
                    switch (button) {
                        case 1:
                            fn_80253DB0(lbl_8063D558->_0c0[13], 0, 0);
                            fn_80253DB0(lbl_8063D558->_0c0[1], 2, 0);
                            lbl_8063D558->_160 = 1;
                            break;
                        case 2:
                            fn_80253DB0(lbl_8063D558->_0c0[13], 1, 0);
                            fn_80253DB0(lbl_8063D558->_0c0[1], 2, 0);
                            lbl_8063D558->_160 = 2;
                            break;
                        case 3:
                            fn_80253DB0(lbl_8063D558->_0c0[13], 2, 0);
                            fn_80253DB0(lbl_8063D558->_0c0[1], 2, 0);
                            lbl_8063D558->_160 = 3;
                            break;
                        case 0x63:
                            fn_80253DB0(lbl_8063D558->_0c0[13], 6, 0);
                            fn_80253DB0(lbl_8063D558->_0c0[1], 0, 0);
                            lbl_8063D558->_160 = 0x63;
                            break;
                    }
                }
            }
            break;
        }
        case 0x27:
            if (lbl_8063D558->_160 == 0x63) {
                if (fn_80253DD0(lbl_8063D558->_0c0[1]) == 3) {
                    lbl_8063D558->_128 = 0x28;
                }
            } else if (fn_80253DD0(lbl_8063D558->_0c0[13]) == 3) {
                lbl_8063D558->_128 = 0x28;
            }
            if (lbl_8063D558->_128 == 0x28) {
                fn_80253DB0(lbl_8063D558->_0c0[13], 7, 0);
                fn_80253DB0(lbl_8063D558->_0c0[1], 3, 0);
                fn_80253DB0(lbl_8063D558->_0c0[0], 1, 0);
            }
            break;
        case 0x28:
            if (fn_80253DD0(lbl_8063D558->_0c0[13]) == 3) {
                fn_80253DF0(lbl_8063D558->_0c0[13], 8, FALSE);
                fn_80253DF0(lbl_8063D558->_0c0[1], 8, FALSE);
                fn_80253DF0(lbl_8063D558->_0c0[0], 8, FALSE);
                switch (lbl_8063D558->_160) {
                    case 0x63: lbl_8063D558->_128 = 0x1E; break;
                    case 1:    lbl_8063D558->_128 = 0x2E; break;
                    case 2:    lbl_8063D558->_128 = 0x29; break;
                    case 3:    lbl_8063D558->_128 = 0x41; break;
                }
            }
            break;
        // The choice between a single, a double and an exchange battle.
        case 0x29: {
            u32 isVisible;
            fn_80253E4C(lbl_8063D558->_0c0[0], 8, &isVisible);
            if (!isVisible) {
                fn_80253DF0(lbl_8063D558->_0c0[0], 8, TRUE);
                fn_80253DB0(lbl_8063D558->_0c0[0], 2, 0);
            }

            fn_80253DF0(lbl_8063D558->_0c0[14], 8, TRUE);
            fn_80253DB0(lbl_8063D558->_0c0[14], 8, 0);
            fn_80253DF0(lbl_8063D558->_0c0[1], 8, TRUE);
            fn_80253DB0(lbl_8063D558->_0c0[1], 4, 0);
            lbl_8063D558->_128 = 0x2A;
            break;
        }
        case 0x2A:
            if (fn_80253DD0(lbl_8063D558->_0c0[14]) == 3) {
                lbl_8063D558->_128 = 0x2B;
                fn_800598F8(0, 0);
                fn_800599C8(1, 0, 0, 2, 0x63, 0);
                fn_800599C8(2, 0, 1, 3, 0x63, 0);
                fn_800599C8(3, 0, 2, 0, 0x63, 0);
                fn_800599C8(0x63, 3, 1, 0, 0, 0);
                if (lbl_8063D558->_14c->_0008 == 2) {
                    if (lbl_8063D558->_974_14) {
                        lbl_8063D558->_160 = 3;
                    } else {
                        lbl_8063D558->_160 = 1;
                    }
                } else {
                    lbl_8063D558->_160 = 2;
                }
            }
            break;
        case 0x2B: {
            u32 button = fn_80059A6C(0x29, (u8)lbl_8063D558->_160, 0, 1);
            if (button != 0) {
                lbl_8063D558->_160 = button & 0xFFFF;
                if (button & 0x80000000) {
                    int sound = 0;
                    switch (lbl_8063D558->_160) {
                        case 1:
                            fn_80253DB0(lbl_8063D558->_0c0[14], 1, 0);
                            fn_80253DB0(lbl_8063D558->_0c0[1], 2, 0);
                            lbl_8063D558->_128 = 0x2C;
                            sound = 1;
                            break;
                        case 2:
                            fn_80253DB0(lbl_8063D558->_0c0[14], 3, 0);
                            fn_80253DB0(lbl_8063D558->_0c0[1], 2, 0);
                            lbl_8063D558->_128 = 0x2C;
                            sound = 1;
                            break;
                        case 3:
                            fn_80253DB0(lbl_8063D558->_0c0[14], 5, 0);
                            fn_80253DB0(lbl_8063D558->_0c0[1], 2, 0);
                            lbl_8063D558->_128 = 0x2C;
                            sound = 1;
                            break;
                        case 0x63:
                        case 0xFFFF:
                            fn_80253DB0(lbl_8063D558->_0c0[14], 6, 0);
                            fn_80253DB0(lbl_8063D558->_0c0[1], 1, 0);
                            lbl_8063D558->_128 = 0x2C;
                            lbl_8063D558->_160 = 0x63;
                            sound = 2;
                            break;
                    }
                    if (sound != 0) {
                        fn_8005A4CC(sound);
                    }
                } else {
                    switch (button) {
                        case 1:
                            fn_80253DB0(lbl_8063D558->_0c0[14], 0, 0);
                            fn_80253DB0(lbl_8063D558->_0c0[1], 2, 0);
                            break;
                        case 2:
                            fn_80253DB0(lbl_8063D558->_0c0[14], 2, 0);
                            fn_80253DB0(lbl_8063D558->_0c0[1], 2, 0);
                            break;
                        case 3:
                            fn_80253DB0(lbl_8063D558->_0c0[14], 4, 0);
                            fn_80253DB0(lbl_8063D558->_0c0[1], 2, 0);
                            break;
                        case 0x63:
                            fn_80253DB0(lbl_8063D558->_0c0[14], 6, 0);
                            fn_80253DB0(lbl_8063D558->_0c0[1], 0, 0);
                            break;
                    }
                }
            }
            break;
        }
        case 0x2C:
            if (lbl_8063D558->_160 == 0x63) {
                if (fn_80253DD0(lbl_8063D558->_0c0[1]) == 3) {
                    lbl_8063D558->_128 = 0x2D;
                }
            } else if (fn_80253DD0(lbl_8063D558->_0c0[14]) == 3) {
                lbl_8063D558->_128 = 0x2D;
            }
            if (lbl_8063D558->_128 == 0x2D) {
                fn_80253DB0(lbl_8063D558->_0c0[14], 7, 0);
                fn_80253DB0(lbl_8063D558->_0c0[1], 3, 0);
                fn_80253DB0(lbl_8063D558->_0c0[0], 1, 0);
            }
            break;
        case 0x2D:
            if (fn_80253DD0(lbl_8063D558->_0c0[14]) == 3) {
                fn_80253DF0(lbl_8063D558->_0c0[14], 8, FALSE);
                fn_80253DF0(lbl_8063D558->_0c0[1], 8, FALSE);
                fn_80253DF0(lbl_8063D558->_0c0[0], 8, FALSE);
                switch (lbl_8063D558->_160) {
                    case 1:
                        lbl_8063D558->_14c->_0008 = 2;
                        fn_8011DDA8(lbl_8063D558->_14c->_0004_31_28);
                        lbl_8063D558->_974_14 = FALSE;
                        break;
                    case 2:
                        lbl_8063D558->_14c->_0008 = 1;
                        fn_8011DDA8(lbl_8063D558->_14c->_0004_31_28);
                        lbl_8063D558->_974_14 = FALSE;
                        break;
                    case 3: lbl_8063D558->_974_14 = TRUE; break;
                }
                if (lbl_8063D558->_974_14) {
                    lbl_8063D558->_14c->_0008 = 2;
                    lbl_8063D558->_14c->_0004_31_28 = 0;
                    fn_8011DDA8(0);
                    lbl_8063D558->_14c->_008a._06 = 7;
                }
                lbl_8063D558->_128 = 0x24;
            }
            break;
        // The screen of the rules, which is the object of 8009F6C4.
        case 0x2E:
            fn_80162940(0x25F, 0, TRUE);
            lbl_8063D558->_974_11 = TRUE;
            fn_8009F700();
            lbl_8063D558->_128 = 0x2F;
            break;
        case 0x2F:
            fn_8009FD54(NULL, NULL);
            lbl_8063D558->_128 = 0x30;
            break;
        case 0x30: {
            u16 rule = fn_800A04B0();
            switch (rule) {
                case 0xFFFF: break;
                case 0x8000:
                    fn_8009FC9C();
                    fn_80162940(0x25F, 1, TRUE);
                    lbl_8063D558->_974_11 = FALSE;
                    fn_80253DF0(lbl_8063D558->_0c0[13], 8, TRUE);
                    fn_80253DB0(lbl_8063D558->_0c0[1], 4, 0);
                    lbl_8063D558->_128 = 0x24;
                    break;
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                    lbl_8063D558->_14c->_0004_31_28 = rule;
                    fn_8011DDA8(rule);
                    if (lbl_8063D558->_974_14) {
                        lbl_8063D558->_14c->_0004_31_28 = 0;
                        fn_8011DDA8(0);
                        lbl_8063D558->_14c->_008a._06 = 7;
                    }
                    fn_8009FC9C();
                    fn_80162940(0x25F, 1, TRUE);
                    lbl_8063D558->_974_11 = FALSE;
                    fn_80253DF0(lbl_8063D558->_0c0[13], 8, TRUE);
                    fn_80253DB0(lbl_8063D558->_0c0[1], 4, 0);
                    lbl_8063D558->_128 = 0x24;
                    break;
            }
            break;
        }
        case 0x31: lbl_8063D558->_128 = 0x32; break;
        case 0x32: lbl_8063D558->_128 = 0x33; break;
        case 0x33: lbl_8063D558->_128 = 0x34; break;
        case 0x34: lbl_8063D558->_128 = 0x35; break;
        case 0x35: lbl_8063D558->_128 = 0x36; break;
        case 0x36: lbl_8063D558->_128 = 0x37; break;
        case 0x37: lbl_8063D558->_128 = 0x24; break;
        // The table of the knockout mode, one layout for each number of players, and the players of the next battle.
        case 0x4A:
            fn_8012DBA8(0x4F);
            lbl_8063D558->_1939++;
            fn_80253DF0(lbl_8063D558->_0c0[(u16)(lbl_8063D558->_24c + 36)], 8, TRUE);
            fn_80253DB0(lbl_8063D558->_0c0[(u16)(lbl_8063D558->_24c + 36)], 1, 0);
            lbl_8063D558->_12c = 12;
            fn_80253DF0(lbl_8063D558->_0c0[0], 8, TRUE);
            fn_80253DB0(lbl_8063D558->_0c0[0], 2, 0);
            lbl_8063D558->_128 = 0x4B;
            break;
        case 0x4B:
            fn_8012DBA8(0x4F);
            if (fn_80253DD0(lbl_8063D558->_0c0[(u16)(lbl_8063D558->_24c + 36)]) == 3) {
                lbl_8063D558->_128 = 0x4C;
                lbl_8063D558->_150 = fn_8015F7A0();
            }
            break;
        case 0x4C:
            fn_8012DBA8(0x4F);
            if (fn_8015F7A0() - lbl_8063D558->_150 >= 5.0) {
                lbl_8063D558->_128 = 0x4D;
                fn_80253DB0(lbl_8063D558->_0c0[(u16)(lbl_8063D558->_24c + 36)], 0, 0);
                fn_80253DB0(lbl_8063D558->_0c0[0], 1, 0);
            }
            break;
        case 0x4D:
            fn_8012DBA8(0x4F);
            if (fn_80253DD0(lbl_8063D558->_0c0[(u16)(lbl_8063D558->_24c + 36)]) == 3) {
                fn_80253DF0(lbl_8063D558->_0c0[(u16)(lbl_8063D558->_24c + 36)], 8, FALSE);
                fn_80253DF0(lbl_8063D558->_0c0[0], 8, FALSE);
                lbl_8063D558->_128 = 0x4E;
            }
            break;
        case 0x4E:
            fn_8012DBA8(0x4F);
            if (lbl_8063D558->_14c->_0004_27_24 == 15) {
                lbl_8063D558->_128 = 0x16;
            } else {
                lbl_8063D558->_14c->_0004_22 = FALSE;
                switch (lbl_8063D558->_24c) {
                    case 3:
                        switch (lbl_8063D558->_1939) {
                            case 1: fn_8012D1DC(1, 2); break;
                            case 2: {
                                u8 first;
                                u8 second;
                                if (lbl_8063D558->_14c->_001c[50] == 0) {
                                    first = 1;
                                } else {
                                    first = 2;
                                }
                                second = 3;
                                fn_8012D1DC(first, second);
                                lbl_8063D558->_14c->_0004_22 = TRUE;
                                break;
                            }
                        }
                        break;
                    case 4:
                        switch (lbl_8063D558->_1939) {
                            case 1: fn_8012D1DC(1, 2); break;
                            case 2: fn_8012D1DC(3, 4); break;
                            case 3: {
                                u8 first;
                                u8 second;
                                if (lbl_8063D558->_14c->_001c[50] == 0) {
                                    first = 1;
                                } else {
                                    first = 2;
                                }
                                if (lbl_8063D558->_14c->_001c[51] == 0) {
                                    second = 3;
                                } else {
                                    second = 4;
                                }
                                fn_8012D1DC(first, second);
                                lbl_8063D558->_14c->_0004_22 = TRUE;
                                break;
                            }
                        }
                        break;
                    case 5:
                        switch (lbl_8063D558->_1939) {
                            case 1: fn_8012D1DC(1, 2); break;
                            case 2: fn_8012D1DC(4, 5); break;
                            case 3: {
                                u8 first;
                                u8 second;
                                if (lbl_8063D558->_14c->_001c[50] == 0) {
                                    first = 1;
                                } else {
                                    first = 2;
                                }
                                second = 3;
                                fn_8012D1DC(first, second);
                                break;
                            }
                            case 4: {
                                u8 first;
                                u8 second;
                                if (lbl_8063D558->_14c->_001c[52] == 0) {
                                    if (lbl_8063D558->_14c->_001c[50] == 0) {
                                        first = 1;
                                    } else {
                                        first = 2;
                                    }
                                } else {
                                    first = 3;
                                }
                                if (lbl_8063D558->_14c->_001c[51] == 0) {
                                    second = 4;
                                } else {
                                    second = 5;
                                }
                                fn_8012D1DC(first, second);
                                lbl_8063D558->_14c->_0004_22 = TRUE;
                                break;
                            }
                        }
                        break;
                    case 6:
                        switch (lbl_8063D558->_1939) {
                            case 1: fn_8012D1DC(1, 2); break;
                            case 2: fn_8012D1DC(4, 5); break;
                            case 3: {
                                u8 first;
                                u8 second;
                                if (lbl_8063D558->_14c->_001c[50] == 0) {
                                    first = 1;
                                } else {
                                    first = 2;
                                }
                                second = 3;
                                fn_8012D1DC(first, second);
                                break;
                            }
                            case 4: {
                                u8 first;
                                u8 second;
                                if (lbl_8063D558->_14c->_001c[51] == 0) {
                                    first = 4;
                                } else {
                                    first = 5;
                                }
                                second = 6;
                                fn_8012D1DC(first, second);
                                break;
                            }
                            case 5: {
                                u8 first;
                                u8 second;
                                if (lbl_8063D558->_14c->_001c[52] == 0) {
                                    if (lbl_8063D558->_14c->_001c[50] == 0) {
                                        first = 1;
                                    } else {
                                        first = 2;
                                    }
                                } else {
                                    first = 3;
                                }
                                if (lbl_8063D558->_14c->_001c[53] == 0) {
                                    if (lbl_8063D558->_14c->_001c[51] == 0) {
                                        second = 4;
                                    } else {
                                        second = 5;
                                    }
                                } else {
                                    second = 6;
                                }
                                fn_8012D1DC(first, second);
                                lbl_8063D558->_14c->_0004_22 = TRUE;
                                break;
                            }
                        }
                        break;
                    case 7:
                        switch (lbl_8063D558->_1939) {
                            case 1: fn_8012D1DC(1, 2); break;
                            case 2: fn_8012D1DC(3, 4); break;
                            case 3: fn_8012D1DC(5, 6); break;
                            case 4: {
                                u8 first;
                                u8 second;
                                if (lbl_8063D558->_14c->_001c[50] == 0) {
                                    first = 1;
                                } else {
                                    first = 2;
                                }
                                if (lbl_8063D558->_14c->_001c[51] == 0) {
                                    second = 3;
                                } else {
                                    second = 4;
                                }
                                fn_8012D1DC(first, second);
                                break;
                            }
                            case 5: {
                                u8 first;
                                u8 second;
                                if (lbl_8063D558->_14c->_001c[52] == 0) {
                                    first = 5;
                                } else {
                                    first = 6;
                                }
                                second = 7;
                                fn_8012D1DC(first, second);
                                break;
                            }
                            case 6: {
                                u8 first;
                                u8 second;
                                if (lbl_8063D558->_14c->_001c[53] == 0) {
                                    if (lbl_8063D558->_14c->_001c[50] == 0) {
                                        first = 1;
                                    } else {
                                        first = 2;
                                    }
                                } else {
                                    if (lbl_8063D558->_14c->_001c[51] == 0) {
                                        first = 3;
                                    } else {
                                        first = 4;
                                    }
                                }
                                if (lbl_8063D558->_14c->_001c[54] == 0) {
                                    if (lbl_8063D558->_14c->_001c[52] == 0) {
                                        second = 5;
                                    } else {
                                        second = 6;
                                    }
                                } else {
                                    second = 7;
                                }
                                fn_8012D1DC(first, second);
                                lbl_8063D558->_14c->_0004_22 = TRUE;
                                break;
                            }
                        }
                        break;
                    case 8:
                        switch (lbl_8063D558->_1939) {
                            case 1: fn_8012D1DC(1, 2); break;
                            case 2: fn_8012D1DC(3, 4); break;
                            case 3: fn_8012D1DC(5, 6); break;
                            case 4: fn_8012D1DC(7, 8); break;
                            case 5: {
                                u8 first;
                                u8 second;
                                if (lbl_8063D558->_14c->_001c[50] == 0) {
                                    first = 1;
                                } else {
                                    first = 2;
                                }
                                if (lbl_8063D558->_14c->_001c[51] == 0) {
                                    second = 3;
                                } else {
                                    second = 4;
                                }
                                fn_8012D1DC(first, second);
                                break;
                            }
                            case 6: {
                                u8 first;
                                u8 second;
                                if (lbl_8063D558->_14c->_001c[52] == 0) {
                                    first = 5;
                                } else {
                                    first = 6;
                                }
                                if (lbl_8063D558->_14c->_001c[53] == 0) {
                                    second = 7;
                                } else {
                                    second = 8;
                                }
                                fn_8012D1DC(first, second);
                                break;
                            }
                            case 7: {
                                u8 first;
                                u8 second;
                                if (lbl_8063D558->_14c->_001c[54] == 0) {
                                    if (lbl_8063D558->_14c->_001c[50] == 0) {
                                        first = 1;
                                    } else {
                                        first = 2;
                                    }
                                } else {
                                    if (lbl_8063D558->_14c->_001c[51] == 0) {
                                        first = 3;
                                    } else {
                                        first = 4;
                                    }
                                }
                                if (lbl_8063D558->_14c->_001c[55] == 0) {
                                    if (lbl_8063D558->_14c->_001c[52] == 0) {
                                        second = 5;
                                    } else {
                                        second = 6;
                                    }
                                } else {
                                    if (lbl_8063D558->_14c->_001c[53] == 0) {
                                        second = 7;
                                    } else {
                                        second = 8;
                                    }
                                }
                                fn_8012D1DC(first, second);
                                lbl_8063D558->_14c->_0004_22 = TRUE;
                                break;
                            }
                        }
                        break;
                }
                lbl_8063D558->_128 = 0x56;
            }
            break;
        case 0x4F:
            fn_80253DF0(lbl_8063D558->_0c0[(u16)(lbl_8063D558->_24c + 36)], 8, FALSE);
            fn_80253DF0(lbl_8063D558->_0c0[0], 8, FALSE);
            lbl_8063D558->_128 = 0x50;
            break;
        case 0x50:
            lbl_8063D558->_240 = 0;
            for (u32 i = 0; i < 8; i++) {
                if (lbl_8063D558->_1d0[(u16)i] != NULL) {
                    fn_80166B3C(lbl_8063D558->_1d0[(u16)i]);
                    lbl_8063D558->_240++;
                }
            }
            lbl_8063D558->_128 = 0x16;
            break;
        // The choice of the partners of the multi mode.
        case 0x51:
            lbl_8063D558->_12c = 11;
            fn_80253DF0(lbl_8063D558->_0c0[0], 8, TRUE);
            fn_80253DB0(lbl_8063D558->_0c0[0], 2, 0);
            fn_80253DF0(lbl_8063D558->_0c0[45], 8, TRUE);
            fn_80253DB0(lbl_8063D558->_0c0[45], 8, 0);
            lbl_8063D558->_128 = 0x52;
            break;
        case 0x52:
            if (fn_80253DD0(lbl_8063D558->_0c0[45]) == 3) {
                lbl_8063D558->_128 = 0x53;
                fn_800598F8(0, 0);
                fn_800599C8(1, 0, 3, 2, 0, 0);
                fn_800599C8(2, 0, 1, 3, 0, 0);
                fn_800599C8(3, 0, 2, 1, 0, 0);
            }
            break;
        case 0x53: {
            u32 button = fn_80059A6C(0, 1, 0, 1);
            if (button != 0) {
                lbl_8063D558->_160 = button & 0xFFFF;
                if (button & 0x80000000) {
                    switch (lbl_8063D558->_160) {
                        case 1:
                            fn_80253DB0(lbl_8063D558->_0c0[45], 1, 0);
                            lbl_8063D558->_128 = 0x54;
                            break;
                        case 2:
                            fn_80253DB0(lbl_8063D558->_0c0[45], 3, 0);
                            lbl_8063D558->_128 = 0x54;
                            break;
                        case 3:
                            fn_80253DB0(lbl_8063D558->_0c0[45], 5, 0);
                            lbl_8063D558->_128 = 0x54;
                            break;
                    }
                } else {
                    switch (button) {
                        case 1: fn_80253DB0(lbl_8063D558->_0c0[45], 0, 0); break;
                        case 2: fn_80253DB0(lbl_8063D558->_0c0[45], 2, 0); break;
                        case 3: fn_80253DB0(lbl_8063D558->_0c0[45], 4, 0); break;
                    }
                }
                lbl_8063D558->_26e = 45;
                lbl_8063D558->_270 = 7;
                fn_8012DBA8(0x7C);
            }
            break;
        }
        case 0x54:
            if (fn_80253DD0(lbl_8063D558->_0c0[45]) == 3) {
                switch (lbl_8063D558->_160) {
                    case 1:
                        lbl_8063D558->_258[0] = 1;
                        lbl_8063D558->_258[1] = 3;
                        lbl_8063D558->_258[2] = 2;
                        lbl_8063D558->_258[3] = 4;
                        break;
                    case 2:
                        lbl_8063D558->_258[0] = 1;
                        lbl_8063D558->_258[1] = 2;
                        lbl_8063D558->_258[2] = 3;
                        lbl_8063D558->_258[3] = 4;
                        break;
                    case 3:
                        lbl_8063D558->_258[0] = 1;
                        lbl_8063D558->_258[1] = 2;
                        lbl_8063D558->_258[2] = 4;
                        lbl_8063D558->_258[3] = 3;
                        break;
                }
                fn_8012D118();
                lbl_8063D558->_128 = 0x55;
                fn_80253DB0(lbl_8063D558->_0c0[0], 1, 0);
                fn_80253DB0(lbl_8063D558->_0c0[45], 7, 0);
            }
            break;
        case 0x55:
            if (fn_80253DD0(lbl_8063D558->_0c0[45]) == 3) {
                fn_80253DF0(lbl_8063D558->_0c0[0], 8, FALSE);
                fn_80253DF0(lbl_8063D558->_0c0[45], 8, FALSE);
                for (u32 i = 0; i < 8; i++) {
                    if (lbl_8063D558->_250[(u8)i] == 1) {
                        fn_8011C99C(1, &lbl_8063D558->_14c->_6c0c[(u8)i]);
                    }
                    if (lbl_8063D558->_250[(u8)i] == 2) {
                        switch (lbl_8063D558->_258[1]) {
                            case 2: fn_8011C99C(2, &lbl_8063D558->_14c->_6c0c[(u8)i]); break;
                            case 3: fn_8011C99C(4, &lbl_8063D558->_14c->_6c0c[(u8)i]); break;
                        }
                    }
                    if (lbl_8063D558->_250[(u8)i] == 3) {
                        switch (lbl_8063D558->_258[2]) {
                            case 2: fn_8011C99C(2, &lbl_8063D558->_14c->_6c0c[(u8)i]); break;
                            case 3: fn_8011C99C(4, &lbl_8063D558->_14c->_6c0c[(u8)i]); break;
                            case 4: fn_8011C99C(8, &lbl_8063D558->_14c->_6c0c[(u8)i]); break;
                        }
                    }
                    if (lbl_8063D558->_250[(u8)i] == 4) {
                        switch (lbl_8063D558->_258[3]) {
                            case 3: fn_8011C99C(4, &lbl_8063D558->_14c->_6c0c[(u8)i]); break;
                            case 4: fn_8011C99C(8, &lbl_8063D558->_14c->_6c0c[(u8)i]); break;
                        }
                    }
                }
                if (lbl_8063D558->_14c->_008a._0c_7 == 2) {
                    fn_8011E0AC(50);
                    lbl_8063D558->_14c->_044c[0] = lbl_8063D558->_14c->_1ffc[0];
                    lbl_8063D558->_14c->_1224[0] = lbl_8063D558->_14c->_2dd4[0];
                    lbl_8063D558->_14c->_044c[1] = lbl_8063D558->_14c->_1ffc[1];
                    lbl_8063D558->_14c->_1224[1] = lbl_8063D558->_14c->_2dd4[1];
                }
                lbl_8063D558->_128 = 0x56;
            }
            break;
        // The announcement of the battle, with the name of its rule.
        case 0x56: {
            u32 message;
            switch (lbl_8063D558->_14c->_0004_31_28) {
                case 0: message = 0x3069; break;
                case 1: message = 0x306A; break;
                case 2: message = 0x306B; break;
                default:
                    fn_8015C308(0xF, lbl_8063D558->_148->_660e2[lbl_8063D558->_14c->_0004_31_28 - 3]);
                    message = 0x3F9;
                    break;
            }
            fn_802503D8(message, lbl_8063D558->_1a74);
            lbl_8063D558->_974_9 = TRUE;
            fn_800097F0();
            if (lbl_8063D558->_1938 == UNK_8011E1FC_MODE_TWO_PLAYERS) {
                fn_80158208(2, lbl_8063D558->_1a74, lbl_8063D558->_974_14);
            } else {
                fn_80158208(3, lbl_8063D558->_1a74, lbl_8063D558->_974_14);
            }
            fn_800561E8();
            lbl_8063D558->_128 = 0x57;
            break;
        }
        case 0x57:
            if (fn_800562F8()) {
                fn_801582DC();
                fn_800097D8();
                lbl_8063D558->_128 = 0x58;
            }
            break;
        case 0x58:
            if (fn_80158438()) {
                lbl_8063D558->_128 = 0x59;
                fn_80158364();
                lbl_8063D558->_974_9 = FALSE;
                fn_800562BC();
            }
            break;
        case 0x59:
            if (fn_800562F8()) {
                lbl_8063D558->_128 = 0x5A;
            }
            break;
        case 0x5A:
            if (lbl_8063D558->_14c->_0008 == 4) {
                lbl_8063D558->_128 = 0x66;
            } else {
                lbl_8063D558->_128 = 0x5B;
            }
            break;
        // Two players select their Pokemon on their Nintendo DS systems.
        case 0x5B:
            fn_80056458(TRUE);
            lbl_8063D558->_19bc[0][0] = lbl_8063D558->_14c->_1ffc[0]._000._004;
            lbl_8063D558->_19bc[1][0] = lbl_8063D558->_14c->_2dd4[0]._000._004;
            for (u32 i = 0; i < MAX_PARTY_SIZE; i++) {
                lbl_8063D558->_195c[0][0][(u16)i] = lbl_8063D558->_14c->_1ffc[0]._1fc[(u16)i].boxMon();
                lbl_8063D558->_195c[1][0][(u16)i] = lbl_8063D558->_14c->_2dd4[0]._1fc[(u16)i].boxMon();
                lbl_8063D558->_19cc[0][0][(u16)i] = 0;
                lbl_8063D558->_19cc[1][0][(u16)i] = 0;
            }
            lbl_8063D558->_19e4[0] = fn_8005A9F8(0x4E);
            lbl_8063D558->_19e4[1] = fn_8005A9F8(0x4D);
            fn_8012DC38(0, 1, 0xFF, 0xFF);
            lbl_8063D558->_12c = 13;
            fn_80253DF0(lbl_8063D558->_0c0[0], 8, TRUE);
            fn_80253DB0(lbl_8063D558->_0c0[0], 2, 0);
            fn_80253DF0(lbl_8063D558->_0c0[46], 8, TRUE);
            fn_80253DB0(lbl_8063D558->_0c0[46], 25, 0);
            lbl_8063D558->_128 = 0x5C;
            break;
        case 0x5C:
            fn_8000B210(10, 0, 1.0f);
            if (fn_80253DD0(lbl_8063D558->_0c0[46]) == 3) {
                lbl_8063D558->_128 = 0x5D;
            }
            break;
        case 0x5D:
            lbl_8063D558->_26e = 46;
            lbl_8063D558->_270 = 24;
            fn_8012DBA8(0x7C);
            if (lbl_8063D558->_128 == 0x5D && fn_8012E208()) {
                fn_8012E81C();
                lbl_8063D558->_128 = 0x65;
            }
            break;
        case 0x65:
            lbl_8063D558->_128 = 0x7E;
            if (lbl_8063D558->_974_14) {
                lbl_8063D558->_128 = 0x71;
            }
            break;
        // The two players exchange a Pokemon before the battle.
        case 0x71:
            lbl_8063D558->_14c->_6c0c[14] = lbl_8063D558->_14c->_044c[0];
            lbl_8063D558->_14c->_6c0c[15] = lbl_8063D558->_14c->_1224[0];
            for (u32 i = 0; i < MAX_PARTY_SIZE; i++) {
                lbl_8063D558->_195c[0][0][(u16)i] = lbl_8063D558->_14c->_6c0c[14]._1fc[(u16)i].boxMon();
                lbl_8063D558->_195c[1][0][(u16)i] = lbl_8063D558->_14c->_6c0c[15]._1fc[(u16)i].boxMon();
            }
            fn_8012DFF0();
            lbl_8063D558->_12c = 14;
            fn_80253DF0(lbl_8063D558->_0c0[0], 8, TRUE);
            fn_80253DB0(lbl_8063D558->_0c0[0], 2, 0);
            fn_80253DF0(lbl_8063D558->_0c0[46], 8, TRUE);
            fn_80253DB0(lbl_8063D558->_0c0[46], 25, 0);
            lbl_8063D558->_128 = 0x72;
            break;
        case 0x72:
            if (fn_80253DD0(lbl_8063D558->_0c0[46]) == 3) {
                lbl_8063D558->_128 = 0x73;
            }
            break;
        case 0x73:
            lbl_8063D558->_26e = 46;
            lbl_8063D558->_270 = 24;
            fn_8012DBA8(0x7C);
            if (lbl_8063D558->_128 == 0x73 && fn_8012E3D4()) {
                fn_8012E950();
                lbl_8063D558->_128 = 0x7E;
            }
            break;
        // Four players select their Pokemon on their Nintendo DS systems.
        case 0x66:
            lbl_8063D558->_19bc[0][0] = lbl_8063D558->_14c->_1ffc[0]._000._004;
            lbl_8063D558->_19bc[0][1] = lbl_8063D558->_14c->_1ffc[1]._000._004;
            lbl_8063D558->_19bc[1][0] = lbl_8063D558->_14c->_2dd4[0]._000._004;
            lbl_8063D558->_19bc[1][1] = lbl_8063D558->_14c->_2dd4[1]._000._004;
            for (u32 i = 0; i < MAX_PARTY_SIZE; i++) {
                lbl_8063D558->_195c[0][0][(u16)i] = lbl_8063D558->_14c->_1ffc[0]._1fc[(u16)i].boxMon();
                lbl_8063D558->_195c[0][1][(u16)i] = lbl_8063D558->_14c->_1ffc[1]._1fc[(u16)i].boxMon();
                lbl_8063D558->_195c[1][0][(u16)i] = lbl_8063D558->_14c->_2dd4[0]._1fc[(u16)i].boxMon();
                lbl_8063D558->_195c[1][1][(u16)i] = lbl_8063D558->_14c->_2dd4[1]._1fc[(u16)i].boxMon();
                lbl_8063D558->_19cc[0][0][(u16)i] = 0;
                lbl_8063D558->_19cc[0][1][(u16)i] = 0;
                lbl_8063D558->_19cc[1][0][(u16)i] = 0;
                lbl_8063D558->_19cc[1][1][(u16)i] = 0;
            }
            lbl_8063D558->_19e4[0] = fn_8005A9F8(0x4E);
            lbl_8063D558->_19e4[1] = fn_8005A9F8(0x4D);
            fn_8012DC38(0, 1, 2, 3);
            lbl_8063D558->_12c = 13;
            fn_80253DF0(lbl_8063D558->_0c0[0], 8, TRUE);
            fn_80253DB0(lbl_8063D558->_0c0[0], 2, 0);
            fn_80253DF0(lbl_8063D558->_0c0[47], 8, TRUE);
            fn_80253DB0(lbl_8063D558->_0c0[47], 1, 0);
            lbl_8063D558->_128 = 0x67;
            break;
        case 0x67:
            if (fn_80253DD0(lbl_8063D558->_0c0[47]) == 3) {
                lbl_8063D558->_128 = 0x68;
            }
            break;
        case 0x68:
            lbl_8063D558->_26e = 47;
            lbl_8063D558->_270 = 0;
            fn_8012DBA8(0x7C);
            if (lbl_8063D558->_128 == 0x68 && fn_8012E208()) {
                fn_8012E81C();
                lbl_8063D558->_128 = 0x70;
            }
            break;
        case 0x70: lbl_8063D558->_128 = 0x7E; break;
        // A player of the battle is missing: closes the layout and goes back to the menu of the modes.
        case 0x7C:
            fn_8012D4CC(lbl_8063D558->_26e, lbl_8063D558->_270);
            lbl_8063D558->_128 = 0x7D;
            fn_80253DB0(lbl_8063D558->_0c0[0], 1, 0);
            break;
        case 0x7D:
            if (fn_80253DD0(lbl_8063D558->_0c0[lbl_8063D558->_26e]) == 3) {
                fn_80253DF0(lbl_8063D558->_0c0[lbl_8063D558->_26e], 8, FALSE);
                fn_80253DF0(lbl_8063D558->_0c0[0], 8, FALSE);
                lbl_8063D558->_240 = 0;
                for (u32 i = 0; i < 8; i++) {
                    if (lbl_8063D558->_1d0[(u16)i] != NULL) {
                        fn_80166B3C(lbl_8063D558->_1d0[(u16)i]);
                        lbl_8063D558->_240++;
                    }
                }
                lbl_8063D558->_128 = 0x16;
            }
            break;
    }
}

// Converts a number of frames at 60 Hz to the refresh rate of the display.
static inline int toFrames(f32 count) {
    return (int)(0.5f + count * lbl_8063D988);
}

// TODO Called every frame through fn_80253F6C: sets the messages, watches the communication and reads the data of the
// players.
void fn_80125B80() {
    lbl_8063D558->_970 = -1;
    if (lbl_8063D558->_974_13) {
        if (lbl_8063EF86 == 0) {
            fn_8015C4F4(4, 0x5230);
            fn_80056358(FALSE, FALSE, FALSE, 0, FALSE);
        } else {
            fn_8015C4F4(4, 0x522F);
        }
        if (!GSrender::sInstance->_unkCondition1()) {
            lbl_8063D558->_193a++;
        }
        if (lbl_8063D558->_193a >= toFrames(180.0f)) {
            lbl_8063D558->_974_12 = TRUE;
        }
        return;
    }
    if (!GSrender::sInstance->_unkCondition1()) {
        if (fn_801630CC() || (lbl_8063D558->_974_10 && !fn_80162B70())) {
            lbl_8063D558->_974_13 = TRUE;
            lbl_8063D558->_193a = 0;
            lbl_8063D558->_974_10 = FALSE;
            fn_80162FD4();
            fn_802502D4(lbl_8063D558->_266);
            lbl_8063D558->_266 = 0;
        }
    }
    switch (lbl_8063D558->_128) {
        case 0x1B:
            fn_8015C4F4(3, 0x5240);
            if (fn_80059A6C(0x4000000, 0, 0, 1) != 0) {
                lbl_8063D558->_128 = 0x1C;
                fn_8005A4CC(1);
                fn_80253DB0(lbl_8063D558->_0c0[6], 9, 0);
                fn_80253DB0(lbl_8063D558->_0c0[0], 1, 0);
            }
            return;
        case 0x1C: break;
        case 0x1D: lbl_8063D558->_128 = 7; return;
    }
    switch (lbl_8063D558->_128) {
        case 3:
        case 4:
        case 5:
            switch (lbl_8063D558->_15a) {
                case 0:
                case 1:
                case 2:
                case 3:
                    if (fn_8012F070((u8)lbl_8063D558->_15a)) {
                        fn_8015C4F4(2, 0x2F26);
                    } else if (!lbl_8063D558->_138[lbl_8063D558->_15a]->_0_31) {
                        fn_8015C4F4(2, 0x2F25);
                    } else {
                        u32 languages[6] = {0x5512, 0x5513, 0x5515, 0x5514, 0x5516, 0x5512};
                        fn_8015C308(0xF, fn_802502F4(languages[lbl_8063D558->_138[lbl_8063D558->_15a]->_4]));
                        fn_8015C4F4(2, 0x5511);
                    }
                    break;
                default: fn_8015C4F4(2, 0x5256); break;
            }
            break;
    }
    switch (lbl_8063D558->_12c) {
        case 5:
            if (lbl_8063D558->_128 != 0x1C && lbl_8063D558->_128 != 0x1D) {
                fn_8015C4F4(3, lbl_8063D558->_12e);
            }
            break;
        case 9:
            if (lbl_8063D558->_1938 != UNK_8011E1FC_MODE_KNOCKOUT) {
                fn_8015C4F4(2, 0x46E8);
            } else {
                fn_8015C4F4(2, 0x46E9);
            }
            break;
    }
    switch (lbl_8063D558->_128) {
        case 0x9D:
            lbl_8063D558->_128 = 0x9E;
            lbl_8063D558->_1ad0 = fn_8015F7A0();
            break;
        case 0x9E:
            if (fn_8015F7A0() - lbl_8063D558->_1ad0 >= 4.0) {
                lbl_8063D558->_128 = lbl_8063D558->_1ad8;
            }
            fn_8015C4F4(1, 0x52FE);
            break;
    }
    if (lbl_8063D558->_974_17) {
        if (!fn_80164D78() && fn_80164DA8() == 0) {
            lbl_8063D558->_974_17 = FALSE;
        }
        return;
    }
    switch (lbl_8063D558->_12c) {
        case 9:
            if (!fn_80164D78() && fn_80164DA8() == 1 && !lbl_8063D558->_974_17) {
                for (u32 i = 0; i < 8; i++) {
                    lbl_8063D558->_1d0[(u16)i] = fn_80164C6C((u16)i);
                    if (lbl_8063D558->_1d0[(u16)i] != NULL) {
                        lbl_8063D558->_1f0[(u16)i] = fn_80166B04(lbl_8063D558->_1d0[(u16)i]);
                        if (lbl_8063D558->_1f0[(u16)i] != NULL) {
                            lbl_8063D558->_210[(u16)i] = TrainerInfo_Gender(lbl_8063D558->_1f0[(u16)i]) != GENDER_MALE;
                            lbl_8063D558->_218[(u16)i] = fn_80166AD4(lbl_8063D558->_1d0[(u16)i]);
                            if (lbl_8063D558->_218[(u16)i] == NULL) {
                                lbl_8063D558->_1f0[(u16)i] = NULL;
                            }
                        }
                    }
                }
                fn_80056358(TRUE, TRUE, TRUE, (u8)lbl_8063D558->_240, FALSE);
                lbl_8063D558->_244 = lbl_8063D558->_240;
            }
            break;
        case 2:
            for (u32 i = 0; i < 8; i++) {
                lbl_8063D558->_1d0[(u16)i] = fn_80164C6C((u16)i);
                if (lbl_8063D558->_1d0[(u16)i] != NULL) {
                    lbl_8063D558->_1f0[(u16)i] = fn_80166B04(lbl_8063D558->_1d0[(u16)i]);
                }
            }
            break;
        case 0x11:
        case 0x12:
            switch (lbl_8063D558->_130) {
                case 0:
                    lbl_8063D558->_1d0[0] = fn_80164C6C(0);
                    if (lbl_8063D558->_1d0[0] != NULL) {
                        lbl_8063D558->_130 = 1;
                        lbl_8063D558->_974_31 = TRUE;
                        fn_80253DB0(lbl_8063D558->_0c0[5], 2, 0);
                    }
                    break;
                case 1:
                    if (!fn_80164D78() && fn_80164DA8() == 0) {
                        lbl_8063D558->_130 = 2;
                    }
                    break;
                case 2:
                    if (!fn_80164D78() && fn_80164DA8() == 1 && lbl_8063D558->_1d0[0] != NULL) {
                        lbl_8063D558->_1f0[0] = fn_80166B04(lbl_8063D558->_1d0[0]);
                        if (lbl_8063D558->_1f0[0] != NULL) {
                            if (fn_80162A90(9) != 0 && TrainerInfo_ID(lbl_8063D558->_1f0[0]) != fn_80162A90(9)) {
                                fn_80166BCC(lbl_8063D558->_1d0[0]);
                                lbl_8063D558->_1d0[0] = NULL;
                                lbl_8063D558->_130 = 7;
                                lbl_8063D558->_128 = 0xB4;
                                lbl_8063D558->_974_25_18 = 2;
                            } else {
                                lbl_8063D558->_130 = 3;
                            }
                        }
                    }
                    break;
                case 3:
                    if (lbl_8063D558->_1d0[0] != NULL) {
                        lbl_8063D558->_218[0] = fn_80166AD4(lbl_8063D558->_1d0[0]);
                        if (lbl_8063D558->_218[0] != NULL) {
                            if (!fn_80166AF0(lbl_8063D558->_1d0[0])) {
                                fn_80166BCC(lbl_8063D558->_1d0[0]);
                                lbl_8063D558->_1d0[0] = NULL;
                                lbl_8063D558->_130 = 7;
                                lbl_8063D558->_128 = 0xB4;
                                lbl_8063D558->_974_25_18 = 3;
                            } else {
                                lbl_8063D558->_130 = 4;
                            }
                        }
                    }
                    break;
                case 4:
                    if (lbl_8063D558->_1d0[0] != NULL) {
                        lbl_8063D558->_238 = fn_80166B20(lbl_8063D558->_1d0[0]);
                        if (lbl_8063D558->_238 != NULL) {
                            lbl_8063D558->_130 = 5;
                            fn_80166B84(lbl_8063D558->_1d0[0]);
                        }
                    }
                    break;
                case 5: break;
            }
            switch (lbl_8063D558->_130) {
                case 0:
                case 7: break;
                default:
                    if (!fn_80164D78() && fn_80164DA8() == 1 && fn_80164C6C(0) == NULL) {
                        lbl_8063D558->_1d0[0] = NULL;
                        lbl_8063D558->_130 = 7;
                        lbl_8063D558->_128 = 0xB4;
                        lbl_8063D558->_974_25_18 = 1;
                    }
                    break;
            }
            if (lbl_8063D558->_1d0[0] != NULL) {
                lbl_8063D558->_970 = fn_80164BA8();
            }
            break;
    }
}

// TODO Gives the next free seat to a player, or takes the seat back.
void fn_80126420(u8 player) {
    if (lbl_8063D558->_250[player] != 0xFF) {
        u8 seat = lbl_8063D558->_250[player];
        lbl_8063D558->_250[player] = 0xFF;
        for (u32 i = 0; i < 8; i++) {
            if (lbl_8063D558->_250[(u8)i] != 0xFF && lbl_8063D558->_250[(u8)i] >= seat) {
                lbl_8063D558->_250[(u8)i]--;
            }
        }
    } else {
        u8 seat = 0;
        for (u32 i = 0; i < 8; i++) {
            if (lbl_8063D558->_250[(u8)i] != 0xFF && lbl_8063D558->_250[(u8)i] >= seat) {
                seat = lbl_8063D558->_250[(u8)i];
            }
        }
        lbl_8063D558->_250[player] = seat + 1;
    }
}

// TODO Returns the number of taken seats and, in the knockout mode, updates the links between the buttons.
u8 fn_801264C4() {
    u8 count = 0;
    for (u32 i = 0; i < 8; i++) {
        if (lbl_8063D558->_250[(u8)i] != 0xFF) {
            count++;
        }
    }
    if (lbl_8063D558->_1938 == UNK_8011E1FC_MODE_KNOCKOUT) {
        if (lbl_8063D558->_974_7_0 > count && count == 2) {
            fn_800599C8(1, 0, 0, 2, 3, 0);
            fn_800599C8(2, 0, 1, 0, 4, 0);
            fn_800599C8(3, 1, 0, 4, 0x63, 0);
            fn_800599C8(4, 2, 3, 0, 0x63, 0);
            fn_800599C8(0x5A, 0, 0, 0, 0, 0);
            fn_800599C8(0x63, 0, 4, 0, 0, 0);
        } else if (count >= 3) {
            fn_800599C8(1, 0, 0, 2, 3, 0);
            fn_800599C8(2, 0, 1, 0x5A, 4, 0);
            fn_800599C8(3, 1, 0, 4, 0x63, 0);
            fn_800599C8(4, 2, 3, 0x5A, 0x63, 0);
            fn_800599C8(0x5A, 2, 4, 0, 0x63, 0);
            fn_800599C8(0x63, 0x5A, 4, 0, 0, 0);
        }
        lbl_8063D558->_974_7_0 = count;
    }
    return count;
}

// TODO Callback of the layout 0.
void fn_801266B4(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
}

// TODO Draws the title of the screen in the layout 0.
void fn_801266E0(s16 handle, Unk802540F8 *element) {
    s32 id;
    Unk80058FD4 quad;
    u32 message;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 1:
            message = 0;
            switch (lbl_8063D558->_12c) {
                case 1: message = 0x2F4B; break;
                case 2: message = 0x2F4C; break;
                case 3: message = 0x2F4D; break;
                case 5: message = 0x46CD; break;
                case 6: message = 0x46D8; break;
                case 7: message = 0x46D8; break;
                case 8: message = 0x46DB; break;
                case 9: message = 0x46E4; break;
                case 0xA:
                    if (lbl_8063D558->_1938 == UNK_8011E1FC_MODE_TWO_PLAYERS) {
                        message = 0x520F;
                    } else {
                        message = 0x5210;
                    }
                    break;
                case 0xB:  message = 0x46EB; break;
                case 0xC:  message = 0x5210; break;
                case 0xD:  message = 0x46EF; break;
                case 0xE:  message = 0x46F0; break;
                case 0xF:  message = 0x46F0; break;
                case 0x10: message = 0x2F36; break;
                case 0x12: message = 0x2F37; break;
                case 0x11:
                    switch (lbl_8063D558->_130) {
                        case 0: message = 0x2F37; break;
                        case 1:
                        case 2: message = 0x2F38; break;
                        case 3: message = 0x2F39; break;
                        case 4: message = 0x2F39; break;
                        case 5: message = 0x2F39; break;
                        case 6: message = 0x2F3A; break;
                    }
                    break;
                case 0x13: message = 0x2F3A; break;
                case 0x14: message = 0x2F3B; break;
                case 0x15:
                    if (lbl_8063D558->_14c->_000c == 3) {
                        if (fn_80162A90(0x268) == 0) {
                            message = 0x520D;
                        } else {
                            message = 0x520E;
                        }
                    } else {
                        message = 0x3139;
                    }
                    break;
                case 0x16: message = 0x313A; break;
                case 0x17: message = 0x51D3; break;
                default:   message = 0; break;
            }
            if (message != 0) {
                fn_80253EDC(handle, element, 6, &quad);
                s16 width = quad._00[1] - quad._00[0];
                s16 height = quad._10[2] - quad._10[0];
                fn_80250134(message, quad._00[0], quad._10[0], width, height, element->_0c._5 | 0xFFFFFF00);
            }
            break;
    }
}

// TODO Sets the texture of the back button in the layout 1.
void fn_80126934(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 1: fn_80253EB4(handle, element, 1, (u32)fn_8005A9F8(0x1A)); break;
    }
}

// TODO Registers the back button in the layout 1.
void fn_801269A0(s16 handle, Unk802540F8 *element) {
    s32 id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 0:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(0x63, &quad);
            break;
    }
}

// TODO Sets the texts of the button of the layout 2.
void fn_80126A10(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 3:
            element->_2 = 0xFF;
            element->_3 = 0xFF;
            element->_4 = 0xFF;
            switch (lbl_8063D558->_12c) {
                case 1:    fn_80253EB4(handle, element, 2, 0x2F4E); break;
                case 0x10: fn_80253EB4(handle, element, 2, 0x2F3C);
            }
            break;
        case 7:
            element->_2 = 0xFF;
            element->_3 = 0xFF;
            element->_4 = 0xFF;
            switch (lbl_8063D558->_12c) {
                case 1:    fn_80253EB4(handle, element, 2, 0x2F53); break;
                case 0x10: fn_80253EB4(handle, element, 2, 0x2F47);
            }
            break;
        case 4:
            if (lbl_8063D558->_12c != 0x10) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 5:
            if (lbl_8063D558->_12c != 1) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
    }
}

// TODO Registers the button of the layout 2.
void fn_80126B88(s16 handle, Unk802540F8 *element) {
    s32 id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 1:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(1, &quad);
            break;
    }
}

// TODO Counts the names that the layout 3 or 8 shows.
void fn_80126BF8(s16 handle) {
    u32 isVisible;
    fn_80253E4C(handle, 8, &isVisible);
    if (isVisible) {
        lbl_8063D558->_240 = 0;
        if (lbl_8063D558->_23c & 1) {
            lbl_8063D558->_240++;
        }
        if (lbl_8063D558->_23c & 2) {
            lbl_8063D558->_240++;
        }
        if (lbl_8063D558->_23c & 4) {
            lbl_8063D558->_240++;
        }
        if (lbl_8063D558->_23c & 8) {
            lbl_8063D558->_240++;
        }
    }
}

// TODO Sets the texts of the list of the connected players in the layout 3.
void fn_80126CAC(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 0x13:
        case 0x14:
        case 0x15:
        case 0x16:
        case 0x17:
        case 0x18:
        case 0x19:
        case 0x1A:
        case 0x1B:
        case 0x1C:
        case 0x1D:
        case 0x1E: fn_80253EB4(handle, element, 1, 0); return;
    }
    switch (id) {
        case 0:    break;
        case 0x25: break;
        case 0x22:
            if (lbl_8063D558->_240 >= 2) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0x23:
            if (lbl_8063D558->_240 < 2) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0x21:
            if (lbl_8063D558->_240 < 2) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
        case 0x26: fn_80253EB4(handle, element, 2, 0x2F41); break;
        case 0x20: fn_80253EB4(handle, element, 2, 0x2F56); break;
        case 0x24:
            if (lbl_8063D558->_240 >= 2) {
                fn_80253EB4(handle, element, 2, 0x2F54);
            }
            break;
    }
}

// TODO Draws the names of the connected players in the layout 3 and registers its buttons.
void fn_80126E40(s16 handle, Unk802540F8 *element) {
    s32 id;
    u32 isVisible;
    Unk80058FD4 quad;
    u32 color;
    s32 x;
    s32 y;
    s32 width;
    s32 height;
    fn_80253E4C(lbl_8063D558->_0c0[4], 8, &isVisible);
    fn_80253EDC(handle, element, 3, &id);
    if (isVisible) {
        switch (id) {
            case 3:
            case 4: return;
        }
    }
    switch (id) {
        case 0x13:
        case 0x14:
        case 0x15:
        case 0x16:
        case 0x17:
        case 0x18:
        case 0x19:
        case 0x1A:
        case 0x1B:
        case 0x1C:
        case 0x1D:
        case 0x1E: return;
    }
    switch (id) {
        case 0x8:
            if (lbl_8063D558->_1d0[0] != NULL) {
                if (lbl_8063D558->_1f0[0] == NULL) {
                    element->_0c._2 = lbl_8063D558->_132[0];
                    element->_0c._3 = lbl_8063D558->_132[1];
                    element->_0c._4 = lbl_8063D558->_132[2];
                    element->_0c._5 = lbl_8063D558->_132[3];
                }
            } else {
                element->_0c._2 = element->_0c._3 = element->_0c._4 = element->_0c._5 = 0;
            }
            break;
        case 0xB:
            if (lbl_8063D558->_1d0[1] != NULL) {
                if (lbl_8063D558->_1f0[1] == NULL) {
                    element->_0c._2 = lbl_8063D558->_132[0];
                    element->_0c._3 = lbl_8063D558->_132[1];
                    element->_0c._4 = lbl_8063D558->_132[2];
                    element->_0c._5 = lbl_8063D558->_132[3];
                }
            } else {
                element->_0c._2 = element->_0c._3 = element->_0c._4 = element->_0c._5 = 0;
            }
            break;
        case 0xE:
            if (lbl_8063D558->_1d0[2] != NULL) {
                if (lbl_8063D558->_1f0[2] == NULL) {
                    element->_0c._2 = lbl_8063D558->_132[0];
                    element->_0c._3 = lbl_8063D558->_132[1];
                    element->_0c._4 = lbl_8063D558->_132[2];
                    element->_0c._5 = lbl_8063D558->_132[3];
                }
            } else {
                element->_0c._2 = element->_0c._3 = element->_0c._4 = element->_0c._5 = 0;
            }
            break;
        case 0x11:
            if (lbl_8063D558->_1d0[3] != NULL) {
                if (lbl_8063D558->_1f0[3] == NULL) {
                    element->_0c._2 = lbl_8063D558->_132[0];
                    element->_0c._3 = lbl_8063D558->_132[1];
                    element->_0c._4 = lbl_8063D558->_132[2];
                    element->_0c._5 = lbl_8063D558->_132[3];
                }
            } else {
                element->_0c._2 = element->_0c._3 = element->_0c._4 = element->_0c._5 = 0;
            }
            break;
        case 0x9:
            lbl_8063D558->_23c &= ~0x1;
            if (lbl_8063D558->_1d0[0] != NULL && lbl_8063D558->_1f0[0] != NULL) {
                fn_80253EDC(handle, element, 6, &quad);
                color = element->_0c._5 | 0xFFFFFF00;
                x = quad._00[0];
                y = quad._10[0];
                width = quad._00[1] - quad._00[0];
                height = quad._10[2] - quad._10[0];
                const u16 *name = TrainerInfo_Name(lbl_8063D558->_1f0[0]);
                if (name[0] != 0xFFFF && name[0] != 0) {
                    fn_80177080(lbl_8063D558->_190, name, ARRAY_LENGTH(lbl_8063D558->_190));
                } else {
                    fn_802503D8(0x46C5, lbl_8063D558->_190);
                }
                fn_8015C308(0x1E, lbl_8063D558->_190);
                fn_80250134(0x2F52, x, y, width, height, color);
                lbl_8063D558->_23c |= 0x1;
            }
            break;
        case 0xC:
            lbl_8063D558->_23c &= ~0x2;
            if (lbl_8063D558->_1d0[1] != NULL && lbl_8063D558->_1f0[1] != NULL) {
                fn_80253EDC(handle, element, 6, &quad);
                color = element->_0c._5 | 0xFFFFFF00;
                x = quad._00[0];
                y = quad._10[0];
                width = quad._00[1] - quad._00[0];
                height = quad._10[2] - quad._10[0];
                const u16 *name = TrainerInfo_Name(lbl_8063D558->_1f0[1]);
                if (name[0] != 0xFFFF && name[0] != 0) {
                    fn_80177080(lbl_8063D558->_190, name, ARRAY_LENGTH(lbl_8063D558->_190));
                } else {
                    fn_802503D8(0x46C6, lbl_8063D558->_190);
                }
                fn_8015C308(0x1E, lbl_8063D558->_190);
                fn_80250134(0x2F52, x, y, width, height, color);
                lbl_8063D558->_23c |= 0x2;
            }
            break;
        case 0xF:
            lbl_8063D558->_23c &= ~0x4;
            if (lbl_8063D558->_1d0[2] != NULL && lbl_8063D558->_1f0[2] != NULL) {
                fn_80253EDC(handle, element, 6, &quad);
                color = element->_0c._5 | 0xFFFFFF00;
                x = quad._00[0];
                y = quad._10[0];
                width = quad._00[1] - quad._00[0];
                height = quad._10[2] - quad._10[0];
                const u16 *name = TrainerInfo_Name(lbl_8063D558->_1f0[2]);
                if (name[0] != 0xFFFF && name[0] != 0) {
                    fn_80177080(lbl_8063D558->_190, name, ARRAY_LENGTH(lbl_8063D558->_190));
                } else {
                    fn_802503D8(0x46C7, lbl_8063D558->_190);
                }
                fn_8015C308(0x1E, lbl_8063D558->_190);
                fn_80250134(0x2F52, x, y, width, height, color);
                lbl_8063D558->_23c |= 0x4;
            }
            break;
        case 0x12:
            lbl_8063D558->_23c &= ~0x8;
            if (lbl_8063D558->_1d0[3] != NULL && lbl_8063D558->_1f0[3] != NULL) {
                fn_80253EDC(handle, element, 6, &quad);
                color = element->_0c._5 | 0xFFFFFF00;
                x = quad._00[0];
                y = quad._10[0];
                width = quad._00[1] - quad._00[0];
                height = quad._10[2] - quad._10[0];
                const u16 *name = TrainerInfo_Name(lbl_8063D558->_1f0[3]);
                if (name[0] != 0xFFFF && name[0] != 0) {
                    fn_80177080(lbl_8063D558->_190, name, ARRAY_LENGTH(lbl_8063D558->_190));
                } else {
                    fn_802503D8(0x46C8, lbl_8063D558->_190);
                }
                fn_8015C308(0x1E, lbl_8063D558->_190);
                fn_80250134(0x2F52, x, y, width, height, color);
                lbl_8063D558->_23c |= 0x8;
            }
            break;
        case 4:
            if (lbl_8063D558->_240 < 2) {
                quad._00[0] = quad._00[1] = quad._00[2] = quad._00[3] = quad._10[0] = quad._10[1] = quad._10[2] =
                    quad._10[3] = 0.0f;
            } else {
                fn_80253EDC(handle, element, 6, &quad);
            }
            fn_80059A3C(1, &quad);
            break;
        case 3:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(2, &quad);
            break;
        case 0x24:
            if (lbl_8063D558->_240 < 2) {
                fn_80253EDC(handle, element, 6, &quad);
                x = quad._00[0];
                y = quad._10[0];
                width = quad._00[1] - quad._00[0];
                height = quad._10[2] - quad._10[0];
                fn_80250134(0x2F54, x, y, width, height, element->_0c._5 | 0x8F8F8F00);
            }
            break;
    }
}

// TODO Sets the texts of the message box in the layout 4.
void fn_8012760C(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (lbl_8063D558->_974_30_27) {
        case 0:
            switch (id) {
                case 7:
                case 8:   fn_80253EB4(handle, element, 1, 0); break;
                case 4:   fn_80253EB4(handle, element, 2, 0x2F3F); break;
                case 9:   fn_80253EB4(handle, element, 2, 0x2F49); break;
                case 0xB: fn_80253EB4(handle, element, 2, 0x2F4A); break;
            }
            break;
        case 1:
            switch (id) {
                case 8:   fn_80253EB4(handle, element, 1, 0); break;
                case 4:   fn_80253EB4(handle, element, 2, 0x2F50); break;
                case 6:   fn_80253EB4(handle, element, 2, 0x2F56); break;
                case 0xB: fn_80253EB4(handle, element, 2, 0x2F55); break;
                case 0xF: {
                    Unk80250F18_88 *value;
                    fn_80253E8C(handle, element, 5, &value);
                    Unk80250F18_88 *string = value;
                    string->_0 = lbl_80482B40;
                    fn_802503D8(0x46DD, lbl_80482B40);
                    string->_4.r = 0xFF;
                    string->_4.g = 0xFF;
                    string->_4.b = 0xFF;
                    string->_4.a = element->_5;
                    string->_9 = 0x84;
                    fn_80253EB4(handle, element, 2, -2);
                    break;
                }

                case 0xD: fn_80253EB4(handle, element, 2, 0x2F3E); break;
            }
            break;
        case 2:
            switch (id) {
                case 7: fn_80253EB4(handle, element, 1, 0); break;
                case 4:
                    fn_8015C308(0x17, reinterpret_cast<const void *>(lbl_8063D558->_244));
                    fn_80253EB4(handle, element, 2, 0x2F4F);
                    break;
                case 6:   fn_80253EB4(handle, element, 2, 0x2F54); break;
                case 0xB: fn_80253EB4(handle, element, 2, 0x2F55); break;
            }
            break;
    }
}

// TODO Registers the buttons of the message box in the layout 4.
void fn_801278B0(s16 handle, Unk802540F8 *element) {
    s32 id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    switch (lbl_8063D558->_974_30_27) {
        case 0:
        case 1:
        case 2:
            switch (id) {
                case 1:
                    fn_80253EDC(handle, element, 6, &quad);
                    fn_80059A3C(1, &quad);
                    break;
                case 2:
                    fn_80253EDC(handle, element, 6, &quad);
                    fn_80059A3C(2, &quad);
                    break;
            }
            break;
    }
}

// TODO Sets the texts of the reception of a storage in the layout 5.
void fn_80127970(s16 handle, Unk8025402C *element) {
    s32 id;
    Unk80250F18_88 *value;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 8: fn_80253EB4(handle, element, 1, 0); break;
        case 7:
            if (lbl_8063D558->_12c == 0x11) {
                u32 isVisible;
                fn_80253E4C(lbl_8063D558->_0c0[30], 8, &isVisible);
                if (!isVisible) {
                    element->_2 >>= 2;
                    element->_3 >>= 2;
                    element->_4 >>= 2;
                }
            }
            if (lbl_8063D558->_12c == 0x13) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            if (lbl_8063D558->_12c == 0x14) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
        case 0xA:
            if (lbl_8063D558->_12c == 0x11) {
                u32 isVisible;
                fn_80253E4C(lbl_8063D558->_0c0[30], 8, &isVisible);
                if (!isVisible) {
                    if (fn_80162A90(9) != 0) {
                        fn_80253EB4(handle, element, 2, 0x2F3D);
                    } else {
                        fn_80253EB4(handle, element, 2, 0x30AF);
                    }
                }
            }
            if (lbl_8063D558->_12c == 0x13) {
                fn_80253EB4(handle, element, 2, 0x2F3E);
            }
            if (lbl_8063D558->_12c == 0x14) {
                fn_80253EB4(handle, element, 2, 0x2F3E);
            }
            break;
        case 0xE:
            if (lbl_8063D558->_974_31 != 0) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
        case 9:
            if (lbl_8063D558->_12c == 0x13) {
                fn_80253E8C(handle, element, 5, &value);
                Unk80250F18_88 *string = value;
                string->_0 = lbl_80482B40;
                fn_802503D8(0x5534, lbl_80482B40);
                string->_4.r = element->_2;
                string->_4.g = element->_3;
                string->_4.b = element->_4;
                string->_4.a = element->_5;
                string->_9 = 0x84;
                fn_80253EB4(handle, element, 2, -2);
            }
            break;
        case 0x11:
            switch (lbl_8063D558->_12c) {
                case 0x11:
                case 0x12:
                case 0x13:
                    switch (lbl_8063D558->_130) {
                        case 0: fn_80253EB4(handle, element, 2, 0x5530); break;
                        case 1:
                        case 2: fn_80253EB4(handle, element, 2, 0x2F42); break;
                        case 3: fn_80253EB4(handle, element, 2, 0x2F43); break;
                        case 4: fn_80253EB4(handle, element, 2, 0x2F43); break;
                        case 5: fn_80253EB4(handle, element, 2, 0x2F43); break;
                        case 6:
                            if (lbl_8063D558->_974_8 != 0) {
                                fn_80253EB4(handle, element, 2, 0x5257);
                            } else {
                                fn_80253EB4(handle, element, 2, 0x2F44);
                            }
                            break;
                    }
                    break;
                case 0x14:
                    switch (lbl_8063D558->_974_25_18) {
                        case 1: fn_80253EB4(handle, element, 2, 0x2F46); break;
                        case 2: fn_80253EB4(handle, element, 2, 0x523F); break;
                        case 3: fn_80253EB4(handle, element, 2, 0x523E);
                    }
            }
            break;
    }
}

// TODO Registers the button of the layout 5 and places the layouts 29 and 30.
void fn_80127D90(s16 handle, Unk802540F8 *element) {
    s32 id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 0xC:
            if (lbl_8063D558->_974_31 == 0) {
                if (lbl_8063D558->_12c == 0x11) {
                    fn_80253EDC(handle, element, 6, &quad);
                    fn_80059A3C(1, &quad);
                }
            }
            break;
        case 6:
            fn_80253EDC(handle, element, 6, &quad);
            lbl_8063D558->_274 = quad._00[0] + (quad._00[1] - quad._00[0]) / 2.0f - 320.0f;
            lbl_8063D558->_27c = 240.0f - (quad._10[0] + (quad._10[2] - quad._10[0]) / 2.0f);
            break;
        case 7:
            fn_80253EDC(handle, element, 6, &quad);
            lbl_8063D558->_278 = quad._00[0] + (quad._00[1] - quad._00[0]) / 2.0f - 320.0f;
            lbl_8063D558->_280 = 240.0f - (quad._10[0] + (quad._10[2] - quad._10[0]) / 2.0f);
            break;
        case 0xF: {
            fn_80253EDC(handle, element, 6, &quad);
            u32 color = element->_0c._5 | 0xFFFFFF00;
            if (lbl_8063D558->_974_31) {
                color = element->_0c._5 | 0x3F3F3F00;
            }
            s32 x = quad._00[0];
            s32 y = quad._10[0];
            s32 width = quad._00[1] - quad._00[0];
            s32 height = quad._10[2] - quad._10[0];
            fn_80250134(0x2F48, x, y, width, height, color);
            break;
        }
    }
}

// TODO Dims the modes that need more players in the layout 6.
void fn_80127F9C(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 6:
        case 8:
            if (lbl_8063D558->_240 < 2) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
        case 9:
        case 0xB:
            if (lbl_8063D558->_240 < 3) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
        case 0xC:
            if (lbl_8063D558->_240 < 2) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
        case 0xE:
            if (lbl_8063D558->_240 < 2) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
    }
}

// TODO Draws the modes in the layout 6 and registers their buttons.
void fn_801280D8(s16 handle, Unk802540F8 *element) {
    s32 id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    fn_80253EDC(handle, element, 6, &quad);
    s32 x = quad._00[0];
    s32 y = quad._10[0];
    s32 width = quad._00[1] - quad._00[0];
    s32 height = quad._10[2] - quad._10[0];
    switch (id) {
        case 2: fn_80059A3C(1, &quad); break;
        case 3: fn_80059A3C(3, &quad); break;
        case 4: fn_80059A3C(4, &quad); break;
        case 5: fn_80059A3C(5, &quad); break;
        case 7: {
            u32 alpha = element->_0c._5;
            u32 color;
            if (lbl_8063D558->_240 >= 2) {
                color = alpha | 0xFFFFFF00;
            } else {
                color = alpha | 0x9F9F9F00;
            }
            fn_80250134(0x46CE, x, y, width, height, color);
            break;
        }
        case 0xA: {
            u32 alpha = element->_0c._5;
            u32 color;
            if (lbl_8063D558->_240 >= 3) {
                color = alpha | 0xFFFFFF00;
            } else {
                color = alpha | 0x9F9F9F00;
            }
            fn_80250134(0x46D0, x, y, width, height, color);
            break;
        }
        case 0xD: {
            u32 alpha = element->_0c._5;
            u32 color;
            if (lbl_8063D558->_240 >= 2) {
                color = alpha | 0xFFFFFF00;
            } else {
                color = alpha | 0x9F9F9F00;
            }
            fn_80250134(0x46D1, x, y, width, height, color);
            break;
        }
        case 0xF: {
            u32 alpha = element->_0c._5;
            u32 color;
            if (lbl_8063D558->_240 >= 2) {
                color = alpha | 0xFFFFFF00;
            } else {
                color = alpha | 0x9F9F9F00;
            }
            fn_80250134(0x46D2, x, y, width, height, color);
            break;
        }
    }
}

// TODO Sets the texts of the message shown before leaving, in the layout 7.
void fn_801282B4(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 4:
        case 5: fn_80253EB4(handle, element, 1, 0); break;
        case 7: fn_80253EB4(handle, element, 2, 0x46DC); break;
        case 9: fn_80253EB4(handle, element, 2, 0x46DE); break;
        case 2: {
            Unk80250F18_88 *value;
            fn_80253E8C(handle, element, 5, &value);
            Unk80250F18_88 *string = value;
            string->_0 = lbl_80482B40;
            fn_802503D8(0x46DD, lbl_80482B40);
            string->_4.r = 0xFF;
            string->_4.g = 0xFF;
            string->_4.b = 0xFF;
            string->_4.a = element->_5;
            string->_9 = 0x84;
            fn_80253EB4(handle, element, 2, -2);
            break;
        }
    }
}

// TODO Registers the button of the layout 7.
void fn_801283C0(s16 handle, Unk802540F8 *element) {
    s32 id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 0:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(1, &quad);
            break;
    }
}

// TODO Sets the texts and the marks of the list of the players that take part in the layout 8, and checks their teams.
void fn_80128430(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 2:
        case 3:
        case 4:
        case 5:
        case 0x25:
        case 0x26:
        case 0x28:
        case 0x29:
        case 0x2B:
        case 0x2C:
        case 0x2E:
        case 0x2F: fn_80253EB4(handle, element, 1, 0); return;
    }
    switch (id) {
        case 0x9:
            if (lbl_8063D558->_250[0] == 0xFF) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0x8:
            if (lbl_8063D558->_250[1] == 0xFF) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0x7:
            if (lbl_8063D558->_250[2] == 0xFF) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0x6:
            if (lbl_8063D558->_250[3] == 0xFF) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0x17:
            if (fn_801264C4() < 3) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0x16:
            if (fn_801264C4() >= 3) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0x18:
            if (fn_801264C4() >= 3) {
                fn_80253EB4(handle, element, 2, 0x46E7);
            }
            break;
        case 0x15:
            if (fn_801264C4() < 3) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
    }
    switch (id) {
        case 0x15:
        case 0x16:
        case 0x17:
        case 0x18:
            if (lbl_8063D558->_1938 != UNK_8011E1FC_MODE_KNOCKOUT) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0x19:
            if (lbl_8063D558->_1d0[0] == NULL) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;

                lbl_8063D558->_978[0] = UNK_8011E1FC_TEAM_UNKNOWN;
            } else if (lbl_8063D558->_1f0[0] != NULL) {
                switch (lbl_8063D558->_978[0]) {
                    case UNK_8011E1FC_TEAM_UNKNOWN:
                        fn_8012D2E8(0);
                        if (fn_8012EA0C(&lbl_8063D558->_14c->_6c0c[0])) {
                            lbl_8063D558->_978[0] = UNK_8011E1FC_TEAM_ALLOWED;
                        } else {
                            lbl_8063D558->_978[0] = UNK_8011E1FC_TEAM_REFUSED;
                        }
                        break;
                    case UNK_8011E1FC_TEAM_ALLOWED: break;
                    case UNK_8011E1FC_TEAM_REFUSED:
                        element->_2 >>= 2;
                        element->_3 >>= 2;
                        element->_4 >>= 2;
                        break;
                }
            }
            break;
        case 0x1C:
            if (lbl_8063D558->_1d0[1] == NULL) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;

                lbl_8063D558->_978[1] = UNK_8011E1FC_TEAM_UNKNOWN;
            } else if (lbl_8063D558->_1f0[1] != NULL) {
                switch (lbl_8063D558->_978[1]) {
                    case UNK_8011E1FC_TEAM_UNKNOWN:
                        fn_8012D2E8(1);
                        if (fn_8012EA0C(&lbl_8063D558->_14c->_6c0c[1])) {
                            lbl_8063D558->_978[1] = UNK_8011E1FC_TEAM_ALLOWED;
                        } else {
                            lbl_8063D558->_978[1] = UNK_8011E1FC_TEAM_REFUSED;
                        }
                        break;
                    case UNK_8011E1FC_TEAM_ALLOWED: break;
                    case UNK_8011E1FC_TEAM_REFUSED:
                        element->_2 >>= 2;
                        element->_3 >>= 2;
                        element->_4 >>= 2;
                        break;
                }
            }
            break;
        case 0x1F:
            if (lbl_8063D558->_1d0[2] == NULL) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;

                lbl_8063D558->_978[2] = UNK_8011E1FC_TEAM_UNKNOWN;
            } else if (lbl_8063D558->_1f0[2] != NULL) {
                switch (lbl_8063D558->_978[2]) {
                    case UNK_8011E1FC_TEAM_UNKNOWN:
                        fn_8012D2E8(2);
                        if (fn_8012EA0C(&lbl_8063D558->_14c->_6c0c[2])) {
                            lbl_8063D558->_978[2] = UNK_8011E1FC_TEAM_ALLOWED;
                        } else {
                            lbl_8063D558->_978[2] = UNK_8011E1FC_TEAM_REFUSED;
                        }
                        break;
                    case UNK_8011E1FC_TEAM_ALLOWED: break;
                    case UNK_8011E1FC_TEAM_REFUSED:
                        element->_2 >>= 2;
                        element->_3 >>= 2;
                        element->_4 >>= 2;
                        break;
                }
            }
            break;
        case 0x22:
            if (lbl_8063D558->_1d0[3] == NULL) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;

                lbl_8063D558->_978[3] = UNK_8011E1FC_TEAM_UNKNOWN;
            } else if (lbl_8063D558->_1f0[3] != NULL) {
                switch (lbl_8063D558->_978[3]) {
                    case UNK_8011E1FC_TEAM_UNKNOWN:
                        fn_8012D2E8(3);
                        if (fn_8012EA0C(&lbl_8063D558->_14c->_6c0c[3])) {
                            lbl_8063D558->_978[3] = UNK_8011E1FC_TEAM_ALLOWED;
                        } else {
                            lbl_8063D558->_978[3] = UNK_8011E1FC_TEAM_REFUSED;
                        }
                        break;
                    case UNK_8011E1FC_TEAM_ALLOWED: break;
                    case UNK_8011E1FC_TEAM_REFUSED:
                        element->_2 >>= 2;
                        element->_3 >>= 2;
                        element->_4 >>= 2;
                        break;
                }
            }
            break;
    }
}

// TODO Draws the names of the players that take part in the layout 8 and registers its buttons.
void fn_80128A14(s16 handle, Unk802540F8 *element) {
    s32 id;
    Unk80058FD4 quad;
    u32 color;
    s32 x;
    s32 y;
    s32 width;
    s32 height;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 2:
        case 3:
        case 4:
        case 5:
        case 0x25:
        case 0x26:
        case 0x28:
        case 0x29:
        case 0x2B:
        case 0x2C:
        case 0x2E:
        case 0x2F: return;
    }
    switch (id) {
        case 0x14: {
            fn_80253EDC(handle, element, 6, &quad);
            color = element->_0c._5 | 0xFFFFFF00;
            x = quad._00[0];
            y = quad._10[0];
            width = quad._00[1] - quad._00[0];
            height = quad._10[2] - quad._10[0];
            switch (lbl_8063D558->_1938) {
                case UNK_8011E1FC_MODE_TWO_PLAYERS:
                    fn_8015C308(0x17, reinterpret_cast<const void *>(2 - fn_801264C4()));
                    fn_80250134(0x46E5, x, y - 15, width, height, color);
                    break;
                case UNK_8011E1FC_MODE_MULTI:
                    fn_8015C308(0x17, reinterpret_cast<const void *>(4 - fn_801264C4()));
                    fn_80250134(0x46E5, x, y - 15, width, height, color);
                    break;
                case UNK_8011E1FC_MODE_KNOCKOUT:
                    fn_8015C308(0x17, reinterpret_cast<const void *>(fn_801264C4()));
                    fn_80250134(0x46E6, x, y - 15, width, height, color);
                    break;
            }
            break;
        }
        case 0x1B:
            lbl_8063D558->_23c &= ~0x1;
            if (lbl_8063D558->_1d0[0] != NULL) {
                BOOL isUnnamed = FALSE;
                if (lbl_8063D558->_1f0[0] == NULL) {
                    isUnnamed = TRUE;
                }
                fn_80253EDC(handle, element, 6, &quad);
                color = element->_0c._5 | 0xFFFFFF00;
                x = quad._00[0];
                y = quad._10[0];
                width = quad._00[1] - quad._00[0];
                height = quad._10[2] - quad._10[0];
                if (!isUnnamed) {
                    const u16 *name = TrainerInfo_Name(lbl_8063D558->_1f0[0]);
                    if (name[0] != 0xFFFF && name[0] != 0) {
                        fn_80177080(lbl_8063D558->_190, name, ARRAY_LENGTH(lbl_8063D558->_190));
                    } else {
                        isUnnamed = TRUE;
                    }
                }
                if (isUnnamed) {
                    fn_802503D8(0x50A2, lbl_8063D558->_190);
                }
                fn_8015C308(0x1E, lbl_8063D558->_190);
                fn_80250134(0x2F52, x, y, width, height, color);
                lbl_8063D558->_23c |= 0x1;
            }
            break;
        case 0x1E:
            lbl_8063D558->_23c &= ~0x2;
            if (lbl_8063D558->_1d0[1] != NULL) {
                BOOL isUnnamed = FALSE;
                if (lbl_8063D558->_1f0[1] == NULL) {
                    isUnnamed = TRUE;
                }
                fn_80253EDC(handle, element, 6, &quad);
                color = element->_0c._5 | 0xFFFFFF00;
                x = quad._00[0];
                y = quad._10[0];
                width = quad._00[1] - quad._00[0];
                height = quad._10[2] - quad._10[0];
                if (!isUnnamed) {
                    const u16 *name = TrainerInfo_Name(lbl_8063D558->_1f0[1]);
                    if (name[0] != 0xFFFF && name[0] != 0) {
                        fn_80177080(lbl_8063D558->_190, name, ARRAY_LENGTH(lbl_8063D558->_190));
                    } else {
                        isUnnamed = TRUE;
                    }
                }
                if (isUnnamed) {
                    fn_802503D8(0x50A2, lbl_8063D558->_190);
                }
                fn_8015C308(0x1E, lbl_8063D558->_190);
                fn_80250134(0x2F52, x, y, width, height, color);
                lbl_8063D558->_23c |= 0x2;
            }
            break;
        case 0x21:
            lbl_8063D558->_23c &= ~0x4;
            if (lbl_8063D558->_1d0[2] != NULL) {
                BOOL isUnnamed = FALSE;
                if (lbl_8063D558->_1f0[2] == NULL) {
                    isUnnamed = TRUE;
                }
                fn_80253EDC(handle, element, 6, &quad);
                color = element->_0c._5 | 0xFFFFFF00;
                x = quad._00[0];
                y = quad._10[0];
                width = quad._00[1] - quad._00[0];
                height = quad._10[2] - quad._10[0];
                if (!isUnnamed) {
                    const u16 *name = TrainerInfo_Name(lbl_8063D558->_1f0[2]);
                    if (name[0] != 0xFFFF && name[0] != 0) {
                        fn_80177080(lbl_8063D558->_190, name, ARRAY_LENGTH(lbl_8063D558->_190));
                    } else {
                        isUnnamed = TRUE;
                    }
                }
                if (isUnnamed) {
                    fn_802503D8(0x50A2, lbl_8063D558->_190);
                }
                fn_8015C308(0x1E, lbl_8063D558->_190);
                fn_80250134(0x2F52, x, y, width, height, color);
                lbl_8063D558->_23c |= 0x4;
            }
            break;
        case 0x24:
            lbl_8063D558->_23c &= ~0x8;
            if (lbl_8063D558->_1d0[3] != NULL) {
                BOOL isUnnamed = FALSE;
                if (lbl_8063D558->_1f0[3] == NULL) {
                    isUnnamed = TRUE;
                }
                fn_80253EDC(handle, element, 6, &quad);
                color = element->_0c._5 | 0xFFFFFF00;
                x = quad._00[0];
                y = quad._10[0];
                width = quad._00[1] - quad._00[0];
                height = quad._10[2] - quad._10[0];
                if (!isUnnamed) {
                    const u16 *name = TrainerInfo_Name(lbl_8063D558->_1f0[3]);
                    if (name[0] != 0xFFFF && name[0] != 0) {
                        fn_80177080(lbl_8063D558->_190, name, ARRAY_LENGTH(lbl_8063D558->_190));
                    } else {
                        isUnnamed = TRUE;
                    }
                }
                if (isUnnamed) {
                    fn_802503D8(0x50A2, lbl_8063D558->_190);
                }
                fn_8015C308(0x1E, lbl_8063D558->_190);
                fn_80250134(0x2F52, x, y, width, height, color);
                lbl_8063D558->_23c |= 0x8;
            }
            break;
        case 0x12:
            if (lbl_8063D558->_1938 == UNK_8011E1FC_MODE_KNOCKOUT) {
                if (fn_801264C4() < 3) {
                    quad._00[0] = quad._00[1] = quad._00[2] = quad._00[3] = quad._10[0] = quad._10[1] = quad._10[2] =
                        quad._10[3] = 0.0f;
                } else {
                    fn_80253EDC(handle, element, 6, &quad);
                }
                fn_80059A3C(0x5A, &quad);
            }
            break;
        case 0x11:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(1, &quad);
            break;
        case 0x10:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(2, &quad);
            break;
        case 0xF:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(3, &quad);
            break;
        case 0xE:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(4, &quad);
            break;
        case 0x1A:
            if (lbl_8063D558->_1d0[0] == NULL) {
                element->_0c._2 = element->_0c._3 = element->_0c._4 = element->_0c._5 = 0;
            } else if (lbl_8063D558->_978[0] == UNK_8011E1FC_TEAM_REFUSED) {
                element->_0c._2 >>= 2;
                element->_0c._3 >>= 2;
                element->_0c._4 >>= 2;
            }
            break;
        case 0x1D:
            if (lbl_8063D558->_1d0[1] == NULL) {
                element->_0c._2 = element->_0c._3 = element->_0c._4 = element->_0c._5 = 0;
            } else if (lbl_8063D558->_978[1] == UNK_8011E1FC_TEAM_REFUSED) {
                element->_0c._2 >>= 2;
                element->_0c._3 >>= 2;
                element->_0c._4 >>= 2;
            }
            break;
        case 0x20:
            if (lbl_8063D558->_1d0[2] == NULL) {
                element->_0c._2 = element->_0c._3 = element->_0c._4 = element->_0c._5 = 0;
            } else if (lbl_8063D558->_978[2] == UNK_8011E1FC_TEAM_REFUSED) {
                element->_0c._2 >>= 2;
                element->_0c._3 >>= 2;
                element->_0c._4 >>= 2;
            }
            break;
        case 0x23:
            if (lbl_8063D558->_1d0[3] == NULL) {
                element->_0c._2 = element->_0c._3 = element->_0c._4 = element->_0c._5 = 0;
            } else if (lbl_8063D558->_978[3] == UNK_8011E1FC_TEAM_REFUSED) {
                element->_0c._2 >>= 2;
                element->_0c._3 >>= 2;
                element->_0c._4 >>= 2;
            }
            break;
        case 0x18:
            if (lbl_8063D558->_1938 == UNK_8011E1FC_MODE_KNOCKOUT) {
                if (fn_801264C4() < 3) {
                    fn_80253EDC(handle, element, 6, &quad);
                    x = quad._00[0];
                    y = quad._10[0];
                    width = quad._00[1] - quad._00[0];
                    height = quad._10[2] - quad._10[0];
                    fn_80250134(0x46E7, x, y, width, height, element->_0c._5 | 0x7F7F7F00);
                }
            }
            break;
    }
}

// TODO Sets the texts of the layout 9.
void fn_801293D8(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 3:   fn_80253EB4(handle, element, 2, 0x46D9); break;
        case 8:   fn_80253EB4(handle, element, 2, 0x46DF); break;
        case 0xA: fn_80253EB4(handle, element, 2, 0x46E0); break;
        case 5:
        case 6:   fn_80253EB4(handle, element, 1, 0); break;
    }
}

// TODO Sets the texts of the layout 10.
void fn_8012949C(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 3:   fn_80253EB4(handle, element, 2, 0x46DA); break;
        case 8:   fn_80253EB4(handle, element, 2, 0x46DF); break;
        case 0xA: fn_80253EB4(handle, element, 2, 0x46E0); break;
        case 5:
        case 6:   fn_80253EB4(handle, element, 1, 0); break;
    }
}

// TODO Registers the buttons of the layouts 9 and 10.
void fn_80129560(s16 handle, Unk802540F8 *element) {
    s32 id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 1:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(1, &quad);
            break;
        case 2:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(2, &quad);
            break;
    }
}

// TODO Dims the empty rows of the list of the stadiums in the layout 11, and moves the list during its animation.
void fn_80129600(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 1: fn_80253EB4(handle, element, 2, 0x5144); break;
        case 5:
            if (lbl_8063D558->_168 < 1) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
        case 8:
            if (lbl_8063D558->_168 < 2) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
        case 0xB:
            if (lbl_8063D558->_168 < 3) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
        case 0xE:
            if (lbl_8063D558->_168 < 4) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
        case 0x11:
            if (lbl_8063D558->_168 < 5) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
        case 0x14:
            if (lbl_8063D558->_168 < 6) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
        case 0x16: break;
    }
    if (lbl_8063D558->_164 != lbl_8063D558->_166 && fn_80253DE0(handle) == lbl_8063D558->_16c) {
        lbl_8063D558->_164 = lbl_8063D558->_166;
    }
}

// TODO Draws the list of the stadiums in the layout 11 and registers its rows.
void fn_80129800(s16 handle, Unk802540F8 *element) {
    s32 id;
    Unk80058FD4 quad;
    u16 index = 0xFFFF;
    u32 color;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 0x1A:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(1, &quad);
            break;
        case 0x1B:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(2, &quad);
            break;
        case 0x1C:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(3, &quad);
            break;
        case 0x1D:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(4, &quad);
            break;
        case 0x1E:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(5, &quad);
            break;
        case 0x1F:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(6, &quad);
            break;
        case 3:    index = lbl_8063D558->_164 - 1; break;
        case 6:    index = lbl_8063D558->_164; break;
        case 9:    index = lbl_8063D558->_164 + 1; break;
        case 0xC:  index = lbl_8063D558->_164 + 2; break;
        case 0xF:  index = lbl_8063D558->_164 + 3; break;
        case 0x12: index = lbl_8063D558->_164 + 4; break;
        case 0x15: index = lbl_8063D558->_164 + 5; break;
        case 0x19: {
            fn_80253EDC(handle, element, 6, &quad);
            color = element->_0c._5 | 0xFFFFFF00;
            s32 x = quad._00[0];
            s32 y = quad._10[0];
            s32 width = quad._00[1] - quad._00[0];
            s32 height = quad._10[2] - quad._10[0];
            fn_8015C308(0x1B, reinterpret_cast<const void *>(lbl_8063D558->_164 + lbl_8063D558->_16a));
            fn_8015C308(0x1C, reinterpret_cast<const void *>(lbl_8063D558->_168));
            fn_80250134(0x43E3, x, y - 3, width, height, color);
            break;
        }
    }
    if (index != 0xFFFF) {
        u16 message = lbl_8063D558->_16e[index];
        if (message != 0xFFFF) {
            fn_80253EDC(handle, element, 6, &quad);
            color = element->_0c._5 | 0xFFFFFF00;
            u16 textWidth = fn_80250398(message, 1, 0);
            s16 width = quad._00[1] - quad._00[0];
            s16 height = quad._10[2] - quad._10[0];
            fn_80250134(message, quad._00[0] + (u32)(width - textWidth) / 2, quad._10[0], width, height, color);
        }
    }
}

// TODO Dims the arrows of the list of the stadiums in the layout 12.
void fn_80129B50(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 2:
            if (lbl_8063D558->_164 == 0) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
        case 3:
            if ((lbl_8063D558->_164 + 6) >= lbl_8063D558->_168) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
    }
}

// TODO Registers the arrows of the list of the stadiums in the layout 12.
void fn_80129C18(s16 handle, Unk802540F8 *element) {
    s32 id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 0:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(7, &quad);
            break;
        case 1:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(8, &quad);
            break;
    }
}

// TODO Places the layout 13.
void fn_80129CB8(s16 handle) {
    fn_80253E10(handle, 4, 20.0f);
}

// TODO Sets the texts of the settings of the battle in the layout 13.
void fn_80129CC8(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 3:
            if (lbl_8063D558->_974_14 != 0) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
        case 4: fn_80253EB4(handle, element, 2, 0x3141); break;
        case 7: fn_80253EB4(handle, element, 2, 0x2A32); break;
        case 8:
            switch (lbl_8063D558->_14c->_0008) {
                case 2:
                    if (lbl_8063D558->_974_14 != 0) {
                        fn_80253EB4(handle, element, 2, 0x51D7);
                    } else {
                        fn_80253EB4(handle, element, 2, 0x4636);
                    }
                    break;
                case 1:  fn_80253EB4(handle, element, 2, 0x4637); break;
                default: fn_80253EB4(handle, element, 2, 0x51D8);
            }
            break;
    }
}

// TODO Draws the settings of the battle in the layout 13, registers their buttons and sets their help.
void fn_80129E30(s16 handle, Unk802540F8 *element) {
    s32 id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 5: {
            fn_80253EDC(handle, element, 6, &quad);
            u32 color = element->_0c._5 | 0xFFFFFF00;
            s32 x = quad._00[0];
            s32 y = quad._10[0];
            s32 width = quad._00[1] - quad._00[0];
            s32 height = quad._10[2] - quad._10[0];
            switch (lbl_8063D558->_14c->_0004_31_28) {
                case 0:
                    if (lbl_8063D558->_974_14) {
                        fn_8015C308(0xE, fn_802502F4(0x51D5));
                    } else {
                        fn_8015C308(0xE, fn_802502F4(0x5266));
                    }
                    break;
                case 1:
                    fn_802503D8(0x306A, lbl_8063D558->_1a9c);
                    fn_8015C308(0xE, lbl_8063D558->_1a9c);
                    break;
                case 2:  fn_8015C308(0xE, fn_802502F4(0x306B)); break;
                default: fn_8015C308(0xE, lbl_8063D558->_148->_660e2[lbl_8063D558->_14c->_0004_31_28 - 3]); break;
            }
            fn_80250134(0x524E, x, y, width, height, color);
            break;
        }
        case 0:
            if (lbl_8063D558->_974_14 == 0) {
                fn_80253EDC(handle, element, 6, &quad);
                fn_80059A3C(1, &quad);
            }
            break;
        case 1:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(2, &quad);
            break;
        case 2:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(3, &quad);
            break;
        case 0xE:
            if (fn_80162A90(0x261) == 3) {
                switch (lbl_8063D558->_160) {
                    case 1:  fn_8015C4F4(2, 0x521B); break;
                    case 2:  fn_8015C4F4(2, 0x2A38); break;
                    case 3:  fn_8015C4F4(2, 0x521C); break;
                    default: fn_8015C4F4(2, 0x2A57); break;
                }
            } else {
                switch (lbl_8063D558->_160) {
                    case 1: fn_8015C4F4(2, 0x521B); break;
                    case 2: fn_8015C4F4(2, 0x2A38); break;
                    case 3:
                        if (lbl_8063D564) {
                            fn_8015C4F4(2, 0x521C);
                        } else {
                            fn_8015C4F4(2, 0x5180);
                        }
                        break;
                    default: fn_8015C4F4(2, 0x2A57); break;
                }
            }
            break;
        case 9:
        case 0xA:
            if (!lbl_8063D564) {
                element->_0c._2 = element->_0c._3 = element->_0c._4 = 0x80;
            }
            break;
        case 0xB: {
            fn_80253EDC(handle, element, 6, &quad);
            u32 color = element->_0c._5 | 0xFFFFFF00;
            switch (lbl_8063D558->_14c->_0008) {
                case 1:
                case 2:
                    if (!lbl_8063D564) {
                        color = element->_0c._5;
                    }
                    break;
            }
            fn_80250134(0x2A36, quad._00[0], quad._10[0], quad._00[1] - quad._00[0], quad._10[2] - quad._10[0], color);
            break;
        }
    }
}

// TODO Sets the texts of the layout 14.
void fn_8012A22C(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 5: fn_80253EB4(handle, element, 2, 0x46E1); break;
        case 7: fn_80253EB4(handle, element, 2, 0x46E2); break;
        case 9: fn_80253EB4(handle, element, 2, 0x46E3); break;
    }
}

// TODO Registers the buttons of the layout 14 and sets their help.
void fn_8012A2D8(s16 handle, Unk802540F8 *element) {
    s32 id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 1:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(1, &quad);
            break;
        case 2:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(2, &quad);
            break;
        case 3:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(3, &quad);
            break;
        case 9: {
            u32 message = 0;
            switch (lbl_8063D558->_160) {
                case 1:    message = 0x2A3D; break;
                case 2:    message = 0x2A3E; break;
                case 3:    message = 0x5318; break;
                case 0x63: message = 0x2A57; break;
            }
            if (element->_0c._5 == 0xFF) {
                fn_8015C4F4(2, message);
            }
            break;
        }
    }
}

// TODO Callback of the layout 15, which 8012F0D8 registers.
void fn_8012A414(s16, Unk8025402C *) {}

// TODO Registers the two buttons of the layout 15, draws their texts and sets their help; registered by 8012F0D8.
void fn_8012A418(s16 handle, Unk802540F8 *element) {
    s32 id;
    Unk80058FD4 quad;
    u16 textWidth;
    s16 width;
    s16 height;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 1:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(1, &quad);
            break;
        case 0:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(2, &quad);
            break;
        case 3:
            fn_80253EDC(handle, element, 6, &quad);
            textWidth = fn_80250398(0x2A3B, 1, 0);
            width = quad._00[1] - quad._00[0];
            height = quad._10[2] - quad._10[0];
            fn_80250134(0x2A3B,
                        quad._00[0] + (s16)((width - (s16)textWidth) / 2),
                        quad._10[0],
                        width,
                        height,
                        element->_0c._5 | 0xFFFFFF00);
            break;
        case 5: {
            fn_80253EDC(handle, element, 6, &quad);
            textWidth = fn_80250398(0x2A3C, 1, 0);
            width = quad._00[1] - quad._00[0];
            height = quad._10[2] - quad._10[0];
            u32 alpha = element->_0c._5;
            fn_80250134(0x2A3C,
                        quad._00[0] + (s16)((width - (s16)textWidth) / 2),
                        quad._10[0],
                        width,
                        height,
                        alpha | 0xFFFFFF00);
            u32 message = 0;
            switch (lbl_8063D558->_160) {
                case 1:    message = 0x2A3D; break;
                case 2:    message = 0x2A3E; break;
                case 0x63: message = 0x2A57; break;
            }
            if (alpha == 0xFF) {
                fn_8015C4F4(2, message);
            }
            break;
        }
    }
}

// TODO Dims the saves that cannot be used in the layout 20.
void fn_8012A6AC(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 5:
            if (!fn_8012F070(0)) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
        case 0xC:
            if (!fn_8012F070(1)) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
        case 0x13:
            if (!fn_8012F070(2)) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
        case 0x1A:
            if (!fn_8012F070(3)) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
    }
}

// TODO Draws the saves in the layout 20 and registers their buttons.
void fn_8012A7E8(s16 handle, Unk802540F8 *element) {
    s32 id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    fn_80253EDC(handle, element, 6, &quad);
    u8 alpha = element->_0c._5;
    u32 color = alpha | 0xFFFFFF00;
    s32 x = quad._00[0];
    s32 y = quad._10[0];
    s32 width = quad._00[1] - quad._00[0];
    s32 height = quad._10[2] - quad._10[0];
    switch (id) {
        case 6:
            if (!fn_8012F070(0)) {
                color = alpha | 0x3F3F3F00;
            }
            fn_80250134(0x2F29, x, y, width, height, color);
            break;
        case 7:
            if (!lbl_8063D558->_138[0]->_0_31) {
                fn_80250134(0x2F35, x, y, width, height, alpha | 0x3F3F3F00);
            }
            break;
        case 8:
            if (lbl_8063D558->_138[0]->_0_31) {
                if (!fn_8012F010(0)) {
                    color = alpha | 0x3F3F3F00;
                }
                fn_80250134(0x2F2D, x, y, width, height, color);
            }
            break;
        case 9:
            if (lbl_8063D558->_138[0]->_0_31) {
                if (!fn_8012F010(0)) {
                    color = alpha | 0x3F3F3F00;
                }
                fn_8015C308(0xE, &lbl_8063D558->_138[0]->_00010);
                if (fn_80058BA4() == 4) {
                    x += 45;
                }
                fn_80250134(0x2F30, x, y, width, height, color);
            }
            break;
        case 0xA:
            if (lbl_8063D558->_138[0]->_0_31) {
                if (!fn_8012F010(0)) {
                    color = alpha | 0x3F3F3F00;
                }
                fn_80250134(0x2F2E, x, y, width, height, color);
            }
            break;
        case 0xB:
            if (lbl_8063D558->_138[0]->_0_31) {
                if (!fn_8012F010(0)) {
                    color = alpha | 0x3F3F3F00;
                }
                fn_8015C308(6, reinterpret_cast<const void *>(static_cast<u32>(lbl_8063D558->_138[0]->_8)));
                if (fn_80058BA4() == 4) {
                    x += 45;
                }
                fn_80250134(0x2F31, x, y, width, height, color);
            }
            break;
        case 0xD:
            if (!fn_8012F070(1)) {
                color = alpha | 0x3F3F3F00;
            }
            fn_80250134(0x2F2A, x, y, width, height, color);
            break;
        case 0xE:
            if (!lbl_8063D558->_138[1]->_0_31) {
                fn_80250134(0x2F35, x, y, width, height, alpha | 0x3F3F3F00);
            }
            break;
        case 0xF:
            if (lbl_8063D558->_138[1]->_0_31) {
                if (!fn_8012F010(1)) {
                    color = alpha | 0x3F3F3F00;
                }
                fn_80250134(0x2F2D, x, y, width, height, color);
            }
            break;
        case 0x10:
            if (lbl_8063D558->_138[1]->_0_31) {
                if (!fn_8012F010(1)) {
                    color = alpha | 0x3F3F3F00;
                }
                fn_8015C308(0xE, &lbl_8063D558->_138[1]->_00010);
                if (fn_80058BA4() == 4) {
                    x += 45;
                }
                fn_80250134(0x2F30, x, y, width, height, color);
            }
            break;
        case 0x11:
            if (lbl_8063D558->_138[1]->_0_31) {
                if (!fn_8012F010(1)) {
                    color = alpha | 0x3F3F3F00;
                }
                fn_80250134(0x2F2E, x, y, width, height, color);
            }
            break;
        case 0x12:
            if (lbl_8063D558->_138[1]->_0_31) {
                if (!fn_8012F010(1)) {
                    color = alpha | 0x3F3F3F00;
                }
                fn_8015C308(6, reinterpret_cast<const void *>(static_cast<u32>(lbl_8063D558->_138[1]->_8)));
                if (fn_80058BA4() == 4) {
                    x += 45;
                }
                fn_80250134(0x2F31, x, y, width, height, color);
            }
            break;
        case 0x14:
            if (!fn_8012F070(2)) {
                color = alpha | 0x3F3F3F00;
            }
            fn_80250134(0x2F2B, x, y, width, height, color);
            break;
        case 0x15:
            if (!lbl_8063D558->_138[2]->_0_31) {
                fn_80250134(0x2F35, x, y, width, height, alpha | 0x3F3F3F00);
            }
            break;
        case 0x16:
            if (lbl_8063D558->_138[2]->_0_31) {
                if (!fn_8012F010(2)) {
                    color = alpha | 0x3F3F3F00;
                }
                fn_80250134(0x2F2D, x, y, width, height, color);
            }
            break;
        case 0x17:
            if (lbl_8063D558->_138[2]->_0_31) {
                if (!fn_8012F010(2)) {
                    color = alpha | 0x3F3F3F00;
                }
                fn_8015C308(0xE, &lbl_8063D558->_138[2]->_00010);
                if (fn_80058BA4() == 4) {
                    x += 45;
                }
                fn_80250134(0x2F30, x, y, width, height, color);
            }
            break;
        case 0x18:
            if (lbl_8063D558->_138[2]->_0_31) {
                if (!fn_8012F010(2)) {
                    color = alpha | 0x3F3F3F00;
                }
                fn_80250134(0x2F2E, x, y, width, height, color);
            }
            break;
        case 0x19:
            if (lbl_8063D558->_138[2]->_0_31) {
                if (!fn_8012F010(2)) {
                    color = alpha | 0x3F3F3F00;
                }
                fn_8015C308(6, reinterpret_cast<const void *>(static_cast<u32>(lbl_8063D558->_138[2]->_8)));
                if (fn_80058BA4() == 4) {
                    x += 45;
                }
                fn_80250134(0x2F31, x, y, width, height, color);
            }
            break;
        case 0x1B:
            if (!fn_8012F070(3)) {
                color = alpha | 0x3F3F3F00;
            }
            fn_80250134(0x2F2C, x, y, width, height, color);
            break;
        case 0x1C:
            if (!lbl_8063D558->_138[3]->_0_31) {
                fn_80250134(0x2F35, x, y, width, height, alpha | 0x3F3F3F00);
            }
            break;
        case 0x1D:
            if (lbl_8063D558->_138[3]->_0_31) {
                if (!fn_8012F010(3)) {
                    color = alpha | 0x3F3F3F00;
                }
                fn_80250134(0x2F2D, x, y, width, height, color);
            }
            break;
        case 0x1E:
            if (lbl_8063D558->_138[3]->_0_31) {
                if (!fn_8012F010(3)) {
                    color = alpha | 0x3F3F3F00;
                }
                fn_8015C308(0xE, &lbl_8063D558->_138[3]->_00010);
                if (fn_80058BA4() == 4) {
                    x += 45;
                }
                fn_80250134(0x2F30, x, y, width, height, color);
            }
            break;
        case 0x1F:
            if (lbl_8063D558->_138[3]->_0_31) {
                if (!fn_8012F010(3)) {
                    color = alpha | 0x3F3F3F00;
                }
                fn_80250134(0x2F2E, x, y, width, height, color);
            }
            break;
        case 0x20:
            if (lbl_8063D558->_138[3]->_0_31) {
                if (!fn_8012F010(3)) {
                    color = alpha | 0x3F3F3F00;
                }
                fn_8015C308(6, reinterpret_cast<const void *>(static_cast<u32>(lbl_8063D558->_138[3]->_8)));
                if (fn_80058BA4() == 4) {
                    x += 45;
                }
                fn_80250134(0x2F31, x, y, width, height, color);
            }
            break;
        case 1: fn_80059A3C(1, &quad); break;
        case 2: fn_80059A3C(2, &quad); break;
        case 3: fn_80059A3C(3, &quad); break;
        case 4: fn_80059A3C(4, &quad); break;
    }
}

// TODO Callback of the layout 21.
void fn_8012B0D0(s16, Unk8025402C *) {}

// TODO Draws the message of the layout 21.
void fn_8012B0D4(s16 handle, Unk802540F8 *element) {
    s32 id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 1: {
            fn_80253EDC(handle, element, 6, &quad);
            s16 width = quad._00[1] - quad._00[0];
            s16 height = quad._10[2] - quad._10[0];
            fn_80250134(0x2F23, quad._00[0], quad._10[0], width, height, element->_0c._5 | 0xFFFFFF00);
            break;
        }
    }
}

// TODO Places the layout 29.
void fn_8012B19C(s16 handle) {
    fn_80253E10(handle, 3, lbl_8063D558->_274);
    fn_80253E10(handle, 4, lbl_8063D558->_27c);
}

// TODO Callback of the layout 29.
void fn_8012B1E8(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
}

// TODO Callback of the layout 29.
void fn_8012B214(s16 handle, Unk802540F8 *element) {
    s32 id;
    fn_80253EDC(handle, element, 3, &id);
}

// TODO Places the layout 30.
void fn_8012B240(s16 handle) {
    fn_80253E10(handle, 3, lbl_8063D558->_278);
    fn_80253E10(handle, 4, lbl_8063D558->_280);
}

// TODO Callback of the layout 30.
void fn_8012B28C(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
}

// TODO Callback of the layout 30.
void fn_8012B2B8(s16 handle, Unk802540F8 *element) {
    s32 id;
    fn_80253EDC(handle, element, 3, &id);
}

// TODO Callback of the layout 31.
void fn_8012B2E4(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
}

// TODO Takes the blinking color of the names, _132, from the layout 31.
void fn_8012B310(s16 handle, Unk802540F8 *element) {
    s32 id;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 0:
            lbl_8063D558->_132[0] = element->_0c._2;
            lbl_8063D558->_132[1] = element->_0c._3;
            lbl_8063D558->_132[2] = element->_0c._4;
            lbl_8063D558->_132[3] = element->_0c._5;
            break;
    }
}

// TODO Sets the texture of the table of three players in the layout 39 and hides the marks that do not fit the winners.
void fn_8012B388(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 0:   fn_80253EB4(handle, element, 1, (u32)fn_8005AC60(0x3FE, 0x27890C00)); break;
        case 0xD: fn_80253EB4(handle, element, 1, 0); break;
        case 9:
        case 0xB:
        case 0xF:
        case 0x11:
            if (lbl_8063D558->_14c->_001c[50] != 0) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 8:
        case 0xA:
        case 0x10:
        case 0x12:
            if (lbl_8063D558->_14c->_001c[50] != 1) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0xC:
        case 0x15:
            if (lbl_8063D558->_14c->_001c[51] != 1) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0xE:
        case 0x13:
            if (lbl_8063D558->_14c->_001c[51] != 0) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0x14:
            if (lbl_8063D558->_14c->_001c[51] == 0xFF) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
    }
}

// TODO Draws the names of the three players in the layout 39.
void fn_8012B504(s16 handle, Unk802540F8 *element) {
    s32 id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    fn_80253EDC(handle, element, 6, &quad);
    u32 color = element->_0c._5 | 0xFFFFFF00;
    s32 x = quad._00[0];
    s32 y = quad._10[0];
    s32 width = quad._00[1] - quad._00[0];
    s32 height = quad._10[2] - quad._10[0];
    switch (id) {
        case 0x16: fn_8012B8FC(1, x, y, width, height, color); break;
        case 0x18: fn_8012B8FC(2, x, y, width, height, color); break;
        case 0x1A: fn_8012B8FC(3, x, y, width, height, color); break;
    }
}

// TODO Sets the texture of the table of four players in the layout 40 and hides the marks that do not fit the winners.
void fn_8012B60C(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 0:    fn_80253EB4(handle, element, 1, (u32)fn_8005AC60(0x3FE, 0x27890C00)); break;
        case 0x15: fn_80253EB4(handle, element, 1, 0); break;
        case 0xC:
        case 0x10:
        case 0x18:
        case 0x1C:
            if (lbl_8063D558->_14c->_001c[50] != 1) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0xD:
        case 0x11:
        case 0x17:
        case 0x1B:
            if (lbl_8063D558->_14c->_001c[50] != 0) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0xE:
        case 0x12:
        case 0x1A:
        case 0x1E:
            if (lbl_8063D558->_14c->_001c[51] != 1) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0xF:
        case 0x13:
        case 0x19:
        case 0x1D:
            if (lbl_8063D558->_14c->_001c[51] != 0) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0x14:
        case 0x21:
            if (lbl_8063D558->_14c->_001c[52] != 1) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0x16:
        case 0x1F:
            if (lbl_8063D558->_14c->_001c[52] != 0) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0x20:
            if (lbl_8063D558->_14c->_001c[52] == 0xFF) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
    }
}

// TODO Draws the names of the four players in the layout 40.
void fn_8012B7E0(s16 handle, Unk802540F8 *element) {
    s32 id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    fn_80253EDC(handle, element, 6, &quad);
    u32 color = element->_0c._5 | 0xFFFFFF00;
    s32 x = quad._00[0];
    s32 y = quad._10[0];
    s32 width = quad._00[1] - quad._00[0];
    s32 height = quad._10[2] - quad._10[0];
    switch (id) {
        case 0x22: fn_8012B8FC(1, x, y, width, height, color); break;
        case 0x24: fn_8012B8FC(2, x, y, width, height, color); break;
        case 0x26: fn_8012B8FC(3, x, y, width, height, color); break;
        case 0x28: fn_8012B8FC(4, x, y, width, height, color); break;
    }
}

// TODO Draws the name of the player that has a seat.
void fn_8012B8FC(u8 seat, s32 x, s32 y, s16 width, s16 height, u32 color) {
    for (u32 i = 0; i < 8; i++) {
        if (seat == lbl_8063D558->_250[(u8)i]) {
            fn_8015C308(0xE, lbl_8063D558->_14c->_6c0c[(u8)i]._000._004);
        }
    }
    fn_80250134(0x5251, x, y, width, height, color);
}

// TODO Sets the icons and the marks of two teams in the layout 46.
void fn_8012B99C(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 1:    fn_80253EB4(handle, element, 1, (u32)lbl_8063D558->_19e4[lbl_8063D558->_19cc[0][0][0]]); break;
        case 2:    fn_80253EB4(handle, element, 1, (u32)lbl_8063D558->_19e4[lbl_8063D558->_19cc[0][0][1]]); break;
        case 3:    fn_80253EB4(handle, element, 1, (u32)lbl_8063D558->_19e4[lbl_8063D558->_19cc[0][0][2]]); break;
        case 4:    fn_80253EB4(handle, element, 1, (u32)lbl_8063D558->_19e4[lbl_8063D558->_19cc[0][0][3]]); break;
        case 5:    fn_80253EB4(handle, element, 1, (u32)lbl_8063D558->_19e4[lbl_8063D558->_19cc[0][0][4]]); break;
        case 6:    fn_80253EB4(handle, element, 1, (u32)lbl_8063D558->_19e4[lbl_8063D558->_19cc[0][0][5]]); break;
        case 9:    fn_80253EB4(handle, element, 1, (u32)lbl_8063D558->_19e4[lbl_8063D558->_19cc[1][0][0]]); break;
        case 0xA:  fn_80253EB4(handle, element, 1, (u32)lbl_8063D558->_19e4[lbl_8063D558->_19cc[1][0][1]]); break;
        case 0xB:  fn_80253EB4(handle, element, 1, (u32)lbl_8063D558->_19e4[lbl_8063D558->_19cc[1][0][2]]); break;
        case 0xC:  fn_80253EB4(handle, element, 1, (u32)lbl_8063D558->_19e4[lbl_8063D558->_19cc[1][0][3]]); break;
        case 0xD:  fn_80253EB4(handle, element, 1, (u32)lbl_8063D558->_19e4[lbl_8063D558->_19cc[1][0][4]]); break;
        case 0xE:  fn_80253EB4(handle, element, 1, (u32)lbl_8063D558->_19e4[lbl_8063D558->_19cc[1][0][5]]); break;
        case 0x14: fn_8005B294(handle, element, lbl_8063D558->_195c[0][0][0]); break;
        case 0x19: fn_8005B294(handle, element, lbl_8063D558->_195c[0][0][1]); break;
        case 0x1E: fn_8005B294(handle, element, lbl_8063D558->_195c[0][0][2]); break;
        case 0x23: fn_8005B294(handle, element, lbl_8063D558->_195c[0][0][3]); break;
        case 0x28: fn_8005B294(handle, element, lbl_8063D558->_195c[0][0][4]); break;
        case 0x2D: fn_8005B294(handle, element, lbl_8063D558->_195c[0][0][5]); break;
        case 0x32: fn_8005B294(handle, element, lbl_8063D558->_195c[1][0][0]); break;
        case 0x37: fn_8005B294(handle, element, lbl_8063D558->_195c[1][0][1]); break;
        case 0x3C: fn_8005B294(handle, element, lbl_8063D558->_195c[1][0][2]); break;
        case 0x41: fn_8005B294(handle, element, lbl_8063D558->_195c[1][0][3]); break;
        case 0x46: fn_8005B294(handle, element, lbl_8063D558->_195c[1][0][4]); break;
        case 0x4B: fn_8005B294(handle, element, lbl_8063D558->_195c[1][0][5]); break;
    }
}

// TODO Draws the names, the genders and the levels of two teams in the layout 46.
void fn_8012BCFC(s16 handle, Unk802540F8 *element) {
    s32 id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 0x14:
        case 0x19:
        case 0x1E:
        case 0x23:
        case 0x28:
        case 0x2D:
        case 0x32:
        case 0x37:
        case 0x3C:
        case 0x41:
        case 0x46:
        case 0x4B:
            element->_38[0] -= 2.0f;
            element->_38[3] -= 2.0f;
            element->_38[1] -= 5.0f;
            element->_38[2] -= 5.0f;
            element->_38[4] += 4.0f;
            element->_38[5] += 4.0f;
            break;
    }
    fn_80253EDC(handle, element, 6, &quad);
    u32 color = element->_0c._5 | 0xFFFFFF00;
    s32 x = quad._00[0];
    s32 y = quad._10[0];
    s32 width = quad._00[1] - quad._00[0];
    s32 height = quad._10[2] - quad._10[0];
    switch (id) {
        case 7:
            fn_8015C308(0xF, lbl_8063D558->_19bc[0][0]);
            fn_80250134(0x3F9, x, y, width, height, color);
            break;
        case 0x11: fn_8012D530(lbl_8063D558->_195c[0][0][0], quad._00, element->_0c._5); break;
        case 0x16: fn_8012D530(lbl_8063D558->_195c[0][0][1], quad._00, element->_0c._5); break;
        case 0x1B: fn_8012D530(lbl_8063D558->_195c[0][0][2], quad._00, element->_0c._5); break;
        case 0x20: fn_8012D530(lbl_8063D558->_195c[0][0][3], quad._00, element->_0c._5); break;
        case 0x25: fn_8012D530(lbl_8063D558->_195c[0][0][4], quad._00, element->_0c._5); break;
        case 0x2A: fn_8012D530(lbl_8063D558->_195c[0][0][5], quad._00, element->_0c._5); break;
        case 0x12: fn_8012D640(lbl_8063D558->_195c[0][0][0], quad._00, element->_0c._5, TRUE); break;
        case 0x17: fn_8012D640(lbl_8063D558->_195c[0][0][1], quad._00, element->_0c._5, TRUE); break;
        case 0x1C: fn_8012D640(lbl_8063D558->_195c[0][0][2], quad._00, element->_0c._5, TRUE); break;
        case 0x21: fn_8012D640(lbl_8063D558->_195c[0][0][3], quad._00, element->_0c._5, TRUE); break;
        case 0x26: fn_8012D640(lbl_8063D558->_195c[0][0][4], quad._00, element->_0c._5, TRUE); break;
        case 0x2B: fn_8012D640(lbl_8063D558->_195c[0][0][5], quad._00, element->_0c._5, TRUE); break;
        case 0x13: fn_8005B328(handle, element, lbl_8063D558->_195c[0][0][0], FALSE); break;
        case 0x18: fn_8005B328(handle, element, lbl_8063D558->_195c[0][0][1], FALSE); break;
        case 0x1D: fn_8005B328(handle, element, lbl_8063D558->_195c[0][0][2], FALSE); break;
        case 0x22: fn_8005B328(handle, element, lbl_8063D558->_195c[0][0][3], FALSE); break;
        case 0x27: fn_8005B328(handle, element, lbl_8063D558->_195c[0][0][4], FALSE); break;
        case 0x2C: fn_8005B328(handle, element, lbl_8063D558->_195c[0][0][5], FALSE); break;
        case 0xF:
            fn_8015C308(0xF, lbl_8063D558->_19bc[1][0]);
            fn_80250134(0x3F9, x, y, width, height, color);
            break;
        case 0x2F: fn_8012D530(lbl_8063D558->_195c[1][0][0], quad._00, element->_0c._5); break;
        case 0x34: fn_8012D530(lbl_8063D558->_195c[1][0][1], quad._00, element->_0c._5); break;
        case 0x39: fn_8012D530(lbl_8063D558->_195c[1][0][2], quad._00, element->_0c._5); break;
        case 0x3E: fn_8012D530(lbl_8063D558->_195c[1][0][3], quad._00, element->_0c._5); break;
        case 0x43: fn_8012D530(lbl_8063D558->_195c[1][0][4], quad._00, element->_0c._5); break;
        case 0x48: fn_8012D530(lbl_8063D558->_195c[1][0][5], quad._00, element->_0c._5); break;
        case 0x30: fn_8012D640(lbl_8063D558->_195c[1][0][0], quad._00, element->_0c._5, TRUE); break;
        case 0x35: fn_8012D640(lbl_8063D558->_195c[1][0][1], quad._00, element->_0c._5, TRUE); break;
        case 0x3A: fn_8012D640(lbl_8063D558->_195c[1][0][2], quad._00, element->_0c._5, TRUE); break;
        case 0x3F: fn_8012D640(lbl_8063D558->_195c[1][0][3], quad._00, element->_0c._5, TRUE); break;
        case 0x44: fn_8012D640(lbl_8063D558->_195c[1][0][4], quad._00, element->_0c._5, TRUE); break;
        case 0x49: fn_8012D640(lbl_8063D558->_195c[1][0][5], quad._00, element->_0c._5, TRUE); break;
        case 0x31: fn_8005B328(handle, element, lbl_8063D558->_195c[1][0][0], FALSE); break;
        case 0x36: fn_8005B328(handle, element, lbl_8063D558->_195c[1][0][1], FALSE); break;
        case 0x3B: fn_8005B328(handle, element, lbl_8063D558->_195c[1][0][2], FALSE); break;
        case 0x40: fn_8005B328(handle, element, lbl_8063D558->_195c[1][0][3], FALSE); break;
        case 0x45: fn_8005B328(handle, element, lbl_8063D558->_195c[1][0][4], FALSE); break;
        case 0x4A: fn_8005B328(handle, element, lbl_8063D558->_195c[1][0][5], FALSE); break;
        case 0x4C:
            if (lbl_8063D558->_9ac[0] == UNK_8011E1FC_SELECTION_DONE) {
                fn_80131BF4(handle, element, 0x5250);
            } else {
                fn_80131BF4(handle, element, 0x524F);
            }
            break;
        case 0x4D:
            if (lbl_8063D558->_9ac[1] == UNK_8011E1FC_SELECTION_DONE) {
                fn_80131BF4(handle, element, 0x5250);
            } else {
                fn_80131BF4(handle, element, 0x524F);
            }
            break;
    }
}

// TODO Updates the reception of the storage of a Nintendo DS game; returns whether it is over.
BOOL fn_8012C274() {
    if (lbl_8063D558->_974_13) {
        return lbl_8063D558->_974_12;
    }
    switch (lbl_8063D558->_128) {
        case 0x9F:
            lbl_8063D558->_974_10 = FALSE;
            fn_80162FD4();
            lbl_8063D558->_12c = 0x10;
            fn_80253DF0(lbl_8063D558->_0c0[0], 8, TRUE);
            fn_80253DB0(lbl_8063D558->_0c0[0], 2, 0);
            fn_80253DF0(lbl_8063D558->_0c0[1], 8, TRUE);
            fn_80253DB0(lbl_8063D558->_0c0[1], 4, 0);
            fn_80253DF0(lbl_8063D558->_0c0[2], 8, TRUE);
            fn_80253DB0(lbl_8063D558->_0c0[2], 4, 0);
            lbl_8063D558->_128 = 0xA0;
            break;
        case 0xA0:
            if (fn_80253DD0(lbl_8063D558->_0c0[2]) == 3) {
                lbl_8063D558->_128 = 0xA1;
                fn_800598F8(0, 0);
                fn_800599C8(1, 0, 0, 0x63, 0, 0);
                fn_800599C8(0x63, 0, 1, 0, 0, 0);
            }
            break;
        case 0xA1: {
            u32 button = fn_80059A6C(0x29, 1, 0, 1);
            if (button != 0) {
                if (button & 0x80000000) {
                    switch (button & 0xFFFF) {
                        case 1:
                            fn_80253DB0(lbl_8063D558->_0c0[1], 2, 0);
                            fn_80253DB0(lbl_8063D558->_0c0[2], 1, 0);
                            lbl_8063D558->_128 = 0xA2;
                            lbl_8063D558->_120 = 1;
                            fn_8005A4CC(1);
                            break;
                        case 0x63:
                        case 0xFFFF:
                            fn_80253DB0(lbl_8063D558->_0c0[1], 1, 0);
                            fn_80253DB0(lbl_8063D558->_0c0[2], 2, 0);
                            lbl_8063D558->_128 = 0xA2;
                            lbl_8063D558->_120 = 2;
                            fn_8005A4CC(2);
                            break;
                    }
                } else {
                    switch (button) {
                        case 1:
                            fn_80253DB0(lbl_8063D558->_0c0[1], 2, 0);
                            fn_80253DB0(lbl_8063D558->_0c0[2], 0, 0);
                            break;
                        case 0x63:
                            fn_80253DB0(lbl_8063D558->_0c0[1], 0, 0);
                            fn_80253DB0(lbl_8063D558->_0c0[2], 2, 0);
                            break;
                    }
                }
            }
            break;
        }
        case 0xA2:
            if (lbl_8063D558->_120 == 1) {
                if (fn_80253DD0(lbl_8063D558->_0c0[2]) == 3) {
                    lbl_8063D558->_128 = 0xA3;
                    fn_80253DB0(lbl_8063D558->_0c0[1], 3, 0);
                    fn_80253DB0(lbl_8063D558->_0c0[2], 3, 0);
                }
            } else if (fn_80253DD0(lbl_8063D558->_0c0[1]) == 3) {
                fn_80056274();
                lbl_8063D558->_128 = 0xAA;
            }
            break;
        case 0xA3:
            if (fn_80253DD0(lbl_8063D558->_0c0[2]) == 3) {
                lbl_8063D558->_128 = 0xA4;
                fn_80253DF0(lbl_8063D558->_0c0[1], 8, FALSE);
                fn_80253DF0(lbl_8063D558->_0c0[2], 8, FALSE);
                fn_8016304C();
                lbl_8063D558->_974_10 = TRUE;
            }
            break;
        case 0xA4:
            fn_800598F8(0, 0);
            fn_800599C8(1, 0, 0, 0, 0, 0);
            lbl_8063D558->_974_31 = FALSE;
            lbl_8063D558->_12c = 0x11;
            lbl_8063D558->_130 = 0;
            fn_80253DF0(lbl_8063D558->_0c0[5], 8, TRUE);
            fn_80253DB0(lbl_8063D558->_0c0[5], 4, 0);
            lbl_8063D558->_128 = 0xA5;
            fn_80007500();
            break;
        case 0xA5:
            if (fn_80253DD0(lbl_8063D558->_0c0[5]) == 3) {
                fn_80253DF0(lbl_8063D558->_0c0[29], 8, TRUE);
                fn_80253DB0(lbl_8063D558->_0c0[29], 0, 0);
                lbl_8063D558->_128 = 0xA6;
            }
            break;
        case 0xA6:
            if (lbl_8063D558->_130 == 2) {
                fn_80253DF0(lbl_8063D558->_0c0[30], 8, TRUE);
                fn_80253DB0(lbl_8063D558->_0c0[30], 0, 0);
                lbl_8063D558->_128 = 0xA7;
            }
            break;
        case 0xA7:
            if (lbl_8063D558->_130 == 3) {
                fn_80253DB0(lbl_8063D558->_0c0[5], 5, 0);
                lbl_8063D558->_128 = 0xA8;
            }
            break;
        case 0xA8:
            if (lbl_8063D558->_130 == 5) {
                lbl_8063D558->_974_8 = FALSE;
                memcpy(lbl_8063D558->_148->_005f8, lbl_8063D558->_238, sizeof(lbl_8063D558->_148->_005f8));
                fn_80162940(9, TrainerInfo_ID(lbl_8063D558->_1f0[0]), TRUE);
                for (u32 i = 0; i < MAX_PARTY_SIZE; i++) {
                    Pokemon *mon = Party_GetPokemonBySlotIndex(lbl_8063D558->_218[0], (u16)i);
                    if (mon != NULL) {
                        lbl_8063D558->_148->_000cc[(u16)i] = *(Unk8011C974_575C_004 *)mon;
                        fn_80057208(lbl_8063D558->_148->_000cc[(u16)i].mon());
                        u32 result = fn_8014FEA8(lbl_8063D558->_148->_000cc[(u16)i]._00.boxMon());
                        if (result & 2) {
                            BOOL isChecksumFailed = TRUE;
                            Pokemon_SetValue(lbl_8063D558->_148->_000cc[(u16)i].mon(),
                                             MON_DATA_CHECKSUM_FAILED,
                                             &isChecksumFailed);
                            if (!(result & 0x80000000)) {
                                lbl_8063D558->_974_8 = TRUE;
                            }
                        }
                    }
                }
                for (u32 i = 0; i < ARRAY_LENGTH(lbl_8063D558->_148->_005f8); i++) {
                    fn_8005732C(lbl_8063D558->_148->_005f8[(u16)i].boxMon());
                    u32 result = fn_8014FEA8(lbl_8063D558->_148->_005f8[(u16)i].boxMon());
                    if (result & 2) {
                        BOOL isChecksumFailed = TRUE;
                        BoxPokemon_SetValue(lbl_8063D558->_148->_005f8[(u16)i].boxMon(),
                                            MON_DATA_CHECKSUM_FAILED,
                                            &isChecksumFailed);
                        if (!(result & 0x80000000)) {
                            lbl_8063D558->_974_8 = TRUE;
                        }
                    }
                }
                lbl_8063D558->_12c = 0x13;
                lbl_8063D558->_130 = 6;
                fn_8000B170(0x25E, 0, 1.0f);
                for (u32 i = 0; i < MAX_PC_BOXES; i++) {
                    fn_80177080(lbl_8063D558->_148->_582f4[(u16)i], lbl_8063D558->_238->names[(u16)i], PC_BOX_NAME_LEN);
                }
                fn_80177080(lbl_8063D558->_148->_585c4, TrainerInfo_Name(lbl_8063D558->_1f0[0]), 20);
                switch (TrainerInfo_GameCode(lbl_8063D558->_1f0[0])) {
                    case 0: fn_80162940(0x19B, 1, TRUE); break;
                    case 1: fn_80162940(0x19B, 2, TRUE); break;
                }
                lbl_8063D558->_128 = 0xA9;
                fn_80253DB0(lbl_8063D558->_0c0[5], 2, 0);
                fn_80253DF0(lbl_8063D558->_0c0[29], 8, FALSE);
                fn_80253DF0(lbl_8063D558->_0c0[30], 8, FALSE);
                lbl_8063D558->_12c = 0x13;
                lbl_8063D558->_974_10 = FALSE;
                fn_800E553C();
            }
            break;
        case 0xA9:
            if (fn_80059A6C(0x80, 1, 0, 1) == 0x80000000) {
                fn_80056274();
                lbl_8063D558->_128 = 0xAA;
            }
            break;
        case 0xAA:
            if (fn_800562F8()) {
                lbl_8063D558->_974_10 = FALSE;
                fn_80253DF0(lbl_8063D558->_0c0[0], 8, FALSE);
                fn_80253DF0(lbl_8063D558->_0c0[5], 8, FALSE);
                lbl_8063D558->_128 = 0;
            }
            break;
        case 0xB4:
            lbl_8063D558->_12c = 0x14;
            lbl_8063D558->_974_31 = TRUE;
            fn_80253DB0(lbl_8063D558->_0c0[5], 2, 0);
            lbl_8063D558->_974_10 = FALSE;
            fn_80162FD4();
            fn_80253DF0(lbl_8063D558->_0c0[29], 8, FALSE);
            fn_80253DF0(lbl_8063D558->_0c0[30], 8, FALSE);
            lbl_8063D558->_128 = 0xB5;
            break;
        case 0xB5:
            if (fn_80059A6C(0x80, 1, 0, 1) == 0x80000000) {
                fn_80056274();
                lbl_8063D558->_128 = 0xB6;
            }
            break;
        case 0xB6:
            if (fn_800562F8()) {
                fn_80253DF0(lbl_8063D558->_0c0[0], 8, FALSE);
                fn_80253DF0(lbl_8063D558->_0c0[5], 8, FALSE);
                lbl_8063D558->_128 = 0;
            }
            break;
        case 0xB7: lbl_8063D558->_128 = 0; break;
        case 0xAE:
            if (fn_80253DD0(lbl_8063D558->_0c0[5]) == 3) {
                fn_80253DB0(lbl_8063D558->_0c0[5], 2, 0);
                lbl_8063D558->_974_30_27 = 0;
                fn_80253DF0(lbl_8063D558->_0c0[4], 8, TRUE);
                fn_80253DB0(lbl_8063D558->_0c0[4], 6, 0);
                lbl_8063D558->_128 = 0xAF;
            }
            break;
        case 0xAF:
            if (fn_80253DD0(lbl_8063D558->_0c0[4]) == 3) {
                fn_800598F8(0, 0);
                fn_800599C8(1, 0, 0, 2, 0, 0);
                fn_800599C8(2, 0, 1, 0, 0, 0);
                lbl_8063D558->_128 = 0xB0;
            }
            break;
        case 0xB0: {
            u32 button = fn_80059A6C(0, 1, 0, 1);
            if (button & 0x80000000) {
                switch (button & 0xFFFF) {
                    case 1:
                        fn_80253DB0(lbl_8063D558->_0c0[4], 2, 0);
                        lbl_8063D558->_128 = 0xB1;
                        lbl_8063D558->_120 = 1;
                        break;
                    case 2:
                        fn_80253DB0(lbl_8063D558->_0c0[4], 3, 0);
                        lbl_8063D558->_128 = 0xB1;
                        lbl_8063D558->_120 = 2;
                        break;
                }
            } else {
                switch (button) {
                    case 1: fn_80253DB0(lbl_8063D558->_0c0[4], 0, 0); break;
                    case 2: fn_80253DB0(lbl_8063D558->_0c0[4], 1, 0); break;
                }
            }
            break;
        }
        case 0xB1:
            if (fn_80253DD0(lbl_8063D558->_0c0[4]) == 3) {
                lbl_8063D558->_128 = 0xB2;
                fn_80253DB0(lbl_8063D558->_0c0[4], 5, 0);
            }
            break;
        case 0xB2:
            if (fn_80253DD0(lbl_8063D558->_0c0[4]) == 3) {
                fn_80253DF0(lbl_8063D558->_0c0[4], 8, FALSE);
                lbl_8063D558->_128 = 0xB3;
            }
            break;
        case 0xB3:
            if (lbl_8063D558->_120 == 1) {
                fn_80056274();
                lbl_8063D558->_974_10 = FALSE;
                fn_80162FD4();
                lbl_8063D558->_128 = 0xB6;
            } else {
                lbl_8063D558->_12c = 0x11;
                lbl_8063D558->_130 = 0;
                fn_80253DB0(lbl_8063D558->_0c0[5], 0, 0);
                fn_80253DF0(lbl_8063D558->_0c0[29], 8, TRUE);
                fn_80253DB0(lbl_8063D558->_0c0[29], 0, 0);
                lbl_8063D558->_128 = 0xA6;
                fn_800598F8(0, 0);
                fn_800599C8(1, 0, 0, 0, 0, 0);
            }
            break;
    }
    if (lbl_8063D558->_128 == 0xA6 && lbl_8063D558->_130 == 0) {
        u32 button = fn_80059A6C(0, 1, 0, 1);
        if (button & 0x80000000) {
            switch (button & 0xFFFF) {
                case 1:
                    fn_80253DB0(lbl_8063D558->_0c0[5], 1, 0);
                    fn_80253DF0(lbl_8063D558->_0c0[29], 8, FALSE);
                    fn_80253DF0(lbl_8063D558->_0c0[30], 8, FALSE);
                    lbl_8063D558->_12c = 0x12;
                    lbl_8063D558->_128 = 0xAE;
                    break;
            }
        } else {
            switch (button) {
                case 1: fn_80253DB0(lbl_8063D558->_0c0[5], 0, 0); break;
            }
        }
    }
    if (lbl_8063D558->_12c == 0x12) {
        if (lbl_8063D558->_130 == 2) {
            fn_80253DF0(lbl_8063D558->_0c0[29], 8, TRUE);
            fn_80253DF0(lbl_8063D558->_0c0[30], 8, TRUE);
            fn_80253DB0(lbl_8063D558->_0c0[29], 0, 0);
            fn_80253DB0(lbl_8063D558->_0c0[30], 0, 0);
            lbl_8063D558->_128 = 0xA7;
            lbl_8063D558->_12c = 0x11;
            fn_80253DB0(lbl_8063D558->_0c0[4], 5, 0);
            lbl_8063D558->_974_26 = FALSE;
        }
    } else if (!lbl_8063D558->_974_26) {
        if (fn_80253DD0(lbl_8063D558->_0c0[4]) == 3) {
            fn_80253DF0(lbl_8063D558->_0c0[4], 8, FALSE);
            lbl_8063D558->_974_26 = TRUE;
        }
    }
    return lbl_8063D558->_128 == 0;
}

// TODO Assigns the players of the first four seats to the slots in the same order.
void fn_8012D098() {
    for (u32 i = 0; i < 4; i++) {
        for (u32 j = 0; j < 8; j++) {
            if ((u8)((u8)i + 1) == lbl_8063D558->_250[(u8)j]) {
                fn_801679F8((u8)i, (u8)j);
                break;
            }
        }
    }
}

// TODO Assigns the players of the seats to their slots.
void fn_8012D118() {
    for (int i = 0; i < 8; i++) {
        switch (lbl_8063D558->_250[i]) {
            case 1: fn_801679F8(lbl_8063D558->_258[0] - 1, i); break;
            case 2: fn_801679F8(lbl_8063D558->_258[1] - 1, i); break;
            case 3: fn_801679F8(lbl_8063D558->_258[2] - 1, i); break;
            case 4: fn_801679F8(lbl_8063D558->_258[3] - 1, i); break;
        }
    }
}

// TODO Assigns the players of two seats to the first two slots and copies their teams into the battle.
void fn_8012D1DC(u8 seat0, u8 seat1) {
    for (u32 i = 0; i < 8; i++) {
        if (seat0 == lbl_8063D558->_250[(u8)i]) {
            fn_801679F8(0, (u8)i);
            fn_8011C99C(1, &lbl_8063D558->_14c->_6c0c[(u8)i]);
        }
        if (seat1 == lbl_8063D558->_250[(u8)i]) {
            fn_801679F8(1, (u8)i);
            fn_8011C99C(2, &lbl_8063D558->_14c->_6c0c[(u8)i]);
        }
    }
    if (lbl_8063D558->_14c->_008a._0c_7 == 2) {
        fn_8011E0AC(50);
        lbl_8063D558->_14c->_044c[0] = lbl_8063D558->_14c->_1ffc[0];
        lbl_8063D558->_14c->_1224[0] = lbl_8063D558->_14c->_2dd4[0];
    }
}

// TODO Reads the team of a player, or of all of them for 0xFF.
BOOL fn_8012D2E8(int player) {
    int first;
    int last;
    Unk80058EA0_1FC *slot;
    switch (player) {
        case 0xFF:
            first = 0;
            last = 7;
            break;
        default:
            first = player;
            last = player;
            break;
    }
    for (u32 i = first; (u8)i <= (u8)last; i++) {
        const u16 *name = TrainerInfo_Name(lbl_8063D558->_1f0[(u8)i]);
        fn_80177080(lbl_8063D558->_14c->_6c0c[(u8)i]._000._004, name, 20);
        for (u32 j = 0; j < MAX_PARTY_SIZE; j++) {
            if (lbl_8063D558->_218[(u8)i] != NULL) {
                Pokemon *mon = Party_GetPokemonBySlotIndex(lbl_8063D558->_218[(u8)i], (u8)j);
                slot = &lbl_8063D558->_14c->_6c0c[(u8)i]._1fc[(u8)j];
                slot->_00 = *(Unk80058EA0_1FC_00 *)Pokemon_GetBoxPokemon(mon);
                if (fn_80056BD4(slot->boxMon())) {
                    lbl_8063D558->_14c->_6c0c[(u8)i]._1fc[(u8)j]._8a_7 = TRUE;
                }
                if (fn_8014FEA8(slot->boxMon()) & 2) {
                    BOOL isChecksumFailed = TRUE;
                    BoxPokemon_SetValue(slot->boxMon(), MON_DATA_CHECKSUM_FAILED, &isChecksumFailed);
                }
                fn_8005732C(slot->boxMon());
            }
        }
        lbl_8063D558->_14c->_6c0c[(u8)i]._545_4 = TRUE;
        if (lbl_8063D558->_210[(u8)i] == 0) {
            fn_800E4874(7, &lbl_8063D558->_14c->_6c0c[(u8)i], 0);
        } else {
            fn_800E4874(8, &lbl_8063D558->_14c->_6c0c[(u8)i], 0);
        }
        lbl_8063D558->_14c->_6c0c[(u8)i]._000._1ef = 0;
    }
    return TRUE;
}

// TODO Starts an animation of a layout.
void fn_8012D4CC(u32 layout, u32 animation) {
    fn_80253DB0(lbl_8063D558->_0c0[(u16)layout], animation, 0);
}

// TODO Shows or hides a layout.
void fn_8012D4E4(u32 layout, u32 isVisible) {
    fn_80253DF0(lbl_8063D558->_0c0[(u16)layout], 8, isVisible);
}

// TODO Returns the message with the symbol of a gender.
u32 fn_8012D500(u8 gender) {
    switch (gender) {
        case GENDER_MALE:   return 0xE8D;
        case GENDER_FEMALE: return 0xE90;
    }
    return 0;
}

// TODO Draws the name of a Pokemon.
void fn_8012D530(BoxPokemon *arg0, f32 *arg1, u32 arg2) {
    u32 color = arg2 | 0xFFFFFF00;
    s32 x = arg1[0];
    s32 y = arg1[4];
    s32 width = arg1[1] - arg1[0];
    s32 height = arg1[6] - arg1[4];
    if (fn_80056BD4(arg0)) {
        if (fn_80056E2C(arg0) && fn_80056EDC(arg0)) {
            fn_8015C308(0xF, fn_80056CC4(arg0));
            fn_80250134(0x3F9, x, y, width, height, color);
        } else {
            fn_8015C308(0xF, fn_8005697C(arg0));
            fn_80250134(0x3F9, x, y, width, height, color);
        }
    }
}

// TODO Draws the level and the gender of a Pokemon.
void fn_8012D640(BoxPokemon *arg0, f32 *arg1, u32 arg2, int arg3) {
    u32 color = arg2 | 0xFFFFFF00;
    s32 x = arg1[0];
    s32 y = arg1[4];
    s16 width = arg1[1] - arg1[0];
    s32 height = arg1[6] - arg1[4];
    width += 3;
    if (arg3 && fn_80056BD4(arg0)) {
        if (fn_80056E2C(arg0)) {
            return;
        }
        fn_8015C308(0x1B, reinterpret_cast<const void *>(BoxPokemon_GetValue(arg0, MON_DATA_LEVEL, NULL)));
        fn_80250134(0xEA0, x - 1, y, width, height, color);
    }
    fn_80250134(fn_8012D500(fn_80056A5C(arg0)), x + 0x35, y, width, height, color);
}

// TODO Reads the data of the players that have a seat while the layout is visible.
void fn_8012D74C(s16 handle) {
    u32 isVisible;
    fn_80253E4C(handle, 8, &isVisible);
    if (isVisible) {
        lbl_8063D558->_240 = 0;
        for (u32 i = 0; i < 8; i++) {
            if (lbl_8063D558->_250[(u16)i] != 0xFF) {
                lbl_8063D558->_1d0[(u16)i] = fn_80164C6C((u16)i);
                if (lbl_8063D558->_1d0[(u16)i] != NULL) {
                    lbl_8063D558->_1f0[(u16)i] = fn_80166B04(lbl_8063D558->_1d0[(u16)i]);
                    if (lbl_8063D558->_1f0[(u16)i] != NULL) {
                        lbl_8063D558->_210[(u16)i] = TrainerInfo_Gender(lbl_8063D558->_1f0[(u16)i]) != GENDER_MALE;
                        lbl_8063D558->_218[(u16)i] = fn_80166AD4(lbl_8063D558->_1d0[(u16)i]);
                        if (lbl_8063D558->_218[(u16)i] == NULL) {
                            lbl_8063D558->_1f0[(u16)i] = NULL;
                        }
                    }
                    if (lbl_8063D558->_1f0[(u16)i] != NULL) {
                        lbl_8063D558->_240++;
                    }
                }
            }
        }
        if (lbl_8063D558->_974_15) {
            fn_80056358(TRUE, TRUE, TRUE, (u8)lbl_8063D558->_240, FALSE);
        }
        lbl_8063D558->_244 = lbl_8063D558->_240;
    }
}

// TODO Reads the data of all the players while the layout is visible.
void fn_8012D8BC(s16 handle) {
    u32 isVisible;
    fn_80253E4C(handle, 8, &isVisible);
    if (isVisible) {
        if (fn_80164D78() || fn_80164DA8() != 1 || lbl_8063D558->_974_17) {
            return;
        }
        lbl_8063D558->_240 = 0;
        for (u32 i = 0; i < 8; i++) {
            lbl_8063D558->_1d0[(u16)i] = fn_80164C6C((u16)i);
            if (lbl_8063D558->_1d0[(u16)i] != NULL) {
                lbl_8063D558->_1f0[(u16)i] = fn_80166B04(lbl_8063D558->_1d0[(u16)i]);
                if (lbl_8063D558->_1f0[(u16)i] != NULL) {
                    lbl_8063D558->_210[(u16)i] = TrainerInfo_Gender(lbl_8063D558->_1f0[(u16)i]) != GENDER_MALE;
                    lbl_8063D558->_218[(u16)i] = fn_80166AD4(lbl_8063D558->_1d0[(u16)i]);
                    if (lbl_8063D558->_218[(u16)i] == NULL) {
                        lbl_8063D558->_1f0[(u16)i] = NULL;
                    }
                }
                if (lbl_8063D558->_1f0[(u16)i] != NULL) {
                    lbl_8063D558->_240++;
                }
            }
        }
        if (lbl_8063D558->_974_15) {
            fn_80056358(TRUE, TRUE, TRUE, (u8)lbl_8063D558->_240, FALSE);
        }
        lbl_8063D558->_244 = lbl_8063D558->_240;
    }
}

// TODO Reads the data of all the players.
void fn_8012DA40() {
    if (fn_80164D78() || fn_80164DA8() != 1 || lbl_8063D558->_974_17) {
        return;
    }
    lbl_8063D558->_240 = 0;
    for (u32 i = 0; i < 8; i++) {
        lbl_8063D558->_1d0[(u16)i] = fn_80164C6C((u16)i);
        if (lbl_8063D558->_1d0[(u16)i] != NULL) {
            lbl_8063D558->_1f0[(u16)i] = fn_80166B04(lbl_8063D558->_1d0[(u16)i]);
            if (lbl_8063D558->_1f0[(u16)i] != NULL) {
                lbl_8063D558->_210[(u16)i] = TrainerInfo_Gender(lbl_8063D558->_1f0[(u16)i]) != GENDER_MALE;
                lbl_8063D558->_218[(u16)i] = fn_80166AD4(lbl_8063D558->_1d0[(u16)i]);
                if (lbl_8063D558->_218[(u16)i] == NULL) {
                    lbl_8063D558->_1f0[(u16)i] = NULL;
                }
            }
            if (lbl_8063D558->_1f0[(u16)i] != NULL) {
                lbl_8063D558->_240++;
            }
        }
    }
    if (lbl_8063D558->_974_15) {
        fn_80056358(TRUE, TRUE, TRUE, (u8)lbl_8063D558->_240, FALSE);
    }
    lbl_8063D558->_244 = lbl_8063D558->_240;
}

// TODO Goes to the step 0x9D when a player of the battle is missing, then to the given step.
void fn_8012DBA8(u32 step) {
    switch (lbl_8063D558->_1938) {
        case UNK_8011E1FC_MODE_TWO_PLAYERS:
            if (lbl_8063D558->_244 < 2) {
                lbl_8063D558->_1ad8 = step;
                lbl_8063D558->_128 = 0x9D;
            }
            break;
        case UNK_8011E1FC_MODE_MULTI:
            if (lbl_8063D558->_244 < 4) {
                lbl_8063D558->_1ad8 = step;
                lbl_8063D558->_128 = 0x9D;
            }
            break;
        case UNK_8011E1FC_MODE_KNOCKOUT:
            if (lbl_8063D558->_244 < lbl_8063D558->_24c) {
                lbl_8063D558->_1ad8 = step;
                lbl_8063D558->_128 = 0x9D;
            }
            break;
    }
}

// TODO Sends the teams to the players that select their Pokemon.
void fn_8012DC38(u8 player0, u8 player1, u8 player2, u8 player3) {
    lbl_8063D558->_9b0[0] = player0;
    lbl_8063D558->_9b0[1] = player1;
    lbl_8063D558->_9b0[2] = player2;
    lbl_8063D558->_9b0[3] = player3;
    for (u32 i = 0; i < 4; i++) {
        lbl_8063D558->_9ac[(u8)i] = UNK_8011E1FC_SELECTION_SEND;
        lbl_8063D558->_97c[(u8)i]._0[0] = 0;
        lbl_8063D558->_97c[(u8)i]._0[1] = 0;
        lbl_8063D558->_97c[(u8)i]._0[2] = 0;
        lbl_8063D558->_97c[(u8)i]._0[3] = 0;
        lbl_8063D558->_97c[(u8)i]._0[4] = 0;
        lbl_8063D558->_97c[(u8)i]._0[5] = 0;
        lbl_8063D558->_97c[(u8)i]._6 = 1;
        u8 kind;
        switch (lbl_8063D558->_14c->_0008) {
            case 2:
                if (lbl_8063D558->_974_14) {
                    kind = 3;
                } else {
                    kind = 0;
                }
                break;
            case 1:  kind = 1; break;
            default: kind = 2; break;
        }
        lbl_8063D558->_97c[(u8)i]._7 = kind;
        lbl_8063D558->_9b8[(u8)i].currentCount = MAX_PARTY_SIZE;
        lbl_8063D558->_9b8[(u8)i].capacity = MAX_PARTY_SIZE;
    }
    if (player0 != 0xFF) {
        for (u32 i = 0; i < MAX_PARTY_SIZE; i++) {
            if (!fn_80056BD4(lbl_8063D558->_195c[0][0][(u8)i])) {
                memset(&lbl_8063D558->_9b8[0].pokemon[(u8)i], 0, Pokemon_GetStructSize());
            } else {
                Pokemon_FromBoxPokemon(lbl_8063D558->_195c[0][0][(u8)i], &lbl_8063D558->_9b8[0].pokemon[(u8)i]);
            }
        }
        fn_8012E52C(0, 0);
        fn_80168084(player0, &lbl_8063D558->_9b8[0]);
    }
    if (player1 != 0xFF) {
        for (u32 i = 0; i < MAX_PARTY_SIZE; i++) {
            if (!fn_80056BD4(lbl_8063D558->_195c[1][0][(u8)i])) {
                memset(&lbl_8063D558->_9b8[1].pokemon[(u8)i], 0, Pokemon_GetStructSize());
            } else {
                Pokemon_FromBoxPokemon(lbl_8063D558->_195c[1][0][(u8)i], &lbl_8063D558->_9b8[1].pokemon[(u8)i]);
            }
        }
        fn_8012E52C(1, 0);
        fn_80168084(player1, &lbl_8063D558->_9b8[1]);
    }
    if (player2 != 0xFF) {
        for (u32 i = 0; i < MAX_PARTY_SIZE; i++) {
            if (!fn_80056BD4(lbl_8063D558->_195c[0][1][(u8)i])) {
                memset(&lbl_8063D558->_9b8[2].pokemon[(u8)i], 0, Pokemon_GetStructSize());
            } else {
                Pokemon_FromBoxPokemon(lbl_8063D558->_195c[0][1][(u8)i], &lbl_8063D558->_9b8[2].pokemon[(u8)i]);
            }
        }
        fn_8012E52C(2, 0);
        fn_80168084(player2, &lbl_8063D558->_9b8[2]);
    }
    if (player3 != 0xFF) {
        for (u32 i = 0; i < MAX_PARTY_SIZE; i++) {
            if (!fn_80056BD4(lbl_8063D558->_195c[1][1][(u8)i])) {
                memset(&lbl_8063D558->_9b8[3].pokemon[(u8)i], 0, Pokemon_GetStructSize());
            } else {
                Pokemon_FromBoxPokemon(lbl_8063D558->_195c[1][1][(u8)i], &lbl_8063D558->_9b8[3].pokemon[(u8)i]);
            }
        }
        fn_8012E52C(3, 0);
        fn_80168084(player3, &lbl_8063D558->_9b8[3]);
    }
}

// TODO Sends the team of the opponent to the players that exchange a Pokemon.
void fn_8012DFF0() {
    u8 player0 = lbl_8063D558->_9b0[0];
    u8 player1 = lbl_8063D558->_9b0[1];
    for (u32 i = 0; i < 4; i++) {
        lbl_8063D558->_9ac[(u8)i] = UNK_8011E1FC_SELECTION_SEND;
        lbl_8063D558->_97c[(u8)i]._0[0] = 0;
        lbl_8063D558->_97c[(u8)i]._0[1] = 0;
        lbl_8063D558->_97c[(u8)i]._0[2] = 0;
        lbl_8063D558->_97c[(u8)i]._0[3] = 0;
        lbl_8063D558->_97c[(u8)i]._0[4] = 0;
        lbl_8063D558->_97c[(u8)i]._0[5] = 0;
        lbl_8063D558->_97c[(u8)i]._6 = 1;
        lbl_8063D558->_97c[(u8)i]._7 = 4;
        lbl_8063D558->_9b8[(u8)i].currentCount = MAX_PARTY_SIZE;
        lbl_8063D558->_9b8[(u8)i].capacity = MAX_PARTY_SIZE;
    }
    if (player0 != 0xFF) {
        for (u32 i = 0; i < MAX_PARTY_SIZE; i++) {
            if (!fn_80056BD4(lbl_8063D558->_195c[1][0][(u8)i])) {
                memset(&lbl_8063D558->_9b8[0].pokemon[(u8)i], 0, Pokemon_GetStructSize());
            } else {
                Pokemon_FromBoxPokemon(lbl_8063D558->_195c[1][0][(u8)i], &lbl_8063D558->_9b8[0].pokemon[(u8)i]);
            }
        }
        fn_8012E6CC(0, 0);
        fn_80168084(player0, &lbl_8063D558->_9b8[0]);
    }
    if (player1 != 0xFF) {
        for (u32 i = 0; i < MAX_PARTY_SIZE; i++) {
            if (!fn_80056BD4(lbl_8063D558->_195c[0][0][(u8)i])) {
                memset(&lbl_8063D558->_9b8[1].pokemon[(u8)i], 0, Pokemon_GetStructSize());
            } else {
                Pokemon_FromBoxPokemon(lbl_8063D558->_195c[0][0][(u8)i], &lbl_8063D558->_9b8[1].pokemon[(u8)i]);
            }
        }
        fn_8012E6CC(1, 0);
        fn_80168084(player1, &lbl_8063D558->_9b8[1]);
    }
}

// Bits of fn_801502A0 for each Pokemon of a team.
/* 0x8064138C */ static const u8 lbl_8064138C[MAX_PARTY_SIZE] = {0x02, 0x04, 0x08, 0x10, 0x20, 0x40};

// TODO Exchanges the selections with the players; returns whether every team has its own.
BOOL fn_8012E208() {
    u8 *marks[4] = {
        lbl_8063D558->_19cc[0][0],
        lbl_8063D558->_19cc[1][0],
        lbl_8063D558->_19cc[0][1],
        lbl_8063D558->_19cc[1][1],
    };
    u8 doneCount = 0;
    for (u32 i = 0; i < 4; i++) {
        if (lbl_8063D558->_9b0[(u8)i] != 0xFF) {
            switch (lbl_8063D558->_9ac[(u8)i]) {
                case UNK_8011E1FC_SELECTION_SEND:
                    fn_801680B0(lbl_8063D558->_9b0[(u8)i], &lbl_8063D558->_97c[(u8)i]);
                    lbl_8063D558->_9ac[(u8)i] = UNK_8011E1FC_SELECTION_RECEIVE;
                    break;
                case UNK_8011E1FC_SELECTION_RECEIVE:
                    if (fn_80168148(lbl_8063D558->_9b0[(u8)i], &lbl_8063D558->_97c[(u8)i]) != NULL) {
                        lbl_8063D558->_9ac[(u8)i] = UNK_8011E1FC_SELECTION_SEND;
                        if (lbl_8063D558->_97c[(u8)i]._6 == 0) {
                            lbl_8063D558->_9ac[(u8)i] = UNK_8011E1FC_SELECTION_DONE;
                        } else {
                            u8 selection = 0;
                            u8 count = 0;
                            for (u32 j = 0; j < MAX_PARTY_SIZE; j++) {
                                if (lbl_8063D558->_97c[(u8)i]._0[(u8)j] != 0 &&
                                    lbl_8063D558->_97c[(u8)i]._0[(u8)j] != 7) {
                                    count++;
                                    selection |= lbl_8064138C[(u8)j];
                                }
                            }
                            fn_8012E52C(i, selection);
                            for (u32 j = 0; j < MAX_PARTY_SIZE; j++) {
                                if ((u8)j < count) {
                                    marks[(u8)i][(u8)j] = TRUE;
                                } else {
                                    marks[(u8)i][(u8)j] = FALSE;
                                }
                            }
                        }
                    }
                    break;
                case UNK_8011E1FC_SELECTION_DONE: doneCount++; break;
            }
        } else {
            doneCount++;
        }
    }
    return doneCount == 4;
}

// TODO The same for the Pokemon that the two players exchange.
BOOL fn_8012E3D4() {
    u8 doneCount = 0;
    for (u32 i = 0; i < 2; i++) {
        switch (lbl_8063D558->_9ac[(u8)i]) {
            case UNK_8011E1FC_SELECTION_SEND:
                fn_801680B0(lbl_8063D558->_9b0[(u8)i], &lbl_8063D558->_97c[(u8)i]);
                lbl_8063D558->_9ac[(u8)i] = UNK_8011E1FC_SELECTION_RECEIVE;
                break;
            case UNK_8011E1FC_SELECTION_RECEIVE:
                if (fn_80168148(lbl_8063D558->_9b0[(u8)i], &lbl_8063D558->_97c[(u8)i]) != NULL) {
                    lbl_8063D558->_9ac[(u8)i] = UNK_8011E1FC_SELECTION_SEND;
                    if (lbl_8063D558->_97c[(u8)i]._6 == 0) {
                        lbl_8063D558->_9ac[(u8)i] = UNK_8011E1FC_SELECTION_DONE;
                    } else {
                        u8 selection = 0;
                        for (u32 j = 0; j < MAX_PARTY_SIZE; j++) {
                            if (lbl_8063D558->_97c[(u8)i]._0[(u8)j] != 0 && lbl_8063D558->_97c[(u8)i]._0[(u8)j] != 7) {
                                selection |= lbl_8064138C[(u8)j];
                            }
                        }
                        fn_8012E6CC(i, selection);
                    }
                }
                break;
            case UNK_8011E1FC_SELECTION_DONE: doneCount++; break;
        }
    }
    return doneCount == 2;
}

// TODO Marks the Pokemon that a player cannot add to the selection, and sets whether the selection is valid.
void fn_8012E52C(u8 team, u8 selection) {
    for (u32 i = 0; i < MAX_PARTY_SIZE; i++) {
        if (lbl_8063D558->_97c[team]._0[(u8)i] == 7) {
            lbl_8063D558->_97c[team]._0[(u8)i] = 0;
        }
    }
    u32 result;
    switch (team) {
        case 0: result = fn_801502A0(&lbl_8063D558->_14c->_1ffc[0], selection, 0xFF); break;
        case 1: result = fn_801502A0(&lbl_8063D558->_14c->_2dd4[0], selection, 0xFF); break;
        case 2: result = fn_801502A0(&lbl_8063D558->_14c->_1ffc[1], selection, 0xFF); break;
        case 3: result = fn_801502A0(&lbl_8063D558->_14c->_2dd4[1], selection, 0xFF); break;
    }
    if (result & 0x04000000) {
        lbl_8063D558->_97c[team]._0[0] = 7;
    }
    if (result & 0x08000000) {
        lbl_8063D558->_97c[team]._0[1] = 7;
    }
    if (result & 0x10000000) {
        lbl_8063D558->_97c[team]._0[2] = 7;
    }
    if (result & 0x20000000) {
        lbl_8063D558->_97c[team]._0[3] = 7;
    }
    if (result & 0x40000000) {
        lbl_8063D558->_97c[team]._0[4] = 7;
    }
    if (result & 0x80000000) {
        lbl_8063D558->_97c[team]._0[5] = 7;
    }
    if (result & 0x400) {
        lbl_8063D558->_97c[team]._6 = 0;
    } else {
        lbl_8063D558->_97c[team]._6 = 1;
    }
}

// TODO Marks the Pokemon that a player cannot take from the opponent, and sets whether the selection is valid.
void fn_8012E6CC(u8 team, u8 selection) {
    u32 result;
    switch (team) {
        case 1: result = fn_801502A0(&lbl_8063D558->_14c->_044c[0], selection | 0x8000, 0xFF); break;
        case 0: result = fn_801502A0(&lbl_8063D558->_14c->_1224[0], selection | 0x8000, 0xFF); break;
    }
    if (result & 0x04000000) {
        lbl_8063D558->_97c[team]._0[0] = 7;
    }
    if (result & 0x08000000) {
        lbl_8063D558->_97c[team]._0[1] = 7;
    }
    if (result & 0x10000000) {
        lbl_8063D558->_97c[team]._0[2] = 7;
    }
    if (result & 0x20000000) {
        lbl_8063D558->_97c[team]._0[3] = 7;
    }
    if (result & 0x40000000) {
        lbl_8063D558->_97c[team]._0[4] = 7;
    }
    if (result & 0x80000000) {
        lbl_8063D558->_97c[team]._0[5] = 7;
    }
    if (result & 0x400) {
        lbl_8063D558->_97c[team]._6 = 0;
    } else {
        lbl_8063D558->_97c[team]._6 = 1;
    }
}

// TODO Puts the selected Pokemon in the teams of the battle, in their order.
void fn_8012E81C() {
    Unk80058EA0 *sources[4] = {
        &lbl_8063D558->_14c->_1ffc[0],
        &lbl_8063D558->_14c->_2dd4[0],
        &lbl_8063D558->_14c->_1ffc[1],
        &lbl_8063D558->_14c->_2dd4[1],
    };
    Unk80058EA0 *teams[4] = {
        &lbl_8063D558->_14c->_044c[0],
        &lbl_8063D558->_14c->_1224[0],
        &lbl_8063D558->_14c->_044c[1],
        &lbl_8063D558->_14c->_1224[1],
    };
    for (u32 i = 0; i < 4; i++) {
        for (u32 j = 0; j < MAX_PARTY_SIZE; j++) {
            memset(&teams[(u8)i]->_1fc[(u8)j]._00, 0, sizeof(BoxPokemon));
            teams[(u8)i]->_1fc[(u8)j]._8a_7 = FALSE;
            for (u32 k = 0; k < MAX_PARTY_SIZE; k++) {
                if ((u8)j + 1 == lbl_8063D558->_97c[(u8)i]._0[(u8)k]) {
                    memcpy(&teams[(u8)i]->_1fc[(u8)j]._00, &sources[(u8)i]->_1fc[(u8)k]._00, sizeof(BoxPokemon));
                    teams[(u8)i]->_1fc[(u8)j]._8a_7 = TRUE;
                }
            }
        }
    }
}

// TODO Exchanges the selected Pokemon of the two teams.
void fn_8012E950() {
    BoxPokemon *temp = &lbl_8063D558->_19ec;
    BoxPokemon *boxMon0;
    BoxPokemon *boxMon1;
    for (u32 i = 0; i < MAX_PARTY_SIZE; i++) {
        if (lbl_8063D558->_97c[0]._0[(u8)i] == 1) {
            boxMon0 = lbl_8063D558->_14c->_1224[0]._1fc[(u8)i].boxMon();
        }
        if (lbl_8063D558->_97c[1]._0[(u8)i] == 1) {
            boxMon1 = lbl_8063D558->_14c->_044c[0]._1fc[(u8)i].boxMon();
        }
    }
    memcpy(temp, boxMon1, sizeof(BoxPokemon));
    memcpy(boxMon1, boxMon0, sizeof(BoxPokemon));
    memcpy(boxMon0, temp, sizeof(BoxPokemon));
}

// TODO Returns whether a team follows the rules of the battle.
BOOL fn_8012EA0C(Unk80058EA0 *team) {
    BoxPokemon *boxMons[MAX_PARTY_SIZE];
    BoxPokemon *levelBoxMons[MAX_PARTY_SIZE];
    u16 species[MAX_PARTY_SIZE];
    u16 items[MAX_PARTY_SIZE];
    u16 levels[MAX_PARTY_SIZE];
    if (fn_801502A0(team, 1, 0xFF) & 1) {
        return FALSE;
    }
    int count;
    switch (fn_8011C974()->_008a._06) {
        case 0:
            if (fn_8011C974()->_0008 == 1) {
                count = 2;
            } else {
                count = 1;
            }
            break;
        case 7:
            if (fn_8011C974()->_0008 == 1) {
                count = 4;
            } else {
                count = 3;
            }
            break;
        default:
            if (fn_8011C974()->_008a._06 == 1) {
                fn_8011C974()->_0008 = 2;
            }
            count = fn_8011C974()->_008a._06;
            break;
    }
    for (u32 i = 0; i < MAX_PARTY_SIZE; i++) {
        boxMons[(u16)i] = team->_1fc[(u16)i].boxMon();
        species[(u16)i] = SPECIES_NONE;
        items[(u16)i] = ITEM_NONE;
        if (fn_80056BD4(boxMons[(u16)i])) {
            species[(u16)i] = BoxPokemon_GetValue(boxMons[(u16)i], MON_DATA_SPECIES, NULL);
            items[(u16)i] = BoxPokemon_GetValue(boxMons[(u16)i], MON_DATA_HELD_ITEM, NULL);
        }
    }
    if (!fn_8011C974()->_008a._0c_0) {
        for (u32 i = 0; i < MAX_PARTY_SIZE; i++) {
            if (species[(u8)i] != SPECIES_NONE) {
                for (u32 j = 0; j < MAX_PARTY_SIZE; j++) {
                    if (species[(u8)j] != SPECIES_NONE && (u8)i != (u8)j && species[(u8)i] == species[(u8)j]) {
                        return FALSE;
                    }
                }
            }
        }
    }
    if (!fn_8011C974()->_008a._0c_1) {
        for (u32 i = 0; i < MAX_PARTY_SIZE; i++) {
            if (items[(u8)i] != ITEM_NONE) {
                for (u32 j = 0; j < MAX_PARTY_SIZE; j++) {
                    if (items[(u8)j] != ITEM_NONE && (u8)i != (u8)j && items[(u8)i] == items[(u8)j]) {
                        return FALSE;
                    }
                }
            }
        }
    }
    if (fn_8011C974()->_008a._0c_7 == 3) {
        for (u32 i = 0; i < MAX_PARTY_SIZE; i++) {
            levelBoxMons[(u16)i] = team->_1fc[(u16)i].boxMon();
            levels[(u16)i] = 0xFFFF;
            if (fn_80056BD4(levelBoxMons[(u16)i])) {
                levels[(u16)i] = BoxPokemon_GetValue(levelBoxMons[(u16)i], MON_DATA_LEVEL, NULL);
                if (fn_8011C974()->_008a._00 > levels[(u16)i]) {
                    levels[(u16)i] = 0xFFFF;
                }
                if (fn_8011C974()->_008a._02 < levels[(u16)i]) {
                    levels[(u16)i] = 0xFFFF;
                }
            }
        }
        for (u32 i = 0; i < MAX_PARTY_SIZE; i++) {
            for (u32 j = MAX_PARTY_SIZE - 1; (u8)j > (u8)i; j--) {
                if (levels[(u8)j - 1] > levels[(u8)j]) {
                    u16 level = levels[(u8)j];
                    levels[(u8)j] = levels[(u8)j - 1];
                    levels[(u8)j - 1] = level;
                }
            }
        }
        u16 sum = 0;
        for (u32 i = 0; (u8)i < count; i++) {
            sum += levels[(u8)i];
        }
        if (fn_8011C974()->_008a._04 < sum) {
            return FALSE;
        }
    }
    return TRUE;
}

// TODO Allocates the copy of the save.
void fn_8012ED9C() {
    if (lbl_8063D558->_1ac4 == NULL) {
        lbl_8063D558->_1ac4 = (Unk8015F6E0 *)GSmem::allocFromHeapAlignedTop(gUnkHeap2, SAVE_SIZE, 64);
        memset(lbl_8063D558->_1ac4, 0, SAVE_SIZE);
    }
}

// TODO Frees the copy of the save.
void fn_8012EE00() {
    if (lbl_8063D558->_1ac4 != NULL) {
        GSmem::freeToHeap(gUnkHeap2, lbl_8063D558->_1ac4);
        lbl_8063D558->_1ac4 = NULL;
    }
}

// TODO Swaps the save for its copy and keeps the rules.
void fn_8012EE40() {
    if (lbl_8063D558->_1ac4 != NULL) {
        lbl_8063D558->_1ac8 = (Unk8015F6E0 *)GSmem::allocFromHeapAlignedTop(gUnkHeap2, SAVE_SIZE, 64);
        memset(lbl_8063D558->_1ac8, 0, SAVE_SIZE);
        *lbl_8063D558->_1ac8 = *lbl_8063D558->_148;
        *lbl_8063D558->_148 = *lbl_8063D558->_1ac4;
        for (u32 i = 0; i < 3; i++) {
            lbl_8063D558->_148->_660b8[(u16)i] = lbl_8063D558->_1ac8->_660b8[(u16)i];
            memcpy(lbl_8063D558->_148->_660e2[(u16)i],
                   lbl_8063D558->_1ac8->_660e2[(u16)i],
                   sizeof(lbl_8063D558->_148->_660e2[0]));
        }
    }
}

// TODO Keeps the current save in the copy and restores the one that fn_8012EE40 replaced.
void fn_8012EF60() {
    if (lbl_8063D558->_1ac4 != NULL) {
        *lbl_8063D558->_1ac4 = *lbl_8063D558->_148;
        *lbl_8063D558->_148 = *lbl_8063D558->_1ac8;
        if (lbl_8063D558->_1ac8 != NULL) {
            GSmem::freeToHeap(gUnkHeap2, lbl_8063D558->_1ac8);
            lbl_8063D558->_1ac8 = NULL;
        }
    }
}

// TODO Returns whether the communication is lost while the value 0x261, which fn_8011F1C8 sets, is 3.
BOOL fn_8012EFC8() {
    if (fn_80162A90(0x261) == 3 && lbl_8063D558->_974_13) {
        return TRUE;
    }
    return FALSE;
}

// TODO Returns whether the language of a save is the language of the console.
BOOL fn_8012F010(u32 index) {
    if (index > 3) {
        return FALSE;
    }
    return fn_80058BA4() == lbl_8063D558->_138[(u8)index]->_4;
}

// TODO Returns whether a save exists and has the language of the console.
BOOL fn_8012F070(u32 index) {
    if (lbl_8063D558->_138[(u8)index]->_0_31 == 1 && fn_8012F010(index)) {
        return TRUE;
    }
    return FALSE;
}
