#include ".unsorted/8004F37C.hpp"

#include ".unsorted/80036F88.hpp"
#include "gs/GSobject.hpp"
#include "gs/scene/GSlight.hpp"
#include "main.hpp"

#include "common.hpp"

// TODO Replace with proper imports
extern "C" void fn_8023EB58(void *arg0, void (*arg1)(), void (*arg2)(), s32 arg3, s32 arg4);

extern void *lbl_8063F778;

inline void Unk8004F4D4::setLight(Unk80036F88 *object) {
    if (object && object->_C04) {
        object->_C04->set_40(_00);
    }
}

static void fn_8004F3E4();
static void fn_8004F418();

/* 0x8063EB10 */ static Unk8004F424 *lbl_8063EB10;

// TODO Creates the light again and registers the callbacks.
void fn_8004F37C() {
    if (lbl_8063EB10) {
        delete lbl_8063EB10;
    }
    lbl_8063EB10 = new Unk8004F424();
    fn_8023EB58(lbl_8063F778, fn_8004F3E4, fn_8004F418, 3, 0xc);
}

// TODO Callback registered by fn_8004F37C; updates the light.
static void fn_8004F3E4() {
    if (lbl_8063EB10) {
        lbl_8063EB10->fn_8004F4CC(fn_8000739C());
    }
}

// TODO Callback registered by fn_8004F37C, next to fn_8004F3E4.
static void fn_8004F418() {}

// TODO Name
Unk8004F424 *fn_8004F41C() {
    return lbl_8063EB10;
}

Unk8004F424::Unk8004F424() {
    _4 = new Unk8004F4D4();
}

Unk8004F424::~Unk8004F424() {
    delete _4;
}

// TODO Name
Unk8004F4D4 *Unk8004F424::fn_8004F4C4() {
    return _4;
}

// TODO Name
void Unk8004F424::fn_8004F4CC(f32 deltaTime) {
    _4->fn_8004F900(deltaTime);
}

Unk8004F4D4::Unk8004F4D4() : _00(NULL) {
    for (s32 i = 0; i < 8; i++) {
        _2c[i] = NULL;
    }
    _160 = -1;
    _170 = false;
    _14.set(0.f, 20.f, 0.f);
    _20.set(0.f, 0.f, 0.f);
    _04.r = 255.f;
    _04.g = 255.f;
    _04.b = 255.f;
    _04.a = 255.f;
    _164.set(PI / 2.f, 0.f, 0.f);
    fn_8004F62C(0);
}

Unk8004F4D4::~Unk8004F4D4() {
    delete _00;
}

// TODO Changes the type of the light: 1 is a point light, 2 a spotlight and all others are directional.
void Unk8004F4D4::fn_8004F62C(s32 type) {
    if (_00 && _160 == type) {
        return;
    }
    if (_00) {
        delete _00;
    }
    _160 = type;
    switch (type) {
        case 1: _00 = new GSlight(GS_LIGHT_NODE_POINT, TRUE, FALSE, GScolor<u8>(255, 255, 255, 255)); break;
        case 2: _00 = new GSlight(GS_LIGHT_NODE_SPOT, TRUE, FALSE, GScolor<u8>(255, 255, 255, 255)); break;
        case 0:
        default:
            _00 = new GSlight(GS_LIGHT_NODE_DIRECTIONAL, TRUE, TRUE, GScolor<u8>(255, 255, 255, 255));
            _160 = 0;
            break;
    }
    fn_8004FA38(_170);
    fn_8004FCE0(&_14);
    fn_8004FDF8(&_20);
    fn_80050020(&_164);
    GScolor<u8> color;
    color.r = _04.r;
    color.g = _04.g;
    color.b = _04.b;
    color.a = _04.a;
    fn_8004FEF4(&color);
    for (s32 i = 0; i < 8; i++) {
        setLight(_2c[i]);
    }
    _00->setFlag1();
}

// TODO Updates the animations of the light.
void Unk8004F4D4::fn_8004F900(f32 deltaTime) {
    for (s32 i = 0; i < 6; i++) {
        if (_4c[i].fn_80050394(deltaTime) && _00) {
            _00->setLocalTranslation(_14);
            _00->fn_801E64DC(&_20);
        }
    }
    if (_124.fn_80050394(deltaTime)) {
        GScolor<u8> color;
        color.r = _04.r;
        color.g = _04.g;
        color.b = _04.b;
        color.a = _04.a;

        if (_00) {
            _00->mColor = color;
        }
    }
}

