#include "gs/GShierarchyModule.hpp"

#include ".unsorted/801FA38C.hpp"
#include ".unsorted/80204058.hpp"
#include ".unsorted/8021D0E0.hpp"
#include "gs/GSobject.hpp"
#include "gs/GSrender.hpp"
#include "gs/GSscene.hpp"
#include "gs/render/80235A74.hpp"
#include "gs/render/GSrenderTarget.hpp"
#include "gs/render/GStexture.hpp"
#include "gs/scene/GSmodel.hpp"

#include <cstring>

#include "common.hpp"

GSrenderLight *GShierarchyModule::sLights[8];
GSrenderLight *GShierarchyModule::lbl_804920B0[8];
GSrenderLight *GShierarchyModule::lbl_804920D0[8];
u8 GShierarchyModule::sLightCount;
u8 GShierarchyModule::lbl_8063F46D;
u8 GShierarchyModule::lbl_8063F46E;

extern GSrenderTarget *lbl_8063F730;
extern GSmeshRenderSettings *sLastMeshRenderSettings;
extern GSmaterialData *lbl_8063F3AC;
extern u8 lbl_8063F3B0;

GShierarchyModule::GShierarchyModule()
    : GSrenderModule("hierarchy"),
      mObjectList(),
      mRenderList(),
      _1c(),
      _20(),
      _24(),
      _28(),
      _48(),
      _108(),
      _10a(),
      mLights(),
      _110(),
      _114(),
      _118(),
      _11c(),
      _120(),
      mCurrentScene(),
      _12c(),
      _130(),
      _134(),
      _138(),
      _13c(),
      _140(),
      _144(),
      _148(),
      _14c(),
      _150() {
    sInstance = this;
    fn_80204058();

    memset(&_48, 0, sizeof(_48));
    memset(&_28, 0, sizeof(_28));

    _12c = fn_8023D974(16, 16, 0xa4, 0, 0, 1);
    if (_12c) {
        fn_8023E3C8(_12c, GX_NEAR_MIP_NEAR, GX_NEAR_MIP_NEAR, (1 << 1));

        u8 *imgData = fn_8023E434(_12c, 0);
        for (s32 i = 0; i < 256; i++) {
            // Appears to map an 8-bit texel index to a linear, column-major pixel index
            // (A 16x16 8-bit texture would be made up of a 2x4 arrangement of 8x4 tiles)
            s32 tileX = ((i & 0x80) >> 2); // Which tile horizontally
            s32 tileY = ((i & 0xc) << 4);  // Which tile vertically
            s32 xOff = ((i & 0x70) >> 4);  // Horizontal position within tile
            s32 yOff = ((i & 0x3) << 3);   // Vertical position within tile
            imgData[tileX + xOff + tileY + yOff] = i;
            /*                      Result:                                            As image:
                00 10 20 30 40 50 60 70 01 11 21 31 41 51 61 71     00 10 20 30 40 50 60 70 80 90 a0 b0 c0 d0 e0 f0
                02 12 22 32 42 52 62 72 03 13 23 33 43 53 63 73     01 11 21 31 41 51 61 71 81 91 a1 b1 c1 d1 e1 f1
                80 90 a0 b0 c0 d0 e0 f0 81 91 a1 b1 c1 d1 e1 f1     02 12 22 32 42 52 62 72 82 92 a2 b2 c2 d2 e2 f2
                82 92 a2 b2 c2 d2 e2 f2 83 93 a3 b3 c3 d3 e3 f3     03 13 23 33 43 53 63 73 83 93 a3 b3 c3 d3 e3 f3
                04 14 24 34 44 54 64 74 05 15 25 35 45 55 65 75     04 14 24 34 44 54 64 74 84 94 a4 b4 c4 d4 e4 f4
                06 16 26 36 46 56 66 76 07 17 27 37 47 57 67 77     05 15 25 35 45 55 65 75 85 95 a5 b5 c5 d5 e5 f5
                84 94 a4 b4 c4 d4 e4 f4 85 95 a5 b5 c5 d5 e5 f5     06 16 26 36 46 56 66 76 86 96 a6 b6 c6 d6 e6 f6
                86 96 a6 b6 c6 d6 e6 f6 87 97 a7 b7 c7 d7 e7 f7 --> 07 17 27 37 47 57 67 77 87 97 a7 b7 c7 d7 e7 f7
                08 18 28 38 48 58 68 78 09 19 29 39 49 59 69 79     08 18 28 38 48 58 68 78 88 98 a8 b8 c8 d8 e8 f8
                0a 1a 2a 3a 4a 5a 6a 7a 0b 1b 2b 3b 4b 5b 6b 7b     09 19 29 39 49 59 69 79 89 99 a9 b9 c9 d9 e9 f9
                88 98 a8 b8 c8 d8 e8 f8 89 99 a9 b9 c9 d9 e9 f9     0a 1a 2a 3a 4a 5a 6a 7a 8a 9a aa ba ca da ea fa
                8a 9a aa ba ca da ea fa 8b 9b ab bb cb db eb fb     0b 1b 2b 3b 4b 5b 6b 7b 8b 9b ab bb cb db eb fb
                0c 1c 2c 3c 4c 5c 6c 7c 0d 1d 2d 3d 4d 5d 6d 7d     0c 1c 2c 3c 4c 5c 6c 7c 8c 9c ac bc cc dc ec fc
                0e 1e 2e 3e 4e 5e 6e 7e 0f 1f 2f 3f 4f 5f 6f 7f     0d 1d 2d 3d 4d 5d 6d 7d 8d 9d ad bd cd dd ed fd
                8c 9c ac bc cc dc ec fc 8d 9d ad bd cd dd ed fd     0e 1e 2e 3e 4e 5e 6e 7e 8e 9e ae be ce de ee fe
                8e 9e ae be ce de ee fe 8f 9f af bf cf df ef ff     0f 1f 2f 3f 4f 5f 6f 7f 8f 9f af bf cf df ef ff
            */
        }

        _12c->flush();
    }

    _128 = fn_8023623C(0x44, 0, 0, 1, 0, 1);
    fn_801EE044();
}

