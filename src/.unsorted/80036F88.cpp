#include ".unsorted/80036F88.hpp"

#include ".unsorted/80032E60.hpp"
#include ".unsorted/80032FE8.hpp"
#include ".unsorted/8003E03C.hpp"
#include ".unsorted/8003E854.hpp"
#include ".unsorted/800400E8.hpp"
#include ".unsorted/80044F28.hpp"
#include ".unsorted/8004D724.hpp"
#include ".unsorted/8004DE88.hpp"
#include ".unsorted/8021D424.hpp"
#include ".unsorted/8021EA48.hpp"
#include ".unsorted/802233C8.hpp"
#include ".unsorted/8038F1CC.hpp"
#include "gs/GScache.hpp"
#include "gs/GSfile.hpp"
#include "gs/GSfsys.hpp"
#include "gs/GShierarchyModule.hpp"
#include "gs/GSmath.hpp"
#include "gs/GSmem.hpp"
#include "gs/GSobject.hpp"
#include "gs/GSscene.hpp"
#include "gs/GSsceneData.hpp"
#include "gs/GSthread.hpp"
#include "gs/render/GSrenderTarget.hpp"
#include "gs/render/GStexture.hpp"
#include "gs/scene/GSmesh.hpp"

#include <cmath>
#include <stdio.h>
#include <string.h>

#include "common.hpp"

// TODO Defined by gs units that have no declaration for them yet.
extern "C" {
void fn_80203810();
void fn_8023E36C(GStexture *texture, GXTexWrapMode wrapS, GXTexWrapMode wrapT);
}

extern GSvec lbl_8049362C;
// TODO The color white of GSrender.cpp. GSmaterial::fn_801E6F78 reads its first three bytes as flags: red, green and
// blue keep the darker texel.
extern const bool lbl_8063F6A4[4];

// One bit for each of the first 9 animations of Unk80036F88::_004: position, rotation and scale. The code also reads it
// for the 6 others, past its end.
/* 0x8040A3F0 */ static u16 lbl_8040A3F0[] = {0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80, 0x100};

// TODO GSobject, GSnull and GSanimationPlayer have no accessor for these members yet. Only the helpers below read them
// at their offset; they go away once the classes have the accessors.
template <typename T>
static inline T &engineMember(const void *object, u32 offset) {
    return *(T *)((u8 *)object + offset);
}

static inline BOOL hasFlag(const Unk80036F88 *object, u32 flag) {
    return (object->_00 & flag) != 0;
}

static inline u16 &getObjectFlags(GSobject *object) {
    return engineMember<u16>(object, 0xDC);
}

static inline u16 getNodeCount(const GSobject *object) {
    return engineMember<const u16>(object, 0xDE);
}

static inline GSnull **getNodes(GSobject *object) {
    return engineMember<GSnull **>(object, 0x8);
}

static inline GSnull *getNode(const Unk80036F88 *object, u16 index) {
    return object->_C04->getNode(index);
}

static inline u16 getCameraCount(const GSobject *object) {
    return engineMember<const u16>(object, 0xE0);
}

// The same as GSobject::getCamera without its local variable, which changes the registers.
static inline GScamera *getCamera(const GSobject *object, u16 index) {
    if (!engineMember<u16 *const>(object, 0x10)) {
        return NULL;
    }
    if (index >= getCameraCount(object)) {
        return NULL;
    }
    return static_cast<GScamera *>(object->getNode(engineMember<u16 *const>(object, 0x10)[index]));
}

static inline void setObjectCamera(GSobject *object, GScamera *camera) {
    engineMember<GScamera *>(object, 0x3C) = camera;
}

static inline GSboundingBox *getBoundingBox(GSobject *object) {
    return &engineMember<GSboundingBox>(object, 0x120);
}

static inline f32 getHeight(const GSboundingBox *box) {
    if (box == NULL) {
        return 0.f;
    }
    GSvec size;
    size = box->mMax - box->mMin;
    return size.y;
}

static inline GSobjectData *getObjectData(GSobject *object) {
    return engineMember<GSobjectData *>(object, 0x4);
}

static inline GSanimationData *getAnimation(GSobject *object, u16 index) {
    GSobjectData *data = getObjectData(object);
    if (!data) {
        return NULL;
    }
    if (index >= data->mAnimCount) {
        return NULL;
    }
    return &data->mAnimList[index];
}

// The times _4, _8 and mLength by index: the original indexes the three members as an array.
static inline f32 getAnimationTime(const GSanimationData *animation, s32 index) {
    return (&animation->_4)[index];
}

static inline GSmaterial *getMeshMaterial(GSobject *object, u16 index) {
    GSmesh **meshes = engineMember<GSmesh **>(object, 0x1C);
    if (!meshes) {
        return NULL;
    }
    if (index >= engineMember<u16>(object, 0xE6)) {
        return NULL;
    }
    return meshes[index]->getMaterial();
}

// Makes the animation that is blended in the current one.
static inline void startBlendAnimation(GSobject *object) {
    object->startAnimation(object->getBlendAnimId(),
                           engineMember<u32>(object, 0x108),
                           engineMember<f32>(object, 0x10C),
                           engineMember<f32>(object, 0x114),
                           false,
                           false,
                           true);
}

static inline void setBlendFactor(GSobject *object, f32 blendFactor) {
    if (object->fn_801F5EBC() && !(getObjectFlags(object) & 0x20)) {
        engineMember<f32>(object, 0x118) = blendFactor;
    }
}

// The original compares the number of objects as a u16; GSscene::getObjectCount returns a u32.
static inline u16 getSceneObjectCount(GSscene *scene) {
    return scene->getObjectCount();
}

static inline u16 &getNodeFlags(GSnull *node) {
    return engineMember<u16>(node, 0x10);
}

static inline GSnull *getNodeParent(GSnull *node) {
    return engineMember<GSnull *>(node, 0xC0);
}

// The same as GSnull::getIndex, which is not written as in the original: with this one the caller masks the index.
static inline u16 getNodeIndex(const GSnull *node) {
    const GSnodeData *data = engineMember<const GSnodeData *const>(node, 0x1C);
    if (data) {
        return data->mIndex;
    }
    return 0;
}

static inline f32 getNodeData_1c(GSnull *node) {
    GSnodeData *data = engineMember<GSnodeData *>(node, 0x1C);
    return data ? data->_1c : 0.f;
}

static inline void setLocalTranslation(GSnull *node, const GSvec &translation) {
    engineMember<GSvec>(node, 0x20) = translation;
    node->markNeedsUpdate(true);
}

static inline GSquat &getLocalRotation(GSnull *node) {
    if (getNodeFlags(node) & FLAG_UPDATE_LOCAL_ROTATION_QUAT) {
        GSmath::eulerToQuat(&engineMember<GSquat>(node, 0x2C), &engineMember<GSvec>(node, 0x3C));
        getNodeFlags(node) &= ~FLAG_UPDATE_LOCAL_ROTATION_QUAT;
    }
    return engineMember<GSquat>(node, 0x2C);
}

static inline void setLocalRotation(GSnull *node, const GSquat &rotation) {
    engineMember<GSquat>(node, 0x2C) = rotation;
    getNodeFlags(node) &= ~FLAG_UPDATE_LOCAL_ROTATION_QUAT;
    node->markNeedsUpdate(true);
}

// ensure_nonzero_inplace without its local copy of the value.
static inline void makeNonzero(f32 &value) {
    if (value < EPSILON && value > -EPSILON) {
        value = (value < 0.f) ? -EPSILON : EPSILON;
    }
}

static inline void setLocalScale(GSnull *node, const GSvec &scale) {
    GSvec &localScale = engineMember<GSvec>(node, 0x48);
    localScale = scale;
    makeNonzero(localScale.x);
    makeNonzero(localScale.y);
    makeNonzero(localScale.z);
    node->markNeedsUpdate(true);
}

static inline bool hasAnimation(const GSnull *node) {
    return engineMember<GSanimationPlayer *const>(node, 0x4) != NULL;
}

static inline u16 getPlayerFlags(const GSanimationPlayer *player) {
    return engineMember<const u16>(player, 0x6);
}

static inline bool isPlaying(const GSanimationPlayer *player) {
    return engineMember<GSkeyframeData *const>(player, 0x0) && (getPlayerFlags(player) & ANIM_FLAG_PLAYING);
}

static inline bool isFinished(const GSanimationPlayer *player) {
    return (getPlayerFlags(player) & ANIM_FLAG_FINISHED) || !isPlaying(player);
}

static inline bool isLooped(const GSanimationPlayer *player) {
    return (getPlayerFlags(player) & ANIM_FLAG_LOOPED) || !isPlaying(player);
}

// The same as GSanimationObject::isAnimFinished, which gives other registers next to isAnimLooped.
static inline bool isAnimFinished(const GSnull *node) {
    const GSanimationPlayer *player = engineMember<GSanimationPlayer *const>(node, 0x4);
    if (player) {
        return isFinished(player);
    }
    return true;
}

static inline bool isAnimLooped(const GSnull *node) {
    const GSanimationPlayer *player = engineMember<GSanimationPlayer *const>(node, 0x4);
    if (player) {
        return isLooped(player);
    }
    return true;
}

// The original copies some vectors as words. A struct that holds a Vec is copied that way; a Vec or a GSvec is not.
// size: 0xC
struct WordCopiedVec {
    /* 0x0 */ Vec vec;
};

static inline void copyVecWords(Vec &to, const GSvec &from) {
    reinterpret_cast<WordCopiedVec &>(to) = reinterpret_cast<const WordCopiedVec &>(from);
}

static inline void startParticle(GSparticle *particle, f32 delay) {
    particle->_104 = (particle->_104 | 1) & ~6;
    particle->_108 = delay;
}

static inline void stopParticle(GSparticle *particle, f32 delay) {
    particle->_104 |= 4;
    particle->_110 = delay;
}

static inline void setColor(GScolor<f32> &color, f32 r, f32 g, f32 b, f32 a) {
    color.r = r;
    color.g = g;
    color.b = b;
    color.a = a;
}

static inline f32 randomFloat() {
    u32 *seed = GSmath::getRandSeed();
    *seed = *seed * 0x343FD + 0x269EC3;
    return (f32)(*seed >> 16) / 65536.f;
}

static inline f32 atan2Float(f32 y, f32 x) {
    return atan2(y, x);
}

static inline f32 asinClamped(f32 x) {
    if (x >= 1.f) {
        return 90.f * DEG_TO_RAD;
    }
    if (x <= -1.f) {
        return 270.f * DEG_TO_RAD;
    }
    return asin(x);
}

// Moves angle by whole turns until it is less than a turn away from reference.
static inline f32 wrapAngle(f32 angle, f32 reference, f32 turn) {
    s32 turns = reference / turn;
    f32 low;
    f32 high;
    if (reference < 0.f) {
        high = turns * turn;
        low = (turns - 1) * turn;
    } else {
        low = turns * turn;
        high = (turns + 1) * turn;
    }
    while (angle < low) {
        angle += turn;
    }
    while (angle > high) {
        angle -= turn;
    }
    return angle;
}

static inline void quatToAngles(const GSquat &rotation, GSvec &angles) {
    f32 pole = rotation.x * rotation.y + rotation.z * rotation.w;
    if (pole > 0.49999f) {
        angles.x = 0.f;
        angles.y = 2.f * atan2Float(rotation.x, rotation.w);
        angles.z = 90.f * DEG_TO_RAD;
    } else if (pole < -0.49999f) {
        angles.x = 0.f;
        angles.y = 2.f * atan2Float(rotation.x, rotation.w);
        angles.z = -90.f * DEG_TO_RAD;
    } else {
        f32 yyMinusXx = rotation.y * rotation.y - rotation.x * rotation.x;
        f32 wwMinusZz = rotation.w * rotation.w - rotation.z * rotation.z;
        angles.x = atan2Float(2.f * (rotation.x * rotation.w - rotation.y * rotation.z), wwMinusZz + yyMinusXx);
        angles.y = atan2Float(2.f * (rotation.y * rotation.w - rotation.x * rotation.z), wwMinusZz - yyMinusXx);
        angles.z = asinClamped(2.f * pole);
    }
}

