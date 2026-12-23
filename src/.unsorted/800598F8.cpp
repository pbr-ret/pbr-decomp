#include ".unsorted/800598F8.hpp"

#include ".unsorted/8000748C.hpp"
#include ".unsorted/8000ADC0.hpp"
#include ".unsorted/80050324.hpp"
#include ".unsorted/800559D4.hpp"
#include ".unsorted/8011E1FC.hpp"
#include ".unsorted/8015D390.hpp"
#include ".unsorted/801E07E8.hpp"
#include ".unsorted/80250F18.hpp"
#include "gs/GSinput.hpp"
#include "gs/GSrender.hpp"
#include "main.hpp"

#include "common.hpp"

// For each button that repeats while it is held: 1 until the first repeat, which takes longer.
/* 0x8063D4A8 */ static u8 lbl_8063D4A8 = 1;
/* 0x8063D4A9 */ static u8 lbl_8063D4A9 = 1;
/* 0x8063D4AA */ static u8 lbl_8063D4AA = 1;
/* 0x8063D4AB */ static u8 lbl_8063D4AB = 1;
/* 0x8063D4AC */ static u8 lbl_8063D4AC = 1;
/* 0x8063D4AD */ static u8 lbl_8063D4AD = 1;
// _4c of the fn_8015F690 object for which the buttons below are set.
/* 0x8063D4AE */ static u8 lbl_8063D4AE = 0xFF;

// Updates since the button was pressed or repeated: up, down, left, right, choose and return.
/* 0x8063EB76 */ static u8 lbl_8063EB76;
/* 0x8063EB77 */ static u8 lbl_8063EB77;
/* 0x8063EB78 */ static u8 lbl_8063EB78;
/* 0x8063EB79 */ static u8 lbl_8063EB79;
/* 0x8063EB7A */ static u8 lbl_8063EB7A;
/* 0x8063EB7B */ static u8 lbl_8063EB7B;
// Cleared to ignore the choose and return buttons until they are pressed.
/* 0x8063EB7C */ static u8 lbl_8063EB7C;
/* 0x8063EB7D */ static u8 lbl_8063EB7D;
// The WPAD buttons that stand for left, right, down, up, choose and return.
/* 0x8063EB80 */ static u32 lbl_8063EB80;
/* 0x8063EB84 */ static u32 lbl_8063EB84;
/* 0x8063EB88 */ static u32 lbl_8063EB88;
/* 0x8063EB8C */ static u32 lbl_8063EB8C;
/* 0x8063EB90 */ static u32 lbl_8063EB90;
/* 0x8063EB94 */ static u32 lbl_8063EB94;
// Ids of the current button, of the last one under the pointer and of the one under the pointer.
/* 0x8063EB98 */ static int lbl_8063EB98;
/* 0x8063EB9C */ static int lbl_8063EB9C;
/* 0x8063EBA0 */ static int lbl_8063EBA0;
// Set to draw the pointers.
/* 0x8063EBA4 */ static u8 lbl_8063EBA4;
/* 0x8063EBA8 */ static Unk8015F690 *lbl_8063EBA8;
// Id of the button that has the return sound.
/* 0x8063EBAC */ static u8 lbl_8063EBAC;

/* 0x804766D8 */ static Unk800513B8 lbl_804766D8;
// For each button, the button to select when the pointer is on it, or 0 for itself.
/* 0x804778A0 */ static u16 lbl_804778A0[100];

// TODO Name: removes every button. An argument of 0 ignores the choose or return button until it is pressed.
void fn_800598F8(int arg0, int arg1) {
    lbl_8063EB98 = 0;
    lbl_8063EB9C = 0;
    lbl_8063EBA0 = 0;
    Unk80058FD4 quad;
    quad._00[0] = quad._00[1] = quad._00[2] = quad._00[3] = quad._10[0] = quad._10[1] = quad._10[2] = quad._10[3] =
        0.0f;
    for (u32 i = 0; i < 100; i++) {
        lbl_804766D8.fn_80051AC0(i, &quad);
        lbl_804766D8.fn_80051F90(i, 0, 0, 0, 0);
    }
    lbl_8063EB7C = arg0;
    lbl_8063EB7D = arg1;
    lbl_8063EBAC = 0;
}

// TODO Name
void fn_800599C0(u8 arg0) {
    lbl_8063EBAC = arg0;
}

// TODO Name: sets the buttons to go to from the button id, and the one to select when the pointer is on it.
void fn_800599C8(int id, u16 up, u16 left, u16 right, u16 down, int arg5) {
    lbl_804766D8.fn_80051F90(id, up, left, right, down);
    lbl_804778A0[id] = arg5;
}

// TODO Name: sets the corners of a button. Most callers pass the result of the layout query 6, which starts with the
// quad.
void fn_80059A3C(int id, void *quad) {
    lbl_804766D8.fn_80051AC0(id, static_cast<Unk80058FD4 *>(quad));
}

