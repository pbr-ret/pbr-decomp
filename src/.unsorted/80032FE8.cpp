#include ".unsorted/80032FE8.hpp"

#include ".unsorted/80036F88.hpp"
#include "gs/GSmath.hpp"
#include "gs/GSmem.hpp"
#include "gs/GSobject.hpp"
#include "gs/GSrender.hpp"
#include "gs/scene/GScamera.hpp"

#include <math.h>
#include <revolution/gx/GXTransform.h>

#include "common.hpp"

// TODO Defined by gs units that have no header for them yet.
extern "C" {
f32 *fn_802352BC(GSrender *render);
void fn_8023EB58(void *arg0, void (*arg1)(), void (*arg2)(), s32 arg3, s32 arg4);
}

f32 fn_8000739C();

extern void *lbl_8063F778;
extern GScamera *lbl_80496754[3];

/* 0x8063EA58 */ Unk80033090 *lbl_8063EA58;

// Below, a script command is a function that fn_8002ABE8 calls for one of its command numbers,
// with arguments read from an array of type and value pairs.

static inline void clamp01(f32 &value) {
    if (value < 0.f) {
        value = 0.f;
    }
    if (value >= 1.f) {
        value = 1.f;
    }
}

static inline void setCameraView(GScamera *camera, const GSvec &eye) {
    GSvec target(0.f, 5.f, 0.f);
    GSvec scale(1.f, 1.f, -1.f);
    camera->setLookAt(GSvec(eye.x * scale.x, eye.y * scale.y, eye.z * scale.z), GSmath::sYAxis, target);
}

// TODO Name; makes the camera a perspective one, inlined twice in the constructor of Unk80033090
static inline void fn_80033090Inline(GScamera *camera) {
    camera->_104 = (camera->_104 & ~CAMERA_PROJECTION_MASK) | GS_CAMERA_PERSPECTIVE;
    camera->_104 |= CAMERA_FLAG_PROJECTION_DIRTY;
}

// TODO Per-frame callback registered by fn_80033020; updates the viewport manager.
void fn_80032FE8() {
    if (lbl_8063EA58 != NULL) {
        f32 t = fn_8000739C();
        fn_800334A0(lbl_8063EA58, t);
    }
}

// TODO Second callback registered by fn_80033020.
void fn_8003301C() {}

// TODO Called once by fn_800477E8; replaces the previous viewport manager.
void fn_80033020() {
    if (lbl_8063EA58 != NULL) {
        delete lbl_8063EA58;
    }
    lbl_8063EA58 = new Unk80033090();
    fn_8023EB58(lbl_8063F778, fn_80032FE8, fn_8003301C, 3, 0xc);
    fn_80034918();
}

// TODO Accessor of the viewport manager for the other units.
Unk80033090 *fn_80033088() {
    return lbl_8063EA58;
}

// TODO Name; the viewport manager, two viewports with one scene camera each.
Unk80033090::Unk80033090() {
    GSvec eye(2.f, 5.f, 20.f);
    _1a5 = 0;
    Unk80040274 *cameras = fn_800401F4();
    if (cameras == NULL) {
        return;
    }
    // Unused, but .sdata2 has 35.f before 1.28f, so the original read or declared it before the aspect.
    f32 fovY = 35.f;
    f32 aspect = 1.28f;
    GScamera *camera = lbl_80496754[1];
    if ((camera->_104 & CAMERA_PROJECTION_MASK) == GS_CAMERA_PERSPECTIVE) {
        aspect = camera->_16c;
        camera->_168 = 35.f;
        camera->_17c = 0.1f;
        camera->_180 = 100000.f;
        fn_80033090Inline(camera);
    }
    setCameraView(camera, eye);
    _000[0]._04 = camera;
    fn_80034918();
    fn_800353FC(&_000[0], fn_800402D4(cameras));
    _000[0]._01 = true;
    fn_80034918();
    GScamera *second = new GScamera();
    second->_168 = 35.f;
    second->_16c = aspect;
    second->_17c = 0.1f;
    second->_180 = 100000.f;
    fn_80033090Inline(second);
    setCameraView(second, eye);
    _000[1]._04 = second;
    fn_80034918();
    fn_800353FC(&_000[1], fn_800402D4(cameras));
    _000[1]._01 = false;
    fn_80034918();
    Unk80035380 *viewport = _000;
    for (s32 i = 0; i < 2; i++, viewport++) {
        fn_800354FC(viewport, 0.f, 0.f, 1.f, 1.f);
    }
    fn_800348BC(this, 0);
    _168 = 0;
    _16c = 0.1f;
    _170 = 0;
    _174 = 0.1f;
    _171 = 0;
    _178 = 0;
    _17c = 25;
    _180.x = 0.f;
    _180.y = 0.f;
    _188 = 0;
    _18c = 1.f;
    _190 = 0;
    _194 = 30;
    _198.x = 0.f;
    _198.y = 0.f;
    _1d0 = 0.f;
    _1d4 = 0.f;
    _1dc = GScolor<u8>(0xFF, 0xFF, 0xFF, 0xFF);
    _1e4 = 1;
    _1e0 = 0;
    _1e8 = 0.f;
    _1ec = 0.f;
    _1f0 = 0.f;
    _1f4 = 1.f;
    _1f8 = 1.f;
    _1fc = 1.f;
}

