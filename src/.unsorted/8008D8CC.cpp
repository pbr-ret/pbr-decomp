#include ".unsorted/8008D8CC.hpp"

#include ".unsorted/800559D4.hpp"
#include ".unsorted/800598F8.hpp"
#include ".unsorted/8005A588.hpp"
#include ".unsorted/8005B4A4.hpp"
#include ".unsorted/8007F8C4.hpp"
#include ".unsorted/8008A2D4.hpp"
#include ".unsorted/800E4234.hpp"
#include ".unsorted/8011C974.hpp"
#include ".unsorted/80158E50.hpp"
#include ".unsorted/80162784.hpp"
#include ".unsorted/80249D38.hpp"
#include ".unsorted/80250F18.hpp"
#include ".unsorted/80253FEC.hpp"
#include "decomp.h"
#include "gs/GScolor.hpp"

#include "common.hpp"

// TODO Name: element callback of lbl_8047AA70[0], the layout of ten choices: a button and an image for each choice
// whose flag is set
void fn_8008D8CC(s16 handle, Unk802540F8 *element) {
    u32 id;
    f32 corners[8];
    Unk8005AF78 uv;
    GStexture *texture;
    uv._0[3][0] = uv._0[1][1] = uv._0[0][0] = uv._0[0][1] = 0.0f;
    uv._0[2][0] = uv._0[3][1] = uv._0[1][0] = uv._0[2][1] = 1.0f;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 0:
            fn_80253EDC(handle, element, 6, corners);
            fn_80059A3C(1, corners);
            break;
        case 1:
            fn_80253EDC(handle, element, 6, corners);
            fn_80059A3C(2, corners);
            break;
        case 2:
            if (fn_80162A90(0x2f) != 0) {
                fn_80253EDC(handle, element, 6, corners);
                fn_80059A3C(3, corners);
            }
            break;
        case 3:
            if (fn_80162A90(0x30) != 0) {
                fn_80253EDC(handle, element, 6, corners);
                fn_80059A3C(4, corners);
            }
            break;
        case 4:
            if (fn_80162A90(0x31) != 0) {
                fn_80253EDC(handle, element, 6, corners);
                fn_80059A3C(5, corners);
            }
            break;
        case 5:
            if (fn_80162A90(0x32) != 0) {
                fn_80253EDC(handle, element, 6, corners);
                fn_80059A3C(6, corners);
            }
            break;
        case 6:
            if (fn_80162A90(0x33) != 0) {
                fn_80253EDC(handle, element, 6, corners);
                fn_80059A3C(7, corners);
            }
            break;
        case 7:
            if (fn_80162A90(0x35) != 0) {
                fn_80253EDC(handle, element, 6, corners);
                fn_80059A3C(8, corners);
            }
            break;
        case 8:
            if (fn_80162A90(0x34) != 0) {
                fn_80253EDC(handle, element, 6, corners);
                fn_80059A3C(9, corners);
            }
            break;
        case 9:
            if (fn_80162A90(0x36) != 0) {
                fn_80253EDC(handle, element, 6, corners);
                fn_80059A3C(10, corners);
            }
            break;
        case 10: {
            u32 fileId;
            if (fn_80162A90(0x2d) != 0) {
                if (fn_80162A90(0x39) == 0) {
                    if (fn_80162A90(0xe) != 0) {
                        fileId = 0x1CDE0C00;
                    } else {
                        fileId = 0x1CDD0C00;
                    }
                } else if (fn_80162A90(0x251) != 0) {
                    fileId = 0x1CDE0C00;
                } else {
                    fileId = 0x1CDF0C00;
                }
            } else {
                fileId = 0;
            }
            texture = fn_8005AC60(0x3EF, fileId);
            fn_80253F04(handle, element, 2, texture);
            fn_80253F04(handle, element, 1, &uv);
            break;
        }
        case 12:
            if (fn_80162A90(0x2e) == 1) {
                if (fn_80162A90(0xf) != 0) {
                    texture = fn_8005AC60(0x3EF, 0x1CDE0C00);
                } else {
                    texture = fn_8005AC60(0x3EF, 0x1CDD0C00);
                }
            } else {
                texture = fn_8005AC60(0x3EF, 0);
            }
            fn_80253F04(handle, element, 2, texture);
            fn_80253F04(handle, element, 1, &uv);
            break;
        case 14:
            if (fn_80162A90(0x2f) == 1) {
                if (fn_80162A90(0x10) != 0) {
                    texture = fn_8005AC60(0x3EF, 0x1CDE0C00);
                } else {
                    texture = fn_8005AC60(0x3EF, 0x1CDD0C00);
                }
            } else {
                texture = fn_8005AC60(0x3EF, 0);
            }
            fn_80253F04(handle, element, 2, texture);
            fn_80253F04(handle, element, 1, &uv);
            break;
        case 16:
            if (fn_80162A90(0x30) == 1) {
                if (fn_80162A90(0x11) != 0) {
                    texture = fn_8005AC60(0x3EF, 0x1CDE0C00);
                } else {
                    texture = fn_8005AC60(0x3EF, 0x1CDD0C00);
                }
            } else {
                texture = fn_8005AC60(0x3EF, 0);
            }
            fn_80253F04(handle, element, 2, texture);
            fn_80253F04(handle, element, 1, &uv);
            break;
        case 18:
            if (fn_80162A90(0x31) == 1) {
                if (fn_80162A90(0x12) != 0) {
                    texture = fn_8005AC60(0x3EF, 0x1CDE0C00);
                } else {
                    texture = fn_8005AC60(0x3EF, 0x1CDD0C00);
                }
            } else {
                texture = fn_8005AC60(0x3EF, 0);
            }
            fn_80253F04(handle, element, 2, texture);
            fn_80253F04(handle, element, 1, &uv);
            break;
        case 20: {
            u32 fileId;
            if (fn_80162A90(0x32) != 0) {
                if (fn_80162A90(0x39) == 0) {
                    if (fn_80162A90(0x13) != 0) {
                        fileId = 0x1CDE0C00;
                    } else {
                        fileId = 0x1CDD0C00;
                    }
                } else if (fn_80162A90(0x257) != 0) {
                    fileId = 0x1CDE0C00;
                } else {
                    fileId = 0x1CDF0C00;
                }
            } else {
                fileId = 0;
            }
            texture = fn_8005AC60(0x3EF, fileId);
            fn_80253F04(handle, element, 2, texture);
            fn_80253F04(handle, element, 1, &uv);
            break;
        }
        case 22:
            if (fn_80162A90(0x33) == 1) {
                if (fn_80162A90(0x14) != 0) {
                    texture = fn_8005AC60(0x3EF, 0x1CDE0C00);
                } else {
                    texture = fn_8005AC60(0x3EF, 0x1CDD0C00);
                }
            } else {
                texture = fn_8005AC60(0x3EF, 0);
            }
            fn_80253F04(handle, element, 2, texture);
            fn_80253F04(handle, element, 1, &uv);
            break;
        case 24:
            if (fn_80162A90(0x35) == 1) {
                if (fn_80162A90(0x16) != 0) {
                    texture = fn_8005AC60(0x3EF, 0x1CDE0C00);
                } else {
                    texture = fn_8005AC60(0x3EF, 0x1CDD0C00);
                }
            } else {
                texture = fn_8005AC60(0x3EF, 0);
            }
            fn_80253F04(handle, element, 2, texture);
            fn_80253F04(handle, element, 1, &uv);
            break;
        case 26: {
            u32 fileId;
            if (fn_80162A90(0x34) == 1) {
                if (fn_80162A90(0x39) == 0) {
                    if (fn_80162A90(0x15) != 0) {
                        fileId = 0x1CDE0C00;
                    } else {
                        fileId = 0x1CDD0C00;
                    }
                } else if (fn_80162A90(0x25a) != 0) {
                    fileId = 0x1CDE0C00;
                } else {
                    fileId = 0x1CDF0C00;
                }
            } else {
                fileId = 0;
            }
            texture = fn_8005AC60(0x3EF, fileId);
            fn_80253F04(handle, element, 2, texture);
            fn_80253F04(handle, element, 1, &uv);
            break;
        }
        case 28: {
            u32 fileId;
            if (fn_80162A90(0x36) != 0) {
                if (fn_80162A90(0x39) == 0) {
                    if (fn_80162A90(0x17) != 0) {
                        fileId = 0x1CDE0C00;
                    } else {
                        fileId = 0x1CDD0C00;
                    }
                } else if (fn_80162A90(0x25c) != 0) {
                    fileId = 0x1CDE0C00;
                } else {
                    fileId = 0x1CDF0C00;
                }
            } else {
                fileId = 0;
            }
            texture = fn_8005AC60(0x3EF, fileId);
            fn_80253F04(handle, element, 2, texture);
            fn_80253F04(handle, element, 1, &uv);
            break;
        }
        case 11:
            if (fn_80162A90(0x2d) == 0) {
                texture = fn_8005AC60(0x3EF, 0);
                fn_80253F04(handle, element, 2, texture);
                fn_80253F04(handle, element, 1, &uv);
            }
            break;
        case 13:
            if (fn_80162A90(0x2e) == 0) {
                texture = fn_8005AC60(0x3EF, 0);
                fn_80253F04(handle, element, 2, texture);
                fn_80253F04(handle, element, 1, &uv);
            }
            break;
        case 15:
            if (fn_80162A90(0x2f) == 0) {
                texture = fn_8005AC60(0x3EF, 0);
                fn_80253F04(handle, element, 2, texture);
                fn_80253F04(handle, element, 1, &uv);
            }
            break;
        case 17:
            if (fn_80162A90(0x30) == 0) {
                texture = fn_8005AC60(0x3EF, 0);
                fn_80253F04(handle, element, 2, texture);
                fn_80253F04(handle, element, 1, &uv);
            }
            break;
        case 19:
            if (fn_80162A90(0x31) == 0) {
                texture = fn_8005AC60(0x3EF, 0);
                fn_80253F04(handle, element, 2, texture);
                fn_80253F04(handle, element, 1, &uv);
            }
            break;
        case 21:
            if (fn_80162A90(0x32) == 0) {
                texture = fn_8005AC60(0x3EF, 0);
                fn_80253F04(handle, element, 2, texture);
                fn_80253F04(handle, element, 1, &uv);
            }
            break;
        case 23:
            if (fn_80162A90(0x33) == 0) {
                texture = fn_8005AC60(0x3EF, 0);
                fn_80253F04(handle, element, 2, texture);
                fn_80253F04(handle, element, 1, &uv);
            }
            break;
        case 25:
            if (fn_80162A90(0x35) == 0) {
                texture = fn_8005AC60(0x3EF, 0);
                fn_80253F04(handle, element, 2, texture);
                fn_80253F04(handle, element, 1, &uv);
            }
            break;
        case 27:
            if (fn_80162A90(0x34) == 0) {
                texture = fn_8005AC60(0x3EF, 0);
                fn_80253F04(handle, element, 2, texture);
                fn_80253F04(handle, element, 1, &uv);
            }
            break;
        case 29:
            if (fn_80162A90(0x36) == 0) {
                texture = fn_8005AC60(0x3EF, 0);
                fn_80253F04(handle, element, 2, texture);
                fn_80253F04(handle, element, 1, &uv);
            }
            break;
    }
}

