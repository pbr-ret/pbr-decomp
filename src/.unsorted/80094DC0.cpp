#include ".unsorted/80094DC0.hpp"

#include ".unsorted/8000ADC0.hpp"
#include ".unsorted/800559D4.hpp"
#include ".unsorted/800598F8.hpp"
#include ".unsorted/8007F8C4.hpp"
#include ".unsorted/80091268.hpp"
#include ".unsorted/8011C974.hpp"
#include ".unsorted/80158E50.hpp"
#include ".unsorted/80162784.hpp"
#include ".unsorted/80250F18.hpp"
#include ".unsorted/80253FEC.hpp"

#include "common.hpp"

extern f32 lbl_8063D988;

// TODO Name: states 0xF to 0x13 of scene 0x898, where the player picks a number from 1 to lbl_8063EDB8. Returns FALSE
// for any other state.
BOOL fn_80094DC0() {
    BOOL handled = TRUE;
    switch (lbl_8063ECE2) {
        case 0xF:
            lbl_8063ED0C = 1;
            fn_800598F8(0, 0);
            lbl_8063ED04 = (s32)(0.5f + 30.0f * lbl_8063D988);
            fn_80253E10(lbl_8047AA70[3], 4, -20.0f);
            fn_80253DF0(lbl_8047AA70[3], 8, 1);
            fn_80253DB0(lbl_8047AA70[3], 4, 0);
            lbl_8063ED31 = 12;
            fn_80253DF0(lbl_8047AA70[9], 8, 1);
            fn_80253DB0(lbl_8047AA70[9], 6, 0);
            fn_80253DF0(lbl_8047AA70[11], 8, 1);
            fn_80253DB0(lbl_8047AA70[11], 0, 0);
            lbl_8063ECE4 = 12;
            fn_80253DF0(lbl_8047AA60[0], 8, 1);
            fn_80253DB0(lbl_8047AA60[0], 2, 0);
            fn_80253DF0(lbl_8047AA60[2], 8, 1);
            fn_80253DB0(lbl_8047AA60[2], 2, 0);
            lbl_8063EDB8 = fn_80162A90(0x249) + 1;
            if (lbl_8063EDB8 > 8) {
                lbl_8063EDB8 = 8;
            }
            fn_800562BC();
            lbl_8063ECE2 = 0x10;
            break;
        case 0x10:
            if (fn_80253DD0(lbl_8047AA70[3]) == 3) {
                lbl_8063ECE2 = 0x11;
                fn_800598F8(0, 0);
                fn_800599C8(0x1F, 0, 0, 1, 0x1E, 0);
                fn_800599C8(1, 0, 0x1F, 0x20, 0x1E, 0);
                fn_800599C8(0x20, 0, 1, 0, 0x1E, 0);
                fn_800599C8(0x1E, 1, 0, 0, 0, 0);
            }
            break;
        case 0x11:
            if (lbl_8063EDA8[0] || lbl_8063EDA8[1] || lbl_8063EDB0[0] || lbl_8063EDB0[1]) {
                break;
            }
            fn_800599C0(0x1E);
            lbl_8063ECE8 = fn_80059A6C(9, lbl_8063ED0C, 0, 1);
            lbl_8063ECEC = lbl_8063ECE8 & 0xFFFF;
            if (lbl_8063ECE8 & 0x80000000) {
                switch (lbl_8063ECEC) {
                    case 0x1F:
                        if (lbl_8063EDB8 == 1) {
                            fn_8000B170(0x222, 0, 1.0f);
                            break;
                        }
                        fn_8000B170(0x223, 0, 1.0f);
                        fn_80253DB0(lbl_8047AA70[9], 2, 0);
                        fn_80253DB0(lbl_8047AA70[3], 2, 0);
                        fn_80253DB0(lbl_8047AA60[2], 2, 0);
                        if (lbl_8063ED10 == 1) {
                            lbl_8063ED10 = lbl_8063EDB8;
                        } else {
                            lbl_8063ED10--;
                        }
                        lbl_8063ED0C = 1;
                        lbl_8063EDA8[0] = 1;
                        lbl_8063EDA8[1] = 1;
                        break;
                    case 1:
                        fn_8005A4CC(1);
                        fn_80253DB0(lbl_8047AA70[9], 4, 0);
                        fn_80253DB0(lbl_8047AA70[3], 1, 0);
                        fn_80253DB0(lbl_8047AA60[2], 2, 0);
                        lbl_8063ECE2 = 0x12;
                        lbl_8063ED0C = 2;
                        break;
                    case 0x20:
                        if (lbl_8063EDB8 == 1) {
                            fn_8000B170(0x222, 0, 1.0f);
                            break;
                        }
                        fn_8000B170(0x223, 0, 1.0f);
                        fn_80253DB0(lbl_8047AA70[9], 3, 0);
                        fn_80253DB0(lbl_8047AA70[3], 2, 0);
                        fn_80253DB0(lbl_8047AA60[2], 2, 0);
                        if (lbl_8063ED10 == lbl_8063EDB8) {
                            lbl_8063ED10 = 1;
                        } else {
                            lbl_8063ED10++;
                        }
                        lbl_8063ED0C = 3;
                        lbl_8063EDB0[0] = 1;
                        lbl_8063EDB0[1] = 1;
                        break;
                    case 0x1E:
                    case 0xFFFF:
                        fn_80253DB0(lbl_8047AA70[9], 4, 0);
                        fn_80253DB0(lbl_8047AA70[3], 2, 0);
                        fn_80253DB0(lbl_8047AA60[2], 1, 0);
                        lbl_8063ECE2 = 0x12;
                        lbl_8063ED0C = 4;
                        break;
                }
            } else {
                switch (lbl_8063ECEC) {
                    case 0x1F:
                        fn_80253DB0(lbl_8047AA70[9], 0, 0);
                        fn_80253DB0(lbl_8047AA70[3], 2, 0);
                        fn_80253DB0(lbl_8047AA60[2], 2, 0);
                        lbl_8063ED0C = 1;
                        break;
                    case 1:
                        fn_80253DB0(lbl_8047AA70[9], 4, 0);
                        fn_80253DB0(lbl_8047AA70[3], 0, 0);
                        fn_80253DB0(lbl_8047AA60[2], 2, 0);
                        lbl_8063ED0C = 2;
                        break;
                    case 0x20:
                        fn_80253DB0(lbl_8047AA70[9], 1, 0);
                        fn_80253DB0(lbl_8047AA70[3], 2, 0);
                        fn_80253DB0(lbl_8047AA60[2], 2, 0);
                        lbl_8063ED0C = 3;
                        break;
                    case 0x1E:
                        fn_80253DB0(lbl_8047AA70[9], 4, 0);
                        fn_80253DB0(lbl_8047AA70[3], 2, 0);
                        fn_80253DB0(lbl_8047AA60[2], 0, 0);
                        lbl_8063ED0C = 4;
                        break;
                }
            }
            break;
        case 0x12:
            fn_80056274();
            if (--lbl_8063ED04 == 0) {
                fn_80253DB0(lbl_8047AA70[3], 3, 0);
                fn_80253DB0(lbl_8047AA70[9], 5, 0);
                fn_80253DB0(lbl_8047AA60[0], 1, 0);
                fn_80253DB0(lbl_8047AA60[2], 3, 0);
                lbl_8063ECE2 = 0x13;
                lbl_8063ED04 = (s32)(0.5f + 30.0f * lbl_8063D988);
            }
            break;
        case 0x13:
            if (--lbl_8063ED04 == 0) {
                lbl_8063ED04 = (s32)(0.5f + 30.0f * lbl_8063D988);
                fn_80253E10(lbl_8047AA70[3], 4, 20.0f);
                fn_80253DF0(lbl_8047AA70[3], 8, 0);
                fn_80253DF0(lbl_8047AA70[9], 8, 0);
                fn_80253DF0(lbl_8047AA60[0], 8, 0);
                fn_80253DF0(lbl_8047AA60[2], 8, 0);
                switch (lbl_8063ED0C) {
                    case 2:
                        lbl_8063ED90->_0145 = lbl_8063ED10 - 1;
                        fn_80162940(0x24A, lbl_8063ED10 - 1, TRUE);
                        lbl_8063ECE2 = 0x1E;
                        break;
                    case 4: lbl_8063ECE2 = 8; break;
                }
            }
            break;
        default: handled = FALSE; break;
    }
    return handled;
}

