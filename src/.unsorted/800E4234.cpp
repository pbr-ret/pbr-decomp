#include ".unsorted/800E4234.hpp"

#include ".unsorted/80036F88.hpp"
#include ".unsorted/8003E03C.hpp"
#include ".unsorted/8003E854.hpp"
#include ".unsorted/800559D4.hpp"
#include ".unsorted/8005A588.hpp"
#include ".unsorted/8005B4A4.hpp"
#include ".unsorted/800AA470.hpp"
#include ".unsorted/800B9E10.hpp"
#include ".unsorted/800C5968.hpp"
#include ".unsorted/800E96C4.hpp"
#include ".unsorted/8011C974.hpp"
#include ".unsorted/80158E50.hpp"
#include ".unsorted/8015D390.hpp"
#include ".unsorted/80162784.hpp"
#include ".unsorted/8017E954.hpp"
#include ".unsorted/80226364.hpp"
#include ".unsorted/80249D38.hpp"
#include ".unsorted/80250F18.hpp"
#include ".unsorted/80253FEC.hpp"
#include ".unsorted/8038F1CC.hpp"
#include "gs/GScache.hpp"
#include "gs/GScolor.hpp"
#include "gs/GSfsys.hpp"
#include "gs/GSmem.hpp"
#include "gs/GSrender.hpp"
#include "gs/GSscene.hpp"
#include "gs/GSthread.hpp"
#include "gs/scene/GScamera.hpp"
#include "main.hpp"

#include <revolution/os.h>
#include <revolution/sc.h>
#include <string.h>

#include "common.hpp"

// TODO GSmenuModule.hpp has it as a static method, but symbols.txt names a plain function.
void fn_80203950(GSobject *object);

extern "C" {
// TODO Replace with proper imports: two methods of GSrender, which belong in its header
void fn_80234BF8(GSrender *render, f32 left, f32 top, f32 right, f32 bottom, f32 near, f32 far);
void fn_802380BC(GSrender *render, GSvertexFormat *format);
}

/* 0x8047D604 */ Unk8047D604 lbl_8047D604;

// TODO Sets up the first 0x2B records of a save: 0x25 with _545_7_6 at 0, then 6 with 1.
void fn_800E4234(Unk8015F6E0 *arg0) {
    Unk80058EA0 *records = arg0->_134d8;
    u8 i;
    for (i = 0; i < RECORD_GROUP_1; i++) {
        u32 value = i <= 0x1F ? i : i + 6;
        records[i]._544_7_1 = value;
        records[i]._544_0 = 1;
        records[i]._545_7_6 = 0;
        records[i]._545_5 = 0;
        records[i]._545_4 = 0;
        records[i]._545_3 = 0;
        records[i]._000._1ec = 0xFFFF;
        records[i]._6e6 = SCGetLanguage();
    }
    for (i = RECORD_GROUP_1; i < RECORD_GROUP_2; i++) {
        records[i]._544_7_1 = i - 5;
        records[i]._544_0 = 1;
        records[i]._545_7_6 = 1;
        records[i]._545_5 = 0;
        records[i]._545_4 = 0;
        records[i]._545_3 = 0;
        records[i]._000._1ec = 0xFFFF;
        records[i]._6e6 = SCGetLanguage();
    }
}

// TODO Clears most members of lbl_8047D604 and sets the rectangle _d8.
void fn_800E4320() {
    for (u32 i = 0; i < 4; i++) {
        lbl_8047D604._18[i] = NULL;
        lbl_8047D604._28[i] = NULL;
        lbl_8047D604._3c[i] = -1;
        lbl_8047D604._44[i] = NULL;
    }
    lbl_8047D604._0c = 0;
    lbl_8047D604._00 = NULL;
    lbl_8047D604._04 = NULL;
    lbl_8047D604._10 = NULL;
    lbl_8047D604._14 = NULL;
    lbl_8047D604._fc_3 = 0;
    lbl_8047D604._fc_2 = 0;
    lbl_8047D604._fc_1_0 = 0;
    lbl_8047D604._fd_7 = 0;
    lbl_8047D604._d8._00[0] = lbl_8047D604._d8._00[3] = 150.f;
    lbl_8047D604._d8._00[1] = lbl_8047D604._d8._00[2] = 491.f;
    lbl_8047D604._d8._10[0] = lbl_8047D604._d8._10[1] = 134.f;
    lbl_8047D604._d8._10[2] = lbl_8047D604._d8._10[3] = 347.f;
}

// TODO Points lbl_8047D604 to the records and the rows of bits of the save. When the save does not exist yet, it also
// sets the first bits, then the records 0 to 2.
void fn_800E43D0() {
    Unk8015F6E0 *save = fn_8015F6E0();
    s32 j;
    s32 row;
    s32 first;
    s32 k;
    s32 last;
    u32 bit;
    lbl_8047D604._0c = 0;
    lbl_8047D604._00 = save->_134d8;
    lbl_8047D604._04 = save->_5816c;
    lbl_8047D604._08 = save->_5822c;
    for (s32 i = 0; i < 5; i++) {
        lbl_8047D604._44[i] = NULL;
    }
    if (save->_0_31) {
        return;
    }
    for (u32 i = 0; i < 0xC0; i++) {
        lbl_8047D604._04[0][i] = 0;
    }
    for (u32 n = 0; n < 6; n++) {
        Unk80058EA0_020 parts;
        fn_800E5E48(n + 1, &parts);
        for (j = 0; j < 10; j++) {
            fn_800E5BDC(n, j, parts._2[j], TRUE);
        }
    }
    for (j = 0; j < 6; j++) {
        fn_800E5CE4(j, 1, 1, TRUE);
    }
    for (row = 0; row < 6; row++) {
        s32 base = row * 10;
        for (j = 0; j < 10; j++) {
            first = lbl_8063CE34._30.fn_80395AA4(base + j);
            last = lbl_8063CE34._30.fn_80395AD8(base + j);
            for (k = first; k <= last; k++) {
                if (lbl_8063CE34._2c.fn_80395748(k) == 2) {
                    fn_800E5CE4(row, j, k - first, TRUE);
                    break;
                }
            }
        }
    }
    fn_800E5CE4(0, 6, 0x10, TRUE);
    fn_800E5CE4(1, 6, 0xC, TRUE);
    fn_800E5CE4(2, 6, 0x10, TRUE);
    fn_800E5CE4(3, 6, 0x10, TRUE);
    fn_800E5CE4(4, 6, 0x10, TRUE);
    fn_800E5CE4(5, 6, 0x10, TRUE);
    for (j = 0; j < 3; j++) {
        if ((u8)j < RECORD_COUNT) {
            lbl_8047D604._0c = j;
        }
        fn_800E5460(0, (u8)j, (u8)j);
        fn_800E5460(5, 1, (u8)j);
        fn_800E5460(1, 1, (u8)j);
        for (bit = 0; bit < 7; bit++) {
            fn_800E512C((u8)bit, TRUE);
        }
        for (s32 mon = 0; mon < MAX_PARTY_SIZE; mon++) {
            Unk80058EA0_1FC *entry = fn_800E5DEC(mon, j);
            entry->_8a_7 = 0;
            entry->_8a_6 = 0;
            entry->_8a_5 = 0;
            entry->_8a_4 = 0;
            entry->_8b = 0;
        }
    }
}

// TODO Empty.
void fn_800E46A0() {}

// TODO Copies a message into a buffer of length characters and ends it. When length is not above 0, it copies the
// whole message, then the end mark overwrites its first two characters: the text is empty (bug of the original).
void fn_800E46A4(u16 *arg0, u32 message, s32 length) {
    const u16 *text = fn_802502F4(message);
    u16 i;
    if (!text) {
        return;
    }
    if (length > 0) {
        for (i = 0; i < length; i++) {
            if (text[i] == 0xFFFF && text[i + 1] == 0xFFFF) {
                break;
            }
            arg0[i] = text[i];
        }
        for (; i < length; i++) {
            arg0[i] = 0xFFFF;
        }
    } else {
        i = 0;
        while (true) {
            if (text[i] == 0xFFFF && text[i + 1] == 0xFFFF) {
                break;
            }
            arg0[i] = text[i];
            i++;
        }
    }
    if (length >= 2) {
        s32 end = length - 2;
        s32 last = length - 1;
        arg0[end] = 0xFFFF;
        arg0[last] = 0xFFFF;
    } else {
        arg0[0] = arg0[1] = 0xFFFF;
    }
}

// TODO Resets the current record.
void fn_800E47C0(u32 arg0) {
    Unk80058EA0 *record = &lbl_8047D604._00[lbl_8047D604._0c];
    fn_800E4874(arg0, record, 0);
    record->_000._02c[0] = record->_000._02c[1] = 0xFFFF;
    record->_000._060[0] = record->_000._060[1] = 0xFFFF;
    record->_000._098[0] = record->_000._098[1] = 0xFFFF;
    record->_000._0cc[0] = record->_000._0cc[1] = 0xFFFF;
    record->_000._100[0] = record->_000._100[1] = 0xFFFF;
    record->_000._168[0] = record->_000._168[1] = 0xFFFF;
    record->_000._01e = 0xFF;
    record->_000._1ee = 0;
    lbl_8047D604._00[lbl_8047D604._0c]._544_0 = 1;
}

