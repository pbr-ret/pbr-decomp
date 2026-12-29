#include ".unsorted/8005A588.hpp"

#include ".unsorted/800559D4.hpp"
#include ".unsorted/8005B4A4.hpp"
#include ".unsorted/8015D390.hpp"
#include ".unsorted/80249D38.hpp"
#include ".unsorted/80250F18.hpp"
#include ".unsorted/80253FEC.hpp"
#include "gs/GScache.hpp"
#include "gs/GScolor.hpp"
#include "gs/GSfsys.hpp"
#include "gs/GSrender.hpp"
#include "gs/render/GStexture.hpp"
#include "main.hpp"

#include <revolution.h>
#include <string.h>

#include "common.hpp"

extern "C" {
// TODO Replace with proper imports: the constructor of GSvertexFormat, and a method of GSrender
void *
fn_8023C814(void *format, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9);
void fn_802380BC(GSrender *render, GSvertexFormat *format);
}

// Number of common textures of a language.
#define COMMON_TEXTURE_COUNT 79

// size: 0x4
struct Unk8063EBB8 {
    /* 0x0 */ GSvertexFormat *mVertexFormat;
};

// Archive with the textures of each language.
/* 0x803FB8D0 */ static const u32 lbl_803FB8D0[5] = {1210, 1212, 1214, 1211, 1213};

// 1 for each common texture that is in the archive of the language, 0 for those of the archive 10.
/* 0x803FB8E4 */ static const u8 lbl_803FB8E4[COMMON_TEXTURE_COUNT] = {
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
};

