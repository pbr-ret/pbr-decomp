#include ".unsorted/800559D4.hpp"

#include ".unsorted/8000ADC0.hpp"
#include ".unsorted/80055504.hpp"
#include ".unsorted/800598F8.hpp"
#include ".unsorted/8005A588.hpp"
#include ".unsorted/8005B4A4.hpp"
#include ".unsorted/800AA470.hpp"
#include ".unsorted/800E4234.hpp"
#include ".unsorted/800E96C4.hpp"
#include ".unsorted/800F8AC4.hpp"
#include ".unsorted/80104354.hpp"
#include ".unsorted/8011C974.hpp"
#include ".unsorted/8011E1FC.hpp"
#include ".unsorted/80131CF0.hpp"
#include ".unsorted/8013A930.hpp"
#include ".unsorted/801581B8.hpp"
#include ".unsorted/80158E50.hpp"
#include ".unsorted/8015D390.hpp"
#include ".unsorted/80162784.hpp"
#include ".unsorted/80163674.hpp"
#include ".unsorted/80164CE8.hpp"
#include ".unsorted/80176EB4.hpp"
#include ".unsorted/801E07E8.hpp"
#include ".unsorted/80226364.hpp"
#include ".unsorted/80249D38.hpp"
#include ".unsorted/80250F18.hpp"
#include ".unsorted/80253FEC.hpp"
#include ".unsorted/8038F1CC.hpp"
#include "gs/GScache.hpp"
#include "gs/GSfile.hpp"
#include "gs/GSfsys.hpp"
#include "gs/GShierarchyModule.hpp"
#include "gs/GSinput.hpp"
#include "gs/GSmem.hpp"
#include "gs/GSobject.hpp"
#include "gs/GSrender.hpp"
#include "gs/GSscene.hpp"
#include "gs/GSthread.hpp"
#include "gs/render/GSrenderTarget.hpp"
#include "gs/render/GStexture.hpp"
#include "gs/scene/GScamera.hpp"
#include "main.hpp"

#include <cstring>
#include <revolution/os/OSFastCast.h>
#include <revolution/sc.h>

#include "common.hpp"

// size: 0x8
struct Unk803FB838 {
    /* 0x0 */ u32 _0;
    /* 0x4 */ u32 _4;
};

// TODO A method of GSrenderTarget that its header does not declare yet.
extern "C" u32 fn_8023B330(GSrenderTarget *target, u32 key);

extern f32 lbl_8063D988;

// Archive and files of the startup images, indexed by fn_80058B10.
/* 0x803FB820 */ const u32 lbl_803FB820[] = {0x4B0, 0x4B2, 0x4B4, 0x4B1, 0x4B3, 0x4B5};
/* 0x803FB838 */ const Unk803FB838 lbl_803FB838[] = {
    {0x2B180C00, 0x2B170C00},
    {0x2B200C00, 0x2B1F0C00},
    {0x2B1C0C00, 0x2B1B0C00},
    {0x2B1A0C00, 0x2B190C00},
    {0x2B1E0C00, 0x2B1D0C00},
    {0x2B220C00, 0x2B210C00},
};
/* 0x803FB868 */ const u32 lbl_803FB868[] = {0x2B230C00, 0x2B230C00, 0x2B230C00, 0x2B230C00, 0x2B230C00, 0x2B230C00};

// Archives indexed by the argument of fn_8005983C and by fn_80058BA4.
/* 0x803FB880 */ const u32 lbl_803FB880[][5] = {
    {0x5F0, 0x5F2, 0x5F4, 0x5F1, 0x5F3},
    {0x5FA, 0x5FC, 0x5FE, 0x5FB, 0x5FD},
    {0x5E6, 0x5E8, 0x5EA, 0x5E7, 0x5E9},
    {0x4E2, 0x4E4, 0x4E6, 0x4E3, 0x4E5},
};

/* 0x80475618 */ Unk8063D4A0 lbl_80475618;
/* 0x8063D4A0 */ Unk8063D4A0 *lbl_8063D4A0 = &lbl_80475618;
/* 0x8063EB6E */ u8 lbl_8063EB6E;

// TODO Loads a pair of message files from an fsys archive; inlined in fn_80058778.
static inline void fn_80058778Inline(u32 fsysId, u32 fileId0, u32 fileId1) {
    u32 size;
    GSfsys::loadFsys(fsysId);
    size = GScache::getCachedFileSize(fsysId, fileId0);
    memcpy(lbl_8063E908, GScache::getCachedFile(fsysId, fileId0), size);
    size = GScache::getCachedFileSize(fsysId, fileId1);
    memcpy(lbl_8063E90C, GScache::getCachedFile(fsysId, fileId1), size);
    GSfsys::fn_80249890(fsysId);
    GScache::freeFsysCacheEntries(fsysId);
    fn_8025005C(lbl_8063E908);
    fn_8025006C(lbl_8063E90C);
}

// TODO Initializes the game systems: threads, layouts and the three objects of fn_80253C38.
void fn_800559D4() {
    lbl_8063D4A0->_0000 = 0;
    lbl_8063D4A0->_0008.b31 = 0;
    lbl_8063D4A0->_0008.b30 = 0;
    lbl_8063D4A0->_0008.b29 = 0;
    lbl_8063D4A0->_0008.b28 = 0;
    lbl_8063D4A0->_0008.b27 = 1;
    lbl_8063D4A0->_0008.b26 = 0;
    lbl_8063D4A0->_0020 = NULL;
    lbl_8063D4A0->_001c = NULL;
    lbl_8063D4A0->_0008.b3 = 0;
    lbl_8063D4A0->_0008.b23 = 0;
    lbl_8063D4A0->_0008.b22 = 0;
    lbl_8063D4A0->_0008.b20 = 0;
    lbl_8063D4A0->_0008.b19 = 0;
    lbl_8063D4A0->_0008.b11 = 0;
    lbl_8063D4A0->_0008.b6 = 0;
    lbl_8063D4A0->_1081 = 0;
    lbl_8063D4A0->_107c = 0;
    lbl_8063D4A0->_1080 = 0;
    lbl_8063D4A0->_0008.b3 = 1;
    lbl_8063D4A0->_0008.b23 = 1;
    GSthreadManager::sInstance->createThread(0x9fc78, fn_8005757C, NULL, 0x2000, 8, 1);
    fn_8005C9A8(0x80);
    fn_8005C9B8(0x60);
    fn_8005A588();
    GSfsys::loadFsys(0xe);
    fn_80055504();
    GSthreadManager::sInstance->createThread(0x9fbf1, fn_80055EDC, NULL, 0x2000, 8, 1);
    GSthreadManager::sInstance->createThread(0xa2c2a, fn_8005606C, NULL, 0x2000, 8, 1);
    GSthreadManager::sInstance->createThread(0x9fbfd, fn_80056120, NULL, 0x2000, 8, 1);
    fn_8005A450();
    fn_80055EB4(0);
    fn_800AA470();
    fn_800F8B04();
    fn_80104354();
    fn_800E9740();
    fn_800E4320();
    fn_8011E1FC();
    fn_8013A930();
    fn_80131CF0();
    fn_801581B8();
    fn_80162790();
    fn_8016281C(0);
    fn_8016281C(1);
    fn_8016281C(2);
    fn_8016281C(3);
    lbl_8063D4A0->_1040 = fn_80055D98(0xe, 0x1d571a00);
    lbl_8063D4A0->_1044 = fn_80253C38(lbl_8063D4A0->_1040, NULL, NULL, fn_800564CC, -1, 1, TRUE, 0);
    fn_80253DB0(lbl_8063D4A0->_1044, 1, 0);
    fn_80253DF0(lbl_8063D4A0->_1044, 9, 3);
    lbl_8063D4A0->_1048 = fn_80055D98(0xe, 0x21881a00);
    lbl_8063D4A0->_104c = fn_80253C38(lbl_8063D4A0->_1048, fn_8005654C, fn_800565BC, fn_80056630, -1, 1, TRUE, 0);
    fn_80253DB0(lbl_8063D4A0->_104c, 0, 0);
    fn_80253DF0(lbl_8063D4A0->_104c, 9, 2);
    lbl_8063D4A0->_1050 = fn_80055D98(0xe, 0x23881a00);
    lbl_8063D4A0->_1054 = fn_80253C38(lbl_8063D4A0->_1050, fn_800568C0, fn_8005694C, fn_80056978, -1, 1, TRUE, 0);
    fn_80253DB0(lbl_8063D4A0->_1054, 0, 0);
    fn_80253DF0(lbl_8063D4A0->_1054, 9, 2);
    fn_80161164();
}