// TODO Name: element callback of lbl_8047AA70[10], the layout that describes one of the ten choices: its image, or a
// message for the 11th
void fn_8008E3DC(s16 handle, Unk802540F8 *element) {
    s32 id;
    f32 corners[8];
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 0: fn_8009101C(handle, element); break;
        case 2:
            if (lbl_8063ED0C == 11) {
                u32 color;
                fn_80253EDC(handle, element, 6, corners);
                int x = corners[0];
                int y = corners[4];
                int w = corners[1] - corners[0];
                int h = corners[6] - corners[4];
                color = element->_0c._5 | 0xFFFFFF00;
                fn_8015C308(0xE, reinterpret_cast<const void *>(0x2A57));
                fn_80250134(0x2A57, x - 100, y - 20, w, h, color);
            }
            break;
    }
}

// TODO Name: element callback of lbl_8047AA70[11], a layout without anything to draw
void fn_8008E4F0(s16 handle, Unk802540F8 *element) {}

// TODO Name: element callback of lbl_8047AA70[1], the layout that shows _0014 of the object of fn_8011C974: two
// buttons, its image and its messages
void fn_8008E4F4(s16 handle, Unk802540F8 *element) {
    u32 id;
    f32 corners[8];
    Unk8005AF78 uv;
    u32 message = 0;
    uv._0[3][0] = uv._0[1][1] = uv._0[0][0] = uv._0[0][1] = 0.0f;
    uv._0[2][0] = uv._0[3][1] = uv._0[1][0] = uv._0[2][1] = 1.0f;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 12:
            fn_80253EDC(handle, element, 6, corners);
            fn_80059A3C(2, corners);
            break;
        case 14:
            fn_80253EDC(handle, element, 6, corners);
            fn_80059A3C(1, corners);
            break;
        case 7: fn_8009101C(handle, element); break;
        case 1:
            switch (lbl_8063ED90->_0014) {
                case 0:  message = 0x29E6; break;
                case 1:  message = 0x29E7; break;
                case 2:  message = 0x29E8; break;
                case 3:  message = 0x29E9; break;
                case 4:  message = 0x29EA; break;
                case 5:  message = 0x29EB; break;
                case 6:  message = 0x29EC; break;
                case 7:  message = 0x29ED; break;
                case 8:  message = 0x29EE; break;
                case 9:  message = 0x29EF; break;
                case 10: message = 0x29F0; break;
                case 11: message = 0x29F1; break;
                case 12: message = 0x29F2; break;
                case 13: message = 0x29F3; break;
                default: message = 0; break;
            }
            break;
        case 2:
            switch (lbl_8063ED90->_0014) {
                case 0:  message = 0x29F7; break;
                case 1:  message = 0x29F8; break;
                case 2:  message = 0x29F9; break;
                case 3:  message = 0x29FA; break;
                case 4:  message = 0x29FB; break;
                case 5:  message = 0x29FC; break;
                case 6:  message = 0x29FD; break;
                case 7:  message = 0x29FE; break;
                case 8:  message = 0x29FF; break;
                case 9:  message = 0x2A00; break;
                case 10: message = 0x2A01; break;
                case 11: message = 0x2A02; break;
                case 12: message = 0x2A03; break;
                case 13: message = 0x2A04; break;
                default: message = 0; break;
            }
            break;
    }
    if (message != 0) {
        fn_80253EDC(handle, element, 6, corners);
        int x = corners[0] - 10.0f;
        int y = corners[4];
        int w = corners[1] - corners[0];
        int h = corners[6] - corners[4];
        fn_80250134(message, x, y, w, h, element->_0c._5 | 0xFFFFFF00);
    }
}

