#include "gs/scene/GSlensFlare.hpp"

#include ".unsorted/801FA38C.hpp"
#include "gs/GSmath.hpp"
#include "gs/GSmem.hpp"
#include "gs/GSrender.hpp"
#include "gs/render/GSmodelViewStack.hpp"
#include "gs/render/GSrenderPass.hpp"
#include "gs/render/GSrenderTarget.hpp"
#include "gs/render/GStexture.hpp"
#include "gs/scene/GScamera.hpp"
#include "gs/scene/GSnull.hpp"

#include <revolution.h>

#include "common.hpp"

#define MAX_LENS_FLARES 4
#define OCCLUSION_SAMPLES 20

extern "C" {
f32 *fn_802352BC(GSrender *render);
s32 fn_80232D24(GSrender *render, GSvec *screenPos, const GSvec *pos, s32 arg3);
void fn_80234BF8(GSrender *render, f32 left, f32 top, f32 right, f32 bottom, f32 near, f32 far);
void fn_802380BC(GSrender *render, GSvertexFormat *format);
void fn_8023E36C(GStexture *texture, GXTexWrapMode wrapS, GXTexWrapMode wrapT);
}

/* 0x804918C0 */ static _UnkLensFlareStruct_1 *lbl_804918C0[MAX_LENS_FLARES];

// TODO(samm) #define the start of logical memory somewhere
template <typename T>
static inline void fixPointer(T **pointer, u32 baseAddr) {
    if (baseAddr && *pointer && (u32)*pointer < 0x80000000) {
        *pointer = (T *)((u32)*pointer + baseAddr);
    }
}

static _UnkLensFlareStruct_1 *fn_801E474C(_UnkLensFlareData_1 *data) {
    _UnkLensFlareStruct_1 *flare = new _UnkLensFlareStruct_1();
    if (!flare) {
        return NULL;
    }

    flare->mData = data;
    if (data->mMagic != LENS_FLARE_MAGIC) {
        delete flare;
        return NULL;
    }

    flare->mElements = (_UnkLensFlareData_2 *)(data + 1);
    _UnkLensFlareData_3 *texEntry = (_UnkLensFlareData_3 *)(flare->mElements + flare->mData->mElementCount);
    GStexture *texture;
    for (s32 i = 0; i < flare->mData->mTextureCount; i++) {
        fixPointer(&texEntry->mTexture, (u32)data);

        texture = fn_8023D6CC(texEntry->mTexture);
        if (!texture) {
            delete flare;
            return NULL;
        }

        fn_8023E3C8(texture, GX_NEAR_MIP_NEAR, GX_NEAR_MIP_NEAR, 0);
        flare->mTextures[texEntry->mIndex] = texture;
        texEntry++;
    }

    flare->_18 = 1.f;
    return flare;
}

GSlensFlare *GSlensFlare::sInstance;

GSlensFlare::GSlensFlare() : GSrenderModule("lens flare"), _10(0), _14(0) {
    sInstance = this;
}

GSlensFlare::~GSlensFlare() {
    sInstance = NULL;
}

s32 GSlensFlare::fn_801E4970(_UnkLensFlareData_1 *data) {
    if (!data) {
        return 0;
    }

    for (s32 i = 0; i < MAX_LENS_FLARES; i++) {
        _UnkLensFlareStruct_1 *flare = lbl_804918C0[i];
        if (!flare || flare->mData == data) {
            if (!flare) {
                flare = fn_801E474C(data);
            }
            if (flare) {
                lbl_804918C0[i] = flare;
                flare->mRefCount++;

                GSrenderTarget::_unkFunc_1(sInstance->_14);
                if ((flare->mData->mFlags & LENS_FLARE_FLAG_8)) {
                    GSrenderTarget::_unkFunc_1(sInstance->_10);
                }
                return i + 1;
            }
            return 0;
        }
    }
    return 0;
}

void GSlensFlare::fn_801E4A84(s32 handle) {
    if (!handle) {
        return;
    }

    handle--;
    _UnkLensFlareStruct_1 *flare = lbl_804918C0[handle];
    if (!flare) {
        return;
    }

    flare->mRefCount--;

    GSrenderTarget::_unkFunc_2(sInstance->_14);
    if ((flare->mData->mFlags & LENS_FLARE_FLAG_8)) {
        GSrenderTarget::_unkFunc_2(sInstance->_10);
    }

    if (flare->mRefCount == 0) {
        delete flare;
        lbl_804918C0[handle] = NULL;
    }
}

void GSlensFlare::fn_801E4B60(s32 handle, GSnull *node) {
    if (!handle) {
        return;
    }

    handle--;
    _UnkLensFlareStruct_1 *flare = lbl_804918C0[handle];
    if (flare) {
        flare->mNode = node;
    }
}

