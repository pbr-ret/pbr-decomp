#include ".unsorted/80168798.hpp"

#include ".unsorted/800559D4.hpp"
#include ".unsorted/80162784.hpp"
#include ".unsorted/80163674.hpp"
#include ".unsorted/80165534.hpp"
#include ".unsorted/80168C1C.hpp"
#include ".unsorted/80169268.hpp"
#include ".unsorted/8025DF80.hpp"
#include "ds/convert_pokemon.hpp"

#include <string.h>

#include "common.hpp"

/* 0x8063F108 */ u32 lbl_8063F108;
/* 0x8063F10C */ BOOL lbl_8063F10C;
/* 0x8063F110 */ BOOL lbl_8063F110;
/* 0x8063F114 */ Unk80058EA0 *lbl_8063F114;
/* 0x8063F118 */ u32 lbl_8063F118;
/* 0x8063F11C */ u32 lbl_8063F11C;
/* 0x8048CB28 */ u16 lbl_8048CB28[13];

// TODO Name: called by fn_80165DDC on "pseudo:config/protocol" data, when the received value is the lower one
void fn_80168798(void) {
    lbl_8063F10C = TRUE;
}

// TODO Name: the opposite of fn_80168798 in fn_80165DDC
void fn_801687A4(void) {
    lbl_8063F10C = FALSE;
}

// TODO Name: called by fn_80165DDC when fn_80163384 is below the first u16 of the receiving object
void fn_801687B0(void) {
    lbl_8063F110 = TRUE;
}

// TODO Name: the opposite of fn_801687B0 in fn_80165DDC
void fn_801687BC(void) {
    lbl_8063F110 = FALSE;
}

// TODO Name: only called by fn_80162F48, with 0x300
void fn_801687C8(u32 arg0) {
    lbl_8063F108 = arg0;
}

// TODO Name: the value fn_801673D8 writes for "pseudo:config/protocol", compared in fn_80165DDC with the received one
u32 fn_801687D0(void) {
    return lbl_8063F108;
}

// TODO Name: when it fails, fn_8016C178 calls BattleSystem_SetResultMask with 7
BOOL fn_801687D8(void) {
    return fn_80164C04(0);
}

// TODO Name: the value received as "pseudo:config/protocol", the counterpart of fn_801687D0
u32 fn_801687E0(void) {
    Unk80165894 *obj = fn_80164C6C(0);
    if (obj == NULL) {
        return 0;
    }
    return fn_80166AB4(obj);
}

// TODO Name: only called by fn_80140068, which goes on when it returns 0
s32 fn_80168818(void) {
    return fn_80163DC4(1);
}

// TODO Name: only called by fn_80140068, which goes on when it returns 0
s32 fn_80168820(void) {
    Unk80165894 *obj = fn_80164C6C(0);
    if (obj == NULL) {
        return -1;
    }
    return fn_80166D44(obj);
}

// TODO Name: fn_80140068 checks it before it reads the received data
BOOL fn_80168858(void) {
    Unk80165894 *obj = fn_80164C6C(0);
    if (obj == NULL) {
        return FALSE;
    }
    if (fn_801687E0() == 0) {
        return FALSE;
    }

    switch (fn_80162A90(0x268)) {
        case 0:
            if (fn_80163DC4(1) < 0) {
                return FALSE;
            }
            if (fn_80166D44(obj) < 0) {
                return FALSE;
            }
            break;
        case 1: break;
    }
    return TRUE;
}

// TODO Name: the record received as "pseudo:battle/battlepass", which fn_80140068 passes to fn_8011C99C
Unk80058EA0 *fn_80168900(void) {
    if (!fn_80168858()) {
        return NULL;
    }
    Unk80165894 *obj = fn_80164C6C(0);
    if (obj == NULL) {
        return NULL;
    }
    return fn_80166D20(obj);
}

// TODO Name: fn_80140068 passes records of the fn_8011C974 object (_6c0c)
void fn_8016894C(Unk80058EA0 *arg0) {
    if (lbl_8063F114 == NULL) {
        lbl_8063F114 = (Unk80058EA0 *)Unk8025DF80::fn_8025DFD0()->fn_8025DFC0(sizeof(Unk80058EA0));
    }
    memcpy(lbl_8063F114, arg0, sizeof(Unk80058EA0));
}