// TODO Name: element callback of lbl_8047AA70[4], the layout for lbl_8063ED31 == 1: two buttons and the help message
void fn_8008E7A8(s16 handle, Unk802540F8 *element) {
    s32 id;
    f32 corners[8];
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 1:
            fn_80253EDC(handle, element, 6, corners);
            fn_80059A3C(1, corners);
            break;
        case 0:
            fn_80253EDC(handle, element, 6, corners);
            fn_80059A3C(2, corners);
            break;
    }
    if (lbl_8063ED31 == 1) {
        switch (lbl_8063ED0C) {
            case 1: fn_8015C4F4(2, 0x2A44); break;
            case 2: fn_8015C4F4(2, 0x2A45); break;
            case 3: fn_8015C4F4(2, 0x2A57); break;
        }
    }
}

// TODO Name: element callback of lbl_8047AA70[5], the layout for lbl_8063ED31 == 2: two buttons, their centered texts
// and the help message
void fn_8008E8A8(s16 handle, Unk802540F8 *element) {
    s32 id;
    f32 corners[8];
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 1:
            fn_80253EDC(handle, element, 6, corners);
            fn_80059A3C(1, corners);
            break;
        case 0:
            fn_80253EDC(handle, element, 6, corners);
            fn_80059A3C(2, corners);
            break;
        case 3: {
            fn_80253EDC(handle, element, 6, corners);
            u16 textWidth = fn_80250398(0x2A3B, 1, 0);
            s16 w = corners[1] - corners[0];
            s16 h = corners[6] - corners[4];
            fn_80250134(0x2A3B, corners[0] + (w - (s16)textWidth) / 2, corners[4], w, h, element->_0c._5 | 0xFFFFFF00);
            break;
        }
        case 5: {
            fn_80253EDC(handle, element, 6, corners);
            u16 textWidth = fn_80250398(0x2A3C, 1, 0);
            s16 w = corners[1] - corners[0];
            s16 h = corners[6] - corners[4];
            fn_80250134(0x2A3C, corners[0] + (w - (s16)textWidth) / 2, corners[4], w, h, element->_0c._5 | 0xFFFFFF00);
            break;
        }
    }
    if (lbl_8063ED31 == 2) {
        switch (lbl_8063ED0C) {
            case 1: fn_8015C4F4(2, 0x2A3D); break;
            case 2: fn_8015C4F4(2, 0x2A3E); break;
            case 3: fn_8015C4F4(2, 0x2A57); break;
        }
    }
}

// TODO Name: element callback of lbl_8047AA70[6], the layout for lbl_8063ED31 == 3: up to three buttons and the help
// message
void fn_8008EB48(s16 handle, Unk802540F8 *element) {
    s32 id;
    f32 corners[8];
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 0:
            if (fn_8008A4B4()) {
                fn_80253EDC(handle, element, 6, corners);
                fn_80059A3C(1, corners);
            }
            break;
        case 1:
            if (fn_8008A418()) {
                fn_80253EDC(handle, element, 6, corners);
                fn_80059A3C(2, corners);
            }
            break;
        case 2:
            fn_80253EDC(handle, element, 6, corners);
            fn_80059A3C(3, corners);
            break;
        case 11:
            if (lbl_8063EE3C != 0) {
                fn_80253EDC(handle, element, 6, corners);
                fn_80250134(0x2A36,
                            corners[0],
                            corners[4],
                            corners[1] - corners[0],
                            corners[6] - corners[4],
                            element->_0c._5);
            }
            break;
        case 9:
        case 10:
            if (lbl_8063EE3C != 0) {
                element->_0c._4 = 0x80;
                element->_0c._3 = 0x80;
                element->_0c._2 = 0x80;
            }
            break;
    }
    if (lbl_8063ED31 == 3) {
        switch (lbl_8063ED0C) {
            case 1: fn_8015C4F4(2, 0x2A37); break;
            case 2: fn_8015C4F4(2, 0x2A38); break;
            case 3:
                if (lbl_8063EE3C != 0) {
                    fn_8015C4F4(2, 0x5180);
                } else {
                    fn_8015C4F4(2, 0x2A39);
                }
                break;
            case 4: fn_8015C4F4(2, 0x2A57); break;
        }
    }
}

