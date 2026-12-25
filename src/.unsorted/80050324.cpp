#include ".unsorted/80050324.hpp"

#include ".unsorted/8000748C.hpp"
#include ".unsorted/800097D8.hpp"
#include ".unsorted/8000ADC0.hpp"
#include ".unsorted/80032FE8.hpp"
#include ".unsorted/800559D4.hpp"
#include ".unsorted/800598F8.hpp"
#include ".unsorted/8005A588.hpp"
#include ".unsorted/80158E50.hpp"
#include ".unsorted/8015D390.hpp"
#include ".unsorted/80162784.hpp"
#include ".unsorted/80162B70.hpp"
#include ".unsorted/801E07E8.hpp"
#include ".unsorted/80225E44.hpp"
#include ".unsorted/8024052C.hpp"
#include ".unsorted/80249D38.hpp"
#include ".unsorted/80250F18.hpp"
#include ".unsorted/80253FEC.hpp"
#include "gs/GScache.hpp"
#include "gs/GSfsys.hpp"
#include "gs/GShierarchyModule.hpp"
#include "gs/GSinput.hpp"
#include "gs/GSmath.hpp"
#include "gs/GSmenuModule.hpp"
#include "gs/GSobject.hpp"
#include "gs/GSrender.hpp"
#include "gs/GSscene.hpp"
#include "gs/GSsceneData.hpp"
#include "gs/scene/GSlensFlare.hpp"
#include "gs/scene/GSparticle.hpp"
#include "main.hpp"

#include <math.h>
#include <revolution.h>

#include "common.hpp"

// TODO Replace with proper imports
extern "C" {
void fn_80203810(GSobject *object);
void fn_80234BF8(GSrender *render, f32 left, f32 top, f32 right, f32 bottom, f32 near, f32 far);
void fn_802380BC(GSrender *render, GSvertexFormat *format);
GSvertexFormat *fn_8023CF30(u8 arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4, u8 arg5, u8 arg6, u32 arg7, u32 arg8);
}

namespace eftseq {

template <typename T>
AnimNode<T>::AnimNode() {
    _00 = 0;
}

// TODO Name: moves *out from from to to in duration, with the easing curve chosen by easing (0 to 8).
template <typename T>
BOOL AnimNode<T>::fn_8005033C(const T &from, const T &to, T *out, u32 easing, f32 duration) {
    if (duration == 0.0f) {
        *out = to;
        return FALSE;
    }
    _00 = 1;
    _04 = from;
    _08 = to;
    _10 = duration;
    _14 = 0.0f;
    _18 = easing;
    _0c = out;
    return TRUE;
}

// TODO Name: stops the animation without touching the animated value.
template <typename T>
void AnimNode<T>::fn_80050388() {
    _00 = 0;
}

// TODO Name: the update of a frame. Returns whether the animated value was written.
template <typename T>
BOOL AnimNode<T>::fn_80050394(f32 deltaTime) {
    if (_00 == 0) {
        return FALSE;
    }
    _14 += deltaTime;
    f32 t = _14 / _10;
    if (t >= 1.0f) {
        *_0c = _08;
        _00 = 0;
        return TRUE;
    }
    f32 rate;
    switch (_18) {
        case 0: rate = t; break;
        case 1: rate = t * t; break;
        case 4: rate = t * t * t; break;
        case 2: rate = 1.0f - (t - 1.0f) * (t - 1.0f); break;
        case 5: rate = 1.0f + (t - 1.0f) * (t - 1.0f) * (t - 1.0f); break;
        case 3:
            if (t < 0.5f) {
                rate = 0.5f * (2.0f * t) * (2.0f * t);
            } else {
                rate = 0.5f + 0.5f * (1.0f - (2.0f * (t - 1.0f)) * (2.0f * (t - 1.0f)));
            }
            break;
        case 6:
            if (t < 0.5f) {
                rate = 0.5f * (2.0f * t) * (2.0f * t) * (2.0f * t);
            } else {
                rate = 0.5f + 0.5f * (1.0f + (2.0f * (t - 1.0f)) * (2.0f * (t - 1.0f)) * (2.0f * (t - 1.0f)));
            }
            break;
        case 7:  rate = t * t * t * t; break;
        case 8:  rate = 1.0f - (t - 1.0f) * (t - 1.0f) * (t - 1.0f) * (t - 1.0f); break;
        default: return FALSE;
    }
    T value = _08;
    ((value -= _04) *= rate) += _04;
    *_0c = value;
    _00 = 1;
    return TRUE;
}

template class AnimNode<f32>;
template class AnimNode<GSvec>;
// Member by member: the game has no fn_80050388 for this instance.
template AnimNode<GScolor<u8> >::AnimNode();
template BOOL AnimNode<GScolor<u8> >::fn_8005033C(
    const GScolor<u8> &from, const GScolor<u8> &to, GScolor<u8> *out, u32 easing, f32 duration);
template BOOL AnimNode<GScolor<u8> >::fn_80050394(f32 deltaTime);
template class AnimNode<GScolor<f32> >;

AnimNodeShake::AnimNodeShake() {}

// TODO Name: starts the shake. arg0 is doubled and divides the duration arg6.
BOOL AnimNodeShake::fn_80050E7C(s32 arg0, f32 *arg1, u32 arg2, u8 arg3, u8 arg4, f32 arg5, f32 arg6) {
    if (arg6 == 0.0f) {
        *arg1 = 0.0f;
        return FALSE;
    }
    _00 = 1;
    _24 = arg5;
    _28 = arg0 * 2;
    _2c = 0;
    _10 = arg6;
    _14 = 0.0f;
    _0c = arg1;
    _30 = _10 / _28;
    _34 = arg3;
    _35 = arg4;
    _38 = arg5;
    _18 = arg2;
    return TRUE;
}

// TODO Name: the update of a frame, as in AnimNode. _3c goes from one swing to the next.
BOOL AnimNodeShake::fn_80050394(f32 deltaTime) {
    if (_00 == 0) {
        return FALSE;
    }
    _14 += deltaTime;
    f32 t = _14 / _10;
    if (t >= 1.0f) {
        if (_35) {
            *_0c = 0.5f * _38;
        } else {
            *_0c = 0.0f;
        }
        _00 = 0;
        return TRUE;
    }
    s32 swing = _2c;
    if (_14 >= _30 * swing) {
        f32 amplitude;
        f32 target;
        if (swing >= _28 - 1) {
            amplitude = target = 0.0f;
        } else {
            if (_34) {
                amplitude = _24 * static_cast<f32>(cos(1.5707964f * t));
            } else {
                amplitude = _24;
            }
            if (swing % 2 == 0) {
                target = 0.5f * amplitude;
            } else {
                target = 0.5f * -amplitude;
            }
        }
        if (_35) {
            target += 0.5f * _38 - 0.5f * amplitude;
        }
        f32 duration = _30;
        _3c.fn_8005033C(*_0c, target, _0c, _18, duration);
        _2c++;
    }
    _3c.fn_80050394(deltaTime);
    _00 = 1;
    return TRUE;
}

AnimNodeSpring::AnimNodeSpring() {}

// TODO Name: starts _3c for arg5, then _60 for arg6.
BOOL AnimNodeSpring::fn_80051134(
    s32 arg0, f32 *arg1, u32 arg2, BOOL arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8) {
    if (arg5 == 0.0f || arg6 == 0.0f) {
        *arg1 = 0.0f;
        return FALSE;
    }
    _00 = 1;
    _14 = 0.0f;
    _0c = arg1;
    _24 = arg4;
    _28 = arg5;
    _2c = arg6;
    _10 = arg5 + arg6;
    _38 = arg7;
    _3c.fn_8005033C(*arg1, *arg1 + _24, arg1, arg2, _28);
    if (arg3) {
        f32 end = *arg1 + _24;
        _30 = arg7 - 0.5f * arg8;
        _34 = end - _30;
        _60.fn_80050E7C(arg0, &_34, 0, 1, 1, arg8, arg6);
    } else {
        _30 = *arg1;
        _38 = *arg1;
        _34 = _24;
        _60.fn_80050E7C(arg0, &_34, 0, 1, 0, -_24, arg6);
    }
    return TRUE;
}

// TODO Name: the update of a frame, as in AnimNode.
BOOL AnimNodeSpring::fn_80050394(f32 deltaTime) {
    if (_00 == 0) {
        return FALSE;
    }
    _14 += deltaTime;
    if (_14 >= _10) {
        *_0c = _38;
        _00 = 0;
        return TRUE;
    }
    if (_14 < _28) {
        _3c.fn_80050394(deltaTime);
    } else if (_60.fn_80050394(deltaTime)) {
        *_0c = _30 + _34;
        if (*_0c < 0.01f) {
            *_0c = 0.01f;
        }
    }
    _00 = 1;
    return TRUE;
}
} // namespace eftseq

