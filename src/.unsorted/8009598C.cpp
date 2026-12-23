#include ".unsorted/8009598C.hpp"

#include ".unsorted/8000748C.hpp"
#include ".unsorted/8000ADC0.hpp"
#include ".unsorted/8005018C.hpp"
#include ".unsorted/80050324.hpp"
#include ".unsorted/800559D4.hpp"
#include ".unsorted/800598F8.hpp"
#include ".unsorted/8005A588.hpp"
#include ".unsorted/8007F8C4.hpp"
#include ".unsorted/8008A2D4.hpp"
#include ".unsorted/8008D8CC.hpp"
#include ".unsorted/8011C974.hpp"
#include ".unsorted/80131CF0.hpp"
#include ".unsorted/8015D390.hpp"
#include ".unsorted/80226364.hpp"
#include ".unsorted/80249D38.hpp"
#include ".unsorted/80250F18.hpp"
#include ".unsorted/80253FEC.hpp"
#include "decomp.h"
#include "ds/pokemon.hpp"
#include "gs/GSinput.hpp"
#include "gs/GSmath.hpp"
#include "gs/GSrender.hpp"

#include <cstring>

#include "common.hpp"

extern f32 lbl_8063D988;

/* 0x8063EE78 */ static u32 lbl_8063EE78; // what fn_80007578 replaced, to restore after the wheel

// Draws the next random number, from 0 to 1 excluded.
static inline f32 drawRandomFloat() {
    u32 *seed = GSmath::getRandSeed();
    *seed = *seed * 0x343FD + 0x269EC3;
    return (*seed >> 16) / 65536.0f;
}

// Draws two random numbers of 16 bits and returns them as one of 32 bits.
static inline u32 drawRandom32() {
    u32 *seed = GSmath::getRandSeed();
    u32 low = *seed * 0x343FD + 0x269EC3;
    *seed = low * 0x343FD + 0x269EC3;
    return (*seed & 0xFFFF0000) | (low >> 16);
}

// TODO Name: returns the type of a form of Arceus
s32 fn_8009598C(s32 form) {
    /* 0x803FBB68 */ static const u8 lbl_803FBB68[18] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17};
    if (form >= 0 && form <= 17) {
        return lbl_803FBB68[form];
    }
    return 0;
}

// TODO Name: returns one of ten textures of the current language
GStexture *fn_800959B4(s32 index) {
    /* 0x8040E2E0 */ static u32 lbl_8040E2E0[5][10] = {
        {0x2B240C00,
         0x2B250C00, 0x2B260C00,
         0x2B270C00, 0x2B280C00,
         0x2B290C00, 0x2B2A0C00,
         0x2B2B0C00, 0x2B2C0C00,
         0x2B2D0C00},
        {0x2B380C00,
         0x2B390C00, 0x2B3A0C00,
         0x2B3B0C00, 0x2B3C0C00,
         0x2B3D0C00, 0x2B3E0C00,
         0x2B3F0C00, 0x2B400C00,
         0x2B410C00},
        {0x2B4C0C00,
         0x2B4D0C00, 0x2B4E0C00,
         0x2B4F0C00, 0x2B500C00,
         0x2B510C00, 0x2B520C00,
         0x2B530C00, 0x2B540C00,
         0x2B550C00},
        {0x2B2E0C00,
         0x2B2F0C00, 0x2B300C00,
         0x2B310C00, 0x2B320C00,
         0x2B330C00, 0x2B340C00,
         0x2B350C00, 0x2B360C00,
         0x2B370C00},
        {0x2B420C00,
         0x2B430C00, 0x2B440C00,
         0x2B450C00, 0x2B460C00,
         0x2B470C00, 0x2B480C00,
         0x2B490C00, 0x2B4A0C00,
         0x2B4B0C00},
    };
    return fn_8005AC60(lbl_8040CFF8[fn_80058B10(false)], lbl_8040E2E0[fn_80058B10(false)][index]);
}

// Converts a number of frames at 60 Hz to the refresh rate of the screen: lbl_8063D988 is mRefreshRate / 60.0f.
static inline s32 scaleFrames(f32 count) {
    return 0.5f + count * lbl_8063D988;
}

