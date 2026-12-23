#include ".unsorted/80162784.hpp"

#include ".unsorted/8015D390.hpp"
#include ".unsorted/8038F1CC.hpp"
#include "decomp.h"

#include "common.hpp"

/* 0x8063F03E */ static u8 lbl_8063F03E; // object that fn_80162940 changes when arg2 is FALSE, 0 to 3

// The masks of 0 to 32 bits.
/* 0x8041F078 */ static u32 lbl_8041F078[] = {
    0x00000000, 0x00000001, 0x00000003, 0x00000007, 0x0000000F, 0x0000001F, 0x0000003F, 0x0000007F, 0x000000FF,
    0x000001FF, 0x000003FF, 0x000007FF, 0x00000FFF, 0x00001FFF, 0x00003FFF, 0x00007FFF, 0x0000FFFF, 0x0001FFFF,
    0x0003FFFF, 0x0007FFFF, 0x000FFFFF, 0x001FFFFF, 0x003FFFFF, 0x007FFFFF, 0x00FFFFFF, 0x01FFFFFF, 0x03FFFFFF,
    0x07FFFFFF, 0x0FFFFFFF, 0x1FFFFFFF, 0x3FFFFFFF, 0x7FFFFFFF, 0xFFFFFFFF,
};

// TODO Name: number of bits needed to store a value; only called by fn_80162940
u32 fn_80162784(u32 arg0) {
    return 32 - __cntlzw(arg0);
}

// TODO Name: gives each row of the table the position of its first bit; called once by fn_800559D4
void fn_80162790() {
    u32 count = lbl_8063CE34._44.fn_8039669C();
    u32 position = 0;
    for (u32 i = 0; i < count; i++) {
        lbl_8063CE34._44.fn_80396754(i, position);
        position += lbl_8063CE34._44.fn_803966B8(i);
    }
}

// TODO Name: sets every value of one of the four objects to the initial value in the table; called for each of them by
// fn_800559D4, and by fn_80161208
void fn_8016281C(u8 arg0) {
    u32 count = lbl_8063CE34._44.fn_8039669C();
    lbl_8063F03E = arg0;
    for (u32 i = 0; i < count; i++) {
        fn_80162940(i, lbl_8063CE34._44.fn_803966EC(i), FALSE);
    }
}

// TODO Name: the same as fn_8016281C for the rows of the table with _09 set to 1; called for each object by
// fn_8015D580, and by fn_80161208
void fn_8016289C(u8 arg0) {
    u32 count = lbl_8063CE34._44.fn_8039669C();
    lbl_8063F03E = arg0;
    for (u32 i = 0; i < count; i++) {
        if (lbl_8063CE34._44.fn_8039678C(i) == 1) {
            fn_80162940(i, lbl_8063CE34._44.fn_803966EC(i), FALSE);
        }
    }
}

// TODO Name: sets a value to 1; only called by fn_800DF7B0
void fn_80162934(u32 arg0) {
    fn_80162940(arg0, 1, TRUE);
}

// TODO Name: sets the value of a row of the table, cut to the width of the row, in the object of fn_8015F6E0, or in the
// one with the index lbl_8063F03E when arg2 is FALSE
void fn_80162940(u32 arg0, u32 arg1, BOOL arg2) {
    u32 width = lbl_8063CE34._44.fn_803966B8(arg0);
    u32 position = lbl_8063CE34._44.fn_80396720(arg0);
    u32 word = position / 32;
    u32 shift = position % 32;
    Unk8015F6E0 *obj;
    if (arg2) {
        obj = fn_8015F6E0();
    } else {
        obj = fn_8015F6B0(lbl_8063F03E);
    }
    u32 *words = obj->_124d8;
    if (fn_80162784(arg1) > width) {
        arg1 &= lbl_8041F078[width];
    }
    if (width > 1) {
        u32 bits;
        u32 value;
        value = words[word];
        value &= ~(lbl_8041F078[width] << shift);
        bits = arg1 << shift;
        words[word] = bits | value;
        if (width + shift >= 32) {
            u32 rest = width + shift - 32;
            value = words[word + 1];
            value &= ~lbl_8041F078[rest];
            bits = arg1 >> (width - rest);
            words[word + 1] = bits | value;
        }
    } else if (arg1 == 0) {
        words[word] &= ~(1 << shift);
    } else {
        words[word] |= 1 << shift;
    }
}

// TODO Name: the value of a row of the table in the object of fn_8015F6E0, the counterpart of fn_80162940
u32 fn_80162A90(u32 arg0) {
    u32 width = lbl_8063CE34._44.fn_803966B8(arg0);
    u32 position = lbl_8063CE34._44.fn_80396720(arg0);
    u32 word = position / 32;
    u32 shift = position % 32;
    u32 *words = fn_8015F6E0()->_124d8;
    if (width > 1) {
        u32 low = words[word];
        u32 high = words[word + 1];
        low >>= shift;
        high <<= 32 - shift;
        return (high | low) & lbl_8041F078[width];
    }
    return (words[word] >> shift) & 1;
}