// TODO Name
void fn_80055D94() {
    fn_8005C9C8();
}

// TODO Copies a cached file into a new block of heap 2.
void *fn_80055D98(u32 fsysId, u32 fileId) {
    u32 size = GScache::getCachedFileSize(fsysId, fileId);
    void *block = GSmem::allocFromHeapAlignedTop(gUnkHeap2, (size + 0x1f) & ~0x1f, 0x20);
    memcpy(block, GScache::getCachedFile(fsysId, fileId), size);
    return block;
}

// TODO Allocates a block of heap 2, rounded up to 32 bytes.
void *fn_80055E1C(u32 size) {
    return GSmem::allocFromHeap(gUnkHeap2, (size + 0x1f) & ~0x1f);
}

// TODO Frees a block of heap 2.
void fn_80055E30(void *block) {
    GSmem::freeToHeap(gUnkHeap2, block);
}

// TODO Frame time from _0000, 0 while paused (home menu and others).
f32 fn_80055E3C() {
    if (fn_801E07E8()) {
        return 0.0f;
    }
    if (fn_80007084()) {
        return 0.0f;
    }
    if (GSrender::sInstance->getHomeMenuActive()) {
        return 0.0f;
    }
    return lbl_8063D4A0->_0000 / 1000.0f / 1000.0f;
}

// TODO Lets fn_80055EDC call fn_800561B0 every frame.
void fn_80055EB4(BOOL arg0) {
    lbl_8063D4A0->_0008.b31 = arg0;
}

// TODO Asks the second worker thread to call fn_80101C18.
void fn_80055EC8() {
    lbl_8063D4A0->_0008.b28 = 1;
}

// TODO Thread measuring the frame time and running the two countdowns.
void *fn_80055EDC(void *) {
    OSTime lastTime;
    int lastSeconds;
    lastTime = OSGetTime();
    lastSeconds = 0;
    OSInitFastCast();
    while (TRUE) {
        lbl_8063D4A0->_0000 = OSTicksToMicroseconds((u64)(OSGetTime() - lastTime));
        lastTime = OSGetTime();
        if (lbl_8063D4A0->_0008.b31) {
            fn_800561B0();
        }
        if (!lbl_8063D4A0->_0008.b5 && lbl_8063D4A0->_0008.b10 && lbl_8063D4A0->_1088 < lbl_8063D4A0->_108c) {
            lbl_8063D4A0->_1088 += fn_80055E3C();
        }
        if (!lbl_8063D4A0->_0008.b4 && lbl_8063D4A0->_0008.b8 && lbl_8063D4A0->_1090 < lbl_8063D4A0->_1094) {
            int seconds;
            lbl_8063D4A0->_1090 += fn_80055E3C();
            seconds = lbl_8063D4A0->_1094 - lbl_8063D4A0->_1090;
            if ((u16)seconds <= 5 && (u16)lastSeconds != (u16)seconds && (u16)seconds != 0) {
                lastSeconds = seconds;
                fn_8000B170(0x234, 0, 1.0f);
            }
        }
        GSthreadManager::sInstance->sleepCurrentThread();
    }
}

// TODO Worker thread serving the requests of flag bits 30 and 29.
void *fn_8005606C(void *) {
    OSInitFastCast();
    while (TRUE) {
        if (lbl_8063D4A0->_0008.b30) {
            fn_80226700(lbl_8063F640, lbl_8063D4A0->_0010);
            fn_80226A68(lbl_8063F640);
            *lbl_8063D4A0->_0014 = lbl_8063D4A0->_0018;
            lbl_8063D4A0->_0008.b30 = 0;
        }
        if (lbl_8063D4A0->_0008.b29) {
            fn_8022673C(lbl_8063F640);
            lbl_8063D4A0->_0008.b29 = 0;
        }
        GSthreadManager::sInstance->sleepCurrentThread();
    }
}

// TODO Worker thread serving the requests of flag bits 28 and 26.
void *fn_80056120(void *) {
    OSInitFastCast();
    while (TRUE) {
        if (lbl_8063D4A0->_0008.b28) {
            fn_80101C18();
            lbl_8063D4A0->_0008.b28 = 0;
        }
        if (lbl_8063D4A0->_0008.b26) {
            fn_800576AC();
            lbl_8063D4A0->_0008.b26 = 0;
        }
        GSthreadManager::sInstance->sleepCurrentThread();
    }
}

// TODO Advances the value of fn_8015F758 by one frame.
void fn_800561B0() {
    f64 value = fn_8015F7A0();
    fn_8015F758(value + fn_80055E3C());
}

// TODO Puts object _1044 in state 2 unless it already is.
void fn_800561E8() {
    if (fn_80253DE0(lbl_8063D4A0->_1044) != 2) {
        fn_80253DB0(lbl_8063D4A0->_1044, 2, 0);
    }
}

// TODO Puts object _1044 back in state 0 when fn_80253DE0 is set.
void fn_80056230() {
    if (fn_80253DE0(lbl_8063D4A0->_1044)) {
        fn_80253DB0(lbl_8063D4A0->_1044, 0, 0);
    }
}

// TODO Same as fn_800561E8.
void fn_80056274() {
    if (fn_80253DE0(lbl_8063D4A0->_1044) != 2) {
        fn_80253DB0(lbl_8063D4A0->_1044, 2, 0);
    }
}

// TODO Puts object _1044 in state 0.
void fn_800562BC() {
    fn_80253DB0(lbl_8063D4A0->_1044, 0, 0);
}

// TODO Puts object _1044 in state 5.
void fn_800562D0() {
    fn_80253DB0(lbl_8063D4A0->_1044, 5, 0);
}

// TODO Puts object _1044 in state 4.
void fn_800562E4() {
    fn_80253DB0(lbl_8063D4A0->_1044, 4, 0);
}

// TODO Whether object _1044 is in state 3.
u32 fn_800562F8() {
    return fn_80253DD0(lbl_8063D4A0->_1044) == 3;
}

// TODO Puts object _1044 in state 1.
void fn_80056330() {
    fn_80253DB0(lbl_8063D4A0->_1044, 1, 0);
}

// TODO Puts object _1044 in state 3.
void fn_80056344() {
    fn_80253DB0(lbl_8063D4A0->_1044, 3, 0);
}

// TODO Sets the options read by the callbacks of object _104c.
void fn_80056358(BOOL arg0, BOOL arg1, BOOL arg2, u32 arg3, BOOL arg4) {
    lbl_8063D4A0->_0008.b22 = arg0;
    lbl_8063D4A0->_0008.b21 = arg1;
    lbl_8063D4A0->_0008.b20 = arg2;
    lbl_8063D4A0->_0008.b18_15 = arg3;
    lbl_8063D4A0->_0008.b19 = arg4;
    lbl_8063D4A0->_000c.b31 = lbl_8063D4A0->_000c.b30 = 0;
}

// TODO Option of fn_800568C0.
void fn_800563CC(BOOL arg0) {
    lbl_8063D4A0->_0008.b6 = arg0;
}

// TODO Option of fn_800568C0, used when the one of fn_800563CC is set.
void fn_800563E0(u8 arg0) {
    lbl_8063D4A0->_1081 = arg0;
}

// TODO Plays a sound with fn_8000B170; without arg1, only when fn_8000B4C0 does not report it as playing.
void fn_800563EC(s32 soundId, BOOL arg1) {
    if (arg1) {
        fn_8000B170(soundId, 0, 1.0f);
    } else if (fn_8000708C() && !fn_8000B4C0(soundId)) {
        fn_8000B170(soundId, 0, 1.0f);
    }
}

// TODO Name
void fn_80056458(BOOL arg0) {
    if (arg0) {
        fn_8000B570(0.5f + 10.0f * lbl_8063D988);
    } else {
        fn_8000B570(0);
    }
}

