#include "main.hpp"

#include ".unsorted/8000748C.hpp"
#include ".unsorted/800097D8.hpp"
#include ".unsorted/8000AAC4.hpp"
#include ".unsorted/8000ADC0.hpp"
#include ".unsorted/80024914.hpp"
#include ".unsorted/800477E8.hpp"
#include ".unsorted/8004D724.hpp"
#include ".unsorted/800559D4.hpp"
#include ".unsorted/80157854.hpp"
#include ".unsorted/80158E50.hpp"
#include ".unsorted/8015D390.hpp"
#include ".unsorted/80162B70.hpp"
#include ".unsorted/80164FA0.hpp"
#include ".unsorted/801697AC.hpp"
#include ".unsorted/80249BA0.hpp"
#include ".unsorted/80249D38.hpp"
#include "gs/GScache.hpp"
#include "gs/GSfsys.hpp"
#include "gs/GSinput.hpp"
#include "gs/GSlinkedList.hpp"
#include "gs/GSmath.hpp"
#include "gs/GSmem.hpp"
#include "gs/GSrender.hpp"
#include "gs/GStask.hpp"
#include "gs/GSthread.hpp"
#include "gs/GStimeline.hpp"
#include "gs/GSvideo.hpp"
#include <nw4r/snd/snd_SoundSystem.h>

#include <revolution/ai.h>
#include <revolution/os.h>
#include <revolution/types.h>
#include <revolution/vi.h>

#include "common.hpp"

void fn_80006980(u32, void *);
void fn_80006A00(u32, void *);
void fn_80006A84(u32, void *);
void *fn_80006A88(void *);
void *fn_80006FD4(void *);
void fn_800071F8();
void fn_80007260();
void fn_800072C4();

void fn_8000748C();
void fn_8021C274(u32);
void fn_802353F8(void *);
void fn_80237794(void *, u32);

struct UnkStruct1 {
    u8 _0;
    u16 _2;
    u32 _4;
    u32 _8;
    u32 _C;
    u32 _10;
    u16 _14;
    u8 _16;
    u8 _17;
};

class UnkClass1 {
public:
    u8 unk[0x2c];

    UnkClass1(u32);
};

extern GSfsysFileTypeHandler *lbl_8044E828;

// TODO(samm) Name all the heaps
MEMHeapHandle gUnkHeap1;
MEMHeapHandle gUnkHeap2;
MEMHeapHandle gSoundHeap;
MEMHeapHandle gUnkHeap4;
MEMHeapHandle gGameHeap;
u8 lbl_8063E8FC;
/* 0x8063E8FD */ u8 lbl_8063E8FD;
u8 lbl_8063E8FE;
u8 lbl_8063E8FF;
u8 lbl_8063E900;
/* 0x8063E904 */ GSdvdError lbl_8063E904;
/* 0x8063E908 */ void *lbl_8063E908;
/* 0x8063E90C */ u32 *lbl_8063E90C;

u32 lbl_8063F600;

// TODO Name: line heights that fn_80006ED4 gives to the texts instead of lbl_803FD8DC.
/* 0x803E22C0 */ static const s16 lbl_803E22C0[10] = {33, 25, 17, 33, 25, 17, 25, 17, 25, 17};

// "main render"
void fn_80006980(u32, void *) {
    // TODO(samm) Single inline?
    u8 refreshRate = GSvideo::getInstance()->getRefreshRate();
    f32 deltaTime = GSvideo::getInstance()->fn_8023FFEC() / refreshRate;

    GSrender::sInstance->update(deltaTime > 0.f ? deltaTime : 0.f);
    GSrender::sInstance->draw();

    if (lbl_8063E8FC) {
        fn_8000AE8C();
    }
}

// "input"
void fn_80006A00(u32, void *) {
    GSinputManager *inputManager = GSinput::getInputManager();
    if (inputManager) {
        u8 refreshRate = GSvideo::getInstance()->getRefreshRate();
        f32 deltaTime = GSvideo::getInstance()->fn_8023FFEC() / refreshRate;

        inputManager->fn_80244390(deltaTime > 0.f ? deltaTime : 0.f);
    }
    fn_800074C0();
}

// "main"
void fn_80006A84(u32, void *) {
    fn_80055D94();
}

void *fn_80006A88(void *param1) {
    OSInitFastCast();

    GSfile::setErrorCallbacks(fn_80007090, fn_80007164);
    GSfsys::init(0x40, 0, 0, 0);
    GSfsys::setFileTypeHandlers(lbl_8044E828);
    fn_8005925C(1);

    while (!fn_8005924C()) {
        GSthreadManager::sInstance->sleepCurrentThread();
    }

    fn_80162F48(gUnkHeap4);
    fn_8021C274(0x20);
    fn_8000ADC0("sound/pbr_sound.brsar", gSoundHeap);
    fn_8000AEB0(fn_80058B10(0));
    fn_8000C7E8();
    fn_8000C764();
    fn_8015D3D0();
    fn_8000A73C();
    // inline_func(lbl_8063F698, fn_8000A77C, fn_8000A790);
    // lbl_8063F698->_172C = fn_80058178;
    fn_8000AC94();
    fn_8000748C();
    GSthreadManager::sInstance->createThread(100, fn_80006FD4, NULL, 0x4000, 8, OS_THREAD_ATTR_DETACH);

    return 0;
}

