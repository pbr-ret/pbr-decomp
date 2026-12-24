#include ".unsorted/8004ACF4.hpp"

#include ".unsorted/80032FE8.hpp"
#include ".unsorted/80036F88.hpp"
#include ".unsorted/80044F28.hpp"
#include ".unsorted/800478C0.hpp"
#include ".unsorted/8004D724.hpp"
#include ".unsorted/8021D424.hpp"
#include ".unsorted/8021EA48.hpp"
#include ".unsorted/8021FB44.hpp"
#include "gs/GSobject.hpp"
#include "gs/render/GSrenderTarget.hpp"

#include "common.hpp"

extern f32 lbl_8063D988;

// GSobject::fn_801F88EC returns an index of a byte, so no projection has this one.
#define NO_PROJECTION 0xFFFF

static inline f32 randomFloat() {
    u32 *seed = GSmath::getRandSeed();
    *seed = *seed * 0x343FD + 0x269EC3;
    return (f32)(*seed >> 16) / 65536.f;
}

// The number of frames in a second, times the game speed.
static inline f32 getFrameRate() {
    return 60.f * lbl_8063D988;
}

static inline void setProjectorScale(GSobject *object, u8 index, GSvec2 scale) {
    object->fn_801F8B70(index, &scale);
}

static inline void registerEffect(GSeffect *effect) {
    effect->_8 = effect->_unkVirtual_1();
    if (effect->_8) {
        GSrenderTarget::_unkFunc_1(effect->_4);
    }
}

static inline void unregisterEffect(GSeffect *effect) {
    if (effect->_8) {
        GSrenderTarget::_unkFunc_2(effect->_4);
        effect->_unkVirtual_2();
        effect->_8 = false;
    }
}

void fn_8004ACF4(const GScolor<u8> &color, GScolor<f32> &out) {
    out.r = color.r;
    out.g = color.g;
    out.b = color.b;
    out.a = color.a;
}

void fn_8004AD60(const GScolor<f32> &color, GScolor<u8> &out) {
    out.r = color.r;
    out.g = color.g;
    out.b = color.b;
    out.a = color.a;
}

