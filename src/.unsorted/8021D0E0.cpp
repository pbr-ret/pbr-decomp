#include ".unsorted/8021D0E0.hpp"

#include "gs/GSrender.hpp"
#include "gs/render/GSrenderTarget.hpp"

#include "common.hpp"

extern GSrenderTarget *lbl_8063F730; // the current render target

/* 0x8063F550 */ static GSeffect *lbl_8063F550; // the first effect

GSeffect::GSeffect() {
    _0 = NULL;
    _4 = 0;
    _8 = false;

    if (lbl_8063F550) {
        GSeffect *effect = lbl_8063F550;
        while (effect->_0) {
            effect = effect->_0;
        }
        effect->_0 = this;
    } else {
        lbl_8063F550 = this;
    }
}

bool GSeffect::_unkVirtual_1() {
    return true;
}

void GSeffect::_unkVirtual_2() {}

bool GSeffect::_unkVirtual_3(f32 deltaTime) {
    return true;
}

void GSeffect::_unkVirtual_4(GScamera *camera) {}

GSeffect::~GSeffect() {
    GSeffect *effect = lbl_8063F550;
    if (effect == this) {
        lbl_8063F550 = _0;
    } else {
        while (effect) {
            if (effect->_0 == this) {
                break;
            }
            effect = effect->_0;
        }
        effect->_0 = _0;
    }
    _0 = NULL;
}

// TODO Name; turns the effect off.
inline void GSeffect::stop() {
    if (_8) {
        GSrenderTarget::_unkFunc_2(_4);
        _unkVirtual_2();
        _8 = false;
    }
}

// TODO Updates the effects that are on, and turns those off that have ended.
void fn_8021D1D0(f32 deltaTime) {
    for (GSeffect *effect = lbl_8063F550; effect; effect = effect->_0) {
        if (effect->_8 && !effect->_unkVirtual_3(deltaTime)) {
            effect->stop();
        }
    }
}

// TODO Draws the effects of the current render target, without fog.
void fn_8021D294(GScamera *camera) {
    bool fog = GSrender::sInstance->isFogEnabled();
    if (fog) {
        GSrender::sInstance->setFogEnabled(false);
    }

    for (GSeffect *effect = lbl_8063F550; effect; effect = effect->_0) {
        if (effect->_8) {
            u32 key;
            if (!lbl_8063F730) {
                key = 0;
            } else {
                key = lbl_8063F730->fn_getCurrentKey();
            }
            if (effect->_4 == key) {
                effect->_unkVirtual_4(camera);
            }
        }
    }

    if (fog) {
        GSrender::sInstance->setFogEnabled(true);
    }
}