Unk800513B8::Unk800513B8() {
    _010 = 20;
    for (int i = 0; i < 2; i++) {
        mPositions[i].x = 0.0f;
        mPositions[i].y = 0.0f;
    }
}

Unk800513B8::~Unk800513B8() {}

// TODO Name: draws the pointers and their trails.
void Unk800513B8::fn_800514A8() {
    if (fn_801E07E8()) {
        return;
    }
    if (fn_80007084()) {
        return;
    }
    if (GSrender::sInstance->getHomeMenuActive()) {
        return;
    }
    u8 count = GSinput::getMaxDevices();
    if (count == 0) {
        return;
    }
    for (u8 i = 0; i < count; i++) {
        u8 channel = count - 1 - i;
        GStexture *texture;
        if (channel == 0) {
            texture = fn_8005A9F8(0x24);
        } else {
            texture = fn_8005A9F8(0x25);
        }
        fn_80051954(channel);
        fn_80051FD4(&mPositions[channel], channel);
        KPADSetPosParam(channel, 0.1f, 0.1f);
        fn_802380BC(GSrender::sInstance, fn_8023CF30(0, 4, 0, 0, 1, 5, 1, 1, 4));
        GSrender::sInstance->setCullMode(GX_CULL_BACK);
        GSrender::sInstance->setBlend(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA);
        GSrender::sInstance->setEfbUpdate(true, true, false);
        GSrender::sInstance->setAlphaCompare(true, GX_ALWAYS, 0);
        GSrender::sInstance->setZCompare(false, GX_LEQUAL);
        GSrender::sInstance->setTexture(0, texture);
        for (s8 j = 7; j > 0; j--) {
            if (mTrails[channel][j].x != 0.0f || mTrails[channel][j].y != 0.0f) {
                fn_8005183C(&mTrails[channel][j], 255.0f * ((7.0f - j) / 7.0f));
            }
        }
        if (mPositions[channel].x != 0.0f || mPositions[channel].y != 0.0f) {
            fn_8005183C(&mPositions[channel], 255);
        }
    }
}

// TODO Name: draws a pointer at a position.
void Unk800513B8::fn_8005183C(GSvec2 *position, u8 alpha) {
    GScolor<u8> color(255, 255, 255, alpha);
    GSrender::sInstance->setPrimitiveType(GX_QUADS);
    GSrender::sInstance->fn_8023352C(4);
    GXPosition2f32(position->x - 12.0f, position->y - 12.0f);
    GXColor1u32(*reinterpret_cast<u32 *>(&color));
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition2f32(position->x + 12.0f, position->y - 12.0f);
    GXColor1u32(*reinterpret_cast<u32 *>(&color));
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition2f32(position->x + 12.0f, position->y + 12.0f);
    GXColor1u32(*reinterpret_cast<u32 *>(&color));
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition2f32(position->x - 12.0f, position->y + 12.0f);
    GXColor1u32(*reinterpret_cast<u32 *>(&color));
    GXTexCoord2f32(0.0f, 1.0f);
    GSrender::sInstance->fn_80233580();
}

