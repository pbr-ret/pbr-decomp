#include ".unsorted/8007CFB0.hpp"

#include ".unsorted/800097D8.hpp"
#include ".unsorted/8000ADC0.hpp"
#include ".unsorted/80024914.hpp"
#include ".unsorted/80050324.hpp"
#include ".unsorted/800559D4.hpp"
#include ".unsorted/800598F8.hpp"
#include ".unsorted/8005A588.hpp"
#include ".unsorted/80158E50.hpp"
#include ".unsorted/8015D390.hpp"
#include ".unsorted/80249D38.hpp"
#include ".unsorted/80250F18.hpp"
#include ".unsorted/80253FEC.hpp"
#include "gs/GScache.hpp"
#include "gs/GSfsys.hpp"
#include "gs/GSinput.hpp"
#include "gs/GSrender.hpp"

#include <revolution/wpad.h>
#include <string.h>

#include "common.hpp"

extern f32 lbl_8063D988;

/* 0x8040CE78 */ static s16 lbl_8040CE78[8] = {-1, -1, -1, -1, -1, -1, -1, -1};

/* 0x8047A948 */ static void *lbl_8047A948[8];
/* 0x8047A968 */ static Unk8047A968 lbl_8047A968;
/* 0x8047A978 */ static Unk8047A968 lbl_8047A978;
/* 0x8047A988 */ static u16 lbl_8047A988[10];
/* 0x8047A99C */ static u16 lbl_8047A99C[10];

/* 0x8063D4F0 */ static u8 lbl_8063D4F0 = 3;
/* 0x8063D4F1 */ static u8 lbl_8063D4F1 = 1;

/* 0x8063ECB6 */ static u16 lbl_8063ECB6;
/* 0x8063ECB8 */ static u16 lbl_8063ECB8;
/* 0x8063ECBC */ static u32 lbl_8063ECBC;
/* 0x8063ECC0 */ static u32 lbl_8063ECC0;
/* 0x8063ECC4 */ static s32 lbl_8063ECC4;
/* 0x8063ECC8 */ static s32 lbl_8063ECC8 = static_cast<s32>(0.5f + 30.0f * lbl_8063D988);

// TODO Name: tells for a device type of WPADProbe whether the choices of the controls are available
BOOL fn_8007CFB0(u32) {
    return TRUE;
}

