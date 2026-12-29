#include ".unsorted/8009C1A8.hpp"

#include ".unsorted/800097D8.hpp"
#include ".unsorted/8005018C.hpp"
#include ".unsorted/800559D4.hpp"
#include ".unsorted/800598F8.hpp"
#include ".unsorted/8005A588.hpp"
#include ".unsorted/80104354.hpp"
#include ".unsorted/8011C974.hpp"
#include ".unsorted/80151474.hpp"
#include ".unsorted/801581B8.hpp"
#include ".unsorted/80158E50.hpp"
#include ".unsorted/8015D390.hpp"
#include ".unsorted/80162784.hpp"
#include ".unsorted/80226364.hpp"
#include ".unsorted/80249D38.hpp"
#include ".unsorted/80250F18.hpp"
#include ".unsorted/80253FEC.hpp"
#include ".unsorted/8038F1CC.hpp"

#include "common.hpp"

// TODO Name: called by fn_80105298 for states 0x83 to 0xE3 of the main menu
void fn_8009C1A8() {
    switch (lbl_8063D540->_0dc) {
        case 0x83:
            fn_80162940(0x261, 2, TRUE);
            lbl_8063D540->_12c = 4;
            lbl_8063D540->fn_801166A4(18, 1);
            fn_80253DB0(lbl_8063D540->_084[18], 10, 0);
            lbl_8063D540->_0dc = 0x84;
            switch (lbl_8063D540->_0e2) {
                case 1: lbl_8063D540->_118 = 0x3149; break;
                case 2: lbl_8063D540->_118 = 0x314A; break;
            }
            break;
        case 0x84:
            if (fn_80253DD0(lbl_8063D540->_084[18]) == 3) {
                lbl_8063D540->_0dc = 0x85;
                fn_800598F8(0, 0);
                fn_800599C0(99);
                fn_800599C8(1, 0, 0, 2, 99, 0);
                fn_800599C8(2, 0, 1, 0, 99, 0);
                fn_800599C8(99, 2, 1, 0, 0, 0);
                lbl_8063D540->_0e0 = lbl_8063D540->_0e2;
            }
            break;
        case 0x85: {
            u32 button = fn_80059A6C(1, lbl_8063D540->_0e0, 0, 1);
            if (button != 0) {
                if (button & 0x80000000) {
                    switch (button & 0xFFFF) {
                        case 1:
                            fn_80253DB0(lbl_8063D540->_084[18], 4, 0);
                            fn_80253DB0(lbl_8063D540->_084[7], 2, 0);
                            lbl_8063D540->_0dc = 0x86;
                            lbl_8063D540->_0e2 = 1;
                            break;
                        case 2:
                            fn_80253DB0(lbl_8063D540->_084[18], 5, 0);
                            fn_80253DB0(lbl_8063D540->_084[7], 2, 0);
                            lbl_8063D540->_0dc = 0x86;
                            lbl_8063D540->_0e2 = 2;
                            break;
                        case 99:
                        case 0xFFFF:
                            fn_80253DB0(lbl_8063D540->_084[18], 8, 0);
                            fn_80253DB0(lbl_8063D540->_084[7], 1, 0);
                            lbl_8063D540->_0dc = 0x86;
                            lbl_8063D540->_0e2 = 0xFF;
                            break;
                    }
                } else {
                    switch (button) {
                        case 1:
                            fn_80253DB0(lbl_8063D540->_084[18], 0, 0);
                            fn_80253DB0(lbl_8063D540->_084[7], 2, 0);
                            lbl_8063D540->_118 = 0x3149;
                            break;
                        case 2:
                            fn_80253DB0(lbl_8063D540->_084[18], 1, 0);
                            fn_80253DB0(lbl_8063D540->_084[7], 2, 0);
                            lbl_8063D540->_118 = 0x314A;
                            break;
                        case 99:
                            fn_80253DB0(lbl_8063D540->_084[18], 8, 0);
                            fn_80253DB0(lbl_8063D540->_084[7], 0, 0);
                            lbl_8063D540->_118 = 0;
                            break;
                    }
                }
            }
            break;
        }
        case 0x86:
            if (lbl_8063D540->_0e2 == 0xFF) {
                if (fn_80253DD0(lbl_8063D540->_084[7]) == 3) {
                    fn_80253DB0(lbl_8063D540->_084[18], 9, 0);
                    lbl_8063D540->_0dc = 0x87;
                }
            } else if (fn_80253DD0(lbl_8063D540->_084[18]) == 3) {
                fn_80253DB0(lbl_8063D540->_084[18], 9, 0);
                lbl_8063D540->_0dc = 0x87;
            }
            break;
        case 0x87:
            if (fn_80253DD0(lbl_8063D540->_084[18]) == 3) {
                lbl_8063D540->fn_801166A4(18, 0);
                fn_80162940(6, 5, TRUE);
                switch (lbl_8063D540->_0e2) {
                    case 1: {
                        fn_80116684();
                        Unk8011C974 *rules = fn_8011C974();
                        fn_8011DBF0(1, 1, 2, 1002, 4, 1);
                        fn_8011DDA8(0);
                        rules->_0000_30_28 = 7;
                        lbl_8063D540->_0dc = 0x8E;
                        break;
                    }
                    case 2:
                        lbl_8063D540->_0dc = 0x88;
                        lbl_8063D540->_0e2 = 1;
                        break;
                    case 0xFF:
                        lbl_8063D540->_0dc = 0x3E;
                        lbl_8063D540->_0e2 = 2;
                        fn_80162940(0x261, 0, TRUE);
                        break;
                }
            }
            break;
        case 0x88:
            lbl_8063D540->_12c = 5;
            lbl_8063D540->fn_801166A4(19, 1);
            fn_80253DB0(lbl_8063D540->_084[19], 10, 0);
            lbl_8063D540->_0dc = 0x89;
            switch (lbl_8063D540->_0e2) {
                case 1: lbl_8063D540->_118 = 0x314B; break;
                case 2: lbl_8063D540->_118 = 0x314C; break;
            }
            break;
        case 0x89:
            if (fn_80253DD0(lbl_8063D540->_084[19]) == 3) {
                lbl_8063D540->_0dc = 0x8A;
                fn_800598F8(0, 0);
                fn_800599C0(99);
                fn_800599C8(1, 0, 0, 2, 99, 0);
                fn_800599C8(2, 0, 1, 0, 99, 0);
                fn_800599C8(99, 2, 1, 0, 0, 0);
                lbl_8063D540->_0e0 = lbl_8063D540->_0e2;
            }
            break;
        case 0x8A: {
            u32 button = fn_80059A6C(1, lbl_8063D540->_0e0, 0, 1);
            if (button != 0) {
                if (button & 0x80000000) {
                    switch (button & 0xFFFF) {
                        case 1:
                            fn_80253DB0(lbl_8063D540->_084[19], 4, 0);
                            fn_80253DB0(lbl_8063D540->_084[7], 2, 0);
                            lbl_8063D540->_0dc = 0x8B;
                            lbl_8063D540->_0e2 = 1;
                            break;
                        case 2:
                            fn_80253DB0(lbl_8063D540->_084[19], 5, 0);
                            fn_80253DB0(lbl_8063D540->_084[7], 2, 0);
                            lbl_8063D540->_0dc = 0x8B;
                            lbl_8063D540->_0e2 = 2;
                            break;
                        case 99:
                        case 0xFFFF:
                            fn_80253DB0(lbl_8063D540->_084[19], 8, 0);
                            fn_80253DB0(lbl_8063D540->_084[7], 1, 0);
                            lbl_8063D540->_0dc = 0x8B;
                            lbl_8063D540->_0e2 = 0xFF;
                            break;
                    }
                } else {
                    switch (button) {
                        case 1:
                            fn_80253DB0(lbl_8063D540->_084[19], 0, 0);
                            fn_80253DB0(lbl_8063D540->_084[7], 2, 0);
                            lbl_8063D540->_118 = 0x314B;
                            break;
                        case 2:
                            fn_80253DB0(lbl_8063D540->_084[19], 1, 0);
                            fn_80253DB0(lbl_8063D540->_084[7], 2, 0);
                            lbl_8063D540->_118 = 0x314C;
                            break;
                        case 99:
                            fn_80253DB0(lbl_8063D540->_084[19], 8, 0);
                            fn_80253DB0(lbl_8063D540->_084[7], 0, 0);
                            lbl_8063D540->_118 = 0;
                            break;
                    }
                }
            }
            break;
        }
        case 0x8B:
            if (lbl_8063D540->_0e2 == 0xFF) {
                if (fn_80253DD0(lbl_8063D540->_084[7]) == 3) {
                    fn_80253DB0(lbl_8063D540->_084[19], 9, 0);
                    lbl_8063D540->_0dc = 0x8C;
                }
            } else if (fn_80253DD0(lbl_8063D540->_084[19]) == 3) {
                fn_80253DB0(lbl_8063D540->_084[19], 9, 0);
                if (lbl_8063D540->_0e2 == 2) {
                    fn_80253DB0(lbl_8063D540->_084[7], 3, 0);
                    fn_80253DB0(lbl_8063D540->_084[9], 1, 0);
                }
                lbl_8063D540->_0dc = 0x8C;
            }
            break;
        case 0x8C:
            if (fn_80253DD0(lbl_8063D540->_084[19]) == 3) {
                lbl_8063D540->fn_801166A4(19, 0);
                lbl_8063D540->_0dc = 0x2B;
                fn_80162940(6, 5, TRUE);
                switch (lbl_8063D540->_0e2) {
                    case 1: {
                        fn_80116684();
                        Unk8011C974 *rules = fn_8011C974();
                        fn_8011DBF0(1, 1, 2, 1003, 4, 2);
                        fn_8011DDA8(0);
                        rules->_0000_30_28 = 7;
                        lbl_8063D540->_0dc = 0x8E;
                        break;
                    }
                    case 2: lbl_8063D540->_0dc = 0x98; break;
                    case 0xFF:
                        lbl_8063D540->_0dc = 0x83;
                        lbl_8063D540->_0e2 = 2;
                        break;
                }
            }
            break;
        case 0x8D: lbl_8063D540->_0dc = 0xCB; break;
        case 0x96:
            if (fn_80253DD0(lbl_8063D540->_084[7]) == 3) {
                fn_80253DB0(lbl_8063D540->_084[27], 9, 0);
                lbl_8063D540->_0dc = 0x97;
            }
            break;
        case 0x97:
            if (fn_80253DD0(lbl_8063D540->_084[27]) == 3) {
                lbl_8063D540->fn_801166A4(27, 0);
                lbl_8063D540->_0dc = 0x88;
                fn_80253DB0(lbl_8063D540->_084[9], 2, 0);
            }
            break;
        case 0x98: {
            u8 count = 0;
            lbl_8063D540->_20e = 0;
            lbl_8063D540->_118 = 0;
            if (fn_80059A6C(0x20000000, 0, 0, 1) == 1) {
                count = 1;
            }
            if (fn_80059A6C(0x20000000, 1, 0, 1) == 1) {
                count++;
            }
            if (count < 2) {
                lbl_8063D540->_0dc = 0x9F;
                lbl_8063D540->_114 = 2;
                fn_8025009C(0x463C, 40, 356, 0, 0, -1, 6, 1);
            } else {
                fn_8025009C(0x4639, 40, 356, 0, 0, -1, 6, 1);
                lbl_8063D540->_114 = 2;
                lbl_8063D540->_0dc = 0x99;
            }
            break;
        }
        case 0x99:
            if (!fn_802502E4(0x4639)) {
                lbl_8063D540->_118 = 0x4639;
                lbl_8063D540->_0dc = 0x9A;
                lbl_8063D540->_114 = 3;
                lbl_8063D540->_210 = fn_8015F7A0();
            }
            break;
        case 0x9A:
            if (fn_8015F7A0() - lbl_8063D540->_210 >= 1.0) {
                lbl_8063D540->fn_801166A4(27, 1);
                fn_80253DB0(lbl_8063D540->_084[27], 10, 0);
                fn_80253DB0(lbl_8063D540->_084[7], 4, 0);
                lbl_8063D540->_0dc = 0x9B;
            }
            break;
        case 0x9B:
            if (fn_80253DD0(lbl_8063D540->_084[27]) == 3) {
                fn_800598F8(0, 0);
                fn_800599C0(99);
                fn_800599C8(1, 2, 2, 2, 99, 0);
                fn_800599C8(2, 1, 1, 1, 99, 0);
                fn_800599C8(99, 2, 1, 0, 0, 0);
                lbl_8063D540->_0dc = 0x9C;
            }
            break;
        case 0x9C: {
            u32 button = fn_80059A6C(1, 1, 0, 1);
            if (button != 0) {
                if (button & 0x80000000) {
                    lbl_8063D540->_120 = button & 0xFFFF;
                    switch (lbl_8063D540->_120) {
                        case 1:
                            fn_80253DB0(lbl_8063D540->_084[27], 4, 0);
                            fn_80253DB0(lbl_8063D540->_084[7], 2, 0);
                            lbl_8063D540->_0dc = 0x9D;
                            break;
                        case 2:
                            fn_80253DB0(lbl_8063D540->_084[27], 5, 0);
                            fn_80253DB0(lbl_8063D540->_084[7], 2, 0);
                            lbl_8063D540->_0dc = 0x9D;
                            break;
                        case 99:
                        case 0xFFFF:
                            fn_80253DB0(lbl_8063D540->_084[27], 8, 0);
                            fn_80253DB0(lbl_8063D540->_084[7], 1, 0);
                            lbl_8063D540->_0dc = 0x96;
                            break;
                    }
                } else {
                    switch (button) {
                        case 1:
                            fn_80253DB0(lbl_8063D540->_084[27], 0, 0);
                            fn_80253DB0(lbl_8063D540->_084[7], 2, 0);
                            break;
                        case 2:
                            fn_80253DB0(lbl_8063D540->_084[27], 1, 0);
                            fn_80253DB0(lbl_8063D540->_084[7], 2, 0);
                            break;
                        case 99:
                            fn_80253DB0(lbl_8063D540->_084[27], 8, 0);
                            fn_80253DB0(lbl_8063D540->_084[7], 0, 0);
                            break;
                    }
                }
            }
            break;
        }
        case 0x9D:
            if (fn_80253DD0(lbl_8063D540->_084[27]) == 3) {
                fn_80253DB0(lbl_8063D540->_084[27], 9, 0);
                fn_80253DB0(lbl_8063D540->_084[7], 3, 0);
                lbl_8063D540->_0dc = 0x9E;
            }
            break;
        case 0x9E:
            if (fn_80253DD0(lbl_8063D540->_084[27]) == 3) {
                lbl_8063D540->fn_801166A4(27, 0);
                lbl_8063D540->_118 = 0;
                switch (lbl_8063D540->_120) {
                    case 1: lbl_8063D540->_0dc = 0xAC; break;
                    case 2:
                        lbl_8063D540->_0dc = 0x9F;
                        lbl_8063D540->_114 = 2;
                        fn_8025009C(0x463C, 40, 356, 0, 0, -1, 6, 1);
                        break;
                }
            }
            break;
        case 0x9F:
            if (!fn_802502E4(0x463C)) {
                lbl_8063D540->_0dc = 0xA0;
                fn_8025009C(0x4706, 40, 356, 0, 0, -1, 6, 1);
            }
            break;
        case 0xA0:
            if (!fn_802502E4(0x4706)) {
                lbl_8063D540->_0dc = 0xA1;
                lbl_8063D540->_114 = 3;
                lbl_8063D540->_210 = fn_8015F7A0();
                lbl_8063D540->_118 = 0x4706;
            }
            break;
        case 0xA1:
            if (fn_8015F7A0() - lbl_8063D540->_210 >= 1.0) {
                lbl_8063D540->fn_801166A4(27, 1);
                fn_80253DB0(lbl_8063D540->_084[27], 10, 0);
                fn_80253DB0(lbl_8063D540->_084[7], 4, 0);
                lbl_8063D540->_0dc = 0xA2;
            }
            break;
        case 0xA2:
            if (fn_80253DD0(lbl_8063D540->_084[27]) == 3) {
                fn_800598F8(0, 0);
                fn_800599C0(99);
                fn_800599C8(1, 2, 2, 2, 99, 0);
                fn_800599C8(2, 1, 1, 1, 99, 0);
                fn_800599C8(99, 2, 1, 0, 0, 0);
                lbl_8063D540->_0dc = 0xA3;
            }
            break;
        case 0xA3: {
            u32 button = fn_80059A6C(1, 1, 0, 1);
            if (button != 0) {
                if (button & 0x80000000) {
                    lbl_8063D540->_120 = button & 0xFFFF;
                    switch (lbl_8063D540->_120) {
                        case 1:
                            fn_80253DB0(lbl_8063D540->_084[27], 4, 0);
                            fn_80253DB0(lbl_8063D540->_084[7], 2, 0);
                            lbl_8063D540->_0dc = 0xA4;
                            break;
                        case 2:
                            fn_80253DB0(lbl_8063D540->_084[27], 5, 0);
                            fn_80253DB0(lbl_8063D540->_084[7], 2, 0);
                            lbl_8063D540->_0dc = 0xA4;
                            break;
                        case 99:
                        case 0xFFFF:
                            fn_80253DB0(lbl_8063D540->_084[27], 8, 0);
                            fn_80253DB0(lbl_8063D540->_084[7], 1, 0);
                            lbl_8063D540->_0dc = 0x96;
                            break;
                    }
                } else {
                    switch (button) {
                        case 1:
                            fn_80253DB0(lbl_8063D540->_084[27], 0, 0);
                            fn_80253DB0(lbl_8063D540->_084[7], 2, 0);
                            break;
                        case 2:
                            fn_80253DB0(lbl_8063D540->_084[27], 1, 0);
                            fn_80253DB0(lbl_8063D540->_084[7], 2, 0);
                            break;
                        case 99:
                            fn_80253DB0(lbl_8063D540->_084[27], 8, 0);
                            fn_80253DB0(lbl_8063D540->_084[7], 0, 0);
                            break;
                    }
                }
            }
            break;
        }
        case 0xA4:
            if (fn_80253DD0(lbl_8063D540->_084[27]) == 3) {
                fn_80253DB0(lbl_8063D540->_084[27], 9, 0);
                fn_80253DB0(lbl_8063D540->_084[7], 3, 0);
                lbl_8063D540->_0dc = 0xA5;
            }
            break;
        case 0xA5:
            if (fn_80253DD0(lbl_8063D540->_084[27]) == 3) {
                lbl_8063D540->fn_801166A4(27, 0);
                lbl_8063D540->_118 = 0;
                switch (lbl_8063D540->_120) {
                    case 1: lbl_8063D540->_0dc = 0xA6; break;
                    case 2: lbl_8063D540->_0dc = 0xA8; break;
                }
                lbl_8063D540->_220_9 = 0;
                lbl_8063D540->fn_8011636C();
            }
            break;
        case 0xA6:
            fn_8025009C(0x463F, 40, 356, 0, 0, -1, 6, 1);
            lbl_8063D540->_114 = 2;
            lbl_8063D540->_0dc = 0xA7;
            break;
        case 0xA7:
            if (!fn_802502E4(0x463F)) {
                lbl_8063D540->_0dc = 0xA8;
            }
            break;
        case 0xA8:
            fn_8025009C(0x4640, 40, 356, 0, 0, -1, 6, 1);
            lbl_8063D540->_114 = 2;
            lbl_8063D540->_0dc = 0xA9;
            break;
        case 0xA9:
            if (!fn_802502E4(0x4640)) {
                lbl_8063D540->_118 = 0x4640;
                lbl_8063D540->_114 = 1;
                lbl_8063D540->_0dc = 0xAA;
                fn_80253DB0(lbl_8063D540->_084[7], 0, 0);
            }
            break;
        case 0xAA: {
            u8 count = 0;
            if (fn_80059A6C(0x20000000, 0, 0, 1) == 1) {
                count = 1;
            }
            if (fn_80059A6C(0x20000000, 1, 0, 1) == 1) {
                count++;
            }
            if (lbl_8063D540->_220_9 && count >= 2) {
                lbl_8063D540->_0dc = 0xAC;
                lbl_8063D540->_118 = 0;
                lbl_8063D540->fn_801163A0();
            } else if (fn_80059A6C(0x10000000, 0, 0, 1) != 0) {
                fn_8005A4CC(2);
                fn_80253DB0(lbl_8063D540->_084[7], 1, 0);
                lbl_8063D540->_0dc = 0xAB;
            }
            break;
        }
        case 0xAB:
            if (fn_80253DD0(lbl_8063D540->_084[7]) == 3) {
                fn_80253DB0(lbl_8063D540->_084[9], 2, 0);
                lbl_8063D540->_0dc = 0x3E;
                lbl_8063D540->_0e2 = 2;
            }
            break;
        case 0xAC: lbl_8063D540->_0dc = 0xC9; break;
        case 0xC9: {
            fn_80116684();
            Unk8011C974 *rules = fn_8011C974();
            fn_8011DBF0(1, 1, 2, 1003, 4, 2);
            fn_8011DDA8(0);
            rules->_0000_30_28 = 7;
            rules->_0000_24 = 1;
            lbl_8063D540->_0dc = 0x8E;
            break;
        }
        case 0xCB: {
            u32 text;
            switch (fn_8011C974()->_0004_31_28) {
                case 0: text = 0x3069; break;
                case 1: text = 0x306A; break;
                case 2: text = 0x306B; break;
                default:
                    fn_8015C308(0xF, lbl_8063D540->_0d8->_660e2[fn_8011C974()->_0004_31_28 - 3]);
                    text = 0x3F9;
                    break;
            }
            fn_802503D8(text, lbl_8063D540->_22e);
            fn_800097F0();
            fn_80158208(2, lbl_8063D540->_22e, 0);
            fn_80056274();
            lbl_8063D540->_0dc = 0xCC;
            break;
        }
        case 0xCC:
            if (fn_800562F8()) {
                fn_801582DC();
                fn_800097D8();
                lbl_8063D540->_0dc = 0xCD;
            }
            break;
        case 0xCD:
            if (fn_80158438()) {
                lbl_8063D540->_0dc = 0xCE;
                fn_80158364();
                fn_800562BC();
            }
            break;
        case 0xCE:
            if (fn_800562F8()) {
                lbl_8063D540->_0dc = 0xCF;
            }
            break;
        case 0xCF:
            fn_80151474();
            lbl_8063D540->_0dc = 0xD0;
            break;
        case 0xD0:
            if (fn_801531D4()) {
                fn_80115F6C();
                lbl_8063D540->_0dc = 0xD1;
            }
            break;
        case 0xD1:
            if (fn_800502BC()) {
                fn_801517F8();
                lbl_8063D540->_0dc = 0;
                Unk8011C974 *rules = fn_8011C974();
                fn_800578BC();
                lbl_8063F640->fn_802267A8(rules->_0010);
            }
            break;
        case 0xE3: break;
    }
}

