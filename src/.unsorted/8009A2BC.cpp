#include ".unsorted/8009A2BC.hpp"

#include ".unsorted/8000ADC0.hpp"
#include ".unsorted/8005018C.hpp"
#include ".unsorted/800559D4.hpp"
#include ".unsorted/800598F8.hpp"
#include ".unsorted/8005A588.hpp"
#include ".unsorted/8007F8C4.hpp"
#include ".unsorted/8008A2D4.hpp"
#include ".unsorted/8008D8CC.hpp"
#include ".unsorted/80091268.hpp"
#include ".unsorted/800F8AC4.hpp"
#include ".unsorted/8011C974.hpp"
#include ".unsorted/8015D390.hpp"
#include ".unsorted/80162784.hpp"
#include ".unsorted/80249D38.hpp"
#include ".unsorted/80250F18.hpp"
#include ".unsorted/80253FEC.hpp"
#include "ds/pokemon.hpp"
#include "gs/GSmath.hpp"

#include <string.h>

#include "common.hpp"

extern f32 lbl_8063D988;

// TODO Name: shuffles the twelve Pokemon of the first team of each side
void fn_8009A2BC(Unk8011C974 *arg0) {
    Unk80058EA0_1FC *mons = new Unk80058EA0_1FC[12];
    s32 order[12];
    for (s32 i = 0; i < 12; i++) {
        order[i] = i;
    }
    for (s32 i = 0; i < 12; i++) {
        u32 *seed = GSmath::getRandSeed();
        *seed = *seed * 0x343FD + 0x269EC3;
        s32 other = (s32)(*seed >> 16) % 12;
        if (other == i) {
            other++;
            if (other == 12) {
                other = 0;
            }
        }
        s32 swapped = order[i];
        order[i] = order[other];
        order[other] = swapped;
    }
    for (s32 i = 0; i < 12; i++) {
        s32 slot = order[i];
        if (slot < 6) {
            mons[i] = arg0->_1ffc[0][0]._1fc[slot];
        } else {
            mons[i] = arg0->_1ffc[1][0]._1fc[slot - 6];
        }
    }
    for (s32 i = 0; i < 12; i++) {
        if (i < 6) {
            arg0->_1ffc[0][0]._1fc[i] = mons[i];
        } else {
            arg0->_1ffc[1][0]._1fc[i - 6] = mons[i];
        }
        lbl_8047B100[i] = mons[i];
    }
    delete[] mons;
}

