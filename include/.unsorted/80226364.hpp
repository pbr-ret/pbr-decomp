#pragma once

#include "gs/GSthread.hpp"

#include <revolution/types.h>

namespace gsapi {

class FloorModuleList;

// Name known from RTTI. fn_8022773C calls the functions 0x0C to 0x1C, and so do fn_80226020, fn_8022604C, fn_80226094,
// fn_802260DC and fn_80226124, on the module of the Unk80225E44 they receive. The names are those of the
// FloorModule_BattleMain overrides. Every module overrides these five, so the game has no body for them. They are not
// pure: the vtable of a base with only pure and inline functions would keep a copy of fn_80055474 in 8000A7C4.cpp.
// size: 0x4
class FloorModuleInterface {
public:
    // vtable pointer: 0x0
    /* 0x08 */ virtual ~FloorModuleInterface() {}
    /* 0x0C */ virtual void fn_80169888(u32 id, u32 arg1);
    /* 0x10 */ virtual void fn_801698C0(u32 id, u32 arg1);
    /* 0x14 */ virtual void fn_80169E88(u32 id, u32 arg1);
    /* 0x18 */ virtual void fn_80169E8C(u32 id, u32 arg1);
    /* 0x1C */ virtual void fn_8016A088(u32 id, u32 arg1);
    // Probably inline in the original. 8000A7C4.cpp holds the copies of these four, and defines them.
    /* 0x20 */ virtual void fn_8000AA94(s32 arg0, void *buffer, u32 size);
    /* 0x24 */ virtual void fn_8000AA90(s32 arg0, void *buffer, u32 size);
    /* 0x28 */ virtual s32 fn_8000AA88(s32 arg0);
    /* 0x2C */ virtual u32 fn_8000AA80();
    // TODO Name: the override of FloorGlobalFuntion returns the name of its class.
    /* 0x30 */ virtual const char *fn_80055474() {
        return NULL;
    }
};

// Name known from RTTI. Every virtual function is pure; the names are those of the PBRFloor overrides.
// size: 0x4
class GSfloor {
public:
    // vtable pointer: 0x0
    /* 0x08 */ virtual s32 fn_8000AACC() = 0;
    /* 0x0C */ virtual u32 fn_8000AAD8() = 0;
    /* 0x10 */ virtual u32 fn_8000AAE4() = 0;
    /* 0x14 */ virtual u32 fn_8000AB0C() = 0;
    /* 0x18 */ virtual u32 fn_8000AAF0() = 0;
    /* 0x1C */ virtual BOOL fn_8000AAFC() = 0;
    /* 0x20 */ virtual u32 fn_8000AB18() = 0;
};

} // namespace gsapi

struct Unk80226364_00 {
    /* 0x000 */ u32 _00;
    /* 0x004 */ u32 _04;
    /* 0x008 */ u32 _08;
    /* 0x00C */ u32 _0C;
    /* 0x010 */ u8 _10;
    /* 0x011 */ u8 _11;
    /* 0x012 */ u8 unk012[2];
    /* 0x014 */ u32 _14;
    /* 0x018 */ u8 unk018[4];
    /* 0x01C */ GSthreadHandle *_1C;
    /* 0x020 */ u8 unk020[0x200];
    /* 0x220 */ u32 _220;
    // size: 0x224
};

struct Unk80226364_04 {
    /* 0x00 */ Unk80226364_00 *_00;
    /* 0x04 */ u32 _04;
    // size: unknown
};

namespace gsapi {

// Name known from RTTI.
// size: 0x40
class FloorManager {
public:
    BOOL fn_802267A8(u32 id);
    u32 fn_8022683C();
    BOOL fn_802268D8();
    BOOL fn_802268F4();
    void fn_80226928(void *script);
    void fn_802269B8(void *script);
    GSfloor *fn_802275FC(u32 id);

    /* 0x00 */ FloorModuleList *_00;
    /* 0x04 */ Unk80226364_04 *_04;
    /* 0x08 */ u8 _unk08[0xC];
    /* 0x14 */ u8 _14;
    /* 0x15 */ u8 _unk15[0xB];
    /* 0x20 */ u32 _20;
    /* 0x24 */ u8 _unk24[0x18];

    // vtable pointer: 0x3C
    /* 0x8 */ virtual ~FloorManager();
};

} // namespace gsapi

struct Unk80227558 {
    /* 0x00 */ u8 unk00[0x30];
    /* 0x30 */ u32 _30;
    /* 0x34 */ u32 _34;
    // size: unknown
};

/* lbl_8063F640 */ extern gsapi::FloorManager *lbl_8063F640;

extern "C" {
// TODO Replace with proper imports
u32 fn_80226910(gsapi::FloorManager *obj);
u32 fn_80228B84(Unk80226364_00 *obj);
void fn_80228CF8(Unk80226364_00 *obj);
void fn_80227574();
}

BOOL fn_80226700(gsapi::FloorManager *arg0, u32 arg1);
BOOL fn_8022673C(gsapi::FloorManager *arg0);
void fn_80226A68(gsapi::FloorManager *arg0);