// TODO Name: states 0x37 to 0x5C of scene 0x898, except 0x3A, 0x52 and 0x5A. States 0x37 to 0x45 turn a wheel on which
// the player throws a dart for a reward of fn_8008B3FC, 0x47 to 0x4D show a menu of two choices, and 0x4E to 0x5C turn
// a wheel of twelve Pokemon on which the two players throw darts to draw their teams. Returns FALSE for any other
// state.
BOOL fn_80095A24() {
    s32 i;
    BOOL handled = TRUE;
    switch (lbl_8063ECE2) {
        case 0x37: {
            lbl_8063ECFC = 0;
            fn_800563EC(11, FALSE);
            lbl_8063ED50 = 0.0f;
            lbl_8063ED54 = 0.0f;
            fn_800598F8(0, 0);
            fn_800579FC(1);
            lbl_8063ECE2 = 0x38;
            lbl_8063EE30 = -1;
            lbl_8063ED04 = scaleFrames(30.0f);
            lbl_8063EDDC = 0.0f;
            lbl_8063ED40 = 0;
            for (i = 0; i < MAX_PARTY_SIZE; i++) {
                if (fn_80056BD4(lbl_8063ED90->_3bac[0][0]._1fc[i].boxMon())) {
                    lbl_8063ED40++;
                }
            }
            Unk8015F690 *state = fn_8015F690();
            lbl_8063ED3C = lbl_8063ED38 = state->_4c;
            state->_4c = 0;
            GSinputManager::sInstance->enableAllChannels();
            fn_80253DF0(lbl_8047AA88[16], 8, 1);
            fn_80253DB0(lbl_8047AA88[16], 2, 0);
            fn_80253DF0(lbl_8047AA88[10], 8, 1);
            fn_80253DB0(lbl_8047AA88[10], 1, 0);
            fn_80253DF0(lbl_8047AA88[18], 8, 1);
            fn_80253DB0(lbl_8047AA88[18], 2, 0);
            fn_80253E10(lbl_8047AA88[16], 4, -30.0f);
            fn_80253E10(lbl_8047AA88[10], 4, -10.0f);
            fn_80253E10(lbl_8047AA88[18], 4, -30.0f);
            lbl_8063ECE4 = 3;
            fn_80253DF0(lbl_8047AA60[0], 8, 1);
            fn_80253DB0(lbl_8047AA60[0], 2, 0);
            fn_800562BC();
            break;
        }
        case 0x38:
            if (fn_80253DD0(lbl_8047AA88[16]) == 3) {
                if (lbl_8063ED3C == 0) {
                    lbl_8063ECE2 = 0x39;
                } else {
                    lbl_8063ECE2 = 0x3F;
                }
                lbl_8063ED04 = scaleFrames(30.0f);
                fn_800598F8(0, 0);
            }
            break;
        case 0x3F:
            if (fn_80059A6C(0x4000000, 0, 0, 1)) {
                lbl_8063ECE2 = 0x39;
            }
            break;
        case 0x39:
            lbl_8063ECE8 = fn_80059A6C(0, lbl_8063ED0C, 0, 1);
            lbl_8063ECEC = (u16)lbl_8063ECE8;
            if ((lbl_8063ECE8 & 0x80000000) && lbl_8063ECEC == 1) {
                fn_80253DB0(lbl_8047AA88[18], 4, 0);
                fn_80253DB0(lbl_8047AA88[18], 1, 0);
                lbl_8063ED0C = 1;
                lbl_8063ECE2 = 0x3B;
            }
            if (lbl_8063ECE8 == 1) {
                fn_80253DB0(lbl_8047AA88[18], 3, 0);
                lbl_8063ED0C = 1;
            }
            break;
        case 0x3B:
            if (fn_80253DD0(lbl_8047AA88[18]) == 3) {
                lbl_8063ED58 = 1;
                fn_8000B170(0x22C, 0, 1.0f);
                lbl_8063EE78 = fn_80007578(3);
                lbl_8063ECE2 = 0x3C;
            }
            break;
        case 0x3C: {
            BOOL isOnWheel = FALSE;
            Unk800513B8 pointers;
            f32 radius = 150.0f;
            GSvec2 position = pointers.fn_80051954(0);
            position.x -= 320.0f;
            position.y -= 270.0f;
            f32 distance = position.x * position.x + position.y * position.y;
            if (distance < radius * radius && distance > 400.0f) {
                lbl_8063EE28.x = position.x;
                lbl_8063EE28.y = position.y;
                isOnWheel = TRUE;
            }
            u32 isPressed = GSinput::getDevice(0)->mButtonsDown & WPAD_BUTTON_A;
            if (isOnWheel && isPressed) {
                fn_8000B46C(0x21F, 0);
                fn_8000B170(0x21F, 0, 1.0f);
                fn_80253E10(lbl_8047AA88[17], 3, position.x);
                fn_80253E10(lbl_8047AA88[17], 4, -position.y - 30.0f);
                fn_80253DF0(lbl_8047AA88[17], 8, 1);
                fn_80253DB0(lbl_8047AA88[17], 1, 0);
                fn_80253DF0(lbl_8047AA88[19], 8, 1);
                fn_80253DB0(lbl_8047AA88[19], 0, 0);
                lbl_8063ECE2 = 0x3D;
            }
            break;
        }
        case 0x3D:
            if (fn_80253DD0(lbl_8047AA88[17]) == 3) {
                lbl_8063ECE2 = 0x3E;
                lbl_8063ED58 = 0;
                fn_8000B46C(0x22C, 0);
                fn_8000B170(0x22D, 0, 1.0f);
                fn_80007578(lbl_8063EE78);
                lbl_8063ED34 = 5;
                fn_80253DF0(lbl_8047AA60[1], 8, 1);
                fn_80253DB0(lbl_8047AA60[1], 0, 0);
                fn_8008B3FC(fn_80099C48());
                if (lbl_8063ECFC != 0) {
                    fn_8000B170(0x260, 0, 1.0f);
                }
            }
            break;
        case 0x3E:
            if (fn_80059A6C(0x4000000, 0, 0, 1)) {
                lbl_8063ECE2 = 0x41;
                fn_80253DB0(lbl_8047AA60[1], 2, 0);
            }
            break;
        case 0x41:
            if (lbl_8063ED3C == 0) {
                lbl_8063ECE2 = 0x42;
            } else if (fn_80253DD0(lbl_8047AA60[1]) == 3) {
                fn_80253DF0(lbl_8047AA60[1], 8, 0);
                lbl_8063ECE2 = 0x40;
                Unk8015F690 *state = fn_8015F690();
                state->_4c = lbl_8063ED3C;
                if (lbl_8063ED3C == 2) {
                    GSinputManager::sInstance->disableAllChannels();
                }
                fn_80253DB0(lbl_8047AA60[1], 2, 0);
            }
            break;
        case 0x40:
            if (fn_80059A6C(0x4000000, 0, 0, 1)) {
                lbl_8063ECE2 = 0x42;
            }
            break;
        case 0x42:
            if (lbl_8063ED90->_0008 == 1 && fn_8008B6D4() <= 1) {
                fn_8025009C(0x5245, 40, 240, 560, 78, -1, 0, 1);
                lbl_8063ED34 = 0;
                lbl_8063ECE2 = 0x43;
            } else {
                lbl_8063ECE2 = 0x45;
            }
            break;
        case 0x43:
            if (!fn_802502E4(0x5245)) {
                fn_80056274();
                lbl_8063ECE2 = 0x44;
            }
            break;
        case 0x44:
            if (--lbl_8063ED04 == 0) {
                fn_80080D90();
                fn_800578BC();
                fn_801332E8(2);
                lbl_8063F640->fn_802267A8(0x834);
            }
            break;
        case 0x45:
            fn_80056274();
            if (--lbl_8063ED04 == 0) {
                lbl_8063ECE2 = 0x46;
                lbl_8063ED04 = scaleFrames(30.0f);
            }
            break;
        case 0x46:
            if (fn_80253DD0(lbl_8047AA88[16]) == 3) {
                lbl_8063ED04 = scaleFrames(30.0f);
                fn_80253DF0(lbl_8047AA88[16], 8, 0);
                fn_80253DF0(lbl_8047AA88[17], 8, 0);
                fn_80253DF0(lbl_8047AA88[10], 8, 0);
                fn_80253DF0(lbl_8047AA88[18], 8, 0);
                fn_80253DF0(lbl_8047AA88[19], 8, 0);
                fn_80253DF0(lbl_8047AA60[0], 8, 0);
                fn_80253DF0(lbl_8047AA60[1], 8, 0);
                fn_80056458(TRUE);
                lbl_8063ECE2 = 0x71;
            }
            break;
        case 0x47:
            fn_800563EC(11, FALSE);
            lbl_8063ED33 = 0;
            lbl_8063ECF4 = scaleFrames(60.0f);
            lbl_8063ECF8 = scaleFrames(60.0f);
            fn_800598F8(0, 0);
            fn_800579FC(1);
            lbl_8063ECE4 = 5;
            fn_80253DF0(lbl_8047AA60[0], 8, 1);
            fn_80253DB0(lbl_8047AA60[0], 2, 0);
            fn_80253DF0(lbl_8063ECE0, 8, 1);
            fn_80253DB0(lbl_8063ECE0, 2, 0);
            lbl_8063ECE2 = 0x48;
            lbl_8063ED04 = scaleFrames(30.0f);
            fn_800562BC();
            break;
        case 0x48:
            if (fn_80253DD0(lbl_8063ECE0) == 3) {
                fn_800598F8(0, 0);
                lbl_8063ECE2 = 0x49;
                lbl_8063ED04 = scaleFrames(30.0f);
                fn_800599C8(1, 0, 0, 2, 0, 0);
                fn_800599C8(2, 0, 1, 0, 0, 0);
            }
            break;
        case 0x49:
            lbl_8063ECE8 = fn_80059A6C(0, 1, 0, 1);
            if (lbl_8063ECE8 & 0x80000000) {
                lbl_8063EDE4 = (lbl_8063ECE8 & 0xF) + 4;
                fn_80253DB0(lbl_8063ECE0, (u16)lbl_8063EDE4, 0);
                if (lbl_8063EDE4 == 5) {
                    lbl_8063ED33 = 0;
                    lbl_8063ECE2 = 0x4C;
                } else if (lbl_8063EDE4 == 6) {
                    lbl_8063ED33 = 1;
                    lbl_8063ECE2 = 0x4A;
                }
            } else if (lbl_8063ECE8 != 0) {
                lbl_8063EDE8 = lbl_8063ECE8 + 2;
                fn_80253DB0(lbl_8063ECE0, (u16)lbl_8063EDE8, 0);
                lbl_8063ED0C = lbl_8063ECE8;
            }
            break;
        case 0x4A:
            switch (lbl_8063ED33) {
                case 1:
                    lbl_8063ECF4 = scaleFrames(60.0f);
                    fn_80253DB0(lbl_8063ECE0, 9, 0);
                    fn_8025009C(0x5225, 280, 128, 0, 0, -1, 6, 1);
                    lbl_8063ED33 = 2;
                    break;
                case 2:
                    if (lbl_8063ECF4 != 0) {
                        lbl_8063ECF4--;
                    }
                    if (lbl_8063ECF4 != 0) {
                        break;
                    }
                    if ((fn_80059A6C(0x40000000, 0, 0, 1) & 0x800) && lbl_8047AAB0[2] == 0) {
                        lbl_8063ECF4 = scaleFrames(60.0f);
                        fn_80253DB0(lbl_8063ECE0, 10, 0);
                        lbl_8047AAB0[2] = 1;
                    }
                    lbl_8063EDE1 = fn_802502E4(0x5225);
                    if (lbl_8063EDE1 == 0) {
                        fn_80253DB0(lbl_8063ECE0, 11, 0);
                        fn_8025009C(0x5226, 280, 128, 0, 0, -1, 6, 1);
                        lbl_8063ED33 = 3;
                    }
                    break;
                case 3:
                    if (lbl_8063ECF4 != 0) {
                        lbl_8063ECF4--;
                    }
                    if (lbl_8063ECF4 != 0) {
                        break;
                    }
                    if ((fn_80059A6C(0x40000000, 0, 0, 1) & 0x800) && lbl_8047AAB0[3] == 0) {
                        lbl_8063ECF4 = scaleFrames(60.0f);
                        fn_80253DB0(lbl_8063ECE0, 12, 0);
                        lbl_8047AAB0[3] = 1;
                    }
                    lbl_8063EDE1 = fn_802502E4(0x5226);
                    if (lbl_8063EDE1 == 0) {
                        fn_80253DB0(lbl_8063ECE0, 13, 0);
                        fn_8025009C(0x5227, 280, 128, 0, 0, -1, 6, 1);
                        lbl_8063ED33 = 4;
                    }
                    break;
                case 4:
                    if (lbl_8063ECF4 != 0) {
                        lbl_8063ECF4--;
                    }
                    if (lbl_8063ECF4 != 0) {
                        break;
                    }
                    if ((fn_80059A6C(0x40000000, 0, 0, 1) & 0x800) && lbl_8047AAB0[4] == 0) {
                        lbl_8063ECF4 = scaleFrames(60.0f);
                        fn_80253DB0(lbl_8063ECE0, 14, 0);
                        lbl_8047AAB0[4] = 1;
                    }
                    lbl_8063EDE1 = fn_802502E4(0x5227);
                    if (lbl_8063EDE1 == 0) {
                        fn_80253DB0(lbl_8063ECE0, 15, 0);
                        fn_8025009C(0x5228, 280, 128, 0, 0, -1, 6, 1);
                        lbl_8063ED33 = 5;
                    }
                    break;
                case 5:
                    if (lbl_8063ECF4 != 0) {
                        lbl_8063ECF4--;
                    }
                    if (lbl_8063ECF4 != 0) {
                        break;
                    }
                    if ((fn_80059A6C(0x40000000, 0, 0, 1) & 0x800) && lbl_8047AAB0[5] == 0) {
                        lbl_8063ECF4 = scaleFrames(60.0f);
                        fn_80253DB0(lbl_8063ECE0, 16, 0);
                        lbl_8047AAB0[5] = 1;
                    }
                    lbl_8063EDE1 = fn_802502E4(0x5228);
                    if (lbl_8063EDE1 == 0) {
                        fn_80253DB0(lbl_8063ECE0, 17, 0);
                        fn_8025009C(0x5229, 280, 128, 0, 0, -1, 6, 1);
                        lbl_8063ED33 = 6;
                    }
                    break;
                case 6:
                    if (lbl_8063ECF4 != 0) {
                        lbl_8063ECF4--;
                    }
                    if (lbl_8063ECF4 != 0) {
                        break;
                    }
                    lbl_8063EDE1 = fn_802502E4(0x5229);
                    if (lbl_8063EDE1 == 0) {
                        lbl_8063ED33 = 7;
                        lbl_8063ECE2 = 0x4B;
                        lbl_8063ECF4 = scaleFrames(60.0f);
                        memset(lbl_8047AAB0, 0, sizeof(lbl_8047AAB0));
                    }
                    break;
            }
            break;
        case 0x4B:
            if (fn_80253DD0(lbl_8063ECE0) == 3) {
                lbl_8063ECE2 = 0x49;
                fn_80253DB0(lbl_8063ECE0, 8, 0);
                fn_80253DB0(lbl_8063ECE0, 4, 0);
            }
            break;
        case 0x4C:
            fn_80056274();
            if (--lbl_8063ED04 == 0) {
                fn_80253DB0(lbl_8063ECE0, 1, 0);
                fn_80253DB0(lbl_8047AA60[0], 1, 0);
                fn_80057FB4(1);
                lbl_8063ECE2 = 0x4D;
                lbl_8063ED04 = scaleFrames(30.0f);
            }
            break;
        case 0x4D:
            if (fn_80253DD0(lbl_8063ECE0) == 3) {
                lbl_8063ED04 = scaleFrames(30.0f);
                fn_80253DF0(lbl_8063ECE0, 8, 0);
                lbl_8063ECE2 = 0x4E;
            }
            break;
        case 0x4E: {
            lbl_8063ED40 = 0;
            lbl_8063ED44 = 0;
            fn_8008AA2C();
            lbl_8063ED5C = 1;
            lbl_8063ED50 = 0.0f;
            lbl_8063ED18 = 0;
            lbl_8063ED1C = 0;
            lbl_8063ED08 = 30;
            switch (lbl_8063ED90->_009a) {
                case 1: {
                    s32 highest = 30;
                    for (s32 i = 0; i < MAX_PARTY_SIZE; i++) {
                        s32 level =
                            BoxPokemon_GetValue(lbl_8063ED90->_1ffc[0][0]._1fc[i].boxMon(), MON_DATA_LEVEL, NULL);
                        if (level > highest) {
                            highest = level;
                        }
                    }
                    fn_8011E0AC(highest);
                    break;
                }
                case 2: fn_8011E0AC(50); break;
                case 4: fn_8011E158(5); break;
            }
            for (i = 0; i < MAX_PARTY_SIZE; i++) {
                Unk80058EA0_1FC *copy = &lbl_8063ED90->_044c[0][0]._1fc[i];
                *copy = lbl_8063ED90->_1ffc[0][0]._1fc[i];
                lbl_8063ED90->_3bac[0][0]._1fc[i] = *copy;
            }
            for (i = 0; i < MAX_PARTY_SIZE; i++) {
                Unk80058EA0_1FC *copy = &lbl_8063ED90->_044c[1][0]._1fc[i];
                *copy = lbl_8063ED90->_1ffc[1][0]._1fc[i];
                lbl_8063ED90->_3bac[1][0]._1fc[i] = *copy;
            }
            lbl_8063ED94 = 0;
            lbl_8063ED14 = 4;
            if (lbl_8063ED90->_0008 == 2) {
                lbl_8063ED14 = 3;
            }
            Unk8015F690 *state = fn_8015F690();
            lbl_8063ED3C = lbl_8063ED38 = state->_4c;
            state->_4c = 0;
            GSinputManager::sInstance->enableAllChannels();
            fn_800598F8(0, 0);
            fn_800579FC(1);
            lbl_8063ECE2 = 0x4F;
            lbl_8063ED04 = scaleFrames(30.0f);
            fn_80253DF0(lbl_8047AA88[3], 8, 1);
            fn_80253DB0(lbl_8047AA88[3], 2, 0);
            fn_80253DF0(lbl_8047AA88[5], 8, 1);
            fn_80253DB0(lbl_8047AA88[5], 1, 0);
            fn_80253DF0(lbl_8047AA88[18], 8, 1);
            fn_80253DB0(lbl_8047AA88[18], 2, 0);
            fn_80253DB0(lbl_8047AA60[0], 2, 0);
            fn_80253E10(lbl_8047AA88[3], 4, -30.0f);
            fn_80253E10(lbl_8047AA88[5], 4, -10.0f);
            fn_80253E10(lbl_8047AA88[18], 4, -30.0f);
            for (i = 0; i < 12; i++) {
                for (s32 j = 0; j < 2; j++) {
                    lbl_8047B0A0[i][j].r = 0x80;
                    lbl_8047B0A0[i][j].g = 0x80;
                    lbl_8047B0A0[i][j].b = 0x80;
                    lbl_8047B0A0[i][j].a = 0xFF;
                }
            }
            // One color for each type.
            /* 0x8047BD98 */ static GScolor<u8> typeColors[18] = {
                GScolor<u8>(0xAA, 0xAA, 0x79, 0xFF),
                GScolor<u8>(0x92, 0x30, 0x28, 0xFF),
                GScolor<u8>(0xAA, 0x92, 0xF3, 0xFF),
                GScolor<u8>(0xA2, 0x41, 0xA2, 0xFF),
                GScolor<u8>(0xE3, 0xC3, 0x69, 0xFF),
                GScolor<u8>(0xBA, 0xA2, 0x38, 0xFF),
                GScolor<u8>(0xAA, 0xBA, 0x20, 0xFF),
                GScolor<u8>(0x71, 0x59, 0x9A, 0xFF),
                GScolor<u8>(0xBA, 0xBA, 0xD3, 0xFF),
                GScolor<u8>(0x80, 0x80, 0x80, 0xFF),
                GScolor<u8>(0xF3, 0x51, 0x30, 0xFF),
                GScolor<u8>(0x69, 0x92, 0xF3, 0xFF),
                GScolor<u8>(0x79, 0xCB, 0x51, 0xFF),
                GScolor<u8>(0xFB, 0xD3, 0x30, 0xFF),
                GScolor<u8>(0xFB, 0x59, 0x8A, 0xFF),
                GScolor<u8>(0x9A, 0xDB, 0xDB, 0xFF),
                GScolor<u8>(0x71, 0x38, 0xFB, 0xFF),
                GScolor<u8>(0x71, 0x59, 0x49, 0xFF),
            };
            for (i = 0; i < MAX_PARTY_SIZE; i++) {
                BoxPokemon *boxMon = lbl_8063ED90->_3bac[0][0]._1fc[i].boxMon();
                if (fn_80056BD4(boxMon)) {
                    s32 type1 = BoxPokemon_GetValue(boxMon, MON_DATA_TYPE_1, NULL);
                    s32 type2 = BoxPokemon_GetValue(boxMon, MON_DATA_TYPE_2, NULL);
                    if (BoxPokemon_GetValue(boxMon, MON_DATA_SPECIES, NULL) == 493) {
                        type1 = type2 = fn_8009598C(BoxPokemon_GetValue(boxMon, MON_DATA_FORM, NULL));
                    }
                    if (type1 >= 0 && type1 <= 17) {
                        lbl_8047B0A0[i << 1][0] = typeColors[type1];
                        lbl_8047B0A0[i << 1][1] = typeColors[type2];
                    }
                    lbl_8063ED40++;
                }
            }
            for (i = 0; i < MAX_PARTY_SIZE; i++) {
                BoxPokemon *boxMon = lbl_8063ED90->_3bac[1][0]._1fc[i].boxMon();
                if (fn_80056BD4(boxMon)) {
                    s32 type1 = BoxPokemon_GetValue(boxMon, MON_DATA_TYPE_1, NULL);
                    s32 type2 = BoxPokemon_GetValue(boxMon, MON_DATA_TYPE_2, NULL);
                    if (BoxPokemon_GetValue(boxMon, MON_DATA_SPECIES, NULL) == 493) {
                        type1 = type2 = fn_8009598C(BoxPokemon_GetValue(boxMon, MON_DATA_FORM, NULL));
                    }
                    if (type1 >= 0 && type1 <= 17) {
                        lbl_8047B0A0[(i << 1) + 1][0] = typeColors[type1];
                        lbl_8047B0A0[(i << 1) + 1][1] = typeColors[type2];
                    }
                    lbl_8063ED44++;
                }
            }
            fn_800562BC();
            break;
        }
        case 0x4F:
            if (fn_80253DD0(lbl_8047AA88[3]) == 3) {
                fn_800598F8(0, 0);
                lbl_8063ECE2 = 0x59;
                lbl_8063ED04 = scaleFrames(30.0f);
            }
            break;
        case 0x50:
            lbl_8063ED34 = 6;
            fn_80253DF0(lbl_8047AA60[1], 8, 1);
            fn_80253DB0(lbl_8047AA60[1], 0, 0);
            lbl_8063ECE2 = 0x51;
            break;
        case 0x51:
            if (fn_80253DD0(lbl_8047AA60[1]) == 3 && --lbl_8063ED08 == 0) {
                lbl_8063ED08 = 30;
                fn_80253DB0(lbl_8047AA60[1], 2, 0);
                lbl_8063ECE2 = 0x54;
            }
            break;
        case 0x59:
            lbl_8063ECE8 = fn_80059A6C(0, 1, 0, 1);
            lbl_8063ECEC = (u16)lbl_8063ECE8;
            if ((lbl_8063ECE8 & 0x80000000) && lbl_8063ECEC == 1) {
                fn_80253DB0(lbl_8047AA88[18], 4, 0);
                fn_80253DB0(lbl_8047AA88[18], 1, 0);
                lbl_8063ED0C = 1;
                lbl_8063ECE2 = 0x53;
            }
            if (lbl_8063ECE8 == 1) {
                fn_80253DB0(lbl_8047AA88[18], 3, 0);
                lbl_8063ED0C = 1;
            }
            break;
        case 0x53:
            if (fn_80253DD0(lbl_8047AA88[18]) == 3) {
                lbl_8063ED58 = 1;
                fn_8000B170(0x22C, 0, 1.0f);
                lbl_8063EE78 = fn_80007578(3);
                lbl_8063ECE2 = 0x50;
            }
            break;
        case 0x54: {
            if (lbl_8063ED04 > 0) {
                lbl_8063ED04--;
                break;
            }
            u32 isThrown; // not set when lbl_8063ED5C is neither 1 nor 2
            GSvec2 position;
            if (lbl_8063ED5C == 1) {
                isThrown = GSinput::getDevice(0)->mButtonsDown & WPAD_BUTTON_A;
                Unk800513B8 pointers;
                f32 radius = 150.0f;
                position = pointers.fn_80051954(0);
                position.x -= 320.0f;
                position.y -= 270.0f;
                f32 distance = position.x * position.x + position.y * position.y;
                if (distance < radius * radius && distance > 400.0f) {
                    lbl_8063EE28.x = position.x;
                    lbl_8063EE28.y = position.y;
                } else {
                    isThrown = FALSE;
                }
            } else if (lbl_8063ED5C == 2) {
                f32 angle = 6.2831855f * drawRandomFloat();
                f32 distance = 30.0f + 80.0f * drawRandomFloat();
                position.x = distance * cosf(angle);
                position.y = distance * sinf(angle);
                lbl_8063EE28.x = position.x;
                lbl_8063EE28.y = position.y;
                isThrown = TRUE;
            }
            if (isThrown) {
                if (lbl_8063ED5C == 1) {
                    fn_8000B46C(0x21F, 0);
                    fn_8000B170(0x21F, 0, 1.0f);
                }
                fn_80253E10(lbl_8047AA88[17], 3, 2.0f + position.x);
                fn_80253E10(lbl_8047AA88[17], 4, -position.y - 30.0f);
                fn_80253DF0(lbl_8047AA88[17], 8, 1);
                fn_80253DB0(lbl_8047AA88[17], 1, 0);
                lbl_8063ECE2 = 0x55;
            }
            break;
        }
        case 0x55:
            if (fn_80253DD0(lbl_8047AA88[17]) == 3) {
                fn_80253DF0(lbl_8047AA88[17], 8, 0);
                lbl_8063ECE2 = 0x50;
                fn_80099C58();
                if (lbl_8063ED5C == 1) {
                    lbl_8063ED5C = 2;
                    lbl_8063ED18++;
                    lbl_8063ED04 = scaleFrames(20.0f);
                } else if (lbl_8063ED5C == 2) {
                    lbl_8063ED5C = 1;
                    lbl_8063ED1C++;
                }
                if (lbl_8063ED1C == lbl_8063ED14) {
                    fn_8000B170(0x22D, 0, 1.0f);
                    lbl_8063ECE2 = 0x56;
                } else {
                    fn_8000B170(0x230, 0, 1.0f);
                }
            }
            break;
        case 0x56:
            fn_8000B46C(0x22C, 0);
            fn_80007578(lbl_8063EE78);
            if (fn_80253DD0(lbl_8047AA88[17]) == 3) {
                lbl_8063ED58 = 0;
                lbl_8063ED04 = scaleFrames(30.0f);
                Unk8015F690 *state = fn_8015F690();
                state->_4c = lbl_8063ED3C;
                if (lbl_8063ED3C == 2) {
                    GSinputManager::sInstance->disableAllChannels();
                }
                if (lbl_8063ED3C == 0) {
                    lbl_8063ED34 = 7;
                    fn_80253DB0(lbl_8047AA60[1], 0, 0);
                    lbl_8063ECE2 = 0x58;
                } else {
                    lbl_8063ECE2 = 0x57;
                }
            }
            break;
        case 0x57:
            if (fn_80059A6C(0x4000000, 0, 0, 1)) {
                lbl_8063ED34 = 7;
                fn_80253DB0(lbl_8047AA60[1], 0, 0);
                lbl_8063ECE2 = 0x58;
            }
            break;
        case 0x58:
            if (fn_80253DD0(lbl_8047AA60[1]) == 3 && --lbl_8063ED08 == 0) {
                lbl_8063ED08 = 30;
                lbl_8063ECE2 = 0x5B;
            }
            break;
        case 0x5B:
            if (--lbl_8063ED04 != 0) {
                break;
            }
            lbl_8063ECE2 = 0x5C;
            fn_80253DB0(lbl_8047AA88[3], 1, 0);
            fn_80253DB0(lbl_8047AA88[5], 0, 0);
            fn_80253DB0(lbl_8047AA60[0], 1, 0);
            fn_80253DB0(lbl_8047AA60[1], 2, 0);
            fn_8005018C(2, 2.0f);
            fn_8000B170(0x233, 0, 1.0f);
            lbl_8063ED04 = scaleFrames(120.0f);
            for (i = 0; i < (s32)lbl_8063ED48; i++) {
                lbl_8063ED90->_044c[0][0]._1fc[i] = lbl_8047ABB8[i];
                lbl_8063ED90->_1ffc[0][0]._1fc[i] = lbl_8047ABB8[i];
            }
            for (i = 0; i < (s32)lbl_8063ED4C; i++) {
                lbl_8063ED90->_044c[1][0]._1fc[i] = lbl_8047ADE8[i];
                lbl_8063ED90->_1ffc[1][0]._1fc[i] = lbl_8047ADE8[i];
            }
            for (i = lbl_8063ED48; i < MAX_PARTY_SIZE; i++) {
                memset(&lbl_8063ED90->_044c[0][0]._1fc[i]._00, 0, sizeof(Unk80058EA0_1FC_00));
                memset(&lbl_8063ED90->_1ffc[0][0]._1fc[i]._00, 0, sizeof(Unk80058EA0_1FC_00));
            }
            for (i = lbl_8063ED4C; i < MAX_PARTY_SIZE; i++) {
                lbl_8063ED90->_044c[1][0]._1fc[i]._8a_7 = 0;
                memset(&lbl_8063ED90->_044c[1][0]._1fc[i]._00, 0, sizeof(Unk80058EA0_1FC_00));
                lbl_8063ED90->_1ffc[1][0]._1fc[i]._8a_7 = 0;
                memset(&lbl_8063ED90->_1ffc[1][0]._1fc[i]._00, 0, sizeof(Unk80058EA0_1FC_00));
            }
            switch (lbl_8063ED90->_009a) {
                case 1: {
                    s32 highest = 30;
                    for (u32 i = 0; i < lbl_8063ED48; i++) {
                        s32 level =
                            BoxPokemon_GetValue(lbl_8063ED90->_1ffc[0][0]._1fc[i].boxMon(), MON_DATA_LEVEL, NULL);
                        if (level > highest) {
                            highest = level;
                        }
                    }
                    fn_8011E158(highest);
                    break;
                }
                case 2: fn_8011E0AC(50); break;
                case 4: fn_8011E158(5); break;
            }
            for (u32 i = 0; i < lbl_8063ED48; i++) {
                lbl_8063ED90->_044c[0][0]._1fc[i] = lbl_8063ED90->_1ffc[0][0]._1fc[i];
            }
            for (i = 0; i < MAX_PARTY_SIZE; i++) {
                lbl_8063ED90->_044c[1][0]._1fc[i] = lbl_8063ED90->_1ffc[1][0]._1fc[i];
            }
            break;
        case 0x5C:
            if (--lbl_8063ED04 == 0) {
                lbl_8063ED04 = scaleFrames(30.0f);
                fn_80253DF0(lbl_8047AA88[3], 8, 0);
                fn_80253DF0(lbl_8047AA88[5], 8, 0);
                fn_80253DF0(lbl_8047AA88[18], 8, 0);
                fn_80253DF0(lbl_8047AA60[0], 8, 0);
                fn_80253DF0(lbl_8047AA88[17], 8, 0);
                fn_80253DF0(lbl_8047AA60[1], 8, 0);
                fn_80056458(TRUE);
                fn_80089F50(lbl_8063ED90->_0010);
            }
            break;
        default: handled = FALSE; break;
    }
    return handled;
}