// TODO Enables the per-frame update; called by fn_80047820.
void fn_80033488(Unk80033090 *manager) {
    manager->_1a5 = 1;
}

// TODO Disables the per-frame update; called by fn_80047860.
void fn_80033494(Unk80033090 *manager) {
    manager->_1a5 = 0;
}

// TODO Per-frame update of the viewport manager; render target 2 receives the screen layout.
void fn_800334A0(Unk80033090 *manager, f32 deltaTime) {
    if (manager->_1a5 == 0) {
        return;
    }
    if (manager->_188 != 0) {
        GScamera *camera = fn_80035970(&manager->_000[0]);
        GSvec target = camera->_1c4;
        if (camera->_104 & CAMERA_FLAG_40) {
            target -= camera->_1ac;
            target *= camera->_184 / VECMag(&target);
            target += camera->_1ac;
        }
        f32 sx;
        f32 sy;
        f32 sz;
        f32 *viewport = fn_802352BC(GSrender::sInstance);
        GXProject(target.x, target.y, target.z, camera->_1d4, camera->_14c, viewport, &sx, &sy, &sz);
        lbl_8063F410->_444 = sz > 0.f ? sz : -sz;
    }
    s32 changed = 0;
    for (s32 i = 0; i < 6; i++) {
        if (manager->_2c4[i].fn_80050394(deltaTime)) {
            changed = 1;
        }
    }
    if (manager->_204.fn_80050394(deltaTime)) {
        changed = 1;
    }
    if (manager->_264.fn_80050394(deltaTime)) {
        changed = 1;
    }
    if (manager->_39c.fn_80050394(deltaTime)) {
        changed = 1;
    }
    if (manager->_45c.fn_80050394(deltaTime)) {
        changed = 1;
    }
    if (manager->_51c.fn_80050394(deltaTime)) {
        changed = 1;
    }
    if (manager->_690.fn_80050394(deltaTime)) {
        changed = 1;
    }
    if (changed) {
        switch ((u32)manager->_200) {
            case 4: fn_800340D0(manager, manager->_1b8, manager->_1bc, manager->_1c0, manager->_1c4); break;
            case 2: fn_80034170(manager, manager->_1cc); break;
            case 3: fn_80034280(manager, manager->_1c8); break;
            case 5: fn_80034918(); break;
            case 6: fn_80034918(); break;
            case 7: fn_80034918(); break;
            case 0:
            case 1: break;
        }
    }
    fn_80035828(&manager->_000[0], deltaTime);
    fn_80035828(&manager->_000[1], deltaTime);
    if (manager->_5dc.fn_80050394(deltaTime)) {
        lbl_8063F410->_450 = manager->_16c;
    }
    if (manager->_600.fn_80050394(deltaTime)) {
        manager->_194 = (s32)manager->_1d8;
        fn_80035228(manager);
    }
    s32 changed2 = 0;
    if (manager->_648.fn_80050394(deltaTime)) {
        changed2 = 1;
    }
    if (manager->_66c.fn_80050394(deltaTime)) {
        changed2 = 1;
    }
    if (manager->_624.fn_80050394(deltaTime)) {
        changed2 = 1;
    }
    if (changed2) {
        fn_80034F48(manager);
    }
    if (manager->_1a4 == 0) {
        return;
    }
    if (((manager->_000[0]._01 ? 1 : 0) | (manager->_000[1]._01 ? 2 : 0)) == 0) {
        return;
    }
    Unk80242A00 *target = (Unk80242A00 *)GSrenderTarget::findTarget(2);
    if (target == NULL) {
        return;
    }
    switch (manager->_1a0) {
        case 0: {
            GScamera *camera = fn_80035970(&manager->_000[0]);
            target->_20 = 0;
            target->_c = (u32)camera;
            break;
        }
        case 1:
        case 2:
        case 3:
            target->fn_80242A00(1);
            target->_24 = fn_80035970(&manager->_000[0]);
            target->_39 = 1;
            target->_64 = fn_80035970(&manager->_000[1]);
            target->_79 = 0;
            {
                f32 h = manager->_000[0]._0c._0[3] - manager->_000[0]._0c._0[1];
                f32 w = manager->_000[0]._0c._0[2] - manager->_000[0]._0c._0[0];
                target->fn_80242A3C(0, 1, 1, manager->_000[0]._0c._0[0], manager->_000[0]._0c._0[1], w, h);
            }
            {
                f32 h = manager->_000[1]._0c._0[3] - manager->_000[1]._0c._0[1];
                f32 w = manager->_000[1]._0c._0[2] - manager->_000[1]._0c._0[0];
                target->fn_80242A3C(1, 0, 1, manager->_000[1]._0c._0[0], manager->_000[1]._0c._0[1], w, h);
            }
            break;
        case 4:
            if (target->fn_80242A00(2) == 0) {
                break;
            }
            target->_24 = fn_80035970(&manager->_000[0]);
            target->_39 = 0;
            target->_64 = fn_80035970(&manager->_000[1]);
            target->_79 = 0;
            target->fn_80242CD0(&manager->_1a8, &manager->_1b0);
            break;
        case 5:
            if (manager->_1e0 == 0) {
                break;
            }
            target->fn_80242A00(3);
            target->_24 = fn_80035970(&manager->_000[0]);
            target->_39 = 0;
            target->_64 = fn_80035970(&manager->_000[1]);
            target->_79 = 0;
            target->_a8 = manager->_1e0;
            target->_c4.r = manager->_1dc.r;
            target->_c4.g = manager->_1dc.g;
            target->_c4.b = manager->_1dc.b;
            target->_c4.a = manager->_1dc.a;
            target->_ac = manager->_1e8;
            target->_b0 = manager->_1ec;
            target->_b4 = manager->_1f0;
            target->_b8 = manager->_1f4;
            target->_bc = manager->_1f8;
            break;
        case 6:
            target->fn_80242A00(4);
            switch (manager->_1e4) {
                case 0: target->_c8 = 0; break;
                case 1: target->fn_80243538(0xc, 0.75f, 0.5f, 0.1f, 0.9f, 0.1f); break;
            }
            target->_24 = fn_80035970(&manager->_000[0]);
            target->_39 = 0;
            target->_64 = fn_80035970(&manager->_000[1]);
            target->_79 = 0;
            target->_c4.r = manager->_1dc.r;
            target->_c4.g = manager->_1dc.g;
            target->_c4.b = manager->_1dc.b;
            target->_c4.a = manager->_1dc.a;
            target->_ac = manager->_1e8;
            target->_b0 = manager->_1ec;
            target->_b4 = manager->_1f0;
            target->_b8 = manager->_1f4;
            target->_bc = manager->_1f8;
            break;
        case 7:
            target->fn_80242A00(5);
            target->_24 = fn_80035970(&manager->_000[0]);
            target->_39 = 0;
            target->_64 = fn_80035970(&manager->_000[1]);
            target->_79 = 0;
            target->_c4.r = manager->_1dc.r;
            target->_c4.g = manager->_1dc.g;
            target->_c4.b = manager->_1dc.b;
            target->_c4.a = manager->_1dc.a;
            target->_ac = manager->_1e8;
            target->_b0 = manager->_1ec;
            target->_b4 = manager->_1f0;
            target->_c0 = manager->_1fc;
            break;
    }
    manager->_1a4 = 0;
}

