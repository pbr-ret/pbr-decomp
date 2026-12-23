#pragma once

// Readers of the game data tables, one class per table. The size of each row structure is the one its class compares
// with DataTableHeader::rowSize when it opens a table.

#include <revolution/types.h>

// size: 0x8
struct DataTableKey {
    /* 0x0 */ const u8 *name; // a 16-bit key, which the entries are sorted by, then the name as a string
    /* 0x4 */ u32 rowIndex;
};

// The start of a data table. In a file, the pointers are offsets from the start of the table until it is opened.
// size: 0x30
struct DataTableHeader {
    /* 0x00 */ u32 rowCount;
    /* 0x04 */ u32 rowSize;
    /* 0x08 */ const u8 *names;
    /* 0x0C */ u32 namesSize;
    /* 0x10 */ void *rows;
    /* 0x14 */ u32 rowsSize;
    /* 0x18 */ u32 *relocations; // offsets of the pointers outside this header
    /* 0x1C */ u32 relocationCount;
    /* 0x20 */ DataTableKey *keys;
    /* 0x24 */ u8 _unk24[0x8];
    /* 0x2C */ u16 refCount;
    /* 0x2E */ u16 relocated;
};

// size: 0x4
struct Unk8038F838 {
    /* 0x0 */ u32 _00;
};

// TODO Rows of the data file 0x007B0200, read by fn_80008814 into lbl_8063CE34._08.
// size: 0x4
class Unk8038F600 {
private:
    /* 0x0 */ DataTableHeader *mData;

public:
    Unk8038F600(DataTableHeader *data = NULL);
    ~Unk8038F600();

    s32 fn_8038F6A0(DataTableHeader *data);
    u16 fn_8038F804();
    Unk8038F838 *fn_8038F838(s32 rowIndex);
    u32 fn_8038F86C(s32 rowIndex);
};

// size: 0xC
struct Unk8038F940 {
    /* 0x0 */ u8 _unk0[0xC];
};

// TODO Rows of the data file 0x12330200, read by fn_80008814 into lbl_8063CE34._40.
// size: 0x4
class Unk8038F8A0 {
private:
    /* 0x0 */ DataTableHeader *mData;

public:
    Unk8038F8A0(DataTableHeader *data = NULL);
    ~Unk8038F8A0();

    s32 fn_8038F940(DataTableHeader *data);
    u16 fn_8038FAA4();
};

// size: 0x28
struct Unk8038FD10 {
    /* 0x00 */ u16 price;
    /* 0x02 */ u16 _02;
    /* 0x04 */ u8 _unk4[0x4];
    /* 0x08 */ u8 holdEffect;
    /* 0x09 */ u8 effectParam;
    /* 0x0A */ u8 pluckEffect;
    /* 0x0B */ u8 flingEffect;
    /* 0x0C */ u8 flingPower;
    /* 0x0D */ u8 naturalGiftPower;
    /* 0x0E */ u16 naturalGiftType : 5;
    /* 0x0E */ u16 preventToss : 1;
    /* 0x0E */ u16 canRegister : 1;
    /* 0x0E */ u16 fieldPocket : 4;
    /* 0x0E */ u16 battlePocket : 5;
    /* 0x10 */ u8 fieldUseFunc;
    /* 0x11 */ u8 battleUseCategory;
    /* 0x12 */ u8 partyUse;
    /* 0x13 */ u8 _13;
    /* 0x14 */ u8 partyUseParamBytes[0x14];
};

// TODO Rows of the data file 0x007C0200, read by fn_80008814 into lbl_8063CE34.itemData.
// size: 0x4
class Unk8038FAD8 {
private:
    /* 0x0 */ DataTableHeader *mData;

public:
    Unk8038FAD8(DataTableHeader *data = NULL);
    ~Unk8038FAD8();

    s32 fn_8038FB78(DataTableHeader *data);
    u16 fn_8038FCDC();
    Unk8038FD10 *fn_8038FD10(s32 rowIndex);
    u16 fn_8038FD44(s32 rowIndex);
    u8 fn_8038FD78(s32 rowIndex);
    u8 fn_8038FDAC(s32 rowIndex);
    u8 fn_8038FDE0(s32 rowIndex);
    u8 fn_8038FE14(s32 rowIndex);
    u8 fn_8038FE48(s32 rowIndex);
    u8 fn_8038FE7C(s32 rowIndex);
    u32 fn_8038FEB0(s32 rowIndex);
    u32 fn_8038FEE8(s32 rowIndex);
    u32 fn_8038FF20(s32 rowIndex);
    u32 fn_8038FF58(s32 rowIndex);
    u32 fn_8038FF90(s32 rowIndex);
    u8 fn_8038FFC8(s32 rowIndex);
    u8 fn_8038FFFC(s32 rowIndex);
    u8 fn_80390030(s32 rowIndex);
    u8 fn_80390064(s32 rowIndex);
    u8 fn_80390098(s32 rowIndex, u32 index);
    u16 fn_803900EC(s32 rowIndex);
};

// size: 0x4
struct Unk80390358 {
    /* 0x0 */ u16 _00;
    /* 0x2 */ u16 _02;
};

// TODO Rows of the data file 0x00830200, read by fn_80008814 into lbl_8063CE34._20.
// size: 0x4
class Unk80390120 {
private:
    /* 0x0 */ DataTableHeader *mData;

public:
    Unk80390120(DataTableHeader *data = NULL);
    ~Unk80390120();

    s32 fn_803901C0(DataTableHeader *data);
    u16 fn_80390324();
    Unk80390358 *fn_80390358(s32 rowIndex);
    u16 fn_8039038C(s32 rowIndex);
    u16 fn_803903C0(s32 rowIndex);
};

// size: 0x12
struct Unk8039062C {
    /* 0x00 */ u8 _00[0x12];
};

// TODO Rows of the data file 0x007E0200, read by fn_80008814 into lbl_8063CE34._24.
// size: 0x4
class Unk803903F4 {
private:
    /* 0x0 */ DataTableHeader *mData;

public:
    Unk803903F4(DataTableHeader *data = NULL);
    ~Unk803903F4();

    s32 fn_80390494(DataTableHeader *data);
    u16 fn_803905F8();
    Unk8039062C *fn_8039062C(s32 rowIndex);
    u8 fn_80390660(s32 rowIndex, u32 index);
};

// size: 0x8
struct Unk803908E8 {
    /* 0x0 */ u8 _unk0[0x4];
    /* 0x4 */ u16 _04;
    /* 0x4 */ u32 _04_16 : 15;
    /* 0x4 */ u32 _04_31 : 1;
};

// TODO Rows of the data file 0x007D0200, read by fn_80008814 into lbl_8063CE34._04.
// size: 0x4
class Unk803906B0 {
private:
    /* 0x0 */ DataTableHeader *mData;

public:
    Unk803906B0(DataTableHeader *data = NULL);
    ~Unk803906B0();

    s32 fn_80390750(DataTableHeader *data);
    u16 fn_803908B4();
    Unk803908E8 *fn_803908E8(s32 rowIndex);
    u16 fn_8039091C(s32 rowIndex);
    u16 fn_80390950(s32 rowIndex);
    u32 fn_80390988(s32 rowIndex);
};

