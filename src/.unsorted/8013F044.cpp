#include ".unsorted/8013F044.hpp"

#include ".unsorted/8000748C.hpp"
#include ".unsorted/800097D8.hpp"
#include ".unsorted/8000ADC0.hpp"
#include ".unsorted/8005018C.hpp"
#include ".unsorted/800559D4.hpp"
#include ".unsorted/800598F8.hpp"
#include ".unsorted/8005A588.hpp"
#include ".unsorted/8009F6C4.hpp"
#include ".unsorted/800AA470.hpp"
#include ".unsorted/800E4234.hpp"
#include ".unsorted/80104354.hpp"
#include ".unsorted/8011C974.hpp"
#include ".unsorted/8011E1FC.hpp"
#include ".unsorted/8012F0D8.hpp"
#include ".unsorted/8014FEA8.hpp"
#include ".unsorted/80151474.hpp"
#include ".unsorted/80158E50.hpp"
#include ".unsorted/8015D390.hpp"
#include ".unsorted/80162784.hpp"
#include ".unsorted/80162B70.hpp"
#include ".unsorted/8016340C.hpp"
#include ".unsorted/80163674.hpp"
#include ".unsorted/80164E3C.hpp"
#include ".unsorted/80164FA0.hpp"
#include ".unsorted/80166D6C.hpp"
#include ".unsorted/801679F8.hpp"
#include ".unsorted/80168798.hpp"
#include ".unsorted/80176EB4.hpp"
#include ".unsorted/80226364.hpp"
#include ".unsorted/80249D38.hpp"
#include ".unsorted/80250F18.hpp"
#include ".unsorted/80253FEC.hpp"
#include ".unsorted/8025DF80.hpp"
#include "gs/GScache.hpp"
#include "gs/GSfsys.hpp"
#include "gs/GSrender.hpp"

#include <string.h>

#include "common.hpp"

// Filled by the layout query 6 and passed to fn_80059A3C or fn_800E71B0.
// size: 0x28
struct Unk80149630 {
    /* 0x00 */ Unk80058FD4 _00;
    /* 0x20 */ u8 _unk20[0x8];
};

// The messages of fn_8014E3F0, by _0d0 of the screen: the first table is drawn in element 1 (0 for none), the second
// one is passed to fn_8015C4F4 (0xFFFF for none).
/* 0x8041D438 */ static u16 lbl_8041D438[12] = {
    0,
    0x50BB,
    0x50C2,
    0x2A3A,
    0x2A3F,
    0x50CB,
    0x50C3,
    0x50CF,
    0x50E7,
    0x50FA,
    0x5109,
    0x2ACA,
};
/* 0x8041D450 */ static u16 lbl_8041D450[12] = {
    0xFFFF,
    0xFFFF,
    0,
    0,
    0,
    0xFFFF,
    0xFFFF,
    0xFFFF,
    0xFFFF,
    0xFFFF,
    0xFFFF,
    0xFFFF,
};

// The powers of ten from 10^12 to 1; two consecutive entries give one of the 12 digits of a number.
/* 0x8041D468 */ static u64 lbl_8041D468[13] = {
    1000000000000ULL,
    100000000000ULL,
    10000000000ULL,
    1000000000,
    100000000,
    10000000,
    1000000,
    100000,
    10000,
    1000,
    100,
    10,
    1,
};

/* 0x80485E00 */ static Unk8063D578 lbl_80485E00;
/* 0x80486D28 */ static Unk80486D28 lbl_80486D28[6];
// The texts of elements 6 and 8 of layout 22.
/* 0x80487250 */ static u16 lbl_80487250[20];
/* 0x80487278 */ static u16 lbl_80487278[20];
/* 0x8063D578 */ Unk8063D578 *lbl_8063D578 = &lbl_80485E00;
// The values of _6e5 of the team _6c0c[13], by the result of fn_80058BA4.
/* 0x8063D57C */ static u8 lbl_8063D57C[5] = {2, 4, 6, 3, 5};

// TODO Clears the layout slots and the global context of the screen.
void fn_8013F044() {
    u32 i;
    for (i = 0; i < 0x20; i++) {
        lbl_8063D578->_000[i] = 0;
        lbl_8063D578->_080[i] = -1;
    }
    lbl_8063D578->_0c0 = -1;
    lbl_8063D578->_d43 = 1;
    lbl_8063D578->_d44 = 3;
    lbl_8063D578->_d45 = 2;
    lbl_8063D578->_d46 = 1;
    lbl_8063D578->_d47 = 1;
    lbl_8063D578->_d48 = 0;
    for (i = 0; i < 14; i++) {
        lbl_8063D578->_0d8[i] = 0;
        lbl_8063D578->_d4c[i] = 0;
    }
    lbl_8063D578->_d30.b28 = 0;
    lbl_8063D578->_d41 = 0;
    lbl_8063D578->_d42 = 0;
    for (i = 0; i < 6; i++) {
        lbl_8063D578->_ebc[i] = &lbl_80486D28[i]._00;
    }
    for (i = 0; i < 0x1e; i++) {
        memset(&lbl_8063D578->_470[i], 0, 0x44);
        lbl_8063D578->_ce0[i] = 0x2d;
    }
}

// TODO Loads the layouts of the screen, registers their callbacks and picks the first state.
void fn_8013F31C() {
    lbl_8063D578->_d24 = fn_8015F6E0();
    lbl_8063D578->_d28 = fn_8011C974();
    lbl_8063D578->_efa = fn_8015F690()->_4c;
    GSfsys::loadFsys(0x404);
    GSfsys::loadFsys(0x405);
    lbl_8063D578->_000[0] = fn_80055D98(0x404, 0x23831a00);
    lbl_8063D578->_000[1] = fn_80055D98(0x404, 0x23841a00);
    lbl_8063D578->_000[2] = fn_80055D98(0x404, 0x23851a00);
    lbl_8063D578->_000[3] = fn_80055D98(0x404, 0x23861a00);
    lbl_8063D578->_000[4] = fn_80055D98(0x404, 0x23871a00);
    lbl_8063D578->_000[5] = fn_80055D98(0xe, 0x23881a00);
    lbl_8063D578->_000[6] = fn_80055D98(0xe, 0x23891a00);
    lbl_8063D578->_000[7] = fn_80055D98(0x404, 0x238a1a00);
    lbl_8063D578->_000[8] = fn_80055D98(0x404, 0x238b1a00);
    lbl_8063D578->_000[10] = fn_80055D98(0x404, 0x238c1a00);
    lbl_8063D578->_000[11] = fn_80055D98(0x404, 0x238d1a00);
    lbl_8063D578->_000[12] = fn_80055D98(0x404, 0x238e1a00);
    lbl_8063D578->_000[13] = fn_80055D98(0x404, 0x238f1a00);
    lbl_8063D578->_000[14] = fn_80055D98(0x404, 0x23901a00);
    lbl_8063D578->_000[15] = fn_80055D98(0x404, 0x23911a00);
    lbl_8063D578->_000[16] = fn_80055D98(0x404, 0x23921a00);
    lbl_8063D578->_000[17] = fn_80055D98(0x404, 0x23961a00);
    lbl_8063D578->_000[18] = fn_80055D98(0x404, 0x272d1a00);
    lbl_8063D578->_000[19] = fn_80055D98(0x404, 0x272d1a00);
    lbl_8063D578->_000[22] = fn_80055D98(0x404, 0x27bb1a00);
    lbl_8063D578->_000[23] = fn_80055D98(0x404, 0x27981a00);
    lbl_8063D578->_000[24] = fn_80055D98(0x404, 0x27991a00);
    lbl_8063D578->_000[25] = fn_80055D98(0xe, 0x44f1a00);
    lbl_8063D578->_000[26] = fn_80055D98(0x404, 0x27531a00);
    lbl_8063D578->_000[27] = fn_80055D98(0x404, 0x27331a00);
    lbl_8063D578->_000[28] = fn_80055D98(0xe, 0x4501a00);
    lbl_8063D578->_000[29] = fn_80055D98(0xe, 0x44f1a00);
    lbl_8063D578->_000[30] = fn_80055D98(0xe, 0x19a51a00);
    lbl_8063D578->_000[31] = fn_80055D98(0xe, 0x44e1a00);
    lbl_8063D578->_080[7] = fn_80253C38(lbl_8063D578->_000[7], 0, fn_80149C0C, fn_80149E18, -1, 0, 1, 0);
    lbl_8063D578->_080[30] = fn_80253C38(lbl_8063D578->_000[30], fn_8014E354, fn_8014E3C4, fn_8014E3F0, -1, 0, 1, 0);
    lbl_8063D578->_080[0] = fn_80253C38(lbl_8063D578->_000[0], 0, fn_80149348, fn_80149374, -1, 0, 1, 0);
    lbl_8063D578->_080[1] = fn_80253C38(lbl_8063D578->_000[1], 0, fn_801493A0, fn_80149488, -1, 0, 1, 0);
    lbl_8063D578->_080[2] = fn_80253C38(lbl_8063D578->_000[2], 0, fn_801495A8, fn_80149630, -1, 0, 1, 0);
    lbl_8063D578->_080[3] = fn_80253C38(lbl_8063D578->_000[3], 0, fn_80149744, fn_801497F0, -1, 0, 1, 0);
    lbl_8063D578->_080[4] = fn_80253C38(lbl_8063D578->_000[4], 0, fn_801498C0, fn_801498EC, -1, 0, 1, 0);
    lbl_8063D578->_080[5] = fn_80253C38(lbl_8063D578->_000[5], 0, fn_80149918, fn_80149944, -1, 0, 1, 0);
    lbl_8063D578->_080[8] = fn_80253C38(lbl_8063D578->_000[8], 0, fn_8014A1E8, fn_8014A2C0, -1, 0, 1, 0);
    lbl_8063D578->_080[10] = fn_80253C38(lbl_8063D578->_000[10], 0, fn_8014A510, fn_8014A71C, -1, 0, 1, 0);
    lbl_8063D578->_080[11] = fn_80253C38(lbl_8063D578->_000[11], 0, fn_8014AAA4, fn_8014AB70, -1, 0, 1, 0);
    lbl_8063D578->_080[12] = fn_80253C38(lbl_8063D578->_000[12], 0, fn_8014AC84, fn_8014AE08, -1, 0, 1, 0);
    lbl_8063D578->_080[13] = fn_80253C38(lbl_8063D578->_000[13], 0, fn_8014B41C, fn_8014B634, -1, 0, 1, 0);
    lbl_8063D578->_080[14] = fn_80253C38(lbl_8063D578->_000[14], 0, fn_8014BCA0, fn_8014BCCC, -1, 0, 1, 0);
    lbl_8063D578->_080[15] = fn_80253C38(lbl_8063D578->_000[15], 0, fn_8014BCF8, fn_8014BD24, -1, 0, 1, 0);
    lbl_8063D578->_080[16] = fn_80253C38(lbl_8063D578->_000[16], 0, fn_8014BD50, fn_8014BD7C, -1, 0, 1, 0);
    lbl_8063D578->_080[17] = fn_80253C38(lbl_8063D578->_000[17], fn_8014BDA8, fn_8014BDB8, fn_8014BEE4, -1, 0, 1, 0);
    lbl_8063D578->_080[18] = fn_80253C38(lbl_8063D578->_000[18], 0, fn_8014C074, fn_8014C078, -1, 0, 1, 0);
    lbl_8063D578->_080[19] = fn_80253C38(lbl_8063D578->_000[19], 0, fn_8014C2B8, fn_8014C34C, -1, 0, 1, 0);
    lbl_8063D578->_080[23] = fn_80253C38(lbl_8063D578->_000[23], fn_8014C598, fn_8014C6A0, fn_8014CD2C, -1, 0, 1, 0);
    lbl_8063D578->_080[24] = fn_80253C38(lbl_8063D578->_000[24], 0, fn_8014D148, fn_8014D370, -1, 0, 1, 0);
    lbl_8063D578->_080[22] = fn_80253C38(lbl_8063D578->_000[22], 0, fn_8014C3EC, fn_8014C50C, -1, 0, 1, 0);
    lbl_8063D578->_080[25] = fn_80253C38(lbl_8063D578->_000[25], 0, fn_8014D8EC, fn_8014D9E4, -1, 0, 1, 0);
    lbl_8063D578->_080[26] = fn_80253C38(lbl_8063D578->_000[26], 0, fn_8014DA84, fn_8014DC54, -1, 0, 1, 0);
    lbl_8063D578->_080[27] = fn_80253C38(lbl_8063D578->_000[27], 0, fn_8014DCF4, fn_8014E050, -1, 0, 1, 0);
    lbl_8063D578->_080[28] = fn_80253C38(lbl_8063D578->_000[28], 0, fn_8014E054, fn_8014E0E8, -1, 0, 1, 0);
    lbl_8063D578->_080[29] = fn_80253C38(lbl_8063D578->_000[29], 0, fn_8014E1EC, fn_8014E2B4, -1, 0, 1, 0);
    lbl_8063D578->_080[31] = fn_80253C38(lbl_8063D578->_000[31], fn_8014E6C0, fn_8014E730, fn_8014E79C, -1, 0, 1, 0);
    lbl_8063D578->_080[6] = fn_80253C38(lbl_8063D578->_000[6], 0, fn_80149970, fn_8014999C, -1, 0, 1, 0);
    fn_80253DF0(lbl_8063D578->_080[6], 9, 2);
    fn_80253E10(lbl_8063D578->_080[25], 4, 40.0f);
    lbl_8063D578->_0c0 = fn_80253F6C(0, fn_80149234, -1);
    GSfsys::fn_80249890(0x404);
    GScache::freeFsysCacheEntries(0x404);
    fn_800576B0();
    lbl_8063D578->_d30.b21 = 0;
    lbl_8063D578->_d30.b20 = 0;
    lbl_8063D578->_d30.b19 = 0;
    switch (fn_80162A90(0x25e)) {
        case 1:
            lbl_8063D578->_0c4 = 1;
            lbl_8063D578->_0c6 = 0;
            memset(&lbl_8063D578->_d28->_6c0c[15], 0, 0x6ec);
            memset(&lbl_8063D578->_d28->_6c0c[14], 0, 0x6ec);
            memset(&lbl_8063D578->_d28->_6c0c[13], 0, 0x6ec);
            lbl_8063D578->_d30.b28 = 0;
            fn_80162FD4();
            break;
        case 2: lbl_8063D578->_0c4 = 0xa6; break;
        case 5:
            if (fn_80162A90(0x262) == 0) {
                lbl_8063D578->_0c4 = 0x18;
            } else {
                lbl_8063D578->_0c4 = 0x29;
            }
            break;
        case 6:
            if (fn_80162A90(0x262) == 0) {
                lbl_8063D578->_0c4 = 0x22;
            } else {
                lbl_8063D578->_0c4 = 0x29;
            }
            break;
        case 7:
            lbl_8063D578->_0c4 = 0x22;
            lbl_8063D578->_0c6 = 5;
            lbl_8063D578->_dda[0] = 0;
            break;
        case 8:
            if (fn_80162A90(0x262) == 0) {
                lbl_8063D578->_d30.b15 = 1;
                lbl_8063D578->_0c4 = 0x6c;
            } else {
                lbl_8063D578->_0c4 = 0x77;
            }
            break;
        case 9:
            if (fn_80162A90(0x262) == 0) {
                lbl_8063D578->_0c4 = 0x70;
            } else {
                lbl_8063D578->_0c4 = 0x77;
            }
            break;
        case 10:
            if (fn_80162A90(0x262) == 0) {
                lbl_8063D578->_0c4 = 0x5c;
            } else {
                lbl_8063D578->_0c4 = 0x81;
            }
            break;
        case 11:
            if (fn_80162A90(0x262) == 0) {
                lbl_8063D578->_0c4 = 0x7a;
            } else {
                lbl_8063D578->_0c4 = 0x81;
            }
            break;
        case 12:
            fn_8016532C();
            fn_8014F214();
            lbl_8063D578->_0c6 = 5;
            lbl_8063D578->_0c4 = 0x50;
            lbl_8063D578->_dda[1] = 0;
            lbl_8063D578->_dda[0] = lbl_8063D578->_d30.b25 ? 2 : 0;
            break;
        case 13: break;
    }
    fn_800579FC(3);
    lbl_8063D578->_d30.b31 = 0;
    fn_800562BC();
    fn_80162940(0x261, 4, 1);
    fn_800563EC(0xe, 0);
    lbl_8063D578->_d30.b27 = 0;
}

// TODO Frees the layouts of the screen and its archive.
void fn_8013FFB8() {
    u32 i;
    for (i = 0; i < 0x20; i++) {
        if (lbl_8063D578->_000[(u16)i] != 0) {
            fn_80253CCC(lbl_8063D578->_080[(u16)i]);
            fn_80055E30(lbl_8063D578->_000[(u16)i]);
            (lbl_8063D578->_080[(u16)i]) = -1;
            lbl_8063D578->_000[(u16)i] = 0;
        }
    }
    fn_80253F8C(lbl_8063D578->_0c0);
    lbl_8063D578->_0c0 = -1;
    GSfsys::fn_80249890(0x405);
    GScache::freeFsysCacheEntries(0x405);
}

// TODO Switches to the error screen with the given message and reason.
static inline void fn_80140068Error(int message, int code) {
    lbl_8063D578->_0c6 = 0;
    lbl_8063D578->_0c4 = 0xcd;
    lbl_8063D578->_d30.b22 = 1;
    lbl_8063D578->_d80 = message;
    lbl_8063D578->_d82 = 0x519e;
    lbl_8063D578->_d84 = code;
}

// TODO Cancels the match requests, then switches to the error screen.
static inline void fn_80140068Fail(int message, int code) {
    fn_8016532C();
    fn_8014F214();
    lbl_8063D578->_dda[1] = 0;
    lbl_8063D578->_dda[0] = lbl_8063D578->_d30.b25 ? 2 : 0;
    fn_80140068Error(message, code);
}

// TODO Clears the state of the connection and switches to state 0xd2.
static inline void fn_80140068Disconnect() {
    lbl_8063D578->_d70 = 0;
    lbl_8063D578->_d74 = 0;
    lbl_8063D578->_d30.b28 = 0;
    fn_80162FD4();
    lbl_8063D578->_0c4 = 0xd2;
    lbl_8063D578->_0c6 = 0;
}

// TODO Restores the 0x8A block of the 0xD28 object if it was replaced, then copies the teams at 0x1FFC to
// 0x44C when _008a._0c_7 is 2.
static inline void fn_80140068Receive() {
    if (lbl_8063D578->_d30.b19) {
        memcpy(&lbl_8063D578->_d28->_008a, lbl_8063D578->_dcc, 0xe);
    }
    if (lbl_8063D578->_d28->_008a._0c_7 == 2) {
        fn_8011E0AC(0x32);
        lbl_8063D578->_d28->_044c[0] = lbl_8063D578->_d28->_1ffc[0];
        lbl_8063D578->_d28->_1224[0] = lbl_8063D578->_d28->_2dd4[0];
    }
}

// TODO If _dda[1] is 1, cancels the match requests and goes back to step 5. Returns whether it did.
static inline BOOL fn_80140068Leave() {
    int left = 0;
    switch (lbl_8063D578->_dda[1]) {
        case 1:
            lbl_8063D578->_dda[1] = 0;
            fn_8016532C();
            lbl_8063D578->_0c6 = 5;
            fn_8014F214();
            lbl_8063D578->_d30.b25 = 0;
            left = 1;
            break;
    }
    return left;
}