// TODO Name: element callback of lbl_8047AA70[7], the layout for lbl_8063ED31 == 4: two buttons, the second one
// darkened when fn_800E5224(12) is 0, and the help message
void fn_8008ED70(s16 handle, Unk802540F8 *element) {
    s32 id;
    f32 corners[8];
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 3:
        case 5:
            element->_38[4] -= 17.0f;
            element->_38[5] -= 17.0f;
            element->_38[6] -= 17.0f;
            element->_38[7] -= 17.0f;
            break;
    }
    switch (id) {
        case 1:
            fn_80253EDC(handle, element, 6, corners);
            fn_80059A3C(1, corners);
            break;
        case 0:
            fn_80253EDC(handle, element, 6, corners);
            fn_80059A3C(2, corners);
            break;
        case 5: {
            u32 color;
            fn_80253EDC(handle, element, 6, corners);
            if (fn_800E5224(12, -1)) {
                color = element->_0c._5 | 0xFFFFFF00;
            } else {
                color = element->_0c._5 | 0x40404000;
            }
            fn_80253EDC(handle, element, 6, corners);
            fn_80250134(0x2A53, corners[0], corners[4], corners[1] - corners[0], corners[6] - corners[4], color);
            break;
        }
        case 4:
            if (!fn_800E5224(12, -1)) {
                element->_0c._2 = 0x80;
                element->_0c._3 = 0x80;
                element->_0c._4 = 0x80;
            }
            break;
    }
    if (lbl_8063ED31 == 4) {
        switch (lbl_8063ED0C) {
            case 1: fn_8015C4F4(0, 0x2A54); break;
            case 2:
                if (!fn_800E5224(12, -1)) {
                    fn_8015C4F4(0, 0x2A56);
                } else {
                    fn_8015C4F4(0, 0x2A55);
                }
                break;
            case 3: fn_8015C4F4(0, 0x2A57); break;
        }
    }
}

// TODO Name: element callback of lbl_8047AA88[0], the layout of the two teams of four Pokemon, of which three are
// drawn when _0008 is 2
void fn_8008EFEC(s16 handle, Unk802540F8 *element) {
    u32 id;
    f32 corners[8];
    Unk8011C974 *obj = lbl_8063ED90;
    lbl_8063EDEC = 0;
    lbl_8063EDF0 = 13;
    lbl_8063EDF4 = 14;
    lbl_8063EDF8 = 15;
    fn_80253EDC(handle, element, 3, &id);
    BOOL isTwo = lbl_8063ED90->_0008 == 2;
    for (s32 i = lbl_8063EDEC; i < lbl_8063EDEC + 9; i++) {
        if (lbl_8063ECE2 == 0x2E) {
            break;
        }
        if (id == i) {
            if (isTwo && (i - lbl_8063EDEC == 3 || i - lbl_8063EDEC == 7)) {
                break;
            }
            fn_80253EDC(handle, element, 6, corners);
            fn_80059A3C(i + 1, corners);
            break;
        }
    }
    if (isTwo) {
        switch (id) {
            case 0x1C:
            case 0x2C: fn_80253F04(handle, element, 2, NULL); break;
        }
    }
    if (id == 11) {
        fn_80090C54(handle, element, obj->_3bac[0][0]._000._004, 0x51, 0x2A8B);
    }
    if (id == 12) {
        fn_80090C54(handle, element, obj->_3bac[1][0]._000._004, 0x51, 0x2A8B);
    }
    for (s32 i = lbl_8063EDF0; i < lbl_8063EDF0 + 0x10; i += 4) {
        if (id == i) {
            s32 index = (i - lbl_8063EDF0) / 4;
            if (lbl_8063EDBD != 0) {
                if (index != 0) {
                    break;
                }
                index = lbl_8063ED9C - 1;
            }
            if (isTwo && index == 3) {
                break;
            }
            fn_80090D1C(handle, element, Pokemon_GetBoxPokemon(lbl_8063ED90->_575c[0][0]._004[index].mon()));
            break;
        }
    }
    for (s32 i = lbl_8063EDF0 + 0x10; i < lbl_8063EDF0 + 0x20; i += 4) {
        if (id == i) {
            s32 index = (i - lbl_8063EDF0) / 4 - 4;
            if (lbl_8063EDBD != 0) {
                if (index != 0) {
                    break;
                }
                index = lbl_8063EDA0 - 1;
            }
            if (isTwo && index == 3) {
                break;
            }
            fn_80090D1C(handle, element, Pokemon_GetBoxPokemon(lbl_8063ED90->_575c[1][0]._004[index].mon()));
            break;
        }
    }
    for (s32 i = lbl_8063EDF4; i < lbl_8063EDF4 + 0x10; i += 4) {
        if (id == i) {
            s32 index = (i - lbl_8063EDF4) / 4;
            if (lbl_8063EDBD != 0) {
                if (index != 0) {
                    break;
                }
                index = lbl_8063ED9C - 1;
            }
            if (isTwo && index == 3) {
                break;
            }
            fn_80090DB0(handle, element, Pokemon_GetBoxPokemon(lbl_8063ED90->_575c[0][0]._004[index].mon()), 0);
            break;
        }
    }
    for (s32 i = lbl_8063EDF4 + 0x10; i < lbl_8063EDF4 + 0x20; i += 4) {
        if (id == i) {
            s32 index = (i - lbl_8063EDF4) / 4 - 4;
            if (lbl_8063EDBD != 0) {
                if (index != 0) {
                    break;
                }
                index = lbl_8063EDA0 - 1;
            }
            if (isTwo && index == 3) {
                break;
            }
            fn_80090DB0(handle, element, Pokemon_GetBoxPokemon(lbl_8063ED90->_575c[1][0]._004[index].mon()), 0);
            break;
        }
    }
    for (s32 i = lbl_8063EDF8; i < lbl_8063EDF8 + 0x10; i += 4) {
        if (id == i) {
            s32 index = (i - lbl_8063EDF8) / 4;
            if (lbl_8063EDBD != 0) {
                if (index != 0) {
                    break;
                }
                index = lbl_8063ED9C - 1;
            }
            if (isTwo && index == 3) {
                break;
            }
            fn_80090EF8(handle, element, Pokemon_GetBoxPokemon(lbl_8063ED90->_575c[0][0]._004[index].mon()), 0);
            break;
        }
    }
    for (s32 i = lbl_8063EDF8 + 0x10; i < lbl_8063EDF8 + 0x20; i += 4) {
        if (id == i) {
            s32 index = (i - lbl_8063EDF8) / 4 - 4;
            if (lbl_8063EDBD != 0) {
                if (index != 0) {
                    break;
                }
                index = lbl_8063EDA0 - 1;
            }
            if (isTwo && index == 3) {
                break;
            }
            fn_80090EF8(handle, element, Pokemon_GetBoxPokemon(lbl_8063ED90->_575c[1][0]._004[index].mon()), 0);
            break;
        }
    }
}

// TODO Name: element callback of lbl_8047AA88[1], the layout of the opponents: one button and their names
void fn_8008F50C(s16 handle, Unk802540F8 *element) {
    u32 id;
    f32 corners[8];
    fn_80253EDC(handle, element, 3, &id);
    if (id == 16) {
        fn_80253EDC(handle, element, 6, corners);
        fn_80059A3C(1, corners);
    }
    for (s32 i = 0; i < 32; i += 2) {
        if (id == i + 0xC3) {
            u32 message = fn_8008F5E0(i / 2);
            fn_80090C54(handle, element, lbl_8063ED90->_6c0c[i / 2]._000._004, 0x51, message);
            break;
        }
    }
}