// File ids of the common textures, for each language. A 0 ends the list.
/* 0x8040B0E0 */ static u32 lbl_8040B0E0[5][COMMON_TEXTURE_COUNT + 1] = {
    {
     0x2A9E0C00, 0x2A9F0C00, 0x2AA00C00, 0x2AA10C00, 0x2AA20C00, 0x2AA30C00, 0x2AA40C00, 0x2AA50C00, 0x2AA60C00,
     0x2AA70C00, 0x2AA80C00, 0x2AA90C00, 0x2AAA0C00, 0x2AAB0C00, 0x2AAC0C00, 0x2AAD0C00, 0x2AAF0C00, 0x2AB00C00,
     0x2AB10C00, 0x2AB20C00, 0x2AB30C00, 0x2AB40C00, 0x2AB50C00, 0x2AAE0C00, 0x00750C00, 0x00720C00, 0x00740C00,
     0x00730C00, 0x00D30C00, 0x00D20C00, 0x00D00C00, 0x00D10C00, 0x007A0C00, 0x00760C00, 0x00770C00, 0x00780C00,
     0x1D580C00, 0x1D590C00, 0x11770C00, 0x11780C00, 0x11790C00, 0x11760C00, 0x1C100C00, 0x1C110C00, 0x1C120C00,
     0x1C130C00, 0x1C140C00, 0x1C150C00, 0x1C160C00, 0x1C170C00, 0x1C180C00, 0x1C190C00, 0x1C1A0C00, 0x1C1B0C00,
     0x1C1C0C00, 0x1C1D0C00, 0x1C1E0C00, 0x1C1F0C00, 0x1C200C00, 0x1DB00C00, 0x1DB10C00, 0x1DB20C00, 0x1DB30C00,
     0x1DB40C00, 0x1DB50C00, 0x27440C00, 0x27450C00, 0x27460C00, 0x27470C00, 0x27480C00, 0x27490C00, 0x274A0C00,
     0x274B0C00, 0x27400C00, 0x27410C00, 0x27420C00, 0x27430C00, 0x27650C00, 0x27640C00, 0x00000000,
     },
    {
     0x2ACE0C00, 0x2ACF0C00, 0x2AD00C00, 0x2AD10C00, 0x2AD20C00, 0x2AD30C00, 0x2AD40C00, 0x2AD50C00, 0x2AD60C00,
     0x2AD70C00, 0x2AD80C00, 0x2AD90C00, 0x2ADA0C00, 0x2ADB0C00, 0x2ADC0C00, 0x2ADD0C00, 0x2ADF0C00, 0x2AE00C00,
     0x2AE10C00, 0x2AE20C00, 0x2AE30C00, 0x2AE40C00, 0x2AE50C00, 0x2ADE0C00, 0x00750C00, 0x00720C00, 0x00740C00,
     0x00730C00, 0x00D30C00, 0x00D20C00, 0x00D00C00, 0x00D10C00, 0x007A0C00, 0x00760C00, 0x00770C00, 0x00780C00,
     0x1D580C00, 0x1D590C00, 0x11770C00, 0x11780C00, 0x11790C00, 0x11760C00, 0x1C100C00, 0x1C110C00, 0x1C120C00,
     0x1C130C00, 0x1C140C00, 0x1C150C00, 0x1C160C00, 0x1C170C00, 0x1C180C00, 0x1C190C00, 0x1C1A0C00, 0x1C1B0C00,
     0x1C1C0C00, 0x1C1D0C00, 0x1C1E0C00, 0x1C1F0C00, 0x1C200C00, 0x1DB00C00, 0x1DB10C00, 0x1DB20C00, 0x1DB30C00,
     0x1DB40C00, 0x1DB50C00, 0x27440C00, 0x27450C00, 0x27460C00, 0x27470C00, 0x27480C00, 0x27490C00, 0x274A0C00,
     0x274B0C00, 0x27400C00, 0x27410C00, 0x27420C00, 0x27430C00, 0x27650C00, 0x27640C00, 0x00000000,
     },
    {
     0x2AFE0C00, 0x2AFF0C00, 0x2B000C00, 0x2B010C00, 0x2B020C00, 0x2B030C00, 0x2B040C00, 0x2B050C00, 0x2B060C00,
     0x2B070C00, 0x2B080C00, 0x2B090C00, 0x2B0A0C00, 0x2B0B0C00, 0x2B0C0C00, 0x2B0D0C00, 0x2B0F0C00, 0x2B100C00,
     0x2B110C00, 0x2B120C00, 0x2B130C00, 0x2B140C00, 0x2B150C00, 0x2B0E0C00, 0x00750C00, 0x00720C00, 0x00740C00,
     0x00730C00, 0x00D30C00, 0x00D20C00, 0x00D00C00, 0x00D10C00, 0x007A0C00, 0x00760C00, 0x00770C00, 0x00780C00,
     0x1D580C00, 0x1D590C00, 0x11770C00, 0x11780C00, 0x11790C00, 0x11760C00, 0x1C100C00, 0x1C110C00, 0x1C120C00,
     0x1C130C00, 0x1C140C00, 0x1C150C00, 0x1C160C00, 0x1C170C00, 0x1C180C00, 0x1C190C00, 0x1C1A0C00, 0x1C1B0C00,
     0x1C1C0C00, 0x1C1D0C00, 0x1C1E0C00, 0x1C1F0C00, 0x1C200C00, 0x1DB00C00, 0x1DB10C00, 0x1DB20C00, 0x1DB30C00,
     0x1DB40C00, 0x1DB50C00, 0x27440C00, 0x27450C00, 0x27460C00, 0x27470C00, 0x27480C00, 0x27490C00, 0x274A0C00,
     0x274B0C00, 0x27400C00, 0x27410C00, 0x27420C00, 0x27430C00, 0x27650C00, 0x27640C00, 0x00000000,
     },
    {
     0x2AB60C00, 0x2AB70C00, 0x2AB80C00, 0x2AB90C00, 0x2ABA0C00, 0x2ABB0C00, 0x2ABC0C00, 0x2ABD0C00, 0x2ABE0C00,
     0x2ABF0C00, 0x2AC00C00, 0x2AC10C00, 0x2AC20C00, 0x2AC30C00, 0x2AC40C00, 0x2AC50C00, 0x2AC70C00, 0x2AC80C00,
     0x2AC90C00, 0x2ACA0C00, 0x2ACB0C00, 0x2ACC0C00, 0x2ACD0C00, 0x2AC60C00, 0x00750C00, 0x00720C00, 0x00740C00,
     0x00730C00, 0x00D30C00, 0x00D20C00, 0x00D00C00, 0x00D10C00, 0x007A0C00, 0x00760C00, 0x00770C00, 0x00780C00,
     0x1D580C00, 0x1D590C00, 0x11770C00, 0x11780C00, 0x11790C00, 0x11760C00, 0x1C100C00, 0x1C110C00, 0x1C120C00,
     0x1C130C00, 0x1C140C00, 0x1C150C00, 0x1C160C00, 0x1C170C00, 0x1C180C00, 0x1C190C00, 0x1C1A0C00, 0x1C1B0C00,
     0x1C1C0C00, 0x1C1D0C00, 0x1C1E0C00, 0x1C1F0C00, 0x1C200C00, 0x1DB00C00, 0x1DB10C00, 0x1DB20C00, 0x1DB30C00,
     0x1DB40C00, 0x1DB50C00, 0x27440C00, 0x27450C00, 0x27460C00, 0x27470C00, 0x27480C00, 0x27490C00, 0x274A0C00,
     0x274B0C00, 0x27400C00, 0x27410C00, 0x27420C00, 0x27430C00, 0x27650C00, 0x27640C00, 0x00000000,
     },
    {
     0x2AE60C00, 0x2AE70C00, 0x2AE80C00, 0x2AE90C00, 0x2AEA0C00, 0x2AEB0C00, 0x2AEC0C00, 0x2AED0C00, 0x2AEE0C00,
     0x2AEF0C00, 0x2AF00C00, 0x2AF10C00, 0x2AF20C00, 0x2AF30C00, 0x2AF40C00, 0x2AF50C00, 0x2AF70C00, 0x2AF80C00,
     0x2AF90C00, 0x2AFA0C00, 0x2AFB0C00, 0x2AFC0C00, 0x2AFD0C00, 0x2AF60C00, 0x00750C00, 0x00720C00, 0x00740C00,
     0x00730C00, 0x00D30C00, 0x00D20C00, 0x00D00C00, 0x00D10C00, 0x007A0C00, 0x00760C00, 0x00770C00, 0x00780C00,
     0x1D580C00, 0x1D590C00, 0x11770C00, 0x11780C00, 0x11790C00, 0x11760C00, 0x1C100C00, 0x1C110C00, 0x1C120C00,
     0x1C130C00, 0x1C140C00, 0x1C150C00, 0x1C160C00, 0x1C170C00, 0x1C180C00, 0x1C190C00, 0x1C1A0C00, 0x1C1B0C00,
     0x1C1C0C00, 0x1C1D0C00, 0x1C1E0C00, 0x1C1F0C00, 0x1C200C00, 0x1DB00C00, 0x1DB10C00, 0x1DB20C00, 0x1DB30C00,
     0x1DB40C00, 0x1DB50C00, 0x27440C00, 0x27450C00, 0x27460C00, 0x27470C00, 0x27480C00, 0x27490C00, 0x274A0C00,
     0x274B0C00, 0x27400C00, 0x27410C00, 0x27420C00, 0x27430C00, 0x27650C00, 0x27640C00, 0x00000000,
     },
};

