#include ".unsorted/8008A2D4.hpp"

#include ".unsorted/800559D4.hpp"
#include ".unsorted/8007F8C4.hpp"
#include ".unsorted/800E4234.hpp"
#include ".unsorted/8011C974.hpp"
#include ".unsorted/8014FEA8.hpp"
#include ".unsorted/80162784.hpp"
#include ".unsorted/80250F18.hpp"
#include ".unsorted/8038F1CC.hpp"
#include "decomp.h"
#include "gs/GSmath.hpp"

#include <string.h>

#include "common.hpp"

// Draws the next random number, from 0 to 0xFFFF.
static inline u32 drawRandom() {
    u32 *seed = GSmath::getRandSeed();
    *seed = *seed * 0x343FD + 0x269EC3;
    return *seed >> 16;
}

// TODO Name: fn_800834E0 calls it, then fn_8008A390, before state 0x1F of the scene. fn_80091880 shows _009a as a
// choice with the messages 0x2A33 to 0x2A35.
void fn_8008A2D4() {
    s32 id = fn_8008A5D4();
    fn_8011DDA8(id);
    if (fn_80162A90(0x39) != 0 && lbl_8063ED90->_0010 == 0x3ED) {
        lbl_8063ED90->_009a = 4;
    } else if (lbl_8063CE34._60.fn_8039822C(id, 0) || lbl_8063CE34._60.fn_8039822C(id, 2)) {
        lbl_8063ED90->_009a = 1;
    } else {
        lbl_8063ED90->_009a = 2;
    }
}

// TODO Name: fn_80091880 shows _0008 as a choice with the messages 0x4636 and 0x4637
void fn_8008A390() {
    s32 id = fn_8008A5D4();
    if (lbl_8063CE34._60.fn_8039822C(id, 0) || lbl_8063CE34._60.fn_8039822C(id, 1)) {
        lbl_8063ED90->_0008 = 2;
    } else {
        lbl_8063ED90->_0008 = 1;
    }
}

// TODO Name: fn_8008EB48 lets the player choose its second button when it is TRUE
BOOL fn_8008A418() {
    s32 id = fn_8008A5D4();
    for (u32 i = 0; i < 2; i++) {
        u32 first = lbl_8063CE34._60.fn_8039822C(id, i);
        u32 second = lbl_8063CE34._60.fn_8039822C(id, i + 2);
        if (first && second) {
            return TRUE;
        }
    }
    return FALSE;
}

// TODO Name: fn_8008EB48 lets the player choose its first button when it is TRUE
BOOL fn_8008A4B4() {
    s32 id = fn_8008A5D4();
    for (u32 i = 0; i < 2; i++) {
        u32 first = lbl_8063CE34._60.fn_8039822C(id, i * 2);
        u32 second = lbl_8063CE34._60.fn_8039822C(id, i * 2 + 1);
        if (first && second) {
            return TRUE;
        }
    }
    return FALSE;
}

// TODO Name: message of _0010 of the object of fn_8011C974
u32 fn_8008A54C() {
    u32 message = 0;
    switch (lbl_8063ED90->_0010) {
        case 0x3E8: message = 0x29C6; break;
        case 0x3E9: message = 0x29C7; break;
        case 0x3EA: message = 0x29C8; break;
        case 0x3EB: message = 0x29C9; break;
        case 0x3EC: message = 0x29CA; break;
        case 0x3ED: message = 0x29CB; break;
        case 0x3EE: message = 0x29CC; break;
        case 0x3F0: message = 0x29CD; break;
        case 0x3EF: message = 0x29CE; break;
        case 0x3F1: message = 0x29CF; break;
        case 0x3F2: message = 0x29D0; break;
    }
    return message;
}

// TODO Name: row of lbl_8063CE34._60 for the state of the object of fn_8011C974
s32 fn_8008A5D4() {
    s32 id = 0;
    switch (lbl_8063ED90->_0010) {
        case 0x3E8:
            if (fn_80162A90(0x39) == 0) {
                if (lbl_8063ED90->_0014 == 0) {
                    if (fn_80162A90(0x19) == 0) {
                        id = 1;
                    } else {
                        id = 2;
                    }
                }
            } else if (lbl_8063ED90->_0014 == 1) {
                if (fn_80162A90(0x19) == 0) {
                    id = 3;
                } else {
                    id = 4;
                }
            }
            break;
        case 0x3E9:
            if (lbl_8063ED90->_0014 == 2) {
                if (fn_80162A90(0x39) == 0) {
                    if (fn_80162A90(0x1A) == 0) {
                        id = 5;
                    } else {
                        id = 6;
                    }
                } else {
                    id = 7;
                }
            }
            break;
        case 0x3EA:
            if (fn_80162A90(0x39) == 0) {
                if (fn_80162A90(0x1B) == 0) {
                    if (lbl_8063ED90->_0014 == 3) {
                        id = 8;
                    }
                } else if (lbl_8063ED90->_0014 == 3) {
                    id = 9;
                }
            } else if (lbl_8063ED90->_0014 == 3) {
                id = 10;
            }
            break;
        case 0x3EB:
            if (fn_80162A90(0x39) == 0) {
                if (fn_80162A90(0x1C) == 0) {
                    if (lbl_8063ED90->_0014 == 4) {
                        id = 11;
                    }
                } else if (lbl_8063ED90->_0014 == 4) {
                    id = 12;
                }
            } else if (lbl_8063ED90->_0014 == 4) {
                id = 13;
            }
            break;
        case 0x3EC:
            if (lbl_8063ED90->_0014 == 5) {
                if (fn_80162A90(0x39) == 0) {
                    if (fn_80162A90(0x1D) == 0) {
                        id = 14;
                    } else {
                        id = 15;
                    }
                } else {
                    id = 16;
                }
            }
            break;
        case 0x3ED:
            if (fn_80162A90(0x39) == 0) {
                if (fn_80162A90(0x1E) == 0) {
                    if (lbl_8063ED90->_0014 == 6) {
                        id = 17;
                    }
                } else if (lbl_8063ED90->_0014 == 6) {
                    id = 18;
                }
            } else if (fn_80162A90(0x1E) == 0) {
                if (lbl_8063ED90->_0014 == 7) {
                    id = 19;
                }
            } else if (lbl_8063ED90->_0014 == 7) {
                id = 20;
            }
            break;
        case 0x3EE:
            if (lbl_8063ED90->_0014 == 8) {
                if (fn_80162A90(0x39) == 0) {
                    if (fn_80162A90(0x1F) == 0) {
                        id = 21;
                    } else {
                        id = 22;
                    }
                } else {
                    id = 23;
                }
            }
            break;
        case 0x3F0:
            if (lbl_8063ED90->_0014 == 9) {
                if (fn_80162A90(0x39) == 0) {
                    if (fn_80162A90(0x21) == 0) {
                        id = 24;
                    } else {
                        id = 25;
                    }
                } else {
                    id = 26;
                }
            }
            break;
        case 0x3F1:
            if (fn_80162A90(0x39) == 0) {
                if (lbl_8063ED90->_0014 == 12) {
                    id = 30;
                }
            } else if (lbl_8063ED90->_0014 == 13) {
                return lbl_8063ED90->_0145 < 8 ? lbl_8063ED90->_0145 + 31 : 31;
            }
            break;
        case 0x3EF:
            if (fn_80162A90(0x39) == 0) {
                if (fn_80162A90(0x20) == 0) {
                    if (lbl_8063ED90->_0014 == 10) {
                        id = 27;
                    }
                } else if (lbl_8063ED90->_0014 == 10) {
                    id = 28;
                }
            } else if (fn_80162A90(0x39) == 1) {
                if (lbl_8063ED90->_0014 == 11) {
                    id = 29;
                }
            }
            break;
        default: id = 1; break;
    }
    return id;
}

