#include ".unsorted/800B9E10.hpp"

#include ".unsorted/8000ADC0.hpp"
#include ".unsorted/80036F88.hpp"
#include ".unsorted/8003E03C.hpp"
#include ".unsorted/800559D4.hpp"
#include ".unsorted/800598F8.hpp"
#include ".unsorted/8005A588.hpp"
#include ".unsorted/800C5968.hpp"
#include ".unsorted/800D7C90.hpp"
#include ".unsorted/800E4234.hpp"
#include ".unsorted/8011C974.hpp"
#include ".unsorted/80158E50.hpp"
#include ".unsorted/8015D390.hpp"
#include ".unsorted/80162784.hpp"
#include ".unsorted/80249D38.hpp"
#include ".unsorted/80250F18.hpp"
#include ".unsorted/80253FEC.hpp"
#include ".unsorted/8038F1CC.hpp"
#include "gs/GScache.hpp"
#include "gs/GSfsys.hpp"
#include "gs/GSinput.hpp"
#include "gs/GSmath.hpp"
#include "gs/GSmem.hpp"
#include "gs/GSmenuModule.hpp"
#include "gs/GSobject.hpp"
#include "gs/GSrender.hpp"
#include "gs/GSscene.hpp"
#include "gs/GSsceneData.hpp"
#include "gs/GSthread.hpp"
#include "gs/render/GSrenderTarget.hpp"
#include "gs/render/GStexture.hpp"
#include "gs/scene/GScamera.hpp"
#include "main.hpp"

#include <string.h>

#include "common.hpp"

// The names of a row of lbl_8063CE34._28.
// size: 0xE
struct Unk803FBD28 {
    /* 0x0 */ u16 _0;
    /* 0x2 */ u16 _2[3]; // of each color
    /* 0x8 */ u16 _8[3]; // of each color
};

/* 0x803FBD28 */ static const Unk803FBD28 lbl_803FBD28[] = {
    {0x2CA8, {0x5282, 0x526A, 0x526B}, {0x2CCE, 0x5276, 0x5277}},
    {0x2CAA, {0x5284, 0x526E, 0x526F}, {0x2CD0, 0x527A, 0x527B}},
    {0x2CAC, {0x5286, 0x5272, 0x5273}, {0x2CD2, 0x527E, 0x527F}},
    {0x2CA9, {0x5283, 0x526C, 0x526D}, {0x2CCF, 0x5278, 0x5279}},
    {0x2CAB, {0x5285, 0x5270, 0x5271}, {0x2CD1, 0x527C, 0x527D}},
    {0x2CAD, {0x5287, 0x5274, 0x5275}, {0x2CD3, 0x5280, 0x5281}},
};
/* 0x803FBD7C */ static const u16 lbl_803FBD7C[] = {0, 1, 2, 8, 3, 6, 4, 5, 9, 7};
/* 0x803FBD90 */ static const u16 lbl_803FBD90[][2] = {
    {0x1643, 0x1293},
    {0x1644, 0x1294},
    {0x1645, 0x1295},
    {0x1646, 0x1296},
    {0x1647, 0x1297},
    {0x1648, 0x1298},
};

/* 0x803FBDA8 */ static const u16 lbl_803FBDA8[][2] = {
    {0, 1},
    {0, 2},
    {1, 3},
    {0, 1}
};

// The texts that the layouts show, from fn_802503D8.
/* 0x8047CB90 */ static u16 lbl_8047CB90[0x20];
/* 0x8047CBD0 */ static u16 lbl_8047CBD0[0x20];
/* 0x8047CC10 */ static u16 lbl_8047CC10[0x20];
/* 0x8047CC50 */ static u16 lbl_8047CC50[0x20];
/* 0x8047CC90 */ static u16 lbl_8047CC90[0x20];
/* 0x8047CCD0 */ static u16 lbl_8047CCD0[0x20];
/* 0x8047CD10 */ Unk8047CD10 lbl_8047CD10[132];
/* 0x8047CE18 */ Unk8047CE18 lbl_8047CE18[76];

/* 0x8063D518 */ static u8 lbl_8063D518[] = {1, 2, 3, 4, 5, 6};

/* 0x8063D51E */ static u16 lbl_8063D51E = 2;
/* 0x8063D520 */ static u16 lbl_8063D520 = 2;
/* 0x8063D522 */ static u16 lbl_8063D522 = 2;
/* 0x8063D524 */ static u8 lbl_8063D524 = 2;

/* 0x8063EECE */ static u16 lbl_8063EECE;
/* 0x8063EED0 */ static GStexture *lbl_8063EED0;
/* 0x8063EED4 */ static Unk800B9E40 *lbl_8063EED4;
/* 0x8063EED8 */ Unk800B9E10 *lbl_8063EED8;
/* 0x8063EEDC */ static u8 lbl_8063EEDC;
/* 0x8063EEDD */ static u8 lbl_8063EEDD;
/* 0x8063EEDE */ static u8 lbl_8063EEDE;
/* 0x8063EEDF */ static u8 lbl_8063EEDF; // place in lbl_803FBD7C of the chosen category, 10, or 0xFF when leaving
/* 0x8063EEE0 */ static u8 lbl_8063EEE0; // first element of lbl_8047CD10 that is shown, 0xFF when leaving
/* 0x8063EEE1 */ static u8 lbl_8063EEE1; // chosen element of lbl_8047CD10
/* 0x8063EEE2 */ static u8 lbl_8063EEE2; // number of elements of lbl_8047CD10
/* 0x8063EEE3 */ static s8 lbl_8063EEE3;
/* 0x8063EEE4 */ static s8 lbl_8063EEE4[2];

// TODO GSrenderTarget, GSmenuModule, GSrender and GSobject have no accessor for these members yet. Only helpers read
// them at their offset; they go away once the classes have the accessors.
template <typename T>
static inline T &engineMember(const void *object, u32 offset) {
    return *(T *)((u8 *)object + offset);
}

static inline GScamera *&getTargetCamera(GSrenderTarget *target) {
    return engineMember<GScamera *>(target, 0xC);
}

static inline GSscene *&getMenuScene(GSmenuModule *module) {
    return engineMember<GSscene *>(module, 0x118);
}

static inline u32 getProjection(const GScamera *camera) {
    return camera->_104 & CAMERA_PROJECTION_MASK;
}

static inline void setFovY(GScamera *camera, f32 fovY) {
    if (getProjection(camera) == GS_CAMERA_PERSPECTIVE) {
        camera->_168 = fovY;
        camera->_104 |= CAMERA_FLAG_PROJECTION_DIRTY;
    }
}

static inline f64 getVideoTime() {
    return engineMember<f64>(GSrender::sInstance, 0xA0) / GSrender::sInstance->getRefreshRate();
}

static inline GSanimationData *getAnimation(GSobject *object, u16 index) {
    GSobjectData *data = engineMember<GSobjectData *>(object, 0x4);
    if (!data) {
        return NULL;
    }
    if (index >= data->mAnimCount) {
        return NULL;
    }
    return &data->mAnimList[index];
}

Unk800B9E40::Unk800B9E40() {
    fn_800B9E40();
}

// TODO Empties the list.
void Unk800B9E40::fn_800B9E40() {
    _00 = NULL;
    memset(_04, 0, sizeof(_04));
    for (Unk800B9E40_04 *entry = _04; entry != _04 + 4; entry++) {
        entry->_8 = 0xFF;
    }
}

// TODO Makes arg0 the first number of the list. Returns the number that leaves the list for it, 0xFF for none.
u8 Unk800B9E40::fn_800B9EA0(u8 arg0) {
    if (!_00) {
        Unk800B9E40_04 *entry = &_04[0];
        _00 = entry;
        entry->_8 = arg0;
        _00->_4 = NULL;
        _00->_0 = NULL;
        return 0xFF;
    }
    for (Unk800B9E40_04 *entry = _00; entry; entry = entry->_4) {
        if (entry->_8 == arg0) {
            if (entry == _00) {
                return 0xFF;
            }
            Unk800B9E40_04 *previous = entry->_0;
            Unk800B9E40_04 *next = entry->_4;
            if (previous && previous->_4) {
                previous->_4 = next;
            }
            if (next && next->_0) {
                next->_0 = previous;
            }
            entry->_4 = _00;
            entry->_0 = NULL;
            _00->_0 = entry;
            _00 = entry;
            return 0xFF;
        }
    }
    for (Unk800B9E40_04 *entry = _04; entry != _04 + 4; entry++) {
        if (entry->_8 == 0xFF) {
            entry->_8 = arg0;
            entry->_4 = _00;
            entry->_0 = NULL;
            _00->_0 = entry;
            _00 = entry;
            return 0xFF;
        }
    }
    Unk800B9E40_04 *last = _00;
    while (last->_4) {
        last = last->_4;
    }
    u8 result = last->_8;
    last->_0->_4 = NULL;
    last->_8 = arg0;
    last->_4 = _00;
    last->_0 = NULL;
    _00->_0 = last;
    _00 = last;
    return result;
}

// TODO A camera of the object: 0 is the one of the scene.
GScamera *fn_800B9FF0(Unk800B9E10 *arg0, s32 index) {
    if (!lbl_8063EED8 || index > 2) {
        return NULL;
    }
    if (!arg0->_2b4[index]) {
        return NULL;
    }
    return arg0->_2b4[index];
}

inline Unk800B9E10::Unk800B9E10() {
    GSrenderTarget *target = GSrenderTarget::findTarget(4);
    memset(_014, -1, sizeof(_014));
    memset(&_010, 0, sizeof(_010));
    memset(_054, 0, sizeof(_054));
    memset(_11c, 0, sizeof(_11c));
    memset(_0d4, 0, sizeof(_0d4));
    _008 = 0;
    _00a = 0xFFFF;
    _00c = 0;
    _2b4[0] = new GScamera;
    _2b4[1] = getTargetCamera(target);
    _2bc = NULL;
    _350_31_24 = 0;
    _350_23_16 = 0;
    _350_15_12 = 0;
    _350_11_5 = 0;
    _350_4_1 = 0;
    _354_14_12 = 0;
    _350_0 = 0;
    _354_31_28 = 0;
    _354_27_20 = 0;
    _354_19_15 = 0;
    _354_11_6 = 0;
    _354_5_3 = 0;
    _354_2 = 0;
    _358_31_29 = 0;
    _35c = 0;
    _360_31_26 = 0;
    _360_25_20 = 0;
    _360_19_14 = 0;
    _360_13_8 = 0;
    _360_7_3 = 0;
    _360_2 = 0;
    _360_1_0 = 0;
    _364 = 0.f;
    _368 = true;
    if (_2b4[0]) {
        getTargetCamera(GSrenderTarget::findTarget(4)) = _2b4[0];
        GSvec at(11.49f, 8.79f, 7.62f);
        GSvec eye(9.48f, 8.04f, 75.85f);
        _2b4[0]->setLookAt(eye, GSmath::sYAxis, at);
        setFovY(_2b4[0], 25.f);
    }
}

// TODO Creates the object of the scene, unless it exists, and starts the first screen. Called by the scene 0x8FC.
void fn_800BA028() {
    if (lbl_8063EED8) {
        return;
    }
    lbl_8063EED8 = new Unk800B9E10;
    lbl_8063EED4 = new Unk800B9E40;
    fn_800598F8(0, 0);
    fn_800BAB90();
    fn_80253F54(NULL, fn_800C42C0);
    fn_800BA558(0);
    fn_800BA5B8(0);
    lbl_8063EED0 = fn_8023D974(304, 228, 0x90, 0, 0, 0);
    fn_800D149C(0);
}

// TODO Frees what fn_800BA028 and the screens created.
void fn_800BA2A8() {
    s32 index;
    if (!lbl_8063EED8) {
        return;
    }
    GSfsys::releaseAllCacheEntriesForFsys(0x1B5E);
    GSfsys::releaseAllCacheEntriesForFsys(0x1B60);
    GSfsys::releaseAllCacheEntriesForFsys(0x1B62);
    GSfsys::releaseAllCacheEntriesForFsys(0x1B64);
    GSfsys::releaseAllCacheEntriesForFsys(0x1B66);
    GSfsys::releaseAllCacheEntriesForFsys(0x1B68);
    GSfsys::releaseAllCacheEntriesForFsys(0x1B5F);
    GSfsys::releaseAllCacheEntriesForFsys(0x1B61);
    GSfsys::releaseAllCacheEntriesForFsys(0x1B63);
    GSfsys::releaseAllCacheEntriesForFsys(0x1B65);
    GSfsys::releaseAllCacheEntriesForFsys(0x1B67);
    GSfsys::releaseAllCacheEntriesForFsys(0x1B69);
    getMenuScene(GSmenuModule::getInstance()) = NULL;
    fn_800E46A0();
    for (s32 i = 0; i < 18; i++) {
        if (lbl_8063EED8->_0d4[i]) {
            fn_8003E238(fn_8003E15C(), lbl_8063EED8->_0d4[i]);
            lbl_8063EED8->_0d4[i] = NULL;
        }
    }
    if (lbl_8063EED8->_2b4[1]) {
        getTargetCamera(GSrenderTarget::findTarget(4)) = lbl_8063EED8->_2b4[1];
        lbl_8063EED8->_2b4[1] = NULL;
    }
    if (lbl_8063EED8->_2b4[0]) {
        delete lbl_8063EED8->_2b4[0];
        lbl_8063EED8->_2b4[0] = NULL;
    }
    fn_80057FB4(2);
    if (lbl_8063EED8->_2bc) {
        delete lbl_8063EED8->_2bc;
        lbl_8063EED8->_2bc = NULL;
    }
    fn_801E37F0((GSsceneData *)fn_800BA9CC(26));
    fn_80253F54(NULL, NULL);
    fn_800D149C(0);
    for (index = 0; index < 31; index++) {
        if (fn_800BA98C(index) != -1) {
            fn_80253CCC(fn_800BA98C(index));
            fn_800BA970(index, -1);
        }
    }
    for (index = 0; index < 32; index++) {
        if (fn_800BA9CC(index)) {
            fn_80055E30(fn_800BA9CC(index));
            fn_800BA9B0(index, NULL);
        }
    }
    fn_80059884(3);
    GSfsys::fn_80249890(0x3F4);
    GScache::freeFsysCacheEntries(0x3F4);
    lbl_8063EED0->fn_8023E2D0();
    for (u32 i = 0; i < 61; i++) {
        if (lbl_8063EED8->_11c[(u16)i]) {
            lbl_8063EED8->_11c[(u16)i]->fn_8023E2D0();
        }
        lbl_8063EED8->_11c[(u16)i] = NULL;
    }
    delete lbl_8063EED4;
    lbl_8063EED4 = NULL;
    if (lbl_8063EED8) {
        delete lbl_8063EED8;
    }
    lbl_8063EED8 = NULL;
}

Unk800B9E10 *fn_800BA550() {
    return lbl_8063EED8;
}

// TODO Sets the screen that fn_800C2074 runs.
void fn_800BA558(u16 screen) {
    if (!lbl_8063EED8) {
        return;
    }
    lbl_8063EED8->_00a = lbl_8063EED8->_008;
    lbl_8063EED8->_008 = screen;
}

u16 fn_800BA578() {
    if (lbl_8063EED8) {
        return lbl_8063EED8->_008;
    }
    return 0xFFFF;
}

u16 fn_800BA598() {
    if (lbl_8063EED8) {
        return lbl_8063EED8->_00a;
    }
    return 0xFFFF;
}

// TODO Sets the state of the screen, which its function reads with fn_800BA5CC.
void fn_800BA5B8(u16 state) {
    if (!lbl_8063EED8) {
        return;
    }
    lbl_8063EED8->_00c = state;
}

u16 fn_800BA5CC() {
    if (lbl_8063EED8) {
        return lbl_8063EED8->_00c;
    }
    return 0xFFFF;
}

// TODO Sets the bits of Unk800B9E10::_010. Every caller gives 0 as arg1, which is not used.
void fn_800BA5EC(u32 value, s32 arg1) {
    if (!lbl_8063EED8) {
        return;
    }
    lbl_8063EED8->_010 = value;
}

// TODO Every caller gives 0, which is not used.
u32 fn_800BA600(s32 arg0) {
    if (lbl_8063EED8) {
        return lbl_8063EED8->_010;
    }
    return -1;
}

// TODO Sets one of the numbers that the screens share. fn_800BA7EC reads it.
void fn_800BA61C(u32 id, u32 value) {
    switch (id) {
        case 0:  lbl_8063EED8->_350_15_12 = value; break;
        case 1:  lbl_8063EED8->_350_31_24 = value; break;
        case 3:  lbl_8063EED8->_350_11_5 = value; break;
        case 2:  lbl_8063EED8->_350_23_16 = value; break;
        case 4:  lbl_8063EED8->_350_4_1 = value; break;
        case 6:  lbl_8063EED8->_350_0 = value; break;
        case 7:  lbl_8063EED8->_354_31_28 = value; break;
        case 8:  lbl_8063EED8->_354_27_20 = value; break;
        case 9:  lbl_8063EED8->_354_19_15 = value; break;
        case 5:  lbl_8063EED8->_354_14_12 = value; break;
        case 11: lbl_8063EED8->_354_11_6 = value; break;
        case 12: lbl_8063EED8->_354_5_3 = value; break;
        case 10: lbl_8063EED8->_354_2 = value; break;
        case 13: lbl_8063EED8->_35c = value; break;
        case 14: lbl_8063EED8->_358_31_29 = value; break;
        case 15: lbl_8063EED8->_360_31_26 = value; break;
        case 16: lbl_8063EED8->_360_25_20 = value; break;
        case 18: lbl_8063EED8->_360_19_14 = value; break;
        case 19: lbl_8063EED8->_360_13_8 = value; break;
        case 20: lbl_8063EED8->_360_7_3 = value; break;
        case 17: lbl_8063EED8->_360_2 = value; break;
        case 21: lbl_8063EED8->_360_1_0 = value; break;
    }
}

// TODO Reads a number set by fn_800BA61C.
u32 fn_800BA7EC(u32 id) {
    switch (id) {
        case 0:  return lbl_8063EED8->_350_15_12;
        case 1:  return lbl_8063EED8->_350_31_24;
        case 2:  return lbl_8063EED8->_350_23_16;
        case 3:  return lbl_8063EED8->_350_11_5;
        case 4:  return lbl_8063EED8->_350_4_1;
        case 6:  return lbl_8063EED8->_350_0;
        case 7:  return lbl_8063EED8->_354_31_28;
        case 8:  return lbl_8063EED8->_354_27_20;
        case 9:  return lbl_8063EED8->_354_19_15;
        case 5:  return lbl_8063EED8->_354_14_12;
        case 11: return lbl_8063EED8->_354_11_6;
        case 12: return lbl_8063EED8->_354_5_3;
        case 10: return lbl_8063EED8->_354_2;
        case 13: return lbl_8063EED8->_35c;
        case 14: return lbl_8063EED8->_358_31_29;
        case 15: return lbl_8063EED8->_360_31_26;
        case 16: return lbl_8063EED8->_360_25_20;
        case 18: return lbl_8063EED8->_360_19_14;
        case 19: return lbl_8063EED8->_360_13_8;
        case 20: return lbl_8063EED8->_360_7_3;
        case 17: return lbl_8063EED8->_360_2;
        case 21: return lbl_8063EED8->_360_1_0;
    }
    return -1;
}

// TODO Sets the handle of a layout, -1 for none.
void fn_800BA970(u16 index, s16 handle) {
    if (!lbl_8063EED8) {
        return;
    }
    lbl_8063EED8->_014[index] = handle;
}

s16 fn_800BA98C(u16 index) {
    if (lbl_8063EED8) {
        return lbl_8063EED8->_014[index];
    }
    return -1;
}

void fn_800BA9B0(u16 index, void *file) {
    if (!lbl_8063EED8) {
        return;
    }
    lbl_8063EED8->_054[index] = file;
}

void *fn_800BA9CC(u16 index) {
    if (lbl_8063EED8) {
        return lbl_8063EED8->_054[index];
    }
    return NULL;
}

// TODO Sets a message that the layouts show, 0xFFFF for none.
void fn_800BA9F0(u16 index, u32 message) {
    if (!lbl_8063EED8) {
        return;
    }
    lbl_8063EED8->_28c[index] = message;
}

u32 fn_800BAA0C(u16 index) {
    if (lbl_8063EED8) {
        return lbl_8063EED8->_28c[index];
    }
    return -1;
}

// TODO Reads a texture created by fn_800BAAD8. The groups of 37, 6, 61, 25 and 30 numbers share the same places: only
// one group is in use at a time.
GStexture *fn_800BAA30(u32 index) {
    if (!lbl_8063EED8 || index > 159) {
        return NULL;
    }
    u16 first = 37 + 6 + 61 + 25;
    if (index >= first) {
        return lbl_8063EED8->_11c[index - first];
    }
    first -= 25;
    if (index >= first) {
        return lbl_8063EED8->_11c[index - first];
    }
    first -= 61;
    if (index >= first) {
        return lbl_8063EED8->_11c[index - first];
    }
    first -= 6;
    if (index >= first) {
        return lbl_8063EED8->_11c[index - first];
    }
    return lbl_8063EED8->_11c[(u16)index];
}

// TODO Creates the texture that fn_800BAA30 returns for index.
void fn_800BAAD8(u32 index, u32 width, u32 height) {
    if (!lbl_8063EED8 || index >= 159) {
        return;
    }
    u32 place = index;
    u16 first = 37 + 6 + 61 + 25;
    if (index >= first) {
        place = index - first;
    } else {
        first -= 25;
        if (index >= first) {
            place = index - first;
        } else {
            first -= 61;
            if (index >= first) {
                place = index - first;
            } else {
                first -= 6;
                if (index >= first) {
                    place = (u16)(index - first);
                }
            }
        }
    }
    lbl_8063EED8->_11c[(u16)place] = fn_8023D974(width, height, 0x90, 0, 0, 0);
}