// TODO Name: gives the position of the pointer in a data set of a Wii Remote, if it is valid.
static inline BOOL getPosition(const GSinputDevice *device, int index, GSvec2 *position) {
    if (device->mDataSetsRead <= 0 || device->mDataSetsRead <= index) {
        return FALSE;
    }
    if (device->mSamplingBufs[index].dpd_valid_fg <= 0 || device->mSamplingBufs[index].dpd_valid_fg > 2) {
        return FALSE;
    }
    position->x = device->mSamplingBufs[index].pos.x;
    position->y = device->mSamplingBufs[index].pos.y;
    return TRUE;
}

// TODO Name: updates and returns the position of the pointer of a Wii Remote on the screen.
GSvec2 Unk800513B8::fn_80051954(u8 channel) {
    GSinputDevice *device = GSinput::getDevice(channel);
    if (device != NULL) {
        mPositions[channel].x = 0.0f;
        mPositions[channel].y = 0.0f;
        if (device->mDataSetsRead != 0) {
            for (int i = 0; i < device->mDataSetsRead; i++) {
                if (getPosition(device, i, &mPositions[channel])) {
                    mPositions[channel].x = 320.0f + 10.0f * (640.0f * mPositions[channel].x) / _010;
                    mPositions[channel].y = 240.0f + 10.0f * (480.0f * mPositions[channel].y) / _010;
                    break;
                }
            }
        }
    }
    return mPositions[channel];
}

// TODO Name: sets the corners of a button.
void Unk800513B8::fn_80051AC0(u32 id, Unk80058FD4 *quad) {
    if (id < 100) {
        for (int i = 0; i < 4; i++) {
            mButtons[id].mCorners[i].x = quad->_00[i];
            mButtons[id].mCorners[i].y = quad->_10[i];
        }
    }
}

// TODO Name: gives the corners of a button.
void Unk800513B8::fn_80051B14(u32 id, Unk80058FD4 *quad) {
    if (id < 100) {
        for (int i = 0; i < 4; i++) {
            quad->_00[i] = mButtons[id].mCorners[i].x;
            quad->_10[i] = mButtons[id].mCorners[i].y;
        }
    }
}

// TODO Name: returns the id of the button under the pointer of a Wii Remote, or 0.
int Unk800513B8::fn_80051B68(int channel) {
    GSvec2 *position = &mPositions[static_cast<u8>(channel)];
    for (int i = 0; i < 100; i++) {
        if (fn_80051BEC(position, mButtons[i].mCorners)) {
            return i;
        }
    }
    return 0;
}

// TODO Name: returns whether a point is in the quadrilateral of 4 corners.
BOOL Unk800513B8::fn_80051BEC(GSvec2 *point, GSvec2 *corners) {
    int count;
    int i;
    int x;
    int y;
    int x0;
    int y0;
    int x1;
    int y1;
    GSvec2 *first;

    count = 0;
    x = point->x;
    y = point->y;
    first = corners;
    for (i = 0; i < 4; i++) {
        x0 = corners->x;
        y0 = corners->y;
        corners++;
        if (i >= 3) {
            x1 = first->x;
            y1 = first->y;
        } else {
            x1 = corners->x;
            y1 = corners->y;
        }
        if ((y0 <= y && y < y1) || (y1 <= y && y < y0)) {
            if (x < x0 + (y - y0) * (x0 - x1) / (y0 - y1)) {
                count++;
            }
        }
    }
    return count & 1;
}

// TODO Name: reads the first Wii Remote and returns the distance to the sensor bar.
f32 Unk800513B8::fn_80051CEC() {
    _094 = GSinput::getDevice(0)->mSamplingBufs[0];
    return _094.dist;
}

// TODO Name: reads the first Wii Remote and returns the acceleration along x.
f32 Unk800513B8::fn_80051E3C() {
    _094 = GSinput::getDevice(0)->mSamplingBufs[0];
    return _094.acc.x;
}

// TODO Name: sets the links of a button.
void Unk800513B8::fn_80051F90(u32 id, int up, int left, int right, int down) {
    if (id < 100) {
        mButtons[id].mLinks.mUp = up;
        mButtons[id].mLinks.mLeft = left;
        mButtons[id].mLinks.mRight = right;
        mButtons[id].mLinks.mDown = down;
    }
}

// TODO Name: returns the links of a button.
Unk80051FB4 *Unk800513B8::fn_80051FB4(u32 id) {
    if (id >= 100) {
        return NULL;
    }
    return &mButtons[id].mLinks;
}

// TODO Name: adds a position to the trail of a pointer.
void Unk800513B8::fn_80051FD4(GSvec2 *position, u8 channel) {
    for (int i = 7; i > 0; i--) {
        mTrails[channel][i].x = mTrails[channel][i - 1].x;
        mTrails[channel][i].y = mTrails[channel][i - 1].y;
    }
    mTrails[channel][0].x = position->x;
    mTrails[channel][0].y = position->y;
}

extern f32 lbl_8063D988;

// Values of Unk80475338::mBackgroundState.
enum {
    BACKGROUND_NONE   = 0,
    BACKGROUND_LOADED = 1,
    BACKGROUND_SHOWN  = 2,
};

/* 0x8063EB28 */ static s32 lbl_8063EB28;
// TODO State of the title.
/* 0x8063EB2C */ static u32 lbl_8063EB2C;
/* 0x8063EB30 */ static u32 lbl_8063EB30;
/* 0x8063EB44 */ static Unk8015F690 *lbl_8063EB44;
/* 0x8063EB48 */ static u8 lbl_8063EB48;
/* 0x8063EB4C */ static u32 lbl_8063EB4C;

/* 0x80475338 */ Unk80475338 lbl_80475338;
/* 0x8063D488 */ Unk80475338 *lbl_8063D488 = &lbl_80475338;
/* 0x8063D48C */ static u8 lbl_8063D48C = 1;
/* 0x8063D48D */ static u8 lbl_8063D48D = 1;
/* 0x8063D48E */ static u8 lbl_8063D48E = 1;