// TODO Name: fn_80081308 compares _0016 with 5 when it is TRUE
BOOL fn_8008A9D8() {
    s32 id = fn_8008A5D4();
    if (id >= 14 && id <= 16) {
        return TRUE;
    }
    return FALSE;
}

// TODO Name: whether _0014 has the value that fn_8008A5D4 accepts when _0010 is 0x3EE
BOOL fn_8008AA14() {
    return lbl_8063ED90->_0014 == 8;
}

// TODO Name: sets how many Pokemon the player has to choose
void fn_8008AA2C() {
    switch (lbl_8063ED90->_0010) {
        case 0x3EA:
            if (lbl_8063ED90->_0008 == 2) {
                lbl_8063ED4C = lbl_8063ED48 = lbl_8063ED90->_0019 = 5;
            } else if (lbl_8063ED90->_0008 == 1) {
                lbl_8063ED4C = lbl_8063ED48 = lbl_8063ED90->_0019 = 6;
            }
            return;
        case 0x3EF:
            if (fn_80162A90(0x39) == 1) {
                lbl_8063ED4C = lbl_8063ED48 = lbl_8063ED90->_0019 = 6;
                return;
            }
            break;
    }
    if (lbl_8063ED90->_0008 == 2) {
        lbl_8063ED4C = lbl_8063ED48 = lbl_8063ED90->_0019 = 3;
    } else if (lbl_8063ED90->_0008 == 1) {
        lbl_8063ED4C = lbl_8063ED48 = lbl_8063ED90->_0019 = 4;
    }
}

// TODO Name: second message of _0010 of the object of fn_8011C974
u32 fn_8008AB08() {
    u32 message;
    switch (lbl_8063ED90->_0010) {
        case 0x3E8:
            if (fn_80162A90(0x39) == 0) {
                message = 0x29E6;
            } else {
                message = 0x29E7;
            }
            break;
        case 0x3E9: message = 0x29E8; break;
        case 0x3EA: message = 0x29E9; break;
        case 0x3EB: message = 0x29EA; break;
        case 0x3EC: message = 0x29EB; break;
        case 0x3ED:
            if (fn_80162A90(0x39) == 0) {
                message = 0x29EC;
            } else {
                message = 0x29ED;
            }
            break;
        case 0x3EE: message = 0x29EE; break;
        case 0x3F0: message = 0x29EF; break;
        case 0x3F1:
            if (fn_80162A90(0x39) == 0) {
                message = 0x29F2;
            } else {
                message = 0x29F3;
            }
            break;
        case 0x3EF:
            if (fn_80162A90(0x39) == 0) {
                message = 0x29F0;
            } else {
                message = 0x29F1;
            }
            break;
        default: message = 0x29E6; break;
    }
    return message;
}

// TODO Name: message of _0010 and _0016 of the object of fn_8011C974
u32 fn_8008AC04() {
    u32 message = 0;
    switch (lbl_8063ED90->_0010) {
        case 0x3E8:
            if (lbl_8063ED90->_0016 <= 5) {
                message = 0x2A13;
            } else if (lbl_8063ED90->_0016 == 6) {
                message = 0x2A22;
            } else if (lbl_8063ED90->_0016 == 7) {
                message = 0x2A23;
            }
            break;
        case 0x3E9:
            if (lbl_8063ED90->_0016 <= 5) {
                message = 0x2A14;
            } else if (lbl_8063ED90->_0016 == 6) {
                message = 0x2A22;
            } else if (lbl_8063ED90->_0016 == 7) {
                message = 0x2A23;
            }
            break;
        case 0x3EA:
            if (lbl_8063ED90->_0016 <= 5) {
                message = 0x2A15;
            } else if (lbl_8063ED90->_0016 == 6) {
                message = 0x2A22;
            } else if (lbl_8063ED90->_0016 == 7) {
                message = 0x2A23;
            }
            break;
        case 0x3EB:
            if (lbl_8063ED90->_0016 <= 5) {
                message = 0x2A16;
            } else if (lbl_8063ED90->_0016 == 6) {
                message = 0x2A22;
            } else if (lbl_8063ED90->_0016 == 7) {
                message = 0x2A23;
            }
            break;
        case 0x3EC:
            if (lbl_8063ED90->_0016 <= 3) {
                message = 0x2A17;
            } else if (lbl_8063ED90->_0016 == 4) {
                message = 0x2A18;
            } else if (lbl_8063ED90->_0016 == 5) {
                message = 0x2A23;
            }
            break;
        case 0x3ED:
            if (lbl_8063ED90->_0016 <= 5) {
                message = 0x2A19;
            } else if (lbl_8063ED90->_0016 == 6) {
                message = 0x2A22;
            } else if (lbl_8063ED90->_0016 == 7) {
                message = 0x2A23;
            }
            break;
        case 0x3EE:
            if (lbl_8063ED90->_0016 <= 5) {
                message = 0x2A1A;
            } else if (lbl_8063ED90->_0016 == 6) {
                message = 0x2A23;
            }
            break;
        case 0x3F0:
            if (lbl_8063ED90->_0016 <= 2) {
                message = 0x2A1B;
            } else if (lbl_8063ED90->_0016 == 3) {
                message = 0x2A22;
            } else if (lbl_8063ED90->_0016 == 4) {
                message = 0x2A23;
            }
            break;
        case 0x3F1:
            if (fn_80162A90(0x39) == 0) {
                if (lbl_8063ED90->_0016 <= 5) {
                    message = 0x2A1E;
                } else if (lbl_8063ED90->_0016 == 6) {
                    message = 0x2A22;
                } else if (lbl_8063ED90->_0016 == 7) {
                    message = 0x2A23;
                }
            } else {
                if (lbl_8063ED90->_0016 <= 2) {
                    message = 0x2A1F;
                } else if (lbl_8063ED90->_0016 == 3) {
                    message = 0x2A22;
                } else if (lbl_8063ED90->_0016 == 4) {
                    message = 0x2A23;
                }
            }
            break;
        case 0x3EF:
            if (fn_80162A90(0x39) == 0) {
                if (lbl_8063ED90->_0016 <= 5) {
                    message = 0x2A1C;
                } else if (lbl_8063ED90->_0016 == 6) {
                    message = 0x2A22;
                } else if (lbl_8063ED90->_0016 == 7) {
                    message = 0x2A23;
                }
            } else {
                message = 0x2A1C;
            }
            break;
        default: message = 0x2A13; break;
    }
    return message;
}