// TODO Gives a record the default texts of the trainer arg0, only two of them for 9 to 12. For 1 to 8, arg2 goes
// to _1ee.
void fn_800E4874(u32 arg0, Unk80058EA0 *arg1, u32 arg2) {
    u16 messages7[4][6] = {
        {0x51A9, 0x51AA, 0x51AB, 0x51AC, 0x51AD, 0x51AE},
        {0x51AF, 0x51B0, 0x51B1, 0x51B2, 0x51B3, 0x51B4},
        {0x51B5, 0x51B6, 0x51B7, 0x51B8, 0x51B9, 0x51BA},
        {0x51E8, 0x51E9, 0x51EA, 0x51EB, 0x51EC, 0x51ED},
    };
    u16 messages8[4][6] = {
        {0x51BB, 0x51BC, 0x51BD, 0x51BE, 0x51BF, 0x51C0},
        {0x51C1, 0x51C2, 0x51C3, 0x51C4, 0x51C5, 0x51C6},
        {0x51C7, 0x51C8, 0x51C9, 0x51CA, 0x51CB, 0x51CC},
        {0x51EE, 0x51EF, 0x51F0, 0x51F1, 0x51F2, 0x51F3},
    };
    for (u16 i = 0; i < 6; i++) {
        arg1->_000._1f0[i] = 0;
    }
    arg1->_000._1ef = 0;
    switch (arg0) {
        case 1:
            fn_800E46A4(arg1->_000._004, 0x18D5, 0xC);
            fn_800E46A4(arg1->_000._02c, 0x1ADE, 0x1A);
            fn_800E46A4(arg1->_000._060, 0x1AD9, 0x1C);
            fn_800E46A4(arg1->_000._098, 0x1ADA, 0x1A);
            fn_800E46A4(arg1->_000._0cc, 0x1ADB, 0x1A);
            fn_800E46A4(arg1->_000._100, 0x1ADF, 0x34);
            fn_800E46A4(arg1->_000._168, 0x1AE0, 0x34);
            arg1->_000._1f0[0] = 0x1ADE;
            arg1->_000._1f0[1] = 0x1AD9;
            arg1->_000._1f0[2] = 0x1ADA;
            arg1->_000._1f0[3] = 0x1ADB;
            arg1->_000._1f0[4] = 0x1ADF;
            arg1->_000._1f0[5] = 0x1AE0;
            break;
        case 4:
            fn_800E46A4(arg1->_000._004, 0x18ED, 0xC);
            fn_800E46A4(arg1->_000._02c, 0x1D0C, 0x1A);
            fn_800E46A4(arg1->_000._060, 0x1D07, 0x1C);
            fn_800E46A4(arg1->_000._098, 0x1D08, 0x1A);
            fn_800E46A4(arg1->_000._0cc, 0x1D09, 0x1A);
            fn_800E46A4(arg1->_000._100, 0x1D0D, 0x34);
            fn_800E46A4(arg1->_000._168, 0x1D0E, 0x34);
            arg1->_000._1f0[0] = 0x1D0C;
            arg1->_000._1f0[1] = 0x1D07;
            arg1->_000._1f0[2] = 0x1D08;
            arg1->_000._1f0[3] = 0x1D09;
            arg1->_000._1f0[4] = 0x1D0D;
            arg1->_000._1f0[5] = 0x1D0E;
            break;
        case 2:
            fn_800E46A4(arg1->_000._004, 0x18DD, 0xC);
            fn_800E46A4(arg1->_000._02c, 0x1B98, 0x1A);
            fn_800E46A4(arg1->_000._060, 0x1B93, 0x1C);
            fn_800E46A4(arg1->_000._098, 0x1B94, 0x1A);
            fn_800E46A4(arg1->_000._0cc, 0x1B95, 0x1A);
            fn_800E46A4(arg1->_000._100, 0x1B99, 0x34);
            fn_800E46A4(arg1->_000._168, 0x1B9A, 0x34);
            arg1->_000._1f0[0] = 0x1B98;
            arg1->_000._1f0[1] = 0x1B93;
            arg1->_000._1f0[2] = 0x1B94;
            arg1->_000._1f0[3] = 0x1B95;
            arg1->_000._1f0[4] = 0x1B99;
            arg1->_000._1f0[5] = 0x1B9A;
            break;
        case 5:
            fn_800E46A4(arg1->_000._004, 0x18F5, 0xC);
            fn_800E46A4(arg1->_000._02c, 0x1DC6, 0x1A);
            fn_800E46A4(arg1->_000._060, 0x1DC1, 0x1C);
            fn_800E46A4(arg1->_000._098, 0x1DC2, 0x1A);
            fn_800E46A4(arg1->_000._0cc, 0x1DC3, 0x1A);
            fn_800E46A4(arg1->_000._100, 0x1DC7, 0x34);
            fn_800E46A4(arg1->_000._168, 0x1DC8, 0x34);
            arg1->_000._1f0[0] = 0x1DC6;
            arg1->_000._1f0[1] = 0x1DC1;
            arg1->_000._1f0[2] = 0x1DC2;
            arg1->_000._1f0[3] = 0x1DC3;
            arg1->_000._1f0[4] = 0x1DC7;
            arg1->_000._1f0[5] = 0x1DC8;
            break;
        case 3:
            fn_800E46A4(arg1->_000._004, 0x18E5, 0xC);
            fn_800E46A4(arg1->_000._02c, 0x1C52, 0x1A);
            fn_800E46A4(arg1->_000._060, 0x1C4D, 0x1C);
            fn_800E46A4(arg1->_000._098, 0x1C4E, 0x1A);
            fn_800E46A4(arg1->_000._0cc, 0x1C4F, 0x1A);
            fn_800E46A4(arg1->_000._100, 0x1C53, 0x34);
            fn_800E46A4(arg1->_000._168, 0x1C54, 0x34);
            arg1->_000._1f0[0] = 0x1C52;
            arg1->_000._1f0[1] = 0x1C4D;
            arg1->_000._1f0[2] = 0x1C4E;
            arg1->_000._1f0[3] = 0x1C4F;
            arg1->_000._1f0[4] = 0x1C53;
            arg1->_000._1f0[5] = 0x1C54;
            break;
        case 6:
            fn_800E46A4(arg1->_000._004, 0x18FD, 0xC);
            fn_800E46A4(arg1->_000._02c, 0x1E80, 0x1A);
            fn_800E46A4(arg1->_000._060, 0x1E7B, 0x1C);
            fn_800E46A4(arg1->_000._098, 0x1E7C, 0x1A);
            fn_800E46A4(arg1->_000._0cc, 0x1E7D, 0x1A);
            fn_800E46A4(arg1->_000._100, 0x1E81, 0x34);
            fn_800E46A4(arg1->_000._168, 0x1E82, 0x34);
            arg1->_000._1f0[0] = 0x1E80;
            arg1->_000._1f0[1] = 0x1E7B;
            arg1->_000._1f0[2] = 0x1E7C;
            arg1->_000._1f0[3] = 0x1E7D;
            arg1->_000._1f0[4] = 0x1E81;
            arg1->_000._1f0[5] = 0x1E82;
            break;
        case 7:
            lbl_8047D604._fc_1_0++;
            fn_800E46A4(arg1->_000._02c, messages7[lbl_8047D604._fc_1_0][0], 0x1A);
            fn_800E46A4(arg1->_000._060, messages7[lbl_8047D604._fc_1_0][1], 0x1C);
            fn_800E46A4(arg1->_000._098, messages7[lbl_8047D604._fc_1_0][2], 0x1A);
            fn_800E46A4(arg1->_000._0cc, messages7[lbl_8047D604._fc_1_0][3], 0x1A);
            fn_800E46A4(arg1->_000._100, messages7[lbl_8047D604._fc_1_0][4], 0x34);
            fn_800E46A4(arg1->_000._168, messages7[lbl_8047D604._fc_1_0][5], 0x34);
            arg1->_000._000 = 0;
            arg1->_000._020._0 = (s8)arg0;
            arg1->_000._1f0[0] = messages7[lbl_8047D604._fc_1_0][0];
            arg1->_000._1f0[1] = messages7[lbl_8047D604._fc_1_0][1];
            arg1->_000._1f0[2] = messages7[lbl_8047D604._fc_1_0][2];
            arg1->_000._1f0[3] = messages7[lbl_8047D604._fc_1_0][3];
            arg1->_000._1f0[4] = messages7[lbl_8047D604._fc_1_0][4];
            arg1->_000._1f0[5] = messages7[lbl_8047D604._fc_1_0][5];
            break;
        case 8:
            lbl_8047D604._fc_1_0++;
            fn_800E46A4(arg1->_000._02c, messages8[lbl_8047D604._fc_1_0][0], 0x1A);
            fn_800E46A4(arg1->_000._060, messages8[lbl_8047D604._fc_1_0][1], 0x1C);
            fn_800E46A4(arg1->_000._098, messages8[lbl_8047D604._fc_1_0][2], 0x1A);
            fn_800E46A4(arg1->_000._0cc, messages8[lbl_8047D604._fc_1_0][3], 0x1A);
            fn_800E46A4(arg1->_000._100, messages8[lbl_8047D604._fc_1_0][4], 0x34);
            fn_800E46A4(arg1->_000._168, messages8[lbl_8047D604._fc_1_0][5], 0x34);
            arg1->_000._000 = 0;
            arg1->_000._020._0 = (s8)arg0;
            arg1->_000._1f0[0] = messages8[lbl_8047D604._fc_1_0][0];
            arg1->_000._1f0[1] = messages8[lbl_8047D604._fc_1_0][1];
            arg1->_000._1f0[2] = messages8[lbl_8047D604._fc_1_0][2];
            arg1->_000._1f0[3] = messages8[lbl_8047D604._fc_1_0][3];
            arg1->_000._1f0[4] = messages8[lbl_8047D604._fc_1_0][4];
            arg1->_000._1f0[5] = messages8[lbl_8047D604._fc_1_0][5];
            break;
        case 9:
            fn_800E46A4(arg1->_000._098, 0x5246, 0x1A);
            fn_800E46A4(arg1->_000._0cc, 0x5247, 0x1A);
            arg1->_000._000 = 0;
            arg1->_000._020._0 = (s8)arg0;
            arg1->_000._1f0[2] = 0x5246;
            arg1->_000._1f0[3] = 0x5247;
            return;
        case 10:
            fn_800E46A4(arg1->_000._098, 0x5248, 0x1A);
            fn_800E46A4(arg1->_000._0cc, 0x5249, 0x1A);
            arg1->_000._000 = 0;
            arg1->_000._020._0 = (s8)arg0;
            arg1->_000._1f0[2] = 0x5248;
            arg1->_000._1f0[3] = 0x5249;
            return;
        case 11:
            fn_800E46A4(arg1->_000._098, 0x524A, 0x1A);
            fn_800E46A4(arg1->_000._0cc, 0x524B, 0x1A);
            arg1->_000._000 = 0;
            arg1->_000._020._0 = (s8)arg0;
            arg1->_000._1f0[2] = 0x524A;
            arg1->_000._1f0[3] = 0x524B;
            return;
        case 12:
            fn_800E46A4(arg1->_000._098, 0x524C, 0x1A);
            fn_800E46A4(arg1->_000._0cc, 0x524D, 0x1A);
            arg1->_000._000 = 0;
            arg1->_000._020._0 = (s8)arg0;
            arg1->_000._1f0[2] = 0x524C;
            arg1->_000._1f0[3] = 0x524D;
            return;
        default: return;
    }
    fn_800E5E48(arg0, &arg1->_000._020);
    arg1->_000._000 = 0;
    s32 row = lbl_8063CE34._28.fn_80395E38(arg0) * 0x3C + 0xD;
    arg1->_000._01c = lbl_8063CE34._38.fn_803963A4(row);
    arg1->_000._1ee = arg2;
}

// TODO Sets or clears a bit of _01e of the current record.
void fn_800E512C(u32 index, BOOL arg1) {
    if (index > 7) {
        return;
    }
    if (arg1) {
        lbl_8047D604._00[lbl_8047D604._0c]._000._01e |= 1 << index;
    } else {
        lbl_8047D604._00[lbl_8047D604._0c]._000._01e &= ~(1 << index);
    }
}

// TODO Reads a bit of _01e of a record, or of the current one for NULL.
u8 fn_800E519C(u32 index, const Unk80058EA0 *arg1) {
    if (index > 7) {
        return 0;
    }
    if (!arg1) {
        return lbl_8047D604._00[lbl_8047D604._0c]._000._01e & (1 << index) ? 1 : 0;
    }
    return arg1->_000._01e & (1 << index) ? 1 : 0;
}

// TODO Makes a record the current one.
void fn_800E520C(u32 index) {
    if (index < RECORD_COUNT) {
        lbl_8047D604._0c = index;
    }
}

// TODO Reads a value of a record, or of the current one for a negative index: 0 to 5 and 14. 6 to 10, 12 and 13 count
// records of a group, and 11 is the index of the current record.
u8 fn_800E5224(u32 arg0, s32 index) {
    Unk80058EA0 *record;
    if (index < 0) {
        record = &lbl_8047D604._00[lbl_8047D604._0c];
    } else if (index >= RECORD_COUNT) {
        return 0;
    } else {
        record = &lbl_8047D604._00[index];
    }
    u8 i;
    u8 first;
    u8 last;
    u8 count;
    first = last = 0;
    switch (arg0) {
        case 0:  return record->_544_7_1;
        case 14: {
            u8 value = record->_544_7_1;
            if (value <= 0x1F) {
                return value;
            }
            return value - 6;
        }
        case 1:  return record->_544_0;
        case 2:  return record->_545_7_6;
        case 3:  return record->_545_5;
        case 4:  return record->_545_4;
        case 5:  return record->_545_3;
        case 10: first += RECORD_GROUP_4 - RECORD_GROUP_3; last += RECORD_COUNT - RECORD_GROUP_4;
        case 9:  first += RECORD_GROUP_3 - RECORD_GROUP_2; last += RECORD_GROUP_4 - RECORD_GROUP_3;
        case 8:  first += RECORD_GROUP_2 - RECORD_GROUP_1; last += RECORD_GROUP_3 - RECORD_GROUP_2;
        case 6:  first += RECORD_GROUP_1; last += RECORD_GROUP_2 - RECORD_GROUP_1;
        case 7:
            last += RECORD_GROUP_1;
            count = 0;
            for (i = first; i < last; i++) {
                if (lbl_8047D604._00[i]._545_4) {
                    count++;
                }
            }
            return count;
        case 12:
            count = 0;
            for (u8 i = RECORD_GROUP_1; i < RECORD_GROUP_2; i++) {
                if (!lbl_8047D604._00[i]._545_4 && lbl_8047D604._00[i]._545_3) {
                    count++;
                }
            }
            return count;
        case 11: return lbl_8047D604._0c;
        case 13:
            count = 0;
            for (u8 i = RECORD_GROUP_1; i < RECORD_GROUP_2; i++) {
                if (lbl_8047D604._00[i]._545_4) {
                    count++;
                }
            }
            return count;
    }
    return 0;
}

