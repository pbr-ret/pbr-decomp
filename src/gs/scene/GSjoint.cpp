#include "gs/scene/GSjoint.hpp"

#include "gs/GSmath.hpp"
#include "gs/GSsceneData.hpp"

#include <revolution.h>

#include "common.hpp"

#define JOINT_FLAG_UPDATE_16C (1 << 0)

// TODO Name. Set in the joint data when the parent joint's scale must not
// carry over to this joint
#define JOINT_DATA_FLAG_8 (1 << 3)

static inline f32 clampNonzero(const f32 &x) {
    f32 ret;
    if (x > -EPSILON && x < EPSILON) {
        ret = (x < 0.f) ? -EPSILON : EPSILON;
    } else {
        ret = x;
    }
    return ret;
}

GSjoint::GSjoint(GSobject *parentObject, GSnodeData *data)
    : GSnull(parentObject, data),
      _104(0),
      mJointData(static_cast<GSjointData *>(data)),
      _16c(0.f, 0.f, 0.f, 1.f),
      _17c(0.f, 0.f, 0.f) {
    MTXIdentity(_10c);
    PSMTXReorder(_10c, _13c);
}

void GSjoint::updateTransform() {
    if (!checkFlag(FLAG_UPDATE_TRANSFORM)) {
        return;
    }

    applyBlending(mBlendFactor);

    MTXScale(mTransform, mLocalScale.x, mLocalScale.y, mLocalScale.z);

    if ((mFlags & FLAG_UPDATE_LOCAL_ROTATION_QUAT)) {
        GSmath::eulerToQuat(&mLocalRotationQuat, &mLocalRotationEuler);
        mFlags &= ~FLAG_UPDATE_LOCAL_ROTATION_QUAT;
    }
    applyRotation(mLocalRotationQuat);

    if ((_104 & JOINT_FLAG_UPDATE_16C)) {
        GSmath::eulerToQuat(&_16c, &_17c);
        _104 &= ~JOINT_FLAG_UPDATE_16C;
    }
    applyRotation(_16c);

    if (mParent && unkBool() && mParent->getNodeType() == GS_NODE_JOINT &&
        (mJointData->mJointFlags & JOINT_DATA_FLAG_8)) {
        GSjoint *parent = static_cast<GSjoint *>(mParent);

        MTXScaleApply(mTransform,
                      mTransform,
                      1.f / clampNonzero(parent->mLocalScale.x),
                      1.f / clampNonzero(parent->mLocalScale.y),
                      1.f / clampNonzero(parent->mLocalScale.z));
    }

    MTXTransApply(mTransform, mTransform, mLocalTranslation.x, mLocalTranslation.y, mLocalTranslation.z);

    applyParentTransform();

    mFlags &= ~FLAG_UPDATE_TRANSFORM;

    GSnull *root = mRoot;
    if (root == this) {
        MTXCopy(mJointData->_44, _10c);
    } else {
        Mtx inv;
        Mtx tmp;
        MTXConcat(mTransform, mJointData->_44, tmp);
        MTXInverse(*root->getTransform(), inv);
        MTXConcat(inv, tmp, inv);
        MTXCopy(inv, _10c);
    }
    PSMTXReorder(_10c, _13c);
}

void GSjoint::initTransform(bool recursive) {
    GSnull::initTransform(recursive);

    if (mJointData) {
        _104 = 0;
        _17c = mJointData->_34;
        GSmath::eulerToQuat(&_16c, &_17c);
    }
}

GSjoint::~GSjoint() {}
