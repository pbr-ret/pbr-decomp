#pragma once

#include ".unsorted/800559D4.hpp"

#include <revolution/types.h>

class GSrender;
class GSscene;
class GStexture;
struct Unk8015F6E0;
struct Unk8025402C;
struct Unk802540F8;

// The first record of each group of Unk8047D604::_00; the group 0 starts at 0.
enum {
    RECORD_GROUP_1 = 0x25,
    RECORD_GROUP_2 = 0x2B,
    RECORD_MODE_5  = 0x67, // filled by the mode 5 of fn_800E6228
    RECORD_GROUP_3 = 0x68,
    RECORD_GROUP_4 = 0x81,
    RECORD_COUNT   = 0x9F
};

// The object of the records of 0x6EC bytes. The screens of 800B9E10, 800C5968 and 800D7C90 work on its current record.
//
// TODO The constructor and the destructor were probably inline, but splits.txt has their code at the start of 800E96C4,
// so they are defined there.
//
// size: 0x100
struct Unk8047D604 {
    /* 0x00 */ Unk80058EA0 *_00; // RECORD_COUNT records
    /* 0x04 */ u8 (*_04)[0x20];  // 6 rows of 0x100 bits, Unk8015F6E0::_5816c
    /* 0x08 */ u8 (*_08)[0x20];  // 6 rows of 0x100 bits, Unk8015F6E0::_5822c
    /* 0x0C */ u8 _0c;           // index of the current record
    /* 0x0D */ u8 _unk0D[0x3];
    /* 0x10 */ void *_10;
    /* 0x14 */ void *_14;
    /* 0x18 */ GStexture *_18[4];
    /* 0x28 */ void *_28[4];
    // Indexed by _fc_5_4.
    /* 0x38 */ u8 _38[4];
    /* 0x3C */ s16 _3c[4];   // handles of the layout 0x0BE11A00
    /* 0x44 */ void *_44[5]; // their files, then the GSsceneData of _f8
    /* 0x58 */ Unk80058FD4 _58[4];
    /* 0xD8 */ Unk80058FD4 _d8;
    /* 0xF8 */ GSscene *_f8;
    /* 0xFC */ u8 _fc_7_6 : 2;
    /* 0xFC */ u8 _fc_5_4 : 2;
    /* 0xFC */ u8 _fc_3 : 1;
    /* 0xFC */ u8 _fc_2 : 1;
    /* 0xFC */ u8 _fc_1_0 : 2;
    /* 0xFD */ u8 _fd_7 : 1;
    /* 0xFD */ u8 _fd_6_0 : 7;

    Unk8047D604();
    ~Unk8047D604();
};

/* 0x8047D604 */ extern Unk8047D604 lbl_8047D604;

void fn_800E4234(Unk8015F6E0 *arg0);
void fn_800E4320();
void fn_800E43D0();
void fn_800E46A0();
void fn_800E46A4(u16 *arg0, u32 message, s32 length);
void fn_800E47C0(u32 arg0);
void fn_800E4874(u32 arg0, Unk80058EA0 *arg1, u32 arg2);
void fn_800E512C(u32 index, BOOL arg1);
u8 fn_800E519C(u32 index, const Unk80058EA0 *arg1);
void fn_800E520C(u32 index);
u8 fn_800E5224(u32 arg0, s32 index);
BOOL fn_800E5410(u32 arg0);
void fn_800E5460(s32 arg0, u32 value, s32 index);
void fn_800E553C();
s32 fn_800E55A8();
s32 fn_800E55D4();
const u16 *fn_800E5630(u32 arg0, u32 arg1, u32 index);
void fn_800E5670();
const u16 *fn_800E5674(u32 arg0, u32 arg1, Unk80058EA0 *arg2);
u16 *fn_800E59B8(u32 arg0, u32 arg1);
void fn_800E59D4(s32 arg0, u8 arg1);
void fn_800E59FC(s8 arg0);
void fn_800E5A1C(s32 *arg0, u8 *arg1);
void fn_800E5A48(s32 arg0, s32 arg1);
u8 fn_800E5A80(s32 arg0);
Unk80058EA0 *fn_800E5AD0(s32 index);
bool fn_800E5B18(s32 row, s32 column, s32 index);
void fn_800E5BDC(s32 row, s32 column, s32 index, BOOL arg3);
void fn_800E5CE4(s32 row, s32 column, s32 index, BOOL arg3);
Unk80058EA0_1FC *fn_800E5DEC(u8 slot, u8 index);
void fn_800E5E48(s32 arg0, Unk80058EA0_020 *arg1);
BOOL fn_800E5F00(u8 arg0);
void fn_800E5F98(u32 arg0);
u8 fn_800E60BC(Unk80058EA0 *arg0, u32 arg1);
void fn_800E6228(int arg0, int arg1, int arg2, int arg3);
u8 fn_800E63D0();
u8 fn_800E63E4(s32 arg0);
u8 fn_800E644C();
void fn_800E6460(u8 arg0);
void fn_800E6478();
void fn_800E6498(u8 arg0, GStexture *texture);
u8 fn_800E64BC(u32 index);
void fn_800E64E0();
void fn_800E695C(GStexture *texture, BOOL arg1);
void fn_800E6984(GSrender *render, BOOL arg1);
void fn_800E69A4(u32 id, BOOL arg1, BOOL arg2, BOOL arg3);
void fn_800E7044();
void fn_800E71B0(u8 index, Unk80058FD4 quad);
void fn_800E720C(s16 handle);
void fn_800E7398(s16 handle, Unk8025402C *element);
void fn_800E7604(s16 handle, Unk802540F8 *element);
u16 fn_800E8AA0(u8 column);
u32 fn_800E8B74(u8 column, u16 index);
u16 fn_800E8C98(u8 column, u16 index);
u16 fn_800E8DAC(u8 column, u16 index);
u16 fn_800E8EC0(u8 column, u16 index);
u32 fn_800E9018(u8 column, u16 index);
u32 fn_800E91A4(u8 column, u16 index);
void fn_800E9330(u8 column, u16 index);
void fn_800E9554(Unk80058EA0_020 *arg0);
void fn_800E95E8();
