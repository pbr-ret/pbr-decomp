// Imported from doldecomp/ogws (CC0), src/revolution/OS/OSExec.c
// and SMGCommunity/Petari (CC0), src/RVL_SDK/os/OSExec.c
#include <private/dvd.h>
#include <private/hollywood.h>
#include <private/ios.h>
#include <private/ipc.h>
#include <private/os.h>
#include <private/os/OSExec.h>
#include <private/os/OSInterrupt.h>
#include <private/os/OSReset.h>
#include <private/os/OSStateTM.h>
#include <revolution/dvd.h>
#include <revolution/gx.h>
#include <revolution/os.h>
#include <stdio.h>
#include <string.h>

// From doldecomp/ogws (CC0), include/revolution/ESP/esp.h
enum {
    ES_IOCTLV_LAUNCH_TITLE         = 8,
    ES_IOCTLV_GET_NUM_TICKET_VIEWS = 18,
    ES_IOCTLV_GET_TICKET_VIEWS     = 19,
    ES_IOCTLV_GET_TITLE_ID         = 32,
};

#define MENU_TITLE_ID 0x0000000100000002
#define TICKET_VIEW_SIZE 0xD8

#define TICKET_VIEW_MAX 224

#define APPLOADER_ADDR OSPhysicalToCached(0x01200000)
#define REBOOT_ADDR OSPhysicalToCached(0x01330000)

#define BOOT_REGION_START (*(void **)OSPhysicalToCached(0x012FDFF0))
#define BOOT_REGION_END (*(void **)OSPhysicalToCached(0x012FDFEC))

#define BOOT_ARGS_SIZE 0x2000

#define NEWAPPLOADER_DATE "2004/02/01"

typedef struct ImgHeader {
    char date[16];  // 0x00
    u32 entry;      // 0x10
    u32 size;       // 0x14
    u32 rebootSize; // 0x18
    u32 reserved;   // 0x1C
} ImgHeader;

typedef void (*AppInitFunc)(void (*report)(const char *, ...));
typedef BOOL (*AppGetNextFunc)(void **addr, u32 *length, u32 *offset);
typedef void *(*AppGetEntryFunc)(void);
typedef void (*AppInterfaceFunc)(AppInitFunc *init, AppGetNextFunc *getNext, AppGetEntryFunc *getEntry);

s32 __OSCurrentTGCOffset ADDRESS(OS_BASE_CACHED | 0x30F4);

extern u32 __DVDLayoutFormat;

static volatile BOOL Prepared;

static DVDGameTOC *gameToc;
static DVDPartitionInfo *partInfo;
static DVDPartitionInfo *bootGameInfo;
static ESTitleMeta *tmd;

BOOL __OSInReboot;
static volatile u32 DVDLowIntType;

static DVDDiskID diskId ALIGN32;
static ESTitleMeta tmdBuffer ALIGN64;
static DVDPartitionInfo partInfoBuffer[4] ALIGN32;
static DVDGameTOC gameTocBuffer[4] ALIGN32;
static ESTicketView views[TICKET_VIEW_MAX] ALIGN32;

static s32 _ES_InitLib(s32 *fd);
static s32 _ES_GetTicketViews(s32 *fd, u64 tid, void *pViews, u32 *count);
static s32 _ES_LaunchTitle(s32 *fd, u64 tid, void *pViews) NO_INLINE;
static s32 _ES_GetTitleId(s32 *fd, u64 *tidOut);
static s32 _ES_CloseLib(s32 *fd);

static BOOL PackArgs(void *addr, s32 argc, char *argv[]) {
    s32 numArgs;
    char *bootInfo2;
    char *ptr;
    char **list;
    u32 i;

    bootInfo2 = (char *)addr;
    memset(bootInfo2, 0, BOOT_ARGS_SIZE);

    if (argc == 0) {
        *(u32 *)&bootInfo2[8] = 0;
    } else {
        numArgs = argc;
        ptr = bootInfo2 + BOOT_ARGS_SIZE;
        while (--argc >= 0) {
            ptr -= (strlen(argv[argc]) + 1);
            strcpy(ptr, argv[argc]);
            argv[argc] = (char *)(ptr - bootInfo2);
        }

        list = (char **)(bootInfo2 + ((ptr - bootInfo2) & ~3));
        list -= numArgs + 1;

        for (i = 0; i < numArgs + 1; i++) {
            list[i] = argv[i];
        }

        *(s32 *)(list - 1) = numArgs;
        *(u32 *)&bootInfo2[8] = (u32)((char *)(list - 1) - bootInfo2);
    }

    return TRUE;
}