// size: 0x76
struct Unk80390BF8 {
    /* 0x00 */ u16 _00;
    /* 0x02 */ u16 _02[0x34];
    /* 0x6A */ u8 _6a;
    /* 0x6B */ u8 _6b;
    /* 0x6C */ u8 _6c;
    /* 0x6D */ u8 _6d;
    /* 0x6E */ u8 _6e;
    /* 0x6F */ u8 _6f;
    /* 0x70 */ u8 _70;
    /* 0x71 */ u8 _71;
    /* 0x72 */ u8 _72;
    /* 0x73 */ u8 _73;
    /* 0x74 */ u8 _74;
    /* 0x75 */ u8 _unk75[0x1];
};

// TODO Rows of the data file 0x0BB70200, read by fn_80008814 into lbl_8063CE34._34.
// size: 0x4
class Unk803909C0 {
private:
    /* 0x0 */ DataTableHeader *mData;

public:
    Unk803909C0(DataTableHeader *data = NULL);
    ~Unk803909C0();

    s32 fn_80390A60(DataTableHeader *data);
    u16 fn_80390BC4();
    Unk80390BF8 *fn_80390BF8(s32 rowIndex);
    u32 fn_80390C2C();
    u16 fn_80390C48(s32 rowIndex);
    u8 fn_80390C7C(s32 rowIndex);
    u8 fn_80390CB0(s32 rowIndex);
    u8 fn_80390CE4(s32 rowIndex);
    u8 fn_80390D18(s32 rowIndex);
    u8 fn_80390D4C(s32 rowIndex);
    u8 fn_80390D80(s32 rowIndex);
    u8 fn_80390DB4(s32 rowIndex);
    u8 fn_80390DE8(s32 rowIndex);
    u8 fn_80390E1C(s32 rowIndex);
    u8 fn_80390E50(s32 rowIndex);
    u16 fn_80390E84(s32 rowIndex, u32 index);
    u8 fn_80390EDC(s32 rowIndex);
};

// size: 0x48
struct Unk80391148 {
    /* 0x00 */ u32 _00_0 : 3;
    /* 0x00 */ u32 _00_3 : 2;
    /* 0x00 */ u32 _00_5 : 1;
    /* 0x00 */ u32 _00_6 : 26;
    /* 0x04 */ u32 _04;
    /* 0x08 */ u32 _08;
    /* 0x0C */ u32 _0c;
    /* 0x10 */ f32 _10;
    /* 0x14 */ u16 _14;
    /* 0x16 */ u8 _unk16[0x2];
    /* 0x18 */ u8 _18;
    /* 0x19 */ u8 _19[0x19];
    /* 0x32 */ u8 _32[0x16];
};

// TODO Rows of the data file 0x00800200, read by fn_80008814 into lbl_8063CE34._00.
// size: 0x4
class Unk80390F10 {
private:
    /* 0x0 */ DataTableHeader *mData;

public:
    Unk80390F10(DataTableHeader *data = NULL);
    ~Unk80390F10();

    s32 fn_80390FB0(DataTableHeader *data);
    u16 fn_80391114();
    Unk80391148 *fn_80391148(s32 rowIndex);
    u32 fn_8039117C();
    u16 fn_80391198(s32 rowIndex);
    u8 fn_803911CC(s32 rowIndex);
    u32 fn_80391200(s32 rowIndex);
    u8 fn_80391238(s32 rowIndex);
    u8 fn_80391270(s32 rowIndex, u32 index);
    u8 fn_803912C4(s32 rowIndex, u32 index);
    u32 fn_80391318(s32 rowIndex);
    u32 fn_8039134C(s32 rowIndex);
    u32 fn_80391380(s32 rowIndex);
    f32 fn_803913B4(s32 rowIndex);
};

// size: 0x14
struct Unk80391488 {
    /* 0x00 */ u8 _unk0[0x14];
};

// TODO Rows of the data file 0x11C00200, read by fn_80008814 into lbl_8063CE34._3c.
// size: 0x4
class Unk803913E8 {
private:
    /* 0x0 */ DataTableHeader *mData;

public:
    Unk803913E8(DataTableHeader *data = NULL);
    ~Unk803913E8();

    s32 fn_80391488(DataTableHeader *data);
    u16 fn_803915EC();
};

// size: 0x34
struct Unk80391858 {
    /* 0x00 */ u32 tmLearnsetMasks[4];
    /* 0x10 */ u16 wildHeldItems[2];
    /* 0x14 */ u8 _unk14[0x2];
    /* 0x16 */ u16 weight;
    /* 0x18 */ u16 _18;
    /* 0x1A */ u16 _1a;
    /* 0x1C */ u16 _1c;
    /* 0x1E */ u8 baseHP;
    /* 0x1F */ u8 baseAttack;
    /* 0x20 */ u8 baseDefense;
    /* 0x21 */ u8 baseSpeed;
    /* 0x22 */ u8 baseSpAttack;
    /* 0x23 */ u8 baseSpDefense;
    /* 0x24 */ u8 types[2];
    /* 0x26 */ u8 catchRate;
    /* 0x27 */ u8 baseExpReward;
    /* 0x28 */ u16 hpYield : 2;
    /* 0x28 */ u16 attackYield : 2;
    /* 0x28 */ u16 defenseYield : 2;
    /* 0x28 */ u16 speedYield : 2;
    /* 0x28 */ u16 spAttackYield : 2;
    /* 0x28 */ u16 spDefenseYield : 2;
    /* 0x28 */ u16 _28_12 : 4;
    /* 0x2A */ u8 genderRatio;
    /* 0x2B */ u8 hatchCycles;
    /* 0x2C */ u8 baseFriendship;
    /* 0x2D */ u8 expRate;
    /* 0x2E */ u8 eggGroups[2];
    /* 0x30 */ u8 abilities[2];
    /* 0x32 */ u8 greatMarshFleeRate;
    /* 0x33 */ u8 bodyColor : 7;
    /* 0x33 */ u8 flipSprite : 1;
};

// TODO Rows of the data file 0x00810200, read by fn_80008814 into lbl_8063CE34.speciesData.
// size: 0x4
class Unk80391620 {
private:
    /* 0x0 */ DataTableHeader *mData;

public:
    Unk80391620(DataTableHeader *data = NULL);
    ~Unk80391620();

