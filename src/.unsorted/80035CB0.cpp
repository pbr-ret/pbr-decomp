#include ".unsorted/80035CB0.hpp"

#include ".unsorted/80036F88.hpp"
#include ".unsorted/80044F28.hpp"
#include ".unsorted/8016EFCC.hpp"
#include ".unsorted/80176EB4.hpp"

#include <string.h>

#include "common.hpp"

/* 0x8063EA68 */ Unk80035CB0 *lbl_8063EA68;

Unk80036D14::Unk80036D14() {
    _07 = false;
    _00 = 0;
    _02 = 0;
    _04 = false;
    _05 = 0;
    _06 = false;
    _08 = 0;
    _0C = 0;
    _12[0] = 0;
    _0A = 0;
}

Unk80035CB0::Unk80035CB0() {
    fn_80035DA4(this);
}

// The script commands named below are those of fn_8002CB00 and fn_8002DE7C.

// TODO Name; creates the object of fn_80035D9C, called once by fn_800477E8
Unk80035CB0 *fn_80035D58() {
    if (lbl_8063EA68 == NULL) {
        lbl_8063EA68 = new Unk80035CB0();
    }
    return lbl_8063EA68;
}

// TODO Name; the only object of its type, used by DSbridge.cpp, 8000ADC0.cpp and the script commands
Unk80035CB0 *fn_80035D9C() {
    return lbl_8063EA68;
}

// TODO Name; clears the object, also called by fn_80169888
void fn_80035DA4(Unk80035CB0 *arg0) {
    arg0->_00 = 0;
    arg0->_04 = -1;
    arg0->_08 = -1;
    arg0->_0C = 0;
    arg0->_10 = 0;
    arg0->_14 = 0;
    arg0->_330 = 0;
    arg0->_2C = 0;
    arg0->mFlags = 0;
    memset(&arg0->_860, 0, sizeof(arg0->_860));
    memset(arg0->_4e0, 0, sizeof(arg0->_4e0));
    memset(arg0->_340, 0, sizeof(arg0->_340));
    arg0->_970 = &arg0->_860;
    arg0->_96c = arg0->_4e0;
}

// TODO Name
int fn_80035E38(const Unk80035CB0 *arg0) {
    return arg0->_00;
}

// TODO Name; fn_8016A25C passes 4 and fn_8016A7E0 passes 5
void fn_80035E40(Unk80035CB0 *arg0, u32 arg1) {
    arg0->_00 = arg1;
}

// TODO Name
u32 fn_80035E48(const Unk80035CB0 *arg0) {
    return arg0->_04;
}

// TODO Name
void fn_80035E50(Unk80035CB0 *arg0, u32 arg1) {
    arg0->_04 = arg1;
}

// TODO Name
int fn_80035E58(const Unk80035CB0 *arg0) {
    return arg0->_08;
}

// TODO Name; TRUE for a double battle, FALSE otherwise
void fn_80035E60(Unk80035CB0 *arg0, u32 arg1) {
    arg0->_08 = arg1;
}

// TODO Name
int fn_80035E68(const Unk80035CB0 *arg0) {
    return arg0->_0C;
}

// TODO Name; 3 for a two against two battle, 2 otherwise
void fn_80035E70(Unk80035CB0 *arg0, u32 arg1) {
    arg0->_0C = arg1;
}

// TODO Name
u32 fn_80035E78(const Unk80035CB0 *arg0) {
    return arg0->_10;
}

// TODO Name
void fn_80035E80(Unk80035CB0 *arg0, u32 arg1) {
    arg0->_10 = arg1;
}

// TODO Name
u32 fn_80035E88(const Unk80035CB0 *arg0) {
    return arg0->_14;
}

// TODO Name
void fn_80035E90(Unk80035CB0 *arg0, u32 arg1) {
    arg0->_14 = arg1;
}

// TODO Name
void fn_80035E98(Unk80035CB0 *arg0, u32 arg1) {
    arg0->_2C = arg1;
}

// TODO Name
u32 fn_80035EA0(const Unk80035CB0 *arg0) {
    return arg0->_2C;
}

// TODO Name; the number of the current move
int fn_80035EA8(const Unk80035CB0 *arg0) {
    return arg0->_970->_02;
}

// TODO Name
void fn_80035EB4(Unk80035CB0 *arg0, s32 arg1) {
    arg0->_970->_02 = arg1;
}

