#pragma once

#include "gs/GSmath.hpp"

#include <revolution/types.h>

// A Pokemon on the field, filled by fn_8016CFB0 from the values of a Pokemon and by fn_8016CEB0.
// size: 0x34
struct Unk80036D14 {
    // MON_DATA_SPECIES
    /* 0x00 */ u16 _00;
    // MON_DATA_FORM
    /* 0x02 */ u16 _02;
    // Whether the Pokemon is shiny
    /* 0x04 */ bool _04;
    // Whether MON_DATA_GENDER is not 0
    /* 0x05 */ u8 _05;
    // Whether MON_DATA_HP is 0
    /* 0x06 */ bool _06;
    // Set by fn_80036CEC; fn_80036D3C then returns this entry instead of the previous one
    /* 0x07 */ bool _07;
    // MON_DATA_POKEBALL
    /* 0x08 */ u8 _08;
    // MON_DATA_FRIENDSHIP
    /* 0x09 */ u8 _09;
    // MON_DATA_STATUS
    /* 0x0A */ u16 _0A;
    // MON_DATA_PERSONALITY
    /* 0x0C */ u32 _0C;
    // BATTLECTX_SELECTED_PARTY_SLOT
    /* 0x10 */ u8 _10;
    // MON_DATA_ABILITY
    /* 0x11 */ u8 _11;
    // MON_DATA_NICKNAME
    /* 0x12 */ u16 _12[16];

    Unk80036D14();
};

// An entry of the table at 0x96C of an Unk80035CB0.
// size: 0x1C
struct Unk8000EC58 {
    /* 0x00 */ u8 _00;
    /* 0x01 */ u8 _01;
    /* 0x02 */ u8 _02;
    /* 0x03 */ u8 _03;
    /* 0x04 */ u16 _04;
    /* 0x06 */ u16 _06;
    /* 0x08 */ u16 _08;
    /* 0x0A */ u8 _unk0A[0x2];
    /* 0x0C */ u32 _0c[2];
    /* 0x14 */ u16 _14;
    /* 0x16 */ u16 _16;
    /* 0x18 */ u16 _18;
    /* 0x1A */ u8 _unk1A[0x2];
};

// An entry of the array at 0x2C of an Unk80035CB0Sub, indexed by fn_8002267C.
// size: 0x38
struct Unk8002267C {
    // 0xFF when the entry is unused
    /* 0x00 */ u8 _00;
    /* 0x01 */ u8 _01;
    /* 0x02 */ u16 _02;
    /* 0x04 */ u16 _04;
    /* 0x06 */ u16 _06;
    /* 0x08 */ u8 _08;
    /* 0x09 */ u8 _09;
    /* 0x0A */ u8 _0A;
    /* 0x0B */ u8 _0B;
    // Indexed by _08 - 1
    /* 0x0C */ u16 _0C[4];
    /* 0x14 */ u8 _14;
    /* 0x15 */ u8 _15;
    /* 0x16 */ u8 _16;
    /* 0x17 */ u8 _17;
    /* 0x18 */ u8 _18;
    /* 0x19 */ u8 _19;
    /* 0x1A */ u8 _1A;
    /* 0x1B */ u8 _1B;
    /* 0x1C */ u16 _1C;
    /* 0x1E */ u16 _1E;
    /* 0x20 */ int _20;
    /* 0x24 */ u8 _unk24[0x4];
    /* 0x28 */ u16 _28;
    /* 0x2A */ u16 _2A;
    /* 0x2C */ u8 _unk2C[0x8];
    /* 0x34 */ u16 _34;
    /* 0x36 */ u8 _36;
    /* 0x37 */ u8 _37;
};

// size: 0x10C
struct Unk80035CB0Sub {
    /* 0x00 */ u8 _unk00[0x2];
    // Move number (the wazaNo of a debug message of 8000ADC0)
    /* 0x02 */ u16 _02;
    /* 0x04 */ u8 _04;
    // Battler that acts (the actClient of the same message)
    /* 0x05 */ u8 _05;
    /* 0x06 */ u8 _06;
    /* 0x07 */ u8 _unk07;
    // Offset of a text, see fn_80036068
    /* 0x08 */ u16 _08;
    /* 0x0A */ u16 _0A;
    /* 0x0C */ u16 _0C;
    /* 0x0E */ u8 _unk0E[0x2];
    /* 0x10 */ int _10;
    /* 0x14 */ u8 _unk14[0x4];
    // Offsets of two texts, see fn_80035FB4
    /* 0x18 */ u16 _18;
    /* 0x1A */ u16 _1A;
    /* 0x1C */ u32 _1C;
    /* 0x20 */ u8 _unk20[0x4];
    /* 0x24 */ u8 _24;
    // Number of used entries of the table at 0x96C of the Unk80035CB0
    /* 0x25 */ u8 _25;
    /* 0x26 */ u8 _26;
    /* 0x27 */ u8 _27;
    /* 0x28 */ u8 _unk28[0x4];
    /* 0x2C */ Unk8002267C _2c[4];
};

// size: 0x974
struct Unk80035CB0 {
    /* 0x000 */ u32 _00;
    /* 0x004 */ u32 _04;
    // TRUE for a double battle
    /* 0x008 */ u32 _08;
    // 3 for a two against two battle, 2 for the others
    /* 0x00C */ u32 _0C;
    /* 0x010 */ u32 _10;
    /* 0x014 */ u32 _14;
    /* 0x018 */ u32 _18[4];
    /* 0x028 */ u8 _unk28[0x4];
    /* 0x02C */ u32 _2C;
    /* 0x030 */ u16 _30[0x80];
    /* 0x130 */ u16 _130[2][0x80];
    /* 0x330 */ u8 _330;
    /* 0x331 */ u8 _unk331[0x3];
    /* 0x334 */ u32 mFlags;
    /* 0x338 */ u8 _unk338[0x8];
    // The Pokemon on the field
    /* 0x340 */ Unk80036D14 _340[4];
    // The Pokemon that those of _340 replaced
    /* 0x410 */ Unk80036D14 _410[4];
    /* 0x4E0 */ Unk8000EC58 _4e0[32];
    /* 0x860 */ Unk80035CB0Sub _860;
    // Address of _4e0
    /* 0x96C */ Unk8000EC58 *_96c;
    // Address of _860
    /* 0x970 */ Unk80035CB0Sub *_970;