    s32 fn_803916C0(DataTableHeader *data);
    u16 fn_80391824();
    Unk80391858 *fn_80391858(s32 rowIndex);
    u8 fn_8039188C(s32 rowIndex);
    u8 fn_803918C0(s32 rowIndex);
    u8 fn_803918F4(s32 rowIndex);
    u8 fn_80391928(s32 rowIndex);
    u8 fn_8039195C(s32 rowIndex);
    u8 fn_80391990(s32 rowIndex);
    u8 fn_803919C4(s32 rowIndex);
    u8 fn_803919F8(s32 rowIndex);
    u8 fn_80391A2C(s32 rowIndex);
    u8 fn_80391A60(s32 rowIndex);
    u32 fn_80391A94(s32 rowIndex);
    u32 fn_80391ACC(s32 rowIndex);
    u32 fn_80391B04(s32 rowIndex);
    u32 fn_80391B3C(s32 rowIndex);
    u32 fn_80391B74(s32 rowIndex);
    u32 fn_80391BAC(s32 rowIndex);
    u16 fn_80391BE4(s32 rowIndex);
    u16 fn_80391C18(s32 rowIndex);
    u8 fn_80391C4C(s32 rowIndex);
    u8 fn_80391C80(s32 rowIndex);
    u8 fn_80391CB4(s32 rowIndex);
    u8 fn_80391CE8(s32 rowIndex);
    u8 fn_80391D1C(s32 rowIndex);
    u8 fn_80391D50(s32 rowIndex);
    u8 fn_80391D84(s32 rowIndex);
    u8 fn_80391DB8(s32 rowIndex);
    u16 fn_80391DEC(s32 rowIndex);
    u8 fn_80391E20(s32 rowIndex);
    u32 fn_80391E54(s32 rowIndex);
    u32 fn_80391E8C(s32 rowIndex);
    u32 fn_80391EC4(s32 rowIndex);
    u32 fn_80391EF8(s32 rowIndex);
    u32 fn_80391F2C(s32 rowIndex);
    u32 fn_80391F60(s32 rowIndex);
    u16 fn_80391F94(s32 rowIndex);
    u16 fn_80391FC8(s32 rowIndex);
    u16 fn_80391FFC(s32 rowIndex);
};

// size: 0x6
struct Unk8039229C {
    /* 0x0 */ u8 _unk0[0x4];
    /* 0x4 */ u16 _04;
};

// size: 0x2A
struct Unk80392268 {
    /* 0x00 */ Unk8039229C _00[7];
};

// TODO Rows of the data file 0x00820200, read by fn_80008814 into lbl_8063CE34._14.
// size: 0x4
class Unk80392030 {
private:
    /* 0x0 */ DataTableHeader *mData;

public:
    Unk80392030(DataTableHeader *data = NULL);
    ~Unk80392030();

    s32 fn_803920D0(DataTableHeader *data);
    u16 fn_80392234();
    Unk80392268 *fn_80392268(s32 rowIndex);
    u16 fn_8039229C(s32 rowIndex, u32 index);
};

// size: 0x194
struct Unk8039252C {
    /* 0x000 */ u32 exp[0x65];
};

// TODO Rows of the data file 0x007F0200, read by fn_80008814 into lbl_8063CE34.expData.
// size: 0x4
class Unk803922F4 {
private:
    /* 0x0 */ DataTableHeader *mData;

public:
    Unk803922F4(DataTableHeader *data = NULL);
    ~Unk803922F4();

    s32 fn_80392394(DataTableHeader *data);
    u16 fn_803924F8();
    Unk8039252C *fn_8039252C(s32 rowIndex);
    u32 fn_80392560(s32 rowIndex, u32 index);
};

// size: 0x4
struct Unk80392820 {
    /* 0x0 */ u16 move;
    /* 0x2 */ u8 level;
    /* 0x3 */ u8 _unk3[0x1];
};

// size: 0x50
struct Unk803927EC {
    /* 0x00 */ Unk80392820 moves[0x14];
};

// TODO Rows of the data file 0x12A90200, read by fn_80008814 into lbl_8063CE34.levelUpMoveData.
// size: 0x4
class Unk803925B4 {
private:
    /* 0x0 */ DataTableHeader *mData;

public:
    Unk803925B4(DataTableHeader *data = NULL);
    ~Unk803925B4();

    s32 fn_80392654(DataTableHeader *data);
    u16 fn_803927B8();
    Unk803927EC *fn_803927EC(s32 rowIndex);
    u8 fn_80392820(s32 rowIndex, u32 index);
    u16 fn_80392878(s32 rowIndex, u32 index);
};

// size: 0x18
struct Unk80392B04 {
    /* 0x00 */ u16 effect;
    /* 0x02 */ u16 range;
    /* 0x04 */ u8 _unk4[0x4];
    /* 0x08 */ u16 _08;
    /* 0x0A */ u16 _0a;
    /* 0x0C */ u16 _0c;
    /* 0x0E */ u8 moveClass;
    /* 0x0F */ u8 power;
    /* 0x10 */ u8 type;
    /* 0x11 */ u8 accuracy;
    /* 0x12 */ u8 pp;
    /* 0x13 */ u8 effectChance;
    /* 0x14 */ u8 priority;
    /* 0x15 */ u8 flags;
    /* 0x16 */ u8 _16;
    /* 0x17 */ u8 _unk17[0x1];
};

// TODO Rows of the data file 0x00840200, read by fn_80008814 into lbl_8063CE34.moveData.
// size: 0x4
class Unk803928CC {
private:
    /* 0x0 */ DataTableHeader *mData;

public:
    Unk803928CC(DataTableHeader *data = NULL);
    ~Unk803928CC();

    s32 fn_8039296C(DataTableHeader *data);
    u16 fn_80392AD0();
    Unk80392B04 *fn_80392B04(s32 rowIndex);
    u16 fn_80392B38(s32 rowIndex);
    u8 fn_80392B6C(s32 rowIndex);
    u8 fn_80392BA0(s32 rowIndex);
    u8 fn_80392BD4(s32 rowIndex);
    u8 fn_80392C08(s32 rowIndex);
    u8 fn_80392C3C(s32 rowIndex);
    u8 fn_80392C70(s32 rowIndex);
    u16 fn_80392CA4(s32 rowIndex);
    u8 fn_80392CD8(s32 rowIndex);
    u8 fn_80392D0C(s32 rowIndex);
    u16 fn_80392D40(s32 rowIndex);
    u16 fn_80392D74(s32 rowIndex);
    u16 fn_80392DA8(s32 rowIndex);
    u8 fn_80392DDC(s32 rowIndex);
};

// size: 0x8
struct Unk80392FB4 {
    /* 0x0 */ s16 _00;
    /* 0x2 */ s16 _02;
    /* 0x4 */ u8 _04;
    /* 0x5 */ u8 _unk5[0x1];
    /* 0x6 */ u8 _06;
    /* 0x7 */ u8 _unk7[0x1];
};

// TODO Rows of lbl_8044EA30, created in lbl_8063E954 by fn_8000ADC0.
// size: 0x4
class Unk80392E10 {
private:
    /* 0x0 */ DataTableHeader *mData;

public:
    Unk80392E10(DataTableHeader *data = NULL);

    s32 fn_80392E50(DataTableHeader *data);
    Unk80392FB4 *fn_80392FB4(s32 rowIndex);
    s16 fn_80392FE8(s32 rowIndex);
    s16 fn_8039301C(s32 rowIndex);
    u8 fn_80393050(s32 rowIndex);
    u8 fn_80393084(s32 rowIndex);
};

// size: 0x1
struct Unk803930F8 {
    /* 0x0 */ u8 _unk0[0x1];
};

// TODO Rows of lbl_8044E9B8, created in lbl_8063E950 by fn_8000ADC0.
// size: 0x4
class Unk803930B8 {
private:
    /* 0x0 */ DataTableHeader *mData;

public:
    Unk803930B8(DataTableHeader *data = NULL);

    s32 fn_803930F8(DataTableHeader *data);
};