static inline void setAngles(GSquat &rotation, f32 x, f32 y, f32 z) {
    GSvec angles(x, y, z);
    GSmath::eulerToQuat(&rotation, &angles);
}

static inline GSvec rotateVec(const GSvec &vec, GSquat &rotation) {
    GSvec result(vec);
    GSmath::rotateVecByQuat(&result, &rotation);
    return result;
}

static inline void setProjectorScale(GSobject *object, u8 index, const GSvec2 &scale) {
    object->fn_801F8B70(index, &scale);
}

static inline void registerEffect(GSeffect *effect) {
    effect->_8 = effect->_unkVirtual_1();
    if (effect->_8) {
        GSrenderTarget::_unkFunc_1(effect->_4);
    }
}

// TODO Loads a file into the cache, waits for it, and takes a reference to it.
void fn_80036F88(u32 fsysId, u32 fileId) {
    if (GScache::getCachedFile(fsysId, fileId) == NULL) {
        GSfsys::loadFsysEntry(fsysId, fileId);
        while (GScache::getCachedFile(fsysId, fileId) == NULL) {
            GSthreadManager::sInstance->sleepCurrentThread();
        }
    }
    GScache::incrementRefCount(fsysId, fileId);
}

// TODO Stops and frees the 8 particles of Unk80036F88::_CD8, and drops the reference to their file.
void fn_80037000(Unk80037000 *arg0) {
    arg0->_00 = 0;
    for (s32 i = 0; i < 8; i++) {
        if (arg0->_0C[i]) {
            stopParticle(arg0->_0C[i], 0.f);
            GSnull *parent = getNodeParent(arg0->_0C[i]);
            if (parent) {
                parent->unattachChild(arg0->_0C[i]);
            }
            delete arg0->_0C[i];
            arg0->_0C[i] = NULL;
        }
    }
    if (arg0->fsysId || arg0->fileId) {
        GScache::decrementRefCount(arg0->fsysId, arg0->fileId);
    }
    arg0->fsysId = 0;
    arg0->fileId = 0;
}

// TODO Clears Unk80036F88::_D04 for the constructor.
void fn_800370F4(Unk800370F4 *arg0) {
    arg0->_00 = 0;
    arg0->_04 = 0.f;
    arg0->_08 = 0.f;
    arg0->_0C = 0.f;
    arg0->_10 = 0;
    for (s32 i = 0; i < 6; i++) {
        arg0->_14[i] = NULL;
    }
}

// TODO Takes 6 entries of the particle pool for a file of fsys 0xC.
BOOL fn_8003712C(Unk800370F4 *arg0, u32 fileId) {
    Unk8063EAF0 *pool = fn_8004D80C();
    if (!pool) {
        return FALSE;
    }
    for (s32 i = 0; i < 6; i++) {
        if (arg0->_14[i]) {
            fn_8004DCAC(pool, arg0->_14[i]);
            arg0->_14[i] = NULL;
        }
        arg0->_14[i] = fn_8004DC50(pool);
        fn_8004E234(arg0->_14[i], 0xc, fileId, FALSE);
    }
    arg0->_00 = 0;
    return TRUE;
}

// TODO Stops the 6 particles and gives their entries back to the pool.
void fn_800371D4(Unk800370F4 *arg0) {
    Unk8063EAF0 *pool = fn_8004D80C();
    if (pool) {
        for (s32 i = 0; i < 6; i++) {
            if (arg0->_14[i]) {
                if (arg0->_14[i]->_40) {
                    stopParticle(arg0->_14[i]->_40, 0.f);
                }
                fn_8004DCAC(pool, arg0->_14[i]);
                arg0->_14[i] = NULL;
            }
        }
        arg0->_00 = 0;
    }
}

// TODO Unk80036F88::Unk80036F88() is not here yet: with it, the object also holds a weak copy of the destructor of
// Unk8003D0C0 that nothing calls, and the linker drops it.

// TODO Name
Unk80036F88::~Unk80036F88() {
    fn_800375A4(this);
}

// TODO Frees everything that the object loaded and clears its identity; it can then load another model.
void fn_800375A4(Unk80036F88 *object) {
    Unk80040274 *cameraManager = fn_800401F4();
    if (cameraManager) {
        fn_800401FC(cameraManager, object);
    }
    for (s32 i = 0; i < 4; i++) {
        if (object->_C90[i]) {
            delete object->_C90[i];
            object->_C90[i] = NULL;
        }
    }
    if (object->_C08) {
        delete object->_C08;
        object->_C08 = NULL;
    }
    if (object->_C04) {
        object->_C04->fn_801F6390();
    }
    if (object->_C00) {
        delete object->_C00;
        object->_C00 = NULL;
    }
    fn_800371D4(&object->_D04);
    if (object->_BFC) {
        if (object->_00 & 0x80) {
            fn_801E37F0(object->_BFC);
            GSmem::free(object->_BFC);
        } else {
            GScache::decrementRefCount(object->_C48, object->_C4C);
            for (Unk800375A4 *file = object->_C58; file != object->_C58 + 2; file++) {
                if (file->fsysId) {
                    GScache::decrementRefCount(file->fsysId, file->fileId);
                }
            }
            memset(object->_C58, 0, sizeof(object->_C58));
        }
        object->_BFC = NULL;
    }
    fn_80037000(&object->_CD8);
    fn_8003EAB0(&object->_51C._008);
    object->_C48 = 0;
    object->_C4C = 0;
    object->_C04 = NULL;
    object->_00 &= 0x20807;
    object->_510 = 0;
    object->_512 = 0;
    object->_516 = 0;
    object->_514 = 0;
    object->_518 = 0;
}

// TODO Loads the scene file name from the disc and shows its first object at the origin.
BOOL fn_8003775C(Unk80036F88 *object, const char *name) {
    char path[0x100];
    u32 length;
    sprintf(path, "%ssdr/%s", "script/", name);
    GSmem::getTotalFreeSizeInDefaultHeap();
    GSsceneData *data = (GSsceneData *)GSfile::loadFile(path, &length);
    if (data == NULL) {
        return FALSE;
    }
    fn_801E34DC(data, (u32)data);
    object->_C00 = new GSscene(data);
    GSmem::getTotalFreeSizeInDefaultHeap();
    object->_C04 = object->_C00->getObject(0);
    GSvec origin(0.f, 0.f, 0.f);
    GSvec scale(1.f, 1.f, 1.f);
    fn_8003881C(object, &origin);
    fn_80038AD0(object, &origin);
    fn_80038950(object, &scale);
    object->_C04->startAnimation(0, 1, 0.f, 1.f, false, false, false);
    object->_C04->update(0.f, true);
    object->_C0C = *getBoundingBox(object->_C04);
    object->_BFC = data;
    object->_00 |= 0x80;
    fn_80038518(object, name);
    return TRUE;
}

// TODO Uses a cached scene file; fn_800379A8 creates the scene.
BOOL fn_80037924(Unk80036F88 *object, u32 fsysId, u32 fileId) {
    object->_BFC = (GSsceneData *)GScache::getCachedFile(fsysId, fileId);
    if (object->_BFC == NULL) {
        return FALSE;
    }
    object->_C48 = fsysId;
    object->_C4C = fileId;
    object->_00 |= 0x10;
    fn_80038518(object, "noname");
    return TRUE;
}

// TODO Does the work that the flags of the object ask for; called at the start of the per-frame update.
void fn_800379A8(Unk80036F88 *object) {
    if (object->_00 & 0x400) {
        object->_00 &= ~0x400;
        fn_80038530(object, object->_C68);
    }
    if (object->_00 & 0x200) {
        object->_00 &= ~0x200;
        if (object->_50C == 2) {
            fn_8003D434(object);
        }
    }
    if (object->_00 & 0x10) {
        object->_00 &= ~0x10;
        if (object->_BFC) {
            if (object->_C00) {
                delete object->_C00;
            }
            object->_C00 = new GSscene(object->_BFC);
            object->_C04 = object->_C00->getObject(0);
            if (object->_00 & 0x800) {
                fn_80203810();
                GShierarchyModule::fn_80200858(object->_C04);
            }
            GSvec rotation(0.f, 0.f, 0.f);
            GSvec scale(1.f, 1.f, 1.f);
            GSvec position(0.f, 0.f, 0.f);
            if (object->_50C != 3) {
                position.set(-3000.f, 0.f, 0.f);
            }
            fn_8003881C(object, &position);
            fn_80038AD0(object, &rotation);
            fn_80038950(object, &scale);
            if (object->_50C == 1) {
                switch (object->_510) {
                    case 0x147: {
                        GStexture *baseTexture = (GStexture *)GScache::getCachedFile(object->_C48, 0x9310C00);
                        if (baseTexture == NULL) {
                            break;
                        }
                        GStexture *spotTexture = (GStexture *)GScache::getCachedFile(object->_C48, 0x9300C00);
                        if (spotTexture == NULL) {
                            break;
                        }
                        GSmaterial *material = getMeshMaterial(object->_C04, 6);
                        if (material == NULL) {
                            break;
                        }
                        material->fn_801E6F78(baseTexture, spotTexture, object->_518, lbl_8063F6A4);
                        material = getMeshMaterial(object->_C04, 8);
                        if (material == NULL) {
                            break;
                        }
                        material->fn_801E6F78(baseTexture, spotTexture, object->_518, lbl_8063F6A4);
                        break;
                    }
                    case 0x13C: object->_D89 = true; break;
                }
            }
            object->_C04->startAnimation(fn_8003C25C(object, 0), 1, 0.f, 1.f, false, false, false);
            object->_BF6 = 0;
            object->_C04->update(0.f, true);
            object->_C0C = *getBoundingBox(object->_C04);
            if (object->_C00->getEnvData() || object->_50C == 3) {
                GShierarchyModule::setCurrentScene(object->_C00);
            }
        }
        if (object->_50C == 2) {
            fn_8003D434(object);
        }
        object->_00 &= ~0x8000;
        fn_80037D2C(object, object->_00 & 1);
    }
}

// TODO Another entry point of fn_800375A4.
void fn_80037D28(Unk80036F88 *object) {
    fn_800375A4(object);
}

// TODO Shows or hides the object. In the states 1 and 2 the particle takes the place of the model.
void fn_80037D2C(Unk80036F88 *object, BOOL visible) {
    if (object->_C04 == NULL) {
        return;
    }
    Unk8063EAB8 *field = fn_80045590();
    if (object->_50C == 1) {
        fn_80046F00(field, object->_C68, visible);
    }
    if (visible && !(object->_00 & 0x400000)) {
        if (object->_00 & 1) {
            return;
        }
        if ((object->_00 & 0x100000) || (object->_00 & 0x80000)) {
            getObjectFlags(object->_C04) &= ~1;
            fn_8003FEF0(&object->_51C._008, FALSE);
            for (u16 i = 0; i < 4; i++) {
                if (object->_C90[i]) {
                    if (i == 1 || i == 2) {
                        getNodeFlags(object->_C90[i]) |= 2;
                    } else {
                        getNodeFlags(object->_C90[i]) &= ~2;
                    }
                }
            }
        } else {
            getObjectFlags(object->_C04) |= 1;
            fn_8003FEF0(&object->_51C._008, TRUE);
            for (u16 i = 0; i < 4; i++) {
                if (object->_C90[i]) {
                    if (i == 1 || i == 2) {
                        getNodeFlags(object->_C90[i]) &= ~2;
                    } else {
                        getNodeFlags(object->_C90[i]) |= 2;
                    }
                }
            }
        }
        object->_00 |= 1;
    } else if (object->_00 & 1) {
        getObjectFlags(object->_C04) &= ~1;
        fn_8003FEF0(&object->_51C._008, FALSE);
        for (u16 i = 0; i < 4; i++) {
            if (object->_C90[i]) {
                getNodeFlags(object->_C90[i]) &= ~2;
            }
        }
        object->_00 &= ~1;
    }
}

// TODO Sets the two viewport flags of the object.
void fn_80037FD4(Unk80036F88 *object, BOOL arg1, BOOL arg2) {
    if (arg1) {
        object->_00 |= 2;
    } else {
        object->_00 &= ~2;
    }
    if (arg2) {
        object->_00 |= 4;
    } else {
        object->_00 &= ~4;
    }
    fn_80038020(object);
}

