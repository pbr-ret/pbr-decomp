#include ".unsorted/801166F8.hpp"

#include ".unsorted/8000ADC0.hpp"
#include ".unsorted/800559D4.hpp"
#include ".unsorted/800598F8.hpp"
#include ".unsorted/8005A588.hpp"
#include ".unsorted/800E4234.hpp"
#include ".unsorted/800E96C4.hpp"
#include ".unsorted/80104354.hpp"
#include ".unsorted/80131CF0.hpp"
#include ".unsorted/80158E50.hpp"
#include ".unsorted/8015D390.hpp"
#include ".unsorted/80162784.hpp"
#include ".unsorted/80249D38.hpp"
#include ".unsorted/80250F18.hpp"
#include ".unsorted/80253FEC.hpp"

#include <string.h>

#include "common.hpp"

extern "C" {

extern u8 __vt__12menuRootMenu[];

// TODO Constructor of menuRootMenu. It belongs to 80104354 (issue #92). It is a C function with the mangled name,
// because a constructor written in C++ here would add the vtable and the RTTI of HomeButtonListener to the data of this
// unit.
void __ct__12menuRootMenuFv(u8 *p) {
    *(u8 **)(p + 0x0) = __vt__12menuRootMenu;
}
}

// Labels of the rows that fn_80117BE0 draws, indexed by the entries of _12e.
/* 0x8041B8E8 */ static u16 lbl_8041B8E8[22] = {0x2e0d, 0x2e0e, 0x2e0f, 0x2e10, 0x2e11, 0x2e12, 0x2e13, 0x2e14,
                                                0x2e15, 0x2e16, 0x2e17, 0x2e18, 0x2e19, 0x2e1a, 0x2e1b, 0x2e1c,
                                                0x2e1d, 0x2e1e, 0x2e1f, 0x2e21, 0x2e20, 0x2e22};

// TODO Second callback of layout 0.
void fn_80116708(s16 handle, Unk8025402C *element) {}

// TODO Third callback of layout 0: the four saves, with their name and _8.
void fn_8011670C(s16 handle, Unk802540F8 *element) {
    int id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    fn_80253EDC(handle, element, 6, &quad);
    u32 color = element->_0c._5 | 0xffffff00;
    s32 x = quad._00[0];
    s32 y = quad._10[0];
    s32 width = quad._00[1] - quad._00[0];
    s32 height = quad._10[2] - quad._10[0];
    switch (id) {
        case 6: fn_80250134(0x2f29, x, y, width, height, color); break;
        case 7:
            if (!lbl_8063D540->_0c8[0]->_0_31) {
                fn_80250134(0x2f35, x, y, width, height, color);
            }
            break;
        case 8:
            if (lbl_8063D540->_0c8[0]->_0_31) {
                fn_80250134(0x2f2d, x, y, width, height, color);
            }
            break;
        case 9:
            if (lbl_8063D540->_0c8[0]->_0_31) {
                fn_8015C308(0xe, lbl_8063D540->_0c8[0]->_00010._00);
                if (fn_80058BA4() == 4) {
                    x += 0x2d;
                }
                fn_80250134(0x2f30, x, y, width, height, color);
            }
            break;
        case 10:
            if (lbl_8063D540->_0c8[0]->_0_31) {
                fn_80250134(0x2f2e, x, y, width, height, color);
            }
            break;
        case 11:
            if (lbl_8063D540->_0c8[0]->_0_31) {
                fn_8015C308(6, reinterpret_cast<const void *>(static_cast<u32>(lbl_8063D540->_0c8[0]->_8)));
                if (fn_80058BA4() == 4) {
                    x += 0x2d;
                }
                fn_80250134(0x2f31, x, y, width, height, color);
            }
            break;
        case 13: fn_80250134(0x2f2a, x, y, width, height, color); break;
        case 14:
            if (!lbl_8063D540->_0c8[1]->_0_31) {
                fn_80250134(0x2f35, x, y, width, height, color);
            }
            break;
        case 15:
            if (lbl_8063D540->_0c8[1]->_0_31) {
                fn_80250134(0x2f2d, x, y, width, height, color);
            }
            break;
        case 16:
            if (lbl_8063D540->_0c8[1]->_0_31) {
                fn_8015C308(0xe, lbl_8063D540->_0c8[1]->_00010._00);
                if (fn_80058BA4() == 4) {
                    x += 0x2d;
                }
                fn_80250134(0x2f30, x, y, width, height, color);
            }
            break;
        case 17:
            if (lbl_8063D540->_0c8[1]->_0_31) {
                fn_80250134(0x2f2e, x, y, width, height, color);
            }
            break;
        case 18:
            if (lbl_8063D540->_0c8[1]->_0_31) {
                fn_8015C308(6, reinterpret_cast<const void *>(static_cast<u32>(lbl_8063D540->_0c8[1]->_8)));
                if (fn_80058BA4() == 4) {
                    x += 0x2d;
                }
                fn_80250134(0x2f31, x, y, width, height, color);
            }
            break;
        case 20: fn_80250134(0x2f2b, x, y, width, height, color); break;
        case 21:
            if (!lbl_8063D540->_0c8[2]->_0_31) {
                fn_80250134(0x2f35, x, y, width, height, color);
            }
            break;
        case 22:
            if (lbl_8063D540->_0c8[2]->_0_31) {
                fn_80250134(0x2f2d, x, y, width, height, color);
            }
            break;
        case 23:
            if (lbl_8063D540->_0c8[2]->_0_31) {
                fn_8015C308(0xe, lbl_8063D540->_0c8[2]->_00010._00);
                if (fn_80058BA4() == 4) {
                    x += 0x2d;
                }
                fn_80250134(0x2f30, x, y, width, height, color);
            }
            break;
        case 24:
            if (lbl_8063D540->_0c8[2]->_0_31) {
                fn_80250134(0x2f2e, x, y, width, height, color);
            }
            break;
        case 25:
            if (lbl_8063D540->_0c8[2]->_0_31) {
                fn_8015C308(6, reinterpret_cast<const void *>(static_cast<u32>(lbl_8063D540->_0c8[2]->_8)));
                if (fn_80058BA4() == 4) {
                    x += 0x2d;
                }
                fn_80250134(0x2f31, x, y, width, height, color);
            }
            break;
        case 27: fn_80250134(0x2f2c, x, y, width, height, color); break;
        case 28:
            if (!lbl_8063D540->_0c8[3]->_0_31) {
                fn_80250134(0x2f35, x, y, width, height, color);
            }
            break;
        case 29:
            if (lbl_8063D540->_0c8[3]->_0_31) {
                fn_80250134(0x2f2d, x, y, width, height, color);
            }
            break;
        case 30:
            if (lbl_8063D540->_0c8[3]->_0_31) {
                fn_8015C308(0xe, lbl_8063D540->_0c8[3]->_00010._00);
                if (fn_80058BA4() == 4) {
                    x += 0x2d;
                }
                fn_80250134(0x2f30, x, y, width, height, color);
            }
            break;
        case 31:
            if (lbl_8063D540->_0c8[3]->_0_31) {
                fn_80250134(0x2f2e, x, y, width, height, color);
            }
            break;
        case 32:
            if (lbl_8063D540->_0c8[3]->_0_31) {
                fn_8015C308(6, reinterpret_cast<const void *>(static_cast<u32>(lbl_8063D540->_0c8[3]->_8)));
                if (fn_80058BA4() == 4) {
                    x += 0x2d;
                }
                fn_80250134(0x2f31, x, y, width, height, color);
            }
            break;
        case 1: fn_80059A3C(1, &quad); break;
        case 2: fn_80059A3C(2, &quad); break;
        case 3: fn_80059A3C(3, &quad); break;
        case 4: fn_80059A3C(4, &quad); break;
    }
}

