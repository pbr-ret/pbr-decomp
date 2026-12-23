#include ".unsorted/8006A878.hpp"

#include ".unsorted/800559D4.hpp"
#include ".unsorted/800598F8.hpp"
#include ".unsorted/8005A588.hpp"
#include ".unsorted/8005CEAC.hpp"
#include ".unsorted/8011C954.hpp"
#include ".unsorted/8011C974.hpp"
#include ".unsorted/80158E50.hpp"
#include ".unsorted/80249D38.hpp"
#include ".unsorted/80250F18.hpp"
#include ".unsorted/8038F1CC.hpp"
#include "ds/pokemon.hpp"

#include "common.hpp"

// The texts of the elements, one buffer for each.
/* 0x804799C0 */ static u16 lbl_804799C0[40];
/* 0x80479A10 */ static u16 lbl_80479A10[40];
/* 0x80479A60 */ static u16 lbl_80479A60[40];
/* 0x80479AB0 */ static u16 lbl_80479AB0[40];
/* 0x80479B00 */ static u16 lbl_80479B00[40];
/* 0x80479B50 */ static u16 lbl_80479B50[40];
/* 0x80479BA0 */ static u16 lbl_80479BA0[40];
/* 0x80479BF0 */ static u16 lbl_80479BF0[40];
/* 0x80479C40 */ static u16 lbl_80479C40[40];
/* 0x80479C90 */ static u16 lbl_80479C90[40];
/* 0x80479CE0 */ static u16 lbl_80479CE0[40];
/* 0x80479D30 */ static u16 lbl_80479D30[40];
/* 0x80479D80 */ static u16 lbl_80479D80[40];
/* 0x80479DD0 */ static u16 lbl_80479DD0[40];
/* 0x80479E20 */ static u16 lbl_80479E20[40];
/* 0x80479E70 */ static u16 lbl_80479E70[40];
/* 0x80479EC0 */ static u16 lbl_80479EC0[40];

// TODO Name: second callback of lbl_8040B768[0].
void fn_8006A878(s16 handle, Unk8025402C *element) {
    int id;
    fn_80253E8C(handle, element, 3, &id);
    void *value;
    Unk80250F18_88 *text;
    switch (id) {
        case 6:
            fn_80253E8C(handle, element, 5, &value);
            text = static_cast<Unk80250F18_88 *>(value);
            text->_0 = lbl_804799C0;
            fn_802503D8(0x2EC5, lbl_804799C0);
            text->_4.r = element->_2;
            text->_4.g = element->_3;
            text->_4.b = element->_4;
            text->_4.a = element->_5;
            text->_9 = 0x84;
            fn_80253EB4(handle, element, 2, -2);
            break;
        case 8:
            fn_80253E8C(handle, element, 5, &value);
            text = static_cast<Unk80250F18_88 *>(value);
            text->_0 = lbl_80479A10;
            fn_802503D8(0x2EC6, lbl_80479A10);
            text->_4.r = element->_2;
            text->_4.g = element->_3;
            text->_4.b = element->_4;
            text->_4.a = element->_5;
            text->_9 = 0x84;
            fn_80253EB4(handle, element, 2, -2);
            break;
        case 10:
            fn_80253E8C(handle, element, 5, &value);
            text = static_cast<Unk80250F18_88 *>(value);
            text->_0 = lbl_80479A60;
            fn_802503D8(0x2EC7, lbl_80479A60);
            text->_4.r = element->_2;
            text->_4.g = element->_3;
            text->_4.b = element->_4;
            text->_4.a = element->_5;
            text->_9 = 0x84;
            fn_80253EB4(handle, element, 2, -2);
            break;
        case 11:
            if (lbl_80478408._064[0] == 0) {
                fn_80253EB4(handle, element, 1, 0);
            } else if (lbl_80478408._064[8] == 1) {
                fn_80253EB4(handle, element, 1, 0);
            } else {
                fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(26)));
            }
            break;
        case 12: fn_80253EB4(handle, element, 1, 0); break;
        case 5:
        case 7:
        case 9:  break;
    }
}