// TODO Whether a used record from 0x2B to 0x66 has arg0 in _6dc.
BOOL fn_800E5410(u32 arg0) {
    for (u8 i = RECORD_GROUP_2; i < RECORD_MODE_5; i++) {
        if (lbl_8047D604._00[i]._545_4 && arg0 == lbl_8047D604._00[i]._6dc) {
            return TRUE;
        }
    }
    return FALSE;
}

// TODO Sets the values 0 to 5 of fn_800E5224.
void fn_800E5460(s32 arg0, u32 value, s32 index) {
    Unk80058EA0 *record;
    if (index < 0) {
        record = &lbl_8047D604._00[lbl_8047D604._0c];
    } else if (index >= RECORD_COUNT) {
        return;
    } else {
        record = &lbl_8047D604._00[index];
    }
    switch (arg0) {
        case 0: record->_544_7_1 = value; break;
        case 1: record->_544_0 = value; break;
        case 2: record->_545_7_6 = value; break;
        case 3: record->_545_5 = value; break;
        case 4:
            record->_545_4 = value;
            if (value == 1) {
                fn_8017EC50(record->_604);
            }
            break;
        case 5: record->_545_3 = value; break;
    }
}

// TODO Finds again, in the party and the boxes, the Pokemon of the used records below 0x25.
void fn_800E553C() {
    fn_800F796C(2, 0);
    for (u8 i = 0; i < RECORD_GROUP_1; i++) {
        if (lbl_8047D604._00[i]._545_4) {
            fn_800F6A4C(i, &lbl_8047D604._00[i]);
        }
    }
}

// TODO Gives the value of the table _28 for the trainer of the current record.
s32 fn_800E55A8() {
    return lbl_8063CE34._28.fn_80395E38(lbl_8047D604._00[lbl_8047D604._0c]._000._020._0);
}

// TODO The same plus 6 times _1ee.
s32 fn_800E55D4() {
    Unk80058EA0 *record = &lbl_8047D604._00[lbl_8047D604._0c];
    u8 variant = record->_000._1ee;
    return variant * 6 + lbl_8063CE34._28.fn_80395E38(record->_000._020._0);
}

// TODO Does not match yet: symbols.txt ends it before its last instruction, fn_800E5670.
const u16 *fn_800E5630(u32 arg0, u32 arg1, u32 index) {
    u32 record;
    if (index == 0xFF) {
        record = lbl_8047D604._0c;
    } else if (index < RECORD_COUNT) {
        record = index;
    } else {
        return NULL;
    }
    return fn_800E5674(arg0, arg1, &lbl_8047D604._00[record]);
}

// TODO Not a function: the last instruction of fn_800E5630.
void fn_800E5670() {}

// TODO Gives a text of a record. With arg1, the texts 1 to 6 come from the table _38.
const u16 *fn_800E5674(u32 arg0, u32 arg1, Unk80058EA0 *arg2) {
    u16 i;
    u16 row;
    if (!arg2) {
        return NULL;
    }
    if (arg1) {
        for (i = 0; i < 0x168; i++) {
            if (arg2->_000._01c == lbl_8063CE34._38.fn_803963A4(i)) {
                row = i % 0x3C;
                break;
            }
        }
        if (i == 0x168) {
            row = 0xD;
        }
        row += lbl_8063CE34._28.fn_80395E38(arg2->_000._020._0) * 0x3C;
    }
    switch (arg0) {
        case 0: return arg2->_000._004;
        case 1:
            if (arg1) {
                return fn_802502F4(lbl_8063CE34._38.fn_803963D8(row, 0));
            }
            if (arg2->_000._1ef) {
                return fn_802502F4(arg2->_000._1f0[0]);
            }
            return arg2->_000._02c;
        case 2:
            if (arg1) {
                return fn_802502F4(lbl_8063CE34._38.fn_803963D8(row, 1));
            }
            if (arg2->_000._1ef) {
                return fn_802502F4(arg2->_000._1f0[1]);
            }
            return arg2->_000._060;
        case 3:
            if (arg1) {
                return fn_802502F4(lbl_8063CE34._38.fn_803963D8(row, 2));
            }
            if (arg2->_000._1ef) {
                return fn_802502F4(arg2->_000._1f0[2]);
            }
            return arg2->_000._098;
        case 4:
            if (arg1) {
                return fn_802502F4(lbl_8063CE34._38.fn_803963D8(row, 3));
            }
            if (arg2->_000._1ef) {
                return fn_802502F4(arg2->_000._1f0[3]);
            }
            return arg2->_000._0cc;
        case 5:
            if (arg1) {
                return fn_802502F4(lbl_8063CE34._38.fn_803963D8(row, 4));
            }
            if (arg2->_000._1ef) {
                return fn_802502F4(arg2->_000._1f0[4]);
            }
            return arg2->_000._100;
        case 6:
            if (arg1) {
                return fn_802502F4(lbl_8063CE34._38.fn_803963D8(row, 5));
            }
            if (arg2->_000._1ef) {
                return fn_802502F4(arg2->_000._1f0[5]);
            }
            return arg2->_000._168;
        case 8:  return fn_802502F4(arg2->_000._01c);
        case 9:  return arg2->_548._00;
        case 10: return arg2->_548._20;
        case 11: return &arg2->_548._20[4];
        case 12: return fn_802502F4(lbl_8063CE34._34.fn_80390C48(arg2->_548._30));
        case 13: {
            u16 message = lbl_8063CE34._34.fn_80390E84(arg2->_548._30, arg2->_548._32);
            if (message == 0x1649) {
                static u16 empty[4] = {0xFFFF, 0xFFFF};
                return empty;
            }
            return fn_802502F4(message);
        }
        case 14: return arg2->_548._34;
    }
    return NULL;
}

// TODO fn_800E5674 for the current record.
u16 *fn_800E59B8(u32 arg0, u32 arg1) {
    return const_cast<u16 *>(fn_800E5674(arg0, arg1, &lbl_8047D604._00[lbl_8047D604._0c]));
}

// TODO Sets the trainer and _1ee of the current record.
void fn_800E59D4(s32 arg0, u8 arg1) {
    Unk80058EA0 *record = &lbl_8047D604._00[lbl_8047D604._0c];
    record->_000._020._0 = (u8)arg0;
    record->_000._1ee = arg1;
}

// TODO Sets _1ee of the current record.
void fn_800E59FC(u8 arg0) {
    lbl_8047D604._00[lbl_8047D604._0c]._000._1ee = arg0;
}

// TODO Gives the trainer and _1ee of the current record.
void fn_800E5A1C(s32 *arg0, u8 *arg1) {
    Unk80058EA0 *record = &lbl_8047D604._00[lbl_8047D604._0c];
    *arg0 = record->_000._020._0;
    *arg1 = record->_000._1ee;
}

// TODO Sets a part of the trainer of the current record, or the trainer for a negative arg0.
void fn_800E5A48(s32 arg0, s32 arg1) {
    Unk80058EA0 *record = &lbl_8047D604._00[lbl_8047D604._0c];
    if (arg0 < 0) {
        record->_000._020._0 = (u8)arg1;
    } else {
        record->_000._020._2[arg0] = arg1;
    }
}

// TODO Reads a part of the trainer of the current record, or the trainer for a negative arg0.
u8 fn_800E5A80(s32 arg0) {
    if (arg0 < 0) {
        return lbl_8047D604._00[lbl_8047D604._0c]._000._020._0;
    }
    return lbl_8047D604._00[lbl_8047D604._0c]._000._020._2[arg0];
}

// TODO Gives a record, or the current one for a negative index.
Unk80058EA0 *fn_800E5AD0(s32 index) {
    if (index < 0) {
        return &lbl_8047D604._00[lbl_8047D604._0c];
    }
    if (index < RECORD_COUNT) {
        return &lbl_8047D604._00[index];
    }
    return NULL;
}

// TODO Reads a bit of the row; the bits of a column follow those of the columns before it.
bool fn_800E5B18(s32 row, s32 column, s32 index) {
    // The original accepts one row and one column too many.
    if (row < 0 || row > 6 || column < 0 || column > 10) {
        return false;
    }
    s32 bit = 0;
    for (s32 i = 0; i < column; i++) {
        bit += lbl_8063CE34._30.fn_80395B0C(i + row * 10);
    }
    bit += index;
    return (lbl_8047D604._04[row][bit >> 3] >> (bit & 7)) & 1;
}

// TODO Sets or clears a bit of _04.
void fn_800E5BDC(s32 row, s32 column, s32 index, BOOL arg3) {
    // The original accepts one row and one column too many.
    if (row < 0 || row > 6 || column < 0 || column > 10) {
        return;
    }
    s32 bit = 0;
    for (s32 i = 0; i < column; i++) {
        bit += lbl_8063CE34._30.fn_80395B0C(i + row * 10);
    }
    bit += index;
    if (arg3) {
        lbl_8047D604._04[row][bit >> 3] |= 1 << (bit & 7);
    } else {
        lbl_8047D604._04[row][bit >> 3] &= ~(1 << (bit & 7));
    }
}

// TODO Sets or clears a bit of _08.
void fn_800E5CE4(s32 row, s32 column, s32 index, BOOL arg3) {
    // The original accepts one row and one column too many.
    if (row < 0 || row > 6 || column < 0 || column > 10) {
        return;
    }
    s32 bit = 0;
    for (s32 i = 0; i < column; i++) {
        bit += lbl_8063CE34._30.fn_80395B0C(i + row * 10);
    }
    bit += index;
    if (arg3) {
        lbl_8047D604._08[row][bit >> 3] |= 1 << (bit & 7);
    } else {
        lbl_8047D604._08[row][bit >> 3] &= ~(1 << (bit & 7));
    }
}

// TODO Gives a Pokemon of a record, or of the current one for 0xFF.
Unk80058EA0_1FC *fn_800E5DEC(u8 slot, u8 index) {
    // The original accepts one Pokemon and one record too many.
    if (slot > MAX_PARTY_SIZE) {
        return NULL;
    }
    u32 record = index;
    if (index == 0xFF) {
        record = lbl_8047D604._0c;
    } else if (index > RECORD_COUNT) {
        return NULL;
    }
    return &lbl_8047D604._00[(u8)record]._1fc[slot];
}

// TODO For each column, the first row of the table that fn_80395348 does not exclude.
void fn_800E5E48(s32 arg0, Unk80058EA0_020 *arg1) {
    s32 j;
    s32 i;
    s32 first;
    s32 last;
    arg1->_0 = arg0;
    s32 row = lbl_8063CE34._28.fn_80395E38(arg0) * 10;
    for (i = 0; i < 10; i++) {
        first = lbl_8063CE34._30.fn_80395AA4(row + i);
        last = lbl_8063CE34._30.fn_80395AD8(row + i);
        for (j = first; j <= last; j++) {
            if (!lbl_8063CE34._2c.fn_80395348(j)) {
                arg1->_2[i] = j - first;
                break;
            }
        }
    }
}

// TODO Copies _4984[0] to a record of the last group: its place is in the low 4 bits, and the number of its three
// records, from 1, in the high ones.
BOOL fn_800E5F00(u8 arg0) {
    Unk8011C974 *settings = fn_8011C974();
    u8 low = arg0 & 0xF;
    u8 high = arg0 >> 4;
    if (low > 2 || high == 0 || high > 10) {
        return FALSE;
    }
    u8 index = low + (u8)(high - 1) * 3 + RECORD_GROUP_4;
    if (!settings) {
        return FALSE;
    }
    lbl_8047D604._00[index] = settings->_4984[0];
    return TRUE;
}

