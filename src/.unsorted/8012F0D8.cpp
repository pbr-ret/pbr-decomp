#include ".unsorted/8012F0D8.hpp"

#include ".unsorted/8000ADC0.hpp"
#include ".unsorted/800559D4.hpp"
#include ".unsorted/800598F8.hpp"
#include ".unsorted/8009F6C4.hpp"
#include ".unsorted/800E4234.hpp"
#include ".unsorted/8011C974.hpp"
#include ".unsorted/8011E1FC.hpp"
#include ".unsorted/80158E50.hpp"
#include ".unsorted/8015D390.hpp"
#include ".unsorted/80162784.hpp"
#include ".unsorted/80249D38.hpp"
#include ".unsorted/80250F18.hpp"
#include "gs/GScache.hpp"
#include "gs/GSfsys.hpp"

#include "common.hpp"

static u8 fn_801317CC();
static void fn_801313B8(s16 handle, Unk8025402C *element);
static void fn_801313BC(s16 handle, Unk802540F8 *element);

/* 0x8063D560 */ static Unk8011E1FC *lbl_8063D560 = &lbl_80481060;
// Whether enough teams follow the rules (see fn_801317CC).
/* 0x8063D564 */ u8 lbl_8063D564 = 1;

// TODO Name: starts the part of the scene that chooses the colosseum and the rules.
// fn_801043E0 passes 2, fn_80105298 passes 0, fn_80140068 passes 1 or 3.
void fn_8012F0D8(u32 arg0) {
    lbl_8063D560->_128 = 0x1E;
    lbl_8063D560->_124 = fn_80253F6C(NULL, NULL, -1);
    lbl_8063D560->_148 = fn_8015F6E0();
    lbl_8063D560->_14c = fn_8011C974();
    if (arg0 == 0) {
        fn_80162940(0x265, 0, TRUE);
        fn_80162940(0x266, 0, TRUE);
        fn_80162940(0x267, 0, TRUE);
        fn_800E6478();
    } else if (arg0 == 2) {
        switch (fn_80162A90(0x267)) {
            case 0:
                fn_80162940(0x265, 0, TRUE);
                fn_80162940(0x266, 0, TRUE);
                fn_80162940(0x267, 0, TRUE);
                fn_800E6478();
                lbl_8063D560->_128 = 0x24;
                break;
            case 3: {
                fn_800E64E0();
                Unk80058FD4 quad;
                quad._00[0] = quad._00[3] = 89.0f;
                quad._00[1] = quad._00[2] = 250.0f;
                quad._10[0] = quad._10[1] = 142.0f;
                quad._10[2] = quad._10[3] = 243.0f;
                fn_8011C99C(1, fn_800E5AD0(fn_800E64BC(0)));
                fn_800E69A4(0, 0, 1, 0);
                fn_800E71B0(0, quad);
                quad._00[0] = quad._00[3] = 391.0f;
                quad._00[1] = quad._00[2] = 552.0f;
                fn_8011C99C(2, fn_800E5AD0(fn_800E64BC(1)));
                fn_800E69A4(1, 0, 1, 0);
                fn_800E71B0(1, quad);
                lbl_8063D560->_128 = 0x38;
                lbl_8063D560->_12c = 0x17;
                break;
            }
            case 1:
            case 2: lbl_8063D560->_128 = 0x3E; return;
        }
    }
    if (arg0 == 3) {
        lbl_8063D560->_128 = 0x24;
    }
    GSfsys::loadFsys(0x3FA);
    lbl_8063D560->_000[0] = fn_80055D98(0xE, 0x19A51A00);
    lbl_8063D560->_000[22] = fn_80055D98(0x3FA, 0x27711A00);
    lbl_8063D560->_0c0[0] = fn_80253C38(lbl_8063D560->_000[0], NULL, fn_801266B4, fn_801266E0, -1, 0, TRUE, 0);
    lbl_8063D560->_0c0[22] = fn_80253C38(lbl_8063D560->_000[22], NULL, fn_801313B8, fn_801313BC, -1, 0, TRUE, 0);
    if (lbl_8063D560->_128 != 0x3E) {
        GSfsys::loadFsys(0x3F8);
        lbl_8063D560->_000[1] = fn_80055D98(0xE, 0x44E1A00);
        lbl_8063D560->_000[11] = fn_80055D98(0x3F8, 0x236A1A00);
        lbl_8063D560->_000[12] = fn_80055D98(0xE, 0x44F1A00);
        lbl_8063D560->_000[13] = fn_80055D98(0x3F8, 0x23771A00);
        lbl_8063D560->_000[15] = fn_80055D98(0x3F8, 0x239A1A00);
        lbl_8063D560->_0c0[1] = fn_80253C38(lbl_8063D560->_000[1], NULL, fn_80126934, fn_801269A0, -1, 0, TRUE, 0);
        lbl_8063D560->_0c0[11] = fn_80253C38(lbl_8063D560->_000[11], NULL, fn_80129600, fn_80129800, -1, 0, TRUE, 0);
        lbl_8063D560->_0c0[12] = fn_80253C38(lbl_8063D560->_000[12], NULL, fn_80129B50, fn_80129C18, -1, 0, TRUE, 0);
        lbl_8063D560->_0c0[13] =
            fn_80253C38(lbl_8063D560->_000[13], fn_80129CB8, fn_80129CC8, fn_80129E30, -1, 0, TRUE, 0);
        lbl_8063D560->_0c0[15] = fn_80253C38(lbl_8063D560->_000[15], NULL, fn_8012A414, fn_8012A418, -1, 0, TRUE, 0);
        GSfsys::fn_80249890(0x3F8);
        GScache::freeFsysCacheEntries(0x3F8);
    }
    GSfsys::fn_80249890(0x3FA);
    GScache::freeFsysCacheEntries(0x3FA);
    if (fn_80162A90(0x267) == 3) {
        fn_8012D4E4(22, TRUE);
        fn_8012D4E4(0, TRUE);
        fn_8012D4CC(0, 2);
        fn_8012D4CC(22, 2);
    }
    fn_80131134();
    if (fn_80162A90(0x260) == 0) {
        lbl_8063D560->_18e = 1;
    }
    fn_80056230();
    lbl_8063D560->_159 = 0;
    lbl_8063D560->_974_14 = 0;
    lbl_8063D560->_974_11 = 0;
    lbl_8063D560->_974_9 = 0;
}

