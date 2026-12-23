#pragma once

#include ".unsorted/80226364.hpp"

#include <revolution/types.h>

typedef void (*Unk80225E94)(u32 floorId, u32);

// Callbacks of a floor: a module, or up to three functions. The objects are in a list, in the order of the floor ids.
// size: 0x1C
struct Unk80225E44 {
    Unk80225E44(u32 floorId, gsapi::FloorModuleInterface *module);
    Unk80225E44(u32 floorId, Unk80225E94 arg1, Unk80225E94 arg2, Unk80225E94 arg3);
    ~Unk80225E44();

    void fn_80225F70(u32 floorId);
    static Unk80225E44 *fn_80225FE0(u32 floorId);

    // These call the functions of the module.
    void fn_80226020(u32 floorId, u32 arg1);
    void fn_8022604C(u32 floorId, u32 arg1);
    void fn_80226094(u32 floorId, u32 arg1);
    void fn_802260DC(u32 floorId, u32 arg1);
    void fn_80226124(u32 floorId, u32 arg1);

    /* 0x00 */ s32 _00; // 1: call the module at _18, 0: call the functions
    /* 0x04 */ u32 _04; // floor id
    /* 0x08 */ Unk80225E94 _08;
    /* 0x0C */ Unk80225E94 _0C;
    /* 0x10 */ Unk80225E94 _10;
    /* 0x14 */ Unk80225E44 *_14; // next
    /* 0x18 */ gsapi::FloorModuleInterface *_18;
};

namespace gsapi {

// Name known from RTTI. Calls the callbacks of the floor that starts or ends.
// size: 0x4
class FloorModuleLocalFuntion : public FloorModuleInterface {
public:
    /* 0x08 */ virtual ~FloorModuleLocalFuntion();
    /* 0x0C */ virtual void fn_8000A810(u32 floorId, u32);
    /* 0x10 */ virtual void fn_8000A814(u32 floorId, u32);
    /* 0x14 */ virtual void fn_8000A91C(u32 floorId, u32);
    /* 0x18 */ virtual void fn_8000A95C(u32 floorId, u32);
    /* 0x1C */ virtual void fn_8000A9B4(u32 floorId, u32);
    /* 0x20 */ virtual void fn_8000AA94(u32, void *buffer, u32 size);
    /* 0x24 */ virtual void fn_8000AA90(u32, const void *buffer, u32 size);
    /* 0x28 */ virtual u32 fn_8000AA88(u32);
    /* 0x2C */ virtual u32 fn_8000AA80();
    /* 0x30 */ virtual const char *fn_8000AA98();
};

} // namespace gsapi
