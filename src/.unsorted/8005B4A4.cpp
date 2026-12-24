#include ".unsorted/8005B4A4.hpp"

#include ".unsorted/800559D4.hpp"
#include ".unsorted/8005A588.hpp"
#include ".unsorted/8038F1CC.hpp"
#include "gs/GScache.hpp"
#include "gs/GSfsys.hpp"
#include "gs/GSmem.hpp"
#include "gs/GSrender.hpp"
#include "gs/render/GStexture.hpp"

#include <revolution.h>
#include <string.h>

#include "common.hpp"

// States of an icon.
enum {
    ICON_REQUESTED = 1,
    ICON_LOADING   = 2,
    ICON_READY     = 3,
};

// Archive of the icons of each cache, and size of the file of an icon.
#define ICON_A_ARCHIVE 0x3E9
#define ICON_A_SIZE 0x2680
#define ICON_B_ARCHIVE 0x3EE
#define ICON_B_SIZE 0x31C0

/* 0x80478178 */ static Unk80478178 lbl_80478178;
/* 0x804782A8 */ static Pokemon lbl_804782A8;

// 1 once the icons of each cache have their memory.
/* 0x8063EBC6 */ static u8 lbl_8063EBC6;
/* 0x8063EBC7 */ static u8 lbl_8063EBC7;

static inline void setFullTexCoords(Unk8005AF78 *texCoords) {
    texCoords->_0[0][0] = texCoords->_0[3][0] = texCoords->_0[0][1] = texCoords->_0[1][1] = 0.0f;
    texCoords->_0[1][0] = texCoords->_0[2][0] = texCoords->_0[2][1] = texCoords->_0[3][1] = 1.0f;
}

// TODO Name: makes the cache A, with room for count icons.
void Unk80478178::fn_8005B4A4(u32 count) {
    mCacheA.mCount = count;
    if (mCacheA.mEntries == NULL) {
        mCacheA.mEntries = static_cast<Unk80478178_024_00 *>(
            GSmem::allocFromHeap(gUnkHeap2, OSRoundUp32B(count * sizeof(Unk80478178_024_00))));
    }
    memset(mCacheA.mEntries, 0, count * sizeof(Unk80478178_024_00));
    u32 i;
    u8 *buffer = static_cast<u8 *>(GSmem::allocFromHeapAligned(gUnkHeap2, count * ICON_A_SIZE, 0x20));
    for (i = 0; i < count; i++) {
        if (mCacheA.mEntries[i].mTexture == NULL) {
            mCacheA.mEntries[i].mTexture = reinterpret_cast<GStexture *>(buffer);
            buffer += ICON_A_SIZE;
        }
        memset(mCacheA.mEntries[i].mTexture, 0, ICON_A_SIZE);
    }
    memset(mCacheA.mFileIds, 0, sizeof(mCacheA.mFileIds));
    memset(mCacheA.mFileEntries, 0, sizeof(mCacheA.mFileEntries));
    mCacheA.mFileCount = 0;
    mCacheA.mIsLoading = false;
    mTableA = &lbl_8063CE34._04;
    mCacheA.mNext = 0;
    lbl_8063EBC6 = 1;
}

// TODO Name: makes the cache B, with room for count icons.
void Unk80478178::fn_8005B5BC(u32 count) {
    mCacheB.mCount = count;
    if (mCacheB.mEntries == NULL) {
        mCacheB.mEntries = static_cast<Unk80478178_024_00 *>(
            GSmem::allocFromHeap(gUnkHeap2, OSRoundUp32B(count * sizeof(Unk80478178_024_00))));
    }
    memset(mCacheB.mEntries, 0, count * sizeof(Unk80478178_024_00));
    u32 i;
    u8 *buffer = static_cast<u8 *>(GSmem::allocFromHeapAligned(gUnkHeap2, count * ICON_B_SIZE, 0x20));
    for (i = 0; i < count; i++) {
        if (mCacheB.mEntries[i].mTexture == NULL) {
            mCacheB.mEntries[i].mTexture = reinterpret_cast<GStexture *>(buffer);
            buffer += ICON_B_SIZE;
        }
        memset(mCacheB.mEntries[i].mTexture, 0, ICON_B_SIZE);
    }
    memset(mCacheB.mFileIds, 0, sizeof(mCacheB.mFileIds));
    memset(mCacheB.mFileEntries, 0, sizeof(mCacheB.mFileEntries));
    mCacheB.mFileCount = 0;
    mCacheB.mIsLoading = false;
    mTableB = &lbl_8063CE34._4c;
    mCacheB.mNext = 0;
    lbl_8063EBC7 = 1;
}