// TODO Name: states 0x81 to 0x8F of scene 0x898, except 0x83, 0x8A and 0x8E, where the player chooses Pokemon among
// twelve. Returns FALSE for any other state.
BOOL fn_8009A5A8() {
    s32 index;
    BOOL handled = TRUE;
    switch (lbl_8063ECE2) {
        case 0x81: {
            s32 level = 50;
            fn_8008AA2C();
            switch (lbl_8063ED90->_009a) {
                case 1:
                    fn_8011E0AC(30);
                    level = 30;
                    break;
                case 2:
                    fn_8011E0AC(50);
                    level = 50;
                    break;
                case 4:
                    fn_8011E158(5);
                    level = 5;
                    break;
                case 3: break;
            }
            for (s32 i = 0; i < 6; i++) {
                lbl_8063ED90->_3bac[0][0]._1fc[i] = lbl_8063ED90->_044c[0][0]._1fc[i] =
                    lbl_8063ED90->_1ffc[0][0]._1fc[i];
            }
            for (s32 i = 0; i < 6; i++) {
                lbl_8063ED90->_3bac[1][0]._1fc[i] = lbl_8063ED90->_044c[1][0]._1fc[i] =
                    lbl_8063ED90->_1ffc[1][0]._1fc[i];
            }
            fn_8009A2BC(lbl_8063ED90);
            for (s32 i = 0; i < 12; i++) {
                BoxPokemon_SetValue(lbl_8047B100[i].boxMon(), MON_DATA_MET_LEVEL, &level);
            }
            lbl_8063ECE2 = 0x82;
        }
        // fallthrough
        case 0x82:
            fn_800563EC(10, FALSE);
            fn_800562BC();
            fn_800598F8(0, 0);
            fn_800579FC(1);
            lbl_8063ED38 = fn_8015F690()->_4c;
            lbl_8063ECE4 = 8;
            fn_80253DF0(lbl_8047AA60[0], 8, 1);
            fn_80253DB0(lbl_8047AA60[0], 2, 0);
            fn_80253DF0(lbl_8047AA88[11], 8, 1);
            fn_80253DB0(lbl_8047AA88[11], 29, 0);
            fn_80253DF0(lbl_8047AA88[12], 8, 1);
            fn_80253DB0(lbl_8047AA88[12], 4, 0);
            fn_80253DF0(lbl_8047AA88[14], 8, 1);
            fn_80253DB0(lbl_8047AA88[14], 4, 0);
            fn_80253E10(lbl_8047AA88[14], 3, 312.0f);
            lbl_8063ECE2 = 0x83;
            lbl_8063ED04 = (s32)(0.5f + 30.0f * lbl_8063D988);
            break;
        case 0x84:
            if (fn_80253DD0(lbl_8047AA88[11]) == 3) {
                lbl_8063ECE2 = 0x85;
                if (fn_80162A90(0x27E) == 0) {
                    fn_80162940(0x27E, 1, TRUE);
                    fn_8025009C(0x2AC9, 40, 240, 560, 124, -1, 0, 1);
                } else {
                    lbl_8063ECE2 = 0x86;
                }
            }
            break;
        case 0x85:
            if (!fn_802502E4(0x2AC9)) {
                lbl_8063ECE2 = 0x86;
            }
            break;
        case 0x86:
            fn_8000B170(0x21F, 0, 1.0f);
            fn_80253DB0(lbl_8047AA88[11], 27, 0);
            lbl_8063ECE2 = 0x87;
            break;
        case 0x87:
            if (fn_80253DD0(lbl_8047AA88[11]) == 3) {
                lbl_8063ECE2 = 0x88;
            }
            break;
        case 0x88:
            if (--lbl_8063ED04 == 0) {
                lbl_8063ED04 = (s32)(0.5f + 30.0f * lbl_8063D988);
                lbl_8063ECE2 = 0x89;
                fn_800598F8(0, 0);
                fn_800599C8(1, 0, 0, 2, 3, 0);
                fn_800599C8(2, 0, 1, 7, 4, 0);
                fn_800599C8(3, 1, 0, 4, 5, 0);
                fn_800599C8(4, 2, 3, 9, 6, 0);
                fn_800599C8(5, 3, 0, 6, 0, 0);
                fn_800599C8(6, 4, 5, 11, 0, 0);
                fn_800599C8(7, 0, 2, 8, 9, 0);
                fn_800599C8(8, 0, 7, 0, 10, 0);
                fn_800599C8(9, 7, 4, 10, 11, 0);
                fn_800599C8(10, 8, 9, 0, 12, 0);
                fn_800599C8(11, 9, 6, 12, 0, 0);
                fn_800599C8(12, 10, 11, 0, 0, 0);
            }
            break;
        case 0x89:
            if (lbl_8063ED23 == 0) {
                lbl_8063ECE8 = fn_80059A6C(0x40, lbl_8063ED0C, 0, 1);
            } else if (lbl_8063ED23 == 1) {
                lbl_8063ECE8 = fn_80059A6C(0x48, 20, 0, 1);
            } else {
                lbl_8063ECE8 = fn_80059A6C(0x38, lbl_8063ED0C, 0, 1);
            }
            if (lbl_8063ED23 == 0 && (lbl_8063ECE8 & 0x4000)) {
                s32 index = (lbl_8063ECE8 & 0xF) - 1;
                if (lbl_8063ED48 != lbl_8063ED18) {
                    lbl_8063ECE2 = 0x8B;
                } else if (!lbl_8047AAF8[index]) {
                    for (s32 i = 0; i < 12; i++) {
                        if (lbl_8063ED18 - 1 == lbl_8047AAC8[i]) {
                            lbl_8047AAF8[i] = 0;
                        }
                    }
                    lbl_8063ED18--;
                } else {
                    lbl_8047AAF8[index] = 0;
                    lbl_8063ED18--;
                    for (s32 i = 0; i < 12; i++) {
                        if (lbl_8047AAC8[i] > lbl_8047AAC8[index]) {
                            lbl_8047AAC8[i]--;
                        }
                    }
                }
            } else if (lbl_8063ECE8 & 0x80000000) {
                if (lbl_8063ED23 == 0) {
                    index = (lbl_8063ECE8 & 0xF) - 1;
                    if (index < 20) {
                        lbl_8063EDE4 = index + 12;
                        fn_80253DB0(lbl_8047AA88[11], (u16)lbl_8063EDE4, 0);
                        if (lbl_8063ED48 > lbl_8063ED18 && !lbl_8047AAF8[index]) {
                            lbl_8047AAC8[index] = lbl_8063ED18++;
                        }
                        if (lbl_8047AAF8[index]) {
                            lbl_8047AAF8[index] = 0;
                            lbl_8063ED18--;
                            for (lbl_8063EDD4 = 0; lbl_8063EDD4 < 12; lbl_8063EDD4++) {
                                if (lbl_8047AAC8[lbl_8063EDD4] > lbl_8047AAC8[index]) {
                                    lbl_8047AAC8[lbl_8063EDD4]--;
                                }
                            }

                            if (lbl_8063ED48 == lbl_8063ED18) {
                                lbl_8063ED23 = 0;
                            }
                            lbl_8063EDE8 = lbl_8063ECE8 - 1;
                            fn_80253DB0(lbl_8047AA88[11], (u16)lbl_8063EDE8, 0);
                        } else {
                            lbl_8047AAF8[index] = 1;
                            if (lbl_8063ED48 == lbl_8063ED18) {
                                lbl_8063ED23 = 1;
                                fn_800598F8(0, 0);
                                fn_800599C8(20, 0, 0, 25, 0, 0);
                                fn_800599C8(25, 0, 20, 0, 0, 0);
                                fn_80253DB0(lbl_8047AA88[12], 0, 0);
                            }
                        }
                    }
                } else if (lbl_8063ED23 == 1) {
                    lbl_8063ECEC = lbl_8063ECE8 & 0xFFFF;
                    switch (lbl_8063ECEC) {
                        case 1:
                        case 20:
                            fn_8005A4CC(1);
                            fn_80253DB0(lbl_8047AA88[12], 1, 0);
                            lbl_8063ED23 = 2;
                            fn_80253DB0(lbl_8047AA88[12], 2, 0);
                            break;
                        case 2:
                        case 25:
                        case 0x4001:
                        case 0x4002:
                        case 0x4014:
                        case 0x4019:
                            fn_8005A4CC(2);
                            fn_80253DB0(lbl_8047AA88[12], 6, 0);
                            for (lbl_8063EDD4 = 0; lbl_8063EDD4 < 12; lbl_8063EDD4++) {
                                if (lbl_8063ED18 - 1 == lbl_8047AAC8[lbl_8063EDD4]) {
                                    lbl_8047AAF8[lbl_8063EDD4] = 0;
                                }
                            }
                            lbl_8063ED18--;
                            lbl_8063ED0C = 1;
                            lbl_8063ED23 = 0;
                            lbl_8063ECE2 = 0x88;
                            fn_80253DB0(lbl_8047AA88[12], 2, 0);
                            break;
                    }
                }
            } else if (lbl_8063ECE8 != 0) {
                if (lbl_8063ED23 == 0) {
                    fn_80253DB0(lbl_8047AA88[12], 2, 0);
                    lbl_8063EDE8 = lbl_8063ECE8 - 1;
                    fn_80253DB0(lbl_8047AA88[11], (u16)lbl_8063EDE8, 0);
                    lbl_8063ED0C = lbl_8063ECE8;
                } else if (lbl_8063ED23 == 1) {
                    fn_80253DB0(lbl_8047AA88[11], 26, 0);
                    lbl_8063ECEC = lbl_8063ECE8 & 0xFFFF;
                    switch (lbl_8063ECEC) {
                        case 1:
                        case 20: fn_80253DB0(lbl_8047AA88[12], 0, 0); break;
                        case 2:
                        case 25: fn_80253DB0(lbl_8047AA88[12], 5, 0); break;
                    }
                }
            } else {
                if (--lbl_8063ED2C == 0) {
                    lbl_8063ED2C = (s32)(0.5f + 30.0f * lbl_8063D988);
                    if (lbl_8063ED4C > lbl_8063ED1C) {
                        lbl_8063ED1C++;
                    }
                    if (lbl_8063ED4C == lbl_8063ED1C && lbl_8063ED24 != 2) {
                        lbl_8063ED24 = 2;
                    }
                }
                if (lbl_8063ED23 == 2 && lbl_8063ED24 == 2 && --lbl_8063ED04 == 0) {
                    lbl_8063ED04 = (s32)(0.5f + 30.0f * lbl_8063D988);
                    fn_80253DB0(lbl_8047AA60[0], 1, 0);
                    fn_80253DB0(lbl_8047AA88[11], 24, 0);
                    lbl_8063ECE2 = 0x8D;
                    fn_8005018C(2, 2.0f);
                    fn_8000B170(0x233, 0, 1.0f);
                    lbl_8063ED04 = (s32)(0.5f + 120.0f * lbl_8063D988);
                    for (s32 i = lbl_8063ED48; i < 6; i++) {
                        lbl_8063ED90->_044c[0][0]._1fc[i]._8a_7 = 0;
                        memset(&lbl_8063ED90->_044c[0][0]._1fc[i]._00,
                               0,
                               sizeof(lbl_8063ED90->_044c[0][0]._1fc[i]._00));
                        lbl_8063ED90->_1ffc[0][0]._1fc[i]._8a_7 = 0;
                        memset(&lbl_8063ED90->_1ffc[0][0]._1fc[i]._00,
                               0,
                               sizeof(lbl_8063ED90->_1ffc[0][0]._1fc[i]._00));
                    }
                }
            }
            break;
        case 0x8B:
            fn_80253DB0(lbl_8047AA60[0], 1, 0);
            fn_80253DB0(lbl_8047AA88[11], 24, 0);
            fn_80253DB0(lbl_8047AA88[14], 3, 0);
            fn_800F9404(lbl_8047B100[lbl_8063ED0C - 1].boxMon(), NULL, lbl_8063ED0C - 1, fn_8009C0F0, NULL);
            lbl_8063ECE2 = 0x8C;
            break;
        case 0x8C:
            if (fn_80253DD0(lbl_8047AA88[11]) == 3) {
                fn_80253DF0(lbl_8047AA88[11], 8, 0);
                fn_80253DF0(lbl_8047AA60[0], 8, 0);
                if (fn_800F95AC() == 0xFFFFFFFE) {
                    fn_80253DF0(lbl_8047AA88[11], 8, 1);
                    fn_80253DF0(lbl_8047AA60[0], 8, 1);
                    fn_80253DB0(lbl_8047AA88[11], 25, 0);
                    fn_80253DB0(lbl_8047AA60[0], 2, 0);
                    fn_80253DB0(lbl_8047AA88[14], 4, 0);
                    lbl_8063ECE2 = 0x88;
                }
            }
            break;
        case 0x8D:
            if (--lbl_8063ED04 == 0) {
                fn_80057FB4(1);
                lbl_8063ED04 = (s32)(0.5f + 30.0f * lbl_8063D988);
                lbl_8063ECE2 = 0x8E;
                fn_80253DB0(lbl_8047AA60[0], 1, 0);
                fn_80253DB0(lbl_8047AA88[11], 28, 0);
                for (s32 i = 0; i < 6; i++) {
                    lbl_8063ED90->_044c[1][0]._1fc[i] = lbl_8063ED90->_1ffc[1][0]._1fc[i] =
                        lbl_8063ED90->_3bac[1][0]._1fc[i];
                }
                for (u32 i = 0; i < lbl_8063ED48; i++) {
                    lbl_8063ED90->_044c[0][0]._1fc[i] = lbl_8063ED90->_1ffc[0][0]._1fc[i];
                }
            }
            break;
        case 0x8F:
            fn_80056458(TRUE);
            fn_80089F50(lbl_8063ED90->_0010);
            break;
        default: handled = FALSE; break;
    }
    return handled;
}