// TODO Name: element callback of layout 18 of the main menu
void fn_8009D800(s16 handle, Unk8025402C *element) {
    u32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 0xB:
        case 0xE:
        case 0x11: fn_80253EB4(handle, element, 1, 0); break;
    }
}

// TODO Name: text callback of layout 18 of the main menu
void fn_8009D87C(s16 handle, Unk802540F8 *element) {
    u32 id;
    Unk80058FD4 corners;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 7: {
            fn_80253EDC(handle, element, 6, &corners);
            u32 color = element->_0c._5 | 0xFFFFFF00;
            s32 x = corners._00[0];
            s32 y = corners._10[0];
            s32 width = corners._00[1] - corners._00[0];
            s32 height = corners._10[2] - corners._10[0];
            fn_80250134(0x313D, x, y, width, height, color);
            break;
        }
        case 0xA: {
            fn_80253EDC(handle, element, 6, &corners);
            u32 color = element->_0c._5 | 0xFFFFFF00;
            s32 x = corners._00[0];
            s32 y = corners._10[0];
            s32 width = corners._00[1] - corners._00[0];
            s32 height = corners._10[2] - corners._10[0];
            fn_80250134(0x313E, x, y, width, height, color);
            break;
        }
        case 1:
            fn_80253EDC(handle, element, 6, &corners);
            fn_80059A3C(1, &corners);
            break;
        case 2:
            fn_80253EDC(handle, element, 6, &corners);
            fn_80059A3C(2, &corners);
            break;
    }
}