// TODO Viewport accessor for the script commands and the camera code.
Unk80035380 *fn_80033B7C(Unk80033090 *manager, u16 index) {
    if (index >= 2) {
        return NULL;
    }
    return &manager->_000[index];
}

// TODO Viewport that shows a battle camera, 0xFFFF for none; used by fn_80044554.
s32 fn_80033B98(Unk80033090 *manager, u32 id) {
    for (u32 i = 0; i < 2; i++) {
        if (id == fn_800353F4(&manager->_000[(u16)i])) {
            return i;
        }
    }
    return 0xFFFF;
}

// TODO Script command; exchanges the screen rectangles, not the cameras.
void fn_80033C0C(Unk80033090 *manager) {
    Unk800354D8 rect = manager->_000[0]._0c;
    fn_800354D8(&manager->_000[0], &manager->_000[1]._0c);
    fn_800354D8(&manager->_000[1], &rect);
    fn_80034918();
}

// TODO Script command; also used when a split leaves only the second viewport visible.
void fn_80033C6C(Unk80033090 *manager) {
    Unk80035380 viewport;
    viewport = manager->_000[0];
    manager->_000[0] = manager->_000[1];
    manager->_000[1] = viewport;
    fn_80034918();
}

// TODO Window over the full screen, in pixels (layout 4).
void fn_800340D0(Unk80033090 *manager, f32 x0, f32 y0, f32 x1, f32 y1) {
    f32 w = GSrender::sInstance->mRenderMode.fbWidth;
    f32 h = GSrender::sInstance->mRenderMode.efbHeight;
    f32 a = x0 / w;
    manager->_1a8.x = a;
    f32 c = x1 / w;
    manager->_1b0.x = c;
    f32 b = y0 / h;
    manager->_1a8.y = b;
    f32 d = y1 / h;
    manager->_1b0.y = d;
    if (a == c || b == d) {
        return;
    }
    manager->_1b8 = x0;
    manager->_1bc = y0;
    manager->_1c0 = x1;
    manager->_1c4 = y1;
    fn_800348BC(manager, 4);
    fn_80034918();
}

// TODO Horizontal split, height in pixels (layout 2).
void fn_80034170(Unk80033090 *manager, f32 y) {
    f32 w = GSrender::sInstance->mRenderMode.fbWidth;
    f32 h = GSrender::sInstance->mRenderMode.efbHeight;
    if (y <= 0.f) {
        fn_800348BC(manager, 0);
        fn_80033C6C(manager);
    } else if (y >= h) {
        fn_800348BC(manager, 0);
    } else {
        fn_800354FC(&manager->_000[0], 0.f, 0.f, w, y + manager->_1d4);
        fn_800354FC(&manager->_000[1], 0.f, y + manager->_1d4, w, h);
        manager->_1cc = y;
        fn_800348BC(manager, 2);
        fn_80034918();
    }
}

