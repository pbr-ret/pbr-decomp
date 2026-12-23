#pragma once

#include ".unsorted/80226364.hpp"

#include <revolution/types.h>

// Name known from RTTI. Starts, draws and ends the menus; each of them is a floor.
// size: 0x4
class FloorModule_MenuFloor : public gsapi::FloorModuleInterface {
public:
    FloorModule_MenuFloor();

    /* 0x08 */ virtual ~FloorModule_MenuFloor();
    /* 0x0C */ virtual void fn_8000A810(u32 floorId, u32);
    /* 0x10 */ virtual void fn_8000A814(u32 floorId, u32);
    /* 0x14 */ virtual void fn_8000A91C(u32 floorId, u32);
    /* 0x18 */ virtual void fn_8000A95C(u32 floorId, u32);
    /* 0x1C */ virtual void fn_8000A9B4(u32 floorId, u32);

    void fn_8005555C();
};

void fn_80055504();
