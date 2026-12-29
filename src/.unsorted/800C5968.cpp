#include ".unsorted/800C5968.hpp"

#include ".unsorted/8000ADC0.hpp"
#include ".unsorted/800559D4.hpp"
#include ".unsorted/800598F8.hpp"
#include ".unsorted/8005A588.hpp"
#include ".unsorted/8005B4A4.hpp"
#include ".unsorted/800AA470.hpp"
#include ".unsorted/800B9E10.hpp"
#include ".unsorted/800D7C90.hpp"
#include ".unsorted/800E4234.hpp"
#include ".unsorted/800E96C4.hpp"
#include ".unsorted/800F8AC4.hpp"
#include ".unsorted/8011C954.hpp"
#include ".unsorted/8011C974.hpp"
#include ".unsorted/80158E50.hpp"
#include ".unsorted/8015D390.hpp"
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
#include "gs/GSthread.hpp"
#include "gs/render/GStexture.hpp"
#include "main.hpp"

#include <math.h>
#include <revolution/os/OSTime.h>
#include <revolution/sc.h>
#include <string.h>

#include "common.hpp"

/* 0x80416AB8 */ Unk802540F8_38 lbl_80416AB8[5] = {
    {150.f, 491.f, 491.f, 150.f, 134.f, 134.f, 347.f, 347.f}
};
/* 0x80416B58 */ Unk802540F8_38 lbl_80416B58 = {5.f, 5.f, 5.f, 5.f, 5.f, 5.f, 5.f, 5.f};
/* 0x8047D0D8 */ Unk802540F8_38 lbl_8047D0D8[8];
/* 0x8047D1D8 */ u16 lbl_8047D1D8[16][32];
/* 0x8047D5D8 */ Unk802540F8_38 lbl_8047D5D8;
/* 0x8063EEEE */ u16 lbl_8063EEEE;
/* 0x8063EEF0 */ u8 lbl_8063EEF0;
/* 0x8063EEF1 */ u8 lbl_8063EEF1;
/* 0x8063EEF2 */ s8 lbl_8063EEF2;
/* 0x8063EEF3 */ u8 lbl_8063EEF3;

// TODO Replace with proper imports: these are methods of GSrender.
extern "C" void fn_80234BF8(GSrender *render, f32 left, f32 top, f32 right, f32 bottom, f32 near, f32 far);
extern "C" void fn_802380BC(GSrender *render, GSvertexFormat *format);

// TODO GSvideo has no accessor for this member yet. Only the helper below reads it at its offset; it goes away once the
// class has the accessor.
template <typename T>
static inline T &engineMember(const void *object, u32 offset) {
    return *(T *)((u8 *)object + offset);
}

static inline const f64 &get_a0(const GSvideo *video) {
    return engineMember<const f64>(video, 0xA0);
}

