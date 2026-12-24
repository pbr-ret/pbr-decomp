#include ".unsorted/800400E8.hpp"

#include ".unsorted/80032FE8.hpp"
#include ".unsorted/80036F88.hpp"
#include ".unsorted/8024052C.hpp"
#include "gs/GSmath.hpp"
#include "gs/GSrender.hpp"
#include "gs/render/GSrenderTarget.hpp"
#include "gs/scene/GScamera.hpp"
#include "main.hpp"

#include <cmath>
#include <revolution/gx/GXTransform.h>

#include "common.hpp"

// TODO Defined by a gs unit that has no header for it yet.
extern "C" void fn_8023EB58(void *arg0, void (*arg1)(), void (*arg2)(), s32 arg3, s32 arg4);

extern void *lbl_8063F778;

/* 0x8063EA98 */ Unk80040274 *lbl_8063EA98;

// TODO Screen rectangle; also holds its center.
// size: 0x10
struct Unk80040960 {
    /* 0x0 */ f32 _0;
    /* 0x4 */ f32 _4;
    /* 0x8 */ f32 _8;
    /* 0xC */ f32 _c;
};

// TODO Viewport in the form that GXProject reads.
// size: 0x18
struct Unk80044554 {
    /* 0x00 */ f32 _00;
    /* 0x04 */ f32 _04;
    /* 0x08 */ f32 _08;
    /* 0x0C */ f32 _0c;
    /* 0x10 */ f32 _10;
    /* 0x14 */ f32 _14;
};

// TODO Name; slot values 0x15 and 0x16 ask fn_8003A5EC for its other value.
static inline f32 fn_8003A5ECByKind(Unk80036F88 *object, u32 kind) {
    if (kind == 0x15 || kind == 0x16) {
        return fn_8003A5EC(object, 0);
    }
    return fn_8003A5EC(object, 1);
}

// TODO Name; pitch of a direction, given its height divided by its length.
static inline f32 clampAsin(f32 r) {
    if (fabsf(r) >= 0.9f) {
        if (r > 0.f) {
            return 0.9f;
        }
        return -0.9f;
    }
    if (r >= 1.f) {
        return 90.f * DEG_TO_RAD;
    }
    if (r <= -1.f) {
        return 270.f * DEG_TO_RAD;
    }
    return asinf(r);
}

// TODO Name; width of the rendered image as a float.
static inline f32 getScreenWidth() {
    return GSrender::sInstance->mRenderMode.fbWidth;
}

