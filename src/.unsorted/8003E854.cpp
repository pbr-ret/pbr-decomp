#include ".unsorted/8003E854.hpp"

#include ".unsorted/8038F1CC.hpp"
#include "gs/GScache.hpp"
#include "gs/GSfsys.hpp"
#include "gs/GShierarchyModule.hpp"
#include "gs/GSmem.hpp"
#include "gs/GSobject.hpp"
#include "gs/GSsceneData.hpp"
#include "gs/GSthread.hpp"
#include "gs/render/GStexture.hpp"
#include "gs/scene/GSmaterial.hpp"
#include "gs/scene/GSmesh.hpp"

#include <string.h>

#include "common.hpp"

// TODO Defined by a gs unit that has no declaration for it yet.
extern "C" void fn_80203810(GSobject *object);

// File id of a slot entry that uses the material of the object before it.
static const u32 MATERIAL_OF_PREVIOUS_OBJECT = 0x64;

// TODO The engine classes below have no accessor for these members yet. These helpers read and write them at their
// offset, like those of 80036F88.cpp; they go away once GSobject, GSnull and GSmaterial have the accessors.
template <typename T>
static inline T &engineMember(const void *object, u32 offset) {
    return *(T *)((u8 *)object + offset);
}

static inline u16 &getObjectFlags(GSobject *object) {
    return engineMember<u16>(object, 0xDC);
}

static inline void setObjectCamera(GSobject *object, GScamera *camera) {
    engineMember<GScamera *>(object, 0x3C) = camera;
}

static inline GSmaterial *getMeshMaterial(GSobject *object, u16 index) {
    if (!engineMember<GSmesh **>(object, 0x1C)) {
        return NULL;
    }
    if (index >= engineMember<u16>(object, 0xE6)) {
        return NULL;
    }
    return engineMember<GSmesh **>(object, 0x1C)[index]->getMaterial();
}

static inline u16 &getNodeFlags(GSnull *node) {
    return engineMember<u16>(node, 0x10);
}

static inline GSnull *getNodeParent(GSnull *node) {
    return engineMember<GSnull *>(node, 0xC0);
}

// GSmaterial::releaseTexture, then the new texture.
static inline void setMaterialTexture(GSmaterial *material, GStexture *texture) {
    if (engineMember<GSmaterialData *>(material, 0x8)->_50) {
        if (engineMember<GStexture *>(material, 0x14) && (engineMember<u32>(material, 0x28) & (1 << 0))) {
            engineMember<GStexture *>(material, 0x14)->fn_8023E2D0();
            engineMember<u32>(material, 0x28) &= ~(1 << 0);
        }
        engineMember<GStexture *>(material, 0x14) = texture;
    }
}

static inline u32 getFileType(u32 fileId) {
    return (fileId >> 9) & 0x3F;
}

// TODO Name: empties the list
void fn_8003E854(Unk8003E854 *list) {
    list->_008[0] = 0;
    list->_0D4[0] = 0;
    list->_000 = 0;
    list->_004 = 0;
}

// TODO Name: adds a file to the list, and to the files to load when load is set and it is not there yet
void fn_8003E86C(Unk8003E854 *list, u32 fileId, BOOL load) {
    if (list->_000 >= 50) {
        return;
    }
    list->_008[list->_000++] = fileId;
    list->_008[list->_000] = 0;
    if (!load) {
        return;
    }
    for (u32 i = 0; i < list->_004; i++) {
        if (list->_0D4[i] == fileId) {
            return;
        }
    }
    list->_0D4[list->_004++] = fileId;
    list->_0D4[list->_004] = 0;
}

// TODO Name: the number of files to load
u32 fn_8003E8F8(Unk8003E854 *list) {
    return list->_004;
}

// TODO Name: the files to load
u32 *fn_8003E900(Unk8003E854 *list) {
    return list->_0D4;
}

// TODO Name: every file of the list
u32 *fn_8003E908(Unk8003E854 *list) {
    return list->_008;
}