// TODO Loads the files of the scene and creates its layouts.
void fn_800BAB90() {
    GSfsys::loadFsys(0x3EC);
    GSfsys::loadFsys(0x3F4);
    fn_8005983C(3);
    fn_800BA9B0(0, fn_80055D98(0xE, 0x044E1A00));
    fn_800BA9B0(1, fn_80055D98(0xE, 0x044F1A00));
    fn_800BA9B0(2, fn_80055D98(0xE, 0x04501A00));
    fn_800BA9B0(3, fn_80055D98(0x3EC, 0x04461A00));
    fn_800BA9B0(4, fn_80055D98(0x3EC, 0x04481A00));
    fn_800BA9B0(5, fn_80055D98(0x3EC, 0x04491A00));
    fn_800BA9B0(6, fn_80055D98(0x3EC, 0x0C051A00));
    fn_800BA9B0(7, fn_80055D98(0x3EC, 0x04451A00));
    fn_800BA9B0(8, fn_80055D98(0x3EC, 0x04471A00));
    fn_800BA9B0(9, fn_80055D98(0x3EC, 0x1BB41A00));
    fn_800BA9B0(10, fn_80055D98(0x3EC, 0x06061A00));
    fn_800BA9B0(12, fn_80055D98(0x3EC, 0x0BC11A00));
    fn_800BA9B0(13, fn_80055D98(0x3EC, 0x0BE31A00));
    fn_800BA9B0(14, fn_80055D98(0x3EC, 0x0BE11A00));
    fn_800BA9B0(15, fn_80055D98(0x3EC, 0x0BE11A00));
    fn_800BA9B0(16, fn_80055D98(0x3EC, 0x0BE11A00));
    fn_800BA9B0(17, fn_80055D98(0x3EC, 0x0BE11A00));
    fn_800BA9B0(18, fn_80055D98(0x3EC, 0x0BE11A00));
    fn_800BA9B0(19, fn_80055D98(0x3EC, 0x0BE11A00));
    fn_800BA9B0(20, fn_80055D98(0x3EC, 0x0BE11A00));
    fn_800BA9B0(21, fn_80055D98(0x3EC, 0x0BE11A00));
    fn_800BA9B0(22, fn_80055D98(0x3EC, 0x0BE21A00));
    fn_800BA9B0(26, fn_80055D98(0x3EC, 0x12290000));
    fn_800BA9B0(27, fn_80055D98(0x3EC, 0x27551A00));
    fn_800BA9B0(28, fn_80055D98(0x3EC, 0x11471A00));
    if (!fn_800E63E4(0)) {
        fn_800BA9B0(11, fn_80055D98(0x3EC, 0x0C061A00));
        fn_800BA9B0(23, fn_80055D98(0x3EC, 0x114E1A00));
        fn_800BA9B0(24, fn_80055D98(0x3EC, 0x116F1A00));
        fn_800BA9B0(25, fn_80055D98(0x3EC, 0x119A1A00));
        fn_800BA9B0(29, fn_80055D98(0x3EC, 0x1C221A00));
    }
    if (fn_800BA9CC(0)) {
        fn_800BA970(0, fn_80253C38(fn_800BA9CC(0), NULL, NULL, fn_800C2CE8, 0xFFFFFFFF, 0, TRUE, 0));
    }
    if (fn_800BA9CC(1)) {
        fn_800BA970(1, fn_80253C38(fn_800BA9CC(1), NULL, NULL, fn_800C3104, 0xFFFFFFFF, 0, TRUE, 0));
    }
    if (fn_800BA9CC(2)) {
        fn_800BA970(2, fn_80253C38(fn_800BA9CC(2), fn_800C21DC, fn_800C23B8, fn_800C322C, 0xFFFFFFFF, 0, TRUE, 0));
    }
    if (fn_800BA9CC(3)) {
        fn_800BA970(3, fn_80253C38(fn_800BA9CC(3), NULL, fn_800C2A18, fn_800C3948, 0xFFFFFFFF, 0, TRUE, 0));
    }
    if (fn_800BA9CC(4)) {
        fn_800BA970(4, fn_80253C38(fn_800BA9CC(4), NULL, fn_800C24FC, fn_800C2DC0, 0xFFFFFFFF, 0, TRUE, 0));
    }
    if (fn_800BA9CC(5)) {
        fn_800BA970(5, fn_80253C38(fn_800BA9CC(5), NULL, fn_800C28E4, fn_800C32F4, 0xFFFFFFFF, 0, TRUE, 0));
    }
    if (fn_800BA9CC(6)) {
        fn_800BA970(6, fn_80253C38(fn_800BA9CC(6), NULL, fn_800C2774, NULL, 0xFFFFFFFF, 0, TRUE, 0));
    }
    if (fn_800BA9CC(7)) {
        fn_800BA970(7, fn_80253C38(fn_800BA9CC(7), NULL, fn_800C2874, fn_800C35C8, 0xFFFFFFFF, 0, TRUE, 0));
    }
    if (fn_800BA9CC(8)) {
        fn_800BA970(8, fn_80253C38(fn_800BA9CC(8), NULL, fn_800C2258, fn_800C3B7C, 0xFFFFFFFF, 0, TRUE, 0));
    }
    if (fn_800BA9CC(9)) {
        fn_800BA970(9, fn_80253C38(fn_800BA9CC(9), fn_800D1BB4, NULL, fn_800D740C, 0xFFFFFFFF, 0, TRUE, 0));
    }
    if (fn_800BA9CC(10)) {
        fn_800BA970(10, fn_80253C38(fn_800BA9CC(10), NULL, NULL, fn_800E1598, 0xFFFFFFFF, 0, TRUE, 0));
    }
    if (fn_800BA9CC(11)) {
        fn_800BA970(11, fn_80253C38(fn_800BA9CC(11), NULL, fn_800E0C80, fn_800E1B1C, 0xFFFFFFFF, 0, TRUE, 0));
    }
    if (fn_800BA9CC(12)) {
        fn_800BA970(12, fn_80253C38(fn_800BA9CC(12), NULL, fn_800D1E50, fn_800D2BF4, 0xFFFFFFFF, 0, TRUE, 0));
    }
    if (fn_800BA9CC(13)) {
        fn_800BA970(14, fn_80253C38(fn_800BA9CC(13), NULL, NULL, fn_800D6550, 0xFFFFFFFF, 0, TRUE, 0));
    }
    if (fn_800BA9CC(14)) {
        fn_800BA970(15, fn_80253C38(fn_800BA9CC(14), fn_800D14A4, fn_800D2508, fn_800D4300, 0xFFFFFFFF, 0, TRUE, 0));
    }
    if (fn_800BA9CC(15)) {
        fn_800BA970(16, fn_80253C38(fn_800BA9CC(15), fn_800D14A4, fn_800D2508, fn_800D4300, 0xFFFFFFFF, 0, TRUE, 0));
    }
    if (fn_800BA9CC(16)) {
        fn_800BA970(17, fn_80253C38(fn_800BA9CC(16), fn_800D14A4, fn_800D2508, fn_800D4300, 0xFFFFFFFF, 0, TRUE, 0));
    }
    if (fn_800BA9CC(17)) {
        fn_800BA970(18, fn_80253C38(fn_800BA9CC(17), fn_800D14A4, fn_800D2508, fn_800D4300, 0xFFFFFFFF, 0, TRUE, 0));
    }
    if (fn_800BA9CC(18)) {
        fn_800BA970(19, fn_80253C38(fn_800BA9CC(18), fn_800D14A4, fn_800D2508, fn_800D4300, 0xFFFFFFFF, 0, TRUE, 0));
    }
    if (fn_800BA9CC(19)) {
        fn_800BA970(20, fn_80253C38(fn_800BA9CC(19), fn_800D14A4, fn_800D2508, fn_800D4300, 0xFFFFFFFF, 0, TRUE, 0));
    }
    if (fn_800BA9CC(20)) {
        fn_800BA970(21, fn_80253C38(fn_800BA9CC(20), fn_800D14A4, fn_800D2508, fn_800D4300, 0xFFFFFFFF, 0, TRUE, 0));
    }
    if (fn_800BA9CC(21)) {
        fn_800BA970(22, fn_80253C38(fn_800BA9CC(21), fn_800D14A4, fn_800D2508, fn_800D4300, 0xFFFFFFFF, 0, TRUE, 0));
    }
    if (fn_800BA9CC(22)) {
        fn_800BA970(13, fn_80253C38(fn_800BA9CC(22), NULL, NULL, fn_800D6DA8, 0xFFFFFFFF, 0, TRUE, 0));
    }
    if (fn_800BA9CC(23)) {
        fn_800BA970(23, fn_80253C38(fn_800BA9CC(23), NULL, fn_800E0D78, fn_800E1BBC, 0xFFFFFFFF, 0, TRUE, 0));
    }
    if (fn_800BA9CC(24)) {
        fn_800BA970(24, fn_80253C38(fn_800BA9CC(24), NULL, fn_800E0E84, fn_800E23B4, 0xFFFFFFFF, 0, TRUE, 0));
    }
    if (fn_800BA9CC(25)) {
        fn_800BA970(25, fn_80253C38(fn_800BA9CC(25), NULL, fn_800E1504, fn_800E28A4, 0xFFFFFFFF, 0, TRUE, 0));
    }
    if (fn_800BA9CC(27)) {
        fn_800BA970(26, fn_80253C38(fn_800BA9CC(27), NULL, fn_800D2A1C, fn_800D6F90, 0xFFFFFFFF, 0, TRUE, 0));
    }
    if (fn_800BA9CC(28)) {
        fn_800BA970(27, fn_80253C38(fn_800BA9CC(28), NULL, fn_800D2A20, fn_800D755C, 0xFFFFFFFF, 0, TRUE, 0));
    }
    if (fn_800BA9CC(29)) {
        fn_800BA970(28, fn_80253C38(fn_800BA9CC(29), NULL, fn_800E1020, fn_800E2594, 0xFFFFFFFF, 0, TRUE, 0));
    }
    if (!fn_800E63E4(0)) {
        fn_80253DF0(fn_800BA98C(28), 9, 2);
    }
    fn_80253DF0(fn_800BA98C(3), 10, 1);
    fn_80253DF0(fn_800BA98C(9), 9, 2);
    fn_80253DF0(fn_800BA98C(4), 10, 1);
    fn_80253DF0(fn_800BA98C(1), 9, 2);
    fn_800C4AD4(26);
    GSfsys::fn_80249890(0x3EC);
    GScache::freeFsysCacheEntries(0x3EC);
    if (fn_800E63E4(0)) {
        GSfsys::loadFsys(0x3FF);
        fn_800BA9B0(30, fn_80055D98(0x3FF, 0x273B1A00));
        fn_800BA9B0(31, fn_80055D98(0xE, 0x273C1A00));
        fn_800BA970(29, fn_80253C38(fn_800BA9CC(30), NULL, fn_800E12B4, fn_800E274C, 0xFFFFFFFF, 0, TRUE, 0));
        fn_800BA970(30, fn_80253C38(fn_800BA9CC(31), NULL, fn_800E1378, fn_800E2804, 0xFFFFFFFF, 0, TRUE, 0));
        GSfsys::fn_80249890(0x3FF);
        GScache::freeFsysCacheEntries(0x3FF);
    }
}

u8 fn_800BB9A0(s32 arg0) {
    return lbl_8063D518[arg0 % 6];
}

// TODO The number of a trainer model in Unk800B9E10::_0d4.
s32 fn_800BB9C8(s32 row, s32 color) {
    return row + color * 6;
}

u8 fn_800BB9D4(s32 arg0) {
    return arg0 / 6;
}

u8 fn_800BB9F0(s32 arg0) {
    return arg0 % 6;
}

// TODO The number shown for a trainer model, from 1: the colors of the first row, then those of the next one.
s32 fn_800BBA14(s32 arg0) {
    return fn_800BB9F0(arg0) * 3 + fn_800BB9D4(arg0) + 1;
}

// TODO The trainer model after arg0, in the order of fn_800BBA14.
u8 fn_800BBA60(s32 arg0) {
    u8 color = fn_800BB9D4(arg0);
    u8 row = fn_800BB9F0(arg0);
    if (color < 2) {
        color++;
    } else {
        color = 0;
        if (row < 5) {
            row++;
        } else {
            row = 0;
        }
    }
    return row + color * 6;
}

// TODO The trainer model before arg0, in the order of fn_800BBA14.
u8 fn_800BBAE0(s32 arg0) {
    u8 color = fn_800BB9D4(arg0);
    u8 row = fn_800BB9F0(arg0);
    if (color) {
        color--;
    } else {
        color = 2;
        if (row) {
            row--;
        } else {
            row = 5;
        }
    }
    return row + color * 6;
}

