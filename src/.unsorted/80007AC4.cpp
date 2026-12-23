#include ".unsorted/80007AC4.hpp"

#include ".unsorted/80024914.hpp"
#include ".unsorted/8004D724.hpp"
#include ".unsorted/80205954.hpp"
#include ".unsorted/80226364.hpp"
#include ".unsorted/80249D38.hpp"
#include ".unsorted/8038F1CC.hpp"
#include "gs/GScache.hpp"
#include "gs/GSfsys.hpp"
#include "gs/GShierarchyModule.hpp"
#include "gs/GSmem.hpp"
#include "gs/GSscene.hpp"
#include "gs/GSsceneData.hpp"
#include "gs/render/GStexture.hpp"
#include "gs/scene/GSlensFlare.hpp"

#include <revolution/os/OSError.h>

#include "common.hpp"

// The game replaces the output functions of the SDK by empty ones.
__declspec(weak) void OSReport(const char *msg, ...) {}

__declspec(weak) void OSVReport(const char *msg, va_list list) {}

// Alignment of the files in the cache.
#define FILE_ALIGNMENT 0x20

// Id of the entry that an object made from the file fileId has in the cache: the same file, with another type.
static inline u32 withFileType(u32 fileId, u32 type) {
    return (fileId & 0x7FFF0000) | type;
}

static inline void *createEntry(u32 fsysId, u32 fileId, u32 size, _UnkCacheFunc_1 onFree) {
    void *buffer =
        GScache::createCacheEntryOnHeapAligned(gUnkHeap2, OSRoundUp32B(size), FILE_ALIGNMENT, fsysId, fileId, onFree);
    GScache::lockCacheEntry(fsysId, fileId);
    return buffer;
}

static inline void *finishEntry(u32 fsysId, u32 fileId) {
    GScache::unlockCacheEntry(fsysId, fileId);
    return GScache::getCachedFile(fsysId, fileId);
}

// TODO Name: whether the archive is one of 7000 to 7021 and the floor one of 1000 to 1010
BOOL fn_80007B18(u32 fsysId) {
    u32 floor = lbl_8063F640->fn_8022683C();
    if (floor >= 1000 && floor <= 1010 && fsysId >= 7000 && fsysId <= 7021) {
        return TRUE;
    }
    return FALSE;
}

// TODO Name: whether the scripts of the archive go to the member _00 of lbl_8063E9B0, which the functions of 80024914
// take as 2 (0 is _04)
static inline BOOL usesScript2(u32 fsysId) {
    if (fsysId == 7901) {
        return TRUE;
    }
    if (fsysId == 7701) {
        return TRUE;
    }
    if (fsysId == 7700) {
        return TRUE;
    }
    return fsysId >= 7200 && fsysId <= 7667;
}

// TODO Name: stops the scripts that run the file
bool fn_80007B74(void *buffer, u32 fsysId, u32 fileId) {
    if (fsysId == 12) {
        if (lbl_8063E9B0 != NULL) {
            fn_80025120(lbl_8063E9B0, 0);
        }
        return true;
    }
    if (usesScript2(fsysId)) {
        if (lbl_8063E9B0 != NULL) {
            fn_80025120(lbl_8063E9B0, 2);
        }
        return true;
    }
    if (lbl_8063F640->fn_802268D8()) {
        return false;
    }
    lbl_8063F640->fn_802269B8(buffer);
    return true;
}

// The functions below handle the files of each type. The table lbl_8044E828 has a row for each type, with the function
// that creates the cache entry before the file is read and the one that opens the file once it is read. The first one
// gives the entry a third function, called when the entry is freed.

// TODO Name: for the scripts, type 9
void *fn_80007C54(u32 fsysId, u32 fileId, u32 size) {
    if (lbl_8063F640->fn_802268F4()) {
        return NULL;
    }

    u32 alignedSize = OSRoundUp32B(size);
    void *buffer;
    if (fsysId == 12 || fsysId == 10) {
        buffer =
            GScache::createCacheEntryOnHeapAligned(gUnkHeap2, alignedSize, FILE_ALIGNMENT, fsysId, fileId, fn_80007B74);
    } else {
        buffer = GScache::createCacheEntryAligned(alignedSize, FILE_ALIGNMENT, fsysId, fileId, fn_80007B74);
    }
    GScache::lockCacheEntry(fsysId, fileId);
    return buffer;
}