// TODO Name: runs one step of the menus each frame. Returns 1 when they are done, 0xFFFF to go back, or 0.
u16 fn_8012F684(int arg0) {
    switch (lbl_8063D560->_128) {
        case 0x1E:
            fn_8012D4E4(11, TRUE);
            fn_8012D4CC(11, 14);
            fn_8012D4E4(1, TRUE);
            fn_8012D4CC(1, 4);
            fn_8012D4E4(12, TRUE);
            fn_8012D4CC(12, 6);
            lbl_8063D560->_128 = 0x1F;
            lbl_8063D560->_160 = lbl_8063D560->_18e;
            lbl_8063D560->_16a = 1;
            break;
        case 0x1F:
            if (fn_80253DD0(lbl_8063D560->_0c0[11]) == 3) {
                lbl_8063D560->_128 = 0x20;
                lbl_8063D560->_974_16 = 0;
                fn_800598F8(0, 0);
                fn_800599C8(1, 80, 0, 7, 2, 0);
                fn_800599C8(2, 1, 0, 7, 3, 0);
                fn_800599C8(3, 2, 0, 8, 4, 0);
                fn_800599C8(4, 3, 0, 8, 5, 0);
                fn_800599C8(5, 4, 0, 8, 6, 0);
                fn_800599C8(6, 5, 0, 99, 90, 0);
                fn_800599C8(7, 0, 2, 0, 8, 0);
                fn_800599C8(8, 7, 4, 0, 99, 0);
                fn_800599C8(99, 8, 6, 0, 0, 0);
                fn_800599C8(80, 0, 0, 0, 0, 0);
                fn_800599C8(90, 0, 0, 0, 0, 0);
            }
            break;
        case 0x20: {
            u32 result = fn_80059A6C(0x3F, (u8)lbl_8063D560->_160, 0, 1);
            if (result != 0) {
                lbl_8063D560->_160 = result & 0xFFFF;
                if (result & 0x80000000) {
                    int sound = 0;
                    switch (lbl_8063D560->_160) {
                        case 1:
                            if (lbl_8063D560->_168 >= 1) {
                                fn_8012D4CC(11, 6);
                                fn_8012D4CC(1, 2);
                                fn_8012D4CC(12, 4);
                                sound = 1;
                                lbl_8063D560->_128 = 0x21;
                                lbl_8063D560->_16a = 1;
                            }
                            break;
                        case 2:
                            if (lbl_8063D560->_168 >= 2) {
                                fn_8012D4CC(11, 7);
                                fn_8012D4CC(1, 2);
                                fn_8012D4CC(12, 4);
                                sound = 1;
                                lbl_8063D560->_128 = 0x21;
                                lbl_8063D560->_16a = 2;
                            }
                            break;
                        case 3:
                            if (lbl_8063D560->_168 >= 3) {
                                fn_8012D4CC(11, 8);
                                fn_8012D4CC(1, 2);
                                fn_8012D4CC(12, 4);
                                sound = 1;
                                lbl_8063D560->_128 = 0x21;
                                lbl_8063D560->_16a = 3;
                            }
                            break;
                        case 4:
                            if (lbl_8063D560->_168 >= 4) {
                                fn_8012D4CC(11, 9);
                                fn_8012D4CC(1, 2);
                                fn_8012D4CC(12, 4);
                                sound = 1;
                                lbl_8063D560->_128 = 0x21;
                                lbl_8063D560->_16a = 4;
                            }
                            break;
                        case 5:
                            if (lbl_8063D560->_168 >= 5) {
                                fn_8012D4CC(11, 10);
                                fn_8012D4CC(1, 2);
                                fn_8012D4CC(12, 4);
                                sound = 1;
                                lbl_8063D560->_128 = 0x21;
                                lbl_8063D560->_16a = 5;
                            }
                            break;
                        case 6:
                            if (lbl_8063D560->_168 >= 6) {
                                fn_8012D4CC(11, 11);
                                fn_8012D4CC(1, 2);
                                fn_8012D4CC(12, 4);
                                sound = 1;
                                lbl_8063D560->_128 = 0x21;
                                lbl_8063D560->_16a = 6;
                            }
                            break;
                        case 7:
                            if (lbl_8063D560->_164 != 0) {
                                fn_8012D4CC(11, 15);
                                fn_8012D4CC(1, 2);
                                fn_8012D4CC(12, 4);
                                lbl_8063D560->_128 = 0x22;
                                fn_8000B170(0x223, 0, 1.0f);
                            } else {
                                fn_8000B170(0x222, 0, 1.0f);
                            }
                            break;
                        case 8:
                            if (lbl_8063D560->_164 + 6 < lbl_8063D560->_168) {
                                fn_8012D4CC(11, 16);
                                fn_8012D4CC(1, 2);
                                fn_8012D4CC(12, 4);
                                lbl_8063D560->_128 = 0x22;
                                lbl_8063D560->_166 = lbl_8063D560->_164 + 1;
                                lbl_8063D560->_16c = 16;
                                fn_8000B170(0x223, 0, 1.0f);
                            } else {
                                fn_8000B170(0x222, 0, 1.0f);
                            }
                            break;
                        case 99:
                        case 0xFFFF:
                            fn_8012D4CC(11, 12);
                            fn_8012D4CC(1, 1);
                            fn_8012D4CC(12, 4);
                            lbl_8063D560->_128 = 0x21;
                            lbl_8063D560->_160 = 99;
                            sound = 2;
                            break;
                    }
                    if (sound != 0) {
                        fn_8005A4CC(sound);
                    }
                } else {
                    int sound = 0;
                    switch (result) {
                        case 1:
                            fn_8012D4CC(11, 0);
                            fn_8012D4CC(1, 2);
                            fn_8012D4CC(12, 4);
                            if (lbl_8063D560->_168 >= 1) {
                                lbl_8063D560->_16a = 1;
                            }
                            sound = 3;
                            break;
                        case 2:
                            fn_8012D4CC(11, 1);
                            fn_8012D4CC(1, 2);
                            fn_8012D4CC(12, 4);
                            if (lbl_8063D560->_168 >= 2) {
                                lbl_8063D560->_16a = 2;
                            }
                            sound = 3;
                            break;
                        case 3:
                            fn_8012D4CC(11, 2);
                            fn_8012D4CC(1, 2);
                            fn_8012D4CC(12, 4);
                            if (lbl_8063D560->_168 >= 3) {
                                lbl_8063D560->_16a = 3;
                            }
                            sound = 3;
                            break;
                        case 4:
                            fn_8012D4CC(11, 3);
                            fn_8012D4CC(1, 2);
                            fn_8012D4CC(12, 4);
                            if (lbl_8063D560->_168 >= 4) {
                                lbl_8063D560->_16a = 4;
                            }
                            sound = 3;
                            break;
                        case 5:
                            fn_8012D4CC(11, 4);
                            fn_8012D4CC(1, 2);
                            fn_8012D4CC(12, 4);
                            if (lbl_8063D560->_168 >= 5) {
                                lbl_8063D560->_16a = 5;
                            }
                            sound = 3;
                            break;
                        case 6:
                            fn_8012D4CC(11, 5);
                            fn_8012D4CC(1, 2);
                            fn_8012D4CC(12, 4);
                            if (lbl_8063D560->_168 >= 6) {
                                lbl_8063D560->_16a = 6;
                            }
                            sound = 3;
                            break;
                        case 7:
                            fn_8012D4CC(11, 12);
                            fn_8012D4CC(1, 2);
                            fn_8012D4CC(12, 0);
                            sound = 3;
                            break;
                        case 8:
                            fn_8012D4CC(11, 12);
                            fn_8012D4CC(1, 2);
                            fn_8012D4CC(12, 1);
                            sound = 3;
                            break;
                        case 99:
                            fn_8012D4CC(11, 12);
                            fn_8012D4CC(1, 0);
                            fn_8012D4CC(12, 4);
                            sound = 3;
                            break;
                        case 80:
                            if (lbl_8063D560->_164 != 0) {
                                fn_8012D4CC(11, 15);
                                fn_8012D4CC(1, 2);
                                fn_8012D4CC(12, 4);
                                lbl_8063D560->_128 = 0x22;
                                fn_8000B170(0x223, 0, 1.0f);
                            } else {
                                fn_8000B170(0x222, 0, 1.0f);
                                fn_8012D4CC(11, 0);
                                fn_8012D4CC(1, 2);
                                fn_8012D4CC(12, 4);
                                if (lbl_8063D560->_168 >= 1) {
                                    lbl_8063D560->_16a = 1;
                                }
                            }
                            fn_8005A438(1);
                            break;
                        case 90:
                            if (lbl_8063D560->_164 + 6 < lbl_8063D560->_168) {
                                fn_8012D4CC(11, 16);
                                fn_8012D4CC(1, 2);
                                fn_8012D4CC(12, 4);
                                lbl_8063D560->_128 = 0x22;
                                lbl_8063D560->_166 = lbl_8063D560->_164 + 1;
                                lbl_8063D560->_16c = 16;
                                fn_8000B170(0x223, 0, 1.0f);
                            } else {
                                fn_8000B170(0x222, 0, 1.0f);
                                fn_8012D4CC(11, 5);
                                fn_8012D4CC(1, 2);
                                fn_8012D4CC(12, 4);
                                if (lbl_8063D560->_168 >= 6) {
                                    lbl_8063D560->_16a = 6;
                                }
                            }
                            fn_8005A438(6);
                            break;
                    }
                    if (sound != 0) {
                        if (lbl_8063D560->_974_16) {
                            fn_8005A4CC(sound);
                        } else {
                            lbl_8063D560->_974_16 = 1;
                        }
                    }
                }
            }
            break;
        }
        case 0x22:
            if (fn_80253DD0(lbl_8063D560->_0c0[11]) == 3) {
                fn_8012D4CC(11, 12);
                switch (lbl_8063D560->_160) {
                    case 7:
                        fn_8012D4CC(12, 0);
                        lbl_8063D560->_166 = lbl_8063D560->_164 - 1;
                        lbl_8063D560->_16c = 12;
                        break;
                    case 8: fn_8012D4CC(12, 1); break;
                    case 80:
                        fn_8012D4CC(11, 0);
                        lbl_8063D560->_166 = lbl_8063D560->_164 - 1;
                        lbl_8063D560->_16c = 0;
                        break;
                    case 90: fn_8012D4CC(11, 5); break;
                }
                lbl_8063D560->_128 = 0x20;
            }
            break;
        case 0x21:
            if (lbl_8063D560->_160 == 99) {
                if (fn_80253DD0(lbl_8063D560->_0c0[1]) == 3) {
                    lbl_8063D560->_128 = 0x23;
                    if (fn_80162A90(0x261) == 2) {
                        fn_80056458(TRUE);
                    }
                }
            } else if (fn_80253DD0(lbl_8063D560->_0c0[11]) == 3) {
                lbl_8063D560->_128 = 0x23;
            }
            if (lbl_8063D560->_128 == 0x23) {
                fn_8012D4CC(11, 13);
                fn_8012D4CC(1, 3);
                fn_8012D4CC(12, 5);
            }
            break;
        case 0x23:
            if (fn_80253DD0(lbl_8063D560->_0c0[11]) == 3) {
                fn_8012D4E4(11, FALSE);
                fn_8012D4E4(1, FALSE);
                fn_8012D4E4(12, FALSE);
                lbl_8063D560->_128 = 0;
                if (lbl_8063D560->_160 == 99) {
                    return 0xFFFF;
                }
                switch (lbl_8063D560->_16e[lbl_8063D560->_164 + lbl_8063D560->_160 - 1]) {
                    case 0x29C6: lbl_8063D560->_14c->_0010 = 1000; break;
                    case 0x29C7: lbl_8063D560->_14c->_0010 = 1001; break;
                    case 0x29C8: lbl_8063D560->_14c->_0010 = 1002; break;
                    case 0x29C9: lbl_8063D560->_14c->_0010 = 1003; break;
                    case 0x29CA: lbl_8063D560->_14c->_0010 = 1004; break;
                    case 0x29CB: lbl_8063D560->_14c->_0010 = 1005; break;
                    case 0x29CC: lbl_8063D560->_14c->_0010 = 1006; break;
                    case 0x29CD: lbl_8063D560->_14c->_0010 = 1008; break;
                    case 0x29CE: lbl_8063D560->_14c->_0010 = 1007; break;
                    case 0x29CF: lbl_8063D560->_14c->_0010 = 1009; break;
                    default:     lbl_8063D560->_14c->_0010 = 1010; break;
                }
                lbl_8063D560->_18e = lbl_8063D560->_160;
                if (arg0) {
                    return 1;
                }
                lbl_8063D560->_128 = 0x24;
            }
            break;
        case 0x24: {
            u32 isVisible;
            fn_80253E4C(lbl_8063D560->_0c0[0], 8, &isVisible);
            if (!isVisible) {
                fn_8012D4E4(0, TRUE);
                fn_8012D4CC(0, 2);
            }
            fn_8012D4E4(13, TRUE);
            fn_8012D4CC(13, 8);
            fn_8012D4E4(1, TRUE);
            fn_8012D4CC(1, 4);
            lbl_8063D560->_128 = 0x25;
            lbl_8063D560->_160 = 3;
            lbl_8063D560->_12c = 0x15;
            lbl_8063D564 = fn_801317CC();
            break;
        }
        case 0x25:
            if (fn_80253DD0(lbl_8063D560->_0c0[13]) == 3) {
                lbl_8063D560->_128 = 0x26;
                fn_800598F8(0, 0);
                fn_800599C8(1, 0, 0, 2, 3, 0);
                fn_800599C8(2, 0, 1, 0, 3, 0);
                fn_800599C8(3, 1, 0, 0, 99, 0);
                fn_800599C8(99, 3, 3, 0, 0, 0);
            }
            break;
        case 0x26: {
            u32 result = fn_80059A6C(0x29, 3, 0, 1);
            if (result != 0) {
                lbl_8063D560->_160 = result & 0xFFFF;
                if (result & 0x80000000) {
                    int sound = 0;
                    switch (lbl_8063D560->_160) {
                        case 1:
                            fn_8012D4CC(13, 3);
                            fn_8012D4CC(1, 2);
                            lbl_8063D560->_128 = 0x27;
                            sound = 1;
                            break;
                        case 2:
                            if (lbl_8063D560->_14c->_0008 != 4) {
                                fn_8012D4CC(13, 4);
                                fn_8012D4CC(1, 2);
                                lbl_8063D560->_128 = 0x27;
                                sound = 1;
                            }
                            break;
                        case 3:
                            if (!lbl_8063D564) {
                                fn_8000B170(0x222, 0, 1.0f);
                                return 0;
                            }
                            fn_8012D4CC(13, 5);
                            fn_8012D4CC(1, 2);
                            lbl_8063D560->_128 = 0x27;
                            sound = 1;
                            break;
                        case 99:
                        case 0xFFFF:
                            fn_8012D4CC(13, 6);
                            fn_8012D4CC(1, 1);
                            lbl_8063D560->_128 = 0x27;
                            lbl_8063D560->_160 = 99;
                            sound = 2;
                            break;
                    }
                    if (sound != 0) {
                        fn_8005A4CC(sound);
                    }
                } else {
                    switch (result) {
                        case 1:
                            fn_8012D4CC(13, 0);
                            fn_8012D4CC(1, 2);
                            lbl_8063D560->_160 = 1;
                            break;
                        case 2:
                            fn_8012D4CC(13, 1);
                            fn_8012D4CC(1, 2);
                            lbl_8063D560->_160 = 2;
                            break;
                        case 3:
                            fn_8012D4CC(13, 2);
                            fn_8012D4CC(1, 2);
                            lbl_8063D560->_160 = 3;
                            break;
                        case 99:
                            fn_8012D4CC(13, 6);
                            fn_8012D4CC(1, 0);
                            lbl_8063D560->_160 = 99;
                            break;
                    }
                }
            }
            break;
        }
        case 0x27:
            if (lbl_8063D560->_160 == 99) {
                if (fn_80253DD0(lbl_8063D560->_0c0[1]) == 3) {
                    lbl_8063D560->_128 = 0x28;
                }
            } else if (fn_80253DD0(lbl_8063D560->_0c0[13]) == 3) {
                lbl_8063D560->_128 = 0x28;
            }
            if (lbl_8063D560->_128 == 0x28) {
                fn_8012D4CC(13, 7);
                fn_8012D4CC(1, 3);
                fn_8012D4CC(0, 1);
            }
            break;
        case 0x28:
            if (fn_80253DD0(lbl_8063D560->_0c0[13]) == 3) {
                fn_8012D4E4(13, FALSE);
                fn_8012D4E4(1, FALSE);
                fn_8012D4E4(0, FALSE);
                switch (lbl_8063D560->_160) {
                    case 99: lbl_8063D560->_128 = 0x1E; break;
                    case 1:  lbl_8063D560->_128 = 0x2E; break;
                    case 2:  lbl_8063D560->_128 = 0x29; break;
                    case 3:
                        if (fn_80162A90(0x261) == 4) {
                            return 1;
                        }
                        lbl_8063D560->_128 = 0x38;
                        fn_80162940(0x267, 0, TRUE);
                        fn_80056274();
                        break;
                }
            }
            break;
        case 0x2E:
            lbl_8063D560->_974_11 = 1;
            fn_8009F700();
            lbl_8063D560->_128 = 0x2F;
            break;
        case 0x2F:
            fn_8009FD54(NULL, NULL);
            lbl_8063D560->_128 = 0x30;
            break;
        case 0x30: {
            u16 result = fn_800A04B0();
            switch (result) {
                case 0xFFFF: break;
                case 0x8000:
                    fn_8009FC9C();
                    lbl_8063D560->_974_11 = 0;
                    fn_8012D4E4(13, TRUE);
                    fn_8012D4CC(1, 4);
                    lbl_8063D560->_128 = 0x24;
                    lbl_8063D560->_160 = 3;
                    break;
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                    lbl_8063D560->_14c->_0004_31_28 = result;
                    fn_8011DDA8(result);
                    fn_8009FC9C();
                    lbl_8063D560->_974_11 = 0;
                    fn_8012D4E4(13, TRUE);
                    fn_8012D4CC(1, 4);
                    lbl_8063D560->_128 = 0x24;
                    lbl_8063D560->_160 = 3;
                    break;
            }
            break;
        }
        case 0x29: {
            u32 isVisible;
            fn_80253E4C(lbl_8063D560->_0c0[0], 8, &isVisible);
            if (!isVisible) {
                fn_8012D4E4(0, TRUE);
                fn_8012D4CC(0, 2);
            }
            fn_8012D4E4(15, TRUE);
            fn_8012D4CC(15, 6);
            fn_8012D4E4(1, TRUE);
            fn_8012D4CC(1, 4);
            lbl_8063D560->_128 = 0x2A;
            lbl_8063D560->_12c = 0x16;
            break;
        }
        case 0x2A:
            if (fn_80253DD0(lbl_8063D560->_0c0[15]) == 3) {
                lbl_8063D560->_128 = 0x2B;
                fn_800598F8(0, 0);
                fn_800599C8(1, 0, 0, 2, 99, 0);
                fn_800599C8(2, 0, 1, 0, 99, 0);
                fn_800599C8(99, 2, 1, 0, 0, 0);
                if (lbl_8063D560->_14c->_0008 == 2) {
                    lbl_8063D560->_160 = 1;
                } else {
                    lbl_8063D560->_160 = 2;
                }
            }
            break;
        case 0x2B: {
            u32 result = fn_80059A6C(0x29, (u8)lbl_8063D560->_160, 0, 1);
            if (result != 0) {
                lbl_8063D560->_160 = result & 0xFFFF;
                if (result & 0x80000000) {
                    int sound = 0;
                    switch (lbl_8063D560->_160) {
                        case 1:
                            fn_8012D4CC(15, 2);
                            fn_8012D4CC(1, 2);
                            lbl_8063D560->_128 = 0x2C;
                            sound = 1;
                            break;
                        case 2:
                            fn_8012D4CC(15, 3);
                            fn_8012D4CC(1, 2);
                            lbl_8063D560->_128 = 0x2C;
                            sound = 1;
                            break;
                        case 99:
                        case 0xFFFF:
                            fn_8012D4CC(15, 4);
                            fn_8012D4CC(1, 1);
                            lbl_8063D560->_128 = 0x2C;
                            lbl_8063D560->_160 = 99;
                            sound = 2;
                            break;
                    }
                    if (sound != 0) {
                        fn_8005A4CC(sound);
                    }
                } else {
                    switch (result) {
                        case 1:
                            fn_8012D4CC(15, 0);
                            fn_8012D4CC(1, 2);
                            break;
                        case 2:
                            fn_8012D4CC(15, 1);
                            fn_8012D4CC(1, 2);
                            break;
                        case 99:
                            fn_8012D4CC(15, 4);
                            fn_8012D4CC(1, 0);
                            break;
                    }
                }
            }
            break;
        }
        case 0x2C:
            if (lbl_8063D560->_160 == 99) {
                if (fn_80253DD0(lbl_8063D560->_0c0[1]) == 3) {
                    lbl_8063D560->_128 = 0x2D;
                }
            } else if (fn_80253DD0(lbl_8063D560->_0c0[15]) == 3) {
                lbl_8063D560->_128 = 0x2D;
            }
            if (lbl_8063D560->_128 == 0x2D) {
                fn_8012D4CC(15, 5);
                fn_8012D4CC(1, 3);
                fn_8012D4CC(0, 1);
            }
            break;
        case 0x2D:
            if (fn_80253DD0(lbl_8063D560->_0c0[15]) == 3) {
                fn_8012D4E4(15, FALSE);
                fn_8012D4E4(1, FALSE);
                fn_8012D4E4(0, FALSE);
                switch (lbl_8063D560->_160) {
                    case 1: lbl_8063D560->_14c->_0008 = 2; break;
                    case 2: lbl_8063D560->_14c->_0008 = 1; break;
                }
                lbl_8063D560->_128 = 0x24;
            }
            break;
        case 0x38:
            if (fn_800562F8()) {
                if (fn_80162A90(0x267) == 0) {
                    fn_8011F050();
                    fn_80057FB4(1);
                    if (fn_800E5224(7, 0) && fn_80162A90(0x267) == 0) {
                        fn_80162940(0x18, 1, TRUE);
                    } else {
                        fn_80162940(0x18, 2, TRUE);
                    }
                    fn_80162940(6, 12, TRUE);
                    fn_800E6228(2, 0, 0, 1);
                    fn_80162940(0x267, 1, TRUE);
                    lbl_8063D560->_128 = 0xB8;
                } else {
                    lbl_8063D560->_128 = 0x39;
                    lbl_8063D560->_12c = 0x17;
                }
            }
            break;
        case 0x39:
            if (fn_80253DD0(lbl_8063D560->_0c0[22]) == 3) {
                fn_800598F8(0, 0);
                fn_800599C8(10, 0, 0, 0, 11, 0);
                fn_800599C8(11, 10, 0, 0, 0, 0);
                lbl_8063D560->_160 = 11;
                lbl_8063D560->_128 = 0x3A;
            }
            break;
        case 0x3A: {
            u32 result = fn_80059A6C(0x28, (u8)lbl_8063D560->_160, 0, 1);
            if (result != 0) {
                lbl_8063D560->_160 = result & 0xFFFF;
                if (result & 0x80000000) {
                    switch (lbl_8063D560->_160) {
                        case 10:
                            fn_8012D4CC(22, 4);
                            lbl_8063D560->_128 = 0x3D;
                            fn_80056274();
                            fn_8005A4CC(1);
                            break;
                        case 11:
                            fn_8012D4CC(22, 6);
                            lbl_8063D560->_128 = 0x3D;
                            fn_80056274();
                            fn_80056458(TRUE);
                            fn_8005A4CC(1);
                            break;
                    }
                } else {
                    switch (result) {
                        case 10: fn_8012D4CC(22, 3); break;
                        case 11: fn_8012D4CC(22, 5); break;
                    }
                }
            }
            break;
        }
        case 0x3E:
            fn_80057FB4(1);
            fn_80162940(6, 12, TRUE);
            lbl_8063D560->_128 = 0xB8;
            switch (fn_80162A90(0x267)) {
                case 1:
                    if (fn_800E5224(7, 0)) {
                        fn_80162940(0x18, 1, TRUE);
                    } else {
                        fn_80162940(0x18, 2, TRUE);
                    }
                    fn_80162940(0x265, 0, TRUE);
                    fn_800E6228(2, 0, 0, 1);
                    break;
                case 2:
                    fn_80162940(0x18, 2, TRUE);
                    fn_800E6228(2, 0, 1, 1);
                    break;
            }
            break;
        case 0x3D:
            if (fn_80253DD0(lbl_8063D560->_0c0[22]) == 3) {
                fn_800E7044();
                if (lbl_8063D560->_160 == 11) {
                    fn_80162940(0x265, 0, TRUE);
                    fn_80162940(0x267, 0, TRUE);
                    return 1;
                }
                fn_8011F050();
                fn_80057FB4(1);
                if (fn_800E5224(7, 0)) {
                    fn_80162940(0x18, 1, TRUE);
                } else {
                    fn_80162940(0x18, 2, TRUE);
                }
                fn_80162940(6, 12, TRUE);
                fn_800E6228(2, 0, 0, 1);
                fn_80162940(0x267, 1, TRUE);
                fn_80162940(0x265, 0, TRUE);
                fn_80162940(0x266, 0, TRUE);
                lbl_8063D560->_128 = 0xB8;
            }
            break;
    }
    return 0;
}

