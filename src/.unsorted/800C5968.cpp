#include ".unsorted/800C5968.hpp"

#include ".unsorted/8000ADC0.hpp"
#include ".unsorted/800559D4.hpp"
#include ".unsorted/800598F8.hpp"
#include ".unsorted/8005A588.hpp"
#include ".unsorted/8005B4A4.hpp"
#include ".unsorted/800B9E10.hpp"
#include ".unsorted/800D7C90.hpp"
#include ".unsorted/800E4234.hpp"
#include ".unsorted/800E96C4.hpp"
#include ".unsorted/8011C954.hpp"
#include ".unsorted/8011C974.hpp"
#include ".unsorted/80158E50.hpp"
#include ".unsorted/80162784.hpp"
#include ".unsorted/80177C24.hpp"
#include ".unsorted/80226364.hpp"
#include ".unsorted/80249D38.hpp"
#include ".unsorted/80250F18.hpp"
#include ".unsorted/80253FEC.hpp"
#include ".unsorted/8038F1CC.hpp"
#include "ds/pokemon.hpp"
#include "gs/GScache.hpp"
#include "gs/GSfsys.hpp"
#include "gs/GSmath.hpp"
#include "gs/GSrender.hpp"
#include "gs/render/GStexture.hpp"
#include "main.hpp"

#include <revolution/os/OSFastCast.h>
#include <revolution/sc.h>

#include "common.hpp"

#pragma optimize_for_size on

extern u8 lbl_8063EEF0;
extern u8 lbl_8063EEF1;

struct Float8 {
    f32 a, b, c, d, e, f, g, h;
};

struct Byte88 {
    u8 b[0x88];
};

struct Byte8C {
    Byte88 a;
    u8 b, c, d, e;
};

struct Rect6 {
    f32 v[11];
};

extern Float8 lbl_80416B58;
extern f32 lbl_806410C4;

struct Rect8 {
    f32 v[8];
};

struct MsgObj {
    u16 *p;
    u8 x4, x5, x6, x7;
    u8 x8, x9;
};

extern Rect8 lbl_80416AB8[];

extern f32 lbl_80641078;
extern f32 lbl_80641058;
extern f32 lbl_80641064;
extern f32 lbl_80641070;
extern f32 lbl_80641038;
extern f32 lbl_8064107C;
extern Rect8 lbl_8047D5D8;
double cos(double);
extern f32 lbl_8064105C;
extern f32 lbl_8064106C;
extern f32 lbl_80641080;
extern u16 lbl_8063EEEE;
double sin(double);

// TODO GSvideo has no accessor for this member yet. Only the helper below reads it at its offset; it goes away once the
// class has the accessor.
template <typename T>
static inline T &engineMember(const void *object, u32 offset) {
    return *(T *)((u8 *)object + offset);
}

static inline const f64 &get_a0(const GSvideo *video) {
    return engineMember<const f64>(video, 0xA0);
}

// Links the page buttons, 2 and 3, to the teams of the page. rest is the number of teams of the last page, 0 for a full
// page.
static inline void setPageLinks(s8 rest, u16 down) {
    fn_800599C8(2, 0, static_cast<u16>(rest > 1 || rest == 0 ? 0x15 : 0x14), 3, down, 0);
    fn_800599C8(3, 0, 2, 0x14, down, 0);
}