// Common texture of each Poke Ball.
/* 0x8040B720 */ static int lbl_8040B720[] = {
    0x3A,
    0x2A,
    0x2B,
    0x2C,
    0x2D,
    0x2E,
    0x2F,
    0x30,
    0x31,
    0x32,
    0x33,
    0x34,
    0x35,
    0x36,
    0x37,
    0x38,
    0x39,
};

/* 0x8063EBB8 */ static Unk8063EBB8 lbl_8063EBB8;
/* 0x8063D4B0 */ static Unk8063EBB8 *lbl_8063D4B0 = &lbl_8063EBB8;
/* 0x8063EBBC */ static Unk8015F690 *lbl_8063EBBC;

// The common textures, and their offsets in the buffer that holds them.
/* 0x80477968 */ static GStexture *lbl_80477968[256];
/* 0x80477D68 */ static u32 lbl_80477D68[256];

// TODO Name: loads the common textures of the language in one buffer.
void fn_8005A588() {
    u16 i;
    u32 size = 0;
    u32 fileId;
    u32 fsysId;
    u32 fileSize;
    GSfsys::loadFsys(lbl_803FB8D0[fn_80058B10(false)]);
    for (i = 0; i < 256; i++) {
        lbl_80477D68[i] = 0;
        lbl_80477968[i] = NULL;
    }
    for (i = 0; i < 256; i++) {
        fileId = lbl_8040B0E0[fn_80058B10(false)][i];
        if (fileId == 0) {
            break;
        }
        if (lbl_803FB8E4[i] == 0) {
            fsysId = 10;
        } else {
            fsysId = lbl_803FB8D0[fn_80058B10(false)];
        }
        fileSize = GScache::getCachedFileSize(fsysId, fileId);
        lbl_80477D68[i] = size;
        size += OSRoundUp32B(fileSize + 0x100);
    }
    lbl_80477968[0] = static_cast<GStexture *>(fn_8025033C(size));
    for (i = 1; i < 256; i++) {
        if (lbl_80477D68[i] != 0) {
            lbl_80477968[i] = reinterpret_cast<GStexture *>(reinterpret_cast<u32>(lbl_80477968[0]) + lbl_80477D68[i]);
        }
    }
    for (i = 0; i < 256; i++) {
        if (lbl_80477968[i] == NULL) {
            continue;
        }
        fileId = lbl_8040B0E0[fn_80058B10(false)][i];
        if (lbl_803FB8E4[i] == 0) {
            fsysId = 10;
        } else {
            fsysId = lbl_803FB8D0[fn_80058B10(false)];
        }
        fileSize = GScache::getCachedFileSize(fsysId, fileId);
        GStexture *file = static_cast<GStexture *>(GScache::getCachedFile(fsysId, fileId));
        file->mFlags &= ~(1 << 0);
        // The copy needs offsets again if the file was already loaded.
        if (reinterpret_cast<u32>(file->mMipmaps[0]) & 0x80000000) {
            file->mMipmaps[0] =
                reinterpret_cast<void *>(reinterpret_cast<u32>(file->mMipmaps[0]) - reinterpret_cast<u32>(file));
        }
        if (file->mTextureFormat <= GS_TF_C8) {
            if (reinterpret_cast<u32>(file->mTlutData) & 0x80000000) {
                file->mTlutData =
                    reinterpret_cast<void *>(reinterpret_cast<u32>(file->mTlutData) - reinterpret_cast<u32>(file));
            }
        }
        memcpy(lbl_80477968[i], file, fileSize);
        GStexture *texture = fn_8023D6CC(lbl_80477968[i]);
        if (GSrender::sInstance->get_7a() && texture != NULL) {
            fn_8023E3C8(texture,
                        texture->mMinFilter < GX_NEAR_MIP_NEAR ? GX_NEAR_MIP_NEAR : texture->mMinFilter,
                        texture->mMagFilter < GX_NEAR_MIP_NEAR ? GX_NEAR_MIP_NEAR : texture->mMagFilter,
                        texture->mFilterFlags);
        }
        DCFlushRange(texture, fileSize);
        GSrender::sInstance->invalidateTextureCache();
        if (fsysId == 10) {
            GScache::freeFileCacheEntry(fsysId, fileId);
        }
    }
    GSfsys::fn_80249890(lbl_803FB8D0[fn_80058B10(false)]);
    GScache::freeFsysCacheEntries(lbl_803FB8D0[fn_80058B10(false)]);
}