Unk8003E910::Unk8003E910() {
    _004 = 0;
    _001 = 0;
    fn_8003E9A0(this);
}

Unk8003E910::~Unk8003E910() {
    fn_8003EAB0(this);
}

// TODO Name: clears every slot, without freeing anything
void fn_8003E9A0(Unk8003E910 *arg0) {
    arg0->_004 = 0;
    arg0->_008 = 0;
    memset(&arg0->_00C, 0, sizeof(arg0->_00C));
    for (s32 i = 0; i < 10; i++) {
        Unk8003E9A0 *slot = &arg0->_018[i];
        slot->_00 = false;
        slot->_01 = 0xFF;
        slot->_04 = 0;
        for (s32 j = 0; j < 5; j++) {
            Unk8003EDEC *entry = &slot->_0C[j];
            entry->_14 = NULL;
            entry->_18 = NULL;
            entry->_1C = NULL;
            entry->_00 = 0;
            entry->_0C = 0;
            entry->_04 = 0;
            entry->_10 = 0;
            entry->_08 = 0;
        }
    }
}

// TODO Name: frees the objects of every slot and releases their files
void fn_8003EAB0(Unk8003E910 *arg0) {
    arg0->_008 = 0;
    for (s32 i = 0; i < 10; i++) {
        Unk8003E9A0 *slot = &arg0->_018[i];
        slot->_00 = false;
        slot->_01 = 0xFF;
        for (s32 j = 0; j < 5; j++) {
            Unk8003EDEC *entry = &slot->_0C[j];
            if (entry->_14 != NULL) {
                delete entry->_14;
                entry->_14 = NULL;
            }
            if (entry->_18 != NULL && entry->_00 != MATERIAL_OF_PREVIOUS_OBJECT) {
                delete entry->_18;
            }
            entry->_18 = NULL;
            if (entry->_00 != 0 && entry->_00 != MATERIAL_OF_PREVIOUS_OBJECT) {
                GScache::decrementRefCount(slot->_04, entry->_00);
                entry->_00 = 0;
            }
            if (entry->_04 != 0) {
                GScache::decrementRefCount(slot->_04, entry->_04);
                entry->_04 = 0;
            }
        }
    }
    if (arg0->_00C._8 != 0) {
        GScache::decrementRefCount(arg0->_00C._4, arg0->_00C._8);
    }
    memset(&arg0->_00C, 0, sizeof(arg0->_00C));
}

// TODO Name: the texture of the material file fileId for the variant _003, or 0
u32 fn_8003EBCC(Unk8003E910 *arg0, u32 fileId) {
    u8 arg1 = arg0->_001;
    if (fileId == 0 || arg0->_003 == 0) {
        return 0;
    }
    s32 rowCount = lbl_8063CE34._80.fn_80399F14();
    for (s32 i = 0; i < rowCount; i++) {
        if (fileId == lbl_8063CE34._80.fn_80399F64(i, arg1)) {
            if (arg0->_003 == 1) {
                return lbl_8063CE34._80.fn_80399FB8(i, arg1);
            }
            if (arg0->_003 == 2) {
                return lbl_8063CE34._80.fn_8039A010(i, arg1);
            }
        }
    }
    return 0;
}

// TODO Name: finds the texture _00C and adds it to the list, returns its file id or 0
u32 fn_8003ECA4(Unk8003E910 *arg0, s32 model, u32 fsysId, Unk8003E854 *list) {
    u8 arg1 = arg0->_001;
    if (arg0->_003 == 0) {
        return 0;
    }
    s32 rowCount = lbl_8063CE34._80.fn_80399F14();
    memset(&arg0->_00C, 0, sizeof(arg0->_00C));
    u32 fileId;
    for (s32 i = 0; i < rowCount; i++) {
        if (model != lbl_8063CE34._80.fn_80399F30(i)) {
            continue;
        }
        u32 mesh = lbl_8063CE34._80.fn_80399F64(i, arg1);
        if (mesh >= 0x100) {
            continue;
        }
        fileId = 0;
        if (arg0->_003 == 1) {
            fileId = lbl_8063CE34._80.fn_80399FB8(i, arg1);
        } else if (arg0->_003 == 2) {
            fileId = lbl_8063CE34._80.fn_8039A010(i, arg1);
        }
        if (fileId != 0) {
            fn_8003E86C(list, fileId, GScache::getCachedFile(fsysId, fileId) == NULL);
            arg0->_00C._0 = mesh;
            arg0->_00C._4 = fsysId;
            arg0->_00C._8 = fileId;
            return fileId;
        }
    }
    return 0;
}

