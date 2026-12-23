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
    for (u16 i = 0; i < 16; i++) {
        lbl_8063D568->_00[i] = NULL;
        lbl_8063D568->_40[i] = -1;
        lbl_8063D568->_74[i] = 0;
    }
}

// TODO Opens the screen that lists the values of a team, or an empty list for mode 0.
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

// TODO Draws the pointers while the screen waits for a button.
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
                fn_8015C308(0x51, lbl_8063D568->_64->_00010);
            }
            fn_80253EB4(handle, element, 2, 0x2E0C);
            break;
        case 0x10: fn_80253EB4(handle, element, 1, 0); break;
    }
    if (lbl_8063D568->_86 != lbl_8063D568->_88 && lbl_8063D568->_8c == fn_80253DE0(handle)) {
        lbl_8063D568->_86 = lbl_8063D568->_88;
    }
}

// TODO Lines of the list: the name of a value, then the value.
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

// TODO Pointer texture of the close button.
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

// TODO Chooses the lines of the list: the first value of the team, then the others that are not zero.
void fn_80132D6C() {
    switch (lbl_8063D568->_6c) {
        case 0:
            for (u16 i = 0; i < 13; i++) {
                lbl_8063D568->_94[i] = 0xFFFF;
            }
            lbl_8063D568->_ae = 0;
            break;
        case 1: {
            Unk80058EA0 *team = lbl_8063D568->_68;
            for (u16 i = 0; i < 13; i++) {
                lbl_8063D568->_94[i] = 0xFFFF;
            }
            lbl_8063D568->_ae = 0;
            for (u16 i = 0; i < 13; i++) {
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

// TODO Fills arg0 with the rows of the table lbl_8063CE34._70 that belong to a group. Returns their number, and in the
// second byte the number of those whose variable has reached 1, or 2 for the kind 0x83.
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
