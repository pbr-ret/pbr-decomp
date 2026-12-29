#include ".unsorted/80155B50.hpp"

#include ".unsorted/8000ADC0.hpp"
#include ".unsorted/80035CB0.hpp"
#include ".unsorted/800559D4.hpp"
#include ".unsorted/80250F18.hpp"
#include "gs/GScache.hpp"
#include "gs/GShierarchyModule.hpp"
#include "gs/GSobject.hpp"
#include "gs/GSrender.hpp"
#include "gs/GSscene.hpp"
#include "gs/GSsceneData.hpp"
#include "gs/render/GSrenderTarget.hpp"
#include "gs/render/GStexture.hpp"
#include "gs/scene/GScamera.hpp"
#include "gs/scene/GSlight.hpp"
#include "gs/scene/GSmesh.hpp"
#include "gs/scene/GSmodel.hpp"
#include "gs/scene/GSparticle.hpp"

#include <string.h>

#include "common.hpp"

// TODO Defined by GSmenuModule.cpp, which has no declaration for them yet.
extern "C" {
void fn_80203810(GSobject *object);
GStexture *fn_80203A68(const u16 *text, u32 fontId, const GScolor<u8> *color, const GScolor<u8> *background);
void fn_80203BFC(GStexture *texture);
}

// TODO The colors CLEAR and WHITE of GSrender.cpp.
extern GScolor<u8> lbl_8063F69C;
extern GScolor<u8> lbl_8063F6A4;

// Number of frames in which the gauge moves, by Unk80155B50_014::_65.
/* 0x8041E818 */ static f32 lbl_8041E818[] = {10.0f, 55.0f, 10.0f, 35.0f, 15.0f, 0.0f};
// File of the particles for each type.
/* 0x8041E830 */ static u32 lbl_8041E830[] = {
    0x06040A00,
    0x1B5F0A00,
    0x1B600A00,
    0x1B640A00,
    0x1B630A00,
    0x1B660A00,
    0x1B5B0A00,
    0x1B610A00,
    0x1B670A00,
    0x06040A00,
    0x12250A00,
    0x1B680A00,
    0x1B620A00,
    0x1B5D0A00,
    0x1B650A00,
    0x12260A00,
    0x1B5C0A00,
    0x1B5E0A00,
};
// Sound for each type.
/* 0x8041E878 */ static s32 lbl_8041E878[] = {
    0x235,
    0x23C,
    0x245,
    0x244,
    0x241,
    0x23D,
    0x242,
    0x237,
    0x23E,
    0x239,
    0x23B,
    0x23F,
    0x240,
    0x243,
    0x236,
    0x246,
    0x238,
    0x23A,
};
/* 0x8063EFD0 */ static Unk80155B50 *lbl_8063EFD0;

// TODO The gs classes have no accessor for these members yet. Only the helpers below read them at their offset, as in
// 80036F88.cpp; they go away once the classes have the accessors.
template <typename T>
static inline T &engineMember(const void *object, u32 offset) {
    return *(T *)((u8 *)object + offset);
}

static inline GSnull **getNodes(GSobject *object) {
    return engineMember<GSnull **>(object, 0x8);
}