// TODO Name: element callback of layout 19 of the main menu
void fn_8009DA2C(s16 handle, Unk8025402C *element) {
    u32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 0xB:
        case 0xE:
        case 0x11: fn_80253EB4(handle, element, 1, 0); break;
    }
}

// TODO Name: text callback of layout 19 of the main menu
void fn_8009DAA8(s16 handle, Unk802540F8 *element) {
    u32 id;
    Unk80058FD4 corners;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 7: {
            fn_80253EDC(handle, element, 6, &corners);
            u32 color = element->_0c._5 | 0xFFFFFF00;
            s32 x = corners._00[0];
            s32 y = corners._10[0];
            s32 width = corners._00[1] - corners._00[0];
            s32 height = corners._10[2] - corners._10[0];
            fn_80250134(0x313F, x, y, width, height, color);
            break;
        }
        case 0xA: {
            fn_80253EDC(handle, element, 6, &corners);
            u32 color = element->_0c._5 | 0xFFFFFF00;
            s32 x = corners._00[0];
            s32 y = corners._10[0];
            s32 width = corners._00[1] - corners._00[0];
            s32 height = corners._10[2] - corners._10[0];
            fn_80250134(0x3140, x, y, width, height, color);
            break;
        }
        case 1:
            fn_80253EDC(handle, element, 6, &corners);
            fn_80059A3C(1, &corners);
            break;
        case 2:
            fn_80253EDC(handle, element, 6, &corners);
            fn_80059A3C(2, &corners);
            break;
    }
}