// Runs the list of teams, one state of the screen at a time. The teams are in pages of four: the buttons 0x14 to 0x17
// are those of the page, 2 and 3 change it. Returns the button read in the state 5; the value means nothing in the
// other states, and fn_800C2074 does not use it for this screen.
//
// TODO Does not match yet: some saved registers are swapped, and in the state 0xC the original returns the address of
// the second team instead of key.
s32 fn_800C5968() {
    Unk80058EA0 savedRecord;
    GStexture savedTexture;
    s32 flags;
    s32 key;
    s8 pageStart;
    BOOL chosen;
    s32 first;
    u8 mode;
    Unk80058EA0 *firstTeam;
    GStexture *firstTexture;
    s32 last;
    u8 index;
    s8 pages;
    s32 left;
    u8 teamId;
    s8 page;
    GStexture *secondTexture;
    Unk80058EA0 *secondTeam;
    s8 rest;
    s32 count;
    s32 place;
    s32 secondCount;
    Unk8011C974 *settings = fn_8011C974();
    chosen = FALSE;
    page = fn_800BA7EC(0) + 1;
    pages = (fn_800BA7EC(1) + 3) / 4;
    mode = fn_800BA7EC(2);
    // Until a button is read, key tells that the buttons 0xD and 0xE are not available.
    key = settings->_0014 <= 1;
    switch (fn_800BA5CC()) {
        // Fills the list from the selected range of teams, prepares the textures of its first four and shows the page.
        case 0: {
            fn_800BA5B8(1);
            fn_800BA9F0(1, 0xFFFF);
            fn_80253E4C(fn_800BA98C(4), 8, &flags);
            if (flags == 0) {
                fn_800562BC();
            }
            if (fn_8000708C() && !fn_8000B4C0(9) && fn_800E63E4(2)) {
                fn_8000B170(9, 0, 1.f);
            }
            fn_800579FC(2);
            fn_800E553C();
            fn_800BA61C(0x15, 0);
            fn_800BA61C(0x11, 0);
            fn_80253DF0(fn_800BA98C(0xF), 8, FALSE);
            fn_80253DF0(fn_800BA98C(0x10), 8, FALSE);
            fn_80253DF0(fn_800BA98C(0x11), 8, FALSE);
            fn_80253DF0(fn_800BA98C(0x12), 8, FALSE);
            lbl_8063EEEE = 0x1000;
            switch (fn_800E63D0()) {
                case 0: lbl_8063EEEE |= 0x800; break;
                case 1: lbl_8063EEEE |= 0x800; break;
                case 2: fn_800BA9F0(0, 0x2CF4); break;
                case 3: fn_800BA61C(0x15, 1); break;
            }
            switch (fn_80162A90(0x18)) {
                case 1:
                    fn_800BA9F0(0, 0x2CE3);
                    flags = 1;
                    first = 0;
                    last = 0x25;
                    lbl_8063EEEE |= 0x400;
                    break;
                case 2:
                    fn_800BA9F0(0, 0x2CE4);
                    flags = 2;
                    first = 0x25;
                    last = 0x2B;
                    break;
                case 3:
                    fn_800BA9F0(0, 0x2CE5);
                    flags = 4;
                    first = 0x2B;
                    last = 0x68;
                    break;
                case 4:
                    fn_800BA9F0(0, 0x2CE6);
                    flags = 8;
                    first = 0x68;
                    last = 0x81;
                    break;
            }
            count = 0;
            secondCount = 0;
            for (s32 i = first; i < last; i++) {
                if (fn_800E5224(4, i)) {
                    // The original keeps 7 bits: the last record of the range 4, 0x80, becomes 0.
                    lbl_8047CE18[count]._0_7_1 = i;
                    lbl_8047CE18[count]._0_0 = 0;
                    fn_800E2950(lbl_8047CE18[count]._0_7_1);
                    count++;
                } else if (fn_800E5224(5, i)) {
                    secondCount++;
                }
            }
            if (count == 0) {
                if (fn_80162A90(0x18) == 1) {
                    lbl_8063EEEE &= ~0x800;
                    fn_800BA558(0xD);
                    fn_800BA5B8(0);
                    fn_800BA61C(0x11, 1);
                } else {
                    // Nothing in the list: makes the six teams of the range 2 again and lists the first two of the
                    // selected range. The original does not check that this is the range 2.
                    Unk8011C974 *battleSettings = fn_8011C974();
                    Battle *battle = new Battle;
                    GSfsys::loadFsys(0xC8);
                    for (s32 i = 0; i < 6; i++) {
                        battle->fn_8017AB4C(i + 0x27, 2, 2, 0, 0, battleSettings);
                        Unk80058EA0 *record = fn_800E5AD0(i + 0x25);
                        *record = battleSettings->_4984[0];
                        record->_000._1ef = 0;
                        record->_6e6 = SCGetLanguage();
                        fn_800E5460(4, 0, i + 0x25);
                        fn_800E5460(5, 0, i + 0x25);
                        fn_800E5460(2, 1, i + 0x25);
                    }
                    GScache::freeFsysCacheEntries(0xC8);
                    GSfsys::fn_80249890(0xC8);
                    delete battle;
                    lbl_8047CE18[0]._0_7_1 = first;
                    lbl_8047CE18[1]._0_7_1 = first + 1;
                    lbl_8047CE18[0]._0_0 = lbl_8047CE18[1]._0_0 = 0;
                    count = 2;
                    lbl_8063EEEE &= ~0x800;
                    fn_800BA61C(0x15, 1);
                    fn_800E5F98(0x20);
                    fn_800E5F98(0x21);
                }
            } else if (fn_800E63D0() == 3) {
                fn_800BA61C(0x15, 1);
                count = 0;
                secondCount = 0;
                for (; first < last; first++) {
                    if (!fn_800E5224(4, first)) {
                        lbl_8047CE18[count]._0_0 = 0;
                        if (fn_800E5224(5, first)) {
                            lbl_8047CE18[count++]._0_7_1 = first;
                        }
                    }
                }
            } else if (fn_800E63E4(1)) {
                lbl_8047CE18[count - 1]._0_0 = 1;
                fn_800BA9F0(0, 0x46B3);
            }
            if (!fn_800E5224(7, 0) || key) {
                flags |= 1;
            }
            if (!fn_800E5224(6, 0) || key) {
                flags |= 2;
            }
            if (!fn_800E5224(8, 0)) {
                flags |= 4;
            }
            if (!fn_800E5224(9, 0)) {
                flags |= 8;
            }
            fn_800BA61C(1, count);
            fn_800BA61C(3, secondCount);
            fn_800BA61C(4, flags);

            for (u16 i = 0; i < 4; i++) {
                if (fn_800BAA30(lbl_8047CE18[i]._0_7_1) == NULL) {
                    fn_800BAAD8(lbl_8047CE18[i]._0_7_1, 0x98, 0xE4);
                }
            }
            fn_800C4E14(lbl_8047CE18[0]._0_7_1, fn_800BAA30(lbl_8047CE18[0]._0_7_1));
            if (count > 1) {
                fn_800C4E14(lbl_8047CE18[1]._0_7_1, fn_800BAA30(lbl_8047CE18[1]._0_7_1));
            }
            if (count > 2) {
                fn_800C4E14(lbl_8047CE18[2]._0_7_1, fn_800BAA30(lbl_8047CE18[2]._0_7_1));
            }
            if (count > 3) {
                fn_800C4E14(lbl_8047CE18[3]._0_7_1, fn_800BAA30(lbl_8047CE18[3]._0_7_1));
            }
            if ((fn_800BA7EC(0x15) == 0 || fn_800E5224(6, 0)) && !fn_800E63E4(1)) {
                fn_80253DF0(fn_800BA98C(0), 8, TRUE);
            }
            fn_80253DF0(fn_800BA98C(4), 8, TRUE);
            fn_80253DF0(fn_800BA98C(0xC), 8, TRUE);
            fn_80253DF0(fn_800BA98C(0xD), 8, TRUE);
            fn_80253DF0(fn_800BA98C(0xF), 8, TRUE);
            if (page == static_cast<s8>((fn_800BA7EC(1) + 3) / 4)) {
                rest = static_cast<s8>(fn_800BA7EC(1)) % 4;
            } else {
                rest = 0;
            }
            if (rest > 1 || rest == 0) {
                fn_80253DF0(fn_800BA98C(0x10), 8, TRUE);
            }
            if (rest > 2 || rest == 0) {
                fn_80253DF0(fn_800BA98C(0x11), 8, TRUE);
            }
            if (rest == 0) {
                fn_80253DF0(fn_800BA98C(0x12), 8, TRUE);
            }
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

            if (fn_800E63D0() == 2 && !fn_800E63E4(1)) {
                lbl_8063EEEE &= ~0x400;
                fn_80253DF0(fn_800BA98C(0x1A), 8, TRUE);
                fn_80253DB0(fn_800BA98C(0x1A), 8, 0);
                if (!fn_800E63E4(0)) {
                    fn_800D7704();
                }
                fn_800BA9F0(0, 0x2CF4);
            }
            if (fn_800BA598() != 0xD) {
                fn_80253DB0(fn_800BA98C(0), 4, 0);
                fn_80253DB0(fn_800BA98C(0xC), 0x18, 0);
            }
            if (flags == 0) {
                fn_80253DB0(fn_800BA98C(4), 2, 0);
            }
            fn_80253DB0(fn_800BA98C(0xD), 0xC, 0);
            fn_80253DB0(fn_800BA98C(0xF), 9, 0);
            if (rest > 1 || rest == 0) {
                fn_80253DB0(fn_800BA98C(0x10), 9, 0);
            }
            if (rest > 2 || rest == 0) {
                fn_80253DB0(fn_800BA98C(0x11), 9, 0);
            }
            if (rest == 0) {
                fn_80253DB0(fn_800BA98C(0x12), 9, 0);
            }
            fn_80253DB0(fn_800BA98C(0x13), 7, 0);
            fn_80253DB0(fn_800BA98C(0x14), 7, 0);
            fn_80253DB0(fn_800BA98C(0x15), 7, 0);
            fn_80253DB0(fn_800BA98C(0x16), 7, 0);

            if (count <= 4) {
                lbl_8063EEEE &= ~1;
            } else {
                lbl_8063EEEE |= 1;
            }
            if (page == static_cast<s8>((fn_800BA7EC(1) + 3) / 4)) {
                lbl_8063EEEE &= ~1;
            }
            if (page == 1) {
                lbl_8063EEEE &= ~2;
            } else {
                lbl_8063EEEE |= 2;
            }
            break;
        }
        // Once the page has appeared, links the buttons and prepares the textures of the next page.
        case 1:
            if (fn_80253DD0(fn_800BA98C(0xF)) == 3) {
                fn_800598F8(0, 0);
                fn_800BA5B8(5);
                if (page == pages) {
                    rest = static_cast<s8>(fn_800BA7EC(1)) % 4;
                } else {
                    rest = 0;
                }
                setPageLinks(rest, 1);
                left = lbl_8063EEEE & 0x400 ? 0xB : 0;
                switch (fn_800E63D0()) {
                    case 0:
                    case 3:
                        if (fn_800BA7EC(0x15) == 0) {
                            if (left) {
                                fn_800599C8(0xB, rest > 2 || rest == 0 ? 0x16 : 0x14, 3, 0xC, 0, 0);
                            }
                            if (rest == 0) {
                                fn_800599C8(0xC, 0x17, left, 1, 0, 0);
                            } else if (rest > 1) {
                                fn_800599C8(0xC, 0x15, left, 1, 0, 0);
                            } else {
                                fn_800599C8(0xC, 0x14, left, 1, 0, 0);
                            }
                            fn_800599C8(1, 2, 0xC, 0, 0, 0);
                            fn_800599C8(0x14,
                                        0,
                                        3,
                                        rest > 1 || rest == 0 ? 0x15 : 2,
                                        static_cast<u16>(rest > 2 || rest == 0 ? 0x16 :
                                                         left == 0             ? 0xC :
                                                                                 0xB),
                                        0);
                            fn_800599C8(0x15, 0, 0x14, 2, rest == 0 ? 0x17 : 0xC, 0);
                            fn_800599C8(0x16,
                                        0x14,
                                        3,
                                        rest == 0 ? 0x17 : 2,
                                        static_cast<u16>(left == 0 ? 0xC : 0xB),
                                        0);
                            fn_800599C8(0x17, 0x15, 0x16, 2, 0xC, 0);
                        } else if (fn_800E5224(6, 0)) {
                            fn_800599C8(1, 0x14, 0, 0, 0, 0);
                            fn_800599C8(0x14,
                                        0,
                                        0,
                                        rest > 1 || rest == 0 ? 0x15 : 0,
                                        rest > 2 || rest == 0 ? 0x16 : 1,
                                        0);
                            fn_800599C8(0x15, 0, 0x14, 0, rest == 0 ? 0x17 : 1, 0);
                            fn_800599C8(0x16, 0x14, 0, rest == 0 ? 0x17 : 0, 1, 0);
                            fn_800599C8(0x17, 0x15, 0x16, 0, 1, 0);
                        } else {
                            fn_800599C8(0x14, 0, 0, 0x15, 0, 0);
                            fn_800599C8(0x15, 0, 0x14, 0, 0, 0);
                        }
                        break;
                    case 1:
                        fn_800599C8(0xC, rest > 2 || rest == 0 ? 0x16 : 0x14, 3, 1, 0, 0);
                        fn_800599C8(1, 2, 0xC, 0, 0, 0);
                        fn_800599C8(0x14,
                                    0,
                                    3,
                                    rest > 1 || rest == 0 ? 0x15 : 2,
                                    rest > 2 || rest == 0 ? 0x16 : 0xC,
                                    0);
                        fn_800599C8(0x15, 0, 0x14, 2, rest == 0 ? 0x17 : 0xC, 0);
                        fn_800599C8(0x16, 0x14, 3, rest == 0 ? 0x17 : 2, 0xC, 0);
                        fn_800599C8(0x17, 0x15, 0x16, 2, 0xC, 0);
                        break;
                    case 2:
                        if (fn_800E63E4(1)) {
                            fn_80253DF0(fn_800BA98C(0), 8, FALSE);
                            setPageLinks(rest, 0);
                            fn_800599C8(0x14,
                                        0,
                                        3,
                                        rest > 1 || rest == 0 ? 0x15 : 2,
                                        rest > 2 || rest == 0 ? 0x16 : 0,
                                        0);
                            fn_800599C8(0x15, 0, 0x14, 2, rest == 0 ? 0x17 : 0, 0);
                            fn_800599C8(0x16, 0x14, 3, rest == 0 ? 0x17 : 2, 0, 0);
                            fn_800599C8(0x17, 0x15, 0x16, 2, 0, 0);
                        } else {
                            fn_800599C8(0x14,
                                        0,
                                        3,
                                        rest > 1 || rest == 0 ? 0x15 : 2,
                                        rest > 2 || rest == 0 ? 0x16 : 0xD,
                                        0);
                            fn_800599C8(0x15, 0, 0x14, 2, rest == 0 ? 0x17 : 0xD, 0);
                            fn_800599C8(0x16, 0x14, 3, rest == 0 ? 0x17 : 2, 0xD, 0);
                            fn_800599C8(0x17, 0x15, 0x16, 2, 0xD, 0);
                            fn_800599C8(0xD, 0x14, 0, 0xE, 0, 0);
                            if (fn_80162A90(0x261) == 2) {
                                fn_800599C8(0xE, 0x14, 0xD, 0xF, 0, 0);
                                fn_800599C8(0xF, 0x14, 0xE, 1, 0, 0);
                                fn_800599C8(1, 2, 0xF, 0, 0, 0);
                            } else {
                                switch (fn_800E644C()) {
                                    case 0:
                                    case 2:
                                        fn_800599C8(0xE, 0x14, 0xD, 1, 0, 0);
                                        fn_800599C8(1, 2, 0xE, 0, 0, 0);
                                        break;
                                    case 1:
                                    default:
                                        fn_800599C8(0xE, 0x14, 0xD, 0xF, 0, 0);
                                        fn_800599C8(0xF, 0x14, 0xE, 1, 0, 0);
                                        fn_800599C8(1, 2, 0xF, 0, 0, 0);
                                        break;
                                }
                            }
                        }
                        break;
                }
                if (page < pages) {
                    pageStart = page * 4;
                    if (fn_800BAA30(lbl_8047CE18[pageStart]._0_7_1) == NULL) {
                        fn_800BAAD8(lbl_8047CE18[pageStart]._0_7_1, 0x98, 0xE4);
                    }
                    fn_800C4E14(lbl_8047CE18[pageStart]._0_7_1, fn_800BAA30(lbl_8047CE18[pageStart]._0_7_1));
                    if (fn_800BA7EC(1) > pageStart + 1) {
                        if (fn_800BAA30(lbl_8047CE18[pageStart + 1]._0_7_1) == NULL) {
                            fn_800BAAD8(lbl_8047CE18[pageStart + 1]._0_7_1, 0x98, 0xE4);
                        }
                        fn_800C4E14(lbl_8047CE18[pageStart + 1]._0_7_1,
                                    fn_800BAA30(lbl_8047CE18[pageStart + 1]._0_7_1));
                    }
                    if (fn_800BA7EC(1) > pageStart + 2) {
                        if (fn_800BAA30(lbl_8047CE18[pageStart + 2]._0_7_1) == NULL) {
                            fn_800BAAD8(lbl_8047CE18[pageStart + 2]._0_7_1, 0x98, 0xE4);
                        }
                        fn_800C4E14(lbl_8047CE18[pageStart + 2]._0_7_1,
                                    fn_800BAA30(lbl_8047CE18[pageStart + 2]._0_7_1));
                    }
                    if (fn_800BA7EC(1) > pageStart + 3) {
                        if (fn_800BAA30(lbl_8047CE18[pageStart + 3]._0_7_1) == NULL) {
                            fn_800BAAD8(lbl_8047CE18[pageStart + 3]._0_7_1, 0x98, 0xE4);
                        }
                        fn_800C4E14(lbl_8047CE18[pageStart + 3]._0_7_1,
                                    fn_800BAA30(lbl_8047CE18[pageStart + 3]._0_7_1));
                    }
                }
            }
            break;
        // Reads the buttons.
        case 5: {
            u32 result = fn_800D7BF8(0x29, 0x14);
            key = static_cast<u16>(result);
            if (result & 0x80000000) {
                // A button was chosen, or 0xFFFF for a return.
                switch (key) {
                    case 0xFFFF:
                        if (fn_800BA7EC(0x15) != 0 && !fn_800E5224(6, 0)) {
                            break;
                        }
                        if (fn_800E63E4(1)) {
                            break;
                        }
                    // fallthrough
                    case 1:
                        fn_80253DB0(fn_800BA98C(0), 1, 0);
                        fn_80253DB0(fn_800BA98C(0xC), 0x16, 0);
                        fn_80253DB0(fn_800BA98C(0xD), 0xC, 0);
                        fn_80253DB0(fn_800BA98C(0x1A), 6, 0);
                        if (fn_800BA7EC(5) != 0) {
                            fn_800BA5B8(0xE);
                        } else {
                            fn_800BA5B8(0xA);
                        }
                        fn_8005A4CC(2);
                        break;
                    case 2:
                        if (page == pages) {
                            fn_8000B170(0x222, 0, 1.f);
                        } else {
                            fn_80253DB0(fn_800BA98C(0), 2, 0);
                            fn_80253DB0(fn_800BA98C(0xC), 0xC, 0);
                            fn_80253DB0(fn_800BA98C(0xD), 0xC, 0);
                            fn_80253DB0(fn_800BA98C(0x1A), 6, 0);
                            fn_800BA5B8(2);
                            fn_80253DF0(fn_800BA98C(0xF), 9, 0);
                            fn_80253DF0(fn_800BA98C(0x10), 9, 0);
                            fn_80253DF0(fn_800BA98C(0x11), 9, 0);
                            fn_80253DF0(fn_800BA98C(0x12), 9, 0);
                            if (page == pages - 1) {
                                rest = static_cast<s8>(fn_800BA7EC(1)) % 4;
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
                            fn_8000B170(0x223, 0, 1.f);
                        }
                        break;
                    case 3:
                        if (page == 1) {
                            fn_8000B170(0x222, 0, 1.f);
                        } else {
                            fn_80253DB0(fn_800BA98C(0), 2, 0);
                            fn_80253DB0(fn_800BA98C(0xC), 0xB, 0);
                            fn_80253DB0(fn_800BA98C(0xD), 0xC, 0);
                            fn_80253DB0(fn_800BA98C(0x1A), 6, 0);
                            fn_800BA5B8(2);
                            fn_80253DF0(fn_800BA98C(0xF), 9, 0);
                            fn_80253DF0(fn_800BA98C(0x10), 9, 0);
                            fn_80253DF0(fn_800BA98C(0x11), 9, 0);
                            fn_80253DF0(fn_800BA98C(0x12), 9, 0);
                            fn_80253DF0(fn_800BA98C(0x13), 8, TRUE);
                            fn_80253DF0(fn_800BA98C(0x14), 8, TRUE);
                            fn_80253DF0(fn_800BA98C(0x15), 8, TRUE);
                            fn_80253DF0(fn_800BA98C(0x16), 8, TRUE);
                            fn_800BA61C(2, 1);
                            fn_8000B170(0x223, 0, 1.f);
                        }
                        break;
                    case 0xB:
                        if (fn_800BA7EC(3) == 0) {
                            fn_8000B170(0x222, 0, 1.f);
                        } else {
                            fn_80253DB0(fn_800BA98C(0), 2, 0);
                            fn_80253DB0(fn_800BA98C(0xC), 0x14, 0);
                            fn_80253DB0(fn_800BA98C(0xD), 0xC, 0);
                            fn_800BA5B8(8);
                            if (page == pages) {
                                rest = static_cast<s8>(fn_800BA7EC(1)) % 4;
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
                            fn_8005A4CC(1);
                        }
                        break;
                    case 0xC:
                        if (fn_800BA7EC(5) != 0) {
                            fn_8000B170(0x222, 0, 1.f);
                        } else {
                            fn_80253DB0(fn_800BA98C(0), 2, 0);
                            fn_80253DB0(fn_800BA98C(0xC), 0x15, 0);
                            fn_80253DB0(fn_800BA98C(0xD), 0xC, 0);
                            fn_800BA61C(5, 1);
                            fn_800BA9F0(0, 0x2D00);
                            lbl_8063EEEE &= ~0xC00;
                            fn_800598F8(0, 0);
                            if (page == pages) {
                                rest = static_cast<s8>(fn_800BA7EC(1)) % 4;
                            } else {
                                rest = 0;
                            }
                            setPageLinks(rest, 1);
                            switch (fn_800E63D0()) {
                                case 0:
                                    fn_800599C8(1, 2, 0, 0, 0, 0);
                                    fn_800599C8(0x14,
                                                0,
                                                3,
                                                rest > 1 || rest == 0 ? 0x15 : 2,
                                                rest > 2 || rest == 0 ? 0x16 : 0,
                                                0);
                                    fn_800599C8(0x15, 0, 0x14, 2, rest == 0 ? 0x17 : 0, 0);
                                    fn_800599C8(0x16, 0x14, 3, rest == 0 ? 0x17 : 2, 0, 0);
                                    fn_800599C8(0x17, 0x15, 0x16, 2, 0, 0);
                                    break;
                                case 1:
                                    fn_800599C8(1, 2, 0, 0, 0, 0);
                                    fn_800599C8(0x14,
                                                0,
                                                3,
                                                rest > 1 || rest == 0 ? 0x15 : 2,
                                                rest > 2 || rest == 0 ? 0x16 : 0,
                                                0);
                                    fn_800599C8(0x15, 0, 0x14, 2, rest == 0 ? 0x17 : 0, 0);
                                    fn_800599C8(0x16, 0x14, 3, rest == 0 ? 0x17 : 2, 0, 0);
                                    fn_800599C8(0x17, 0x15, 0x16, 2, 0, 0);
                                    break;
                                case 2: break;
                            }
                            fn_8005A4CC(1);
                        }
                        break;
                    case 0xD:
                        if (fn_800BA7EC(4) & 1) {
                            fn_8000B170(0x222, 0, 1.f);
                        } else {
                            fn_80253DB0(fn_800BA98C(0), 2, 0);
                            fn_80253DB0(fn_800BA98C(0xC), 0x16, 0);
                            fn_80253DB0(fn_800BA98C(0xD), 0xC, 0);
                            fn_80253DB0(fn_800BA98C(0x1A), 3, 0);
                            fn_800BA5B8(6);
                            if (page == pages) {
                                rest = static_cast<s8>(fn_800BA7EC(1)) % 4;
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
                            lbl_8063EEF1 = 1;
                            fn_8005A4CC(1);
                        }
                        break;
                    case 0xE:
                        if (fn_800BA7EC(4) & 2) {
                            fn_8000B170(0x222, 0, 1.f);
                        } else {
                            fn_80253DB0(fn_800BA98C(0), 2, 0);
                            fn_80253DB0(fn_800BA98C(0xC), 0x16, 0);
                            fn_80253DB0(fn_800BA98C(0xD), 0xC, 0);
                            fn_80253DB0(fn_800BA98C(0x1A), 4, 0);
                            fn_800BA5B8(6);
                            if (page == pages) {
                                rest = static_cast<s8>(fn_800BA7EC(1)) % 4;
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
                            lbl_8063EEF1 = 2;
                            fn_8005A4CC(1);
                        }
                        break;
                    case 0xF:
                        if (fn_800BA7EC(4) & 4) {
                            fn_8000B170(0x222, 0, 1.f);
                        } else {
                            fn_80253DB0(fn_800BA98C(0), 2, 0);
                            fn_80253DB0(fn_800BA98C(0xC), 0x16, 0);
                            fn_80253DB0(fn_800BA98C(0xD), 0xC, 0);
                            fn_80253DB0(fn_800BA98C(0x1A), 5, 0);
                            fn_800BA5B8(6);
                            if (page == pages) {
                                rest = static_cast<s8>(fn_800BA7EC(1)) % 4;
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
                            lbl_8063EEF1 = 3;
                            fn_8005A4CC(1);
                        }
                        break;
                    case 0x14:
                        if (fn_800BA7EC(5) == 0) {
                            if (fn_800E63E4(1)) {
                                fn_80253DB0(fn_800BA98C(0), 3, 0);
                            } else {
                                fn_80253DB0(fn_800BA98C(0), 2, 0);
                            }
                            fn_80253DB0(fn_800BA98C(0xC), 0x16, 0);
                            fn_80253DB0(fn_800BA98C(0xD), 4, 0);
                            fn_80253DB0(fn_800BA98C(0x1A), 6, 0);
                            fn_80253DF0(fn_800BA98C(0xF), 9, 2);
                            if (page == pages) {
                                rest = static_cast<s8>(fn_800BA7EC(1)) % 4;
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
                            fn_800BA61C(9, 0xF);
                            fn_800BA5B8(0xA);
                            fn_8005A4CC(1);
                        } else {
                            chosen = TRUE;
                        }
                        break;
                    case 0x15:
                        if (fn_800BA7EC(5) == 0) {
                            fn_800BA7EC(0); // The original reads the page and does not use it.
                            if (fn_800E63E4(1)) {
                                fn_80253DB0(fn_800BA98C(0), 3, 0);
                            } else {
                                fn_80253DB0(fn_800BA98C(0), 2, 0);
                            }
                            fn_80253DB0(fn_800BA98C(0xC), 0x16, 0);
                            fn_80253DB0(fn_800BA98C(0xD), 6, 0);
                            fn_80253DB0(fn_800BA98C(0x1A), 6, 0);
                            fn_80253DF0(fn_800BA98C(0x10), 9, 2);
                            fn_800BA5B8(0xA);
                            fn_80253DB0(fn_800BA98C(0xF), 8, 0);
                            if (page == pages) {
                                rest = static_cast<s8>(fn_800BA7EC(1)) % 4;
                            } else {
                                rest = 0;
                            }
                            if (rest > 2 || rest == 0) {
                                fn_80253DB0(fn_800BA98C(0x11), 8, 0);
                            }
                            if (rest == 0) {
                                fn_80253DB0(fn_800BA98C(0x12), 8, 0);
                            }
                            fn_800BA61C(9, 0x10);
                            fn_8005A4CC(1);
                        } else {
                            chosen = TRUE;
                        }
                        break;
                    case 0x16:
                        if (fn_800BA7EC(5) == 0) {
                            fn_800BA7EC(0); // The original reads the page and does not use it.
                            if (fn_800E63E4(1)) {
                                fn_80253DB0(fn_800BA98C(0), 3, 0);
                            } else {
                                fn_80253DB0(fn_800BA98C(0), 2, 0);
                            }
                            fn_80253DB0(fn_800BA98C(0xC), 0x16, 0);
                            fn_80253DB0(fn_800BA98C(0xD), 8, 0);
                            fn_80253DB0(fn_800BA98C(0x1A), 6, 0);
                            fn_80253DF0(fn_800BA98C(0x11), 9, 2);
                            fn_800BA5B8(0xA);
                            fn_80253DB0(fn_800BA98C(0xF), 8, 0);
                            fn_800BA61C(9, 0x11);
                            if (page == pages) {
                                rest = static_cast<s8>(fn_800BA7EC(1)) % 4;
                            } else {
                                rest = 0;
                            }
                            if (rest > 1 || rest == 0) {
                                fn_80253DB0(fn_800BA98C(0x10), 8, 0);
                            }
                            if (rest == 0) {
                                fn_80253DB0(fn_800BA98C(0x12), 8, 0);
                            }
                            fn_8005A4CC(1);
                        } else {
                            chosen = TRUE;
                        }
                        break;
                    case 0x17:
                        if (fn_800BA7EC(5) == 0) {
                            fn_800BA7EC(0); // The original reads the page and does not use it.
                            if (fn_800E63E4(1)) {
                                fn_80253DB0(fn_800BA98C(0), 3, 0);
                            } else {
                                fn_80253DB0(fn_800BA98C(0), 2, 0);
                            }
                            fn_80253DB0(fn_800BA98C(0xC), 0x16, 0);
                            fn_80253DB0(fn_800BA98C(0xD), 0xA, 0);
                            fn_80253DB0(fn_800BA98C(0x1A), 6, 0);
                            fn_80253DF0(fn_800BA98C(0x12), 9, 2);
                            fn_800BA5B8(0xA);
                            fn_80253DB0(fn_800BA98C(0xF), 8, 0);
                            fn_80253DB0(fn_800BA98C(0x10), 8, 0);
                            fn_80253DB0(fn_800BA98C(0x11), 8, 0);
                            fn_800BA61C(9, 0x12);
                            fn_8005A4CC(1);
                        } else {
                            chosen = TRUE;
                        }
                        break;
                }
                if (chosen) {
                    if (fn_800BA7EC(5) == 1) {
                        fn_800BA61C(0xB, page);
                        fn_800BA61C(0xC, key - 0x14);
                        fn_800BA9F0(0, 0x2D01);
                        fn_800BA61C(5, 2);
                        fn_8005A4CC(1);
                    } else if (fn_800BA7EC(5) == 2) {
                        if (page == fn_800BA7EC(0xB)) {
                            if (key - 0x14 != fn_800BA7EC(0xC)) {
                                // The second team is on the same page: exchanges the teams and their textures.
                                teamId = lbl_8047CE18[(fn_800BA7EC(0xB) - 1) * 4 + fn_800BA7EC(0xC)]._0_7_1;
                                firstTeam = fn_800E5AD0(teamId);
                                secondTeam = fn_800E5AD0(lbl_8047CE18[(page - 1) * 4 + key - 0x14]._0_7_1);
                                savedRecord = *firstTeam;
                                *firstTeam = *secondTeam;
                                *secondTeam = savedRecord;
                                firstTexture = fn_800BAA30(teamId);
                                secondTexture = fn_800BAA30(lbl_8047CE18[(page - 1) * 4 + key - 0x14]._0_7_1);
                                savedTexture = *firstTexture;
                                *firstTexture = *secondTexture;
                                *secondTexture = savedTexture;
                                lbl_8063EEEE |= 0x800;
                                fn_800BA61C(5, 0);
                                switch (fn_80162A90(0x18)) {
                                    case 1:
                                        fn_800BA9F0(0, 0x2CE3);
                                        lbl_8063EEEE |= 0x400;
                                        break;
                                    case 2: fn_800BA9F0(0, 0x2CE4); break;
                                    case 3: fn_800BA9F0(0, 0x2CE5); break;
                                    case 4: fn_800BA9F0(0, 0x2CE6); break;
                                }
                                if (page == pages) {
                                    rest = static_cast<s8>(fn_800BA7EC(1)) % 4;
                                } else {
                                    rest = 0;
                                }
                                setPageLinks(rest, 1);
                                left = lbl_8063EEEE & 0x400 ? 0xB : 0;
                                switch (fn_800E63D0()) {
                                    case 0:
                                        if (left) {
                                            fn_800599C8(0xB, rest > 2 || rest == 0 ? 0x16 : 0x14, 3, 0xC, 0, 0);
                                        }
                                        if (rest == 0) {
                                            fn_800599C8(0xC, 0x17, left, 1, 0, 0);
                                        } else if (rest > 1) {
                                            fn_800599C8(0xC, 0x15, left, 1, 0, 0);
                                        } else {
                                            fn_800599C8(0xC, 0x14, left, 1, 0, 0);
                                        }
                                        fn_800599C8(1, 2, 0xC, 0, 0, 0);
                                        fn_800599C8(0x14,
                                                    0,
                                                    3,
                                                    rest > 1 || rest == 0 ? 0x15 : 2,
                                                    rest > 2 || rest == 0 ? 0x16 : 0xC,
                                                    0);
                                        fn_800599C8(0x15, 0, 0x14, 2, rest == 0 ? 0x17 : 0xC, 0);
                                        fn_800599C8(0x16, 0x14, 3, rest == 0 ? 0x17 : 2, 0xC, 0);
                                        fn_800599C8(0x17, 0x15, 0x16, 2, 0xC, 0);
                                        break;
                                    case 1:
                                        fn_800599C8(0xC, rest > 2 || rest == 0 ? 0x16 : 0x14, 3, 1, 0, 0);
                                        fn_800599C8(1, 2, 0xC, 0, 0, 0);
                                        fn_800599C8(0x14,
                                                    0,
                                                    3,
                                                    rest > 1 || rest == 0 ? 0x15 : 2,
                                                    rest > 2 || rest == 0 ? 0x16 : 0xC,
                                                    0);
                                        fn_800599C8(0x15, 0, 0x14, 2, rest == 0 ? 0x17 : 0xC, 0);
                                        fn_800599C8(0x16, 0x14, 3, rest == 0 ? 0x17 : 2, 0xC, 0);
                                        fn_800599C8(0x17, 0x15, 0x16, 2, 0xC, 0);
                                        break;
                                    case 2: break;
                                }
                                fn_8005A4CC(1);
                            } else {
                                fn_8000B170(0x222, 0, 1.f);
                            }
                        } else {
                            fn_800BA5B8(0xC);
                            lbl_8063EED8->_000 = get_a0(GSrender::sInstance) / GSrender::sInstance->getRefreshRate();
                            fn_800BA61C(9, key - 0x14);
                            fn_80253DB0(fn_800BA98C(0xD), 0xC, 0);
                            fn_8005A4CC(1);
                        }
                    }
                }
            } else {
                // Shows the help of the button that became the current one, if any.
                switch (key) {
                    case 1:
                        fn_80253DB0(fn_800BA98C(0), 0, 0);
                        fn_80253DB0(fn_800BA98C(0xC), 0x16, 0);
                        fn_80253DB0(fn_800BA98C(0xD), 0xC, 0);
                        fn_80253DB0(fn_800BA98C(0x1A), 6, 0);
                        if (fn_80162A90(0x261) == 2) {
                            if (fn_80162A90(0x265) != 0) {
                                fn_800BA9F0(1, 0x5184);
                            } else {
                                fn_800BA9F0(1, 0x51D4);
                            }
                        } else if (fn_800BA7EC(5) != 0) {
                            fn_800BA9F0(1, 0x2D04);
                        } else if (fn_800E63E4(0)) {
                            fn_800BA9F0(1, 0x2CE7);
                        } else if (fn_800E63D0() == 2 && !fn_800E63E4(1)) {
                            fn_800BA9F0(1, 0x2CE7);
                        } else {
                            fn_800BA9F0(1, 0x2CF2);
                        }
                        break;
                    case 2:
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(0xC), 1, 0);
                        fn_80253DB0(fn_800BA98C(0xD), 0xC, 0);
                        fn_80253DB0(fn_800BA98C(0x1A), 6, 0);
                        fn_800BA9F0(1, 0x2CED);
                        break;
                    case 3:
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(0xC), 0, 0);
                        fn_80253DB0(fn_800BA98C(0xD), 0xC, 0);
                        fn_80253DB0(fn_800BA98C(0x1A), 6, 0);
                        fn_800BA9F0(1, 0x2CEC);
                        break;
                    case 0xB:
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(0xC), 9, 0);
                        fn_80253DB0(fn_800BA98C(0xD), 0xC, 0);
                        fn_800BA9F0(1, 0x2CF0);
                        break;
                    case 0xC:
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(0xC), 10, 0);
                        fn_80253DB0(fn_800BA98C(0xD), 0xC, 0);
                        fn_800BA9F0(1, 0x2CF1);
                        break;
                    case 0xD:
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(0xC), 0x16, 0);
                        fn_80253DB0(fn_800BA98C(0xD), 0xC, 0);
                        fn_80253DB0(fn_800BA98C(0x1A), 0, 0);
                        fn_800BA9F0(1, 0x2CFA);
                        break;
                    case 0xE:
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(0xC), 0x16, 0);
                        fn_80253DB0(fn_800BA98C(0xD), 0xC, 0);
                        fn_80253DB0(fn_800BA98C(0x1A), 1, 0);
                        fn_800BA9F0(1, 0x2CFB);
                        break;
                    case 0xF:
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(0xC), 0x16, 0);
                        fn_80253DB0(fn_800BA98C(0xD), 0xC, 0);
                        fn_80253DB0(fn_800BA98C(0x1A), 2, 0);
                        fn_800BA9F0(1, 0x2CFC);
                        break;
                    case 0x14:
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(0xC), 0x16, 0);
                        fn_80253DB0(fn_800BA98C(0xD), 0, 0);
                        fn_80253DB0(fn_800BA98C(0x1A), 6, 0);
                        if (fn_800BA7EC(5) == 2 && page == fn_800BA7EC(0xB) && fn_800BA7EC(0xC) == 0) {
                            fn_800BA9F0(1, 0x2D03);
                        } else {
                            index = fn_800BA7EC(0) * 4;
                            if (lbl_8047CE18[index]._0_0) {
                                if (fn_800E63E4(1)) {
                                    fn_800BA9F0(1, 0x46B6);
                                } else {
                                    fn_800BA9F0(1, 0x2CF5);
                                    if (fn_80162A90(0x261) == 2 && fn_80162A90(0x267) == 2 &&
                                        lbl_8047CE18[index]._0_7_1 == fn_800E64BC(0)) {
                                        fn_800BA9F0(1, 0x5234);
                                    }
                                }
                            } else {
                                fn_8015C308(0x51, fn_800E5630(0, 0, lbl_8047CE18[index]._0_7_1));
                                fn_800BA9F0(1, 0x2CEE);
                            }
                        }
                        break;
                    case 0x15:
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(0xC), 0x16, 0);
                        fn_80253DB0(fn_800BA98C(0xD), 1, 0);
                        fn_80253DB0(fn_800BA98C(0x1A), 6, 0);
                        if (fn_800BA7EC(5) == 2 && page == fn_800BA7EC(0xB) && fn_800BA7EC(0xC) == 1) {
                            fn_800BA9F0(1, 0x2D03);
                        } else {
                            index = fn_800BA7EC(0) * 4 + 1;
                            if (lbl_8047CE18[index]._0_0) {
                                fn_800BA9F0(1, 0x2CF5);
                                if (fn_80162A90(0x261) == 2 && fn_80162A90(0x267) == 2 &&
                                    lbl_8047CE18[index]._0_7_1 == fn_800E64BC(0)) {
                                    fn_800BA9F0(1, 0x5234);
                                }
                            } else {
                                fn_8015C308(0x51, fn_800E5630(0, 0, lbl_8047CE18[index]._0_7_1));
                                fn_800BA9F0(1, 0x2CEE);
                            }
                        }
                        break;
                    case 0x16:
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(0xC), 0x16, 0);
                        fn_80253DB0(fn_800BA98C(0xD), 2, 0);
                        fn_80253DB0(fn_800BA98C(0x1A), 6, 0);
                        if (fn_800BA7EC(5) == 2 && page == fn_800BA7EC(0xB) && fn_800BA7EC(0xC) == 2) {
                            fn_800BA9F0(1, 0x2D03);
                        } else {
                            index = fn_800BA7EC(0) * 4 + 2;
                            if (lbl_8047CE18[index]._0_0) {
                                fn_800BA9F0(1, 0x2CF5);
                                if (fn_80162A90(0x261) == 2 && fn_80162A90(0x267) == 2 &&
                                    lbl_8047CE18[index]._0_7_1 == fn_800E64BC(0)) {
                                    fn_800BA9F0(1, 0x5234);
                                }
                            } else {
                                fn_8015C308(0x51, fn_800E5630(0, 0, lbl_8047CE18[index]._0_7_1));
                                fn_800BA9F0(1, 0x2CEE);
                            }
                        }
                        break;
                    case 0x17:
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(0xC), 0x16, 0);
                        fn_80253DB0(fn_800BA98C(0xD), 3, 0);
                        fn_80253DB0(fn_800BA98C(0x1A), 6, 0);
                        if (fn_800BA7EC(5) == 2 && page == fn_800BA7EC(0xB) && fn_800BA7EC(0xC) == 3) {
                            fn_800BA9F0(1, 0x2D03);
                        } else {
                            index = fn_800BA7EC(0) * 4 + 3;
                            if (lbl_8047CE18[index]._0_0) {
                                fn_800BA9F0(1, 0x2CF5);
                                if (fn_80162A90(0x261) == 2 && fn_80162A90(0x267) == 2 &&
                                    lbl_8047CE18[index]._0_7_1 == fn_800E64BC(0)) {
                                    fn_800BA9F0(1, 0x5234);
                                }
                            } else {
                                fn_8015C308(0x51, fn_800E5630(0, 0, lbl_8047CE18[index]._0_7_1));
                                fn_800BA9F0(1, 0x2CEE);
                            }
                        }
                        break;
                }
            }
            break;
        }
        // Cancels the exchange of two teams.
        case 0xE:
            if (fn_80253DD0(fn_800BA98C(0)) == 3) {
                lbl_8063EEEE |= 0x800;
                fn_800BA61C(5, 0);
                fn_800BA5B8(1);
                switch (fn_80162A90(0x18)) {
                    case 1:
                        fn_800BA9F0(0, 0x2CE3);
                        lbl_8063EEEE |= 0x400;
                        break;
                    case 2: fn_800BA9F0(0, 0x2CE4); break;
                    case 3: fn_800BA9F0(0, 0x2CE5); break;
                    case 4: fn_800BA9F0(0, 0x2CE6); break;
                }
            }
            break;
        // Counts the frames of the page change, then sets the new page. Bit 7 of the mode is set to go forward.
        case 2:
            if ((mode & 0xF) == 0xE) {
                key = static_cast<s8>(page - 1);
                if (mode & 0x80) {
                    key = static_cast<s8>(page + 1);
                }
                fn_80253DF0(fn_800BA98C(0xF), 8, TRUE);
                if (key == pages) {
                    rest = static_cast<s8>(fn_800BA7EC(1)) % 4;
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
                    if (key - 2 >= 0) {
                        index = (key - 2) * 4;
                        for (place = index; place < index + 4; place++) {
                            if (fn_800BAA30(lbl_8047CE18[place]._0_7_1) == NULL) {
                                fn_800BAAD8(lbl_8047CE18[place]._0_7_1, 0x98, 0xE4);
                                fn_800C4E14(lbl_8047CE18[place]._0_7_1, fn_800BAA30(lbl_8047CE18[place]._0_7_1));
                            }
                        }
                    }
                }
                fn_800BA5B8(3);
                fn_800BA61C(0, key - 1);
                mode &= 0x80;
                fn_800BA61C(2, mode);
                fn_80253DB0(fn_800BA98C(0xF), 7, 0);
                fn_80253DB0(fn_800BA98C(0x10), 7, 0);
                fn_80253DB0(fn_800BA98C(0x11), 7, 0);
                fn_80253DB0(fn_800BA98C(0x12), 7, 0);
                fn_80253DF0(fn_800BA98C(0x13), 8, FALSE);
                fn_80253DF0(fn_800BA98C(0x14), 8, FALSE);
                fn_80253DF0(fn_800BA98C(0x15), 8, FALSE);
                fn_80253DF0(fn_800BA98C(0x16), 8, FALSE);
            } else {
                fn_800BA61C(2, static_cast<u8>(mode + 1));
            }
            break;
        // Prepares the textures of the next page and links the buttons again.
        case 3: {
            if (page < pages) {
                pageStart = page * 4;
                if (fn_800BAA30(lbl_8047CE18[pageStart]._0_7_1) == NULL) {
                    fn_800BAAD8(lbl_8047CE18[pageStart]._0_7_1, 0x98, 0xE4);
                    fn_800C4E14(lbl_8047CE18[pageStart]._0_7_1, fn_800BAA30(lbl_8047CE18[pageStart]._0_7_1));
                }
                if (fn_800BAA30(lbl_8047CE18[pageStart + 1]._0_7_1) == NULL && fn_800BA7EC(1) > pageStart + 1) {
                    fn_800BAAD8(lbl_8047CE18[pageStart + 1]._0_7_1, 0x98, 0xE4);
                    fn_800C4E14(lbl_8047CE18[pageStart + 1]._0_7_1, fn_800BAA30(lbl_8047CE18[pageStart + 1]._0_7_1));
                }
                if (fn_800BAA30(lbl_8047CE18[pageStart + 2]._0_7_1) == NULL && fn_800BA7EC(1) > pageStart + 2) {
                    fn_800BAAD8(lbl_8047CE18[pageStart + 2]._0_7_1, 0x98, 0xE4);
                    fn_800C4E14(lbl_8047CE18[pageStart + 2]._0_7_1, fn_800BAA30(lbl_8047CE18[pageStart + 2]._0_7_1));
                }
                if (fn_800BAA30(lbl_8047CE18[pageStart + 3]._0_7_1) == NULL && fn_800BA7EC(1) > pageStart + 3) {
                    fn_800BAAD8(lbl_8047CE18[pageStart + 3]._0_7_1, 0x98, 0xE4);
                    fn_800C4E14(lbl_8047CE18[pageStart + 3]._0_7_1, fn_800BAA30(lbl_8047CE18[pageStart + 3]._0_7_1));
                }
            }
            fn_800598F8(0, 0);
            if (mode & 0x80) {
                fn_800D7BF8(0x29, 2);
            } else {
                fn_800D7BF8(0x29, 3);
            }
            fn_800BA5B8(5);
            if (page == pages) {
                rest = static_cast<s8>(fn_800BA7EC(1)) % 4;
                lbl_8063EEEE &= ~1;
                lbl_8063EEEE |= 2;
            } else {
                rest = 0;
                if (page > 1) {
                    lbl_8063EEEE |= 2;
                } else {
                    lbl_8063EEEE &= ~2;
                }
                lbl_8063EEEE |= 1;
            }
            // The original has no case 3 below: in this mode the teams have no links after a page change.
            if (fn_800BA7EC(5) != 0) {
                setPageLinks(rest, 1);
                switch (fn_800E63D0()) {
                    case 0:
                        fn_800599C8(1, 2, 0, 0, 0, 0);
                        fn_800599C8(0x14, 0, 3, rest > 1 || rest == 0 ? 0x15 : 2, rest > 2 || rest == 0 ? 0x16 : 0, 0);
                        fn_800599C8(0x15, 0, 0x14, 2, rest == 0 ? 0x17 : 0, 0);
                        fn_800599C8(0x16, 0x14, 3, rest == 0 ? 0x17 : 2, 0, 0);
                        fn_800599C8(0x17, 0x15, 0x16, 2, 0, 0);
                        break;
                    case 1:
                        fn_800599C8(1, 2, 0, 0, 0, 0);
                        fn_800599C8(0x14, 0, 3, rest > 1 || rest == 0 ? 0x15 : 2, rest > 2 || rest == 0 ? 0x16 : 0, 0);
                        fn_800599C8(0x15, 0, 0x14, 2, rest == 0 ? 0x17 : 0, 0);
                        fn_800599C8(0x16, 0x14, 3, rest == 0 ? 0x17 : 2, 0, 0);
                        fn_800599C8(0x17, 0x15, 0x16, 2, 0, 0);
                        break;
                    case 2: break;
                }
            } else {
                left = lbl_8063EEEE & 0x400 ? 0xB : 0;
                setPageLinks(rest, 1);
                switch (fn_800E63D0()) {
                    case 0:
                        if (left) {
                            fn_800599C8(0xB, rest > 2 || rest == 0 ? 0x16 : 0x14, 3, 0xC, 0, 0);
                        }
                        if (rest == 0) {
                            fn_800599C8(0xC, 0x17, left, 1, 0, 0);
                        } else if (rest > 1) {
                            fn_800599C8(0xC, 0x15, left, 1, 0, 0);
                        } else {
                            fn_800599C8(0xC, 0x14, left, 1, 0, 0);
                        }
                        fn_800599C8(1, 2, 0xC, 0, 0, 0);
                        fn_800599C8(0x14,
                                    0,
                                    3,
                                    rest > 1 || rest == 0 ? 0x15 : 2,
                                    static_cast<u16>(rest > 2 || rest == 0 ? 0x16 :
                                                     left == 0             ? 0xC :
                                                                             0xB),
                                    0);
                        fn_800599C8(0x15, 0, 0x14, 2, rest == 0 ? 0x17 : 0xC, 0);
                        fn_800599C8(0x16, 0x14, 3, rest == 0 ? 0x17 : 2, static_cast<u16>(left == 0 ? 0xC : 0xB), 0);
                        fn_800599C8(0x17, 0x15, 0x16, 2, 0xC, 0);
                        break;
                    case 1:
                        fn_800599C8(0xC, rest > 2 || rest == 0 ? 0x16 : 0x14, 3, 1, 0, 0);
                        fn_800599C8(1, 2, 0xC, 0, 0, 0);
                        fn_800599C8(0x14,
                                    0,
                                    3,
                                    rest > 1 || rest == 0 ? 0x15 : 2,
                                    rest > 2 || rest == 0 ? 0x16 : 0xC,
                                    0);
                        fn_800599C8(0x15, 0, 0x14, 2, rest == 0 ? 0x17 : 0xC, 0);
                        fn_800599C8(0x16, 0x14, 3, rest == 0 ? 0x17 : 2, 0xC, 0);
                        fn_800599C8(0x17, 0x15, 0x16, 2, 0xC, 0);
                        break;
                    case 2:
                        fn_800599C8(0x14,
                                    0,
                                    3,
                                    rest > 1 || rest == 0 ? 0x15 : 2,
                                    rest > 2 || rest == 0 ? 0x16 : 0xD,
                                    0);
                        fn_800599C8(0x15, 0, 0x14, 2, rest == 0 ? 0x17 : 0xD, 0);
                        fn_800599C8(0x16, 0x14, 3, rest == 0 ? 0x17 : 2, 0xD, 0);
                        fn_800599C8(0x17, 0x15, 0x16, 2, 0xD, 0);
                        fn_800599C8(0xD, 0x14, 0, 0xE, 0, 0);
                        if (fn_80162A90(0x261) == 2) {
                            fn_800599C8(0xE, 0x14, 0xD, 0xF, 0, 0);
                            fn_800599C8(0xF, 0x14, 0xE, 1, 0, 0);
                            fn_800599C8(1, 2, 0xF, 0, 0, 0);
                        } else {
                            switch (fn_800E644C()) {
                                case 0:
                                case 2:
                                    fn_800599C8(0xE, 0x14, 0xD, 1, 0, 0);
                                    fn_800599C8(1, 2, 0xE, 0, 0, 0);
                                    break;
                                case 1:
                                default:
                                    fn_800599C8(0xE, 0x14, 0xD, 0xF, 0, 0);
                                    fn_800599C8(0xF, 0x14, 0xE, 1, 0, 0);
                                    fn_800599C8(1, 2, 0xF, 0, 0, 0);
                                    break;
                            }
                        }
                        break;
                }
            }
            fn_80253DF0(fn_800BA98C(0xF), 9, 1);
            fn_80253DF0(fn_800BA98C(0x10), 9, 1);
            fn_80253DF0(fn_800BA98C(0x11), 9, 1);
            fn_80253DF0(fn_800BA98C(0x12), 9, 1);
            break;
        }
        // Fills the list again from the range chosen with the buttons 0xD to 0xF.
        case 6:
            if (fn_80253DD0(fn_800BA98C(0x1A)) == 3) {
                fn_80162940(0x18, lbl_8063EEF1, TRUE);
                switch (lbl_8063EEF1) {
                    case 1:
                        flags = 1;
                        first = 0;
                        last = 0x25;
                        break;
                    case 2:
                        first = 0x25;
                        flags = 2;
                        last = 0x2B;
                        break;
                    case 3:
                        first = 0x2B;
                        flags = 4;
                        last = 0x68;
                        break;
                    case 4:
                        first = 0x68;
                        flags = 8;
                        last = 0x81;
                        break;
                }
                fn_800BA9F0(0, 0x2CF4);
                secondCount = 0;
                count = 0;
                for (; first < last; first++) {
                    if (fn_800E5224(4, first)) {
                        // As in the state 0, 0x80 becomes 0.
                        lbl_8047CE18[count]._0_7_1 = first;
                        lbl_8047CE18[count]._0_0 = 0;
                        fn_800E2950(lbl_8047CE18[count]._0_7_1);
                        count++;
                    } else if (fn_800E5224(5, first)) {
                        secondCount++;
                    }
                }
                // The original does not test _0014 here, unlike the state 0.
                if (!fn_800E5224(7, 0)) {
                    flags |= 1;
                }
                if (!fn_800E5224(6, 0)) {
                    flags |= 2;
                }
                if (!fn_800E5224(8, 0)) {
                    flags |= 4;
                }
                if (!fn_800E5224(9, 0)) {
                    flags |= 8;
                }
                fn_800BA61C(1, count);
                fn_800BA61C(3, secondCount);
                fn_800BA61C(4, flags);
                fn_800BA61C(0, 0);

                for (s32 i = 0; i < static_cast<s32>(ARRAY_LENGTH(lbl_8063EED8->_11c)); i++) {
                    if (lbl_8063EED8->_11c[i] != NULL) {
                        lbl_8063EED8->_11c[i]->fn_8023E2D0();
                    }
                    lbl_8063EED8->_11c[i] = NULL;
                }
                for (s32 i = 0; i < 4; i++) {
                    if (fn_800BAA30(lbl_8047CE18[i]._0_7_1) == NULL) {
                        fn_800BAAD8(lbl_8047CE18[i]._0_7_1, 0x98, 0xE4);
                    }
                }
                fn_800C4E14(lbl_8047CE18[0]._0_7_1, fn_800BAA30(lbl_8047CE18[0]._0_7_1));
                if (count > 1) {
                    fn_800C4E14(lbl_8047CE18[1]._0_7_1, fn_800BAA30(lbl_8047CE18[1]._0_7_1));
                }
                if (count > 2) {
                    fn_800C4E14(lbl_8047CE18[2]._0_7_1, fn_800BAA30(lbl_8047CE18[2]._0_7_1));
                }
                if (count > 3) {
                    fn_800C4E14(lbl_8047CE18[3]._0_7_1, fn_800BAA30(lbl_8047CE18[3]._0_7_1));
                }
                fn_800BA5B8(1);
                fn_80253DF0(fn_800BA98C(0xF), 8, TRUE);
                if (count > 1) {
                    fn_80253DF0(fn_800BA98C(0x10), 8, TRUE);
                }
                if (count > 2) {
                    fn_80253DF0(fn_800BA98C(0x11), 8, TRUE);
                }
                if (count > 3) {
                    fn_80253DF0(fn_800BA98C(0x12), 8, TRUE);
                }
                fn_80253DB0(fn_800BA98C(0xF), 9, 0);
                if (count > 1) {
                    fn_80253DB0(fn_800BA98C(0x10), 9, 0);
                }
                if (count > 2) {
                    fn_80253DB0(fn_800BA98C(0x11), 9, 0);
                }
                if (count > 3) {
                    fn_80253DB0(fn_800BA98C(0x12), 9, 0);
                }

                lbl_8063EEEE = 0x1001;
                if (count <= 4) {
                    lbl_8063EEEE = 0x1000;
                }
                if (page == 1) {
                    lbl_8063EEEE &= ~2;
                }
                if (lbl_8063EEF1 == 4) {
                    lbl_8063EEEE &= ~0x400;
                }
                if (fn_800E63D0() == 2 && !fn_800E63E4(1) && !fn_800E63E4(0)) {
                    fn_800D7704();
                }
            }
            break;
        // Opens the screen 0xD, the blank passes, once the closing animation has ended.
        case 8:
            if (fn_80253DD0(fn_800BA98C(0xC)) == 3) {
                lbl_8063EEEE &= ~0x800;
                fn_800BA558(0xD);
                fn_800BA5B8(0);
                fn_800BA61C(0x11, 1);
            }
            break;
        // Waits for the closing animations, then leaves the screen or opens the chosen team.
        case 0xA:
            if ((fn_800E63E4(1) || fn_80253DD0(fn_800BA98C(0)) == 3 || fn_80253DE0(fn_800BA98C(0)) == 2) &&
                (fn_80253DD0(fn_800BA98C(0xC)) == 3 || fn_80253DE0(fn_800BA98C(0xC)) == 0x16) &&
                (fn_80253DD0(fn_800BA98C(0xD)) == 3 || fn_80253DE0(fn_800BA98C(0xD)) == 0xC)) {
                if (fn_80253DE0(fn_800BA98C(0)) == 1) {
                    fn_80056274();
                    fn_800BA5B8(0xB);
                    if (fn_800E63D0() == 2 && fn_800E63E4(1)) {
                        break;
                    }
                    if (fn_80162A90(0x261) == 2 && fn_80162A90(0x267) == 1) {
                        break;
                    }
                    if (fn_800E63E4(2)) {
                        fn_80056458(TRUE);
                    }
                } else {
                    fn_80253DF0(fn_800BA98C(0xD), 8, FALSE);
                    fn_80253DF0(fn_800BA98C(0x10), 8, FALSE);
                    fn_80253DF0(fn_800BA98C(0x11), 8, FALSE);
                    fn_80253DF0(fn_800BA98C(0x12), 8, FALSE);
                    fn_80253DF0(fn_800BA98C(0x1A), 8, FALSE);
                    fn_80253DF0(fn_800BA98C(0xF), 8, TRUE);
                    fn_80253DB0(fn_800BA98C(0xF), 7, 0);
                    fn_800BA558(2);
                    fn_800BA5B8(0);
                    if (fn_800E63E4(1)) {
                        fn_80253DF0(fn_800BA98C(0), 8, FALSE);
                    }
                }
            }
            break;
        // Once fn_800562F8 allows it, starts the next floor, or this screen again for another choice.
        case 0xB:
            if (fn_800562F8()) {
                switch (fn_800E63D0()) {
                    case 0:
                    case 1: lbl_8063F640->fn_802267A8(0x834); break;
                    case 2:
                        if (fn_800E63E4(0)) {
                            lbl_8063F640->fn_802267A8(0x834);
                        } else if (!fn_800E63E4(1)) {
                            if (fn_80162A90(0x261) == 4) {
                                lbl_8063F640->fn_802267A8(0xAF2);
                                fn_80162940(0x262, 0, TRUE);
                            } else if (fn_80162A90(0x261) == 2) {
                                if (fn_80162A90(0x267) == 1) {
                                    fn_800563EC(0x21, FALSE);
                                    lbl_8063F640->fn_802267A8(0x834);
                                    fn_80057FB4(2);
                                    fn_80162940(0x267, fn_80162A90(0x267) - 1, TRUE);
                                } else {
                                    if (fn_800E5224(7, 0)) {
                                        fn_80162940(0x18, 1, TRUE);
                                    } else {
                                        fn_80162940(0x18, 2, TRUE);
                                    }
                                    fn_80162940(0x267, 1, TRUE);
                                    fn_80162940(0x265, 0, TRUE);
                                    fn_800BA558(0);
                                    fn_800BA5B8(0);
                                    fn_800BA61C(0, 0);
                                    fn_800E6460(0);
                                    fn_800562BC();
                                    fn_80253DF0(fn_800BA98C(0x1A), 8, FALSE);
                                    fn_80253DF0(fn_800BA98C(0xC), 8, FALSE);
                                    fn_80253DF0(fn_800BA98C(0), 8, FALSE);
                                }
                            } else {
                                fn_80162940(0x37, 1, TRUE);
                                lbl_8063F640->fn_802267A8(0x898);
                            }
                        }
                        break;
                    case 3:
                        fn_80162940(0x37, 1, TRUE);
                        lbl_8063F640->fn_802267A8(0x898);
                        break;
                }
            }
            break;
        // Exchanges two teams of different pages after half a second.
        case 0xC:
            if (get_a0(GSrender::sInstance) / GSrender::sInstance->getRefreshRate() - lbl_8063EED8->_000 > 0.5) {
                fn_800BA5B8(0xD);
                lbl_8063EED8->_000 = get_a0(GSrender::sInstance) / GSrender::sInstance->getRefreshRate();
                teamId = lbl_8047CE18[(fn_800BA7EC(0xB) - 1) * 4 + fn_800BA7EC(0xC)]._0_7_1;
                firstTeam = fn_800E5AD0(teamId);
                secondTeam = fn_800E5AD0(lbl_8047CE18[(page - 1) * 4 + fn_800BA7EC(9)]._0_7_1);
                savedRecord = *firstTeam;
                *firstTeam = *secondTeam;
                *secondTeam = savedRecord;
                firstTexture = fn_800BAA30(teamId);
                secondTexture = fn_800BAA30(lbl_8047CE18[(page - 1) * 4 + fn_800BA7EC(9)]._0_7_1);
                savedTexture = *firstTexture;
                *firstTexture = *secondTexture;
                *secondTexture = savedTexture;
                switch (fn_80162A90(0x18)) {
                    case 1:
                        fn_800BA9F0(0, 0x2CE3);
                        lbl_8063EEEE |= 0x400;
                        break;
                    case 2: fn_800BA9F0(0, 0x2CE4); break;
                    case 3: fn_800BA9F0(0, 0x2CE5); break;
                    case 4: fn_800BA9F0(0, 0x2CE6); break;
                }
                if (fn_800E63E4(1)) {
                    fn_800BA9F0(0, 0x46B3);
                }
                fn_800BA9F0(1, 0x2CF2);
                fn_800BA61C(5, 0);
                lbl_8063EEEE |= 0x800;
            }
            break;
        // Waits for another half second before the list is shown again.
        case 0xD:
            if (get_a0(GSrender::sInstance) / GSrender::sInstance->getRefreshRate() - lbl_8063EED8->_000 > 0.5) {
                fn_800BA5B8(1);
                lbl_8063EED8->_000 = get_a0(GSrender::sInstance) / GSrender::sInstance->getRefreshRate();
            }
            break;
    }
    return key;
}

