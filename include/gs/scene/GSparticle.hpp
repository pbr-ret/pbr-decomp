#pragma once

#include "gs/GSmath.hpp"
#include "gs/GSsceneData.hpp"
#include "gs/scene/GSnull.hpp"

#include <revolution.h>

class GScamera;

struct _UnkParticleStruct_1 {
    /* 0x000 */ u8 _pad_0[0x114];
    // GSparticle's translation
    /* 0x114 */ GSvec _114;
    // GSparticle's rotation
    /* 0x120 */ GSquat _120;
    // GSparticle's scale
    /* 0x130 */ GSvec _130;
    // GSparticle's velocity
    /* 0x13C */ GSvec _13c;
    /* 0x148 */ u16 _148;
};

// NOTE(samm) Name known from RTTI
// Size: 0x140
class GSparticle : public GSnull {
    // TODO(samm) Make private
public:
    // TODO Name. Bits 0-2: _108, _10c and _110 are counting down; update clears
    // the bit and notifies _138 when one runs out
    /* 0x104 */ u32 _104;
    /* 0x108 */ f32 _108;
    /* 0x10C */ f32 _10c;
    /* 0x110 */ f32 _110;
    // Translation at the last update
    /* 0x114 */ GSvec _114;
    // Velocity, from the change in translation over the last update
    /* 0x120 */ GSvec _120;
    /* 0x12C */ GScamera *_12c;
    /* 0x130 */ GSparticleData *_130;
    /* 0x134 */ void *_134;
    /* 0x138 */ _UnkParticleStruct_1 *_138;
    /* 0x13C */ u32 _13c;

public:
    GSparticle(void *arg0);
    GSparticle(GSobject *parentObject, GSnodeData *data);

    // vtable pointer: 0x100
    /* 0x08 */ virtual ~GSparticle();
    /* 0x0C */ virtual void update(f32 deltaTime);

    // TODO Name
    GScamera *fn_801FA044();

    _UnkParticleStruct_1 *get_138() const {
        return _138;
    }

    // TODO Name
    void setFlag1(bool enable) {
        if (enable) {
            mFlags |= (1 << 1);
        } else {
            mFlags &= ~(1 << 1);
        }
    }

    void start(f32 delay) {
        _104 = (_104 | (1 << 0)) & ~((1 << 1) | (1 << 2));
        _108 = delay;
    }

    void stop(f32 delay) {
        _104 |= (1 << 2);
        _110 = delay;
    }

    // TODO(samm) Name
    bool _unkCondition1() const {
        // TODO(samm) Really??
        if ((_104 & (1 << 0))) {
            return true;
        }
        if (_138 && (_138->_148 & (1 << 0))) {
            return true;
        }
        return false;
    }

    // TODO Name
    bool _unkCondition2() const {
        if (_138 && (_138->_148 & (1 << 0))) {
            return true;
        }
        return false;
    }
};
