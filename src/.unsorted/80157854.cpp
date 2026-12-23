#include ".unsorted/80157854.hpp"

#include ".unsorted/8000748C.hpp"
#include ".unsorted/800097D8.hpp"
#include ".unsorted/8000ADC0.hpp"
#include ".unsorted/80032FE8.hpp"
#include ".unsorted/8005018C.hpp"
#include ".unsorted/800559D4.hpp"
#include ".unsorted/800598F8.hpp"
#include ".unsorted/80162784.hpp"
#include ".unsorted/801FB42C.hpp"
#include ".unsorted/80225E44.hpp"
#include ".unsorted/8024052C.hpp"
#include ".unsorted/8025716C.hpp"
#include "gs/GScache.hpp"
#include "gs/GSfsys.hpp"
#include "gs/GShierarchyModule.hpp"
#include "gs/GSinput.hpp"
#include "gs/GSobject.hpp"
#include "gs/GSrender.hpp"
#include "gs/GSscene.hpp"
#include "gs/scene/GScamera.hpp"
#include "gs/scene/GSparticle.hpp"

#include "common.hpp"

extern GScamera *lbl_80496754[3];
extern f32 lbl_8063D988;

/* 0x80487568 */ static FloorModule_Ending lbl_80487568;
/* 0x80487594 */ static Unk80225E44 lbl_80487594(0xC1C, &lbl_80487568);

// TODO Does nothing.
void fn_80157854() {}

FloorModule_Ending::FloorModule_Ending()
    : mState(STATE_NONE),
      _08(NULL),
      _0C(NULL),
      _10(NULL),
      _14(NULL),
      _18(NULL),
      _1C(false),
      _1D(false) {}

FloorModule_Ending::~FloorModule_Ending() {}

void FloorModule_Ending::fn_8000A810(u32 floorId, u32) {
    mState = STATE_NONE;
    fn_800097F0();
    _1D = true;
}

// TODO Shows or hides the objects of the scene _08.
void FloorModule_Ending::fn_80157908(bool visible) {
    u16 i;
    u32 count = _08->getObjectCount();
    for (i = 0; i < count; i++) {
        GSobject *object = _08->getObject(i);
        if (object != NULL) {
            object->setFlag0(visible);
        }
    }
}

// TODO Loads the scenes and the particles.
void FloorModule_Ending::fn_8000A814(u32 floorId, u32) {
    mState = STATE_NONE;
    GSrenderTarget *renderTarget = GSrenderTarget::findTarget(2);
    do {
        if (renderTarget == NULL) {
            break;
        }
        Unk80242A00 *target = static_cast<Unk80242A00 *>(renderTarget);
        if (!GSfsys::loadFsys(0x407)) {
            break;
        }
        GSsceneData *data = static_cast<GSsceneData *>(GScache::getCachedFile(0x407, 0xB510400));
        if (data == NULL) {
            break;
        }
        _08 = new GSscene(data);
        if (_08 == NULL) {
            break;
        }
        fn_80157908(false);
        GShierarchyModule::setCurrentScene(_08);

        data = static_cast<GSsceneData *>(GScache::getCachedFile(0x407, 0x27310400));
        if (data == NULL) {
            break;
        }
        _0C = new GSscene(data);
        if (_0C == NULL) {
            break;
        }
        if (_0C->getObjectCount() == 0) {
            break;
        }
        _10 = _0C->getObject(0);
        if (_10 == NULL) {
            break;
        }
        _10->setFlag0(false);
        _14 = _10->getCamera(0);
        if (_14 == NULL) {
            break;
        }
        target->setCamera(_14);

        void *file = GScache::getCachedFile(0x407, 0x27320A00);
        if (file == NULL) {
            break;
        }
        _18 = new GSparticle(file);
        if (_18 == NULL) {
            break;
        }
        _18->setFlag1(false);
        _18->stop(0.0f);
        fn_8000B2D0(0xD);
        mState = STATE_START;
        if (fn_80162A90(0x27C) == 3) {
            fn_800097D8();
            _1D = false;
        }
        return;
    } while (false);
    mState = STATE_EXIT;
}

