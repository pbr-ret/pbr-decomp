#include ".unsorted/800D7C90.hpp"

#include ".unsorted/800097D8.hpp"
#include ".unsorted/8000ADC0.hpp"
#include ".unsorted/80036F88.hpp"
#include ".unsorted/800559D4.hpp"
#include ".unsorted/800598F8.hpp"
#include ".unsorted/800AA470.hpp"
#include ".unsorted/800B9E10.hpp"
#include ".unsorted/800C5968.hpp"
#include ".unsorted/800E4234.hpp"
#include ".unsorted/8011C974.hpp"
#include ".unsorted/80131CF0.hpp"
#include ".unsorted/80158E50.hpp"
#include ".unsorted/8015D390.hpp"
#include ".unsorted/80162784.hpp"
#include ".unsorted/80205954.hpp"
#include ".unsorted/80226364.hpp"
#include ".unsorted/80249D38.hpp"
#include ".unsorted/80250F18.hpp"
#include ".unsorted/80253FEC.hpp"
#include ".unsorted/8038F1CC.hpp"
#include "ds/constants/abilities.hpp"
#include "ds/constants/types.hpp"
#include "ds/pokemon.hpp"
#include "gs/GScache.hpp"
#include "gs/GSfsys.hpp"
#include "gs/GSrender.hpp"
#include "gs/GSthread.hpp"
#include "gs/render/GStexture.hpp"
#include "gs/scene/GSparticle.hpp"

#include <string.h>

#include "common.hpp"

/* 0x8063EEFE */ u8 lbl_8063EEFE;
/* 0x8063EEFF */ u8 lbl_8063EEFF;
/* 0x8063EF00 */ u8 lbl_8063EF00;
/* 0x8063EF01 */ u8 lbl_8063EF01; // what the screen 5 does, REMOTE_WRITE_1 to REMOTE_CHECK_2
/* 0x8063EF02 */ u8 lbl_8063EF02; // what its check found, REMOTE_EMPTY to REMOTE_OTHER
/* 0x8063EF04 */ GSparticle *lbl_8063EF04;

// What fn_80059A6C returns: the button that became the current one, with the flag if it is chosen; 0 for no change, -1
// for a return.
static const u32 RESULT_PRESSED = 0x80000000;
static const u16 RESULT_CANCELLED = 0xFFFF;

// Sounds of the entries, for fn_8005A4CC.
enum {
    BUTTON_SOUND_PRESS = 1,
    BUTTON_SOUND_BACK,
    BUTTON_SOUND_MOVE,
};

enum {
    SOUND_REFUSED = 0x222,
    SOUND_SCROLL  = 0x223,
};

// What fn_801613BC does with the memory of the Wii Remote 1 or 2.
enum {
    REMOTE_WRITE_1 = 1,
    REMOTE_WRITE_2,
    REMOTE_CHECK_1,
    REMOTE_CHECK_2,
};

// What a check of that memory found.
enum {
    REMOTE_EMPTY = 1,
    REMOTE_SAME_GAME, // data of this game
    REMOTE_OTHER,     // other data
};

enum {
    LISTED_RECORDS = 0x25, // the records that lbl_8047CE18 can list, in each of its halves
    KIND_COUNT     = 6,    // the kinds that lbl_8063CE34._28.fn_80395E38 gives
    ENTRY_COUNT    = 60,   // the entries of lbl_8063CE34._38 for each kind
};

// TODO Replace with a getter of GSvideo that returns _a0 by reference: with a getter of the quotient, two functions do
// not match.
class VideoAccess : public GSvideo {
public:
    static const f64 &get_a0(const GSvideo *video) {
        return static_cast<const VideoAccess *>(video)->_a0;
    }
};

// TODO Replace with accessors of GSnull once its header has them.
class NodeAccess : public GSnull {
public:
    static void setLocalTranslation(GSnull *node, const GSvec &translation) {
        static_cast<NodeAccess *>(node)->mLocalTranslation = translation;
        node->markNeedsUpdate(true);
    }

    static void setLocalScale(GSnull *node, const GSvec &scale) {
        NodeAccess *access = static_cast<NodeAccess *>(node);
        access->mLocalScale = scale;
        fn_800E0244(&access->mLocalScale.x);
        fn_800E0244(&access->mLocalScale.y);
        fn_800E0244(&access->mLocalScale.z);
        node->markNeedsUpdate(true);
    }
};

static inline void setFlags(GSparticle *particle) {
    if (particle->_138 != NULL) {
        particle->_138->_148 |= 0x10;
    }
    if (particle->_138 != NULL) {
        particle->_138->_148 &= ~8;
    }
}

static inline void start(GSparticle *particle) {
    particle->_104 |= 1;
    particle->_104 &= ~6;
    particle->_108 = 0.f;
}

static inline f32 getLength(const GSparticle *particle) {
    if (particle->_104 & 1) {
        return particle->_108 + fn_80207840(particle->_138);
    }
    return fn_80207814(particle->_138);
}

static inline u8 getRecordCount() {
    return fn_800BA7EC(0x13);
}

// The index in lbl_8047CE18 of the chosen record: fn_800BA7EC(0) is its page, of four records, and fn_800BA7EC(9) the
// layout that shows it, 0xF to 0x12.
static inline u32 getChosenRow() {
    return fn_800BA7EC(0) * 4 + (3 - (0x12 - fn_800BA7EC(9)));
}

// The chosen row of the page (0 to 3), and the layout that shows it (0xF to 0x12).
static inline void setRow(u32 row) {
    fn_800BA61C(0x14, 0xF + row);
    fn_800BA61C(0xE, row);
}

// TODO Update of the screen 4 of lbl_803FBE48: each of its five buttons leads to another screen.
// The screens return the last key read, which most states do not set.
s32 fn_800D7C90() {
    // The states for each key: pointed at, then chosen. The first row is for the layout 0, the others for the
    // layout 10.
    const u16 states[6][2] = {
        {0, 1},
        {0, 5},
        {1, 6},
        {2, 7},
        {3, 8},
        {4, 9},
    };
    u32 key;
    switch (fn_800BA5CC()) {
        case 0:
            fn_800598F8(0, 0);
            fn_800BA5B8(1);
            fn_80253DF0(fn_800BA98C(10), 8, TRUE);
            fn_80253DB0(fn_800BA98C(0), 4, 0);
            fn_80253DB0(fn_800BA98C(10), 0xC, 0);
            fn_800BA9F0(0, 0x2D44);
            fn_800BA9F0(1, 0x2D4A);
            lbl_8063EEFE = 0;
            break;
        case 1:
            if (fn_80253DD0(fn_800BA98C(0)) == 3) {
                fn_800598F8(0, 0);
                fn_800599C8(1, 6, 6, 0, 0, 0);
                fn_800599C8(2, 0, 0, 3, 5, 0);
                fn_800599C8(3, 0, 2, 4, 6, 0);
                fn_800599C8(4, 0, 3, 0, 1, 0);
                fn_800599C8(5, 2, 0, 6, 1, 0);
                fn_800599C8(6, 3, 5, 1, 1, 0);
                fn_80253DB0(fn_800BA98C(10), 0, 0);
                fn_800BA5B8(2);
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
            }
            break;
        case 2: {
            u32 result = fn_80059A6C(0x2D, 2, 0, 1);
            key = static_cast<u16>(result);
            if (result & RESULT_PRESSED) {
                if (key >= 2 && key <= 6) {
                    if (key == 5 && fn_80162A90(0x18) == 2) {
                        fn_8000B170(SOUND_REFUSED, 0, 1.f);
                    } else {
                        fn_80253DB0(fn_800BA98C(10), states[key - 1][1], 0);
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_800BA5B8(3);
                        fn_8005A4CC(BUTTON_SOUND_PRESS);
                        lbl_8063EEFE = key;
                    }
                } else if (key == 1 || key == RESULT_CANCELLED) {
                    fn_80253DB0(fn_800BA98C(10), 10, 0);
                    fn_80253DB0(fn_800BA98C(0), states[0][1], 0);
                    fn_800BA5B8(3);
                    lbl_8063EEFE = 1;
                    fn_8005A4CC(BUTTON_SOUND_BACK);
                }
            } else {
                if (key == 1) {
                    fn_80253DB0(fn_800BA98C(0), states[0][0], 0);
                    fn_80253DB0(fn_800BA98C(10), 10, 0);
                } else if (key > 1 && key <= 6) {
                    fn_80253DB0(fn_800BA98C(10), states[key - 1][0], 0);
                    fn_80253DB0(fn_800BA98C(0), 2, 0);
                }
                switch (key) {
                    case 1: fn_800BA9F0(1, 0x2D4F); break;
                    case 2: fn_800BA9F0(1, 0x2D4A); break;
                    case 3: fn_800BA9F0(1, 0x2D4B); break;
                    case 4: fn_800BA9F0(1, 0x2D4C); break;
                    case 5:
                        if (fn_80162A90(0x18) == 2) {
                            fn_800BA9F0(1, 0x2D50);
                        } else {
                            fn_800BA9F0(1, 0x2D4D);
                        }
                        break;
                    case 6: fn_800BA9F0(1, 0x2D4E); break;
                }
            }
            break;
        }
        case 3:
            if ((fn_80253DD0(fn_800BA98C(0)) == 3 || fn_80253DE0(fn_800BA98C(0)) == 2) &&
                (fn_80253DD0(fn_800BA98C(10)) == 3 || fn_80253DE0(fn_800BA98C(10)) == 10)) {
                fn_800BA5B8(4);
                fn_80253DB0(fn_800BA98C(0), 3, 0);
                fn_80253DB0(fn_800BA98C(10), 0xB, 0);
            }
            break;
        case 4:
            if (fn_80253DD0(fn_800BA98C(0)) == 3) {
                fn_80253DF0(fn_800BA98C(10), 8, FALSE);
                if (lbl_8063EEFE == 1) {
                    fn_800BA558(2);
                    fn_800BA5B8(0);
                    fn_800E2950(-1);
                } else if (lbl_8063EEFE == 2) {
                    fn_800BA558(6);
                    fn_800BA5B8(0);
                    for (s32 i = 0; i < 18; i++) {
                        fn_800C516C(fn_800C4CF8(i));
                    }
                    Unk8015F6E0 *save = fn_8015F6E0();
                    s32 kind;
                    u8 variant;
                    fn_800E5A1C(&kind, &variant);
                    Unk80058EA0_020 parts;
                    for (s32 i = 0; i < 10; i++) {
                        parts._2[i] = fn_800E5A80(i);
                    }
                    if (save->_00010._a4 & (1 << lbl_8063CE34._28.fn_80395E38(kind))) {
                        parts._0 = kind;
                        fn_800E9554(&parts);
                    }
                    fn_800C4D54(static_cast<u16>(kind), 1, variant, &parts);
                    fn_8003B8D4(fn_800C4CF8(-1), 0.f);
                    // The original repeats the same call for the six kinds.
                    switch (kind) {
                        case 1: fn_80039090(fn_800C4CF8(-1), 2, 0.f); break;
                        case 2: fn_80039090(fn_800C4CF8(-1), 2, 0.f); break;
                        case 3: fn_80039090(fn_800C4CF8(-1), 2, 0.f); break;
                        case 4: fn_80039090(fn_800C4CF8(-1), 2, 0.f); break;
                        case 5: fn_80039090(fn_800C4CF8(-1), 2, 0.f); break;
                        case 6: fn_80039090(fn_800C4CF8(-1), 2, 0.f); break;
                    }
                } else if (lbl_8063EEFE == 4) {
                    fn_800BA558(0xB);
                    fn_800BA5B8(0);
                } else if (lbl_8063EEFE == 3) {
                    fn_800BA558(10);
                    fn_800BA5B8(0);
                } else if (lbl_8063EEFE == 5) {
                    fn_800BA558(0xD);
                    fn_800BA5B8(0);
                } else if (lbl_8063EEFE == 6) {
                    fn_800BA558(0xC);
                    fn_800BA5B8(0);
                }
            }
            break;
    }
    return key;
}

// TODO Update of the screen 10, where one of six texts of the current record is chosen, then edited or switched.
s32 fn_800D8438() {
    // The states of the two layouts for each key: pointed at, then chosen. The first row is not used, the last three
    // are for the second layout.
    static const u16 states[11][2] = {
        {0,  1},
        {0,  7},
        {1,  8},
        {2,  9},
        {3, 10},
        {4, 11},
        {5, 12},
        {6, 13},
        {0,  3},
        {1,  4},
        {2,  5},
    };
    u32 key;
    switch (fn_800BA5CC()) {
        case 0: {
            fn_800598F8(0, 0);
            fn_800BA5B8(1);
            s32 shown;
            fn_80253E4C(fn_800BA98C(4), 8, &shown);
            fn_80253DF0(fn_800BA98C(0x17), 8, TRUE);
            fn_80253DB0(fn_800BA98C(0), 4, 0);
            fn_80253DB0(fn_800BA98C(0x17), 0x10, 0);
            if (!shown) {
                fn_80253DF0(fn_800BA98C(4), 8, TRUE);
                fn_80253DB0(fn_800BA98C(4), 2, 0);
            }
            fn_800BA9F0(0, 0x2D76);
            fn_8015C308(0x15, fn_802502F4(0x40A));
            fn_800BA61C(7, 0);
            fn_800BA61C(6, 1);
            break;
        }
        case 1:
            if (fn_80253DD0(fn_800BA98C(0)) == 3) {
                fn_800BA5B8(2);
                fn_800599C8(1, 7, 0, 0, 0, 0);
                fn_800599C8(2, 0, 0, 3, 4, 0);
                fn_800599C8(3, 0, 2, 0, 5, 0);
                fn_800599C8(4, 2, 0, 5, 6, 0);
                fn_800599C8(5, 3, 4, 0, 7, 0);
                fn_800599C8(6, 4, 0, 7, 1, 0);
                fn_800599C8(7, 5, 6, 0, 1, 0);
                fn_80253DB0(fn_800BA98C(0x17), 0, 0);
            }
            break;
        case 2: {
            u32 result = fn_80059A6C(0x2D, 2, 0, 1);
            key = static_cast<u16>(result);
            if (result & RESULT_PRESSED) {
                // There is no button 8.
                if (key >= 2 && key <= 8) {
                    fn_80253DB0(fn_800BA98C(0x17), states[key - 1][1], 0);
                    fn_80253DB0(fn_800BA98C(0), 2, 0);
                    fn_800BA5B8(3);
                    switch (key) {
                        case 2: fn_800BA61C(7, 1); break;
                        case 3: fn_800BA61C(7, 2); break;
                        case 4: fn_800BA61C(7, 3); break;
                        case 5: fn_800BA61C(7, 4); break;
                        case 6: fn_800BA61C(7, 5); break;
                        case 7: fn_800BA61C(7, 6); break;
                    }
                    fn_8005A4CC(BUTTON_SOUND_PRESS);
                    u8 shown = fn_800E519C(static_cast<u8>(fn_800BA7EC(7)), NULL) != 0;
                    fn_800BA61C(6, shown);
                } else if (key == 1 || key == RESULT_CANCELLED) {
                    fn_80253DB0(fn_800BA98C(0), 1, 0);
                    fn_80253DB0(fn_800BA98C(0x17), 0xE, 0);
                    fn_800BA5B8(3);
                    fn_800BA61C(7, 0);
                    fn_800BA61C(6, 1);
                    fn_8005A4CC(BUTTON_SOUND_BACK);
                }
            } else {
                if (key == 1) {
                    fn_80253DB0(fn_800BA98C(0), 0, 0);
                    fn_80253DB0(fn_800BA98C(0x17), 0xE, 0);
                } else if (key >= 2 && key <= 7) {
                    fn_80253DB0(fn_800BA98C(0x17), states[key - 1][0], 0);
                    fn_80253DB0(fn_800BA98C(0), 2, 0);
                }
            }
            break;
        }
        case 3:
            if ((fn_80253DD0(fn_800BA98C(0)) == 3 || fn_80253DE0(fn_800BA98C(0)) == 2) &&
                (fn_80253DD0(fn_800BA98C(0x17)) == 3 || fn_80253DE0(fn_800BA98C(0x17)) == 0xE)) {
                fn_800BA5B8(4);
                fn_80253DB0(fn_800BA98C(0), 3, 0);
                fn_80253DB0(fn_800BA98C(0x17), 0xF, 0);
                if (fn_800BA7EC(7) != 0) {
                    fn_80253DB0(fn_800BA98C(4), 1, 0);
                }
            }
            break;
        case 4:
            if (fn_80253DD0(fn_800BA98C(0)) == 3) {
                fn_80253DF0(fn_800BA98C(0x17), 8, FALSE);
                if (fn_800BA7EC(7) == 0) {
                    fn_800BA558(4);
                    fn_800BA5B8(0);
                } else {
                    fn_800BA5B8(5);
                    fn_80253DF0(fn_800BA98C(4), 8, FALSE);
                    fn_80253DF0(fn_800BA98C(0x18), 8, TRUE);
                    fn_80253DB0(fn_800BA98C(0), 4, 0);
                    fn_80253DB0(fn_800BA98C(0x18), 8, 0);
                }
            }
            break;
        case 5:
            if (fn_80253DD0(fn_800BA98C(0)) == 3) {
                fn_800598F8(0, 0);
                fn_800BA5B8(6);
                fn_800599C8(1, 3, 4, 0, 0, 0);
                fn_800599C8(2, 0, 0, 3, 4, 0);
                fn_800599C8(3, 0, 2, 0, 1, 0);
                fn_800599C8(4, 2, 0, 1, 0, 0);
                lbl_8063EEFF = 0;
            }
            break;
        case 6: {
            u8 first = fn_800BA7EC(6) ? 3 : 2;
            u32 result = fn_80059A6C(0x2D, first, 0, 1);
            key = static_cast<u16>(result);
            if (result & RESULT_PRESSED) {
                if (key >= 2 && key <= 4) {
                    lbl_8063EEFF = key;
                    if (key == 2) {
                        fn_800E512C(static_cast<u8>(fn_800BA7EC(7)), FALSE);
                        if (fn_800BA7EC(6) == 0) {
                            break;
                        }
                        fn_800BA61C(6, 0);
                    } else if (key == 3) {
                        fn_800E512C(static_cast<u8>(fn_800BA7EC(7)), TRUE);
                        if (fn_800BA7EC(6) == 1) {
                            break;
                        }
                        fn_800BA61C(6, 1);
                    } else {
                        fn_800BA5B8(7);
                    }
                    fn_80253DB0(fn_800BA98C(0x18), states[key + 6][1], 0);
                    fn_80253DB0(fn_800BA98C(0), 2, 0);
                    fn_8005A4CC(BUTTON_SOUND_PRESS);
                } else if (key == 1 || key == RESULT_CANCELLED) {
                    fn_80253DB0(fn_800BA98C(0), 1, 0);
                    fn_80253DB0(fn_800BA98C(0x18), 6, 0);
                    fn_800BA5B8(7);
                    fn_8005A4CC(BUTTON_SOUND_BACK);
                    lbl_8063EEFF = 0;
                }
            } else {
                if (key == 1) {
                    fn_80253DB0(fn_800BA98C(0), 0, 0);
                    fn_80253DB0(fn_800BA98C(0x18), 6, 0);
                } else if (key >= 2 && key <= 4) {
                    fn_80253DB0(fn_800BA98C(0x18), states[key + 6][0], 0);
                    fn_80253DB0(fn_800BA98C(0), 2, 0);
                }
            }
            break;
        }
        case 7:
            if ((fn_80253DD0(fn_800BA98C(0)) == 3 || fn_80253DE0(fn_800BA98C(0)) == 2) &&
                (fn_80253DD0(fn_800BA98C(0x18)) == 3 || fn_80253DE0(fn_800BA98C(0x18)) == 6)) {
                fn_80253DB0(fn_800BA98C(0x18), 7, 0);
                fn_80253DB0(fn_800BA98C(0), 3, 0);
                fn_800BA5B8(8);
            }
            break;
        case 8:
            if (fn_80253DD0(fn_800BA98C(0)) == 3) {
                fn_80253DF0(fn_800BA98C(0x18), 8, FALSE);
                if (lbl_8063EEFF != 4) {
                    fn_800BA5B8(0);
                } else {
                    fn_800BA5B8(9);
                }
            }
            break;
        case 9: {
            // The text is edited in place.
            u32 id = fn_800BA7EC(7);
            switch (id) {
                case 1: fn_800AA508(5, fn_800E59B8(id, 0), 0); break;
                case 2: fn_800AA508(6, fn_800E59B8(id, 0), 0); break;
                case 3: fn_800AA508(7, fn_800E59B8(id, 0), 0); break;
                case 4: fn_800AA508(8, fn_800E59B8(id, 0), 0); break;
                case 5: fn_800AA508(9, fn_800E59B8(id, 0), 0); break;
                case 6: fn_800AA508(10, fn_800E59B8(id, 0), 0); break;
            }
            fn_800BA5B8(10);
            break;
        }
        case 10:
            if (!fn_800ABAE8()) {
                fn_800BA5B8(0xB);
            }
            break;
        case 0xB:
            fn_800AB9EC();
            fn_800BA5B8(5);
            fn_80253DF0(fn_800BA98C(4), 8, FALSE);
            fn_80253DF0(fn_800BA98C(0x18), 8, TRUE);
            fn_80253DB0(fn_800BA98C(0), 4, 0);
            fn_80253DB0(fn_800BA98C(0x18), 8, 0);
            break;
    }
    return key;
}