extern "C" void fn_800D13B4(Byte8C *d, const Byte8C *s) {
    d->a = s->a;
    d->b = s->b;
    d->c = s->c;
    d->d = s->d;
    d->e = s->e;
}

void fn_800D13FC(void) {
    switch (lbl_8063EEF0) {
        case 1:  fn_8015C4F4(3, 0x30b7); break;
        case 2:  fn_8015C4F4(4, 0x30bf); break;
        case 3:  fn_8015C4F4(4, 0x30c0); break;
        case 4:  fn_8015C4F4(4, 0x30c1); break;
        case 5:  fn_8015C4F4(4, 0x30c2); break;
        case 6:  fn_8015C4F4(4, 0x30c3); break;
        case 7:  fn_8015C4F4(3, 0x30c4); break;
        case 8:  fn_8015C4F4(4, 0x30c5); break;
        case 9:  fn_8015C4F4(4, 0x30c6); break;
        case 10: fn_8015C4F4(4, 0x30c7); break;
    }
}

void fn_800D149C(u8 v) {
    lbl_8063EEF0 = v;
}

void fn_800D14A4(s16 a) {
    u8 m;
    u8 sel;
    int slot;
    int hl;
    s8 idx;
    s8 base;
    f32 x;
    f32 t;
    int flag;
    GSrender *r = GSrender::sInstance;
    t = (f32)(get_a0(r) / r->getRefreshRate() - lbl_8063EED8->_000) / 0.5f;
    m = fn_800BA7EC(2);
    fn_80253E4C(a, 8, &flag);
    if (flag == 0) {
        return;
    }
    base = fn_800BA7EC(0) * 4;
    if ((fn_800BA578() == 2 && fn_800BA5CC() != 8) || fn_800BA578() == 3 || fn_800BA578() == 9 ||
        (fn_800BA578() == 0xd && fn_800BA5CC() >= 0xa && fn_800BA5CC() < 0x15)) {
        u32 lo;
        x = 0.0f;
        lo = m & 0xf;
        if (lo <= 0xe) {
            if (m & 0x80) {
                x -= 640.0f * GSmath::sin(90.0f * lo / 14.0f);
            } else {
                x += 640.0f * GSmath::sin(90.0f * lo / 14.0f);
            }
            if (a == fn_800BA98C(0x10)) {
                x += 640.0f;
            } else if (a == fn_800BA98C(0x11)) {
                x -= 640.0f;
            }
        }
        fn_80253E10(a, 5, 1.0f);
        fn_80253E10(a, 6, 1.0f);
        fn_80253E10(a, 3, x);
        fn_80253E10(a, 4, 10.0f);
        if (fn_800BA578() == 0xd) {
            sel = fn_800BA7EC(0x14);
        } else {
            sel = fn_800BA7EC(9);
        }
        if (a == fn_800BA98C(0xf)) {
            idx = 3 - (0x12 - sel);
        } else if (a == fn_800BA98C(0x10)) {
            idx = 4 - (0x12 - sel);
        } else if (a == fn_800BA98C(0x11)) {
            idx = 2 - (0x12 - sel);
            if (idx + base < 0) {
                idx = 0;
            }
        }
    } else {
        hl = 0;
        f32 s;
        f32 w;
        f32 y;
        f32 h;
        u32 lo;
        if (a == fn_800BA98C(0xf)) {
            slot = 1;
            idx = 0;
        } else if (a == fn_800BA98C(0x10)) {
            slot = 2;
            idx = 1;
        } else if (a == fn_800BA98C(0x11)) {
            slot = 3;
            idx = 2;
        } else if (a == fn_800BA98C(0x12)) {
            slot = 4;
            idx = 3;
        } else if (a == fn_800BA98C(0x13)) {
            slot = 1;
            hl = 1;
            if (m & 0x80) {
                idx = 4;
            } else if (base > 0) {
                idx = -4;
            }
        } else if (a == fn_800BA98C(0x14)) {
            slot = 2;
            hl = 1;
            if (m & 0x80) {
                idx = 5;
            } else if (base > 0) {
                idx = -3;
            }
        } else if (a == fn_800BA98C(0x15)) {
            slot = 3;
            hl = 1;
            if (m & 0x80) {
                idx = 6;
            } else if (base > 0) {
                idx = -2;
            }
        } else if (a == fn_800BA98C(0x16)) {
            slot = 4;
            hl = 1;
            if (m & 0x80) {
                idx = 7;
            } else if (base > 0) {
                idx = -1;
            }
        } else {
            return;
        }
        x = 0.0f;
        w = lbl_80416AB8[slot].v[2] - lbl_80416AB8[slot].v[0];
        if (w <= x) {
            s = 1.0f;
        } else {
            s = w / (lbl_80416AB8[0].v[2] - lbl_80416AB8[0].v[0]);
            x = (lbl_80416AB8[slot].v[0] + w / 2) -
                (lbl_80416AB8[0].v[0] + (lbl_80416AB8[0].v[1] - lbl_80416AB8[0].v[0]) / 2);
        }
        fn_80253E10(a, 5, s);
        if (fn_800BA578() == 0) {
            if (fn_800BA5CC() == 0xc) {
                if (slot - 1 == (u32)fn_800BA7EC(9)) {
                    if (t >= 1.0f) {
                        t = 1.0f;
                    }
                    x += 640.0f * (f32)sin(0.017453292f * (90.0f * t));
                }
            } else if (fn_800BA5CC() == 0xd) {
                if (slot - 1 == (u32)fn_800BA7EC(9)) {
                    if (t >= 1.0f) {
                        t = 1.0f;
                    }
                    x -= 640.0f * (1.0f - (f32)sin(0.017453292f * (90.0f * t)));
                }
            }
        }
        if (hl) {
            if (m & 0x80) {
                x += 640.0f;
            } else {
                x -= 640.0f;
            }
        }
        lo = m & 0xf;
        if (lo <= 0xe) {
            if (m & 0x80) {
                x -= 640.0f * GSmath::sin(90.0f * lo / 14.0f);
            } else {
                x += 640.0f * GSmath::sin(90.0f * lo / 14.0f);
            }
        }
        fn_80253E10(a, 3, x);
        y = 0.0f;
        h = lbl_80416AB8[slot].v[7] - lbl_80416AB8[slot].v[4];
        if (h <= y) {
            s = 1.0f;
        } else {
            s = h / (lbl_80416AB8[0].v[6] - lbl_80416AB8[0].v[4]);
            y = (240.0f - (240.0f - lbl_80416AB8[0].v[4]) * s) - lbl_80416AB8[slot].v[4];
        }
        fn_80253E10(a, 6, s);
        fn_80253E10(a, 4, y);
    }
    if (fn_800BA578() == 0xd && fn_800BA5CC() != 0x14) {
        return;
    }
    idx += base;
    if (lbl_8047CE18[idx]._0_0) {
        fn_80253DF0(a, 2, 0x808080FF);
    } else {
        fn_80253DF0(a, 2, 0xFFFFFFFF);
    }
}

