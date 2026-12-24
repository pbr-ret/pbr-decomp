#include ".unsorted/80050324.hpp"

#include ".unsorted/800559D4.hpp"
#include ".unsorted/8005A588.hpp"
#include ".unsorted/801E07E8.hpp"
#include "gs/GSinput.hpp"
#include "gs/GSmath.hpp"
#include "gs/GSrender.hpp"
#include "main.hpp"

#include <math.h>
#include <revolution.h>

#include "common.hpp"

// TODO Replace with proper imports
extern "C" {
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

extern "C" {

extern u8 lbl_8040AEA4[];

void fn_80052060(u8 *p) {
    *(u8 **)(p + 0x0) = lbl_8040AEA4;
}
void fn_800520B0(void) {}
void fn_8005376C(void) {}
void fn_80054154(void) {}
void fn_80054490(void) {}
void fn_80054494(void) {}
u32 fn_800547F4(u8 *p) {
    return *(u32 *)(p + 0x38);
}
u32 fn_8005498C(u8 *p) {
    return *(u32 *)(p + 0x40);
}
}

GSobject *Unk80475338::fn_80055278() {
    return _3c;
}

extern "C" {
s32 fn_80055474(void) {
    return 0;
}
}
