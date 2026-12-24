#include ".unsorted/80131CF0.hpp"

#include ".unsorted/8000ADC0.hpp"
#include ".unsorted/800559D4.hpp"
#include ".unsorted/800598F8.hpp"
#include ".unsorted/8005A588.hpp"
#include ".unsorted/800E4234.hpp"
#include ".unsorted/8011C974.hpp"
#include ".unsorted/80158E50.hpp"
#include ".unsorted/8015D390.hpp"
#include ".unsorted/80162784.hpp"
#include ".unsorted/80249D38.hpp"
#include ".unsorted/80250F18.hpp"
#include ".unsorted/8038F1CC.hpp"
#include "gs/GScache.hpp"
#include "gs/GSfsys.hpp"

#include "common.hpp"

// Factors of the points of fn_8013373C: by level of the series (or by set of the place 1009), by _001a of the rules,
// and by tens of battles.
/* 0x8041CDA8 */ static f32 lbl_8041CDA8[8] = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f};
/* 0x8041CDC8 */ static f32 lbl_8041CDC8[8] = {10.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f};
/* 0x8041CDE8 */ static f32 lbl_8041CDE8[16] = {
    100.0f,
    150.0f,
    200.0f,
    250.0f,
    300.0f,
    500.0f,
    550.0f,
    600.0f,
    650.0f,
    700.0f,
    1000.0f,
};

// size: 0x8
struct Unk8041CE28 {
    /* 0x0 */ u32 _0; // fsys
    /* 0x4 */ u32 _4; // file
};

/* 0x8041CE28 */ static Unk8041CE28 lbl_8041CE28[2] = {
    {0x3F1, 0x1CEA1A00}
};

// The messages of the lines, by kind of line.
/* 0x8041CE38 */ static u16 lbl_8041CE38[13] = {
    0x2E16,
    0x2E17,
    0x2E18,
    0x2E19,
    0x2E1A,
    0x2E1B,
    0x2E1C,
    0x2E1D,
    0x2E1E,
    0x2E1F,
    0x2E21,
    0x2E20,
    0x2E22,
};

/* 0x80482B60 */ Unk80131CF0 lbl_80482B60;
/* 0x8063D568 */ Unk80131CF0 *lbl_8063D568 = &lbl_80482B60;

// TODO Clears the object of the screen; called once by fn_800559D4.
void fn_80131CF0() {
    lbl_8063D568->_70 = 0;
    lbl_8063D568->_60 = -1;
    for (u16 i = 0; i < ARRAY_LENGTH(lbl_8063D568->_00); i++) {
        lbl_8063D568->_00[i] = NULL;
        lbl_8063D568->_40[i] = -1;
        lbl_8063D568->_74[i] = 0;
    }
}

// TODO Opens the screen that lists the records of a team, or an empty list for mode 0.
void fn_80131E48(s32 mode, Unk80058EA0 *team) {
    lbl_8063D568->_64 = fn_8015F6E0();
    lbl_8063D568->_68 = team;
    lbl_8063D568->_6c = mode;
    fn_80132D6C();
    lbl_8063D568->_84 = 0;
    switch (lbl_8063D568->_6c) {
        case 0:
            lbl_8063D568->_70 = 1;
            lbl_8063D568->_74[0] = 1;
            lbl_8063D568->_60 = fn_80253F6C(fn_8013213C, fn_80132700, lbl_8063D568->_60);
            GSfsys::requestLoadFsysEntryEx(lbl_8041CE28[0]._0, lbl_8041CE28[0]._4, fn_80131FD8, 0, 0);
            break;
        case 1:
            lbl_8063D568->_70 = 1;
            lbl_8063D568->_74[0] = 1;
            lbl_8063D568->_60 = fn_80253F6C(fn_8013213C, fn_80132700, lbl_8063D568->_60);
            GSfsys::requestLoadFsysEntryEx(lbl_8041CE28[0]._0, lbl_8041CE28[0]._4, fn_80131FD8, 0, 0);
            if (fn_8011C974()->_000c == 1 && fn_80162A90(0x261) == 2 && fn_8011C974()->_0000_24 && fn_80162A90(0x265)) {
                lbl_8063D568->_84 = 1;
            }
            break;
    }
}

// TODO Tells whether the screen is closed.
BOOL fn_80131FC4() {
    return lbl_8063D568->_70 == 0;
}

// TODO Called when the file of the screen is loaded: creates the three layouts.
void fn_80131FD8(u32, u32, u32 arg2) {
    u16 index = arg2;
    switch (lbl_8063D568->_6c) {
        case 0:
        case 1:
            lbl_8063D568->_00[0] = fn_80055D98(lbl_8041CE28[index]._0, lbl_8041CE28[index]._4);
            lbl_8063D568->_40[0] =
                fn_80253C38(lbl_8063D568->_00[0], NULL, fn_8013271C, fn_80132810, 0xFFFFFFFF, 0, TRUE, 0);
            lbl_8063D568->_00[1] = fn_80055D98(0xE, 0x044E1A00);
            lbl_8063D568->_00[2] = fn_80055D98(0xE, 0x044F1A00);
            lbl_8063D568->_40[1] =
                fn_80253C38(lbl_8063D568->_00[1], NULL, fn_80132B28, fn_80132B94, 0xFFFFFFFF, 0, TRUE, 0);
            lbl_8063D568->_40[2] =
                fn_80253C38(lbl_8063D568->_00[2], NULL, fn_80132C04, fn_80132CCC, 0xFFFFFFFF, 0, TRUE, 0);
            GScache::freeFileCacheEntry(lbl_8041CE28[index]._0, lbl_8041CE28[index]._4);
            lbl_8063D568->_74[index] = 2;
            break;
    }
}

// TODO Updates the screen. States: 1 loading, 2 opening, 3 waiting for a button, 4 scrolling, 5 button pressed to
// close, 6 closing.
void fn_8013213C(f32) {
    switch (lbl_8063D568->_70) {
        // Shows the three layouts and starts at the first line.
        case 1:
            if (lbl_8063D568->_74[0] == 2) {
                fn_80253DF0(lbl_8063D568->_40[0], 8, TRUE);
                fn_80253DF0(lbl_8063D568->_40[1], 8, TRUE);
                fn_80253DF0(lbl_8063D568->_40[2], 8, TRUE);
                fn_80253DB0(lbl_8063D568->_40[0], 2, 0);
                fn_80253DB0(lbl_8063D568->_40[1], 4, 0);
                fn_80253DB0(lbl_8063D568->_40[2], 6, 0);
                lbl_8063D568->_70 = 2;
                lbl_8063D568->_86 = 0;
                lbl_8063D568->_88 = 0;
                lbl_8063D568->_8a = lbl_8063D568->_ae;
            }
            break;
        // Sets up the buttons once the opening animation is over.
        case 2:
            if (fn_80253DD0(lbl_8063D568->_40[0]) == 3) {
                lbl_8063D568->_70 = 3;
                fn_800598F8(0, 0);
                fn_800599C8(7, 0, 0, 0, 8, 0);
                fn_800599C8(8, 7, 0, 0, 0x63, 0);
                fn_800599C8(0x63, 8, 0, 0, 0, 0);
            }
            break;
        // Waits for a button: scrolls up (7) or down (8) by one line, or closes the screen.
        case 3: {
            u32 button = fn_80059A6C(0x2F, 0x63, lbl_8063D568->_84, 1);
            if (button) {
                lbl_8063D568->_90 = button & 0xFFFF;
                if (button & 0x80000000) {
                    s32 result = 0;
                    switch (lbl_8063D568->_90) {
                        case 7:
                            if (lbl_8063D568->_86) {
                                fn_80253DB0(lbl_8063D568->_40[0], 3, 0);
                                fn_80253DB0(lbl_8063D568->_40[1], 2, 0);
                                fn_80253DB0(lbl_8063D568->_40[2], 4, 0);
                                lbl_8063D568->_70 = 4;
                                fn_8000B170(0x223, 0, 1.0f);
                            } else {
                                fn_8000B170(0x222, 0, 1.0f);
                            }
                            break;
                        case 8:
                            if (lbl_8063D568->_86 + 6 < lbl_8063D568->_8a) {
                                fn_80253DB0(lbl_8063D568->_40[0], 4, 0);
                                fn_80253DB0(lbl_8063D568->_40[1], 2, 0);
                                fn_80253DB0(lbl_8063D568->_40[2], 4, 0);
                                lbl_8063D568->_70 = 4;
                                lbl_8063D568->_88 = lbl_8063D568->_86 + 1;
                                lbl_8063D568->_8c = 4;
                                fn_8000B170(0x223, 0, 1.0f);
                            } else {
                                fn_8000B170(0x222, 0, 1.0f);
                            }
                            break;
                        case 0x63:
                        case 0xFFFF:
                            fn_80253DB0(lbl_8063D568->_40[0], 0, 0);
                            fn_80253DB0(lbl_8063D568->_40[1], 1, 0);
                            fn_80253DB0(lbl_8063D568->_40[2], 4, 0);
                            lbl_8063D568->_90 = 0x14;
                            lbl_8063D568->_70 = 5;
                            result = 2;
                            break;
                    }
                    if (result) {
                        fn_8005A4CC(result);
                    }
                } else {
                    switch (button) {
                        case 7:
                            fn_80253DB0(lbl_8063D568->_40[0], 0, 0);
                            fn_80253DB0(lbl_8063D568->_40[1], 2, 0);
                            fn_80253DB0(lbl_8063D568->_40[2], 0, 0);
                            break;
                        case 8:
                            fn_80253DB0(lbl_8063D568->_40[0], 0, 0);
                            fn_80253DB0(lbl_8063D568->_40[1], 2, 0);
                            fn_80253DB0(lbl_8063D568->_40[2], 1, 0);
                            break;
                        case 0x63:
                            fn_80253DB0(lbl_8063D568->_40[0], 0, 0);
                            fn_80253DB0(lbl_8063D568->_40[1], 0, 0);
                            fn_80253DB0(lbl_8063D568->_40[2], 4, 0);
                            break;
                    }
                }
            }
            break;
        }
        // Waits for the end of the scrolling.
        case 4:
            if (fn_80253DD0(lbl_8063D568->_40[0]) == 3) {
                fn_80253DB0(lbl_8063D568->_40[0], 0, 0);
                if (lbl_8063D568->_90 == 7) {
                    fn_80253DB0(lbl_8063D568->_40[2], 0, 0);
                    lbl_8063D568->_88 = lbl_8063D568->_86 - 1;
                    lbl_8063D568->_8c = 0;
                } else {
                    fn_80253DB0(lbl_8063D568->_40[2], 1, 0);
                }
                lbl_8063D568->_70 = 3;
            }
            break;
        // Starts the closing animation.
        case 5:
            if (fn_80253DD0(lbl_8063D568->_40[1]) == 3) {
                fn_80253DB0(lbl_8063D568->_40[0], 1, 0);
                fn_80253DB0(lbl_8063D568->_40[1], 3, 0);
                fn_80253DB0(lbl_8063D568->_40[2], 5, 0);
                lbl_8063D568->_70 = 6;
            }
            break;
        // Frees the layouts and their files.
        case 6:
            if (fn_80253DD0(lbl_8063D568->_40[0]) == 3) {
                for (u16 i = 0; i < 3; i++) {
                    fn_80253CCC(lbl_8063D568->_40[i]);
                    fn_80055E30(lbl_8063D568->_00[i]);
                    lbl_8063D568->_40[i] = -1;
                    lbl_8063D568->_00[i] = NULL;
                }
                lbl_8063D568->_70 = 0;
            }
            break;
    }
}

// TODO Calls fn_8005A44C, which is empty, while the screen waits for a button.
void fn_80132700() {
    switch (lbl_8063D568->_70) {
        case 3: fn_8005A44C(); break;
    }
}

// TODO Title of the list, with the name of the team or of the player, and scrolling of the lines.
void fn_8013271C(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 1:
            if (lbl_8063D568->_6c == 1) {
                fn_8015C308(0x51, lbl_8063D568->_68->_548._00);
            } else {
                fn_8015C308(0x51, lbl_8063D568->_64->_00010._00);
            }
            fn_80253EB4(handle, element, 2, 0x2E0C);
            break;
        case 0x10: fn_80253EB4(handle, element, 1, 0); break;
    }
    if (lbl_8063D568->_86 != lbl_8063D568->_88 && lbl_8063D568->_8c == fn_80253DE0(handle)) {
        lbl_8063D568->_86 = lbl_8063D568->_88;
    }
}

// TODO Lines of the list: the name of a record, then its number.
void fn_80132810(s16 handle, Unk802540F8 *element) {
    s32 id;
    Unk80058FD4 quad;
    u16 line = 0xFFFF;
    s32 x;
    s32 y;
    s16 w;
    s16 h;
    Unk80058EA0 *team = lbl_8063D568->_68;
    u32 message;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 3:  line = lbl_8063D568->_86 - 1; break;
        case 5:  line = lbl_8063D568->_86; break;
        case 7:  line = lbl_8063D568->_86 + 1; break;
        case 9:  line = lbl_8063D568->_86 + 2; break;
        case 11: line = lbl_8063D568->_86 + 3; break;
        case 13: line = lbl_8063D568->_86 + 4; break;
        case 15: line = lbl_8063D568->_86 + 5; break;
    }
    if (line != 0xFFFF && lbl_8063D568->_94[line] != 0xFFFF) {
        fn_80253EDC(handle, element, 6, &quad);
        w = quad._00[1] - quad._00[0];
        h = quad._10[2] - quad._10[0];
        x = quad._00[0];
        y = quad._10[0];
        u32 color = element->_0c._5 | 0xFFFFFF00;
        fn_80250134(lbl_8041CE38[lbl_8063D568->_94[line]], x, y, w, h, color);
        switch (lbl_8063D568->_94[line]) {
            case 0:
                fn_8015C308(0x17, reinterpret_cast<const void *>(team->_6c4[0]));
                message = 0x2E2C;
                break;
            case 1:
                fn_8015C308(0x17, reinterpret_cast<const void *>(team->_6c4[1]));
                message = 0x2E2D;
                break;
            case 2:
                fn_8015C308(0x17, reinterpret_cast<const void *>(team->_6c4[2]));
                message = 0x2E2E;
                break;
            case 3:
                fn_8015C308(0x17, reinterpret_cast<const void *>(team->_6d0[0]));
                message = 0x2E30;
                break;
            case 4:
                fn_8015C308(0x17, reinterpret_cast<const void *>(team->_6d0[1]));
                message = 0x2E2F;
                break;
            case 5:
                fn_8015C308(0x17, reinterpret_cast<const void *>(team->_6d0[2]));
                message = 0x2E31;
                break;
            case 6:
                fn_8015C308(0x17, reinterpret_cast<const void *>(team->_6d0[3]));
                message = 0x2E32;
                break;
            case 7:
                fn_8015C308(0x17, reinterpret_cast<const void *>(team->_6d0[4]));
                message = 0x2E33;
                break;
            case 8:
                fn_8015C308(0x17, reinterpret_cast<const void *>(team->_6d0[5]));
                message = 0x2E34;
                break;
            case 9:
                fn_8015C308(0x17, reinterpret_cast<const void *>(team->_6d0[6]));
                message = 0x2E35;
                break;
            case 11:
                fn_8015C308(0x17, reinterpret_cast<const void *>(team->_6d0[7]));
                message = 0x2E36;
                break;
            case 10:
                fn_8015C308(0x17, reinterpret_cast<const void *>(team->_6d8));
                message = 0x2E37;
                break;
            case 12:
                fn_8015C308(0x17, reinterpret_cast<const void *>(team->_6d9));
                message = 0x2E38;
                break;
        }
        fn_80250134(message, x + (w - (u16)fn_80250398(message, 1, 0)), y, w, h, color);
    }
}

// TODO Texture of the close button, for the control type.
void fn_80132B28(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 1: fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(0x1A))); break;
    }
}

