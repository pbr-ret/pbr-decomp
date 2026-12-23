#include ".unsorted/80091268.hpp"

#include ".unsorted/800559D4.hpp"
#include ".unsorted/8005A588.hpp"
#include ".unsorted/8007F8C4.hpp"
#include ".unsorted/8008A2D4.hpp"
#include ".unsorted/8011C974.hpp"
#include ".unsorted/80158E50.hpp"
#include ".unsorted/80162784.hpp"
#include ".unsorted/80249D38.hpp"
#include ".unsorted/80250F18.hpp"
#include ".unsorted/80253FEC.hpp"
#include ".unsorted/8038F1CC.hpp"
#include "decomp.h"

#include "common.hpp"

// TODO Name: text callback of lbl_8047AA70[0] that reads the id of the element and ignores it
void fn_80091268(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
}

// TODO Name: text callback of lbl_8047AA70[10], the layout that describes one of the ten choices: its two messages
void fn_80091294(s16 handle, Unk8025402C *element) {
    u32 id;
    u32 message = 0;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 1:
            if (lbl_8063ED0C == 1) {
                message = 0x29C6;
            }
            if (lbl_8063ED0C == 2) {
                message = 0x29C7;
            }
            if (lbl_8063ED0C == 3) {
                message = 0x29C8;
            }
            if (lbl_8063ED0C == 4) {
                message = 0x29C9;
            }
            if (lbl_8063ED0C == 5) {
                message = 0x29CA;
            }
            if (lbl_8063ED0C == 6) {
                message = 0x29CB;
            }
            if (lbl_8063ED0C == 7) {
                message = 0x29CC;
            }
            if (lbl_8063ED0C == 8) {
                message = 0x29CD;
            }
            if (lbl_8063ED0C == 9) {
                message = 0x29CE;
            }
            if (lbl_8063ED0C == 10) {
                message = 0x29CF;
            }
            break;
        case 2:
            if (lbl_8063ED0C == 1) {
                message = 0x29D1;
            }
            if (lbl_8063ED0C == 2) {
                message = 0x29D2;
            }
            if (lbl_8063ED0C == 3) {
                message = 0x29D3;
            }
            if (lbl_8063ED0C == 4) {
                message = 0x29D4;
            }
            if (lbl_8063ED0C == 5) {
                message = 0x29D5;
            }
            if (lbl_8063ED0C == 6) {
                message = 0x29D6;
            }
            if (lbl_8063ED0C == 7) {
                message = 0x29D7;
            }
            if (lbl_8063ED0C == 8) {
                message = 0x29D8;
            }
            if (lbl_8063ED0C == 9) {
                message = 0x29D9;
            }
            if (lbl_8063ED0C == 10) {
                message = 0x29DA;
            }
            break;
    }
    if (message != 0) {
        fn_80253EB4(handle, element, 2, message);
    }
    if (id == 4 && lbl_8063ED0C == 11) {
        fn_80253EB4(handle, element, 1, 0);
    }
}

// TODO Name: text callback of lbl_8047AA70[11], a layout with no text
void fn_80091440(s16 handle, Unk8025402C *element) {}

// TODO Name: text callback of lbl_8047AA70[1], the layout that shows _0014 of the object of fn_8011C974
void fn_80091444(s16 handle, Unk8025402C *element) {
    s32 id;
    u32 message = 0;
    fn_80253E8C(handle, element, 3, &id);
    u32 first = fn_8008AF50(1);
    u32 second = fn_8008AF50(2);
    switch (id) {
        case 0: message = fn_8008A54C(); break;
        case 3:
            if (first != 0) {
                fn_8015C308(0x17, reinterpret_cast<const void *>(fn_8008AF50(1)));
                message = 0x2A26;
            }
            if (fn_80162A90(0x39) == 1 && lbl_8063ED90->_0010 == 0x3ED) {
                fn_8015C308(0x18, reinterpret_cast<const void *>(fn_8008AF50(4)));
                message = 0x2A28;
            }
            break;
        case 4:
            if (second == 0) {
                fn_80253EB4(handle, element, 2, 0);
            } else {
                fn_8015C308(0x18, reinterpret_cast<const void *>(fn_8008AF50(2)));
                message = 0x2A27;
            }
            break;
        case 5:
            if (first == 0) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 6:
            if (second == 0) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 8:
            if (lbl_8063ED32 == 0) {
                switch (lbl_8063ED0C) {
                    case 2: message = 0x2A29; break;
                    case 1: message = 0x2A2A; break;
                    case 3: message = 0x2A57; break;
                }
            }
            break;
        case 11:
            if (lbl_8063ED32 == 0) {
                message = 0x2A2B;
            }
            break;
        case 12:
            if (lbl_8063ED32 != 0) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 13:
            if (lbl_8063ED32 == 0) {
                message = 0x2A2C;
            }
            break;
        case 14:
        case 18:
            if (lbl_8063ED32 != 0) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 17:
            if (lbl_8063ECE2 == 0xD && lbl_8063ED32 != 0) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
    }
    if (message != 0) {
        fn_80253EB4(handle, element, 2, message);
    }
}

// TODO Name: text callback of lbl_8047AA70[4], the layout of fn_8008E7A8. It has two choices, whose records are left
// out when _0014 is 11.
void fn_800916B8(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 3:
            if (lbl_8063ED90->_0014 == 11) {
                element->_24[1] = -18.0f;
                fn_80253EB4(handle, element, 2, 0x2A40);
            } else {
                fn_80253EB4(handle, element, 2, 0x2A40);
            }
            break;
        case 4:
            if (lbl_8063ED90->_0014 != 11) {
                fn_80253EB4(handle, element, 2, 0x2A42);
            }
            break;
        case 5:
            if (lbl_8063ED90->_0014 != 11) {
                fn_8015C308(0x17, reinterpret_cast<const void *>(fn_8008AF50(1)));
                fn_80253EB4(handle, element, 2, 0x2A43);
            }
            break;
        case 7:
            if (lbl_8063ED90->_0014 == 11) {
                element->_24[1] = -18.0f;
                fn_80253EB4(handle, element, 2, 0x2A41);
            } else {
                fn_80253EB4(handle, element, 2, 0x2A41);
            }
            break;
        case 8:
            if (lbl_8063ED90->_0014 != 11) {
                fn_80253EB4(handle, element, 2, 0x2A42);
            }
            break;
        case 9:
            if (lbl_8063ED90->_0014 != 11) {
                fn_8015C308(0x18, reinterpret_cast<const void *>(fn_8008AF50(2)));
                fn_80253EB4(handle, element, 2, 0x521D);
            }
            break;
    }
}

// TODO Name: text callback of lbl_8047AA70[5], a layout with no text of its own: fn_8008E8A8 draws them
void fn_8009187C(s16 handle, Unk8025402C *element) {}

