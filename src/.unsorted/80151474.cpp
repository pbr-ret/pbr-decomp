#include ".unsorted/80151474.hpp"

#include ".unsorted/8000ADC0.hpp"
#include ".unsorted/800559D4.hpp"
#include ".unsorted/800598F8.hpp"
#include ".unsorted/8005A588.hpp"
#include ".unsorted/8011C974.hpp"
#include ".unsorted/8011E1FC.hpp"
#include ".unsorted/8014FEA8.hpp"
#include ".unsorted/80158E50.hpp"
#include ".unsorted/8015D390.hpp"
#include ".unsorted/80249D38.hpp"
#include ".unsorted/80250F18.hpp"
#include "gs/GScache.hpp"
#include "gs/GSfsys.hpp"
#include "gs/GSmath.hpp"

#include <revolution/wpad.h>
#include <string.h>

#include "common.hpp"

// The Pokemon that a player chooses in the team.
// size: 0xC
struct Unk80151474_0DC {
    /* 0x0 */ u8 _0[MAX_PARTY_SIZE]; // place in the order of the choice, 0 if not chosen, 7 if it cannot be chosen
    /* 0x6 */ u8 _6;                 // 1: the choice can be confirmed, 2: to confirm, 3: confirmed
    /* 0x7 */ u8 _unk7[0x5];
};

// The menu that chooses the Pokemon of the battle.
// size: 0x188
struct Unk80151474 {
    /* 0x000 */ void *_000[32]; // files of the layouts
    /* 0x080 */ s16 _080[32];   // handles of the layouts
    /* 0x0C0 */ s32 _0c0;       // result of fn_80253F6C
    /* 0x0C4 */ u16 _0c4;       // state of fn_801518A8
    /* 0x0C6 */ u8 _unk0C6[0x6];
    /* 0x0CC */ u16 _0cc;
    /* 0x0CE */ u8 _unk0CE[0x2];
    /* 0x0D0 */ u32 _0d0; // button in the result of fn_80059A6C
    /* 0x0D4 */ Unk8015F6E0 *_0d4;
    /* 0x0D8 */ Unk8011C974 *_0d8;
    /* 0x0DC */ Unk80151474_0DC _0dc[2]; // one for each side
    /* 0x0F4 */ BoxPokemon *_0f4[MAX_PARTY_SIZE];
    /* 0x10C */ BoxPokemon *_10c[MAX_PARTY_SIZE];
    /* 0x124 */ const u16 *_124; // names of the two sides
    /* 0x128 */ const u16 *_128;
    /* 0x12C */ u8 _12c[2][MAX_PARTY_SIZE]; // index in _138 of the mark of each chosen Pokemon
    /* 0x138 */ GStexture *_138[2];
    /* 0x140 */ u16 _140; // side that chooses
    /* 0x142 */ u16 _142; // channel of its controller

    // Buttons, for the way the Wii Remote is held.
    /* 0x144 */ u32 _144; // left
    /* 0x148 */ u32 _148; // right
    /* 0x14C */ u32 _14c; // up
    /* 0x150 */ u32 _150; // down
    /* 0x154 */ u32 _154;
    /* 0x158 */ u32 _158;
    /* 0x15C */ u32 _15c;
    /* 0x160 */ u32 _160;
    /* 0x164 */ u32 _164;
    /* 0x168 */ u32 _168;
    /* 0x16C */ u8 _16c;  // selected Pokemon
    /* 0x16D */ u8 _16d;  // number of Pokemon that the opponent chose
    /* 0x16E */ u8 _16e;  // way the Wii Remote is held, from Unk8015F690::_4c
    /* 0x170 */ f64 _170; // time when the message of fn_801558F0 appeared
    /* 0x178 */ f64 _178; // time when the player started to choose
    /* 0x180 */ u32 _180; // result of fn_801502A0
    /* 0x184 */ BoxPokemon *_184;
};

static void fn_801518A8(f32 deltaTime);
static void fn_8015300C();
static void fn_801531EC(s16 handle, Unk8025402C *element);
static void fn_8015330C(s16 handle, Unk802540F8 *element);
static void fn_80153398(s16 handle);
static void fn_801534A0(s16 handle, Unk8025402C *element);
static void fn_80153E78(s16 handle, Unk802540F8 *element);
static void fn_80154288(s16 handle, Unk8025402C *element);
static void fn_801548D8(s16 handle, Unk802540F8 *element);
static void fn_80154CD8(s16 handle);
static void fn_80154D48(s16 handle, Unk8025402C *element);
static void fn_80154D74(s16 handle, Unk802540F8 *element);
static void fn_80154EE4(BOOL visible);
static void fn_80154F84(u16 layout, u32 animation);
static void fn_80154F9C(u16 layout, u32 visible);
static BOOL fn_80154FB8(u16 layout);
static void fn_80155000();
static void fn_801550D8(u8 selection, u8 side);
static BOOL fn_8015524C(u8 slot, u8 side, BOOL playSound, BOOL arg3);
static void fn_80155658(BOOL arg0);

/* 0x8041E228 */ static u8 lbl_8041E228[12][MAX_PARTY_SIZE + 1] = {
    // Orders in which the opponent chooses. The last Pokemon of each row is chosen and removed first.
    {0, 1, 2, 3, 4, 5, 5},
    {1, 2, 3, 4, 5, 0, 0},
    {2, 3, 4, 5, 0, 1, 1},
    {3, 4, 5, 0, 1, 2, 2},
    {4, 5, 0, 1, 2, 3, 3},
    {5, 0, 1, 2, 3, 4, 4},
    {0, 2, 4, 1, 3, 5, 5},
    {2, 4, 0, 3, 5, 1, 1},
    {4, 0, 2, 5, 1, 3, 3},
    {1, 3, 5, 0, 2, 4, 4},
    {3, 5, 1, 2, 4, 0, 0},
    {5, 1, 3, 4, 0, 2, 2},
};
/* 0x80487380 */ static Unk80151474 lbl_80487380;
/* 0x80487508 */ static u16 lbl_80487508[20];
/* 0x80487530 */ static u16 lbl_80487530[20];
/* 0x8063D590 */ static Unk80151474 *lbl_8063D590 = &lbl_80487380;

