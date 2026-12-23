#include ".unsorted/801697AC.hpp"

#include ".unsorted/800097D8.hpp"
#include ".unsorted/8000ADC0.hpp"
#include ".unsorted/80024DBC.hpp"
#include ".unsorted/80032FE8.hpp"
#include ".unsorted/80035CB0.hpp"
#include ".unsorted/8003E03C.hpp"
#include ".unsorted/80044F28.hpp"
#include ".unsorted/800477E8.hpp"
#include ".unsorted/8004D724.hpp"
#include ".unsorted/8005018C.hpp"
#include ".unsorted/800559D4.hpp"
#include ".unsorted/8005CEAC.hpp"
#include ".unsorted/8011C974.hpp"
#include ".unsorted/8016A25C.hpp"
#include ".unsorted/801708DC.hpp"
#include ".unsorted/8017C588.hpp"
#include ".unsorted/8017C980.hpp"
#include ".unsorted/80225E44.hpp"
#include ".unsorted/8024052C.hpp"
#include ".unsorted/8038F1CC.hpp"
#include "ds/DSbridge.hpp"
#include "ds/string_template.hpp"
#include "gs/GScache.hpp"
#include "gs/GSfsys.hpp"
#include "gs/GSmem.hpp"
#include "gs/GSthread.hpp"
#include "gs/fsys/80247038.hpp"
#include "gs/scene/GScamera.hpp"

#include "common.hpp"

extern GScamera *lbl_80496754[3];
extern f32 lbl_8063D988;

// TODO Archives that a battle loads, with 0 after the last one.
/* 0x803FC4A8 */ static const u16 lbl_803FC4A8[] = {0x1B5A, 0x1B5B, 0x1B5C, 0x1B5D, 0x1B5E, 0x1B5F, 0x1B60, 0x1B61,
                                                    0x1B62, 0x1B63, 0x1B64, 0x1B65, 0x1B66, 0x1B67, 0x1B68, 0x1B69,
                                                    0x1B6A, 0x1B6B, 0x1B6C, 0x1B6D, 0x1B76, 0};

/* 0x8063F156 */ static u8 lbl_8063F156;              // whether the files that fn_8000A814 requested are loaded
/* 0x8063F158 */ static GSthreadHandle *lbl_8063F158; // thread of fn_8016A7E0
/* 0x8063F15C */ static FloorModule_BattleMain lbl_8063F15C;
/* 0x8048CBE0 */ static Unk80225E44 lbl_8048CBE0(1000, &lbl_8063F15C);
/* 0x8048CC08 */ static Unk80225E44 lbl_8048CC08(1001, &lbl_8063F15C);
/* 0x8048CC30 */ static Unk80225E44 lbl_8048CC30(1002, &lbl_8063F15C);
/* 0x8048CC58 */ static Unk80225E44 lbl_8048CC58(1003, &lbl_8063F15C);
/* 0x8048CC80 */ static Unk80225E44 lbl_8048CC80(1004, &lbl_8063F15C);
/* 0x8048CCA8 */ static Unk80225E44 lbl_8048CCA8(1005, &lbl_8063F15C);
/* 0x8048CCD0 */ static Unk80225E44 lbl_8048CCD0(1006, &lbl_8063F15C);
/* 0x8048CCF8 */ static Unk80225E44 lbl_8048CCF8(1007, &lbl_8063F15C);
/* 0x8048CD20 */ static Unk80225E44 lbl_8048CD20(1008, &lbl_8063F15C);
/* 0x8048CD48 */ static Unk80225E44 lbl_8048CD48(1009, &lbl_8063F15C);
/* 0x8048CD70 */ static Unk80225E44 lbl_8048CD70(1010, &lbl_8063F15C);

void fn_801697AC() {
    lbl_8063F15C.fn_80169884();
    fn_8016CE24();
    fn_8017C980();
    fn_803D9BB4(fn_80058B10(false));
}

// TODO Frees the archives of lbl_803FC4A8.
void fn_801697E8() {
    for (const u16 *id = lbl_803FC4A8; *id != 0; id++) {
        GSfsys::fn_80249890(*id);
        GSfsys::releaseAllCacheEntriesForFsys(*id);
    }
}

FloorModule_BattleMain::FloorModule_BattleMain() {}