// TODO Sets the message sent by fn_8005650C.
void fn_800564AC(u32 message) {
    lbl_8063D4A0->_1084 = message;
}

// TODO Sets the message that fn_800564CC sends once.
void fn_800564B8(u8 arg0, u32 message) {
    lbl_8063D4A0->_1080 = arg0;
    lbl_8063D4A0->_107c = message;
}

// TODO Callback of object _1044; sends the pending request of _107c.
void fn_800564CC(s16, Unk802540F8 *) {
    if (lbl_8063D4A0->_107c) {
        fn_8015C4F4(lbl_8063D4A0->_1080, lbl_8063D4A0->_107c);
        lbl_8063D4A0->_107c = 0;
    }
}

// TODO Sends the message of fn_800564AC.
void fn_8005650C() {
    u32 message = lbl_8063D4A0->_1084;
    if (message) {
        fn_8015C4F4(9, message);
    }
}

// TODO Makes fn_80056630 move its elements 2 and 3 down once.
void fn_80056528() {
    lbl_8063D4A0->_000c.b31 = lbl_8063D4A0->_000c.b30 = 1;
}

// TODO Callback of object _104c.
void fn_8005654C(s16) {
    if (lbl_8063D4A0->_0008.b22) {
        lbl_8063D4A0->_1058 = fn_80164BA8();
    }
    if (lbl_8063D4A0->_0008.b19) {
        if (!fn_80164D78() && fn_80164DA8() == 1) {
            lbl_8063D4A0->_0008.b19 = 0;
        }
    }
}

// TODO Second callback of object _104c.
void fn_800565BC(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 2:
            if (!lbl_8063D4A0->_0008.b20) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
    }
}

// TODO Third callback of object _104c.
void fn_80056630(s16 handle, Unk802540F8 *element) {
    s32 id;
    f32 corners[8];
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 3:
            if (lbl_8063D4A0->_000c.b31) {
                element->_38[4] += 28.0f;
                element->_38[5] += 28.0f;
                element->_38[6] += 28.0f;
                element->_38[7] += 28.0f;
                lbl_8063D4A0->_000c.b31 = 0;
            }
            if (lbl_8063D4A0->_0008.b20) {
                u32 color;
                int x;
                int y, w, h;
                fn_80253EDC(handle, element, 6, corners);
                x = corners[0];
                y = corners[4];
                w = corners[1] - corners[0];
                h = corners[6] - corners[4];
                color = element->_0c._5 | 0xffffff00;
                // fn_8015C308 takes the numbers inserted in a message as pointers.
                fn_8015C308(8, reinterpret_cast<const void *>(lbl_8063D4A0->_0008.b18_15));
                fn_80250134(0x3ed, x, y, w, h, color);
            }
            break;
        case 2:
            if (lbl_8063D4A0->_000c.b30) {
                element->_38[4] += 28.0f;
                element->_38[5] += 28.0f;
                element->_38[6] += 28.0f;
                element->_38[7] += 28.0f;
                lbl_8063D4A0->_000c.b30 = 0;
            }
            break;
        case 0:
        case 1:
            if (((u32)id == 1 && lbl_8063D4A0->_0008.b21) || (id == 0 && !lbl_8063D4A0->_0008.b21)) {
                switch (lbl_8063D4A0->_1058) {
                    case 0:  lbl_8063D4A0->_0008.b14_12 = 0; break;
                    case 1:  lbl_8063D4A0->_0008.b14_12 = 1; break;
                    case 2:  lbl_8063D4A0->_0008.b14_12 = 2; break;
                    case 3:  lbl_8063D4A0->_0008.b14_12 = 3; break;
                    default: lbl_8063D4A0->_0008.b14_12 = 7; break;
                }
                fn_80253EDC(handle, element, 6, lbl_8063D4A0->_105c);
            }
            break;
    }
}

// TODO Callback of object _1054.
void fn_800568C0(s16 handle) {
    fn_80253DF0(handle, 8, lbl_8063D4A0->_0008.b6);
    if (lbl_8063D4A0->_0008.b6) {
        switch (lbl_8063D4A0->_1081) {
            case 0: fn_80253E10(handle, 4, 0.0f); break;
            case 1: fn_80253E10(handle, 4, 56.0f); break;
        }
    }
}

// TODO Second callback of object _1054.
void fn_8005694C(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
}

// TODO Empty; third callback of object _1054.
void fn_80056978(s16, Unk802540F8 *) {}

// TODO Copies the nickname of a BoxPokemon into the next of the 64 name buffers.
u16 *fn_8005697C(BoxPokemon *boxMon) {
    u16 nickname[32];
    BoxPokemon_GetValue(boxMon, MON_DATA_NICKNAME, nickname);
    fn_80177080(lbl_8063D4A0->_003c[lbl_8063D4A0->_103c & 0x3f], nickname, 0x20);
    lbl_8063D4A0->_103c++;
    return lbl_8063D4A0->_003c[(lbl_8063D4A0->_103c - 1) & 0x3f];
}

// TODO Copies the nickname of a Pokemon into the next of the 64 name buffers.
u16 *fn_800569EC(Pokemon *mon) {
    u16 nickname[32];
    Pokemon_GetValue(mon, MON_DATA_NICKNAME, nickname);
    fn_80177080(lbl_8063D4A0->_003c[lbl_8063D4A0->_103c & 0x3f], nickname, 0x20);
    lbl_8063D4A0->_103c++;
    return lbl_8063D4A0->_003c[(lbl_8063D4A0->_103c - 1) & 0x3f];
}

// TODO Gender of a BoxPokemon for display: 0, 1, or 2 when none is shown.
u8 fn_80056A5C(BoxPokemon *boxMon) {
    if (!fn_80056BD4(boxMon)) {
        return 2;
    }
    if (BoxPokemon_GetValue(boxMon, MON_DATA_SANITY_IS_EGG, NULL)) {
        return 2;
    }
    if (!BoxPokemon_GetValue(boxMon, MON_DATA_NO_PRINT_GENDER, NULL)) {
        return 2;
    }
    switch ((u16)BoxPokemon_GetValue(boxMon, MON_DATA_GENDER, NULL)) {
        case 0:  return 0;
        case 1:  return 1;
        default: return 2;
    }
}

// TODO Gender of a Pokemon for display: 0, 1, or 2 when none is shown.
u8 fn_80056B18(Pokemon *mon) {
    if (!fn_80056C4C(mon)) {
        return 2;
    }
    if (Pokemon_GetValue(mon, MON_DATA_SANITY_IS_EGG, NULL)) {
        return 2;
    }
    if (!Pokemon_GetValue(mon, MON_DATA_NO_PRINT_GENDER, NULL)) {
        return 2;
    }
    switch ((u16)Pokemon_GetValue(mon, MON_DATA_GENDER, NULL)) {
        case 0:  return 0;
        case 1:  return 1;
        default: return 2;
    }
}

// TODO Whether a BoxPokemon holds a valid species.
int fn_80056BD4(BoxPokemon *boxMon) {
    u16 species;
    if (boxMon == NULL) {
        return 0;
    }
    species = BoxPokemon_GetValue(boxMon, MON_DATA_SPECIES, NULL);
    if (species == 0 || species > 0x1ef) {
        return 0;
    }
    if (BoxPokemon_GetValue(boxMon, MON_DATA_SPECIES_EXISTS, NULL)) {
        return 1;
    }
    return 0;
}

// TODO Whether a Pokemon holds a valid species.
int fn_80056C4C(Pokemon *mon) {
    u16 species;
    if (mon == NULL) {
        return 0;
    }
    species = Pokemon_GetValue(mon, MON_DATA_SPECIES, NULL);
    if (species == 0 || species > 0x1ef) {
        return 0;
    }
    if (Pokemon_GetValue(mon, MON_DATA_SPECIES_EXISTS, NULL)) {
        return 1;
    }
    return 0;
}