int main(void) {
    u8 *var1, *var2;
    u32 var3, var4;
    struct UnkStruct1 var5;
    u32 var6, taskID;

    lbl_8063E8FC = 0;

    GSmath::init();
    GSmem::init();
    GSfsys::initFsysDataHeap();
    GSfsys::initFsysCacheHeap();

    // TODO(samm) Consider inline function(s)
    var1 = (u8 *)OSGetMEM1ArenaLo();
    var2 = (u8 *)OSGetMEM1ArenaHi();
    var3 = var2 - var1 - 0x100000;
    if (var3 > 0x1500000) {
        var3 = 0x1500000;
    }
    gUnkHeap1 = GSmem::createHeap(var1, var3, MEM_HEAP_OPT_THREAD_SAFE);
    OSSetMEM1ArenaLo(var1 + var3);

    var1 = (u8 *)OSGetMEM1ArenaLo();
    var2 = (u8 *)OSGetMEM1ArenaHi();
    var3 = var2 - var1;
    if (var3 > 0x100000) {
        var3 = 0x100000;
    }
    gGameHeap = GSmem::createHeap(var1, var3, MEM_HEAP_OPT_THREAD_SAFE);
    OSSetMEM1ArenaLo(var1 + var3);

    var1 = (u8 *)OSGetMEM2ArenaLo();
    var2 = (u8 *)OSGetMEM2ArenaHi();
    var3 = var2 - var1;
    if (var3 > 0xc00000) {
        var3 = 0xc00000;
    }
    gSoundHeap = GSmem::createHeap(var1, var3, MEM_HEAP_OPT_THREAD_SAFE);
    OSSetMEM2ArenaLo(var1 + var3);

    var1 = (u8 *)OSGetMEM2ArenaLo();
    var2 = (u8 *)OSGetMEM2ArenaHi();
    var3 = var2 - var1;
    if (var3 > 0x100000) {
        var3 = 0x100000;
    }
    gUnkHeap4 = GSmem::createHeap(var1, var3, MEM_HEAP_OPT_THREAD_SAFE);
    OSSetMEM2ArenaLo(var1 + var3);

    var1 = (u8 *)OSGetMEM2ArenaLo();
    var2 = (u8 *)OSGetMEM2ArenaHi();
    var3 = var2 - var1;
    gUnkHeap2 = GSmem::createHeap(var1, var3, MEM_HEAP_OPT_THREAD_SAFE);
    OSSetMEM2ArenaLo(var1 + var3);

    GSmem::setDefaultHeap(gUnkHeap1);

    var4 = 0xC000;
    GSlinkedList::init(var4);
    GSunk::fn_80249BA0(var4 - 0x4000, 2);

    GScache::fn_801DB978(0);

    GStask::init(32, 4);

    GScache::initFileCache(400);

    // TODO(samm) ???
    var5._16 = 1;
    var5._17 = 1;
    var5._8 = 0x100000;
    var5._C = 0x10;
    var5._10 = 0x20;
    var5._4 = 0;
    var5._0 = 2;
    var5._2 = 0x1e0;
    var5._14 = 0x80;
    new UnkClass1(0x20);
    fn_802353F8(&var5);

    GSrender::sInstance->fn_80237794(0);

    VIEnableDimming(TRUE);
    VISetTimeToDimming(VI_DM_10M);

    GSinput::init(2);

    taskID = GStask::createTask(TASK_TYPE_MAIN, 0, NULL, fn_80006980);
    GStask::setTaskName(taskID, "main render");
    taskID = GStask::createTask(TASK_TYPE_MAIN, 1, NULL, fn_80006A00);
    GStask::setTaskName(taskID, "input");
    taskID = GStask::createTask(TASK_TYPE_MAIN, 128, NULL, fn_80006A84);
    GStask::setTaskName(taskID, "main");

    GSthread::init(32);
    GStimeline::init(32);

    OSSetPowerCallback(fn_80007338);
    OSSetResetCallback(fn_800072C4);

    fn_8005925C(0);

    GSthreadManager::sInstance->createThread(1, fn_80006A88, NULL, 0x4000, 0, OS_THREAD_ATTR_DETACH);

    fn_80059208();

    while (1) {
        if (lbl_8063E8FF) {
            lbl_8063E8FF = 0;
            OSSetResetCallback(fn_800072C4);
        }
        if (lbl_8063E8FE) {
            fn_800071F8();
        }
        if (lbl_8063E900) {
            fn_80007260();
        }
        GStask::runMainTasks();
    }
}