FloorModule_BattleMain::~FloorModule_BattleMain() {}

void FloorModule_BattleMain::fn_80169884() {}

void FloorModule_BattleMain::fn_8000A810(u32 floorId, u32) {
    fn_80009808(1);
    fn_80035DA4(fn_80035D9C());
}

// TODO Callback of requestLoadFsysEntries.
void fn_801698B4(u32, u32, u32) {
    lbl_8063F156 = 1;
}

// TODO Makes the camera a perspective one.
static inline void setPerspective(GScamera *camera) {
    camera->_168 = 35.f;
    camera->_17c = 0.1f;
    camera->_180 = 100000.f;
    camera->_104 = (camera->_104 & ~CAMERA_PROJECTION_MASK) | GS_CAMERA_PERSPECTIVE;
    camera->_104 |= CAMERA_FLAG_PROJECTION_DIRTY;
}

// TODO Prepares a battle: loads the field and some files for the Pokemon, then runs the script that starts it.
void FloorModule_BattleMain::fn_8000A814(u32 floorId, u32) {
    int j;
    u32 fileId;
    u32 rules;
    Unk8063EAB8 *field;
    int i;
    u32 count;
    Unk80033090 *manager;
    Unk8011C974 *settings;
    u32 type;
    Unk80035CB0 *battle = fn_80035D9C();
    fn_8017C590();
    fn_801697E8();
    lbl_8063F170 = 6;
    fn_803DFE20();
    fn_80047820();

    GScamera *camera = lbl_80496754[1];
    if (camera != NULL) {
        GSvec eye(0.f, 5.f, 20.f);
        GSvec target(0.f, 5.f, 0.f);
        if ((camera->_104 & CAMERA_PROJECTION_MASK) == GS_CAMERA_PERSPECTIVE) {
            setPerspective(camera);
        }
        camera->setLookAt(eye, GSmath::sYAxis, target);
    }
    manager = fn_80033088();
    fn_800348BC(manager, 0);
    fn_80034E68(manager, false);
    fn_80034FA4(manager, false);
    fn_80035278(manager, false);

    field = fn_80045590();
    if (field != NULL) {
        fileId = 0;
        switch (floorId) {
            case 1000: fileId = 0x2310400; break;
            case 1001: fileId = 0x2330400; break;
            case 1002: fileId = 0x2350400; break;
            case 1003: fileId = 0x2370400; break;
            case 1004: fileId = 0x2390400; break;
            case 1005: fileId = 0x23B0400; break;
            case 1006: fileId = 0x23D0400; break;
            case 1007: fileId = 0x23F0400; break;
            case 1008: fileId = 0x2410400; break;
            case 1009: fileId = 0x2430400; break;
            case 1010: fileId = 0x2450400; break;
        }
        fn_80046104(field, lbl_8063F640->fn_80226880(), fileId);
    }

    settings = fn_8011C974();
    Unk8017C604 *result = fn_8017C588();
    if (result != NULL) {
        result->fn_8017C6D8(settings);
    }
    fn_8000D26C(fn_8000C7E8());
    fn_8016A25C();
    if (lbl_8063E9B0 != NULL) {
        fn_80025278(lbl_8063E9B0, 1, "battleInit", 0, 0, 0, 0);
    }
    fn_8005CEEC();
    fn_8005CF4C();
    GSthreadManager::sInstance->sleepCurrentThread();
    GSthreadManager::sInstance->sleepCurrentThread();
    fn_8016A6BC(1);
    GSthreadManager::sInstance->sleepCurrentThread();
    GSthreadManager::sInstance->sleepCurrentThread();

    UnkClass1 files(8);
    if (field != NULL) {
        fn_80045A30(field, FALSE);
        for (i = 0; i < 4; i++) {
            if (fn_80036554(battle, i, 15, 0)) {
                int row = fn_80036554(battle, i, 18, 0);
                if (row <= 16) {
                    files.fn_80247110(lbl_8063CE34._50.fn_80396D00(row));
                    files.fn_80247110(lbl_8063CE34._50.fn_80396D9C(row));
                }
            }
        }
        if (!files.fn_802470E8()) {
            lbl_8063F156 = 0;
            GSfsys::requestLoadFsysEntries(0x1EAA, files.fn_80247180(), fn_801698B4, 0, 0);
            while (!lbl_8063F156) {
                GSthreadManager::sInstance->sleepCurrentThread();
            }
            files.fn_80247188(0x1EAA);
        }
    }

    Unk801763E4 script;
    rules = 0;
    u32 mode = 1;
    switch (settings->_0008) {
        case 2:
            type = 0;
            count = 2;
            break;
        case 4:
            type = 1;
            count = 3;
            break;
        case 1:
        case 3:
        default:
            type = 1;
            count = 2;
            break;
    }
    fn_80035E60(battle, type);
    fn_80035E70(battle, count);
    switch (settings->_000c) {
        case 0: rules = 0; break;
        case 1: rules = 1; break;
        case 2: rules = 2; break;
        case 3: rules = 3; break;
        case 4: rules = 4; break;
    }
    fn_80035E98(battle, rules);
    switch (settings->_001b) {
        case 2: mode = 2; break;
    }
    fn_80035E90(battle, mode);

    script.fn_801764BC(0x1EDD);
    lbl_8063F170 = 2;
    if (settings->_0014 == 3) {
        script.fn_80176770(lbl_8063F640->fn_8022683C(), type, count, settings->_0018, 0);
    } else {
        script.fn_80176770(lbl_8063F640->fn_8022683C(), type, count, 0, 0);
    }
    fn_8005018C(1, 1.5f);
    script.fn_801767CC("maincallback", 1, 0, 0, 0, 0);
    script.fn_801768AC();
    lbl_8063F170 = 6;
    files.fn_802471F4(0x1EAA);
    fn_8016D1C0(0);
    for (j = 0; j < 4; j++) {
        fn_8016D1C8((u8)j, 0);
    }
    lbl_8063F158 = fn_80227574(fn_8016A7E0, NULL, 0x4000, 9, 1);
    fn_800584E8();
    fn_800583A4();
    fn_8000D3C4(fn_8000C7E8());
    fn_80009808(0);
}