// TODO Name: gives the script to the object that runs it
void *fn_80007D18(u32 fsysId, u32 fileId) {
    Unk80024914 *scripts = lbl_8063E9B0;
    GScache::unlockCacheEntry(fsysId, fileId);
    void *file = GScache::getCachedFile(fsysId, fileId);
    if (file == NULL) {
        return NULL;
    }

    if (scripts != NULL) {
        if (fsysId == 12) {
            fn_80025048(scripts, 0, fsysId, fileId);
            return file;
        }
        if (usesScript2(fsysId)) {
            fn_80025048(scripts, 2, fsysId, fileId);
            fn_80025360(scripts, fsysId);
            return file;
        }
    }

    if (!lbl_8063F640->fn_802268F4() && file != NULL) {
        lbl_8063F640->fn_80226928(file);
    }
    return file;
}

// TODO Name: takes the file from the effect sequences
bool fn_80007E50(void *buffer, u32 fsysId, u32 fileId) {
    Unk8063EAF0 *pool = fn_8004D80C();
    if (pool != NULL) {
        pool->fn_8004DBBC(fsysId, fileId);
    }
    return true;
}

// TODO Name: for the effect sequences
void *fn_80007EA0(u32 fsysId, u32 fileId, u32 size) {
    return createEntry(fsysId, fileId, size, fn_80007E50);
}

// TODO Name: gives the file to the effect sequences
void *fn_80007F14(u32 fsysId, u32 fileId) {
    Unk8063EAF0 *pool = fn_8004D80C();
    void *file = finishEntry(fsysId, fileId);
    if (file != NULL && pool != NULL) {
        pool->fn_8004DB54(fsysId, fileId);
    }
    return file;
}

// TODO Name: closes a file that fn_8025006C opened
bool fn_80007FA0(void *buffer, u32 fsysId, u32 fileId) {
    if (buffer != NULL) {
        fn_8025008C(buffer);
    }
    return true;
}

// TODO Name: for the files that fn_8025006C opens
void *fn_80007FCC(u32 fsysId, u32 fileId, u32 size) {
    return createEntry(fsysId, fileId, size, fn_80007FA0);
}

// TODO Name: opens the file, except in archive 10
void *fn_80008040(u32 fsysId, u32 fileId) {
    void *file = finishEntry(fsysId, fileId);
    if (fsysId != 10 && file != NULL) {
        fn_8025006C((u32 *)file);
    }
    return file;
}

// TODO Name: closes a file that fn_8025005C opened
bool fn_800080A0(void *buffer, u32 fsysId, u32 fileId) {
    if (buffer != NULL) {
        fn_8025007C(buffer);
    }
    return true;
}

// TODO Name: for the files that fn_8025005C opens
void *fn_800080CC(u32 fsysId, u32 fileId, u32 size) {
    return createEntry(fsysId, fileId, size, fn_800080A0);
}

// TODO Name: opens the file, except in archive 10
void *fn_80008140(u32 fsysId, u32 fileId) {
    void *file = finishEntry(fsysId, fileId);
    if (fsysId != 10 && file != NULL) {
        fn_8025005C(file);
    }
    return file;
}

// TODO Name: nothing to free, for the files of type 0xD
bool fn_800081A0(void *buffer, u32 fsysId, u32 fileId) {
    return true;
}

// TODO Name: for the files of type 0xD
void *fn_800081A8(u32 fsysId, u32 fileId, u32 size) {
    return createEntry(fsysId, fileId, size, fn_800081A0);
}

// TODO Name: nothing to open, for the files of type 0xD
void *fn_8000821C(u32 fsysId, u32 fileId) {
    return finishEntry(fsysId, fileId);
}