// TODO Name: lists the colosseums that can be chosen
void fn_80131134() {
    u16 count = 0;
    for (u32 i = 0; i < ARRAY_LENGTH(lbl_8063D560->_16e); i++) {
        lbl_8063D560->_16e[i] = 0;
    }
    if (fn_8011C974()->_000c != 1) {
        lbl_8063D560->_16e[0] = 0x29D0;
        count = 1;
    }
    if (fn_80162A90(0x2D) != 0) {
        lbl_8063D560->_16e[count++] = 0x29C6;
    }
    if (fn_80162A90(0x2E) != 0) {
        lbl_8063D560->_16e[count++] = 0x29C7;
    }
    if (fn_80162A90(0x2F) != 0) {
        lbl_8063D560->_16e[count++] = 0x29C8;
    }
    if (fn_80162A90(0x30) != 0) {
        lbl_8063D560->_16e[count++] = 0x29C9;
    }
    if (fn_80162A90(0x31) != 0) {
        lbl_8063D560->_16e[count++] = 0x29CA;
    }
    if (fn_80162A90(0x32) != 0) {
        lbl_8063D560->_16e[count++] = 0x29CB;
    }
    if (fn_80162A90(0x33) != 0) {
        lbl_8063D560->_16e[count++] = 0x29CC;
    }
    if (fn_80162A90(0x35) != 0) {
        lbl_8063D560->_16e[count++] = 0x29CD;
    }
    if (fn_80162A90(0x34) != 0) {
        lbl_8063D560->_16e[count++] = 0x29CE;
    }
    if (fn_80162A90(0x36) != 0) {
        lbl_8063D560->_16e[count++] = 0x29CF;
    }
    lbl_8063D560->_16e[count] = 0;
    lbl_8063D560->_164 = 0;
    lbl_8063D560->_166 = 0;
    lbl_8063D560->_168 = count;
}

