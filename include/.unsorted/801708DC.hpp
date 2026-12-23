#pragma once

#include ".unsorted/80035CB0.hpp"

#include <revolution/types.h>

// A reader of the commands of a battle (see Unk8063F1E8). fn_80170EE8 groups them into the actions that the battle
// shows.
// size: 0x24
struct Unk80170EE8 {
    /* 0x00 */ u8 *_00;          // The commands
    /* 0x04 */ Unk8000EC58 *_04; // The entries of the current action, NULL when there are none
    /* 0x08 */ u32 _08;          // Size of the commands
    /* 0x0C */ u32 _0C;          // Offset of the next command
    /* 0x10 */ u32 _10;          // Flags for fn_8016D360, cleared by each call of fn_80170EE8
    /* 0x14 */ u32 _14;          // Flags kept between two calls of fn_80170EE8
    /* 0x18 */ u16 _18;          // Move of the last command 5 or 0x19
    /* 0x1A */ u8 _1A;
    /* 0x1B */ u8 _1B; // Turn of the last command 1, plus 1
    /* 0x1C */ u8 _1C; // Battler of the last command 3
    /* 0x1D */ u8 _1D;
    /* 0x1E */ u8 _1E; // Number of entries of _04
    /* 0x1F */ u8 _1F;
    /* 0x20 */ u8 _20; // Battler of the last command 0x14
    /* 0x21 */ u8 _21; // Index in _2c of the Unk80035CB0Sub that is filled
    /* 0x22 */ u8 _22; // Battler of the last command 0x18
    /* 0x23 */ u8 _unk23[0x1];
};

// TODO Runs functions of the script of a floor (see fn_800252EC) and keeps the archive that it loads for them.
// size: 0x18
class Unk801763E4 {
public:
    Unk801763E4();
    ~Unk801763E4();

    BOOL fn_801764BC(u32 fsysId);
    BOOL fn_80176508();
    void fn_801765D0(BOOL wait);
    void fn_80176770(u32 arg0, u32 arg1, u32 arg2, u32 arg3, BOOL wait);
    s32 fn_801767CC(const char *name, u32 arg1, u32 arg2, u32 arg3, u32 arg4, BOOL wait);
    void fn_801768AC();

private:
    bool hasFsys() const {
        return _04 != 0;
    }

    /* 0x00 */ bool _00; // An archive is loaded
    /* 0x04 */ u32 _04;  // Id of this archive
    /* 0x08 */ s32 _08;  // Id of the last script thread
    /* 0x0C */ u32 _0C[3];
};

// TODO Starts the script functions that show the battle, and waits for them when asked to.
// size: 0x8
class Unk80176B1C {
public:
    Unk80176B1C();
    ~Unk80176B1C();

    s32 fn_80176920(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
    void fn_801769A0(s32 thread);
    void fn_80176A10(s32 arg0, s32 arg1);
    void fn_80176B14(u8 arg0);
    void fn_80176BC8();
    void fn_80176C04();
    s32 fn_80176C84(s32 arg0, s32 arg1, BOOL wait);
    s32 fn_80176CEC(s32 arg0, s32 arg1, s32 arg2, BOOL wait);
    s32 fn_80176D58(s32 arg0, s32 arg1, s32 arg2, BOOL wait);
    s32 fn_80176DC4(s32 arg0, BOOL wait);
    s32 fn_80176E2C(s32 arg0, BOOL wait);

private:
    /* 0x0 */ s32 _0; // Id of the script thread that fn_80176A10 starts, 0 when there is none
    /* 0x4 */ u8 _4;
    /* 0x5 */ u8 _5; // Arguments of this thread
    /* 0x6 */ u8 _6;
    /* 0x7 */ u8 _unk7[0x1];
};

BOOL fn_801708DC(u32 move);
BOOL fn_80170958(u32 move);
u8 *fn_80170998(u8 *command);
s32 fn_801709B4(Unk80170EE8 *state, Unk8000EC58 *entry, BOOL arg2);
u8 fn_80170AC0(Unk80170EE8 *state, Unk8000EC58 *entry, u8 index);
u8 *fn_80170B0C(u8 *command, Unk80170EE8 *state, u32 type, BOOL arg3);
s32 fn_80170B48(u8 *command, const Unk80170EE8 *state, u32 type);
BOOL fn_80170B98(s32 messageId, s32 firstId);
BOOL fn_80170BF0(s32 messageId);
u8 fn_80170C38(const u8 *command);
u8 *fn_80170CC4(u8 *command, Unk8000EC58 *entry, Unk80170EE8 *state);
u8 *fn_80170D14(u8 *command, Unk8000EC58 *entry, Unk80170EE8 *state);
u8 *fn_80170D68(u8 *command, Unk8000EC58 *entry, Unk80170EE8 *state, BOOL arg3, BOOL arg4);
u8 *fn_80170DB8(u8 *command, Unk8000EC58 *entry, Unk80170EE8 *state);
u8 *fn_80170DF8(u8 *command, Unk8002267C *target, Unk80170EE8 *state, u8 type);
u8 *fn_80170E98(u8 *command, Unk8002267C *target, Unk80170EE8 *state);
int fn_80170EE8(Unk80170EE8 *state, Unk80035CB0 *battle);
BOOL fn_80171194(Unk80035CB0Sub *action, Unk80170EE8 *state);
void fn_80171A98(Unk80035CB0Sub *action, Unk80170EE8 *state);
s32 fn_801727B0(Unk8002267C *target, Unk80035CB0Sub *action, Unk80170EE8 *state);
void fn_80173ACC(Unk80035CB0Sub *action, Unk80170EE8 *state);
void fn_80173E24(Unk80035CB0Sub *action, Unk80170EE8 *state);
u8 fn_801740E0(Unk80035CB0Sub *action, Unk80170EE8 *state, u8 index);
void fn_80174530(Unk80035CB0Sub *action, Unk80170EE8 *state);
u8 fn_80174640(Unk80035CB0Sub *action, Unk80170EE8 *state, u8 index, s32 *count);
u8 fn_80174688(Unk80035CB0Sub *action, Unk80170EE8 *state, u8 index, s32 *count);
u8 fn_801747A8(Unk80035CB0Sub *action, Unk80170EE8 *state, u8 index, s32 *count);
s32 fn_80174D88(s32 messageId);
s32 fn_80174DDC(u32 effect);
u16 fn_80174E30(u32 arg0);
s32 fn_80174E74(u8 *command);
s32 fn_80174EF0(Unk80035CB0Sub *action, Unk80170EE8 *state, s32 arg2);
s32 fn_80175194(Unk80035CB0Sub *action, Unk80170EE8 *state);
u8 fn_80175D54(Unk80035CB0Sub *action, Unk80170EE8 *state, u8 index);
BOOL fn_80176050(Unk80035CB0Sub *action, Unk80170EE8 *state);
void fn_8017620C(Unk80035CB0Sub *action, Unk80170EE8 *state);