// TODO Name: makes the vertex format of the quads that fn_8005AF78 draws.
void fn_8005A994() {
    void *format = operator new(sizeof(GSvertexFormat));
    if (format != NULL) {
        format = fn_8023C814(format, 0, 4, 0, 0, 1, 5, 1, 1, 4);
    }
    lbl_8063D4B0->mVertexFormat = static_cast<GSvertexFormat *>(format);
}

// TODO Name: returns a common texture. Those of a button are for the control type of fn_8015F690.
GStexture *fn_8005A9F8(int id) {
    if (lbl_8063EBBC == NULL) {
        lbl_8063EBBC = fn_8015F690();
    }
    switch (id) {
        case 0x1A:
            switch (lbl_8063EBBC->_4c) {
                case 0:  return lbl_80477968[0x1A];
                case 1:  return lbl_80477968[0x1C];
                default: return lbl_80477968[0x1E];
            }
        case 0x1B:
            switch (lbl_8063EBBC->_4c) {
                case 0:  return lbl_80477968[0x1B];
                case 1:  return lbl_80477968[0x1D];
                default: return lbl_80477968[0x1F];
            }
        case 0x41:
            switch (lbl_8063EBBC->_4c) {
                case 0:  return lbl_80477968[0x41];
                case 1:  return lbl_80477968[0x45];
                default: return lbl_80477968[0x49];
            }
        case 0x42:
            switch (lbl_8063EBBC->_4c) {
                case 0:  return lbl_80477968[0x42];
                case 1:  return lbl_80477968[0x46];
                default: return lbl_80477968[0x4A];
            }
        case 0x43:
            switch (lbl_8063EBBC->_4c) {
                case 0:  return lbl_80477968[0x43];
                case 1:  return lbl_80477968[0x47];
                default: return lbl_80477968[0x4B];
            }
        case 0x44:
            switch (lbl_8063EBBC->_4c) {
                case 0:  return lbl_80477968[0x44];
                case 1:  return lbl_80477968[0x48];
                default: return lbl_80477968[0x4C];
            }
    }
    return lbl_80477968[id];
}