// TODO Sets _545_3 of the record whose _544_7_1 is arg0 if it is not used. For 0x20 to 0x25, fn_800570E8 also gets
// the date and the level of its Pokemon.
void fn_800E5F98(u32 arg0) {
    if (arg0 >= RECORD_GROUP_2) {
        return;
    }
    for (u8 i = 0; i < RECORD_GROUP_2; i++) {
        if (arg0 == lbl_8047D604._00[i]._544_7_1) {
            if (lbl_8047D604._00[i]._545_4) {
                return;
            }
            lbl_8047D604._00[i]._545_3 = 1;
            if (arg0 >= 0x20 && arg0 < 0x26) {
                Unk800570E8 data;
                OSCalendarTime time;
                OSTicksToCalendarTime(OSGetTime(), &time);
                for (u8 j = 0; j < MAX_PARTY_SIZE; j++) {
                    BoxPokemon *boxMon = (BoxPokemon *)fn_800E5DEC(j, i);
                    if (fn_80056BD4(boxMon)) {
                        data._0 = time.year - 2000;
                        data._2 = time.mon + 1;
                        data._4 = time.mday;
                        data._6 = BoxPokemon_GetValue(boxMon, MON_DATA_LEVEL, NULL);
                        data._8 = fn_80162A90(0x3B);
                        fn_802503D8(0x5316, data._c);
                        fn_800570E8(boxMon, &data);
                    }
                }
            }
            return;
        }
    }
}

// TODO Adds a record to the group 2 (arg1 is 2) or 3. Returns 1 when it is added, 2 when it replaces the one with the
// same _6dc and _6e0, and 0 when the group is full.
u8 fn_800E60BC(Unk80058EA0 *arg0, u32 arg1) {
    u8 index;
    if (arg1 == 2) {
        u8 count = fn_800E5224(8, -1);
        for (u8 i = RECORD_GROUP_2; i < count + RECORD_GROUP_2; i++) {
            if (arg0->_6dc == lbl_8047D604._00[i]._6dc && arg0->_6e0 == lbl_8047D604._00[i]._6e0) {
                lbl_8047D604._00[i] = *arg0;
                fn_800E5460(2, 2, i);
                return 2;
            }
        }
        if (count == RECORD_MODE_5 - RECORD_GROUP_2) {
            return 0;
        }
        index = count + RECORD_GROUP_2;
        lbl_8047D604._00[index] = *arg0;
        fn_800E5460(2, 2, index);
        fn_800E5460(4, 1, index);
    } else {
        u8 count = fn_800E5224(9, -1);
        if (count == RECORD_GROUP_4 - RECORD_GROUP_3) {
            return 0;
        }
        index = count + RECORD_GROUP_3;
        lbl_8047D604._00[index] = *arg0;
        fn_800E5460(2, 3, index);
        fn_800E5460(4, 1, index);
    }
    return 1;
}

// TODO Prepares the choice of a record, then passes 0x8FC to the floor manager: sets the mode _fc_7_6, the options,
// and the place _fc_5_4 of _38 that receives the choice. The mode 5 first copies _4984[0] to the record 0x67.
void fn_800E6228(int arg0, int arg1, int arg2, int arg3) {
    Unk8011C974 *settings = fn_8011C974();
    lbl_8047D604._fc_3 = 0;
    lbl_8047D604._fc_2 = 0;
    lbl_8047D604._fd_7 = arg3 == 1;
    switch (arg0) {
        case 2:
            if (settings->_0014 <= 1) {
                fn_80162940(0x18, 2, TRUE);
            }
            // fall through
        case 0:
        case 1:
        case 3: lbl_8047D604._fc_7_6 = arg0; break;
        case 4:
            lbl_8047D604._fc_7_6 = 2;
            lbl_8047D604._fc_3 = 1;
            break;
        case 5: {
            s32 index = RECORD_MODE_5;
            lbl_8047D604._fc_7_6 = 2;
            lbl_8047D604._fc_2 = 1;
            fn_80162940(0x18, 3, TRUE);
            lbl_8047D604._00[index] = settings->_4984[0];
            lbl_8047D604._00[index]._545_7_6 = 2;
            fn_800E5460(4, 1, index);
            fn_800E5460(5, 1, index);
            break;
        }
        default: return;
    }
    switch (arg2) {
        case 0:
        case 1:
        case 2:
        case 3:  lbl_8047D604._fc_5_4 = arg2; break;
        default: return;
    }
    fn_800562BC();
    if (arg3) {
        fn_80056458(FALSE);
    }
    lbl_8063F640->fn_802267A8(0x8FC);
}

// TODO Reads _fc_7_6.
u8 fn_800E63D0() {
    return lbl_8047D604._fc_7_6;
}

// TODO Reads _fc_3, _fc_2 or _fd_7.
u8 fn_800E63E4(s32 arg0) {
    switch (arg0) {
        case 0: return lbl_8047D604._fc_3;
        case 1: return lbl_8047D604._fc_2;
        case 2: return lbl_8047D604._fd_7;
    }
    return 0xFF;
}

// TODO Reads _fc_5_4.
u8 fn_800E644C() {
    return lbl_8047D604._fc_5_4;
}

// TODO Sets _fc_5_4.
void fn_800E6460(u8 arg0) {
    lbl_8047D604._fc_5_4 = arg0;
}

// TODO Sets the four entries of _38 to 0xFF.
void fn_800E6478() {
    lbl_8047D604._38[0] = 0xFF;
    lbl_8047D604._38[1] = 0xFF;
    lbl_8047D604._38[2] = 0xFF;
    lbl_8047D604._38[3] = 0xFF;
}

// TODO Sets the entry _fc_5_4 of _38.
void fn_800E6498(u8 arg0) {
    if (lbl_8047D604._fc_5_4 <= 3) {
        lbl_8047D604._38[lbl_8047D604._fc_5_4] = arg0;
    }
}

// TODO Reads an entry of _38.
u8 fn_800E64BC(u32 index) {
    if (index <= 3) {
        return lbl_8047D604._38[index];
    }
    return 0xFF;
}

// TODO Loads the layout, the scene and the two textures of the object.
void fn_800E64E0() {
    u32 size;
    GSsceneData *data;
    GStexture *texture;
    GStexture *firstSource;
    GStexture *secondSource;
    BOOL enable = FALSE;
    for (s32 i = 0; i < 4; i++) {
        if (lbl_8047D604._3c[i] != -1) {
            fn_80253CCC(lbl_8047D604._3c[i]);
        }
        if (lbl_8047D604._44[i]) {
            fn_80055E30(lbl_8047D604._44[i]);
        }
        lbl_8047D604._44[i] = NULL;
        lbl_8047D604._3c[i] = -1;
    }
    if (lbl_8047D604._10) {
        fn_80055E30(lbl_8047D604._10);
        lbl_8047D604._10 = NULL;
    }
    if (lbl_8047D604._14) {
        fn_80055E30(lbl_8047D604._14);
        lbl_8047D604._14 = NULL;
    }
    if (lbl_8047D604._f8) {
        delete lbl_8047D604._f8;
        lbl_8047D604._f8 = NULL;
    }
    if (lbl_8047D604._44[4]) {
        fn_801E37F0((GSsceneData *)lbl_8047D604._44[4]);
        fn_80055E30(lbl_8047D604._44[4]);
        lbl_8047D604._44[4] = NULL;
    }
    for (s32 i = 0; i < 4; i++) {
        lbl_8047D604._58[i]._00[0] = lbl_8047D604._58[i]._00[3] = -1000.f;
        lbl_8047D604._58[i]._00[1] = lbl_8047D604._58[i]._00[2] = -900.f;
    }
    GSfsys::loadFsysEntry(0x3EC, 0xBE11A00);
    for (u8 i = 0; i < 4; i++) {
        lbl_8047D604._44[i] = fn_80055D98(0x3EC, 0xBE11A00);
        lbl_8047D604._3c[i] =
            fn_80253C38(lbl_8047D604._44[i], fn_800E720C, fn_800E7398, fn_800E7604, 0xFFFFFFFF, 0, TRUE, 0);
    }
    GSfsys::loadFsysEntry(0x3EC, 0x12290000);
    lbl_8047D604._44[4] = fn_80055D98(0x3EC, 0x12290000);
    GScache::freeFileCacheEntry(0x3EC, 0xBE11A00);
    GScache::freeFileCacheEntry(0x3EC, 0x12290000);
    if (!lbl_8047D604._f8) {
        data = (GSsceneData *)lbl_8047D604._44[4];
        fn_801E34DC(data, (u32)data);
        lbl_8047D604._f8 = new GSscene(data);
    }
    GSfsys::loadFsysEntry(0x3F4, 0xBE00C00);
    firstSource = (GStexture *)GScache::getCachedFile(0x3F4, 0xBE00C00);
    fn_800E695C(firstSource, enable);
    if ((u32)firstSource->mMipmaps[0] & 0x80000000) {
        firstSource->mMipmaps[0] = (void *)((u32)firstSource->mMipmaps[0] - (u32)firstSource);
    }
    if (firstSource->mTextureFormat <= GS_TF_C8 && ((u32)firstSource->mTlutData & 0x80000000)) {
        firstSource->mTlutData = (void *)((u32)firstSource->mTlutData - (u32)firstSource);
    }
    size = OSRoundUp32B(GScache::getCachedFileSize(0x3F4, 0xBE00C00));
    lbl_8047D604._10 = GSmem::allocFromHeap(gUnkHeap2, size);
    memcpy(lbl_8047D604._10, firstSource, size);
    GScache::freeFileCacheEntry(0x3F4, 0xBE00C00);
    texture = fn_8023D6CC(lbl_8047D604._10);
    if (GSrender::sInstance->get_7a() && texture) {
        fn_8023E3C8(texture,
                    texture->mMinFilter < GX_NEAR_MIP_NEAR ? GX_NEAR_MIP_NEAR : texture->mMinFilter,
                    texture->mMagFilter < GX_NEAR_MIP_NEAR ? GX_NEAR_MIP_NEAR : texture->mMagFilter,
                    texture->mFilterFlags);
    }
    DCFlushRange(texture, size);
    fn_800E6984(GSrender::sInstance, enable);
    GSfsys::loadFsysEntry(0x3F4, 0x27940C00);
    secondSource = (GStexture *)GScache::getCachedFile(0x3F4, 0x27940C00);
    fn_800E695C(secondSource, enable);
    if ((u32)secondSource->mMipmaps[0] & 0x80000000) {
        secondSource->mMipmaps[0] = (void *)((u32)secondSource->mMipmaps[0] - (u32)secondSource);
    }
    if (secondSource->mTextureFormat <= GS_TF_C8 && ((u32)secondSource->mTlutData & 0x80000000)) {
        secondSource->mTlutData = (void *)((u32)secondSource->mTlutData - (u32)secondSource);
    }
    size = OSRoundUp32B(GScache::getCachedFileSize(0x3F4, 0x27940C00));
    lbl_8047D604._14 = GSmem::allocFromHeap(gUnkHeap2, size);
    memcpy(lbl_8047D604._14, secondSource, size);
    GScache::freeFileCacheEntry(0x3F4, 0x27940C00);
    texture = fn_8023D6CC(lbl_8047D604._14);
    if (GSrender::sInstance->get_7a() && texture) {
        fn_8023E3C8(texture,
                    texture->mMinFilter < GX_NEAR_MIP_NEAR ? GX_NEAR_MIP_NEAR : texture->mMinFilter,
                    texture->mMagFilter < GX_NEAR_MIP_NEAR ? GX_NEAR_MIP_NEAR : texture->mMagFilter,
                    texture->mFilterFlags);
    }
    DCFlushRange(texture, size);
    fn_800E6984(GSrender::sInstance, enable);
}

// TODO Sets or clears the bit 0 of the flags of a texture.
void fn_800E695C(GStexture *texture, BOOL arg1) {
    if (arg1) {
        texture->mFlags |= 1;
    } else {
        texture->mFlags &= ~1;
    }
}

// TODO Sets the flag 2 of the renderer, and the flag 4 if arg1 is set.
void fn_800E6984(GSrender *render, BOOL arg1) {
    render->setFlag(2);
    if (arg1) {
        render->setFlag(4);
    }
}

