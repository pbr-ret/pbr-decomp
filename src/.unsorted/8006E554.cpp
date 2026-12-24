#include ".unsorted/8006E554.hpp"

#include ".unsorted/800097D8.hpp"
#include ".unsorted/8000ADC0.hpp"
#include ".unsorted/8005018C.hpp"
#include ".unsorted/800559D4.hpp"
#include ".unsorted/800598F8.hpp"
#include ".unsorted/8005A588.hpp"
#include ".unsorted/8005B4A4.hpp"
#include ".unsorted/8005CEAC.hpp"
#include ".unsorted/800AA470.hpp"
#include ".unsorted/800E4234.hpp"
#include ".unsorted/800F8AC4.hpp"
#include ".unsorted/80104354.hpp"
#include ".unsorted/8011C974.hpp"
#include ".unsorted/80131CF0.hpp"
#include ".unsorted/8014FEA8.hpp"
#include ".unsorted/80155B50.hpp"
#include ".unsorted/80158E50.hpp"
#include ".unsorted/8015D390.hpp"
#include ".unsorted/80162784.hpp"
#include ".unsorted/80163674.hpp"
#include ".unsorted/80164FA0.hpp"
#include ".unsorted/80165534.hpp"
#include ".unsorted/80166D6C.hpp"
#include ".unsorted/801679F8.hpp"
#include ".unsorted/80168C1C.hpp"
#include ".unsorted/80169268.hpp"
#include ".unsorted/80226364.hpp"
#include ".unsorted/80249D38.hpp"
#include ".unsorted/80250F18.hpp"
#include "ds/pokemon.hpp"
#include "gs/GSrender.hpp"

#include <cstring>
#include <revolution/os.h>

#include "common.hpp"

/* 0x8040C6A8 */ static u32 lbl_8040C6A8[3] = {0x06030000, 0x06020000, 0};
/* 0x8040C6B4 */ static s16 lbl_8040C6B4[18] = {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1};

/* 0x80479F10 */ static Unk8006E554 lbl_80479F10;
/* 0x8047A518 */ static void *lbl_8047A518[4];
/* 0x8047A528 */ static void *lbl_8047A528[18];
/* 0x8047A570 */ static u16 lbl_8047A570[2][32];
/* 0x8047A5F0 */ static f32 lbl_8047A5F0[4];
/* 0x8047A600 */ static u16 lbl_8047A600[40];
/* 0x8047A650 */ static u16 lbl_8047A650[40];
/* 0x8047A6A0 */ static u16 lbl_8047A6A0[4][40];
/* 0x8047A7E0 */ static u16 lbl_8047A7E0[4][40];
/* 0x8047A920 */ static u16 lbl_8047A920[2][10];

/* 0x8063D4D0 */ Unk8006E554 *lbl_8063D4D0 = &lbl_80479F10;
/* 0x8063D4D4 */ static s16 lbl_8063D4D4[2] = {-1, -1};
/* 0x8063D4D8 */ static s16 lbl_8063D4D8[4] = {-1, -1, -1, -1};
/* 0x8063D4E0 */ static s16 lbl_8063D4E0[2] = {-1, -1};
/* 0x8063D4E4 */ static u8 lbl_8063D4E4 = 1;
/* 0x8063D4E8 */ static u16 lbl_8063D4E8[4] = {0x2eeb, 0x2eec, 0x2eed, 0x2eee};

/* 0x8063EC70 */ static Unk80155B50 *lbl_8063EC70;
/* 0x8063EC78 */ static void *lbl_8063EC78[2];
/* 0x8063EC80 */ static void *lbl_8063EC80[2];
/* 0x8063EC88 */ static f32 lbl_8063EC88;
/* 0x8063EC8C */ static f32 lbl_8063EC8C;
/* 0x8063EC90 */ static u16 lbl_8063EC90[4];
/* 0x8063EC98 */ static u16 lbl_8063EC98[4];
/* 0x8063ECA0 */ static u16 lbl_8063ECA0[4];
/* 0x8063ECA8 */ static u16 lbl_8063ECA8;
/* 0x8063ECAA */ static u8 lbl_8063ECAA;

// TODO Loads the layouts of the introduction and adds the tasks of the battle screens. Called before fn_8006E728.
void fn_8006E554() {
    lbl_8063D4D0->_030 = fn_8011C974();
    lbl_8047A528[14] = fn_80055D98(0x3f7, 0x1a961a00);
    lbl_8047A528[15] = fn_80055D98(0x3f7, 0x1a971a00);
    lbl_8040C6B4[14] = fn_80253C38(lbl_8047A528[14], NULL, fn_8007BB0C, fn_8007BD3C, 0xffffffff, 0, TRUE, 0);
    lbl_8040C6B4[15] = fn_80253C38(lbl_8047A528[15], NULL, NULL, fn_8007C00C, 0, 0, TRUE, 0);
    GScolor<u8> color(1, 1, 1, 0xff);
    fn_802505F0(1, color);
    lbl_8063D4D0->_3f4 = fn_8015F6E0();
    lbl_8063D4D0->_3fc[0] = fn_80253F6C(NULL, NULL, -1);
    lbl_8063D4D0->_3fc[1] = fn_80253F6C(NULL, NULL, -1);
    lbl_8063D4D0->_3fc[2] = fn_80253F6C(NULL, NULL, -1);
    lbl_8063D4D0->_3fc[3] = fn_80253F6C(NULL, NULL, -1);
    lbl_8063D4D0->_3fc[4] = fn_80253F6C(NULL, NULL, -1);
    lbl_8063D4D0->_3fc[5] = fn_80253F6C(NULL, NULL, -1);
    for (int i = 0; i < 4; i++) {
        lbl_8063D4D0->_420[i] = -1;
    }
    lbl_8063D4D0->_414 = fn_80253F6C(NULL, fn_80077AF0, -1);
}

// TODO Loads the layouts of a battle, with the ones of its kind (Unk8011C974::_000c).
void fn_8006E728() {
    lbl_8063EC78[0] = fn_80055D98(0x3f6, 0x6001a00);
    lbl_8063EC78[1] = fn_80055D98(0x3f6, 0x6011a00);
    lbl_8047A518[0] = fn_80055D98(0x3f6, 0x1da41a00);
    lbl_8047A518[1] = fn_80055D98(0x3f6, 0x1da41a00);
    lbl_8047A518[2] = fn_80055D98(0x3f6, 0x1da41a00);
    lbl_8047A518[3] = fn_80055D98(0x3f6, 0x1da41a00);
    lbl_8047A528[0] = fn_80055D98(0x3f6, 0x1a4d1a00);
    lbl_8047A528[1] = fn_80055D98(0x3f6, 0x1a5a1a00);
    lbl_8047A528[2] = fn_80055D98(0x3f6, 0x1b271a00);
    lbl_8047A528[3] = fn_80055D98(0x3f6, 0x1b261a00);
    lbl_8047A528[4] = fn_80055D98(0x3ff, 0x1ce91a00);
    lbl_8047A528[8] = fn_80055D98(0x3f6, 0x1cf31a00);
    lbl_8047A528[9] = fn_80055D98(0x3f6, 0x1bbe1a00);
    lbl_8047A528[10] = fn_80055D98(0x3f6, 0x1ba81a00);
    lbl_8047A528[11] = fn_80055D98(0x3f6, 0x1baf1a00);
    lbl_8047A528[12] = fn_80055D98(0x3f6, 0x1ba91a00);
    lbl_8047A528[13] = fn_80055D98(0x3f6, 0x1baa1a00);
    lbl_8047A528[16] = fn_80055D98(0x3f6, 0x27ba1a00);
    lbl_8040C6B4[12] = fn_80253C38(lbl_8047A528[12], NULL, fn_8007B9F4, fn_8007B9F8, 0, 0, TRUE, 0);
    lbl_8040C6B4[13] = fn_80253C38(lbl_8047A528[13], NULL, fn_8007BA80, fn_8007BA84, 0, 0, TRUE, 0);
    lbl_8040C6B4[0] = fn_80253C38(lbl_8047A528[0], NULL, fn_8007801C, fn_80078274, 0xffffffff, 0, TRUE, 0);
    lbl_8040C6B4[1] = fn_80253C38(lbl_8047A528[1], NULL, fn_80078FF8, fn_80079188, 0xffffffff, 0, TRUE, 0);
    lbl_8040C6B4[2] = fn_80253C38(lbl_8047A528[2], NULL, fn_80079FDC, fn_8007A0CC, 0xffffffff, 0, TRUE, 0);
    lbl_8040C6B4[3] = fn_80253C38(lbl_8047A528[3], NULL, fn_8007A16C, fn_8007A27C, 0xffffffff, 0, TRUE, 0);
    lbl_8040C6B4[4] = fn_80253C38(lbl_8047A528[4], NULL, fn_8007A400, fn_8007A530, 0xffffffff, 0, TRUE, 0);
    lbl_8040C6B4[8] = fn_80253C38(lbl_8047A528[8], NULL, fn_8007B050, fn_8007B35C, 0xffffffff, 0, TRUE, 0);
    lbl_8040C6B4[9] = fn_80253C38(lbl_8047A528[9], NULL, fn_8007B4D8, fn_8007B5F8, 0xffffffff, 0, TRUE, 0);
    lbl_8040C6B4[10] = fn_80253C38(lbl_8047A528[10], NULL, fn_8007B6C4, fn_8007B7E4, 0xffffffff, 0, TRUE, 0);
    lbl_8040C6B4[11] = fn_80253C38(lbl_8047A528[11], NULL, fn_8007B868, fn_8007B988, 0xffffffff, 0, TRUE, 0);
    lbl_8040C6B4[16] = fn_80253C38(lbl_8047A528[16], NULL, fn_8007C094, fn_8007C1B4, 0, 0, TRUE, 0);
    switch (lbl_8063D4D0->_030->_000c) {
        case 0:
            lbl_8063EC80[0] = fn_80055D98(0xe, 0x44b1a00);
            lbl_8063D4E0[0] = fn_80253C38(lbl_8063EC80[0], NULL, fn_8007C22C, fn_8007C290, 0xffffffff, 0, TRUE, 0);
            lbl_8063EC80[1] = fn_80055D98(0xe, 0x4501a00);
            lbl_8063D4E0[1] = fn_80253C38(lbl_8063EC80[1], NULL, fn_8007C294, fn_8007C33C, 0xffffffff, 0, TRUE, 0);
            fn_80253E10(lbl_8063D4E0[1], 4, -60.0f);
            break;
        case 2:
            lbl_8047A528[5] = fn_80055D98(0x3f6, 0x21861a00);
            lbl_8040C6B4[5] = fn_80253C38(lbl_8047A528[5], NULL, fn_8007A8AC, fn_8007AA34, 0xffffffff, 0, TRUE, 0);
            break;
        case 1:
            lbl_8047A528[6] = fn_80055D98(0x3f6, 0x21d01a00);
            lbl_8040C6B4[6] = fn_80253C38(lbl_8047A528[6], NULL, fn_8007AB28, fn_8007AC24, 0xffffffff, 0, TRUE, 0);
            break;
        case 3:
            lbl_8047A528[7] = fn_80055D98(0x3f6, 0x23981a00);
            lbl_8040C6B4[7] = fn_80253C38(lbl_8047A528[7], NULL, fn_8007ACF0, fn_8007AE24, 0xffffffff, 0, TRUE, 0);
            break;
    }
    if (lbl_8063EC70 != NULL) {
        delete lbl_8063EC70;
    }
    lbl_8063EC70 = new Unk80155B50(lbl_8040C6A8);
    if (lbl_8063EC70 != NULL) {
        lbl_8063EC70->fn_80156B60();
        lbl_8063EC70->fn_8015718C();
    }
    lbl_8063D4D0->_030 = fn_8011C974();
    for (int i = 0; i < 6; i++) {
        lbl_8063D4D0->_4b0[i][0] = 0xff11 + i;
        lbl_8063D4D0->_4b0[i][1] = 0;
    }
    for (int i = 0; i < 16; i++) {
        lbl_8063D4D0->_508[i] = 0;
    }
    lbl_8063D4D0->_604 = 0;
}

// TODO Frees what fn_8006E554 and fn_8006E728 loaded.
void fn_8006EE10() {
    u16 i;
    for (i = 0; i < 2; i++) {
        if (lbl_8063D4D4[i] != -1) {
            fn_80253CCC(lbl_8063D4D4[i]);
            lbl_8063D4D4[i] = -1;
        }
        fn_80055E30(lbl_8063EC78[i]);
        lbl_8063EC78[i] = NULL;
    }
    for (i = 0; i < 4; i++) {
        if (lbl_8063D4D8[i] != -1) {
            fn_80253CCC(lbl_8063D4D8[i]);
            lbl_8063D4D8[i] = -1;
        }
        fn_80055E30(lbl_8047A518[i]);
        lbl_8047A518[i] = NULL;
    }
    for (i = 0; i < 18; i++) {
        if (lbl_8047A528[i] != NULL) {
            fn_80253CCC(lbl_8040C6B4[i]);
            fn_80055E30(lbl_8047A528[i]);
            lbl_8040C6B4[i] = -1;
            lbl_8047A528[i] = NULL;
        }
    }
    for (i = 0; i < 2; i++) {
        if (lbl_8063EC80[i] != NULL) {
            fn_80253CCC(lbl_8063D4E0[i]);
            fn_80055E30(lbl_8063EC80[i]);
            lbl_8063D4E0[i] = -1;
            lbl_8063EC80[i] = NULL;
        }
    }
    fn_8006F6DC();
    for (i = 0; i < 6; i++) {
        fn_80253F8C(lbl_8063D4D0->_3fc[i]);
        lbl_8063D4D0->_3fc[i] = -1;
    }
    fn_80253F8C(lbl_8063D4D0->_414);
    lbl_8063D4D0->_414 = -1;
}

// TODO Shows the state of the Pokemon in the battle (layout 0x600).
void fn_8006EFC8() {
    lbl_8063D4D0->_030 = fn_8011C974();
    if (lbl_8063D4D4[0] == -1 && lbl_8063EC78[0] != NULL) {
        lbl_8063D4D4[0] = fn_80253C38(lbl_8063EC78[0], fn_8006F714, fn_8006F810, fn_80071020, 0xffffffff, 1, TRUE, 0);
    } else {
        u32 isShown;
        fn_80253E4C(lbl_8063D4D4[0], 8, &isShown);
        if (isShown == 0) {
            fn_80253DF0(lbl_8063D4D4[0], 1, 0);
            fn_80253DF0(lbl_8063D4D4[0], 8, 1);
            fn_80253DB0(lbl_8063D4D4[0], 0, 0);
        }
    }
}

// TODO Returns whether the layout of fn_8006EFC8 is hidden or its animation is over.
BOOL fn_8006F088() {
    if (lbl_8063D4D4[0] == -1) {
        return TRUE;
    }
    if (fn_80253DD0(lbl_8063D4D4[0]) == 3) {
        return TRUE;
    }
    BOOL isShown;
    fn_80253E4C(lbl_8063D4D4[0], 8, &isShown);
    return !isShown;
}

// TODO Returns whether the layout of fn_8006EFC8 is hidden.
BOOL fn_8006F0EC() {
    if (lbl_8063D4D4[0] == -1) {
        return TRUE;
    }
    BOOL isShown;
    fn_80253E4C(lbl_8063D4D4[0], 8, &isShown);
    return !isShown;
}

// TODO Name
void fn_8006F134() {
    fn_80253CBC(static_cast<u16>(lbl_8063D4D4[0]));
}

// TODO Removes the layout of fn_8006EFC8.
void fn_8006F13C() {
    fn_80253CCC(lbl_8063D4D4[0]);
    lbl_8063D4D4[0] = -1;
}

// TODO Shows a text of at most two lines of 31 characters (layout 0x601).
void fn_8006F168(const u16 *text, f32 arg1, f32 arg2) {
    if (lbl_8063D4D4[1] == -1 && lbl_8063EC78[1] != NULL) {
        u8 length;
        for (int line = 0; line < 2; line++) {
            int i;
            for (i = 0; i < 31; i++) {
                if (*text == 0) {
                    break;
                }
                if (*text == 0xa) {
                    text++;
                    break;
                }
                if (text[0] == 0xffff && text[1] == 0xfffe) {
                    text += 2;
                    break;
                }
                if (*text == 0x3000) {
                    lbl_8047A570[line][i] = ' ';
                } else {
                    lbl_8047A570[line][i] = *text;
                }
                text++;
            }
            lbl_8047A570[line][i] = 0;
            length = i;
        }
        lbl_8063D4D4[1] = fn_80253C38(lbl_8063EC78[1], fn_80071CB4, fn_80071D38, fn_80071EA4, 0xffffffff, 1, TRUE, 0);
        fn_80253E10(lbl_8063D4D4[1], 4, arg1);
        lbl_8063EC88 = arg2;
        lbl_8063EC88 -= 25.0f;
        lbl_8063EC8C = 0.0f;
        if (fn_80058BA4() == 1 && lbl_8047A570[1][0] != 0 && length >= 30) {
            lbl_8063EC8C = -50.0f;
        }
    }
}

// TODO Removes the layout of fn_8006F168.
void fn_8006F308() {
    if (lbl_8063D4D4[1] != -1) {
        fn_80253CCC(lbl_8063D4D4[1]);
        lbl_8063D4D4[1] = -1;
    }
}

// TODO Shows one of the messages 0x27E0, 0x27E5 and 0x27E6 in the next of four layouts, taken in turn. Nothing is shown
// when it is in use.
void fn_8006F34C(u16 kind, f32 arg1, f32 arg2, BOOL arg3, BOOL arg4, BOOL arg5) {
    u16 index = lbl_8063ECA8 & 3;
    lbl_8063ECA8++;
    lbl_8063EC90[index] = kind;
    lbl_8063EC98[index] = 0;
    lbl_8047A5F0[index] = arg2;
    if (lbl_8063D4D8[index] == -1 && lbl_8047A518[index] != NULL) {
        lbl_8063D4D8[index] =
            fn_80253C38(lbl_8047A518[index], fn_80072034, fn_800720E8, fn_80072370, 0xffffffff, 1, TRUE, 0);
        fn_80253E10(lbl_8063D4D8[index], 4, arg1);
        if (arg5) {
            lbl_8063ECA0[index] = 2;
            switch (kind) {
                case 0x27e0: fn_80253DB0(lbl_8063D4D8[index], 6, 0); break;
                case 0x27e6: fn_80253DB0(lbl_8063D4D8[index], 7, 0); break;
                case 0x27e5:
                default:     fn_80253DB0(lbl_8063D4D8[index], 8, 0); break;
            }
        } else {
            if (arg4) {
                lbl_8063ECA0[index] = 0;
            } else {
                lbl_8063ECA0[index] = 1;
            }
            switch (kind) {
                case 0x27e0:
                    if (arg3) {
                        if (arg4) {
                            fn_80253DB0(lbl_8063D4D8[index], 0, 0);
                        } else {
                            fn_80253DB0(lbl_8063D4D8[index], 1, 0);
                        }
                    } else {
                        if (arg4) {
                            fn_80253DB0(lbl_8063D4D8[index], 1, 0);
                        } else {
                            fn_80253DB0(lbl_8063D4D8[index], 0, 0);
                        }
                    }
                    lbl_8063EC90[index] = 0x43dd;
                    lbl_8063EC98[index] = 0x43de;
                    break;
                case 0x27e6:
                    if (arg3) {
                        if (arg4) {
                            fn_80253DB0(lbl_8063D4D8[index], 2, 0);
                        } else {
                            fn_80253DB0(lbl_8063D4D8[index], 4, 0);
                        }
                    } else {
                        if (arg4) {
                            fn_80253DB0(lbl_8063D4D8[index], 4, 0);
                        } else {
                            fn_80253DB0(lbl_8063D4D8[index], 2, 0);
                        }
                    }
                    lbl_8063EC90[index] = 0x43e1;
                    lbl_8063EC98[index] = 0x43e2;
                    break;
                case 0x27e5:
                default:
                    if (arg3) {
                        if (arg4) {
                            fn_80253DB0(lbl_8063D4D8[index], 3, 0);
                        } else {
                            fn_80253DB0(lbl_8063D4D8[index], 5, 0);
                        }
                    } else {
                        if (arg4) {
                            fn_80253DB0(lbl_8063D4D8[index], 5, 0);
                        } else {
                            fn_80253DB0(lbl_8063D4D8[index], 3, 0);
                        }
                    }
                    lbl_8063EC90[index] = 0x43df;
                    lbl_8063EC98[index] = 0x43e0;
                    break;
            }
        }
    }
}

// TODO Shows a Pokemon with the object of fn_8006E728.
void fn_8006F648(f32 x, f32 y, GSvec rotation, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, GSvec scale) {
    if (lbl_8063EC70 != NULL) {
        lbl_8063EC70->fn_80155CBC(x, y, rotation, arg3, arg4, arg5, arg6, arg7, scale);
    }
}

// TODO Deletes the object of fn_8006E728.
void fn_8006F6DC() {
    if (lbl_8063EC70 != NULL) {
        delete lbl_8063EC70;
        lbl_8063EC70 = NULL;
    }
}

// TODO First callback of the layout of fn_8006EFC8: starts its animations.
void fn_8006F714(s16 handle) {
    u32 state;
    fn_80253E4C(handle, 1, &state);
    switch (state) {
        case 0:
            if (fn_80253DD0(handle) == 3) {
                fn_80253DF0(handle, 1, 1);
                fn_80253DB0(handle, 1, 0);
            }
            break;
        case 1: lbl_8063D4E4 = 1; break;
        case 2:
            if (lbl_8063D4E4) {
                fn_80253DB0(handle, 2, 0);
                lbl_8063D4E4 = 0;
            }
            if (fn_80253DD0(handle) == 3) {
                fn_80253DF0(handle, 1, 1);
                fn_80253DF0(handle, 8, 0);
            }
            break;
        case 3:  return;
        default: break;
    }
}