// TODO Name: second callback of lbl_8040B768[1], the moves of the Pokemon lbl_80478408._064[0].
void fn_8006AAB4(s16 handle, Unk8025402C *element) {
    int id;
    fn_80253E8C(handle, element, 3, &id);
    void *value;
    Unk80250F18_88 *text;
    switch (id) {
        case 5:
            if (Pokemon_GetValue(lbl_80478408._004[0][lbl_80478408._064[0]], MON_DATA_MOVE1, NULL) == 0) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
        case 9:
            if (Pokemon_GetValue(lbl_80478408._004[0][lbl_80478408._064[0]], MON_DATA_MOVE2, NULL) == 0) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
        case 13:
            if (Pokemon_GetValue(lbl_80478408._004[0][lbl_80478408._064[0]], MON_DATA_MOVE3, NULL) == 0) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
        case 17:
            if (Pokemon_GetValue(lbl_80478408._004[0][lbl_80478408._064[0]], MON_DATA_MOVE4, NULL) == 0) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
        case 6:
            if (Pokemon_GetValue(lbl_80478408._004[0][lbl_80478408._064[0]], MON_DATA_MOVE1, NULL) != 0) {
                fn_80253E8C(handle, element, 5, &value);
                text = static_cast<Unk80250F18_88 *>(value);
                text->_0 = lbl_80479AB0;
                fn_802503D8(lbl_8063CE34.moveData.fn_80392D40(
                                Pokemon_GetValue(lbl_80478408._004[0][lbl_80478408._064[0]], MON_DATA_MOVE1, NULL)),
                            text->_0);
                text->_4.r = element->_2;
                text->_4.g = element->_3;
                text->_4.b = element->_4;
                text->_4.a = element->_5;
                text->_9 = 4;
                fn_80253EB4(handle, element, 2, -2);
            }
            break;
        case 10:
            if (Pokemon_GetValue(lbl_80478408._004[0][lbl_80478408._064[0]], MON_DATA_MOVE2, NULL) != 0) {
                fn_80253E8C(handle, element, 5, &value);
                text = static_cast<Unk80250F18_88 *>(value);
                text->_0 = lbl_80479B00;
                fn_802503D8(lbl_8063CE34.moveData.fn_80392D40(
                                Pokemon_GetValue(lbl_80478408._004[0][lbl_80478408._064[0]], MON_DATA_MOVE2, NULL)),
                            text->_0);
                text->_4.r = element->_2;
                text->_4.g = element->_3;
                text->_4.b = element->_4;
                text->_4.a = element->_5;
                text->_9 = 4;
                fn_80253EB4(handle, element, 2, -2);
            }
            break;
        case 14:
            if (Pokemon_GetValue(lbl_80478408._004[0][lbl_80478408._064[0]], MON_DATA_MOVE3, NULL) != 0) {
                fn_80253E8C(handle, element, 5, &value);
                text = static_cast<Unk80250F18_88 *>(value);
                text->_0 = lbl_80479B50;
                fn_802503D8(lbl_8063CE34.moveData.fn_80392D40(
                                Pokemon_GetValue(lbl_80478408._004[0][lbl_80478408._064[0]], MON_DATA_MOVE3, NULL)),
                            text->_0);
                text->_4.r = element->_2;
                text->_4.g = element->_3;
                text->_4.b = element->_4;
                text->_4.a = element->_5;
                text->_9 = 4;
                fn_80253EB4(handle, element, 2, -2);
            }
            break;
        case 18:
            if (Pokemon_GetValue(lbl_80478408._004[0][lbl_80478408._064[0]], MON_DATA_MOVE4, NULL) != 0) {
                fn_80253E8C(handle, element, 5, &value);
                text = static_cast<Unk80250F18_88 *>(value);
                text->_0 = lbl_80479BA0;
                fn_802503D8(lbl_8063CE34.moveData.fn_80392D40(
                                Pokemon_GetValue(lbl_80478408._004[0][lbl_80478408._064[0]], MON_DATA_MOVE4, NULL)),
                            text->_0);
                text->_4.r = element->_2;
                text->_4.g = element->_3;
                text->_4.b = element->_4;
                text->_4.a = element->_5;
                text->_9 = 4;
                fn_80253EB4(handle, element, 2, -2);
            }
            break;
        case 8:
            if (Pokemon_GetValue(lbl_80478408._004[0][lbl_80478408._064[0]], MON_DATA_MOVE1, NULL) != 0) {
                fn_80253E8C(handle, element, 5, &value);
                text = static_cast<Unk80250F18_88 *>(value);
                text->_0 = lbl_80479BF0;
                fn_8015C308(23,
                            reinterpret_cast<const void *>(
                                Pokemon_GetValue(lbl_80478408._004[0][lbl_80478408._064[0]], MON_DATA_MOVE1_PP, NULL)));
                fn_8015C308(
                    24,
                    reinterpret_cast<const void *>(
                        Pokemon_GetValue(lbl_80478408._004[0][lbl_80478408._064[0]], MON_DATA_MOVE1_MAX_PP, NULL)));
                fn_802503D8(0x2EC9, lbl_80479BF0);
                text->_4.r = element->_2;
                text->_4.g = element->_3;
                text->_4.b = element->_4;
                text->_4.a = element->_5;
                text->_9 = 4;
                text->_A = 1;
                fn_80253EB4(handle, element, 2, -2);
            }
            break;
        case 12:
            if (Pokemon_GetValue(lbl_80478408._004[0][lbl_80478408._064[0]], MON_DATA_MOVE2, NULL) != 0) {
                fn_80253E8C(handle, element, 5, &value);
                text = static_cast<Unk80250F18_88 *>(value);
                text->_0 = lbl_80479C40;
                fn_8015C308(23,
                            reinterpret_cast<const void *>(
                                Pokemon_GetValue(lbl_80478408._004[0][lbl_80478408._064[0]], MON_DATA_MOVE2_PP, NULL)));
                fn_8015C308(
                    24,
                    reinterpret_cast<const void *>(
                        Pokemon_GetValue(lbl_80478408._004[0][lbl_80478408._064[0]], MON_DATA_MOVE2_MAX_PP, NULL)));
                fn_802503D8(0x2EC9, lbl_80479C40);
                text->_4.r = element->_2;
                text->_4.g = element->_3;
                text->_4.b = element->_4;
                text->_4.a = element->_5;
                text->_9 = 4;
                text->_A = 1;
                fn_80253EB4(handle, element, 2, -2);
            }
            break;
        case 16:
            if (Pokemon_GetValue(lbl_80478408._004[0][lbl_80478408._064[0]], MON_DATA_MOVE3, NULL) != 0) {
                fn_80253E8C(handle, element, 5, &value);
                text = static_cast<Unk80250F18_88 *>(value);
                text->_0 = lbl_80479C90;
                fn_8015C308(23,
                            reinterpret_cast<const void *>(
                                Pokemon_GetValue(lbl_80478408._004[0][lbl_80478408._064[0]], MON_DATA_MOVE3_PP, NULL)));
                fn_8015C308(
                    24,
                    reinterpret_cast<const void *>(
                        Pokemon_GetValue(lbl_80478408._004[0][lbl_80478408._064[0]], MON_DATA_MOVE3_MAX_PP, NULL)));
                fn_802503D8(0x2EC9, lbl_80479C90);
                text->_4.r = element->_2;
                text->_4.g = element->_3;
                text->_4.b = element->_4;
                text->_4.a = element->_5;
                text->_9 = 4;
                text->_A = 1;
                fn_80253EB4(handle, element, 2, -2);
            }
            break;
        case 20:
            if (Pokemon_GetValue(lbl_80478408._004[0][lbl_80478408._064[0]], MON_DATA_MOVE4, NULL) != 0) {
                fn_80253E8C(handle, element, 5, &value);
                text = static_cast<Unk80250F18_88 *>(value);
                text->_0 = lbl_80479CE0;
                fn_8015C308(23,
                            reinterpret_cast<const void *>(
                                Pokemon_GetValue(lbl_80478408._004[0][lbl_80478408._064[0]], MON_DATA_MOVE4_PP, NULL)));
                fn_8015C308(
                    24,
                    reinterpret_cast<const void *>(
                        Pokemon_GetValue(lbl_80478408._004[0][lbl_80478408._064[0]], MON_DATA_MOVE4_MAX_PP, NULL)));
                fn_802503D8(0x2EC9, lbl_80479CE0);
                text->_4.r = element->_2;
                text->_4.g = element->_3;
                text->_4.b = element->_4;
                text->_4.a = element->_5;
                text->_9 = 4;
                text->_A = 1;
                fn_80253EB4(handle, element, 2, -2);
            }
            break;
        case 7:
            if (Pokemon_GetValue(lbl_80478408._004[0][lbl_80478408._064[0]], MON_DATA_MOVE1, NULL) != 0) {
                fn_80253EB4(handle,
                            element,
                            1,
                            reinterpret_cast<u32>(fn_8005A9F8(lbl_8041BFE0[lbl_8063CE34.moveData.fn_80392BD4(
                                Pokemon_GetValue(lbl_80478408._004[0][lbl_80478408._064[0]], MON_DATA_MOVE1, NULL))])));
            } else {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 11:
            if (Pokemon_GetValue(lbl_80478408._004[0][lbl_80478408._064[0]], MON_DATA_MOVE2, NULL) != 0) {
                fn_80253EB4(handle,
                            element,
                            1,
                            reinterpret_cast<u32>(fn_8005A9F8(lbl_8041BFE0[lbl_8063CE34.moveData.fn_80392BD4(
                                Pokemon_GetValue(lbl_80478408._004[0][lbl_80478408._064[0]], MON_DATA_MOVE2, NULL))])));
            } else {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 15:
            if (Pokemon_GetValue(lbl_80478408._004[0][lbl_80478408._064[0]], MON_DATA_MOVE3, NULL) != 0) {
                fn_80253EB4(handle,
                            element,
                            1,
                            reinterpret_cast<u32>(fn_8005A9F8(lbl_8041BFE0[lbl_8063CE34.moveData.fn_80392BD4(
                                Pokemon_GetValue(lbl_80478408._004[0][lbl_80478408._064[0]], MON_DATA_MOVE3, NULL))])));
            } else {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 19:
            if (Pokemon_GetValue(lbl_80478408._004[0][lbl_80478408._064[0]], MON_DATA_MOVE4, NULL) != 0) {
                fn_80253EB4(handle,
                            element,
                            1,
                            reinterpret_cast<u32>(fn_8005A9F8(lbl_8041BFE0[lbl_8063CE34.moveData.fn_80392BD4(
                                Pokemon_GetValue(lbl_80478408._004[0][lbl_80478408._064[0]], MON_DATA_MOVE4, NULL))])));
            } else {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 21: fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(26))); break;
    }
}

// TODO Name: second callback of lbl_8040B768[2], the targets; the bits of lbl_80478408._064[31] tell which ones are
// allowed.
void fn_8006B5F0(s16 handle, Unk8025402C *element) {
    int id;
    fn_80253E8C(handle, element, 3, &id);
    void *value;
    Unk80250F18_88 *text;
    s16 length;
    switch (id) {
        case 5:
            if (!(lbl_80478408._064[31] & (1 << 0))) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            } else if (!(lbl_80478408._064[31] & ((1 << 4) | (1 << 5)))) {
                if (!fn_80056C4C(lbl_80478408._004[0][0]) ||
                    Pokemon_GetValue(lbl_80478408._004[0][0], MON_DATA_HP, NULL) == 0) {
                    element->_2 >>= 2;
                    element->_3 >>= 2;
                    element->_4 >>= 2;
                }
            }
            break;
        case 9:
            if (!(lbl_80478408._064[31] & (1 << 2))) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            } else if (!(lbl_80478408._064[31] & ((1 << 5) | (1 << 6)))) {
                if (!fn_80056C4C(lbl_80478408._004[0][1]) ||
                    Pokemon_GetValue(lbl_80478408._004[0][1], MON_DATA_HP, NULL) == 0) {
                    element->_2 >>= 2;
                    element->_3 >>= 2;
                    element->_4 >>= 2;
                }
            }
            break;
        case 14:
            if (!(lbl_80478408._064[31] & (1 << 1))) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            } else if (!(lbl_80478408._064[31] & ((1 << 4) | (1 << 7)))) {
                if (!fn_80056C4C(lbl_80478408._004[1][0]) ||
                    Pokemon_GetValue(lbl_80478408._004[1][0], MON_DATA_HP, NULL) == 0) {
                    element->_2 >>= 2;
                    element->_3 >>= 2;
                    element->_4 >>= 2;
                }
            }
            break;
        case 17:
            if (!(lbl_80478408._064[31] & (1 << 3))) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            } else if (!(lbl_80478408._064[31] & ((1 << 6) | (1 << 7)))) {
                if (!fn_80056C4C(lbl_80478408._004[1][1]) ||
                    Pokemon_GetValue(lbl_80478408._004[1][1], MON_DATA_HP, NULL) == 0) {
                    element->_2 >>= 2;
                    element->_3 >>= 2;
                    element->_4 >>= 2;
                }
            }
            break;
        case 6:
            if ((lbl_80478408._064[31] & (1 << 0)) && fn_80056C4C(lbl_80478408._004[0][0]) &&
                Pokemon_GetValue(lbl_80478408._004[0][0], MON_DATA_HP, NULL) != 0) {
                fn_80253E8C(handle, element, 5, &value);
                text = static_cast<Unk80250F18_88 *>(value);
                text->_0 = lbl_80479D30;
                fn_8015C308(21, fn_800569EC(lbl_80478408._004[0][0]));
                length = fn_802503D8(0x2EC2, lbl_80479D30);
                fn_802503D8(fn_8006E310(fn_80056B18(lbl_80478408._004[0][0])),
                            &lbl_80479D30[static_cast<s16>(length - 1)]);
                text->_4.r = element->_2;
                text->_4.g = element->_3;
                text->_4.b = element->_4;
                text->_4.a = element->_5;
                text->_9 = 0x84;
                fn_80253EB4(handle, element, 2, -2);
            }
            break;
        case 10:
            if ((lbl_80478408._064[31] & (1 << 2)) && fn_80056C4C(lbl_80478408._004[0][1]) &&
                Pokemon_GetValue(lbl_80478408._004[0][1], MON_DATA_HP, NULL) != 0) {
                fn_80253E8C(handle, element, 5, &value);
                text = static_cast<Unk80250F18_88 *>(value);
                text->_0 = lbl_80479D80;
                fn_8015C308(21, fn_800569EC(lbl_80478408._004[0][1]));
                length = fn_802503D8(0x2EC2, lbl_80479D80);
                fn_802503D8(fn_8006E310(fn_80056B18(lbl_80478408._004[0][1])),
                            &lbl_80479D80[static_cast<s16>(length - 1)]);
                text->_4.r = element->_2;
                text->_4.g = element->_3;
                text->_4.b = element->_4;
                text->_4.a = element->_5;
                text->_9 = 0x84;
                fn_80253EB4(handle, element, 2, -2);
            }
            break;
        case 15:
            if ((lbl_80478408._064[31] & (1 << 1)) && fn_80056C4C(lbl_80478408._004[1][0]) &&
                Pokemon_GetValue(lbl_80478408._004[1][0], MON_DATA_HP, NULL) != 0) {
                fn_80253E8C(handle, element, 5, &value);
                text = static_cast<Unk80250F18_88 *>(value);
                text->_0 = lbl_80479DD0;
                fn_8015C308(21, fn_800569EC(lbl_80478408._004[1][0]));
                length = fn_802503D8(0x2EC2, lbl_80479DD0);
                fn_802503D8(fn_8006E310(fn_80056B18(lbl_80478408._004[1][0])),
                            &lbl_80479DD0[static_cast<s16>(length - 1)]);
                text->_4.r = element->_2;
                text->_4.g = element->_3;
                text->_4.b = element->_4;
                text->_4.a = element->_5;
                text->_9 = 0x84;
                fn_80253EB4(handle, element, 2, -2);
            }
            break;
        case 18:
            if ((lbl_80478408._064[31] & (1 << 3)) && fn_80056C4C(lbl_80478408._004[1][1]) &&
                Pokemon_GetValue(lbl_80478408._004[1][1], MON_DATA_HP, NULL) != 0) {
                fn_80253E8C(handle, element, 5, &value);
                text = static_cast<Unk80250F18_88 *>(value);
                text->_0 = lbl_80479E20;
                fn_8015C308(21, fn_800569EC(lbl_80478408._004[1][1]));
                length = fn_802503D8(0x2EC2, lbl_80479E20);
                fn_802503D8(fn_8006E310(fn_80056B18(lbl_80478408._004[1][1])),
                            &lbl_80479E20[static_cast<s16>(length - 1)]);
                text->_4.r = element->_2;
                text->_4.g = element->_3;
                text->_4.b = element->_4;
                text->_4.a = element->_5;
                text->_9 = 0x84;
                fn_80253EB4(handle, element, 2, -2);
            }
            break;
        case 21: fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(26))); break;
    }
}