static inline void freeTexture(u8 slot) {
    if (lbl_8047D604._18[slot]) {
        lbl_8047D604._18[slot]->fn_8023E2D0();
        lbl_8047D604._18[slot] = NULL;
    }
}

static inline GSobject *getPart(Unk8003E910 *parts, u16 slot, u16 part) {
    if (slot < 10 && part < 5) {
        return parts->_018[slot]._0C[part]._14;
    }
    return NULL;
}

// Whether the trainer of a row is a single model, without parts.
static inline BOOL isWhole(s32 row) {
    switch (row) {
        case 9:
        case 10:
        case 11:
        case 12: return TRUE;
        default: return FALSE;
    }
}

// TODO Prepares the picture of a record: loads its background into _28 and, if arg2 is set, renders its trainer into
// the texture _18, all black if arg3 is set. fn_800E7604 draws them. arg1 darkens the layout. id is a slot, or a slot
// plus 0x10 times the number, from 1, of three records of the last group, whose record it copies first.
void fn_800E69A4(u32 id, BOOL arg1, BOOL arg2, BOOL arg3) {
    u32 files[43] = {0x0BDF0C00, 0x119F0C00, 0x11A00C00, 0x11A10C00, 0x11A20C00, 0x11A30C00, 0x11A40C00, 0x11A50C00,
                     0x11A60C00, 0x11A70C00, 0x11A80C00, 0x11A90C00, 0x11AA0C00, 0x11AB0C00, 0x11AC0C00, 0x11AD0C00,
                     0x11AE0C00, 0x11AF0C00, 0x11B00C00, 0x11B10C00, 0x11B20C00, 0x11B30C00, 0x11B40C00, 0x11B50C00,
                     0x11B60C00, 0x11B70C00, 0x11B80C00, 0x11B90C00, 0x1C360C00, 0x1C370C00, 0x1C380C00, 0x1C390C00,
                     0x1C3F0C00, 0x1C400C00, 0x1C410C00, 0x1C420C00, 0x1C430C00, 0x1C440C00, 0x1C3A0C00, 0x1C3B0C00,
                     0x1C3C0C00, 0x1C3D0C00, 0x1C3E0C00};
    Unk8011C974 *settings = fn_8011C974();
    // Nothing reads these two; the camera is constructed on the first call.
    GScolor<u8> color;
    // TODO Replace the calls of fn_800D64F8 with the constructor of GScolor once 800C5968 emits its copy.
    fn_800D64F8(&color.r, 0xFF, 0, 0xFF, 0xFF);
    static GScamera camera;
    u8 slot = id & 0xF;
    BOOL enable = FALSE;
    Unk80036F88 *model;
    Unk80058EA0 *record;
    if (id >= 0x10 && id < 0xA3) {
        if (slot == 0) {
            settings->_1ffc[0] = *fn_800E5AD0(((id >> 4 & 0xF) - 1) * 3 + RECORD_GROUP_4);
        } else if (slot == 1) {
            settings->_2dd4[0] = *fn_800E5AD0(((id >> 4 & 0xF) - 1) * 3 + RECORD_GROUP_4 + 1);
        } else if (slot == 2) {
            settings->_1ffc[1] = *fn_800E5AD0(((id >> 4 & 0xF) - 1) * 3 + RECORD_GROUP_4 + 2);
        }
    } else if (id >= 0xA3) {
        return;
    }
    if (slot == 0) {
        record = &settings->_1ffc[0];
    } else if (slot == 1) {
        record = &settings->_2dd4[0];
    } else if (slot == 2) {
        record = &settings->_1ffc[1];
    } else if (slot == 3) {
        record = &settings->_2dd4[1];
    }
    if (lbl_8047D604._28[slot]) {
        fn_80055E30(lbl_8047D604._28[slot]);
        lbl_8047D604._28[slot] = NULL;
    }
    GSfsys::loadFsysEntry(0x3F4, files[record->_544_7_1]);
    GStexture *source = (GStexture *)GScache::getCachedFile(0x3F4, files[record->_544_7_1]);
    fn_800E695C(source, enable);
    if ((u32)source->mMipmaps[0] & 0x80000000) {
        source->mMipmaps[0] = (void *)((u32)source->mMipmaps[0] - (u32)source);
    }
    if (source->mTextureFormat <= GS_TF_C8 && ((u32)source->mTlutData & 0x80000000)) {
        source->mTlutData = (void *)((u32)source->mTlutData - (u32)source);
    }
    u32 size = OSRoundUp32B(GScache::getCachedFileSize(0x3F4, files[record->_544_7_1]));
    lbl_8047D604._28[slot] = GSmem::allocFromHeap(gUnkHeap2, size);
    memcpy(lbl_8047D604._28[slot], source, size);
    GScache::freeFileCacheEntry(0x3F4, files[record->_544_7_1]);
    GStexture *texture = fn_8023D6CC(lbl_8047D604._28[slot]);
    if (GSrender::sInstance->get_7a() && texture) {
        fn_8023E3C8(texture,
                    texture->mMinFilter < GX_NEAR_MIP_NEAR ? GX_NEAR_MIP_NEAR : texture->mMinFilter,
                    texture->mMagFilter < GX_NEAR_MIP_NEAR ? GX_NEAR_MIP_NEAR : texture->mMagFilter,
                    texture->mFilterFlags);
    }
    DCFlushRange(texture, size);
    fn_800E6984(GSrender::sInstance, enable);
    if (arg2) {
        GStexture *work = fn_8023D974(0x130, 0xE4, 0x90, 0, 0, 0);
        freeTexture(slot);
        lbl_8047D604._18[slot] = fn_8023D974(0x98, 0xE4, 0x90, 0, 0, 0);
        GStexture *target = lbl_8047D604._18[slot];
        model = fn_8003E1BC(fn_8003E15C());
        if (!model) {
            work->fn_8023E2D0();
            return;
        }
        BOOL whole = isWhole(record->_000._020._0);
        if (!fn_8003D304(model, &record->_000._020, whole, record->_000._1ee)) {
            if (model) {
                fn_8003E238(fn_8003E15C(), model);
            }
            work->fn_8023E2D0();
            return;
        }
        fn_8003D48C(model, TRUE);
        fn_8003B8D4(model, fn_8000739C());
        fn_80203950(model->_C04);
        GSvec position(0.f, 0.f, 0.f);
        fn_8003881C(model, &position);
        // The animation to start, from the trainer and _544_0.
        switch (record->_000._020._0) {
            case 1:  fn_80039090(model, record->_544_0 ? 6 : 8, 0.f); break;
            case 2:  fn_80039090(model, record->_544_0 ? 6 : 8, 0.f); break;
            case 3:  fn_80039090(model, record->_544_0 ? 6 : 8, 0.f); break;
            case 4:  fn_80039090(model, record->_544_0 ? 6 : 8, 0.f); break;
            case 5:  fn_80039090(model, record->_544_0 ? 6 : 8, 0.f); break;
            case 6:  fn_80039090(model, record->_544_0 ? 6 : 8, 0.f); break;
            case 9:  fn_80039090(model, 13, 0.f); break;
            case 10: fn_80039090(model, 12, 0.f); break;
            case 11: fn_80039090(model, 12, 0.f); break;
            case 12: fn_80039090(model, 12, 0.f); break;
        }
        model->_00 &= ~0x20000;
        if (!whole) {
            Unk8003E910 *parts = &model->_51C._008;
            for (s32 i = 0; i < 50; i++) {
                GSobject *object = getPart(parts, i / 5, i % 5);
                if (object) {
                    fn_80203950(object);
                }
            }
        }
        if (arg3) {
            GScolor<u8> black;
            black.r = 0;
            black.g = 0;
            black.b = 0;
            black.a = 0xFF;
            fn_8003C4BC(model, black);
        }
        fn_800C51EC(model, work, target, lbl_8047D604._f8, !record->_544_0);
        if (model) {
            fn_8003E238(fn_8003E15C(), model);
        }
        work->fn_8023E2D0();
        GSthreadManager::sInstance->sleepCurrentThread();
    }
    fn_80253DF0(lbl_8047D604._3c[slot], 8, 1);
    if (arg1) {
        fn_80253DF0(lbl_8047D604._3c[slot], 2, 0x808080FF);
    }
}

// TODO Frees what fn_800E64E0 and fn_800E69A4 loaded.
void fn_800E7044() {
    if (lbl_8047D604._f8) {
        delete lbl_8047D604._f8;
        lbl_8047D604._f8 = NULL;
    }
    for (s32 i = 0; i < 4; i++) {
        if (lbl_8047D604._3c[i] != -1) {
            fn_80253CCC(lbl_8047D604._3c[i]);
        }
        if (lbl_8047D604._44[i]) {
            fn_80055E30(lbl_8047D604._44[i]);
        }
        lbl_8047D604._44[i] = NULL;
        lbl_8047D604._3c[i] = -1;
    }
    if (lbl_8047D604._44[4]) {
        fn_801E37F0((GSsceneData *)lbl_8047D604._44[4]);
        fn_80055E30(lbl_8047D604._44[4]);
        lbl_8047D604._44[4] = NULL;
    }
    if (lbl_8047D604._10) {
        fn_80055E30(lbl_8047D604._10);
        lbl_8047D604._10 = NULL;
    }
    if (lbl_8047D604._14) {
        fn_80055E30(lbl_8047D604._14);
        lbl_8047D604._14 = NULL;
    }
    for (s32 i = 0; i < 4; i++) {
        if (lbl_8047D604._28[i]) {
            fn_80055E30(lbl_8047D604._28[i]);
            lbl_8047D604._28[i] = NULL;
        }
        if (lbl_8047D604._18[i]) {
            lbl_8047D604._18[i]->fn_8023E2D0();
            lbl_8047D604._18[i] = NULL;
        }
    }
}

// TODO Sets the corners of one of the four pictures.
void fn_800E71B0(u8 index, Unk80058FD4 quad) {
    if (index < 4) {
        lbl_8047D604._58[index]._00[0] = quad._00[0];
        lbl_8047D604._58[index]._00[1] = quad._00[1];
        lbl_8047D604._58[index]._00[2] = quad._00[2];
        lbl_8047D604._58[index]._00[3] = quad._00[3];
        lbl_8047D604._58[index]._10[0] = quad._10[0];
        lbl_8047D604._58[index]._10[1] = quad._10[1];
        lbl_8047D604._58[index]._10[2] = quad._10[2];
        lbl_8047D604._58[index]._10[3] = quad._10[3];
    }
}

// TODO First callback of the layout 0x0BE11A00: moves and scales it to its corners in _58.
void fn_800E720C(s16 handle) {
    s32 index;
    if (handle == lbl_8047D604._3c[0]) {
        index = 0;
    } else if (handle == lbl_8047D604._3c[1]) {
        index = 1;
    } else if (handle == lbl_8047D604._3c[2]) {
        index = 2;
    } else if (handle == lbl_8047D604._3c[3]) {
        index = 3;
    } else {
        return;
    }
    f32 scale;
    f32 offset = 0.f;
    f32 width = lbl_8047D604._58[index]._00[2] - lbl_8047D604._58[index]._00[0];
    if (width <= 0.f) {
        scale = 1.f;
    } else {
        scale = width / (lbl_8047D604._d8._00[2] - lbl_8047D604._d8._00[0]);
        offset = width / 2.f + lbl_8047D604._58[index]._00[0] -
                 (lbl_8047D604._d8._00[0] + (lbl_8047D604._d8._00[1] - lbl_8047D604._d8._00[0]) / 2.f);
    }
    fn_80253E10(handle, 5, scale);
    fn_80253E10(handle, 3, offset);
    offset = 0.f;
    f32 height = lbl_8047D604._58[index]._10[3] - lbl_8047D604._58[index]._10[0];
    if (height <= 0.f) {
        scale = 1.f;
    } else {
        scale = height / (lbl_8047D604._d8._10[2] - lbl_8047D604._d8._10[0]);
        offset = 240.f - (240.f - lbl_8047D604._d8._10[0]) * scale - lbl_8047D604._58[index]._10[0];
    }
    fn_80253E10(handle, 6, scale);
    fn_80253E10(handle, 4, offset);
}