// TODO Name: element callback of layout 20 of the main menu
void fn_8009DC58(s16 handle, Unk8025402C *element) {
    u32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 3: break;
        case 4: fn_80253EB4(handle, element, 2, 0x505B); break;
        case 5: break;
        case 6: fn_80253EB4(handle, element, 2, 0x505C); break;
        case 7: break;
        case 8: fn_80253EB4(handle, element, 2, 0x505D); break;
    }
}

// TODO Name: text callback of layout 20 of the main menu
void fn_8009DD08(s16 handle, Unk802540F8 *element) {
    u32 id;
    Unk80058FD4 corners;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 0:
            fn_80253EDC(handle, element, 6, &corners);
            fn_80059A3C(1, &corners);
            break;
        case 1:
            fn_80253EDC(handle, element, 6, &corners);
            fn_80059A3C(2, &corners);
            break;
        case 2:
            fn_80253EDC(handle, element, 6, &corners);
            fn_80059A3C(3, &corners);
            break;
    }
}

// TODO Name: element callback of layout 21 of the main menu
void fn_8009DDD8(s16 handle, Unk8025402C *element) {
    u32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 7:
            if (lbl_8041AAC8[lbl_8063D540->_165 - 1][0] == 0) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 9:
            if (lbl_8041AAC8[lbl_8063D540->_165 - 1][1] == 0) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 11:
            if (lbl_8041AAC8[lbl_8063D540->_165 - 1][2] == 0) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 13:
            if (lbl_8041AAC8[lbl_8063D540->_165 - 1][3] == 0) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 15:
            if (lbl_8041AAC8[lbl_8063D540->_165 - 1][4] == 0) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 17:
            if (lbl_8041AAC8[lbl_8063D540->_165 - 1][5] == 0) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 8:  fn_80253EB4(handle, element, 2, lbl_8041AAC8[lbl_8063D540->_165 - 1][0]); break;
        case 10: fn_80253EB4(handle, element, 2, lbl_8041AAC8[lbl_8063D540->_165 - 1][1]); break;
        case 12: fn_80253EB4(handle, element, 2, lbl_8041AAC8[lbl_8063D540->_165 - 1][2]); break;
        case 14: fn_80253EB4(handle, element, 2, lbl_8041AAC8[lbl_8063D540->_165 - 1][3]); break;
        case 16: fn_80253EB4(handle, element, 2, lbl_8041AAC8[lbl_8063D540->_165 - 1][4]); break;
        case 18: fn_80253EB4(handle, element, 2, lbl_8041AAC8[lbl_8063D540->_165 - 1][5]); break;
    }
}