// TODO Name: first callback of lbl_8040B768[3]; fn_80069130 also calls it.
void fn_8006BC5C(s16 handle) {
    switch (lbl_80478408._064[3]) {
        case 4:     fn_80253E10(handle, 4, 130.0f); break;
        case 5:
        case 6:
        case 7:     fn_80253E10(handle, 4, -110.0f); break;
        case 0x800: fn_80253E10(handle, 4, -228.0f); break;
        default:    fn_80253E10(handle, 4, 0.0f); break;
    }
}

// TODO Name: second callback of lbl_8040B768[3], the message for lbl_80478408._064[3].
void fn_8006BCBC(s16 handle, Unk8025402C *element) {
    int id;
    fn_80253E8C(handle, element, 3, &id);
    u32 message;
    switch (id) {
        case 1:
            element->_2 = 255;
            element->_3 = 255;
            element->_4 = 255;
            message = 0;
            switch (lbl_80478408._064[3]) {
                case 0:
                    message = 0x2ECB;
                    fn_8015C308(21, fn_800569EC(lbl_80478408._004[0][0]));
                    break;
                case 1:
                    message = 0x2ECC;
                    fn_8015C308(22, fn_802502F4(lbl_80478408._064[4]));
                    break;
                case 2:
                    message = 0x2ECB;
                    fn_8015C308(21, fn_800569EC(lbl_80478408._004[0][1]));
                    break;
                case 3:
                    message = 0x2ECC;
                    fn_8015C308(22, fn_802502F4(lbl_80478408._064[4]));
                    break;
                case 4:     message = 0xE9E; break;
                case 5:     message = 0xEA2; break;
                case 6:     message = 0xEAB; break;
                case 7:     message = 0xEAC; break;
                case 8:     message = 0x2ED8; break;
                case 0x800: message = 0x46BB; break;
            }
            fn_80253EB4(handle, element, 2, message);
            break;
    }
}