// TODO Species name string of a BoxPokemon, with the egg cases.
const u16 *fn_80056CC4(BoxPokemon *boxMon) {
    if (!fn_80056BD4(boxMon)) {
        return fn_802502F4(10);
    } else if (BoxPokemon_GetValue(boxMon, MON_DATA_SANITY_IS_EGG, NULL)) {
        if (BoxPokemon_GetValue(boxMon, MON_DATA_CHECKSUM_FAILED, NULL)) {
            return fn_802502F4(0x1f9);
        } else {
            return fn_802502F4(0x1f8);
        }
    } else {
        return fn_802502F4(lbl_8063CE34.speciesData.fn_80391F94(BoxPokemon_GetValue(boxMon, MON_DATA_SPECIES, NULL)));
    }
}

// TODO Species name string of a Pokemon, with the egg cases.
const u16 *fn_80056D78(Pokemon *mon) {
    if (!fn_80056C4C(mon)) {
        return fn_802502F4(10);
    } else if (Pokemon_GetValue(mon, MON_DATA_SANITY_IS_EGG, NULL)) {
        if (Pokemon_GetValue(mon, MON_DATA_CHECKSUM_FAILED, NULL)) {
            return fn_802502F4(0x1f9);
        } else {
            return fn_802502F4(0x1f8);
        }
    } else {
        return fn_802502F4(lbl_8063CE34.speciesData.fn_80391F94(Pokemon_GetValue(mon, MON_DATA_SPECIES, NULL)));
    }
}

// TODO Whether a valid BoxPokemon is an egg.
BOOL fn_80056E2C(BoxPokemon *boxMon) {
    if (!fn_80056BD4(boxMon)) {
        return 0;
    }
    if (BoxPokemon_GetValue(boxMon, MON_DATA_SANITY_IS_EGG, NULL)) {
        return 1;
    }
    return 0;
}

// TODO Whether a valid Pokemon is an egg.
BOOL fn_80056E84(Pokemon *mon) {
    if (fn_80056C4C(mon) == 0) {
        return 0;
    }
    return (u32)Pokemon_GetValue(mon, MON_DATA_SANITY_IS_EGG, NULL) != 0;
}

// TODO Whether a valid BoxPokemon failed its checksum.
BOOL fn_80056EDC(BoxPokemon *boxMon) {
    if (!fn_80056BD4(boxMon)) {
        return 0;
    }
    if (BoxPokemon_GetValue(boxMon, MON_DATA_CHECKSUM_FAILED, NULL)) {
        return 1;
    }
    return 0;
}

// TODO Same as fn_80056F68 for a Pokemon.
u8 fn_80056F34(Pokemon *mon, int arg1) {
    return fn_80056F68(Pokemon_GetBoxPokemon(mon), arg1);
}

// TODO Form-dependent value of a BoxPokemon (Arceus and Unown forms).
u8 fn_80056F68(BoxPokemon *boxMon, int arg1) {
    int species = BoxPokemon_GetValue(boxMon, MON_DATA_SPECIES, NULL);
    if (species == 0x1ed) {
        switch (BoxPokemon_GetValue(boxMon, MON_DATA_FORM, NULL)) {
            case 1:  return 1;
            case 2:  return 2;
            case 3:  return 3;
            case 4:  return 4;
            case 5:  return 5;
            case 6:  return 6;
            case 7:  return 7;
            case 8:  return 8;
            case 10: return 10;
            case 11: return 11;
            case 12: return 12;
            case 13: return 13;
            case 14: return 14;
            case 15: return 15;
            case 16: return 16;
            case 17: return 17;
            default: return 0;
        }
    } else if (arg1 == 0) {
        return lbl_8063CE34.speciesData.fn_803919C4(species);
    } else if (species == 0x19d) {
        switch (BoxPokemon_GetValue(boxMon, MON_DATA_FORM, NULL)) {
            case 0:
            default: return 12;
            case 1:  return 4;
            case 2:  return 8;
        }
    } else {
        return lbl_8063CE34.speciesData.fn_803919F8(species);
    }
}

// TODO Writes met data and an original trainer into a BoxPokemon.
void fn_800570E8(BoxPokemon *boxMon, const Unk800570E8 *arg1) {
    u32 value;
    u16 trainerName[20];
    value = 0;
    BoxPokemon_SetValue(boxMon, MON_DATA_EGG_LOCATION, &value);
    BoxPokemon_SetValue(boxMon, MON_DATA_FATEFUL_ENCOUNTER, &value);
    value = 0x37;
    BoxPokemon_SetValue(boxMon, MON_DATA_MET_LOCATION, &value);
    value = 0x10;
    BoxPokemon_SetValue(boxMon, MON_DATA_MET_GAME, &value);
    value = arg1->_0;
    BoxPokemon_SetValue(boxMon, MON_DATA_MET_YEAR, &value);
    value = arg1->_2;
    BoxPokemon_SetValue(boxMon, MON_DATA_MET_MONTH, &value);
    value = arg1->_4;
    BoxPokemon_SetValue(boxMon, MON_DATA_MET_DAY, &value);
    value = arg1->_6;
    BoxPokemon_SetValue(boxMon, MON_DATA_MET_LEVEL, &value);
    value = arg1->_8;
    BoxPokemon_SetValue(boxMon, MON_DATA_OT_ID, &value);
    fn_80176EB4(trainerName, arg1->_c, 0x10);
    BoxPokemon_SetValue(boxMon, MON_DATA_OT_NAME, trainerName);
}

// TODO Restores the PP of the moves of a Pokemon.
void fn_80057208(Pokemon *mon) {
    u32 pp;
    if (fn_80056C4C(mon)) {
        if (Pokemon_GetValue(mon, MON_DATA_MOVE1, NULL)) {
            pp = Pokemon_GetValue(mon, MON_DATA_MOVE1_MAX_PP, NULL);
            Pokemon_SetValue(mon, MON_DATA_MOVE1_PP, &pp);
        }
        if (Pokemon_GetValue(mon, MON_DATA_MOVE2, NULL)) {
            pp = Pokemon_GetValue(mon, MON_DATA_MOVE2_MAX_PP, NULL);
            Pokemon_SetValue(mon, MON_DATA_MOVE2_PP, &pp);
        }
        if (Pokemon_GetValue(mon, MON_DATA_MOVE3, NULL)) {
            pp = Pokemon_GetValue(mon, MON_DATA_MOVE3_MAX_PP, NULL);
            Pokemon_SetValue(mon, MON_DATA_MOVE3_PP, &pp);
        }
        if (Pokemon_GetValue(mon, MON_DATA_MOVE4, NULL)) {
            pp = Pokemon_GetValue(mon, MON_DATA_MOVE4_MAX_PP, NULL);
            Pokemon_SetValue(mon, MON_DATA_MOVE4_PP, &pp);
        }
    }
}

// TODO Restores the PP of the moves of a BoxPokemon.
void fn_8005732C(BoxPokemon *boxMon) {
    u32 pp;
    if (fn_80056BD4(boxMon)) {
        if (BoxPokemon_GetValue(boxMon, MON_DATA_MOVE1, NULL)) {
            pp = BoxPokemon_GetValue(boxMon, MON_DATA_MOVE1_MAX_PP, NULL);
            BoxPokemon_SetValue(boxMon, MON_DATA_MOVE1_PP, &pp);
        }
        if (BoxPokemon_GetValue(boxMon, MON_DATA_MOVE2, NULL)) {
            pp = BoxPokemon_GetValue(boxMon, MON_DATA_MOVE2_MAX_PP, NULL);
            BoxPokemon_SetValue(boxMon, MON_DATA_MOVE2_PP, &pp);
        }
        if (BoxPokemon_GetValue(boxMon, MON_DATA_MOVE3, NULL)) {
            pp = BoxPokemon_GetValue(boxMon, MON_DATA_MOVE3_MAX_PP, NULL);
            BoxPokemon_SetValue(boxMon, MON_DATA_MOVE3_PP, &pp);
        }
        if (BoxPokemon_GetValue(boxMon, MON_DATA_MOVE4, NULL)) {
            pp = BoxPokemon_GetValue(boxMon, MON_DATA_MOVE4_MAX_PP, NULL);
            BoxPokemon_SetValue(boxMon, MON_DATA_MOVE4_PP, &pp);
        }
    }
}