// TODO Second callback of the layout of fn_8006EFC8: status, Poke Balls and icons of each side.
void fn_8006F810(s16 handle, Unk8025402C *element) {
    int id;
    Pokemon *leftMon;
    Pokemon *leftPartnerMon;
    Pokemon *rightMon;
    Pokemon *rightPartnerMon;
    fn_80253E8C(handle, element, 3, &id);
    switch (lbl_8063D4D0->_030->_0008) {
        case 1:
            leftMon = lbl_80478408._004[0][0];
            leftPartnerMon = lbl_80478408._004[0][1];
            rightMon = lbl_80478408._004[1][0];
            rightPartnerMon = lbl_80478408._004[1][1];
            break;
        case 2:
            leftMon = lbl_80478408._004[0][0];
            leftPartnerMon = NULL;
            rightMon = lbl_80478408._004[1][0];
            rightPartnerMon = NULL;
            break;
        case 3: break;
        case 4:
            leftMon = lbl_80478408._004[0][0];
            leftPartnerMon = lbl_80478408._004[2][0];
            rightMon = lbl_80478408._004[1][0];
            rightPartnerMon = lbl_80478408._004[3][0];
            break;
    }
    switch (id) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            if (fn_80056C4C(leftMon) == 0 || Pokemon_GetValue(leftMon, MON_DATA_HP, NULL) == 0) {
                fn_80253EB4(handle, element, 1, 0);
                return;
            }
            break;
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
            if (fn_80056C4C(leftPartnerMon) == 0 || Pokemon_GetValue(leftPartnerMon, MON_DATA_HP, NULL) == 0) {
                fn_80253EB4(handle, element, 1, 0);
                return;
            }
            break;
        case 28:
        case 29:
        case 30:
        case 31:
        case 32:
        case 33:
        case 34:
        case 35:
            if (fn_80056C4C(rightMon) == 0 || Pokemon_GetValue(rightMon, MON_DATA_HP, NULL) == 0) {
                fn_80253EB4(handle, element, 1, 0);
                return;
            }
            break;
        case 42:
        case 43:
        case 44:
        case 45:
        case 46:
        case 47:
        case 48:
        case 49:
            if (fn_80056C4C(rightPartnerMon) == 0 || Pokemon_GetValue(rightPartnerMon, MON_DATA_HP, NULL) == 0) {
                fn_80253EB4(handle, element, 1, 0);
                return;
            }
            break;
    }
    switch (id) {
        case 7:
            if (Pokemon_GetValue(leftMon, MON_DATA_HP, NULL) == 0) {
                fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(1)));
            } else if (Pokemon_GetValue(leftMon, MON_DATA_STATUS, NULL) != 0) {
                fn_80253EB4(handle,
                            element,
                            1,
                            reinterpret_cast<u32>(fn_8005ADC4(Pokemon_GetValue(leftMon, MON_DATA_STATUS, NULL))));
            }
            break;
        case 21:
            if (Pokemon_GetValue(leftPartnerMon, MON_DATA_HP, NULL) == 0) {
                fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(1)));
            } else if (Pokemon_GetValue(leftPartnerMon, MON_DATA_STATUS, NULL) != 0) {
                fn_80253EB4(
                    handle,
                    element,
                    1,
                    reinterpret_cast<u32>(fn_8005ADC4(Pokemon_GetValue(leftPartnerMon, MON_DATA_STATUS, NULL))));
            }
            break;
        case 35:
            if (Pokemon_GetValue(rightMon, MON_DATA_HP, NULL) == 0) {
                fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(1)));
            } else if (Pokemon_GetValue(rightMon, MON_DATA_STATUS, NULL) != 0) {
                fn_80253EB4(handle,
                            element,
                            1,
                            reinterpret_cast<u32>(fn_8005ADC4(Pokemon_GetValue(rightMon, MON_DATA_STATUS, NULL))));
            }
            break;
        case 49:
            if (Pokemon_GetValue(rightPartnerMon, MON_DATA_HP, NULL) == 0) {
                fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(1)));
            } else if (Pokemon_GetValue(rightPartnerMon, MON_DATA_STATUS, NULL) != 0) {
                fn_80253EB4(
                    handle,
                    element,
                    1,
                    reinterpret_cast<u32>(fn_8005ADC4(Pokemon_GetValue(rightPartnerMon, MON_DATA_STATUS, NULL))));
            }
            break;
        case 6:
            if (lbl_8063D4D0->_030->_000c == 1) {
                fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8006A7B0(0)));
            }
            break;
        case 34:
            if (lbl_8063D4D0->_030->_000c == 1) {
                if (lbl_8063D4D0->_030->_001b == 1) {
                    fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8006A7B0(2)));
                } else {
                    fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8006A7B0(1)));
                }
            }
            break;
        case 13:
            if (fn_80056C4C(lbl_80478408._004[0][0]) == 0) {
                fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005AC60(0x3ea, 0x470c00)));
            } else {
                fn_80253EB4(
                    handle,
                    element,
                    1,
                    reinterpret_cast<u32>(Pokemon_GetValue(lbl_80478408._004[0][0], MON_DATA_HP, NULL) == 0 ?
                                              fn_8005AC60(0x3ea, 0x430c00) :
                                          Pokemon_GetValue(lbl_80478408._004[0][0], MON_DATA_STATUS, NULL) != 0 ?
                                              fn_8005AC60(0x3ea, 0x460c00) :
                                              fn_8005AC60(0x3ea, 0x490c00)));
            }
            break;
        case 12:
            if (fn_80056C4C(lbl_80478408._004[0][1]) == 0) {
                fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005AC60(0x3ea, 0x470c00)));
            } else {
                fn_80253EB4(
                    handle,
                    element,
                    1,
                    reinterpret_cast<u32>(Pokemon_GetValue(lbl_80478408._004[0][1], MON_DATA_HP, NULL) == 0 ?
                                              fn_8005AC60(0x3ea, 0x430c00) :
                                          Pokemon_GetValue(lbl_80478408._004[0][1], MON_DATA_STATUS, NULL) != 0 ?
                                              fn_8005AC60(0x3ea, 0x460c00) :
                                              fn_8005AC60(0x3ea, 0x490c00)));
            }
            break;
        case 11:
            if (fn_80056C4C(lbl_80478408._004[0][2]) == 0) {
                fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005AC60(0x3ea, 0x470c00)));
            } else {
                fn_80253EB4(
                    handle,
                    element,
                    1,
                    reinterpret_cast<u32>(Pokemon_GetValue(lbl_80478408._004[0][2], MON_DATA_HP, NULL) == 0 ?
                                              fn_8005AC60(0x3ea, 0x430c00) :
                                          Pokemon_GetValue(lbl_80478408._004[0][2], MON_DATA_STATUS, NULL) != 0 ?
                                              fn_8005AC60(0x3ea, 0x460c00) :
                                              fn_8005AC60(0x3ea, 0x490c00)));
            }
            break;
        case 10:
            if (fn_80056C4C(lbl_80478408._004[0][3]) == 0) {
                fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005AC60(0x3ea, 0x470c00)));
            } else {
                fn_80253EB4(
                    handle,
                    element,
                    1,
                    reinterpret_cast<u32>(Pokemon_GetValue(lbl_80478408._004[0][3], MON_DATA_HP, NULL) == 0 ?
                                              fn_8005AC60(0x3ea, 0x430c00) :
                                          Pokemon_GetValue(lbl_80478408._004[0][3], MON_DATA_STATUS, NULL) != 0 ?
                                              fn_8005AC60(0x3ea, 0x460c00) :
                                              fn_8005AC60(0x3ea, 0x490c00)));
            }
            break;
        case 9:
            if (fn_80056C4C(lbl_80478408._004[0][4]) == 0) {
                fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005AC60(0x3ea, 0x470c00)));
            } else {
                fn_80253EB4(
                    handle,
                    element,
                    1,
                    reinterpret_cast<u32>(Pokemon_GetValue(lbl_80478408._004[0][4], MON_DATA_HP, NULL) == 0 ?
                                              fn_8005AC60(0x3ea, 0x430c00) :
                                          Pokemon_GetValue(lbl_80478408._004[0][4], MON_DATA_STATUS, NULL) != 0 ?
                                              fn_8005AC60(0x3ea, 0x460c00) :
                                              fn_8005AC60(0x3ea, 0x490c00)));
            }
            break;
        case 8:
            if (fn_80056C4C(lbl_80478408._004[0][5]) == 0) {
                fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005AC60(0x3ea, 0x470c00)));
            } else {
                fn_80253EB4(
                    handle,
                    element,
                    1,
                    reinterpret_cast<u32>(Pokemon_GetValue(lbl_80478408._004[0][5], MON_DATA_HP, NULL) == 0 ?
                                              fn_8005AC60(0x3ea, 0x430c00) :
                                          Pokemon_GetValue(lbl_80478408._004[0][5], MON_DATA_STATUS, NULL) != 0 ?
                                              fn_8005AC60(0x3ea, 0x460c00) :
                                              fn_8005AC60(0x3ea, 0x490c00)));
            }
            break;
        case 27:
            if (lbl_8063D4D0->_030->_0008 == 4) {
                if (fn_80056C4C(lbl_80478408._004[2][0]) == 0) {
                    fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005AC60(0x3ea, 0x470c00)));
                } else {
                    fn_80253EB4(
                        handle,
                        element,
                        1,
                        reinterpret_cast<u32>(Pokemon_GetValue(lbl_80478408._004[2][0], MON_DATA_HP, NULL) == 0 ?
                                                  fn_8005AC60(0x3ea, 0x430c00) :
                                              Pokemon_GetValue(lbl_80478408._004[2][0], MON_DATA_STATUS, NULL) != 0 ?
                                                  fn_8005AC60(0x3ea, 0x460c00) :
                                                  fn_8005AC60(0x3ea, 0x490c00)));
                }
            }
            break;
        case 26:
            if (lbl_8063D4D0->_030->_0008 == 4) {
                if (fn_80056C4C(lbl_80478408._004[2][1]) == 0) {
                    fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005AC60(0x3ea, 0x470c00)));
                } else {
                    fn_80253EB4(
                        handle,
                        element,
                        1,
                        reinterpret_cast<u32>(Pokemon_GetValue(lbl_80478408._004[2][1], MON_DATA_HP, NULL) == 0 ?
                                                  fn_8005AC60(0x3ea, 0x430c00) :
                                              Pokemon_GetValue(lbl_80478408._004[2][1], MON_DATA_STATUS, NULL) != 0 ?
                                                  fn_8005AC60(0x3ea, 0x460c00) :
                                                  fn_8005AC60(0x3ea, 0x490c00)));
                }
            }
            break;
        case 25:
            if (lbl_8063D4D0->_030->_0008 == 4) {
                if (fn_80056C4C(lbl_80478408._004[2][2]) == 0) {
                    fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005AC60(0x3ea, 0x470c00)));
                } else {
                    fn_80253EB4(
                        handle,
                        element,
                        1,
                        reinterpret_cast<u32>(Pokemon_GetValue(lbl_80478408._004[2][2], MON_DATA_HP, NULL) == 0 ?
                                                  fn_8005AC60(0x3ea, 0x430c00) :
                                              Pokemon_GetValue(lbl_80478408._004[2][2], MON_DATA_STATUS, NULL) != 0 ?
                                                  fn_8005AC60(0x3ea, 0x460c00) :
                                                  fn_8005AC60(0x3ea, 0x490c00)));
                }
            }
            break;
        case 24:
            if (lbl_8063D4D0->_030->_0008 == 4) {
                if (fn_80056C4C(lbl_80478408._004[2][3]) == 0) {
                    fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005AC60(0x3ea, 0x470c00)));
                } else {
                    fn_80253EB4(
                        handle,
                        element,
                        1,
                        reinterpret_cast<u32>(Pokemon_GetValue(lbl_80478408._004[2][3], MON_DATA_HP, NULL) == 0 ?
                                                  fn_8005AC60(0x3ea, 0x430c00) :
                                              Pokemon_GetValue(lbl_80478408._004[2][3], MON_DATA_STATUS, NULL) != 0 ?
                                                  fn_8005AC60(0x3ea, 0x460c00) :
                                                  fn_8005AC60(0x3ea, 0x490c00)));
                }
            }
            break;
        case 23:
            if (lbl_8063D4D0->_030->_0008 == 4) {
                if (fn_80056C4C(lbl_80478408._004[2][4]) == 0) {
                    fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005AC60(0x3ea, 0x470c00)));
                } else {
                    fn_80253EB4(
                        handle,
                        element,
                        1,
                        reinterpret_cast<u32>(Pokemon_GetValue(lbl_80478408._004[2][4], MON_DATA_HP, NULL) == 0 ?
                                                  fn_8005AC60(0x3ea, 0x430c00) :
                                              Pokemon_GetValue(lbl_80478408._004[2][4], MON_DATA_STATUS, NULL) != 0 ?
                                                  fn_8005AC60(0x3ea, 0x460c00) :
                                                  fn_8005AC60(0x3ea, 0x490c00)));
                }
            }
            break;
        case 22:
            if (lbl_8063D4D0->_030->_0008 == 4) {
                if (fn_80056C4C(lbl_80478408._004[2][5]) == 0) {
                    fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005AC60(0x3ea, 0x470c00)));
                } else {
                    fn_80253EB4(
                        handle,
                        element,
                        1,
                        reinterpret_cast<u32>(Pokemon_GetValue(lbl_80478408._004[2][5], MON_DATA_HP, NULL) == 0 ?
                                                  fn_8005AC60(0x3ea, 0x430c00) :
                                              Pokemon_GetValue(lbl_80478408._004[2][5], MON_DATA_STATUS, NULL) != 0 ?
                                                  fn_8005AC60(0x3ea, 0x460c00) :
                                                  fn_8005AC60(0x3ea, 0x490c00)));
                }
            }
            break;
        case 36:
            if (fn_80056C4C(lbl_80478408._004[1][0]) == 0) {
                fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005AC60(0x3ea, 0x480c00)));
            } else {
                fn_80253EB4(
                    handle,
                    element,
                    1,
                    reinterpret_cast<u32>(Pokemon_GetValue(lbl_80478408._004[1][0], MON_DATA_HP, NULL) == 0 ?
                                              fn_8005AC60(0x3ea, 0x440c00) :
                                          Pokemon_GetValue(lbl_80478408._004[1][0], MON_DATA_STATUS, NULL) != 0 ?
                                              fn_8005AC60(0x3ea, 0x460c00) :
                                              fn_8005AC60(0x3ea, 0x4a0c00)));
            }
            break;
        case 37:
            if (fn_80056C4C(lbl_80478408._004[1][1]) == 0) {
                fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005AC60(0x3ea, 0x480c00)));
            } else {
                fn_80253EB4(
                    handle,
                    element,
                    1,
                    reinterpret_cast<u32>(Pokemon_GetValue(lbl_80478408._004[1][1], MON_DATA_HP, NULL) == 0 ?
                                              fn_8005AC60(0x3ea, 0x440c00) :
                                          Pokemon_GetValue(lbl_80478408._004[1][1], MON_DATA_STATUS, NULL) != 0 ?
                                              fn_8005AC60(0x3ea, 0x460c00) :
                                              fn_8005AC60(0x3ea, 0x4a0c00)));
            }
            break;
        case 38:
            if (fn_80056C4C(lbl_80478408._004[1][2]) == 0) {
                fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005AC60(0x3ea, 0x480c00)));
            } else {
                fn_80253EB4(
                    handle,
                    element,
                    1,
                    reinterpret_cast<u32>(Pokemon_GetValue(lbl_80478408._004[1][2], MON_DATA_HP, NULL) == 0 ?
                                              fn_8005AC60(0x3ea, 0x440c00) :
                                          Pokemon_GetValue(lbl_80478408._004[1][2], MON_DATA_STATUS, NULL) != 0 ?
                                              fn_8005AC60(0x3ea, 0x460c00) :
                                              fn_8005AC60(0x3ea, 0x4a0c00)));
            }
            break;
        case 39:
            if (fn_80056C4C(lbl_80478408._004[1][3]) == 0) {
                fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005AC60(0x3ea, 0x480c00)));
            } else {
                fn_80253EB4(
                    handle,
                    element,
                    1,
                    reinterpret_cast<u32>(Pokemon_GetValue(lbl_80478408._004[1][3], MON_DATA_HP, NULL) == 0 ?
                                              fn_8005AC60(0x3ea, 0x440c00) :
                                          Pokemon_GetValue(lbl_80478408._004[1][3], MON_DATA_STATUS, NULL) != 0 ?
                                              fn_8005AC60(0x3ea, 0x460c00) :
                                              fn_8005AC60(0x3ea, 0x4a0c00)));
            }
            break;
        case 40:
            if (fn_80056C4C(lbl_80478408._004[1][4]) == 0) {
                fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005AC60(0x3ea, 0x480c00)));
            } else {
                fn_80253EB4(
                    handle,
                    element,
                    1,
                    reinterpret_cast<u32>(Pokemon_GetValue(lbl_80478408._004[1][4], MON_DATA_HP, NULL) == 0 ?
                                              fn_8005AC60(0x3ea, 0x440c00) :
                                          Pokemon_GetValue(lbl_80478408._004[1][4], MON_DATA_STATUS, NULL) != 0 ?
                                              fn_8005AC60(0x3ea, 0x460c00) :
                                              fn_8005AC60(0x3ea, 0x4a0c00)));
            }
            break;
        case 41:
            if (fn_80056C4C(lbl_80478408._004[1][5]) == 0) {
                fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005AC60(0x3ea, 0x480c00)));
            } else {
                fn_80253EB4(
                    handle,
                    element,
                    1,
                    reinterpret_cast<u32>(Pokemon_GetValue(lbl_80478408._004[1][5], MON_DATA_HP, NULL) == 0 ?
                                              fn_8005AC60(0x3ea, 0x440c00) :
                                          Pokemon_GetValue(lbl_80478408._004[1][5], MON_DATA_STATUS, NULL) != 0 ?
                                              fn_8005AC60(0x3ea, 0x460c00) :
                                              fn_8005AC60(0x3ea, 0x4a0c00)));
            }
            break;
        case 50:
            if (lbl_8063D4D0->_030->_0008 == 4) {
                if (fn_80056C4C(lbl_80478408._004[3][0]) == 0) {
                    fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005AC60(0x3ea, 0x480c00)));
                } else {
                    fn_80253EB4(
                        handle,
                        element,
                        1,
                        reinterpret_cast<u32>(Pokemon_GetValue(lbl_80478408._004[3][0], MON_DATA_HP, NULL) == 0 ?
                                                  fn_8005AC60(0x3ea, 0x440c00) :
                                              Pokemon_GetValue(lbl_80478408._004[3][0], MON_DATA_STATUS, NULL) != 0 ?
                                                  fn_8005AC60(0x3ea, 0x460c00) :
                                                  fn_8005AC60(0x3ea, 0x4a0c00)));
                }
            }
            break;
        case 51:
            if (lbl_8063D4D0->_030->_0008 == 4) {
                if (fn_80056C4C(lbl_80478408._004[3][1]) == 0) {
                    fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005AC60(0x3ea, 0x480c00)));
                } else {
                    fn_80253EB4(
                        handle,
                        element,
                        1,
                        reinterpret_cast<u32>(Pokemon_GetValue(lbl_80478408._004[3][1], MON_DATA_HP, NULL) == 0 ?
                                                  fn_8005AC60(0x3ea, 0x440c00) :
                                              Pokemon_GetValue(lbl_80478408._004[3][1], MON_DATA_STATUS, NULL) != 0 ?
                                                  fn_8005AC60(0x3ea, 0x460c00) :
                                                  fn_8005AC60(0x3ea, 0x4a0c00)));
                }
            }
            break;
        case 52:
            if (lbl_8063D4D0->_030->_0008 == 4) {
                if (fn_80056C4C(lbl_80478408._004[3][2]) == 0) {
                    fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005AC60(0x3ea, 0x480c00)));
                } else {
                    fn_80253EB4(
                        handle,
                        element,
                        1,
                        reinterpret_cast<u32>(Pokemon_GetValue(lbl_80478408._004[3][2], MON_DATA_HP, NULL) == 0 ?
                                                  fn_8005AC60(0x3ea, 0x440c00) :
                                              Pokemon_GetValue(lbl_80478408._004[3][2], MON_DATA_STATUS, NULL) != 0 ?
                                                  fn_8005AC60(0x3ea, 0x460c00) :
                                                  fn_8005AC60(0x3ea, 0x4a0c00)));
                }
            }
            break;
        case 53:
            if (lbl_8063D4D0->_030->_0008 == 4) {
                if (fn_80056C4C(lbl_80478408._004[3][3]) == 0) {
                    fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005AC60(0x3ea, 0x480c00)));
                } else {
                    fn_80253EB4(
                        handle,
                        element,
                        1,
                        reinterpret_cast<u32>(Pokemon_GetValue(lbl_80478408._004[3][3], MON_DATA_HP, NULL) == 0 ?
                                                  fn_8005AC60(0x3ea, 0x440c00) :
                                              Pokemon_GetValue(lbl_80478408._004[3][3], MON_DATA_STATUS, NULL) != 0 ?
                                                  fn_8005AC60(0x3ea, 0x460c00) :
                                                  fn_8005AC60(0x3ea, 0x4a0c00)));
                }
            }
            break;
        case 54:
            if (lbl_8063D4D0->_030->_0008 == 4) {
                if (fn_80056C4C(lbl_80478408._004[3][4]) == 0) {
                    fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005AC60(0x3ea, 0x480c00)));
                } else {
                    fn_80253EB4(
                        handle,
                        element,
                        1,
                        reinterpret_cast<u32>(Pokemon_GetValue(lbl_80478408._004[3][4], MON_DATA_HP, NULL) == 0 ?
                                                  fn_8005AC60(0x3ea, 0x440c00) :
                                              Pokemon_GetValue(lbl_80478408._004[3][4], MON_DATA_STATUS, NULL) != 0 ?
                                                  fn_8005AC60(0x3ea, 0x460c00) :
                                                  fn_8005AC60(0x3ea, 0x4a0c00)));
                }
            }
            break;
        case 55:
            if (lbl_8063D4D0->_030->_0008 == 4) {
                if (fn_80056C4C(lbl_80478408._004[3][5]) == 0) {
                    fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005AC60(0x3ea, 0x480c00)));
                } else {
                    fn_80253EB4(
                        handle,
                        element,
                        1,
                        reinterpret_cast<u32>(Pokemon_GetValue(lbl_80478408._004[3][5], MON_DATA_HP, NULL) == 0 ?
                                                  fn_8005AC60(0x3ea, 0x440c00) :
                                              Pokemon_GetValue(lbl_80478408._004[3][5], MON_DATA_STATUS, NULL) != 0 ?
                                                  fn_8005AC60(0x3ea, 0x460c00) :
                                                  fn_8005AC60(0x3ea, 0x4a0c00)));
                }
            }
            break;
    }
}

// TODO Third callback of the layout of fn_8006EFC8: name, gender, level and HP of the Pokemon.
void fn_80071020(s16 handle, Unk802540F8 *element) {
    int id;
    Pokemon *leftMon;
    Pokemon *leftPartnerMon;
    Pokemon *rightMon;
    Pokemon *rightPartnerMon;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    switch (lbl_8063D4D0->_030->_0008) {
        case 1:
            leftMon = lbl_80478408._004[0][0];
            leftPartnerMon = lbl_80478408._004[0][1];
            rightMon = lbl_80478408._004[1][0];
            rightPartnerMon = lbl_80478408._004[1][1];
            break;
        case 2:
            leftMon = lbl_80478408._004[0][0];
            leftPartnerMon = NULL;
            rightMon = lbl_80478408._004[1][0];
            rightPartnerMon = NULL;
            break;
        case 3: break;
        case 4:
            leftMon = lbl_80478408._004[0][0];
            leftPartnerMon = lbl_80478408._004[2][0];
            rightMon = lbl_80478408._004[1][0];
            rightPartnerMon = lbl_80478408._004[3][0];
            break;
    }
    switch (id) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            if (fn_80056C4C(leftMon) == 0 || Pokemon_GetValue(leftMon, MON_DATA_HP, NULL) == 0) {
                return;
            }
            break;
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
            if (fn_80056C4C(leftPartnerMon) == 0 || Pokemon_GetValue(leftPartnerMon, MON_DATA_HP, NULL) == 0) {
                return;
            }
            break;
        case 28:
        case 29:
        case 30:
        case 31:
        case 32:
        case 33:
        case 34:
        case 35:
            if (fn_80056C4C(rightMon) == 0 || Pokemon_GetValue(rightMon, MON_DATA_HP, NULL) == 0) {
                return;
            }
            break;
        case 42:
        case 43:
        case 44:
        case 45:
        case 46:
        case 47:
        case 48:
        case 49:
            if (fn_80056C4C(rightPartnerMon) == 0 || Pokemon_GetValue(rightPartnerMon, MON_DATA_HP, NULL) == 0) {
                return;
            }
            break;
    }
    switch (id) {
        case 5:
        case 19:
            if (lbl_80478408._0B4->_000c == 2) {
                return;
            }
            break;
        case 31:
        case 47:
            if (lbl_80478408._0B4->_000c == 2 || lbl_80478408._0B4->_000c != 1 || lbl_80478408._0B4->_001b != 2) {
                return;
            }
            break;
    }
    switch (id) {
        case 3: {
            fn_80253EDC(handle, element, 6, &quad);
            u32 color = element->_0c._5 | 0xffffff00;
            s32 x = quad._00[0];
            s32 y = quad._10[0];
            s32 width = quad._00[1] - quad._00[0];
            s32 height = quad._10[2] - quad._10[0];
            fn_8015C308(21, fn_800569EC(leftMon));
            fn_80250134(0x2ec2, x, y, width, height, color);
            x += static_cast<u16>(fn_80250398(0x2ec2, 1, 0));
            fn_80250134(fn_8007247C(fn_80056B18(leftMon)), x, y, width, height, color);
            break;
        }
        case 4: {
            fn_80253EDC(handle, element, 6, &quad);
            u32 color = element->_0c._5 | 0xffffff00;
            s32 x = quad._00[0];
            s32 y = quad._10[0];
            s32 width = quad._00[1] - quad._00[0];
            s32 height = quad._10[2] - quad._10[0];
            fn_8015C308(27, reinterpret_cast<const void *>(Pokemon_GetValue(leftMon, MON_DATA_LEVEL, NULL)));
            fn_80250134(0x2ec3, x, y - 5, width, height, color);
            break;
        }
        case 5: {
            fn_80253EDC(handle, element, 6, &quad);
            u32 color = element->_0c._5 | 0xffffff00;
            s32 x = quad._00[0];
            s32 y = quad._10[0];
            s32 width = quad._00[1] - quad._00[0];
            s32 height = quad._10[2] - quad._10[0];
            fn_8015C308(27, reinterpret_cast<const void *>(Pokemon_GetValue(leftMon, MON_DATA_HP, NULL)));
            fn_8015C308(28, reinterpret_cast<const void *>(Pokemon_GetValue(leftMon, MON_DATA_MAX_HP, NULL)));
            fn_80250134(0x2ec4, x, y - 5, width, height, color);
            break;
        }
        case 17: {
            fn_80253EDC(handle, element, 6, &quad);
            u32 color = element->_0c._5 | 0xffffff00;
            s32 x = quad._00[0];
            s32 y = quad._10[0];
            s32 width = quad._00[1] - quad._00[0];
            s32 height = quad._10[2] - quad._10[0];
            fn_8015C308(21, fn_800569EC(leftPartnerMon));
            fn_80250134(0x2ec2, x, y, width, height, color);
            x += static_cast<u16>(fn_80250398(0x2ec2, 1, 0));
            fn_80250134(fn_8007247C(fn_80056B18(leftPartnerMon)), x, y, width, height, color);
            break;
        }
        case 18: {
            fn_80253EDC(handle, element, 6, &quad);
            u32 color = element->_0c._5 | 0xffffff00;
            s32 x = quad._00[0];
            s32 y = quad._10[0];
            s32 width = quad._00[1] - quad._00[0];
            s32 height = quad._10[2] - quad._10[0];
            fn_8015C308(27, reinterpret_cast<const void *>(Pokemon_GetValue(leftPartnerMon, MON_DATA_LEVEL, NULL)));
            fn_80250134(0x2ec3, x, y - 5, width, height, color);
            break;
        }
        case 19: {
            fn_80253EDC(handle, element, 6, &quad);
            u32 color = element->_0c._5 | 0xffffff00;
            s32 x = quad._00[0];
            s32 y = quad._10[0];
            s32 width = quad._00[1] - quad._00[0];
            s32 height = quad._10[2] - quad._10[0];
            fn_8015C308(27, reinterpret_cast<const void *>(Pokemon_GetValue(leftPartnerMon, MON_DATA_HP, NULL)));
            fn_8015C308(28, reinterpret_cast<const void *>(Pokemon_GetValue(leftPartnerMon, MON_DATA_MAX_HP, NULL)));
            fn_80250134(0x2ec4, x, y - 5, width, height, color);
            break;
        }
        case 33: {
            fn_80253EDC(handle, element, 6, &quad);
            u32 color = element->_0c._5 | 0xffffff00;
            s32 x = 8.0f + quad._00[0];
            s32 y = quad._10[0];
            s32 width = quad._00[1] - quad._00[0];
            s32 height = quad._10[2] - quad._10[0];
            fn_80250220(fn_8007247C(fn_80056B18(rightMon)), x, y, width, height, color);
            width -= static_cast<s16>(static_cast<u16>(fn_80250398(fn_8007247C(fn_80056B18(rightMon)), 1, 0)));
            fn_8015C308(21, fn_800569EC(rightMon));
            fn_80250220(0x2ec2, x, y, width, height, color);
            break;
        }
        case 32: {
            fn_80253EDC(handle, element, 6, &quad);
            u32 color = element->_0c._5 | 0xffffff00;
            s32 x = quad._00[0];
            s32 y = quad._10[0];
            s32 width = quad._00[1] - quad._00[0];
            s32 height = quad._10[2] - quad._10[0];
            fn_8015C308(27, reinterpret_cast<const void *>(Pokemon_GetValue(rightMon, MON_DATA_LEVEL, NULL)));
            fn_80250134(0x2ec3, x, y - 5, width, height, color);
            break;
        }
        case 31: {
            fn_80253EDC(handle, element, 6, &quad);
            u32 color = element->_0c._5 | 0xffffff00;
            s32 x = quad._00[0];
            s32 y = quad._10[0];
            s32 width = quad._00[1] - quad._00[0];
            s32 height = quad._10[2] - quad._10[0];
            fn_8015C308(27, reinterpret_cast<const void *>(Pokemon_GetValue(rightMon, MON_DATA_HP, NULL)));
            fn_8015C308(28, reinterpret_cast<const void *>(Pokemon_GetValue(rightMon, MON_DATA_MAX_HP, NULL)));
            fn_80250134(0x2ec4, x, y - 5, width, height, color);
            break;
        }
        case 45: {
            fn_80253EDC(handle, element, 6, &quad);
            u32 color = element->_0c._5 | 0xffffff00;
            s32 x = 8.0f + quad._00[0];
            s32 y = quad._10[0];
            s32 width = quad._00[1] - quad._00[0];
            s32 height = quad._10[2] - quad._10[0];
            fn_80250220(fn_8007247C(fn_80056B18(rightPartnerMon)), x, y, width, height, color);
            width -= static_cast<s16>(static_cast<u16>(fn_80250398(fn_8007247C(fn_80056B18(rightPartnerMon)), 1, 0)));
            fn_8015C308(21, fn_800569EC(rightPartnerMon));
            fn_80250220(0x2ec2, x, y, width, height, color);
            break;
        }
        case 46: {
            fn_80253EDC(handle, element, 6, &quad);
            u32 color = element->_0c._5 | 0xffffff00;
            s32 x = quad._00[0];
            s32 y = quad._10[0];
            s32 width = quad._00[1] - quad._00[0];
            s32 height = quad._10[2] - quad._10[0];
            fn_8015C308(27, reinterpret_cast<const void *>(Pokemon_GetValue(rightPartnerMon, MON_DATA_LEVEL, NULL)));
            fn_80250134(0x2ec3, x, y - 5, width, height, color);
            break;
        }
        case 47: {
            fn_80253EDC(handle, element, 6, &quad);
            u32 color = element->_0c._5 | 0xffffff00;
            s32 x = quad._00[0];
            s32 y = quad._10[0];
            s32 width = quad._00[1] - quad._00[0];
            s32 height = quad._10[2] - quad._10[0];
            fn_8015C308(27, reinterpret_cast<const void *>(Pokemon_GetValue(rightPartnerMon, MON_DATA_HP, NULL)));
            fn_8015C308(28, reinterpret_cast<const void *>(Pokemon_GetValue(rightPartnerMon, MON_DATA_MAX_HP, NULL)));
            fn_80250134(0x2ec4, x, y - 5, width, height, color);
            break;
        }
        case 2:
            fn_8005AC64(handle,
                        element,
                        id,
                        Pokemon_GetValue(leftMon, MON_DATA_HP, NULL),
                        Pokemon_GetValue(leftMon, MON_DATA_MAX_HP, NULL));
            break;
        case 16:
            fn_8005AC64(handle,
                        element,
                        id,
                        Pokemon_GetValue(leftPartnerMon, MON_DATA_HP, NULL),
                        Pokemon_GetValue(leftPartnerMon, MON_DATA_MAX_HP, NULL));
            break;
        case 30:
            fn_8005AC64(handle,
                        element,
                        id,
                        Pokemon_GetValue(rightMon, MON_DATA_HP, NULL),
                        Pokemon_GetValue(rightMon, MON_DATA_MAX_HP, NULL));
            break;
        case 44:
            fn_8005AC64(handle,
                        element,
                        id,
                        Pokemon_GetValue(rightPartnerMon, MON_DATA_HP, NULL),
                        Pokemon_GetValue(rightPartnerMon, MON_DATA_MAX_HP, NULL));
            break;
    }
}

// TODO First callback of the layout of fn_8006F168: hides it when its animation is over.
void fn_80071CB4(s16 handle) {
    u32 state;
    fn_80253E4C(handle, 1, &state);
    switch (state) {
        case 0:
            if (fn_80253DD0(handle) == 3) {
                fn_80253DF0(handle, 8, 0);
                fn_80253DF0(handle, 1, 3);
                lbl_8063D4D4[1] = -1;
            }
            break;
    }
}