// TODO Name: text callback of lbl_8047AA88[10], the layout of the six Pokemon of _575c, with ten textures of the
// current language
void fn_80097E74(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 0x2D: fn_80253EB4(handle, element, 2, 0x2ADD); break;
        case 0x39: fn_80253EB4(handle, element, 2, 0x2AE3); break;
        case 0x3A: fn_80253EB4(handle, element, 2, 0x2AE2); break;
        case 0x3B: fn_80253EB4(handle, element, 2, 0x2AE1); break;
        case 0x3C: fn_80253EB4(handle, element, 2, 0x2AE0); break;
        case 0x3D: fn_80253EB4(handle, element, 2, 0x2ADF); break;
        case 0x3E: fn_80253EB4(handle, element, 2, 0x2ADE); break;
        case 0x20: fn_8005B3BC(handle, element, lbl_8063ED90->_575c[0][0]._004[0].mon()); break;
        case 0x21: fn_8005B3BC(handle, element, lbl_8063ED90->_575c[0][0]._004[1].mon()); break;
        case 0x22: fn_8005B3BC(handle, element, lbl_8063ED90->_575c[0][0]._004[2].mon()); break;
        case 0x23: fn_8005B3BC(handle, element, lbl_8063ED90->_575c[0][0]._004[3].mon()); break;
        case 0x24: fn_8005B3BC(handle, element, lbl_8063ED90->_575c[0][0]._004[4].mon()); break;
        case 0x25: fn_8005B3BC(handle, element, lbl_8063ED90->_575c[0][0]._004[5].mon()); break;
        case 0x2E: fn_80253EB4(handle, element, 1, (u32)fn_800959B4(0)); break;
        case 0x2F: fn_80253EB4(handle, element, 1, (u32)fn_800959B4(1)); break;
        case 0x30: fn_80253EB4(handle, element, 1, (u32)fn_800959B4(2)); break;
        case 0x31: fn_80253EB4(handle, element, 1, (u32)fn_800959B4(3)); break;
        case 0x32: fn_80253EB4(handle, element, 1, (u32)fn_800959B4(4)); break;
        case 0x33: fn_80253EB4(handle, element, 1, (u32)fn_800959B4(5)); break;
        case 0x34: fn_80253EB4(handle, element, 1, (u32)fn_800959B4(6)); break;
        case 0x35: fn_80253EB4(handle, element, 1, (u32)fn_800959B4(7)); break;
        case 0x36: fn_80253EB4(handle, element, 1, (u32)fn_800959B4(8)); break;
        case 0x37: fn_80253EB4(handle, element, 1, (u32)fn_800959B4(9)); break;
        case 0x26: fn_800574DC(handle, element, Pokemon_GetBoxPokemon(lbl_8063ED90->_575c[0][0]._004[0].mon())); break;
        case 0x27: fn_800574DC(handle, element, Pokemon_GetBoxPokemon(lbl_8063ED90->_575c[0][0]._004[1].mon())); break;
        case 0x28: fn_800574DC(handle, element, Pokemon_GetBoxPokemon(lbl_8063ED90->_575c[0][0]._004[2].mon())); break;
        case 0x29: fn_800574DC(handle, element, Pokemon_GetBoxPokemon(lbl_8063ED90->_575c[0][0]._004[3].mon())); break;
        case 0x2A: fn_800574DC(handle, element, Pokemon_GetBoxPokemon(lbl_8063ED90->_575c[0][0]._004[4].mon())); break;
        case 0x2B: fn_800574DC(handle, element, Pokemon_GetBoxPokemon(lbl_8063ED90->_575c[0][0]._004[5].mon())); break;
        case 0x14:
            if (!fn_80056C4C(lbl_8063ED90->_575c[0][0]._004[0].mon())) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0x15:
            if (!fn_80056C4C(lbl_8063ED90->_575c[0][0]._004[1].mon())) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0x16:
            if (!fn_80056C4C(lbl_8063ED90->_575c[0][0]._004[2].mon())) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0x17:
            if (!fn_80056C4C(lbl_8063ED90->_575c[0][0]._004[3].mon())) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0x18:
            if (!fn_80056C4C(lbl_8063ED90->_575c[0][0]._004[4].mon())) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0x19:
            if (!fn_80056C4C(lbl_8063ED90->_575c[0][0]._004[5].mon())) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
    }
}

