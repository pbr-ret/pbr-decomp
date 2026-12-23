#pragma once

#include "ds/battle/battle_constants.hpp"
#include "ds/battle/battle_context.hpp"

#include <revolution/types.h>

// A message of the DS battle and its text.
// size: 0x100
struct Unk8016E394_004 {
    /* 0x00 */ BattleMessage _00;
    /* 0x24 */ u16 _24[0x6E];
};

// size: 0x104
struct Unk8016E394 {
    /* 0x000 */ u8 _000;
    /* 0x001 */ u8 _001;
    /* 0x002 */ u8 _002;
    /* 0x003 */ u8 _003;
    /* 0x004 */ Unk8016E394_004 _004;
};

// The requests of the DS battle to the Wii controls, one per battler (see fn_8016E330).
// size: 0x88
class Unk8016E2B8 {
public:
    Unk8016E2B8();
    ~Unk8016E2B8();
    s32 fn_8016E6B0();

    // TODO Inferred: fn_8016C980 only matches when it reads the request through an inline function
    s32 get_10(u8 battler) const {
        return _10[battler];
    }

    /* 0x00 */ u32 _00[MAX_BATTLERS];
    /* 0x10 */ s32 _10[MAX_BATTLERS];
    /* 0x20 */ s32 _20[MAX_BATTLERS];
    /* 0x30 */ void *_30[MAX_BATTLERS];
    /* 0x40 */ s32 _40[MAX_BATTLERS];
    /* 0x50 */ s32 _50[MAX_BATTLERS];
    /* 0x60 */ Unk8016E394 *_60[MAX_BATTLERS];
    /* 0x70 */ u16 *_70; // A fifth buffer, which unit 8016A25C copies the text of a message to
    /* 0x74 */ u8 _74[MAX_BATTLERS];
    /* 0x78 */ u8 _78[MAX_BATTLERS];
    /* 0x7C */ u8 _7C[MAX_BATTLERS];
    /* 0x80 */ u8 _80[MAX_BATTLERS];
    /* 0x84 */ u8 _unk84[0x4];
};

/* lbl_8063F1C8 */ extern Unk8016E2B8 *lbl_8063F1C8;

void fn_8016E2B8(void *arg0);
s32 fn_8016E66C();

extern "C" {
void fn_8016E2E4(u32 value);
s32 fn_8016E430(u8 i);
void fn_8016E444(s32 i);
void fn_8016E458(s32 i);
}