// TODO Name
int fn_80035EC0(const Unk80035CB0 *arg0) {
    return arg0->_970->_04;
}

// TODO Name
void fn_80035ECC(Unk80035CB0 *arg0, s32 arg1) {
    arg0->_970->_04 = arg1;
}

// TODO Name; the battler that acts
int fn_80035ED8(const Unk80035CB0 *arg0) {
    return arg0->_970->_05;
}

// TODO Name
void fn_80035EE4(Unk80035CB0 *arg0, s32 arg1) {
    arg0->_970->_05 = arg1;
}

// TODO Name
int fn_80035EF0(const Unk80035CB0 *arg0) {
    return arg0->_970->_06;
}

// TODO Name
int fn_80035EFC(const Unk80035CB0 *arg0) {
    return arg0->_970->_08;
}

// TODO Name
void fn_80035F08(Unk80035CB0 *arg0, s32 arg1) {
    arg0->_970->_08 = arg1;
}

// TODO Name
int fn_80035F14(const Unk80035CB0 *arg0) {
    return arg0->_970->_0A;
}

// TODO Name
void fn_80035F20(Unk80035CB0 *arg0, s32 arg1) {
    arg0->_970->_0A = arg1;
}

// TODO Name
int fn_80035F2C(const Unk80035CB0 *arg0) {
    return arg0->_970->_0C;
}

// TODO Name
void fn_80035F38(Unk80035CB0 *arg0, s32 arg1) {
    arg0->_970->_0C = arg1;
}

// TODO Name; the offset of the first text of fn_80035FB4
int fn_80035F44(const Unk80035CB0 *arg0) {
    return arg0->_970->_18;
}

// TODO Name
int fn_80035F50(const Unk80035CB0 *arg0) {
    return arg0->_970->_24;
}

// TODO Name
void fn_80035F5C(Unk80035CB0 *arg0, s32 arg1) {
    arg0->_970->_24 = arg1;
}

// TODO Name; the number of entries of _96c
int fn_80035F68(const Unk80035CB0 *arg0) {
    return arg0->_970->_25;
}

// TODO Name
void fn_80035F74(Unk80035CB0 *arg0, s32 arg1) {
    arg0->_970->_25 = arg1;
}

// TODO Name
int fn_80035F80(const Unk80035CB0 *arg0) {
    return arg0->_970->_26;
}

// TODO Name
int fn_80035F8C(const Unk80035CB0 *arg0) {
    return arg0->_970->_27;
}

// TODO Name; whether _26 is set, called by 801708DC.cpp
BOOL fn_80035F98(const Unk80035CB0 *arg0) {
    return arg0->_970->_26 != 0xFF;
}

// TODO Name; converts the text arg1 (0 or 1) of the current move and returns it, or NULL. When the offset of the text
// is 0, the original compares a pointer that it never initialised.
const u16 *fn_80035FB4(Unk80035CB0 *arg0, s32 arg1) {
    if (arg1 < 0 || arg1 >= 2 || arg0->_970->_08 == 0) {
        return NULL;
    }
    const u16 *text;
    if (arg1 == 0) {
        if (arg0->_970->_18 != 0) {
            text = fn_8016F628(arg0->_970->_18);
        }
    } else {
        if (arg0->_970->_1A != 0) {
            text = fn_8016F628(arg0->_970->_1A);
        }
    }
    if (text == NULL) {
        return NULL;
    }
    fn_80177080(arg0->_130[arg1], text, 0x80);
    return arg0->_130[arg1];
}

// TODO Name; converts the text of the current move and returns it, or NULL
const u16 *fn_80036068(Unk80035CB0 *arg0) {
    if (arg0->_970->_08 == 0) {
        return NULL;
    }
    const u16 *text = fn_8016F628(arg0->_970->_08);
    if (text == NULL) {
        return NULL;
    }
    fn_80177080(arg0->_30, text, 0x80);
    return arg0->_30;
}

// TODO Name; the number of used entries of _2c
int fn_800360D0(const Unk80035CB0 *arg0) {
    int i;
    for (i = 0; i < 4; i++) {
        if (arg0->_970->_2c[i]._00 == 0xFF) {
            break;
        }
    }
    return i;
}