// TODO Name: text callback of lbl_8047AA70[6], the layout of fn_8008EB48: the choices, darkened when they are not
// allowed
void fn_80091880(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 3:
            if (!fn_8008A4B4()) {
                element->_2 = 0x40;
                element->_3 = 0x40;
                element->_4 = 0x40;
                element->_5 = 0xFF;
            }
            break;
        case 4: fn_80253EB4(handle, element, 2, 0x2A31); break;
        case 5:
            if (lbl_8063ED90->_009a == 1) {
                fn_80253EB4(handle, element, 2, 0x2A33);
            } else if (lbl_8063ED90->_009a == 2) {
                fn_80253EB4(handle, element, 2, 0x2A34);
            } else if (lbl_8063ED90->_009a == 4) {
                fn_80253EB4(handle, element, 2, 0x2A35);
            }
            break;
        case 6:
            if (!fn_8008A418()) {
                element->_2 = 0x40;
                element->_3 = 0x40;
                element->_4 = 0x40;
                element->_5 = 0xFF;
            }
            break;
        case 7: fn_80253EB4(handle, element, 2, 0x2A32); break;
        case 8:
            if (lbl_8063ED90->_0008 == 2) {
                fn_80253EB4(handle, element, 2, 0x4636);
            } else if (lbl_8063ED90->_0008 == 1) {
                fn_80253EB4(handle, element, 2, 0x4637);
            }
            break;
        case 11:
            if (lbl_8063EE3C == 0) {
                fn_80253EB4(handle, element, 2, 0x2A36);
            }
            break;
    }
}

// TODO Name: text callback of lbl_8047AA70[7], the layout of fn_8008ED70: message of element 3
void fn_80091A38(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 3: fn_80253EB4(handle, element, 2, 0x2A52); break;
        case 1:
        case 2:
        case 4:
        case 6: break;
    }
}

// TODO Name: text callback of lbl_8047AA88[0], the layout of the two teams of four Pokemon: the messages, and the
// marks of the selected Pokemon
void fn_80091AB4(s16 handle, Unk8025402C *element) {
    s32 id;
    u32 message = 0;
    s32 selected = lbl_8063ED9C;
    s32 otherSelected = lbl_8063EDA0;
    if (lbl_8063EDBD != 0) {
        selected = 1;
        otherSelected = 1;
    }
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 45:
            if (lbl_8063EDBD == 0) {
                message = 0x2A90;
            }
            break;
        case 57:
            if (lbl_8063EDBD == 0) {
                if (lbl_8063ED0C >= 1 && lbl_8063ED0C <= 4) {
                    message = 0x2A91;
                } else if (lbl_8063ED0C >= 5 && lbl_8063ED0C <= 8) {
                    message = 0x2A92;
                } else if (lbl_8063ED0C == 9) {
                    message = 0x2A93;
                }
            }
            break;
        case 20:
        case 24:
        case 28:
        case 36:
        case 40:
        case 44:
        case 46:
        case 47:
        case 58:
            if (lbl_8063EDBD != 0) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 49:
            if (selected == 1) {
                break;
            }
            fn_80253EB4(handle, element, 1, 0);
        case 50:
            if (selected == 2) {
                break;
            }
            fn_80253EB4(handle, element, 1, 0);
        case 51:
            if (selected == 3) {
                break;
            }
            fn_80253EB4(handle, element, 1, 0);
        case 52:
            if (selected == 4) {
                break;
            }
            fn_80253EB4(handle, element, 1, 0);
        case 53:
            if (otherSelected == 1) {
                break;
            }
            fn_80253EB4(handle, element, 1, 0);
        case 54:
            if (otherSelected == 2) {
                break;
            }
            fn_80253EB4(handle, element, 1, 0);
        case 55:
            if (otherSelected == 3) {
                break;
            }
            fn_80253EB4(handle, element, 1, 0);
        case 56:
            if (otherSelected == 4) {
                break;
            }
            fn_80253EB4(handle, element, 1, 0);
    }
    if (message != 0) {
        fn_80253EB4(handle, element, 2, message);
    }
}