// No layout.
#define LAYOUT_NONE -1
/* 0x8040ACB0 */ static s16 lbl_8040ACB0[16] = {
    LAYOUT_NONE,
    LAYOUT_NONE,
    LAYOUT_NONE,
    LAYOUT_NONE,
    LAYOUT_NONE,
    LAYOUT_NONE,
    LAYOUT_NONE,
    LAYOUT_NONE,
    LAYOUT_NONE,
    LAYOUT_NONE,
    LAYOUT_NONE,
    LAYOUT_NONE,
    LAYOUT_NONE,
    LAYOUT_NONE,
    LAYOUT_NONE,
    LAYOUT_NONE,
};
/* 0x804753B0 */ static void *lbl_804753B0[16];

static void fn_80053770();
static void fn_80053C48(s16 handle, Unk8025402C *element);
static void fn_80053D24(s16 handle, Unk802540F8 *element);
static void fn_80053DF4(s16 handle, Unk8025402C *element);
static void fn_80053FE8(s16 handle, Unk8025402C *element);
static void fn_80054054(s16 handle, Unk802540F8 *element);
static void fn_800540C4(s16 handle, Unk8025402C *element);
static void fn_80054154(s16 handle, Unk802540F8 *element);
static void fn_80054200(s16 handle);
static void fn_80054210(s16 handle, Unk8025402C *element);
static void fn_800543C0(s16 handle, Unk802540F8 *element);

/* 0x8063EB50 */ static FloorModule_MenuTitle lbl_8063EB50;
/* 0x80475408 */ static Unk80225E44 lbl_80475408(2000, &lbl_8063EB50);

// TODO Name: returns count, a number of frames at 60 frames a second, scaled to the frame rate of the game.
static inline int scaleFrameCount(f32 count) {
    return 0.5f + count * lbl_8063D988;
}

extern "C" {
extern u8 __vt__21FloorModule_MenuTitle[];

// TODO Stub of the constructor of FloorModule_MenuTitle. The real one adds a copy of the destructor of
// FloorModuleInterface to the object. The linker drops that copy and symbols.txt does not have it.
void __ct__21FloorModule_MenuTitleFv(u8 **arg0) {
    *arg0 = __vt__21FloorModule_MenuTitle;
}
}

FloorModule_MenuTitle::~FloorModule_MenuTitle() {}

// TODO Name
void FloorModule_MenuTitle::fn_80169888(u32, u32) {}

// TODO Name: loads the title.
void FloorModule_MenuTitle::fn_801698C0(u32, u32) {
    GSfsys::loadFsys(1000);
    lbl_8063EB4C = 0;
    lbl_8063EB2C = 0;
    if (lbl_8063D48C) {
        lbl_8063EB28 = fn_80253F6C(NULL, fn_80053770, -1);
        lbl_804753B0[0] = fn_80055D98(1000, 0x0B3E1A00);
        lbl_804753B0[1] = fn_80055D98(14, 0x044C1A00);
        lbl_804753B0[2] = fn_80055D98(14, 0x19A51A00);
        lbl_804753B0[3] = fn_80055D98(1000, 0x0B3C1A00);
        lbl_804753B0[4] = fn_80055D98(1000, 0x0B3D1A00);
        lbl_804753B0[5] = fn_80055D98(1000, 0x27611A00);
        lbl_8040ACB0[0] = fn_80253C38(lbl_804753B0[0], NULL, fn_80053C48, fn_80053D24, 0xFFFFFFFF, 0, TRUE, 0);
        lbl_8040ACB0[1] = fn_80253C38(lbl_804753B0[1], NULL, fn_80053FE8, fn_80054054, 0xFFFFFFFF, 0, TRUE, 0);
        lbl_8040ACB0[2] = fn_80253C38(lbl_804753B0[2], NULL, fn_800540C4, fn_80054154, 0xFFFFFFFF, 0, TRUE, 0);
        lbl_8040ACB0[3] = fn_80253C38(lbl_804753B0[3], fn_80054200, fn_80054210, fn_800543C0, 0xFFFFFFFF, 0, TRUE, 0);
        lbl_8040ACB0[4] = fn_80253C38(lbl_804753B0[4], NULL, fn_80053DF4, NULL, 0xFFFFFFC0, 0, TRUE, 0);
        lbl_8040ACB0[5] = fn_80253C38(lbl_804753B0[5], NULL, NULL, NULL, 0xFFFFFFFF, 0, TRUE, 0);
    }
    fn_80057558();
    fn_800576B0();
    if (lbl_8063D48E) {
        lbl_8063EB2C = 13;
        lbl_8063D48E = 0;
        lbl_8063D488->fn_80055280();
        lbl_8063D488->fn_80054A34(0);
        lbl_8063EB48 = 1;
    } else {
        lbl_8063EB2C = 14;
        fn_800562BC();
        if (lbl_8063D48C == 0) {
            lbl_8063EB2C = 52;
        } else {
            lbl_8063D488->fn_80054A34(0);
        }
    }
    lbl_8063D488->fn_80054498();
    fn_80162FD4();
    fn_80007564(1);
    fn_80162940(0x261, 1, 1);
}

// TODO fn_80169E88 is not here yet: it needs a const accessor for GSvideo::_a0, and GSvideo::_unkCondition1 const. It
// runs the states from 14 on, except 29.

// TODO Name: applies the announcer's voice setting, and turns the pointer off when the Wii Remote is held sideways.
static inline void applySettings() {
    Unk8015F690 *settings = fn_8015F690();
    fn_8000D810(fn_8000C7E8(), settings->_45);
    if (settings->_4c == 2) {
        GSinputManager::sInstance->disableAllChannels();
    } else {
        GSinputManager::sInstance->enableAllChannels();
    }
}