// TODO Resets the nickname of a BoxPokemon to its species name.
void fn_80057450(BoxPokemon *boxMon) {
    u32 hasNickname;
    u16 speciesName[32];
    u16 nickname[32];
    fn_802503D8(lbl_8063CE34.speciesData.fn_80391F94(BoxPokemon_GetValue(boxMon, MON_DATA_SPECIES, NULL)), speciesName);
    fn_80176EB4(nickname, speciesName, 0x20);
    BoxPokemon_SetValue(boxMon, MON_DATA_NICKNAME, nickname);
    hasNickname = 0;
    BoxPokemon_SetValue(boxMon, MON_DATA_HAS_NICKNAME, &hasNickname);
}

// TODO Shows the gender symbol of a BoxPokemon in an object of fn_80253C38.
void fn_800574DC(s16 handle, Unk8025402C *element, BoxPokemon *boxMon) {
    s32 imageId;
    switch (fn_80056A5C(boxMon)) {
        case 0:  imageId = 0xe8d; break;
        case 1:  imageId = 0xe90; break;
        default: return;
    }
    fn_80253EB4(handle, element, 2, imageId);
}

// TODO Name
void fn_80057558() {}

// TODO Whether fn_8005757C is still copying the trainer archives.
u32 fn_8005755C() {
    return lbl_8063D4A0->_0008.b3;
}

// TODO Whether fn_8005757C is still copying files.
u32 fn_8005756C() {
    return lbl_8063D4A0->_0008.b23;
}

// TODO Thread copying the trainer and menu archives to NAND.
void *fn_8005757C(void *) {
    while (!lbl_8063D4A0->_0008.b27) {
        GSthreadManager::sInstance->sleepCurrentThread();
    }
    lbl_8063EB6E = 0;
    GSfile::copyFileToNand("mn_tr_10.fsys");
    GSfile::copyFileToNand("mc_tr_10.fsys");
    GSfile::copyFileToNand("mt_tr_10.fsys");
    GSfile::copyFileToNand("fn_tr_10.fsys");
    GSfile::copyFileToNand("fc_tr_10.fsys");
    GSfile::copyFileToNand("fm_tr_10.fsys");
    GSfile::copyFileToNand("mn_tr_00.fsys");
    GSfile::copyFileToNand("mc_tr_00.fsys");
    GSfile::copyFileToNand("mt_tr_00.fsys");
    GSfile::copyFileToNand("fn_tr_00.fsys");
    GSfile::copyFileToNand("fc_tr_00.fsys");
    GSfile::copyFileToNand("fm_tr_00.fsys");
    lbl_8063D4A0->_0008.b3 = 0;
    while (!lbl_8063EB6E) {
        GSthreadManager::sInstance->sleepCurrentThread();
    }
    GSfile::copyFileToNand("menu_face.fsys");
    GSfile::copyFileToNand("menu_pokemon.fsys");
    lbl_8063D4A0->_0008.b23 = 0;
    GSthreadManager::sInstance->stopThread(0x9fc78);
    return NULL;
}

// TODO Asks the second worker thread to call fn_800576AC.
void fn_80057688() {
    lbl_8063D4A0->_0008.b26 = 1;
}

// TODO Whether the request of fn_80057688 is pending.
u32 fn_8005769C() {
    return lbl_8063D4A0->_0008.b26;
}

// TODO Name
void fn_800576AC() {
    fn_800E43D0();
}

// TODO Loads the two scenes and the layout of archive 0x401.
void fn_800576B0() {
    GSsceneData *sceneData;
    GSobject *object;
    lbl_8063D4A0->_0008.b25_24 = 0;
    if (!lbl_8063D4A0->_001c) {
        GSfsys::loadFsys(0x401);
        lbl_8063D4A0->_001c = static_cast<GSsceneData *>(fn_80055D98(0x401, 0x44a0000));
        sceneData = lbl_8063D4A0->_001c;
        // fn_801E34DC adds its second argument, the load address, to the file offsets.
        fn_801E34DC(sceneData, reinterpret_cast<u32>(sceneData));
        lbl_8063D4A0->_0028 = new GSscene(sceneData);
        lbl_8063D4A0->_0030 = NULL;
        object = lbl_8063D4A0->_0028->getObject(0);
        if (object) {
            GShierarchyModule::fn_80200858(object);
        }
        lbl_8063D4A0->_0020 = fn_80055D98(0x401, 0x1b9b1a00);
        lbl_8063D4A0->_0034 = fn_80253C38(lbl_8063D4A0->_0020, NULL, NULL, NULL, -1, 0, TRUE, 0);
        fn_80253DF0(lbl_8063D4A0->_0034, 10, 1);
        lbl_8063D4A0->_0024 = static_cast<GSsceneData *>(fn_80055D98(0x401, 0x23800000));
        sceneData = lbl_8063D4A0->_0024;
        // fn_801E34DC adds its second argument, the load address, to the file offsets.
        fn_801E34DC(sceneData, reinterpret_cast<u32>(sceneData));
        lbl_8063D4A0->_002c = new GSscene(sceneData);
        object = lbl_8063D4A0->_002c->getObject(0);
        if (object) {
            GShierarchyModule::fn_80200858(object);
        }
        GSfsys::fn_80249890(0x401);
        GScache::freeFsysCacheEntries(0x401);
    }
}

// TODO Releases what fn_800576B0 loaded.
void fn_800578BC() {
    switch (lbl_8063D4A0->_0008.b25_24) {
        case 2: fn_80057FB4(2); break;
        case 3: fn_80057FB4(3); break;
    }
    if (lbl_8063D4A0->_0028) {
        delete lbl_8063D4A0->_0028;
        lbl_8063D4A0->_0028 = NULL;
        lbl_8063F410->_40d = 0;
    }
    if (lbl_8063D4A0->_002c) {
        delete lbl_8063D4A0->_002c;
        lbl_8063D4A0->_002c = NULL;
    }
    if (!lbl_8063D4A0->_0030) {
        GShierarchyModule::setCurrentScene(lbl_8063D4A0->_0030);
    }
    lbl_8063D4A0->_0030 = NULL;
    fn_80253CCC(lbl_8063D4A0->_0034);
    if (lbl_8063D4A0->_001c) {
        fn_801E37F0(lbl_8063D4A0->_001c);
        fn_80055E30(lbl_8063D4A0->_001c);
    }
    if (lbl_8063D4A0->_0020) {
        fn_80055E30(lbl_8063D4A0->_0020);
    }
    if (lbl_8063D4A0->_0024) {
        fn_801E37F0(lbl_8063D4A0->_0024);
        fn_80055E30(lbl_8063D4A0->_0024);
    }
    lbl_8063D4A0->_001c = NULL;
    lbl_8063D4A0->_0020 = NULL;
    lbl_8063D4A0->_0024 = NULL;
}

// TODO Name; writes the value that Unk80242A00::getCamera(0) reads back when _20 is 0. Inlined in fn_800579FC and
// fn_80057FB4.
static inline void fn_80057FB4Inline(Unk80242A00 *target, GScamera *camera) {
    target->_20 = 0;
    // The type of GSrenderTarget::_c is not settled.
    target->_c = reinterpret_cast<u32>(camera);
}

// TODO Name; whether the counter _8 of the entry of a key is not 0. Calls fn_8023B330 on the render target of the key,
// the way GSrenderTarget::_unkFunc_1 calls fn_8023B3B8.
static inline u32 fn_8023B330Inline(u32 key) {
    GSrenderTarget *target = GSrenderTarget::findTarget((key >> 16) & 0xff);
    if (target) {
        return fn_8023B330(target, key);
    }
    return 0;
}

// TODO Name; increments the counter _8 of the entry of a key when it is 0.
static inline void fn_8023B3B8Inline(u32 key) {
    if (!fn_8023B330Inline(key)) {
        GSrenderTarget::_unkFunc_1(key);
    }
}