// TODO Screen 7 of fn_800C2074: the choice of the trainer model. Returns the button read last, which fn_800C4460 takes.
s32 fn_800BBB54() {
    u32 button;
    u8 color;
    u8 trainer = fn_800E55D4();
    u8 unlocked = fn_80162A90(0x51) ? FALSE : TRUE;
    switch (fn_800BA5CC()) {
        case 0:
            fn_800598F8(0, 0);
            fn_80253DF0(fn_800BA98C(1), 8, 1);
            fn_80253DF0(fn_800BA98C(5), 8, 1);
            fn_80253DB0(fn_800BA98C(0), 4, 0);
            fn_80253DB0(fn_800BA98C(1), 6, 0);
            lbl_8063EEDC = trainer;
            lbl_8063EED4->fn_800B9E40();
            lbl_8063EEDD = fn_800E55D4();
            fn_80253DB0(fn_800BA98C(5), 4, 0);
            if (fn_800BA7EC(0x11)) {
                fn_800BA5EC(10, 0);
            } else {
                fn_800BA5EC(9, 0);
            }
            fn_800BA9F0(0, 0x2C9A);
            const Unk803FBD28 *names = &lbl_803FBD28[fn_800BB9F0(lbl_8063EEDD)];
            color = fn_800BB9D4(lbl_8063EEDD);
            fn_800BA9F0(2, names->_8[color]);
            fn_800BA9F0(3, names->_2[color]);
            if (unlocked) {
                fn_800BA5B8(1);
                fn_800BA9F0(1, 0xFFFF);
            } else {
                fn_800BA5B8(2);
                fn_800BA9F0(1, 0x2CA4);
            }
            fn_8015C308(0x17, reinterpret_cast<const void *>(fn_800BBA14(lbl_8063EEDC)));
            fn_8015C308(0x18, reinterpret_cast<const void *>(18));
            lbl_8063D51E = 2;
            break;
        case 1:
            if (fn_80253DD0(fn_800BA98C(1)) == 3) {
                fn_800D149C(5);
                fn_800BA5B8(2);
            }
            break;
        case 2:
            if ((!unlocked && fn_80253DD0(fn_800BA98C(1)) == 3) || (unlocked && fn_80059A6C(0x90, 0, 0, 1))) {
                fn_800D149C(0);
                fn_80253DF0(fn_800BA98C(2), 8, 0);
                fn_80253DF0(fn_800BA98C(6), 8, 0);
                fn_800598F8(0, 0);
                if (lbl_8063EEDC != lbl_8063EEDD || fn_800BA7EC(0x11)) {
                    fn_800599C8(2, 0, 4, 0, 3, 0);
                    fn_800599C8(3, 2, 4, 0, static_cast<u16>(unlocked ? 0 : 1), 0);
                    fn_800599C8(4, 0, 13, 3, 0, 0);
                    fn_800599C8(1, 3, 4, 0, 0, 0);
                    fn_800BA5EC(2, 0);
                } else {
                    fn_800599C8(2, 0, 13, 0, 3, 0);
                    fn_800599C8(3, 2, 13, 0, 1, 0);
                    fn_800599C8(1, 3, 13, 0, 0, 0);
                    Unk80058FD4 quad = {0};
                    fn_80059A3C(4, &quad);
                    fn_800BA5EC(1, 0);
                }
                fn_800599C8(13, 0, 0, lbl_8063D51E, 0, 0);
                fn_800BA5B8(3);
                fn_80253DB0(fn_800BA98C(0), 0, 0);
                {
                    GSvec origin(0.f, 0.f, 0.f);
                    fn_8003881C(fn_800C4CF8(-1), &origin);
                }
            }
            break;
        case 3: {
            u32 input;
            if (unlocked) {
                input = fn_80059A6C(0x2C, 2, 0, 1);
            } else {
                input = fn_80059A6C(0x2D, 1, 0, 1);
            }
            button = input & 0xFFFF;
            if (input & 0x80000000) {
                if (button == 1 || button == 0xFFFF) {
                    fn_80253DB0(fn_800BA98C(0), 1, 0);
                    fn_80253DB0(fn_800BA98C(1), 4, 0);
                    fn_80253DB0(fn_800BA98C(5), 2, 0);
                    fn_80253DB0(fn_800BA98C(4), 0, 0);
                    fn_800BA5B8(12);
                    fn_8005A4CC(2);
                } else if (button == 2 || button == 3) {
                    fn_80253DB0(fn_800BA98C(0), 2, 0);
                    fn_80253DB0(fn_800BA98C(5), 2, 0);
                    fn_80253DB0(fn_800BA98C(1), lbl_803FBDA8[button - 1][1], 0);
                    fn_80253DB0(fn_800BA98C(4), 0, 0);
                    if (button == 2) {
                        lbl_8063EEDC = fn_800BBAE0(lbl_8063EEDC);
                    } else if (button == 3) {
                        lbl_8063EEDC = fn_800BBA60(lbl_8063EEDC);
                    }
                    fn_8000B170(0x223, 0, 1.f);
                    fn_8015C308(0x17, reinterpret_cast<const void *>(fn_800BBA14(lbl_8063EEDC)));
                    const Unk803FBD28 *names = &lbl_803FBD28[fn_800BB9F0(lbl_8063EEDC)];
                    color = fn_800BB9D4(lbl_8063EEDC);
                    fn_800BA9F0(2, names->_8[color]);
                    fn_800BA9F0(3, names->_2[color]);
                    if (lbl_8063EEDC != lbl_8063EEDD || fn_800BA7EC(0x11)) {
                        fn_800599C8(2, 0, 4, 0, 3, 0);
                        fn_800599C8(3, 2, 4, 0, static_cast<u16>(unlocked ? 0 : 1), 0);
                        fn_800599C8(4, 0, 13, 3, 0, 0);
                        fn_800599C8(1, 3, 4, 0, 0, 0);
                        fn_800BA5EC(2, 0);
                        fn_800C4D54(fn_800BB9A0(lbl_8063EEDC), 1, fn_800BB9D4(lbl_8063EEDC), NULL);
                        u8 unused = lbl_8063EED4->fn_800B9EA0(lbl_8063EEDC);
                        if (unused && fn_800C4CF8(unused)) {
                            fn_800C516C(fn_800C4CF8(unused));
                        }
                    } else {
                        fn_800599C8(2, 0, 13, 0, 3, 0);
                        fn_800599C8(3, 2, 13, 0, 1, 0);
                        fn_800599C8(1, 3, 13, 0, 0, 0);
                        Unk80058FD4 quad = {0};
                        fn_80059A3C(4, &quad);
                        fn_800BA5EC(1, 0);
                    }
                    fn_800599C8(13, 0, 0, lbl_8063D51E, 0, 0);
                    for (s32 i = 0; i < 18; i++) {
                        GSvec position(1000.f, 0.f, 0.f);
                        if (fn_800C4CF8(i)) {
                            fn_8003881C(fn_800C4CF8(i), &position);
                            fn_8003B8D4(fn_800C4CF8(i), fn_8000739C());
                        }
                    }
                    fn_800E59D4(fn_800BB9A0(lbl_8063EEDC), fn_800BB9D4(lbl_8063EEDC));
                    {
                        GSvec origin(0.f, 0.f, 0.f);
                        fn_8003881C(fn_800C4CF8(-1), &origin);
                    }
                    switch (fn_800E5A80(-1)) {
                        case 1: fn_80039090(fn_800C4CF8(-1), 2, 0.f); break;
                        case 2: fn_80039090(fn_800C4CF8(-1), 2, 0.f); break;
                        case 3: fn_80039090(fn_800C4CF8(-1), 2, 0.f); break;
                        case 4: fn_80039090(fn_800C4CF8(-1), 2, 0.f); break;
                        case 5: fn_80039090(fn_800C4CF8(-1), 2, 0.f); break;
                        case 6: fn_80039090(fn_800C4CF8(-1), 2, 0.f); break;
                    }
                } else if (button == 4) {
                    fn_80253DB0(fn_800BA98C(0), 2, 0);
                    fn_80253DB0(fn_800BA98C(1), 4, 0);
                    fn_80253DB0(fn_800BA98C(5), 1, 0);
                    fn_800BA5B8(4);
                    fn_8005A4CC(1);
                }
            } else {
                switch (button) {
                    case 1:
                        fn_80253DB0(fn_800BA98C(0), 0, 0);
                        fn_80253DB0(fn_800BA98C(1), 4, 0);
                        fn_80253DB0(fn_800BA98C(5), 2, 0);
                        fn_80253DB0(fn_800BA98C(4), 0, 0);
                        if (fn_800BA7EC(0x11)) {
                            fn_800BA9F0(1, 0x30B5);
                        } else {
                            fn_800BA9F0(1, 0x2CA6);
                        }
                        lbl_8063D51E = button;
                        break;
                    case 2:
                        fn_80253DB0(fn_800BA98C(1), lbl_803FBDA8[button - 1][0], 0);
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(5), 2, 0);
                        fn_80253DB0(fn_800BA98C(4), 0, 0);
                        fn_800BA9F0(1, 0x2CA4);
                        lbl_8063D51E = button;
                        break;
                    case 3:
                        fn_80253DB0(fn_800BA98C(1), lbl_803FBDA8[button - 1][0], 0);
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(5), 2, 0);
                        fn_800BA9F0(1, 0x2CA5);
                        fn_80253DB0(fn_800BA98C(4), 0, 0);
                        lbl_8063D51E = button;
                        break;
                    case 4: {
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(1), 4, 0);
                        fn_80253DB0(fn_800BA98C(5), lbl_803FBDA8[button - 1][0], 0);
                        u8 row = fn_800BB9F0(lbl_8063EEDD);
                        u8 column = fn_800BB9D4(lbl_8063EEDD);
                        fn_8015C308(0xF, fn_802502F4(lbl_803FBD28[row]._2[column]));
                        fn_80253DB0(fn_800BA98C(4), 0, 0);
                        if (fn_800BA7EC(0x11)) {
                            fn_800BA9F0(1, 0x30B6);
                        } else {
                            fn_800BA9F0(1, 0x2CA7);
                        }
                        lbl_8063D51E = button;
                        break;
                    }
                    case 13:
                        fn_800599C8(13, 0, 0, lbl_8063D51E, 0, 0);
                        fn_80253DB0(fn_800BA98C(4), 3, 0);
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(1), 4, 0);
                        fn_80253DB0(fn_800BA98C(5), 2, 0);
                        break;
                }
            }
            break;
        }
        case 12:
            if (fn_80253DD0(fn_800BA98C(0)) == 3) {
                fn_80253DB0(fn_800BA98C(0), 3, 0);
                fn_80253DB0(fn_800BA98C(1), 5, 0);
                fn_80253DB0(fn_800BA98C(5), 3, 0);
                fn_800BA5B8(13);
                fn_800BA5EC(fn_800BA600(0) | 8, 0);
                fn_800E59D4(fn_800BB9A0(lbl_8063EEDD), fn_800BB9D4(lbl_8063EEDD));
                for (s32 i = 0; i < 18; i++) {
                    GSvec position(1000.f, 0.f, 0.f);
                    if (fn_800C4CF8(i)) {
                        fn_8003881C(fn_800C4CF8(i), &position);
                    }
                }
                fn_800E59D4(fn_800BB9A0(lbl_8063EEDD), fn_800BB9D4(lbl_8063EEDD));
                {
                    GSvec origin(0.f, 0.f, 0.f);
                    fn_8003881C(fn_800C4CF8(-1), &origin);
                }
            }
            break;
        case 13:
            if (fn_80253DD0(fn_800BA98C(0)) == 3) {
                fn_80253DF0(fn_800BA98C(1), 8, 0);
                fn_80253DF0(fn_800BA98C(5), 8, 0);
                if (fn_800BA7EC(0x11) == 1) {
                    for (s32 i = 0; i < 18; i++) {
                        if (fn_800C4CF8(i)) {
                            fn_800C516C(fn_800C4CF8(i));
                        }
                    }
                    fn_800BA558(13);
                    fn_800BA5B8(11);
                    fn_80253DB0(fn_800BA98C(15), 9, 0);
                    fn_80253DB0(fn_800BA98C(12), 24, 0);
                    fn_80253DB0(fn_800BA98C(0), 4, 0);
                    fn_80253DF0(fn_800BA98C(15), 8, 1);
                    fn_80253DF0(fn_800BA98C(12), 8, 1);
                    fn_800BA9F0(0, 0x2CFE);
                } else {
                    for (s32 i = 0; i < 18; i++) {
                        if (fn_800C4CF8(i) != fn_800C4CF8(-1)) {
                            fn_800C516C(fn_800C4CF8(i));
                        }
                    }
                    fn_800BA558(6);
                    fn_800BA5B8(0);
                }
                lbl_8063EED4->fn_800B9E40();
            }
            break;
        case 4:
            if (fn_80253DD0(fn_800BA98C(5)) == 3) {
                fn_80253DB0(fn_800BA98C(0), 3, 0);
                fn_80253DB0(fn_800BA98C(1), 5, 0);
                fn_80253DB0(fn_800BA98C(4), 1, 0);
                fn_80253DB0(fn_800BA98C(5), 3, 0);
                fn_800BA5B8(5);
                fn_800BA5EC(fn_800BA600(0) | 8, 0);
                if (!fn_800BA7EC(0x11)) {
                    fn_80253DF0(fn_800BA98C(2), 8, 1);
                    fn_80253DF0(fn_800BA98C(6), 8, 1);
                    fn_80253DB0(fn_800BA98C(2), 6, 0);
                    fn_80253DB0(fn_800BA98C(6), 2, 0);
                }
                for (s32 i = 0; i < 18; i++) {
                    GSvec position(500.f, 0.f, 0.f);
                    if (fn_800C4CF8(i)) {
                        fn_8003881C(fn_800C4CF8(i), &position);
                    }
                }
            }
            break;
        case 5:
            if (fn_80253DD0(fn_800BA98C(1)) == 3) {
                if (fn_800BA7EC(0x11)) {
                    fn_800BA558(9);
                    fn_800BA5B8(0);
                    fn_800E59D4(fn_800BB9A0(lbl_8063EEDC), fn_800BB9D4(lbl_8063EEDC));
                    fn_800E47C0(fn_800BB9A0(lbl_8063EEDC));
                    fn_800E59FC(fn_800BB9D4(lbl_8063EEDC));
                    if (unlocked) {
                        fn_800D149C(6);
                    }
                    for (s32 i = 0; i < 18; i++) {
                        if (fn_800C4CF8(i) != fn_800C4CF8(-1)) {
                            fn_800C516C(fn_800C4CF8(i));
                        }
                    }
                    lbl_8063EED4->fn_800B9E40();
                } else {
                    fn_80253DB0(fn_800BA98C(2), 1, 0);
                    fn_8000B170(0x25F, 0, 1.f);
                    fn_800BA5B8(6);
                    fn_800598F8(0, 0);
                    fn_800599C8(1, 0, 0, 2, 0, 0);
                    fn_800599C8(2, 0, 1, 0, 0, 0);
                }
                fn_80253DF0(fn_800BA98C(1), 8, 0);
                fn_80253DF0(fn_800BA98C(5), 8, 0);
                fn_80253DF0(fn_800BA98C(0), 8, 0);
                fn_80253DF0(fn_800BA98C(4), 8, 0);
            }
            break;
        case 6: {
            u32 input;
            if (unlocked) {
                input = fn_80059A6C(0x2C, 2, 0, 1);
            } else {
                input = fn_80059A6C(0x2D, 2, 0, 1);
            }
            button = input & 0xFFFF;
            if ((input & 0x80000000) && button != 0xFFFF) {
                if (button == 1) {
                    fn_80253DB0(fn_800BA98C(2), 2, 0);
                    fn_800BA5B8(9);
                    fn_8005A4CC(1);
                } else if (button == 2) {
                    fn_80253DF0(fn_800BA98C(1), 8, 1);
                    fn_80253DF0(fn_800BA98C(5), 8, 1);
                    fn_80253DF0(fn_800BA98C(0), 8, 1);
                    fn_80253DB0(fn_800BA98C(2), 3, 0);
                    fn_80253DB0(fn_800BA98C(5), 4, 0);
                    fn_800BA5B8(2);
                    fn_80253DB0(fn_800BA98C(0), 4, 0);
                    fn_80253DB0(fn_800BA98C(1), 6, 0);
                    fn_8005A4CC(1);
                }
                fn_80253DB0(fn_800BA98C(2), 5, 0);
                fn_80253DB0(fn_800BA98C(6), 1, 0);
                fn_80253DB0(fn_800BA98C(4), 2, 0);
                fn_80253DF0(fn_800BA98C(4), 8, 1);
            } else if (button == 1) {
                fn_80253DB0(fn_800BA98C(2), 0, 0);
            } else if (button == 2) {
                fn_80253DB0(fn_800BA98C(2), 1, 0);
            }
            break;
        }
        case 9:
            if (fn_80253DD0(fn_800BA98C(0)) == 3) {
                fn_80253DF0(fn_800BA98C(2), 8, 0);
                fn_80253DF0(fn_800BA98C(6), 8, 0);
                fn_800BA5B8(10);
                fn_800598F8(0, 0);
                fn_800E59D4(fn_800BB9A0(lbl_8063EEDC), fn_800BB9D4(lbl_8063EEDC));
                fn_800BA9F0(1, 0xFFFF);
                Unk80058EA0_020 parts;
                fn_800E5E48(fn_800BB9A0(lbl_8063EEDC), &parts);
                for (s32 i = 0; i < 10; i++) {
                    fn_800E5A48(i, parts._2[i]);
                }
                for (s32 i = 0; i < 18; i++) {
                    if (i != lbl_8063EEDC) {
                        fn_800C516C(fn_800C4CF8(i));
                    }
                }
                lbl_8063EED4->fn_800B9E40();
                {
                    GSvec origin(0.f, 0.f, 0.f);
                    fn_8003881C(fn_800C4CF8(-1), &origin);
                }
                Unk80036F88 *object = fn_800C4CF8(-1);
                object->_D80 = 0.f;
                switch (fn_800E5A80(-1)) {
                    case 1: fn_80039090(fn_800C4CF8(-1), 5, 0.f); break;
                    case 2: fn_80039090(fn_800C4CF8(-1), 5, 0.f); break;
                    case 3: fn_80039090(fn_800C4CF8(-1), 5, 0.f); break;
                    case 4: fn_80039090(fn_800C4CF8(-1), 5, 0.f); break;
                    case 5: fn_80039090(fn_800C4CF8(-1), 5, 0.f); break;
                    case 6: fn_80039090(fn_800C4CF8(-1), 5, 0.f); break;
                }
                fn_8000B170(0x260, 0, 1.f);
            }
            break;
        case 10:
            if (fn_80253DD0(fn_800BA98C(5)) == 3 && fn_8003B54C(fn_800C4CF8(-1))) {
                switch (fn_800E5A80(-1)) {
                    case 1: {
                        GSanimationData *animation = getAnimation(fn_800C4CF8(-1)->_C04, 2);
                        fn_800C4CF8(-1)->_C04->fn_801F5364(2,
                                                           animation->_28,
                                                           0.f,
                                                           1.f,
                                                           true,
                                                           true,
                                                           false,
                                                           0.3f,
                                                           false,
                                                           false);
                        break;
                    }
                    case 2: {
                        GSanimationData *animation = getAnimation(fn_800C4CF8(-1)->_C04, 2);
                        fn_800C4CF8(-1)->_C04->fn_801F5364(2,
                                                           animation->_28,
                                                           0.f,
                                                           1.f,
                                                           true,
                                                           true,
                                                           false,
                                                           0.3f,
                                                           false,
                                                           false);
                        break;
                    }
                    case 3: {
                        GSanimationData *animation = getAnimation(fn_800C4CF8(-1)->_C04, 2);
                        fn_800C4CF8(-1)->_C04->fn_801F5364(2,
                                                           animation->_28,
                                                           0.f,
                                                           1.f,
                                                           true,
                                                           true,
                                                           false,
                                                           0.3f,
                                                           false,
                                                           false);
                        break;
                    }
                    case 4: {
                        GSanimationData *animation = getAnimation(fn_800C4CF8(-1)->_C04, 2);
                        fn_800C4CF8(-1)->_C04->fn_801F5364(2,
                                                           animation->_28,
                                                           0.f,
                                                           1.f,
                                                           true,
                                                           true,
                                                           false,
                                                           0.3f,
                                                           false,
                                                           false);
                        break;
                    }
                    case 5: {
                        GSanimationData *animation = getAnimation(fn_800C4CF8(-1)->_C04, 2);
                        fn_800C4CF8(-1)->_C04->fn_801F5364(2,
                                                           animation->_28,
                                                           0.f,
                                                           1.f,
                                                           true,
                                                           true,
                                                           false,
                                                           0.3f,
                                                           false,
                                                           false);
                        break;
                    }
                    case 6: {
                        GSanimationData *animation = getAnimation(fn_800C4CF8(-1)->_C04, 2);
                        fn_800C4CF8(-1)->_C04->fn_801F5364(2,
                                                           animation->_28,
                                                           0.f,
                                                           1.f,
                                                           true,
                                                           true,
                                                           false,
                                                           0.3f,
                                                           false,
                                                           false);
                        break;
                    }
                }
                fn_800BA5B8(11);
                lbl_8063EED8->_000 = getVideoTime();
            }
            break;
        case 11:
            if (getVideoTime() - lbl_8063EED8->_000 >= 0.3) {
                fn_80253DF0(fn_800BA98C(1), 8, 0);
                fn_80253DF0(fn_800BA98C(5), 8, 0);
                fn_80253DF0(fn_800BA98C(0), 8, 1);
                if (fn_800BA7EC(0x11) == 1) {
                    for (s32 i = 0; i < 18; i++) {
                        if (fn_800C4CF8(i)) {
                            fn_800C516C(fn_800C4CF8(i));
                        }
                    }
                    fn_800BA558(13);
                    fn_800BA5B8(11);
                    fn_80253DB0(fn_800BA98C(15), 9, 0);
                    fn_80253DB0(fn_800BA98C(12), 24, 0);
                    fn_80253DB0(fn_800BA98C(0), 4, 0);
                    fn_80253DF0(fn_800BA98C(15), 8, 1);
                    fn_80253DF0(fn_800BA98C(12), 8, 1);
                } else {
                    for (s32 i = 0; i < 18; i++) {
                        if (fn_800C4CF8(i) != fn_800C4CF8(-1)) {
                            fn_800C516C(fn_800C4CF8(i));
                        }
                    }
                    fn_800BA558(6);
                    fn_800BA5B8(0);
                }
                lbl_8063EED4->fn_800B9E40();
                fn_800E2950(-1);
            }
            break;
    }
    return button;
}

// TODO Screen 6 of fn_800C2074, which leads to the screens 4, 7, 8 and 9. Returns the button read last, which
// fn_800C4460 takes.
s32 fn_800BD708() {
    u32 button;
    u16 animations[][2] = {
        {0, 1},
        {0, 3},
        {1, 4},
        {2, 5}
    };
    switch (fn_800BA5CC()) {
        case 0: {
            fn_800BA5B8(1);
            s32 current;
            fn_80253E4C(fn_800BA98C(4), 8, &current);
            fn_80253DF0(fn_800BA98C(8), 8, 1);
            fn_80253DB0(fn_800BA98C(0), 4, 0);
            fn_80253DB0(fn_800BA98C(8), 8, 0);
            if (current == 0) {
                fn_80253DB0(fn_800BA98C(4), 2, 0);
            }
            fn_800BA9F0(0, 0x2C99);
            fn_800BA9F0(1, 0x2CA0);
            lbl_8063EEDE = 0;
            s32 page = fn_800E55A8();
            fn_800BA5EC(fn_800BA600(0) | 0x80000000, 0);
            for (s32 i = 0; i < 10; i++) {
                s32 row = lbl_8063CE34._30.fn_80395AA4(page * 10 + lbl_803FBD7C[i]) + fn_800E5A80(lbl_803FBD7C[i]);
                switch (lbl_8063CE34._2c.fn_80395230(row)) {
                    case 3:
                    case 6: break;
                    case 5:
                        if (i == 3 && page != 4) {
                            break;
                        }
                        if (i == 9 && page == 4) {
                            break;
                        }
                        if (i == 6 && page == 5) {
                            break;
                        }
                        if (i == 8) {
                            break;
                        }
                    default: fn_800BA5EC(fn_800BA600(0) & 0x7FFFFFFF, 0); break;
                }
            }
            fn_800C54AC(FALSE, 0.f);
            break;
        }
        case 1:
            if (fn_80253DD0(fn_800BA98C(0)) == 3) {
                fn_800598F8(0, 0);
                fn_800599C8(1, 4, 13, 0, 0, 0);
                fn_800599C8(2, 0, 13, 0, 3, 0);
                fn_800599C8(3, 2, 13, 0, 4, 0);
                fn_800599C8(4, 3, 13, 0, 1, 0);
                fn_800599C8(13, 0, 0, lbl_8063D520, 0, 0);
                fn_800BA5B8(2);
                fn_80253DB0(fn_800BA98C(8), animations[1][0], 0);
                GSvec origin(0.f, 0.f, 0.f);
                if (fn_800C4CF8(-1) && fn_800BA598() != 7) {
                    fn_8003881C(fn_800C4CF8(-1), &origin);
                }
                GScamera *camera = fn_800B9FF0(fn_800BA550(), 0);
                fn_80038B8C(fn_800C4CF8(-1), &camera->_1ac);
            }
            break;
        case 2: {
            u32 input = fn_80059A6C(0x2D, 2, 0, 1);
            button = input & 0xFFFF;
            if (input & 0x80000000) {
                if (button >= 2 && button <= 4) {
                    fn_80253DB0(fn_800BA98C(0), 2, 0);
                    switch (fn_800E5224(2, -1)) {
                        case 1:
                            if (button != 3) {
                                fn_80253DB0(fn_800BA98C(8), animations[button - 1][1], 0);
                                fn_800BA5B8(5);
                                lbl_8063EEDE = button;
                                fn_8005A4CC(1);
                            } else {
                                fn_8000B170(0x222, 0, 1.f);
                            }
                            break;
                        case 0:
                            fn_80253DB0(fn_800BA98C(8), animations[button - 1][1], 0);
                            fn_800BA5B8(5);
                            lbl_8063EEDE = button;
                            fn_8005A4CC(1);
                            break;
                    }
                } else if (button == 1 || button == 0xFFFF) {
                    fn_80253DB0(fn_800BA98C(0), animations[0][1], 0);
                    fn_80253DB0(fn_800BA98C(8), 6, 0);
                    fn_80253DB0(fn_800BA98C(4), 0, 0);
                    fn_800BA5B8(3);
                    fn_8005A4CC(2);
                }
            } else if (button == 1) {
                fn_80253DB0(fn_800BA98C(0), animations[0][0], 0);
                fn_80253DB0(fn_800BA98C(4), 0, 0);
                fn_80253DB0(fn_800BA98C(8), 6, 0);
                lbl_8063D520 = button;
                fn_800BA9F0(1, 0x51A6);
            } else if (button >= 2 && button <= 4) {
                fn_80253DB0(fn_800BA98C(0), 2, 0);
                fn_80253DB0(fn_800BA98C(4), 0, 0);
                fn_80253DB0(fn_800BA98C(8), animations[button - 1][0], 0);
                switch (button) {
                    case 2: fn_800BA9F0(1, 0x2CA0); break;
                    case 3:
                        if (fn_800E5224(2, -1) == 1) {
                            fn_800BA9F0(1, 0x2CA2);
                        } else {
                            fn_800BA9F0(1, 0x2CA1);
                        }
                        break;
                    case 4: fn_800BA9F0(1, 0x2CA3); break;
                }
                lbl_8063D520 = button;
            } else if (button == 13) {
                fn_800599C8(13, 0, 0, lbl_8063D520, 0, 0);
                fn_80253DB0(fn_800BA98C(0), 2, 0);
                fn_80253DB0(fn_800BA98C(4), 3, 0);
                fn_80253DB0(fn_800BA98C(8), 6, 0);
            }
            break;
        }
        case 3:
            if (fn_80253DD0(fn_800BA98C(0)) == 3) {
                fn_80253DB0(fn_800BA98C(0), 3, 0);
                fn_80253DB0(fn_800BA98C(8), 7, 0);
                fn_800BA5B8(4);
            }
            break;
        case 4:
            if (fn_80253DD0(fn_800BA98C(0)) == 3) {
                for (s32 i = 0; i < 18; i++) {
                    fn_800C516C(fn_800C4CF8(i));
                }
                lbl_8063EED4->fn_800B9E40();
                fn_80253DF0(fn_800BA98C(8), 8, 0);
                fn_800C4E14(fn_800E5224(11, -1), fn_800BAA30(fn_800E5224(11, -1)));
                fn_800BA558(4);
                fn_800BA5B8(0);
            }
            break;
        case 5:
            if (fn_80253DD0(fn_800BA98C(8)) == 3) {
                fn_80253DB0(fn_800BA98C(0), 3, 0);
                fn_80253DB0(fn_800BA98C(8), 7, 0);
                fn_800BA5B8(6);
                if (lbl_8063EEDE == 2) {
                    fn_80253DB0(fn_800BA98C(4), 1, 0);
                    for (s32 i = 0; i < 18; i++) {
                        GSvec position(500.f, 0.f, 0.f);
                        if (fn_800C4CF8(i)) {
                            fn_8003881C(fn_800C4CF8(i), &position);
                        }
                    }
                }
            }
            break;
        case 6:
            if (fn_80253DD0(fn_800BA98C(0)) == 3) {
                fn_80253DF0(fn_800BA98C(8), 8, 0);
                switch (lbl_8063EEDE) {
                    case 2:
                        fn_800BA558(9);
                        fn_800BA5B8(0);
                        break;
                    case 3:
                        fn_800BA558(7);
                        fn_800BA5B8(0);
                        break;
                    case 4:
                        fn_800BA558(8);
                        fn_800BA5B8(0);
                        break;
                }
            }
            break;
    }
    return button;
}