GShierarchyModule::~GShierarchyModule() {
    for (s32 i = 0; i < _10a; i++) {
        GSrenderTarget::_unkFunc_2(_130);
    }

    if (_128) {
        fn_8023645C(_128);
    }

    if (_12c) {
        _12c->fn_8023E2D0();
    }

    fn_80204270();

    sInstance = NULL;
}

void GShierarchyModule::fn_80200594(GSobject *object) {
    GShierarchyModule::sInstance->mRenderList.append(object);

    if (object->get_44()) {
        GShierarchyModule::sInstance->_1c.append(object);
        if (object->get_48()) {
            GShierarchyModule::sInstance->_24.append(object);
        }
    } else if (object->checkFlag((1 << 2))) {
        GShierarchyModule::sInstance->_20.append(object);
    }

    u16 particleCount = object->getParticleCount();
    for (u16 i = 0; i < particleCount; i++) {
        GSparticle *particle = object->getParticle(i);
        if (particle && particle->get_138()) {
            particle->get_138()->_148 |= (1 << 3);
        }
    }
}

void GShierarchyModule::fn_80200858(GSobject *object) {
    u16 particleCount = object->getParticleCount();
    for (u16 i = 0; i < particleCount; i++) {
        GSparticle *particle = object->getParticle(i);
        if (particle && particle->get_138()) {
            particle->get_138()->_148 &= ~(1 << 3);
        }
    }

    u16 i;
    u16 _unk1 = GShierarchyModule::sInstance->_108;
    bool _unk2 = true;
    // TODO(samm) Revisit this cast
    for (i = 0; i < (s32)_unk1; i++) {
        if (_unk2) {
            GSobject *_unk3 = GShierarchyModule::sInstance->_28[i];
            if (_unk3 == object) {
                GShierarchyModule::sInstance->_28[i] = NULL;
                GShierarchyModule::sInstance->_108--;
                _unk2 = false;
            }
        } else {
            GSobject *_unk3 = GShierarchyModule::sInstance->_28[i];
            GShierarchyModule::sInstance->_28[i - 1] = _unk3;
        }
    }

    GShierarchyModule::sInstance->_1c.remove(object);
    GShierarchyModule::sInstance->_24.remove(object);
    GShierarchyModule::sInstance->_20.remove(object);
    GShierarchyModule::sInstance->mRenderList.remove(object);
}