// TODO Update of the screen 11, which sets the value 1 of fn_800E5224 for the current record to 0 or 1.
s32 fn_800D8F68() {
    // The states for each key: pointed at, then chosen. The first row is for the layout 0, the others for the layout
    // 0xB.
    const u16 states[3][2] = {
        {0, 1},
        {0, 2},
        {1, 3},
    };
    GStexture *texture;
    u32 key;
    switch (fn_800BA5CC()) {
        case 0:
            fn_800598F8(0, 0);
            fn_800BA5B8(1);
            fn_80253DF0(fn_800BA98C(0xB), 8, TRUE);
            fn_80253DB0(fn_800BA98C(0xB), 6, 0);
            fn_80253DB0(fn_800BA98C(0), 4, 0);
            fn_800BA9F0(0, 0x2D55);
            if (!fn_800E5224(1, -1)) {
                fn_800BA9F0(1, 0x2D59);
            } else {
                fn_800BA9F0(1, 0x2D5A);
            }
            break;
        case 1:
            if (fn_80253DD0(fn_800BA98C(0)) == 3) {
                fn_800BA5B8(2);
                fn_800599C8(2, 0, 0, 3, 0, 0);
                fn_800599C8(3, 0, 2, 0, 1, 0);
                fn_800599C8(1, 3, 0, 0, 0, 0);
                if (!fn_800E5224(1, -1)) {
                    fn_80253DB0(fn_800BA98C(0xB), 0, 0);
                    fn_8005A438(2);
                } else {
                    fn_80253DB0(fn_800BA98C(0xB), 1, 0);
                    fn_8005A438(3);
                }
            }
            break;
        case 2: {
            u32 result = fn_80059A6C(0x2D, 2, 0, 1);
            key = static_cast<u16>(result);
            if (result & RESULT_PRESSED) {
                if (key == 2 || key == 3) {
                    fn_80253DB0(fn_800BA98C(0xB), states[key - 1][1], 0);
                    fn_80253DB0(fn_800BA98C(0), 2, 0);
                    fn_800BA5B8(3);
                    fn_8005A4CC(BUTTON_SOUND_PRESS);
                    if (!fn_800E5224(1, -1) && key == 3) {
                        fn_800E5460(1, 1, -1);
                        texture = fn_800BAA30(fn_800E5224(0xB, -1));
                        fn_800C4E14(fn_800E5224(0xB, -1), texture);
                    } else if (fn_800E5224(1, -1) == 1 && key == 2) {
                        fn_800E5460(1, 0, -1);
                        texture = fn_800BAA30(fn_800E5224(0xB, -1));
                        fn_800C4E14(fn_800E5224(0xB, -1), texture);
                    }
                } else if (key == 1 || key == RESULT_CANCELLED) {
                    fn_80253DB0(fn_800BA98C(0), states[0][1], 0);
                    fn_80253DB0(fn_800BA98C(0xB), 4, 0);
                    fn_800BA5B8(4);
                    fn_8005A4CC(BUTTON_SOUND_BACK);
                }
            } else {
                if (key == 1) {
                    fn_80253DB0(fn_800BA98C(0), states[0][0], 0);
                    fn_80253DB0(fn_800BA98C(0xB), 4, 0);
                    fn_800BA9F0(1, 0x2D5B);
                } else if (key == 2 || key == 3) {
                    fn_80253DB0(fn_800BA98C(0), 2, 0);
                    fn_80253DB0(fn_800BA98C(0xB), states[key - 1][0], 0);
                    if (key == 2) {
                        fn_800BA9F0(1, 0x2D59);
                    } else {
                        fn_800BA9F0(1, 0x2D5A);
                    }
                }
            }
            break;
        }
        case 4:
            if (fn_80253DD0(fn_800BA98C(0)) == 3) {
                fn_800BA5B8(5);
                fn_80253DB0(fn_800BA98C(0), 3, 0);
                fn_80253DB0(fn_800BA98C(0xB), 5, 0);
            }
            break;
        case 3:
            if (fn_80253DD0(fn_800BA98C(0xB)) == 3) {
                fn_800BA5B8(5);
                fn_80253DB0(fn_800BA98C(0), 3, 0);
                fn_80253DB0(fn_800BA98C(0xB), 5, 0);
            }
            break;
        case 5:
            if (fn_80253DD0(fn_800BA98C(0)) == 3) {
                fn_80253DF0(fn_800BA98C(0xB), 8, FALSE);
                fn_800BA558(4);
                fn_800BA5B8(0);
            }
            break;
    }
    return key;
}

// TODO Update of the screen 12, where an entry of lbl_8047CD10 is chosen for _000._01c of the current record.
s32 fn_800D94AC() {
    // The states of the layout for the keys 10 to 15.
    const u8 pointedStates[6] = {0, 1, 2, 3, 4, 5};
    const u8 chosenStates[6] = {6, 7, 8, 9, 10, 11};
    u32 key;
    Unk80058EA0 *record = fn_800E5AD0(-1);
    fn_8015F6E0();
    switch (fn_800BA5CC()) {
        case 0:
            fn_800598F8(0, 0);
            fn_800BA5B8(1);
            fn_80253DF0(fn_800BA98C(0x1C), 8, TRUE);
            fn_80253DF0(fn_800BA98C(1), 8, TRUE);
            fn_80253DB0(fn_800BA98C(0x1C), 0xE, 0);
            fn_80253DB0(fn_800BA98C(1), 6, 0);
            fn_80253DB0(fn_800BA98C(0), 4, 0);
            fn_800BA9F0(0, 0x2D97);
            fn_800E2950(-1);
            fn_800BA61C(0x10, 1);
            fn_800BA61C(0xE, 0);
            break;
        case 1:
            if (fn_80253DD0(fn_800BA98C(0)) == 3) {
                fn_800BA5B8(2);
                fn_800598F8(0, 0);
                fn_800599C8(2, 0, 10, 0, 3, 0);
                fn_800599C8(3, 2, 12, 0, 1, 0);
                fn_800599C8(1, 3, 15, 0, 0, 0);
                fn_800599C8(10, 20, 0, 2, 11, 0);
                fn_800599C8(11, 10, 0, 2, 12, 0);
                fn_800599C8(12, 11, 0, 3, 13, 0);
                fn_800599C8(13, 12, 0, 3, 14, 0);
                fn_800599C8(14, 13, 0, 1, 15, 0);
                fn_800599C8(15, 14, 0, 1, 21, 0);
                lbl_8063EF00 = 0;
            }
            break;
        case 2: {
            u32 result = fn_80059A6C(0x3D, 10, 0, 1);
            key = static_cast<u16>(result);
            if (result & RESULT_PRESSED) {
                if (key == 2 || key == 3) {
                    fn_80253DB0(fn_800BA98C(0), 2, 0);
                    if (key == 2) {
                        if (fn_800BA7EC(0x10) == 1) {
                            fn_8000B170(SOUND_REFUSED, 0, 1.f);
                            break;
                        }
                        fn_8005A4CC(BUTTON_SOUND_PRESS);
                        fn_80253DB0(fn_800BA98C(1), 2, 0);
                        fn_80253DB0(fn_800BA98C(0x1C), 0xF, 0);
                    } else {
                        if (fn_800BA7EC(0x10) + 5 >= fn_800BA7EC(0xF)) {
                            fn_8000B170(SOUND_REFUSED, 0, 1.f);
                            break;
                        }
                        fn_8005A4CC(BUTTON_SOUND_PRESS);
                        fn_80253DB0(fn_800BA98C(1), 3, 0);
                        fn_80253DB0(fn_800BA98C(0x1C), 0x10, 0);
                    }
                    fn_800BA5B8(3);
                } else if (key == 1 || key == RESULT_CANCELLED) {
                    fn_80253DB0(fn_800BA98C(0), 1, 0);
                    fn_80253DB0(fn_800BA98C(1), 4, 0);
                    fn_80253DB0(fn_800BA98C(0x1C), 0xC, 0);
                    fn_800BA5B8(5);
                    fn_8005A4CC(BUTTON_SOUND_BACK);
                } else if (key >= 10 && key <= 15) {
                    u32 index = key - 10 + fn_800BA7EC(0x10) - 1;
                    if (lbl_8047CD10[index]._0_1_0 == 2 || index > fn_800BA7EC(0xF) - 1) {
                        fn_8000B170(SOUND_REFUSED, 0, 1.f);
                        break;
                    }
                    record->_000._01c = lbl_8063CE34._38.fn_803963A4(
                        lbl_8047CD10[index]._0_15_2 + lbl_8063CE34._28.fn_80395E38(record->_000._020._0) * ENTRY_COUNT);
                    fn_80253DB0(fn_800BA98C(0), 2, 0);
                    fn_80253DB0(fn_800BA98C(1), 4, 0);
                    fn_80253DB0(fn_800BA98C(0x1C), chosenStates[key - 10], 0);
                    fn_800BA5B8(5);
                    fn_8005A4CC(BUTTON_SOUND_PRESS);
                    if (lbl_8047CD10[index]._0_15_2 == 0x11) {
                        if (fn_80056BD4(record->_1fc[0].boxMon()) && !fn_80056E2C(record->_1fc[0].boxMon())) {
                            record->_000._1ec = BoxPokemon_GetValue(record->_1fc[0].boxMon(), MON_DATA_SPECIES, NULL);
                        } else {
                            record->_000._1ec = 0xFFFF;
                        }
                    }
                }
            } else {
                if (key == 1) {
                    fn_80253DB0(fn_800BA98C(0), 0, 0);
                    fn_80253DB0(fn_800BA98C(1), 4, 0);
                    fn_80253DB0(fn_800BA98C(0x1C), 0xC, 0);
                    fn_800BA9F0(1, 0x2D5B);
                    fn_800BA61C(0xE, 0);
                    fn_8005A4CC(BUTTON_SOUND_MOVE);
                } else if (key == 2 || key == 3) {
                    fn_80253DB0(fn_800BA98C(0), 2, 0);
                    fn_80253DB0(fn_800BA98C(0x1C), 0xC, 0);
                    if (key == 2) {
                        fn_80253DB0(fn_800BA98C(1), 0, 0);
                        fn_800BA9F0(1, 0x2CC4);
                    } else {
                        fn_80253DB0(fn_800BA98C(1), 1, 0);
                        fn_800BA9F0(1, 0x2CC6);
                    }
                    fn_8005A4CC(BUTTON_SOUND_MOVE);
                    fn_800BA61C(0xE, 0);
                } else if (key >= 10 && key <= 15) {
                    fn_80253DB0(fn_800BA98C(0), 2, 0);
                    fn_80253DB0(fn_800BA98C(1), 4, 0);
                    fn_80253DB0(fn_800BA98C(0x1C), pointedStates[key - 10], 0);
                    u32 index = key - 10 + fn_800BA7EC(0x10) - 1;
                    if (index > fn_800BA7EC(0xF) - 1) {
                        fn_800BA61C(0xE, 0);
                    } else {
                        fn_800BA61C(0xE, key - 10);
                    }
                    if (lbl_8063EF00 != 0) {
                        fn_8005A4CC(BUTTON_SOUND_MOVE);
                    }
                    lbl_8063EF00 = 1;
                } else if (key == 20 || key == 21) {
                    fn_80253DB0(fn_800BA98C(0), 2, 0);
                    if (key == 20) {
                        if (fn_800BA7EC(0x10) == 1) {
                            fn_8000B170(SOUND_REFUSED, 0, 1.f);
                            fn_8005A438(10);
                            break;
                        }
                        fn_8005A4CC(BUTTON_SOUND_MOVE);
                        fn_80253DB0(fn_800BA98C(0x1C), 0xF, 0);
                    } else {
                        if (fn_800BA7EC(0x10) + 5 >= fn_800BA7EC(0xF)) {
                            fn_8000B170(SOUND_REFUSED, 0, 1.f);
                            fn_8005A438(15);
                            break;
                        }
                        fn_8005A4CC(BUTTON_SOUND_MOVE);
                        fn_80253DB0(fn_800BA98C(0x1C), 0x10, 0);
                    }
                    fn_800BA5B8(4);
                }
            }
            break;
        }
        case 3:
            if (fn_80253DD0(fn_800BA98C(0x1C)) == 3) {
                if (fn_80253DE0(fn_800BA98C(0x1C)) == 0xF) {
                    fn_800BA61C(0x10, fn_800BA7EC(0x10) - 1);
                } else {
                    fn_800BA61C(0x10, fn_800BA7EC(0x10) + 1);
                }
                fn_80253DB0(fn_800BA98C(0x1C), 0xC, 0);
                fn_800BA5B8(2);
            }
            break;
        case 4:
            if (fn_80253DD0(fn_800BA98C(0x1C)) == 3) {
                if (fn_80253DE0(fn_800BA98C(0x1C)) == 0xF) {
                    fn_8005A438(10);
                    fn_800BA61C(0x10, fn_800BA7EC(0x10) - 1);
                    fn_80253DB0(fn_800BA98C(0x1C), 0, 0);
                } else {
                    fn_8005A438(15);
                    fn_800BA61C(0x10, fn_800BA7EC(0x10) + 1);
                    fn_80253DB0(fn_800BA98C(0x1C), 5, 0);
                }
                fn_800BA5B8(2);
            }
            break;
        case 5:
            if ((fn_80253DD0(fn_800BA98C(0)) == 3 || fn_80253DE0(fn_800BA98C(0)) == 2) &&
                (fn_80253DD0(fn_800BA98C(0x1C)) == 3 || fn_80253DE0(fn_800BA98C(0x1C)) == 0xC)) {
                fn_800BA5B8(6);
                fn_80253DB0(fn_800BA98C(0), 3, 0);
                fn_80253DB0(fn_800BA98C(0x1C), 0xD, 0);
                fn_80253DB0(fn_800BA98C(1), 5, 0);
            }
            break;
        case 6:
            if (fn_80253DD0(fn_800BA98C(0)) == 3) {
                fn_800BA558(4);
                fn_800BA5B8(0);
                fn_80253DF0(fn_800BA98C(0x1C), 8, FALSE);
                fn_80253DF0(fn_800BA98C(1), 8, FALSE);
            }
            break;
    }
    return key;
}