// TODO Name: asks for an icon. Returns 0, or 1 when there is no such icon or no room for it.
int Unk80478178::fn_8005B6D4(int species, u8 gender, u32 form) {
    BOOL isFull = TRUE;
    if (species == SPECIES_NONE || static_cast<u32>(species) > SPECIES_BAD_EGG) {
        return 1;
    }
    u32 male = lbl_8063CE34._64.fn_803985E0(mTableA->fn_8039091C(species));
    u32 female = lbl_8063CE34._64.fn_80398648(mTableA->fn_8039091C(species));
    u32 key = static_cast<u16>(species) | gender << 16;
    if (female == male) {
        key = species;
    }
    switch (species) {
        case SPECIES_UNOWN:
        case SPECIES_DEOXYS:
        case SPECIES_BURMY:
        case SPECIES_WORMADAM:
        case SPECIES_CHERRIM:
        case SPECIES_SHELLOS:
        case SPECIES_GASTRODON:
        case SPECIES_ARCEUS:
        case SPECIES_EGG:       key |= form << 18; break;
    }
    for (u32 i = 0; i < mCacheA.mCount; i++) {
        if (key == mCacheA.mEntries[i].mKey) {
            mCacheA.mEntries[i].mUseTimer = 2;
            return 0;
        }
    }
    u32 index;
    for (index = mCacheA.mNext; index < mCacheA.mCount; index++) {
        if (mCacheA.mEntries[index].mUseTimer == 0 && mCacheA.mEntries[index].mState != ICON_LOADING) {
            isFull = FALSE;
            break;
        }
    }
    if (isFull) {
        for (index = 0; index < mCacheA.mNext; index++) {
            if (mCacheA.mEntries[index].mUseTimer == 0 && mCacheA.mEntries[index].mState != ICON_LOADING) {
                isFull = FALSE;
                break;
            }
        }
    }
    if (isFull) {
        return 1;
    }
    if (mCacheA.mEntries[index].mKey != 0) {
        mCacheA.mEntries[index].mTexture->fn_8023E2D0();
    }
    mCacheA.mEntries[index].mSpecies = species;
    mCacheA.mEntries[index].mGender = gender;
    mCacheA.mEntries[index].mKey = key;
    mCacheA.mEntries[index].mState = ICON_REQUESTED;
    mCacheA.mEntries[index].mUseTimer = 2;
    mCacheA.mEntries[index].mForm = form;
    mCacheA.mNext++;
    if (mCacheA.mNext == mCacheA.mCount) {
        mCacheA.mNext = 0;
    }
    return 0;
}