// TODO Name: loads the layouts of the menu and starts it
void fn_80151474() {
    fn_80056458(TRUE);
    lbl_8063D590->_0d4 = fn_8015F6E0();
    lbl_8063D590->_0d8 = fn_8011C974();
    GSfsys::loadFsys(0x405);
    GSfsys::loadFsys(0x404);
    lbl_8063D590->_000[22] = fn_80055D98(0x404, 0x27BB1A00);
    lbl_8063D590->_000[23] = fn_80055D98(0x404, 0x27981A00);
    lbl_8063D590->_000[24] = fn_80055D98(0x404, 0x27991A00);
    lbl_8063D590->_000[30] = fn_80055D98(0xE, 0x19A51A00);
    lbl_8063D590->_080[30] = fn_80253C38(lbl_8063D590->_000[30], fn_80154CD8, fn_80154D48, fn_80154D74, -1, 0, TRUE, 0);
    lbl_8063D590->_080[23] = fn_80253C38(lbl_8063D590->_000[23], fn_80153398, fn_801534A0, fn_80153E78, -1, 0, TRUE, 0);
    lbl_8063D590->_080[24] = fn_80253C38(lbl_8063D590->_000[24], NULL, fn_80154288, fn_801548D8, -1, 0, TRUE, 0);
    lbl_8063D590->_080[22] = fn_80253C38(lbl_8063D590->_000[22], NULL, fn_801531EC, fn_8015330C, -1, 0, TRUE, 0);
    lbl_8063D590->_0c4 = 1;
    lbl_8063D590->_0c0 = fn_80253F6C(fn_801518A8, fn_8015300C, -1);
    GSfsys::fn_80249890(0x404);
    GScache::freeFsysCacheEntries(0x404);
    fn_80056230();
    lbl_8063D590->_16e = fn_8015F690()->_4c;
    switch (lbl_8063D590->_16e) {
        case 0:
        default:
            lbl_8063D590->_144 = WPAD_BUTTON_LEFT;
            lbl_8063D590->_148 = WPAD_BUTTON_RIGHT;
            lbl_8063D590->_14c = WPAD_BUTTON_UP;
            lbl_8063D590->_150 = WPAD_BUTTON_DOWN;
            lbl_8063D590->_154 = WPAD_BUTTON_A;
            lbl_8063D590->_158 = WPAD_BUTTON_B;
            lbl_8063D590->_15c = WPAD_BUTTON_1;
            lbl_8063D590->_160 = WPAD_BUTTON_2;
            lbl_8063D590->_164 = WPAD_BUTTON_MINUS;
            lbl_8063D590->_168 = WPAD_BUTTON_PLUS;
            break;
        case 1:
            lbl_8063D590->_144 = WPAD_BUTTON_LEFT;
            lbl_8063D590->_148 = WPAD_BUTTON_RIGHT;
            lbl_8063D590->_14c = WPAD_BUTTON_UP;
            lbl_8063D590->_150 = WPAD_BUTTON_DOWN;
            lbl_8063D590->_154 = WPAD_BUTTON_A;
            lbl_8063D590->_158 = WPAD_BUTTON_B;
            lbl_8063D590->_15c = WPAD_BUTTON_1;
            lbl_8063D590->_160 = WPAD_BUTTON_2;
            lbl_8063D590->_164 = WPAD_BUTTON_MINUS;
            lbl_8063D590->_168 = WPAD_BUTTON_PLUS;
            break;
        case 2:
            lbl_8063D590->_144 = WPAD_BUTTON_UP;
            lbl_8063D590->_148 = WPAD_BUTTON_DOWN;
            lbl_8063D590->_14c = WPAD_BUTTON_RIGHT;
            lbl_8063D590->_150 = WPAD_BUTTON_LEFT;
            lbl_8063D590->_154 = WPAD_BUTTON_2;
            lbl_8063D590->_158 = WPAD_BUTTON_1;
            lbl_8063D590->_15c = WPAD_BUTTON_B;
            lbl_8063D590->_160 = WPAD_BUTTON_A;
            lbl_8063D590->_164 = WPAD_BUTTON_MINUS;
            lbl_8063D590->_168 = WPAD_BUTTON_PLUS;
            break;
    }
    lbl_8063D590->_142 = 0;
    lbl_8063D590->_140 = 0;
    fn_80155000();
}

// TODO Name: frees the layouts and the files of fn_80151474
void fn_801517F8() {
    for (u16 i = 0; i < 32; i++) {
        if (lbl_8063D590->_000[i] != NULL) {
            fn_80253CCC(lbl_8063D590->_080[i]);
            fn_80055E30(lbl_8063D590->_000[i]);
            lbl_8063D590->_080[i] = -1;
            lbl_8063D590->_000[i] = NULL;
        }
    }
    fn_80253F8C(lbl_8063D590->_0c0);
    lbl_8063D590->_0c0 = -1;
    GSfsys::fn_80249890(0x405);
    GScache::freeFsysCacheEntries(0x405);
}

static inline u8 getAlpha(Unk802540F8 *element) {
    return element->_0c._5;
}

static inline u16 random() {
    u32 *seed = GSmath::getRandSeed();
    *seed = *seed * 0x343FD + 0x269EC3;
    return *seed >> 16;
}