// TODO Replace with GSrender::setEfbUpdate once it is not const in the gs header.
inline void fn_800D642C(GSrender *render, bool colorEnable, bool alphaEnable, bool zEnable) {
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

// TODO Replace with s16tof32, u16tof32 and f32tou16 once they are not static in the gs header: 800E4234 calls the
// copies of this unit, so they are weak.
inline f32 fn_800D64BC(s16 value) {
    f32 ret;
    OSs16tof32(&value, &ret);
    return ret;
}

inline f32 fn_800D64D0(u16 value) {
    f32 ret;
    OSu16tof32(&value, &ret);
    return ret;
}

inline u16 fn_800D64E4(f32 value) {
    u16 ret;
    OSf32tou16(&value, &ret);
    return ret;
}

// Links the page buttons, 2 and 3, to the teams of the page. rest is the number of teams of the last page, 0 for a full
// page.
static inline void setPageLinks(s8 rest, u16 down) {
    fn_800599C8(2, 0, static_cast<u16>(rest > 1 || rest == 0 ? 0x15 : 0x14), 3, down, 0);
    fn_800599C8(3, 0, 2, 0x14, down, 0);
}

// TODO Runs the list of teams, one state of the screen at a time. The teams are in pages of four: the buttons 0x14 to
// 0x17 are those of the page, 2 and 3 change it. Returns the button read in the state 5; the value is not set in the
// other states, and fn_800C2074 does not use it for this screen.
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
    s32 last;
    u8 index;
    s8 pages;
    s32 left;
    s32 entry;
    u8 teamId;
    s8 page;
    GStexture *firstTexture;
    GStexture *secondTexture;
    Unk80058EA0 *secondTeam;
    s32 count;
    s32 secondCount;
    Unk8011C974 *settings = fn_8011C974();
    chosen = FALSE;
    page = fn_800BA7EC(0) + 1;
    pages = (fn_800BA7EC(1) + 3) / 4;
    mode = fn_800BA7EC(2);
    // Set when the buttons 0xD and 0xE are not available.
    bool buttonsOff = settings->_0014 <= 1;
    switch (fn_800BA5CC()) {
        // Fills the list from the selected range of teams, prepares the textures of its first four and shows the page.
        case 0: {
            s8 rest;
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
            for (entry = first; entry < last; entry++) {
                if (fn_800E5224(4, entry)) {
                    // The original keeps 7 bits: the last record of the range 4, 0x80, becomes 0.
                    lbl_8047CE18[count]._0_7_1 = entry;
                    lbl_8047CE18[count]._0_0 = 0;
                    fn_800E2950(lbl_8047CE18[count]._0_7_1);
                    count++;
                } else if (fn_800E5224(5, entry)) {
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
            if (!fn_800E5224(7, 0) || buttonsOff) {
                flags |= 1;
            }
            if (!fn_800E5224(6, 0) || buttonsOff) {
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
                rest = fn_800BA7EC(1);
                rest = rest % 4;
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
        case 1: {
            s8 rest;
            if (fn_80253DD0(fn_800BA98C(0xF)) == 3) {
                fn_800598F8(0, 0);
                fn_800BA5B8(5);
                if (page == pages) {
                    rest = fn_800BA7EC(1);
                    rest = rest % 4;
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
        }
        // Reads the buttons.
        case 5: {
            s8 rest;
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
                                rest = fn_800BA7EC(1);
                                rest = rest % 4;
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
                                rest = fn_800BA7EC(1);
                                rest = rest % 4;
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
                                rest = fn_800BA7EC(1);
                                rest = rest % 4;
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
                                rest = fn_800BA7EC(1);
                                rest = rest % 4;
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
                                rest = fn_800BA7EC(1);
                                rest = rest % 4;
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
                                rest = fn_800BA7EC(1);
                                rest = rest % 4;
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
                                rest = fn_800BA7EC(1);
                                rest = rest % 4;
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
                                rest = fn_800BA7EC(1);
                                rest = rest % 4;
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
                                rest = fn_800BA7EC(1);
                                rest = rest % 4;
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
                                    rest = fn_800BA7EC(1);
                                    rest = rest % 4;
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
        case 2: {
            s8 newPage;
            s8 rest;
            if ((mode & 0xF) == 0xE) {
                newPage = page - 1;
                if (mode & 0x80) {
                    newPage = page + 1;
                }
                fn_80253DF0(fn_800BA98C(0xF), 8, TRUE);
                if (newPage == pages) {
                    rest = fn_800BA7EC(1);
                    rest = rest % 4;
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
                    if (newPage - 2 >= 0) {
                        index = (newPage - 2) * 4;
                        for (entry = index; entry < index + 4; entry++) {
                            if (fn_800BAA30(lbl_8047CE18[entry]._0_7_1) == NULL) {
                                fn_800BAAD8(lbl_8047CE18[entry]._0_7_1, 0x98, 0xE4);
                                fn_800C4E14(lbl_8047CE18[entry]._0_7_1, fn_800BAA30(lbl_8047CE18[entry]._0_7_1));
                            }
                        }
                    }
                }
                fn_800BA5B8(3);
                fn_800BA61C(0, newPage - 1);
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
        }
        // Prepares the textures of the next page and links the buttons again.
        case 3: {
            s8 rest;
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
                rest = fn_800BA7EC(1);
                rest = rest % 4;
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
                count = 0;
                secondCount = 0;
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

// TODO The screen with the list of the records. fn_800C2074 calls it once per frame, through its table, and its state
// is the number that fn_800BA5B8 sets. Returns the button of the frame, -1 when the list cannot scroll further and
// 0xFFFFFFF when a member may not be swapped. Only the states 2 and 0x16 set the button.
s32 fn_800CACF8() {
    u32 button;
    BOOL isMember;
    u32 message;
    Unk80058EA0_1FC *member;
    BOOL isEditable;
    Unk8015F6E0 *save;
    u8 scroll;
    Unk80058EA0_1FC *source;
    s8 page;
    s8 row;
    Unk80058EA0_1FC *target;
    // The number of records in the state 1, the second argument of fn_800D7BF8 in the state 2.
    s8 value;
    fn_800BA98C(0xF);
    isEditable = FALSE;
    isMember = FALSE;
    save = fn_8015F6E0();
    scroll = fn_800BA7EC(2);
    switch (fn_800BA5CC()) {
        case 0: {
            fn_800BA5B8(1);
            switch (fn_800BA598()) {
                case 5: fn_80253DF0(fn_800BA98C(4), 8, 1); fn_80253DB0(fn_800BA98C(4), 2, 0);
                case 1:
                case 4: fn_80253DF0(fn_800BA98C(0xF), 8, 1); fn_80253DB0(fn_800BA98C(0xF), 9, 0);
                case 3:
                    fn_80253DF0(fn_800BA98C(0xC), 8, 1);
                    fn_80253DB0(fn_800BA98C(0), 4, 0);
                    fn_80253DB0(fn_800BA98C(0xC), 0x18, 0);
                    break;
            }
            lbl_8063EEEE = 0x1003;
            page = fn_800BA7EC(0);
            if (page == 0 && fn_800BA7EC(9) == 0xF) {
                lbl_8063EEEE &= ~2;
            }
            row = page * 4 + 4 - (0x12 - fn_800BA7EC(9));
            if (row == (s8)fn_800BA7EC(1)) {
                lbl_8063EEEE &= ~1;
            }
            switch (fn_800E63D0()) {
                case 3: lbl_8063EEEE |= 0x10; break;
                case 0:
                    if (fn_800BA7EC(0x15) && !fn_800E5224(6, 0)) {
                        lbl_8063EEEE |= 0x200;
                        break;
                    }
                    lbl_8063EEEE |= 0x10;
                case 1: lbl_8063EEEE |= 0x28; break;
                case 2:
                    lbl_8063EEEE |= 0x30;
                    if (fn_800E63E4(1)) {
                        fn_80253DF0(fn_800BA98C(0), 8, 1);
                        fn_80253DB0(fn_800BA98C(0), 4, 0);
                    }
                    break;
            }
            switch (fn_800E63D0()) {
                case 0:
                case 1:
                case 3:
                    switch (fn_80162A90(0x18)) {
                        case 1: fn_800BA9F0(0, 0x2CE3); break;
                        case 2:
                            fn_800BA9F0(0, 0x2CE4);
                            lbl_8063EEEE &= ~8;
                            if (!fn_800BA7EC(0x15)) {
                                lbl_8063EEEE &= ~0x10;
                            }
                            break;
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
            fn_80253DF0(fn_800BA98C(fn_800BA7EC(9)), 9, 1);
            break;
        }
        case 1:
            if ((fn_800BA598() != 3 && fn_80253DD0(fn_800BA98C(0xF)) == 3) ||
                (fn_800BA598() == 3 && fn_80253DD0(fn_800BA98C(0)) == 3)) {
                fn_800598F8(0, 0);
                fn_800BA5B8(2);
                if (fn_800BA7EC(0x15)) {
                    value = fn_800E5224(6, 0);
                    if (value == 0) {
                        fn_800599C8(2, 0, 0x17, 3, 0, 0);
                        fn_800599C8(3, 0, 2, 0x15, 0xA, 0);
                        fn_800599C8(0xA, 0x18, 0, 0, 0, 0);
                        fn_800599C8(0x15, 0, 3, 0x16, 0x18, 0);
                        fn_800599C8(0x16, 0, 0x15, 0x17, 0x19, 0);
                        fn_800599C8(0x17, 0, 0x16, 2, 0x1A, 0);
                        fn_800599C8(0x18, 0x15, 3, 0x19, 0xA, 0);
                        fn_800599C8(0x19, 0x16, 0x18, 0x1A, 0xA, 0);
                        fn_800599C8(0x1A, 0x17, 0x19, 2, 0xA, 0);
                    } else if (fn_800E63D0() == 3) {
                        fn_800599C8(1, 2, 5, 0, 0, 0);
                        fn_800599C8(2, 0, 0x17, 3, 1, 0);
                        fn_800599C8(3, 0, 2, 0x15, 5, 0);
                        fn_800599C8(5, 0x18, 0, 1, 0, 0);
                        fn_800599C8(0x15, 0, 3, 0x16, 0x18, 0);
                        fn_800599C8(0x16, 0, 0x15, 0x17, 0x19, 0);
                        fn_800599C8(0x17, 0, 0x16, 2, 0x1A, 0);
                        fn_800599C8(0x18, 0x15, 3, 0x19, 5, 0);
                        fn_800599C8(0x19, 0x16, 0x18, 0x1A, 5, 0);
                        fn_800599C8(0x1A, 0x17, 0x19, 2, 5, 0);
                    } else {
                        fn_800599C8(1, 2, 6, 0, 0, 0);
                        fn_800599C8(5, 0x18, 0, 6, 0, 0);
                        fn_800599C8(6, 0x1A, 5, 1, 0, 0);
                        fn_800599C8(0x15, 0, 3, 0x16, 0x18, 0);
                        fn_800599C8(0x16, 0, 0x15, 0x17, 0x19, 0);
                        fn_800599C8(0x17, 0, 0x16, 2, 0x1A, 0);
                        fn_800599C8(0x18, 0x15, 3, 0x19, 5, 0);
                        fn_800599C8(0x19, 0x16, 0x18, 0x1A, 6, 0);
                        fn_800599C8(0x1A, 0x17, 0x19, 2, 6, 0);
                    }
                } else {
                    fn_800599C8(1, 2, 6, 0, 0, 0);
                    fn_800599C8(2, 0, 0x17, 3, 1, 0);
                    fn_800599C8(0x14, 0, 3, 0x15, 6, 0);
                    fn_800599C8(0x16, 0, 0x15, 0x17, 0x19, 0);
                    fn_800599C8(0x17, 0, 0x16, 2, 0x1A, 0);
                    fn_800599C8(0x19, 0x16, 0x18, 0x1A, 6, 0);
                    fn_800599C8(0x1A, 0x17, 0x19, 2, 6, 0);
                    switch (fn_800E63D0()) {
                        case 0:
                            if (fn_80162A90(0x18) == 2) {
                                fn_800599C8(3, 0, 2, 0x14, 6, 0);
                                fn_800599C8(6, 0x1A, 0, 1, 0, 0);
                                fn_800599C8(0x15, 0, 0x14, 0x16, 0x18, 0);
                                fn_800599C8(0x18, 0x15, 0x14, 0x19, 6, 0);
                            } else {
                                fn_800599C8(3, 0, 2, 0x14, 4, 0);
                                fn_800599C8(4, 3, 0, 5, 0, 0);
                                fn_800599C8(5, 0x18, 4, 6, 0, 0);
                                fn_800599C8(6, 0x1A, 5, 1, 0, 0);
                                fn_800599C8(0x15, 0, 0x14, 0x16, 0x18, 0);
                                fn_800599C8(0x18, 0x15, 0x14, 0x19, 5, 0);
                            }
                            break;
                        case 1:
                            fn_800599C8(3, 0, 2, 0x15, 4, 0);
                            fn_800599C8(4, 3, 0, 6, 0, 0);
                            fn_800599C8(6, 0x1A, 4, 1, 0, 0);
                            fn_800599C8(0x15, 0, 3, 0x16, 0x18, 0);
                            fn_800599C8(0x18, 0x15, 3, 0x19, 6, 0);
                            break;
                        case 2:
                            fn_800599C8(3, 0, 2, 0x15, 5, 0);
                            fn_800599C8(5, 3, 0, 6, 0, 0);
                            fn_800599C8(6, 0x1A, 5, 1, 0, 0);
                            fn_800599C8(0x15, 0, 3, 0x16, 0x18, 0);
                            fn_800599C8(0x18, 0x15, 3, 0x19, 6, 0);
                            break;
                    }
                }
            }
            break;
        case 2: {
            u8 index;
            switch (fn_800E63D0()) {
                case 3: value = 5; break;
                case 0:
                    if (fn_800BA7EC(0x15) || !fn_80162A90(0x27D)) {
                        value = 0xA;
                    } else {
                        isEditable = TRUE;
                        value = 0x15;
                    }
                    break;
                case 1: value = 0x15; break;
                case 2:
                    if (fn_800BA7EC(0x15) && !fn_800E5224(6, 0)) {
                        value = 0xA;
                    } else {
                        value = 5;
                    }
                    break;
            }
            u32 result = fn_800D7BF8(0x2D, value);
            button = (u16)result;
            if (result & 0x80000000) {
                fn_800BA61C(8, (u8)button);
                index = fn_800BA7EC(0) * 4 + (3 - (0x12 - fn_800BA7EC(9)));
                switch (button) {
                    case 0xFFFF:
                        if (fn_800BA7EC(0x15) && !fn_800E5224(6, 0)) {
                            break;
                        }
                    case 1: {
                        if (fn_800BA7EC(0xA)) {
                            fn_800BA61C(0xA, 0);
                            lbl_8063EEEE = (lbl_8063EEEE | 0x38) & ~0x1C0;
                            if (fn_80162A90(0x18) == 2) {
                                lbl_8063EEEE &= ~0x18;
                            }
                            fn_80253DF0(fn_800BA98C(9), 8, 0);
                            fn_800598F8(0, 0);
                            fn_800599C8(1, 2, 6, 0, 0, 0);
                            fn_800599C8(2, 0, 0x17, 3, 1, 0);
                            fn_800599C8(0x14, 0, 3, 0x15, 6, 0);
                            fn_800599C8(0x16, 0, 0x15, 0x17, 0x19, 0);
                            fn_800599C8(0x17, 0, 0x16, 2, 0x1A, 0);
                            fn_800599C8(0x19, 0x16, 0x18, 0x1A, 6, 0);
                            fn_800599C8(0x1A, 0x17, 0x19, 2, 6, 0);
                            if (fn_80162A90(0x18) == 2) {
                                fn_800599C8(3, 0, 2, 0x14, 6, 0);
                                fn_800599C8(6, 0x1A, 0, 1, 0, 0);
                                fn_800599C8(0x15, 0, 0x14, 0x16, 0x18, 0);
                                fn_800599C8(0x18, 0x15, 0x14, 0x19, 6, 0);
                            } else {
                                fn_800599C8(3, 0, 2, 0x14, 4, 0);
                                fn_800599C8(4, 3, 0, 5, 0, 0);
                                fn_800599C8(5, 0x18, 4, 6, 0, 0);
                                fn_800599C8(6, 0x1A, 5, 1, 0, 0);
                                fn_800599C8(0x15, 0, 0x14, 0x16, 0x18, 0);
                                fn_800599C8(0x18, 0x15, 0x14, 0x19, 5, 0);
                            }
                            if (fn_80162A90(0x18) == 1) {
                                fn_800BA9F0(0, 0x2CE3);
                            } else {
                                fn_800BA9F0(0, 0x2CE4);
                            }
                            fn_8005A4CC(1);
                            if (index == fn_800BA7EC(0xB)) {
                                fn_8005A438((u8)(fn_800BA7EC(0xC) + 0x15));
                                switch (fn_800BA7EC(0xC)) {
                                    case 0:
                                        fn_80253DB0(fn_800BA98C(0xF), 1, 0);
                                        member = fn_800E5DEC(0, lbl_8047CE18[index]._0_7_1);
                                        break;
                                    case 1:
                                        fn_80253DB0(fn_800BA98C(0xF), 2, 0);
                                        member = fn_800E5DEC(1, lbl_8047CE18[index]._0_7_1);
                                        break;
                                    case 2:
                                        fn_80253DB0(fn_800BA98C(0xF), 3, 0);
                                        member = fn_800E5DEC(2, lbl_8047CE18[index]._0_7_1);
                                        break;
                                    case 3:
                                        fn_80253DB0(fn_800BA98C(0xF), 4, 0);
                                        member = fn_800E5DEC(3, lbl_8047CE18[index]._0_7_1);
                                        break;
                                    case 4:
                                        fn_80253DB0(fn_800BA98C(0xF), 5, 0);
                                        member = fn_800E5DEC(4, lbl_8047CE18[index]._0_7_1);
                                        break;
                                    case 5:
                                        fn_80253DB0(fn_800BA98C(0xF), 6, 0);
                                        member = fn_800E5DEC(5, lbl_8047CE18[index]._0_7_1);
                                        break;
                                }
                            } else {
                                fn_8005A438(0x15);
                                fn_80253DB0(fn_800BA98C(0xF), 1, 0);
                                member = fn_800E5DEC(0, lbl_8047CE18[index]._0_7_1);
                            }
                            fn_80253DB0(fn_800BA98C(0), 2, 0);
                            fn_80253DB0(fn_800BA98C(0xC), 0x16, 0);
                            if (member->_8a_7) {
                                fn_8015C308(0x15, fn_8005697C(member->boxMon()));
                                fn_800BA9F0(1, 0x2D23);
                            } else {
                                fn_800BA9F0(1, 0x2D22);
                            }
                            break;
                        }
                        fn_8005A4CC(2);
                        fn_80253DB0(fn_800BA98C(0), 1, 0);
                        fn_80253DB0(fn_800BA98C(0xC), 0x16, 0);
                        fn_80253DF0(fn_800BA98C(0xD), 8, 1);
                        fn_80253DF0(fn_800BA98C(0xF), 8, 1);
                        fn_80253DF0(fn_800BA98C(0x10), 8, 0);
                        fn_80253DF0(fn_800BA98C(0x11), 8, 0);
                        fn_80253DF0(fn_800BA98C(0x12), 8, 0);
                        fn_80253DF0(fn_800BA98C(0xF), 9, 1);
                        fn_80253DF0(fn_800BA98C(0x10), 9, 1);
                        fn_80253DF0(fn_800BA98C(0x11), 9, 1);
                        fn_80253DF0(fn_800BA98C(0x12), 9, 1);
                        s8 rest;
                        page = fn_800BA7EC(0) + 1;
                        if (page == (s8)((fn_800BA7EC(1) + 3) / 4)) {
                            rest = fn_800BA7EC(1);
                            rest = rest % 4;
                        } else {
                            rest = 0;
                        }
                        s8 first = fn_800BA7EC(0) * 4;
                        for (row = first; row < first + 4; row++) {
                            if (row >= fn_800BA7EC(1) - 1) {
                                break;
                            }
                            if (!fn_800BAA30(lbl_8047CE18[row]._0_7_1)) {
                                fn_800BAAD8(lbl_8047CE18[row]._0_7_1, 0x98, 0xE4);
                                fn_800C4E14(lbl_8047CE18[row]._0_7_1, fn_800BAA30(lbl_8047CE18[row]._0_7_1));
                            }
                        }
                        if (fn_800BA7EC(0)) {
                            first = (fn_800BA7EC(0) - 1) * 4;
                            for (row = first; row < first + 4; row++) {
                                if (!fn_800BAA30(lbl_8047CE18[row]._0_7_1)) {
                                    fn_800BAAD8(lbl_8047CE18[row]._0_7_1, 0x98, 0xE4);
                                    fn_800C4E14(lbl_8047CE18[row]._0_7_1, fn_800BAA30(lbl_8047CE18[row]._0_7_1));
                                }
                            }
                        }
                        switch (fn_800BA7EC(9)) {
                            case 0xF:  fn_80253DB0(fn_800BA98C(0xD), 5, 0); break;
                            case 0x10: fn_80253DB0(fn_800BA98C(0xD), 7, 0); break;
                            case 0x11: fn_80253DB0(fn_800BA98C(0xD), 9, 0); break;
                            case 0x12: fn_80253DB0(fn_800BA98C(0xD), 0xB, 0); break;
                        }
                        GSthreadManager::sInstance->sleepCurrentThread();
                        fn_80253DB0(fn_800BA98C(0xF), 9, 0);
                        if (rest > 1 || rest == 0) {
                            fn_80253DB0(fn_800BA98C(0x10), 9, 0);
                            fn_80253DF0(fn_800BA98C(0x10), 8, 1);
                        }
                        if (rest > 2 || rest == 0) {
                            fn_80253DB0(fn_800BA98C(0x11), 9, 0);
                            fn_80253DF0(fn_800BA98C(0x11), 8, 1);
                        }
                        if (rest == 0) {
                            fn_80253DB0(fn_800BA98C(0x12), 9, 0);
                            fn_80253DF0(fn_800BA98C(0x12), 8, 1);
                        }
                        s16 handle = fn_800BA98C(fn_800BA7EC(9));
                        fn_80253DB0(handle, 7, 0);
                        fn_80253DF0(handle, 9, 2);
                        fn_80253DF0(handle, 8, 1);
                        fn_800BA5B8(8);
                        break;
                    }
                    case 2: {
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(0xF), 7, 0);
                        fn_80253DB0(fn_800BA98C(0xC), 0xC, 0);
                        page = fn_800BA7EC(0) + 1;
                        if (page == (s8)((fn_800BA7EC(1) + 3) / 4)) {
                            s8 count = fn_800BA7EC(1);
                            switch (fn_800BA7EC(9)) {
                                case 0xF:
                                    if (page * 4 - 2 > count) {
                                        fn_8000B170(0x222, 0, 1.0f);
                                        return -1;
                                    }
                                    break;
                                case 0x10:
                                    if (page * 4 - 1 > count) {
                                        fn_8000B170(0x222, 0, 1.0f);
                                        return -1;
                                    }
                                    break;
                                case 0x11:
                                    if (page * 4 > count) {
                                        fn_8000B170(0x222, 0, 1.0f);
                                        return -1;
                                    }
                                    break;
                                case 0x12: fn_8000B170(0x222, 0, 1.0f); return -1;
                            }
                        }
                        fn_8000B170(0x223, 0, 1.0f);
                        fn_800BA61C(2, 0x81);
                        fn_800BA5B8(3);
                        fn_80253DF0(fn_800BA98C(0x10), 8, 1);
                        fn_80253DB0(fn_800BA98C(0x10), 7, 0);
                        fn_80253DF0(fn_800BA98C(0xF), 9, 0);
                        fn_80253DF0(fn_800BA98C(0x10), 9, 0);
                        break;
                    }
                    case 3:
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(0xC), 0xB, 0);
                        fn_80253DB0(fn_800BA98C(0xF), 7, 0);
                        if ((s8)fn_800BA7EC(0) == 0) {
                            switch (fn_800BA7EC(9)) {
                                case 0xF: fn_8000B170(0x222, 0, 1.0f); return -1;
                            }
                        }
                        fn_8000B170(0x223, 0, 1.0f);
                        fn_800BA61C(2, 1);
                        fn_800BA5B8(3);
                        fn_80253DF0(fn_800BA98C(0x11), 8, 1);
                        fn_80253DB0(fn_800BA98C(0x11), 7, 0);
                        fn_80253DF0(fn_800BA98C(0xF), 9, 0);
                        fn_80253DF0(fn_800BA98C(0x11), 9, 0);
                        break;
                    case 4:
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(0xC), 0xD, 0);
                        fn_80253DB0(fn_800BA98C(0xF), 7, 0);
                        fn_800BA5B8(6);
                        fn_8005A4CC(1);
                        break;
                    case 5: {
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(0xF), 7, 0);
                        row = fn_800BA7EC(0) * 4;
                        switch (fn_800BA7EC(9)) {
                            case 0xF:  break;
                            case 0x10: row += 1; break;
                            case 0x11: row += 2; break;
                            case 0x12: row += 3; break;
                        }
                        switch (fn_800E63D0()) {
                            case 0: {
                                BOOL isEmpty = TRUE;
                                u8 i;
                                if (fn_800F78A4(0) || fn_800F78A4(1)) {
                                    isEmpty = FALSE;
                                }
                                for (i = 0; i < 6; i++) {
                                    if (fn_800E5DEC(i, lbl_8047CE18[row]._0_7_1)->_8a_7) {
                                        isEmpty = FALSE;
                                        break;
                                    }
                                }
                                if (isEmpty) {
                                    u16 mask = 0;
                                    for (i = 0; i < 6; i++) {
                                        fn_800E5DEC(i, lbl_8047CE18[row]._0_7_1);
                                    }
                                    for (u8 place = 0, filled = 0; place < 6; place++) {
                                        if (fn_80056BD4(Pokemon_GetBoxPokemon(save->_000cc[place].mon())) &&
                                            !fn_80056E2C(Pokemon_GetBoxPokemon(save->_000cc[place].mon()))) {
                                            target = fn_800E5DEC(filled, lbl_8047CE18[row]._0_7_1);
                                            target->_8a_7 = 1;
                                            target->_88 = 0;
                                            target->_89 = place;
                                            target->_00 = save->_000cc[place]._00;
                                            filled++;
                                            mask |= 1 << place;
                                            fn_800F796C(0, mask);
                                        }
                                    }
                                    fn_80253DB0(fn_800BA98C(0xC), 0xE, 0);
                                    fn_8005A4CC(1);
                                    if (fn_800F78A4(0) || fn_800F78A4(1)) {
                                        message = 0x2D13;
                                    }
                                    for (i = 0; i < 6; i++) {
                                        if (fn_800E5DEC(i, lbl_8047CE18[row]._0_7_1)->_8a_7) {
                                            message = 0x2D12;
                                            break;
                                        }
                                    }
                                    fn_800BA9F0(1, message);
                                } else {
                                    fn_8000B170(0x222, 0, 1.0f);
                                }
                                break;
                            }
                            case 1: break;
                            case 2:
                            case 3:
                                if (lbl_8047CE18[index]._0_0) {
                                    fn_8000B170(0x222, 0, 1.0f);
                                } else {
                                    fn_800BA5B8(6);
                                    fn_80253DB0(fn_800BA98C(0xC), 0xE, 0);
                                    fn_8005A4CC(1);
                                }
                                break;
                        }
                        break;
                    }
                    case 6:
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(0xC), 0xF, 0);
                        fn_80253DB0(fn_800BA98C(0xF), 7, 0);
                        fn_800BA5B8(6);
                        fn_8005A4CC(1);
                        break;
                    case 7:
                        if (fn_800E5224(2, lbl_8047CE18[index]._0_7_1)) {
                            fn_8000B170(0x222, 0, 1.0f);
                        } else {
                            fn_80253DB0(fn_800BA98C(0), 2, 0);
                            fn_80253DB0(fn_800BA98C(0xC), 0x10, 0);
                            fn_80253DB0(fn_800BA98C(0xF), 7, 0);
                            fn_800BA5B8(6);
                            fn_8005A4CC(1);
                        }
                        break;
                    case 8:
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(0xC), 0x11, 0);
                        fn_80253DB0(fn_800BA98C(0xF), 7, 0);
                        fn_800BA5B8(6);
                        fn_8005A4CC(1);
                        break;
                    case 9:
                        if (fn_800E5224(2, lbl_8047CE18[index]._0_7_1)) {
                            fn_8000B170(0x222, 0, 1.0f);
                        } else {
                            fn_80253DB0(fn_800BA98C(0), 2, 0);
                            fn_80253DB0(fn_800BA98C(0xC), 0x12, 0);
                            fn_80253DB0(fn_800BA98C(0xF), 7, 0);
                            fn_800BA5B8(0xC);
                            fn_8005A4CC(1);
                        }
                        break;
                    case 0xA:
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(0xF), 7, 0);
                        fn_80253DB0(fn_800BA98C(0xC), 0x13, 0);
                        fn_8005A4CC(1);
                        fn_800BA5B8(6);
                        break;
                    case 0x14:
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(0xC), 0x16, 0);
                        fn_80253DB0(fn_800BA98C(0xF), 7, 0);
                        fn_800BA5B8(6);
                        fn_8005A4CC(1);
                        break;
                    case 0x15:
                    case 0x16:
                    case 0x17:
                    case 0x18:
                    case 0x19:
                    case 0x1A: {
                        if (fn_800BA7EC(0x15) == 1) {
                            break;
                        }
                        Unk80058EA0_1FC *chosen = fn_800E5DEC(button - 0x15, lbl_8047CE18[index]._0_7_1);
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(0xC), 0x16, 0);
                        page = fn_800BA7EC(0);
                        switch (fn_800E63D0()) {
                            case 0: {
                                if (fn_800E5224(2, lbl_8047CE18[page]._0_7_1) > 1) {
                                    if (chosen->_8a_7) {
                                        fn_800BA5B8(6);
                                        fn_8005A4CC(1);
                                    }
                                    break;
                                }
                                if (!fn_800BA7EC(0xA)) {
                                    fn_8005A4CC(1);
                                    fn_800BA61C(0xB, index);
                                    fn_800BA61C(0xC, button - 0x15);
                                    if (chosen->_8a_7) {
                                        if (chosen->_88 != -1 || fn_800E5224(2, lbl_8047CE18[page]._0_7_1) == 1) {
                                            fn_800BA61C(0xA, 1);
                                            fn_80253DF0(fn_800BA98C(9), 8, 1);
                                            lbl_8063EEEE = (lbl_8063EEEE & ~0x38) | 0x1C0;
                                            fn_800598F8(0, 0);
                                            fn_800599C8(1, 2, 9, 0, 0, 0);
                                            fn_800599C8(2, 0, 0x17, 3, 1, 0);
                                            fn_800599C8(3, 0, 2, 0x15, 7, 0);
                                            fn_800599C8(7, 3, 0, 8, 0, 0);
                                            fn_800599C8(8, 0x18, 7, 9, 0, 0);
                                            fn_800599C8(9, 0x1A, 8, 1, 0, 0);
                                            fn_800599C8(0x15, 0, 3, 0x16, 0x18, 0);
                                            fn_800599C8(0x16, 0, 0x15, 0x17, 0x19, 0);
                                            fn_800599C8(0x17, 0, 0x16, 2, 0x1A, 0);
                                            fn_800599C8(0x18, 0x15, 3, 0x19, 8, 0);
                                            fn_800599C8(0x19, 0x16, 0x18, 0x1A, 9, 0);
                                            fn_800599C8(0x1A, 0x17, 0x19, 2, 9, 0);
                                            fn_8015C308(
                                                0x21,
                                                fn_8005697C(
                                                    fn_800E5DEC(button - 0x15, lbl_8047CE18[index]._0_7_1)->boxMon()));
                                            fn_800BA9F0(0, 0x2D1D);
                                            fn_8005A438((u8)button);
                                            fn_800BA9F0(1, 0x2D25);
                                        } else {
                                            fn_80253DB0(fn_800BA98C(0), 3, 0);
                                            fn_80253DB0(fn_800BA98C(0xC), 0x17, 0);
                                            fn_80253DB0(fn_800BA98C(0xF), 8, 0);
                                            fn_80253DB0(fn_800BA98C(4), 1, 0);
                                            fn_800BA5B8(0x14);
                                        }
                                    } else {
                                        fn_800BA5B8(0xD);
                                        fn_80253DB0(fn_800BA98C(0), 3, 0);
                                        fn_80253DB0(fn_800BA98C(0xC), 0x17, 0);
                                        fn_80253DF0(fn_800BA98C(9), 8, 0);
                                        fn_80253DB0(fn_800BA98C(0xF), 8, 0);
                                        fn_80253DB0(fn_800BA98C(4), 1, 0);
                                        fn_800598F8(0, 0);
                                    }
                                    break;
                                }
                                if (index == fn_800BA7EC(0xB) && button - 0x15 == fn_800BA7EC(0xC)) {
                                    fn_800BA61C(0xA, 0);
                                    lbl_8063EEEE = (lbl_8063EEEE | 0x38) & ~0x1C0;
                                    if (fn_80162A90(0x18) == 2) {
                                        lbl_8063EEEE &= ~0x18;
                                    }
                                    fn_80253DF0(fn_800BA98C(9), 8, 0);
                                    fn_800598F8(0, 0);
                                    fn_800599C8(1, 2, 6, 0, 0, 0);
                                    fn_800599C8(2, 0, 0x17, 3, 1, 0);
                                    fn_800599C8(0x14, 0, 3, 0x15, 6, 0);
                                    fn_800599C8(0x16, 0, 0x15, 0x17, 0x19, 0);
                                    fn_800599C8(0x17, 0, 0x16, 2, 0x1A, 0);
                                    fn_800599C8(0x19, 0x16, 0x18, 0x1A, 6, 0);
                                    fn_800599C8(0x1A, 0x17, 0x19, 2, 6, 0);
                                    if (fn_80162A90(0x18) == 2) {
                                        fn_800599C8(3, 0, 2, 0x14, 6, 0);
                                        fn_800599C8(6, 0x1A, 0, 1, 0, 0);
                                        fn_800599C8(0x15, 0, 0x14, 0x16, 0x18, 0);
                                        fn_800599C8(0x18, 0x15, 0x14, 0x19, 6, 0);
                                    } else {
                                        fn_800599C8(3, 0, 2, 0x14, 4, 0);
                                        fn_800599C8(4, 3, 0, 5, 0, 0);
                                        fn_800599C8(5, 0x18, 4, 6, 0, 0);
                                        fn_800599C8(6, 0x1A, 5, 1, 0, 0);
                                        fn_800599C8(0x15, 0, 0x14, 0x16, 0x18, 0);
                                        fn_800599C8(0x18, 0x15, 0x14, 0x19, 5, 0);
                                    }
                                    fn_8005A438((u8)button);
                                    if (fn_80162A90(0x18) == 1) {
                                        fn_800BA9F0(0, 0x2CE3);
                                    } else {
                                        fn_800BA9F0(0, 0x2CE4);
                                    }
                                    fn_8005A4CC(1);
                                    fn_800BA9F0(1, 0x2D23);
                                    break;
                                }
                                source = fn_800E5DEC(fn_800BA7EC(0xC), lbl_8047CE18[fn_800BA7EC(0xB)]._0_7_1);
                                target = fn_800E5DEC(button - 0x15, lbl_8047CE18[index]._0_7_1);
                                Unk80058EA0_1FC copy;
                                if (!target->_8a_7) {
                                    copy = *source;
                                    if (index == fn_800BA7EC(0xB)) {
                                        source->_8a_7 = 0;
                                        lbl_8063EED8->_000 =
                                            get_a0(GSrender::sInstance) / GSrender::sInstance->getRefreshRate();
                                        fn_800BA5B8(0x11);
                                        s8 slot = fn_800BA7EC(0xC);
                                        if (slot < 5) {
                                            for (; slot < 5; slot++) {
                                                source = fn_800E5DEC(slot + 1, lbl_8047CE18[fn_800BA7EC(0xB)]._0_7_1);
                                                *fn_800E5DEC(slot, lbl_8047CE18[fn_800BA7EC(0xB)]._0_7_1) = *source;
                                            }
                                            Unk80058EA0_1FC *end =
                                                fn_800E5DEC(slot, lbl_8047CE18[fn_800BA7EC(0xB)]._0_7_1);
                                            end->_8a_7 = 0;
                                        }
                                        *fn_800E5DEC(button - 0x15, lbl_8047CE18[index]._0_7_1) = copy;
                                        for (u8 i = 0; i < 6; i++) {
                                            Unk80058EA0_1FC *empty =
                                                fn_800E5DEC(i, lbl_8047CE18[fn_800BA7EC(0xB)]._0_7_1);
                                            if (!empty->_8a_7) {
                                                memset(&empty->_00, 0, sizeof(empty->_00));
                                            }
                                        }
                                        fn_800BA61C(0xC, (u8)(button - 0x15));
                                        fn_8005A438((u8)button);
                                    } else {
                                        *target = *source;
                                        source->_8a_7 = 0;
                                        lbl_8063EED8->_000 =
                                            get_a0(GSrender::sInstance) / GSrender::sInstance->getRefreshRate();
                                        s8 slot = fn_800BA7EC(0xC);
                                        if (slot < 5) {
                                            for (; slot < 5; slot++) {
                                                source = fn_800E5DEC(slot + 1, lbl_8047CE18[fn_800BA7EC(0xB)]._0_7_1);
                                                *fn_800E5DEC(slot, lbl_8047CE18[fn_800BA7EC(0xB)]._0_7_1) = *source;
                                            }
                                            Unk80058EA0_1FC *end =
                                                fn_800E5DEC(slot, lbl_8047CE18[fn_800BA7EC(0xB)]._0_7_1);
                                            end->_8a_7 = 0;
                                        }
                                        for (u8 i = 0; i < 6; i++) {
                                            Unk80058EA0_1FC *empty =
                                                fn_800E5DEC(i, lbl_8047CE18[fn_800BA7EC(0xB)]._0_7_1);
                                            if (!empty->_8a_7) {
                                                memset(&empty->_00, 0, sizeof(empty->_00));
                                            }
                                        }
                                        fn_800E2950(lbl_8047CE18[fn_800BA7EC(0xB)]._0_7_1);
                                        fn_800BA61C(0xC, (u8)(button - 0x15));
                                        fn_800BA61C(0xB, index);
                                        fn_8005A438((u8)button);
                                        if (button > 0x15 &&
                                            !fn_800E5DEC(button - 0x16, lbl_8047CE18[index]._0_7_1)->_8a_7) {
                                            fn_800BA5B8(0x11);
                                        }
                                    }
                                } else {
                                    if (target->_88 == -1 && fn_800E5224(2, lbl_8047CE18[page]._0_7_1) != 1) {
                                        fn_8000B170(0x222, 0, 1.0f);
                                        return 0xFFFFFFF;
                                    }
                                    if (index == fn_800BA7EC(0xB)) {
                                        copy = *target;
                                        *target = *source;
                                        *source = copy;
                                        fn_8005A438((u8)button);
                                    } else {
                                        copy = *target;
                                        *target = *source;
                                        *source = copy;
                                        fn_800BA5B8(0x12);
                                        lbl_8063EED8->_000 =
                                            get_a0(GSrender::sInstance) / GSrender::sInstance->getRefreshRate();
                                        fn_80253DB0(fn_800BA98C(0xF), 7, 0);
                                        fn_8005A4CC(1);
                                        if (fn_80162A90(0x18) == 1) {
                                            fn_800BA9F0(0, 0x2CE3);
                                        } else {
                                            fn_800BA9F0(0, 0x2CE4);
                                        }
                                        break;
                                    }
                                }
                                fn_8005A4CC(1);
                                fn_800598F8(0, 0);
                                fn_800599C8(1, 2, 6, 0, 0, 0);
                                fn_800599C8(2, 0, 0x17, 3, 1, 0);
                                fn_800599C8(0x14, 0, 3, 0x15, 6, 0);
                                fn_800599C8(0x16, 0, 0x15, 0x17, 0x19, 0);
                                fn_800599C8(0x17, 0, 0x16, 2, 0x1A, 0);
                                fn_800599C8(0x19, 0x16, 0x18, 0x1A, 6, 0);
                                fn_800599C8(0x1A, 0x17, 0x19, 2, 6, 0);
                                if (fn_80162A90(0x18) == 2) {
                                    fn_800599C8(3, 0, 2, 0x14, 6, 0);
                                    fn_800599C8(6, 0x1A, 0, 1, 0, 0);
                                    fn_800599C8(0x15, 0, 0x14, 0x16, 0x18, 0);
                                    fn_800599C8(0x18, 0x15, 0x14, 0x19, 6, 0);
                                } else {
                                    fn_800599C8(3, 0, 2, 0x14, 4, 0);
                                    fn_800599C8(4, 3, 0, 5, 0, 0);
                                    fn_800599C8(5, 0x18, 4, 6, 0, 0);
                                    fn_800599C8(6, 0x1A, 5, 1, 0, 0);
                                    fn_800599C8(0x15, 0, 0x14, 0x16, 0x18, 0);
                                    fn_800599C8(0x18, 0x15, 0x14, 0x19, 5, 0);
                                }
                                if (fn_80162A90(0x18) == 1) {
                                    fn_800BA9F0(0, 0x2CE3);
                                } else {
                                    fn_800BA9F0(0, 0x2CE4);
                                }
                                fn_800BA61C(0xA, 0);
                                lbl_8063EEEE = (lbl_8063EEEE | 0x38) & ~0x1C0;
                                if (fn_80162A90(0x18) == 2) {
                                    lbl_8063EEEE &= ~0x18;
                                }
                                fn_80253DF0(fn_800BA98C(9), 8, 0);
                                break;
                            }
                            default:
                                if (chosen->_8a_7) {
                                    fn_800BA5B8(6);
                                    fn_8005A4CC(1);
                                }
                                break;
                        }
                        break;
                    }
                }
            } else {
                index = fn_800BA7EC(0) * 4 + (3 - (0x12 - fn_800BA7EC(9)));
                switch (button) {
                    case 1:
                        fn_80253DB0(fn_800BA98C(0), 0, 0);
                        fn_80253DB0(fn_800BA98C(0xC), 0x16, 0);
                        fn_80253DB0(fn_800BA98C(0xF), 7, 0);
                        if (!fn_800BA7EC(0xA)) {
                            fn_800BA9F0(1, 0x2D10);
                        } else {
                            fn_800BA9F0(1, 0x2D25);
                        }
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
                    case 4:
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(0xC), 2, 0);
                        fn_80253DB0(fn_800BA98C(0xF), 7, 0);
                        switch (fn_80162A90(0x18)) {
                            case 1: fn_800BA9F0(1, 0x2D16); break;
                            case 2: break;
                            case 3:
                            case 4: fn_800BA9F0(1, 0x2D17); break;
                        }
                        break;
                    case 5: {
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(0xC), 3, 0);
                        fn_80253DB0(fn_800BA98C(0xF), 7, 0);
                        row = fn_800BA7EC(0) * 4;
                        switch (fn_800BA7EC(9)) {
                            case 0xF:  break;
                            case 0x10: row += 1; break;
                            case 0x11: row += 2; break;
                            case 0x12: row += 3; break;
                        }
                        switch (fn_800E63D0()) {
                            case 0: {
                                message = 0x2D11;
                                if (fn_800F78A4(0) || fn_800F78A4(1)) {
                                    message = 0x2D13;
                                }
                                for (u8 i = 0; i < 6; i++) {
                                    member = fn_800E5DEC(i, lbl_8047CE18[row]._0_7_1);
                                    if (member->_8a_7) {
                                        message = 0x2D12;
                                        break;
                                    }
                                }
                                fn_800BA9F0(1, message);
                                break;
                            }
                            case 2:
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
                                } else if (fn_800E63E4(1)) {
                                    fn_800BA9F0(1, 0x2D17);
                                } else if (fn_800E63E4(0)) {
                                    fn_800BA9F0(1, 0x517D);
                                } else {
                                    fn_800BA9F0(1, 0x2D19);
                                }
                                break;
                            case 1:
                            default: fn_800BA9F0(1, 0x2D19); break;
                        }
                        break;
                    }
                    case 6:
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(0xC), 4, 0);
                        fn_80253DB0(fn_800BA98C(0xF), 7, 0);
                        fn_800BA9F0(1, 0x2D15);
                        break;
                    case 7:
                        if (fn_800E5224(2, lbl_8047CE18[index]._0_7_1)) {
                            fn_800BA9F0(1, 0x51CD);
                        } else {
                            fn_800BA9F0(1, 0x2D1E);
                        }
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(0xC), 5, 0);
                        fn_80253DB0(fn_800BA98C(0xF), 7, 0);
                        break;
                    case 8:
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(0xC), 6, 0);
                        fn_80253DB0(fn_800BA98C(0xF), 7, 0);
                        member = fn_800E5DEC(fn_800BA7EC(0xC), lbl_8047CE18[fn_800BA7EC(0xB)]._0_7_1);
                        fn_8015C308(0x1D, fn_8005697C(member->boxMon()));
                        fn_800BA9F0(1, 0x2D1B);
                        break;
                    case 9:
                        if (fn_800E5224(2, lbl_8047CE18[index]._0_7_1)) {
                            fn_800BA9F0(1, 0x51CE);
                        } else {
                            fn_800BA9F0(1, 0x2D24);
                        }
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(0xC), 7, 0);
                        fn_80253DB0(fn_800BA98C(0xF), 7, 0);
                        member = fn_800E5DEC(fn_800BA7EC(0xC), lbl_8047CE18[fn_800BA7EC(0xB)]._0_7_1);
                        fn_8015C308(0x15, fn_8005697C(member->boxMon()));
                        break;
                    case 0xA:
                        fn_800BA9F0(1, 0x46B5);
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(0xC), 8, 0);
                        fn_80253DB0(fn_800BA98C(0xF), 7, 0);
                        break;
                    case 0x14:
                        fn_80253DB0(fn_800BA98C(0), 2, 0);
                        fn_80253DB0(fn_800BA98C(0xC), 0x16, 0);
                        fn_80253DB0(fn_800BA98C(0xF), 0, 0);
                        fn_800BA9F0(1, 0x2D18);
                        break;
                    case 0x15:
                        fn_80253DB0(fn_800BA98C(0xF), 1, 0);
                        isMember = TRUE;
                        member = fn_800E5DEC(0, lbl_8047CE18[index]._0_7_1);
                        break;
                    case 0x16:
                        fn_80253DB0(fn_800BA98C(0xF), 2, 0);
                        member = fn_800E5DEC(1, lbl_8047CE18[index]._0_7_1);
                        isMember = TRUE;
                        break;
                    case 0x17:
                        fn_80253DB0(fn_800BA98C(0xF), 3, 0);
                        member = fn_800E5DEC(2, lbl_8047CE18[index]._0_7_1);
                        isMember = TRUE;
                        break;
                    case 0x18:
                        fn_80253DB0(fn_800BA98C(0xF), 4, 0);
                        member = fn_800E5DEC(3, lbl_8047CE18[index]._0_7_1);
                        isMember = TRUE;
                        break;
                    case 0x19:
                        fn_80253DB0(fn_800BA98C(0xF), 5, 0);
                        member = fn_800E5DEC(4, lbl_8047CE18[index]._0_7_1);
                        isMember = TRUE;
                        break;
                    case 0x1A:
                        fn_80253DB0(fn_800BA98C(0xF), 6, 0);
                        member = fn_800E5DEC(5, lbl_8047CE18[index]._0_7_1);
                        isMember = TRUE;
                        break;
                }
                if (isMember) {
                    fn_80253DB0(fn_800BA98C(0), 2, 0);
                    fn_80253DB0(fn_800BA98C(0xC), 0x16, 0);
                    if (isEditable) {
                        if (!fn_800BA7EC(0xA)) {
                            if (member->_8a_7) {
                                fn_8015C308(0x15, fn_8005697C(member->boxMon()));
                                fn_800BA9F0(1, 0x2D23);
                            } else {
                                fn_800BA9F0(1, 0x2D22);
                            }
                        } else if (member->_8a_7) {
                            if (button - 0x15 == fn_800BA7EC(0xC) && index == fn_800BA7EC(0xB)) {
                                fn_800BA9F0(1, 0x2D25);
                            } else if (member->_88 != -1 || fn_800E5224(2, lbl_8047CE18[index]._0_7_1) == 1) {
                                fn_8015C308(0x1D, fn_8005697C(member->boxMon()));
                                fn_800BA9F0(1, 0x2D20);
                            } else {
                                fn_800BA9F0(1, 0x2D21);
                            }
                        } else {
                            fn_8015C308(
                                0x5E,
                                fn_8005697C(
                                    fn_800E5DEC(fn_800BA7EC(0xC), lbl_8047CE18[fn_800BA7EC(0xB)]._0_7_1)->boxMon()));
                            fn_800BA9F0(1, 0x2D1F);
                        }
                    } else if (fn_800E63D0() == 3 || !fn_80162A90(0x27D)) {
                        fn_800BA9F0(1, -1);
                    } else if (member->_8a_7) {
                        fn_8015C308(0x1D, fn_8005697C(member->boxMon()));
                        fn_800BA9F0(1, 0x2D1B);
                    } else {
                        fn_800BA9F0(1, -1);
                    }
                }
            }
            break;
        }
        case 0x11:
            if (get_a0(GSrender::sInstance) / GSrender::sInstance->getRefreshRate() - lbl_8063EED8->_000 >= 0.5) {
                u8 i;
                for (i = 0; i < 6; i++) {
                    target = fn_800E5DEC(i, lbl_8047CE18[fn_800BA7EC(0xB)]._0_7_1);
                    if (!target->_8a_7) {
                        source = fn_800E5DEC(fn_800BA7EC(0xC), lbl_8047CE18[fn_800BA7EC(0xB)]._0_7_1);
                        *target = *source;
                        source->_8a_7 = 0;
                        fn_800BA61C(0xC, i);
                        fn_8005A438((u8)(i + 0x15));
                        break;
                    }
                }
                for (i = 0; i < 6; i++) {
                    Unk80058EA0_1FC *empty = fn_800E5DEC(i, lbl_8047CE18[fn_800BA7EC(0xB)]._0_7_1);
                    if (!empty->_8a_7) {
                        memset(&empty->_00, 0, sizeof(empty->_00));
                    }
                }
                fn_800BA5B8(2);
                fn_800E2950(lbl_8047CE18[fn_800BA7EC(0xB)]._0_7_1);
                switch (fn_800BA7EC(0xC)) {
                    case 0: fn_80253DB0(fn_800BA98C(0xF), 1, 0); break;
                    case 1: fn_80253DB0(fn_800BA98C(0xF), 2, 0); break;
                    case 2: fn_80253DB0(fn_800BA98C(0xF), 3, 0); break;
                    case 3: fn_80253DB0(fn_800BA98C(0xF), 4, 0); break;
                    case 4: fn_80253DB0(fn_800BA98C(0xF), 5, 0); break;
                    case 5: fn_80253DB0(fn_800BA98C(0xF), 6, 0); break;
                }
            }
            break;
        case 0x12:
            if (get_a0(GSrender::sInstance) / GSrender::sInstance->getRefreshRate() - lbl_8063EED8->_000 >= 0.25) {
                fn_800BA5B8(0x13);
                lbl_8063EED8->_000 = get_a0(GSrender::sInstance) / GSrender::sInstance->getRefreshRate();
            }
            break;
        case 0x13:
            if (get_a0(GSrender::sInstance) / GSrender::sInstance->getRefreshRate() - lbl_8063EED8->_000 >= 0.25) {
                fn_800BA61C(0xA, 0);
                lbl_8063EEEE = (lbl_8063EEEE | 0x38) & ~0x1C0;
                if (fn_80162A90(0x18) == 2) {
                    lbl_8063EEEE &= ~0x18;
                }
                fn_80253DF0(fn_800BA98C(9), 8, 0);
                fn_800598F8(0, 0);
                fn_800599C8(1, 2, 6, 0, 0, 0);
                fn_800599C8(2, 0, 0x17, 3, 1, 0);
                fn_800599C8(0x14, 0, 3, 0x15, 6, 0);
                fn_800599C8(0x16, 0, 0x15, 0x17, 0x19, 0);
                fn_800599C8(0x17, 0, 0x16, 2, 0x1A, 0);
                fn_800599C8(0x19, 0x16, 0x18, 0x1A, 6, 0);
                fn_800599C8(0x1A, 0x17, 0x19, 2, 6, 0);
                if (fn_80162A90(0x18) == 2) {
                    fn_800599C8(3, 0, 2, 0x14, 6, 0);
                    fn_800599C8(6, 0x1A, 0, 1, 0, 0);
                    fn_800599C8(0x15, 0, 0x14, 0x16, 0x18, 0);
                    fn_800599C8(0x18, 0x15, 0x14, 0x19, 6, 0);
                    fn_800BA9F0(0, 0x2CE4);
                } else {
                    fn_800599C8(3, 0, 2, 0x14, 4, 0);
                    fn_800599C8(4, 3, 0, 5, 0, 0);
                    fn_800599C8(5, 0x18, 4, 6, 0, 0);
                    fn_800599C8(6, 0x1A, 5, 1, 0, 0);
                    fn_800599C8(0x15, 0, 0x14, 0x16, 0x18, 0);
                    fn_800599C8(0x18, 0x15, 0x14, 0x19, 5, 0);
                    fn_800BA9F0(0, 0x2CE3);
                }
                fn_800BA5B8(2);
                fn_800E2950(lbl_8047CE18[(u8)(fn_800BA7EC(0) * 4 + (3 - (0x12 - fn_800BA7EC(9))))]._0_7_1);
                fn_800E2950(lbl_8047CE18[fn_800BA7EC(0xB)]._0_7_1);
            }
            break;
        case 0xC:
            if (fn_80253DD0(fn_800BA98C(0xC)) == 3) {
                source = fn_800E5DEC(fn_800BA7EC(0xC), lbl_8047CE18[fn_800BA7EC(0xB)]._0_7_1);
                source->_8a_7 = 0;
                if (source->_88 == 0) {
                    fn_800F796C(6, source->_89);
                } else {
                    fn_800F796C(4, source->_89 + (source->_88 - 1) * 30);
                }
                s8 slot = fn_800BA7EC(0xC);
                if (slot < 5) {
                    for (; slot < 5; slot++) {
                        source = fn_800E5DEC(slot + 1, lbl_8047CE18[fn_800BA7EC(0xB)]._0_7_1);
                        *fn_800E5DEC(slot, lbl_8047CE18[fn_800BA7EC(0xB)]._0_7_1) = *source;
                    }
                    Unk80058EA0_1FC *end = fn_800E5DEC(5, lbl_8047CE18[fn_800BA7EC(0xB)]._0_7_1);
                    end->_8a_7 = 0;
                }
                u8 i;
                for (i = 0; i < 6; i++) {
                    Unk80058EA0_1FC *empty = fn_800E5DEC(i, lbl_8047CE18[fn_800BA7EC(0xB)]._0_7_1);
                    if (!empty->_8a_7) {
                        memset(&empty->_00, 0, sizeof(empty->_00));
                    }
                }
                fn_800BA61C(0xA, 0);
                lbl_8063EEEE = (lbl_8063EEEE | 0x38) & ~0x1C0;
                fn_80253DF0(fn_800BA98C(9), 8, 0);
                fn_800598F8(0, 0);
                fn_800599C8(1, 2, 6, 0, 0, 0);
                fn_800599C8(2, 0, 0x17, 3, 1, 0);
                fn_800599C8(3, 0, 2, 0x14, 4, 0);
                fn_800599C8(4, 3, 0, 5, 0, 0);
                fn_800599C8(5, 0x18, 4, 6, 0, 0);
                fn_800599C8(6, 0x1A, 5, 1, 0, 0);
                fn_800599C8(0x14, 0, 3, 0x15, 6, 0);
                fn_800599C8(0x15, 0, 0x14, 0x16, 0x18, 0);
                fn_800599C8(0x16, 0, 0x15, 0x17, 0x19, 0);
                fn_800599C8(0x17, 0, 0x16, 2, 0x1A, 0);
                fn_800599C8(0x18, 0x15, 0x14, 0x19, 5, 0);
                fn_800599C8(0x19, 0x16, 0x18, 0x1A, 6, 0);
                fn_800599C8(0x1A, 0x17, 0x19, 2, 6, 0);
                fn_800BA9F0(0, 0x2CE3);
                fn_800BA5B8(2);
                fn_800E2950(lbl_8047CE18[fn_800BA7EC(0xB)]._0_7_1);
                fn_8005A438(0x15);
                fn_80253DB0(fn_800BA98C(0xC), 0x16, 0);
                fn_80253DB0(fn_800BA98C(0xF), 1, 0);
                Unk80058EA0_1FC *first = fn_800E5DEC(0, lbl_8047CE18[fn_800BA7EC(0xB)]._0_7_1);
                if (first->_8a_7) {
                    fn_8015C308(0x15, fn_8005697C(first->boxMon()));
                    fn_800BA9F0(1, 0x2D23);
                } else {
                    fn_800BA9F0(1, 0x2D22);
                }
            }
            break;
        case 3:
            if ((scroll & 0xF) == 0xE) {
                scroll &= 0x80;
                fn_800BA61C(2, scroll);
                page = fn_800BA7EC(0) + 1;
                s8 pages = (fn_800BA7EC(1) + 3) / 4;
                if (scroll & 0x80) {
                    lbl_8063EEEE |= 2;
                    if (page == pages) {
                        switch (fn_800BA7EC(9)) {
                            case 0xF:
                                fn_800BA61C(9, 0x10);
                                if (page * 4 - 2 == fn_800BA7EC(1)) {
                                    lbl_8063EEEE &= ~1;
                                }
                                break;
                            case 0x10:
                                fn_800BA61C(9, 0x11);
                                if (page * 4 - 1 == fn_800BA7EC(1)) {
                                    lbl_8063EEEE &= ~1;
                                }
                                break;
                            case 0x11:
                                fn_800BA61C(9, 0x12);
                                if (page * 4 == fn_800BA7EC(1)) {
                                    lbl_8063EEEE &= ~1;
                                }
                                break;
                        }
                    } else {
                        switch (fn_800BA7EC(9)) {
                            case 0xF:  fn_800BA61C(9, 0x10); break;
                            case 0x10: fn_800BA61C(9, 0x11); break;
                            case 0x11: fn_800BA61C(9, 0x12); break;
                            case 0x12:
                                fn_800BA61C(9, 0xF);
                                fn_800BA61C(0, page);
                                if (page * 4 + 1 == fn_800BA7EC(1)) {
                                    lbl_8063EEEE &= ~1;
                                }
                                break;
                        }
                    }
                    s8 first = fn_800BA7EC(0) * 4 + (4 - (0x12 - fn_800BA7EC(9)));
                    s8 count = fn_800BA7EC(1);
                    for (s8 row = first; row < first + 4; row++) {
                        if (row == count) {
                            break;
                        }
                        if (!fn_800BAA30(lbl_8047CE18[row]._0_7_1)) {
                            fn_800BAAD8(lbl_8047CE18[row]._0_7_1, 0x98, 0xE4);
                            fn_800C4E14(lbl_8047CE18[row]._0_7_1, fn_800BAA30(lbl_8047CE18[row]._0_7_1));
                        }
                    }
                } else {
                    lbl_8063EEEE |= 1;
                    if (page == 1) {
                        switch (fn_800BA7EC(9)) {
                            case 0x10:
                                fn_800BA61C(9, 0xF);
                                lbl_8063EEEE &= ~2;
                                break;
                            case 0x11: fn_800BA61C(9, 0x10); break;
                            case 0x12: fn_800BA61C(9, 0x11); break;
                        }
                    } else {
                        switch (fn_800BA7EC(9)) {
                            case 0xF:
                                fn_800BA61C(9, 0x12);
                                fn_800BA61C(0, page - 2);
                                break;
                            case 0x10: fn_800BA61C(9, 0xF); break;
                            case 0x11: fn_800BA61C(9, 0x10); break;
                            case 0x12: fn_800BA61C(9, 0x11); break;
                        }
                    }
                    s8 last;
                    if (fn_800BA7EC(9) == 0xF) {
                        last = (fn_800BA7EC(0) - 1) * 4 + 3;
                    } else {
                        last = fn_800BA7EC(0) * 4 + (2 - (0x12 - fn_800BA7EC(9)));
                    }
                    for (s8 row = last; row > 0; row--) {
                        if (last - row >= 4) {
                            break;
                        }
                        if (!fn_800BAA30(lbl_8047CE18[row]._0_7_1)) {
                            fn_800BAAD8(lbl_8047CE18[row]._0_7_1, 0x98, 0xE4);
                            fn_800C4E14(lbl_8047CE18[row]._0_7_1, fn_800BAA30(lbl_8047CE18[row]._0_7_1));
                        }
                    }
                }
                fn_80253DF0(fn_800BA98C(0x10), 8, 0);
                fn_80253DF0(fn_800BA98C(0x11), 8, 0);
                fn_80253DF0(fn_800BA98C(0xF), 9, 1);
                fn_80253DF0(fn_800BA98C(0x10), 9, 1);
                fn_80253DF0(fn_800BA98C(0x11), 9, 1);
                fn_800BA5B8(2);
            } else {
                fn_800BA61C(2, (u8)(scroll + 1));
            }
            break;
        case 6:
            if (fn_80253DD0(fn_800BA98C(0xC)) == 3) {
                fn_800BA5B8(7);
                fn_80253DB0(fn_800BA98C(0), 3, 0);
                fn_80253DB0(fn_800BA98C(0xC), 0x17, 0);
                fn_80253DF0(fn_800BA98C(9), 8, 0);
                if (fn_800BA7EC(8) != 4 && !fn_800E63E4(1)) {
                    fn_80253DB0(fn_800BA98C(0xF), 8, 0);
                } else if (!fn_800E63D0()) {
                    u8 index = fn_800BA7EC(0) * 4 + (3 - (0x12 - fn_800BA7EC(9)));
                    for (u8 i = 0; i < 6; i++) {
                        target = fn_800E5DEC(i, lbl_8047CE18[index]._0_7_1);
                        if (target->_8a_7 && target->_88 == -1) {
                            fn_80253DB0(fn_800BA98C(0xF), 8, 0);
                            fn_80253DB0(fn_800BA98C(4), 1, 0);
                            break;
                        }
                    }
                }
                if (fn_800BA7EC(8) == 5 && !fn_800E63E4(1)) {
                    u8 index = fn_800BA7EC(0) * 4 + (3 - (0x12 - fn_800BA7EC(9)));
                    fn_800E6498(lbl_8047CE18[index]._0_7_1, fn_800BAA30(lbl_8047CE18[index]._0_7_1));
                    if (fn_800E63D0() == 3) {
                        fn_800E5460(4, 1, lbl_8047CE18[index]._0_7_1);
                        fn_80162940(0x280, 1, TRUE);
                    }
                } else if ((fn_800BA7EC(8) >= 0x15 && fn_800BA7EC(8) <= 0x1A) || fn_800BA7EC(8) == 7 ||
                           fn_800BA7EC(8) == 8) {
                    fn_800598F8(0, 0);
                    fn_80253DB0(fn_800BA98C(4), 1, 0);
                } else if (fn_800BA7EC(8) == 0xA) {
                    u8 index = fn_800BA7EC(0) * 4 + (3 - (0x12 - fn_800BA7EC(9)));
                    fn_80253DB0(fn_800BA98C(0xF), 8, 0);
                    fn_800E5460(4, 1, lbl_8047CE18[index]._0_7_1);
                }
            }
            break;
        case 0xD:
            if (fn_80253DD0(fn_800BA98C(0)) == 3) {
                fn_80253DF0(fn_800BA98C(4), 8, 0);
                fn_80253DF0(fn_800BA98C(0xC), 8, 0);
                fn_80253DF0(fn_800BA98C(0xF), 8, 0);
                fn_80253DF0(fn_800BA98C(0), 8, 0);
                fn_800E5DEC(fn_800BA7EC(0xC), lbl_8047CE18[fn_800BA7EC(0xB)]._0_7_1);
                fn_800E9838(2);
                fn_800E9F50(2);
                fn_800BA5B8(0xE);
            }
            break;
        case 7:
            if (fn_80253DD0(fn_800BA98C(0xC)) == 3) {
                fn_80253DF0(fn_800BA98C(0xC), 8, 0);
                switch (fn_800BA7EC(8)) {
                    case 4:
                        fn_800BA558(3);
                        if (fn_80253DE0(fn_800BA98C(0xF)) == 8) {
                            fn_800BA5B8(7);
                            fn_80253DF0(fn_800BA98C(4), 8, 0);
                            fn_80253DF0(fn_800BA98C(0xF), 8, 0);
                            fn_80253DF0(fn_800BA98C(0x1B), 8, 1);
                            fn_80253DB0(fn_800BA98C(0x1B), 6, 0);
                        } else {
                            fn_800BA5B8(0);
                        }
                        break;
                    case 5:
                        if (fn_800E63E4(0)) {
                            fn_800BA558(5);
                            fn_800BA5B8(0);
                        } else if (fn_800E63E4(1)) {
                            fn_800BA5B8(0);
                            fn_800BA558(3);
                        } else {
                            fn_800BA5B8(0x1A);
                            fn_80056274();
                            if (fn_80162A90(0x261) != 2 && fn_800E63E4(2)) {
                                fn_80056458(TRUE);
                            }
                        }
                        break;
                    case 6:
                        fn_80253DF0(fn_800BA98C(0xF), 8, 0);
                        fn_800BA558(1);
                        fn_800BA5B8(0);
                        break;
                    case 7:
                        fn_80253DF0(fn_800BA98C(4), 8, 0);
                        fn_80253DF0(fn_800BA98C(0xC), 8, 0);
                        fn_80253DF0(fn_800BA98C(0xF), 8, 0);
                        fn_80253DF0(fn_800BA98C(0), 8, 0);
                        fn_800E5DEC(fn_800BA7EC(0xC), lbl_8047CE18[fn_800BA7EC(0xB)]._0_7_1);
                        fn_800E9838(1);
                        fn_800E9F50(1);
                        fn_800BA5B8(0xE);
                        break;
                    case 8: {
                        fn_80253DF0(fn_800BA98C(0xF), 8, 0);
                        fn_80253DF0(fn_800BA98C(0), 8, 0);
                        source = fn_800E5DEC(fn_800BA7EC(0xC), lbl_8047CE18[fn_800BA7EC(0xB)]._0_7_1);
                        fn_800F8BF4(4);
                        fn_800F9404(source->boxMon(), source->boxMon(), 0, fn_800D75FC, NULL);
                        fn_800BA5B8(0xB);
                        break;
                    }
                    case 0xA:
                        fn_800BA5B8(0x1A);
                        fn_80056274();
                        if (fn_80162A90(0x261) != 2 && fn_800E63E4(2)) {
                            fn_80056458(TRUE);
                        }
                        break;
                    case 0x14:
                        fn_80253DF0(fn_800BA98C(0xF), 8, 0);
                        fn_800E520C(lbl_8047CE18[(u8)(fn_800BA7EC(0) * 4 + (3 - (0x12 - fn_800BA7EC(9))))]._0_7_1);
                        fn_800BA558(4);
                        fn_800BA5B8(0);
                        break;
                    case 0x15:
                    case 0x16:
                    case 0x17:
                    case 0x18:
                    case 0x19:
                    case 0x1A: {
                        fn_80253DF0(fn_800BA98C(0xF), 8, 0);
                        fn_80253DF0(fn_800BA98C(0), 8, 0);
                        u8 index = fn_800BA7EC(0) * 4 + (3 - (0x12 - fn_800BA7EC(9)));
                        Unk80058EA0_1FC *chosen = fn_800E5DEC(fn_800BA7EC(8) - 0x15, lbl_8047CE18[index]._0_7_1);
                        fn_800F8BF4(2);
                        fn_800F9404(chosen->boxMon(), chosen->boxMon(), fn_800BA7EC(8) - 0x15, fn_800D75FC, NULL);
                        fn_800BA5B8(0xA);
                        break;
                    }
                }
            }
            break;
        case 0x1A:
            if (fn_800562F8()) {
                if ((fn_800BA7EC(0x15) && fn_800E63D0() != 3) || fn_800E63E4(1)) {
                    lbl_8063F640->fn_802267A8(0x834);
                    fn_80057FB4(2);
                    fn_80162940(0x27D, 1, TRUE);
                } else if (fn_80162A90(0x261) == 4) {
                    lbl_8063F640->fn_802267A8(0xAF2);
                    fn_80162940(0x262, 1, TRUE);
                } else if (fn_80162A90(0x261) == 2) {
                    if (fn_80162A90(0x267) == 1) {
                        fn_80162940(0x267, 2, TRUE);
                        fn_80162940(0x265, 1, TRUE);
                        if (fn_800E5224(7, 0)) {
                            fn_80162940(0x18, 1, TRUE);
                        } else {
                            fn_80162940(0x18, 2, TRUE);
                        }
                        fn_800BA61C(0, 0);
                        fn_800BA558(0);
                        fn_800BA5B8(0);
                        fn_800E6460(1);
                        for (int texture = 0; texture < 61; texture++) {
                            if (lbl_8063EED8->_11c[texture]) {
                                lbl_8063EED8->_11c[texture]->fn_8023E2D0();
                            }
                            lbl_8063EED8->_11c[texture] = NULL;
                        }
                        fn_800562BC();
                    } else {
                        lbl_8063F640->fn_802267A8(0x834);
                        fn_80057FB4(2);
                        fn_80162940(0x267, 3, TRUE);
                        fn_80162940(0x266, 1, TRUE);
                    }
                } else {
                    if (fn_80162A90(6) == 0xD) {
                        fn_80162940(6, 5, TRUE);
                    }
                    fn_80162940(0x37, 2, TRUE);
                    lbl_8063F640->fn_802267A8(0x898);
                }
            }
            break;
        case 0xA:
            if (fn_800F95AC() != 0xFFFFFFFF) {
                fn_800BA5B8(0);
                fn_80253DF0(fn_800BA98C(0), 8, 1);
                fn_80253DB0(fn_800BA98C(4), 2, 0);
                fn_80253DF0(fn_800BA98C(0xF), 8, 1);
                fn_80253DB0(fn_800BA98C(0xF), 9, 0);
                fn_80253DF0(fn_800BA98C(0xC), 8, 1);
                fn_80253DB0(fn_800BA98C(0), 4, 0);
                fn_80253DB0(fn_800BA98C(0xC), 0x18, 0);
                fn_800F92D8();
            }
            break;
        case 0xB:
            if (fn_800F95AC() != 0xFFFFFFFF) {
                fn_800BA5B8(2);
                fn_80253DF0(fn_800BA98C(9), 8, 1);
                lbl_8063EEEE = (lbl_8063EEEE & ~0x38) | 0x1C0;
                fn_800598F8(0, 0);
                fn_800599C8(1, 2, 9, 0, 0, 0);
                fn_800599C8(2, 0, 0x17, 3, 1, 0);
                fn_800599C8(3, 0, 2, 0x15, 7, 0);
                fn_800599C8(7, 3, 0, 8, 0, 0);
                fn_800599C8(8, 0x18, 7, 9, 0, 0);
                fn_800599C8(9, 0x1A, 8, 1, 0, 0);
                fn_800599C8(0x15, 0, 3, 0x16, 0x18, 0);
                fn_800599C8(0x16, 0, 0x15, 0x17, 0x19, 0);
                fn_800599C8(0x17, 0, 0x16, 2, 0x1A, 0);
                fn_800599C8(0x18, 0x15, 3, 0x19, 8, 0);
                fn_800599C8(0x19, 0x16, 0x18, 0x1A, 9, 0);
                fn_800599C8(0x1A, 0x17, 0x19, 2, 9, 0);
                fn_80253DF0(fn_800BA98C(4), 8, 1);
                fn_80253DF0(fn_800BA98C(0xC), 8, 1);
                fn_80253DF0(fn_800BA98C(0xF), 8, 1);
                fn_80253DF0(fn_800BA98C(0), 8, 1);
                fn_80253DB0(fn_800BA98C(4), 2, 0);
                fn_80253DB0(fn_800BA98C(0xC), 0x18, 0);
                fn_80253DB0(fn_800BA98C(0xF), 9, 0);
                fn_80253DB0(fn_800BA98C(0), 4, 0);
                fn_80253DB0(fn_800BA98C(0), 2, 0);
                fn_80253DB0(fn_800BA98C(0xC), 6, 0);
                fn_80253DB0(fn_800BA98C(0xF), 7, 0);
                fn_8015C308(
                    0x21,
                    fn_8005697C(fn_800E5DEC(fn_800BA7EC(0xC), lbl_8047CE18[fn_800BA7EC(0xB)]._0_7_1)->boxMon()));
                fn_800BA9F0(0, 0x2D1D);
                fn_800BA9F0(1, 0x2D1B);
                fn_8005A438(8);
                fn_800F92D8();
            }
            break;
        case 0xE:
            if (fn_800EA338() != 0xFFFF) {
                if (fn_800EA338() == 0x8000) {
                    if (fn_800BA7EC(0xA)) {
                        fn_80253DF0(fn_800BA98C(9), 8, 1);
                        lbl_8063EEEE = (lbl_8063EEEE & ~0x38) | 0x1C0;
                        fn_8015C308(
                            0x21,
                            fn_8005697C(
                                fn_800E5DEC(fn_800BA7EC(0xC), lbl_8047CE18[fn_800BA7EC(0xB)]._0_7_1)->boxMon()));
                        fn_800BA9F0(0, 0x2D1D);
                        fn_800598F8(0, 0);
                        fn_800599C8(1, 2, 9, 0, 0, 0);
                        fn_800599C8(2, 0, 0x17, 3, 1, 0);
                        fn_800599C8(3, 0, 2, 0x15, 7, 0);
                        fn_800599C8(7, 3, 0, 8, 0, 0);
                        fn_800599C8(8, 0x18, 7, 9, 0, 0);
                        fn_800599C8(9, 0x1A, 8, 1, 0, 0);
                        fn_800599C8(0x15, 0, 3, 0x16, 0x18, 0);
                        fn_800599C8(0x16, 0, 0x15, 0x17, 0x19, 0);
                        fn_800599C8(0x17, 0, 0x16, 2, 0x1A, 0);
                        fn_800599C8(0x18, 0x15, 3, 0x19, 8, 0);
                        fn_800599C8(0x19, 0x16, 0x18, 0x1A, 9, 0);
                        fn_800599C8(0x1A, 0x17, 0x19, 2, 9, 0);
                    } else {
                        lbl_8063EEEE = (lbl_8063EEEE | 0x38) & ~0x1C0;
                        fn_800598F8(0, 0);
                        fn_800599C8(1, 2, 6, 0, 0, 0);
                        fn_800599C8(2, 0, 0x17, 3, 1, 0);
                        fn_800599C8(3, 0, 2, 0x14, 4, 0);
                        fn_800599C8(4, 3, 0, 5, 0, 0);
                        fn_800599C8(5, 0x18, 4, 6, 0, 0);
                        fn_800599C8(6, 0x1A, 5, 1, 0, 0);
                        fn_800599C8(0x14, 0, 3, 0x15, 6, 0);
                        fn_800599C8(0x15, 0, 0x14, 0x16, 0x18, 0);
                        fn_800599C8(0x16, 0, 0x15, 0x17, 0x19, 0);
                        fn_800599C8(0x17, 0, 0x16, 2, 0x1A, 0);
                        fn_800599C8(0x18, 0x15, 0x14, 0x19, 5, 0);
                        fn_800599C8(0x19, 0x16, 0x18, 0x1A, 6, 0);
                        fn_800599C8(0x1A, 0x17, 0x19, 2, 6, 0);
                    }
                } else {
                    s32 place = fn_800EA338();
                    target = fn_800E5DEC(fn_800BA7EC(0xC), lbl_8047CE18[fn_800BA7EC(0xB)]._0_7_1);
                    target->_8a_7 = 1;
                    if (place >= 0 && place < MAX_PARTY_SIZE) {
                        target->_00 = save->_000cc[place]._00;
                        target->_88 = 0;
                        target->_89 = place;
                    } else {
                        Unk80058EA0_1FC_00 *mon = &save->_005f8[place - 6];
                        target->_00 = *mon;
                        target->_88 = (place + 23) / 30;
                        target->_89 = (place - 6) % 30;
                    }
                    fn_800E553C();
                    fn_800BA61C(0xA, 0);
                    lbl_8063EEEE = (lbl_8063EEEE | 0x38) & ~0x1C0;
                    fn_80253DF0(fn_800BA98C(9), 8, 0);
                    fn_800598F8(0, 0);
                    fn_800599C8(1, 2, 6, 0, 0, 0);
                    fn_800599C8(2, 0, 0x17, 3, 1, 0);
                    fn_800599C8(3, 0, 2, 0x14, 4, 0);
                    fn_800599C8(4, 3, 0, 5, 0, 0);
                    fn_800599C8(5, 0x18, 4, 6, 0, 0);
                    fn_800599C8(6, 0x1A, 5, 1, 0, 0);
                    fn_800599C8(0x14, 0, 3, 0x15, 6, 0);
                    fn_800599C8(0x15, 0, 0x14, 0x16, 0x18, 0);
                    fn_800599C8(0x16, 0, 0x15, 0x17, 0x19, 0);
                    fn_800599C8(0x17, 0, 0x16, 2, 0x1A, 0);
                    fn_800599C8(0x18, 0x15, 0x14, 0x19, 5, 0);
                    fn_800599C8(0x19, 0x16, 0x18, 0x1A, 6, 0);
                    fn_800599C8(0x1A, 0x17, 0x19, 2, 6, 0);
                    fn_800BA9F0(0, 0x2CE3);
                    fn_800E2950(lbl_8047CE18[fn_800BA7EC(0xB)]._0_7_1);
                }
                if (fn_800BA7EC(0xC)) {
                    if (fn_800E5DEC(fn_800BA7EC(0xC) - 1, lbl_8047CE18[fn_800BA7EC(0xB)]._0_7_1)->_8a_7) {
                        fn_800BA5B8(0x10);
                    } else {
                        fn_800BA5B8(0xF);
                        lbl_8063EED8->_000 = get_a0(GSrender::sInstance) / GSrender::sInstance->getRefreshRate();
                    }
                } else {
                    fn_800BA5B8(0x10);
                }
                switch (fn_800BA7EC(0xB) % 4) {
                    case 0: fn_800BA61C(9, 0xF); break;
                    case 1: fn_800BA61C(9, 0x10); break;
                    case 2: fn_800BA61C(9, 0x11); break;
                    case 3: fn_800BA61C(9, 0x12); break;
                }
                fn_800BA61C(0, fn_800BA7EC(0xB) / 4);
                lbl_8063EEEE = fn_800BA7EC(0xB) == 0 ? lbl_8063EEEE & ~2 : lbl_8063EEEE | 2;
                if (fn_800BA7EC(0xB) + 1 == (s8)fn_800BA7EC(1)) {
                    lbl_8063EEEE &= ~1;
                } else {
                    lbl_8063EEEE |= 1;
                }
                fn_80253DF0(fn_800BA98C(4), 8, 1);
                fn_80253DF0(fn_800BA98C(0xC), 8, 1);
                fn_80253DF0(fn_800BA98C(0xF), 8, 1);
                fn_80253DF0(fn_800BA98C(0), 8, 1);
                fn_80253DB0(fn_800BA98C(4), 2, 0);
                fn_80253DB0(fn_800BA98C(0xC), 0x18, 0);
                fn_80253DB0(fn_800BA98C(0xF), 9, 0);
                fn_80253DB0(fn_800BA98C(0), 4, 0);
            }
            break;
        case 0xF:
            if (fn_80253DD0(fn_800BA98C(4)) == 3 &&
                get_a0(GSrender::sInstance) / GSrender::sInstance->getRefreshRate() - lbl_8063EED8->_000 > 0.5) {
                u8 i;
                for (i = 0; i < 6; i++) {
                    target = fn_800E5DEC(i, lbl_8047CE18[fn_800BA7EC(0xB)]._0_7_1);
                    if (!target->_8a_7) {
                        source = fn_800E5DEC(fn_800BA7EC(0xC), lbl_8047CE18[fn_800BA7EC(0xB)]._0_7_1);
                        *target = *source;
                        source->_8a_7 = 0;
                        fn_800BA61C(0xC, i);
                        break;
                    }
                }
                for (i = 0; i < 6; i++) {
                    Unk80058EA0_1FC *empty = fn_800E5DEC(i, lbl_8047CE18[fn_800BA7EC(0xB)]._0_7_1);
                    if (!empty->_8a_7) {
                        memset(&empty->_00, 0, sizeof(empty->_00));
                    }
                }
                fn_800BA5B8(0x10);
            }
            break;
        case 0x10:
            if (fn_80253DD0(fn_800BA98C(4)) == 3) {
                fn_800BA5B8(2);
                fn_80253DB0(fn_800BA98C(0), 2, 0);
                if (fn_800EA338() == 0x8000) {
                    if (fn_800BA7EC(0xA)) {
                        fn_8005A438(7);
                        fn_80253DB0(fn_800BA98C(0xC), 5, 0);
                        fn_80253DB0(fn_800BA98C(0xF), 7, 0);
                        fn_800BA9F0(1, 0x2D1E);
                    } else {
                        switch (fn_800BA7EC(0xC)) {
                            case 0: fn_80253DB0(fn_800BA98C(0xF), 1, 0); break;
                            case 1: fn_80253DB0(fn_800BA98C(0xF), 2, 0); break;
                            case 2: fn_80253DB0(fn_800BA98C(0xF), 3, 0); break;
                            case 3: fn_80253DB0(fn_800BA98C(0xF), 4, 0); break;
                            case 4: fn_80253DB0(fn_800BA98C(0xF), 5, 0); break;
                            case 5: fn_80253DB0(fn_800BA98C(0xF), 6, 0); break;
                        }
                        fn_800BA9F0(1, 0x2D22);
                        fn_8005A438((u8)(fn_800BA7EC(0xC) + 0x15));
                    }
                } else {
                    fn_8005A438((u8)(fn_800BA7EC(0xC) + 0x15));
                    switch (fn_800BA7EC(0xC)) {
                        case 0: fn_80253DB0(fn_800BA98C(0xF), 1, 0); break;
                        case 1: fn_80253DB0(fn_800BA98C(0xF), 2, 0); break;
                        case 2: fn_80253DB0(fn_800BA98C(0xF), 3, 0); break;
                        case 3: fn_80253DB0(fn_800BA98C(0xF), 4, 0); break;
                        case 4: fn_80253DB0(fn_800BA98C(0xF), 5, 0); break;
                        case 5: fn_80253DB0(fn_800BA98C(0xF), 6, 0); break;
                    }
                    fn_8015C308(
                        0x15,
                        fn_8005697C(fn_800E5DEC(fn_800BA7EC(0xC), lbl_8047CE18[fn_800BA7EC(0xB)]._0_7_1)->boxMon()));
                    fn_800BA9F0(1, 0x2D23);
                    fn_80253DB0(fn_800BA98C(0xC), 0x16, 0);
                }
                fn_800E9E50();
            }
            break;
        case 8: {
            fn_800BA9F0(1, -1);
            if (fn_80253DD0(fn_800BA98C(0xD)) == 3) {
                page = fn_800BA7EC(0);
                fn_80253DB0(fn_800BA98C(0), 2, 0);
                fn_80253DB0(fn_800BA98C(0xF), 7, 0);
                fn_80253DF0(fn_800BA98C(0xF), 9, 1);
                fn_800BA558(0);
                fn_800BA5B8(1);
                lbl_8063EEEE = 0x1001;
                if (page) {
                    lbl_8063EEEE |= 2;
                }
                if (page + 1 == (s8)((fn_800BA7EC(1) + 3) / 4)) {
                    lbl_8063EEEE &= ~1;
                }
                switch (fn_800E63D0()) {
                    case 0:
                        lbl_8063EEEE |= 0xC00;
                        if (fn_800BA7EC(0x15)) {
                            lbl_8063EEEE &= ~0x400;
                        }
                        if (!fn_800E5224(6, 0) && fn_800BA7EC(0x15)) {
                            lbl_8063EEEE &= ~0x800;
                        }
                        break;
                    case 1: lbl_8063EEEE |= 0x800; break;
                    case 2:
                        if (!fn_800E63E4(1)) {
                            fn_80253DF0(fn_800BA98C(0x1A), 8, 1);
                            fn_80253DB0(fn_800BA98C(0x1A), 8, 0);
                            fn_80253DB0(fn_800BA98C(0), 3, 0);
                        }
                        break;
                }
                switch (fn_80162A90(0x18)) {
                    case 1: fn_800BA9F0(0, 0x2CE3); break;
                    case 2:
                        fn_800BA9F0(0, 0x2CE4);
                        lbl_8063EEEE &= ~0x400;
                        break;
                    case 3:
                        fn_800BA9F0(0, 0x2CE5);
                        lbl_8063EEEE &= ~0x400;
                        break;
                    case 4:
                        fn_800BA9F0(0, 0x2CE6);
                        lbl_8063EEEE &= ~0x400;
                        break;
                }
                if (fn_800E63D0() == 2 && !fn_800E63E4(1)) {
                    fn_800BA9F0(0, 0x2CF4);
                }
            }
            break;
        }
        case 0x14:
            if (fn_80253DD0(fn_800BA98C(0)) == 3) {
                fn_800BA5B8(0x15);
                fn_80253DF0(fn_800BA98C(4), 8, 0);
                fn_80253DF0(fn_800BA98C(0xF), 8, 0);
                fn_80253DF0(fn_800BA98C(0), 8, 0);
                fn_80253DF0(fn_800BA98C(0xC), 8, 0);
                fn_80253DF0(fn_800BA98C(0x1B), 8, 1);
                fn_80253DB0(fn_800BA98C(0x1B), 6, 0);
            }
            break;
        case 0x15:
            if (fn_80253DD0(fn_800BA98C(0x1B)) == 3) {
                fn_800BA5B8(0x16);
                fn_80253DB0(fn_800BA98C(0x1B), 1, 0);
                fn_800598F8(0, 0);
                fn_800599C8(1, 0, 0, 2, 0, 0);
                fn_800599C8(2, 0, 1, 0, 0, 0);
                fn_8000B170(0x25F, 0, 1.0f);
            }
            break;
        case 0x16: {
            u32 result = fn_800D7BF8(0x2D, 2);
            button = (u16)result;
            if ((result & 0x80000000) && result != 0xFFFFFFFF) {
                if (button == 1) {
                    fn_80253DB0(fn_800BA98C(0x1B), 2, 0);
                    fn_800BA5B8(0x17);
                    fn_8005A4CC(1);
                } else if (button == 2) {
                    fn_80253DB0(fn_800BA98C(0x1B), 3, 0);
                    fn_800BA5B8(0x17);
                    fn_8005A4CC(1);
                }
            } else if (button == 1) {
                fn_80253DB0(fn_800BA98C(0x1B), 0, 0);
            } else if (button == 2) {
                fn_80253DB0(fn_800BA98C(0x1B), 1, 0);
            }
            break;
        }
        case 0x17:
            if (fn_80253DD0(fn_800BA98C(0x1B)) == 3) {
                if (fn_80253DE0(fn_800BA98C(0x1B)) == 2) {
                    fn_800BA5B8(0x18);
                } else {
                    fn_800BA5B8(0x19);
                }
                fn_80253DB0(fn_800BA98C(0x1B), 5, 0);
            }
            break;
        case 0x18:
            if (fn_80253DD0(fn_800BA98C(0x1B)) == 3) {
                source = fn_800E5DEC(fn_800BA7EC(0xC), lbl_8047CE18[fn_800BA7EC(0xB)]._0_7_1);
                source->_8a_7 = 0;
                s8 slot = fn_800BA7EC(0xC);
                if (slot < 5) {
                    for (; slot < 5; slot++) {
                        source = fn_800E5DEC(slot + 1, lbl_8047CE18[fn_800BA7EC(0xB)]._0_7_1);
                        *fn_800E5DEC(slot, lbl_8047CE18[fn_800BA7EC(0xB)]._0_7_1) = *source;
                    }
                    Unk80058EA0_1FC *end = fn_800E5DEC(5, lbl_8047CE18[fn_800BA7EC(0xB)]._0_7_1);
                    end->_8a_7 = 0;
                }
                u8 i;
                for (i = 0; i < 6; i++) {
                    Unk80058EA0_1FC *empty = fn_800E5DEC(i, lbl_8047CE18[fn_800BA7EC(0xB)]._0_7_1);
                    if (!empty->_8a_7) {
                        memset(&empty->_00, 0, sizeof(empty->_00));
                    }
                }
                fn_800E2950(lbl_8047CE18[fn_800BA7EC(0xB)]._0_7_1);
                fn_80253DF0(fn_800BA98C(0x1B), 8, 0);
                fn_80253DF0(fn_800BA98C(0x19), 8, 0);
                fn_80253DF0(fn_800BA98C(0xC), 8, 1);
                fn_80253DF0(fn_800BA98C(0), 8, 1);
                fn_80253DF0(fn_800BA98C(4), 8, 1);
                fn_80253DF0(fn_800BA98C(0xF), 8, 1);
                fn_80253DB0(fn_800BA98C(4), 2, 0);
                fn_80253DB0(fn_800BA98C(0xF), 9, 0);
                fn_800BA5B8(0);
            }
            break;
        case 0x19:
            if (fn_80253DD0(fn_800BA98C(0x1B)) == 3) {
                fn_80253DF0(fn_800BA98C(0x1B), 8, 0);
                fn_80253DF0(fn_800BA98C(0x19), 8, 0);
                fn_80253DF0(fn_800BA98C(0xC), 8, 1);
                fn_80253DF0(fn_800BA98C(0), 8, 1);
                fn_80253DF0(fn_800BA98C(4), 8, 1);
                fn_80253DF0(fn_800BA98C(0xF), 8, 1);
                fn_80253DB0(fn_800BA98C(4), 2, 0);
                fn_80253DB0(fn_800BA98C(0xF), 9, 0);
                fn_800BA5B8(0);
            }
            break;
    }
    return button;
}