// TODO Name: text callback of the layout of the twelve Pokemon
void fn_8009B6B4(s16 handle, Unk8025402C *element) {
    u32 id;
    GStexture *texture;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 0x7D:
            if (lbl_8063ED23 == 0) {
                if (lbl_8063ED48 == lbl_8063ED18) {
                    fn_80253EB4(handle, element, 2, 0x2A6B);
                } else {
                    for (int i = 1; i <= 12; i++) {
                        if (lbl_8063ED0C == i) {
                            if (lbl_8047AAF8[i - 1]) {
                                fn_80253EB4(handle, element, 2, 0x2A69);
                            } else {
                                fn_80253EB4(handle, element, 2, 0x2A68);
                            }
                            break;
                        }
                    }
                }
            } else if (lbl_8063ED23 == 2 && lbl_8063ECE2 < 0x8D) {
                fn_80253EB4(handle, element, 2, 0);
            }
            break;
        case 0x87: fn_80253EB4(handle, element, 2, 0); break;
        case 0x81: fn_80253EB4(handle, element, 2, 0); break;
        case 0x88: fn_80253EB4(handle, element, 2, 0); break;
        case 0x7F:
            if (lbl_8063ED23 == 0) {
                if (lbl_8063ED48 == lbl_8063ED18) {
                    fn_80253EB4(handle, element, 2, 0x2A6C);
                } else {
                    fn_80253EB4(handle, element, 2, 0x2A6A);
                }
            }
            break;
        case 0x70:
            if (lbl_8063ED23 != 0) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0x7E:
            if (lbl_8063ED23 == 0) {
                if (lbl_8063ED38 == 0) {
                    texture = fn_8005AC60(0x3EF, 0x19900C00);
                } else if (lbl_8063ED38 == 1) {
                    texture = fn_8005AC60(0x3EF, 0x19910C00);
                } else if (lbl_8063ED38 == 2) {
                    texture = fn_8005AC60(0x3EF, 0x198F0C00);
                }
                fn_80253EB4(handle, element, 1, (u32)texture);
            }
            break;
        case 0x80:
            if (lbl_8063ED23 == 0) {
                if (lbl_8063ED38 == 0) {
                    texture = fn_8005AC60(0x3EF, 0x19910C00);
                } else if (lbl_8063ED38 == 1) {
                    texture = fn_8005AC60(0x3EF, 0x19900C00);
                } else if (lbl_8063ED38 == 2) {
                    texture = fn_8005AC60(0x3EF, 0x198E0C00);
                }
                fn_80253EB4(handle, element, 1, (u32)texture);
            }
            break;
        case 0x21: fn_8005B294(handle, element, lbl_8047B100[0].boxMon()); break;
        case 0x27: fn_8005B294(handle, element, lbl_8047B100[1].boxMon()); break;
        case 0x2D: fn_8005B294(handle, element, lbl_8047B100[2].boxMon()); break;
        case 0x33: fn_8005B294(handle, element, lbl_8047B100[3].boxMon()); break;
        case 0x39: fn_8005B294(handle, element, lbl_8047B100[4].boxMon()); break;
        case 0x3F: fn_8005B294(handle, element, lbl_8047B100[5].boxMon()); break;
        case 0x45: fn_8005B294(handle, element, lbl_8047B100[6].boxMon()); break;
        case 0x4B: fn_8005B294(handle, element, lbl_8047B100[7].boxMon()); break;
        case 0x51: fn_8005B294(handle, element, lbl_8047B100[8].boxMon()); break;
        case 0x57: fn_8005B294(handle, element, lbl_8047B100[9].boxMon()); break;
        case 0x5D: fn_8005B294(handle, element, lbl_8047B100[10].boxMon()); break;
        case 0x63: fn_8005B294(handle, element, lbl_8047B100[11].boxMon()); break;
    }
    for (s32 i = 0; i < 6; i++) {
        if (id == i + 0xE) {
            fn_80253EB4(handle,
                        element,
                        1,
                        (u32)(lbl_8063ED18 > i ? fn_8005AC60(0x3EF, 0x0BCE0C00) : fn_8005AC60(0x3EF, 0x0BCD0C00)));
            break;
        }
        if (id == i + 0x14) {
            fn_80253EB4(handle,
                        element,
                        1,
                        (u32)(lbl_8063ED1C > i ? fn_8005AC60(0x3EF, 0x0BCE0C00) : fn_8005AC60(0x3EF, 0x0BCD0C00)));
            break;
        }
    }
    for (s32 i = 0; i < 12; i++) {
        if (id == i * 6 + 0x1F) {
            fn_80094A80(handle, element, i);
            break;
        }
        if (id == i + 0x64) {
            if (!lbl_8047AAF8[i]) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        }
    }
}