// TODO Update of the screen 13, which shows lbl_8047CE18 four records per page and exchanges the rank of the current
// record and of the chosen one.
s32 fn_800D9F64() {
    static const u16 texts[LISTED_RECORDS] = {
        0x2F5B, 0x2F5C, 0x2F5D, 0x2F5E, 0x2F5F, 0x2F60, 0x2F61, 0x2F62, 0x2F63, 0x2F64, 0x2F65, 0x2F66, 0x2F67,
        0x2F68, 0x2F69, 0x2F6A, 0x2F6B, 0x2F6C, 0x2F6D, 0x2F6E, 0x2F6F, 0x2F70, 0x2F71, 0x2F72, 0x2F73, 0x2F74,
        0x2F75, 0x2F76, 0x2F77, 0x2F78, 0x2F79, 0x2F7A, 0x2F81, 0x2F82, 0x2F83, 0x2F84, 0x2F85,
    };
    u8 page;
    s32 total;
    u8 newPages;
    u8 firstIndex;
    u8 secondIndex;
    u8 index;
    u8 rest;
    u8 lastCount;
    u8 shownPage;
    s32 key;       // the button of the states 4 and 0xE, 0 in the state 0; the other states leave it unset
    u8 pageChange; // counts the frames of the change of page or of record; bit 7 is set to go forward
    u8 newPage;
    u8 i;
    page = fn_800BA7EC(0x12) + 1;
    u8 pages = (fn_800BA7EC(0x13) + 3) / 4;
    pageChange = fn_800BA7EC(2);
    u8 single = fn_80162A90(0x51) ? 0 : 1;
    switch (fn_800BA5CC()) {
        case 0: {
            u8 firstCount = 0;
            u8 secondCount = 0;
            for (i = 0; i < LISTED_RECORDS; i++) {
                lbl_8047CE18[i + LISTED_RECORDS] = lbl_8047CE18[i];
            }
            u8 firstRecords[LISTED_RECORDS];
            u8 secondRecords[LISTED_RECORDS];
            memset(firstRecords, 0xFF, sizeof(firstRecords));
            memset(secondRecords, 0xFF, sizeof(secondRecords));
            // key is what this state returns.
            for (i = 0, key = 0; i < LISTED_RECORDS; i++) {
                if (fn_800E5224(4, i)) {
                    if (fn_800BA7EC(0x11) != 1) {
                        firstRecords[fn_800E5224(0xE, i)] = i;
                        firstCount++;
                    }
                } else if (fn_800E5224(5, i)) {
                    secondRecords[fn_800E5224(0xE, i)] = i;
                    secondCount++;
                }
            }
            fn_800BA61C(0x12, 0);
            fn_800BA61C(0x13, secondCount + firstCount);
            fn_800BA61C(0xE, 0);
            newPage = fn_800BA7EC(0x12) + 1;
            newPages = (fn_800BA7EC(0x13) + 3) / 4;
            for (index = 0, firstIndex = 0, secondIndex = 0; index < LISTED_RECORDS; index++) {
                if (firstRecords[index] != 0xFF) {
                    lbl_8047CE18[firstIndex + fn_800BA7EC(3)]._0_7_1 = firstRecords[index];
                    lbl_8047CE18[firstIndex++ + fn_800BA7EC(3)]._0_0 = 1;
                } else if (secondRecords[index] != 0xFF) {
                    lbl_8047CE18[secondIndex]._0_7_1 = secondRecords[index];
                    lbl_8047CE18[secondIndex++]._0_0 = 0;
                }
            }
            if (single) {
                fn_80253DF0(fn_800BA98C(0), 8, FALSE);
            } else {
                fn_80253DF0(fn_800BA98C(0), 8, TRUE);
            }
            fn_80253DF0(fn_800BA98C(0xC), 8, TRUE);
            fn_80253DF0(fn_800BA98C(0xD), 8, TRUE);
            fn_80253DF0(fn_800BA98C(0xF), 8, TRUE);
            total = secondIndex + firstIndex;
            fn_80253DF0(fn_800BA98C(0x10), 8, total > 1 ? TRUE : FALSE);
            fn_80253DF0(fn_800BA98C(0x11), 8, total > 2 ? TRUE : FALSE);
            fn_80253DF0(fn_800BA98C(0x12), 8, total > 3 ? TRUE : FALSE);
            fn_80253DF0(fn_800BA98C(0x13), 8, FALSE);
            fn_80253DF0(fn_800BA98C(0x14), 8, FALSE);
            fn_80253DF0(fn_800BA98C(0x15), 8, FALSE);
            fn_80253DF0(fn_800BA98C(0x16), 8, FALSE);
            fn_80253DF0(fn_800BA98C(0xF), 9, 1);
            fn_80253DF0(fn_800BA98C(0x10), 9, 1);
            fn_80253DF0(fn_800BA98C(0x11), 9, 1);
            fn_80253DF0(fn_800BA98C(0x12), 9, 1);
            fn_80253DF0(fn_800BA98C(0x13), 9, 0);
            fn_80253DF0(fn_800BA98C(0x14), 9, 0);
            fn_80253DF0(fn_800BA98C(0x15), 9, 0);
            fn_80253DF0(fn_800BA98C(0x16), 9, 0);

            if (fn_800BA7EC(0x11) == 0) {
                fn_80253DB0(fn_800BA98C(0), 4, 0);
                fn_80253DB0(fn_800BA98C(0xC), 0x18, 0);
            }
            fn_80253DB0(fn_800BA98C(0xD), 0xC, 0);
            fn_80253DB0(fn_800BA98C(0xF), 9, 0);
            if (total > 1) {
                fn_80253DB0(fn_800BA98C(0x10), 9, 0);
            }
            if (total > 2) {
                fn_80253DB0(fn_800BA98C(0x11), 9, 0);
            }
            if (total > 3) {
                fn_80253DB0(fn_800BA98C(0x12), 9, 0);
            }
            fn_80253DB0(fn_800BA98C(0x13), 7, 0);
            fn_80253DB0(fn_800BA98C(0x14), 7, 0);
            fn_80253DB0(fn_800BA98C(0x15), 7, 0);
            fn_80253DB0(fn_800BA98C(0x16), 7, 0);

            lbl_8063EEEE = 0x1001;
            if (total <= 4) {
                lbl_8063EEEE = 0x1000;
            }
            if (newPage == newPages) {
                lbl_8063EEEE &= ~1;
            }
            if (fn_800BA7EC(0x11) == 1) {
                fn_800BA9F0(0, 0x2CFE);
                lbl_8063EEEE |= 0x400;
            } else {
                fn_800BA9F0(0, 0x2D51);
            }
            if (single) {
                fn_800BA5B8(2);
                lbl_8063EEEE &= ~0x400;
            } else {
                fn_800BA5B8(1);
            }
            fn_800BA9F0(1, 0x2DB8);
            break;
        }
        case 2:
            if (fn_80253DD0(fn_800BA98C(0xF)) == 3) {
                fn_800D149C(2);
                fn_800BA61C(0xD, 0);
                fn_800BA5B8(3);
            }
            break;
        case 3:
            if (fn_800BA7EC(0xD) == 0 && fn_80059A6C(0x90, 0, 0, 1) != 0) {
                fn_800D149C(3);
                fn_800598F8(0, 0);
                fn_800BA61C(0xD, 1);
            } else if (fn_800BA7EC(0xD) == 1 && fn_80059A6C(0x90, 0, 0, 1) != 0) {
                fn_800D149C(0);
                fn_800BA5B8(1);
            }
            break;
        case 1:
            if (fn_80253DD0(fn_800BA98C(0xF)) == 3 || single) {
                fn_800BA5B8(4);
                fn_800598F8(0, 0);
                if (page == pages) {
                    rest = getRecordCount() % 4;
                } else {
                    rest = 0;
                }
                u8 mode = fn_800BA7EC(0x11);
                if (mode != 0 && !single) {
                    fn_800599C8(0xB, rest > 2 || rest == 0 ? 0x16 : 0x14, 3, 1, 0, 0);
                    fn_800599C8(2, 0, static_cast<u16>(rest > 1 || rest == 0 ? 0x15 : 0x14), 3, 1, 0);
                    fn_800599C8(3, 0, 2, 0x14, 1, 0);
                    fn_800599C8(1, 2, static_cast<u16>(mode == 0 ? 0 : 0xB), 0, 0, 0);
                    fn_800599C8(0x14, 0, 3, rest > 1 || rest == 0 ? 0x15 : 2, rest > 2 || rest == 0 ? 0x16 : 0xB, 0);
                    fn_800599C8(0x15, 0, 0x14, 2, rest == 0 ? 0x17 : 0xB, 0);
                    fn_800599C8(0x16, 0x14, 3, rest == 0 ? 0x17 : 2, 0xB, 0);
                    fn_800599C8(0x17, 0x15, 0x16, 2, 0xB, 0);
                } else {
                    if (single) {
                        fn_800599C8(2, 0, static_cast<u16>(rest > 1 || rest == 0 ? 0x15 : 0x14), 3, 0, 0);
                        fn_800599C8(3, 0, 2, 0x14, 0, 0);
                    } else {
                        fn_800599C8(2, 0, static_cast<u16>(rest > 1 || rest == 0 ? 0x15 : 0x14), 3, 1, 0);
                        fn_800599C8(3, 0, 2, 0x14, 1, 0);
                        fn_800599C8(1, 2, 0, 0, 0, 0);
                    }
                    fn_800599C8(0x14, 0, 3, rest > 1 || rest == 0 ? 0x15 : 2, rest > 2 || rest == 0 ? 0x16 : 0, 0);
                    fn_800599C8(0x15, 0, 0x14, 2, rest == 0 ? 0x17 : 0, 0);
                    fn_800599C8(0x16, 0x14, 3, rest == 0 ? 0x17 : 2, 0, 0);
                    fn_800599C8(0x17, 0x15, 0x16, 2, 0, 0);
                }
            }
            break;
        case 4: {
            u32 result;
            if (single) {
                result = fn_80059A6C(0x2C, 0x14, 0, 1);
            } else {
                result = fn_80059A6C(0x2D, 0x14, 0, 1);
            }
            key = static_cast<u16>(result);
            if (result & RESULT_PRESSED) {
                switch (key) {
                    case 1:
                    case RESULT_CANCELLED:
                        fn_80253DB0(fn_800BA98C(0), 1, 0);
                        fn_80253DB0(fn_800BA98C(0xC), 0x16, 0);
                        fn_80253DB0(fn_800BA98C(0xD), 0xC, 0);

                        if (fn_800BA7EC(0x11) == 0) {
                            fn_800BA5B8(8);
                        } else {
                            fn_800BA5B8(0x18);
                        }
                        fn_8005A4CC(BUTTON_SOUND_BACK);
                        break;
                    case 2:
                        if (page == pages) {
                            fn_8000B170(SOUND_REFUSED, 0, 1.f);
                            break;
                        }
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(0xC), 0xC, 0);
                        fn_80253DB0(fn_800BA98C(0xD), 0xC, 0);
                        fn_800BA5B8(5);
                        fn_80253DF0(fn_800BA98C(0xF), 9, 0);
                        fn_80253DF0(fn_800BA98C(0x10), 9, 0);
                        fn_80253DF0(fn_800BA98C(0x11), 9, 0);
                        fn_80253DF0(fn_800BA98C(0x12), 9, 0);
                        if (page == pages - 1) {
                            rest = getRecordCount() % 4;
                        } else {
                            rest = 0;
                        }
                        fn_80253DF0(fn_800BA98C(0x13), 8, TRUE);
                        fn_80253DF0(fn_800BA98C(0x14), 8, FALSE);
                        fn_80253DF0(fn_800BA98C(0x15), 8, FALSE);
                        fn_80253DF0(fn_800BA98C(0x16), 8, FALSE);
                        if (rest > 1 || rest == 0) {
                            fn_80253DF0(fn_800BA98C(0x14), 8, TRUE);
                        }
                        if (rest > 2 || rest == 0) {
                            fn_80253DF0(fn_800BA98C(0x15), 8, TRUE);
                        }
                        if (rest == 0) {
                            fn_80253DF0(fn_800BA98C(0x16), 8, TRUE);
                        }

                        fn_800BA61C(2, 0x81);
                        fn_8000B170(SOUND_SCROLL, 0, 1.f);
                        break;
                    case 0xB:
                        if (fn_800BA7EC(1) == 0) {
                            fn_8000B170(SOUND_REFUSED, 0, 1.f);
                            break;
                        }
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(0xC), 0x14, 0);
                        fn_80253DB0(fn_800BA98C(0xD), 0xC, 0);
                        fn_800BA5B8(0x16);
                        if (page == pages) {
                            rest = getRecordCount() % 4;
                        } else {
                            rest = 0;
                        }
                        fn_80253DB0(fn_800BA98C(0xF), 8, 0);
                        if (rest > 1 || rest == 0) {
                            fn_80253DB0(fn_800BA98C(0x10), 8, 0);
                        }
                        if (rest > 2 || rest == 0) {
                            fn_80253DB0(fn_800BA98C(0x11), 8, 0);
                        }
                        if (rest == 0) {
                            fn_80253DB0(fn_800BA98C(0x12), 8, 0);
                        }

                        fn_8005A4CC(BUTTON_SOUND_PRESS);
                        break;
                    case 3:
                        if (page == 1) {
                            fn_8000B170(SOUND_REFUSED, 0, 1.f);
                            break;
                        }
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(0xC), 0xB, 0);
                        fn_80253DB0(fn_800BA98C(0xD), 0xC, 0);
                        fn_800BA5B8(5);
                        fn_80253DF0(fn_800BA98C(0xF), 9, 0);
                        fn_80253DF0(fn_800BA98C(0x10), 9, 0);
                        fn_80253DF0(fn_800BA98C(0x11), 9, 0);
                        fn_80253DF0(fn_800BA98C(0x12), 9, 0);
                        fn_80253DF0(fn_800BA98C(0x13), 8, TRUE);
                        fn_80253DF0(fn_800BA98C(0x14), 8, TRUE);
                        fn_80253DF0(fn_800BA98C(0x15), 8, TRUE);
                        fn_80253DF0(fn_800BA98C(0x16), 8, TRUE);

                        fn_800BA61C(2, 1);
                        fn_8000B170(SOUND_SCROLL, 0, 1.f);
                        break;
                    case 0x14:
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(0xC), 0x16, 0);
                        fn_80253DB0(fn_800BA98C(0xD), 4, 0);
                        fn_80253DF0(fn_800BA98C(0xF), 9, 2);
                        if (page == pages) {
                            rest = getRecordCount() % 4;
                        } else {
                            rest = 0;
                        }
                        if (rest > 1 || rest == 0) {
                            fn_80253DB0(fn_800BA98C(0x10), 8, 0);
                        }
                        if (rest > 2 || rest == 0) {
                            fn_80253DB0(fn_800BA98C(0x11), 8, 0);
                        }
                        if (rest == 0) {
                            fn_80253DB0(fn_800BA98C(0x12), 8, 0);
                        }

                        fn_800BA61C(0x14, 0xF);
                        fn_800BA5B8(8);
                        fn_8005A4CC(BUTTON_SOUND_PRESS);
                        break;
                    case 0x15:
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(0xC), 0x16, 0);
                        fn_80253DB0(fn_800BA98C(0xD), 6, 0);
                        fn_80253DF0(fn_800BA98C(0x10), 9, 2);
                        fn_800BA5B8(8);
                        fn_80253DB0(fn_800BA98C(0xF), 8, 0);
                        if (page == pages) {
                            rest = getRecordCount() % 4;
                        } else {
                            rest = 0;
                        }
                        if (rest > 2 || rest == 0) {
                            fn_80253DB0(fn_800BA98C(0x11), 8, 0);
                        }
                        if (rest == 0) {
                            fn_80253DB0(fn_800BA98C(0x12), 8, 0);
                        }

                        fn_800BA61C(0x14, 0x10);
                        fn_8005A4CC(BUTTON_SOUND_PRESS);
                        break;
                    case 0x16:
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(0xC), 0x16, 0);
                        fn_80253DB0(fn_800BA98C(0xD), 8, 0);
                        fn_80253DF0(fn_800BA98C(0x11), 9, 2);
                        fn_800BA5B8(8);
                        fn_80253DB0(fn_800BA98C(0xF), 8, 0);
                        fn_800BA61C(0x14, 0x11);
                        if (page == pages) {
                            rest = getRecordCount() % 4;
                        } else {
                            rest = 0;
                        }
                        if (rest > 1 || rest == 0) {
                            fn_80253DB0(fn_800BA98C(0x10), 8, 0);
                        }
                        if (rest == 0) {
                            fn_80253DB0(fn_800BA98C(0x12), 8, 0);
                        }

                        fn_8005A4CC(BUTTON_SOUND_PRESS);
                        break;
                    case 0x17:
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(0xC), 0x16, 0);
                        fn_80253DB0(fn_800BA98C(0xD), 10, 0);
                        fn_80253DF0(fn_800BA98C(0x12), 9, 2);
                        fn_800BA5B8(8);
                        fn_80253DB0(fn_800BA98C(0xF), 8, 0);
                        fn_80253DB0(fn_800BA98C(0x10), 8, 0);
                        fn_80253DB0(fn_800BA98C(0x11), 8, 0);
                        fn_800BA61C(0x14, 0x12);

                        fn_8005A4CC(BUTTON_SOUND_PRESS);
                        break;
                }
            } else {
                switch (key) {
                    case 1:
                        fn_80253DB0(fn_800BA98C(0), 0, 0);
                        fn_80253DB0(fn_800BA98C(0xC), 0x16, 0);
                        fn_80253DB0(fn_800BA98C(0xD), 0xC, 0);

                        if (fn_800BA7EC(0x11) == 0) {
                            fn_800BA9F0(1, 0x2D5B);
                        } else {
                            fn_800BA9F0(1, 0x2CF2);
                        }
                        break;
                    case 2:
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(0xC), 1, 0);
                        fn_80253DB0(fn_800BA98C(0xD), 0xC, 0);

                        fn_800BA9F0(1, 0x2CED);
                        break;
                    case 3:
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(0xC), 0, 0);
                        fn_80253DB0(fn_800BA98C(0xD), 0xC, 0);

                        fn_800BA9F0(1, 0x2CEC);
                        break;
                    case 0xB:
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(0xC), 9, 0);
                        fn_80253DB0(fn_800BA98C(0xD), 0xC, 0);

                        if (fn_800BA7EC(1) == 0) {
                            fn_800BA9F0(1, 0x310F);
                        } else {
                            fn_800BA9F0(1, 0x2CEF);
                        }
                        break;
                    case 0x14:
                    case 0x15:
                    case 0x16:
                    case 0x17:
                        fn_800BA61C(0xE, key - 0x14);
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(0xC), 0x16, 0);
                        fn_80253DB0(fn_800BA98C(0xD), static_cast<u16>(key - 0x14), 0);

                        fn_8015C308(
                            0xE,
                            fn_802502F4(
                                texts[fn_800E5224(0xE, lbl_8047CE18[(page - 1) * 4 + fn_800BA7EC(0xE)]._0_7_1)]));
                        fn_800BA9F0(1, 0x2CFF);
                        break;
                }
            }
            break;
        }
        case 5:
            if ((pageChange & 0xF) == 0xE) {
                if (pageChange & 0x80) {
                    shownPage = page + 1;
                } else {
                    shownPage = page - 1;
                }
                fn_80253DF0(fn_800BA98C(0xF), 8, TRUE);
                if (shownPage == pages) {
                    rest = getRecordCount() % 4;
                    fn_80253DF0(fn_800BA98C(0x10), 8, FALSE);
                    fn_80253DF0(fn_800BA98C(0x11), 8, FALSE);
                    fn_80253DF0(fn_800BA98C(0x12), 8, FALSE);
                    if (rest > 1 || rest == 0) {
                        fn_80253DF0(fn_800BA98C(0x10), 8, TRUE);
                    }
                    if (rest > 2 || rest == 0) {
                        fn_80253DF0(fn_800BA98C(0x11), 8, TRUE);
                    }
                    if (rest == 0) {
                        fn_80253DF0(fn_800BA98C(0x12), 8, TRUE);
                    }
                } else {
                    fn_80253DF0(fn_800BA98C(0x10), 8, TRUE);
                    fn_80253DF0(fn_800BA98C(0x11), 8, TRUE);
                    fn_80253DF0(fn_800BA98C(0x12), 8, TRUE);
                }
                fn_800BA5B8(6);
                fn_800BA61C(0x12, shownPage - 1);
                pageChange &= 0x80;
                fn_800BA61C(2, pageChange);
                fn_80253DB0(fn_800BA98C(0xF), 7, 0);
                fn_80253DB0(fn_800BA98C(0x10), 7, 0);
                fn_80253DB0(fn_800BA98C(0x11), 7, 0);
                fn_80253DB0(fn_800BA98C(0x12), 7, 0);
                fn_80253DF0(fn_800BA98C(0x13), 8, FALSE);
                fn_80253DF0(fn_800BA98C(0x14), 8, FALSE);
                fn_80253DF0(fn_800BA98C(0x15), 8, FALSE);
                fn_80253DF0(fn_800BA98C(0x16), 8, FALSE);

            } else {
                fn_800BA61C(2, static_cast<u8>(pageChange + 1));
            }
            break;
        case 6: {
            fn_800598F8(0, 0);
            fn_800BA5B8(4);
            if (page == pages) {
                lastCount = getRecordCount() % 4;
                lbl_8063EEEE &= ~1;
                lbl_8063EEEE |= 2;
            } else {
                lastCount = 0;
                if (page > 1) {
                    lbl_8063EEEE |= 2;
                } else {
                    lbl_8063EEEE &= ~2;
                }
                lbl_8063EEEE |= 1;
            }
            u8 mode = fn_800BA7EC(0x11);
            if (mode != 0 && !single) {
                fn_800599C8(0xB, lastCount > 2 || lastCount == 0 ? 0x16 : 0x14, 3, 1, 0, 0);
                fn_800599C8(2, 0, static_cast<u16>(lastCount > 1 || lastCount == 0 ? 0x15 : 0x14), 3, 1, 0);
                fn_800599C8(3, 0, 2, 0x14, 1, 0);
                fn_800599C8(1, 2, static_cast<u16>(mode == 0 ? 0 : 0xB), 0, 0, 0);
                fn_800599C8(0x14,
                            0,
                            3,
                            lastCount > 1 || lastCount == 0 ? 0x15 : 2,
                            lastCount > 2 || lastCount == 0 ? 0x16 : 0xB,
                            0);
                fn_800599C8(0x15, 0, 0x14, 2, lastCount == 0 ? 0x17 : 0xB, 0);
                fn_800599C8(0x16, 0x14, 3, lastCount == 0 ? 0x17 : 2, 0xB, 0);
                fn_800599C8(0x17, 0x15, 0x16, 2, 0xB, 0);
            } else {
                if (single) {
                    fn_800599C8(2, 0, static_cast<u16>(lastCount > 1 || lastCount == 0 ? 0x15 : 0x14), 3, 0, 0);
                    fn_800599C8(3, 0, 2, 0x14, 0, 0);
                } else {
                    fn_800599C8(2, 0, static_cast<u16>(lastCount > 1 || lastCount == 0 ? 0x15 : 0x14), 3, 1, 0);
                    fn_800599C8(3, 0, 2, 0x14, 1, 0);
                    fn_800599C8(1, 2, 0, 0, 0, 0);
                }
                fn_800599C8(0x14,
                            0,
                            3,
                            lastCount > 1 || lastCount == 0 ? 0x15 : 2,
                            lastCount > 2 || lastCount == 0 ? 0x16 : 0,
                            0);
                fn_800599C8(0x15, 0, 0x14, 2, lastCount == 0 ? 0x17 : 0, 0);
                fn_800599C8(0x16, 0x14, 3, lastCount == 0 ? 0x17 : 2, 0, 0);
                fn_800599C8(0x17, 0x15, 0x16, 2, 0, 0);
            }
            fn_80253DF0(fn_800BA98C(0xF), 9, 1);
            fn_80253DF0(fn_800BA98C(0x10), 9, 1);
            fn_80253DF0(fn_800BA98C(0x11), 9, 1);
            fn_80253DF0(fn_800BA98C(0x12), 9, 1);

            if (pageChange & 0x80) {
                fn_80059A6C(0x29, 2, 0, 1);
            } else {
                fn_80059A6C(0x29, 3, 0, 1);
            }
            break;
        }
        case 8:
            if ((fn_80253DD0(fn_800BA98C(0)) == 3 || fn_80253DE0(fn_800BA98C(0)) == 2) &&
                (fn_80253DD0(fn_800BA98C(0xC)) == 3 || fn_80253DE0(fn_800BA98C(0xC)) == 0x16) &&
                (fn_80253DD0(fn_800BA98C(0xD)) == 3 || fn_80253DE0(fn_800BA98C(0xD)) == 0xC)) {
                if (fn_80253DE0(fn_800BA98C(0)) == 1) {
                    fn_800BA5B8(9);
                    fn_80253DB0(fn_800BA98C(0xC), 0x17, 0);
                    fn_80253DB0(fn_800BA98C(0xF), 8, 0);
                    fn_80253DB0(fn_800BA98C(0x10), 8, 0);
                    fn_80253DB0(fn_800BA98C(0x11), 8, 0);
                    fn_80253DB0(fn_800BA98C(0x12), 8, 0);
                } else {
                    fn_80253DF0(fn_800BA98C(0xD), 8, FALSE);
                    fn_80253DF0(fn_800BA98C(0x10), 8, FALSE);
                    fn_80253DF0(fn_800BA98C(0x11), 8, FALSE);
                    fn_80253DF0(fn_800BA98C(0x12), 8, FALSE);
                    fn_80253DF0(fn_800BA98C(0xF), 8, TRUE);
                    fn_80253DB0(fn_800BA98C(0xF), 7, 0);
                    fn_800BA5B8(10);
                }
            }
            break;
        case 9:
            if (fn_80253DD0(fn_800BA98C(0xC)) == 3) {
                fn_80253DF0(fn_800BA98C(0xC), 8, FALSE);
                fn_80253DF0(fn_800BA98C(0xD), 8, FALSE);
                fn_80253DF0(fn_800BA98C(0xF), 8, FALSE);
                fn_80253DF0(fn_800BA98C(0x10), 8, FALSE);
                fn_80253DF0(fn_800BA98C(0x11), 8, FALSE);
                fn_80253DF0(fn_800BA98C(0x12), 8, FALSE);

                fn_800BA558(4);
                fn_800BA5B8(0);
                for (u8 i = 0; i < LISTED_RECORDS; i++) {
                    lbl_8047CE18[i] = lbl_8047CE18[i + LISTED_RECORDS];
                }
            }
            break;
        case 0x18:
            if (fn_80253DD0(fn_800BA98C(0)) == 3) {
                fn_800BA5B8(0x19);
                if (page == pages) {
                    rest = getRecordCount() % 4;
                } else {
                    rest = 0;
                }
                fn_80253DB0(fn_800BA98C(0xC), 0x17, 0);
                fn_80253DB0(fn_800BA98C(0xF), 8, 0);
                if (rest > 1 || rest == 0) {
                    fn_80253DB0(fn_800BA98C(0x10), 8, 0);
                }
                if (rest > 2 || rest == 0) {
                    fn_80253DB0(fn_800BA98C(0x11), 8, 0);
                }
                if (rest == 0) {
                    fn_80253DB0(fn_800BA98C(0x12), 8, 0);
                }
                fn_80253DB0(fn_800BA98C(0), 3, 0);
                fn_80253DB0(fn_800BA98C(4), 1, 0);

                fn_80056274();
            }
            break;
        case 0x19:
            if (fn_80253DD0(fn_800BA98C(0)) == 3) {
                fn_80253DF0(fn_800BA98C(0xD), 8, FALSE);
                fn_80253DF0(fn_800BA98C(0x10), 8, FALSE);
                fn_80253DF0(fn_800BA98C(0x11), 8, FALSE);
                fn_80253DF0(fn_800BA98C(0x12), 8, FALSE);
                fn_80253DF0(fn_800BA98C(0xF), 8, TRUE);
                fn_80253DF0(fn_800BA98C(4), 8, TRUE);
                fn_80253DF0(fn_800BA98C(0), 8, TRUE);

                fn_800BA5B8(0x1A);
            }
            break;
        case 0x1A:
            if (fn_800562F8()) {
                if (fn_800E63E4(2)) {
                    fn_80056458(FALSE);
                }
                lbl_8063F640->fn_802267A8(0x834);
            }
            break;
        case 0x16:
            if (fn_80253DD0(fn_800BA98C(0xC)) == 3) {
                lbl_8063EEEE |= 0x800;
                fn_800BA558(0);
                fn_800BA5B8(0);
                fn_800BA61C(0x11, 0);
            }
            break;
        case 10:
            page--;
            lbl_8063EEEE &= ~0x400;
            lbl_8063EEEE |= 0x203;
            if (fn_800BA7EC(0x11) == 1) {
                fn_800BA9F0(1, 0xFFFF);
            } else if (lbl_8047CE18[page * 4 + fn_800BA7EC(0xE)]._0_0) {
                fn_800BA9F0(1, 0x2D54);
            } else {
                fn_800BA9F0(1, 0x2D53);
            }
            if (page == 0 && fn_800BA7EC(0xE) == 0) {
                lbl_8063EEEE &= ~2;
            }
            if (page * 4 + fn_800BA7EC(0xE) + 1 == fn_800BA7EC(0x13)) {
                lbl_8063EEEE &= ~1;
            }
            fn_80253DF0(fn_800BA98C(fn_800BA7EC(0x14)), 9, 1);

            if (single) {
                fn_800D149C(4);
                lbl_8063EED8->_000 = VideoAccess::get_a0(GSrender::sInstance) / GSrender::sInstance->getRefreshRate();
                fn_800BA5B8(0xC);
            } else {
                fn_800BA5B8(0xD);
            }
            break;
        case 0xC:
            if (fn_80059A6C(0x90, 0, 0, 1) != 0) {
                fn_800D149C(0);
                fn_800BA5B8(0xD);
            }
            break;
        case 0xB:
            if (fn_80253DD0(fn_800BA98C(0xF)) == 3) {
                page--;
                lbl_8063EEEE &= ~0x400;
                lbl_8063EEEE |= 0x203;
                if (lbl_8047CE18[page * 4 + fn_800BA7EC(0xE)]._0_0) {
                    fn_800BA9F0(1, 0x2D54);
                } else {
                    fn_800BA9F0(1, 0x2D53);
                }
                if (page == 0 && fn_800BA7EC(0xE) == 0) {
                    lbl_8063EEEE &= ~2;
                }
                if (page * 4 + fn_800BA7EC(0xE) + 1 == fn_800BA7EC(0x13)) {
                    lbl_8063EEEE &= ~1;
                }
                fn_80253DF0(fn_800BA98C(fn_800BA7EC(0x14)), 9, 1);

                fn_800BA5B8(0xD);
            }
            break;
        case 0xD:
            fn_800598F8(0, 0);
            fn_800BA5B8(0xE);
            fn_800599C8(1, 2, 10, 0, 0, 0);
            fn_800599C8(2, 0, 3, 3, single == 1 ? 10 : 1, 0);
            fn_800599C8(3, 0, 2, 2, 10, 0);
            fn_800599C8(10, 3, 0, static_cast<u16>(single != 1 ? 1 : 0), 0, 0);

            break;
        case 0xE: {
            u32 result;
            if (single) {
                result = fn_80059A6C(0x2C, 10, 0, 1);
            } else {
                result = fn_80059A6C(0x2D, 10, 0, 1);
            }
            key = static_cast<u16>(result);
            if (result & RESULT_PRESSED) {
                switch (key) {
                    case 1:
                    case RESULT_CANCELLED:
                        fn_80253DB0(fn_800BA98C(0), 1, 0);
                        fn_80253DB0(fn_800BA98C(0xC), 0x16, 0);
                        fn_80253DF0(fn_800BA98C(0xD), 8, TRUE);
                        fn_80253DF0(fn_800BA98C(0xF), 8, TRUE);
                        fn_80253DF0(fn_800BA98C(0x10), 8, FALSE);
                        fn_80253DF0(fn_800BA98C(0x11), 8, FALSE);
                        fn_80253DF0(fn_800BA98C(0x12), 8, FALSE);
                        fn_80253DF0(fn_800BA98C(0xF), 9, 1);
                        fn_80253DF0(fn_800BA98C(0x10), 9, 1);
                        fn_80253DF0(fn_800BA98C(0x11), 9, 1);
                        fn_80253DF0(fn_800BA98C(0x12), 9, 1);
                        if (page == pages) {
                            rest = getRecordCount() % 4;
                        } else {
                            rest = 0;
                        }

                        switch (fn_800BA7EC(0x14)) {
                            case 0xF:  fn_80253DB0(fn_800BA98C(0xD), 5, 0); break;
                            case 0x10: fn_80253DB0(fn_800BA98C(0xD), 7, 0); break;
                            case 0x11: fn_80253DB0(fn_800BA98C(0xD), 9, 0); break;
                            case 0x12: fn_80253DB0(fn_800BA98C(0xD), 0xB, 0); break;
                        }
                        GSthreadManager::sInstance->sleepCurrentThread();
                        fn_80253DB0(fn_800BA98C(0xF), 9, 0);
                        if (rest > 1 || rest == 0) {
                            fn_80253DB0(fn_800BA98C(0x10), 9, 0);
                            fn_80253DF0(fn_800BA98C(0x10), 8, TRUE);
                        }
                        if (rest > 2 || rest == 0) {
                            fn_80253DB0(fn_800BA98C(0x11), 9, 0);
                            fn_80253DF0(fn_800BA98C(0x11), 8, TRUE);
                        }
                        if (rest == 0) {
                            fn_80253DB0(fn_800BA98C(0x12), 9, 0);
                            fn_80253DF0(fn_800BA98C(0x12), 8, TRUE);
                        }

                        fn_80253DB0(fn_800BA98C(fn_800BA7EC(0x14)), 7, 0);
                        fn_80253DF0(fn_800BA98C(fn_800BA7EC(0x14)), 9, 2);
                        fn_80253DF0(fn_800BA98C(fn_800BA7EC(0x14)), 8, TRUE);
                        fn_800BA5B8(0x15);
                        fn_8005A4CC(BUTTON_SOUND_BACK);
                        break;
                    case 2:
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(0xF), 7, 0);
                        fn_80253DB0(fn_800BA98C(0xC), 0xC, 0);

                        if (page == pages) {
                            u8 count = getRecordCount();
                            u8 before = (page - 1) * 4;
                            switch (fn_800BA7EC(0x14)) {
                                case 0xF:
                                    if (before + 2 > count) {
                                        fn_8000B170(SOUND_REFUSED, 0, 1.f);
                                        return -1;
                                    }
                                    break;
                                case 0x10:
                                    if (before + 3 > count) {
                                        fn_8000B170(SOUND_REFUSED, 0, 1.f);
                                        return -1;
                                    }
                                    break;
                                case 0x11:
                                    if (before + 4 > count) {
                                        fn_8000B170(SOUND_REFUSED, 0, 1.f);
                                        return -1;
                                    }
                                    break;
                                case 0x12: fn_8000B170(SOUND_REFUSED, 0, 1.f); return -1;
                            }
                        }
                        fn_800BA61C(2, 0x81);
                        fn_800BA5B8(0xF);
                        fn_80253DF0(fn_800BA98C(0x10), 8, TRUE);
                        fn_80253DB0(fn_800BA98C(0x10), 7, 0);
                        fn_80253DF0(fn_800BA98C(0xF), 9, 0);
                        fn_80253DF0(fn_800BA98C(0x10), 9, 0);

                        fn_8000B170(SOUND_SCROLL, 0, 1.f);
                        break;
                    case 3:
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(0xC), 0xB, 0);
                        fn_80253DB0(fn_800BA98C(0xF), 7, 0);

                        if (page == 1 && fn_800BA7EC(0xE) == 0) {
                            fn_8000B170(SOUND_REFUSED, 0, 1.f);
                            return -1;
                        }
                        fn_800BA61C(2, 1);
                        fn_800BA5B8(0xF);
                        fn_80253DF0(fn_800BA98C(0x11), 8, TRUE);
                        fn_80253DB0(fn_800BA98C(0x11), 7, 0);
                        fn_80253DF0(fn_800BA98C(0xF), 9, 0);
                        fn_80253DF0(fn_800BA98C(0x11), 9, 0);

                        fn_8000B170(SOUND_SCROLL, 0, 1.f);
                        break;
                    case 10:
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(0xF), 7, 0);

                        if (lbl_8047CE18[(page - 1) * 4 + fn_800BA7EC(0xE)]._0_0) {
                            fn_8000B170(SOUND_REFUSED, 0, 1.f);
                            return -1;
                        }
                        fn_80253DB0(fn_800BA98C(0xC), 0x13, 0);
                        fn_800BA5B8(0x12);
                        if (fn_800BA7EC(0x11) == 1) {
                            for (u8 i = 0; i < LISTED_RECORDS; i++) {
                                if (!fn_800E5224(4, i)) {
                                    fn_800E520C(i);
                                    fn_800E59D4(1, 0);
                                    fn_800E47C0(1);
                                    break;
                                }
                            }
                        }
                        fn_8005A4CC(BUTTON_SOUND_PRESS);
                        break;
                }
            } else {
                switch (key) {
                    case 1:
                        fn_80253DB0(fn_800BA98C(0), 0, 0);
                        fn_80253DB0(fn_800BA98C(0xC), 0x16, 0);
                        fn_80253DB0(fn_800BA98C(0xF), 7, 0);

                        fn_800BA9F0(1, 0x2D10);
                        break;
                    case 2:
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(0xC), 1, 0);
                        fn_80253DB0(fn_800BA98C(0xF), 7, 0);

                        fn_800BA9F0(1, 0x2D0F);
                        break;
                    case 3:
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(0xC), 0, 0);
                        fn_80253DB0(fn_800BA98C(0xF), 7, 0);

                        fn_800BA9F0(1, 0x2D0E);
                        break;
                    case 10:
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(0xC), 8, 0);
                        fn_80253DB0(fn_800BA98C(0xF), 7, 0);

                        if (fn_800BA7EC(0x11) == 1) {
                            fn_800BA9F0(1, 0x2D0D);
                        } else if (lbl_8047CE18[(page - 1) * 4 + fn_800BA7EC(0xE)]._0_0) {
                            fn_800BA9F0(1, 0x2D54);
                        } else {
                            fn_800BA9F0(1, 0x2D53);
                        }

                        break;
                }
            }
            break;
        }
        case 0xF:
            if ((pageChange & 0xF) == 0xE) {
                pageChange &= 0x80;
                fn_800BA61C(2, pageChange);
                if (pageChange & 0x80) {
                    lbl_8063EEEE |= 3;
                    if (page == pages) {
                        u8 count = getRecordCount();
                        u8 before = (page - 1) * 4;
                        switch (fn_800BA7EC(0x14)) {
                            case 0xF:
                                setRow(1);

                                if (before + 2 == count) {
                                    lbl_8063EEEE &= ~1;
                                }
                                break;
                            case 0x10:
                                setRow(2);

                                if (before + 3 == count) {
                                    lbl_8063EEEE &= ~1;
                                }
                                break;
                            case 0x11:
                                setRow(3);

                                lbl_8063EEEE &= ~1;
                                break;
                        }
                    } else {
                        switch (fn_800BA7EC(0x14)) {
                            case 0xF:  setRow(1); break;
                            case 0x10: setRow(2); break;
                            case 0x11: setRow(3); break;
                            case 0x12:
                                setRow(0);

                                fn_800BA61C(0x12, page);
                                if (page * 4 + 1 == fn_800BA7EC(0x13)) {
                                    lbl_8063EEEE &= ~1;
                                }
                                break;
                        }
                    }
                } else {
                    lbl_8063EEEE |= 3;
                    if (page == 1) {
                        switch (fn_800BA7EC(0x14)) {
                            case 0x10:
                                setRow(0);

                                lbl_8063EEEE &= ~2;
                                break;
                            case 0x11: setRow(1); break;
                            case 0x12: setRow(2); break;
                        }
                    } else {
                        switch (fn_800BA7EC(0x14)) {
                            case 0xF:
                                fn_800BA61C(0x14, 0x12);
                                fn_800BA61C(0x12, page - 2);
                                fn_800BA61C(0xE, 3);
                                break;
                            case 0x10: setRow(0); break;
                            case 0x11: setRow(1); break;
                            case 0x12: setRow(2); break;
                        }
                    }
                }
                fn_80253DF0(fn_800BA98C(0x10), 8, FALSE);
                fn_80253DF0(fn_800BA98C(0x11), 8, FALSE);
                fn_80253DF0(fn_800BA98C(0xF), 9, 1);
                fn_80253DF0(fn_800BA98C(0x10), 9, 1);
                fn_80253DF0(fn_800BA98C(0x11), 9, 1);

                fn_800BA5B8(0xE);
            } else {
                fn_800BA61C(2, static_cast<u8>(pageChange + 1));
            }
            break;
        case 0x15:
            if (fn_80253DD0(fn_800BA98C(0xD)) == 3) {
                fn_80253DB0(fn_800BA98C(0), 2, 0);
                fn_80253DB0(fn_800BA98C(0xF), 7, 0);
                fn_80253DF0(fn_800BA98C(0xF), 9, 2);

                fn_800BA5B8(1);
                lbl_8063EEEE = 0x1003;
                if (fn_800BA7EC(0x13) <= 4) {
                    lbl_8063EEEE &= ~1;
                }
                if (page == pages) {
                    lbl_8063EEEE &= ~1;
                }
                if (page == 1) {
                    lbl_8063EEEE &= ~2;
                }
                if (fn_800BA7EC(0x11) == 1) {
                    lbl_8063EEEE |= 0x400;
                }
            }
            break;
        case 0x12:
            if (fn_80253DD0(fn_800BA98C(0xC)) == 3) {
                fn_800BA5B8(0x13);
                fn_80253DB0(fn_800BA98C(0xF), 8, 0);
                fn_80253DB0(fn_800BA98C(0x10), 8, 0);
                fn_80253DB0(fn_800BA98C(0x11), 8, 0);

                if (fn_800BA7EC(0x11) == 1) {
                    fn_80253DB0(fn_800BA98C(0xC), 0x17, 0);
                }
            }
            break;
        case 0x13:
            if (fn_80253DD0(fn_800BA98C(0xF)) == 3) {
                if (fn_800BA7EC(0x11) == 1) {
                    fn_800BA558(7);
                    fn_800BA5B8(0);
                    fn_80253DF0(fn_800BA98C(0xF), 8, FALSE);
                    fn_80253DF0(fn_800BA98C(0x10), 8, FALSE);
                    fn_80253DF0(fn_800BA98C(0x11), 8, FALSE);
                    fn_80253DF0(fn_800BA98C(0xC), 8, FALSE);

                    for (s32 i = 0; i < 18; i++) {
                        fn_800C516C(fn_800C4CF8(i));
                    }
                    Unk80058EA0_020 parts;
                    fn_800E5E48(1, &parts);
                    fn_800C4D54(1, 1, 0, &parts);
                    fn_8003B8D4(fn_800C4CF8(-1), 0.f);
                    fn_80039090(fn_800C4CF8(-1), 2, 0.f);
                } else {
                    u8 rank = fn_800E5224(0, -1);
                    u8 otherRank = fn_800E5224(0, lbl_8047CE18[(page - 1) * 4 + fn_800BA7EC(0xE)]._0_7_1);
                    fn_800E5460(0, otherRank, -1);
                    fn_800E5460(0, rank, lbl_8047CE18[(page - 1) * 4 + fn_800BA7EC(0xE)]._0_7_1);
                    for (u8 i = 0; i < LISTED_RECORDS; i++) {
                        lbl_8047CE18[i] = lbl_8047CE18[i + LISTED_RECORDS];
                    }
                    fn_80253DB0(fn_800BA98C(0xF), 9, 0);
                    fn_800BA9F0(0, 0x2CE3);
                    fn_800BA5B8(0x14);
                }
            }
            break;
        case 0x14:
            if (fn_80253DD0(fn_800BA98C(0xF)) == 3) {
                fn_800BA558(2);
                fn_800BA5B8(2);
                fn_800598F8(0, 0);
                fn_800599C8(1, 2, 6, 0, 0, 0);
                fn_800599C8(2, 0, 0x17, 3, 1, 0);
                fn_800599C8(0x14, 0, 3, 0x15, 6, 0);
                fn_800599C8(0x16, 0, 0x15, 0x17, 0x19, 0);
                fn_800599C8(0x17, 0, 0x16, 2, 0x1A, 0);
                fn_800599C8(0x19, 0x16, 0x18, 0x1A, 6, 0);
                fn_800599C8(0x1A, 0x17, 0x19, 2, 6, 0);
                fn_800599C8(3, 0, 2, 0x14, 4, 0);
                fn_800599C8(4, 3, 0, 5, 0, 0);
                fn_800599C8(5, 0x18, 4, 6, 0, 0);
                fn_800599C8(6, 0x1A, 5, 1, 0, 0);
                fn_800599C8(0x15, 0, 0x14, 0x16, 0x18, 0);
                fn_800599C8(0x18, 0x15, 0x14, 0x19, 5, 0);

                lbl_8063EEEE = 0x1003;
                u8 otherPage = fn_800BA7EC(0);
                if (otherPage == 0 && fn_800BA7EC(9) == 0xF) {
                    lbl_8063EEEE &= ~2;
                }
                u8 last = otherPage * 4 + 4 - (0x12 - fn_800BA7EC(9));
                if (last == static_cast<u8>(fn_800BA7EC(1))) {
                    lbl_8063EEEE &= ~1;
                }
                lbl_8063EEEE |= 0x38;
                fn_80253DF0(fn_800BA98C(0xF), 9, 1);
                fn_80253DF0(fn_800BA98C(0x10), 9, 1);
                fn_80253DF0(fn_800BA98C(0x11), 9, 1);
                fn_80253DF0(fn_800BA98C(0x12), 9, 1);
            }
            break;
    }
    return key;
}

