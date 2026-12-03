#pragma once

#include "gs/scene/GSnull.hpp"

#include <revolution.h>

// Size: 0x188
class GSjointNode : public GSnull {
    friend struct _UnkModelStruct_1;

private:
    /* 0x104 */ u8 _pad_104[0x8];
    // Joint matrix used to skin model vertices
    /* 0x10C */ GSmatrix _10c;
    // _10c reordered (MTXReorder) for the paired-single skinning routines
    /* 0x13C */ ROMtx _13c;
    /* 0x16C */ u8 _pad_16c[0x1c];

public:
    GSjointNode(GSobject *parentObject, GSnodeData *data);
};
