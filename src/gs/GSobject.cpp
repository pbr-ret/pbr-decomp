#include "gs/GSobject.hpp"

#include ".unsorted/80032FE8.hpp"
#include ".unsorted/801FA38C.hpp"
#include ".unsorted/80205954.hpp"
#include "gs/GShierarchyModule.hpp"
#include "gs/GSmath.hpp"
#include "gs/GSmenuModule.hpp"
#include "gs/GSrender.hpp"
#include "gs/GSscene.hpp"
#include "gs/render/GSrenderPass.hpp"
#include "gs/render/GSrenderTarget.hpp"
#include "gs/render/GStexture.hpp"
#include "gs/scene/GSanimationPlayer.hpp"
#include "gs/scene/GScamera.hpp"
#include "gs/scene/GSjoint.hpp"
#include "gs/scene/GSlight.hpp"
#include "gs/scene/GSmesh.hpp"
#include "gs/scene/GSmodel.hpp"
#include "gs/scene/GSnull.hpp"
#include "gs/scene/GSparticle.hpp"
#include "gs/scene/GSvolumeNode.hpp"

#include <cstring>

#include "common.hpp"

#define _UNK_MAX 1e38f
#define _UNK_MIN -1e38f

// TODO(samm) Proper includes
extern GSmeshRenderSettings *sLastMeshRenderSettings;
extern GSmaterialData *lbl_8063F3AC;
extern u8 lbl_8063F3B0;
extern GSmtx lbl_804932B0;
extern GSvec lbl_8049362C;

static inline GSvec getMtxColumn(const Mtx mtx, int col) {
    GSvec vec;
    vec.x = mtx[0][col];
    vec.y = mtx[1][col];
    vec.z = mtx[2][col];
    return vec;
}

bool GSobject::fn_801F40E0(GSnull *rootNode) {
    GSnull *node = rootNode;
    while (node) {
        mNodes[node->getIndex()] = node;

        switch (node->getNodeType()) {
            case GS_NODE_CAMERA: mCameraCount++; break;
            case GS_NODE_JOINT:  mJointCount++; break;
            case GS_NODE_LIGHT:  mLightCount++; break;
            case GS_NODE_MODEL:  {
                GSmodel *model = static_cast<GSmodel *>(node);
                u16 meshCount = model->countMeshes();
                for (u16 i = 0; i < meshCount; i++) {
                    if (model->getMesh(i)) {
                        mMeshCount++;
                    }
                }
                if (model->checkDataFlag((1 << 9))) {
                    mFlags |= (1 << 1);
                }
                if (model->checkDataFlag((1 << 10))) {
                    mFlags |= (1 << 2);
                }
                if (model->checkDataFlag((1 << 11))) {
                    mFlags |= (1 << 3);
                }
                mModelCount++;
            } break;
            case GS_NODE_PARTICLE: mParticleCount++; break;
            case GS_NODE_VOLUME:   mVolumeCount++; break;
        }

        node = node->nextInObject();
    }

    u32 lookupSize = mMeshCount * sizeof(*mMeshLookup);
    lookupSize += mCameraCount * sizeof(*mCameraLookup);
    lookupSize += mJointCount * sizeof(*mJointLookup);
    lookupSize += mLightCount * sizeof(*mLightLookup);
    lookupSize += mModelCount * sizeof(*mModelLookup);
    lookupSize += mParticleCount * sizeof(*mParticleLookup);
    lookupSize += mVolumeCount * sizeof(*mVolumeLookup);
    lookupSize = ROUNDUP(lookupSize, 16);
    if ((mFlags & (1 << 3))) {
        lookupSize += sizeof(*_2c);
    }

    void *lookupBuf = GSmem::allocFromHeapAligned(gGameHeap, lookupSize, 0x20);
    if (!lookupBuf) {
        return false;
    }

    mLookupBuffer = lookupBuf;
    if (mMeshCount) {
        mMeshLookup = (GSmesh **)lookupBuf;
        lookupBuf = mMeshLookup + mMeshCount;
    }
    if (mCameraCount) {
        mCameraLookup = (u16 *)lookupBuf;
        lookupBuf = mCameraLookup + mCameraCount;
    }
    if (mJointCount) {
        mJointLookup = (u16 *)lookupBuf;
        lookupBuf = mJointLookup + mJointCount;
    }
    if (mLightCount) {
        mLightLookup = (u16 *)lookupBuf;
        lookupBuf = mLightLookup + mLightCount;
    }
    if (mModelCount) {
        mModelLookup = (u16 *)lookupBuf;
        lookupBuf = mModelLookup + mModelCount;
    }
    if (mParticleCount) {
        mParticleLookup = (u16 *)lookupBuf;
        lookupBuf = mParticleLookup + mParticleCount;
    }
    if (mVolumeCount) {
        mVolumeLookup = (u16 *)lookupBuf;
        lookupBuf = mVolumeLookup + mVolumeCount;
    }

    if ((mFlags & (1 << 3))) {
        // TODO(samm) #define the 8
        _2c = (_UnkObjectStruct_2(*)[8])PTR_ROUNDUP(lookupBuf, 16);
        for (u8 i = 0; i < 8; i++) {
            (*_2c)[i]._0 = NULL;
            (*_2c)[i]._3f = i;
        }
    }

    u16 cameraIdx = 0;
    u16 jointIdx = 0;
    u16 lightIdx = 0;
    u16 modelIdx = 0;
    u16 particleIdx = 0;
    u16 volumeIdx = 0;
    u16 meshIdx = 0;
    for (u16 i = 0; i < mNodeCount; i++) {
        GSnull *node = mNodes[i];
        if (!node) {
            continue;
        }

        switch (node->getNodeType()) {
            case GS_NODE_CAMERA: mCameraLookup[cameraIdx++] = i; break;
            case GS_NODE_JOINT:  mJointLookup[jointIdx++] = i; break;
            case GS_NODE_LIGHT:  mLightLookup[lightIdx++] = i; break;
            case GS_NODE_MODEL:  {
                GSmodel *model = static_cast<GSmodel *>(node);
                u16 meshCount = model->countMeshes();
                for (u16 j = 0; j < meshCount; j++) {
                    GSmesh *mesh = model->getMesh(j);
                    if (mesh) {
                        mMeshLookup[meshIdx++] = mesh;
                    }
                }
                mModelLookup[modelIdx++] = i;
                registerModel(model);
            } break;
            case GS_NODE_PARTICLE: mParticleLookup[particleIdx++] = i; break;
            case GS_NODE_VOLUME:   mVolumeLookup[volumeIdx++] = i; break;
        }
    }

    return true;
}