// TODO Name: text callback of lbl_8047AA88[16], the layout of the wheel of rewards: turns it, and darkens the colors
// of its parts
// TODO Does not match yet: the test of 0x82 of GSrender is done twice instead of once. It matches when
// GSvideo::_unkCondition1 is const.
void fn_80098318(s16 handle, Unk8025402C *element) {
    u32 id;
    BOOL isPart = FALSE;
    fn_80253E8C(handle, element, 3, &id);
    if (lbl_8063ED58 != 0) {
        lbl_8063ED54 = lbl_8063ED50;
        if (!GSrender::sInstance->getHomeMenuActive() && !GSrender::sInstance->_unkCondition1()) {
            lbl_8063ED50 -= 0.0004f;
        }
        fn_80253E10(lbl_8047AA88[16], 7, lbl_8063ED50);
        if (lbl_8063ED50 < -6.2831855f) {
            lbl_8063ED50 = 0.0f;
        }
    } else {
        fn_80253E10(lbl_8047AA88[16], 7, lbl_8063ED50);
    }
    switch (id) {
        case 0x79:
        case 0x7B:
        case 0x7C:
        case 0x7E:
        case 0x80:
        case 0x83:
        case 0x85:
        case 0x87:
        case 0x89:
        case 0x8B:
        case 0x8C:
        case 0x8E: fn_80253EB4(handle, element, 1, 0); break;
        case 0x0:
        case 0x1:
        case 0x18:
        case 0x19:
            isPart = TRUE;
            element->_2 = 0xFF;
            element->_3 = 0xFF;
            element->_4 = 0xFF;
            element->_5 = 0xFF;
            break;
        case 0x2:
        case 0x3:
        case 0x4:
        case 0x1A:
        case 0x1B:
        case 0x1C:
            isPart = TRUE;
            element->_2 = 0x66;
            element->_3 = 0xCC;
            element->_4 = 0x00;
            element->_5 = 0xFF;
            break;
        case 0x5:
        case 0x6:
        case 0x1D:
        case 0x1E:
            isPart = TRUE;
            element->_2 = 0xFF;
            element->_3 = 0xB2;
            element->_4 = 0xC6;
            element->_5 = 0xFF;
            break;
        case 0x7:
        case 0x8:
        case 0x1F:
        case 0x20:
            isPart = TRUE;
            element->_2 = 0xBF;
            element->_3 = 0xAF;
            element->_4 = 0x00;
            element->_5 = 0xFF;
            break;
        case 0x9:
        case 0x21:
            isPart = TRUE;
            element->_2 = 0xAA;
            element->_3 = 0x61;
            element->_4 = 0xF2;
            element->_5 = 0xFF;
            break;
        case 0xA:
        case 0xB:
        case 0x22:
        case 0x23:
            isPart = TRUE;
            element->_2 = 0x00;
            element->_3 = 0xA6;
            element->_4 = 0x8A;
            element->_5 = 0xFF;
            break;
        case 0xC:
        case 0xD:
        case 0x24:
        case 0x25:
            isPart = TRUE;
            element->_2 = 0x6C;
            element->_3 = 0x75;
            element->_4 = 0xD9;
            element->_5 = 0xFF;
            break;
        case 0xE:
        case 0xF:
        case 0x26:
        case 0x27:
            isPart = TRUE;
            element->_2 = 0xFF;
            element->_3 = 0xFF;
            element->_4 = 0xFF;
            element->_5 = 0xFF;
            break;
        case 0x10:
        case 0x11:
        case 0x28:
        case 0x29:
            isPart = TRUE;
            element->_2 = 0xE0;
            element->_3 = 0xF2;
            element->_4 = 0x18;
            element->_5 = 0xFF;
            break;
        case 0x12:
        case 0x13:
        case 0x14:
        case 0x2A:
        case 0x2B:
        case 0x2C:
            isPart = TRUE;
            element->_2 = 0x45;
            element->_3 = 0xB3;
            element->_4 = 0xE5;
            element->_5 = 0xFF;
            break;
        case 0x15:
        case 0x16:
        case 0x2D:
        case 0x2E:
            isPart = TRUE;
            element->_2 = 0xE5;
            element->_3 = 0x67;
            element->_4 = 0x5C;
            element->_5 = 0xFF;
            break;
        case 0x17:
        case 0x2F:
            isPart = TRUE;
            element->_2 = 0xD9;
            element->_3 = 0x57;
            element->_4 = 0xC3;
            element->_5 = 0xFF;
            break;
    }
    if (isPart) {
        element->_2 = 0.8f * element->_2;
        element->_3 = 0.8f * element->_3;
        element->_4 = 0.8f * element->_4;
    }
}