// TODO Name: prepares the files of a part, and loads them when list is NULL
void fn_8003EDEC(Unk8003E910 *arg0, s32 rowIndex, Unk8003E9A0 *slot, BOOL arg3, Unk8003E854 *list) {
    u32 hiddenNodes[4];
    u32 indices[5];
    u32 *index;
    s32 i;
    Unk8003EDEC *entry;
    indices[0] = lbl_8063CE34._2c.fn_80395490(rowIndex);
    indices[1] = lbl_8063CE34._2c.fn_80395530(rowIndex);
    indices[2] = lbl_8063CE34._2c.fn_803955D0(rowIndex);
    indices[3] = lbl_8063CE34._2c.fn_80395670(rowIndex);
    indices[4] = lbl_8063CE34._2c.fn_80395710(rowIndex);
    hiddenNodes[0] = lbl_8063CE34._2c.fn_80395268(rowIndex);
    hiddenNodes[1] = lbl_8063CE34._2c.fn_803952A0(rowIndex);
    hiddenNodes[2] = lbl_8063CE34._2c.fn_803952D8(rowIndex);
    hiddenNodes[3] = lbl_8063CE34._2c.fn_80395310(rowIndex);

    if (arg0->_001) {
        slot->_0C[0]._0C = lbl_8063CE34._2c.fn_8039545C(rowIndex);
        slot->_0C[1]._0C = lbl_8063CE34._2c.fn_803954FC(rowIndex);
        slot->_0C[2]._0C = lbl_8063CE34._2c.fn_8039559C(rowIndex);
        slot->_0C[3]._0C = lbl_8063CE34._2c.fn_8039563C(rowIndex);
        slot->_0C[4]._0C = lbl_8063CE34._2c.fn_803956DC(rowIndex);
        Unk8003EDEC *current = slot->_0C;
        for (index = indices; current != slot->_0C + 5; current++, index++) {
            switch (getFileType(current->_0C)) {
                case 3: current->_08 = lbl_8063CE34._28.fn_8039603C(arg0->_004, *index); break;
                case 4:
                    current->_08 = lbl_8063CE34._28.fn_803960E4(arg0->_004, *index);
                    current->_10 = fn_8003EBCC(arg0, current->_0C);
                    break;
                default:
                    if (current->_0C == MATERIAL_OF_PREVIOUS_OBJECT) {
                        current->_08 = lbl_8063CE34._28.fn_803960E4(arg0->_004, *index);
                    } else {
                        current->_08 = 0;
                    }
                    break;
            }
        }
        index = hiddenNodes;
        for (i = 0; i < 4; i++, index++) {
            if (*index == 7) {
                slot->_08[i] = 0xFF;
            } else {
                slot->_08[i] = lbl_8063CE34._28.fn_80396090(arg0->_004, *index);
            }
        }
    } else {
        slot->_0C[0]._0C = lbl_8063CE34._2c.fn_80395428(rowIndex);
        slot->_0C[1]._0C = lbl_8063CE34._2c.fn_803954C8(rowIndex);
        slot->_0C[2]._0C = lbl_8063CE34._2c.fn_80395568(rowIndex);
        slot->_0C[3]._0C = lbl_8063CE34._2c.fn_80395608(rowIndex);
        slot->_0C[4]._0C = lbl_8063CE34._2c.fn_803956A8(rowIndex);
        entry = slot->_0C;
        for (index = indices; entry != slot->_0C + 5; entry++, index++) {
            switch (getFileType(entry->_0C)) {
                case 3: entry->_08 = lbl_8063CE34._28.fn_80395F40(arg0->_004, *index); break;
                case 4:
                    entry->_08 = lbl_8063CE34._28.fn_80395FE8(arg0->_004, *index);
                    entry->_10 = fn_8003EBCC(arg0, entry->_0C);
                    break;
                default:
                    if (entry->_0C == MATERIAL_OF_PREVIOUS_OBJECT) {
                        entry->_08 = lbl_8063CE34._28.fn_80395FE8(arg0->_004, *index);
                    } else {
                        entry->_08 = 0;
                    }
                    break;
            }
        }
        index = hiddenNodes;
        for (i = 0; i < 4; i++, index++) {
            if (*index == 7) {
                slot->_08[i] = 0xFF;
            } else {
                slot->_08[i] = lbl_8063CE34._28.fn_80395F94(arg0->_004, *index);
            }
        }
    }

    slot->_00 = true;
    for (entry = slot->_0C; entry != slot->_0C + 5; entry++) {
        if (entry->_0C == 0 || entry->_0C == MATERIAL_OF_PREVIOUS_OBJECT || entry->_0C == entry->_00) {
            continue;
        }
        void *file = GScache::getCachedFile(slot->_04, entry->_0C);
        if (list != NULL) {
            fn_8003E86C(list, entry->_0C, file == NULL);
        } else {
            if (file == NULL) {
                GSfsys::loadFsysEntry(slot->_04, entry->_0C);
                while (GScache::getCachedFile(slot->_04, entry->_0C) == NULL) {
                    GSthreadManager::sInstance->sleepCurrentThread();
                }
            }
            GScache::incrementRefCount(slot->_04, entry->_0C);
        }
        if (entry->_10 != 0) {
            void *texture = GScache::getCachedFile(slot->_04, entry->_10);
            if (list != NULL) {
                fn_8003E86C(list, entry->_10, texture == NULL);
            } else {
                if (texture == NULL) {
                    GSfsys::loadFsysEntry(slot->_04, entry->_10);
                    while (GScache::getCachedFile(slot->_04, entry->_10) == NULL) {
                        GSthreadManager::sInstance->sleepCurrentThread();
                    }
                }
                GScache::incrementRefCount(slot->_04, entry->_10);
            }
        }
    }
}

