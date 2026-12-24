#pragma once

#include "ds/pokemon.hpp"

struct BattleMon;
struct Party;
struct Unk8011C974;
struct Unk8048D068;

// TODO Replaces the nicknames of Pokemon with texts of their species. _02 keeps the nicknames fn_8017C6D8 replaces, _92
// holds the last text of fn_8017C8FC.
// size: 0xBC
class Unk8017C604 {
public:
    Unk8017C604();

    BOOL fn_8017C648();
    void fn_8017C650(Unk8048D068 *arg0, s32 count);
    void fn_8017C6D8(Unk8011C974 *arg0);
    void fn_8017C7F0(s32 arg0, Party *party);
    void fn_8017C89C(s32 arg0, BattleMon *battleMon, s32 partySlot);
    u16 *fn_8017C8FC(s32 species);

private:
    /* 0x00 */ u8 _00;
    /* 0x01 */ u8 _unk1[0x1];
    /* 0x02 */ u16 _02[MAX_PARTY_SIZE][12];
    /* 0x92 */ u16 _92[16];
    /* 0xB2 */ u8 _unkB2[0x2];
    /* 0xB4 */ Party *_B4[2];
};

Unk8017C604 *fn_8017C588();
void fn_8017C590();
void fn_8017C5D0();