// TODO Name: frees the title.
void FloorModule_MenuTitle::fn_80169E8C(u32, u32) {
    if (lbl_8063D48C) {
        fn_80253CCC(lbl_8040ACB0[0]);
        fn_80253CCC(lbl_8040ACB0[1]);
        fn_80253CCC(lbl_8040ACB0[2]);
        fn_80253CCC(lbl_8040ACB0[3]);
        fn_80253CCC(lbl_8040ACB0[4]);
        fn_80253CCC(lbl_8040ACB0[5]);
        fn_80055E30(lbl_804753B0[0]);
        fn_80055E30(lbl_804753B0[1]);
        fn_80055E30(lbl_804753B0[2]);
        fn_80055E30(lbl_804753B0[3]);
        fn_80055E30(lbl_804753B0[4]);
        fn_80055E30(lbl_804753B0[5]);
        for (int i = 0; i < 6; i++) {
            lbl_8040ACB0[i] = LAYOUT_NONE;
            lbl_804753B0[i] = NULL;
        }
        fn_80253F8C(lbl_8063EB28);
        lbl_8063EB28 = -1;
    }
    lbl_8063D488->fn_80054730();
    lbl_8063D488->fn_80054914();
    lbl_8063EB44 = NULL;
    GSfsys::fn_80249890(1000);
    GScache::freeFsysCacheEntries(1000);
    fn_80007564(1);
}

// TODO Name
void FloorModule_MenuTitle::fn_8016A088(u32, u32) {}

// TODO Name: draws the messages of the title and runs its states up to 13, and the state 29.
static void fn_80053770() {
    fn_80234BF8(GSrender::sInstance, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 100000.0f);
    switch (lbl_8063EB2C) {
        case 1:
            fn_800562BC();
            lbl_8063EB2C = 2;
            break;
        case 2:
            if (fn_800562F8()) {
                fn_80055EB4(TRUE);
                lbl_8063D488->mTime = fn_8015F7A0();
                lbl_8063EB2C = 3;
                fn_80054494(0);
            }
            break;
        case 3: {
            f32 rate = 2.0 * (fn_8015F7A0() - lbl_8063D488->mTime);
            if (rate >= 1.0f) {
                lbl_8063EB2C = 4;
                rate = 1.0f;
                lbl_8063D488->mTime = fn_8015F7A0();
            }
            fn_80054494(255.0f * rate);
            break;
        }
        case 4: {
            f32 time = fn_8015F7A0() - lbl_8063D488->mTime;
            if (time >= 1.0f) {
                lbl_8063EB2C = 5;
            }
            fn_80054494(255);
            break;
        }
        case 5: {
            f32 time = fn_8015F7A0() - lbl_8063D488->mTime;
            if (time >= 15.0f) {
                lbl_8063EB2C = 6;
                lbl_8063D488->mTime = fn_8015F7A0();
            }
            if (fn_80059A6C(0x80, 1, 0, 1) == 0x80000000) {
                lbl_8063EB2C = 6;
                lbl_8063D488->mTime = fn_8015F7A0();
            }
            fn_80054494(255);
            break;
        }
        case 6: {
            f32 rate = 2.0 * (fn_8015F7A0() - lbl_8063D488->mTime);
            if (rate >= 1.0f) {
                lbl_8063EB2C = 7;
                rate = 1.0f;
                lbl_8063D488->mTime = fn_8015F7A0();
            }
            fn_80054494(255.0f * (1.0f - rate));
            break;
        }
        case 7:
            lbl_8063EB2C = 14;
            lbl_8063EB30 = scaleFrameCount(15.0f);
            fn_80054494(0);
            fn_800563EC(3, TRUE);
            break;
        case 13:
            if (fn_8005923C()) {
                lbl_8063EB2C = 14;
                lbl_8063EB30 = scaleFrameCount(15.0f);
                fn_800563EC(3, TRUE);
                fn_80056230();
            }
            break;
        case 29:
            fn_800097F0();
            if (fn_8015D580()) {
                if (fn_8015E62C()) {
                    lbl_8063EB2C = 30;
                    lbl_8063EB30 = scaleFrameCount(120.0f);
                } else {
                    lbl_8063EB2C = 35;
                    lbl_8063EB30 = scaleFrameCount(120.0f);
                    if (fn_8015F660() == 0xFFFFFFFF) {
                        lbl_8063EB30 = 0;
                    }
                }
                applySettings();
                fn_800097D8();
            }
            break;
        case 37:
        case 41:
        case 46: fn_8005A44C(); break;
    }
    switch (lbl_8063EB2C) {
        case 30: fn_8015C4F4(1, fn_8015F660()); break;
        case 35: fn_8015C4F4(1, fn_8015F660()); break;
        case 31:
        case 32:
        case 33:
        case 34: fn_8015C4F4(1, lbl_8063EB4C); break;
        case 44:
        case 45:
        case 46:
        case 47:
        case 48:
        case 49: fn_8015C4F4(0, lbl_8063EB4C); break;
        case 50:
        case 51:
        case 52:
            if (lbl_8063D48D) {
                fn_8015C4F4(0, lbl_8063EB4C);
            }
            break;
        case 41:
        case 42:
        case 43:
            switch (lbl_8063EB30) {
                case 0:  break;
                case 1:  fn_8015C4F4(1, 0x43FC); break;
                case 2:  fn_8015C4F4(1, 0x43FD); break;
                default: fn_8015C4F4(1, 0x43FE); break;
            }
            break;
        case 37: fn_8015C4F4(1, 0x43F9); break;
        case 38:
            if (lbl_8063EB30 >= scaleFrameCount(30.0f)) {
                fn_8015C4F4(1, 0x43FA);
            }
            break;
        case 39: fn_8015C4F4(1, 0x43FB); break;
    }
}

// TODO Name: sets the text of a white element.
static inline void setText(s16 handle, Unk8025402C *element, u32 message) {
    element->_2 = 255;
    element->_3 = 255;
    element->_4 = 255;
    fn_80253EB4(handle, element, 2, message);
}

// TODO Name: sets the texts of the layout 0, the three buttons.
static void fn_80053C48(s16 handle, Unk8025402C *element) {
    int id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 5:  setText(handle, element, 0x2E52); break;
        case 8:  setText(handle, element, 0x2E53); break;
        case 10: setText(handle, element, 0x2E54); break;
    }
}

