#pragma once

#include "gs/GSmath.hpp"
#include "gs/GSsceneData.hpp"
#include "gs/scene/GSanimationObject.hpp"

#include <revolution.h>

#define FLAG_UPDATE_TRANSFORM (1 << 0)
// TODO(samm) #define flag (1 << 1)
#define FLAG_UPDATE_LOCAL_ROTATION_QUAT (1 << 2)
#define FLAG_UPDATE_BLEND_TRANSLATION (1 << 3)
#define FLAG_UPDATE_BLEND_ROTATION (1 << 4)
#define FLAG_UPDATE_BLEND_ROTATION_QUAT (1 << 5)
#define FLAG_UPDATE_BLEND_SCALE (1 << 6)
#define FLAG_BLEND_ROTATION_MODEL_SPACE (1 << 7)
#define FLAG_BLEND_SCALE_LINEAR (1 << 8)
// TODO(samm) #define flag (1 << 9)

struct GSchannelData;
struct GSkeyframeData;
class GSobject;

// TODO(samm) Name? Move?
// Size: 0x20
struct _BlendRotationCache {
    /* 0x00 */ GSquat mBase;
    /* 0x10 */ GSquat mBlend;
};

// NOTE(samm) Name known from RTTI
// Size: 0x104
class GSnull : public GSblendObject {
    // TODO(samm) Revisit this
    friend class GSmodel;

protected:
    /* 0x010 */ u16 mFlags;
    /* 0x012 */ u8 mNodeType;
    /* 0x013 */ u8 mInheritState;
    /* 0x014 */ u16 mInheritFlags;
    /* 0x016 */ u16 mChildCount;
    /* 0x018 */ u8 mDepth;
    /* 0x01C */ GSnodeData *mNodeData;
    /* 0x020 */ GSvec mLocalTranslation;
    /* 0x02C */ GSquat mLocalRotationQuat;
    /* 0x03C */ GSvec mLocalRotationEuler;
    /* 0x048 */ GSvec mLocalScale;
    /* 0x054 */ GSvec mParentTranslation;
    /* 0x060 */ GSquat mParentRotation;
    /* 0x070 */ GSvec mParentScale;
    /* 0x07C */ GSvec mBlendTranslation;
    /* 0x088 */ GSquat mBlendRotationQuat;
    /* 0x098 */ GSvec mBlendRotationEuler;
    /* 0x0A4 */ GSvec mBlendScale;
    // TODO(samm) Revisit this
    /* 0x0B0 */ _TransformPivots *mTransformPivots;
    /* 0x0B4 */ _BlendRotationCache *mRotationCache;
    /* 0x0B8 */ GSobject *mParentObject;
    /* 0x0BC */ GSnull *mRoot;
    /* 0x0C0 */ GSnull *mParent;
    /* 0x0C4 */ GSnull *mNext;
    /* 0x0C8 */ GSnull *mPrev;
    /* 0x0CC */ GSnull *mFirstChild;
    /* 0x0D0 */ GSmtx mTransform;

    static GSnull *sRootNodeList;
    static GSnull *sRootNode;
    static u8 sDepth;

protected:
    // TODO(samm) Name
    bool unkBool() const {
        return mNodeData ? ((mNodeData->mFlags >> 3) & 0x1) : true;
    }

    void applyParentScale() {
        mTransform.scale(mParentScale);
    }

    void applyRotation(const GSquat &rotation) {
        Mtx mtx;
        MTXQuat(mtx, &rotation);
        MTXConcat(mtx, mTransform, mTransform);
    }

    void applyParentRotation() {
        GSmtx mtx;
        mtx.setQuat(mParentRotation);
        mTransform.preConcat(mtx);
    }

    void applyParentTranslation() {
        mTransform.translate(mParentTranslation);
    }

    GSnull *nextPreorder() const;
    void registerAsRoot();
    void unregisterAsRoot();
    void insertChild(GSnull *child, GSnull *refNode, u32 where);
    void removeChild(GSnull *child);
    void applyParentTransform();
    void applyBlending(f32 blendFactor);
    void updateChildren(f32 deltaTime);
    bool fn_801F3C7C();

public:
    const GSvec &getLocalTranslation() const {
        return mLocalTranslation;
    }

    GSnull(GSnodeType type);
    GSnull(GSobject *parentObject, GSnodeData *data);

    /* 0x08 */ virtual ~GSnull();
    /* 0x0C */ virtual void update(f32 deltaTime);
    /* 0x10 */ virtual void initTransform(bool recursive);
    /* 0x14 */ virtual void updateTransform();

    GSnull *nextInObject() const;
    bool attachChild(u32 inheritFlags, GSnull *child, GSnull *refNode, u32 where);
    void unattachChild(GSnull *child);
    bool attachChild(u32 inheritFlags, GSobject *child, GSnull *refNode, u32 where);
    void unattachChild(GSobject *child);
    // TODO(samm) Name
    void markNeedsUpdate(bool recursive);
    bool fn_801F3CE0();

    static void fn_801F3D44(GSanimationObject *animObj, GSchannelData *channel, f32 cursor, bool blend);

    bool checkFlag(u16 flag) const {
        return (mFlags & flag) == flag;
    }

    void setBlendRotationModelSpace(bool enable) {
        if (enable) {
            mFlags |= (1 << 7);
        } else {
            mFlags &= ~(1 << 7);
        }
    }

    void setBlendScaleLinear(bool enable) {
        if (enable) {
            mFlags |= (1 << 8);
        } else {
            mFlags &= ~(1 << 8);
        }
    }

    bool isRoot() {
        return mRoot == this;
    }

    u16 getIndex() const {
        return mNodeData ? mNodeData->mIndex : 0;
    }

    GSnodeType getNodeType() const {
        return (GSnodeType)mNodeType;
    }

    GSmtx *getTransform() {
        return &mTransform;
    }

    GSnull *getParent() const {
        return mParent;
    }

    void setLocalTranslation(const GSvec &translation) {
        mLocalTranslation = translation;
        markNeedsUpdate(true);
    }

    // No component is set closer to zero than EPSILON
    void setLocalScale(const GSvec &scale) {
        mLocalScale = scale;
        if (mLocalScale.x < EPSILON && mLocalScale.x > -EPSILON) {
            mLocalScale.x = mLocalScale.x < 0.f ? -EPSILON : EPSILON;
        }
        if (mLocalScale.y < EPSILON && mLocalScale.y > -EPSILON) {
            mLocalScale.y = mLocalScale.y < 0.f ? -EPSILON : EPSILON;
        }
        if (mLocalScale.z < EPSILON && mLocalScale.z > -EPSILON) {
            mLocalScale.z = mLocalScale.z < 0.f ? -EPSILON : EPSILON;
        }
        markNeedsUpdate(true);
    }

    static void updateAllTrees(f32 deltaTime) {
        GSnull *node = sRootNodeList;
        while (node) {
            node->update(deltaTime);
            node = node->mNext;
        }
    }
};