void GSlensFlare::fn_801E4B8C(s32 handle, const GSvec *position) {
    if (!handle) {
        return;
    }

    handle--;
    _UnkLensFlareStruct_1 *flare = lbl_804918C0[handle];
    if (flare) {
        flare->mPosition = *position;
    }
}

void GSlensFlare::fn_801E4BCC(s32 handle, bool enabled) {
    if (!handle) {
        return;
    }

    handle--;
    _UnkLensFlareStruct_1 *flare = lbl_804918C0[handle];
    if (flare) {
        flare->mEnabled = enabled;
    }
}

void GSlensFlare::update(f32 deltaTime) {
    _UnkLensFlareStruct_1 *flare;
    for (u16 i = 0; i < MAX_LENS_FLARES; i++) {
        flare = lbl_804918C0[i];
        if (flare && flare->mNode) {
            flare->mPosition = flare->mNode->getTransform()->getTrans();
        }
    }
}

// Fade from max at start to 0 at end
static inline f32 getFlashFade(f32 dist, u32 start, u32 end, const f32 &max) {
    f32 fade;
    if (dist < start) {
        fade = max;
    } else {
        fade = max * (((f32)(end - start) - (dist - start)) / (f32)(end - start));
        if (fade < 0.f) {
            fade = 0.f;
        } else if (fade > 1.f) {
            fade = 1.f;
        }
    }
    return fade;
}

// Fills the screen with the given grey
static inline void drawFlash(u8 grey, _UnkLensFlareStruct_1 *flare, f32 occlusion) {
    fn_802380BC(GSrender::sInstance, fn_8023CF1C(2));
    GSrender::sInstance->getModelViewStack()->_unkFunc_2();

    u8 alpha = f32tou8(0.5f + 255.f * flare->_18 * occlusion);

    GSrender::sInstance->fn_8023352C(4);
    GXPosition2f32(0.f, 0.f);
    GXColor4u8(grey, grey, grey, alpha);
    GXPosition2f32(640.f, 0.f);
    GXColor4u8(grey, grey, grey, alpha);
    GXPosition2f32(0.f, 480.f);
    GXColor4u8(grey, grey, grey, alpha);
    GXPosition2f32(640.f, 480.f);
    GXColor4u8(grey, grey, grey, alpha);
    GSrender::sInstance->fn_80233580();
}

static inline GSmtx makeTrans(f32 x, f32 y, f32 z) {
    GSmtx mtx;
    MTXTrans(mtx, x, y, z);
    return mtx;
}

static inline GSmtx makeRotZ(f32 angle) {
    GSvec euler(0.f, 0.f, angle);
    GSquat rotation;
    GSmath::eulerToQuat(&rotation, &euler);

    GSmtx mtx;
    MTXQuat(mtx, &rotation);
    return mtx;
}

