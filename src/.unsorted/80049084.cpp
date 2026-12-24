#include ".unsorted/80049084.hpp"

#include ".unsorted/8000ADC0.hpp"
#include ".unsorted/80024914.hpp"
#include ".unsorted/80032FE8.hpp"
#include ".unsorted/80036F88.hpp"
#include ".unsorted/80044F28.hpp"
#include ".unsorted/800478C0.hpp"
#include ".unsorted/80048728.hpp"
#include ".unsorted/80205954.hpp"
#include "gs/GSmath.hpp"
#include "gs/GSobject.hpp"
#include "gs/GSscene.hpp"
#include "gs/scene/GSlensFlare.hpp"
#include "gs/scene/GSnull.hpp"
#include "gs/scene/GSparticle.hpp"

#include <string.h>

#include "common.hpp"

// The duration of a model that stays until its sequence stops: 60 * 60 * 60 * 24 * 360.
static const f32 ENDLESS_DURATION = 1.86624e9f;

// TODO GSobject has no accessor for these members yet. Only the helpers below read them at their offset; they go away
// once the class has the accessors.
template <typename T>
static inline T &engineMember(const void *object, u32 offset) {
    return *(T *)((u8 *)object + offset);
}

static inline GSobjectData *getObjectData(GSobject *object) {
    return engineMember<GSobjectData *>(object, 0x4);
}

static inline GSnull **getNodes(GSobject *object) {
    return engineMember<GSnull **>(object, 0x8);
}

static inline u16 &getObjectFlags(GSobject *object) {
    return engineMember<u16>(object, 0xDC);
}

static inline u16 getNodeCount(const GSobject *object) {
    return engineMember<const u16>(object, 0xDE);
}