// TODO Name: third callback of lbl_8040B768[0].
void fn_8006BE3C(s16 handle, Unk802540F8 *element) {
    int id;
    fn_80253EDC(handle, element, 3, &id);
    Unk80058FD4 quad;
    switch (id) {
        case 0:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(1, &quad);
            break;
        case 1:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(2, &quad);
            break;
        case 2:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(3, &quad);
            break;
        case 3:
            if (lbl_80478408._064[0] != 0 && lbl_80478408._064[8] != 1) {
                fn_80253EDC(handle, element, 6, &quad);
                fn_80059A3C(4, &quad);
            }
            break;
        case 4: break;
    }
}

// TODO Name: third callback of lbl_8040B768[1].
void fn_8006BF58(s16 handle, Unk802540F8 *element) {
    int id;
    fn_80253EDC(handle, element, 3, &id);
    Unk80058FD4 quad;
    switch (id) {
        case 0:
            if (Pokemon_GetValue(lbl_80478408._004[0][lbl_80478408._064[0]], MON_DATA_MOVE1, NULL) != 0) {
                fn_80253EDC(handle, element, 6, &quad);
                fn_80059A3C(1, &quad);
            }
            break;
        case 1:
            if (Pokemon_GetValue(lbl_80478408._004[0][lbl_80478408._064[0]], MON_DATA_MOVE2, NULL) != 0) {
                fn_80253EDC(handle, element, 6, &quad);
                fn_80059A3C(2, &quad);
            }
            break;
        case 2:
            if (Pokemon_GetValue(lbl_80478408._004[0][lbl_80478408._064[0]], MON_DATA_MOVE3, NULL) != 0) {
                fn_80253EDC(handle, element, 6, &quad);
                fn_80059A3C(3, &quad);
            }
            break;
        case 3:
            if (Pokemon_GetValue(lbl_80478408._004[0][lbl_80478408._064[0]], MON_DATA_MOVE4, NULL) != 0) {
                fn_80253EDC(handle, element, 6, &quad);
                fn_80059A3C(4, &quad);
            }
            break;
        case 4:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(5, &quad);
            break;
    }
}

// TODO Name: third callback of lbl_8040B768[2].
void fn_8006C128(s16 handle, Unk802540F8 *element) {
    int id;
    fn_80253EDC(handle, element, 3, &id);
    Unk80058FD4 quad;
    switch (id) {
        case 0:
            if (lbl_80478408._064[31] & (1 << 0)) {
                if (lbl_80478408._064[31] & ((1 << 4) | (1 << 5))) {
                    fn_80253EDC(handle, element, 6, &quad);
                    fn_80059A3C(1, &quad);
                } else if (fn_80056C4C(lbl_80478408._004[0][0]) &&
                           Pokemon_GetValue(lbl_80478408._004[0][0], MON_DATA_HP, NULL) != 0) {
                    fn_80253EDC(handle, element, 6, &quad);
                    fn_80059A3C(1, &quad);
                }
            }
            break;
        case 1:
            if (lbl_80478408._064[31] & (1 << 1)) {
                if (lbl_80478408._064[31] & ((1 << 4) | (1 << 7))) {
                    fn_80253EDC(handle, element, 6, &quad);
                    fn_80059A3C(2, &quad);
                } else if (fn_80056C4C(lbl_80478408._004[1][0]) &&
                           Pokemon_GetValue(lbl_80478408._004[1][0], MON_DATA_HP, NULL) != 0) {
                    fn_80253EDC(handle, element, 6, &quad);
                    fn_80059A3C(2, &quad);
                }
            }
            break;
        case 4:
            if (lbl_80478408._064[31] & (1 << 2)) {
                if (lbl_80478408._064[31] & ((1 << 5) | (1 << 6))) {
                    fn_80253EDC(handle, element, 6, &quad);
                    fn_80059A3C(3, &quad);
                } else if (fn_80056C4C(lbl_80478408._004[0][1]) &&
                           Pokemon_GetValue(lbl_80478408._004[0][1], MON_DATA_HP, NULL) != 0) {
                    fn_80253EDC(handle, element, 6, &quad);
                    fn_80059A3C(3, &quad);
                }
            }
            break;
        case 2:
            if (lbl_80478408._064[31] & (1 << 3)) {
                if (lbl_80478408._064[31] & ((1 << 6) | (1 << 7))) {
                    fn_80253EDC(handle, element, 6, &quad);
                    fn_80059A3C(4, &quad);
                } else if (fn_80056C4C(lbl_80478408._004[1][1]) &&
                           Pokemon_GetValue(lbl_80478408._004[1][1], MON_DATA_HP, NULL) != 0) {
                    fn_80253EDC(handle, element, 6, &quad);
                    fn_80059A3C(4, &quad);
                }
            }
            break;
        case 3:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(5, &quad);
            break;
    }
}