// TODO Name; reads the field arg2 of the entry arg1 of _2c, used by the script commands
s32 fn_8003611C(const Unk80035CB0 *arg0, s32 arg1, s32 arg2) {
    if (arg1 < 0 || arg1 >= 4) {
        return 0;
    }
    const Unk8002267C *entry = &arg0->_970->_2c[arg1];
    switch (arg2) {
        case 0:    return entry->_00;
        case 1:    return entry->_01;
        case 2:    return entry->_02;
        case 3:    return entry->_04;
        case 4:    return entry->_06;
        case 5:    return entry->_08;
        case 6:    return entry->_09;
        case 7:    return entry->_0A;
        case 8:    return entry->_0B;
        case 9:    return entry->_0C[0];
        case 10:   return entry->_0C[1];
        case 11:   return entry->_0C[2];
        case 12:   return entry->_0C[3];
        case 13:   return entry->_14[0];
        case 14:   return entry->_14[1];
        case 15:   return entry->_14[2];
        case 16:   return entry->_14[3];
        case 17:   return entry->_18[0];
        case 18:   return entry->_18[1];
        case 19:   return entry->_18[2];
        case 20:   return entry->_18[3];
        case 24:   return entry->_1C;
        case 25:   return entry->_1E;
        case 21:   return entry->_28;
        case 22:   return entry->_2A;
        case 23:   return entry->_34;
        case 26:   return entry->_36;
        case 27:   return entry->_37;
        case 1000: return 0;
    }
    return 0;
}

// TODO Name; sets the field arg2 of the entry arg1 of _2c, used by the script commands
void fn_80036308(Unk80035CB0 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg1 < 0 || arg1 >= 4) {
        return;
    }
    Unk8002267C *entry = &arg0->_970->_2c[arg1];
    switch (arg2) {
        case 0:  entry->_00 = arg3; break;
        case 1:  entry->_01 = arg3; break;
        case 2:  entry->_02 = arg3; break;
        case 3:  entry->_04 = arg3; break;
        case 4:  entry->_06 = arg3; break;
        case 5:  entry->_08 = arg3; break;
        case 6:  entry->_09 = arg3; break;
        case 7:  entry->_0A = arg3; break;
        case 8:  entry->_0B = arg3; break;
        case 9:  entry->_0C[0] = arg3; break;
        case 10: entry->_0C[1] = arg3; break;
        case 11: entry->_0C[2] = arg3; break;
        case 12: entry->_0C[3] = arg3; break;
        case 13: entry->_14[0] = arg3; break;
        case 14: entry->_14[1] = arg3; break;
        case 15: entry->_14[2] = arg3; break;
        case 16: entry->_14[3] = arg3; break;
        case 17: entry->_18[0] = arg3; break;
        case 18: entry->_18[1] = arg3; break;
        case 19: entry->_18[2] = arg3; break;
        case 20: entry->_18[3] = arg3; break;
        case 24: entry->_1C = arg3; break;
        case 25: entry->_1E = arg3; break;
        case 21: entry->_28 = arg3; break;
        case 22: entry->_2A = arg3; break;
        case 23: entry->_34 = arg3; break;
    }
}

// TODO Name; reads the field arg2 of the entry arg1 of _96c, used by the script commands
s32 fn_80036418(const Unk80035CB0 *arg0, s32 arg1, s32 arg2) {
    if (arg1 < 0 || arg1 >= arg0->_970->_25) {
        return 0;
    }
    const Unk8000EC58 *entry = &arg0->_96c[arg1];
    switch (arg2) {
        case 0: return entry->_00;
        case 1: return entry->_01;
        case 2: return entry->_02;
        case 9: return entry->_03;
        case 3: return entry->_04;
        case 4: return entry->_06;
        case 5: return entry->_08;
        case 6: return entry->_14;
        case 7: return entry->_16;
        case 8: return entry->_18;
    }
    return 0;
}

// TODO Name; sets the field arg2 of the entry arg1 of _96c, used by the script commands
void fn_800364BC(Unk80035CB0 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg1 < 0 || arg1 >= arg0->_970->_25) {
        return;
    }
    Unk8000EC58 *entry = &arg0->_96c[arg1];
    switch (arg2) {
        case 0: entry->_00 = arg3; break;
        case 1: entry->_01 = arg3; break;
        case 2: entry->_02 = arg3; break;
        case 9: entry->_03 = arg3; break;
        case 3: entry->_04 = arg3; break;
        case 4: entry->_06 = arg3; break;
        case 5: entry->_08 = arg3; break;
        case 6: entry->_14 = arg3; break;
        case 7: entry->_16 = arg3; break;
        case 8: entry->_18 = arg3; break;
    }
}