// TODO Name: screen of the 11 categories of parts that fn_800C2074 runs. Returns the button, for fn_800C4460.
s32 fn_800BE000() {
    static const u16 lbl_803FBDC8[][2] = {
        {0, 1},
        {0, 2},
        {1, 3},
        {0, 1}
    };
    static const u16 lbl_803FBDD8[][2] = {
        { 0, 11},
        { 1, 12},
        { 2, 13},
        { 3, 14},
        { 4, 15},
        { 5, 16},
        { 6, 17},
        { 7, 18},
        { 8, 19},
        { 9, 20},
        {10, 21},
    };
    static const u16 lbl_803FBE04[][2] = {
        {2,  7},
        {3,  8},
        {4,  9},
        {5, 10},
        {6, 11}
    };
    static const u16 lbl_803FBE18[] = {
        0x2CB9,
        0x2CBA,
        0x2CBB,
        0x2CBC,
        0x2CBD,
        0x2CBE,
        0x2CBF,
        0x2CC0,
        0x2CC1,
        0x2CC2,
        0x2CC3,
    };
    static const u16 lbl_803FBE30[] = {
        0x2CAE,
        0x2CAF,
        0x2CB0,
        0x2CB1,
        0x2CB2,
        0x2CB3,
        0x2CB4,
        0x2CB5,
        0x2CB6,
        0x2CB7,
        0x2CB8,
    };
    s32 result = 0;
    // For the lists of case 17. Declared in its branches, they and those of case 0 get other registers.
    s32 currentPage;
    s32 first;
    s32 pagelessFirst;
    s32 last;
    s32 current;
    s32 pagelessCurrent;
    s32 row;
    s32 pagelessRow;
    s32 count;
    Unk80058FD4 quad;
    Unk8015F6E0 *player = fn_8015F6E0();
    switch (fn_800BA5CC()) {
        case 0: {
            fn_800BA5B8(1);
            fn_800598F8(0, 0);
            fn_80253DF0(fn_800BA98C(7), 8, 1);
            fn_80253DB0(fn_800BA98C(0), 4, 0);
            fn_80253DB0(fn_800BA98C(7), 24, 0);
            fn_800BA9F0(0, 0x2C9B);
            fn_800BA9F0(1, 0x2CB9);
            lbl_8063EEDF = 0;
            lbl_8063EEE0 = 0;
            lbl_8063EEE1 = 0;
            lbl_8063D524 = 2;
            fn_800BA5EC(fn_800BA600(0) & 0xFFFF, 0);
            lbl_8063EECE = 0xD3;
            s32 page;
            s32 count;
            s32 row;
            for (s32 i = 0; i < 10; i++) {
                for (page = 0; page < 6; page++) {
                    count = lbl_8063CE34._30.fn_80395B0C(page * 10 + lbl_803FBD7C[i]);
                    if (lbl_8063EECE & (1 << i)) {
                        break;
                    }
                    for (s32 j = 0; j < count; j++) {
                        if (fn_800E5B18(page, lbl_803FBD7C[i], j)) {
                            row = j + lbl_8063CE34._30.fn_80395AA4(page * 10 + lbl_803FBD7C[i]);
                            if (lbl_8063CE34._2c.fn_80395230(row) != 5 && lbl_8063CE34._2c.fn_80395230(row) != 3 &&
                                lbl_8063CE34._2c.fn_80395230(row) != 6) {
                                lbl_8063EECE |= 1 << i;
                                break;
                            }
                        }
                    }
                }
            }
            for (page = 0; page < 6; page++) {
                if (lbl_8063EECE & 0x400) {
                    break;
                }
                s32 first = lbl_8063CE34._30.fn_80395AA4(page * 10);
                s32 last = lbl_8063CE34._30.fn_80395AD8(page * 10);
                for (s32 row = first; row <= last; row++) {
                    if (lbl_8063EECE & 0x400) {
                        break;
                    }
                    switch (lbl_8063CE34._2c.fn_80395230(row)) {
                        case 3:
                        case 6:
                            if (fn_800E5B18(page, 0, row - first)) {
                                lbl_8063EECE |= 0x400;
                            }
                            break;
                    }
                }
            }
            page = fn_800E55A8();
            s32 first = lbl_8063CE34._30.fn_80395AA4(page * 10);
            s32 last = lbl_8063CE34._30.fn_80395AD8(page * 10);
            for (s32 row = first; row <= last; row++) {
                if (lbl_8063CE34._2c.fn_80395230(row) == 3 || lbl_8063CE34._2c.fn_80395230(row) == 6) {
                    if ((u8)(row - first) == fn_800E5A80(0)) {
                        lbl_8063EECE = 0x400;
                        break;
                    }
                }
            }
            GSfsys::releaseAllCacheEntriesForFsys(0x1B5E);
            GSfsys::releaseAllCacheEntriesForFsys(0x1B60);
            GSfsys::releaseAllCacheEntriesForFsys(0x1B62);
            GSfsys::releaseAllCacheEntriesForFsys(0x1B64);
            GSfsys::releaseAllCacheEntriesForFsys(0x1B66);
            GSfsys::releaseAllCacheEntriesForFsys(0x1B68);
            break;
        }
        case 1:
            if (fn_80253DD0(fn_800BA98C(0)) == 3) {
                fn_800599C8(2, 0, 13, 3, 5, 0);
                fn_800599C8(3, 0, 2, 4, 6, 0);
                fn_800599C8(4, 0, 3, 0, 7, 0);
                fn_800599C8(5, 2, 13, 6, 8, 0);
                fn_800599C8(6, 3, 5, 7, 9, 0);
                fn_800599C8(7, 4, 6, 0, 10, 0);
                fn_800599C8(8, 5, 13, 9, 11, 0);
                fn_800599C8(10, 7, 9, 0, 1, 0);
                if (lbl_8063EECE & 0x400) {
                    fn_800599C8(9, 6, 8, 10, 12, 0);
                    fn_800599C8(11, 8, 13, 12, 0, 0);
                    fn_800599C8(12, 9, 11, 1, 0, 0);
                    fn_800599C8(1, 10, 12, 0, 0, 0);
                } else {
                    fn_800599C8(9, 6, 8, 10, 1, 0);
                    fn_800599C8(11, 8, 13, 1, 0, 0);
                    fn_800599C8(1, 10, 11, 0, 0, 0);
                }
                fn_800599C8(13, 0, 0, lbl_8063D522, 0, 0);
                fn_80253DB0(fn_800BA98C(7), lbl_803FBDD8[lbl_8063EEDF][0], 0);
                fn_800BA5B8(2);
            }
            break;
        case 2: {
            u32 input = fn_80059A6C(0x2D, lbl_8063D524, 0, 1);
            u32 button = input & 0xFFFF;
            result = button;
            if (input & 0x80000000) {
                if (button == 1 || button == 0xFFFF) {
                    fn_80253DB0(fn_800BA98C(0), 1, 0);
                    fn_80253DB0(fn_800BA98C(7), 22, 0);
                    fn_80253DB0(fn_800BA98C(4), 0, 0);
                    fn_800BA5B8(17);
                    fn_8005A4CC(2);
                    lbl_8063EEDF = 0xFF;
                } else if (button >= 2 && button <= 13) {
                    if (lbl_8063EECE & (1 << (button - 2))) {
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(4), 0, 0);
                        lbl_8063EEDF = button - 2;
                        fn_80253DB0(fn_800BA98C(7), lbl_803FBDD8[lbl_8063EEDF][1], 0);
                        fn_800BA5B8(17);
                        fn_8005A4CC(1);
                    } else if (button != 13) {
                        fn_8000B170(0x222, 0, 1.f);
                    }
                }
            } else if (button == 1) {
                fn_80253DB0(fn_800BA98C(0), 0, 0);
                fn_80253DB0(fn_800BA98C(7), 22, 0);
                fn_80253DB0(fn_800BA98C(4), 0, 0);
                fn_800BA9F0(1, 0x2CA6);
                lbl_8063D522 = button;
            } else if (button >= 2 && button <= 12) {
                fn_80253DB0(fn_800BA98C(0), 2, 0);
                fn_80253DB0(fn_800BA98C(7), lbl_803FBDD8[button - 2][0], 0);
                fn_80253DB0(fn_800BA98C(4), 0, 0);
                fn_800BA9F0(1, lbl_803FBE18[button - 2]);
                lbl_8063D522 = button;
            } else if (button == 13) {
                fn_800599C8(13, 0, 0, lbl_8063D522, 0, 0);
                fn_80253DB0(fn_800BA98C(4), 3, 0);
                fn_80253DB0(fn_800BA98C(7), 22, 0);
                fn_80253DB0(fn_800BA98C(0), 2, 0);
            }
            break;
        }
        case 17:
            if (fn_80253DD0(fn_800BA98C(0)) != 3 && fn_80253DE0(fn_800BA98C(0)) != 2) {
                break;
            }
            if (fn_80253DD0(fn_800BA98C(7)) != 3 && fn_80253DE0(fn_800BA98C(7)) != 22) {
                break;
            }
            fn_80253DB0(fn_800BA98C(0), 3, 0);
            fn_80253DB0(fn_800BA98C(7), 23, 0);
            if (lbl_8063EEDF == 0xFF) {
                fn_800BA5B8(18);
            } else {
                fn_800BA5B8(3);
                s32 index;
                s32 page;
                lbl_8063EEE2 = 0;
                if (lbl_8063EEDF == 10) {
                    s32 count = 0;
                    for (page = 0; page < 6; page++) {
                        s32 first = lbl_8063CE34._30.fn_80395AA4(page * 10);
                        s32 last = lbl_8063CE34._30.fn_80395AD8(page * 10);
                        for (s32 row = first; row <= last; row++) {
                            u8 kind = lbl_8063CE34._2c.fn_80395230(row);
                            index = row - first;
                            if (fn_800E5B18(page, 0, index) && (kind == 3 || kind == 6)) {
                                lbl_8047CD10[count]._0_15_2 = page;
                                if (page == fn_800E55A8()) {
                                    s32 current = fn_800E5A80(0);
                                    if (lbl_8063CE34._2c.fn_80395230(current + first) == 6) {
                                        current--;
                                    }
                                    if (current == index) {
                                        lbl_8047CD10[count]._0_1_0 = 0;
                                    } else {
                                        lbl_8047CD10[count]._0_1_0 = 1;
                                    }
                                } else {
                                    lbl_8047CD10[count]._0_1_0 = 2;
                                }
                                count++;
                                lbl_8063EEE2++;
                                break;
                            }
                        }
                    }
                } else if (lbl_8063EEDF == 8) {
                    s32 count = 0;
                    pagelessCurrent = lbl_8063CE34._30.fn_80395AA4(lbl_803FBD7C[lbl_8063EEDF]) +
                                      fn_800E5A80(lbl_803FBD7C[lbl_8063EEDF]);
                    pagelessFirst = lbl_8063CE34._30.fn_80395AA4(lbl_803FBD7C[lbl_8063EEDF]);
                    last = lbl_8063CE34._30.fn_80395AD8(lbl_803FBD7C[lbl_8063EEDF]);
                    for (pagelessRow = pagelessFirst; pagelessRow <= last; pagelessRow++) {
                        if (lbl_8063CE34._2c.fn_80395230(pagelessRow) == 4) {
                            if (pagelessRow == pagelessCurrent) {
                                lbl_8047CD10[count]._0_15_2 = pagelessRow;
                                lbl_8047CD10[count]._0_1_0 = 0;
                                count++;
                                lbl_8063EEE2++;
                            } else if (fn_800E5B18(0, lbl_803FBD7C[lbl_8063EEDF], pagelessRow - pagelessFirst)) {
                                lbl_8047CD10[count]._0_15_2 = pagelessRow;
                                lbl_8047CD10[count]._0_1_0 = 1;
                                count++;
                                lbl_8063EEE2++;
                            }
                        }
                    }
                } else if (lbl_8063EEDF < 11) {
                    count = 0;
                    currentPage = fn_800E55A8();
                    current = lbl_8063CE34._30.fn_80395AA4(currentPage * 10 + lbl_803FBD7C[lbl_8063EEDF]) +
                              fn_800E5A80(lbl_803FBD7C[lbl_8063EEDF]);
                    first = lbl_8063CE34._30.fn_80395AA4(currentPage * 10 + lbl_803FBD7C[lbl_8063EEDF]);
                    last = lbl_8063CE34._30.fn_80395AD8(currentPage * 10 + lbl_803FBD7C[lbl_8063EEDF]);
                    for (row = first; row <= last; row++) {
                        u8 kind = lbl_8063CE34._2c.fn_80395230(row);
                        if (kind != 5 && kind != 6 && kind != 3) {
                            if (row == current) {
                                lbl_8047CD10[count]._0_15_2 = row;
                                lbl_8047CD10[count]._0_1_0 = 0;
                                count++;
                                lbl_8063EEE2++;
                            } else if (fn_800E5B18(currentPage, lbl_803FBD7C[lbl_8063EEDF], row - first)) {
                                lbl_8047CD10[count]._0_15_2 = row;
                                lbl_8047CD10[count]._0_1_0 = 1;
                                count++;
                                lbl_8063EEE2++;
                            }
                        }
                    }
                    for (page = 0; page < 6; page++) {
                        if (page != fn_800E55A8()) {
                            s32 first;
                            s32 last;
                            s32 row;
                            first = lbl_8063CE34._30.fn_80395AA4(page * 10 + lbl_803FBD7C[lbl_8063EEDF]);
                            last = lbl_8063CE34._30.fn_80395AD8(page * 10 + lbl_803FBD7C[lbl_8063EEDF]);
                            for (row = first; row <= last; row++) {
                                u8 kind = lbl_8063CE34._2c.fn_80395230(row);
                                if (kind != 5 && kind != 6 && kind != 3 && kind != 4) {
                                    if (fn_800E5B18(page, lbl_803FBD7C[lbl_8063EEDF], row - first)) {
                                        lbl_8047CD10[count]._0_15_2 = row;
                                        lbl_8047CD10[count]._0_1_0 = 2;
                                        count++;
                                        lbl_8063EEE2++;
                                    }
                                }
                            }
                        }
                    }
                }
                fn_800BA5EC((lbl_8063EEE2 << 24) | (fn_800BA600(0) & 0xFFFFFF), 0);
                lbl_8063EEE0 = 0;
            }
            break;
        case 18:
            if (fn_80253DD0(fn_800BA98C(0)) == 3) {
                fn_80253DF0(fn_800BA98C(7), 8, 0);
                fn_800BA558(6);
                fn_800BA5B8(0);
            }
            break;
        case 3:
            if (fn_80253DD0(fn_800BA98C(0)) == 3) {
                lbl_8063D524 = 4;
                lbl_8063D522 = 4;
                fn_800BA5B8(4);
                fn_8015C308(14, fn_802502F4(lbl_803FBE30[lbl_8063EEDF]));
                fn_800BA9F0(0, 0x2C9C);
                fn_800BA5EC((fn_800BA600(0) & 0xFFFFF0FF) | (lbl_8063EEDF << 8), 0);
                if (lbl_8063EEE2 > 5) {
                    fn_80253DF0(fn_800BA98C(1), 8, 1);
                    fn_80253DB0(fn_800BA98C(1), 6, 0);
                }
                fn_80253DF0(fn_800BA98C(3), 8, 1);
                fn_80253DF0(fn_800BA98C(7), 8, 0);
                fn_80253DB0(fn_800BA98C(0), 4, 0);
                fn_80253DB0(fn_800BA98C(3), 14, 0);
                fn_8015C308(8, reinterpret_cast<const void *>(lbl_8063EEE2));
            }
            break;
        case 4:
            if (fn_80253DD0(fn_800BA98C(0)) == 3) {
                fn_800598F8(0, 0);
                if (lbl_8063EEE2 > 5) {
                    fn_800599C8(2, 0, 4, 0, 3, 0);
                    fn_800599C8(3, 2, 4, 0, 1, 0);
                    fn_800599C8(1, 3, 4, 0, 0, 0);
                    fn_800599C8(4, 9, 13, 2, 5, 0);
                    fn_800599C8(5, 4, 13, 2, 6, 0);
                    fn_800599C8(6, 5, 13, 2, 7, 0);
                    fn_800599C8(7, 6, 13, 2, 8, 0);
                    fn_800599C8(8, 7, 13, 2, 10, 0);
                } else {
                    fn_800599C8(1, (u16)(lbl_8063EEE2 + 3), (u16)(lbl_8063EEE2 + 3), 0, 0, 0);
                    if (lbl_8063EEE2 == 1) {
                        fn_800599C8(4, 0, 13, 1, 1, 0);
                    } else {
                        fn_800599C8(4, 0, 13, 1, 5, 0);
                    }
                    if (lbl_8063EEE2 == 2) {
                        fn_800599C8(5, 4, 13, 1, 1, 0);
                    } else {
                        fn_800599C8(5, 4, 13, 1, 6, 0);
                    }
                    if (lbl_8063EEE2 == 3) {
                        fn_800599C8(6, 5, 13, 1, 1, 0);
                    } else {
                        fn_800599C8(6, 5, 13, 1, 7, 0);
                    }
                    if (lbl_8063EEE2 == 4) {
                        fn_800599C8(7, 6, 13, 1, 1, 0);
                    } else {
                        fn_800599C8(7, 6, 13, 1, 8, 0);
                    }
                    fn_800599C8(8, 7, 13, 1, 1, 0);
                }
                fn_800BA5B8(5);
            }
            break;
        case 5: {
            u32 input = fn_80059A6C(0x2D, lbl_8063D524, 0, 1);
            result = input & 0xFFFF;
            u32 button = result;
            if (fn_80059A6C(0x80000000, 0, 0, 1) == 0x10) {
                s32 place = 0;
                switch (fn_80253DE0(fn_800BA98C(3))) {
                    case 6:
                    case 11: place++;
                    case 5:
                    case 10: place++;
                    case 4:
                    case 9:  place++;
                    case 3:
                    case 8:  place++;
                    case 2:
                    case 7:
                        fn_800BA5B8(8);
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(1), 4, 0);
                        fn_80253DB0(fn_800BA98C(3), lbl_803FBE04[place][1], 0);
                        lbl_8063EEE1 = (lbl_8063EEE0 + (u8)place) % lbl_8063EEE2;
                        fn_8005A4CC(1);
                        break;
                }
            } else if (input & 0x80000000) {
                if (button == 1 || button == 0xFFFF) {
                    fn_80253DB0(fn_800BA98C(0), 1, 0);
                    fn_80253DB0(fn_800BA98C(1), 4, 0);
                    fn_80253DB0(fn_800BA98C(3), 12, 0);
                    fn_80253DB0(fn_800BA98C(4), 0, 0);
                    lbl_8063EEE0 = 0xFF;
                    fn_800BA5B8(8);
                    fn_8005A4CC(2);
                } else if (button == 2 || button == 3) {
                    if (lbl_8063EEE2 <= 5) {
                        fn_8000B170(0x222, 0, 1.f);
                        break;
                    }
                    fn_80253DB0(fn_800BA98C(0), 2, 0);
                    fn_80253DB0(fn_800BA98C(1), lbl_803FBDC8[button - 1][1], 2);
                    if (button == 2) {
                        fn_80253DB0(fn_800BA98C(3), 0, 2);
                        lbl_8063EEE0 = (lbl_8063EEE2 + lbl_8063EEE0 - 1) % lbl_8063EEE2;
                    } else {
                        fn_80253DB0(fn_800BA98C(3), 1, 2);
                        lbl_8063EEE0 = (lbl_8063EEE0 + 1) % lbl_8063EEE2;
                    }
                    fn_8000B170(0x223, 0, 1.f);
                    fn_800BA5B8(6);
                    fn_800BA5EC((fn_800BA600(0) & 0xFF00FFFF) | (lbl_8063EEE0 << 16), 0);
                } else if (button >= 4 && button <= 8) {
                    lbl_8063EEE1 = ((u8)button + lbl_8063EEE0 - 4) % lbl_8063EEE2;
                    switch (lbl_8047CD10[lbl_8063EEE1]._0_1_0) {
                        case 0:
                            if ((s32)lbl_8063CE34._2c.fn_80395230(lbl_8063CE34._30.fn_80395AA4(
                                    fn_800E55A8() * 10 + lbl_803FBD7C[lbl_8063EEDF])) == 5 ||
                                lbl_8063EEDF == 10) {
                                fn_800BA5B8(7);
                                fn_80253DB0(fn_800BA98C(0), 2, 0);
                                fn_80253DB0(fn_800BA98C(1), 4, 0);
                                fn_80253DB0(fn_800BA98C(3), lbl_803FBE04[button - 4][1], 0);
                                fn_800BA5EC((fn_800BA600(0) & 0xFFFFFFF0) | 4, 0);
                                fn_8005A4CC(1);
                            } else {
                                fn_8000B170(0x222, 0, 1.f);
                            }
                            break;
                        case 1:
                            fn_800BA5EC((fn_800BA600(0) & 0xFFFFFFF0) | 3, 0);
                            fn_800BA5B8(7);
                            fn_80253DB0(fn_800BA98C(0), 2, 0);
                            fn_80253DB0(fn_800BA98C(1), 4, 0);
                            fn_80253DB0(fn_800BA98C(3), lbl_803FBE04[button - 4][1], 0);
                            fn_8005A4CC(1);
                            break;
                        case 2: fn_8000B170(0x222, 0, 1.f); break;
                    }
                }
            } else {
                switch (button) {
                    case 1:
                        fn_80253DB0(fn_800BA98C(0), 0, 0);
                        fn_80253DB0(fn_800BA98C(1), 4, 0);
                        fn_80253DB0(fn_800BA98C(3), 12, 0);
                        fn_80253DB0(fn_800BA98C(4), 0, 0);
                        fn_800BA9F0(1, 0x2CC8);
                        break;
                    case 9:
                    case 10:
                        if (lbl_8063EEE2 <= 5) {
                            fn_8000B170(0x222, 0, 1.f);
                            break;
                        }
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        if (button == 9) {
                            fn_80253DB0(fn_800BA98C(3), 0, 2);
                            lbl_8063EEE0 = (lbl_8063EEE2 + lbl_8063EEE0 - 1) % lbl_8063EEE2;
                        } else {
                            fn_80253DB0(fn_800BA98C(3), 1, 2);
                            lbl_8063EEE0 = (lbl_8063EEE0 + 1) % lbl_8063EEE2;
                        }
                        fn_800BA5B8(6);
                        fn_800BA5EC((fn_800BA600(0) & 0xFF00FFFF) | (lbl_8063EEE0 << 16), 0);
                        break;
                    case 2:
                        fn_80253DB0(fn_800BA98C(1), lbl_803FBDC8[button - 1][0], 0);
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(3), 12, 0);
                        fn_80253DB0(fn_800BA98C(4), 0, 0);
                        fn_800BA9F0(1, 0x2CC4);
                        break;
                    case 3:
                        fn_80253DB0(fn_800BA98C(1), lbl_803FBDC8[button - 1][0], 0);
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(3), 12, 0);
                        fn_80253DB0(fn_800BA98C(4), 0, 0);
                        fn_800BA9F0(1, 0x2CC6);
                        break;
                    case 4:
                    case 5:
                    case 6:
                    case 7:
                    case 8:
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(1), 4, 0);
                        fn_80253DB0(fn_800BA98C(3), lbl_803FBE04[button - 4][0], 0);
                        fn_80253DB0(fn_800BA98C(4), 0, 0);
                        lbl_8063EEE1 = ((u8)button + lbl_8063EEE0 - 4) % lbl_8063EEE2;
                        switch (lbl_8047CD10[lbl_8063EEE1]._0_1_0) {
                            case 0:
                                if ((s32)lbl_8063CE34._2c.fn_80395230(lbl_8063CE34._30.fn_80395AA4(
                                        fn_800E55A8() * 10 + lbl_803FBD7C[lbl_8063EEDF])) == 5 ||
                                    lbl_8063EEDF == 10) {
                                    fn_800BA9F0(1, 0x516A);
                                } else {
                                    fn_800BA9F0(1, 0x516B);
                                }
                                break;
                            case 1: fn_800BA9F0(1, 0x5168); break;
                            case 2: fn_800BA9F0(1, 0x5169); break;
                        }
                        lbl_8063D522 = button;
                        break;
                    case 13:
                        fn_800599C8(13, 0, 0, lbl_8063D522, 0, 0);
                        fn_80253DB0(fn_800BA98C(4), 3, 0);
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(1), 4, 0);
                        fn_80253DB0(fn_800BA98C(3), 12, 0);
                        break;
                }
            }
            break;
        }
        case 7:
            if (fn_80253DD0(fn_800BA98C(3)) != 3) {
                break;
            }
            if (lbl_8063EEDF != 10) {
                if ((fn_800BA600(0) & 7) == 4) {
                    fn_8003D32C(fn_800C4CF8(-1), lbl_803FBD7C[lbl_8063EEDF], 0);
                    fn_800E5A48(lbl_803FBD7C[lbl_8063EEDF], 0);
                } else {
                    s32 first = lbl_8063CE34._30.fn_80395AA4(fn_800E55A8() * 10 + lbl_803FBD7C[lbl_8063EEDF]);
                    fn_800E5A48(lbl_803FBD7C[lbl_8063EEDF], lbl_8047CD10[lbl_8063EEE1]._0_15_2 - first);
                    fn_8003D32C(fn_800C4CF8(-1),
                                lbl_803FBD7C[lbl_8063EEDF],
                                (u8)(lbl_8047CD10[lbl_8063EEE1]._0_15_2 - first));
                }
            } else {
                Unk80058EA0_020 parts;
                if ((fn_800BA600(0) & 7) == 4) {
                    fn_800E5E48(fn_800E5A80(-1), &parts);
                    for (s32 i = 0; i < 10; i++) {
                        fn_800E5A48(i, parts._2[i]);
                    }
                    fn_8003D3B8(fn_800C4CF8(-1), parts._2);
                } else {
                    s32 page = fn_800E55A8();
                    s32 first;
                    s32 last;
                    s32 row;
                    s32 part;
                    s32 i;
                    for (i = 0; i < 10; i++) {
                        first = lbl_8063CE34._30.fn_80395AA4(page * 10 + lbl_803FBD7C[i]);
                        last = lbl_8063CE34._30.fn_80395AD8(page * 10 + lbl_803FBD7C[i]);
                        part = 0;
                        for (row = first; row <= last; row++) {
                            if (lbl_8063CE34._2c.fn_80395230(row) == 3) {
                                part = row - first;
                                break;
                            }
                        }
                        fn_800E5A48(lbl_803FBD7C[i], (u8)part);
                        parts._2[lbl_803FBD7C[i]] = part;
                    }
                    if (player->_00010._a4 & (1 << page)) {
                        parts._0 = fn_800E5A80(-1);
                        fn_800E9554(&parts);
                    }
                    fn_8003D3B8(fn_800C4CF8(-1), parts._2);
                }
            }
            {
                s32 count = fn_800BA600(0) >> 24;
                for (s32 i = 0; i < count; i++) {
                    if (lbl_8047CD10[i]._0_1_0 == 0) {
                        lbl_8047CD10[i]._0_1_0 = 1;
                    } else if (lbl_8047CD10[i]._0_15_2 == lbl_8047CD10[lbl_8063EEE1]._0_15_2) {
                        lbl_8047CD10[i]._0_1_0 = 0;
                    }
                }
            }
            fn_800BA5B8(5);
            switch (lbl_8047CD10[lbl_8063EEE1]._0_1_0) {
                case 0:
                    if ((s32)lbl_8063CE34._2c.fn_80395230(
                            lbl_8063CE34._30.fn_80395AA4(fn_800E55A8() * 10 + lbl_803FBD7C[lbl_8063EEDF])) == 5 ||
                        lbl_8063EEDF == 10) {
                        fn_800BA9F0(1, 0x516A);
                    } else {
                        fn_800BA9F0(1, 0x516B);
                    }
                    break;
                case 1: fn_800BA9F0(1, 0x5168); break;
                case 2: fn_800BA9F0(1, 0x5169); break;
            }
            break;
        case 6: {
            if (fn_80253DD0(fn_800BA98C(1)) != 3 && fn_80253DE0(fn_800BA98C(1)) != 4) {
                break;
            }
            if (fn_80253DD0(fn_800BA98C(3)) != 3 && fn_80253DE0(fn_800BA98C(3)) != 12) {
                break;
            }
            BOOL unchanged = TRUE;
            fn_800BA5B8(5);
            switch (fn_80253DE0(fn_800BA98C(3))) {
                case 0:
                    if (fn_80253DE0(fn_800BA98C(1)) != 2) {
                        fn_8005A438(4);
                        fn_80253DB0(fn_800BA98C(3), 2, 0);
                        unchanged = FALSE;
                        lbl_8063EEE1 = lbl_8063EEE0 % lbl_8063EEE2;
                    }
                    break;
                case 1:
                    if (fn_80253DE0(fn_800BA98C(1)) != 3) {
                        fn_8005A438(8);
                        fn_80253DB0(fn_800BA98C(3), 6, 0);
                        unchanged = FALSE;
                        lbl_8063EEE1 = (lbl_8063EEE0 + 4) % lbl_8063EEE2;
                    }
                    break;
            }
            if (!unchanged) {
                switch (lbl_8047CD10[lbl_8063EEE1]._0_1_0) {
                    case 0:
                        if ((s32)lbl_8063CE34._2c.fn_80395230(
                                lbl_8063CE34._30.fn_80395AA4(fn_800E55A8() * 10 + lbl_803FBD7C[lbl_8063EEDF])) == 5 ||
                            lbl_8063EEDF == 10) {
                            fn_800BA9F0(1, 0x516A);
                        } else {
                            fn_800BA9F0(1, 0x516B);
                        }
                        break;
                    case 1: fn_800BA9F0(1, 0x5168); break;
                    case 2: fn_800BA9F0(1, 0x5169); break;
                }
            }
            break;
        }
        case 8:
            if (fn_80253DD0(fn_800BA98C(0)) != 3 && fn_80253DE0(fn_800BA98C(0)) != 2) {
                break;
            }
            if (fn_80253DD0(fn_800BA98C(3)) != 3 && fn_80253DE0(fn_800BA98C(3)) != 12) {
                break;
            }
            if (lbl_8063EEE0 == 0xFF) {
                fn_800BA5B8(0);
                fn_80253DF0(fn_800BA98C(1), 8, 0);
                fn_80253DF0(fn_800BA98C(3), 8, 0);
            } else {
                fn_800BA5B8(9);
                fn_80253DB0(fn_800BA98C(0), 3, 0);
                fn_80253DB0(fn_800BA98C(1), 5, 0);
                fn_80253DB0(fn_800BA98C(3), 13, 0);
            }
            break;
        case 9:
            if (fn_80253DD0(fn_800BA98C(0)) != 3) {
                break;
            }
            fn_80253DF0(fn_800BA98C(5), 8, 1);
            fn_80253DB0(fn_800BA98C(0), 4, 0);
            fn_80253DF0(fn_800BA98C(3), 8, 0);
            fn_800BA5B8(10);
            if (lbl_8063EEE2 > 1) {
                fn_80253DF0(fn_800BA98C(1), 8, 1);
                fn_80253DB0(fn_800BA98C(1), 6, 0);
            }
            switch (lbl_8047CD10[lbl_8063EEE1]._0_1_0) {
                case 0:
                    if ((s32)lbl_8063CE34._2c.fn_80395230(
                            lbl_8063CE34._30.fn_80395AA4(fn_800E55A8() * 10 + lbl_803FBD7C[lbl_8063EEDF])) == 5 ||
                        lbl_8063EEDF == 10) {
                        fn_800BA5EC((fn_800BA600(0) & 0xFFFFFFF0) | 4, 0);
                        fn_80253DB0(fn_800BA98C(5), 4, 0);
                        fn_800BA9F0(0, 0x2C9E);
                        lbl_8063D524 = 4;
                    } else {
                        fn_800BA5EC(fn_800BA600(0) & 0xFFFFFFF0, 0);
                        fn_80253DB0(fn_800BA98C(5), 2, 0);
                        fn_800BA9F0(1, 0x2CDE);
                        fn_8015C308(14, fn_802502F4(lbl_803FBE30[lbl_8063EEDF]));
                        fn_800BA9F0(0, 0x2C9C);
                        lbl_8063D524 = 1;
                    }
                    break;
                case 1:
                    fn_800BA5EC((fn_800BA600(0) & 0xFFFFFFF0) | 3, 0);
                    fn_80253DB0(fn_800BA98C(5), 4, 0);
                    fn_800BA9F0(0, 0x2C9D);
                    lbl_8063D524 = 4;
                    break;
                case 2:
                    fn_800BA5EC((fn_800BA600(0) & 0xFFFFFFF0) | 5, 0);
                    fn_80253DB0(fn_800BA98C(5), 2, 0);
                    fn_800BA9F0(1, 0x2CDD);
                    fn_8015C308(14, fn_802502F4(lbl_803FBE30[lbl_8063EEDF]));
                    fn_800BA9F0(0, 0x2C9C);
                    lbl_8063D524 = 1;
                    break;
            }
            if (lbl_8063EEDF != 10) {
                fn_800BA9F0(2, lbl_8063CE34._2c.fn_803957B4(lbl_8047CD10[lbl_8063EEE1]._0_15_2));
                fn_800BA9F0(3, lbl_8063CE34._2c.fn_80395780(lbl_8047CD10[lbl_8063EEE1]._0_15_2));
            } else {
                fn_800BA9F0(2, lbl_803FBD90[lbl_8047CD10[lbl_8063EEE1]._0_15_2][1]);
                fn_800BA9F0(3, lbl_803FBD90[lbl_8047CD10[lbl_8063EEE1]._0_15_2][0]);
            }
            fn_8015C308(27, reinterpret_cast<const void *>(lbl_8063EEE1 + 1));
            fn_8015C308(28, reinterpret_cast<const void *>(lbl_8063EEE2));
            break;
        case 10:
            if (fn_80253DD0(fn_800BA98C(0)) != 3) {
                break;
            }
            fn_800598F8(0, 0);
            switch (lbl_8047CD10[lbl_8063EEE1]._0_1_0) {
                case 0: {
                    if (lbl_8063CE34._2c.fn_80395230(
                            lbl_8063CE34._30.fn_80395AA4(fn_800E55A8() * 10 + lbl_803FBD7C[lbl_8063EEDF])) == 5 ||
                        lbl_8063EEDF == 10) {
                        quad._00[0] = quad._00[1] = quad._00[2] = quad._00[3] = quad._10[0] = quad._10[1] =
                            quad._10[2] = quad._10[3] = 0.f;
                        if (lbl_8063EEE2 > 1) {
                            fn_800599C8(2, 0, 4, 0, 3, 0);
                            fn_800599C8(3, 2, 4, 0, 1, 0);
                            fn_800599C8(4, 0, 13, 3, 0, 0);
                            fn_800599C8(1, 3, 4, 0, 0, 0);
                        } else {
                            fn_800599C8(4, 0, 13, 4, 0, 0);
                            fn_800599C8(1, 0, 4, 0, 0, 0);
                            fn_80059A3C(2, &quad);
                            fn_80059A3C(3, &quad);
                        }
                        lbl_8063D522 = 4;
                        fn_800BA5EC((fn_800BA600(0) & 0xFFFFFFF0) | 4, 0);
                        fn_800BA9F0(0, 0x2C9E);
                    } else {
                        // Nothing sets the quad in this branch, and fn_80059A3C gets it below.
                        if (lbl_8063EEE2 > 1) {
                            fn_800599C8(2, 0, 13, 0, 3, 0);
                            fn_800599C8(3, 2, 13, 0, 1, 0);
                            fn_800599C8(1, 3, 13, 0, 0, 0);
                            lbl_8063D522 = 2;
                        } else {
                            fn_80059A3C(2, &quad);
                            fn_80059A3C(3, &quad);
                            fn_800599C8(1, 0, 13, 0, 0, 0);
                            lbl_8063D522 = 1;
                        }
                        fn_80059A3C(4, &quad);
                        fn_800BA5EC(fn_800BA600(0) & 0xFFFFFFF0, 0);
                        fn_800BA9F0(1, 0x2CDE);
                        fn_8015C308(14, fn_802502F4(lbl_803FBE30[lbl_8063EEDF]));
                        fn_800BA9F0(0, 0x2C9C);
                    }
                    if (lbl_8063EEDF != 10) {
                        s32 first = lbl_8063CE34._30.fn_80395AA4(fn_800E55A8() * 10 + lbl_803FBD7C[lbl_8063EEDF]);
                        fn_8003D32C(fn_800C4CF8(-1),
                                    lbl_803FBD7C[lbl_8063EEDF],
                                    (u8)(lbl_8047CD10[lbl_8063EEE1]._0_15_2 - first));
                    } else {
                        Unk80058EA0_020 parts;
                        s32 page = fn_800E55A8();
                        s32 first;
                        s32 last;
                        s32 row;
                        s32 part;
                        s32 i;
                        for (i = 0; i < 10; i++) {
                            first = lbl_8063CE34._30.fn_80395AA4(page * 10 + lbl_803FBD7C[i]);
                            last = lbl_8063CE34._30.fn_80395AD8(page * 10 + lbl_803FBD7C[i]);
                            part = 0;
                            for (row = first; row <= last; row++) {
                                if (lbl_8063CE34._2c.fn_80395230(row) == 3) {
                                    part = row - first;
                                    break;
                                }
                            }
                            parts._2[lbl_803FBD7C[i]] = part;
                        }
                        if (player->_00010._a4 & (1 << page)) {
                            parts._0 = fn_800E5A80(-1);
                            fn_800E9554(&parts);
                        }
                        fn_8003D3B8(fn_800C4CF8(-1), parts._2);
                    }
                    break;
                }
                case 1:
                    if (lbl_8063EEE2 > 1) {
                        fn_800599C8(2, 0, 4, 0, 3, 0);
                        fn_800599C8(3, 2, 4, 0, 1, 0);
                        fn_800599C8(4, 0, 13, 3, 0, 0);
                        fn_800599C8(1, 3, 4, 0, 0, 0);
                    } else {
                        quad._00[0] = quad._00[1] = quad._00[2] = quad._00[3] = quad._10[0] = quad._10[1] =
                            quad._10[2] = quad._10[3] = 0.f;
                        fn_80059A3C(2, &quad);
                        fn_80059A3C(3, &quad);
                        fn_800599C8(4, 0, 13, 1, 0, 0);
                        fn_800599C8(1, 0, 4, 0, 0, 0);
                    }
                    lbl_8063D522 = 4;
                    fn_800BA5EC((fn_800BA600(0) & 0xFFFFFFF0) | 3, 0);
                    fn_800BA9F0(0, 0x2C9D);
                    if (lbl_8063EEDF != 10) {
                        s32 first = lbl_8063CE34._30.fn_80395AA4(fn_800E55A8() * 10 + lbl_803FBD7C[lbl_8063EEDF]);
                        fn_8003D32C(fn_800C4CF8(-1),
                                    lbl_803FBD7C[lbl_8063EEDF],
                                    (u8)(lbl_8047CD10[lbl_8063EEE1]._0_15_2 - first));
                    } else {
                        Unk80058EA0_020 parts;
                        s32 page = fn_800E55A8();
                        s32 first;
                        s32 last;
                        s32 row;
                        s32 part;
                        s32 i;
                        for (i = 0; i < 10; i++) {
                            first = lbl_8063CE34._30.fn_80395AA4(page * 10 + lbl_803FBD7C[i]);
                            last = lbl_8063CE34._30.fn_80395AD8(page * 10 + lbl_803FBD7C[i]);
                            part = 0;
                            for (row = first; row <= last; row++) {
                                if (lbl_8063CE34._2c.fn_80395230(row) == 3) {
                                    part = row - first;
                                    break;
                                }
                            }
                            parts._2[lbl_803FBD7C[i]] = part;
                        }
                        if (player->_00010._a4 & (1 << page)) {
                            parts._0 = fn_800E5A80(-1);
                            fn_800E9554(&parts);
                        }
                        fn_8003D3B8(fn_800C4CF8(-1), parts._2);
                    }
                    break;
                case 2: {
                    if (lbl_8063EEDF != 10) {
                        fn_800BA9F0(4,
                                    lbl_803FBD28[lbl_8063CE34._28.fn_80395E38(
                                                     lbl_8063CE34._2c.fn_803951F8(lbl_8047CD10[lbl_8063EEE1]._0_15_2))]
                                        ._0);
                    } else {
                        fn_800BA9F0(4, lbl_803FBD28[lbl_8047CD10[lbl_8063EEE1]._0_15_2]._0);
                    }
                    quad._00[0] = quad._00[1] = quad._00[2] = quad._00[3] = quad._10[0] = quad._10[1] = quad._10[2] =
                        quad._10[3] = 0.f;
                    if (lbl_8063EEE2 > 1) {
                        fn_800599C8(2, 0, 13, 0, 3, 0);
                        fn_800599C8(3, 2, 13, 0, 1, 0);
                        fn_800599C8(1, 3, 13, 0, 0, 0);
                        lbl_8063D522 = 2;
                    } else {
                        lbl_8063D522 = 1;
                        fn_800599C8(1, 0, 13, 0, 0, 0);
                        fn_80059A3C(2, &quad);
                        fn_80059A3C(3, &quad);
                    }
                    fn_80059A3C(4, &quad);
                    fn_800BA5EC((fn_800BA600(0) & 0xFFFFFFF0) | 5, 0);
                    fn_8015C308(14, fn_802502F4(lbl_803FBE30[lbl_8063EEDF]));
                    fn_800BA9F0(0, 0x2C9C);
                    fn_800BA9F0(1, 0x2CDD);
                    break;
                }
            }
            fn_800BA5B8(12);
            {
                fn_800C54AC(TRUE, 0.f);
                GScamera *camera = fn_800B9FF0(fn_800BA550(), 0);
                fn_80038B8C(fn_800C4CF8(-1), &camera->_1ac);
                if (((fn_800BA600(0) >> 8) & 0xF) == 9) {
                    GSvec rotation;
                    rotation = fn_80038A94(fn_800C4CF8(-1));
                    rotation.y -= 2.5942f;
                    fn_80038AD0(fn_800C4CF8(-1), &rotation);
                }
            }
            break;
        case 12: {
            u32 input = fn_80059A6C(0x2D, lbl_8063D524, 0, 1);
            u32 button = input & 0xFFFF;
            result = button;
            if (input & 0x80000000) {
                if (button == 1 || button == 0xFFFF) {
                    if (lbl_8063EEDF != 10) {
                        u8 part = fn_800E5A80(lbl_803FBD7C[lbl_8063EEDF]);
                        fn_8003D32C(fn_800C4CF8(-1), lbl_803FBD7C[lbl_8063EEDF], part);
                    } else {
                        Unk80058EA0_020 parts;
                        for (s32 i = 0; i < 10; i++) {
                            parts._2[lbl_803FBD7C[i]] = fn_800E5A80(lbl_803FBD7C[i]);
                        }
                        if (player->_00010._a4 & (1 << fn_800E55A8())) {
                            parts._0 = fn_800E5A80(-1);
                            fn_800E9554(&parts);
                        }
                        fn_8003D3B8(fn_800C4CF8(-1), parts._2);
                    }
                    fn_80253DB0(fn_800BA98C(0), 1, 0);
                    fn_80253DB0(fn_800BA98C(1), 4, 0);
                    fn_80253DB0(fn_800BA98C(5), 2, 0);
                    fn_80253DB0(fn_800BA98C(4), 0, 0);
                    fn_800BA5B8(13);
                    fn_8005A4CC(2);
                } else if (button == 2 || button == 3) {
                    if (lbl_8063EEE2 <= 1) {
                        fn_8000B170(0x222, 0, 1.f);
                        break;
                    }
                    fn_8000B170(0x223, 0, 1.f);
                    fn_80253DB0(fn_800BA98C(0), 2, 0);
                    fn_80253DB0(fn_800BA98C(5), 2, 0);
                    fn_80253DB0(fn_800BA98C(1), lbl_803FBDC8[button - 1][1], 0);
                    if (button == 2) {
                        lbl_8063EEE1 = (lbl_8063EEE2 + lbl_8063EEE1 - 1) % lbl_8063EEE2;
                        fn_800BA9F0(1, 0x2CC5);
                    } else if (button == 3) {
                        lbl_8063EEE1 = (lbl_8063EEE1 + 1) % lbl_8063EEE2;
                        fn_800BA9F0(1, 0x2CC7);
                    }
                    fn_8015C308(27, reinterpret_cast<const void *>(lbl_8063EEE1 + 1));
                    fn_8015C308(28, reinterpret_cast<const void *>(lbl_8063EEE2));
                    if (lbl_8063EEDF != 10) {
                        fn_800BA9F0(2, lbl_8063CE34._2c.fn_803957B4(lbl_8047CD10[lbl_8063EEE1]._0_15_2));
                        fn_800BA9F0(3, lbl_8063CE34._2c.fn_80395780(lbl_8047CD10[lbl_8063EEE1]._0_15_2));
                    } else {
                        fn_800BA9F0(2, lbl_803FBD90[lbl_8047CD10[lbl_8063EEE1]._0_15_2][1]);
                        fn_800BA9F0(3, lbl_803FBD90[lbl_8047CD10[lbl_8063EEE1]._0_15_2][0]);
                    }
                    switch (lbl_8047CD10[lbl_8063EEE1]._0_1_0) {
                        case 0:
                            if (lbl_8063CE34._2c.fn_80395230(lbl_8063CE34._30.fn_80395AA4(
                                    fn_800E55A8() * 10 + lbl_803FBD7C[lbl_8063EEDF])) == 5 ||
                                lbl_8063EEDF == 10) {
                                fn_800599C8(2, 0, 4, 0, 3, 0);
                                fn_800599C8(3, 2, 4, 0, 1, 0);
                                fn_800599C8(4, 0, 13, 3, 0, 0);
                                fn_800599C8(1, 3, 4, 0, 0, 0);
                                fn_800BA5EC((fn_800BA600(0) & 0xFFFFFFF0) | 4, 0);
                                fn_800BA9F0(0, 0x2C9E);
                            } else {
                                fn_800599C8(2, 0, 13, 0, 3, 0);
                                fn_800599C8(3, 2, 13, 0, 1, 0);
                                fn_800599C8(1, 3, 13, 0, 0, 0);
                                quad._00[0] = quad._00[1] = quad._00[2] = quad._00[3] = quad._10[0] = quad._10[1] =
                                    quad._10[2] = quad._10[3] = 0.f;
                                fn_80059A3C(4, &quad);
                                fn_800BA5EC(fn_800BA600(0) & 0xFFFFFFF0, 0);
                                fn_8015C308(14, fn_802502F4(lbl_803FBE30[lbl_8063EEDF]));
                                fn_800BA9F0(0, 0x2C9C);
                                fn_800BA9F0(1, 0x2CDE);
                            }
                            if (lbl_8063EEDF != 10) {
                                s32 first =
                                    lbl_8063CE34._30.fn_80395AA4(fn_800E55A8() * 10 + lbl_803FBD7C[lbl_8063EEDF]);
                                fn_8003D32C(fn_800C4CF8(-1),
                                            lbl_803FBD7C[lbl_8063EEDF],
                                            (u8)(lbl_8047CD10[lbl_8063EEE1]._0_15_2 - first));
                            } else {
                                Unk80058EA0_020 parts;
                                s32 page = fn_800E55A8();
                                s32 first;
                                s32 last;
                                s32 row;
                                s32 part;
                                s32 i;
                                for (i = 0; i < 10; i++) {
                                    first = lbl_8063CE34._30.fn_80395AA4(page * 10 + lbl_803FBD7C[i]);
                                    last = lbl_8063CE34._30.fn_80395AD8(page * 10 + lbl_803FBD7C[i]);
                                    part = 0;
                                    for (row = first; row <= last; row++) {
                                        if (lbl_8063CE34._2c.fn_80395230(row) == 3) {
                                            part = row - first;
                                            break;
                                        }
                                    }
                                    parts._2[lbl_803FBD7C[i]] = part;
                                }
                                if (player->_00010._a4 & (1 << page)) {
                                    parts._0 = fn_800E5A80(-1);
                                    fn_800E9554(&parts);
                                }
                                fn_8003D3B8(fn_800C4CF8(-1), parts._2);
                            }
                            break;
                        case 1:
                            fn_800599C8(2, 0, 4, 0, 3, 0);
                            fn_800599C8(3, 2, 4, 0, 1, 0);
                            fn_800599C8(4, 0, 13, 3, 0, 0);
                            fn_800599C8(1, 3, 4, 0, 0, 0);
                            fn_800BA5EC((fn_800BA600(0) & 0xFFFFFFF0) | 3, 0);
                            fn_800BA9F0(0, 0x2C9D);
                            if (lbl_8063EEDF != 10) {
                                s32 first =
                                    lbl_8063CE34._30.fn_80395AA4(fn_800E55A8() * 10 + lbl_803FBD7C[lbl_8063EEDF]);
                                fn_8003D32C(fn_800C4CF8(-1),
                                            lbl_803FBD7C[lbl_8063EEDF],
                                            (u8)(lbl_8047CD10[lbl_8063EEE1]._0_15_2 - first));
                            } else {
                                Unk80058EA0_020 parts;
                                s32 page = fn_800E55A8();
                                s32 first;
                                s32 last;
                                s32 row;
                                s32 part;
                                s32 i;
                                for (i = 0; i < 10; i++) {
                                    first = lbl_8063CE34._30.fn_80395AA4(page * 10 + lbl_803FBD7C[i]);
                                    last = lbl_8063CE34._30.fn_80395AD8(page * 10 + lbl_803FBD7C[i]);
                                    part = 0;
                                    for (row = first; row <= last; row++) {
                                        if (lbl_8063CE34._2c.fn_80395230(row) == 3) {
                                            part = row - first;
                                            break;
                                        }
                                    }
                                    parts._2[lbl_803FBD7C[i]] = part;
                                }
                                if (player->_00010._a4 & (1 << page)) {
                                    parts._0 = fn_800E5A80(-1);
                                    fn_800E9554(&parts);
                                }
                                fn_8003D3B8(fn_800C4CF8(-1), parts._2);
                            }
                            break;
                        case 2: {
                            if (lbl_8063EEDF != 10) {
                                fn_800BA9F0(4,
                                            lbl_803FBD28[lbl_8063CE34._28.fn_80395E38(lbl_8063CE34._2c.fn_803951F8(
                                                             lbl_8047CD10[lbl_8063EEE1]._0_15_2))]
                                                ._0);
                            } else {
                                fn_800BA9F0(4, lbl_803FBD28[lbl_8047CD10[lbl_8063EEE1]._0_15_2]._0);
                            }
                            fn_800599C8(2, 0, 13, 0, 3, 0);
                            fn_800599C8(3, 2, 13, 0, 1, 0);
                            fn_800599C8(1, 3, 13, 0, 0, 0);
                            quad._00[0] = quad._00[1] = quad._00[2] = quad._00[3] = quad._10[0] = quad._10[1] =
                                quad._10[2] = quad._10[3] = 0.f;
                            fn_80059A3C(4, &quad);
                            fn_800BA5EC((fn_800BA600(0) & 0xFFFFFFF0) | 5, 0);
                            fn_8015C308(14, fn_802502F4(lbl_803FBE30[lbl_8063EEDF]));
                            fn_800BA9F0(0, 0x2C9C);
                            fn_800BA9F0(1, 0x2CDD);
                            if (lbl_8063EEDF != 10) {
                                u8 part = fn_800E5A80(lbl_803FBD7C[lbl_8063EEDF]);
                                fn_8003D32C(fn_800C4CF8(-1), lbl_803FBD7C[lbl_8063EEDF], part);
                            } else {
                                Unk80058EA0_020 parts;
                                for (s32 i = 0; i < 10; i++) {
                                    parts._2[lbl_803FBD7C[i]] = fn_800E5A80(lbl_803FBD7C[i]);
                                }
                                if (player->_00010._a4 & (1 << fn_800E55A8())) {
                                    parts._0 = fn_800E5A80(-1);
                                    fn_800E9554(&parts);
                                }
                                fn_8003D3B8(fn_800C4CF8(-1), parts._2);
                            }
                            break;
                        }
                    }
                } else if (button == 4) {
                    fn_80253DB0(fn_800BA98C(0), 2, 0);
                    fn_80253DB0(fn_800BA98C(1), 4, 0);
                    fn_80253DB0(fn_800BA98C(5), 1, 0);
                    fn_800BA5B8(15);
                    fn_8005A4CC(1);
                    if (lbl_8063EEDF != 10) {
                        if ((fn_800BA600(0) & 7) == 4) {
                            fn_8003D32C(fn_800C4CF8(-1), lbl_803FBD7C[lbl_8063EEDF], 0);
                            fn_800E5A48(lbl_803FBD7C[lbl_8063EEDF], 0);
                        } else {
                            s32 first = lbl_8063CE34._30.fn_80395AA4(fn_800E55A8() * 10 + lbl_803FBD7C[lbl_8063EEDF]);
                            fn_800E5A48(lbl_803FBD7C[lbl_8063EEDF], lbl_8047CD10[lbl_8063EEE1]._0_15_2 - first);
                        }
                    } else {
                        if ((fn_800BA600(0) & 7) == 4) {
                            Unk80058EA0_020 parts;
                            fn_800E5E48(fn_800E5A80(-1), &parts);
                            for (s32 i = 0; i < 10; i++) {
                                fn_800E5A48(i, parts._2[i]);
                            }
                            fn_8003D3B8(fn_800C4CF8(-1), parts._2);
                        } else {
                            s32 page;
                            s32 first;
                            s32 last;
                            s32 row;
                            s32 i;
                            page = fn_800E55A8();
                            for (i = 0; i < 10; i++) {
                                first = lbl_8063CE34._30.fn_80395AA4(page * 10 + lbl_803FBD7C[i]);
                                last = lbl_8063CE34._30.fn_80395AD8(page * 10 + lbl_803FBD7C[i]);
                                fn_800E5A48(lbl_803FBD7C[i], 0);
                                for (row = first; row <= last; row++) {
                                    if (lbl_8063CE34._2c.fn_80395230(row) == 3) {
                                        fn_800E5A48(lbl_803FBD7C[i], row - first);
                                        break;
                                    }
                                }
                            }
                        }
                    }
                }
            } else {
                switch (button) {
                    case 1:
                        fn_80253DB0(fn_800BA98C(0), 0, 0);
                        fn_80253DB0(fn_800BA98C(1), 4, 0);
                        fn_80253DB0(fn_800BA98C(5), 2, 0);
                        fn_80253DB0(fn_800BA98C(4), 0, 0);
                        fn_800BA9F0(1, 0x2CC9);
                        lbl_8063D522 = button;
                        {
                            fn_800C54AC(TRUE, 0.f);
                            GScamera *camera = fn_800B9FF0(fn_800BA550(), 0);
                            fn_80038B8C(fn_800C4CF8(-1), &camera->_1ac);
                            if (((fn_800BA600(0) >> 8) & 0xF) == 9) {
                                GSvec rotation;
                                rotation = fn_80038A94(fn_800C4CF8(-1));
                                rotation.y -= 2.5942f;
                                fn_80038AD0(fn_800C4CF8(-1), &rotation);
                            }
                        }
                        break;
                    case 2:
                        fn_80253DB0(fn_800BA98C(1), lbl_803FBDC8[button - 1][0], 0);
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(5), 2, 0);
                        fn_80253DB0(fn_800BA98C(4), 0, 0);
                        fn_800BA9F0(1, 0x2CC5);
                        lbl_8063D522 = button;
                        break;
                    case 3:
                        fn_80253DB0(fn_800BA98C(1), lbl_803FBDC8[button - 1][0], 0);
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(5), 2, 0);
                        fn_80253DB0(fn_800BA98C(4), 0, 0);
                        fn_800BA9F0(1, 0x2CC7);
                        lbl_8063D522 = button;
                        break;
                    case 4: {
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(1), 4, 0);
                        fn_80253DB0(fn_800BA98C(5), lbl_803FBDC8[button - 1][0], 0);
                        fn_80253DB0(fn_800BA98C(4), 0, 0);
                        lbl_8063D522 = button;
                        s32 row = lbl_8063CE34._30.fn_80395AA4(fn_800E55A8() * 10 + lbl_803FBD7C[lbl_8063EEDF]) +
                                  fn_800E5A80(lbl_803FBD7C[lbl_8063EEDF]);
                        if (lbl_8063CE34._2c.fn_80395230(row) == 5 || lbl_8063EEDF == 10) {
                            fn_800BA9F0(1, 0x2CDC);
                            if (lbl_8063EEDF == 10) {
                                fn_8015C308(32, fn_802502F4(lbl_803FBD90[lbl_8047CD10[lbl_8063EEE1]._0_15_2][0]));
                            } else {
                                fn_8015C308(
                                    32,
                                    fn_802502F4(lbl_8063CE34._2c.fn_80395780(lbl_8047CD10[lbl_8063EEE1]._0_15_2)));
                            }
                        } else {
                            fn_800BA9F0(1, 0x2CDA);
                            fn_8015C308(32, fn_802502F4(lbl_8063CE34._2c.fn_80395780(row)));
                        }
                        break;
                    }
                    case 13:
                        fn_800599C8(13, 0, 0, lbl_8063D522, 0, 0);
                        fn_80253DB0(fn_800BA98C(4), 3, 0);
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(1), 4, 0);
                        fn_80253DB0(fn_800BA98C(5), 2, 0);
                        break;
                }
                if (fn_80253DE0(fn_800BA98C(4)) != 3) {
                    switch (lbl_8047CD10[lbl_8063EEE1]._0_1_0) {
                        case 0:
                            if (lbl_8063CE34._2c.fn_80395230(lbl_8063CE34._30.fn_80395AA4(
                                    fn_800E55A8() * 10 + lbl_803FBD7C[lbl_8063EEDF])) != 5) {
                                fn_800BA9F0(1, 0x2CDE);
                            } else {
                                fn_800BA9F0(1, 0x2CDB);
                            }
                            break;
                        case 1: break;
                        case 2: fn_800BA9F0(1, 0x2CDD); break;
                    }
                }
            }
            break;
        }
        case 13:
            if (fn_80253DD0(fn_800BA98C(0)) == 3) {
                fn_80253DB0(fn_800BA98C(0), 3, 0);
                fn_80253DB0(fn_800BA98C(1), 5, 0);
                fn_80253DB0(fn_800BA98C(5), 3, 0);
                fn_800BA5B8(14);
            }
            break;
        case 14:
            if (fn_80253DD0(fn_800BA98C(0)) == 3) {
                fn_80253DF0(fn_800BA98C(5), 8, 0);
                fn_80253DF0(fn_800BA98C(1), 8, 0);
                fn_800BA5B8(3);
            }
            break;
        case 15:
            if (fn_80253DD0(fn_800BA98C(5)) == 3) {
                fn_80253DB0(fn_800BA98C(0), 3, 0);
                fn_80253DB0(fn_800BA98C(1), 5, 0);
                fn_80253DB0(fn_800BA98C(5), 3, 0);
                fn_800BA5B8(16);
            }
            break;
        case 16:
            if (fn_80253DD0(fn_800BA98C(5)) == 3) {
                fn_80253DF0(fn_800BA98C(1), 8, 0);
                fn_80253DF0(fn_800BA98C(5), 8, 0);
                fn_800BA5B8(0);
                fn_800C54AC(FALSE, 0.f);
            }
            break;
    }
    return result;
}