// TODO Name: closes the data table that was read from the file
bool fn_80008260(void *buffer, u32 fsysId, u32 fileId) {
    switch (fileId) {
        case 0x00800200: lbl_8063CE34._00.fn_80391114(); break;
        case 0x007D0200: lbl_8063CE34._04.fn_803908B4(); break;
        case 0x007B0200: lbl_8063CE34._08.fn_8038F804(); break;
        case 0x007C0200: lbl_8063CE34.itemData.fn_8038FCDC(); break;
        case 0x00810200: lbl_8063CE34.speciesData.fn_80391824(); break;
        case 0x00820200: lbl_8063CE34._14.fn_80392234(); break;
        case 0x00840200: lbl_8063CE34.moveData.fn_80392AD0(); break;
        case 0x007F0200: lbl_8063CE34.expData.fn_803924F8(); break;
        case 0x00830200: lbl_8063CE34._20.fn_80390324(); break;
        case 0x007E0200: lbl_8063CE34._24.fn_803905F8(); break;
        case 0x00850200: lbl_8063CE34._28.fn_80395D7C(); break;
        case 0x00860200: lbl_8063CE34._2c.fn_80395190(); break;
        case 0x00870200: lbl_8063CE34._30.fn_80395A20(); break;
        case 0x0BB70200: lbl_8063CE34._34.fn_80390BC4(); break;
        case 0x11830200: lbl_8063CE34._38.fn_8039633C(); break;
        case 0x11C00200: lbl_8063CE34._3c.fn_803915EC(); break;
        case 0x12330200: lbl_8063CE34._40.fn_8038FAA4(); break;
        case 0x12880200: lbl_8063CE34._44.fn_80396634(); break;
        case 0x12A90200: lbl_8063CE34.levelUpMoveData.fn_803927B8(); break;
        case 0x16410200: lbl_8063CE34._4c.fn_803969C4(); break;
        case 0x1B070200: lbl_8063CE34._50.fn_80396C98(); break;
        case 0x1BF50200: lbl_8063CE34._54.fn_803970A4(); break;
        case 0x1CE50200: lbl_8063CE34._58.fn_8039754C(); break;
        case 0x1D5A0200: lbl_8063CE34._5c.fn_80397874(); break;
        case 0x1D9C0200: lbl_8063CE34._60.fn_80397E10(); break;
        case 0x1D9D0200: lbl_8063CE34._64.fn_80398578(); break;
        case 0x1DAF0200: lbl_8063CE34._68.fn_803988B4(); break;
        case 0x20A70200: lbl_8063CE34._6c.fn_80398BA4(); break;
        case 0x21150200: lbl_8063CE34._70.fn_80398EFC(); break;
        case 0x215B0200: lbl_8063CE34._74.fn_803994BC(); break;
        case 0x216E0200: lbl_8063CE34._78.fn_803997B0(); break;
        case 0x23550200: lbl_8063CE34._7c.fn_80399BF0(); break;
        case 0x27CD0200: lbl_8063CE34._80.fn_80399EAC(); break;
    }
    return true;
}

// TODO Name: for the data tables
void *fn_800087A0(u32 fsysId, u32 fileId, u32 size) {
    return createEntry(fsysId, fileId, size, fn_80008260);
}