void FloorModule_Ending::fn_8000A91C(u32 floorId, u32) {
    if (GSrender::sInstance->_unkCondition1()) {
        return;
    }
    s32 oldState = mState;
    if (fn_80162A90(0x27C) == 3 && mState != STATE_WAIT_EXIT && mState != STATE_NONE) {
        s32 count = GSinput::getMaxDevices();
        for (u8 i = 0; i < count; i++) {
            if (fn_80059A6C(0x4000000, i, i, 1)) {
                mState = STATE_EXIT;
                if (fn_8000B4C0(0xD)) {
                    fn_8000B46C(0xD, 0.5f + 60.0f * lbl_8063D988);
                }
                break;
            }
        }
    }

    switch (mState) {
        case STATE_NONE: break;
        case STATE_START:
            fn_80157908(true);
            _10->setFlag0(true);
            _10->startAnimation(0, 0, 0.0f, 1.0f, false, false, false);
            fn_8005018C(1, 1.5f);
            if (_18 != NULL) {
                _18->setFlag1(true);
                _18->start(0.0f);
            }
            fn_8000B170(0xD, 0, 1.0f);
            mState = STATE_PLAY;
            break;
        case STATE_PLAY: {
            bool playing = false;
            if (_18 != NULL && _18->_unkCondition1()) {
                playing = true;
            }
            if (_10->fn_801F5DB4() && !_10->fn_801F5F4C()) {
                playing = true;
            }
            if (!playing) {
                delete _18;
                _18 = NULL;
                mState = STATE_FADE_OUT;
            }
            break;
        }
        case STATE_FADE_OUT:
            fn_8005018C(2, 1.5f);
            mState = STATE_WAIT_FADE_OUT;
            break;
        case STATE_WAIT_FADE_OUT:
            if (fn_800502BC()) {
                fn_8005018C(1, 1.5f);
                fn_80157908(false);
                mState = STATE_START_MOVIE;
            }
            break;
        case STATE_START_MOVIE:
            fn_8000B46C(0xD, 0);
            fn_80259798(0x1F5, true, false, false, NULL);
            fn_802598A0(0x1F5);
            fn_80007500();
            _1C = true;
            mState = STATE_WAIT_MOVIE;
            break;
        case STATE_WAIT_MOVIE:
            if (!fn_802598D8(0x1F5)) {
                fn_80259844(0x1F5);
                _1C = false;
                mState = STATE_EXIT;
            }
            break;
        case STATE_EXIT:
            if (oldState != STATE_FADE_OUT && oldState != STATE_WAIT_FADE_OUT) {
                fn_8005018C(2, 1.5f);
            }
            mState = STATE_WAIT_EXIT;
            break;
        case STATE_WAIT_EXIT:
            if (fn_800502BC()) {
                fn_800074E8();
                if (fn_80162A90(0x27C) == 3) {
                    fn_80162940(0x199, 1, TRUE);
                    fn_80056274();
                    lbl_8063F640->fn_802267A8(0x834);
                } else {
                    lbl_8063F640->fn_802267A8(2000);
                }
                mState = STATE_NONE;
            }
            break;
    }
}

void FloorModule_Ending::fn_8000A95C(u32 floorId, u32) {
    if (_1D) {
        fn_800097D8();
        _1D = false;
    }
    Unk80242A00 *target = static_cast<Unk80242A00 *>(GSrenderTarget::findTarget(2));
    if (target != NULL) {
        target->setCamera(lbl_80496754[1]);
    }
    if (lbl_8063F410->_468) {
        fn_801FEF68(lbl_8063F410);
    }
    if (_1C) {
        fn_80259844(0x1F5);
        _1C = false;
    }
    if (_18 != NULL) {
        delete _18;
        _18 = NULL;
    }
    if (_0C != NULL) {
        delete _0C;
        _0C = NULL;
        _10 = NULL;
        _14 = NULL;
    }
    if (_08 != NULL) {
        delete _08;
        _08 = NULL;
    }
    GSfsys::fn_80249890(0x407);
    GScache::freeFsysCacheEntries(0x407);
    mState = STATE_NONE;
}

void FloorModule_Ending::fn_8000A9B4(u32 floorId, u32) {
    mState = STATE_NONE;
}