// TODO Runs the state of the screen, then the state of the connection.
void fn_80140068() {
    switch (lbl_8063D578->_0c4) {
        case 0x1:
            lbl_8063D578->_d42 = 1;
            fn_8014E964(0x1b, 1);
            fn_8014E94C(0x1b, 4);
            lbl_8063D578->_0c4 = 7;
            lbl_8063D578->_0c6 = 1;
            break;
        case 0x7:
            if (lbl_8063D578->_d30.b26) {
                lbl_8063D578->_0c4 = 8;
                fn_8014E94C(0x1b, 3);
            }
            break;
        case 0x8:
            if (fn_80253DD0(lbl_8063D578->_080[27]) == 3) {
                lbl_8063D578->_0c4 = 9;
                fn_8014E964(0x1b, 0);
            }
            break;
        case 0x9:
            lbl_8063D578->_0d0 = 1;
            fn_8014E964(1, 1);
            fn_8014E94C(1, 6);
            fn_8014E80C(1);
            lbl_8063D578->_0c4 = 0xa;
            lbl_8063D578->_d30.b25 = 0;
            break;
        case 0xa:
            if (fn_80253DD0(lbl_8063D578->_080[1]) == 3) {
                fn_800598F8(0, 0);
                fn_800599C8(1, 0, 0, 2, 3, 0);
                fn_800599C8(2, 0, 1, 0, 3, 0);
                fn_800599C8(3, 2, 1, 0, 0, 0);
                lbl_8063D578->_0c4 = 0xb;
            }
            break;
        case 0xb: {
            u32 input = fn_80059A6C(0x28, lbl_8063D578->_d43, 0, 1);
            if (input != 0) {
                lbl_8063D578->_0d4 = (u16)input;
                if (input & 0x80000000) {
                    int sound = 0;
                    switch (lbl_8063D578->_0d4) {
                        case 1:
                            fn_8014E94C(1, 2);
                            lbl_8063D578->_0c4 = 0xc;
                            sound = 1;
                            lbl_8063D578->_0d4 = 1;
                            lbl_8063D578->_d43 = 1;
                            break;
                        case 2:
                            fn_8014E94C(1, 3);
                            lbl_8063D578->_0c4 = 0xc;
                            sound = 1;
                            lbl_8063D578->_0d4 = 2;
                            lbl_8063D578->_d43 = 2;
                            break;
                        case 3:
                            fn_8014E94C(1, 8);
                            lbl_8063D578->_0c4 = 0xc;
                            sound = 1;
                            lbl_8063D578->_0d4 = 3;
                            break;
                    }
                    if (sound != 0) {
                        fn_8005A4CC(sound);
                    }
                } else {
                    switch (input) {
                        case 1:
                            fn_8014E94C(1, 0);
                            lbl_8063D578->_0d4 = 1;
                            break;
                        case 2:
                            fn_8014E94C(1, 1);
                            lbl_8063D578->_0d4 = 2;
                            break;
                        case 3:
                            fn_8014E94C(1, 7);
                            lbl_8063D578->_0d4 = 3;
                            break;
                    }
                }
            }
            break;
        }
        case 0xc:
            if (fn_80253DD0(lbl_8063D578->_080[1]) == 3) {
                if (lbl_8063D578->_0d4 == 2) {
                    fn_8014EAD0();
                    if (lbl_8063D578->_0fc == 0) {
                        fn_8014E94C(1, 4);
                        lbl_8063D578->_d6c = 0x5148;
                        lbl_8063D578->_d6e = 0xd;
                        lbl_8063D578->_0c4 = 0xcb;
                        break;
                    }
                }
                fn_8014E94C(1, 5);
                fn_8014E80C(0);
                if (lbl_8063D578->_0d4 == 3) {
                    if (fn_80164EA8() != 0 && fn_8015E610() != 0) {
                        lbl_8063D578->_0c4 = 0xad;
                        fn_800097F0();
                        fn_8015E634(6, 1);
                    } else {
                        fn_80162FD4();
                        lbl_8063D578->_d30.b28 = 0;
                        lbl_8063D578->_0c4 = 0xf;
                    }
                } else {
                    fn_80056274();
                    lbl_8063D578->_0c4 = 0xe;
                }
            }
            break;
        case 0xd:
            fn_8014E94C(1, 1);
            lbl_8063D578->_0c4 = 0xb;
            break;
        case 0xf:
            if (!Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_802644DC()) {
                fn_80057FB4(3);
                lbl_8063F640->fn_802267A8(0x834);
            }
            break;
        case 0xe:
            if (fn_80253DD0(lbl_8063D578->_080[1]) == 3) {
                fn_8014E964(1, 0);
                switch (lbl_8063D578->_0d4) {
                    case 1: lbl_8063D578->_0c4 = 0x15; break;
                    case 2: lbl_8063D578->_0c4 = 0x50; break;
                    case 3: break;
                }
                if (lbl_8063D578->_0d4 == 1) {
                    if (lbl_8063D578->_d45 == 1) {
                        fn_8011DBF0(2, 3, 0xe, 0x3f2, 6, 2);
                    } else {
                        fn_8011DBF0(1, 3, 0xe, 0x3f2, 6, 2);
                    }
                    lbl_8063D578->_d28->_009a = 2;
                    lbl_8063D578->_d28->_0004_31_28 = 1;
                    fn_8011DDA8(1);
                } else {
                    fn_8011DBF0(1, 3, 0xe, 0x3f2, 6, 2);
                    lbl_8063D578->_d28->_0004_31_28 = 0;
                    lbl_8063D578->_d28->_009a = 1;
                    fn_8011DDA8(0);
                }
                if (lbl_8063D578->_0d4 != 3 && fn_800E5224(8, -1) == 0x3c) {
                    lbl_8063D578->_0c4 = 0x10;
                }
            }
            break;
        case 0x10:
            if (fn_800562F8() != 0) {
                fn_800562BC();
                lbl_8063D578->_0c4 = 0x11;
                lbl_8063D578->_d42 = 0xa;
                fn_8000B170(0x25f, 0, 1.0f);
                fn_8014E964(0x1b, 1);
                fn_8014E94C(0x1b, 4);
            }
            break;
        case 0x11:
            if (fn_800562F8() != 0) {
                lbl_8063D578->_0c4 = 0x12;
                fn_800598F8(0, 0);
                fn_8014E94C(0x1b, 0);
            }
            break;
        case 0x12:
            if (fn_80059A6C(0x4000000, 0, 0, 1) != 0) {
                fn_8005A4CC(1);
                fn_8014E94C(0x1b, 1);
                lbl_8063D578->_0c4 = 0x13;
            }
            break;
        case 0x13:
            if (fn_80253DD0(lbl_8063D578->_080[27]) == 3) {
                fn_80056274();
                lbl_8063D578->_0c4 = 0x14;
            }
            break;
        case 0x14:
            if (fn_800562F8() != 0) {
                fn_8014E964(0x1b, 0);
                if (lbl_8063D578->_0d4 == 1) {
                    lbl_8063D578->_0c4 = 0x15;
                } else {
                    lbl_8063D578->_0c4 = 0x50;
                }
            }
            break;
        case 0x15:
            fn_80162940(0x268, 0, 1);
            if (fn_800562F8() != 0) {
                lbl_8063D578->_d30.b21 = 1;
                fn_8012F0D8(1);
                lbl_8063D578->_d30.b27 = 1;
                lbl_8063D578->_0c4 = 0x16;
            }
            break;
        case 0x16:
            lbl_8063D578->_0d4 = fn_8012F684(1);
            if (lbl_8063D578->_0d4 != 0) {
                fn_8011F050();
                lbl_8063D578->_d30.b21 = 0;
                lbl_8063D578->_d30.b27 = 0;
                fn_800562BC();
                lbl_8063D578->_0c4 = 0x17;
            }
            break;
        case 0x17:
            if (fn_800562F8() != 0) {
                if (lbl_8063D578->_0d4 == 1) {
                    lbl_8063D578->_0c4 = 0x18;
                    lbl_8063D578->_d2c = lbl_8063D578->_d28->_0010;
                } else {
                    lbl_8063D578->_0c4 = 9;
                }
            }
            break;
        case 0x18:
            lbl_8063D578->_0d0 = 2;
            fn_8014E964(0x11, 1);
            fn_8014E94C(0x11, 8);
            fn_8014E80C(1);
            fn_8014E8AC(1);
            lbl_8063D578->_0c4 = 0x19;
            lbl_8063D578->_0d4 = lbl_8063D578->_d44;
            break;
        case 0x19:
            if (fn_80253DD0(lbl_8063D578->_080[17]) == 3) {
                lbl_8063D578->_0c4 = 0x1a;
                fn_800598F8(0, 0);
                fn_800599C8(2, 0, 0, 0, 3, 0);
                fn_800599C8(3, 2, 0, 0, 0x63, 0);
                fn_800599C8(0x63, 3, 3, 0, 0, 0);
            }
            break;
        case 0x1a: {
            u32 input = fn_80059A6C(0x29, (u8)lbl_8063D578->_0d4, 0, 1);
            if (input != 0) {
                lbl_8063D578->_0d4 = (u16)input;
                if (input & 0x80000000) {
                    int sound = 0;
                    switch (lbl_8063D578->_0d4) {
                        case 2:
                            fn_8014E94C(0x11, 4);
                            fn_8014E94C(0x1f, 2);
                            lbl_8063D578->_0c4 = 0x1b;
                            sound = 1;
                            lbl_8063D578->_d44 = 2;
                            break;
                        case 3:
                            fn_8014E94C(0x11, 5);
                            fn_8014E94C(0x1f, 2);
                            lbl_8063D578->_0c4 = 0x1b;
                            sound = 1;
                            lbl_8063D578->_d44 = 3;
                            break;
                        case 0x63:
                        case 0xffff:
                            fn_8014E94C(0x11, 6);
                            fn_8014E94C(0x1f, 1);
                            lbl_8063D578->_0c4 = 0x1b;
                            sound = 2;
                            lbl_8063D578->_0d4 = 0x63;
                            break;
                    }
                    if (sound != 0) {
                        fn_8005A4CC(sound);
                    }
                } else {
                    switch (input) {
                        case 1:
                            fn_8014E94C(0x11, 0);
                            fn_8014E94C(0x1f, 2);
                            lbl_8063D578->_0d4 = 1;
                            break;
                        case 2:
                            fn_8014E94C(0x11, 1);
                            fn_8014E94C(0x1f, 2);
                            lbl_8063D578->_0d4 = 2;
                            break;
                        case 3:
                            fn_8014E94C(0x11, 2);
                            fn_8014E94C(0x1f, 2);
                            lbl_8063D578->_0d4 = 3;
                            break;
                        case 0x63:
                            fn_8014E94C(0x11, 6);
                            fn_8014E94C(0x1f, 0);
                            lbl_8063D578->_0d4 = 0x63;
                            break;
                    }
                }
            }
            break;
        }
        case 0x1b:
            if (lbl_8063D578->_0d4 == 0x63) {
                if (fn_80253DD0(lbl_8063D578->_080[31]) == 3) {
                    lbl_8063D578->_0c4 = 0x1c;
                }
            } else {
                if (fn_80253DD0(lbl_8063D578->_080[17]) == 3) {
                    lbl_8063D578->_0c4 = 0x1c;
                }
            }
            if (lbl_8063D578->_0c4 == 0x1c) {
                fn_8014E94C(0x11, 7);
                if (lbl_8063D578->_0d4 != 2) {
                    fn_8014E8AC(0);
                    fn_8014E80C(0);
                }
            }
            break;
        case 0x1c:
            if (fn_80253DD0(lbl_8063D578->_080[17]) == 3) {
                fn_8014E964(0x11, 0);
                switch (lbl_8063D578->_0d4) {
                    case 0x63: lbl_8063D578->_0c4 = 0x15; break;
                    case 2:    lbl_8063D578->_0c4 = 0x1d; break;
                    case 3:
                        if (lbl_8063D578->_d28->_6c0c[15]._545_4) {
                            lbl_8063D578->_d86 = 6;
                            lbl_8063D578->_0c4 = 0x22;
                        } else {
                            lbl_8063D578->_d86 = 5;
                            lbl_8063D578->_0c4 = 0x27;
                        }
                        break;
                }
            }
            break;
        case 0x1d:
            lbl_8063D578->_0d0 = 3;
            fn_8014E964(0x12, 1);
            fn_8014E94C(0x12, 6);
            lbl_8063D578->_0c4 = 0x1e;
            lbl_8063D578->_0d4 = lbl_8063D578->_d45;
            memset(&lbl_8063D578->_d28->_6c0c[15], 0, 0x6ec);
            break;
        case 0x1e:
            if (fn_80253DD0(lbl_8063D578->_080[18]) == 3) {
                lbl_8063D578->_0c4 = 0x1f;
                fn_800598F8(0, 0);
                fn_800599C8(1, 0, 0, 2, 0x63, 0);
                fn_800599C8(2, 0, 1, 0, 0x63, 0);
                fn_800599C8(0x63, 2, 1, 0, 0, 0);
            }
            break;
        case 0x1f: {
            u32 input = fn_80059A6C(0x29, (u8)lbl_8063D578->_0d4, 0, 1);
            if (input != 0) {
                lbl_8063D578->_0d4 = (u16)input;
                if (input & 0x80000000) {
                    int sound = 0;
                    switch (lbl_8063D578->_0d4) {
                        case 1:
                            fn_8014E94C(0x12, 2);
                            fn_8014E94C(0x1f, 2);
                            lbl_8063D578->_0c4 = 0x20;
                            sound = 1;
                            lbl_8063D578->_d45 = 1;
                            break;
                        case 2:
                            fn_8014E94C(0x12, 3);
                            fn_8014E94C(0x1f, 2);
                            lbl_8063D578->_0c4 = 0x20;
                            sound = 1;
                            lbl_8063D578->_d45 = 2;
                            break;
                        case 0x63:
                        case 0xffff:
                            fn_8014E94C(0x12, 4);
                            fn_8014E94C(0x1f, 1);
                            lbl_8063D578->_0c4 = 0x20;
                            sound = 2;
                            lbl_8063D578->_0d4 = 0x63;
                            break;
                    }
                    if (sound != 0) {
                        fn_8005A4CC(sound);
                    }
                } else {
                    switch (input) {
                        case 1:
                            fn_8014E94C(0x12, 0);
                            fn_8014E94C(0x1f, 2);
                            lbl_8063D578->_0d4 = 1;
                            break;
                        case 2:
                            fn_8014E94C(0x12, 1);
                            fn_8014E94C(0x1f, 2);
                            lbl_8063D578->_0d4 = 2;
                            break;
                        case 0x63:
                            fn_8014E94C(0x12, 4);
                            fn_8014E94C(0x1f, 0);
                            lbl_8063D578->_0d4 = 0x63;
                            break;
                    }
                }
            }
            break;
        }
        case 0x20:
            if (lbl_8063D578->_0d4 == 0x63) {
                if (fn_80253DD0(lbl_8063D578->_080[31]) == 3) {
                    lbl_8063D578->_0c4 = 0x21;
                }
            } else {
                if (fn_80253DD0(lbl_8063D578->_080[18]) == 3) {
                    lbl_8063D578->_0c4 = 0x21;
                }
            }
            if (lbl_8063D578->_0c4 == 0x21) {
                fn_8014E94C(0x12, 5);
            }
            break;
        case 0x21:
            if (fn_80253DD0(lbl_8063D578->_080[18]) == 3) {
                fn_8014E964(0x12, 0);
                switch (lbl_8063D578->_d45) {
                    case 1: lbl_8063D578->_d28->_0008 = 2; break;
                    case 2: lbl_8063D578->_d28->_0008 = 1; break;
                }
                lbl_8063D578->_d44 = 3;
                lbl_8063D578->_0c4 = 0x18;
            }
            break;
        case 0x22:
            fn_8011C99C(1, &lbl_8063D578->_d28->_6c0c[15]);
            fn_800E64E0();
            fn_800E69A4(0, 0, 1, 0);
            lbl_8063D578->_d30.b20 = 1;
            lbl_8063D578->_0d0 = 6;
            fn_8014E964(2, 1);
            fn_8014E94C(2, 6);
            fn_8014E8AC(1);
            fn_8014E80C(1);
            lbl_8063D578->_0c4 = 0x23;
            break;
        case 0x23:
            if (fn_80253DD0(lbl_8063D578->_080[2]) == 3) {
                fn_800598F8(0, 0);
                fn_800599C0(0x63);
                fn_800599C8(1, 0, 0, 2, 0x63, 0);
                fn_800599C8(2, 0, 1, 0, 0x63, 0);
                fn_800599C8(0x63, 2, 1, 0, 0, 0);
                lbl_8063D578->_0c4 = 0x24;
            }
            break;
        case 0x24: {
            u32 input = fn_80059A6C(1, 1, 0, 1);
            if (input != 0) {
                lbl_8063D578->_0d4 = (u16)input;
                if (input & 0x80000000) {
                    switch (lbl_8063D578->_0d4) {
                        case 1:
                            fn_8014E94C(2, 2);
                            fn_8014E94C(0x1f, 2);
                            lbl_8063D578->_0c4 = 0x25;
                            lbl_8063D578->_0d4 = 1;
                            break;
                        case 2:
                            fn_8014E94C(2, 3);
                            fn_8014E94C(0x1f, 2);
                            lbl_8063D578->_0c4 = 0x25;
                            lbl_8063D578->_0d4 = 2;
                            break;
                        case 0x63:
                        case 0xffff:
                            fn_8014E94C(2, 4);
                            fn_8014E94C(0x1f, 1);
                            lbl_8063D578->_0c4 = 0x25;
                            lbl_8063D578->_0d4 = 0x63;
                            break;
                    }
                } else {
                    switch (input) {
                        case 1:
                            fn_8014E94C(2, 0);
                            fn_8014E94C(0x1f, 2);
                            break;
                        case 2:
                            fn_8014E94C(2, 1);
                            fn_8014E94C(0x1f, 2);
                            break;
                        case 0x63:
                            fn_8014E94C(2, 4);
                            fn_8014E94C(0x1f, 0);
                            break;
                    }
                }
            }
            break;
        }
        case 0x25:
            if (lbl_8063D578->_0d4 == 0x63) {
                if (fn_80253DD0(lbl_8063D578->_080[31]) == 3) {
                    lbl_8063D578->_0c4 = 0x26;
                }
            } else {
                if (fn_80253DD0(lbl_8063D578->_080[2]) == 3) {
                    lbl_8063D578->_0c4 = 0x26;
                }
            }
            if (lbl_8063D578->_0c4 == 0x26) {
                fn_8014E94C(2, 5);
                fn_8014E8AC(0);
                fn_8014E80C(0);
            }
            break;
        case 0x26:
            if (fn_80253DD0(lbl_8063D578->_080[2]) == 3) {
                fn_8014E964(2, 0);
                fn_800E7044();
                lbl_8063D578->_d30.b20 = 0;
                switch (lbl_8063D578->_0d4) {
                    case 1:  lbl_8063D578->_0c4 = 0x2c; break;
                    case 2:  lbl_8063D578->_0c4 = 0x27; break;
                    default: lbl_8063D578->_0c4 = 0x18; break;
                }
            }
            break;
        case 0x27:
            fn_80056274();
            fn_80056458(1);
            lbl_8063D578->_0c4 = 0x28;
            break;
        case 0x28:
            if (fn_800562F8() != 0) {
                fn_80057FB4(3);
                fn_80162940(0x25e, lbl_8063D578->_d86, 1);
                if (fn_800E5224(7, -1) == 0) {
                    fn_80162940(0x18, 2, 1);
                } else {
                    fn_80162940(0x18, 1, 1);
                }
                fn_800E6228(2, 0, 0, 1);
            }
            break;
        case 0x29:
            lbl_8063D578->_d28->_6c0c[15] = *fn_800E5AD0(fn_800E64BC(0));
            lbl_8063D578->_0c4 = 0x2a;
            break;
        case 0x2a:
            fn_8011C99C(1, &lbl_8063D578->_d28->_6c0c[15]);
            lbl_8063D578->_0c4 = 0x2b;
            break;
        case 0x2b: lbl_8063D578->_0c4 = 0x2c; break;
        case 0x2c:
            fn_8000B170(0x25f, 0, 1.0f);
            lbl_8063D578->_d41 = 2;
            fn_8014E964(0x1a, 1);
            fn_8014E94C(0x1a, 6);
            lbl_8063D578->_0c4 = 0x2d;
            break;
        case 0x2d:
            if (fn_80253DD0(lbl_8063D578->_080[26]) == 3) {
                lbl_8063D578->_0c4 = 0x2e;
                fn_800598F8(0, 0);
                fn_800599C8(1, 0, 0, 2, 0, 0);
                fn_800599C8(2, 0, 1, 0, 0, 0);
            }
            break;
        case 0x2e: {
            u32 input = fn_80059A6C(0, 1, 0, 1);
            if (input != 0) {
                lbl_8063D578->_0d4 = (u16)input;
                if (input & 0x80000000) {
                    switch (lbl_8063D578->_0d4) {
                        case 1:
                            fn_8014E94C(0x1a, 2);
                            lbl_8063D578->_0c4 = 0x2f;
                            break;
                        case 2:
                            fn_8014E94C(0x1a, 3);
                            lbl_8063D578->_0c4 = 0x2f;
                            break;
                    }
                } else {
                    switch (input) {
                        case 1: fn_8014E94C(0x1a, 0); break;
                        case 2: fn_8014E94C(0x1a, 1); break;
                    }
                }
            }
            break;
        }
        case 0x2f:
            if (fn_80253DD0(lbl_8063D578->_080[26]) == 3) {
                fn_8014E94C(0x1a, 5);
                lbl_8063D578->_0c4 = 0x30;
            }
            break;
        case 0x30:
            if (fn_80253DD0(lbl_8063D578->_080[26]) == 3) {
                fn_8014E964(0x1a, 0);
                switch (lbl_8063D578->_0d4) {
                    case 1: {
                        u8 i;
                        u16 text[0x10];
                        u16 name[0x10];
                        fn_80162210(&lbl_8063D578->_d28->_6c0c[15]);
                        fn_8011C99C(1, &lbl_8063D578->_d28->_6c0c[15]);
                        lbl_8063D578->_d28->_0010 = lbl_8063D578->_d2c;
                        lbl_8063D578->_d28->_6c0c[13] = lbl_8063D578->_d28->_6c0c[15];
                        lbl_8063D578->_d28->_6c0c[13]._000._01e = 0xff;
                        memset(text, 0, sizeof(text));
                        fn_802503D8(0x5316, text);
                        fn_80176EB4(name, text, 0x10);
                        for (i = 0; i < 6; i++) {
                            BoxPokemon_SetValue(lbl_8063D578->_d28->_6c0c[13]._1fc[i].boxMon(), MON_DATA_OT_NAME, name);
                        }
                        fn_8014FC00(&lbl_8063D578->_d28->_6c0c[13]);
                        lbl_8063D578->_d28->_6c0c[13]._6e5 = lbl_8063D57C[fn_80058BA4()];
                        fn_8016894C(&lbl_8063D578->_d28->_6c0c[13]);
                        fn_80168AF4(lbl_8063D578->_d28->_0010);
                        lbl_8063D578->_dda[0] = 1;
                        lbl_8063D578->_0c4 = 0x36;
                        break;
                    }
                    case 2: lbl_8063D578->_0c4 = 0x22; break;
                }
            }
            break;
        case 0x36:
            lbl_8063D578->_d42 = 2;
            fn_8014E9C8();
            fn_8014E964(0x1b, 1);
            fn_8014E94C(0x1b, 4);
            lbl_8063D578->_0c4 = 0x37;
            break;
        case 0x37:
            if (fn_80253DD0(lbl_8063D578->_080[27]) == 3) {
                lbl_8063D578->_0c4 = 0x38;
                fn_800598F8(0, 0);
                fn_8014E94C(0x1b, 0);
            }
            break;
        case 0x38:
            if (fn_80059A6C(0x4000000, 0, 0, 1) != 0) {
                fn_8005A4CC(1);
                fn_8014E94C(0x1b, 1);
                lbl_8063D578->_0c4 = 0x39;
            }
            break;
        case 0x39:
            if (fn_80253DD0(lbl_8063D578->_080[27]) == 3) {
                lbl_8063D578->_0c4 = 0x3a;
            }
            break;
        case 0x3a:
            fn_8014E964(0x1b, 0);
            lbl_8063D578->_0c4 = 0x45;
            break;
        case 0x3b:
            lbl_8063D578->_d42 = 3;
            lbl_8063D578->_d38 = fn_8015F7A0();
            lbl_8063D578->_0c4 = 0x3c;
            fn_8014E9C8();
            fn_8014E964(0x1b, 1);
            fn_8014E94C(0x1b, 4);
            break;
        case 0x3c:
            if (fn_8015F7A0() - lbl_8063D578->_d38 >= 3.0) {
                lbl_8063D578->_0c4 = 0x99;
            }
            break;
        case 0x40:
            lbl_8063D578->_d42 = 5;
            fn_8014E9C8();
            fn_8014E964(0x1b, 1);
            fn_8014E94C(0x1b, 4);
            lbl_8063D578->_0c4 = 0x4c;
            break;
        case 0x45:
            fn_800563E0(1);
            lbl_8063D578->_d42 = 0;
            lbl_8063D578->_0d0 = 5;
            fn_8014E964(0x1c, 1);
            fn_8014E94C(0x1c, 6);
            fn_8014E80C(1);
            lbl_8063D578->_0c4 = 0x46;
            break;
        case 0x46:
            if (fn_80253DD0(lbl_8063D578->_080[28]) == 3) {
                fn_800598F8(0, 0);
                fn_800599C8(1, 0, 0, 2, 0, 0);
                fn_800599C8(2, 0, 1, 0, 0, 0);
                lbl_8063D578->_0c4 = 0x47;
            }
            break;
        case 0x47: {
            u32 input = fn_80059A6C(0, 2, 0, 1);
            if (input != 0) {
                lbl_8063D578->_0d4 = (u16)input;
                if (input & 0x80000000) {
                    switch (lbl_8063D578->_0d4) {
                        case 1:
                            lbl_8063D578->_efd = 1;
                            fn_8016532C();
                            lbl_8063D578->_0c6 = 0;
                            fn_8014E94C(0x1c, 2);
                            lbl_8063D578->_0c4 = 0x49;
                            lbl_8063D578->_0d4 = 1;
                            fn_800599C8(1, 0, 0, 0, 0, 0);
                            fn_800599C8(2, 0, 0, 0, 0, 0);
                            break;
                        case 2:
                            fn_8014E94C(0x1c, 3);
                            lbl_8063D578->_0c4 = 0x48;
                            lbl_8063D578->_0d4 = 2;
                            break;
                    }
                } else {
                    switch (input) {
                        case 1: fn_8014E94C(0x1c, 0); break;
                        case 2: fn_8014E94C(0x1c, 1); break;
                    }
                }
            }
            break;
        }
        case 0x49:
            if (fn_80165258() == 0) {
                lbl_8063D578->_efd = 0;
            }
            break;
        case 0x48:
            if (fn_80253DD0(lbl_8063D578->_080[28]) == 3) {
                fn_8014E80C(0);
                fn_8014E94C(0x1c, 5);
                lbl_8063D578->_0c4 = 0x4a;
            }
            break;
        case 0x4a:
            if (fn_80253DD0(lbl_8063D578->_080[28]) == 3) {
                fn_8014E964(0x1c, 0);
                if (lbl_8063D578->_0d4 == 1) {
                    lbl_8063D578->_0c4 = 0x4b;
                } else {
                    lbl_8063D578->_0c4 = 0x36;
                    fn_800563E0(0);
                }
            }
            break;
        case 0x4b:
            lbl_8063D578->_d42 = 4;
            fn_8014E9C8();
            fn_8014E964(0x1b, 1);
            fn_8014E94C(0x1b, 4);
            lbl_8063D578->_0c4 = 0x4c;
            break;
        case 0x4c:
            if (fn_80253DD0(lbl_8063D578->_080[27]) == 3) {
                lbl_8063D578->_0c4 = 0x4d;
                fn_800598F8(0, 0);
                fn_8014E94C(0x1b, 0);
            }
            break;
        case 0x4d:
            if (fn_80059A6C(0x4000000, 0, 0, 1) != 0) {
                fn_8005A4CC(1);
                fn_8014E94C(0x1b, 1);
                lbl_8063D578->_0c4 = 0x4e;
            }
            break;
        case 0x4e:
            if (fn_80253DD0(lbl_8063D578->_080[27]) == 3) {
                fn_8014E94C(0x1b, 3);
                lbl_8063D578->_0c4 = 0x4f;
            }
            break;
        case 0x4f:
            if (fn_80253DD0(lbl_8063D578->_080[27]) == 3) {
                fn_8014E964(0x1b, 0);
                lbl_8063D578->_0c4 = 0x22;
                lbl_8063D578->_0c6 = 5;
                lbl_8063D578->_dda[0] = 0;
                lbl_8063D578->_0c4 = 9;
            }
            break;
        case 0x50:
            fn_80162940(0x268, 1, 1);
            lbl_8063D578->_0d0 = 7;
            fn_8014EBFC(0);
            fn_8014E9C8();
            fn_80056230();
            fn_8014E80C(1);
            fn_8014E8AC(1);
            fn_8014E964(7, 1);
            fn_8014E94C(7, 0xc);
            if (fn_8014E980(8) == 0) {
                fn_8014E964(8, 1);
                fn_8014E94C(8, 4);
            }
            if (fn_8014E980(0x19) == 0) {
                fn_8014E964(0x19, 1);
                fn_8014E94C(0x19, 6);
            }
            lbl_8063D578->_0c4 = 0x51;
            lbl_8063D578->_d49 = 0xff;
            break;
        case 0x51:
            fn_8014EBFC(1);
            lbl_8063D578->_d30.b24_23 = 0;
            if (lbl_8063D578->_d49 == 0xff) {
                lbl_8063D578->_102 = 5;
                lbl_8063D578->_0fa = 0;
                lbl_8063D578->_0f8 = 0;
            } else {
                lbl_8063D578->_0f8 = lbl_8063D578->_d49;
                lbl_8063D578->_0fa = lbl_8063D578->_d49;
                if (lbl_8063D578->_0f8 + 4 >= lbl_8063D578->_0fc) {
                    if (lbl_8063D578->_0fc - 4 >= 0) {
                        lbl_8063D578->_0fa = lbl_8063D578->_0f8 = lbl_8063D578->_0fc - 4;
                    } else {
                        lbl_8063D578->_0f8 = 0;
                        lbl_8063D578->_0fa = 0;
                    }
                }
                if (lbl_8063D578->_0f8 != 0) {
                    lbl_8063D578->_102 = lbl_8063D578->_d49 - lbl_8063D578->_0f8;
                } else {
                    lbl_8063D578->_102 = lbl_8063D578->_d49;
                }
                lbl_8063D578->_102 = lbl_8063D578->_102 + 1;
            }
            if (fn_80253DD0(lbl_8063D578->_080[7]) == 3) {
                lbl_8063D578->_0c4 = 0x52;
                fn_800598F8(0, 0);
                fn_800599C0(0x63);
                fn_800599C8(1, 0, 0, 7, 2, 0);
                fn_800599C8(2, 1, 0, 7, 3, 0);
                fn_800599C8(3, 2, 0, 8, 4, 0);
                fn_800599C8(4, 3, 0, 8, 5, 0);
                fn_800599C8(5, 4, 0, 0x63, 0, 0);
                fn_800599C8(7, 1, 2, 0, 8, 0);
                fn_800599C8(8, 7, 4, 0, 0x63, 0);
                fn_800599C8(0x63, 8, 5, 0, 0, 0);
                lbl_8063D578->_d30.b30 = 0;
            }
            break;
        case 0x52: {
            fn_8014EBFC(1);
            u32 input = fn_80059A6C(0x3f, (u8)lbl_8063D578->_102, 0, 1);
            if (input != 0) {
                lbl_8063D578->_0d4 = (u16)input;
                if (input & 0x80000000) {
                    int sound = 0;
                    switch (lbl_8063D578->_0d4) {
                        case 1:
                            if (lbl_8063D578->_0fc >= 1) {
                                fn_8014E94C(7, 1);
                                fn_8014E94C(8, 2);
                                fn_8014E94C(0x19, 4);
                                fn_8014E94C(0x1f, 2);
                                lbl_8063D578->_0c4 = 0x54;
                                sound = 1;
                                lbl_8063D578->_d49 = lbl_8063D578->_0f8;
                            }
                            break;
                        case 2:
                            if (lbl_8063D578->_0fc >= 2) {
                                fn_8014E94C(7, 3);
                                fn_8014E94C(8, 2);
                                fn_8014E94C(0x19, 4);
                                fn_8014E94C(0x1f, 2);
                                lbl_8063D578->_0c4 = 0x54;
                                sound = 1;
                                lbl_8063D578->_d49 = lbl_8063D578->_0f8 + 1;
                            }
                            break;
                        case 3:
                            if (lbl_8063D578->_0fc >= 3) {
                                fn_8014E94C(7, 5);
                                fn_8014E94C(8, 2);
                                fn_8014E94C(0x19, 4);
                                fn_8014E94C(0x1f, 2);
                                lbl_8063D578->_0c4 = 0x54;
                                sound = 1;
                                lbl_8063D578->_d49 = lbl_8063D578->_0f8 + 2;
                            }
                            break;
                        case 4:
                            if (lbl_8063D578->_0fc >= 4) {
                                fn_8014E94C(7, 7);
                                fn_8014E94C(8, 2);
                                fn_8014E94C(0x19, 4);
                                fn_8014E94C(0x1f, 2);
                                lbl_8063D578->_0c4 = 0x54;
                                sound = 1;
                                lbl_8063D578->_d49 = lbl_8063D578->_0f8 + 3;
                            }
                            break;
                        case 5:
                            fn_8014E94C(7, 0xa);
                            fn_8014E94C(8, 1);
                            fn_8014E94C(0x19, 4);
                            fn_8014E94C(0x1f, 2);
                            lbl_8063D578->_0c4 = 0x54;
                            sound = 1;
                            break;
                        case 7:
                            if (lbl_8063D578->_0f8 != 0) {
                                fn_8014E94C(7, 8);
                                fn_8014E94C(8, 2);
                                fn_8014E94C(0x19, 4);
                                fn_8014E94C(0x1f, 2);
                                lbl_8063D578->_0c4 = 0x53;
                                fn_8000B170(0x223, 0, 1.0f);
                            } else {
                                fn_8000B170(0x222, 0, 1.0f);
                            }
                            break;
                        case 8:
                            if (lbl_8063D578->_0f8 + 4 < lbl_8063D578->_0fc) {
                                fn_8014E94C(7, 9);
                                fn_8014E94C(8, 2);
                                fn_8014E94C(0x19, 4);
                                fn_8014E94C(0x1f, 2);
                                lbl_8063D578->_0c4 = 0x53;
                                lbl_8063D578->_0fa = lbl_8063D578->_0f8 + 1;
                                lbl_8063D578->_100 = 9;
                                fn_8000B170(0x223, 0, 1.0f);
                            } else {
                                fn_8000B170(0x222, 0, 1.0f);
                            }
                            break;
                        case 0x63:
                        case 0xffff:
                            fn_8014E94C(7, 0xa);
                            fn_8014E94C(8, 2);
                            fn_8014E94C(0x19, 4);
                            fn_8014E94C(0x1f, 1);
                            lbl_8063D578->_0c4 = 0x54;
                            sound = 2;
                            lbl_8063D578->_0d4 = 0x63;
                            break;
                    }
                    if (sound != 0) {
                        fn_8005A4CC(sound);
                    }
                } else {
                    int sound = 0;
                    switch (input) {
                        case 1:
                            fn_8014E94C(7, 0);
                            fn_8014E94C(8, 2);
                            fn_8014E94C(0x19, 4);
                            fn_8014E94C(0x1f, 2);
                            sound = 3;
                            break;
                        case 2:
                            fn_8014E94C(7, 2);
                            fn_8014E94C(8, 2);
                            fn_8014E94C(0x19, 4);
                            fn_8014E94C(0x1f, 2);
                            sound = 3;
                            break;
                        case 3:
                            fn_8014E94C(7, 4);
                            fn_8014E94C(8, 2);
                            fn_8014E94C(0x19, 4);
                            fn_8014E94C(0x1f, 2);
                            sound = 3;
                            break;
                        case 4:
                            fn_8014E94C(7, 6);
                            fn_8014E94C(8, 2);
                            fn_8014E94C(0x19, 4);
                            fn_8014E94C(0x1f, 2);
                            sound = 3;
                            break;
                        case 5:
                            fn_8014E94C(7, 0xa);
                            fn_8014E94C(8, 0);
                            fn_8014E94C(0x19, 4);
                            fn_8014E94C(0x1f, 2);
                            sound = 3;
                            break;
                        case 7:
                            fn_8014E94C(7, 0xa);
                            fn_8014E94C(8, 2);
                            fn_8014E94C(0x19, 0);
                            fn_8014E94C(0x1f, 2);
                            sound = 3;
                            break;
                        case 8:
                            fn_8014E94C(7, 0xa);
                            fn_8014E94C(8, 2);
                            fn_8014E94C(0x19, 1);
                            fn_8014E94C(0x1f, 2);
                            sound = 3;
                            break;
                        case 0x63:
                            fn_8014E94C(7, 0xa);
                            fn_8014E94C(8, 2);
                            fn_8014E94C(0x19, 4);
                            fn_8014E94C(0x1f, 0);
                            sound = 3;
                            break;
                    }
                    if (sound != 0) {
                        if (lbl_8063D578->_d30.b30) {
                            fn_8005A4CC(sound);
                        } else {
                            lbl_8063D578->_d30.b30 = 1;
                        }
                    }
                }
            }
            break;
        }
        case 0x53:
            if (fn_80253DD0(lbl_8063D578->_080[7]) == 3) {
                fn_80253DB0(lbl_8063D578->_080[7], 0xa, 0);
                switch (lbl_8063D578->_0d4) {
                    case 7:
                        fn_8014E94C(0x19, 0);
                        lbl_8063D578->_0fa = lbl_8063D578->_0f8 - 1;
                        lbl_8063D578->_100 = 0xa;
                        break;
                    case 8: fn_8014E94C(0x19, 1); break;
                }
                lbl_8063D578->_0c4 = 0x52;
            }
            break;
        case 0x54:
            fn_8014EBFC(1);
            switch (lbl_8063D578->_0d4) {
                case 5:
                    if (fn_80253DD0(lbl_8063D578->_080[8]) == 3) {
                        lbl_8063D578->_0c4 = 0x55;
                        fn_8014E80C(0);
                        fn_8014E8AC(0);
                        fn_8014E94C(7, 0xb);
                        fn_8014E94C(8, 3);
                        fn_8014E94C(0x19, 5);
                    }
                    break;
                case 0x63:
                    if (fn_80253DD0(lbl_8063D578->_080[31]) == 3) {
                        lbl_8063D578->_0c4 = 0x55;
                        fn_8014E80C(0);
                        fn_8014E8AC(0);
                        fn_8014E94C(7, 0xb);
                        fn_8014E94C(8, 3);
                        fn_8014E94C(0x19, 5);
                    }
                    break;
                default:
                    if (fn_80253DD0(lbl_8063D578->_080[7]) == 3) {
                        lbl_8063D578->_0c4 = 0x55;
                        fn_8014E94C(7, 0xb);
                    }
                    break;
            }
            break;
        case 0x55:
            fn_8014EBFC(1);
            if (fn_80253DD0(lbl_8063D578->_080[7]) == 3) {
                lbl_8063D578->_0c4 = 0x56;
                fn_8014E964(7, 0);
                if (lbl_8063D578->_0d4 == 5 || lbl_8063D578->_0d4 == 0x63) {
                    fn_8014E964(8, 0);
                    fn_8014E964(0x19, 0);
                }
            }
            break;
        case 0x56:
            switch (lbl_8063D578->_0d4) {
                case 5:
                    if (lbl_8063D578->_d30.b25) {
                        lbl_8063D578->_0c4 = 0x57;
                    } else {
                        lbl_8063D578->_d30.b15 = 0;
                        lbl_8063D578->_0c4 = 0x6c;
                        memset(&lbl_8063D578->_d28->_6c0c[14], 0, 0x6ec);
                        lbl_8063D578->_d28->_0004_31_28 = 0;
                        lbl_8063D578->_d28->_009a = 1;
                        fn_8011DDA8(0);
                        fn_80056274();
                    }
                    break;
                case 0x63:
                    lbl_8063D578->_0c4 = 9;
                    lbl_8063D578->_0c6 = 5;
                    lbl_8063D578->_dda[0] = 0;
                    if (lbl_8063D578->_d30.b25) {
                        fn_8016532C();
                        lbl_8063D578->_d30.b25 = 0;
                    }
                    break;
                default: lbl_8063D578->_0c4 = 0x5c; break;
            }
            break;
        case 0x57:
            fn_8000B170(0x25f, 0, 1.0f);
            lbl_8063D578->_d41 = 3;
            fn_8014E9C8();
            fn_8014E964(0x1a, 1);
            fn_8014E94C(0x1a, 6);
            lbl_8063D578->_0c4 = 0x58;
            break;
        case 0x58:
            if (fn_80253DD0(lbl_8063D578->_080[26]) == 3) {
                lbl_8063D578->_0c4 = 0x59;
                fn_800598F8(0, 0);
                fn_800599C8(1, 0, 0, 2, 0, 0);
                fn_800599C8(2, 0, 1, 0, 0, 0);
            }
            break;
        case 0x59: {
            u32 input = fn_80059A6C(0, 1, 0, 1);
            if (input != 0) {
                lbl_8063D578->_0d4 = (u16)input;
                if (input & 0x80000000) {
                    switch (lbl_8063D578->_0d4) {
                        case 1:
                            fn_8014E94C(0x1a, 2);
                            lbl_8063D578->_0c4 = 0x5a;
                            fn_8016532C();
                            fn_8014F214();
                            memset(&lbl_8063D578->_d28->_6c0c[14], 0, 0x6ec);
                            lbl_8063D578->_d28->_0004_31_28 = 0;
                            lbl_8063D578->_d28->_009a = 1;
                            fn_8011DDA8(0);
                            lbl_8063D578->_dda[1] = 1;
                            break;
                        case 2:
                            fn_8014E94C(0x1a, 3);
                            lbl_8063D578->_0c4 = 0x5a;
                            break;
                    }
                } else {
                    switch (input) {
                        case 1: fn_8014E94C(0x1a, 0); break;
                        case 2: fn_8014E94C(0x1a, 1); break;
                    }
                }
            }
            break;
        }
        case 0x5a:
            if (fn_80253DD0(lbl_8063D578->_080[26]) == 3) {
                fn_8014E94C(0x1a, 5);
                lbl_8063D578->_0c4 = 0x5b;
                fn_80056274();
            }
            break;
        case 0x5b:
            if (fn_80253DD0(lbl_8063D578->_080[26]) == 3) {
                fn_8014E964(0x1a, 0);
                switch (lbl_8063D578->_0d4) {
                    case 1:
                        lbl_8063D578->_d30.b15 = 0;
                        lbl_8063D578->_0c4 = 0x6c;
                        break;
                    case 2: lbl_8063D578->_0c4 = 0x50; break;
                }
            }
            break;
        case 0x5c:
            fn_80056230();
            fn_8014EBFC(1);
            fn_8014E964(7, 0);
            fn_8014E80C(1);
            fn_8014E8AC(1);
            fn_8014E964(0xa, 1);
            fn_8014E94C(0xa, 6);
            if (fn_8014E980(8) == 0) {
                fn_8014E964(8, 1);
                fn_8014E94C(8, 4);
            }
            if (fn_8014E980(0x19) == 0) {
                fn_8014E964(0x19, 1);
                fn_8014E94C(0x19, 6);
            }
            lbl_8063D578->_0c4 = 0x5d;
            break;
        case 0x5d:
            lbl_8063D578->_d30.b24_23 = 1;
            if (fn_80253DD0(lbl_8063D578->_080[10]) == 3) {
                lbl_8063D578->_0c4 = 0x5e;
                fn_800598F8(0, 0);
                fn_800599C0(0x63);
                fn_8014FCFC();
                lbl_8063D578->_d30.b30 = 0;
            }
            lbl_8063D578->_0f8 = lbl_8063D578->_d49;
            lbl_8063D578->_d30.b17 = 0;
            if (lbl_8063D578->_c68[lbl_8063D578->_d49] == 4) {
                lbl_8063D578->_d30.b17 = 1;
            }
            break;
        case 0x5e: {
            fn_8014EBFC(1);
            u32 input;
            if (lbl_8063D578->_d30.b17) {
                input = fn_80059A6C(0x3f, 1, 0, 1);
            } else {
                input = fn_80059A6C(0x3f, 5, 0, 1);
            }
            if (lbl_8063D578->_c68[lbl_8063D578->_d49] != 4) {
                if (fn_80253DE0(lbl_8063D578->_080[10]) == 0 || fn_80253DE0(lbl_8063D578->_080[10]) == 2) {
                    fn_8005A438(5);
                    fn_8014E94C(0xa, 4);
                    fn_8014E94C(8, 0);
                    fn_8014E94C(0x19, 4);
                    fn_8014E94C(0x1f, 2);
                }
            }
            fn_8014FCFC();
            if (input != 0) {
                lbl_8063D578->_0d4 = (u16)input;
                if (input & 0x80000000) {
                    int sound = 0;
                    switch (lbl_8063D578->_0d4) {
                        case 1:
                            if (lbl_8063D578->_c68[lbl_8063D578->_d49] == 4) {
                                fn_8014E94C(0xa, 1);
                                fn_8014E94C(8, 2);
                                fn_8014E94C(0x19, 4);
                                fn_8014E94C(0x1f, 2);
                                lbl_8063D578->_0c4 = 0x5f;
                                sound = 1;
                            } else {
                                fn_8000B170(0x222, 0, 1.0f);
                            }
                            break;
                        case 2:
                            if (lbl_8063D578->_c68[lbl_8063D578->_d49] == 4) {
                                fn_8014E94C(0xa, 3);
                                fn_8014E94C(8, 2);
                                fn_8014E94C(0x19, 4);
                                fn_8014E94C(0x1f, 2);
                                lbl_8063D578->_0c4 = 0x5f;
                                sound = 1;
                            } else {
                                fn_8000B170(0x222, 0, 1.0f);
                            }
                            break;
                        case 5:
                            fn_8014E94C(0xa, 4);
                            fn_8014E94C(8, 1);
                            fn_8014E94C(0x19, 4);
                            fn_8014E94C(0x1f, 2);
                            lbl_8063D578->_0c4 = 0x5f;
                            sound = 1;
                            break;
                        case 7:
                            if (lbl_8063D578->_0f8 != 0) {
                                fn_8014E94C(0xa, 4);
                                fn_8014E94C(8, 2);
                                fn_8014E94C(0x19, 4);
                                fn_8014E94C(0x1f, 2);
                                lbl_8063D578->_0c4 = 0x5f;
                                fn_8000B170(0x223, 0, 1.0f);
                            } else {
                                fn_8000B170(0x222, 0, 1.0f);
                            }
                            break;
                        case 8:
                            if (lbl_8063D578->_0f8 + 1 < lbl_8063D578->_0fc) {
                                fn_8014E94C(0xa, 4);
                                fn_8014E94C(8, 2);
                                fn_8014E94C(0x19, 4);
                                fn_8014E94C(0x1f, 2);
                                lbl_8063D578->_0c4 = 0x5f;
                                fn_8000B170(0x223, 0, 1.0f);
                            } else {
                                fn_8000B170(0x222, 0, 1.0f);
                            }
                            break;
                        case 0x63:
                        case 0xffff:
                            fn_8014E94C(0xa, 4);
                            fn_8014E94C(8, 2);
                            fn_8014E94C(0x19, 4);
                            fn_8014E94C(0x1f, 1);
                            lbl_8063D578->_0c4 = 0x5f;
                            sound = 2;
                            lbl_8063D578->_0d4 = 0x63;
                            break;
                    }
                    if (sound != 0) {
                        fn_8005A4CC(sound);
                    }
                } else {
                    int sound = 0;
                    switch (input) {
                        case 1:
                            fn_8014E94C(0xa, 0);
                            fn_8014E94C(8, 2);
                            fn_8014E94C(0x19, 4);
                            fn_8014E94C(0x1f, 2);
                            sound = 3;
                            break;
                        case 2:
                            fn_8014E94C(0xa, 2);
                            fn_8014E94C(8, 2);
                            fn_8014E94C(0x19, 4);
                            fn_8014E94C(0x1f, 2);
                            sound = 3;
                            break;
                        case 5:
                            fn_8014E94C(0xa, 4);
                            fn_8014E94C(8, 0);
                            fn_8014E94C(0x19, 4);
                            fn_8014E94C(0x1f, 2);
                            sound = 3;
                            break;
                        case 7:
                            fn_8014E94C(0xa, 4);
                            fn_8014E94C(8, 2);
                            fn_8014E94C(0x19, 0);
                            fn_8014E94C(0x1f, 2);
                            sound = 3;
                            break;
                        case 8:
                            fn_8014E94C(0xa, 4);
                            fn_8014E94C(8, 2);
                            fn_8014E94C(0x19, 1);
                            fn_8014E94C(0x1f, 2);
                            sound = 3;
                            break;
                        case 0x63:
                            fn_8014E94C(0xa, 4);
                            fn_8014E94C(8, 2);
                            fn_8014E94C(0x19, 4);
                            fn_8014E94C(0x1f, 0);
                            sound = 3;
                            break;
                    }
                    if (sound != 0) {
                        if (lbl_8063D578->_d30.b30) {
                            fn_8005A4CC(sound);
                        } else {
                            lbl_8063D578->_d30.b30 = 1;
                        }
                    }
                }
                lbl_8063D578->_0f8 = lbl_8063D578->_d49;
            }
            break;
        }
        case 0x5f:
            switch (lbl_8063D578->_0d4) {
                case 1:
                    if (fn_80253DD0(lbl_8063D578->_080[10]) == 3) {
                        fn_80056274();
                        lbl_8063D578->_0c4 = 0x61;
                        fn_8014E80C(0);
                        fn_8014E8AC(0);
                    }
                    break;
                case 2:
                    if (fn_80253DD0(lbl_8063D578->_080[10]) == 3) {
                        fn_80056274();
                        lbl_8063D578->_0c4 = 0x61;
                        fn_8014E8AC(0);
                    }
                    break;
                case 5:
                    lbl_8063D578->_0c4 = 0x62;
                    fn_8014E80C(0);
                    fn_8014E8AC(0);
                    fn_8014E94C(0xa, 5);
                    fn_8014E94C(8, 3);
                    fn_8014E94C(0x19, 5);
                    break;
                case 7:
                    lbl_8063D578->_d49 = lbl_8063D578->_d49 - 1;
                    lbl_8063D578->_0f8 = lbl_8063D578->_0f8 - 1;
                    lbl_8063D578->_0c4 = 0x5e;
                    fn_8014E94C(0x19, 0);
                    fn_8014FCFC();
                    break;
                case 8:
                    lbl_8063D578->_d49 = lbl_8063D578->_d49 + 1;
                    lbl_8063D578->_0f8 = lbl_8063D578->_0f8 + 1;
                    lbl_8063D578->_0c4 = 0x5e;
                    fn_8014E94C(0x19, 1);
                    fn_8014FCFC();
                    break;
                case 0x63:
                    if (fn_80253DD0(lbl_8063D578->_080[31]) == 3) {
                        fn_8014E94C(0xa, 5);
                        lbl_8063D578->_0c4 = 0x60;
                    }
                    break;
            }
            lbl_8063D578->_0f8 = lbl_8063D578->_d49;
            break;
        case 0x60:
            if (fn_80253DD0(lbl_8063D578->_080[10]) == 3) {
                fn_8014E964(0xa, 0);
                fn_8014E964(7, 1);
                fn_8014E94C(7, 0xc);
                lbl_8063D578->_0c4 = 0x51;
            }
            break;
        case 0x61:
            if (fn_800562F8() != 0) {
                if (lbl_8063D578->_0d4 == 1) {
                    fn_8014E964(0xa, 0);
                    fn_8014E964(8, 0);
                    fn_8014E964(0x19, 0);
                    if (lbl_8063D578->_d30.b25) {
                        lbl_8063D578->_0c4 = 0x66;
                    } else {
                        lbl_8063D578->_0c4 = 0x6b;
                    }
                } else {
                    lbl_8063D578->_0c4 = 0x63;
                }
            }
            break;
        case 0x62:
            fn_8014EBFC(1);
            if (fn_80253DD0(lbl_8063D578->_080[10]) == 3) {
                fn_8014E964(0xa, 0);
                fn_8014E964(8, 0);
                fn_8014E964(0x19, 0);
                if (lbl_8063D578->_d30.b25) {
                    lbl_8063D578->_0c4 = 0x57;
                } else {
                    lbl_8063D578->_d30.b15 = 0;
                    lbl_8063D578->_0c4 = 0x6c;
                    memset(&lbl_8063D578->_d28->_6c0c[14], 0, 0x6ec);
                    lbl_8063D578->_d28->_0004_31_28 = 0;
                    lbl_8063D578->_d28->_009a = 1;
                    fn_8011DDA8(0);
                    fn_80056274();
                }
            }
            break;
        case 0x63: {
            fn_8014E9C8();
            memcpy(lbl_8063D578->_dcc, &lbl_8063D578->_d28->_008a, 0xe);
            memcpy(&lbl_8063D578->_d28->_008a, lbl_8063D578->_470[lbl_8063D578->_d49]._0c, 0xe);
            fn_800562BC();
            fn_8014E80C(1);
            fn_8009F700();
            lbl_8063D578->_d30.b19 = 1;
            memset(lbl_8063D578->_efe, 0, 0x28);
            int message;
            switch (lbl_8063D578->_470[lbl_8063D578->_d49]._1a) {
                case 0: message = 0x3069; break;
                case 1: message = 0x306a; break;
                case 2: message = 0x306b; break;
                default:
                    fn_8015C308(0xf, lbl_8063D578->_470[lbl_8063D578->_d49]._1c);
                    message = 0x3f9;
                    break;
            }
            fn_802503D8(message, lbl_8063D578->_efe);
            fn_8009FD54(lbl_8063D578->_d28, lbl_8063D578->_efe);
            lbl_8063D578->_0c4 = 0x64;
            break;
        }
        case 0x64:
            if (fn_800A04B0() != 0xffff) {
                fn_8009FC9C();
                lbl_8063D578->_d30.b19 = 0;
                lbl_8063D578->_0c4 = 0x65;
                memcpy(&lbl_8063D578->_d28->_008a, lbl_8063D578->_dcc, 0xe);
            }
            break;
        case 0x65: lbl_8063D578->_0c4 = 0x5c; break;
        case 0x66:
            fn_8000B170(0x25f, 0, 1.0f);
            lbl_8063D578->_d41 = 4;
            fn_8014E9C8();
            fn_800562BC();
            fn_8014E964(0x1a, 1);
            fn_8014E94C(0x1a, 6);
            lbl_8063D578->_0c4 = 0x67;
            break;
        case 0x67:
            if (fn_80253DD0(lbl_8063D578->_080[26]) == 3) {
                lbl_8063D578->_0c4 = 0x68;
                fn_800598F8(0, 0);
                fn_800599C8(1, 0, 0, 2, 0, 0);
                fn_800599C8(2, 0, 1, 0, 0, 0);
            }
            break;
        case 0x68: {
            u32 input = fn_80059A6C(0, 1, 0, 1);
            if (input != 0) {
                lbl_8063D578->_0d4 = (u16)input;
                if (input & 0x80000000) {
                    switch (lbl_8063D578->_0d4) {
                        case 1:
                            fn_8014E94C(0x1a, 2);
                            lbl_8063D578->_0c4 = 0x69;
                            fn_8016532C();
                            fn_8014F214();
                            break;
                        case 2:
                            fn_8014E94C(0x1a, 3);
                            lbl_8063D578->_0c4 = 0x69;
                            break;
                    }
                } else {
                    switch (input) {
                        case 1: fn_8014E94C(0x1a, 0); break;
                        case 2: fn_8014E94C(0x1a, 1); break;
                    }
                }
            }
            break;
        }
        case 0x69:
            if (fn_80253DD0(lbl_8063D578->_080[26]) == 3) {
                fn_8014E94C(0x1a, 5);
                lbl_8063D578->_0c4 = 0x6a;
                fn_80056274();
            }
            break;
        case 0x6a:
            if (fn_80253DD0(lbl_8063D578->_080[26]) == 3) {
                fn_8014E964(0x1a, 0);
                switch (lbl_8063D578->_0d4) {
                    case 1: lbl_8063D578->_0c4 = 0x6b; break;
                    case 2: lbl_8063D578->_0c4 = 0x5c; break;
                }
            }
            break;
        case 0x6b:
            memset(&lbl_8063D578->_d28->_6c0c[14], 0, 0x6ec);
            lbl_8063D578->_dda[1] = 1;
            memcpy(&lbl_8063D578->_d28->_008a, lbl_8063D578->_470[lbl_8063D578->_d49]._0c, 0xe);
            lbl_8063D578->_d28->_0008 = lbl_8063D578->_470[lbl_8063D578->_d49]._08;
            lbl_8063D578->_d28->_0010 = lbl_8063D578->_470[lbl_8063D578->_d49]._04;
            lbl_8063D578->_d28->_0004_31_28 = lbl_8063D578->_470[lbl_8063D578->_d49]._1a;
            if (lbl_8063D578->_d28->_6c0c[14]._545_4) {
                lbl_8063D578->_d86 = 0xb;
                lbl_8063D578->_0c4 = 0x7a;
            } else {
                lbl_8063D578->_d86 = 0xa;
                lbl_8063D578->_0c4 = 0x7f;
            }
            break;
        case 0x6c:
            if (fn_800562F8() != 0) {
                fn_80162940(0x25f, 1, 1);
                lbl_8063D578->_d30.b21 = 1;
                lbl_8063D578->_efc = lbl_8063D578->_d28->_0008;
                lbl_8063D578->_efb = lbl_8063D578->_d28->_0004_31_28;
                if (lbl_8063D578->_d30.b15) {
                    fn_8012F0D8(3);
                } else {
                    fn_8012F0D8(1);
                }
                lbl_8063D578->_d30.b27 = 1;
                lbl_8063D578->_0c4 = 0x6d;
            }
            break;
        case 0x6d: {
            u16 result = fn_8012F684(0);
            switch (result) {
                case 0xffff:
                    fn_8011F050();
                    lbl_8063D578->_d30.b21 = 0;
                    lbl_8063D578->_d30.b27 = 0;
                    lbl_8063D578->_0c4 = 0x50;
                    fn_800562BC();
                    fn_80162940(0x25f, 0, 1);
                    if (lbl_8063D578->_efc != (u8)lbl_8063D578->_d28->_0008 ||
                        lbl_8063D578->_efb != lbl_8063D578->_d28->_0004_31_28) {
                        memset(&lbl_8063D578->_d28->_6c0c[14], 0, 0x6ec);
                    }
                    break;
                case 1:
                    lbl_8063D578->_0c4 = 0x6e;
                    fn_8011F050();
                    lbl_8063D578->_d30.b21 = 0;
                    lbl_8063D578->_d30.b27 = 0;
                    fn_80162940(0x25f, 0, 1);
                    if (lbl_8063D578->_efc != (u8)lbl_8063D578->_d28->_0008 ||
                        lbl_8063D578->_efb != lbl_8063D578->_d28->_0004_31_28) {
                        memset(&lbl_8063D578->_d28->_6c0c[14], 0, 0x6ec);
                    }
                    break;
            }
            break;
        }
        case 0x6e:
            if (lbl_8063D578->_d28->_6c0c[14]._545_4) {
                lbl_8063D578->_d86 = 9;
                lbl_8063D578->_0c4 = 0x70;
                fn_800562BC();
            } else {
                lbl_8063D578->_d86 = 8;
                lbl_8063D578->_0c4 = 0x75;
            }
            break;
        case 0x70:
            fn_8011C99C(1, &lbl_8063D578->_d28->_6c0c[14]);
            fn_800E64E0();
            fn_800E69A4(0, 0, 1, 0);
            lbl_8063D578->_d30.b20 = 1;
            lbl_8063D578->_0d0 = 6;
            fn_8014E964(2, 1);
            fn_8014E94C(2, 6);
            fn_8014E8AC(1);
            fn_8014E80C(1);
            lbl_8063D578->_0c4 = 0x71;
            break;
        case 0x71:
            if (fn_80253DD0(lbl_8063D578->_080[2]) == 3) {
                fn_800598F8(0, 0);
                fn_800599C8(1, 0, 0, 2, 0x63, 0);
                fn_800599C8(2, 0, 1, 0, 0x63, 0);
                fn_800599C8(0x63, 2, 1, 0, 0, 0);
                lbl_8063D578->_0c4 = 0x72;
            }
            break;
        case 0x72: {
            u32 input = fn_80059A6C(1, 1, 0, 1);
            if (input != 0) {
                lbl_8063D578->_0d4 = (u16)input;
                if (input & 0x80000000) {
                    switch (lbl_8063D578->_0d4) {
                        case 1:
                            fn_8014E94C(2, 2);
                            fn_8014E94C(0x1f, 2);
                            lbl_8063D578->_0c4 = 0x73;
                            lbl_8063D578->_0d4 = 1;
                            break;
                        case 2:
                            fn_8014E94C(2, 3);
                            fn_8014E94C(0x1f, 2);
                            lbl_8063D578->_0c4 = 0x73;
                            lbl_8063D578->_0d4 = 2;
                            break;
                        case 0x63:
                        case 0xffff:
                            fn_8014E94C(2, 4);
                            fn_8014E94C(0x1f, 1);
                            lbl_8063D578->_0c4 = 0x73;
                            lbl_8063D578->_0d4 = 0x63;
                            break;
                    }
                } else {
                    switch (input) {
                        case 1:
                            fn_8014E94C(2, 0);
                            fn_8014E94C(0x1f, 2);
                            break;
                        case 2:
                            fn_8014E94C(2, 1);
                            fn_8014E94C(0x1f, 2);
                            break;
                        case 0x63:
                            fn_8014E94C(2, 4);
                            fn_8014E94C(0x1f, 0);
                            break;
                    }
                }
            }
            break;
        }
        case 0x73:
            if (lbl_8063D578->_0d4 == 0x63) {
                if (fn_80253DD0(lbl_8063D578->_080[31]) == 3) {
                    lbl_8063D578->_0c4 = 0x74;
                }
            } else {
                if (fn_80253DD0(lbl_8063D578->_080[2]) == 3) {
                    lbl_8063D578->_0c4 = 0x74;
                }
            }
            if (lbl_8063D578->_0c4 == 0x74) {
                fn_8014E94C(2, 5);
                fn_8014E8AC(0);
                fn_8014E80C(0);
            }
            break;
        case 0x74:
            if (fn_80253DD0(lbl_8063D578->_080[2]) == 3) {
                fn_8014E964(2, 0);
                fn_800E7044();
                lbl_8063D578->_d30.b20 = 0;
                switch (lbl_8063D578->_0d4) {
                    case 1: lbl_8063D578->_0c4 = 0x79; break;
                    case 2: lbl_8063D578->_0c4 = 0x75; break;
                    default:
                        lbl_8063D578->_d30.b15 = 1;
                        lbl_8063D578->_0c4 = 0x6c;
                        fn_80056274();
                        break;
                }
            }
            break;
        case 0x75:
            fn_80056274();
            fn_80056458(1);
            lbl_8063D578->_0c4 = 0x76;
            break;
        case 0x76:
            if (fn_800562F8() != 0) {
                fn_80057FB4(3);
                fn_80162940(0x25e, lbl_8063D578->_d86, 1);
                if (fn_800E5224(7, -1) == 0) {
                    fn_80162940(0x18, 2, 1);
                } else {
                    fn_80162940(0x18, 1, 1);
                }
                fn_800E6228(2, 0, 0, 1);
            }
            break;
        case 0x77:
            lbl_8063D578->_d28->_6c0c[14] = *fn_800E5AD0(fn_800E64BC(0));
            lbl_8063D578->_0c4 = 0x78;
            break;
        case 0x78:
            fn_8011C99C(1, &lbl_8063D578->_d28->_6c0c[14]);
            lbl_8063D578->_0c4 = 0x79;
            break;
        case 0x79:
            lbl_8063D578->_0c4 = 0x50;
            fn_80162210(&lbl_8063D578->_d28->_6c0c[14]);
            fn_8011C99C(1, &lbl_8063D578->_d28->_6c0c[14]);
            fn_8014FC00(&lbl_8063D578->_d28->_6c0c[14]);
            fn_8016894C(&lbl_8063D578->_d28->_6c0c[14]);
            fn_80168AF4(lbl_8063D578->_d28->_0010);
            lbl_8063D578->_dda[0] = 2;
            break;
        case 0x7a:
            fn_8011C99C(1, &lbl_8063D578->_d28->_6c0c[14]);
            fn_800E64E0();
            fn_800E69A4(0, 0, 1, 0);
            lbl_8063D578->_d30.b20 = 1;
            lbl_8063D578->_0d0 = 6;
            fn_8014E964(2, 1);
            fn_8014E94C(2, 6);
            fn_8014E8AC(1);
            fn_8014E80C(1);
            lbl_8063D578->_0c4 = 0x7b;
            break;
        case 0x7b:
            if (fn_80253DD0(lbl_8063D578->_080[2]) == 3) {
                fn_800598F8(0, 0);
                fn_800599C8(1, 0, 0, 2, 0x63, 0);
                fn_800599C8(2, 0, 1, 0, 0x63, 0);
                fn_800599C8(0x63, 2, 1, 0, 0, 0);
                lbl_8063D578->_0c4 = 0x7c;
            }
            break;
        case 0x7c: {
            u32 input = fn_80059A6C(1, 1, 0, 1);
            if (input != 0) {
                lbl_8063D578->_0d4 = (u16)input;
                if (input & 0x80000000) {
                    switch (lbl_8063D578->_0d4) {
                        case 1:
                            fn_8014E94C(2, 2);
                            fn_8014E94C(0x1f, 2);
                            lbl_8063D578->_0c4 = 0x7d;
                            lbl_8063D578->_0d4 = 1;
                            break;
                        case 2:
                            fn_8014E94C(2, 3);
                            fn_8014E94C(0x1f, 2);
                            lbl_8063D578->_0c4 = 0x7d;
                            lbl_8063D578->_0d4 = 2;
                            break;
                        case 0x63:
                        case 0xffff:
                            fn_8014E94C(2, 4);
                            fn_8014E94C(0x1f, 1);
                            lbl_8063D578->_0c4 = 0x7d;
                            lbl_8063D578->_0d4 = 0x63;
                            break;
                    }
                } else {
                    switch (input) {
                        case 1:
                            fn_8014E94C(2, 0);
                            fn_8014E94C(0x1f, 2);
                            break;
                        case 2:
                            fn_8014E94C(2, 1);
                            fn_8014E94C(0x1f, 2);
                            break;
                        case 0x63:
                            fn_8014E94C(2, 4);
                            fn_8014E94C(0x1f, 0);
                            break;
                    }
                }
            }
            break;
        }
        case 0x7d:
            if (lbl_8063D578->_0d4 == 0x63) {
                if (fn_80253DD0(lbl_8063D578->_080[31]) == 3) {
                    lbl_8063D578->_0c4 = 0x7e;
                }
            } else {
                if (fn_80253DD0(lbl_8063D578->_080[2]) == 3) {
                    lbl_8063D578->_0c4 = 0x7e;
                }
            }
            if (lbl_8063D578->_0c4 == 0x7e) {
                fn_8014E94C(2, 5);
                fn_8014E8AC(0);
                fn_8014E80C(0);
            }
            break;
        case 0x7e:
            if (fn_80253DD0(lbl_8063D578->_080[2]) == 3) {
                fn_8014E964(2, 0);
                fn_800E7044();
                lbl_8063D578->_d30.b20 = 0;
                switch (lbl_8063D578->_0d4) {
                    case 1: lbl_8063D578->_0c4 = 0x83; break;
                    case 2: lbl_8063D578->_0c4 = 0x7f; break;
                    default:
                        lbl_8063D578->_0c4 = 0x5c;
                        fn_80056274();
                        break;
                }
            }
            break;
        case 0x7f:
            fn_800561E8();
            fn_80056458(1);
            lbl_8063D578->_0c4 = 0x80;
            break;
        case 0x80:
            if (fn_800562F8() != 0) {
                fn_80057FB4(3);
                fn_80162940(0x25e, lbl_8063D578->_d86, 1);
                if (fn_800E5224(7, -1) == 0) {
                    fn_80162940(0x18, 2, 1);
                } else {
                    fn_80162940(0x18, 1, 1);
                }
                fn_800E6228(2, 0, 0, 1);
            }
            break;
        case 0x81:
            lbl_8063D578->_d28->_6c0c[14] = *fn_800E5AD0(fn_800E64BC(0));
            lbl_8063D578->_0c4 = 0x82;
            break;
        case 0x82:
            fn_8011C99C(1, &lbl_8063D578->_d28->_6c0c[14]);
            lbl_8063D578->_0c4 = 0x83;
            break;
        case 0x83:
            fn_80162210(&lbl_8063D578->_d28->_6c0c[14]);
            fn_8011C99C(1, &lbl_8063D578->_d28->_6c0c[14]);
            fn_8014FC00(&lbl_8063D578->_d28->_6c0c[14]);
            fn_8016894C(&lbl_8063D578->_d28->_6c0c[14]);
            fn_80168AF4(lbl_8063D578->_d28->_0010);
            lbl_8063D578->_dda[0] = 3;
            lbl_8063D578->_0c4 = 0x84;
            break;
        case 0x84:
            lbl_8063D578->_d42 = 6;
            fn_8014E9C8();
            fn_8014E964(0x1b, 1);
            fn_8014E94C(0x1b, 4);
            lbl_8063D578->_0c4 = 0x85;
            break;
        case 0x85:
            if (fn_80253DD0(lbl_8063D578->_080[27]) == 3) {
                lbl_8063D578->_0c4 = 0x86;
                fn_800598F8(0, 0);
                fn_8014E94C(0x1b, 2);
            }
            break;
        case 0x89: lbl_8063D578->_0c4 = 0x8a; break;
        case 0x8a: lbl_8063D578->_0c4 = 0x8b; break;
        case 0x8b: lbl_8063D578->_0c4 = 0x99; break;
        case 0x8c:
            lbl_8063D578->_d42 = 9;
            fn_8000B170(0x25f, 0, 1.0f);
            fn_8014E9C8();
            fn_8014E964(0x1b, 1);
            fn_8014E94C(0x1b, 4);
            lbl_8063D578->_0c4 = 0x8d;
            break;
        case 0x8d:
            if (fn_80253DD0(lbl_8063D578->_080[27]) == 3) {
                lbl_8063D578->_0c4 = 0x8e;
                fn_800598F8(0, 0);
                fn_8014E94C(0x1b, 0);
            }
            break;
        case 0x8e:
            if (fn_80059A6C(0x4000000, 0, 0, 1) != 0) {
                fn_8005A4CC(1);
                fn_8014E94C(0x1b, 1);
                lbl_8063D578->_0c4 = 0x8f;
            }
            break;
        case 0x8f:
            if (fn_80253DD0(lbl_8063D578->_080[27]) == 3) {
                lbl_8063D578->_0c4 = 0x90;
            }
            break;
        case 0x90:
            fn_8014E964(0x1b, 0);
            lbl_8063D578->_0c4 = 0x50;
            break;
        case 0x96:
            lbl_8063D578->_d42 = 8;
            fn_8014E9C8();
            fn_8014E964(0x1b, 1);
            fn_8014E94C(0x1b, 4);
            lbl_8063D578->_0c4 = 0x97;
            break;
        case 0x97:
            if (fn_80253DD0(lbl_8063D578->_080[27]) == 3) {
                lbl_8063D578->_d38 = fn_8015F7A0();
                lbl_8063D578->_0c4 = 0x98;
                fn_8014E94C(0x1b, 2);
            }
            break;
        case 0x98:
            if (fn_8015F7A0() - lbl_8063D578->_d38 >= 3.0) {
                lbl_8063D578->_0c4 = 0x99;
            }
            break;
        case 0x99:
            lbl_8063D578->_dec = fn_80164C6C(0);
            if (lbl_8063D578->_dec != NULL) {
                lbl_8063D578->_df0 = 0;
                fn_8014E94C(0x1b, 3);
                lbl_8063D578->_0c4 = 0x9a;
                lbl_8063D578->_d28->_0016 = 1;
                fn_80056458(1);
            }
            break;
        case 0x9a:
            if (fn_80253DD0(lbl_8063D578->_080[27]) == 3) {
                fn_8014E964(0x1b, 0);
                lbl_8063D578->_0c4 = 0x9b;
            }
            break;
        case 0x9b: {
            u16 i;
            fn_8000B170(0xa, 0, 1.0f);
            for (i = 0; i < 6; i++) {
                lbl_8063D578->_e8c[i] = lbl_8063D578->_d28->_1ffc[0]._1fc[i].boxMon();
                lbl_8063D578->_e8c[i + 6] = lbl_8063D578->_d28->_2dd4[0]._1fc[i].boxMon();
                *(Unk80058EA0_1FC_00 *)lbl_8063D578->_ebc[i] = lbl_8063D578->_d28->_2dd4[0]._1fc[i]._00;
                if (fn_80162A90(0x268) == 0 && lbl_8063D578->_d28->_2dd4[0]._6e5 == 0) {
                    fn_80057450(lbl_8063D578->_ebc[i]);
                }
            }
            lbl_8063D578->_ed4[0] = lbl_8063D578->_d28->_1ffc[0]._000._004;
            lbl_8063D578->_ed4[1] = lbl_8063D578->_d28->_2dd4[0]._000._004;
            fn_8014E9C8();
            lbl_8063D578->_0d0 = 0xb;
            fn_8014E80C(1);
            fn_8014E964(0x17, 1);
            fn_8014E964(0x18, 1);
            fn_8014E94C(0x17, 0xd);
            fn_8014E94C(0x18, 0xd);
            fn_8014F488();
            lbl_8063D578->_ee8[0] = fn_8005A9F8(0x4e);
            lbl_8063D578->_ee8[1] = fn_8005A9F8(0x4d);
            if (fn_80162A90(0x268) == 0) {
                lbl_8063D578->_d38 = fn_8015F7A0();
                lbl_8063D578->_ef8 = 0;
            }
            lbl_8063D578->_0c4 = 0x9c;
            break;
        }
        case 0x9c:
            if (fn_80253DD0(lbl_8063D578->_080[23]) == 3) {
                fn_800598F8(0, 0);
                fn_800599C8(0x33, 0, 0, 0x34, 0x35, 0);
                fn_800599C8(0x34, 0, 0x33, 0, 0x36, 0);
                fn_800599C8(0x35, 0x33, 0, 0x36, 0x37, 0);
                fn_800599C8(0x36, 0x34, 0x35, 0, 0x38, 0);
                fn_800599C8(0x37, 0x35, 0, 0x38, 0, 0);
                fn_800599C8(0x38, 0x36, 0x37, 0, 0, 0);
                lbl_8063D578->_0c4 = 0x9d;
                lbl_8063D578->_0d4 = 0x33;
                lbl_8063D578->_d4a = 0;
                lbl_8063D578->_d30.b18 = 0;
            }
            break;
        case 0x9d:
            fn_8014F5A4(0);
            if (lbl_8063D578->_df1[6] == 3) {
                if (fn_80168224(0, lbl_8063D578->_e09) != 0) {
                    lbl_8063D578->_0c4 = 0x9e;
                    memcpy(lbl_8063D578->_dfd, lbl_8063D578->_e09, 0xc);
                }
            } else {
                if (fn_80162A90(0x268) == 0 && fn_8015F7A0() - lbl_8063D578->_d38 >= 60.0) {
                    if (lbl_8063D578->_df1[6] == 0) {
                        for (u8 i = 0; i < 6; i++) {
                            if (lbl_8063D578->_df1[i] == 0) {
                                fn_8014F8BC(i, 0);
                            }
                            if (lbl_8063D578->_df1[6] != 0) {
                                break;
                            }
                        }
                    }
                    lbl_8063D578->_d30.b18 = 1;
                    lbl_8063D578->_0c4 = 0xa1;
                } else {
                    if (lbl_8063D578->_df1[6] == 2) {
                        fn_8014E94C(0x17, 0xe);
                        lbl_8063D578->_0c4 = 0xa1;
                    } else {
                        if (lbl_8063D578->_df1[6] == 1 && fn_80059A6C(0x8000000, 0, 0, 1) != 0) {
                            fn_8014E94C(0x17, 0xe);
                            lbl_8063D578->_df1[6] = 2;
                            lbl_8063D578->_df0 = 0;
                        } else {
                            u32 input = fn_80059A6C(0x28, (u8)lbl_8063D578->_0d4, 0, 1);
                            if (input != 0) {
                                lbl_8063D578->_0d4 = (u16)input;
                                if (input & 0x80000000) {
                                    switch (lbl_8063D578->_0d4) {
                                        case 0x33:
                                            if (fn_80056BD4(lbl_8063D578->_e8c[0]) != 0) {
                                                if (lbl_8063D578->_df1[0] != 7) {
                                                    fn_8014E94C(0x17, 6);
                                                    fn_8014F8BC(0, 1);
                                                } else {
                                                    lbl_8063D578->_ef0 = fn_80155784(lbl_8063D578->_df1, 0, 0);
                                                    lbl_8063D578->_0c4 = 0xa4;
                                                }
                                            }
                                            lbl_8063D578->_d4a = 0;
                                            break;
                                        case 0x34:
                                            if (fn_80056BD4(lbl_8063D578->_e8c[1]) != 0) {
                                                if (lbl_8063D578->_df1[1] != 7) {
                                                    fn_8014E94C(0x17, 7);
                                                    fn_8014F8BC(1, 1);
                                                } else {
                                                    lbl_8063D578->_ef0 = fn_80155784(lbl_8063D578->_df1, 1, 0);
                                                    lbl_8063D578->_0c4 = 0xa4;
                                                }
                                            }
                                            lbl_8063D578->_d4a = 1;
                                            break;
                                        case 0x35:
                                            if (fn_80056BD4(lbl_8063D578->_e8c[2]) != 0) {
                                                if (lbl_8063D578->_df1[2] != 7) {
                                                    fn_8014E94C(0x17, 8);
                                                    fn_8014F8BC(2, 1);
                                                } else {
                                                    lbl_8063D578->_ef0 = fn_80155784(lbl_8063D578->_df1, 2, 0);
                                                    lbl_8063D578->_0c4 = 0xa4;
                                                }
                                            }
                                            lbl_8063D578->_d4a = 2;
                                            break;
                                        case 0x36:
                                            if (fn_80056BD4(lbl_8063D578->_e8c[3]) != 0) {
                                                if (lbl_8063D578->_df1[3] != 7) {
                                                    fn_8014E94C(0x17, 9);
                                                    fn_8014F8BC(3, 1);
                                                } else {
                                                    lbl_8063D578->_ef0 = fn_80155784(lbl_8063D578->_df1, 3, 0);
                                                    lbl_8063D578->_0c4 = 0xa4;
                                                }
                                            }
                                            lbl_8063D578->_d4a = 3;
                                            break;
                                        case 0x37:
                                            if (fn_80056BD4(lbl_8063D578->_e8c[4]) != 0) {
                                                if (lbl_8063D578->_df1[4] != 7) {
                                                    fn_8014E94C(0x17, 0xa);
                                                    fn_8014F8BC(4, 1);
                                                } else {
                                                    lbl_8063D578->_ef0 = fn_80155784(lbl_8063D578->_df1, 4, 0);
                                                    lbl_8063D578->_0c4 = 0xa4;
                                                }
                                            }
                                            lbl_8063D578->_d4a = 4;
                                            break;
                                        case 0x38:
                                            if (fn_80056BD4(lbl_8063D578->_e8c[5]) != 0) {
                                                if (lbl_8063D578->_df1[5] != 7) {
                                                    fn_8014E94C(0x17, 0xb);
                                                    fn_8014F8BC(5, 1);
                                                } else {
                                                    lbl_8063D578->_ef0 = fn_80155784(lbl_8063D578->_df1, 5, 0);
                                                    lbl_8063D578->_0c4 = 0xa4;
                                                }
                                            }
                                            lbl_8063D578->_d4a = 5;
                                            break;
                                    }
                                } else {
                                    switch (input) {
                                        case 0x33:
                                            fn_8014E94C(0x17, 0);
                                            lbl_8063D578->_d4a = 0;
                                            break;
                                        case 0x34:
                                            fn_8014E94C(0x17, 1);
                                            lbl_8063D578->_d4a = 1;
                                            break;
                                        case 0x35:
                                            fn_8014E94C(0x17, 2);
                                            lbl_8063D578->_d4a = 2;
                                            break;
                                        case 0x36:
                                            fn_8014E94C(0x17, 3);
                                            lbl_8063D578->_d4a = 3;
                                            break;
                                        case 0x37:
                                            fn_8014E94C(0x17, 4);
                                            lbl_8063D578->_d4a = 4;
                                            break;
                                        case 0x38:
                                            fn_8014E94C(0x17, 5);
                                            lbl_8063D578->_d4a = 5;
                                            break;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            break;
        case 0x9e: {
            Unk80058EA0 *teams[2] = {&lbl_8063D578->_d28->_1ffc[0], &lbl_8063D578->_d28->_2dd4[0]};
            Unk80058EA0 *battleTeams[2] = {&lbl_8063D578->_d28->_044c[0], &lbl_8063D578->_d28->_1224[0]};
            for (u8 i = 0; i < 6; i++) {
                memset(&battleTeams[0]->_1fc[i], 0, 0x88);
                battleTeams[0]->_1fc[i]._8a_7 = 0;
                for (u8 j = 0; j < 6; j++) {
                    if (i + 1 == lbl_8063D578->_df1[j]) {
                        memcpy(&battleTeams[0]->_1fc[i], &teams[0]->_1fc[j], 0x88);
                        battleTeams[0]->_1fc[i]._8a_7 = 1;
                    }
                }
                memset(&battleTeams[1]->_1fc[i], 0, 0x88);
                battleTeams[1]->_1fc[i]._8a_7 = 0;
                for (u8 j = 0; j < 6; j++) {
                    if (i + 1 == lbl_8063D578->_dfd[j]) {
                        memcpy(&battleTeams[1]->_1fc[i], &teams[1]->_1fc[j], 0x88);
                        battleTeams[1]->_1fc[i]._8a_7 = 1;
                    }
                }
            }
            lbl_8063D578->_0c4 = 0x9f;
            break;
        }
        case 0x9f:
            lbl_8063D578->_0c6 = 0xa;
            lbl_8063D578->_0c4 = 0xa0;
            break;
        case 0xa1:
            fn_8014F5A4(0);
            if (lbl_8063D578->_d30.b18) {
                lbl_8063D578->_df1[6] = 3;
                lbl_8063D578->_df0 = 0;
                fn_801681D4(0, lbl_8063D578->_df1);
                lbl_8063D578->_0d4 = lbl_8063D578->_d4a + 51;
                lbl_8063D578->_0c4 = 0x9d;
            } else {
                fn_8014E964(0x16, 1);
                fn_800598F8(0, 0);
                fn_800599C8(0x3d, 0, 0, 0x3e, 0, 0);
                fn_800599C8(0x3e, 0, 0x3d, 0, 0, 0);
                lbl_8063D578->_0c4 = 0xa2;
            }
            break;
        case 0xa2: {
            fn_8014F5A4(0);
            u32 input = fn_80059A6C(0x28, 0x3d, 0, 1);
            if (fn_80162A90(0x268) == 0 && fn_8015F7A0() - lbl_8063D578->_d38 >= 60.0) {
                input = 0x8000003d;
            }
            if (input != 0) {
                lbl_8063D578->_0d4 = (u16)input;
                if (input & 0x80000000) {
                    int sound = 0;
                    switch (lbl_8063D578->_0d4) {
                        case 0x3d:
                            fn_8014E94C(0x16, 2);
                            lbl_8063D578->_0c4 = 0xa3;
                            sound = 1;
                            lbl_8063D578->_df1[6] = 3;
                            lbl_8063D578->_df0 = 0;
                            fn_801681D4(0, lbl_8063D578->_df1);
                            break;
                        case 0x3e: {
                            fn_8014E94C(0x16, 3);
                            lbl_8063D578->_0c4 = 0xa3;
                            u8 last = 0;
                            u8 order = 0;
                            for (u8 i = 0; i < 6; i++) {
                                if (lbl_8063D578->_df1[i] != 0 && lbl_8063D578->_df1[i] != 7 &&
                                    order < lbl_8063D578->_df1[i]) {
                                    order = lbl_8063D578->_df1[i];
                                    last = i;
                                }
                            }
                            fn_8014F8BC(last, 1);
                            break;
                        }
                    }
                    if (sound != 0) {
                        fn_8005A4CC(sound);
                    }
                } else {
                    switch (input) {
                        case 0x3d: fn_8014E94C(0x16, 0); break;
                        case 0x3e: fn_8014E94C(0x16, 1); break;
                    }
                }
            }
            break;
        }
        case 0xa3:
            fn_8014F5A4(0);
            fn_8014E964(0x16, 0);
            fn_800598F8(0, 0);
            fn_800599C8(0x33, 0, 0, 0x34, 0x35, 0);
            fn_800599C8(0x34, 0, 0x33, 0, 0x36, 0);
            fn_800599C8(0x35, 0x33, 0, 0x36, 0x37, 0);
            fn_800599C8(0x36, 0x34, 0x35, 0, 0x38, 0);
            fn_800599C8(0x37, 0x35, 0, 0x38, 0, 0);
            fn_800599C8(0x38, 0x36, 0x37, 0, 0, 0);
            lbl_8063D578->_0d4 = lbl_8063D578->_d4a + 51;
            lbl_8063D578->_0c4 = 0x9d;
            break;
        case 0xa6:
            lbl_8063D578->_0d0 = 8;
            fn_8014E964(3, 1);
            fn_8014E94C(3, 8);
            fn_8014E80C(1);
            fn_8014E8AC(1);
            lbl_8063D578->_0c4 = 0xa7;
            break;
        case 0xa7:
            if (fn_80253DD0(lbl_8063D578->_080[3]) == 3) {
                fn_800598F8(0, 0);
                fn_800599C8(1, 0, 0, 2, 0x63, 0);
                fn_800599C8(2, 0, 1, 3, 0x63, 0);
                fn_800599C8(3, 0, 2, 0, 0x63, 0);
                fn_800599C8(0x63, 3, 1, 0, 0, 0);
                lbl_8063D578->_0c4 = 0xa8;
            }
            break;
        case 0xa8: {
            u32 input = fn_80059A6C(0x29, lbl_8063D578->_d47, 0, 1);
            if (input != 0) {
                lbl_8063D578->_0d4 = (u16)input;
                if (input & 0x80000000) {
                    int sound = 0;
                    switch (lbl_8063D578->_0d4) {
                        case 1:
                            fn_8014E94C(3, 1);
                            fn_8014E94C(0x1f, 2);
                            lbl_8063D578->_0c4 = 0xa9;
                            sound = 1;
                            lbl_8063D578->_d47 = 1;
                            break;
                        case 2:
                            fn_8014E94C(3, 3);
                            fn_8014E94C(0x1f, 2);
                            lbl_8063D578->_0c4 = 0xa9;
                            sound = 1;
                            lbl_8063D578->_d47 = 2;
                            break;
                        case 3:
                            fn_8014E94C(3, 5);
                            fn_8014E94C(0x1f, 2);
                            lbl_8063D578->_0c4 = 0xa9;
                            sound = 1;
                            lbl_8063D578->_d47 = 3;
                            break;
                        case 0x63:
                        case 0xffff:
                            fn_8014E94C(3, 6);
                            fn_8014E94C(0x1f, 1);
                            lbl_8063D578->_0c4 = 0xa9;
                            sound = 2;
                            lbl_8063D578->_0d4 = 0x63;
                            fn_800097F0();
                            break;
                    }
                    if (sound != 0) {
                        fn_8005A4CC(sound);
                    }
                } else {
                    switch (input) {
                        case 1:
                            fn_8014E94C(3, 0);
                            fn_8014E94C(0x1f, 2);
                            break;
                        case 2:
                            fn_8014E94C(3, 2);
                            fn_8014E94C(0x1f, 2);
                            break;
                        case 3:
                            fn_8014E94C(3, 4);
                            fn_8014E94C(0x1f, 2);
                            break;
                        case 0x63:
                            fn_8014E94C(3, 6);
                            fn_8014E94C(0x1f, 0);
                            break;
                    }
                }
            }
            break;
        }
        case 0xa9:
            if (lbl_8063D578->_0d4 == 0x63) {
                if (fn_80253DD0(lbl_8063D578->_080[31]) == 3) {
                    lbl_8063D578->_0c4 = 0xac;
                }
            } else {
                if (fn_80253DD0(lbl_8063D578->_080[3]) == 3) {
                    lbl_8063D578->_0c4 = 0xac;
                }
            }
            if (lbl_8063D578->_0c4 == 0xac) {
                if (lbl_8063D578->_0d4 == 1) {
                    fn_8014EAD0();
                    if (lbl_8063D578->_0fc == 0) {
                        fn_8014E94C(3, 6);
                        lbl_8063D578->_d6c = 0x51f6;
                        lbl_8063D578->_d6e = 0xaa;
                        lbl_8063D578->_0c4 = 0xcb;
                        break;
                    }
                }
                if (lbl_8063D578->_0d4 == 2) {
                    if (fn_8014EF80() == 0) {
                        fn_8014E94C(3, 6);
                        lbl_8063D578->_d6c = 0x517c;
                        lbl_8063D578->_d6e = 0xab;
                        lbl_8063D578->_0c4 = 0xcb;
                        break;
                    }
                    fn_8014EAD0();
                    if (lbl_8063D578->_0fc == 0x1e) {
                        fn_8014E94C(3, 6);
                        lbl_8063D578->_d6c = 0x50eb;
                        lbl_8063D578->_d6e = 0xab;
                        lbl_8063D578->_0c4 = 0xcb;
                        break;
                    }
                }
                fn_8014E94C(3, 7);
                fn_8014E8AC(0);
                fn_8014E80C(0);
                if (lbl_8063D578->_0d4 == 0x63) {
                    lbl_8063D578->_d48 = 0;
                    if (fn_80164EA8() != 0) {
                        if (fn_8015E610() != 0) {
                            lbl_8063D578->_0d4 = 0x62;
                        } else {
                            fn_800097D8();
                        }
                    }
                    if (lbl_8063D578->_0d4 == 0x63) {
                        fn_80056274();
                    }
                }
            }
            break;
        case 0xaa:
            fn_8014E94C(3, 0);
            lbl_8063D578->_0c4 = 0xa8;
            break;
        case 0xab:
            fn_8014E94C(3, 2);
            lbl_8063D578->_0c4 = 0xa8;
            break;
        case 0xac:
            if (fn_80253DD0(lbl_8063D578->_080[3]) == 3) {
                fn_8014E964(3, 0);
                switch (lbl_8063D578->_0d4) {
                    case 1: lbl_8063D578->_0c4 = 0xb8; break;
                    case 2: lbl_8063D578->_0c4 = 0xb1; break;
                    case 3: lbl_8063D578->_0c4 = 0xb3; break;
                    case 0x63:
                        fn_800097D8();
                        fn_80057FB4(3);
                        lbl_8063F640->fn_802267A8(0x834);
                        break;
                    case 0x62:
                        fn_800097F0();
                        fn_8015E634(6, 1);
                        lbl_8063D578->_0c4 = 0xad;
                        break;
                }
            }
            break;
        case 0xad:
            if (fn_8015E784() != 0) {
                lbl_8063D578->_0c4 = 0xae;
                fn_800097D8();
                lbl_8063D578->_d38 = fn_8015F7A0();
            }
            break;
        case 0xae:
            fn_800564B8(1, fn_8015F660());
            if (fn_8015F7A0() - lbl_8063D578->_d38 >= 2.0) {
                lbl_8063D578->_0c4 = 0xaf;
                fn_80056274();
            } else {
                if (fn_80059A6C(0x80, 1, 0, 1) == 0x80000000) {
                    lbl_8063D578->_0c4 = 0xaf;
                    fn_80056274();
                }
            }
            break;
        case 0xaf:
            fn_800564B8(1, fn_8015F660());
            if (fn_800562F8() != 0) {
                lbl_8063D578->_0c4 = 0xb0;
            }
            break;
        case 0xb0:
            fn_80162FD4();
            lbl_8063D578->_d30.b28 = 0;
            lbl_8063D578->_0c4 = 0xf;
            break;
        case 0xb1:
            fn_8014EAD0();
            lbl_8063D578->_0fe = lbl_8063D578->_0fc;
            lbl_8063D578->_d4c[0] = 0;
            fn_800AA508(0xf, lbl_8063D578->_d4c, 0);
            lbl_8063D578->_0c4 = 0xb2;
            break;
        case 0xb2:
            if (fn_800ABAE8() == 0) {
                fn_800AB9EC();
                fn_8014EAD0();
                if (lbl_8063D578->_0fe != lbl_8063D578->_0fc) {
                    lbl_8063D578->_d48 = 0;
                }
                lbl_8063D578->_0c4 = 0xa6;
            }
            break;
        case 0xb3:
            if (fn_8014EF80() != 0) {
                lbl_8063D578->_d40 = 0;
            } else {
                lbl_8063D578->_d40 = 1;
            }
            fn_8014E964(0xb, 1);
            fn_8014E94C(0xb, 4);
            lbl_8063D578->_0c4 = 0xb4;
            break;
        case 0xb4:
            if (fn_80253DD0(lbl_8063D578->_080[11]) == 3) {
                fn_8014E94C(0xb, 0);
                lbl_8063D578->_0c4 = 0xb5;
            }
            break;
        case 0xb5:
            if (fn_80059A6C(0x4000000, 0, 0, 1) != 0) {
                fn_8005A4CC(1);
                fn_8014E94C(0xb, 1);
                lbl_8063D578->_0c4 = 0xb6;
            }
            break;
        case 0xb6:
            if (fn_80253DD0(lbl_8063D578->_080[11]) == 3) {
                fn_8014E94C(0xb, 3);
                lbl_8063D578->_0c4 = 0xb7;
            }
            break;
        case 0xb7:
            if (fn_80253DD0(lbl_8063D578->_080[11]) == 3) {
                fn_8014E964(0xb, 0);
                lbl_8063D578->_0c4 = 0xa6;
            }
            break;
        case 0xb8:
            fn_8014EAD0();
            fn_8014E964(0xd, 1);
            fn_8014E94C(0xd, 0xe);
            fn_8014E8AC(1);
            fn_8014E964(0x1d, 1);
            fn_8014E94C(0x1d, 6);
            lbl_8063D578->_0f8 = lbl_8063D578->_d48;
            lbl_8063D578->_0fa = lbl_8063D578->_d48;
            lbl_8063D578->_0d4 = 1;
            if (lbl_8063D578->_0f8 + 6 >= lbl_8063D578->_0fc) {
                if (lbl_8063D578->_0fc - 6 >= 0) {
                    lbl_8063D578->_0d4 = 7 - (lbl_8063D578->_0fc - lbl_8063D578->_0f8);
                    lbl_8063D578->_0fa = lbl_8063D578->_0f8 = lbl_8063D578->_0fc - 6;
                } else {
                    lbl_8063D578->_0d4 = lbl_8063D578->_d48 + 1;
                    lbl_8063D578->_0f8 = 0;
                    lbl_8063D578->_0fa = 0;
                }
            }
            lbl_8063D578->_0c4 = 0xb9;
            break;
        case 0xb9:
            if (fn_80253DD0(lbl_8063D578->_080[13]) == 3) {
                lbl_8063D578->_0c4 = 0xba;
                lbl_8063D578->_d30.b30 = 0;
                fn_800598F8(0, 0);
                fn_800599C8(1, 0x50, 0, 7, 2, 0);
                fn_800599C8(2, 1, 0, 7, 3, 0);
                fn_800599C8(3, 2, 0, 8, 4, 0);
                fn_800599C8(4, 3, 0, 8, 5, 0);
                fn_800599C8(5, 4, 0, 8, 6, 0);
                fn_800599C8(6, 5, 0, 0x63, 0x5a, 0);
                fn_800599C8(7, 0, 2, 0, 8, 0);
                fn_800599C8(8, 7, 4, 0, 0x63, 0);
                fn_800599C8(0x63, 8, 6, 0, 0, 0);
                fn_800599C8(0x50, 0, 0, 0, 0, 0);
                fn_800599C8(0x5a, 0, 0, 0, 0, 0);
            }
            break;
        case 0xba: {
            u32 input = fn_80059A6C(0x3f, (u8)lbl_8063D578->_0d4, 0, 1);
            if (input != 0) {
                lbl_8063D578->_0d4 = (u16)input;
                if (input & 0x80000000) {
                    int sound = 0;
                    switch (lbl_8063D578->_0d4) {
                        case 1:
                            if (lbl_8063D578->_0fc >= 1) {
                                fn_8014E94C(0xd, 6);
                                fn_8014E94C(0x1f, 2);
                                fn_8014E94C(0x1d, 4);
                                lbl_8063D578->_0c4 = 0xbc;
                                sound = 1;
                                lbl_8063D578->_102 = 1;
                            }
                            break;
                        case 2:
                            if (lbl_8063D578->_0fc >= 2) {
                                fn_8014E94C(0xd, 7);
                                fn_8014E94C(0x1f, 2);
                                fn_8014E94C(0x1d, 4);
                                lbl_8063D578->_0c4 = 0xbc;
                                sound = 1;
                                lbl_8063D578->_102 = 2;
                            }
                            break;
                        case 3:
                            if (lbl_8063D578->_0fc >= 3) {
                                fn_8014E94C(0xd, 8);
                                fn_8014E94C(0x1f, 2);
                                fn_8014E94C(0x1d, 4);
                                lbl_8063D578->_0c4 = 0xbc;
                                sound = 1;
                                lbl_8063D578->_102 = 3;
                            }
                            break;
                        case 4:
                            if (lbl_8063D578->_0fc >= 4) {
                                fn_8014E94C(0xd, 9);
                                fn_8014E94C(0x1f, 2);
                                fn_8014E94C(0x1d, 4);
                                lbl_8063D578->_0c4 = 0xbc;
                                sound = 1;
                                lbl_8063D578->_102 = 4;
                            }
                            break;
                        case 5:
                            if (lbl_8063D578->_0fc >= 5) {
                                fn_8014E94C(0xd, 0xa);
                                fn_8014E94C(0x1f, 2);
                                fn_8014E94C(0x1d, 4);
                                lbl_8063D578->_0c4 = 0xbc;
                                sound = 1;
                                lbl_8063D578->_102 = 5;
                            }
                            break;
                        case 6:
                            if (lbl_8063D578->_0fc >= 6) {
                                fn_8014E94C(0xd, 0xb);
                                fn_8014E94C(0x1f, 2);
                                fn_8014E94C(0x1d, 4);
                                lbl_8063D578->_0c4 = 0xbc;
                                sound = 1;
                                lbl_8063D578->_102 = 6;
                            }
                            break;
                        case 7:
                            if (lbl_8063D578->_0f8 != 0) {
                                fn_8014E94C(0xd, 0xf);
                                fn_8014E94C(0x1f, 2);
                                fn_8014E94C(0x1d, 4);
                                lbl_8063D578->_0c4 = 0xbb;
                                fn_8000B170(0x223, 0, 1.0f);
                            } else {
                                fn_8000B170(0x222, 0, 1.0f);
                            }
                            break;
                        case 8:
                            if (lbl_8063D578->_0f8 + 6 < lbl_8063D578->_0fc) {
                                fn_8014E94C(0xd, 0x10);
                                fn_8014E94C(0x1f, 2);
                                fn_8014E94C(0x1d, 4);
                                lbl_8063D578->_0c4 = 0xbb;
                                lbl_8063D578->_0fa = lbl_8063D578->_0f8 + 1;
                                lbl_8063D578->_100 = 0x10;
                                fn_8000B170(0x223, 0, 1.0f);
                            } else {
                                fn_8000B170(0x222, 0, 1.0f);
                            }
                            break;
                        case 0x63:
                        case 0xffff:
                            fn_8014E94C(0xd, 0xc);
                            fn_8014E94C(0x1f, 1);
                            fn_8014E94C(0x1d, 4);
                            lbl_8063D578->_0c4 = 0xbc;
                            sound = 2;
                            lbl_8063D578->_0d4 = 0x63;
                            break;
                    }
                    if (sound != 0) {
                        fn_8005A4CC(sound);
                    }
                } else {
                    int sound = 0;
                    switch (input) {
                        case 1:
                            fn_8014E94C(0xd, 0);
                            fn_8014E94C(0x1f, 2);
                            fn_8014E94C(0x1d, 4);
                            sound = 3;
                            if (lbl_8063D578->_0fc >= 1) {
                                lbl_8063D578->_102 = 1;
                            }
                            break;
                        case 2:
                            fn_8014E94C(0xd, 1);
                            fn_8014E94C(0x1f, 2);
                            fn_8014E94C(0x1d, 4);
                            sound = 3;
                            if (lbl_8063D578->_0fc >= 2) {
                                lbl_8063D578->_102 = 2;
                            }
                            break;
                        case 3:
                            fn_8014E94C(0xd, 2);
                            fn_8014E94C(0x1f, 2);
                            fn_8014E94C(0x1d, 4);
                            sound = 3;
                            if (lbl_8063D578->_0fc >= 3) {
                                lbl_8063D578->_102 = 3;
                            }
                            break;
                        case 4:
                            fn_8014E94C(0xd, 3);
                            fn_8014E94C(0x1f, 2);
                            fn_8014E94C(0x1d, 4);
                            sound = 3;
                            if (lbl_8063D578->_0fc >= 4) {
                                lbl_8063D578->_102 = 4;
                            }
                            break;
                        case 5:
                            fn_8014E94C(0xd, 4);
                            fn_8014E94C(0x1f, 2);
                            fn_8014E94C(0x1d, 4);
                            sound = 3;
                            if (lbl_8063D578->_0fc >= 5) {
                                lbl_8063D578->_102 = 5;
                            }
                            break;
                        case 6:
                            fn_8014E94C(0xd, 5);
                            fn_8014E94C(0x1f, 2);
                            fn_8014E94C(0x1d, 4);
                            sound = 3;
                            if (lbl_8063D578->_0fc >= 6) {
                                lbl_8063D578->_102 = 6;
                            }
                            break;
                        case 7:
                            fn_8014E94C(0xd, 0xc);
                            fn_8014E94C(0x1f, 2);
                            fn_8014E94C(0x1d, 0);
                            sound = 3;
                            break;
                        case 8:
                            fn_8014E94C(0xd, 0xc);
                            fn_8014E94C(0x1f, 2);
                            fn_8014E94C(0x1d, 1);
                            sound = 3;
                            break;
                        case 0x63:
                            fn_8014E94C(0xd, 0xc);
                            fn_8014E94C(0x1f, 0);
                            fn_8014E94C(0x1d, 4);
                            sound = 3;
                            break;
                        case 0x50:
                            if (lbl_8063D578->_0f8 != 0) {
                                fn_8014E94C(0xd, 0xf);
                                fn_8014E94C(0x1f, 2);
                                fn_8014E94C(0x1d, 4);
                                lbl_8063D578->_0c4 = 0xbb;
                                fn_8000B170(0x223, 0, 1.0f);
                            } else {
                                fn_8000B170(0x222, 0, 1.0f);
                                fn_8014E94C(0xd, 0);
                                fn_8014E94C(0x1f, 2);
                                fn_8014E94C(0x1d, 4);
                                if (lbl_8063D578->_0fc >= 1) {
                                    lbl_8063D578->_102 = 1;
                                }
                            }
                            fn_8005A438(1);
                            break;
                        case 0x5a:
                            if (lbl_8063D578->_0f8 + 6 < lbl_8063D578->_0fc) {
                                fn_8014E94C(0xd, 0x10);
                                fn_8014E94C(0x1f, 2);
                                fn_8014E94C(0x1d, 4);
                                lbl_8063D578->_0c4 = 0xbb;
                                lbl_8063D578->_0fa = lbl_8063D578->_0f8 + 1;
                                lbl_8063D578->_100 = 0x10;
                                fn_8000B170(0x223, 0, 1.0f);
                            } else {
                                fn_8000B170(0x222, 0, 1.0f);
                                fn_8014E94C(0xd, 5);
                                fn_8014E94C(0x1f, 2);
                                fn_8014E94C(0x1d, 4);
                                if (lbl_8063D578->_0fc >= 6) {
                                    lbl_8063D578->_102 = 6;
                                }
                            }
                            fn_8005A438(6);
                            break;
                    }
                    if (sound != 0) {
                        if (lbl_8063D578->_d30.b30) {
                            fn_8005A4CC(sound);
                        } else {
                            lbl_8063D578->_d30.b30 = 1;
                        }
                    }
                }
            }
            break;
        }
        case 0xbb:
            if (fn_80253DD0(lbl_8063D578->_080[13]) == 3) {
                fn_8014E94C(0xd, 0xc);
                switch (lbl_8063D578->_0d4) {
                    case 7:
                        fn_8014E94C(0x1d, 0);
                        lbl_8063D578->_0fa = lbl_8063D578->_0f8 - 1;
                        lbl_8063D578->_100 = 0xc;
                        break;
                    case 8: fn_8014E94C(0x1d, 1); break;
                    case 0x50:
                        fn_8014E94C(0xd, 0);
                        lbl_8063D578->_0fa = lbl_8063D578->_0f8 - 1;
                        lbl_8063D578->_100 = 0;
                        break;
                    case 0x5a: fn_8014E94C(0xd, 5); break;
                }
                lbl_8063D578->_0c4 = 0xba;
            }
            break;
        case 0xbc:
            if (lbl_8063D578->_0d4 == 0x63) {
                if (fn_80253DD0(lbl_8063D578->_080[31]) == 3) {
                    lbl_8063D578->_0c4 = 0xbd;
                }
            } else {
                if (fn_80253DD0(lbl_8063D578->_080[13]) == 3) {
                    lbl_8063D578->_0c4 = 0xbd;
                }
            }
            if (lbl_8063D578->_0c4 == 0xbd) {
                fn_80253DB0(lbl_8063D578->_080[13], 0xd, 0);
                fn_80253DB0(lbl_8063D578->_080[29], 5, 0);
                fn_8014E8AC(0);
            }
            break;
        case 0xbd:
            if (fn_80253DD0(lbl_8063D578->_080[13]) == 3) {
                fn_8014E964(0xd, 0);
                fn_8014E964(0x1d, 0);
                if (lbl_8063D578->_0d4 == 0x63) {
                    lbl_8063D578->_0c4 = 0xa6;
                } else {
                    lbl_8063D578->_d48 = lbl_8063D578->_0d4 + lbl_8063D578->_0f8 - 1;
                    lbl_8063D578->_0c4 = 0xc1;
                }
            }
            break;
        case 0xc1:
            lbl_8063D578->_0d0 = 9;
            fn_8014E964(0xc, 1);
            fn_8014E94C(0xc, 5);
            fn_8014E8AC(1);
            fn_8014E80C(1);
            lbl_8063D578->_0c4 = 0xc2;
            break;
        case 0xc2:
            if (fn_80253DD0(lbl_8063D578->_080[12]) == 3) {
                fn_800598F8(0, 0);
                fn_800599C8(1, 0, 0, 2, 0, 0);
                fn_800599C8(2, 0, 1, 3, 0, 0);
                fn_800599C8(3, 0, 2, 0x63, 0, 0);
                fn_800599C8(0x63, 0, 3, 0, 0, 0);
                lbl_8063D578->_0c4 = 0xc3;
            }
            break;
        case 0xc3: {
            u32 input = fn_80059A6C(0x29, 0x63, 0, 1);
            if (input != 0) {
                lbl_8063D578->_0d4 = (u16)input;
                if (input & 0x80000000) {
                    int sound = 0;
                    switch (lbl_8063D578->_0d4) {
                        case 1:
                            fn_8014E94C(0xc, 6);
                            fn_8014E94C(0x1f, 2);
                            lbl_8063D578->_0c4 = 0xc4;
                            sound = 1;
                            lbl_8063D578->_0d4 = 1;
                            break;
                        case 2:
                            if (lbl_8063D578->_d48 != 0) {
                                fn_8014E94C(0xc, 0);
                                fn_8014E94C(0x1f, 2);
                                lbl_8063D578->_d48 = lbl_8063D578->_d48 - 1;
                                fn_8000B170(0x223, 0, 1.0f);
                            } else {
                                fn_8000B170(0x222, 0, 1.0f);
                            }
                            break;
                        case 3:
                            if (lbl_8063D578->_d48 != lbl_8063D578->_0fc - 1) {
                                fn_8014E94C(0xc, 1);
                                fn_8014E94C(0x1f, 2);
                                lbl_8063D578->_d48 = lbl_8063D578->_d48 + 1;
                                fn_8000B170(0x223, 0, 1.0f);
                            } else {
                                fn_8000B170(0x222, 0, 1.0f);
                            }
                            break;
                        case 0x63:
                        case 0xffff:
                            fn_8014E94C(0xc, 3);
                            fn_8014E94C(0x1f, 1);
                            lbl_8063D578->_0c4 = 0xc4;
                            sound = 2;
                            lbl_8063D578->_0d4 = 0x63;
                            break;
                    }
                    if (sound != 0) {
                        fn_8005A4CC(sound);
                    }
                } else {
                    switch (input) {
                        case 1:
                            fn_8014E94C(0xc, 2);
                            fn_8014E94C(0x1f, 2);
                            break;
                        case 2:
                            fn_8014E94C(0xc, 0);
                            fn_8014E94C(0x1f, 2);
                            break;
                        case 3:
                            fn_8014E94C(0xc, 1);
                            fn_8014E94C(0x1f, 2);
                            break;
                        case 0x63:
                            fn_8014E94C(0xc, 3);
                            fn_8014E94C(0x1f, 0);
                            break;
                    }
                }
            }
            break;
        }
        case 0xc4:
            if (lbl_8063D578->_0d4 == 0x63) {
                if (fn_80253DD0(lbl_8063D578->_080[31]) == 3) {
                    lbl_8063D578->_0c4 = 0xc5;
                }
            } else {
                if (fn_80253DD0(lbl_8063D578->_080[12]) == 3) {
                    lbl_8063D578->_0c4 = 0xc5;
                }
            }
            if (lbl_8063D578->_0c4 == 0xc5) {
                fn_8014E94C(0xc, 4);
                fn_8014E8AC(0);
                fn_8014E80C(0);
            }
            break;
        case 0xc5:
            if (fn_80253DD0(lbl_8063D578->_080[12]) == 3) {
                fn_8014E964(0xc, 0);
                switch (lbl_8063D578->_0d4) {
                    case 0x63: lbl_8063D578->_0c4 = 0xb8; break;
                    case 1:    lbl_8063D578->_0c4 = 0xc6; break;
                }
            }
            break;
        case 0xc6:
            lbl_8063D578->_0d0 = 0xa;
            fn_8014E964(0x1c, 1);
            fn_8014E94C(0x1c, 6);
            fn_8014E80C(1);
            lbl_8063D578->_0c4 = 0xc7;
            break;
        case 0xc7:
            if (fn_80253DD0(lbl_8063D578->_080[28]) == 3) {
                fn_800598F8(0, 0);
                fn_800599C8(1, 0, 0, 2, 0, 0);
                fn_800599C8(2, 0, 1, 0, 0, 0);
                lbl_8063D578->_0c4 = 0xc8;
            }
            break;
        case 0xc8: {
            u32 input = fn_80059A6C(0, 2, 0, 1);
            if (input != 0) {
                lbl_8063D578->_0d4 = (u16)input;
                if (input & 0x80000000) {
                    switch (lbl_8063D578->_0d4) {
                        case 1:
                            fn_8014E94C(0x1c, 2);
                            lbl_8063D578->_0c4 = 0xc9;
                            lbl_8063D578->_0d4 = 1;
                            break;
                        case 2:
                            fn_8014E94C(0x1c, 3);
                            lbl_8063D578->_0c4 = 0xc9;
                            lbl_8063D578->_0d4 = 2;
                            break;
                    }
                } else {
                    switch (input) {
                        case 1: fn_8014E94C(0x1c, 0); break;
                        case 2: fn_8014E94C(0x1c, 1); break;
                    }
                }
            }
            break;
        }
        case 0xc9:
            if (fn_80253DD0(lbl_8063D578->_080[28]) == 3) {
                fn_8014E80C(0);
                fn_8014E94C(0x1c, 5);
                lbl_8063D578->_0c4 = 0xca;
            }
            break;
        case 0xca:
            if (fn_80253DD0(lbl_8063D578->_080[28]) == 3) {
                fn_8014E964(0x1c, 0);
                if (lbl_8063D578->_0d4 == 1) {
                    fn_80166E50(lbl_8063D578->_3f8[lbl_8063D578->_d48]);
                    lbl_8063D578->_d48 = 0;
                    lbl_8063D578->_0c4 = 0xb8;
                } else {
                    lbl_8063D578->_0c4 = 0xc1;
                }
            }
            break;
        case 0xcb:
            fn_8025009C(lbl_8063D578->_d6c, 0x64, 0xdc, 0x1b8, 0x78, -1, 0, 1);
            lbl_8063D578->_0c4 = 0xcc;
            break;
        case 0xcc:
            if (fn_802502E4(lbl_8063D578->_d6c) == 0) {
                lbl_8063D578->_d6c = 0;
                lbl_8063D578->_0c4 = lbl_8063D578->_d6e;
            }
            break;
        case 0xcd:
            lbl_8063D578->_d42 = 0xb;
            fn_8000B170(0x25f, 0, 1.0f);
            fn_8014E9C8();
            fn_8014E964(0x1b, 1);
            fn_8014E94C(0x1b, 4);
            lbl_8063D578->_0c4 = 0xce;
            break;
        case 0xce:
            if (fn_80253DD0(lbl_8063D578->_080[27]) == 3) {
                lbl_8063D578->_0c4 = 0xcf;
                fn_800598F8(0, 0);
                fn_8014E94C(0x1b, 0);
            }
            break;
        case 0xcf:
            if (fn_80059A6C(0x4000000, 0, 0, 1) != 0) {
                fn_8005A4CC(1);
                fn_8014E94C(0x1b, 1);
                lbl_8063D578->_0c4 = 0xd0;
            }
            break;
        case 0xd0:
            if (fn_80253DD0(lbl_8063D578->_080[27]) == 3) {
                fn_8014E94C(0x1b, 3);
                lbl_8063D578->_0c4 = 0xd1;
            }
            break;
        case 0xd1:
            if (fn_80253DD0(lbl_8063D578->_080[27]) == 3) {
                fn_8014E964(0x1b, 0);
                lbl_8063D578->_0c4 = 9;
                switch (lbl_8063D578->_d84) {
                    case 0:
                        lbl_8063D578->_0c6 = 5;
                        lbl_8063D578->_dda[0] = 0;
                        lbl_8063D578->_0c4 = 9;
                        break;
                    case 1:
                        lbl_8063D578->_0c6 = 5;
                        lbl_8063D578->_dda[0] = 0;
                        lbl_8063D578->_0c4 = 9;
                        break;
                    case 2:
                        lbl_8063D578->_0c6 = 5;
                        lbl_8063D578->_0c4 = 9;
                        break;
                    case 3:
                        lbl_8063D578->_0c6 = 5;
                        lbl_8063D578->_0c4 = 0x50;
                        break;
                    case 4:
                        lbl_8063D578->_0c6 = 5;
                        lbl_8063D578->_0c4 = 0x50;
                        break;
                    case 5:
                        lbl_8063D578->_0c6 = 5;
                        lbl_8063D578->_0c4 = 0x50;
                        break;
                }
            }
            break;
        case 0xd2:
            fn_80007500();
            fn_800097F0();
            lbl_8063D578->_d30.b28 = 0;
            fn_8000B170(0x25f, 0, 1.0f);
            fn_8014E9C8();
            fn_8014E964(6, 1);
            fn_8014E94C(6, 2);
            lbl_8063D578->_0c4 = 0xd3;
            break;
        case 0xd3:
            if (fn_80253DD0(lbl_8063D578->_080[6]) == 3) {
                lbl_8063D578->_d38 = fn_8015F7A0();
                lbl_8063D578->_0c4 = 0xd4;
            }
            break;
        case 0xd4:
            if (fn_80059A6C(0x80, 1, 0, 1) == 0x80000000) {
                lbl_8063D578->_0c4 = 0xd5;
                fn_8014E94C(6, 1);
            }
            break;
        case 0xd5:
            if (fn_80253DD0(lbl_8063D578->_080[6]) == 3) {
                fn_8014E964(6, 0);
                lbl_8063D578->_0c4 = 0xd8;
                if (fn_80164EA8() != 0 && fn_8015E610()) {
                    fn_800097F0();
                    fn_8015E634(6, 1);
                    lbl_8063D578->_0c4 = 0xd6;
                }
            }
            break;
        case 0xd6:
            if (fn_8015E784() != 0) {
                lbl_8063D578->_0c4 = 0xd7;
                lbl_8063D578->_d38 = fn_8015F7A0();
            }
            break;
        case 0xd7:
            fn_800564B8(1, fn_8015F660());
            if (fn_8015F7A0() - lbl_8063D578->_d38 >= 2.0) {
                lbl_8063D578->_0c4 = 0xd8;
            } else {
                if (fn_80059A6C(0x80, 1, 0, 1) == 0x80000000) {
                    lbl_8063D578->_0c4 = 0xd8;
                }
            }
            break;
        case 0xd8:
            lbl_8063D578->_0c4 = 0xd9;
            fn_80056274();
            break;
        case 0xd9:
            if (fn_800562F8() != 0) {
                fn_80057FB4(3);
                if (lbl_8063D578->_d30.b27) {
                    fn_8011F050();
                    lbl_8063D578->_d30.b21 = 0;
                    lbl_8063D578->_d30.b27 = 0;
                }
                fn_800563CC(0);
                fn_800097D8();
                lbl_8063F640->fn_802267A8(0x834);
            }
            break;
    }
    fn_800563CC(0);
    if (fn_8015D4EC() == 0 && lbl_8063D578->_d30.b28) {
        int ended = 0;
        if (fn_80165138() != 0) {
            lbl_8063D578->_d70 = fn_801651A0();
            fn_8016516C();
            if (fn_80165224() != 0) {
                lbl_8063D578->_d74 = fn_801651D4();
            } else {
                lbl_8063D578->_d74 = fn_801651D4();
                ended = 1;
                lbl_8063D578->_d30.b28 = 0;
                fn_80162FD4();
                lbl_8063D578->_0c4 = 0xd2;
                lbl_8063D578->_0c6 = 0;
            }
        }
        if (ended == 0 && !GSrender::sInstance->_unkCondition1() && fn_80162B70() == 0) {
            fn_80140068Disconnect();
        }
    }
    switch (lbl_8063D578->_0c6) {
        case 0x1:
            if (!GSrender::sInstance->_unkCondition1()) {
                fn_80164FEC(lbl_8063D578->_d24->_00010._00, 8);
                fn_8014F214();
                fn_80163134();
                lbl_8063D578->_0c6 = 2;
                lbl_8063D578->_d30.b28 = 1;
                lbl_8063D578->_d30.b26 = 0;
                for (int i = 0; i < 16; i++) {
                    lbl_8063D578->_dda[i] = 0;
                }
            }
            break;
        case 0x2:
            if (fn_801650AC() != 0) {
                fn_8014F214();
                if (fn_80164EA8() != 0) {
                    if (fn_8015E610() != 0) {
                        lbl_8063D578->_0c6 = 3;
                        fn_800097F0();
                        fn_8015E634(7, 1);
                    } else {
                        lbl_8063D578->_0c6 = 5;
                    }
                } else {
                    lbl_8063D578->_0c6 = 5;
                }
            }
            break;
        case 0x3:
            if (fn_8015E784() != 0) {
                lbl_8063D578->_0c6 = 4;
                fn_800097D8();
                lbl_8063D578->_d38 = fn_8015F7A0();
            }
            break;
        case 0x4:
            fn_800564B8(3, fn_8015F660());
            if (fn_8015F7A0() - lbl_8063D578->_d38 >= 2.0) {
                lbl_8063D578->_0c6 = 5;
            } else {
                if (fn_80059A6C(0x80, 1, 0, 1) == 0x80000000) {
                    lbl_8063D578->_0c6 = 5;
                }
            }
            break;
        case 0x5: {
            lbl_8063D578->_d30.b26 = 1;
            fn_800563E0(0);
            switch (lbl_8063D578->_dda[0]) {
                case 1: {
                    int other = lbl_8063D578->_d28->_0008 != 2;
                    fn_8014F214();
                    int count = 0;
                    u32 mask = 1;
                    u32 bits = fn_80162A90(0x282);
                    for (u8 i = 0; i < 32; i++) {
                        if (mask & bits) {
                            count++;
                        }
                        mask <<= 1;
                    }
                    fn_80165434(other, 0x20, count, 0);
                    lbl_8063D578->_0c6 = 6;
                    lbl_8063D578->_dda[0] = 0;
                    break;
                }
                case 2:
                    fn_8014F214();
                    fn_8014F2F8();
                    lbl_8063D578->_0c6 = 0x10;
                    lbl_8063D578->_dda[0] = 0;
                    lbl_8063D578->_dda[1] = 0;
                    break;
                case 3: {
                    fn_80168B04(lbl_8063D578->_470[lbl_8063D578->_d49]._00);
                    int state = fn_801670E4(lbl_8063D578->_3f8[lbl_8063D578->_d49]);
                    const Unk8014F2CC *entry = (const Unk8014F2CC *)fn_8016722C(lbl_8063D578->_3f8[lbl_8063D578->_d49]);
                    if (state != 4 || entry->_00 != fn_80168B0C()) {
                        fn_80140068Fail(0x50ba, 4);
                    } else {
                        fn_8014F270();
                        fn_801653A8(lbl_8063D578->_3f8[lbl_8063D578->_d49]);
                        lbl_8063D578->_0c6 = 0x14;
                        lbl_8063D578->_dda[0] = 0;
                    }
                    break;
                }
            }
            break;
        }
        case 0x6:
            fn_800563CC(1);
            if (fn_801652A0() != 0) {
                lbl_8063D578->_0c6 = 7;
            } else {
                if (fn_80165070() == 0 && fn_80165110() >= 0) {
                    if (fn_80165110() == 1) {
                        fn_8016532C();
                        fn_80140068Error(0x518d, 0);
                    } else {
                        if (fn_80165258() == 0) {
                            lbl_8063D578->_0c6 = 0;
                            lbl_8063D578->_0c4 = 0x40;
                            fn_8016532C();
                        } else {
                            if (fn_801650AC() == 0) {
                                lbl_8063D578->_0c6 = 0xf;
                            }
                        }
                    }
                }
            }
            break;
        case 0x7:
            fn_800563CC(1);
            if (fn_80168858() != 0) {
                if (fn_80168820() != 0) {
                    fn_8016532C();
                    lbl_8063D578->_0c6 = 0;
                    lbl_8063D578->_0c4 = 0xcd;
                    lbl_8063D578->_d30.b22 = 0;
                    lbl_8063D578->_d80 = 0x51f7;
                    lbl_8063D578->_d82 = 0x519e;
                    lbl_8063D578->_d84 = 1;
                    break;
                }
                if (fn_80168818() == 0 && fn_80168900() != 0) {
                    fn_8011C99C(2, fn_80168900());
                    if (fn_80168B38()) {
                        lbl_8063D578->_d28->_0010 = fn_80168A5C();
                    }
                    if (fn_80162A90(0x268) == 0) {
                        fn_8011C99C(1, fn_801689A0());
                    }
                    fn_80140068Receive();
                    lbl_8063D578->_d28->_008a._08 = 0x3c;
                    lbl_8063D578->_0c6 = 8;
                    lbl_8063D578->_0c4 = 0x3b;
                    fn_8000B170(0x261, 0, 1.0f);
                    if (lbl_8063D578->_d42 != 2) {
                        fn_8014E964(0x1b, 1);
                        fn_8014E964(0x1c, 0);
                        fn_8014E964(0x1e, 0);
                    }
                }
            }
            if (fn_80165258() == 0) {
                lbl_8063D578->_0c6 = 5;
                lbl_8063D578->_dda[0] = 1;
            }
            break;
        case 0x8:
            if (fn_80165258() == 0) {
                fn_80140068Error(0x519c, 2);
            }
            break;
        case 0xa:
            fn_80115F6C();
            lbl_8063D578->_d28->_008a._0a = 0;
            lbl_8063D578->_0c6 = 0xb;
            break;
        case 0xb:
            if (fn_800502BC() != 0) {
                lbl_8063D578->_0c6 = 0xc;
                fn_800578BC();
                lbl_8063F640->fn_802267A8(lbl_8063D578->_d28->_0010);
            }
            break;
        case 0xc:
            if (fn_80165258() == 0) {
                switch (fn_80162A90(0x268)) {
                    case 0:
                        lbl_8063D578->_0c4 = 9;
                        lbl_8063D578->_0c6 = 5;
                        break;
                    case 1:
                        fn_8016532C();
                        fn_8014F214();
                        lbl_8063D578->_0c6 = 5;
                        lbl_8063D578->_0c4 = 0x50;
                        lbl_8063D578->_dda[1] = 0;
                        lbl_8063D578->_dda[0] = lbl_8063D578->_d30.b25 ? 2 : 0;
                        break;
                }
            }
            break;
        case 0xf:
            fn_80165224();
            fn_80140068Disconnect();
            break;
        case 0x10:
            if (!fn_80140068Leave()) {
                if (fn_801652A0() != 0) {
                    lbl_8063D578->_0c6 = 0x11;
                } else if (fn_80165258() == 0) {
                    lbl_8063D578->_dda[1] = 1;
                    lbl_8063D578->_dda[0] = 0;
                } else if (fn_801650AC() == 0) {
                    lbl_8063D578->_0c6 = 0x19;
                }
            }
            break;
        case 0x11:
            if (fn_80168858() != 0) {
                if (fn_80168AA8() != fn_80168B0C()) {
                    fn_8016532C();
                    fn_8014F214();
                    lbl_8063D578->_0c6 = 5;
                    lbl_8063D578->_0c4 = 0x50;
                    lbl_8063D578->_dda[1] = 0;
                    lbl_8063D578->_dda[0] = lbl_8063D578->_d30.b25 ? 2 : 0;
                    break;
                }
                if (fn_80168900() != 0) {
                    fn_8011C99C(2, fn_80168900());
                    fn_80140068Receive();
                    lbl_8063D578->_0c6 = 0x12;
                    lbl_8063D578->_0c4 = 0x96;
                    fn_8000B170(0x261, 0, 1.0f);
                }
            }
            if (fn_80165258() == 0) {
                switch (lbl_8063D578->_0c4) {
                    case 0x5a:
                    case 0x5b:
                    case 0x69:
                    case 0x6a:
                        lbl_8063D578->_0c6 = 0x10;
                        lbl_8063D578->_dda[0] = 0;
                        break;
                    default:
                        lbl_8063D578->_0c6 = 0x10;
                        lbl_8063D578->_0c4 = 0x50;
                        lbl_8063D578->_dda[1] = 1;
                        lbl_8063D578->_dda[0] = lbl_8063D578->_d30.b25 ? 2 : 0;
                        break;
                }
            }
            break;
        case 0x12:
            if (fn_80165258() == 0) {
                fn_80140068Fail(0x519c, 3);
            }
            break;
        case 0x14: {
            fn_800563CC(1);
            if (fn_801652A0() != 0) {
                lbl_8063D578->_0c6 = 0x15;
            } else if (fn_80165258() == 0) {
                fn_80140068Fail(0x50ba, 4);
            } else {
                int state = fn_801670E4(lbl_8063D578->_3f8[lbl_8063D578->_d49]);
                const Unk8014F2CC *entry = (const Unk8014F2CC *)fn_8016722C(lbl_8063D578->_3f8[lbl_8063D578->_d49]);
                if (state != 4 || entry->_00 != fn_80168B0C()) {
                    fn_80140068Fail(0x50ba, 4);
                } else if (fn_801650AC() == 0) {
                    lbl_8063D578->_0c6 = 0x19;
                }
            }
            break;
        }
        case 0x15:
            if (fn_80168858() != 0) {
                if (fn_80168AA8() != fn_80168B0C()) {
                    fn_80140068Fail(0x50ba, 4);
                    break;
                }
                if (fn_80168900() != 0) {
                    fn_8011C99C(2, fn_80168900());
                    fn_80140068Receive();
                    lbl_8063D578->_0c6 = 0x16;
                    lbl_8063D578->_0c4 = 0x89;
                    fn_8000B170(0x261, 0, 1.0f);
                }
            }
            if (fn_80165258() == 0) {
                fn_80140068Fail(0x50ba, 5);
            }
            break;
        case 0x16:
            if (fn_80165258() == 0) {
                fn_80140068Fail(0x519c, 5);
            }
            break;
        case 0x19:
            fn_80165224();
            fn_80140068Disconnect();
            break;
    }
    if (lbl_8063D578->_d30.b31) {
        fn_800578BC();
    }
}

// TODO Updates the timed states 0xA4 and 0xA5 of the screen.
void fn_80149234() {
    Unk8063D578 *g;
    switch (lbl_8063D578->_0c4) {
        case 0xa4:
            fn_8000B170(0x222, 0, 1.0f);
            lbl_8063D578->_ef4 = lbl_8063D578->_d28->_1ffc[0]._1fc[lbl_8063D578->_d4a].boxMon();
            fn_801558F0(lbl_8063D578->_ef0, lbl_8063D578->_ef4);
            g = lbl_8063D578;
            g->_d38 = fn_8015F7A0();
            g->_0c4 = 0xa5;
            break;
        case 0xa5:
            fn_801558F0(lbl_8063D578->_ef0, lbl_8063D578->_ef4);
            g = lbl_8063D578;
            if (fn_8015F7A0() - g->_d38 >= 1.0) {
                if (fn_8015F7A0() - g->_d38 >= 5.0) {
                    g->_0c4 = 0x9d;
                }
                if (fn_80059A6C(0x80, 0, 0, 1) == 0x80000000) {
                    lbl_8063D578->_0c4 = 0x9d;
                }
            }
            break;
    }
}

// TODO First element callback of layout 0; reads the element id and does nothing else.
void fn_80149348(s16 handle, Unk8025402C *element) {
    u8 buf[8];
    fn_80253E8C(handle, element, 3, buf);
}

// TODO Second element callback of layout 0; reads the element id and does nothing else.
void fn_80149374(s16 handle, Unk802540F8 *element) {
    u8 buf[8];
    fn_80253EDC(handle, element, 3, buf);
}

// TODO First element callback of layout 1; sets the texts of its elements or dims them.
void fn_801493A0(s16 handle, Unk8025402C *element) {
    int v;
    fn_80253E8C(handle, element, 3, &v);
    switch (v) {
        case 1: {
            int id = 0;
            switch (lbl_8063D578->_0d4) {
                case 1: id = 0x50be; break;
                case 2: id = 0x50bf; break;
                case 3: id = 0x50c1; break;
            }
            fn_80253EB4(handle, element, 2, id);
            break;
        }
        case 9:
        case 10:
        case 13:
        case 14: fn_80253EB4(handle, element, 2, 0); break;
        case 16: fn_80253EB4(handle, element, 2, 0x50c0); break;
    }
}

// TODO Second element callback of layout 1; draws the texts and icons of its elements.
void fn_80149488(s16 handle, Unk802540F8 *element) {
    int v;
    u8 buf[0x28];
    fn_80253EDC(handle, element, 3, &v);
    switch (v) {
        case 4:
            fn_80253EDC(handle, element, 6, buf);
            fn_80059A3C(1, buf);
            break;
        case 5:
            fn_80253EDC(handle, element, 6, buf);
            fn_80059A3C(2, buf);
            break;
        case 6:
            fn_80253EDC(handle, element, 6, buf);
            fn_80059A3C(3, buf);
            break;
        case 10: fn_8014FC0C(handle, element, 0x50bc); break;
        case 14: fn_8014FC0C(handle, element, 0x50bd); break;
        case 9:  fn_8014FC0C(handle, element, 0x51de); break;
        case 13: fn_8014FC0C(handle, element, 0x51de); break;
    }
}

// TODO First element callback of layout 2; sets the texts of its elements or dims them.
void fn_801495A8(s16 handle, Unk8025402C *element) {
    int v;
    fn_80253E8C(handle, element, 3, &v);
    switch (v) {
        case 5: fn_80253EB4(handle, element, 2, 0x50c4); break;
        case 8: fn_80253EB4(handle, element, 2, 0x50c5); break;
    }
}

// TODO Second element callback of layout 2; draws the texts and icons of its elements.
void fn_80149630(s16 handle, Unk802540F8 *element) {
    int v;
    Unk80149630 buf;
    fn_80253EDC(handle, element, 3, &v);
    switch (v) {
        case 1:
            fn_80253EDC(handle, element, 6, &buf);
            fn_80059A3C(1, &buf);
            break;
        case 2:
            fn_80253EDC(handle, element, 6, &buf);
            fn_80059A3C(2, &buf);
            break;
        case 4:
            fn_80253EDC(handle, element, 6, &buf);
            fn_800E71B0(0, buf._00);
            break;
    }
}

// TODO First element callback of layout 3; sets the texts of its elements or dims them.
void fn_80149744(s16 handle, Unk8025402C *element) {
    int v;
    fn_80253E8C(handle, element, 3, &v);
    switch (v) {
        case 5: fn_80253EB4(handle, element, 2, 0x50e8); break;
        case 7: fn_80253EB4(handle, element, 2, 0x50e9); break;
        case 9: fn_80253EB4(handle, element, 2, 0x50ea); break;
    }
}

// TODO Second element callback of layout 3; draws the texts and icons of its elements.
void fn_801497F0(s16 handle, Unk802540F8 *element) {
    int v;
    u8 buf[0x28];
    fn_80253EDC(handle, element, 3, &v);
    switch (v) {
        case 1:
            fn_80253EDC(handle, element, 6, buf);
            fn_80059A3C(1, buf);
            break;
        case 2:
            fn_80253EDC(handle, element, 6, buf);
            fn_80059A3C(2, buf);
            break;
        case 3:
            fn_80253EDC(handle, element, 6, buf);
            fn_80059A3C(3, buf);
            break;
    }
}

// TODO First element callback of layout 4; reads the element id and does nothing else.
void fn_801498C0(s16 handle, Unk8025402C *element) {
    u8 buf[8];
    fn_80253E8C(handle, element, 3, buf);
}

// TODO Second element callback of layout 4; reads the element id and does nothing else.
void fn_801498EC(s16 handle, Unk802540F8 *element) {
    u8 buf[8];
    fn_80253EDC(handle, element, 3, buf);
}

// TODO First element callback of layout 5; reads the element id and does nothing else.
void fn_80149918(s16 handle, Unk8025402C *element) {
    u8 buf[8];
    fn_80253E8C(handle, element, 3, buf);
}

// TODO Second element callback of layout 5; reads the element id and does nothing else.
void fn_80149944(s16 handle, Unk802540F8 *element) {
    u8 buf[8];
    fn_80253EDC(handle, element, 3, buf);
}

// TODO First element callback of layout 6; reads the element id and does nothing else.
void fn_80149970(s16 handle, Unk8025402C *element) {
    u8 buf[8];
    fn_80253E8C(handle, element, 3, buf);
}

// TODO Second element callback of layout 6; draws the message of the network error code at 0xD74.
// The code only proves that the ranges left to the default text exist: it does not show the starts
// 31000, 54000 and 80000, nor the end 80999.
void fn_8014999C(s16 handle, Unk802540F8 *element) {
    int v;
    f32 buf[8];
    fn_80253EDC(handle, element, 3, &v);
    fn_80253EDC(handle, element, 6, buf);
    u32 color;
    int x = buf[0];
    int y = buf[4];
    s16 w = buf[1] - buf[0];
    s16 h = buf[6] - buf[4];
    color = element->_0c._5 | 0xFFFFFF00;
    switch (v) {
        case 2: break;
        case 3: {
            int connected = fn_801650AC() != 0;
            int id;
            switch (lbl_8063D578->_d74) {
                case 20100:           id = 0x5199; break;
                case 20102 ... 20107:
                case 20109:
                case 20111 ... 20999: id = 0x5191; break;
                case 20101:
                case 23000 ... 23999: id = 0x5192; break;
                case 20108:           id = 0x5193; break;
                case 20110:           id = 0x5194; break;
                case 50100 ... 50499:
                case 51000 ... 51099:
                case 51300 ... 51499:
                case 52000 ... 52299: id = 0x5199; break;
                case 80430:           id = 0x519a; break;
                case 24000 ... 25999:
                case 31000 ... 31999:
                case 54000 ... 54099:
                case 80000 ... 80429:
                case 80431 ... 80999:
                default:              id = connected ? 0x519c : 0x519b; break;
            }
            fn_80250134((u16)id, x, y - 9, w, h, color);
            if (!connected && lbl_8063D578->_d74 != 0) {
                fn_8015C308(0x17, reinterpret_cast<const void *>(lbl_8063D578->_d74));
                fn_80250134(0x519d, x, y + 0x8c, w, h, color);
            }
            break;
        }
    }
}

// TODO First element callback of layout 7; sets the texts of its elements or dims them.
void fn_80149C0C(s16 handle, Unk8025402C *element) {
    int v;
    u16 idx = 0xffff;
    fn_80253E8C(handle, element, 3, &v);
    switch (v) {
        case 15:
            if (lbl_8063D578->_0fc < 2) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
        case 20:
            if (lbl_8063D578->_0fc < 3) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
        case 25:
            if (lbl_8063D578->_0fc < 4) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
        case 9:  idx = lbl_8063D578->_0f8 - 1; break;
        case 14: idx = lbl_8063D578->_0f8; break;
        case 19: idx = lbl_8063D578->_0f8 + 1; break;
        case 24: idx = lbl_8063D578->_0f8 + 2; break;
        case 29: idx = lbl_8063D578->_0f8 + 3; break;
    }
    if (idx < lbl_8063D578->_0fc) {
        if (lbl_8063D578->_c68[idx] != 4) {
            fn_80253EB4(handle, element, 1, 0);
        }
    } else if (idx < 4) {
        fn_80253EB4(handle, element, 1, 0);
    }
    Unk8063D578 *g = lbl_8063D578;
    if (g->_0f8 != g->_0fa && g->_100 == fn_80253DE0(handle)) {
        lbl_8063D578->_0f8 = lbl_8063D578->_0fa;
    }
}

// TODO Second element callback of layout 7; draws the texts and icons of its elements.
void fn_80149E18(s16 handle, Unk802540F8 *element) {
    u32 color;
    int x;
    int y;
    s16 w;
    s16 h;
    u16 idxA = 0xffff;
    u16 idxB = idxA;
    u16 idxC = idxA;
    int flag = 0;
    int v;
    f32 buf[8];
    fn_80253EDC(handle, element, 3, &v);
    fn_80253EDC(handle, element, 6, buf);
    x = buf[0];
    y = buf[4];
    w = buf[1] - buf[0];
    h = buf[6] - buf[4];
    color = element->_0c._5 | 0xFFFFFF00;
    switch ((u32)v) {
        case 1:  fn_80059A3C(1, buf); break;
        case 2:  fn_80059A3C(2, buf); break;
        case 3:  fn_80059A3C(3, buf); break;
        case 4:  fn_80059A3C(4, buf); break;
        case 7:  idxA = lbl_8063D578->_0f8 - 1; break;
        case 12: idxA = lbl_8063D578->_0f8; break;
        case 17: idxA = lbl_8063D578->_0f8 + 1; break;
        case 22: idxA = lbl_8063D578->_0f8 + 2; break;
        case 27: idxA = lbl_8063D578->_0f8 + 3; break;
        case 6:
            flag = 1;
            idxB = lbl_8063D578->_0f8 - 1;
            break;
        case 11:
            flag = 1;
            idxB = lbl_8063D578->_0f8;
            break;
        case 16:
            flag = 1;
            idxB = lbl_8063D578->_0f8 + 1;
            break;
        case 21:
            flag = 1;
            idxB = lbl_8063D578->_0f8 + 2;
            break;
        case 26:
            flag = 1;
            idxB = lbl_8063D578->_0f8 + 3;
            break;
        case 8:  idxC = lbl_8063D578->_0f8 - 1; break;
        case 13: idxC = lbl_8063D578->_0f8; break;
        case 18: idxC = lbl_8063D578->_0f8 + 1; break;
        case 23: idxC = lbl_8063D578->_0f8 + 2; break;
        case 28: idxC = lbl_8063D578->_0f8 + 3; break;
    }
    if (idxA < (lbl_8063D578->_0fc)) {
        if (lbl_8063D578->_104[idxA] == 0) {
            fn_80250134(0x50f0, x, y, w, h, color);
        } else {
            fn_8015C308(0xe, lbl_8063D578->_17c[idxA]);
            fn_80250134(0x50d2, x, y, w, h, color);
        }
    }
    if (flag && idxB >= lbl_8063D578->_0fc) {
        fn_80253F04(handle, element, 2, 0);
    }
    if (idxC < (lbl_8063D578->_0fc)) {
        switch (lbl_8063D578->_c68[idxC]) {
            case 0: fn_80250134(0x51a1, x, y, w, h, color); break;
            case 1: fn_80250134(0x50ac, x, y, w, h, color); break;
            case 2:
            case 3: fn_80250134(0x50af, x, y, w, h, color); break;
            case 4: fn_80250134(0x50ad, x, y, w, h, color); break;
            case 5: fn_80250134(0x50ae, x, y, w, h, color); break;
        }
    }
}

// TODO First element callback of layout 8; sets the texts of its elements or dims them.
void fn_8014A1E8(s16 handle, Unk8025402C *element) {
    int v;
    fn_80253E8C(handle, element, 3, &v);
    switch (v) {
        case 10:
            if (lbl_8063D578->_d30.b25) {
                fn_80253EB4(handle, element, 2, 0x51a2);
            } else {
                fn_80253EB4(handle, element, 2, 0x51a3);
            }
            break;
        case 5:
            if (lbl_8063D578->_d30.b25) {
                fn_80253EB4(handle, element, 2, 0x50d1);
            } else {
                fn_80253EB4(handle, element, 2, 0x50d0);
            }
            break;
    }
}

// TODO Second element callback of layout 8; draws the texts and icons of its elements.
void fn_8014A2C0(s16 handle, Unk802540F8 *element) {
    int v;
    f32 buf[8];
    fn_80253EDC(handle, element, 3, &v);
    fn_80253EDC(handle, element, 6, buf);
    u32 color;
    int x = buf[0];
    int y = buf[4];
    s16 w = buf[1] - buf[0];
    s16 h = buf[6] - buf[4];
    color = element->_0c._5 | 0xFFFFFF00;
    switch ((u32)v) {
        case 1:
            fn_8015C308(8, reinterpret_cast<const void *>(lbl_8063D578->_0fc));
            fn_80250134(0x3ed, x, y, w, h, color);
            break;
        case 3: fn_80059A3C(5, buf); break;
        case 9:
            fn_8015C308(0xe, lbl_8063D578->_d24->_00010._00);
            fn_80250134(0x50da, x, y, w, h, color);
            break;
        case 6:
            if (lbl_8063D578->_d21 != 1) {
                int id = 0;
                switch (lbl_8063D578->_d1c) {
                    case 0: id = 0x50b1; break;
                    case 1: id = 0x50b0; break;
                    case 4: id = 0x50b2; break;
                }
                if (id != 0) {
                    fn_8015C308(0xe, lbl_8063D578->_17c[lbl_8063D578->_d20]);
                    fn_8015C308(0x10, fn_802502F4(id));
                    fn_80250134(0x50dc, x + lbl_8063D578->_d22, y, w, h, color);
                }
                if (!GSrender::sInstance->_unkCondition1()) {
                    lbl_8063D578->_d22 -= 3;
                }
                if (lbl_8063D578->_d22 < -0x352) {
                    lbl_8063D578->_d22 = 0x352;
                    lbl_8063D578->_d21++;
                }
            }
            break;
    }
}

// TODO First element callback of layout 10; sets the texts of its elements or dims them.
void fn_8014A510(s16 handle, Unk8025402C *element) {
    int v;
    fn_80253E8C(handle, element, 3, &v);
    switch (v) {
        case 3:
            if (lbl_8063D578->_c68[lbl_8063D578->_d49] == 4) {
                fn_80253EB4(handle, element, 2, 0x50df);
            }
            break;
        case 8:
            fn_80253EB4(handle, element, 2, 0x50de);
            switch (lbl_8063D578->_c68[lbl_8063D578->_d49]) {
                case 0: fn_80253EB4(handle, element, 2, 0x51a1); break;
                case 1: fn_80253EB4(handle, element, 2, 0x50ac); break;
                case 2:
                case 3: fn_80253EB4(handle, element, 2, 0x50af); break;
                case 4: fn_80253EB4(handle, element, 2, 0x50ad); break;
                case 5: fn_80253EB4(handle, element, 2, 0x50ae); break;
            }
            break;
        case 6:
            if (lbl_8063D578->_c68[lbl_8063D578->_d49] == 4) {
                if (lbl_8063D578->_470[lbl_8063D578->_d49]._08 == 2) {
                    fn_80253EB4(handle, element, 2, 0x50b3);
                } else {
                    fn_80253EB4(handle, element, 2, 0x50b4);
                }
            }
            break;
        case 11:
        case 13:
        case 14:
            if (lbl_8063D578->_c68[lbl_8063D578->_d49] != 4) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
    }
}

// TODO Second element callback of layout 10; draws the texts and icons of its elements.
void fn_8014A71C(s16 handle, Unk802540F8 *element) {
    int v;
    f32 buf[8];
    fn_80253EDC(handle, element, 3, &v);
    fn_80253EDC(handle, element, 6, buf);
    u32 color;
    int x = buf[0];
    int y = buf[4];
    s16 w = buf[1] - buf[0];
    s16 h = buf[6] - buf[4];
    color = element->_0c._5 | 0xFFFFFF00;
    switch ((u32)v) {
        case 12:
            if (lbl_8063D578->_c68[lbl_8063D578->_d49] != 4) {
                color = element->_0c._5 | 0x7f7f7f00;
            }
            fn_80250134(0x50e3, x, y, w, h, color);
            break;
        case 15:
            if (lbl_8063D578->_c68[lbl_8063D578->_d49] != 4) {
                color = element->_0c._5 | 0x7f7f7f00;
            }
            fn_80250134(0x50e4, x, y, w, h, color);
            break;
        case 1:
            if (lbl_8063D578->_c68[lbl_8063D578->_d49] != 4) {
                buf[7] = 0.0f;
                buf[6] = 0.0f;
                buf[5] = 0.0f;
                buf[4] = 0.0f;
                buf[3] = 0.0f;
                buf[2] = 0.0f;
                buf[1] = 0.0f;
                buf[0] = 0.0f;
            }
            fn_80059A3C(1, buf);
            break;
        case 2:
            if (lbl_8063D578->_c68[lbl_8063D578->_d49] != 4) {
                buf[7] = 0.0f;
                buf[6] = 0.0f;
                buf[5] = 0.0f;
                buf[4] = 0.0f;
                buf[3] = 0.0f;
                buf[2] = 0.0f;
                buf[1] = 0.0f;
                buf[0] = 0.0f;
            }
            fn_80059A3C(2, buf);
            break;
        case 4:
            if (lbl_8063D578->_c68[lbl_8063D578->_d49] == 4) {
                int id;
                memset(lbl_8063D578->_efe, 0, 0x28);
                switch (lbl_8063D578->_470[lbl_8063D578->_d49]._1a) {
                    case 0: id = 0x3069; break;
                    case 1: id = 0x306a; break;
                    case 2: id = 0x306b; break;
                    default:
                        fn_8015C308(0xf, lbl_8063D578->_470[lbl_8063D578->_d49]._1c);
                        id = 0x3f9;
                        break;
                }
                fn_802503D8(id, lbl_8063D578->_efe);
                fn_8015C308(0xe, lbl_8063D578->_efe);
                fn_80250134(0x50dd, x, y, w, h, color);
            }
            break;
        case 5:
            if (lbl_8063D578->_c68[lbl_8063D578->_d49] == 4) {
                int saved = lbl_8063D578->_d28->_0010;
                lbl_8063D578->_d28->_0010 = lbl_8063D578->_470[lbl_8063D578->_d49]._04;
                fn_8014F164();
                fn_80250134(0x50dd, x, y, w, h, color);
                lbl_8063D578->_d28->_0010 = saved;
            }
            break;
        case 7:
            if (lbl_8063D578->_104[lbl_8063D578->_d49] == 0) {
                fn_80250134(0x50f0, x, y, w, h, color);
            } else {
                fn_8015C308(0xe, lbl_8063D578->_17c[lbl_8063D578->_d49]);
                fn_80250134(0x50dd, x, y, w, h, color);
            }
            break;
    }
}

// TODO First element callback of layout 11; sets the texts of its elements or dims them.
void fn_8014AAA4(s16 handle, Unk8025402C *element) {
    u32 v;
    fn_80253E8C(handle, element, 3, &v);
    switch (lbl_8063D578->_d40) {
        case 1:
            if (v == 7) {
                fn_80253EB4(handle, element, 2, 0x510c);
                break;
            }
        case 0:
            switch (v) {
                case 3: fn_80253EB4(handle, element, 2, 0x510a); break;
                case 9: fn_80253EB4(handle, element, 2, 0x50ab); break;
            }
            break;
    }
}

// TODO Second element callback of layout 11; draws the texts and icons of its elements.
void fn_8014AB70(s16 handle, Unk802540F8 *element) {
    u32 v;
    fn_80253EDC(handle, element, 3, &v);
    switch (lbl_8063D578->_d40) {
        case 0:
            if (v == 5) {
                Unk8063D578 *g = lbl_8063D578;
                GScolor<u8> col;
                u16 arr[15];
                col.r = 0xff;
                col.g = 0xff;
                col.b = 0xff;
                col.a = element->_0c._5;
                for (int i = 0; i < 4; i++) {
                    arr[i] = g->_0d8[i];
                    arr[i + 5] = g->_0d8[i + 4];
                    arr[i + 10] = g->_0d8[i + 8];
                }
                arr[4] = 0x2d;
                arr[9] = 0x2d;
                arr[14] = 0;
                fn_8015C308(0xe, arr);
                fn_802504A0(0x510b, 0x140, 0xe6, col, 0.5f, 0x84);
            }
            break;
    }
}

// TODO First element callback of layout 12; sets the texts of its elements or dims them.
void fn_8014AC84(s16 handle, Unk8025402C *element) {
    int v;
    fn_80253E8C(handle, element, 3, &v);
    switch (v) {
        case 9:  fn_80253EB4(handle, element, 2, 0x50fb); break;
        case 10: fn_80253EB4(handle, element, 2, 0x50fc); break;
        case 12: fn_80253EB4(handle, element, 2, 0x50fd); break;
        case 14: fn_80253EB4(handle, element, 2, 0x50fe); break;
        case 16: fn_80253EB4(handle, element, 2, 0x50ff); break;
        case 18: fn_80253EB4(handle, element, 2, 0x5100); break;
        case 20: fn_80253EB4(handle, element, 2, 0x5101); break;
        case 6:
            if (lbl_8063D578->_d48 == 0) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
        case 7:
            if (lbl_8063D578->_d48 == lbl_8063D578->_0fc - 1) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
    }
}

// TODO Second element callback of layout 12; draws the texts of the entry selected at 0xD48.
void fn_8014AE08(s16 handle, Unk802540F8 *element) {
    u32 v;
    f32 buf[8];
    fn_80253EDC(handle, element, 3, &v);
    fn_80253EDC(handle, element, 6, buf);
    u32 color;
    int x = buf[0];
    int y = buf[4];
    s16 w = buf[1] - buf[0];
    s16 h = buf[6] - buf[4];
    color = element->_0c._5 | 0xFFFFFF00;
    switch (v) {
        case 0: break;
        case 9:
            element->_38[4] -= 15.0f;
            element->_38[5] -= 15.0f;
            element->_38[6] -= 15.0f;
            element->_38[7] -= 15.0f;
            break;
        case 1: fn_80059A3C(1, buf); break;
        case 2: fn_80059A3C(2, buf); break;
        case 3: fn_80059A3C(3, buf); break;
        case 11:
            fn_8015CC78(lbl_8063D578->_d48 + 1, 2, 0xe, 1);
            fn_80250134(0x5102, x, y, w, h, color);
            break;
        case 13:
            if (lbl_8063D578->_104[lbl_8063D578->_d48] == 0) {
                fn_80250134(0x50f0, x, y, w, h, color);
            } else {
                fn_8015C308(0xe, lbl_8063D578->_17c[lbl_8063D578->_d48]);
                fn_80250134(0x5103, x, y, w, h, color);
            }
            break;
        case 15:
            if (lbl_8063D578->_104[lbl_8063D578->_d48] == 0) {
                fn_80250134(0x50f4, x, y, w, h, color);
            } else if (lbl_8063D578->_360[lbl_8063D578->_d48] == 0) {
                fn_80250134(0x50f4, x, y, w, h, color);
            } else {
                OSCalendarTime time;
                OSTicksToCalendarTime(OS_TIMER_CLOCK * (OSTime)(u32)lbl_8063D578->_360[lbl_8063D578->_d48], &time);
                fn_8015C308(8, reinterpret_cast<const void *>(time.mday));
                fn_80250134(0x3ed, x, y, w, h, color);
                x += (u16)fn_80250398(0x3ed, 1, 0);
                x += fn_80058BFC(x, y, color);
                fn_80250134(fn_80058BCC((u16)(time.mon + 1)), x, y, w, h, color);
            }
            break;
        case 17:
            if (lbl_8063D578->_104[lbl_8063D578->_d48] == 0) {
                fn_80250134(0x50f2, x, y, w, h, color);
            } else if (lbl_8063D578->_1f4[lbl_8063D578->_d48] == 0) {
                fn_80250134(0x50f3, x, y, w, h, color);
            } else {
                fn_8015C308(0x18, reinterpret_cast<const void *>(lbl_8063D578->_1f4[lbl_8063D578->_d48]));
                fn_80250134(0x50f1, x, y, w, h, color);
            }
            break;
        case 19:
            if (lbl_8063D578->_104[lbl_8063D578->_d48] != 0) {
                if (lbl_8063D578->_3d8[lbl_8063D578->_d48] != 0) {
                    fn_80250134(0x5107, x, y, w, h, color);
                } else {
                    fn_80250134(0x5106, x, y, w, h, color);
                }
            }
            break;
        case 21: {
            u16 digits[17];
            u16 arr[17];
            for (u16 i = 0; i < 12; i++) {
                digits[i] = lbl_8063D578->_270[lbl_8063D578->_d48] % lbl_8041D468[i] / lbl_8041D468[i + 1] + 0x30;
            }
            digits[12] = 0;
            for (int i = 0; i < 4; i++) {
                arr[i] = digits[i];
                arr[i + 5] = digits[i + 4];
                arr[i + 10] = digits[i + 8];
            }
            arr[4] = 0xff0d;
            arr[9] = 0xff0d;
            arr[14] = 0;
            fn_8015C308(0xe, arr);
            fn_80250134(0x5108, x, y, w, h, color);
            break;
        }
    }
}

// TODO First element callback of layout 13; sets the texts of its elements or dims them.
void fn_8014B41C(s16 handle, Unk8025402C *element) {
    int v;
    fn_80253E8C(handle, element, 3, &v);
    switch (v) {
        case 4: fn_80253EB4(handle, element, 2, 0x50e7); break;
        case 2: fn_80253EB4(handle, element, 1, 0); break;
        case 9:
            if (lbl_8063D578->_0fc < 1) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
        case 13:
            if (lbl_8063D578->_0fc < 2) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
        case 17:
            if (lbl_8063D578->_0fc < 3) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
        case 21:
            if (lbl_8063D578->_0fc < 4) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
        case 25:
            if (lbl_8063D578->_0fc < 5) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
        case 29:
            if (lbl_8063D578->_0fc < 6) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
    }
    Unk8063D578 *g = lbl_8063D578;
    if (g->_0f8 != g->_0fa && g->_100 == fn_80253DE0(handle)) {
        lbl_8063D578->_0f8 = lbl_8063D578->_0fa;
    }
}

// TODO Second element callback of layout 13; draws the texts and icons of its elements.
void fn_8014B634(s16 handle, Unk802540F8 *element) {
    u32 color;
    int x;
    int y;
    s16 w;
    s16 h;
    u16 idxA = 0xffff;
    u16 idxB = idxA;
    u16 idxC = idxA;
    u32 v;
    f32 buf[8];
    fn_80253EDC(handle, element, 3, &v);
    switch (v) {
        case 2: {
            fn_80253EDC(handle, element, 6, buf);
            color = element->_0c._5 | 0xFFFFFF00;
            x = buf[0];
            y = buf[4];
            w = buf[1] - buf[0];
            h = buf[6] - buf[4];
            if (lbl_8063D578->_0fc != 0) {
                fn_8015C308(0x1b, reinterpret_cast<const void *>(lbl_8063D578->_0f8 + lbl_8063D578->_102));
            } else {
                fn_8015C308(0x1b, 0);
            }
            fn_8015C308(0x1c, reinterpret_cast<const void *>(lbl_8063D578->_0fc));
            fn_80250134(0x43e3, x, y, w, h, color);
            break;
        }
        case 33:
            fn_80253EDC(handle, element, 6, buf);
            fn_80059A3C(1, buf);
            break;
        case 34:
            fn_80253EDC(handle, element, 6, buf);
            fn_80059A3C(2, buf);
            break;
        case 35:
            fn_80253EDC(handle, element, 6, buf);
            fn_80059A3C(3, buf);
            break;
        case 36:
            fn_80253EDC(handle, element, 6, buf);
            fn_80059A3C(4, buf);
            break;
        case 37:
            fn_80253EDC(handle, element, 6, buf);
            fn_80059A3C(5, buf);
            break;
        case 38:
            fn_80253EDC(handle, element, 6, buf);
            fn_80059A3C(6, buf);
            break;
        case 6:  idxA = lbl_8063D578->_0f8 - 1; break;
        case 10: idxA = lbl_8063D578->_0f8; break;
        case 14: idxA = lbl_8063D578->_0f8 + 1; break;
        case 18: idxA = lbl_8063D578->_0f8 + 2; break;
        case 22: idxA = lbl_8063D578->_0f8 + 3; break;
        case 26: idxA = lbl_8063D578->_0f8 + 4; break;
        case 30: idxA = lbl_8063D578->_0f8 + 5; break;
        case 7:  idxB = lbl_8063D578->_0f8 - 1; break;
        case 11: idxB = lbl_8063D578->_0f8; break;
        case 15: idxB = lbl_8063D578->_0f8 + 1; break;
        case 19: idxB = lbl_8063D578->_0f8 + 2; break;
        case 23: idxB = lbl_8063D578->_0f8 + 3; break;
        case 27: idxB = lbl_8063D578->_0f8 + 4; break;
        case 31: idxB = lbl_8063D578->_0f8 + 5; break;
        case 8:  idxC = lbl_8063D578->_0f8 - 1; break;
        case 12: idxC = lbl_8063D578->_0f8; break;
        case 16: idxC = lbl_8063D578->_0f8 + 1; break;
        case 20: idxC = lbl_8063D578->_0f8 + 2; break;
        case 24: idxC = lbl_8063D578->_0f8 + 3; break;
        case 28: idxC = lbl_8063D578->_0f8 + 4; break;
        case 32: idxC = lbl_8063D578->_0f8 + 5; break;
    }
    if (idxA < (lbl_8063D578->_0fc)) {
        color = element->_0c._5 | 0xFFFFFF00;
        if (lbl_8063D578->_104[idxA] == 0) {
            color = element->_0c._5 | 0xffcf5f00;
        }
        fn_80253EDC(handle, element, 6, buf);
        x = buf[0];
        y = buf[4];
        w = buf[1] - buf[0];
        h = buf[6] - buf[4];
        fn_8015CC78(idxA + 1, 2, 0xe, 1);
        fn_80250134(0x50ec, x, y, w, h, color);
        fn_80250134(0x50ed, x + 0x26, y, w, h, color);
    }
    if (idxB < (lbl_8063D578->_0fc)) {
        fn_80253EDC(handle, element, 6, buf);
        color = element->_0c._5;
        x = buf[0];
        y = buf[4];
        w = buf[1] - buf[0];
        h = buf[6] - buf[4];
        if (lbl_8063D578->_104[idxB] == 0) {
            fn_80250134(0x50f0, x, y, w, h, color | 0xffcf5f00);
        } else {
            fn_8015C308(0xe, lbl_8063D578->_17c[idxB]);
            fn_80250134(0x50ee, x, y, w, h, color | 0xFFFFFF00);
        }
    }
    if (idxC < (lbl_8063D578->_0fc)) {
        fn_80253EDC(handle, element, 6, buf);
        u32 alpha = element->_0c._5;
        x = buf[0];
        y = buf[4];
        w = buf[1] - buf[0];
        h = buf[6] - buf[4];
        if (lbl_8063D578->_104[idxC] == 0) {
            fn_80250134(0x50f8, x, y, w, h, alpha | 0xffcf5f00);
        } else {
            color = alpha | 0xFFFFFF00;
            if (lbl_8063D578->_1f4[idxC] == 0) {
                fn_80250134(0x50f9, x, y, w, h, color);
            } else {
                fn_8015C308(0x18, reinterpret_cast<const void *>(lbl_8063D578->_1f4[idxC]));
                fn_80250134(0x50ef, x, y, w, h, color);
            }
        }
    }
}

// TODO First element callback of layout 14; reads the element id and does nothing else.
void fn_8014BCA0(s16 handle, Unk8025402C *element) {
    u8 buf[8];
    fn_80253E8C(handle, element, 3, buf);
}

// TODO Second element callback of layout 14; reads the element id and does nothing else.
void fn_8014BCCC(s16 handle, Unk802540F8 *element) {
    u8 buf[8];
    fn_80253EDC(handle, element, 3, buf);
}

// TODO First element callback of layout 15; reads the element id and does nothing else.
void fn_8014BCF8(s16 handle, Unk8025402C *element) {
    u8 buf[8];
    fn_80253E8C(handle, element, 3, buf);
}

// TODO Second element callback of layout 15; reads the element id and does nothing else.
void fn_8014BD24(s16 handle, Unk802540F8 *element) {
    u8 buf[8];
    fn_80253EDC(handle, element, 3, buf);
}

// TODO First element callback of layout 16; reads the element id and does nothing else.
void fn_8014BD50(s16 handle, Unk8025402C *element) {
    u8 buf[8];
    fn_80253E8C(handle, element, 3, buf);
}

// TODO Second element callback of layout 16; reads the element id and does nothing else.
void fn_8014BD7C(s16 handle, Unk802540F8 *element) {
    u8 buf[8];
    fn_80253EDC(handle, element, 3, buf);
}

// TODO Update callback of layout 17.
void fn_8014BDA8(s16 handle) {
    fn_80253E10(handle, 4, 20.0f);
}

// TODO First element callback of layout 17; sets the texts of its elements or dims them.
void fn_8014BDB8(s16 handle, Unk8025402C *element) {
    int v;
    fn_80253E8C(handle, element, 3, &v);
    switch (v) {
        case 3:
            element->_2 >>= 2;
            element->_3 >>= 2;
            element->_4 >>= 2;
            break;
        case 4: fn_80253EB4(handle, element, 2, 0x3141); break;
        case 5: fn_80253EB4(handle, element, 2, 0x2a34); break;
        case 7: fn_80253EB4(handle, element, 2, 0x2a32); break;
        case 8:
            if (lbl_8063D578->_d45 == 1) {
                fn_80253EB4(handle, element, 2, 0x4636);
            } else {
                fn_80253EB4(handle, element, 2, 0x4637);
            }
            break;
        case 11: fn_80253EB4(handle, element, 2, 0x2a36); break;
    }
}

// TODO Second element callback of layout 17; draws the texts and icons of its elements.
void fn_8014BEE4(s16 handle, Unk802540F8 *element) {
    int v;
    f32 buf[8];
    fn_80253EDC(handle, element, 3, &v);
    switch (v) {
        case 1:
            fn_80253EDC(handle, element, 6, buf);
            fn_80059A3C(2, buf);
            break;
        case 2:
            fn_80253EDC(handle, element, 6, buf);
            fn_80059A3C(3, buf);
            break;
        case 14: {
            int id = 0;
            fn_80253EDC(handle, element, 6, buf);
            int x = buf[0] - 24.0f;
            int y = buf[4] - 23.0f;
            s16 w = buf[1] - buf[0];
            s16 h = buf[6] - buf[4];
            u32 color = element->_0c._5 | 0xFFFFFF00;
            switch (lbl_8063D578->_0d4) {
                case 1:    id = 0x521b; break;
                case 2:    id = 0x2a38; break;
                case 3:    id = 0x521c; break;
                case 0x63: id = 0x2a57; break;
            }
            if (id != 0) {
                fn_80250134(id, x, y, w, h, color);
            }
            break;
        }
    }
}

// TODO First element callback of layout 18; does nothing.
void fn_8014C074(s16 handle, Unk8025402C *element) {}

// TODO Second element callback of layout 18; draws the two texts of its buttons centred.
void fn_8014C078(s16 handle, Unk802540F8 *element) {
    int v;
    f32 buf[8];
    fn_80253EDC(handle, element, 3, &v);
    switch (v) {
        case 1:
            fn_80253EDC(handle, element, 6, buf);
            fn_80059A3C(1, buf);
            break;
        case 0:
            fn_80253EDC(handle, element, 6, buf);
            fn_80059A3C(2, buf);
            break;
        case 3: {
            fn_80253EDC(handle, element, 6, buf);
            u16 textWidth = fn_80250398(0x2a3b, 1, 0);
            s16 w = buf[1] - buf[0];
            s16 h = buf[6] - buf[4];
            fn_80250134(0x2a3b, buf[0] + (w - (s16)textWidth) / 2, buf[4], w, h, element->_0c._5 | 0xFFFFFF00);
            break;
        }
        case 5: {
            fn_80253EDC(handle, element, 6, buf);
            u16 textWidth = fn_80250398(0x2a3c, 1, 0);
            s16 w = buf[1] - buf[0];
            s16 h = buf[6] - buf[4];
            fn_80250134(0x2a3c, buf[0] + (w - (s16)textWidth) / 2, buf[4], w, h, element->_0c._5 | 0xFFFFFF00);
            break;
        }
    }
}

// TODO First element callback of layout 19; sets the texts of its elements or dims them.
void fn_8014C2B8(s16 handle, Unk8025402C *element) {
    int v;
    fn_80253E8C(handle, element, 3, &v);
    switch (v) {
        case 3: fn_80253EB4(handle, element, 2, 0x2a40); break;
        case 4: break;
        case 5: fn_80253EB4(handle, element, 2, 0x2a41); break;
    }
}

// TODO Second element callback of layout 19; draws the texts and icons of its elements.
void fn_8014C34C(s16 handle, Unk802540F8 *element) {
    int v;
    u8 buf[0x28];
    fn_80253EDC(handle, element, 3, &v);
    switch (v) {
        case 1:
            fn_80253EDC(handle, element, 6, buf);
            fn_80059A3C(1, buf);
            break;
        case 0:
            fn_80253EDC(handle, element, 6, buf);
            fn_80059A3C(2, buf);
            break;
    }
}

// TODO First element callback of layout 22; sets the texts of its elements or dims them.
void fn_8014C3EC(s16 handle, Unk8025402C *element) {
    Unk80250F18_88 *tmp;
    int v;
    Unk80250F18_88 *text;
    int id = 0;
    fn_80253E8C(handle, element, 3, &v);
    fn_80253E8C(handle, element, 5, &tmp);
    text = tmp;
    switch (v) {
        case 6:
            id = 0x4646;
            text->_0 = lbl_80487250;
            break;
        case 8:
            id = 0x4647;
            text->_0 = lbl_80487278;
            break;
        case 4: fn_80253EB4(handle, element, 2, 0x5237); break;
    }
    if (id != 0) {
        fn_802503D8(id, text->_0);
        text->_4.r = element->_2;
        text->_4.g = element->_3;
        text->_4.b = element->_4;
        text->_4.a = element->_5;
        text->_9 = 0x84;
        fn_80253EB4(handle, element, 2, -2);
    }
}

// TODO Second element callback of layout 22; draws the texts and icons of its elements.
void fn_8014C50C(s16 handle, Unk802540F8 *element) {
    int v;
    u8 buf[0x28];
    fn_80253EDC(handle, element, 3, &v);
    fn_80253EDC(handle, element, 6, buf);
    switch (v) {
        case 1: fn_80059A3C(0x3d, buf); break;
        case 2: fn_80059A3C(0x3e, buf); break;
    }
}

// TODO Update callback of layout 23.
void fn_8014C598(s16 handle) {
    int v;
    fn_80253E4C(handle, 8, &v);
    if (v != 0 && fn_80253DD0(handle) == 3) {
        switch (fn_80253DE0(handle)) {
            case 6:  fn_80253DB0(handle, 0, 0); break;
            case 7:  fn_80253DB0(handle, 1, 0); break;
            case 8:  fn_80253DB0(handle, 2, 0); break;
            case 9:  fn_80253DB0(handle, 3, 0); break;
            case 10: fn_80253DB0(handle, 4, 0); break;
            case 11: fn_80253DB0(handle, 5, 0); break;
        }
    }
}

// The textures of fsys 0x405 that show the order of a selected entry.
/* 0x8041DC78 */ static int lbl_8041DC78[6] = {0x27B40C00, 0x27B50C00, 0x27B60C00, 0x27B70C00, 0x27B80C00, 0x27B90C00};

// TODO First element callback of layout 23; sets the names and the order numbers of the selected entries.
void fn_8014C6A0(s16 handle, Unk8025402C *element) {
    u32 v;
    fn_80253E8C(handle, element, 3, &v);
    switch (v) {
        case 2:
            fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(lbl_8063D578->_ee8[lbl_8063D578->_edc[0]]));
            break;
        case 3:
            fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(lbl_8063D578->_ee8[lbl_8063D578->_edc[1]]));
            break;
        case 4:
            fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(lbl_8063D578->_ee8[lbl_8063D578->_edc[2]]));
            break;
        case 5:
            fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(lbl_8063D578->_ee8[lbl_8063D578->_edc[3]]));
            break;
        case 6:
            fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(lbl_8063D578->_ee8[lbl_8063D578->_edc[4]]));
            break;
        case 7:
            fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(lbl_8063D578->_ee8[lbl_8063D578->_edc[5]]));
            break;
        case 45:
            if (lbl_8063D578->_df1[0] == 0 || lbl_8063D578->_df1[0] == 7) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 46:
            if (lbl_8063D578->_df1[1] == 0 || lbl_8063D578->_df1[1] == 7) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 47:
            if (lbl_8063D578->_df1[2] == 0 || lbl_8063D578->_df1[2] == 7) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 48:
            if (lbl_8063D578->_df1[3] == 0 || lbl_8063D578->_df1[3] == 7) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 49:
            if (lbl_8063D578->_df1[4] == 0 || lbl_8063D578->_df1[4] == 7) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 50:
            if (lbl_8063D578->_df1[5] == 0 || lbl_8063D578->_df1[5] == 7) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 57: {
            int id = 0;
            switch (lbl_8063D578->_df1[6]) {
                case 0:
                case 1:
                    switch (lbl_8063D578->_df1[lbl_8063D578->_d4a]) {
                        case 0:  id = 0x2a68; break;
                        case 7:  id = 0; break;
                        default: id = 0x2a69; break;
                    }
                    break;
            }
            fn_80253EB4(handle, element, 2, id);
            break;
        }
        case 58:
            switch (lbl_8063D578->_df1[6]) {
                case 0:
                case 1:
                    switch (lbl_8063D578->_efa) {
                        case 0: fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(0x3d))); break;
                        case 1: fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(0x3e))); break;
                        case 2: fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(0x3c))); break;
                    }
                    break;
            }
            break;
        case 59:
            if (lbl_8063D578->_df1[6] == 1) {
                fn_80253EB4(handle, element, 2, 0x2a6b);
            }
            break;
        case 60:
            if (lbl_8063D578->_df1[6] == 1) {
                switch (lbl_8063D578->_efa) {
                    case 0:  fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(0x3e))); break;
                    case 1:  fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(0x3d))); break;
                    default: fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(0x3b))); break;
                }
            }
            break;
        case 12: {
            u8 c = lbl_8063D578->_df1[0];
            if (c != 0 && c != 7) {
                fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005AC60(0x405, lbl_8041DC78[c - 1])));
            }
            break;
        }
        case 18: {
            u8 c = lbl_8063D578->_df1[1];
            if (c != 0 && c != 7) {
                fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005AC60(0x405, lbl_8041DC78[c - 1])));
            }
            break;
        }
        case 24: {
            u8 c = lbl_8063D578->_df1[2];
            if (c != 0 && c != 7) {
                fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005AC60(0x405, lbl_8041DC78[c - 1])));
            }
            break;
        }
        case 30: {
            u8 c = lbl_8063D578->_df1[3];
            if (c != 0 && c != 7) {
                fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005AC60(0x405, lbl_8041DC78[c - 1])));
            }
            break;
        }
        case 36: {
            u8 c = lbl_8063D578->_df1[4];
            if (c != 0 && c != 7) {
                fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005AC60(0x405, lbl_8041DC78[c - 1])));
            }
            break;
        }
        case 42: {
            u8 c = lbl_8063D578->_df1[5];
            if (c != 0 && c != 7) {
                fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005AC60(0x405, lbl_8041DC78[c - 1])));
            }
            break;
        }
        case 14: fn_8005B294(handle, element, lbl_8063D578->_e8c[0]); break;
        case 20: fn_8005B294(handle, element, lbl_8063D578->_e8c[1]); break;
        case 26: fn_8005B294(handle, element, lbl_8063D578->_e8c[2]); break;
        case 32: fn_8005B294(handle, element, lbl_8063D578->_e8c[3]); break;
        case 38: fn_8005B294(handle, element, lbl_8063D578->_e8c[4]); break;
        case 44: fn_8005B294(handle, element, lbl_8063D578->_e8c[5]); break;
    }
}