// TODO Name: fn_80167490 copies the record to its output buffer, for "pseudo:battle/battlepass"
Unk80058EA0 *fn_801689A0(void) {
    return lbl_8063F114;
}

// TODO Name: the name of the local record without its leading 0xFFFF 0x13 code, for fn_80265E2C of WiFiNetwork
u16 *fn_801689A8(void) {
    u16 *out = lbl_8048CB28;
    memset(lbl_8048CB28, 0, sizeof(lbl_8048CB28));

    s32 i = 0;
    if (lbl_8063F114->_000._004[0] == 0xffff && lbl_8063F114->_000._004[1] == 0x13) {
        i = 2;
    }
    for (; i < 12; i++) {
        if (lbl_8063F114->_000._004[i] == 0 || lbl_8063F114->_000._004[i] == 0xffff) {
            *out = 0;
            break;
        }
        *out++ = lbl_8063F114->_000._004[i];
    }
    return lbl_8048CB28;
}

// TODO Name: the first value received as "pseudo:battle/params", the counterpart of fn_80168AFC
u32 fn_80168A5C(void) {
    if (!fn_80168858()) {
        return 0;
    }
    Unk80165894 *obj = fn_80164C6C(0);
    if (obj == NULL) {
        return 0;
    }
    return fn_80166AC4(obj);
}

// TODO Name: the second value received as "pseudo:battle/params", the counterpart of fn_80168B0C
u32 fn_80168AA8(void) {
    if (!fn_80168858()) {
        return 0;
    }
    Unk80165894 *obj = fn_80164C6C(0);
    if (obj == NULL) {
        return 0;
    }
    return fn_80166ACC(obj);
}

// TODO Name: fn_80140068 passes the 0x10 value of the fn_8011C974 object
void fn_80168AF4(u32 arg0) {
    lbl_8063F118 = arg0;
}

// TODO Name: only called by fn_80167430, which writes the value first for "pseudo:battle/params"
u32 fn_80168AFC(void) {
    return lbl_8063F118;
}

// TODO Name: fn_80140068 passes the first value of the current Unk8014F2CC entry
void fn_80168B04(u32 arg0) {
    lbl_8063F11C = arg0;
}

// TODO Name: fn_80167430 writes the value after that of fn_80168AFC
u32 fn_80168B0C(void) {
    return lbl_8063F11C;
}

// TODO Name: fn_8016E72C sets bit 0x2000 of the battle type when it returns TRUE
BOOL fn_80168B14(void) {
    return lbl_8063F10C != FALSE;
}

// TODO Name: fn_8016E72C sets bit 0x40000 of the battle type when it returns TRUE
BOOL fn_80168B28(void) {
    return lbl_8063F10C == FALSE;
}

// TODO Name: when it returns TRUE, fn_80140068 uses the value of fn_80168A5C instead of its own
BOOL fn_80168B38(void) {
    return lbl_8063F110 == FALSE;
}

// TODO Name: only called by the two functions below
s32 fn_80168B48(Unk8016950C *arg0, s32 arg1) {
    return fn_801696B8(0, arg0, arg1);
}

// TODO Name: only called by fn_8017C47C, with 300 as the second argument
s32 fn_80168B58(Unk8016950C *arg0, s32 arg1) {
    return fn_80168B48(arg0, arg1);
}

// TODO Name: only called by fn_8017BF70, with 300 as the second argument
s32 fn_80168B5C(Unk8016950C *arg0, s32 arg1) {
    return fn_80168B48(arg0, arg1);
}

// TODO Name: only called by the two functions below
Unk8016950C *fn_80168B60(void) {
    return fn_801691D8();
}

// TODO Name: only called by fn_8017C37C, which applies the received message
Unk8016950C *fn_80168B64(void) {
    return fn_80168B60();
}

// TODO Name: only called by fn_8017C514
Unk8016950C *fn_80168B68(void) {
    return fn_80168B60();
}

// TODO Name: fn_80167490 calls it on the record of fn_801689A0 before it copies the record to its output buffer
void fn_80168B6C(Unk80058EA0 *arg0) {
    switch (fn_80162A90(0x268)) {
        case 0:
            for (s32 i = 0; i < MAX_PARTY_SIZE; i++) {
                if (arg0->_1fc[i]._8a_7) {
                    BoxPokemon_ResetNickname(arg0->_1fc[i].boxMon(), FALSE);
                }
            }
            break;
        case 1: break;
    }
}