// TODO Name: loads the parts of trainer model arg1; parts has 10 entries and may be NULL
BOOL fn_8003F29C(Unk8003E910 *arg0, u32 arg1, u32 arg2, s8 arg3, u8 *parts, u32 arg5) {
    if (arg1 >= lbl_8063CE34._28.fn_80395DE4()) {
        return FALSE;
    }

    u8 noParts[10];
    if (parts == NULL) {
        memset(noParts, 0, sizeof(noParts));
        parts = noParts;
    }

    arg0->_004 = arg1;
    arg0->_001 = arg2;
    if (arg3 >= 0) {
        arg0->_003 = arg3;
    }

    s32 rowIndex;
    u32 fsysId;
    u32 fileId;
    if (arg2) {
        fsysId = lbl_8063CE34._28.fn_80395ED8(arg1);
        fileId = lbl_8063CE34._28.fn_80395F0C(arg1);
    } else {
        fsysId = lbl_8063CE34._28.fn_80395E70(arg1);
        fileId = lbl_8063CE34._28.fn_80395EA4(arg1);
    }
    if (fsysId == 0 || fileId == 0) {
        return FALSE;
    }

    Unk8003E854 list;
    fn_8003E854(&list);
    if (lbl_8063CE34._28.fn_80395E00(arg1)) {
        if (arg5) {
            fn_8003E86C(&list, fileId, GScache::getCachedFile(fsysId, fileId) == NULL);
            fn_8003ECA4(arg0, arg1, fsysId, &list);
        }
        rowIndex = lbl_8063CE34._28.fn_80395E38(arg1) * 10;
        for (s32 i = 0; i < 10; i++, rowIndex++, parts++) {
            Unk8003E9A0 *slot = &arg0->_018[i];
            if (slot->_01 != *parts) {
                slot->_01 = *parts;
                u16 partCount = lbl_8063CE34._30.fn_80395B0C(rowIndex);
                u16 firstPart = lbl_8063CE34._30.fn_80395AA4(rowIndex);
                s32 part = slot->_01;
                if (partCount > part) {
                    slot->_04 = fsysId;
                    fn_8003EDEC(arg0, firstPart + part, slot, FALSE, &list);
                }
            }
        }
    }

    if (fn_8003E8F8(&list) != 0) {
        arg0->_002 = true;
        GSfsys::requestLoadFsysEntries(fsysId, fn_8003E900(&list), fn_8003F51C, (u32)arg0, 0);
        while (arg0->_002) {
            GSthreadManager::sInstance->sleepCurrentThread();
        }
    }
    for (u32 *id = fn_8003E908(&list); *id != 0; id++) {
        GScache::incrementRefCount(fsysId, *id);
    }
    return TRUE;
}

