#pragma once

#include ".unsorted/80226364.hpp"

#include <revolution/types.h>

class GScamera;
class GSobject;
class GSparticle;
class GSscene;

// Name known from RTTI. Floor 0xC1C: the staff roll, then a movie.
// size: 0x20
class FloorModule_Ending : public gsapi::FloorModuleInterface {
public:
    enum State {
        STATE_NONE,
        STATE_START,
        STATE_PLAY,
        STATE_FADE_OUT,
        STATE_WAIT_FADE_OUT,
        STATE_START_MOVIE,
        STATE_WAIT_MOVIE,
        STATE_EXIT,
        STATE_WAIT_EXIT
    };

    FloorModule_Ending();

    /* 0x08 */ virtual ~FloorModule_Ending();
    /* 0x0C */ virtual void fn_8000A810(u32 floorId, u32);
    /* 0x10 */ virtual void fn_8000A814(u32 floorId, u32);
    /* 0x14 */ virtual void fn_8000A91C(u32 floorId, u32);
    /* 0x18 */ virtual void fn_8000A95C(u32 floorId, u32);
    /* 0x1C */ virtual void fn_8000A9B4(u32 floorId, u32);

    void fn_80157908(bool visible);

    /* 0x04 */ s32 mState;
    /* 0x08 */ GSscene *_08;
    /* 0x0C */ GSscene *_0C;
    /* 0x10 */ GSobject *_10; // first object of _0C
    /* 0x14 */ GScamera *_14; // first camera of _10
    /* 0x18 */ GSparticle *_18;
    /* 0x1C */ bool _1C; // whether the movie is loaded
    /* 0x1D */ bool _1D; // whether fn_800097F0 was called without fn_800097D8
};

void fn_80157854();
