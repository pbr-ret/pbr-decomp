#pragma once

#include ".unsorted/8038F424.hpp"

// TODO The game data tables. fn_80008814 opens each one when its file is read, and fn_80008260 closes it.
// The destructor was probably implicit in the original, but splits.txt has its code at the start of 8038F424, so it is
// defined there.
// size: 0x84
struct Unk8063CE34 {
    /* 0x00 */ Unk80390F10 _00;
    /* 0x04 */ Unk803906B0 _04;
    /* 0x08 */ Unk8038F600 _08;
    /* 0x0C */ Unk8038FAD8 itemData;
    /* 0x10 */ Unk80391620 speciesData;
    /* 0x14 */ Unk80392030 _14;
    /* 0x18 */ Unk803928CC moveData;
    /* 0x1C */ Unk803922F4 expData;
    /* 0x20 */ Unk80390120 _20;
    /* 0x24 */ Unk803903F4 _24;
    /* 0x28 */ Unk80395B78 _28;
    /* 0x2C */ Unk80394F8C _2c;
    /* 0x30 */ Unk8039581C _30;
    /* 0x34 */ Unk803909C0 _34;
    /* 0x38 */ Unk80396138 _38;
    /* 0x3C */ Unk803913E8 _3c;
    /* 0x40 */ Unk8038F8A0 _40;
    /* 0x44 */ Unk80396430 _44;
    /* 0x48 */ Unk803925B4 levelUpMoveData;
    /* 0x4C */ Unk803967C0 _4c;
    /* 0x50 */ Unk80396A94 _50;
    /* 0x54 */ Unk80396EA0 _54;
    /* 0x58 */ Unk80397348 _58;
    /* 0x5C */ Unk80397670 _5c;
    /* 0x60 */ Unk80397C0C _60;
    /* 0x64 */ Unk80398374 _64;
    /* 0x68 */ Unk803986B0 _68;
    /* 0x6C */ Unk803989A0 _6c;
    /* 0x70 */ Unk80398CF8 _70;
    /* 0x74 */ Unk803992B8 _74;
    /* 0x78 */ Unk803995AC _78;
    /* 0x7C */ Unk803999EC _7c;
    /* 0x80 */ Unk80399CA8 _80;

    ~Unk8063CE34();
};

/* 0x8063CE34 */ extern Unk8063CE34 lbl_8063CE34;

// TODO Name; stores in each row of _30 the length of its range
void fn_8038F1CC(Unk8063CE34 *tables);