// TODO Name; height of the rendered image as a float.
static inline f32 getScreenHeight() {
    return GSrender::sInstance->mRenderMode.efbHeight;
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

static inline void setFovY(GScamera *camera, f32 fovY) {
    if ((camera->_104 & CAMERA_PROJECTION_MASK) == GS_CAMERA_PERSPECTIVE) {
        camera->_168 = fovY;
        camera->_104 |= CAMERA_FLAG_PROJECTION_DIRTY;
    }
}

// Below, a camera command is a function that fn_8002BB44 calls for one of its command numbers. The
// tweens in Unk80040EA4::_004 take a duration and an easing curve.

// TODO Linear interpolation used by the camera code of this unit.
void fn_800400E8(GSvec *out, const GSvec *from, const GSvec *to, f32 t) {
    f32 x = from->x + t * (to->x - from->x);
    f32 y = from->y + t * (to->y - from->y);
    f32 z = from->z + t * (to->z - from->z);
    out->x = x;
    out->y = y;
    out->z = z;
}

// TODO Per-frame callback registered by fn_800401A0.
void fn_80040134() {
    Unk80040274 *manager = fn_800401F4();
    if (manager) {
        fn_800403B0(manager, fn_8000739C());
    }
}

// TODO Second callback registered by fn_800401A0.
void fn_80040174() {
    Unk80040274 *manager = fn_800401F4();
    if (manager) {
        fn_80040434(manager);
    }
}

// TODO Called once by fn_800477E8; the callbacks use the same priorities as those of fn_80033020.
void fn_800401A0() {
    lbl_8063EA98 = new Unk80040274();
    fn_8023EB58(lbl_8063F778, fn_80040134, fn_80040174, 3, 0xc);
}

// TODO Accessor of the camera manager for the other units.
Unk80040274 *fn_800401F4() {
    return lbl_8063EA98;
}

// TODO Called by fn_800375A4, which the destructor of Unk80036F88 calls before it frees the object.
void fn_800401FC(Unk80040274 *manager, Unk80036F88 *object) {
    u32 i;
    for (i = 0; i < 8; i++) {
        if (manager->_4[i]._000) {
            fn_80044770(&manager->_4[i], object);
        }
    }
}

// TODO Name; the camera manager, 8 cameras named by an id that starts at 1.
Unk80040274::Unk80040274() {
    _0 = 0;
}

// TODO Gives a camera to a new viewport or to the camera command; the caller keeps the id.
u32 fn_800402D4(Unk80040274 *manager) {
    s32 i;
    for (i = 0; i < 8; i++) {
        if (!manager->_4[i]._000) {
            fn_80040FA0(&manager->_4[i]);
            manager->_4[i]._4b4 = i + 1;
            return i + 1;
        }
    }
    return 0;
}

// TODO Camera command; gives back an id from fn_800402D4.
void fn_80040358(Unk80040274 *manager, u32 id) {
    Unk80040EA4 *camera = fn_80040384(manager, id);
    if (camera) {
        fn_80041064(camera);
    }
}

// TODO Used by the viewports and by fn_8003C974 to get the camera behind an id. Id 8 is refused.
Unk80040EA4 *fn_80040384(Unk80040274 *manager, u32 id) {
    if (id == 0 || id >= 8) {
        return 0;
    }
    return &manager->_4[id - 1];
}

// TODO Per-frame update of the cameras, from fn_80040134.
void fn_800403B0(Unk80040274 *manager, f32 t) {
    u32 i;
    if (manager->_0) {
        for (i = 0; i < 8; i++) {
            if (manager->_4[i]._000) {
                fn_80043B68(&manager->_4[i], t);
            }
        }
    }
}

// TODO Second pass of the frame, from fn_80040174; fn_8004449C is empty.
void fn_80040434(Unk80040274 *manager) {
    u32 i;
    if (manager->_0) {
        for (i = 0; i < 8; i++) {
            if (manager->_4[i]._000) {
                fn_8004449C(&manager->_4[i]);
            }
        }
    }
}

// TODO Name; the four controllers of a camera, and the temporary one of fn_80043B68, start here.
void fn_800404A8(Unk800404A8 *controller, Unk80040EA4 *owner) {
    f32 z = 0.f;
    controller->_10 = 0;
    controller->_14.x = z;
    controller->_14.y = z;
    controller->_14.z = z;
    controller->_50 = z;
    controller->_54 = owner;
    controller->_00 = 0;
    controller->_04 = 0;
    controller->_08 = z;
    controller->_58[0]._0 = NULL;
    controller->_58[0]._4 = 0;
    controller->_58[1]._0 = NULL;
    controller->_58[1]._4 = 0;
    controller->_58[2]._0 = NULL;
    controller->_58[2]._4 = 0;
    controller->_58[3]._0 = NULL;
    controller->_58[3]._4 = 0;
}

// TODO Slot value 0 stands for 0x13; fn_8003989C takes the point of the object to return.
BOOL fn_800404F8(Unk800404A8 *controller, s32 slotIndex, GSvec *out) {
    if (slotIndex >= 0 && slotIndex < 4) {
        Unk800404F8 *slot = &controller->_58[slotIndex];
        Unk80036F88 *object = slot->_0;
        if (object != NULL) {
            u32 kind = slot->_4;
            if (kind == 0) {
                kind = 0x13;
            }
            *out = fn_8003989C(object, kind);
            return TRUE;
        }
    }
    return FALSE;
}

// TODO Per-frame update of a controller, from fn_80043B68.
void fn_80040580(Unk800404A8 *controller) {
    fn_80040588(controller, 0);
}

// TODO Modes: 0 fixed, 1 one followed object, 2 between two objects, 4 the camera target.
void fn_80040588(Unk800404A8 *controller, BOOL force) {
    GSvec second;
    GSvec first;
    GSvec position;
    GSvec moved;
    Unk80040EA4 *owner = controller->_54;
    switch (controller->_10) {
        case 1:
            fn_800404F8(controller, 0, &position);
            controller->_14 = position + controller->_44;
            controller->_38 = controller->_14;
            fn_800400E8(&controller->_2c, &controller->_14, &position, 0.25f);
            break;
        case 2: {
            if (!fn_800404F8(controller, 0, &first)) {
                break;
            }
            if (fn_800404F8(controller, 1, &second)) {
                fn_800400E8(&position, &first, &second, 0.5f);
            } else {
                position = first;
            }
            position += controller->_44;
            s32 result = fn_80040960(controller, &moved, &position);
            controller->_38 = position;
            fn_800400E8(&controller->_2c, &controller->_14, &position, 0.25f);
            if (force || result == 1) {
                controller->_14 = position;
            } else if (result == 2) {
                controller->_14 = moved;
            }
            break;
        }
        case 4:
            position = *fn_80042590(owner);
            controller->_14 = position + controller->_44;
            controller->_38 = controller->_14;
            fn_800400E8(&controller->_2c, &controller->_14, &position, 0.25f);
            break;
    }
}

// TODO Size of what the controller follows; added to the eye distance.
f32 fn_800407B0(const Unk800404A8 *controller) {
    f32 size = 0.f;
    if (controller->_00) {
        return controller->_0c;
    }
    switch (controller->_10) {
        case 1:
            if (controller->_58[0]._0) {
                size = fn_8003A5ECByKind(controller->_58[0]._0, controller->_58[0]._4);
            }
            break;
        case 2:
            if (controller->_58[0]._0) {
                if (controller->_58[1]._0 == NULL) {
                    size = fn_8003A5ECByKind(controller->_58[0]._0, controller->_58[0]._4);
                } else if (controller->_58[0]._0 == controller->_58[1]._0) {
                    size = fn_8003A5ECByKind(controller->_58[0]._0, controller->_58[0]._4);
                } else {
                    GSvec secondPosition;
                    GSvec firstPosition;
                    firstPosition = fn_8003B674(controller->_58[0]._0, controller->_58[0]._4);
                    secondPosition = fn_8003B674(controller->_58[1]._0, controller->_58[1]._4);
                    size = 0.5f * PSVECDistance(&firstPosition, &secondPosition);
                }
            }
            break;
    }
    return size;
}

// TODO Start point of a target transition; fn_80040CAC reads it.
void fn_80040928(Unk800404A8 *controller, const GSvec *position) {
    controller->_20 = *position;
    controller->_04 |= 1;
}

// TODO Only set by fn_8004363C; fn_80040CAC then takes the yaw of the new target at once.
void fn_80040950(Unk800404A8 *controller) {
    controller->_04 |= 2;
}

// TODO Limits how far mode 2 moves on the screen, for fn_80040588. Returns 0, 1 (free) or 2 (out is set).
s32 fn_80040960(Unk800404A8 *controller, GSvec *out, const GSvec *point) {
    GSvec screen;
    Unk80040960 rect;
    Unk80040960 center;
    f32 distance;
    GScamera *sceneCamera = controller->_54->_6cc;
    if (controller->_50 <= 0.f || sceneCamera == NULL) {
        return 1;
    }
    if (!fn_80044554(controller->_54, point, &screen)) {
        return 1;
    }
    rect._0 = 0.f;
    rect._4 = 0.f;
    rect._8 = getScreenWidth();
    rect._c = getScreenHeight();
    center._0 = rect._8 / 2.f;
    center._4 = rect._c / 2.f;
    distance =
        safe_sqrt((screen.x - center._0) * (screen.x - center._0) + (screen.y - center._4) * (screen.y - center._4));
    if (controller->_50 > distance) {
        return 0;
    } else {
        f32 range = center._4 - controller->_50;
        f32 ratio;
        if (range <= 0.f) {
            return 0;
        }
        ratio = (distance - controller->_50) / range;
        if (ratio > 1.f) {
            ratio = 1.f;
        }
        fn_800400E8(out, &controller->_14, point, ratio / 4.f);
        return 2;
    }
}

// TODO Mode 1; used for the eye and for the target.
void fn_80040AE0(Unk800404A8 *controller, Unk80036F88 *object, u32 kind, const GSvec *offset) {
    controller->_44 = *offset;
    controller->_58[0]._0 = object;
    controller->_58[0]._4 = kind;
    controller->_10 = 1;
    fn_80040588(controller, 1);
}

// TODO Mode 4; only the eye uses it.
void fn_80040B10(Unk800404A8 *controller, const GSvec *offset) {
    controller->_44 = *offset;
    controller->_10 = 4;
    fn_80040588(controller, 1);
}

// TODO Mode 2; used for the target.
void fn_80040B38(Unk800404A8 *controller,
                 Unk80036F88 *object,
                 u32 kind,
                 Unk80036F88 *object2,
                 u32 kind2,
                 f32 radius,
                 GSvec *offset) {
    if (object != NULL) {
        controller->_10 = 2;
    }
    controller->_58[0]._0 = object;
    controller->_58[0]._4 = kind;
    controller->_58[1]._0 = object2;
    controller->_58[1]._4 = kind2;
    controller->_50 = radius;
    controller->_44 = *offset;
    fn_80040588(controller, 1);
}

// TODO Used to find the object that the target follows.
Unk80036F88 *fn_80040B7C(const Unk800404A8 *controller, s32 slotIndex) {
    if (slotIndex >= 0 && slotIndex < 4) {
        return controller->_58[slotIndex]._0;
    }
    return NULL;
}

// TODO Mode 0 freezes the controller where it is before a tween moves it.
void fn_80040BA4(Unk800404A8 *controller, s32 mode) {
    fn_80040588(controller, 1);
    controller->_10 = mode;
}

// TODO Used for every direct placement of the eye or the target.
void fn_80040BE4(Unk800404A8 *controller, const GSvec *position) {
    fn_80040BA4(controller, 0);
    controller->_14 = *position;
}

// TODO Reference of the yaw angles that the camera commands give.
f32 fn_80040C38(const Unk800404A8 *controller) {
    if (controller->_00) {
        return controller->_08;
    }
    Unk80036F88 *object = NULL;
    if (controller->_58[0]._0) {
        object = controller->_58[0]._0;
    } else if (controller->_58[1]._0) {
        object = controller->_58[1]._0;
    }
    if (object) {
        return fn_80038A94(object).y;
    }
    return 0.f;
}

// TODO Blend of the old and the new target during a transition; t is 0 to 1.
void fn_80040CAC(Unk800404A8 *out, Unk800404A8 *from, Unk800404A8 *to, f32 t) {
    out->_10 = from->_10;
    out->_00 = 1;
    if (to->_04 & 1) {
        fn_800400E8(&out->_14, &to->_20, &to->_14, t);
    } else {
        fn_800400E8(&out->_14, &from->_14, &to->_14, t);
    }
    fn_800400E8(&out->_2c, &from->_2c, &to->_2c, t);
    fn_800400E8(&out->_38, &from->_38, &to->_38, t);
    fn_800400E8(&out->_44, &from->_44, &to->_44, t);
    out->_50 = from->_50 + t * (to->_50 - from->_50);
    out->_58[0]._0 = from->_58[0]._0;
    out->_58[0]._4 = from->_58[0]._4;
    out->_58[1]._0 = from->_58[1]._0;
    out->_58[1]._4 = from->_58[1]._4;
    out->_58[2]._0 = from->_58[2]._0;
    out->_58[2]._4 = from->_58[2]._4;
    out->_58[3]._0 = from->_58[3]._0;
    out->_58[3]._4 = from->_58[3]._4;
    if (to->_04 & 2) {
        out->_08 = fn_80040C38(to);
    } else {
        f32 fromYaw = fn_80040C38(from);
        out->_08 = fromYaw + t * (fn_80040C38(to) - fromYaw);
    }
    {
        f32 fromSize = fn_800407B0(from);
        out->_0c = fromSize + t * (fn_800407B0(to) - fromSize);
    }
}

// TODO Called for the eye, the target and the new target by fn_80044770.
void fn_80040E48(Unk800404A8 *controller, Unk80036F88 *object) {
    s32 i;
    for (i = 0; i < 4; i++) {
        if (controller->_58[i]._0 == object) {
            controller->_58[i]._0 = NULL;
            controller->_58[i]._4 = 0;
        }
    }
}

// TODO Name; a battle camera. Controllers: 0 eye, 1 target, 2 blended target, 3 new target.
Unk80040EA4::Unk80040EA4() {
    fn_800404A8(&_4e8[0], this);
    fn_800404A8(&_4e8[1], this);
    fn_800404A8(&_4e8[2], this);
    fn_800404A8(&_4e8[3], this);
    _000 = 0;
    _6cc = 0;
    _002 = 0;
    _4bc = 0;
    _4d0 = 1.f;
    _4cc = 0.25f;
    _4c8 = 0.f;
    _6dc = 0.f;
    _6f0 = 0.f;
    _6ec = 0.f;
    _6e8 = 0.f;
    _6e4 = 0.f;
    _6e0 = 0.f;
}

// TODO Defaults of a camera that fn_800402D4 hands out.
void fn_80040FA0(Unk80040EA4 *camera) {
    GSvec eye;
    GSvec target;
    GSvec offset;
    camera->_000 = 1;
    camera->_4e0 = 35.f;
    camera->_004[0].fn_80050388();
    camera->_001 = 1;
    eye.x = 0.f;
    eye.y = 5.f;
    eye.z = 20.f;
    fn_800410AC(camera, eye);
    target.x = 0.f;
    target.y = 0.f;
    target.z = 0.f;
    fn_80042534(camera, target);
    offset.x = 0.f;
    offset.y = 5.f;
    offset.z = 20.f;
    camera->_6c8 = VECMag(&offset);
    camera->_6f4 = 0.f;
    camera->_6f8 = 0;
    camera->_001 = 1;
}

// TODO Called by fn_80040358; the other members keep their values.
void fn_80041064(Unk80040EA4 *camera) {
    camera->_000 = 0;
}

// TODO Camera command; _4e0 is the field of view that fn_80043B68 gives to the scene camera.
void fn_80041070(Unk80040EA4 *camera, f32 fovY, f32 duration, u32 easing) {
    camera->_004[0].fn_8005033C(camera->_4e0, fovY, &camera->_4e0, easing, duration);
}

// TODO Camera command; also used by the viewports to copy the eye of another camera.
void fn_800410AC(Unk80040EA4 *camera, const GSvec &position) {
    camera->_4bc = 0;
    camera->_002 = 0;
    fn_800410BC(camera, position);
}

// TODO Camera command; unlike fn_800410AC it leaves the automatic eye placement on.
void fn_800410BC(Unk80040EA4 *camera, const GSvec &position) {
    fn_80040BE4(&camera->_4e8[0], &position);
    camera->_004[2].fn_80050388();
    camera->_004[3].fn_80050388();
    camera->_004[4].fn_80050388();
    camera->_004[8].fn_80050388();
    camera->_004[9].fn_80050388();
    camera->_001 = 1;
}

// TODO Camera command; angles in radians, around the target.
void fn_8004111C(Unk80040EA4 *camera, f32 yaw, f32 pitch, f32 distance) {
    GSvec position;
    GSquat rotation;
    GSvec offset;
    setAngles(rotation, -pitch, yaw, 0.f);
    offset.set(0.f, 0.f, distance);
    position = camera->_4e8[1]._14 + rotateVec(offset, rotation);
    fn_80040BE4(&camera->_4e8[0], &position);
    camera->_4bc = 0;
    camera->_002 = 0;
    camera->_004[2].fn_80050388();
    camera->_004[3].fn_80050388();
    camera->_004[4].fn_80050388();
    camera->_001 = 1;
}

// TODO Eye position for fn_8003C974 and the camera command function.
GSvec *fn_80041204(Unk80040EA4 *camera) {
    return &camera->_4e8[0]._14;
}

// TODO Camera command; fn_80043B68 and fn_8004283C respect this height.
void fn_8004120C(Unk80040EA4 *camera, f32 height) {
    camera->_6f4 = height;
    camera->_6f8 = 1;
}

// TODO Camera command; undoes fn_8004120C.
void fn_8004121C(Unk80040EA4 *camera) {
    camera->_6f8 = 0;
}

// TODO Automatic eye placement. The bits of _4bc choose where yaw, pitch and distance come from.
void fn_80041228(Unk80040EA4 *camera, Unk800404A8 *controller) {
    GSvec *target = &controller->_14;
    GSvec d = camera->_4e8[0]._14 - *target;
    GSvec position;
    GSquat rotation;
    GSvec offset;
    f32 distance;
    f32 yaw;
    f32 pitch;
    f32 baseYaw = fn_80040C38(controller);
    if (camera->_4bc & 0x20) {
        f32 height = fn_800407B0(controller);
        camera->_6c8 = fn_80041524(camera, controller) - height;
        distance = camera->_6e8 + (camera->_6c8 + fn_800407B0(controller));
    } else {
        distance = camera->_6e8 + (camera->_6c8 + fn_800407B0(controller));
    }
    offset.set(0.f, 0.f, distance);
    if (camera->_004[8]._00) {
        yaw = camera->_4d8 + baseYaw;
    } else if (camera->_4bc & 0x10) {
        yaw = camera->_4c0 + baseYaw;
    } else {
        yaw = atan2f(d.x, d.z);
    }
    if (camera->_004[9]._00) {
        pitch = camera->_4dc;
    } else if (camera->_4bc & 0x40) {
        pitch = clampAsin((camera->_4c8 - target->y) / distance);
    } else if (camera->_4bc & 0x8) {
        pitch = fn_80043B10(camera, camera->_4c4);
    } else {
        pitch = clampAsin(d.y / VECMag(&d));
    }
    setAngles(rotation, -pitch - camera->_6f0, yaw + camera->_6ec, 0.f);
    position = *target + rotateVec(offset, rotation);
    fn_80040BE4(&camera->_4e8[0], &position);
    camera->_001 = 1;
}

// TODO Used when bit 0x20 of _4bc is set; _4d4 is the framing mode.
f32 fn_80041524(Unk80040EA4 *camera, const Unk800404A8 *controller) {
    f32 distance;
    switch (controller->_10) {
        case 1:
            if (fn_80040B7C(controller, 0)) {
                distance = fn_800439EC(camera, fn_80040B7C(controller, 0), camera->_4d4);
            } else {
                distance = camera->_6c8;
            }
            break;
        case 2:
            if (fn_80040B7C(controller, 0)) {
                if (fn_80040B7C(controller, 1) == 0) {
                    distance = fn_800439EC(camera, fn_80040B7C(controller, 0), camera->_4d4);
                } else if (fn_80040B7C(controller, 0) == fn_80040B7C(controller, 1)) {
                    distance = fn_800439EC(camera, fn_80040B7C(controller, 0), camera->_4d4);
                } else {
                    distance = fn_800439EC(camera, fn_80040B7C(controller, 0), camera->_4d4) + fn_800407B0(controller);
                }
            } else {
                distance = camera->_6c8;
            }
            break;
        default: distance = camera->_6c8; break;
    }
    return distance;
}

// TODO Camera command; sets yaw, pitch mode and framing mode together.
void fn_80041690(Unk80040EA4 *camera, f32 yaw, u32 pitchMode, f32 threshold, f32 speed, u32 framingMode) {
    if (speed < 0.f) {
        speed = 0.f;
    }
    if (speed > 1.f) {
        speed = 1.f;
    }
    camera->_4c0 = yaw;
    camera->_4c4 = pitchMode;
    camera->_4cc = speed;
    camera->_4d0 = threshold;
    camera->_4d4 = framingMode;
    camera->_4bc = 0x3f;
    if (speed >= 0.99999f) {
        fn_80041228(camera, &camera->_4e8[1]);
    }
}

// TODO Camera command; yaw relative to fn_80040C38.
void fn_800416E8(Unk80040EA4 *camera, f32 yaw, f32 threshold, f32 speed) {
    if (speed < 0.f) {
        speed = 0.f;
    }
    if (speed > 1.f) {
        speed = 1.f;
    }
    camera->_4c0 = yaw;
    camera->_4bc |= 0x17;
    camera->_4cc = speed;
    camera->_4d0 = threshold;
    if (speed >= 0.99999f) {
        fn_80041228(camera, &camera->_4e8[1]);
    }
}

// TODO Camera command; fn_80043B10 turns the mode into a pitch.
void fn_8004173C(Unk80040EA4 *camera, u32 pitchMode, f32 threshold, f32 speed) {
    if (speed < 0.f) {
        speed = 0.f;
    }
    if (speed > 1.f) {
        speed = 1.f;
    }
    camera->_4bc |= 0xf;
    camera->_4c4 = pitchMode;
    camera->_4bc &= ~0x40;
    camera->_4cc = speed;
    camera->_4d0 = threshold;
    if (speed >= 0.99999f) {
        fn_80041228(camera, &camera->_4e8[1]);
    }
}

// TODO Camera command; fn_800439EC turns the mode into a distance.
void fn_80041794(Unk80040EA4 *camera, u32 framingMode, f32 threshold, f32 speed) {
    if (speed < 0.f) {
        speed = 0.f;
    }
    if (speed > 1.f) {
        speed = 1.f;
    }
    camera->_4d4 = framingMode;
    camera->_4bc |= 0x27;
    camera->_4cc = speed;
    camera->_4d0 = threshold;
    if (speed >= 0.99999f) {
        fn_80041228(camera, &camera->_4e8[1]);
    }
}

// TODO Camera command; the pitch follows from the wanted eye height.
void fn_800417E8(Unk80040EA4 *camera, f32 height, f32 threshold, f32 speed) {
    if (speed < 0.f) {
        speed = 0.f;
    }
    if (speed > 1.f) {
        speed = 1.f;
    }
    camera->_4bc |= 0x47;
    camera->_4bc &= ~0x8;
    camera->_004[9].fn_80050388();
    camera->_4c8 = height;
    camera->_4cc = speed;
    camera->_4d0 = threshold;
    if (speed >= 0.99999f) {
        fn_80041228(camera, &camera->_4e8[1]);
    }
}

// TODO Camera command; each bit of flags stops one part of the automatic eye placement.
void fn_800418AC(Unk80040EA4 *camera, u32 flags) {
    if (flags & 1) {
        camera->_4bc = 0;
        fn_80040BA4(&camera->_4e8[0], 0);
        camera->_002 = 0;
    } else {
        if (flags & 4) {
            camera->_4bc &= ~0x8;
        }
        if (flags & 2) {
            camera->_4bc &= ~0x10;
        }
        if (flags & 8) {
            camera->_4bc &= ~0x20;
        }
        if (flags & 0x10) {
            camera->_4bc &= ~0x40;
        }
    }
}

// TODO Camera command; tween of the height that fn_800417E8 sets.
void fn_80041950(Unk80040EA4 *camera, f32 height, f32 duration, u32 easing) {
    camera->_004[11].fn_8005033C(camera->_4c8, height, &camera->_4c8, easing, duration);
}

// TODO Camera command.
void fn_8004198C(Unk80040EA4 *camera, Unk80036F88 *object, u32 kind, const GSvec *offset) {
    fn_80040AE0(&camera->_4e8[0], object, kind, offset);
    camera->_4bc = 0;
    camera->_004[2].fn_80050388();
    camera->_004[3].fn_80050388();
    camera->_004[4].fn_80050388();
    camera->_001 = 1;
}

// TODO Camera command; NULL keeps the current offset.
void fn_800419E4(Unk80040EA4 *camera, const GSvec *newOffset) {
    GSvec offset;
    if (newOffset == NULL) {
        GSvec *target = fn_80042590(camera);
        offset = *fn_80041204(camera) - *target;
    } else {
        offset = *newOffset;
    }
    fn_80040B10(&camera->_4e8[0], &offset);
    camera->_4bc = 0;
    camera->_001 = 1;
}

// TODO Camera command; fn_800419E4 with angles instead of an offset.
void fn_80041A88(Unk80040EA4 *camera, f32 yaw, f32 pitch, f32 distance) {
    GSvec offset;
    offset = fn_80041B58(camera, yaw, pitch, distance);
    fn_800419E4(camera, &offset);
}

// TODO Camera command; shake of the height offset _6e0.
void fn_80041AE0(Unk80040EA4 *camera, f32 arg1, s32 arg2, f32 arg3, u32 arg4) {
    camera->_1b4[0].fn_80050E7C(arg2, &camera->_6e0, arg4, 0, 0, arg1, arg3);
}

// TODO Camera command; shake of the side offset _6e4.
void fn_80041AF8(Unk80040EA4 *camera, f32 arg1, s32 arg2, f32 arg3, u32 arg4) {
    camera->_1b4[1].fn_80050E7C(arg2, &camera->_6e4, arg4, 0, 0, arg1, arg3);
}

// TODO Camera command; shake of the yaw offset _6ec.
void fn_80041B10(Unk80040EA4 *camera, f32 arg1, s32 arg2, f32 arg3, u32 arg4) {
    camera->_1b4[3].fn_80050E7C(arg2, &camera->_6ec, arg4, 0, 0, arg1, arg3);
}

// TODO Camera command; shake of the pitch offset _6f0.
void fn_80041B28(Unk80040EA4 *camera, f32 arg1, s32 arg2, f32 arg3, u32 arg4) {
    camera->_1b4[4].fn_80050E7C(arg2, &camera->_6f0, arg4, 0, 0, arg1, arg3);
}

// TODO Camera command; shake of the distance offset _6e8.
void fn_80041B40(Unk80040EA4 *camera, f32 arg1, s32 arg2, f32 arg3, u32 arg4) {
    camera->_1b4[2].fn_80050E7C(arg2, &camera->_6e8, arg4, 0, 0, arg1, arg3);
}

// TODO Offset of the eye for the commands that take angles; the distance is scaled by the size of the objects.
GSvec fn_80041B58(Unk80040EA4 *camera, f32 yawOffset, f32 pitch, f32 distance) {
    GSvec dir;
    GSquat rotation;
    dir.set(0.f, 0.f, 1.f);
    Unk80036F88 *object;
    Unk800404A8 *controller;
    f32 yaw;
    f32 height;
    if (camera->_6d0) {
        controller = &camera->_4e8[3];
    } else {
        controller = &camera->_4e8[1];
    }
    object = fn_80040B7C(controller, 0);
    if (object) {
        yaw = fn_80038A94(object).y;
    } else {
        yaw = 0.f;
    }
    if (isinf(yaw)) {
        yaw = 0.f;
    }
    if (isnan(yaw)) {
        yaw = 0.f;
    }
    while (yaw < 0.f) {
        yaw += 2.f * PI;
    }
    while (yaw > 2.f * PI) {
        yaw -= 2.f * PI;
    }
    if (yaw <= 0.4f * PI || yaw >= 1.6f * PI) {
        yawOffset = yaw - yawOffset;
    } else if (0.6f * PI <= yaw && yaw <= 1.4f * PI) {
        yawOffset = yaw + yawOffset;
    } else if (0.4f * PI < yaw && yaw < 0.6f * PI) {
        if (fn_80042590(camera)->z < 0.f) {
            yawOffset = yaw - yawOffset;
        } else {
            yawOffset = yaw + yawOffset;
        }
    } else {
        if (fn_80042590(camera)->z < 0.f) {
            yawOffset = yaw + yawOffset;
        } else {
            yawOffset = yaw - yawOffset;
        }
    }
    if (object) {
        Unk80036F88 *second = fn_80040B7C(controller, 1);
        if (second == NULL || second == object) {
            height = fn_8003A5EC(object, 1);
            if (height < 6.f) {
                height = 6.f;
            }
            height = height / tanf(17.5f * DEG_TO_RAD);
            if (fn_800396D4(object) <= 1) {
                distance *= 0.7f * height;
            } else {
                distance *= 12.f + 0.45f * height;
            }
        } else {
            f32 length;
            if (fn_800387E0(object).x < fn_800387E0(second).x) {
                length = fn_8003A5EC(object, 1);
            } else {
                length = fn_8003A5EC(second, 1);
            }
            height = length / tanf(8.75f * DEG_TO_RAD);
            distance *= 0.45f * height + 0.5f * fabsf(fn_800387E0(object).x - fn_800387E0(second).x);
        }
    } else {
        distance = 10.f * distance;
    }
    setAngles(rotation, -pitch, yawOffset, 0.f);
    GSmath::rotateVecByQuat(&dir, &rotation);
    return dir * distance;
}

// TODO Keeps the eye of the angle commands within 250 units of the origin and below 160.
void fn_80041ED4(GSvec *position, const GSvec *target) {
    GSvec point;
    GSvec direction;
    point = *position;
    point.y = 0.f;
    if (VECMag(&point) > 250.f) {
        direction = *target - point;
        direction.normalize();
        f32 along = powf(direction.dot(point), 2.f);
        f32 length = point.dot(point);
        f32 squared = powf(250.f, 2.f);
        squared += along - length;
        f32 scale = -direction.dot(point) - safe_sqrt(squared);
        point = *position;
        direction = *target - point;
        direction.normalize();
        point = point + direction * scale;
        *position = point;
    }
    point = *position;
    if (point.y > 160.f) {
        f32 scale = 160.f / point.y;
        direction = point - *target;
        f32 length = VECMag(&direction);
        direction.normalize();
        point = *target + direction * (length * scale);
        *position = point;
    }
}

// TODO Camera command.
void fn_8004215C(Unk80040EA4 *camera, f32 yaw, f32 pitch, f32 distance) {
    GSvec position;
    GSvec target;
    position = fn_80041B58(camera, yaw, pitch, distance);
    target = *fn_80042590(camera);
    position += target;
    fn_80041ED4(&position, &target);
    fn_800410AC(camera, position);
}

// TODO Camera command; a flag of the followed object replaces the height by a fixed pitch.
void fn_800421F0(Unk80040EA4 *camera, f32 yaw, f32 height, f32 distance) {
    Unk800404A8 *controller;
    Unk80036F88 *object;
    if (camera->_6d0) {
        controller = &camera->_4e8[3];
    } else {
        controller = &camera->_4e8[1];
    }
    object = fn_80040B7C(controller, 0);
    if (object && (object->_00 & 0x1000)) {
        fn_8004215C(camera, yaw, -10.f * DEG_TO_RAD, distance);
    } else {
        GSvec position;
        GSvec target;
        position = fn_80041B58(camera, yaw, 0.f, distance);
        target = *fn_80042590(camera);
        position += target;
        position.y = height;
        fn_80041ED4(&position, &target);
        fn_800410AC(camera, position);
    }
}

// TODO Camera command; fn_8004215C over time.
void fn_8004231C(Unk80040EA4 *camera, f32 yaw, f32 pitch, f32 distance, f32 duration, u32 easing) {
    GSvec position;
    GSvec target;
    position = fn_80041B58(camera, yaw, pitch, distance);
    target = *fn_80042590(camera);
    position += target;
    fn_80041ED4(&position, &target);
    fn_8004283C(camera, &position, duration, easing);
}

// TODO Camera command; fn_800421F0 over time.
void fn_800423D8(Unk80040EA4 *camera, f32 yaw, f32 height, f32 distance, f32 duration, u32 easing) {
    Unk800404A8 *controller;
    Unk80036F88 *object;
    if (camera->_6d0) {
        controller = &camera->_4e8[3];
    } else {
        controller = &camera->_4e8[1];
    }
    object = fn_80040B7C(controller, 0);
    if (object && (object->_00 & 0x1000)) {
        fn_8004231C(camera, yaw, -10.f * DEG_TO_RAD, distance, duration, easing);
    } else {
        GSvec position;
        GSvec target;
        position = fn_80041B58(camera, yaw, 0.f, distance);
        target = *fn_80042590(camera);
        position += target;
        position.y = height;
        fn_80041ED4(&position, &target);
        fn_8004283C(camera, &position, duration, easing);
    }
}

// TODO Camera command; also used by the viewports to copy the target of another camera.
void fn_80042534(Unk80040EA4 *camera, const GSvec &position) {
    fn_80040BE4(&camera->_4e8[1], &position);
    camera->_004[5].fn_80050388();
    camera->_004[6].fn_80050388();
    camera->_004[7].fn_80050388();
    camera->_6d0 &= ~3;
    camera->_001 = 1;
}

// TODO Target for fn_8003C974 and the camera command function; blended during a transition.
GSvec *fn_80042590(Unk80040EA4 *camera) {
    if (camera->_6d0) {
        return &camera->_4e8[2]._14;
    }
    return &camera->_4e8[1]._14;
}

// TODO Camera command.
void fn_800425AC(Unk80040EA4 *camera, Unk80036F88 *object, u32 kind, const GSvec *offset) {
    fn_80040AE0(&camera->_4e8[1], object, kind, offset);
    camera->_004[5].fn_80050388();
    camera->_004[6].fn_80050388();
    camera->_004[7].fn_80050388();
    camera->_001 = 1;
}

// TODO Camera command; the distance does not count the size of what the target follows.
void fn_800425FC(Unk80040EA4 *camera, f32 distance) {
    GSvec position;
    f32 size = fn_800407B0(&camera->_4e8[1]);
    camera->_6c8 = distance;
    fn_80040588(&camera->_4e8[0], 1);
    position = camera->_4e8[0]._14;
    position -= camera->_4e8[1]._14;
    position.normalize();
    position *= distance + size;
    position += camera->_4e8[1]._14;
    fn_80040BE4(&camera->_4e8[0], &position);
    camera->_001 = 1;
}

// TODO Camera command; roll in radians.
void fn_800426CC(Unk80040EA4 *camera, f32 roll) {
    camera->_6dc = roll;
    camera->_004[10].fn_80050388();
    camera->_001 = 1;
}

// TODO Camera command; the value is the result of the command.
f32 fn_80042708(Unk80040EA4 *camera) {
    return camera->_6dc;
}

// TODO Camera command; fn_800426CC over time.
void fn_80042710(Unk80040EA4 *camera, f32 roll, f32 duration, u32 easing) {
    camera->_004[10].fn_8005033C(camera->_6dc, roll, &camera->_6dc, easing, duration);
}

// TODO Camera command; the value is the result of the command.
f32 fn_8004274C(Unk80040EA4 *camera) {
    GSvec *target = fn_80042590(camera);
    return PSVECDistance(fn_80041204(camera), target);
}

// TODO Camera command; the value is the result of the command.
f32 fn_80042794(Unk80040EA4 *camera) {
    return fn_800407B0(&camera->_4e8[1]);
}

// TODO Camera command; fn_800425FC over time.
void fn_8004279C(Unk80040EA4 *camera, f32 distance, f32 duration, u32 easing) {
    f32 size;
    camera->_4bc &= ~0x20;
    size = fn_80042794(camera);
    fn_800425FC(camera, fn_8004274C(camera) - size);
    camera->_004[1].fn_8005033C(camera->_6c8, distance, &camera->_6c8, easing, duration);
}

// TODO Camera command; fn_800410AC over time.
void fn_8004283C(Unk80040EA4 *camera, const GSvec *position, f32 duration, u32 easing) {
    f32 startY;
    f32 endY;
    fn_80040BA4(&camera->_4e8[0], 0);
    camera->_4bc = 0;
    if (position->y < camera->_6f4 && camera->_6f8) {
        endY = camera->_6f4;
    } else {
        endY = position->y;
    }
    if (camera->_4e8[0]._14.y < camera->_6f4 && camera->_6f8) {
        startY = camera->_6f4;
    } else {
        startY = camera->_4e8[0]._14.y;
    }
    camera->_004[2].fn_8005033C(camera->_4e8[0]._14.x, position->x, &camera->_4e8[0]._14.x, easing, duration);
    camera->_004[3].fn_8005033C(startY, endY, &camera->_4e8[0]._14.y, easing, duration);
    camera->_004[4].fn_8005033C(camera->_4e8[0]._14.z, position->z, &camera->_4e8[0]._14.z, easing, duration);
}

// TODO Lets the yaw tweens take the short way; the camera is not used.
f32 fn_80042950(Unk80040EA4 *camera, f32 angle, f32 reference) {
    f32 turn = 2.f * PI;
    s32 turns = (s32)(reference / turn);
    f32 high;
    f32 low;
    if (reference < 0.f) {
        high = (f32)turns * turn;
        low = (f32)(turns - 1) * turn;
    } else {
        low = (f32)turns * turn;
        high = (f32)(turns + 1) * turn;
    }
    while (angle < low) {
        angle += turn;
    }
    while (angle > high) {
        angle -= turn;
    }
    return angle;
}

// TODO Camera command.
void fn_80042A0C(Unk80040EA4 *camera, f32 height, f32 duration, u32 easing) {
    fn_80040BA4(&camera->_4e8[0], 0);
    camera->_4bc &= ~0x8;
    camera->_004[3].fn_8005033C(camera->_4e8[0]._14.y, height, &camera->_4e8[0]._14.y, easing, duration);
}

// TODO Camera command; the yaw starts from the real direction, not relative to the target. arg4 is not read.
void fn_80042A84(Unk80040EA4 *camera, f32 yaw, f32 duration, u32 easing, u32 arg4) {
    GSvec offset;
    f32 startYaw;
    offset = camera->_4e8[0]._14;
    offset -= camera->_4e8[1]._14;
    startYaw = atan2f(offset.x, offset.z);
    camera->_4bc &= ~0x10;
    camera->_004[8].fn_8005033C(startYaw, yaw, &camera->_4d8, easing, duration);
}

// TODO Camera command; the yaw is relative to fn_80040C38. arg5 is not read.
void fn_80042B34(Unk80040EA4 *camera, f32 yaw, f32 pitch, f32 duration, u32 easing, u32 arg5) {
    GSvec offset;
    f32 startYaw;
    f32 startPitch;
    f32 angle;
    offset = camera->_4e8[0]._14;
    offset -= camera->_4e8[1]._14;
    if (camera->_6d0 & 2) {
        startYaw = atan2f(offset.x, offset.z) - fn_80040C38(&camera->_4e8[3]);
    } else {
        startYaw = atan2f(offset.x, offset.z) - fn_80040C38(&camera->_4e8[1]);
    }
    startYaw = fn_80042950(camera, startYaw, yaw);
    angle = offset.y / VECMag(&offset);
    if (angle >= 1.f) {
        angle = 90.f * DEG_TO_RAD;
    } else if (angle <= -1.f) {
        angle = 270.f * DEG_TO_RAD;
    } else {
        angle = asinf(angle);
    }
    startPitch = angle;
    camera->_4bc &= ~0x18;
    camera->_004[8].fn_8005033C(startYaw, yaw, &camera->_4d8, easing, duration);
    camera->_004[9].fn_8005033C(startPitch, pitch, &camera->_4dc, easing, duration);
}

// TODO Camera command; the yaw part of fn_80042B34. arg4 is not read.
void fn_80042CB0(Unk80040EA4 *camera, f32 yaw, f32 duration, u32 easing, u32 arg4) {
    GSvec offset;
    f32 startYaw;
    offset = camera->_4e8[0]._14;
    offset -= camera->_4e8[1]._14;
    if (camera->_6d0 & 2) {
        startYaw = atan2f(offset.x, offset.z) - fn_80040C38(&camera->_4e8[3]);
    } else {
        startYaw = atan2f(offset.x, offset.z) - fn_80040C38(&camera->_4e8[1]);
    }
    startYaw = fn_80042950(camera, startYaw, yaw);
    camera->_4bc &= ~0x10;
    camera->_004[8].fn_8005033C(startYaw, yaw, &camera->_4d8, easing, duration);
}

// TODO Camera command; the pitch part of fn_80042B34. arg4 is not read.
void fn_80042DC0(Unk80040EA4 *camera, f32 pitch, f32 duration, u32 easing, u32 arg4) {
    GSvec offset;
    f32 startPitch;
    f32 angle;
    offset = camera->_4e8[0]._14;
    offset -= camera->_4e8[1]._14;
    angle = offset.y / VECMag(&offset);
    if (angle >= 1.f) {
        angle = 90.f * DEG_TO_RAD;
    } else if (angle <= -1.f) {
        angle = 270.f * DEG_TO_RAD;
    } else {
        angle = asinf(angle);
    }
    startPitch = angle;
    camera->_4bc &= ~0x8;
    camera->_004[9].fn_8005033C(startPitch, pitch, &camera->_4dc, easing, duration);
}

// TODO Camera command; fn_80042534 over time.
void fn_80042EA8(Unk80040EA4 *camera, const GSvec *position, f32 duration, u32 easing) {
    GSvec *target = &camera->_4e8[1]._14;
    fn_80040BA4(&camera->_4e8[1], 0);
    camera->_004[5].fn_8005033C(target->x, position->x, &target->x, easing, duration);
    camera->_004[6].fn_8005033C(target->y, position->y, &target->y, easing, duration);
    camera->_004[7].fn_8005033C(target->z, position->z, &target->z, easing, duration);
}

// TODO Camera command; the height part of fn_80042EA8.
void fn_80042F60(Unk80040EA4 *camera, f32 height, f32 duration, u32 easing) {
    fn_80040BA4(&camera->_4e8[1], 0);
    camera->_004[6].fn_8005033C(camera->_4e8[1]._14.y, height, &camera->_4e8[1]._14.y, easing, duration);
}

// TODO Camera command; the target goes to one object.
void fn_80042FCC(Unk80040EA4 *camera, Unk80036F88 *object, u32 kind, f32 radius, f32 duration, GSvec *offset) {
    if (duration <= EPSILON) {
        fn_80040B38(&camera->_4e8[1], object, kind, NULL, 0, radius, offset);
        camera->_6d0 &= ~3;
    } else {
        GSvec start;
        if (camera->_6d0) {
            camera->_4e8[1] = camera->_4e8[2];
        } else {
            camera->_4e8[2] = camera->_4e8[1];
        }
        fn_80040B38(&camera->_4e8[3], object, kind, NULL, 0, radius, offset);
        camera->_6d0 |= 1;
        camera->_6d4 = duration;
        camera->_6d8 = 0.f;
        start = camera->_4e8[1]._14;
        fn_80040928(&camera->_4e8[3], &start);
    }
    camera->_002 = 1;
    if (camera->_4bc & 1) {
        camera->_4bc |= 4;
    }
    camera->_004[5].fn_80050388();
    camera->_004[6].fn_80050388();
    camera->_004[7].fn_80050388();
    camera->_001 = 1;
}

// TODO Camera command; the target goes between two objects.
void fn_80043310(Unk80040EA4 *camera,
                 Unk80036F88 *object,
                 u32 kind,
                 Unk80036F88 *object2,
                 u32 kind2,
                 f32 radius,
                 f32 duration,
                 GSvec *offset) {
    if (duration <= EPSILON) {
        fn_80040B38(&camera->_4e8[1], object, kind, object2, kind2, radius, offset);
        camera->_6d0 &= ~3;
    } else {
        GSvec start;
        if (camera->_6d0) {
            camera->_4e8[1] = camera->_4e8[2];
        } else {
            camera->_4e8[2] = camera->_4e8[1];
        }
        fn_80040B38(&camera->_4e8[3], object, kind, object2, kind2, radius, offset);
        camera->_6d0 |= 1;
        camera->_6d4 = duration;
        camera->_6d8 = 0.f;
        start = camera->_4e8[1]._14;
        fn_80040928(&camera->_4e8[3], &start);
    }
    camera->_002 = 1;
    if (camera->_4bc & 1) {
        camera->_4bc |= 4;
    }
    camera->_004[5].fn_80050388();
    camera->_004[6].fn_80050388();
    camera->_004[7].fn_80050388();
    camera->_001 = 1;
}

// TODO Camera command; fn_80042FCC, but the yaw reference changes at once.
void fn_8004363C(Unk80040EA4 *camera, Unk80036F88 *object, u32 kind, f32 radius, f32 duration, GSvec *offset) {
    if (duration <= EPSILON) {
        fn_80040B38(&camera->_4e8[1], object, kind, NULL, 0, radius, offset);
        camera->_6d0 &= ~3;
    } else {
        GSvec start;
        if (camera->_6d0) {
            camera->_4e8[1] = camera->_4e8[2];
        } else {
            camera->_4e8[2] = camera->_4e8[1];
        }
        fn_80040B38(&camera->_4e8[3], object, kind, NULL, 0, radius, offset);
        camera->_6d0 |= 2;
        camera->_6d4 = duration;
        camera->_6d8 = 0.f;
        start = camera->_4e8[1]._14;
        fn_80040928(&camera->_4e8[3], &start);
        fn_80040950(&camera->_4e8[3]);
    }
    camera->_002 = 1;
    if (camera->_4bc & 1) {
        camera->_4bc |= 4;
    }
    camera->_004[5].fn_80050388();
    camera->_004[6].fn_80050388();
    camera->_004[7].fn_80050388();
    camera->_001 = 1;
}

// TODO Camera command; undoes fn_80042FCC, fn_80043310 and fn_8004363C.
void fn_80043988(Unk80040EA4 *camera) {
    GSvec zero;
    zero.x = 0.f;
    zero.y = 0.f;
    zero.z = 0.f;
    fn_80040BA4(&camera->_4e8[1], 0);
    fn_80040B38(&camera->_4e8[1], NULL, 0, NULL, 0, 0.f, &zero);
}

// TODO Distance at which an object fills the field of view; mode 3 keeps the current one.
f32 fn_800439EC(Unk80040EA4 *camera, Unk80036F88 *object, s32 mode) {
    f32 size;
    f32 halfFov;
    f32 rest;
    f32 sine;
    if (object == NULL) {
        return camera->_6c8;
    }
    switch (mode) {
        case 0: size = fn_8003A5EC(object, 0); break;
        case 1: size = fn_8003A5EC(object, 1); break;
        case 2: size = 1.8f * fn_8003A5EC(object, 1); break;
        case 3: return camera->_6c8;
    }
    if (size <= EPSILON) {
        size = 0.01f;
    }
    halfFov = camera->_4e0;
    halfFov = DEG_TO_RAD * (0.5f * halfFov);
    rest = (90.f * DEG_TO_RAD) - halfFov;
    sine = sinf(halfFov);
    return size * sinf(rest) / sine;
}

// TODO Pitch of each pitch mode of fn_8004173C; the camera is not used.
f32 fn_80043B10(Unk80040EA4 *camera, s32 mode) {
    switch (mode) {
        case 0: return -6.f * DEG_TO_RAD;
        case 1: return 0.f;
        case 2: return 20.f * DEG_TO_RAD;
        case 3: return 50.f * DEG_TO_RAD;
    }
    return 0.f;
}

// TODO Camera command; no other code of the unit reads _4e4.
void fn_80043B60(Unk80040EA4 *camera, f32 value) {
    camera->_4e4 = value;
}

// TODO Per-frame update, from fn_800403B0; ends by writing the scene camera.
void fn_80043B68(Unk80040EA4 *camera, f32 deltaTime) {
    Unk800404A8 blended;
    GSvec position;
    GSvec off;
    GSvec forward;
    GSvec sideways;
    GSvec up;
    GSquat rotation;
    Unk800404A8 *target;
    s32 i;
    fn_800404A8(&blended, camera);
    if (!camera->_000) {
        return;
    }
    fn_80040580(&camera->_4e8[1]);
    if (camera->_6d0) {
        fn_80040580(&camera->_4e8[3]);
        camera->_6d8 += deltaTime;
        if (camera->_6d8 >= camera->_6d4) {
            camera->_6d8 = camera->_6d4;
            camera->_6d0 = 0;
        }
        fn_80040CAC(&blended, &camera->_4e8[1], &camera->_4e8[3], camera->_6d8 / camera->_6d4);
        if (camera->_6d0 == 0) {
            camera->_4e8[1] = camera->_4e8[3];
        }
        camera->_4e8[2] = blended;
        target = &blended;
    } else {
        target = &camera->_4e8[1];
    }
    fn_80040580(&camera->_4e8[0]);
    for (i = 0; i < 12; i++) {
        camera->_004[i].fn_80050394(deltaTime);
    }
    for (i = 0; i < 5; i++) {
        camera->_1b4[i].fn_80050394(deltaTime);
    }
    if (camera->_004[8]._00 || camera->_004[9]._00 || camera->_4bc) {
        fn_80041228(camera, target);
        GSvec *eye = &camera->_4e8[0]._14;
        position = *eye;
        if (camera->_4bc) {
            if (!(camera->_4bc & 4)) {
                if (PSVECDistance(&position, eye) > camera->_4d0) {
                    fn_800400E8(&position, &camera->_4e8[0]._14, &position, camera->_4cc);
                } else {
                    position = camera->_4e8[0]._14;
                }
            }
            fn_80040BE4(&camera->_4e8[0], &position);
            camera->_4bc &= ~6;
        } else {
            fn_80040BE4(&camera->_4e8[0], &position);
        }
    } else if (camera->_004[1]._00) {
        fn_800425FC(camera, camera->_6c8 + camera->_6e8);
    }
    if (!camera->_6cc) {
        return;
    }
    forward = target->_14 - camera->_4e8[0]._14;
    if (!forward.isZero()) {
        forward.normalize();
    } else {
        forward.set(0.f, 0.f, 1.f);
    }
    sideways = forward.cross(&GSmath::sYAxis);
    sideways.y = 0.f;
    if (!sideways.isZero()) {
        sideways.normalize();
        off = sideways * camera->_6e4;
        off.y = camera->_6e0;
    } else {
        off.set(0.f, 0.f, 0.f);
    }
    up = GSmath::sYAxis;
    GSvec side = up.cross(&forward);
    if (side.isZero()) {
        up = GSmath::sXAxis;
    }
    rotation.setRotAxisRad(forward, camera->_6dc);
    up = rotateVec(up, rotation);
    GSvec raised;
    GSvec finalEye;
    GSvec finalTarget;
    if (camera->_6f8) {
        raised = camera->_4e8[0]._14;
        if (raised.y < camera->_6f4) {
            raised.y = camera->_6f4;
            fn_80040BE4(&camera->_4e8[0], &raised);
        }
    }
    finalEye = camera->_4e8[0]._14 + off;
    finalTarget = target->_14;
    if (isnan(finalEye.x) || isinf(finalEye.x) || isnan(finalEye.y) || isinf(finalEye.y) || isnan(finalEye.z) ||
        isinf(finalEye.z) || isnan(finalTarget.x) || isinf(finalTarget.x) || isnan(finalTarget.y) ||
        isinf(finalTarget.y) || isnan(finalTarget.z) || isinf(finalTarget.z) || isnan(up.x) || isinf(up.x) ||
        isnan(up.y) || isinf(up.y) || isnan(up.z) || isinf(up.z)) {
        finalEye.x = -50.f;
        finalEye.y = 5.f;
        finalEye.z = 0.f;
        finalTarget.x = 0.f;
        finalTarget.y = 5.f;
        finalTarget.z = 0.f;
        up.x = 0.f;
        up.y = 1.f;
        up.z = 0.f;
    }
    if (isnan(camera->_4e0) || isinf(camera->_4e0)) {
        camera->_4e0 = 35.f;
    }
    camera->_6cc->setLookAt(finalEye, up, finalTarget);
    setFovY(camera->_6cc, camera->_4e0);
}

// TODO Called for each camera by fn_80040434.
void fn_8004449C(Unk80040EA4 *camera) {}

// TODO Camera command; one bit per running tween of _004, the result of the command.
u32 fn_800444A0(Unk80040EA4 *camera) {
    u32 mask = 0;
    s32 i;
    for (i = 0; i < 12; i++) {
        if (camera->_004[i]._00) {
            mask |= 1 << i;
        }
    }
    return mask;
}

// TODO Camera command, also used by fn_80040960; FALSE when the point is behind the camera.
BOOL fn_80044554(Unk80040EA4 *camera, const GSvec *point, GSvec *out) {
    Unk80044554 viewport;
    if (camera->_6cc == NULL) {
        return FALSE;
    }
    Unk80033090 *manager = fn_80033088();
    if (manager == NULL) {
        return FALSE;
    }
    s32 index = fn_80033B98(manager, camera->_4b4);
    if ((u16)index != 0xffff) {
        Unk80242A00 *target = (Unk80242A00 *)GSrenderTarget::findTarget(2);
        if (target->_20 == 1) {
            target->fn_80242B88(index, &viewport._00, &viewport._04, &viewport._08, &viewport._0c);
        }
    }
    viewport._00 = 0.f;
    viewport._04 = 0.f;
    viewport._08 = getScreenWidth();
    viewport._0c = getScreenHeight();
    viewport._10 = 0.f;
    viewport._14 = 1.f;
    GScamera *sceneCamera = camera->_6cc;
    f32 *projection = sceneCamera->_14c;
    GSmtx *view = &sceneCamera->_1d4;
    GSvec direction;
    GSvec toCamera;
    GSvec position;
    position = sceneCamera->_204.getTrans();
    direction = sceneCamera->_204.getColumn(2);
    f32 limit = -sceneCamera->_14c[6];
    toCamera = position - *point;
    if (direction.dot(toCamera) <= limit) {
        out->x = 0.5f * (viewport._08 - viewport._00);
        out->y = 0.5f * (viewport._0c - viewport._04);
        out->z = -1.f;
        return FALSE;
    }
    GXProject(point->x, point->y, point->z, *view, projection, &viewport._00, &out->x, &out->y, &out->z);
    return TRUE;
}

// TODO From fn_800401FC; controller 2 is only a blend and is left out.
void fn_80044770(Unk80040EA4 *camera, Unk80036F88 *object) {
    fn_80040E48(&camera->_4e8[0], object);
    fn_80040E48(&camera->_4e8[1], object);
    fn_80040E48(&camera->_4e8[3], object);
}