// TODO Switches the display to the layout (1) or to one of the two scenes (2, 3).
void fn_800579FC(int mode) {
    Unk80242A00 *target = static_cast<Unk80242A00 *>(GSrenderTarget::findTarget(2));
    switch (mode) {
        case 1:
            if (lbl_8063D4A0->_0008.b25_24 == 1) {
                break;
            }
            if (lbl_8063D4A0->_0008.b25_24 == 2) {
                Unk80242A00 *currentTarget = static_cast<Unk80242A00 *>(GSrenderTarget::findTarget(2));
                GSobject *object;
                GScamera *camera;
                if (currentTarget && (camera = lbl_8063D4A0->_0038) != NULL) {
                    fn_80057FB4Inline(currentTarget, camera);
                }
                object = lbl_8063D4A0->_0028->getObject(0);
                if (object) {
                    GShierarchyModule::fn_80200858(object);
                }
                GShierarchyModule::setCurrentScene(lbl_8063D4A0->_0030);
                lbl_8063F410->_40d = 0;
            }
            lbl_8063D4A0->_0008.b25_24 = 1;
            fn_80253DF0(lbl_8063D4A0->_0034, 8, 1);
            break;
        case 2:
            if (lbl_8063D4A0->_0008.b25_24 == 2) {
                break;
            }
            if (lbl_8063D4A0->_0008.b25_24 == 1) {
                fn_80253DF0(lbl_8063D4A0->_0034, 8, 0);
            }
            if (lbl_8063D4A0->_0008.b25_24 == 3) {
                fn_80057FB4(3);
            }
            lbl_8063D4A0->_0008.b25_24 = 2;
            if (target) {
                lbl_8063D4A0->_0038 = target->getCamera(0);
            }
            if (lbl_8063D4A0->_0028) {
                Vec2 offset;
                GSobject *object;
                GScamera *camera;
                lbl_8063D4A0->_0030 = GShierarchyModule::sInstance->getCurrentScene();
                GShierarchyModule::setCurrentScene(lbl_8063D4A0->_0028);
                lbl_8063F410->_40d = 1;
                lbl_8063F410->_42c = 0.6f;
                lbl_8063F410->_430 = 0;
                lbl_8063F410->_434 = 0;
                lbl_8063F410->_431 = 50;
                offset.x = 0.0f;
                offset.y = 0.0f;
                lbl_8063F410->_424 = offset;
                object = lbl_8063D4A0->_0028->getObject(0);
                if (object) {
                    GShierarchyModule::fn_80200594(object);
                    camera = object->getCamera(0);
                    if (target && camera) {
                        fn_80057FB4Inline(target, camera);
                    }
                }
            }
            break;
        case 3:
            if (lbl_8063D4A0->_0008.b25_24 == 3) {
                break;
            }
            if (lbl_8063D4A0->_0008.b25_24 == 1) {
                fn_80253DF0(lbl_8063D4A0->_0034, 8, 0);
            }
            if (lbl_8063D4A0->_0008.b25_24 == 2) {
                fn_80057FB4(2);
            }
            lbl_8063D4A0->_0008.b25_24 = 3;
            if (target) {
                lbl_8063D4A0->_0038 = target->getCamera(0);
            }
            if (lbl_8063D4A0->_002c) {
                Vec2 offset;
                GSobject *object;
                GScamera *camera;
                lbl_8063D4A0->_0030 = GShierarchyModule::sInstance->getCurrentScene();
                GShierarchyModule::setCurrentScene(lbl_8063D4A0->_002c);
                lbl_8063F410->_40d = 1;
                lbl_8063F410->_42c = 0.85f;
                lbl_8063F410->_431 = 40;
                lbl_8063F410->_430 = 0;
                if (lbl_8063F410->_418) {
                    lbl_8063F410->_40e = 1;
                } else {
                    lbl_8063F410->_40e = 0;
                }
                lbl_8063F410->_434 = 0;
                lbl_8063F410->_450 = 0.5f;
                offset.x = 0.0f;
                offset.y = 0.0f;
                lbl_8063F410->_424 = offset;
                object = lbl_8063D4A0->_002c->getObject(0);
                fn_8023B3B8Inline(GShierarchyModule::sInstance->get_138());
                fn_8023B3B8Inline(GShierarchyModule::sInstance->get_144());
                if (object) {
                    GShierarchyModule::fn_80200594(object);
                    camera = object->getCamera(0);
                    if (target && camera) {
                        fn_80057FB4Inline(target, camera);
                        camera->initTransform(false);
                        if ((camera->_104 & CAMERA_PROJECTION_MASK) == GS_CAMERA_PERSPECTIVE) {
                            camera->_168 = 60.0f;
                            camera->_104 |= CAMERA_FLAG_PROJECTION_DIRTY;
                        }
                    }
                }
            }
            break;
    }
}

// TODO Leaves the display mode set by fn_800579FC.
void fn_80057FB4(int mode) {
    Unk80242A00 *target = static_cast<Unk80242A00 *>(GSrenderTarget::findTarget(2));
    switch (mode) {
        case 1:
            if (lbl_8063D4A0->_0020) {
                fn_80253DF0(lbl_8063D4A0->_0034, 8, 0);
                lbl_8063D4A0->_0008.b25_24 = 0;
            }
            break;
        case 2:
            if (lbl_8063D4A0->_001c) {
                GSobject *object;
                GScamera *camera;
                if (target && (camera = lbl_8063D4A0->_0038) != NULL) {
                    fn_80057FB4Inline(target, camera);
                }
                object = lbl_8063D4A0->_0028->getObject(0);
                if (object) {
                    GShierarchyModule::fn_80200858(object);
                }
                GShierarchyModule::setCurrentScene(lbl_8063D4A0->_0030);
                lbl_8063F410->_40d = 0;
                lbl_8063D4A0->_0008.b25_24 = 0;
            }
            break;
        case 3:
            if (lbl_8063D4A0->_0024) {
                GSobject *object;
                GScamera *camera;
                if (target && (camera = lbl_8063D4A0->_0038) != NULL) {
                    fn_80057FB4Inline(target, camera);
                }
                object = lbl_8063D4A0->_002c->getObject(0);
                if (object) {
                    GShierarchyModule::fn_80200858(object);
                }
                GShierarchyModule::setCurrentScene(lbl_8063D4A0->_0030);
                lbl_8063F410->_40d = 0;
                lbl_8063D4A0->_0008.b25_24 = 0;
            }
            break;
    }
}

// TODO Sets the render state used to draw the full-screen images.
void fn_80058178() {
    GSrender *render = GSrender::sInstance;
    render->getState()->mCurr.mLineWidth = 6;
    render->getState()->mCurr.mLineTexOffsets = GX_TO_ZERO;
    render->getState()->_4 |= (1 << 2);
    render->getState()->_0 |= (1 << 0);
    GSrender::sInstance->setBlend(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA);
    GSrender::sInstance->fn_80234FE0(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 100000.0f);
    GSrender::sInstance->setEfbUpdate(true, false, false);
    GSrender::sInstance->setZCompare(false, GX_LEQUAL);
    GSrender::sInstance->setAlphaCompare(false, 0, 0);
    GSrender::sInstance->setCullMode(GX_CULL_NONE);
    GSrender::sInstance->setClipMode(GX_CLIP_DISABLE);
    GSrender::sInstance->setFogEnabled(false);
    fn_8005650C();
}

// TODO Name
void fn_800583A4() {
    lbl_8063D4A0->_0008.b9 = 1;
}

// TODO Name
void fn_800583B8() {
    lbl_8063D4A0->_0008.b9 = 0;
}

// TODO Stops the first countdown.
void fn_800583CC() {
    lbl_8063D4A0->_0008.b10 = 0;
}

// TODO Name
void fn_800583E0() {
    lbl_8063D4A0->_0008.b7 = 1;
}

// TODO Name
void fn_800583F4() {
    lbl_8063D4A0->_0008.b7 = 0;
}

// TODO Stops the second countdown.
void fn_80058408() {
    lbl_8063D4A0->_0008.b8 = 0;
}

// TODO Clears the countdown flags.
void fn_8005841C() {
    lbl_8063D4A0->_0008.b10 = 0;
    lbl_8063D4A0->_0008.b9 = 0;
    lbl_8063D4A0->_0008.b8 = 0;
    lbl_8063D4A0->_0008.b7 = 0;
    lbl_8063D4A0->_0008.b5 = 0;
    lbl_8063D4A0->_0008.b4 = 0;
}

// TODO Whether the first countdown runs.
u32 fn_80058480() {
    return lbl_8063D4A0->_0008.b10;
}