// TODO Update of the screen 3, which takes the chosen record out of lbl_8047CE18: the ones after it move up.
s32 fn_800DD7F8() {
    BOOL drawn;
    u32 next;
    GStexture *texture;
    Unk80058EA0 *record;
    u32 key;
    u8 result; // not set in the states 3, 4, 9 and 10 when the variable 0x18 is 2, although they read it
    u8 slot;
    GStexture saved;
    GStexture *nextTexture;
    drawn = FALSE;
    Unk8015F690 *settings = fn_8015F690();
    switch (fn_800BA5CC()) {
        case 0:
            fn_800598F8(0, 0);
            fn_800BA5B8(1);
            fn_80253DF0(fn_800BA98C(0), 8, FALSE);
            fn_80253DF0(fn_800BA98C(0x19), 8, TRUE);
            fn_80253DB0(fn_800BA98C(0x19), 6, 0);
            switch (fn_800E63D0()) {
                case 0:
                case 1:
                    switch (fn_80162A90(0x18)) {
                        case 1: fn_800BA9F0(0, 0x2D29); break;
                        case 3:
                            fn_8015C308(0xE, fn_802502F4(0x30AD));
                            fn_800BA9F0(0, 0x2D2C);
                            break;
                        case 4:
                            fn_8015C308(0xE, fn_802502F4(0x30AE));
                            fn_800BA9F0(0, 0x2D2C);
                            break;
                    }
                    break;
                case 2:
                    if (fn_800E63E4(1)) {
                        fn_800BA9F0(0, 0x46B3);
                    } else {
                        fn_800BA9F0(0, 0x2CF4);
                    }
                    break;
            }
            break;
        case 1:
            if (fn_80253DD0(fn_800BA98C(0x19)) == 3) {
                fn_80253DB0(fn_800BA98C(0x19), 1, 0);
                fn_800BA5B8(2);
                fn_800598F8(0, 0);
                fn_800599C8(1, 0, 0, 2, 0, 0);
                fn_800599C8(2, 0, 1, 0, 0, 0);
            }
            break;
        case 2: {
            u32 pressed = fn_80059A6C(0x29, 2, 0, 1);
            key = static_cast<u16>(pressed);
            if (pressed & RESULT_PRESSED) {
                if (key == 1) {
                    fn_80253DB0(fn_800BA98C(0x19), 2, 0);
                    fn_800BA5B8(3);
                    fn_8005A4CC(BUTTON_SOUND_PRESS);
                } else if (key == 2) {
                    fn_80253DB0(fn_800BA98C(0x19), 3, 0);
                    fn_800BA5B8(3);
                    fn_8005A4CC(BUTTON_SOUND_PRESS);
                }
            } else {
                if (key == 1) {
                    fn_80253DB0(fn_800BA98C(0x19), 0, 0);
                    switch (fn_80162A90(0x18)) {
                        case 1: fn_800BA9F0(1, 0x2D2A); break;
                        case 3:
                        case 4: fn_800BA9F0(1, 0x2D2D); break;
                    }
                } else if (key == 2) {
                    fn_80253DB0(fn_800BA98C(0x19), 1, 0);
                    switch (fn_80162A90(0x18)) {
                        case 1: fn_800BA9F0(1, 0x2D2B); break;
                        case 3:
                        case 4: fn_800BA9F0(1, 0x2D2E); break;
                    }
                }
            }
            break;
        }
        case 3:
            if (fn_80253DD0(fn_800BA98C(0x19)) == 3) {
                if (fn_80253DE0(fn_800BA98C(0x19)) == 2) {
                    fn_80253DB0(fn_800BA98C(0xF), 8, 0);
                    fn_800BA5B8(4);
                    if (!fn_800E63E4(1)) {
                        switch (fn_80162A90(0x18)) {
                            case 1: result = fn_800E5224(7, 0); break;
                            case 3: result = fn_800E5224(8, 0); break;
                            case 4: result = fn_800E5224(9, 0); break;
                        }

                        if (result == 0) {
                            fn_80253DB0(fn_800BA98C(4), 1, 0);
                        }
                    }
                } else {
                    fn_800BA5B8(5);
                }
                fn_80253DB0(fn_800BA98C(0x19), 5, 0);
            }
            break;
        case 4:
            if (fn_80253DD0(fn_800BA98C(0x19)) == 3) {
                slot = getChosenRow();
                u8 rank = fn_800E5224(0, lbl_8047CE18[slot]._0_7_1);
                next = slot + 1;
                for (u32 i = next; i < fn_800BA7EC(1); i++) {
                    record = fn_800E5AD0(lbl_8047CE18[i - 1]._0_7_1);
                    Unk80058EA0 *nextRecord = fn_800E5AD0(lbl_8047CE18[i]._0_7_1);
                    *record = *nextRecord;
                    texture = fn_800BAA30(lbl_8047CE18[i - 1]._0_7_1);
                    nextTexture = fn_800BAA30(lbl_8047CE18[i]._0_7_1);
                    if (nextTexture != NULL) {
                        saved = *texture;
                        *texture = *nextTexture;
                        *nextTexture = saved;
                    } else if (i % 4 == 0 && !drawn) {
                        fn_800BAAD8(lbl_8047CE18[i - 1]._0_7_1, 0x98, 0xE4);
                        fn_800C4E14(lbl_8047CE18[i - 1]._0_7_1, fn_800BAA30(lbl_8047CE18[i - 1]._0_7_1));
                        drawn = TRUE;
                    }
                }
                Unk80058EA0 *lastRecord = fn_800E5AD0(lbl_8047CE18[fn_800BA7EC(1) - 1]._0_7_1);
                lastRecord->_544_7_1 = rank;
                lastRecord->_545_4 = 0;
                lastRecord->_544_0 = 1;
                memset(lastRecord->_1fc, 0, sizeof(lastRecord->_1fc));
                // The original has the same two lines at the end of both branches.
                if (fn_800BA7EC(0) + 1 == (fn_800BA7EC(1) + 3) / 4) {
                    if (fn_800BA7EC(0) != 0 && next == fn_800BA7EC(1) && fn_800BA7EC(9) == 0xF) {
                        fn_800BA61C(9, 0x12);
                        fn_800BA61C(0, fn_800BA7EC(0) - 1);
                    }
                    fn_800BA61C(1, fn_800BA7EC(1) - 1);
                    fn_800BA61C(3, fn_800BA7EC(3) + 1);
                } else {
                    fn_800BA61C(1, fn_800BA7EC(1) - 1);
                    fn_800BA61C(3, fn_800BA7EC(3) + 1);
                }
                switch (fn_80162A90(0x18)) {
                    case 1: result = fn_800E5224(7, 0); break;
                    case 3: result = fn_800E5224(8, 0); break;
                    case 4: result = fn_800E5224(9, 0); break;
                }
                if (fn_800E63E4(1)) {
                    fn_800BA5B8(6);
                    fn_80056274();
                } else if (result != 0) {
                    fn_80253DF0(fn_800BA98C(0xF), 8, FALSE);
                    fn_80253DF0(fn_800BA98C(0x19), 8, FALSE);
                    fn_80253DF0(fn_800BA98C(0xC), 8, TRUE);
                    fn_80253DF0(fn_800BA98C(0), 8, TRUE);
                    fn_800BA558(0);
                    fn_800BA5B8(0);
                    if (fn_800BA7EC(0) != 0) {
                        s8 first = (fn_800BA7EC(0) - 1) * 4;
                        for (s8 place = first; place < first + 4; place++) {
                            if (fn_800BAA30(lbl_8047CE18[place]._0_7_1) == NULL) {
                                fn_800BAAD8(lbl_8047CE18[place]._0_7_1, 0x98, 0xE4);
                                fn_800C4E14(lbl_8047CE18[place]._0_7_1, fn_800BAA30(lbl_8047CE18[place]._0_7_1));
                            }
                        }
                    }
                } else {
                    fn_800BA5B8(0x1B);
                    fn_80253DF0(fn_800BA98C(6), 8, TRUE);
                    fn_80253DF0(fn_800BA98C(4), 8, FALSE);
                    fn_80253DB0(fn_800BA98C(6), 2, 0);
                    fn_800598F8(0, 0);
                    switch (fn_80162A90(0x18)) {
                        case 1:  fn_8015C308(0xE, fn_802502F4(0x30AB)); break;
                        case 3:  fn_8015C308(0xE, fn_802502F4(0x30AD)); break;
                        case 4:
                        default: fn_8015C308(0xE, fn_802502F4(0x30AE)); break;
                    }
                    switch (settings->_4c) {
                        case 0:  fn_8015C308(0xF, fn_802502F4(0x2D34)); break;
                        case 1:  fn_8015C308(0xF, fn_802502F4(0x2D33)); break;
                        default: fn_8015C308(0xF, fn_802502F4(0x2D35)); break;
                    }
                }
            }
            break;

        case 5:
            if (fn_80253DD0(fn_800BA98C(0x19)) == 3) {
                fn_80253DF0(fn_800BA98C(0x19), 8, FALSE);
                fn_80253DF0(fn_800BA98C(0xC), 8, TRUE);
                fn_80253DF0(fn_800BA98C(0), 8, TRUE);
                fn_800BA558(2);
                fn_800BA5B8(0);
            }
            break;
        case 6:
            if (fn_800562F8()) {
                if (fn_800E63E4(2)) {
                    fn_80056458(FALSE);
                }
                lbl_8063F640->fn_802267A8(0x834);
                fn_80057FB4(2);
            }
            break;
        case 7:
            if (fn_80253DD0(fn_800BA98C(0x1B)) == 3) {
                fn_800BA5B8(8);
                fn_80253DB0(fn_800BA98C(0x1B), 1, 0);
                fn_800598F8(0, 0);
                fn_800599C8(1, 0, 0, 2, 0, 0);
                fn_800599C8(2, 0, 1, 0, 0, 0);
                fn_8000B170(0x25F, 0, 1.f);
            }
            break;
        case 8: {
            u32 pressed = fn_80059A6C(0x29, 2, 0, 1);
            key = static_cast<u16>(pressed);
            if (pressed & RESULT_PRESSED && pressed != 0xFFFFFFFF) {
                if (key == 1) {
                    fn_80253DB0(fn_800BA98C(0x1B), 2, 0);
                    fn_800BA5B8(9);
                    fn_8005A4CC(BUTTON_SOUND_PRESS);
                } else if (key == 2) {
                    fn_80253DB0(fn_800BA98C(0x1B), 3, 0);
                    fn_800BA5B8(9);
                    fn_8005A4CC(BUTTON_SOUND_PRESS);
                }
            } else {
                if (key == 1) {
                    fn_80253DB0(fn_800BA98C(0x1B), 0, 0);
                } else if (key == 2) {
                    fn_80253DB0(fn_800BA98C(0x1B), 1, 0);
                }
            }
            break;
        }
        case 9:
            if (fn_80253DD0(fn_800BA98C(0x1B)) == 3) {
                if (fn_80253DE0(fn_800BA98C(0x1B)) == 2) {
                    fn_800BA5B8(10);
                    switch (fn_80162A90(0x18)) {
                        case 1: result = fn_800E5224(7, 0); break;
                        case 3: result = fn_800E5224(8, 0); break;
                        case 4: result = fn_800E5224(9, 0); break;
                    }

                    if (result == 0) {
                        fn_80253DB0(fn_800BA98C(4), 1, 0);
                    }
                } else {
                    fn_800BA5B8(0xB);
                }
                fn_80253DB0(fn_800BA98C(0x1B), 5, 0);
            }
            break;
        case 10:
            if (fn_80253DD0(fn_800BA98C(0x1B)) == 3) {
                slot = getChosenRow();
                u8 rank = fn_800E5224(0, lbl_8047CE18[slot]._0_7_1);
                next = slot + 1;
                for (u32 i = next; i < fn_800BA7EC(1); i++) {
                    record = fn_800E5AD0(lbl_8047CE18[i - 1]._0_7_1);
                    Unk80058EA0 *nextRecord = fn_800E5AD0(lbl_8047CE18[i]._0_7_1);
                    *record = *nextRecord;
                    texture = fn_800BAA30(lbl_8047CE18[i - 1]._0_7_1);
                    nextTexture = fn_800BAA30(lbl_8047CE18[i]._0_7_1);
                    if (nextTexture != NULL) {
                        saved = *texture;
                        *texture = *nextTexture;
                        *nextTexture = saved;
                    } else if (i % 4 == 0 && !drawn) {
                        fn_800BAAD8(lbl_8047CE18[i - 1]._0_7_1, 0x98, 0xE4);
                        fn_800C4E14(lbl_8047CE18[i - 1]._0_7_1, fn_800BAA30(lbl_8047CE18[i - 1]._0_7_1));
                        drawn = TRUE;
                    }
                }
                Unk80058EA0 *lastRecord = fn_800E5AD0(lbl_8047CE18[fn_800BA7EC(1) - 1]._0_7_1);
                lastRecord->_544_7_1 = rank;
                lastRecord->_545_4 = 0;
                lastRecord->_544_0 = 1;
                memset(lastRecord->_1fc, 0, sizeof(lastRecord->_1fc));
                // The original has the same two lines at the end of both branches.
                if (fn_800BA7EC(0) + 1 == (fn_800BA7EC(1) + 3) / 4) {
                    if (fn_800BA7EC(0) != 0 && next == fn_800BA7EC(1) && fn_800BA7EC(9) == 0xF) {
                        fn_800BA61C(9, 0x12);
                        fn_800BA61C(0, fn_800BA7EC(0) - 1);
                    }
                    fn_800BA61C(1, fn_800BA7EC(1) - 1);
                    fn_800BA61C(3, fn_800BA7EC(3) + 1);
                } else {
                    fn_800BA61C(1, fn_800BA7EC(1) - 1);
                    fn_800BA61C(3, fn_800BA7EC(3) + 1);
                }
                switch (fn_80162A90(0x18)) {
                    case 1: result = fn_800E5224(7, 0); break;
                    case 3: result = fn_800E5224(8, 0); break;
                    case 4: result = fn_800E5224(9, 0); break;
                }
                if (result != 0) {
                    fn_80253DF0(fn_800BA98C(0x1B), 8, FALSE);
                    fn_80253DF0(fn_800BA98C(0x19), 8, FALSE);
                    fn_80253DF0(fn_800BA98C(0xC), 8, TRUE);
                    fn_80253DF0(fn_800BA98C(0), 8, TRUE);
                    fn_80253DF0(fn_800BA98C(4), 8, TRUE);
                    fn_80253DB0(fn_800BA98C(4), 2, 0);
                    fn_800BA558(0);
                    fn_800BA5B8(0);
                    if (fn_800BA7EC(0) != 0) {
                        s8 first = (fn_800BA7EC(0) - 1) * 4;
                        for (s8 place = first; place < first + 4; place++) {
                            if (fn_800BAA30(lbl_8047CE18[place]._0_7_1) == NULL) {
                                fn_800BAAD8(lbl_8047CE18[place]._0_7_1, 0x98, 0xE4);
                                fn_800C4E14(lbl_8047CE18[place]._0_7_1, fn_800BAA30(lbl_8047CE18[place]._0_7_1));
                            }
                        }
                    }
                } else {
                    fn_800BA5B8(0x1B);
                    fn_80253DF0(fn_800BA98C(6), 8, TRUE);
                    fn_80253DF0(fn_800BA98C(4), 8, FALSE);
                    fn_80253DB0(fn_800BA98C(6), 2, 0);
                    fn_800598F8(0, 0);
                    switch (fn_80162A90(0x18)) {
                        case 1:  fn_8015C308(0xE, fn_802502F4(0x30AB)); break;
                        case 3:  fn_8015C308(0xE, fn_802502F4(0x30AD)); break;
                        case 4:
                        default: fn_8015C308(0xE, fn_802502F4(0x30AE)); break;
                    }
                    switch (settings->_4c) {
                        case 0:  fn_8015C308(0xF, fn_802502F4(0x2D34)); break;
                        case 1:  fn_8015C308(0xF, fn_802502F4(0x2D33)); break;
                        default: fn_8015C308(0xF, fn_802502F4(0x2D35)); break;
                    }
                }
            }
            break;

        case 0xB:
            if (fn_80253DD0(fn_800BA98C(0x1B)) == 3) {
                fn_80253DF0(fn_800BA98C(0x1B), 8, FALSE);
                fn_80253DF0(fn_800BA98C(0x19), 8, FALSE);
                fn_80253DF0(fn_800BA98C(0xC), 8, TRUE);
                fn_80253DF0(fn_800BA98C(0), 8, TRUE);
                fn_80253DF0(fn_800BA98C(4), 8, TRUE);
                fn_80253DF0(fn_800BA98C(0xF), 8, TRUE);

                fn_80253DB0(fn_800BA98C(4), 2, 0);
                fn_80253DB0(fn_800BA98C(0xF), 9, 0);
                fn_800BA558(2);
                fn_800BA5B8(0);
            }
            break;
        case 0x1B:
            if (fn_80253DD0(fn_800BA98C(6)) == 3) {
                key = static_cast<u16>(fn_80059A6C(0x39, 1, 0, 1));
                switch (fn_80162A90(0x18)) {
                    case 1:  fn_8015C308(0xE, fn_802502F4(0x30AB)); break;
                    case 3:  fn_8015C308(0xE, fn_802502F4(0x30AD)); break;
                    case 4:
                    default: fn_8015C308(0xE, fn_802502F4(0x30AE)); break;
                }
                switch (settings->_4c) {
                    case 0:  fn_8015C308(0xF, fn_802502F4(0x2D34)); break;
                    case 1:  fn_8015C308(0xF, fn_802502F4(0x2D33)); break;
                    default: fn_8015C308(0xF, fn_802502F4(0x2D35)); break;
                }

                if (key == RESULT_CANCELLED) {
                    fn_800BA5B8(0x1C);
                    fn_80253DB0(fn_800BA98C(6), 1, 0);
                    fn_8005A4CC(BUTTON_SOUND_PRESS);
                }
            }
            break;
        case 0x1C:
            if (fn_80253DD0(fn_800BA98C(6)) == 3) {
                fn_80253DF0(fn_800BA98C(6), 8, FALSE);
                if (fn_800E63E4(2)) {
                    fn_80056458(FALSE);
                }
                fn_80056274();
                lbl_8063F640->fn_802267A8(0x834);
                fn_80057FB4(2);
            }
            break;
    }
    return key;
}