// TODO Name: returns the texture of an icon and its part to draw, or the common texture 0x29 while it is not loaded.
// Nonzero in arg3 takes the right half of a texture wider than 0x30, and mirrors a narrower one.
GStexture *Unk80478178::fn_8005B95C(int species, u8 gender, int isShiny, int arg3, Unk8005AF78 *texCoords, u32 form) {
    if (species == SPECIES_NONE || static_cast<u32>(species) > SPECIES_BAD_EGG) {
        setFullTexCoords(texCoords);
        return fn_8005A9F8(0x29);
    }
    u32 i;
    u32 male = lbl_8063CE34._64.fn_803985E0(mTableA->fn_8039091C(species));
    u32 female = lbl_8063CE34._64.fn_80398648(mTableA->fn_8039091C(species));
    u32 key = static_cast<u16>(species) | gender << 16;
    if (female == male) {
        key = species;
    }
    switch (species) {
        case SPECIES_UNOWN:
        case SPECIES_DEOXYS:
        case SPECIES_BURMY:
        case SPECIES_WORMADAM:
        case SPECIES_CHERRIM:
        case SPECIES_SHELLOS:
        case SPECIES_GASTRODON:
        case SPECIES_ARCEUS:
        case SPECIES_EGG:       key |= form << 18; break;
    }
    for (i = 0; i < mCacheA.mCount; i++) {
        if (key == mCacheA.mEntries[i].mKey) {
            if (mCacheA.mEntries[i].mState == ICON_READY) {
                f32 left;
                f32 right;
                f32 top = 0.0f;
                f32 bottom = 1.0f;
                left = 0.0f;
                right = 1.0f;
                if (mCacheA.mEntries[i].mTexture->getHeight() > 0x30) {
                    if (isShiny) {
                        top = 0.5f;
                        bottom = 1.0f;
                    } else {
                        top = 0.0f;
                        bottom = 0.5f;
                    }
                }
                if (mCacheA.mEntries[i].mTexture->getWidth() > 0x30) {
                    if (arg3) {
                        left = 0.5f;
                        right = 1.0f;
                    } else {
                        left = 0.0f;
                        right = 0.5f;
                    }
                } else if (arg3) {
                    left = 1.0f;
                    right = 0.0f;
                }
                texCoords->_0[0][0] = texCoords->_0[3][0] = left;
                texCoords->_0[1][0] = texCoords->_0[2][0] = right;
                texCoords->_0[0][1] = texCoords->_0[1][1] = top;
                texCoords->_0[2][1] = texCoords->_0[3][1] = bottom;
                mCacheA.mEntries[i].mUseTimer = 2;
                return mCacheA.mEntries[i].mTexture;
            }
            setFullTexCoords(texCoords);
            mCacheA.mEntries[i].mUseTimer = 2;
            return fn_8005A9F8(0x29);
        }
    }
    setFullTexCoords(texCoords);
    return fn_8005A9F8(0x29);
}

// TODO Name: notes that the files of the last request are loaded.
void Unk80478178::fn_8005BC54(u16) {
    for (u32 i = 0; i < mCacheA.mFileCount; i++) {
        mCacheA.mEntries[mCacheA.mFileEntries[i]].mIsLoaded = true;
    }
}

// TODO Name: the callback of the load that fn_8005BCA0 asks for.
static void fn_8005BC90(u32, u32, u32 fileCount) {
    lbl_80478178.fn_8005BC54(fileCount);
}