// TODO Second callback of layout 1.
void fn_80116DC4(s16 handle, Unk8025402C *element) {}

// TODO Third callback of layout 1: its title and its seven buttons.
void fn_80116DC8(s16 handle, Unk802540F8 *element) {
    int id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 9: {
            fn_80253EDC(handle, element, 6, &quad);
            s32 width = quad._00[1] - quad._00[0];
            s32 height = quad._10[2] - quad._10[0];
            s32 x = quad._00[0];
            s32 y = quad._10[0];
            u32 color = element->_0c._5 | 0xffffff00;
            fn_80250134(lbl_8063D540->_11c, x, y, width, height, color);
        } break;
        case 6:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(1, &quad);
            break;
        case 5:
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
        case 7:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(5, &quad);
            break;
        case 4:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(6, &quad);
            break;
        case 3:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(7, &quad);
            break;
    }
}

// TODO Second callback of layout 2: darkens elements 5 and 11 when they cannot be used.
void fn_80116FA4(s16 handle, Unk8025402C *element) {
    int id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 14:
        case 17: fn_80253EB4(handle, element, 1, 0); break;
        case 5:
            if (fn_80162A90(0x17f) != 0 && fn_80162A90(9) == 0) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
        case 11:
            if (fn_80162A90(0x17f) != 0 && fn_800E5224(8, -1) == 0) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
    }
}

// TODO Third callback of layout 2: its three buttons.
void fn_801170B4(s16 handle, Unk802540F8 *element) {
    int id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 7: {
            fn_80253EDC(handle, element, 6, &quad);
            s32 x = quad._00[0];
            s32 y = quad._10[0];
            s32 width = quad._00[1] - quad._00[0];
            s32 height = quad._10[2] - quad._10[0];
            u32 color = element->_0c._5 | 0xffffff00;
            fn_80250134(0x2b06, x, y, width, height, color);
        } break;
        case 10: {
            fn_80253EDC(handle, element, 6, &quad);
            s32 x = quad._00[0];
            s32 y = quad._10[0];
            s32 width = quad._00[1] - quad._00[0];
            s32 height = quad._10[2] - quad._10[0];
            u32 color = element->_0c._5 | 0xffffff00;
            fn_80250134(0x2b07, x, y, width, height, color);
        } break;
        case 13: {
            fn_80253EDC(handle, element, 6, &quad);
            s32 x = quad._00[0];
            s32 y = quad._10[0];
            s32 width = quad._00[1] - quad._00[0];
            s32 height = quad._10[2] - quad._10[0];
            u32 color = element->_0c._5 | 0xffffff00;
            fn_80250134(0x2b08, x, y, width, height, color);
        } break;
        case 1:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(1, &quad);
            break;
        case 2:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(2, &quad);
            break;
        case 3:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(3, &quad);
            break;
    }
}

// TODO Second callback of layout 3: darkens element 8 when variable 0x180 is not 0 and values 6, 7 and 8 of fn_800E5224
// add up to less than 2.
void fn_801172F4(s16 handle, Unk8025402C *element) {
    int id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 14:
        case 17: fn_80253EB4(handle, element, 1, 0); break;
        case 8:
            if (fn_80162A90(0x180) != 0) {
                u32 count = fn_800E5224(8, -1) + fn_800E5224(6, -1) + fn_800E5224(7, -1);
                if (count < 2) {
                    element->_2 >>= 2;
                    element->_3 >>= 2;
                    element->_4 >>= 2;
                }
            }
            break;
    }
}

// TODO Third callback of layout 3: its three buttons.
void fn_801173F0(s16 handle, Unk802540F8 *element) {
    int id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 7: {
            fn_80253EDC(handle, element, 6, &quad);
            s32 x = quad._00[0];
            s32 y = quad._10[0];
            s32 width = quad._00[1] - quad._00[0];
            s32 height = quad._10[2] - quad._10[0];
            u32 color = element->_0c._5 | 0xffffff00;
            fn_80250134(0x2b0f, x, y, width, height, color);
        } break;
        case 10: {
            fn_80253EDC(handle, element, 6, &quad);
            s32 x = quad._00[0];
            s32 y = quad._10[0];
            s32 width = quad._00[1] - quad._00[0];
            s32 height = quad._10[2] - quad._10[0];
            u32 color = element->_0c._5 | 0xffffff00;
            fn_80250134(0x2b10, x, y, width, height, color);
        } break;
        case 13: {
            fn_80253EDC(handle, element, 6, &quad);
            s32 x = quad._00[0];
            s32 y = quad._10[0];
            s32 width = quad._00[1] - quad._00[0];
            s32 height = quad._10[2] - quad._10[0];
            u32 color = element->_0c._5 | 0xffffff00;
            fn_80250134(0x2b11, x, y, width, height, color);
        } break;
        case 1:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(1, &quad);
            break;
        case 2:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(2, &quad);
            break;
        case 3:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(3, &quad);
            break;
    }
}

// TODO Second callback of layout 4: hides three elements.
void fn_80117630(s16 handle, Unk8025402C *element) {
    int id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 11:
        case 14:
        case 17: fn_80253EB4(handle, element, 1, 0); break;
    }
}

// TODO Third callback of layout 4: its two buttons.
void fn_801176AC(s16 handle, Unk802540F8 *element) {
    int id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 7: {
            fn_80253EDC(handle, element, 6, &quad);
            s32 x = quad._00[0];
            s32 y = quad._10[0];
            s32 width = quad._00[1] - quad._00[0];
            s32 height = quad._10[2] - quad._10[0];
            u32 color = element->_0c._5 | 0xffffff00;
            fn_80250134(0x2b26, x, y, width, height, color);
        } break;
        case 10: {
            fn_80253EDC(handle, element, 6, &quad);
            s32 x = quad._00[0];
            s32 y = quad._10[0];
            s32 width = quad._00[1] - quad._00[0];
            s32 height = quad._10[2] - quad._10[0];
            u32 color = element->_0c._5 | 0xffffff00;
            fn_80250134(0x2b28, x, y, width, height, color);
        } break;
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

// TODO Second callback of layout 5: hides two elements.
void fn_8011785C(s16 handle, Unk8025402C *element) {
    int id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 14:
        case 17: fn_80253EB4(handle, element, 1, 0); break;
    }
}