// TODO Name: runs one state of the menu each frame. fn_80151474 registers it with fn_80253F6C.
static void fn_801518A8(f32 deltaTime) {
    u32 buttons;
    if (lbl_8063D590->_0d8->_0000_24 == 0) {
        buttons = fn_80059A6C(0x80000000, 0, 0, 1);
    } else {
        buttons = fn_80059A6C(0x80000000, (u8)lbl_8063D590->_142, 0, 1);
    }
    switch (lbl_8063D590->_0c4) {
        case 0x1:
            for (u8 i = 0; i < MAX_PARTY_SIZE; i++) {
                lbl_8063D590->_0f4[i] = lbl_8063D590->_0d8->_1ffc[0]._1fc[i].boxMon();
                lbl_8063D590->_10c[i] = lbl_8063D590->_0d8->_2dd4[0]._1fc[i].boxMon();
            }
            lbl_8063D590->_124 = lbl_8063D590->_0d8->_1ffc[0]._000._004;
            lbl_8063D590->_128 = lbl_8063D590->_0d8->_2dd4[0]._000._004;
            fn_80154EE4(TRUE);
            fn_80154F9C(23, TRUE);
            fn_80154F9C(24, TRUE);
            fn_80154F84(23, 13);
            fn_80154F84(24, 13);
            lbl_8063D590->_138[0] = fn_8005A9F8(0x4E);
            lbl_8063D590->_138[1] = fn_8005A9F8(0x4D);
            if (lbl_8063D590->_0d8->_008a._0c_7 == 2) {
                fn_8011E0AC(50);
                lbl_8063D590->_0d8->_044c[0] = lbl_8063D590->_0d8->_1ffc[0];
                lbl_8063D590->_0d8->_1224[0] = lbl_8063D590->_0d8->_2dd4[0];
            }
            if (lbl_8063D590->_0d8->_001b == 2) {
                lbl_8063D590->_0c4 = 2;
            } else {
                lbl_8063D590->_0c4 = 5;
            }
            fn_800563EC(10, FALSE);
            break;
        case 0x2:
            if (fn_80253DD0(lbl_8063D590->_080[23]) == 3) {
                fn_800598F8(0, 0);
                lbl_8063D590->_0c4 = 3;
                fn_801550D8(0, 0);
                fn_801550D8(0, 1);
            }
            break;
        case 0x3: {
            Unk80151474_0DC *choices[2] = {&lbl_8063D590->_0dc[0], &lbl_8063D590->_0dc[1]};
            BOOL waiting = TRUE;
            if (lbl_8063D590->_0dc[0]._6 == 3 && lbl_8063D590->_0dc[1]._6 == 3) {
                lbl_8063D590->_0c4 = 4;
                break;
            }
            if (choices[lbl_8063D590->_140]->_6 == 2) {
                lbl_8063D590->_0c4 = 0xD;
                break;
            }
            if (choices[lbl_8063D590->_140]->_6 == 1 && fn_80059A6C(0x8000000, (u8)lbl_8063D590->_142, 0, 1)) {
                choices[lbl_8063D590->_140]->_6 = 2;
                break;
            }
            BoxPokemon *team[MAX_PARTY_SIZE];
            for (u16 i = 0; i < MAX_PARTY_SIZE; i++) {
                if (lbl_8063D590->_140 == 0) {
                    team[i] = lbl_8063D590->_0f4[i];
                } else {
                    team[i] = lbl_8063D590->_10c[i];
                }
            }
            if (fn_80056BD4(team[0]) && (lbl_8063D590->_14c & buttons)) {
                waiting = FALSE;
                fn_8015524C(0, lbl_8063D590->_140, TRUE, TRUE);
            }
            if (fn_80056BD4(team[1]) && (lbl_8063D590->_144 & buttons) && waiting) {
                waiting = FALSE;
                fn_8015524C(1, lbl_8063D590->_140, TRUE, TRUE);
            }
            if (fn_80056BD4(team[2]) && (lbl_8063D590->_148 & buttons) && waiting) {
                waiting = FALSE;
                fn_8015524C(2, lbl_8063D590->_140, TRUE, TRUE);
            }
            if (fn_80056BD4(team[3]) && (lbl_8063D590->_150 & buttons) && waiting) {
                waiting = FALSE;
                fn_8015524C(3, lbl_8063D590->_140, TRUE, TRUE);
            }
            if (fn_80056BD4(team[4]) && (lbl_8063D590->_15c & buttons) && waiting) {
                waiting = FALSE;
                fn_8015524C(4, lbl_8063D590->_140, TRUE, TRUE);
            }
            if (fn_80056BD4(team[5]) && (lbl_8063D590->_160 & buttons) && waiting) {
                fn_8015524C(5, lbl_8063D590->_140, TRUE, TRUE);
            }
            break;
        }
        case 0x4:
            fn_80155658(FALSE);
            lbl_8063D590->_0c4 = 0x14;
            break;
        case 0x5:
            if (fn_80253DD0(lbl_8063D590->_080[23]) == 3) {
                fn_800598F8(0, 0);
                fn_800599C8(51, 0, 0, 52, 53, 0);
                fn_800599C8(52, 0, 51, 0, 54, 0);
                fn_800599C8(53, 51, 0, 54, 55, 0);
                fn_800599C8(54, 52, 53, 0, 56, 0);
                fn_800599C8(55, 53, 0, 56, 0, 0);
                fn_800599C8(56, 54, 55, 0, 0, 0);
                lbl_8063D590->_0d0 = 51;
                lbl_8063D590->_16c = 0;
                fn_801550D8(0, 0);
                fn_801550D8(0, 1);
                u8 order = random() % 12;
                fn_8015524C(lbl_8041E228[order][MAX_PARTY_SIZE], 1, FALSE, FALSE);
                fn_8015524C(lbl_8041E228[order][MAX_PARTY_SIZE], 1, FALSE, FALSE);
                for (u8 i = 0; i < MAX_PARTY_SIZE; i++) {
                    if (lbl_8063D590->_0dc[1]._0[lbl_8041E228[order][i]] != 7) {
                        fn_8015524C(lbl_8041E228[order][i], 1, FALSE, FALSE);
                    }
                }
                lbl_8063D590->_16d = 0;
                for (u8 i = 0; i < MAX_PARTY_SIZE; i++) {
                    lbl_8063D590->_12c[1][i] = 0;
                    if (lbl_8063D590->_0dc[1]._0[i] != 0 && lbl_8063D590->_0dc[1]._0[i] != 7) {
                        lbl_8063D590->_16d++;
                    }
                }
                lbl_8063D590->_178 = fn_8015F7A0();
                lbl_8063D590->_0c4 = 6;
            }
            break;
        case 0x6: {
            u8 count = 2.0 * (fn_8015F7A0() - lbl_8063D590->_178);
            if (count >= lbl_8063D590->_16d) {
                count = lbl_8063D590->_16d;
            }
            if (lbl_8063D590->_0dc[0]._6 == 3) {
                count = lbl_8063D590->_16d;
            }
            for (u8 i = 0; i < count; i++) {
                lbl_8063D590->_12c[1][i] = 1;
            }
            if (lbl_8063D590->_0dc[0]._6 == 3) {
                lbl_8063D590->_0c4 = 7;
                fn_80154F84(23, 14);
                break;
            }
            if (lbl_8063D590->_0dc[0]._6 == 2) {
                fn_80154F84(23, 14);
                lbl_8063D590->_0c4 = 0xA;
                break;
            }
            if (lbl_8063D590->_0dc[0]._6 == 1 && fn_80059A6C(0x8000000, 0, 0, 1)) {
                fn_80154F84(23, 14);
                lbl_8063D590->_0dc[0]._6 = 2;
                break;
            }
            u32 result = fn_80059A6C(0x28, (u8)lbl_8063D590->_0d0, 0, 1);
            if (result != 0) {
                lbl_8063D590->_0d0 = result & 0xFFFF;
                if (result & 0x80000000) {
                    switch (lbl_8063D590->_0d0) {
                        case 51:
                            if (fn_80056BD4(lbl_8063D590->_0f4[0])) {
                                if (lbl_8063D590->_0dc[0]._0[0] != 7) {
                                    fn_80154F84(23, 6);
                                    fn_8015524C(0, 0, TRUE, FALSE);
                                } else {
                                    fn_80155784(lbl_8063D590->_0dc[0]._0, 0, 0);
                                    lbl_8063D590->_0c4 = 0x10;
                                }
                            }
                            lbl_8063D590->_16c = 0;
                            break;
                        case 52:
                            if (fn_80056BD4(lbl_8063D590->_0f4[1])) {
                                if (lbl_8063D590->_0dc[0]._0[1] != 7) {
                                    fn_80154F84(23, 7);
                                    fn_8015524C(1, 0, TRUE, FALSE);
                                } else {
                                    fn_80155784(lbl_8063D590->_0dc[0]._0, 1, 0);
                                    lbl_8063D590->_0c4 = 0x10;
                                }
                            }
                            lbl_8063D590->_16c = 1;
                            break;
                        case 53:
                            if (fn_80056BD4(lbl_8063D590->_0f4[2])) {
                                if (lbl_8063D590->_0dc[0]._0[2] != 7) {
                                    fn_80154F84(23, 8);
                                    fn_8015524C(2, 0, TRUE, FALSE);
                                } else {
                                    fn_80155784(lbl_8063D590->_0dc[0]._0, 2, 0);
                                    lbl_8063D590->_0c4 = 0x10;
                                }
                            }
                            lbl_8063D590->_16c = 2;
                            break;
                        case 54:
                            if (fn_80056BD4(lbl_8063D590->_0f4[3])) {
                                if (lbl_8063D590->_0dc[0]._0[3] != 7) {
                                    fn_80154F84(23, 9);
                                    fn_8015524C(3, 0, TRUE, FALSE);
                                } else {
                                    fn_80155784(lbl_8063D590->_0dc[0]._0, 3, 0);
                                    lbl_8063D590->_0c4 = 0x10;
                                }
                            }
                            lbl_8063D590->_16c = 3;
                            break;
                        case 55:
                            if (fn_80056BD4(lbl_8063D590->_0f4[4])) {
                                if (lbl_8063D590->_0dc[0]._0[4] != 7) {
                                    fn_80154F84(23, 10);
                                    fn_8015524C(4, 0, TRUE, FALSE);
                                } else {
                                    fn_80155784(lbl_8063D590->_0dc[0]._0, 4, 0);
                                    lbl_8063D590->_0c4 = 0x10;
                                }
                            }
                            lbl_8063D590->_16c = 4;
                            break;
                        case 56:
                            if (fn_80056BD4(lbl_8063D590->_0f4[5])) {
                                if (lbl_8063D590->_0dc[0]._0[5] != 7) {
                                    fn_80154F84(23, 11);
                                    fn_8015524C(5, 0, TRUE, FALSE);
                                } else {
                                    fn_80155784(lbl_8063D590->_0dc[0]._0, 5, 0);
                                    lbl_8063D590->_0c4 = 0x10;
                                }
                            }
                            lbl_8063D590->_16c = 5;
                            break;
                    }
                } else {
                    switch (result) {
                        case 51:
                            fn_80154F84(23, 0);
                            lbl_8063D590->_16c = 0;
                            break;
                        case 52:
                            fn_80154F84(23, 1);
                            lbl_8063D590->_16c = 1;
                            break;
                        case 53:
                            fn_80154F84(23, 2);
                            lbl_8063D590->_16c = 2;
                            break;
                        case 54:
                            fn_80154F84(23, 3);
                            lbl_8063D590->_16c = 3;
                            break;
                        case 55:
                            fn_80154F84(23, 4);
                            lbl_8063D590->_16c = 4;
                            break;
                        case 56:
                            fn_80154F84(23, 5);
                            lbl_8063D590->_16c = 5;
                            break;
                    }
                }
            }
            break;
        }
        case 0x7:
            fn_80155658(TRUE);
            lbl_8063D590->_0c4 = 0x14;
            break;
        case 0xA:
            fn_80154F9C(30, FALSE);
            fn_80154F9C(22, TRUE);
            fn_800598F8(0, 0);
            fn_800599C8(61, 0, 0, 62, 0, 0);
            fn_800599C8(62, 0, 61, 0, 0, 0);
            lbl_8063D590->_0c4 = 0xB;
            break;
        case 0xB: {
            u8 count = 2.0 * (fn_8015F7A0() - lbl_8063D590->_178);
            if (count >= lbl_8063D590->_16d) {
                count = lbl_8063D590->_16d;
            }
            for (u8 i = 0; i < count; i++) {
                lbl_8063D590->_12c[1][i] = 1;
            }
            u32 result = fn_80059A6C(0x28, 61, 0, 1);
            if (result != 0) {
                lbl_8063D590->_0d0 = result & 0xFFFF;
                if (result & 0x80000000) {
                    int sound = 0;
                    switch (lbl_8063D590->_0d0) {
                        case 61:
                            fn_80154F84(22, 2);
                            lbl_8063D590->_0c4 = 0xC;
                            sound = 1;
                            lbl_8063D590->_0dc[0]._6 = 3;
                            break;
                        case 62: {
                            fn_80154F84(22, 3);
                            lbl_8063D590->_0c4 = 0xC;
                            u8 slot = 0;
                            u8 last = 0;
                            for (u8 i = 0; i < MAX_PARTY_SIZE; i++) {
                                if (lbl_8063D590->_0dc[0]._0[i] != 0 && lbl_8063D590->_0dc[0]._0[i] != 7 &&
                                    last < lbl_8063D590->_0dc[0]._0[i]) {
                                    last = lbl_8063D590->_0dc[0]._0[i];
                                    slot = i;
                                }
                            }
                            fn_8015524C(slot, 0, TRUE, FALSE);
                            break;
                        }
                    }
                    if (sound != 0) {
                        fn_8005A4CC(sound);
                    }
                } else {
                    switch (result) {
                        case 61: fn_80154F84(22, 0); break;
                        case 62: fn_80154F84(22, 1); break;
                    }
                }
            }
            break;
        }
        case 0xC:
            fn_80154F9C(22, FALSE);
            fn_80154F9C(30, TRUE);
            fn_800598F8(0, 0);
            fn_800599C8(51, 0, 0, 52, 53, 0);
            fn_800599C8(52, 0, 51, 0, 54, 0);
            fn_800599C8(53, 51, 0, 54, 55, 0);
            fn_800599C8(54, 52, 53, 0, 56, 0);
            fn_800599C8(55, 53, 0, 56, 0, 0);
            fn_800599C8(56, 54, 55, 0, 0, 0);
            lbl_8063D590->_0d0 = lbl_8063D590->_16c + 51;
            lbl_8063D590->_0c4 = 6;
            break;
        case 0xD:
            fn_80154F9C(22, TRUE);
            fn_80154F9C(30, FALSE);
            fn_800598F8(0, 0);
            fn_800599C8(61, 0, 0, 62, 0, 0);
            fn_800599C8(62, 0, 61, 0, 0, 0);
            lbl_8063D590->_0c4 = 0xE;
            break;
        case 0xE: {
            u32 result = fn_80059A6C(0x28, 61, (u8)lbl_8063D590->_142, 1);
            Unk80151474_0DC *choices[2] = {&lbl_8063D590->_0dc[0], &lbl_8063D590->_0dc[1]};
            if (result != 0) {
                lbl_8063D590->_0d0 = result & 0xFFFF;
                if (result & 0x80000000) {
                    int sound = 0;
                    switch (lbl_8063D590->_0d0) {
                        case 61:
                            fn_80154F84(22, 2);
                            lbl_8063D590->_0c4 = 0xF;
                            sound = 1;
                            choices[lbl_8063D590->_140]->_6 = 3;
                            if (lbl_8063D590->_140 == 0) {
                                lbl_8063D590->_140++;
                                if (lbl_8063D590->_0d8->_0000_24) {
                                    lbl_8063D590->_142 = 1;
                                }
                            }
                            break;
                        case 62: {
                            fn_80154F84(22, 3);
                            lbl_8063D590->_0c4 = 0xF;
                            u8 slot = 0;
                            u8 last = 0;
                            for (u8 i = 0; i < MAX_PARTY_SIZE; i++) {
                                if (choices[lbl_8063D590->_140]->_0[i] != 0 &&
                                    choices[lbl_8063D590->_140]->_0[i] != 7 &&
                                    last < choices[lbl_8063D590->_140]->_0[i]) {
                                    last = choices[lbl_8063D590->_140]->_0[i];
                                    slot = i;
                                }
                            }
                            fn_8015524C(slot, lbl_8063D590->_140, TRUE, FALSE);
                            break;
                        }
                    }
                    if (sound != 0) {
                        fn_8005A4CC(sound);
                    }
                } else {
                    switch (result) {
                        case 61: fn_80154F84(22, 0); break;
                        case 62: fn_80154F84(22, 1); break;
                    }
                }
            }
            break;
        }
        case 0xF:
            fn_80154F9C(22, FALSE);
            fn_80154F9C(30, TRUE);
            fn_800598F8(0, 0);
            lbl_8063D590->_0c4 = 3;
            break;
        case 0x14: break;
    }
}