// size: 0x38
struct Unk80393400 {
    /* 0x00 */ f32 _00;
    /* 0x04 */ f32 _04;
    /* 0x08 */ f32 _08;
    /* 0x0C */ f32 _0c;
    /* 0x10 */ f32 _10;
    /* 0x14 */ f32 _14;
    /* 0x18 */ f32 _18;
    /* 0x1C */ f32 _1c;
    /* 0x20 */ f32 _20;
    /* 0x24 */ f32 _24;
    /* 0x28 */ f32 _28;
    /* 0x2C */ f32 _2c;
    /* 0x30 */ f32 _30;
    /* 0x34 */ u8 _34;
    /* 0x35 */ u8 _35;
    /* 0x36 */ u8 _unk36[0x2];
};

// TODO Rows of lbl_80458D98, created in lbl_8063E958 by fn_8000ADC0.
// size: 0x4
class Unk8039325C {
private:
    /* 0x0 */ DataTableHeader *mData;

public:
    Unk8039325C(DataTableHeader *data = NULL);

    s32 fn_8039329C(DataTableHeader *data);
    Unk80393400 *fn_80393400(s32 rowIndex);
    u8 fn_80393434(s32 rowIndex);
    f32 fn_80393468(s32 rowIndex);
    f32 fn_8039349C(s32 rowIndex);
    u8 fn_803934D0(s32 rowIndex);
    f32 fn_80393504(s32 rowIndex);
    f32 fn_80393538(s32 rowIndex);
    f32 fn_8039356C(s32 rowIndex);
    f32 fn_803935A0(s32 rowIndex);
    f32 fn_803935D4(s32 rowIndex);
    f32 fn_80393608(s32 rowIndex);
    f32 fn_8039363C(s32 rowIndex);
    f32 fn_80393670(s32 rowIndex);
    f32 fn_803936A4(s32 rowIndex);
    f32 fn_803936D8(s32 rowIndex);
    f32 fn_8039370C(s32 rowIndex);
};

// size: 0x46
struct Unk803938E4 {
    /* 0x00 */ s16 _00;
    /* 0x02 */ s16 _02[4];
    /* 0x0A */ s16 _0a[4];
    /* 0x12 */ s16 _12[4];
    /* 0x1A */ s16 _1a[4];
    /* 0x22 */ s16 _22[4];
    /* 0x2A */ u8 _2a;
    /* 0x2B */ u8 _2b;
    /* 0x2C */ u8 _2c;
    /* 0x2D */ u8 _2d;
    /* 0x2E */ u8 _2e[4];
    /* 0x32 */ u8 _32;
    /* 0x33 */ u8 _33[4];
    /* 0x37 */ u8 _37;
    /* 0x38 */ u8 _38[4];
    /* 0x3C */ u8 _3c;
    /* 0x3D */ u8 _3d[4];
    /* 0x41 */ u8 _41;
    /* 0x42 */ u8 _42[4];
};

// TODO Rows of lbl_80458EE0, created in lbl_8063E988 by fn_80024A34.
// size: 0x4
class Unk80393740 {
private:
    /* 0x0 */ DataTableHeader *mData;

public:
    Unk80393740(DataTableHeader *data = NULL);

    s32 fn_80393780(DataTableHeader *data);
    Unk803938E4 *fn_803938E4(s32 rowIndex);
    u8 fn_80393918(s32 rowIndex);
    s16 fn_8039394C(s32 rowIndex);
    u8 fn_80393980(s32 rowIndex);
    u8 fn_803939B4(s32 rowIndex);
    s16 fn_803939E8(s32 rowIndex, u32 index);
    u8 fn_80393A40(s32 rowIndex);
    u8 fn_80393A74(s32 rowIndex, u32 index);
    s16 fn_80393AC8(s32 rowIndex, u32 index);
    u8 fn_80393B20(s32 rowIndex);
    u8 fn_80393B54(s32 rowIndex, u32 index);
    s16 fn_80393BA8(s32 rowIndex, u32 index);
    u8 fn_80393C00(s32 rowIndex);
    u8 fn_80393C34(s32 rowIndex, u32 index);
    s16 fn_80393C88(s32 rowIndex, u32 index);
    u8 fn_80393CE0(s32 rowIndex);
    u8 fn_80393D14(s32 rowIndex, u32 index);
    s16 fn_80393D68(s32 rowIndex, u32 index);
    u8 fn_80393DC0(s32 rowIndex);
    u8 fn_80393DF4(s32 rowIndex, u32 index);
};

// size: 0x14
struct Unk80393FEC {
    /* 0x00 */ s16 _00[5];
    /* 0x0A */ s16 _0a[5];
};

// TODO Rows of lbl_80463858, created in lbl_8063E98C by fn_80024BCC.
// size: 0x4
class Unk80393E48 {
private:
    /* 0x0 */ DataTableHeader *mData;

public:
    Unk80393E48(DataTableHeader *data = NULL);

    s32 fn_80393E88(DataTableHeader *data);
    Unk80393FEC *fn_80393FEC(s32 rowIndex);
    s16 fn_80394020(s32 rowIndex, u32 index);
    s16 fn_80394074(s32 rowIndex, u32 index);
};

// size: 0x14
struct Unk80394270 {
    /* 0x00 */ s16 _00[5];
    /* 0x0A */ s16 _0a[5];
};

// TODO Rows of lbl_80465F20, created in lbl_8063E990 by fn_80024BCC.
// size: 0x4
class Unk803940CC {
private:
    /* 0x0 */ DataTableHeader *mData;

public:
    Unk803940CC(DataTableHeader *data = NULL);

    s32 fn_8039410C(DataTableHeader *data);
    Unk80394270 *fn_80394270(s32 rowIndex);
    s16 fn_803942A4(s32 rowIndex, u32 index);
    s16 fn_803942F8(s32 rowIndex, u32 index);
};

// size: 0x14
struct Unk803944F4 {
    /* 0x00 */ s16 _00[5];
    /* 0x0A */ s16 _0a[5];
};

// TODO Rows of lbl_804685E8, created in lbl_8063E994 by fn_80024BCC.
// size: 0x4
class Unk80394350 {
private:
    /* 0x0 */ DataTableHeader *mData;

public:
    Unk80394350(DataTableHeader *data = NULL);

    s32 fn_80394390(DataTableHeader *data);
    Unk803944F4 *fn_803944F4(s32 rowIndex);
    s16 fn_80394528(s32 rowIndex, u32 index);
    s16 fn_8039457C(s32 rowIndex, u32 index);
};

// size: 0x14
struct Unk80394778 {
    /* 0x00 */ s16 _00[5];
    /* 0x0A */ s16 _0a[5];
};

// TODO Rows of lbl_8046ACB0, created in lbl_8063E998 by fn_80024BCC.
// size: 0x4
class Unk803945D4 {
private:
    /* 0x0 */ DataTableHeader *mData;

public:
    Unk803945D4(DataTableHeader *data = NULL);

    s32 fn_80394614(DataTableHeader *data);
    Unk80394778 *fn_80394778(s32 rowIndex);
    s16 fn_803947AC(s32 rowIndex, u32 index);
    s16 fn_80394800(s32 rowIndex, u32 index);
};

// size: 0x14
struct Unk803949FC {
    /* 0x00 */ s16 _00[5];
    /* 0x0A */ s16 _0a[5];
};