// TODO Name: gives the corners of a button.
void fn_80059A54(int id, void *quad) {
    lbl_804766D8.fn_80051B14(id, static_cast<Unk80058FD4 *>(quad));
}

// TODO Name: reads the buttons of the controller channel for a menu. arg1 is the button to select first, or a channel
// for the flags from 0x01000000 up. Returns the id of the button that became the current one, or 0. The id has the bit
// 0x80000000 when the button is chosen, and also 0x4000 for a return (flag 0x40). -1 is a return (flag 0x1).
u32 fn_80059A6C(u32 flags, int arg1, int channel, int arg3) {
    GSinputDevice *other;
    int result = 0;
    if (flags & 0x20000000) {
        u32 type;
        if (WPADProbe(arg1, &type) != WPAD_ERR_NONE) {
            return 0;
        }
        if (type == WPAD_DEV_NOT_SUPPORTED || type == WPAD_DEV_NOT_FOUND || type == WPAD_DEV_UNKNOWN) {
            return 0;
        }
        return 1;
    }
    if (fn_801E07E8()) {
        return 0;
    }
    if (fn_80007084()) {
        return 0;
    }
    if (GSrender::sInstance->getHomeMenuActive()) {
        return 0;
    }
    if (arg3) {
        fn_800074D4();
    }
    GSinputDevice *device = GSinput::getDevice(channel);
    if (device == NULL) {
        return 0;
    }
    if (fn_8012EFC8()) {
        return 0;
    }
    if (flags & 0x80000000) {
        other = GSinput::getDevice(arg1);
        if (other == NULL) {
            return 0;
        }
        return other->mButtonsDown & ~WPAD_BUTTON_HOME;
    }
    if (flags & 0x40000000) {
        other = GSinput::getDevice(arg1);
        if (other == NULL) {
            return 0;
        }
        return other->mButtons & ~WPAD_BUTTON_HOME;
    }

    if (lbl_8063EBA8 == NULL) {
        lbl_8063EBA8 = fn_8015F690();
    }
    if (lbl_8063D4AE != lbl_8063EBA8->_4c) {
        lbl_8063D4AE = lbl_8063EBA8->_4c;
        switch (lbl_8063D4AE) {
            case 0:
                lbl_8063EB80 = WPAD_BUTTON_LEFT;
                lbl_8063EB84 = WPAD_BUTTON_RIGHT;
                lbl_8063EB88 = WPAD_BUTTON_DOWN;
                lbl_8063EB8C = WPAD_BUTTON_UP;
                lbl_8063EB90 = WPAD_BUTTON_A;
                lbl_8063EB94 = WPAD_BUTTON_B;
                break;
            case 1:
                lbl_8063EB80 = WPAD_BUTTON_LEFT;
                lbl_8063EB84 = WPAD_BUTTON_RIGHT;
                lbl_8063EB88 = WPAD_BUTTON_DOWN;
                lbl_8063EB8C = WPAD_BUTTON_UP;
                lbl_8063EB90 = WPAD_BUTTON_B;
                lbl_8063EB94 = WPAD_BUTTON_A;
                break;
            case 2:
                lbl_8063EB80 = WPAD_BUTTON_UP;
                lbl_8063EB84 = WPAD_BUTTON_DOWN;
                lbl_8063EB88 = WPAD_BUTTON_LEFT;
                lbl_8063EB8C = WPAD_BUTTON_RIGHT;
                lbl_8063EB90 = WPAD_BUTTON_2;
                lbl_8063EB94 = WPAD_BUTTON_1;
                break;
        }
    }

    if (flags & 0x10000000) {
        other = GSinput::getDevice(arg1);
        if (other != NULL) {
            u32 buttons = lbl_8063EB90 | lbl_8063EB94;
            if (buttons & other->mButtonsDown) {
                return 1;
            }
        }
        return 0;
    }
    if (flags & 0x04000000) {
        other = GSinput::getDevice(arg1);
        if (other != NULL && (lbl_8063EB90 & other->mButtonsDown)) {
            return 1;
        }
        return 0;
    }
    if (flags & 0x08000000) {
        other = GSinput::getDevice(arg1);
        if (other != NULL && (lbl_8063EB94 & other->mButtonsDown)) {
            return 1;
        }
        return 0;
    }
    if (flags & 0x01000000) {
        other = GSinput::getDevice(arg1);
        if (other != NULL && (lbl_8063EB90 & other->mButtons)) {
            return 1;
        }
        return 0;
    }
    if (flags & 0x02000000) {
        other = GSinput::getDevice(arg1);
        if (other != NULL && (lbl_8063EB94 & other->mButtons)) {
            return 1;
        }
        return 0;
    }
    if (flags & 0x80) {
        return (device->mButtonsDown & 0x1F1F) ? 0x80000000 : 0;
    }

    u32 down = device->mButtonsDown & ~WPAD_BUTTON_HOME;
    if (down & lbl_8063EB90) {
        lbl_8063EB7C = 1;
    }
    if (down & lbl_8063EB94) {
        lbl_8063EB7D = 1;
    }
    u32 held = device->mButtons & ~WPAD_BUTTON_HOME;
    if (held & (lbl_8063EB90 | lbl_8063EB94)) {
        down &= (lbl_8063EB80 | lbl_8063EB84 | lbl_8063EB88 | lbl_8063EB8C) ^ 0xFFFFFFFF;
        held &= (lbl_8063EB80 | lbl_8063EB84 | lbl_8063EB88 | lbl_8063EB8C) ^ 0xFFFFFFFF;
        if (lbl_8063D4AE != 2) {
            lbl_8063EBA0 = lbl_804766D8.fn_80051B68(channel);
            if (!(flags & 0x00800000)) {
                lbl_8063EBA0 = 0;
            }
        }
    } else if (lbl_8063D4AE != 2) {
        lbl_8063EBA0 = lbl_804766D8.fn_80051B68(channel);
    }
    if (!lbl_8063EB7C) {
        down &= lbl_8063EB90 ^ 0xFFFFFFFF;
        held &= lbl_8063EB90 ^ 0xFFFFFFFF;
    }
    if (!lbl_8063EB7D) {
        down &= lbl_8063EB94 ^ 0xFFFFFFFF;
        held &= lbl_8063EB94 ^ 0xFFFFFFFF;
    }

    if (lbl_8063EBA0 == 0) {
        if (lbl_8063EB98 == 0) {
            lbl_8063EB98 = arg1;
            result = arg1;
        } else {
            lbl_8063EB9C = 0;
        }
    } else {
        lbl_804766D8.fn_80051FB4(lbl_8063EBA0);
        if (lbl_804778A0[lbl_8063EBA0] != 0) {
            lbl_8063EBA0 = lbl_804778A0[lbl_8063EBA0];
        }
        if (lbl_8063EB98 == lbl_8063EBA0 || lbl_8063EB9C == lbl_8063EBA0) {
            lbl_8063EB9C = lbl_8063EBA0;
        } else {
            lbl_8063EB98 = lbl_8063EBA0;
            result = lbl_8063EBA0;
            lbl_8063EB9C = lbl_8063EBA0;
            if (!(flags & 0x10)) {
                fn_8005A4CC(3);
            }
        }
    }

    if (flags & 0x6) {
        if (down & lbl_8063EB80) {
            lbl_8063EB78 = 0;
            lbl_8063D4AA = 1;
        }
        if (down & lbl_8063EB84) {
            lbl_8063EB79 = 0;
            lbl_8063D4AB = 1;
        }
        if (down & lbl_8063EB88) {
            lbl_8063EB77 = 0;
            lbl_8063D4A9 = 1;
        }
        if (down & lbl_8063EB8C) {
            lbl_8063EB76 = 0;
            lbl_8063D4A8 = 1;
        }
        if (down & lbl_8063EB90) {
            lbl_8063EB7A = 0;
            lbl_8063D4AC = 1;
        }
        if (down & lbl_8063EB94) {
            lbl_8063EB7B = 0;
            lbl_8063D4AD = 1;
        }
    }
    if (flags & 0x2) {
        if (held & lbl_8063EB80) {
            lbl_8063EB78++;
            if (lbl_8063D4AA) {
                if (lbl_8063EB78 > 15) {
                    down |= lbl_8063EB80;
                    lbl_8063EB78 = 0;
                    lbl_8063D4AA = 0;
                }
            } else if (lbl_8063EB78 > 5) {
                down |= lbl_8063EB80;
                lbl_8063EB78 = 0;
            }
        }
        if (held & lbl_8063EB84) {
            lbl_8063EB79++;
            if (lbl_8063D4AB) {
                if (lbl_8063EB79 > 15) {
                    down |= lbl_8063EB84;
                    lbl_8063EB79 = 0;
                    lbl_8063D4AB = 0;
                }
            } else if (lbl_8063EB79 > 5) {
                down |= lbl_8063EB84;
                lbl_8063EB79 = 0;
            }
        }
        if (held & lbl_8063EB88) {
            lbl_8063EB77++;
            if (lbl_8063D4A9) {
                if (lbl_8063EB77 > 15) {
                    down |= lbl_8063EB88;
                    lbl_8063EB77 = 0;
                    lbl_8063D4A9 = 0;
                }
            } else if (lbl_8063EB77 > 5) {
                down |= lbl_8063EB88;
                lbl_8063EB77 = 0;
            }
        }
        if (held & lbl_8063EB8C) {
            lbl_8063EB76++;
            if (lbl_8063D4A8) {
                if (lbl_8063EB76 > 15) {
                    down |= lbl_8063EB8C;
                    lbl_8063EB76 = 0;
                    lbl_8063D4A8 = 0;
                }
            } else if (lbl_8063EB76 > 5) {
                down |= lbl_8063EB8C;
                lbl_8063EB76 = 0;
            }
        }
    }
    if (flags & 0x4) {
        if (held & lbl_8063EB90) {
            lbl_8063EB7A++;
            if (lbl_8063D4AC) {
                if (lbl_8063EB7A > 15) {
                    down |= lbl_8063EB90;
                    lbl_8063EB7A = 0;
                    lbl_8063D4AC = 0;
                }
            } else if (lbl_8063EB7A > 5) {
                down |= lbl_8063EB90;
                lbl_8063EB7A = 0;
            }
        }
        if (held & lbl_8063EB94) {
            lbl_8063EB7B++;
            if (lbl_8063D4AD) {
                if (lbl_8063EB7B > 15) {
                    down |= lbl_8063EB94;
                    lbl_8063EB7B = 0;
                    lbl_8063D4AD = 0;
                }
            } else if (lbl_8063EB7B > 5) {
                down |= lbl_8063EB94;
                lbl_8063EB7B = 0;
            }
        }
    }

    if ((down & lbl_8063EB90) && lbl_8063EB98 != 0) {
        if (lbl_8063EB98 == lbl_8063EBAC) {
            if (!(flags & 0x20)) {
                fn_8005A4CC(2);
            }
        } else if (!(flags & 0x8)) {
            fn_8005A4CC(1);
        }
        return lbl_8063EB98 | 0x80000000;
    }
    if (down & lbl_8063EB94) {
        if (flags & 0x40) {
            if (!(flags & 0x20)) {
                fn_8005A4CC(2);
            }
            return lbl_8063EB98 | 0x80004000;
        }
        if (flags & 0x1) {
            if (!(flags & 0x20)) {
                fn_8005A4CC(2);
            }
            return -1;
        }
    }
    if (down & (lbl_8063EB80 | lbl_8063EB84 | lbl_8063EB88 | lbl_8063EB8C)) {
        Unk80051FB4 *links = lbl_804766D8.fn_80051FB4(lbl_8063EB98);
        if (down & lbl_8063EB8C) {
            if (links->mUp != 0) {
                lbl_8063EB98 = links->mUp;
                if (!(flags & 0x10)) {
                    fn_8005A4CC(3);
                }
                result = lbl_8063EB98;
            }
        } else if (down & lbl_8063EB88) {
            if (links->mDown != 0) {
                lbl_8063EB98 = links->mDown;
                if (!(flags & 0x10)) {
                    fn_8005A4CC(3);
                }
                result = lbl_8063EB98;
            }
        } else if (down & lbl_8063EB80) {
            if (links->mLeft != 0) {
                lbl_8063EB98 = links->mLeft;
                if (!(flags & 0x10)) {
                    fn_8005A4CC(3);
                }
                result = lbl_8063EB98;
            }
        } else if (down & lbl_8063EB84) {
            if (links->mRight != 0) {
                lbl_8063EB98 = links->mRight;
                if (!(flags & 0x10)) {
                    fn_8005A4CC(3);
                }
                result = lbl_8063EB98;
            }
        }
    }
    return result;
}