// TODO Name: text callback of lbl_8047AA88[18], the layout of fn_80098FD8: message of element 2
void fn_8009868C(s16 handle, Unk8025402C *element) {
    u32 id;
    fn_80253E8C(handle, element, 3, &id);
    if (id == 2) {
        fn_80253EB4(handle, element, 2, 0x2ADC);
    }
}

// TODO Name: text callback of lbl_8063ECE0, the layout of the menu of states 0x47 to 0x4D
void fn_800986EC(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 6:
            if (lbl_8063ECE2 == 0x49) {
                fn_80253EB4(handle, element, 2, 0x5224);
            }
            break;
        case 21:
            if (lbl_8063ECE2 == 0x49) {
                fn_80253EB4(handle, element, 2, 0x522B);
            }
            break;
        case 18:
            if (lbl_8063ECE2 == 0x49) {
                if (lbl_8063ED33 == 0) {
                    fn_80253EB4(handle, element, 2, 0x522C);
                } else if (lbl_8063ED33 == 7) {
                    fn_80253EB4(handle, element, 2, 0x522D);
                }
            }
            break;
        case 5:  fn_80253EB4(handle, element, 1, 0); break;
        case 17:
        case 19:
        case 20:
            if (lbl_8063ECE2 == 0x4A) {
                element->_5 = 0;
            }
            break;
    }
}