// TODO Runs the function of the screen for one frame. Called by the scene 0x8FC.
void fn_800C2074() {
    s32 (*screens[])() = {
        fn_800C5968,
        fn_800E027C,
        fn_800CACF8,
        fn_800DD7F8,
        fn_800D7C90,
        fn_800DEC68,
        fn_800BD708,
        fn_800BBB54,
        fn_800BE000,
        fn_800DF7B0,
        fn_800D8438,
        fn_800D8F68,
        fn_800D94AC,
        fn_800D9F64,
    };
    if (fn_800BA578() >= 14 || !lbl_8063EED8) {
        return;
    }
    if (lbl_8063EED8->_2bc) {
        getMenuScene(GSmenuModule::getInstance()) = lbl_8063EED8->_2bc;
    }
    s32 key = screens[fn_800BA578()]();
    for (s32 i = 0; i < 18; i++) {
        if (fn_800C4CF8(i)) {
            fn_8003B8D4(fn_800C4CF8(i), fn_8000739C());
        }
    }
    switch (fn_800BA578()) {
        case 6:
        case 7:
        case 8: fn_800C4460(key); break;
    }
    fn_800C5944();
}

// TODO First callback of the layout 2.
void fn_800C21DC(s16 handle) {
    if (fn_800BA578() != 4) {
        fn_80253E10(handle, 4, -50.f);
    } else {
        fn_80253E10(handle, 4, 0.f);
    }
    fn_80253E10(handle, 5, 0.75f);
    fn_80253E10(handle, 6, 0.75f);
}