// TODO Name: called for each element of layout 22
static void fn_801313B8(s16 handle, Unk8025402C *element) {}

static inline u8 getAlpha(Unk802540F8 *element) {
    return element->_0c._5;
}

// TODO Name: called when an element of layout 22, which asks to confirm the two Battle Passes, is drawn
static void fn_801313BC(s16 handle, Unk802540F8 *element) {
    u32 id;
    Unk80058FD4 quad;
    fn_8015F6E0();
    Unk8011C974 *rules = fn_8011C974();
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 2:
            fn_80253EDC(handle, element, 6, &quad);
            fn_8015C308(0x51, fn_800E5AD0(fn_800E64BC(0))->_000._004);
            fn_80250134(0x3153,
                        quad._00[0],
                        quad._10[0],
                        quad._00[1] - quad._00[0],
                        quad._10[2] - quad._10[0],
                        0xFFFFFF00 | getAlpha(element));
            break;
        case 5:
            fn_80253EDC(handle, element, 6, &quad);
            fn_8015C308(0x52, fn_800E5AD0(fn_800E64BC(1))->_000._004);
            if (rules->_001b == 1) {
                fn_80250134(0x5252,
                            quad._00[0],
                            quad._10[0],
                            quad._00[1] - quad._00[0],
                            quad._10[2] - quad._10[0],
                            0xFFFFFF00 | getAlpha(element));
            } else {
                fn_80250134(0x3154,
                            quad._00[0],
                            quad._10[0],
                            quad._00[1] - quad._00[0],
                            quad._10[2] - quad._10[0],
                            0xFFFFFF00 | getAlpha(element));
            }
            break;
        case 8:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80250134(0x3144,
                        quad._00[0],
                        quad._10[0],
                        quad._00[1] - quad._00[0],
                        quad._10[2] - quad._10[0],
                        0xFFFFFF00 | getAlpha(element));
            break;
        case 10:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80250134(0x3145,
                        quad._00[0],
                        quad._10[0],
                        quad._00[1] - quad._00[0],
                        quad._10[2] - quad._10[0],
                        0xFFFFFF00 | getAlpha(element));
            break;
        case 12: {
            fn_80253EDC(handle, element, 6, &quad);
            u32 message = lbl_8063D560->_160 == 10 ? 0x314D : 0x314E;
            quad._10[0] -= 4.0f;
            quad._10[2] -= 4.0f;
            fn_80250134(message,
                        quad._00[0],
                        quad._10[0],
                        quad._00[1] - quad._00[0],
                        quad._10[2] - quad._10[0],
                        0xFFFFFF00 | getAlpha(element));
            break;
        }
        case 7:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(10, &quad);
            break;
        case 9:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(11, &quad);
            break;
    }
}