// TODO Name: text callback of lbl_8047AA88[3], the layout of the wheel of twelve Pokemon: turns it, and gives its
// parts the colors of the types of the Pokemon
// TODO Does not match yet: the test of 0x82 of GSrender is done twice instead of once. It matches when
// GSvideo::_unkCondition1 is const.
void fn_80098818(s16 handle, Unk8025402C *element) {
    // The two elements of each part that have the color of the first type of the Pokemon, then of the second type.
    /* 0x803FBB80 */ static const u8 lbl_803FBB80[12][2] = {
        { 0,  1},
        { 2,  3},
        { 4,  5},
        { 6,  7},
        { 8,  9},
        {10, 11},
        {12, 13},
        {14, 15},
        {16, 17},
        {18, 19},
        {20, 21},
        {22, 23},
    };
    /* 0x803FBB98 */ static const u8 lbl_803FBB98[12][2] = {
        {24, 25},
        {26, 27},
        {28, 29},
        {30, 31},
        {32, 33},
        {34, 35},
        {36, 37},
        {38, 39},
        {40, 41},
        {42, 43},
        {44, 45},
        {46, 47},
    };
    u32 id;
    fn_80253E8C(handle, element, 3, &id);
    if (lbl_8063ED58 != 0) {
        if (!GSrender::sInstance->getHomeMenuActive() && !GSrender::sInstance->_unkCondition1()) {
            lbl_8063ED50 -= 0.0004f;
        }
        fn_80253E10(lbl_8047AA88[3], 7, lbl_8063ED50);
        if (lbl_8063ED50 < -6.2831855f) {
            lbl_8063ED50 = 0.0f;
        }
    } else {
        fn_80253E10(lbl_8047AA88[3], 7, lbl_8063ED50);
    }
    for (s32 i = 0; i < 12; i++) {
        for (s32 j = 0; j < 2; j++) {
            if (id == lbl_803FBB80[i][j]) {
                element->_2 = lbl_8047B0A0[i][0].r;
                element->_3 = lbl_8047B0A0[i][0].g;
                element->_4 = lbl_8047B0A0[i][0].b;
                return;
            }
        }
    }
    for (s32 i = 0; i < 12; i++) {
        for (s32 j = 0; j < 2; j++) {
            if (id == lbl_803FBB98[i][j]) {
                element->_2 = lbl_8047B0A0[i][1].r;
                element->_3 = lbl_8047B0A0[i][1].g;
                element->_4 = lbl_8047B0A0[i][1].b;
                return;
            }
        }
    }
    switch (id) {
        case 0x79:
        case 0x7B:
        case 0x7D:
        case 0x7F:
        case 0x81:
        case 0x83:
        case 0x85:
        case 0x87:
        case 0x89:
        case 0x8B:
        case 0x8D:
        case 0x8F: fn_80253EB4(handle, element, 1, 0); break;
        case 0x3C: fn_80253EB4(handle, element, 1, (u32)fn_8005AC60(0x3EF, 0x122A0C00)); break;
        case 0x3D: fn_80253EB4(handle, element, 1, (u32)fn_8005AC60(0x3EF, 0x122B0C00)); break;
        case 0x3E: fn_80253EB4(handle, element, 1, (u32)fn_8005AC60(0x3EF, 0x122A0C00)); break;
        case 0x3F: fn_80253EB4(handle, element, 1, (u32)fn_8005AC60(0x3EF, 0x122B0C00)); break;
        case 0x40: fn_80253EB4(handle, element, 1, (u32)fn_8005AC60(0x3EF, 0x122A0C00)); break;
        case 0x41: fn_80253EB4(handle, element, 1, (u32)fn_8005AC60(0x3EF, 0x122B0C00)); break;
        case 0x42: fn_80253EB4(handle, element, 1, (u32)fn_8005AC60(0x3EF, 0x122A0C00)); break;
        case 0x43: fn_80253EB4(handle, element, 1, (u32)fn_8005AC60(0x3EF, 0x122B0C00)); break;
        case 0x44: fn_80253EB4(handle, element, 1, (u32)fn_8005AC60(0x3EF, 0x122A0C00)); break;
        case 0x45: fn_80253EB4(handle, element, 1, (u32)fn_8005AC60(0x3EF, 0x122B0C00)); break;
        case 0x46: fn_80253EB4(handle, element, 1, (u32)fn_8005AC60(0x3EF, 0x122A0C00)); break;
        case 0x47: fn_80253EB4(handle, element, 1, (u32)fn_8005AC60(0x3EF, 0x122B0C00)); break;
    }
}

// TODO Name: text callback of lbl_8047AA88[5], the layout of the Pokemon drawn on the wheel: whether each one holds an
// item
void fn_80098BEC(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 0x16:
            if (lbl_8063ED18 >= 1) {
                fn_8005B294(handle, element, lbl_8047ABB8[0].boxMon());
            }
            break;
        case 0x17:
            if (lbl_8063ED18 >= 2) {
                fn_8005B294(handle, element, lbl_8047ABB8[1].boxMon());
            }
            break;
        case 0x18:
            if (lbl_8063ED18 >= 3) {
                fn_8005B294(handle, element, lbl_8047ABB8[2].boxMon());
            }
            break;
        case 0x19:
            if (lbl_8063ED18 >= 4) {
                fn_8005B294(handle, element, lbl_8047ABB8[3].boxMon());
            }
            break;
        case 0x30:
            if (lbl_8063ED1C >= 1) {
                fn_8005B294(handle, element, lbl_8047ADE8[0].boxMon());
            }
            break;
        case 0x31:
            if (lbl_8063ED1C >= 2) {
                fn_8005B294(handle, element, lbl_8047ADE8[1].boxMon());
            }
            break;
        case 0x32:
            if (lbl_8063ED1C >= 3) {
                fn_8005B294(handle, element, lbl_8047ADE8[2].boxMon());
            }
            break;
        case 0x33:
            if (lbl_8063ED1C >= 4) {
                fn_8005B294(handle, element, lbl_8047ADE8[3].boxMon());
            }
            break;
    }
}