// TODO Name: element callback of the layout of the twelve Pokemon
void fn_8009BC1C(s16 handle, Unk802540F8 *element) {
    Unk8011C974 *obj = lbl_8063ED90;
    Unk80058EA0_1FC *mons = lbl_8047B100;
    Unk80058EA0_1FC *otherMons = &lbl_8047B100[6];
    u32 id;
    f32 corners[8];
    lbl_8063EDEC = 0;
    lbl_8063EDF0 = 0x20;
    lbl_8063EDF4 = 0x1E;
    lbl_8063EDF8 = 0x1D;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 0x21:
        case 0x27:
        case 0x2D:
        case 0x33:
        case 0x39:
        case 0x3F:
        case 0x45:
        case 0x4B:
        case 0x51:
        case 0x57:
        case 0x5D:
        case 0x63:
            element->_38[0] -= 2.0f;
            element->_38[3] -= 2.0f;
            element->_38[1] -= 5.0f;
            element->_38[2] -= 5.0f;
            element->_38[4] += 4.0f;
            element->_38[5] += 4.0f;
            break;
        case 0x1E:
        case 0x24:
        case 0x2A:
        case 0x30:
        case 0x36:
        case 0x3C:
        case 0x42:
        case 0x48:
        case 0x4E:
        case 0x54:
        case 0x5A:
        case 0x60:
            element->_38[0] -= 4.0f;
            element->_38[3] -= 4.0f;
            break;
        case 0x87:
            if (lbl_8063ED23 == 2 && lbl_8063ECE2 < 0x8D) {
                fn_8009116C(handle, element, 0x5239);
            }
            break;
        case 0x88:
            if (lbl_8063ED24 == 0) {
                if (lbl_8063ECE2 >= 0x89) {
                    fn_8009116C(handle, element, 0x5238);
                }
            } else if (lbl_8063ED24 == 2 && lbl_8063ECE2 < 0x8D) {
                fn_8009116C(handle, element, 0x5239);
            }
            break;
    }
    if (lbl_8063ED23 == 0) {
        for (s32 i = lbl_8063EDEC; i < lbl_8063EDEC + 12; i++) {
            if (id == i) {
                fn_80253EDC(handle, element, 6, corners);
                fn_80059A3C(i + 1, corners);
                break;
            }
        }
    }
    if (id == 0x1A) {
        fn_80090C54(handle, element, obj->_3bac[0][0]._000._004, 0x51, 0x2A8B);
    }
    for (s32 i = lbl_8063EDF0; i < lbl_8063EDF0 + 0x24; i += 6) {
        if (id == i) {
            fn_80090D1C(handle, element, mons[(i - lbl_8063EDF0) / 6].boxMon());
            break;
        }
    }
    for (s32 i = lbl_8063EDF4; i < lbl_8063EDF4 + 0x24; i += 6) {
        if (id == i) {
            fn_80090DB0(handle, element, mons[(i - lbl_8063EDF4) / 6].boxMon(), 0);
            break;
        }
    }
    for (s32 i = lbl_8063EDF8; i < lbl_8063EDF8 + 0x24; i += 6) {
        if (id == i) {
            fn_80090EF8(handle, element, mons[(i - lbl_8063EDF8) / 6].boxMon(), 0);
            break;
        }
    }
    if (id == 0x1B) {
        fn_80090C54(handle, element, obj->_3bac[1][0]._000._004, 0x51, 0x2A8B);
    }
    for (s32 i = lbl_8063EDF0 + 0x24; i < lbl_8063EDF0 + 0x48; i += 6) {
        if (id == i) {
            fn_80090D1C(handle, element, otherMons[(i - lbl_8063EDF0) / 6 - 6].boxMon());
            break;
        }
    }
    for (s32 i = lbl_8063EDF4 + 0x24; i < lbl_8063EDF4 + 0x48; i += 6) {
        if (id == i) {
            fn_80090DB0(handle, element, otherMons[(i - lbl_8063EDF4) / 6 - 6].boxMon(), 0);
            break;
        }
    }
    for (s32 i = lbl_8063EDF8 + 0x24; i < lbl_8063EDF8 + 0x48; i += 6) {
        if (id == i) {
            fn_80090EF8(handle, element, otherMons[(i - lbl_8063EDF8) / 6 - 6].boxMon(), 0);
            break;
        }
    }
}

// TODO Name: next or previous of the twelve Pokemon, for the status screen
BoxPokemon *fn_8009C0F0(BoxPokemon *, u32 *index, BOOL previous) {
    BoxPokemon *boxMon;
    u32 i = *index;
    do {
        if (previous) {
            if (i == 0) {
                i = 11;
            } else {
                i--;
            }
        } else {
            i++;
            if (i == 12) {
                i = 0;
            }
        }
        boxMon = lbl_8047B100[i].boxMon();
    } while (BoxPokemon_GetValue(boxMon, MON_DATA_SPECIES, NULL) == SPECIES_NONE);
    *index = i;
    return boxMon;
}