// TODO Second element callback of layout 23; moves and draws the entries and their icons.
void fn_8014CD2C(s16 handle, Unk802540F8 *element) {
    u8 c;
    u32 color;
    int x;
    int y;
    s16 w;
    s16 h;
    int v;
    f32 buf[8];
    fn_80253EDC(handle, element, 3, &v);
    switch (v) {
        case 14:
        case 20:
        case 26:
        case 32:
        case 38:
        case 44:
            element->_38[0] -= 2.0f;
            element->_38[3] -= 2.0f;
            element->_38[1] -= 5.0f;
            element->_38[2] -= 5.0f;
            element->_38[4] += 4.0f;
            element->_38[5] += 4.0f;
            break;
    }
    fn_80253EDC(handle, element, 6, buf);
    x = buf[0];
    y = buf[4];
    w = buf[1] - buf[0];
    h = buf[6] - buf[4];
    c = element->_0c._5;
    color = c | 0xFFFFFF00;
    if (fn_8014E980(0x16)) {
        switch (v) {
            case 51:
            case 52:
            case 53:
            case 54:
            case 55:
            case 56: return;
        }
    }
    switch (v) {
        case 57:
            element->_38[0] += 3.0f;
            element->_38[1] += 3.0f;
            element->_38[2] += 3.0f;
            element->_38[3] += 3.0f;
            break;
        case 8:
            fn_8015C308(0xf, lbl_8063D578->_ed4[0]);
            fn_80250134(0x3f9, x, y, w, h, color);
            break;
        case 10: fn_8012D530(lbl_8063D578->_e8c[0], buf, c); break;
        case 16: fn_8012D530(lbl_8063D578->_e8c[1], buf, c); break;
        case 22: fn_8012D530(lbl_8063D578->_e8c[2], buf, c); break;
        case 28: fn_8012D530(lbl_8063D578->_e8c[3], buf, c); break;
        case 34: fn_8012D530(lbl_8063D578->_e8c[4], buf, c); break;
        case 40: fn_8012D530(lbl_8063D578->_e8c[5], buf, c); break;
        case 11: fn_8012D640(lbl_8063D578->_e8c[0], buf, c, 1); break;
        case 17: fn_8012D640(lbl_8063D578->_e8c[1], buf, c, 1); break;
        case 23: fn_8012D640(lbl_8063D578->_e8c[2], buf, c, 1); break;
        case 29: fn_8012D640(lbl_8063D578->_e8c[3], buf, c, 1); break;
        case 35: fn_8012D640(lbl_8063D578->_e8c[4], buf, c, 1); break;
        case 41: fn_8012D640(lbl_8063D578->_e8c[5], buf, c, 1); break;
        case 13: fn_8005B328(handle, element, lbl_8063D578->_e8c[0], 0); break;
        case 19: fn_8005B328(handle, element, lbl_8063D578->_e8c[1], 0); break;
        case 25: fn_8005B328(handle, element, lbl_8063D578->_e8c[2], 0); break;
        case 31: fn_8005B328(handle, element, lbl_8063D578->_e8c[3], 0); break;
        case 37: fn_8005B328(handle, element, lbl_8063D578->_e8c[4], 0); break;
        case 43: fn_8005B328(handle, element, lbl_8063D578->_e8c[5], 0); break;
        case 51: fn_80059A3C(0x33, buf); break;
        case 52: fn_80059A3C(0x34, buf); break;
        case 53: fn_80059A3C(0x35, buf); break;
        case 54: fn_80059A3C(0x36, buf); break;
        case 55: fn_80059A3C(0x37, buf); break;
        case 56: fn_80059A3C(0x38, buf); break;
    }
}