// TODO Vertical split, width in pixels (layout 3).
void fn_80034280(Unk80033090 *manager, f32 x) {
    f32 w = GSrender::sInstance->mRenderMode.fbWidth;
    f32 h = GSrender::sInstance->mRenderMode.efbHeight;
    if (x <= 0.f) {
        fn_800348BC(manager, 0);
        fn_80033C6C(manager);
    } else if (x >= w) {
        fn_800348BC(manager, 0);
    } else {
        fn_800354FC(&manager->_000[0], 0.f, 0.f, x + manager->_1d0, h);
        fn_800354FC(&manager->_000[1], x + manager->_1d0, 0.f, w, h);
        manager->_1c8 = x;
        fn_800348BC(manager, 3);
        fn_80034918();
    }
}

// TODO Script command; animated form of fn_800340D0.
void fn_80034390(Unk80033090 *manager, f32 x0, f32 y0, f32 x1, f32 y1, f32 duration, u32 easing) {
    if (0.f == duration) {
        fn_800340D0(manager, x0, y0, x1, y1);
    } else if (manager->_1a0 == 4) {
        fn_800349B4(manager);
        manager->_2c4[0].fn_8005033C(manager->_1b8, x0, &manager->_1b8, easing, duration);
        manager->_2c4[1].fn_8005033C(manager->_1bc, y0, &manager->_1bc, easing, duration);
        manager->_2c4[2].fn_8005033C(manager->_1c0, x1, &manager->_1c0, easing, duration);
        manager->_2c4[3].fn_8005033C(manager->_1c4, y1, &manager->_1c4, easing, duration);
        manager->_200 = 4;
    }
}

// TODO Script command; animated form of fn_80034170.
void fn_80034494(Unk80033090 *manager, f32 y, f32 duration, u32 easing) {
    if (0.f == duration) {
        fn_80034170(manager, y);
    } else if (manager->_1a0 == 2) {
        fn_800349B4(manager);
        manager->_2c4[0].fn_8005033C(manager->_1cc, y, &manager->_1cc, easing, duration);
        manager->_200 = 2;
    }
}

// TODO Script command; animated form of fn_80034280.
void fn_8003452C(Unk80033090 *manager, f32 x, f32 duration, u32 easing) {
    if (0.f == duration) {
        fn_80034280(manager, x);
    } else if (manager->_1a0 == 3) {
        fn_800349B4(manager);
        manager->_2c4[0].fn_8005033C(manager->_1c8, x, &manager->_1c8, easing, duration);
        manager->_200 = 3;
    }
}

// TODO Script command; shakes the horizontal split.
void fn_800345C4(Unk80033090 *manager, s32 arg1, u32 arg2, f32 arg3, f32 arg4) {
    if (arg4 <= 0.f) {
        manager->_1d4 = 0.f;
    } else if (manager->_1a0 == 2) {
        manager->_264.fn_80050E7C(arg1, &manager->_1d4, arg2, 0, 0, arg3, arg4);
        manager->_200 = 2;
    }
}

// TODO Script command; shakes the vertical split.
void fn_80034630(Unk80033090 *manager, s32 arg1, u32 arg2, f32 arg3, f32 arg4) {
    if (arg4 <= 0.f) {
        manager->_1d0 = 0.f;
    } else if (manager->_1a0 == 3) {
        manager->_204.fn_80050E7C(arg1, &manager->_1d0, arg2, 0, 0, arg3, arg4);
        manager->_200 = 3;
    }
}

// TODO Script command; springs the horizontal split. fn_800347BC has no PAL case.
void fn_8003469C(Unk80033090 *manager, s32 arg1, u32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7) {
    if (0.f == arg6 || 0.f == arg7) {
        return;
    }
    if (manager->_1a0 != 2) {
        return;
    }
    fn_800349B4(manager);
    if (GSrender::sInstance->mVideoFmt == VID_FMT_PAL && 4.f == arg5) {
        arg5 = 0.1f;
    }
    manager->_45c.fn_80051134(arg1, &manager->_1cc, arg2, 1, arg3, arg6, arg7, arg5, arg4);
    manager->_200 = 2;
}

// TODO Script command; springs the vertical split.
void fn_800347BC(Unk80033090 *manager, s32 arg1, u32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7) {
    if (0.f == arg6 || 0.f == arg7) {
        return;
    }
    if (manager->_1a0 != 3) {
        return;
    }
    fn_800349B4(manager);
    manager->_39c.fn_80051134(arg1, &manager->_1c8, arg2, 1, arg3, arg6, arg7, arg5, arg4);
    manager->_200 = 3;
}

// TODO Selects the screen layout: 0 full screen, 1 free rectangles, 2 and 3 splits, 4 window.
void fn_800348BC(Unk80033090 *manager, s32 mode) {
    switch (mode) {
        case 0:  fn_80034918(); break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:  break;
        default: return;
    }
    manager->_1a0 = mode;
}