// clang-format off
static asm void Run(register void *entryPoint) {
    fralloc
    bl      ICFlashInvalidate
    sync
    isync
    mtctr   entryPoint
    bctr
    frfree
    blr
}
// clang-format on

static void Callback(s32 result, DVDCommandBlock *block) {
    Prepared = TRUE;
}

void __OSGetExecParams(OSExecParams *out) {
    if ((void *)__OSExecParamsAddr >= OSPhysicalToCached(0)) {
        memcpy(out, __OSExecParamsAddr, sizeof(OSExecParams));
    } else {
        out->valid = 0;
    }
}

static void __OSSetExecParams(const OSExecParams *params, OSExecParams *addr) {
    memcpy(addr, params, sizeof(OSExecParams));
    __OSExecParamsAddr = addr;
}

static void callback(u32 intType) {
    DVDLowIntType = intType;
}

void __OSLaunchNextFirmware(void) {
    u8 i;
    s32 result;
    ESTicketView *ticket = views;
    u32 count = 1;
    s32 fd = -1;
    u64 version;
    GXColor fg = {255, 255, 255, 0};

    DVDLowIntType = 0;
    DVDLowClosePartition(callback);
    while (DVDLowIntType == 0) {
        ;
    }

    if (DVDLowIntType != 1) {
        OSReport("\nsecurity error(%d) has occurred", DVDLowIntType);
        __OSReturnToMenuForError();
    }

    gameToc = gameTocBuffer;
    DVDLowIntType = 0;
    DVDLowUnencryptedRead(gameToc, OSRoundUp32B(sizeof(DVDGameTOC)), 0x40000 >> 2, callback);
    while (DVDLowIntType == 0) {
        ;
    }

    if (DVDLowIntType != 1) {
        OSReport("\nsecurity error(%d) has occurred", DVDLowIntType);
        __OSReturnToMenuForError();
    }

    partInfo = partInfoBuffer;
    DVDLowIntType = 0;
    DVDLowUnencryptedRead(partInfo, sizeof(partInfoBuffer), (u32)gameToc->partitionInfo, callback);
    while (DVDLowIntType == 0) {
        ;
    }

    if (DVDLowIntType != 1) {
        OSReport("\nsecurity error(%d) has occurred", DVDLowIntType);
        __OSReturnToMenuForError();
    }

    bootGameInfo = NULL;
    for (i = 0; i < gameToc->partitionCount; i++) {
        if (partInfo->partitionType == 0) {
            bootGameInfo = partInfo;
        }

        partInfo++;
    }

    DVDLowIntType = 0;
    DVDLowOpenPartition((u32)bootGameInfo->partition, NULL, 0, NULL, &tmdBuffer, callback);
    while (DVDLowIntType == 0) {
        ;
    }

    if (DVDLowIntType != 1) {
        OSReport("\nsecurity error(%d) has occurred", DVDLowIntType);
        __OSReturnToMenuForError();
    }

    DVDLowIntType = 0;
    DVDLowClosePartition(callback);
    while (DVDLowIntType == 0) {
        ;
    }

    if (DVDLowIntType != 1) {
        OSReport("\nsecurity error(%d) has occurred", DVDLowIntType);
        __OSReturnToMenuForError();
    }

    tmd = &tmdBuffer;
    version = tmd->head.sysVersion;

    result = _ES_InitLib(&fd);
    if (result != IPC_RESULT_OK) {
        OSReport("\nsecurity error(%d) has occurred", result);
        __OSHotReset();
    }

    result = _ES_GetTicketViews(&fd, version, NULL, &count);
    if (count != 1 || result != IPC_RESULT_OK) {
        OSReport("\nsecurity error(%d) has occurred", result);
        __OSHotReset();
    }

    result = _ES_GetTicketViews(&fd, version, ticket, &count);
    if (result != IPC_RESULT_OK) {
        OSReport("\nsecurity error(%d) has occurred", result);
        __OSHotReset();
    }

    result = _ES_LaunchTitle(&fd, version, ticket);
    if (result != IPC_RESULT_OK) {
        OSReport("\nsecurity error(%d) has occurred", result);
        __OSHotReset();
    }

    _ES_CloseLib(&fd);

    DVDLowInit();
    DVDLowIntType = 0;
    DVDLowReadDiskID(&diskId, callback);
    while (DVDLowIntType == 0) {
        ;
    }

    if (DVDLowIntType != 1) {
        OSReport("\nsecurity error(%d) has occurred", DVDLowIntType);
        __OSReturnToMenuForError();
    }

    gameToc = gameTocBuffer;
    DVDLowIntType = 0;
    DVDLowUnencryptedRead(gameToc, OSRoundUp32B(sizeof(DVDGameTOC)), 0x40000 >> 2, callback);
    while (DVDLowIntType == 0) {
        ;
    }

    if (DVDLowIntType != 1) {
        OSReport("\nsecurity error(%d) has occurred", DVDLowIntType);
        __OSReturnToMenuForError();
    }

    partInfo = partInfoBuffer;
    DVDLowIntType = 0;
    DVDLowUnencryptedRead(partInfo, sizeof(partInfoBuffer), (u32)gameToc->partitionInfo, callback);
    while (DVDLowIntType == 0) {
        ;
    }

    if (DVDLowIntType != 1) {
        OSReport("\nsecurity error(%d) has occurred", DVDLowIntType);
        __OSReturnToMenuForError();
    }

    bootGameInfo = NULL;
    for (i = 0; i < gameToc->partitionCount; i++) {
        if (partInfo->partitionType == 0) {
            bootGameInfo = partInfo;
        }

        partInfo++;
    }

    DVDLowIntType = 0;
    DVDLowOpenPartition((u32)bootGameInfo->partition, NULL, 0, NULL, &tmdBuffer, callback);
    while (DVDLowIntType == 0) {
        ;
    }

    if (DVDLowIntType != 1) {
        OSReport("\nsecurity error(%d) has occurred", DVDLowIntType);
        __OSReturnToMenuForError();
    }
}