// TODO Update of the screen 5, which saves the chosen record to the memory of the Wii Remote 1 or 2: fn_801613BC starts
// a check or a write, and fn_80161504 gives its result.
s32 fn_800DEC68() {
    Unk8011C974 *object = fn_8011C974();
    u32 key;
    switch (fn_800BA5CC()) {
        case 0:
            fn_800BA5B8(1);
            fn_80253DF0(fn_800BA98C(0xC), 8, FALSE);
            fn_80253DF0(fn_800BA98C(0xF), 8, FALSE);
            fn_80253DF0(fn_800BA98C(0x1D), 8, TRUE);
            fn_80253DB0(fn_800BA98C(0x1D), 6, 0);
            fn_80253DB0(fn_800BA98C(0), 4, 0);
            fn_800BA9F0(0, 0x5158);
            lbl_8063EF01 = 0;
            lbl_8063EF02 = 0;
            break;
        case 1:
            if (fn_80253DD0(fn_800BA98C(0x1D)) == 3) {
                fn_800BA5B8(2);
                fn_800598F8(0, 0);
                fn_800599C8(10, 0, 0, 11, 0, 0);
                fn_800599C8(11, 0, 10, 1, 0, 0);
                fn_800599C8(1, 0, 11, 0, 0, 0);
            }
            break;
        case 2: {
            u32 result = fn_80059A6C(0x29, 10, 0, 1);
            key = static_cast<u16>(result);
            if (result & RESULT_PRESSED) {
                switch (key) {
                    case 1:
                    case RESULT_CANCELLED:
                        fn_80253DB0(fn_800BA98C(0), 1, 0);
                        fn_80253DB0(fn_800BA98C(0x1D), 4, 0);
                        fn_800BA5B8(0x13);
                        fn_8005A4CC(BUTTON_SOUND_BACK);
                        break;
                    case 10:
                        fn_80253DB0(fn_800BA98C(0), 3, 0);
                        fn_80253DB0(fn_800BA98C(0x1D), 5, 0);
                        lbl_8063EF01 = REMOTE_CHECK_1;
                        fn_800BA5B8(0xB);
                        fn_8005A4CC(BUTTON_SOUND_PRESS);
                        fn_800097F0();
                        break;
                    case 11:
                        fn_80253DB0(fn_800BA98C(0), 3, 0);
                        fn_80253DB0(fn_800BA98C(0x1D), 5, 0);
                        fn_800BA5B8(0xB);
                        lbl_8063EF01 = REMOTE_CHECK_2;
                        fn_8005A4CC(BUTTON_SOUND_PRESS);
                        fn_800097F0();
                        break;
                }
            } else {
                switch (key) {
                    case 1:
                        fn_80253DB0(fn_800BA98C(0), 0, 0);
                        fn_80253DB0(fn_800BA98C(0x1D), 4, 0);
                        break;
                    case 10:
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(0x1D), 0, 0);
                        break;
                    case 11:
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(0x1D), 2, 0);
                        break;
                }
            }
            break;
        }
        case 0xB:
            if (fn_80253DD0(fn_800BA98C(0x1D)) == 3) {
                fn_80253DF0(fn_800BA98C(0), 8, FALSE);
                fn_80253DF0(fn_800BA98C(4), 8, FALSE);
                fn_80253DF0(fn_800BA98C(0x1D), 8, FALSE);
                fn_801613BC(&object->_4984[0], lbl_8063EF01, TRUE);
                fn_800BA5B8(3);
                fn_8015C308(0x17, reinterpret_cast<const void *>(lbl_8063EF01 == REMOTE_CHECK_1 ? 1 : 2));
                fn_800564B8(1, 0x550E);
            }
            break;
        case 3: {
            BOOL finished = TRUE;
            fn_800564B8(1, 0x550E);
            switch (fn_80161504()) {
                case 0:
                    fn_800564B8(1, 0x550E);
                    finished = FALSE;
                    break;
                case -6: {
                    fn_800564B8(1, 0x550E);
                    u8 index = getChosenRow();
                    fn_800BA5B8(10);
                    lbl_8063EF02 = REMOTE_EMPTY;
                    finished = FALSE;
                    if (lbl_8063EF01 == REMOTE_CHECK_1) {
                        lbl_8063EF01 = REMOTE_WRITE_1;
                    } else {
                        lbl_8063EF01 = REMOTE_WRITE_2;
                    }
                    fn_801613BC(fn_800E5AD0(lbl_8047CE18[index]._0_7_1), lbl_8063EF01, TRUE);
                    break;
                }
                case -5:
                    fn_800BA5B8(4);
                    lbl_8063EF02 = REMOTE_OTHER;
                    break;
                case -7:
                case 1:
                    fn_800BA5B8(4);
                    lbl_8063EF02 = REMOTE_SAME_GAME;
                    break;
                case -1: fn_800BA5B8(0xE); break;
                case -2: fn_800BA5B8(0xF); break;
                case -3: fn_800BA5B8(0x10); break;
                default: fn_800BA5B8(0x11); break;
            }
            if (finished) {
                fn_800097D8();
            }
            break;
        }
        case 4: fn_800BA5B8(5); break;
        case 5:
            if (fn_80253DD0(fn_800BA98C(0x1D)) == 3) {
                fn_80253DF0(fn_800BA98C(0x1D), 8, FALSE);
                fn_80253DF0(fn_800BA98C(0), 8, FALSE);
                fn_80253DF0(fn_800BA98C(0x1E), 8, TRUE);
                fn_80253DB0(fn_800BA98C(0x1E), 6, 0);
                fn_800BA5B8(6);
            }
            break;
        case 6:
            if (fn_80253DD0(fn_800BA98C(0x1E)) == 3) {
                fn_800BA5B8(7);
                fn_800598F8(0, 0);
                fn_800599C8(10, 0, 0, 11, 0, 0);
                fn_800599C8(11, 0, 10, 0, 0, 0);
            }
            break;
        case 7: {
            u32 result = fn_80059A6C(0, 11, 0, 1);
            key = static_cast<u16>(result);
            if (result & RESULT_PRESSED) {
                switch (key) {
                    case 10:
                        fn_80253DB0(fn_800BA98C(0x1E), 2, 0);
                        fn_800BA5B8(8);
                        fn_800097F0();
                        if (lbl_8063EF01 == REMOTE_CHECK_1) {
                            lbl_8063EF01 = REMOTE_WRITE_1;
                        } else {
                            lbl_8063EF01 = REMOTE_WRITE_2;
                        }
                        break;
                    case 11:
                        fn_80253DB0(fn_800BA98C(0x1E), 3, 0);
                        fn_800BA5B8(8);
                        break;
                }
            } else {
                switch (key) {
                    case 10: fn_80253DB0(fn_800BA98C(0x1E), 0, 0); break;
                    case 11: fn_80253DB0(fn_800BA98C(0x1E), 1, 0); break;
                }
            }
            break;
        }
        case 8:
            if (fn_80253DD0(fn_800BA98C(0x1E)) == 3) {
                if (fn_80253DE0(fn_800BA98C(0x1E)) == 2) {
                    fn_800BA5B8(9);
                } else {
                    fn_80056274();
                    fn_800BA5B8(0x12);
                }
            }
            break;
        case 9:
            if (fn_80253DD0(fn_800BA98C(0x1E)) == 3) {
                fn_80253DF0(fn_800BA98C(0x1E), 8, FALSE);
                u8 index = getChosenRow();
                fn_801613BC(fn_800E5AD0(lbl_8047CE18[index]._0_7_1), lbl_8063EF01, TRUE);
                fn_800BA5B8(10);
            }
            break;
        case 10: {
            BOOL finished = TRUE;
            switch (fn_80161504()) {
                case 0: finished = FALSE; break;
                case 1:
                    fn_800BA5B8(0xD);
                    fn_8000B170(0x25E, 0, 1.f);
                    break;
                case -1: fn_800BA5B8(0xE); break;
                case -2: fn_800BA5B8(0xF); break;
                case -3: fn_800BA5B8(0x10); break;
                default: fn_800BA5B8(0x11); break;
            }
            if (finished) {
                fn_800097D8();
            }
            break;
        }
        case 0xD:
            switch (lbl_8063EF01) {
                case REMOTE_WRITE_1:
                case REMOTE_CHECK_1: fn_8015C308(0x17, reinterpret_cast<const void *>(1)); break;
                case REMOTE_WRITE_2:
                case REMOTE_CHECK_2: fn_8015C308(0x17, reinterpret_cast<const void *>(2)); break;
            }
            fn_800564B8(1, 0x514B);
            if (fn_80059A6C(0x90, 1, 0, 1) == RESULT_PRESSED) {
                fn_800BA5B8(0x12);
                fn_80056274();
            }
            break;
        case 0xE:
        case 0x10:
        case 0x11:
            switch (lbl_8063EF01) {
                case REMOTE_WRITE_1:
                case REMOTE_CHECK_1: fn_8015C308(0x17, reinterpret_cast<const void *>(1)); break;
                case REMOTE_WRITE_2:
                case REMOTE_CHECK_2: fn_8015C308(0x17, reinterpret_cast<const void *>(2)); break;
            }
            fn_800564B8(1, 0x514C);
            if (fn_80059A6C(0x90, 1, 0, 1) == RESULT_PRESSED) {
                fn_800BA5B8(0x12);
                fn_80056274();
            }
            break;
        case 0xF:
            switch (lbl_8063EF01) {
                case REMOTE_WRITE_1:
                case REMOTE_CHECK_1: fn_8015C308(0x17, reinterpret_cast<const void *>(1)); break;
                case REMOTE_WRITE_2:
                case REMOTE_CHECK_2: fn_8015C308(0x17, reinterpret_cast<const void *>(2)); break;
            }
            fn_800564B8(1, 0x514D);
            if (fn_80059A6C(0x90, 1, 0, 1) == RESULT_PRESSED) {
                fn_800BA5B8(0x12);
                fn_80056274();
            }
            break;
        case 0x12:
            if (fn_800562F8()) {
                fn_80057FB4(2);
                if (fn_800E63E4(2)) {
                    fn_80056458(FALSE);
                }
                fn_80253DF0(fn_800BA98C(0x1D), 8, FALSE);
                fn_80253DF0(fn_800BA98C(0x1E), 8, FALSE);
                lbl_8063F640->fn_802267A8(0x834);
            }
            break;
        case 0x13:
            if (fn_80253DD0(fn_800BA98C(0x1D)) == 3) {
                fn_80253DB0(fn_800BA98C(0x1D), 5, 0);
                fn_80253DB0(fn_800BA98C(0), 3, 0);
                fn_800BA5B8(0x14);
            }
            break;
        case 0x14:
            if (fn_80253DD0(fn_800BA98C(0x1D)) == 3) {
                fn_80253DF0(fn_800BA98C(0x1D), 8, FALSE);
                fn_800BA558(2);
                fn_800BA5B8(0);
            }
            break;
    }
    return key;
}

