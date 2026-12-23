#pragma once

#include "gs/GSthread.hpp"

#include <revolution/types.h>

namespace gsapi {

// Name known from RTTI. Called when a floor starts and ends; a module can also keep data in the save data.
// size: 0x4
class FloorModuleInterface {
public:
    // vtable pointer: 0x0
    /* 0x08 */ virtual ~FloorModuleInterface() {}
    /* 0x0C */ virtual void fn_8000A810(u32 floorId, u32) = 0;
    /* 0x10 */ virtual void fn_8000A814(u32 floorId, u32) = 0;
    /* 0x14 */ virtual void fn_8000A91C(u32 floorId, u32) = 0;
    /* 0x18 */ virtual void fn_8000A95C(u32 floorId, u32) = 0;
    /* 0x1C */ virtual void fn_8000A9B4(u32 floorId, u32) = 0;

    // Writes the data to the buffer.
    /* 0x20 */ virtual void fn_8000AA94(u32, void *buffer, u32 size) {}

    // Reads the data from the buffer.
    /* 0x24 */ virtual void fn_8000AA90(u32, const void *buffer, u32 size) {}

    // Size of the data.
    /* 0x28 */ virtual u32 fn_8000AA88(u32) {
        return 0;
    }

    // Id of the module, stored before its data.
    /* 0x2C */ virtual u32 fn_8000AA80() {
        return 0;
    }

    /* 0x30 */ virtual const char *fn_8000AA98() = 0;
};

class FloorModuleList {
public:
    void *fn_802280E8(u8 arg0, u32 arg1, FloorModuleInterface *module);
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

// Name known from RTTI.
// size: 0x4
class GSfloorData {
public:
    // vtable pointer: 0x0
    /* 0x08 */ virtual GSfloor *fn_8000AC44(u32 id) = 0;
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
    BOOL fn_802265DC(u32 floorId);
    BOOL fn_802267A8(u32 floorId);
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
u32 fn_80226868(gsapi::FloorManager *obj);
u32 fn_80226910(gsapi::FloorManager *obj);
u32 fn_80228B84(Unk80226364_00 *obj);
void fn_80228CF8(Unk80226364_00 *obj);
}

BOOL fn_80226700(gsapi::FloorManager *arg0, u32 arg1);
BOOL fn_8022673C(gsapi::FloorManager *arg0);
void fn_80226A68(gsapi::FloorManager *arg0);
// TODO Name; creates a thread for the current floor
GSthreadHandle *fn_80227574(void *(*func)(void *), void *userParam, u32 stackSize, OSPriority priority, u16 attributes);
void fn_802276A4(u32 arg0, u32 arg1, gsapi::GSfloorData *floorData);