void fn_800D1BB4(s16 a) {
    f32 y, x;
    GSrender *r = GSrender::sInstance;
    f32 t = (f32)(get_a0(r) / r->getRefreshRate() - lbl_8063EED8->_000) / 0.25f;
    int flag;
    fn_80253E4C(a, 8, &flag);
    if (flag == 0) {
        return;
    }
    if (fn_80253DE0(fn_800BA98C(0)) == 0) {
        fn_80059A54(1, &lbl_8047D5D8);
    }
    switch (fn_80253DE0(fn_800BA98C(0xc))) {
        case 1: fn_80059A54(2, &lbl_8047D5D8); break;
        case 0: fn_80059A54(3, &lbl_8047D5D8); break;
        case 5: fn_80059A54(7, &lbl_8047D5D8); break;
        case 6: fn_80059A54(8, &lbl_8047D5D8); break;
        case 7: fn_80059A54(9, &lbl_8047D5D8); break;
    }
    int n = 0x15;
    switch (fn_80253DE0(fn_800BA98C(0xf))) {
        case 6: n = 0x16;
        case 5: n++;
        case 4: n++;
        case 3: n++;
        case 2: n++;
        case 1: fn_80059A54(n, &lbl_8047D5D8); break;
    }
    x = (lbl_8047D5D8.v[1] + lbl_8047D5D8.v[0]) / 2;
    y = -(lbl_8047D5D8.v[6] + lbl_8047D5D8.v[4]) / 2 + (lbl_80416B58.g - lbl_80416B58.e);
    if (fn_800BA5CC() == 0x13) {
        x += 480.0f * (1.0f - (f32)cos(0.017453292f * (90.0f * t)));
    }
    fn_80253E10(a, 3, x);
    fn_80253E10(a, 4, y);
}