// TODO Second callback of the layout of fn_8006F168: the two lines of text.
void fn_80071D38(s16 handle, Unk8025402C *element) {
    int id;
    void *value;
    Unk80250F18_88 *text;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 2:
            fn_80253E8C(handle, element, 5, &value);
            text = static_cast<Unk80250F18_88 *>(value);
            text->_0 = lbl_8047A600;
            fn_8015C308(0xf, lbl_8047A570[0]);
            fn_802503D8(0x2ed4, &lbl_8047A600[2]);
            lbl_8047A600[0] = 0xffff;
            lbl_8047A600[1] = 0x13;
            text->_4 = GScolor<u8>(0xff, 0xff, 0xff, element->_5);
            text->_9 = 4;
            fn_80253EB4(handle, element, 2, -2);
            break;
        case 3:
            fn_80253E8C(handle, element, 5, &value);
            text = static_cast<Unk80250F18_88 *>(value);
            text->_0 = lbl_8047A650;
            fn_8015C308(0xf, lbl_8047A570[1]);
            fn_802503D8(0x2ed4, &lbl_8047A650[2]);
            lbl_8047A650[0] = 0xffff;
            lbl_8047A650[1] = 0x13;
            text->_4 = GScolor<u8>(0xff, 0xff, 0xff, element->_5);
            text->_9 = 4;
            fn_80253EB4(handle, element, 2, -2);
            break;
    }
}

// TODO Third callback of the layout of fn_8006F168: moves the lines.
void fn_80071EA4(s16 handle, Unk802540F8 *element) {
    int id;
    fn_80253EDC(handle & 0x7fff, element, 3, &id);
    if (handle & 0x8000) {
        switch (id) {
            case 2:
            case 3: fn_80250654(lbl_8063ECAA); break;
        }
    } else {
        switch (id) {
            case 2:
                element->_38[0] += lbl_8063EC88;
                element->_38[1] += lbl_8063EC88;
                element->_38[2] += lbl_8063EC88;
                element->_38[3] += lbl_8063EC88;
                element->_88 |= 1;
                lbl_8063ECAA = fn_80250664();
                if (lbl_8047A600[1] == 0x14) {
                    fn_80250654(0);
                }
                break;
            case 3:
                element->_38[0] += lbl_8063EC88 + lbl_8063EC8C;
                element->_38[1] += lbl_8063EC88 + lbl_8063EC8C;
                element->_38[2] += lbl_8063EC88 + lbl_8063EC8C;
                element->_38[3] += lbl_8063EC88 + lbl_8063EC8C;
                element->_88 |= 1;
                lbl_8063ECAA = fn_80250664();
                if (lbl_8047A650[1] == 0x14) {
                    fn_80250654(0);
                }
                break;
        }
    }
}

// TODO First callback of the layouts of fn_8006F34C: hides them when their animation is over.
void fn_80072034(s16 handle) {
    u32 state;
    fn_80253E4C(handle, 1, &state);
    switch (state) {
        case 0:
            if (fn_80253DD0(handle) == 3) {
                fn_80253DF0(handle, 8, 0);
                fn_80253DF0(handle, 1, 3);
                for (int i = 0; i < 4; i++) {
                    if (handle == lbl_8063D4D8[i]) {
                        lbl_8063D4D8[i] = -1;
                        break;
                    }
                }
            }
            break;
    }
}

// TODO Second callback of the layouts of fn_8006F34C: the texts, and the elements that the kind of message hides.
void fn_800720E8(s16 handle, Unk8025402C *element) {
    int id;
    void *value;
    Unk80250F18_88 *text;
    fn_80253E8C(handle, element, 3, &id);
    int i;
    for (i = 0; i < 4; i++) {
        if (handle == lbl_8063D4D8[i]) {
            break;
        }
    }
    switch (lbl_8063ECA0[i]) {
        case 0:
            switch (id) {
                case 4:
                case 5:
                case 6:
                case 7:
                case 8:
                case 9:
                case 10: fn_80253EB4(handle, element, 1, 0); return;
            }
            break;
        case 1:
            switch (id) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 8:
                case 9:
                case 10: fn_80253EB4(handle, element, 1, 0); return;
            }
            break;
        case 2:
            switch (id) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7: fn_80253EB4(handle, element, 1, 0); return;
            }
            break;
    }
    switch (id) {
        case 0:
        case 4:
        case 8:
            fn_80253E8C(handle, element, 5, &value);
            text = static_cast<Unk80250F18_88 *>(value);
            text->_0 = lbl_8047A6A0[i];
            fn_802503D8(lbl_8063EC90[i], text->_0);
            text->_4.r = element->_2;
            text->_4.g = element->_3;
            text->_4.b = element->_4;
            text->_4.a = element->_5;
            text->_9 = 4;
            fn_80253EB4(handle, element, 2, -2);
            break;
        case 1:
        case 5:
            fn_80253E8C(handle, element, 5, &value);
            text = static_cast<Unk80250F18_88 *>(value);
            text->_0 = lbl_8047A7E0[i];
            fn_802503D8(lbl_8063EC98[i], text->_0);
            text->_4.r = element->_2;
            text->_4.g = element->_3;
            text->_4.b = element->_4;
            text->_4.a = element->_5;
            text->_9 = 4;
            text->_A = 1;
            fn_80253EB4(handle, element, 2, -2);
            break;
        case 2:
        case 3:
        case 6:
        case 7: break;
    }
}

// TODO Third callback of the layouts of fn_8006F34C: moves the elements.
void fn_80072370(s16 handle, Unk802540F8 *element) {
    int id;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 0:
        case 1:
        case 4:
        case 5:
        case 8: {
            int i;
            for (i = 0; i < 4; i++) {
                if (handle == lbl_8063D4D8[i]) {
                    break;
                }
            }
            element->_38[0] += lbl_8047A5F0[i];
            element->_38[1] += lbl_8047A5F0[i];
            element->_38[2] += lbl_8047A5F0[i];
            element->_38[3] += lbl_8047A5F0[i];
            break;
        }
    }
}

// TODO Message of the symbol of a gender. fn_800724AC is the same for the lists of Pokemon.
u32 fn_8007247C(u8 gender) {
    switch (gender) {
        case 0:  return 0x2ecf;
        case 1:  return 0x2ed0;
        default: return 0;
    }
}

// TODO Message of the symbol of a gender in the lists of Pokemon.
u32 fn_800724AC(u8 gender) {
    switch (gender) {
        case 0:  return 0xe8d;
        case 1:  return 0xe90;
        default: return 0;
    }
}

// TODO Draws the name and the gender of a Pokemon.
void fn_800724DC(BoxPokemon *boxMon, Unk80058FD4 *quad, u32 color) {
    s32 x = quad->_00[0];
    s32 y = quad->_10[0];
    s32 width = quad->_00[1] - quad->_00[0];
    s32 height = quad->_10[2] - quad->_10[0];
    fn_8015C308(0xf, fn_8005697C(boxMon));
    fn_80250134(0x3f9, x, y, width, height, color);
    x += static_cast<u16>(fn_80250398(0x3f9, 1, 0));
    fn_80250134(fn_800724AC(fn_80056A5C(boxMon)), x, y, width, height, color);
}

// TODO Draws the level of a Pokemon.
void fn_800725C4(BoxPokemon *boxMon, Unk80058FD4 *quad, u32 color) {
    s32 x = quad->_00[0];
    s32 y = quad->_10[0];
    s32 width = quad->_00[1] - quad->_00[0];
    s32 height = quad->_10[2] - quad->_10[0];
    fn_80250134(0xe93, x, y, width, height, color);
    x += static_cast<u16>(fn_80250398(0xe93, 1, 0));
    fn_8015C308(8, reinterpret_cast<const void *>(BoxPokemon_GetValue(boxMon, MON_DATA_LEVEL, NULL)));
    fn_80250134(0x3ed, x, y, width, height, color);
}

// TODO Starts the introduction of a battle in a colosseum (0x3E8 to 0x3F2), and counts the battle.
void fn_800726AC(u32 arg0, u32 arg1) {
    Unk8015F6E0 *save = fn_8015F6E0();
    lbl_8063D4D0->_000 = 0;
    switch (arg0) {
        case 0x3e8:
        default:    lbl_8063D4D0->_018 = 0; break;
        case 0x3e9: lbl_8063D4D0->_018 = 1; break;
        case 0x3ea: lbl_8063D4D0->_018 = 2; break;
        case 0x3eb: lbl_8063D4D0->_018 = 3; break;
        case 0x3ec: lbl_8063D4D0->_018 = 4; break;
        case 0x3ed: lbl_8063D4D0->_018 = 5; break;
        case 0x3ee: lbl_8063D4D0->_018 = 6; break;
        case 0x3ef: lbl_8063D4D0->_018 = 7; break;
        case 0x3f0: lbl_8063D4D0->_018 = 8; break;
        case 0x3f1: lbl_8063D4D0->_018 = 9; break;
        case 0x3f2: lbl_8063D4D0->_018 = 10; break;
    }
    lbl_8063D4D0->_01c = arg1;
    if (lbl_8063D4D0->_030->_000c != 4 && lbl_8063D4D0->_030->_000c != 3) {
        if (fn_80162A90(10) != 999999) {
            fn_80162940(10, fn_80162A90(10) + 1, TRUE);
            save->_00010._a0 = fn_80162A90(10);
        }
        switch (lbl_8063D4D0->_030->_000c) {
            case 0:
                if (fn_80162A90(11) != 999999) {
                    fn_80162940(11, fn_80162A90(11) + 1, TRUE);
                }
                break;
            case 1:
                if (fn_80162A90(12) != 999999) {
                    fn_80162940(12, fn_80162A90(12) + 1, TRUE);
                }
                break;
        }
    }
    fn_80253F6C(fn_80073EB8, NULL, lbl_8063D4D0->_3fc[0]);
}

// TODO Returns whether the task of fn_800726AC is over.
BOOL fn_800728C4() {
    return lbl_8063D4D0->_000 == 3;
}

// TODO Starts the task that shows message 0x2EDD with a number.
void fn_800728DC(u32 arg0) {
    lbl_8063D4D0->_004 = 0;
    lbl_8063D4D0->_020 = arg0;
    fn_80253F6C(fn_800740BC, NULL, lbl_8063D4D0->_3fc[1]);
}

// TODO Returns whether the task of fn_800728DC is over.
BOOL fn_80072908() {
    return lbl_8063D4D0->_004 == 2;
}

// TODO Starts the task that shows message 0x5217.
void fn_80072920() {
    lbl_8063D4D0->_014 = 0;
    fn_80253F6C(fn_800741F8, NULL, lbl_8063D4D0->_3fc[5]);
}

// TODO Returns whether the task of fn_80072920 is over.
BOOL fn_80072944() {
    return lbl_8063D4D0->_014 == 2;
}

// TODO Starts the task that shows the result of a battle, and copies the Pokemon of the teams back.
void fn_8007295C(u32 arg0) {
    u32 i;
    lbl_8063D4D0->_008 = 0;
    lbl_8063D4D0->_028 = arg0;
    if (lbl_8063D4D0->_030->_000c == 2 && arg0 != 2) {
        if (lbl_8063D4D0->_030->_0004_23) {
            lbl_8063D4D0->_030->_001c[50 + lbl_8063D4D0->_030->_0004_27_24] = arg0;
            lbl_8063D4D0->_030->_0004_27_24++;
        }
        lbl_8063D4D0->_028 = 3;
    }
    if (lbl_8063D4D0->_030->_000c == 1 && lbl_8063D4D0->_030->_001b == 2 && arg0 != 2) {
        lbl_8063D4D0->_028 = 3;
    }
    fn_80062494(FALSE);
    if (lbl_8063D4D0->_030->_0014 != 3) {
        if (lbl_8063D4D0->_030->_0014 != 11) {
            Unk8011C974 *state = fn_8011C974();
            for (i = 0; i < 6; i++) {
                for (u32 j = 0; j < 6; j++) {
                    u32 personality = BoxPokemon_GetValue(state->_044c[0]._1fc[j].boxMon(), MON_DATA_PERSONALITY, NULL);
                    if (personality == Pokemon_GetValue(lbl_80478408._004[0][i], MON_DATA_PERSONALITY, NULL)) {
                        Pokemon_FromBoxPokemon(state->_044c[0]._1fc[j].boxMon(),
                                               lbl_8063D4D0->_030->_575c[0]._004[i].mon());
                        break;
                    }
                }
                for (u32 j = 0; j < 6; j++) {
                    u32 personality = BoxPokemon_GetValue(state->_1224[0]._1fc[j].boxMon(), MON_DATA_PERSONALITY, NULL);
                    if (personality == Pokemon_GetValue(lbl_80478408._004[1][i], MON_DATA_PERSONALITY, NULL)) {
                        Pokemon_FromBoxPokemon(state->_1224[0]._1fc[j].boxMon(),
                                               lbl_8063D4D0->_030->_61b4[0]._004[i].mon());
                        break;
                    }
                }
                for (u32 j = 0; j < 6; j++) {
                    u32 personality = BoxPokemon_GetValue(state->_044c[1]._1fc[j].boxMon(), MON_DATA_PERSONALITY, NULL);
                    if (personality == Pokemon_GetValue(lbl_80478408._004[2][i], MON_DATA_PERSONALITY, NULL)) {
                        Pokemon_FromBoxPokemon(state->_044c[1]._1fc[j].boxMon(),
                                               lbl_8063D4D0->_030->_575c[1]._004[i].mon());
                        break;
                    }
                }
                for (u32 j = 0; j < 6; j++) {
                    u32 personality = BoxPokemon_GetValue(state->_1224[1]._1fc[j].boxMon(), MON_DATA_PERSONALITY, NULL);
                    if (personality == Pokemon_GetValue(lbl_80478408._004[3][i], MON_DATA_PERSONALITY, NULL)) {
                        Pokemon_FromBoxPokemon(state->_1224[1]._1fc[j].boxMon(),
                                               lbl_8063D4D0->_030->_61b4[1]._004[i].mon());
                        break;
                    }
                }
            }
        } else {
            if (lbl_8063D4D0->_030->_0016 == 1) {
                for (i = 0; i < 6; i++) {
                    Unk8011C974_575C_004 &slot = lbl_8063D4D0->_030->_575c[0]._004[i];
                    memset(&slot, 0, Pokemon_GetStructSize());
                    Pokemon_FromBoxPokemon(lbl_8063D4D0->_030->_1ffc[0]._1fc[i].boxMon(), slot.mon());
                }
            }
            for (i = 0; i < 6; i++) {
                Pokemon *mon = lbl_80478408._004[0][i];
                if (fn_80056C4C(mon)) {
                    fn_8015097C(mon);
                }
            }
        }
    }
    fn_80253F6C(fn_80074334, fn_800745D8, lbl_8063D4D0->_3fc[2]);
}

// TODO Returns whether the task of fn_8007295C is over.
BOOL fn_80072CD8() {
    return lbl_8063D4D0->_008 == 2;
}

static inline void copyMon(Unk8011C974_575C_004 &dest, Pokemon *source) {
    Unk80062A7C *mon = reinterpret_cast<Unk80062A7C *>(source);
    reinterpret_cast<Unk80062A7C *>(&dest)->_00 = mon->_00;
    reinterpret_cast<Unk80062A7C *>(&dest)->_88 = mon->_88;
}

// TODO Keeps the Pokemon of a round, and starts the task that shows the results of the rounds.
void fn_80072CF0(u32 arg0) {
    fn_80062494(FALSE);
    if (lbl_8063D4D0->_030->_0008 == 2) {
        switch (lbl_8063D4D0->_030->_0018) {
            case 1:
                copyMon(lbl_8063D4D0->_030->_575c[0]._004[0], lbl_80478408._004[0][0]);
                copyMon(lbl_8063D4D0->_030->_61b4[0]._004[0], lbl_80478408._004[1][0]);
                break;
            case 2:
                copyMon(lbl_8063D4D0->_030->_575c[0]._004[1], lbl_80478408._004[0][0]);
                copyMon(lbl_8063D4D0->_030->_61b4[0]._004[1], lbl_80478408._004[1][0]);
                break;
            case 3:
                copyMon(lbl_8063D4D0->_030->_575c[0]._004[2], lbl_80478408._004[0][0]);
                copyMon(lbl_8063D4D0->_030->_61b4[0]._004[2], lbl_80478408._004[1][0]);
                break;
            case 4:
                copyMon(lbl_8063D4D0->_030->_575c[0]._004[3], lbl_80478408._004[0][0]);
                copyMon(lbl_8063D4D0->_030->_61b4[0]._004[3], lbl_80478408._004[1][0]);
                break;
            case 5:
                copyMon(lbl_8063D4D0->_030->_575c[0]._004[4], lbl_80478408._004[0][0]);
                copyMon(lbl_8063D4D0->_030->_61b4[0]._004[4], lbl_80478408._004[1][0]);
                break;
        }
    } else {
        switch (lbl_8063D4D0->_030->_0018) {
            case 1:
                copyMon(lbl_8063D4D0->_030->_575c[0]._004[0], lbl_80478408._004[0][0]);
                copyMon(lbl_8063D4D0->_030->_61b4[0]._004[0], lbl_80478408._004[1][0]);
                copyMon(lbl_8063D4D0->_030->_575c[0]._004[1], lbl_80478408._004[0][1]);
                copyMon(lbl_8063D4D0->_030->_61b4[0]._004[1], lbl_80478408._004[1][1]);
                break;
            case 2:
                copyMon(lbl_8063D4D0->_030->_575c[0]._004[2], lbl_80478408._004[0][0]);
                copyMon(lbl_8063D4D0->_030->_61b4[0]._004[2], lbl_80478408._004[1][0]);
                copyMon(lbl_8063D4D0->_030->_575c[0]._004[3], lbl_80478408._004[0][1]);
                copyMon(lbl_8063D4D0->_030->_61b4[0]._004[3], lbl_80478408._004[1][1]);
                break;
            case 3:
                copyMon(lbl_8063D4D0->_030->_575c[0]._004[4], lbl_80478408._004[0][0]);
                copyMon(lbl_8063D4D0->_030->_61b4[0]._004[4], lbl_80478408._004[1][0]);
                copyMon(lbl_8063D4D0->_030->_575c[0]._004[5], lbl_80478408._004[0][1]);
                copyMon(lbl_8063D4D0->_030->_61b4[0]._004[5], lbl_80478408._004[1][1]);
                break;
        }
    }
    lbl_8063D4D0->_00c = 0;
    lbl_8063D4D0->_52a = 0;
    lbl_8063D4D0->_028 = arg0;
    lbl_8063D4D0->_030 = fn_8011C974();
    for (int i = 0; i < 6; i++) {
        lbl_8063D4D0->_538[i] = lbl_8063D4D0->_030->_1ffc[0]._1fc[i].boxMon();
        lbl_8063D4D0->_550[i] = lbl_8063D4D0->_030->_2dd4[0]._1fc[i].boxMon();
    }
    fn_80253F6C(fn_800745DC, fn_800753F4, lbl_8063D4D0->_3fc[3]);
}

// TODO Result of the task of fn_80072CF0: 0xFF while it runs, 0x80 to start another round, or the result of the match.
u8 fn_80073618() {
    switch (lbl_8063D4D0->_00c) {
        case 4: return 0x80;
        case 5:
            switch (lbl_8063D4D0->_52a) {
                case 1:  return 0;
                case 2:  return 1;
                default: return 2;
            }
        default: return 0xff;
    }
}

// TODO Role; called by fn_8002DE7C, the commands of the battle windows.
BOOL fn_8007367C() {
    if (fn_80162A90(0x199) == 5 && lbl_8063D4D0->_010 == 0x1f) {
        return TRUE;
    }
    return FALSE;
}

// TODO Role; called by fn_8002DE7C, the commands of the battle windows.
u8 fn_800736C4() {
    if (lbl_8063D4D0->_030->_0000_27 && lbl_8063D4D0->_030->_0010 == 0x3f1) {
        if (fn_80162A90(0x39) == 0) {
            return 1;
        }
        if (lbl_8063D4D0->_030->_0014 == 13 && (lbl_8063D4D0->_030->_0145 == 3 || lbl_8063D4D0->_030->_0145 == 7)) {
            return 2;
        }
    }
    return 0;
}

// TODO Starts the task that follows a battle.
void fn_8007374C(u32 arg0) {
    lbl_8063D4D0->_028 = arg0;
    lbl_8063D4D0->_030 = fn_8011C974();
    if (lbl_8063D4D0->_030->_000c == 4) {
        lbl_8063D4D0->_010 = 0x1d;
        lbl_8063D4D0->_3f9 = 1;
        lbl_8063D4D0->_030->_001c[0] = arg0;
        fn_80253F6C(fn_800753F8, fn_80077A5C, lbl_8063D4D0->_3fc[4]);
    } else if (lbl_8063D4D0->_030->_000c == 3) {
        lbl_8063D4D0->_010 = 0;
        lbl_8063D4D0->_030->_001c[0] = arg0;
        lbl_8063D4D0->_568[0]._6 = 0;
        lbl_8063D4D0->_568[0]._7 = 0;
        lbl_8063D4D0->_568[1]._6 = 0;
        lbl_8063D4D0->_568[1]._7 = 0;
        memset(lbl_8063D4D0->_580, 0, sizeof(lbl_8063D4D0->_580));
        fn_80253F6C(fn_800753F8, fn_80077A5C, lbl_8063D4D0->_3fc[4]);
    } else if (lbl_8063D4D0->_030->_000c == 2) {
        lbl_8063D4D0->_030->_001c[0] = arg0;
        lbl_8063D4D0->_010 = 0;
        fn_80253F6C(fn_800753F8, fn_80077A5C, lbl_8063D4D0->_3fc[4]);
    } else if (lbl_8063D4D0->_028 == 0x80) {
        lbl_8063D4D0->_010 = 0;
        fn_80253F6C(fn_800753F8, NULL, lbl_8063D4D0->_3fc[4]);
    } else if (lbl_8063D4D0->_030->_000c == 1) {
        lbl_8063D4D0->_010 = 0;
        lbl_8063D4D0->_3f9 = 1;
        fn_80253F6C(fn_800753F8, fn_80077A5C, lbl_8063D4D0->_3fc[4]);
    } else {
        fn_800738F4();
    }
}

// TODO Chooses the first step of the task of fn_8007374C for a battle in a colosseum, from its result.
void fn_800738F4() {
    lbl_8063D4D0->_030->_001c[lbl_8063D4D0->_030->_0016 - 1] = lbl_8063D4D0->_028 & 0x7f;
    switch (lbl_8063D4D0->_028 & 0x7f) {
        case 0:
        case 3:
        default:
            lbl_8063D4D0->_010 = 0;
            if (lbl_8063D4D0->_030->_000c == 0) {
                if (lbl_8063D4D0->_030->_0000_27 || lbl_8063D4D0->_030->_0014 == 11) {
                    break;
                }
                BOOL isPerfect = TRUE;
                if (lbl_8063D4D0->_030->_0014 == 3) {
                    int roundCount = lbl_8063D4D0->_528;
                    for (int i = 0; i < roundCount; i++) {
                        if (lbl_8063D4D0->_030->_0080[i] == 1) {
                            isPerfect = FALSE;
                            break;
                        }
                    }
                    if (isPerfect) {
                        u8 count = roundCount * 2;
                        if (lbl_8063D4D0->_030->_0008 == 2) {
                            count = roundCount;
                        }
                        for (u8 i = 0; i < count; i++) {
                            if (Pokemon_GetValue(lbl_8063D4D0->_030->_575c[0]._004[i].mon(), MON_DATA_HP, NULL) == 0) {
                                isPerfect = FALSE;
                                break;
                            }
                        }
                    }
                } else {
                    for (u32 i = 0; i < 6; i++) {
                        Pokemon *mon = lbl_80478408._004[0][i];
                        if (fn_80056C4C(mon) && Pokemon_GetValue(mon, MON_DATA_HP, NULL) == 0) {
                            isPerfect = FALSE;
                            break;
                        }
                    }
                }
                if (isPerfect && lbl_8063D4D0->_030->_001a != 7) {
                    lbl_8063D4D0->_030->_001a++;
                }
            }
            if (lbl_8063D4D0->_030->_0014 == 8) {
                lbl_8063D4D0->_030->_001c[40 + lbl_8063D4D0->_030->_0016 - 1] = 0;
                u8 count = 0;
                for (u32 i = 0; i < 6; i++) {
                    Pokemon *mon = lbl_80478408._004[0][i];
                    if (fn_80056C4C(mon) && Pokemon_GetValue(mon, MON_DATA_HP, NULL) != 0) {
                        count++;
                    }
                }
                lbl_8063D4D0->_030->_001c[30 + lbl_8063D4D0->_030->_0016 - 1] = count;
            }
            break;
        case 1:
            if (lbl_8063D4D0->_030->_0014 == 8) {
                lbl_8063D4D0->_030->_001c[30 + lbl_8063D4D0->_030->_0016 - 1] = 0;
                u8 count = 0;
                for (u32 i = 0; i < 6; i++) {
                    Pokemon *mon = lbl_80478408._004[1][i];
                    if (fn_80056C4C(mon) && Pokemon_GetValue(mon, MON_DATA_HP, NULL) != 0) {
                        count++;
                    }
                }
                lbl_8063D4D0->_030->_001c[40 + lbl_8063D4D0->_030->_0016 - 1] = count;
            }
            if (!lbl_8063D4D0->_030->_0000_27) {
                if (lbl_8063D4D0->_030->_0014 == 5 && !lbl_8063D4D0->_030->_0000_27) {
                    lbl_8063D4D0->_010 = 0x1d;
                    fn_8007C3DC(FALSE);
                    fn_801332E8(2);
                    break;
                } else if (lbl_8063D4D0->_030->_0014 == 8) {
                    lbl_8063D4D0->_010 = 0;
                    break;
                }
            }
            if (lbl_8063D4D0->_030->_0014 == 11 || lbl_8063D4D0->_030->_0014 == 13 || lbl_8063D4D0->_030->_001a == 0) {
                lbl_8063D4D0->_010 = 0x1d;
                fn_8007C3DC(FALSE);
                fn_801332E8(2);
            } else {
                lbl_8063D4D0->_010 = 0x17;
            }
            break;
        case 2:
            if (!lbl_8063D4D0->_030->_0000_27) {
                if (lbl_8063D4D0->_030->_0014 == 5) {
                    lbl_8063D4D0->_010 = 0;
                    lbl_8063D4D0->_030->_0004_20 = TRUE;
                    break;
                } else if (lbl_8063D4D0->_030->_0014 == 8) {
                    lbl_8063D4D0->_010 = 0;
                    break;
                }
            }
            if (lbl_8063D4D0->_030->_0014 == 11 || lbl_8063D4D0->_030->_0014 == 13 || lbl_8063D4D0->_030->_001a == 0) {
                lbl_8063D4D0->_010 = 0x1d;
                fn_8007C3DC(FALSE);
                fn_801332E8(2);
            } else {
                lbl_8063D4D0->_010 = 0x17;
            }
            break;
    }
    if (lbl_8063D4D0->_030->_0000_27 && lbl_8063D4D0->_010 == 0) {
        lbl_8063D4D0->_010 = 0x21;
        fn_8007C3DC(TRUE);
        fn_801332E8(1);
        if (lbl_8063D4D0->_030->_0010 == 0x3f1) {
            if (fn_80162A90(0x39) == 0) {
                fn_801332E8(5);
            } else if (lbl_8063D4D0->_030->_0014 == 13 &&
                       (lbl_8063D4D0->_030->_0145 == 3 || lbl_8063D4D0->_030->_0145 == 7)) {
                fn_801332E8(5);
            }
        }
        if (lbl_8063D4D0->_030->_0010 == 0x3ef && lbl_8063D4D0->_030->_0014 == 11) {
            fn_801332E8(6);
        }
    }
    lbl_8063D4D0->_3f9 = 1;
    fn_80253F6C(fn_800753F8, fn_80077A5C, lbl_8063D4D0->_3fc[4]);
}