// TODO Name: opens the data table that was read from the file
void *fn_80008814(u32 fsysId, u32 fileId) {
    void *file = finishEntry(fsysId, fileId);
    switch (fileId) {
        case 0x00800200: lbl_8063CE34._00.fn_80390FB0((DataTableHeader *)file); break;
        case 0x007D0200: lbl_8063CE34._04.fn_80390750((DataTableHeader *)file); break;
        case 0x007B0200: lbl_8063CE34._08.fn_8038F6A0((DataTableHeader *)file); break;
        case 0x007C0200: lbl_8063CE34.itemData.fn_8038FB78((DataTableHeader *)file); break;
        case 0x00810200: lbl_8063CE34.speciesData.fn_803916C0((DataTableHeader *)file); break;
        case 0x00820200: lbl_8063CE34._14.fn_803920D0((DataTableHeader *)file); break;
        case 0x00840200: lbl_8063CE34.moveData.fn_8039296C((DataTableHeader *)file); break;
        case 0x007F0200: lbl_8063CE34.expData.fn_80392394((DataTableHeader *)file); break;
        case 0x00830200: lbl_8063CE34._20.fn_803901C0((DataTableHeader *)file); break;
        case 0x007E0200: lbl_8063CE34._24.fn_80390494((DataTableHeader *)file); break;
        case 0x00850200: lbl_8063CE34._28.fn_80395C18((DataTableHeader *)file); break;
        case 0x00860200: lbl_8063CE34._2c.fn_8039502C((DataTableHeader *)file); break;
        case 0x00870200:
            lbl_8063CE34._30.fn_803958BC((DataTableHeader *)file);
            fn_8038F1CC(&lbl_8063CE34);
            break;
        case 0x0BB70200: lbl_8063CE34._34.fn_80390A60((DataTableHeader *)file); break;
        case 0x11830200: lbl_8063CE34._38.fn_803961D8((DataTableHeader *)file); break;
        case 0x11C00200: lbl_8063CE34._3c.fn_80391488((DataTableHeader *)file); break;
        case 0x12330200: lbl_8063CE34._40.fn_8038F940((DataTableHeader *)file); break;
        case 0x12880200: lbl_8063CE34._44.fn_803964D0((DataTableHeader *)file); break;
        case 0x12A90200: lbl_8063CE34.levelUpMoveData.fn_80392654((DataTableHeader *)file); break;
        case 0x16410200: lbl_8063CE34._4c.fn_80396860((DataTableHeader *)file); break;
        case 0x1B070200: lbl_8063CE34._50.fn_80396B34((DataTableHeader *)file); break;
        case 0x1BF50200: lbl_8063CE34._54.fn_80396F40((DataTableHeader *)file); break;
        case 0x1CE50200: lbl_8063CE34._58.fn_803973E8((DataTableHeader *)file); break;
        case 0x1D5A0200: lbl_8063CE34._5c.fn_80397710((DataTableHeader *)file); break;
        case 0x1D9C0200: lbl_8063CE34._60.fn_80397CAC((DataTableHeader *)file); break;
        case 0x1D9D0200: lbl_8063CE34._64.fn_80398414((DataTableHeader *)file); break;
        case 0x1DAF0200: lbl_8063CE34._68.fn_80398750((DataTableHeader *)file); break;
        case 0x20A70200: lbl_8063CE34._6c.fn_80398A40((DataTableHeader *)file); break;
        case 0x21150200: lbl_8063CE34._70.fn_80398D98((DataTableHeader *)file); break;
        case 0x215B0200: lbl_8063CE34._74.fn_80399358((DataTableHeader *)file); break;
        case 0x216E0200: lbl_8063CE34._78.fn_8039964C((DataTableHeader *)file); break;
        case 0x23550200: lbl_8063CE34._7c.fn_80399A8C((DataTableHeader *)file); break;
        case 0x27CD0200: lbl_8063CE34._80.fn_80399D48((DataTableHeader *)file); break;
    }
    return file;
}

// TODO Name: frees the GSscene that fn_80008F20 made from the file
bool fn_80008E0C(void *buffer, u32 fsysId, u32 fileId) {
    if (buffer != NULL) {
        delete (GSscene *)buffer;
    }
    return true;
}

// TODO Name: releases the data of a scene
bool fn_80008E3C(void *buffer, u32 fsysId, u32 fileId) {
    if (buffer != NULL) {
        fn_801E37F0((GSsceneData *)buffer);
    }
    return true;
}