static inline void fn_800D1E50_sub(s16 a, Unk8025402C *b, int type, Unk80058EA0_1FC *p) {
    switch (type) {
        case 0x13:
            fn_80253EB4(a,
                        b,
                        1,
                        BoxPokemon_GetValue(p->boxMon(), MON_DATA_CHECKSUM_FAILED, NULL) ?
                            0 :
                            (u32)fn_8005A9F8(lbl_8041BFE0[fn_80056F68(p->boxMon(), 0)]));
            break;
        case 0x14: {
            if (fn_80056F68(p->boxMon(), 0) != fn_80056F68(p->boxMon(), 1)) {
                fn_80253EB4(a,
                            b,
                            1,
                            BoxPokemon_GetValue(p->boxMon(), MON_DATA_CHECKSUM_FAILED, NULL) ?
                                0 :
                                (u32)fn_8005A9F8(lbl_8041BFE0[fn_80056F68(p->boxMon(), 1)]));
            }
            break;
        }
        case 0x15: break;
        case 0x16:
            switch (fn_80056A5C(p->boxMon())) {
                case 0: fn_80253EB4(a, b, 2, 0xe8d); break;
                case 1: fn_80253EB4(a, b, 2, 0xe90); break;
            }
            break;
    }
}

void fn_800D1E50(s16 a, Unk8025402C *b) {
    int type;
    int sel;
    int idx;
    Unk80058EA0_1FC *p;
    Unk80058EA0_1FC *q;
    fn_80253E8C(a, b, 3, &type);
    switch (type) {
        case 0x18:
        case 0x1a: fn_80253EB4(a, b, 1, 0); break;
        case 0x1e:
            if (lbl_8063EEEE & 0x8) {
                return;
            }
            fn_80253EB4(a, b, 1, 0);
            break;
        case 0x1f:
            if (lbl_8063EEEE & 0x10) {
                return;
            }
            fn_80253EB4(a, b, 1, 0);
            break;
        case 0x21:
            if (lbl_8063EEEE & 0x20) {
                return;
            }
            fn_80253EB4(a, b, 1, 0);
            break;
        case 0x22:
            if (lbl_8063EEEE & 0x40) {
                return;
            }
            fn_80253EB4(a, b, 1, 0);
            break;
        case 0x24:
            if (lbl_8063EEEE & 0x80) {
                return;
            }
            fn_80253EB4(a, b, 1, 0);
            break;
        case 0x26:
            if (lbl_8063EEEE & 0x100) {
                return;
            }
            fn_80253EB4(a, b, 1, 0);
            break;
        case 0x28:
            if (lbl_8063EEEE & 0x200) {
                return;
            }
            fn_80253EB4(a, b, 1, 0);
            break;
        case 0x2a:
            if (lbl_8063EEEE & 0x400) {
                return;
            }
            fn_80253EB4(a, b, 1, 0);
            break;
        case 0x2d:
            if (lbl_8063EEEE & 0x800) {
                return;
            }
            fn_80253EB4(a, b, 1, 0);
            break;
        case 0x11:
            if (lbl_8063EEEE & 0x1000) {
                return;
            }
            fn_80253EB4(a, b, 1, 0);
            break;
        case 0x12:
            if (!(lbl_8063EEEE & 0x1000)) {
                return;
            }
            sel = fn_800BA7EC(9);
            idx = fn_800BA7EC(0);
            if (fn_800BA578() == 2 || fn_800BA578() == 9) {
                switch (sel) {
                    case 0xf:  idx = idx * 4 + 1; break;
                    case 0x10: idx = idx * 4 + 2; break;
                    case 0x11: idx = idx * 4 + 3; break;
                    case 0x12: idx = idx * 4 + 4; break;
                }
                sel = 0;
                switch (fn_80253DE0(fn_800BA98C(0xf))) {
                    case 6: sel = 1;
                    case 5: sel++;
                    case 4: sel++;
                    case 3: sel++;
                    case 2: sel++;
                    case 1:
                        if (fn_800E5DEC(sel, lbl_8047CE18[idx - 1]._0_7_1)->_8a_7) {
                            return;
                        }
                }
                fn_8015C308(0x17, reinterpret_cast<const void *>(idx));
                fn_8015C308(0x18, reinterpret_cast<const void *>(fn_800BA7EC(1)));
                fn_80253EB4(a, b, 2, 0x2dd0);
            } else if (fn_800BA578() == 0xd) {
                if (fn_800BA5CC() < 0xa || fn_800BA5CC() == 0x16 || fn_800BA5CC() >= 0x18) {
                    fn_8015C308(0x17, reinterpret_cast<const void *>(fn_800BA7EC(0x12) + 1));
                    fn_8015C308(0x18, reinterpret_cast<const void *>(((u32)fn_800BA7EC(0x13) + 3) / 4));
                    fn_80253EB4(a, b, 2, 0x2ce8);
                } else {
                    sel = fn_800BA7EC(0xe);
                    idx = fn_800BA7EC(0x12) * 4;
                    fn_8015C308(0x17, reinterpret_cast<const void *>(idx + sel + 1));
                    fn_8015C308(0x18, reinterpret_cast<const void *>(fn_800BA7EC(0x13)));
                    fn_80253EB4(a, b, 2, 0x2dd0);
                }
            } else {
                fn_8015C308(0x17, reinterpret_cast<const void *>(idx + 1));
                fn_8015C308(0x18, reinterpret_cast<const void *>(((u32)fn_800BA7EC(1) + 3) / 4));
                fn_80253EB4(a, b, 2, 0x2ce8);
            }
            break;
    }
    if (fn_800BA578() != 2) {
        return;
    }
    if (!(lbl_8063EEEE & 0x1000)) {
        return;
    }
    sel = fn_800BA7EC(9);
    idx = fn_800BA7EC(0);
    switch (sel) {
        case 0xf:  idx = idx * 4 + 1; break;
        case 0x10: idx = idx * 4 + 2; break;
        case 0x11: idx = idx * 4 + 3; break;
        case 0x12: idx = idx * 4 + 4; break;
    }
    sel = 0;
    switch (fn_80253DE0(fn_800BA98C(0xf))) {
        case 6: sel = 1;
        case 5: sel++;
        case 4: sel++;
        case 3: sel++;
        case 2: sel++;
        case 1:
            q = fn_800E5DEC(sel, lbl_8047CE18[idx - 1]._0_7_1);
            if (!q->_8a_7) {
                return;
            }
            break;
        default: return;
    }
    p = q;
    fn_800D1E50_sub(a, b, type, p);
}