// TODO Sets the text of the row that was given to fn_800D149C, for the messages. Called by fn_800C42C0.
void fn_800D13FC() {
    switch (lbl_8063EEF0) {
        case 1:  fn_8015C4F4(3, 0x30B7); break;
        case 2:  fn_8015C4F4(4, 0x30BF); break;
        case 3:  fn_8015C4F4(4, 0x30C0); break;
        case 4:  fn_8015C4F4(4, 0x30C1); break;
        case 5:  fn_8015C4F4(4, 0x30C2); break;
        case 6:  fn_8015C4F4(4, 0x30C3); break;
        case 7:  fn_8015C4F4(3, 0x30C4); break;
        case 8:  fn_8015C4F4(4, 0x30C5); break;
        case 9:  fn_8015C4F4(4, 0x30C6); break;
        case 10: fn_8015C4F4(4, 0x30C7); break;
    }
}

// TODO Sets the number that fn_800D13FC reads.
void fn_800D149C(u8 arg0) {
    lbl_8063EEF0 = arg0;
}

// TODO First callback of the layouts 15 to 22, the entries of the list: gives them their place.
void fn_800D14A4(s16 handle) {
    u8 m;
    u8 sel;
    int slot;
    int hl;
    s8 idx;
    s8 base;
    f32 x;
    f32 t;
    int flag;
    t = (f32)(get_a0(GSrender::sInstance) / GSrender::sInstance->getRefreshRate() - lbl_8063EED8->_000) / 0.5f;
    m = fn_800BA7EC(2);
    fn_80253E4C(handle, 8, &flag);
    if (flag == 0) {
        return;
    }
    base = fn_800BA7EC(0) * 4;
    if ((fn_800BA578() == 2 && fn_800BA5CC() != 8) || fn_800BA578() == 3 || fn_800BA578() == 9 ||
        (fn_800BA578() == 0xD && fn_800BA5CC() >= 0xA && fn_800BA5CC() < 0x15)) {
        u32 lo;
        x = 0.0f;
        lo = m & 0xF;
        if (lo <= 0xE) {
            if (m & 0x80) {
                x -= 640.0f * GSmath::sin(90.0f * lo / 14.0f);
            } else {
                x += 640.0f * GSmath::sin(90.0f * lo / 14.0f);
            }
            if (handle == fn_800BA98C(0x10)) {
                x += 640.0f;
            } else if (handle == fn_800BA98C(0x11)) {
                x -= 640.0f;
            }
        }
        fn_80253E10(handle, 5, 1.0f);
        fn_80253E10(handle, 6, 1.0f);
        fn_80253E10(handle, 3, x);
        fn_80253E10(handle, 4, 10.0f);
        if (fn_800BA578() == 0xD) {
            sel = fn_800BA7EC(0x14);
        } else {
            sel = fn_800BA7EC(9);
        }
        if (handle == fn_800BA98C(0xF)) {
            idx = 3 - (0x12 - sel);
        } else if (handle == fn_800BA98C(0x10)) {
            idx = 4 - (0x12 - sel);
        } else if (handle == fn_800BA98C(0x11)) {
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
        if (handle == fn_800BA98C(0xF)) {
            slot = 1;
            idx = 0;
        } else if (handle == fn_800BA98C(0x10)) {
            slot = 2;
            idx = 1;
        } else if (handle == fn_800BA98C(0x11)) {
            slot = 3;
            idx = 2;
        } else if (handle == fn_800BA98C(0x12)) {
            slot = 4;
            idx = 3;
        } else if (handle == fn_800BA98C(0x13)) {
            slot = 1;
            hl = 1;
            if (m & 0x80) {
                idx = 4;
            } else if (base > 0) {
                idx = -4;
            }
        } else if (handle == fn_800BA98C(0x14)) {
            slot = 2;
            hl = 1;
            if (m & 0x80) {
                idx = 5;
            } else if (base > 0) {
                idx = -3;
            }
        } else if (handle == fn_800BA98C(0x15)) {
            slot = 3;
            hl = 1;
            if (m & 0x80) {
                idx = 6;
            } else if (base > 0) {
                idx = -2;
            }
        } else if (handle == fn_800BA98C(0x16)) {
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
        w = lbl_80416AB8[slot]._08 - lbl_80416AB8[slot]._00;
        if (w <= x) {
            s = 1.0f;
        } else {
            s = w / (lbl_80416AB8[0]._08 - lbl_80416AB8[0]._00);
            x = (lbl_80416AB8[slot]._00 + w / 2) -
                (lbl_80416AB8[0]._00 + (lbl_80416AB8[0]._04 - lbl_80416AB8[0]._00) / 2);
        }
        fn_80253E10(handle, 5, s);
        if (fn_800BA578() == 0) {
            if (fn_800BA5CC() == 0xC) {
                if (slot - 1 == (u32)fn_800BA7EC(9)) {
                    if (t >= 1.0f) {
                        t = 1.0f;
                    }
                    x += 640.0f * (f32)sin(0.017453292f * (90.0f * t));
                }
            } else if (fn_800BA5CC() == 0xD) {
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
        lo = m & 0xF;
        if (lo <= 0xE) {
            if (m & 0x80) {
                x -= 640.0f * GSmath::sin(90.0f * lo / 14.0f);
            } else {
                x += 640.0f * GSmath::sin(90.0f * lo / 14.0f);
            }
        }
        fn_80253E10(handle, 3, x);
        y = 0.0f;
        h = lbl_80416AB8[slot]._1C - lbl_80416AB8[slot]._10;
        if (h <= y) {
            s = 1.0f;
        } else {
            s = h / (lbl_80416AB8[0]._18 - lbl_80416AB8[0]._10);
            y = (240.0f - (240.0f - lbl_80416AB8[0]._10) * s) - lbl_80416AB8[slot]._10;
        }
        fn_80253E10(handle, 6, s);
        fn_80253E10(handle, 4, y);
    }
    if (fn_800BA578() == 0xD && fn_800BA5CC() != 0x14) {
        return;
    }
    idx += base;
    if (lbl_8047CE18[idx]._0_0) {
        fn_80253DF0(handle, 2, 0x808080FF);
    } else {
        fn_80253DF0(handle, 2, 0xFFFFFFFF);
    }
}

// TODO First callback of the layout 9: puts it on the element that is chosen.
void fn_800D1BB4(s16 handle) {
    f32 y, x;
    f32 t = (f32)(get_a0(GSrender::sInstance) / GSrender::sInstance->getRefreshRate() - lbl_8063EED8->_000) / 0.25f;
    int flag;
    fn_80253E4C(handle, 8, &flag);
    if (flag == 0) {
        return;
    }
    if (fn_80253DE0(fn_800BA98C(0)) == 0) {
        fn_80059A54(1, &lbl_8047D5D8);
    }
    switch (fn_80253DE0(fn_800BA98C(0xC))) {
        case 1: fn_80059A54(2, &lbl_8047D5D8); break;
        case 0: fn_80059A54(3, &lbl_8047D5D8); break;
        case 5: fn_80059A54(7, &lbl_8047D5D8); break;
        case 6: fn_80059A54(8, &lbl_8047D5D8); break;
        case 7: fn_80059A54(9, &lbl_8047D5D8); break;
    }
    int n = 0x15;
    switch (fn_80253DE0(fn_800BA98C(0xF))) {
        case 6: n = 0x16;
        case 5: n++;
        case 4: n++;
        case 3: n++;
        case 2: n++;
        case 1: fn_80059A54(n, &lbl_8047D5D8); break;
    }
    x = (lbl_8047D5D8._04 + lbl_8047D5D8._00) / 2;
    y = -(lbl_8047D5D8._18 + lbl_8047D5D8._10) / 2 + (lbl_80416B58._18 - lbl_80416B58._10);
    if (fn_800BA5CC() == 0x13) {
        x += 480.0f * (1.0f - (f32)cos(0.017453292f * (90.0f * t)));
    }
    fn_80253E10(handle, 3, x);
    fn_80253E10(handle, 4, y);
}

// TODO Second callback of the layout 12.
void fn_800D1E50(s16 handle, Unk8025402C *element) {
    int type;
    int sel;
    int idx;
    Unk80058EA0_1FC *member;
    fn_80253E8C(handle, element, 3, &type);
    switch (type) {
        case 0x18:
        case 0x1A: fn_80253EB4(handle, element, 1, 0); break;
        case 0x1E:
            if (lbl_8063EEEE & 0x8) {
                return;
            }
            fn_80253EB4(handle, element, 1, 0);
            break;
        case 0x1F:
            if (lbl_8063EEEE & 0x10) {
                return;
            }
            fn_80253EB4(handle, element, 1, 0);
            break;
        case 0x21:
            if (lbl_8063EEEE & 0x20) {
                return;
            }
            fn_80253EB4(handle, element, 1, 0);
            break;
        case 0x22:
            if (lbl_8063EEEE & 0x40) {
                return;
            }
            fn_80253EB4(handle, element, 1, 0);
            break;
        case 0x24:
            if (lbl_8063EEEE & 0x80) {
                return;
            }
            fn_80253EB4(handle, element, 1, 0);
            break;
        case 0x26:
            if (lbl_8063EEEE & 0x100) {
                return;
            }
            fn_80253EB4(handle, element, 1, 0);
            break;
        case 0x28:
            if (lbl_8063EEEE & 0x200) {
                return;
            }
            fn_80253EB4(handle, element, 1, 0);
            break;
        case 0x2A:
            if (lbl_8063EEEE & 0x400) {
                return;
            }
            fn_80253EB4(handle, element, 1, 0);
            break;
        case 0x2D:
            if (lbl_8063EEEE & 0x800) {
                return;
            }
            fn_80253EB4(handle, element, 1, 0);
            break;
        case 0x11:
            if (lbl_8063EEEE & 0x1000) {
                return;
            }
            fn_80253EB4(handle, element, 1, 0);
            break;
        case 0x12:
            if (!(lbl_8063EEEE & 0x1000)) {
                return;
            }
            sel = fn_800BA7EC(9);
            idx = fn_800BA7EC(0);
            if (fn_800BA578() == 2 || fn_800BA578() == 9) {
                switch (sel) {
                    case 0xF:  idx = idx * 4 + 1; break;
                    case 0x10: idx = idx * 4 + 2; break;
                    case 0x11: idx = idx * 4 + 3; break;
                    case 0x12: idx = idx * 4 + 4; break;
                }
                sel = 0;
                switch (fn_80253DE0(fn_800BA98C(0xF))) {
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
                fn_80253EB4(handle, element, 2, 0x2DD0);
            } else if (fn_800BA578() == 0xD) {
                if (fn_800BA5CC() < 0xA || fn_800BA5CC() == 0x16 || fn_800BA5CC() >= 0x18) {
                    fn_8015C308(0x17, reinterpret_cast<const void *>(fn_800BA7EC(0x12) + 1));
                    fn_8015C308(0x18, reinterpret_cast<const void *>(((u32)fn_800BA7EC(0x13) + 3) / 4));
                    fn_80253EB4(handle, element, 2, 0x2CE8);
                } else {
                    sel = fn_800BA7EC(0xE);
                    idx = fn_800BA7EC(0x12) * 4;
                    fn_8015C308(0x17, reinterpret_cast<const void *>(idx + sel + 1));
                    fn_8015C308(0x18, reinterpret_cast<const void *>(fn_800BA7EC(0x13)));
                    fn_80253EB4(handle, element, 2, 0x2DD0);
                }
            } else {
                fn_8015C308(0x17, reinterpret_cast<const void *>(idx + 1));
                fn_8015C308(0x18, reinterpret_cast<const void *>(((u32)fn_800BA7EC(1) + 3) / 4));
                fn_80253EB4(handle, element, 2, 0x2CE8);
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
        case 0xF:  idx = idx * 4 + 1; break;
        case 0x10: idx = idx * 4 + 2; break;
        case 0x11: idx = idx * 4 + 3; break;
        case 0x12: idx = idx * 4 + 4; break;
    }
    sel = 0;
    switch (fn_80253DE0(fn_800BA98C(0xF))) {
        case 6: sel = 1;
        case 5: sel++;
        case 4: sel++;
        case 3: sel++;
        case 2: sel++;
        case 1:
            member = fn_800E5DEC(sel, lbl_8047CE18[idx - 1]._0_7_1);
            if (!member->_8a_7) {
                return;
            }
            break;
        default: return;
    }
    BoxPokemon *boxMon = reinterpret_cast<BoxPokemon *>(&member->_00);

    switch (type) {
        case 0x13:
            fn_80253EB4(handle,
                        element,
                        1,
                        BoxPokemon_GetValue(boxMon, MON_DATA_CHECKSUM_FAILED, NULL) ?
                            0 :
                            reinterpret_cast<u32>(fn_8005A9F8(lbl_8041BFE0[fn_80056F68(boxMon, 0)])));
            break;
        case 0x14: {
            if (fn_80056F68(boxMon, 0) != fn_80056F68(boxMon, 1)) {
                fn_80253EB4(handle,
                            element,
                            1,
                            BoxPokemon_GetValue(boxMon, MON_DATA_CHECKSUM_FAILED, NULL) ?
                                0 :
                                reinterpret_cast<u32>(fn_8005A9F8(lbl_8041BFE0[fn_80056F68(boxMon, 1)])));
            }
            break;
        }
        case 0x15: break;
        case 0x16:
            switch (fn_80056A5C(boxMon)) {
                case 0: fn_80253EB4(handle, element, 2, 0xE8D); break;
                case 1: fn_80253EB4(handle, element, 2, 0xE90); break;
            }
            break;
    }
}

// TODO Second callback of the layouts 15 to 22.
void fn_800D2508(s16 handle, Unk8025402C *element) {
    u8 slot;
    u8 base;
    base = fn_800BA7EC(0) * 4;
    slot = fn_800BA7EC(2);
    s8 idx;
    int type;
    Unk80250F18_88 *value;
    Unk80250F18_88 *text;
    u16 *buf;
    if (fn_800BA578() == 0xD && fn_800BA5CC() != 0x14) {
        return;
    }
    fn_80253E8C(handle, element, 3, &type);
    if ((fn_800BA578() == 2 && fn_800BA5CC() != 8) || (fn_800BA578() == 0xD && fn_800BA5CC() == 0x14) ||
        fn_800BA578() == 9 || fn_800BA578() == 3) {
        if (handle == fn_800BA98C(0xF)) {
            slot = 0;
            idx = 3 - (0x12 - fn_800BA7EC(9));
        } else if (handle == fn_800BA98C(0x10)) {
            slot = 1;
            idx = 4 - (0x12 - fn_800BA7EC(9));
        } else if (handle == fn_800BA98C(0x11)) {
            slot = 2;
            idx = 2 - (0x12 - fn_800BA7EC(9));
            if (idx + base < 0) {
                idx = 0;
            }
        }
    } else {
        if (handle == fn_800BA98C(0xF)) {
            idx = 0;
            slot = 0;
        } else if (handle == fn_800BA98C(0x10)) {
            idx = 1;
            slot = 1;
        } else if (handle == fn_800BA98C(0x11)) {
            idx = 2;
            slot = 2;
        } else if (handle == fn_800BA98C(0x12)) {
            idx = 3;
            slot = 3;
        } else if (handle == fn_800BA98C(0x13)) {
            int hi = slot & 0x80;
            slot = 4;
            if (hi) {
                idx = 4;
            } else if (base != 0) {
                idx = -4;
            }
        } else if (handle == fn_800BA98C(0x14)) {
            int hi = slot & 0x80;
            slot = 5;
            if (hi) {
                idx = 5;
            } else if (base != 0) {
                idx = -3;
            }
        } else if (handle == fn_800BA98C(0x15)) {
            int hi = slot & 0x80;
            slot = 6;
            if (hi) {
                idx = 6;
            } else if (base != 0) {
                idx = -2;
            }
        } else if (handle == fn_800BA98C(0x16)) {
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
            fn_80253E8C(handle, element, 5, &value);
            text = value;
            text->_0 = buf;
            fn_8015C308(0x57, fn_800E5630(0, 0, lbl_8047CE18[idx]._0_7_1));
            fn_802503D8(0x2DB5, text->_0);
            if (lbl_8047CE18[idx]._0_0) {
                text->_4.b = 0x80;
                text->_4.g = 0x80;
                text->_4.r = 0x80;
            } else {
                text->_4.b = 0xFF;
                text->_4.g = 0xFF;
                text->_4.r = 0xFF;
            }
            text->_4.a = element->_5;
            text->_9 = 5;
            fn_80253EB4(handle, element, 2, -2);
            break;
        case 1: {
            element->_24[1] = 10.0f;
            element->_24[3] = 21.0f;
            fn_80253E8C(handle, element, 5, &value);
            text = value;
            text->_0 = lbl_8047D1D8[slot + 8];
            Unk80058EA0 *q = fn_800E5AD0(lbl_8047CE18[idx]._0_7_1);
            Unk80058EA0_1FC *member = fn_800E5DEC(0, lbl_8047CE18[idx]._0_7_1);
            switch (q->_000._01c) {
                case 0x2B42:
                case 0x2B7E:
                case 0x2BBA:
                case 0x2BF6:
                case 0x2C32:
                case 0x2C6E:
                    fn_8015C308(0x15,
                                fn_802502F4(lbl_8063CE34.speciesData.fn_80391F94(
                                    BoxPokemon_GetValue(member->boxMon(), MON_DATA_SPECIES, NULL))));
                    break;
            }
            if (q->_000._01c != 0xFFFF) {
                fn_802503D8(q->_000._01c, text->_0);
            } else {
                fn_802503D8(reinterpret_cast<u32>(q->_000._1d0), text->_0);
            }
            if (lbl_8047CE18[idx]._0_0) {
                text->_4.b = 0x80;
                text->_4.g = 0x80;
                text->_4.r = 0x80;
            } else {
                text->_4.b = 0xFF;
                text->_4.g = 0xFF;
                text->_4.r = 0xFF;
            }
            text->_4.a = element->_5;
            text->_9 = 5;
            fn_80253EB4(handle, element, 2, -2);
            break;
        }
    }
}

// TODO Second callback of the layout 26.
void fn_800D2A1C(s16 handle, Unk8025402C *element) {}

// TODO Second callback of the layout 27.
void fn_800D2A20(s16 handle, Unk8025402C *element) {
    u32 type;
    Unk80250F18_88 *value;
    Unk80250F18_88 *text;
    fn_80253E8C(handle, element, 3, &type);
    switch (type) {
        case 8:
            fn_80253E8C(handle, element, 5, &value);
            text = value;
            text->_0 = lbl_8047D1D8[0];
            if (fn_800BA578() == 3) {
                fn_802503D8(0x2D38, text->_0);
            } else {
                fn_802503D8(0x2D36, text->_0);
            }
            text->_4.b = 0xFF;
            text->_4.g = 0xFF;
            text->_4.r = 0xFF;
            text->_4.a = element->_5;
            text->_9 = 0x84;
            fn_80253EB4(handle, element, 2, -2);
            break;
        case 10:
            fn_80253E8C(handle, element, 5, &value);
            text = value;
            text->_0 = lbl_8047D1D8[1];
            if (fn_800BA578() == 3) {
                fn_802503D8(0x2D39, text->_0);
            } else {
                fn_802503D8(0x2D37, text->_0);
            }
            text->_4.b = 0xFF;
            text->_4.g = 0xFF;
            text->_4.r = 0xFF;
            text->_4.a = element->_5;
            text->_9 = 0x84;
            fn_80253EB4(handle, element, 2, -2);
            break;
        case 3:
            if (fn_800BA578() == 3) {
                fn_80253EB4(handle, element, 2, 0x2D30);
            } else {
                fn_80253EB4(handle, element, 2, 0x2D31);
            }
            break;
        case 5:
            fn_800BA578();
            fn_80253EB4(handle, element, 2, 0x2D2F);
            break;
    }
}

// TODO Third callback of the layout 12.
void fn_800D2BF4(s16 handle, Unk802540F8 *element) {
    int sel;
    Unk80058EA0_1FC *p;
    int k;
    int hl = 0;
    int ok = 1;
    u8 idx;
    u32 col;
    int n;
    int type;
    Unk802540F8_38 quad;
    Unk8005AF78 texCoords;
    fn_80253EDC(handle, element, 3, &type);
    if (fn_800BA578() == 2) {
        switch (fn_800E63D0()) {
            case 0:
                idx = fn_800BA7EC(0) * 4;
                switch (fn_800BA7EC(9)) {
                    case 0xF:  break;
                    case 0x10: idx += 1; break;
                    case 0x11: idx += 2; break;
                    case 0x12: idx += 3; break;
                }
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
    switch (type) {
        case 0x1C:
            if (!(lbl_8063EEEE & 1)) {
                element->_0c._4 = 0x40;
                element->_0c._3 = 0x40;
                element->_0c._2 = 0x40;
                element->_0c._5 = 0.76f * element->_0c._5;
            }
            if (fn_800BA7EC(0x15) && fn_800BA578() == 0) {
                fn_80253F04(handle, element, 2, 0);
                break;
            }
            fn_80253EDC(handle, element, 6, &quad);
            if (fn_800BA578() != 1) {
                fn_80059A3C(2, &quad);
            }
            break;
        case 0x1D:
            if (!(lbl_8063EEEE & 2)) {
                element->_0c._4 = 0x40;
                element->_0c._3 = 0x40;
                element->_0c._2 = 0x40;
                element->_0c._5 = 0.76f * element->_0c._5;
            }
            if (fn_800BA7EC(0x15) && fn_800BA578() == 0) {
                fn_80253F04(handle, element, 2, 0);
                break;
            }
            fn_80253EDC(handle, element, 6, &quad);
            if (fn_800BA578() != 1) {
                fn_80059A3C(3, &quad);
            }
            break;
        case 0x1E:
            if (!(lbl_8063EEEE & 8)) {
                return;
            }
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(4, &quad);
            break;
        case 0x1F:
            if (!(lbl_8063EEEE & 0x10)) {
                return;
            }
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(5, &quad);
            idx = fn_800BA7EC(0) * 4;
            switch (fn_800BA7EC(9)) {
                case 0xF:  break;
                case 0x10: idx += 1; break;
                case 0x11: idx += 2; break;
                case 0x12: idx += 3; break;
            }
            if (fn_800BA578() != 1 && fn_800E63D0()) {
                texCoords._0[0][1] = 0.0f;
                texCoords._0[0][0] = 0.0f;
                texCoords._0[1][1] = 0.0f;
                texCoords._0[3][0] = 0.0f;
                texCoords._0[2][1] = 1.0f;
                texCoords._0[1][0] = 1.0f;
                texCoords._0[3][1] = 1.0f;
                texCoords._0[2][0] = 1.0f;
                fn_80253F04(handle, element, 2, fn_8005AC60(0x3F4, 0x27570C00));
                fn_80253F04(handle, element, 1, &texCoords);
            }
            if ((!ok && !fn_800BA7EC(0x15)) || lbl_8047CE18[idx]._0_0) {
                element->_0c._4 = 0x80;
                element->_0c._3 = 0x80;
                element->_0c._2 = 0x80;
            }
            break;
        case 0x21:
            if (!(lbl_8063EEEE & 0x20)) {
                return;
            }
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(6, &quad);
            break;
        case 0x22:
            if (!(lbl_8063EEEE & 0x40)) {
                return;
            }
            idx = fn_800BA7EC(0) * 4;
            switch (fn_800BA7EC(9)) {
                case 0xF:  break;
                case 0x10: idx += 1; break;
                case 0x11: idx += 2; break;
                case 0x12: idx += 3; break;
            }
            if (fn_800E5224(2, lbl_8047CE18[idx]._0_7_1)) {
                element->_0c._4 = 0x80;
                element->_0c._3 = 0x80;
                element->_0c._2 = 0x80;
            }
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(7, &quad);
            break;
        case 0x24:
            if (!(lbl_8063EEEE & 0x80)) {
                return;
            }
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(8, &quad);
            break;
        case 0x26:
            if (!(lbl_8063EEEE & 0x100)) {
                return;
            }
            idx = fn_800BA7EC(0) * 4;
            switch (fn_800BA7EC(9)) {
                case 0xF:  break;
                case 0x10: idx += 1; break;
                case 0x11: idx += 2; break;
                case 0x12: idx += 3; break;
            }
            if (fn_800E5224(2, lbl_8047CE18[idx]._0_7_1)) {
                element->_0c._4 = 0x80;
                element->_0c._3 = 0x80;
                element->_0c._2 = 0x80;
            }
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(9, &quad);
            break;
        case 0x28:
            if (!(lbl_8063EEEE & 0x200)) {
                return;
            }
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(0xA, &quad);
            texCoords._0[0][1] = 0.0f;
            texCoords._0[0][0] = 0.0f;
            texCoords._0[1][1] = 0.0f;
            texCoords._0[3][0] = 0.0f;
            texCoords._0[2][1] = 1.0f;
            texCoords._0[1][0] = 1.0f;
            texCoords._0[3][1] = 1.0f;
            texCoords._0[2][0] = 1.0f;
            fn_80253F04(handle, element, 2, fn_8005AC60(0x3F4, 0x27560C00));
            fn_80253F04(handle, element, 1, &texCoords);
            if (lbl_8047CE18[fn_800BA7EC(0xE) + fn_800BA7EC(0x12) * 4]._0_0) {
                element->_0c._4 = 0x80;
                element->_0c._3 = 0x80;
                element->_0c._2 = 0x80;
            }
            break;
        case 0x29:
            if (!(lbl_8063EEEE & 0x200)) {
                return;
            }
            fn_80253EDC(handle, element, 6, &quad);
            col = (0xFFFFFF00 | element->_0c._5);
            if (fn_800BA578() == 0xD) {
                if ((u32)fn_800BA7EC(0x11) == 1) {
                    fn_80250134(0x2D06, quad._00, quad._10, quad._04 - quad._00, quad._18 - quad._10, col);
                } else {
                    if (lbl_8047CE18[fn_800BA7EC(0xE) + fn_800BA7EC(0x12) * 4]._0_0) {
                        col = (0x40404000 | element->_0c._5);
                    }
                    fn_80250134(0x2D52, quad._00, quad._10, quad._04 - quad._00, quad._18 - quad._10, col);
                }
            } else if (fn_800BA7EC(0x15)) {
                fn_80250134(0x46B4, quad._00, quad._10, quad._04 - quad._00, quad._18 - quad._10, col);
            } else {
                fn_80250134(0x2DD0, quad._00, quad._10, quad._04 - quad._00, quad._18 - quad._10, col);
            }
            break;
        case 0x2A:
            if (!(lbl_8063EEEE & 0x400)) {
                return;
            }
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(0xB, &quad);
            if (fn_800BA7EC(0x11) == 0) {
                if (fn_800BA7EC(3) == 0) {
                    element->_0c._4 = 0x80;
                    element->_0c._3 = 0x80;
                    element->_0c._2 = 0x80;
                }
            } else {
                if (fn_800BA7EC(1) == 0) {
                    element->_0c._4 = 0x80;
                    element->_0c._3 = 0x80;
                    element->_0c._2 = 0x80;
                }
            }
            break;
        case 0x2D:
            if (!(lbl_8063EEEE & 0x800)) {
                return;
            }
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(0xC, &quad);
            break;
        case 0x2C:
            if (!(lbl_8063EEEE & 0x400)) {
                break;
            }
            texCoords._0[0][1] = 0.0f;
            texCoords._0[0][0] = 0.0f;
            texCoords._0[1][1] = 0.0f;
            texCoords._0[3][0] = 0.0f;
            texCoords._0[2][1] = 1.0f;
            texCoords._0[1][0] = 1.0f;
            texCoords._0[3][1] = 1.0f;
            texCoords._0[2][0] = 1.0f;
            fn_80253F04(handle,
                        element,
                        2,
                        (u32)fn_800BA7EC(0x11) == 1 ? fn_8005AC60(0x3F4, 0x0BC00C00) : fn_8005AC60(0x3F4, 0x0BBF0C00));
            fn_80253F04(handle, element, 1, &texCoords);
            if (fn_800BA7EC(0x11) == 0) {
                if (fn_800BA7EC(3) == 0) {
                    element->_0c._4 = 0x80;
                    element->_0c._3 = 0x80;
                    element->_0c._2 = 0x80;
                }
            } else {
                if (fn_800BA7EC(1) == 0) {
                    element->_0c._4 = 0x80;
                    element->_0c._3 = 0x80;
                    element->_0c._2 = 0x80;
                }
            }
            break;
        case 0x20:
            if (!(lbl_8063EEEE & 0x10)) {
                return;
            }
            fn_80253EDC(handle, element, 6, &quad);
            if (fn_800BA578() == 1) {
                fn_80250134(0x2D09,
                            quad._00,
                            quad._10,
                            quad._04 - quad._00,
                            quad._18 - quad._10,
                            (0xFFFFFF00 | element->_0c._5));
                break;
            }
            switch (fn_800E63D0()) {
                case 0:
                    if (ok) {
                        fn_80250134(0x2D07,
                                    quad._00,
                                    quad._10,
                                    quad._04 - quad._00,
                                    quad._18 - quad._10,
                                    (0xFFFFFF00 | element->_0c._5));
                    } else {
                        fn_80250134(0x2D07,
                                    quad._00,
                                    quad._10,
                                    quad._04 - quad._00,
                                    quad._18 - quad._10,
                                    (0x40404000 | element->_0c._5));
                    }
                    break;
                default:
                    if (fn_800E63E4(0)) {
                        fn_80250134(0x5162,
                                    quad._00,
                                    quad._10,
                                    quad._04 - quad._00,
                                    quad._18 - quad._10,
                                    (0xFFFFFF00 | element->_0c._5));
                    } else if (fn_800E63E4(1)) {
                        idx = fn_800BA7EC(0) * 4;
                        switch (fn_800BA7EC(9)) {
                            case 0xF:  break;
                            case 0x10: idx += 1; break;
                            case 0x11: idx += 2; break;
                            case 0x12: idx += 3; break;
                        }
                        if (lbl_8047CE18[idx]._0_0) {
                            fn_80250134(0x46B6,
                                        quad._00,
                                        quad._10,
                                        quad._04 - quad._00,
                                        quad._18 - quad._10,
                                        (0x40404000 | element->_0c._5));
                        } else {
                            fn_80250134(0x2D17,
                                        quad._00,
                                        quad._10,
                                        quad._04 - quad._00,
                                        quad._18 - quad._10,
                                        (0xFFFFFF00 | element->_0c._5));
                        }
                    } else {
                        idx = fn_800BA7EC(0) * 4;
                        switch (fn_800BA7EC(9)) {
                            case 0xF:  break;
                            case 0x10: idx += 1; break;
                            case 0x11: idx += 2; break;
                            case 0x12: idx += 3; break;
                        }
                        if (lbl_8047CE18[idx]._0_0) {
                            fn_80250134(0x2D08,
                                        quad._00,
                                        quad._10,
                                        quad._04 - quad._00,
                                        quad._18 - quad._10,
                                        (0x40404000 | element->_0c._5));
                        } else {
                            fn_80250134(0x2D08,
                                        quad._00,
                                        quad._10,
                                        quad._04 - quad._00,
                                        quad._18 - quad._10,
                                        (0xFFFFFF00 | element->_0c._5));
                        }
                    }
                    break;
            }
            break;
        case 0x2B:
            if (!(lbl_8063EEEE & 0x400)) {
                break;
            }
            fn_80253EDC(handle, element, 6, &quad);
            col = (0xFFFFFF00 | element->_0c._5);
            if ((u32)fn_800BA7EC(0x11) == 1) {
                if (fn_800BA7EC(1) == 0) {
                    col = (0x40404000 | element->_0c._5);
                }
                fn_802501AC(fn_802502F4(0x2CEA), 1, quad._00, quad._10, quad._04 - quad._00, quad._18 - quad._10, col);
            } else {
                if (fn_800BA7EC(3) == 0) {
                    col = (0x40404000 | element->_0c._5);
                }
                fn_802501AC(fn_802502F4(0x2CE9), 1, quad._00, quad._10, quad._04 - quad._00, quad._18 - quad._10, col);
            }
            break;
        case 0x2E:
            if (!(lbl_8063EEEE & 0x800)) {
                break;
            }
            fn_80253EDC(handle, element, 6, &quad);
            fn_80250134(0x2CEB,
                        quad._00,
                        quad._10,
                        quad._04 - quad._00,
                        quad._18 - quad._10,
                        (0xFFFFFF00 | element->_0c._5));
            break;
        case 0x23:
            if (!(lbl_8063EEEE & 0x40)) {
                break;
            }
            fn_80253EDC(handle, element, 6, &quad);
            idx = fn_800BA7EC(0) * 4;
            switch (fn_800BA7EC(9)) {
                case 0xF:  break;
                case 0x10: idx += 1; break;
                case 0x11: idx += 2; break;
                case 0x12: idx += 3; break;
            }
            if (fn_800E5224(2, lbl_8047CE18[idx]._0_7_1)) {
                fn_80250134(0x2D0A,
                            quad._00,
                            quad._10,
                            quad._04 - quad._00,
                            quad._18 - quad._10,
                            (0x40404000 | element->_0c._5));
            } else {
                fn_80250134(0x2D0A,
                            quad._00,
                            quad._10,
                            quad._04 - quad._00,
                            quad._18 - quad._10,
                            (0xFFFFFF00 | element->_0c._5));
            }
            break;
        case 0x25:
            if (!(lbl_8063EEEE & 0x80)) {
                break;
            }
            fn_80253EDC(handle, element, 6, &quad);
            fn_80250134(0x2D0B,
                        quad._00,
                        quad._10,
                        quad._04 - quad._00,
                        quad._18 - quad._10,
                        (0xFFFFFF00 | element->_0c._5));
            break;
        case 0x27:
            if (!(lbl_8063EEEE & 0x100)) {
                break;
            }
            fn_80253EDC(handle, element, 6, &quad);
            idx = fn_800BA7EC(0) * 4;
            switch (fn_800BA7EC(9)) {
                case 0xF:  break;
                case 0x10: idx += 1; break;
                case 0x11: idx += 2; break;
                case 0x12: idx += 3; break;
            }
            if (fn_800E5224(2, lbl_8047CE18[idx]._0_7_1)) {
                fn_80250134(0x2D0C,
                            quad._00,
                            quad._10,
                            quad._04 - quad._00,
                            quad._18 - quad._10,
                            (0x40404000 | element->_0c._5));
            } else {
                fn_80250134(0x2D0C,
                            quad._00,
                            quad._10,
                            quad._04 - quad._00,
                            quad._18 - quad._10,
                            (0xFFFFFF00 | element->_0c._5));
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
            case 0xF:  k = k * 4 + 1; break;
            case 0x10: k = k * 4 + 2; break;
            case 0x11: k = k * 4 + 3; break;
            case 0x12: k = k * 4 + 4; break;
        }
        n = 0;
        switch (fn_80253DE0(fn_800BA98C(0xF))) {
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
        if ((u8)n == (u32)fn_800BA7EC(0xC) && k - 1 == (u32)fn_800BA7EC(0xB) && fn_800BA7EC(0xA) != 0) {
            hl = 1;
        }
    }
    switch (type) {
        case 0x15:
            fn_8015C308(0x54, fn_8005697C(p->boxMon()));
            fn_80253EDC(handle, element, 6, &quad);
            fn_80250134(0x2DB0,
                        quad._00,
                        quad._10,
                        quad._04 - quad._00,
                        quad._18 - quad._10,
                        hl ? (0x00EEFF00 | element->_0c._5) : (0xFFFFFF00 | element->_0c._5));
            break;
        case 0x16: break;
        case 0x17:
            fn_80253EDC(handle, element, 6, &quad);
            fn_8015C308(0x1B, reinterpret_cast<const void *>(BoxPokemon_GetValue(p->boxMon(), MON_DATA_LEVEL, NULL)));
            fn_80250134(0xEA0,
                        quad._00,
                        quad._10,
                        quad._04 - quad._00,
                        quad._18 - quad._10,
                        hl ? (0x00EEFF00 | element->_0c._5) : (0xFFFFFF00 | element->_0c._5));
            break;
    }
}

// TODO Third callback of the layouts 15 to 22.
// TODO Does not match yet: GSrender::sInstance is not loaded again for the scissor of a screen that is not wide, in two
// places (0x2124 bytes instead of 0x212C). It matches if GSvideo::get_7a is a const method.
void fn_800D4300(s16 handle, Unk802540F8 *element) {
    u32 time = OSTicksToMilliseconds(OSGetTick()) % 1000;
    const u32 textures[43] = {
        0x0BDF0C00, 0x119F0C00, 0x11A00C00, 0x11A10C00, 0x11A20C00, 0x11A30C00, 0x11A40C00, 0x11A50C00, 0x11A60C00,
        0x11A70C00, 0x11A80C00, 0x11A90C00, 0x11AA0C00, 0x11AB0C00, 0x11AC0C00, 0x11AD0C00, 0x11AE0C00, 0x11AF0C00,
        0x11B00C00, 0x11B10C00, 0x11B20C00, 0x11B30C00, 0x11B40C00, 0x11B50C00, 0x11B60C00, 0x11B70C00, 0x11B80C00,
        0x11B90C00, 0x1C360C00, 0x1C370C00, 0x1C380C00, 0x1C390C00, 0x1C3F0C00, 0x1C400C00, 0x1C410C00, 0x1C420C00,
        0x1C430C00, 0x1C440C00, 0x1C3A0C00, 0x1C3B0C00, 0x1C3C0C00, 0x1C3D0C00, 0x1C3E0C00};
    s32 type;
    Unk802540F8_38 quad;
    Unk8005AF78 texCoords;
    u8 slot = 0;
    u8 flags;
    u8 first;
    s8 index;
    GStexture *texture;
    GStexture *picture;
    fn_80253EDC(handle, element, 3, &type);
    if (fn_800BA578() == 13 && fn_800BA5CC() != 20) {
        first = fn_800BA7EC(18) * 4;
    } else {
        first = fn_800BA7EC(0) * 4;
    }
    flags = fn_800BA7EC(2);
    if ((fn_800BA578() == 2 && fn_800BA5CC() != 8) || (fn_800BA578() == 13 && fn_800BA5CC() == 20) ||
        fn_800BA578() == 9 || fn_800BA578() == 3) {
        if (handle == fn_800BA98C(15)) {
            index = 3 - (18 - fn_800BA7EC(9));
        } else if (handle == fn_800BA98C(16)) {
            index = 4 - (18 - fn_800BA7EC(9));
        } else if (handle == fn_800BA98C(17)) {
            index = 2 - (18 - fn_800BA7EC(9));
            if (index + first < 0) {
                index = 0;
            }
        }
    } else if (fn_800BA578() == 13 && fn_800BA5CC() >= 10 && fn_800BA5CC() < 20) {
        if (handle == fn_800BA98C(15)) {
            index = fn_800BA7EC(14);
        } else if (handle == fn_800BA98C(16)) {
            index = fn_800BA7EC(14) + 1;
        } else if (handle == fn_800BA98C(17)) {
            index = fn_800BA7EC(14) - 1;
            if (index + first < 0) {
                index = 0;
            }
        }
    } else {
        u16 base = handle & 0x7FFF;
        if (base == fn_800BA98C(15)) {
            index = 0;
        } else if (base == fn_800BA98C(16)) {
            index = 1;
        } else if (base == fn_800BA98C(17)) {
            index = 2;
        } else if (base == fn_800BA98C(18)) {
            index = 3;
        } else if (base == fn_800BA98C(19)) {
            if (flags & 0x80) {
                index = 4;
            } else if (first != 0) {
                index = -4;
            }
        } else if (base == fn_800BA98C(20)) {
            if (flags & 0x80) {
                index = 5;
            } else if (first != 0) {
                index = -3;
            }
        } else if (base == fn_800BA98C(21)) {
            if (flags & 0x80) {
                index = 6;
            } else if (first != 0) {
                index = -2;
            }
        } else if (base == fn_800BA98C(22)) {
            if (flags & 0x80) {
                index = 7;
            } else if (first != 0) {
                index = -1;
            }
        }
    }
    index += first;
    if (fn_800BA578() == 13 && fn_800BA5CC() != 20) {
        switch (type) {
            case 4:
            case 5:
            case 8:
            case 9:
            case 11:
            case 12:
            case 13:
            case 14:
            case 15:
            case 16:
            case 17:
            case 18:
            case 19:
            case 20:
            case 21:
            case 22:
            case 23:
            case 24:
            case 25:
            case 26:
            case 27:
            case 28: fn_80253F04(handle, element, 2, 0); break;
            case 0:
                fn_80253EDC(handle, element, 6, &quad);
                texCoords._0[3][0] = texCoords._0[1][1] = texCoords._0[0][0] = texCoords._0[0][1] = 0.0f;
                texCoords._0[2][0] = texCoords._0[3][1] = texCoords._0[1][0] = texCoords._0[2][1] = 1.0f;
                fn_80253F04(handle,
                            element,
                            2,
                            fn_8005AC60(0x3F4, textures[fn_800E5224(0, lbl_8047CE18[index]._0_7_1)]));
                fn_80253F04(handle, element, 1, &texCoords);
                if (lbl_8047CE18[index]._0_0) {
                    element->_0c._4 = 0x80;
                    element->_0c._3 = 0x80;
                    element->_0c._2 = 0x80;
                }
                break;
            case 3:
                texCoords._0[3][0] = texCoords._0[1][1] = texCoords._0[0][0] = texCoords._0[0][1] = 0.0f;
                texCoords._0[2][0] = texCoords._0[3][1] = texCoords._0[1][0] = texCoords._0[2][1] = 1.0f;
                switch (fn_800E5224(2, lbl_8047CE18[index]._0_7_1)) {
                    case 0:
                    case 1: texture = fn_8005AC60(0x3F4, 0x27940C00); break;
                    case 2:
                    case 3: texture = fn_8005AC60(0x3F4, 0x0BE00C00); break;
                }
                fn_80253F04(handle, element, 2, texture);
                fn_80253F04(handle, element, 1, &texCoords);
                break;
        }
    } else {
        switch (type) {
            case 5:
                fn_80253EDC(handle, element, 6, &quad);
                if (!fn_800E5224(1, lbl_8047CE18[index]._0_7_1)) {
                    picture = fn_800BAA30(lbl_8047CE18[index]._0_7_1);
                    if (picture) {
                        fn_800D642C(GSrender::sInstance, true, true, false);
                        fn_80234BF8(GSrender::sInstance, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 100000.0f);
                        fn_802380BC(GSrender::sInstance, fn_8023CF1C(7));
                        GSrender::sInstance->setTexture(0, picture);
                        GSrender::sInstance->setPrimitiveType(GX_QUADS);
                        GScolor<u8> shadowColor(0, 0, 0, 0.5f * element->_0c._5);
                        if (GSrender::sInstance->get_7a()) {
                            f32 left = fn_800D64BC(quad._00);
                            f32 right = fn_800D64BC(quad._04);
                            left = 320.0f + 1.0625f * (left - 320.0f) / 1.334375f;
                            if (left < 0.0f) {
                                left = 0.0f;
                            }
                            right = 320.0f + 1.0625f * (right - 320.0f) / 1.334375f;
                            if (right < 0.0f) {
                                right = 0.0f;
                            }
                            f32 top = fn_800D64D0(quad._10);
                            f32 bottom = fn_800D64D0(quad._1C);
                            top = 1.0625f * (top - 15.0f);
                            if (top < 0.0f) {
                                top = 0.0f;
                            }
                            bottom = 1.0625f * (bottom - 15.0f);
                            if (bottom < 0.0f) {
                                bottom = 0.0f;
                            }
                            GSrender::sInstance->fn_80235178(true,
                                                             fn_800D64E4(0.5f + left),
                                                             fn_800D64E4(0.5f + top),
                                                             fn_800D64E4(0.5f + (right - left)),
                                                             fn_800D64E4(0.5f + (bottom - top)));
                        } else {
                            GSrender::sInstance->fn_80235178(true,
                                                             quad._00 < 0.0f ? 0.0f : quad._00,
                                                             quad._10 < 0.0f ? 0.0f : quad._10,
                                                             quad._04 - quad._00,
                                                             quad._1C - quad._10);
                        }
                        GSrender::sInstance->fn_8023352C(4);
                        fn_800B98FC(GSrender::sInstance, 4.0f + quad._00, 4.0f + quad._10);
                        GXColor1u32(*(u32 *)&shadowColor);
                        GXTexCoord2f32(0.0f, 0.0f);
                        fn_800B98FC(GSrender::sInstance, 4.0f + quad._04, 4.0f + quad._14);
                        GXColor1u32(*(u32 *)&shadowColor);
                        GXTexCoord2f32(1.0f, 0.0f);
                        fn_800B98FC(GSrender::sInstance, 4.0f + quad._08, 4.0f + quad._18);
                        GXColor1u32(*(u32 *)&shadowColor);
                        GXTexCoord2f32(1.0f, 1.0f);
                        fn_800B98FC(GSrender::sInstance, 4.0f + quad._0C, 4.0f + quad._1C);
                        GXColor1u32(*(u32 *)&shadowColor);
                        GXTexCoord2f32(0.0f, 1.0f);
                        GSrender::sInstance->fn_80233580();
                        GScolor<u8> color(0, 0, 0, element->_0c._5 == 0xFF ? element->_0c._5 : element->_0c._5 >> 2);
                        GSrender::sInstance->fn_8023352C(4);
                        fn_800B98FC(GSrender::sInstance, quad._00 - 2.0f, quad._10 - 2.0f);
                        GXColor1u32(*(u32 *)&color);
                        GXTexCoord2f32(0.0f, 0.0f);
                        fn_800B98FC(GSrender::sInstance, quad._04 - 2.0f, quad._14 - 2.0f);
                        GXColor1u32(*(u32 *)&color);
                        GXTexCoord2f32(1.0f, 0.0f);
                        fn_800B98FC(GSrender::sInstance, quad._08 - 2.0f, quad._18 - 2.0f);
                        GXColor1u32(*(u32 *)&color);
                        GXTexCoord2f32(1.0f, 1.0f);
                        fn_800B98FC(GSrender::sInstance, quad._0C - 2.0f, quad._1C - 2.0f);
                        GXColor1u32(*(u32 *)&color);
                        GXTexCoord2f32(0.0f, 1.0f);
                        GSrender::sInstance->fn_80233580();
                        GSrender::sInstance->fn_8023352C(4);
                        fn_800B98FC(GSrender::sInstance, 2.0f + quad._00, quad._10 - 2.0f);
                        GXColor1u32(*(u32 *)&color);
                        GXTexCoord2f32(0.0f, 0.0f);
                        fn_800B98FC(GSrender::sInstance, 2.0f + quad._04, quad._14 - 2.0f);
                        GXColor1u32(*(u32 *)&color);
                        GXTexCoord2f32(1.0f, 0.0f);
                        fn_800B98FC(GSrender::sInstance, 2.0f + quad._08, quad._18 - 2.0f);
                        GXColor1u32(*(u32 *)&color);
                        GXTexCoord2f32(1.0f, 1.0f);
                        fn_800B98FC(GSrender::sInstance, 2.0f + quad._0C, quad._1C - 2.0f);
                        GXColor1u32(*(u32 *)&color);
                        GXTexCoord2f32(0.0f, 1.0f);
                        GSrender::sInstance->fn_80233580();
                        GSrender::sInstance->fn_8023352C(4);
                        fn_800B98FC(GSrender::sInstance, 2.0f + quad._00, 2.0f + quad._10);
                        GXColor1u32(*(u32 *)&color);
                        GXTexCoord2f32(0.0f, 0.0f);
                        fn_800B98FC(GSrender::sInstance, 2.0f + quad._04, 2.0f + quad._14);
                        GXColor1u32(*(u32 *)&color);
                        GXTexCoord2f32(1.0f, 0.0f);
                        fn_800B98FC(GSrender::sInstance, 2.0f + quad._08, 2.0f + quad._18);
                        GXColor1u32(*(u32 *)&color);
                        GXTexCoord2f32(1.0f, 1.0f);
                        fn_800B98FC(GSrender::sInstance, 2.0f + quad._0C, 2.0f + quad._1C);
                        GXColor1u32(*(u32 *)&color);
                        GXTexCoord2f32(0.0f, 1.0f);
                        GSrender::sInstance->fn_80233580();
                        GSrender::sInstance->fn_8023352C(4);
                        fn_800B98FC(GSrender::sInstance, quad._00 - 2.0f, 2.0f + quad._10);
                        GXColor1u32(*(u32 *)&color);
                        GXTexCoord2f32(0.0f, 0.0f);
                        fn_800B98FC(GSrender::sInstance, quad._04 - 2.0f, 2.0f + quad._14);
                        GXColor1u32(*(u32 *)&color);
                        GXTexCoord2f32(1.0f, 0.0f);
                        fn_800B98FC(GSrender::sInstance, quad._08 - 2.0f, 2.0f + quad._18);
                        GXColor1u32(*(u32 *)&color);
                        GXTexCoord2f32(1.0f, 1.0f);
                        fn_800B98FC(GSrender::sInstance, quad._0C - 2.0f, 2.0f + quad._1C);
                        GXColor1u32(*(u32 *)&color);
                        GXTexCoord2f32(0.0f, 1.0f);
                        GSrender::sInstance->fn_80233580();
                        if (lbl_8047CE18[index]._0_0) {
                            color.r = color.g = color.b = 0x80;
                        } else {
                            color.r = color.g = color.b = 0xFF;
                        }
                        color.a = element->_0c._5;
                        GSrender::sInstance->fn_8023352C(4);
                        fn_800B98FC(GSrender::sInstance, quad._00, quad._10);
                        GXColor1u32(*(u32 *)&color);
                        GXTexCoord2f32(0.0f, 0.0f);
                        fn_800B98FC(GSrender::sInstance, quad._04, quad._14);
                        GXColor1u32(*(u32 *)&color);
                        GXTexCoord2f32(1.0f, 0.0f);
                        fn_800B98FC(GSrender::sInstance, quad._08, quad._18);
                        GXColor1u32(*(u32 *)&color);
                        GXTexCoord2f32(1.0f, 1.0f);
                        fn_800B98FC(GSrender::sInstance, quad._0C, quad._1C);
                        GXColor1u32(*(u32 *)&color);
                        GXTexCoord2f32(0.0f, 1.0f);
                        GSrender::sInstance->fn_80233580();
                        GSrender::sInstance->fn_80235178(false, 0, 0, 640, 480);
                    }
                    if (fn_800BA578() != 2) {
                        break;
                    }
                    switch (fn_800E63D0()) {
                        case FALSE:
                            if (fn_800BA7EC(10) == 0 && (fn_800BA7EC(21) == 0 || fn_800E5224(6, 0))) {
                                fn_80059A3C(20, &quad);
                            }
                            break;
                    }
                }
                fn_80253F04(handle, element, 2, 0);
                break;
            case 4:
                fn_80253EDC(handle, element, 6, &quad);
                if (fn_800E5224(1, lbl_8047CE18[index]._0_7_1)) {
                    picture = fn_800BAA30(lbl_8047CE18[index]._0_7_1);
                    texCoords._0[0][1] = 0.7894737f;
                    if (picture) {
                        fn_800D642C(GSrender::sInstance, true, true, false);
                        fn_80234BF8(GSrender::sInstance, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 100000.0f);
                        fn_802380BC(GSrender::sInstance, fn_8023CF1C(7));
                        GSrender::sInstance->setTexture(0, picture);
                        GSrender::sInstance->setPrimitiveType(GX_QUADS);
                        GScolor<u8> shadowColor(0, 0, 0, 0.5f * element->_0c._5);
                        if (GSrender::sInstance->get_7a()) {
                            f32 left = fn_800D64BC(quad._00);
                            f32 right = fn_800D64BC(quad._04);
                            left = 320.0f + 1.0625f * (left - 320.0f) / 1.334375f;
                            if (left < 0.0f) {
                                left = 0.0f;
                            }
                            right = 320.0f + 1.0625f * (right - 320.0f) / 1.334375f;
                            if (right < 0.0f) {
                                right = 0.0f;
                            }
                            f32 top = fn_800D64D0(quad._10);
                            f32 bottom = fn_800D64D0(quad._1C);
                            top = 1.0625f * (top - 15.0f);
                            if (top < 0.0f) {
                                top = 0.0f;
                            }
                            bottom = 1.0625f * (bottom - 15.0f);
                            if (bottom < 0.0f) {
                                bottom = 0.0f;
                            }
                            GSrender::sInstance->fn_80235178(true,
                                                             fn_800D64E4(0.5f + left),
                                                             fn_800D64E4(0.5f + top),
                                                             fn_800D64E4(0.5f + (right - left)),
                                                             fn_800D64E4(0.5f + (bottom - top)));
                        } else {
                            GSrender::sInstance->fn_80235178(true,
                                                             quad._00 < 0.0f ? 0.0f : quad._00,
                                                             quad._10 < 0.0f ? 0.0f : quad._10,
                                                             quad._04 - quad._00,
                                                             quad._1C - quad._10);
                        }
                        GSrender::sInstance->fn_8023352C(4);
                        fn_800B98FC(GSrender::sInstance, 4.0f + quad._00, 4.0f + quad._10);
                        GXColor1u32(*(u32 *)&shadowColor);
                        GXTexCoord2f32(0.0f, 0.0f);
                        fn_800B98FC(GSrender::sInstance, 4.0f + quad._04, 4.0f + quad._14);
                        GXColor1u32(*(u32 *)&shadowColor);
                        GXTexCoord2f32(1.0f, 0.0f);
                        fn_800B98FC(GSrender::sInstance, 4.0f + quad._08, 4.0f + quad._18);
                        GXColor1u32(*(u32 *)&shadowColor);
                        GXTexCoord2f32(1.0f, texCoords._0[0][1]);
                        fn_800B98FC(GSrender::sInstance, 4.0f + quad._0C, 4.0f + quad._1C);
                        GXColor1u32(*(u32 *)&shadowColor);
                        GXTexCoord2f32(0.0f, texCoords._0[0][1]);
                        GSrender::sInstance->fn_80233580();
                        GScolor<u8> color(0, 0, 0, element->_0c._5 == 0xFF ? element->_0c._5 : element->_0c._5 >> 2);
                        GSrender::sInstance->fn_8023352C(4);
                        fn_800B98FC(GSrender::sInstance, quad._00 - 2.0f, quad._10 - 2.0f);
                        GXColor1u32(*(u32 *)&color);
                        GXTexCoord2f32(0.0f, 0.0f);
                        fn_800B98FC(GSrender::sInstance, quad._04 - 2.0f, quad._14 - 2.0f);
                        GXColor1u32(*(u32 *)&color);
                        GXTexCoord2f32(1.0f, 0.0f);
                        fn_800B98FC(GSrender::sInstance, quad._08 - 2.0f, quad._18 - 2.0f);
                        GXColor1u32(*(u32 *)&color);
                        GXTexCoord2f32(1.0f, texCoords._0[0][1]);
                        fn_800B98FC(GSrender::sInstance, quad._0C - 2.0f, quad._1C - 2.0f);
                        GXColor1u32(*(u32 *)&color);
                        GXTexCoord2f32(0.0f, texCoords._0[0][1]);
                        GSrender::sInstance->fn_80233580();
                        GSrender::sInstance->fn_8023352C(4);
                        fn_800B98FC(GSrender::sInstance, 2.0f + quad._00, quad._10 - 2.0f);
                        GXColor1u32(*(u32 *)&color);
                        GXTexCoord2f32(0.0f, 0.0f);
                        fn_800B98FC(GSrender::sInstance, 2.0f + quad._04, quad._14 - 2.0f);
                        GXColor1u32(*(u32 *)&color);
                        GXTexCoord2f32(1.0f, 0.0f);
                        fn_800B98FC(GSrender::sInstance, 2.0f + quad._08, quad._18 - 2.0f);
                        GXColor1u32(*(u32 *)&color);
                        GXTexCoord2f32(1.0f, texCoords._0[0][1]);
                        fn_800B98FC(GSrender::sInstance, 2.0f + quad._0C, quad._1C - 2.0f);
                        GXColor1u32(*(u32 *)&color);
                        GXTexCoord2f32(0.0f, texCoords._0[0][1]);
                        GSrender::sInstance->fn_80233580();
                        GSrender::sInstance->fn_8023352C(4);
                        fn_800B98FC(GSrender::sInstance, 2.0f + quad._00, 2.0f + quad._10);
                        GXColor1u32(*(u32 *)&color);
                        GXTexCoord2f32(0.0f, 0.0f);
                        fn_800B98FC(GSrender::sInstance, 2.0f + quad._04, 2.0f + quad._14);
                        GXColor1u32(*(u32 *)&color);
                        GXTexCoord2f32(1.0f, 0.0f);
                        fn_800B98FC(GSrender::sInstance, 2.0f + quad._08, 2.0f + quad._18);
                        GXColor1u32(*(u32 *)&color);
                        GXTexCoord2f32(1.0f, texCoords._0[0][1]);
                        fn_800B98FC(GSrender::sInstance, 2.0f + quad._0C, 2.0f + quad._1C);
                        GXColor1u32(*(u32 *)&color);
                        GXTexCoord2f32(0.0f, texCoords._0[0][1]);
                        GSrender::sInstance->fn_80233580();
                        GSrender::sInstance->fn_8023352C(4);
                        fn_800B98FC(GSrender::sInstance, quad._00 - 2.0f, 2.0f + quad._10);
                        GXColor1u32(*(u32 *)&color);
                        GXTexCoord2f32(0.0f, 0.0f);
                        fn_800B98FC(GSrender::sInstance, quad._04 - 2.0f, 2.0f + quad._14);
                        GXColor1u32(*(u32 *)&color);
                        GXTexCoord2f32(1.0f, 0.0f);
                        fn_800B98FC(GSrender::sInstance, quad._08 - 2.0f, 2.0f + quad._18);
                        GXColor1u32(*(u32 *)&color);
                        GXTexCoord2f32(1.0f, texCoords._0[0][1]);
                        fn_800B98FC(GSrender::sInstance, quad._0C - 2.0f, 2.0f + quad._1C);
                        GXColor1u32(*(u32 *)&color);
                        GXTexCoord2f32(0.0f, texCoords._0[0][1]);
                        GSrender::sInstance->fn_80233580();
                        GSrender::sInstance->fn_80235178(false, 0, 0, 640, 480);
                        if (lbl_8047CE18[index]._0_0) {
                            color.r = color.g = color.b = 0x80;
                        } else {
                            color.r = color.g = color.b = 0xFF;
                        }
                        color.a = element->_0c._5;
                        GSrender::sInstance->fn_8023352C(4);
                        fn_800B98FC(GSrender::sInstance, quad._00, quad._10);
                        GXColor1u32(*(u32 *)&color);
                        GXTexCoord2f32(0.0f, 0.0f);
                        fn_800B98FC(GSrender::sInstance, quad._04, quad._14);
                        GXColor1u32(*(u32 *)&color);
                        GXTexCoord2f32(1.0f, 0.0f);
                        fn_800B98FC(GSrender::sInstance, quad._08, quad._18);
                        GXColor1u32(*(u32 *)&color);
                        GXTexCoord2f32(1.0f, texCoords._0[0][1]);
                        fn_800B98FC(GSrender::sInstance, quad._0C, quad._1C);
                        GXColor1u32(*(u32 *)&color);
                        GXTexCoord2f32(0.0f, texCoords._0[0][1]);
                        GSrender::sInstance->fn_80233580();
                    }
                    if (fn_800BA578() != 2) {
                        break;
                    }
                    switch (fn_800E63D0()) {
                        case FALSE:
                            if (fn_800BA7EC(10) == 0 && (fn_800BA7EC(21) == 0 || fn_800E5224(6, 0))) {
                                fn_80059A3C(20, &quad);
                            }
                            break;
                    }
                }
                fn_80253F04(handle, element, 2, 0);
                break;
            case 8:
                if (fn_800E5224(1, lbl_8047CE18[index]._0_7_1)) {
                    fn_80253F04(handle, element, 2, 0);
                }
                break;
            case 9:
                if (!fn_800E5224(1, lbl_8047CE18[index]._0_7_1)) {
                    fn_80253F04(handle, element, 2, 0);
                }
                break;
            case 0:
                fn_80253EDC(handle, element, 6, &quad);
                texCoords._0[3][0] = texCoords._0[1][1] = texCoords._0[0][0] = texCoords._0[0][1] = 0.0f;
                texCoords._0[2][0] = texCoords._0[3][1] = texCoords._0[1][0] = texCoords._0[2][1] = 1.0f;
                fn_80253F04(handle,
                            element,
                            2,
                            fn_8005AC60(0x3F4, textures[fn_800E5224(0, lbl_8047CE18[index]._0_7_1)]));
                fn_80253F04(handle, element, 1, &texCoords);
                if (fn_800BA7EC(5) == 2 && index == fn_800BA7EC(12) + (fn_800BA7EC(11) - 1) * 4) {
                    lbl_8047D0D8[index & 7] = quad;
                } else if (fn_800E644C() == 1 && lbl_8047CE18[index]._0_7_1 == fn_800E64BC(0)) {
                    lbl_8047D0D8[index & 7] = quad;
                }
                break;
            case 28:
                if (!(handle & 0x8000)) {
                    if (fn_800E644C() == 1 && lbl_8047CE18[index]._0_7_1 == fn_800E64BC(0)) {
                        u8 alpha = element->_0c._5;
                        element->_88 |= 1;
                        lbl_8063EEF3 = alpha;
                        lbl_8063EEF2 = index;
                    } else if (fn_800BA7EC(5) == 2 && index == fn_800BA7EC(12) + (fn_800BA7EC(11) - 1) * 4) {
                        u8 alpha = element->_0c._5;
                        element->_88 |= 1;
                        lbl_8063EEF3 = alpha;
                        lbl_8063EEF2 = index;
                    }
                } else {
                    index = lbl_8063EEF2;
                    BOOL selected = fn_800BA7EC(5) == 2 && index == fn_800BA7EC(12) + (fn_800BA7EC(11) - 1) * 4;
                    BOOL own = fn_800E644C() == 1 && lbl_8047CE18[index]._0_7_1 == fn_800E64BC(0);
                    handle &= 0x7FFF;
                    f32 scaleX;
                    f32 scaleY;
                    fn_80253E6C(handle, 5, &scaleX);
                    fn_80253E6C(handle, 6, &scaleY);
                    if (scaleX > 0.5f && scaleY > 0.5f) {
                        break;
                    }
                    if (selected || own) {
                        GScolor<u8> color(0, 0xFF, 0xFF, 0xFF);
                        quad = lbl_8047D0D8[index & 7];
                        fn_800D642C(GSrender::sInstance, true, true, false);
                        fn_80234BF8(GSrender::sInstance, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 100000.0f);
                        fn_802380BC(GSrender::sInstance, fn_8023CF1C(7));
                        GSrender::sInstance->setTexture(0, fn_8005AC60(0x3F4, 0x11E60C00));
                        GSrender::sInstance->setPrimitiveType(GX_QUADS);
                        f32 wave = 0.5f * (1.0f + cosf(0.017453292f * (360.0f * time / 1000.0f)));
                        color.a = lbl_8063EEF3;
                        color.g = 255.0f * (0.6f + 0.335f * wave);
                        color.b = 255.0f * (0.64f + 0.36f * wave);
                        GSrender::sInstance->fn_8023352C(4);
                        fn_800B98FC(GSrender::sInstance, quad._00, quad._10);
                        GXColor1u32(*(u32 *)&color);
                        GXTexCoord2f32(0.0f, 0.0f);
                        fn_800B98FC(GSrender::sInstance, quad._04, quad._14);
                        GXColor1u32(*(u32 *)&color);
                        GXTexCoord2f32(1.0f, 0.0f);
                        fn_800B98FC(GSrender::sInstance, quad._08, quad._18);
                        GXColor1u32(*(u32 *)&color);
                        GXTexCoord2f32(1.0f, 1.0f);
                        fn_800B98FC(GSrender::sInstance, quad._0C, quad._1C);
                        GXColor1u32(*(u32 *)&color);
                        GXTexCoord2f32(0.0f, 1.0f);
                        GSrender::sInstance->fn_80233580();
                    }
                }
                break;
            case 3:
                texCoords._0[3][0] = texCoords._0[1][1] = texCoords._0[0][0] = texCoords._0[0][1] = 0.0f;
                texCoords._0[2][0] = texCoords._0[3][1] = texCoords._0[1][0] = texCoords._0[2][1] = 1.0f;
                switch (fn_800E5224(2, lbl_8047CE18[index]._0_7_1)) {
                    case 0:
                    case 1: texture = fn_8005AC60(0x3F4, 0x27940C00); break;
                    case 2:
                    case 3: texture = fn_8005AC60(0x3F4, 0x0BE00C00); break;
                }
                fn_80253F04(handle, element, 2, texture);
                fn_80253F04(handle, element, 1, &texCoords);
                break;
            case 27: slot++;
            case 25: slot++;
            case 23: slot++;
            case 21: slot++;
            case 19: slot++;
            case 17: {
                BOOL dim = FALSE;
                Unk80058EA0_1FC *member = fn_800E5DEC(slot, lbl_8047CE18[index]._0_7_1);
                if (fn_80056BD4(member->boxMon()) && member->_8a_7 &&
                    (index != fn_800BA7EC(11) || slot != fn_800BA7EC(12) || fn_800BA7EC(10) == 0)) {
                    texture = fn_8005CB24(member->boxMon(), 0, &texCoords);
                    if (member->_88 == -1 && !fn_800E5224(2, lbl_8047CE18[index]._0_7_1) && !fn_800E63D0()) {
                        dim = TRUE;
                    }
                } else {
                    texture = fn_8005CB24(NULL, 0, &texCoords);
                    element->_0c._5 = element->_0c._5 / 2u;
                }
                fn_80253F04(handle, element, 2, texture);
                fn_80253F04(handle, element, 1, &texCoords);
                if (dim) {
                    element->_0c._2 = 0.5f * element->_0c._2;
                    element->_0c._3 = 0.5f * element->_0c._3;
                    element->_0c._4 = 0.5f * element->_0c._4;
                }
                if (fn_800BA578() == 2) {
                    fn_80253EDC(handle, element, 6, &quad);
                    fn_80059A3C(slot + 21, &quad);
                }
                break;
            }
            case 16: slot++;
            case 15: slot++;
            case 14: slot++;
            case 13: slot++;
            case 12: slot++;
            case 11:
                if (slot == fn_800BA7EC(12) && index == fn_800BA7EC(11) && fn_800BA7EC(10) != 0) {
                    texture = fn_8005AC60(0x3F4, 0x11E70C00);
                    texCoords._0[3][0] = texCoords._0[1][1] = texCoords._0[0][0] = texCoords._0[0][1] = 0.0f;
                    texCoords._0[2][0] = texCoords._0[3][1] = texCoords._0[1][0] = texCoords._0[2][1] = 1.0f;
                    fn_80253F04(handle, element, 2, texture);
                    fn_80253F04(handle, element, 1, &texCoords);
                    f32 wave = 0.5f * (1.0f + cosf(0.017453292f * (360.0f * time / 1000.0f)));
                    element->_0c._2 = 0;
                    element->_0c._3 = 255.0f * (0.6f + 0.335f * wave);
                    element->_0c._4 = 255.0f * (0.64f + 0.36f * wave);
                }
                break;
        }
    }
}

// TODO Third callback of the layout 14.
void fn_800D6550(s16 handle, Unk802540F8 *element) {
    int k = 0;
    int type;
    u16 str[4];
    Unk8005AF78 texCoords;
    Unk802540F8_38 quad;
    void *res;
    u8 id;
    switch (fn_800BA7EC(9)) {
        case 0xF:  break;
        case 0x10: k = 1; break;
        case 0x11: k = 2; break;
        case 0x12: k = 3; break;
    }
    id = lbl_8047CE18[k + fn_800BA7EC(0) * 4]._0_7_1;
    fn_80253EDC(handle, element, 3, &type);
    switch (type) {
        case 1:
            texCoords._0[3][0] = 1.0f;
            texCoords._0[0][0] = 1.0f;
            texCoords._0[2][0] = 0.0f;
            texCoords._0[1][0] = 0.0f;
            texCoords._0[1][1] = 0.0f;
            texCoords._0[0][1] = 0.0f;
            texCoords._0[3][1] = 1.0f;
            texCoords._0[2][1] = 1.0f;
            switch (fn_800E5224(2, id)) {
                case 0:
                case 1: res = fn_8005AC60(0x3F4, 0x27BE0C00); break;
                case 2:
                case 3: res = fn_8005AC60(0x3F4, 0x27BD0C00); break;
            }
            fn_80253F04(handle, element, 2, res);
            fn_80253F04(handle, element, 1, &texCoords);
            break;
        case 2:
            fn_80253EDC(handle, element, 6, &quad);
            fn_802501AC(fn_802502F4(0x2D3A),
                        2,
                        quad._00,
                        quad._10,
                        quad._04 - quad._00,
                        quad._18 - quad._10,
                        element->_0c._5);
            break;
        case 4:
            fn_80253EDC(handle, element, 6, &quad);
            fn_802501AC(fn_802502F4(0x2D3B),
                        2,
                        quad._00,
                        quad._10,
                        quad._04 - quad._00,
                        quad._18 - quad._10,
                        element->_0c._5);
            break;
        case 9:
            fn_80253EDC(handle, element, 6, &quad);
            fn_802501AC(fn_802502F4(0x2D3D),
                        2,
                        quad._00,
                        quad._10,
                        quad._04 - quad._00,
                        quad._18 - quad._10,
                        element->_0c._5);
            break;
        case 7:
            fn_80253EDC(handle, element, 6, &quad);
            fn_802501AC(fn_802502F4(0x2D3C),
                        2,
                        quad._00,
                        quad._10,
                        quad._04 - quad._00,
                        quad._18 - quad._10,
                        element->_0c._5);
            break;
        case 12:
            fn_80253EDC(handle, element, 6, &quad);
            fn_802501AC(fn_802502F4(0x2D3E),
                        2,
                        quad._00,
                        quad._10,
                        quad._04 - quad._00,
                        quad._18 - quad._10,
                        element->_0c._5);
            break;
        case 3:
            fn_80253EDC(handle, element, 6, &quad);
            fn_802501AC(fn_800E5630(9, 0, id),
                        1,
                        quad._00,
                        quad._10,
                        quad._04 - quad._00,
                        quad._18 - quad._10,
                        element->_0c._5);
            break;
        case 5: {
            const u16 *p = fn_800E5630(0xA, 0, id);
            const u16 *q = fn_800E5630(0xB, 0, id);
            u16 n;
            int x, y;
            fn_80253EDC(handle, element, 6, &quad);
            x = quad._00;
            y = quad._10;
            if (p[0] == 0x3F || p[0] == 0xFF1F) {
                fn_80250134(0x552C, x, y, 0, 0, element->_0c._5);
                break;
            }
            if (p[0] < 0xFF10) {
                if (p[1] != 0) {
                    n = (p[0] - 0x30) * 10 + p[1] - 0x30;
                } else {
                    n = p[0] - 0x30;
                }
            } else {
                if (p[1] != 0) {
                    n = (p[0] - 0xFF10) * 10 + (p[1] - 0xFF10);
                } else {
                    n = p[0] - 0xFF10;
                }
            }
            str[3] = 0;
            str[2] = 0;
            str[1] = 0;
            if (q[0] < 0xFF10) {
                str[0] = q[0];
                str[1] = q[1];
            } else {
                str[0] = q[0] - 0xFEE0;
                if (q[1] != 0) {
                    str[1] = q[1] - 0xFEE0;
                }
            }
            fn_8015C308(0xF, str);
            fn_80250134(0x3F9, x, y, 0, 0, element->_0c._5);
            x += (u16)fn_80250398(0x3F9, 1, 0);
            x += fn_80058BFC(x, y, element->_0c._5);
            fn_80250134(fn_80058BCC(n), x, y, 0, 0, element->_0c._5);
            break;
        }
        case 8:
            fn_80253EDC(handle, element, 6, &quad);
            fn_8015C308(0x17, reinterpret_cast<const void *>(fn_800E5AD0(id)->_548._a0));
            fn_80250134(0x2D42, quad._00, quad._10, quad._04 - quad._00, quad._18 - quad._10, element->_0c._5);
            break;
        case 10:
            fn_80253EDC(handle, element, 6, &quad);
            fn_802501AC(fn_800E5630(0xC, 0, id),
                        2,
                        quad._00,
                        quad._10,
                        quad._04 - quad._00,
                        quad._18 - quad._10,
                        element->_0c._5);
            break;
        case 11:
            fn_80253EDC(handle, element, 6, &quad);
            fn_802501AC(fn_800E5630(0xD, 0, id),
                        2,
                        quad._00,
                        quad._10,
                        quad._04 - quad._00,
                        quad._18 - quad._10,
                        element->_0c._5);
            break;
        case 13:
            fn_80253EDC(handle, element, 6, &quad);
            fn_802501AC(fn_800E5630(0xE, 0, id),
                        2,
                        quad._00,
                        quad._10,
                        quad._04 - quad._00,
                        quad._18 - quad._10,
                        element->_0c._5);
            break;
    }
}

// TODO Third callback of the layout 13.
void fn_800D6DA8(s16 handle, Unk802540F8 *element) {
    int type;
    s8 x, y, z;
    fn_80253EDC(handle, element, 3, &type);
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
            fn_80253EDC(handle, element, 6, &lbl_80416AB8[1]);
            fn_80059A3C(0x14, &lbl_80416AB8[1]);
            break;
        case 10:
            fn_80253EDC(handle, element, 6, &lbl_80416AB8[2]);
            if (x > 1 || x == 0) {
                fn_80059A3C(0x15, &lbl_80416AB8[2]);
            }
            break;
        case 11:
            fn_80253EDC(handle, element, 6, &lbl_80416AB8[3]);
            if (x > 2 || x == 0) {
                fn_80059A3C(0x16, &lbl_80416AB8[3]);
            }
            break;
        case 12:
            fn_80253EDC(handle, element, 6, &lbl_80416AB8[4]);
            if (x == 0) {
                fn_80059A3C(0x17, &lbl_80416AB8[4]);
            }
            break;
    }
}

// TODO Third callback of the layout 26.
void fn_800D6F90(s16 handle, Unk802540F8 *element) {
    int type;
    Unk802540F8_38 quad;
    u32 col;
    fn_80253EDC(handle, element, 3, &type);
    switch (type) {
        case 4:
            if ((fn_800BA7EC(4) & 1) && fn_80162A90(0x18) != 1) {
                element->_0c._4 = 0x80;
                element->_0c._3 = 0x80;
                element->_0c._2 = 0x80;
            }
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(0xD, &quad);
            break;
        case 6:
            if ((fn_800BA7EC(4) & 2) && fn_80162A90(0x18) != 2) {
                element->_0c._4 = 0x80;
                element->_0c._3 = 0x80;
                element->_0c._2 = 0x80;
            }
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(0xE, &quad);
            break;
        case 8:
            switch (fn_800E644C()) {
                case 0:
                case 2:
                    if (fn_80162A90(0x261) != 2) {
                        fn_80253F04(handle, element, 2, 0);
                        return;
                    }
            }
            if ((fn_800BA7EC(4) & 4) && fn_80162A90(0x18) != 3) {
                element->_0c._4 = 0x80;
                element->_0c._3 = 0x80;
                element->_0c._2 = 0x80;
            }
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(0xF, &quad);
            break;
        case 5:
            fn_80253EDC(handle, element, 6, &quad);
            if ((fn_800BA7EC(4) & 1) && fn_80162A90(0x18) != 1) {
                col = 0x40404000 | element->_0c._5;
            } else {
                col = 0xFFFFFF00 | element->_0c._5;
            }
            fn_80250134(0x2CF6, quad._00, quad._10, quad._04 - quad._00, quad._18 - quad._10, col);
            break;
        case 7:
            fn_80253EDC(handle, element, 6, &quad);
            if ((fn_800BA7EC(4) & 2) && fn_80162A90(0x18) != 2) {
                col = 0x40404000 | element->_0c._5;
            } else {
                col = 0xFFFFFF00 | element->_0c._5;
            }
            fn_80250134(0x2CF7, quad._00, quad._10, quad._04 - quad._00, quad._18 - quad._10, col);
            break;
        case 9:
            switch (fn_800E644C()) {
                case 0:
                case 2:
                    if (fn_80162A90(0x261) != 2) {
                        fn_80253F04(handle, element, 2, 0);
                        return;
                    }
            }
            fn_80253EDC(handle, element, 6, &quad);
            if ((fn_800BA7EC(4) & 4) && fn_80162A90(0x18) != 3) {
                col = 0x40404000 | element->_0c._5;
            } else {
                col = 0xFFFFFF00 | element->_0c._5;
            }
            fn_80250134(0x2CF8, quad._00, quad._10, quad._04 - quad._00, quad._18 - quad._10, col);
            break;
        case 10:
            if (fn_80162A90(0x18) != 1) {
                fn_80253F04(handle, element, 2, 0);
            }
            break;
        case 11:
            if (fn_80162A90(0x18) != 2) {
                fn_80253F04(handle, element, 2, 0);
            }
            break;
        case 12:
            if (fn_80162A90(0x18) != 3) {
                fn_80253F04(handle, element, 2, 0);
            }
            break;
    }
}

// TODO Third callback of the layout 9.
void fn_800D740C(s16 handle, Unk802540F8 *element) {
    Unk8005AF78 texCoords;
    Unk802540F8_38 quad;
    int type;
    fn_80253EDC(handle, element, 3, &type);
    fn_80253EDC(handle, element, 6, &quad);
    switch (type) {
        case 0:
            lbl_80416B58 = quad;
            if (5.0f == quad._00 && 5.0f == quad._10) {
                fn_80253F04(handle, element, 2, 0);
            } else {
                u8 x = lbl_8047CE18[fn_800BA7EC(0xB)]._0_7_1;
                BoxPokemon *boxMon = fn_800E5DEC(fn_800BA7EC(0xC), x)->boxMon();
                fn_80253F04(handle, element, 2, fn_8005CB24(boxMon, 0, &texCoords));
                fn_80253F04(handle, element, 1, &texCoords);
            }
            break;
        case 1:
            if (quad._00 <= 5.0f && quad._10 <= 5.0f) {
                fn_80253F04(handle, element, 2, 0);
            }
            break;
    }
}

// TODO Third callback of the layout 27.
void fn_800D755C(s16 handle, Unk802540F8 *element) {
    int type;
    Unk802540F8_38 quad;
    fn_80253EDC(handle, element, 3, &type);
    switch (type) {
        case 1:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(1, &quad);
            break;
        case 2:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(2, &quad);
            break;
    }
}

// TODO The BoxPokemon before or after index in the record that is chosen, without the empty places and the eggs.
// fn_800CACF8 gives it to fn_800F9404.
BoxPokemon *fn_800D75FC(BoxPokemon *boxMon, u32 *index, BOOL previous) {
    u32 i = *index;
    BoxPokemon *other;
    u8 k = fn_800BA7EC(0) * 4 + (3 - (0x12 - fn_800BA7EC(9)));
    if (previous) {
        do {
            if (i == 0) {
                i = 6;
            }
            i--;
            other = fn_800E5DEC(i, lbl_8047CE18[k]._0_7_1)->boxMon();
        } while (!fn_80056BD4(other) || fn_80056E2C(other));
        *index = i;
        return other;
    } else {
        do {
            i++;
            if (i == 6) {
                i = 0;
            }
            other = fn_800E5DEC(i, lbl_8047CE18[k]._0_7_1)->boxMon();
        } while (!fn_80056BD4(other) || fn_80056E2C(other));
        *index = i;
        return other;
    }
}

// TODO Sets Unk8047CE18::_0_0 of the records that the rules of the battle do not allow. Called by fn_800C5968.
void fn_800D7704() {
    u16 species[6];
    u16 item[6];
    u8 lv[6];
    Unk8011C974 *r;
    u8 maxLv;
    u8 minLv;
    u8 i;
    Unk80058EA0_1FC *p;
    int ok;
    u8 k;
    u8 j;
    u8 n;
    u8 count;
    u8 t;
    int sum;
    u32 need;
    u16 flags;
    r = fn_8011C974();
    if (r->_000c == 0 && r->_0010 == 0x3F0) {
        return;
    }
    flags = 0;
    n = fn_800BA7EC(1);
    for (t = 0; t < n; t++) {
        maxLv = 0;
        minLv = 100;
        ok = 1;
        sum = 0;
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
                sum += l; // The original does not use this sum.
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
            } else if (m == 0xB) {
                need = (r->_0008 == 2) ? 1 : 2;
            }
            if (m == 0xD || m == 7) {
                flags = 0x1800;
            }
        } else {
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
                default: need = (u8)r->_008a._06; break;
            }
            for (j = 0; j < 6; j++) {
                for (k = 5; k > j; k--) {
                    if (lv[k - 1] > lv[k]) {
                        u8 tmp = lv[k];
                        lv[k] = lv[k - 1];
                        lv[k - 1] = tmp;
                    }
                }
            }
            c = 0;
            for (k = 0, sum = 0; k < 6; k++) {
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
            for (i = 0; i < 6; i++) {
                p = fn_800E5DEC(i, lbl_8047CE18[t]._0_7_1);
                if (p->_8a_7 && fn_80056BD4(p->boxMon()) && !fn_80056E2C(p->boxMon())) {
                    if (flags & 0x800) {
                        for (j = 0; j < 6; j++) {
                            if (j != i && species[j] == BoxPokemon_GetValue(p->boxMon(), MON_DATA_SPECIES, NULL)) {
                                lbl_8047CE18[t]._0_0 = 1;
                                break;
                            }
                        }
                    }
                    if (flags & 0x1000) {
                        for (j = 0; j < 6; j++) {
                            if (j != i && item[j] != 0 &&
                                item[j] == BoxPokemon_GetValue(p->boxMon(), MON_DATA_HELD_ITEM, NULL)) {
                                lbl_8047CE18[t]._0_0 = 1;
                                break;
                            }
                        }
                    }
                }
            }
        }
        if (count < (u8)need || count == 0) {
            lbl_8047CE18[t]._0_0 = 1;
        }
        if (fn_800E644C() == 1 && lbl_8047CE18[t]._0_7_1 == fn_800E64BC(0)) {
            lbl_8047CE18[t]._0_0 = 1;
        }
    }
}

// TODO The buttons of fn_80059A6C.
u32 fn_800D7BF8(u32 flags, int arg1) {
    Unk8011C974 *f = fn_8011C974();
    int r = 0;
    if (fn_80162A90(0x261) == 2 && f->_0000_24 && fn_80162A90(0x265) != 0) {
        r = 1;
    }
    return fn_80059A6C(flags, arg1, r, 1);
}