void __OSLaunchMenu(void) {
    s32 result;
    void *pviews = views;
    u32 count = 1;
    s32 fd = -1;
    GXColor fg = {255, 255, 255, 0};

    if (_ES_InitLib(&fd) != IPC_RESULT_OK) {
        return;
    }

    // Get num ticket views
    result = _ES_GetTicketViews(&fd, MENU_TITLE_ID, NULL, &count);
    if (count != 1 || result != IPC_RESULT_OK) {
        return;
    }

    // Get ticket views
    if (_ES_GetTicketViews(&fd, MENU_TITLE_ID, pviews, &count) != IPC_RESULT_OK) {
        return;
    }

    // Launch title
    if (_ES_LaunchTitle(&fd, MENU_TITLE_ID, pviews) != IPC_RESULT_OK) {
        return;
    }

    while (TRUE) {
        ;
    }
}

void __OSRelaunchTitle(void) {
    s32 result;
    void *tickets;
    u64 titleId ALIGN32;
    u32 count = 1;
    s32 fd = -1;

    result = _ES_InitLib(&fd);
    if (result != IPC_RESULT_OK) {
        return;
    }

    result = _ES_GetTitleId(&fd, &titleId);
    if (result != IPC_RESULT_OK) {
        return;
    }

    result = _ES_GetTicketViews(&fd, titleId, NULL, &count);
    if (result != IPC_RESULT_OK) {
        return;
    }

    tickets = OSAllocFromMEM1ArenaLo(count * sizeof(ESTicketView), 32);
    result = _ES_GetTicketViews(&fd, titleId, tickets, &count);
    if (result != IPC_RESULT_OK) {
        return;
    }

    result = _ES_LaunchTitle(&fd, titleId, tickets);
    if (result != IPC_RESULT_OK) {
        return;
    }

    while (TRUE) {
        ;
    }
}

static void ReadDisc(void *addr, u32 length, u32 offset) {
    DVDCommandBlock block;

    DVDReadAbsAsyncPrio(&block, addr, length, offset, NULL, 0);

    while (DVDGetCommandBlockStatus(&block) != DVD_STATE_IDLE) {
        if (DVDGetCommandBlockStatus(&block) > DVD_STATE_WAITING || DVDGetCommandBlockStatus(&block) < DVD_STATE_IDLE) {
            __OSReturnToMenuForError();
        }
    }
}

static u32 GetApploaderPosition(void) {
    static s32 apploaderPosition;

    if (apploaderPosition != 0) {
        return apploaderPosition;
    }

    if (__OSCurrentTGCOffset != 0) {
        u32 *tgcHeader;
        s32 apploaderOffsetInTGC;

        tgcHeader = OSAllocFromMEM1ArenaLo(64, 32);
        ReadDisc(tgcHeader, 64, __OSCurrentTGCOffset >> 2);
        apploaderOffsetInTGC = tgcHeader[14];
        apploaderPosition = (__OSCurrentTGCOffset + apploaderOffsetInTGC) >> 2;
    } else {
        apploaderPosition = 0x2440 >> 2;
    }

    return apploaderPosition;
}