namespace eftseq {

EftSeqNodeProgram::EftSeqNodeProgram() {
    _2c = NULL;
}

EftSeqNodeProgram::~EftSeqNodeProgram() {
    fn_8004911C();
}

void EftSeqNodeProgram::fn_8004911C() {
    if (_2c != NULL) {
        delete _2c;
        _2c = NULL;
    }
    EftSeqNode::fn_8004911C();
}

// TODO Does not match yet: _2c is loaded after r31 is saved, in the original before (same instructions).
f32 EftSeqNodeProgram::fn_800491FC() {
    ProgramEffect *effect = _2c;
    f32 duration = 0.f;
    if (effect != NULL) {
        duration = effect->fn_8004B220();
        if (duration == 0.f && _14 != NULL) {
            duration = _14->_04;
        }
    }
    return duration;
}

void EftSeqNodeProgram::fn_800491F8(Unk80048B54 *data, Unk800478E4 *sequence) {
    switch (((Unk80048E90 *)(data + 1))->_00) {
        case PROGRAM_EFFECT_FILTER:        _2c = new ProgramEffectFilter(this); break;
        case PROGRAM_EFFECT_BONE_FILL:     _2c = new ProgramEffectBoneFill(this); break;
        case PROGRAM_EFFECT_FALLING_LEAFS: _2c = new ProgramEffectFallingLeafs(this); break;
        case PROGRAM_EFFECT_ENV_MAP:       _2c = new ProgramEffectEnvMap(this); break;
        case PROGRAM_EFFECT_MOTION_BLUR:   _2c = new ProgramEffectMotionBlur(this); break;
        case PROGRAM_EFFECT_BILLBOARD:     _2c = new ProgramEffectBillboard(this); break;
        case PROGRAM_EFFECT_MODEL_BREAK:   _2c = new ProgramEffectModelBreak(this); break;
        case PROGRAM_EFFECT_NEEDLES:       _2c = new ProgramEffectNeedles(this); break;
        case PROGRAM_EFFECT_EXPAND:        _2c = new ProgramEffectExpand(this); break;
        case PROGRAM_EFFECT_DECAL:         _2c = new ProgramEffectDecal(this); break;
        case PROGRAM_EFFECT_PROJECTION:    _2c = new ProgramEffectProjection(this); break;
    }
}

void EftSeqNodeProgram::fn_8004927C() {
    if (_2c != NULL) {
        _2c->fn_8004B104();
    }
}

void ProgramEffect::fn_8004B104() {}

void EftSeqNodeProgram::fn_800492AC() {
    if (_2c != NULL) {
        _2c->fn_8004B128();
    }
}

void ProgramEffect::fn_8004B128() {}

void EftSeqNodeProgram::fn_80049334(f32 deltaTime) {
    if (_2c != NULL) {
        _2c->fn_8004B14C(deltaTime);
    }
}

void ProgramEffect::fn_8004B14C(f32 deltaTime) {}

ProgramEffect::ProgramEffect(EftSeqNode *node) {
    _04 = node;
    _08 = node->_14;
    _0c = (Unk80048E90 *)(_08 + 1);
}

ProgramEffect::~ProgramEffect() {}

Unk80036F88 *ProgramEffect::fn_8004B1B4() {
    if (_04 == NULL) {
        return NULL;
    }
    if (_04->_18 != NULL) {
        return _04->_18->_34;
    }
    return NULL;
}

GSobject *ProgramEffect::fn_8004B1E4() {
    if (_04 == NULL) {
        return NULL;
    }
    if (_04->_18 != NULL && _04->_18->_34 != NULL) {
        return _04->_18->_34->_C04;
    }
    return NULL;
}

f32 ProgramEffect::fn_8004B220() {
    if (_08 != NULL) {
        return _08->_04;
    }
    return 0.f;
}

ProgramEffectFilter::ProgramEffectFilter(EftSeqNode *node) : ProgramEffect(node) {
    _14 = _0c->getData<Unk8004B2F0>();
}

ProgramEffectFilter::~ProgramEffectFilter() {}

void ProgramEffectFilter::fn_8004B104() {
    _88 = 0;
    fn_8004B2F0();
}

// TODO Name; starts the next key. Without a duration, the color goes into the key instead of the other way round.
void ProgramEffectFilter::fn_8004B2F0() {
    _18 = &_14->_08[_88];
    if (_18->_08 == 0.f) {
        fn_8004AD60(_58, _18->_00);
        fn_8004B128();
    }
    _1c.fn_80050388();
    fn_8004ACF4(_18->_00, _68);
    fn_8004ACF4(_18->_04, _78);
    _1c.fn_8005033C(_68, _78, &_58, 0, _18->_08);
    _00 = true;
    _88++;
}

void ProgramEffectFilter::fn_8004B128() {
    _00 = false;
    _1c.fn_80050388();
    if (_14->_08[_14->_05 - 1]._08 != 0.f) {
        GScolor<u8> color(0x80, 0x80, 0x80, 0x80);
        fn_8004B4CC(color);
    }
}

void ProgramEffectFilter::fn_8004B14C(f32 deltaTime) {
    if (_00) {
        if (!_1c.fn_80050394(deltaTime)) {
            if (_88 >= _14->_05) {
                fn_8004B128();
            } else {
                fn_8004B2F0();
            }
        }
        GScolor<u8> color;
        fn_8004AD60(_58, color);
        fn_8004B4CC(color);
    }
}

// TODO Name; colors the screen, the field or the pokemon
void ProgramEffectFilter::fn_8004B4CC(GScolor<u8> &color) {
    Unk8004E9F0 *screen;
    Unk8063EAB8 *field;
    Unk80036F88 *object = NULL;
    screen = &fn_8004D80C()->_34c0;
    field = fn_80045590();
    if (_04->_18 != NULL) {
        object = _04->_18->_34;
    }
    if (_14->_00 & (1 << 1)) {
        color.r = 0x80;
        color.g = 0x80;
        color.b = 0x80;
    }
    if (!(_14->_00 & (1 << 0))) {
        color.a = 0xFF;
    }
    switch (_14->_04) {
        // The method takes a GXColor, and GScolor<u8> has the same four bytes but no conversion to it.
        case 0: screen->fn_8004EBA0((GXColor *)&color); break;
        case 1:
            object = fn_80045B00(field, 0x100, 0);
            // fallthrough
        case 2:
            if (_14->_00 & (1 << 2)) {
                fn_8003C2C4(object, color);
            } else {
                fn_8003C4BC(object, color);
            }
            break;
    }
}

f32 ProgramEffectFilter::fn_8004B220() {
    f32 duration = 0.f;
    for (s32 i = 0; i < _14->_05; i++) {
        duration += _14->_08[i]._08;
    }
    return duration;
}

ProgramEffectBoneFill::ProgramEffectBoneFill(EftSeqNode *node) : ProgramEffect(node) {}

ProgramEffectBoneFill::~ProgramEffectBoneFill() {}

void ProgramEffectBoneFill::fn_8004B104() {}

void ProgramEffectBoneFill::fn_8004B128() {}

void ProgramEffectBoneFill::fn_8004B14C(f32 deltaTime) {}

ProgramEffectFallingLeafs::ProgramEffectFallingLeafs(EftSeqNode *node) : ProgramEffect(node) {}

ProgramEffectFallingLeafs::~ProgramEffectFallingLeafs() {}

void ProgramEffectFallingLeafs::fn_8004B104() {}

void ProgramEffectFallingLeafs::fn_8004B128() {}

void ProgramEffectFallingLeafs::fn_8004B14C(f32 deltaTime) {}

ProgramEffectEnvMap::ProgramEffectEnvMap(EftSeqNode *node) : ProgramEffect(node) {
    _44 = 0;
    _14 = _0c->getData<Unk8004B900>();
}

ProgramEffectEnvMap::~ProgramEffectEnvMap() {}

void ProgramEffectEnvMap::fn_8004B104() {
    if (fn_8004B1E4() != NULL) {
        _44 = 0;
        fn_8004B900();
    }
}

// TODO Name; starts the next key
void ProgramEffectEnvMap::fn_8004B900() {
    _18 = &_14->_08[_44];
    if (_18->_08 == 0.f) {
        _40 = _18->_00;
        fn_8004B128();
    }
    _1c.fn_8005033C(_18->_00, _18->_04, &_40, 0, _18->_08);
    _00 = true;
    _44++;
}

void ProgramEffectEnvMap::fn_8004B128() {
    _00 = false;
    _1c.fn_80050388();
    GSobject *object = fn_8004B1E4();
    if (object != NULL) {
        object->fn_801F611C(0);
    }
}

// TODO Does not match yet: the alpha given to GSobject::fn_801F611C is loaded into r4 and masked there, here it goes
// through r0 (same size), as in fn_8003B8D4. It matches when that function takes a u8 instead of a u32.
void ProgramEffectEnvMap::fn_8004B14C(f32 deltaTime) {
    fn_80033088();
    if (_00) {
        if (!_1c.fn_80050394(deltaTime)) {
            if (_44 >= _14->_06) {
                fn_8004B128();
            } else {
                fn_8004B900();
            }
        }
        GSobject *object = fn_8004B1E4();
        if (object != NULL) {
            f32 value = 255.f * _40;
            if (value > 255.f) {
                value = 255.f;
            }
            if (value < 0.f) {
                value = 0.f;
            }
            object->fn_801F611C((u8)value);
            object->fn_801F6158(false);
        }
    }
}

f32 ProgramEffectEnvMap::fn_8004B220() {
    f32 duration = 0.f;
    for (s32 i = 0; i < _14->_06; i++) {
        duration += _14->_08[i]._08;
    }
    return duration;
}

ProgramEffectMotionBlur::ProgramEffectMotionBlur(EftSeqNode *node) : ProgramEffect(node) {
    _14 = _0c->getData<Unk8004BC8C>();
}

ProgramEffectMotionBlur::~ProgramEffectMotionBlur() {}

void ProgramEffectMotionBlur::fn_8004B104() {
    _44 = 0;
    fn_8004BC8C();
}

// TODO Name; starts the next key
void ProgramEffectMotionBlur::fn_8004BC8C() {
    _18 = &_14->_08[_44];
    if (_18->_08 == 0.f) {
        _40 = _18->_00;
        fn_8004B128();
    }
    _1c.fn_8005033C(_18->_00, _18->_04, &_40, 0, _18->_08);
    _00 = true;
    _44++;
}

void ProgramEffectMotionBlur::fn_8004B128() {
    Unk80033090 *manager = fn_80033088();
    _00 = false;
    _1c.fn_80050388();
    if (_14->_00 & (1 << 0)) {
        fn_80034E68(manager, false);
    }
}

void ProgramEffectMotionBlur::fn_8004B14C(f32 deltaTime) {
    Unk80033090 *manager = fn_80033088();
    if (_00) {
        if (!_1c.fn_80050394(deltaTime)) {
            if (_44 >= _14->_04) {
                fn_8004B128();
            } else {
                fn_8004BC8C();
            }
        }
        if ((_14->_00 & (1 << 0)) && _40 >= 0.f) {
            fn_80034E68(manager, true);
            fn_80034EA0(manager, _40);
        }
    }
}

f32 ProgramEffectMotionBlur::fn_8004B220() {
    f32 duration = 0.f;
    for (s32 i = 0; i < _14->_04; i++) {
        duration += _14->_08[i]._08;
    }
    return duration;
}

ProgramEffectBillboard::ProgramEffectBillboard(EftSeqNode *node) : ProgramEffect(node) {}

ProgramEffectBillboard::~ProgramEffectBillboard() {}

void ProgramEffectBillboard::fn_8004B104() {}

void ProgramEffectBillboard::fn_8004B128() {}

void ProgramEffectBillboard::fn_8004B14C(f32 deltaTime) {}

ProgramEffectModelBreak::ProgramEffectModelBreak(EftSeqNode *node) : ProgramEffect(node) {
    _14 = _0c->getData<Unk8004C0E0>();
    _18 = NULL;
}

ProgramEffectModelBreak::~ProgramEffectModelBreak() {
    if (_18 != NULL) {
        delete _18;
        _18 = NULL;
    }
}

void ProgramEffectModelBreak::fn_8004B104() {
    Unk80036F88 *pokemon = fn_8004B1B4();
    if (pokemon == NULL) {
        return;
    }
    if (_18 != NULL) {
        delete _18;
    }
    _18 = new ModelBreak(pokemon->_C04);
    if (_18 != NULL) {
        _18->_1e = _14->_00 & 1;
        _18->_20 = (_14->_00 >> 1) & 1;
        _18->set_28(_14->_0c);
        _18->_6c = 1.f;
        _18->_48 = _14->_04;
        _18->_1f = (_14->_00 >> 2) & 1;
        _18->set_5c(_14->_10);
        _18->_44 = _14->_08;
        _18->set_38(_14->_1c);
        _18->set_2c(_14->_28);
        _18->_58 = _14->_34;
        Mtx matrix;
        MTXRotRad(matrix, 'Y', PI + fn_80038A94(pokemon).y);
        GSvec direction = _14->_38;
        MTXMultVec(matrix, &direction, &direction);
        _18->set_4c(direction);
        registerEffect(_18);
    }
}

void ProgramEffectModelBreak::fn_8004B128() {
    if (_18 != NULL) {
        unregisterEffect(_18);
        delete _18;
        _18 = NULL;
    }
}

void ProgramEffectModelBreak::fn_8004B14C(f32 deltaTime) {}

f32 ProgramEffectModelBreak::fn_8004B220() {
    return 2.f;
}

ProgramEffectNeedles::ProgramEffectNeedles(EftSeqNode *node) : ProgramEffect(node) {
    _14 = _0c->getData<Unk8004C4D4>();
    _18 = NULL;
}

// The test is the wrong way round: the effect is never deleted here.
ProgramEffectNeedles::~ProgramEffectNeedles() {
    if (_18 == NULL) {
        delete _18;
        _18 = NULL;
    }
}

void ProgramEffectNeedles::fn_8004B104() {
    Unk80036F88 *pokemon = fn_8004B1B4();
    if (pokemon == NULL) {
        return;
    }
    if (_18 != NULL) {
        delete _18;
    }
    _18 = new Needles(pokemon->_C04, _14->_1c);
    if (_18 != NULL) {
        _18->_1c = GSvec2(_14->_08.x, _14->_08.y);
        if (_14->_04 == 1) {
            _18->_24 = 1;
        } else {
            _18->_24 = 0;
        }
        _18->set_18(_14->_10);
        registerEffect(_18);
    }
}

void ProgramEffectNeedles::fn_8004B128() {
    if (_18 != NULL) {
        unregisterEffect(_18);
        delete _18;
        _18 = NULL;
    }
}

void ProgramEffectNeedles::fn_8004B14C(f32 deltaTime) {}

ProgramEffectExpand::ProgramEffectExpand(EftSeqNode *node) : ProgramEffect(node) {
    _b4 = NULL;
    _14 = _0c->getData<Unk8004C7E4>();
}

ProgramEffectExpand::~ProgramEffectExpand() {}

void ProgramEffectExpand::fn_8004B104() {
    Unk80036F88 *pokemon = fn_8004B1B4();
    if (pokemon != NULL) {
        _b4 = pokemon->_C04;
    }
    _b0 = 0;
    fn_8004C7E4();
}

// TODO Name; starts the next key. Without a duration, the color goes into the key instead of the other way round.
void ProgramEffectExpand::fn_8004C7E4() {
    Unk8004C7E4::Key *next;
    if (_b0 < _14->_04 - 1) {
        next = &_14->_08[_b0 + 1];
    } else {
        next = &_14->_08[_14->_04 - 1];
    }
    _18 = &_14->_08[_b0];
    if (_18->_10 == 0.f) {
        fn_8004AD60(_80, _18->_08);
        _7c = _18->_00;
        fn_8004B128();
    }
    _1c.fn_80050388();
    _40.fn_80050388();
    fn_8004ACF4(_18->_08, _90);
    fn_8004ACF4(next->_08, _a0);
    _40.fn_8005033C(_90, _a0, &_80, 0, _18->_10);
    _1c.fn_8005033C(_18->_00, _18->_04, &_7c, 0, _18->_10);
    _00 = true;
    _b0++;
}

void ProgramEffectExpand::fn_8004B128() {
    _00 = false;
    _40.fn_80050388();
    _1c.fn_80050388();
    if (_b4 != NULL) {
        _b4->fn_801F63C4(true);
    }
}

void ProgramEffectExpand::fn_8004B14C(f32 deltaTime) {
    if (_00) {
        _40.fn_80050394(deltaTime);
        if (!_1c.fn_80050394(deltaTime)) {
            if (_b0 >= _14->_04) {
                fn_8004B128();
            } else {
                fn_8004C7E4();
            }
        }
        GScolor<u8> color;
        fn_8004AD60(_80, color);
        if (_b4 != NULL) {
            _b4->fn_801F64DC(color);
            _b4->fn_801F6588(_7c);
            _b4->fn_801F63C4(true);
        }
    }
}

f32 ProgramEffectExpand::fn_8004B220() {
    f32 duration = 0.f;
    for (s32 i = 0; i < _14->_04; i++) {
        duration += _14->_08[i]._10;
    }
    return duration;
}

ProgramEffectDecal::ProgramEffectDecal(EftSeqNode *node) : ProgramEffect(node) {
    _14 = _0c->getData<Unk8004CC2C>();
    _18 = NULL;
    _1c = NO_PROJECTION;
}

ProgramEffectDecal::~ProgramEffectDecal() {
    if (_18 != NULL) {
        delete _18;
    }
    _1c = NO_PROJECTION;
}

void ProgramEffectDecal::fn_8004B104() {
    if (_14->_2c == NULL) {
        return;
    }
    if (_04->_18 == NULL) {
        return;
    }
    Unk80035380 *viewport = fn_80033B7C(fn_80033088(), 0);
    if (viewport == NULL) {
        return;
    }
    GScamera *camera = fn_80035970(viewport);
    f32 angle = 0.f;
    _44 = 0.f;
    if (_14->_00 & (1 << 2)) {
        angle = 2.f * PI * randomFloat();
    }
    GSvec position = camera->_1c4;
    if (_14->_00 & (1 << 3)) {
        GSobject *object = fn_8004B1B4()->_C04;
        GSvec direction;
        VECSubtract(&position, &camera->_1ac, &direction);
        VECNormalize(&direction, &direction);
        _1c = object->fn_801F88EC(_14->_2c, &position, &direction, 0);
        if (!(_14->_18.x < 1e-7f && _14->_18.x > -1e-7f) && !(_14->_18.y < 1e-7f && _14->_18.y > -1e-7f)) {
            GSvec2 scale(_14->_18.x, _14->_18.y);
            object->fn_801F8B70(_1c, &scale);
        }
        _34 = 0xFF;
        _20.x = 0.f;
        _20.y = 0.f;
        _38 = 0.9f * fn_8004B220();
        _40 = fn_8004B220();
        _3c = fn_8004B220() - _38;
    } else {
        if (_18 != NULL) {
            delete _18;
        }
        if (position.y < EPSILON) {
            position.y = 0.001f;
        }
        _18 = new Decal(_14->_2c);
        _18->_14 = position;
        _18->fn_80220504(GSmath::sYAxis);
        _18->_44 = angle;
        _18->_48 = GSvec2(_14->_18.x, _14->_18.y);
        _18->_74 = fn_8004B220();
        registerEffect(_18);
    }
}

void ProgramEffectDecal::fn_8004B128() {
    if (_14->_2c == NULL) {
        return;
    }
    if (_14->_00 & (1 << 3)) {
        if (_1c != NO_PROJECTION) {
            GSobject *object = fn_8004B1B4()->_C04;
            object->fn_801F8BC4(_1c);
        }
    } else {
        unregisterEffect(_18);
        if (_18 != NULL) {
            delete _18;
            _18 = NULL;
        }
    }
}

void ProgramEffectDecal::fn_8004B14C(f32 deltaTime) {
    f32 speed = 0.1f; // of the scroll
    _44 += deltaTime;
    GSobject *object = fn_8004B1B4()->_C04;
    if (object != NULL && _1c != NO_PROJECTION && (_14->_00 & (1 << 3))) {
        if (_14->_00 & (1 << 1)) {
            _20.y += speed * deltaTime * getFrameRate();
            object->fn_801F8B40(_1c, &_20);
        }
        if (_38 < _44) {
            _40 = fn_8004B220();
            _3c = fn_8004B220() - _38;
            if (_3c > 0.f && _40 > 0.f) {
                f32 ratio = (_44 - _38) / _3c;
                if (ratio < 0.f) {
                    ratio = 0.f;
                }
                if (ratio > 1.f) {
                    ratio = 1.f;
                }
                object->fn_801F8BA0(_1c, _34 * (1.f - ratio));
            }
        }
    }
}

ProgramEffectProjection::ProgramEffectProjection(EftSeqNode *node) : ProgramEffect(node) {
    _14 = _0c->getData<Unk8004D2F4>();
    _18 = NULL;
    _1c = NO_PROJECTION;
}

ProgramEffectProjection::~ProgramEffectProjection() {
    if (_18 != NULL) {
        delete _18;
    }
    _1c = NO_PROJECTION;
}

void ProgramEffectProjection::fn_8004B104() {
    if (_14->_24 == NULL) {
        return;
    }
    if (_04->_18 == NULL) {
        return;
    }
    GScamera *camera = _04->_18->fn_800481A0();
    _44 = 0.f;
    GSvec position = camera->_1c4;
    GSobject *object;
    Unk80036F88 *pokemon = fn_8004B1B4();
    if (pokemon == NULL) {
        return;
    }
    const f32 scales[] = {0.5f, 0.75f, 1.f, 1.33f, 1.5f, 3.25f};
    s32 size = fn_800396D4(pokemon);
    // Never true: the original tests && instead of ||.
    if (size < 1 && size > (s32)ARRAY_LENGTH(scales)) {
        size = 3;
    }
    s32 index = size - 1;
    _48 = scales[index];
    object = pokemon->_C04;
    GSvec direction;
    VECSubtract(&position, &camera->_1ac, &direction);
    VECNormalize(&direction, &direction);
    _1c = object->fn_801F88EC(_14->_24, &position, &direction, 0);
    if (!(_14->_08.x < 1e-7f && _14->_08.x > -1e-7f) && !(_14->_08.y < 1e-7f && _14->_08.y > -1e-7f)) {
        setProjectorScale(object, _1c, _14->_08 * _48);
    }
    _34 = 0xFF;
    _20.x = 0.f;
    _20.y = 0.f;
    _38 = _14->_18;
    _40 = fn_8004B220();
    _3c = fn_8004B220() - _38;
}

void ProgramEffectProjection::fn_8004B128() {
    if (_14->_24 == NULL) {
        return;
    }
    if (_1c != NO_PROJECTION) {
        GSobject *object = fn_8004B1B4()->_C04;
        object->fn_801F8BC4(_1c);
        _1c = NO_PROJECTION;
    }
}

void ProgramEffectProjection::fn_8004B14C(f32 deltaTime) {
    _44 += deltaTime;
    GSobject *object = fn_8004B1B4()->_C04;
    if (object != NULL && _1c != NO_PROJECTION) {
        _20.x += deltaTime * (_14->_10.x * _48) * getFrameRate();
        _20.y += deltaTime * (_14->_10.y * _48) * getFrameRate();
        object->fn_801F8B40(_1c, &_20);
        if (_38 < _44) {
            _40 = fn_8004B220();
            _3c = fn_8004B220() - _38;
            if (_3c > 0.f && _40 > 0.f) {
                f32 ratio = (_44 - _38) / _3c;
                if (ratio < 0.f) {
                    ratio = 0.f;
                }
                if (ratio > 1.f) {
                    ratio = 1.f;
                }
                object->fn_801F8BA0(_1c, _34 * (1.f - ratio));
            }
        }
    }
}

} // namespace eftseq