// TODO Name: draws the message about a Pokemon that cannot be chosen. fn_80151474 registers it with fn_80253F6C.
static void fn_8015300C() {
    switch (lbl_8063D590->_0c4) {
        case 0x10:
            fn_8000B170(0x222, 0, 1.0f);
            fn_801558F0(lbl_8063D590->_180, lbl_8063D590->_184);
            lbl_8063D590->_170 = fn_8015F7A0();
            lbl_8063D590->_0c4 = 0x11;
            break;
        case 0x11:
            fn_801558F0(lbl_8063D590->_180, lbl_8063D590->_184);
            if (fn_8015F7A0() - lbl_8063D590->_170 >= 1.0) {
                if (fn_8015F7A0() - lbl_8063D590->_170 >= 5.0) {
                    lbl_8063D590->_0c4 = 6;
                }
                if (fn_80059A6C(0x80, 0, 0, 1) == 0x80000000) {
                    lbl_8063D590->_0c4 = 6;
                }
            }
            break;
        case 0x12:
            fn_8000B170(0x222, 0, 1.0f);
            fn_801558F0(lbl_8063D590->_180, lbl_8063D590->_184);
            lbl_8063D590->_170 = fn_8015F7A0();
            lbl_8063D590->_0c4 = 0x13;
            break;
        case 0x13:
            fn_801558F0(lbl_8063D590->_180, lbl_8063D590->_184);
            if (fn_8015F7A0() - lbl_8063D590->_170 >= 1.0) {
                if (fn_8015F7A0() - lbl_8063D590->_170 >= 5.0) {
                    lbl_8063D590->_0c4 = 3;
                }
                if (fn_80059A6C(0x80, 0, (u8)lbl_8063D590->_142, 1) == 0x80000000) {
                    lbl_8063D590->_0c4 = 3;
                }
            }
            break;
    }
}

// TODO Name: fn_8009C1A8 waits for it after fn_80151474
BOOL fn_801531D4() {
    return lbl_8063D590->_0c4 == 0x14;
}

// TODO Name: called for each element of layout 22, the confirmation
static void fn_801531EC(s16 handle, Unk8025402C *element) {
    Unk80250F18_88 *text;
    Unk80250F18_88 *elementText;
    u32 id;
    u32 message = 0;
    fn_80253E8C(handle, element, 3, &id);
    fn_80253E8C(handle, element, 5, &elementText);
    text = elementText;
    switch (id) {
        case 6:
            message = 0x4646;
            text->_0 = lbl_80487508;
            break;
        case 8:
            message = 0x4647;
            text->_0 = lbl_80487530;
            break;
        case 4: fn_80253EB4(handle, element, 2, 0x5237); break;
    }
    if (message != 0) {
        fn_802503D8(message, text->_0);
        text->_4.r = element->_2;
        text->_4.g = element->_3;
        text->_4.b = element->_4;
        text->_4.a = element->_5;
        text->_9 = 0x84;
        fn_80253EB4(handle, element, 2, -2);
    }
}

// TODO Name: called when an element of layout 22 is drawn. Places its two buttons.
static void fn_8015330C(s16 handle, Unk802540F8 *element) {
    u32 id;
    f32 corners[8];
    fn_80253EDC(handle, element, 3, &id);
    fn_80253EDC(handle, element, 6, corners);
    switch (id) {
        case 1: fn_80059A3C(61, corners); break;
        case 2: fn_80059A3C(62, corners); break;
    }
}