// TODO Sets the line that a trainer says, with the name of the Pokemon for lines 2 and 3.
void fn_80073DFC(s32 index, s32 arg1, const u16 *name) {
    lbl_8063D4D0->_420[index] = arg1;
    lbl_8063D4D0->_430[index][0] = 0;
    if (name != NULL && arg1 < 4 && arg1 >= 2) {
        for (u16 i = 0;; i++) {
            lbl_8063D4D0->_430[index][i] = *name;
            if (lbl_8063D4D0->_430[index][i] == 0) {
                break;
            }
            name++;
            if (lbl_8063D4D0->_430[index][i] == 0xffff && *name == 0xffff) {
                lbl_8063D4D0->_430[index][i] = 0;
                break;
            }
        }
    }
}

// TODO Removes the line that fn_80073DFC set.
void fn_80073EA0(u32 index) {
    lbl_8063D4D0->_420[index] = -1;
}

/* 0x8040C8B0 */ static u16 lbl_8040C8B0[12] = {
    0x29c6,
    0x29c7,
    0x29c8,
    0x29c9,
    0x29ca,
    0x29cb,
    0x29cc,
    0x29ce,
    0x29cd,
    0x29cf,
    0x29d0,
};
/* 0x8040C8C8 */ static u16 lbl_8040C8C8[20] = {
    0x29e6, 0x29e7, 0x29e8, 0x29e9, 0x29ea, 0x29eb, 0x29ec, 0x29ed, 0x29ee, 0x29ef,
    0x29f0, 0x29f1, 0x29f2, 0x29f3, 0x29f4, 0x29f4, 0x29f4, 0x29f4, 0x29f4, 0x29f4,
};

// TODO Task of fn_800726AC.
void fn_80073EB8(f32 deltaTime) {
    switch (lbl_8063D4D0->_000) {
        case 0:
            memset(lbl_8063D4D0->_034, 0, sizeof(lbl_8063D4D0->_034));
            memset(lbl_8063D4D0->_084, 0, sizeof(lbl_8063D4D0->_084));
            fn_802503D8(lbl_8040C8B0[lbl_8063D4D0->_018], lbl_8063D4D0->_034);
            switch (lbl_8063D4D0->_030->_000c) {
                case 1:  fn_802503D8(0x29f4, lbl_8063D4D0->_084); break;
                case 3:  fn_802503D8(0x29f6, lbl_8063D4D0->_084); break;
                case 2:  fn_802503D8(0x29f5, lbl_8063D4D0->_084); break;
                default: fn_802503D8(lbl_8040C8C8[lbl_8063D4D0->_030->_0014], lbl_8063D4D0->_084); break;
            }
            lbl_8063D4D0->_000++;
            lbl_8063D4D0->_41c = 40;
            break;
        case 1:
            lbl_8063D4D0->_41c--;
            if (lbl_8063D4D0->_41c == 0) {
                fn_80253DF0(lbl_8040C6B4[14], 8, 1);
                fn_80253DB0(lbl_8040C6B4[14], 0, 0);
                fn_80253DF0(lbl_8040C6B4[15], 8, 1);
                fn_80253DB0(lbl_8040C6B4[15], 0, 0);
                lbl_8063D4D0->_000++;
            }
            break;
        case 2:
            if (fn_80253DD0(lbl_8040C6B4[14]) == 3) {
                fn_80253DF0(lbl_8040C6B4[14], 8, 0);
                fn_80253DF0(lbl_8040C6B4[15], 8, 0);
                lbl_8063D4D0->_000++;
            }
            break;
        case 3: fn_80253F6C(NULL, NULL, lbl_8063D4D0->_3fc[0]); break;
    }
}

// TODO Task of fn_800728DC.
void fn_800740BC(f32 deltaTime) {
    switch (lbl_8063D4D0->_004) {
        case 0:
            memset(lbl_8063D4D0->_124, 0, sizeof(lbl_8063D4D0->_124));
            fn_8015C308(0x17, reinterpret_cast<const void *>(lbl_8063D4D0->_020));
            fn_802503D8(0x2edd, lbl_8063D4D0->_124);
            fn_80253DF0(lbl_8040C6B4[11], 8, 1);
            fn_80253DB0(lbl_8040C6B4[11], 0, 0);
            fn_80253DF0(lbl_8040C6B4[15], 8, 1);
            fn_80253DB0(lbl_8040C6B4[15], 0, 0);
            lbl_8063D4D0->_004++;
            break;
        case 1:
            if (fn_80253DD0(lbl_8040C6B4[11]) == 3) {
                fn_80253DF0(lbl_8040C6B4[11], 8, 0);
                fn_80253DF0(lbl_8040C6B4[15], 8, 0);
                lbl_8063D4D0->_004++;
            }
            break;
        case 2: fn_80253F6C(NULL, NULL, lbl_8063D4D0->_3fc[1]); break;
    }
}

// TODO Task of fn_80072920.
void fn_800741F8(f32 deltaTime) {
    switch (lbl_8063D4D0->_014) {
        case 0:
            memset(lbl_8063D4D0->_174, 0, sizeof(lbl_8063D4D0->_174));
            fn_802503D8(0x5217, lbl_8063D4D0->_174);
            fn_80253DF0(lbl_8040C6B4[16], 8, 1);
            fn_80253DB0(lbl_8040C6B4[16], 0, 0);
            fn_80253DF0(lbl_8040C6B4[15], 8, 1);
            fn_80253DB0(lbl_8040C6B4[15], 0, 0);
            fn_8000B170(0x247, 0, 1.0f);
            lbl_8063D4D0->_014++;
            break;
        case 1:
            if (fn_80253DD0(lbl_8040C6B4[16]) == 3) {
                fn_80253DF0(lbl_8040C6B4[16], 8, 0);
                fn_80253DF0(lbl_8040C6B4[15], 8, 0);
                lbl_8063D4D0->_014++;
            }
            break;
        case 2: fn_80253F6C(NULL, NULL, lbl_8063D4D0->_3fc[5]); break;
    }
}

// TODO Task of fn_8007295C.
void fn_80074334(f32 deltaTime) {
    switch (lbl_8063D4D0->_008) {
        case 0:
            memset(lbl_8063D4D0->_0d4, 0, sizeof(lbl_8063D4D0->_0d4));
            fn_802503D8(lbl_8063D4E8[lbl_8063D4D0->_028 & 0x7f], lbl_8063D4D0->_0d4);
            switch (lbl_8063D4D0->_028) {
                case 0:
                default:
                    fn_80253DF0(lbl_8040C6B4[10], 8, 1);
                    fn_80253DB0(lbl_8040C6B4[10], 0, 0);
                    fn_80253DF0(lbl_8040C6B4[15], 8, 1);
                    fn_80253DB0(lbl_8040C6B4[15], 0, 0);
                    break;
                case 1:
                    fn_80253DF0(lbl_8040C6B4[9], 8, 1);
                    fn_80253DB0(lbl_8040C6B4[9], 0, 0);
                    fn_80253DF0(lbl_8040C6B4[12], 8, 1);
                    fn_80253DB0(lbl_8040C6B4[12], 0, 0);
                    break;
                case 2:
                    fn_80253DF0(lbl_8040C6B4[10], 8, 1);
                    fn_80253DB0(lbl_8040C6B4[10], 0, 0);
                    fn_80253DF0(lbl_8040C6B4[13], 8, 1);
                    fn_80253DB0(lbl_8040C6B4[13], 0, 0);
                    break;
            }
            lbl_8063D4D0->_008++;
            break;
        case 1:
            switch (lbl_8063D4D0->_028) {
                case 0:
                default:
                    if (fn_80253DD0(lbl_8040C6B4[10]) == 3) {
                        lbl_8063D4D0->_008++;
                    }
                    break;
                case 1:
                    if (fn_80253DD0(lbl_8040C6B4[9]) == 3) {
                        lbl_8063D4D0->_008++;
                    }
                    break;
                case 2:
                    if (fn_80253DD0(lbl_8040C6B4[10]) == 3) {
                        lbl_8063D4D0->_008++;
                    }
                    break;
            }
            break;
        default:
            fn_80253DF0(lbl_8040C6B4[9], 8, 0);
            fn_80253DF0(lbl_8040C6B4[10], 8, 0);
            fn_80253DF0(lbl_8040C6B4[12], 8, 0);
            fn_80253DF0(lbl_8040C6B4[13], 8, 0);
            fn_80253DF0(lbl_8040C6B4[15], 8, 0);
            fn_80253F6C(NULL, NULL, lbl_8063D4D0->_3fc[2]);
            break;
    }
}

// TODO Second function of the task of fn_8007295C.
void fn_800745D8() {}

static inline void copyBoxMon(Unk80058EA0_1FC &dest, BoxPokemon *source) {
    dest._00 = *reinterpret_cast<Unk80058EA0_1FC_00 *>(source);
}

// TODO Task of fn_80072CF0.
void fn_800745DC(f32 deltaTime) {
    if (lbl_8063D4D0->_030->_0008 == 2) {
        switch (lbl_8063D4D0->_00c) {
            case 0:
                fn_80253DF0(lbl_8040C6B4[0], 8, 1);
                fn_80253DB0(lbl_8040C6B4[0], 2, 0);
                lbl_8063D4D0->_030->_0080[lbl_8063D4D0->_030->_0018 - 1] = lbl_8063D4D0->_028 & 0x7f;
                lbl_8063D4D0->_00c++;
                break;
            case 1:
                if (fn_80253DD0(lbl_8040C6B4[0]) == 3) {
                    lbl_8063D4D0->_00c++;
                    lbl_8063D4D0->_02c = 120;
                }
                break;
            case 2:
                if (lbl_8063D4D0->_02c != 0) {
                    lbl_8063D4D0->_02c--;
                } else {
                    fn_80253DB0(lbl_8040C6B4[0], 1, 0);
                    lbl_8063D4D0->_00c++;
                }
                break;
            case 3:
                if (fn_80253DD0(lbl_8040C6B4[0]) == 3) {
                    u8 winCount = 0;
                    u8 lossCount = 0;
                    fn_80253DF0(lbl_8040C6B4[0], 8, 0);
                    for (u8 i = 0; i < lbl_8063D4D0->_030->_0018; i++) {
                        switch (lbl_8063D4D0->_030->_0080[i]) {
                            case 0:
                            case 3: winCount++; break;
                            case 1: lossCount++; break;
                            case 2: break;
                        }
                    }
                    lbl_8063D4D0->_528 = lbl_8063D4D0->_030->_0018;
                    if (lbl_8063D4D0->_030->_0018 == 5 && winCount == lossCount) {
                        f32 ratios[2];
                        lbl_8063D4D0->_028 = 2;
                        lbl_8063D4D0->_52a = 3;
                        ratios[0] = 0.0f;
                        ratios[1] = 0.0f;
                        for (u8 i = 0; i < 5; i++) {
                            f32 hp = Pokemon_GetValue(lbl_8063D4D0->_030->_575c[0]._004[i].mon(), MON_DATA_HP, NULL);
                            f32 maxHp =
                                Pokemon_GetValue(lbl_8063D4D0->_030->_575c[0]._004[i].mon(), MON_DATA_MAX_HP, NULL);
                            if ((int)hp != 0 && (int)maxHp != 0) {
                                ratios[0] += hp / maxHp;
                            }
                            hp = Pokemon_GetValue(lbl_8063D4D0->_030->_61b4[0]._004[i].mon(), MON_DATA_HP, NULL);
                            maxHp = Pokemon_GetValue(lbl_8063D4D0->_030->_61b4[0]._004[i].mon(), MON_DATA_MAX_HP, NULL);
                            if ((int)hp != 0 && (int)maxHp != 0) {
                                ratios[1] += hp / maxHp;
                            }
                        }
                        if (ratios[0] > ratios[1]) {
                            lbl_8063D4D0->_028 = 0;
                            lbl_8063D4D0->_52a = 1;
                        }
                        if (ratios[0] < ratios[1]) {
                            lbl_8063D4D0->_028 = 1;
                            lbl_8063D4D0->_52a = 2;
                        }
                    }
                    if (winCount == 3) {
                        lbl_8063D4D0->_028 = 0;
                        lbl_8063D4D0->_52a = 1;
                        lbl_8063D4D0->_030->_0018 = 5;
                    }
                    if (lossCount == 3) {
                        lbl_8063D4D0->_028 = 1;
                        lbl_8063D4D0->_52a = 2;
                        lbl_8063D4D0->_030->_0018 = 5;
                    }
                    if (lbl_8063D4D0->_030->_0018 == 4 && __abs(winCount - lossCount) > 1) {
                        lbl_8063D4D0->_030->_0018 = 5;
                    }
                    if (lbl_8063D4D0->_030->_0018 == 5) {
                        if (winCount > lossCount) {
                            lbl_8063D4D0->_028 = 0;
                            lbl_8063D4D0->_52a = 1;
                        }
                        if (winCount < lossCount) {
                            lbl_8063D4D0->_028 = 1;
                            lbl_8063D4D0->_52a = 2;
                        }
                        fn_80253F6C(NULL, NULL, lbl_8063D4D0->_3fc[3]);
                        copyBoxMon(lbl_8063D4D0->_030->_044c[0]._1fc[0], lbl_8063D4D0->_538[0]);
                        copyBoxMon(lbl_8063D4D0->_030->_1224[0]._1fc[0], lbl_8063D4D0->_550[0]);
                        lbl_8063D4D0->_030->_0018 = 1;
                        lbl_8063D4D0->_00c++;
                        lbl_8063D4D0->_00c++;
                    } else {
                        copyBoxMon(lbl_8063D4D0->_030->_044c[0]._1fc[0], lbl_8063D4D0->_538[lbl_8063D4D0->_030->_0018]);
                        copyBoxMon(lbl_8063D4D0->_030->_1224[0]._1fc[0], lbl_8063D4D0->_550[lbl_8063D4D0->_030->_0018]);
                        lbl_8063D4D0->_00c++;
                        lbl_8063D4D0->_030->_0018++;
                    }
                    lbl_8063D4D0->_030->_0019 = 1;
                    for (u16 i = 1; i < 6; i++) {
                        memset(&lbl_8063D4D0->_030->_044c[0]._1fc[i]._00, 0, sizeof(Unk80058EA0_1FC_00));
                        lbl_8063D4D0->_030->_044c[0]._1fc[i]._8a_7 = 0;
                        memset(&lbl_8063D4D0->_030->_1224[0]._1fc[i]._00, 0, sizeof(Unk80058EA0_1FC_00));
                        lbl_8063D4D0->_030->_1224[0]._1fc[i]._8a_7 = 0;
                    }
                }
                break;
            case 4: fn_80253F6C(NULL, NULL, lbl_8063D4D0->_3fc[3]); break;
            case 5: break;
        }
    } else {
        switch (lbl_8063D4D0->_00c) {
            case 0:
                fn_80253DF0(lbl_8040C6B4[1], 8, 1);
                fn_80253DB0(lbl_8040C6B4[1], 2, 0);
                lbl_8063D4D0->_030->_0080[lbl_8063D4D0->_030->_0018 - 1] = lbl_8063D4D0->_028 & 0x7f;
                lbl_8063D4D0->_00c++;
                break;
            case 1:
                if (fn_80253DD0(lbl_8040C6B4[1]) == 3) {
                    lbl_8063D4D0->_00c++;
                    lbl_8063D4D0->_02c = 120;
                }
                break;
            case 2:
                if (lbl_8063D4D0->_02c != 0) {
                    lbl_8063D4D0->_02c--;
                } else {
                    fn_80253DB0(lbl_8040C6B4[1], 1, 0);
                    lbl_8063D4D0->_00c++;
                }
                break;
            case 3:
                if (fn_80253DD0(lbl_8040C6B4[1]) == 3) {
                    u8 winCount = 0;
                    u8 lossCount = 0;
                    fn_80253DF0(lbl_8040C6B4[1], 8, 0);
                    lbl_8063D4D0->_528 = lbl_8063D4D0->_030->_0018;
                    for (u8 i = 0; i < lbl_8063D4D0->_030->_0018; i++) {
                        switch (lbl_8063D4D0->_030->_0080[i]) {
                            case 0:
                            case 3: winCount++; break;
                            case 1: lossCount++; break;
                            case 2: break;
                        }
                    }
                    if (lbl_8063D4D0->_030->_0018 == 3 && winCount == lossCount) {
                        f32 ratios[2];
                        lbl_8063D4D0->_028 = 2;
                        lbl_8063D4D0->_52a = 3;
                        ratios[0] = 0.0f;
                        ratios[1] = 0.0f;
                        for (u8 i = 0; i < 6; i++) {
                            f32 hp = Pokemon_GetValue(lbl_8063D4D0->_030->_575c[0]._004[i].mon(), MON_DATA_HP, NULL);
                            f32 maxHp =
                                Pokemon_GetValue(lbl_8063D4D0->_030->_575c[0]._004[i].mon(), MON_DATA_MAX_HP, NULL);
                            if ((int)hp != 0 && (int)maxHp != 0) {
                                ratios[0] += hp / maxHp;
                            }
                            hp = Pokemon_GetValue(lbl_8063D4D0->_030->_61b4[0]._004[i].mon(), MON_DATA_HP, NULL);
                            maxHp = Pokemon_GetValue(lbl_8063D4D0->_030->_61b4[0]._004[i].mon(), MON_DATA_MAX_HP, NULL);
                            if ((int)hp != 0 && (int)maxHp != 0) {
                                ratios[1] += hp / maxHp;
                            }
                        }
                        if (ratios[0] > ratios[1]) {
                            lbl_8063D4D0->_028 = 0;
                            lbl_8063D4D0->_52a = 1;
                        }
                        if (ratios[0] < ratios[1]) {
                            lbl_8063D4D0->_028 = 1;
                            lbl_8063D4D0->_52a = 2;
                        }
                    }
                    if (winCount == 2) {
                        lbl_8063D4D0->_028 = 0;
                        lbl_8063D4D0->_52a = 1;
                        lbl_8063D4D0->_030->_0018 = 3;
                    }
                    if (lossCount == 2) {
                        lbl_8063D4D0->_028 = 1;
                        lbl_8063D4D0->_52a = 2;
                        lbl_8063D4D0->_030->_0018 = 3;
                    }
                    if (lbl_8063D4D0->_030->_0018 == 3) {
                        if (winCount > lossCount) {
                            lbl_8063D4D0->_028 = 0;
                            lbl_8063D4D0->_52a = 1;
                        }
                        if (winCount < lossCount) {
                            lbl_8063D4D0->_028 = 1;
                            lbl_8063D4D0->_52a = 2;
                        }
                        fn_80253F6C(NULL, NULL, lbl_8063D4D0->_3fc[3]);
                        copyBoxMon(lbl_8063D4D0->_030->_044c[0]._1fc[0], lbl_8063D4D0->_538[0]);
                        copyBoxMon(lbl_8063D4D0->_030->_1224[0]._1fc[0], lbl_8063D4D0->_550[0]);
                        copyBoxMon(lbl_8063D4D0->_030->_044c[0]._1fc[1], lbl_8063D4D0->_538[1]);
                        copyBoxMon(lbl_8063D4D0->_030->_1224[0]._1fc[1], lbl_8063D4D0->_550[1]);
                        lbl_8063D4D0->_030->_0018 = 1;
                        lbl_8063D4D0->_00c++;
                        lbl_8063D4D0->_00c++;
                    } else {
                        switch (lbl_8063D4D0->_030->_0018) {
                            case 1:
                                copyBoxMon(lbl_8063D4D0->_030->_044c[0]._1fc[0], lbl_8063D4D0->_538[2]);
                                copyBoxMon(lbl_8063D4D0->_030->_1224[0]._1fc[0], lbl_8063D4D0->_550[2]);
                                copyBoxMon(lbl_8063D4D0->_030->_044c[0]._1fc[1], lbl_8063D4D0->_538[3]);
                                copyBoxMon(lbl_8063D4D0->_030->_1224[0]._1fc[1], lbl_8063D4D0->_550[3]);
                                break;
                            case 2:
                                copyBoxMon(lbl_8063D4D0->_030->_044c[0]._1fc[0], lbl_8063D4D0->_538[4]);
                                copyBoxMon(lbl_8063D4D0->_030->_1224[0]._1fc[0], lbl_8063D4D0->_550[4]);
                                copyBoxMon(lbl_8063D4D0->_030->_044c[0]._1fc[1], lbl_8063D4D0->_538[5]);
                                copyBoxMon(lbl_8063D4D0->_030->_1224[0]._1fc[1], lbl_8063D4D0->_550[5]);
                                break;
                        }
                        lbl_8063D4D0->_00c++;
                        lbl_8063D4D0->_030->_0018++;
                    }
                    lbl_8063D4D0->_030->_0019 = 2;
                    for (u16 i = 2; i < 6; i++) {
                        memset(&lbl_8063D4D0->_030->_044c[0]._1fc[i]._00, 0, sizeof(Unk80058EA0_1FC_00));
                        lbl_8063D4D0->_030->_044c[0]._1fc[i]._8a_7 = 0;
                        memset(&lbl_8063D4D0->_030->_1224[0]._1fc[i]._00, 0, sizeof(Unk80058EA0_1FC_00));
                        lbl_8063D4D0->_030->_1224[0]._1fc[i]._8a_7 = 0;
                    }
                }
                break;
            case 4: fn_80253F6C(NULL, NULL, lbl_8063D4D0->_3fc[3]); break;
            case 5: break;
        }
    }
}

// TODO Second function of the task of fn_80072CF0.
void fn_800753F4() {}