// TODO Name: sets up the texts of the game from fsys 10, then the blocks for the message files.
void fn_80006ED4() {
    u16 *glyphs = (u16 *)GScache::getCachedFile(10, 0x880000);
    u32 *messageIndex = (u32 *)GScache::getCachedFile(10, 0x8B0000);
    if (glyphs != NULL && messageIndex != NULL) {
        fn_8024FFC4(glyphs, messageIndex, fn_8015C320, fn_8015C308, fn_8015C35C, NULL, const_cast<s16 *>(lbl_803E22C0));
    }
    GScache::freeFileCacheEntry(10, 0x880000);
    GScache::freeFileCacheEntry(10, 0x8B0000);

    fn_8025004C(GScache::getCachedFile(10, 0x8A1600));
    fn_80250654(15);

    lbl_8063E908 = GSmem::allocFromHeap(gUnkHeap2, 0xB0000);
    lbl_8063E90C = (u32 *)GSmem::allocFromHeap(gUnkHeap2, 0xC0000);
    fn_80058778(TRUE);
}

// TODO Name: called once by fn_80006FD4, after the other setup functions.
void fn_80006FB0() {
    fn_800559D4();
    fn_80157854();
}

// TODO Name: the thread that fn_80006A88 starts; "main render" updates the sound system once lbl_8063E8FC is set.
void *fn_80006FD4(void *) {
    OSInitFastCast();

    GSfsys::loadFsys(10);
    fn_801697AC();
    GStask::fn_80224074(0);
    fn_80024E54();
    GScache::getCachedFile(10, 0x8D1200);
    fn_800477E8();
    fn_8004D724();
    fn_80006ED4();
    fn_80006FB0();
    lbl_8063E8FC = 1;

    while (1) {
        GSthreadManager::sInstance->sleepCurrentThread();
    }
}

// TODO Name: the flag that fn_8000705C sets, and that fn_80007070 and the reset and power callbacks clear.
BOOL fn_80007084() {
    return lbl_8063E8FD;
}

// TODO Name: fn_8000A814, fn_800563EC (unless its arg1 is TRUE) and fn_800C5968 test this before they play a sound.
BOOL fn_8000708C() {
    return fn_8000B2C8();
}

// TODO Name: restarts the game after the reset button, once no load or save runs.
void fn_800071F8() {
    if (!fn_8015D4EC()) {
        GSinput::fn_802448BC();
        GSfile::disableAsyncCallbacks();
        OSSetIdleFunction(NULL, NULL, NULL, 0);
        nw4r::snd::SoundSystem::PrepareReset();
        nw4r::snd::SoundSystem::WaitForResetReady();
        AIRegisterDMACallback(NULL);
        GSrender::sInstance->fn_802310C0();
        OSRestart(0);
    }
}

// TODO Name: turns the console off after the power button, once no load or save runs.
void fn_80007260() {
    if (!fn_8015D4EC()) {
        GSinput::fn_802448BC();
        GSfile::disableAsyncCallbacks();
        OSSetIdleFunction(NULL, NULL, NULL, 0);
        nw4r::snd::SoundSystem::PrepareReset();
        nw4r::snd::SoundSystem::WaitForResetReady();
        AIRegisterDMACallback(NULL);
        GSrender::sInstance->fn_802310C0();
        OSShutdownSystem();
    }
}

// TODO Name: the reset callback; main calls fn_800071F8 when lbl_8063E8FE is set.
void fn_800072C4() {
    if (lbl_8063E900) {
        return;
    }
    if (fn_80164FA0()) {
        lbl_8063E8FF = 1;
        return;
    }
    if (!lbl_8063E8FE) {
        lbl_8063E8FD = 0;
    }
    if (fn_80009838()) {
        fn_800098FC(FALSE);
        return;
    }
    lbl_8063E8FE = 1;
}

// TODO Name: the power callback; main calls fn_80007260 when lbl_8063E900 is set.
void fn_80007338() {
    if (fn_80009838()) {
        fn_800098FC(TRUE);
        return;
    }
    if (lbl_8063E8FE) {
        lbl_8063E8FE = 0;
    }
    if (!lbl_8063E900) {
        lbl_8063E8FD = 0;
    }
    lbl_8063E900 = 1;
}

// TODO Name: the seconds that animations advance by, limited to four frames.
f32 fn_8000739C() {
    u8 refreshRate = GSvideo::getInstance()->getRefreshRate();
    f32 maxDeltaTime = 4.f / refreshRate;

    if (GSrender::sInstance->_unkCondition1()) {
        return 0.f;
    }

    f32 deltaTime = GSvideo::getInstance()->fn_8023FFEC() / refreshRate;
    deltaTime = deltaTime > 0.f ? deltaTime : 0.f;
    if (deltaTime > maxDeltaTime) {
        deltaTime = maxDeltaTime;
    }
    return deltaTime;
}