// TODO Name
void fn_8007CFB8() {
    GSfsys::loadFsys(1003);
    lbl_8047A948[0] = fn_80055D98(1003, 0x06091A00);
    lbl_8047A948[2] = fn_80055D98(1003, 0x06071A00);
    lbl_8047A948[3] = fn_80055D98(1003, 0x06061A00);
    lbl_8047A948[4] = fn_80055D98(1003, 0x06051A00);
    lbl_8047A948[5] = fn_80055D98(14, 0x044C1A00);
    lbl_8047A948[6] = fn_80055D98(14, 0x19A51A00);
    lbl_8047A948[7] = fn_80055D98(1003, 0x23821A00);

    lbl_8040CE78[0] = fn_80253C38(lbl_8047A948[0], NULL, fn_8007EE34, fn_8007F328, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8040CE78[2] = fn_80253C38(lbl_8047A948[2], NULL, fn_8007EFB4, fn_8007F3D8, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8040CE78[3] = fn_80253C38(lbl_8047A948[3], NULL, fn_8007F0A8, fn_8007F478, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8040CE78[4] = fn_80253C38(lbl_8047A948[4], NULL, fn_8007F0AC, fn_8007F590, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8040CE78[5] = fn_80253C38(lbl_8047A948[5], NULL, NULL, fn_8007F714, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8040CE78[6] = fn_80253C38(lbl_8047A948[6], fn_8007ED00, fn_8007ED44, NULL, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8040CE78[7] = fn_80253C38(lbl_8047A948[7], NULL, fn_8007F1DC, fn_8007F674, 0xFFFFFFFF, 0, TRUE, 0);

    lbl_8063ECC4 = fn_80253F6C(NULL, NULL, -1);
    Unk8015F690 *settings = fn_8015F690();
    settings->_41 = 1;
    memcpy(&lbl_8047A968, &settings->_40, sizeof(lbl_8047A968));
    memcpy(&lbl_8047A978, &settings->_40, sizeof(lbl_8047A978));
}

// TODO Name
void fn_8007D224() {
    Unk8015F690 *settings = fn_8015F690();
    settings->_43 = 1;
    settings->_44 = 1;
    settings->_45 = 1;
    settings->_41 = 1;
    settings->_48 = fn_80058B10(false);
    settings->_4c = 0;
}

// TODO Name
void fn_8007D27C() {
    Unk8015F690 *settings = fn_8015F690();
    settings->_41 = 1;
    settings->_48 = fn_80058B10(false);
}

// TODO Name
void fn_8007D2C0() {
    if (lbl_8040CE78[0] == -1) {
        return;
    }
    for (int i = 0; i < 8; i++) {
        if (lbl_8040CE78[i] != -1) {
            fn_80253CCC(lbl_8040CE78[i]);
        }
    }
    for (int i = 0; i < 8; i++) {
        if (lbl_8047A948[i] != NULL) {
            fn_80250360(lbl_8047A948[i]);
        }
    }
    for (int i = 0; i < 8; i++) {
        lbl_8040CE78[i] = -1;
        lbl_8047A948[i] = NULL;
    }
    lbl_8063ECB6 = 0;
    fn_80253F8C(lbl_8063ECC4);
    lbl_8063ECC4 = -1;
    GSfsys::fn_80249890(1003);
    GScache::freeFsysCacheEntries(1003);
}

// TODO Name
void fn_8007D3CC() {
    lbl_8063ECB6 = 1;
    fn_80253F6C(fn_8007D3F8, fn_8007EA80, lbl_8063ECC4);
}

// TODO Name
u8 fn_8007D3EC() {
    return lbl_8047A968._0;
}

// TODO Name: first callback of lbl_8063ECC4, the state machine of the screen
// TODO Does not match yet: mHomeMenuActive is loaded twice, because GSvideo::_unkCondition1 is not const (0x1690 bytes
// instead of 0x1688).
void fn_8007D3F8(f32) {
    u32 cursor = 1;
    if (GSrender::sInstance->getHomeMenuActive() || GSrender::sInstance->_unkCondition1()) {
        return;
    }
    u32 type;
    WPADProbe(0, &type);
    switch (lbl_8063ECB6) {
        case 1:
            fn_800598F8(0, 0);
            lbl_8063ECC8 = static_cast<s32>(0.5f + 30.0f * lbl_8063D988);
            fn_80253DF0(lbl_8040CE78[0], 8, 1);
            fn_80253DB0(lbl_8040CE78[0], 10, 0);
            lbl_8063ECB8 = 0;
            fn_80253DF0(lbl_8040CE78[6], 8, 1);
            fn_80253DB0(lbl_8040CE78[6], 0, 0);
            fn_80253DF0(lbl_8040CE78[5], 8, 1);
            fn_80253DB0(lbl_8040CE78[5], 6, 0);
            lbl_8063ECB6 = 2;
            lbl_8063D4F0 = 3;
            break;
        case 2:
            fn_80054158();
            if (fn_80253DD0(lbl_8040CE78[0]) == 3) {
                lbl_8063ECB6 = 3;
                fn_800598F8(0, 0);
                fn_800599C8(2, 0, 3, 0, 30, 0);
                fn_800599C8(3, 0, 0, 2, 30, 0);
                fn_800599C8(30, 2, 0, 0, 0, 0);
            }
            break;
        case 3:
            lbl_8063ECBC = fn_80059A6C(0x29, lbl_8063D4F0, 0, 1);
            lbl_8063ECC0 = lbl_8063ECBC & 0xFFFF;
            if (lbl_8063ECBC & 0x80000000) {
                lbl_8063ECB6 = 4;
                switch (lbl_8063ECC0) {
                    case 1: break;
                    case 2:
                        fn_80253DB0(lbl_8040CE78[0], 5, 0);
                        fn_80253DB0(lbl_8040CE78[5], 6, 0);
                        lbl_8063D4F0 = 2;
                        fn_8005A4CC(1);
                        break;
                    case 3:
                        fn_80253DB0(lbl_8040CE78[0], 6, 0);
                        fn_80253DB0(lbl_8040CE78[5], 6, 0);
                        lbl_8063D4F0 = 3;
                        fn_8005A4CC(1);
                        break;
                    case 4:  break;
                    case 30:
                    case 0xFFFF:
                        fn_80253DB0(lbl_8040CE78[0], 8, 0);
                        fn_80253DB0(lbl_8040CE78[5], 1, 0);
                        lbl_8063D4F0 = 30;
                        fn_8005A4CC(2);
                        break;
                }
            } else {
                switch (lbl_8063ECC0) {
                    case 1: break;
                    case 2:
                        fn_80253DB0(lbl_8040CE78[0], 1, 0);
                        fn_80253DB0(lbl_8040CE78[5], 6, 0);
                        lbl_8063D4F0 = 2;
                        break;
                    case 3:
                        fn_80253DB0(lbl_8040CE78[0], 2, 0);
                        fn_80253DB0(lbl_8040CE78[5], 6, 0);
                        lbl_8063D4F0 = 3;
                        break;
                    case 4: break;
                    case 30:
                        fn_80253DB0(lbl_8040CE78[0], 8, 0);
                        fn_80253DB0(lbl_8040CE78[5], 0, 0);
                        lbl_8063D4F0 = 30;
                        break;
                }
            }
            break;
        case 4:
            lbl_8063ECC8--;
            if (fn_80253DD0(lbl_8040CE78[5]) == 3 && lbl_8063ECC8 == 0) {
                lbl_8063ECB6 = 5;
                fn_80253DB0(lbl_8040CE78[0], 9, 0);
                lbl_8063ECC8 = static_cast<s32>(0.5f + 30.0f * lbl_8063D988);
            }
            break;
        case 5:
            if (fn_80253DD0(lbl_8040CE78[0]) == 3) {
                fn_80253DF0(lbl_8040CE78[0], 8, 0);
                switch (lbl_8063ECC0) {
                    case 1: break;
                    case 2:
                        lbl_8063ECB6 = 11;
                        if (lbl_8047A968._5) {
                            lbl_8063D4F1 = 1;
                        } else {
                            lbl_8063D4F1 = 2;
                        }
                        break;
                    case 3:
                        lbl_8063ECB6 = 21;
                        if (lbl_8047A968._C == 0) {
                            lbl_8063D4F1 = 0;
                        } else if (lbl_8047A968._C == 1) {
                            lbl_8063D4F1 = 1;
                        } else if (lbl_8047A968._C == 2) {
                            lbl_8063D4F1 = 2;
                        }
                        break;
                    case 4:  break;
                    case 30:
                    case 0xFFFF:
                        if (fn_8007F81C() && fn_8015E610()) {
                            lbl_8063ECB6 = 26;
                            fn_80253DB0(lbl_8040CE78[5], 4, 0);
                        } else {
                            lbl_8047A968._0 = 1;
                            lbl_8063ECB6 = 31;
                            fn_800541AC();
                        }
                        break;
                }
            }
            break;
        case 11:
            fn_800598F8(0, 0);
            fn_80253DF0(lbl_8040CE78[2], 8, 1);
            fn_80253DB0(lbl_8040CE78[2], 6, 0);
            lbl_8063ECB8 = 3;
            fn_80253DF0(lbl_8040CE78[6], 8, 1);
            fn_80253DB0(lbl_8040CE78[6], 0, 0);
            lbl_8063ECB6 = 12;
            break;
        case 12:
            if (fn_80253DD0(lbl_8040CE78[2]) == 3) {
                lbl_8063ECB6 = 13;
                fn_800598F8(0, 0);
                fn_800599C8(1, 0, 0, 2, 0, 0);
                fn_800599C8(2, 0, 1, 0, 30, 0);
                fn_800599C8(30, 2, 0, 0, 0, 0);
            }
            break;
        case 13:
            lbl_8063ECBC = fn_80059A6C(0x29, static_cast<u8>(lbl_8047A968._5 ? 1 : 2), 0, 1);
            lbl_8063ECC0 = lbl_8063ECBC & 0xFFFF;
            if (lbl_8063ECBC & 0x80000000) {
                lbl_8063ECB6 = 14;
                switch (lbl_8063ECC0) {
                    case 1:
                        fn_80253DB0(lbl_8040CE78[2], 2, 0);
                        fn_80253DB0(lbl_8040CE78[5], 6, 0);
                        lbl_8047A968._5 = 1;
                        fn_8000B170(static_cast<s16>(fn_80024960(0x5F)), 0, 1.0f);
                        break;
                    case 2:
                        fn_80253DB0(lbl_8040CE78[2], 3, 0);
                        fn_80253DB0(lbl_8040CE78[5], 6, 0);
                        lbl_8047A968._5 = 0;
                        fn_8005A4CC(1);
                        break;
                    case 30:
                    case 0xFFFF:
                        fn_80253DB0(lbl_8040CE78[2], 4, 0);
                        fn_80253DB0(lbl_8040CE78[5], 1, 0);
                        lbl_8063D4F1 = 30;
                        fn_8005A4CC(2);
                        break;
                }
            } else {
                switch (lbl_8063ECC0) {
                    case 1:
                        fn_80253DB0(lbl_8040CE78[2], 0, 0);
                        fn_80253DB0(lbl_8040CE78[5], 6, 0);
                        lbl_8063D4F1 = 1;
                        break;
                    case 2:
                        fn_80253DB0(lbl_8040CE78[2], 1, 0);
                        fn_80253DB0(lbl_8040CE78[5], 6, 0);
                        lbl_8063D4F1 = 2;
                        break;
                    case 30:
                        fn_80253DB0(lbl_8040CE78[2], 4, 0);
                        fn_80253DB0(lbl_8040CE78[5], 0, 0);
                        lbl_8063D4F1 = 30;
                        break;
                }
            }
            break;
        case 14:
            if (--lbl_8063ECC8 == 0 && fn_80253DD0(lbl_8040CE78[5]) == 3) {
                lbl_8063ECB6 = 15;
                fn_80253DB0(lbl_8040CE78[2], 5, 0);
                lbl_8063ECC8 = static_cast<s32>(0.5f + 30.0f * lbl_8063D988);
            }
            break;
        case 15:
            if (fn_80253DD0(lbl_8040CE78[2]) == 3) {
                fn_80253DF0(lbl_8040CE78[2], 8, 0);
                Unk8015F690 *settings = fn_8015F690();
                settings->_45 = lbl_8047A968._5;
                lbl_8063ECB6 = 1;
                lbl_8063D4F0 = 3;
            }
            break;
        case 17:
            if (fn_80253DD0(lbl_8040CE78[3]) == 3) {
                lbl_8063ECB6 = 18;
                fn_800598F8(0, 0);
                fn_800599C8(1, 0, 0, 2, 4, 0);
                fn_800599C8(2, 0, 1, 3, 5, 0);
                fn_800599C8(3, 0, 2, 0, 30, 0);
                fn_800599C8(4, 1, 0, 5, 0, 0);
                fn_800599C8(5, 2, 4, 30, 30, 0);
                fn_800599C8(30, 3, 5, 0, 0, 0);
            }
            break;
        case 18:
            if (lbl_8047A968._8 == 0) {
                cursor = 1;
            } else if (lbl_8047A968._8 == 1) {
                cursor = 2;
            } else if (lbl_8047A968._8 == 2) {
                cursor = 3;
            } else if (lbl_8047A968._8 == 3) {
                cursor = 4;
            } else if (lbl_8047A968._8 == 4) {
                cursor = 5;
            }
            lbl_8063ECBC = fn_80059A6C(0x29, cursor, 0, 1);
            lbl_8063ECC0 = lbl_8063ECBC & 0xFFFF;
            if (lbl_8063ECBC & 0x80000000) {
                lbl_8063ECB6 = 19;
                switch (lbl_8063ECC0) {
                    case 1:
                        fn_80253DB0(lbl_8040CE78[3], 5, 0);
                        fn_80253DB0(lbl_8040CE78[5], 6, 0);
                        lbl_8047A968._8 = 0;
                        fn_8005A4CC(1);
                        break;
                    case 2:
                        fn_80253DB0(lbl_8040CE78[3], 6, 0);
                        fn_80253DB0(lbl_8040CE78[5], 6, 0);
                        lbl_8047A968._8 = 1;
                        fn_8005A4CC(1);
                        break;
                    case 3:
                        fn_80253DB0(lbl_8040CE78[3], 7, 0);
                        fn_80253DB0(lbl_8040CE78[5], 6, 0);
                        lbl_8047A968._8 = 2;
                        fn_8005A4CC(1);
                        break;
                    case 4:
                        fn_80253DB0(lbl_8040CE78[3], 8, 0);
                        fn_80253DB0(lbl_8040CE78[5], 6, 0);
                        lbl_8047A968._8 = 3;
                        fn_8005A4CC(1);
                        break;
                    case 5:
                        fn_80253DB0(lbl_8040CE78[3], 9, 0);
                        fn_80253DB0(lbl_8040CE78[5], 6, 0);
                        lbl_8047A968._8 = 4;
                        fn_8005A4CC(1);
                        break;
                    case 30:
                    case 0xFFFF:
                        fn_80253DB0(lbl_8040CE78[3], 10, 0);
                        fn_80253DB0(lbl_8040CE78[5], 1, 0);
                        lbl_8063D4F1 = 30;
                        fn_8005A4CC(2);
                        break;
                }
            } else {
                switch (lbl_8063ECC0) {
                    case 1:
                        fn_80253DB0(lbl_8040CE78[3], 0, 0);
                        fn_80253DB0(lbl_8040CE78[5], 6, 0);
                        lbl_8063D4F1 = 1;
                        break;
                    case 2:
                        fn_80253DB0(lbl_8040CE78[3], 1, 0);
                        fn_80253DB0(lbl_8040CE78[5], 6, 0);
                        lbl_8063D4F1 = 2;
                        break;
                    case 3:
                        fn_80253DB0(lbl_8040CE78[3], 2, 0);
                        fn_80253DB0(lbl_8040CE78[5], 6, 0);
                        lbl_8063D4F1 = 3;
                        break;
                    case 4:
                        fn_80253DB0(lbl_8040CE78[3], 3, 0);
                        fn_80253DB0(lbl_8040CE78[5], 6, 0);
                        lbl_8063D4F1 = 4;
                        break;
                    case 5:
                        fn_80253DB0(lbl_8040CE78[3], 4, 0);
                        fn_80253DB0(lbl_8040CE78[5], 6, 0);
                        lbl_8063D4F1 = 5;
                        break;
                    case 30:
                        fn_80253DB0(lbl_8040CE78[3], 10, 0);
                        fn_80253DB0(lbl_8040CE78[5], 0, 0);
                        lbl_8063D4F1 = 30;
                        break;
                }
            }
            break;
        case 19:
            if (--lbl_8063ECC8 == 0 && fn_80253DD0(lbl_8040CE78[5]) == 3) {
                lbl_8063ECB6 = 20;
                fn_80253DB0(lbl_8040CE78[3], 11, 0);
                lbl_8063ECC8 = static_cast<s32>(0.5f + 30.0f * lbl_8063D988);
            }
            break;
        case 20:
            if (fn_80253DD0(lbl_8040CE78[3]) == 3) {
                fn_80253DF0(lbl_8040CE78[3], 8, 0);
                Unk8015F690 *settings = fn_8015F690();
                settings->_48 = lbl_8047A968._8;
                lbl_8063ECB6 = 1;
                lbl_8063D4F0 = 3;
            }
            break;
        case 21:
            fn_800598F8(0, 0);
            fn_80253DF0(lbl_8040CE78[4], 8, 1);
            fn_80253DB0(lbl_8040CE78[4], 8, 0);
            lbl_8063ECB8 = 5;
            fn_80253DF0(lbl_8040CE78[6], 8, 1);
            fn_80253DB0(lbl_8040CE78[6], 0, 0);
            lbl_8063ECB6 = 22;
            break;
        case 22:
            if (fn_80253DD0(lbl_8040CE78[4]) == 3) {
                lbl_8063ECB6 = 23;
                fn_800598F8(0, 0);
                if (fn_8007CFB0(type)) {
                    fn_800599C8(1, 0, 0, 2, 0, 0);
                    fn_800599C8(2, 0, 1, 3, 0, 0);
                    fn_800599C8(3, 0, 2, 0, 30, 0);
                    fn_800599C8(30, 3, 0, 0, 0, 0);
                }
            }
            break;
        case 23:
            if (fn_8007CFB0(type)) {
                if (lbl_8047A968._C == 0) {
                    cursor = 1;
                } else if (lbl_8047A968._C == 1) {
                    cursor = 2;
                } else if (lbl_8047A968._C == 2) {
                    cursor = 3;
                }
            }
            lbl_8063ECBC = fn_80059A6C(0x29, cursor, 0, 1);
            lbl_8063ECC0 = lbl_8063ECBC & 0xFFFF;
            if (lbl_8063ECBC & 0x80000000) {
                lbl_8063ECB6 = 24;
                switch (lbl_8063ECC0) {
                    case 1:
                        fn_80253DB0(lbl_8040CE78[4], 3, 0);
                        fn_80253DB0(lbl_8040CE78[5], 6, 0);
                        lbl_8047A968._C = 0;
                        fn_8005A4CC(1);
                        break;
                    case 2:
                        fn_80253DB0(lbl_8040CE78[4], 4, 0);
                        fn_80253DB0(lbl_8040CE78[5], 6, 0);
                        lbl_8047A968._C = 1;
                        fn_8005A4CC(1);
                        break;
                    case 3:
                        fn_80253DB0(lbl_8040CE78[4], 5, 0);
                        fn_80253DB0(lbl_8040CE78[5], 6, 0);
                        lbl_8047A968._C = 2;
                        fn_8005A4CC(1);
                        break;
                    case 30:
                    case 0xFFFF:
                        fn_80253DB0(lbl_8040CE78[4], 6, 0);
                        fn_80253DB0(lbl_8040CE78[5], 1, 0);
                        lbl_8063D4F1 = 30;
                        fn_8005A4CC(2);
                        break;
                }
                if (lbl_8063ECC0 >= 1 && lbl_8063ECC0 <= 3) {
                    if (lbl_8047A968._C == 2) {
                        GSinputManager::sInstance->disableAllChannels();
                    } else {
                        GSinputManager::sInstance->enableAllChannels();
                    }
                }
            } else {
                switch (lbl_8063ECC0) {
                    case 1:
                        fn_80253DB0(lbl_8040CE78[4], 0, 0);
                        fn_80253DB0(lbl_8040CE78[5], 6, 0);
                        lbl_8063D4F1 = 0;
                        break;
                    case 2:
                        fn_80253DB0(lbl_8040CE78[4], 1, 0);
                        fn_80253DB0(lbl_8040CE78[5], 6, 0);
                        lbl_8063D4F1 = 1;
                        break;
                    case 3:
                        fn_80253DB0(lbl_8040CE78[4], 2, 0);
                        fn_80253DB0(lbl_8040CE78[5], 6, 0);
                        lbl_8063D4F1 = 2;
                        break;
                    case 30:
                        fn_80253DB0(lbl_8040CE78[4], 6, 0);
                        fn_80253DB0(lbl_8040CE78[5], 0, 0);
                        lbl_8063D4F1 = 30;
                        break;
                }
            }
            break;
        case 24:
            if (--lbl_8063ECC8 == 0 && fn_80253DD0(lbl_8040CE78[5]) == 3) {
                lbl_8063ECB6 = 25;
                fn_80253DB0(lbl_8040CE78[4], 7, 0);
                lbl_8063ECC8 = static_cast<s32>(0.5f + 30.0f * lbl_8063D988);
            }
            break;
        case 25:
            if (fn_80253DD0(lbl_8040CE78[4]) == 3) {
                fn_80253DF0(lbl_8040CE78[4], 8, 0);
                Unk8015F690 *settings = fn_8015F690();
                settings->_4c = lbl_8047A968._C;
                lbl_8063ECB6 = 1;
                lbl_8063D4F0 = 3;
            }
            break;
        case 26:
            fn_800598F8(0, 0);
            fn_80054158();
            fn_80253DF0(lbl_8040CE78[7], 8, 1);
            fn_80253DB0(lbl_8040CE78[7], 6, 0);
            lbl_8063ECB8 = 9;
            fn_80253DF0(lbl_8040CE78[6], 8, 1);
            fn_80253DB0(lbl_8040CE78[6], 1, 0);
            lbl_8063ECB6 = 27;
            break;
        case 27:
            if (fn_80253DD0(lbl_8040CE78[7]) == 3) {
                lbl_8063ECB6 = 28;
                fn_800598F8(0, 0);
                fn_800599C8(1, 0, 0, 2, 0, 0);
                fn_800599C8(2, 0, 1, 0, 0, 0);
            }
            break;
        case 28:
            lbl_8063ECBC = fn_80059A6C(0x20, 1, 0, 1);
            lbl_8063ECC0 = lbl_8063ECBC & 0xFFFF;
            if (lbl_8063ECBC & 0x80000000) {
                lbl_8063ECB6 = 29;
                Unk8015F690 *settings = fn_8015F690();
                switch (lbl_8063ECC0) {
                    case 1:
                        fn_80253DB0(lbl_8040CE78[7], 2, 0);
                        fn_800097F0();
                        memcpy(&settings->_40, &lbl_8047A968, sizeof(lbl_8047A968));
                        break;
                    case 2:      fn_80253DB0(lbl_8040CE78[7], 3, 0); break;
                    case 0xFFFF: lbl_8063ECB6 = 28; break;
                }
            } else {
                switch (lbl_8063ECC0) {
                    case 1: fn_80253DB0(lbl_8040CE78[7], 0, 0); break;
                    case 2: fn_80253DB0(lbl_8040CE78[7], 1, 0); break;
                }
            }
            break;
        case 29:
            if (--lbl_8063ECC8 == 0 && fn_80253DD0(lbl_8040CE78[7]) == 3) {
                if (lbl_8063ECC0 == 1 && fn_8015E610()) {
                    fn_8015E634(5, 1);
                }
                lbl_8063ECB6 = 30;
                fn_80253DB0(lbl_8040CE78[7], 5, 0);
                lbl_8063ECC8 = static_cast<s32>(0.5f + 30.0f * lbl_8063D988);
            }
            break;
        case 30:
            if (fn_80253DD0(lbl_8040CE78[7]) == 3) {
                fn_80253DF0(lbl_8040CE78[7], 8, 0);
                if (lbl_8063ECC0 == 1) {
                    if (fn_8015E784()) {
                        lbl_8047A968._0 = 1;
                        lbl_8063ECB6 = 31;
                        fn_80253DB0(lbl_8040CE78[6], 2, 0);
                        fn_800097D8();
                    }
                } else {
                    lbl_8063ECB6 = 1;
                    fn_80253DB0(lbl_8040CE78[6], 2, 0);
                    lbl_8063D4F0 = 3;
                    fn_800097D8();
                }
            }
            break;
        case 31: break;
    }
}

// TODO Name: second callback of lbl_8063ECC4, sets the help message of the selected item
void fn_8007EA80() {
    switch (lbl_8063ECB6) {
        case 3:
        case 8:
        case 13:
        case 18:
        case 23:
        case 28:
            if (lbl_8047A968._C != 2) {
                fn_8005A44C();
            }
            break;
    }
    switch (lbl_8063ECB6) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            if (lbl_8063D4F0 == 2) {
                fn_8015C4F4(0, 0x46B8);
            } else if (lbl_8063D4F0 == 3) {
                fn_8015C4F4(0, 0x46B9);
            } else if (lbl_8063D4F0 == 4) {
                fn_8015C4F4(0, 0x46BA);
            } else if (lbl_8063D4F0 == 30) {
                fn_8015C4F4(0, 0x2E58);
            } else {
                fn_8015C4F4(0, 0);
            }
            break;
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            if (lbl_8063D4F1 == 1) {
                fn_8015C4F4(0, 0x2E6D);
            } else if (lbl_8063D4F1 == 2) {
                fn_8015C4F4(0, 0x2E6E);
            } else if (lbl_8063D4F1 == 30) {
                fn_8015C4F4(0, 0x2E39);
            } else {
                fn_8015C4F4(0, 0);
            }
            break;
        case 16:
        case 17:
        case 18:
        case 19:
        case 20:
            if (lbl_8063D4F1 == 1) {
                fn_8015C4F4(0, 0x2E7C);
            } else if (lbl_8063D4F1 == 2) {
                fn_8015C4F4(0, 0x2E7D);
            } else if (lbl_8063D4F1 == 3) {
                fn_8015C4F4(0, 0x2E7F);
            } else if (lbl_8063D4F1 == 4) {
                fn_8015C4F4(0, 0x2E7E);
            } else if (lbl_8063D4F1 == 5) {
                fn_8015C4F4(0, 0x2E80);
            } else if (lbl_8063D4F1 == 30) {
                fn_8015C4F4(0, 0x2E39);
            } else {
                fn_8015C4F4(0, 0);
            }
            break;
        case 21:
        case 22:
        case 23:
        case 24:
        case 25:
            if (lbl_8063D4F1 == 0) {
                fn_8015C4F4(0, 0x2E73);
            } else if (lbl_8063D4F1 == 1) {
                fn_8015C4F4(0, 0x2E74);
            } else if (lbl_8063D4F1 == 2) {
                fn_8015C4F4(0, 0x2E75);
            } else if (lbl_8063D4F1 == 30) {
                fn_8015C4F4(0, 0x2E39);
            } else {
                fn_8015C4F4(0, 0);
            }
            break;
    }
}

// TODO Name: first callback of lbl_8040CE78[6]
void fn_8007ED00(s16 handle) {
    fn_80253E10(handle, 4, 0.0f);
    fn_80253E10(handle, 6, 1.0f);
}

// TODO Name: second callback of lbl_8040CE78[6], the title
void fn_8007ED44(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 1:
            element->_2 = 0xEF;
            element->_3 = 0xEF;
            element->_4 = 0xEF;
            element->_5 = 0xFF;
            switch (lbl_8063ECB8) {
                case 0: fn_80253EB4(handle, element, 2, 0x2E59); break;
                case 3: fn_80253EB4(handle, element, 2, 0x2E6A); break;
                case 4: fn_80253EB4(handle, element, 2, 0x2E76); break;
                case 5: fn_80253EB4(handle, element, 2, 0x2E6F); break;
            }
            break;
    }
}

// TODO Name: second callback of lbl_8040CE78[0], the settings and their values
void fn_8007EE34(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 5:
        case 6:
        case 7: fn_80253EB4(handle, element, 1, 0); break;
        case 9: fn_80253EB4(handle, element, 2, 0x2E5C); break;
        case 10:
            if (lbl_8047A968._5) {
                fn_80253EB4(handle, element, 2, 0x2E3D);
            } else {
                fn_80253EB4(handle, element, 2, 0x2E3E);
            }
            break;
        case 14: fn_80253EB4(handle, element, 1, 0); break;
        case 12: fn_80253EB4(handle, element, 2, 0x2E5D); break;
        case 13:
            u32 type;
            WPADProbe(0, &type);
            if (lbl_8047A968._C == 0) {
                fn_80253EB4(handle, element, 2, 0x2E3F);
            } else if (lbl_8047A968._C == 1) {
                fn_80253EB4(handle, element, 2, 0x2E40);
            } else if (lbl_8047A968._C == 2) {
                fn_80253EB4(handle, element, 2, 0x2E41);
            }
            break;
        case 16: break;
    }
}

// TODO Name: second callback of lbl_8040CE78[2]
void fn_8007EFB4(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 3: fn_80253EB4(handle, element, 2, 0x2E6B); break;
        case 4:
            if (lbl_8047A968._5) {
                fn_80253EB4(handle, element, 2, 0x2E3A);
            }
            break;
        case 5: break;
        case 6: fn_80253EB4(handle, element, 2, 0x2E6C); break;
        case 7:
            if (!lbl_8047A968._5) {
                fn_80253EB4(handle, element, 2, 0x2E3A);
            }
            break;
    }
}

// TODO Name: second callback of lbl_8040CE78[3]
void fn_8007F0A8(s16, Unk8025402C *) {}

// TODO Name: second callback of lbl_8040CE78[4]
void fn_8007F0AC(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 4: fn_80253EB4(handle, element, 2, 0x2E70); break;
        case 5:
            if (lbl_8047A968._C == 0) {
                fn_80253EB4(handle, element, 2, 0x2E3A);
            }
            break;
        case 7: fn_80253EB4(handle, element, 2, 0x2E71); break;
        case 8:
            if (lbl_8047A968._C == 1) {
                fn_80253EB4(handle, element, 2, 0x2E3A);
            }
            break;
        case 10: fn_80253EB4(handle, element, 2, 0x2E72); break;
        case 11:
            if (lbl_8047A968._C == 2) {
                fn_80253EB4(handle, element, 2, 0x2E3A);
            }
            break;
    }
}

// TODO Name: second callback of lbl_8040CE78[7], the question to save the settings
void fn_8007F1DC(s16 handle, Unk8025402C *element) {
    s32 id;
    void *value;
    Unk80250F18_88 *text;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 7:
            fn_80253E8C(handle, element, 5, &value);
            text = static_cast<Unk80250F18_88 *>(value);
            text->_0 = lbl_8047A988;
            fn_802503D8(0x2A95, lbl_8047A988);
            text->_4.r = 0xFF;
            text->_4.g = 0xFF;
            text->_4.b = 0xFF;
            text->_4.a = element->_5;
            text->_9 = 0x84;
            fn_80253EB4(handle, element, 2, 0xFFFFFFFE);
            break;
        case 9:
            fn_80253E8C(handle, element, 5, &value);
            text = static_cast<Unk80250F18_88 *>(value);
            text->_0 = lbl_8047A99C;
            fn_802503D8(0x2A96, lbl_8047A99C);
            text->_4.r = 0xFF;
            text->_4.g = 0xFF;
            text->_4.b = 0xFF;
            text->_4.a = element->_5;
            text->_9 = 0x84;
            fn_80253EB4(handle, element, 2, 0xFFFFFFFE);
            break;
        case 4: fn_80253EB4(handle, element, 2, 0x2E81); break;
    }
}