// TODO Asks fn_800334A0 to send the screen layout again.
void fn_80034918() {
    Unk80033090 *manager = lbl_8063EA58;
    if (manager != NULL) {
        manager->_1a4 = 1;
    }
}

// TODO Script command; lets a script wait for the layout animations.
s32 fn_80034930(Unk80033090 *manager) {
    for (s32 i = 0; i < 6; i++) {
        if (manager->_2c4[i]._00 != 0) {
            return 1;
        }
    }
    return 0;
}

// TODO Stops the layout animations before a new one starts.
void fn_800349B4(Unk80033090 *manager) {
    for (s32 i = 0; i < 6; i++) {
        manager->_2c4[i].fn_80050388();
    }
}

// TODO Defaults of layouts 6 and 7, set when one of them is entered.
void fn_80034A00(Unk80033090 *manager) {
    manager->_1dc = GScolor<u8>(0xFF, 0xFF, 0xFF, 0xFF);
    manager->_1e8 = 0.f;
    manager->_1ec = 0.f;
    manager->_1f0 = 0.f;
    manager->_1f4 = 1.f;
    manager->_1f8 = 1.f;
    manager->_1fc = 1.f;
    fn_800349B4(manager);
}

// TODO Script command; enters layout 6.
void fn_80034A38(Unk80033090 *manager, s32 arg1) {
    if (manager->_1a0 != 6) {
        fn_800348BC(manager, 6);
        fn_80034A00(manager);
    }
    switch (arg1) {
        case 0: manager->_1e4 = 0; break;
        case 1: manager->_1e4 = 1; break;
    }
    fn_80034918();
}

// TODO Script command; enters layout 7.
void fn_80034AB8(Unk80033090 *manager, f32 arg1) {
    if (manager->_1a0 != 7) {
        fn_800348BC(manager, 7);
        fn_80034A00(manager);
    }
    manager->_1fc = arg1;
    fn_80034918();
}

// TODO Script command; color of layouts 5 to 7.
void fn_80034B10(Unk80033090 *manager, GScolor<u8> *color) {
    manager->_1dc = GScolor<u8>(color->r, color->g, color->b, color->a);
    fn_80034918();
}

// TODO Script command; parameters of layouts 5 to 7.
void fn_80034B34(Unk80033090 *manager, f32 arg1, f32 arg2) {
    manager->_1e8 = arg1;
    manager->_1ec = arg2;
    fn_80034918();
}

// TODO Script command; parameter of layouts 5 to 7.
void fn_80034B40(Unk80033090 *manager, f32 arg1) {
    manager->_1f0 = arg1;
    fn_80034918();
}

// TODO Script command; parameters of layouts 5 and 6.
void fn_80034B48(Unk80033090 *manager, f32 arg1, f32 arg2) {
    manager->_1f4 = arg1;
    manager->_1f8 = arg2;
    fn_80034918();
}

// TODO Script command; animated form of fn_80034B10.
void fn_80034B54(Unk80033090 *manager, s32 mode, const GScolor<u8> *target, u32 easing, f32 duration) {
    manager->_690.fn_8005033C(manager->_1dc, *target, &manager->_1dc, easing, duration);
    manager->_200 = mode;
}

// TODO Script command; animated form of fn_80034B34.
void fn_80034BA0(Unk80033090 *manager, f32 arg1, f32 arg2, s32 mode, u32 easing, f32 duration) {
    manager->_2c4[0].fn_8005033C(manager->_1e8, arg1, &manager->_1e8, easing, duration);
    manager->_2c4[1].fn_8005033C(manager->_1ec, arg2, &manager->_1ec, easing, duration);
    manager->_200 = mode;
}

// TODO Script command; animated form of fn_80034B40.
void fn_80034C30(Unk80033090 *manager, f32 arg1, s32 mode, u32 easing, f32 duration) {
    manager->_2c4[2].fn_8005033C(manager->_1f0, arg1, &manager->_1f0, easing, duration);
    manager->_200 = mode;
}

// TODO Script command; animated form of fn_80034B48.
void fn_80034C88(Unk80033090 *manager, f32 arg1, f32 arg2, s32 mode, u32 easing, f32 duration) {
    manager->_2c4[3].fn_8005033C(manager->_1f4, arg1, &manager->_1f4, easing, duration);
    manager->_2c4[4].fn_8005033C(manager->_1f8, arg2, &manager->_1f8, easing, duration);
    manager->_200 = mode;
}

// TODO Script command; animates the parameter of layout 7.
void fn_80034D18(Unk80033090 *manager, f32 arg1, u32 easing, f32 duration) {
    manager->_2c4[5].fn_8005033C(manager->_1fc, arg1, &manager->_1fc, easing, duration);
    manager->_200 = 7;
}

