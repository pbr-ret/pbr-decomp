#pragma once

#include "gs/GSmath.hpp"

#include <revolution/types.h>

class GSparticle;
class GSvolume;
struct Unk80036F88;

// A place on the field: a trainer and up to two pokemon.
// size: 0x44
struct Unk80044F28 {
    /* 0x00 */ s32 _00;             // index of the place
    /* 0x04 */ Unk80036F88 *_04;    // trainer
    /* 0x08 */ Unk80036F88 *_08[2]; // pokemon
    /* 0x10 */ bool _10;
    /* 0x11 */ bool _11[2];
    /* 0x14 */ GSvec _14;    // position of the trainer
    /* 0x20 */ GSvec _20[2]; // positions of the pokemon
    /* 0x38 */ f32 _38;      // yaw
    /* 0x3C */ u16 _3c;
    /* 0x3E */ u8 _3e;
    /* 0x3F */ bool _3f;    // in use
    /* 0x40 */ bool _40;    // _04 was created by fn_800450D8 or fn_80045174
    /* 0x41 */ bool _41[2]; // the same for _08 and fn_800452F8
    /* 0x43 */ u8 _43;

    Unk80044F28();

    // TODO Names
    void fn_80044F74();
    bool fn_80044FB0();
    // The number of pokemon
    s32 fn_80044FB8();
    void fn_80044FE4(s32 index, Unk80036F88 *trainer, Unk80036F88 *pokemon0, Unk80036F88 *pokemon1);
    void fn_80045010();
    void fn_8004506C();
    void fn_800450D8(s32 index, u16 trainer, s32 arg3, s8 arg4, u8 *parts);
    void fn_80045174(s32 index, s32 arg2);
    void fn_800452F8(s32 slot, u16 species, u8 arg3, u16 arg4, u8 arg5, u32 spotOffsets);
    void fn_8004539C(const GSvec *position);
    void fn_800453C0(const GSvec *position0, const GSvec *position1);
    void fn_80045404(GSvec *position);
    void fn_80045428(GSvec *position0, GSvec *position1);
    void fn_8004546C();
    void fn_800454C8();
};

// The field of a battle: its places, its model and its particles.
// size: 0x16C
struct Unk8063EAB8 {
    /* 0x000 */ s32 _000; // how the places are arranged, 0 to 2
    /* 0x004 */ Unk80036F88 *_004;
    /* 0x008 */ Unk80036F88 *_008; // model of the field
    /* 0x00C */ Unk80044F28 _00C[4];
    /* 0x11C */ u8 _11c;
    /* 0x11E */ u16 _11e; // number of places in use, 2 or 4
    /* 0x120 */ u16 _120;
    /* 0x124 */ s32 _124; // largest size class of the pokemon, at least 1
    /* 0x128 */ u8 _128;  // which particles _15c holds

    // Under the pokemon, one for each battler
    /* 0x12C */ GSparticle *_12c[4];
    /* 0x13C */ GSparticle *_13c[4];
    /* 0x14C */ GSparticle *_14c[4];
    /* 0x15C */ GSparticle *_15c[2];
    /* 0x164 */ GSparticle *_164;
    /* 0x168 */ s32 _168; // GSlensFlare handle

    Unk8063EAB8();
};

// TODO Names
void fn_80045550();
Unk8063EAB8 *fn_80045590();
void fn_800455F8(Unk8063EAB8 *arg0);
void fn_800456BC(Unk8063EAB8 *arg0);
void fn_80045728(Unk8063EAB8 *arg0, s32 index, Unk80036F88 *trainer, Unk80036F88 *pokemon0, Unk80036F88 *pokemon1);
void fn_8004577C(Unk8063EAB8 *arg0, s32 index, u16 arg2, s32 arg3, s32 arg4, u8 *arg5);
void fn_80045814(Unk8063EAB8 *arg0, s32 index, s32 arg2);
bool fn_80045838(const Unk8063EAB8 *arg0, s32 index);
// The last argument of these two is not used; the callers give 1
void fn_80045864(Unk8063EAB8 *arg0, s32 index, s32 arg2);
void fn_80045890(Unk8063EAB8 *arg0, s32 index, u16 species, u8 arg3, u16 arg4, u8 arg5, u32 spotOffsets);
bool fn_8004595C(const Unk8063EAB8 *arg0, s32 index);
void fn_800459C8(Unk8063EAB8 *arg0, s32 index, s32 arg2);
void fn_80045A30(Unk8063EAB8 *arg0, BOOL visible);
Unk80036F88 *fn_80045B00(const Unk8063EAB8 *arg0, s32 arg1, s32 arg2);
// Both give the position and the yaw of a place on the field, or return FALSE
BOOL fn_80045B88(Unk8063EAB8 *arg0, u32 index, GSvec *position, f32 *yaw);
BOOL fn_80045C18(Unk8063EAB8 *arg0, s32 index, GSvec *position, f32 *yaw, BOOL arg4);
void fn_80045CFC(Unk8063EAB8 *arg0, s32 arg1);
void fn_80046104(Unk8063EAB8 *arg0, u32 fsysId, u32 fileId);
void fn_800461B8(Unk8063EAB8 *arg0);
// Whether volume is one of the volumes of the field
BOOL fn_8004628C(Unk8063EAB8 *arg0, GSvolume *volume);
void fn_800463B4(Unk8063EAB8 *arg0);
void fn_80046458(Unk8063EAB8 *arg0);
void fn_800464B0(Unk8063EAB8 *arg0, u8 kind, s32 index);
void fn_80046860(Unk8063EAB8 *arg0);
void fn_80046928(Unk8063EAB8 *arg0, u8 kind, s32 index);
void fn_800469E4(Unk8063EAB8 *arg0);
void fn_80046C8C(Unk8063EAB8 *arg0, s32 index);
void fn_80046F00(Unk8063EAB8 *arg0, s32 index, BOOL arg2);
void fn_80046F9C(Unk8063EAB8 *arg0, BOOL arg1);
void fn_800470B4(Unk8063EAB8 *arg0, s32 arg1);
void fn_8004746C(Unk8063EAB8 *arg0);
BOOL fn_80047474(Unk8063EAB8 *arg0, u32 fsysId, u32 fileId, const GSvec *position);
void fn_800474F0(Unk8063EAB8 *arg0, bool enabled);
void fn_80047504(Unk8063EAB8 *arg0);
s32 fn_800475DC(Unk8063EAB8 *arg0, s32 arg1);
void fn_80047758(Unk8063EAB8 *arg0);