// TODO Name: whether _0016 of the object of fn_8011C974 is past the count of the row, or a multiple of ten for row 29
BOOL fn_8008AEC0() {
    s32 id = fn_8008A5D4();
    if (id == 29) {
        return lbl_8063ED90->_0016 % 10 == 0;
    }
    return lbl_8063CE34._60.fn_80397FE0(id) <= lbl_8063ED90->_0016 - 1;
}

// TODO Name: one plus the bit field that the row of fn_8008A5D4 names, 0 when it names none
u32 fn_8008AF50(s32 arg0) {
    u16 bitField = lbl_8063CE34._60.fn_80397F34(fn_8008A5D4(), arg0 == 2);
    if (bitField != 0) {
        return fn_80162A90(bitField) + 1;
    }
    return 0;
}

// TODO Name: draws the winners of a round of sixteen, and sets the opponent of the player for that round
void fn_8008AFB4(s32 round, Unk8011C974 *arg1) {
    u8 *firstRound = arg1->_0148._0;
    u8 *secondRound = arg1->_0148._8;
    if (round <= 1) {
        memset(firstRound, 0, sizeof(arg1->_0148));
    }
    if (round > 16) {
        return;
    }
    s32 opponent = 0;
    switch (round) {
        case 1:
            opponent = 1;
            for (int i = 0; i < 8; i++) {
                firstRound[i] = i * 2 + drawRandom() % 2;
            }
            firstRound[0] = 0;
            break;
        case 2:
            opponent = firstRound[1];
            for (int i = 0; i < 4; i++) {
                secondRound[i] = drawRandom() % 2 ? firstRound[i * 2] : firstRound[i * 2 + 1];
            }
            secondRound[0] = 0;
            break;
        case 3:
            opponent = secondRound[1];
            arg1->_0148._c[1] = drawRandom() % 2 ? secondRound[2] : secondRound[3];
            arg1->_0148._c[0] = 0;
            break;
        case 4: opponent = arg1->_0148._c[1]; break;
    }
    arg1->_3bac[1][0] = arg1->_6c0c[opponent];
    arg1->_0118[0] = arg1->_0158[opponent]._0;
    arg1->_0118[1] = arg1->_0158[opponent]._2;
    arg1->_011c[0] = arg1->_0158[opponent]._4[0];
    arg1->_011c[1] = arg1->_0158[opponent]._4[1];
    arg1->_011c[2] = arg1->_0158[opponent]._4[2];
    arg1->_011c[3] = arg1->_0158[opponent]._4[3];
    arg1->_0120[0] = arg1->_0158[opponent]._8[0];
    arg1->_0120[1] = arg1->_0158[opponent]._8[1];
    arg1->_0120[2] = arg1->_0158[opponent]._8[2];
    arg1->_0120[3] = arg1->_0158[opponent]._8[3];
    arg1->_0124 = arg1->_0158[opponent]._c;
    fn_8011C99C(2, &arg1->_3bac[1][0]);
}

// TODO Name: fn_800834E0 calls fn_8008B3A8 when it is TRUE, and fn_80081308 gives it to fn_800E69A4
BOOL fn_8008B344() {
    if (!fn_8008AEC0()) {
        return FALSE;
    }
    u16 bitField = lbl_8063CE34._60.fn_80398068(fn_8008A5D4());
    if (bitField == 0) {
        return FALSE;
    }
    return fn_80162A90(bitField) == 0;
}

// TODO Name: fn_800834E0 calls it when fn_8008B344 is TRUE, after fn_8003C4BC
void fn_8008B3A8() {
    if (fn_8008AEC0()) {
        u16 bitField = lbl_8063CE34._60.fn_80398068(fn_8008A5D4());
        if (bitField != 0) {
            fn_80162940(bitField, 1, TRUE);
        }
    }
}

// TODO Name: gives the reward arg0 to the Pokemon of the player and chooses its message
void fn_8008B3FC(u32 arg0) {
    s32 slot = -1;
    switch (arg0) {
        case 0:
        case 1:
        case 14:
        case 15:
        case 24:
            fn_80150FA8(0, FALSE);
            lbl_8063EE32 = 0x2AEE;
            break;
        case 2:
        case 3:
        case 4: {
            u32 flags = fn_8008BAA8(&slot);
            if (flags != 0) {
                fn_80150FA8(flags, FALSE);
                lbl_8063EE32 = 0x2AE7;
            } else {
                lbl_8063EE32 = 0x525A;
            }
            break;
        }
        case 5:
        case 6: {
            u32 flags = fn_8008BE4C(&slot);
            if (flags != 0) {
                fn_80150FA8(flags, FALSE);
                lbl_8063EE32 = 0x2AED;
            } else {
                lbl_8063EE32 = 0x525D;
            }
            break;
        }
        case 7:
        case 8:
            fn_80150FA8(0x43F, FALSE);
            lbl_8063EE32 = 0x2AEA;
            lbl_8063EE30 = 10;
            break;
        case 9:
            fn_80150FA8(0xF3F, FALSE);
            lbl_8063EE32 = 0x2AE4;
            lbl_8063EE30 = 10;
            break;
        case 10:
        case 11:
            fn_80150FA8(0x13F, FALSE);
            lbl_8063EE32 = 0x2AE6;
            lbl_8063EE30 = 10;
            break;
        case 12:
        case 13:
            fn_80150FA8(0x23F, FALSE);
            lbl_8063EE32 = 0x2AE8;
            lbl_8063EE30 = 10;
            break;
        case 16:
        case 17: {
            u32 flags = fn_8008B970(&slot);
            if (flags != 0) {
                fn_80150FA8(flags, FALSE);
                lbl_8063EE32 = 0x2AEB;
            } else {
                lbl_8063EE32 = 0x525C;
            }
            break;
        }
        case 18:
        case 19:
        case 20: {
            u32 flags = fn_8008BBA0(&slot);
            if (flags != 0) {
                fn_80150FA8(flags, FALSE);
                lbl_8063EE32 = 0x2AE9;
            } else {
                lbl_8063EE32 = 0x525B;
            }
            break;
        }
        case 21:
        case 22:
            fn_80150FA8(0x83F, FALSE);
            lbl_8063EE32 = 0x2AEC;
            lbl_8063EE30 = 10;
            break;
        case 23: {
            u32 flags = fn_8008B754(&slot);
            if (flags != 0) {
                fn_80150FA8(flags, FALSE);
                lbl_8063EE32 = 0x2AE5;
            } else {
                lbl_8063EE32 = 0x5259;
            }
            break;
        }
    }
    if (slot > 0) {
        lbl_8063EE30 = slot;
    }
    if (lbl_8063EE30 > 0) {
        fn_80253DB0(lbl_8047AA88[19], 0, 0);
    }
    lbl_8063ECFC = 1;
}