// TODO Update of the screen 9: the name of the current record is edited. If the value 0x11 is 1, the record then
// exchanges its rank with the chosen entry of lbl_8047CE18 and is added to the list that the screen 13 kept in the
// second half of the array, which becomes the shown one again, with a particle effect.
s32 fn_800DF7B0() {
    switch (fn_800BA5CC()) {
        case 0:
            if (fn_80059A6C(0x90, 0, 0, 1) || fn_80162A90(0x51) == 1 || fn_80162A90(0x18) == 2) {
                if (fn_800BA7EC(0x11) == 1) {
                    fn_800AA508(4, fn_800E59B8(0, 0), fn_800E55A8());
                } else {
                    fn_800AA508(3, fn_800E59B8(0, 0), fn_800E55A8());
                }
                fn_800BA5B8(1);
                fn_800D149C(0);
            }
            break;
        case 1:
            if (!fn_800ABAE8()) {
                if (fn_800BA7EC(0x11) == 1) {
                    for (s32 i = 0; i < 18; i++) {
                        fn_800C516C(fn_800C4CF8(i));
                    }
                    u8 slot = fn_800E5224(0xB, 0);
                    fn_800E5460(4, 1, slot);
                    u8 rank = fn_800E5224(0, slot);
                    u8 kind = fn_800E5224(5, slot);
                    s32 index = fn_800BA7EC(0xE);
                    u32 first = fn_800BA7EC(0x12) * 4;
                    index = first + index;
                    fn_800E5460(0, fn_800E5224(0, lbl_8047CE18[index]._0_7_1), slot);
                    fn_800E5460(5, 1, slot);
                    fn_800E5460(0, rank, lbl_8047CE18[index]._0_7_1);
                    fn_800E5460(5, kind, lbl_8047CE18[index]._0_7_1);
                    lbl_8047CE18[fn_800BA7EC(1) + LISTED_RECORDS]._0_7_1 = slot;
                    lbl_8047CE18[fn_800BA7EC(1) + LISTED_RECORDS]._0_0 = 0;
                    if (fn_800BAA30(slot) == NULL) {
                        fn_800BAAD8(slot, 0x98, 0xE4);
                    }
                    fn_800C4E14(slot, fn_800BAA30(slot));
                    fn_800BA61C(1, fn_800BA7EC(1) + 1);
                    fn_800BA61C(3, fn_800BA7EC(3) - 1);
                    fn_800BA61C(0x11, 0);
                    fn_800BA61C(9, (fn_800BA7EC(1) + 3) % 4 + 0xF);
                    fn_800BA61C(0, (fn_800BA7EC(1) + 3) / 4 - 1);
                    fn_800BA5B8(3);
                    fn_80253DB0(fn_800BA98C(0xF), 9, 0);
                    fn_80253DF0(fn_800BA98C(0xF), 9, 0);
                    fn_80253DF0(fn_800BA98C(0xF), 10, 1);
                    fn_80253DF0(fn_800BA98C(0xF), 8, TRUE);

                    for (u8 i = 0; i < LISTED_RECORDS; i++) {
                        lbl_8047CE18[i] = lbl_8047CE18[i + LISTED_RECORDS];
                    }
                } else {
                    fn_800BA5B8(2);
                }
                fn_800AB9EC();
            }
            break;
        case 2:
            fn_800BA558(6);
            fn_800BA5B8(0);
            fn_80253DB0(fn_800BA98C(4), 2, 0);
            break;
        case 3:
            if (fn_80253DD0(fn_800BA98C(0xF)) == 3) {
                lbl_8063EF04 = new GSparticle(GScache::getCachedFile(0x3F4, 0x1CFA0A00));
                if (lbl_8063EF04 != NULL) {
                    NodeAccess::setLocalScale(lbl_8063EF04, GSvec(0.8f, 0.8f, 0.8f));
                    setFlags(lbl_8063EF04);
                    start(lbl_8063EF04);
                    NodeAccess::setLocalTranslation(lbl_8063EF04, GSvec(11.f, 8.f, 0.f));
                }
                fn_800BA5B8(4);
                lbl_8063EED8->_000 = VideoAccess::get_a0(GSrender::sInstance) / GSrender::sInstance->getRefreshRate();
                fn_8000B170(0x260, 0, 1.f);
            }
            break;
        case 4: {
            f32 length = getLength(lbl_8063EF04);
            if (static_cast<f32>(VideoAccess::get_a0(GSrender::sInstance) / GSrender::sInstance->getRefreshRate() -
                                 lbl_8063EED8->_000) > 0.5 + length) {
                if (fn_80162A90(0x51)) {
                    fn_800D149C(1);
                } else {
                    fn_800D149C(7);
                }
                lbl_8063EED8->_000 = VideoAccess::get_a0(GSrender::sInstance) / GSrender::sInstance->getRefreshRate();
                fn_800BA5B8(5);
                delete lbl_8063EF04;
                lbl_8063EF04 = NULL;
                for (s32 i = 0; i < 6; i++) {
                    fn_800C516C(fn_800C4CF8(i));
                }
            }
            break;
        }
        case 5:
            if (static_cast<f32>(VideoAccess::get_a0(GSrender::sInstance) / GSrender::sInstance->getRefreshRate() -
                                 lbl_8063EED8->_000) > 2.0 ||
                fn_80059A6C(0x90, 0, 0, 1)) {
                fn_80253DB0(fn_800BA98C(0xF), 8, 0);
                fn_800BA5B8(6);
                fn_800D149C(0);
            }
            break;
        case 6:
            if (fn_80253DD0(fn_800BA98C(0xF)) == 3) {
                u8 first = fn_800BA7EC(0) * 4;
                for (u8 i = first; i < first + 4; i++) {
                    if (i >= fn_800BA7EC(1) - 1) {
                        break;
                    }
                    if (fn_800BAA30(lbl_8047CE18[i]._0_7_1) == NULL) {
                        fn_800BAAD8(lbl_8047CE18[i]._0_7_1, 0x98, 0xE4);
                        fn_800C4E14(lbl_8047CE18[i]._0_7_1, fn_800BAA30(lbl_8047CE18[i]._0_7_1));
                    }
                }
                if (fn_800BA7EC(0) != 0) {
                    u8 first = (fn_800BA7EC(0) - 1) * 4;
                    for (u8 i = first; i < first + 4; i++) {
                        if (fn_800BAA30(lbl_8047CE18[i]._0_7_1) == NULL) {
                            fn_800BAAD8(lbl_8047CE18[i]._0_7_1, 0x98, 0xE4);
                            fn_800C4E14(lbl_8047CE18[i]._0_7_1, fn_800BAA30(lbl_8047CE18[i]._0_7_1));
                        }
                    }
                }
                lbl_8063EED8->_000 = VideoAccess::get_a0(GSrender::sInstance) / GSrender::sInstance->getRefreshRate();
                if (fn_80162A90(0x51)) {
                    fn_800D149C(0);
                    fn_800BA558(2);
                    fn_800BA5B8(1);
                    fn_80162934(0x51);
                } else {
                    fn_800BA5B8(1000);
                }
                // Twice in the original.
                fn_80253DF0(fn_800BA98C(0xC), 8, TRUE);
                fn_80253DF0(fn_800BA98C(0xC), 8, TRUE);
                fn_80253DF0(fn_800BA98C(4), 8, TRUE);
                fn_80253DF0(fn_800BA98C(0), 8, TRUE);
                fn_80253DB0(fn_800BA98C(4), 2, 0);
                fn_80253DB0(fn_800BA98C(0), 4, 0);
                fn_80253DB0(fn_800BA98C(0xC), 0x18, 0);
                fn_80253DB0(fn_800BA98C(0xF), 9, 0);
                fn_800BA9F0(0, 0x2CE3);
                fn_800BA9F0(1, 0xFFFF);
                lbl_8063EEEE = 0x103A;
                if (fn_800BA7EC(1) == 1) {
                    lbl_8063EEEE &= ~2;
                }
            }
            break;
        case 1000:
            fn_800D149C(8);
            if (fn_80059A6C(0x90, 0, 0, 1)) {
                fn_800D149C(9);
                lbl_8063EED8->_000 = VideoAccess::get_a0(GSrender::sInstance) / GSrender::sInstance->getRefreshRate();
                fn_800BA5B8(1001);
            }
            break;
        case 1001:
            fn_800D149C(9);
            if (fn_80059A6C(0x90, 0, 0, 1)) {
                fn_800D149C(10);
                lbl_8063EED8->_000 = VideoAccess::get_a0(GSrender::sInstance) / GSrender::sInstance->getRefreshRate();
                fn_800BA5B8(1002);
            }
            break;
        case 1002:
            fn_800D149C(10);
            if (fn_80059A6C(0x90, 0, 0, 1)) {
                fn_800D149C(0);
                fn_800BA558(2);
                fn_800BA5B8(1);
                fn_80162934(0x51);
            }
            break;
    }
    return -1;
}

// TODO Moves a value too close to 0 away from it, on the same side.
void fn_800E0244(f32 *arg0) {
    if (*arg0 < 0.00001f && *arg0 > -0.00001f) {
        *arg0 = *arg0 < 0.f ? -0.00001f : 0.00001f;
    }
}