// TODO Rows of lbl_8046D378, created in lbl_8063E99C by fn_80024BCC.
// size: 0x4
class Unk80394858 {
private:
    /* 0x0 */ DataTableHeader *mData;

public:
    Unk80394858(DataTableHeader *data = NULL);

    s32 fn_80394898(DataTableHeader *data);
    Unk803949FC *fn_803949FC(s32 rowIndex);
    s16 fn_80394A30(s32 rowIndex, u32 index);
    s16 fn_80394A84(s32 rowIndex, u32 index);
};

// size: 0x14
struct Unk80394C80 {
    /* 0x00 */ s16 _00[5];
    /* 0x0A */ s16 _0a[5];
};

// TODO Rows of lbl_8046FA40, created in lbl_8063E9A0 by fn_80024D80.
// size: 0x4
class Unk80394ADC {
private:
    /* 0x0 */ DataTableHeader *mData;

public:
    Unk80394ADC(DataTableHeader *data = NULL);

    s32 fn_80394B1C(DataTableHeader *data);
    Unk80394C80 *fn_80394C80(s32 rowIndex);
    s16 fn_80394CB4(s32 rowIndex, u32 index);
    s16 fn_80394D08(s32 rowIndex, u32 index);
};

// size: 0xA
struct Unk80394F04 {
    /* 0x0 */ s16 _00[5];
};

// TODO Rows of lbl_80471F00, created in lbl_8063E984 by fn_80024924.
// size: 0x4
class Unk80394D60 {
private:
    /* 0x0 */ DataTableHeader *mData;

public:
    Unk80394D60(DataTableHeader *data = NULL);

    s32 fn_80394DA0(DataTableHeader *data);
    Unk80394F04 *fn_80394F04(s32 rowIndex);
    s16 fn_80394F38(s32 rowIndex, u32 index);
};

// size: 0x3C
struct Unk803951C4 {
    /* 0x00 */ u32 _00;
    /* 0x04 */ u32 _04;
    /* 0x08 */ u32 _08;
    /* 0x0C */ u32 _0c;
    /* 0x10 */ u32 _10;
    /* 0x14 */ u32 _14;
    /* 0x18 */ u32 _18;
    /* 0x1C */ u32 _1c;
    /* 0x20 */ u32 _20;
    /* 0x24 */ u32 _24;
    /* 0x28 */ u16 _28;
    /* 0x2A */ u16 _2a;
    /* 0x2C */ u16 _2c;
    /* 0x2E */ u8 _2e_0 : 4;
    /* 0x2E */ u8 _2e_4 : 4;
    /* 0x2F */ u8 _2f_0 : 3;
    /* 0x2F */ u8 _2f_3 : 3;
    /* 0x2F */ u8 _2f_6 : 2;
    /* 0x30 */ u8 _30_0 : 3;
    /* 0x30 */ u8 _30_3 : 3;
    /* 0x30 */ u8 _30_6 : 2;
    /* 0x31 */ u8 _31_0 : 3;
    /* 0x31 */ u8 _31_3 : 1;
    /* 0x31 */ u8 _31_4 : 1;
    /* 0x31 */ u8 _31_5 : 3;
    /* 0x32 */ u8 _32_0 : 5;
    /* 0x32 */ u8 _32_5 : 1;
    /* 0x32 */ u8 _32_6 : 2;
    /* 0x33 */ u8 _33_0 : 5;
    /* 0x33 */ u8 _33_5 : 3;
    /* 0x34 */ u8 _34_0 : 5;
    /* 0x34 */ u8 _34_5 : 3;
    /* 0x35 */ u8 _35_0 : 5;
    /* 0x35 */ u8 _35_5 : 3;
    /* 0x36 */ u8 _36_0 : 5;
    /* 0x36 */ u8 _36_5 : 3;
    /* 0x37 */ u8 _37_0 : 5;
    /* 0x37 */ u8 _37_5 : 3;
    /* 0x38 */ u8 _38_0 : 5;
    /* 0x38 */ u8 _38_5 : 3;
    /* 0x39 */ u8 _unk39[0x3];
};

// TODO Rows of the data file 0x00860200, read by fn_80008814 into lbl_8063CE34._2c.
// size: 0x4
class Unk80394F8C {
private:
    /* 0x0 */ DataTableHeader *mData;

public:
    Unk80394F8C(DataTableHeader *data = NULL);
    ~Unk80394F8C();

    s32 fn_8039502C(DataTableHeader *data);
    u16 fn_80395190();
    Unk803951C4 *fn_803951C4(s32 rowIndex);
    u8 fn_803951F8(s32 rowIndex);
    u8 fn_80395230(s32 rowIndex);
    u8 fn_80395268(s32 rowIndex);
    u8 fn_803952A0(s32 rowIndex);
    u8 fn_803952D8(s32 rowIndex);
    u8 fn_80395310(s32 rowIndex);
    u8 fn_80395348(s32 rowIndex);
    u8 fn_80395380(s32 rowIndex);
    u8 fn_803953B8(s32 rowIndex);
    u8 fn_803953F0(s32 rowIndex);
    u32 fn_80395428(s32 rowIndex);
    u32 fn_8039545C(s32 rowIndex);
    u8 fn_80395490(s32 rowIndex);
    u32 fn_803954C8(s32 rowIndex);
    u32 fn_803954FC(s32 rowIndex);
    u8 fn_80395530(s32 rowIndex);
    u32 fn_80395568(s32 rowIndex);
    u32 fn_8039559C(s32 rowIndex);
    u8 fn_803955D0(s32 rowIndex);
    u32 fn_80395608(s32 rowIndex);
    u32 fn_8039563C(s32 rowIndex);
    u8 fn_80395670(s32 rowIndex);
    u32 fn_803956A8(s32 rowIndex);
    u32 fn_803956DC(s32 rowIndex);
    u8 fn_80395710(s32 rowIndex);
    u8 fn_80395748(s32 rowIndex);
    u16 fn_80395780(s32 rowIndex);
    u16 fn_803957B4(s32 rowIndex);
    u16 fn_803957E8(s32 rowIndex);
};

// size: 0x6
struct Unk80395A54 {
    /* 0x0 */ u16 _00;
    /* 0x2 */ u16 _02;
    /* 0x4 */ u16 _04;
};

// TODO Rows of the data file 0x00870200, read by fn_80008814 into lbl_8063CE34._30.
// size: 0x4
class Unk8039581C {
private:
    /* 0x0 */ DataTableHeader *mData;

public:
    Unk8039581C(DataTableHeader *data = NULL);
    ~Unk8039581C();

    s32 fn_803958BC(DataTableHeader *data);
    u16 fn_80395A20();
    Unk80395A54 *fn_80395A54(s32 rowIndex);
    u32 fn_80395A88();
    u16 fn_80395AA4(s32 rowIndex);
    u16 fn_80395AD8(s32 rowIndex);
    u16 fn_80395B0C(s32 rowIndex);
    void fn_80395B40(s32 rowIndex, u16 value);
};

// size: 0x54
struct Unk80395DB0 {
    /* 0x00 */ u32 _00_0 : 1;
    /* 0x00 */ u32 _00_1 : 3;
    /* 0x00 */ u32 _00_4 : 28;
    /* 0x04 */ u32 _04;
    /* 0x08 */ u32 _08;
    /* 0x0C */ u32 _0c;
    /* 0x10 */ u32 _10;
    /* 0x14 */ u8 _14[0x14];
    /* 0x28 */ u8 _28[4];
    /* 0x2C */ u8 _2c[8];
    /* 0x34 */ u8 _34[0x14];
    /* 0x48 */ u8 _48[4];
    /* 0x4C */ u8 _4c[8];
};