// TODO Script command; springs the parameter of layout 7.
void fn_80034D68(Unk80033090 *manager, s32 arg1, u32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7) {
    if (0.f == arg6 || 0.f == arg7) {
        return;
    }
    if (manager->_1a0 != 7) {
        return;
    }
    fn_800349B4(manager);
    manager->_51c.fn_80051134(arg1, &manager->_1fc, arg2, 1, arg3, arg6, arg7, arg5, arg4);
    manager->_200 = 7;
}

// TODO Script command; also called by fn_8004BD24, fn_8004BD88, fn_801698C0 and fn_80169E8C.
void fn_80034E68(Unk80033090 *manager, bool arg1) {
    manager->_168 = arg1;
    lbl_8063F410->set_40e(manager->_168);
    lbl_8063F410->_450 = manager->_16c;
}

// TODO Script command; also called by fn_8004BD88.
void fn_80034EA0(Unk80033090 *manager, f32 value) {
    clamp01(value);
    manager->_16c = value;
    lbl_8063F410->_450 = manager->_16c;
    manager->_5dc.fn_80050388();
}

// TODO Script command; animated form of fn_80034EA0.
void fn_80034EDC(Unk80033090 *manager, f32 value, u32 easing, f32 duration) {
    clamp01(value);
    manager->_5dc.fn_8005033C(manager->_16c, value, &manager->_16c, easing, duration);
}

// TODO Sends one group of screen effect settings (_170 to _180) to the render settings.
void fn_80034F48(Unk80033090 *manager) {
    if (lbl_8063F410 == NULL) {
        return;
    }
    lbl_8063F410->_40d = manager->_170;
    lbl_8063F410->_42c = manager->_174;
    lbl_8063F410->_430 = manager->_171;
    lbl_8063F410->_434 = manager->_178;
    lbl_8063F410->_431 = manager->_17c;
    lbl_8063F410->_424 = manager->_180;
}

// TODO Script command; also called by fn_80047504, fn_801698C0 and fn_80169E8C.
void fn_80034FA4(Unk80033090 *manager, bool arg1) {
    manager->_170 = arg1;
    fn_80034F48(manager);
}

// TODO Script command; also called by fn_80047504.
void fn_80034FAC(Unk80033090 *manager, f32 value) {
    clamp01(value);
    manager->_174 = value;
    manager->_624.fn_80050388();
    fn_80034F48(manager);
}

// TODO Script command; animated form of fn_80034FAC.
void fn_8003500C(Unk80033090 *manager, f32 value, u32 easing, f32 duration) {
    clamp01(value);
    manager->_624.fn_8005033C(manager->_174, value, &manager->_174, easing, duration);
}

// TODO Script command; also called by fn_80047504.
void fn_80035078(Unk80033090 *manager, bool arg1) {
    manager->_171 = arg1;
    fn_80034F48(manager);
}

// TODO Script command; also called by fn_80047504.
void fn_80035080(Unk80033090 *manager, s32 value) {
    if (value < 0) {
        value = 0;
    }
    if (value > 1) {
        value = 1;
    }
    manager->_178 = value;
    fn_80034F48(manager);
}

// TODO Script command; also called by fn_80047504.
void fn_800350A0(Unk80033090 *manager, u8 value) {
    if (value > 100) {
        value = 100;
    }
    manager->_17c = value;
    fn_80034F48(manager);
}

// TODO Script command; the range suggests a position relative to the screen center.
void fn_800350B4(Unk80033090 *manager, f32 x, f32 y) {
    if (x > 1.f) {
        x = 1.f;
    }
    if (x < -1.f) {
        x = -1.f;
    }
    if (y > 1.f) {
        y = 1.f;
    }
    if (y < -1.f) {
        y = -1.f;
    }
    manager->_180.x = x;
    manager->_180.y = y;
    manager->_648.fn_80050388();
    manager->_66c.fn_80050388();
    lbl_8063F410->_424 = manager->_180;
}

// TODO Script command; animated form of fn_800350B4.
void fn_80035148(Unk80033090 *manager, f32 x, f32 y, u32 easing, f32 duration) {
    if (x > 1.f) {
        x = 1.f;
    }
    if (x < -1.f) {
        x = -1.f;
    }
    if (y > 1.f) {
        y = 1.f;
    }
    if (y < -1.f) {
        y = -1.f;
    }
    manager->_648.fn_8005033C(manager->_180.x, x, &manager->_180.x, easing, duration);
    manager->_66c.fn_8005033C(manager->_180.y, y, &manager->_180.y, easing, duration);
}

// TODO Sends another group of screen effect settings (_188 to _198) to the render settings.
void fn_80035228(Unk80033090 *manager) {
    if (lbl_8063F410 == NULL) {
        return;
    }
    lbl_8063F410->_40f = manager->_188;
    lbl_8063F410->_440 = manager->_18c;
    lbl_8063F410->_44c = manager->_190;
    lbl_8063F410->_448 = manager->_194;
    lbl_8063F410->_438 = manager->_198;
}

// TODO Script command; also called by fn_801698C0 and fn_80169E8C.
void fn_80035278(Unk80033090 *manager, bool arg1) {
    manager->_188 = arg1;
    fn_80035228(manager);
}