// TODO Name: for the scenes
void *fn_80008E68(u32 fsysId, u32 fileId, u32 size) {
    size = OSRoundUp32B(size);
    void *buffer;
    if (fn_80007B18(fsysId) || fsysId == 7850 || fsysId == 12) {
        buffer = GScache::createCacheEntryOnHeapAligned(gUnkHeap2, size, FILE_ALIGNMENT, fsysId, fileId, fn_80008E3C);
    } else {
        buffer = GScache::createCacheEntryAligned(size, FILE_ALIGNMENT, fsysId, fileId, fn_80008E3C);
    }
    GScache::lockCacheEntry(fsysId, fileId);
    return buffer;
}

// TODO Name: the scene becomes the current one if it is that of the current floor
void *fn_80008F20(u32 fsysId, u32 fileId) {
    GSsceneData *sceneData = (GSsceneData *)finishEntry(fsysId, fileId);
    if (sceneData != NULL) {
        fn_801E34DC(sceneData, (u32)sceneData);
    }

    gsapi::GSfloor *floor = lbl_8063F640->fn_802275FC(lbl_8063F640->fn_8022683C());
    if (floor != NULL && fileId == floor->fn_8000AB0C()) {
        u32 sceneId = withFileType(fileId, 0x2600);
        GSscene *scene = new GSscene(sceneData);
        GShierarchyModule::setCurrentScene(scene);
        GScache::setCacheEntryBuffer(scene, fsysId, sceneId, fn_80008E0C);
    }
    return sceneData;
}

// TODO Name: releases the data that fn_800090C0 opened
bool fn_80009020(void *buffer, u32 fsysId, u32 fileId) {
    if (buffer != NULL) {
        fn_801E3BA0((Unk801E3920 *)buffer);
    }
    return true;
}

// TODO Name: for the files of type 3
void *fn_8000904C(u32 fsysId, u32 fileId, u32 size) {
    return createEntry(fsysId, fileId, size, fn_80009020);
}

// TODO Name: opens a file of type 3
void *fn_800090C0(u32 fsysId, u32 fileId) {
    Unk801E3920 *data = (Unk801E3920 *)finishEntry(fsysId, fileId);
    if (data != NULL) {
        fn_801E3920(data, (u32)data);
    }
    return data;
}

// TODO Name: releases the data that fn_800091BC opened
bool fn_8000911C(void *buffer, u32 fsysId, u32 fileId) {
    if (buffer != NULL) {
        fn_801E3E80((Unk801E3C94 *)buffer);
    }
    return true;
}

// TODO Name: for the files of type 4
void *fn_80009148(u32 fsysId, u32 fileId, u32 size) {
    return createEntry(fsysId, fileId, size, fn_8000911C);
}

// TODO Name: opens a file of type 4
void *fn_800091BC(u32 fsysId, u32 fileId) {
    Unk801E3C94 *data = (Unk801E3C94 *)finishEntry(fsysId, fileId);
    if (data != NULL) {
        fn_801E3C94(data, (u32)data);
    }
    return data;
}

// TODO Name: nothing to free, for the particles
bool fn_80009218(void *buffer, u32 fsysId, u32 fileId) {
    return true;
}

// TODO Name: for the particles
void *fn_80009220(u32 fsysId, u32 fileId, u32 size) {
    return createEntry(fsysId, fileId, size, fn_80009218);
}

// TODO Name: frees the particle data made by fn_800092E8, then its file
bool fn_80009294(void *buffer, u32 fsysId, u32 fileId) {
    if (buffer != NULL) {
        fn_80206DF4(buffer);
    }
    GScache::freeFileCacheEntry(fsysId, withFileType(fileId, 0xA00));
    return true;
}

// TODO Name: makes the particle data from the file
void *fn_800092E8(u32 fsysId, u32 fileId) {
    void *data = fn_80206D8C(finishEntry(fsysId, fileId));
    if (data != NULL) {
        GScache::setCacheEntryBuffer(data, fsysId, withFileType(fileId, 0xE00), fn_80009294);
    }
    return data;
}

// TODO Name: frees the lens flare that fn_80009448 made from the file
bool fn_80009360(void *buffer, u32 fsysId, u32 fileId) {
    GScache::freeFileCacheEntry(fsysId, withFileType(fileId, 0x2C00));
    return true;
}

