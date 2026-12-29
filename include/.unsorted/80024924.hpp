#pragma once

#include <revolution/types.h>

class Unk80393740;
class Unk80394ADC;

// Selects the columns that the tables of this unit are read from; set by 8000ADC0.
/* 0x8063E980 */ extern s32 lbl_8063E980;
/* 0x8063E988 */ extern Unk80393740 *lbl_8063E988;
/* 0x8063E9A0 */ extern Unk80394ADC *lbl_8063E9A0;

void fn_80024924();
s16 fn_80024960(int rowIndex);
int fn_80024970(int arg0);
void fn_80024A34();
s16 fn_80024A70(int rowIndex, int index);
u8 fn_80024AEC(int rowIndex);
u8 fn_80024B50(int rowIndex, int index);
void fn_80024BCC();
s16 fn_80024C88(int rowIndex, int index);
s16 fn_80024D04(int rowIndex, int index);
void fn_80024D80();