// TODO Area of the close button.
void fn_80132B94(s16 handle, Unk802540F8 *element) {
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

// TODO Darkens the arrows at the first and last lines of the list.
void fn_80132C04(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 2:
            if (!lbl_8063D568->_86) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
        case 3:
            if (lbl_8063D568->_86 + 6 >= lbl_8063D568->_8a) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
    }
}

// TODO Areas of the two arrows.
void fn_80132CCC(s16 handle, Unk802540F8 *element) {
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

// TODO Chooses the lines of the list: the number of Colosseum battles, then the other records that are not zero.
void fn_80132D6C() {
    switch (lbl_8063D568->_6c) {
        case 0:
            for (u16 i = 0; i < ARRAY_LENGTH(lbl_8063D568->_94); i++) {
                lbl_8063D568->_94[i] = 0xFFFF;
            }
            lbl_8063D568->_ae = 0;
            break;
        case 1: {
            Unk80058EA0 *team = lbl_8063D568->_68;
            for (u16 i = 0; i < ARRAY_LENGTH(lbl_8063D568->_94); i++) {
                lbl_8063D568->_94[i] = 0xFFFF;
            }
            lbl_8063D568->_ae = 0;
            for (u16 i = 0; i < ARRAY_LENGTH(lbl_8063D568->_94); i++) {
                switch (i) {
                    case 0:
                        lbl_8063D568->_94[lbl_8063D568->_ae] = i;
                        lbl_8063D568->_ae++;
                        break;
                    case 1:
                        if (team->_6c4[1]) {
                            lbl_8063D568->_94[lbl_8063D568->_ae] = i;
                            lbl_8063D568->_ae++;
                        }
                        break;
                    case 2:
                        if (team->_6c4[2]) {
                            lbl_8063D568->_94[lbl_8063D568->_ae] = i;
                            lbl_8063D568->_ae++;
                        }
                        break;
                    case 3:
                        if (team->_6d0[0]) {
                            lbl_8063D568->_94[lbl_8063D568->_ae] = i;
                            lbl_8063D568->_ae++;
                        }
                        break;
                    case 4:
                        if (team->_6d0[1]) {
                            lbl_8063D568->_94[lbl_8063D568->_ae] = i;
                            lbl_8063D568->_ae++;
                        }
                        break;
                    case 5:
                        if (team->_6d0[2]) {
                            lbl_8063D568->_94[lbl_8063D568->_ae] = i;
                            lbl_8063D568->_ae++;
                        }
                        break;
                    case 6:
                        if (team->_6d0[3]) {
                            lbl_8063D568->_94[lbl_8063D568->_ae] = i;
                            lbl_8063D568->_ae++;
                        }
                        break;
                    case 7:
                        if (team->_6d0[4]) {
                            lbl_8063D568->_94[lbl_8063D568->_ae] = i;
                            lbl_8063D568->_ae++;
                        }
                        break;
                    case 8:
                        if (team->_6d0[5]) {
                            lbl_8063D568->_94[lbl_8063D568->_ae] = i;
                            lbl_8063D568->_ae++;
                        }
                        break;
                    case 9:
                        if (team->_6d0[6]) {
                            lbl_8063D568->_94[lbl_8063D568->_ae] = i;
                            lbl_8063D568->_ae++;
                        }
                        break;
                    case 11:
                        if (team->_6d0[7]) {
                            lbl_8063D568->_94[lbl_8063D568->_ae] = i;
                            lbl_8063D568->_ae++;
                        }
                        break;
                    case 10:
                        if (team->_6d8) {
                            lbl_8063D568->_94[lbl_8063D568->_ae] = i;
                            lbl_8063D568->_ae++;
                        }
                        break;
                    case 12:
                        if (team->_6d9) {
                            lbl_8063D568->_94[lbl_8063D568->_ae] = i;
                            lbl_8063D568->_ae++;
                        }
                        break;
                }
            }
            break;
        }
    }
}

// TODO Fills arg0, first cleared to 0xFFFF over length entries, with the rows of the table lbl_8063CE34._70 that belong
// to a group. Returns their number, and in the second byte the number of those whose variable is 1, or 2 for the kind
// 0x83.
u32 fn_8013314C(u16 *arg0, u8 group, u8 length) {
    u16 count = lbl_8063CE34._70.fn_80398F64();
    u8 found = 0;
    u8 reached = 0;
    for (u16 i = 0; i < length; i++) {
        arg0[i] = 0xFFFF;
    }
    for (u16 i = 0; i < count; i++) {
        if (group == lbl_8063CE34._70.fn_80398FB4(i)) {
            arg0[found] = i;
            found++;
            switch (lbl_8063CE34._70.fn_80398FE8(i)) {
                case 0x81:
                case 0x82:
                    if (fn_80162A90(lbl_8063CE34._70.fn_80398F80(i)) == 1) {
                        reached++;
                    }
                    break;
                case 0x83:
                    if (fn_80162A90(lbl_8063CE34._70.fn_80398F80(i)) == 2) {
                        reached++;
                    }
                    break;
            }
        }
    }
    return (reached << 8) | found;
}

// TODO Sets the variable 0x199, to 0 when _000c of the rules is not 0.
void fn_801332E8(u32 arg0) {
    if (fn_8011C974()->_000c == 0) {
        fn_80162940(0x199, arg0, TRUE);
    } else {
        fn_80162940(0x199, 0, TRUE);
    }
}

// TODO Counts a battle in _0016 of the rules. When _000c is 0, also sets _0000_26_25 to 1 at the last battle but one of
// the place _0010, and _0000_26_25 to 2 and _0000_27 to 1 at the last one. In the place 1006, the last battle but one
// is not marked. In the place 1007 with _0014 at 11, only _0000_27 is set, at the 100th battle. In the place 1004,
// _0004_20 skips the count once.
void fn_80133344() {
    Unk8011C974 *rules = fn_8011C974();
    BOOL isUnset = fn_80162A90(0x39) == 0;
    rules->_0000_26_25 = 0;
    if (rules->_000c == 0) {
        switch (rules->_0010) {
            case 1000:
                rules->_0016++;
                if (rules->_0016 == 7) {
                    rules->_0000_27 = 1;
                    rules->_0000_26_25 = 2;
                }
                if (rules->_0016 == 6) {
                    rules->_0000_26_25 = 1;
                }
                break;
            case 1001:
                rules->_0016++;
                if (rules->_0016 == 7) {
                    rules->_0000_27 = 1;
                    rules->_0000_26_25 = 2;
                }
                if (rules->_0016 == 6) {
                    rules->_0000_26_25 = 1;
                }
                break;
            case 1002:
                rules->_0016++;
                if (rules->_0016 == 7) {
                    rules->_0000_27 = 1;
                    rules->_0000_26_25 = 2;
                }
                if (rules->_0016 == 6) {
                    rules->_0000_26_25 = 1;
                }
                break;
            case 1003:
                rules->_0016++;
                if (rules->_0016 == 7) {
                    rules->_0000_27 = 1;
                    rules->_0000_26_25 = 2;
                }
                if (rules->_0016 == 6) {
                    rules->_0000_26_25 = 1;
                }
                break;
            case 1004:
                if (!rules->_0004_20) {
                    rules->_0016++;
                } else {
                    rules->_0004_20 = 0;
                }
                if (rules->_0016 == 5) {
                    rules->_0000_27 = 1;
                    rules->_0000_26_25 = 2;
                }
                if (rules->_0016 == 4) {
                    rules->_0000_26_25 = 1;
                }
                break;
            case 1005:
                rules->_0016++;
                if (rules->_0016 == 7) {
                    rules->_0000_27 = 1;
                    rules->_0000_26_25 = 2;
                }
                if (rules->_0016 == 6) {
                    rules->_0000_26_25 = 1;
                }
                break;
            case 1006:
                rules->_0016++;
                if (rules->_0016 == 6) {
                    rules->_0000_27 = 1;
                    rules->_0000_26_25 = 2;
                }
                break;
            case 1007:
                if (rules->_0014 != 11) {
                    rules->_0016++;
                    if (rules->_0016 == 7) {
                        rules->_0000_27 = 1;
                        rules->_0000_26_25 = 2;
                    }
                    if (rules->_0016 == 6) {
                        rules->_0000_26_25 = 1;
                    }
                } else {
                    rules->_0016++;
                    if (rules->_0016 == 100) {
                        rules->_0000_27 = 1;
                    }
                }
                break;
            case 1008:
                rules->_0016++;
                if (rules->_0016 == 4) {
                    rules->_0000_27 = 1;
                    rules->_0000_26_25 = 2;
                }
                if (rules->_0016 == 3) {
                    rules->_0000_26_25 = 1;
                }
                break;
            case 1009:
                rules->_0016++;
                if (!isUnset) {
                    if (rules->_0016 == 3) {
                        rules->_0000_26_25 = 1;
                    }
                    if (rules->_0016 == 4) {
                        rules->_0000_27 = 1;
                        rules->_0000_26_25 = 2;
                    }
                } else {
                    if (rules->_0016 == 7) {
                        rules->_0000_27 = 1;
                        rules->_0000_26_25 = 2;
                    }
                    if (rules->_0016 == 6) {
                        rules->_0000_26_25 = 1;
                    }
                }
                break;
        }
    } else {
        rules->_0016++;
    }
}

// TODO Points given at the end of the series of a place, from its level, _009a and _001a. In the place 1007 with _0014
// at 11, the number of battles replaces the level and _001a.
u32 fn_8013373C() {
    Unk8011C974 *rules = fn_8011C974();
    BOOL isUnset = fn_80162A90(0x39) == 0;
    f32 base = 1.0f;
    f32 rate = 1.0f;
    f32 factor = lbl_8041CDC8[rules->_001a];
    f32 bonus;
    if (rules->_009a == 2) {
        bonus = 15.0f;
    } else {
        bonus = 10.0f;
    }
    switch (rules->_0010) {
        case 1000:
            if (rules->_0014 == 0) {
                base = 200.0f;
                rate = lbl_8041CDA8[fn_80162A90(0x3D)];
            } else {
                base = 300.0f;
                rate = lbl_8041CDA8[fn_80162A90(0x3E)];
            }
            break;
        case 1001:
            base = 250.0f;
            if (rules->_009a == 1) {
                rate = lbl_8041CDA8[fn_80162A90(0x3F)];
            } else {
                rate = lbl_8041CDA8[fn_80162A90(0x40)];
            }
            break;
        case 1002:
            base = 250.0f;
            if (rules->_009a == 1) {
                rate = lbl_8041CDA8[fn_80162A90(0x41)];
            } else {
                rate = lbl_8041CDA8[fn_80162A90(0x42)];
            }
            break;
        case 1003:
            base = 250.0f;
            if (rules->_009a == 1) {
                rate = lbl_8041CDA8[fn_80162A90(0x43)];
            } else {
                rate = lbl_8041CDA8[fn_80162A90(0x44)];
            }
            break;
        case 1004:
            base = 250.0f;
            if (rules->_009a == 1) {
                rate = lbl_8041CDA8[fn_80162A90(0x45)];
            } else {
                rate = lbl_8041CDA8[fn_80162A90(0x46)];
            }
            break;
        case 1005:
            if (rules->_0014 == 6) {
                base = 200.0f;
                if (rules->_009a == 1) {
                    rate = lbl_8041CDA8[fn_80162A90(0x47)];
                } else {
                    rate = lbl_8041CDA8[fn_80162A90(0x48)];
                }
            } else {
                base = 300.0f;
                rate = lbl_8041CDA8[fn_80162A90(0x49)];
            }
            break;
        case 1006:
            base = 250.0f;
            if (rules->_009a == 1) {
                rate = lbl_8041CDA8[fn_80162A90(0x4A)];
            } else {
                rate = lbl_8041CDA8[fn_80162A90(0x4B)];
            }
            break;
        case 1007:
            if (rules->_0014 == 10) {
                base = 200.0f;
                if (rules->_009a == 1) {
                    rate = lbl_8041CDA8[fn_80162A90(0x4C)];
                } else {
                    rate = lbl_8041CDA8[fn_80162A90(0x4D)];
                }
            } else {
                base = rules->_0016;
                u8 index = 0;
                if (rules->_0016 >= 10) {
                    index++;
                }
                if (rules->_0016 >= 20) {
                    index++;
                }
                if (rules->_0016 >= 30) {
                    index++;
                }
                if (rules->_0016 >= 40) {
                    index++;
                }
                if (rules->_0016 >= 50) {
                    index++;
                }
                if (rules->_0016 >= 60) {
                    index++;
                }
                if (rules->_0016 >= 70) {
                    index++;
                }
                if (rules->_0016 >= 80) {
                    index++;
                }
                if (rules->_0016 >= 90) {
                    index++;
                }
                if (rules->_0016 == 100) {
                    index++;
                }
                factor = lbl_8041CDE8[index];
            }
            break;
        case 1008:
            base = 250.0f;
            if (rules->_009a == 1) {
                rate = lbl_8041CDA8[fn_80162A90(0x4E)];
            } else {
                rate = lbl_8041CDA8[fn_80162A90(0x4F)];
            }
            break;
        case 1009:
            if (rules->_0014 == 12) {
                base = 300.0f;
                rate = lbl_8041CDA8[fn_80162A90(0x50)];
            } else {
                base = 800.0f;
                rate = lbl_8041CDA8[fn_80162A90(0x24A)];
            }
            break;
    }
    return bonus * (factor * (base * rate)) / 100.0f;
}

// TODO Records the end of the series of a place and returns the points of fn_8013373C. Raises the variables of the
// place, then sets to 1 those of the rewards that are due and of the places that open.
u32 fn_80133B84() {
    Unk8011C974 *rules = fn_8011C974();
    u32 points = 0;
    if (rules->_000c == 0) {
        u32 level = 0;
        bool isUnset = fn_80162A90(0x39) == 0;
        points = fn_8013373C();
        // Variables that count the series of the place, up to 99 for the totals and to 7 or 3 for the level. 0x249 is
        // the number of sets of the place 1009 that are cleared.
        switch (rules->_0010) {
            case 1000:
                if (fn_80162A90(0xE) != 99) {
                    fn_80162940(0xE, fn_80162A90(0xE) + 1, TRUE);
                }
                if (rules->_0014 == 0) {
                    level = fn_80162A90(0x3D);
                    if (level != 7) {
                        fn_80162940(0x3D, level + 1, TRUE);
                    }
                    if (fn_80162A90(0x19) != 99) {
                        fn_80162940(0x19, fn_80162A90(0x19) + 1, TRUE);
                    }
                } else {
                    level = fn_80162A90(0x3E);
                    if (level != 7) {
                        fn_80162940(0x3E, level + 1, TRUE);
                    }
                    if (fn_80162A90(0x251) != 99) {
                        fn_80162940(0x251, fn_80162A90(0x251) + 1, TRUE);
                    }
                }
                if (rules->_009a == 1) {
                    fn_800E5F00(0x11);
                }
                if (rules->_009a == 2) {
                    fn_800E5F00(0x12);
                }
                break;
            case 1001:
                if (fn_80162A90(0xF) != 99) {
                    fn_80162940(0xF, fn_80162A90(0xF) + 1, TRUE);
                }
                if (rules->_009a == 1) {
                    level = fn_80162A90(0x3F);
                    if (level != 7) {
                        fn_80162940(0x3F, level + 1, TRUE);
                    }
                    if (fn_80162A90(0x1A) != 99) {
                        fn_80162940(0x1A, fn_80162A90(0x1A) + 1, TRUE);
                    }
                } else {
                    level = fn_80162A90(0x40);
                    if (level != 7) {
                        fn_80162940(0x40, level + 1, TRUE);
                    }
                    if (fn_80162A90(0x252) != 99) {
                        fn_80162940(0x252, fn_80162A90(0x252) + 1, TRUE);
                    }
                }
                if (rules->_009a == 1) {
                    fn_800E5F00(0x21);
                }
                if (rules->_009a == 2) {
                    fn_800E5F00(0x22);
                }
                break;
            case 1002:
                if (fn_80162A90(0x10) != 99) {
                    fn_80162940(0x10, fn_80162A90(0x10) + 1, TRUE);
                }
                if (rules->_009a == 1) {
                    level = fn_80162A90(0x41);
                    if (level != 7) {
                        fn_80162940(0x41, level + 1, TRUE);
                    }
                    if (fn_80162A90(0x1B) != 99) {
                        fn_80162940(0x1B, fn_80162A90(0x1B) + 1, TRUE);
                    }
                } else {
                    level = fn_80162A90(0x42);
                    if (level != 7) {
                        fn_80162940(0x42, level + 1, TRUE);
                    }
                    if (fn_80162A90(0x253) != 99) {
                        fn_80162940(0x253, fn_80162A90(0x253) + 1, TRUE);
                    }
                }
                if (rules->_009a == 1) {
                    fn_800E5F00(0x31);
                }
                if (rules->_009a == 2) {
                    fn_800E5F00(0x32);
                }
                break;
            case 1003:
                if (fn_80162A90(0x11) != 99) {
                    fn_80162940(0x11, fn_80162A90(0x11) + 1, TRUE);
                }
                if (rules->_009a == 1) {
                    level = fn_80162A90(0x43);
                    if (level != 7) {
                        fn_80162940(0x43, level + 1, TRUE);
                    }
                    if (fn_80162A90(0x1C) != 99) {
                        fn_80162940(0x1C, fn_80162A90(0x1C) + 1, TRUE);
                    }
                } else {
                    level = fn_80162A90(0x44);
                    if (level != 7) {
                        fn_80162940(0x44, level + 1, TRUE);
                    }
                    if (fn_80162A90(0x254) != 99) {
                        fn_80162940(0x254, fn_80162A90(0x254) + 1, TRUE);
                    }
                }
                if (rules->_009a == 1) {
                    fn_800E5F00(0x41);
                }
                if (rules->_009a == 2) {
                    fn_800E5F00(0x42);
                }
                break;
            case 1004:
                if (fn_80162A90(0x12) != 99) {
                    fn_80162940(0x12, fn_80162A90(0x12) + 1, TRUE);
                }
                if (rules->_009a == 1) {
                    level = fn_80162A90(0x45);
                    if (level != 7) {
                        fn_80162940(0x45, level + 1, TRUE);
                    }
                    if (fn_80162A90(0x1D) != 99) {
                        fn_80162940(0x1D, fn_80162A90(0x1D) + 1, TRUE);
                    }
                } else {
                    level = fn_80162A90(0x46);
                    if (level != 7) {
                        fn_80162940(0x46, level + 1, TRUE);
                    }
                    if (fn_80162A90(0x255) != 99) {
                        fn_80162940(0x255, fn_80162A90(0x255) + 1, TRUE);
                    }
                }
                if (rules->_009a == 1) {
                    fn_800E5F00(0x51);
                }
                if (rules->_009a == 2) {
                    fn_800E5F00(0x52);
                }
                break;
            case 1005:
                if (fn_80162A90(0x13) != 99) {
                    fn_80162940(0x13, fn_80162A90(0x13) + 1, TRUE);
                }
                if (rules->_0014 == 6) {
                    if (rules->_009a == 1) {
                        level = fn_80162A90(0x47);
                        if (level != 7) {
                            fn_80162940(0x47, level + 1, TRUE);
                        }
                        if (fn_80162A90(0x1E) != 99) {
                            fn_80162940(0x1E, fn_80162A90(0x1E) + 1, TRUE);
                        }
                    } else {
                        level = fn_80162A90(0x48);
                        if (level != 7) {
                            fn_80162940(0x48, level + 1, TRUE);
                        }
                        if (fn_80162A90(0x256) != 99) {
                            fn_80162940(0x256, fn_80162A90(0x256) + 1, TRUE);
                        }
                    }
                } else {
                    level = fn_80162A90(0x49);
                    if (level != 3) {
                        fn_80162940(0x49, level + 1, TRUE);
                    }
                    if (fn_80162A90(0x257) != 99) {
                        fn_80162940(0x257, fn_80162A90(0x257) + 1, TRUE);
                    }
                }
                if (rules->_009a == 1) {
                    fn_800E5F00(0x61);
                }
                if (rules->_009a == 2) {
                    fn_800E5F00(0x62);
                }
                break;
            case 1006:
                if (fn_80162A90(0x14) != 99) {
                    fn_80162940(0x14, fn_80162A90(0x14) + 1, TRUE);
                }
                if (rules->_009a == 1) {
                    level = fn_80162A90(0x4A);
                    if (level != 7) {
                        fn_80162940(0x4A, level + 1, TRUE);
                    }
                    if (fn_80162A90(0x1F) != 99) {
                        fn_80162940(0x1F, fn_80162A90(0x1F) + 1, TRUE);
                    }
                } else {
                    level = fn_80162A90(0x4B);
                    if (level != 7) {
                        fn_80162940(0x4B, level + 1, TRUE);
                    }
                    if (fn_80162A90(0x258) != 99) {
                        fn_80162940(0x258, fn_80162A90(0x258) + 1, TRUE);
                    }
                }
                if (rules->_009a == 1) {
                    fn_800E5F00(0x71);
                }
                if (rules->_009a == 2) {
                    fn_800E5F00(0x72);
                }
                break;
            case 1007:
                if (fn_80162A90(0x15) != 99) {
                    fn_80162940(0x15, fn_80162A90(0x15) + 1, TRUE);
                }
                if (rules->_0014 == 10) {
                    if (rules->_009a == 1) {
                        level = fn_80162A90(0x4C);
                        if (level != 7) {
                            fn_80162940(0x4C, level + 1, TRUE);
                        }
                        if (fn_80162A90(0x20) != 99) {
                            fn_80162940(0x20, fn_80162A90(0x20) + 1, TRUE);
                        }
                    } else {
                        level = fn_80162A90(0x4D);
                        if (level != 7) {
                            fn_80162940(0x4D, level + 1, TRUE);
                        }
                        if (fn_80162A90(0x259) != 99) {
                            fn_80162940(0x259, fn_80162A90(0x259) + 1, TRUE);
                        }
                    }
                } else {
                    if (fn_80162A90(0x25A) != 99) {
                        fn_80162940(0x25A, fn_80162A90(0x25A) + 1, TRUE);
                    }
                }
                if (rules->_009a == 1) {
                    fn_800E5F00(0x81);
                }
                if (rules->_009a == 2) {
                    fn_800E5F00(0x82);
                }
                break;
            case 1008:
                if (fn_80162A90(0x16) != 99) {
                    fn_80162940(0x16, fn_80162A90(0x16) + 1, TRUE);
                }
                if (rules->_009a == 1) {
                    level = fn_80162A90(0x4E);
                    if (level != 7) {
                        fn_80162940(0x4E, level + 1, TRUE);
                    }
                    if (fn_80162A90(0x21) != 99) {
                        fn_80162940(0x21, fn_80162A90(0x21) + 1, TRUE);
                    }
                } else {
                    level = fn_80162A90(0x4F);
                    if (level != 7) {
                        fn_80162940(0x4F, level + 1, TRUE);
                    }
                    if (fn_80162A90(0x25B) != 99) {
                        fn_80162940(0x25B, fn_80162A90(0x25B) + 1, TRUE);
                    }
                }
                if (rules->_009a == 1) {
                    fn_800E5F00(0x91);
                }
                if (rules->_009a == 2) {
                    fn_800E5F00(0x92);
                }
                break;
            case 1009:
                if (fn_80162A90(0x17) != 99) {
                    fn_80162940(0x17, fn_80162A90(0x17) + 1, TRUE);
                }
                if (isUnset) {
                    level = fn_80162A90(0x50);
                    if (level != 7) {
                        fn_80162940(0x50, level + 1, TRUE);
                    }
                    if (fn_80162A90(0x22) != 99) {
                        fn_80162940(0x22, fn_80162A90(0x22) + 1, TRUE);
                    }
                } else {
                    if (fn_80162A90(0x24A) >= fn_80162A90(0x249)) {
                        fn_80162940(0x249, fn_80162A90(0x24A) + 1, TRUE);
                    }
                    if (fn_80162A90(0x25C) != 99) {
                        fn_80162940(0x25C, fn_80162A90(0x25C) + 1, TRUE);
                    }
                }
                if (rules->_009a == 1) {
                    fn_800E5F00(0xA1);
                }
                if (rules->_009a == 2) {
                    fn_800E5F00(0xA2);
                }
                break;
        }
        // Rewards of the first series of each place.
        if (fn_80162A90(0xE)) {
            if (!fn_80162A90(0x1BD)) {
                fn_80162940(0x1BD, 1, TRUE);
                fn_80162940(0x1BE, 1, TRUE);
            }
        }
        if (fn_80162A90(0xF)) {
            if (!fn_80162A90(0x1BF)) {
                fn_80162940(0x1BF, 1, TRUE);
                fn_80162940(0x1C0, 1, TRUE);
            }
            if (!fn_80162A90(0x20E)) {
                fn_80162940(0x20E, 1, TRUE);
            }
        }
        if (fn_80162A90(0x10)) {
            if (!fn_80162A90(0x1C1)) {
                fn_80162940(0x1C1, 1, TRUE);
                fn_80162940(0x1C2, 1, TRUE);
            }
            if (!fn_80162A90(0x20F)) {
                fn_80162940(0x20F, 1, TRUE);
            }
        }
        if (fn_80162A90(0x11)) {
            if (!fn_80162A90(0x1C3)) {
                fn_80162940(0x1C3, 1, TRUE);
                fn_80162940(0x1C4, 1, TRUE);
            }
            if (!fn_80162A90(0x210)) {
                fn_80162940(0x210, 1, TRUE);
            }
        }
        if (fn_80162A90(0x12)) {
            if (!fn_80162A90(0x1C5)) {
                fn_80162940(0x1C5, 1, TRUE);
                fn_80162940(0x1C6, 1, TRUE);
            }
            if (!fn_80162A90(0x211)) {
                fn_80162940(0x211, 1, TRUE);
            }
        }
        if (fn_80162A90(0x13)) {
            if (!fn_80162A90(0x1C7)) {
                fn_80162940(0x1C7, 1, TRUE);
                fn_80162940(0x1C8, 1, TRUE);
            }
            if (!fn_80162A90(0x212)) {
                fn_80162940(0x212, 1, TRUE);
            }
            if (!fn_80162A90(0x22B)) {
                fn_80162940(0x22B, 1, TRUE);
            }
        }
        if (fn_80162A90(0x14)) {
            if (!fn_80162A90(0x1C9)) {
                fn_80162940(0x1C9, 1, TRUE);
                fn_80162940(0x1CA, 1, TRUE);
            }
            if (!fn_80162A90(0x213)) {
                fn_80162940(0x213, 1, TRUE);
            }
        }
        if (fn_80162A90(0x16)) {
            if (!fn_80162A90(0x1CB)) {
                fn_80162940(0x1CB, 1, TRUE);
                fn_80162940(0x1CC, 1, TRUE);
            }
            if (!fn_80162A90(0x214)) {
                fn_80162940(0x214, 1, TRUE);
            }
        }
        if (fn_80162A90(0x15)) {
            if (!fn_80162A90(0x1CD)) {
                fn_80162940(0x1CD, 1, TRUE);
                fn_80162940(0x1CE, 1, TRUE);
            }
            if (!fn_80162A90(0x215)) {
                fn_80162940(0x215, 1, TRUE);
            }
            if (!fn_80162A90(0x22C)) {
                fn_80162940(0x22C, 1, TRUE);
            }
        }
        if (fn_80162A90(0x17)) {
            if (!fn_80162A90(0x1CF)) {
                fn_80162940(0x1CF, 1, TRUE);
                fn_80162940(0x1D0, 1, TRUE);
            }
            if (!fn_80162A90(0x216)) {
                fn_80162940(0x216, 1, TRUE);
            }
            if (!fn_80162A90(0x22D)) {
                fn_80162940(0x22D, 1, TRUE);
            }
        }
        if (fn_80162A90(0x25C)) {
            if (!fn_80162A90(0x22E)) {
                fn_80162940(0x22E, 1, TRUE);
            }
        }
        // Rewards of the first series with _009a at 2, then of the other series of the places 1005, 1000 and 1009.
        if (fn_80162A90(0x40)) {
            if (!fn_80162A90(0x1D1)) {
                fn_80162940(0x1D1, 1, TRUE);
                fn_80162940(0x1D2, 1, TRUE);
                fn_800E95E8();
            }
            if (!fn_80162A90(0x21B)) {
                fn_80162940(0x21B, 1, TRUE);
            }
        }
        if (fn_80162A90(0x42)) {
            if (!fn_80162A90(0x1D3)) {
                fn_80162940(0x1D3, 1, TRUE);
                fn_80162940(0x1D4, 1, TRUE);
                fn_800E95E8();
            }
            if (!fn_80162A90(0x21C)) {
                fn_80162940(0x21C, 1, TRUE);
            }
        }
        if (fn_80162A90(0x44)) {
            if (!fn_80162A90(0x1D5)) {
                fn_80162940(0x1D5, 1, TRUE);
                fn_80162940(0x1D6, 1, TRUE);
                fn_800E95E8();
            }
            if (!fn_80162A90(0x21D)) {
                fn_80162940(0x21D, 1, TRUE);
            }
        }
        if (fn_80162A90(0x46)) {
            if (!fn_80162A90(0x1D7)) {
                fn_80162940(0x1D7, 1, TRUE);
                fn_80162940(0x1D8, 1, TRUE);
                fn_800E95E8();
            }
            if (!fn_80162A90(0x21E)) {
                fn_80162940(0x21E, 1, TRUE);
            }
        }
        if (fn_80162A90(0x4B)) {
            if (!fn_80162A90(0x1D9)) {
                fn_80162940(0x1D9, 1, TRUE);
                fn_80162940(0x1DA, 1, TRUE);
                fn_800E95E8();
            }
            if (!fn_80162A90(0x21F)) {
                fn_80162940(0x21F, 1, TRUE);
            }
        }
        if (fn_80162A90(0x4F)) {
            if (!fn_80162A90(0x1DB)) {
                fn_80162940(0x1DB, 1, TRUE);
                fn_80162940(0x1DC, 1, TRUE);
                fn_800E95E8();
            }
            if (!fn_80162A90(0x220)) {
                fn_80162940(0x220, 1, TRUE);
            }
        }
        if (fn_80162A90(0x49)) {
            if (!fn_80162A90(0x218)) {
                fn_80162940(0x218, 1, TRUE);
            }
        }
        if (!isUnset) {
            if (rules->_0010 == 1000 && !fn_80162A90(0x217)) {
                fn_80162940(0x217, 1, TRUE);
            }
            if (rules->_0010 == 1009 && !fn_80162A90(0x21A)) {
                fn_80162940(0x21A, 1, TRUE);
            }
        }
        // Rewards of several series or places together.
        if (fn_80162A90(0x249) == 8 && !fn_80162A90(0x1F9)) {
            fn_80162940(0x1F9, 1, TRUE);
            fn_80162940(0x1FA, 1, TRUE);
        }
        if (fn_80162A90(0xF) && fn_80162A90(0x10)) {
            if (!fn_80162A90(0x1FF)) {
                fn_80162940(0x1FF, 1, TRUE);
                fn_80162940(0x200, 1, TRUE);
                fn_80162940(0x194, 1, TRUE);
            }
            if (!fn_80162A90(0x201)) {
                fn_80162940(0x201, 1, TRUE);
                fn_80162940(0x202, 1, TRUE);
                fn_80162940(0x195, 1, TRUE);
            }
        }
        if (fn_80162A90(0x11) && fn_80162A90(0x12) && fn_80162A90(0x13) && fn_800E5224(0xD, -1) >= 2) {
            if (!fn_80162A90(0x203)) {
                fn_80162940(0x203, 1, TRUE);
                fn_80162940(0x204, 1, TRUE);
                fn_80162940(0x196, 1, TRUE);
            }
            if (!fn_80162A90(0x205)) {
                fn_80162940(0x205, 1, TRUE);
                fn_80162940(0x206, 1, TRUE);
                fn_80162940(0x197, 1, TRUE);
            }
        }
        // Rewards at 10, 50 and 100 battles of a series with _0014 at 11.
        if (rules->_0014 == 11) {
            if (rules->_0016 >= 10 && !fn_80162A90(0x219)) {
                fn_80162940(0x219, 1, TRUE);
            }
            if (rules->_0016 >= 50) {
                if (!fn_80162A90(0x1F5)) {
                    fn_80162940(0x1F5, 1, TRUE);
                    fn_80162940(0x1F6, 1, TRUE);
                }
                if (!fn_80162A90(0x230)) {
                    fn_80162940(0x230, 1, TRUE);
                }
            }
            if (rules->_0016 >= 100) {
                if (!fn_80162A90(0x1F7)) {
                    fn_80162940(0x1F7, 1, TRUE);
                    fn_80162940(0x1F8, 1, TRUE);
                }
                if (!fn_80162A90(0x231)) {
                    fn_80162940(0x231, 1, TRUE);
                }
            }
        }
        // Places that open after others.
        if (!fn_80162A90(0x24B) && fn_80162A90(0xF)) {
            fn_80162940(0x24B, 1, TRUE);
            fn_80162940(0x2F, 1, TRUE);
        }
        if (!fn_80162A90(0x24C) && fn_80162A90(0x10)) {
            fn_80162940(0x24C, 1, TRUE);
            fn_80162940(0x30, 1, TRUE);
            fn_80162940(0x31, 1, TRUE);
            fn_80162940(0x43, 1, TRUE);
            fn_80162940(0x45, 1, TRUE);
        }
        if (!fn_80162A90(0x24D) && fn_80162A90(0x11) && fn_80162A90(0x12)) {
            fn_80162940(0x24D, 1, TRUE);
            fn_80162940(0x32, 1, TRUE);
            fn_80162940(0x47, 1, TRUE);
        }
        if (!fn_80162A90(0x24E) && fn_80162A90(0x13)) {
            fn_80162940(0x24E, 1, TRUE);
            fn_80162940(0x33, 1, TRUE);
            fn_80162940(0x35, 1, TRUE);
            fn_80162940(0x4A, 2, TRUE);
            fn_80162940(0x4E, 2, TRUE);
        }
        if (!fn_80162A90(0x24F) && fn_80162A90(0x14) && fn_80162A90(0x16)) {
            fn_80162940(0x24F, 1, TRUE);
            fn_80162940(0x34, 1, TRUE);
            fn_80162940(0x4C, 2, TRUE);
        }
        if (!fn_80162A90(0x250) && fn_80162A90(0x15)) {
            fn_80162940(0x250, 1, TRUE);
            fn_80162940(0x36, 1, TRUE);
            fn_80162940(0x50, 2, TRUE);
        }
        // Rewards of the series of the place 1005 with _0014 other than 6, and of the sets of the place 1009.
        if (fn_80162A90(0x257) && !fn_80162A90(0x232)) {
            fn_80162940(0x232, 1, TRUE);
        }
        if (rules->_0010 == 1009 && rules->_0014 == 13) {
            u32 set = fn_80162A90(0x24A);
            if (!fn_80162A90(0x233)) {
                fn_80162940(0x233, 1, TRUE);
            }
            if (set >= 3 && !fn_80162A90(0x234)) {
                fn_80162940(0x234, 1, TRUE);
            }
            if (set >= 7 && !fn_80162A90(0x235)) {
                fn_80162940(0x235, 1, TRUE);
            }
        }
        // Rewards of the level before this series.
        switch (level) {
            case 0:
                if (!fn_80162A90(0x1DF)) {
                    fn_80162940(0x1DF, 1, TRUE);
                    fn_80162940(0x1E0, 1, TRUE);
                }
                break;
            case 1:
                if (!fn_80162A90(0x1E1)) {
                    fn_80162940(0x1E1, 1, TRUE);
                    fn_80162940(0x1E2, 1, TRUE);
                }
                break;
            case 2:
                if (!fn_80162A90(0x1E3)) {
                    fn_80162940(0x1E3, 1, TRUE);
                    fn_80162940(0x1E4, 1, TRUE);
                }
                break;
            case 3:
                if (!fn_80162A90(0x1E5)) {
                    fn_80162940(0x1E5, 1, TRUE);
                    fn_80162940(0x1E6, 1, TRUE);
                }
                break;
            case 4:
                if (!fn_80162A90(0x1E7)) {
                    fn_80162940(0x1E7, 1, TRUE);
                    fn_80162940(0x1E8, 1, TRUE);
                }
                break;
            case 5:
                if (!fn_80162A90(0x1E9)) {
                    fn_80162940(0x1E9, 1, TRUE);
                    fn_80162940(0x1EA, 1, TRUE);
                }
                break;
            case 6:
                if (!fn_80162A90(0x1EB)) {
                    fn_80162940(0x1EB, 1, TRUE);
                    fn_80162940(0x1EC, 1, TRUE);
                }
                break;
            case 7:
                if (!fn_80162A90(0x1ED)) {
                    fn_80162940(0x1ED, 1, TRUE);
                    fn_80162940(0x1EE, 1, TRUE);
                }
                break;
        }
    }
    return points;
}

// TODO Gives the rewards whose variable is at 1 and returns the message to show, or 0. arg0 gets the message of
// fn_80136604 for the last one, and arg1 whether a record was unlocked. While the variable 9 (trainer ID of the DS
// game) is 0, arg1 is always FALSE and most records are left to fn_8013A6CC.
u32 fn_80135568(u16 *arg0, u16 *arg1) {
    Unk8011C974 *rules = fn_8011C974();
    u16 reward = 0;
    BOOL isUnlocked = FALSE;
    u32 name = 0;
    u32 message = 0;
    fn_80137448();
    if (!fn_80162A90(0x9)) {
        if (fn_80162A90(0x1BD) == 1) {
            reward = fn_80136604(1);
            fn_80162940(0x1BD, 2, TRUE);
            message = 0x503E;
            name = 0x29C6;
        }
        if (fn_80162A90(0x1BF) == 1) {
            reward = fn_80136604(2);
            fn_80162940(0x1BF, 2, TRUE);
            message = 0x503E;
            name = 0x29C7;
        }
        if (fn_80162A90(0x1C1) == 1) {
            reward = fn_80136604(3);
            fn_80162940(0x1C1, 2, TRUE);
            message = 0x503E;
            name = 0x29C8;
        }
        if (fn_80162A90(0x1C3) == 1) {
            reward = fn_80136604(4);
            fn_80162940(0x1C3, 2, TRUE);
            message = 0x503E;
            name = 0x29C9;
        }
        if (fn_80162A90(0x1C5) == 1) {
            reward = fn_80136604(5);
            fn_80162940(0x1C5, 2, TRUE);
            message = 0x503E;
            name = 0x29CA;
        }
        if (fn_80162A90(0x1C7) == 1) {
            reward = fn_80136604(6);
            fn_80162940(0x1C7, 2, TRUE);
            message = 0x503E;
            name = 0x29CB;
        }
        if (fn_80162A90(0x1C9) == 1) {
            reward = fn_80136604(7);
            fn_80162940(0x1C9, 2, TRUE);
            message = 0x503E;
            name = 0x29CC;
        }
        if (fn_80162A90(0x1CB) == 1) {
            reward = fn_80136604(8);
            fn_80162940(0x1CB, 2, TRUE);
            message = 0x503E;
            name = 0x29CD;
        }
        if (fn_80162A90(0x1CD) == 1) {
            reward = fn_80136604(9);
            fn_80162940(0x1CD, 2, TRUE);
            message = 0x503E;
            name = 0x29CE;
        }
        if (fn_80162A90(0x1CF) == 1) {
            reward = fn_80136604(10);
            fn_80162940(0x1CF, 2, TRUE);
            message = 0x503F;
        }
        if (fn_80162A90(0x1D1) == 1) {
            reward = fn_80136604(11);
            fn_80162940(0x1D1, 2, TRUE);
            message = 0x4600;
        }
        if (fn_80162A90(0x1D3) == 1) {
            reward = fn_80136604(12);
            fn_80162940(0x1D3, 2, TRUE);
            message = 0x4600;
        }
        if (fn_80162A90(0x1D5) == 1) {
            reward = fn_80136604(13);
            fn_80162940(0x1D5, 2, TRUE);
            message = 0x4600;
        }
        if (fn_80162A90(0x1D7) == 1) {
            reward = fn_80136604(14);
            fn_80162940(0x1D7, 2, TRUE);
            message = 0x4600;
        }
        if (fn_80162A90(0x1D9) == 1) {
            reward = fn_80136604(15);
            fn_80162940(0x1D9, 2, TRUE);
            message = 0x4600;
        }
        if (fn_80162A90(0x1DB) == 1) {
            reward = fn_80136604(16);
            fn_80162940(0x1DB, 2, TRUE);
            message = 0x4600;
        }
        if (fn_80162A90(0x1DF) == 1) {
            fn_80162940(0x1DF, 2, TRUE);
        }
        if (fn_80162A90(0x1E1) == 1) {
            fn_80162940(0x1E1, 2, TRUE);
        }
        if (fn_80162A90(0x1E3) == 1) {
            fn_80162940(0x1E3, 2, TRUE);
        }
        if (fn_80162A90(0x1E5) == 1) {
            fn_80162940(0x1E5, 2, TRUE);
        }
        if (fn_80162A90(0x1E7) == 1) {
            fn_80162940(0x1E7, 2, TRUE);
        }
        if (fn_80162A90(0x1E9) == 1) {
            fn_80162940(0x1E9, 2, TRUE);
        }
        if (fn_80162A90(0x1EB) == 1) {
            fn_80162940(0x1EB, 2, TRUE);
        }
        if (fn_80162A90(0x1ED) == 1) {
            fn_80162940(0x1ED, 2, TRUE);
        }
        if (fn_80162A90(0x1F5) == 1) {
            fn_80162940(0x1F5, 2, TRUE);
        }
        if (fn_80162A90(0x1F7) == 1) {
            fn_80162940(0x1F7, 2, TRUE);
        }
        if (fn_80162A90(0x1F9) == 1) {
            fn_80162940(0x1F9, 2, TRUE);
        }
        if (fn_80162A90(0x1FF) == 1) {
            fn_80162940(0x1FF, 2, TRUE);
            fn_801371A8(0x22);
            fn_80162940(0x200, 2, TRUE);
        }
        if (fn_80162A90(0x201) == 1) {
            fn_80162940(0x201, 2, TRUE);
            fn_801371A8(0x23);
            fn_80162940(0x202, 2, TRUE);
        }
        if (fn_80162A90(0x203) == 1) {
            fn_80162940(0x203, 2, TRUE);
            fn_801371A8(0x24);
            fn_80162940(0x204, 2, TRUE);
        }
        if (fn_80162A90(0x205) == 1) {
            fn_80162940(0x205, 2, TRUE);
            fn_801371A8(0x25);
            fn_80162940(0x206, 2, TRUE);
        }
        *arg0 = reward;
        *arg1 = FALSE;
        switch (message) {
            case 0x503E:
                fn_8015C308(0xE, fn_802502F4(name));
                fn_8015C308(0xF, fn_802502F4(reward));
                return message;
            case 0x503F: fn_8015C308(0xE, fn_802502F4(reward)); return message;
            case 0x4600:
                fn_8015C308(0xE, fn_802502F4(name));
                fn_8015C308(0xF, fn_802502F4(reward));
                return message;
        }
        return 0;
    }
    if (fn_80162A90(0x1BD) == 1) {
        reward = fn_80136604(1);
        fn_80162940(0x1BD, 2, TRUE);
        message = 0x45FE;
        name = 0x29C6;
        if (fn_801371A8(0x1)) {
            isUnlocked = TRUE;
        }
        fn_80162940(0x1BE, 2, TRUE);
    }
    if (fn_80162A90(0x1BF) == 1) {
        reward = fn_80136604(2);
        fn_80162940(0x1BF, 2, TRUE);
        message = 0x45FE;
        name = 0x29C7;
        if (fn_801371A8(0x2)) {
            isUnlocked = TRUE;
        }
        fn_80162940(0x1C0, 2, TRUE);
    }
    if (fn_80162A90(0x1C1) == 1) {
        reward = fn_80136604(3);
        fn_80162940(0x1C1, 2, TRUE);
        message = 0x45FE;
        name = 0x29C8;
        if (fn_801371A8(0x3)) {
            isUnlocked = TRUE;
        }
        fn_80162940(0x1C2, 2, TRUE);
    }
    if (fn_80162A90(0x1C3) == 1) {
        reward = fn_80136604(4);
        fn_80162940(0x1C3, 2, TRUE);
        message = 0x45FE;
        name = 0x29C9;
        if (fn_801371A8(0x4)) {
            isUnlocked = TRUE;
        }
        fn_80162940(0x1C4, 2, TRUE);
    }
    if (fn_80162A90(0x1C5) == 1) {
        reward = fn_80136604(5);
        fn_80162940(0x1C5, 2, TRUE);
        message = 0x45FE;
        name = 0x29CA;
        if (fn_801371A8(0x5)) {
            isUnlocked = TRUE;
        }
        fn_80162940(0x1C6, 2, TRUE);
    }
    if (fn_80162A90(0x1C7) == 1) {
        reward = fn_80136604(6);
        fn_80162940(0x1C7, 2, TRUE);
        message = 0x45FE;
        name = 0x29CB;
        if (fn_801371A8(0x6)) {
            isUnlocked = TRUE;
        }
        fn_80162940(0x1C8, 2, TRUE);
    }
    if (fn_80162A90(0x1C9) == 1) {
        reward = fn_80136604(7);
        fn_80162940(0x1C9, 2, TRUE);
        message = 0x45FE;
        name = 0x29CC;
        if (fn_801371A8(0x7)) {
            isUnlocked = TRUE;
        }
        fn_80162940(0x1CA, 2, TRUE);
    }
    if (fn_80162A90(0x1CB) == 1) {
        reward = fn_80136604(8);
        fn_80162940(0x1CB, 2, TRUE);
        message = 0x45FE;
        name = 0x29CD;
        if (fn_801371A8(0x8)) {
            isUnlocked = TRUE;
        }
        fn_80162940(0x1CC, 2, TRUE);
    }
    if (fn_80162A90(0x1CD) == 1) {
        reward = fn_80136604(9);
        fn_80162940(0x1CD, 2, TRUE);
        message = 0x45FE;
        name = 0x29CE;
        if (fn_801371A8(0x9)) {
            isUnlocked = TRUE;
        }
        fn_80162940(0x1CE, 2, TRUE);
    }
    if (fn_80162A90(0x1CF) == 1) {
        reward = fn_80136604(10);
        fn_80162940(0x1CF, 2, TRUE);
        message = 0x45FF;
        if (fn_801371A8(0xA)) {
            isUnlocked = TRUE;
        }
        fn_80162940(0x1D0, 2, TRUE);
    }
    if (fn_80162A90(0x1D1) == 1) {
        reward = fn_80136604(11);
        fn_80162940(0x1D1, 2, TRUE);
        message = 0x4600;
        fn_80162940(0x1D2, 2, TRUE);
    }
    if (fn_80162A90(0x1D3) == 1) {
        reward = fn_80136604(12);
        fn_80162940(0x1D3, 2, TRUE);
        message = 0x4600;
        fn_80162940(0x1D4, 2, TRUE);
    }
    if (fn_80162A90(0x1D5) == 1) {
        reward = fn_80136604(13);
        fn_80162940(0x1D5, 2, TRUE);
        message = 0x4600;
        fn_80162940(0x1D6, 2, TRUE);
    }
    if (fn_80162A90(0x1D7) == 1) {
        reward = fn_80136604(14);
        fn_80162940(0x1D7, 2, TRUE);
        message = 0x4600;
        fn_80162940(0x1D8, 2, TRUE);
    }
    if (fn_80162A90(0x1D9) == 1) {
        reward = fn_80136604(15);
        fn_80162940(0x1D9, 2, TRUE);
        message = 0x4600;
        fn_80162940(0x1DA, 2, TRUE);
    }
    if (fn_80162A90(0x1DB) == 1) {
        reward = fn_80136604(16);
        fn_80162940(0x1DB, 2, TRUE);
        message = 0x4600;
        fn_80162940(0x1DC, 2, TRUE);
    }
    if (fn_80162A90(0x1DF) == 1) {
        fn_80162940(0x1DF, 2, TRUE);
        if (fn_801371A8(0x12)) {
            isUnlocked = TRUE;
            if (!message) {
                message = 0x4603;
            }
        }
        fn_80162940(0x1E0, 2, TRUE);
    }
    if (fn_80162A90(0x1E1) == 1) {
        fn_80162940(0x1E1, 2, TRUE);
        if (fn_801371A8(0x13)) {
            isUnlocked = TRUE;
            if (!message) {
                message = 0x4603;
            }
        }
        fn_80162940(0x1E2, 2, TRUE);
    }
    if (fn_80162A90(0x1E3) == 1) {
        fn_80162940(0x1E3, 2, TRUE);
        if (fn_801371A8(0x14)) {
            isUnlocked = TRUE;
            if (!message) {
                message = 0x4603;
            }
        }
        fn_80162940(0x1E4, 2, TRUE);
    }
    if (fn_80162A90(0x1E5) == 1) {
        fn_80162940(0x1E5, 2, TRUE);
        if (fn_801371A8(0x15)) {
            isUnlocked = TRUE;
            if (!message) {
                message = 0x4603;
            }
        }
        fn_80162940(0x1E6, 2, TRUE);
    }
    if (fn_80162A90(0x1E7) == 1) {
        fn_80162940(0x1E7, 2, TRUE);
        if (fn_801371A8(0x16)) {
            isUnlocked = TRUE;
            if (!message) {
                message = 0x4603;
            }
        }
        fn_80162940(0x1E8, 2, TRUE);
    }
    if (fn_80162A90(0x1E9) == 1) {
        fn_80162940(0x1E9, 2, TRUE);
        if (fn_801371A8(0x17)) {
            isUnlocked = TRUE;
            if (!message) {
                message = 0x4603;
            }
        }
        fn_80162940(0x1EA, 2, TRUE);
    }
    if (fn_80162A90(0x1EB) == 1) {
        fn_80162940(0x1EB, 2, TRUE);
        if (fn_801371A8(0x18)) {
            isUnlocked = TRUE;
            if (!message) {
                message = 0x4603;
            }
        }
        fn_80162940(0x1EC, 2, TRUE);
    }
    if (fn_80162A90(0x1ED) == 1) {
        fn_80162940(0x1ED, 2, TRUE);
        if (fn_801371A8(0x19)) {
            isUnlocked = TRUE;
            if (!message) {
                message = 0x5244;
            }
        }
        fn_80162940(0x1EE, 2, TRUE);
    }
    if (fn_80162A90(0x1F5) == 1) {
        fn_80162940(0x1F5, 2, TRUE);
        if (fn_801371A8(0x1D)) {
            isUnlocked = TRUE;
            if (!message) {
                message = 0x4601;
            }
        }
        fn_80162940(0x1F6, 2, TRUE);
    }
    if (fn_80162A90(0x1F7) == 1) {
        fn_80162940(0x1F7, 2, TRUE);
        if (fn_801371A8(0x1E)) {
            isUnlocked = TRUE;
            if (!message) {
                message = 0x4601;
            }
        }
        fn_80162940(0x1F8, 2, TRUE);
    }
    if (fn_80162A90(0x1F9) == 1) {
        fn_80162940(0x1F9, 2, TRUE);
        if (fn_801371A8(0x1F)) {
            isUnlocked = TRUE;
            if (!message) {
                message = 0x4602;
            }
        }
        fn_80162940(0x1FA, 2, TRUE);
    }
    if (fn_80162A90(0x1FF) == 1) {
        fn_80162940(0x1FF, 2, TRUE);
        if (fn_801371A8(0x22)) {
            isUnlocked = TRUE;
        }
        fn_80162940(0x200, 2, TRUE);
    }
    if (fn_80162A90(0x201) == 1) {
        fn_80162940(0x201, 2, TRUE);
        if (fn_801371A8(0x23)) {
            isUnlocked = TRUE;
        }
        fn_80162940(0x202, 2, TRUE);
    }
    if (fn_80162A90(0x203) == 1) {
        fn_80162940(0x203, 2, TRUE);
        if (fn_801371A8(0x24)) {
            isUnlocked = TRUE;
        }
        fn_80162940(0x204, 2, TRUE);
    }
    if (fn_80162A90(0x205) == 1) {
        fn_80162940(0x205, 2, TRUE);
        if (fn_801371A8(0x25)) {
            isUnlocked = TRUE;
        }
        fn_80162940(0x206, 2, TRUE);
    }
    *arg0 = reward;
    *arg1 = isUnlocked;
    switch (message) {
        case 0x45FE:
            fn_8015C308(0xE, fn_802502F4(name));
            fn_8015C308(0xF, fn_802502F4(reward));
            break;
        case 0x45FF: fn_8015C308(0xE, fn_802502F4(reward)); break;
        case 0x4600:
            fn_8015C308(0xE, fn_802502F4(name));
            fn_8015C308(0xF, fn_802502F4(reward));
            break;
        case 0x4601: fn_8015C308(0x17, reinterpret_cast<const void *>(rules->_0016)); break;
        case 0x4602:
        case 0x4603: break;
    }
    return message;
}

// TODO Sets the bits of lbl_8047D604._04 that the reward arg0 gives, for its six rows or for one of them, and returns
// the message that names the reward, or 0 when it gives nothing.
u16 fn_80136604(u32 arg0) {
    u16 message = 0;
    switch (arg0) {
        case 1:
            message = 0x5040;
            fn_800E5BDC(0, 9, 11, TRUE);
            break;
        case 2:
            message = 0x5041;
            fn_800E5BDC(0, 9, 5, TRUE);
            break;
        case 3:
            message = 0x5042;
            fn_800E5BDC(0, 2, 5, TRUE);
            fn_800E5BDC(1, 2, 5, TRUE);
            fn_800E5BDC(2, 2, 4, TRUE);
            fn_800E5BDC(3, 2, 5, TRUE);
            fn_800E5BDC(4, 2, 5, TRUE);
            fn_800E5BDC(5, 2, 5, TRUE);
            break;
        case 4:
            message = 0x5043;
            fn_800E5BDC(0, 6, 15, TRUE);
            fn_800E5BDC(1, 6, 7, TRUE);
            fn_800E5BDC(2, 6, 15, TRUE);
            fn_800E5BDC(3, 6, 15, TRUE);
            fn_800E5BDC(4, 6, 15, TRUE);
            fn_800E5BDC(5, 6, 15, TRUE);
            break;
        case 5:
            message = 0x5044;
            fn_800E5BDC(0, 7, 15, TRUE);
            fn_800E5BDC(1, 7, 3, TRUE);
            fn_800E5BDC(2, 7, 15, TRUE);
            fn_800E5BDC(3, 7, 15, TRUE);
            fn_800E5BDC(4, 7, 5, TRUE);
            fn_800E5BDC(5, 7, 7, TRUE);
            break;
        case 6:
            message = 0x5045;
            fn_800E5BDC(0, 9, 10, TRUE);
            break;
        case 7:
            message = 0x5046;
            fn_800E5BDC(0, 0, 14, TRUE);
            fn_800E5BDC(1, 0, 14, TRUE);
            fn_800E5BDC(2, 0, 11, TRUE);
            fn_800E5BDC(3, 0, 14, TRUE);
            fn_800E5BDC(4, 0, 14, TRUE);
            fn_800E5BDC(5, 0, 14, TRUE);
            break;
        case 8:
            message = 0x5047;
            fn_800E5BDC(0, 3, 10, TRUE);
            fn_800E5BDC(1, 3, 10, TRUE);
            fn_800E5BDC(2, 3, 10, TRUE);
            fn_800E5BDC(3, 3, 10, TRUE);
            fn_800E5BDC(4, 3, 10, TRUE);
            fn_800E5BDC(5, 3, 10, TRUE);
            fn_800E5BDC(0, 4, 10, TRUE);
            fn_800E5BDC(1, 4, 10, TRUE);
            fn_800E5BDC(2, 4, 10, TRUE);
            fn_800E5BDC(3, 4, 10, TRUE);
            fn_800E5BDC(4, 4, 10, TRUE);
            break;
        case 9:
            message = 0x5048;
            fn_800E5BDC(0, 9, 9, TRUE);
            break;
        case 10:
            message = 0x5049;
            fn_800E5BDC(0, 0, 15, TRUE);
            fn_800E5BDC(1, 0, 15, TRUE);
            fn_800E5BDC(2, 0, 12, TRUE);
            fn_800E5BDC(3, 0, 15, TRUE);
            fn_800E5BDC(4, 0, 15, TRUE);
            fn_800E5BDC(5, 0, 15, TRUE);
            break;
        case 11:
            message = 0x504A;
            fn_800E5BDC(5, 0, 12, TRUE);
            fn_800E5BDC(5, 0, 13, TRUE);
            fn_800E5BDC(5, 2, 3, TRUE);
            fn_800E5BDC(5, 2, 4, TRUE);
            fn_800E5BDC(5, 3, 8, TRUE);
            fn_800E5BDC(5, 3, 9, TRUE);
            fn_800E5BDC(5, 5, 12, TRUE);
            fn_800E5BDC(5, 5, 13, TRUE);
            fn_800E5BDC(5, 6, 13, TRUE);
            fn_800E5BDC(5, 6, 14, TRUE);
            fn_800E5BDC(5, 7, 5, TRUE);
            fn_800E5BDC(5, 7, 6, TRUE);
            fn_800E5BDC(5, 1, 6, TRUE);
            fn_800E5BDC(5, 1, 7, TRUE);
            break;
        case 12:
            message = 0x504B;
            fn_800E5BDC(3, 0, 12, TRUE);
            fn_800E5BDC(3, 0, 13, TRUE);
            fn_800E5BDC(3, 2, 3, TRUE);
            fn_800E5BDC(3, 2, 4, TRUE);
            fn_800E5BDC(3, 3, 8, TRUE);
            fn_800E5BDC(3, 3, 9, TRUE);
            fn_800E5BDC(3, 4, 8, TRUE);
            fn_800E5BDC(3, 4, 9, TRUE);
            fn_800E5BDC(3, 5, 12, TRUE);
            fn_800E5BDC(3, 5, 13, TRUE);
            fn_800E5BDC(3, 6, 13, TRUE);
            fn_800E5BDC(3, 6, 14, TRUE);
            fn_800E5BDC(3, 7, 13, TRUE);
            fn_800E5BDC(3, 7, 14, TRUE);
            fn_800E5BDC(3, 1, 6, TRUE);
            fn_800E5BDC(3, 1, 7, TRUE);
            break;
        case 13:
            message = 0x504C;
            fn_800E5BDC(4, 0, 12, TRUE);
            fn_800E5BDC(4, 0, 13, TRUE);
            fn_800E5BDC(4, 2, 3, TRUE);
            fn_800E5BDC(4, 2, 4, TRUE);
            fn_800E5BDC(4, 3, 8, TRUE);
            fn_800E5BDC(4, 3, 9, TRUE);
            fn_800E5BDC(4, 4, 8, TRUE);
            fn_800E5BDC(4, 4, 9, TRUE);
            fn_800E5BDC(4, 5, 12, TRUE);
            fn_800E5BDC(4, 5, 13, TRUE);
            fn_800E5BDC(4, 6, 13, TRUE);
            fn_800E5BDC(4, 6, 14, TRUE);
            fn_800E5BDC(4, 8, 5, TRUE);
            fn_800E5BDC(4, 8, 6, TRUE);
            fn_800E5BDC(4, 1, 6, TRUE);
            fn_800E5BDC(4, 1, 7, TRUE);
            break;
        case 14:
            message = 0x504D;
            fn_800E5BDC(2, 0, 9, TRUE);
            fn_800E5BDC(2, 0, 10, TRUE);
            fn_800E5BDC(2, 2, 2, TRUE);
            fn_800E5BDC(2, 2, 3, TRUE);
            fn_800E5BDC(2, 3, 8, TRUE);
            fn_800E5BDC(2, 3, 9, TRUE);
            fn_800E5BDC(2, 4, 8, TRUE);
            fn_800E5BDC(2, 4, 9, TRUE);
            fn_800E5BDC(2, 5, 12, TRUE);
            fn_800E5BDC(2, 5, 13, TRUE);
            fn_800E5BDC(2, 6, 13, TRUE);
            fn_800E5BDC(2, 6, 14, TRUE);
            fn_800E5BDC(2, 7, 13, TRUE);
            fn_800E5BDC(2, 7, 14, TRUE);
            fn_800E5BDC(2, 1, 6, TRUE);
            fn_800E5BDC(2, 1, 7, TRUE);
            break;
        case 15:
            message = 0x504E;
            fn_800E5BDC(0, 0, 12, TRUE);
            fn_800E5BDC(0, 0, 13, TRUE);
            fn_800E5BDC(0, 2, 3, TRUE);
            fn_800E5BDC(0, 2, 4, TRUE);
            fn_800E5BDC(0, 3, 8, TRUE);
            fn_800E5BDC(0, 3, 9, TRUE);
            fn_800E5BDC(0, 4, 8, TRUE);
            fn_800E5BDC(0, 4, 9, TRUE);
            fn_800E5BDC(0, 5, 12, TRUE);
            fn_800E5BDC(0, 5, 13, TRUE);
            fn_800E5BDC(0, 6, 13, TRUE);
            fn_800E5BDC(0, 6, 14, TRUE);
            fn_800E5BDC(0, 7, 13, TRUE);
            fn_800E5BDC(0, 7, 14, TRUE);
            fn_800E5BDC(0, 1, 6, TRUE);
            fn_800E5BDC(0, 1, 7, TRUE);
            break;
        case 16:
            message = 0x504F;
            fn_800E5BDC(1, 0, 12, TRUE);
            fn_800E5BDC(1, 0, 13, TRUE);
            fn_800E5BDC(1, 2, 3, TRUE);
            fn_800E5BDC(1, 2, 4, TRUE);
            fn_800E5BDC(1, 3, 8, TRUE);
            fn_800E5BDC(1, 3, 9, TRUE);
            fn_800E5BDC(1, 4, 8, TRUE);
            fn_800E5BDC(1, 4, 9, TRUE);
            fn_800E5BDC(1, 5, 12, TRUE);
            fn_800E5BDC(1, 5, 13, TRUE);
            fn_800E5BDC(1, 6, 5, TRUE);
            fn_800E5BDC(1, 6, 6, TRUE);
            fn_800E5BDC(1, 7, 1, TRUE);
            fn_800E5BDC(1, 7, 2, TRUE);
            fn_800E5BDC(1, 1, 6, TRUE);
            fn_800E5BDC(1, 1, 7, TRUE);
            break;
        // These rewards give no item.
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
        case 27:
        case 28:
        case 29:
        case 30:
        case 31:
        case 32:
        case 33:
        case 34:
        case 35:
        case 36:
        case 37: break;
    }
    return message;
}

// TODO Unlocks the record of lbl_8047D604._00 that the event arg0 gives. The messages call these records Battle Passes.
// Returns FALSE when the event gives none.
BOOL fn_801371A8(u32 arg0) {
    BOOL isUnlocked = FALSE;
    switch (arg0) {
        case 0x1:
            fn_800E5F98(0x4);
            isUnlocked = TRUE;
            break;
        case 0x2:
            fn_800E5F98(0x5);
            isUnlocked = TRUE;
            break;
        case 0x3:
            fn_800E5F98(0x6);
            isUnlocked = TRUE;
            break;
        case 0x4:
            fn_800E5F98(0x7);
            isUnlocked = TRUE;
            break;
        case 0x5:
            fn_800E5F98(0x8);
            isUnlocked = TRUE;
            break;
        case 0x6:
            fn_800E5F98(0x9);
            isUnlocked = TRUE;
            break;
        case 0x7:
            fn_800E5F98(0xA);
            isUnlocked = TRUE;
            break;
        case 0x8:
            fn_800E5F98(0xB);
            isUnlocked = TRUE;
            break;
        case 0x9:
            fn_800E5F98(0xC);
            isUnlocked = TRUE;
            break;
        case 0xA:
            fn_800E5F98(0xD);
            fn_800E5F98(0x16);
            fn_800E5F98(0x17);
            fn_800E5F98(0x18);
            fn_800E5F98(0x19);
            isUnlocked = TRUE;
            break;
        case 0x11:
            fn_800E5F98(0x3);
            isUnlocked = TRUE;
            break;
        case 0x12:
            fn_800E5F98(0xE);
            isUnlocked = TRUE;
            break;
        case 0x13:
            fn_800E5F98(0xF);
            isUnlocked = TRUE;
            break;
        case 0x14:
            fn_800E5F98(0x10);
            isUnlocked = TRUE;
            break;
        case 0x15:
            fn_800E5F98(0x11);
            isUnlocked = TRUE;
            break;
        case 0x16:
            fn_800E5F98(0x12);
            isUnlocked = TRUE;
            break;
        case 0x17:
            fn_800E5F98(0x13);
            isUnlocked = TRUE;
            break;
        case 0x18:
            fn_800E5F98(0x14);
            isUnlocked = TRUE;
            break;
        case 0x19:
            fn_800E5F98(0x15);
            isUnlocked = TRUE;
            break;
        case 0x1A:
            fn_800E5F98(0x1A);
            isUnlocked = TRUE;
            break;
        case 0x1B:
            fn_800E5F98(0x1B);
            isUnlocked = TRUE;
            break;
        case 0x1C:
            fn_800E5F98(0x1C);
            isUnlocked = TRUE;
            break;
        case 0x1D:
            fn_800E5F98(0x1D);
            isUnlocked = TRUE;
            break;
        case 0x1E:
            fn_800E5F98(0x1E);
            isUnlocked = TRUE;
            break;
        case 0x1F:
            fn_800E5F98(0x1F);
            isUnlocked = TRUE;
            break;
        case 0x20:
            fn_800E5F98(0x20);
            isUnlocked = TRUE;
            break;
        case 0x21:
            fn_800E5F98(0x21);
            isUnlocked = TRUE;
            break;
        case 0x22:
            fn_800E5F98(0x22);
            isUnlocked = TRUE;
            break;
        case 0x23:
            fn_800E5F98(0x23);
            isUnlocked = TRUE;
            break;
        case 0x24:
            fn_800E5F98(0x24);
            isUnlocked = TRUE;
            break;
        case 0x25:
            fn_800E5F98(0x25);
            isUnlocked = TRUE;
            break;
        case 0x32:
            fn_800E5F98(0x26);
            isUnlocked = TRUE;
            break;
        case 0x33:
            fn_800E5F98(0x27);
            isUnlocked = TRUE;
            break;
        case 0x34:
            fn_800E5F98(0x28);
            isUnlocked = TRUE;
            break;
        case 0x35:
            fn_800E5F98(0x29);
            isUnlocked = TRUE;
            break;
        case 0x36:
            fn_800E5F98(0x2A);
            isUnlocked = TRUE;
            break;
    }
    return isUnlocked;
}

// TODO Applies the rewards 0x20D to 0x248 whose variable is at 1 and sets it to 2. 0x20E to 0x220 set bits of
// lbl_8047D604._08, ten others set variables to 1, and the rest do nothing more.
void fn_80137448() {
    if (fn_80162A90(0x20D) == 1) {
        fn_80162940(0x20D, 2, TRUE);
    }
    if (fn_80162A90(0x20E) == 1) {
        fn_80162940(0x20E, 2, TRUE);
        fn_800E5CE4(0, 9, 7, TRUE);
        fn_800E5CE4(0, 2, 6, TRUE);
        fn_800E5CE4(1, 2, 6, TRUE);
        fn_800E5CE4(2, 2, 5, TRUE);
        fn_800E5CE4(3, 2, 6, TRUE);
        fn_800E5CE4(4, 2, 6, TRUE);
        fn_800E5CE4(5, 2, 6, TRUE);
        fn_800E5CE4(0, 3, 12, TRUE);
        fn_800E5CE4(0, 4, 12, TRUE);
        fn_800E5CE4(0, 7, 16, TRUE);
        fn_800E5CE4(1, 3, 12, TRUE);
        fn_800E5CE4(1, 4, 12, TRUE);
        fn_800E5CE4(1, 7, 4, TRUE);
        fn_800E5CE4(2, 3, 12, TRUE);
        fn_800E5CE4(2, 4, 12, TRUE);
        fn_800E5CE4(2, 7, 16, TRUE);
        fn_800E5CE4(3, 3, 12, TRUE);
        fn_800E5CE4(3, 4, 12, TRUE);
        fn_800E5CE4(3, 7, 16, TRUE);
        fn_800E5CE4(4, 3, 12, TRUE);
        fn_800E5CE4(4, 4, 12, TRUE);
        fn_800E5CE4(4, 7, 6, TRUE);
        fn_800E5CE4(5, 3, 12, TRUE);
        fn_800E5CE4(5, 7, 8, TRUE);
    }
    if (fn_80162A90(0x20F) == 1) {
        fn_80162940(0x20F, 2, TRUE);
        fn_800E5CE4(0, 2, 8, TRUE);
        fn_800E5CE4(1, 2, 8, TRUE);
        fn_800E5CE4(2, 2, 7, TRUE);
        fn_800E5CE4(3, 2, 8, TRUE);
        fn_800E5CE4(4, 2, 8, TRUE);
        fn_800E5CE4(5, 2, 8, TRUE);
        fn_800E5CE4(0, 8, 3, TRUE);
        fn_800E5CE4(1, 8, 3, TRUE);
        fn_800E5CE4(2, 8, 3, TRUE);
        fn_800E5CE4(3, 8, 3, TRUE);
        fn_800E5CE4(4, 8, 9, TRUE);
        fn_800E5CE4(5, 8, 7, TRUE);
        fn_800E5CE4(0, 3, 14, TRUE);
        fn_800E5CE4(0, 4, 14, TRUE);
        fn_800E5CE4(1, 3, 14, TRUE);
        fn_800E5CE4(1, 4, 14, TRUE);
        fn_800E5CE4(2, 3, 14, TRUE);
        fn_800E5CE4(2, 4, 14, TRUE);
        fn_800E5CE4(3, 3, 14, TRUE);
        fn_800E5CE4(3, 4, 14, TRUE);
        fn_800E5CE4(4, 3, 14, TRUE);
        fn_800E5CE4(4, 4, 14, TRUE);
        fn_800E5CE4(5, 3, 14, TRUE);
    }
    if (fn_80162A90(0x210) == 1) {
        fn_80162940(0x210, 2, TRUE);
        fn_800E5CE4(0, 9, 3, TRUE);
        fn_800E5CE4(0, 1, 5, TRUE);
        fn_800E5CE4(1, 1, 5, TRUE);
        fn_800E5CE4(2, 1, 5, TRUE);
        fn_800E5CE4(3, 1, 5, TRUE);
        fn_800E5CE4(4, 1, 5, TRUE);
        fn_800E5CE4(5, 1, 5, TRUE);
        fn_800E5CE4(0, 0, 8, TRUE);
        fn_800E5CE4(0, 2, 2, TRUE);
        fn_800E5CE4(0, 3, 6, TRUE);
        fn_800E5CE4(0, 4, 6, TRUE);
        fn_800E5CE4(0, 5, 8, TRUE);
        fn_800E5CE4(0, 6, 9, TRUE);
        fn_800E5CE4(0, 7, 9, TRUE);
        fn_800E5CE4(1, 0, 8, TRUE);
        fn_800E5CE4(1, 2, 2, TRUE);
        fn_800E5CE4(1, 3, 6, TRUE);
        fn_800E5CE4(1, 4, 6, TRUE);
        fn_800E5CE4(1, 5, 8, TRUE);
        fn_800E5CE4(2, 0, 5, TRUE);
        fn_800E5CE4(2, 3, 6, TRUE);
        fn_800E5CE4(2, 4, 6, TRUE);
        fn_800E5CE4(2, 5, 8, TRUE);
        fn_800E5CE4(2, 6, 9, TRUE);
        fn_800E5CE4(2, 7, 9, TRUE);
        fn_800E5CE4(3, 0, 8, TRUE);
        fn_800E5CE4(3, 2, 2, TRUE);
        fn_800E5CE4(3, 3, 6, TRUE);
        fn_800E5CE4(3, 4, 6, TRUE);
        fn_800E5CE4(3, 5, 8, TRUE);
        fn_800E5CE4(3, 6, 9, TRUE);
        fn_800E5CE4(3, 7, 9, TRUE);
        fn_800E5CE4(4, 0, 8, TRUE);
        fn_800E5CE4(4, 2, 2, TRUE);
        fn_800E5CE4(4, 3, 6, TRUE);
        fn_800E5CE4(4, 4, 6, TRUE);
        fn_800E5CE4(4, 5, 8, TRUE);
        fn_800E5CE4(4, 6, 9, TRUE);
        fn_800E5CE4(4, 7, 1, TRUE);
        fn_800E5CE4(5, 0, 8, TRUE);
        fn_800E5CE4(5, 2, 2, TRUE);
        fn_800E5CE4(5, 3, 6, TRUE);
        fn_800E5CE4(5, 5, 8, TRUE);
        fn_800E5CE4(5, 6, 9, TRUE);
        fn_800E5CE4(5, 7, 1, TRUE);
    }
    if (fn_80162A90(0x211) == 1) {
        fn_80162940(0x211, 2, TRUE);
        fn_800E5CE4(0, 8, 2, TRUE);
        fn_800E5CE4(1, 8, 2, TRUE);
        fn_800E5CE4(2, 8, 2, TRUE);
        fn_800E5CE4(3, 8, 2, TRUE);
        fn_800E5CE4(4, 8, 8, TRUE);
        fn_800E5CE4(5, 8, 6, TRUE);
        fn_800E5CE4(0, 8, 8, TRUE);
        fn_800E5CE4(1, 8, 8, TRUE);
        fn_800E5CE4(2, 8, 8, TRUE);
        fn_800E5CE4(3, 8, 8, TRUE);
        fn_800E5CE4(4, 8, 14, TRUE);
        fn_800E5CE4(5, 8, 12, TRUE);
        fn_800E5CE4(0, 3, 16, TRUE);
        fn_800E5CE4(0, 4, 16, TRUE);
        fn_800E5CE4(1, 3, 16, TRUE);
        fn_800E5CE4(1, 4, 16, TRUE);
        fn_800E5CE4(2, 3, 16, TRUE);
        fn_800E5CE4(2, 4, 16, TRUE);
        fn_800E5CE4(3, 3, 16, TRUE);
        fn_800E5CE4(3, 4, 16, TRUE);
        fn_800E5CE4(4, 3, 16, TRUE);
        // Bug of the original: the columns should be 4 and 3. The bits set are those of items of other columns.
        fn_800E5CE4(4, 8, 16, TRUE);
        fn_800E5CE4(5, 4, 16, TRUE);
    }
    if (fn_80162A90(0x212) == 1) {
        fn_80162940(0x212, 2, TRUE);
        fn_800E5CE4(0, 9, 6, TRUE);
        fn_800E5CE4(0, 1, 4, TRUE);
        fn_800E5CE4(1, 1, 4, TRUE);
        fn_800E5CE4(2, 1, 4, TRUE);
        fn_800E5CE4(3, 1, 4, TRUE);
        fn_800E5CE4(4, 1, 4, TRUE);
        fn_800E5CE4(5, 1, 4, TRUE);
        fn_800E5CE4(0, 0, 4, TRUE);
        fn_800E5CE4(0, 2, 1, TRUE);
        fn_800E5CE4(0, 3, 4, TRUE);
        fn_800E5CE4(0, 4, 4, TRUE);
        fn_800E5CE4(0, 5, 4, TRUE);
        fn_800E5CE4(0, 6, 5, TRUE);
        fn_800E5CE4(0, 7, 5, TRUE);
        fn_800E5CE4(1, 0, 4, TRUE);
        fn_800E5CE4(1, 2, 1, TRUE);
        fn_800E5CE4(1, 3, 4, TRUE);
        fn_800E5CE4(1, 4, 4, TRUE);
        fn_800E5CE4(1, 5, 4, TRUE);
        fn_800E5CE4(1, 6, 1, TRUE);
        fn_800E5CE4(2, 0, 1, TRUE);
        fn_800E5CE4(2, 2, 1, TRUE);
        fn_800E5CE4(2, 3, 4, TRUE);
        fn_800E5CE4(2, 4, 4, TRUE);
        fn_800E5CE4(2, 5, 4, TRUE);
        fn_800E5CE4(2, 6, 5, TRUE);
        fn_800E5CE4(2, 7, 5, TRUE);
        fn_800E5CE4(3, 0, 4, TRUE);
        fn_800E5CE4(3, 2, 1, TRUE);
        fn_800E5CE4(3, 3, 4, TRUE);
        fn_800E5CE4(3, 4, 4, TRUE);
        fn_800E5CE4(3, 5, 4, TRUE);
        fn_800E5CE4(3, 6, 5, TRUE);
        fn_800E5CE4(3, 7, 5, TRUE);
        fn_800E5CE4(4, 0, 4, TRUE);
        fn_800E5CE4(4, 2, 1, TRUE);
        fn_800E5CE4(4, 3, 4, TRUE);
        fn_800E5CE4(4, 4, 4, TRUE);
        fn_800E5CE4(4, 5, 4, TRUE);
        fn_800E5CE4(4, 6, 5, TRUE);
        fn_800E5CE4(4, 8, 1, TRUE);
        fn_800E5CE4(5, 0, 4, TRUE);
        fn_800E5CE4(5, 2, 1, TRUE);
        fn_800E5CE4(5, 3, 4, TRUE);
        fn_800E5CE4(5, 5, 4, TRUE);
        fn_800E5CE4(5, 6, 5, TRUE);
        fn_800E5CE4(5, 8, 1, TRUE);
    }
    if (fn_80162A90(0x213) == 1) {
        fn_80162940(0x213, 2, TRUE);
        fn_800E5CE4(0, 2, 9, TRUE);
        fn_800E5CE4(1, 2, 9, TRUE);
        fn_800E5CE4(2, 2, 8, TRUE);
        fn_800E5CE4(3, 2, 9, TRUE);
        fn_800E5CE4(4, 2, 9, TRUE);
        fn_800E5CE4(5, 2, 9, TRUE);
        fn_800E5CE4(0, 8, 1, TRUE);
        fn_800E5CE4(1, 8, 1, TRUE);
        fn_800E5CE4(2, 8, 1, TRUE);
        fn_800E5CE4(3, 8, 1, TRUE);
        fn_800E5CE4(4, 8, 7, TRUE);
        fn_800E5CE4(5, 8, 5, TRUE);
        fn_800E5CE4(0, 3, 17, TRUE);
        fn_800E5CE4(0, 4, 17, TRUE);
        fn_800E5CE4(1, 3, 17, TRUE);
        fn_800E5CE4(1, 4, 17, TRUE);
        fn_800E5CE4(2, 3, 17, TRUE);
        fn_800E5CE4(2, 4, 17, TRUE);
        fn_800E5CE4(3, 3, 17, TRUE);
        fn_800E5CE4(3, 4, 17, TRUE);
        fn_800E5CE4(4, 3, 17, TRUE);
        fn_800E5CE4(4, 4, 17, TRUE);
        fn_800E5CE4(5, 3, 17, TRUE);
    }
    if (fn_80162A90(0x214) == 1) {
        fn_80162940(0x214, 2, TRUE);
        fn_800E5CE4(0, 9, 4, TRUE);
        fn_800E5CE4(0, 2, 10, TRUE);
        fn_800E5CE4(1, 2, 10, TRUE);
        fn_800E5CE4(2, 2, 9, TRUE);
        fn_800E5CE4(3, 2, 10, TRUE);
        fn_800E5CE4(4, 2, 10, TRUE);
        fn_800E5CE4(5, 2, 10, TRUE);
        fn_800E5CE4(0, 8, 4, TRUE);
        fn_800E5CE4(1, 8, 4, TRUE);
        fn_800E5CE4(2, 8, 4, TRUE);
        fn_800E5CE4(3, 8, 4, TRUE);
        fn_800E5CE4(4, 8, 10, TRUE);
        fn_800E5CE4(5, 8, 8, TRUE);
        fn_800E5CE4(0, 3, 13, TRUE);
        fn_800E5CE4(0, 4, 13, TRUE);
        fn_800E5CE4(1, 3, 13, TRUE);
        fn_800E5CE4(1, 4, 13, TRUE);
        fn_800E5CE4(2, 3, 13, TRUE);
        fn_800E5CE4(2, 4, 13, TRUE);
        fn_800E5CE4(3, 3, 13, TRUE);
        fn_800E5CE4(3, 4, 13, TRUE);
        fn_800E5CE4(4, 3, 13, TRUE);
        fn_800E5CE4(4, 4, 13, TRUE);
        fn_800E5CE4(5, 3, 13, TRUE);
    }
    if (fn_80162A90(0x215) == 1) {
        fn_80162940(0x215, 2, TRUE);
        fn_800E5CE4(0, 9, 2, TRUE);
        fn_800E5CE4(0, 0, 5, TRUE);
        fn_800E5CE4(0, 3, 5, TRUE);
        fn_800E5CE4(0, 4, 5, TRUE);
        fn_800E5CE4(0, 5, 5, TRUE);
        fn_800E5CE4(0, 6, 6, TRUE);
        fn_800E5CE4(0, 7, 6, TRUE);
        fn_800E5CE4(1, 0, 5, TRUE);
        fn_800E5CE4(1, 3, 5, TRUE);
        fn_800E5CE4(1, 4, 5, TRUE);
        fn_800E5CE4(1, 5, 5, TRUE);
        fn_800E5CE4(1, 6, 2, TRUE);
        fn_800E5CE4(2, 0, 2, TRUE);
        fn_800E5CE4(2, 3, 5, TRUE);
        fn_800E5CE4(2, 4, 5, TRUE);
        fn_800E5CE4(2, 5, 5, TRUE);
        fn_800E5CE4(2, 6, 6, TRUE);
        fn_800E5CE4(2, 7, 6, TRUE);
        fn_800E5CE4(3, 0, 5, TRUE);
        fn_800E5CE4(3, 3, 5, TRUE);
        fn_800E5CE4(3, 4, 5, TRUE);
        fn_800E5CE4(3, 5, 5, TRUE);
        fn_800E5CE4(3, 6, 6, TRUE);
        fn_800E5CE4(3, 7, 6, TRUE);
        fn_800E5CE4(4, 0, 5, TRUE);
        fn_800E5CE4(4, 3, 5, TRUE);
        fn_800E5CE4(4, 4, 5, TRUE);
        fn_800E5CE4(4, 5, 5, TRUE);
        fn_800E5CE4(4, 6, 6, TRUE);
        fn_800E5CE4(4, 8, 2, TRUE);
        fn_800E5CE4(5, 0, 5, TRUE);
        fn_800E5CE4(5, 3, 5, TRUE);
        fn_800E5CE4(5, 5, 5, TRUE);
        fn_800E5CE4(5, 6, 6, TRUE);
        fn_800E5CE4(5, 8, 2, TRUE);
    }
    if (fn_80162A90(0x216) == 1) {
        fn_80162940(0x216, 2, TRUE);
        fn_800E5CE4(0, 9, 1, TRUE);
        fn_800E5CE4(0, 0, 9, TRUE);
        fn_800E5CE4(0, 3, 7, TRUE);
        fn_800E5CE4(0, 4, 7, TRUE);
        fn_800E5CE4(0, 5, 9, TRUE);
        fn_800E5CE4(0, 6, 10, TRUE);
        fn_800E5CE4(0, 7, 10, TRUE);
        fn_800E5CE4(1, 0, 9, TRUE);
        fn_800E5CE4(1, 3, 7, TRUE);
        fn_800E5CE4(1, 4, 7, TRUE);
        fn_800E5CE4(1, 5, 9, TRUE);
        fn_800E5CE4(2, 0, 6, TRUE);
        fn_800E5CE4(2, 3, 7, TRUE);
        fn_800E5CE4(2, 4, 7, TRUE);
        fn_800E5CE4(2, 5, 9, TRUE);
        fn_800E5CE4(2, 6, 10, TRUE);
        fn_800E5CE4(2, 7, 10, TRUE);
        fn_800E5CE4(3, 0, 9, TRUE);
        fn_800E5CE4(3, 3, 7, TRUE);
        fn_800E5CE4(3, 4, 7, TRUE);
        fn_800E5CE4(3, 5, 9, TRUE);
        fn_800E5CE4(3, 6, 10, TRUE);
        fn_800E5CE4(3, 7, 10, TRUE);
        fn_800E5CE4(4, 0, 9, TRUE);
        fn_800E5CE4(4, 3, 7, TRUE);
        fn_800E5CE4(4, 4, 7, TRUE);
        fn_800E5CE4(4, 5, 9, TRUE);
        fn_800E5CE4(4, 6, 10, TRUE);
        fn_800E5CE4(4, 7, 2, TRUE);
        fn_800E5CE4(5, 0, 9, TRUE);
        fn_800E5CE4(5, 3, 7, TRUE);
        fn_800E5CE4(5, 5, 9, TRUE);
        fn_800E5CE4(5, 6, 10, TRUE);
        fn_800E5CE4(5, 7, 2, TRUE);
    }
    if (fn_80162A90(0x217) == 1) {
        fn_80162940(0x217, 2, TRUE);
        fn_800E5CE4(0, 2, 7, TRUE);
        fn_800E5CE4(1, 2, 7, TRUE);
        fn_800E5CE4(2, 2, 6, TRUE);
        fn_800E5CE4(3, 2, 7, TRUE);
        fn_800E5CE4(4, 2, 7, TRUE);
        fn_800E5CE4(5, 2, 7, TRUE);
        fn_800E5CE4(0, 1, 2, TRUE);
        fn_800E5CE4(1, 1, 2, TRUE);
        fn_800E5CE4(2, 1, 2, TRUE);
        fn_800E5CE4(3, 1, 2, TRUE);
        fn_800E5CE4(4, 1, 2, TRUE);
        fn_800E5CE4(5, 1, 2, TRUE);
        fn_800E5CE4(0, 0, 2, TRUE);
        fn_800E5CE4(0, 3, 2, TRUE);
        fn_800E5CE4(0, 4, 2, TRUE);
        fn_800E5CE4(0, 5, 2, TRUE);
        fn_800E5CE4(0, 6, 3, TRUE);
        fn_800E5CE4(0, 7, 3, TRUE);
        fn_800E5CE4(1, 0, 2, TRUE);
        fn_800E5CE4(1, 3, 2, TRUE);
        fn_800E5CE4(1, 4, 2, TRUE);
        fn_800E5CE4(1, 5, 2, TRUE);
        fn_800E5CE4(2, 3, 2, TRUE);
        fn_800E5CE4(2, 4, 2, TRUE);
        fn_800E5CE4(2, 5, 2, TRUE);
        fn_800E5CE4(2, 6, 3, TRUE);
        fn_800E5CE4(2, 7, 3, TRUE);
        fn_800E5CE4(3, 0, 2, TRUE);
        fn_800E5CE4(3, 3, 2, TRUE);
        fn_800E5CE4(3, 4, 2, TRUE);
        fn_800E5CE4(3, 5, 2, TRUE);
        fn_800E5CE4(3, 6, 3, TRUE);
        fn_800E5CE4(3, 7, 3, TRUE);
        fn_800E5CE4(4, 0, 2, TRUE);
        fn_800E5CE4(4, 3, 2, TRUE);
        fn_800E5CE4(4, 4, 2, TRUE);
        fn_800E5CE4(4, 5, 2, TRUE);
        fn_800E5CE4(4, 6, 3, TRUE);
        fn_800E5CE4(5, 0, 2, TRUE);
        fn_800E5CE4(5, 3, 2, TRUE);
        fn_800E5CE4(5, 5, 2, TRUE);
        fn_800E5CE4(5, 6, 3, TRUE);
    }
    if (fn_80162A90(0x218) == 1) {
        fn_80162940(0x218, 2, TRUE);
        fn_800E5CE4(0, 8, 7, TRUE);
        fn_800E5CE4(1, 8, 7, TRUE);
        fn_800E5CE4(2, 8, 7, TRUE);
        fn_800E5CE4(3, 8, 7, TRUE);
        fn_800E5CE4(4, 8, 13, TRUE);
        fn_800E5CE4(5, 8, 11, TRUE);
        fn_800E5CE4(0, 3, 15, TRUE);
        fn_800E5CE4(0, 4, 15, TRUE);
        fn_800E5CE4(1, 3, 15, TRUE);
        fn_800E5CE4(1, 4, 15, TRUE);
        fn_800E5CE4(2, 3, 15, TRUE);
        fn_800E5CE4(2, 4, 15, TRUE);
        fn_800E5CE4(3, 3, 15, TRUE);
        fn_800E5CE4(3, 4, 15, TRUE);
        fn_800E5CE4(4, 3, 15, TRUE);
        fn_800E5CE4(4, 4, 15, TRUE);
        fn_800E5CE4(5, 3, 15, TRUE);
    }
    if (fn_80162A90(0x219) == 1) {
        fn_80162940(0x219, 2, TRUE);
        fn_800E5CE4(0, 8, 6, TRUE);
        fn_800E5CE4(1, 8, 6, TRUE);
        fn_800E5CE4(2, 8, 6, TRUE);
        fn_800E5CE4(3, 8, 6, TRUE);
        fn_800E5CE4(4, 8, 12, TRUE);
        fn_800E5CE4(5, 8, 10, TRUE);
        fn_800E5CE4(0, 1, 3, TRUE);
        fn_800E5CE4(1, 1, 3, TRUE);
        fn_800E5CE4(2, 1, 3, TRUE);
        fn_800E5CE4(3, 1, 3, TRUE);
        fn_800E5CE4(4, 1, 3, TRUE);
        fn_800E5CE4(5, 1, 3, TRUE);
        fn_800E5CE4(0, 0, 3, TRUE);
        fn_800E5CE4(0, 3, 3, TRUE);
        fn_800E5CE4(0, 4, 3, TRUE);
        fn_800E5CE4(0, 5, 3, TRUE);
        fn_800E5CE4(0, 6, 4, TRUE);
        fn_800E5CE4(0, 7, 4, TRUE);
        fn_800E5CE4(1, 0, 3, TRUE);
        fn_800E5CE4(1, 3, 3, TRUE);
        fn_800E5CE4(1, 4, 3, TRUE);
        fn_800E5CE4(1, 5, 3, TRUE);
        fn_800E5CE4(2, 3, 3, TRUE);
        fn_800E5CE4(2, 4, 3, TRUE);
        fn_800E5CE4(2, 5, 3, TRUE);
        fn_800E5CE4(2, 6, 4, TRUE);
        fn_800E5CE4(2, 7, 4, TRUE);
        fn_800E5CE4(3, 0, 3, TRUE);
        fn_800E5CE4(3, 3, 3, TRUE);
        fn_800E5CE4(3, 4, 3, TRUE);
        fn_800E5CE4(3, 5, 3, TRUE);
        fn_800E5CE4(3, 6, 4, TRUE);
        fn_800E5CE4(3, 7, 4, TRUE);
        fn_800E5CE4(4, 0, 3, TRUE);
        fn_800E5CE4(4, 3, 3, TRUE);
        fn_800E5CE4(4, 4, 3, TRUE);
        fn_800E5CE4(4, 5, 3, TRUE);
        fn_800E5CE4(4, 6, 4, TRUE);
        fn_800E5CE4(5, 0, 3, TRUE);
        fn_800E5CE4(5, 3, 3, TRUE);
        fn_800E5CE4(5, 5, 3, TRUE);
        fn_800E5CE4(5, 6, 4, TRUE);
    }
    if (fn_80162A90(0x21A) == 1) {
        fn_80162940(0x21A, 2, TRUE);
        fn_800E5CE4(0, 8, 5, TRUE);
        fn_800E5CE4(1, 8, 5, TRUE);
        fn_800E5CE4(2, 8, 5, TRUE);
        fn_800E5CE4(3, 8, 5, TRUE);
        fn_800E5CE4(4, 8, 11, TRUE);
        fn_800E5CE4(5, 8, 9, TRUE);
        // Bug of the original: the row stays 0 where it should go from 0 to 5, so only the row 0 gets these items.
        fn_800E5CE4(0, 0, 16, TRUE);
        fn_800E5CE4(0, 3, 11, TRUE);
        fn_800E5CE4(0, 4, 11, TRUE);
        fn_800E5CE4(0, 0, 16, TRUE);
        fn_800E5CE4(0, 3, 11, TRUE);
        fn_800E5CE4(0, 4, 11, TRUE);
        fn_800E5CE4(0, 0, 13, TRUE);
        fn_800E5CE4(0, 3, 11, TRUE);
        fn_800E5CE4(0, 4, 11, TRUE);
        fn_800E5CE4(0, 0, 16, TRUE);
        fn_800E5CE4(0, 3, 11, TRUE);
        fn_800E5CE4(0, 4, 11, TRUE);
        fn_800E5CE4(0, 0, 16, TRUE);
        fn_800E5CE4(0, 3, 11, TRUE);
        fn_800E5CE4(0, 4, 11, TRUE);
        fn_800E5CE4(0, 0, 16, TRUE);
        fn_800E5CE4(0, 3, 11, TRUE);
    }
    if (fn_80162A90(0x21B) == 1) {
        fn_80162940(0x21B, 2, TRUE);
        fn_800E5CE4(0, 9, 13, TRUE);
        fn_800E5CE4(0, 0, 6, TRUE);
        fn_800E5CE4(0, 5, 6, TRUE);
        fn_800E5CE4(0, 6, 7, TRUE);
        fn_800E5CE4(0, 7, 7, TRUE);
        fn_800E5CE4(1, 0, 6, TRUE);
        fn_800E5CE4(1, 5, 6, TRUE);
        fn_800E5CE4(1, 6, 3, TRUE);
        fn_800E5CE4(2, 0, 3, TRUE);
        fn_800E5CE4(2, 5, 6, TRUE);
        fn_800E5CE4(2, 6, 7, TRUE);
        fn_800E5CE4(2, 7, 7, TRUE);
        fn_800E5CE4(3, 0, 6, TRUE);
        fn_800E5CE4(3, 5, 6, TRUE);
        fn_800E5CE4(3, 6, 7, TRUE);
        fn_800E5CE4(3, 7, 7, TRUE);
        fn_800E5CE4(4, 0, 6, TRUE);
        fn_800E5CE4(4, 5, 6, TRUE);
        fn_800E5CE4(4, 6, 7, TRUE);
        fn_800E5CE4(4, 8, 3, TRUE);
        fn_800E5CE4(5, 0, 6, TRUE);
        fn_800E5CE4(5, 5, 6, TRUE);
        fn_800E5CE4(5, 6, 7, TRUE);
        fn_800E5CE4(5, 8, 3, TRUE);
    }
    if (fn_80162A90(0x21C) == 1) {
        fn_80162940(0x21C, 2, TRUE);
        fn_800E5CE4(0, 9, 15, TRUE);
        fn_800E5CE4(0, 0, 10, TRUE);
        fn_800E5CE4(0, 5, 10, TRUE);
        fn_800E5CE4(0, 6, 11, TRUE);
        fn_800E5CE4(0, 7, 11, TRUE);
        fn_800E5CE4(1, 0, 10, TRUE);
        fn_800E5CE4(1, 5, 10, TRUE);
        fn_800E5CE4(2, 0, 7, TRUE);
        fn_800E5CE4(2, 5, 10, TRUE);
        fn_800E5CE4(2, 6, 11, TRUE);
        fn_800E5CE4(2, 7, 11, TRUE);
        fn_800E5CE4(3, 0, 10, TRUE);
        fn_800E5CE4(3, 5, 10, TRUE);
        fn_800E5CE4(3, 6, 11, TRUE);
        fn_800E5CE4(3, 7, 11, TRUE);
        fn_800E5CE4(4, 0, 10, TRUE);
        fn_800E5CE4(4, 5, 10, TRUE);
        fn_800E5CE4(4, 6, 11, TRUE);
        fn_800E5CE4(4, 7, 3, TRUE);
        fn_800E5CE4(5, 0, 10, TRUE);
        fn_800E5CE4(5, 5, 10, TRUE);
        fn_800E5CE4(5, 6, 11, TRUE);
        fn_800E5CE4(5, 7, 3, TRUE);
    }
    if (fn_80162A90(0x21D) == 1) {
        fn_80162940(0x21D, 2, TRUE);
        fn_800E5CE4(0, 9, 8, TRUE);
        fn_800E5CE4(0, 0, 7, TRUE);
        fn_800E5CE4(0, 5, 7, TRUE);
        fn_800E5CE4(0, 6, 8, TRUE);
        fn_800E5CE4(0, 7, 8, TRUE);
        fn_800E5CE4(1, 0, 7, TRUE);
        fn_800E5CE4(1, 5, 7, TRUE);
        fn_800E5CE4(1, 6, 4, TRUE);
        fn_800E5CE4(2, 0, 4, TRUE);
        fn_800E5CE4(2, 5, 7, TRUE);
        fn_800E5CE4(2, 6, 8, TRUE);
        fn_800E5CE4(2, 7, 8, TRUE);
        fn_800E5CE4(3, 0, 7, TRUE);
        fn_800E5CE4(3, 5, 7, TRUE);
        fn_800E5CE4(3, 6, 8, TRUE);
        fn_800E5CE4(3, 7, 8, TRUE);
        fn_800E5CE4(4, 0, 7, TRUE);
        fn_800E5CE4(4, 5, 7, TRUE);
        fn_800E5CE4(4, 6, 8, TRUE);
        fn_800E5CE4(4, 8, 4, TRUE);
        fn_800E5CE4(5, 0, 7, TRUE);
        fn_800E5CE4(5, 5, 7, TRUE);
        fn_800E5CE4(5, 6, 8, TRUE);
        fn_800E5CE4(5, 8, 4, TRUE);
    }
    if (fn_80162A90(0x21E) == 1) {
        fn_80162940(0x21E, 2, TRUE);
        fn_800E5CE4(0, 9, 16, TRUE);
        fn_800E5CE4(0, 0, 11, TRUE);
        fn_800E5CE4(0, 5, 11, TRUE);
        fn_800E5CE4(0, 6, 12, TRUE);
        fn_800E5CE4(0, 7, 12, TRUE);
        fn_800E5CE4(1, 0, 11, TRUE);
        fn_800E5CE4(1, 5, 11, TRUE);
        fn_800E5CE4(2, 0, 8, TRUE);
        fn_800E5CE4(2, 5, 11, TRUE);
        fn_800E5CE4(2, 6, 12, TRUE);
        fn_800E5CE4(2, 7, 12, TRUE);
        fn_800E5CE4(3, 0, 11, TRUE);
        fn_800E5CE4(3, 5, 11, TRUE);
        fn_800E5CE4(3, 6, 12, TRUE);
        fn_800E5CE4(3, 7, 12, TRUE);
        fn_800E5CE4(4, 0, 11, TRUE);
        fn_800E5CE4(4, 5, 11, TRUE);
        fn_800E5CE4(4, 6, 12, TRUE);
        fn_800E5CE4(4, 7, 4, TRUE);
        fn_800E5CE4(5, 0, 11, TRUE);
        fn_800E5CE4(5, 5, 11, TRUE);
        fn_800E5CE4(5, 6, 12, TRUE);
        fn_800E5CE4(5, 7, 4, TRUE);
    }
    if (fn_80162A90(0x21F) == 1) {
        fn_80162940(0x21F, 2, TRUE);
        fn_800E5CE4(0, 9, 14, TRUE);
    }
    if (fn_80162A90(0x220) == 1) {
        fn_80162940(0x220, 2, TRUE);
        fn_800E5CE4(0, 9, 12, TRUE);
    }
    if (fn_80162A90(0x221) == 1) {
        fn_80162940(0x221, 2, TRUE);
    }
    if (fn_80162A90(0x222) == 1) {
        fn_80162940(0x222, 2, TRUE);
    }
    if (fn_80162A90(0x223) == 1) {
        fn_80162940(0x223, 2, TRUE);
    }
    if (fn_80162A90(0x224) == 1) {
        fn_80162940(0x224, 2, TRUE);
    }
    if (fn_80162A90(0x225) == 1) {
        fn_80162940(0x225, 2, TRUE);
    }
    if (fn_80162A90(0x226) == 1) {
        fn_80162940(0x226, 2, TRUE);
    }
    if (fn_80162A90(0x227) == 1) {
        fn_80162940(0x227, 2, TRUE);
    }
    if (fn_80162A90(0x228) == 1) {
        fn_80162940(0x228, 2, TRUE);
    }
    if (fn_80162A90(0x229) == 1) {
        fn_80162940(0x229, 2, TRUE);
    }
    if (fn_80162A90(0x22A) == 1) {
        fn_80162940(0x22A, 2, TRUE);
    }
    if (fn_80162A90(0x22B) == 1) {
        fn_80162940(0x22B, 2, TRUE);
        fn_80162940(0x6B, 1, TRUE);
        fn_80162940(0x6C, 1, TRUE);
        fn_80162940(0x6E, 1, TRUE);
        fn_80162940(0x71, 1, TRUE);
        fn_80162940(0x72, 1, TRUE);
        fn_80162940(0x74, 1, TRUE);
        fn_80162940(0x75, 1, TRUE);
    }
    if (fn_80162A90(0x22C) == 1) {
        fn_80162940(0x22C, 2, TRUE);
        fn_80162940(0x60, 1, TRUE);
        fn_80162940(0x61, 1, TRUE);
        fn_80162940(0x63, 1, TRUE);
        fn_80162940(0x65, 1, TRUE);
        fn_80162940(0x66, 1, TRUE);
    }
    if (fn_80162A90(0x22D) == 1) {
        fn_80162940(0x22D, 2, TRUE);
        fn_80162940(0x53, 1, TRUE);
        fn_80162940(0x58, 1, TRUE);
        fn_80162940(0x59, 1, TRUE);
        fn_80162940(0x5A, 1, TRUE);
        fn_80162940(0x5B, 1, TRUE);
    }
    if (fn_80162A90(0x22E) == 1) {
        fn_80162940(0x22E, 2, TRUE);
    }
    if (fn_80162A90(0x22F) == 1) {
        fn_80162940(0x22F, 2, TRUE);
        fn_80162940(0x83, 1, TRUE);
    }
    if (fn_80162A90(0x230) == 1) {
        fn_80162940(0x230, 2, TRUE);
        fn_80162940(0x55, 1, TRUE);
    }
    if (fn_80162A90(0x231) == 1) {
        fn_80162940(0x231, 2, TRUE);
        fn_80162940(0x56, 1, TRUE);
    }
    if (fn_80162A90(0x232) == 1) {
        fn_80162940(0x232, 2, TRUE);
        fn_80162940(0x68, 1, TRUE);
        fn_80162940(0x69, 1, TRUE);
        fn_80162940(0x6A, 1, TRUE);
        fn_80162940(0x6D, 1, TRUE);
        fn_80162940(0x6F, 1, TRUE);
        fn_80162940(0x70, 1, TRUE);
        fn_80162940(0x73, 1, TRUE);
    }
    if (fn_80162A90(0x233) == 1) {
        fn_80162940(0x233, 2, TRUE);
        fn_80162940(0x5C, 1, TRUE);
        fn_80162940(0x5D, 1, TRUE);
        fn_80162940(0x5E, 1, TRUE);
        fn_80162940(0x5F, 1, TRUE);
        fn_80162940(0x62, 1, TRUE);
        fn_80162940(0x64, 1, TRUE);
        fn_80162940(0x67, 1, TRUE);
        fn_80162940(0x84, 1, TRUE);
    }
    if (fn_80162A90(0x234) == 1) {
        fn_80162940(0x234, 2, TRUE);
        fn_80162940(0x54, 1, TRUE);
    }
    if (fn_80162A90(0x235) == 1) {
        fn_80162940(0x235, 2, TRUE);
        fn_80162940(0x57, 1, TRUE);
    }
    if (fn_80162A90(0x236) == 1) {
        fn_80162940(0x236, 2, TRUE);
    }
    if (fn_80162A90(0x237) == 1) {
        fn_80162940(0x237, 2, TRUE);
    }
    if (fn_80162A90(0x238) == 1) {
        fn_80162940(0x238, 2, TRUE);
    }
    if (fn_80162A90(0x239) == 1) {
        fn_80162940(0x239, 2, TRUE);
    }
    if (fn_80162A90(0x23A) == 1) {
        fn_80162940(0x23A, 2, TRUE);
    }
    if (fn_80162A90(0x23B) == 1) {
        fn_80162940(0x23B, 2, TRUE);
    }
    if (fn_80162A90(0x23C) == 1) {
        fn_80162940(0x23C, 2, TRUE);
    }
    if (fn_80162A90(0x23D) == 1) {
        fn_80162940(0x23D, 2, TRUE);
    }
    if (fn_80162A90(0x23E) == 1) {
        fn_80162940(0x23E, 2, TRUE);
    }
    if (fn_80162A90(0x23F) == 1) {
        fn_80162940(0x23F, 2, TRUE);
    }
    if (fn_80162A90(0x240) == 1) {
        fn_80162940(0x240, 2, TRUE);
    }
    if (fn_80162A90(0x241) == 1) {
        fn_80162940(0x241, 2, TRUE);
    }
    if (fn_80162A90(0x242) == 1) {
        fn_80162940(0x242, 2, TRUE);
    }
    if (fn_80162A90(0x243) == 1) {
        fn_80162940(0x243, 2, TRUE);
    }
    if (fn_80162A90(0x244) == 1) {
        fn_80162940(0x244, 2, TRUE);
    }
    if (fn_80162A90(0x245) == 1) {
        fn_80162940(0x245, 2, TRUE);
    }
    if (fn_80162A90(0x246) == 1) {
        fn_80162940(0x246, 2, TRUE);
    }
    if (fn_80162A90(0x247) == 1) {
        fn_80162940(0x247, 2, TRUE);
    }
    if (fn_80162A90(0x248) == 1) {
        fn_80162940(0x248, 2, TRUE);
    }
}

// TODO Returns the message for the next variable of 0x24B to 0x250 that is at 1, which fn_80133B84 sets when places
// open, and sets it to 2. Returns 0 when there is none.
u32 fn_8013A51C() {
    if (fn_80162A90(0x24B) == 1) {
        fn_80162940(0x24B, 2, TRUE);
        fn_8015C308(0xE, fn_802502F4(0x29C8));
        return 0x4607;
    }
    if (fn_80162A90(0x24C) == 1) {
        fn_80162940(0x24C, 2, TRUE);
        fn_8015C308(0xE, fn_802502F4(0x29C9));
        fn_8015C308(0xF, fn_802502F4(0x29CA));
        return 0x4608;
    }
    if (fn_80162A90(0x24D) == 1) {
        fn_80162940(0x24D, 2, TRUE);
        fn_8015C308(0xE, fn_802502F4(0x29CB));
        return 0x4607;
    }
    if (fn_80162A90(0x24E) == 1) {
        fn_80162940(0x24E, 2, TRUE);
        fn_8015C308(0xE, fn_802502F4(0x29CC));
        fn_8015C308(0xF, fn_802502F4(0x29CD));
        return 0x4608;
    }
    if (fn_80162A90(0x24F) == 1) {
        fn_80162940(0x24F, 2, TRUE);
        fn_8015C308(0xE, fn_802502F4(0x29CE));
        return 0x4607;
    }
    if (fn_80162A90(0x250) == 1) {
        fn_80162940(0x250, 2, TRUE);
        fn_8015C308(0xE, fn_802502F4(0x29CF));
        return 0x4607;
    }
    return 0;
}

// TODO Unlocks the records of all the events whose variable is at 1, and sets it to 2. Returns whether it unlocked one.
BOOL fn_8013A6CC() {
    const u16 variables[40] = {
        0x1BE, 0x1C0, 0x1C2, 0x1C4, 0x1C6, 0x1C8, 0x1CA, 0x1CC, 0x1CE, 0x1D0, 0x1D2, 0x1D4, 0x1D6, 0x1D8, 0x1DA, 0x1DC,
        0x1DE, 0x1E0, 0x1E2, 0x1E4, 0x1E6, 0x1E8, 0x1EA, 0x1EC, 0x1EE, 0x1F0, 0x1F2, 0x1F4, 0x1F6, 0x1F8, 0x1FA,
    };
    BOOL isUnlocked = FALSE;
    for (u8 i = 1; i < ARRAY_LENGTH(variables); i++) {
        if (!variables[i - 1]) {
            break;
        }
        if (fn_80162A90(variables[i - 1]) == 1) {
            if (fn_801371A8(i)) {
                isUnlocked = TRUE;
            }
            fn_80162940(variables[i - 1], 2, TRUE);
        }
    }
    const u16 lastVariables[5] = {0x283, 0x284, 0x285, 0x286, 0x287};
    for (u8 i = 0; i < ARRAY_LENGTH(lastVariables); i++) {
        u16 variable = lastVariables[i];
        if (fn_80162A90(variable) == 1) {
            if (fn_801371A8((u8)(i + 50))) {
                isUnlocked = TRUE;
            }
            fn_80162940(variable, 2, TRUE);
        }
    }
    return isUnlocked;
}

/* 0x8041D0FC */ static u16 lbl_8041D0FC[5] = {0x283, 0x284, 0x285, 0x286, 0x287};
/* 0x8041D108 */ static u16 lbl_8041D108[5] = {0x288, 0x289, 0x28A, 0x28B, 0x28C};
/* 0x8063D56C */ static u8 lbl_8063D56C[5] = {50, 51, 52, 53, 54};

// TODO Starts one of the events 50 to 54 the first time, and returns whether it did. The records are unlocked now when
// the variable 9 is set, and later by fn_8013A6CC otherwise.
BOOL fn_8013A818(u8 index) {
    BOOL isNew = FALSE;
    if (!fn_80162A90(9)) {
        if (!fn_80162A90(lbl_8041D0FC[index])) {
            fn_80162940(lbl_8041D0FC[index], 1, TRUE);
            fn_80162940(lbl_8041D108[index], 1, TRUE);
            isNew = TRUE;
        }
    } else if (!fn_80162A90(lbl_8041D0FC[index])) {
        fn_80162940(lbl_8041D0FC[index], 2, TRUE);
        fn_80162940(lbl_8041D108[index], 1, TRUE);
        fn_801371A8(lbl_8063D56C[index]);
        isNew = TRUE;
    }
    return isNew;
}