// TODO Name: whether two teams of the storage follow the rules of the battle, or one when the value 0x261 is 4
static u8 fn_801317CC() {
    u16 species[MAX_PARTY_SIZE];
    u16 items[MAX_PARTY_SIZE];
    u8 levels[MAX_PARTY_SIZE];
    Unk8011C974 *rules = fn_8011C974();
    u8 slot;
    u8 highest;
    Unk80058EA0_1FC *member;
    u8 teamCount = 0;
    u8 lowest;
    u8 count;
    for (u8 team = 0; team < 104; team++) {
        highest = 0;
        lowest = 100;
        count = 0;
        if (!fn_800E5AD0(team)->_545_4) {
            continue;
        }
        for (u8 i = 0; i < MAX_PARTY_SIZE; i++) {
            species[i] = 0;
            items[i] = 0;
            levels[i] = 0;
            Unk80058EA0_1FC *pokemon = fn_800E5DEC(i, team);
            if (pokemon->_8a_7 && fn_80056BD4(pokemon->boxMon()) && !fn_80056E2C(pokemon->boxMon())) {
                u8 level = BoxPokemon_GetValue(pokemon->boxMon(), MON_DATA_LEVEL, NULL);
                levels[i] = level;
                if (level > highest) {
                    highest = level;
                }
                if (level < lowest) {
                    lowest = level;
                }
                count++;
                species[i] = BoxPokemon_GetValue(pokemon->boxMon(), MON_DATA_SPECIES, NULL);
                items[i] = BoxPokemon_GetValue(pokemon->boxMon(), MON_DATA_HELD_ITEM, NULL);
            }
        }
        if (rules->_008a._00 > lowest) {
            continue;
        }
        if (rules->_008a._02 < highest) {
            continue;
        }
        u8 j;
        u8 i;
        u8 needed;
        switch (rules->_008a._06) {
            case 0:
                if (rules->_0008 == 2) {
                    needed = 1;
                } else {
                    needed = 2;
                }
                break;
            case 7:
                if (rules->_0008 == 2) {
                    needed = 3;
                } else {
                    needed = 4;
                }
                break;
            default: needed = rules->_008a._06; break;
        }
        if (count < needed || count == 0) {
            continue;
        }
        for (i = 0; i < MAX_PARTY_SIZE; i++) {
            for (j = MAX_PARTY_SIZE - 1; j > i; j--) {
                if (levels[j - 1] > levels[j]) {
                    u8 level = levels[j];
                    levels[j] = levels[j - 1];
                    levels[j - 1] = level;
                }
            }
        }
        u32 levelSum = 0;
        u8 added = 0;
        for (i = 0; i < MAX_PARTY_SIZE; i++) {
            levelSum += levels[i];
            if (levels[i] != 0) {
                added++;
            }
            if (added == needed) {
                break;
            }
        }
        if (rules->_008a._04 < (s32)levelSum) {
            continue;
        }
        BOOL isAllowed = TRUE;
        for (slot = 0; slot < MAX_PARTY_SIZE; slot++) {
            member = fn_800E5DEC(slot, team);
            if (member->_8a_7) {
                if (fn_80056BD4(member->boxMon()) && !fn_80056E2C(member->boxMon())) {
                    if (!rules->_008a._0c_0) {
                        for (u8 j = 0; j < MAX_PARTY_SIZE; j++) {
                            if (j != slot &&
                                species[j] == BoxPokemon_GetValue(member->boxMon(), MON_DATA_SPECIES, NULL)) {
                                isAllowed = FALSE;
                                break;
                            }
                        }
                    }
                    if (!rules->_008a._0c_1) {
                        for (u8 j = 0; j < MAX_PARTY_SIZE; j++) {
                            if (j != slot && items[j] != 0 &&
                                items[j] == BoxPokemon_GetValue(member->boxMon(), MON_DATA_HELD_ITEM, NULL)) {
                                isAllowed = FALSE;
                                break;
                            }
                        }
                    }
                }
                if (!isAllowed) {
                    break;
                }
            }
        }
        if (isAllowed) {
            teamCount++;
            if (teamCount >= 2) {
                return TRUE;
            }
            if (fn_80162A90(0x261) == 4 && teamCount >= 1) {
                return TRUE;
            }
        }
    }
    return FALSE;
}

// TODO Name: draws a message in the middle of an element
void fn_80131BF4(s16 handle, Unk802540F8 *element, u32 message) {
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 6, &quad);
    u32 textWidth = fn_80250398(message, 1, 0);
    s16 width = quad._00[1] - quad._00[0];
    fn_80250134(message,
                quad._00[0] + (width - (s16)(u16)textWidth) / 2,
                quad._10[0],
                width,
                quad._10[2] - quad._10[0],
                0xFFFFFFFF);
}