// TODO First element callback of layout 24; sets the texts of its elements or dims them.
void fn_8014D148(s16 handle, Unk8025402C *element) {
    int v;
    fn_80253E8C(handle, element, 3, &v);
    switch (v) {
        case 2:
            fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(lbl_8063D578->_ee8[lbl_8063D578->_ee2[0]]));
            break;
        case 3:
            fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(lbl_8063D578->_ee8[lbl_8063D578->_ee2[1]]));
            break;
        case 4:
            fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(lbl_8063D578->_ee8[lbl_8063D578->_ee2[2]]));
            break;
        case 5:
            fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(lbl_8063D578->_ee8[lbl_8063D578->_ee2[3]]));
            break;
        case 6:
            fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(lbl_8063D578->_ee8[lbl_8063D578->_ee2[4]]));
            break;
        case 7:
            fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(lbl_8063D578->_ee8[lbl_8063D578->_ee2[5]]));
            break;
        case 45:
        case 46:
        case 47:
        case 48:
        case 49:
        case 50: fn_80253EB4(handle, element, 1, 0); break;
        case 57: fn_80253EB4(handle, element, 2, 0); break;
        case 61: fn_80253EB4(handle, element, 2, 0); break;
        case 14: fn_8005B294(handle, element, lbl_8063D578->_e8c[6]); break;
        case 20: fn_8005B294(handle, element, lbl_8063D578->_e8c[7]); break;
        case 26: fn_8005B294(handle, element, lbl_8063D578->_e8c[8]); break;
        case 32: fn_8005B294(handle, element, lbl_8063D578->_e8c[9]); break;
        case 38: fn_8005B294(handle, element, lbl_8063D578->_e8c[10]); break;
        case 44: fn_8005B294(handle, element, lbl_8063D578->_e8c[11]); break;
    }
}