// TODO Name
u32 fn_80058490() {
    return lbl_8063D4A0->_0008.b9;
}

// TODO Whether the second countdown runs.
u32 fn_800584A0() {
    return lbl_8063D4A0->_0008.b8;
}

// TODO Name
u32 fn_800584B0() {
    return lbl_8063D4A0->_0008.b7;
}

// TODO Pauses the second countdown.
void fn_800584C0() {
    lbl_8063D4A0->_0008.b4 = 1;
}

// TODO Resumes the second countdown.
void fn_800584D4() {
    lbl_8063D4A0->_0008.b4 = 0;
}

// TODO Starts the first countdown from the value of fn_8011C974.
void fn_800584E8() {
    Unk8011C974 *state = fn_8011C974();
    if (state->_008a._0a == 0) {
        lbl_8063D4A0->_0008.b10 = 0;
    } else {
        lbl_8063D4A0->_0008.b10 = 1;
        lbl_8063D4A0->_108c = 60.0f * state->_008a._0a;
        lbl_8063D4A0->_1088 = 0.0f;
        lbl_8063D4A0->_0008.b5 = 0;
    }
}

// TODO Starts the second countdown from the value of fn_8011C974.
void fn_80058580() {
    Unk8011C974 *state = fn_8011C974();
    if (state->_008a._08 == 0) {
        lbl_8063D4A0->_0008.b8 = 0;
    } else {
        lbl_8063D4A0->_0008.b8 = 1;
        lbl_8063D4A0->_1094 = state->_008a._08;
        lbl_8063D4A0->_1090 = 0.0f;
        lbl_8063D4A0->_0008.b4 = 0;
    }
}

// TODO Whether the first countdown is over.
BOOL fn_80058610() {
    if (fn_8011C974()->_008a._0a == 0) {
        return 0;
    }
    return lbl_8063D4A0->_1088 >= lbl_8063D4A0->_108c;
}

// TODO Whether the second countdown is over.
BOOL fn_80058660() {
    if (fn_8011C974()->_008a._08 == 0) {
        return 0;
    }
    return lbl_8063D4A0->_1090 >= lbl_8063D4A0->_1094;
}

// TODO Time left in the first countdown.
int fn_800586B0() {
    if (fn_8011C974()->_008a._0a == 0) {
        return 0;
    }
    if (lbl_8063D4A0->_1088 >= lbl_8063D4A0->_108c) {
        return 0;
    }
    return lbl_8063D4A0->_108c - lbl_8063D4A0->_1088;
}

// TODO Time left in the second countdown.
int fn_80058714() {
    if (fn_8011C974()->_008a._08 == 0) {
        return 0;
    }
    if (lbl_8063D4A0->_1090 >= lbl_8063D4A0->_1094) {
        return 0;
    }
    return lbl_8063D4A0->_1094 - lbl_8063D4A0->_1090;
}

// TODO Loads the message files for the console language.
void fn_80058778(BOOL arg0) {
    if (arg0) {
        switch (fn_80058B10(false)) {
            case 0: fn_80058778Inline(0x5dc, 0x27c00000, 0x27c10000); break;
            case 1: fn_80058778Inline(0x5de, 0x2b820000, 0x2b830000); break;
            case 2: fn_80058778Inline(0x5e0, 0x2b860000, 0x2b870000); break;
            case 3: fn_80058778Inline(0x5dd, 0x2b800000, 0x2b810000); break;
            case 4: fn_80058778Inline(0x5df, 0x2b840000, 0x2b850000); break;
        }
    } else {
        switch (fn_8015F690()->_48) {
            case 1:
            case 2:
            case 3:
            case 4:  break;
            case 0:
            default: fn_80058778Inline(0x5dc, 0x27c00000, 0x27c10000); break;
        }
    }
}

// TODO Index of the console language in the localized file tables.
u8 fn_80058B10(bool arg0) {
    switch (SCGetLanguage()) {
        case 2:  return 1;
        case 3:  return 3;
        case 4:  return 2;
        case 5:  return 4;
        case 6:  return arg0 ? 5 : 0;
        default: return 0;
    }
}

// TODO Name; column of lbl_803FB880.
u8 fn_80058BA4() {
    return fn_8015F690()->_48;
}

// Messages of the names of the months.
/* 0x8040B088 */ u16 lbl_8040B088[] = {
    0x52E9, 0x52EA, 0x52EB, 0x52EC, 0x52ED, 0x52EE, 0x52EF, 0x52F0, 0x52F1, 0x52F2, 0x52F3, 0x52F4};

// TODO Message of the name of a month, 0 outside 1 to 12.
u16 fn_80058BCC(u32 month) {
    if (month >= 1 && month <= 12) {
        u32 index = month - 1;
        return lbl_8040B088[index];
    }
    return 0;
}

// TODO Draws the separator between a day and a month with message 0x3F9, and returns its width.
u16 fn_80058BFC(s32 x, s32 y, u32 color) {
    u16 separator[3] = {0, 0, 0};
    if (fn_80058BA4() == 1) {
        separator[0] = '.';
        separator[1] = ' ';
    } else {
        separator[0] = ' ';
        separator[1] = 0;
    }
    fn_8015C308(0xf, separator);
    fn_80250134(0x3f9, x, y, 0, 0, color);
    return fn_80250398(0x3f9, 1, 0);
}

// TODO Inserts a 0xFFFF 0x13 marker at the start of a code list.
void fn_80058CBC(Unk80058EA0 *arg0) {
    s16 i;
    int j;
    for (i = 0; i < 12; i++) {
        if (arg0->_000._004[i] == 0xffff && arg0->_000._004[i + 1] == 0xffff) {
            arg0->_000._004[i] = 0;
            break;
        }
        if (arg0->_000._004[i] == 0) {
            break;
        }
    }
    for (j = 9; j >= 0; j--) {
        arg0->_000._004[j + 2] = arg0->_000._004[j];
    }
    arg0->_000._004[0] = 0xffff;
    arg0->_000._004[1] = 0x13;
}

// TODO Removes the marker inserted by fn_80058CBC.
void fn_80058E34(Unk80058EA0 *arg0) {
    int i;
    if (arg0->_000._004[0] == 0xffff && arg0->_000._004[1] == 0x13) {
        for (i = 0; i < 10; i++) {
            arg0->_000._004[i] = arg0->_000._004[i + 2];
        }
    }
}

// TODO Inserts a 0xFFFF 0x14 marker at the start of a code list.
void fn_80058EA0(Unk80058EA0 *arg0) {
    s16 i;
    int j;
    for (i = 0; i < 10; i++) {
        if (arg0->_000._004[i] == 0xffff && arg0->_000._004[i + 1] == 0xffff) {
            arg0->_000._004[i] = 0xffff;
            arg0->_000._004[i + 1] = 0x13;
            arg0->_000._004[i + 2] = 0;
            break;
        }
        if (arg0->_000._004[i] == 0) {
            arg0->_000._004[i] = 0xffff;
            arg0->_000._004[i + 1] = 0x13;
            arg0->_000._004[i + 2] = 0;
            break;
        }
    }
    for (j = 9; j >= 0; j--) {
        arg0->_000._004[j + 2] = arg0->_000._004[j];
    }
    arg0->_000._004[0] = 0xffff;
    arg0->_000._004[1] = 0x14;
}

// TODO Draws a startup image, stretched to the screen or centered.
void fn_80058FD4(u8 alpha, BOOL arg1) {
    Unk80058FD4 quad;
    u32 color = alpha | 0xffffff00;
    if (arg1) {
        if (GSrender::sInstance->get_7a()) {
            quad._00[0] = quad._00[3] = -106.5f;
            quad._00[1] = quad._00[2] = 746.5f;
            quad._10[0] = quad._10[1] = 0.0f;
            quad._10[2] = quad._10[3] = 480.0f;
            fn_8005AF78(fn_8005AC60(lbl_803FB820[fn_80058B10(true)], lbl_803FB838[fn_80058B10(true)]._4),
                        &quad,
                        color,
                        NULL);
        } else {
            quad._00[0] = quad._00[3] = 0.0f;
            quad._00[1] = quad._00[2] = 640.0f;
            quad._10[0] = quad._10[1] = 0.0f;
            quad._10[2] = quad._10[3] = 480.0f;
            fn_8005AF78(fn_8005AC60(lbl_803FB820[fn_80058B10(true)], lbl_803FB838[fn_80058B10(true)]._0),
                        &quad,
                        color,
                        NULL);
        }
    } else {
        GStexture *texture = fn_8005AC60(lbl_803FB820[fn_80058B10(true)], lbl_803FB868[fn_80058B10(true)]);
        u16 width = texture->getWidth();
        u16 height = texture->getHeight();
        quad._00[0] = quad._00[3] = (640 - width) / 2;
        quad._00[1] = quad._00[2] = quad._00[0] + width;
        quad._10[0] = quad._10[1] = (480 - height) / 2;
        quad._10[2] = quad._10[3] = quad._10[0] + height;
        fn_8005AF78(texture, &quad, color, NULL);
    }
}