// TODO Task of fn_8007374C.
// TODO Does not match yet: 0x82 of GSvideo is loaded twice, its getter is not const (0x266C bytes instead of 0x2664).
void fn_800753F8(f32 deltaTime) {
    if (lbl_8063D4D0->_030->_000c == 3) {
        void *connection = fn_80164C6C(0);
        if (lbl_8063D4D0->_568[1]._7 != 0x88) {
            fn_80168148(0, &lbl_8063D4D0->_568[1]);
        } else if (fn_80162A90(0x268) != 0) {
            // The address of the global is not a connection. It is tested against NULL and given to fn_80166ABC.
            connection = &lbl_8063D4D0;
        }
        u8 *reply = lbl_8063D4D0->_580;
        if (reply[7] != 0x99) {
            fn_80168224(0, reply);
        } else {
            connection = &lbl_8063D4D0;
        }
        if (connection == NULL && lbl_8063D4D0->_010 != 8) {
            lbl_8063D4D0->_010 = 7;
        }
        switch (lbl_8063D4D0->_010) {
            case 0: {
                lbl_80478408._0B2_3 = 0xf;
                fn_8005D78C(0, 18, 15, 0);
                lbl_8063D4D0->_530 = fn_8015F7A0();
                lbl_8063D4D0->_600 = 0;
                lbl_8063D4D0->_508[1] = 30.0 - (fn_8015F7A0() - lbl_8063D4D0->_530);
                lbl_8063D4D0->_508[2] = 0;
                fn_80253DF0(lbl_8040C6B4[7], 8, 1);
                fn_80253DB0(lbl_8040C6B4[7], 6, 0);
                lbl_8063D4D0->_010 = 1;
                lbl_8063D4D0->_3f9 = 1;
                lbl_8063D4D0->_030->_4984[0]._548._a0++;
                lbl_8063D4D0->_030->_4984[0]._6c4[2]++;
                lbl_8063D4D0->_604 = fn_80166ABC(static_cast<Unk80165894 *>(connection));
                memset(lbl_8063D4D0->_580, 0, sizeof(lbl_8063D4D0->_580));
                if (fn_80162A90(10) != 999999) {
                    Unk8015F6E0 *save = fn_8015F6E0();
                    fn_80162940(10, fn_80162A90(10) + 1, TRUE);
                    save->_00010._a0 = fn_80162A90(10);
                }
                if (fn_80162A90(13) != 999999) {
                    fn_80162940(13, fn_80162A90(13) + 1, TRUE);
                }
                if (fn_80162A90(0x268) == 0) {
                    if (fn_80162A90(0x281) != 999999) {
                        fn_80162940(0x281, fn_80162A90(0x281) + 1, TRUE);
                    }
                    if (lbl_8063D4D0->_030->_001c[0] == 0) {
                        u32 winCount = fn_80162A90(0x269);
                        if (winCount != 999999) {
                            fn_80162940(0x269, winCount + 1, TRUE);
                        }
                    }
                    u32 results = fn_80162A90(0x282) << 1;
                    if (lbl_8063D4D0->_030->_001c[0] == 0) {
                        results++;
                    }
                    fn_80162940(0x282, results, TRUE);
                }
                s32 index = fn_801652E8();
                if (index != -1) {
                    fn_80166F1C(index, fn_80166F64(index) + 1);
                    fn_80166E88(index, OSTicksToSeconds(OSGetTime()));
                }
                break;
            }
            case 1:
                if (fn_80253DD0(lbl_8040C6B4[7]) == 3) {
                    fn_800598F8(0, 0);
                    fn_800599C8(1, 0, 0, 2, 0, 0);
                    fn_800599C8(2, 0, 1, 0, 0, 0);
                    lbl_8063D4D0->_010 = 2;
                }
                break;
            case 2: {
                u32 choice;
                if (lbl_8063D4D0->_508[1] != 0) {
                    choice = fn_80059A6C(0, lbl_8063D4D0->_3f9, 0, 1);
                } else {
                    choice = 0x80000002;
                }
                if (choice & 0x80000000) {
                    switch (static_cast<u16>(choice)) {
                        case 1:
                            fn_80253DB0(lbl_8040C6B4[7], 2, 0);
                            lbl_8063D4D0->_010 = 3;
                            lbl_8063D4D0->_3f9 = 1;
                            lbl_8063D4D0->_568[0]._6 = 1;
                            lbl_8063D4D0->_568[0]._7 = 0x88;
                            fn_801680B0(0, &lbl_8063D4D0->_568[0]);
                            break;
                        case 2:
                            fn_80253DB0(lbl_8040C6B4[7], 3, 0);
                            lbl_8063D4D0->_010 = 3;
                            lbl_8063D4D0->_3f9 = 2;
                            lbl_8063D4D0->_568[0]._6 = 2;
                            lbl_8063D4D0->_568[0]._7 = 0x88;
                            fn_801680B0(0, &lbl_8063D4D0->_568[0]);
                            break;
                    }
                } else {
                    switch (choice) {
                        case 1:
                            fn_80253DB0(lbl_8040C6B4[7], 0, 0);
                            lbl_8063D4D0->_3f9 = 1;
                            break;
                        case 2:
                            fn_80253DB0(lbl_8040C6B4[7], 1, 0);
                            lbl_8063D4D0->_3f9 = 2;
                            break;
                    }
                }
                break;
            }
            case 3:
                if (fn_80253DD0(lbl_8040C6B4[7]) == 3) {
                    if (connection != NULL) {
                        if (lbl_8063D4D0->_568[1]._7 != 0x88) {
                            break;
                        }
                        if (lbl_8063D4D0->_568[1]._6 != lbl_8063D4D0->_3f9) {
                            lbl_8063D4D0->_3f9 = 2;
                        }
                    } else {
                        lbl_8063D4D0->_3f9 = 2;
                    }
                    switch (lbl_8063D4D0->_3f9) {
                        case 1:
                            fn_80168C48();
                            fn_801694A0();
                            fn_80115F6C();
                            fn_80133344();
                            lbl_8063D4D0->_010 = 5;
                            break;
                        case 2:
                            if (connection != NULL) {
                                if (fn_80162A90(0x268) == 0) {
                                    lbl_8063D4D0->_010 = 9;
                                    fn_80253DB0(lbl_8040C6B4[7], 5, 0);
                                } else {
                                    lbl_8063D4D0->_010 = 13;
                                    fn_80253DF0(lbl_8040C6B4[7], 8, 0);
                                }
                            } else {
                                fn_80056274();
                                lbl_8063D4D0->_010 = 4;
                            }
                            break;
                    }
                }
                break;
            case 4:
                if (fn_800562F8()) {
                    fn_80253F6C(NULL, NULL, lbl_8063D4D0->_3fc[4]);
                    lbl_8063D4D0->_010 = 6;
                    switch (fn_80162A90(0x268)) {
                        case 0:
                            fn_80162940(0x25e, 7, TRUE);
                            fn_8016532C();
                            break;
                        case 1:
                            fn_80162940(0x25e, 12, TRUE);
                            fn_8016532C();
                            break;
                    }
                    lbl_8063F640->fn_802267A8(0xaf2);
                }
                break;
            case 5:
                if (fn_800502BC()) {
                    fn_80253F6C(NULL, NULL, lbl_8063D4D0->_3fc[4]);
                    lbl_8063D4D0->_010 = 6;
                    lbl_8063F640->fn_802267A8(lbl_8063D4D0->_030->_0010);
                }
                break;
            case 9:
                if (fn_80253DD0(lbl_8040C6B4[7]) == 3) {
                    fn_800598F8(0, 0);
                    fn_800599C8(1, 0, 0, 2, 0, 0);
                    fn_800599C8(2, 0, 1, 0, 0, 0);
                    fn_80253DB0(lbl_8040C6B4[7], 6, 0);
                    lbl_8063D4D0->_010 = 10;
                    lbl_8063D4D0->_508[2] = 1;
                    lbl_8063D4D0->_508[4] = fn_800E5410(lbl_8063D4D0->_030->_4984[0]._6dc);
                }
                break;
            case 10:
                if (fn_80253DD0(lbl_8040C6B4[7]) == 3) {
                    lbl_8063D4D0->_530 = fn_8015F7A0();
                    lbl_8063D4D0->_600 = 0;
                    lbl_8063D4D0->_508[1] = 30.0 - (fn_8015F7A0() - lbl_8063D4D0->_530);
                    fn_8005D78C(0, 18, 15, 0);
                    lbl_8063D4D0->_010 = 11;
                }
                break;
            case 11: {
                u32 choice;
                if (lbl_8063D4D0->_508[1] != 0) {
                    choice = fn_80059A6C(0, lbl_8063D4D0->_3f9, 0, 1);
                } else {
                    choice = 0x80000002;
                }
                if (choice & 0x80000000) {
                    switch (static_cast<u16>(choice)) {
                        case 1:
                            fn_80253DB0(lbl_8040C6B4[7], 2, 0);
                            lbl_8063D4D0->_010 = 12;
                            lbl_8063D4D0->_3f9 = 1;
                            lbl_8063D4D0->_568[0]._6 = 1;
                            lbl_8063D4D0->_568[0]._7 = 0x99;
                            fn_801681D4(0, &lbl_8063D4D0->_568[0]);
                            break;
                        case 2:
                            fn_80253DB0(lbl_8040C6B4[7], 3, 0);
                            lbl_8063D4D0->_010 = 12;
                            lbl_8063D4D0->_3f9 = 2;
                            lbl_8063D4D0->_568[0]._6 = 2;
                            lbl_8063D4D0->_568[0]._7 = 0x99;
                            fn_801681D4(0, &lbl_8063D4D0->_568[0]);
                            break;
                    }
                } else {
                    switch (choice) {
                        case 1:
                            fn_80253DB0(lbl_8040C6B4[7], 0, 0);
                            lbl_8063D4D0->_3f9 = 1;
                            break;
                        case 2:
                            fn_80253DB0(lbl_8040C6B4[7], 1, 0);
                            lbl_8063D4D0->_3f9 = 2;
                            break;
                    }
                }
                break;
            }
            case 12:
                if (fn_80253DD0(lbl_8040C6B4[7]) == 3) {
                    if (connection != NULL) {
                        memcpy(&lbl_8063D4D0->_568[1], lbl_8063D4D0->_580, sizeof(lbl_8063D4D0->_568[1]));
                        if (lbl_8063D4D0->_568[1]._7 == 0x99) {
                            if (lbl_8063D4D0->_568[1]._6 != lbl_8063D4D0->_3f9) {
                                lbl_8063D4D0->_508[3] = 0x512a;
                                lbl_8063D4D0->_010 = 14;
                            } else if (lbl_8063D4D0->_3f9 == 1) {
                                lbl_8063D4D0->_010 = 13;
                            } else {
                                lbl_8063D4D0->_508[3] = 0x512a;
                                lbl_8063D4D0->_010 = 14;
                            }
                        }
                    } else {
                        fn_80056274();
                        lbl_8063D4D0->_010 = 4;
                    }
                }
                break;
            case 13:
                if (fn_80162A90(0x268) == 0) {
                    lbl_8063D4D0->_030->_4984[0]._548._00[0] = 0x3f;
                    lbl_8063D4D0->_030->_4984[0]._548._00[1] = 0x3f;
                    lbl_8063D4D0->_030->_4984[0]._548._00[2] = 0x3f;
                    lbl_8063D4D0->_030->_4984[0]._548._00[3] = 0x3f;
                    lbl_8063D4D0->_030->_4984[0]._548._00[4] = 0x3f;
                    lbl_8063D4D0->_030->_4984[0]._548._00[5] = 0x3f;
                    lbl_8063D4D0->_030->_4984[0]._548._00[6] = 0x3f;
                    lbl_8063D4D0->_030->_4984[0]._548._00[7] = 0;
                    lbl_8063D4D0->_030->_4984[0]._548._34[0] = 0;
                    if (lbl_8063D4D0->_030->_4984[0]._6e5 == 0) {
                        for (u8 i = 0; i < 6; i++) {
                            fn_80057450(lbl_8063D4D0->_030->_4984[0]._1fc[i].boxMon());
                        }
                    }
                    lbl_8063D4D0->_030->_4984[0]._6e5 = 0;
                }
                if (lbl_8063D4D0->_604 == 0) {
                    for (u8 i = 0; i < 6; i++) {
                        fn_80057450(lbl_8063D4D0->_030->_4984[0]._1fc[i].boxMon());
                    }
                }
                fn_8007C80C(&lbl_8063D4D0->_030->_4984[0]);
                if (lbl_8063D4D0->_604 == 0) {
                    fn_80058EA0(&lbl_8063D4D0->_030->_4984[0]);
                }
                switch (fn_800E60BC(&lbl_8063D4D0->_030->_4984[0], 2)) {
                    case 0: lbl_8063D4D0->_508[3] = 0x5254; break;
                    case 1: lbl_8063D4D0->_508[3] = 0x512b; break;
                    case 2: lbl_8063D4D0->_508[3] = 0x512c; break;
                }
                lbl_8063D4D0->_010 = 14;
                break;
            case 14:
                fn_80253DB0(lbl_8040C6B4[7], 5, 0);
                lbl_8063D4D0->_508[1] = 0;
                lbl_8063D4D0->_530 = fn_8015F7A0();
                lbl_8063D4D0->_508[2] = 2;
                lbl_8063D4D0->_010 = 15;
                fn_8005D78C(0, 19, 15, 0);
                break;
            case 15:
                if (fn_8015F7A0() - lbl_8063D4D0->_530 > 6.0) {
                    fn_80056274();
                    lbl_8063D4D0->_010 = 4;
                }
                break;
            case 7:
                fn_8005D78C(0, 20, 15, 0);
                lbl_8063D4D0->_010 = 8;
                fn_8005D78C(0, 19, 15, 0);
                fn_80253DF0(lbl_8040C6B4[7], 8, 0);
                break;
        }
        if (lbl_8063D4D0->_508[1] != 0 && lbl_8063D4D0->_010 != 4 && lbl_8063D4D0->_010 != 5 &&
            lbl_8063D4D0->_010 != 6) {
            lbl_8063D4D0->_508[1] = 30.0 - (fn_8015F7A0() - lbl_8063D4D0->_530);
            if (lbl_8063D4D0->_508[1] != 0 && lbl_8063D4D0->_508[1] <= 5 &&
                lbl_8063D4D0->_600 != lbl_8063D4D0->_508[1]) {
                lbl_8063D4D0->_600 = lbl_8063D4D0->_508[1];
                fn_8000B170(0x234, 0, 1.0f);
            }
        }
        if (lbl_8063D4D0->_508[2] == 0) {
            if (lbl_8063D4D0->_568[1]._7 == 0x88 || connection == NULL) {
                fn_8005D78C(0, 19, 15, 0);
            }
        } else if (lbl_8063D4D0->_568[1]._7 == 0x99 || connection == NULL) {
            fn_8005D78C(0, 19, 15, 0);
        }
        return;
    }
    if (lbl_8063D4D0->_030->_000c == 2) {
        switch (lbl_8063D4D0->_010) {
            case 0:
                if (lbl_8063D4D0->_030->_0004_23) {
                    if (lbl_8063D4D0->_030->_001c[0] == 2) {
                        fn_80162940(0x52, 2, TRUE);
                        fn_80056274();
                        lbl_8063D4D0->_010 = 4;
                    } else if (lbl_8063D4D0->_030->_0004_22) {
                        lbl_8063D4D0->_010 = 33;
                    } else {
                        fn_80162940(0x52, 5, TRUE);
                        fn_80056274();
                        fn_80133344();
                        lbl_8063D4D0->_010 = 4;
                    }
                } else {
                    fn_80253DF0(lbl_8040C6B4[5], 8, 1);
                    fn_80253DB0(lbl_8040C6B4[5], 10, 0);
                    lbl_8063D4D0->_010 = 1;
                    lbl_8063D4D0->_3f9 = 1;
                }
                break;
            case 1:
                if (fn_80253DD0(lbl_8040C6B4[5]) == 3) {
                    fn_800598F8(0, 0);
                    fn_800599C8(1, 0, 0, 2, 3, 0);
                    fn_800599C8(2, 0, 1, 0, 4, 0);
                    fn_800599C8(3, 1, 0, 4, 0, 0);
                    fn_800599C8(4, 2, 3, 0, 0, 0);
                    lbl_8063D4D0->_010 = 2;
                }
                break;
            case 2: {
                u32 choice = fn_80059A6C(0, lbl_8063D4D0->_3f9, 0, 1);
                if (choice & 0x80000000) {
                    switch (static_cast<u16>(choice)) {
                        case 1:
                            fn_80253DB0(lbl_8040C6B4[5], 1, 0);
                            lbl_8063D4D0->_010 = 3;
                            lbl_8063D4D0->_3f9 = 1;
                            break;
                        case 2:
                            fn_80253DB0(lbl_8040C6B4[5], 3, 0);
                            lbl_8063D4D0->_010 = 3;
                            lbl_8063D4D0->_3f9 = 2;
                            break;
                        case 3:
                            fn_80253DB0(lbl_8040C6B4[5], 5, 0);
                            lbl_8063D4D0->_010 = 3;
                            lbl_8063D4D0->_3f9 = 3;
                            break;
                        case 4:
                            fn_80253DB0(lbl_8040C6B4[5], 7, 0);
                            lbl_8063D4D0->_010 = 3;
                            lbl_8063D4D0->_3f9 = 4;
                            break;
                    }
                } else {
                    switch (choice) {
                        case 1:
                            fn_80253DB0(lbl_8040C6B4[5], 0, 0);
                            lbl_8063D4D0->_3f9 = 1;
                            break;
                        case 2:
                            fn_80253DB0(lbl_8040C6B4[5], 2, 0);
                            lbl_8063D4D0->_3f9 = 2;
                            break;
                        case 3:
                            fn_80253DB0(lbl_8040C6B4[5], 4, 0);
                            lbl_8063D4D0->_3f9 = 3;
                            break;
                        case 4:
                            fn_80253DB0(lbl_8040C6B4[5], 6, 0);
                            lbl_8063D4D0->_3f9 = 4;
                            break;
                    }
                }
                break;
            }
            case 3:
                if (fn_80253DD0(lbl_8040C6B4[5]) == 3) {
                    switch (lbl_8063D4D0->_3f9) {
                        case 1:
                            fn_80162940(0x52, 2, TRUE);
                            fn_80056274();
                            fn_80133344();
                            lbl_8063D4D0->_010 = 4;
                            break;
                        case 2:
                            fn_80162940(0x52, 1, TRUE);
                            fn_80056274();
                            lbl_8063D4D0->_010 = 4;
                            break;
                        case 3:
                            fn_80162940(0x52, 6, TRUE);
                            fn_80056274();
                            lbl_8063D4D0->_010 = 4;
                            break;
                        case 4:
                            fn_80162940(0x52, 3, TRUE);
                            fn_80056274();
                            lbl_8063D4D0->_010 = 4;
                            break;
                    }
                }
                break;
            case 4:
                if (fn_800562F8()) {
                    fn_80253F6C(NULL, NULL, lbl_8063D4D0->_3fc[4]);
                    lbl_8063D4D0->_010 = 6;
                    lbl_8063F640->fn_802267A8(0xaf1);
                }
                break;
            case 5:
                if (fn_800502BC()) {
                    fn_80253F6C(NULL, NULL, lbl_8063D4D0->_3fc[4]);
                    lbl_8063D4D0->_010 = 6;
                    lbl_8063F640->fn_802267A8(lbl_8063D4D0->_030->_0010);
                }
                break;
        }
        BOOL isRunning = TRUE;
        if (lbl_8063D4D0->_030->_0004_23 && lbl_8063D4D0->_030->_0004_22) {
            isRunning = FALSE;
        }
        if (isRunning) {
            return;
        }
    }
    if (lbl_8063D4D0->_028 == 0x80) {
        switch (lbl_8063D4D0->_010) {
            case 0:
                fn_80115F6C();
                lbl_8063D4D0->_010++;
                break;
            case 1:
                if (fn_800502BC()) {
                    fn_80253F6C(NULL, NULL, lbl_8063D4D0->_3fc[4]);
                    lbl_8063D4D0->_010++;
                    lbl_8063F640->fn_802267A8(lbl_8063D4D0->_030->_0010);
                }
                break;
        }
        return;
    }
    switch (lbl_8063D4D0->_010) {
        case 37:
            if (fn_800562F8()) {
                fn_80133344();
                fn_80253F6C(NULL, NULL, lbl_8063D4D0->_3fc[4]);
                fn_80162940(0x37, 3, TRUE);
                lbl_8063F640->fn_802267A8(0x898);
            }
            break;
        case 0:
            if (lbl_8063D4D0->_030->_0014 == 8 && lbl_8063D4D0->_030->_0016 >= 5 && !fn_8007CD68()) {
                fn_800561E8();
                lbl_8063D4D0->_010 = 37;
            } else {
                lbl_8063D4D0->_010 = 1;
                if (lbl_8063D4D0->_030->_000c != 1) {
                    fn_80253DF0(lbl_8040C6B4[3], 8, 1);
                    fn_80253DB0(lbl_8040C6B4[3], 6, 0);
                    lbl_8063D4D0->_418 = 0x2efb;
                } else {
                    fn_80253DF0(lbl_8040C6B4[6], 8, 1);
                    fn_80253DB0(lbl_8040C6B4[6], 6, 0);
                    lbl_8063D4D0->_418 = 0x502e;
                }
            }
            break;
        case 1: {
            BOOL isOpen = FALSE;
            if (lbl_8063D4D0->_030->_000c != 1) {
                if (fn_80253DD0(lbl_8040C6B4[3]) == 3) {
                    isOpen = TRUE;
                }
            } else {
                if (fn_80253DD0(lbl_8040C6B4[6]) == 3) {
                    isOpen = TRUE;
                }
            }
            if (isOpen) {
                fn_800598F8(0, 0);
                fn_800599C8(1, 0, 3, 2, 0, 0);
                fn_800599C8(2, 0, 1, 3, 0, 0);
                fn_800599C8(3, 0, 2, 1, 0, 0);
                lbl_8063D4D0->_010 = 2;
            }
            break;
        }
        case 2: {
            u32 choice = fn_80059A6C(0x28, lbl_8063D4D0->_3f9, 0, 1);
            if (choice & 0x80000000) {
                BOOL isAccepted = FALSE;
                switch (static_cast<u16>(choice)) {
                    case 1:
                        if (lbl_8063D4D0->_030->_000c != 1) {
                            fn_80253DB0(lbl_8040C6B4[3], 2, 0);
                            lbl_8063D4D0->_010 = 3;
                        } else {
                            fn_80253DB0(lbl_8040C6B4[6], 2, 0);
                            lbl_8063D4D0->_010 = 4;
                        }
                        isAccepted = TRUE;
                        lbl_8063D4D0->_3f9 = 1;
                        break;
                    case 2:
                        if (lbl_8063D4D0->_030->_000c != 1) {
                            if (fn_8015E610()) {
                                fn_80253DB0(lbl_8040C6B4[3], 3, 0);
                                isAccepted = TRUE;
                                lbl_8063D4D0->_010 = 3;
                            }
                        } else {
                            fn_80253DB0(lbl_8040C6B4[6], 3, 0);
                            isAccepted = TRUE;
                            lbl_8063D4D0->_010 = 4;
                        }
                        lbl_8063D4D0->_3f9 = 2;
                        break;
                    case 3:
                        if (lbl_8063D4D0->_030->_000c != 1) {
                            fn_80253DB0(lbl_8040C6B4[3], 8, 0);
                            lbl_8063D4D0->_010 = 15;
                        } else {
                            fn_80253DB0(lbl_8040C6B4[6], 8, 0);
                            lbl_8063D4D0->_010 = 4;
                        }
                        isAccepted = TRUE;
                        lbl_8063D4D0->_3f9 = 3;
                        break;
                }
                if (isAccepted) {
                    fn_8005A4CC(isAccepted);
                }
            } else {
                switch (choice) {
                    case 1:
                        if (lbl_8063D4D0->_030->_000c != 1) {
                            fn_80253DB0(lbl_8040C6B4[3], 0, 0);
                            lbl_8063D4D0->_418 = 0x2efb;
                        } else {
                            fn_80253DB0(lbl_8040C6B4[6], 0, 0);
                            lbl_8063D4D0->_418 = 0x502e;
                        }
                        break;
                    case 2:
                        if (lbl_8063D4D0->_030->_000c != 1) {
                            fn_80253DB0(lbl_8040C6B4[3], 1, 0);
                            lbl_8063D4D0->_418 = 0x2efc;
                        } else {
                            fn_80253DB0(lbl_8040C6B4[6], 1, 0);
                            lbl_8063D4D0->_418 = 0x502f;
                        }
                        break;
                    case 3:
                        if (lbl_8063D4D0->_030->_000c != 1) {
                            fn_80253DB0(lbl_8040C6B4[3], 7, 0);
                            lbl_8063D4D0->_418 = 0x2efd;
                        } else {
                            fn_80253DB0(lbl_8040C6B4[6], 7, 0);
                            lbl_8063D4D0->_418 = 0x5030;
                        }
                        break;
                }
            }
            break;
        }
        case 3:
            if (fn_80253DD0(lbl_8040C6B4[3]) == 3) {
                if (lbl_8063D4D0->_3f9 == 2) {
                    fn_80253DB0(lbl_8040C6B4[3], 5, 0);
                }
                lbl_8063D4D0->_010 = 5;
            }
            break;
        case 4:
            if (fn_80253DD0(lbl_8040C6B4[6]) == 3) {
                lbl_8063D4D0->_010 = 5;
                switch (lbl_8063D4D0->_3f9) {
                    case 1:
                        fn_80133344();
                        fn_80162940(0x260, 2, TRUE);
                        lbl_8063D4D0->_010 = 29;
                        break;
                    case 2:
                        fn_80162940(0x260, 1, TRUE);
                        lbl_8063D4D0->_010 = 29;
                        break;
                    case 3:
                        fn_80162940(0x260, 0, TRUE);
                        lbl_8063D4D0->_010 = 29;
                        break;
                }
            }
            break;
        case 5: {
            BOOL isClosed = TRUE;
            if (lbl_8063D4D0->_3f9 == 2) {
                isClosed = FALSE;
                if (fn_80253DD0(lbl_8040C6B4[3]) == 3) {
                    fn_80253DF0(lbl_8040C6B4[3], 8, 0);
                    isClosed = TRUE;
                }
            }
            if (isClosed) {
                lbl_8063D4D0->_010 = 22;
                switch (lbl_8063D4D0->_3f9) {
                    case 1:
                        if (lbl_8063D4D0->_030->_0014 == 1) {
                            fn_80162940(0x27f, 1, TRUE);
                        }
                        switch (lbl_8063D4D0->_030->_0000_30_28) {
                            case 7:
                                fn_80133344();
                                lbl_8063D4D0->_010 = 6;
                                fn_80115F6C();
                                break;
                            default:
                                fn_80133344();
                                fn_80253F6C(NULL, NULL, lbl_8063D4D0->_3fc[4]);
                                fn_80162940(0x37, 3, TRUE);
                                lbl_8063F640->fn_802267A8(0x898);
                                break;
                        }
                        break;
                    case 2:
                        lbl_8063D4D0->_010 = 7;
                        fn_801332E8(3);
                        break;
                    case 3:
                        lbl_8063D4D0->_010 = 29;
                        if (lbl_8063D4D0->_030->_0010 == 0x3ef && lbl_8063D4D0->_030->_0014 == 11) {
                            fn_801332E8(7);
                        } else {
                            fn_8007C3DC(FALSE);
                            fn_801332E8(4);
                        }
                        break;
                }
            }
            break;
        }
        case 6:
            if (fn_800502BC()) {
                fn_80253F6C(NULL, NULL, lbl_8063D4D0->_3fc[4]);
                lbl_8063D4D0->_010 = 22;
                lbl_8063F640->fn_802267A8(lbl_8063D4D0->_030->_0010);
            }
            break;
        case 7:
            fn_80253DF0(lbl_8040C6B4[4], 8, 1);
            fn_80253DB0(lbl_8040C6B4[4], 6, 0);
            lbl_8063D4D0->_010 = 8;
            break;
        case 8:
            if (fn_80253DD0(lbl_8040C6B4[4]) == 3) {
                lbl_8063D4D0->_010 = 9;
                fn_800598F8(0, 0);
                fn_800599C8(3, 0, 0, 4, 0, 0);
                fn_800599C8(4, 0, 3, 0, 0, 0);
            }
            break;
        case 9: {
            u32 choice = fn_80059A6C(0, 4, 0, 1);
            if (choice == 0) {
                break;
            }
            if (choice & 0x80000000) {
                switch (static_cast<u16>(choice)) {
                    case 3:
                        fn_80253DB0(lbl_8040C6B4[4], 2, 0);
                        lbl_8063D4D0->_010 = 10;
                        lbl_8063D4D0->_3f9 = 3;
                        fn_800097F0();
                        break;
                    case 4:
                        fn_80253DB0(lbl_8040C6B4[4], 3, 0);
                        lbl_8063D4D0->_010 = 10;
                        lbl_8063D4D0->_3f9 = 4;
                        break;
                }
            } else {
                switch (choice) {
                    case 3: fn_80253DB0(lbl_8040C6B4[4], 0, 0); break;
                    case 4: fn_80253DB0(lbl_8040C6B4[4], 1, 0); break;
                }
            }
            break;
        }
        case 10:
            if (fn_80253DD0(lbl_8040C6B4[4]) == 3) {
                lbl_8063D4D0->_010 = 11;
                fn_80253DB0(lbl_8040C6B4[4], 5, 0);
            }
            break;
        case 11:
            if (fn_80253DD0(lbl_8040C6B4[4]) == 3) {
                switch (lbl_8063D4D0->_3f9) {
                    case 3:
                        lbl_8063D4D0->_030->_0000_31 = TRUE;
                        lbl_8063D4D0->_010 = 12;
                        break;
                    default:
                        lbl_8063D4D0->_010 = 0;
                        fn_80253DF0(lbl_8040C6B4[4], 8, 0);
                        lbl_8063D4D0->_3f9 = 2;
                        break;
                }
            }
            break;
        case 12:
            if (fn_8015E610()) {
                fn_800F92D8();
                if (lbl_8063D4D0->_030->_0014 == 1) {
                    fn_80162940(0x27f, 1, TRUE);
                }
                fn_8015E634(4, 1);
                lbl_8063D4D0->_010 = 13;
            } else {
                lbl_8063D4D0->_010 = 0;
                fn_80253DF0(lbl_8040C6B4[4], 8, 0);
                lbl_8063D4D0->_3f9 = 2;
                fn_800097D8();
            }
            break;
        case 13:
            if (fn_8015E784()) {
                lbl_8063D4D0->_010 = 14;
                lbl_8063D4D0->_508[0] = 300;
                fn_800097D8();
                if (lbl_8063D4D0->_030->_0014 == 1) {
                    fn_80162940(0x27f, 0, TRUE);
                }
            }
            break;
        case 14:
            if (!GSrender::sInstance->getHomeMenuActive() && !GSrender::sInstance->_unkCondition1()) {
                lbl_8063D4D0->_508[0]--;
                if (fn_80059A6C(0x80, 1, 0, 1) == 0x80000000) {
                    lbl_8063D4D0->_508[0] = 0;
                }
                if (lbl_8063D4D0->_508[0] == 0) {
                    lbl_8063D4D0->_010 = 29;
                }
            }
            break;
        case 15:
            if (fn_80253DD0(lbl_8040C6B4[3]) == 3) {
                fn_80253DB0(lbl_8040C6B4[3], 5, 0);
                lbl_8063D4D0->_010 = 16;
            }
            break;
        case 16:
            if (fn_80253DD0(lbl_8040C6B4[3]) == 3) {
                fn_80253DF0(lbl_8040C6B4[3], 8, 0);
                fn_80253DF0(lbl_8063D4E0[0], 8, 1);
                fn_80253DF0(lbl_8063D4E0[1], 8, 1);
                fn_80253DB0(lbl_8063D4E0[0], 0, 0);
                fn_80253DB0(lbl_8063D4E0[1], 6, 0);
                lbl_8063D4D0->_010 = 17;
            }
            break;
        case 17:
            if (fn_80253DD0(lbl_8063D4E0[1]) == 3) {
                fn_800598F8(0, 0);
                fn_800599C8(1, 0, 0, 2, 0, 0);
                fn_800599C8(2, 0, 1, 0, 0, 0);
                lbl_8063D4D0->_010 = 18;
            }
            break;
        case 18: {
            u32 choice = fn_80059A6C(0, 2, 0, 1);
            if (choice & 0x80000000) {
                switch (static_cast<u16>(choice)) {
                    case 1:
                        fn_80253DB0(lbl_8063D4E0[1], 2, 0);
                        lbl_8063D4D0->_010 = 19;
                        break;
                    case 2:
                        fn_80253DB0(lbl_8063D4E0[1], 3, 0);
                        lbl_8063D4D0->_010 = 20;
                        break;
                }
            } else {
                switch (choice) {
                    case 1: fn_80253DB0(lbl_8063D4E0[1], 0, 0); break;
                    case 2: fn_80253DB0(lbl_8063D4E0[1], 1, 0); break;
                }
            }
            break;
        }
        case 19:
            if (fn_80253DD0(lbl_8063D4E0[1]) == 3) {
                lbl_8063D4D0->_010 = 5;
            }
            break;
        case 20:
            if (fn_80253DD0(lbl_8063D4E0[1]) == 3) {
                fn_80253DB0(lbl_8063D4E0[0], 2, 0);
                fn_80253DB0(lbl_8063D4E0[1], 5, 0);
                lbl_8063D4D0->_010 = 21;
            }
            break;
        case 21:
            if (fn_80253DD0(lbl_8063D4E0[1]) == 3) {
                fn_80253DF0(lbl_8063D4E0[0], 8, 0);
                fn_80253DF0(lbl_8063D4E0[1], 8, 0);
                lbl_8063D4D0->_010 = 0;
                lbl_8063D4D0->_3f9 = 3;
            }
            break;
        case 23:
            fn_80253DF0(lbl_8040C6B4[2], 8, 1);
            fn_80253DB0(lbl_8040C6B4[2], 6, 0);
            lbl_8063D4D0->_010 = 24;
            break;
        case 24:
            if (fn_80253DD0(lbl_8040C6B4[2]) == 3) {
                fn_800598F8(0, 0);
                fn_800599C8(1, 0, 2, 2, 0, 0);
                fn_800599C8(2, 0, 1, 1, 0, 0);
                lbl_8063D4D0->_010 = 25;
            }
            break;
        case 25: {
            u32 choice = fn_80059A6C(0, 1, 0, 1);
            if (choice & 0x80000000) {
                switch (static_cast<u16>(choice)) {
                    case 1:
                        fn_80253DB0(lbl_8040C6B4[2], 2, 0);
                        lbl_8063D4D0->_010 = 26;
                        lbl_8063D4D0->_3f9 = 1;
                        break;
                    case 2:
                        fn_80253DB0(lbl_8040C6B4[2], 3, 0);
                        lbl_8063D4D0->_010 = 26;
                        lbl_8063D4D0->_3f9 = 2;
                        break;
                }
            } else {
                switch (choice) {
                    case 1: fn_80253DB0(lbl_8040C6B4[2], 0, 0); break;
                    case 2: fn_80253DB0(lbl_8040C6B4[2], 1, 0); break;
                }
            }
            break;
        }
        case 26:
            if (fn_80253DD0(lbl_8040C6B4[2]) == 3) {
                fn_80253DB0(lbl_8040C6B4[2], 5, 0);
                lbl_8063D4D0->_010 = 27;
            }
            break;
        case 27:
            if (fn_80253DD0(lbl_8040C6B4[2]) == 3) {
                fn_80253DF0(lbl_8040C6B4[2], 8, 0);
                if (lbl_8063D4D0->_3f9 == 1) {
                    lbl_8063D4D0->_030->_001a--;
                    lbl_8063D4D0->_030->_0004_21 = TRUE;
                    lbl_8063D4D0->_010 = 29;
                } else {
                    lbl_8063D4D0->_010 = 29;
                    fn_8007C3DC(FALSE);
                    fn_801332E8(2);
                }
            }
            break;
        case 28:
            if (fn_800502BC()) {
                lbl_8063D4D0->_010 = 32;
                fn_80253F6C(NULL, NULL, lbl_8063D4D0->_3fc[4]);
                lbl_8063F640->fn_802267A8(lbl_8063D4D0->_030->_0010);
            }
            break;
        case 29:
            if (fn_80162A90(0x199) == 5) {
                lbl_8063D4D0->_010 = 31;
            } else if (fn_80162A90(0x27c) != 1 && fn_80162A90(0x27c) != 2) {
                lbl_8063D4D0->_010 = 30;
                fn_80056274();
            }
            break;
        case 30:
            if (fn_800562F8()) {
                fn_80253F6C(NULL, NULL, lbl_8063D4D0->_3fc[4]);
                if ((fn_80162A90(0x199) == 1 && lbl_8063D4D0->_030->_0014 == 1) || lbl_8063D4D0->_030->_0004_21) {
                    fn_80162940(0x37, 3, TRUE);
                    lbl_8063F640->fn_802267A8(0x898);
                } else {
                    lbl_8063F640->fn_802267A8(0x834);
                }
                lbl_8063D4D0->_010 = 32;
            }
            break;
        case 33:
            if (fn_80072CD8()) {
                if (lbl_8063D4D0->_030->_0014 == 1) {
                    fn_80162940(0x27f, 1, TRUE);
                }
                memset(lbl_8063D4D0->_034, 0, sizeof(lbl_8063D4D0->_034));
                memset(lbl_8063D4D0->_084, 0, sizeof(lbl_8063D4D0->_084));
                memset(lbl_8063D4D0->_0d4, 0, sizeof(lbl_8063D4D0->_0d4));
                fn_802503D8(lbl_8040C8B0[lbl_8063D4D0->_018], lbl_8063D4D0->_034);
                switch (lbl_8063D4D0->_030->_000c) {
                    case 2:
                        if (lbl_8063D4D0->_030->_0004_23) {
                            Unk8011C974 *state = fn_8011C974();
                            fn_802503D8(0x29f5, lbl_8063D4D0->_084);
                            fn_8015C308(
                                14,
                                fn_800E5674(0,
                                            0,
                                            lbl_8063D4D0->_030->_001c[50 + lbl_8063D4D0->_030->_0004_27_24 - 1] == 0 ?
                                                &state->_044c[0] :
                                                &state->_1224[0]));
                            fn_802503D8(0x503b, &lbl_8063D4D0->_0d4[2]);
                            lbl_8063D4D0->_0d4[0] = 0xffff;
                            lbl_8063D4D0->_0d4[1] = 0x13;
                        } else {
                            fn_802503D8(0x29f5, lbl_8063D4D0->_084);
                            fn_802503D8(0x5038, lbl_8063D4D0->_0d4);
                        }
                        break;
                    default:
                        fn_802503D8(lbl_8040C8C8[lbl_8063D4D0->_030->_0014], lbl_8063D4D0->_084);
                        fn_802503D8(0x5038, lbl_8063D4D0->_0d4);
                        break;
                }
                fn_8000B170(0x258, 0, 1.0f);
                fn_80253DF0(lbl_8040C6B4[8], 8, 1);
                fn_80253DB0(lbl_8040C6B4[8], 0, 0);
                fn_80253DF0(lbl_8040C6B4[15], 8, 1);
                fn_80253DB0(lbl_8040C6B4[15], 0, 0);
                lbl_8063D4D0->_010 = 34;
            }
            break;
        case 34:
            if (fn_80253DD0(lbl_8040C6B4[8]) == 3) {
                if (lbl_8063D4D0->_030->_000c == 2) {
                    lbl_8063D4D0->_030->_0004_27_24 = 0xf;
                    fn_80162940(0x52, 5, TRUE);
                    fn_80056274();
                    lbl_8063D4D0->_010 = 4;
                } else {
                    lbl_8063D4D0->_010 = 29;
                    fn_80253DF0(lbl_8040C6B4[8], 8, 0);
                }
            }
            break;
        case 35: lbl_8063D4D0->_010 = 33; break;
    }
}