static inline void SetX4XC(Unk8025402C *b, f32 x, f32 y) {
    b->_24[1] = x;
    b->_24[3] = y;
}

void fn_800D2508(s16 a, Unk8025402C *b) {
    u8 slot;
    u8 base;
    base = fn_800BA7EC(0) * 4;
    slot = fn_800BA7EC(2);
    s8 idx;
    int type;
    MsgObj *tmp;
    MsgObj *o;
    u16 *buf;
    if (fn_800BA578() == 0xd && fn_800BA5CC() != 0x14) {
        return;
    }
    fn_80253E8C(a, b, 3, &type);
    if ((fn_800BA578() == 2 && fn_800BA5CC() != 8) || (fn_800BA578() == 0xd && fn_800BA5CC() == 0x14) ||
        fn_800BA578() == 9 || fn_800BA578() == 3) {
        if (a == fn_800BA98C(0xf)) {
            slot = 0;
            idx = 3 - (0x12 - fn_800BA7EC(9));
        } else if (a == fn_800BA98C(0x10)) {
            slot = 1;
            idx = 4 - (0x12 - fn_800BA7EC(9));
        } else if (a == fn_800BA98C(0x11)) {
            slot = 2;
            idx = 2 - (0x12 - fn_800BA7EC(9));
            if (idx + base < 0) {
                idx = 0;
            }
        }
    } else {
        if (a == fn_800BA98C(0xf)) {
            idx = 0;
            slot = 0;
        } else if (a == fn_800BA98C(0x10)) {
            idx = 1;
            slot = 1;
        } else if (a == fn_800BA98C(0x11)) {
            idx = 2;
            slot = 2;
        } else if (a == fn_800BA98C(0x12)) {
            idx = 3;
            slot = 3;
        } else if (a == fn_800BA98C(0x13)) {
            int hi = slot & 0x80;
            slot = 4;
            if (hi) {
                idx = 4;
            } else if (base != 0) {
                idx = -4;
            }
        } else if (a == fn_800BA98C(0x14)) {
            int hi = slot & 0x80;
            slot = 5;
            if (hi) {
                idx = 5;
            } else if (base != 0) {
                idx = -3;
            }
        } else if (a == fn_800BA98C(0x15)) {
            int hi = slot & 0x80;
            slot = 6;
            if (hi) {
                idx = 6;
            } else if (base != 0) {
                idx = -2;
            }
        } else if (a == fn_800BA98C(0x16)) {
            int hi = slot & 0x80;
            slot = 7;
            if (hi) {
                idx = 7;
            } else if (base != 0) {
                idx = -1;
            }
        }
    }
    buf = lbl_8047D1D8[slot];
    idx = idx + base;
    switch (type) {
        case 2:
            fn_80253E8C(a, b, 5, &tmp);
            o = tmp;
            o->p = buf;
            fn_8015C308(0x57, fn_800E5630(0, 0, lbl_8047CE18[idx]._0_7_1));
            fn_802503D8(0x2db5, o->p);
            if (lbl_8047CE18[idx]._0_0) {
                o->x6 = 0x80;
                o->x5 = 0x80;
                o->x4 = 0x80;
            } else {
                o->x6 = 0xff;
                o->x5 = 0xff;
                o->x4 = 0xff;
            }
            o->x7 = b->_5;
            o->x9 = 5;
            fn_80253EB4(a, b, 2, -2);
            break;
        case 1: {
            b->_24[1] = 10.0f;
            b->_24[3] = 21.0f;
            fn_80253E8C(a, b, 5, &tmp);
            o = tmp;
            o->p = lbl_8047D1D8[slot + 8];
            Unk80058EA0 *q = fn_800E5AD0(lbl_8047CE18[idx]._0_7_1);
            void *pk = fn_800E5DEC(0, lbl_8047CE18[idx]._0_7_1);
            switch (q->_000._01c) {
                case 0x2b42:
                case 0x2b7e:
                case 0x2bba:
                case 0x2bf6:
                case 0x2c32:
                case 0x2c6e:
                    fn_8015C308(0x15,
                                fn_802502F4(lbl_8063CE34.speciesData.fn_80391F94(
                                    BoxPokemon_GetValue((BoxPokemon *)pk, MON_DATA_SPECIES, NULL))));
                    break;
            }
            if (q->_000._01c != 0xffff) {
                fn_802503D8(q->_000._01c, o->p);
            } else {
                fn_802503D8(reinterpret_cast<u32>(q->_000._1d0), o->p);
            }
            if (lbl_8047CE18[idx]._0_0) {
                o->x6 = 0x80;
                o->x5 = 0x80;
                o->x4 = 0x80;
            } else {
                o->x6 = 0xff;
                o->x5 = 0xff;
                o->x4 = 0xff;
            }
            o->x7 = b->_5;
            o->x9 = 5;
            fn_80253EB4(a, b, 2, -2);
            break;
        }
    }
}

void fn_800D2A1C(s16 handle, Unk8025402C *element) {}

void fn_800D2A20(s16 a, Unk8025402C *b) {
    u32 type;
    MsgObj *tmp;
    MsgObj *o;
    fn_80253E8C(a, b, 3, &type);
    switch (type) {
        case 8:
            fn_80253E8C(a, b, 5, &tmp);
            o = tmp;
            o->p = lbl_8047D1D8[0];
            if (fn_800BA578() == 3) {
                fn_802503D8(0x2d38, o->p);
            } else {
                fn_802503D8(0x2d36, o->p);
            }
            o->x6 = 0xff;
            o->x5 = 0xff;
            o->x4 = 0xff;
            o->x7 = b->_5;
            o->x9 = 0x84;
            fn_80253EB4(a, b, 2, -2);
            break;
        case 10:
            fn_80253E8C(a, b, 5, &tmp);
            o = tmp;
            o->p = lbl_8047D1D8[1];
            if (fn_800BA578() == 3) {
                fn_802503D8(0x2d39, o->p);
            } else {
                fn_802503D8(0x2d37, o->p);
            }
            o->x6 = 0xff;
            o->x5 = 0xff;
            o->x4 = 0xff;
            o->x7 = b->_5;
            o->x9 = 0x84;
            fn_80253EB4(a, b, 2, -2);
            break;
        case 3:
            if (fn_800BA578() == 3) {
                fn_80253EB4(a, b, 2, 0x2d30);
            } else {
                fn_80253EB4(a, b, 2, 0x2d31);
            }
            break;
        case 5:
            fn_800BA578();
            fn_80253EB4(a, b, 2, 0x2d2f);
            break;
    }
}

#define GET_TEAM_IDX(i)                                                                                                \
    i = fn_800BA7EC(0) * 4;                                                                                            \
    switch (fn_800BA7EC(9)) {                                                                                          \
        case 0xf:  break;                                                                                              \
        case 0x10: i += 1; break;                                                                                      \
        case 0x11: i += 2; break;                                                                                      \
        case 0x12: i += 3; break;                                                                                      \
    }
#define DRAW(id, col) fn_80250134(id, t.r.v[0], t.r.v[4], t.r.v[1] - t.r.v[0], t.r.v[6] - t.r.v[4], col)
#define DRAW2(id, col) fn_802501AC(id, 1, t.r.v[0], t.r.v[4], t.r.v[1] - t.r.v[0], t.r.v[6] - t.r.v[4], col)
#define WHITE (0xFFFFFF00 | b->_0c._5)
#define GRAY (0x40404000 | b->_0c._5)
#define DIM()                                                                                                          \
    b->_0c._4 = 0x80;                                                                                                  \
    b->_0c._3 = 0x80;                                                                                                  \
    b->_0c._2 = 0x80
#define SETC()                                                                                                         \
    t.c.v[1] = 0.0f;                                                                                                   \
    t.c.v[0] = 0.0f;                                                                                                   \
    t.c.v[3] = 0.0f;                                                                                                   \
    t.c.v[6] = 0.0f;                                                                                                   \
    t.c.v[5] = 1.0f;                                                                                                   \
    t.c.v[2] = 1.0f;                                                                                                   \
    t.c.v[7] = 1.0f;                                                                                                   \
    t.c.v[4] = 1.0f