// TODO Name: element callback of lbl_8047AA88[10], the layout of fn_80097E74: the name of the player, and the icons,
// names and hit points of the Pokemon
void fn_80098D88(s16 handle, Unk802540F8 *element) {
    u32 id;
    Unk8005AF78 uv;
    Unk8011C974 *obj = lbl_8063ED90;
    uv._0[3][0] = uv._0[1][1] = uv._0[0][0] = uv._0[0][1] = 0.0f;
    uv._0[2][0] = uv._0[3][1] = uv._0[1][0] = uv._0[2][1] = 1.0f;
    fn_80253EDC(handle, element, 3, &id);
    if (id == 1) {
        fn_80090C54(handle, element, obj->_3bac[0][0]._000._004, 0x51, 0x2AD8);
    }
    for (u16 i = 0; i < lbl_8063ED40; i++) {
        Unk8011C974_575C_004 *mon = &lbl_8063ED90->_575c[0][0]._004[i];
        BoxPokemon *boxMon = Pokemon_GetBoxPokemon(mon->mon());
        if (id == i + 2) {
            fn_80090D1C(handle, element, boxMon);
        }
        if (id == i + 8) {
            fn_80253F04(handle, element, 2, fn_8005AC60(0x3EF, 0x122A0C00));
            fn_80253F04(handle, element, 1, &uv);
        }
        if (id == i + 14) {
            fn_80090EF8(handle, element, boxMon, 2);
        }
        if (id == i + 26) {
            fn_8005AC64(handle,
                        element,
                        id,
                        Pokemon_GetValue(mon->mon(), MON_DATA_HP, NULL),
                        Pokemon_GetValue(mon->mon(), MON_DATA_MAX_HP, NULL));
        }
    }
}

// TODO Name: element callback of lbl_8047AA88[16], the layout of fn_80098318, without anything to draw
void fn_80098F3C(s16 handle, Unk802540F8 *element) {}

// TODO Name: element callback of lbl_8047AA88[17] that keeps the center of element 0
void fn_80098F40(s16 handle, Unk802540F8 *element) {
    u32 id;
    f32 corners[8];
    fn_80253EDC(handle, element, 3, &id);
    if (id == 0) {
        fn_80253EDC(handle, element, 6, corners);
        lbl_8063EDC8.x = element->_38[0] + (element->_38[2] - element->_38[0]) / 2.0f;
        lbl_8063EDC8.y = element->_38[4] + (element->_38[6] - element->_38[4]) / 2.0f;
    }
}

// TODO Name: element callback of lbl_8047AA88[18], a layout of one button
void fn_80098FD8(s16 handle, Unk802540F8 *element) {
    u32 id;
    f32 corners[8];
    fn_80253EDC(handle, element, 3, &id);
    if (id == 0) {
        fn_80253EDC(handle, element, 6, corners);
        fn_80059A3C(1, corners);
    }
}

// TODO Name: element callback of lbl_8063ECE0, the layout of the menu of states 0x47 to 0x4D: its two buttons
void fn_80099044(s16 handle, Unk802540F8 *element) {
    u32 id;
    f32 corners[8];
    fn_80253EDC(handle, element, 3, &id);
    if (id == 3) {
        fn_80253EDC(handle, element, 6, corners);
        fn_80059A3C(1, corners);
    }
    if (id == 2) {
        fn_80253EDC(handle, element, 6, corners);
        fn_80059A3C(2, corners);
    }
}

// TODO Name: element callback of lbl_8047AA88[3], the layout of the wheel of twelve Pokemon: the icon of each Pokemon
// that is not drawn
void fn_800990DC(s16 handle, Unk802540F8 *element) {
    s32 id;
    Unk8005AF78 uv;
    Unk8011C974 *obj = lbl_8063ED90;
    uv._0[3][0] = uv._0[1][1] = uv._0[0][0] = uv._0[0][1] = 0.0f;
    uv._0[2][0] = uv._0[3][1] = uv._0[1][0] = uv._0[2][1] = 1.0f;
    lbl_8063EDEC = 0x30;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 0x30:
            if (lbl_8047AB08[0] >= 1) {
                fn_80090BC4(handle, element, 0x279B0C00);
            } else if (fn_80056BD4(obj->_3bac[0][0]._1fc[0].boxMon())) {
                fn_80090D1C(handle, element, obj->_3bac[0][0]._1fc[0].boxMon());
            } else {
                fn_80090BC4(handle, element, 0x279B0C00);
            }
            break;
        case 0x31:
            if (lbl_8047AB08[1] >= 1) {
                fn_80090BC4(handle, element, 0x279B0C00);
            } else if (fn_80056BD4(obj->_3bac[1][0]._1fc[0].boxMon())) {
                fn_80090D1C(handle, element, obj->_3bac[1][0]._1fc[0].boxMon());
            } else {
                fn_80090BC4(handle, element, 0x279B0C00);
            }
            break;
        case 0x32:
            if (lbl_8047AB08[2] >= 1) {
                fn_80090BC4(handle, element, 0x279B0C00);
            } else if (fn_80056BD4(obj->_3bac[0][0]._1fc[1].boxMon())) {
                fn_80090D1C(handle, element, obj->_3bac[0][0]._1fc[1].boxMon());
            } else {
                fn_80090BC4(handle, element, 0x279B0C00);
            }
            break;
        case 0x33:
            if (lbl_8047AB08[3] >= 1) {
                fn_80090BC4(handle, element, 0x279B0C00);
            } else if (fn_80056BD4(obj->_3bac[1][0]._1fc[1].boxMon())) {
                fn_80090D1C(handle, element, obj->_3bac[1][0]._1fc[1].boxMon());
            } else {
                fn_80090BC4(handle, element, 0x279B0C00);
            }
            break;
        case 0x34:
            if (lbl_8047AB08[4] >= 1) {
                fn_80090BC4(handle, element, 0x279B0C00);
            } else if (fn_80056BD4(obj->_3bac[0][0]._1fc[2].boxMon())) {
                fn_80090D1C(handle, element, obj->_3bac[0][0]._1fc[2].boxMon());
            } else {
                fn_80090BC4(handle, element, 0x279B0C00);
            }
            break;
        case 0x35:
            if (lbl_8047AB08[5] >= 1) {
                fn_80090BC4(handle, element, 0x279B0C00);
            } else if (fn_80056BD4(obj->_3bac[1][0]._1fc[2].boxMon())) {
                fn_80090D1C(handle, element, obj->_3bac[1][0]._1fc[2].boxMon());
            } else {
                fn_80090BC4(handle, element, 0x279B0C00);
            }
            break;
        case 0x36:
            if (lbl_8047AB08[6] >= 1) {
                fn_80090BC4(handle, element, 0x279B0C00);
            } else if (fn_80056BD4(obj->_3bac[0][0]._1fc[3].boxMon())) {
                fn_80090D1C(handle, element, obj->_3bac[0][0]._1fc[3].boxMon());
            } else {
                fn_80090BC4(handle, element, 0x279B0C00);
            }
            break;
        case 0x37:
            if (lbl_8047AB08[7] >= 1) {
                fn_80090BC4(handle, element, 0x279B0C00);
            } else if (fn_80056BD4(obj->_3bac[1][0]._1fc[3].boxMon())) {
                fn_80090D1C(handle, element, obj->_3bac[1][0]._1fc[3].boxMon());
            } else {
                fn_80090BC4(handle, element, 0x279B0C00);
            }
            break;
        case 0x38:
            if (lbl_8047AB08[8] >= 1) {
                fn_80090BC4(handle, element, 0x279B0C00);
            } else if (fn_80056BD4(obj->_3bac[0][0]._1fc[4].boxMon())) {
                fn_80090D1C(handle, element, obj->_3bac[0][0]._1fc[4].boxMon());
            } else {
                fn_80090BC4(handle, element, 0x279B0C00);
            }
            break;
        case 0x39:
            if (lbl_8047AB08[9] >= 1) {
                fn_80090BC4(handle, element, 0x279B0C00);
            } else if (fn_80056BD4(obj->_3bac[1][0]._1fc[4].boxMon())) {
                fn_80090D1C(handle, element, obj->_3bac[1][0]._1fc[4].boxMon());
            } else {
                fn_80090BC4(handle, element, 0x279B0C00);
            }
            break;
        case 0x3A:
            if (lbl_8047AB08[10] >= 1) {
                fn_80090BC4(handle, element, 0x279B0C00);
            } else if (fn_80056BD4(obj->_3bac[0][0]._1fc[5].boxMon())) {
                fn_80090D1C(handle, element, obj->_3bac[0][0]._1fc[5].boxMon());
            } else {
                fn_80090BC4(handle, element, 0x279B0C00);
            }
            break;
        case 0x3B:
            if (lbl_8047AB08[11] >= 1) {
                fn_80090BC4(handle, element, 0x279B0C00);
            } else if (fn_80056BD4(obj->_3bac[1][0]._1fc[5].boxMon())) {
                fn_80090D1C(handle, element, obj->_3bac[1][0]._1fc[5].boxMon());
            } else {
                fn_80090BC4(handle, element, 0x279B0C00);
            }
            break;
    }
}