// TODO Name: returns a texture of an archive, from the cache.
GStexture *fn_8005AC60(u32 fsysId, u32 fileId) {
    return static_cast<GStexture *>(GScache::getCachedFile(fsysId, fileId));
}

// TODO Name: fits a gauge to the HP, green above a half, yellow above a fifth and red below.
void fn_8005AC64(s16 handle, Unk802540F8 *element, int, u32 hp, u32 maxHp) {
    if (hp == 0) {
        return;
    }
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 6, &quad);
    f32 width = quad._00[1] - quad._00[0];
    f32 ratio = static_cast<f32>(hp) / static_cast<f32>(maxHp);
    element->_38[2] = element->_38[1] = element->_38[0] + width * ratio;
    Unk8005AF78 texCoords;
    texCoords._0[3][0] = texCoords._0[1][1] = texCoords._0[0][0] = texCoords._0[0][1] = 0.0f;
    texCoords._0[2][0] = texCoords._0[3][1] = texCoords._0[1][0] = texCoords._0[2][1] = 1.0f;
    fn_80253F04(handle, element, 2, fn_8005A9F8(0x19));
    fn_80253F04(handle, element, 1, &texCoords);
    element->_0c._2 = 0xFF;
    element->_0c._3 = 0;
    element->_0c._4 = 0;
    if (ratio > 0.2f) {
        element->_0c._2 = 0xFF;
        element->_0c._3 = 0xFF;
        element->_0c._4 = 0;
    }
    if (ratio > 0.5f) {
        element->_0c._2 = 0;
        element->_0c._3 = 0xFF;
        element->_0c._4 = 0;
    }
}

// TODO Name: returns the icon of a status (MON_DATA_STATUS), or null.
GStexture *fn_8005ADC4(u32 status) {
    if (status & 0xF88) {
        return fn_8005A9F8(4);
    }
    if (status & 0x40) {
        return fn_8005A9F8(3);
    }
    if (status & 0x20) {
        return fn_8005A9F8(2);
    }
    if (status & 0x10) {
        return fn_8005A9F8(0);
    }
    if (status & 0x7) {
        return fn_8005A9F8(5);
    }
    return NULL;
}

// TODO Name: returns the icon of the Poke Ball of a Pokemon, or null without a Pokemon.
GStexture *fn_8005AE1C(BoxPokemon *boxMon) {
    if (fn_80056BD4(boxMon)) {
        if (BoxPokemon_GetValue(boxMon, MON_DATA_CHECKSUM_FAILED, NULL)) {
            return fn_8005A9F8(0x2D);
        }
        return fn_8005A9F8(lbl_8040B720[BoxPokemon_GetValue(boxMon, MON_DATA_POKEBALL, NULL)]);
    }
    return NULL;
}

// TODO Name: draws a texture in the part index of the quad, cut in count columns or rows.
void fn_8005AEA0(GStexture *texture, Unk80058FD4 *quad, u32 count, u32 index, BOOL isColumn, u8 alpha) {
    f32 x = quad->_00[0];
    f32 y = quad->_10[0];
    f32 width = quad->_00[1] - x;
    f32 height = quad->_10[2] - y;
    if (isColumn) {
        width /= count;
        x += width * index;
    } else {
        height /= count;
        y += height * index;
    }
    Unk80058FD4 part;
    part._00[0] = part._00[3] = x;
    part._00[1] = part._00[2] = x + width;
    part._10[0] = part._10[1] = y;
    part._10[2] = part._10[3] = y + height;
    fn_8005AF78(texture, &part, 0xFFFFFF00 | alpha, NULL);
}

