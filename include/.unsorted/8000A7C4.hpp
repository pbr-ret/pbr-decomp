#pragma once

#include ".unsorted/80226364.hpp"

#include <revolution/types.h>

// Name known from RTTI. Starts and ends the scripts of a floor.
// size: 0x8
class FloorGlobalFuntion : public gsapi::FloorModuleInterface {
public:
    /* 0x08 */ virtual ~FloorGlobalFuntion();
    /* 0x0C */ virtual void fn_8000A810(u32 floorId, u32);
    /* 0x10 */ virtual void fn_8000A814(u32 floorId, u32);
    /* 0x14 */ virtual void fn_8000A91C(u32 floorId, u32);
    /* 0x18 */ virtual void fn_8000A95C(u32 floorId, u32);
    /* 0x1C */ virtual void fn_8000A9B4(u32 floorId, u32);

    // Name of the module.
    /* 0x30 */ virtual const char *fn_8000AA98() {
        return "FloorGlobalFuntion";
    }

    /* 0x04 */ bool _04; // whether the main function of the script is still to be called
};

// size: 0x4
struct Unk8000AA04 {
    Unk8000AA04();

    /* 0x00 */ FloorGlobalFuntion *_00;
};

void fn_8000A9B8();