// TODO Value callback of the layout: the name of the record and its title.
void fn_800E7398(s16 handle, Unk8025402C *element) {
    Unk8011C974 *settings = fn_8011C974();
    s32 id;
    Unk80250F18_88 *result;
    fn_80253E8C(handle, element, 3, &id);
    BoxPokemon *boxMon;
    s32 slot;
    Unk80058EA0 *record;
    if (handle == lbl_8047D604._3c[0]) {
        record = &settings->_1ffc[0];
        boxMon = settings->_1ffc[0]._1fc[0].boxMon();
        slot = 0;
    } else if (handle == lbl_8047D604._3c[1]) {
        record = &settings->_2dd4[0];
        boxMon = settings->_2dd4[0]._1fc[0].boxMon();
        slot = 1;
    } else if (handle == lbl_8047D604._3c[2]) {
        record = &settings->_1ffc[1];
        boxMon = settings->_1ffc[1]._1fc[0].boxMon();
        slot = 2;
    } else if (handle == lbl_8047D604._3c[3]) {
        record = &settings->_2dd4[1];
        boxMon = settings->_2dd4[1]._1fc[0].boxMon();
        slot = 3;
    } else {
        return;
    }
    u16 *text = lbl_8047D1D8[slot];
    switch (id) {
        case 2: {
            fn_80253E8C(handle, element, 5, &result);
            Unk80250F18_88 *value = result;
            value->_0 = text;
            fn_8015C308(0x21, record->_000._004);
            fn_802503D8(0x3FE, value->_0);
            value->_4.r = value->_4.g = value->_4.b = 0xFF;
            value->_4.a = element->_5;
            value->_9 = 5;
            fn_80253EB4(handle, element, 2, 0xFFFFFFFE);
            break;
        }
        case 1: {
            element->_24[1] = 9.f;
            element->_24[3] = 18.f;
            if (record->_000._1ec == 0xFFFF) {
                fn_8015C308(0x15,
                            fn_802502F4(lbl_8063CE34.speciesData.fn_80391F94(
                                BoxPokemon_GetValue(boxMon, MON_DATA_SPECIES, NULL))));
            } else {
                fn_8015C308(0x15, fn_802502F4(lbl_8063CE34.speciesData.fn_80391F94(record->_000._1ec)));
            }
            fn_80253E8C(handle, element, 5, &result);
            Unk80250F18_88 *value = result;
            value->_0 = lbl_8047D1D8[slot + 4];
            if (record->_000._01c != 0xFFFF) {
                fn_802503D8(record->_000._01c, value->_0);
            } else {
                fn_802503D8(reinterpret_cast<u32>(record->_000._1d0), value->_0);
            }
            value->_4.r = value->_4.g = value->_4.b = 0xFF;
            value->_4.a = element->_5;
            value->_9 = 5;
            fn_80253EB4(handle, element, 2, 0xFFFFFFFE);
            break;
        }
    }
}