_UnkHierModuleClass_1 *GShierarchyModule::fn_80200B2C(
    GStexture *texture, GScamera *camera, GSscene *scene, const GXColor &clearColor, u8 arg4) {
    if (!texture || !camera) {
        return NULL;
    }

    _UnkHierModuleClass_1 *entry = sInstance->_48;
    for (s32 i = 0; i < 8; i++, entry++) {
        if (entry->mTexture == texture) {
            entry->mCamera = camera;
            entry->mScene = scene;
            entry->mClearColor = clearColor;
            entry->_14 = arg4;
            return entry;
        }
    }

    entry = sInstance->_48;
    for (s32 i = 0; i < 8; i++, entry++) {
        if (!entry->mTexture) {
            entry->mTexture = texture;
            entry->mCamera = camera;
            entry->mScene = scene;
            entry->mClearColor = clearColor;
            entry->_14 = arg4;
            GSrenderTarget::_unkFunc_1(sInstance->_130);
            sInstance->_10a++;
            return entry;
        }
    }

    return NULL;
}

void _UnkHierModuleClass_1::fn_80200C54(GSobject *object) {
    if (mTexture) {
        mObjectList.append(object);
    }
}

void _UnkHierModuleClass_1::fn_80200D08(GSobject *object) {
    if (mTexture) {
        mObjectList.remove(object);
    }
}

void _UnkHierModuleClass_1::fn_80200D78() {
    if (mTexture) {
        GSrenderTarget::_unkFunc_2(GShierarchyModule::sInstance->_130);
        if (!mObjectList.isEmpty()) {
            mObjectList.clear();
        }
        mTexture = NULL;
        GShierarchyModule::sInstance->_10a--;
    }
}

void GShierarchyModule::update(f32 deltaTime) {
    if (GSrender::sInstance->_unkCondition1()) {
        deltaTime = 0.f;
    }

    GSnull::updateAllTrees(deltaTime);

    GSlistNode *curr = mObjectList.mHead;
    while (curr) {
        GSobject *object = static_cast<GSobject *>(curr->mData);
        object->update(deltaTime, false);
        curr = curr->sll.mNext;
    }

    _UnkClass801FA38C::update(deltaTime);
    fn_802042E0(deltaTime);
    fn_8021D1D0(deltaTime);
}