// TODO Name: called each frame for layout 23. Goes back to the animation of the selected Pokemon.
static void fn_80153398(s16 handle) {
    u32 visible;
    fn_80253E4C(handle, 8, &visible);
    if (visible && fn_80253DD0(handle) == 3) {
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

/* 0x8041E2D0 */ static u32 lbl_8041E2D0[MAX_PARTY_SIZE] = {
    0x27B40C00,
    0x27B50C00,
    0x27B60C00,
    0x27B70C00,
    0x27B80C00,
    0x27B90C00,
};

// TODO Name: called for each element of layout 23, the team of side 0
static void fn_801534A0(s16 handle, Unk8025402C *element) {
    u32 id;
    fn_80253E8C(handle, element, 3, &id);
    if (lbl_8063D590->_0d8->_001b == 2) {
        if (lbl_8063D590->_140 == 1) {
            switch (id) {
                case 12:
                case 18:
                case 24:
                case 30:
                case 36:
                case 42: fn_80253EB4(handle, element, 1, 0); return;
            }
        }
        if (lbl_8063D590->_140 == 0) {
            if (!fn_80056BD4(lbl_8063D590->_0f4[0]) && id == 12) {
                fn_80253EB4(handle, element, 1, 0);
                return;
            }
            if (!fn_80056BD4(lbl_8063D590->_0f4[1]) && id == 18) {
                fn_80253EB4(handle, element, 1, 0);
                return;
            }
            if (!fn_80056BD4(lbl_8063D590->_0f4[2]) && id == 24) {
                fn_80253EB4(handle, element, 1, 0);
                return;
            }
            if (!fn_80056BD4(lbl_8063D590->_0f4[3]) && id == 30) {
                fn_80253EB4(handle, element, 1, 0);
                return;
            }
            if (!fn_80056BD4(lbl_8063D590->_0f4[4]) && id == 36) {
                fn_80253EB4(handle, element, 1, 0);
                return;
            }
            if (!fn_80056BD4(lbl_8063D590->_0f4[5]) && id == 42) {
                fn_80253EB4(handle, element, 1, 0);
                return;
            }
        }
    }
    switch (id) {
        case 2:
            fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(lbl_8063D590->_138[lbl_8063D590->_12c[0][0]]));
            break;
        case 3:
            fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(lbl_8063D590->_138[lbl_8063D590->_12c[0][1]]));
            break;
        case 4:
            fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(lbl_8063D590->_138[lbl_8063D590->_12c[0][2]]));
            break;
        case 5:
            fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(lbl_8063D590->_138[lbl_8063D590->_12c[0][3]]));
            break;
        case 6:
            fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(lbl_8063D590->_138[lbl_8063D590->_12c[0][4]]));
            break;
        case 7:
            fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(lbl_8063D590->_138[lbl_8063D590->_12c[0][5]]));
            break;
        case 45:
            if (lbl_8063D590->_0d8->_001b == 2) {
                fn_80253EB4(handle, element, 1, 0);
            } else if (lbl_8063D590->_0dc[0]._0[0] == 0 || lbl_8063D590->_0dc[0]._0[0] == 7) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 46:
            if (lbl_8063D590->_0d8->_001b == 2) {
                fn_80253EB4(handle, element, 1, 0);
            } else if (lbl_8063D590->_0dc[0]._0[1] == 0 || lbl_8063D590->_0dc[0]._0[1] == 7) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 47:
            if (lbl_8063D590->_0d8->_001b == 2) {
                fn_80253EB4(handle, element, 1, 0);
            } else if (lbl_8063D590->_0dc[0]._0[2] == 0 || lbl_8063D590->_0dc[0]._0[2] == 7) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 48:
            if (lbl_8063D590->_0d8->_001b == 2) {
                fn_80253EB4(handle, element, 1, 0);
            } else if (lbl_8063D590->_0dc[0]._0[3] == 0 || lbl_8063D590->_0dc[0]._0[3] == 7) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 49:
            if (lbl_8063D590->_0d8->_001b == 2) {
                fn_80253EB4(handle, element, 1, 0);
            } else if (lbl_8063D590->_0dc[0]._0[4] == 0 || lbl_8063D590->_0dc[0]._0[4] == 7) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 50:
            if (lbl_8063D590->_0d8->_001b == 2) {
                fn_80253EB4(handle, element, 1, 0);
            } else if (lbl_8063D590->_0dc[0]._0[5] == 0 || lbl_8063D590->_0dc[0]._0[5] == 7) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 12:
            if (lbl_8063D590->_0d8->_001b == 2) {
                fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005AC60(0x405, 0x27B30C00)));
            } else if (lbl_8063D590->_0dc[0]._0[0] != 0 && lbl_8063D590->_0dc[0]._0[0] != 7) {
                fn_80253EB4(handle,
                            element,
                            1,
                            reinterpret_cast<u32>(fn_8005AC60(0x405, lbl_8041E2D0[lbl_8063D590->_0dc[0]._0[0] - 1])));
            }
            break;
        case 18:
            if (lbl_8063D590->_0d8->_001b == 2) {
                fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005AC60(0x405, 0x27B00C00)));
            } else if (lbl_8063D590->_0dc[0]._0[1] != 0 && lbl_8063D590->_0dc[0]._0[1] != 7) {
                fn_80253EB4(handle,
                            element,
                            1,
                            reinterpret_cast<u32>(fn_8005AC60(0x405, lbl_8041E2D0[lbl_8063D590->_0dc[0]._0[1] - 1])));
            }
            break;
        case 24:
            if (lbl_8063D590->_0d8->_001b == 2) {
                fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005AC60(0x405, 0x27B10C00)));
            } else if (lbl_8063D590->_0dc[0]._0[2] != 0 && lbl_8063D590->_0dc[0]._0[2] != 7) {
                fn_80253EB4(handle,
                            element,
                            1,
                            reinterpret_cast<u32>(fn_8005AC60(0x405, lbl_8041E2D0[lbl_8063D590->_0dc[0]._0[2] - 1])));
            }
            break;
        case 30:
            if (lbl_8063D590->_0d8->_001b == 2) {
                fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005AC60(0x405, 0x27B20C00)));
            } else if (lbl_8063D590->_0dc[0]._0[3] != 0 && lbl_8063D590->_0dc[0]._0[3] != 7) {
                fn_80253EB4(handle,
                            element,
                            1,
                            reinterpret_cast<u32>(fn_8005AC60(0x405, lbl_8041E2D0[lbl_8063D590->_0dc[0]._0[3] - 1])));
            }
            break;
        case 36:
            if (lbl_8063D590->_0d8->_001b == 2) {
                if (lbl_8063D590->_16e != 2) {
                    fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005AC60(0x405, 0x27AC0C00)));
                } else {
                    fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005AC60(0x405, 0x27AF0C00)));
                }
            } else if (lbl_8063D590->_0dc[0]._0[4] != 0 && lbl_8063D590->_0dc[0]._0[4] != 7) {
                fn_80253EB4(handle,
                            element,
                            1,
                            reinterpret_cast<u32>(fn_8005AC60(0x405, lbl_8041E2D0[lbl_8063D590->_0dc[0]._0[4] - 1])));
            }
            break;
        case 42:
            if (lbl_8063D590->_0d8->_001b == 2) {
                if (lbl_8063D590->_16e != 2) {
                    fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005AC60(0x405, 0x27AD0C00)));
                } else {
                    fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005AC60(0x405, 0x27AE0C00)));
                }
            } else if (lbl_8063D590->_0dc[0]._0[5] != 0 && lbl_8063D590->_0dc[0]._0[5] != 7) {
                fn_80253EB4(handle,
                            element,
                            1,
                            reinterpret_cast<u32>(fn_8005AC60(0x405, lbl_8041E2D0[lbl_8063D590->_0dc[0]._0[5] - 1])));
            }
            break;
        case 59:
            if (lbl_8063D590->_0dc[0]._6 == 1) {
                fn_80253EB4(handle, element, 2, 0x2A6B);
            }
            break;
        case 60:
            if (lbl_8063D590->_0dc[0]._6 == 1) {
                switch (lbl_8063D590->_16e) {
                    case 0:  fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(0x3E))); break;
                    case 1:  fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(0x3D))); break;
                    default: fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(0x3B))); break;
                }
            }
            break;
        case 14: fn_8005B294(handle, element, lbl_8063D590->_0f4[0]); break;
        case 20: fn_8005B294(handle, element, lbl_8063D590->_0f4[1]); break;
        case 26: fn_8005B294(handle, element, lbl_8063D590->_0f4[2]); break;
        case 32: fn_8005B294(handle, element, lbl_8063D590->_0f4[3]); break;
        case 38: fn_8005B294(handle, element, lbl_8063D590->_0f4[4]); break;
        case 44: fn_8005B294(handle, element, lbl_8063D590->_0f4[5]); break;
    }
}