// TODO Name: loads the icons that were asked for, and makes the textures of the loaded ones.
void Unk80478178::fn_8005BCA0() {
    BOOL isDone = FALSE;
    if (!lbl_8063EBC6) {
        return;
    }
    for (u32 i = 0; i < mCacheA.mCount; i++) {
        if (mCacheA.mEntries[i].mKey == 0) {
            continue;
        }
        if (mCacheA.mEntries[i].mUseTimer != 0) {
            mCacheA.mEntries[i].mUseTimer--;
        }
        switch (mCacheA.mEntries[i].mState) {
            case ICON_REQUESTED: {
                u16 species = mCacheA.mEntries[i].mSpecies;
                u16 form = mCacheA.mEntries[i].mForm;
                if (mCacheA.mIsLoading || mCacheA.mFileCount >= 16) {
                    break;
                }
                u16 row = mTableA->fn_8039091C(species);
                mCacheA.mEntries[i].mIsLoaded = false;
                switch (species) {
                    case SPECIES_UNOWN:
                    case SPECIES_DEOXYS:
                    case SPECIES_BURMY:
                    case SPECIES_WORMADAM:
                    case SPECIES_CHERRIM:
                    case SPECIES_SHELLOS:
                    case SPECIES_GASTRODON:
                    case SPECIES_ARCEUS:
                    case SPECIES_EGG:
                        if (mCacheA.mEntries[i].mGender == GENDER_FEMALE) {
                            mCacheA.mEntries[i].mFileId = lbl_8063CE34._64.fn_80398648(row + form);
                        } else {
                            mCacheA.mEntries[i].mFileId = lbl_8063CE34._64.fn_803985E0(row + form);
                        }
                        break;
                    default:
                        if (mCacheA.mEntries[i].mGender == GENDER_FEMALE) {
                            mCacheA.mEntries[i].mFileId = lbl_8063CE34._64.fn_80398648(row);
                        } else {
                            mCacheA.mEntries[i].mFileId = lbl_8063CE34._64.fn_803985E0(row);
                        }
                        break;
                }
                mCacheA.mFileIds[mCacheA.mFileCount] = mCacheA.mEntries[i].mFileId;
                mCacheA.mFileEntries[mCacheA.mFileCount] = i;
                mCacheA.mFileCount++;
                mCacheA.mEntries[i].mState = ICON_LOADING;
                break;
            }
            case ICON_LOADING: {
                if (!mCacheA.mEntries[i].mIsLoaded) {
                    break;
                }
                GStexture *texture =
                    static_cast<GStexture *>(GScache::getCachedFile(ICON_A_ARCHIVE, mCacheA.mEntries[i].mFileId));
                texture->mFlags &= ~(1 << 0);
                // The copy needs offsets again if the file was already loaded.
                if (reinterpret_cast<u32>(texture->mMipmaps[0]) & 0x80000000) {
                    texture->mMipmaps[0] = reinterpret_cast<void *>(reinterpret_cast<u32>(texture->mMipmaps[0]) -
                                                                    reinterpret_cast<u32>(texture));
                }
                if (texture->mTextureFormat <= GS_TF_C8) {
                    if (reinterpret_cast<u32>(texture->mTlutData) & 0x80000000) {
                        texture->mTlutData = reinterpret_cast<void *>(reinterpret_cast<u32>(texture->mTlutData) -
                                                                      reinterpret_cast<u32>(texture));
                    }
                }
                memcpy(mCacheA.mEntries[i].mTexture, texture, ICON_A_SIZE);
                GScache::freeFileCacheEntry(ICON_A_ARCHIVE, mCacheA.mEntries[i].mFileId);
                texture = fn_8023D6CC(mCacheA.mEntries[i].mTexture);
                if (GSrender::sInstance->get_7a() && texture != NULL) {
                    fn_8023E3C8(texture,
                                texture->mMinFilter < GX_NEAR_MIP_NEAR ? GX_NEAR_MIP_NEAR : texture->mMinFilter,
                                texture->mMagFilter < GX_NEAR_MIP_NEAR ? GX_NEAR_MIP_NEAR : texture->mMagFilter,
                                texture->mFilterFlags);
                }
                DCFlushRange(texture, ICON_A_SIZE);
                GSrender::sInstance->invalidateTextureCache();
                mCacheA.mEntries[i].mState = ICON_READY;
                mCacheA.mFileCount--;
                mCacheA.mFileIds[mCacheA.mFileCount] = 0;
                mCacheA.mFileEntries[mCacheA.mFileCount] = 0;
                if (mCacheA.mFileCount == 0) {
                    isDone = TRUE;
                }
                break;
            }
            case ICON_READY: break;
        }
    }
    if (!mCacheA.mIsLoading && mCacheA.mFileCount != 0) {
        mCacheA.mIsLoading = true;
        GSfsys::releaseAllCacheEntriesForFsys(ICON_A_ARCHIVE);
        GSfsys::requestLoadFsysEntries(ICON_A_ARCHIVE, mCacheA.mFileIds, fn_8005BC90, 0, mCacheA.mFileCount);
    }
    if (isDone) {
        GSfsys::releaseAllCacheEntriesForFsys(ICON_A_ARCHIVE);
        mCacheA.mIsLoading = false;
    }
}