// TODO Sorts the object list along the camera's view direction
void GShierarchyModule::fn_80200F00(GScamera *camera) {
    if (!mRenderList.mHead) {
        return;
    }
    if (mRenderList.mHead == mRenderList.mTail) {
        return;
    }

    GSvec eye = camera->_1ac;
    GSvec forward;
    VECSubtract(&camera->_1c4, &eye, &forward);
    VECNormalize(&forward, &forward);

    if (mRenderList.mHead) {
        GSlistNode *next;
        bool hasEnv;
        for (GSlistNode *node = mRenderList.mHead; node; node = next) {
            static_cast<GSobject *>(node->mData)->fn_801F95D8(camera);
            next = node->dll.mNext;

            f32 depth = static_cast<GSobject *>(node->mData)->fn_801F94C8(&eye, &forward);
            hasEnv = false;
            GSscene *scene = static_cast<GSobject *>(node->mData)->getParentScene();
            if (scene && scene->getEnvData()) {
                hasEnv = true;
            }

            GSlistNode *curr;
            GSlistNode *pos = node;
            for (curr = node->dll.mPrev; curr; curr = curr->dll.mPrev) {
                GSobject *other = static_cast<GSobject *>(curr->mData);
                bool otherHasEnv = false;
                GSscene *otherScene = other->getParentScene();
                if (otherScene && otherScene->getEnvData()) {
                    otherHasEnv = true;
                }
                if (otherHasEnv == hasEnv) {
                    if (other->fn_801F94C8(&eye, &forward) < EPSILON + depth) {
                        break;
                    }
                } else if (!otherHasEnv && hasEnv) {
                    break;
                }
                pos = curr;
            }

            if (pos != node) {
                // TODO "remove" inline
                GSlistNode *nodePrev = node->dll.mPrev;
                GSlistNode *nodeNext = node->dll.mNext;
                if (nodeNext) {
                    nodeNext->dll.mPrev = nodePrev;
                } else {
                    mRenderList.mTail = nodePrev;
                }
                if (nodePrev) {
                    nodePrev->dll.mNext = nodeNext;
                } else {
                    mRenderList.mHead = nodeNext;
                }

                // TODO "insert before" inline
                GSlistNode *posPrev = pos->dll.mPrev;
                pos->dll.mPrev = node;
                node->dll.mNext = pos;
                node->dll.mPrev = posPrev;
                if (posPrev) {
                    posPrev->dll.mNext = node;
                } else {
                    mRenderList.mHead = node;
                }
            }
        }
    }
}

void GShierarchyModule::fn_802010E0() {
    sLightCount = 0;
    lbl_8063F46D = 0;
    lbl_8063F46E = 0;

    GSlistNode *curr = mLights.mHead;
    while (curr) {
        GSlight *light = static_cast<GSlight *>(curr->mData);

        if (light->checkLightFlag((1 << 0))) {
            GSrenderLight *_unk1 = light->get_130();
            GSrenderLight *_unk2 = light->get_134();

            if (_unk1) {
                sLights[sLightCount++] = _unk1;
                lbl_804920B0[lbl_8063F46D++] = _unk1;
            }

            if (_unk2) {
                if (_unk1 != _unk2) {
                    sLights[sLightCount++] = _unk2;
                }
                lbl_804920D0[lbl_8063F46E++] = _unk2;
            }

            // TODO(samm) #define the 8
            if (sLightCount >= 8) {
                return;
            }
        }

        curr = curr->sll.mNext;
    }
}

void GShierarchyModule::fn_80236AE0() {
    fn_802010E0();
    _108 = 0;
    _150 = NULL;
}

void GShierarchyModule::fn_80201208(GScamera *camera) {
    if (!_1c.mHead || (!_20.mHead && !_24.mHead)) {
        return;
    }

    GSlight *light = get_11c();
    if (!light || !light->checkLightFlag(1 << 0)) {
        return;
    }

    bool fogEnabled = GSrender::sInstance->isFogEnabled();
    if (fogEnabled) {
        GSrender::sInstance->setFogEnabled(false);
    }

    _108 = 0;
    GSobject *object;
    for (GSlistNode *node = _1c.mHead; node; node = node->sll.mNext) {
        object = static_cast<GSobject *>(node->mData);
        if (object->fn_801F6AFC(camera, light)) {
            _28[_108++] = object;
            if (_108 >= 8) {
                break;
            }
        }
    }

    GSrender::sInstance->fn_80235204(0, 0.f, 0.f, 640.f, 480.f);
    GSrender::sInstance->fn_80235178(0, 0, 0, 640, 480);

    if (fogEnabled) {
        GSrender::sInstance->setFogEnabled(true);
    }
}

