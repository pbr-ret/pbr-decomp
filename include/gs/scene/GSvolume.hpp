#pragma once

#include "gs/scene/GSnull.hpp"

#include <revolution.h>

// Size: 0x148
class GSvolume : public GSnull {
private:
    /* 0x104 */ u8 _pad_104[0x44];

public:
    GSvolume(GSobject *parentObject, GSnodeData *data);
};
