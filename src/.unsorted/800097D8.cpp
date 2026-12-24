#include ".unsorted/800097D8.hpp"

#include ".unsorted/8000ADC0.hpp"
#include ".unsorted/80104354.hpp"
#include ".unsorted/80162784.hpp"
#include ".unsorted/80162B70.hpp"
#include ".unsorted/80226364.hpp"
#include ".unsorted/8025716C.hpp"
#include "gs/GSfile.hpp"
#include "gs/GSinput.hpp"
#include "gs/GSmem.hpp"
#include "gs/GSrender.hpp"
#include "main.hpp"
#include <nw4r/snd/snd_AxManager.h>
#include <nw4r/snd/snd_SoundSystem.h>

#include <revolution/ai.h>
#include <revolution/gx.h>
#include <revolution/mtx.h>
#include <revolution/os.h>
#include <revolution/sc.h>
#include <string.h>

#include "common.hpp"

extern f32 lbl_8063D988;

/* 0x8063D2D8 */ static f32 lbl_8063D2D8 = 228.f;
/* 0x8063D2DC */ static f32 lbl_8063D2DC = 408.f;
/* 0x803FB718 */ static const char lbl_803FB718[] = "hb/HomeButton2";
/* 0x803FB728 */ static const char lbl_803FB728[] = "hb/HomeButton2";
/* 0x8063E930 */ static Unk800097D8 *lbl_8063E930;
/* 0x8063E934 */ static BOOL lbl_8063E934;

// TODO Name: clears _03 of the object and returns its old value.
u8 fn_800097D8() {
    if (lbl_8063E930 != NULL) {
        return fn_80009D78(lbl_8063E930);
    }
    return 1;
}

// TODO Name: sets _03 of the object, which forbids the menu, and returns its old value.
u8 fn_800097F0() {
    if (lbl_8063E930 != NULL) {
        return fn_80009D94(lbl_8063E930);
    }
    return 1;
}

// TODO Name: sets _04, which forbids the menu.
void fn_80009808(u8 arg0) {
    if (lbl_8063E930 != NULL) {
        lbl_8063E930->_04 = arg0;
    }
}

// TODO Name: returns _04.
u32 fn_8000981C() {
    if (lbl_8063E930 != NULL) {
        return lbl_8063E930->_04;
    }
    return 0;
}

// TODO Name: returns whether the menu is open.
u32 fn_80009838() {
    if (lbl_8063E930 != NULL) {
        return lbl_8063E930->_01;
    }
    return 0;
}

// TODO Name: returns whether the menu may open.
BOOL fn_80009854() {
    if (lbl_8063E930 == NULL) {
        return FALSE;
    }
    if (fn_80162B70() != 0 || fn_80162A90(0x261) == 3 || fn_80162A90(0x261) == 4 || lbl_8063E930->_03 ||
        lbl_8063E930->_04 || (lbl_8063F640 != NULL && lbl_8063F640->_14) || lbl_8063E904 != 0) {
        return FALSE;
    }
    return TRUE;
}

// TODO Name: asks the open menu to close for a reset (0) or for the power button (1).
void fn_800098FC(BOOL arg0) {
    if (lbl_8063E930 != NULL) {
        if (lbl_8063E930->_05 || lbl_8063E930->_06) {
            return;
        }
        if (arg0) {
            lbl_8063E930->_06 = arg0;
        }
        lbl_8063E930->_05 = 1;
    }
    lbl_8063E930->_07 = 1;
}

Unk800097D8::Unk800097D8() {
    _03 = 0;
    _00 = 0;
    _04 = 0;
    _01 = 0;
    _02 = 0;
    _05 = 0;
    _06 = 0;
    _08 = 1;
    _07 = 0;
    _18 = 1.f;
    _0D = 0;
    _0E = 0;
    _10 = 0;
    _14 = 0;
    _0C = 0;
    _D0 = NULL;
    memset(&_20, 0, sizeof(_20));
    memset(_60, 0, sizeof(_60));
    fn_80009DC8(this);
}

// TODO Name: sets the projection for 16:9 (1) or 4:3 (0).
void fn_800099EC(Unk800097D8 *, u8 arg1) {
    Mtx44 projection;
    if (GSvideo::getInstance()->mVideoFmt == VI_PAL) {
        lbl_8063D2DC = 400.f;
    }
    if (arg1) {
        C_MTXOrtho(projection, lbl_8063D2D8, -lbl_8063D2D8, -lbl_8063D2DC, lbl_8063D2DC, 0.f, 500.f);
    } else {
        C_MTXOrtho(projection, 228.f, -228.f, -304.f, 304.f, 0.f, 500.f);
    }
    GXSetProjection(projection, GX_ORTHOGRAPHIC);
}