void fn_800D2BF4(s16 a, Unk802540F8 *b) {
    int sel;
    Unk80058EA0_1FC *p;
    int k;
    int hl = 0;
    int ok = 1;
    u8 idx;
    u32 col;
    int n;
    struct {
        int type;
        Rect8 c;
        Rect8 r;
    } t;
    fn_80253EDC(a, b, 3, &t.type);
    if (fn_800BA578() == 2) {
        switch (fn_800E63D0()) {
            case 0:
                GET_TEAM_IDX(idx);
                if (fn_800F78A4(0) || fn_800F78A4(1)) {
                    ok = 0;
                } else {
                    u8 i;
                    for (i = 0; i < 6; i++) {
                        if (fn_800E5DEC(i, lbl_8047CE18[idx]._0_7_1)->_8a_7) {
                            ok = 0;
                            break;
                        }
                    }
                }
                break;
        }
    }
    switch (t.type) {
        case 0x1c:
            if (!(lbl_8063EEEE & 1)) {
                b->_0c._4 = 0x40;
                b->_0c._3 = 0x40;
                b->_0c._2 = 0x40;
                b->_0c._5 = 0.76f * b->_0c._5;
            }
            if (fn_800BA7EC(0x15) && fn_800BA578() == 0) {
                fn_80253F04(a, b, 2, 0);
                break;
            }
            fn_80253EDC(a, b, 6, &t.r);
            if (fn_800BA578() != 1) {
                fn_80059A3C(2, &t.r);
            }
            break;
        case 0x1d:
            if (!(lbl_8063EEEE & 2)) {
                b->_0c._4 = 0x40;
                b->_0c._3 = 0x40;
                b->_0c._2 = 0x40;
                b->_0c._5 = 0.76f * b->_0c._5;
            }
            if (fn_800BA7EC(0x15) && fn_800BA578() == 0) {
                fn_80253F04(a, b, 2, 0);
                break;
            }
            fn_80253EDC(a, b, 6, &t.r);
            if (fn_800BA578() != 1) {
                fn_80059A3C(3, &t.r);
            }
            break;
        case 0x1e:
            if (!(lbl_8063EEEE & 8)) {
                return;
            }
            fn_80253EDC(a, b, 6, &t.r);
            fn_80059A3C(4, &t.r);
            break;
        case 0x1f:
            if (!(lbl_8063EEEE & 0x10)) {
                return;
            }
            fn_80253EDC(a, b, 6, &t.r);
            fn_80059A3C(5, &t.r);
            GET_TEAM_IDX(idx);
            if (fn_800BA578() != 1 && fn_800E63D0()) {
                SETC();
                fn_80253F04(a, b, 2, fn_8005AC60(0x3f4, 0x27570C00));
                fn_80253F04(a, b, 1, &t.c);
            }
            if ((!ok && !fn_800BA7EC(0x15)) || lbl_8047CE18[idx]._0_0) {
                DIM();
            }
            break;
        case 0x21:
            if (!(lbl_8063EEEE & 0x20)) {
                return;
            }
            fn_80253EDC(a, b, 6, &t.r);
            fn_80059A3C(6, &t.r);
            break;
        case 0x22:
            if (!(lbl_8063EEEE & 0x40)) {
                return;
            }
            GET_TEAM_IDX(idx);
            if (fn_800E5224(2, lbl_8047CE18[idx]._0_7_1)) {
                DIM();
            }
            fn_80253EDC(a, b, 6, &t.r);
            fn_80059A3C(7, &t.r);
            break;
        case 0x24:
            if (!(lbl_8063EEEE & 0x80)) {
                return;
            }
            fn_80253EDC(a, b, 6, &t.r);
            fn_80059A3C(8, &t.r);
            break;
        case 0x26:
            if (!(lbl_8063EEEE & 0x100)) {
                return;
            }
            GET_TEAM_IDX(idx);
            if (fn_800E5224(2, lbl_8047CE18[idx]._0_7_1)) {
                DIM();
            }
            fn_80253EDC(a, b, 6, &t.r);
            fn_80059A3C(9, &t.r);
            break;
        case 0x28:
            if (!(lbl_8063EEEE & 0x200)) {
                return;
            }
            fn_80253EDC(a, b, 6, &t.r);
            fn_80059A3C(0xa, &t.r);
            SETC();
            fn_80253F04(a, b, 2, fn_8005AC60(0x3f4, 0x27560C00));
            fn_80253F04(a, b, 1, &t.c);
            if (lbl_8047CE18[fn_800BA7EC(0xe) + fn_800BA7EC(0x12) * 4]._0_0) {
                DIM();
            }
            break;
        case 0x29:
            if (!(lbl_8063EEEE & 0x200)) {
                return;
            }
            fn_80253EDC(a, b, 6, &t.r);
            col = WHITE;
            if (fn_800BA578() == 0xd) {
                if ((u32)fn_800BA7EC(0x11) == 1) {
                    DRAW(0x2d06, col);
                } else {
                    if (lbl_8047CE18[fn_800BA7EC(0xe) + fn_800BA7EC(0x12) * 4]._0_0) {
                        col = GRAY;
                    }
                    DRAW(0x2d52, col);
                }
            } else if (fn_800BA7EC(0x15)) {
                DRAW(0x46b4, col);
            } else {
                DRAW(0x2dd0, col);
            }
            break;
        case 0x2a:
            if (!(lbl_8063EEEE & 0x400)) {
                return;
            }
            fn_80253EDC(a, b, 6, &t.r);
            fn_80059A3C(0xb, &t.r);
            if (fn_800BA7EC(0x11) == 0) {
                if (fn_800BA7EC(3) == 0) {
                    DIM();
                }
            } else {
                if (fn_800BA7EC(1) == 0) {
                    DIM();
                }
            }
            break;
        case 0x2d:
            if (!(lbl_8063EEEE & 0x800)) {
                return;
            }
            fn_80253EDC(a, b, 6, &t.r);
            fn_80059A3C(0xc, &t.r);
            break;
        case 0x2c:
            if (!(lbl_8063EEEE & 0x400)) {
                break;
            }
            SETC();
            fn_80253F04(a,
                        b,
                        2,
                        (u32)fn_800BA7EC(0x11) == 1 ? fn_8005AC60(0x3f4, 0x0BC00C00) : fn_8005AC60(0x3f4, 0x0BBF0C00));
            fn_80253F04(a, b, 1, &t.c);
            if (fn_800BA7EC(0x11) == 0) {
                if (fn_800BA7EC(3) == 0) {
                    DIM();
                }
            } else {
                if (fn_800BA7EC(1) == 0) {
                    DIM();
                }
            }
            break;
        case 0x20:
            if (!(lbl_8063EEEE & 0x10)) {
                return;
            }
            fn_80253EDC(a, b, 6, &t.r);
            if (fn_800BA578() == 1) {
                DRAW(0x2d09, WHITE);
                break;
            }
            switch (fn_800E63D0()) {
                case 0:
                    if (ok) {
                        DRAW(0x2d07, WHITE);
                    } else {
                        DRAW(0x2d07, GRAY);
                    }
                    break;
                default:
                    if (fn_800E63E4(0)) {
                        DRAW(0x5162, WHITE);
                    } else if (fn_800E63E4(1)) {
                        GET_TEAM_IDX(idx);
                        if (lbl_8047CE18[idx]._0_0) {
                            DRAW(0x46b6, GRAY);
                        } else {
                            DRAW(0x2d17, WHITE);
                        }
                    } else {
                        GET_TEAM_IDX(idx);
                        if (lbl_8047CE18[idx]._0_0) {
                            DRAW(0x2d08, GRAY);
                        } else {
                            DRAW(0x2d08, WHITE);
                        }
                    }
                    break;
            }
            break;
        case 0x2b:
            if (!(lbl_8063EEEE & 0x400)) {
                break;
            }
            fn_80253EDC(a, b, 6, &t.r);
            col = WHITE;
            if ((u32)fn_800BA7EC(0x11) == 1) {
                if (fn_800BA7EC(1) == 0) {
                    col = GRAY;
                }
                DRAW2(fn_802502F4(0x2cea), col);
            } else {
                if (fn_800BA7EC(3) == 0) {
                    col = GRAY;
                }
                DRAW2(fn_802502F4(0x2ce9), col);
            }
            break;
        case 0x2e:
            if (!(lbl_8063EEEE & 0x800)) {
                break;
            }
            fn_80253EDC(a, b, 6, &t.r);
            DRAW(0x2ceb, WHITE);
            break;
        case 0x23:
            if (!(lbl_8063EEEE & 0x40)) {
                break;
            }
            fn_80253EDC(a, b, 6, &t.r);
            GET_TEAM_IDX(idx);
            if (fn_800E5224(2, lbl_8047CE18[idx]._0_7_1)) {
                DRAW(0x2d0a, GRAY);
            } else {
                DRAW(0x2d0a, WHITE);
            }
            break;
        case 0x25:
            if (!(lbl_8063EEEE & 0x80)) {
                break;
            }
            fn_80253EDC(a, b, 6, &t.r);
            DRAW(0x2d0b, WHITE);
            break;
        case 0x27:
            if (!(lbl_8063EEEE & 0x100)) {
                break;
            }
            fn_80253EDC(a, b, 6, &t.r);
            GET_TEAM_IDX(idx);
            if (fn_800E5224(2, lbl_8047CE18[idx]._0_7_1)) {
                DRAW(0x2d0c, GRAY);
            } else {
                DRAW(0x2d0c, WHITE);
            }
            break;
    }
    if (fn_800BA578() != 2) {
        return;
    }
    if (!(lbl_8063EEEE & 0x1000)) {
        return;
    }
    {
        sel = fn_800BA7EC(9);
        k = fn_800BA7EC(0);
        switch (sel) {
            case 0xf:  k = k * 4 + 1; break;
            case 0x10: k = k * 4 + 2; break;
            case 0x11: k = k * 4 + 3; break;
            case 0x12: k = k * 4 + 4; break;
        }
        n = 0;
        switch (fn_80253DE0(fn_800BA98C(0xf))) {
            case 6: n = 1;
            case 5: n++;
            case 4: n++;
            case 3: n++;
            case 2: n++;
            case 1:
                p = fn_800E5DEC(n, lbl_8047CE18[k - 1]._0_7_1);
                if (!p->_8a_7) {
                    return;
                }
                break;
            default: return;
        }
        if ((u8)n == (u32)fn_800BA7EC(0xc) && k - 1 == (u32)fn_800BA7EC(0xb) && fn_800BA7EC(0xa) != 0) {
            hl = 1;
        }
    }
    switch (t.type) {
        case 0x15:
            fn_8015C308(0x54, fn_8005697C(p->boxMon()));
            fn_80253EDC(a, b, 6, &t.r);
            DRAW(0x2db0, hl ? (0x00EEFF00 | b->_0c._5) : WHITE);
            break;
        case 0x16: break;
        case 0x17:
            fn_80253EDC(a, b, 6, &t.r);
            fn_8015C308(0x1b, reinterpret_cast<const void *>(BoxPokemon_GetValue(p->boxMon(), MON_DATA_LEVEL, NULL)));
            DRAW(0xea0, hl ? (0x00EEFF00 | b->_0c._5) : WHITE);
            break;
    }
}
#undef DRAW
#undef GET_TEAM_IDX
#undef DRAW2
#undef WHITE
#undef GRAY
#undef DIM
#undef SETC

// TODO Does what GSrender::setEfbUpdate does.
void fn_800D642C(GSrender *render, bool colorEnable, bool alphaEnable, bool zEnable) {
    if (colorEnable) {
        render->getState()->mCurr.mColorUpdateEnable = GX_TRUE;
    } else {
        render->getState()->mCurr.mColorUpdateEnable = GX_FALSE;
    }
    if (alphaEnable) {
        render->getState()->mCurr.mAlphaUpdateEnable = GX_TRUE;
    } else {
        render->getState()->mCurr.mAlphaUpdateEnable = GX_FALSE;
    }
    if (zEnable) {
        render->getState()->mCurr.mZUpdateEnable = GX_TRUE;
    } else {
        render->getState()->mCurr.mZUpdateEnable = GX_FALSE;
    }
    render->getState()->_64 |= (1 << 2);
    render->getState()->_0 |= (1 << 6);
}

f32 fn_800D64BC(s16 v) {
    return __OSs16tof32(&v);
}

f32 fn_800D64D0(u16 v) {
    return __OSu16tof32(&v);
}

u16 fn_800D64E4(f32 v) {
    return __OSf32tou16(v);
}

void fn_800D64F8(u8 *p, u8 a, u8 b, u8 c, u8 d) {
    p[0] = a;
    p[1] = b;
    p[2] = c;
    p[3] = d;
}

extern "C" void fn_800D650C(Float8 *d, const Float8 *s) {
    d->a = s->a;
    d->b = s->b;
    d->c = s->c;
    d->d = s->d;
    d->e = s->e;
    d->f = s->f;
    d->g = s->g;
    d->h = s->h;
}

void fn_800D6550(s16 a, Unk802540F8 *b) {
    int k = 0;
    int type;
    u16 str[4];
    Rect8 c;
    Rect8 r;
    void *res;
    u8 id;
    switch (fn_800BA7EC(9)) {
        case 0xf:  break;
        case 0x10: k = 1; break;
        case 0x11: k = 2; break;
        case 0x12: k = 3; break;
    }
    id = lbl_8047CE18[k + fn_800BA7EC(0) * 4]._0_7_1;
    fn_80253EDC(a, b, 3, &type);
    switch (type) {
        case 1:
            c.v[6] = lbl_80641038;
            c.v[0] = lbl_80641038;
            c.v[4] = lbl_8064105C;
            c.v[2] = lbl_8064105C;
            c.v[3] = lbl_8064105C;
            c.v[1] = lbl_8064105C;
            c.v[7] = lbl_80641038;
            c.v[5] = lbl_80641038;
            switch (fn_800E5224(2, id)) {
                case 0:
                case 1: res = fn_8005AC60(0x3f4, 0x27BE0C00); break;
                case 2:
                case 3: res = fn_8005AC60(0x3f4, 0x27BD0C00); break;
            }
            fn_80253F04(a, b, 2, res);
            fn_80253F04(a, b, 1, &c);
            break;
        case 2:
            fn_80253EDC(a, b, 6, &r);
            fn_802501AC(fn_802502F4(0x2d3a), 2, r.v[0], r.v[4], r.v[1] - r.v[0], r.v[6] - r.v[4], b->_0c._5);
            break;
        case 4:
            fn_80253EDC(a, b, 6, &r);
            fn_802501AC(fn_802502F4(0x2d3b), 2, r.v[0], r.v[4], r.v[1] - r.v[0], r.v[6] - r.v[4], b->_0c._5);
            break;
        case 9:
            fn_80253EDC(a, b, 6, &r);
            fn_802501AC(fn_802502F4(0x2d3d), 2, r.v[0], r.v[4], r.v[1] - r.v[0], r.v[6] - r.v[4], b->_0c._5);
            break;
        case 7:
            fn_80253EDC(a, b, 6, &r);
            fn_802501AC(fn_802502F4(0x2d3c), 2, r.v[0], r.v[4], r.v[1] - r.v[0], r.v[6] - r.v[4], b->_0c._5);
            break;
        case 12:
            fn_80253EDC(a, b, 6, &r);
            fn_802501AC(fn_802502F4(0x2d3e), 2, r.v[0], r.v[4], r.v[1] - r.v[0], r.v[6] - r.v[4], b->_0c._5);
            break;
        case 3:
            fn_80253EDC(a, b, 6, &r);
            fn_802501AC(fn_800E5630(9, 0, id), 1, r.v[0], r.v[4], r.v[1] - r.v[0], r.v[6] - r.v[4], b->_0c._5);
            break;
        case 5: {
            const u16 *p = fn_800E5630(0xa, 0, id);
            const u16 *q = fn_800E5630(0xb, 0, id);
            u16 n;
            int x, y;
            fn_80253EDC(a, b, 6, &r);
            x = r.v[0];
            y = r.v[4];
            if (p[0] == 0x3f || p[0] == 0xff1f) {
                fn_80250134(0x552c, x, y, 0, 0, b->_0c._5);
                break;
            }
            if (p[0] < 0xff10) {
                if (p[1] != 0) {
                    n = (p[0] - 0x30) * 10 + p[1] - 0x30;
                } else {
                    n = p[0] - 0x30;
                }
            } else {
                if (p[1] != 0) {
                    n = (p[0] - 0xff10) * 10 + (p[1] - 0xff10);
                } else {
                    n = p[0] - 0xff10;
                }
            }
            str[3] = 0;
            str[2] = 0;
            str[1] = 0;
            if (q[0] < 0xff10) {
                str[0] = q[0];
                str[1] = q[1];
            } else {
                str[0] = q[0] - 0xfee0;
                if (q[1] != 0) {
                    str[1] = q[1] - 0xfee0;
                }
            }
            fn_8015C308(0xf, str);
            fn_80250134(0x3f9, x, y, 0, 0, b->_0c._5);
            x += (u16)fn_80250398(0x3f9, 1, 0);
            x += fn_80058BFC(x, y, b->_0c._5);
            fn_80250134(fn_80058BCC(n), x, y, 0, 0, b->_0c._5);
            break;
        }
        case 8:
            fn_80253EDC(a, b, 6, &r);
            fn_8015C308(0x17, reinterpret_cast<const void *>(fn_800E5AD0(id)->_548._a0));
            fn_80250134(0x2d42, r.v[0], r.v[4], r.v[1] - r.v[0], r.v[6] - r.v[4], b->_0c._5);
            break;
        case 10:
            fn_80253EDC(a, b, 6, &r);
            fn_802501AC(fn_800E5630(0xc, 0, id), 2, r.v[0], r.v[4], r.v[1] - r.v[0], r.v[6] - r.v[4], b->_0c._5);
            break;
        case 11:
            fn_80253EDC(a, b, 6, &r);
            fn_802501AC(fn_800E5630(0xd, 0, id), 2, r.v[0], r.v[4], r.v[1] - r.v[0], r.v[6] - r.v[4], b->_0c._5);
            break;
        case 13:
            fn_80253EDC(a, b, 6, &r);
            fn_802501AC(fn_800E5630(0xe, 0, id), 2, r.v[0], r.v[4], r.v[1] - r.v[0], r.v[6] - r.v[4], b->_0c._5);
            break;
    }
}

