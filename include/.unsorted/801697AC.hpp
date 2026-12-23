#pragma once

#include ".unsorted/80226364.hpp"

#include <revolution/types.h>

// Name known from RTTI. Prepares, runs and ends the battles; the floors 1000 to 1010 are the places where they are.
// size: 0x4
class FloorModule_BattleMain : public gsapi::FloorModuleInterface {
public:
    FloorModule_BattleMain();

    /* 0x08 */ virtual ~FloorModule_BattleMain();
    /* 0x0C */ virtual void fn_8000A810(u32 floorId, u32);
    /* 0x10 */ virtual void fn_8000A814(u32 floorId, u32);
    /* 0x14 */ virtual void fn_8000A91C(u32 floorId, u32);
    /* 0x18 */ virtual void fn_8000A95C(u32 floorId, u32);
    /* 0x1C */ virtual void fn_8000A9B4(u32 floorId, u32);

    void fn_80169884();
};

void fn_801697AC();
void fn_801697E8();
void fn_801698B4(u32, u32, u32);