// TODO Update of the screen 1, which shows a record, with a button that hands it to fn_80131E48.
s32 fn_800E027C() {
    Unk8015F6E0 *save = fn_8015F6E0();
    s32 slot = 0;
    switch (fn_800BA7EC(9)) {
        case 0xF:  break;
        case 0x10: slot = 1; break;
        case 0x11: slot = 2; break;
        case 0x12: slot = 3; break;
    }
    s8 index = slot + fn_800BA7EC(0) * 4;
    Unk80058EA0 *record = fn_800E5AD0(lbl_8047CE18[index]._0_7_1);
    u32 key;
    switch (fn_800BA5CC()) {
        case 0:
            if (record->_545_7_6 <= 1) {
                record->_548 = save->_00010;
            }
            fn_800BA5B8(1);
            fn_80253DF0(fn_800BA98C(0xE), 8, TRUE);
            fn_80253DF0(fn_800BA98C(0xC), 8, TRUE);
            fn_80253DB0(fn_800BA98C(0), 4, 0);
            fn_80253DB0(fn_800BA98C(0xC), 0x18, 0);
            fn_80253DB0(fn_800BA98C(0xE), 2, 0);
            lbl_8063EEEE = 0x20;
            if (fn_80162A90(0x18) == 3) {
                lbl_8063EEEE |= 0x10;
            }
            switch (fn_800E63D0()) {
                case 0:
                case 1:
                    switch (fn_80162A90(0x18)) {
                        case 1: fn_800BA9F0(0, 0x2CE3); break;
                        case 2: fn_800BA9F0(0, 0x2CE4); break;
                        case 3: fn_800BA9F0(0, 0x2CE5); break;
                        case 4: fn_800BA9F0(0, 0x2CE6); break;
                    }
                    break;
                case 2:
                    if (fn_800E63E4(1)) {
                        fn_800BA9F0(0, 0x46B3);
                    } else {
                        fn_800BA9F0(0, 0x2CF4);
                    }
                    break;
            }
            break;
        case 1:
            if (fn_80253DD0(fn_800BA98C(0)) == 3) {
                fn_800598F8(0, 0);
                fn_80253DB0(fn_800BA98C(0xC), 4, 0);
                fn_800BA5B8(2);
                fn_800599C8(1, 0, 6, 0, 0, 0);
                fn_800599C8(6, 0, lbl_8063EEEE & 0x10 ? 5 : 0, 1, 0, 0);
                fn_800599C8(5, 0, 0, 6, 0, 0);
            }
            break;
        case 2: {
            u32 result = fn_800D7BF8(0x29, 6);
            key = static_cast<u16>(result);
            if (result & RESULT_PRESSED) {
                if (key == 6) {
                    fn_80253DB0(fn_800BA98C(0), 2, 0);
                    fn_80253DB0(fn_800BA98C(0xC), 0xF, 0);
                    fn_800BA5B8(3);
                    fn_8005A4CC(BUTTON_SOUND_PRESS);
                } else if (key == 5) {
                    fn_80253DB0(fn_800BA98C(0), 2, 0);
                    fn_80253DB0(fn_800BA98C(0xC), 0xE, 0);
                    fn_800BA5B8(3);
                    fn_8005A4CC(BUTTON_SOUND_PRESS);
                } else if (key == 1 || key == RESULT_CANCELLED) {
                    fn_80253DB0(fn_800BA98C(0), 1, 0);
                    fn_80253DB0(fn_800BA98C(0xC), 0x16, 0);
                    fn_800BA5B8(3);
                    fn_8005A4CC(BUTTON_SOUND_BACK);
                }
            } else {
                if (key == 1) {
                    fn_80253DB0(fn_800BA98C(0), 0, 0);
                    fn_80253DB0(fn_800BA98C(0xC), 0x16, 0);
                    fn_800BA9F0(1, 0x2D10);
                } else if (key == 5) {
                    fn_80253DB0(fn_800BA98C(0), 2, 0);
                    fn_80253DB0(fn_800BA98C(0xC), 3, 0);
                    fn_800BA9F0(1, 0x2D1C);
                } else if (key == 6) {
                    fn_80253DB0(fn_800BA98C(0), 2, 0);
                    fn_80253DB0(fn_800BA98C(0xC), 4, 0);
                    fn_800BA9F0(1, 0x2D14);
                }
            }
            break;
        }
        case 3:
            if ((fn_80253DD0(fn_800BA98C(0)) == 3 || fn_80253DE0(fn_800BA98C(0)) == 2) &&
                (fn_80253DD0(fn_800BA98C(0xC)) == 3 || fn_80253DE0(fn_800BA98C(0xC)) == 0x16)) {
                if (fn_80253DE0(fn_800BA98C(0xC)) == 0x16) {
                    fn_800BA5B8(4);
                } else if (fn_80253DE0(fn_800BA98C(0xC)) == 0xE) {
                    fn_80253DB0(fn_800BA98C(4), 1, 0);
                    fn_800BA5B8(6);
                } else {
                    fn_800BA5B8(5);
                }
                fn_80253DB0(fn_800BA98C(0), 3, 0);
                fn_80253DB0(fn_800BA98C(0xC), 0x17, 0);
                fn_80253DB0(fn_800BA98C(0xE), 1, 0);
            }
            break;
        case 4:
            if (fn_80253DD0(fn_800BA98C(0)) == 3) {
                fn_80253DF0(fn_800BA98C(0xC), 8, TRUE);
                fn_80253DF0(fn_800BA98C(0xF), 8, TRUE);
                fn_80253DF0(fn_800BA98C(0xE), 8, FALSE);
                fn_800BA558(0);
                fn_800BA5B8(0);
            }
            break;
        case 5:
            if (fn_80253DD0(fn_800BA98C(0)) == 3) {
                fn_80253DF0(fn_800BA98C(0xC), 8, TRUE);
                fn_80253DF0(fn_800BA98C(0xE), 8, FALSE);
                fn_800BA558(2);
                fn_800BA5B8(0);
            }
            break;
        case 6:
            if (fn_80253DD0(fn_800BA98C(0)) == 3) {
                fn_80253DF0(fn_800BA98C(4), 8, FALSE);
                fn_80253DF0(fn_800BA98C(0), 8, FALSE);
                fn_80253DF0(fn_800BA98C(0xC), 8, FALSE);
                fn_80253DF0(fn_800BA98C(0xE), 8, FALSE);
                fn_800BA5B8(7);
                fn_80131E48(1, record);
            }
            break;
        case 7:
            if (fn_80131FC4()) {
                fn_800BA5B8(8);
                fn_80253DF0(fn_800BA98C(4), 8, TRUE);
                fn_80253DF0(fn_800BA98C(0), 8, TRUE);
                fn_80253DF0(fn_800BA98C(0xC), 8, TRUE);
                fn_80253DF0(fn_800BA98C(0xE), 8, TRUE);
                fn_80253DB0(fn_800BA98C(4), 2, 0);
                fn_80253DB0(fn_800BA98C(0), 4, 0);
                fn_80253DB0(fn_800BA98C(0xC), 0x18, 0);
                fn_80253DB0(fn_800BA98C(0xE), 2, 0);
            }
            break;
        case 8:
            if (fn_80253DD0(fn_800BA98C(0)) == 3) {
                fn_800598F8(0, 0);
                fn_800BA5B8(2);
                fn_800599C8(1, 0, 6, 0, 0, 0);
                fn_800599C8(6, 0, 5, 1, 0, 0);
                fn_800599C8(5, 0, 0, 6, 0, 0);
            }
            break;
    }
    return key;
}

// TODO Fixed messages of a layout; the element 5 or 9 gets 0x2D58, depending on fn_800E5224(1, -1).
void fn_800E0C80(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 4: fn_80253EB4(handle, element, 2, 0x2D56); break;
        case 5:
            if (!fn_800E5224(1, -1)) {
                fn_80253EB4(handle, element, 2, 0x2D58);
            }
            break;
        case 8: fn_80253EB4(handle, element, 2, 0x2D57); break;
        case 9:
            if (fn_800E5224(1, -1)) {
                fn_80253EB4(handle, element, 2, 0x2D58);
            }
            break;
    }
}

// TODO Six fixed messages of a layout, and its element that is always hidden.
void fn_800E0D78(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 9:  fn_80253EB4(handle, element, 2, 0x2D77); break;
        case 12: fn_80253EB4(handle, element, 2, 0x2D78); break;
        case 15: fn_80253EB4(handle, element, 2, 0x2D79); break;
        case 18: fn_80253EB4(handle, element, 2, 0x2D7A); break;
        case 21: fn_80253EB4(handle, element, 2, 0x2D7B); break;
        case 24: fn_80253EB4(handle, element, 2, 0x2D7C); break;
        case 29: fn_80253EB4(handle, element, 1, 0); break;
    }
}

// TODO Fixed messages of a layout, and the one of the value 7 of fn_800BA7EC; the element 12 or 15 gets 0x2D58,
// depending on fn_800E519C.
void fn_800E0E84(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 5: fn_80253EB4(handle, element, 2, 0x2D85); break;
        case 6: {
            u32 message; // unset if the value 7 is 0, as in the original
            switch (fn_800BA7EC(7)) {
                case 0: break;
                case 1: message = 0x2D86; break;
                case 2: message = 0x2D88; break;
                case 3: message = 0x2D8A; break;
                case 4: message = 0x2D8C; break;
                case 5: message = 0x2D8E; break;
                case 6: message = 0x2D90; break;
                case 7: message = 0x2D92; break;
            }
            fn_80253EB4(handle, element, 2, message);
            break;
        }
        case 11: fn_80253EB4(handle, element, 2, 0x2D94); break;
        case 14: fn_80253EB4(handle, element, 2, 0x2D95); break;
        case 17: fn_80253EB4(handle, element, 2, 0x2D93); break;
        case 12:
            if (!fn_800E519C(static_cast<u8>(fn_800BA7EC(7)), NULL)) {
                fn_80253EB4(handle, element, 2, 0x2D58);
            }
            break;
        case 15:
            if (fn_800E519C(static_cast<u8>(fn_800BA7EC(7)), NULL)) {
                fn_80253EB4(handle, element, 2, 0x2D58);
            }
            break;
    }
}

// TODO Texts of the seven rows of a list: lbl_8047CD10 holds the entries, and fn_800BA7EC(0x10) the first visible one,
// counted from 1; the first row is the one before it.
void fn_800E1020(s16 handle, Unk8025402C *element) {
    s32 id;
    s8 first;
    s8 index = -1;
    fn_80253E8C(handle, element, 3, &id);
    switch (fn_80253DE0(handle)) {
        case 0x10: first = fn_800BA7EC(0x10) - 1; break;
        case 0xF:  first = fn_800BA7EC(0x10) - 2; break;
        default:   first = fn_800BA7EC(0x10) - 2; break;
    }
    switch (id) {
        case 0:  fn_80253EB4(handle, element, 1, 0); break;
        case 3:  index = first; break;
        case 6:  index = first + 1; break;
        case 9:  index = first + 2; break;
        case 12: index = first + 3; break;
        case 15: index = first + 4; break;
        case 18: index = first + 5; break;
        case 21: index = first + 6; break;
    }
    if (index >= 0 && index < fn_800BA7EC(0xF)) {
        u32 message = lbl_8063CE34._38.fn_803963A4(lbl_8047CD10[index]._0_15_2 + fn_800E55A8() * ENTRY_COUNT);
        if (lbl_8047CD10[index]._0_15_2 == 0x11) {
            u32 species = BoxPokemon_GetValue(fn_800E5DEC(0, 0xFF)->boxMon(), MON_DATA_SPECIES, NULL);
            fn_8015C308(0x15, fn_802502F4(lbl_8063CE34.speciesData.fn_80391F94(species)));
        }
        Unk80250F18_88 *value;
        fn_80253E8C(handle, element, 5, &value);
        Unk80250F18_88 *text = value;
        u16 *buffer = lbl_8047D1D8[index % 7];
        text->_0 = buffer;
        fn_802503D8(message, buffer);
        switch (lbl_8047CD10[index]._0_1_0) {
            case 0: text->_4.r = text->_4.g = text->_4.b = 0xFF; break;
            case 1:
                text->_4.r = text->_4.g = 0xFF;
                text->_4.b = 0;
                break;
            case 2: text->_4.r = text->_4.g = text->_4.b = 0x80; break;
        }
        text->_4.a = element->_5;
        text->_9 = 0x84;
        fn_80253EB4(handle, element, 2, -2);
    }
}

// TODO Three fixed messages of a layout, and its element that is always hidden.
void fn_800E12B4(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 3:  fn_80253EB4(handle, element, 1, 0); break;
        case 9:  fn_80253EB4(handle, element, 2, 0x5160); break;
        case 12: fn_80253EB4(handle, element, 2, 0x5161); break;
        case 6:  fn_80253EB4(handle, element, 2, 0x5164); break;
    }
}

// TODO Messages of a layout: one that depends on lbl_8063EF01 and lbl_8063EF02, and two white texts.
void fn_800E1378(s16 handle, Unk8025402C *element) {
    s32 id;
    Unk80250F18_88 *value;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 4:
            if (lbl_8063EF01 == REMOTE_CHECK_1 || lbl_8063EF01 == REMOTE_WRITE_1) {
                fn_8015C308(0x17, reinterpret_cast<const void *>(1));
            } else {
                fn_8015C308(0x17, reinterpret_cast<const void *>(2));
            }
            if (lbl_8063EF02 == REMOTE_SAME_GAME) {
                fn_80253EB4(handle, element, 2, 0x5159);
            } else {
                fn_80253EB4(handle, element, 2, 0x515A);
            }
            break;
        case 6: {
            fn_80253E8C(handle, element, 5, &value);
            Unk80250F18_88 *text = value;
            u16 *buffer = lbl_8047D1D8[0];
            text->_0 = buffer;
            fn_802503D8(0x515C, buffer);
            text->_4.r = text->_4.g = text->_4.b = 0xFF;
            text->_9 = 0x85;
            fn_80253EB4(handle, element, 2, -2);
            break;
        }
        case 8: {
            fn_80253E8C(handle, element, 5, &value);
            Unk80250F18_88 *text = value;
            u16 *buffer = lbl_8047D1D8[1];
            text->_0 = buffer;
            fn_802503D8(0x515D, buffer);
            text->_4.r = text->_4.g = text->_4.b = 0xFF;
            text->_9 = 0x85;
            fn_80253EB4(handle, element, 2, -2);
            break;
        }
    }
}

// TODO Two fixed messages of a layout.
void fn_800E1504(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 5: fn_80253EB4(handle, element, 2, 0x2D27); break;
        case 7: fn_80253EB4(handle, element, 2, 0x2D28); break;
    }
}

// The area of the element is the one of a button of fn_80059A6C.
static inline void setButtonArea(s16 handle, Unk802540F8 *element, int id, Unk80058FD4 *quad) {
    fn_80253EDC(handle, element, 6, quad);
    fn_80059A3C(id, quad);
}

// TODO Five buttons: the areas that can be pointed at for one layout, their centered labels for the others.
void fn_800E1598(s16 handle, Unk802540F8 *element) {
    s32 id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 5:
            fn_80253EDC(handle, element, 6, &quad);
            if (handle == fn_800BA98C(10)) {
                element->_88 |= 1;
                fn_80059A3C(2, &quad);
            } else {
                s32 y = quad._10[0] + (quad._10[2] - quad._10[0] - (fn_80250398(0x2D45, 0, 0) >> 16) + 0.5f) / 2.f;
                fn_80250134(0x2D45,
                            quad._00[0],
                            y,
                            quad._00[1] - quad._00[0],
                            quad._10[2] - quad._10[0],
                            0xFFFFFF00 | element->_0c._5);
            }
            break;
        case 8:
            fn_80253EDC(handle, element, 6, &quad);
            if (handle == fn_800BA98C(10)) {
                element->_88 |= 1;
                fn_80059A3C(3, &quad);
            } else {
                s32 y = quad._10[0] + (quad._10[2] - quad._10[0] - (fn_80250398(0x2D46, 0, 0) >> 16) + 0.5f) / 2.f;
                fn_80250134(0x2D46,
                            quad._00[0],
                            y,
                            quad._00[1] - quad._00[0],
                            quad._10[2] - quad._10[0],
                            0xFFFFFF00 | element->_0c._5);
            }
            break;
        case 11:
            fn_80253EDC(handle, element, 6, &quad);
            if (handle == fn_800BA98C(10)) {
                element->_88 |= 1;
                fn_80059A3C(4, &quad);
            } else {
                s32 y = quad._10[0] + (quad._10[2] - quad._10[0] - (fn_80250398(0x2D47, 0, 0) >> 16) + 0.5f) / 2.f;
                fn_80250134(0x2D47,
                            quad._00[0],
                            y,
                            quad._00[1] - quad._00[0],
                            quad._10[2] - quad._10[0],
                            0xFFFFFF00 | element->_0c._5);
            }
            break;
        case 14:
            fn_80253EDC(handle, element, 6, &quad);
            if (handle == fn_800BA98C(10)) {
                element->_88 |= 1;
                fn_80059A3C(5, &quad);
                if (fn_80162A90(0x18) == 2) {
                    element->_0c._2 = element->_0c._3 = element->_0c._4 = 0x80;
                }
            } else {
                s32 y = quad._10[0] + (quad._10[2] - quad._10[0] - (fn_80250398(0x2D48, 0, 0) >> 16) + 0.5f) / 2.f;
                if (fn_80162A90(0x18) == 2) {
                    fn_80250134(0x2D48,
                                quad._00[0],
                                y,
                                quad._00[1] - quad._00[0],
                                quad._10[2] - quad._10[0],
                                0x40404000 | element->_0c._5);
                } else {
                    fn_80250134(0x2D48,
                                quad._00[0],
                                y,
                                quad._00[1] - quad._00[0],
                                quad._10[2] - quad._10[0],
                                0xFFFFFF00 | element->_0c._5);
                }
            }
            break;
        case 17:
            fn_80253EDC(handle, element, 6, &quad);
            if (handle == fn_800BA98C(10)) {
                element->_88 |= 1;
                fn_80059A3C(6, &quad);
            } else {
                s32 y = quad._10[0] + (quad._10[2] - quad._10[0] - (fn_80250398(0x2D49, 0, 0) >> 16) + 0.5f) / 2.f;
                fn_80250134(0x2D49,
                            quad._00[0],
                            y,
                            quad._00[1] - quad._00[0],
                            quad._10[2] - quad._10[0],
                            0xFFFFFF00 | element->_0c._5);
            }
            break;
    }
}

// TODO Areas of two buttons that can be pointed at.
void fn_800E1B1C(s16 handle, Unk802540F8 *element) {
    s32 id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 1: setButtonArea(handle, element, 2, &quad); break;
        case 2: setButtonArea(handle, element, 3, &quad); break;
    }
}

// TODO Areas of six buttons that can be pointed at, and the shadowed text of each one.
void fn_800E1BBC(s16 handle, Unk802540F8 *element) {
    s32 id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 1:  setButtonArea(handle, element, 2, &quad); break;
        case 2:  setButtonArea(handle, element, 3, &quad); break;
        case 3:  setButtonArea(handle, element, 4, &quad); break;
        case 4:  setButtonArea(handle, element, 5, &quad); break;
        case 5:  setButtonArea(handle, element, 6, &quad); break;
        case 6:  setButtonArea(handle, element, 7, &quad); break;
        case 26: fn_80253F04(handle, element, 2, NULL); break;
        case 10: {
            fn_80253EDC(handle, element, 6, &quad);
            u32 color = 0xFFFFFF00 | element->_0c._5;
            fn_8015C308(0xE, fn_800E59B8(1, fn_800E519C(1, NULL)));
            fn_802501AC(fn_802502F4(0x2D96),
                        2,
                        quad._00[0] + 1.f,
                        quad._10[0] + 1.f,
                        quad._00[1] - quad._00[0],
                        quad._10[2] - quad._10[0],
                        color & 0xFF);
            fn_802501AC(fn_802502F4(0x2D96),
                        2,
                        quad._00[0],
                        quad._10[0],
                        quad._00[1] - quad._00[0],
                        quad._10[2] - quad._10[0],
                        color);
            break;
        }
        case 13: {
            fn_80253EDC(handle, element, 6, &quad);
            u32 color = 0xFFFFFF00 | element->_0c._5;
            fn_8015C308(0xE, fn_800E59B8(2, fn_800E519C(2, NULL)));
            fn_802501AC(fn_802502F4(0x2D96),
                        2,
                        quad._00[0] + 1.f,
                        quad._10[0] + 1.f,
                        quad._00[1] - quad._00[0],
                        quad._10[2] - quad._10[0],
                        color & 0xFF);
            fn_802501AC(fn_802502F4(0x2D96),
                        2,
                        quad._00[0],
                        quad._10[0],
                        quad._00[1] - quad._00[0],
                        quad._10[2] - quad._10[0],
                        color);
            break;
        }
        case 16: {
            fn_80253EDC(handle, element, 6, &quad);
            u32 color = 0xFFFFFF00 | element->_0c._5;
            fn_8015C308(0xE, fn_800E59B8(3, fn_800E519C(3, NULL)));
            fn_802501AC(fn_802502F4(0x2D96),
                        2,
                        quad._00[0] + 1.f,
                        quad._10[0] + 1.f,
                        quad._00[1] - quad._00[0],
                        quad._10[2] - quad._10[0],
                        color & 0xFF);
            fn_802501AC(fn_802502F4(0x2D96),
                        2,
                        quad._00[0],
                        quad._10[0],
                        quad._00[1] - quad._00[0],
                        quad._10[2] - quad._10[0],
                        color);
            break;
        }
        case 19: {
            fn_80253EDC(handle, element, 6, &quad);
            u32 color = 0xFFFFFF00 | element->_0c._5;
            fn_8015C308(0xE, fn_800E59B8(4, fn_800E519C(4, NULL)));
            fn_802501AC(fn_802502F4(0x2D96),
                        2,
                        quad._00[0] + 1.f,
                        quad._10[0] + 1.f,
                        quad._00[1] - quad._00[0],
                        quad._10[2] - quad._10[0],
                        color & 0xFF);
            fn_802501AC(fn_802502F4(0x2D96),
                        2,
                        quad._00[0],
                        quad._10[0],
                        quad._00[1] - quad._00[0],
                        quad._10[2] - quad._10[0],
                        color);
            break;
        }
        case 22: {
            fn_80253EDC(handle, element, 6, &quad);
            u32 color = 0xFFFFFF00 | element->_0c._5;
            fn_8015C308(0xE, fn_800E59B8(5, fn_800E519C(5, NULL)));
            fn_802501AC(fn_802502F4(0x2D96),
                        2,
                        quad._00[0] + 1.f,
                        quad._10[0] + 1.f,
                        quad._00[1] - quad._00[0],
                        quad._10[2] - quad._10[0],
                        color & 0xFF);
            fn_802501AC(fn_802502F4(0x2D96),
                        2,
                        quad._00[0],
                        quad._10[0],
                        quad._00[1] - quad._00[0],
                        quad._10[2] - quad._10[0],
                        color);
            break;
        }
        case 25: {
            fn_80253EDC(handle, element, 6, &quad);
            u32 color = 0xFFFFFF00 | element->_0c._5;
            fn_8015C308(0xE, fn_800E59B8(6, fn_800E519C(6, NULL)));
            fn_802501AC(fn_802502F4(0x2D96),
                        2,
                        quad._00[0] + 1.f,
                        quad._10[0] + 1.f,
                        quad._00[1] - quad._00[0],
                        quad._10[2] - quad._10[0],
                        color & 0xFF);
            fn_802501AC(fn_802502F4(0x2D96),
                        2,
                        quad._00[0],
                        quad._10[0],
                        quad._00[1] - quad._00[0],
                        quad._10[2] - quad._10[0],
                        color);
            break;
        }
    }
}