// TODO Name: text callback of lbl_8047AA88[1], the layout of the opponents: the lines of the winners and the message
// of the round
void fn_80091CC8(s16 handle, Unk8025402C *element) {
    u32 id;
    u32 message = 0;
    fn_80253E8C(handle, element, 3, &id);
    if (id == 0xE5 && lbl_8063ECE2 == 0x61) {
        fn_80253EB4(handle, element, 1, 0);
    }
    for (s32 i = 0x4D; i < 0x88; i++) {
        if (id == i) {
            fn_80253EB4(handle, element, 1, 0);
            break;
        }
    }
    switch (id) {
        case 0xE3:
            if (lbl_8063ED90->_0016 == 1) {
                message = 0x2AA8;
            }
            if (lbl_8063ED90->_0016 == 2) {
                message = lbl_8063ED90->_001c[0] == 0 ? 0x2AA8 : 0x2AA9;
            }
            if (lbl_8063ED90->_0016 == 3) {
                message = lbl_8063ED90->_001c[1] == 0 ? 0x2AA8 : 0x2AA9;
            }
            if (lbl_8063ED90->_0016 == 4) {
                message = lbl_8063ED90->_001c[2] == 0 ? 0x2AA8 : 0x2AA9;
            }
            if (lbl_8063ED90->_0016 == 5) {
                if (lbl_8063ED90->_001c[3] == 0) {
                    message = 0x2AA8;
                } else {
                    message = 0x2AA9;
                }
            }
            break;
        case 0x11: {
            GStexture *texture;
            if (lbl_8063ED90->_0016 > 4) {
                texture = fn_8005AC60(0x3EF, 0x1BF60C00);
            } else {
                texture = fn_8005AC60(0x3EF, 0x1BF70C00);
            }
            fn_80253EB4(handle, element, 1, (u32)texture);
            break;
        }
    }
    if (message != 0) {
        fn_80253EB4(handle, element, 2, message);
    }
    switch (id) {
        case 0x88:
        case 0x89:
            if (lbl_8063ED90->_0016 > 1) {
                if (lbl_8063ED90->_0148._0[0] != 0) {
                    fn_80253EB4(handle, element, 1, 0);
                }
            } else {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0x8B:
        case 0x8C:
            if (lbl_8063ED90->_0016 > 1) {
                if (lbl_8063ED90->_0148._0[0] != 1) {
                    fn_80253EB4(handle, element, 1, 0);
                }
            } else {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0x8D:
        case 0x8E:
            if (lbl_8063ED90->_0016 > 1) {
                if (lbl_8063ED90->_0148._0[1] != 2) {
                    fn_80253EB4(handle, element, 1, 0);
                }
            } else {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0x90:
        case 0x91:
            if (lbl_8063ED90->_0016 > 1) {
                if (lbl_8063ED90->_0148._0[1] != 3) {
                    fn_80253EB4(handle, element, 1, 0);
                }
            } else {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0x92:
        case 0x93:
            if (lbl_8063ED90->_0016 > 1) {
                if (lbl_8063ED90->_0148._0[2] != 4) {
                    fn_80253EB4(handle, element, 1, 0);
                }
            } else {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0x95:
        case 0x96:
            if (lbl_8063ED90->_0016 > 1) {
                if (lbl_8063ED90->_0148._0[2] != 5) {
                    fn_80253EB4(handle, element, 1, 0);
                }
            } else {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0x97:
        case 0x98:
            if (lbl_8063ED90->_0016 > 1) {
                if (lbl_8063ED90->_0148._0[3] != 6) {
                    fn_80253EB4(handle, element, 1, 0);
                }
            } else {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0x9A:
        case 0x9B:
            if (lbl_8063ED90->_0016 > 1) {
                if (lbl_8063ED90->_0148._0[3] != 7) {
                    fn_80253EB4(handle, element, 1, 0);
                }
            } else {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0x9C:
        case 0x9D:
            if (lbl_8063ED90->_0016 > 1) {
                if (lbl_8063ED90->_0148._0[4] != 8) {
                    fn_80253EB4(handle, element, 1, 0);
                }
            } else {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0x9F:
        case 0xA0:
            if (lbl_8063ED90->_0016 > 1) {
                if (lbl_8063ED90->_0148._0[4] != 9) {
                    fn_80253EB4(handle, element, 1, 0);
                }
            } else {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0xA1:
        case 0xA2:
            if (lbl_8063ED90->_0016 > 1) {
                if (lbl_8063ED90->_0148._0[5] != 10) {
                    fn_80253EB4(handle, element, 1, 0);
                }
            } else {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0xA4:
        case 0xA5:
            if (lbl_8063ED90->_0016 > 1) {
                if (lbl_8063ED90->_0148._0[5] != 11) {
                    fn_80253EB4(handle, element, 1, 0);
                }
            } else {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0xA6:
        case 0xA7:
            if (lbl_8063ED90->_0016 > 1) {
                if (lbl_8063ED90->_0148._0[6] != 12) {
                    fn_80253EB4(handle, element, 1, 0);
                }
            } else {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0xA9:
        case 0xAA:
            if (lbl_8063ED90->_0016 > 1) {
                if (lbl_8063ED90->_0148._0[6] != 13) {
                    fn_80253EB4(handle, element, 1, 0);
                }
            } else {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0xAB:
        case 0xAC:
            if (lbl_8063ED90->_0016 > 1) {
                if (lbl_8063ED90->_0148._0[7] != 14) {
                    fn_80253EB4(handle, element, 1, 0);
                }
            } else {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0xAE:
        case 0xAF:
            if (lbl_8063ED90->_0016 > 1) {
                if (lbl_8063ED90->_0148._0[7] != 15) {
                    fn_80253EB4(handle, element, 1, 0);
                }
            } else {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0xB0:
            if (lbl_8063ED90->_0016 > 2) {
                if (lbl_8063ED90->_0148._8[0] != 0 && lbl_8063ED90->_0148._8[0] != 1) {
                    fn_80253EB4(handle, element, 1, 0);
                }
            } else {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0xB2:
            if (lbl_8063ED90->_0016 > 2) {
                if (lbl_8063ED90->_0148._8[0] != 2 && lbl_8063ED90->_0148._8[0] != 3) {
                    fn_80253EB4(handle, element, 1, 0);
                }
            } else {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0xB3:
            if (lbl_8063ED90->_0016 > 2) {
                if (lbl_8063ED90->_0148._8[1] != 4 && lbl_8063ED90->_0148._8[1] != 5) {
                    fn_80253EB4(handle, element, 1, 0);
                }
            } else {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0xB5:
            if (lbl_8063ED90->_0016 > 2) {
                if (lbl_8063ED90->_0148._8[1] != 6 && lbl_8063ED90->_0148._8[1] != 7) {
                    fn_80253EB4(handle, element, 1, 0);
                }
            } else {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0xB6:
            if (lbl_8063ED90->_0016 > 2) {
                if (lbl_8063ED90->_0148._8[2] != 8 && lbl_8063ED90->_0148._8[2] != 9) {
                    fn_80253EB4(handle, element, 1, 0);
                }
            } else {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0xB8:
            if (lbl_8063ED90->_0016 > 2) {
                if (lbl_8063ED90->_0148._8[2] != 10 && lbl_8063ED90->_0148._8[2] != 11) {
                    fn_80253EB4(handle, element, 1, 0);
                }
            } else {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0xB9:
            if (lbl_8063ED90->_0016 > 2) {
                if (lbl_8063ED90->_0148._8[3] != 12 && lbl_8063ED90->_0148._8[3] != 13) {
                    fn_80253EB4(handle, element, 1, 0);
                }
            } else {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0xBB:
            if (lbl_8063ED90->_0016 > 2) {
                if (lbl_8063ED90->_0148._8[3] != 14 && lbl_8063ED90->_0148._8[3] != 15) {
                    fn_80253EB4(handle, element, 1, 0);
                }
            } else {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0xBC:
            if (lbl_8063ED90->_0016 > 3) {
                if (lbl_8063ED90->_0148._c[0] != 0 && lbl_8063ED90->_0148._c[0] != 1 &&
                    lbl_8063ED90->_0148._c[0] != 2 && lbl_8063ED90->_0148._c[0] != 3) {
                    fn_80253EB4(handle, element, 1, 0);
                }
            } else {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0xBD:
            if (lbl_8063ED90->_0016 > 3) {
                if (lbl_8063ED90->_0148._c[0] != 4 && lbl_8063ED90->_0148._c[0] != 5 &&
                    lbl_8063ED90->_0148._c[0] != 6 && lbl_8063ED90->_0148._c[0] != 7) {
                    fn_80253EB4(handle, element, 1, 0);
                }
            } else {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0xBE:
            if (lbl_8063ED90->_0016 > 3) {
                if (lbl_8063ED90->_0148._c[1] != 8 && lbl_8063ED90->_0148._c[1] != 9 &&
                    lbl_8063ED90->_0148._c[1] != 10 && lbl_8063ED90->_0148._c[1] != 11) {
                    fn_80253EB4(handle, element, 1, 0);
                }
            } else {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0xBF:
            if (lbl_8063ED90->_0016 > 3) {
                if (lbl_8063ED90->_0148._c[1] != 12 && lbl_8063ED90->_0148._c[1] != 13 &&
                    lbl_8063ED90->_0148._c[1] != 14 && lbl_8063ED90->_0148._c[1] != 15) {
                    fn_80253EB4(handle, element, 1, 0);
                }
            } else {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0xC0:
            if (lbl_8063ED90->_0016 > 4) {
                if (lbl_8063ED90->_001c[3] != 0) {
                    fn_80253EB4(handle, element, 1, 0);
                }
            } else {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0xC2:
            if (lbl_8063ED90->_0016 > 4) {
                if (lbl_8063ED90->_001c[3] == 0) {
                    fn_80253EB4(handle, element, 1, 0);
                }
            } else {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0xC1:
            if (lbl_8063ED90->_0016 <= 4) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0x8A:
            if (lbl_8063ED90->_0016 >= 2) {
                break;
            }
        case 0x8F:
            if (lbl_8063ED90->_0016 >= 2) {
                break;
            }
        case 0x94:
            if (lbl_8063ED90->_0016 >= 2) {
                break;
            }
        case 0x99:
            if (lbl_8063ED90->_0016 >= 2) {
                break;
            }
        case 0x9E:
            if (lbl_8063ED90->_0016 >= 2) {
                break;
            }
        case 0xA3:
            if (lbl_8063ED90->_0016 >= 2) {
                break;
            }
        case 0xA8:
            if (lbl_8063ED90->_0016 >= 2) {
                break;
            }
        case 0xAD:
            if (lbl_8063ED90->_0016 >= 2) {
                break;
            }
        case 0xB1:
            if (lbl_8063ED90->_0016 >= 3) {
                break;
            }
        case 0xB4:
            if (lbl_8063ED90->_0016 >= 3) {
                break;
            }
        case 0xB7:
            if (lbl_8063ED90->_0016 >= 3) {
                break;
            }
        case 0xBA:
            if (lbl_8063ED90->_0016 >= 3) {
                break;
            }
            fn_80253EB4(handle, element, 1, 0);
            break;
    }
}

// TODO Name: text callback of lbl_8047AA88[6], the layout of the Pokemon of the player: the marks of the chosen
// Pokemon, their order and their icons
void fn_80092930(s16 handle, Unk8025402C *element) {
    s32 id;
    GStexture *texture;
    fn_80253E8C(handle, element, 3, &id);
    Unk80058EA0_1FC *mons = lbl_8047B100;
    switch (id) {
        case 0x39:
            if (lbl_8063ED23 == 0) {
                if (lbl_8063ED0C == 1 && lbl_8047AAF8[0] == 0) {
                    fn_80253EB4(handle, element, 2, 0x2A68);
                } else if (lbl_8063ED0C == 1 && lbl_8047AAF8[0] != 0) {
                    fn_80253EB4(handle, element, 2, 0x2A69);
                } else if (lbl_8063ED0C == 2 && lbl_8047AAF8[1] == 0) {
                    fn_80253EB4(handle, element, 2, 0x2A68);
                } else if (lbl_8063ED0C == 2 && lbl_8047AAF8[1] != 0) {
                    fn_80253EB4(handle, element, 2, 0x2A69);
                } else if (lbl_8063ED0C == 3 && lbl_8047AAF8[2] == 0) {
                    fn_80253EB4(handle, element, 2, 0x2A68);
                } else if (lbl_8063ED0C == 3 && lbl_8047AAF8[2] != 0) {
                    fn_80253EB4(handle, element, 2, 0x2A69);
                } else if (lbl_8063ED0C == 4 && lbl_8047AAF8[3] == 0) {
                    fn_80253EB4(handle, element, 2, 0x2A68);
                } else if (lbl_8063ED0C == 4 && lbl_8047AAF8[3] != 0) {
                    fn_80253EB4(handle, element, 2, 0x2A69);
                } else if (lbl_8063ED0C == 5 && lbl_8047AAF8[4] == 0) {
                    fn_80253EB4(handle, element, 2, 0x2A68);
                } else if (lbl_8063ED0C == 5 && lbl_8047AAF8[4] != 0) {
                    fn_80253EB4(handle, element, 2, 0x2A69);
                } else if (lbl_8063ED0C == 6 && lbl_8047AAF8[5] == 0) {
                    fn_80253EB4(handle, element, 2, 0x2A68);
                } else if (lbl_8063ED0C == 6 && lbl_8047AAF8[5] != 0) {
                    fn_80253EB4(handle, element, 2, 0x2A69);
                }
            }
            break;
        case 0x3B:
            if (lbl_8063ED23 == 0) {
                fn_80253EB4(handle, element, 2, 0x2A6A);
            }
            break;
        case 0:
            if (lbl_8063ED23 != 0) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 0x3A:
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
        case 0x3C:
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
        case 0x2D:
            if (lbl_8047AAF8[0] != 0) {
                break;
            }
            fn_80253EB4(handle, element, 1, 0);
        case 0x2E:
            if (lbl_8047AAF8[1] != 0) {
                break;
            }
            fn_80253EB4(handle, element, 1, 0);
        case 0x2F:
            if (lbl_8047AAF8[2] != 0) {
                break;
            }
            fn_80253EB4(handle, element, 1, 0);
        case 0x30:
            if (lbl_8047AAF8[3] != 0) {
                break;
            }
            fn_80253EB4(handle, element, 1, 0);
        case 0x31:
            if (lbl_8047AAF8[4] != 0) {
                break;
            }
            fn_80253EB4(handle, element, 1, 0);
        case 0x32:
            if (lbl_8047AAF8[5] != 0) {
                break;
            }
            fn_80253EB4(handle, element, 1, 0);
            break;
        case 2:
            if (lbl_8063ED18 > 0) {
                texture = fn_8005AC60(0x3EF, 0xBCE0C00);
            } else {
                texture = fn_8005AC60(0x3EF, 0xBCD0C00);
            }
            fn_80253EB4(handle, element, 1, (u32)texture);
            break;
        case 3:
            if (lbl_8063ED18 > 1) {
                texture = fn_8005AC60(0x3EF, 0xBCE0C00);
            } else {
                texture = fn_8005AC60(0x3EF, 0xBCD0C00);
            }
            fn_80253EB4(handle, element, 1, (u32)texture);
            break;
        case 4:
            if (lbl_8063ED18 > 2) {
                texture = fn_8005AC60(0x3EF, 0xBCE0C00);
            } else {
                texture = fn_8005AC60(0x3EF, 0xBCD0C00);
            }
            fn_80253EB4(handle, element, 1, (u32)texture);
            break;
        case 5:
            if (lbl_8063ED18 > 3) {
                texture = fn_8005AC60(0x3EF, 0xBCE0C00);
            } else {
                texture = fn_8005AC60(0x3EF, 0xBCD0C00);
            }
            fn_80253EB4(handle, element, 1, (u32)texture);
            break;
        case 6:
            if (lbl_8063ED18 > 4) {
                texture = fn_8005AC60(0x3EF, 0xBCE0C00);
            } else {
                texture = fn_8005AC60(0x3EF, 0xBCD0C00);
            }
            fn_80253EB4(handle, element, 1, (u32)texture);
            break;
        case 7:
            if (lbl_8063ED18 > 5) {
                texture = fn_8005AC60(0x3EF, 0xBCE0C00);
            } else {
                texture = fn_8005AC60(0x3EF, 0xBCD0C00);
            }
            fn_80253EB4(handle, element, 1, (u32)texture);
            break;
        case 0xC:  fn_80094A80(handle, element, 0); break;
        case 0x12: fn_80094A80(handle, element, 1); break;
        case 0x18: fn_80094A80(handle, element, 2); break;
        case 0x1E: fn_80094A80(handle, element, 3); break;
        case 0x24: fn_80094A80(handle, element, 4); break;
        case 0x2A: fn_80094A80(handle, element, 5); break;
        case 0xE:  fn_8005B294(handle, element, mons[0].boxMon()); break;
        case 0x14: fn_8005B294(handle, element, mons[1].boxMon()); break;
        case 0x1A: fn_8005B294(handle, element, mons[2].boxMon()); break;
        case 0x20: fn_8005B294(handle, element, mons[3].boxMon()); break;
        case 0x26: fn_8005B294(handle, element, mons[4].boxMon()); break;
        case 0x2C: fn_8005B294(handle, element, mons[5].boxMon()); break;
        case 0x3D: fn_80253EB4(handle, element, 2, 0); break;
    }
}

// TODO Name: text callback of lbl_8047AA88[7], the layout of the Pokemon of the opponent: the marks of the chosen
// Pokemon and their icons
void fn_800930FC(s16 handle, Unk8025402C *element) {
    s32 id;
    Unk8005AF78 uv;
    GStexture *texture;
    uv._0[3][0] = uv._0[1][1] = uv._0[0][0] = uv._0[0][1] = 0.0f;
    uv._0[2][0] = uv._0[3][1] = uv._0[1][0] = uv._0[2][1] = 1.0f;
    fn_80253E8C(handle, element, 3, &id);
    Unk8011C974 *obj = lbl_8063ED90;
    switch (id) {
        case 0x2D:
        case 0x2E:
        case 0x2F:
        case 0x30:
        case 0x31:
        case 0x32: fn_80253EB4(handle, element, 1, 0); break;
        case 0x39: fn_80253EB4(handle, element, 2, 0); break;
        case 2:
            if (lbl_8063ED1C > 0) {
                texture = fn_8005AC60(0x3EF, 0xBCE0C00);
            } else {
                texture = fn_8005AC60(0x3EF, 0xBCD0C00);
            }
            fn_80253EB4(handle, element, 1, (u32)texture);
            break;
        case 3:
            if (lbl_8063ED1C > 1) {
                texture = fn_8005AC60(0x3EF, 0xBCE0C00);
            } else {
                texture = fn_8005AC60(0x3EF, 0xBCD0C00);
            }
            fn_80253EB4(handle, element, 1, (u32)texture);
            break;
        case 4:
            if (lbl_8063ED1C > 2) {
                texture = fn_8005AC60(0x3EF, 0xBCE0C00);
            } else {
                texture = fn_8005AC60(0x3EF, 0xBCD0C00);
            }
            fn_80253EB4(handle, element, 1, (u32)texture);
            break;
        case 5:
            if (lbl_8063ED1C > 3) {
                texture = fn_8005AC60(0x3EF, 0xBCE0C00);
            } else {
                texture = fn_8005AC60(0x3EF, 0xBCD0C00);
            }
            fn_80253EB4(handle, element, 1, (u32)texture);
            break;
        case 6:
            if (lbl_8063ED1C > 4) {
                texture = fn_8005AC60(0x3EF, 0xBCE0C00);
            } else {
                texture = fn_8005AC60(0x3EF, 0xBCD0C00);
            }
            fn_80253EB4(handle, element, 1, (u32)texture);
            break;
        case 7:
            if (lbl_8063ED1C > 5) {
                texture = fn_8005AC60(0x3EF, 0xBCE0C00);
            } else {
                texture = fn_8005AC60(0x3EF, 0xBCD0C00);
            }
            fn_80253EB4(handle, element, 1, (u32)texture);
            break;
        case 0xE:  fn_8005B294(handle, element, obj->_3bac[1][0]._1fc[0].boxMon()); break;
        case 0x14: fn_8005B294(handle, element, obj->_3bac[1][0]._1fc[1].boxMon()); break;
        case 0x1A: fn_8005B294(handle, element, obj->_3bac[1][0]._1fc[2].boxMon()); break;
        case 0x20: fn_8005B294(handle, element, obj->_3bac[1][0]._1fc[3].boxMon()); break;
        case 0x26: fn_8005B294(handle, element, obj->_3bac[1][0]._1fc[4].boxMon()); break;
        case 0x2C: fn_8005B294(handle, element, obj->_3bac[1][0]._1fc[5].boxMon()); break;
        case 0x3D: fn_80253EB4(handle, element, 2, 0); break;
    }
}

// TODO Name: text callback of lbl_8047AA88[12], the layout of the buttons 20 and 25
void fn_800933F8(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 4: {
            GStexture *texture;
            if (lbl_8063ED23 == 1) {
                if (lbl_8063ED38 == 0) {
                    texture = fn_8005AC60(0x3EF, 0x27500C00);
                } else if (lbl_8063ED38 == 1) {
                    texture = fn_8005AC60(0x3EF, 0x274F0C00);
                } else if (lbl_8063ED38 == 2) {
                    texture = fn_8005AC60(0x3EF, 0x274E0C00);
                }
                fn_80253EB4(handle, element, 1, (u32)texture);
            } else {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        }
        case 5:
            if (lbl_8063ED23 != 1) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 6:
            if (lbl_8063ED23 != 1) {
                fn_80253EB4(handle, element, 2, 0);
            } else {
                fn_80253EB4(handle, element, 2, 0x2A6B);
            }
            break;
        case 8: fn_80253EB4(handle, element, 1, 0); break;
        case 7:
            fn_80253EB4(handle, element, 2, 0);
            if (lbl_8063ECE2 > 0x67) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
    }
}

// TODO Name: text callback of lbl_8047AA88[14], the layout of lbl_8063ED24: hides the elements 5 and 8, and the text
// of 7
void fn_800935AC(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 7:
            if (lbl_8063ECE2 < 0x67 && lbl_8063ED24 == 2) {
                fn_80253EB4(handle, element, 2, 0);
            }
            break;
        case 5:
        case 8: fn_80253EB4(handle, element, 1, 0); break;
    }
}

// TODO Name: text callback of lbl_8047AA88[8], the layout of twelve buttons: the message of each button and the help
// message
void fn_80093658(s16 handle, Unk8025402C *element) {
    s32 id;
    u32 message = 0;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 0x11: message = 0x2A72; break;
        case 0x14: message = 0x2A73; break;
        case 0x17: message = 0x2A74; break;
        case 0x1A: message = 0x2A75; break;
        case 0x1D: message = 0x2A76; break;
        case 0x20: message = 0x2A77; break;
        case 0x23: message = 0x2A78; break;
        case 0x26: message = 0x2A79; break;
        case 0x29: message = 0x2A7A; break;
        case 0x2C: message = 0x2A7B; break;
        case 0xF:
            switch (lbl_8063ED0C) {
                case 1:  message = 0x2A7E; break;
                case 2:  message = 0x2A7F; break;
                case 3:  message = 0x2A80; break;
                case 4:  message = 0x2A81; break;
                case 5:  message = 0x2A82; break;
                case 6:  message = 0x2A83; break;
                case 7:  message = 0x2A84; break;
                case 8:  message = 0x2A85; break;
                case 9:  message = 0x2A86; break;
                case 10: message = 0x2A87; break;
            }
            break;
        case 0x2E:
        case 0x31:
        case 0x3E:
        case 0x3F: fn_80253EB4(handle, element, 1, 0); break;
    }
    if (message != 0) {
        fn_80253EB4(handle, element, 2, message);
    }
}

// TODO Name: text callback of lbl_8047AA88[13], the layout of the results: the table of the rounds, the wins and the
// rank of each team
void fn_800937C0(s16 handle, Unk8025402C *element) {
    s32 id;
    Unk8005AF78 uv;
    uv._0[3][0] = uv._0[1][1] = uv._0[0][0] = uv._0[0][1] = 0.0f;
    uv._0[2][0] = uv._0[3][1] = uv._0[1][0] = uv._0[2][1] = 1.0f;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 0xD:  fn_80094CE4(handle, element, TRUE, 1, 30, 40); break;
        case 0xE:  fn_80094CE4(handle, element, TRUE, 2, 31, 41); break;
        case 0xF:  fn_80094CE4(handle, element, TRUE, 3, 32, 42); break;
        case 0x10: fn_80094CE4(handle, element, TRUE, 4, 33, 43); break;
        case 0x11: fn_80094CE4(handle, element, TRUE, 5, 34, 44); break;
        case 0x12: fn_80094CE4(handle, element, TRUE, 1, 40, 30); break;
        case 0x13: fn_80094CE4(handle, element, FALSE, 4, 62, 63); break;
        case 0x14: fn_80094CE4(handle, element, FALSE, 5, 66, 67); break;
        case 0x15: fn_80094CE4(handle, element, FALSE, 3, 58, 59); break;
        case 0x16: fn_80094CE4(handle, element, FALSE, 2, 54, 55); break;
        case 0x17: fn_80094CE4(handle, element, TRUE, 2, 41, 31); break;
        case 0x18: fn_80094CE4(handle, element, FALSE, 4, 63, 62); break;
        case 0x19: fn_80094CE4(handle, element, FALSE, 1, 50, 51); break;
        case 0x1A: fn_80094CE4(handle, element, FALSE, 5, 68, 69); break;
        case 0x1B: fn_80094CE4(handle, element, FALSE, 3, 60, 61); break;
        case 0x1C: fn_80094CE4(handle, element, TRUE, 3, 42, 32); break;
        case 0x1D: fn_80094CE4(handle, element, FALSE, 5, 67, 66); break;
        case 0x1E: fn_80094CE4(handle, element, FALSE, 1, 51, 50); break;
        case 0x1F: fn_80094CE4(handle, element, FALSE, 2, 56, 57); break;
        case 0x20: fn_80094CE4(handle, element, FALSE, 4, 64, 65); break;
        case 0x21: fn_80094CE4(handle, element, TRUE, 4, 43, 33); break;
        case 0x22: fn_80094CE4(handle, element, FALSE, 3, 59, 58); break;
        case 0x23: fn_80094CE4(handle, element, FALSE, 5, 69, 68); break;
        case 0x24: fn_80094CE4(handle, element, FALSE, 2, 57, 56); break;
        case 0x25: fn_80094CE4(handle, element, FALSE, 1, 52, 53); break;
        case 0x26: fn_80094CE4(handle, element, TRUE, 5, 44, 34); break;
        case 0x27: fn_80094CE4(handle, element, FALSE, 2, 55, 54); break;
        case 0x28: fn_80094CE4(handle, element, FALSE, 3, 61, 60); break;
        case 0x29: fn_80094CE4(handle, element, FALSE, 4, 65, 64); break;
        case 0x2A: fn_80094CE4(handle, element, FALSE, 1, 53, 52); break;
        case 0x49: fn_80253EB4(handle, element, 2, 0x2AC1); break;
        case 0x4A: fn_80093EF4(handle, element, 0x18, 0x2ABA, fn_80082CA0(0)); break;
        case 0x4B: fn_80093EF4(handle, element, 0x17, 0x2AB9, fn_80082CA0(1)); break;
        case 0x4C: fn_80093EF4(handle, element, 0x17, 0x2AB9, fn_80082CA0(2)); break;
        case 0x4D: fn_80093EF4(handle, element, 0x17, 0x2AB9, fn_80082CA0(3)); break;
        case 0x4E: fn_80093EF4(handle, element, 0x17, 0x2AB9, fn_80082CA0(4)); break;
        case 0x4F: fn_80093EF4(handle, element, 0x17, 0x2AB9, fn_80082CA0(5)); break;
        case 0x50: fn_80253EB4(handle, element, 2, 0x2AC4); break;
        case 0x51: fn_80093EF4(handle, element, 0x18, 0x2ABA, fn_80083184(0)); break;
        case 0x52: fn_80093EF4(handle, element, 0x17, 0x2AB9, fn_80083184(1)); break;
        case 0x53: fn_80093EF4(handle, element, 0x17, 0x2AB9, fn_80083184(2)); break;
        case 0x54: fn_80093EF4(handle, element, 0x17, 0x2AB9, fn_80083184(3)); break;
        case 0x55: fn_80093EF4(handle, element, 0x17, 0x2AB9, fn_80083184(4)); break;
        case 0x56: fn_80093EF4(handle, element, 0x17, 0x2AB9, fn_80083184(5)); break;
        case 0x58: fn_80253EB4(handle, element, 2, 0x2AC7); break;
        case 0x59:
        case 0x61: fn_80253EB4(handle, element, 2, 0x2AB1); break;
        case 0x5A:
        case 0x64: fn_80253EB4(handle, element, 2, 0x2AAC); break;
        case 0x5B:
        case 0x67: fn_80253EB4(handle, element, 2, 0x2AAD); break;
        case 0x5C:
        case 0x6A: fn_80253EB4(handle, element, 2, 0x2AAE); break;
        case 0x5D:
        case 0x6D: fn_80253EB4(handle, element, 2, 0x2AAF); break;
        case 0x5E:
        case 0x70: fn_80253EB4(handle, element, 2, 0x2AB0); break;
        case 7:
            element->_24[1] = 5.5f;
            fn_80253EB4(handle, element, 2, 0x552D);
            break;
        case 8: fn_80253EB4(handle, element, 2, 0x552E); break;
        case 9:
            element->_24[1] = 7.5f;
            fn_80253EB4(handle, element, 2, 0x552F);
            break;
    }
}

// TODO Name: gives an element a text of its own with a number in it. The texts of fn_800937C0 are used in turn.
void fn_80093EF4(s16 handle, Unk8025402C *element, s32 id, u32 message, u32 number) {
    /* 0x8047B7A8 */ static u16 texts[42][10];
    /* 0x8063EE60 */ static s32 next;
    Unk80250F18_88 *value;
    Unk80250F18_88 *text;
    if (++next == 42) {
        next = 0;
    }
    fn_80253E8C(handle, element, 5, &value);
    text = value;
    text->_0 = texts[next];
    fn_8015C308(id, reinterpret_cast<const void *>(number));
    fn_802503D8(message, text->_0);
    text->_4.r = element->_2;
    text->_4.g = element->_3;
    text->_4.b = element->_4;
    text->_4.a = element->_5;
    text->_9 = 0x84;
    fn_80253EB4(handle, element, 2, -2);
}

// TODO Name: gives an element a texture of the archive 0x3EF
void fn_80093FD4(s16 handle, Unk8025402C *element, u32 fileId) {
    fn_80253EB4(handle, element, 1, (u32)fn_8005AC60(0x3EF, fileId));
}

// TODO Name: text callback of lbl_8047AA88[2], the layout of the selected battle: the texts that describe it and the
// two teams
void fn_80094028(s16 handle, Unk8025402C *element) {
    /* 0x8047BAF0 */ static u16 texts[10][32];
    /* 0x80640DCC */ static const u8 lbl_80640DCC[5] = {1, 9, 13, 15, 16};
    s32 id;
    Unk80250F18_88 *value;
    Unk80250F18_88 *text;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 0:
            fn_80253E8C(handle, element, 5, &value);
            text = value;
            text->_0 = texts[0];
            fn_802503D8(fn_8008AB08(), text->_0);
            text->_4.r = 0xFF;
            text->_4.g = element->_3;
            text->_4.b = 0x60;
            text->_4.a = element->_5;
            text->_9 = 0x84;
            fn_80253EB4(handle, element, 2, -2);
            break;
        case 1:
            fn_8015C308(0x17, reinterpret_cast<const void *>(lbl_8063ED90->_0016));
            if (lbl_8063ED90->_0010 == 0x3EC && lbl_8063ED90->_0016 != 0 && lbl_8063ED90->_0016 <= 5) {
                fn_8015C308(0x18, reinterpret_cast<const void *>(lbl_80640DCC[lbl_8063ED90->_0016 - 1]));
            }
            fn_80253EB4(handle, element, 2, fn_8008AC04());
            break;
        case 2:
            element->_24[0] = -150.0f;
            if (lbl_8063ED90->_009a == 1) {
                fn_80253EB4(handle, element, 2, 0x2A5B);
            } else if (lbl_8063ED90->_009a == 2) {
                fn_80253EB4(handle, element, 2, 0x2A5C);
            } else if (lbl_8063ED90->_009a == 4) {
                fn_80253EB4(handle, element, 2, 0x2A5D);
            }
            break;
        case 3:
            if (lbl_8063ED90->_0008 == 2) {
                fn_80253EB4(handle, element, 2, 0x2A5E);
            } else if (lbl_8063ED90->_0008 == 1) {
                fn_80253EB4(handle, element, 2, 0x2A5F);
            }
            break;
        case 4:
            fn_80253E8C(handle, element, 5, &value);
            text = value;
            text->_0 = texts[4];
            fn_802503D8(0x2A5A, text->_0);
            text->_4.r = 0xFF;
            text->_4.g = 0x46;
            text->_4.b = 0x1E;
            text->_4.a = lbl_8063ED88;
            text->_9 = 0x84;
            fn_80253EB4(handle, element, 2, -2);
            break;
        case 5:
            fn_80253E8C(handle, element, 5, &value);
            text = value;
            text->_0 = texts[5];
            if (lbl_8063ED90->_3bac[0][0]._000._1ec == 0xFFFF) {
                fn_8015C308(
                    0x15,
                    fn_802502F4((u16)lbl_8063CE34.speciesData.fn_80391F94(
                        BoxPokemon_GetValue(lbl_8063ED90->_3bac[0][0]._1fc[0].boxMon(), MON_DATA_SPECIES, NULL))));
            } else {
                fn_8015C308(
                    0x15,
                    fn_802502F4((u16)lbl_8063CE34.speciesData.fn_80391F94(lbl_8063ED90->_3bac[0][0]._000._1ec)));
            }
            fn_8015C308(0xE, fn_802502F4(lbl_8063ED90->_3bac[0][0]._000._01c));
            fn_802503D8(0x2A58, text->_0);
            text->_4.r = element->_2;
            text->_4.g = element->_3;
            text->_4.b = element->_4;
            text->_4.a = element->_5;
            text->_9 = 0x84;
            fn_80253EB4(handle, element, 2, -2);
            break;
        case 6:
            fn_80253E8C(handle, element, 5, &value);
            text = value;
            text->_0 = texts[6];
            fn_8015C308(0x51, lbl_8063ED90->_3bac[0][0]._000._004);
            fn_802503D8(0x2A59, text->_0);
            text->_4.r = element->_2;
            text->_4.g = element->_3;
            text->_4.b = element->_4;
            text->_4.a = element->_5;
            text->_9 = 0x84;
            fn_80253EB4(handle, element, 2, -2);
            break;
        case 8:
            fn_80253E8C(handle, element, 5, &value);
            text = value;
            text->_0 = texts[8];
            fn_8015C308(0x15,
                        fn_802502F4((u16)lbl_8063CE34.speciesData.fn_80391F94(
                            BoxPokemon_GetValue(lbl_8063ED90->_3bac[1][0]._1fc[0].boxMon(), MON_DATA_SPECIES, NULL))));
            fn_8015C308(0xE, fn_802502F4(lbl_8063ED90->_3bac[1][0]._000._01c));
            fn_802503D8(0x2A58, text->_0);
            text->_4.r = element->_2;
            text->_4.g = element->_3;
            text->_4.b = element->_4;
            text->_4.a = element->_5;
            text->_9 = 0x84;
            fn_80253EB4(handle, element, 2, -2);
            break;
        case 7:
            fn_80253E8C(handle, element, 5, &value);
            text = value;
            text->_0 = texts[7];
            fn_8015C308(0x51, lbl_8063ED90->_3bac[1][0]._000._004);
            fn_802503D8(0x2A59, text->_0);
            text->_4.r = element->_2;
            text->_4.g = element->_3;
            text->_4.b = element->_4;
            text->_4.a = element->_5;
            text->_9 = 0x84;
            fn_80253EB4(handle, element, 2, -2);
            break;
        case 11: fn_80253EB4(handle, element, 2, 0); break;
        case 12: fn_80253EB4(handle, element, 2, 0); break;
        case 13: fn_80253EB4(handle, element, 2, 0); break;
        case 14: fn_80253EB4(handle, element, 2, 0); break;
        case 15: fn_80253EB4(handle, element, 2, 0); break;
        case 16: fn_80253EB4(handle, element, 2, 0); break;
    }
}

// TODO Name: text callback of lbl_8047AA60[1], the layout of the dialog: its height and its message for each
// lbl_8063ED34
void fn_800945EC(s16 handle, Unk8025402C *element) {
    s32 id;
    u32 message = 0;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 0:
            switch (lbl_8063ED34) {
                case 3:
                case 4: element->_24[3] = 200.0f; break;
                case 5:
                    element->_24[1] = -84.0f;
                    element->_24[3] = 96.0f;
                    break;
                case 6: element->_24[1] = -95.0f; break;
                case 8:
                    element->_24[1] = -68.0f;
                    element->_24[3] = 144.0f;
                    break;
            }
            break;
        case 1:
            switch (lbl_8063ED34) {
                case 4: message = 0x2A97; break;
                case 5:
                    element->_24[1] = -100.0f;
                    message = lbl_8063EE32;
                    fn_8015C308(0x21, lbl_8047B060);
                    break;
                case 7:
                    element->_24[1] = -100.0f;
                    message = 0x2AA4;
                    break;
                case 8:
                    element->_24[1] = -100.0f;
                    if (lbl_8063ED3C == 1) {
                        message = 0x2A9B;
                    } else if (lbl_8063ED3C == 2) {
                        message = 0x523C;
                    }
                    break;
            }
            if (message != 0) {
                fn_80253EB4(handle, element, 2, message);
            }
            break;
    }
}

// TODO Name: text callback of lbl_8047AA60[5] that hides element 0
void fn_80094794(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 0: fn_80253EB4(handle, element, 1, 0); break;
        case 1:
        case 2: break;
    }
}

// TODO Name: text callback of lbl_8047AA60[0], a layout with no text of its own: fn_80090878 draws it
void fn_800947FC(s16 handle, Unk8025402C *element) {}

// TODO Name: text callback of lbl_8047AA60[6], a layout with no text
void fn_80094800(s16 handle, Unk8025402C *element) {}

// TODO Name: text callback of lbl_8047AA60[4], the layout of fn_80090588: the texts of its two buttons
void fn_80094804(s16 handle, Unk8025402C *element) {
    /* 0x8047BD70 */ static u16 lbl_8047BD70[10];
    /* 0x8047BD84 */ static u16 lbl_8047BD84[10];
    s32 id;
    Unk80250F18_88 *value;
    Unk80250F18_88 *text;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 3:
            fn_80253E8C(handle, element, 5, &value);
            text = value;
            text->_0 = lbl_8047BD70;
            fn_802503D8(0x2A95, text->_0);
            text->_4.r = element->_2;
            text->_4.g = element->_3;
            text->_4.b = element->_4;
            text->_4.a = element->_5;
            text->_9 = 0x84;
            fn_80253EB4(handle, element, 2, -2);
            break;
        case 5:
            fn_80253E8C(handle, element, 5, &value);
            text = value;
            text->_0 = lbl_8047BD84;
            fn_802503D8(0x2A96, text->_0);
            text->_4.r = element->_2;
            text->_4.g = element->_3;
            text->_4.b = element->_4;
            text->_4.a = element->_5;
            text->_9 = 0x84;
            fn_80253EB4(handle, element, 2, -2);
            break;
    }
}

// TODO Name: text callback of lbl_8047AA88[9], the layout of fn_80090628, which ignores the id of the element
void fn_80094948(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
}

// TODO Name: moves an element out of the screen and back in, to the right for lbl_8063EDA8 and to the left for
// lbl_8063EDB0
void fn_80094974(u32 index, Unk8025402C *element) {
    if (lbl_8063EDA8[index] != 0) {
        if (lbl_8047B018[index] < 20) {
            element->_24[0] += 64.0f;
        }
        lbl_8047B018[index]++;
        if (lbl_8047B018[index] == 10) {
            element->_24[0] -= 1280.0f;
            lbl_8063ED11 = lbl_8063ED10;
        }
        if (lbl_8047B018[index] == 20) {
            lbl_8047B018[index] = 0;
            lbl_8063EDA8[index] = 0;
        }
    }
    if (lbl_8063EDB0[index] != 0) {
        if (lbl_8047B018[index] < 20) {
            element->_24[0] -= 64.0f;
        }
        lbl_8047B018[index]++;
        if (lbl_8047B018[index] == 10) {
            element->_24[0] += 1280.0f;
            lbl_8063ED11 = lbl_8063ED10;
        }
        if (lbl_8047B018[index] == 20) {
            lbl_8047B018[index] = 0;
            lbl_8063EDB0[index] = 0;
        }
    }
}

// TODO Name: gives an element the number of a chosen Pokemon in the order of the choice, and copies the Pokemon to
// that place of the first two copies of the team
void fn_80094A80(s16 handle, Unk8025402C *element, u8 slot) {
    if (lbl_8063ECE2 >= 0x69 && lbl_8063ECE2 <= 0x6B) {
        return;
    }
    if (lbl_8063ECE2 >= 0x8D && lbl_8063ECE2 <= 0x8F) {
        return;
    }
    if (lbl_8047AAF8[slot] != 0) {
        u32 fileId;
        switch (lbl_8047AAC8[slot]) {
            case 0: fileId = 0xBCF0C00; break;
            case 1: fileId = 0xBD00C00; break;
            case 2: fileId = 0xBD10C00; break;
            case 3: fileId = 0xBD20C00; break;
            case 4: fileId = 0xBD30C00; break;
            case 5: fileId = 0xBD40C00; break;
        }
        fn_80253EB4(handle, element, 1, (u32)fn_8005AC60(0x3EF, fileId));
        if (lbl_8063ED90->_0010 == 0x3F0) {
            lbl_8063ED90->_044c[0][0]._1fc[lbl_8047AAC8[slot]]._00 = lbl_8047B100[slot]._00;
            lbl_8063ED90->_1ffc[0][0]._1fc[lbl_8047AAC8[slot]]._00 = lbl_8047B100[slot]._00;
        } else if (slot <= 5) {
            lbl_8063ED90->_044c[0][0]._1fc[lbl_8047AAC8[slot]]._00 = lbl_8063ED90->_3bac[0][0]._1fc[slot]._00;
            lbl_8063ED90->_1ffc[0][0]._1fc[lbl_8047AAC8[slot]]._00 = lbl_8063ED90->_3bac[0][0]._1fc[slot]._00;
        } else if (lbl_8063ED90->_0010 == 0x3F0) {
            lbl_8063ED90->_044c[0][0]._1fc[lbl_8047AAC8[slot]]._00 = lbl_8063ED90->_3bac[1][0]._1fc[slot - 6]._00;
            lbl_8063ED90->_1ffc[0][0]._1fc[lbl_8047AAC8[slot]]._00 = lbl_8063ED90->_3bac[1][0]._1fc[slot - 6]._00;
        }
    }
}

// TODO Name: gives an element of the table of the rounds the result of a match between two of the six teams, or the
// number of its round when it is not played yet
void fn_80094CE4(s16 handle, Unk8025402C *element, BOOL isWide, s32 round, s32 first, s32 second) {
    if (lbl_8063ED90->_0016 < round + 1) {
        if (isWide) {
            fn_80093EF4(handle, element, 0x18, 0x2ABA, round);
        } else {
            fn_80093EF4(handle, element, 0x17, 0x2AB9, round);
        }
    } else if (lbl_8063ED90->_001c[first] > lbl_8063ED90->_001c[second]) {
        if (isWide) {
            fn_80093FD4(handle, element, 0x210D0C00);
        } else {
            fn_80093FD4(handle, element, 0x210C0C00);
        }
    } else if (lbl_8063ED90->_001c[first] < lbl_8063ED90->_001c[second]) {
        if (isWide) {
            fn_80093FD4(handle, element, 0x210B0C00);
        } else {
            fn_80093FD4(handle, element, 0x210A0C00);
        }
    } else if (lbl_8063ED90->_001c[first] == lbl_8063ED90->_001c[second]) {
        if (isWide) {
            fn_80093FD4(handle, element, 0x210F0C00);
        } else {
            fn_80093FD4(handle, element, 0x210E0C00);
        }
    }
}