// TODO Second element callback of layout 24; moves and draws the entries of the other side, their
// icons and the seconds left.
void fn_8014D370(s16 handle, Unk802540F8 *element) {
    u8 c;
    u32 color;
    int x;
    int y;
    s16 w;
    s16 h;
    int v;
    f32 buf[8];
    fn_80253EDC(handle, element, 3, &v);
    switch (v) {
        case 14:
        case 20:
        case 26:
        case 32:
        case 38:
        case 44:
            element->_38[0] -= 2.0f;
            element->_38[3] -= 2.0f;
            element->_38[1] -= 5.0f;
            element->_38[2] -= 5.0f;
            element->_38[4] += 4.0f;
            element->_38[5] += 4.0f;
            break;
    }
    fn_80253EDC(handle, element, 6, buf);
    x = buf[0];
    y = buf[4];
    w = buf[1] - buf[0];
    h = buf[6] - buf[4];
    c = element->_0c._5;
    color = c | 0xFFFFFF00;
    switch (v) {
        case 8:
            fn_8015C308(0xf, lbl_8063D578->_ed4[1]);
            fn_80250134(0x3f9, x, y, w, h, color);
            break;
        case 10: fn_8012D530(lbl_8063D578->_ebc[0], buf, c); break;
        case 16: fn_8012D530(lbl_8063D578->_ebc[1], buf, c); break;
        case 22: fn_8012D530(lbl_8063D578->_ebc[2], buf, c); break;
        case 28: fn_8012D530(lbl_8063D578->_ebc[3], buf, c); break;
        case 34: fn_8012D530(lbl_8063D578->_ebc[4], buf, c); break;
        case 40: fn_8012D530(lbl_8063D578->_ebc[5], buf, c); break;
        case 11: fn_8012D640(lbl_8063D578->_e8c[6], buf, c, 0); break;
        case 17: fn_8012D640(lbl_8063D578->_e8c[7], buf, c, 0); break;
        case 23: fn_8012D640(lbl_8063D578->_e8c[8], buf, c, 0); break;
        case 29: fn_8012D640(lbl_8063D578->_e8c[9], buf, c, 0); break;
        case 35: fn_8012D640(lbl_8063D578->_e8c[10], buf, c, 0); break;
        case 41: fn_8012D640(lbl_8063D578->_e8c[11], buf, c, 0); break;
        case 13: fn_8005B328(handle, element, lbl_8063D578->_e8c[6], 0); break;
        case 19: fn_8005B328(handle, element, lbl_8063D578->_e8c[7], 0); break;
        case 25: fn_8005B328(handle, element, lbl_8063D578->_e8c[8], 0); break;
        case 31: fn_8005B328(handle, element, lbl_8063D578->_e8c[9], 0); break;
        case 37: fn_8005B328(handle, element, lbl_8063D578->_e8c[10], 0); break;
        case 43:
            fn_8005B328(handle, element, lbl_8063D578->_e8c[11], 0);
            if (fn_80162A90(0x268) == 0) {
                f32 left;
                u16 seconds;
                color = element->_0c._5 | 0xFFFFFF00;
                if (fn_8015F7A0() - lbl_8063D578->_d38 >= 60.0) {
                    left = 0.0f;
                } else {
                    left = 60.0 - (fn_8015F7A0() - lbl_8063D578->_d38);
                }
                fn_8015C308(8, reinterpret_cast<const void *>((u32)left));
                fn_80250134(0x3ed, 0x23a, 0x40, 0, 0, color);
                seconds = left;
                if (seconds <= 5 && lbl_8063D578->_ef8 != seconds && seconds != 0) {
                    lbl_8063D578->_ef8 = seconds;
                    fn_8000B170(0x234, 0, 1.0f);
                }
            }
            break;
        case 61:
            fn_80253EDC(handle, element, 6, buf);
            if (lbl_8063D578->_dfd[6] == 3) {
                u32 textWidth = fn_80250398(0x5239, 1, 0);
                w = buf[1] - buf[0];
                fn_80250134(0x5239, buf[0] + (w - (s16)(u16)textWidth) / 2, buf[4], w, buf[6] - buf[4], -1);
            } else {
                u32 textWidth = fn_80250398(0x5238, 1, 0);
                w = buf[1] - buf[0];
                fn_80250134(0x5238, buf[0] + (w - (s16)(u16)textWidth) / 2, buf[4], w, buf[6] - buf[4], -1);
            }
            break;
    }
}