// TODO Name: asks for an icon. Returns 0, or 1 when there is no such icon or no room for it.
int Unk80478178::fn_8005C06C(int species, u8 gender, u32 form) {
    BOOL isFull = TRUE;
    if (species == SPECIES_NONE || static_cast<u32>(species) > SPECIES_BAD_EGG) {
        return 1;
    }
    u32 male = lbl_8063CE34._64.fn_80398614(mTableB->fn_80396A2C(species));
    u32 female = lbl_8063CE34._64.fn_8039867C(mTableB->fn_80396A2C(species));
    u32 key = static_cast<u16>(species) | gender << 16;
    if (female == male) {
        key = species;
    }
    switch (species) {
        case SPECIES_UNOWN:
        case SPECIES_DEOXYS:
        case SPECIES_BURMY:
        case SPECIES_WORMADAM:
        case SPECIES_CHERRIM:
        case SPECIES_SHELLOS:
        case SPECIES_GASTRODON:
        case SPECIES_ARCEUS:
        case SPECIES_EGG:       key |= form << 18; break;
    }
    for (u32 i = 0; i < mCacheB.mCount; i++) {
        if (key == mCacheB.mEntries[i].mKey) {
            mCacheB.mEntries[i].mUseTimer = 2;
            return 0;
        }
    }
    u32 index;
    for (index = mCacheB.mNext; index < mCacheB.mCount; index++) {
        if (mCacheB.mEntries[index].mUseTimer == 0 && mCacheB.mEntries[index].mState != ICON_LOADING) {
            isFull = FALSE;
            break;
        }
    }
    if (isFull) {
        for (index = 0; index < mCacheB.mNext; index++) {
            if (mCacheB.mEntries[index].mUseTimer == 0 && mCacheB.mEntries[index].mState != ICON_LOADING) {
                isFull = FALSE;
                break;
            }
        }
    }
    if (isFull) {
        return 1;
    }
    if (mCacheB.mEntries[index].mKey != 0) {
        mCacheB.mEntries[index].mTexture->fn_8023E2D0();
    }
    mCacheB.mEntries[index].mSpecies = species;
    mCacheB.mEntries[index].mGender = gender;
    mCacheB.mEntries[index].mKey = key;
    mCacheB.mEntries[index].mState = ICON_REQUESTED;
    mCacheB.mEntries[index].mUseTimer = 2;
    mCacheB.mEntries[index].mForm = form;
    mCacheB.mNext++;
    if (mCacheB.mNext == mCacheB.mCount) {
        mCacheB.mNext = 0;
    }
    return 0;
}

// TODO Name: returns the texture of an icon and its part to draw, or null while it is not loaded.
GStexture *Unk80478178::fn_8005C2F4(int species, u8 gender, int isShiny, Unk8005AF78 *texCoords, u32 form) {
    if (species == SPECIES_NONE || static_cast<u32>(species) > SPECIES_BAD_EGG) {
        setFullTexCoords(texCoords);
        return NULL;
    }
    u32 i;
    u32 male = lbl_8063CE34._64.fn_80398614(mTableB->fn_80396A2C(species));
    u32 female = lbl_8063CE34._64.fn_8039867C(mTableB->fn_80396A2C(species));
    u32 key = static_cast<u16>(species) | gender << 16;
    if (female == male) {
        key = species;
    }
    switch (species) {
        case SPECIES_UNOWN:
        case SPECIES_DEOXYS:
        case SPECIES_BURMY:
        case SPECIES_WORMADAM:
        case SPECIES_CHERRIM:
        case SPECIES_SHELLOS:
        case SPECIES_GASTRODON:
        case SPECIES_ARCEUS:
        case SPECIES_EGG:       key |= form << 18; break;
    }
    for (i = 0; i < mCacheB.mCount; i++) {
        if (key == mCacheB.mEntries[i].mKey) {
            if (mCacheB.mEntries[i].mState == ICON_READY) {
                f32 left;
                f32 right;
                f32 top = 0.0f;
                f32 bottom = 1.0f;
                left = 0.0f;
                right = 1.0f;
                if (mCacheB.mEntries[i].mTexture->getHeight() > 0x36) {
                    if (isShiny) {
                        top = 0.5f;
                        bottom = 1.0f;
                    } else {
                        top = 0.0f;
                        bottom = 0.5f;
                    }
                }
                texCoords->_0[0][0] = texCoords->_0[3][0] = left;
                texCoords->_0[1][0] = texCoords->_0[2][0] = right;
                texCoords->_0[0][1] = texCoords->_0[1][1] = top;
                texCoords->_0[2][1] = texCoords->_0[3][1] = bottom;
                mCacheB.mEntries[i].mUseTimer = 2;
                return mCacheB.mEntries[i].mTexture;
            }
            setFullTexCoords(texCoords);
            mCacheB.mEntries[i].mUseTimer = 2;
            return NULL;
        }
    }
    setFullTexCoords(texCoords);
    return NULL;
}