GSobject::GSobject(GSscene *parentScene, GSobjectData *data)
    : mParentScene(parentScene),
      mData(data),
      mNodes(),
      mLookupBuffer(),
      mCameraLookup(),
      mJointLookup(),
      mLightLookup(),
      mMeshLookup(),
      mModelLookup(),
      mParticleLookup(),
      mVolumeLookup(),
      _2c(),
      mModelList(),
      _38(),
      _3c(),
      _40(),
      // TODO(samm) Identify this default flag
      mFlags((1 << 0)),
      mNodeCount(),
      mCameraCount(),
      mJointCount(),
      mLightCount(),
      mMeshCount(),
      mModelCount(),
      mParticleCount(),
      mVolumeCount(),
      _ee(),
      mAnimBlendFactor(0.f),
      mTransitionLength(1.f),
      // TODO(samm) Possibly defaults rather than args
      mBoundingBox(_UNK_MAX, _UNK_MAX, _UNK_MAX, _UNK_MIN, _UNK_MIN, _UNK_MIN),
      mCenter(0.f, 0.f, 0.f),
      _148(0x80, 0x80, 0x80, 0xff),
      _14c(0),
      _150(0) {
    _44 = NULL;
    _48 = NULL;

    mPositionMtx.setIdentity();
    mRotationMtx.setIdentity();
    mScaleMtx.setScale(lbl_8049362C);

    mBaseAnimId = GS_ANIM_NULL;
    mBaseAnimType = GS_ANIM_TYPE_ONESHOT;
    mBaseAnimTime = 0.f;
    mBaseAnimLength = 0.f;
    mBaseAnimSpeed = 1.f;
    mBlendAnimId = GS_ANIM_NULL;
    mBlendAnimType = GS_ANIM_TYPE_ONESHOT;
    mBlendAnimTime = 0.f;
    mBlendAnimLength = 0.f;
    mBlendAnimSpeed = 1.f;
    _14c_0 = 0;
    _14c_1 = 0;

    GSrender::sInstance->getRenderDimensions(&_150_0, &_150_1);

    if (mParentScene && mParentScene->getEnvData()) {
        // TODO(samm) #define flag
        mFlags |= (1 << 7);
    }

    mNodeCount = data->mNodeCount;
    if (!mNodeCount) {
        return;
    }
    if (!data->mRootNode) {
        return;
    }

    /* NOTE(samm)
     * It appears the sizeof usage here is a bug. It allocates space for entire nodes (size 0x104)
     * instead of just pointers, leading to an allocation 65 times larger than is actually needed.
     * From testing, the game runs without issue if the multiplier is changed from 0x104 to 0x4.
     */
    mNodes = (GSnull **)GSmem::allocFromHeap(gGameHeap, mNodeCount * sizeof(**mNodes));
    if (!mNodes) {
        return;
    }

    memset(mNodes, 0, mNodeCount * sizeof(*mNodes));

    GSnull *rootNode;
    switch (data->mRootNode->mNodeType) {
        case GS_NODE_MODEL:    rootNode = new GSmodel(this, static_cast<GSmodelNodeData *>(data->mRootNode)); break;
        case GS_NODE_CAMERA:   rootNode = new GScamera(this, data->mRootNode); break;
        case GS_NODE_JOINT:    rootNode = new GSjoint(this, data->mRootNode); break;
        case GS_NODE_LIGHT:    rootNode = new GSlight(this, data->mRootNode); break;
        case GS_NODE_VOLUME:   rootNode = new GSvolumeNode(this, data->mRootNode); break;
        case GS_NODE_PARTICLE: rootNode = new GSparticle(this, data->mRootNode); break;
        case GS_NODE_NULL:
        default:               rootNode = new GSnull(this, data->mRootNode); break;
    }

    if (!rootNode) {
        return;
    }

    mBoundingBox.mTransform = rootNode->getTransform();
    fn_801F40E0(rootNode);
    init();

    // TODO(samm) #define flags/pull out to inline
    if (mFlags & (1 << 1)) {
        fn_801F4C98((mFlags >> 2) & 0x1);
    }

    GShierarchyModule::fn_80200594(this);
    GShierarchyModule::getInstance()->registerObject(this);

    startAnimation(0, GS_ANIM_TYPE_CYCLE, 0.f, 1.f, false, false, false);
}

GSobject::~GSobject() {
    // TODO(samm) Registers allocate incorrectly w/ getInstance()
    GShierarchyModule::sInstance->unregisterObject(this);
    GShierarchyModule::fn_80200858(this);
    GSmenuModule::fn_80203950(this);

    if (_44) {
        _44->fn_8023E2D0();
    }
    if (_48) {
        _48->fn_8023E2D0();
    }

    if (mLookupBuffer) {
        GSmem::freeToHeap(gGameHeap, mLookupBuffer);
        mLookupBuffer = NULL;
    }

    if (mNodes[0]) {
        delete mNodes[0];
        mNodes[0] = NULL;
    }

    if (mNodes) {
        GSmem::freeToHeap(gGameHeap, mNodes);
        mNodes = NULL;
    }
}

// TODO Creates the textures _44 and _48, sized from the bounding box
void GSobject::fn_801F4C98(bool arg0) {
    if (!mParentScene) {
        return;
    }

    GSvec size;
    VECSubtract(&mBoundingBox.mMax, &mBoundingBox.mMin, &size);
    if (size.x < 0.f) {
        size.x = -size.x;
    }
    if (size.y < 0.f) {
        size.y = -size.y;
    }
    if (size.z < 0.f) {
        size.z = -size.z;
    }

    f32 width = (size.x > size.z) ? size.x : size.z;
    f32 diagonal = safe_sqrt(width * width + 2.f * size.y * size.y);
    u16 texSize = f32tou16(0.5f + diagonal) * 32;
    texSize = ROUNDUP(texSize, 8);
    if (texSize > 0x210) {
        texSize = 0x210;
    }

    _44 = fn_8023D974(texSize, texSize, 0xa8, 0, 0, 1);
    if (arg0) {
        _48 = fn_8023D974(texSize, texSize, 0xa4, 0, 0, 1);
    }
}

void GSobject::startAnimation(u16 animId, u32 animType, f32 startTime, f32 speed, bool arg2, bool arg3, bool arg4) {
    GSanimationData *animData;
    if (!mData) {
        animData = NULL;
    } else if (animId >= mData->mAnimCount) {
        animData = NULL;
    } else {
        animData = &mData->mAnimList[animId];
    }

    if (!animData) {
        return;
    }

    if (animData->_29) {
        u16 _unk1 = animData->_18;
        u16 *_unk2 = animData->_10;

        if (!_unk1 || !_unk2) {
            for (u16 i = 0; i < mNodeCount; i++) {
                GSnull *node = mNodes[i];
                if (!node) {
                    continue;
                }

                node->startAnimation(animId, animType, startTime, speed);
                if (arg2) {
                    node->lockAnimation();
                }
            }

            mBaseAnimId = animId;
            mBaseAnimType = animType;
            mBaseAnimTime = startTime;
            mBaseAnimLength = animData->mLength;
            mBaseAnimSpeed = speed;
            mBlendAnimId = GS_ANIM_NULL;
            mAnimBlendFactor = 0.f;
            mTransitionLength = 1.f;
        } else {
            bool _unk3 = animData->_2b;

            for (u16 i = 0; i < _unk1; i++) {
                GSnull *node = mNodes[_unk2[i]];
                if (!node) {
                    continue;
                }

                node->startAnimation(animId, animType, startTime, speed);
                if (arg2) {
                    node->lockAnimation();
                }

                if (_unk3) {
                    GSmodel *model = (node->getNodeType() == GS_NODE_MODEL) ? static_cast<GSmodel *>(node) : NULL;
                    if (model) {
                        u16 meshCount = model->countMeshes();
                        for (u16 meshIdx = 0; meshIdx < meshCount; meshIdx++) {
                            GSmesh *mesh = model->getMesh(meshIdx);
                            if (!mesh) {
                                continue;
                            }

                            // TODO(samm) Revisit this
                            GSmaterial *material = mesh->getMaterial();
                            if (!material) {
                                continue;
                            }

                            material->startAnimation(animId, animType, startTime, speed);
                            if (arg3) {
                                material->lockAnimation();
                            }
                        }
                    }
                }
            }
        }
    }

    if (animData->_2a) {
        u16 _unk1 = animData->_1a;
        u16 *_unk2 = animData->_14;

        if (!_unk1 || !_unk2) {
            for (u16 i = 0; i < mMeshCount; i++) {
                GSmesh *mesh = mMeshLookup[i];

                // TODO(samm) Revisit this
                GSmaterial *material = mesh->getMaterial();
                if (!material) {
                    continue;
                }

                material->startAnimation(animId, animType, startTime, speed);
                if (arg3) {
                    material->lockAnimation();
                }
            }
        } else {
            for (u16 i = 0; i < _unk1; i++) {
                GSmesh *mesh = mMeshLookup[_unk2[i]];

                // TODO(samm) Revisit this
                GSmaterial *material = mesh->getMaterial();
                if (!material) {
                    continue;
                }

                material->startAnimation(animId, animType, startTime, speed);
                if (arg3) {
                    material->lockAnimation();
                }
            }
        }
    }

    if (!arg4) {
        _UnkAnimData_1 *_unk4 = animData->_1c;
        if (_unk4) {
            u16 _unk5 = animData->_24;
            for (u16 i = 0; i < _unk5; i++, _unk4++) {
                GSnull *node = mNodes[_unk4->_4];
                if (!node) {
                    continue;
                }

                GSparticle *particle =
                    (node->getNodeType() == GS_NODE_PARTICLE) ? static_cast<GSparticle *>(node) : NULL;
                if (!particle) {
                    continue;
                }

                if (fn_80207864(particle->_138) && particle->_unkCondition1()) {
                    particle->_104 &= ~((1 << 1) | (1 << 2));
                } else {
                    f32 _unk6 = _unk4->_0;
                    particle->_104 |= (1 << 0);
                    particle->_104 &= ~((1 << 1) | (1 << 2));
                    particle->_108 = _unk6;
                }
            }
        }

        _UnkAnimData_1 *_unk7 = animData->_20;
        if (_unk7) {
            u16 _unk5 = animData->_26;
            for (u16 i = 0; i < _unk5; i++, _unk7++) {
                GSnull *node = mNodes[_unk7->_4];
                if (!node) {
                    continue;
                }

                // TODO(samm) Revisit the s8 cast
                GSparticle *particle =
                    ((s8)node->getNodeType() == GS_NODE_PARTICLE) ? reinterpret_cast<GSparticle *>(node) : NULL;
                if (!particle) {
                    continue;
                }

                if (particle->_unkCondition1()) {
                    if (fn_80207864(particle->_138)) {
                        f32 _unk8 = _unk7->_0;
                        particle->_104 |= (1 << 1);
                        particle->_104 &= ~(1 << 2);
                        particle->_10c = _unk8;
                    } else {
                        f32 _unk9 = _unk7->_0;
                        particle->_104 |= (1 << 2);
                        particle->_110 = _unk9;
                    }
                }
            }
        }
    }
}

