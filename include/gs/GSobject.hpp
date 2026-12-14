#pragma once

#include "gs/GSlinkedList.hpp"
#include "gs/GSsceneData.hpp"
#include "gs/scene/GScamera.hpp"
#include "gs/scene/GShierMemObject.hpp"
#include "gs/scene/GSlight.hpp"
#include "gs/scene/GSmodel.hpp"
#include "gs/scene/GSnull.hpp"
#include "gs/scene/GSparticle.hpp"
#include "gs/scene/GSvolume.hpp"

#include <revolution.h>

class GSscene;
class GSmesh;

struct _UnkObjectStruct_3 {
    /* 0x00 */ u8 _pad_0[0xd8];
    /* 0xD8 */ f32 _d8;
    /* 0xDC */ f32 _dc;
    /* 0xE0 */ u8 _pad_e0[0x8];
    /* 0xE8 */ f32 _e8;
    /* 0xEC */ f32 _ec;
    /* 0xF0 */ u8 _pad_f0[0x8];
    /* 0xF8 */ f32 _f8;
    /* 0xFC */ f32 _fc;

    GSvec _unkVec_1() const {
        GSvec _unk1;
        _unk1.x = _d8;
        _unk1.y = _e8;
        _unk1.z = _f8;
        return _unk1;
    }

    GSvec _unkVec_2() const {
        GSvec _unk1;
        _unk1.x = _dc;
        _unk1.y = _ec;
        _unk1.z = _fc;
        return _unk1;
    }
};

// Size: 0x70
struct _UnkObjectStruct_2 {
    /* 0x000 */ GStexture *_0;
    /* 0x004 */ GSnull *_4;
    /* 0x008 */ GSvec _8;
    /* 0x014 */ GSvec _14;
    /* 0x020 */ f32 _20;
    /* 0x024 */ f32 _24;
    /* 0x028 */ f32 _28;
    /* 0x02C */ GSvec2 _2c;
    /* 0x034 */ f32 _34;
    /* 0x038 */ f32 _38;
    /* 0x03C */ u8 _3c;
    /* 0x03D */ u8 _3d;
    /* 0x03E */ u8 _3e;
    /* 0x03F */ u8 _3f;
    /* 0x040 */ GSmtx _40;

    // TODO(samm) Move?
    bool fn_801F8368(const GSmtx *invRootMtx, f32 deltaTime);
};

// Size: 0x154
class GSobject : public GShierMemObject {
    friend struct _UnkModelStruct_1;

private:
    /* 0x000 */ GSscene *mParentScene;
    /* 0x004 */ GSobjectData *mData;
    /* 0x008 */ GSnull **mNodes;
    /* 0x00C */ void *mLookupBuffer;
    /* 0x010 */ u16 *mCameraLookup;
    /* 0x014 */ u16 *mJointLookup;
    /* 0x018 */ u16 *mLightLookup;
    /* 0x01C */ GSmesh **mMeshLookup;
    /* 0x020 */ u16 *mModelLookup;
    /* 0x024 */ u16 *mParticleLookup;
    /* 0x028 */ u16 *mVolumeLookup;
    // TODO(samm) #define the 8
    /* 0x02C */ _UnkObjectStruct_2 (*_2c)[8];
    /* 0x030 */ GSdoublyLinkedList mModelList;
    /* 0x038 */ GSsinglyLinkedList _38;
    /* 0x03C */ GScamera *_3c;
    /* 0x040 */ GSlight *_40;
    /* 0x044 */ GStexture *_44;
    /* 0x048 */ GStexture *_48;
    /* 0x04C */ GSmtx mPositionMtx;
    /* 0x07C */ GSmtx mRotationMtx;
    /* 0x0AC */ GSmtx mScaleMtx;
    /* 0x0DC */ u16 mFlags;
    /* 0x0DE */ u16 mNodeCount;
    /* 0x0E0 */ u16 mCameraCount;
    /* 0x0E2 */ u16 mJointCount;
    /* 0x0E4 */ u16 mLightCount;
    /* 0x0E6 */ u16 mMeshCount;
    /* 0x0E8 */ u16 mModelCount;
    /* 0x0EA */ u16 mParticleCount;
    /* 0x0EC */ u16 mVolumeCount;
    /* 0x0EE */ u16 _ee;
    /* 0x0F0 */ u16 mBaseAnimId;
    /* 0x0F4 */ u32 mBaseAnimType;
    /* 0x0F8 */ f32 mBaseAnimTime;
    /* 0x0FC */ f32 mBaseAnimLength;
    /* 0x100 */ f32 mBaseAnimSpeed;
    /* 0x104 */ u16 mBlendAnimId;
    /* 0x108 */ u32 mBlendAnimType;
    /* 0x10C */ f32 mBlendAnimTime;
    /* 0x110 */ f32 mBlendAnimLength;
    /* 0x114 */ f32 mBlendAnimSpeed;
    /* 0x118 */ f32 mAnimBlendFactor;
    /* 0x11C */ f32 mTransitionLength;
    /* 0x120 */ GSboundingBox mBoundingBox;
    /* 0x13C */ GSvec mCenter;
    /* 0x148 */ GScolor<u8> _148;
    // TODO(samm) Figure out what's going on here
    /* 0x14C */ union {
        u32 _14c;
        struct {
            u16 _14c_0;
            u16 _14c_1;
        };
    };
    /* 0x150 */ union {
        u32 _150;
        struct {
            u16 _150_0;
            u16 _150_1;
        };
    };

    bool fn_801F40E0(GSnull *rootNode);
    void calcBoundingBox();
    void init();