// TODO Applies the viewport flags: gives the model and its particles the camera of the only viewport that shows them,
// or none when both do.
void fn_80038020(Unk80036F88 *object) {
    Unk80033090 *viewports = fn_80033088();
    if (viewports == NULL) {
        return;
    }
    if (object->_C04 == NULL) {
        return;
    }
    if (!(object->_00 & 1) || !(object->_00 & 6) || (object->_00 & 0x400000)) {
        getObjectFlags(object->_C04) &= ~1;
        fn_8003FEF0(&object->_51C._008, FALSE);
        for (u16 i = 0; i < 4; i++) {
            if (object->_C90[i]) {
                getNodeFlags(object->_C90[i]) &= ~2;
            }
        }
        return;
    }
    if ((object->_00 & 0x80000) || (object->_00 & 0x100000)) {
        getObjectFlags(object->_C04) &= ~1;
        fn_8003FEF0(&object->_51C._008, FALSE);
        for (u16 i = 0; i < 4; i++) {
            if (i == 1 || i == 2) {
                if (object->_C90[i]) {
                    getNodeFlags(object->_C90[i]) |= 2;
                }
            } else {
                if (object->_C90[i]) {
                    getNodeFlags(object->_C90[i]) &= ~2;
                }
            }
        }
    } else {
        getObjectFlags(object->_C04) |= 1;
        fn_8003FEF0(&object->_51C._008, TRUE);
        for (u16 i = 0; i < 4; i++) {
            if (object->_C90[i]) {
                getNodeFlags(object->_C90[i]) |= 2;
            }
        }
    }
    if ((object->_00 & 6) == 6) {
        setObjectCamera(object->_C04, NULL);
        fn_80040054(&object->_51C._008, NULL);
        for (u16 i = 0; i < 4; i++) {
            if (object->_C90[i]) {
                object->_C90[i]->_12c = NULL;
            }
        }
    } else {
        u16 index = 0;
        if (object->_00 & 2) {
            index = 0;
        } else if (object->_00 & 4) {
            index = 1;
        }
        Unk80035380 *viewport = fn_80033B7C(viewports, index);
        if (viewport) {
            GScamera *camera = fn_80035970(viewport);
            setObjectCamera(object->_C04, camera);
            fn_80040054(&object->_51C._008, camera);
            for (u16 i = 0; i < 4; i++) {
                if (object->_C90[i]) {
                    object->_C90[i]->_12c = camera;
                }
            }
            fn_8003DE90(object, (object->_00 & 2) ? 1 : 0, (object->_00 & 4) ? 1 : 0);
        }
    }
}

// TODO In the states 1 and 2 only: shows the model and the particles of the states 0 and 3, or hides the model and the
// four particles.
void fn_8003837C(Unk80036F88 *object, BOOL visible) {
    if (object->_C04 == NULL) {
        return;
    }
    if (!(object->_00 & 0x100000) && !(object->_00 & 0x80000)) {
        return;
    }
    if (visible) {
        getObjectFlags(object->_C04) |= 1;
        fn_8003FEF0(&object->_51C._008, TRUE);
        for (u16 i = 0; i < 4; i++) {
            if (object->_C90[i]) {
                if (i == 1 || i == 2) {
                    getNodeFlags(object->_C90[i]) &= ~2;
                } else {
                    getNodeFlags(object->_C90[i]) |= 2;
                }
            }
        }
        object->_00 |= 1;
    } else {
        getObjectFlags(object->_C04) &= ~1;
        fn_8003FEF0(&object->_51C._008, FALSE);
        for (u16 i = 0; i < 4; i++) {
            if (object->_C90[i]) {
                getNodeFlags(object->_C90[i]) &= ~2;
            }
        }
        object->_00 &= ~1;
    }
}

// TODO Sets the name of the scene file; nothing in this unit reads it.
void fn_80038518(Unk80036F88 *object, const char *name) {
    if (name) {
        strncpy(object->_D94, name, sizeof(object->_D94) - 1);
    }
}

// TODO Puts the object at one of the places of the field, facing the way that the place says.
void fn_80038530(Unk80036F88 *object, s32 place) {
    GSvec position(0.f, 0.f, 0.f);
    GSvec rotation(0.f, 0.f, 0.f);
    object->_C68 = place;
    if (place == 0x100) {
        fn_800388C4(object, &position);
        fn_80038AD0(object, &rotation);
        return;
    }
    Unk8063EAB8 *field = fn_80045590();
    fn_80045CFC(field, 0);
    object->_D80 = 0.f;
    if (!(place & 0x80)) {
        if (fn_80045C18(field, place, &position, &rotation.y, TRUE)) {
            u8 kind;
            object->_D78 = 0.f;
            u32 flags = object->_00;
            object->_00 = flags & ~0x200000;
            if (flags & 0x1000) {
                if (fn_8003C25C(object, 10) != fn_8003C25C(object, 0)) {
                    kind = 10;
                } else {
                    position.y = 20.f;
                    kind = 0;
                }
            } else {
                kind = (object->_00 & 0x800000) ? 0x10 : 0;
            }
            // The four places start their animation at different times.
            fn_80039200(object, kind, (place % 4) * (0.25f * fn_80039DC0(object, kind, 2)));
            fn_80038AD0(object, &rotation);
            fn_800388C4(object, &position);
            if ((object->_00 & 0x100000) || (object->_00 & 0x80000)) {
                for (u16 i = 0; i < 4; i++) {
                    if (object->_C90[i] && (i == 1 || i == 2)) {
                        object->_C90[i]->update(0.f);
                        startParticle(object->_C90[i], 0.f);
                    }
                }
            }
        }
    } else {
        if (fn_80045B88(field, place & 3, &position, &rotation.y)) {
            fn_80039200(object, 0, (place % 4) * (0.2f * fn_80039DC0(object, 0, 2)));
            fn_80038AD0(object, &rotation);
            fn_800388C4(object, &position);
        }
    }
}

// TODO Position of the object, or zero before its scene exists.
GSvec fn_800387E0(Unk80036F88 *object) {
    if (object->_C04) {
        return GSvec(object->_CB4.x, object->_CB4.y, object->_CB4.z);
    }
    return GSvec(0.f, 0.f, 0.f);
}

// TODO Moves the object at once.
void fn_8003881C(Unk80036F88 *object, const GSvec *position) {
    if (object->_C04) {
        GSnull **nodes = getNodes(object->_C04);
        if (nodes && nodes[0]) {
            setLocalTranslation(nodes[0], *position);
        }
        copyVecWords(object->_CB4, *position);
        object->_004[0].fn_80050388();
        object->_004[1].fn_80050388();
        object->_004[2].fn_80050388();
    }
}

// TODO Moves the object at once and updates its nodes.
void fn_800388C4(Unk80036F88 *object, const GSvec *position) {
    if (object->_C04) {
        fn_8003881C(object, position);
        object->_C04->update(0.f, true);
        object->_C04->fn_801F5A9C();
    }
}

// TODO Scale of the object, or zero before its scene exists.
GSvec fn_80038914(Unk80036F88 *object) {
    if (object->_C04) {
        return GSvec(object->_CCC.x, object->_CCC.y, object->_CCC.z);
    }
    return GSvec(0.f, 0.f, 0.f);
}

// TODO Scales the object at once.
void fn_80038950(Unk80036F88 *object, const GSvec *scale) {
    if (object->_C04) {
        GSnull **nodes = getNodes(object->_C04);
        if (nodes && nodes[0]) {
            setLocalScale(nodes[0], *scale);
        }
        copyVecWords(object->_CCC, *scale);
        object->_004[6].fn_80050388();
        object->_004[7].fn_80050388();
        object->_004[8].fn_80050388();
    }
}

// TODO Rotation of the object, or zero before its scene exists.
GSvec fn_80038A94(Unk80036F88 *object) {
    if (object->_C04) {
        return GSvec(object->_CC0.x, object->_CC0.y, object->_CC0.z);
    }
    return GSvec(0.f, 0.f, 0.f);
}

// TODO Rotates the object at once.
void fn_80038AD0(Unk80036F88 *object, const GSvec *rotation) {
    if (object->_C04) {
        copyVecWords(object->_CC0, *rotation);
        GSquat quat;
        GSmath::eulerToQuat(&quat, const_cast<GSvec *>(rotation));
        GSnull **nodes = getNodes(object->_C04);
        if (nodes && nodes[0]) {
            setLocalRotation(nodes[0], quat);
        }
        object->_004[3].fn_80050388();
        object->_004[4].fn_80050388();
        object->_004[5].fn_80050388();
    }
}

// TODO Turns the object towards a point.
void fn_80038B8C(Unk80036F88 *object, const GSvec *target) {
    f32 turn = 2.f * PI;
    GSvec rotation;
    f32 currentYaw = fn_80038A94(object).y;
    GSvec direction = *target - fn_800387E0(object);
    f32 yaw = wrapAngle(atan2Float(direction.x, direction.z), currentYaw, turn);
    rotation = fn_80038A94(object);
    rotation.y = yaw;
    fn_80038AD0(object, &rotation);
}

// TODO Turns the node of kind 14 by the angles from the node with index 14 to the node with index 10 of target. The
// first 9 trainer models do it only when _51C._004 is 0.
void fn_80038D08(Unk80036F88 *object, Unk80036F88 *target, u32 easing, f32 duration) {
    if (object->_51C._000 >= 9 || object->_51C._004 == 0) {
        GSvec direction = fn_8003B674(target, 10) - fn_8003B674(object, 14);
        f32 yaw = atan2Float(direction.x, direction.z);
        yaw -= fn_8003AA74(object, fn_80038A94(object).y, yaw);
        f32 pitch = asinClamped(direction.y / PSVECMag(&direction));
        fn_8003A6C8(object, GSvec(-pitch, yaw, 0.f), 14, easing, duration);
    }
}

// TODO fn_80038D08 without the animation, limited to 30 degrees.
void fn_80038E58(Unk80036F88 *object, Unk80036F88 *target) {
    if (object->_51C._000 >= 9 || object->_51C._004 == 0) {
        f32 yaw;
        f32 limit = 30.f * DEG_TO_RAD;
        GSvec direction = fn_8003B674(target, 10) - fn_8003B674(object, 14);
        yaw = atan2Float(direction.x, direction.z);
        yaw -= fn_8003AA74(object, fn_80038A94(object).y, yaw);
        if (yaw > limit) {
            yaw = limit;
        }
        if (yaw < -limit) {
            yaw = -limit;
        }
        f32 pitch = asinClamped(direction.y / PSVECMag(&direction));
        fn_8003A958(object, GSvec(-pitch, yaw, 0.f), 14);
    }
}

// TODO Gives the node of kind 14 back to its animation, after fn_80038D08 or fn_80038E58.
void fn_80038FB0(Unk80036F88 *object) {
    if (object->_51C._000 >= 9 || object->_51C._004 == 0) {
        object->_460.fn_80050388();
        fn_8003A958(object, lbl_8049362C, 14);
        if (object->_C04) {
            GSnull *node = object->_C04->getNode(fn_80039838(object, 14));
            if (node) {
                node->startAnimation(getNodeIndex(node), 1, 0.f, 1.f);
            }
        }
    }
}

// TODO Name; starts an animation of the model, from its index in the file
BOOL fn_80039090(Unk80036F88 *object, s32 animId, f32 startTime) {
    if (object->_C04 == NULL) {
        return FALSE;
    }
    if (!fn_800394F8(object, animId)) {
        return FALSE;
    }
    if (object->_00 & 0x4000) {
        fn_8003D4B4(object);
        return TRUE;
    }
    u8 type = getAnimation(object->_C04, animId)->_28;
    object->_D90 = 1.f;
    if (FLOAT_EQUAL(object->_D80, 0.f) || object->_D8C > 0.f) {
        object->_C04->startAnimation(animId, type, startTime, 1.f, false, false, false);
        object->_D8C = 0.f;
    } else {
        object->_C04->fn_801F5364(animId,
                                  type,
                                  startTime,
                                  1.f,
                                  true,
                                  true,
                                  false,
                                  object->_D80,
                                  object->_D88,
                                  object->_D89);
        object->_D8C = object->_D80;
    }
    object->_BF8 = animId;
    object->_CB0 = NULL;
    return TRUE;
}