// TODO Blends to animId on every node, either at once with blendFactor or over a
// transition of length blendFactor
void GSobject::fn_801F5364(u16 animId,
                           u32 animType,
                           f32 startTime,
                           f32 speed,
                           bool useTransition,
                           bool arg5,
                           bool lock,
                           f32 blendFactor,
                           bool blendRotationModelSpace,
                           bool blendScaleLinear) {
    GSanimationData *animData;
    if (!mData) {
        animData = NULL;
    } else if (animId >= mData->mAnimCount) {
        animData = NULL;
    } else {
        animData = &mData->mAnimList[animId];
    }

    if (!animData) {
        return;
    }
    if (!animData->_29) {
        return;
    }

    mBlendAnimId = animId;
    mBlendAnimType = animType;
    mBlendAnimTime = startTime;
    mBlendAnimLength = animData->mLength;
    mBlendAnimSpeed = speed;

    if (useTransition) {
        if (animType == GS_ANIM_TYPE_ONESHOT && blendFactor > mBlendAnimLength - EPSILON) {
            blendFactor = mBlendAnimLength - EPSILON;
        }

        mFlags |= (1 << 5);
        if (arg5) {
            mFlags |= (1 << 6);
        } else {
            mFlags &= ~(1 << 6);
        }

        mTransitionLength = blendFactor;
        mAnimBlendFactor = 0.f;
    } else {
        mFlags &= ~((1 << 5) | (1 << 6));
        mAnimBlendFactor = blendFactor;
        mTransitionLength = 0.f;
    }

    u16 _unk1 = animData->_18;
    u16 *_unk2 = animData->_10;

    if (!_unk1 || !_unk2) {
        for (u16 i = 0; i < mNodeCount; i++) {
            GSnull *node = mNodes[i];
            if (!node) {
                continue;
            }

            node->blendAnimation(animId, animType, startTime, speed, mAnimBlendFactor);
            node->setBlendRotationModelSpace(blendRotationModelSpace);
            node->setBlendScaleLinear(blendScaleLinear);
            if (lock) {
                node->lockAnimation();
            }
        }
    } else {
        for (u16 i = 0; i < _unk1; i++) {
            GSnull *node = mNodes[_unk2[i]];
            if (!node) {
                continue;
            }

            node->blendAnimation(animId, animType, startTime, speed, mAnimBlendFactor);
            node->setBlendRotationModelSpace(blendRotationModelSpace);
            node->setBlendScaleLinear(blendScaleLinear);
            if (lock) {
                node->lockAnimation();
            }
        }
    }

    _UnkAnimData_1 *_unk4 = animData->_1c;
    if (_unk4) {
        u16 _unk5 = animData->_24;
        for (u16 i = 0; i < _unk5; i++, _unk4++) {
            GSnull *node = mNodes[_unk4->_4];
            if (!node) {
                continue;
            }

            GSparticle *particle = (node->getNodeType() == GS_NODE_PARTICLE) ? static_cast<GSparticle *>(node) : NULL;
            if (!particle) {
                continue;
            }

            if (fn_80207864(particle->_138) && particle->_unkCondition1()) {
                particle->_104 &= ~((1 << 1) | (1 << 2));
            } else {
                f32 _unk6 = _unk4->_0;
                particle->_104 |= (1 << 0);
                particle->_104 &= ~((1 << 1) | (1 << 2));
                particle->_108 = _unk6;
            }
        }
    }

    _UnkAnimData_1 *_unk7 = animData->_20;
    if (_unk7) {
        u16 _unk5 = animData->_26;
        for (u16 i = 0; i < _unk5; i++, _unk7++) {
            GSnull *node = mNodes[_unk7->_4];
            if (!node) {
                continue;
            }

            GSparticle *particle = (node->getNodeType() == GS_NODE_PARTICLE) ? static_cast<GSparticle *>(node) : NULL;
            if (!particle) {
                continue;
            }

            if (particle->_unkCondition1()) {
                if (fn_80207864(particle->_138)) {
                    f32 _unk8 = _unk7->_0;
                    particle->_104 |= (1 << 1);
                    particle->_104 &= ~(1 << 2);
                    particle->_10c = _unk8;
                } else {
                    f32 _unk9 = _unk7->_0;
                    particle->_104 |= (1 << 2);
                    particle->_110 = _unk9;
                }
            }
        }
    }
}

// TODO Stops all animations
void GSobject::fn_801F5814() {
    for (u16 i = 0; i < mNodeCount; i++) {
        if (mNodes[i]) {
            mNodes[i]->stopAnimation();
        }
    }

    for (u16 i = 0; i < mMeshCount; i++) {
        mMeshLookup[i]->stopAnimation();
    }

    mBaseAnimId = GS_ANIM_NULL;
    mBlendAnimId = GS_ANIM_NULL;
    mAnimBlendFactor = 0.f;
    mTransitionLength = 1.f;
}

// TODO Unlocks all animations
void GSobject::fn_801F58FC() {
    for (u16 i = 0; i < mNodeCount; i++) {
        if (mNodes[i]) {
            mNodes[i]->unlockAnimation();
        }
    }

    for (u16 i = 0; i < mMeshCount; i++) {
        mMeshLookup[i]->unlockAnimation();
    }
}

void GSobject::clearAnimation() {
    for (u16 i = 0; i < mNodeCount; i++) {
        if (mNodes[i]) {
            mNodes[i]->clearAnimation();
        }
    }

    for (u16 i = 0; i < mMeshCount; i++) {
        mMeshLookup[i]->clearAnimation();
    }

    mBaseAnimId = GS_ANIM_NULL;
    mBlendAnimId = GS_ANIM_NULL;
    mAnimBlendFactor = 0.f;
    mTransitionLength = 1.f;
}

// TODO Restarts all particles
void GSobject::fn_801F5A9C() {
    for (u16 i = 0; i < mParticleCount; i++) {
        GSparticle *particle = getParticle(i);
        if (particle) {
            particle->_104 |= (1 << 2);
            particle->_110 = 0.f;
            particle->_104 |= (1 << 0);
            particle->_104 &= ~((1 << 1) | (1 << 2));
            particle->_108 = 0.f;
        }
    }
}