// TODO Name; reads the field arg2 of the Pokemon arg1, or of the previous one when arg3 is not 0. Field 3 is the
// address of its model.
int fn_80036554(const Unk80035CB0 *arg0, int arg1, int arg2, int arg3) {
    Unk80036D14 pokemon;
    Unk8063EAB8 *field = fn_80045590();
    if (field == NULL) {
        return 0;
    }
    Unk80036F88 *object = fn_80045B00(field, arg1, 0);
    if (arg3 != 0) {
        pokemon = arg0->_410[arg1];
    } else {
        pokemon = arg0->_340[arg1];
    }
    switch (arg2) {
        case 0:  return pokemon._00;
        case 1:  return pokemon._05;
        case 2:  return pokemon._04;
        case 16: return pokemon._02;
        case 3:  return (int)object;
        case 17: return pokemon._0C;
        case 18: return pokemon._08;
        case 15:
            // Bit 0x1000000 is the one that fn_800369F4 sets when the HP are 0
            if (pokemon._00 == 0 || pokemon._06 || object == NULL || (object->_00 & 0x1000000)) {
                return FALSE;
            }
            return TRUE;
        case 19: return pokemon._06;
        case 20: return pokemon._0A;
        case 21: return pokemon._09;
    }
    return 0;
}

// TODO Name; a script command that always gives 0
s32 fn_80036844(const Unk80035CB0 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    return 0;
}

// TODO Name; gives the position and the rotation of a place on the field, with 0x80 set for a trainer
s32 fn_8003684C(s32 arg0, GSvec *arg1, GSvec *arg2) {
    GSvec position;
    GSvec rotation(0.f, 0.f, 0.f);
    Unk8063EAB8 *field = fn_80045590();
    fn_80045CFC(field, 0);
    if (!(arg0 & 0x80)) {
        if (fn_80045C18(field, arg0, &position, &rotation.y, TRUE)) {
            if (arg1 != NULL) {
                *arg1 = position;
            }
            if (arg2 != NULL) {
                *arg2 = rotation;
            }
            return 0;
        }
    } else {
        if (fn_80045B88(field, arg0 & 3, &position, &rotation.y)) {
            if (arg1 != NULL) {
                *arg1 = position;
            }
            if (arg2 != NULL) {
                *arg2 = rotation;
            }
            return 0;
        }
    }
    return 0;
}

// TODO Name; reads one of the four values of _18, used by the script commands
u32 fn_8003698C(const Unk80035CB0 *arg0, s32 arg1) {
    if ((arg1 >= 0x80 && arg1 <= 0x84) || (arg1 >= 0 && arg1 <= 4)) {
        return arg0->_18[arg1 & 3];
    }
    return 0;
}

// TODO Name; sets one of the four values of _18, used by the script commands
void fn_800369C4(Unk80035CB0 *arg0, s32 arg1, u32 arg2) {
    if ((arg1 >= 0x80 && arg1 <= 0x84) || (arg1 >= 0 && arg1 <= 4)) {
        arg0->_18[arg1 & 3] = arg2;
    }
}

// TODO Name; sets the field arg2 of the Pokemon arg1, used by the script commands
void fn_800369F4(Unk80035CB0 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    Unk8063EAB8 *field = fn_80045590();
    if (field == NULL) {
        return;
    }
    Unk80036F88 *object = fn_80045B00(field, arg1, 0);
    switch (arg2) {
        case 0:  arg0->_340[arg1]._00 = arg3; break;
        case 1:  arg0->_340[arg1]._05 = arg3; break;
        case 2:  arg0->_340[arg1]._04 = arg3 != 0; break;
        case 16: arg0->_340[arg1]._02 = arg3; break;
        case 17: arg0->_340[arg1]._0C = arg3; break;
        case 15:
            arg0->_340[arg1]._06 = arg3 == 0;
            if (arg3 == 0) {
                object->_00 |= 0x1000000;
            } else {
                object->_00 &= ~0x1000000;
            }
            break;
    }
}