void GShierarchyModule::fn_802013C4(GScamera *camera, bool arg1) {
    if (!mRenderList.mHead) {
        return;
    }

    if (arg1) {
        for (GSlistNode *node = mRenderList.mHead; node; node = node->dll.mNext) {
            static_cast<GSobject *>(node->mData)->fn_801F7DEC(camera, true);
        }
    } else {
        for (GSlistNode *node = mRenderList.mTail; node; node = node->dll.mPrev) {
            static_cast<GSobject *>(node->mData)->fn_801F7DEC(camera, false);
        }
    }
}

void GShierarchyModule::fn_80201450(GScamera *camera) {
    if (!mRenderList.mHead) {
        return;
    }

    GSrender::sInstance->setEfbUpdate(true, false, false);
    GSrender::sInstance->setDstAlpha(false, 0xff);
    GSrender::sInstance->setAlphaCompare(false, GX_ALWAYS, 0);
    GSrender::sInstance->setTevSwapModTable(0, GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE, GX_CH_ALPHA);
    GSrender::sInstance->setNumChannels(1);
    GSrender::sInstance->configureColorChannel(0,
                                               (1 << 1) | (1 << 0),
                                               GX_SRC_REG,
                                               GX_SRC_REG,
                                               0,
                                               NULL,
                                               GX_AF_NONE,
                                               GX_DF_NONE);

    for (GSlistNode *node = mRenderList.mHead; node; node = node->dll.mNext) {
        static_cast<GSobject *>(node->mData)->fn_801F8BE8(camera);
    }
}