// TODO Second callback of the layout 8.
void fn_800C2258(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 24:
            if (fn_800BA600(0) & 0x80000000) {
                fn_80253EB4(handle, element, 1, 0);
            } else if (lbl_8063EED8->_368) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 25:
            if (fn_800BA600(0) & 0x80000000) {
                fn_80253EB4(handle, element, 1, 0);
            } else if (!lbl_8063EED8->_368) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 26:
            if (!(fn_800BA600(0) & 0x80000000)) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 8:
            switch (fn_800E5224(2, -1)) {
                case 1: element->_2 = element->_3 = element->_4 = 0x80; break;
            }
            break;
    }
}

// TODO Second callback of the layout 2.
void fn_800C23B8(s16 handle, Unk8025402C *element) {
    s32 id;
    Unk80250F18_88 *value;
    Unk80250F18_88 *text;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 3:
            fn_80253E8C(handle, element, 5, &value);
            text = value;
            text->_0 = lbl_8047CB90;
            fn_802503D8(0x2A95, lbl_8047CB90);
            text->_4.r = element->_2;
            text->_4.g = element->_3;
            text->_4.b = element->_4;
            text->_4.a = element->_5;
            text->_9 = 0x84;
            fn_80253EB4(handle, element, 2, -2);
            break;
        case 5:
            fn_80253E8C(handle, element, 5, &value);
            text = value;
            text->_0 = lbl_8047CBD0;
            fn_802503D8(0x2A96, lbl_8047CBD0);
            text->_4.r = element->_2;
            text->_4.g = element->_3;
            text->_4.b = element->_4;
            text->_4.a = element->_5;
            text->_9 = 0x84;
            fn_80253EB4(handle, element, 2, -2);
            break;
    }
}

// TODO Second callback of the layout 4.
void fn_800C24FC(s16 handle, Unk8025402C *element) {
    s32 id;
    s32 arg8;
    Unk8011C974 *rules = fn_8011C974();
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 2:
            if (fn_80162A90(0x261) == 2) {
                if (fn_80162A90(0x267) == 0) {
                    fn_80253EB4(handle, element, 2, fn_800BAA0C(0));
                } else if (fn_80162A90(0x267) == 3) {
                    fn_80253EB4(handle, element, 2, 0x51D3);
                } else if (fn_80162A90(0x265)) {
                    if (rules->_001b == 1) {
                        fn_80253EB4(handle, element, 2, 0x5242);
                    } else {
                        fn_80253EB4(handle, element, 2, 0x5182);
                    }
                } else {
                    fn_80253EB4(handle, element, 2, 0x5181);
                }
            } else {
                fn_80253EB4(handle, element, 2, fn_800BAA0C(0));
            }
            break;
        case 1:
            if (fn_800BA578() != 10 && fn_800BA578() != 12 && fn_800BA578() != 5 && fn_800BAA0C(1) != 0xFFFFFFFF) {
                fn_80253EB4(handle, element, 2, fn_800BAA0C(1));
            }
            break;
        case 4:
            switch (fn_800BA578()) {
                case 5:
                case 10:
                case 12: fn_80253EB4(handle, element, 1, 0); break;
            }
            break;
        case 5:
            switch (fn_800BA578()) {
                case 6:
                case 7:
                case 8:  break;
                default: fn_80253EB4(handle, element, 1, 0); break;
            }
            break;
        case 7:
            fn_80253E4C(fn_800BA98C(3), 8, &arg8);
            if (arg8 == 0) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
    }
}

// TODO Second callback of the layout 6.
void fn_800C2774(s16 handle, Unk8025402C *element) {
    s32 id;
    u32 message;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 1:
            switch (fn_800BA578()) {
                case 3:  message = 0x2D2F; break;
                case 5:  message = 0x2D2F; break;
                case 4:
                default: message = 0x2D2F; break;
            }
            fn_80253EB4(handle, element, 2, message);
            break;
        case 2:
            switch (fn_800BA578()) {
                case 3:  message = 0x2D32; break;
                case 5:  message = 0x2F02; break;
                case 4:
                default: message = 0x2C9F; break;
            }
            fn_80253EB4(handle, element, 2, message);
            break;
    }
}

// TODO Second callback of the layout 7.
void fn_800C2874(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 32:
            if (!(lbl_8063EECE & 0x400)) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
    }
}

// TODO Second callback of the layout 5.
void fn_800C28E4(s16 handle, Unk8025402C *element) {
    s32 id;
    u32 message;
    fn_80253E8C(handle, element, 3, &id);
    u32 kind = fn_800BA600(0);
    switch (id) {
        case 2: fn_80253EB4(handle, element, 2, fn_800BAA0C(2)); break;
        case 7:
            kind &= 7;
            if (kind == 1 || kind == 0 || kind == 5) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 6:
            kind &= 7;
            if (kind == 2) {
                message = 0x2CCA;
            } else if (kind == 3) {
                message = 0x2CCC;
            } else if (kind == 4) {
                message = 0x2CCD;
            } else {
                return;
            }
            fn_80253EB4(handle, element, 2, message);
            break;
        case 5:
            element->_24[1] = 10.f;
            fn_80253EB4(handle, element, 2, 0x43E3);
            break;
    }
}

// TODO Second callback of the layout 3, the list of which fn_800BA600 gives the first line and the number of lines.
void fn_800C2A18(s16 handle, Unk8025402C *element) {
    s32 id;
    Unk80250F18_88 *value;
    fn_80253E8C(handle, element, 3, &id);
    fn_80253E8C(handle, element, 5, &value);
    Unk80250F18_88 *text = value;
    text->_4.a = element->_5;
    text->_9 = 0x84;
    u8 count = fn_800BA600(0) >> 24;
    u32 first;
    switch (fn_80253DE0(handle)) {
        case 1:  first = count - 1 + ((fn_800BA600(0) >> 16) & 0xFF); break;
        case 0:  first = (fn_800BA600(0) >> 16) & 0xFF; break;
        default: first = count - 1 + ((fn_800BA600(0) >> 16) & 0xFF); break;
    }
    first %= count;
    u32 line = -1;
    switch (id) {
        case 9:
            line = first;
            text->_0 = lbl_8047CB90;
            break;
        case 11:
            if (count < 1) {
                return;
            }
            text->_0 = lbl_8047CBD0;
            line = (first + 1) % count;
            break;
        case 13:
            if (count < 2) {
                return;
            }
            text->_0 = lbl_8047CC10;
            line = (first + 2) % count;
            break;
        case 15:
            if (count < 3) {
                return;
            }
            text->_0 = lbl_8047CC50;
            line = (first + 3) % count;
            break;
        case 17:
            if (count < 4) {
                return;
            }
            text->_0 = lbl_8047CC90;
            line = (first + 4) % count;
            break;
        case 19:
            if (count < 5) {
                return;
            }
            text->_0 = lbl_8047CCD0;
            line = (first + 5) % count;
            break;
        case 7: fn_80253EB4(handle, element, 2, 0x2CD9); break;
    }
    if (line == 0xFFFFFFFF) {
        return;
    }
    u32 message;
    if (((fn_800BA600(0) >> 8) & 0xF) == 10) {
        message = lbl_803FBD90[lbl_8047CD10[line]._0_15_2][0];
    } else {
        message = lbl_8063CE34._2c.fn_80395780(lbl_8047CD10[line]._0_15_2);
    }
    fn_802503D8(message, const_cast<u16 *>(text->_0));
    switch (lbl_8047CD10[line]._0_1_0) {
        case 0:
            text->_4.r = 0xFF;
            text->_4.g = 0xFF;
            text->_4.b = 0;
            break;
        case 1:  text->_4.r = text->_4.g = text->_4.b = 0xFF; break;
        default: text->_4.r = text->_4.g = text->_4.b = 0x3F; break;
    }
    fn_80253EB4(handle, element, 2, -2);
}