// TODO Script command.
void fn_80035280(Unk80033090 *manager, f32 value) {
    clamp01(value);
    manager->_18c = value;
    fn_80035228(manager);
}

// TODO Script command.
void fn_800352AC(Unk80033090 *manager, s32 value) {
    if (value < 0) {
        value = 0;
    }
    if (value > 1) {
        value = 1;
    }
    manager->_190 = value;
    fn_80035228(manager);
}

// TODO Script command.
void fn_800352CC(Unk80033090 *manager, u8 value) {
    if (value > 100) {
        value = 100;
    }
    manager->_194 = value;
    fn_80035228(manager);
}

// TODO Script command; animated form of fn_800352CC.
void fn_800352E0(Unk80033090 *manager, u8 value, u32 easing, f32 duration) {
    if (value > 100) {
        value = 100;
    }
    f32 current;
    f32 target = value;
    current = manager->_194;
    manager->_600.fn_8005033C(current, target, &manager->_1d8, easing, duration);
}

// TODO Screen rectangles are stored as fractions of the screen.
void fn_80035354(f32 *value) {
    if (*value < 0.f) {
        *value = 0.f;
    } else if (*value > 1.f) {
        *value = 1.f;
    }
}

// TODO Name; one viewport.
Unk80035380::Unk80035380() {
    _00 = 0;
    _02 = 0;
    _04 = NULL;
    _08 = 0;
    _ac = NULL;
    _b0 = NULL;
}

// TODO Id of the battle camera the viewport shows.
u32 fn_800353F4(Unk80035380 *viewport) {
    return viewport->_08;
}

// TODO Gives the viewport camera to a battle camera and takes it back from the previous one.
void fn_800353FC(Unk80035380 *viewport, u32 id) {
    Unk80040274 *cameras = fn_800401F4();
    if (cameras != NULL) {
        Unk80040EA4 *camera = fn_80040384(cameras, viewport->_08);
        if (camera != NULL) {
            camera->_6cc = NULL;
        }
        camera = fn_80040384(cameras, id);
        if (camera != NULL) {
            camera->_6cc = viewport->_04;
            GScamera *scene = viewport->_04;
            camera->_4e0 = (scene->_104 & CAMERA_PROJECTION_MASK) == GS_CAMERA_PERSPECTIVE ? scene->_168 : 0.f;
            camera->_004[0].fn_80050388();
            camera->_001 = 1;
            fn_800410AC(camera, &viewport->_04->_1ac);
            fn_80042534(camera, &viewport->_04->_1c4);
        }
    }
    viewport->_08 = id;
}

// TODO The rectangle is in fractions of the screen.
void fn_800354D8(Unk80035380 *viewport, const Unk800354D8 *rect) {
    viewport->_0c = *rect;
    fn_80034918();
}

// TODO The rectangle is in pixels, its corners in any order.
void fn_800354FC(Unk80035380 *viewport, f32 x0, f32 y0, f32 x1, f32 y1) {
    if (FLOAT_EQUAL(x0, x1) || FLOAT_EQUAL(y0, y1)) {
        return;
    }
    f32 w = GSrender::sInstance->mRenderMode.fbWidth;
    f32 h = GSrender::sInstance->mRenderMode.efbHeight;
    if (x0 < x1) {
        viewport->_0c._0[0] = x0 / w;
        viewport->_0c._0[2] = x1 / w;
    } else {
        viewport->_0c._0[2] = x0 / w;
        viewport->_0c._0[0] = x1 / w;
    }
    if (y0 < y1) {
        viewport->_0c._0[1] = y0 / h;
        viewport->_0c._0[3] = y1 / h;
    } else {
        viewport->_0c._0[3] = y0 / h;
        viewport->_0c._0[1] = y1 / h;
    }
    fn_80035354(&viewport->_0c._0[2]);
    fn_80035354(&viewport->_0c._0[0]);
    fn_80035354(&viewport->_0c._0[1]);
    fn_80035354(&viewport->_0c._0[3]);
    if (fn_80033088() != NULL) {
        fn_800348BC(fn_80033088(), 1);
    }
    fn_80034918();
}

// TODO Script command; back to a single viewport.
void fn_80035628(Unk80035380 *viewport) {
    f32 h = GSrender::sInstance->mRenderMode.efbHeight;
    f32 w = GSrender::sInstance->mRenderMode.fbWidth;
    fn_800354FC(viewport, 0.f, 0.f, w, h);
    fn_800348BC(fn_80033088(), 0);
}