// TODO Name: text callback of layout 21 of the main menu
void fn_8009E0EC(s16 handle, Unk802540F8 *element) {
    u32 id;
    Unk80058FD4 corners;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 1:
            if (lbl_8041AAC8[lbl_8063D540->_165 - 1][0] != 0) {
                fn_80253EDC(handle, element, 6, &corners);
                fn_80059A3C(1, &corners);
            }
            break;
        case 2:
            if (lbl_8041AAC8[lbl_8063D540->_165 - 1][1] != 0) {
                fn_80253EDC(handle, element, 6, &corners);
                fn_80059A3C(2, &corners);
            }
            break;
        case 3:
            if (lbl_8041AAC8[lbl_8063D540->_165 - 1][2] != 0) {
                fn_80253EDC(handle, element, 6, &corners);
                fn_80059A3C(3, &corners);
            }
            break;
        case 4:
            if (lbl_8041AAC8[lbl_8063D540->_165 - 1][3] != 0) {
                fn_80253EDC(handle, element, 6, &corners);
                fn_80059A3C(4, &corners);
            }
            break;
        case 5:
            if (lbl_8041AAC8[lbl_8063D540->_165 - 1][4] != 0) {
                fn_80253EDC(handle, element, 6, &corners);
                fn_80059A3C(5, &corners);
            }
            break;
        case 6:
            if (lbl_8041AAC8[lbl_8063D540->_165 - 1][5] != 0) {
                fn_80253EDC(handle, element, 6, &corners);
                fn_80059A3C(6, &corners);
            }
            break;
    }
}

