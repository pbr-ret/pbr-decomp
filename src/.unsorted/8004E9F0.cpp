#include ".unsorted/8004E9F0.hpp"

#include ".unsorted/801E0810.hpp"
#include ".unsorted/8021FB44.hpp"
#include "decomp.h"
#include "gs/GScache.hpp"
#include "gs/render/GSrenderTarget.hpp"

#include <string.h>

#include "common.hpp"

static inline void registerDecal(Decal *decal) {
    decal->_8 = decal->_unkVirtual_1();
    if (decal->_8) {
        GSrenderTarget::_unkFunc_1(decal->_4);
    }
}

static inline void unregisterDecal(Decal *decal) {
    if (decal->_8) {
        GSrenderTarget::_unkFunc_2(decal->_4);
        decal->_unkVirtual_2();
        decal->_8 = false;
    }
}

Unk8004E9F0::Unk8004E9F0() {
    _00 = NULL;
    _04.r = 0.f;
    _04.g = 0.f;
    _04.b = 0.f;
    _04.a = 0.f;
}

Unk8004E9F0::~Unk8004E9F0() {
    fn_8004EA94();
}

// TODO Name: gives the entry back.
void Unk8004E9F0::fn_8004EA94() {
    if (_00 != NULL) {
        fn_801E0904(_00);
        _00 = NULL;
    }
}

// TODO Name: converts a color to floats.
void Unk8004E9F0::fn_8004EAD8(const GXColor *in, GScolor<f32> *out) {
    out->r = in->r;
    out->g = in->g;
    out->b = in->b;
    out->a = in->a;
}

// TODO Name: converts a color back to bytes.
void Unk8004E9F0::fn_8004EB44(const GScolor<f32> *in, GXColor *out) {
    out->r = in->r;
    out->g = in->g;
    out->b = in->b;
    out->a = in->a;
}

// TODO Name: sets the color.
void Unk8004E9F0::fn_8004EBA0(GXColor *color) {
    fn_8004EAD8(color, &_04);
    if (_00 == NULL) {
        _00 = fn_801E0810(color, 0, 0, false);
    } else {
        fn_801E09DC(_00, color);
    }
}

// TODO Name: moves the color from the one of the entry to another.
void Unk8004E9F0::fn_8004EC0C(GXColor *color, u32 easing, f32 duration) {
    GXColor current;
    if (_00 == NULL) {
        current.r = 0;
        current.g = 0;
        current.b = 0;
        current.a = 0;
        _00 = fn_801E0810(&current, 0, 0, false);
    }
    fn_801E0978(_00, &current);
    GScolor<f32> to;
    fn_8004EAD8(color, &to);
    fn_8004EAD8(&current, &_04);
    _14.fn_8005033C(_04, to, &_04, easing, duration);
}

// TODO Name: stops the animation.
void Unk8004E9F0::fn_8004ECD8() {
    _14.fn_80050388();
}

// TODO Name: per-frame update.
void Unk8004E9F0::fn_8004ECE0(f32 deltaTime) {
    if (_00 != NULL && _14.fn_80050394(deltaTime)) {
        GXColor color;
        fn_8004EB44(&_04, &color);
        fn_801E09DC(_00, &color);
    }
}

Unk8004ED4C::Unk8004ED4C() {
    _4 = NULL;
    _0 = false;
}

Unk8004ED4C::~Unk8004ED4C() {
    fn_8004EDB0();
}

// TODO Name: deletes the decal.
void Unk8004ED4C::fn_8004EDB0() {
    if (_4 != NULL) {
        unregisterDecal(_4);
        delete _4;
        _4 = NULL;
    }
    _0 = false;
}

// TODO Name: whether the slot is in use.
bool Unk8004ED4C::fn_8004EE68() {
    return _0;
}

// TODO Name: creates the decal, facing up, with a texture of the cache.
bool Unk8004ED4C::fn_8004EE70(u32 fsysId, u32 fileId, const GSvec &position, const GSvec2 &size, f32 duration) {
    GStexture *texture = (GStexture *)GScache::getCachedFile(fsysId, fileId);
    if (texture == NULL) {
        return false;
    }
    fn_8004EDB0();
    _4 = new Decal(texture);
    if (_4 == NULL) {
        return false;
    }
    _4->_14 = position;
    _4->fn_80220504(GSvec(0.f, 1.f, 0.f));
    _4->_44 = 0.f;
    _4->_48 = size;
    _4->_74 = duration;
    registerDecal(_4);
    _0 = true;
    return true;
}

// TODO Name: per-frame update, deletes the decal once its time is over.
void Unk8004ED4C::fn_8004EFE4(f32) {
    if (fn_8004EE68() && _4->_70 <= 0.f) {
        _0 = false;
        if (_4 != NULL) {
            unregisterDecal(_4);
            delete _4;
            _4 = NULL;
        }
    }
}

Unk8004F0BC::Unk8004F0BC() {
    memset(_100, 0, sizeof(_100));
    memset(_000, 0, sizeof(_000));
    _180 = 60.f;
}

// TODO Name: resets the table and registers its first texture.
void Unk8004F0BC::fn_8004F12C() {
    memset(_100, 0, sizeof(_100));
    memset(_000, 0, sizeof(_000));
    _180 = 60.f;
    fn_8004F190(0xC, 0x119C0C00);
}

// TODO Name: registers a texture; returns its number from 1, or 0 when the table is full.
u32 Unk8004F0BC::fn_8004F190(u32 fsysId, u32 fileId) {
    for (u32 i = 0; i < ARRAY_LENGTH(_100); i++) {
        if (_100[i]._0 == 0) {
            _100[i]._0 = fsysId;
            _100[i]._4 = fileId;
            return i + 1;
        }
    }
    return 0;
}

// TODO Name: shows a decal in the first free slot; returns the number of the slot from 1, or 0.
u32 Unk8004F0BC::fn_8004F1D8(u32 texture, const GSvec &position, const GSvec2 &size) {
    // The check lets 0 through and rejects the last two textures, 15 and 16.
    if (texture != 0 && texture >= ARRAY_LENGTH(_100) - 1) {
        return 0;
    }
    Unk_100 *entry = &_100[texture - 1];
    if (GScache::getCachedFile(entry->_0, entry->_4) == NULL) {
        return 0;
    }
    for (u32 i = 0; i < ARRAY_LENGTH(_000); i++) {
        if (!_000[i].fn_8004EE68()) {
            _000[i].fn_8004EE70(entry->_0, entry->_4, position, size, _180);
            return i + 1;
        }
    }
    return 0;
}

// TODO Name: per-frame update.
void Unk8004F0BC::fn_8004F2A4(f32 deltaTime) {
    for (u32 i = 0; i < ARRAY_LENGTH(_000); i++) {
        _000[i].fn_8004EFE4(deltaTime);
    }
}

// TODO Name: deletes every decal.
void Unk8004F0BC::fn_8004F300() {
    for (u32 i = 0; i < ARRAY_LENGTH(_000); i++) {
        if (_000[i].fn_8004EE68()) {
            _000[i].fn_8004EDB0();
        }
    }
}