// TODO Starts the animation of a kind; the kinds 0 and 0x10 are those of an object at rest.
void fn_80039200(Unk80036F88 *object, u8 kind, f32 startTime) {
    object->_BF6 = kind;
    fn_80039090(object, fn_8003C25C(object, kind), startTime);
    if (object->_BF6 == 0 || object->_BF6 == 0x10) {
        object->_00 |= 0x20000;
    } else {
        object->_00 &= ~0x20000;
    }
}

// TODO Starts the first animation of a sequence; the per-frame update starts the others.
BOOL fn_8003927C(Unk80036F88 *object, s8 *sequence, f32 startTime, f32 speed) {
    if (object->_C04 == NULL) {
        return FALSE;
    }
    if (sequence == NULL) {
        return FALSE;
    }
    u32 animId = fn_8003C25C(object, *sequence);
    if (!fn_800394F8(object, animId)) {
        return FALSE;
    }
    if (object->_00 & 0x4000) {
        fn_8003D4B4(object);
        return TRUE;
    }
    u8 type = getAnimation(object->_C04, animId)->_28;
    object->_D90 = 1.f;
    if (FLOAT_EQUAL(object->_D80, 0.f) || object->_D8C > 0.f) {
        object->_C04->startAnimation(animId, type, startTime, speed, false, false, false);
        object->_D8C = 0.f;
    } else {
        object->_C04->fn_801F5364(animId, type, startTime, speed, false, true, false, 0.f, object->_D88, object->_D89);
        object->_D8C = object->_D80;
    }
    object->_BF8 = animId;
    object->_BF6 = *sequence;
    object->_CB0 = sequence + 1;
    if (object->_BF6 == 0 || object->_BF6 == 0x10) {
        object->_00 |= 0x20000;
    } else {
        object->_00 &= ~0x20000;
    }
    return TRUE;
}

// TODO Index of the current animation in the file.
u16 fn_80039460(Unk80036F88 *object) {
    return object->_BF8;
}

// TODO Index in the file of the first animation of sequence arg1, or -1.
s32 fn_80039468(Unk80036F88 *object, s32 arg1) {
    if (arg1 < 0) {
        return -1;
    }
    s8 *sequence = fn_8003967C(object, arg1);
    if (sequence) {
        u32 animId = fn_8003C25C(object, *sequence);
        return fn_800394F8(object, animId) ? animId : -1;
    }
    return -1;
}

// TODO Kind of the current animation.
s32 fn_800394F0(Unk80036F88 *object) {
    return object->_BF6;
}

// TODO Whether the file of the object has an animation animId.
BOOL fn_800394F8(Unk80036F88 *object, s32 animId) {
    if (object->_C04 == NULL) {
        return FALSE;
    }
    if (animId >= 0) {
        GSobjectData *data = getObjectData(object->_C04);
        if (animId < (data ? data->mAnimCount : 0)) {
            return TRUE;
        }
    }
    return FALSE;
}

// TODO Sets flag 0x10 of the object, or of every object of the scene at place 0x100. State 0 keeps the flag set.
void fn_80039544(Unk80036F88 *object, BOOL set) {
    if (object->_C68 == 0x100) {
        if (object->_C00 == NULL) {
            return;
        }
        for (u8 i = 0; i < getSceneObjectCount(object->_C00); i++) {
            GSobject *sceneObject = object->_C00->getObject(i);
            if (sceneObject) {
                if (set) {
                    getObjectFlags(sceneObject) |= 0x10;
                } else {
                    getObjectFlags(sceneObject) &= ~0x10;
                }
            }
        }
    } else if (set) {
        if (object->_C04) {
            getObjectFlags(object->_C04) |= 0x10;
        }
    } else if (!(object->_00 & 0x4000)) {
        if (object->_C04) {
            getObjectFlags(object->_C04) &= ~0x10;
        }
    }
}

// TODO Sets the file that fn_80039640 reads.
void fn_80039634(Unk80036F88 *object, u32 fsysId, u32 fileId) {
    object->_C50 = fsysId;
    object->_C54 = fileId;
}

// TODO The table of animation sequences: the file of the object, or the common one.
Unk80032E60 *fn_80039640(const Unk80036F88 *object) {
    Unk80032E60 *table = (Unk80032E60 *)GScache::getCachedFile(object->_C50, object->_C54);
    if (table == NULL) {
        table = fn_8003E42C(fn_8003E15C());
    }
    return table;
}

// TODO A sequence of animation kinds, ended by a negative value.
s8 *fn_8003967C(Unk80036F88 *object, u32 arg1) {
    Unk80032E60 *table = fn_80039640(object);
    if (table == NULL) {
        return NULL;
    }
    return fn_80032EEC(table, arg1, object->_510, object->_50E);
}

// TODO Size class of the species.
s32 fn_800396D4(Unk80036F88 *object) {
    Unk8063EA80 *manager = fn_8003E15C();
    if (manager) {
        return fn_8003E610(manager, object->_510);
    }
    return 0;
}

// TODO A class from 1 to 6 for a value of the species.
s32 fn_80039718(Unk80036F88 *object) {
    s32 value = 0;
    Unk8063EA80 *manager = fn_8003E15C();
    if (manager) {
        value = fn_8003E660(manager, object->_510);
    }
    if (value < 100) {
        return 1;
    }
    if (value < 250) {
        return 2;
    }
    if (value < 500) {
        return 3;
    }
    if (value < 1000) {
        return 4;
    }
    if (value < 2000) {
        return 5;
    }
    return 6;
}

// TODO A factor for the size class of the species.
f32 fn_800397BC(Unk80036F88 *object) {
    switch (fn_800396D4(object)) {
        case 0:  return 1.f;
        case 1:  return 0.5f;
        case 2:  return 0.75f;
        case 3:  return 1.f;
        case 4:  return 1.3333f;
        case 5:  return 2.f;
        case 6:  return 3.25f;
        default: return 1.f;
    }
}

// TODO Index of the node of a kind in the file, or -1.
s32 fn_80039838(const Unk80036F88 *object, u32 kind) {
    Unk8063EA80 *manager = fn_8003E15C();
    if (manager) {
        return fn_8003E750(manager, object->_510, kind, object->_514, object->_512);
    }
    return -1;
}

// TODO Position of the node of a kind, or zero.
GSvec fn_8003989C(Unk80036F88 *object, u32 kind) {
    return fn_8003B674(object, fn_80039838(object, kind));
}

// TODO The node of a kind, or NULL.
GSnull *fn_800398EC(const Unk80036F88 *object, u32 kind) {
    if (object->_C04) {
        s32 index = fn_80039838(object, kind);
        u16 nodeCount = getNodeCount(object->_C04);
        if (index >= 0 && index < nodeCount) {
            return object->_C04->getNode(index);
        }
        return NULL;
    }
    return NULL;
}

// TODO A node from its index in the file, or NULL.
GSnull *fn_8003997C(Unk80036F88 *object, s32 index) {
    if (object->_C04) {
        return object->_C04->getNode(index);
    }
    return NULL;
}

// TODO Starts sequence arg1; a negative one does nothing.
BOOL fn_800399C8(Unk80036F88 *object, s32 arg1, f32 startTime, f32 speed) {
    if (arg1 < 0) {
        return FALSE;
    }
    s8 *sequence = fn_8003967C(object, arg1);
    if (sequence) {
        fn_8003927C(object, sequence, startTime, speed);
        object->_BF4 = arg1;
        return TRUE;
    }
    return FALSE;
}

// TODO Starts the animation of kind 8, which fn_80039C10 ends. A floating object goes back to the height it had.
void fn_80039A54(Unk80036F88 *object, BOOL arg1, f32 arg2) {
    object->_D78 = arg2 + fn_80039DC0(object, 8, 2);
    if (object->_510 == 0x167) {
        arg1 = FALSE;
    }
    if (object->_00 & 0x1000) {
        if (fn_8003C25C(object, 10) != fn_8003C25C(object, 0)) {
            if (fn_800394F0(object) == 10) {
                object->_D7C = fn_8003B794(object);
            }
            if (object->_510 == 0xb2) {
                return;
            }
            if (arg1) {
                object->_D80 = object->_D78;
                fn_80039200(object, 8, 0.f);
                fn_8003AC9C(object, -1, object->_D7C, object->_D78, 0);
            } else {
                object->_D80 = 0.f;
                fn_80039200(object, 8, 0.f);
                GSvec position = fn_800387E0(object);
                position.y = object->_D7C;
                fn_8003881C(object, &position);
            }
        } else {
            if (arg1) {
                object->_D80 = 0.1f * object->_D78;
            } else {
                object->_D80 = 0.f;
            }
            fn_80039200(object, 8, 0.f);
        }
    } else {
        if (arg1) {
            object->_D80 = 0.1f * object->_D78;
        } else {
            object->_D80 = 0.f;
        }
        fn_80039200(object, 8, 0.f);
    }
    object->_00 |= 0x200000;
}

// TODO Goes back to rest after fn_80039A54.
void fn_80039C10(Unk80036F88 *object) {
    if (object->_00 & 0x1000) {
        if (fn_8003C25C(object, 10) != fn_8003C25C(object, 0)) {
            f32 duration = fn_80039DC0(object, 10, 2);
            object->_D80 = duration;
            fn_80039200(object, 10, 0.f);
            fn_8003AC9C(object, -1, 0.f, duration, 0);
        } else {
            fn_80039200(object, 0, 0.f);
        }
    } else {
        fn_80039200(object, 0, 0.f);
    }
    object->_00 &= ~0x200000;
}

// TODO A time of the first animation of sequence arg1: a marker (0 and 1), or its length (2 or a negative arg2).
f32 fn_80039CF0(Unk80036F88 *object, u32 arg1, s32 arg2) {
    s8 *sequence = fn_8003967C(object, arg1);
    if (sequence && object->_C04) {
        u16 animId = fn_8003C25C(object, *sequence);
        GSanimationData *animation = getAnimation(object->_C04, animId);
        if (animation) {
            if (arg2 < 0) {
                return animation->mLength;
            }
            if (arg2 < 3) {
                return getAnimationTime(animation, arg2);
            }
        }
    }
    return 0.f;
}

// TODO A time of the animation of a kind: a marker (0 and 1), or its length (2 or a negative arg2).
f32 fn_80039DC0(Unk80036F88 *object, u32 kind, s32 arg2) {
    if (object->_C04 == NULL) {
        return 0.f;
    }
    u16 animId = fn_8003C25C(object, kind);
    GSanimationData *animation = getAnimation(object->_C04, animId);
    if (animation) {
        if (arg2 < 0) {
            return animation->mLength;
        }
        if (arg2 < 3) {
            return getAnimationTime(animation, arg2);
        }
    }
    return 0.f;
}

// TODO A time of the animation of a kind: nothing for 0, a marker for 1 and 2, or its length.
f32 fn_80039E80(Unk80036F88 *object, u16 kind, s32 arg2) {
    if (arg2 == 0) {
        return 0.f;
    }
    if (object->_C04) {
        u16 animId = fn_8003C25C(object, kind);
        GSanimationData *animation = getAnimation(object->_C04, animId);
        if (animation) {
            s32 index = arg2 - 1;
            if (index < 0 || index >= 3) {
                return animation->mLength;
            }
            return getAnimationTime(animation, index);
        }
    }
    return 0.f;
}

// TODO Progress of the current animation.
f32 fn_80039F44(Unk80036F88 *object) {
    if (object->_C04 == NULL) {
        return 0.f;
    } else {
        return object->_C04->fn_801F5B44();
    }
}