void fn_800D6DA8(s16 a, Unk802540F8 *b) {
    int type;
    s8 x, y, z;
    fn_80253EDC(a, b, 3, &type);
    if (fn_800BA578() == 13) {
        x = fn_800BA7EC(0x12) + 1;
        y = ((u32)fn_800BA7EC(0x13) + 3) / 4;
        z = fn_800BA7EC(0x13);
    } else {
        x = fn_800BA7EC(0) + 1;
        y = ((u32)fn_800BA7EC(1) + 3) / 4;
        z = fn_800BA7EC(1);
    }
    if (x == y) {
        x = z % 4;
    } else {
        x = 0;
    }
    switch (type) {
        case 9:
            fn_80253EDC(a, b, 6, &lbl_80416AB8[1]);
            fn_80059A3C(0x14, &lbl_80416AB8[1]);
            break;
        case 10:
            fn_80253EDC(a, b, 6, &lbl_80416AB8[2]);
            if (x > 1 || x == 0) {
                fn_80059A3C(0x15, &lbl_80416AB8[2]);
            }
            break;
        case 11:
            fn_80253EDC(a, b, 6, &lbl_80416AB8[3]);
            if (x > 2 || x == 0) {
                fn_80059A3C(0x16, &lbl_80416AB8[3]);
            }
            break;
        case 12:
            fn_80253EDC(a, b, 6, &lbl_80416AB8[4]);
            if (x == 0) {
                fn_80059A3C(0x17, &lbl_80416AB8[4]);
            }
            break;
    }
}

void fn_800D6F90(s16 a, Unk802540F8 *b) {
    struct {
        int type;
        Rect8 r;
    } t;
    u32 col;
    fn_80253EDC(a, b, 3, &t.type);
    switch (t.type) {
        case 4:
            if ((fn_800BA7EC(4) & 1) && fn_80162A90(0x18) != 1) {
                b->_0c._4 = 0x80;
                b->_0c._3 = 0x80;
                b->_0c._2 = 0x80;
            }
            fn_80253EDC(a, b, 6, &t.r);
            fn_80059A3C(0xd, &t.r);
            break;
        case 6:
            if ((fn_800BA7EC(4) & 2) && fn_80162A90(0x18) != 2) {
                b->_0c._4 = 0x80;
                b->_0c._3 = 0x80;
                b->_0c._2 = 0x80;
            }
            fn_80253EDC(a, b, 6, &t.r);
            fn_80059A3C(0xe, &t.r);
            break;
        case 8:
            switch (fn_800E644C()) {
                case 0:
                case 2:
                    if (fn_80162A90(0x261) != 2) {
                        fn_80253F04(a, b, 2, 0);
                        return;
                    }
            }
            if ((fn_800BA7EC(4) & 4) && fn_80162A90(0x18) != 3) {
                b->_0c._4 = 0x80;
                b->_0c._3 = 0x80;
                b->_0c._2 = 0x80;
            }
            fn_80253EDC(a, b, 6, &t.r);
            fn_80059A3C(0xf, &t.r);
            break;
        case 5:
            fn_80253EDC(a, b, 6, &t.r);
            if ((fn_800BA7EC(4) & 1) && fn_80162A90(0x18) != 1) {
                col = 0x40404000 | b->_0c._5;
            } else {
                col = 0xFFFFFF00 | b->_0c._5;
            }
            fn_80250134(0x2cf6, t.r.v[0], t.r.v[4], t.r.v[1] - t.r.v[0], t.r.v[6] - t.r.v[4], col);
            break;
        case 7:
            fn_80253EDC(a, b, 6, &t.r);
            if ((fn_800BA7EC(4) & 2) && fn_80162A90(0x18) != 2) {
                col = 0x40404000 | b->_0c._5;
            } else {
                col = 0xFFFFFF00 | b->_0c._5;
            }
            fn_80250134(0x2cf7, t.r.v[0], t.r.v[4], t.r.v[1] - t.r.v[0], t.r.v[6] - t.r.v[4], col);
            break;
        case 9:
            switch (fn_800E644C()) {
                case 0:
                case 2:
                    if (fn_80162A90(0x261) != 2) {
                        fn_80253F04(a, b, 2, 0);
                        return;
                    }
            }
            fn_80253EDC(a, b, 6, &t.r);
            if ((fn_800BA7EC(4) & 4) && fn_80162A90(0x18) != 3) {
                col = 0x40404000 | b->_0c._5;
            } else {
                col = 0xFFFFFF00 | b->_0c._5;
            }
            fn_80250134(0x2cf8, t.r.v[0], t.r.v[4], t.r.v[1] - t.r.v[0], t.r.v[6] - t.r.v[4], col);
            break;
        case 10:
            if (fn_80162A90(0x18) != 1) {
                fn_80253F04(a, b, 2, 0);
            }
            break;
        case 11:
            if (fn_80162A90(0x18) != 2) {
                fn_80253F04(a, b, 2, 0);
            }
            break;
        case 12:
            if (fn_80162A90(0x18) != 3) {
                fn_80253F04(a, b, 2, 0);
            }
            break;
    }
}

#pragma dont_inline on
void fn_800D740C(s16 a, Unk802540F8 *b) {
    Unk8005AF78 texCoords;
    Rect8 rect;
    int type;
    fn_80253EDC(a, b, 3, &type);
    fn_80253EDC(a, b, 6, &rect);
    switch (type) {
        case 0:
            fn_800D650C(&lbl_80416B58, (Float8 *)&rect);
            if (lbl_806410C4 == rect.v[0] && lbl_806410C4 == rect.v[4]) {
                fn_80253F04(a, b, 2, 0);
            } else {
                u8 x = lbl_8047CE18[fn_800BA7EC(0xb)]._0_7_1;
                BoxPokemon *r = (BoxPokemon *)fn_800E5DEC(fn_800BA7EC(0xc), x);
                fn_80253F04(a, b, 2, fn_8005CB24(r, 0, &texCoords));
                fn_80253F04(a, b, 1, &texCoords);
            }
            break;
        case 1:
            if (rect.v[0] <= lbl_806410C4 && rect.v[4] <= lbl_806410C4) {
                fn_80253F04(a, b, 2, 0);
            }
            break;
    }
}
#pragma dont_inline reset

void fn_800D755C(s16 a, Unk802540F8 *b) {
    int type;
    Rect6 buf;
    fn_80253EDC(a, b, 3, &type);
    switch (type) {
        case 1:
            fn_80253EDC(a, b, 6, &buf);
            fn_80059A3C(1, &buf);
            break;
        case 2:
            fn_80253EDC(a, b, 6, &buf);
            fn_80059A3C(2, &buf);
            break;
    }
}

void *fn_800D75FC(void *self, u32 *idx, int dir) {
    u32 i = *idx;
    BoxPokemon *r;
    u8 k = fn_800BA7EC(0) * 4 + (3 - (0x12 - fn_800BA7EC(9)));
    if (dir) {
        do {
            if (i == 0) {
                i = 6;
            }
            i--;
            r = fn_800E5DEC(i, lbl_8047CE18[k]._0_7_1)->boxMon();
        } while (!fn_80056BD4(r) || fn_80056E2C(r));
        *idx = i;
        return r;
    } else {
        do {
            i++;
            if (i == 6) {
                i = 0;
            }
            r = fn_800E5DEC(i, lbl_8047CE18[k]._0_7_1)->boxMon();
        } while (!fn_80056BD4(r) || fn_80056E2C(r));
        *idx = i;
        return r;
    }
}

void fn_800D7704(void) {
    u8 n;
    u8 count;
    u8 t;
    u8 need;
    u16 flags;
    u16 species[6];
    u16 item[6];
    u8 lv[6];
    Unk8011C974 *r;
    int ok;
    Unk80058EA0_1FC *p;
    u8 i;
    u8 minLv;
    u8 maxLv;
    r = fn_8011C974();
    if (r->_000c == 0 && r->_0010 == 0x3f0) {
        return;
    }
    flags = 0;
    n = fn_800BA7EC(1);
    for (t = 0; t < n; t++) {
        maxLv = 0;
        minLv = 100;
        ok = 1;
        need = 0;
        count = 0;
        for (i = 0; i < 6; i++) {
            p = fn_800E5DEC(i, lbl_8047CE18[t]._0_7_1);
            species[i] = 0;
            item[i] = 0;
            lv[i] = 0;
            if (p->_8a_7 && fn_80056BD4(p->boxMon()) && !fn_80056E2C(p->boxMon())) {
                u8 l = BoxPokemon_GetValue(p->boxMon(), MON_DATA_LEVEL, NULL);
                lv[i] = l;
                if (l > maxLv) {
                    maxLv = l;
                }
                if (l < minLv) {
                    minLv = l;
                }
                need += l;
                count++;
                if (!lbl_8063CE34._04.fn_80390988(BoxPokemon_GetValue(p->boxMon(), MON_DATA_SPECIES, NULL))) {
                    ok = 0;
                }
                species[i] = BoxPokemon_GetValue(p->boxMon(), MON_DATA_SPECIES, NULL);
                item[i] = BoxPokemon_GetValue(p->boxMon(), MON_DATA_HELD_ITEM, NULL);
            }
        }
        if (r->_000c == 0) {
            u8 m = r->_0014;
            need = r->_0019;
            if (m == 7) {
                if (maxLv > 5 || !ok) {
                    lbl_8047CE18[t]._0_0 = 1;
                    continue;
                }
            } else if (m == 0xb) {
                need = (r->_0008 == 2) ? 1 : 2;
            }
            if (m == 0xd || m == 7) {
                flags = 0x1800;
            }
        } else {
            u8 j, k;
            u32 sum;
            u8 c;
            if (r->_008a._00 > minLv) {
                lbl_8047CE18[t]._0_0 = 1;
                continue;
            }
            if (r->_008a._02 < maxLv) {
                lbl_8047CE18[t]._0_0 = 1;
                continue;
            }
            switch (r->_008a._06) {
                case 0:
                    if (r->_0008 == 2) {
                        need = 1;
                    } else {
                        need = 2;
                    }
                    break;
                case 7:
                    if (r->_0008 == 2) {
                        need = 3;
                    } else {
                        need = 4;
                    }
                    break;
                default: need = r->_008a._06; break;
            }
            for (j = 0; j < 6; j++) {
                for (k = 5; k > j; k--) {
                    if (lv[k - 1] > lv[k]) {
                        u8 tmp = lv[k - 1];
                        lv[k - 1] = lv[k];
                        lv[k] = tmp;
                    }
                }
            }
            sum = 0;
            c = 0;
            for (k = 0; k < 6; k++) {
                sum += lv[k];
                if (lv[k] != 0) {
                    c++;
                }
                if (c == need) {
                    break;
                }
            }
            if (r->_008a._04 < sum) {
                lbl_8047CE18[t]._0_0 = 1;
                continue;
            }
            if (!r->_008a._0c_0) {
                flags |= 0x800;
            }
            if (!r->_008a._0c_1) {
                flags |= 0x1000;
            }
        }
        if (flags) {
            int dupSpecies = flags & 0x800;
            int dupItem = flags & 0x1000;
            for (i = 0; i < 6; i++) {
                p = fn_800E5DEC(i, lbl_8047CE18[t]._0_7_1);
                if (p->_8a_7 && fn_80056BD4(p->boxMon()) && !fn_80056E2C(p->boxMon())) {
                    u8 j;
                    if (dupSpecies) {
                        for (j = 0; j < 6; j++) {
                            if (j != i && species[j] == BoxPokemon_GetValue(p->boxMon(), MON_DATA_SPECIES, NULL)) {
                                lbl_8047CE18[t]._0_0 = 1;
                                break;
                            }
                        }
                    }
                    if (dupItem) {
                        for (j = 0; j < 6; j++) {
                            if (j != i) {
                                u16 it = item[j];
                                if (it != 0 && it == BoxPokemon_GetValue(p->boxMon(), MON_DATA_HELD_ITEM, NULL)) {
                                    lbl_8047CE18[t]._0_0 = 1;
                                    break;
                                }
                            }
                        }
                    }
                }
            }
        }
        if (count < need || count == 0) {
            lbl_8047CE18[t]._0_0 = 1;
        }
        if (fn_800E644C() == 1 && lbl_8047CE18[t]._0_7_1 == fn_800E64BC(0)) {
            lbl_8047CE18[t]._0_0 = 1;
        }
    }
}

u32 fn_800D7BF8(u32 a, int b) {
    Unk8011C974 *f = fn_8011C974();
    int r = 0;
    if (fn_80162A90(0x261) == 2 && f->_0000_24 && fn_80162A90(0x265) != 0) {
        r = 1;
    }
    return fn_80059A6C(a, b, r, 1);
}