// TODO Name: copies at most size - 1 characters of a text, and ends the copy with a zero
void fn_8008B620(u16 *to, const u16 *from, s32 size) {
    for (s32 i = 0; i < size - 1; i++) {
        if (from[0] == 0 || (from[0] == 0xFFFF && from[1] == 0xFFFF)) {
            *to = 0;
            break;
        }
        *to++ = *from++;
    }
    *to = 0;
}

// TODO Name: whether hp / maxHp is less than *lowest, which then takes it
BOOL fn_8008B678(u32 maxHp, u32 hp, f32 *lowest) {
    if (maxHp != hp) {
        f32 ratio = (f32)hp / (f32)maxHp;
        if (*lowest > ratio) {
            *lowest = ratio;
            return TRUE;
        }
    }
    return FALSE;
}

// TODO Name: number of Pokemon of the player with HP left
s32 fn_8008B6D4() {
    s32 count = 0;
    for (u32 i = 0; i < lbl_8063ED40; i++) {
        if (Pokemon_GetValue(lbl_8063ED90->_575c[0][0]._004[i].mon(), MON_DATA_HP, NULL) != 0) {
            count++;
        }
    }
    return count;
}

// TODO Name: picks the Pokemon to heal of everything; returns the flags of fn_80150FA8
u32 fn_8008B754(s32 *arg0) {
    u16 i;
    Unk8011C974_575C_004 *mon;
    if (lbl_8063ED40 == 0) {
        return 0;
    }
    u8 slots[MAX_PARTY_SIZE];
    s32 count = 0;
    memset(slots, 0, sizeof(slots));
    for (i = 0; i < lbl_8063ED40; i++) {
        mon = &lbl_8063ED90->_575c[0][0]._004[i];
        if (Pokemon_GetValue(mon->mon(), MON_DATA_HP, NULL) != 0) {
            u8 status = Pokemon_GetValue(mon->mon(), MON_DATA_STATUS, NULL);
            if (status != 0) {
                slots[count++] = i;
            }
        }
    }
    if (count == 0) {
        u32 flags = fn_8008BAA8(arg0);
        if (flags != 0) {
            return flags | 0xF00;
        }
        flags = fn_8008BBA0(arg0);
        if (flags != 0) {
            return flags | 0xF00;
        }
        flags = fn_8008BE4C(arg0);
        u32 result = 0;
        if (flags != 0) {
            result = flags | 0xF00;
        }
        return result;
    }
    f32 lowest = 1.0f;
    s32 slot = -1;
    for (i = 0; i < count; i++) {
        mon = &lbl_8063ED90->_575c[0][0]._004[slots[i]];
        Pokemon_GetBoxPokemon(mon->mon());
        if (fn_8008B678(Pokemon_GetValue(mon->mon(), MON_DATA_MAX_HP, NULL),
                        Pokemon_GetValue(mon->mon(), MON_DATA_HP, NULL),
                        &lowest)) {
            slot = slots[i];
        }
    }
    if (slot < 0) {
        slot = slots[(s32)drawRandom() % count];
    }
    mon = &lbl_8063ED90->_575c[0][0]._004[slot];
    *arg0 = slot;
    fn_8008B620(lbl_8047B060, fn_8005697C(&mon->mon()->box), ARRAY_LENGTH(lbl_8047B060));
    return (1 << slot) | 0xF00;
}

// TODO Name: picks a Pokemon with HP left and a status; returns the flags of fn_80150FA8
u32 fn_8008B970(s32 *arg0) {
    if (lbl_8063ED40 == 0) {
        return 0;
    }
    BoxPokemon *boxMon;
    BOOL found = FALSE;
    Unk8011C974_575C_004 *mon;
    s32 slot = (s32)drawRandom() % (s32)lbl_8063ED40;
    for (u16 i = 0; i < lbl_8063ED40; i++) {
        mon = &lbl_8063ED90->_575c[0][0]._004[slot];
        boxMon = Pokemon_GetBoxPokemon(mon->mon());
        if (Pokemon_GetValue(mon->mon(), MON_DATA_HP, NULL) != 0) {
            u8 status = Pokemon_GetValue(mon->mon(), MON_DATA_STATUS, NULL);
            if (status != 0) {
                found = TRUE;
                break;
            }
        }
        slot++;
        if (slot == lbl_8063ED40) {
            slot = 0;
        }
    }
    if (found) {
        fn_8008B620(lbl_8047B060, fn_8005697C(boxMon), ARRAY_LENGTH(lbl_8047B060));
        *arg0 = slot;
        return (1 << slot) | 0x400;
    }
    return 0;
}

// TODO Name: picks the Pokemon with the least HP for its maximum; returns the flags of fn_80150FA8
u32 fn_8008BAA8(s32 *arg0) {
    s32 slot = -1;
    Unk8011C974_575C_004 *mon;
    u16 i;
    f32 lowest = 1.0f;
    for (i = 0; i < lbl_8063ED40; i++) {
        mon = &lbl_8063ED90->_575c[0][0]._004[i];
        Pokemon_GetBoxPokemon(mon->mon());
        if (fn_8008B678(Pokemon_GetValue(mon->mon(), MON_DATA_MAX_HP, NULL),
                        Pokemon_GetValue(mon->mon(), MON_DATA_HP, NULL),
                        &lowest)) {
            slot = i;
        }
    }
    if (slot < 0) {
        return 0;
    }
    fn_8008B620(lbl_8047B060,
                fn_8005697C(&lbl_8063ED90->_575c[0][0]._004[slot].mon()->box),
                ARRAY_LENGTH(lbl_8047B060));
    *arg0 = slot;
    return (1 << slot) | 0x100;
}

// TODO Name: picks the Pokemon with the least PP for their maximum; returns the flags of fn_80150FA8
u32 fn_8008BBA0(s32 *arg0) {
    f32 sum;
    f32 lowest = 1.0f;
    s32 slot = -1;
    for (u16 i = 0; i < lbl_8063ED40; i++) {
        Unk8011C974_575C_004 *mon = &lbl_8063ED90->_575c[0][0]._004[i];
        Pokemon_GetBoxPokemon(mon->mon());
        sum = 0.0f;
        s32 count = 0;
        s32 pp;
        s32 maxPp;
        pp = Pokemon_GetValue(mon->mon(), MON_DATA_MOVE1_PP, NULL);
        maxPp = Pokemon_GetValue(mon->mon(), MON_DATA_MOVE1_MAX_PP, NULL);
        if (maxPp != 0 && pp != maxPp) {
            count++;
            sum += (f32)pp / (f32)maxPp;
        }
        pp = Pokemon_GetValue(mon->mon(), MON_DATA_MOVE2_PP, NULL);
        maxPp = Pokemon_GetValue(mon->mon(), MON_DATA_MOVE2_MAX_PP, NULL);
        if (maxPp != 0 && pp != maxPp) {
            count++;
            sum += (f32)pp / (f32)maxPp;
        }
        pp = Pokemon_GetValue(mon->mon(), MON_DATA_MOVE3_PP, NULL);
        maxPp = Pokemon_GetValue(mon->mon(), MON_DATA_MOVE3_MAX_PP, NULL);
        if (maxPp != 0 && pp != maxPp) {
            count++;
            sum += (f32)pp / (f32)maxPp;
        }
        pp = Pokemon_GetValue(mon->mon(), MON_DATA_MOVE4_PP, NULL);
        maxPp = Pokemon_GetValue(mon->mon(), MON_DATA_MOVE4_MAX_PP, NULL);
        if (maxPp != 0 && pp != maxPp) {
            count++;
            sum += (f32)pp / (f32)maxPp;
        }
        if (count != 0) {
            f32 average = sum / (f32)count;
            if (average < lowest) {
                lowest = average;
                slot = i;
            }
        }
    }
    if (slot < 0) {
        return 0;
    }
    fn_8008B620(lbl_8047B060,
                fn_8005697C(&lbl_8063ED90->_575c[0][0]._004[slot].mon()->box),
                ARRAY_LENGTH(lbl_8047B060));
    *arg0 = slot;
    return (1 << slot) | 0x200;
}