// TODO Name: sets the GX state for the menu.
void fn_80009A78(Unk800097D8 *) {
    GXClearVtxDesc();
    GXSetVtxAttrFmt(GX_VTXFMT4, GX_VA_POS, GX_POS_XY, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT4, GX_VA_CLR0, GX_CLR_RGB, GX_RGB8, 0);
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetBlendMode(GX_BM_NONE, GX_BL_ZERO, GX_BL_ZERO, GX_LO_CLEAR);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetCurrentMtx(GX_PNMTX1);
}

// TODO Name: draws the icon with this alpha.
void fn_80009B44(Unk800097D8 *obj, u8 alpha) {
    GXClearVtxDesc();
    GXSetVtxAttrFmt(GX_VTXFMT5, GX_VA_POS, GX_POS_XY, GX_S16, 0);
    GXSetVtxAttrFmt(GX_VTXFMT5, GX_VA_TEX0, GX_TEX_ST, GX_S16, 0);
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetNumTevStages(1);
    GXSetTevColor(GX_TEVREG0, (GXColor){255, 255, 255, alpha});
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_A0, GX_CA_TEXA, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZMode(GX_FALSE, GX_LEQUAL, GX_FALSE);
    GXSetCurrentMtx(GX_PNMTX1);
    GXTexObj texture;
    TPLGetGXTexObjFromPalette(obj->_1C, &texture, 0);
    GXLoadTexObj(&texture, GX_TEXMAP0);
    GXBegin(GX_QUADS, GX_VTXFMT5, 4);
    GXPosition2s16(-256, 132);
    GXTexCoord2s16(0, 1);
    GXPosition2s16(-256, 188);
    GXTexCoord2s16(0, 0);
    GXPosition2s16(-200, 188);
    GXTexCoord2s16(1, 0);
    GXPosition2s16(-200, 132);
    GXTexCoord2s16(1, 1);
    GXEnd();
}

// TODO Name: clears _03 and returns its old value.
u8 fn_80009D78(Unk800097D8 *obj) {
    u8 old = obj->_03;
    if (old) {
        obj->_03 = 0;
    }
    return old;
}

// TODO Name: sets _03 and returns its old value.
u8 fn_80009D94(Unk800097D8 *obj) {
    u8 old = obj->_03;
    if (!old) {
        obj->_03 = 1;
    }
    return old;
}

// TODO Name: sound callback of the menu. It only keeps its second argument.
s32 fn_80009DB0(s32, s32 arg1) {
    if (lbl_8063E930 != NULL) {
        lbl_8063E930->_0D = arg1;
    }
    return 0;
}

// TODO Name: clears the position and the device type of each controller.
void fn_80009DC8(Unk800097D8 *obj) {
    for (int i = 0; i < WPAD_MAX_CONTROLLERS; i++) {
        obj->_60[i]._4 = 0.f;
        obj->_60[i]._8 = 0.f;
        obj->_60[i]._C = 0;
    }
}

// TODO Name: loads the files of the menu in the console language, and the icon.
void fn_80009E04(Unk800097D8 *obj, Unk80009E04 *info) {
    char path[32];
    strcpy(path, lbl_803FB718);
    info->_1C = SCGetLanguage();
    switch (info->_1C) {
        case SC_LANG_JAPANESE: strcat(path, "/homeBtn.arc"); break;
        case SC_LANG_ENGLISH:  strcat(path, "/homeBtn_ENG.arc"); break;
        case SC_LANG_GERMAN:   strcat(path, "/homeBtn_GER.arc"); break;
        case SC_LANG_FRENCH:   strcat(path, "/homeBtn_FRA.arc"); break;
        case SC_LANG_SPANISH:  strcat(path, "/homeBtn_SPA.arc"); break;
        case SC_LANG_ITALIAN:  strcat(path, "/homeBtn_ITA.arc"); break;
        case SC_LANG_DUTCH:    strcat(path, "/homeBtn_NED.arc"); break;
        default:
            info->_1C = SC_LANG_JAPANESE;
            strcat(path, "/homeBtn.arc");
            break;
    }
    info->_00 = GSfile::loadFileOnHeap(path, gUnkHeap2, NULL);
    strcpy(path, lbl_803FB718);
    strcat(path, "/SpeakerSe.arc");
    info->_04 = GSfile::loadFileOnHeap(path, gUnkHeap2, NULL);
    strcpy(path, lbl_803FB718);
    strcat(path, "/home.csv");
    info->_08 = GSfile::loadFileOnHeap(path, gUnkHeap2, NULL);
    strcpy(path, lbl_803FB718);
    strcat(path, "/config.txt");
    info->_0C = GSfile::loadFileOnHeap(path, gUnkHeap2, NULL);
    info->_14 = fn_80009DB0;
    info->_18 = 0;
    info->_20 = 0;
    info->_34 = 1.3f;
    info->_38 = 1.f;
    info->_30 = 1.f;
    strcpy(path, lbl_803FB718);
    strcat(path, "/homeBtnIcon.tpl");
    obj->_1C = (TPLPalette *)GSfile::loadFileOnHeap(path, gUnkHeap2, NULL);
    TPLBind(obj->_1C);
}

