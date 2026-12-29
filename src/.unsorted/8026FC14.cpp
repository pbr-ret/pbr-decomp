// Imported from koopthekoopa/wii-ipl (CC0), libs/RVL_SDK/src/os/OSMutex.c; only OSInitCond and OSSignalCond
// Imported from SMGCommunity/Petari (CC0), src/RVL_SDK/os/OSReboot.c; without __OSNextPartitionType
#include ".unsorted/8026FC14.hpp"

#include <private/os.h>
#include <revolution/os.h>

extern "C" {

void OSInitCond(OSCond *cond) {
    OSInitThreadQueue(&cond->queue);
}

void OSSignalCond(OSCond *cond) {
    OSWakeupThread(&cond->queue);
}

/* 0x8063FAD0 */ static void *SaveStart = NULL;
/* 0x8063FAD4 */ static void *SaveEnd = NULL;

void __OSReboot(u32 resetCode, u32 bootDol) {
    char *argvToPass;
    OSDisableInterrupts();
    OSSetArenaLo(EXEC_WORK_ARENA_LO);
    OSSetArenaHi(EXEC_WORK_ARENA_HI);
    argvToPass = NULL;
    __OSBootDol(bootDol, resetCode | 0x80000000, &argvToPass);
}

void OSGetSaveRegion(void **start, void **end) {
    *start = SaveStart;
    *end = SaveEnd;
}

} // extern "C"