// TODO Name: for the lens flares
void *fn_80009390(u32 fsysId, u32 fileId, u32 size) {
    return createEntry(fsysId, fileId, size, fn_80009360);
}

// TODO Name: frees the lens flare whose handle is in the buffer
bool fn_80009404(void *buffer, u32 fsysId, u32 fileId) {
    s32 handle = (s32)buffer;
    if (handle != 0) {
        GSlensFlare::fn_801E4BCC(handle, false);
        GSlensFlare::fn_801E4A84(handle);
    }
    return true;
}

// TODO Name: makes the lens flare from the file. The buffer of the new entry is not a pointer but the handle of the
// lens flare.
void *fn_80009448(u32 fsysId, u32 fileId) {
    s32 handle = GSlensFlare::fn_801E4970((_UnkLensFlareData_1 *)finishEntry(fsysId, fileId));
    if (handle != 0) {
        GScache::setCacheEntryBuffer((void *)handle, fsysId, withFileType(fileId, 0x2C00), fn_80009404);
    }
    return (void *)handle;
}

// TODO Name: frees the texture that fn_80009590 made from the file
bool fn_800094C0(void *buffer, u32 fsysId, u32 fileId) {
    GScache::freeFileCacheEntry(fsysId, withFileType(fileId, 0x1000));
    return true;
}

// TODO Name: for the textures
void *fn_800094F0(u32 fsysId, u32 fileId, u32 size) {
    return createEntry(fsysId, fileId, size, fn_800094C0);
}

// TODO Name: frees the texture that fn_80009590 made
bool fn_80009564(void *buffer, u32 fsysId, u32 fileId) {
    GStexture *texture = (GStexture *)buffer;
    if (texture != NULL) {
        texture->fn_8023E2D0();
    }
    return true;
}

// TODO Name: makes the texture from the file, with at least GX_NEAR_MIP_NEAR as filters
void *fn_80009590(u32 fsysId, u32 fileId) {
    GStexture *texture = fn_8023D6CC(finishEntry(fsysId, fileId));
    if (texture != NULL) {
        fn_8023E3C8(texture,
                    texture->mMinFilter < GX_NEAR_MIP_NEAR ? GX_NEAR_MIP_NEAR : texture->mMinFilter,
                    texture->mMagFilter < GX_NEAR_MIP_NEAR ? GX_NEAR_MIP_NEAR : texture->mMagFilter,
                    texture->mFilterFlags);
    }
    if (texture != NULL) {
        GScache::setCacheEntryBuffer(texture, fsysId, withFileType(fileId, 0x1000), fn_80009564);
    }
    return texture;
}

// TODO Name: for the type 0xE of lbl_8044E828
bool fn_80009640() {
    return GSfsys::fn_802499E4();
}

// TODO Name: for the type 0xF
bool fn_80009644(u32 fsysId) {
    return GSfsys::fn_802499EC(fsysId);
}

// TODO Name: for the type 0x10
void *fn_80009648(u32 fsysId, u32 fileId, u32 size) {
    return GSfsys::fn_80249A28(fsysId, fileId, size);
}

// TODO Name: for the type 0x11
void *fn_8000964C(u32 fsysId, u32 fileId, u32 size) {
    return GSfsys::fn_80249A44(fsysId, fileId, size);
}

// TODO Name: for the files of type 0x14
void *fn_80009650(u32 fsysId, u32 fileId, u32 size) {
    return createEntry(fsysId, fileId, size, NULL);
}

// TODO Name: nothing to open, for the files of type 0x14
void *fn_800096C0(u32 fsysId, u32 fileId) {
    return finishEntry(fsysId, fileId);
}

// TODO Name: for the files of type 0x15
void *fn_80009704(u32 fsysId, u32 fileId, u32 size) {
    return createEntry(fsysId, fileId, size, NULL);
}

// TODO Name: nothing to open, for the files of type 0x15
void *fn_80009774(u32 fsysId, u32 fileId) {
    return finishEntry(fsysId, fileId);
}