// TODO How far the model goes in the first animation of sequence arg1: from the node of fromKind at fromTime to the
// node of toKind at toTime. Leaves the model in animation 0.
GSvec fn_80039F60(Unk80036F88 *object, u32 arg1, u32 fromKind, u32 toKind, f32 fromTime, f32 toTime) {
    if (object->_C04 == NULL) {
        return GSvec(0.f, 0.f, 0.f);
    }
    s8 *sequence = fn_8003967C(object, arg1);
    if (sequence == NULL) {
        return GSvec(0.f, 0.f, 0.f);
    }
    u16 animId = fn_8003C25C(object, *sequence);
    GSnull *root = object->_C04->getRootNode();
    GSnull *from = object->_C04->getNode(fn_80039838(object, fromKind));
    GSnull *to = object->_C04->getNode(fn_80039838(object, toKind));
    if (root == NULL || from == NULL || to == NULL) {
        return GSvec(0.f, 0.f, 0.f);
    }
    object->_C04->startAnimation(animId, 0, fromTime, 1.f, false, false, false);
    root->update(0.f);
    GSvec fromPosition = from->getTransform()->getTrans();
    object->_C04->startAnimation(animId, 0, toTime, 1.f, false, false, false);
    root->update(0.f);
    GSvec toPosition = to->getTransform()->getTrans();
    object->_C04->startAnimation(0, 1, 0.f, 1.f, false, false, false);
    return toPosition - fromPosition;
}

// TODO Horizontal length of fn_80039F60.
f32 fn_8003A1E4(Unk80036F88 *object, u32 arg1, u32 fromKind, u32 toKind, f32 fromTime, f32 toTime) {
    GSvec movement = fn_80039F60(object, arg1, fromKind, toKind, fromTime, toTime);
    movement.y = 0.f;
    return PSVECMag(&movement);
}

// TODO Vertical part of fn_80039F60.
f32 fn_8003A230(Unk80036F88 *object, u32 arg1, u32 fromKind, u32 toKind, f32 fromTime, f32 toTime) {
    return fn_80039F60(object, arg1, fromKind, toKind, fromTime, toTime).y;
}

// TODO Position of the node of a kind at a time of the first animation of sequence arg1. Leaves the model in
// animation 0.
GSvec fn_8003A270(Unk80036F88 *object, u32 arg1, u32 kind, f32 time) {
    s8 *sequence = fn_8003967C(object, arg1);
    if (sequence == NULL || object->_C04 == NULL) {
        return GSvec(0.f, 0.f, 0.f);
    }
    u16 animId = fn_8003C25C(object, *sequence);
    GSnull *root = object->_C04->getRootNode();
    GSnull *node = object->_C04->getNode(fn_80039838(object, kind));
    if (root == NULL || node == NULL) {
        return GSvec(0.f, 0.f, 0.f);
    }
    object->_C04->startAnimation(animId, 0, time, 1.f, false, false, false);
    root->update(0.f);
    GSvec position = node->getTransform()->getTrans();
    object->_C04->startAnimation(0, 1, 0.f, 1.f, false, false, false);
    return position;
}

// TODO Size of the bounding box at a time of the first animation of sequence arg1. Leaves the model in animation 0.
GSvec fn_8003A430(Unk80036F88 *object, u32 arg1, f32 time) {
    s8 *sequence = fn_8003967C(object, arg1);
    if (sequence == NULL || object->_C04 == NULL) {
        return GSvec(0.f, 0.f, 0.f);
    }
    u16 animId = fn_8003C25C(object, *sequence);
    if (object->_C04->getRootNode() == NULL) {
        return GSvec(0.f, 0.f, 0.f);
    }
    if (!(object->_00 & 1)) {
        getObjectFlags(object->_C04) |= 1;
    }
    object->_C04->startAnimation(animId, 0, time, 1.f, false, false, false);
    object->_C04->update(0.f, true);
    GSvec size = fn_8003B744(object) - fn_8003B6F4(object);
    if (!(object->_00 & 1)) {
        getObjectFlags(object->_C04) &= ~1;
    }
    object->_C04->startAnimation(0, 1, 0.f, 1.f, false, false, false);
    object->_C04->update(0.f, true);
    return size;
}

// TODO A length read from the data of the node 0x15 or 0x17, for arg1 0 or 1.
f32 fn_8003A5EC(Unk80036F88 *object, s32 arg1) {
    f32 length = 0.f;
    u16 kind;
    if (object->_C04 == NULL) {
        return length;
    }
    if (arg1 == 0) {
        kind = 0x15;
    } else if (arg1 == 1) {
        kind = 0x17;
    } else {
        return length;
    }
    GSnull *node = object->_C04->getNode(fn_80039838(object, kind));
    if (node) {
        length = getNodeData_1c(node);
    }
    return length;
}

// TODO Turns the node of a kind from its current rotation to three angles.
void fn_8003A6C8(Unk80036F88 *object, const GSvec &angles, u32 kind, u32 easing, f32 duration) {
    if (object->_C04) {
        GSnull *node = object->_C04->getNode(fn_80039838(object, kind));
        if (node) {
            GSvec target = angles;
            object->_C74 = kind;
            quatToAngles(getLocalRotation(node), object->_C78);
            object->_C84 = object->_C78;
            object->_460.fn_8005033C(object->_C78, target, &object->_C78, easing, duration);
        }
    }
}

// TODO Turns the node of a kind to three angles at once, and stops its animations.
void fn_8003A958(Unk80036F88 *object, const GSvec &angles, u32 kind) {
    if (object->_C04) {
        GSnull *node = object->_C04->getNode(fn_80039838(object, kind));
        if (node) {
            GSmtx mtx;
            GSquat rotation;
            fn_802233C8(&mtx, &angles, 0);
            QUATMtx(&rotation, mtx);
            setLocalRotation(node, rotation);
            node->stopAnimation();
        }
    }
}

// TODO Moves an angle by whole turns until it is less than a turn away from reference.
f32 fn_8003AA74(Unk80036F88 *object, f32 angle, f32 reference) {
    f32 turn = 2.f * PI;
    return wrapAngle(angle, reference, turn);
}

// TODO Moves the object to a position and starts sequence arg2.
void fn_8003AB30(Unk80036F88 *object, const GSvec *position, u32 arg2, u32 easing, f32 duration) {
    object->_004[0].fn_8005033C(object->_CB4.x, position->x, &object->_CB4.x, easing, duration);
    object->_004[1].fn_8005033C(object->_CB4.y, position->y, &object->_CB4.y, easing, duration);
    object->_004[2].fn_8005033C(object->_CB4.z, position->z, &object->_CB4.z, easing, duration);
    fn_800399C8(object, arg2, 0.f, 1.f);
}

// TODO Moves the object on the ground and starts sequence arg1.
void fn_8003ABF4(Unk80036F88 *object, u32 arg1, f32 x, f32 z, f32 duration, u32 easing) {
    GSvec2 target(x, z);
    object->_004[0].fn_8005033C(object->_CB4.x, target.x, &object->_CB4.x, easing, duration);
    object->_004[2].fn_8005033C(object->_CB4.z, target.y, &object->_CB4.z, easing, duration);
    fn_800399C8(object, arg1, 0.f, 1.f);
}

// TODO Moves the object to a height and starts sequence arg1.
void fn_8003AC9C(Unk80036F88 *object, u32 arg1, f32 y, f32 duration, u32 easing) {
    f32 target = y;
    object->_004[1].fn_8005033C(object->_CB4.y, target, &object->_CB4.y, easing, duration);
    fn_800399C8(object, arg1, 0.f, 1.f);
}

// TODO Turns the object to three angles and starts sequence arg2.
void fn_8003AD04(Unk80036F88 *object, const GSvec *rotation, u32 arg2, u32 easing, f32 duration) {
    object->_004[3].fn_8005033C(object->_CC0.x, rotation->x, &object->_CC0.x, easing, duration);
    object->_004[4].fn_8005033C(object->_CC0.y, rotation->y, &object->_CC0.y, easing, duration);
    object->_004[5].fn_8005033C(object->_CC0.z, rotation->z, &object->_CC0.z, easing, duration);
    fn_800399C8(object, arg2, 0.f, 1.f);
}

// TODO Turns the object to a yaw and starts sequence arg1. arg4 is not read; fn_80028564 gives 0.
void fn_8003ADC8(Unk80036F88 *object, u32 arg1, f32 yaw, f32 duration, u32 arg4) {
    f32 target = yaw;
    object->_004[4].fn_8005033C(object->_CC0.y, target, &object->_CC0.y, 0, duration);
    fn_800399C8(object, arg1, 0.f, 1.f);
}

// TODO fn_8003ADC8 by the shorter way.
void fn_8003AE30(Unk80036F88 *object, u32 arg1, f32 yaw, f32 duration, u32 arg4) {
    while (yaw - object->_CC0.y > PI) {
        object->_CC0.y += 2.f * PI;
    }
    while (object->_CC0.y - yaw > PI) {
        object->_CC0.y -= 2.f * PI;
    }
    fn_8003ADC8(object, arg1, yaw, duration, arg4);
}

// TODO Scales the object and starts sequence arg2, if it is not negative.
void fn_8003AE84(Unk80036F88 *object, const GSvec *scale, s32 arg2, u32 easing, f32 duration) {
    object->_004[6].fn_8005033C(object->_CCC.x, scale->x, &object->_CCC.x, easing, duration);
    object->_004[7].fn_8005033C(object->_CCC.y, scale->y, &object->_CCC.y, easing, duration);
    object->_004[8].fn_8005033C(object->_CCC.z, scale->z, &object->_CCC.z, easing, duration);
    if (arg2 >= 0) {
        fn_800399C8(object, arg2, 0.f, 1.f);
    }
}

// TODO Scales the object with springs.
void fn_8003AF50(Unk80036F88 *object, const GSvec *scale, u32 arg2, u32 arg3, f32 arg4, f32 arg5) {
    // This local is only there to copy arg4 and arg5 to their registers in the order of the original.
    f32 lastArgument = arg5;
    object->_220[0].fn_80051134(arg2, &object->_CCC.x, arg3, FALSE, scale->x, arg4, lastArgument, 0.f, 0.f);
    object->_220[1].fn_80051134(arg2, &object->_CCC.y, arg3, FALSE, scale->y, arg4, lastArgument, 0.f, 0.f);
    object->_220[2].fn_80051134(arg2, &object->_CCC.z, arg3, FALSE, scale->z, arg4, lastArgument, 0.f, 0.f);
}

// TODO Attaches the object to the node of a kind of parent.
void fn_8003B044(Unk80036F88 *object, Unk80036F88 *parent, u32 kind, u32 flags) {
    if (!(flags & 0x80000000)) {
        if (flags & 8) {
            flags &= ~8;
            if (flags & 1) {
                flags |= 0x40;
            }
            if (flags & 2) {
                flags |= 0x80;
            }
            if (flags & 4) {
                flags |= 0x100;
            }
        }
        if (!(flags & 1)) {
            flags |= 9;
        }
        if (!(flags & 2)) {
            flags |= 0x12;
        }
    }
    GSnull *node = fn_800398EC(parent, kind);
    if (node) {
        object->_C04->getRootNode()->initTransform(true);
        node->attachChild((u16)flags, object->_C04, NULL, 3);
        object->_D70 = parent;
        object->_D74 = kind;
    }
}

// TODO Detaches the object from its parent.
void fn_8003B14C(Unk80036F88 *object) {
    if (object->_D70) {
        GSnull *node = fn_800398EC(object->_D70, object->_D74);
        if (node) {
            node->unattachChild(object->_C04);
        }
        object->_D70 = NULL;
    }
    object->_004[12].fn_80050388();
    object->_004[13].fn_80050388();
    object->_004[14].fn_80050388();
    object->_D64 = 0.f;
    object->_D68 = 0.f;
    object->_D6C = 0.f;
}

// TODO Puts an attached object at a distance from its parent, in the direction of two angles.
void fn_8003B1CC(Unk80036F88 *object, f32 arg1, f32 arg2, f32 distance) {
    if (object->_D70 && !(distance < EPSILON && distance > -EPSILON)) {
        GSvec position;
        GSquat rotation;
        setAngles(rotation, -arg2, arg1, 0.f);
        GSvec offset(0.f, 0.f, distance);
        position = rotateVec(offset, rotation);
        fn_8003881C(object, &position);
        object->_D64 = distance;
        object->_D68 = arg1;
        object->_D6C = arg2;
    }
}

