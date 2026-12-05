#pragma once

#include "gs/GSmath.hpp"
#include "gs/GSsceneData.hpp"
#include "gs/scene/GSnull.hpp"

#include <revolution.h>

// NOTE Name known from RTTI
// size: 0x188
class GSjoint : public GSnull {
private:
    // TODO Name. Bit 0: _16c must be rebuilt from _17c
    /* 0x104 */ u32 _104;
    /* 0x108 */ GSjointData *mJointData;
    // Joint matrix used to skin model vertices
    /* 0x10C */ GSmtx _10c;
    // _10c reordered (PSMTXReorder) for the paired-single skinning routines
    /* 0x13C */ ROMtx _13c;
    // TODO Name. Rotation applied after the local rotation, from GSjointData::_34
    /* 0x16C */ GSquat _16c;
    /* 0x17C */ GSvec _17c;

public:
    GSjoint(GSobject *parentObject, GSnodeData *data);

    const GSmtx &get_10c() const {
        return _10c;
    }

    const ROMtx &get_13c() const {
        return _13c;
    }

    // vtable pointer: 0x100
    /* 0x08 */ virtual ~GSjoint();
    /* 0x10 */ virtual void initTransform(bool recursive);
    /* 0x14 */ virtual void updateTransform();
};
