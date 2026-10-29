#include "gs/scene/GSparticle.hpp"

#include ".unsorted/80205954.hpp"
#include "gs/GSmath.hpp"
#include "gs/GSobject.hpp"
#include "gs/GSsceneData.hpp"

#include <revolution.h>

#include "common.hpp"

static inline GSquat mtxToQuat(const Mtx mtx) {
    GSquat rotation;
    QUATMtx(&rotation, mtx);
    return rotation;
}

// Velocity from moving from prev to cur over deltaTime
static inline GSvec getVelocity(const GSvec &cur, const GSvec &prev, f32 deltaTime) {
    GSvec diff;
    VECSubtract(&cur, &prev, &diff);
    return diff * (1.f / ensure_nonzero(deltaTime));
}

GSparticle::GSparticle(void *arg0)
    : GSnull(GS_NODE_PARTICLE),
      _104(0),
      _108(0.f),
      _10c(0.f),
      _110(0.f),
      _114(0.f, 0.f, 0.f),
      _120(0.f, 0.f, 0.f),
      _12c(NULL),
      _130(NULL),
      _134(arg0),
      _138(NULL),
      _13c(0) {
    if (arg0) {
        _138 = fn_80206E70(arg0, this);
    }
}

GSparticle::GSparticle(GSobject *parentObject, GSnodeData *data)
    : GSnull(parentObject, data),
      _104(0),
      _108(0.f),
      _10c(0.f),
      _110(0.f),
      _114(0.f, 0.f, 0.f),
      _120(0.f, 0.f, 0.f),
      _12c(NULL),
      _130(static_cast<GSparticleData *>(data)),
      _134(static_cast<GSparticleData *>(data)->_38),
      _138(NULL),
      _13c(0) {
    if (_134) {
        _138 = fn_80206E70(_134, this);
    }

    u32 dataFlags = static_cast<GSparticleData *>(data)->_30;
    u8 inheritFlags = 0;
    if (dataFlags & (1 << 0)) {
        inheritFlags |= (1 << 0);
    }
    if (dataFlags & (1 << 1)) {
        inheritFlags |= (1 << 1);
    }
    if (dataFlags & (1 << 2)) {
        inheritFlags |= (1 << 2);
    }

    // Drop the cached inherited scale, rotation or translation if its flags changed
    u32 changed = mInheritFlags ^ inheritFlags;
    if (changed & 0x124) {
        mInheritState &= ~(1 << 2);
    }
    if (changed & 0x92) {
        mInheritState &= ~(1 << 1);
    }
    if (changed & 0x49) {
        mInheritState &= ~(1 << 0);
    }
    mInheritFlags = inheritFlags;
}

GSparticle::~GSparticle() {
    if (_138) {
        fn_80207018(_138);
    }
}

void GSparticle::update(f32 deltaTime) {
    if (fn_801F3C7C()) {
        deltaTime = 0.f;
        if (_138) {
            _138->_148 |= (1 << 1);
        }
    } else {
        if (_138) {
            _138->_148 &= ~(1 << 1);
        }
    }

    bool updateTransform = checkFlag(FLAG_UPDATE_TRANSFORM);
    GSnull::update(deltaTime);

    if (!_138) {
        return;
    }

    if ((_104 & (1 << 1))) {
        _10c -= deltaTime;
        if (_10c <= EPSILON) {
            fn_802077D8(_138);
            _104 &= ~(1 << 1);
        }
    }

    if ((_104 & (1 << 2))) {
        _110 -= deltaTime;
        if (_110 <= EPSILON) {
            fn_8020764C(_138);
            _104 &= ~(1 << 2);
        }
    }

    if ((_104 & (1 << 0))) {
        _108 -= deltaTime;
        if (_108 <= EPSILON) {
            _114 = mTransform.getTrans();
            fn_802070E4(_138);
            _104 &= ~(1 << 0);
        }
    }

    GSvec trans;
    trans.x = mTransform(0, 3);
    trans.y = mTransform(1, 3);
    trans.z = mTransform(2, 3);
    if (updateTransform) {
        GSmtx copy;
        GSvec scale;
        GSquat rotation;

        copy = mTransform;
        scale = copy.getScale();

        f32 x;
        if (scale.x > -EPSILON && scale.x < EPSILON) {
            x = (scale.x < 0.f) ? -EPSILON : EPSILON;
        } else {
            x = scale.x;
        }

        f32 y;
        if (scale.y > -EPSILON && scale.y < EPSILON) {
            y = (scale.y < 0.f) ? -EPSILON : EPSILON;
        } else {
            y = scale.y;
        }

        f32 z;
        if (scale.z > -EPSILON && scale.z < EPSILON) {
            z = (scale.z < 0.f) ? -EPSILON : EPSILON;
        } else {
            z = scale.z;
        }

        MTXScaleApply(copy, copy, 1.f / x, 1.f / y, 1.f / z);
        rotation = mtxToQuat(copy);

        if (_138) {
            _138->_114 = trans;
        }
        if (_138) {
            _138->_120 = rotation;
        }
        if (_138) {
            _138->_130 = scale;
        }
    }

    if (_unkCondition2()) {
        if (!fn_801F3C7C() && deltaTime > EPSILON) {
            _120 = getVelocity(trans, _114, deltaTime);
            _114 = trans;
        }

        if (_138) {
            _138->_13c = _120;
        }

        bool b = fn_801F3CE0();
        if (_138) {
            if (b) {
                _138->_148 |= (1 << 2);
            } else {
                _138->_148 &= ~(1 << 2);
            }
        }
    }
}

// TODO Returns _12c, or else the parent object's camera
GScamera *GSparticle::fn_801FA044() {
    if (_12c) {
        return _12c;
    }
    if (mParentObject) {
        return mParentObject->get_3c();
    }
    return NULL;
}