// TODO Third callback of the layout 0.
void fn_800C2CE8(s16 handle, Unk802540F8 *element) {
    s32 id;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 0: {
            Unk80058FD4 quad;
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(1, &quad);
            break;
        }
        case 1: {
            Unk8005AF78 texCoords;
            texCoords._0[0][0] = texCoords._0[0][1] = 0.f;
            texCoords._0[1][1] = 0.f;
            texCoords._0[3][0] = 0.f;
            texCoords._0[2][1] = 1.f;
            texCoords._0[1][0] = 1.f;
            texCoords._0[3][1] = 1.f;
            texCoords._0[2][0] = 1.f;
            fn_80253F04(handle, element, 2, fn_8005A9F8(27));
            fn_80253F04(handle, element, 1, &texCoords);
            break;
        }
    }
}

// TODO Third callback of the layout 4.
void fn_800C2DC0(s16 handle, Unk802540F8 *element) {
    u32 id;
    Unk80058FD4 quad;
    s32 arg8;
    u32 index = 0;
    Unk8015F690 *object = fn_8015F690();
    fn_80253EDC(handle, element, 3, &id);
    if (id == 0) {
        switch (fn_800BA578()) {
            case 6:
            case 7:
            case 8:
                fn_80253EDC(handle, element, 6, &quad);
                fn_80059A3C(13, &quad);
                break;
        }
    } else if (id == 1) {
        switch (fn_800BAA0C(1)) {
            case 0x5168:
            case 0x516A:
                if (object->_4c == 0) {
                    fn_8015C308(15, fn_802502F4(0x2D33));
                } else if (object->_4c == 1) {
                    fn_8015C308(15, fn_802502F4(0x2D34));
                } else {
                    fn_8015C308(15, fn_802502F4(0x516C));
                    return;
                }
                return;
            case 0x2CEE:
                switch (fn_80253DE0(fn_800BA98C(13))) {
                    case 3:  index++;
                    case 2:  index++;
                    case 1:  index++;
                    case 0:  index += fn_800BA7EC(0) * 4; break;
                    default: return;
                }
                fn_8015C308(21,
                            fn_802502F4(lbl_8063CE34.speciesData.fn_80391F94(
                                BoxPokemon_GetValue(fn_800E5DEC(0, lbl_8047CE18[index]._0_7_1)->boxMon(),
                                                    MON_DATA_SPECIES,
                                                    NULL))));
                fn_8015C308(14, fn_800E5630(8, 0, lbl_8047CE18[index]._0_7_1));
                break;
        }
    } else if (id == 2) {
        fn_8015C308(33, fn_8005697C(fn_800E5DEC(fn_800BA7EC(12), lbl_8047CE18[fn_800BA7EC(11)]._0_7_1)->boxMon()));
    } else {
        if (id == 8) {
            fn_80253E4C(fn_800BA98C(3), 8, &arg8);
            if (arg8 != 0) {
                fn_80253EDC(handle, element, 6, &quad);
                s32 x = 5.f + quad._00[0];
                s32 y = quad._10[0];
                s32 width = quad._00[1] - quad._00[0];
                s32 height = quad._10[2] - quad._10[0];
                fn_80250134(0x5166, x, y, width, height, 0xFFFFFF00 | element->_0c._5);
            }
        }
        if (id == 7) {
            element->_38[4] += 3.f;
            element->_38[5] += 3.f;
            element->_38[6] += 3.f;
            element->_38[7] += 3.f;
        }
    }
}

// TODO Third callback of the layout 1.
void fn_800C3104(s16 handle, Unk802540F8 *element) {
    s32 id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 0:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(2, &quad);
            break;
        case 1:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(3, &quad);
            break;
        case 2:
            if (fn_800BA578() == 12 && fn_800BA7EC(16) == 1) {
                element->_0c._2 = element->_0c._3 = element->_0c._4 = 0x80;
            }
            break;
        case 3:
            if (fn_800BA578() == 12 && fn_800BA7EC(16) + 5 >= fn_800BA7EC(15)) {
                element->_0c._2 = element->_0c._3 = element->_0c._4 = 0x80;
            }
            break;
    }
}

// TODO Third callback of the layout 2.
void fn_800C322C(s16 handle, Unk802540F8 *element) {
    s32 id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    s32 offset = fn_800BA578() == 4;
    switch (id) {
        case 2:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(offset + 1, &quad);
            break;
        case 4:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(offset + 2, &quad);
            break;
    }
}

// TODO Third callback of the layout 5.
void fn_800C32F4(s16 handle, Unk802540F8 *element) {
    s32 id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    u32 kind = fn_800BA600(0);
    switch (id) {
        case 0: {
            fn_80253EDC(handle, element, 6, &quad);
            // Fakematch: x and y are not used, but their conversions decide the stack slots of those of case 6.
            s32 x = quad._00[0];
            s32 y = quad._10[0];
            if (x < y) {
                x = y;
            }
            break;
        }
        case 7:
            kind &= 7;
            if (kind == 1 || kind == 0 || kind == 5) {
                quad._00[0] = quad._00[1] = quad._00[2] = quad._00[3] = quad._10[0] = quad._10[1] = quad._10[2] =
                    quad._10[3] = 0.f;
            } else {
                fn_80253EDC(handle, element, 6, &quad);
            }
            fn_80059A3C(4, &quad);
            break;
        case 6:
            if ((fn_800BA600(0) & 7) == 1) {
                fn_80253EDC(handle, element, 6, &quad);
                fn_80250134(0x2CCB,
                            quad._00[0],
                            quad._10[0],
                            quad._00[1] - quad._00[0],
                            quad._10[2] - quad._10[0],
                            0xFFFFFF00 | element->_0c._5);
            } else if ((fn_800BA600(0) & 7) == 5) {
                fn_80253EDC(handle, element, 6, &quad);
                u32 color = 0xFFFFFF00 | element->_0c._5;
                fn_8015C308(15, fn_802502F4(fn_800BAA0C(4)));
                fn_80250134(0x5167,
                            quad._00[0],
                            quad._10[0],
                            quad._00[1] - quad._00[0],
                            quad._10[2] - quad._10[0],
                            color);
            }
            break;
        case 1: {
            fn_80253EDC(handle, element, 6, &quad);
            u32 color = 0xFFFFFF00 | element->_0c._5;
            fn_8015C308(81, fn_802502F4(fn_800BAA0C(3)));
            fn_802501AC(fn_802502F4(0x2DF3),
                        1,
                        quad._00[0],
                        quad._10[0],
                        quad._00[1] - quad._00[0],
                        quad._10[2] - quad._10[0],
                        color);
            break;
        }
    }
}

// TODO Draws a message in the middle of an element, lit when its bit of lbl_8063EECE is set. The last one is hidden
// otherwise. Made up: the registers of fn_800C35C8 show an inline function.
static inline void drawMessage(s16 handle, Unk802540F8 *element, u32 message, s32 bit, Unk80058FD4 &quad) {
    fn_80253EDC(handle, element, 6, &quad);
    s32 height;
    s32 width;
    width = quad._00[1] - quad._00[0];
    height = quad._10[2] - quad._10[0];
    s32 x = (s32)quad._00[0] + (s32)((quad._00[1] - quad._00[0] - (u16)fn_80250398(message, 1, 0)) / 2.f);
    s32 y = quad._10[0];
    u32 color;
    if (lbl_8063EECE & (1 << bit)) {
        color = 0xFFFFFF00 | element->_0c._5;
    } else {
        color = 0x40404000 | element->_0c._5;
        if (bit == 10) {
            return;
        }
    }
    fn_80250134(message, x, y, width, height, color);
}

// TODO Third callback of the layout 7. lbl_8063EECE has one bit for each of its 11 messages.
void fn_800C35C8(s16 handle, Unk802540F8 *element) {
    u32 id;
    Unk80058FD4 quad;
    s32 bit;
    u32 message;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 1:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(2, &quad);
            return;
        case 2:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(3, &quad);
            return;
        case 3:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(4, &quad);
            return;
        case 4:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(5, &quad);
            return;
        case 5:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(6, &quad);
            return;
        case 6:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(7, &quad);
            return;
        case 7:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(8, &quad);
            return;
        case 8:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(9, &quad);
            return;
        case 9:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(10, &quad);
            return;
        case 10:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(11, &quad);
            return;
        case 11:
            if (lbl_8063EECE & 0x400) {
                fn_80253EDC(handle, element, 6, &quad);
                fn_80059A3C(12, &quad);
            }
            return;
        case 13:
            bit = 0;
            message = 0x2CAE;
            break;
        case 15:
            bit = 1;
            message = 0x2CAF;
            break;
        case 17:
            bit = 2;
            message = 0x2CB0;
            break;
        case 19:
            bit = 3;
            message = 0x2CB1;
            break;
        case 21:
            bit = 4;
            message = 0x2CB2;
            break;
        case 23:
            bit = 5;
            message = 0x2CB3;
            break;
        case 25:
            bit = 6;
            message = 0x2CB4;
            break;
        case 27:
            bit = 7;
            message = 0x2CB5;
            break;
        case 29:
            bit = 8;
            message = 0x2CB6;
            break;
        case 31:
            bit = 9;
            message = 0x2CB7;
            break;
        case 33:
            bit = 10;
            message = 0x2CB8;
            break;
        default: return;
    }
    drawMessage(handle, element, message, bit, quad);
}

// TODO Third callback of the layout 3.
void fn_800C3948(s16 handle, Unk802540F8 *element) {
    u32 id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    u32 count = fn_800BA600(0) >> 24;
    switch (id) {
        case 0:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(4, &quad);
            break;
        case 1:
            if (count >= 2) {
                fn_80253EDC(handle, element, 6, &quad);
                fn_80059A3C(5, &quad);
            }
            break;
        case 2:
            if (count >= 3) {
                fn_80253EDC(handle, element, 6, &quad);
                fn_80059A3C(6, &quad);
            }
            break;
        case 3:
            if (count >= 4) {
                fn_80253EDC(handle, element, 6, &quad);
                fn_80059A3C(7, &quad);
            }
            break;
        case 4:
            if (count >= 5) {
                fn_80253EDC(handle, element, 6, &quad);
                fn_80059A3C(8, &quad);
            }
            break;
        case 9:
        case 11:
        case 13:
        case 15:
        case 17:
        case 19: {
            fn_80253EDC(handle, element, 6, &quad);
            fn_8015C308(16, element->_78._0);
            u32 textWidth = (u16)fn_80250398(0x3F3, 1, 0);
            quad._00[0] -= 100.f;
            quad._00[1] += 100.f;
            s16 width = quad._00[1] - quad._00[0];
            s16 height = quad._10[2] - quad._10[0];
            s32 x = quad._00[0] + (width - textWidth) / 2;
            s32 y = quad._10[0];
            u32 color = element->_78._4.r << 24;
            color |= element->_78._4.g << 16;
            color |= element->_78._4.b << 8;
            color |= element->_78._4.a;
            fn_80250134(0x3F3, x, y, width, height, color);
            element->_08 = 0;
            break;
        }
    }
}

// TODO Third callback of the layout 8.
void fn_800C3B7C(s16 handle, Unk802540F8 *element) {
    u32 color;
    s32 x;
    s32 y;
    s32 width;
    s32 height;
    u32 message;
    s32 row;
    u32 id;
    Unk80058FD4 quad;
    s32 trainer = fn_800E55D4();
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 0:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(2, &quad);
            return;
        case 1:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(3, &quad);
            return;
        case 2:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(4, &quad);
            return;
        case 6: {
            fn_80253EDC(handle, element, 6, &quad);
            width = quad._00[1] - quad._00[0];
            height = quad._10[2] - quad._10[0];
            x = quad._00[0];
            y = quad._10[0];
            color = 0xFFFFFF00 | element->_0c._5;
            fn_802501AC(fn_802502F4(0x2CD4), 1, x + 2, y + 2, width, height, element->_0c._5);
            fn_802501AC(fn_802502F4(0x2CD4), 1, x, y, width, height, color);
            fn_8015C308(33, fn_802502F4(0x2CD4));
            x += (u16)fn_80250398(0x3FF, 1, 0);
            fn_8015C308(30, fn_800E59B8(0, 0));
            fn_802501AC(fn_802502F4(0x2CD5), 1, x + 10, y + 2, width, height, element->_0c._5);
            fn_802501AC(fn_802502F4(0x2CD5), 1, x + 8, y, width, height, color);
            break;
        }
        case 9: {
            fn_80253EDC(handle, element, 6, &quad);
            width = quad._00[1] - quad._00[0];
            height = quad._10[2] - quad._10[0];
            x = quad._00[0];
            y = quad._10[0];
            color = 0xFFFFFF00 | element->_0c._5;
            fn_802501AC(fn_802502F4(0x2CD6), 1, x + 2, y + 2, width, height, element->_0c._5);
            fn_802501AC(fn_802502F4(0x2CD6), 1, x, y, width, height, color);
            fn_8015C308(15, fn_802502F4(0x2CD6));
            u32 textSize = fn_80250398(0x3F9, 1, 0);
            u8 trainerRow = fn_800BB9F0(trainer);
            u8 trainerColor = fn_800BB9D4(trainer);
            const u16 *text = fn_802502F4(lbl_803FBD28[trainerRow]._2[trainerColor]);
            x += (u16)textSize;
            fn_802501AC(text, 1, x + 4, y + 2, width, height, element->_0c._5);
            fn_802501AC(text, 1, x + 2, y, width, height, color);
            break;
        }
        case 12: {
            fn_80253EDC(handle, element, 6, &quad);
            width = quad._00[1] - quad._00[0];
            height = quad._10[2] - quad._10[0];
            x = quad._00[0];
            y = quad._10[0];
            color = 0xFFFFFF00 | element->_0c._5;
            fn_802501AC(fn_802502F4(0x2CD7), 1, x + 2, y + 2, width, height, element->_0c._5);
            fn_802501AC(fn_802502F4(0x2CD7), 1, x, y, width, height, color);
            break;
        }
    }
    fn_80253EDC(handle, element, 6, &quad);
    width = quad._00[1] - quad._00[0];
    height = quad._10[2] - quad._10[0];
    x = quad._00[0];
    y = quad._10[0];
    color = 0xFFFFFF00 | element->_0c._5;
    s32 page = fn_800E55A8();
    if (fn_800BA600(0) & 0x80000000) {
        if (id == 23) {
            switch (page) {
                case 0: message = 0x1643; break;
                case 1: message = 0x1644; break;
                case 2: message = 0x1645; break;
                case 3: message = 0x1646; break;
                case 4: message = 0x1647; break;
                case 5: message = 0x1648; break;
            }
            fn_802501AC(fn_802502F4(message), 1, x + 2, y + 2, width, height, element->_0c._5);
            fn_802501AC(fn_802502F4(message), 1, x, y, width, height, color);
        }
        return;
    }
    f32 start = lbl_8063EED8->_364;
    if (fn_8015F7A0() - start >= 3.0) {
        lbl_8063EED8->_364 = fn_8015F7A0();
        lbl_8063EED8->_368 ^= true;
    }
    bool second = lbl_8063EED8->_368;
    s32 line;
    switch (id) {
        case 13:
            line = 0;
            if (second) {
                return;
            }
            break;
        case 14:
            line = 1;
            if (!second) {
                return;
            }
            break;
        case 15:
            line = 2;
            if (second) {
                return;
            }
            break;
        case 16:
            line = 3;
            if (!second) {
                return;
            }
            break;
        case 17:
            line = 4;
            if (second) {
                return;
            }
            break;
        case 18:
            line = 5;
            if (!second) {
                return;
            }
            break;
        case 19:
            line = 6;
            if (second) {
                return;
            }
            break;
        case 20:
            line = 7;
            if (!second) {
                return;
            }
            break;
        case 21:
            line = 8;
            if (second) {
                return;
            }
            break;
        case 22:
            line = 9;
            if (!second) {
                return;
            }
            break;
        default: return;
    }
    row = lbl_8063CE34._30.fn_80395AA4(page * 10 + lbl_803FBD7C[line]) + fn_800E5A80(lbl_803FBD7C[line]);
    if (lbl_8063CE34._2c.fn_80395230(row) == 5) {
        return;
    }
    fn_802501AC(fn_802502F4(lbl_8063CE34._2c.fn_80395780(row)), 2, x + 2, y + 2, width, height, element->_0c._5);
    fn_802501AC(fn_802502F4(lbl_8063CE34._2c.fn_80395780(row)), 2, x, y, width, height, color);
}

// TODO Callback that fn_800BA028 gives to fn_80253F54: reads the first Wii Remote for the frame.
void fn_800C42C0() {
    Unk800513B8 menu;
    GSinputDevice *device = GSinput::getDevice(0);
    lbl_8063EED8->_2c0 = menu.fn_80051E3C();
    lbl_8063EED8->_2c4 = lbl_8063EED8->_2c8;
    lbl_8063EED8->_2c8 = menu.fn_80051CEC();
    lbl_8063EED8->_2cc = device->mSamplingBufs[0];
    fn_8005A44C();
    fn_800D13FC();
    fn_800C5940();
}

// TODO Name: the scene of a trainer model.
static inline GSscene *getScene(const Unk80036F88 *object) {
    return object->_C00;
}

// TODO Turns the trainer model and moves the camera with the Wii Remote. key is the button that the screen returns.
// TODO Does not match yet: mHomeMenuActive is loaded twice, because GSvideo::_unkCondition1 is not const.
void fn_800C4460(s32 key) {
    Unk800513B8 menu;
    u32 buttons = fn_80059A6C(0x40000000, 0, 0, 1);
    Unk8015F690 *object = fn_8015F690();
    GSrender *render = GSrender::sInstance;
    if (render->getHomeMenuActive() || render->_unkCondition1()) {
        return;
    }
    if (!fn_800C4CF8(-1)) {
        return;
    }
    fn_800C4B54(37, 104, 209, 271, -1);
    u16 button = key;
    if (object->_4c == 2) {
        if (button == 13 || button == 14) {
            fn_800BA9F0(1, 0x2CE0);
        }
    } else {
        if (button == 13 || button == 14) {
            fn_800BA9F0(1, 0x2CDF);
        }
        if (menu.fn_80051954(0).x >= 37.f && menu.fn_80051954(0).x < 246.f && menu.fn_80051954(0).y >= 104.f &&
            menu.fn_80051954(0).y <= 375.f) {
            if (lbl_8063EEE4[0] < 2) {
                lbl_8063EEE4[0]++;
            }
        } else if (lbl_8063EEE4[0] > 0) {
            lbl_8063EEE4[0]--;
        }
    }
    GScamera *camera = fn_800B9FF0(fn_800BA550(), 0);
    if (fn_80253DE0(fn_800BA98C(4)) == 3) {
        GSvec rotation;
        rotation = fn_80038A94(fn_800C4CF8(-1));
        if (object->_4c == 2) {
            if (buttons & 0x800) {
                rotation.y += 0.05f;
                fn_80038AD0(fn_800C4CF8(-1), &rotation);
            } else if (buttons & 0x100) {
                rotation.y -= 0.05f;
                fn_80038AD0(fn_800C4CF8(-1), &rotation);
            } else if (buttons & 0x2) {
                if (lbl_8063EEE3 < 30) {
                    lbl_8063EEE3++;
                }
                fn_800C54AC(TRUE, lbl_8063EEE3 / 30.f);
            } else if (buttons & 0x1) {
                if (fn_800BA578() == 8 && fn_800BA5CC() == 12) {
                    if (lbl_8063EEE3 > -30) {
                        lbl_8063EEE3--;
                    }
                } else if (lbl_8063EEE3 > 0) {
                    lbl_8063EEE3--;
                }
                fn_800C54AC(TRUE, lbl_8063EEE3 / 30.f);
            }
        } else {
            if (!(lbl_8063EED8->_2c0 < 0.15f && lbl_8063EED8->_2c0 > -0.15f)) {
                if (lbl_8063EED8->_2c0 > 0.85f) {
                    rotation.y += 0.1f;
                } else if (lbl_8063EED8->_2c0 < -0.85f) {
                    rotation.y -= 0.1f;
                } else if (lbl_8063EED8->_2c0 >= 0.15f) {
                    rotation.y += 0.1f * ((lbl_8063EED8->_2c0 - 0.15f) / 0.7f);
                } else if (lbl_8063EED8->_2c0 <= -0.15f) {
                    rotation.y += 0.1f * ((0.15f + lbl_8063EED8->_2c0) / 0.7f);
                }
            }
            fn_80038AD0(fn_800C4CF8(-1), &rotation);
            u32 mask = object->_4c == 0 ? 0x800 : 0x400;
            if (buttons & mask) {
                f32 z = lbl_8063EED8->_2cc.acc.z;
                f32 y = -lbl_8063EED8->_2cc.acc.y;
                if (z < 0.f && y > 0.f) {
                    if (lbl_8063EEE3 < 30) {
                        lbl_8063EEE3++;
                    }
                } else if (z > 0.f && y > 0.f) {
                    if (fn_800BA578() == 8 && fn_800BA5CC() == 12) {
                        if (lbl_8063EEE3 > -30) {
                            lbl_8063EEE3--;
                        }
                    } else if (lbl_8063EEE3 > 0) {
                        lbl_8063EEE3--;
                    }
                }
            }
            fn_800C54AC(TRUE, lbl_8063EEE3 / 30.f);
        }
    } else {
        if (fn_800387E0(fn_800C4CF8(-1)).x != 500.f &&
            (fn_80253DE0(fn_800BA98C(0)) == 0 || fn_80253DE0(fn_800BA98C(0)) == 1)) {
            lbl_8063EEE4[1] = 0;
            lbl_8063EEE3 = 0;
            if (fn_800BA578() != 8 || fn_800BA5CC() != 12) {
                fn_800C54AC(FALSE, 0.f);
                fn_80038B8C(fn_800C4CF8(-1), &camera->_1ac);
            }
        } else if (fn_800BA578() != 8 || fn_800BA5CC() != 12) {
            fn_80038B8C(fn_800C4CF8(-1), &camera->_1ac);
        }
    }
}