// TODO Name: message of the name of an opponent
u32 fn_8008F5E0(u8 index) {
    if (lbl_8063EDE0 == index) {
        fn_8015C308(0x52, lbl_8063ED90->_6c0c[index]._000._004);
        return 0x2AA7;
    }
    fn_8015C308(0x51, lbl_8063ED90->_6c0c[index]._000._004);
    return 0x2AA6;
}

// TODO Name: element callback of lbl_8047AA88[6], the layout of the Pokemon of the player: buttons, names, levels and
// genders
void fn_8008F644(s16 handle, Unk802540F8 *element) {
    s32 id;
    f32 corners[8];
    Unk8011C974 *obj = lbl_8063ED90;
    Unk80058EA0_1FC *mons = lbl_8047B100;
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
        case 11:
        case 17:
        case 23:
        case 29:
        case 35:
        case 41:
            element->_38[0] -= 4.0f;
            element->_38[3] -= 4.0f;
            break;
    }
    if (lbl_8063ED23 == 0) {
        for (u32 i = 0; i < MAX_PARTY_SIZE; i++) {
            if (id == i + 0x33) {
                fn_80253EDC(handle, element, 6, corners);
                if (lbl_8063ED40 >= i + 1) {
                    fn_80059A3C(i + 1, corners);
                }
                break;
            }
        }
    }
    switch (id) {
        case 8: fn_80090C54(handle, element, obj->_3bac[0][0]._000._004, 0x51, 0x2A63); break;
        case 13:
            if (lbl_8063ED40 >= 1) {
                fn_80090D1C(handle, element, mons[0].boxMon());
            }
            break;
        case 11:
            if (lbl_8063ED40 >= 1) {
                fn_80090DB0(handle, element, mons[0].boxMon(), 0);
            }
            break;
        case 10:
            if (lbl_8063ED40 >= 1) {
                fn_80090EF8(handle, element, mons[0].boxMon(), 0);
            }
            break;
        case 19:
            if (lbl_8063ED40 >= 2) {
                fn_80090D1C(handle, element, mons[1].boxMon());
            }
            break;
        case 17:
            if (lbl_8063ED40 >= 2) {
                fn_80090DB0(handle, element, mons[1].boxMon(), 0);
            }
            break;
        case 16:
            if (lbl_8063ED40 >= 2) {
                fn_80090EF8(handle, element, mons[1].boxMon(), 0);
            }
            break;
        case 25:
            if (lbl_8063ED40 >= 3) {
                fn_80090D1C(handle, element, mons[2].boxMon());
            }
            break;
        case 23:
            if (lbl_8063ED40 >= 3) {
                fn_80090DB0(handle, element, mons[2].boxMon(), 0);
            }
            break;
        case 22:
            if (lbl_8063ED40 >= 3) {
                fn_80090EF8(handle, element, mons[2].boxMon(), 0);
            }
            break;
        case 31:
            if (lbl_8063ED40 >= 4) {
                fn_80090D1C(handle, element, mons[3].boxMon());
            }
            break;
        case 29:
            if (lbl_8063ED40 >= 4) {
                fn_80090DB0(handle, element, mons[3].boxMon(), 0);
            }
            break;
        case 28:
            if (lbl_8063ED40 >= 4) {
                fn_80090EF8(handle, element, mons[3].boxMon(), 0);
            }
            break;
        case 37:
            if (lbl_8063ED40 >= 5) {
                fn_80090D1C(handle, element, mons[4].boxMon());
            }
            break;
        case 35:
            if (lbl_8063ED40 >= 5) {
                fn_80090DB0(handle, element, mons[4].boxMon(), 0);
            }
            break;
        case 34:
            if (lbl_8063ED40 >= 5) {
                fn_80090EF8(handle, element, mons[4].boxMon(), 0);
            }
            break;
        case 43:
            if (lbl_8063ED40 >= 6) {
                fn_80090D1C(handle, element, mons[5].boxMon());
            }
            break;
        case 41:
            if (lbl_8063ED40 >= 6) {
                fn_80090DB0(handle, element, mons[5].boxMon(), 0);
            }
            break;
        case 40:
            if (lbl_8063ED40 >= 6) {
                fn_80090EF8(handle, element, mons[5].boxMon(), 0);
            }
            break;
        case 61:
            if (lbl_8063ED23 == 2 && lbl_8063ECE2 < 0x67) {
                fn_8009116C(handle, element, 0x5239);
            }
            break;
    }
}

// TODO Name: element callback of lbl_8047AA88[7], the layout of the Pokemon of the opponent: names, levels and genders
void fn_8008FA68(s16 handle, Unk802540F8 *element) {
    s32 id;
    Unk8011C974 *obj = lbl_8063ED90;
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
        case 11:
        case 17:
        case 23:
        case 29:
        case 35:
        case 41:
            element->_38[0] -= 4.0f;
            element->_38[3] -= 4.0f;
            break;
    }
    switch (id) {
        case 8: fn_80090C54(handle, element, obj->_3bac[1][0]._000._004, 0x51, 0x2A63); break;
        case 13:
            if (lbl_8063ED44 >= 1) {
                fn_80090D1C(handle, element, obj->_3bac[1][0]._1fc[0].boxMon());
            }
            break;
        case 11:
            if (lbl_8063ED44 >= 1) {
                fn_80090DB0(handle, element, obj->_3bac[1][0]._1fc[0].boxMon(), 0x80);
            }
            break;
        case 10:
            if (lbl_8063ED44 >= 1) {
                fn_80090EF8(handle, element, obj->_3bac[1][0]._1fc[0].boxMon(), 0);
            }
            break;
        case 19:
            if (lbl_8063ED44 >= 2) {
                fn_80090D1C(handle, element, obj->_3bac[1][0]._1fc[1].boxMon());
            }
            break;
        case 17:
            if (lbl_8063ED44 >= 2) {
                fn_80090DB0(handle, element, obj->_3bac[1][0]._1fc[1].boxMon(), 0x80);
            }
            break;
        case 16:
            if (lbl_8063ED44 >= 2) {
                fn_80090EF8(handle, element, obj->_3bac[1][0]._1fc[1].boxMon(), 0);
            }
            break;
        case 25:
            if (lbl_8063ED44 >= 3) {
                fn_80090D1C(handle, element, obj->_3bac[1][0]._1fc[2].boxMon());
            }
            break;
        case 23:
            if (lbl_8063ED44 >= 3) {
                fn_80090DB0(handle, element, obj->_3bac[1][0]._1fc[2].boxMon(), 0x80);
            }
            break;
        case 22:
            if (lbl_8063ED44 >= 3) {
                fn_80090EF8(handle, element, obj->_3bac[1][0]._1fc[2].boxMon(), 0);
            }
            break;
        case 31:
            if (lbl_8063ED44 >= 4) {
                fn_80090D1C(handle, element, obj->_3bac[1][0]._1fc[3].boxMon());
            }
            break;
        case 29:
            if (lbl_8063ED44 >= 4) {
                fn_80090DB0(handle, element, obj->_3bac[1][0]._1fc[3].boxMon(), 0x80);
            }
            break;
        case 28:
            if (lbl_8063ED44 >= 4) {
                fn_80090EF8(handle, element, obj->_3bac[1][0]._1fc[3].boxMon(), 0);
            }
            break;
        case 37:
            if (lbl_8063ED44 >= 5) {
                fn_80090D1C(handle, element, obj->_3bac[1][0]._1fc[4].boxMon());
            }
            break;
        case 35:
            if (lbl_8063ED44 >= 5) {
                fn_80090DB0(handle, element, obj->_3bac[1][0]._1fc[4].boxMon(), 0x80);
            }
            break;
        case 34:
            if (lbl_8063ED44 >= 5) {
                fn_80090EF8(handle, element, obj->_3bac[1][0]._1fc[4].boxMon(), 0);
            }
            break;
        case 43:
            if (lbl_8063ED44 >= 6) {
                fn_80090D1C(handle, element, obj->_3bac[1][0]._1fc[5].boxMon());
            }
            break;
        case 41:
            if (lbl_8063ED44 >= 6) {
                fn_80090DB0(handle, element, obj->_3bac[1][0]._1fc[5].boxMon(), 0x80);
            }
            break;
        case 40:
            if (lbl_8063ED44 >= 6) {
                fn_80090EF8(handle, element, obj->_3bac[1][0]._1fc[5].boxMon(), 0);
            }
            break;
        case 61:
            if (lbl_8063ED24 == 0) {
                fn_8009116C(handle, element, 0x5238);
            } else if (lbl_8063ECE2 < 0x67 && lbl_8063ED24 == 2) {
                fn_8009116C(handle, element, 0x5239);
            }
            break;
    }
}