// TODO Name: element callback of layout 22 of the main menu
void fn_8009E324(s16 handle, Unk8025402C *element) {
    u32 id;
    u16 index = 0xFFFF;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 0: fn_80253EB4(handle, element, 1, 0); return;
        case 5:
            if (lbl_8063D540->_128 < 1) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
        case 8:
            if (lbl_8063D540->_128 < 2) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
        case 11:
            if (lbl_8063D540->_128 < 3) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
        case 14:
            if (lbl_8063D540->_128 < 4) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
        case 17:
            if (lbl_8063D540->_128 < 5) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
        case 20:
            if (lbl_8063D540->_128 < 6) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
        case 1:  fn_80253EB4(handle, element, 2, lbl_8041AAC8[lbl_8063D540->_165 - 1][lbl_8063D540->_166 - 1]); break;
        case 24: fn_80253EB4(handle, element, 1, 0); break;
        case 4:  index = lbl_8063D540->_124 - 1; break;
        case 7:  index = lbl_8063D540->_124; break;
        case 10: index = lbl_8063D540->_124 + 1; break;
        case 13: index = lbl_8063D540->_124 + 2; break;
        case 16: index = lbl_8063D540->_124 + 3; break;
        case 19: index = lbl_8063D540->_124 + 4; break;
        case 22: index = lbl_8063D540->_124 + 5; break;
    }
    if (lbl_8063D540->_124 != lbl_8063D540->_126 && lbl_8063D540->_12a == fn_80253DE0(handle)) {
        lbl_8063D540->_124 = lbl_8063D540->_126;
    }
    if (index != 0xFFFF && lbl_8063D540->_168[index] != 0xFFFF) {
        switch (lbl_8063CE34._70.fn_80398FE8(lbl_8063D540->_168[index])) {
            case 0x81: fn_80253EB4(handle, element, 1, 0); break;
            case 0x82: fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005AC60(0x402, 0x21410C00))); break;
            case 0x83:
                switch (fn_80162A90(lbl_8063CE34._70.fn_80398F80(lbl_8063D540->_168[index]))) {
                    case 0:
                    case 1:
                        fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005AC60(0x402, 0x21420C00)));
                        break;
                    case 2:
                        fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005AC60(0x402, 0x21430C00)));
                        break;
                }
                break;
        }
    }
}

// TODO Name: text callback of layout 22 of the main menu
void fn_8009E734(s16 handle, Unk802540F8 *element) {
    u32 id;
    Unk80058FD4 corners;
    u16 index = 0xFFFF;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 26:
            fn_80253EDC(handle, element, 6, &corners);
            fn_80059A3C(1, &corners);
            break;
        case 27:
            fn_80253EDC(handle, element, 6, &corners);
            fn_80059A3C(2, &corners);
            break;
        case 28:
            fn_80253EDC(handle, element, 6, &corners);
            fn_80059A3C(3, &corners);
            break;
        case 29:
            fn_80253EDC(handle, element, 6, &corners);
            fn_80059A3C(4, &corners);
            break;
        case 30:
            fn_80253EDC(handle, element, 6, &corners);
            fn_80059A3C(5, &corners);
            break;
        case 31:
            fn_80253EDC(handle, element, 6, &corners);
            fn_80059A3C(6, &corners);
            break;
        case 3:  index = lbl_8063D540->_124 - 1; break;
        case 6:  index = lbl_8063D540->_124; break;
        case 9:  index = lbl_8063D540->_124 + 1; break;
        case 12: index = lbl_8063D540->_124 + 2; break;
        case 15: index = lbl_8063D540->_124 + 3; break;
        case 18: index = lbl_8063D540->_124 + 4; break;
        case 21: index = lbl_8063D540->_124 + 5; break;
    }
    if (index != 0xFFFF && lbl_8063D540->_168[index] != 0xFFFF) {
        u32 text = lbl_8063CE34._70.fn_8039901C(lbl_8063D540->_168[index]);
        fn_80253EDC(handle, element, 6, &corners);
        u32 color = element->_0c._5;
        if (fn_80162A90(lbl_8063CE34._70.fn_80398F80(lbl_8063D540->_168[index])) == 0) {
            color |= 0xFFCF5F00;
        } else {
            color |= 0xFFFFFF00;
        }
        fn_8015C308(0xF, fn_802502F4(text));
        fn_80250398(0x3F9, 1, 0);
        s32 x = 25.0f + corners._00[0];
        s32 y = corners._10[0];
        s32 width = corners._00[1] - corners._00[0];
        s32 height = corners._10[2] - corners._10[0];
        fn_80250134(0x3F9, x, y, width, height, color);
    }
}

// TODO Name: element callback of layout 23 of the main menu
void fn_8009EA08(s16 handle, Unk8025402C *element) {
    u32 id;
    fn_80253E8C(handle, element, 3, &id);
    if (lbl_8063D540->_220_13) {
        switch (id) {
            case 0:
            case 1: fn_80253EB4(handle, element, 1, 0); break;
        }
    }
    if (id == 2) {
        fn_80253EB4(handle, element, 1, 0);
    }
}