// TODO Name: notes that the files of the last request are loaded.
void Unk80478178::fn_8005C590(u16) {
    for (u32 i = 0; i < mCacheB.mFileCount; i++) {
        mCacheB.mEntries[mCacheB.mFileEntries[i]].mIsLoaded = true;
    }
}

// TODO Name: the callback of the load that fn_8005C5DC asks for.
static void fn_8005C5CC(u32, u32, u32 fileCount) {
    lbl_80478178.fn_8005C590(fileCount);
}

// TODO Name: loads the icons that were asked for, and makes the textures of the loaded ones.
void Unk80478178::fn_8005C5DC() {
    BOOL isDone = FALSE;
    if (!lbl_8063EBC7) {
        return;
    }
    for (u32 i = 0; i < mCacheB.mCount; i++) {
        if (mCacheB.mEntries[i].mKey == 0) {
            continue;
        }
        if (mCacheB.mEntries[i].mUseTimer != 0) {
            mCacheB.mEntries[i].mUseTimer--;
        }
        switch (mCacheB.mEntries[i].mState) {
            case ICON_REQUESTED: {
                u16 species = mCacheB.mEntries[i].mSpecies;
                u16 form = mCacheB.mEntries[i].mForm;
                if (mCacheB.mIsLoading || mCacheB.mFileCount >= 16) {
                    break;
                }
                u16 row = mTableB->fn_80396A2C(species);
                mCacheB.mEntries[i].mIsLoaded = false;
                switch (species) {
                    case SPECIES_UNOWN:
                    case SPECIES_DEOXYS:
                    case SPECIES_BURMY:
                    case SPECIES_WORMADAM:
                    case SPECIES_CHERRIM:
                    case SPECIES_SHELLOS:
                    case SPECIES_GASTRODON:
                    case SPECIES_ARCEUS:
                    case SPECIES_EGG:
                        if (mCacheB.mEntries[i].mGender == GENDER_FEMALE) {
                            mCacheB.mEntries[i].mFileId = lbl_8063CE34._64.fn_8039867C(row + form);
                        } else {
                            mCacheB.mEntries[i].mFileId = lbl_8063CE34._64.fn_80398614(row + form);
                        }
                        break;
                    default:
                        if (mCacheB.mEntries[i].mGender == GENDER_FEMALE) {
                            mCacheB.mEntries[i].mFileId = lbl_8063CE34._64.fn_8039867C(row);
                        } else {
                            mCacheB.mEntries[i].mFileId = lbl_8063CE34._64.fn_80398614(row);
                        }
                        break;
                }
                mCacheB.mFileIds[mCacheB.mFileCount] = mCacheB.mEntries[i].mFileId;
                mCacheB.mFileEntries[mCacheB.mFileCount] = i;
                mCacheB.mFileCount++;
                mCacheB.mEntries[i].mState = ICON_LOADING;
                break;
            }
            case ICON_LOADING: {
                if (!mCacheB.mEntries[i].mIsLoaded) {
                    break;
                }
                GStexture *texture =
                    static_cast<GStexture *>(GScache::getCachedFile(ICON_B_ARCHIVE, mCacheB.mEntries[i].mFileId));
                texture->mFlags &= ~(1 << 0);
                // The copy needs offsets again if the file was already loaded.
                if (reinterpret_cast<u32>(texture->mMipmaps[0]) & 0x80000000) {
                    texture->mMipmaps[0] = reinterpret_cast<void *>(reinterpret_cast<u32>(texture->mMipmaps[0]) -
                                                                    reinterpret_cast<u32>(texture));
                }
                if (texture->mTextureFormat <= GS_TF_C8) {
                    if (reinterpret_cast<u32>(texture->mTlutData) & 0x80000000) {
                        texture->mTlutData = reinterpret_cast<void *>(reinterpret_cast<u32>(texture->mTlutData) -
                                                                      reinterpret_cast<u32>(texture));
                    }
                }
                memcpy(mCacheB.mEntries[i].mTexture, texture, ICON_B_SIZE);
                GScache::freeFileCacheEntry(ICON_B_ARCHIVE, mCacheB.mEntries[i].mFileId);
                texture = fn_8023D6CC(mCacheB.mEntries[i].mTexture);
                if (GSrender::sInstance->get_7a() && texture != NULL) {
                    fn_8023E3C8(texture,
                                texture->mMinFilter < GX_NEAR_MIP_NEAR ? GX_NEAR_MIP_NEAR : texture->mMinFilter,
                                texture->mMagFilter < GX_NEAR_MIP_NEAR ? GX_NEAR_MIP_NEAR : texture->mMagFilter,
                                texture->mFilterFlags);
                }
                DCFlushRange(texture, ICON_B_SIZE);
                GSrender::sInstance->invalidateTextureCache();
                mCacheB.mEntries[i].mState = ICON_READY;
                mCacheB.mFileCount--;
                mCacheB.mFileIds[mCacheB.mFileCount] = 0;
                mCacheB.mFileEntries[mCacheB.mFileCount] = 0;
                if (mCacheB.mFileCount == 0) {
                    isDone = TRUE;
                }
                break;
            }
            case ICON_READY: break;
        }
    }
    if (!mCacheB.mIsLoading && mCacheB.mFileCount != 0) {
        mCacheB.mIsLoading = true;
        GSfsys::releaseAllCacheEntriesForFsys(ICON_B_ARCHIVE);
        GSfsys::requestLoadFsysEntries(ICON_B_ARCHIVE, mCacheB.mFileIds, fn_8005C5CC, 0, mCacheB.mFileCount);
    }
    if (isDone) {
        GSfsys::releaseAllCacheEntriesForFsys(ICON_B_ARCHIVE);
        mCacheB.mIsLoading = false;
    }
}

