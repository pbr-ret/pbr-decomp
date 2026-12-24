#pragma once

#include "ds/DSbridge.hpp"
#include "ds/battle/battle_context.hpp"

#include <revolution/types.h>

// The NARC archives of the DS game, read by the NARC functions of DSbridge.cpp. The slot 0 is never used.
// size: 0xA4
class Unk8016EFCC {
public:
    enum {
        SLOTS_MAX = 20
    };

    Unk8016EFCC();
    BOOL fn_8016EFD8(s32 narcId, const char *folder, const char *fileName);
    void *fn_8016F0F4(s32 narcId, s32 memberIndex, u32 *size);

private:
    /* 0x00 */ s32 mNarcIds[SLOTS_MAX];
    /* 0x50 */ void *mArchives[SLOTS_MAX];
    /* 0xA0 */ s32 mSlotCount;
};

extern Unk8016EFCC *lbl_8063F1D8;

// The commands of lbl_8063F1E8 (see fn_8016FA4C). Each one starts with its number.
// size: 0x4
struct Unk8063F1E8 {
    /* 0x0 */ u8 command;
    /* 0x1 */ u8 battler; // The turn in the command 1
    /* 0x2 */ u8 _unk2[0x2];
};

// size: 0x4
struct Unk8063F1E8_05 {
    /* 0x0 */ u8 command;
    /* 0x1 */ u8 battler; // Only in the command 0x19
    /* 0x2 */ u16 move;
};

// size: 0x8
struct Unk8063F1E8_07 {
    /* 0x0 */ u8 command;
    /* 0x1 */ u8 battler;
    /* 0x2 */ u16 textOffset; // Set to the index in lbl_8063F1F0 when the command is sent
    /* 0x4 */ s32 messageId;
};

// size: 0x8
struct Unk8063F1E8_0C {
    /* 0x0 */ u8 command;
    /* 0x1 */ u8 _01;
    /* 0x2 */ u16 target; // A battler or a value from 0x100
    /* 0x4 */ u8 _unk4[0x1];
    /* 0x5 */ u8 _05;
    /* 0x6 */ u8 _unk6[0x2];
};

// size: 0x8
struct Unk8063F1E8_0D {
    /* 0x0 */ u8 command;
    /* 0x1 */ u8 _unk1[0x7];
};

// size: 0x8
struct Unk8063F1E8_0E {
    /* 0x0 */ u8 command;
    /* 0x1 */ u8 battler;
    /* 0x2 */ u8 effect;
    /* 0x3 */ u8 _03;
    /* 0x4 */ u16 _04;
    /* 0x6 */ u8 _unk6[0x2];
};

// size: 0x8
struct Unk8063F1E8_10 {
    /* 0x0 */ u8 command;
    /* 0x1 */ u8 attacker;
    /* 0x2 */ u8 defender;
    /* 0x3 */ u8 _unk3[0x1];
    /* 0x4 */ u16 move;
    /* 0x6 */ u8 _unk6[0x2];
};

// size: 0x8
struct Unk8063F1E8_11 {
    /* 0x0 */ u8 command;
    /* 0x1 */ u8 battler;
    /* 0x2 */ u16 curHP;
    /* 0x4 */ u16 maxHP;
    /* 0x6 */ u16 damage;
};

// size: 0x4
struct Unk8063F1E8_16 {
    /* 0x0 */ u8 command;
    /* 0x1 */ u8 battler;
    /* 0x2 */ u8 form;
    /* 0x3 */ u8 _unk3[0x1];
};

// A Pokemon sent out (see Unk8048CDE8::pokemon), an element of the array of 32 at 0x8048D068.
// size: 0x3C
struct Unk8048D068 {
    /* 0x00 */ u8 _00; // 0: free, 1: added by fn_8016F594, 2: set by fn_8016D360
    /* 0x01 */ u8 battler;
    /* 0x02 */ u8 partySlot;
    /* 0x03 */ u8 isShiny;
    /* 0x04 */ u16 species;
    /* 0x06 */ u8 form;
    /* 0x07 */ u8 _07;
    /* 0x08 */ u32 personality;
    /* 0x0C */ u16 ability;
    /* 0x0E */ u8 friendship;
    /* 0x0F */ u8 _0F;
    /* 0x10 */ u32 status;
    /* 0x14 */ u16 curHP;
    /* 0x16 */ u16 pokeball;
    /* 0x18 */ u8 _18;
    /* 0x19 */ u8 _19;
    /* 0x1A */ u16 _1A;
    /* 0x1C */ u16 nickname[16];
};

void fn_8016F230();
void fn_8016F314();
void fn_8016F384();
u8 *fn_8016F3FC(u32 *size);
BattleMessage *fn_8016F40C(u32 *count);
void fn_8016F41C(BattleMessage *messages, s32 count);
BOOL fn_8016F594(const Unk8048D068 *pokemon);
const u16 *fn_8016F628(u16 offset);
Unk8048D068 *fn_8016F634(u32 battler);
Unk8048D068 *fn_8016F73C(u32 *size);
void fn_8016F870(Unk8048D068 *pokemon, s32 size);
void fn_8016FA30();
s32 fn_8016FA3C();
void fn_8016FA44(s32 turn);
void fn_8016FA4C(s32 command, Unk8048CDE8 *args);
void fn_801700D0(const u8 *command);
u32 fn_801700DC(s32 offset, u8 *dest);
BOOL fn_8017049C(const u8 *commands, u32 size);

extern Unk8048CDE8 lbl_8048CDE8;
extern Unk8048CE28 lbl_8048CE28;