    Unk80035CB0();
    ~Unk80035CB0();
};

extern Unk80035CB0 *lbl_8063EA68;

Unk80035CB0 *fn_80035D58();
Unk80035CB0 *fn_80035D9C();
void fn_80035DA4(Unk80035CB0 *arg0);
int fn_80035E38(const Unk80035CB0 *arg0);
void fn_80035E40(Unk80035CB0 *arg0, u32 arg1);
u32 fn_80035E48(const Unk80035CB0 *arg0);
void fn_80035E50(Unk80035CB0 *arg0, u32 arg1);
int fn_80035E58(const Unk80035CB0 *arg0);
void fn_80035E60(Unk80035CB0 *arg0, u32 arg1);
int fn_80035E68(const Unk80035CB0 *arg0);
void fn_80035E70(Unk80035CB0 *arg0, u32 arg1);
u32 fn_80035E78(const Unk80035CB0 *arg0);
void fn_80035E80(Unk80035CB0 *arg0, u32 arg1);
u32 fn_80035E88(const Unk80035CB0 *arg0);
void fn_80035E90(Unk80035CB0 *arg0, u32 arg1);
void fn_80035E98(Unk80035CB0 *arg0, u32 arg1);
u32 fn_80035EA0(const Unk80035CB0 *arg0);
int fn_80035EA8(const Unk80035CB0 *arg0);
void fn_80035EB4(Unk80035CB0 *arg0, s32 arg1);
int fn_80035EC0(const Unk80035CB0 *arg0);
void fn_80035ECC(Unk80035CB0 *arg0, s32 arg1);
int fn_80035ED8(const Unk80035CB0 *arg0);
void fn_80035EE4(Unk80035CB0 *arg0, s32 arg1);
int fn_80035EF0(const Unk80035CB0 *arg0);
int fn_80035EFC(const Unk80035CB0 *arg0);
void fn_80035F08(Unk80035CB0 *arg0, s32 arg1);
int fn_80035F14(const Unk80035CB0 *arg0);
void fn_80035F20(Unk80035CB0 *arg0, s32 arg1);
int fn_80035F2C(const Unk80035CB0 *arg0);
void fn_80035F38(Unk80035CB0 *arg0, s32 arg1);
int fn_80035F44(const Unk80035CB0 *arg0);
int fn_80035F50(const Unk80035CB0 *arg0);
void fn_80035F5C(Unk80035CB0 *arg0, s32 arg1);
int fn_80035F68(const Unk80035CB0 *arg0);
void fn_80035F74(Unk80035CB0 *arg0, s32 arg1);
int fn_80035F80(const Unk80035CB0 *arg0);
int fn_80035F8C(const Unk80035CB0 *arg0);
BOOL fn_80035F98(const Unk80035CB0 *arg0);
const u16 *fn_80035FB4(Unk80035CB0 *arg0, s32 arg1);
const u16 *fn_80036068(Unk80035CB0 *arg0);
int fn_800360D0(const Unk80035CB0 *arg0);
s32 fn_8003611C(const Unk80035CB0 *arg0, s32 arg1, s32 arg2);
void fn_80036308(Unk80035CB0 *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 fn_80036418(const Unk80035CB0 *arg0, s32 arg1, s32 arg2);
void fn_800364BC(Unk80035CB0 *arg0, s32 arg1, s32 arg2, s32 arg3);
int fn_80036554(const Unk80035CB0 *arg0, int arg1, int arg2, int arg3);
s32 fn_80036844(const Unk80035CB0 *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 fn_8003684C(s32 arg0, GSvec *arg1, GSvec *arg2);
u32 fn_8003698C(const Unk80035CB0 *arg0, s32 arg1);
void fn_800369C4(Unk80035CB0 *arg0, s32 arg1, u32 arg2);
void fn_800369F4(Unk80035CB0 *arg0, s32 arg1, s32 arg2, s32 arg3);
void fn_80036B0C(Unk80035CB0 *arg0, s32 arg1, const Unk80036D14 *arg2);
void fn_80036CEC(Unk80035CB0 *arg0, s32 arg1);
const Unk80036D14 *fn_80036D14(const Unk80035CB0 *arg0, s32 arg1);
const Unk80036D14 *fn_80036D3C(const Unk80035CB0 *arg0, s32 arg1);
const Unk80036D14 *fn_80036D78(const Unk80035CB0 *arg0, s32 arg1);
BOOL fn_80036DA0(const Unk80035CB0 *arg0, s32 arg1);
u8 fn_80036E6C(const Unk80035CB0 *arg0, s32 arg1, u32 arg2);
u8 fn_80036E94(const Unk80035CB0 *arg0, s32 arg1, u32 arg2);
void fn_80036EBC(Unk80035CB0 *arg0);
int fn_80036F18(const Unk80035CB0 *arg0);
void fn_80036F20(Unk80035CB0 *arg0, s32 arg1);
void fn_80036F28(Unk80035CB0 *arg0, u32 arg1, BOOL arg2);
BOOL fn_80036F50(const Unk80035CB0 *arg0, u32 arg1);