// TODO Rows of the data file 0x00850200, read by fn_80008814 into lbl_8063CE34._28.
// size: 0x4
class Unk80395B78 {
private:
    /* 0x0 */ DataTableHeader *mData;

public:
    Unk80395B78(DataTableHeader *data = NULL);
    ~Unk80395B78();

    s32 fn_80395C18(DataTableHeader *data);
    u16 fn_80395D7C();
    Unk80395DB0 *fn_80395DB0(s32 rowIndex);
    u32 fn_80395DE4();
    u32 fn_80395E00(s32 rowIndex);
    u32 fn_80395E38(s32 rowIndex);
    u32 fn_80395E70(s32 rowIndex);
    u32 fn_80395EA4(s32 rowIndex);
    u32 fn_80395ED8(s32 rowIndex);
    u32 fn_80395F0C(s32 rowIndex);
    u8 fn_80395F40(s32 rowIndex, u32 index);
    u8 fn_80395F94(s32 rowIndex, u32 index);
    u8 fn_80395FE8(s32 rowIndex, u32 index);
    u8 fn_8039603C(s32 rowIndex, u32 index);
    u8 fn_80396090(s32 rowIndex, u32 index);
    u8 fn_803960E4(s32 rowIndex, u32 index);
};

// size: 0xE
struct Unk80396370 {
    /* 0x0 */ u16 _00;
    /* 0x2 */ u16 _02[6];
};

// TODO Rows of the data file 0x11830200, read by fn_80008814 into lbl_8063CE34._38.
// size: 0x4
class Unk80396138 {
private:
    /* 0x0 */ DataTableHeader *mData;

public:
    Unk80396138(DataTableHeader *data = NULL);
    ~Unk80396138();

    s32 fn_803961D8(DataTableHeader *data);
    u16 fn_8039633C();
    Unk80396370 *fn_80396370(s32 rowIndex);
    u16 fn_803963A4(s32 rowIndex);
    u16 fn_803963D8(s32 rowIndex, u32 index);
};

// size: 0xC
struct Unk80396668 {
    /* 0x0 */ u32 _00;
    /* 0x4 */ u32 _04;
    /* 0x8 */ u8 _08;
    /* 0x9 */ u8 _09;
    /* 0xA */ u8 _unka[0x2];
};

// TODO Rows of the data file 0x12880200, read by fn_80008814 into lbl_8063CE34._44.
// size: 0x4
class Unk80396430 {
private:
    /* 0x0 */ DataTableHeader *mData;

public:
    Unk80396430(DataTableHeader *data = NULL);
    ~Unk80396430();

    s32 fn_803964D0(DataTableHeader *data);
    u16 fn_80396634();
    Unk80396668 *fn_80396668(s32 rowIndex);
    u32 fn_8039669C();
    u8 fn_803966B8(s32 rowIndex);
    u32 fn_803966EC(s32 rowIndex);
    u32 fn_80396720(s32 rowIndex);
    void fn_80396754(s32 rowIndex, u32 value);
    u8 fn_8039678C(s32 rowIndex);
};

// size: 0xC
struct Unk803969F8 {
    /* 0x0 */ u8 _unk0[0x4];
    /* 0x4 */ u16 _04;
    /* 0x6 */ u16 _06;
    /* 0x8 */ u8 _unk8[0x4];
};

// TODO Rows of the data file 0x16410200, read by fn_80008814 into lbl_8063CE34._4c.
// size: 0x4
class Unk803967C0 {
private:
    /* 0x0 */ DataTableHeader *mData;

public:
    Unk803967C0(DataTableHeader *data = NULL);
    ~Unk803967C0();

    s32 fn_80396860(DataTableHeader *data);
    u16 fn_803969C4();
    Unk803969F8 *fn_803969F8(s32 rowIndex);
    u16 fn_80396A2C(s32 rowIndex);
    u16 fn_80396A60(s32 rowIndex);
};

// size: 0x20
struct Unk80396CCC {
    /* 0x00 */ u32 _00;
    /* 0x04 */ u32 _04;
    /* 0x08 */ u32 _08;
    /* 0x0C */ u32 _0c;
    /* 0x10 */ u32 _10;
    /* 0x14 */ u32 _14;
    /* 0x18 */ u32 _18;
    /* 0x1C */ u32 _1c;
};

// TODO Rows of the data file 0x1B070200, read by fn_80008814 into lbl_8063CE34._50.
// size: 0x4
class Unk80396A94 {
private:
    /* 0x0 */ DataTableHeader *mData;

public:
    Unk80396A94(DataTableHeader *data = NULL);
    ~Unk80396A94();

    s32 fn_80396B34(DataTableHeader *data);
    u16 fn_80396C98();
    Unk80396CCC *fn_80396CCC(s32 rowIndex);
    u32 fn_80396D00(s32 rowIndex);
    u32 fn_80396D34(s32 rowIndex);
    u32 fn_80396D68(s32 rowIndex);
    u32 fn_80396D9C(s32 rowIndex);
    u32 fn_80396DD0(s32 rowIndex);
    u32 fn_80396E04(s32 rowIndex);
    u32 fn_80396E38(s32 rowIndex);
    u32 fn_80396E6C(s32 rowIndex);
};

// size: 0x2C
struct Unk803970D8 {
    /* 0x00 */ u32 _00;
    /* 0x04 */ u32 _04;
    /* 0x08 */ u32 _08;
    /* 0x0C */ u32 _0c;
    /* 0x10 */ u32 _10;
    /* 0x14 */ u32 _14;
    /* 0x18 */ u32 _18;
    /* 0x1C */ f32 _1c;
    /* 0x20 */ f32 _20;
    /* 0x24 */ u32 _24;
    /* 0x28 */ u8 _28;
    /* 0x29 */ u8 _unk29[0x3];
};

// TODO Rows of the data file 0x1BF50200, read by fn_80008814 into lbl_8063CE34._54.
// size: 0x4
class Unk80396EA0 {
private:
    /* 0x0 */ DataTableHeader *mData;

public:
    Unk80396EA0(DataTableHeader *data = NULL);
    ~Unk80396EA0();

    s32 fn_80396F40(DataTableHeader *data);
    u16 fn_803970A4();
    Unk803970D8 *fn_803970D8(s32 rowIndex);
    u32 fn_8039710C(s32 rowIndex);
    u32 fn_80397140(s32 rowIndex);
    u32 fn_80397174(s32 rowIndex);
    u32 fn_803971A8(s32 rowIndex);
    u32 fn_803971DC(s32 rowIndex);
    u32 fn_80397210(s32 rowIndex);
    u32 fn_80397244(s32 rowIndex);
    u8 fn_80397278(s32 rowIndex);
    f32 fn_803972AC(s32 rowIndex);
    f32 fn_803972E0(s32 rowIndex);
    u32 fn_80397314(s32 rowIndex);
};