static ImgHeader *LoadApploader(void) {
    ImgHeader *header;

    header = OSAllocFromMEM1ArenaLo(sizeof(ImgHeader), 32);
    ReadDisc(header, sizeof(ImgHeader), GetApploaderPosition());
    ReadDisc(APPLOADER_ADDR, OSRoundUp32B(header->size), GetApploaderPosition() + (sizeof(ImgHeader) >> 2));
    ICInvalidateRange(APPLOADER_ADDR, OSRoundUp32B(header->size));

    return header;
}

static BOOL IsNewApploader(ImgHeader *header) {
    return strncmp(header->date, NEWAPPLOADER_DATE, 10) > 0 ? TRUE : FALSE;
}

static void *LoadDol(const OSExecParams *params, AppInterfaceFunc getInterface) {
    AppInitFunc appInit;
    AppGetNextFunc appGetNext;
    AppGetEntryFunc appGetEntry;
    void *addr;
    u32 length;
    u32 offset;
    OSExecParams *paramsWork;

    getInterface(&appInit, &appGetNext, &appGetEntry);
    paramsWork = OSAllocFromMEM1ArenaLo(sizeof(OSExecParams), 1);
    __OSSetExecParams(params, paramsWork);
    appInit(OSReport);
    OSSetArenaLo(paramsWork);

    while (appGetNext(&addr, &length, &offset)) {
        ReadDisc(addr, length, offset >> __DVDLayoutFormat);
    }

    return appGetEntry();
}

static void StartDol(const OSExecParams *params, void *entry) {
    OSExecParams *paramsWork;

    paramsWork = OSAllocFromMEM1ArenaLo(sizeof(OSExecParams), 1);
    __OSSetExecParams(params, paramsWork);
    PI_WRITE_REG(0x24, 7);
    OSDisableInterrupts();
    Run(entry);
}

void __OSBootDolSimple(u32 dolOffset, u32 restartCode, void *regionStart, void *regionEnd, BOOL argsUseDefault, s32 argc, char **argv) {
    OSExecParams *params;
    void *dolEntry;
    ImgHeader *header;

    OSDisableInterrupts();

    params = OSAllocFromMEM1ArenaLo(sizeof(OSExecParams), 1);
    params->valid = TRUE;
    params->restartCode = restartCode;
    params->regionStart = regionStart;
    params->regionEnd = regionEnd;
    params->argsUseDefault = argsUseDefault;

    if (!argsUseDefault) {
        params->argsAddr = OSAllocFromMEM1ArenaLo(BOOT_ARGS_SIZE, 1);
        PackArgs(params->argsAddr, argc, argv);
    }

    DVDInit();
    DVDSetAutoInvalidation(TRUE);
    DVDResume();

    Prepared = FALSE;
    __DVDPrepareResetAsync(Callback);

    __OSMaskInterrupts(OS_INTERRUPTMASK_MEM | OS_INTERRUPTMASK_DSP | OS_INTERRUPTMASK_AI | OS_INTERRUPTMASK_EXI | OS_INTERRUPTMASK_PI);
    __OSUnmaskInterrupts(OS_INTERRUPTMASK_PI_ACR);
    OSEnableInterrupts();

    while (Prepared != TRUE) {
        ;
    }

    __OSLaunchNextFirmware();

    header = LoadApploader();

    if (IsNewApploader(header)) {
        if (dolOffset == 0xFFFFFFFF) {
            dolOffset = GetApploaderPosition() + ((sizeof(ImgHeader) + header->size) >> 2);
        }

        params->bootDol = dolOffset;
        dolEntry = LoadDol(params, (AppInterfaceFunc)header->entry);
        StartDol(params, dolEntry);
    } else {
        BOOT_REGION_START = regionStart;
        BOOT_REGION_END = regionEnd;
        *(u8 *)OSPhysicalToCached(0x30E2) = 1;

        ReadDisc(REBOOT_ADDR, OSRoundUp32B(header->rebootSize), GetApploaderPosition() + ((sizeof(ImgHeader) + header->size) >> 2));
        ICInvalidateRange(REBOOT_ADDR, OSRoundUp32B(header->rebootSize));
        OSDisableInterrupts();
        ICFlashInvalidate();
        Run(REBOOT_ADDR);
    }
}