// TODO Name: text callback of layout 23 of the main menu
void fn_8009EAA4(s16 handle, Unk802540F8 *element) {
    u32 id;
    Unk80058FD4 corners;
    fn_80253EDC(handle, element, 3, &id);
    if (!lbl_8063D540->_220_13) {
        switch (id) {
            case 1: {
                fn_80253EDC(handle, element, 6, &corners);
                u32 color = element->_0c._5 | 0xFFFFFF00;
                s32 x = corners._00[0];
                s32 y = corners._10[0];
                s32 width = corners._00[1] - corners._00[0];
                s32 height = corners._10[2] - corners._10[0];
                fn_8015C308(0x1B, reinterpret_cast<const void *>(lbl_8063D540->_167 + 1));
                fn_8015C308(0x1C, reinterpret_cast<const void *>(lbl_8063D540->_128));
                fn_80250134(0x43E3, x, y, width, height, color);
                break;
            }
        }
    }
}

// TODO Name: element callback of layout 24 of the main menu
void fn_8009EBAC(s16 handle, Unk8025402C *element) {
    u32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 7: fn_80253EB4(handle, element, 2, lbl_8063D540->_1ca[lbl_8063D540->_1ea]); break;
        case 8: fn_80253EB4(handle, element, 2, lbl_8063D540->_1ca[lbl_8063D540->_1ea + 1]); break;
        case 0xD:
            if (lbl_8063CE34._70.fn_80398FE8(lbl_8063D540->_168[lbl_8063D540->_167]) == 0x81) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0xF:
            switch (lbl_8063CE34._70.fn_80398FE8(lbl_8063D540->_168[lbl_8063D540->_167])) {
                case 0x81: fn_80253EB4(handle, element, 1, 0); break;
                case 0x82:
                    fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005AC60(0x402, 0x21410C00)));
                    break;
                case 0x83:
                    switch (fn_80162A90(lbl_8063CE34._70.fn_80398F80(lbl_8063D540->_168[lbl_8063D540->_167]))) {
                        case 0:
                        case 1:
                            fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005AC60(0x402, 0x21420C00)));
                            break;
                        case 2:
                            fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005AC60(0x402, 0x21430C00)));
                            break;
                    }
                    break;
            }
            break;
        case 9:
            if (lbl_8063D540->_1ea == 0) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
        case 0xA:
            if (lbl_8063D540->_1ea + 1 == lbl_8063D540->_1eb) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
        case 0xE:
            switch (lbl_8063CE34._70.fn_80398FE8(lbl_8063D540->_168[lbl_8063D540->_167])) {
                case 0x82: fn_80253EB4(handle, element, 2, 0x5088); break;
                case 0x83: fn_80253EB4(handle, element, 2, 0x5087); break;
            }
            break;
    }
    if (lbl_8063D540->_1ea != lbl_8063D540->_126 && lbl_8063D540->_12a == fn_80253DE0(handle)) {
        lbl_8063D540->_1ea = lbl_8063D540->_126;
    }
    if (lbl_8063D540->_220_13) {
        switch (id) {
            case 0xD:
            case 0xE:
            case 0xF: fn_80253EB4(handle, element, 1, 0); break;
        }
    }
}

// TODO Name: text callback of layout 24 of the main menu
void fn_8009EF28(s16 handle, Unk802540F8 *element) {
    u32 id;
    Unk80058FD4 corners;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 0xB: {
            GStexture *texture = fn_8005AC60(0x402, 0x215D0C00);
            fn_80253EDC(handle, element, 6, &corners);
            fn_8005AEA0(texture, &corners, lbl_8063D540->_1eb, lbl_8063D540->_1ea, FALSE, element->_0c._5);
            break;
        }
        case 3:
            fn_80253EDC(handle, element, 6, &corners);
            fn_80059A3C(1, &corners);
            break;
        case 4:
            fn_80253EDC(handle, element, 6, &corners);
            fn_80059A3C(2, &corners);
            break;
        case 5:
            if (lbl_8063CE34._70.fn_80398FE8(lbl_8063D540->_168[lbl_8063D540->_167]) != 0x81) {
                fn_80253EDC(handle, element, 6, &corners);
                fn_80059A3C(3, &corners);
            }
            break;
    }
}

// TODO Name: element callback of layout 31 of the main menu
void fn_8009F080(s16 handle, Unk8025402C *element) {
    u32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 1:  break;
        default: fn_80253EB4(handle, element, 1, 0); break;
    }
}

// TODO Name: text callback of layout 31 of the main menu
void fn_8009F0E0(s16 handle, Unk802540F8 *element) {
    u32 id;
    Unk80058FD4 corners;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 1: {
            fn_80253EDC(handle, element, 6, &corners);
            u32 color = element->_0c._5 | 0xFFFFFF00;
            u16 text = lbl_8063CE34._70.fn_8039901C(lbl_8063D540->_168[lbl_8063D540->_167]);
            fn_8015C308(0xF, fn_802502F4(text));
            u32 textWidth = (u16)fn_80250398(0x3F8, 1, 0);
            s32 width = corners._00[1] - corners._00[0];
            s32 height = corners._10[2] - corners._10[0];
            s32 x = corners._00[0] + ((s16)width - textWidth) / 2;
            s32 y = corners._10[0];
            fn_80250134(0x3F8, x, y, width, height, color);
            break;
        }
    }
}