// TODO Name: called when an element of layout 23 is drawn
static void fn_80153E78(s16 handle, Unk802540F8 *element) {
    u32 id;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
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
    f32 corners[8];
    fn_80253EDC(handle, element, 6, corners);
    u8 alpha = element->_0c._5;
    u32 color = 0xFFFFFF00 | alpha;
    s32 x = corners[0];
    s32 y = corners[4];
    s32 width = corners[1] - corners[0];
    s32 height = corners[6] - corners[4];
    switch (id) {
        case 51:
        case 52:
        case 53:
        case 54:
        case 55:
        case 56:
            if (lbl_8063D590->_0d8->_001b == 2) {
                return;
            }
            break;
    }
    if (fn_80154FB8(22)) {
        switch (id) {
            case 51:
            case 52:
            case 53:
            case 54:
            case 55:
            case 56: return;
        }
    }
    switch (id) {
        case 51: fn_80059A3C(51, corners); break;
        case 52: fn_80059A3C(52, corners); break;
        case 53: fn_80059A3C(53, corners); break;
        case 54: fn_80059A3C(54, corners); break;
        case 55: fn_80059A3C(55, corners); break;
        case 56: fn_80059A3C(56, corners); break;
        case 8:
            fn_8015C308(0xF, lbl_8063D590->_124);
            fn_80250134(0x3F9, x, y, width, height, color);
            break;
        case 10: fn_8012D530(lbl_8063D590->_0f4[0], corners, alpha); break;
        case 16: fn_8012D530(lbl_8063D590->_0f4[1], corners, alpha); break;
        case 22: fn_8012D530(lbl_8063D590->_0f4[2], corners, alpha); break;
        case 28: fn_8012D530(lbl_8063D590->_0f4[3], corners, alpha); break;
        case 34: fn_8012D530(lbl_8063D590->_0f4[4], corners, alpha); break;
        case 40: fn_8012D530(lbl_8063D590->_0f4[5], corners, alpha); break;
        case 11: fn_8012D640(lbl_8063D590->_0f4[0], corners, alpha, 1); break;
        case 17: fn_8012D640(lbl_8063D590->_0f4[1], corners, alpha, 1); break;
        case 23: fn_8012D640(lbl_8063D590->_0f4[2], corners, alpha, 1); break;
        case 29: fn_8012D640(lbl_8063D590->_0f4[3], corners, alpha, 1); break;
        case 35: fn_8012D640(lbl_8063D590->_0f4[4], corners, alpha, 1); break;
        case 41: fn_8012D640(lbl_8063D590->_0f4[5], corners, alpha, 1); break;
        case 13: fn_8005B328(handle, element, lbl_8063D590->_0f4[0], 0); break;
        case 19: fn_8005B328(handle, element, lbl_8063D590->_0f4[1], 0); break;
        case 25: fn_8005B328(handle, element, lbl_8063D590->_0f4[2], 0); break;
        case 31: fn_8005B328(handle, element, lbl_8063D590->_0f4[3], 0); break;
        case 37: fn_8005B328(handle, element, lbl_8063D590->_0f4[4], 0); break;
        case 43: fn_8005B328(handle, element, lbl_8063D590->_0f4[5], 0); break;
    }
}

// TODO Name: called for each element of layout 24, the team of side 1
static void fn_80154288(s16 handle, Unk8025402C *element) {
    u32 id;
    fn_80253E8C(handle, element, 3, &id);
    if (lbl_8063D590->_0d8->_001b == 2) {
        if (lbl_8063D590->_140 == 0) {
            switch (id) {
                case 12:
                case 18:
                case 24:
                case 30:
                case 36:
                case 42: fn_80253EB4(handle, element, 1, 0); return;
            }
        }
        if (lbl_8063D590->_140 == 1) {
            if (!fn_80056BD4(lbl_8063D590->_10c[0]) && id == 12) {
                fn_80253EB4(handle, element, 1, 0);
                return;
            }
            if (!fn_80056BD4(lbl_8063D590->_10c[1]) && id == 18) {
                fn_80253EB4(handle, element, 1, 0);
                return;
            }
            if (!fn_80056BD4(lbl_8063D590->_10c[2]) && id == 24) {
                fn_80253EB4(handle, element, 1, 0);
                return;
            }
            if (!fn_80056BD4(lbl_8063D590->_10c[3]) && id == 30) {
                fn_80253EB4(handle, element, 1, 0);
                return;
            }
            if (!fn_80056BD4(lbl_8063D590->_10c[4]) && id == 36) {
                fn_80253EB4(handle, element, 1, 0);
                return;
            }
            if (!fn_80056BD4(lbl_8063D590->_10c[5]) && id == 42) {
                fn_80253EB4(handle, element, 1, 0);
                return;
            }
        }
    }
    switch (id) {
        case 2:
            fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(lbl_8063D590->_138[lbl_8063D590->_12c[1][0]]));
            break;
        case 3:
            fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(lbl_8063D590->_138[lbl_8063D590->_12c[1][1]]));
            break;
        case 4:
            fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(lbl_8063D590->_138[lbl_8063D590->_12c[1][2]]));
            break;
        case 5:
            fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(lbl_8063D590->_138[lbl_8063D590->_12c[1][3]]));
            break;
        case 6:
            fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(lbl_8063D590->_138[lbl_8063D590->_12c[1][4]]));
            break;
        case 7:
            fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(lbl_8063D590->_138[lbl_8063D590->_12c[1][5]]));
            break;
        case 45:
        case 46:
        case 47:
        case 48:
        case 49:
        case 50: fn_80253EB4(handle, element, 1, 0); break;
        case 12:
            if (lbl_8063D590->_0d8->_001b == 2) {
                fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005AC60(0x405, 0x27B30C00)));
            }
            break;
        case 18:
            if (lbl_8063D590->_0d8->_001b == 2) {
                fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005AC60(0x405, 0x27B00C00)));
            }
            break;
        case 24:
            if (lbl_8063D590->_0d8->_001b == 2) {
                fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005AC60(0x405, 0x27B10C00)));
            }
            break;
        case 30:
            if (lbl_8063D590->_0d8->_001b == 2) {
                fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005AC60(0x405, 0x27B20C00)));
            }
            break;
        case 36:
            if (lbl_8063D590->_0d8->_001b == 2) {
                if (lbl_8063D590->_16e != 2) {
                    fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005AC60(0x405, 0x27AC0C00)));
                } else {
                    fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005AC60(0x405, 0x27AF0C00)));
                }
            }
            break;
        case 42:
            if (lbl_8063D590->_0d8->_001b == 2) {
                if (lbl_8063D590->_16e != 2) {
                    fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005AC60(0x405, 0x27AD0C00)));
                } else {
                    fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005AC60(0x405, 0x27AE0C00)));
                }
            }
            break;
        case 59:
            if (lbl_8063D590->_0d8->_001b == 2 && lbl_8063D590->_0dc[1]._6 == 1) {
                fn_80253EB4(handle, element, 2, 0x2A6B);
            }
            break;
        case 60:
            if (lbl_8063D590->_0d8->_001b == 2 && lbl_8063D590->_0dc[1]._6 == 1) {
                switch (lbl_8063D590->_16e) {
                    case 0:  fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(0x3E))); break;
                    case 1:  fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(0x3D))); break;
                    default: fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(0x3B))); break;
                }
            }
            break;
        case 14: fn_8005B294(handle, element, lbl_8063D590->_10c[0]); break;
        case 20: fn_8005B294(handle, element, lbl_8063D590->_10c[1]); break;
        case 26: fn_8005B294(handle, element, lbl_8063D590->_10c[2]); break;
        case 32: fn_8005B294(handle, element, lbl_8063D590->_10c[3]); break;
        case 38: fn_8005B294(handle, element, lbl_8063D590->_10c[4]); break;
        case 44: fn_8005B294(handle, element, lbl_8063D590->_10c[5]); break;
    }
}