// TODO Third callback of layout 5: its three buttons.
void fn_801178CC(s16 handle, Unk802540F8 *element) {
    int id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 7: {
            fn_80253EDC(handle, element, 6, &quad);
            s32 x = quad._00[0];
            s32 y = quad._10[0];
            s32 width = quad._00[1] - quad._00[0];
            s32 height = quad._10[2] - quad._10[0];
            u32 color = element->_0c._5 | 0xffffff00;
            fn_80250134(0x2b2d, x, y, width, height, color);
        } break;
        case 10: {
            fn_80253EDC(handle, element, 6, &quad);
            s32 x = quad._00[0];
            s32 y = quad._10[0];
            s32 width = quad._00[1] - quad._00[0];
            s32 height = quad._10[2] - quad._10[0];
            u32 color = element->_0c._5 | 0xffffff00;
            fn_80250134(0x2b2e, x, y, width, height, color);
        } break;
        case 13: {
            fn_80253EDC(handle, element, 6, &quad);
            s32 x = quad._00[0];
            s32 y = quad._10[0];
            s32 width = quad._00[1] - quad._00[0];
            s32 height = quad._10[2] - quad._10[0];
            u32 color = element->_0c._5 | 0xffffff00;
            fn_80250134(0x4629, x, y, width, height, color);
        } break;
        case 1:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(1, &quad);
            break;
        case 2:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(2, &quad);
            break;
        case 11:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(3, &quad);
            break;
    }
}

// TODO Second callback of layout 6: the name in the save, and the first row once the scroll animation _12a is over.
void fn_80117B0C(s16 handle, Unk8025402C *element) {
    int id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 1:
            fn_8015C308(0x51, lbl_8063D540->_0d8->_00010._00);
            fn_80253EB4(handle, element, 2, 0x2e0c);
            break;
        case 16: fn_80253EB4(handle, element, 1, 0); break;
    }
    if (lbl_8063D540->_124 != lbl_8063D540->_126 && lbl_8063D540->_12a == fn_80253DE0(handle)) {
        lbl_8063D540->_124 = lbl_8063D540->_126;
    }
}

// TODO Third callback of layout 6: the visible rows of _12e, a label and its value.
void fn_80117BE0(s16 handle, Unk802540F8 *element) {
    int id;
    Unk80058FD4 quad;
    u16 index = 0xffff;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 3:  index = lbl_8063D540->_124 - 1; break;
        case 5:  index = lbl_8063D540->_124; break;
        case 7:  index = lbl_8063D540->_124 + 1; break;
        case 9:  index = lbl_8063D540->_124 + 2; break;
        case 11: index = lbl_8063D540->_124 + 3; break;
        case 13: index = lbl_8063D540->_124 + 4; break;
        case 15: index = lbl_8063D540->_124 + 5; break;
    }
    if (index != 0xffff && lbl_8063D540->_12e[index] != 0xffff) {
        fn_80253EDC(handle, element, 6, &quad);
        s32 x;
        s32 y;
        s32 width = quad._00[1] - quad._00[0];
        s32 height = quad._10[2] - quad._10[0];
        x = quad._00[0];
        y = quad._10[0];
        u32 color = element->_0c._5 | 0xffffff00;
        fn_80250134(lbl_8041B8E8[lbl_8063D540->_12e[index]], x, y, width, height, color);
        u32 message;
        switch (lbl_8063D540->_12e[index]) {
            case 0:
                fn_8015C308(6, reinterpret_cast<const void *>(static_cast<u32>(lbl_8063D540->_0d8->_8)));
                message = 0x2e23;
                break;
            case 1:
                fn_8015C308(0x68, reinterpret_cast<const void *>(fn_80162A90(8)));
                message = 0x2e24;
                break;
            case 2:
                fn_8015CC78(static_cast<u16>(fn_80162A90(9)), 5, 0x21, 1);
                message = 0x2d71;
                break;
            case 3:
                fn_8015C308(0x17, reinterpret_cast<const void *>(fn_800F8120(-1)));
                message = 0x2e26;
                break;
            case 4:
                fn_8015C308(0x17, reinterpret_cast<const void *>(fn_800E5224(7, -1)));
                message = 0x2e27;
                break;
            case 5:
                fn_8015C308(0x17, reinterpret_cast<const void *>(fn_800E5224(6, -1)));
                message = 0x2e28;
                break;
            case 6:
                fn_8015C308(0x17, reinterpret_cast<const void *>(fn_800E5224(8, -1)));
                message = 0x2e29;
                break;
            case 7:
                fn_8015C308(0x17, reinterpret_cast<const void *>(fn_800E5224(9, -1)));
                message = 0x2e2a;
                break;
            case 8:
                fn_8015C308(0x17, reinterpret_cast<const void *>(fn_80162A90(0xa)));
                message = 0x2e2b;
                break;
            case 9:
                fn_8015C308(0x17, reinterpret_cast<const void *>(fn_80162A90(0xb)));
                message = 0x2e2c;
                break;
            case 10:
                fn_8015C308(0x17, reinterpret_cast<const void *>(fn_80162A90(0xc)));
                message = 0x2e2d;
                break;
            case 11:
                fn_8015C308(0x17, reinterpret_cast<const void *>(fn_80162A90(0xd)));
                message = 0x2e2e;
                break;
            case 12:
                fn_8015C308(0x17, reinterpret_cast<const void *>(fn_80162A90(0xe)));
                message = 0x2e30;
                break;
            case 13:
                fn_8015C308(0x17, reinterpret_cast<const void *>(fn_80162A90(0xf)));
                message = 0x2e2f;
                break;
            case 14:
                fn_8015C308(0x17, reinterpret_cast<const void *>(fn_80162A90(0x10)));
                message = 0x2e31;
                break;
            case 15:
                fn_8015C308(0x17, reinterpret_cast<const void *>(fn_80162A90(0x11)));
                message = 0x2e32;
                break;
            case 16:
                fn_8015C308(0x17, reinterpret_cast<const void *>(fn_80162A90(0x12)));
                message = 0x2e33;
                break;
            case 17:
                fn_8015C308(0x17, reinterpret_cast<const void *>(fn_80162A90(0x13)));
                message = 0x2e34;
                break;
            case 18:
                fn_8015C308(0x17, reinterpret_cast<const void *>(fn_80162A90(0x14)));
                message = 0x2e35;
                break;
            case 20:
                fn_8015C308(0x17, reinterpret_cast<const void *>(fn_80162A90(0x15)));
                message = 0x2e36;
                break;
            case 19:
                fn_8015C308(0x17, reinterpret_cast<const void *>(fn_80162A90(0x16)));
                message = 0x2e37;
                break;
            case 21:
                fn_8015C308(0x17, reinterpret_cast<const void *>(fn_80162A90(0x17)));
                message = 0x2e38;
                break;
        }
        fn_80250134(message,
                    x + (static_cast<s16>(width) - static_cast<u16>(fn_80250398(message, 1, 0))),
                    y,
                    width,
                    height,
                    color);
    }
}