// TODO fn_8003B1CC with an animation.
void fn_8003B2D0(Unk80036F88 *object, u32 easing, f32 arg2, f32 arg3, f32 distance, f32 duration) {
    if (object->_D70) {
        GSvec position = fn_800387E0(object);
        object->_004[12].fn_8005033C(object->_D64, distance, &object->_D64, easing, duration);
        object->_004[13].fn_8005033C(object->_D68, arg2, &object->_D68, easing, duration);
        object->_004[14].fn_8005033C(object->_D6C, arg3, &object->_D6C, easing, duration);
    }
}

// TODO Mask of the values that are being animated.
u32 fn_8003B388(Unk80036F88 *object) {
    u32 mask = 0;
    for (s32 i = 0; i < 15; i++) {
        if (object->_004[i]._00) {
            mask |= lbl_8040A3F0[i];
        }
    }
    return mask;
}

// TODO 1 if the animation of a node has ended, 2 if it has started again, 0 otherwise.
s32 fn_8003B41C(Unk80036F88 *object) {
    if (object->_C04 == NULL) {
        return 0;
    }
    u16 nodeCount = getNodeCount(object->_C04);
    for (u16 i = 0; i < nodeCount; i++) {
        GSnull *node = getNode(object, i);
        if (node && hasAnimation(node)) {
            if (isAnimFinished(node)) {
                return 1;
            }
            if (isAnimLooped(node)) {
                return 2;
            }
        }
    }
    return 0;
}

// TODO Whether the animation of a node has ended or has started again.
BOOL fn_8003B54C(Unk80036F88 *object) {
    if (object->_C04 == NULL) {
        return FALSE;
    }
    u16 nodeCount = getNodeCount(object->_C04);
    for (u16 i = 0; i < nodeCount; i++) {
        GSnull *node = getNode(object, i);
        if (node && hasAnimation(node) && (isAnimFinished(node) || isAnimLooped(node))) {
            return TRUE;
        }
    }
    return FALSE;
}

// TODO Position of a node from its index in the file, or zero.
GSvec fn_8003B674(Unk80036F88 *object, s32 index) {
    if (object->_C04) {
        u16 nodeCount = getNodeCount(object->_C04);
        if (index >= 0 && index < nodeCount) {
            return object->_C04->getNode(index)->getTransform()->getTrans();
        }
    }
    return GSvec(0.f, 0.f, 0.f);
}

// TODO Lower corner of the bounding box, or zero.
GSvec fn_8003B6F4(Unk80036F88 *object) {
    GSboundingBox *box = object->_C04 ? getBoundingBox(object->_C04) : NULL;
    if (box == NULL) {
        return GSvec(0.f, 0.f, 0.f);
    }
    return box->mMin;
}

// TODO Upper corner of the bounding box, or zero.
GSvec fn_8003B744(Unk80036F88 *object) {
    GSboundingBox *box = object->_C04 ? getBoundingBox(object->_C04) : NULL;
    if (box == NULL) {
        return GSvec(0.f, 0.f, 0.f);
    }
    return box->mMax;
}

// TODO Height of the lowest point of the object.
f32 fn_8003B794(Unk80036F88 *object) {
    GSvec position = fn_800387E0(object);
    GSboundingBox *box = object->_C04 ? getBoundingBox(object->_C04) : NULL;
    if (box == NULL) {
        return position.y;
    }
    return box->mMin.y + position.y;
}

// TODO Meant as the height of the middle of the object, but fn_8003B794 already adds position.y, which this adds again.
f32 fn_8003B7FC(Unk80036F88 *object) {
    GSvec position = fn_800387E0(object);
    GSboundingBox *box = &object->_C0C;
    f32 height = getHeight(box);
    f32 bottom = fn_8003B794(object);
    return position.y + (bottom + 0.5f * height);
}

// TODO Position of the object at the height of fn_8003B7FC.
GSvec fn_8003B890(Unk80036F88 *object) {
    GSvec position = fn_800387E0(object);
    position.y = fn_8003B7FC(object);
    return position;
}

// TODO Per-frame update.
// TODO Does not match yet: the alpha given to GSobject::fn_801F611C is loaded into r4 and masked there, here it goes
// through r0 (same size). It matches when that function takes a u8 instead of a u32.
void fn_8003B8D4(Unk80036F88 *object, f32 deltaTime) {
    GSobject *model;
    GSquat rotation;
    u32 changed = 0;
    fn_800379A8(object);
    if (object->_C04 == NULL) {
        return;
    }
    for (s32 i = 0; i < 15; i++) {
        if (object->_004[i].fn_80050394(deltaTime)) {
            changed |= lbl_8040A3F0[i];
        }
    }
    GScolor<u8> color;
    if (object->_494.fn_80050394(deltaTime)) {
        color.r = object->_C28.r;
        color.g = object->_C28.g;
        color.b = object->_C28.b;
        color.a = object->_C28.a;
        if (object->_C68 == 0x100) {
            for (u8 i = 0; i < getSceneObjectCount(object->_C00); i++) {
                GSobject *sceneObject = object->_C00->getObject(i);
                if (sceneObject) {
                    sceneObject->fn_801F620C(color);
                }
            }
        } else {
            object->_C04->fn_801F620C(color);
        }
    }
    if (object->_4D0.fn_80050394(deltaTime)) {
        color.r = object->_C38.r;
        color.g = object->_C38.g;
        color.b = object->_C38.b;
        color.a = object->_C38.a;
        if (object->_C68 == 0x100) {
            for (u8 i = 0; i < getSceneObjectCount(object->_C00); i++) {
                GSobject *sceneObject = object->_C00->getObject(i);
                if (sceneObject) {
                    sceneObject->fn_801F6194(color);
                }
            }
        } else {
            object->_C04->fn_801F6194(color);
        }
    }
    if (object->_460.fn_80050394(deltaTime)) {
        fn_8003A958(object, object->_C78, object->_C74);
    }
    for (s32 i = 0; i < 3; i++) {
        if (object->_220[i].fn_80050394(deltaTime)) {
            changed |= lbl_8040A3F0[i + 6];
        }
    }
    if (object->_D70) {
        fn_8003B1CC(object, object->_D68, object->_D6C, object->_D64);
    }
    fn_8003DB40(object, deltaTime);
    fn_8003CBB8(object, deltaTime);
    if (object->_D80 > 0.f && object->_D8C > 0.f) {
        object->_D8C -= deltaTime;
        if (object->_D8C < 0.f) {
            object->_D8C = 0.f;
            setBlendFactor(object->_C04, 1.f);
            startBlendAnimation(object->_C04);
        } else {
            f32 blendFactor = 1.f - object->_D8C / object->_D80;
            if (blendFactor > 1.f) {
                blendFactor = 1.f;
            }
            if (blendFactor < 0.f) {
                blendFactor = 0.f;
            }
            setBlendFactor(object->_C04, blendFactor);
        }
    }
    if (changed & 7) {
        GSvec position;
        position = object->_CB4;
        GSnull **nodes = getNodes(object->_C04);
        if (nodes && nodes[0]) {
            setLocalTranslation(nodes[0], position);
        }
    }
    if (changed & 0x38) {
        GSvec angles;
        angles = object->_CC0;
        GSmath::eulerToQuat(&rotation, &angles);
        GSnull **nodes = getNodes(object->_C04);
        if (nodes && nodes[0]) {
            setLocalRotation(nodes[0], rotation);
        }
    }
    if (changed & 0x1C0) {
        GSvec scale;
        scale = object->_CCC;
        GSnull **nodes = getNodes(object->_C04);
        if (nodes && nodes[0]) {
            setLocalScale(nodes[0], scale);
        }
    }
    if (changed & 0x200) {
        object->_C04->fn_801F611C((u8)(255.f * object->_C70));
    }
    if (object->_CB0 && *object->_CB0 >= 0) {
        u16 animId = fn_8003C25C(object, *object->_CB0);
        s32 state = fn_8003B41C(object);
        if (object->_00 & 0x4000) {
            fn_8003D4B4(object);
        } else if (!object->_C04->fn_801F5EBC() && (state == 1 || state == 2) &&
                   animId != object->_C04->getBaseAnimId()) {
            object->_C04->startAnimation(animId,
                                         getAnimation(object->_C04, animId)->_28,
                                         0.f,
                                         1.f,
                                         false,
                                         false,
                                         false);
            object->_BF8 = animId;
            object->_BF6 = *object->_CB0;
            object->_CB0++;
            if (object->_BF6 == 0 || object->_BF6 == 0x10) {
                object->_00 |= 0x20000;
            } else {
                object->_00 &= ~0x20000;
            }
        }
    }
    if (object->_00 & 0x200000) {
        object->_D78 -= deltaTime;
        if (object->_D78 < 0.f) {
            fn_80039C10(object);
        }
    }
    if (!(object->_00 & 0x2000) && (object->_00 & 0x20000)) {
        object->_C6C -= deltaTime;
        if (object->_C6C < 0.f) {
            object->_C6C = 4.f + randomFloat();
            u16 animId = fn_8003C25C(object, 0x13);
            model = object->_C04;
            GSanimationData *animation = getAnimation(model, animId);
            if (animation && strncmp(animation->mName, "tx_", 3) == 0 && animId != 0xff) {
                if (object->_510 == 0x59) {
                    GSmaterial *material = getMeshMaterial(model, 3);
                    if (material) {
                        material->startAnimation(animId, 0, 0.f, 1.f);
                    }
                } else {
                    model->startAnimation(animId, 0, 0.f, 1.f, false, false, false);
                }
            }
        }
    }
    if (object->_00 & 0x40000) {
        GSanimationData *animation = getAnimation(object->_C04, object->_C04->getBaseAnimId());
        if (object->_CA0 < 3) {
            f32 time = object->_C04->fn_801F5B44();
            if (getAnimationTime(animation, object->_CA0) <= time) {
                object->_00 &= ~0x40000;
                object->_CAC(object, object->_CA0, object->_CA4, object->_CA8);
            }
        }
    }
}

// TODO Sets a callback for the moment when the current animation reaches a marker (0 and 1) or its end (2); another
// value clears it.
void fn_8003C224(Unk80036F88 *object, Unk8003C224 callback, u32 arg2, u32 arg3, u32 arg4) {
    if (arg2 >= 3) {
        object->_00 &= ~0x40000;
    } else {
        object->_CA0 = arg2;
        object->_CA4 = arg3;
        object->_CA8 = arg4;
        object->_CAC = callback;
        object->_00 |= 0x40000;
    }
}

// TODO Index of the animation of a kind in the file.
u16 fn_8003C25C(Unk80036F88 *object, u16 kind) {
    Unk8063EA80 *manager = fn_8003E15C();
    if (manager) {
        return fn_8003E7C4(manager, object->_510, kind, object->_514, object->_512);
    }
    return 0;
}

// TODO Sets _C28 at once; GSobject::fn_801F620C uses it.
void fn_8003C2C4(Unk80036F88 *object, GScolor<u8> &color) {
    if (object->_C04 == NULL) {
        return;
    }
    if (object->_C68 == 0x100) {
        if (object->_C00 == NULL) {
            return;
        }
        for (u8 i = 0; i < getSceneObjectCount(object->_C00); i++) {
            GSobject *sceneObject = object->_C00->getObject(i);
            if (sceneObject) {
                sceneObject->fn_801F620C(color);
            }
        }
    } else {
        object->_C04->fn_801F620C(color);
        if (object->_50C == 2) {
            fn_8003FF5C(&object->_51C._008, color);
        }
    }
    object->_494.fn_80050388();
    object->_C28.r = color.r;
    object->_C28.g = color.g;
    object->_C28.b = color.b;
    object->_C28.a = color.a;
}

// TODO Changes _C28 over a duration.
void fn_8003C41C(Unk80036F88 *object, GScolor<u8> &color, u32 easing, f32 duration) {
    if (object->_C04) {
        GScolor<f32> target;
        target.r = color.r;
        target.g = color.g;
        target.b = color.b;
        target.a = color.a;
        object->_494.fn_8005033C(object->_C28, target, &object->_C28, easing, duration);
    }
}