static inline const GSboundingBox *getBoundingBox(const GSobject *object) {
    return object ? &engineMember<const GSboundingBox>(object, 0x120) : NULL;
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

static inline void makeNonzero(f32 &value) {
    if (value < EPSILON && value > -EPSILON) {
        value = (value < 0.f) ? -EPSILON : EPSILON;
    }
}

// TODO Replace with accessors of GSnull once its header has them.
class NodeAccess : public GSnull {
public:
    static const char *getName(GSnull *node) {
        GSnodeData *data = static_cast<NodeAccess *>(node)->mNodeData;
        return data ? data->mName : NULL;
    }

    static GSnull *getParent(GSnull *node) {
        return static_cast<NodeAccess *>(node)->mParent;
    }

    static void setLocalTranslation(GSnull *node, const GSvec &translation) {
        static_cast<NodeAccess *>(node)->mLocalTranslation = translation;
        node->markNeedsUpdate(true);
    }

    static const GSquat &getLocalRotation(GSnull *node) {
        NodeAccess *access = static_cast<NodeAccess *>(node);
        if (access->mFlags & FLAG_UPDATE_LOCAL_ROTATION_QUAT) {
            GSmath::eulerToQuat(&access->mLocalRotationQuat, &access->mLocalRotationEuler);
            access->mFlags &= ~FLAG_UPDATE_LOCAL_ROTATION_QUAT;
        }
        return access->mLocalRotationQuat;
    }

    static void setLocalRotation(GSnull *node, const GSquat &rotation) {
        NodeAccess *access = static_cast<NodeAccess *>(node);
        access->mLocalRotationQuat = rotation;
        access->mFlags &= ~FLAG_UPDATE_LOCAL_ROTATION_QUAT;
        node->markNeedsUpdate(true);
    }

    static const GSvec &getLocalScale(GSnull *node) {
        return static_cast<NodeAccess *>(node)->mLocalScale;
    }

    static void setLocalScale(GSnull *node, const GSvec &scale) {
        GSvec &localScale = static_cast<NodeAccess *>(node)->mLocalScale;
        localScale = scale;
        makeNonzero(localScale.x);
        makeNonzero(localScale.y);
        makeNonzero(localScale.z);
        node->markNeedsUpdate(true);
    }
};

static inline GSvec getPosition(GSnull *node) {
    const GSmtx &transform = *node->getTransform();
    GSvec position;
    position.x = transform(0, 3);
    position.y = transform(1, 3);
    position.z = transform(2, 3);
    return position;
}

static inline void setObjectTranslation(GSobject *object, const GSvec &translation) {
    if (getNodes(object) != NULL && getNodes(object)[0] != NULL) {
        NodeAccess::setLocalTranslation(getNodes(object)[0], translation);
    }
}

static inline void setObjectRotation(GSobject *object, const GSquat &rotation) {
    if (getNodes(object) != NULL && getNodes(object)[0] != NULL) {
        NodeAccess::setLocalRotation(getNodes(object)[0], rotation);
    }
}

static inline void setObjectScale(GSobject *object, const GSvec &scale) {
    if (getNodes(object) != NULL && getNodes(object)[0] != NULL) {
        NodeAccess::setLocalScale(getNodes(object)[0], scale);
    }
}

static inline void startParticle(GSparticle *particle, f32 delay) {
    particle->_104 = (particle->_104 | (1 << 0)) & ~((1 << 1) | (1 << 2));
    particle->_108 = delay;
}

static inline void stopParticle(GSparticle *particle, f32 delay) {
    particle->_104 |= 1 << 2;
    particle->_110 = delay;
}

// The number that text is made of, or -1 when it has another character.
static inline s32 parseNumber(const char *text) {
    s32 number = 0;
    for (; *text != '\0'; text++) {
        if (*text >= '0' && *text <= '9') {
            number = number * 10 + *text - '0';
        } else {
            number = -1;
            break;
        }
    }
    return number;
}

namespace eftseq {

EftSeqNode::EftSeqNode() {
    _0c = 0.f;
    _08 = 0;
    _00 = 0;
    _04 = 0;
    _1c = NULL;
    _24 = 0;
}

EftSeqNode::~EftSeqNode() {
    fn_8004911C();
}

void EftSeqNode::fn_8004911C() {
    _1c = NULL;
}

// TODO Name; ties the node to its data and sequence, and turns _0d of the data into the flags of _24
void EftSeqNode::fn_80049128(Unk80048B54 *data, Unk800478E4 *sequence) {
    _14 = data;
    _1c = NULL;
    _24 = data->_0d;
    if (data->_00 & (1 << 2)) {
        if (_24 & (1 << 0)) {
            _24 |= 1 << 6;
        }
        if (_24 & (1 << 1)) {
            _24 |= 1 << 7;
        }
        if (_24 & (1 << 2)) {
            _24 |= 1 << 8;
        }
    }
    if (!(_24 & (1 << 0))) {
        _24 |= (1 << 0) | (1 << 3);
    }
    if (!(_24 & (1 << 1))) {
        _24 |= (1 << 1) | (1 << 4);
    }
    fn_800491F8(data, sequence);
    _18 = sequence;
}

void EftSeqNode::fn_800491F8(Unk80048B54 *data, Unk800478E4 *sequence) {}

f32 EftSeqNode::fn_800491FC() const {
    if (_14 == NULL) {
        return 0.f;
    }
    return _14->_04;
}

// TODO Name; starts the node
void EftSeqNode::fn_80049218() {
    if (!(_08 & (1 << 0))) {
        _08 |= 1 << 0;
        fn_8004927C();
        _10 = fn_800491FC();
    }
}

void EftSeqNode::fn_8004927C() {}

// TODO Name; stops the node
void EftSeqNode::fn_80049280() {
    if (_08 & (1 << 0)) {
        _08 = (_08 & ~(1 << 0)) | (1 << 1);
        fn_800492AC();
    }
}

void EftSeqNode::fn_800492AC() {}

// TODO Name; per-frame update
void EftSeqNode::fn_800492B0(f32 deltaTime) {
    if (_08 & (1 << 0)) {
        if (_10 == 0.f) {
            _08 &= ~(1 << 0);
        } else {
            _10 -= deltaTime;
            fn_80049334(deltaTime);
            if (_10 <= 0.f) {
                fn_80049280();
            }
        }
    }
}

void EftSeqNode::fn_80049334(f32 deltaTime) {}

} // namespace eftseq

// The name is compared with "attach_esn" whatever the prefix is, over the length of the prefix.
GSnull *fn_80049338(GSobject *object, const char *prefix, s32 number) {
    u16 count = getNodeCount(object);
    u32 length = strlen(prefix);
    if (object == NULL) {
        return NULL;
    }
    for (u16 i = 0; i < count; i++) {
        GSnull *node = object->getNode(i);
        if (node != NULL) {
            const char *name = NodeAccess::getName(node);
            if (strncmp(name, "attach_esn", length) == 0) {
                if (number < 0) {
                    return node;
                }
                s32 nodeNumber = parseNumber(name + length);
                if (nodeNumber >= 0 && nodeNumber == number) {
                    return node;
                }
            }
        }
    }
    return NULL;
}

namespace eftseq {

EftSeqNodeModel::EftSeqNodeModel() {
    _38 = false;
}

EftSeqNodeModel::~EftSeqNodeModel() {
    fn_8004911C();
}

void EftSeqNodeModel::fn_8004911C() {
    if (_2c != NULL) {
        delete _2c;
        _2c = NULL;
        _30 = NULL;
    }
    EftSeqNode::fn_8004911C();
}

void EftSeqNodeModel::fn_800491F8(Unk80048B54 *data, Unk800478E4 *sequence) {
    _2c = new GSscene(((Unk80048D9C *)(data + 1))->_10);
    _30 = NULL;
    _34 = NULL;
    if (_2c != NULL) {
        _30 = _2c->getObject(0);
        if (strcmp(data->_2c, "camera") == 0) {
            _38 = true;
        }
        GSobject *object = _30;
        u16 count = getNodeCount(object);
        for (u16 i = 0; i < count; i++) {
            GSnull *node = object->getNode(i);
            if (node != NULL && strcmp(NodeAccess::getName(node), "attach_poke") == 0) {
                _34 = node;
                break;
            }
        }
    }
}

// Finds the node "attach_esn" whose number is that of the file.
void EftSeqNodeModel::fn_8004819C() {
    if (_14->_00 & (1 << 1)) {
        if (_14->_1c == NULL || _14->_1c->_0a == EFT_SEQ_NODE_MODEL) {
            EftSeqNodeModel *model = static_cast<EftSeqNodeModel *>(_18->fn_80047A48(_14->_08));
            if (model != NULL) {
                u16 count = getNodeCount(model->_30);
                for (u16 i = 0; i < count; i++) {
                    GSnull *node = _30->getNode(i);
                    if (node != NULL) {
                        const char *name = NodeAccess::getName(node);
                        u32 length = strlen("attach_esn");
                        if (strncmp(name, "attach_esn", length) == 0) {
                            s32 number = parseNumber(name + length);
                            if (number >= 0 && number == _14->_0c) {
                                _1c = node;
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
}

f32 EftSeqNodeModel::fn_800491FC() const {
    if (_14 == NULL) {
        return 0.f;
    }
    f32 duration = _14->_04;
    if (duration == 0.f && _2c != NULL) {
        GSobject *object = _2c->getObject(0);
        if (object != NULL) {
            GSanimationData *animation = getAnimation(object, 0);
            if (animation != NULL) {
                duration = animation->mLength;
            }
        }
    }
    if (((Unk80048D9C *)(_14 + 1))->_00 & (1 << 1)) {
        duration = ENDLESS_DURATION;
    }
    return duration;
}

// TODO Name; moves the model to the node it is attached to, and the pokemon to the node of the model.
void EftSeqNodeModel::fn_80049918(bool arg0) {
    Unk80036F88 *pokemon = _18->_34;
    Unk80048B54 *data = _14;
    if (_30 == NULL) {
        return;
    }
    if (!(data->_00 & (1 << 0))) {
        GSnull *node;
        if (pokemon == NULL || (data->_00 & (1 << 1))) {
            node = _1c;
        } else {
            node = fn_800398EC(pokemon, data->_0c);
        }
        if (node != NULL) {
            switch (_14->_0d) {
                case 0: break;
                case 1: setObjectTranslation(_30, getPosition(node)); break;
                case 2: setObjectRotation(_30, NodeAccess::getLocalRotation(node)); break;
                case 3: setObjectScale(_30, NodeAccess::getLocalScale(node)); break;
                case 4:
                    setObjectTranslation(_30, getPosition(node));
                    setObjectRotation(_30, NodeAccess::getLocalRotation(node));
                    break;
                case 5:
                    setObjectRotation(_30, NodeAccess::getLocalRotation(node));
                    setObjectScale(_30, NodeAccess::getLocalScale(node));
                    break;
                case 6:
                    setObjectTranslation(_30, getPosition(node));
                    setObjectScale(_30, NodeAccess::getLocalScale(node));
                    break;
                case 7:
                    setObjectTranslation(_30, getPosition(node));
                    setObjectRotation(_30, NodeAccess::getLocalRotation(node));
                    setObjectScale(_30, NodeAccess::getLocalScale(node));
                    break;
            }
        }
    }
    Unk80048D9C *model = (Unk80048D9C *)(data + 1);
    if (pokemon != NULL && (model->_00 & (1 << 4))) {
        const GSboundingBox *box = getBoundingBox(pokemon->_C04);
        if (box != NULL) {
            setObjectTranslation(_30, GSmath::calcBoundingBoxCenter(box));
        }
    }
    if ((model->_00 & (1 << 0)) && _34 != NULL) {
        GSvec position = getPosition(_34);
        if (pokemon != NULL) {
            fn_8003881C(pokemon, &position);
        }
    }
}

void EftSeqNodeModel::fn_8004927C() {
    Unk80036F88 *pokemon;
    Unk80035380 *viewport;
    Unk80033090 *manager;
    manager = fn_80033088();
    Unk80048D9C *model = (Unk80048D9C *)(_14 + 1);
    pokemon = _18->_34;
    if (_2c != NULL) {
        GSobject *object = _2c->getObject(0);
        if (object != NULL) {
            fn_80049918(true);
            f32 scale;
            if (pokemon == NULL || (_14->_00 & (1 << 3))) {
                scale = 1.f;
            } else {
                scale = fn_800397BC(pokemon);
            }
            setObjectScale(object, GSvec(scale, scale, scale));
            object->fn_801F6070(model->_05);
            object->startAnimation(model->_04, model->_05, 0.f, 1.f, false, false, false);
            if (_38 && manager != NULL) {
                viewport = fn_80033B7C(manager, _18->_20);
                if (viewport != NULL) {
                    fn_80035A48(viewport, object);
                    fn_80035A50(viewport, 0);
                }
            }
            if (((Unk80048D9C *)(_14 + 1))->_00 & (1 << 1)) {
                _08 |= 1 << 1;
            }
        }
    }
}

void EftSeqNodeModel::fn_800492AC() {
    Unk80033090 *manager = fn_80033088();
    if (_30 != NULL) {
        _30->fn_801F5814();
        getObjectFlags(_30) &= ~(1 << 0);
    }
    if (_38 && manager != NULL) {
        Unk80035380 *viewport = fn_80033B7C(manager, _18->_20);
        if (viewport != NULL) {
            fn_80035AB8(viewport);
        }
    }
}

void EftSeqNodeModel::fn_80049334(f32 deltaTime) {
    if (!(_14->_00 & (1 << 2))) {
        fn_80049918(false);
    }
}

EftSeqNodeParticle::EftSeqNodeParticle() {}

EftSeqNodeParticle::~EftSeqNodeParticle() {
    fn_8004911C();
}

void EftSeqNodeParticle::fn_8004911C() {
    if (_2c != NULL) {
        delete _2c;
        _2c = NULL;
    }
    EftSeqNode::fn_8004911C();
}

void EftSeqNodeParticle::fn_800491F8(Unk80048B54 *data, Unk800478E4 *sequence) {
    _2c = new GSparticle(((Unk80048E04 *)(data + 1))->_0c);
}

f32 EftSeqNodeParticle::fn_800491FC() const {
    if (_14 == NULL) {
        return 0.f;
    }
    f32 duration = _14->_04;
    if (duration == 0.f) {
        return fn_80207840(_2c->_138);
    }
    return duration;
}

void EftSeqNodeParticle::fn_8004927C() {
    Unk80036F88 *pokemon = _18->_34;
    if (_2c == NULL || pokemon == NULL) {
        return;
    }
    GSnull *parent = NodeAccess::getParent(_2c);
    if (parent != NULL) {
        parent->unattachChild(_2c);
    }
    if (!(_14->_00 & (1 << 0))) {
        GSnull *node;
        if (_14->_00 & (1 << 1)) {
            node = _1c;
        } else {
            node = fn_800398EC(pokemon, _14->_0c);
        }
        if (node != NULL) {
            node->attachChild((u16)_24, _2c, NULL, 3);
        }
    }
    f32 scale = (_14->_00 & (1 << 3)) ? 1.f : fn_800397BC(pokemon);
    NodeAccess::setLocalScale(_2c, GSvec(scale, scale, scale));
    startParticle(_2c, 0.f);
}

void EftSeqNodeParticle::fn_800492AC() {
    if (_2c != NULL) {
        stopParticle(_2c, 0.f);
        GSnull *parent = NodeAccess::getParent(_2c);
        if (parent != NULL) {
            parent->unattachChild(_2c);
        }
    }
}

void EftSeqNodeParticle::fn_80049334(f32 deltaTime) {}

EftSeqNodeEvent::EftSeqNodeEvent() {}

EftSeqNodeEvent::~EftSeqNodeEvent() {
    fn_8004911C();
}

void EftSeqNodeEvent::fn_8004911C() {
    EftSeqNode::fn_8004911C();
}

f32 EftSeqNodeEvent::fn_800491FC() const {
    return 0.f;
}

void EftSeqNodeEvent::fn_800491F8(Unk80048B54 *data, Unk800478E4 *sequence) {}

void EftSeqNodeEvent::fn_8004927C() {
    Unk80024914 *script = lbl_8063E9B0;
    Unk8004A820 *event = (Unk8004A820 *)(_14 + 1);
    Unk80036F88 *pokemon = _18->_34;
    switch (event->_04) {
        case 0:
            if (pokemon != NULL) {
                fn_8003D4CC(pokemon);
            }
            break;
        case 1:
            if (pokemon != NULL) {
                fn_8003D824(pokemon);
            }
            break;
        case 2:
            if (pokemon != NULL) {
                fn_80037D2C(pokemon, FALSE);
            }
            break;
        case 3:
            if (pokemon != NULL) {
                fn_80037D2C(pokemon, TRUE);
            }
            break;
        case 5:
            if (pokemon != NULL) {
                pokemon->_00 |= 0x1000;
            }
            break;
        case 6:
            if (pokemon != NULL) {
                pokemon->_00 &= ~0x1000;
            }
            break;
        case 7:
            if (pokemon != NULL) {
                fn_8003D4B4(pokemon);
            }
            break;
        case 9:
            if (pokemon != NULL) {
                fn_8003D80C(pokemon);
            }
            break;
        case 11: _18->fn_800482AC(); break;
        case 10:
            if (script != NULL) {
                fn_800252EC(script, 0, "effectseqcallback", 0, event->_04, event->_08, event->_0c);
                fn_800252EC(script, 2, "effectseqcallback", 0, event->_04, event->_08, event->_0c);
            }
            break;
    }
    _08 |= 1 << 1;
}

void EftSeqNodeEvent::fn_800492AC() {}

void EftSeqNodeEvent::fn_80049334(f32 deltaTime) {}

EftSeqNodeLensFlare::EftSeqNodeLensFlare() {}

EftSeqNodeLensFlare::~EftSeqNodeLensFlare() {
    fn_8004911C();
}

void EftSeqNodeLensFlare::fn_8004911C() {
    Unk80048FC0 *lensFlare = (Unk80048FC0 *)(_14 + 1);
    if (lensFlare->_10 != 0) {
        GSlensFlare::fn_801E4BCC(lensFlare->_10, false);
    }
}

void EftSeqNodeLensFlare::fn_800491F8(Unk80048B54 *data, Unk800478E4 *sequence) {}

void EftSeqNodeLensFlare::fn_8004927C() {
    Unk80048B54 *data = _14;
    GSnull *node = NULL;
    Unk80048FC0 *lensFlare = (Unk80048FC0 *)(data + 1);
    if (lensFlare->_10 != 0) {
        if (data->_00 & (1 << 0)) {
            Unk80036F88 *object = fn_80045B00(fn_80045590(), 0x100, 0);
            if (object != NULL) {
                node = fn_80049338(object->_C04, "attach_glf", lensFlare->_04);
            }
        } else {
            node = fn_800398EC(_18->_34, data->_0c);
        }
        if (node != NULL) {
            GSvec position;
            position = getPosition(node);
            GSlensFlare::fn_801E4B8C(lensFlare->_10, &position);
            GSlensFlare::fn_801E4BCC(lensFlare->_10, true);
        }
    }
}

f32 EftSeqNodeLensFlare::fn_800491FC() const {
    if (_14->_04 == 0.f) {
        if (_18->_24 != NULL) {
            return _18->_24->fn_80049058();
        }
        return 0.f;
    }
    return _14->_04;
}

void EftSeqNodeLensFlare::fn_800492AC() {
    Unk80048FC0 *lensFlare = (Unk80048FC0 *)(_14 + 1);
    if (lensFlare->_10 != 0) {
        GSlensFlare::fn_801E4BCC(lensFlare->_10, false);
    }
}

void EftSeqNodeLensFlare::fn_80049334(f32 deltaTime) {}

EftSeqNodeSound::EftSeqNodeSound() {}

EftSeqNodeSound::~EftSeqNodeSound() {
    fn_8004911C();
}

void EftSeqNodeSound::fn_8004911C() {
    EftSeqNode::fn_8004911C();
}

f32 EftSeqNodeSound::fn_800491FC() const {
    return 0.f;
}

void EftSeqNodeSound::fn_800491F8(Unk80048B54 *data, Unk800478E4 *sequence) {}

void EftSeqNodeSound::fn_8004927C() {
    Unk8004AC50 *sound = (Unk8004AC50 *)(_14 + 1);
    f32 volume = sound->_0c;
    if (volume == 0.f) {
        volume = 1.f;
    }
    if (sound->_04 != 0) {
        fn_8000B170(sound->_04, 0, volume);
    }
    _08 |= 1 << 1;
}

void EftSeqNodeSound::fn_800492AC() {}

void EftSeqNodeSound::fn_80049334(f32 deltaTime) {}

} // namespace eftseq