static inline u16 getNodeCount(const GSobject *object) {
    return engineMember<const u16>(object, 0xDE);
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

static inline const GSmaterialData *getMaterialData(const GSmaterial *material) {
    return engineMember<const GSmaterialData *const>(material, 0xC);
}

static inline u16 &getNodeFlags(GSnull *node) {
    return engineMember<u16>(node, 0x10);
}

static inline void setLocalTranslation(GSnull *node, const GSvec &translation) {
    engineMember<GSvec>(node, 0x20) = translation;
    node->markNeedsUpdate(true);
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

static inline const GSanimationPlayer *getPlayer(const GSnull *node) {
    return engineMember<GSanimationPlayer *const>(node, 0x4);
}

static inline const GSkeyframeData *getAnimation(const GSanimationPlayer *player) {
    return engineMember<GSkeyframeData *const>(player, 0x0);
}

static inline u16 getPlayerFlags(const GSanimationPlayer *player) {
    return engineMember<const u16>(player, 0x6);
}

// GSanimationPlayer::isPlaying does not match in fn_801573E4.
static inline bool isPlaying(const GSanimationPlayer *player) {
    return getAnimation(player) && (getPlayerFlags(player) & ANIM_FLAG_PLAYING);
}

static inline bool isLooped(const GSanimationPlayer *player) {
    return (getPlayerFlags(player) & ANIM_FLAG_LOOPED) || !isPlaying(player);
}

static inline bool isAnimLooped(const GSnull *node) {
    const GSanimationPlayer *player = getPlayer(node);
    if (player) {
        return isLooped(player);
    }
    return true;
}

static inline f32 getAnimLength(const GSnull *node) {
    const GSanimationPlayer *player = getPlayer(node);
    if (player) {
        const GSkeyframeData *animation = getAnimation(player);
        if (animation) {
            return animation->mAnimLength;
        }
        return 0.f;
    }
    return 0.f;
}

static inline GScamera *&getTargetCamera(GSrenderTarget *target) {
    return engineMember<GScamera *>(target, 0xC);
}

static inline void hideNode(GSnull *node) {
    if (node) {
        getNodeFlags(node) &= ~2;
    }
}

static inline GSmodel *getModelNode(GSnull *node) {
    if (node) {
        return node->getNodeType() == GS_NODE_MODEL ? static_cast<GSmodel *>(node) : NULL;
    }
    return NULL;
}

static inline void startParticle(GSparticle *particle, f32 delay) {
    particle->_104 = (particle->_104 | 1) & ~6;
    particle->_108 = delay;
}

static inline void stopParticle(GSparticle *particle, f32 delay) {
    particle->_104 |= 4;
    particle->_110 = delay;
}

static inline void setTextAlpha(Unk80155B50_014 *gauge, const GScolor<u8> &color) {
    gauge->_08[0]->fn_801F8BA0(gauge->_6c, color.a);
    gauge->_08[0]->fn_801F8BA0(gauge->_6d, color.a);
    gauge->_08[0]->fn_801F8BA0(gauge->_6e, color.a);
    gauge->_08[0]->fn_801F8BA0(gauge->_6f, color.a);
    gauge->_08[0]->fn_801F8BA0(gauge->_70, color.a);
}

Unk80155B50::Unk80155B50(const u32 *fileIds) {
    memset(_000, 0, sizeof(_000));
    memset(_014, 0, sizeof(_014));
    _008 = NULL;
    _010 = NULL;
    memset(_1e4, 0, sizeof(_1e4));
    fn_80253F9C(fn_80156C28, fn_80157188);
    void *file;
    for (int i = 0; i < 2; i++) {
        file = fn_80055D98(0x3EA, fileIds[i]);
        if (file) {
            fn_801E34DC(static_cast<GSsceneData *>(file), reinterpret_cast<u32>(file));
            _000[i] = static_cast<GSsceneData *>(file);
        }
    }
    lbl_8063EFD0 = this;
}

Unk80155B50::~Unk80155B50() {
    fn_80157730();
    if (_010) {
        delete _010;
        _010 = NULL;
    }
    fn_801572AC();
    fn_801574B4();
    fn_80253F9C(NULL, NULL);
    lbl_8063EFD0 = NULL;
}

// TODO Name: starts the gauge of a Pokemon. Returns the number of the gauge, from 1, or 0.
s32 Unk80155B50::fn_80155CBC(
    f32 x, f32 y, GSvec rotation, u32 hp, u32 previousHp, u32 maxHp, u32 arg6, u32 type, GSvec scale) {
    u32 index;
    Unk80155B50_014 *gauge = _014;
    for (index = 0; index < 4; index++, gauge++) {
        if (gauge->_67 && gauge->_68 == arg6) {
            fn_80157524(gauge);
            break;
        }
    }
    if (index == 4) {
        gauge = _014;
        for (index = 0; index < 4; index++, gauge++) {
            if (!gauge->_67) {
                break;
            }
        }
    }
    if (index == 4) {
        return 0;
    }
    if (type > TYPE_DARK) {
        type = TYPE_NORMAL;
    }
    if (rotation.x == 0.f && rotation.y == 0.f && rotation.z == 0.f) {
        rotation.x = 0.1f;
        rotation.y = 0.2f;
    }
    f32 change;
    if (previousHp >= hp) {
        change = (f32)(previousHp - hp) / (f32)maxHp;
    } else {
        change = (f32)(hp - previousHp) / (f32)maxHp;
    }
    if (change >= 0.66f) {
        gauge->_65 = 1;
    } else if (change >= 0.33f) {
        gauge->_65 = 3;
    } else {
        gauge->_65 = 4;
    }
    if (!fn_801564E4(gauge, 0) || !fn_801564E4(gauge, 1)) {
        fn_80157524(gauge);
        return 0;
    }
    GSnull *parent = gauge->_08[0]->getNode(1);
    parent->attachChild(7, gauge->_08[1]->getRootNode(), NULL, 3);
    GSvec position(x, y, 0.f);
    GSnull **nodes = getNodes(gauge->_08[0]);
    if (nodes && nodes[0]) {
        setLocalTranslation(nodes[0], position);
    }
    GSquat quat(rotation.x, rotation.y, rotation.z, 1.f);
    nodes = getNodes(gauge->_08[0]);
    if (nodes && nodes[0]) {
        setLocalRotation(nodes[0], quat);
    }
    nodes = getNodes(gauge->_08[0]);
    if (nodes && nodes[0]) {
        setLocalScale(nodes[0], scale);
    }
    gauge->_08[0]->startAnimation(0, 0, 0.f, 1.f, false, false, false);
    gauge->_5c = fn_80157680(gauge, 1) / (f32)maxHp;
    if (previousHp > maxHp) {
        previousHp = maxHp;
    }
    gauge->_08[1]->startAnimation(0, 0, gauge->_5c * (f32)(maxHp - previousHp), 0.f, false, false, false);
    gauge->_08[1]->fn_801F6194(GScolor<u8>(128, 128, 128, 0));
    gauge->_60 = 0;
    gauge->_66 = type;
    fn_801565E4(gauge, arg6, GScolor<u8>(255, 255, 255, 255), TRUE);
    gauge->_4c = hp;
    if (previousHp >= hp) {
        gauge->_50 = (f32)(previousHp - hp) / lbl_8041E818[gauge->_65];
    } else {
        gauge->_50 = -((f32)(hp - previousHp) / lbl_8041E818[gauge->_65]);
    }
    gauge->_54 = previousHp;
    gauge->_58 = maxHp;
    gauge->_64 = 0;
    gauge->_71 = index;
    _1e4[gauge->_66] &= ~(1 << index);
    parent = gauge->_08[1]->getNode(4);
    gauge->_10 = new GSparticle(GScache::getCachedFile(0x3EA, lbl_8041E830[type]));
    if (gauge->_10) {
        parent->attachChild(1, gauge->_10, NULL, 3);
        setLocalScale(gauge->_10, GSvec(30.f, 30.f, 30.f));
        if (gauge->_10->_138) {
            gauge->_10->_138->_148 |= 0x10;
        }
        if (gauge->_10->_138) {
            gauge->_10->_138->_148 &= ~8;
        }
    }
    gauge->_68 = arg6;
    gauge->_67 = TRUE;
    return index + 1;
}

// TODO Name: makes a scene of a gauge and takes its first object
BOOL Unk80155B50::fn_801564E4(Unk80155B50_014 *gauge, s32 index) {
    GSsceneData *data = _000[index];
    if (!data) {
        return FALSE;
    }
    gauge->_00[index] = new GSscene(data);
    if (!gauge->_00[index]) {
        return FALSE;
    }
    if (gauge->_00[index]->getObjectCount() == 0) {
        return FALSE;
    }
    gauge->_08[index] = gauge->_00[index]->getObject(0);
    if (!gauge->_08[index]) {
        return FALSE;
    }
    gauge->_08[index]->clearAnimation();
    fn_80203810(gauge->_08[index]);
    GShierarchyModule::fn_80200858(gauge->_08[index]);
    return TRUE;
}

// TODO Name: draws the nickname of the Pokemon in a texture and puts it on the panel, in the frame that fits its size
void Unk80155B50::fn_801565E4(Unk80155B50_014 *gauge, u32 arg1, const GScolor<u8> &color, BOOL outline) {
    if (gauge->_18) {
        fn_80203BFC(gauge->_18);
        gauge->_18 = NULL;
    }
    if (gauge->_14) {
        fn_80203BFC(gauge->_14);
        gauge->_14 = NULL;
    }
    GSnull *firstFrame = gauge->_08[0]->getNode(2);
    hideNode(firstFrame);
    GSnull *secondFrame = gauge->_08[0]->getNode(3);
    hideNode(secondFrame);
    gauge->_6c = 0xFF;
    gauge->_6d = 0xFF;
    gauge->_6e = 0xFF;
    gauge->_6f = 0xFF;
    gauge->_70 = 0xFF;
    const Unk80036D14 *pokemon = fn_80036D3C(fn_80035D9C(), arg1);
    if (!pokemon) {
        return;
    }
    gauge->_1c[0] = 0xFFFF;
    gauge->_1c[1] = 0xF001;
    gauge->_1c[2] = 0xFFFF;
    gauge->_1c[3] = 0xF101;
    memcpy(&gauge->_1c[4], pokemon->_12, sizeof(pokemon->_12));
    gauge->_1c[20] = 0;
    gauge->_1c[21] = 0;
    gauge->_1c[22] = 0;
    gauge->_1c[23] = 0;
    GStexture *texture = fn_80203A68(gauge->_1c, 7, &color, &lbl_8063F69C);
    if (!texture) {
        return;
    }
    GSmodel *plate = NULL;
    f32 width = u16tof32(texture->getWidth());
    f32 height = u16tof32(texture->getHeight());
    gauge->_14 = texture;
    GSvec2 size;
    GSmodel *model = getModelNode(gauge->_08[0]->getNode(5));
    if (model && firstFrame) {
        const GSboundingBox *box = model->getBoundingBox();
        size.x = box->mMax.x - box->mMin.x;
        size.y = box->mMax.y - box->mMin.y;
        if (size.x * height >= size.y * width) {
            size.x = size.y * width / height;
            plate = model;
            getNodeFlags(firstFrame) |= 2;
        }
    }
    if (!plate) {
        model = getModelNode(gauge->_08[0]->getNode(6));
        if (model && secondFrame) {
            const GSboundingBox *box = model->getBoundingBox();
            size.x = box->mMax.x - box->mMin.x;
            size.y = box->mMax.y - box->mMin.y;
            if (size.x * height >= size.y * width) {
                size.x = size.y * width / height;
            } else {
                size.y = size.x * height / width;
            }
            plate = model;
            getNodeFlags(secondFrame) |= 2;
        }
    }
    if (!plate) {
        return;
    }
    gauge->_6c = gauge->_08[0]->fn_801F8674(texture, plate, 0);
    f32 scale = height / (height - 2.f);
    size *= scale;
    if (gauge->_6c != 0xFF) {
        gauge->_08[0]->fn_801F8B70(gauge->_6c, &size);
        GSvec2 offset(0.f, 2.f);
        gauge->_08[0]->fn_801F8B40(gauge->_6c, &offset);
    }
    if (outline) {
        if (color != lbl_8063F6A4) {
            texture = fn_80203A68(gauge->_1c, 7, &lbl_8063F6A4, &lbl_8063F69C);
            gauge->_18 = texture;
        }
        if (texture) {
            gauge->_6d = gauge->_08[0]->fn_801F8674(texture, plate, 1);
            gauge->_6e = gauge->_08[0]->fn_801F8674(texture, plate, 1);
            gauge->_6f = gauge->_08[0]->fn_801F8674(texture, plate, 1);
            gauge->_70 = gauge->_08[0]->fn_801F8674(texture, plate, 1);
            if (gauge->_6d != 0xFF) {
                gauge->_08[0]->fn_801F8B70(gauge->_6d, &size);
                GSvec2 offset(0.f - 2.2f, 2.f);
                gauge->_08[0]->fn_801F8B40(gauge->_6d, &offset);
            }
            if (gauge->_6e != 0xFF) {
                gauge->_08[0]->fn_801F8B70(gauge->_6e, &size);
                GSvec2 offset(0.f + 2.2f, 2.f);
                gauge->_08[0]->fn_801F8B40(gauge->_6e, &offset);
            }
            if (gauge->_6f != 0xFF) {
                gauge->_08[0]->fn_801F8B70(gauge->_6f, &size);
                GSvec2 offset(0.f, 2.f - 2.2f);
                gauge->_08[0]->fn_801F8B40(gauge->_6f, &offset);
            }
            if (gauge->_70 != 0xFF) {
                gauge->_08[0]->fn_801F8B70(gauge->_70, &size);
                GSvec2 offset(0.f, 2.f + 2.2f);
                gauge->_08[0]->fn_801F8B40(gauge->_70, &offset);
            }
        }
    }
}

// TODO Name: makes and turns on the light of the gauges
BOOL Unk80155B50::fn_80156B60() {
    GSvec position(10.f, 10.f, 10.f);
    if (!_010) {
        _010 = new GSlight(GS_LIGHT_NODE_POINT, TRUE, TRUE, reinterpret_cast<const GXColor &>(lbl_8063F6A4));
        if (!_010) {
            return FALSE;
        }
        setLocalTranslation(_010, position);
    }
    _010->_104 |= 1;
    return TRUE;
}

// TODO Name: moves the gauges each frame. The constructor registers it with fn_80253F9C.
void Unk80155B50::fn_80156C28(f32 deltaTime) {
    GScolor<u8> color(128, 128, 128, 255);
    BOOL used = FALSE;
    if (lbl_8063EFD0 && !GSrender::sInstance->_unkCondition1()) {
        Unk80155B50_014 *gauge = lbl_8063EFD0->_014;
        for (u32 i = 0; i < 4; i++, gauge++) {
            if (!gauge->_67) {
                continue;
            }
            used = TRUE;
            if (gauge->_60 >= 0x40000000 && gauge->_60 < 0x40000000 + (u32)lbl_8041E818[gauge->_65] && gauge->_08[1]) {
                gauge->_54 -= gauge->_50;
                if (gauge->_54 < 0.f) {
                    gauge->_54 = 0.f;
                }
                f32 time = gauge->_5c * (gauge->_58 - gauge->_54);
                if (time < 0.f) {
                    time = 0.f;
                }
                gauge->_08[1]->startAnimation(0, 0, time, 0.f, false, false, false);
            }
            gauge->_60++;
            switch (gauge->_64) {
                case 0:
                    if (lbl_8063EFD0->fn_80157314(gauge, 0)) {
                        gauge->_64++;
                    } else {
                        color.a = getMaterialData(getMeshMaterial(gauge->_08[0], 0))->_60.a;
                        setTextAlpha(gauge, color);
                        gauge->_08[1]->fn_801F6194(color);
                    }
                    break;
                case 1:
                    gauge->_08[0]->startAnimation(gauge->_65, 1, 0.f, 1.f, false, false, false);
                    color.a = 255;
                    setTextAlpha(gauge, color);
                    gauge->_08[1]->fn_801F6194(color);
                    startParticle(gauge->_10, 0.f);
                    lbl_8063EFD0->_1e4[gauge->_66] |= 1 << gauge->_71;
                    fn_8000B210(lbl_8041E878[gauge->_66], 0, 1.f);
                    gauge->_60 = 0x40000000;
                    gauge->_64++;
                    break;
                case 2:
                    if (gauge->_60 >= 0x40000000 + (u32)lbl_8041E818[gauge->_65]) {
                        lbl_8063EFD0->_1e4[gauge->_66] &= ~(1 << gauge->_71);
                        if (!lbl_8063EFD0->_1e4[gauge->_66]) {
                            fn_8000B46C(lbl_8041E878[gauge->_66], 0);
                        }
                        gauge->_64++;
                        stopParticle(gauge->_10, 0.25f);
                    }
                    break;
                case 3:
                    if (lbl_8063EFD0->fn_801573E4(gauge, 0)) {
                        gauge->_08[0]->startAnimation(2, 0, 0.f, 1.f, false, false, false);
                        gauge->_64++;
                    }
                    break;
                case 4:
                    if (lbl_8063EFD0->fn_80157314(gauge, 0)) {
                        lbl_8063EFD0->fn_80157524(gauge);
                    } else {
                        s32 alpha = getMaterialData(getMeshMaterial(gauge->_08[0], 0))->_60.a;
                        alpha -= 16;
                        if (alpha <= 0) {
                            alpha = 0;
                        }
                        color.a = alpha;
                        setTextAlpha(gauge, color);
                        gauge->_08[1]->fn_801F6194(color);
                    }
                    break;
            }
        }
        if (!used) {
            for (u32 i = 0; i < ARRAY_LENGTH(lbl_8063EFD0->_1e4); i++) {
                if (lbl_8063EFD0->_1e4[i]) {
                    fn_8000B46C(lbl_8041E878[i], 0);
                    lbl_8063EFD0->_1e4[i] = 0;
                }
            }
        }
    }
}

// TODO Name: the constructor registers it with fn_80253F9C after fn_80156C28
void Unk80155B50::fn_80157188() {}

// TODO Name: gives the camera of the gauges to render target 4
BOOL Unk80155B50::fn_8015718C() {
    GSrenderTarget *target = GSrenderTarget::findTarget(4);
    if (!target) {
        return FALSE;
    }
    if (!_008) {
        _008 = new GScamera();
    }
    _00c = getTargetCamera(target);
    GScamera *camera = _008;
    getTargetCamera(target) = camera;
    camera->setLookAt(GSvec(0.f, 0.f, 840.f), GSmath::sYAxis, GSvec(0.f, 0.f, 0.f));
    if ((camera->_104 & CAMERA_PROJECTION_MASK) == GS_CAMERA_PERSPECTIVE) {
        camera->_168 = 50.f;
        camera->_104 |= CAMERA_FLAG_PROJECTION_DIRTY;
    }
    return TRUE;
}

// TODO Name: gives its previous camera back to render target 4
BOOL Unk80155B50::fn_801572AC() {
    getTargetCamera(GSrenderTarget::findTarget(4)) = _00c;
    if (_008) {
        delete _008;
        _008 = NULL;
    }
    return TRUE;
}

// TODO Name: whether the animation of a node of an object of the gauge is finished
BOOL Unk80155B50::fn_80157314(Unk80155B50_014 *gauge, s32 index) {
    u16 count = getNodeCount(gauge->_08[index]);
    for (u16 i = 0; i < count; i++) {
        GSnull *node = gauge->_08[index]->getNode(i);
        if (node && getPlayer(node) && node->isAnimFinished()) {
            return TRUE;
        }
    }
    return FALSE;
}

// TODO Name: whether the animation of a node of an object of the gauge has looped
BOOL Unk80155B50::fn_801573E4(Unk80155B50_014 *gauge, s32 index) {
    u16 count = getNodeCount(gauge->_08[index]);
    for (u16 i = 0; i < count; i++) {
        GSnull *node = gauge->_08[index]->getNode(i);
        if (node && getPlayer(node) && isAnimLooped(node)) {
            return TRUE;
        }
    }
    return FALSE;
}

// TODO Name: frees the gauges and the files of their scenes
void Unk80155B50::fn_801574B4() {
    fn_80157730();
    for (u32 i = 0; i < 2; i++) {
        if (_000[i]) {
            fn_801E37F0(_000[i]);
            fn_80055E30(_000[i]);
            _000[i] = NULL;
        }
    }
}

// TODO Name: frees a gauge and stops its sound if no other gauge plays it
void Unk80155B50::fn_80157524(Unk80155B50_014 *gauge) {
    if (!gauge->_67) {
        return;
    }
    if ((1 << gauge->_71) & lbl_8063EFD0->_1e4[gauge->_66]) {
        lbl_8063EFD0->_1e4[gauge->_66] &= ~(1 << gauge->_71);
        if (!lbl_8063EFD0->_1e4[gauge->_66]) {
            fn_8000B46C(lbl_8041E878[gauge->_66], 0);
        }
    }
    if (gauge->_18) {
        fn_80203BFC(gauge->_18);
        gauge->_18 = NULL;
    }
    if (gauge->_14) {
        fn_80203BFC(gauge->_14);
        gauge->_14 = NULL;
    }
    if (gauge->_10) {
        delete gauge->_10;
        gauge->_10 = NULL;
    }
    gauge->_6c = 0xFF;
    gauge->_6d = 0xFF;
    gauge->_6e = 0xFF;
    gauge->_6f = 0xFF;
    gauge->_70 = 0xFF;
    gauge->_08[0] = NULL;
    gauge->_08[1] = NULL;
    gauge->_68 = -1;
    if (gauge->_00[1]) {
        delete gauge->_00[1];
        gauge->_00[1] = NULL;
    }
    if (gauge->_00[0]) {
        delete gauge->_00[0];
        gauge->_00[0] = NULL;
    }
    gauge->_67 = FALSE;
}

// TODO Name: length of the longest animation of the nodes of an object of the gauge
f32 Unk80155B50::fn_80157680(Unk80155B50_014 *gauge, s32 index) {
    f32 longest = 0.f;
    u16 i = 0;
    u16 count = getNodeCount(gauge->_08[index]);
    for (; i < count; i++) {
        GSnull *node = gauge->_08[index]->getNode(i);
        if (node && getPlayer(node)) {
            f32 length = getAnimLength(node);
            if (longest < length) {
                longest = length;
            }
        }
    }
    return longest;
}

// TODO Name: frees all the gauges and stops their sounds
void Unk80155B50::fn_80157730() {
    u32 i;
    for (i = 0; i < 4; i++) {
        fn_80157524(&_014[i]);
    }
    for (i = 0; i < ARRAY_LENGTH(_1e4); i++) {
        if (_1e4[i]) {
            fn_8000B46C(lbl_8041E878[i], 0);
            _1e4[i] = 0;
        }
    }
}

// TODO Name: whether a gauge is shown
BOOL fn_801577C4() {
    if (!lbl_8063EFD0) {
        return FALSE;
    }
    Unk80155B50_014 *gauge = lbl_8063EFD0->_014;
    for (u32 i = 0; i < 4; i++, gauge++) {
        if (gauge->_67) {
            return TRUE;
        }
    }
    return FALSE;
}