// TODO Third callback of the layout 0x0BE11A00: draws the picture of a record with a shadow and an outline, or gives
// the texture of an element: the pictures of the six Pokemon are the odd elements 17 to 27.
// TODO Does not match yet: the target loads GSrender::sInstance again for the scissor of a screen that is not wide.
void fn_800E7604(s16 handle, Unk802540F8 *element) {
    u8 mon = 0;
    Unk8011C974 *settings = fn_8011C974();
    Unk80058FD4 quad;
    Unk8005AF78 coords;
    u32 id;
    fn_80253EDC(handle, element, 3, &id);
    GStexture *texture;
    Unk80058EA0_1FC *entry;
    Unk80058EA0 *record;
    s32 slot;
    if (handle == lbl_8047D604._3c[0]) {
        record = &settings->_1ffc[0];
        slot = 0;
    } else if (handle == lbl_8047D604._3c[1]) {
        record = &settings->_2dd4[0];
        slot = 1;
    } else if (handle == lbl_8047D604._3c[2]) {
        record = &settings->_1ffc[1];
        slot = 2;
    } else if (handle == lbl_8047D604._3c[3]) {
        record = &settings->_2dd4[1];
        slot = 3;
    } else {
        return;
    }
    texture = lbl_8047D604._18[slot];
    switch (id) {
        case 5: {
            fn_80253EDC(handle, element, 6, &quad);
            if (!record->_544_0 && texture) {
                fn_800D642C(GSrender::sInstance, true, true, false);
                fn_80234BF8(GSrender::sInstance, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 100000.0f);
                fn_802380BC(GSrender::sInstance, fn_8023CF1C(7));
                GSrender::sInstance->setTexture(0, texture);
                GSrender::sInstance->setPrimitiveType(GX_QUADS);
                GScolor<u8> shadow;
                fn_800D64F8(&shadow.r, 0, 0, 0, 0.5f * element->_0c._5);
                // Clip to the element, whose corners are converted if the screen is wide.
                if (GSrender::sInstance->get_7a()) {
                    f32 left = fn_800D64BC(quad._00[0]);
                    f32 right = fn_800D64BC(quad._00[1]);
                    left = 320.0f + 1.0625f * (left - 320.0f) / 1.334375f;
                    if (left < 0.0f) {
                        left = 0.0f;
                    }
                    right = 320.0f + 1.0625f * (right - 320.0f) / 1.334375f;
                    if (right < 0.0f) {
                        right = 0.0f;
                    }
                    f32 top = fn_800D64D0(quad._10[0]);
                    f32 bottom = fn_800D64D0(quad._10[3]);
                    top = 1.0625f * (top - 15.0f);
                    if (top < 0.0f) {
                        top = 0.0f;
                    }
                    bottom = 1.0625f * (bottom - 15.0f);
                    if (bottom < 0.0f) {
                        bottom = 0.0f;
                    }
                    GSrender::sInstance->fn_80235178(true,
                                                     fn_800D64E4(left + 0.5f),
                                                     fn_800D64E4(top + 0.5f),
                                                     fn_800D64E4(right - left + 0.5f),
                                                     fn_800D64E4(bottom - top + 0.5f));
                } else {
                    GSrender::sInstance->fn_80235178(true,
                                                     quad._00[0] < 0.0f ? 0.0f : quad._00[0],
                                                     quad._10[0] < 0.0f ? 0.0f : quad._10[0],
                                                     quad._00[1] - quad._00[0],
                                                     quad._10[3] - quad._10[0]);
                }
                GSrender::sInstance->fn_8023352C(4);
                fn_800B98FC(GSrender::sInstance, quad._00[0] + 4.0f, quad._10[0] + 4.0f);
                GXColor1u32(*reinterpret_cast<u32 *>(&shadow));
                GXTexCoord2f32(0.0f, 0.0f);
                fn_800B98FC(GSrender::sInstance, quad._00[1] + 4.0f, quad._10[1] + 4.0f);
                GXColor1u32(*reinterpret_cast<u32 *>(&shadow));
                GXTexCoord2f32(1.0f, 0.0f);
                fn_800B98FC(GSrender::sInstance, quad._00[2] + 4.0f, quad._10[2] + 4.0f);
                GXColor1u32(*reinterpret_cast<u32 *>(&shadow));
                GXTexCoord2f32(1.0f, 1.0f);
                fn_800B98FC(GSrender::sInstance, quad._00[3] + 4.0f, quad._10[3] + 4.0f);
                GXColor1u32(*reinterpret_cast<u32 *>(&shadow));
                GXTexCoord2f32(0.0f, 1.0f);
                GSrender::sInstance->fn_80233580();
                GScolor<u8> color;
                fn_800D64F8(&color.r, 0, 0, 0, element->_0c._5);
                GSrender::sInstance->fn_8023352C(4);
                fn_800B98FC(GSrender::sInstance, quad._00[0] - 2.0f, quad._10[0] - 2.0f);
                GXColor1u32(*reinterpret_cast<u32 *>(&color));
                GXTexCoord2f32(0.0f, 0.0f);
                fn_800B98FC(GSrender::sInstance, quad._00[1] - 2.0f, quad._10[1] - 2.0f);
                GXColor1u32(*reinterpret_cast<u32 *>(&color));
                GXTexCoord2f32(1.0f, 0.0f);
                fn_800B98FC(GSrender::sInstance, quad._00[2] - 2.0f, quad._10[2] - 2.0f);
                GXColor1u32(*reinterpret_cast<u32 *>(&color));
                GXTexCoord2f32(1.0f, 1.0f);
                fn_800B98FC(GSrender::sInstance, quad._00[3] - 2.0f, quad._10[3] - 2.0f);
                GXColor1u32(*reinterpret_cast<u32 *>(&color));
                GXTexCoord2f32(0.0f, 1.0f);
                GSrender::sInstance->fn_80233580();
                GSrender::sInstance->fn_8023352C(4);
                fn_800B98FC(GSrender::sInstance, quad._00[0] + 2.0f, quad._10[0] - 2.0f);
                GXColor1u32(*reinterpret_cast<u32 *>(&color));
                GXTexCoord2f32(0.0f, 0.0f);
                fn_800B98FC(GSrender::sInstance, quad._00[1] + 2.0f, quad._10[1] - 2.0f);
                GXColor1u32(*reinterpret_cast<u32 *>(&color));
                GXTexCoord2f32(1.0f, 0.0f);
                fn_800B98FC(GSrender::sInstance, quad._00[2] + 2.0f, quad._10[2] - 2.0f);
                GXColor1u32(*reinterpret_cast<u32 *>(&color));
                GXTexCoord2f32(1.0f, 1.0f);
                fn_800B98FC(GSrender::sInstance, quad._00[3] + 2.0f, quad._10[3] - 2.0f);
                GXColor1u32(*reinterpret_cast<u32 *>(&color));
                GXTexCoord2f32(0.0f, 1.0f);
                GSrender::sInstance->fn_80233580();
                GSrender::sInstance->fn_8023352C(4);
                fn_800B98FC(GSrender::sInstance, quad._00[0] + 2.0f, quad._10[0] + 2.0f);
                GXColor1u32(*reinterpret_cast<u32 *>(&color));
                GXTexCoord2f32(0.0f, 0.0f);
                fn_800B98FC(GSrender::sInstance, quad._00[1] + 2.0f, quad._10[1] + 2.0f);
                GXColor1u32(*reinterpret_cast<u32 *>(&color));
                GXTexCoord2f32(1.0f, 0.0f);
                fn_800B98FC(GSrender::sInstance, quad._00[2] + 2.0f, quad._10[2] + 2.0f);
                GXColor1u32(*reinterpret_cast<u32 *>(&color));
                GXTexCoord2f32(1.0f, 1.0f);
                fn_800B98FC(GSrender::sInstance, quad._00[3] + 2.0f, quad._10[3] + 2.0f);
                GXColor1u32(*reinterpret_cast<u32 *>(&color));
                GXTexCoord2f32(0.0f, 1.0f);
                GSrender::sInstance->fn_80233580();
                GSrender::sInstance->fn_8023352C(4);
                fn_800B98FC(GSrender::sInstance, quad._00[0] - 2.0f, quad._10[0] + 2.0f);
                GXColor1u32(*reinterpret_cast<u32 *>(&color));
                GXTexCoord2f32(0.0f, 0.0f);
                fn_800B98FC(GSrender::sInstance, quad._00[1] - 2.0f, quad._10[1] + 2.0f);
                GXColor1u32(*reinterpret_cast<u32 *>(&color));
                GXTexCoord2f32(1.0f, 0.0f);
                fn_800B98FC(GSrender::sInstance, quad._00[2] - 2.0f, quad._10[2] + 2.0f);
                GXColor1u32(*reinterpret_cast<u32 *>(&color));
                GXTexCoord2f32(1.0f, 1.0f);
                fn_800B98FC(GSrender::sInstance, quad._00[3] - 2.0f, quad._10[3] + 2.0f);
                GXColor1u32(*reinterpret_cast<u32 *>(&color));
                GXTexCoord2f32(0.0f, 1.0f);
                GSrender::sInstance->fn_80233580();
                u32 value;
                fn_80253E4C(handle, 2, &value);
                if (value == 0xFFFFFFFF) {
                    color.r = color.g = color.b = 0xFF;
                } else {
                    color.r = color.g = color.b = 0x80;
                }
                GSrender::sInstance->fn_8023352C(4);
                fn_800B98FC(GSrender::sInstance, quad._00[0], quad._10[0]);
                GXColor1u32(*reinterpret_cast<u32 *>(&color));
                GXTexCoord2f32(0.0f, 0.0f);
                fn_800B98FC(GSrender::sInstance, quad._00[1], quad._10[1]);
                GXColor1u32(*reinterpret_cast<u32 *>(&color));
                GXTexCoord2f32(1.0f, 0.0f);
                fn_800B98FC(GSrender::sInstance, quad._00[2], quad._10[2]);
                GXColor1u32(*reinterpret_cast<u32 *>(&color));
                GXTexCoord2f32(1.0f, 1.0f);
                fn_800B98FC(GSrender::sInstance, quad._00[3], quad._10[3]);
                GXColor1u32(*reinterpret_cast<u32 *>(&color));
                GXTexCoord2f32(0.0f, 1.0f);
                GSrender::sInstance->fn_80233580();
                GSrender::sInstance->fn_80235178(false, 0, 0, 640, 480);
            }
            fn_80253F04(handle, element, 2, NULL);
            break;
        }
        case 4: {
            fn_80253EDC(handle, element, 6, &quad);
            if (record->_544_0) {
                coords._0[0][1] = 0.7894737f;
                if (texture) {
                    fn_800D642C(GSrender::sInstance, true, true, false);
                    fn_80234BF8(GSrender::sInstance, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 100000.0f);
                    fn_802380BC(GSrender::sInstance, fn_8023CF1C(7));
                    GSrender::sInstance->setTexture(0, texture);
                    GSrender::sInstance->setPrimitiveType(GX_QUADS);
                    GScolor<u8> shadow;
                    fn_800D64F8(&shadow.r, 0, 0, 0, 0.5f * element->_0c._5);
                    // Clip to the element, whose corners are converted if the screen is wide.
                    if (GSrender::sInstance->get_7a()) {
                        f32 left = fn_800D64BC(quad._00[0]);
                        f32 right = fn_800D64BC(quad._00[1]);
                        left = 320.0f + 1.0625f * (left - 320.0f) / 1.334375f;
                        if (left < 0.0f) {
                            left = 0.0f;
                        }
                        right = 320.0f + 1.0625f * (right - 320.0f) / 1.334375f;
                        if (right < 0.0f) {
                            right = 0.0f;
                        }
                        f32 top = fn_800D64D0(quad._10[0]);
                        f32 bottom = fn_800D64D0(quad._10[3]);
                        top = 1.0625f * (top - 15.0f);
                        if (top < 0.0f) {
                            top = 0.0f;
                        }
                        bottom = 1.0625f * (bottom - 15.0f);
                        if (bottom < 0.0f) {
                            bottom = 0.0f;
                        }
                        GSrender::sInstance->fn_80235178(true,
                                                         fn_800D64E4(left + 0.5f),
                                                         fn_800D64E4(top + 0.5f),
                                                         fn_800D64E4(right - left + 0.5f),
                                                         fn_800D64E4(bottom - top + 0.5f));
                    } else {
                        GSrender::sInstance->fn_80235178(true,
                                                         quad._00[0] < 0.0f ? 0.0f : quad._00[0],
                                                         quad._10[0] < 0.0f ? 0.0f : quad._10[0],
                                                         quad._00[1] - quad._00[0],
                                                         quad._10[3] - quad._10[0]);
                    }
                    GSrender::sInstance->fn_8023352C(4);
                    fn_800B98FC(GSrender::sInstance, quad._00[0] + 4.0f, quad._10[0] + 4.0f);
                    GXColor1u32(*reinterpret_cast<u32 *>(&shadow));
                    GXTexCoord2f32(0.0f, 0.0f);
                    fn_800B98FC(GSrender::sInstance, quad._00[1] + 4.0f, quad._10[1] + 4.0f);
                    GXColor1u32(*reinterpret_cast<u32 *>(&shadow));
                    GXTexCoord2f32(1.0f, 0.0f);
                    fn_800B98FC(GSrender::sInstance, quad._00[2] + 4.0f, quad._10[2] + 4.0f);
                    GXColor1u32(*reinterpret_cast<u32 *>(&shadow));
                    GXTexCoord2f32(1.0f, coords._0[0][1]);
                    fn_800B98FC(GSrender::sInstance, quad._00[3] + 4.0f, quad._10[3] + 4.0f);
                    GXColor1u32(*reinterpret_cast<u32 *>(&shadow));
                    GXTexCoord2f32(0.0f, coords._0[0][1]);
                    GSrender::sInstance->fn_80233580();
                    GScolor<u8> color;
                    fn_800D64F8(&color.r, 0, 0, 0, element->_0c._5);
                    GSrender::sInstance->fn_8023352C(4);
                    fn_800B98FC(GSrender::sInstance, quad._00[0] - 2.0f, quad._10[0] - 2.0f);
                    GXColor1u32(*reinterpret_cast<u32 *>(&color));
                    GXTexCoord2f32(0.0f, 0.0f);
                    fn_800B98FC(GSrender::sInstance, quad._00[1] - 2.0f, quad._10[1] - 2.0f);
                    GXColor1u32(*reinterpret_cast<u32 *>(&color));
                    GXTexCoord2f32(1.0f, 0.0f);
                    fn_800B98FC(GSrender::sInstance, quad._00[2] - 2.0f, quad._10[2] - 2.0f);
                    GXColor1u32(*reinterpret_cast<u32 *>(&color));
                    GXTexCoord2f32(1.0f, coords._0[0][1]);
                    fn_800B98FC(GSrender::sInstance, quad._00[3] - 2.0f, quad._10[3] - 2.0f);
                    GXColor1u32(*reinterpret_cast<u32 *>(&color));
                    GXTexCoord2f32(0.0f, coords._0[0][1]);
                    GSrender::sInstance->fn_80233580();
                    GSrender::sInstance->fn_8023352C(4);
                    fn_800B98FC(GSrender::sInstance, quad._00[0] + 2.0f, quad._10[0] - 2.0f);
                    GXColor1u32(*reinterpret_cast<u32 *>(&color));
                    GXTexCoord2f32(0.0f, 0.0f);
                    fn_800B98FC(GSrender::sInstance, quad._00[1] + 2.0f, quad._10[1] - 2.0f);
                    GXColor1u32(*reinterpret_cast<u32 *>(&color));
                    GXTexCoord2f32(1.0f, 0.0f);
                    fn_800B98FC(GSrender::sInstance, quad._00[2] + 2.0f, quad._10[2] - 2.0f);
                    GXColor1u32(*reinterpret_cast<u32 *>(&color));
                    GXTexCoord2f32(1.0f, coords._0[0][1]);
                    fn_800B98FC(GSrender::sInstance, quad._00[3] + 2.0f, quad._10[3] - 2.0f);
                    GXColor1u32(*reinterpret_cast<u32 *>(&color));
                    GXTexCoord2f32(0.0f, coords._0[0][1]);
                    GSrender::sInstance->fn_80233580();
                    GSrender::sInstance->fn_8023352C(4);
                    fn_800B98FC(GSrender::sInstance, quad._00[0] + 2.0f, quad._10[0] + 2.0f);
                    GXColor1u32(*reinterpret_cast<u32 *>(&color));
                    GXTexCoord2f32(0.0f, 0.0f);
                    fn_800B98FC(GSrender::sInstance, quad._00[1] + 2.0f, quad._10[1] + 2.0f);
                    GXColor1u32(*reinterpret_cast<u32 *>(&color));
                    GXTexCoord2f32(1.0f, 0.0f);
                    fn_800B98FC(GSrender::sInstance, quad._00[2] + 2.0f, quad._10[2] + 2.0f);
                    GXColor1u32(*reinterpret_cast<u32 *>(&color));
                    GXTexCoord2f32(1.0f, coords._0[0][1]);
                    fn_800B98FC(GSrender::sInstance, quad._00[3] + 2.0f, quad._10[3] + 2.0f);
                    GXColor1u32(*reinterpret_cast<u32 *>(&color));
                    GXTexCoord2f32(0.0f, coords._0[0][1]);
                    GSrender::sInstance->fn_80233580();
                    GSrender::sInstance->fn_8023352C(4);
                    fn_800B98FC(GSrender::sInstance, quad._00[0] - 2.0f, quad._10[0] + 2.0f);
                    GXColor1u32(*reinterpret_cast<u32 *>(&color));
                    GXTexCoord2f32(0.0f, 0.0f);
                    fn_800B98FC(GSrender::sInstance, quad._00[1] - 2.0f, quad._10[1] + 2.0f);
                    GXColor1u32(*reinterpret_cast<u32 *>(&color));
                    GXTexCoord2f32(1.0f, 0.0f);
                    fn_800B98FC(GSrender::sInstance, quad._00[2] - 2.0f, quad._10[2] + 2.0f);
                    GXColor1u32(*reinterpret_cast<u32 *>(&color));
                    GXTexCoord2f32(1.0f, coords._0[0][1]);
                    fn_800B98FC(GSrender::sInstance, quad._00[3] - 2.0f, quad._10[3] + 2.0f);
                    GXColor1u32(*reinterpret_cast<u32 *>(&color));
                    GXTexCoord2f32(0.0f, coords._0[0][1]);
                    GSrender::sInstance->fn_80233580();
                    GSrender::sInstance->fn_80235178(false, 0, 0, 640, 480);
                    u32 value;
                    fn_80253E4C(handle, 2, &value);
                    if (value == 0xFFFFFFFF) {
                        color.r = color.g = color.b = 0xFF;
                    } else {
                        color.r = color.g = color.b = 0x80;
                    }
                    GSrender::sInstance->fn_8023352C(4);
                    fn_800B98FC(GSrender::sInstance, quad._00[0], quad._10[0]);
                    GXColor1u32(*reinterpret_cast<u32 *>(&color));
                    GXTexCoord2f32(0.0f, 0.0f);
                    fn_800B98FC(GSrender::sInstance, quad._00[1], quad._10[1]);
                    GXColor1u32(*reinterpret_cast<u32 *>(&color));
                    GXTexCoord2f32(1.0f, 0.0f);
                    fn_800B98FC(GSrender::sInstance, quad._00[2], quad._10[2]);
                    GXColor1u32(*reinterpret_cast<u32 *>(&color));
                    GXTexCoord2f32(1.0f, coords._0[0][1]);
                    fn_800B98FC(GSrender::sInstance, quad._00[3], quad._10[3]);
                    GXColor1u32(*reinterpret_cast<u32 *>(&color));
                    GXTexCoord2f32(0.0f, coords._0[0][1]);
                    GSrender::sInstance->fn_80233580();
                }
            }
            fn_80253F04(handle, element, 2, NULL);
            break;
        }
        case 0:
            fn_80253EDC(handle, element, 6, &quad);
            coords._0[0][0] = coords._0[0][1] = 0.0f;
            coords._0[3][0] = coords._0[1][1] = 0.0f;
            coords._0[1][0] = coords._0[2][1] = 1.0f;
            coords._0[2][0] = coords._0[3][1] = 1.0f;
            fn_80253F04(handle, element, 2, lbl_8047D604._28[slot]);
            fn_80253F04(handle, element, 1, &coords);
            break;
        case 8: fn_80253F04(handle, element, 2, NULL); break;
        case 9: fn_80253F04(handle, element, 2, NULL); break;
        case 3:
            coords._0[0][0] = coords._0[0][1] = 0.0f;
            coords._0[3][0] = coords._0[1][1] = 0.0f;
            coords._0[1][0] = coords._0[2][1] = 1.0f;
            coords._0[2][0] = coords._0[3][1] = 1.0f;
            switch (record->_545_7_6) {
                case 0:
                case 1: texture = (GStexture *)lbl_8047D604._14; break;
                case 2:
                case 3: texture = (GStexture *)lbl_8047D604._10; break;
            }
            fn_80253F04(handle, element, 2, texture);
            fn_80253F04(handle, element, 1, &coords);
            break;
        case 27:
            mon++;
            // fall through
        case 25:
            mon++;
            // fall through
        case 23:
            mon++;
            // fall through
        case 21:
            mon++;
            // fall through
        case 19:
            mon++;
            // fall through
        case 17: {
            Unk8011C974 *current = fn_8011C974();
            GStexture *picture;
            if (current->_000c == 0 && current->_0014 == 9) {
                picture = fn_8005CB24(NULL, 0, &coords);
                element->_0c._5 = element->_0c._5 / 2;
            } else {
                entry = &record->_1fc[mon];
                if (!entry->_8a_7) {
                    picture = fn_8005CB24(NULL, 0, &coords);
                    element->_0c._5 = element->_0c._5 / 2;
                } else if (fn_80056BD4(entry->boxMon())) {
                    picture = fn_8005CB24(entry->boxMon(), 0, &coords);
                } else {
                    picture = fn_8005CB24(NULL, 0, &coords);
                    element->_0c._5 = element->_0c._5 / 2;
                }
            }
            fn_80253F04(handle, element, 2, picture);
            fn_80253F04(handle, element, 1, &coords);
            break;
        }
    }
}