// TODO First element callback of layout 25; sets the texts of its elements or dims them.
void fn_8014D8EC(s16 handle, Unk8025402C *element) {
    int v;
    fn_80253E8C(handle, element, 3, &v);
    switch (v) {
        case 2:
            if (lbl_8063D578->_0f8 == 0) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
        case 3: {
            u16 tbl[4] = {4, 1, 0, 0};
            if (lbl_8063D578->_0f8 + tbl[lbl_8063D578->_d30.b24_23] >= lbl_8063D578->_0fc) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
        }
    }
}

// TODO Second element callback of layout 25; draws the texts and icons of its elements.
void fn_8014D9E4(s16 handle, Unk802540F8 *element) {
    int v;
    u8 buf[0x28];
    fn_80253EDC(handle, element, 3, &v);
    switch (v) {
        case 0:
            fn_80253EDC(handle, element, 6, buf);
            fn_80059A3C(7, buf);
            break;
        case 1:
            fn_80253EDC(handle, element, 6, buf);
            fn_80059A3C(8, buf);
            break;
    }
}

// TODO First element callback of layout 26; sets the texts of its elements or dims them.
void fn_8014DA84(s16 handle, Unk8025402C *element) {
    int v;
    fn_80253E8C(handle, element, 3, &v);
    switch (v) {
        case 5:
            switch (lbl_8063D578->_d41) {
                case 2: fn_80253EB4(handle, element, 2, 0x50c2); break;
                case 1: fn_80253EB4(handle, element, 2, 0x50bb); break;
                case 3:
                case 4: fn_80253EB4(handle, element, 2, 0x50e5); break;
            }
            break;
        case 8:
            switch (lbl_8063D578->_d41) {
                case 1:
                case 2:
                case 3:
                case 4: fn_80253EB4(handle, element, 2, 0x50a9); break;
            }
            break;
        case 10:
            switch (lbl_8063D578->_d41) {
                case 1:
                case 2:
                case 3:
                case 4: fn_80253EB4(handle, element, 2, 0x50aa); break;
            }
            break;
        case 3:
            switch (lbl_8063D578->_d41) {
                case 2: fn_80253EB4(handle, element, 2, 0x516d); break;
                case 1: fn_80253EB4(handle, element, 2, 0x5186); break;
                case 3: fn_80253EB4(handle, element, 2, 0x50e6); break;
                case 4: fn_80253EB4(handle, element, 2, 0x5253); break;
            }
            break;
    }
}