// TODO Name: third callback of lbl_8040CE78[0], the positions of the settings
void fn_8007F328(s16 handle, Unk802540F8 *element) {
    s32 id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 0: break;
        case 2:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(2, &quad);
            break;
        case 3:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(3, &quad);
            break;
        case 4: break;
    }
}

// TODO Name: third callback of lbl_8040CE78[2]
void fn_8007F3D8(s16 handle, Unk802540F8 *element) {
    s32 id;
    Unk80058FD4 quad;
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
    }
}

// TODO Name: third callback of lbl_8040CE78[3]
void fn_8007F478(s16 handle, Unk802540F8 *element) {
    s32 id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 5:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(1, &quad);
            break;
        case 8:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(2, &quad);
            break;
        case 11:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(3, &quad);
            break;
        case 14:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(4, &quad);
            break;
        case 17:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(5, &quad);
            break;
    }
}

// TODO Name: third callback of lbl_8040CE78[4]
void fn_8007F590(s16 handle, Unk802540F8 *element) {
    s32 id;
    Unk80058FD4 quad;
    u32 type;
    WPADProbe(0, &type);
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 3:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(1, &quad);
            break;
        case 6:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(2, &quad);
            break;
        case 9:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(3, &quad);
            break;
    }
}

// TODO Name: third callback of lbl_8040CE78[7]
void fn_8007F674(s16 handle, Unk802540F8 *element) {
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

// TODO Name: third callback of lbl_8040CE78[5], the button that leaves the screen
void fn_8007F714(s16 handle, Unk802540F8 *element) {
    s32 id;
    Unk80058FD4 quad;
    Unk8005AF78 texCoords;
    // Never read.
    f32 values[8];
    values[0] = values[1] = values[2] = values[3] = values[4] = values[5] = values[6] = values[7] = 0.0f;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 0:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(30, &quad);
            break;
        case 1: break;
        case 2:
            texCoords._0[3][0] = texCoords._0[1][1] = texCoords._0[0][0] = texCoords._0[0][1] = 0.0f;
            texCoords._0[2][0] = texCoords._0[3][1] = texCoords._0[1][0] = texCoords._0[2][1] = 1.0f;
            fn_80253F04(handle, element, 2, fn_8005A9F8(26));
            fn_80253F04(handle, element, 1, &texCoords);
            break;
    }
}

// TODO Name: whether the settings differ from the saved ones
BOOL fn_8007F81C() {
    if (lbl_8047A968._5 != lbl_8047A978._5) {
        return TRUE;
    }
    if (lbl_8047A968._8 != lbl_8047A978._8) {
        return TRUE;
    }
    return lbl_8047A968._C != lbl_8047A978._C;
}