// TODO Name: called when an element of layout 24 is drawn
static void fn_801548D8(s16 handle, Unk802540F8 *element) {
    u32 id;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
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
    f32 corners[8];
    fn_80253EDC(handle, element, 6, corners);
    u8 alpha = element->_0c._5;
    u32 color = 0xFFFFFF00 | alpha;
    s32 x = corners[0];
    s32 y = corners[4];
    s32 width = corners[1] - corners[0];
    s32 height = corners[6] - corners[4];
    switch (id) {
        case 8:
            fn_8015C308(0xF, lbl_8063D590->_128);
            fn_80250134(0x3F9, x, y, width, height, color);
            break;
        case 10: fn_8012D530(lbl_8063D590->_10c[0], corners, alpha); break;
        case 16: fn_8012D530(lbl_8063D590->_10c[1], corners, alpha); break;
        case 22: fn_8012D530(lbl_8063D590->_10c[2], corners, alpha); break;
        case 28: fn_8012D530(lbl_8063D590->_10c[3], corners, alpha); break;
        case 34: fn_8012D530(lbl_8063D590->_10c[4], corners, alpha); break;
        case 40: fn_8012D530(lbl_8063D590->_10c[5], corners, alpha); break;
        case 11:
            if (lbl_8063D590->_0d8->_001b == 2) {
                fn_8012D640(lbl_8063D590->_10c[0], corners, alpha, 1);
            } else {
                fn_8012D640(lbl_8063D590->_10c[0], corners, alpha, 0);
            }
            break;
        case 17:
            if (lbl_8063D590->_0d8->_001b == 2) {
                fn_8012D640(lbl_8063D590->_10c[1], corners, alpha, 1);
            } else {
                fn_8012D640(lbl_8063D590->_10c[1], corners, alpha, 0);
            }
            break;
        case 23:
            if (lbl_8063D590->_0d8->_001b == 2) {
                fn_8012D640(lbl_8063D590->_10c[2], corners, alpha, 1);
            } else {
                fn_8012D640(lbl_8063D590->_10c[2], corners, alpha, 0);
            }
            break;
        case 29:
            if (lbl_8063D590->_0d8->_001b == 2) {
                fn_8012D640(lbl_8063D590->_10c[3], corners, alpha, 1);
            } else {
                fn_8012D640(lbl_8063D590->_10c[3], corners, alpha, 0);
            }
            break;
        case 35:
            if (lbl_8063D590->_0d8->_001b == 2) {
                fn_8012D640(lbl_8063D590->_10c[4], corners, alpha, 1);
            } else {
                fn_8012D640(lbl_8063D590->_10c[4], corners, alpha, 0);
            }
            break;
        case 41:
            if (lbl_8063D590->_0d8->_001b == 2) {
                fn_8012D640(lbl_8063D590->_10c[5], corners, alpha, 1);
            } else {
                fn_8012D640(lbl_8063D590->_10c[5], corners, alpha, 0);
            }
            break;
        case 13: fn_8005B328(handle, element, lbl_8063D590->_10c[0], 0); break;
        case 19: fn_8005B328(handle, element, lbl_8063D590->_10c[1], 0); break;
        case 25: fn_8005B328(handle, element, lbl_8063D590->_10c[2], 0); break;
        case 31: fn_8005B328(handle, element, lbl_8063D590->_10c[3], 0); break;
        case 37: fn_8005B328(handle, element, lbl_8063D590->_10c[4], 0); break;
        case 43: fn_8005B328(handle, element, lbl_8063D590->_10c[5], 0); break;
    }
}

// TODO Name: called each frame for layout 30. Hides it when it has closed.
static void fn_80154CD8(s16 handle) {
    if (fn_80154FB8(30) && fn_80253DE0(handle) == 1 && fn_80253DD0(handle) == 3) {
        fn_80253DF0(handle, 8, FALSE);
    }
}

// TODO Name: called for each element of layout 30
static void fn_80154D48(s16 handle, Unk8025402C *element) {
    u32 id;
    fn_80253E8C(handle, element, 3, &id);
}

// TODO Name: called when an element of layout 30 is drawn. Writes the number of Pokemon to choose.
static void fn_80154D74(s16 handle, Unk802540F8 *element) {
    u32 id;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 1: {
            u32 message = 0x313C;
            fn_8015C308(0x17, reinterpret_cast<const void *>(lbl_8063D590->_140 + 1));
            if (!lbl_8063D590->_0cc) {
                u16 count = lbl_8063D590->_0d8->_008a._06;
                if (count != 0 && count != 7) {
                    fn_8015C308(0x18, reinterpret_cast<const void *>(count));
                } else {
                    if (count == 7) {
                        if (lbl_8063D590->_0d8->_0008 == 1) {
                            fn_8015C308(0x18, reinterpret_cast<const void *>(4));
                        } else {
                            fn_8015C308(0x18, reinterpret_cast<const void *>(3));
                        }
                    }
                    if (lbl_8063D590->_0d8->_008a._06 == 0) {
                        message = 0x5236;
                    }
                }
            }
            if (message != 0) {
                f32 corners[8];
                fn_80253EDC(handle, element, 6, corners);
                s32 width = corners[1] - corners[0];
                s32 height = corners[6] - corners[4];
                fn_80250134(message, corners[0], corners[4], width, height, 0xFFFFFF00 | getAlpha(element));
            }
            break;
        }
        case 0: break;
    }
}

// TODO Name: opens or closes layout 30
static void fn_80154EE4(BOOL visible) {
    if (visible) {
        if (fn_80154FB8(30)) {
            if (fn_80253DE0(lbl_8063D590->_080[30]) == 1) {
                fn_80154F9C(30, TRUE);
                fn_80154F84(30, 2);
            }
        } else {
            fn_80154F9C(30, TRUE);
            fn_80154F84(30, 2);
        }
    } else if (fn_80154FB8(30)) {
        fn_80154F84(30, 1);
    }
}

// TODO Name: starts an animation of a layout
static void fn_80154F84(u16 layout, u32 animation) {
    fn_80253DB0(lbl_8063D590->_080[layout], animation, 0);
}

// TODO Name: shows or hides a layout
static void fn_80154F9C(u16 layout, u32 visible) {
    fn_80253DF0(lbl_8063D590->_080[layout], 8, visible);
}

// TODO Name: whether a layout is shown
static BOOL fn_80154FB8(u16 layout) {
    u32 visible;
    fn_80253E4C(lbl_8063D590->_080[layout], 8, &visible);
    return visible == TRUE;
}

// TODO Name: clears the choices of the two sides
static void fn_80155000() {
    for (u8 i = 0; i < MAX_PARTY_SIZE; i++) {
        lbl_8063D590->_0dc[0]._0[i] = 0;
        lbl_8063D590->_0dc[1]._0[i] = 0;
        lbl_8063D590->_12c[0][i] = 0;
        lbl_8063D590->_12c[1][i] = 0;
    }
    lbl_8063D590->_0dc[0]._6 = 0;
    lbl_8063D590->_0dc[1]._6 = 0;
}