// TODO Name: picks a Pokemon with HP left that no longer holds its item; returns the flags of fn_80150FA8
u32 fn_8008BE4C(s32 *arg0) {
    if (lbl_8063ED40 == 0) {
        return 0;
    }
    BoxPokemon *boxMon;
    BOOL found = FALSE;
    Unk8011C974_575C_004 *mon;
    s32 slot = (s32)drawRandom() % (s32)lbl_8063ED40;
    for (u16 i = 0; i < lbl_8063ED40; i++) {
        Unk80058EA0_1FC *original = &lbl_8063ED90->_1ffc[0][0]._1fc[slot];
        mon = &lbl_8063ED90->_575c[0][0]._004[slot];
        boxMon = Pokemon_GetBoxPokemon(mon->mon());
        if (Pokemon_GetValue(mon->mon(), MON_DATA_HP, NULL) != 0) {
            u32 originalItem = BoxPokemon_GetValue(original->boxMon(), MON_DATA_HELD_ITEM, NULL);
            u32 item = BoxPokemon_GetValue(boxMon, MON_DATA_HELD_ITEM, NULL);
            if (originalItem != 0 && item == 0) {
                found = TRUE;
                break;
            }
        }
        slot++;
        if (slot == lbl_8063ED40) {
            slot = 0;
        }
    }
    if (found) {
        *arg0 = slot;
        fn_8008B620(lbl_8047B060, fn_8005697C(boxMon), ARRAY_LENGTH(lbl_8047B060));
        return (1 << slot) | 0x800;
    }
    return 0;
}