// TODO Creates the scene of the object from the file of that index, unless it exists.
void fn_800C4AD4(u32 index) {
    if (lbl_8063EED8->_2bc) {
        return;
    }
    GSsceneData *data = static_cast<GSsceneData *>(fn_800BA9CC(index));
    fn_801E34DC(data, reinterpret_cast<u32>(data));
    lbl_8063EED8->_2bc = new GSscene(data);
}

// TODO Name: the rectangle that the object is drawn in.
static inline void setObjectScissor(GSobject *object, u16 x, u16 y, u16 width, u16 height) {
    engineMember<u16>(object, 0x14C) = x;
    engineMember<u16>(object, 0x14E) = y;
    engineMember<u16>(object, 0x150) = width;
    engineMember<u16>(object, 0x152) = height;
    engineMember<u16>(object, 0xDC) |= 0x100;
}

// TODO Sets the part of the screen where a trainer model is drawn. The rectangle is given for a 4:3 screen.
void fn_800C4B54(u16 x, u16 y, u16 width, u16 height, s32 index) {
    if (GSrender::sInstance->get_7a()) {
        f32 left = u16tof32(x);
        f32 right = left + u16tof32(width);
        left = 320.f + 1.0625f * (left - 320.f) / 1.334375f;
        right = 320.f + 1.0625f * (right - 320.f) / 1.334375f;
        x = f32tou16(0.5f + left);
        width = f32tou16(0.5f + (right - left));
        f32 top = u16tof32(y);
        f32 bottom = top + u16tof32(height);
        top = 1.0625f * (top - 15.f);
        bottom = 1.0625f * (bottom - 15.f);
        y = f32tou16(0.5f + top);
        height = f32tou16(0.5f + (bottom - top));
    }
    GSscene *scene = getScene(fn_800C4CF8(index));
    if (scene) {
        s32 count = scene->getObjectCount();
        for (s32 i = 0; i < count; i++) {
            GSobject *object = scene->getObject(i);
            if (object) {
                setObjectScissor(object, x, y, width, height);
            }
        }
        fn_8003FE04(&fn_800C4CF8(index)->_51C._008, x, y, width, height);
    }
}

// TODO The trainer model of that index, or the current one when it is negative.
Unk80036F88 *fn_800C4CF8(s32 index) {
    if (index < 0) {
        return lbl_8063EED8->_0d4[fn_800E55D4()];
    }
    if (index < 18) {
        return lbl_8063EED8->_0d4[index];
    }
    return NULL;
}

// TODO Creates the model of a trainer in a color, unless it exists. The parts are the default ones when trainer is
// NULL.
void fn_800C4D54(s32 id, u32 arg1, u8 color, Unk80058EA0_020 *trainer) {
    Unk80058EA0_020 defaultParts;
    Unk80058EA0_020 *parts;
    if (!trainer) {
        fn_800E5E48(id, &defaultParts);
        parts = &defaultParts;
    } else {
        parts = trainer;
        trainer->_0 = id;
    }
    s32 index = fn_800BB9C8(lbl_8063CE34._28.fn_80395E38(id), color);
    if (!lbl_8063EED8->_0d4[index]) {
        Unk80036F88 *object = fn_8003E1BC(fn_8003E15C());
        fn_8003D304(object, parts, arg1, color);
        fn_8003D48C(object, TRUE);
        lbl_8063EED8->_0d4[index] = object;
    }
}

// TODO Name: an object of a part of a trainer model.
static inline GSobject *getPartObject(Unk8003E910 *parts, u16 slot, u16 index) {
    if (slot < 10 && index < 5) {
        return parts->_018[slot]._0C[index]._14;
    }
    return NULL;
}

// The animation of each row of lbl_8063CE34._28, when _544_0 of the team is set and when it is not.
/* 0x80416290 */ static u16 lbl_80416290[][2] = {
    {6, 8},
    {6, 8},
    {6, 8},
    {6, 8},
    {6, 8},
    {6, 8}
};

// TODO Name: the row of lbl_8063CE34._28 of the trainer of a team.
static inline s32 getTrainerRow(const Unk80058EA0 *team) {
    return lbl_8063CE34._28.fn_80395E38(team->_000._020._0);
}

// TODO Draws the trainer of a team into texture, then frees its model.
void fn_800C4E14(u32 index, GStexture *texture) {
    Unk80036F88 *object;
    u8 unlocked = 0;
    Unk8015F6E0 *save = fn_8015F6E0();
    Unk80058EA0 *team = fn_800E5AD0(index);
    if (!team->_545_4 && team->_545_7_6 != 1) {
        return;
    }
    Unk80058EA0_020 parts;
    parts = team->_000._020;
    switch (team->_545_7_6) {
        case 0:
        case 1: unlocked = save->_00010._a4; break;
        case 2:
        case 3: unlocked = team->_548._a4; break;
    }
    s32 row = getTrainerRow(team);
    s32 id = fn_800BB9C8(row, team->_000._1ee);
    if (unlocked & (1 << row)) {
        fn_800E9554(&parts);
        team->_000._020 = parts;
    }
    object = lbl_8063EED8->_0d4[id];
    if (!object) {
        object = fn_8003E1BC(fn_8003E15C());
        fn_8003D304(object, &parts, 0, team->_000._1ee);
        fn_8003D48C(object, TRUE);
        fn_8003B8D4(object, fn_8000739C());
        GSmenuModule::fn_80203950(object->_C04);
        GSvec position(0.f, 0.f, 0.f);
        fn_8003881C(object, &position);
        object->_00 &= ~0x20000;
        lbl_8063EED8->_0d4[id] = object;
    } else {
        fn_8003D3B8(object, parts._2);
        fn_8003B8D4(object, fn_8000739C());
    }
    if (row >= 0 && row < 6) {
        const u16 *animations = lbl_80416290[row];
        fn_80039090(object, team->_544_0 ? animations[0] : animations[1], 0.f);
    }
    Unk8003E910 *slots = &object->_51C._008;
    for (s32 i = 0; i < 50; i++) {
        GSobject *part = getPartObject(slots, i / 5, i % 5);
        if (part) {
            GSmenuModule::fn_80203950(part);
        }
    }
    fn_800C51EC(object, lbl_8063EED0, texture, lbl_8063EED8->_2bc, team->_544_0 == 0);
    GSthreadManager::sInstance->sleepCurrentThread();
    if (lbl_8063EED8->_0d4[id]) {
        fn_8003E238(fn_8003E15C(), lbl_8063EED8->_0d4[id]);
        lbl_8063EED8->_0d4[id] = NULL;
    }
}

// TODO Frees a trainer model of the object.
void fn_800C516C(Unk80036F88 *object) {
    if (!object) {
        return;
    }
    for (s32 i = 0; i < 18; i++) {
        if (object == lbl_8063EED8->_0d4[i]) {
            fn_8003E238(fn_8003E15C(), lbl_8063EED8->_0d4[i]);
            lbl_8063EED8->_0d4[i] = NULL;
        }
    }
}

// The background color of fn_800C51EC as an RGB5A3 texel.
static const u16 TEXEL_MAGENTA = 0xFC1F;

// TODO Draws a trainer model into arg1 on magenta, then copies the middle to arg2 with the magenta made transparent.
void fn_800C51EC(Unk80036F88 *object, GStexture *arg1, GStexture *arg2, GSscene *scene, BOOL arg4) {
    GXColor clearColor;
    clearColor.r = 0xFF;
    clearColor.g = 0;
    clearColor.b = 0xFF;
    clearColor.a = 0xFF;
    static GScamera camera;
    if (!object || !arg2 || !arg1 || !scene) {
        return;
    }
    GSvec target(0.f, 0.f, 0.f);
    GSvec eye;
    eye.x = 0.f;
    eye.y = 0.f;
    if (arg4) {
        eye.z = 12.3579f;
    } else {
        eye.z = 20.f;
    }
    camera.setLookAt(eye, GSmath::sYAxis, target);
    if ((camera._104 & CAMERA_PROJECTION_MASK) == GS_CAMERA_PERSPECTIVE) {
        camera._16c = 1.28f;
        camera._104 |= CAMERA_FLAG_PROJECTION_DIRTY;
    }
    setFovY(&camera, 24.f);
    fn_8003D9FC(object, arg1, &camera, scene, clearColor);
    u16 *source = reinterpret_cast<u16 *>(fn_8023E434(arg1, 0));
    u16 *destination = reinterpret_cast<u16 *>(fn_8023E434(arg2, 0));
    u16 x;
    u16 y;
    for (y = 0; y < arg2->mHeight; y += 4) {
        for (x = 0; x < 38; x++) {
            u16 *from = source + (x + 19) * 16 + y * arg1->mWidth;
            u16 *to = destination + x * 16 + y * arg2->mWidth;
            for (s32 i = 0; i < 16; i++) {
                if (from[i] != TEXEL_MAGENTA) {
                    to[i] = from[i];
                } else {
                    to[i] = 0;
                }
            }
        }
    }
    arg1->flush();
    arg2->flush();
}

// The points that the camera of fn_800C54AC looks at, for each row of lbl_8063CE34._28.
/* 0x804162A8 */ static Vec lbl_804162A8[][6] = {
    {
     {3.2626f, -4.4574f, -44.3015f},
     {4.5572f, 7.5068f, -39.9034f},
     {2.8686f, -2.9136f, -42.06f},
     {3.3838f, -4.8661f, -44.1301f},
     {3.5685f, 8.1026f, -42.4238f},
     {3.0675f, -5.6993f, -42.4684f},
     },
    {
     {2.2797f, -6.8522f, -50.013f},
     {3.0705f, 6.7458f, -49.4974f},
     {1.9349f, -16.2561f, -39.8949f},
     {2.4444f, -7.2627f, -49.5471f},
     {2.4473f, -9.9063f, -42.2828f},
     {1.844f, -12.8488f, -48.0561f},
     },
    {
     {3.7797f, 12.8988f, -45.4127f},
     {3.7797f, 14.8817f, -45.4127f},
     {3.0391f, 16.1071f, -45.4127f},
     {3.7342f, 12.4556f, -45.4127f},
     {2.9501f, 14.3571f, -45.4127f},
     {3.2266f, 11.0427f, -45.4127f},
     },
    {
     {1.9577f, 12.6223f, -56.5831f},
     {2.577f, 15.4802f, -53.1455f},
     {1.6603f, 16.2264f, -54.1171f},
     {2.4463f, 12.6753f, -54.0357f},
     {1.9236f, 14.1809f, -52.9372f},
     {1.7361f, 11.0427f, -54.9391f},
     },
    {
     {4.1055f, 10.3799f, -43.5732f},
     {4.8109f, 13.0048f, -37.6718f},
     {4.5714f, 12.323f, -35.793f},
     {3.7664f, 9.1999f, -43.5732f},
     {4.218f, 11.9271f, -37.6717f},
     {3.6983f, 7.0143f, -43.5732f},
     },
    {
     {2.3517f, 9.7757f, -53.6206f},
     {3.2901f, 11.9442f, -48.7967f},
     {3.0145f, 12.1583f, -46.8535f},
     {2.9558f, 9.0939f, -49.3913f},
     {2.1177f, 12.0824f, -51.8383f},
     {2.2513f, 8.2795f, -53.1754f},
     },
    {
     {4.5922f, 8.181f, -40.5697f},
     {4.3488f, 9.0143f, -40.7553f},
     {6.6622f, 11.2453f, -27.7514f},
     {4.4028f, 8.1999f, -40.5696f},
     {4.8828f, 9.698f, -40.7552f},
     {4.7759f, 6.6052f, -40.7212f},
     },
    {
     {2.4861f, 8.181f, -52.1946f},
     {2.7276f, 9.0863f, -49.706f},
     {5.2096f, 11.6525f, -38.2382f},
     {3.041f, 8.4082f, -49.4957f},
     {4.256f, 9.7377f, -47.204f},
     {3.5448f, 6.6544f, -49.1397f},
     },
    {
     {6.8024f, 4.9499f, -25.2083f},
     {6.5478f, 5.1337f, -25.5034f},
     {6.8024f, 4.9499f, -25.2083f},
     {5.6982f, 4.2264f, -30.248f},
     {6.5478f, 5.1336f, -25.5034f},
     {6.8024f, 4.9499f, -25.2083f},
     },
    {
     {4.8536f, 4.198f, -37.964f},
     {5.436f, 5.1962f, -33.6171f},
     {4.4141f, 6.1942f, -38.0378f},
     {4.5505f, 3.8457f, -39.1703f},
     {5.1027f, 5.9954f, -35.6569f},
     {4.8536f, 4.198f, -37.964f},
     },
    {
     {6.8024f, 4.9499f, -25.2083f},
     {5.3072f, 4.1015f, -33.6154f},
     {6.8024f, 4.9499f, -25.2083f},
     {6.344f, 4.8248f, -26.8787f},
     {6.4378f, 3.6848f, -32.8369f},
     {4.6792f, 3.4612f, -36.8106f},
     },
    {
     {5.7609f, -7.8964f, -31.4234f},
     {5.0042f, -20.0074f, -29.0585f},
     {7.6353f, -16.6685f, -23.8633f},
     {5.755f, -15.3499f, -28.0505f},
     {6.1481f, -14.8977f, -31.4399f},
     {3.8497f, -25.2159f, -35.1125f},
     },
    {
     {10.2286f, 7.8837f, -3.1493f},
     {11.7694f, 9.0712f, 6.6596f},
     {11.6615f, 8.9881f, 5.973f},
     {9.8742f, 7.6106f, -5.4053f},
     {11.3996f, 8.7862f, 4.3055f},
     {8.8573f, 6.8268f, -11.879f},
     },
    {
     {3.3233f, 13.0067f, -48.3859f},
     {5.0289f, 14.537f, -37.3556f},
     {4.4928f, 13.6907f, -35.383f},
     {3.6677f, 11.8909f, -45.8657f},
     {3.534f, 13.591f, -42.1189f},
     {2.933f, 10.7586f, -47.5854f},
     },
};
// The places of that camera, in the same order.
/* 0x80416698 */ static Vec lbl_80416698[][6] = {
    {
     {3.2626f, 21.9404f, 18.6578f},
     {4.5572f, 20.3324f, 27.151f},
     {2.8686f, 26.2676f, 19.6584f},
     {3.3838f, 21.5316f, 18.8291f},
     {3.5685f, 20.9282f, 24.6305f},
     {3.0675f, 20.6984f, 20.4908f},
     },
    {
     {2.2797f, 19.5457f, 12.9462f},
     {3.0705f, 19.5713f, 17.557f},
     {1.9349f, 27.6929f, 12.3467f},
     {2.4444f, 19.135f, 13.4121f},
     {2.4473f, 26.0888f, 15.7268f},
     {1.844f, 18.8959f, 12.3838f},
     },
    {
     {3.7797f, 12.8988f, 22.857f},
     {3.7797f, 14.8817f, 22.8569f},
     {3.0391f, 16.1071f, 22.8569f},
     {3.7342f, 12.4556f, 22.8569f},
     {2.9501f, 14.3571f, 22.8569f},
     {3.2266f, 11.0427f, 22.8569f},
     },
    {
     {1.9577f, 12.6223f, 11.6866f},
     {2.577f, 15.4802f, 15.1241f},
     {1.6603f, 16.2264f, 14.1525f},
     {2.4463f, 12.6753f, 14.2339f},
     {1.9236f, 14.1809f, 15.3324f},
     {1.7361f, 11.0427f, 13.3305f},
     },
    {
     {4.1055f, 10.3799f, 24.6965f},
     {4.8109f, 13.0048f, 30.5982f},
     {4.5714f, 12.323f, 32.4766f},
     {3.7664f, 9.1999f, 24.6964f},
     {4.218f, 11.9271f, 30.5981f},
     {3.6983f, 7.0143f, 24.6964f},
     },
    {
     {2.3517f, 9.7757f, 14.6491f},
     {3.2901f, 11.9442f, 19.4732f},
     {3.0145f, 12.1583f, 21.4161f},
     {2.9558f, 9.0939f, 18.8783f},
     {2.1177f, 12.0824f, 16.4316f},
     {2.2513f, 8.2795f, 15.0942f},
     },
    {
     {4.5922f, 8.181f, 27.7f},
     {4.3488f, 9.0143f, 27.5146f},
     {6.6622f, 11.2453f, 40.5182f},
     {4.4028f, 8.1999f, 27.7f},
     {4.8828f, 9.698f, 27.5145f},
     {4.7759f, 6.6052f, 27.5484f},
     },
    {
     {2.4861f, 8.181f, 16.0751f},
     {2.7276f, 9.0863f, 18.5639f},
     {5.2096f, 11.6525f, 30.0314f},
     {3.041f, 8.4082f, 18.7739f},
     {4.256f, 9.7377f, 21.0658f},
     {3.5448f, 6.6544f, 19.1299f},
     },
    {
     {6.8024f, 4.9499f, 43.0614f},
     {6.5478f, 5.1337f, 42.7665f},
     {6.8024f, 4.9499f, 43.0614f},
     {5.6982f, 4.2264f, 38.0216f},
     {6.5478f, 5.1336f, 42.7664f},
     {6.8024f, 4.9499f, 43.0614f},
     },
    {
     {4.8536f, 4.198f, 30.3057f},
     {5.436f, 5.1962f, 34.6528f},
     {4.4141f, 6.1942f, 30.2318f},
     {4.5505f, 3.8457f, 29.0993f},
     {5.1027f, 5.9954f, 32.6129f},
     {4.8536f, 4.198f, 30.3057f},
     },
    {
     {6.8024f, 4.9499f, 43.0614f},
     {5.3072f, 4.1015f, 34.6545f},
     {6.8024f, 4.9499f, 43.0614f},
     {6.344f, 4.8248f, 41.3909f},
     {6.4378f, 3.6848f, 35.4328f},
     {4.6792f, 3.4612f, 31.459f},
     },
    {
     {5.7609f, 10.9937f, 34.1808f},
     {5.0042f, 19.8382f, 26.3771f},
     {4.2394f, 23.1933f, 31.4561f},
     {5.755f, 18.8501f, 31.035f},
     {6.1481f, 16.7035f, 29.0756f},
     {3.8497f, 15.3847f, 19.7722f},
     },
    {
     {10.2286f, 7.8837f, 65.1205f},
     {11.7694f, 9.0712f, 74.9296f},
     {11.6615f, 8.9881f, 74.2429f},
     {9.8742f, 7.6106f, 62.8644f},
     {11.3996f, 8.7862f, 72.5754f},
     {8.8573f, 6.8268f, 56.3904f},
     },
    {
     {3.3233f, 13.0067f, 19.8838f},
     {5.0289f, 14.537f, 30.9143f},
     {4.4928f, 13.6907f, 32.8868f},
     {3.6677f, 11.8909f, 22.404f},
     {3.534f, 13.591f, 26.1509f},
     {2.933f, 10.7586f, 20.6839f},
     },
};

// TODO Name: a point between the same row of two poses.
static inline void interpolatePose(GSvec *result, const Vec poses[][6], s32 from, s32 to, s32 row, f32 t) {
    result->x = poses[from][row].x + t * (poses[to][row].x - poses[from][row].x);
    result->y = poses[from][row].y + t * (poses[to][row].y - poses[from][row].y);
    result->z = poses[from][row].z + t * (poses[to][row].z - poses[from][row].z);
}

// TODO Places the camera of the scene for the current trainer. arg1 goes from the pose of the screen to the next one,
// or to the pose 12 when it is negative. arg0 is not used.
void fn_800C54AC(BOOL arg0, f32 arg1) {
    u8 row = fn_800E55A8();
    Vec poses[2] = {
        {11.49f, 8.79f,  7.62f},
        { 9.48f, 8.04f, 75.85f}
    };
    GSvec target;
    GSvec eye;
    GScamera *camera = fn_800B9FF0(fn_800BA550(), 0);
    if (!camera) {
        return;
    }
    if (fn_800BA578() == 7) {
        target = poses[0];
        eye = poses[1];
        camera->setLookAt(eye, GSmath::sYAxis, target);
        return;
    }
    if (fn_800BA578() == 8 && fn_800BA5CC() == 12) {
        u32 pose;
        switch ((fn_800BA600(0) >> 8) & 0xF) {
            case 0:  pose = 0; break;
            case 1:
            case 2:
            case 3:  pose = 2; break;
            case 4:
            case 8:  pose = 4; break;
            case 5:
            case 9:  pose = 6; break;
            case 6:  pose = 8; break;
            case 10: pose = 12; break;
            case 7:
            default: pose = 10; break;
        }
        if (pose == 12 || arg1 >= 0.f) {
            arg1 = arg1 >= 0.f ? arg1 : 0.f;
            interpolatePose(&target, lbl_804162A8, pose, pose + 1, row, arg1);
            interpolatePose(&eye, lbl_80416698, pose, pose + 1, row, arg1);
        } else {
            interpolatePose(&target, lbl_804162A8, pose, 12, row, -arg1);
            interpolatePose(&eye, lbl_80416698, pose, 12, row, -arg1);
        }
    } else {
        arg1 = arg1 >= 0.f ? arg1 : 0.f;
        interpolatePose(&target, lbl_804162A8, 12, 13, row, arg1);
        interpolatePose(&eye, lbl_80416698, 12, 13, row, arg1);
    }
    camera->setLookAt(eye, GSmath::sYAxis, target);
}

void fn_800C5940() {}
void fn_800C5944() {}