// TODO Name: gives the menu its sound archive.
void fn_8000A008(Unk800097D8 *) {
    char path[32];
    strcpy(path, lbl_803FB728);
    strcat(path, "/HomeButtonSe.brsar");
    void *buffer = GSmem::allocFromHeapAndClear(gUnkHeap2, 0x80000);
    fn_8039A408(path, buffer, 0x80000);
}

// TODO Name: loads and creates the menu.
void fn_8000A060(Unk800097D8 *obj) {
    if (GSrender::sInstance->get_7a()) {
        obj->_02 = 1;
    }
    fn_80009E04(obj, &obj->_20);
    MEMInitAllocatorForExpHeap(&obj->_A0, gUnkHeap2, 32);
    obj->_20._10 = NULL;
    obj->_20._3C = &obj->_A0;
    obj->_20._2C = 0;
    fn_8039A080(&obj->_20);
    fn_8000A008(obj);
    fn_8039A3E8(obj->_02);
    obj->_00 = 1;
}

// TODO Name: updates the menu: opens it, reads its buttons, and leaves the game or resumes it.
// TODO Does not match yet: the game also clears GSvideo::mHomeMenuActive before the call to fn_8000B8C4, and sets it
// before the call to fn_8000705C. This member is protected and has no setter (0x448 bytes instead of 0x45C).
void fn_8000A0F0(Unk800097D8 *obj) {
    if (!obj->_00) {
        return;
    }
    if (!lbl_8063E934) {
        lbl_8063E934 = OSGetResetButtonState();
    }
    s32 deviceCount = GSinput::getMaxDevices();
    int i;
    for (i = 0; i < deviceCount; i++) {
        GSinputDevice *device = GSinput::getDevice(i);
        if (device != NULL) {
            obj->_B0[i] = WPADProbe(i, &obj->_C0[i]);
            if (obj->_B0[i] == WPAD_ERR_NONE || obj->_B0[i] == WPAD_ERR_BUSY || obj->_B0[i] == WPAD_ERR_TRANSFER) {
                obj->_60[i]._0 = device->mSamplingBufs;
            } else {
                obj->_60[i]._0 = NULL;
            }
        }
    }
    if (obj->_07) {
        obj->_07 = 0;
        fn_8039A3F4();
    }
    if (obj->_01) {
        for (i = 0; i < deviceCount; i++) {
            GSinputDevice *device = GSinput::getDevice(i);
            if (device != NULL && device->mLastError == 0 && device->mDataSetsRead > 0 && obj->_60[i]._0 != NULL &&
                obj->_60[i]._C == WPAD_DEV_CLASSIC) {
                obj->_60[i]._C = 0;
            }
        }
        if (fn_8039A258(obj->_60) >= 0) {
            s32 button = fn_8039A3C8();
            fn_8039A3FC();
            if (obj->_D0 != NULL) {
                obj->_D0->fn_80116358(button, fn_8039A3FC() != 0);
            }
            switch (button) {
                case 1:
                case 2:
                    fn_8039A4EC();
                    if (obj->_06) {
                        obj->_01 = 0;
                        fn_80007338();
                    } else {
                        fn_8039A1A8();
                        GSinput::fn_802448BC();
                        GSfile::disableAsyncCallbacks();
                        OSSetIdleFunction(NULL, NULL, NULL, 0);
                        nw4r::snd::SoundSystem::PrepareReset();
                        nw4r::snd::SoundSystem::WaitForResetReady();
                        AIRegisterDMACallback(NULL);
                        GSrender::sInstance->fn_802310C0();
                        if (button == 1) {
                            OSReturnToMenu();
                        } else {
                            OSRestart(0);
                        }
                    }
                    break;
                default:
                    for (i = 0; i < deviceCount; i++) {
                        GSinputDevice *device = GSinput::getDevice(i);
                        if (device != NULL) {
                            device->resetData();
                        }
                    }
                    fn_80007070();
                    fn_8000B8C4();
                    fn_8000B538((int)(0.5f + 10.f * lbl_8063D988));
                    fn_8000B748(obj->_18);
                    fn_80259934();
                    GSdvdError error = GSfile::getCurrentError();
                    if (error != 0) {
                        fn_80007090(error);
                    }
                    GSfile::setErrorCallbacks(fn_80007090, fn_80007164);
                    break;
            }
            if (!obj->_08) {
                GSinputManager::sInstance->disableAllChannels();
            }
            obj->_01 = 0;
        }
        fn_8039A520();
        return;
    }
    for (i = 0; i < deviceCount; i++) {
        GSinputDevice *device = GSinput::getDevice(i);
        if (device != NULL) {
            u32 held = device->mButtons;
            u32 pressed = device->mButtonsDown;
            if (held == WPAD_BUTTON_HOME && pressed == WPAD_BUTTON_HOME) {
                if (fn_80162B70() != 0 || fn_80162A90(0x261) == 3 || fn_80162A90(0x261) == 4 || obj->_03 || obj->_04 ||
                    lbl_8063F640->_14 || lbl_8063E904 != 0) {
                    if (!obj->_0C) {
                        obj->_0E = 0;
                        obj->_10 = OSGetTick();
                        obj->_0C = 1;
                    }
                } else {
                    obj->_60[i]._C = obj->_60[i]._0->dev_type;
                    if (obj->_D0 != NULL) {
                        obj->_D0->fn_80116344(i);
                    }
                    obj->_18 = fn_8000B848();
                    fn_8000B748(0.f);
                    fn_8000B500((int)(0.5f + 10.f * lbl_8063D988));
                    fn_8000B860();
                    fn_80259930();
                    fn_8000705C();
                    obj->_08 = GSinput::getDevice(0)->mEnabled;
                    GSinputManager::sInstance->enableAllChannels();
                    fn_8039A22C();
                    obj->_01 = 1;
                    GSfile::setErrorCallbacks(NULL, NULL);
                    return;
                }
            }
        }
    }
}