// TODO Name: callback of fn_8003F29C, called when the files are loaded; arg1 is the Unk8003E910
void fn_8003F51C(u32 arg0, u32 arg1, u32 arg2) {
    ((Unk8003E910 *)arg1)->_002 = false;
}

// TODO Name: selects part of slot
BOOL fn_8003F528(Unk8003E910 *arg0, u32 slot, u32 part) {
    if (!lbl_8063CE34._28.fn_80395E00(arg0->_004)) {
        return FALSE;
    }
    s32 rowIndex = lbl_8063CE34._28.fn_80395E38(arg0->_004);
    Unk8003E9A0 *selected = &arg0->_018[slot];
    if (selected->_01 != part) {
        u16 partCount = lbl_8063CE34._30.fn_80395B0C(rowIndex * 10 + slot);
        u16 firstPart = lbl_8063CE34._30.fn_80395AA4(rowIndex * 10 + slot);
        if (partCount > (s32)part) {
            selected->_01 = part;
            fn_8003EDEC(arg0, firstPart + part, selected, TRUE, NULL);
            return TRUE;
        }
    }
    return FALSE;
}

// TODO Name: selects the part of all 10 slots
BOOL fn_8003F604(Unk8003E910 *arg0, u8 *parts) {
    s32 rowIndex;
    BOOL changed = FALSE;
    if (!lbl_8063CE34._28.fn_80395E00(arg0->_004)) {
        return FALSE;
    }
    rowIndex = lbl_8063CE34._28.fn_80395E38(arg0->_004) * 10;
    for (s32 i = 0; i < 10; i++, rowIndex++, parts++) {
        Unk8003E9A0 *slot = &arg0->_018[i];
        if (slot->_01 != *parts) {
            u16 partCount = lbl_8063CE34._30.fn_80395B0C(rowIndex);
            u16 firstPart = lbl_8063CE34._30.fn_80395AA4(rowIndex);
            s32 part = *parts;
            if (partCount > part) {
                slot->_01 = part;
                fn_8003EDEC(arg0, firstPart + part, slot, TRUE, NULL);
                changed = TRUE;
            }
        }
    }
    return changed;
}

// Gives the texture filters that use its mipmaps.
static inline void setTextureFilters(GStexture *texture) {
    fn_8023E3C8(texture,
                texture->mMinFilter < GX_NEAR_MIP_NEAR ? GX_NEAR_MIP_NEAR : texture->mMinFilter,
                texture->mMagFilter < GX_NEAR_MIP_NEAR ? GX_NEAR_MIP_NEAR : texture->mMagFilter,
                texture->mFilterFlags);
}