// TODO Name: gives the corners of the three buttons of the layout 0 to 800598F8.
static void fn_80053D24(s16 handle, Unk802540F8 *element) {
    int id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 0:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(1, &quad);
            break;
        case 1:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(2, &quad);
            break;
        case 2:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(3, &quad);
            break;
    }
}

// TODO Name: sets the texts of the layout 4, for the setting _4c of fn_8015F690.
static void fn_80053DF4(s16 handle, Unk8025402C *element) {
    u16 messages[3][3] = {
        {0x5096, 0x509A, 0x509B},
        {0x5097, 0x509B, 0x509A},
        {0x5098, 0x509C, 0x509D}
    };
    u32 mode;
    switch (lbl_8063EB44->_4c) {
        case 0:  mode = 0; break;
        case 1:  mode = 1; break;
        default: mode = 2; break;
    }
    int id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 10: fn_80253EB4(handle, element, 2, messages[mode][0]); break;
        case 9:
            if (mode == 2) {
                fn_80253EB4(handle, element, 2, 0x5177);
            } else {
                fn_80253EB4(handle, element, 2, 0x5099);
            }
            break;
        case 8:
            if (mode == 2) {
                fn_80253EB4(handle, element, 2, 0x5178);
            } else {
                fn_80253EB4(handle, element, 2, 0x509E);
            }
            break;
        case 7: fn_80253EB4(handle, element, 2, messages[mode][1]); break;
        case 6: fn_80253EB4(handle, element, 2, 0x509F); break;
        case 5: fn_80253EB4(handle, element, 2, messages[mode][2]); break;
        case 4: fn_80253EB4(handle, element, 2, 0x50A0); break;
    }
}

// TODO Name: sets the texture of the layout 1.
static void fn_80053FE8(s16 handle, Unk8025402C *element) {
    int id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 2: fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(0x1A))); break;
    }
}

// TODO Name: gives the corners of the button of the layout 1 to 800598F8.
static void fn_80054054(s16 handle, Unk802540F8 *element) {
    int id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 1:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(99, &quad);
            break;
    }
}

// TODO Name: sets the text of the layout 2, except in the states 50 to 52.
static void fn_800540C4(s16 handle, Unk8025402C *element) {
    int id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 1:
            if (lbl_8063EB2C != 50 && lbl_8063EB2C != 51 && lbl_8063EB2C != 52) {
                setText(handle, element, 0x2E51);
            }
            break;
    }
}

// TODO Name: other element callback of the layout 2.
static void fn_80054154(s16, Unk802540F8 *) {}

// TODO Name: hides the layouts of the title.
void fn_80054158() {
    fn_80253DF0(lbl_8040ACB0[1], 8, 0);
    fn_80253DF0(lbl_8040ACB0[2], 8, 0);
    lbl_8063D48D = 0;
}

// TODO Name: shows the layouts of the title.
void fn_800541AC() {
    fn_80253DF0(lbl_8040ACB0[1], 8, 1);
    fn_80253DF0(lbl_8040ACB0[2], 8, 1);
    lbl_8063D48D = 1;
}

// TODO Name: moves the layout 3.
static void fn_80054200(s16 handle) {
    fn_80253E10(handle, 4, 60.0f);
}

// TODO Name: shows a text from a buffer of lbl_8063D488.
static void fn_80054210(s16 handle, Unk8025402C *element) {
    int id;
    fn_80253E8C(handle, element, 3, &id);
    Unk80250F18_88 *value;
    Unk80250F18_88 *text;
    switch (id) {
        case 4:
            fn_80253E8C(handle, element, 5, &value);
            text = value;
            text->_0 = lbl_8063D488->_0C;
            fn_802503D8(0x43FF, lbl_8063D488->_0C);
            text->_4.r = 255;
            text->_4.g = 255;
            text->_4.b = 255;
            text->_4.a = element->_5;
            text->_9 = 0x84;
            fn_80253EB4(handle, element, 2, -2);
            break;
        case 6:
            fn_80253E8C(handle, element, 5, &value);
            text = value;
            text->_0 = lbl_8063D488->_14;
            fn_802503D8(0x4400, lbl_8063D488->_14);
            text->_4.r = 255;
            text->_4.g = 255;
            text->_4.b = 255;
            text->_4.a = element->_5;
            text->_9 = 0x84;
            fn_80253EB4(handle, element, 2, -2);
            break;
        case 8:
            fn_80253E8C(handle, element, 5, &value);
            text = value;
            text->_0 = lbl_8063D488->_1C;
            fn_802503D8(0x4401, lbl_8063D488->_1C);
            text->_4.r = 255;
            text->_4.g = 255;
            text->_4.b = 255;
            text->_4.a = element->_5;
            text->_9 = 0x84;
            fn_80253EB4(handle, element, 2, -2);
            break;
    }
}

// TODO Name: gives the corners of the three buttons of the layout 3 to 800598F8.
static void fn_800543C0(s16 handle, Unk802540F8 *element) {
    int id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 0:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(1, &quad);
            break;
        case 1:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(2, &quad);
            break;
        case 2:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(3, &quad);
            break;
    }
}

// TODO Name: FloorModule_MenuTitle::fn_80169E88 calls it with 0 to 3, and fn_80161208 with the index of the save that
// it clears. The argument is probably the index of one of the four saves.
void fn_80054490(int) {}

// TODO Name: called with the opacity of the states 2 to 7 of the title.
void fn_80054494(u8) {}

// Archive of the title, for each language.
/* 0x803FB7BC */ static const u32 lbl_803FB7BC[5] = {1036, 1038, 1040, 1037, 1039};