    void registerModel(GSmodel *model) {
        mModelList.append(model);
    }

public:
    GSobject(GSscene *parentScene, GSobjectData *data);
    ~GSobject();

    GSnull *getNode(u16 index) const {
        if (!mNodes) {
            return NULL;
        }
        if (index >= mNodeCount) {
            return NULL;
        }
        return mNodes[index];
    }

    void fn_801F4C98(bool arg0);
    void startAnimation(u16 animId, u32 animType, f32 startTime, f32 speed, bool arg2, bool arg3, bool arg4);
    void fn_801F5364(u16 animId,
                     u32 animType,
                     f32 startTime,
                     f32 speed,
                     bool useTransition,
                     bool arg5,
                     bool lock,
                     f32 blendFactor,
                     bool blendRotationModelSpace,
                     bool blendScaleLinear);
    void fn_801F5814();
    void fn_801F58FC();
    void clearAnimation();
    void fn_801F5A9C();
    f32 fn_801F5B44();
    f32 fn_801F5C60();
    void stepAnimTransition(f32 arg0);
    bool fn_801F5DB4();
    bool fn_801F5EBC();
    bool fn_801F5F4C();
    void fn_801F6070(u32 animType);
    void fn_801F611C(u32 value);
    void fn_801F6158(bool value);
    void fn_801F6194(const GScolor<u8> &color);
    void fn_801F620C(const GScolor<u8> &color);
    void fn_801F6264(const char *name, GSmaterial *material);
    void fn_801F6304(const char *name);
    void fn_801F6390();
    void fn_801F63C4(bool enable);
    void fn_801F64DC(const GScolor<u8> &color);
    void fn_801F6588(f32 value);
    void update(f32 deltaTime, bool updateNodes);
    bool fn_801F6AFC(GScamera *camera, GSlight *light);
    void fn_801F79CC();
    void fn_801F7BB0();
    void fn_801F7DEC(GScamera *camera, bool arg1);
    void fn_801F7FEC(GScamera *camera, bool arg1);
    void fn_801F81B4(GScamera *camera);
    u8 fn_801F8674(GStexture *texture, GSnull *node, u8 arg2);
    u8 fn_801F88EC(GStexture *texture, const GSvec *pos, const GSvec *dir, u8 arg3);
    void fn_801F8B40(u8 index, const GSvec2 *value);
    void fn_801F8B70(u8 index, const GSvec2 *value);
    void fn_801F8BA0(u8 index, u8 value);
    void fn_801F8BC4(u8 index);
    void fn_801F8BE8(GScamera *camera);
    f32 fn_801F94C8(const GSvec *point, const GSvec *dir) const;
    void fn_801F95D8(GScamera *camera);
    void fn_801F9744();
    void fn_801F9808();

    GSscene *getParentScene() const {
        return mParentScene;
    }

    const GSmtx &getPositionMtx() const {
        return mPositionMtx;
    }

    const GSmtx &getRotationMtx() const {
        return mRotationMtx;
    }

    const GSmtx &getScaleMtx() const {
        return mScaleMtx;
    }

    // TODO Name
    GScamera *get_3c() const {
        return _3c;
    }

    // TODO(samm) Name
    GStexture *get_44() const {
        return _44;
    }

    // TODO(samm) Name
    GStexture *get_48() const {
        return _48;
    }

    // TODO(samm) Name?
    bool checkFlag(u16 flag) const {
        return (mFlags & flag) == flag;
    }

    u16 getBaseAnimId() const {
        return mBaseAnimId;
    }

    u16 getBlendAnimId() const {
        return mBlendAnimId;
    }

    GSnull *getRootNode() const {
        return getNode(0);
    }

    u16 getLightCount() const {
        return mLightCount;
    }

    u16 getJointCount() const {
        return mJointCount;
    }

    GSnull *getJoint(u16 index) const {
        u16 *lookup = mJointLookup;
        if (!lookup) {
            return NULL;
        }
        if (index >= mJointCount) {
            return NULL;
        }
        return getNode(lookup[index]);
    }

    GScamera *getCamera(u16 index) const {
        u16 *lookup = mCameraLookup;
        if (!lookup) {
            return NULL;
        }
        if (index >= mCameraCount) {
            return NULL;
        }
        return static_cast<GScamera *>(getNode(lookup[index]));
    }

    GSlight *getLight(u16 index) const {
        u16 *lookup = mLightLookup;
        if (!lookup) {
            return NULL;
        }
        if (index >= mLightCount) {
            return NULL;
        }
        return static_cast<GSlight *>(getNode(lookup[index]));
    }

    GSmodel *getModel(u16 index) const {
        u16 *lookup = mModelLookup;
        if (!lookup) {
            return NULL;
        }
        if (index >= mModelCount) {
            return NULL;
        }
        return static_cast<GSmodel *>(getNode(lookup[index]));
    }

    u16 getParticleCount() const {
        return mParticleCount;
    }

    GSparticle *getParticle(u16 index) const {
        u16 *lookup = mParticleLookup;
        if (!lookup) {
            return NULL;
        }
        if (index >= mParticleCount) {
            return NULL;
        }
        return static_cast<GSparticle *>(getNode(lookup[index]));
    }

    u16 getVolumeCount() const {
        return mVolumeCount;
    }

    GSvolume *getVolume(u16 index) const {
        u16 *lookup = mVolumeLookup;
        if (!lookup) {
            return NULL;
        }
        if (index >= mVolumeCount) {
            return NULL;
        }
        return static_cast<GSvolume *>(getNode(lookup[index]));
    }

    // TODO(samm) Name?
    void addChild(GSobject *child) {
        _38.append(child);
    }

    void removeChild(GSobject *child) {
        _38.remove(child);
    }
};