// TODO Name: second callback of lbl_8040B768[4], the six Pokemon of the party.
void fn_8006C3F0(s16 handle, Unk8025402C *element) {
    int id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 58:
            if (fn_80056C4C(lbl_80478408._004[0][0]) &&
                Pokemon_GetValue(lbl_80478408._004[0][0], MON_DATA_HP, NULL) != 0 &&
                Pokemon_GetValue(lbl_80478408._004[0][0], MON_DATA_STATUS, NULL) == 0) {
                fn_80253EB4(handle, element, 2, 0xE99);
            }
            break;
        case 48:
            if (fn_80056C4C(lbl_80478408._004[0][1]) &&
                Pokemon_GetValue(lbl_80478408._004[0][1], MON_DATA_HP, NULL) != 0 &&
                Pokemon_GetValue(lbl_80478408._004[0][1], MON_DATA_STATUS, NULL) == 0) {
                fn_80253EB4(handle, element, 2, 0xE99);
            }
            break;
        case 38:
            if (fn_80056C4C(lbl_80478408._004[0][2]) &&
                Pokemon_GetValue(lbl_80478408._004[0][2], MON_DATA_HP, NULL) != 0 &&
                Pokemon_GetValue(lbl_80478408._004[0][2], MON_DATA_STATUS, NULL) == 0) {
                fn_80253EB4(handle, element, 2, 0xE99);
            }
            break;
        case 28:
            if (fn_80056C4C(lbl_80478408._004[0][3]) &&
                Pokemon_GetValue(lbl_80478408._004[0][3], MON_DATA_HP, NULL) != 0 &&
                Pokemon_GetValue(lbl_80478408._004[0][3], MON_DATA_STATUS, NULL) == 0) {
                fn_80253EB4(handle, element, 2, 0xE99);
            }
            break;
        case 18:
            if (fn_80056C4C(lbl_80478408._004[0][4]) &&
                Pokemon_GetValue(lbl_80478408._004[0][4], MON_DATA_HP, NULL) != 0 &&
                Pokemon_GetValue(lbl_80478408._004[0][4], MON_DATA_STATUS, NULL) == 0) {
                fn_80253EB4(handle, element, 2, 0xE99);
            }
            break;
        case 8:
            if (fn_80056C4C(lbl_80478408._004[0][5]) &&
                Pokemon_GetValue(lbl_80478408._004[0][5], MON_DATA_HP, NULL) != 0 &&
                Pokemon_GetValue(lbl_80478408._004[0][5], MON_DATA_STATUS, NULL) == 0) {
                fn_80253EB4(handle, element, 2, 0xE99);
            }
            break;
        case 64:
            if (fn_80056C4C(lbl_80478408._004[0][0])) {
                if (Pokemon_GetValue(lbl_80478408._004[0][0], MON_DATA_HP, NULL) == 0) {
                    fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(1)));
                } else if (Pokemon_GetValue(lbl_80478408._004[0][0], MON_DATA_STATUS, NULL) != 0) {
                    fn_80253EB4(handle,
                                element,
                                1,
                                reinterpret_cast<u32>(
                                    fn_8005ADC4(Pokemon_GetValue(lbl_80478408._004[0][0], MON_DATA_STATUS, NULL))));
                }
            }
            break;
        case 54:
            if (fn_80056C4C(lbl_80478408._004[0][1])) {
                if (Pokemon_GetValue(lbl_80478408._004[0][1], MON_DATA_HP, NULL) == 0) {
                    fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(1)));
                } else if (Pokemon_GetValue(lbl_80478408._004[0][1], MON_DATA_STATUS, NULL) != 0) {
                    fn_80253EB4(handle,
                                element,
                                1,
                                reinterpret_cast<u32>(
                                    fn_8005ADC4(Pokemon_GetValue(lbl_80478408._004[0][1], MON_DATA_STATUS, NULL))));
                }
            }
            break;
        case 44:
            if (fn_80056C4C(lbl_80478408._004[0][2])) {
                if (Pokemon_GetValue(lbl_80478408._004[0][2], MON_DATA_HP, NULL) == 0) {
                    fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(1)));
                } else if (Pokemon_GetValue(lbl_80478408._004[0][2], MON_DATA_STATUS, NULL) != 0) {
                    fn_80253EB4(handle,
                                element,
                                1,
                                reinterpret_cast<u32>(
                                    fn_8005ADC4(Pokemon_GetValue(lbl_80478408._004[0][2], MON_DATA_STATUS, NULL))));
                }
            }
            break;
        case 34:
            if (fn_80056C4C(lbl_80478408._004[0][3])) {
                if (Pokemon_GetValue(lbl_80478408._004[0][3], MON_DATA_HP, NULL) == 0) {
                    fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(1)));
                } else if (Pokemon_GetValue(lbl_80478408._004[0][3], MON_DATA_STATUS, NULL) != 0) {
                    fn_80253EB4(handle,
                                element,
                                1,
                                reinterpret_cast<u32>(
                                    fn_8005ADC4(Pokemon_GetValue(lbl_80478408._004[0][3], MON_DATA_STATUS, NULL))));
                }
            }
            break;
        case 24:
            if (fn_80056C4C(lbl_80478408._004[0][4])) {
                if (Pokemon_GetValue(lbl_80478408._004[0][4], MON_DATA_HP, NULL) == 0) {
                    fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(1)));
                } else if (Pokemon_GetValue(lbl_80478408._004[0][4], MON_DATA_STATUS, NULL) != 0) {
                    fn_80253EB4(handle,
                                element,
                                1,
                                reinterpret_cast<u32>(
                                    fn_8005ADC4(Pokemon_GetValue(lbl_80478408._004[0][4], MON_DATA_STATUS, NULL))));
                }
            }
            break;
        case 14:
            if (fn_80056C4C(lbl_80478408._004[0][5])) {
                if (Pokemon_GetValue(lbl_80478408._004[0][5], MON_DATA_HP, NULL) == 0) {
                    fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(1)));
                } else if (Pokemon_GetValue(lbl_80478408._004[0][5], MON_DATA_STATUS, NULL) != 0) {
                    fn_80253EB4(handle,
                                element,
                                1,
                                reinterpret_cast<u32>(
                                    fn_8005ADC4(Pokemon_GetValue(lbl_80478408._004[0][5], MON_DATA_STATUS, NULL))));
                }
            }
            break;
        case 62: fn_8005B294(handle, element, Pokemon_GetBoxPokemon(lbl_80478408._004[0][0])); break;
        case 52: fn_8005B294(handle, element, Pokemon_GetBoxPokemon(lbl_80478408._004[0][1])); break;
        case 42: fn_8005B294(handle, element, Pokemon_GetBoxPokemon(lbl_80478408._004[0][2])); break;
        case 32: fn_8005B294(handle, element, Pokemon_GetBoxPokemon(lbl_80478408._004[0][3])); break;
        case 22: fn_8005B294(handle, element, Pokemon_GetBoxPokemon(lbl_80478408._004[0][4])); break;
        case 12: fn_8005B294(handle, element, Pokemon_GetBoxPokemon(lbl_80478408._004[0][5])); break;
        case 60:
            if (!fn_80056C4C(lbl_80478408._004[0][0])) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 50:
            if (!fn_80056C4C(lbl_80478408._004[0][1])) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 40:
            if (!fn_80056C4C(lbl_80478408._004[0][2])) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 30:
            if (!fn_80056C4C(lbl_80478408._004[0][3])) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 20:
            if (!fn_80056C4C(lbl_80478408._004[0][4])) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 10:
            if (!fn_80056C4C(lbl_80478408._004[0][5])) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 67:
            if (!fn_80056C4C(lbl_80478408._004[0][0])) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
        case 57:
            if (lbl_80478408._0B4->_0008 == 2) {
                fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005AC60(1002, 0x27950C00)));
            }
            if (!fn_80056C4C(lbl_80478408._004[0][1])) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
        case 68:
            if (lbl_80478408._0B4->_0008 != 2) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 69:
            if (lbl_80478408._0B4->_0008 == 2) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 47:
            if (!fn_80056C4C(lbl_80478408._004[0][2])) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
        case 37:
            if (!fn_80056C4C(lbl_80478408._004[0][3])) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
        case 27:
            if (!fn_80056C4C(lbl_80478408._004[0][4])) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
        case 17:
            if (!fn_80056C4C(lbl_80478408._004[0][5])) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
    }
}