void __OSBootDol(u32 doloffset, u32 restartCode, char *const argv[]) {
    char doloffInString[20];
    s32 argvlen;
    char **argvToPass;
    s32 i;
    void *saveStart;
    void *saveEnd;

    OSGetSaveRegion(&saveStart, &saveEnd);
    sprintf(doloffInString, "%d", doloffset);

    argvlen = 0;
    if (argv) {
        while (argv[argvlen]) {
            argvlen++;
        }
    }

    argvlen += 1;
    argvToPass = OSAllocFromMEM1ArenaLo((argvlen + 1) * sizeof(char *), 1);
    argvToPass[0] = doloffInString;

    for (i = 1; i < argvlen; i++) {
        argvToPass[i] = argv[i - 1];
    }

    __OSBootDolSimple(0xffffffff, restartCode, saveStart, saveEnd, FALSE, argvlen, argvToPass);
}

/**
 * These were actually re(?)implemented in NANDCore/OSExec according to BBA
 */

static s32 _ES_InitLib(s32 *fd) {
    s32 result;

    // Had to remove fd initialization to match __OSLaunchMenu
    // *fd = -1;

    result = IPC_RESULT_OK;

    *fd = IOS_Open("/dev/es", IPC_OPEN_NONE);
    if (*fd < 0) {
        result = *fd;
    }

    return result;
}

static s32 _ES_GetTicketViews(s32 *fd, u64 tid, void *pViews, u32 *count) {
    s32 result;
    // TODO(kiwi) Hacky solution
    u8 work[0x120] ALIGN32;
    IOSIoVector *pVectors = (IOSIoVector *)(work + 0x0);
    u64 *pTid = (u64 *)(work + 0x20);
    u32 *pCount = (u32 *)(work + 0x40);

    // Cast is necessary
    if (*fd < 0 || count == ((void *)NULL)) {
        return -0x3F9;
    }

    if ((u32)pViews % 32 != 0) {
        return -0x3F9;
    }

    *pTid = tid;

    // NULL views ptr = get num views
    if (pViews == (void *)NULL) {
        pVectors[0].base = (u8 *)pTid;
        pVectors[0].length = sizeof(u64);
        pVectors[1].base = (u8 *)pCount;
        pVectors[1].length = sizeof(u32);

        result = IOS_Ioctlv(*fd, ES_IOCTLV_GET_NUM_TICKET_VIEWS, 1, 1, pVectors);
        if (result == IPC_RESULT_OK) {
            *count = *pCount;
        }

        return result;
    }

    if (*count == 0) {
        return -0x3F9;
    }

    *pCount = *count;

    pVectors[0].base = (u8 *)pTid;
    pVectors[0].length = sizeof(u64);
    pVectors[1].base = (u8 *)pCount;
    pVectors[1].length = sizeof(u32);
    pVectors[2].base = (u8 *)pViews;
    pVectors[2].length = *count * TICKET_VIEW_SIZE;
    return IOS_Ioctlv(*fd, ES_IOCTLV_GET_TICKET_VIEWS, 2, 1, pVectors);
}

static s32 _ES_LaunchTitle(s32 *fd, u64 tid, void *pViews) {
    // TODO(kiwi) Hacky solution
    u8 tidWork[256] ALIGN32;
    u8 vectorWork[32] ALIGN32;
    IOSIoVector *pVectors = (IOSIoVector *)vectorWork;
    u64 *pTid = (u64 *)tidWork;

    if (*fd < 0) {
        return -0x3F9;
    }

    if ((u32)pViews % 32 != 0) {
        return -0x3F9;
    }

    *pTid = tid;

    pVectors[0].base = (u8 *)pTid;
    pVectors[0].length = sizeof(u64);
    pVectors[1].base = (u8 *)pViews;
    pVectors[1].length = TICKET_VIEW_SIZE;

    return IOS_IoctlvReboot(*fd, ES_IOCTLV_LAUNCH_TITLE, 2, 0, pVectors);
}

static s32 _ES_GetTitleId(s32 *fd, u64 *tidOut) {
    s32 result;
    // TODO(kiwi) Hacky solution
    u8 tidWork[256] ALIGN32;
    u8 vectorWork[32] ALIGN32;
    IOSIoVector *pVectors = (IOSIoVector *)vectorWork;
    u64 *pTid = (u64 *)tidWork;

    // Cast is necessary
    if (*fd < 0 || tidOut == ((void *)NULL)) {
        return -0x3F9;
    }

    pVectors[0].base = (u8 *)pTid;
    pVectors[0].length = sizeof(u64);

    result = IOS_Ioctlv(*fd, ES_IOCTLV_GET_TITLE_ID, 0, 1, pVectors);
    if (result == IPC_RESULT_OK) {
        *tidOut = *pTid;
    }

    return result;
}

static s32 _ES_CloseLib(s32 *fd) {
    s32 result = IPC_RESULT_OK;

    if (*fd >= 0 && (result = IOS_Close(*fd)) == IPC_RESULT_OK) {
        *fd = -1;
    }

    return result;
}