// TODO Name: creates the objects of the parts that changed and attaches them to the trainer
BOOL fn_8003F6F4(Unk8003E910 *arg0, GSobject *object, bool arg2) {
    Unk8003E9A0 *slot;
    u32 oldFileId;
    GSobject *oldObject;
    Unk8003E9A0 *slots;
    s32 i;
    u32 fsysId;
    u32 oldTextureId;
    Unk8003EDEC *entry;
    u32 j;
    GSmaterial *oldMaterial;
    arg0->_000 = arg2;
    if (object == NULL) {
        return FALSE;
    }

    if (arg0->_00C._8 != 0) {
        GStexture *texture = (GStexture *)GScache::getCachedFile(arg0->_00C._4, arg0->_00C._8);
        if (texture != NULL) {
            setTextureFilters(texture);
            GSmaterial *material = getMeshMaterial(object, arg0->_00C._0);
            if (material != NULL) {
                setMaterialTexture(material, texture);
            }
        }
    }

    slots = arg0->_018;
    for (i = 0; i < 10; i++) {
        slot = &slots[i];
        if (!slot->_00) {
            continue;
        }
        slot->_00 = false;
        j = 0;
        for (entry = slot->_0C; entry != slot->_0C + 5; entry++, j++) {
            oldFileId = entry->_00;
            fsysId = slot->_04;
            oldTextureId = entry->_04;
            if (oldFileId != MATERIAL_OF_PREVIOUS_OBJECT && oldFileId == entry->_0C) {
                continue;
            }
            oldObject = entry->_14;
            oldMaterial = entry->_18;
            if (oldFileId == MATERIAL_OF_PREVIOUS_OBJECT) {
                oldMaterial = NULL;
            }
            if (oldObject != NULL) {
                GSnull *root = oldObject->getRootNode();
                if (root != NULL && getNodeParent(root) != NULL) {
                    getNodeParent(root)->unattachChild(root);
                }
            }
            if (entry->_18 != NULL && entry->_1C != NULL) {
                object->fn_801F6304(entry->_1C);
            }
            entry->_14 = NULL;
            entry->_18 = NULL;
            entry->_00 = entry->_0C;
            u32 fileId = entry->_0C;
            entry->_04 = entry->_10;

            if (fileId != 0) {
                if (getFileType(fileId) == 3) {
                    Unk801E3920 *file = (Unk801E3920 *)GScache::getCachedFile(fsysId, fileId);
                    entry->_14 = new GSobject(NULL, file->mObject);
                    if (arg0->_000) {
                        fn_80203810(entry->_14);
                        GShierarchyModule::fn_80200858(entry->_14);
                    }
                    GSnull *node = object->getNode(entry->_08);
                    GSnull *root = entry->_14->getRootNode();
                    if (node != NULL && root != NULL) {
                        node->attachChild(7, root, NULL, 3);
                    }
                } else if (getFileType(fileId) == 4 || fileId == MATERIAL_OF_PREVIOUS_OBJECT) {
                    if (fileId == MATERIAL_OF_PREVIOUS_OBJECT) {
                        s32 previous = j - 1;
                        if (slot->_0C[previous]._14 != NULL) {
                            entry->_18 = getMeshMaterial(slot->_0C[previous]._14, 0);
                        }
                    } else {
                        Unk801E3C94 *file = (Unk801E3C94 *)GScache::getCachedFile(fsysId, fileId);
                        entry->_18 = new GSmaterial(file->mMaterial, file->mRenderSettings);
                        if (entry->_10 != 0) {
                            GStexture *texture = (GStexture *)GScache::getCachedFile(fsysId, entry->_10);
                            setTextureFilters(texture);
                            setMaterialTexture(entry->_18, texture);
                        }
                    }
                    GSmaterial *material = getMeshMaterial(object, entry->_08);
                    if (material != NULL && entry->_18 != NULL) {
                        const GSmaterialData *data = engineMember<GSmaterialData *>(material, 0xC);
                        if (data != NULL && data->mName != NULL) {
                            entry->_1C = data->mName;
                            object->fn_801F6264(data->mName, entry->_18);
                        }
                    }
                }
            }

            if (oldObject != NULL) {
                delete oldObject;
            }
            if (oldMaterial != NULL) {
                delete oldMaterial;
            }
            GScache::decrementRefCount(fsysId, oldFileId);
            GScache::decrementRefCount(fsysId, oldTextureId);
        }
    }

    for (s32 i = 0; i < 4; i++) {
        u32 index;
        if (arg0->_001) {
            index = lbl_8063CE34._28.fn_80396090(arg0->_004, i);
        } else {
            index = lbl_8063CE34._28.fn_80395F94(arg0->_004, i);
        }
        if (index != 0) {
            GSnull *node = object->getNode(index);
            if (node != NULL) {
                getNodeFlags(node) |= 0x2;
            }
        }
    }
    for (s32 i = 0; i < 10; i++) {
        for (s32 j = 0; j < 4; j++) {
            if (slots[i]._08[j] != 0xFF) {
                GSnull *node = object->getNode(slots[i]._08[j]);
                if (node != NULL) {
                    getNodeFlags(node) &= ~0x2;
                }
            }
        }
    }
    return TRUE;
}