// TODO Starts the thread of fn_80059288.
void fn_80059208() {
    lbl_8063D4A0->_0008.b2 = 0;
    GSthreadManager::sInstance->createThread(200, fn_80059288, NULL, 0x2000, 8, 1);
}

// TODO Whether the thread of fn_80059288 is over.
u32 fn_8005923C() {
    return lbl_8063D4A0->_0008.b2;
}

// TODO Whether fn_80059288 has loaded its archive.
bool fn_8005924C() {
    return lbl_8063D4A0->_0008.b0;
}

// TODO Lets fn_80059288 load its archive.
void fn_8005925C(BOOL arg0) {
    lbl_8063D4A0->_0008.b1 = arg0;
    if (!arg0) {
        lbl_8063D4A0->_0008.b0 = 0;
    }
}

// TODO Thread showing the localized startup images until the state machine of fn_80059414 ends.
void *fn_80059288(void *) {
    OSTime lastTime;
    s32 callbackIndex;
    lbl_8063D4A0->_10a8 = 0;
    lbl_8063D4A0->_1098 = 0.0f;
    callbackIndex = fn_80253F6C(NULL, fn_80059414, -1);
    fn_8005A994();
    while (!lbl_8063D4A0->_0008.b1) {
        GSthreadManager::sInstance->sleepCurrentThread();
    }
    GSfsys::loadFsys(lbl_803FB820[fn_80058B10(true)]);
    lbl_8063D4A0->_10a8 = 1;
    lbl_8063D4A0->_0008.b0 = 1;
    lastTime = OSGetTime();
    do {
        lbl_8063D4A0->_10a0 = OSTicksToMicroseconds((u64)(OSGetTime() - lastTime));
        lastTime = OSGetTime();
        lbl_8063D4A0->_1098 += fn_800597C4();
        GSthreadManager::sInstance->sleepCurrentThread();
    } while (lbl_8063D4A0->_10a8 != 15);
    GSfsys::fn_80249890(lbl_803FB820[fn_80058B10(true)]);
    GScache::freeFsysCacheEntries(lbl_803FB820[fn_80058B10(true)]);
    fn_80253F8C(callbackIndex);
    lbl_8063D4A0->_0008.b2 = 1;
    return NULL;
}

// TODO State machine fading the localized startup images in and out.
void fn_80059414() {
    GSinputDevice *device = GSinput::getDevice(0);
    f32 fade;
    switch (lbl_8063D4A0->_10a8) {
        case 0: break;
        case 1:
            lbl_8063D4A0->_109c = lbl_8063D4A0->_1098;
            fn_80058FD4(0, 1);
            lbl_8063D4A0->_10a8 = 2;
            break;
        case 2:
            fade = 2.0f * (lbl_8063D4A0->_1098 - lbl_8063D4A0->_109c);
            if (fade >= 1.0f) {
                fade = 1.0f;
                lbl_8063D4A0->_10a8 = 3;
                lbl_8063D4A0->_109c = lbl_8063D4A0->_1098;
            }
            fn_80058FD4(255.0f * fade, 1);
            break;
        case 3:
            if (lbl_8063D4A0->_1098 - lbl_8063D4A0->_109c >= 2.0f) {
                lbl_8063D4A0->_10a8 = 4;
            }
            fn_80058FD4(0xff, 1);
            break;
        case 4:
            if (lbl_8063D4A0->_1098 - lbl_8063D4A0->_109c >= 20.0f) {
                lbl_8063D4A0->_10a8 = 5;
                lbl_8063D4A0->_109c = lbl_8063D4A0->_1098;
            } else if (device && (device->mButtonsDown & 0x1f1f)) {
                lbl_8063D4A0->_10a8 = 5;
                lbl_8063D4A0->_109c = lbl_8063D4A0->_1098;
            }
            fn_80058FD4(0xff, 1);
            break;
        case 5:
            fade = 2.0f * (lbl_8063D4A0->_1098 - lbl_8063D4A0->_109c);
            if (fade >= 1.0f) {
                fade = 1.0f;
                lbl_8063D4A0->_10a8 = 6;
                lbl_8063D4A0->_109c = lbl_8063D4A0->_1098;
            }
            fn_80058FD4(255.0f * (1.0f - fade), 1);
            break;
        case 6:
            fn_80058FD4(0, 1);
            lbl_8063D4A0->_10a8 = 13;
            break;
        case 7:
            lbl_8063D4A0->_109c = lbl_8063D4A0->_1098;
            fn_80058FD4(0, 0);
            lbl_8063D4A0->_10a8 = 8;
            break;
        case 8:
            fade = 2.0f * (lbl_8063D4A0->_1098 - lbl_8063D4A0->_109c);
            if (fade >= 1.0f) {
                fade = 1.0f;
                lbl_8063D4A0->_10a8 = 9;
                lbl_8063D4A0->_109c = lbl_8063D4A0->_1098;
            }
            fn_80058FD4(255.0f * fade, 0);
            break;
        case 9:
            if (lbl_8063D4A0->_1098 - lbl_8063D4A0->_109c >= 2.0f) {
                lbl_8063D4A0->_10a8 = 10;
            }
            fn_80058FD4(0xff, 0);
            break;
        case 10:
            if (lbl_8063D4A0->_1098 - lbl_8063D4A0->_109c >= 4.0f) {
                lbl_8063D4A0->_10a8 = 11;
                lbl_8063D4A0->_109c = lbl_8063D4A0->_1098;
            } else if (device && (device->mButtonsDown & 0x1f1f)) {
                lbl_8063D4A0->_10a8 = 11;
                lbl_8063D4A0->_109c = lbl_8063D4A0->_1098;
            }
            fn_80058FD4(0xff, 0);
            break;
        case 11:
            fade = 2.0f * (lbl_8063D4A0->_1098 - lbl_8063D4A0->_109c);
            if (fade >= 1.0f) {
                fade = 1.0f;
                lbl_8063D4A0->_10a8 = 12;
                lbl_8063D4A0->_109c = lbl_8063D4A0->_1098;
            }
            fn_80058FD4(255.0f * (1.0f - fade), 0);
            break;
        case 12:
            fn_80058FD4(0, 0);
            lbl_8063D4A0->_10a8 = 13;
            break;
        case 13: lbl_8063D4A0->_10a8 = 14; break;
        case 14: lbl_8063D4A0->_10a8 = 15; break;
    }
}

// TODO Frame time from _10a0, 0 while paused.
f32 fn_800597C4() {
    if (fn_801E07E8()) {
        return 0.0f;
    }
    if (fn_80007084()) {
        return 0.0f;
    }
    if (GSrender::sInstance->getHomeMenuActive()) {
        return 0.0f;
    }
    return lbl_8063D4A0->_10a0 / 1000.0f / 1000.0f;
}

// TODO Loads the archive of a row of lbl_803FB880 for the language of fn_80058BA4.
bool fn_8005983C(int arg0) {
    return GSfsys::loadFsys(lbl_803FB880[arg0][fn_80058BA4()]);
}

// TODO Releases the archive loaded by fn_8005983C.
void fn_80059884(int arg0) {
    const u32 *fsysIds = lbl_803FB880[arg0];
    GScache::freeFsysCacheEntries(fsysIds[fn_80058BA4()]);
    GSfsys::fn_80249890(fsysIds[fn_80058BA4()]);
}