// TODO Name: element callback of lbl_8047AA88[5], the layout of the Pokemon drawn on the wheel, for the two sides
void fn_80099658(s16 handle, Unk802540F8 *element) {
    u32 id;
    Unk8005AF78 uv;
    Unk8011C974 *obj = lbl_8063ED90;
    uv._0[3][0] = uv._0[1][1] = uv._0[0][0] = uv._0[0][1] = 0.0f;
    uv._0[2][0] = uv._0[3][1] = uv._0[1][0] = uv._0[2][1] = 1.0f;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 0x12:
        case 0x13:
        case 0x14:
        case 0x15:
        case 0x2C:
        case 0x2D:
        case 0x2E:
        case 0x2F:
            element->_38[0] -= 4.0f;
            element->_38[3] -= 4.0f;
            break;
    }
    if (id == 1) {
        fn_80090C54(handle, element, obj->_3bac[0][0]._000._004, 0x51, 0x2A9D);
    }
    for (s32 i = 0; i < lbl_8063ED14; i++) {
        if (id == i + 2) {
            fn_80253F04(handle, element, 2, fn_8005AC60(0x3EF, 0xBCD0C00));
            fn_80253F04(handle, element, 1, &uv);
            break;
        }
    }
    for (s32 i = 0; i < lbl_8063ED18; i++) {
        if (id == i + 2) {
            fn_80253F04(handle, element, 2, fn_8005AC60(0x3EF, 0xBCE0C00));
            fn_80253F04(handle, element, 1, &uv);
            break;
        }
    }
    for (s32 i = 0; i < lbl_8063ED18; i++) {
        if (id == i + 6) {
            fn_80090D1C(handle, element, lbl_8047ABB8[i].boxMon());
            break;
        }
        if (id == i + 10) {
            fn_80253F04(handle, element, 2, fn_8005AC60(0x3EF, 0x122A0C00));
            fn_80253F04(handle, element, 1, &uv);
            break;
        }
        if (id == i + 14) {
            fn_80090EF8(handle, element, lbl_8047ABB8[i].boxMon(), 1);
            break;
        }
        if (id == i + 18) {
            fn_80090DB0(handle, element, lbl_8047ABB8[i].boxMon(), 0);
            break;
        }
    }
    if (id == 27) {
        fn_80090C54(handle, element, obj->_3bac[1][0]._000._004, 0x51, 0x2A9D);
    }
    for (s32 i = 0; i < lbl_8063ED14; i++) {
        if (id == i + 28) {
            fn_80253F04(handle, element, 2, fn_8005AC60(0x3EF, 0xBCD0C00));
            fn_80253F04(handle, element, 1, &uv);
            break;
        }
    }
    for (s32 i = 0; i < lbl_8063ED1C; i++) {
        if (id == i + 28) {
            fn_80253F04(handle, element, 2, fn_8005AC60(0x3EF, 0xBCE0C00));
            fn_80253F04(handle, element, 1, &uv);
            break;
        }
    }
    for (s32 i = 0; i < lbl_8063ED1C; i++) {
        if (id == i + 32) {
            fn_80090D1C(handle, element, lbl_8047ADE8[i].boxMon());
            break;
        }
        if (id == i + 36) {
            fn_80253F04(handle, element, 2, fn_8005AC60(0x3EF, 0x122B0C00));
            fn_80253F04(handle, element, 1, &uv);
            break;
        }
        if (id == i + 40) {
            fn_80090EF8(handle, element, lbl_8047ADE8[i].boxMon(), 1);
            break;
        }
        if (id == i + 44) {
            fn_80090DB0(handle, element, lbl_8047ADE8[i].boxMon(), 0);
            break;
        }
    }
}

// TODO Name: returns on which of the count parts of a wheel turned by rotation, in radians, a position is
s32 fn_80099AE0(const GSvec2 *position, s32 count, f32 rotation) {
    GSvec2 direction = *position;
    f32 length = SAFE_SQRT(direction.x * direction.x + direction.y * direction.y);
    if (length < EPSILON && length > -EPSILON) {
        length = EPSILON;
    }
    direction *= 1.0f / length;
    f32 angle = 180.0f - 57.29578f * atan2f(direction.x, direction.y);
    s32 partAngle = 360 / count;
    f32 offset = (s32)(57.29578f * -rotation);
    if (offset < 0.0f) {
        offset += 360.0f;
    }
    f32 relativeAngle = angle - offset;
    while (relativeAngle >= 360.0f) {
        relativeAngle -= 360.0f;
    }
    while (relativeAngle < 0.0f) {
        relativeAngle += 360.0f;
    }
    return (s32)(0.5f + relativeAngle) / partAngle;
}

// TODO Name: returns on which of the 24 parts of the wheel of rewards the dart is
s32 fn_80099C48() {
    return fn_80099AE0(&lbl_8063EE28, 24, lbl_8063ED50);
}

// TODO Name: draws the Pokemon on which the dart is
void fn_80099C58() {
    s32 part = fn_80099AE0(&lbl_8063EE28, 12, lbl_8063ED50);
    lbl_8063ED60 = part;
    lbl_8047AB08[part]++;
    lbl_8047AAC8[part / 2] = part / 2;
    fn_80099CC0();
}

// TODO Name: gives the Pokemon of part lbl_8063ED60 to the side whose turn it is
void fn_80099CC0() {
    if (lbl_8063ED5C == 1) {
        if (lbl_8063ED18 == 0) {
            lbl_8047ABB8[0] = *fn_8009A034(lbl_8063ED60);
        } else if (lbl_8063ED18 == 1) {
            lbl_8047ABB8[1] = *fn_8009A034(lbl_8063ED60);
        } else if (lbl_8063ED18 == 2) {
            lbl_8047ABB8[2] = *fn_8009A034(lbl_8063ED60);
        } else if (lbl_8063ED18 == 3) {
            lbl_8047ABB8[3] = *fn_8009A034(lbl_8063ED60);
        }
    } else if (lbl_8063ED5C == 2) {
        if (lbl_8063ED1C == 0) {
            lbl_8047ADE8[0] = *fn_8009A034(lbl_8063ED60);
        } else if (lbl_8063ED1C == 1) {
            lbl_8047ADE8[1] = *fn_8009A034(lbl_8063ED60);
        } else if (lbl_8063ED1C == 2) {
            lbl_8047ADE8[2] = *fn_8009A034(lbl_8063ED60);
        } else if (lbl_8063ED1C == 3) {
            lbl_8047ADE8[3] = *fn_8009A034(lbl_8063ED60);
        }
    }
}

// TODO Name: returns the Pokemon of a part of the wheel, or of another part when that Pokemon was already drawn. The
// parts alternate between the two sides.
Unk80058EA0_1FC *fn_8009A034(s32 part) {
    Unk80058EA0_1FC *mon;
    if (lbl_8047AB08[part] <= 1) {
        if ((part & 1) == 0) {
            mon = &lbl_8063ED90->_3bac[0][0]._1fc[part / 2];
        } else {
            mon = &lbl_8063ED90->_3bac[1][0]._1fc[part / 2];
        }
        if (fn_80056BD4(mon->boxMon())) {
            return mon;
        }
    }
    s32 other = drawRandom32() % 12;
    for (s32 i = 0; i < 12; i++) {
        if (lbl_8047AB08[other] == 0) {
            if ((other & 1) == 0) {
                mon = &lbl_8063ED90->_3bac[0][0]._1fc[other / 2];
            } else {
                mon = &lbl_8063ED90->_3bac[1][0]._1fc[other / 2];
            }
            if (fn_80056BD4(mon->boxMon())) {
                lbl_8047AB08[other]++;
                return mon;
            }
        }
        other++;
        if (other >= 12) {
            other = 0;
        }
    }
    return NULL;
}

// TODO Name: element callback of lbl_8047AA88[19], a layout of six elements, hidden while lbl_8063EE30 is negative
void fn_8009A1C4(s16 handle, Unk802540F8 *element) {
    /* 0x803FBBB0 */ static const u16 lbl_803FBBB0[6] = {0, 1, 2, 3, 4, 5};
    f32 corners[8];
    u32 id;
    fn_80253EDC(handle, element, 6, corners);
    fn_80253EDC(handle, element, 3, &id);
    if (lbl_8063EE30 < 0) {
        fn_80253F2C(handle, element, 2, NULL);
    }
    if (lbl_8063EE30 >= 0 && lbl_8063EE30 < 6) {
        for (s32 i = 0; i < 6; i++) {
            if (id != lbl_803FBBB0[i]) {
                fn_80253F2C(handle, element, 2, NULL);
            }
        }
    }
}