// TODO Name
void fn_8005A438(int id) {
    lbl_8063EB98 = id;
}

// TODO Name
void fn_8005A440() {
    lbl_8063EBA4 = 1;
}

// TODO Name: called by ten functions, among them fn_80060E04, fn_800B0F10 and fn_800ED1FC.
void fn_8005A44C() {}

// TODO Name
void fn_8005A450() {
    fn_80253DA0(fn_8005A45C);
}

// TODO Name: draws the pointers, once fn_8005A440 was called.
void fn_8005A45C(Unk80250F18 *) {
    if (lbl_8063EBA4) {
        if (lbl_8063EBA8 == NULL) {
            lbl_8063EBA8 = fn_8015F690();
        }
        if (lbl_8063EBA8 != NULL) {
            if (lbl_8063EBA8->_4c != 2) {
                lbl_804766D8.fn_800514A8();
            }
        } else {
            lbl_804766D8.fn_800514A8();
        }
    }
}

// TODO Name: plays the sound of a button that is chosen (1), of a return (2) or of a move to another button (3).
void fn_8005A4CC(int arg0) {
    switch (arg0) {
        case 1: fn_8000B170(0x21F, 0, 1.0f); break;
        case 2: fn_8000B170(0x220, 0, 1.0f); break;
        case 3: fn_8000B170(0x21E, 0, 1.0f); break;
    }
}
