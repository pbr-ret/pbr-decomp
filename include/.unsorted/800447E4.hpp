#pragma once

#include ".unsorted/80050324.hpp"
#include "gs/GScolor.hpp"

#include <revolution.h>

// A message drawn at a position, one of the 8 of Unk8063EAA8 that the scripts set with fn_80030BA0.
// size: 0xE8
class Unk80044A04 {
public:
    /* 0x00 */ bool _00; // drawn
    /* 0x01 */ bool _01; // drawn with fn_8025009C instead of fn_80250134
    /* 0x04 */ u32 _04;  // message id
    /* 0x08 */ f32 _08;  // x
    /* 0x0C */ f32 _0c;  // y
    /* 0x10 */ u32 _10;  // color
    /* 0x14 */ s16 _14;
    /* 0x16 */ s16 _16;
    /* 0x18 */ u32 _18;
    /* 0x1C */ eftseq::AnimNode<f32> _1c[3];
    /* 0x88 */ u8 _unk88[0x60];

    Unk80044A04();

    void fn_80044A8C(u32 message, bool arg1);
    void fn_80044A98(const char *text);
    void fn_80044A9C(s32 id, const void *value);
    void fn_80044AA8(f32 deltaTime);
    void fn_80044AAC();

    void setPosition(f32 x, f32 y) {
        _08 = x;
        _0c = y;
    }
};

// A text with colors of its own, one of the 8 of Unk8063EAA8 that the scripts set with fn_80030320.
// size: 0xF0
class Unk80044B64 {
public:
    /* 0x00 */ bool _00; // drawn
    /* 0x01 */ u8 _01;   // see fn_80250654
    /* 0x04 */ u32 _04;  // message id
    /* 0x08 */ f32 _08;  // x
    /* 0x0C */ f32 _0c;  // y
    /* 0x10 */ GScolor<u8> _10;
    /* 0x14 */ GScolor<u8> _14;
    /* 0x18 */ GScolor<u8> _18;
    /* 0x1C */ u32 _1c;                      // only the low byte is used
    /* 0x20 */ u32 _20;                      // flags for fn_80250420
    /* 0x24 */ eftseq::AnimNode<f32> _24[3]; // the first two move _08 and _0c
    /* 0x90 */ u16 _90[48];                  // text of the message

    Unk80044B64();

    void fn_80044C20(u32 message);
    void fn_80044C8C(s32 id, const void *value);
    void fn_80044C98(s32 arg0);
    s32 fn_80044CD0();
    void fn_80044D14(f32 x, f32 y, f32 duration, u32 easing);
    void fn_80044D94(f32 deltaTime);
    void fn_80044DF4();
};

// size: 0xEC0
class Unk8063EAA8 {
public:
    /* 0x000 */ Unk80044B64 _000[8];
    /* 0x780 */ Unk80044A04 _780[8];

    Unk8063EAA8();

    void fn_80044908(f32 deltaTime);
    void fn_80044990();

    Unk80044B64 *get_000(s32 index) {
        if (index < 0 || index >= 8) {
            return NULL;
        }
        return &_000[index];
    }

    Unk80044A04 *get_780(s32 index) {
        if (index < 0 || index >= 8) {
            return NULL;
        }
        return &_780[index];
    }
};

void fn_800447E4();
Unk8063EAA8 *fn_80044848();