// TODO Name: element callback of lbl_8047AA88[12], the layout of the buttons 20 and 25, active while lbl_8063ED23 is 1
void fn_8008FE48(s16 handle, Unk802540F8 *element) {
    s32 id;
    f32 corners[8];
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 1:
            if (lbl_8063ED23 == 1) {
                fn_80253EDC(handle, element, 6, corners);
                fn_80059A3C(20, corners);
            }
            break;
        case 0:
            if (lbl_8063ED23 == 1) {
                fn_80253EDC(handle, element, 6, corners);
                fn_80059A3C(25, corners);
            }
            break;
    }
}

// TODO Name: element callback of lbl_8047AA88[8], the layout of twelve buttons, with the first Pokemon of the player
void fn_8008FF00(s16 handle, Unk802540F8 *element) {
    u32 id;
    f32 corners[8];
    Unk8005AF78 uv;
    uv._0[3][0] = uv._0[1][1] = uv._0[0][0] = uv._0[0][1] = 0.0f;
    uv._0[2][0] = uv._0[3][1] = uv._0[1][0] = uv._0[2][1] = 1.0f;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 0:
            fn_80253EDC(handle, element, 6, corners);
            fn_80059A3C(1, corners);
            break;
        case 1:
            fn_80253EDC(handle, element, 6, corners);
            fn_80059A3C(2, corners);
            break;
        case 2:
            fn_80253EDC(handle, element, 6, corners);
            fn_80059A3C(3, corners);
            break;
        case 3:
            fn_80253EDC(handle, element, 6, corners);
            fn_80059A3C(4, corners);
            break;
        case 4:
            fn_80253EDC(handle, element, 6, corners);
            fn_80059A3C(5, corners);
            break;
        case 5:
            fn_80253EDC(handle, element, 6, corners);
            fn_80059A3C(6, corners);
            break;
        case 6:
            fn_80253EDC(handle, element, 6, corners);
            fn_80059A3C(7, corners);
            break;
        case 7:
            fn_80253EDC(handle, element, 6, corners);
            fn_80059A3C(8, corners);
            break;
        case 8:
            fn_80253EDC(handle, element, 6, corners);
            fn_80059A3C(9, corners);
            break;
        case 9:
            fn_80253EDC(handle, element, 6, corners);
            fn_80059A3C(10, corners);
            break;
        case 10:
            fn_80253EDC(handle, element, 6, corners);
            fn_80059A3C(11, corners);
            break;
        case 11:
            fn_80253EDC(handle, element, 6, corners);
            fn_80059A3C(12, corners);
            break;
        case 0x34:
        case 0x36:
        case 0x37:
        case 0x39:
        case 0x3C:
            element->_0c._2 = 0x80;
            element->_0c._3 = 0x80;
            element->_0c._4 = 0x80;
            element->_0c._5 = 0xFF;
            break;
        case 13:
            fn_80253F04(handle, element, 2, fn_8005CB24(lbl_8063ED90->_3bac[0][0]._1fc[0].boxMon(), FALSE, &uv));
            fn_80253F04(handle, element, 1, &uv);
            break;
        case 14: {
            u32 color;
            fn_80253EDC(handle, element, 6, corners);
            int x = corners[0];
            int y = corners[4];
            int w = corners[1] - corners[0];
            int h = corners[6] - corners[4];
            color = element->_0c._5 | 0xFFFFFF00;
            u32 width;
            fn_80250134(0x2A71, x, y + 24, w, h, color);
            fn_8015C308(0x15, fn_8005697C(lbl_8063ED90->_3bac[0][0]._1fc[0].boxMon()));
            fn_80250134(0x2A6D, x, y, w, h, color);
            width = fn_80250398(0x2A6D, 0, 0);
            x += (u16)width;
            switch (fn_80056A5C(lbl_8063ED90->_3bac[0][0]._1fc[0].boxMon())) {
                case 2: break;
                case 0:
                    fn_80250134(0x2A6E, x, y, w, h, color);
                    width = fn_80250398(0x2A6E, 0, 0);
                    break;
                case 1:
                    fn_80250134(0x2A6F, x, y, w, h, color);
                    width = fn_80250398(0x2A6F, 0, 0);
                    break;
            }
            x += (u16)width;
            fn_8015C308(0x1B,
                        reinterpret_cast<const void *>(
                            BoxPokemon_GetValue(lbl_8063ED90->_3bac[0][0]._1fc[0].boxMon(), MON_DATA_LEVEL, NULL)));
            fn_80250134(0x2A70, x, y, w, h, color);
            break;
        }
    }
}