/* 0x803FBBC0 */ static const u32 lbl_803FBBC0[5] = {0x4C4, 0x4C6, 0x4C8, 0x4C5, 0x4C7};
/* 0x803FBBD4 */ static const u32 lbl_803FBBD4[5][17] = {
    {0x2A540C00,
     0x2A4D0C00, 0x2A550C00,
     0x2A520C00, 0x2A4F0C00,
     0x2A490C00, 0x2A570C00,
     0x2A500C00, 0x2A580C00,
     0x2A4E0C00, 0x2A590C00,
     0x2A4B0C00, 0x2A510C00,
     0x2A530C00, 0x2A560C00,
     0x2A4A0C00, 0x2A4C0C00},
    {0x2A760C00,
     0x2A6F0C00, 0x2A770C00,
     0x2A740C00, 0x2A710C00,
     0x2A6B0C00, 0x2A790C00,
     0x2A720C00, 0x2A7A0C00,
     0x2A700C00, 0x2A7B0C00,
     0x2A6D0C00, 0x2A730C00,
     0x2A750C00, 0x2A780C00,
     0x2A6C0C00, 0x2A6E0C00},
    {0x2A980C00,
     0x2A910C00, 0x2A990C00,
     0x2A960C00, 0x2A930C00,
     0x2A8D0C00, 0x2A9B0C00,
     0x2A940C00, 0x2A9C0C00,
     0x2A920C00, 0x2A9D0C00,
     0x2A8F0C00, 0x2A950C00,
     0x2A970C00, 0x2A9A0C00,
     0x2A8E0C00, 0x2A900C00},
    {0x2A650C00,
     0x2A5E0C00, 0x2A660C00,
     0x2A630C00, 0x2A600C00,
     0x2A5A0C00, 0x2A680C00,
     0x2A610C00, 0x2A690C00,
     0x2A5F0C00, 0x2A6A0C00,
     0x2A5C0C00, 0x2A620C00,
     0x2A640C00, 0x2A670C00,
     0x2A5B0C00, 0x2A5D0C00},
    {0x2A870C00,
     0x2A800C00, 0x2A880C00,
     0x2A850C00, 0x2A820C00,
     0x2A7C0C00, 0x2A8A0C00,
     0x2A830C00, 0x2A8B0C00,
     0x2A810C00, 0x2A8C0C00,
     0x2A7E0C00, 0x2A840C00,
     0x2A860C00, 0x2A890C00,
     0x2A7D0C00, 0x2A7F0C00}
};
/* 0x8040EFA0 */ static u32 lbl_8040EFA0[17] = {17, 10, 18, 15, 12, 6, 20, 13, 21, 11, 22, 8, 14, 16, 19, 7, 9};

// TODO Name: element callback of layout 25 of the main menu
void fn_8009F21C(s16 handle, Unk8025402C *element) {
    u32 id;
    GStexture *texture = NULL;
    u32 index = 0xFFFF;
    u32 textIndex = 0xFFFF;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 1: fn_80253EB4(handle, element, 2, 0x5233); break;
        case 0x2A:
            if (fn_80058BA4() == 3) {
                element->_24[0] = -52.0f;
            }
            fn_80253EB4(handle, element, 2, 0x52FD);
            break;
        case 0x29: fn_80253EB4(handle, element, 2, 0x5232); break;
        case 2:
            element->_24[1] = 3.0f;
            fn_80253EB4(handle, element, 2, 0x550F);
            break;
        case 3:
            element->_24[1] = 3.0f;
            fn_80253EB4(handle, element, 2, 0x5517);
            break;
        case 4:
            element->_24[1] = 3.0f;
            fn_80253EB4(handle, element, 2, 0x5518);
            break;
        case 5:
            element->_24[1] = 3.0f;
            fn_80253EB4(handle, element, 2, 0x5519);
            break;
        case 0x7:  index = 0; break;
        case 0x8:  index = 1; break;
        case 0x9:  index = 2; break;
        case 0xA:  index = 3; break;
        case 0xB:  index = 4; break;
        case 0xC:  index = 5; break;
        case 0xD:  index = 6; break;
        case 0xE:  index = 7; break;
        case 0xF:  index = 8; break;
        case 0x10: index = 9; break;
        case 0x11: index = 10; break;
        case 0x12: index = 11; break;
        case 0x13: index = 12; break;
        case 0x14: index = 13; break;
        case 0x15: index = 14; break;
        case 0x16: index = 15; break;
        case 0x17: index = 16; break;
        case 0x28: textIndex = 0; break;
        case 0x27: textIndex = 1; break;
        case 0x26: textIndex = 2; break;
        case 0x25: textIndex = 3; break;
        case 0x24: textIndex = 4; break;
        case 0x23: textIndex = 5; break;
        case 0x22: textIndex = 6; break;
        case 0x21: textIndex = 7; break;
        case 0x20: textIndex = 8; break;
        case 0x1F: textIndex = 9; break;
        case 0x1E: textIndex = 10; break;
        case 0x1D: textIndex = 11; break;
        case 0x1C: textIndex = 12; break;
        case 0x1B: textIndex = 13; break;
        case 0x1A: textIndex = 14; break;
        case 0x19: textIndex = 15; break;
        case 0x18: textIndex = 16; break;
    }
    if (index != 0xFFFF) {
        texture = fn_8005A9F8(lbl_8040EFA0[index]);
    }
    if (textIndex != 0xFFFF) {
        texture = fn_8005AC60(lbl_803FBBC0[fn_80058BA4()], lbl_803FBBD4[fn_80058BA4()][textIndex]);
    }
    if (texture != NULL) {
        fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(texture));
    }
}

// TODO Name: text callback of layout 25 of the main menu
void fn_8009F510(s16 handle, Unk802540F8 *element) {
    u32 id;
    fn_80253EDC(handle, element, 3, &id);
}

// TODO Name: element callback of layout 26 of the main menu
void fn_8009F53C(s16 handle, Unk8025402C *element) {
    u32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 2:
            if (lbl_8063D540->_167 == 0) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
        case 3:
            if (lbl_8063D540->_167 + 1 >= lbl_8063D540->_1c8) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
    }
}

// TODO Name: text callback of layout 26 of the main menu
void fn_8009F604(s16 handle, Unk802540F8 *element) {
    u32 id;
    Unk80058FD4 corners;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 0:
            fn_80253EDC(handle, element, 6, &corners);
            fn_80059A3C(7, &corners);
            break;
        case 1:
            fn_80253EDC(handle, element, 6, &corners);
            fn_80059A3C(8, &corners);
            break;
    }
}