// Files of that archive, for each language: scene of the button prompt, particles, scene of the background, layout.
/* 0x803FB7D0 */ static const u32 lbl_803FB7D0[4][5] = {
    {0x2BA40400, 0x2BA70400, 0x2BA80400, 0x2BA50400, 0x2BA60400},
    {0x273E0A00, 0x273E0A00, 0x273E0A00, 0x273E0A00, 0x273E0A00},
    {0x215C0400, 0x215C0400, 0x215C0400, 0x215C0400, 0x215C0400},
    {0x278A1A00, 0x278A1A00, 0x278A1A00, 0x278A1A00, 0x278A1A00},
};

// TODO Name: starts a particle from its first frame.
static inline void startParticle(GSparticle *particle) {
    particle->_104 |= (1 << 0);
    particle->_104 &= ~((1 << 1) | (1 << 2));
    particle->_108 = 0.0f;
}

// TODO Name: loads the scene of the title.
void Unk80475338::fn_80054498() {
    Unk80242A00 *target = static_cast<Unk80242A00 *>(GSrenderTarget::findTarget(4));
    mSceneData = static_cast<GSsceneData *>(GScache::getCachedFile(1000, 0x21320400));
    if (mSceneData == NULL) {
        return;
    }
    if (mScene != NULL) {
        fn_80054730();
    }
    if (target != NULL) {
        mPreviousCamera = target->_c;
    } else {
        mPreviousCamera = 0;
    }
    fn_801E34DC(mSceneData, reinterpret_cast<u32>(mSceneData));
    mScene = new GSscene(mSceneData);
    if (mScene == NULL) {
        return;
    }
    mObject = mScene->getObject(0);
    if (mObject != NULL) {
        fn_80203810(mObject);
        GShierarchyModule::fn_80200858(mObject);
        GScamera *camera = mObject->getCamera(0);
        if (target != NULL && camera != NULL) {
            target->_c = reinterpret_cast<u32>(camera);
        }
        mObject->startAnimation(0, 1, 0.0f, 1.0f, false, false, false);
    }
    mIsVisible = TRUE;
    fn_80054994(FALSE);
    mParticle = new GSparticle(GScache::getCachedFile(1000, 0x2B650A00));
    if (mParticle != NULL) {
        mObject->getNode(1)->attachChild(7, mParticle, NULL, 3);
        if (mParticle->get_138() != NULL) {
            mParticle->get_138()->_148 |= (1 << 4);
        }
        if (mParticle->get_138() != NULL) {
            mParticle->get_138()->_148 &= ~(1 << 3);
        }
    }
}

// TODO Name: frees what fn_80054498 loads.
void Unk80475338::fn_80054730() {
    Unk80242A00 *target = static_cast<Unk80242A00 *>(GSrenderTarget::findTarget(4));
    if (mPreviousCamera != 0) {
        target->_c = mPreviousCamera;
        mPreviousCamera = 0;
    }
    if (mScene != NULL) {
        if (mParticle != NULL) {
            delete mParticle;
            mParticle = NULL;
        }
        if (mObject != NULL) {
            GSmenuModule::fn_80203950(mObject);
            mObject = NULL;
        }
        delete mScene;
        mScene = NULL;
    }
    if (mSceneData != NULL) {
        fn_801E37F0(mSceneData);
        mSceneData = NULL;
    }
}

// TODO Name: FloorModule_MenuTitle::fn_80169E88 plays the animations of the title on the object it returns.
GSobject *Unk80475338::fn_800547F4() {
    return mObject;
}

// TODO Name: loads the scene of the button prompt, in the current language.
void Unk80475338::fn_800547FC() {
    if (mButtonScene != NULL) {
        fn_80054914();
    }
    mButtonSceneData = static_cast<GSsceneData *>(GScache::getCachedFile(fn_800552F8(), fn_80055328()));
    if (mButtonSceneData == NULL) {
        return;
    }
    fn_801E34DC(mButtonSceneData, reinterpret_cast<u32>(mButtonSceneData));
    mButtonScene = new GSscene(mButtonSceneData);
    if (mButtonScene == NULL) {
        return;
    }
    mButtonObject = mButtonScene->getObject(0);
    if (mButtonObject != NULL) {
        fn_80203810(mButtonObject);
        GShierarchyModule::fn_80200858(mButtonObject);
        mButtonObject->startAnimation(0, 0, 0.0f, 1.0f, false, false, false);
    }
}

// TODO Name: frees what fn_800547FC loads.
void Unk80475338::fn_80054914() {
    if (mButtonScene != NULL) {
        if (mButtonObject != NULL) {
            GSmenuModule::fn_80203950(mButtonObject);
            mButtonObject = NULL;
        }
        delete mButtonScene;
        mButtonScene = NULL;
    }
    if (mButtonSceneData != NULL) {
        fn_801E37F0(mButtonSceneData);
        mButtonSceneData = NULL;
    }
}

// TODO Name: FloorModule_MenuTitle::fn_80169E88 plays the animations of the button prompt on the object it returns.
GSobject *Unk80475338::fn_8005498C() {
    return mButtonObject;
}

// TODO fn_80054994 is not here yet: it needs a setter for the bit 0 of GSobject::mFlags.
// TODO fn_80054A34 is not here yet: it needs setters for the local scale and translation of GSnull.

