#include ".unsorted/80024924.hpp"

#include ".unsorted/8038F424.hpp"

extern DataTableHeader lbl_80458EE0;
extern DataTableHeader lbl_80463858;
extern DataTableHeader lbl_80465F20;
extern DataTableHeader lbl_804685E8;
extern DataTableHeader lbl_8046ACB0;
extern DataTableHeader lbl_8046D378;
extern DataTableHeader lbl_8046FA40;
extern DataTableHeader lbl_80471F00;

s32 lbl_8063E980;
/* 0x8063E984 */ static Unk80394D60 *lbl_8063E984;
Unk80393740 *lbl_8063E988;
/* 0x8063E98C */ static Unk80393E48 *lbl_8063E98C;
/* 0x8063E990 */ static Unk803940CC *lbl_8063E990;
/* 0x8063E994 */ static Unk80394350 *lbl_8063E994;
/* 0x8063E998 */ static Unk803945D4 *lbl_8063E998;
/* 0x8063E99C */ static Unk80394858 *lbl_8063E99C;
Unk80394ADC *lbl_8063E9A0;

// TODO Opens the table lbl_80471F00.
void fn_80024924() {
    lbl_8063E984 = new Unk80394D60(&lbl_80471F00);
}

// TODO Reads the table lbl_80471F00.
s16 fn_80024960(int rowIndex) {
    return lbl_8063E984->fn_80394F38(rowIndex, lbl_8063E980);
}

// TODO Name: 8000ADC0 passes the result on
int fn_80024970(int arg0) {
    switch (lbl_8063E980) {
        case 1:
            if (arg0 == 0 || arg0 == 2) {
                return 0;
            }
            return 3;
        case 2:
            if (arg0 == 0 || arg0 == 2) {
                return 0;
            }
            return 1;
        case 3:
            if (arg0 == 0 || arg0 == 2) {
                return 0;
            }
            return 1;
        case 4:
            if (arg0 == 0 || arg0 == 2) {
                return 0;
            }
            return 1;
    }
    return arg0 == 2 ? 3 : 4;
}

// TODO Opens the table lbl_80458EE0.
void fn_80024A34() {
    lbl_8063E988 = new Unk80393740(&lbl_80458EE0);
}

// TODO Reads one of the ids of a row of lbl_80458EE0.
s16 fn_80024A70(int rowIndex, int index) {
    switch (lbl_8063E980) {
        case 0: return lbl_8063E988->fn_803939E8(rowIndex, index);
        case 1: return lbl_8063E988->fn_80393AC8(rowIndex, index);
        case 2: return lbl_8063E988->fn_80393BA8(rowIndex, index);
        case 3: return lbl_8063E988->fn_80393C88(rowIndex, index);
        case 4: return lbl_8063E988->fn_80393D68(rowIndex, index);
    }
    return 0;
}

// TODO Reads the number of ids of a row of lbl_80458EE0.
u8 fn_80024AEC(int rowIndex) {
    switch (lbl_8063E980) {
        case 0: return lbl_8063E988->fn_80393A40(rowIndex);
        case 1: return lbl_8063E988->fn_80393B20(rowIndex);
        case 2: return lbl_8063E988->fn_80393C00(rowIndex);
        case 3: return lbl_8063E988->fn_80393CE0(rowIndex);
        case 4: return lbl_8063E988->fn_80393DC0(rowIndex);
    }
    return 0;
}

// TODO Reads the value that belongs to an id of a row of lbl_80458EE0.
u8 fn_80024B50(int rowIndex, int index) {
    switch (lbl_8063E980) {
        case 0: return lbl_8063E988->fn_80393A74(rowIndex, index);
        case 1: return lbl_8063E988->fn_80393B54(rowIndex, index);
        case 2: return lbl_8063E988->fn_80393C34(rowIndex, index);
        case 3: return lbl_8063E988->fn_80393D14(rowIndex, index);
        case 4: return lbl_8063E988->fn_80393DF4(rowIndex, index);
    }
    return 0;
}

// TODO Opens the five tables that fn_80024C88 and fn_80024D04 read.
void fn_80024BCC() {
    lbl_8063E98C = new Unk80393E48(&lbl_80463858);
    lbl_8063E990 = new Unk803940CC(&lbl_80465F20);
    lbl_8063E994 = new Unk80394350(&lbl_804685E8);
    lbl_8063E998 = new Unk803945D4(&lbl_8046ACB0);
    lbl_8063E99C = new Unk80394858(&lbl_8046D378);
}

// TODO Reads the first array of a row.
s16 fn_80024C88(int rowIndex, int index) {
    switch (lbl_8063E980) {
        case 0: return lbl_8063E98C->fn_80394020(rowIndex, index);
        case 1: return lbl_8063E990->fn_803942A4(rowIndex, index);
        case 2: return lbl_8063E994->fn_80394528(rowIndex, index);
        case 3: return lbl_8063E998->fn_803947AC(rowIndex, index);
        case 4: return lbl_8063E99C->fn_80394A30(rowIndex, index);
    }
    return 0;
}

// TODO Reads the second array of a row.
s16 fn_80024D04(int rowIndex, int index) {
    switch (lbl_8063E980) {
        case 0: return lbl_8063E98C->fn_80394074(rowIndex, index);
        case 1: return lbl_8063E990->fn_803942F8(rowIndex, index);
        case 2: return lbl_8063E994->fn_8039457C(rowIndex, index);
        case 3: return lbl_8063E998->fn_80394800(rowIndex, index);
        case 4: return lbl_8063E99C->fn_80394A84(rowIndex, index);
    }
    return 0;
}

// TODO Opens the table lbl_8046FA40.
void fn_80024D80() {
    lbl_8063E9A0 = new Unk80394ADC(&lbl_8046FA40);
}