// TODO Sets _C38 at once; GSobject::fn_801F6194 uses it.
void fn_8003C4BC(Unk80036F88 *object, GScolor<u8> &color) {
    if (object->_C04 == NULL) {
        return;
    }
    if (object->_C68 == 0x100) {
        if (object->_C00 == NULL) {
            return;
        }
        for (u8 i = 0; i < getSceneObjectCount(object->_C00); i++) {
            GSobject *sceneObject = object->_C00->getObject(i);
            if (sceneObject) {
                sceneObject->fn_801F6194(color);
            }
        }
    } else {
        object->_C04->fn_801F6194(color);
        if (object->_50C == 2) {
            fn_8003FFD8(&object->_51C._008, color);
        }
    }
    object->_4D0.fn_80050388();
    object->_C38.r = color.r;
    object->_C38.g = color.g;
    object->_C38.b = color.b;
    object->_C38.a = color.a;
}

// TODO Changes _C38 over a duration.
void fn_8003C614(Unk80036F88 *object, GScolor<u8> &color, u32 easing, f32 duration) {
    if (object->_C04) {
        GScolor<f32> target;
        target.r = color.r;
        target.g = color.g;
        target.b = color.b;
        target.a = color.a;
        object->_4D0.fn_8005033C(object->_C38, target, &object->_C38, easing, duration);
    }
}

// TODO Breaks the model into pieces, for a duration.
void fn_8003C6B4(Unk80036F88 *object, f32 duration) {
    if (object->_C04) {
        fn_8003CD4C(object);
        ModelBreak *effect = new ModelBreak(object->_C04);
        if (effect) {
            object->_C08 = effect;
            effect->_1e = object->_DB4;
            effect->_20 = object->_DB5;
            effect->_28 = object->_DC0;
            effect->_6c = duration;
            effect->_48 = object->_DB8;
            effect->_1f = object->_DB6;
            effect->_5c = object->_DC4;
            effect->_44 = object->_DBC;
            effect->_38 = object->_DD0;
            effect->_2c = object->_DDC;
            effect->_58 = object->_DE8;
            effect->_4c = object->_DEC;
            effect->_50 = object->_DF0;
            effect->_54 = object->_DF4;
            registerEffect(effect);
        }
    }
}

// TODO Calls GSobject::fn_801F6158 with the opposite of arg1.
void fn_8003C83C(Unk80036F88 *object, BOOL arg1) {
    if (object->_C04) {
        object->_C04->fn_801F6158(arg1 == 0);
    }
}

// TODO Sets the alpha (0 to 255) at once.
void fn_8003C858(Unk80036F88 *object, u8 alpha) {
    if (object->_C04) {
        object->_C04->fn_801F611C(alpha);
    }
    object->_C70 = alpha / 255.f;
}

// TODO Changes the alpha (0 to 255) over a duration.
void fn_8003C8C4(Unk80036F88 *object, u8 alpha, u32 easing, f32 duration) {
    f32 target = alpha / 255.f;
    object->_004[11].fn_8005033C(object->_C70, target, &object->_C70, easing, duration);
}

// TODO Clears Unk80036F88::_D30 for the constructor.
void fn_8003C91C(Unk8003C91C *arg0) {
    arg0->_00 = 0;
    arg0->_04 = arg0->_08 = arg0->_0C = arg0->_10 = 0.f;
    arg0->_14 = 0;
    arg0->_18 = GSvec2(10.f, 10.f);
    arg0->_20 = arg0->_28 = GSvec2(0.f, 0.f);
}

// TODO Projects a cached texture on the model, from the eye of a camera of unit 800400E8 towards its target.
void fn_8003C974(Unk80036F88 *object, u32 fsysId, u32 fileId, u32 cameraIndex) {
    object->_D30._14 = 1;
    GSvec *eye;
    Unk80040EA4 *camera = NULL;
    GStexture *texture;
    if (object->_C04) {
        Unk80040274 *cameraManager = fn_800401F4();
        if (cameraManager) {
            camera = fn_80040384(cameraManager, cameraIndex + 1);
        }
        if (camera) {
            texture = (GStexture *)GScache::getCachedFile(fsysId, fileId);
            eye = fn_80042590(camera);
            GSvec direction;
            direction = *eye - *fn_80041204(camera);
            direction.normalize();
            object->_D30._00 = object->_C04->fn_801F88EC(texture, eye, &direction, 0);
            object->_D30._30 = fn_8004E49C(fn_800396D4(object), 1.f);
            GSvec2 offset(0.f, 0.f);
            object->_C04->fn_801F8B40(object->_D30._00, &offset);
            setProjectorScale(object->_C04, object->_D30._00, object->_D30._18 * object->_D30._30);
            object->_D30._10 = 0.f;
            object->_D30._28 = GSvec2(0.f, 0.f);
            fn_8023E3C8(texture, GX_NEAR_MIP_NEAR, GX_NEAR_MIP_NEAR, 2);
            fn_8023E36C(texture, GX_REPEAT, GX_REPEAT);
        }
    }
}

// TODO Removes the projected texture.
void fn_8003CB04(Unk80036F88 *object) {
    if (object->_C04) {
        object->_C04->fn_801F8BC4(object->_D30._00);
    }
    object->_D30._14 = 0;
}

// TODO Sets the duration of the projected texture and of its fades; a duration of zero stops its
// update, but leaves it on the model.
void fn_8003CB4C(Unk80036F88 *object, f32 duration, f32 fadeIn, f32 fadeOut) {
    if (duration <= 0.f) {
        object->_D30._14 = 0;
        return;
    }
    object->_D30._04 = duration;
    if (duration < fadeIn) {
        fadeIn = duration;
    }
    if (duration < fadeOut) {
        fadeOut = duration;
    }
    object->_D30._0C = fadeIn;
    object->_D30._08 = fadeOut;
}

// TODO Sets the movement of the projected texture.
void fn_8003CB90(Unk80036F88 *object, GSvec2 *arg1) {
    object->_D30._20 = *arg1;
}

// TODO Sets the scale of the projected texture.
void fn_8003CBA4(Unk80036F88 *object, GSvec2 *arg1) {
    object->_D30._18 = *arg1;
}

// TODO Moves and fades the projected texture.
void fn_8003CBB8(Unk80036F88 *object, f32 deltaTime) {
    if (object->_D30._14 == 0) {
        return;
    }
    if (object->_D30._04 < object->_D30._10) {
        fn_8003CB04(object);
        return;
    }
    object->_D30._28 += object->_D30._20 * object->_D30._30;
    if (object->_C04) {
        object->_C04->fn_801F8B40(object->_D30._00, &object->_D30._28);
    }
    if (object->_D30._10 < object->_D30._0C && object->_D30._0C > 0.f) {
        f32 progress = object->_D30._10 / object->_D30._0C;
        if (object->_C04) {
            object->_C04->fn_801F8BA0(object->_D30._00, 255.f * progress);
        }
    } else if (object->_D30._10 > object->_D30._04 - object->_D30._08 && object->_D30._08 > 0.f) {
        f32 progress = (object->_D30._10 - (object->_D30._04 - object->_D30._08)) / object->_D30._08;
        if (object->_C04) {
            object->_C04->fn_801F8BA0(object->_D30._00, 255.f - 255.f * progress);
        }
    } else {
        object->_C04->fn_801F8BA0(object->_D30._00, 255);
    }
    object->_D30._10 += deltaTime;
}

// TODO Frees the effect.
void fn_8003CD4C(Unk80036F88 *object) {
    if (object->_C08) {
        delete object->_C08;
        object->_C08 = NULL;
    }
}

// TODO Covers the model with needles.
void fn_8003CDA4(Unk80036F88 *object) {
    if (object->_C04) {
        fn_8003CD4C(object);
        Needles *effect = new Needles(object->_C04, 0);
        if (effect) {
            object->_C08 = effect;
            effect->_1c = GSvec2(0.1f, 0.5f);
            effect->_24 = 1;
            registerEffect(effect);
        }
    }
}

// TODO A camera of the model, or NULL.
GScamera *fn_8003CE88(Unk80036F88 *object, s32 index) {
    if (object->_C04 && index < getCameraCount(object->_C04)) {
        return getCamera(object->_C04, index);
    }
    return NULL;
}

// TODO Gives the object back to the manager that created it.
void fn_8003CF0C(Unk80036F88 *object) {
    Unk8063EA80 *manager = fn_8003E15C();
    if (object == NULL || manager == NULL) {
        return;
    }
    fn_8003E238(manager, object);
}

// TODO Loads the model of a species. 0x147 (Spinda) also needs the two textures of its spots.
BOOL fn_8003CF54(Unk80036F88 *object, u16 species, u8 arg2, u16 arg3, u16 arg4, u32 spotOffsets) {
    Unk8063EA80 *manager = fn_8003E15C();
    if (manager == NULL) {
        return FALSE;
    }
    u32 fsysId = fn_8003E698(manager, species, arg3, arg4);
    u32 fileId = fn_8003E6E0(manager, species, arg2, arg3, arg4);
    if (fsysId == 0 || fileId == 0) {
        return FALSE;
    }
    u32 keptFlags = object->_00 & 0x800;
    fn_800375A4(object);
    object->_00 |= keptFlags;
    fn_80036F88(fsysId, fileId);
    if (species == 0x147) {
        fn_80036F88(fsysId, 0x9310C00);
        fn_80036F88(fsysId, 0x9300C00);
        object->_C58[0].fsysId = fsysId;
        object->_C58[0].fileId = 0x9310C00;
        object->_C58[1].fsysId = fsysId;
        object->_C58[1].fileId = 0x9300C00;
    }
    object->_CD8._00 = 0;
    object->_CD8.fileId = 0;
    GSfsys::fn_80249890(fsysId);
    GSfsys::releaseAllCacheEntriesForFsys(fsysId);
    GSthreadManager::sInstance->sleepCurrentThread();
    object->_510 = species;
    object->_512 = arg4;
    object->_516 = arg2;
    object->_514 = arg3;
    object->_518 = spotOffsets;
    object->_50C = 1;
    fn_80037924(object, fsysId, fileId);
    object->_50C = 1;
    GSthreadManager::sInstance->sleepCurrentThread();
    return TRUE;
}

// TODO Loads the model of a trainer. The models of some trainers are made of parts.
BOOL fn_8003D0C0(Unk80036F88 *object, u16 trainer, u32 arg2, s8 arg3, u8 *parts) {
    u32 fsysId;
    u32 fileId;
    if (trainer >= lbl_8063CE34._28.fn_80395DE4()) {
        return FALSE;
    }
    if (arg2) {
        fsysId = lbl_8063CE34._28.fn_80395ED8(trainer);
        fileId = lbl_8063CE34._28.fn_80395F0C(trainer);
    } else {
        fsysId = lbl_8063CE34._28.fn_80395E70(trainer);
        fileId = lbl_8063CE34._28.fn_80395EA4(trainer);
    }
    if (fsysId == 0 || fileId == 0) {
        return FALSE;
    }
    u32 keptFlags = object->_00 & 0x800;
    fn_800375A4(object);
    object->_00 |= keptFlags;
    object->_510 = trainer + 999;
    object->_514 = arg2 ? 0 : 1;
    void *cachedFile = GScache::getCachedFile(fsysId, fileId);
    object->_51C._000 = trainer;
    object->_51C._004 = arg2;
    if (arg3 >= 0) {
        object->_51C._005 = arg3;
    }
    if (lbl_8063CE34._28.fn_80395E00(trainer)) {
        object->_51C._002 = lbl_8063CE34._28.fn_80395E38(trainer);
        fn_8003F29C(&object->_51C._008, trainer, arg2, arg3, parts, 1);
    } else {
        object->_51C._002 = -1;
        fn_8003E9A0(&object->_51C._008);
        if (cachedFile == NULL) {
            GSfsys::loadFsysEntry(fsysId, fileId);
            while (GScache::getCachedFile(fsysId, fileId) == NULL) {
                GSthreadManager::sInstance->sleepCurrentThread();
            }
        }
        GScache::incrementRefCount(fsysId, fileId);
    }
    fn_80037924(object, fsysId, fileId);
    object->_50C = 2;
    GSfsys::fn_80249890(fsysId);
    GSfsys::releaseAllCacheEntriesForFsys(fsysId);
    return TRUE;
}