// TODO Script command; animated form of fn_800354FC.
void fn_80035690(Unk80035380 *viewport, f32 x0, f32 y0, f32 x1, f32 y1, f32 duration, u32 easing) {
    f32 rect[4];
    rect[0] = x0;
    rect[1] = y0;
    rect[2] = x1;
    rect[3] = y1;
    if (0.f == duration) {
        fn_800354FC(viewport, rect[0], rect[1], rect[2], rect[3]);
    } else {
        f32 w = GSrender::sInstance->mRenderMode.fbWidth;
        f32 h = GSrender::sInstance->mRenderMode.efbHeight;
        rect[0] /= w;
        fn_80035354(&rect[0]);
        rect[2] /= w;
        fn_80035354(&rect[2]);
        rect[1] /= h;
        fn_80035354(&rect[1]);
        rect[3] /= h;
        fn_80035354(&rect[3]);
        fn_800358C8(viewport);
        viewport->_1c[0].fn_8005033C(viewport->_0c._0[0], rect[0], &viewport->_0c._0[0], easing, duration);
        viewport->_1c[1].fn_8005033C(viewport->_0c._0[1], rect[1], &viewport->_0c._0[1], easing, duration);
        viewport->_1c[2].fn_8005033C(viewport->_0c._0[2], rect[2], &viewport->_0c._0[2], easing, duration);
        viewport->_1c[3].fn_8005033C(viewport->_0c._0[3], rect[3], &viewport->_0c._0[3], easing, duration);
    }
}

// TODO Called once per viewport and frame by fn_800334A0.
void fn_80035828(Unk80035380 *viewport, f32 deltaTime) {
    s32 changed = 0;
    for (s32 i = 0; i < 4; i++) {
        if (viewport->_1c[i].fn_80050394(deltaTime)) {
            changed = 1;
        }
    }
    if (changed) {
        fn_800354D8(viewport, &viewport->_0c);
    }
}

// TODO Stops the rectangle animations before a new one starts.
void fn_800358C8(Unk80035380 *viewport) {
    for (s32 i = 0; i < 4; i++) {
        viewport->_1c[i].fn_80050388();
    }
}

// TODO Script command; lets a script wait for the rectangle animations.
s32 fn_80035914(Unk80035380 *viewport) {
    for (s32 i = 0; i < 4; i++) {
        if (viewport->_1c[i]._00 != 0) {
            return 1;
        }
    }
    return 0;
}

// TODO Camera the viewport is drawn with.
GScamera *fn_80035970(Unk80035380 *viewport) {
    if (viewport->_02 != 0) {
        if (viewport->_ac != NULL) {
            GScamera *camera = fn_8003CE88(viewport->_ac, 0);
            if (camera != NULL) {
                return camera;
            }
        } else {
            if (viewport->_b0 != NULL) {
                GScamera *camera = viewport->_b0->getCamera(0);
                if (camera != NULL) {
                    return camera;
                }
            }
        }
    }
    return viewport->_04;
}

// TODO Script command; the object whose camera fn_80035A50 shows.
void fn_80035A40(Unk80035380 *viewport, Unk80036F88 *arg1) {
    viewport->_ac = arg1;
}

// TODO Called by fn_8004A0F8; the scene object whose camera fn_80035A50 shows.
void fn_80035A48(Unk80035380 *viewport, GSobject *object) {
    viewport->_b0 = object;
}

// TODO Script command, also called by fn_8004A0F8; shows the camera of the attached object.
void fn_80035A50(Unk80035380 *viewport, s32 arg1) {
    if (viewport->_ac != NULL) {
        fn_80039090(viewport->_ac, arg1, 0.f);
        fn_80034918();
        viewport->_02 = 1;
    } else if (viewport->_b0 != NULL) {
        fn_80034918();
        viewport->_02 = 1;
    }
}

// TODO Script command, also called by fn_8004A320; continues from where the attached camera ended.
void fn_80035AB8(Unk80035380 *viewport) {
    if (viewport->_02 == 0) {
        return;
    }
    GScamera *camera;
    if (viewport->_ac != NULL) {
        camera = fn_8003CE88(viewport->_ac, 0);
        viewport->_ac = NULL;
    } else if (viewport->_b0 != NULL) {
        camera = viewport->_b0->getCamera(0);
        viewport->_b0 = NULL;
    }
    if (camera != NULL) {
        Vec pos;
        pos.x = camera->getLocalTranslation().x;
        pos.y = camera->getLocalTranslation().y;
        pos.z = camera->getLocalTranslation().z;
        f32 ratio;
        if ((camera->_104 & CAMERA_PROJECTION_MASK) == GS_CAMERA_PERSPECTIVE) {
            ratio = camera->_16c;
        } else {
            ratio = fabsf(camera->_174 - camera->_170) / fabsf(camera->_16c - camera->_168);
        }
        GScamera *own = viewport->_04;
        if ((own->_104 & CAMERA_PROJECTION_MASK) == GS_CAMERA_PERSPECTIVE) {
            own->_16c = ratio;
            own->_104 |= CAMERA_FLAG_PROJECTION_DIRTY;
        }
        Unk80040274 *cameras = fn_800401F4();
        if (cameras != NULL) {
            Unk80040EA4 *entry = fn_80040384(cameras, viewport->_08);
            if (entry != NULL) {
                entry->_4e0 = (camera->_104 & CAMERA_PROJECTION_MASK) == GS_CAMERA_PERSPECTIVE ? camera->_168 : 0.f;
                entry->_004[0].fn_80050388();
                entry->_001 = 1;
                fn_800410AC(entry, &camera->_1ac);
                fn_80042534(entry, &camera->_1c4);
            }
        }
    }
    viewport->_02 = 0;
    fn_80034918();
}