// size: 0x6
struct Unk80397580 {
    /* 0x0 */ u16 _00;
    /* 0x2 */ u8 _02[3];
    /* 0x5 */ u8 _05;
};

// TODO Rows of the data file 0x1CE50200, read by fn_80008814 into lbl_8063CE34._58.
// size: 0x4
class Unk80397348 {
private:
    /* 0x0 */ DataTableHeader *mData;

public:
    Unk80397348(DataTableHeader *data = NULL);
    ~Unk80397348();

    s32 fn_803973E8(DataTableHeader *data);
    u16 fn_8039754C();
    Unk80397580 *fn_80397580(s32 rowIndex);
    u16 fn_803975B4(s32 rowIndex);
    u8 fn_803975E8(s32 rowIndex, u32 index);
    u8 fn_8039763C(s32 rowIndex);
};

// size: 0xE
struct Unk803978A8 {
    /* 0x0 */ u16 _00;
    /* 0x2 */ u16 _02;
    /* 0x4 */ u16 _04;
    /* 0x6 */ u16 _06;
    /* 0x8 */ u16 _08;
    /* 0xA */ u16 _0a;
    /* 0xC */ u16 _0c_0 : 1;
    /* 0xC */ u16 _0c_1 : 1;
    /* 0xC */ u16 _0c_2 : 1;
    /* 0xC */ u16 _0c_3 : 1;
    /* 0xC */ u16 _0c_4 : 1;
    /* 0xC */ u16 _0c_5 : 1;
    /* 0xC */ u16 _0c_6 : 1;
    /* 0xC */ u16 _0c_7 : 2;
    /* 0xC */ u16 _0c_9 : 7;
};

// TODO Rows of the data file 0x1D5A0200, read by fn_80008814 into lbl_8063CE34._5c.
// size: 0x4
class Unk80397670 {
private:
    /* 0x0 */ DataTableHeader *mData;

public:
    Unk80397670(DataTableHeader *data = NULL);
    ~Unk80397670();

    s32 fn_80397710(DataTableHeader *data);
    u16 fn_80397874();
    Unk803978A8 *fn_803978A8(s32 rowIndex);
    u16 fn_803978DC(s32 rowIndex);
    u16 fn_80397910(s32 rowIndex);
    u16 fn_80397944(s32 rowIndex);
    u16 fn_80397978(s32 rowIndex);
    u16 fn_803979AC(s32 rowIndex);
    u16 fn_803979E0(s32 rowIndex);
    u32 fn_80397A14(s32 rowIndex);
    u32 fn_80397A4C(s32 rowIndex);
    u32 fn_80397A84(s32 rowIndex);
    u32 fn_80397ABC(s32 rowIndex);
    u32 fn_80397AF4(s32 rowIndex);
    u32 fn_80397B2C(s32 rowIndex);
    u32 fn_80397B64(s32 rowIndex);
    u32 fn_80397B9C(s32 rowIndex);
    u32 fn_80397BD4(s32 rowIndex);
};

// size: 0x10
struct Unk803980D0 {
    /* 0x0 */ u32 _00;
    /* 0x4 */ u32 _04;
    /* 0x8 */ u32 _08;
    /* 0xC */ u8 _0c;
    /* 0xD */ u8 _unkd[0x3];
};

// size: 0x5C
struct Unk80397E44 {
    /* 0x00 */ Unk803980D0 _00[2];
    /* 0x20 */ u32 _20[4];
    /* 0x30 */ u16 _30;
    /* 0x32 */ u8 _unk32[0x4];
    /* 0x36 */ u16 _36[2];
    /* 0x3A */ u16 _3a;
    /* 0x3C */ u8 _unk3c[0xC];
    /* 0x48 */ u16 _48;
    /* 0x4A */ u8 _4a;
    /* 0x4B */ u8 _4b[2];
    /* 0x4D */ u8 _4d[2];
    /* 0x4F */ u8 _4f;
    /* 0x50 */ u8 _unk50[0x1];
    /* 0x51 */ u8 _51[3];
    /* 0x54 */ u8 _54;
    /* 0x55 */ u8 _55;
    /* 0x56 */ u8 _56;
    /* 0x57 */ u8 _57[2];
    /* 0x59 */ u8 _unk59[0x3];
};

// TODO Rows of the data file 0x1D9C0200, read by fn_80008814 into lbl_8063CE34._60.
// size: 0x4
class Unk80397C0C {
private:
    /* 0x0 */ DataTableHeader *mData;

public:
    Unk80397C0C(DataTableHeader *data = NULL);
    ~Unk80397C0C();

    s32 fn_80397CAC(DataTableHeader *data);
    u16 fn_80397E10();
    Unk80397E44 *fn_80397E44(s32 rowIndex);
    u16 fn_80397E78(s32 rowIndex);
    u8 fn_80397EAC(s32 rowIndex);
    u8 fn_80397EE0(s32 rowIndex, u32 index);
    u16 fn_80397F34(s32 rowIndex, u32 index);
    u8 fn_80397F8C(s32 rowIndex, u32 index);
    u8 fn_80397FE0(s32 rowIndex);
    u8 fn_80398014(s32 rowIndex, u32 index);
    u16 fn_80398068(s32 rowIndex);
    u8 fn_8039809C(s32 rowIndex);
    u8 fn_803980D0(s32 rowIndex, u32 index);
    u32 fn_80398128(s32 rowIndex, u32 index);
    u32 fn_8039817C(s32 rowIndex, u32 index);
    u32 fn_803981D4(s32 rowIndex, u32 index);
    u32 fn_8039822C(s32 rowIndex, u32 index);
    u8 fn_80398284(s32 rowIndex);
    u8 fn_803982B8(s32 rowIndex);
    u8 fn_803982EC(s32 rowIndex, u32 index);
    u16 fn_80398340(s32 rowIndex);
};

// size: 0x10
struct Unk803985AC {
    /* 0x0 */ u32 _00;
    /* 0x4 */ u32 _04;
    /* 0x8 */ u32 _08;
    /* 0xC */ u32 _0c;
};

// TODO Rows of the data file 0x1D9D0200, read by fn_80008814 into lbl_8063CE34._64.
// size: 0x4
class Unk80398374 {
private:
    /* 0x0 */ DataTableHeader *mData;

public:
    Unk80398374(DataTableHeader *data = NULL);
    ~Unk80398374();

    s32 fn_80398414(DataTableHeader *data);
    u16 fn_80398578();
    Unk803985AC *fn_803985AC(s32 rowIndex);
    u32 fn_803985E0(s32 rowIndex);
    u32 fn_80398614(s32 rowIndex);
    u32 fn_80398648(s32 rowIndex);
    u32 fn_8039867C(s32 rowIndex);
};

// size: 0x4
struct Unk803988E8 {
    /* 0x0 */ u16 _00;
    /* 0x2 */ u8 _02;
    /* 0x3 */ u8 _unk3[0x1];
};

// TODO Rows of the data file 0x1DAF0200, read by fn_80008814 into lbl_8063CE34._68.
// size: 0x4
class Unk803986B0 {
private:
    /* 0x0 */ DataTableHeader *mData;

public:
    Unk803986B0(DataTableHeader *data = NULL);
    ~Unk803986B0();