// TODO Returns the furthest base animation progress
f32 GSobject::fn_801F5B44() {
    f32 maxProgress = 0.f;

    for (u16 i = 0; i < mNodeCount; i++) {
        GSnull *node = mNodes[i];
        if (node) {
            f32 progress = node->getAnimProgress();
            if (progress > maxProgress) {
                maxProgress = progress;
            }
        }
    }

    for (u16 i = 0; i < mMeshCount; i++) {
        GSmaterial *material = mMeshLookup[i]->getMaterial();
        if (material) {
            f32 progress = material->getAnimProgress();
            if (progress > maxProgress) {
                maxProgress = progress;
            }
        }
    }

    return maxProgress;
}

// TODO Returns the furthest blend animation progress
f32 GSobject::fn_801F5C60() {
    f32 maxProgress = 0.f;

    for (u16 i = 0; i < mNodeCount; i++) {
        GSnull *node = mNodes[i];
        if (node) {
            f32 progress = node->getBlendAnimProgress();
            if (progress > maxProgress) {
                maxProgress = progress;
            }
        }
    }

    return maxProgress;
}

void GSobject::stepAnimTransition(f32 deltaTime) {
    if (mBaseAnimId != GS_ANIM_NULL) {
        mBaseAnimTime += deltaTime;
    }

    if (mBlendAnimId == GS_ANIM_NULL) {
        return;
    }

    mBlendAnimTime += deltaTime;

    if ((mFlags & (1 << 5))) {
        if (mBlendAnimTime < mTransitionLength - EPSILON) {
            mAnimBlendFactor = mBlendAnimTime / mTransitionLength;
        } else {
            mAnimBlendFactor = 1.f;
            if ((mFlags & (1 << 6))) {
                startAnimation(mBlendAnimId, mBlendAnimType, mBlendAnimTime, mBlendAnimSpeed, false, false, true);
            }
            return;
        }
    }

    for (u16 i = 0; i < mNodeCount; i++) {
        if (mNodes[i]) {
            mNodes[i]->setBlendFactor(mAnimBlendFactor);
        }
    }
}

// TODO Whether the base animation is still playing
bool GSobject::fn_801F5DB4() {
    if (mBaseAnimId == GS_ANIM_NULL) {
        return false;
    }

    for (u16 i = 0; i < mNodeCount; i++) {
        GSnull *node = mNodes[i];
        if (node && node->isAnimPlaying()) {
            return true;
        }
    }

    for (u16 i = 0; i < mMeshCount; i++) {
        GSmaterial *material = mMeshLookup[i]->getMaterial();
        if (material && material->isAnimPlaying()) {
            return true;
        }
    }

    return false;
}

// TODO Whether the blend animation is still playing
bool GSobject::fn_801F5EBC() {
    if (mBlendAnimId == GS_ANIM_NULL) {
        return false;
    }

    for (u16 i = 0; i < mNodeCount; i++) {
        GSnull *node = mNodes[i];
        if (node && node->isBlendAnimPlaying()) {
            return true;
        }
    }

    return false;
}

// TODO Whether every base animation has finished
bool GSobject::fn_801F5F4C() {
    for (u16 i = 0; i < mNodeCount; i++) {
        GSnull *node = mNodes[i];
        if (node && !node->isAnimFinished()) {
            return false;
        }
    }

    for (u16 i = 0; i < mMeshCount; i++) {
        GSmaterial *material = mMeshLookup[i]->getMaterial();
        if (material && !material->isAnimFinished()) {
            return false;
        }
    }

    return true;
}

// TODO Changes the type of the base animation
void GSobject::fn_801F6070(u32 animType) {
    for (u16 i = 0; i < mNodeCount; i++) {
        if (mNodes[i]) {
            mNodes[i]->setAnimType(animType);
        }
    }

    for (u16 i = 0; i < mMeshCount; i++) {
        mMeshLookup[i]->setAnimType(animType);
    }

    mBaseAnimType = animType;
}

// TODO Sets GSmaterial::_26 on every mesh
void GSobject::fn_801F611C(u32 value) {
    for (s32 i = 0; i < mMeshCount; i++) {
        GSmaterial *material = mMeshLookup[i]->getMaterial();
        if (material) {
            material->set_26(value);
        }
    }
}

// TODO Sets GSmaterial::_27 on every mesh
void GSobject::fn_801F6158(bool value) {
    for (s32 i = 0; i < mMeshCount; i++) {
        GSmaterial *material = mMeshLookup[i]->getMaterial();
        if (material) {
            material->set_27(value);
        }
    }
}

// TODO Sets the colour of the object and of every material
void GSobject::fn_801F6194(const GScolor<u8> &color) {
    _148 = color;
    for (s32 i = 0; i < mMeshCount; i++) {
        GSmaterial *material = mMeshLookup[i]->getMaterial();
        if (material) {
            material->setBaseColor(color);
        }
    }
}

// TODO Sets GSmaterial::_2c on every mesh
void GSobject::fn_801F620C(const GScolor<u8> &color) {
    for (s32 i = 0; i < mMeshCount; i++) {
        GSmaterial *material = mMeshLookup[i]->getMaterial();
        if (material) {
            material->set_2c(color);
        }
    }
}

// TODO Replaces the material of the meshes created with the named material
void GSobject::fn_801F6264(const char *name, GSmaterial *material) {
    for (s32 i = 0; i < mMeshCount; i++) {
        GSmaterial *origMaterial = mMeshLookup[i]->get_c();
        if (!origMaterial) {
            continue;
        }

        const char *origName = origMaterial->getName();
        if (origName && strcmp(name, origName) == 0) {
            mMeshLookup[i]->setMaterial(material);
            if (material) {
                material->fn_801ECBA8();
            }
        }
    }
}

// TODO Restores the material of the meshes created with the named material
void GSobject::fn_801F6304(const char *name) {
    for (s32 i = 0; i < mMeshCount; i++) {
        GSmaterial *origMaterial = mMeshLookup[i]->get_c();
        if (!origMaterial) {
            continue;
        }

        const char *origName = origMaterial->getName();
        if (origName && strcmp(name, origName) == 0) {
            mMeshLookup[i]->_unkFunc_1();
        }
    }
}

void GSobject::fn_801F6390() {
    for (s32 i = 0; i < mMeshCount; i++) {
        mMeshLookup[i]->_unkFunc_1();
    }
}

// TODO Calls GSmodel::set_104Bit4 on every model
void GSobject::fn_801F63C4(bool enable) {
    for (u16 i = 0; i < mModelCount; i++) {
        GSmodel *model = getModel(i);
        if (model) {
            model->set_104Bit4(enable);
        }
    }
}

// TODO Sets GSmodel::_134 on every model
void GSobject::fn_801F64DC(const GScolor<u8> &color) {
    for (u16 i = 0; i < mModelCount; i++) {
        GSmodel *model = getModel(i);
        if (model) {
            model->set_134(color);
        }
    }
}

// TODO Sets GSmodel::_130 on every model
void GSobject::fn_801F6588(f32 value) {
    for (u16 i = 0; i < mModelCount; i++) {
        GSmodel *model = getModel(i);
        if (model) {
            model->set_130(value);
        }
    }
}

inline void GSobject::calcBoundingBox() {
    // TODO(samm) This reversing of components seems wrong but inlines didn't work
    mBoundingBox.mMin.z = _UNK_MAX;
    mBoundingBox.mMin.y = _UNK_MAX;
    mBoundingBox.mMin.x = _UNK_MAX;
    mBoundingBox.mMax.z = _UNK_MIN;
    mBoundingBox.mMax.y = _UNK_MIN;
    mBoundingBox.mMax.x = _UNK_MIN;

    GSmodel *model;
    for (u16 i = 0; i < mModelCount; i++) {
        model = getModel(i);
        if (model && model->fn_801F3CE0()) {
            GSmath::expandBoundingBox(&mBoundingBox, model->getBoundingBox());
        }
    }

    if ((mBoundingBox.mMin.x > 0.f && mBoundingBox.mMax.x < 0.f) ||
        (mBoundingBox.mMin.y > 0.f && mBoundingBox.mMax.y < 0.f) ||
        (mBoundingBox.mMin.z > 0.f && mBoundingBox.mMax.z < 0.f)) {
        mBoundingBox.mMin.set(-EPSILON, -EPSILON, -EPSILON);
        mBoundingBox.mMax.set(EPSILON, EPSILON, EPSILON);
    }
}