// TODO Name: makes the cache A. fn_800559D4 asks for 128 icons.
void fn_8005C9A8(u32 count) {
    lbl_80478178.fn_8005B4A4(count);
}

// TODO Name: makes the cache B. fn_800559D4 asks for 96 icons.
void fn_8005C9B8(u32 count) {
    lbl_80478178.fn_8005B5BC(count);
}

// TODO Name: updates both caches.
void fn_8005C9C8() {
    lbl_80478178.fn_8005BCA0();
    lbl_80478178.fn_8005C5DC();
}

// TODO Name: asks for the icon A of a Pokemon.
int fn_8005CA00(BoxPokemon *boxMon) {
    if (!fn_80056BD4(boxMon)) {
        return lbl_80478178.fn_8005B6D4(SPECIES_NONE, GENDER_MALE, 0);
    }
    u16 species = BoxPokemon_GetValue(boxMon, MON_DATA_SPECIES, NULL);
    u8 gender = BoxPokemon_GetValue(boxMon, MON_DATA_GENDER, NULL);
    u16 form;
    if (fn_80056E2C(boxMon)) {
        form = 0;
        if (species == SPECIES_MANAPHY) {
            form = 1;
        }
        species = SPECIES_EGG;
    }
    switch (species) {
        case SPECIES_EGG: break;
        default:          form = BoxPokemon_GetValue(boxMon, MON_DATA_FORM, NULL); break;
    }
    if (form >= lbl_8063CE34._04.fn_80390950(species)) {
        return lbl_80478178.fn_8005B6D4(SPECIES_NONE, GENDER_MALE, 0);
    }
    return lbl_80478178.fn_8005B6D4(species, gender, form);
}