// TODO Name: marks the Pokemon that cannot be added to a selection, and whether the selection can be confirmed
static void fn_801550D8(u8 selection, u8 side) {
    Unk80151474_0DC *choice;
    u32 faults;
    if (side == 0) {
        choice = &lbl_8063D590->_0dc[0];
        faults = fn_801502A0(&lbl_8063D590->_0d8->_1ffc[0], selection, 0xFF);
    } else {
        choice = &lbl_8063D590->_0dc[1];
        faults = fn_801502A0(&lbl_8063D590->_0d8->_2dd4[0], selection, 0xFF);
    }
    if (choice->_6 == 3) {
        return;
    }
    for (u8 i = 0; i < MAX_PARTY_SIZE; i++) {
        if (choice->_0[i] == 7) {
            choice->_0[i] = 0;
        }
    }
    if (faults & 0x4000000) {
        choice->_0[0] = 7;
    }
    if (faults & 0x8000000) {
        choice->_0[1] = 7;
    }
    if (faults & 0x10000000) {
        choice->_0[2] = 7;
    }
    if (faults & 0x20000000) {
        choice->_0[3] = 7;
    }
    if (faults & 0x40000000) {
        choice->_0[4] = 7;
    }
    if (faults & 0x80000000) {
        choice->_0[5] = 7;
    }
    if (faults & 0x400) {
        if (lbl_8063D590->_0d8->_008a._06 == 0) {
            choice->_6 = 1;
        } else {
            choice->_6 = 2;
        }
    } else {
        choice->_6 = 0;
    }
}

// The flag of each Pokemon of the team in a selection.
/* 0x806414B4 */ static const u8 lbl_806414B4[MAX_PARTY_SIZE] = {2, 4, 8, 16, 32, 64};

// TODO Name: adds a Pokemon to the choice of a side, or removes it. Returns TRUE when the choice changes or, with arg3,
// when the message about a Pokemon that cannot be chosen appears.
static BOOL fn_8015524C(u8 slot, u8 side, BOOL playSound, BOOL arg3) {
    u8 *places;
    u8 *marks;
    BOOL changed = FALSE;
    if (side == 0) {
        marks = lbl_8063D590->_12c[0];
        places = lbl_8063D590->_0dc[0]._0;
    } else {
        marks = lbl_8063D590->_12c[1];
        places = lbl_8063D590->_0dc[1]._0;
    }
    if (arg3 && places[slot] == 7) {
        fn_80155784(places, slot, side);
        if (lbl_8063D590->_0d8->_001b == 2) {
            lbl_8063D590->_0c4 = 0x12;
        } else {
            lbl_8063D590->_0c4 = 0x10;
        }
        return TRUE;
    }
    if (places[slot] != 0 && places[slot] != 7) {
        u8 place = places[slot];
        places[slot] = 0;
        changed = TRUE;
        for (u8 i = 0; i < MAX_PARTY_SIZE; i++) {
            if (places[i] != 0 && places[i] != 7 && places[i] >= place) {
                places[i]--;
            }
        }
        if (playSound) {
            fn_8000B170(0x21F, 0, 1.0f);
        }
    } else if (places[slot] == 0) {
        u8 place = 1;
        for (u8 i = 0; i < MAX_PARTY_SIZE; i++) {
            if (places[i] != 0 && places[i] != 7) {
                place++;
            }
        }
        places[slot] = place;
        changed = TRUE;
        if (playSound) {
            fn_8000B170(0x21F, 0, 1.0f);
        }
    } else {
        fn_80155784(lbl_8063D590->_0dc[0]._0, 0, 0);
        if (lbl_8063D590->_0d8->_001b == 2) {
            lbl_8063D590->_0c4 = 0x12;
        } else {
            lbl_8063D590->_0c4 = 0x10;
        }
    }
    u8 count = 0;
    u8 selection = 0;
    for (u8 i = 0; i < MAX_PARTY_SIZE; i++) {
        if (places[i] != 0 && places[i] != 7) {
            count++;
            selection |= lbl_806414B4[i];
        }
    }
    for (u8 i = 0; i < MAX_PARTY_SIZE; i++) {
        if (i < count) {
            marks[i] = 1;
        } else {
            marks[i] = 0;
        }
    }
    fn_801550D8(selection, side);
    return changed;
}

// TODO Name: copies the chosen Pokemon, in the order of the choice, to the teams of the battle. The argument is not
// used.
static void fn_80155658(BOOL arg0) {
    Unk80058EA0 *teams[2] = {&lbl_8063D590->_0d8->_1ffc[0], &lbl_8063D590->_0d8->_2dd4[0]};
    Unk80058EA0 *battleTeams[2] = {&lbl_8063D590->_0d8->_044c[0], &lbl_8063D590->_0d8->_1224[0]};
    Unk80151474_0DC *choices[2] = {&lbl_8063D590->_0dc[0], &lbl_8063D590->_0dc[1]};
    for (u8 i = 0; i < 2; i++) {
        for (u8 j = 0; j < MAX_PARTY_SIZE; j++) {
            memset(&battleTeams[i]->_1fc[j], 0, sizeof(BoxPokemon));
            battleTeams[i]->_1fc[j]._8a_7 = 0;
            for (u8 k = 0; k < MAX_PARTY_SIZE; k++) {
                if (j + 1 == choices[i]->_0[k]) {
                    memcpy(&battleTeams[i]->_1fc[j], &teams[i]->_1fc[k], sizeof(BoxPokemon));
                    battleTeams[i]->_1fc[j]._8a_7 = 1;
                }
            }
        }
    }
    lbl_8063D590->_0d8->_0019 = MAX_PARTY_SIZE;
}

// TODO Name: what is wrong with a Pokemon of a side when it is added to a choice (see fn_801502A0). fn_801558F0 shows
// it.
u32 fn_80155784(u8 *places, u8 slot, u8 side) {
    Unk80058EA0 *team;
    u16 selection = 0;
    lbl_8063D590->_0d8 = fn_8011C974();
    if (side == 0) {
        team = &lbl_8063D590->_0d8->_1ffc[0];
    } else {
        team = &lbl_8063D590->_0d8->_2dd4[0];
    }
    for (u8 i = 0; i < MAX_PARTY_SIZE; i++) {
        if (places[i] != 0 && places[i] != 7) {
            selection |= lbl_806414B4[i];
        }
    }
    lbl_8063D590->_180 = fn_801502A0(team, selection, slot);
    lbl_8063D590->_184 = team->_1fc[slot].boxMon();
    return lbl_8063D590->_180;
}

// TODO Name: draws the reasons why a Pokemon cannot be chosen. arg0 is the result of fn_80155784.
void fn_801558F0(u32 arg0, BoxPokemon *boxMon) {
    u8 lines = 0;
    u32 faults = fn_8014FEA8(boxMon);
    if (arg0 & 0x2) {
        lines++;
    }
    if (arg0 & 0x4) {
        lines++;
    }
    if (arg0 & 0x8) {
        lines++;
    }
    if (arg0 & 0x10) {
        if (faults & 0x2) {
            lines++;
        }
        if (faults & 0x4) {
            lines++;
        }
    }
    f32 y;
    switch (lines) {
        default: y = 355.0f; break;
        case 1:  y = 355.0f; break;
        case 2:  y = 324.0f; break;
        case 3:  y = 293.0f; break;
        case 4:  y = 262.0f; break;
        case 5:  y = 231.0f; break;
    }
    fn_8015C73C(0x2A71, 32.0f, 607.0f, y, 432.0f);
    y += 31.0f;
    if (arg0 & 0x8) {
        fn_80250134(0x2A80, 60, 16.0f + y, 0, 0, 0xFFFFFFFF);
        y += 31.0f;
    }
    if (arg0 & 0x2) {
        fn_80250134(0x2A7E, 60, 16.0f + y, 0, 0, 0xFFFFFFFF);
        y += 31.0f;
    }
    if (arg0 & 0x4) {
        fn_80250134(0x2A84, 60, 16.0f + y, 0, 0, 0xFFFFFFFF);
        y += 31.0f;
    }
    if (faults & 0x4) {
        fn_80250134(0x2A7F, 60, 16.0f + y, 0, 0, 0xFFFFFFFF);
        y += 31.0f;
    }
    if (faults & 0x2) {
        fn_80250134(0x2A86, 60, 16.0f + y, 0, 0, 0xFFFFFFFF);
        y += 31.0f;
    }
}