// TODO Areas of three buttons that can be pointed at, and the text that fn_800E59B8 gives for the value 7 of
// fn_800BA7EC.
void fn_800E23B4(s16 handle, Unk802540F8 *element) {
    s32 id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 10: setButtonArea(handle, element, 2, &quad); break;
        case 13: setButtonArea(handle, element, 3, &quad); break;
        case 16: setButtonArea(handle, element, 4, &quad); break;
        case 7:  {
            fn_80253EDC(handle, element, 6, &quad);
            u32 color = 0xFFFFFF00 | element->_0c._5;
            if (fn_800BA7EC(6)) {
                fn_802501AC(fn_800E59B8(fn_800BA7EC(7), 1),
                            1,
                            quad._00[0],
                            quad._10[0],
                            quad._00[1] - quad._00[0],
                            quad._10[2] - quad._10[0],
                            color);
            } else {
                fn_802501AC(fn_800E59B8(fn_800BA7EC(7), 0),
                            1,
                            quad._00[0],
                            quad._10[0],
                            quad._00[1] - quad._00[0],
                            quad._10[2] - quad._10[0],
                            color);
            }
            break;
        }
    }
}

// TODO Areas of the six rows that can be pointed at, the texts dimmed past the last entry, and the number of the entry.
void fn_800E2594(s16 handle, Unk802540F8 *element) {
    s32 id;
    Unk80058FD4 quad;
    u8 button = 10;
    // The cases fall through: each one counts one more button.
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 31: button++;
        case 30: button++;
        case 29: button++;
        case 28: button++;
        case 27: button++;
        case 26: setButtonArea(handle, element, button, &quad); break;
        case 20: button++;
        case 17: button++;
        case 14: button++;
        case 11: button++;
        case 8:  button++;
        case 5:
            if (button + fn_800BA7EC(0x10) - 10 > fn_800BA7EC(0xF)) {
                element->_0c._2 = element->_0c._3 = element->_0c._4 = 0x80;
            }
            break;
        case 25: {
            fn_80253DE0(handle);
            fn_80253EDC(handle, element, 6, &quad);
            u32 color = 0xFFFFFF00 | element->_0c._5;
            fn_8015C308(0x1B, reinterpret_cast<const void *>(fn_800BA7EC(0x10) + fn_800BA7EC(0xE)));
            fn_8015C308(0x1C, reinterpret_cast<const void *>(fn_800BA7EC(0xF)));
            fn_80250134(0x43E3,
                        quad._00[0],
                        quad._10[0] - 3.f,
                        quad._00[1] - quad._00[0],
                        quad._10[2] - quad._10[0],
                        color);
            break;
        }
    }
}

// TODO Areas of two buttons that can be pointed at.
void fn_800E274C(s16 handle, Unk802540F8 *element) {
    s32 id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 1:  setButtonArea(handle, element, 10, &quad); break;
        case 2:  setButtonArea(handle, element, 11, &quad); break;
        case 8:  break;
        case 11: break;
    }
}

// TODO Areas of two buttons that can be pointed at.
void fn_800E2804(s16 handle, Unk802540F8 *element) {
    s32 id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 1: setButtonArea(handle, element, 10, &quad); break;
        case 2: setButtonArea(handle, element, 11, &quad); break;
    }
}

// TODO Areas of two buttons that can be pointed at.
void fn_800E28A4(s16 handle, Unk802540F8 *element) {
    s32 id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 4: setButtonArea(handle, element, 1, &quad); break;
        case 5: break;
        case 6: setButtonArea(handle, element, 2, &quad); break;
    }
}

// Sets the bit of an entry whose condition is met.
static inline void setEntry(u8 *entries, u8 entry) {
    entries[entry >> 3] |= 1 << (entry & 7);
}

// Puts an entry at the end of lbl_8047CD10.
static inline void append(u16 &count, u8 entry) {
    lbl_8047CD10[count++]._0_15_2 = entry;
}

// Whether the bit of an entry is already set.
static inline BOOL isSet(const u8 *entries, u8 entry) {
    return entries[entry >> 3] & (1 << (entry & 7));
}

// TODO Lists in lbl_8047CD10 the entries that fn_800D94AC offers for a record (-1: the current one): the one in use,
// then each other one whose condition is met. The one in use is taken out if its own condition is not met, and the
// record gets the lowest one that is available.
void fn_800E2950(s32 index) {
    u8 slot;
    u16 partIndex;
    u16 count;
    u8 place;
    Unk80058EA0_1FC *teamMember;
    u8 memberIndex;
    u16 row;
    u16 last;
    Unk80058EA0 *record = fn_800E5AD0(index);
    u8 current = 0;
    Unk8015F6E0 *save = fn_8015F6E0();
    if (record == NULL) {
        return;
    }
    if (record->_545_7_6 == 2) {
        return;
    }

    for (row = 0; row < KIND_COUNT * ENTRY_COUNT; row++) {
        if (record->_000._01c == lbl_8063CE34._38.fn_803963A4(row)) {
            current = row % ENTRY_COUNT;
            break;
        }
    }
    if (row == KIND_COUNT * ENTRY_COUNT) {
        current = 13;
    }

    u8 entries[8];
    memset(entries, 0, sizeof(entries));
    // The original clears ENTRY_COUNT bytes, which is half of the entries.
    memset(lbl_8047CD10, 0, ENTRY_COUNT);
    lbl_8047CD10[0]._0_15_2 = current;
    lbl_8047CD10[0]._0_1_0 = 1;
    count = 1;

    BOOL complete = TRUE;
    u8 highest = 0;
    for (u16 id = 0x3D; id <= 0x50; id++) {
        if (fn_80162A90(id) > highest) {
            highest = fn_80162A90(id);
        }
    }
    if (fn_80162A90(0x3D) != 7 && fn_80162A90(0x3E) != 7) {
        complete = FALSE;
    }
    if (fn_80162A90(0x3F) != 7 && fn_80162A90(0x40) != 7) {
        complete = FALSE;
    }
    if (fn_80162A90(0x41) != 7 && fn_80162A90(0x42) != 7) {
        complete = FALSE;
    }
    if (fn_80162A90(0x43) != 7 && fn_80162A90(0x44) != 7) {
        complete = FALSE;
    }
    if (fn_80162A90(0x45) != 7 && fn_80162A90(0x46) != 7) {
        complete = FALSE;
    }
    if (fn_80162A90(0x4A) != 7 && fn_80162A90(0x4B) != 7) {
        complete = FALSE;
    }
    if (fn_80162A90(0x4E) != 7 && fn_80162A90(0x4F) != 7) {
        complete = FALSE;
    }
    if (fn_80162A90(0x249) != 8) {
        complete = FALSE;
    }
    if (complete) {
        if (current != 0) {
            append(count, 0);
        }
        setEntry(entries, 0);
    }
    if (highest == 7) {
        if (current != 1) {
            append(count, 1);
        }
        setEntry(entries, 1);
    }
    if (highest >= 6) {
        if (current != 2) {
            append(count, 2);
        }
        setEntry(entries, 2);
    }
    if (highest >= 5) {
        if (current != 3) {
            append(count, 3);
        }
        setEntry(entries, 3);
    }
    if (highest >= 4) {
        if (current != 4) {
            append(count, 4);
        }
        setEntry(entries, 4);
    }
    if (highest >= 3) {
        if (current != 5) {
            append(count, 5);
        }
        setEntry(entries, 5);
    }
    if (highest >= 2) {
        if (current != 6) {
            append(count, 6);
        }
        setEntry(entries, 6);
    }
    if (highest >= 1) {
        if (current != 7) {
            append(count, 7);
        }
        setEntry(entries, 7);
    }
    if (fn_80162A90(0x38) >= 100) {
        if (current != 8) {
            append(count, 8);
        }
        setEntry(entries, 8);
    }
    if (fn_80162A90(0x39) != 0) {
        if (current != 9) {
            append(count, 9);
        }
        setEntry(entries, 9);
    }
    if (fn_80162A90(0x15) != 0) {
        if (current != 10) {
            append(count, 10);
        }
        setEntry(entries, 10);
    }
    if (fn_80162A90(0x13) != 0) {
        if (current != 11) {
            append(count, 11);
        }
        setEntry(entries, 11);
    }
    if (fn_80162A90(0x10) != 0) {
        if (current != 12) {
            append(count, 12);
        }
        setEntry(entries, 12);
    }
    if (current != 13) {
        append(count, 13);
    }
    setEntry(entries, 13);

    u8 value = fn_800E5224(8, 0);
    if (value == 0x3C || save->_582ec._1_6) {
        if (current != 14) {
            append(count, 14);
        }
        setEntry(entries, 14);
    }
    if ((value >= 0x1F && value < 0x3C) || save->_582ec._1_7) {
        if (current != 15) {
            append(count, 15);
        }
        setEntry(entries, 15);
    }
    if ((value >= 1 && value <= 0x1E) || save->_582ec._2_0) {
        if (current != 16) {
            append(count, 16);
        }
        setEntry(entries, 16);
    }

    if (index >= 0) {
        slot = index;
    } else {
        slot = 0xFF;
    }
    Unk80058EA0_1FC *member = fn_800E5DEC(0, slot);
    if (member->_8a_7) {
        u32 species = BoxPokemon_GetValue(member->boxMon(), MON_DATA_SPECIES, NULL);
        for (place = 1; place < MAX_PARTY_SIZE; place++) {
            member = fn_800E5DEC(place, slot);
            if (!member->_8a_7 || species != BoxPokemon_GetValue(member->boxMon(), MON_DATA_SPECIES, NULL)) {
                break;
            }
        }
        if (place == MAX_PARTY_SIZE) {
            if (current != 17) {
                append(count, 17);
            }
            setEntry(entries, 17);
        }
    }

    u8 typeCounts[TYPE_DARK + 1];
    memset(typeCounts, 0, sizeof(typeCounts));
    for (memberIndex = 0; memberIndex < MAX_PARTY_SIZE; memberIndex++) {
        teamMember = fn_800E5DEC(memberIndex, slot);
        if (teamMember->_8a_7) {
            switch (BoxPokemon_GetValue(teamMember->boxMon(), MON_DATA_ABILITY, NULL)) {
                case ABILITY_SAND_STREAM:
                    if (current != 18 && !isSet(entries, 18)) {
                        append(count, 18);
                    }
                    setEntry(entries, 18);
                    break;
                case ABILITY_SNOW_WARNING:
                    if (current != 19 && !isSet(entries, 19)) {
                        append(count, 19);
                    }
                    setEntry(entries, 19);
                    break;
                case ABILITY_DRIZZLE:
                    if (current != 20 && !isSet(entries, 20)) {
                        append(count, 20);
                    }
                    setEntry(entries, 20);
                    break;
                case ABILITY_DROUGHT:
                    if (current != 21 && !isSet(entries, 21)) {
                        append(count, 21);
                    }
                    setEntry(entries, 21);
                    break;
            }
            u8 firstType = fn_80056F68(teamMember->boxMon(), 0);
            u8 secondType = fn_80056F68(teamMember->boxMon(), 1);
            if (firstType <= TYPE_DARK) {
                typeCounts[firstType]++;
            }
            if (firstType != secondType && secondType <= TYPE_DARK) {
                typeCounts[secondType]++;
            }
        }
    }
    if (typeCounts[TYPE_NORMAL] >= 3) {
        if (current != 22) {
            append(count, 22);
        }
        setEntry(entries, 22);
    }
    if (typeCounts[TYPE_FIRE] >= 3) {
        if (current != 23) {
            append(count, 23);
        }
        setEntry(entries, 23);
    }
    if (typeCounts[TYPE_WATER] >= 3) {
        if (current != 24) {
            append(count, 24);
        }
        setEntry(entries, 24);
    }
    if (typeCounts[TYPE_ELECTRIC] >= 3) {
        if (current != 25) {
            append(count, 25);
        }
        setEntry(entries, 25);
    }
    if (typeCounts[TYPE_GRASS] >= 3) {
        if (current != 26) {
            append(count, 26);
        }
        setEntry(entries, 26);
    }
    if (typeCounts[TYPE_ICE] >= 3) {
        if (current != 27) {
            append(count, 27);
        }
        setEntry(entries, 27);
    }
    if (typeCounts[TYPE_FIGHTING] >= 3) {
        if (current != 28) {
            append(count, 28);
        }
        setEntry(entries, 28);
    }
    if (typeCounts[TYPE_POISON] >= 3) {
        if (current != 29) {
            append(count, 29);
        }
        setEntry(entries, 29);
    }
    if (typeCounts[TYPE_GROUND] >= 3) {
        if (current != 30) {
            append(count, 30);
        }
        setEntry(entries, 30);
    }
    if (typeCounts[TYPE_FLYING] >= 3) {
        if (current != 31) {
            append(count, 31);
        }
        setEntry(entries, 31);
    }
    if (typeCounts[TYPE_PSYCHIC] >= 3) {
        if (current != 32) {
            append(count, 32);
        }
        setEntry(entries, 32);
    }
    if (typeCounts[TYPE_BUG] >= 3) {
        if (current != 33) {
            append(count, 33);
        }
        setEntry(entries, 33);
    }
    if (typeCounts[TYPE_ROCK] >= 3) {
        if (current != 34) {
            append(count, 34);
        }
        setEntry(entries, 34);
    }
    if (typeCounts[TYPE_GHOST] >= 3) {
        if (current != 35) {
            append(count, 35);
        }
        setEntry(entries, 35);
    }
    if (typeCounts[TYPE_DRAGON] >= 3) {
        if (current != 36) {
            append(count, 36);
        }
        setEntry(entries, 36);
    }
    if (typeCounts[TYPE_DARK] >= 3) {
        if (current != 37) {
            append(count, 37);
        }
        setEntry(entries, 37);
    }
    if (typeCounts[TYPE_STEEL] >= 3) {
        if (current != 38) {
            append(count, 38);
        }
        setEntry(entries, 38);
    }

    s32 kind = lbl_8063CE34._28.fn_80395E38(record->_000._020._0);
    u8 parts[10];
    s32 firstPart = kind * 10;
    for (partIndex = 0; partIndex < 10; partIndex++) {
        parts[partIndex] = lbl_8063CE34._2c.fn_80395748(record->_000._020._2[partIndex] +
                                                        lbl_8063CE34._30.fn_80395AA4(firstPart + partIndex));
    }
    if ((parts[0] == 1 || kind == 2) && parts[3] == 1 && (parts[4] == 1 || kind == 5) && parts[5] == 1 &&
        (parts[6] == 1 || kind == 1) && (parts[7] == 1 || kind == 1 || kind == 4 || kind == 5)) {
        if (current != 39) {
            append(count, 39);
        }
        setEntry(entries, 39);
    }
    if ((parts[0] == 2 || kind == 2) && parts[3] == 2 && (parts[4] == 2 || kind == 5) && parts[5] == 2 &&
        (parts[6] == 2 || kind == 1) && (parts[7] == 2 || kind == 1 || kind == 4 || kind == 5)) {
        if (current != 40) {
            append(count, 40);
        }
        setEntry(entries, 40);
    }
    if ((parts[0] == 3 || kind == 2) && parts[3] == 3 && (parts[4] == 3 || kind == 5) && parts[5] == 3 &&
        (parts[6] == 3 || kind == 1) && (parts[7] == 3 || kind == 1 || kind == 4 || kind == 5)) {
        if (current != 41) {
            append(count, 41);
        }
        setEntry(entries, 41);
    }
    if ((parts[0] == 4 || kind == 2) && parts[3] == 4 && (parts[4] == 4 || kind == 5) && parts[5] == 4 &&
        (parts[6] == 4 || kind == 1) && (parts[7] == 4 || kind == 1 || kind == 4 || kind == 5)) {
        if (current != 42) {
            append(count, 42);
        }
        setEntry(entries, 42);
    }
    if (parts[0] == 5 && parts[3] == 5 && (parts[4] == 5 || kind == 5) && parts[5] == 5 && parts[6] == 5 &&
        (parts[7] == 5 || kind == 1 || kind == 4 || kind == 5) && (parts[8] == 5 || kind < 4)) {
        if (current != 43) {
            append(count, 43);
        }
        setEntry(entries, 43);
    }
    if (parts[0] == 6 && parts[3] == 6 && (parts[4] == 6 || kind == 5) && parts[5] == 6 && parts[6] == 6 &&
        (parts[7] == 6 || kind == 1 || kind == 4 || kind == 5) && (parts[8] == 6 || kind < 4)) {
        if (current != 44) {
            append(count, 44);
        }
        setEntry(entries, 44);
    }
    if (parts[0] == 7 && parts[3] == 7 && (parts[4] == 7 || kind == 5) && parts[5] == 7 &&
        (parts[6] == 7 || kind == 1) && (parts[7] == 7 || kind == 1)) {
        if (current != 45) {
            append(count, 45);
        }
        setEntry(entries, 45);
    }
    if (parts[0] == 8 && parts[3] == 8 && (parts[4] == 8 || kind == 5) && parts[5] == 8 &&
        (parts[6] == 8 || kind == 1) && (parts[7] == 8 || kind == 1)) {
        if (current != 46) {
            append(count, 46);
        }
        setEntry(entries, 46);
    }
    if (parts[0] == 9 && parts[1] == 9 && parts[2] == 9 && parts[3] == 9 && (parts[4] == 9 || kind == 5) &&
        parts[5] == 9 && parts[6] == 9 && (parts[7] == 9 || kind == 4) && (parts[8] == 9 || kind != 4)) {
        if (current != 47) {
            append(count, 47);
        }
        setEntry(entries, 47);
    }
    if (parts[0] == 10 && parts[2] == 10 && parts[3] == 10 && (parts[4] == 10 || kind == 5) && parts[6] == 10 &&
        parts[7] == 10 && parts[9] == 10) {
        if (current != 48) {
            append(count, 48);
        }
        setEntry(entries, 48);
    }
    if (parts[0] == 11 && parts[3] == 11 && (parts[4] == 11 || kind == 5)) {
        if (current != 49) {
            append(count, 49);
        }
        setEntry(entries, 49);
    }
    if (parts[2] == 12 && parts[3] == 12 && (parts[4] == 12 || kind == 5) && parts[7] == 12 && parts[9] == 12) {
        if (current != 50) {
            append(count, 50);
        }
        setEntry(entries, 50);
    }
    if (parts[3] == 13 && (parts[4] == 13 || kind == 5)) {
        if (current != 51) {
            append(count, 51);
        }
        setEntry(entries, 51);
    }
    if (parts[3] == 14 && (parts[4] == 14 || kind == 5)) {
        if (current != 52) {
            append(count, 52);
        }
        setEntry(entries, 52);
    }
    if (parts[3] == 15 && (parts[4] == 15 || kind == 5)) {
        if (current != 53) {
            append(count, 53);
        }
        setEntry(entries, 53);
    }
    if (parts[3] == 16 && (parts[4] == 16 || kind == 5)) {
        if (current != 54) {
            append(count, 54);
        }
        setEntry(entries, 54);
    }
    if (parts[3] == 17 && (parts[4] == 17 || kind == 5)) {
        if (current != 55) {
            append(count, 55);
        }
        setEntry(entries, 55);
    }
    if (parts[0] == 18) {
        if (current != 56) {
            append(count, 56);
        }
        setEntry(entries, 56);
    }
    if (parts[8] == 19) {
        if (current != 57) {
            append(count, 57);
        }
        setEntry(entries, 57);
    }
    if (parts[8] == 20) {
        if (current != 58) {
            append(count, 58);
        }
        setEntry(entries, 58);
    }
    if (parts[8] == 21) {
        if (current != 59) {
            append(count, 59);
        }
        setEntry(entries, 59);
    }

    if ((entries[current >> 3] >> (current & 7)) & 1) {
        fn_800BA61C(0xF, count);
        record->_000._01c =
            lbl_8063CE34._38.fn_803963A4(current + lbl_8063CE34._28.fn_80395E38(record->_000._020._0) * ENTRY_COUNT);
        return;
    }
    for (last = 0; last < count - 1; last++) {
        lbl_8047CD10[last]._0_15_2 = lbl_8047CD10[last + 1]._0_15_2;
    }
    entries[current >> 3] &= ~(1 << (current & 7));
    lbl_8047CD10[last]._0_15_2 = 0;
    count--;
    fn_800BA61C(0xF, count);
    for (u16 entry = 0; entry < ENTRY_COUNT; entry++) {
        if ((entries[entry >> 3] >> (entry & 7)) & 1) {
            record->_000._01c =
                lbl_8063CE34._38.fn_803963A4(entry + lbl_8063CE34._28.fn_80395E38(record->_000._020._0) * ENTRY_COUNT);
            break;
        }
    }
}