// TODO Name: draws the menu or the icon.
void fn_8000A54C(Unk800097D8 *obj) {
    if (!obj->_00) {
        return;
    }
    if (obj->_01) {
        fn_800099EC(obj, obj->_02);
        GXSetCullMode(GX_CULL_NONE);
        Mtx view;
        PSMTXIdentity(view);
        GXLoadPosMtxImm(view, GX_PNMTX1);
        fn_80009A78(obj);
        fn_8039A29C();
        GSrender::sInstance->fn_8023A95C();
    } else if (obj->_0C) {
        fn_800099EC(obj, obj->_02);
        GXSetCullMode(GX_CULL_NONE);
        Mtx view;
        PSMTXIdentity(view);
        GXLoadPosMtxImm(view, GX_PNMTX1);
        fn_80009A78(obj);
        f32 elapsed = OSTicksToMilliseconds(OSGetTick() - obj->_10);
        switch (obj->_0E) {
            case 0:
                obj->_14 = 255.9f * (elapsed / 250.f);
                if (elapsed >= 250.f) {
                    obj->_10 = OSGetTick();
                    obj->_0E = 1;
                    obj->_14 = 255;
                }
                break;
            case 1:
                if (elapsed >= 1000.f) {
                    obj->_10 = OSGetTick();
                    obj->_0E = 2;
                }
                break;
            case 2:
                obj->_14 = 255.9f * ((250.f - elapsed) / 250.f);
                if (elapsed >= 250.f) {
                    obj->_14 = 0;
                    obj->_0C = 0;
                }
                break;
        }
        fn_80009B44(obj, obj->_14);
        GSrender::sInstance->fn_8023A95C();
    }
}

// TODO Name: sets _D0.
void fn_8000A72C(Unk800097D8 *obj, HomeButtonListener *arg1) {
    obj->_D0 = arg1;
}

// TODO Name: returns the object.
Unk800097D8 *fn_8000A734() {
    return lbl_8063E930;
}

// TODO Name: creates the object. fn_80006A88 calls it once, when the game starts.
void fn_8000A73C() {
    lbl_8063E930 = new Unk800097D8;
    if (lbl_8063E930 != NULL) {
        fn_8000A060(lbl_8063E930);
    }
}

// TODO Name: updates the object. fn_80006A88 stores this function in the GSrender object.
void fn_8000A77C() {
    if (lbl_8063E930 != NULL) {
        fn_8000A0F0(lbl_8063E930);
    }
}

// TODO Name: draws the object. fn_80006A88 stores this function in the GSrender object.
void fn_8000A790() {
    if (lbl_8063E930 != NULL) {
        fn_8000A54C(lbl_8063E930);
    }
}