// TODO Turns the light on or off.
void Unk8004F4D4::fn_8004FA38(bool on) {
    _170 = on;
    if (on && _00) {
        _00->_104 |= 1;
    } else if (_00) {
        _00->_104 &= ~1;
    }
}

// TODO Sets the light in an object.
void Unk8004F4D4::fn_8004FA7C(Unk80036F88 *object) {
    if (fn_800500C4(object) > -1) {
        return;
    }
    setLight(object);
    for (s32 i = 0; i < 8; i++) {
        if (!_2c[i]) {
            _2c[i] = object;
            break;
        }
    }
}

// TODO Removes the light from all objects.
void Unk8004F4D4::fn_8004FB10() {
    for (s32 i = 0; i < 8; i++) {
        if (_2c[i]) {
            if (_2c[i]->_C04) {
                _2c[i]->_C04->set_40(NULL);
            }
            _2c[i] = NULL;
        }
    }
}

// TODO Removes the light from an object.
void Unk8004F4D4::fn_8004FBB0(Unk80036F88 *object) {
    s32 index = fn_800500C4(object);
    if (index >= 0) {
        if (_2c[index] && _2c[index]->_C04) {
            _2c[index]->_C04->set_40(NULL);
        }
        _2c[index] = NULL;
    }
}

// TODO Attaches the light to a node.
void Unk8004F4D4::fn_8004FC14(GSnull *parent, u32 flags) {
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
    if (parent && _00) {
        if (_00->getParent()) {
            _00->getParent()->unattachChild(_00);
        }
        parent->attachChild((u8)flags, _00, NULL, 3);
    }
}

// TODO Sets the position->
void Unk8004F4D4::fn_8004FCE0(GSvec *position) {
    if (_00) {
        _00->setLocalTranslation(*position);
    }
    _14 = *position;
}

// TODO Moves the light to a position->
void Unk8004F4D4::fn_8004FD5C(GSvec *position, f32 duration, u32 easing) {
    _4c[0].fn_8005033C(_14.x, position->x, &_14.x, easing, duration);
    _4c[1].fn_8005033C(_14.y, position->y, &_14.y, easing, duration);
    _4c[2].fn_8005033C(_14.z, position->z, &_14.z, easing, duration);
}

// TODO Sets the target->
void Unk8004F4D4::fn_8004FDF8(GSvec *target) {
    if (_00) {
        _00->fn_801E64DC(target);
    }
    _20 = *target;
}

// TODO Moves the target to a position->
void Unk8004F4D4::fn_8004FE58(GSvec *target, f32 duration, u32 easing) {
    _4c[3].fn_8005033C(_20.x, target->x, &_20.x, easing, duration);
    _4c[4].fn_8005033C(_20.y, target->y, &_20.y, easing, duration);
    _4c[5].fn_8005033C(_20.z, target->z, &_20.z, easing, duration);
}

// TODO Sets the color.
void Unk8004F4D4::fn_8004FEF4(GScolor<u8> *color) {
    if (_00) {
        _00->mColor = *color;
    }
    _04.r = color->r;
    _04.g = color->g;
    _04.b = color->b;
    _04.a = color->a;
}

// TODO Changes the color gradually.
void Unk8004F4D4::fn_8004FF8C(GScolor<u8> *color, f32 duration, u32 easing) {
    GScolor<f32> to;
    to.r = color->r;
    to.g = color->g;
    to.b = color->b;
    to.a = color->a;
    _124.fn_8005033C(_04, to, &_04, easing, duration);
}

// TODO Sets the rotation.
void Unk8004F4D4::fn_80050020(GSvec *rotation) {
    _164 = *rotation;
    GSquat quat;
    GSvec euler(rotation->x, rotation->y, rotation->z);
    GSmath::eulerToQuat(&quat, &euler);
    if (_00) {
        _00->setLocalRotation(quat);
    }
}

// TODO Name
s32 Unk8004F4D4::fn_800500C4(Unk80036F88 *object) {
    for (s32 i = 0; i < 8; i++) {
        if (_2c[i] == object) {
            return i;
        }
    }
    return -1;
}
