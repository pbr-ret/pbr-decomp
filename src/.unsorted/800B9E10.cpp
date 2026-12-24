#include ".unsorted/800B9E10.hpp"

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
#include "gs/GSmath.hpp"
#include "gs/GSmem.hpp"
#include "gs/GSmenuModule.hpp"
#include "gs/GSscene.hpp"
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

/* 0x8063EECE */ static u16 lbl_8063EECE;
/* 0x8063EED0 */ static GStexture *lbl_8063EED0;
/* 0x8063EED4 */ static Unk800B9E40 *lbl_8063EED4;
/* 0x8063EED8 */ Unk800B9E10 *lbl_8063EED8;

// TODO GSrenderTarget and GSmenuModule have no accessor for these members yet. Only the helpers below read them at
// their offset; they go away once the classes have the accessors.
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

static inline void setFovY(GScamera *camera, f32 fovY) {
    if ((camera->_104 & CAMERA_PROJECTION_MASK) == GS_CAMERA_PERSPECTIVE) {
        camera->_168 = fovY;
        camera->_104 |= CAMERA_FLAG_PROJECTION_DIRTY;
    }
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
// TODO Does not match yet: the registers of the last lines of case 12.
void fn_800C3B7C(s16 handle, Unk802540F8 *element) {
    u32 color;
    u8 shadow;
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
            shadow = element->_0c._5;
            color = 0xFFFFFF00 | shadow;
            fn_802501AC(fn_802502F4(0x2CD4), 1, x + 2, y + 2, width, height, shadow);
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
            shadow = element->_0c._5;
            color = 0xFFFFFF00 | shadow;
            fn_802501AC(fn_802502F4(0x2CD6), 1, x + 2, y + 2, width, height, shadow);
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
            shadow = element->_0c._5;
            fn_802501AC(fn_802502F4(0x2CD7), 1, x + 2, y + 2, width, height, shadow);
            fn_802501AC(fn_802502F4(0x2CD7), 1, x, y, width, height, 0xFFFFFF00 | shadow);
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

void fn_800C5940() {}
void fn_800C5944() {}