// TODO Second function of the task of fn_8007374C.
void fn_80077A5C() {
    if (lbl_8063D4D0->_030->_000c == 3) {
        switch (lbl_8063D4D0->_010) {
            case 15:
                fn_8015C308(14, fn_800E5674(0, 0, &lbl_8063D4D0->_030->_4984[0]));
                fn_8015C4F4(3, lbl_8063D4D0->_508[3]);
                break;
        }
    } else {
        switch (lbl_8063D4D0->_010) {
            case 13: break;
            case 14: fn_800564B8(1, fn_8015F660()); break;
        }
    }
}

// TODO Draws the lines that fn_80073DFC set.
void fn_80077AF0() {
    Unk8011C974 *state = fn_8011C974();
    Unk80058EA0 *trainer;
    u32 nameMessage;
    for (u32 i = 0; i < 4; i++) {
        if (lbl_8063D4D0->_420[i] == 0xffffffff) {
            continue;
        }
        switch (i) {
            case 0:
                trainer = &state->_044c[0];
                nameMessage = 0x1ad5;
                break;
            case 1:
                trainer = &state->_1224[0];
                nameMessage = 0x1ad6;
                break;
            case 2:
                trainer = &state->_044c[1];
                nameMessage = 0x1ad5;
                break;
            case 3:
                trainer = &state->_1224[1];
                nameMessage = 0x1ad6;
                break;
        }
        switch (lbl_8063D4D0->_420[i]) {
            case 0:
                fn_8015C308(14, fn_800E5674(0, 0, trainer));
                fn_80250134(nameMessage, 160, 346, 0, 0, 0xffffffff);
                fn_8015C308(15, fn_800E5674(1, fn_800E519C(1, trainer), trainer));
                fn_80250134(0x1ad7, 160, 377, 0, 0, 0xffffffff);
                break;
            case 1:
                switch (i) {
                    case 0:
                    case 2:
                        fn_8015C308(14, fn_800E5674(0, 0, trainer));
                        fn_80250134(nameMessage, 40, 346, 0, 0, 0xffffffff);
                        fn_8015C308(15, fn_800E5674(2, fn_800E519C(2, trainer), trainer));
                        fn_80250134(0x1ad7, 40, 377, 0, 0, 0xffffffff);
                        break;
                    case 1:
                    case 3:
                        fn_8015C308(14, fn_800E5674(0, 0, trainer));
                        fn_80250134(nameMessage, 360, 346, 0, 0, 0xffffffff);
                        fn_8015C308(15, fn_800E5674(2, fn_800E519C(2, trainer), trainer));
                        fn_80250134(0x1ad7, 360, 377, 0, 0, 0xffffffff);
                        break;
                }
                break;
            case 2:
                fn_8015C308(14, fn_800E5674(0, 0, trainer));
                fn_80250134(nameMessage, 160, 346, 0, 0, 0xffffffff);
                fn_8015C308(21, lbl_8063D4D0->_430[i]);
                fn_8015C308(15, fn_800E5674(3, fn_800E519C(3, trainer), trainer));
                fn_80250134(0x1ad7, 160, 377, 0, 0, 0xffffffff);
                break;
            case 3:
                fn_8015C308(14, fn_800E5674(0, 0, trainer));
                fn_80250134(nameMessage, 160, 346, 0, 0, 0xffffffff);
                fn_8015C308(21, lbl_8063D4D0->_430[i]);
                fn_8015C308(15, fn_800E5674(4, fn_800E519C(4, trainer), trainer));
                fn_80250134(0x1ad7, 160, 377, 0, 0, 0xffffffff);
                break;
            case 4:
                fn_8015C308(14, fn_800E5674(0, 0, trainer));
                fn_80250134(nameMessage, 160, 346, 0, 0, 0xffffffff);
                fn_8015C308(15, fn_800E5674(5, fn_800E519C(5, trainer), trainer));
                fn_80250134(0x1ad7, 160, 377, 0, 0, 0xffffffff);
                break;
            case 5:
                fn_8015C308(14, fn_800E5674(0, 0, trainer));
                fn_80250134(nameMessage, 160, 346, 0, 0, 0xffffffff);
                fn_8015C308(15, fn_800E5674(6, fn_800E519C(6, trainer), trainer));
                fn_80250134(0x1ad7, 160, 377, 0, 0, 0xffffffff);
                break;
            case 6:
                fn_8015C308(14, fn_800E5674(0, 0, trainer));
                fn_80250134(nameMessage, 160, 346, 0, 0, 0xffffffff);
                fn_8015C308(15, fn_800E5674(7, fn_800E519C(7, trainer), trainer));
                fn_80250134(0x1ad7, 160, 377, 0, 0, 0xffffffff);
                break;
        }
    }
}

/* 0x8040C9E4 */ static u32 lbl_8040C9E4[11] = {
    0x27690c00,
    0x276b0c00,
    0x1a950c00,
    0x27660c00,
    0x1a910c00,
    0x276c0c00,
    0x1a920c00,
    0x27670c00,
    0x1a940c00,
    0x276a0c00,
    0x27680c00,
};

// TODO Second callback of layout 0x1A4D: the numbers of five rounds.
void fn_8007801C(s16 handle, Unk8025402C *element) {
    int id;
    void *value;
    Unk80250F18_88 *text;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 5:
            fn_80253E8C(handle, element, 5, &value);
            text = static_cast<Unk80250F18_88 *>(value);
            text->_0 = lbl_8063D4D0->_4b0[0];
            text->_4.r = element->_2;
            text->_4.g = element->_3;
            text->_4.b = element->_4;
            text->_4.a = element->_5;
            text->_9 = 0x84;
            fn_80253EB4(handle, element, 2, -2);
            break;
        case 9:
            fn_80253E8C(handle, element, 5, &value);
            text = static_cast<Unk80250F18_88 *>(value);
            text->_0 = lbl_8063D4D0->_4b0[1];
            text->_4.r = element->_2;
            text->_4.g = element->_3;
            text->_4.b = element->_4;
            text->_4.a = element->_5;
            text->_9 = 0x84;
            fn_80253EB4(handle, element, 2, -2);
            break;
        case 13:
            fn_80253E8C(handle, element, 5, &value);
            text = static_cast<Unk80250F18_88 *>(value);
            text->_0 = lbl_8063D4D0->_4b0[2];
            text->_4.r = element->_2;
            text->_4.g = element->_3;
            text->_4.b = element->_4;
            text->_4.a = element->_5;
            text->_9 = 0x84;
            fn_80253EB4(handle, element, 2, -2);
            break;
        case 17:
            fn_80253E8C(handle, element, 5, &value);
            text = static_cast<Unk80250F18_88 *>(value);
            text->_0 = lbl_8063D4D0->_4b0[3];
            text->_4.r = element->_2;
            text->_4.g = element->_3;
            text->_4.b = element->_4;
            text->_4.a = element->_5;
            text->_9 = 0x84;
            fn_80253EB4(handle, element, 2, -2);
            break;
        case 21:
            fn_80253E8C(handle, element, 5, &value);
            text = static_cast<Unk80250F18_88 *>(value);
            text->_0 = lbl_8063D4D0->_4b0[4];
            text->_4.r = element->_2;
            text->_4.g = element->_3;
            text->_4.b = element->_4;
            text->_4.a = element->_5;
            text->_9 = 0x84;
            fn_80253EB4(handle, element, 2, -2);
            break;
    }
}

// TODO Third callback of layout 0x1A4D: the results of five rounds, with one Pokemon on each side.
void fn_80078274(s16 handle, Unk802540F8 *element) {
    int id;
    Unk80058FD4 quad;
    Unk8005AF78 texCoords;
    u8 leftRound = 0xff;
    u8 rightRound = 0xff;
    u32 color;
    s32 x;
    s32 y;
    s32 width;
    s32 height;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 54: {
            u8 length = 0;
            fn_80253EDC(handle, element, 6, &quad);
            s32 x = quad._00[0];
            s32 y = quad._10[0];
            s32 width = quad._00[1] - quad._00[0];
            s32 height = quad._10[2] - quad._10[0];
            u32 color = element->_0c._5 | 0xffffff00;
            lbl_8063D4D0->_4c8[0] = 0;
            for (u8 i = 0; i < lbl_8063D4D0->_030->_0018; i++) {
                switch (lbl_8063D4D0->_030->_0080[i]) {
                    case 0:
                    case 3:
                        lbl_8063D4D0->_4c8[length] = 0x2605;
                        lbl_8063D4D0->_4c8[length + 1] = 0;
                        length++;
                        break;
                }
            }
            fn_802501AC(lbl_8063D4D0->_4c8, 1, x, y, width, height, color);
            break;
        }
        case 55: {
            u8 length = 0;
            fn_80253EDC(handle, element, 6, &quad);
            s32 x = quad._00[0];
            s32 y = quad._10[0];
            s32 width = quad._00[1] - quad._00[0];
            s32 height = quad._10[2] - quad._10[0];
            u32 color = element->_0c._5 | 0xffffff00;
            lbl_8063D4D0->_4e8[0] = 0;
            for (u8 i = 0; i < lbl_8063D4D0->_030->_0018; i++) {
                switch (lbl_8063D4D0->_030->_0080[i]) {
                    case 1:
                        lbl_8063D4D0->_4e8[length] = 0x2605;
                        lbl_8063D4D0->_4e8[length + 1] = 0;
                        length++;
                        break;
                }
            }
            fn_802501AC(lbl_8063D4D0->_4e8, 1, x, y, width, height, color);
            break;
        }
        case 2: {
            fn_80253EDC(handle, element, 6, &quad);
            s32 height;
            s32 width;
            s32 y;
            s32 x;
            x = quad._00[0];
            y = quad._10[0];
            width = quad._00[1] - quad._00[0];
            height = quad._10[2] - quad._10[0];
            color = element->_0c._5 | 0xffffff00;
            fn_8015C308(15, fn_800E5674(0, 0, &lbl_8063D4D0->_030->_044c[0]));
            fn_80250134(0x3f9, x, y, width, height, color);
            break;
        }
        case 3: {
            fn_80253EDC(handle, element, 6, &quad);
            x = quad._00[0];
            y = quad._10[0];
            width = quad._00[1] - quad._00[0];
            height = quad._10[2] - quad._10[0];
            color = element->_0c._5 | 0xffffff00;
            fn_8015C308(15, fn_800E5674(0, 0, &lbl_8063D4D0->_030->_1224[0]));
            fn_80250134(0x3f9, x, y, width, height, color);
            break;
        }
    }
    if (lbl_8063D4D0->_030->_0018 > 0) {
        switch (id) {
            case 6:  leftRound = 0; break;
            case 7:  rightRound = 0; break;
            case 24: {
                BoxPokemon *boxMon = lbl_8063D4D0->_538[0];
                fn_8005CA00(boxMon);
                fn_80253F04(handle, element, 2, fn_8005CB24(boxMon, 0, &texCoords));
                fn_80253F04(handle, element, 1, &texCoords);
                break;
            }
            case 25: {
                BoxPokemon *boxMon = lbl_8063D4D0->_538[0];
                fn_80253EDC(handle, element, 6, &quad);
                fn_800724DC(boxMon, &quad, element->_0c._5 | 0xffffff00);
                break;
            }
            case 26: {
                BoxPokemon *boxMon = lbl_8063D4D0->_538[0];
                fn_80253EDC(handle, element, 6, &quad);
                fn_800725C4(boxMon, &quad, element->_0c._5 | 0xffffff00);
                break;
            }
            case 27: {
                BoxPokemon *boxMon = lbl_8063D4D0->_550[0];
                fn_8005CA00(boxMon);
                fn_80253F04(handle, element, 2, fn_8005CB24(boxMon, 0, &texCoords));
                fn_80253F04(handle, element, 1, &texCoords);
                break;
            }
            case 28: {
                BoxPokemon *boxMon = lbl_8063D4D0->_550[0];
                fn_80253EDC(handle, element, 6, &quad);
                fn_800724DC(boxMon, &quad, element->_0c._5 | 0xffffff00);
                break;
            }
            case 29: {
                BoxPokemon *boxMon = lbl_8063D4D0->_550[0];
                fn_80253EDC(handle, element, 6, &quad);
                fn_800725C4(boxMon, &quad, element->_0c._5 | 0xffffff00);
                break;
            }
        }
    }
    if (lbl_8063D4D0->_030->_0018 > 1) {
        switch (id) {
            case 10: leftRound = 1; break;
            case 11: rightRound = 1; break;
            case 30: {
                BoxPokemon *boxMon = lbl_8063D4D0->_538[1];
                fn_8005CA00(boxMon);
                fn_80253F04(handle, element, 2, fn_8005CB24(boxMon, 0, &texCoords));
                fn_80253F04(handle, element, 1, &texCoords);
                break;
            }
            case 31: {
                BoxPokemon *boxMon = lbl_8063D4D0->_538[1];
                fn_80253EDC(handle, element, 6, &quad);
                fn_800724DC(boxMon, &quad, element->_0c._5 | 0xffffff00);
                break;
            }
            case 32: {
                BoxPokemon *boxMon = lbl_8063D4D0->_538[1];
                fn_80253EDC(handle, element, 6, &quad);
                fn_800725C4(boxMon, &quad, element->_0c._5 | 0xffffff00);
                break;
            }
            case 33: {
                BoxPokemon *boxMon = lbl_8063D4D0->_550[1];
                fn_8005CA00(boxMon);
                fn_80253F04(handle, element, 2, fn_8005CB24(boxMon, 0, &texCoords));
                fn_80253F04(handle, element, 1, &texCoords);
                break;
            }
            case 34: {
                BoxPokemon *boxMon = lbl_8063D4D0->_550[1];
                fn_80253EDC(handle, element, 6, &quad);
                fn_800724DC(boxMon, &quad, element->_0c._5 | 0xffffff00);
                break;
            }
            case 35: {
                BoxPokemon *boxMon = lbl_8063D4D0->_550[1];
                fn_80253EDC(handle, element, 6, &quad);
                fn_800725C4(boxMon, &quad, element->_0c._5 | 0xffffff00);
                break;
            }
        }
    }
    if (lbl_8063D4D0->_030->_0018 > 2) {
        switch (id) {
            case 14: leftRound = 2; break;
            case 15: rightRound = 2; break;
            case 36: {
                BoxPokemon *boxMon = lbl_8063D4D0->_538[2];
                fn_8005CA00(boxMon);
                fn_80253F04(handle, element, 2, fn_8005CB24(boxMon, 0, &texCoords));
                fn_80253F04(handle, element, 1, &texCoords);
                break;
            }
            case 37: {
                BoxPokemon *boxMon = lbl_8063D4D0->_538[2];
                fn_80253EDC(handle, element, 6, &quad);
                fn_800724DC(boxMon, &quad, element->_0c._5 | 0xffffff00);
                break;
            }
            case 38: {
                BoxPokemon *boxMon = lbl_8063D4D0->_538[2];
                fn_80253EDC(handle, element, 6, &quad);
                fn_800725C4(boxMon, &quad, element->_0c._5 | 0xffffff00);
                break;
            }
            case 39: {
                BoxPokemon *boxMon = lbl_8063D4D0->_550[2];
                fn_8005CA00(boxMon);
                fn_80253F04(handle, element, 2, fn_8005CB24(boxMon, 0, &texCoords));
                fn_80253F04(handle, element, 1, &texCoords);
                break;
            }
            case 40: {
                BoxPokemon *boxMon = lbl_8063D4D0->_550[2];
                fn_80253EDC(handle, element, 6, &quad);
                fn_800724DC(boxMon, &quad, element->_0c._5 | 0xffffff00);
                break;
            }
            case 41: {
                BoxPokemon *boxMon = lbl_8063D4D0->_550[2];
                fn_80253EDC(handle, element, 6, &quad);
                fn_800725C4(boxMon, &quad, element->_0c._5 | 0xffffff00);
                break;
            }
        }
    }
    if (lbl_8063D4D0->_030->_0018 > 3) {
        switch (id) {
            case 18: leftRound = 3; break;
            case 19: rightRound = 3; break;
            case 42: {
                BoxPokemon *boxMon = lbl_8063D4D0->_538[3];
                fn_8005CA00(boxMon);
                fn_80253F04(handle, element, 2, fn_8005CB24(boxMon, 0, &texCoords));
                fn_80253F04(handle, element, 1, &texCoords);
                break;
            }
            case 43: {
                BoxPokemon *boxMon = lbl_8063D4D0->_538[3];
                fn_80253EDC(handle, element, 6, &quad);
                fn_800724DC(boxMon, &quad, element->_0c._5 | 0xffffff00);
                break;
            }
            case 44: {
                BoxPokemon *boxMon = lbl_8063D4D0->_538[3];
                fn_80253EDC(handle, element, 6, &quad);
                fn_800725C4(boxMon, &quad, element->_0c._5 | 0xffffff00);
                break;
            }
            case 45: {
                BoxPokemon *boxMon = lbl_8063D4D0->_550[3];
                fn_8005CA00(boxMon);
                fn_80253F04(handle, element, 2, fn_8005CB24(boxMon, 0, &texCoords));
                fn_80253F04(handle, element, 1, &texCoords);
                break;
            }
            case 46: {
                BoxPokemon *boxMon = lbl_8063D4D0->_550[3];
                fn_80253EDC(handle, element, 6, &quad);
                fn_800724DC(boxMon, &quad, element->_0c._5 | 0xffffff00);
                break;
            }
            case 47: {
                BoxPokemon *boxMon = lbl_8063D4D0->_550[3];
                fn_80253EDC(handle, element, 6, &quad);
                fn_800725C4(boxMon, &quad, element->_0c._5 | 0xffffff00);
                break;
            }
        }
    }
    if (lbl_8063D4D0->_030->_0018 > 4) {
        switch (id) {
            case 22: leftRound = 4; break;
            case 23: rightRound = 4; break;
            case 48: {
                BoxPokemon *boxMon = lbl_8063D4D0->_538[4];
                fn_8005CA00(boxMon);
                fn_80253F04(handle, element, 2, fn_8005CB24(boxMon, 0, &texCoords));
                fn_80253F04(handle, element, 1, &texCoords);
                break;
            }
            case 49: {
                BoxPokemon *boxMon = lbl_8063D4D0->_538[4];
                fn_80253EDC(handle, element, 6, &quad);
                fn_800724DC(boxMon, &quad, element->_0c._5 | 0xffffff00);
                break;
            }
            case 50: {
                BoxPokemon *boxMon = lbl_8063D4D0->_538[4];
                fn_80253EDC(handle, element, 6, &quad);
                fn_800725C4(boxMon, &quad, element->_0c._5 | 0xffffff00);
                break;
            }
            case 51: {
                BoxPokemon *boxMon = lbl_8063D4D0->_550[4];
                fn_8005CA00(boxMon);
                fn_80253F04(handle, element, 2, fn_8005CB24(boxMon, 0, &texCoords));
                fn_80253F04(handle, element, 1, &texCoords);
                break;
            }
            case 52: {
                BoxPokemon *boxMon = lbl_8063D4D0->_550[4];
                fn_80253EDC(handle, element, 6, &quad);
                fn_800724DC(boxMon, &quad, element->_0c._5 | 0xffffff00);
                break;
            }
            case 53: {
                BoxPokemon *boxMon = lbl_8063D4D0->_550[4];
                fn_80253EDC(handle, element, 6, &quad);
                fn_800725C4(boxMon, &quad, element->_0c._5 | 0xffffff00);
                break;
            }
        }
    }
    if (leftRound != 0xff) {
        GStexture *texture;
        switch (lbl_8063D4D0->_030->_0080[leftRound]) {
            case 0:
            default: texture = fn_8005AC60(0x3ea, 0x1a4b0c00); break;
            case 1:  texture = fn_8005AC60(0x3ea, 0x1a4a0c00); break;
            case 2:  texture = fn_8005AC60(0x3ea, 0x1a4c0c00); break;
        }
        texCoords._0[0][0] = texCoords._0[3][0] = texCoords._0[0][1] = texCoords._0[1][1] = 0.0f;
        texCoords._0[1][0] = texCoords._0[2][0] = texCoords._0[2][1] = texCoords._0[3][1] = 1.0f;
        fn_80253F04(handle, element, 2, texture);
        fn_80253F04(handle, element, 1, &texCoords);
    }
    if (rightRound != 0xff) {
        GStexture *texture;
        switch (lbl_8063D4D0->_030->_0080[rightRound]) {
            case 0:
            default: texture = fn_8005AC60(0x3ea, 0x1a4a0c00); break;
            case 1:  texture = fn_8005AC60(0x3ea, 0x1a4b0c00); break;
            case 2:  texture = fn_8005AC60(0x3ea, 0x1a4c0c00); break;
        }
        texCoords._0[0][0] = texCoords._0[3][0] = texCoords._0[0][1] = texCoords._0[1][1] = 0.0f;
        texCoords._0[1][0] = texCoords._0[2][0] = texCoords._0[2][1] = texCoords._0[3][1] = 1.0f;
        fn_80253F04(handle, element, 2, texture);
        fn_80253F04(handle, element, 1, &texCoords);
    }
}

// TODO Second callback of layout 0x1A5A: the numbers of three rounds.
void fn_80078FF8(s16 handle, Unk8025402C *element) {
    int id;
    void *value;
    Unk80250F18_88 *text;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 7:
            fn_80253E8C(handle, element, 5, &value);
            text = static_cast<Unk80250F18_88 *>(value);
            text->_0 = lbl_8063D4D0->_4b0[0];
            text->_4.r = element->_2;
            text->_4.g = element->_3;
            text->_4.b = element->_4;
            text->_4.a = element->_5;
            text->_9 = 0x84;
            fn_80253EB4(handle, element, 2, -2);
            break;
        case 23:
            fn_80253E8C(handle, element, 5, &value);
            text = static_cast<Unk80250F18_88 *>(value);
            text->_0 = lbl_8063D4D0->_4b0[1];
            text->_4.r = element->_2;
            text->_4.g = element->_3;
            text->_4.b = element->_4;
            text->_4.a = element->_5;
            text->_9 = 0x84;
            fn_80253EB4(handle, element, 2, -2);
            break;
        case 39:
            fn_80253E8C(handle, element, 5, &value);
            text = static_cast<Unk80250F18_88 *>(value);
            text->_0 = lbl_8063D4D0->_4b0[2];
            text->_4.r = element->_2;
            text->_4.g = element->_3;
            text->_4.b = element->_4;
            text->_4.a = element->_5;
            text->_9 = 0x84;
            fn_80253EB4(handle, element, 2, -2);
            break;
    }
}

