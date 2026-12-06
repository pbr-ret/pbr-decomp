#pragma once

#include "gs/GSmath.hpp"
#include "gs/render/GSrenderModule.hpp"
#include "gs/scene/GShierMemObject.hpp"

#include <revolution.h>

class GScamera;
class GSnull;
class GStexture;

#define LENS_FLARE_MAGIC 0x7B1EE3F2

// TODO Names
#define LENS_FLARE_FLAG_1 (1 << 0)
#define LENS_FLARE_FLAG_ROTATE (1 << 1)
#define LENS_FLARE_FLAG_ROTATE_REVERSE (1 << 2)
// Also drawn in render pass 9
#define LENS_FLARE_FLAG_8 (1 << 3)
#define LENS_FLARE_FLAG_OCCLUSION (1 << 4)
#define LENS_FLARE_FLAG_OCCLUSION_SAMPLED (1 << 5)

// TODO Names
// Drawn at the flare's screen position instead of along the flare axis
#define LENS_FLARE_ELEM_FLAG_ANCHOR (1 << 0)
#define LENS_FLARE_ELEM_FLAG_2 (1 << 1)
#define LENS_FLARE_ELEM_FLAG_MIRROR_S (1 << 2)
#define LENS_FLARE_ELEM_FLAG_MIRROR_T (1 << 3)

// One sprite of a lens flare
// Size: 0x10
struct _UnkLensFlareData_2 {
    /* 0x0 */ u8 mFlags;
    /* 0x2 */ u16 mTextureIndex;
    // Position along the line from the flare to the screen centre
    /* 0x4 */ f32 _4;
    /* 0x8 */ f32 mScale;
    /* 0xC */ u8 mRed;
    /* 0xD */ u8 mGreen;
    /* 0xE */ u8 mBlue;
    /* 0xF */ u8 mAlpha;
};

// Size: 0x8
struct _UnkLensFlareData_3 {
    /* 0x0 */ u16 mIndex;
    /* 0x4 */ void *mTexture;
};

// Lens flare file data
struct _UnkLensFlareData_1 {
    /* 0x00 */ u32 mMagic;
    /* 0x04 */ u16 mTextureCount;
    /* 0x06 */ u16 mElementCount;
    /* 0x08 */ u32 mFlags;
    // Screen distances from the centre
    /* 0x0C */ u32 _c;
    /* 0x10 */ u32 _10;
    /* 0x14 */ u32 _14;
    /* 0x18 */ f32 _18;
    /* 0x1C */ f32 _1c;
    /* 0x20 */ f32 _20;
    /* 0x24 */ f32 _24;
    // Radius of the occlusion samples
    /* 0x28 */ f32 _28;
    // Followed by mElementCount elements, then mTextureCount textures
};

// A lens flare in the scene
// Size: 0xA4
struct _UnkLensFlareStruct_1 : public GShierMemObject {
    /* 0x00 */ bool mEnabled;
    /* 0x02 */ u16 mRefCount;
    /* 0x04 */ u8 _pad_4[0x4];
    // The flare follows this node if set
    /* 0x08 */ GSnull *mNode;
    /* 0x0C */ GSvec mPosition;
    /* 0x18 */ f32 _18;
    /* 0x1C */ _UnkLensFlareData_1 *mData;
    /* 0x20 */ _UnkLensFlareData_2 *mElements;
    /* 0x24 */ GStexture *mTextures[32];

    _UnkLensFlareStruct_1()
        : mEnabled(false),
          mRefCount(0),
          mNode(NULL),
          mPosition(0.f, 0.f, 0.f),
          mData(NULL),
          mElements(NULL) {}
};

// NOTE(samm) Name known from RTTI
// Size: 0x18
class GSlensFlare : public GSrenderModule {
private:
    // Render target keys
    /* 0x10 */ u32 _10;
    /* 0x14 */ u32 _14;

    static GSlensFlare *sInstance;

public:
    GSlensFlare();

    /* 0x08 */ virtual void update(f32 deltaTime);
    /* 0x10 */ virtual void fn_80236AE4(GScamera *camera);
    /* 0x14 */ virtual ~GSlensFlare();

    // TODO Names
    // Returns a handle, or 0 on failure
    static s32 fn_801E4970(_UnkLensFlareData_1 *data);
    static void fn_801E4A84(s32 handle);
    static void fn_801E4B60(s32 handle, GSnull *node);
    static void fn_801E4B8C(s32 handle, const GSvec *position);
    static void fn_801E4BCC(s32 handle, bool enabled);
};