// TODO Name: shows the background loaded by fn_80054A34.
void Unk80475338::fn_80054E58() {
    Unk80242A00 *target = static_cast<Unk80242A00 *>(GSrenderTarget::findTarget(2));
    if (mBackgroundState != BACKGROUND_LOADED) {
        return;
    }
    if (target != NULL) {
        mPreviousBackgroundCamera = target->_c;
    } else {
        mPreviousBackgroundCamera = 0;
    }
    if (mBackgroundObject != NULL) {
        GScamera *camera = mBackgroundObject->getCamera(0);
        if (target != NULL && camera != NULL) {
            target->_c = reinterpret_cast<u32>(camera);
        }
    }
    if (mBackgroundScene != NULL) {
        mPreviousScene = GShierarchyModule::getInstance()->getCurrentScene();
        GShierarchyModule::setCurrentScene(mBackgroundScene);
        if (mBackground == 0) {
            if (mBackgroundParticle != NULL) {
                startParticle(mBackgroundParticle);
            }
            lbl_8063F410->_40d = 0;
            lbl_8063F410->_450 = 0.3f;
            if (lbl_8063F410->_418 != 0) {
                lbl_8063F410->_40e = 1;
            } else {
                lbl_8063F410->_40e = 0;
            }
        } else if (mBackground == 3) {
            lbl_8063F410->_40d = 1;
            lbl_8063F410->_431 = 50;
            lbl_8063F410->_42c = 0.8f;
            lbl_8063F410->_430 = 1;
            lbl_8063F410->_434 = 0;
            lbl_8063F410->_450 = 0.6f;
            GSvec2 offset(0.0f, 0.0f);
            lbl_8063F410->_424 = offset;
            if (lbl_8063F410->_418 != 0) {
                lbl_8063F410->_40e = 1;
            } else {
                lbl_8063F410->_40e = 0;
            }
            GSlensFlare::fn_801E4BCC(mLensFlare, true);
        }
    }
    if (mBackgroundObject != NULL) {
        GShierarchyModule::fn_80200594(mBackgroundObject);
    }
    mBackgroundState = BACKGROUND_SHOWN;
}

// TODO Name: frees the background.
void Unk80475338::fn_80055064() {
    Unk80242A00 *target = static_cast<Unk80242A00 *>(GSrenderTarget::findTarget(2));
    if (mPreviousScene != NULL) {
        GShierarchyModule::setCurrentScene(mPreviousScene);
        mPreviousScene = NULL;
    }
    if (mPreviousBackgroundCamera != 0) {
        target->_c = mPreviousBackgroundCamera;
        mPreviousBackgroundCamera = 0;
    }
    if (mBackgroundScene != NULL) {
        if (mBackgroundObject != NULL) {
            GShierarchyModule::fn_80200858(mBackgroundObject);
            if (mBackground == 3) {
                GSlensFlare::fn_801E4A84(mLensFlare);
                mLensFlare = 0;
            }
        }
        delete mBackgroundScene;
        mBackgroundScene = NULL;
        if (mBackground == 3 || mBackground == 0) {
            lbl_8063F410->_40d = 0;
            lbl_8063F410->_40e = 0;
        }
    }
    if (mBackgroundSceneData != NULL) {
        fn_801E37F0(mBackgroundSceneData);
        mBackgroundSceneData = NULL;
    }
    switch (mBackground) {
        case 0:
            if (mBackgroundParticle != NULL) {
                delete mBackgroundParticle;
                mBackgroundParticle = NULL;
            }
            fn_80253DB0(lbl_8040ACB0[6], 2, 0);
            if (lbl_8040ACB0[6] != LAYOUT_NONE) {
                fn_80253CCC(lbl_8040ACB0[6]);
            }
            if (lbl_804753B0[6] != NULL) {
                fn_80055E30(lbl_804753B0[6]);
            }
            lbl_8040ACB0[6] = LAYOUT_NONE;
            lbl_804753B0[6] = NULL;
            fn_80055428();
            break;
        case 1:
            GSfsys::fn_80249890(111);
            GScache::freeFsysCacheEntries(111);
            break;
        case 2:
            GSfsys::fn_80249890(111);
            GScache::freeFsysCacheEntries(111);
            break;
        case 3:
            GSfsys::fn_80249890(1030);
            GScache::freeFsysCacheEntries(1030);
            break;
    }
    mBackgroundState = BACKGROUND_NONE;
}

// TODO Name: FloorModule_MenuTitle::fn_80169E88 and fn_80105298 play the animations of the background on the object it
// returns.
GSobject *Unk80475338::fn_80055278() {
    return mBackgroundObject;
}

// TODO Name: FloorModule_MenuTitle::fn_801698C0 calls it the first time that the title is loaded.
void Unk80475338::fn_80055280() {
    mScene = NULL;
    mButtonScene = NULL;
    mBackgroundScene = NULL;
    mPreviousScene = NULL;
    mObject = NULL;
    mButtonObject = NULL;
    mBackgroundObject = NULL;
    _44 = 0;
    _48 = 0;
    mPreviousCamera = 0;
    mPreviousBackgroundCamera = 0;
    mSceneData = NULL;
    mButtonSceneData = NULL;
    mBackgroundSceneData = NULL;
    mBackgroundParticle = NULL;
    mParticle = NULL;
    mLensFlare = 0;
    mBackground = 0;
    mBackgroundState = BACKGROUND_NONE;
}

// TODO Name: starts the particles of the title from their first frame.
void Unk80475338::fn_800552D8() {
    startParticle(mParticle);
}

// TODO Name: returns the archive of the title in the current language.
u32 Unk80475338::fn_800552F8() {
    return lbl_803FB7BC[fn_80058BA4()];
}

// TODO Name: returns the scene of the button prompt, in the current language.
u32 Unk80475338::fn_80055328() {
    return lbl_803FB7D0[0][fn_80058BA4()];
}

// TODO Name: returns the particles of the archive of the title in the current language.
u32 Unk80475338::fn_80055358() {
    return lbl_803FB7D0[1][fn_80058BA4()];
}

// TODO Name: returns the scene of the background of the archive of the title in the current language.
u32 Unk80475338::fn_8005538C() {
    return lbl_803FB7D0[2][fn_80058BA4()];
}

// TODO Name: returns the layout of the archive of the title in the current language.
u32 Unk80475338::fn_800553C0() {
    return lbl_803FB7D0[3][fn_80058BA4()];
}

// TODO Name: loads the archive of the title in the current language.
void Unk80475338::fn_800553F4() {
    GSfsys::loadFsys(lbl_803FB7BC[fn_80058BA4()]);
}

// TODO Name: frees the archive of the title in the current language.
void Unk80475338::fn_80055428() {
    GScache::freeFsysCacheEntries(lbl_803FB7BC[fn_80058BA4()]);
    GSfsys::fn_80249890(lbl_803FB7BC[fn_80058BA4()]);
}