// TODO Name: next button of the menu in a direction, among those that lbl_8047A9B0 allows; 0 for none. The directions
// are 1 up, 2 left, 3 right and 4 down, in the order of the arguments of fn_800599C8.
u16 fn_8008BFAC(u32 from, s32 direction) {
    switch (direction) {
        case 1:
            switch (from) {
                case 1:
                case 2:
                case 3:
                case 4: return 30;
                case 5:
                    if (lbl_8047A9B0[1]) {
                        return 1;
                    }
                    if (lbl_8047A9B0[2]) {
                        return 2;
                    }
                    if (lbl_8047A9B0[3]) {
                        return 3;
                    }
                    if (lbl_8047A9B0[4]) {
                        return 4;
                    }
                    break;
                case 6:
                    if (lbl_8047A9B0[2]) {
                        return 2;
                    }
                    if (lbl_8047A9B0[3]) {
                        return 3;
                    }
                    if (lbl_8047A9B0[1]) {
                        return 1;
                    }
                    if (lbl_8047A9B0[4]) {
                        return 4;
                    }
                    break;
                case 7:
                    if (lbl_8047A9B0[3]) {
                        return 3;
                    }
                    if (lbl_8047A9B0[4]) {
                        return 4;
                    }
                    if (lbl_8047A9B0[2]) {
                        return 2;
                    }
                    if (lbl_8047A9B0[1]) {
                        return 1;
                    }
                    break;
                case 8:
                    if (lbl_8047A9B0[4]) {
                        return 4;
                    }
                    if (lbl_8047A9B0[3]) {
                        return 3;
                    }
                    if (lbl_8047A9B0[2]) {
                        return 2;
                    }
                    if (lbl_8047A9B0[1]) {
                        return 1;
                    }
                    break;
                case 9:
                    if (lbl_8047A9B0[5]) {
                        return 5;
                    }
                    if (lbl_8047A9B0[1]) {
                        return 1;
                    }
                    if (lbl_8047A9B0[6]) {
                        return 6;
                    }
                    if (lbl_8047A9B0[7]) {
                        return 7;
                    }
                    if (lbl_8047A9B0[8]) {
                        return 8;
                    }
                    if (lbl_8047A9B0[2]) {
                        return 2;
                    }
                    if (lbl_8047A9B0[3]) {
                        return 3;
                    }
                    if (lbl_8047A9B0[4]) {
                        return 4;
                    }
                    break;
                case 10:
                    if (lbl_8047A9B0[6]) {
                        return 6;
                    }
                    if (lbl_8047A9B0[2]) {
                        return 2;
                    }
                    if (lbl_8047A9B0[7]) {
                        return 7;
                    }
                    if (lbl_8047A9B0[5]) {
                        return 5;
                    }
                    if (lbl_8047A9B0[8]) {
                        return 8;
                    }
                    if (lbl_8047A9B0[3]) {
                        return 3;
                    }
                    if (lbl_8047A9B0[1]) {
                        return 1;
                    }
                    if (lbl_8047A9B0[4]) {
                        return 4;
                    }
                    break;
                case 11:
                    if (lbl_8047A9B0[7]) {
                        return 7;
                    }
                    if (lbl_8047A9B0[3]) {
                        return 3;
                    }
                    if (lbl_8047A9B0[8]) {
                        return 8;
                    }
                    if (lbl_8047A9B0[6]) {
                        return 6;
                    }
                    if (lbl_8047A9B0[5]) {
                        return 5;
                    }
                    if (lbl_8047A9B0[4]) {
                        return 4;
                    }
                    if (lbl_8047A9B0[2]) {
                        return 2;
                    }
                    if (lbl_8047A9B0[1]) {
                        return 1;
                    }
                    break;
                case 12:
                    if (lbl_8047A9B0[8]) {
                        return 8;
                    }
                    if (lbl_8047A9B0[4]) {
                        return 4;
                    }
                    if (lbl_8047A9B0[7]) {
                        return 7;
                    }
                    if (lbl_8047A9B0[6]) {
                        return 6;
                    }
                    if (lbl_8047A9B0[5]) {
                        return 5;
                    }
                    if (lbl_8047A9B0[3]) {
                        return 3;
                    }
                    if (lbl_8047A9B0[2]) {
                        return 2;
                    }
                    if (lbl_8047A9B0[1]) {
                        return 1;
                    }
                    break;
                case 13:
                    if (lbl_8047A9B0[12]) {
                        return 12;
                    }
                    if (lbl_8047A9B0[11]) {
                        return 11;
                    }
                    if (lbl_8047A9B0[10]) {
                        return 10;
                    }
                    if (lbl_8047A9B0[9]) {
                        return 9;
                    }
                    if (lbl_8047A9B0[8]) {
                        return 8;
                    }
                    if (lbl_8047A9B0[7]) {
                        return 7;
                    }
                    if (lbl_8047A9B0[6]) {
                        return 6;
                    }
                    if (lbl_8047A9B0[5]) {
                        return 5;
                    }
                    if (lbl_8047A9B0[4]) {
                        return 4;
                    }
                    if (lbl_8047A9B0[3]) {
                        return 3;
                    }
                    if (lbl_8047A9B0[2]) {
                        return 2;
                    }
                    if (lbl_8047A9B0[1]) {
                        return 1;
                    }
                    break;
                default: return 0;
            }
            break;
        case 2:
            switch (from) {
                case 1:
                    if (lbl_8047A9B0[4]) {
                        return 4;
                    }
                    if (lbl_8047A9B0[8]) {
                        return 8;
                    }
                    if (lbl_8047A9B0[12]) {
                        return 12;
                    }
                    break;
                case 5:
                    if (lbl_8047A9B0[8]) {
                        return 8;
                    }
                    if (lbl_8047A9B0[4]) {
                        return 4;
                    }
                    if (lbl_8047A9B0[12]) {
                        return 12;
                    }
                    break;
                case 9:
                    if (lbl_8047A9B0[12]) {
                        return 12;
                    }
                    if (lbl_8047A9B0[8]) {
                        return 8;
                    }
                    if (lbl_8047A9B0[4]) {
                        return 4;
                    }
                    break;
                case 13: return 0;
                case 2:
                    if (lbl_8047A9B0[1]) {
                        return 1;
                    }
                    if (lbl_8047A9B0[5]) {
                        return 5;
                    }
                    if (lbl_8047A9B0[9]) {
                        return 9;
                    }
                    break;
                case 6:
                    if (lbl_8047A9B0[5]) {
                        return 5;
                    }
                    if (lbl_8047A9B0[1]) {
                        return 1;
                    }
                    if (lbl_8047A9B0[9]) {
                        return 9;
                    }
                    break;
                case 10:
                    if (lbl_8047A9B0[9]) {
                        return 9;
                    }
                    if (lbl_8047A9B0[5]) {
                        return 5;
                    }
                    if (lbl_8047A9B0[1]) {
                        return 1;
                    }
                    break;
                case 3:
                    if (lbl_8047A9B0[2]) {
                        return 2;
                    }
                    if (lbl_8047A9B0[1]) {
                        return 1;
                    }
                    if (lbl_8047A9B0[6]) {
                        return 6;
                    }
                    if (lbl_8047A9B0[10]) {
                        return 10;
                    }
                    if (lbl_8047A9B0[5]) {
                        return 5;
                    }
                    if (lbl_8047A9B0[9]) {
                        return 9;
                    }
                    break;
                case 7:
                    if (lbl_8047A9B0[6]) {
                        return 6;
                    }
                    if (lbl_8047A9B0[5]) {
                        return 5;
                    }
                    if (lbl_8047A9B0[2]) {
                        return 2;
                    }
                    if (lbl_8047A9B0[10]) {
                        return 10;
                    }
                    if (lbl_8047A9B0[1]) {
                        return 1;
                    }
                    if (lbl_8047A9B0[9]) {
                        return 9;
                    }
                    break;
                case 11:
                    if (lbl_8047A9B0[10]) {
                        return 10;
                    }
                    if (lbl_8047A9B0[9]) {
                        return 9;
                    }
                    if (lbl_8047A9B0[6]) {
                        return 6;
                    }
                    if (lbl_8047A9B0[2]) {
                        return 2;
                    }
                    if (lbl_8047A9B0[5]) {
                        return 5;
                    }
                    if (lbl_8047A9B0[1]) {
                        return 1;
                    }
                    break;
                case 4:
                    if (lbl_8047A9B0[3]) {
                        return 3;
                    }
                    if (lbl_8047A9B0[2]) {
                        return 2;
                    }
                    if (lbl_8047A9B0[1]) {
                        return 1;
                    }
                    if (lbl_8047A9B0[7]) {
                        return 7;
                    }
                    if (lbl_8047A9B0[11]) {
                        return 11;
                    }
                    if (lbl_8047A9B0[6]) {
                        return 6;
                    }
                    if (lbl_8047A9B0[10]) {
                        return 10;
                    }
                    if (lbl_8047A9B0[5]) {
                        return 5;
                    }
                    if (lbl_8047A9B0[9]) {
                        return 9;
                    }
                    break;
                case 8:
                    if (lbl_8047A9B0[7]) {
                        return 7;
                    }
                    if (lbl_8047A9B0[6]) {
                        return 6;
                    }
                    if (lbl_8047A9B0[5]) {
                        return 5;
                    }
                    if (lbl_8047A9B0[3]) {
                        return 3;
                    }
                    if (lbl_8047A9B0[11]) {
                        return 11;
                    }
                    if (lbl_8047A9B0[2]) {
                        return 2;
                    }
                    if (lbl_8047A9B0[10]) {
                        return 10;
                    }
                    if (lbl_8047A9B0[1]) {
                        return 1;
                    }
                    if (lbl_8047A9B0[9]) {
                        return 9;
                    }
                    break;
                case 12:
                    if (lbl_8047A9B0[11]) {
                        return 11;
                    }
                    if (lbl_8047A9B0[10]) {
                        return 10;
                    }
                    if (lbl_8047A9B0[9]) {
                        return 9;
                    }
                    if (lbl_8047A9B0[7]) {
                        return 7;
                    }
                    if (lbl_8047A9B0[3]) {
                        return 3;
                    }
                    if (lbl_8047A9B0[6]) {
                        return 6;
                    }
                    if (lbl_8047A9B0[2]) {
                        return 2;
                    }
                    if (lbl_8047A9B0[1]) {
                        return 1;
                    }
                    if (lbl_8047A9B0[5]) {
                        return 5;
                    }
                    break;
                default: return 0;
            }
            break;
        case 3:
            switch (from) {
                case 4:
                    if (lbl_8047A9B0[1]) {
                        return 1;
                    }
                    if (lbl_8047A9B0[5]) {
                        return 5;
                    }
                    if (lbl_8047A9B0[9]) {
                        return 9;
                    }
                    break;
                case 8:
                    if (lbl_8047A9B0[5]) {
                        return 5;
                    }
                    if (lbl_8047A9B0[9]) {
                        return 9;
                    }
                    if (lbl_8047A9B0[1]) {
                        return 1;
                    }
                    break;
                case 12:
                    if (lbl_8047A9B0[9]) {
                        return 9;
                    }
                    if (lbl_8047A9B0[5]) {
                        return 5;
                    }
                    if (lbl_8047A9B0[1]) {
                        return 1;
                    }
                    break;
                case 13: return 0;
                case 1:
                    if (lbl_8047A9B0[2]) {
                        return 2;
                    }
                    if (lbl_8047A9B0[3]) {
                        return 3;
                    }
                    if (lbl_8047A9B0[4]) {
                        return 4;
                    }
                    if (lbl_8047A9B0[6]) {
                        return 6;
                    }
                    if (lbl_8047A9B0[10]) {
                        return 10;
                    }
                    if (lbl_8047A9B0[7]) {
                        return 7;
                    }
                    if (lbl_8047A9B0[11]) {
                        return 11;
                    }
                    if (lbl_8047A9B0[8]) {
                        return 8;
                    }
                    if (lbl_8047A9B0[12]) {
                        return 12;
                    }
                    if (lbl_8047A9B0[13]) {
                        return 30;
                    }
                    break;
                case 5:
                    if (lbl_8047A9B0[6]) {
                        return 6;
                    }
                    if (lbl_8047A9B0[7]) {
                        return 7;
                    }
                    if (lbl_8047A9B0[8]) {
                        return 8;
                    }
                    if (lbl_8047A9B0[2]) {
                        return 2;
                    }
                    if (lbl_8047A9B0[10]) {
                        return 10;
                    }
                    if (lbl_8047A9B0[3]) {
                        return 3;
                    }
                    if (lbl_8047A9B0[11]) {
                        return 11;
                    }
                    if (lbl_8047A9B0[4]) {
                        return 4;
                    }
                    if (lbl_8047A9B0[12]) {
                        return 12;
                    }
                    if (lbl_8047A9B0[13]) {
                        return 30;
                    }
                    break;
                case 9:
                    if (lbl_8047A9B0[10]) {
                        return 10;
                    }
                    if (lbl_8047A9B0[11]) {
                        return 11;
                    }
                    if (lbl_8047A9B0[12]) {
                        return 12;
                    }
                    if (lbl_8047A9B0[6]) {
                        return 6;
                    }
                    if (lbl_8047A9B0[2]) {
                        return 2;
                    }
                    if (lbl_8047A9B0[7]) {
                        return 7;
                    }
                    if (lbl_8047A9B0[3]) {
                        return 3;
                    }
                    if (lbl_8047A9B0[8]) {
                        return 8;
                    }
                    if (lbl_8047A9B0[4]) {
                        return 4;
                    }
                    if (lbl_8047A9B0[13]) {
                        return 30;
                    }
                    break;
                case 2:
                    if (lbl_8047A9B0[3]) {
                        return 3;
                    }
                    if (lbl_8047A9B0[4]) {
                        return 4;
                    }
                    if (lbl_8047A9B0[7]) {
                        return 7;
                    }
                    if (lbl_8047A9B0[11]) {
                        return 11;
                    }
                    if (lbl_8047A9B0[8]) {
                        return 8;
                    }
                    if (lbl_8047A9B0[12]) {
                        return 12;
                    }
                    if (lbl_8047A9B0[13]) {
                        return 30;
                    }
                    break;
                case 6:
                    if (lbl_8047A9B0[7]) {
                        return 7;
                    }
                    if (lbl_8047A9B0[8]) {
                        return 8;
                    }
                    if (lbl_8047A9B0[3]) {
                        return 3;
                    }
                    if (lbl_8047A9B0[11]) {
                        return 11;
                    }
                    if (lbl_8047A9B0[4]) {
                        return 4;
                    }
                    if (lbl_8047A9B0[12]) {
                        return 12;
                    }
                    if (lbl_8047A9B0[13]) {
                        return 30;
                    }
                    break;
                case 10:
                    if (lbl_8047A9B0[11]) {
                        return 11;
                    }
                    if (lbl_8047A9B0[12]) {
                        return 12;
                    }
                    if (lbl_8047A9B0[7]) {
                        return 7;
                    }
                    if (lbl_8047A9B0[3]) {
                        return 3;
                    }
                    if (lbl_8047A9B0[8]) {
                        return 8;
                    }
                    if (lbl_8047A9B0[4]) {
                        return 4;
                    }
                    if (lbl_8047A9B0[13]) {
                        return 30;
                    }
                    break;
                case 3:
                    if (lbl_8047A9B0[4]) {
                        return 4;
                    }
                    if (lbl_8047A9B0[8]) {
                        return 8;
                    }
                    if (lbl_8047A9B0[12]) {
                        return 12;
                    }
                    if (lbl_8047A9B0[13]) {
                        return 30;
                    }
                    break;
                case 7:
                    if (lbl_8047A9B0[8]) {
                        return 8;
                    }
                    if (lbl_8047A9B0[4]) {
                        return 4;
                    }
                    if (lbl_8047A9B0[12]) {
                        return 12;
                    }
                    if (lbl_8047A9B0[13]) {
                        return 30;
                    }
                    break;
                case 11:
                    if (lbl_8047A9B0[12]) {
                        return 12;
                    }
                    if (lbl_8047A9B0[8]) {
                        return 8;
                    }
                    if (lbl_8047A9B0[4]) {
                        return 4;
                    }
                    if (lbl_8047A9B0[13]) {
                        return 30;
                    }
                    break;
                default: return 0;
            }
            break;
        case 4:
            switch (from) {
                case 1:
                    if (lbl_8047A9B0[5]) {
                        return 5;
                    }
                    if (lbl_8047A9B0[9]) {
                        return 9;
                    }
                    if (lbl_8047A9B0[6]) {
                        return 6;
                    }
                    if (lbl_8047A9B0[7]) {
                        return 7;
                    }
                    if (lbl_8047A9B0[8]) {
                        return 8;
                    }
                    if (lbl_8047A9B0[10]) {
                        return 10;
                    }
                    if (lbl_8047A9B0[11]) {
                        return 11;
                    }
                    if (lbl_8047A9B0[12]) {
                        return 12;
                    }
                    if (lbl_8047A9B0[13]) {
                        return 30;
                    }
                    break;
                case 2:
                    if (lbl_8047A9B0[6]) {
                        return 6;
                    }
                    if (lbl_8047A9B0[10]) {
                        return 10;
                    }
                    if (lbl_8047A9B0[5]) {
                        return 5;
                    }
                    if (lbl_8047A9B0[7]) {
                        return 7;
                    }
                    if (lbl_8047A9B0[8]) {
                        return 8;
                    }
                    if (lbl_8047A9B0[9]) {
                        return 9;
                    }
                    if (lbl_8047A9B0[11]) {
                        return 11;
                    }
                    if (lbl_8047A9B0[12]) {
                        return 12;
                    }
                    if (lbl_8047A9B0[13]) {
                        return 30;
                    }
                    break;
                case 3:
                    if (lbl_8047A9B0[7]) {
                        return 7;
                    }
                    if (lbl_8047A9B0[11]) {
                        return 11;
                    }
                    if (lbl_8047A9B0[6]) {
                        return 6;
                    }
                    if (lbl_8047A9B0[8]) {
                        return 8;
                    }
                    if (lbl_8047A9B0[5]) {
                        return 5;
                    }
                    if (lbl_8047A9B0[10]) {
                        return 10;
                    }
                    if (lbl_8047A9B0[12]) {
                        return 12;
                    }
                    if (lbl_8047A9B0[9]) {
                        return 9;
                    }
                    if (lbl_8047A9B0[13]) {
                        return 30;
                    }
                    break;
                case 4:
                    if (lbl_8047A9B0[8]) {
                        return 8;
                    }
                    if (lbl_8047A9B0[12]) {
                        return 12;
                    }
                    if (lbl_8047A9B0[7]) {
                        return 7;
                    }
                    if (lbl_8047A9B0[6]) {
                        return 6;
                    }
                    if (lbl_8047A9B0[5]) {
                        return 5;
                    }
                    if (lbl_8047A9B0[11]) {
                        return 11;
                    }
                    if (lbl_8047A9B0[10]) {
                        return 10;
                    }
                    if (lbl_8047A9B0[9]) {
                        return 9;
                    }
                    if (lbl_8047A9B0[13]) {
                        return 30;
                    }
                    break;
                case 5:
                    if (lbl_8047A9B0[9]) {
                        return 9;
                    }
                    if (lbl_8047A9B0[10]) {
                        return 10;
                    }
                    if (lbl_8047A9B0[11]) {
                        return 11;
                    }
                    if (lbl_8047A9B0[12]) {
                        return 12;
                    }
                    if (lbl_8047A9B0[13]) {
                        return 30;
                    }
                    break;
                case 6:
                    if (lbl_8047A9B0[10]) {
                        return 10;
                    }
                    if (lbl_8047A9B0[9]) {
                        return 9;
                    }
                    if (lbl_8047A9B0[11]) {
                        return 11;
                    }
                    if (lbl_8047A9B0[12]) {
                        return 12;
                    }
                    if (lbl_8047A9B0[13]) {
                        return 30;
                    }
                    break;
                case 7:
                    if (lbl_8047A9B0[11]) {
                        return 11;
                    }
                    if (lbl_8047A9B0[10]) {
                        return 10;
                    }
                    if (lbl_8047A9B0[12]) {
                        return 12;
                    }
                    if (lbl_8047A9B0[9]) {
                        return 9;
                    }
                    if (lbl_8047A9B0[13]) {
                        return 30;
                    }
                    break;
                case 8:
                    if (lbl_8047A9B0[12]) {
                        return 12;
                    }
                    if (lbl_8047A9B0[11]) {
                        return 11;
                    }
                    if (lbl_8047A9B0[10]) {
                        return 10;
                    }
                    if (lbl_8047A9B0[9]) {
                        return 9;
                    }
                    if (lbl_8047A9B0[13]) {
                        return 30;
                    }
                    break;
                case 9:
                case 10:
                case 11:
                case 12: return 30;
                case 13:
                    if (lbl_8047A9B0[1]) {
                        return 1;
                    }
                    if (lbl_8047A9B0[2]) {
                        return 2;
                    }
                    if (lbl_8047A9B0[3]) {
                        return 3;
                    }
                    if (lbl_8047A9B0[4]) {
                        return 4;
                    }
                    break;
                default: return 0;
            }
            break;
    }
    return 0;
}