// TODO Name: asks for the icon A of a Pokemon, and returns its texture and the part to draw.
// arg1 is the arg3 of fn_8005B95C.
GStexture *fn_8005CB24(BoxPokemon *boxMon, int arg1, Unk8005AF78 *texCoords) {
    if (!fn_80056BD4(boxMon)) {
        lbl_80478178.fn_8005B6D4(SPECIES_NONE, GENDER_MALE, 0);
        return lbl_80478178.fn_8005B95C(SPECIES_NONE, GENDER_MALE, FALSE, 0, texCoords, 0);
    }
    u16 species = BoxPokemon_GetValue(boxMon, MON_DATA_SPECIES, NULL);
    u8 gender = BoxPokemon_GetValue(boxMon, MON_DATA_GENDER, NULL);
    int isShiny = FALSE;
    u16 form;
    if (fn_80056E2C(boxMon)) {
        form = 0;
        if (species == SPECIES_MANAPHY) {
            form = 1;
        }
        gender = GENDER_NONE;
        species = SPECIES_EGG;
    } else {
        Pokemon_FromBoxPokemon(boxMon, &lbl_804782A8);
        isShiny = BoxPokemon_IsShiny(&lbl_804782A8.box) != 0;
    }
    switch (species) {
        case SPECIES_EGG: break;
        default:          form = BoxPokemon_GetValue(boxMon, MON_DATA_FORM, NULL); break;
    }
    if (form >= lbl_8063CE34._04.fn_80390950(species)) {
        lbl_80478178.fn_8005B6D4(SPECIES_NONE, GENDER_MALE, 0);
        return lbl_80478178.fn_8005B95C(SPECIES_NONE, GENDER_MALE, FALSE, 0, texCoords, 0);
    }
    lbl_80478178.fn_8005B6D4(species, gender, form);
    return lbl_80478178.fn_8005B95C(species, gender, isShiny, arg1, texCoords, form);
}

// TODO Name: as fn_8005CB24 for the icon B.
GStexture *fn_8005CCD4(BoxPokemon *boxMon, int, Unk8005AF78 *texCoords) {
    if (!fn_80056BD4(boxMon)) {
        lbl_80478178.fn_8005C06C(SPECIES_NONE, GENDER_MALE, 0);
        return lbl_80478178.fn_8005C2F4(SPECIES_NONE, GENDER_MALE, FALSE, texCoords, 0);
    }
    u16 species = BoxPokemon_GetValue(boxMon, MON_DATA_SPECIES, NULL);
    u8 gender = BoxPokemon_GetValue(boxMon, MON_DATA_GENDER, NULL);
    int isShiny = FALSE;
    u16 form;
    if (fn_80056E2C(boxMon)) {
        form = 0;
        if (species == SPECIES_MANAPHY) {
            form = 1;
        }
        species = SPECIES_EGG;
        gender = GENDER_NONE;
    } else {
        Pokemon_FromBoxPokemon(boxMon, &lbl_804782A8);
        isShiny = BoxPokemon_IsShiny(&lbl_804782A8.box) != 0;
    }
    switch (species) {
        case SPECIES_EGG: break;
        default:          form = BoxPokemon_GetValue(boxMon, MON_DATA_FORM, NULL); break;
    }
    if (form >= lbl_8063CE34._4c.fn_80396A60(species)) {
        lbl_80478178.fn_8005C06C(SPECIES_NONE, GENDER_MALE, 0);
        return lbl_80478178.fn_8005C2F4(SPECIES_NONE, GENDER_MALE, FALSE, texCoords, 0);
    }
    lbl_80478178.fn_8005C06C(species, gender, form);
    return lbl_80478178.fn_8005C2F4(species, gender, isShiny, texCoords, form);
}