// TODO A value of the species in the table lbl_8063CE34._00.
f32 fn_8003D2A0(Unk80036F88 *object) {
    s32 row;
    Unk8063EA80 *manager = fn_8003E15C();
    if (manager) {
        row = fn_8003E544(manager, object->_510, object->_514, 0);
    } else {
        return 0.f;
    }
    return lbl_8063CE34._00.fn_803913B4(row);
}

// TODO fn_8003D0C0 for a trainer and its parts in one structure.
BOOL fn_8003D304(Unk80036F88 *object, Unk8003D304 *trainer, u32 arg2, s8 arg3) {
    if (trainer == NULL) {
        return FALSE;
    } else {
        return fn_8003D0C0(object, trainer->_0, arg2, arg3, trainer->_2);
    }
}

// TODO Changes one part of a trainer model.
BOOL fn_8003D32C(Unk80036F88 *object, u32 slot, u32 part) {
    BOOL changed = FALSE;
    if (lbl_8063CE34._28.fn_80395E00(object->_51C._000)) {
        changed = fn_8003F528(&object->_51C._008, slot, part);
        object->_00 |= 0x200;
    }
    return changed;
}

// TODO Changes the parts of a trainer model.
BOOL fn_8003D3B8(Unk80036F88 *object, u8 *parts) {
    BOOL changed = FALSE;
    if (lbl_8063CE34._28.fn_80395E00(object->_51C._000)) {
        changed = fn_8003F604(&object->_51C._008, parts);
        object->_00 |= 0x200;
    }
    return changed;
}

// TODO Creates the parts of a trainer model.
void fn_8003D434(Unk80036F88 *object) {
    if (lbl_8063CE34._28.fn_80395E00(object->_51C._000)) {
        fn_8003F6F4(&object->_51C._008, object->_C04, (object->_00 >> 11) & 1);
    }
}

// TODO Sets flag 0x800, which survives the loading of another model.
void fn_8003D48C(Unk80036F88 *object, BOOL arg1) {
    if (arg1) {
        object->_00 |= 0x800;
    } else {
        object->_00 &= ~0x800;
    }
}

// TODO Starts state 0, which freezes the model.
void fn_8003D4B4(Unk80036F88 *object) {
    fn_8003D4D4(object, 0);
}

// TODO Starts state 1.
void fn_8003D4BC(Unk80036F88 *object) {
    fn_8003D4D4(object, 1);
}

// TODO Starts state 2.
void fn_8003D4C4(Unk80036F88 *object) {
    fn_8003D4D4(object, 2);
}

// TODO Starts state 3.
void fn_8003D4CC(Unk80036F88 *object) {
    fn_8003D4D4(object, 3);
}

// TODO Starts a state and its particle. The states 1 and 2 show the particle instead of the model.
void fn_8003D4D4(Unk80036F88 *object, s32 state) {
    u32 fileId;
    BOOL active;
    u32 kind;
    switch (state) {
        case 0:
            fileId = 0x19F90A00;
            active = hasFlag(object, 0x4000);
            object->_00 |= 0x4000;
            kind = 0;
            if (object->_C04) {
                getObjectFlags(object->_C04) |= 0x10;
            }
            break;
        case 1:
            active = hasFlag(object, 0x80000);
            fileId = 0x1CF70A00;
            object->_00 |= 0x80000;
            kind = -2;
            break;
        case 2:
            active = hasFlag(object, 0x100000);
            fileId = 0x1CF60A00;
            object->_00 |= 0x100000;
            kind = -2;
            break;
        case 3: {
            fileId = 0x19FB0A00;
            kind = 1;
            active = hasFlag(object, 0x2000);
            u16 animId = fn_8003C25C(object, 0x14);
            if (animId < 0xff) {
                object->_C04->startAnimation(animId, 0, 0.f, 1.f, true, true, false);
            }
            object->_00 |= 0x2000;
            break;
        }
        default: return;
    }
    if (!active) {
        GSnull *node = fn_800398EC(object, kind);
        if (node == NULL) {
            return;
        }
        void *file = GScache::getCachedFile(0xc, (fileId & 0x7FFF0000) | 0xe00);
        if (file == NULL) {
            return;
        }
        if (object->_C90[state]) {
            delete object->_C90[state];
        }
        object->_C90[state] = new GSparticle(file);
        node->attachChild(1, object->_C90[state], NULL, 3);
        f32 scale = fn_8004E49C(fn_800396D4(object), 1.f);
        setLocalScale(object->_C90[state], GSvec(scale, scale, scale));
        startParticle(object->_C90[state], 0.f);
    }
    if (state == 1 || state == 2 || (object->_00 & 0x400000)) {
        fn_80037D2C(object, !(object->_00 & 1));
        fn_80037D2C(object, !(object->_00 & 1));
        fn_80038020(object);
    }
}

// TODO Ends state 0.
void fn_8003D80C(Unk80036F88 *object) {
    fn_8003D82C(object, 0);
}

// TODO Ends state 1.
void fn_8003D814(Unk80036F88 *object) {
    fn_8003D82C(object, 1);
}

// TODO Ends state 2.
void fn_8003D81C(Unk80036F88 *object) {
    fn_8003D82C(object, 2);
}

// TODO Ends state 3.
void fn_8003D824(Unk80036F88 *object) {
    fn_8003D82C(object, 3);
}

// TODO Ends a state and frees its particle.
void fn_8003D82C(Unk80036F88 *object, s32 state) {
    switch (state) {
        case 0:
            if (!hasFlag(object, 0x4000)) {
                return;
            }
            if (object->_C04) {
                getObjectFlags(object->_C04) &= ~0x10;
            }
            object->_00 &= ~0x4000;
            break;
        case 1:
            if (!hasFlag(object, 0x80000)) {
                return;
            }
            object->_00 &= ~0x80000;
            break;
        case 2:
            if (!hasFlag(object, 0x100000)) {
                return;
            }
            object->_00 &= ~0x100000;
            break;
        case 3: {
            if (!hasFlag(object, 0x2000)) {
                return;
            }
            u16 animId = fn_8003C25C(object, 0x15);
            if (object->_C04) {
                object->_C04->fn_801F58FC();
                if (animId < 0xff) {
                    object->_C04->startAnimation(animId, 0, 0.f, 1.f, false, false, false);
                }
            }
            object->_00 &= ~0x2000;
            break;
        }
        default: return;
    }
    if (object->_C90[state]) {
        stopParticle(object->_C90[state], 0.f);
        delete object->_C90[state];
        object->_C90[state] = NULL;
    }
    if (state == 1 || state == 2) {
        fn_80037D2C(object, !(object->_00 & 1));
        fn_80037D2C(object, !(object->_00 & 1));
        fn_80038020(object);
    }
}

// TODO Renders the object into a texture, which takes two frames.
BOOL fn_8003D9FC(Unk80036F88 *object, GStexture *texture, GScamera *camera, GSscene *scene, const GXColor &clearColor) {
    if (texture == NULL || camera == NULL || scene == NULL || object->_C04 == NULL) {
        return FALSE;
    }
    _UnkHierModuleClass_1 *renderList = GShierarchyModule::fn_80200B2C(texture, camera, scene, clearColor, 1);
    if (renderList == NULL) {
        return FALSE;
    }
    renderList->fn_80200C54(object->_C04);
    if (object->_50C == 2 && lbl_8063CE34._28.fn_80395E00(object->_51C._000)) {
        fn_8003FD78(&object->_51C._008, renderList, TRUE);
    }
    GSthreadManager::sInstance->sleepCurrentThread();
    GSthreadManager::sInstance->sleepCurrentThread();
    renderList->fn_80200D08(object->_C04);
    if (object->_50C == 2 && lbl_8063CE34._28.fn_80395E00(object->_51C._000)) {
        fn_8003FD78(&object->_51C._008, renderList, FALSE);
    }
    renderList->fn_80200D78();
    return TRUE;
}

// TODO Loads the particles of _D04.
void fn_8003DB24(Unk80036F88 *object) {
    fn_8003712C(&object->_D04, 0x199C0A00);
}

// TODO Sets when the particles of _D04 appear.
void fn_8003DB34(Unk80036F88 *object, f32 height, f32 interval) {
    object->_D04._04 = height;
    object->_D04._08 = interval;
}

// TODO Puts a particle of _D04 on the ground under up to two of the nodes that are near it.
void fn_8003DB40(Unk80036F88 *object, f32 deltaTime) {
    if (object->_D04._00 == 0) {
        return;
    }
    if (object->_C04 && object->_D04._0C >= object->_D04._08) {
        u16 nodeCount = getNodeCount(object->_C04);
        s32 spawned = 0;
        for (s32 i = 0; i < nodeCount; i++) {
            // TODO The original also indexes the 6 entries with the index of the node.
            if (object->_D04._14[i]) {
                GSvec position = object->_C04->getNode(i)->getTransform()->getTrans();
                if (position.y <= object->_D04._04 && position.y > 0.01f) {
                    position.y = 0.f;
                    fn_8004E354(object->_D04._14[object->_D04._10], fn_800396D4(object), 1.f);
                    GSvec angles = fn_80038A94(object);
                    Unk8004DF4C *entry = object->_D04._14[object->_D04._10];
                    if (entry->_40) {
                        GSquat rotation;
                        GSmath::eulerToQuat(&rotation, &angles);
                        setLocalRotation(entry->_40, rotation);
                    }
                    if (object->_D04._14[object->_D04._10]->_40) {
                        setLocalTranslation(object->_D04._14[object->_D04._10]->_40, position);
                    }
                    fn_8004E7C8(object->_D04._14[object->_D04._10], 0.f);
                    if (++object->_D04._10 >= 6) {
                        object->_D04._10 = 0;
                    }
                    spawned++;
                    object->_D04._0C = 0.f;
                    if (spawned >= 2) {
                        return;
                    }
                }
            }
        }
    }
    object->_D04._0C += deltaTime;
}

// TODO Starts spawning the particles of _D04.
void fn_8003DD90(Unk80036F88 *object) {
    object->_D04._00 = 1;
    object->_D04._0C = 0.f;
}

// TODO Stops spawning the particles of _D04; with arg1, also stops those that are shown.
void fn_8003DDA4(Unk80036F88 *object, BOOL arg1) {
    object->_D04._00 = 0;
    object->_D04._0C = 0.f;
    if (arg1) {
        for (s32 i = 0; i < 6; i++) {
            Unk8004DF4C *entry = object->_D04._14[i];
            if (entry && entry->_40) {
                stopParticle(entry->_40, 0.f);
            }
        }
    }
}

// TODO Whether the particles of _D04 are being spawned.
u8 fn_8003DE50(Unk80036F88 *object) {
    return object->_D04._00;
}

// TODO Stops the particles of _D04 and frees them.
void fn_8003DE58(Unk80036F88 *object) {
    fn_8003DDA4(object, TRUE);
    fn_800371D4(&object->_D04);
}

// TODO Chooses the viewports that show the particles of _D04.
void fn_8003DE90(Unk80036F88 *object, BOOL arg1, BOOL arg2) {
    if (object->_D04._00 || object->_C04) {
        for (s32 i = 0; i < 6; i++) {
            if (object->_D04._14[i]) {
                fn_8004E678(object->_D04._14[i], arg1, arg2);
            }
        }
    }
}

// TODO Calls GSobject::fn_801F9744 or GSobject::fn_801F9808.
void fn_8003DF1C(Unk80036F88 *object, BOOL arg1) {
    if (object->_C04) {
        if (arg1) {
            object->_C04->fn_801F9744();
        } else {
            object->_C04->fn_801F9808();
        }
    }
}

// TODO A node of an object of the scene, or NULL.
GSnull *fn_8003DF3C(Unk80036F88 *object, u16 objectIndex, u16 nodeIndex) {
    if (object->_C00) {
        GSobject *sceneObject = object->_C00->getObject(objectIndex);
        if (sceneObject) {
            return sceneObject->getNode(nodeIndex);
        }
    }
    return NULL;
}

// TODO Whether the model has an animation of kind 10, that is, whether it floats.
BOOL fn_8003DFC0(Unk80036F88 *object) {
    return fn_8003C25C(object, 10) != fn_8003C25C(object, 0);
}