// TODO Second element callback of layout 26; draws the texts and icons of its elements.
void fn_8014DC54(s16 handle, Unk802540F8 *element) {
    int v;
    u8 buf[0x28];
    fn_80253EDC(handle, element, 3, &v);
    switch (v) {
        case 1:
            fn_80253EDC(handle, element, 6, buf);
            fn_80059A3C(1, buf);
            break;
        case 2:
            fn_80253EDC(handle, element, 6, buf);
            fn_80059A3C(2, buf);
            break;
    }
}

// TODO First element callback of layout 27; sets the texts of its elements or dims them.
void fn_8014DCF4(s16 handle, Unk8025402C *element) {
    int v;
    fn_80253E8C(handle, element, 3, &v);
    if (lbl_8063D578->_d42 == 11 && lbl_8063D578->_d30.b22) {
        switch (v) {
            case 2:
            case 3: return;
        }
    }
    switch (v) {
        case 3:
            switch (lbl_8063D578->_d42) {
                case 2:
                case 3:
                case 4:
                case 5:  fn_80253EB4(handle, element, 2, 0x50c6); break;
                case 1:  fn_80253EB4(handle, element, 2, 0x50bb); break;
                case 6:
                case 8:
                case 9:  fn_80253EB4(handle, element, 2, 0x50cd); break;
                case 11: fn_80253EB4(handle, element, 2, 0x50e5); break;
                case 10: fn_80253EB4(handle, element, 2, 0x50e5); break;
            }
            break;
        case 5:
            switch (lbl_8063D578->_d42) {
                case 2: fn_80253EB4(handle, element, 2, 0x50c7); break;
                case 3:
                    fn_8014F164();
                    fn_80253EB4(handle, element, 2, 0x50c9);
                    break;
                case 4: fn_80253EB4(handle, element, 2, 0x50cc); break;
                case 5: fn_80253EB4(handle, element, 2, 0x50ca); break;
                case 1: fn_80253EB4(handle, element, 2, 0x518c); break;
                case 6: fn_80253EB4(handle, element, 2, 0x520c); break;
                case 9:
                    fn_8015C308(0xe, lbl_8063D578->_17c[lbl_8063D578->_d49]);
                    fn_80253EB4(handle, element, 2, 0x50ba);
                    break;
                case 8:
                    fn_8015C308(0xe, &lbl_8063D578->_d28->_4984[0]._548);
                    fn_80253EB4(handle, element, 2, 0x50b9);
                    break;
                case 11:
                    if (lbl_8063D578->_d80 == 0x50ba) {
                        fn_8015C308(0xe, lbl_8063D578->_17c[lbl_8063D578->_d49]);
                    }
                    fn_80253EB4(handle, element, 2, lbl_8063D578->_d80);
                    break;
                case 10: fn_80253EB4(handle, element, 2, 0x5129); break;
            }
            break;
        case 7:
            switch (lbl_8063D578->_d42) {
                case 2:  fn_80253EB4(handle, element, 2, 0x50c8); break;
                case 4:
                case 5:
                case 9:  fn_80253EB4(handle, element, 2, 0x516e); break;
                case 11: fn_80253EB4(handle, element, 2, lbl_8063D578->_d82); break;
                case 10: fn_80253EB4(handle, element, 2, 0x50ab); break;
            }
            break;
        case 6:
            switch (lbl_8063D578->_d42) {
                case 1:
                case 3:
                case 6:
                case 8: fn_80253EB4(handle, element, 1, 0); break;
            }
            break;
    }
}