// TODO Third callback of layout 0x1A5A: the results of three rounds, with two Pokemon on each side.
void fn_80079188(s16 handle, Unk802540F8 *element) {
    int id;
    Unk80058FD4 quad;
    Unk8005AF78 texCoords;
    u8 leftRound = 0xff;
    u8 rightRound = 0xff;
    u32 color;
    s32 x;
    s32 y;
    s32 width;
    s32 height;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 1: {
            u8 length = 0;
            fn_80253EDC(handle, element, 6, &quad);
            s32 x = quad._00[0];
            s32 y = quad._10[0];
            s32 width = quad._00[1] - quad._00[0];
            s32 height = quad._10[2] - quad._10[0];
            u32 color = element->_0c._5 | 0xffffff00;
            lbl_8063D4D0->_4c8[0] = 0;
            for (u8 i = 0; i < lbl_8063D4D0->_030->_0018; i++) {
                switch (lbl_8063D4D0->_030->_0080[i]) {
                    case 0:
                    case 3:
                        lbl_8063D4D0->_4c8[length] = 0x2605;
                        lbl_8063D4D0->_4c8[length + 1] = 0;
                        length++;
                        break;
                }
            }
            fn_802501AC(lbl_8063D4D0->_4c8, 1, x, y, width, height, color);
            break;
        }
        case 0: {
            u8 length = 0;
            fn_80253EDC(handle, element, 6, &quad);
            s32 x = quad._00[0];
            s32 y = quad._10[0];
            s32 width = quad._00[1] - quad._00[0];
            s32 height = quad._10[2] - quad._10[0];
            u32 color = element->_0c._5 | 0xffffff00;
            lbl_8063D4D0->_4e8[0] = 0;
            for (u8 i = 0; i < lbl_8063D4D0->_030->_0018; i++) {
                switch (lbl_8063D4D0->_030->_0080[i]) {
                    case 1:
                        lbl_8063D4D0->_4e8[length] = 0x2605;
                        lbl_8063D4D0->_4e8[length + 1] = 0;
                        length++;
                        break;
                }
            }
            fn_802501AC(lbl_8063D4D0->_4e8, 1, x, y, width, height, color);
            break;
        }
        case 4: {
            fn_80253EDC(handle, element, 6, &quad);
            x = quad._00[0];
            y = quad._10[0];
            width = quad._00[1] - quad._00[0];
            height = quad._10[2] - quad._10[0];
            color = element->_0c._5 | 0xffffff00;
            fn_8015C308(15, fn_800E5674(0, 0, &lbl_8063D4D0->_030->_044c[0]));
            fn_80250134(0x3f9, x, y, width, height, color);
            break;
        }
        case 5: {
            fn_80253EDC(handle, element, 6, &quad);
            s32 height;
            s32 width;
            s32 y;
            s32 x;
            x = quad._00[0];
            y = quad._10[0];
            width = quad._00[1] - quad._00[0];
            height = quad._10[2] - quad._10[0];
            color = element->_0c._5 | 0xffffff00;
            fn_8015C308(15, fn_800E5674(0, 0, &lbl_8063D4D0->_030->_1224[0]));
            fn_80250134(0x3f9, x, y, width, height, color);
            break;
        }
    }
    if (lbl_8063D4D0->_030->_0018 > 0) {
        switch (id) {
            case 8:  leftRound = 0; break;
            case 9:  rightRound = 0; break;
            case 10: {
                BoxPokemon *boxMon = lbl_8063D4D0->_538[0];
                fn_8005CA00(boxMon);
                fn_80253F04(handle, element, 2, fn_8005CB24(boxMon, 0, &texCoords));
                fn_80253F04(handle, element, 1, &texCoords);
                break;
            }
            case 11: {
                BoxPokemon *boxMon = lbl_8063D4D0->_538[0];
                fn_80253EDC(handle, element, 6, &quad);
                fn_800724DC(boxMon, &quad, element->_0c._5 | 0xffffff00);
                break;
            }
            case 12: {
                BoxPokemon *boxMon = lbl_8063D4D0->_538[0];
                fn_80253EDC(handle, element, 6, &quad);
                fn_800725C4(boxMon, &quad, element->_0c._5 | 0xffffff00);
                break;
            }
            case 16: {
                BoxPokemon *boxMon = lbl_8063D4D0->_538[1];
                fn_8005CA00(boxMon);
                fn_80253F04(handle, element, 2, fn_8005CB24(boxMon, 0, &texCoords));
                fn_80253F04(handle, element, 1, &texCoords);
                break;
            }
            case 17: {
                BoxPokemon *boxMon = lbl_8063D4D0->_538[1];
                fn_80253EDC(handle, element, 6, &quad);
                fn_800724DC(boxMon, &quad, element->_0c._5 | 0xffffff00);
                break;
            }
            case 18: {
                BoxPokemon *boxMon = lbl_8063D4D0->_538[1];
                fn_80253EDC(handle, element, 6, &quad);
                fn_800725C4(boxMon, &quad, element->_0c._5 | 0xffffff00);
                break;
            }
            case 13: {
                BoxPokemon *boxMon = lbl_8063D4D0->_550[0];
                fn_8005CA00(boxMon);
                fn_80253F04(handle, element, 2, fn_8005CB24(boxMon, 0, &texCoords));
                fn_80253F04(handle, element, 1, &texCoords);
                break;
            }
            case 14: {
                BoxPokemon *boxMon = lbl_8063D4D0->_550[0];
                fn_80253EDC(handle, element, 6, &quad);
                fn_800724DC(boxMon, &quad, element->_0c._5 | 0xffffff00);
                break;
            }
            case 15: {
                BoxPokemon *boxMon = lbl_8063D4D0->_550[0];
                fn_80253EDC(handle, element, 6, &quad);
                fn_800725C4(boxMon, &quad, element->_0c._5 | 0xffffff00);
                break;
            }
            case 19: {
                BoxPokemon *boxMon = lbl_8063D4D0->_550[1];
                fn_8005CA00(boxMon);
                fn_80253F04(handle, element, 2, fn_8005CB24(boxMon, 0, &texCoords));
                fn_80253F04(handle, element, 1, &texCoords);
                break;
            }
            case 20: {
                BoxPokemon *boxMon = lbl_8063D4D0->_550[1];
                fn_80253EDC(handle, element, 6, &quad);
                fn_800724DC(boxMon, &quad, element->_0c._5 | 0xffffff00);
                break;
            }
            case 21: {
                BoxPokemon *boxMon = lbl_8063D4D0->_550[1];
                fn_80253EDC(handle, element, 6, &quad);
                fn_800725C4(boxMon, &quad, element->_0c._5 | 0xffffff00);
                break;
            }
        }
    }
    if (lbl_8063D4D0->_030->_0018 > 1) {
        switch (id) {
            case 24: leftRound = 1; break;
            case 25: rightRound = 1; break;
            case 26: {
                BoxPokemon *boxMon = lbl_8063D4D0->_538[2];
                fn_8005CA00(boxMon);
                fn_80253F04(handle, element, 2, fn_8005CB24(boxMon, 0, &texCoords));
                fn_80253F04(handle, element, 1, &texCoords);
                break;
            }
            case 27: {
                BoxPokemon *boxMon = lbl_8063D4D0->_538[2];
                fn_80253EDC(handle, element, 6, &quad);
                fn_800724DC(boxMon, &quad, element->_0c._5 | 0xffffff00);
                break;
            }
            case 28: {
                BoxPokemon *boxMon = lbl_8063D4D0->_538[2];
                fn_80253EDC(handle, element, 6, &quad);
                fn_800725C4(boxMon, &quad, element->_0c._5 | 0xffffff00);
                break;
            }
            case 32: {
                BoxPokemon *boxMon = lbl_8063D4D0->_538[3];
                fn_8005CA00(boxMon);
                fn_80253F04(handle, element, 2, fn_8005CB24(boxMon, 0, &texCoords));
                fn_80253F04(handle, element, 1, &texCoords);
                break;
            }
            case 33: {
                BoxPokemon *boxMon = lbl_8063D4D0->_538[3];
                fn_80253EDC(handle, element, 6, &quad);
                fn_800724DC(boxMon, &quad, element->_0c._5 | 0xffffff00);
                break;
            }
            case 34: {
                BoxPokemon *boxMon = lbl_8063D4D0->_538[3];
                fn_80253EDC(handle, element, 6, &quad);
                fn_800725C4(boxMon, &quad, element->_0c._5 | 0xffffff00);
                break;
            }
            case 29: {
                BoxPokemon *boxMon = lbl_8063D4D0->_550[2];
                fn_8005CA00(boxMon);
                fn_80253F04(handle, element, 2, fn_8005CB24(boxMon, 0, &texCoords));
                fn_80253F04(handle, element, 1, &texCoords);
                break;
            }
            case 30: {
                BoxPokemon *boxMon = lbl_8063D4D0->_550[2];
                fn_80253EDC(handle, element, 6, &quad);
                fn_800724DC(boxMon, &quad, element->_0c._5 | 0xffffff00);
                break;
            }
            case 31: {
                BoxPokemon *boxMon = lbl_8063D4D0->_550[2];
                fn_80253EDC(handle, element, 6, &quad);
                fn_800725C4(boxMon, &quad, element->_0c._5 | 0xffffff00);
                break;
            }
            case 35: {
                BoxPokemon *boxMon = lbl_8063D4D0->_550[3];
                fn_8005CA00(boxMon);
                fn_80253F04(handle, element, 2, fn_8005CB24(boxMon, 0, &texCoords));
                fn_80253F04(handle, element, 1, &texCoords);
                break;
            }
            case 36: {
                BoxPokemon *boxMon = lbl_8063D4D0->_550[3];
                fn_80253EDC(handle, element, 6, &quad);
                fn_800724DC(boxMon, &quad, element->_0c._5 | 0xffffff00);
                break;
            }
            case 37: {
                BoxPokemon *boxMon = lbl_8063D4D0->_550[3];
                fn_80253EDC(handle, element, 6, &quad);
                fn_800725C4(boxMon, &quad, element->_0c._5 | 0xffffff00);
                break;
            }
        }
    }
    if (lbl_8063D4D0->_030->_0018 > 2) {
        switch (id) {
            case 40: leftRound = 2; break;
            case 41: rightRound = 2; break;
            case 42: {
                BoxPokemon *boxMon = lbl_8063D4D0->_538[4];
                fn_8005CA00(boxMon);
                fn_80253F04(handle, element, 2, fn_8005CB24(boxMon, 0, &texCoords));
                fn_80253F04(handle, element, 1, &texCoords);
                break;
            }
            case 43: {
                BoxPokemon *boxMon = lbl_8063D4D0->_538[4];
                fn_80253EDC(handle, element, 6, &quad);
                fn_800724DC(boxMon, &quad, element->_0c._5 | 0xffffff00);
                break;
            }
            case 44: {
                BoxPokemon *boxMon = lbl_8063D4D0->_538[4];
                fn_80253EDC(handle, element, 6, &quad);
                fn_800725C4(boxMon, &quad, element->_0c._5 | 0xffffff00);
                break;
            }
            case 48: {
                BoxPokemon *boxMon = lbl_8063D4D0->_538[5];
                fn_8005CA00(boxMon);
                fn_80253F04(handle, element, 2, fn_8005CB24(boxMon, 0, &texCoords));
                fn_80253F04(handle, element, 1, &texCoords);
                break;
            }
            case 49: {
                BoxPokemon *boxMon = lbl_8063D4D0->_538[5];
                fn_80253EDC(handle, element, 6, &quad);
                fn_800724DC(boxMon, &quad, element->_0c._5 | 0xffffff00);
                break;
            }
            case 50: {
                BoxPokemon *boxMon = lbl_8063D4D0->_538[5];
                fn_80253EDC(handle, element, 6, &quad);
                fn_800725C4(boxMon, &quad, element->_0c._5 | 0xffffff00);
                break;
            }
            case 45: {
                BoxPokemon *boxMon = lbl_8063D4D0->_550[4];
                fn_8005CA00(boxMon);
                fn_80253F04(handle, element, 2, fn_8005CB24(boxMon, 0, &texCoords));
                fn_80253F04(handle, element, 1, &texCoords);
                break;
            }
            case 46: {
                BoxPokemon *boxMon = lbl_8063D4D0->_550[4];
                fn_80253EDC(handle, element, 6, &quad);
                fn_800724DC(boxMon, &quad, element->_0c._5 | 0xffffff00);
                break;
            }
            case 47: {
                BoxPokemon *boxMon = lbl_8063D4D0->_550[4];
                fn_80253EDC(handle, element, 6, &quad);
                fn_800725C4(boxMon, &quad, element->_0c._5 | 0xffffff00);
                break;
            }
            case 51: {
                BoxPokemon *boxMon = lbl_8063D4D0->_550[5];
                fn_8005CA00(boxMon);
                fn_80253F04(handle, element, 2, fn_8005CB24(boxMon, 0, &texCoords));
                fn_80253F04(handle, element, 1, &texCoords);
                break;
            }
            case 52: {
                BoxPokemon *boxMon = lbl_8063D4D0->_550[5];
                fn_80253EDC(handle, element, 6, &quad);
                fn_800724DC(boxMon, &quad, element->_0c._5 | 0xffffff00);
                break;
            }
            case 53: {
                BoxPokemon *boxMon = lbl_8063D4D0->_550[5];
                fn_80253EDC(handle, element, 6, &quad);
                fn_800725C4(boxMon, &quad, element->_0c._5 | 0xffffff00);
                break;
            }
        }
    }
    if (leftRound != 0xff) {
        GStexture *texture;
        switch (lbl_8063D4D0->_030->_0080[leftRound]) {
            case 0:
            default: texture = fn_8005AC60(0x3ea, 0x1a4b0c00); break;
            case 1:  texture = fn_8005AC60(0x3ea, 0x1a4a0c00); break;
            case 2:  texture = fn_8005AC60(0x3ea, 0x1a4c0c00); break;
        }
        texCoords._0[0][0] = texCoords._0[3][0] = texCoords._0[0][1] = texCoords._0[1][1] = 0.0f;
        texCoords._0[1][0] = texCoords._0[2][0] = texCoords._0[2][1] = texCoords._0[3][1] = 1.0f;
        fn_80253F04(handle, element, 2, texture);
        fn_80253F04(handle, element, 1, &texCoords);
    }
    if (rightRound != 0xff) {
        GStexture *texture;
        switch (lbl_8063D4D0->_030->_0080[rightRound]) {
            case 0:
            default: texture = fn_8005AC60(0x3ea, 0x1a4a0c00); break;
            case 1:  texture = fn_8005AC60(0x3ea, 0x1a4b0c00); break;
            case 2:  texture = fn_8005AC60(0x3ea, 0x1a4c0c00); break;
        }
        texCoords._0[0][0] = texCoords._0[3][0] = texCoords._0[0][1] = texCoords._0[1][1] = 0.0f;
        texCoords._0[1][0] = texCoords._0[2][0] = texCoords._0[2][1] = texCoords._0[3][1] = 1.0f;
        fn_80253F04(handle, element, 2, texture);
        fn_80253F04(handle, element, 1, &texCoords);
    }
}

// TODO Second callback of layout 0x1B27: texts of the menu to battle again after a loss or a draw, with Perfect
// Points.
void fn_80079FDC(s16 handle, Unk8025402C *element) {
    int id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 4: fn_80253EB4(handle, element, 2, 0x2ef2); break;
        case 5:
            fn_8015C308(23, reinterpret_cast<const void *>(lbl_8063D4D0->_030->_001a));
            fn_80253EB4(handle, element, 2, 0x2ef3);
            break;
        case 7:  fn_80253EB4(handle, element, 2, 0x2ef4); break;
        case 9:  fn_80253EB4(handle, element, 2, 0x2ef5); break;
        case 11: fn_80253EB4(handle, element, 2, 0x2ef6); break;
    }
}

// TODO Third callback of layout 0x1B27: its two buttons.
void fn_8007A0CC(s16 handle, Unk802540F8 *element) {
    int id;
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

// TODO Second callback of layout 0x1B26: texts of the menu between two battles (continue, save, retire).
void fn_8007A16C(s16 handle, Unk8025402C *element) {
    int id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 8:  fn_80253EB4(handle, element, 2, 0x2ef7); break;
        case 6:  fn_80253EB4(handle, element, 2, lbl_8063D4D0->_418); break;
        case 10: fn_80253EB4(handle, element, 2, 0x2ef8); break;
        case 14: fn_80253EB4(handle, element, 2, 0x2efa); break;
        case 11:
            if (lbl_8063D4D0->_030->_000c == 0 && !fn_8015E610()) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
    }
}

// TODO Third callback of layout 0x1B26: its three buttons.
void fn_8007A27C(s16 handle, Unk802540F8 *element) {
    int id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 4:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(1, &quad);
            break;
        case 3:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(2, &quad);
            break;
        case 2:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(3, &quad);
            break;
        case 12: {
            fn_80253EDC(handle, element, 6, &quad);
            u32 alpha = element->_0c._5;
            BOOL isEnabled = fn_8015E610();
            u32 color = alpha | 0x3f3f3f00;
            if (isEnabled) {
                color = alpha | 0xffffff00;
            }
            s32 x = quad._00[0];
            s32 y = quad._10[0];
            s32 width = quad._00[1] - quad._00[0];
            s32 height = quad._10[2] - quad._10[0];
            if (fn_80058BA4() == 2) {
                y -= 18;
            }
            fn_80250134(0x2ef9, x, y, width, height, color);
            break;
        }
    }
}

// TODO Second callback of layout 0x1CE9: texts of the save.
void fn_8007A400(s16 handle, Unk8025402C *element) {
    int id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 5: fn_80253EB4(handle, element, 2, 0x2f08); break;
        case 9: fn_80253EB4(handle, element, 2, 0x2f2d); break;
        case 8: fn_80253EB4(handle, element, 2, 0x2f2e); break;
        case 7: fn_80253EB4(handle, element, 2, 0x2f2f); break;
        case 3: {
            u32 message = 0;
            switch (fn_8015F748()) {
                case 0: message = 0x2f29; break;
                case 1: message = 0x2f2a; break;
                case 2: message = 0x2f2b; break;
                case 3: message = 0x2f2c; break;
            }
            fn_80253EB4(handle, element, 2, message);
            break;
        }
    }
}

// TODO Third callback of layout 0x1CE9: name, time of play and number 8 of the save, and its buttons.
void fn_8007A530(s16 handle, Unk802540F8 *element) {
    int id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 12: {
            fn_80253EDC(handle, element, 6, &quad);
            s32 height;
            s32 width;
            s32 y;
            s32 x;
            u32 color;
            x = quad._00[0];
            y = quad._10[0];
            width = quad._00[1] - quad._00[0];
            height = quad._10[2] - quad._10[0];
            color = element->_0c._5 | 0xffffff00;
            fn_8015C308(14, lbl_8063D4D0->_3f4->_00010._00);
            fn_80250134(0x2f30, x, y, width, height, color);
            break;
        }
        case 11: {
            fn_80253EDC(handle, element, 6, &quad);
            s32 height;
            s32 width;
            s32 y;
            s32 x;
            u32 color;
            x = quad._00[0];
            y = quad._10[0];
            width = quad._00[1] - quad._00[0];
            height = quad._10[2] - quad._10[0];
            color = element->_0c._5 | 0xffffff00;
            fn_8015C308(6, reinterpret_cast<const void *>(static_cast<u32>(lbl_8063D4D0->_3f4->_8)));
            fn_80250134(0x2f31, x, y, width, height, color);
            break;
        }
        case 10: {
            fn_80253EDC(handle, element, 6, &quad);
            s32 height;
            s32 width;
            s32 y;
            s32 x;
            u32 color;
            x = quad._00[0];
            y = quad._10[0];
            width = quad._00[1] - quad._00[0];
            height = quad._10[2] - quad._10[0];
            color = element->_0c._5 | 0xffffff00;
            fn_8015C308(0x68, reinterpret_cast<const void *>(fn_80162A90(8)));
            fn_80250134(0x2f32, x, y, width, height, color);
            break;
        }
        case 1:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(3, &quad);
            break;
        case 2:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(4, &quad);
            break;
        case 14: {
            fn_80253EDC(handle, element, 6, &quad);
            u32 color = element->_0c._5 | 0xffffff00;
            s32 x = quad._00[0];
            s32 y = quad._10[0];
            s32 width = quad._00[1] - quad._00[0];
            s32 height = quad._10[2] - quad._10[0];
            fn_80250134(0x2efe, x, y, width, height, color);
            break;
        }
        case 16: {
            fn_80253EDC(handle, element, 6, &quad);
            u32 color = element->_0c._5 | 0xffffff00;
            s32 x = quad._00[0];
            s32 y = quad._10[0];
            s32 width = quad._00[1] - quad._00[0];
            s32 height = quad._10[2] - quad._10[0];
            fn_80250134(0x2eff, x, y, width, height, color);
            break;
        }
    }
}

// TODO Second callback of layout 0x2186: texts of the menu when Unk8011C974::_000c is 2.
void fn_8007A8AC(s16 handle, Unk8025402C *element) {
    int id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 5: fn_80253EB4(handle, element, 2, 0x2ef7); break;
        case 7:
            switch (lbl_8063D4D0->_3f9) {
                case 1: fn_80253EB4(handle, element, 2, 0x46c1); break;
                case 2: fn_80253EB4(handle, element, 2, 0x46c2); break;
                case 3: fn_80253EB4(handle, element, 2, 0x502f); break;
                case 4: fn_80253EB4(handle, element, 2, 0x46c3); break;
            }
            break;
        case 10: fn_80253EB4(handle, element, 2, 0x46bd); break;
        case 12: fn_80253EB4(handle, element, 2, 0x46be); break;
        case 14:
            if (fn_80058BA4() == 2) {
                element->_24[1] = 28.0f;
            }
            fn_80253EB4(handle, element, 2, 0x502c);
            break;
        case 16: fn_80253EB4(handle, element, 2, 0x46bf); break;
    }
}

// TODO Third callback of layout 0x2186: its four buttons.
void fn_8007AA34(s16 handle, Unk802540F8 *element) {
    int id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 4:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(1, &quad);
            break;
        case 3:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(2, &quad);
            break;
        case 2:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(3, &quad);
            break;
        case 1:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(4, &quad);
            break;
    }
}

// TODO Second callback of layout 0x21D0: texts of the menu when Unk8011C974::_000c is 1.
void fn_8007AB28(s16 handle, Unk8025402C *element) {
    int id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 7: fn_80253EB4(handle, element, 2, 0x2ef7); break;
        case 5: fn_80253EB4(handle, element, 2, lbl_8063D4D0->_418); break;
        case 9: fn_80253EB4(handle, element, 2, 0x502b); break;
        case 11:
            if (fn_80058BA4() == 2) {
                element->_24[1] = 28.0f;
            }
            fn_80253EB4(handle, element, 2, 0x502c);
            break;
        case 13: fn_80253EB4(handle, element, 2, 0x502d); break;
    }
}

// TODO Third callback of layout 0x21D0: its three buttons.
void fn_8007AC24(s16 handle, Unk802540F8 *element) {
    int id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 3:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(1, &quad);
            break;
        case 2:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(2, &quad);
            break;
        case 1:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(3, &quad);
            break;
    }
}

// TODO Second callback of layout 0x2398: texts of the menu after a battle by Wi-Fi.
void fn_8007ACF0(s16 handle, Unk8025402C *element) {
    int id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 4: {
            u32 message;
            if (lbl_8063D4D0->_508[2] == 0) {
                message = 0x50a5;
            } else if (lbl_8063D4D0->_508[4] == 0) {
                message = 0x5128;
            } else {
                message = lbl_8063D4D0->_3f9 == 1 ? 0x531b : 0x531c;
            }
            fn_80253EB4(handle, element, 2, static_cast<u16>(message));
            break;
        }
        case 6: {
            u16 message;
            if (lbl_8063D4D0->_508[2] == 0) {
                message = 0x50a4;
            } else if (lbl_8063D4D0->_508[4] == 0) {
                message = 0x5127;
            } else {
                message = 0x531a;
            }
            fn_80253EB4(handle, element, 2, message);
            break;
        }
        case 8:  fn_80253EB4(handle, element, 2, 0x2ef4); break;
        case 10: fn_80253EB4(handle, element, 2, 0x2ef5); break;
    }
}

// TODO Third callback of layout 0x2398: its buttons and the time left.
void fn_8007AE24(s16 handle, Unk802540F8 *element) {
    int id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    if (lbl_8063D4D0->_508[2] != 0 && lbl_8063D4D0->_508[4] != 0) {
        switch (id) {
            case 5:
                element->_38[4] -= 20.0f;
                element->_38[5] -= 20.0f;
                element->_38[6] += 11.0f;
                element->_38[7] += 11.0f;
                break;
            case 6:
                element->_38[4] -= 20.0f;
                element->_38[5] -= 20.0f;
                break;
            case 3:
            case 4:
                element->_38[4] -= 15.0f;
                element->_38[5] -= 15.0f;
                element->_38[6] += 5.0f;
                element->_38[7] += 5.0f;
                break;
        }
    }
    switch (id) {
        case 0:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(1, &quad);
            break;
        case 1:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(2, &quad);
            break;
        case 11:
            if (lbl_8063D4D0->_508[2] != 2) {
                fn_80253EDC(handle, element, 6, &quad);
                u32 color = element->_0c._5 | 0xffffff00;
                s32 x = quad._00[0];
                s32 y = quad._10[0];
                s32 width = quad._00[1] - quad._00[0];
                s32 height = quad._10[2] - quad._10[0];
                fn_8015C308(8, reinterpret_cast<const void *>(lbl_8063D4D0->_508[1]));
                fn_80250134(0x3ed, x, y, width, height, color);
            }
            break;
    }
}

// TODO Second callback of layout 0x1CF3: texts of the screen that ends a won challenge.
void fn_8007B050(s16 handle, Unk8025402C *element) {
    int id;
    void *value;
    Unk80250F18_88 *text;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 0:
            fn_80253E8C(handle, element, 5, &value);
            text = static_cast<Unk80250F18_88 *>(value);
            text->_0 = lbl_8063D4D0->_034;
            text->_4.r = element->_2;
            text->_4.g = element->_3;
            text->_4.b = element->_4;
            text->_4.a = element->_5;
            text->_9 = 0x9c;
            fn_80253EB4(handle, element, 2, -2);
            break;
        case 1:
            fn_80253E8C(handle, element, 5, &value);
            text = static_cast<Unk80250F18_88 *>(value);
            text->_0 = lbl_8063D4D0->_034;
            text->_4.r = element->_2;
            text->_4.g = element->_3;
            text->_4.b = element->_4;
            text->_4.a = element->_5;
            text->_9 = 0x84;
            fn_80253EB4(handle, element, 2, -2);
            break;
        case 2:
            fn_80253E8C(handle, element, 5, &value);
            text = static_cast<Unk80250F18_88 *>(value);
            text->_0 = lbl_8063D4D0->_084;
            text->_4.r = element->_2;
            text->_4.g = element->_3;
            text->_4.b = element->_4;
            text->_4.a = element->_5;
            text->_9 = 0x9c;
            fn_80253EB4(handle, element, 2, -2);
            break;
        case 3:
            fn_80253E8C(handle, element, 5, &value);
            text = static_cast<Unk80250F18_88 *>(value);
            text->_0 = lbl_8063D4D0->_084;
            text->_4.r = element->_2;
            text->_4.g = element->_3;
            text->_4.b = element->_4;
            text->_4.a = element->_5;
            text->_9 = 0x84;
            fn_80253EB4(handle, element, 2, -2);
            break;
        case 4:
            fn_80253E8C(handle, element, 5, &value);
            text = static_cast<Unk80250F18_88 *>(value);
            text->_0 = lbl_8063D4D0->_0d4;
            text->_4.r = element->_2;
            text->_4.g = element->_3;
            text->_4.b = element->_4;
            text->_4.a = element->_5;
            text->_9 = 0x9c;
            if (lbl_8063D4D0->_030->_000c == 2) {
                element->_24[3] = 64.0f;
            }
            fn_80253EB4(handle, element, 2, -2);
            break;
        case 5:
            fn_80253E8C(handle, element, 5, &value);
            text = static_cast<Unk80250F18_88 *>(value);
            text->_0 = lbl_8063D4D0->_0d4;
            text->_4.r = element->_2;
            text->_4.g = element->_3;
            text->_4.b = element->_4;
            text->_4.a = element->_5;
            text->_9 = 0x84;
            if (lbl_8063D4D0->_030->_000c == 2) {
                element->_24[3] = 64.0f;
            }
            fn_80253EB4(handle, element, 2, -2);
            break;
    }
}