// TODO Counts the items of a column. An item that the rows share counts once.
u16 fn_800E8AA0(u8 column) {
    s32 last;
    s32 j;
    u16 count = 0;
    for (u8 i = 0; i < 6; i++) {
        j = lbl_8063CE34._30.fn_80395AA4(column + i * 10);
        last = lbl_8063CE34._30.fn_80395AD8(column + i * 10);
        for (; j <= last; j++) {
            if (lbl_8063CE34._2c.fn_80395380(j)) {
                if (!lbl_8063CE34._2c.fn_803953F0(j)) {
                    count++;
                } else if (i == 0) {
                    count++;
                }
            }
        }
    }
    return count;
}

// TODO Gives 100 times fn_803957E8 of an item of a column.
u32 fn_800E8B74(u8 column, u16 index) {
    // The original accepts one column too many.
    if (column > 10) {
        return 0;
    }
    s32 last;
    u16 count = 0;
    for (u16 i = 0; i < 6; i++) {
        s32 row = column + i * 10;
        s32 j = lbl_8063CE34._30.fn_80395AA4(row);
        last = lbl_8063CE34._30.fn_80395AD8(row);
        for (; j <= last; j++) {
            if (lbl_8063CE34._2c.fn_80395380(j)) {
                if (!lbl_8063CE34._2c.fn_803953F0(j)) {
                    if (count == index) {
                        return lbl_8063CE34._2c.fn_803957E8(j) * 100;
                    }
                    count++;
                } else if (i == 0) {
                    if (count == index) {
                        return lbl_8063CE34._2c.fn_803957E8(j) * 100;
                    }
                    count++;
                }
            }
        }
    }
    return 0;
}

// TODO Gives fn_80395780 of an item of a column.
u16 fn_800E8C98(u8 column, u16 index) {
    // The original accepts one column too many.
    if (column > 10) {
        return 0;
    }
    s32 last;
    u16 count = 0;
    for (u16 i = 0; i < 6; i++) {
        s32 row = column + i * 10;
        s32 j = lbl_8063CE34._30.fn_80395AA4(row);
        last = lbl_8063CE34._30.fn_80395AD8(row);
        for (; j <= last; j++) {
            if (lbl_8063CE34._2c.fn_80395380(j)) {
                if (!lbl_8063CE34._2c.fn_803953F0(j)) {
                    if (count == index) {
                        return lbl_8063CE34._2c.fn_80395780(j);
                    }
                    count++;
                } else if (i == 0) {
                    if (count == index) {
                        return lbl_8063CE34._2c.fn_80395780(j);
                    }
                    count++;
                }
            }
        }
    }
    return 0;
}

// TODO Gives fn_803957B4 of an item of a column.
u16 fn_800E8DAC(u8 column, u16 index) {
    // The original accepts one column too many.
    if (column > 10) {
        return 0;
    }
    s32 last;
    u16 count = 0;
    for (u16 i = 0; i < 6; i++) {
        s32 row = column + i * 10;
        s32 j = lbl_8063CE34._30.fn_80395AA4(row);
        last = lbl_8063CE34._30.fn_80395AD8(row);
        for (; j <= last; j++) {
            if (lbl_8063CE34._2c.fn_80395380(j)) {
                if (!lbl_8063CE34._2c.fn_803953F0(j)) {
                    if (count == index) {
                        return lbl_8063CE34._2c.fn_803957B4(j);
                    }
                    count++;
                } else if (i == 0) {
                    if (count == index) {
                        return lbl_8063CE34._2c.fn_803957B4(j);
                    }
                    count++;
                }
            }
        }
    }
    return 0;
}

// TODO The rows of the table that have the item, one bit per row. The bits 0 to 5 are the rows 0, 3, 1, 4, 2 and 5.
u16 fn_800E8EC0(u8 column, u16 index) {
    u8 masks[6] = {1, 4, 16, 2, 8, 32};
    // The original accepts one column too many.
    if (column > 10) {
        return 0;
    }
    if (column == 9) {
        return 0x3F;
    }
    s32 last;
    u16 count = 0;
    for (u16 i = 0; i < 6; i++) {
        s32 row = column + i * 10;
        s32 j = lbl_8063CE34._30.fn_80395AA4(row);
        last = lbl_8063CE34._30.fn_80395AD8(row);
        for (; j <= last; j++) {
            if (lbl_8063CE34._2c.fn_80395380(j)) {
                if (!lbl_8063CE34._2c.fn_803953F0(j)) {
                    if (count == index) {
                        return masks[i];
                    }
                    count++;
                } else if (i == 0) {
                    if (count == index) {
                        return column == 4 ? 0x1F : 0x3F;
                    }
                    count++;
                }
            }
        }
    }
    return 0;
}

// TODO Reads the bit of the item in _5822c.
u32 fn_800E9018(u8 column, u16 index) {
    s32 last;
    u16 count;
    u16 i;
    s32 first;
    s32 k;
    Unk8015F6E0 *save = fn_8015F6E0();
    // The original accepts one column too many.
    if (column > 10) {
        return 0;
    }
    count = 0;
    for (i = 0; i < 6; i++) {
        s32 bit = 0;
        for (k = 0; k < column; k++) {
            bit += lbl_8063CE34._30.fn_80395B0C(k + i * 10);
        }
        first = lbl_8063CE34._30.fn_80395AA4(column + i * 10);
        last = lbl_8063CE34._30.fn_80395AD8(column + i * 10);
        for (k = first; k <= last; k++) {
            if (lbl_8063CE34._2c.fn_80395380(k)) {
                if (!lbl_8063CE34._2c.fn_803953F0(k)) {
                    if (count == index) {
                        s32 rowStart = i * 0x20;
                        s32 position = bit + k - first;
                        s32 byte = rowStart + (position >> 3);
                        return (save->_5822c[0][byte] >> (position & 7)) & 1;
                    }
                    count++;
                } else if (i == 0) {
                    if (count == index) {
                        s32 rowStart = i * 0x20;
                        s32 position = bit + k - first;
                        s32 byte = rowStart + (position >> 3);
                        return (save->_5822c[0][byte] >> (position & 7)) & 1;
                    }
                    count++;
                }
            }
        }
    }
    return 0;
}

// TODO Reads the bit of the item in _5816c.
u32 fn_800E91A4(u8 column, u16 index) {
    s32 last;
    u16 count;
    u16 i;
    s32 first;
    s32 k;
    Unk8015F6E0 *save = fn_8015F6E0();
    // The original accepts one column too many.
    if (column > 10) {
        return 0;
    }
    count = 0;
    for (i = 0; i < 6; i++) {
        s32 bit = 0;
        for (k = 0; k < column; k++) {
            bit += lbl_8063CE34._30.fn_80395B0C(k + i * 10);
        }
        first = lbl_8063CE34._30.fn_80395AA4(column + i * 10);
        last = lbl_8063CE34._30.fn_80395AD8(column + i * 10);
        for (k = first; k <= last; k++) {
            if (lbl_8063CE34._2c.fn_80395380(k)) {
                if (!lbl_8063CE34._2c.fn_803953F0(k)) {
                    if (count == index) {
                        s32 rowStart = i * 0x20;
                        s32 position = bit + k - first;
                        s32 byte = rowStart + (position >> 3);
                        return (save->_5816c[0][byte] >> (position & 7)) & 1;
                    }
                    count++;
                } else if (i == 0) {
                    if (count == index) {
                        s32 rowStart = i * 0x20;
                        s32 position = bit + k - first;
                        s32 byte = rowStart + (position >> 3);
                        return (save->_5816c[0][byte] >> (position & 7)) & 1;
                    }
                    count++;
                }
            }
        }
    }
    return 0;
}

// TODO Sets the bit of the item, or that of each item of its group.
void fn_800E9330(u8 column, u16 index) {
    u16 count;
    u16 i;
    s32 j;
    u8 item;
    s32 b;
    s32 first;
    s32 last;
    Unk8015F6E0 *save = fn_8015F6E0();
    // The original accepts one column too many.
    if (column > 10) {
        return;
    }
    count = 0;
    item = 0xFF;
    for (i = 0; i < 6; i++) {
        first = lbl_8063CE34._30.fn_80395AA4(column + i * 10);
        last = lbl_8063CE34._30.fn_80395AD8(column + i * 10);
        for (j = first; j <= last; j++) {
            if (lbl_8063CE34._2c.fn_80395380(j)) {
                if (!lbl_8063CE34._2c.fn_803953F0(j)) {
                    if (count == index) {
                        fn_800E5BDC(i, column, j - first, TRUE);
                        return;
                    }
                    count++;
                } else if (i == 0) {
                    if (count == index) {
                        item = lbl_8063CE34._2c.fn_803953B8(j);
                        break;
                    }
                    count++;
                }
            }
        }
        if (item != 0xFF) {
            break;
        }
    }
    if (item == 0xFF) {
        return;
    }
    for (i = 0; i < 6; i++) {
        u8 bit = 0;
        for (j = 0; j < column; j++) {
            bit += lbl_8063CE34._30.fn_80395B0C(j + i * 10);
        }
        first = lbl_8063CE34._30.fn_80395AA4(column + i * 10);
        last = lbl_8063CE34._30.fn_80395AD8(column + i * 10);
        for (j = first; j <= last; j++) {
            if (item == lbl_8063CE34._2c.fn_803953B8(j)) {
                fn_800E5BDC(i, column, j - first, TRUE);
                // The original sets the same bit again.
                b = bit + j - first;
                save->_5816c[i][b >> 3] |= 1 << (b & 7);
                break;
            }
        }
    }
}

// TODO Moves each part whose fn_80395230 is 3 to the next one.
void fn_800E9554(Unk80058EA0_020 *arg0) {
    s32 i;
    s32 row = lbl_8063CE34._28.fn_80395E38(arg0->_0) * 10;
    for (i = 0; i < 10; i++) {
        if (lbl_8063CE34._2c.fn_80395230(arg0->_2[i] + lbl_8063CE34._30.fn_80395AA4(row + i)) == 3) {
            arg0->_2[i]++;
        }
    }
}

// TODO Sets a bit of _00010._a4 when the personality of the record is that of a shiny Pokemon.
void fn_800E95E8() {
    Unk8011C974 *settings = fn_8011C974();
    Unk8015F6E0 *save = fn_8015F6E0();
    if (Pokemon_IsPersonalityShiny(fn_80162A90(0x3B), settings->_4984[0]._000._000)) {
        u8 index = lbl_8063CE34._28.fn_80395E38(settings->_4984[0]._000._020._0);
        save->_00010._a4 |= 1 << index;
    }
}