// TODO Name: text callback of the layout that shows the number
void fn_80095598(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 3:
            fn_80094974(0, element);
            switch (lbl_8063ED11) {
                case 1: fn_80253EB4(handle, element, 2, 0x2A47); break;
                case 2: fn_80253EB4(handle, element, 2, 0x2A48); break;
                case 3: fn_80253EB4(handle, element, 2, 0x2A49); break;
                case 4: fn_80253EB4(handle, element, 2, 0x2A4A); break;
                case 5: fn_80253EB4(handle, element, 2, 0x51E0); break;
                case 6: fn_80253EB4(handle, element, 2, 0x51E1); break;
                case 7: fn_80253EB4(handle, element, 2, 0x51E2); break;
                case 8: fn_80253EB4(handle, element, 2, 0x51E3); break;
            }
            break;
        case 2: fn_80094974(1, element); break;
    }
}

// TODO Name: element callback of the same layout
void fn_800956F0(s16 handle, Unk802540F8 *element) {
    s32 id;
    f32 corners[8];
    fn_80253EDC(handle, element, 3, &id);
    if (id == 0) {
        fn_80253EDC(handle, element, 6, corners);
        fn_80059A3C(1, corners);
    }
    switch (lbl_8063ED0C) {
        case 1: fn_8015C4F4(2, 0x2A4F); break;
        case 2:
            switch (lbl_8063ED10) {
                case 1: fn_8015C4F4(2, 0x2A4B); break;
                case 2: fn_8015C4F4(2, 0x2A4C); break;
                case 3: fn_8015C4F4(2, 0x2A4D); break;
                case 4: fn_8015C4F4(2, 0x2A4E); break;
                case 5: fn_8015C4F4(2, 0x51E4); break;
                case 6: fn_8015C4F4(2, 0x51E5); break;
                case 7: fn_8015C4F4(2, 0x51E6); break;
                case 8: fn_8015C4F4(2, 0x51E7); break;
            }
            break;
        case 3: fn_8015C4F4(2, 0x2A50); break;
        case 4: fn_8015C4F4(2, 0x2A57); break;
    }
}

// TODO Name: darkens the elements 3 and 4 of the layout of the arrows when there is one number
void fn_80095858(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 3:
        case 4:
            if (lbl_8063EDB8 == 1) {
                element->_2 = 0x40;
                element->_3 = 0x40;
                element->_4 = 0x40;
                element->_5 = 0xFF;
            }
            break;
    }
}

// TODO Name: gives the corners of the arrows to their buttons
void fn_800958CC(s16 handle, Unk802540F8 *element) {
    s32 id;
    f32 corners[8];
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 4:
            fn_80253EDC(handle, element, 6, corners);
            fn_80059A3C(0x1F, corners);
            break;
        case 3:
            fn_80253EDC(handle, element, 6, corners);
            fn_80059A3C(0x20, corners);
            break;
    }
}