void FloorModule_BattleMain::fn_8000A91C(u32 floorId, u32) {}

// TODO Ends the battle and frees what it loaded.
void FloorModule_BattleMain::fn_8000A95C(u32 floorId, u32) {
    if (lbl_8063F158 != NULL) {
        lbl_8063F158->stopThread(false);
        lbl_8063F158 = NULL;
    }
    Unk8063EAF0 *effects = fn_8004D80C();
    if (effects != NULL) {
        effects->fn_8004D904();
    }
    fn_8000B570(0.5f + 30.0f * lbl_8063D988);
    fn_8000D68C(fn_8000C7E8());
    fn_8000B608(0.5f + 5.0f * lbl_8063D988);
    fn_8000B678(0.5f + 5.0f * lbl_8063D988);
    fn_8000B6B0(0.5f + 5.0f * lbl_8063D988);
    fn_8000B6E8(0.5f + 5.0f * lbl_8063D988);
    fn_8000B640(0.5f + 5.0f * lbl_8063D988);
    fn_8005D640();
    Unk8063EAB8 *field = fn_80045590();
    if (field != NULL) {
        fn_800461B8(field);
    }
    fn_8016A640();
    fn_8003E0A0();
    fn_80047860();
    GScache::freeFsysCacheEntries(0x1EAA);
    GSfsys::fn_80249890(0x1EAA);
    GSfsys::releaseAllCacheEntriesForFsys(0x1EAA);
    fn_801697E8();
    fn_803DFE24();
    GSmem::freeAllInGroup(gUnkHeap2, 100);
    lbl_8063F170 = 0;
    Unk80033090 *manager = fn_80033088();
    fn_800348BC(manager, 0);
    fn_80034E68(manager, false);
    fn_80034FA4(manager, false);
    fn_80035278(manager, false);
    static_cast<Unk80242A00 *>(GSrenderTarget::findTarget(2))->fn_80242A00(0);
    effects = fn_8004D80C();
    if (effects != NULL) {
        GXColor color;
        color.r = 0;
        color.g = 0;
        color.b = 0;
        color.a = 0;
        effects->_34c0.fn_8004EBA0(&color);
    }
    fn_8017C5D0();
}

void FloorModule_BattleMain::fn_8000A9B4(u32 floorId, u32) {}