// TODO Name: whether no battle pass has enough Pokemon that the rules allow
// TODO Does not match yet: allowed is in r16 instead of r25, and the offset of the slot in the two arrays in r25
// instead of r20.
BOOL fn_8008D5D8() {
    u8 i;
    BOOL uniqueSpecies;
    BOOL uniqueItems;
    u8 slot;
    u8 minLevel;
    Unk80058EA0_1FC *member;
    u8 other;
    BOOL duplicate;
    BOOL allowed;
    Unk80058EA0_1FC *mon;
    u8 count;
    Unk8011C974 *obj;
    u8 pass;
    u16 species[MAX_PARTY_SIZE];
    u8 needed;
    u16 flags;

    obj = fn_8011C974();
    flags = 0;
    for (pass = 0; pass < 104; pass++) {
        u16 items[MAX_PARTY_SIZE];
        u8 maxLevel = 0;
        minLevel = 100;
        allowed = TRUE;
        count = 0;
        if (!fn_800E5AD0(pass)->_545_4) {
            continue;
        }
        for (i = 0; i < MAX_PARTY_SIZE; i++) {
            mon = fn_800E5DEC(i, pass);
            species[i] = 0;
            items[i] = 0;
            if (mon->_8a_7 && fn_80056BD4(mon->boxMon()) && !fn_80056E2C(mon->boxMon())) {
                u8 level = BoxPokemon_GetValue(mon->boxMon(), MON_DATA_LEVEL, NULL);
                if (level > maxLevel) {
                    maxLevel = level;
                }
                if (level < minLevel) {
                    minLevel = level;
                }
                count++;
                if (!lbl_8063CE34._04.fn_80390988(BoxPokemon_GetValue(mon->boxMon(), MON_DATA_SPECIES, NULL))) {
                    allowed = FALSE;
                }
                species[i] = BoxPokemon_GetValue(mon->boxMon(), MON_DATA_SPECIES, NULL);
                items[i] = BoxPokemon_GetValue(mon->boxMon(), MON_DATA_HELD_ITEM, NULL);
            }
        }
        if (obj->_000c == 0) {
            u8 rules = obj->_0014;
            needed = obj->_0019;
            if (rules == 7) {
                if (maxLevel > 5 || !allowed) {
                    continue;
                }
            }
            if (rules == 13 || rules == 7) {
                flags = 0x1800;
            }
        }
        if (flags) {
            duplicate = FALSE;
            uniqueSpecies = flags & 0x800;
            uniqueItems = flags & 0x1000;
            for (slot = 0; slot < MAX_PARTY_SIZE; slot++) {
                member = fn_800E5DEC(slot, pass);
                if (member->_8a_7) {
                    if (fn_80056BD4(member->boxMon()) && !fn_80056E2C(member->boxMon())) {
                        if (uniqueSpecies) {
                            for (other = 0; other < MAX_PARTY_SIZE; other++) {
                                if (other != slot &&
                                    species[other] == BoxPokemon_GetValue(member->boxMon(), MON_DATA_SPECIES, NULL)) {
                                    duplicate = TRUE;
                                    break;
                                }
                            }
                        }
                        if (uniqueItems) {
                            for (other = 0; other < MAX_PARTY_SIZE; other++) {
                                if (other != slot && items[other] != 0 &&
                                    items[other] == BoxPokemon_GetValue(member->boxMon(), MON_DATA_HELD_ITEM, NULL)) {
                                    duplicate = TRUE;
                                    break;
                                }
                            }
                        }
                    }
                    if (duplicate) {
                        break;
                    }
                }
            }
            if (duplicate) {
                continue;
            }
        }
        if (count >= needed && count != 0) {
            return FALSE;
        }
    }
    return TRUE;
}