void GSobject::init() {
    clearAnimation();
    fn_801F6390();

    GSnull *rootNode = getRootNode();
    if (rootNode) {
        rootNode->initTransform(true);
    }

    if (mData->mBoundingBox) {
        mBoundingBox.mMin = mData->mBoundingBox->mMin;
        mBoundingBox.mMax = mData->mBoundingBox->mMax;
        mCenter = GSmath::calcBoundingBoxCenter(&mBoundingBox);
    } else {
        calcBoundingBox();
    }
}

void GSobject::update(f32 deltaTime, bool updateNodes) {
    if ((mFlags & (1 << 4))) {
        deltaTime = 0.f;
    }

    stepAnimTransition(deltaTime);

    if (updateNodes) {
        GSnull *rootNode = getRootNode();
        if (rootNode) {
            rootNode->update(deltaTime);
        }
    }

    if (!mData->mBoundingBox) {
        calcBoundingBox();
    }

    mCenter = GSmath::calcBoundingBoxCenter(&mBoundingBox);

    const GSmtx *_unk1;
    if (mNodes && mNodes[0]) {
        _unk1 = mNodes[0]->getTransform();
    } else {
        _unk1 = &lbl_804932B0;
    }

    GSmtx _unk2 = _unk1->inverse();

    if (_2c && _ee) {
        _UnkObjectStruct_2 *_unk3 = *_2c;
        for (u32 i = 0; i < 8; i++, _unk3++) {
            if (!_unk3->_0) {
                continue;
            }
            if (!_unk3->fn_801F8368(&_unk2, deltaTime)) {
                _ee--;
            }
        }
    }
}