// TODO Name; puts a Pokemon on the field and keeps the one it replaces
void fn_80036B0C(Unk80035CB0 *arg0, s32 arg1, const Unk80036D14 *arg2) {
    if (arg1 < 0 || arg1 > 3) {
        return;
    }
    arg0->_410[arg1] = arg0->_340[arg1];
    arg0->_340[arg1] = *arg2;
}

// TODO Name; called by fn_80045890 once it has created the model of the Pokemon
void fn_80036CEC(Unk80035CB0 *arg0, s32 arg1) {
    if (arg1 < 0 || arg1 > 3) {
        return;
    }
    arg0->_340[arg1]._07 = true;
}

// TODO Name; the Pokemon arg1
const Unk80036D14 *fn_80036D14(const Unk80035CB0 *arg0, s32 arg1) {
    if (arg1 < 0 || arg1 > 3) {
        return NULL;
    }
    return &arg0->_340[arg1];
}

// TODO Name; the Pokemon arg1, or the one it replaced while its model does not exist yet
const Unk80036D14 *fn_80036D3C(const Unk80035CB0 *arg0, s32 arg1) {
    if (arg1 < 0 || arg1 > 3) {
        return NULL;
    }
    if (arg0->_340[arg1]._07) {
        return &arg0->_340[arg1];
    }
    return &arg0->_410[arg1];
}

// TODO Name; the Pokemon that arg1 replaced
const Unk80036D14 *fn_80036D78(const Unk80035CB0 *arg0, s32 arg1) {
    if (arg1 < 0 || arg1 > 3) {
        return NULL;
    }
    return &arg0->_410[arg1];
}

// TODO Name; whether the Pokemon (arg1 0 to 3) or the trainer (0x80 to 0x83) arg1 is there. For any other value the
// original compares a variable that it never initialised with 0x100.
BOOL fn_80036DA0(const Unk80035CB0 *arg0, s32 arg1) {
    s32 mode;
    if (arg1 >= 0 && arg1 <= 3) {
        return fn_80036554(arg0, arg1, 15, 0) != 0;
    }
    if (arg1 >= 0x80 && arg1 <= 0x83) {
        mode = fn_80035E68(arg0);
        if (mode == 0) {
            return FALSE;
        }
        if (mode == 1) {
            return arg1 == 0x80;
        }
        if (mode == 2) {
            return arg1 <= 0x81;
        }
        if (mode == 3) {
            return TRUE;
        }
    }
    return mode == 0x100;
}

// TODO Name; the party slot of the Pokemon arg1, or of the one it replaced when arg2 is 1
u8 fn_80036E6C(const Unk80035CB0 *arg0, s32 arg1, u32 arg2) {
    if (arg2 == 1) {
        return arg0->_410[arg1]._10;
    }
    return arg0->_340[arg1]._10;
}

// TODO Name; the ability of the Pokemon arg1, or of the one it replaced when arg2 is 1
u8 fn_80036E94(const Unk80035CB0 *arg0, s32 arg1, u32 arg2) {
    if (arg2 == 1) {
        return arg0->_410[arg1]._11;
    }
    return arg0->_340[arg1]._11;
}

// TODO Name; clears the object, only called by fn_80016640
void fn_80036EBC(Unk80035CB0 *arg0) {
    memset(arg0, 0, sizeof(*arg0));
    arg0->_00 = 0;
    arg0->_04 = -1;
    arg0->_08 = -1;
    arg0->_0C = 0;
    arg0->_970 = &arg0->_860;
    arg0->_96c = arg0->_4e0;
}

// TODO Name
int fn_80036F18(const Unk80035CB0 *arg0) {
    return arg0->_330;
}

// TODO Name
void fn_80036F20(Unk80035CB0 *arg0, s32 arg1) {
    arg0->_330 = arg1;
}

// TODO Name; sets or clears the bits arg1 of mFlags
void fn_80036F28(Unk80035CB0 *arg0, u32 arg1, BOOL arg2) {
    if (arg2) {
        arg0->mFlags |= arg1;
    } else {
        arg0->mFlags &= ~arg1;
    }
}

// TODO Name; whether a bit of arg1 is set in mFlags
BOOL fn_80036F50(const Unk80035CB0 *arg0, u32 arg1) {
    return (arg0->mFlags & arg1) != 0;
}