void GSlensFlare::fn_80236AE4(GScamera *camera) {
    f32 *viewport;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    _UnkLensFlareData_2 *elem;
    s32 count;
    GStexture *texture;
    s32 vis;
    _UnkLensFlareStruct_1 *flare;
    _UnkLensFlareData_1 *data;
    u16 i;
    u32 isPass9;
    f32 clampedDist;
    f32 _20;
    f32 maxS;
    f32 maxT;
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
    f32 scale;
    f32 fade;

    f32 occlusion;
    f32 dist;
    f32 anchorScale;
    GSmodelViewStack *modelViewStack;
    GSvec dx;
    GSvec dy;
    GSvec screenPos;
    GSvec center;
    GSvec delta;
    GSvec offset;
    GSvec up;
    GSvec right;
    GSvec eye;
    u8 visible[2 * OCCLUSION_SAMPLES + 1];
    GSvec samples[2 * OCCLUSION_SAMPLES + 1];

    bool viewportSet = false;
    bool cameraRead = false;

    GSrenderPass *pass = GSrenderPass::getActiveRenderPass();
    isPass9 = (pass ? pass->get_0() : 0) == 9;

    viewport = fn_802352BC(GSrender::sInstance);

    BOOL fogEnabled = GSrender::sInstance->isFogEnabled();
    if (fogEnabled) {
        GSrender::sInstance->setFogEnabled(false);
    }

    for (i = 0; i < MAX_LENS_FLARES; i++) {
        flare = lbl_804918C0[i];
        if (!flare || !flare->mEnabled) {
            continue;
        }

        data = flare->mData;
        if (isPass9 && !(data->mFlags & LENS_FLARE_FLAG_8)) {
            continue;
        }

        if (!cameraRead) {
            cameraRead = true;
            eye = camera->_1ac;
            up = camera->_1d4.getColumn(1);
            right = camera->_1d4.getColumn(0);
            center.x = viewport[0] + 0.5f * viewport[2];
            center.y = viewport[1] + 0.5f * viewport[3];
            center.z = 0.f;
        }

        vis = fn_80232D24(GSrender::sInstance, &screenPos, &flare->mPosition, 1);
        if (vis == -1) {
            continue;
        }

        delta.x = screenPos.x - center.x;
        delta.y = screenPos.y - center.y;
        delta.z = 0.f;
        dist = VECMag(&delta);

        clampedDist = dist;
        if (dist > (f32)data->_c) {
            continue;
        }

        occlusion = 1.f;
        if ((data->mFlags & LENS_FLARE_FLAG_OCCLUSION)) {
            if ((data->mFlags & LENS_FLARE_FLAG_OCCLUSION_SAMPLED)) {
                // TODO Sample 15 looks like it should be (0.9238795, 0.38268343)
                static GSvec2 sampleOffsets[OCCLUSION_SAMPLES] = {
                    GSvec2(0.25f, 0.f),
                    GSvec2(0.f, 0.25f),
                    GSvec2(0.46193978f, -0.19134171f),
                    GSvec2(0.46193978f, 0.19134171f),
                    GSvec2(0.19134171f, 0.46193978f),
                    GSvec2(-0.19134171f, -0.46193978f),
                    GSvec2(0.53033006f, -0.53033006f),
                    GSvec2(0.7244444f, -0.19411428f),
                    GSvec2(0.7244444f, 0.19411428f),
                    GSvec2(0.53033006f, 0.53033006f),
                    GSvec2(0.19411428f, 0.7244444f),
                    GSvec2(-0.19411428f, 0.7244444f),
                    GSvec2(0.70710677f, -0.70710677f),
                    GSvec2(0.9238795f, -0.38268343f),
                    GSvec2(1.f, 0.f),
                    GSvec2(0.9238795f, -0.38268343f),
                    GSvec2(0.70710677f, 0.70710677f),
                    GSvec2(0.38268343f, 0.9238795f),
                    GSvec2(0.f, 1.f),
                    GSvec2(-0.38268343f, 0.9238795f),
                };

                f32 radius = data->_28;
                GSvec *sample = samples;
                for (u16 j = 0; j < OCCLUSION_SAMPLES; j++) {
                    dx = right * (radius * sampleOffsets[j].x);
                    dy = up * (radius * sampleOffsets[j].y);

                    sample[0] = flare->mPosition;
                    sample[0] += dx;
                    sample[0] += dy;

                    sample[1] = flare->mPosition;
                    sample[1] -= dx;
                    sample[1] -= dy;

                    sample += 2;
                }
                *sample = flare->mPosition;

                if (_UnkClass801FA38C::fn_801FB11C(visible, &eye, samples, ARRAY_LENGTH(samples))) {
                    occlusion = 0.f;
                    for (u16 k = 0; k < ARRAY_LENGTH(samples); k++) {
                        if (!visible[k]) {
                            occlusion += 0.03f;
                        }
                    }
                }
            } else if (_UnkClass801FA38C::fn_801FB068(&flare->mPosition, &eye)) {
                continue;
            }
        }

        if (!viewportSet) {
            fn_80234BF8(GSrender::sInstance,
                        viewport[0],
                        viewport[1],
                        viewport[0] + viewport[2],
                        viewport[1] + viewport[3],
                        0.f,
                        100000.f);
            viewportSet = true;
            GSrender::sInstance->setEfbUpdate(true, true, false);
            GSrender::sInstance->setZCompare(false, GX_LEQUAL);
            GSrender::sInstance->setCullMode(GX_CULL_BACK);
            GSrender::sInstance->setPrimitiveType(GX_TRIANGLESTRIP);
            GSrender::sInstance->setBlend(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE);
        }

        if (vis == 2) {
            anchorScale = 1.f;
            elem = flare->mElements;
            count = data->mElementCount;
            while (count--) {
                if ((elem->mFlags & LENS_FLARE_ELEM_FLAG_ANCHOR)) {
                    anchorScale = elem->mScale;
                    break;
                }
                elem++;
            }

            if (dist < data->_24) {
                clampedDist = data->_24;
            }

            if (dist < data->_10) {
                fade = 1.f;
            } else {
                fade = ((f32)(data->_c - data->_10) - (dist - data->_10)) / (f32)(data->_c - data->_10);
                if (fade < 0.f) {
                    fade = 0.f;
                } else if (fade > 1.f) {
                    fade = 1.f;
                }
            }
            u32 flag1 = data->mFlags & LENS_FLARE_FLAG_1;
            _20 = data->_20;

            fn_802380BC(GSrender::sInstance, fn_8023CF1C(7));

            elem = flare->mElements;
            count = data->mElementCount;
            while (count--) {
                if (isPass9 != ((elem->mFlags >> 1) & 1)) {
                    elem++;
                    continue;
                }

                modelViewStack = GSrender::sInstance->getModelViewStack();
                texture = flare->mTextures[elem->mTextureIndex];
                modelViewStack->_unkFunc_2();

                scale = elem->mScale;
                if ((elem->mFlags & LENS_FLARE_ELEM_FLAG_ANCHOR)) {
                    modelViewStack = GSrender::sInstance->getModelViewStack();
                    modelViewStack->_unkFunc_3(makeTrans(screenPos.x, screenPos.y, 0.f));
                } else {
                    offset = delta * (1.f / ensure_nonzero(elem->_4));
                    if (flag1) {
                        f32 k;
                        if (elem->_4 > 0.f && elem->_4 < 1.f) {
                            k = 1.f / elem->_4 - 1.f;
                        } else {
                            k = 1.f - 1.f / elem->_4;
                        }
                        scale *= 1.f + k * (800.f / clampedDist) * (_20 / anchorScale - 1.f);
                    } else {
                        scale *= 1.f + (_20 - 1.f) * VECMag(&offset) / 800.f;
                    }

                    modelViewStack = GSrender::sInstance->getModelViewStack();
                    modelViewStack->_unkFunc_3(makeTrans(offset.x + center.x, offset.y + center.y, 0.f));
                }

                x0 = -(scale * (texture->getWidth() / 2));
                y0 = -(scale * (texture->getHeight() / 2));
                x1 = scale * (texture->getWidth() / 2);
                y1 = scale * (texture->getHeight() / 2);

                if ((data->mFlags & LENS_FLARE_FLAG_ROTATE)) {
                    if ((data->mFlags & LENS_FLARE_FLAG_ROTATE_REVERSE)) {
                        f32 angle = atan2(delta.y, delta.x);
                        modelViewStack = GSrender::sInstance->getModelViewStack();
                        modelViewStack->_unkFunc_3(makeRotZ(-angle));
                    } else {
                        f32 angle = atan2(delta.y, delta.x);
                        modelViewStack = GSrender::sInstance->getModelViewStack();
                        modelViewStack->_unkFunc_3(makeRotZ(angle));
                    }
                }

                r = f32tou8(fade * u8tof32(elem->mRed));
                g = f32tou8(fade * u8tof32(elem->mGreen));
                b = f32tou8(fade * u8tof32(elem->mBlue));
                a = f32tou8(0.5f + occlusion * (flare->_18 * (fade * u8tof32(elem->mAlpha))));

                fn_8023E36C(texture,
                            (elem->mFlags & LENS_FLARE_ELEM_FLAG_MIRROR_S) ? GX_MIRROR : GX_CLAMP,
                            (elem->mFlags & LENS_FLARE_ELEM_FLAG_MIRROR_T) ? GX_MIRROR : GX_CLAMP);
                maxS = (elem->mFlags & LENS_FLARE_ELEM_FLAG_MIRROR_S) ? 2.f : 1.f;
                maxT = (elem->mFlags & LENS_FLARE_ELEM_FLAG_MIRROR_T) ? 2.f : 1.f;

                GSrender::sInstance->setTexture(0, texture);

                GSrender::sInstance->fn_8023352C(4);
                GXPosition2f32(x0, y0);
                GXColor4u8(r, g, b, a);
                GXTexCoord2f32(0.f, 0.f);
                GXPosition2f32(x1, y0);
                GXColor4u8(r, g, b, a);
                GXTexCoord2f32(maxS, 0.f);
                GXPosition2f32(x0, y1);
                GXColor4u8(r, g, b, a);
                GXTexCoord2f32(0.f, maxT);
                GXPosition2f32(x1, y1);
                GXColor4u8(r, g, b, a);
                GXTexCoord2f32(maxS, maxT);
                GSrender::sInstance->fn_80233580();

                elem++;
            }

            if (!isPass9 && dist < data->_10) {
                drawFlash(255.f * getFlashFade(dist, data->_14, data->_10, data->_18), flare, occlusion);
            }
        } else if (isPass9) {
            // The point mirrored through the camera
            delta = eye - flare->mPosition;
            delta += eye;
            if (fn_80232D24(GSrender::sInstance, &screenPos, &delta, 1) != 2) {
                continue;
            }

            delta.x = screenPos.x - center.x;
            delta.y = screenPos.y - center.y;
            delta.z = 0.f;
            f32 mirrorDist = VECMag(&delta);
            if (mirrorDist > EPSILON && mirrorDist < data->_c && mirrorDist < data->_10) {
                drawFlash(255.f * getFlashFade(mirrorDist, data->_14, data->_10, data->_1c), flare, occlusion);
            }
        }
    }

    if (fogEnabled) {
        GSrender::sInstance->setFogEnabled(true);
    }
}