// TODO Renders the shadow of the object and its children from light into _44
// (and _48), and sets up the matrices that project it
bool GSobject::fn_801F6AFC(GScamera *camera, GSlight *light) {
    GSvec points[16];
    GSvec projected[16];
    GSvec size;
    GSvec lightPos;
    GSvec lightDir;
    GSvec side;
    GSvec up;
    GSvec proj;
    GSvec center;
    GSvec offset;
    GSvec min;
    GSvec max;

    if (!checkFlag(1 << 0)) {
        return false;
    }
    if (!_44) {
        return false;
    }

    lightDir = light->fn_801E6A94(&mCenter);
    VECNormalize(&lightDir, &lightDir);

    side = lightDir.cross(&GSmath::sYAxis);

    f32 x = side.x;
    f32 y = side.y;
    f32 z = side.z;

    bool parallel;
    if (!(x < EPSILON && x > -EPSILON && y < EPSILON && y > -EPSILON && z < EPSILON && z > -EPSILON)) {
        parallel = false;
    } else {
        parallel = true;
    }

    if (parallel) {
        side = lightDir.cross(&GSmath::sZAxis);
    }

    VECNormalize(&side, &side);

    up = side.cross(&lightDir);

    GSboundingBox bbox = mBoundingBox;
    for (GSlistNode *node = _38.mHead; node; node = node->sll.mNext) {
        GSmath::expandBoundingBox(&bbox, &static_cast<GSobject *>(node->mData)->mBoundingBox);
    }

    lightPos = light->fn_801E6944();

    GSvec *corner = GSmath::fn_80220AF0(&bbox);
    min.set(1e18f, 1e18f, 1e18f);
    max.set(-1e18f, -1e18f, -1e18f);
    for (u16 i = 0; i < 8; i++, corner++) {
        proj.x = VECDotProduct(corner, &side);
        proj.y = VECDotProduct(corner, &up);
        proj.z = VECDotProduct(corner, &lightDir);

        if (proj.x < min.x) {
            min.x = proj.x;
        }
        if (proj.x > max.x) {
            max.x = proj.x;
        }
        if (proj.y < min.y) {
            min.y = proj.y;
        }
        if (proj.y > max.y) {
            max.y = proj.y;
        }
        if (proj.z < min.z) {
            min.z = proj.z;
        }
        if (proj.z > max.z) {
            max.z = proj.z;
        }

        points[i * 2] = *corner;
        offset = *corner - lightPos;
        offset *= 1.f / ensure_nonzero(abs(offset.y));
        offset *= 1.25f * abs(corner->y);
        points[i * 2 + 1] = *corner + offset;
        points[i * 2 + 1] += offset;
    }

    bool visible = false;
    Unk80242A00 *target = static_cast<Unk80242A00 *>(GSrenderTarget::findTarget(2));
    if (target) {
        f32 viewport[6];
        viewport[4] = 0.f;
        viewport[5] = 1.f;

        GScamera *targetCamera = target->getCamera(0);
        if (targetCamera) {
            target->fn_80242BF4(0, &viewport[0], &viewport[1], &viewport[2], &viewport[3]);
            switch (GSrender::sInstance->fn_80232FB8(viewport, targetCamera, projected, points, 16)) {
                case 1:
                case 2:  visible = GSrender::sInstance->fn_80233220(viewport, projected, 16) != 0; break;
                case 0:  visible = false; break;
                default: visible = true; break;
            }
        }

        if (!visible && target->_20) {
            targetCamera = target->getCamera(1);
            if (targetCamera) {
                target->fn_80242BF4(1, &viewport[0], &viewport[1], &viewport[2], &viewport[3]);
                switch (GSrender::sInstance->fn_80232FB8(viewport, targetCamera, projected, points, 16)) {
                    case 1:
                    case 2:  visible = GSrender::sInstance->fn_80233220(viewport, projected, 16) != 0; break;
                    case 0:  visible = false; break;
                    default: visible = true; break;
                }
            }
        }
    }

    if (!visible) {
        return false;
    }

    center = GSmath::calcBoundingBoxCenter(&bbox);

    size = max - min;
    f32 depth = size.z;
    f32 halfWidth = 0.5f * ((size.x > size.y) ? size.x : size.y);
    if ((halfWidth < EPSILON && halfWidth > -EPSILON) || (depth < EPSILON && depth > -EPSILON)) {
        return false;
    }

    f32 near = 0.5f * depth;
    switch (light->mType) {
        case GS_LIGHT_NODE_DIRECTIONAL:
            lightPos = center - lightDir * near;

            camera->_168 = -halfWidth;
            camera->_16c = halfWidth;
            camera->_170 = -halfWidth;
            camera->_174 = halfWidth;
            camera->_17c = 0.f;
            camera->_180 = depth;
            camera->_104 = (camera->_104 & ~CAMERA_PROJECTION_MASK) | GS_CAMERA_ORTHO | CAMERA_FLAG_PROJECTION_DIRTY;
            MTXLightOrtho(mRotationMtx, halfWidth, -halfWidth, -halfWidth, halfWidth, 0.5f, 0.5f, 0.5f, 0.5f);

            if (checkFlag(1 << 2)) {
                f32 scale = -1.f / depth;
                mScaleMtx(2, 2) = 0.f;
                mScaleMtx(0, 3) = -0.f;
                mScaleMtx(0, 2) = scale;
                mScaleMtx(2, 3) = 1.f;
                mScaleMtx(1, 2) = mScaleMtx(0, 2) * 0.0625f;
                mScaleMtx(1, 3) = mScaleMtx(0, 3) * 0.0625f;
            }
            break;
        default:
            lightPos = light->fn_801E6944();
            near = (center - lightPos).dot(lightDir) - near;
            if (near < 0.f) {
                return false;
            }

            camera->_168 = -halfWidth;
            camera->_16c = halfWidth;
            camera->_170 = -halfWidth;
            camera->_174 = halfWidth;
            camera->_17c = near;
            camera->_180 = near + depth;
            camera->_104 = (camera->_104 & ~CAMERA_PROJECTION_MASK) | GS_CAMERA_FRUSTUM | CAMERA_FLAG_PROJECTION_DIRTY;
            MTXLightFrustum(mRotationMtx, halfWidth, -halfWidth, -halfWidth, halfWidth, near, 0.5f, 0.5f, 0.5f, 0.5f);

            if (checkFlag(1 << 2)) {
                f32 far = near + depth;
                mScaleMtx(2, 2) = 1.f;
                mScaleMtx(0, 2) = far / depth;
                mScaleMtx(2, 3) = 0.f;
                mScaleMtx(0, 3) = (near * far) / depth;
                mScaleMtx(1, 2) = mScaleMtx(0, 2) * 0.0625f;
                mScaleMtx(1, 3) = mScaleMtx(0, 3) * 0.0625f;
            }
            break;
    }

    u16 width = _44->getWidth();
    u16 height = _44->getHeight();
    GSrender::sInstance->fn_80235204(1, 1.f, 1.f, u16tof32(width) - 2.f, u16tof32(height) - 2.f);
    GSrender::sInstance->fn_80235178(1, 1, 1, (u16)(width - 2), (u16)(height - 2));

    camera->setLookAt(lightPos, up, lightPos + lightDir);
    camera->_104 &= ~CAMERA_FLAG_WIDESCREEN;
    GSrender::sInstance->fn_802332DC(camera);
    MTXCopy(*camera->get_1d4(), mPositionMtx);

    sLastMeshRenderSettings = NULL;
    lbl_8063F3AC = NULL;
    lbl_8063F3B0 = 0;

    bool drawn = false;
    u16 modelCount = mModelCount;
    for (u16 i = 0; i < modelCount; i++) {
        GSmodel *model = getModel(i);
        if (!model) {
            break;
        }
        if (model->fn_801F0FD8(camera, false)) {
            drawn = true;
        }
    }
    for (GSlistNode *node = _38.mHead; node; node = node->sll.mNext) {
        GSobject *child = static_cast<GSobject *>(node->mData);
        if (!child->checkFlag(1 << 0)) {
            continue;
        }
        u16 childModelCount = child->mModelCount;
        for (u16 i = 0; i < childModelCount; i++) {
            GSmodel *model = child->getModel(i);
            if (!model) {
                break;
            }
            if (model->fn_801F0FD8(camera, false)) {
                drawn = true;
            }
        }
    }

    GSrender::sInstance->setNumTevStages(1);
    GSrender::sInstance->setNumChannels(1);
    GSrender::sInstance->setNumTexGens(0);
    GSrender::sInstance->configureColorChannel(0,
                                               (1 << 1) | (1 << 0),
                                               GX_SRC_REG,
                                               GX_SRC_REG,
                                               0,
                                               NULL,
                                               GX_AF_NONE,
                                               GX_DF_NONE);
    GSrender::sInstance->setIndTexStageDirect(0);
    GSrender::sInstance->setTevSwapMode(0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GSrender::sInstance->setTevStage(0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, 0);
    GSrender::sInstance->setTevColorOp(0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GSrender::sInstance->setTevColorIn(0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASA);
    GSrender::sInstance->setTevAlphaOp(0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GSrender::sInstance->setTevAlphaIn(0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);

    modelCount = mModelCount;
    for (u16 i = 0; i < modelCount; i++) {
        GSmodel *model = getModel(i);
        if (!model) {
            break;
        }
        if (model->fn_801F0FD8(camera, true)) {
            drawn = true;
        }
    }
    for (GSlistNode *node = _38.mHead; node; node = node->sll.mNext) {
        GSobject *child = static_cast<GSobject *>(node->mData);
        if (!child->checkFlag(1 << 0)) {
            continue;
        }
        u16 childModelCount = child->mModelCount;
        for (u16 i = 0; i < childModelCount; i++) {
            GSmodel *model = child->getModel(i);
            if (!model) {
                break;
            }
            if (model->fn_801F0FD8(camera, true)) {
                drawn = true;
            }
        }
    }

    camera->_104 |= CAMERA_FLAG_WIDESCREEN;

    if (drawn) {
        if (_48) {
            GSrender::sInstance->fn_8023F5E8(_48, _48->getTextureFormat(), 0, 0);
        }
        GSrender::sInstance->fn_8023F5E8(_44, _44->getTextureFormat(), 0, 1);
        return true;
    }

    return false;
}

// TODO Adds the enabled lights of the object to GShierarchyModule
void GSobject::fn_801F79CC() {
    if (mParentScene && mParentScene->getEnvData()) {
        return;
    }

    bool changed = false;
    u16 lightCount = getLightCount();
    for (u16 i = 0; i < lightCount; i++) {
        GSlight *light = getLight(i);
        if (light && light->checkLightFlag(1 << 0)) {
            GShierarchyModule::registerLight(light);
            changed = true;
        }
    }

    if (_40) {
        GShierarchyModule::registerLight(_40);
        changed = true;
    }

    if (changed) {
        GShierarchyModule::sInstance->fn_802010E0();
    }
}

// TODO Removes the lights of the object from GShierarchyModule
void GSobject::fn_801F7BB0() {
    if (mParentScene && mParentScene->getEnvData()) {
        return;
    }

    bool changed = false;
    u16 lightCount = getLightCount();
    for (u16 i = 0; i < lightCount; i++) {
        GSlight *light = getLight(i);
        if (light) {
            GShierarchyModule::unregisterLight(light);
            changed = true;
        }
    }

    if (_40) {
        GShierarchyModule::unregisterLight(_40);
        changed = true;
    }

    if (changed) {
        GShierarchyModule::sInstance->fn_802010E0();
    }
}

// TODO Draws the models of the object
void GSobject::fn_801F7DEC(GScamera *camera, bool arg1) {
    if (!checkFlag(1 << 0)) {
        return;
    }
    if (!mModelList.mHead) {
        return;
    }
    if (_3c && _3c != camera) {
        return;
    }

    GSrenderPass *renderPass = GSrenderPass::getActiveRenderPass();
    switch (renderPass ? renderPass->get_0() : 0) {
        case 5:
            if (!(mFlags & (1 << 7))) {
                return;
            }
            break;
        case 7:
            if ((mFlags & (1 << 7))) {
                return;
            }
            break;
        case 8:  break;
        default: return;
    }

    if (!GSmath::fn_80220B18(&mBoundingBox)) {
        return;
    }

    fn_801F79CC();

    if ((mFlags & (1 << 8))) {
        GSrender::sInstance->pushScissor();
        GSrender::sInstance->fn_80235178(1, _14c_0, _14c_1, _150_0, _150_1);
    }

    if (arg1 || !(mData->_a & (1 << 0))) {
        for (GSlistNode *node = mModelList.mHead; node; node = node->dll.mNext) {
            static_cast<GSmodel *>(node->mData)->fn_801F0B50(camera);
        }
    } else {
        for (GSlistNode *node = mModelList.mTail; node; node = node->dll.mPrev) {
            static_cast<GSmodel *>(node->mData)->fn_801F0B50(camera);
        }
    }

    if ((mFlags & (1 << 8))) {
        GSrender::sInstance->popScissor();
    }

    fn_801F7BB0();
}

// TODO Draws the models of the object with GSmodel::fn_801F0B7C
void GSobject::fn_801F7FEC(GScamera *camera, bool arg1) {
    if (!mModelList.mHead) {
        return;
    }
    if (_3c && _3c != camera) {
        return;
    }

    if (!GSmath::fn_80220B18(&mBoundingBox)) {
        return;
    }

    fn_801F79CC();

    if ((mFlags & (1 << 8))) {
        GSrender::sInstance->pushScissor();
        GSrender::sInstance->fn_80235178(1, _14c_0, _14c_1, _150_0, _150_1);
    }

    bool visible = checkFlag(1 << 0);
    mFlags |= (1 << 0);

    if (arg1 || !(mData->_a & (1 << 0))) {
        for (GSlistNode *node = mModelList.mHead; node; node = node->dll.mNext) {
            static_cast<GSmodel *>(node->mData)->fn_801F0B7C(camera, arg1);
        }
    } else {
        for (GSlistNode *node = mModelList.mTail; node; node = node->dll.mPrev) {
            static_cast<GSmodel *>(node->mData)->fn_801F0B7C(camera, arg1);
        }
    }

    if (visible) {
        mFlags |= (1 << 0);
    } else {
        mFlags &= ~(1 << 0);
    }

    if ((mFlags & (1 << 8))) {
        GSrender::sInstance->popScissor();
    }

    fn_801F7BB0();
}

// TODO Draws the models of the object with GSmodel::fn_801F113C
void GSobject::fn_801F81B4(GScamera *camera) {
    if (!checkFlag(1 << 0)) {
        return;
    }
    if (!mModelList.mHead) {
        return;
    }
    if (!(mFlags & (1 << 2))) {
        return;
    }
    if (_3c && _3c != camera) {
        return;
    }

    GSrenderPass *renderPass = GSrenderPass::getActiveRenderPass();
    switch (renderPass ? renderPass->get_0() : 0) {
        case 5:
            if (!(mFlags & (1 << 7))) {
                return;
            }
            break;
        case 7:
            if ((mFlags & (1 << 7))) {
                return;
            }
            break;
        case 8:  break;
        default: return;
    }

    if (!GSmath::fn_80220B18(&mBoundingBox)) {
        return;
    }

    if ((mFlags & (1 << 8))) {
        GSrender::sInstance->pushScissor();
        GSrender::sInstance->fn_80235178(1, _14c_0, _14c_1, _150_0, _150_1);
    }

    for (GSlistNode *node = mModelList.mHead; node; node = node->dll.mNext) {
        static_cast<GSmodel *>(node->mData)->fn_801F113C(camera);
    }

    if ((mFlags & (1 << 8))) {
        GSrender::sInstance->popScissor();
    }
}

bool _UnkObjectStruct_2::fn_801F8368(const GSmtx *invRootMtx, f32 deltaTime) {
    if (_3e) {
        _34 -= deltaTime;
        if (_34 < EPSILON) {
            _0 = NULL;
            return false;
        }
    }

    GSvec2 halfSize = _2c * 0.5f;

    GSnull *node = _4;
    if (node) {
        _8 = getMtxColumn(*node->getTransform(), 3);
        invRootMtx->multVec(_8, _8);
        _14 = getMtxColumn(*node->getTransform(), 2);
        invRootMtx->multVecSR(_14, _14);
    }

    GSvec up;
    GSvec side;
    GSvec offset;

    side = _14.cross(&GSmath::sYAxis);

    if (side.isZero()) {
        side = _14.cross(&GSmath::sZAxis);
    }

    side.normalize();

    up = side.cross(&_14);

    if (!(_28 < EPSILON && _28 > -EPSILON)) {
        GSquat rotation;
        rotation.setRotAxisRad(_14, _28);
        GSmath::rotateVecByQuat(&up, &rotation);
    }

    offset = side * _20;
    offset += up * _24;

    _40.lookAt(_8 + offset, up, _8 + _14 + offset);
    GSmtx projMtx;
    projMtx.lightOrtho(-halfSize.y, halfSize.y, halfSize.x, -halfSize.x, 0.5f, 0.5f, 0.5f, 0.5f);

    _40 = _40 * *invRootMtx;
    _40.preConcat(projMtx);

    return true;
}

// TODO Takes a free entry of _2c, or the one with the least time left, for node
u8 GSobject::fn_801F8674(GStexture *texture, GSnull *node, u8 arg2) {
    if (!_2c) {
        return 0xff;
    }
    if (!texture) {
        return 0xff;
    }

    _UnkObjectStruct_2 *curr = *_2c;
    _UnkObjectStruct_2 *slot = curr;
    for (u32 i = 0; i < 8; i++, curr++) {
        if (!curr->_0) {
            _ee++;
            slot = curr;
            break;
        }
        if (curr->_34 / curr->_38 < slot->_34 / slot->_38) {
            slot = curr;
        }
    }

    const GSmtx *rootMtx;
    if (mNodes && mNodes[0]) {
        rootMtx = mNodes[0]->getTransform();
    } else {
        rootMtx = &lbl_804932B0;
    }

    GSmtx invRootMtx;
    MTXInverse(*rootMtx, invRootMtx);

    slot->_0 = texture;
    slot->_4 = node;
    slot->_8 = getMtxColumn(*node->getTransform(), 3);
    MTXMultVec(invRootMtx, &slot->_8, &slot->_8);
    slot->_14 = getMtxColumn(*node->getTransform(), 2);
    MTXMultVecSR(invRootMtx, &slot->_14, &slot->_14);
    slot->_20 = 0.f;
    slot->_24 = 0.f;
    slot->_28 = 0.f;
    slot->_2c.x = 1.f;
    slot->_2c.y = 1.f;
    slot->_3c = 0xff;
    slot->_3d = arg2;
    slot->_34 = slot->_38 = 30.f;
    slot->_3e = 0;

    return slot->_3f;
}

// TODO Takes a free entry of _2c, or the one with the least time left, for a
// fixed position and direction
u8 GSobject::fn_801F88EC(GStexture *texture, const GSvec *pos, const GSvec *dir, u8 arg3) {
    if (!_2c) {
        return 0xff;
    }
    if (!texture) {
        return 0xff;
    }

    _UnkObjectStruct_2 *curr = *_2c;
    _UnkObjectStruct_2 *slot = curr;
    for (u32 i = 0; i < 8; i++, curr++) {
        if (!curr->_0) {
            _ee++;
            slot = curr;
            break;
        }
        if (curr->_34 / curr->_38 < slot->_34 / slot->_38) {
            slot = curr;
        }
    }

    const GSmtx *rootMtx;
    if (mNodes && mNodes[0]) {
        rootMtx = mNodes[0]->getTransform();
    } else {
        rootMtx = &lbl_804932B0;
    }

    GSmtx invRootMtx;
    MTXInverse(*rootMtx, invRootMtx);

    slot->_0 = texture;
    slot->_4 = NULL;
    slot->_8 = invRootMtx * *pos;
    slot->_14 = invRootMtx.multVecSR(*dir);
    slot->_20 = 0.f;
    slot->_24 = 0.f;
    slot->_28 = 0.f;
    slot->_2c.x = 1.f;
    slot->_2c.y = 1.f;
    slot->_3c = 0xff;
    slot->_3d = arg3;
    slot->_34 = slot->_38 = 30.f;
    slot->_3e = 0;

    return slot->_3f;
}

void GSobject::fn_801F8B40(u8 index, const GSvec2 *value) {
    if (_2c && index < 8) {
        _UnkObjectStruct_2 *entry = &(*_2c)[index];
        entry->_20 = value->x;
        entry->_24 = value->y;
    }
}

void GSobject::fn_801F8B70(u8 index, const GSvec2 *value) {
    if (_2c && index < 8) {
        _UnkObjectStruct_2 *entry = &(*_2c)[index];
        entry->_2c.x = value->x;
        entry->_2c.y = value->y;
    }
}

void GSobject::fn_801F8BA0(u8 index, u8 value) {
    if (_2c && index < 8) {
        (*_2c)[index]._3c = value;
    }
}

void GSobject::fn_801F8BC4(u8 index) {
    if (_2c && index < 8) {
        (*_2c)[index]._0 = NULL;
    }
}

// TODO Draws the models again for every active entry of _2c: first the ones with
// _3d set, multiplied into the frame, then the others, added to it
void GSobject::fn_801F8BE8(GScamera *camera) {
    static GXTevKColorSel sKColorSels[8] = {
        GX_TEV_KCSEL_K2_R,
        GX_TEV_KCSEL_K2_G,
        GX_TEV_KCSEL_K2_B,
        GX_TEV_KCSEL_K2_A,
        GX_TEV_KCSEL_K3_R,
        GX_TEV_KCSEL_K3_G,
        GX_TEV_KCSEL_K3_B,
        GX_TEV_KCSEL_K3_A,
    };

    if (!checkFlag(1 << 0)) {
        return;
    }
    if (!mModelList.mHead) {
        return;
    }
    if (!_2c || !_ee) {
        return;
    }
    if (_3c && _3c != camera) {
        return;
    }

    GSrenderPass *renderPass = GSrenderPass::getActiveRenderPass();
    switch (renderPass ? renderPass->get_0() : 0) {
        case 5:
            if (!(mFlags & (1 << 7))) {
                return;
            }
            break;
        case 7:
            if ((mFlags & (1 << 7))) {
                return;
            }
            break;
        case 8:  break;
        default: return;
    }

    if (!GSmath::fn_80220B18(&mBoundingBox)) {
        return;
    }

    if ((mFlags & (1 << 8))) {
        GSrender::sInstance->pushScissor();
        GSrender::sInstance->fn_80235178(1, _14c_0, _14c_1, _150_0, _150_1);
    }

    GXBlendFactor srcFactor = GX_BL_ZERO;
    GXBlendFactor dstFactor = GX_BL_INVSRCCLR;
    u32 multiply = TRUE;
    do {
        GStexture *textures[8];
        u8 alphas[8];

        _UnkObjectStruct_2 *slot = *_2c;
        u8 stageCount = 0;
        GXTevColorArg prevColor = GX_CC_ZERO;
        u8 textureCount = 0;
        for (s32 i = 0; i < 8; i++, slot++) {
            GStexture *texture = slot->_0;
            if (!texture) {
                continue;
            }
            if (slot->_34 < EPSILON) {
                continue;
            }
            if (slot->_3d != multiply) {
                continue;
            }

            u8 texMap = 0xff;
            for (u8 j = 0; j < textureCount; j++) {
                if (textures[j] == texture) {
                    texMap = j;
                    break;
                }
            }
            if (texMap == 0xff) {
                GSrender::sInstance->setTexture(textureCount, texture);
                textures[textureCount] = texture;
                texMap = textureCount++;
            }

            alphas[stageCount] = f32tou8(0.5f + slot->_34 * (u8tof32(slot->_3c) / slot->_38));

            u32 ptTexMtx = stageCount + GS_PTTEX_MTX_0;
            GSrender::sInstance->loadMatrix(ptTexMtx, &slot->_40, true);
            GSrender::sInstance->setTexOffsetEnabled(stageCount, false, false);
            GSrender::sInstance->setTexCoordGen(stageCount, GX_TG_MTX3x4, GX_TG_POS, GS_POS_MTX_0, false, ptTexMtx);

            GSrender::sInstance->setTevSwapMode(stageCount, GX_TEV_SWAP0, GX_TEV_SWAP0);
            GSrender::sInstance->setTevKColorSel(stageCount, sKColorSels[stageCount]);
            GSrender::sInstance->setTevStage(stageCount, stageCount, texMap, 0xff);
            GSrender::sInstance->setTevColorOp(stageCount, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            GSrender::sInstance->setTevColorIn(stageCount, GX_CC_ZERO, GX_CC_TEXC, GX_CC_KONST, prevColor);
            GSrender::sInstance->setTevAlphaOp(stageCount, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
            GSrender::sInstance->setTevAlphaIn(stageCount, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);

            prevColor = GX_CC_CPREV;
            stageCount++;
        }

        if (stageCount) {
            GSrender::sInstance->setTevSwapMode(stageCount, GX_TEV_SWAP0, GX_TEV_SWAP0);
            GSrender::sInstance->setTevStage(stageCount, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, 0);
            GSrender::sInstance->setTevColorOp(stageCount, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            GSrender::sInstance->setTevColorIn(stageCount, GX_CC_ZERO, GX_CC_CPREV, GX_CC_RASC, GX_CC_ZERO);
            GSrender::sInstance->setTevAlphaOp(stageCount, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            GSrender::sInstance->setTevAlphaIn(stageCount, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
            GSrender::sInstance->setBlend(GX_BM_BLEND, srcFactor, dstFactor);

            GScolor<u8> kColor2(alphas[0], alphas[1], alphas[2], alphas[3]);
            GSrender::sInstance->setTevKColor(2, &kColor2);
            if (stageCount > 4) {
                GScolor<u8> kColor3(alphas[4], alphas[5], alphas[6], alphas[7]);
                GSrender::sInstance->setTevKColor(3, &kColor3);
            }

            GSrender::sInstance->setNumTexGens(stageCount);
            GSrender::sInstance->setNumTevStages(stageCount + 1);
            GSrender::sInstance->configureColorChannel(0,
                                                       (1 << 1) | (1 << 0),
                                                       GX_SRC_REG,
                                                       GX_SRC_REG,
                                                       0,
                                                       NULL,
                                                       GX_AF_NONE,
                                                       GX_DF_NONE);
            GSrender::sInstance->setNumChannels(1);

            for (GSlistNode *node = mModelList.mHead; node; node = node->dll.mNext) {
                static_cast<GSmodel *>(node->mData)->fn_801F134C(camera);
            }
        }

        srcFactor = GX_BL_ONE;
        dstFactor = GX_BL_ONE;
        multiply = !multiply;
    } while (!multiply);

    if ((mFlags & (1 << 8))) {
        GSrender::sInstance->popScissor();
    }
}

// TODO Distance of the object from point along dir; see GSmodel::fn_801F19A8
f32 GSobject::fn_801F94C8(const GSvec *point, const GSvec *dir) const {
    GSvec center;
    if (mData->_18->_0) {
        GSnull *rootNode = getRootNode();
        if (rootNode) {
            center = *rootNode->getTransform() * *mData->_18->_0;
        } else {
            center = mCenter;
        }
    } else {
        center = mCenter;
    }

    center -= *point;
    return mData->_18->_4 + VECDotProduct(&center, dir);
}

// TODO Sorts mModelList by GSmodel::fn_801F19A8 from the camera
void GSobject::fn_801F95D8(GScamera *camera) {
    if (!(mData->_a & (1 << 0)) || !mModelList.mHead) {
        return;
    }
    if (mModelList.mHead == mModelList.mTail) {
        return;
    }

    GSvec eye = camera->_1ac;
    GSvec forward = camera->_1c4 - eye;

    GSlistNode *next;
    for (GSlistNode *node = mModelList.mHead; node; node = next) {
        next = node->dll.mNext;

        f32 depth = EPSILON + static_cast<GSmodel *>(node->mData)->fn_801F19A8(&eye, &forward);
        GSlistNode *curr;
        GSlistNode *pos = node;
        for (curr = node->dll.mPrev; curr; curr = curr->dll.mPrev) {
            if (static_cast<GSmodel *>(curr->mData)->fn_801F19A8(&eye, &forward) < depth) {
                break;
            }
            pos = curr;
        }

        if (pos == node) {
            continue;
        }

        GSlistNode *nodePrev = node->dll.mPrev;
        GSlistNode *nodeNext = node->dll.mNext;
        if (nodeNext) {
            nodeNext->dll.mPrev = nodePrev;
        } else {
            mModelList.mTail = nodePrev;
        }
        if (nodePrev) {
            nodePrev->dll.mNext = nodeNext;
        } else {
            mModelList.mHead = nodeNext;
        }

        GSlistNode *posPrev = pos->dll.mPrev;
        pos->dll.mPrev = node;
        node->dll.mNext = pos;
        node->dll.mPrev = posPrev;
        if (posPrev) {
            posPrev->dll.mNext = node;
        } else {
            mModelList.mHead = node;
        }
    }
}

// TODO Registers every volume node with _UnkClass801FA38C
void GSobject::fn_801F9744() {
    u16 count = getVolumeCount();
    for (u16 i = 0; i < count; i++) {
        GSvolumeNode *volume = getVolume(i);
        if (volume) {
            _UnkClass801FA38C::fn_801FA4A0(volume);
        }
    }
}

// TODO Unregisters every volume node from _UnkClass801FA38C
void GSobject::fn_801F9808() {
    u16 count = getVolumeCount();
    for (u16 i = 0; i < count; i++) {
        GSvolumeNode *volume = getVolume(i);
        if (volume) {
            _UnkClass801FA38C::fn_801FA5DC(volume);
        }
    }
}