// TODO Shows the menu again. If arg1 is set, first starts the animations that show the back button and the title.
void fn_80118070(menuRootMenu *menu, BOOL arg1) {
    if (arg1) {
        BOOL visible;
        fn_80253E4C(lbl_8063D540->_084[7], 8, &visible);
        if (!visible) {
            lbl_8063D540->fn_801166A4(7, 1);
            fn_80253DB0(lbl_8063D540->_084[7], 4, 0);
        }
        fn_80253E4C(lbl_8063D540->_084[9], 8, &visible);
        if (!visible) {
            lbl_8063D540->fn_801166A4(9, 1);
            fn_80253DB0(lbl_8063D540->_084[9], 2, 0);
        }
    }
    lbl_8063D540->_220_15 = 1;
    lbl_8063D540->fn_80114A70(true);
}

// TODO Second callback of layout 7: texture of the back button.
void fn_80118138(s16 handle, Unk8025402C *element) {
    int id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 1:
            if (!lbl_8063D540->_220_8) {
                fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(0x1a)));
            }
            break;
    }
}

// TODO Third callback of layout 7: the back button.
void fn_801181B4(s16 handle, Unk802540F8 *element) {
    int id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 0:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(0x63, &quad);
            break;
    }
}

// TODO Second callback of layout 8: darkens an arrow at its end of the list.
void fn_80118224(s16 handle, Unk8025402C *element) {
    int id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 2:
            if (lbl_8063D540->_124 == 0) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
        case 3:
            if (lbl_8063D540->_124 + 6 >= lbl_8063D540->_128) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
    }
}

// TODO Third callback of layout 8: the two arrows.
void fn_801182EC(s16 handle, Unk802540F8 *element) {
    int id;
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

// TODO Second callback of layout 9.
void fn_8011838C(s16 handle, Unk8025402C *element) {}

// TODO Third callback of layout 9: the title of the current menu.
void fn_80118390(s16 handle, Unk802540F8 *element) {
    int id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 1: {
            u32 message;
            switch (lbl_8063D540->_12c) {
                case 1:  message = 0x2b00; break;
                case 2:  message = 0x2b05; break;
                case 3:  message = 0x2b0e; break;
                case 4:  message = 0x3137; break;
                case 5:  message = 0x3138; break;
                case 6:  message = 0x2b15; break;
                case 7:  message = 0x2b1e; break;
                case 8:  message = 0x2b25; break;
                case 9:  message = 0x2b2c; break;
                case 15: message = 0x2f20; break;
                case 16: message = 0x2f22; break;
                case 17: message = 0x2f21; break;
                case 11: message = 0x505e; break;
                case 12: message = 0x505f; break;
                case 13: message = 0; break;
                case 14: message = 0; break;
                case 10: message = 0x5255; break;
                default: message = 0; break;
            }
            if (message != 0) {
                fn_80253EDC(handle, element, 6, &quad);
                s32 width = quad._00[1] - quad._00[0];
                s32 height = quad._10[2] - quad._10[0];
                s32 x = quad._00[0];
                s32 y = quad._10[0];
                u32 color = element->_0c._5 | 0xffffff00;
                fn_80250134(message, x, y, width, height, color);
            }
            break;
        }
    }
}

// TODO Second callback of layout 10: darkens element 8 when variable 0x17E is not 0 and variable 9 is 0.
void fn_8011851C(s16 handle, Unk8025402C *element) {
    int id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 11:
        case 14:
        case 17: fn_80253EB4(handle, element, 1, 0); break;
        case 8:
            if (fn_80162A90(0x17e) != 0 && fn_80162A90(9) == 0) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
    }
}

// TODO Third callback of layout 10: its two buttons.
void fn_801185E0(s16 handle, Unk802540F8 *element) {
    int id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 7: {
            fn_80253EDC(handle, element, 6, &quad);
            s32 x = quad._00[0];
            s32 y = quad._10[0];
            s32 width = quad._00[1] - quad._00[0];
            s32 height = quad._10[2] - quad._10[0];
            u32 color = element->_0c._5 | 0xffffff00;
            fn_80250134(0x2b01, x, y, width, height, color);
        } break;
        case 10: {
            fn_80253EDC(handle, element, 6, &quad);
            s32 x = quad._00[0];
            s32 y = quad._10[0];
            s32 width = quad._00[1] - quad._00[0];
            s32 height = quad._10[2] - quad._10[0];
            u32 color = element->_0c._5 | 0xffffff00;
            fn_80250134(0x2b02, x, y, width, height, color);
        } break;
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

// TODO Second callback of layout 11: hides three elements.
void fn_80118790(s16 handle, Unk8025402C *element) {
    int id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 11:
        case 14:
        case 17: fn_80253EB4(handle, element, 1, 0); break;
    }
}

// TODO Third callback of layout 11: its two buttons.
void fn_8011880C(s16 handle, Unk802540F8 *element) {
    int id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 7: {
            fn_80253EDC(handle, element, 6, &quad);
            s32 x = quad._00[0];
            s32 y = quad._10[0];
            s32 width = quad._00[1] - quad._00[0];
            s32 height = quad._10[2] - quad._10[0];
            u32 color = element->_0c._5 | 0xffffff00;
            fn_80250134(0x2b16, x, y, width, height, color);
        } break;
        case 10: {
            fn_80253EDC(handle, element, 6, &quad);
            s32 x = quad._00[0];
            s32 y = quad._10[0];
            s32 width = quad._00[1] - quad._00[0];
            s32 height = quad._10[2] - quad._10[0];
            u32 color = element->_0c._5 | 0xffffff00;
            fn_80250134(0x2b18, x, y, width, height, color);
        } break;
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

// TODO Second callback of layout 12: hides two elements.
void fn_801189BC(s16 handle, Unk8025402C *element) {
    int id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 11:
        case 14: fn_80253EB4(handle, element, 1, 0); break;
    }
}

// TODO Third callback of layout 12: its two buttons and the value of variable 8.
void fn_80118A2C(s16 handle, Unk802540F8 *element) {
    int id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 7: {
            fn_80253EDC(handle, element, 6, &quad);
            s32 x = quad._00[0];
            s32 y = quad._10[0];
            s32 width = quad._00[1] - quad._00[0];
            s32 height = quad._10[2] - quad._10[0];
            u32 color = element->_0c._5 | 0xffffff00;
            fn_80250134(0x2b1f, x, y, width, height, color);
        } break;
        case 10: {
            fn_80253EDC(handle, element, 6, &quad);
            s32 x = quad._00[0];
            s32 y = quad._10[0];
            s32 width = quad._00[1] - quad._00[0];
            s32 height = quad._10[2] - quad._10[0];
            u32 color = element->_0c._5 | 0xffffff00;
            fn_80250134(0x2b20, x, y, width, height, color);
        } break;
        case 1:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(1, &quad);
            break;
        case 2:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(2, &quad);
            break;
        case 18: {
            fn_80253EDC(handle, element, 6, &quad);
            s32 x = quad._00[0];
            s32 y = quad._10[0];
            s32 width = quad._00[1] - quad._00[0];
            s32 height = quad._10[2] - quad._10[0];
            u32 color = element->_0c._5 | 0xffffff00;
            fn_80250134(0x2b21, x, y, width, height, color);
            fn_8015C308(0xc, reinterpret_cast<const void *>(fn_80162A90(8)));
            fn_80250134(0x2b22, x, y + 0x1f, width, height, color);
            break;
        }
    }
}