void GShierarchyModule::fn_80201618(GScamera *camera) {
    if (_108 == 0) {
        return;
    }

    GSmtx ptMtx;
    GSlight *light = get_11c();

    GSrender::sInstance->setFlag(GS_RENDER_INVALIDATE_TEXTURE_CACHE | (1 << 2));
    GSrender::sInstance->setEfbUpdate(true, false, false);
    GSrender::sInstance->setDstAlpha(false, 0xff);
    GSrender::sInstance->setAlphaCompare(false, GX_ALWAYS, 0);
    GSrender::sInstance->setTevSwapModTable(0, GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE, GX_CH_ALPHA);
    GSrender::sInstance->setNumChannels(0);
    GSrender::sInstance->setBlend(GX_BM_BLEND, GX_BL_ZERO, GX_BL_INVSRCCLR);

    GScolor<u8> kColor(0xff - light->_114.r, 0xff - light->_114.g, 0xff - light->_114.b, 0xff);
    GSrender::sInstance->setTevKColor(0, &kColor);

    if (_20.mHead) {
        u8 stage = 0;
        for (s32 i = 0; i < _108; i++) {
            GSobject *object = _28[i];
            if (!object) {
                continue;
            }
            if (object->get_3c() && object->get_3c() != camera) {
                continue;
            }
            if (!object->get_44()) {
                continue;
            }

            ptMtx = object->getRotationMtx() * object->getPositionMtx();
            u32 ptMtxId = stage + GS_PTTEX_MTX_0;
            GSrender::sInstance->loadMatrix(ptMtxId, &ptMtx, true);
            GSrender::sInstance->setTexture(stage, object->get_44());
            GSrender::sInstance->setTexOffsetEnabled(stage, false, false);
            GSrender::sInstance->setTexCoordGen(stage, GX_TG_MTX3x4, GX_TG_POS, GS_POS_MTX_0, false, ptMtxId);

            GSrender::sInstance->setTevStage(stage, stage, stage, 0xff);
            GSrender::sInstance->setTevSwapMode(stage, GX_TEV_SWAP0, GX_TEV_SWAP0);
            GSrender::sInstance->setTevColorOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, stage != 0, GX_TEVPREV);
            GSrender::sInstance->setTevColorIn(stage,
                                               GX_CC_TEXC,
                                               GX_CC_ZERO,
                                               GX_CC_ZERO,
                                               stage != 0 ? GX_CC_CPREV : GX_CC_ZERO);
            GSrender::sInstance->setTevAlphaOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
            GSrender::sInstance->setTevAlphaIn(stage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
            stage++;
        }

        if (stage) {
            GSrender::sInstance->setNumTexGens(stage);
            GSrender::sInstance->setTevStage(stage, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, 0xff);
            GSrender::sInstance->setTevSwapMode(stage, GX_TEV_SWAP0, GX_TEV_SWAP0);
            GSrender::sInstance->setTevKColorSel(stage, GX_TEV_KCSEL_K0);
            GSrender::sInstance->setTevColorOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
            GSrender::sInstance->setTevColorIn(stage, GX_CC_ZERO, GX_CC_CPREV, GX_CC_KONST, GX_CC_ZERO);
            GSrender::sInstance->setTevAlphaOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
            GSrender::sInstance->setTevAlphaIn(stage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
            GSrender::sInstance->setNumTevStages(stage + 1);

            for (GSlistNode *node = _20.mHead; node; node = node->sll.mNext) {
                static_cast<GSobject *>(node->mData)->fn_801F81B4(camera);
            }
        }
    }

    if (_24.mHead) {
        GSrender::sInstance->setTexture(0, _12c);
        GSrender::sInstance->setTexOffsetEnabled(0, false, false);
        GSrender::sInstance->setTexCoordGen(0, 0, 0, 0, 0, 13);
        GSrender::sInstance->setTexOffsetEnabled(1, false, false);
        GSrender::sInstance->setTexCoordGen(1, 0, 0, 0, 0, 14);
        GSrender::sInstance->setNumTexGens(2);
        GSrender::sInstance->setTevSwapMode(0, GX_TEV_SWAP0, GX_TEV_SWAP0);
        GSrender::sInstance->setTevSwapMode(1, GX_TEV_SWAP0, GX_TEV_SWAP0);

        GSrender::sInstance->setTevStage(0, GX_TEXCOORD0, GX_TEXMAP0, 0xff);
        GSrender::sInstance->setTevColorOp(0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVREG0);
        GSrender::sInstance->setTevColorIn(0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
        GSrender::sInstance->setTevAlphaOp(0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
        GSrender::sInstance->setTevAlphaIn(0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);

        GSrender::sInstance->setTevKColorSel(1, GX_TEV_KCSEL_K0);
        GSrender::sInstance->setTevStage(1, GX_TEXCOORD1, GX_TEXMAP1, 0xff);
        GSrender::sInstance->setTevColorOp(1, GX_TEV_COMP_R8_GT, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
        GSrender::sInstance->setTevColorIn(1, GX_CC_C0, GX_CC_TEXC, GX_CC_KONST, GX_CC_ZERO);
        GSrender::sInstance->setTevAlphaOp(1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
        GSrender::sInstance->setTevAlphaIn(1, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
        GSrender::sInstance->setNumTevStages(2);

        GSobject *object;
        for (GSlistNode *node = _24.mHead; node; node = node->sll.mNext) {
            object = static_cast<GSobject *>(node->mData);
            if (!object->get_48()) {
                continue;
            }

            ptMtx = object->getScaleMtx() * object->getPositionMtx();
            GSrender::sInstance->loadMatrix(GS_PTTEX_MTX_0, &ptMtx, true);
            ptMtx = object->getRotationMtx() * object->getPositionMtx();
            GSrender::sInstance->loadMatrix(GS_PTTEX_MTX_1, &ptMtx, true);
            GSrender::sInstance->setTexture(1, object->get_48());
            static_cast<GSobject *>(node->mData)->fn_801F81B4(camera);
        }
    }
}

void GShierarchyModule::fn_80202278(GScamera *camera) {
    if (_10a == 0) {
        return;
    }

    bool fogEnabled = GSrender::sInstance->isFogEnabled();
    if (fogEnabled) {
        GSrender::sInstance->setFogEnabled(false);
    }

    GSscene *prevScene = sInstance->getCurrentScene();
    const GXColor &clear = GSrender::sInstance->getClearColor();
    u8 prevR = clear.r;
    u8 prevG = clear.g;
    u8 prevB = clear.b;
    u8 prevA = clear.a;
    s32 i;
    _UnkHierModuleClass_1 *entry = _48;
    GScamera *prevCamera = camera;
    bool rendered = false;
    for (i = 0; i < 8; i++, entry++) {
        if (!entry->mTexture) {
            continue;
        }

        if (entry->mObjectList.mHead) {
            u16 width = entry->mTexture->getWidth();
            u16 height = entry->mTexture->getHeight();
            GSrender::sInstance->fn_80235204(1, 0.f, 0.f, u16tof32(width), u16tof32(height));
            GSrender::sInstance->fn_80235178(1, 0, 0, width, height);

            bool clearColor =
                entry->mClearColor.r != prevR || entry->mClearColor.g != prevG || entry->mClearColor.b != prevB;
            bool clearAlpha = entry->mClearColor.a != prevA;
            if (clearColor || clearAlpha) {
                GSrender::sInstance->setClearColor(entry->mClearColor);
                GSrender::sInstance->fn_8023481C(clearColor, clearAlpha, false);
                GSrender::sInstance->setClearColor(prevR, prevG, prevB, prevA);
            }

            setCurrentScene(entry->mScene);
            camera = entry->mCamera;
            camera->_104 &= ~CAMERA_FLAG_WIDESCREEN;
            GSrender::sInstance->fn_802332DC(camera);
            for (s32 pass = 0; pass < 2; pass++) {
                for (GSlistNode *node = entry->mObjectList.mHead; node; node = node->sll.mNext) {
                    static_cast<GSobject *>(node->mData)->fn_801F7FEC(camera, pass == 0);
                }
            }
            camera->_104 |= CAMERA_FLAG_WIDESCREEN;

            GSrender::sInstance->setEfbUpdate(true, true, true);
            GSrender::sInstance->fn_8023F5E8(entry->mTexture, entry->mTexture->getTextureFormat(), 0, 1);
            rendered = true;
        }

        if (entry->_14) {
            entry->fn_80200D78();
        }
    }

    if (fogEnabled) {
        GSrender::sInstance->setFogEnabled(true);
    }

    if (rendered) {
        setCurrentScene(prevScene);
        if (camera != prevCamera) {
            GSrender::sInstance->fn_802332DC(prevCamera);
        }
        GSrender::sInstance->setFlag(GS_RENDER_INVALIDATE_TEXTURE_CACHE | (1 << 2));
        GSrender::sInstance->fn_80235204(0, 0.f, 0.f, 640.f, 480.f);
        GSrender::sInstance->fn_80235178(0, 0, 0, 640, 480);
    }
}

void GShierarchyModule::fn_80236AE4(GScamera *camera) {
    u32 pass;
    if (!lbl_8063F730) {
        pass = 0;
    } else {
        pass = lbl_8063F730->fn_getCurrentKey();
    }

    sLastMeshRenderSettings = NULL;
    lbl_8063F3AC = NULL;
    lbl_8063F3B0 = 0;

    fn_80202860();

    if (pass == _134) {
        fn_80201208(camera);
    } else if (pass == _130) {
        fn_80202278(camera);
    } else {
        GSrender::sInstance->fn_802332DC(camera);
        if (_150 != camera) {
            fn_80200F00(camera);
            _150 = camera;
        }

        if (pass == _138 || pass == _140 || pass == _144) {
            fn_802013C4(camera, pass != _144);

            sLastMeshRenderSettings = NULL;
            lbl_8063F3AC = NULL;
            lbl_8063F3B0 = 0;
            fn_80201450(camera);

            sLastMeshRenderSettings = NULL;
            lbl_8063F3AC = NULL;
            lbl_8063F3B0 = 0;
            fn_80201618(camera);
        }

        if (pass == _138 || pass == _13c || pass == _144 || pass == _148 || pass == _14c) {
            fn_802046E0(camera);
        }

        fn_8021D294(camera);

        if (pass == _138 && _128) {
            GSrender::sInstance->fn_8023F5E8(_128, 0x44, 1, 0);
            GSrender::sInstance->setFlag(GS_RENDER_INVALIDATE_TEXTURE_CACHE | (1 << 2));
        }
    }

    sLastMeshRenderSettings = NULL;
    lbl_8063F3AC = NULL;
    lbl_8063F3B0 = 0;
}

void GShierarchyModule::fn_802027FC(GSvec *arg0) {
    for (GSlistNode *node = sInstance->mLights.mHead; node; node = node->sll.mNext) {
        GSlight *light = static_cast<GSlight *>(node->mData);
        if (light->checkLightFlag(1 << 0)) {
            light->fn_801E64DC(arg0);
        }
    }
}

void GShierarchyModule::fn_80202860() {
    if (mCurrentScene) {
        const GSenvData *envData = mCurrentScene->getEnvData();
        GSrender::sInstance->setFog((GXFogType)envData->mFogType,
                                    envData->mFogStartZ,
                                    envData->mFogEndZ,
                                    &envData->mFogColor);
        GSrender::sInstance->setFogRangeAdjEnabled(envData->mFogRangeAdjEnable);
        GSrender::sInstance->setFogEnabled(envData->mFogEnable);
    } else {
        GSrender::sInstance->setFogEnabled(false);
    }
}

void GShierarchyModule::setCurrentScene(GSscene *scene) {
    if (GShierarchyModule::sInstance->isCurrentScene(scene)) {
        return;
    }

    GShierarchyModule::sInstance->_114 = NULL;
    GShierarchyModule::sInstance->_110 = NULL;
    GShierarchyModule::sInstance->_118 = NULL;
    GShierarchyModule::sInstance->_11c = NULL;
    GShierarchyModule::sInstance->_120 = NULL;

    if (!GShierarchyModule::sInstance->mLights.isEmpty()) {
        GShierarchyModule::sInstance->mLights.clear();
    }

    GSrender::sInstance->setFogEnabled(false);

    GShierarchyModule::sInstance->mCurrentScene = NULL;

    if (scene) {
        const GSenvData *envData = scene->getEnvData();
        GSrender::sInstance->setFog((GXFogType)envData->mFogType,
                                    envData->mFogStartZ,
                                    envData->mFogEndZ,
                                    &envData->mFogColor);
        GSrender::sInstance->setFogRangeAdjEnabled(envData->mFogRangeAdjEnable);
        GSrender::sInstance->setFogEnabled(envData->mFogEnable);

        GShierarchyModule::sInstance->_114 = scene->getUnkTexture_1();
        GShierarchyModule::sInstance->_110 = scene->getUnkTexture_2();
        GShierarchyModule::sInstance->_118 = scene->getUnkLight_1();
        GShierarchyModule::sInstance->_11c = scene->getUnkLight_2();
        GShierarchyModule::sInstance->_120 = scene->getUnkLight_3();

        u16 objectCount = scene->getObjectCount();
        for (u16 objectIdx = 0; objectIdx < objectCount; objectIdx++) {
            GSobject *object = scene->getObject(objectIdx);
            if (object) {
                u16 lightCount = object->getLightCount();
                for (u16 lightIdx = 0; lightIdx < lightCount; lightIdx++) {
                    GSlight *light = object->getLight(lightIdx);
                    if (light) {
                        GShierarchyModule::sInstance->mLights.append(light);
                    }
                }
            }
        }

        GShierarchyModule::sInstance->mCurrentScene = scene;
    }

    GShierarchyModule::sInstance->fn_802010E0();
}