// TODO Name: adds the objects of every slot to the render list of arg1, or removes them
void fn_8003FD78(Unk8003E910 *arg0, _UnkHierModuleClass_1 *arg1, BOOL add) {
    for (s32 i = 0; i < 10; i++) {
        for (s32 j = 0; j < 5; j++) {
            GSobject *object = arg0->_018[i]._0C[j]._14;
            if (object != NULL) {
                if (add) {
                    arg1->fn_80200C54(object);
                } else {
                    arg1->fn_80200D08(object);
                }
            }
        }
    }
}

// TODO Name: sets GSobject::_14c and _150 of the objects of every slot
void fn_8003FE04(Unk8003E910 *arg0, u16 arg1, u16 arg2, u16 arg3, u16 arg4) {
    for (u16 i = 0; i < 10; i++) {
        for (u16 j = 0; j < 5; j++) {
            GSobject *object = arg0->_018[i]._0C[j]._14;
            if (object != NULL) {
                engineMember<u16>(object, 0x14C) = arg1;
                engineMember<u16>(object, 0x14E) = arg2;
                engineMember<u16>(object, 0x150) = arg3;
                engineMember<u16>(object, 0x152) = arg4;
                getObjectFlags(object) |= 0x100;
            }
        }
    }
}

// TODO Name: sets or clears flag 1 of the objects of every slot
void fn_8003FEF0(Unk8003E910 *arg0, BOOL set) {
    for (u16 i = 0; i < 10; i++) {
        for (u16 j = 0; j < 5; j++) {
            GSobject *object = arg0->_018[i]._0C[j]._14;
            if (object != NULL) {
                if (set) {
                    getObjectFlags(object) |= 0x1;
                } else {
                    getObjectFlags(object) &= ~0x1;
                }
            }
        }
    }
}

// TODO Name: GSobject::fn_801F620C for the objects of every slot
void fn_8003FF5C(Unk8003E910 *arg0, const GScolor<u8> &color) {
    for (u16 i = 0; i < 10; i++) {
        for (u16 j = 0; j < 5; j++) {
            GSobject *object = arg0->_018[i]._0C[j]._14;
            if (object != NULL) {
                object->fn_801F620C(color);
            }
        }
    }
}

// TODO Name: GSobject::fn_801F6194 for the objects of every slot
void fn_8003FFD8(Unk8003E910 *arg0, const GScolor<u8> &color) {
    for (u16 i = 0; i < 10; i++) {
        for (u16 j = 0; j < 5; j++) {
            GSobject *object = arg0->_018[i]._0C[j]._14;
            if (object != NULL) {
                object->fn_801F6194(color);
            }
        }
    }
}

// TODO Name: sets the camera of the objects of every slot
void fn_80040054(Unk8003E910 *arg0, GScamera *camera) {
    for (u16 i = 0; i < 10; i++) {
        for (u16 j = 0; j < 5; j++) {
            GSobject *object = arg0->_018[i]._0C[j]._14;
            if (object != NULL) {
                setObjectCamera(object, camera);
            }
        }
    }
}