// TODO Name: third callback of lbl_8040B768[4]: names, levels, HP and icons of the six Pokemon.
void fn_8006CE28(s16 handle, Unk802540F8 *element) {
    int id;
    fn_80253EDC(handle, element, 3, &id);
    Unk80058FD4 quad;
    u32 color;
    s32 x;
    s32 y;
    s32 width;
    s32 height;
    switch (id) {
        case 66: fn_8005B328(handle, element, Pokemon_GetBoxPokemon(lbl_80478408._004[0][0]), 0); break;
        case 56: fn_8005B328(handle, element, Pokemon_GetBoxPokemon(lbl_80478408._004[0][1]), 0); break;
        case 46: fn_8005B328(handle, element, Pokemon_GetBoxPokemon(lbl_80478408._004[0][2]), 0); break;
        case 36: fn_8005B328(handle, element, Pokemon_GetBoxPokemon(lbl_80478408._004[0][3]), 0); break;
        case 26: fn_8005B328(handle, element, Pokemon_GetBoxPokemon(lbl_80478408._004[0][4]), 0); break;
        case 16: fn_8005B328(handle, element, Pokemon_GetBoxPokemon(lbl_80478408._004[0][5]), 0); break;
        case 65:
            if (fn_80056C4C(lbl_80478408._004[0][0])) {
                fn_80253EDC(handle, element, 6, &quad);
                color = element->_0c._5 | 0xFFFFFF00;
                x = quad._00[0];
                y = quad._10[0];
                width = quad._00[1] - quad._00[0];
                height = quad._10[2] - quad._10[0];
                fn_8015C308(21, fn_800569EC(lbl_80478408._004[0][0]));
                fn_80250134(0xE9F, x, y, width, height, color);
                x += static_cast<u16>(fn_80250398(0xE9F, 1, 0));
                fn_80250134(fn_8006E310(fn_80056B18(lbl_80478408._004[0][0])), x, y, width, height, color);
            }
            break;
        case 55:
            if (fn_80056C4C(lbl_80478408._004[0][1])) {
                fn_80253EDC(handle, element, 6, &quad);
                color = element->_0c._5 | 0xFFFFFF00;
                x = quad._00[0];
                y = quad._10[0];
                width = quad._00[1] - quad._00[0];
                height = quad._10[2] - quad._10[0];
                fn_8015C308(21, fn_800569EC(lbl_80478408._004[0][1]));
                fn_80250134(0xE9F, x, y, width, height, color);
                x += static_cast<u16>(fn_80250398(0xE9F, 1, 0));
                fn_80250134(fn_8006E310(fn_80056B18(lbl_80478408._004[0][1])), x, y, width, height, color);
            }
            break;
        case 45:
            if (fn_80056C4C(lbl_80478408._004[0][2])) {
                fn_80253EDC(handle, element, 6, &quad);
                color = element->_0c._5 | 0xFFFFFF00;
                x = quad._00[0];
                y = quad._10[0];
                width = quad._00[1] - quad._00[0];
                height = quad._10[2] - quad._10[0];
                fn_8015C308(21, fn_800569EC(lbl_80478408._004[0][2]));
                fn_80250134(0xE9F, x, y, width, height, color);
                x += static_cast<u16>(fn_80250398(0xE9F, 1, 0));
                fn_80250134(fn_8006E310(fn_80056B18(lbl_80478408._004[0][2])), x, y, width, height, color);
            }
            break;
        case 35:
            if (fn_80056C4C(lbl_80478408._004[0][3])) {
                fn_80253EDC(handle, element, 6, &quad);
                color = element->_0c._5 | 0xFFFFFF00;
                x = quad._00[0];
                y = quad._10[0];
                width = quad._00[1] - quad._00[0];
                height = quad._10[2] - quad._10[0];
                fn_8015C308(21, fn_800569EC(lbl_80478408._004[0][3]));
                fn_80250134(0xE9F, x, y, width, height, color);
                x += static_cast<u16>(fn_80250398(0xE9F, 1, 0));
                fn_80250134(fn_8006E310(fn_80056B18(lbl_80478408._004[0][3])), x, y, width, height, color);
            }
            break;
        case 25:
            if (fn_80056C4C(lbl_80478408._004[0][4])) {
                fn_80253EDC(handle, element, 6, &quad);
                color = element->_0c._5 | 0xFFFFFF00;
                x = quad._00[0];
                y = quad._10[0];
                width = quad._00[1] - quad._00[0];
                height = quad._10[2] - quad._10[0];
                fn_8015C308(21, fn_800569EC(lbl_80478408._004[0][4]));
                fn_80250134(0xE9F, x, y, width, height, color);
                x += static_cast<u16>(fn_80250398(0xE9F, 1, 0));
                fn_80250134(fn_8006E310(fn_80056B18(lbl_80478408._004[0][4])), x, y, width, height, color);
            }
            break;
        case 15:
            if (fn_80056C4C(lbl_80478408._004[0][5])) {
                fn_80253EDC(handle, element, 6, &quad);
                color = element->_0c._5 | 0xFFFFFF00;
                x = quad._00[0];
                y = quad._10[0];
                width = quad._00[1] - quad._00[0];
                height = quad._10[2] - quad._10[0];
                fn_8015C308(21, fn_800569EC(lbl_80478408._004[0][5]));
                fn_80250134(0xE9F, x, y, width, height, color);
                x += static_cast<u16>(fn_80250398(0xE9F, 1, 0));
                fn_80250134(fn_8006E310(fn_80056B18(lbl_80478408._004[0][5])), x, y, width, height, color);
            }
            break;
        case 63:
            if (fn_80056C4C(lbl_80478408._004[0][0])) {
                fn_80253EDC(handle, element, 6, &quad);
                color = element->_0c._5 | 0xFFFFFF00;
                x = quad._00[0];
                y = quad._10[0];
                width = quad._00[1] - quad._00[0];
                height = quad._10[2] - quad._10[0];
                fn_8015C308(
                    27,
                    reinterpret_cast<const void *>(Pokemon_GetValue(lbl_80478408._004[0][0], MON_DATA_LEVEL, NULL)));
                if (fn_80058BA4() == 2) {
                    x += 5;
                }
                fn_80250134(0xEA0, x, y, width, height, color);
            }
            break;
        case 53:
            if (fn_80056C4C(lbl_80478408._004[0][1])) {
                fn_80253EDC(handle, element, 6, &quad);
                color = element->_0c._5 | 0xFFFFFF00;
                x = quad._00[0];
                y = quad._10[0];
                width = quad._00[1] - quad._00[0];
                height = quad._10[2] - quad._10[0];
                fn_8015C308(
                    27,
                    reinterpret_cast<const void *>(Pokemon_GetValue(lbl_80478408._004[0][1], MON_DATA_LEVEL, NULL)));
                fn_80250134(0xEA0, x, y, width, height, color);
            }
            break;
        case 43:
            if (fn_80056C4C(lbl_80478408._004[0][2])) {
                fn_80253EDC(handle, element, 6, &quad);
                color = element->_0c._5 | 0xFFFFFF00;
                x = quad._00[0];
                y = quad._10[0];
                width = quad._00[1] - quad._00[0];
                height = quad._10[2] - quad._10[0];
                fn_8015C308(
                    27,
                    reinterpret_cast<const void *>(Pokemon_GetValue(lbl_80478408._004[0][2], MON_DATA_LEVEL, NULL)));
                fn_80250134(0xEA0, x, y, width, height, color);
            }
            break;
        case 33:
            if (fn_80056C4C(lbl_80478408._004[0][3])) {
                fn_80253EDC(handle, element, 6, &quad);
                color = element->_0c._5 | 0xFFFFFF00;
                x = quad._00[0];
                y = quad._10[0];
                width = quad._00[1] - quad._00[0];
                height = quad._10[2] - quad._10[0];
                fn_8015C308(
                    27,
                    reinterpret_cast<const void *>(Pokemon_GetValue(lbl_80478408._004[0][3], MON_DATA_LEVEL, NULL)));
                fn_80250134(0xEA0, x, y, width, height, color);
            }
            break;
        case 23:
            if (fn_80056C4C(lbl_80478408._004[0][4])) {
                fn_80253EDC(handle, element, 6, &quad);
                color = element->_0c._5 | 0xFFFFFF00;
                x = quad._00[0];
                y = quad._10[0];
                width = quad._00[1] - quad._00[0];
                height = quad._10[2] - quad._10[0];
                fn_8015C308(
                    27,
                    reinterpret_cast<const void *>(Pokemon_GetValue(lbl_80478408._004[0][4], MON_DATA_LEVEL, NULL)));
                fn_80250134(0xEA0, x, y, width, height, color);
            }
            break;
        case 13:
            if (fn_80056C4C(lbl_80478408._004[0][5])) {
                fn_80253EDC(handle, element, 6, &quad);
                color = element->_0c._5 | 0xFFFFFF00;
                x = quad._00[0];
                y = quad._10[0];
                width = quad._00[1] - quad._00[0];
                height = quad._10[2] - quad._10[0];
                fn_8015C308(
                    27,
                    reinterpret_cast<const void *>(Pokemon_GetValue(lbl_80478408._004[0][5], MON_DATA_LEVEL, NULL)));
                fn_80250134(0xEA0, x, y, width, height, color);
            }
            break;
        case 61:
            if (fn_80056C4C(lbl_80478408._004[0][0])) {
                fn_80253EDC(handle, element, 6, &quad);
                color = element->_0c._5 | 0xFFFFFF00;
                x = quad._00[0];
                y = quad._10[0];
                width = quad._00[1] - quad._00[0];
                height = quad._10[2] - quad._10[0];
                fn_8015C308(
                    27,
                    reinterpret_cast<const void *>(Pokemon_GetValue(lbl_80478408._004[0][0], MON_DATA_HP, NULL)));
                fn_8015C308(
                    28,
                    reinterpret_cast<const void *>(Pokemon_GetValue(lbl_80478408._004[0][0], MON_DATA_MAX_HP, NULL)));
                fn_80250134(0xEA1, x, y, width, height, color);
            }
            break;
        case 51:
            if (fn_80056C4C(lbl_80478408._004[0][1])) {
                fn_80253EDC(handle, element, 6, &quad);
                color = element->_0c._5 | 0xFFFFFF00;
                x = quad._00[0];
                y = quad._10[0];
                width = quad._00[1] - quad._00[0];
                height = quad._10[2] - quad._10[0];
                fn_8015C308(
                    27,
                    reinterpret_cast<const void *>(Pokemon_GetValue(lbl_80478408._004[0][1], MON_DATA_HP, NULL)));
                fn_8015C308(
                    28,
                    reinterpret_cast<const void *>(Pokemon_GetValue(lbl_80478408._004[0][1], MON_DATA_MAX_HP, NULL)));
                fn_80250134(0xEA1, x, y, width, height, color);
            }
            break;
        case 41:
            if (fn_80056C4C(lbl_80478408._004[0][2])) {
                fn_80253EDC(handle, element, 6, &quad);
                color = element->_0c._5 | 0xFFFFFF00;
                x = quad._00[0];
                y = quad._10[0];
                width = quad._00[1] - quad._00[0];
                height = quad._10[2] - quad._10[0];
                fn_8015C308(
                    27,
                    reinterpret_cast<const void *>(Pokemon_GetValue(lbl_80478408._004[0][2], MON_DATA_HP, NULL)));
                fn_8015C308(
                    28,
                    reinterpret_cast<const void *>(Pokemon_GetValue(lbl_80478408._004[0][2], MON_DATA_MAX_HP, NULL)));
                fn_80250134(0xEA1, x, y, width, height, color);
            }
            break;
        case 31:
            if (fn_80056C4C(lbl_80478408._004[0][3])) {
                fn_80253EDC(handle, element, 6, &quad);
                color = element->_0c._5 | 0xFFFFFF00;
                x = quad._00[0];
                y = quad._10[0];
                width = quad._00[1] - quad._00[0];
                height = quad._10[2] - quad._10[0];
                fn_8015C308(
                    27,
                    reinterpret_cast<const void *>(Pokemon_GetValue(lbl_80478408._004[0][3], MON_DATA_HP, NULL)));
                fn_8015C308(
                    28,
                    reinterpret_cast<const void *>(Pokemon_GetValue(lbl_80478408._004[0][3], MON_DATA_MAX_HP, NULL)));
                fn_80250134(0xEA1, x, y, width, height, color);
            }
            break;
        case 21:
            if (fn_80056C4C(lbl_80478408._004[0][4])) {
                fn_80253EDC(handle, element, 6, &quad);
                color = element->_0c._5 | 0xFFFFFF00;
                x = quad._00[0];
                y = quad._10[0];
                width = quad._00[1] - quad._00[0];
                height = quad._10[2] - quad._10[0];
                fn_8015C308(
                    27,
                    reinterpret_cast<const void *>(Pokemon_GetValue(lbl_80478408._004[0][4], MON_DATA_HP, NULL)));
                fn_8015C308(
                    28,
                    reinterpret_cast<const void *>(Pokemon_GetValue(lbl_80478408._004[0][4], MON_DATA_MAX_HP, NULL)));
                fn_80250134(0xEA1, x, y, width, height, color);
            }
            break;
        case 11:
            if (fn_80056C4C(lbl_80478408._004[0][5])) {
                fn_80253EDC(handle, element, 6, &quad);
                color = element->_0c._5 | 0xFFFFFF00;
                x = quad._00[0];
                y = quad._10[0];
                width = quad._00[1] - quad._00[0];
                height = quad._10[2] - quad._10[0];
                fn_8015C308(
                    27,
                    reinterpret_cast<const void *>(Pokemon_GetValue(lbl_80478408._004[0][5], MON_DATA_HP, NULL)));
                fn_8015C308(
                    28,
                    reinterpret_cast<const void *>(Pokemon_GetValue(lbl_80478408._004[0][5], MON_DATA_MAX_HP, NULL)));
                fn_80250134(0xEA1, x, y, width, height, color);
            }
            break;
        case 59:
            if (fn_80056C4C(lbl_80478408._004[0][0])) {
                fn_8005AC64(handle,
                            element,
                            id,
                            Pokemon_GetValue(lbl_80478408._004[0][0], MON_DATA_HP, NULL),
                            Pokemon_GetValue(lbl_80478408._004[0][0], MON_DATA_MAX_HP, NULL));
            }
            break;
        case 49:
            if (fn_80056C4C(lbl_80478408._004[0][1])) {
                fn_8005AC64(handle,
                            element,
                            id,
                            Pokemon_GetValue(lbl_80478408._004[0][1], MON_DATA_HP, NULL),
                            Pokemon_GetValue(lbl_80478408._004[0][1], MON_DATA_MAX_HP, NULL));
            }
            break;
        case 39:
            if (fn_80056C4C(lbl_80478408._004[0][2])) {
                fn_8005AC64(handle,
                            element,
                            id,
                            Pokemon_GetValue(lbl_80478408._004[0][2], MON_DATA_HP, NULL),
                            Pokemon_GetValue(lbl_80478408._004[0][2], MON_DATA_MAX_HP, NULL));
            }
            break;
        case 29:
            if (fn_80056C4C(lbl_80478408._004[0][3])) {
                fn_8005AC64(handle,
                            element,
                            id,
                            Pokemon_GetValue(lbl_80478408._004[0][3], MON_DATA_HP, NULL),
                            Pokemon_GetValue(lbl_80478408._004[0][3], MON_DATA_MAX_HP, NULL));
            }
            break;
        case 19:
            if (fn_80056C4C(lbl_80478408._004[0][4])) {
                fn_8005AC64(handle,
                            element,
                            id,
                            Pokemon_GetValue(lbl_80478408._004[0][4], MON_DATA_HP, NULL),
                            Pokemon_GetValue(lbl_80478408._004[0][4], MON_DATA_MAX_HP, NULL));
            }
            break;
        case 9:
            if (fn_80056C4C(lbl_80478408._004[0][5])) {
                fn_8005AC64(handle,
                            element,
                            id,
                            Pokemon_GetValue(lbl_80478408._004[0][5], MON_DATA_HP, NULL),
                            Pokemon_GetValue(lbl_80478408._004[0][5], MON_DATA_MAX_HP, NULL));
            }
            break;
        case 5:
            if (fn_80056C4C(lbl_80478408._004[0][0])) {
                fn_80253EDC(handle, element, 6, &quad);
                fn_80059A3C(1, &quad);
            }
            break;
        case 4:
            if (fn_80056C4C(lbl_80478408._004[0][1])) {
                fn_80253EDC(handle, element, 6, &quad);
                fn_80059A3C(2, &quad);
            }
            break;
        case 0:
            if (fn_80056C4C(lbl_80478408._004[0][2])) {
                fn_80253EDC(handle, element, 6, &quad);
                fn_80059A3C(3, &quad);
            }
            break;
        case 1:
            if (fn_80056C4C(lbl_80478408._004[0][3])) {
                fn_80253EDC(handle, element, 6, &quad);
                fn_80059A3C(4, &quad);
            }
            break;
        case 2:
            if (fn_80056C4C(lbl_80478408._004[0][4])) {
                fn_80253EDC(handle, element, 6, &quad);
                fn_80059A3C(5, &quad);
            }
            break;
        case 3:
            if (fn_80056C4C(lbl_80478408._004[0][5])) {
                fn_80253EDC(handle, element, 6, &quad);
                fn_80059A3C(6, &quad);
            }
            break;
    }
}