// TODO Second element callback of layout 27; does nothing.
void fn_8014E050(s16 handle, Unk802540F8 *element) {}

// TODO First element callback of layout 28; sets the texts of its elements or dims them.
void fn_8014E054(s16 handle, Unk8025402C *element) {
    int v;
    fn_80253E8C(handle, element, 3, &v);
    switch (v) {
        case 3: fn_80253EB4(handle, element, 2, 0x50a9); break;
        case 4: break;
        case 5: fn_80253EB4(handle, element, 2, 0x50aa); break;
    }
}

// TODO Second element callback of layout 28; draws the texts and icons of its elements.
void fn_8014E0E8(s16 handle, Unk802540F8 *element) {
    int v;
    u8 buf[0x28];
    fn_80253EDC(handle, element, 3, &v);
    switch (v) {
        case 0:
            fn_80253EDC(handle, element, 6, buf);
            fn_80059A3C(1, buf);
            break;
        case 1:
            fn_80253EDC(handle, element, 6, buf);
            fn_80059A3C(2, buf);
            break;
    }
    if (lbl_8063D578->_0c4 == 0x49 && fn_80253DD0(lbl_8063D578->_080[0x1c]) == 3) {
        if (lbl_8063D578->_efd == 0) {
            fn_8014E80C(0);
            fn_8014E94C(0x1c, 5);
            lbl_8063D578->_0c4 = 0x4a;
        } else {
            fn_8015C4F4(3, 0x5533);
        }
    }
}

// TODO First element callback of layout 29; sets the texts of its elements or dims them.
void fn_8014E1EC(s16 handle, Unk8025402C *element) {
    int v;
    fn_80253E8C(handle, element, 3, &v);
    switch (v) {
        case 2:
            if (lbl_8063D578->_0f8 == 0) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
        case 3:
            if (lbl_8063D578->_0f8 + 6 >= lbl_8063D578->_0fc) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
    }
}

// TODO Second element callback of layout 29; draws the texts and icons of its elements.
void fn_8014E2B4(s16 handle, Unk802540F8 *element) {
    int v;
    u8 buf[0x28];
    fn_80253EDC(handle, element, 3, &v);
    switch (v) {
        case 0:
            fn_80253EDC(handle, element, 6, buf);
            fn_80059A3C(7, buf);
            break;
        case 1:
            fn_80253EDC(handle, element, 6, buf);
            fn_80059A3C(8, buf);
            break;
    }
}

// TODO Update callback of layout 30.
void fn_8014E354(s16 handle) {
    if (fn_8014E980(0x1e) && fn_80253DE0(handle) == 1 && fn_80253DD0(handle) == 3) {
        fn_80253DF0(handle, 8, 0);
    }
}

// TODO First element callback of layout 30; reads the element id and does nothing else.
void fn_8014E3C4(s16 handle, Unk8025402C *element) {
    u8 buf[8];
    fn_80253E8C(handle, element, 3, buf);
}

// TODO Second element callback of layout 30; draws the texts and icons of its elements.
void fn_8014E3F0(s16 handle, Unk802540F8 *element) {
    int v;
    f32 buf[8];
    fn_80253EDC(handle, element, 3, &v);
    switch (v) {
        case 0:
            switch (lbl_8063D578->_0d0) {
                case 5:
                case 10:
                    element->_38[6] += element->_38[6] - element->_38[5];
                    element->_38[7] += element->_38[7] - element->_38[5];
                    break;
            }
            break;
        case 1: {
            u16 id1 = lbl_8041D438[lbl_8063D578->_0d0];
            u16 id2 = lbl_8041D450[lbl_8063D578->_0d0];
            switch (lbl_8063D578->_0d0) {
                case 10:
                    fn_8015CC78(lbl_8063D578->_d48 + 1, 2, 0xe, 1);
                    if (lbl_8063D578->_104[lbl_8063D578->_d48] == 0) {
                        fn_8015C308(0xf, fn_802502F4(0x50f0));
                    } else {
                        fn_8015C308(0xf, lbl_8063D578->_17c[lbl_8063D578->_d48]);
                    }
                    break;
                case 3:
                    switch (lbl_8063D578->_0d4) {
                        case 1:    id2 = 0x2a3d; break;
                        case 2:    id2 = 0x2a3e; break;
                        case 0x63: id2 = 0x2a57; break;
                    }
                    break;
                case 4:
                    switch (lbl_8063D578->_0d4) {
                        case 1: id2 = 0x2a44; break;
                        case 2: id2 = 0x2a45; break;
                    }
                    break;
                case 11: {
                    Unk8011C974 *p = lbl_8063D578->_d28;
                    u16 k = p->_008a._06;
                    if (k != 0 && k != 7) {
                        fn_8015C308(0x17, reinterpret_cast<const void *>(k));
                    } else {
                        if (k == 7) {
                            if (p->_0008 == 1) {
                                fn_8015C308(0x17, reinterpret_cast<const void *>(4));
                            } else {
                                fn_8015C308(0x17, reinterpret_cast<const void *>(3));
                            }
                        }
                        if (lbl_8063D578->_d28->_008a._06 == 0) {
                            id1 = 0xe9e;
                        }
                    }
                    break;
                }
            }
            if (id1 != 0) {
                fn_80253EDC(handle, element, 6, buf);
                s16 w = buf[1] - buf[0];
                s16 h = buf[6] - buf[4];
                fn_80250134(id1, buf[0], buf[4], w, h, element->_0c._5 | 0xFFFFFF00);
            }
            if (id2 != 0xffff) {
                fn_8015C4F4(2, id2);
            }
            break;
        }
    }
}

// TODO Update callback of layout 31.
void fn_8014E6C0(s16 handle) {
    if (fn_8014E980(0x1f) && fn_80253DE0(handle) == 3 && fn_80253DD0(handle) == 3) {
        fn_80253DF0(handle, 8, 0);
    }
}

// TODO First element callback of layout 31; sets the texts of its elements or dims them.
void fn_8014E730(s16 handle, Unk8025402C *element) {
    int v;
    fn_80253E8C(handle, element, 3, &v);
    switch (v) {
        case 1: fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(0x1a))); break;
    }
}

// TODO Second element callback of layout 31; draws the texts and icons of its elements.
void fn_8014E79C(s16 handle, Unk802540F8 *element) {
    int v;
    u8 buf[0x28];
    fn_80253EDC(handle, element, 3, &v);
    switch (v) {
        case 0:
            fn_80253EDC(handle, element, 6, buf);
            fn_80059A3C(0x63, buf);
            break;
    }
}

// TODO Switches layout slot 30 on when arg0 is not 0, off otherwise.
void fn_8014E80C(int arg0) {
    if (arg0) {
        if (fn_8014E980(0x1e)) {
            if (fn_80253DE0(lbl_8063D578->_080[0x1e]) == 1) {
                fn_8014E964(0x1e, 1);
                fn_8014E94C(0x1e, 2);
            }
        } else {
            fn_8014E964(0x1e, 1);
            fn_8014E94C(0x1e, 2);
        }
    } else {
        if (fn_8014E980(0x1e)) {
            fn_8014E94C(0x1e, 1);
        }
    }
}

// TODO Switches layout slot 31 on when arg0 is not 0, off otherwise.
void fn_8014E8AC(int arg0) {
    if (arg0) {
        if (fn_8014E980(0x1f)) {
            if (fn_80253DE0(lbl_8063D578->_080[0x1f]) == 3) {
                fn_8014E964(0x1f, 1);
                fn_8014E94C(0x1f, 4);
            }
        } else {
            fn_8014E964(0x1f, 1);
            fn_8014E94C(0x1f, 4);
        }
    } else {
        if (fn_8014E980(0x1f)) {
            fn_8014E94C(0x1f, 3);
        }
    }
}

// TODO Calls fn_80253DB0 with arg1 on layout slot arg0.
void fn_8014E94C(u16 arg0, int arg1) {
    fn_80253DB0(lbl_8063D578->_080[arg0], arg1, 0);
}

// TODO Sets property 8 of layout slot arg0 to arg1.
void fn_8014E964(u16 arg0, u8 arg1) {
    fn_80253DF0(lbl_8063D578->_080[arg0], 8, arg1);
}

// TODO Returns whether property 8 of layout slot arg0 is 1.
int fn_8014E980(u16 arg0) {
    int v;
    fn_80253E4C(lbl_8063D578->_080[arg0], 8, &v);
    return v == 1;
}

// TODO Clears property 8 of the layout slots and runs the actions flagged in 0xD30.
void fn_8014E9C8() {
    u32 i;
    for (i = 0; i < 0x14; i++) {
        fn_8014E964((u8)i, 0);
    }
    for (i = 0x16; i < 0x20; i++) {
        fn_8014E964((u8)i, 0);
    }
    if (lbl_8063D578->_d30.b21) {
        lbl_8063D578->_d30.b21 = 0;
        lbl_8063D578->_d30.b27 = 0;
        fn_8011F050();
    }
    if (lbl_8063D578->_d30.b20) {
        lbl_8063D578->_d30.b20 = 0;
        fn_800E7044();
    }
    if (lbl_8063D578->_d30.b19) {
        lbl_8063D578->_d30.b19 = 0;
        fn_8009FC9C();
        memcpy(&lbl_8063D578->_d28->_008a, lbl_8063D578->_dcc, 0xe);
    }
    fn_80056330();
    if (lbl_8063D578->_d6c != 0) {
        fn_802502D4(lbl_8063D578->_d6c);
        lbl_8063D578->_d6c = 0;
    }
    fn_800598F8(0, 0);
}

// TODO Fills the entry tables from the 30 entries that fn_80166FB0 accepts.
void fn_8014EAD0() {
    u16 count = 0;
    int i;
    for (i = 0; i < 0x1e; i++) {
        if (fn_80166FB0(i)) {
            lbl_8063D578->_17c[count] = fn_8016704C(i);
            lbl_8063D578->_104[count] = fn_80167098(i);
            lbl_8063D578->_270[count] = fn_80166FF4(i);
            lbl_8063D578->_1f4[count] = fn_80166F64(i);
            lbl_8063D578->_360[count] = fn_80166ED0(i);
            lbl_8063D578->_3d8[count] = fn_800E5410(lbl_8063D578->_104[count]);
            lbl_8063D578->_3f8[count] = i;
            count++;
        }
    }
    lbl_8063D578->_0f8 = lbl_8063D578->_d48;
    lbl_8063D578->_0fa = lbl_8063D578->_d48;
    lbl_8063D578->_0f8 = 0;
    lbl_8063D578->_0fa = 0;
    lbl_8063D578->_0fc = count;
}

// TODO Refreshes the entry tables from fn_80166FB0 and picks the entry that changed.
void fn_8014EBFC(int flag) {
    u16 count = 0;
    if (!lbl_8063D578->_d30.b26) {
        for (int i = 0; i < 0x1e; i++) {
            if (fn_80166FB0(i)) {
                lbl_8063D578->_17c[0] = fn_8016704C(i);
                lbl_8063D578->_104[0] = fn_80167098(i);
                lbl_8063D578->_270[0] = fn_80166FF4(i);
                lbl_8063D578->_1f4[0] = fn_80166F64(i);
                lbl_8063D578->_360[0] = fn_80166ED0(i);
                lbl_8063D578->_3d8[0] = fn_800E5410(lbl_8063D578->_104[0]);
                lbl_8063D578->_c68[0] = 0;
                memset(lbl_8063D578->_470, 0, 0x44);
            }
        }
        lbl_8063D578->_0fc = 0;
        return;
    }
    u8 sel = 0xff;
    for (int i = 0; i < 0x1e; i++) {
        if (fn_80166FB0(i)) {
            int skip = 0;
            switch (fn_801670E4(i)) {
                case 0:
                    if (lbl_8063D578->_c68[count] != fn_801670E4(i)) {
                        sel = count;
                    }
                    break;
                case 1:
                    if (lbl_8063D578->_c68[count] == 0) {
                        sel = count;
                    }
                    break;
                case 4:
                    if (lbl_8063D578->_c68[count] != fn_801670E4(i)) {
                        const Unk8014F2CC *p = (const Unk8014F2CC *)fn_8016722C(i);
                        u32 first = lbl_8063D578->_470[count]._00;
                        if (p->_00 == first) {
                            skip = 1;
                        } else if (first == 0 && lbl_8063D578->_ce0[count] != 0) {
                            lbl_8063D578->_ce0[count]--;
                            skip = 1;
                        } else {
                            sel = count;
                        }
                    }
                    break;
            }
            if (skip) {
                count++;
                continue;
            }
            lbl_8063D578->_c68[count] = fn_801670E4(i);
            lbl_8063D578->_17c[count] = fn_8016704C(i);
            lbl_8063D578->_104[count] = fn_80167098(i);
            lbl_8063D578->_270[count] = fn_80166FF4(i);
            lbl_8063D578->_1f4[count] = fn_80166F64(i);
            lbl_8063D578->_360[count] = fn_80166ED0(i);
            lbl_8063D578->_3d8[count] = fn_800E5410(lbl_8063D578->_104[count]);
            lbl_8063D578->_3f8[count] = i;
            if (lbl_8063D578->_c68[count] == 4) {
                memcpy(&lbl_8063D578->_470[count], fn_8016722C(i), 0x44);
            }
            count++;
        }
    }
    if (flag) {
        if (sel != 0xff) {
            lbl_8063D578->_d20 = sel;
            lbl_8063D578->_d21 = 0;
            lbl_8063D578->_d22 = 0x352;
            lbl_8063D578->_d1c = lbl_8063D578->_c68[sel];
            fn_8000B170(0x25f, 0, 1.0f);
        }
    } else {
        lbl_8063D578->_d21 = 1;
    }
    lbl_8063D578->_0fc = count;
}

// TODO Writes the 12 digits of a 64-bit number as text; returns 0 when it is 0.
int fn_8014EF80() {
    u64 val = fn_80164F58();
    if (val != 0) {
        for (u16 i = 0; i < 12; i++) {
            lbl_8063D578->_0d8[i] = val % lbl_8041D468[i] / lbl_8041D468[i + 1] + 0x30;
        }
        return 1;
    }
    lbl_8063D578->_0d8[0] = 0;
    return 0;
}

// TODO Sets text argument 0xE from the 0x10 field of the 0xD28 object.
void fn_8014F164() {
    int id;
    switch (lbl_8063D578->_d28->_0010) {
        case 1000: id = 0x29c6; break;
        case 1001: id = 0x29c7; break;
        case 1002: id = 0x29c8; break;
        case 1003: id = 0x29c9; break;
        case 1004: id = 0x29ca; break;
        case 1005: id = 0x29cb; break;
        case 1006: id = 0x29cc; break;
        case 1008: id = 0x29cd; break;
        case 1007: id = 0x29ce; break;
        case 1009: id = 0x29cf; break;
        default:   id = 0x29d0; break;
    }
    fn_8015C308(0xe, fn_802502F4(id));
}

// TODO Calls fn_80166D6C with mode 1 on the buffer of the 0xD24 object.
void fn_8014F214() {
    int a = fn_80162A90(0xd);
    int b = fn_80162A90(0x3a);
    fn_80166D6C(lbl_8063D578->_d24->_00010._00, 1, b, a, NULL, 0);
}

// TODO Calls fn_80166D6C with mode 5 on the buffer of the 0xD24 object.
void fn_8014F270() {
    int a = fn_80162A90(0xd);
    int b = fn_80162A90(0x3a);
    fn_80166D6C(lbl_8063D578->_d24->_00010._00, 5, b, a, NULL, 0);
}

// TODO Copies the 0x1C text of the entry into a local buffer.
void fn_8014F2CC(u32 arg0, Unk8014F2CC *arg1) {
    char buf[0x80];
    fn_8017714C(buf, arg1->_1c, 0x80);
}

// TODO Builds the entry at 0xD88 from the 0xD28 object and sends it; returns 1 on success.
int fn_8014F2F8() {
    int id;
    memcpy(&lbl_8063D578->_d88._0c[0], &lbl_8063D578->_d28->_008a, 0xe);
    lbl_8063D578->_d88._04 = lbl_8063D578->_d28->_0010;
    lbl_8063D578->_d88._08 = lbl_8063D578->_d28->_0008;
    lbl_8063D578->_d88._1a = lbl_8063D578->_d28->_0004_31_28;
    switch (lbl_8063D578->_d28->_0004_31_28) {
        case 0: id = 0x5531; break;
        case 1: id = 0x5532; break;
        case 2: id = 0x5532; break;
        default:
            fn_8015C308(0xf, lbl_8063D578->_d24->_660e2[lbl_8063D578->_d28->_0004_31_28 - 3]);
            id = 0x3f9;
            break;
    }
    fn_802503D8(id, lbl_8063D578->_d88._1c);
    lbl_8063D578->_d88._00 = fn_80163434();
    if (lbl_8063D578->_d88._00 == 0) {
        (lbl_8063D578->_d88._00)++;
    }
    fn_80168B04(lbl_8063D578->_d88._00);
    int a = fn_80162A90(0xd);
    int b = fn_80162A90(0x3a);
    fn_80166D6C(lbl_8063D578->_d24->_00010._00, 4, b, a, &lbl_8063D578->_d88, 0x44);
    fn_8014F2CC(lbl_8063D578->_d88._00, &lbl_8063D578->_d88);
    if (fn_80165354() < 0) {
        fn_8014F214();
        return 0;
    }
    lbl_8063D578->_d30.b25 = 1;
    return 1;
}

// TODO Clears the selection tables.
void fn_8014F488() {
    lbl_8063D578->_df1[0] = 0;
    lbl_8063D578->_dfd[0] = 0;
    lbl_8063D578->_edc[0] = 0;
    lbl_8063D578->_ee2[0] = 0;
    lbl_8063D578->_df1[1] = 0;
    lbl_8063D578->_dfd[1] = 0;
    lbl_8063D578->_edc[1] = 0;
    lbl_8063D578->_ee2[1] = 0;
    lbl_8063D578->_df1[2] = 0;
    lbl_8063D578->_dfd[2] = 0;
    lbl_8063D578->_edc[2] = 0;
    lbl_8063D578->_ee2[2] = 0;
    lbl_8063D578->_df1[3] = 0;
    lbl_8063D578->_dfd[3] = 0;
    lbl_8063D578->_edc[3] = 0;
    lbl_8063D578->_ee2[3] = 0;
    lbl_8063D578->_df1[4] = 0;
    lbl_8063D578->_dfd[4] = 0;
    lbl_8063D578->_edc[4] = 0;
    lbl_8063D578->_ee2[4] = 0;
    lbl_8063D578->_df1[5] = 0;
    lbl_8063D578->_dfd[5] = 0;
    lbl_8063D578->_edc[5] = 0;
    lbl_8063D578->_ee2[5] = 0;
    lbl_8063D578->_df1[6] = 0;
    lbl_8063D578->_dfd[6] = 0;
    lbl_8063D578->_df1[7] = 0;
    lbl_8063D578->_dfd[7] = 0;
    memset(lbl_8063D578->_e09, 0, 0x80);
    fn_8014F748(0);
}

// TODO Reads the selection tables back and counts the selected entries.
void fn_8014F5A4(int) {
    Unk8063D578 *g = lbl_8063D578;
    if (g->_df0 == 0) {
        fn_80168100(0, g->_df1);
        lbl_8063D578->_df0 = 1;
    }
    if (fn_80168148(0, lbl_8063D578->_dfd)) {
        u8 count = 0;
        u32 i;
        for (i = 0; i < 6; i++) {
            u8 c = lbl_8063D578->_dfd[i];
            if (c != 0 && c != 7) {
                count++;
            }
        }
        for (u8 j = 0; j < 6; j++) {
            if (j < count) {
                g->_ee2[j] = 1;
            } else {
                g->_ee2[j] = 0;
            }
        }
    }
}

// TODO Marks the entries that cannot be selected, from the mask returned by fn_801502A0.
void fn_8014F748(int arg0) {
    u32 m;
    if (lbl_8063D578->_df1[6] == 3) {
        return;
    }
    for (int i = 0; i < 6; i++) {
        if (lbl_8063D578->_df1[i] == 7) {
            lbl_8063D578->_df1[i] = 0;
        }
    }
    m = fn_801502A0(lbl_8063D578->_d28->_1ffc, arg0, 0xff);
    if (m & 0x04000000) {
        lbl_8063D578->_df1[0] = 7;
    }
    if (m & 0x08000000) {
        lbl_8063D578->_df1[1] = 7;
    }
    if (m & 0x10000000) {
        lbl_8063D578->_df1[2] = 7;
    }
    if (m & 0x20000000) {
        lbl_8063D578->_df1[3] = 7;
    }
    if (m & 0x40000000) {
        lbl_8063D578->_df1[4] = 7;
    }
    if (m & 0x80000000) {
        lbl_8063D578->_df1[5] = 7;
    }
    if (m & 0x400) {
        Unk8063D578 *g = lbl_8063D578;
        if (g->_d28->_008a._06 == 0) {
            g->_df1[6] = 1;
        } else {
            g->_df1[6] = 2;
        }
    } else {
        lbl_8063D578->_df1[6] = 0;
    }
}

// The bit of each selected entry in the mask that fn_8014F8BC gives to fn_8014F748.
/* 0x80641478 */ static const u8 lbl_80641478[6] = {0x02, 0x04, 0x08, 0x10, 0x20, 0x40};

// TODO Selects or unselects entry slot and renumbers the others; returns 1 when it changed.
int fn_8014F8BC(int slot, int arg1) {
    int ret = 0;
    if (lbl_8063D578->_df1[slot] != 0 && lbl_8063D578->_df1[slot] != 7) {
        u8 place = lbl_8063D578->_df1[slot];
        lbl_8063D578->_df1[slot] = 0;
        ret = 1;
        for (u8 i = 0; i < 6; i++) {
            if (lbl_8063D578->_df1[i] != 0 && lbl_8063D578->_df1[i] != 7 && lbl_8063D578->_df1[i] >= place) {
                lbl_8063D578->_df1[i]--;
            }
        }
        if (arg1) {
            fn_8000B170(0x21f, 0, 1.0f);
        }
    } else if (lbl_8063D578->_df1[slot] == 0) {
        u8 n = 1;
        for (int k = 0; k < 6; k++) {
            u8 c = lbl_8063D578->_df1[k];
            if (c != 0 && c != 7) {
                n++;
            }
        }
        lbl_8063D578->_df1[slot] = n;
        ret = 1;
        if (arg1) {
            fn_8000B170(0x21f, 0, 1.0f);
        }
    }
    u8 cnt = 0;
    u8 mask = 0;
    for (u8 i = 0; i < 6; i++) {
        u8 c = lbl_8063D578->_df1[i];
        if (c != 0 && c != 7) {
            cnt++;
            mask |= lbl_80641478[i];
        }
    }
    for (u8 i = 0; i < 6; i++) {
        if (i < cnt) {
            lbl_8063D578->_edc[i] = 1;
        } else {
            lbl_8063D578->_edc[i] = 0;
        }
    }
    fn_8014F748(mask);
    lbl_8063D578->_df0 = 0;
    return ret;
}

// TODO Clears the byte at 0x6E5 and calls fn_80058CBC.
void fn_8014FC00(Unk80058EA0 *arg0) {
    arg0->_6e5 = 0;
    fn_80058CBC(arg0);
}

// TODO Draws text arg2 centred in the rectangle of the element.
void fn_8014FC0C(int handle, Unk802540F8 *element, int arg2) {
    u32 color = element->_0c._5 | 0xFFFFFF00;
    f32 buf[8];
    fn_80253EDC(handle, element, 6, buf);
    u32 textWidth = fn_80250398(arg2, 1, 0);
    s16 w = buf[1] - buf[0];
    fn_80250134(arg2, buf[0] + (w - (s16)(u16)textWidth) / 2, buf[4], w, buf[6] - buf[4], color);
}

// TODO Sets the links between six buttons through fn_800599C8.
void fn_8014FCFC() {
    if (lbl_8063D578->_c68[lbl_8063D578->_d49] == 4) {
        fn_800599C8(1, 0, 0, 2, 5, 0);
        fn_800599C8(2, 0, 1, 7, 5, 0);
        fn_800599C8(5, 1, 0, 0x63, 0, 0);
        fn_800599C8(7, 0, 2, 0, 8, 0);
        fn_800599C8(8, 7, 2, 0, 0x63, 0);
        fn_800599C8(0x63, 8, 5, 0, 0, 0);
    } else {
        fn_800599C8(1, 0, 0, 0, 0, 0);
        fn_800599C8(2, 0, 0, 0, 0, 0);
        fn_800599C8(5, 0, 0, 0x63, 0, 0);
        fn_800599C8(7, 0, 0, 0, 8, 0);
        fn_800599C8(8, 7, 0, 0, 0x63, 0);
        fn_800599C8(0x63, 8, 5, 0, 0, 0);
    }
}