    s32 fn_80398750(DataTableHeader *data);
    u16 fn_803988B4();
    Unk803988E8 *fn_803988E8(s32 rowIndex);
    u32 fn_8039891C();
    u16 fn_80398938(s32 rowIndex);
    u8 fn_8039896C(s32 rowIndex);
};

// size: 0xC
struct Unk80398BD8 {
    /* 0x0 */ u16 _00;
    /* 0x2 */ u8 _unk2[0x2];
    /* 0x4 */ u16 _04;
    /* 0x6 */ u16 _06;
    /* 0x8 */ u16 _08;
    /* 0xA */ u8 _unka[0x2];
};

// TODO Rows of the data file 0x20A70200, read by fn_80008814 into lbl_8063CE34._6c.
// size: 0x4
class Unk803989A0 {
private:
    /* 0x0 */ DataTableHeader *mData;

public:
    Unk803989A0(DataTableHeader *data = NULL);
    ~Unk803989A0();

    s32 fn_80398A40(DataTableHeader *data);
    u16 fn_80398BA4();
    Unk80398BD8 *fn_80398BD8(s32 rowIndex);
    u32 fn_80398C0C();
    u16 fn_80398C28(s32 rowIndex);
    u16 fn_80398C5C(s32 rowIndex);
    u16 fn_80398C90(s32 rowIndex);
    u16 fn_80398CC4(s32 rowIndex);
};

// size: 0xBA
struct Unk80398F30 {
    /* 0x00 */ u16 _00;
    /* 0x02 */ u16 _02;
    /* 0x04 */ u8 _unk4[0x4];
    /* 0x08 */ u16 _08[0x10];
    /* 0x28 */ u16 _28[0x10];
    /* 0x48 */ u16 _48[0x10];
    /* 0x68 */ u16 _68[0x10];
    /* 0x88 */ u16 _88[0x10];
    /* 0xA8 */ u16 _a8[4];
    /* 0xB0 */ u16 _b0[4];
    /* 0xB8 */ u8 _b8;
    /* 0xB9 */ u8 _b9;
};

// TODO Rows of the data file 0x21150200, read by fn_80008814 into lbl_8063CE34._70.
// size: 0x4
class Unk80398CF8 {
private:
    /* 0x0 */ DataTableHeader *mData;

public:
    Unk80398CF8(DataTableHeader *data = NULL);
    ~Unk80398CF8();

    s32 fn_80398D98(DataTableHeader *data);
    u16 fn_80398EFC();
    Unk80398F30 *fn_80398F30(s32 rowIndex);
    u32 fn_80398F64();
    u16 fn_80398F80(s32 rowIndex);
    u8 fn_80398FB4(s32 rowIndex);
    u8 fn_80398FE8(s32 rowIndex);
    u16 fn_8039901C(s32 rowIndex);
    u16 fn_80399050(s32 rowIndex, u32 index);
    u16 fn_803990A8(s32 rowIndex, u32 index);
    u16 fn_80399100(s32 rowIndex, u32 index);
    u16 fn_80399158(s32 rowIndex, u32 index);
    u16 fn_803991B0(s32 rowIndex, u32 index);
    u16 fn_80399208(s32 rowIndex, u32 index);
    u16 fn_80399260(s32 rowIndex, u32 index);
};

// size: 0x2C
struct Unk803994F0 {
    /* 0x00 */ u16 _00[0x15];
    /* 0x2A */ u8 _2a;
    /* 0x2B */ u8 _unk2b[0x1];
};

// TODO Rows of the data file 0x215B0200, read by fn_80008814 into lbl_8063CE34._74.
// size: 0x4
class Unk803992B8 {
private:
    /* 0x0 */ DataTableHeader *mData;

public:
    Unk803992B8(DataTableHeader *data = NULL);
    ~Unk803992B8();

    s32 fn_80399358(DataTableHeader *data);
    u16 fn_803994BC();
    Unk803994F0 *fn_803994F0(s32 rowIndex);
    u16 fn_80399524(s32 rowIndex, u32 index);
    u8 fn_80399578(s32 rowIndex);
};

// size: 0x20
struct Unk803997E4 {
    /* 0x00 */ u32 _00;
    /* 0x04 */ u32 _04;
    /* 0x08 */ u32 _08;
    /* 0x0C */ u32 _0c;
    /* 0x10 */ u32 _10;
    /* 0x14 */ u32 _14;
    /* 0x18 */ f32 _18;
    /* 0x1C */ u8 _1c;
    /* 0x1D */ u8 _1d;
    /* 0x1E */ u8 _unk1e[0x2];
};

// TODO Rows of the data file 0x216E0200, read by fn_80008814 into lbl_8063CE34._78.
// size: 0x4
class Unk803995AC {
private:
    /* 0x0 */ DataTableHeader *mData;

public:
    Unk803995AC(DataTableHeader *data = NULL);
    ~Unk803995AC();

    s32 fn_8039964C(DataTableHeader *data);
    u16 fn_803997B0();
    Unk803997E4 *fn_803997E4(s32 rowIndex);
    u32 fn_80399818(s32 rowIndex);
    u32 fn_8039984C(s32 rowIndex);
    u32 fn_80399880(s32 rowIndex);
    u32 fn_803998B4(s32 rowIndex);
    u32 fn_803998E8(s32 rowIndex);
    u32 fn_8039991C(s32 rowIndex);
    u8 fn_80399950(s32 rowIndex);
    u8 fn_80399984(s32 rowIndex);
    f32 fn_803999B8(s32 rowIndex);
};

// size: 0xE
struct Unk80399C24 {
    /* 0x0 */ u8 _00[0xE];
};

// TODO Rows of the data file 0x23550200, read by fn_80008814 into lbl_8063CE34._7c.
// size: 0x4
class Unk803999EC {
private:
    /* 0x0 */ DataTableHeader *mData;

public:
    Unk803999EC(DataTableHeader *data = NULL);
    ~Unk803999EC();

    s32 fn_80399A8C(DataTableHeader *data);
    u16 fn_80399BF0();
    Unk80399C24 *fn_80399C24(s32 rowIndex);
    u8 fn_80399C58(s32 rowIndex, u32 index);
};

// size: 0xC
struct Unk80399F64 {
    /* 0x0 */ u32 _00;
    /* 0x4 */ u32 _04;
    /* 0x8 */ u32 _08;
};

// size: 0x1C
struct Unk80399EE0 {
    /* 0x00 */ Unk80399F64 _00[2];
    /* 0x18 */ u8 _18;
    /* 0x19 */ u8 _unk19[0x3];
};

// TODO Rows of the data file 0x27CD0200, read by fn_80008814 into lbl_8063CE34._80.
// size: 0x4
class Unk80399CA8 {
private:
    /* 0x0 */ DataTableHeader *mData;

public:
    Unk80399CA8(DataTableHeader *data = NULL);
    ~Unk80399CA8();

    s32 fn_80399D48(DataTableHeader *data);
    u16 fn_80399EAC();
    Unk80399EE0 *fn_80399EE0(s32 rowIndex);
    u32 fn_80399F14();
    u8 fn_80399F30(s32 rowIndex);
    u32 fn_80399F64(s32 rowIndex, u32 index);
    u32 fn_80399FB8(s32 rowIndex, u32 index);
    u32 fn_8039A010(s32 rowIndex, u32 index);
};