// TODO Second callback of layout 13: darkens element 5 while _220_14 is 0.
void fn_80118C84(s16 handle, Unk8025402C *element) {
    int id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 5:
            if (!lbl_8063D540->_220_14) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
    }
}

// TODO Third callback of layout 13: its two buttons.
void fn_80118D00(s16 handle, Unk802540F8 *element) {
    int id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    fn_80253EDC(handle, element, 6, &quad);
    s32 x = quad._00[0];
    s32 y = quad._10[0];
    s32 width = quad._00[1] - quad._00[0];
    s32 height = quad._10[2] - quad._10[0];
    u32 color = element->_0c._5 | 0xffffff00;
    switch (id) {
        case 6:
            if (!lbl_8063D540->_220_14) {
                color = element->_0c._5 | 0x40404000;
            }
            fn_80250134(0x2f27, x, y, width, height, color);
            break;
        case 4: fn_80250134(0x2f28, x, y, width, height, color); break;
        case 1:
            if (lbl_8063D540->_220_14) {
                fn_80059A3C(1, &quad);
            }
            break;
        case 2: fn_80059A3C(2, &quad); break;
    }
}

// TODO Second callback of layout 14: darkens the saves that fn_8011B128 refuses.
void fn_80118E48(s16 handle, Unk8025402C *element) {
    int id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 5:
            if (!fn_8011B128(0)) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
        case 12:
            if (!fn_8011B128(1)) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
        case 19:
            if (!fn_8011B128(2)) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
        case 26:
            if (!fn_8011B128(3)) {
                element->_2 >>= 2;
                element->_3 >>= 2;
                element->_4 >>= 2;
            }
            break;
    }
}

// TODO Third callback of layout 14: like fn_8011670C, with the saves that fn_8011B128 refuses in gray.
void fn_80118F84(s16 handle, Unk802540F8 *element) {
    int id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    fn_80253EDC(handle, element, 6, &quad);
    u8 alpha = element->_0c._5;
    u32 color = alpha | 0xffffff00;
    s32 x = quad._00[0];
    s32 y = quad._10[0];
    s32 width = quad._00[1] - quad._00[0];
    s32 height = quad._10[2] - quad._10[0];
    switch (id) {
        case 6:
            if (!fn_8011B128(0)) {
                color = alpha | 0x3f3f3f00;
            }
            fn_80250134(0x2f29, x, y, width, height, color);
            break;
        case 7:
            if (!lbl_8063D540->_0c8[0]->_0_31) {
                fn_80250134(0x2f35, x, y, width, height, alpha | 0x3f3f3f00);
            }
            break;
        case 8:
            if (lbl_8063D540->_0c8[0]->_0_31) {
                if (!fn_8011B0C8(0)) {
                    color = alpha | 0x3f3f3f00;
                }
                fn_80250134(0x2f2d, x, y, width, height, color);
            }
            break;
        case 9:
            if (lbl_8063D540->_0c8[0]->_0_31) {
                if (!fn_8011B0C8(0)) {
                    color = alpha | 0x3f3f3f00;
                }
                fn_8015C308(0xe, lbl_8063D540->_0c8[0]->_00010._00);
                if (fn_80058BA4() == 4) {
                    x += 0x2d;
                }
                fn_80250134(0x2f30, x, y, width, height, color);
            }
            break;
        case 10:
            if (lbl_8063D540->_0c8[0]->_0_31) {
                if (!fn_8011B0C8(0)) {
                    color = alpha | 0x3f3f3f00;
                }
                fn_80250134(0x2f2e, x, y, width, height, color);
            }
            break;
        case 11:
            if (lbl_8063D540->_0c8[0]->_0_31) {
                if (!fn_8011B0C8(0)) {
                    color = alpha | 0x3f3f3f00;
                }
                fn_8015C308(6, reinterpret_cast<const void *>(static_cast<u32>(lbl_8063D540->_0c8[0]->_8)));
                if (fn_80058BA4() == 4) {
                    x += 0x2d;
                }
                fn_80250134(0x2f31, x, y, width, height, color);
            }
            break;
        case 13:
            if (!fn_8011B128(1)) {
                color = alpha | 0x3f3f3f00;
            }
            fn_80250134(0x2f2a, x, y, width, height, color);
            break;
        case 14:
            if (!lbl_8063D540->_0c8[1]->_0_31) {
                fn_80250134(0x2f35, x, y, width, height, alpha | 0x3f3f3f00);
            }
            break;
        case 15:
            if (lbl_8063D540->_0c8[1]->_0_31) {
                if (!fn_8011B0C8(1)) {
                    color = alpha | 0x3f3f3f00;
                }
                fn_80250134(0x2f2d, x, y, width, height, color);
            }
            break;
        case 16:
            if (lbl_8063D540->_0c8[1]->_0_31) {
                if (!fn_8011B0C8(1)) {
                    color = alpha | 0x3f3f3f00;
                }
                fn_8015C308(0xe, lbl_8063D540->_0c8[1]->_00010._00);
                if (fn_80058BA4() == 4) {
                    x += 0x2d;
                }
                fn_80250134(0x2f30, x, y, width, height, color);
            }
            break;
        case 17:
            if (lbl_8063D540->_0c8[1]->_0_31) {
                if (!fn_8011B0C8(1)) {
                    color = alpha | 0x3f3f3f00;
                }
                fn_80250134(0x2f2e, x, y, width, height, color);
            }
            break;
        case 18:
            if (lbl_8063D540->_0c8[1]->_0_31) {
                if (!fn_8011B0C8(1)) {
                    color = alpha | 0x3f3f3f00;
                }
                fn_8015C308(6, reinterpret_cast<const void *>(static_cast<u32>(lbl_8063D540->_0c8[1]->_8)));
                if (fn_80058BA4() == 4) {
                    x += 0x2d;
                }
                fn_80250134(0x2f31, x, y, width, height, color);
            }
            break;
        case 20:
            if (!fn_8011B128(2)) {
                color = alpha | 0x3f3f3f00;
            }
            fn_80250134(0x2f2b, x, y, width, height, color);
            break;
        case 21:
            if (!lbl_8063D540->_0c8[2]->_0_31) {
                fn_80250134(0x2f35, x, y, width, height, alpha | 0x3f3f3f00);
            }
            break;
        case 22:
            if (lbl_8063D540->_0c8[2]->_0_31) {
                if (!fn_8011B0C8(2)) {
                    color = alpha | 0x3f3f3f00;
                }
                fn_80250134(0x2f2d, x, y, width, height, color);
            }
            break;
        case 23:
            if (lbl_8063D540->_0c8[2]->_0_31) {
                if (!fn_8011B0C8(2)) {
                    color = alpha | 0x3f3f3f00;
                }
                fn_8015C308(0xe, lbl_8063D540->_0c8[2]->_00010._00);
                if (fn_80058BA4() == 4) {
                    x += 0x2d;
                }
                fn_80250134(0x2f30, x, y, width, height, color);
            }
            break;
        case 24:
            if (lbl_8063D540->_0c8[2]->_0_31) {
                if (!fn_8011B0C8(2)) {
                    color = alpha | 0x3f3f3f00;
                }
                fn_80250134(0x2f2e, x, y, width, height, color);
            }
            break;
        case 25:
            if (lbl_8063D540->_0c8[2]->_0_31) {
                if (!fn_8011B0C8(2)) {
                    color = alpha | 0x3f3f3f00;
                }
                fn_8015C308(6, reinterpret_cast<const void *>(static_cast<u32>(lbl_8063D540->_0c8[2]->_8)));
                if (fn_80058BA4() == 4) {
                    x += 0x2d;
                }
                fn_80250134(0x2f31, x, y, width, height, color);
            }
            break;
        case 27:
            if (!fn_8011B128(3)) {
                color = alpha | 0x3f3f3f00;
            }
            fn_80250134(0x2f2c, x, y, width, height, color);
            break;
        case 28:
            if (!lbl_8063D540->_0c8[3]->_0_31) {
                fn_80250134(0x2f35, x, y, width, height, alpha | 0x3f3f3f00);
            }
            break;
        case 29:
            if (lbl_8063D540->_0c8[3]->_0_31) {
                if (!fn_8011B0C8(3)) {
                    color = alpha | 0x3f3f3f00;
                }
                fn_80250134(0x2f2d, x, y, width, height, color);
            }
            break;
        case 30:
            if (lbl_8063D540->_0c8[3]->_0_31) {
                if (!fn_8011B0C8(3)) {
                    color = alpha | 0x3f3f3f00;
                }
                fn_8015C308(0xe, lbl_8063D540->_0c8[3]->_00010._00);
                if (fn_80058BA4() == 4) {
                    x += 0x2d;
                }
                fn_80250134(0x2f30, x, y, width, height, color);
            }
            break;
        case 31:
            if (lbl_8063D540->_0c8[3]->_0_31) {
                if (!fn_8011B0C8(3)) {
                    color = alpha | 0x3f3f3f00;
                }
                fn_80250134(0x2f2e, x, y, width, height, color);
            }
            break;
        case 32:
            if (lbl_8063D540->_0c8[3]->_0_31) {
                if (!fn_8011B0C8(3)) {
                    color = alpha | 0x3f3f3f00;
                }
                fn_8015C308(6, reinterpret_cast<const void *>(static_cast<u32>(lbl_8063D540->_0c8[3]->_8)));
                if (fn_80058BA4() == 4) {
                    x += 0x2d;
                }
                fn_80250134(0x2f31, x, y, width, height, color);
            }
            break;
        case 1: fn_80059A3C(1, &quad); break;
        case 2: fn_80059A3C(2, &quad); break;
        case 3: fn_80059A3C(3, &quad); break;
        case 4: fn_80059A3C(4, &quad); break;
    }
}