// TODO Name: element callback of lbl_8047AA88[13], the layout of the results: one button and the names of the teams
void fn_80090340(s16 handle, Unk802540F8 *element) {
    s32 id;
    f32 corners[8];
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 6:
            fn_80253EDC(handle, element, 6, corners);
            fn_80059A3C(7, corners);
            break;
        case 0x60: fn_80090C54(handle, element, lbl_8063ED90->_3bac[0][0]._000._004, 0x52, 0x2AB8); break;
        case 0x63: fn_80090C54(handle, element, lbl_8063ED90->_6c0c[0]._000._004, 0x51, 0x2AB7); break;
        case 0x66: fn_80090C54(handle, element, lbl_8063ED90->_6c0c[1]._000._004, 0x51, 0x2AB7); break;
        case 0x69: fn_80090C54(handle, element, lbl_8063ED90->_6c0c[2]._000._004, 0x51, 0x2AB7); break;
        case 0x6c: fn_80090C54(handle, element, lbl_8063ED90->_6c0c[3]._000._004, 0x51, 0x2AB7); break;
        case 0x6f: fn_80090C54(handle, element, lbl_8063ED90->_6c0c[4]._000._004, 0x51, 0x2AB7); break;
    }
}

// TODO Name: element callback of lbl_8047AA88[2], the layout of the selected battle: sets the color of the text of
// element 4
void fn_800904C0(s16 handle, Unk802540F8 *element) {
    s32 id;
    fn_80089C20();
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 4:
            GScolor<u8> white(0xFF, 0xFF, 0xFF, 0xFF);
            fn_802505F0(1, white);
            element->_88 |= 1;
            if (handle & 0x8000) {
                GScolor<u8> black(1, 1, 1, 0xFF);
                fn_802505F0(1, black);
            }
            break;
    }
}

// TODO Name: element callback of lbl_8047AA60[4], a layout of two buttons, 1 and 2
void fn_80090588(s16 handle, Unk802540F8 *element) {
    s32 id;
    f32 corners[8];
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 0:
            fn_80253EDC(handle, element, 6, corners);
            fn_80059A3C(1, corners);
            break;
        case 1:
            fn_80253EDC(handle, element, 6, corners);
            fn_80059A3C(2, corners);
            break;
    }
}

// TODO Name: element callback of lbl_8047AA88[9], a layout of two buttons, 33 and 34
void fn_80090628(s16 handle, Unk802540F8 *element) {
    s32 id;
    f32 corners[8];
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 3:
            fn_80253EDC(handle, element, 6, corners);
            fn_80059A3C(33, corners);
            break;
        case 4:
            fn_80253EDC(handle, element, 6, corners);
            fn_80059A3C(34, corners);
            break;
    }
}

// TODO Name: element callback of lbl_8047AA60[2], a layout with the button 30 and a texture of fn_8005A9F8
void fn_800906C8(s16 handle, Unk802540F8 *element) {
    s32 id;
    f32 corners[8];
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 0:
            fn_80253EDC(handle, element, 6, corners);
            fn_80059A3C(30, corners);
            break;
        case 1: {
            Unk8005AF78 uv;
            uv._0[3][0] = uv._0[1][1] = uv._0[0][0] = uv._0[0][1] = 0.0f;
            uv._0[2][0] = uv._0[3][1] = uv._0[1][0] = uv._0[2][1] = 1.0f;
            fn_80253F04(handle, element, 2, fn_8005A9F8(26));
            fn_80253F04(handle, element, 1, &uv);
            break;
        }
    }
}

// TODO Name: element callback of lbl_8047AA60[3], a layout like that of fn_800906C8 with the elements 1 and 2
void fn_800907A0(s16 handle, Unk802540F8 *element) {
    s32 id;
    f32 corners[8];
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 1:
            fn_80253EDC(handle, element, 6, corners);
            fn_80059A3C(30, corners);
            break;
        case 2: {
            Unk8005AF78 uv;
            uv._0[3][0] = uv._0[1][1] = uv._0[0][0] = uv._0[0][1] = 0.0f;
            uv._0[2][0] = uv._0[3][1] = uv._0[1][0] = uv._0[2][1] = 1.0f;
            fn_80253F04(handle, element, 2, fn_8005A9F8(26));
            fn_80253F04(handle, element, 1, &uv);
            break;
        }
    }
}

// TODO Name: element callback of lbl_8047AA60[0], the layout of the title: the message of lbl_8063ECE4
void fn_80090878(s16 handle, Unk802540F8 *element) {
    s32 id;
    f32 corners[8];
    u32 message = 0;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 0: break;
        case 1:
            switch (lbl_8063ECE4) {
                case 0: message = 0xEC7; break;
                case 1: message = 0x2A25; break;
                case 2:
                    message = 0x2AAA;
                    fn_8015C308(0x17, reinterpret_cast<const void *>(lbl_8063ED90->_0016));
                    break;
                case 3: message = 0x2AD7; break;
                case 4: message = 0x2A24; break;
                case 5: message = 0x2A9C; break;
                case 8:
                    message = 0x2A62;
                    fn_8015C308(0x17, reinterpret_cast<const void *>(lbl_8063ED90->_0019));
                    break;
                case 12: message = 0x2A46; break;
                case 13: message = 0x2A3F; break;
                case 14: message = 0x2A3A; break;
                case 18:
                    fn_8015C308(0xE, fn_802502F4(fn_8008A54C()));
                    message = 0x2A30;
                    break;
                case 19: message = 0x2A51; break;
                case 20:
                    if (lbl_8063EDBD != 0) {
                        message = 0x2A94;
                    } else {
                        message = 0x2A8A;
                    }
                    break;
                case 22:
                    fn_8015C308(0x17, reinterpret_cast<const void *>(lbl_8063ED90->_0016));
                    message = 0x2AA5;
                    break;
            }
            if (message != 0) {
                fn_80253EDC(handle, element, 6, corners);
                s16 w = corners[1] - corners[0];
                s16 h = corners[6] - corners[4];
                fn_80250134(message, corners[0], corners[4], w, h, element->_0c._5 | 0xFFFFFF00);
            }
            break;
    }
    if (lbl_8063ECE2 == 0x40) {
        if (lbl_8063ED3C == 1) {
            fn_8015C4F4(0, 0x2AD6);
        } else if (lbl_8063ED3C == 2) {
            fn_8015C4F4(0, 0x523D);
        }
    }
    if (lbl_8063ECE2 == 0x3F && lbl_8063ED3C != 0) {
        fn_8015C4F4(0, 0x2AD5);
    }
}