// TODO Name: draws a texture in a quad, the whole texture without texCoords.
void fn_8005AF78(GStexture *texture, Unk80058FD4 *quad, u32 color, Unk8005AF78 *texCoords) {
    if (texture == NULL) {
        return;
    }
    Unk8005AF78 coords;
    if (texCoords == NULL) {
        coords._0[0][0] = coords._0[3][0] = 0.0f;
        coords._0[1][0] = coords._0[2][0] = 1.0f;
        coords._0[0][1] = coords._0[1][1] = 0.0f;
        coords._0[2][1] = coords._0[3][1] = 1.0f;
    } else {
        coords._0[0][0] = texCoords->_0[0][0];
        coords._0[1][0] = texCoords->_0[1][0];
        coords._0[2][0] = texCoords->_0[2][0];
        coords._0[3][0] = texCoords->_0[3][0];
        coords._0[0][1] = texCoords->_0[0][1];
        coords._0[1][1] = texCoords->_0[1][1];
        coords._0[2][1] = texCoords->_0[2][1];
        coords._0[3][1] = texCoords->_0[3][1];
    }
    GScolor<u8> vertexColor(color >> 24, color >> 16, color >> 8, color);
    GSrender::sInstance->setTexture(0, texture);
    GSrender::sInstance->setCullMode(GX_CULL_BACK);
    GSrender::sInstance->setBlend(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA);
    fn_802380BC(GSrender::sInstance, lbl_8063D4B0->mVertexFormat);
    GSrender::sInstance->setEfbUpdate(true, true, false);
    GSrender::sInstance->setAlphaCompare(true, GX_ALWAYS, 0);
    GSrender::sInstance->setZCompare(false, GX_LEQUAL);
    GSrender::sInstance->setPrimitiveType(GX_QUADS);
    GSrender::sInstance->fn_8023352C(4);
    GXPosition2f32(quad->_00[0], quad->_10[0]);
    GXColor1u32(*reinterpret_cast<u32 *>(&vertexColor));
    GXTexCoord2f32(coords._0[0][0], coords._0[0][1]);
    GXPosition2f32(quad->_00[1], quad->_10[1]);
    GXColor1u32(*reinterpret_cast<u32 *>(&vertexColor));
    GXTexCoord2f32(coords._0[1][0], coords._0[1][1]);
    GXPosition2f32(quad->_00[2], quad->_10[2]);
    GXColor1u32(*reinterpret_cast<u32 *>(&vertexColor));
    GXTexCoord2f32(coords._0[2][0], coords._0[2][1]);
    GXPosition2f32(quad->_00[3], quad->_10[3]);
    GXColor1u32(*reinterpret_cast<u32 *>(&vertexColor));
    GXTexCoord2f32(coords._0[3][0], coords._0[3][1]);
    GSrender::sInstance->fn_80233580();
}

// TODO Name: shows in a layout element that a Pokemon holds an item, unless fn_80056E2C is true for it.
void fn_8005B294(s16 handle, Unk8025402C *element, BoxPokemon *boxMon) {
    if (fn_80056BD4(boxMon) && BoxPokemon_GetValue(boxMon, MON_DATA_HELD_ITEM, NULL) != 0 && !fn_80056E2C(boxMon)) {
        fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(0x18)));
    }
}

// TODO Name: shows the icon of a Pokemon in a layout element.
void fn_8005B328(s16 handle, Unk802540F8 *element, BoxPokemon *boxMon, int arg3) {
    if (fn_80056BD4(boxMon)) {
        Unk8005AF78 texCoords;
        fn_80253F04(handle, element, 2, fn_8005CB24(boxMon, arg3, &texCoords));
        fn_80253F04(handle, element, 1, &texCoords);
    }
}

// TODO Name: shows in a layout element that a Pokemon fainted, or its status.
void fn_8005B3BC(s16 handle, Unk8025402C *element, Pokemon *mon) {
    if (fn_80056C4C(mon)) {
        if (Pokemon_GetValue(mon, MON_DATA_HP, NULL) == 0) {
            fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(1)));
        } else if (Pokemon_GetValue(mon, MON_DATA_STATUS, NULL) != 0) {
            fn_80253EB4(handle,
                        element,
                        1,
                        reinterpret_cast<u32>(fn_8005ADC4(Pokemon_GetValue(mon, MON_DATA_STATUS, NULL))));
        }
    }
}