// TODO Second callback of layout 15: message 0x2F09, then the number and the labels of the save.
void fn_8011986C(s16 handle, Unk8025402C *element) {
    int id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 5: fn_80253EB4(handle, element, 2, 0x2f09); break;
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

// TODO Third callback of layout 15: the values of the save, yes and no.
void fn_8011999C(s16 handle, Unk802540F8 *element) {
    int id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    fn_80253EDC(handle, element, 6, &quad);
    u32 color = element->_0c._5 | 0xffffff00;
    s32 x = quad._00[0];
    s32 y = quad._10[0];
    s32 width = quad._00[1] - quad._00[0];
    s32 height = quad._10[2] - quad._10[0];
    switch (id) {
        case 12:
            fn_8015C308(0xe, lbl_8063D540->_0d8->_00010._00);
            fn_80250134(0x2f30, x, y, width, height, color);
            break;
        case 11:
            fn_8015C308(6, reinterpret_cast<const void *>(static_cast<u32>(lbl_8063D540->_0d8->_8)));
            fn_80250134(0x2f31, x, y, width, height, color);
            break;
        case 10:
            fn_8015C308(0x68, reinterpret_cast<const void *>(fn_80162A90(8)));
            fn_80250134(0x2f32, x, y, width, height, color);
            break;
        case 1:  fn_80059A3C(3, &quad); break;
        case 2:  fn_80059A3C(4, &quad); break;
        case 14: fn_80250134(0x2efe, x, y, width, height, color); break;
        case 16: fn_80250134(0x2eff, x, y, width, height, color); break;
    }
}

// TODO Second callback of layout 16: like fn_8011986C, with message 0x522E.
void fn_80119B68(s16 handle, Unk8025402C *element) {
    int id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 5: fn_80253EB4(handle, element, 2, 0x522e); break;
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

// TODO Second callback of layout 17: like fn_8011986C, with message 0x2F05.
void fn_80119C98(s16 handle, Unk8025402C *element) {
    int id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 5: fn_80253EB4(handle, element, 2, 0x2f05); break;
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

// TODO Third callback of layouts 16 and 17: the same as fn_8011999C.
void fn_80119DC8(s16 handle, Unk802540F8 *element) {
    int id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    fn_80253EDC(handle, element, 6, &quad);
    u32 color = element->_0c._5 | 0xffffff00;
    s32 x = quad._00[0];
    s32 y = quad._10[0];
    s32 width = quad._00[1] - quad._00[0];
    s32 height = quad._10[2] - quad._10[0];
    switch (id) {
        case 12:
            fn_8015C308(0xe, lbl_8063D540->_0d8->_00010._00);
            fn_80250134(0x2f30, x, y, width, height, color);
            break;
        case 11:
            fn_8015C308(6, reinterpret_cast<const void *>(static_cast<u32>(lbl_8063D540->_0d8->_8)));
            fn_80250134(0x2f31, x, y, width, height, color);
            break;
        case 10:
            fn_8015C308(0x68, reinterpret_cast<const void *>(fn_80162A90(8)));
            fn_80250134(0x2f32, x, y, width, height, color);
            break;
        case 1:  fn_80059A3C(3, &quad); break;
        case 2:  fn_80059A3C(4, &quad); break;
        case 14: fn_80250134(0x2efe, x, y, width, height, color); break;
        case 16: fn_80250134(0x2eff, x, y, width, height, color); break;
    }
}

// TODO Second callback of layout 27: the two answers to the current message.
void fn_80119F94(s16 handle, Unk8025402C *element) {
    int id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 11:
        case 14:
        case 17: fn_80253EB4(handle, element, 1, 0); break;
        case 7:
            switch (lbl_8063D540->_20e) {
                case 0x45d9: fn_80253EB4(handle, element, 2, 0x45da); break;
                case 0x45df: fn_80253EB4(handle, element, 2, 0x45e1); break;
                case 0x462d: fn_80253EB4(handle, element, 2, 0x462e); break;
                case 0x4630:
                case 0x5267: fn_80253EB4(handle, element, 2, 0x4631); break;
                case 0x5056: fn_80253EB4(handle, element, 2, 0x5057); break;
                case 0:
                    switch (lbl_8063D540->_118) {
                        case 0x4639: fn_80253EB4(handle, element, 2, 0x463a); break;
                        case 0x4706: fn_80253EB4(handle, element, 2, 0x463d); break;
                    }
                    break;
            }
            break;
        case 10:
            switch (lbl_8063D540->_20e) {
                case 0x45d9: fn_80253EB4(handle, element, 2, 0x45db); break;
                case 0x45df: fn_80253EB4(handle, element, 2, 0x45e2); break;
                case 0x462d: fn_80253EB4(handle, element, 2, 0x462f); break;
                case 0x4630:
                case 0x5267: fn_80253EB4(handle, element, 2, 0x4632); break;
                case 0x5056: fn_80253EB4(handle, element, 2, 0x5058); break;
                case 0:
                    switch (lbl_8063D540->_118) {
                        case 0x4639: fn_80253EB4(handle, element, 2, 0x463b); break;
                        case 0x4706: fn_80253EB4(handle, element, 2, 0x463e); break;
                    }
                    break;
            }
            break;
    }
}

// TODO Third callback of layout 27: its two buttons.
void fn_8011A250(s16 handle, Unk802540F8 *element) {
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

// TODO Second callback of layout 28: hides four elements.
void fn_8011A2F0(s16 handle, Unk8025402C *element) {
    int id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 5:
        case 8:
        case 11:
        case 14: fn_80253EB4(handle, element, 1, 0); break;
        case 17: break;
    }
}

// TODO Third callback of layout 28: the value of variable 8.
void fn_8011A36C(s16 handle, Unk802540F8 *element) {
    int id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 18: {
            fn_80253EDC(handle, element, 6, &quad);
            u32 color = element->_0c._5 | 0xffffff00;
            s32 x = quad._00[0];
            s32 y = quad._10[0];
            s32 width = quad._00[1] - quad._00[0];
            s32 height = quad._10[2] - quad._10[0];
            fn_80250134(0x2b21, x, y, width, height, color);
            fn_8015C308(0xc, reinterpret_cast<const void *>(fn_80162A90(8)));
            fn_80250134(0x2b22, x, y + 0x1f, width, height, color);
            break;
        }
    }
}

// TODO First callback of layout 29, the pointers: starts the next animation when one is over.
void fn_8011A470(s16 handle) {
    BOOL visible;
    fn_80253E4C(handle, 8, &visible);
    if (visible && fn_80253DD0(handle) == 3) {
        switch (fn_80253DE0(handle)) {
            case 14: fn_80253DB0(handle, 0, 0); break;
            case 1:  fn_80253DB0(handle, 2, 0); break;
            case 3:  fn_80253DB0(handle, 4, 0); break;
            case 5:  fn_80253DB0(handle, 6, 0); break;
            case 7:  fn_80253DB0(handle, 8, 0); break;
            case 9:  fn_80253DB0(handle, 10, 0); break;
            case 11: fn_80253DB0(handle, 12, 0); break;
            case 13: fn_80253DF0(handle, 8, 0); break;
            case 15: fn_80253DB0(handle, 16, 0); break;
            case 17: fn_80253DB0(handle, 18, 0); break;
            case 19: fn_80253DB0(handle, 20, 0); break;
            case 21: fn_80253DB0(handle, 22, 0); break;
            case 23:
            case 24:
            case 25: fn_80253DF0(handle, 8, 0); break;
        }
    }
}

/* 0x8041BE64 */ static u16 lbl_8041BE64[5] = {0x5311, 0x5312, 0x5313, 0x5314, 0x5315};

// Copies a text up to its end, 0 or 0xFFFF 0xFFFF, and skips the codes of two characters.
static inline void copyText(u16 *dest, const u16 *text) {
    u16 *out = dest;
    while (TRUE) {
        u16 character = *text;
        if (character == 0) {
            *out = 0;
            break;
        }
        if (character == 0xffff && text[1] == 0xffff) {
            *out = 0;
            break;
        }
        if (character == 0xffff) {
            text += 2;
        }
        *out++ = *text++;
    }
}

// TODO Compares the text of the save at 0x44 with messages 0x5311 and 0x5312. For the one that fn_8013A818 accepts,
// replaces the text with _260._34 and returns its index. Otherwise returns 0xFFFF.
u16 fn_8011A5F0() {
    u16 text[0x80];
    u16 names[5][0x80];
    Unk8015F6E0 *save = fn_8015F6E0();
    memset(names, 0, sizeof(names));
    memset(text, 0, sizeof(text));
    for (u16 i = 0; i < 2; i++) {
        copyText(names[i], fn_802502F4(lbl_8041BE64[i]));
    }
    copyText(text, save->_00010._34);
    for (u16 i = 0; i < 2; i++) {
        u16 j;
        BOOL equal = TRUE;
        for (j = 0; j < 0x36; j++) {
            if (text[j] != names[i][j]) {
                equal = FALSE;
            }
            if (text[j] == 0) {
                break;
            }
        }
        if (equal && fn_8013A818(i)) {
            for (u16 j = 0; j < 0x36; j++) {
                save->_00010._34[j] = lbl_8063D540->_260._34[j];
            }
            return i;
        }
    }
    return 0xffff;
}

/* 0x8041BE70 */ static u16 lbl_8041BE70[5] = {0x5305, 0x5306, 0x5307, 0x5308, 0x5309};
/* 0x8041BE7C */ static u16 lbl_8041BE7C[5] = {0x2f81, 0x2f82, 0x2f83, 0x2f84, 0x2f85};

// TODO Runs states 0x281 to 0x2A0 of the menu, for the text that fn_8011A5F0 found. Returns whether _0dc is one of
// them, 0x290 excepted.
BOOL fn_8011A970() {
    BOOL result = FALSE;
    switch (lbl_8063D540->_0dc) {
        case 0x281:
            lbl_8063D540->_114 = 4;
            lbl_8063D540->_0dc = 0x282;
            result = TRUE;
            break;
        case 0x282:
            if (lbl_8063D540->_114 != 0xffffffff) {
                result = TRUE;
            } else {
                lbl_8063D540->_0dc = 0x283;
                lbl_8063D540->_114 = 1;
                result = TRUE;
            }
            break;
        case 0x283:
            fn_8015C308(0xe, fn_802502F4(lbl_8041BE70[lbl_8063D540->_318]));
            fn_8025009C(0x530a, 0x28, 0x154, 0, 0, 0xffffffff, 6, 1);
            lbl_8063D540->_114 = 2;
            lbl_8063D540->_0dc = 0x284;
            result = TRUE;
            break;
        case 0x284:
            if (!fn_802502E4(0x530a)) {
                lbl_8063D540->_114 = 1;
                if (fn_80162A90(9) != 0) {
                    lbl_8063D540->_0dc = 0x285;
                } else {
                    lbl_8063D540->_0dc = 0x291;
                }
            }
            result = TRUE;
            break;
        case 0x285:
            fn_8015C308(0xe, fn_802502F4(lbl_8041BE7C[lbl_8063D540->_318]));
            fn_8025009C(0x530b, 0x28, 0x154, 0, 0, 0xffffffff, 6, 1);
            lbl_8063D540->_114 = 2;
            lbl_8063D540->_0dc = 0x286;
            result = TRUE;
            break;
        case 0x286:
            if (!fn_802502E4(0x530b)) {
                lbl_8063D540->_114 = 1;
                lbl_8063D540->_20e = 0x530c;
                lbl_8063D540->_0dc = 0x287;
                lbl_8063D540->_210 = fn_8015F7A0();
                fn_8000B210(0x22a, 0, 1.0f);
            }
            result = TRUE;
            break;
        case 0x287:
            if (fn_8015F7A0() - lbl_8063D540->_210 >= 2.5) {
                lbl_8063D540->_20e = 0;
                if (fn_80162A90(0x51) != 0) {
                    lbl_8063D540->_0dc = 0x288;
                } else {
                    lbl_8063D540->_0dc = 0x28c;
                }
            }
            result = TRUE;
            break;
        case 0x288:
            fn_8015C308(0xe, fn_802502F4(lbl_8041BE7C[lbl_8063D540->_318]));
            fn_8025009C(0x530d, 0x28, 0x154, 0, 0, 0xffffffff, 6, 1);
            lbl_8063D540->_114 = 2;
            lbl_8063D540->_0dc = 0x289;
            result = TRUE;
            break;
        case 0x289:
            if (!fn_802502E4(0x530d)) {
                lbl_8063D540->_114 = 1;
                lbl_8063D540->_0dc = 0x28a;
            }
            result = TRUE;
            break;
        case 0x28a:
            fn_8015C308(0xe, fn_802502F4(lbl_8041BE7C[lbl_8063D540->_318]));
            fn_8025009C(0x530e, 0x28, 0x154, 0, 0, 0xffffffff, 6, 1);
            lbl_8063D540->_114 = 2;
            lbl_8063D540->_0dc = 0x28b;
            result = TRUE;
            break;
        case 0x28b:
            if (!fn_802502E4(0x530e)) {
                lbl_8063D540->_114 = 1;
                lbl_8063D540->_0dc = 0x29e;
            }
            result = TRUE;
            break;
        case 0x28c:
            fn_8015C308(0xe, fn_802502F4(lbl_8041BE7C[lbl_8063D540->_318]));
            fn_8025009C(0x530d, 0x28, 0x154, 0, 0, 0xffffffff, 6, 1);
            lbl_8063D540->_114 = 2;
            lbl_8063D540->_0dc = 0x28d;
            result = TRUE;
            break;
        case 0x28d:
            if (!fn_802502E4(0x530d)) {
                lbl_8063D540->_114 = 1;
                lbl_8063D540->_0dc = 0x28e;
            }
            result = TRUE;
            break;
        case 0x28e:
            fn_8015C308(0xe, fn_802502F4(lbl_8041BE7C[lbl_8063D540->_318]));
            fn_8025009C(0x530f, 0x28, 0x154, 0, 0, 0xffffffff, 6, 1);
            lbl_8063D540->_114 = 2;
            lbl_8063D540->_0dc = 0x28f;
            result = TRUE;
            break;
        case 0x28f:
            if (!fn_802502E4(0x530f)) {
                lbl_8063D540->_114 = 1;
                lbl_8063D540->_0dc = 0x29e;
            }
            result = TRUE;
            break;
        case 0x291:
            fn_8015C308(0xe, fn_802502F4(lbl_8041BE7C[lbl_8063D540->_318]));
            fn_8025009C(0x530b, 0x28, 0x154, 0, 0, 0xffffffff, 6, 1);
            lbl_8063D540->_114 = 2;
            lbl_8063D540->_0dc = 0x292;
            result = TRUE;
            break;
        case 0x292:
            if (!fn_802502E4(0x530b)) {
                lbl_8063D540->_114 = 1;
                lbl_8063D540->_20e = 0x530c;
                lbl_8063D540->_0dc = 0x293;
                lbl_8063D540->_210 = fn_8015F7A0();
                fn_8000B210(0x22a, 0, 1.0f);
            }
            result = TRUE;
            break;
        case 0x293:
            if (fn_8015F7A0() - lbl_8063D540->_210 >= 2.5) {
                lbl_8063D540->_20e = 0;
                lbl_8063D540->_0dc = 0x294;
            }
            result = TRUE;
            break;
        case 0x294:
            fn_8015C308(0xe, fn_802502F4(lbl_8041BE7C[lbl_8063D540->_318]));
            fn_8025009C(0x5310, 0x28, 0x154, 0, 0, 0xffffffff, 6, 1);
            lbl_8063D540->_114 = 2;
            lbl_8063D540->_0dc = 0x295;
            result = TRUE;
            break;
        case 0x295:
            if (!fn_802502E4(0x5310)) {
                lbl_8063D540->_114 = 1;
                lbl_8063D540->_0dc = 0x29e;
            }
            result = TRUE;
            break;
        case 0x296: result = TRUE; break;
        case 0x297: result = TRUE; break;
        case 0x298: result = TRUE; break;
        case 0x299: result = TRUE; break;
        case 0x29a: result = TRUE; break;
        case 0x29b: result = TRUE; break;
        case 0x29c: result = TRUE; break;
        case 0x29d: result = TRUE; break;
        case 0x29e:
            lbl_8063D540->_20e = 0;
            lbl_8063D540->_114 = 4;
            lbl_8063D540->_0dc = 0x29f;
            result = TRUE;
            break;
        case 0x29f:
            if (lbl_8063D540->_114 != 0xffffffff) {
                result = TRUE;
            } else {
                lbl_8063D540->fn_80115ECC(3);
                lbl_8063D540->_0dc = 0x2a0;
                result = TRUE;
            }
            break;
        case 0x2a0:
            if (lbl_8063D540->fn_80115E3C()) {
                result = TRUE;
            } else {
                lbl_8063D540->_220_12 = 0;
                lbl_8063D540->_220_11 = 0;
                lbl_8063D540->_0e1 = 1;
                lbl_8063D540->_0dc = 0x50;
                result = TRUE;
            }
            break;
    }
    return result;
}

// TODO Returns whether the language of the save is the one of fn_80058BA4.
BOOL fn_8011B0C8(u8 arg0) {
    if (arg0 > 3) {
        return FALSE;
    }
    return fn_80058BA4() == lbl_8063D540->_0c8[arg0]->_4;
}

// TODO Returns whether the save exists and fn_8011B0C8 accepts it.
BOOL fn_8011B128(u8 arg0) {
    if (lbl_8063D540->_0c8[arg0]->_0_31 == 1 && fn_8011B0C8(arg0)) {
        return TRUE;
    }
    return FALSE;
}