// TODO Name: element callback of lbl_8047AA60[1], the layout of the dialog: the winner and a help message
void fn_80090AA0(s16 handle, Unk802540F8 *element) {
    u32 id;
    fn_80253EDC(handle, element, 3, &id);
    if (lbl_8063ECE2 == 0x57) {
        if (lbl_8063ED3C == 1) {
            fn_8015C4F4(0, 0x2A9B);
        } else if (lbl_8063ED3C == 2) {
            fn_8015C4F4(0, 0x523C);
        }
    }
    if (id == 1) {
        switch (lbl_8063ED34) {
            case 6:
                element->_0c._24[1] = -100.0f;
                if (lbl_8063ED5C == 1) {
                    fn_80090C54(handle, element, lbl_8063ED90->_3bac[0][0]._000._004, 0x51, 0x2AA3);
                } else if (lbl_8063ED5C == 2) {
                    fn_80090C54(handle, element, lbl_8063ED90->_3bac[1][0]._000._004, 0x51, 0x2AA3);
                }
                break;
        }
    }
}

// TODO Name: element callback of lbl_8047AA60[5] that reads the id of the element and ignores it
void fn_80090B94(s16 handle, Unk802540F8 *element) {
    s32 id;
    fn_80253EDC(handle, element, 3, &id);
}

// TODO Name: element callback of lbl_8047AA60[6], a layout without anything to draw
void fn_80090BC0(s16 handle, Unk802540F8 *element) {}

// TODO Name: draws a whole texture of the archive 0x3EF
void fn_80090BC4(s16 handle, Unk802540F8 *element, u32 fileId) {
    Unk8005AF78 uv;
    uv._0[3][0] = uv._0[1][1] = uv._0[0][0] = uv._0[0][1] = 0.0f;
    uv._0[2][0] = uv._0[3][1] = uv._0[1][0] = uv._0[2][1] = 1.0f;
    fn_80253F04(handle, element, 2, fn_8005AC60(0x3EF, fileId));
    fn_80253F04(handle, element, 1, &uv);
}

// TODO Name: draws a message with a text inserted in it
void fn_80090C54(s16 handle, Unk802540F8 *element, const u16 *text, s32 id, u32 message) {
    f32 corners[8];
    u32 color;
    fn_80253EDC(handle, element, 6, corners);
    int x = corners[0];
    int y = corners[4];
    int w = corners[1] - corners[0];
    int h = corners[6] - corners[4];
    color = element->_0c._5 | 0xFFFFFF00;
    fn_8015C308(id, text);
    fn_80250134(message, x, y, w, h, color);
}

// TODO Name: draws the icon of a Pokemon
void fn_80090D1C(s16 handle, Unk802540F8 *element, BoxPokemon *boxMon) {
    Unk8005AF78 uv;
    uv._0[3][0] = uv._0[1][1] = uv._0[0][0] = uv._0[0][1] = 0.0f;
    uv._0[2][0] = uv._0[3][1] = uv._0[1][0] = uv._0[2][1] = 1.0f;
    fn_80253F04(handle, element, 2, fn_8005CB24(boxMon, FALSE, &uv));
    fn_80253F04(handle, element, 1, &uv);
}

// TODO Name: draws the level of a Pokemon unless arg3 has 0x80, and its gender unless arg3 has 1
void fn_80090DB0(s16 handle, Unk802540F8 *element, BoxPokemon *boxMon, u32 arg3) {
    f32 corners[8];
    u32 color;
    fn_80253EDC(handle, element, 6, corners);
    int x = corners[0];
    int y = corners[4];
    int w = corners[1] - corners[0];
    int h = corners[6] - corners[4];
    color = element->_0c._5 | 0xFFFFFF00;
    if (!(arg3 & 0x80)) {
        fn_8015C308(0x1B, reinterpret_cast<const void *>(BoxPokemon_GetValue(boxMon, MON_DATA_LEVEL, NULL)));
        fn_80250134(0x2A67, x, y, w, h, color);
    }
    if (!(arg3 & 1)) {
        switch (fn_80056A5C(boxMon)) {
            case 2: break;
            case 0: fn_80250134(0x2A65, x + 56, y, w, h, color); break;
            case 1: fn_80250134(0x2A66, x + 56, y, w, h, color); break;
        }
    }
}

// TODO Name: draws the name of a Pokemon with one of three messages
void fn_80090EF8(s16 handle, Unk802540F8 *element, BoxPokemon *boxMon, u32 arg3) {
    f32 corners[8];
    u32 color;
    fn_80253EDC(handle, element, 6, corners);
    int x = corners[0];
    int y = corners[4];
    int w = corners[1] - corners[0];
    int h = corners[6] - corners[4];
    color = element->_0c._5 | 0xFFFFFF00;
    fn_8015C308(0x15, fn_8005697C(boxMon));
    if (arg3 == 0) {
        fn_80250134(0x2A64, x, y, w, h, color);
    } else if (arg3 == 1) {
        fn_80250134(0x2A9E, x, y, w, h, color);
    } else if (arg3 == 2) {
        fn_80250134(0x2AD9, x - 4, y, w, h, color);
    }
}

// TODO Name: draws the image of _0010 of the object of fn_8011C974
void fn_8009101C(s16 handle, Unk802540F8 *element) {
    Unk8005AF78 uv;
    u32 fileId;
    uv._0[3][0] = uv._0[1][1] = uv._0[0][0] = uv._0[0][1] = 0.0f;
    uv._0[2][0] = uv._0[3][1] = uv._0[1][0] = uv._0[2][1] = 1.0f;
    switch (lbl_8063ED90->_0010) {
        case 0x3E8: fileId = 0x235F0C00; break;
        case 0x3E9: fileId = 0x1A180C00; break;
        case 0x3EA: fileId = 0x23600C00; break;
        case 0x3EB: fileId = 0x23610C00; break;
        case 0x3EC: fileId = 0x23620C00; break;
        case 0x3ED: fileId = 0x23630C00; break;
        case 0x3EE: fileId = 0x23640C00; break;
        case 0x3F0: fileId = 0x23660C00; break;
        case 0x3EF: fileId = 0x23650C00; break;
        case 0x3F1: fileId = 0x23670C00; break;
        case 0x3F2: fileId = 0x23680C00; break;
        default:    fileId = 0; break;
    }
    if (lbl_8063ED0C == 11) {
        fileId = 0;
    }
    fn_80253F04(handle, element, 2, fn_8005AC60(0x3EF, fileId));
    fn_80253F04(handle, element, 1, &uv);
}

// TODO Name: draws a message in the middle of an element
void fn_8009116C(s16 handle, Unk802540F8 *element, u32 message) {
    f32 corners[8];
    u32 color = 0xFFFFFFFF;
    fn_80253EDC(handle, element, 6, corners);
    u32 textWidth = fn_80250398(message, 1, 0);
    s16 w = corners[1] - corners[0];
    fn_80250134(message, corners[0] + (w - (s16)(u16)textWidth) / 2, corners[4], w, corners[6] - corners[4], color);
}