// TODO Name: second callback of lbl_8040B768[5].
void fn_8006E234(s16 handle, Unk8025402C *element) {
    int id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 2: fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(26))); break;
    }
}

// TODO Name: third callback of lbl_8040B768[5].
void fn_8006E2A0(s16 handle, Unk802540F8 *element) {
    int id;
    fn_80253EDC(handle, element, 3, &id);
    Unk80058FD4 quad;
    switch (id) {
        case 1:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(30, &quad);
            break;
    }
}

// TODO Name: the text id for the result of fn_80056B18, the gender of a Pokemon.
u32 fn_8006E310(int gender) {
    switch (gender) {
        case 0: return 0xE8D;
        case 1: return 0xE90;
    }
    return 0;
}

// TODO Name: first callback of lbl_8040B768[10].
void fn_8006E340(s16 handle) {
    fn_80253E10(handle, 4, -60.0f);
}

// TODO Name: second callback of lbl_8040B768[10].
void fn_8006E350(s16 handle, Unk8025402C *element) {
    int id;
    fn_80253E8C(handle, element, 3, &id);
    void *value;
    Unk80250F18_88 *text;
    switch (id) {
        case 3:
            fn_80253E8C(handle, element, 5, &value);
            text = static_cast<Unk80250F18_88 *>(value);
            text->_0 = lbl_80479E70;
            fn_802503D8(0x2A95, lbl_80479E70);
            text->_4.r = element->_2;
            text->_4.g = element->_3;
            text->_4.b = element->_4;
            text->_4.a = element->_5;
            text->_9 = 0x84;
            fn_80253EB4(handle, element, 2, -2);
            break;
        case 4: break;
        case 5:
            fn_80253E8C(handle, element, 5, &value);
            text = static_cast<Unk80250F18_88 *>(value);
            text->_0 = lbl_80479EC0;
            fn_802503D8(0x2A96, lbl_80479EC0);
            text->_4.r = element->_2;
            text->_4.g = element->_3;
            text->_4.b = element->_4;
            text->_4.a = element->_5;
            text->_9 = 0x84;
            fn_80253EB4(handle, element, 2, -2);
            break;
    }
}

// TODO Name: third callback of lbl_8040B768[10].
void fn_8006E494(s16 handle, Unk802540F8 *element) {
    int id;
    fn_80253EDC(handle, element, 3, &id);
    Unk80058FD4 quad;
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