// TODO Third callback of layout 0x1CF3: textures of the screen that ends a won challenge.
void fn_8007B35C(s16 handle, Unk802540F8 *element) {
    int id;
    fn_80253EDC(handle, element, 3, &id);
    if (lbl_8063D4D0->_030->_0004_23) {
        switch (id) {
            case 4:
            case 5:
                if (element->_38[7] - element->_38[4] >= 10.0f) {
                    element->_38[4] += 4.5f;
                    element->_38[5] += 4.5f;
                    element->_38[6] -= 4.5f;
                    element->_38[7] -= 4.5f;
                }
                break;
        }
    }
    switch (id) {
        case 0:
            fn_80250644(fn_8005AC60(0x3f7, lbl_8040C9E4[lbl_8063D4D0->_018]),
                        lbl_8063D4D0->_354[0],
                        lbl_8063D4D0->_37c[0],
                        lbl_8063D4D0->_3a4[0],
                        lbl_8063D4D0->_3cc[0]);
            break;
        case 1: break;
        case 2:
            fn_80250644(fn_8005AC60(0x3f7, lbl_8040C9E4[lbl_8063D4D0->_018]),
                        lbl_8063D4D0->_354[0],
                        lbl_8063D4D0->_37c[0],
                        lbl_8063D4D0->_3a4[0],
                        lbl_8063D4D0->_3cc[0]);
            break;
        case 3: break;
        case 4:
            fn_80250644(fn_8005AC60(0x3ea, 0x1bad0c00),
                        lbl_8063D4D0->_354[0],
                        lbl_8063D4D0->_37c[0],
                        lbl_8063D4D0->_3a4[0],
                        lbl_8063D4D0->_3cc[0]);
            break;
        case 5: break;
    }
}

// TODO Second callback of layout 0x1BBE: text of a lost battle.
void fn_8007B4D8(s16 handle, Unk8025402C *element) {
    int id;
    void *value;
    Unk80250F18_88 *text;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 0:
        case 1:
            fn_80253E8C(handle, element, 5, &value);
            text = static_cast<Unk80250F18_88 *>(value);
            text->_0 = lbl_8063D4D0->_0d4;
            text->_4.r = element->_2;
            text->_4.g = element->_3;
            text->_4.b = element->_4;
            text->_4.a = element->_5;
            text->_9 = 0x9c;
            fn_80253EB4(handle, element, 2, -2);
            break;
        case 2:
            fn_80253E8C(handle, element, 5, &value);
            text = static_cast<Unk80250F18_88 *>(value);
            text->_0 = lbl_8063D4D0->_0d4;
            text->_4.r = element->_2;
            text->_4.g = element->_3;
            text->_4.b = element->_4;
            text->_4.a = element->_5;
            text->_9 = 0x84;
            fn_80253EB4(handle, element, 2, -2);
            break;
    }
}

/* 0x8040CE40 */ static u32 lbl_8040CE40[4] = {0x1bad0c00, 0x1bac0c00, 0x1bab0c00, 0x1bad0c00};

// TODO Third callback of layout 0x1BBE: texture of the result.
void fn_8007B5F8(s16 handle, Unk802540F8 *element) {
    int id;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 0:
        case 1:
            fn_80250644(fn_8005AC60(0x3ea, lbl_8040CE40[lbl_8063D4D0->_028 & 0x7f]),
                        lbl_8063D4D0->_354[0],
                        lbl_8063D4D0->_37c[0],
                        lbl_8063D4D0->_3a4[0],
                        lbl_8063D4D0->_3cc[0]);
            element->_38[4] += 5.0f;
            element->_38[6] -= 5.0f;
            break;
        case 2:
            element->_38[4] += 5.0f;
            element->_38[6] -= 5.0f;
            break;
    }
}

// TODO Second callback of layout 0x1BA8: text of the result of a battle.
void fn_8007B6C4(s16 handle, Unk8025402C *element) {
    int id;
    void *value;
    Unk80250F18_88 *text;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 0:
        case 1:
            fn_80253E8C(handle, element, 5, &value);
            text = static_cast<Unk80250F18_88 *>(value);
            text->_0 = lbl_8063D4D0->_0d4;
            text->_4.r = element->_2;
            text->_4.g = element->_3;
            text->_4.b = element->_4;
            text->_4.a = element->_5;
            text->_9 = 0x9c;
            fn_80253EB4(handle, element, 2, -2);
            break;
        case 2:
            fn_80253E8C(handle, element, 5, &value);
            text = static_cast<Unk80250F18_88 *>(value);
            text->_0 = lbl_8063D4D0->_0d4;
            text->_4.r = element->_2;
            text->_4.g = element->_3;
            text->_4.b = element->_4;
            text->_4.a = element->_5;
            text->_9 = 0x84;
            fn_80253EB4(handle, element, 2, -2);
            break;
    }
}

// TODO Third callback of layout 0x1BA8: texture of the result.
void fn_8007B7E4(s16 handle, Unk802540F8 *element) {
    int id;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 0:
        case 1:
            fn_80250644(fn_8005AC60(0x3ea, lbl_8040CE40[lbl_8063D4D0->_028 & 0x7f]),
                        lbl_8063D4D0->_354[0],
                        lbl_8063D4D0->_37c[0],
                        lbl_8063D4D0->_3a4[0],
                        lbl_8063D4D0->_3cc[0]);
            break;
        case 2: break;
    }
}

// TODO Second callback of layout 0x1BAF: text of fn_800740BC.
void fn_8007B868(s16 handle, Unk8025402C *element) {
    int id;
    void *value;
    Unk80250F18_88 *text;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 0:
            fn_80253E8C(handle, element, 5, &value);
            text = static_cast<Unk80250F18_88 *>(value);
            text->_0 = lbl_8063D4D0->_124;
            text->_4.r = element->_2;
            text->_4.g = element->_3;
            text->_4.b = element->_4;
            text->_4.a = element->_5;
            text->_9 = 0x9c;
            fn_80253EB4(handle, element, 2, -2);
            break;
        case 1:
            fn_80253E8C(handle, element, 5, &value);
            text = static_cast<Unk80250F18_88 *>(value);
            text->_0 = lbl_8063D4D0->_124;
            text->_4.r = element->_2;
            text->_4.g = element->_3;
            text->_4.b = element->_4;
            text->_4.a = element->_5;
            text->_9 = 0x84;
            fn_80253EB4(handle, element, 2, -2);
            break;
    }
}

// TODO Third callback of layout 0x1BAF: its texture.
void fn_8007B988(s16 handle, Unk802540F8 *element) {
    int id;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 0:
            fn_80250644(fn_8005AC60(0x3ea, 0x1bb00c00),
                        lbl_8063D4D0->_354[0],
                        lbl_8063D4D0->_37c[0],
                        lbl_8063D4D0->_3a4[0],
                        lbl_8063D4D0->_3cc[0]);
            break;
    }
}

// TODO Second callback of layout 0x1BA9.
void fn_8007B9F4(s16 handle, Unk8025402C *element) {}

// TODO Third callback of layout 0x1BA9: keeps the texture coordinates for fn_80250644.
void fn_8007B9F8(s16 handle, Unk802540F8 *element) {
    int id;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 0:
            lbl_8063D4D0->_354[0] = element->_58[0];
            lbl_8063D4D0->_37c[0] = element->_58[1];
            lbl_8063D4D0->_3a4[0] = element->_58[4] - element->_58[0];
            lbl_8063D4D0->_3cc[0] = element->_58[5] - element->_58[1];
            break;
    }
}

// TODO Second callback of layout 0x1BAA.
void fn_8007BA80(s16 handle, Unk8025402C *element) {}

// TODO Third callback of layout 0x1BAA: keeps the texture coordinates for fn_80250644.
void fn_8007BA84(s16 handle, Unk802540F8 *element) {
    int id;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 0:
            lbl_8063D4D0->_354[0] = element->_58[0];
            lbl_8063D4D0->_37c[0] = element->_58[1];
            lbl_8063D4D0->_3a4[0] = element->_58[4] - element->_58[0];
            lbl_8063D4D0->_3cc[0] = element->_58[5] - element->_58[1];
            break;
    }
}

// TODO Second callback of layout 0x1A96: texts of fn_80073EB8.
void fn_8007BB0C(s16 handle, Unk8025402C *element) {
    int id;
    void *value;
    Unk80250F18_88 *text;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 2:
            fn_80253E8C(handle, element, 5, &value);
            text = static_cast<Unk80250F18_88 *>(value);
            text->_0 = lbl_8063D4D0->_034;
            text->_4.r = element->_2;
            text->_4.g = element->_3;
            text->_4.b = element->_4;
            text->_4.a = element->_5;
            text->_9 = 0x9c;
            fn_80253EB4(handle, element, 2, -2);
            break;
        case 3:
            fn_80253E8C(handle, element, 5, &value);
            text = static_cast<Unk80250F18_88 *>(value);
            text->_0 = lbl_8063D4D0->_034;
            text->_4.r = element->_2;
            text->_4.g = element->_3;
            text->_4.b = element->_4;
            text->_4.a = element->_5;
            text->_9 = 0x84;
            fn_80253EB4(handle, element, 2, -2);
            break;
        case 4:
            fn_80253E8C(handle, element, 5, &value);
            text = static_cast<Unk80250F18_88 *>(value);
            text->_0 = lbl_8063D4D0->_084;
            text->_4.r = element->_2;
            text->_4.g = element->_3;
            text->_4.b = element->_4;
            text->_4.a = element->_5;
            text->_9 = 0x9c;
            fn_80253EB4(handle, element, 2, -2);
            break;
        case 5:
            fn_80253E8C(handle, element, 5, &value);
            text = static_cast<Unk80250F18_88 *>(value);
            text->_0 = lbl_8063D4D0->_084;
            text->_4.r = element->_2;
            text->_4.g = element->_3;
            text->_4.b = element->_4;
            text->_4.a = element->_5;
            text->_9 = 0x84;
            fn_80253EB4(handle, element, 2, -2);
            break;
        case 0:
            if (lbl_8063D4D0->_030->_000c == 4) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 1: break;
    }
}

// TODO Third callback of layout 0x1A96: texture of the colosseum, and the round.
void fn_8007BD3C(s16 handle, Unk802540F8 *element) {
    int id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 2:
            fn_80250644(fn_8005AC60(0x3f7, lbl_8040C9E4[lbl_8063D4D0->_018]),
                        lbl_8063D4D0->_354[0],
                        lbl_8063D4D0->_37c[0],
                        lbl_8063D4D0->_3a4[0],
                        lbl_8063D4D0->_3cc[0]);
            break;
        case 3: break;
        case 4:
            fn_80250644(fn_8005AC60(0x3f7, lbl_8040C9E4[lbl_8063D4D0->_018]),
                        lbl_8063D4D0->_354[0],
                        lbl_8063D4D0->_37c[0],
                        lbl_8063D4D0->_3a4[0],
                        lbl_8063D4D0->_3cc[0]);
            break;
        case 5: break;
        case 1:
            if (lbl_8063D4D0->_030->_000c != 4) {
                fn_80253EDC(handle, element, 6, &quad);
                u32 color = element->_0c._5 | 0xffffff00;
                s32 x = quad._00[0];
                s32 y = quad._10[0];
                s32 width = quad._00[1] - quad._00[0];
                s32 height = quad._10[2] - quad._10[0];
                if (lbl_8063D4D0->_030->_000c == 2) {
                    if (lbl_8063D4D0->_030->_0004_23) {
                        fn_80250134(0x5210, x, y, width, height, color);
                    } else {
                        fn_80250134(0x520f, x, y, width, height, color);
                    }
                } else if (lbl_8063D4D0->_030->_000c == 1) {
                    if (lbl_8063D4D0->_030->_001b == 1) {
                        fn_80250134(0x521a, x, y, width, height, color);
                    } else {
                        fn_80250134(0x520f, x, y, width, height, color);
                    }
                } else {
                    switch (lbl_8063D4D0->_030->_0000_26_25) {
                        case 0:
                            fn_8015C308(27, reinterpret_cast<const void *>(lbl_8063D4D0->_030->_0016));
                            fn_80250134(0x2a13, x, y, width, height, color);
                            break;
                        case 1:
                            if (lbl_8063D4D0->_030->_0014 == 5) {
                                fn_80250134(0x2a18, x, y, width, height, color);
                            } else {
                                fn_80250134(0x2a22, x, y, width, height, color);
                            }
                            break;
                        case 2: fn_80250134(0x2a23, x, y, width, height, color); break;
                    }
                }
            }
            break;
    }
}

// TODO Third callback of layout 0x1A97: keeps the texture coordinates for fn_80250644.
void fn_8007C00C(s16 handle, Unk802540F8 *element) {
    int id;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 0:
            lbl_8063D4D0->_354[0] = element->_58[0];
            lbl_8063D4D0->_37c[0] = element->_58[1];
            lbl_8063D4D0->_3a4[0] = element->_58[4] - element->_58[0];
            lbl_8063D4D0->_3cc[0] = element->_58[5] - element->_58[1];
            break;
    }
}

// TODO Second callback of layout 0x27BA: text of fn_800741F8.
void fn_8007C094(s16 handle, Unk8025402C *element) {
    int id;
    void *value;
    Unk80250F18_88 *text;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 0:
            fn_80253E8C(handle, element, 5, &value);
            text = static_cast<Unk80250F18_88 *>(value);
            text->_0 = lbl_8063D4D0->_174;
            text->_4.r = element->_2;
            text->_4.g = element->_3;
            text->_4.b = element->_4;
            text->_4.a = element->_5;
            text->_9 = 0x9c;
            fn_80253EB4(handle, element, 2, -2);
            break;
        case 1:
            fn_80253E8C(handle, element, 5, &value);
            text = static_cast<Unk80250F18_88 *>(value);
            text->_0 = lbl_8063D4D0->_174;
            text->_4.r = element->_2;
            text->_4.g = element->_3;
            text->_4.b = element->_4;
            text->_4.a = element->_5;
            text->_9 = 0x84;
            fn_80253EB4(handle, element, 2, -2);
            break;
    }
}

// TODO Third callback of layout 0x27BA: its texture.
void fn_8007C1B4(s16 handle, Unk802540F8 *element) {
    int id;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 0:
            fn_80250644(fn_8005AC60(0x3ea, 0x1bb00c00),
                        lbl_8063D4D0->_354[0],
                        lbl_8063D4D0->_37c[0],
                        lbl_8063D4D0->_3a4[0],
                        lbl_8063D4D0->_3cc[0]);
            break;
        case 1: break;
    }
}

// TODO Second callback of layout 0x44B: message 0x5243.
void fn_8007C22C(s16 handle, Unk8025402C *element) {
    int id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 1: fn_80253EB4(handle, element, 2, 0x5243); break;
    }
}

// TODO Third callback of layout 0x44B.
void fn_8007C290(s16 handle, Unk802540F8 *element) {}

// TODO Second callback of layout 0x450: its two texts.
void fn_8007C294(s16 handle, Unk8025402C *element) {
    int id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 3: fn_800B9A64(handle, element, 0x2ef4, lbl_8047A920[0], 1); break;
        case 4: break;
        case 5: fn_800B9A64(handle, element, 0x2ef5, lbl_8047A920[1], 1); break;
    }
}

// TODO Third callback of layout 0x450: its two buttons.
void fn_8007C33C(s16 handle, Unk802540F8 *element) {
    int id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 0:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(1, &quad);
            break;
        case 1:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(2, &quad);
            break;
    }
}

// TODO Name; called with whether the challenge of the colosseum is won.
void fn_8007C3DC(BOOL arg0) {
    fn_8007C3E0(arg0);
}

// TODO Counts a won or lost challenge in the variables of the colosseum.
void fn_8007C3E0(BOOL arg0) {
    Unk8011C974 *state = fn_8011C974();
    switch (state->_0010) {
        case 0x3e8:
            if (state->_0014 == 0) {
                fn_8007C734(0x23, 0x19c, 0x3d, arg0);
            } else {
                fn_8007C734(0x1b1, 0x19d, 0x3e, arg0);
            }
            break;
        case 0x3e9:
            if (state->_009a == 1) {
                fn_8007C734(0x24, 0x19e, 0x3f, arg0);
            } else {
                fn_8007C734(0x1b2, 0x19f, 0x40, arg0);
            }
            break;
        case 0x3ea:
            if (state->_009a == 1) {
                fn_8007C734(0x25, 0x1a0, 0x41, arg0);
            } else {
                fn_8007C734(0x1b3, 0x1a1, 0x42, arg0);
            }
            break;
        case 0x3eb:
            if (state->_009a == 1) {
                fn_8007C734(0x26, 0x1a2, 0x43, arg0);
            } else {
                fn_8007C734(0x1b4, 0x1a3, 0x44, arg0);
            }
            break;
        case 0x3ec:
            if (state->_009a == 1) {
                fn_8007C734(0x27, 0x1a4, 0x45, arg0);
            } else {
                fn_8007C734(0x1b5, 0x1a5, 0x46, arg0);
            }
            break;
        case 0x3ed:
            if (state->_0014 == 6) {
                if (state->_009a == 1) {
                    fn_8007C734(0x28, 0x1a6, 0x47, arg0);
                } else {
                    fn_8007C734(0x1b6, 0x1a7, 0x48, arg0);
                }
            } else {
                fn_8007C734(0x1b7, 0x1a8, 0x49, arg0);
            }
            break;
        case 0x3ee:
            if (state->_009a == 1) {
                fn_8007C734(0x29, 0x1a9, 0x4a, arg0);
            } else {
                fn_8007C734(0x1b8, 0x1aa, 0x4b, arg0);
            }
            break;
        case 0x3ef:
            if (state->_0014 == 10) {
                if (state->_009a == 1) {
                    fn_8007C734(0x2a, 0x1ab, 0x4c, arg0);
                } else {
                    fn_8007C734(0x1b9, 0x1ac, 0x4d, arg0);
                }
            } else {
                fn_80162940(0x1ba, 1, TRUE);
            }
            break;
        case 0x3f0:
            if (state->_009a == 1) {
                fn_8007C734(0x2b, 0x1ad, 0x4e, arg0);
            } else {
                fn_8007C734(0x1bb, 0x1ae, 0x4f, arg0);
            }
            break;
        case 0x3f1:
            if (fn_80162A90(0x39) == 0) {
                fn_8007C734(0x2c, 0x1af, 0, arg0);
            } else {
                fn_8007C734(0x1bc, 0x1b0, 0x50, arg0);
            }
            break;
    }
}

// TODO Name
u32 fn_8007C6D0() {
    return fn_801577C4();
}

// TODO State of variables 9 and 0x19B; called by 80177C24 when the player chooses the trainer of a colosseum.
u8 fn_8007C6D4() {
    if (fn_80162A90(9) == 0 && fn_80162A90(0x19b) == 0) {
        return 0;
    }
    if (fn_80162A90(0x19b) == 1) {
        return 1;
    }
    return 2;
}

// TODO Updates the variables that fn_8007C3E0 chooses: state, losses in a row, and level.
void fn_8007C734(u32 arg0, u32 arg1, u32 arg2, BOOL arg3) {
    if (arg3) {
        fn_80162940(arg0, 1, TRUE);
        fn_80162940(arg1, 0, TRUE);
    } else {
        fn_80162940(arg0, 2, TRUE);
        fn_80162940(arg1, fn_80162A90(arg1) + 1, TRUE);
        if (fn_80162A90(arg1) == 2) {
            fn_80162940(arg1, 0, TRUE);
            if (arg2 != 0 && fn_80162A90(arg2) != 0) {
                fn_80162940(arg2, fn_80162A90(arg2) - 1, TRUE);
            }
        }
    }
}

// TODO Name: called by fn_800753F8.
void fn_8007C80C(Unk80058EA0 *arg0) {
    fn_80058E34(arg0);
}

// TODO Points of one of the six trainers of a league. fn_8007CE48 tells when each battle takes place.
u8 fn_8007C810(int team) {
    u8 total = 0;
    switch (team) {
        case 0:
            for (int i = 0; i < 5; i++) {
                if (lbl_8063D4D0->_030->_001c[30 + i] != 0xff) {
                    total += lbl_8063D4D0->_030->_001c[30 + i];
                }
            }
            break;
        case 1:
            if (lbl_8063D4D0->_030->_001c[40] != 0xff) {
                total += lbl_8063D4D0->_030->_001c[40];
            }
            if (fn_8007CE48(0x36) < lbl_8063D4D0->_030->_0016 && lbl_8063D4D0->_030->_001c[54] != 0xff) {
                total += lbl_8063D4D0->_030->_001c[54];
            }
            if (fn_8007CE48(0x3a) < lbl_8063D4D0->_030->_0016 && lbl_8063D4D0->_030->_001c[58] != 0xff) {
                total += lbl_8063D4D0->_030->_001c[58];
            }
            if (fn_8007CE48(0x3e) < lbl_8063D4D0->_030->_0016 && lbl_8063D4D0->_030->_001c[62] != 0xff) {
                total += lbl_8063D4D0->_030->_001c[62];
            }
            if (fn_8007CE48(0x42) < lbl_8063D4D0->_030->_0016 && lbl_8063D4D0->_030->_001c[66] != 0xff) {
                total += lbl_8063D4D0->_030->_001c[66];
            }
            break;
        case 2:
            if (lbl_8063D4D0->_030->_001c[41] != 0xff) {
                total += lbl_8063D4D0->_030->_001c[41];
            }
            if (fn_8007CE48(0x32) < lbl_8063D4D0->_030->_0016 && lbl_8063D4D0->_030->_001c[50] != 0xff) {
                total += lbl_8063D4D0->_030->_001c[50];
            }
            if (fn_8007CE48(0x3c) < lbl_8063D4D0->_030->_0016 && lbl_8063D4D0->_030->_001c[60] != 0xff) {
                total += lbl_8063D4D0->_030->_001c[60];
            }
            if (fn_8007CE48(0x3f) < lbl_8063D4D0->_030->_0016 && lbl_8063D4D0->_030->_001c[63] != 0xff) {
                total += lbl_8063D4D0->_030->_001c[63];
            }
            if (fn_8007CE48(0x44) < lbl_8063D4D0->_030->_0016 && lbl_8063D4D0->_030->_001c[68] != 0xff) {
                total += lbl_8063D4D0->_030->_001c[68];
            }
            break;
        case 3:
            if (lbl_8063D4D0->_030->_001c[42] != 0xff) {
                total += lbl_8063D4D0->_030->_001c[42];
            }
            if (fn_8007CE48(0x33) < lbl_8063D4D0->_030->_0016 && lbl_8063D4D0->_030->_001c[51] != 0xff) {
                total += lbl_8063D4D0->_030->_001c[51];
            }
            if (fn_8007CE48(0x38) < lbl_8063D4D0->_030->_0016 && lbl_8063D4D0->_030->_001c[56] != 0xff) {
                total += lbl_8063D4D0->_030->_001c[56];
            }
            if (fn_8007CE48(0x40) < lbl_8063D4D0->_030->_0016 && lbl_8063D4D0->_030->_001c[64] != 0xff) {
                total += lbl_8063D4D0->_030->_001c[64];
            }
            if (fn_8007CE48(0x43) < lbl_8063D4D0->_030->_0016 && lbl_8063D4D0->_030->_001c[67] != 0xff) {
                total += lbl_8063D4D0->_030->_001c[67];
            }
            break;
        case 4:
            if (lbl_8063D4D0->_030->_001c[43] != 0xff) {
                total += lbl_8063D4D0->_030->_001c[43];
            }
            if (fn_8007CE48(0x34) < lbl_8063D4D0->_030->_0016 && lbl_8063D4D0->_030->_001c[52] != 0xff) {
                total += lbl_8063D4D0->_030->_001c[52];
            }
            if (fn_8007CE48(0x39) < lbl_8063D4D0->_030->_0016 && lbl_8063D4D0->_030->_001c[57] != 0xff) {
                total += lbl_8063D4D0->_030->_001c[57];
            }
            if (fn_8007CE48(0x3b) < lbl_8063D4D0->_030->_0016 && lbl_8063D4D0->_030->_001c[59] != 0xff) {
                total += lbl_8063D4D0->_030->_001c[59];
            }
            if (fn_8007CE48(0x45) < lbl_8063D4D0->_030->_0016 && lbl_8063D4D0->_030->_001c[69] != 0xff) {
                total += lbl_8063D4D0->_030->_001c[69];
            }
            break;
        case 5:
            if (lbl_8063D4D0->_030->_001c[44] != 0xff) {
                total += lbl_8063D4D0->_030->_001c[44];
            }
            if (fn_8007CE48(0x35) < lbl_8063D4D0->_030->_0016 && lbl_8063D4D0->_030->_001c[53] != 0xff) {
                total += lbl_8063D4D0->_030->_001c[53];
            }
            if (fn_8007CE48(0x37) < lbl_8063D4D0->_030->_0016 && lbl_8063D4D0->_030->_001c[55] != 0xff) {
                total += lbl_8063D4D0->_030->_001c[55];
            }
            if (fn_8007CE48(0x3d) < lbl_8063D4D0->_030->_0016 && lbl_8063D4D0->_030->_001c[61] != 0xff) {
                total += lbl_8063D4D0->_030->_001c[61];
            }
            if (fn_8007CE48(0x41) < lbl_8063D4D0->_030->_0016 && lbl_8063D4D0->_030->_001c[65] != 0xff) {
                total += lbl_8063D4D0->_030->_001c[65];
            }
            break;
        default: total = 0xff; break;
    }
    return total;
}

// TODO Returns whether the player has the most points of the league.
BOOL fn_8007CD68() {
    u8 rank = 1;
    u8 totals[6];
    totals[0] = fn_8007C810(0);
    totals[1] = fn_8007C810(1);
    totals[2] = fn_8007C810(2);
    totals[3] = fn_8007C810(3);
    totals[4] = fn_8007C810(4);
    totals[5] = fn_8007C810(5);
    for (int i = 0; i < 6; i++) {
        if (totals[0] < totals[i]) {
            rank++;
        }
    }
    return rank == 1;
}

// TODO Day of the league on which a battle between two other trainers takes place.
u8 fn_8007CE48(u32 arg0) {
    if (arg0 == 0x32) {
        return 1;
    }
    if (arg0 == 0x33) {
        return 1;
    }
    if (arg0 == 0x34) {
        return 1;
    }
    if (arg0 == 0x35) {
        return 1;
    }
    if (arg0 == 0x36) {
        return 2;
    }
    if (arg0 == 0x37) {
        return 2;
    }
    if (arg0 == 0x38) {
        return 2;
    }
    if (arg0 == 0x39) {
        return 2;
    }
    if (arg0 == 0x3a) {
        return 3;
    }
    if (arg0 == 0x3b) {
        return 3;
    }
    if (arg0 == 0x3c) {
        return 3;
    }
    if (arg0 == 0x3d) {
        return 3;
    }
    if (arg0 == 0x3e) {
        return 4;
    }
    if (arg0 == 0x3f) {
        return 4;
    }
    if (arg0 == 0x40) {
        return 4;
    }
    if (arg0 == 0x41) {
        return 4;
    }
    if (arg0 == 0x42) {
        return 5;
    }
    if (arg0 == 0x43) {
        return 5;
    }
    if (arg0 == 0x44) {
        return 5;
    }
    if (arg0 == 0x45) {
        return 5;
    }
    return 0;
}
