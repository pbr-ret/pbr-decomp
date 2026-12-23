#include ".unsorted/802ED204.hpp"

#include "decomp.h"

#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <private/ios.h>
#include <private/ipc.h>
#include <private/nwc24/NWC24Schedule.h>
#include <private/os.h>
#include <revolution/ncd.h>
#include <revolution/os.h>
#include <revolution/os/OSCond.h>
#include <revolution/soex.h>

#include "common.hpp"

extern "C" {

extern u32 lbl_8063DEC0;
extern u32 lbl_8064020C;
extern u8 lbl_80445BB0[];

#define NCD_DEVICE "/dev/net/ncd/manage"

enum {
    NCD_ERR_FAILED           = -1,
    NCD_ERR_IOS              = -2,
    NCD_ERR_INVALID_ARGUMENT = -3,
    NCD_ERR_NO_THREAD        = -5,
    NCD_ERR_NO_PROFILE       = -7,
};

enum {
    NCD_IOCTLV_LOCK_WIRELESS_DRIVER     = 1,
    NCD_IOCTLV_UNLOCK_WIRELESS_DRIVER   = 2,
    NCD_IOCTLV_READ_CONFIG              = 3,
    NCD_IOCTLV_WRITE_CONFIG             = 4,
    NCD_IOCTLV_5                        = 5,
    NCD_IOCTLV_6                        = 6,
    NCD_IOCTLV_GET_LINK_STATUS          = 7,
    NCD_IOCTLV_GET_WIRELESS_MAC_ADDRESS = 8,
};

enum {
    NCD_PROFILE_WIRED = 0x1,
    NCD_PROFILE_DHCP  = (1 << NCD_DHCP_FLAG) | (1 << NCD_DNS_FLAG),
    NCD_PROFILE_PROXY = 0x10,
};

enum {
    NCD_MEDIA_WIRELESS = 1,
    NCD_MEDIA_WIRED    = 2,
};

// size: 0x20
struct NCDResult {
    /* 0x00 */ s32 mError;
    /* 0x04 */ s32 mValue;
    /* 0x08 */ u8 _unk8[0x18];
};

// size: 0x1B60
union NCDWork {
    NCDConfig mConfig;
    u8 mMacAddress[NCD_MAC_ADDRESS_LENGTH];
    s32 mLockId;
    u8 mBuffer[0x1B60];
};

static NCDErr ExecConfigCommand(const char *caller, NCDConfig *config, s32 command);
static void LockRight();

/* 0x80579060 */ static OSMutex sMutex;
/* 0x80579080 */ static NCDResult sResult ALIGN32;
/* 0x805790A0 */ static IOSIoVector sVector[4] ALIGN32;
/* 0x8063DEA8 */ const char *__NCDVersion = "<< RVL_SDK - NCD \trelease build: Mar  9 2007 15:08:17 (0x4199_60831) >>";
/* 0x806401F0 */ static u32 sFlags;
/* 0x806401F4 */ static NCDWork *sWork;

#define SO_DEVICE "/dev/net/ip/top"

enum {
    SO_SUCCESS              = 0,
    SO_ERR_5                = -5,
    SO_ERR_6                = -6,
    SO_ERR_ALREADY          = -7,
    SO_ERR_BUSY             = -10,
    SO_ERR_26               = -26,
    SO_ERR_INVALID_ARGUMENT = -28,
    SO_ERR_NOT_INITIALIZED  = -39,
    SO_ERR_45               = -45,
    SO_ERR_48               = -48,
    SO_ERR_NO_MEMORY        = -49,
    SO_ERR_TIMEOUT          = -76,
    SO_ERR_112              = -112,
    SO_ERR_121              = -121,
    SO_ERR_FATAL            = 0x80000000,
};

enum {
    SO_IOCTL_1            = 1,
    SO_IOCTL_BIND         = 2,
    SO_IOCTL_CLOSE        = 3,
    SO_IOCTL_CONNECT      = 4,
    SO_IOCTL_FCNTL        = 5,
    SO_IOCTL_GET_SOCK_OPT = 8,
    SO_IOCTL_SET_SOCK_OPT = 9,
    SO_IOCTL_10           = 10,
    SO_IOCTL_POLL         = 11,
    SO_IOCTL_SHUTDOWN     = 14,
    SO_IOCTL_SOCKET       = 15,
    SO_IOCTL_GET_HOST_ID  = 16,
    SO_IOCTL_INET_ATON    = 21,
    SO_IOCTL_31           = 31,
};

enum {
    SO_ADDR_INFO_SIZE = 0x840,
};

// First argument of the allocator, one for each use.
enum {
    SO_MEMORY_ADDR_INFO = 10,
    SO_MEMORY_HOST_ENT  = 11,
    SO_MEMORY_REQUEST   = 12,
};

enum {
    SO_STATE_NONE        = 0,
    SO_STATE_INITIALIZED = 1,
    SO_STATE_STARTED     = 2,
};

// Values of SOSysWork::mRmState.
enum {
    SO_RM_CLOSED   = -2,
    SO_RM_CHANGING = -1,
    SO_RM_OPEN     = 0,
};

#define SO_IS_MEM2(address) (((u32)(address) & 0x1FFFFFFF) >= 0x10000000 && ((u32)(address) & 0x1FFFFFFF) < 0x18000000)

extern SOSysWork lbl_8057AAB8;
extern char lbl_8057AAD0[16];
extern const char *lbl_8063DEC8;
extern BOOL lbl_8063DECC;
extern u8 lbl_80640218;
extern s32 lbl_8064021C;
extern BOOL lbl_80640220;

static inline void setLastError(int error) {
    OSThread *thread = OSGetCurrentThread();

    if (thread != NULL) {
        thread->error = error;
    } else {
        lbl_8064021C = error;
    }
}

static inline void release(u32 name, void *buffer, s32 size) {
    if (buffer != NULL && lbl_8057AAB8.mFree != NULL) {
        lbl_8057AAB8.mAllocCount--;
        lbl_8057AAB8.mFree(name, buffer, size);
    }
}

static inline void *allocate(u32 name, s32 size) {
    void *buffer = lbl_8057AAB8.mAlloc(name, size);
    if (buffer != NULL) {
        lbl_8057AAB8.mAllocCount++;
        if (lbl_8063DECC && !SO_IS_MEM2(buffer)) {
            release(name, buffer, size);
            buffer = NULL;
        }
    }
    return buffer;
}

static inline int convertNwc24Error(NWC24Err nwc24Error, s32 socketError) {
    int result = SO_ERR_INVALID_ARGUMENT;

    switch (nwc24Error) {
        case NWC24_OK:                 result = SO_SUCCESS; break;
        case NWC24_ERR_MUTEX:
        case NWC24_ERR_NOT_FOUND:      result = SO_ERR_48; break;
        case NWC24_ERR_CONFIG_NETWORK:
        case NWC24_ERR_FAILED:         result = socketError; break;
        case NWC24_ERR_FATAL:          result = SO_ERR_FATAL; break;
        case NWC24_ERR_INPROGRESS:     result = SO_ERR_26; break;
    }
    return result;
}

// Waits for the link, opens the socket driver and starts the sockets of NWC24. A deadline of 0 means no limit.
static inline int openRm(OSTime deadline) {
    NCDErr linkStatus;
    while (TRUE) {
        linkStatus = NCDGetLinkStatus();
        if (linkStatus != NCD_RESULT_INPROGRESS && linkStatus != 1) {
            break;
        }
        OSSleepMilliseconds(100);
        if (deadline != 0 && deadline < __OSGetSystemTime()) {
            if (linkStatus == 1) {
                return SO_ERR_121;
            }
            return SO_ERR_FATAL;
        }
    }
    if (linkStatus < 0) {
        return SO_ERR_FATAL;
    }
    if (linkStatus == 2) {
        return SO_ERR_45;
    }

    while (TRUE) {
        lbl_8057AAB8.mFd = IOS_Open(SO_DEVICE, 0);
        if (lbl_8057AAB8.mFd != IPC_RESULT_NOEXISTS) {
            break;
        }
        OSSleepMilliseconds(100);
        if (deadline != 0 && deadline < __OSGetSystemTime()) {
            return SO_ERR_FATAL;
        }
    }
    if (lbl_8057AAB8.mFd < 0) {
        return SO_ERR_FATAL;
    }

    int result = SO_SUCCESS;
    s32 socketError = 0;
    NWC24Err nwc24Error;
    while (TRUE) {
        nwc24Error = NWC24iStartupSocket(&socketError);
        if (nwc24Error != NWC24_ERR_INPROGRESS) {
            break;
        }
        OSSleepMilliseconds(100);
        if (deadline != 0 && deadline < __OSGetSystemTime()) {
            result = SO_ERR_FATAL;
            break;
        }
    }
    if (result == SO_SUCCESS) {
        result = convertNwc24Error(nwc24Error, socketError);
    }
    if (result != SO_SUCCESS) {
        if (IOS_Close(lbl_8057AAB8.mFd) < 0) {
            result = SO_ERR_FATAL;
        } else {
            lbl_8057AAB8.mFd = -1;
        }
    }
    return result;
}

s32 NCDSetNwc24Permission(BOOL permission) {
    s32 result;

    if (OSGetCurrentThread() == NULL) {
        return NCD_ERR_NO_THREAD;
    }

    LockRight();
    s32 lockResult = NWC24iLockSocket();
    if (lockResult == NWC24_OK) {
        result = ExecConfigCommand("NCDSetNwc24Permission", NULL, NCD_IOCTLV_READ_CONFIG);
        if (result == 0) {
            sWork->mConfig.nwc24Permission = permission;
            result = ExecConfigCommand("NCDSetNwc24Permission", NULL, NCD_IOCTLV_WRITE_CONFIG);
        }
        NWC24iUnlockSocket();
    } else if (lockResult == NWC24_ERR_MUTEX) {
        result = NCD_RESULT_4;
    } else if (lockResult == NWC24_ERR_INPROGRESS) {
        result = NCD_RESULT_INPROGRESS;
    } else {
        result = NCD_ERR_IOS;
    }
    OSUnlockMutex(&sMutex);

    return result;
}

NCDErr NCDGetCurrentIfConfig(NCDIfConfig *config) {
    s32 result = 0;

    if (config == (void *)NULL) {
        return NCD_ERR_INVALID_ARGUMENT;
    }

    LockRight();
    result = ExecConfigCommand("NCDGetCurrentIfConfig", NULL, NCD_IOCTLV_READ_CONFIG);
    if (result == 0) {
        NCDConfig *current = &sWork->mConfig;
        s32 index = sResult.mValue;
        if (index < 0 || index >= 3) {
            result = NCD_ERR_NO_PROFILE;
        } else {
            NCDProfile *profile = &current->profiles[index];
            if (profile->flags & NCD_PROFILE_WIRED) {
                config->selectedMedia = NCD_MEDIA_WIRED;
                memcpy(&config->netif.wired, &profile->netif.wired, sizeof(config->netif.wired));
            } else {
                config->selectedMedia = NCD_MEDIA_WIRELESS;
                memcpy(&config->netif.wireless, &profile->netif.wireless, sizeof(config->netif.wireless));
            }
            config->linkTimeout = current->linkTimeout;
        }
    }
    OSUnlockMutex(&sMutex);

    return result;
}

NCDErr NCDGetCurrentIpConfig(NCDIpConfig *config) {
    s32 result = 0;

    if (config == (void *)NULL) {
        return NCD_ERR_INVALID_ARGUMENT;
    }

    LockRight();
    result = ExecConfigCommand("NCDGetCurrentIpConfig", NULL, NCD_IOCTLV_READ_CONFIG);
    if (result == 0) {
        NCDConfig *current = &sWork->mConfig;
        s32 index = sResult.mValue;
        if (index < 0 || index >= 3) {
            result = NCD_ERR_NO_PROFILE;
        } else {
            memcpy(&config->adjust, &current->profiles[index].adjust, sizeof(config->adjust));
            if (current->profiles[index].flags & NCD_PROFILE_DHCP) {
                config->useDhcp = TRUE;
                memcpy(&config->ip, &current->profiles[index].ip, sizeof(config->ip));
            } else {
                config->useDhcp = FALSE;
                memcpy(&config->ip, &current->profiles[index].ip, sizeof(config->ip));
            }
            if (current->profiles[index].flags & NCD_PROFILE_PROXY) {
                config->useProxy = TRUE;
                memcpy(&config->proxy, &current->profiles[index].proxy, sizeof(config->proxy));
            } else {
                config->useProxy = FALSE;
                memset(&config->proxy, 0, sizeof(config->proxy));
            }
        }
    }
    OSUnlockMutex(&sMutex);

    return result;
}

NCDErr NCDGetLinkStatus() {
    s32 result;

    if (OSGetCurrentThread() == NULL) {
        return NCD_ERR_NO_THREAD;
    }

    LockRight();
    IOSFd fd = IOS_Open(NCD_DEVICE, 0);
    if (fd < 0) {
        if (fd == IPC_RESULT_NOEXISTS) {
            result = NCD_RESULT_INPROGRESS;
        } else {
            result = NCD_ERR_IOS;
        }
    } else {
        sVector[0].base = (u8 *)&sResult;
        sVector[0].length = sizeof(sResult);
        if (IOS_Ioctlv(fd, NCD_IOCTLV_GET_LINK_STATUS, 0, 1, sVector) < 0) {
            result = NCD_ERR_IOS;
        } else {
            result = sResult.mError;
            if (result == 0) {
                if (sResult.mValue >= 0) {
                    result = sResult.mValue;
                } else {
                    result = NCD_ERR_FAILED;
                }
            }
        }
        if (IOS_Close(fd) < 0) {
            result = NCD_ERR_FAILED;
        }
    }
    OSUnlockMutex(&sMutex);

    return result;
}

NCDErr NCDiGetWirelessMacAddress(u8 *macAddress) {
    s32 result = 0;

    if (macAddress == (void *)NULL) {
        return NCD_ERR_INVALID_ARGUMENT;
    }
    if (OSGetCurrentThread() == NULL) {
        return NCD_ERR_NO_THREAD;
    }

    LockRight();
    IOSFd fd = IOS_Open(NCD_DEVICE, 0);
    if (fd < 0) {
        if (fd == IPC_RESULT_NOEXISTS) {
            result = NCD_RESULT_INPROGRESS;
        } else {
            result = NCD_ERR_IOS;
        }
    } else {
        sVector[0].base = (u8 *)&sResult;
        sVector[0].length = sizeof(sResult);
        sVector[1].base = sWork->mMacAddress;
        sVector[1].length = sizeof(sWork->mMacAddress);
        if (IOS_Ioctlv(fd, NCD_IOCTLV_GET_WIRELESS_MAC_ADDRESS, 0, 2, sVector) < 0) {
            result = NCD_ERR_IOS;
        } else {
            result = sResult.mError;
            if (result == 0) {
                memcpy(macAddress, sWork->mMacAddress, sizeof(sWork->mMacAddress));
            }
        }
        if (IOS_Close(fd) < 0) {
            result = NCD_ERR_FAILED;
        }
    }
    OSUnlockMutex(&sMutex);

    return result;
}

NCDErr NCDLockWirelessDriver() {
    s32 result;

    if (OSGetCurrentThread() == NULL) {
        return NCD_ERR_NO_THREAD;
    }

    LockRight();
    IOSFd fd = IOS_Open(NCD_DEVICE, 0);
    if (fd < 0) {
        if (fd == IPC_RESULT_NOEXISTS) {
            result = NCD_RESULT_INPROGRESS;
        } else {
            result = NCD_ERR_IOS;
        }
    } else {
        sVector[0].base = (u8 *)&sResult;
        sVector[0].length = sizeof(sResult);
        if (IOS_Ioctlv(fd, NCD_IOCTLV_LOCK_WIRELESS_DRIVER, 0, 1, sVector) < 0) {
            result = NCD_ERR_IOS;
        } else {
            result = sResult.mError;
            if (result == 0) {
                if (sResult.mValue > 0) {
                    result = sResult.mValue;
                } else {
                    result = NCD_ERR_FAILED;
                }
            }
        }
        if (IOS_Close(fd) < 0) {
            result = NCD_ERR_FAILED;
        }
    }
    OSUnlockMutex(&sMutex);

    return result;
}

NCDErr NCDUnlockWirelessDriver(s32 lockId) {
    s32 result;

    if (lockId <= 0) {
        return NCD_ERR_INVALID_ARGUMENT;
    }
    if (OSGetCurrentThread() == NULL) {
        return NCD_ERR_NO_THREAD;
    }

    LockRight();
    IOSFd fd = IOS_Open(NCD_DEVICE, 0);
    if (fd < 0) {
        if (fd == IPC_RESULT_NOEXISTS) {
            result = NCD_RESULT_INPROGRESS;
        } else {
            result = NCD_ERR_IOS;
        }
    } else {
        sVector[0].base = (u8 *)&sWork->mLockId;
        sVector[0].length = sizeof(sWork->mLockId);
        sVector[1].base = (u8 *)&sResult;
        sVector[1].length = sizeof(sResult);
        sWork->mLockId = lockId;
        if (IOS_Ioctlv(fd, NCD_IOCTLV_UNLOCK_WIRELESS_DRIVER, 1, 1, sVector) < 0) {
            result = NCD_ERR_IOS;
        } else {
            result = sResult.mError;
        }
        if (IOS_Close(fd) < 0) {
            result = NCD_ERR_FAILED;
        }
    }
    OSUnlockMutex(&sMutex);

    return result;
}

static NCDErr ExecConfigCommand(const char *caller, NCDConfig *config, s32 command) {
    s32 result = 0;

    if (OSGetCurrentThread() == NULL) {
        return NCD_ERR_NO_THREAD;
    }

    LockRight();
    IOSFd fd = IOS_Open(NCD_DEVICE, 0);
    if (fd < 0) {
        if (fd == IPC_RESULT_NOEXISTS) {
            result = NCD_RESULT_INPROGRESS;
        } else {
            result = NCD_ERR_IOS;
        }
    } else {
        sVector[0].base = (u8 *)&sWork->mConfig;
        sVector[0].length = sizeof(sWork->mConfig);
        sVector[1].base = (u8 *)&sResult;
        sVector[1].length = sizeof(sResult);
        switch (command) {
            case NCD_IOCTLV_READ_CONFIG:
            case NCD_IOCTLV_5:
                if (IOS_Ioctlv(fd, command, 0, 2, sVector) < 0) {
                    result = NCD_ERR_IOS;
                } else {
                    result = sResult.mError;
                    if (result == 0 && config != (void *)NULL) {
                        memcpy(config, &sWork->mConfig, sizeof(sWork->mConfig));
                    }
                }
                break;
            case NCD_IOCTLV_WRITE_CONFIG:
            case NCD_IOCTLV_6:
                if (config != (void *)NULL) {
                    memcpy(&sWork->mConfig, config, sizeof(sWork->mConfig));
                }
                if (IOS_Ioctlv(fd, command, 1, 1, sVector) < 0) {
                    result = NCD_ERR_IOS;
                } else {
                    result = sResult.mError;
                }
                break;
        }
        if (IOS_Close(fd) < 0) {
            result = NCD_ERR_FAILED;
        }
    }
    OSUnlockMutex(&sMutex);

    return result;
}

static void LockRight() {
    BOOL enabled = OSDisableInterrupts();

    if (!(sFlags & 1)) {
        OSRegisterVersion(__NCDVersion);
        OSInitMutex(&sMutex);
        u8 *low = (u8 *)OSRoundUp32B(IPCGetBufferLo());
        if ((u32)((u8 *)IPCGetBufferHi() - low) < sizeof(NCDWork)) {
            OSPanic("ncdsystem.c", 1448, "Could not reserve heap for NCD library from IPC arena");
        }
        IPCSetBufferLo(low + sizeof(NCDWork));
        sWork = (NCDWork *)low;
        memset(sWork, 0, sizeof(NCDWork));
        memset(&sResult, 0, sizeof(sResult));
        memset(sVector, 0, sizeof(sVector));
        sFlags |= 1;
    }
    OSRestoreInterrupts(enabled);

    OSLockMutex(&sMutex);
}

u8 *fn_802EDD5C(void) {
    return lbl_80445BB0;
}
s32 fn_802EDE48(void) {
    return 0;
}

// TODO: fills the table of a CRC-8, most significant bit first.
void fn_802EE638(u8 *table, u32 polynomial) {
    for (u32 i = 0; i < 256; i++) {
        u32 value = i;
        for (u32 bit = 0; bit < 8; bit++) {
            if (value & 0x80) {
                value = (value << 1) ^ polynomial;
            } else {
                value <<= 1;
            }
        }
        table[i] = value;
    }
}

// TODO: fills the table of a CRC-32, least significant bit first.
void fn_802EE6D8(u32 *table, u32 polynomial) {
    for (u32 i = 0; i < 256; i++) {
        u32 value = i;
        for (u32 bit = 0; bit < 8; bit++) {
            if (value & 1) {
                value = (value >> 1) ^ polynomial;
            } else {
                value >>= 1;
            }
        }
        table[i] = value;
    }
}

// TODO: CRC-32 of a buffer, with the table of fn_802EE6D8.
u32 fn_802EE848(const u32 *table, const u8 *data, u32 size) {
    u32 crc = 0xFFFFFFFF;

    for (u32 i = 0; i < size; i++) {
        crc = (crc >> 8) ^ table[(crc ^ *data++) & 0xFF];
    }

    return ~crc;
}

void fn_802F3264(void) {}
u32 fn_802F4CF8(void) {
    return lbl_8064020C;
}
u32 fn_802F5190(void) {
    return lbl_8063DEC0;
}
void fn_802F5198(void *arg0) {
    NCDiGetWirelessMacAddress((u8 *)arg0);
}

int SOInit(SOLibraryConfig *config) {
    int result = SO_SUCCESS;
    BOOL enabled = OSDisableInterrupts();

    if (!lbl_80640220) {
        OSRegisterVersion(lbl_8063DEC8);
        lbl_80640220 = TRUE;
    }

    switch (lbl_80640218) {
        case SO_STATE_INITIALIZED:
        case SO_STATE_STARTED:     result = SO_ERR_ALREADY; break;
        case SO_STATE_NONE:
        default:
            if (config == NULL || config->alloc == NULL || config->free == NULL) {
                result = SO_ERR_INVALID_ARGUMENT;
            } else {
                memset(&lbl_8057AAB8, 0, sizeof(lbl_8057AAB8));
                lbl_8057AAB8.mAlloc = config->alloc;
                lbl_8057AAB8.mFree = config->free;
                lbl_8057AAB8.mAllocCount = 0;
                lbl_8057AAB8.mRmState = SO_RM_CLOSED;
                lbl_8057AAB8.mFd = -1;
                lbl_8057AAB8.mHostEnt = lbl_8057AAB8.mAlloc != NULL ?
                                            (SOHostEntBuffer *)allocate(SO_MEMORY_HOST_ENT, sizeof(SOHostEntBuffer)) :
                                            NULL;
                if (lbl_8057AAB8.mHostEnt == NULL) {
                    result = SO_ERR_NO_MEMORY;
                }
                if (lbl_8057AAB8.mHostEnt != NULL) {
                    lbl_80640218 = SO_STATE_INITIALIZED;
                }
            }
            break;
    }

    setLastError(result);
    OSRestoreInterrupts(enabled);

    return result;
}

int SOFinish() {
    int result = SO_SUCCESS;
    BOOL enabled = OSDisableInterrupts();

    switch (lbl_80640218) {
        case SO_STATE_NONE: result = SO_ERR_ALREADY; break;
        case SO_STATE_INITIALIZED:
            if (lbl_8057AAB8.mRmState > SO_RM_CLOSED) {
                result = SO_ERR_BUSY;
            } else if (lbl_8057AAB8.mAllocCount > 1) {
                result = SO_ERR_6;
            } else {
                lbl_80640218 = SO_STATE_NONE;
                release(SO_MEMORY_HOST_ENT, lbl_8057AAB8.mHostEnt, sizeof(SOHostEntBuffer));
            }
            break;
        case SO_STATE_STARTED: result = SO_ERR_26; break;
    }

    setLastError(result);
    OSRestoreInterrupts(enabled);

    return result;
}

int SOStartup() {
    return SOStartupEx(600000);
}

int SOStartupEx(int timeOut) {
    int result;
    OSTime deadline = 0;

    if (timeOut != 0) {
        deadline = __OSGetSystemTime() + OSMillisecondsToTicks(timeOut);
    }

    int retry = 4;

    do {
        BOOL enabled = OSDisableInterrupts();

        switch (lbl_80640218) {
            case SO_STATE_NONE:
            default:               result = SO_ERR_NOT_INITIALIZED; break;
            case SO_STATE_STARTED: result = SO_ERR_ALREADY; break;
            case SO_STATE_INITIALIZED:
                if (lbl_8057AAB8.mRmState > SO_RM_CLOSED) {
                    result = SO_ERR_BUSY;
                } else if (OSGetCurrentThread() == NULL) {
                    result = SO_ERR_FATAL;
                } else {
                    lbl_8057AAB8.mRmState = SO_RM_CHANGING;
                    OSRestoreInterrupts(enabled);
                    result = openRm(deadline);
                    enabled = OSDisableInterrupts();
                    if (result == SO_SUCCESS) {
                        lbl_80640218 = SO_STATE_STARTED;
                        lbl_8057AAB8.mRmState = SO_RM_OPEN;
                    } else {
                        lbl_80640218 = SO_STATE_INITIALIZED;
                        if (result != SO_ERR_FATAL) {
                            lbl_8057AAB8.mRmState = SO_RM_CLOSED;
                        }
                    }
                }
                break;
        }
        setLastError(result);
        OSRestoreInterrupts(enabled);

        if (result == SO_SUCCESS) {
            OSTime remaining = deadline != 0 ? deadline - __OSGetSystemTime() : 0;
            if (deadline != 0 && remaining <= 0) {
                result = SO_ERR_TIMEOUT;
            } else {
                result = SOiWaitForDHCPEx(OSTicksToMilliseconds(remaining));
            }
            if (result != SO_SUCCESS) {
                SOCleanup();
            }
        }
        setLastError(result);
    } while (result == SO_ERR_112 && --retry >= 0);

    return result;
}

int SOCleanup() {
    int result;
    BOOL enabled = OSDisableInterrupts();
    s32 socketError = 0;

    switch (lbl_80640218) {
        case SO_STATE_NONE:
        default:                   result = SO_ERR_NOT_INITIALIZED; break;
        case SO_STATE_INITIALIZED: result = SO_ERR_ALREADY; break;
        case SO_STATE_STARTED:
            if (lbl_8057AAB8.mRmState < SO_RM_OPEN) {
                result = SO_ERR_BUSY;
            } else if (OSGetCurrentThread() == NULL) {
                result = SO_ERR_FATAL;
            } else {
                lbl_8057AAB8.mRmState = SO_RM_CHANGING;
                OSRestoreInterrupts(enabled);

                NWC24Err nwc24Error = NWC24iCleanupSocket(&socketError);
                result = convertNwc24Error(nwc24Error, socketError);
                if (result == SO_SUCCESS) {
                    if (IOS_Close(lbl_8057AAB8.mFd) < 0) {
                        result = SO_ERR_FATAL;
                    } else {
                        lbl_8057AAB8.mFd = -1;
                    }
                }

                enabled = OSDisableInterrupts();
                if (result == SO_SUCCESS) {
                    lbl_80640218 = SO_STATE_INITIALIZED;
                    lbl_8057AAB8.mRmState = SO_RM_CLOSED;
                } else if (result != SO_ERR_FATAL) {
                    lbl_80640218 = SO_STATE_STARTED;
                    lbl_8057AAB8.mRmState = SO_RM_OPEN;
                }
            }
            break;
    }

    setLastError(result);
    OSRestoreInterrupts(enabled);

    return result;
}

SOSysWork *SOiGetSysWork() {
    return &lbl_8057AAB8;
}

BOOL SOiIsBufferAddrCheck() {
    return lbl_8063DECC;
}

BOOL SOiIsInitialized() {
    BOOL result = FALSE;
    BOOL enabled = OSDisableInterrupts();

    switch (lbl_80640218) {
        case SO_STATE_INITIALIZED:
        case SO_STATE_STARTED:     result = TRUE; break;
    }
    OSRestoreInterrupts(enabled);

    return result;
}

void *SOiAlloc(u32 name, s32 size) {
    if (size > 0 && lbl_8057AAB8.mAlloc != NULL) {
        return allocate(name, size);
    }
    return NULL;
}

void SOiFree(u32 name, void *buffer, s32 size) {
    release(name, buffer, size);
}

int SOiPrepare(const char *caller, s32 *fd) {
    int result = SO_SUCCESS;
    BOOL enabled = OSDisableInterrupts();

    switch (lbl_80640218) {
        case SO_STATE_NONE:        result = SO_ERR_NOT_INITIALIZED; break;
        case SO_STATE_INITIALIZED:
        default:                   result = SO_ERR_INVALID_ARGUMENT; break;
        case SO_STATE_STARTED:
            if (lbl_8057AAB8.mRmState < SO_RM_OPEN) {
                result = SO_ERR_BUSY;
            } else if (OSGetCurrentThread() == NULL) {
                result = SO_ERR_FATAL;
            } else {
                *fd = lbl_8057AAB8.mFd;
            }
            break;
    }

    if (result != SO_SUCCESS) {
        setLastError(result);
    }
    OSRestoreInterrupts(enabled);

    return result;
}

int SOiConclude(const char *caller, int result) {
    BOOL enabled = OSDisableInterrupts();

    setLastError(result);
    OSRestoreInterrupts(enabled);

    return result;
}

int SOiPrepareTempRm(const char *caller, s32 *fd, BOOL *isTemporary) {
    int result = SO_SUCCESS;
    BOOL enabled = OSDisableInterrupts();

    switch (lbl_80640218) {
        case SO_STATE_NONE:        result = SO_ERR_NOT_INITIALIZED; break;
        case SO_STATE_INITIALIZED:
        default:
            if (lbl_8057AAB8.mRmState > SO_RM_CLOSED) {
                result = SO_ERR_BUSY;
            } else if (OSGetCurrentThread() == NULL) {
                result = SO_ERR_FATAL;
            } else {
                lbl_8057AAB8.mRmState = SO_RM_CHANGING;
                OSRestoreInterrupts(enabled);

                lbl_8057AAB8.mFd = IOS_Open(SO_DEVICE, 0);
                if (lbl_8057AAB8.mFd < 0) {
                    enabled = OSDisableInterrupts();
                    if (lbl_8057AAB8.mFd == IPC_RESULT_NOEXISTS) {
                        result = SO_ERR_26;
                        lbl_8057AAB8.mRmState = SO_RM_CLOSED;
                    } else {
                        result = SO_ERR_FATAL;
                    }
                } else {
                    *fd = lbl_8057AAB8.mFd;
                    NWC24Err nwc24Error = NWC24iLockSocket();
                    if (nwc24Error == NWC24_OK) {
                        switch (NCDGetLinkStatus()) {
                            case 3:
                            case 4:
                            case 5:
                                result = IOS_Ioctl(lbl_8057AAB8.mFd, SO_IOCTL_31, NULL, 0, NULL, 0);
                                if (result == SO_SUCCESS) {
                                    *isTemporary = TRUE;
                                } else {
                                    result = SOiConcludeTempRm(caller, result, TRUE);
                                }
                                break;
                            case NCD_RESULT_INPROGRESS: result = SOiConcludeTempRm(caller, SO_ERR_26, TRUE); break;
                            case NCD_ERR_IOS:
                            case NCD_ERR_FAILED:        result = SOiConcludeTempRm(caller, SO_ERR_FATAL, TRUE); break;
                            default:                    result = SOiConcludeTempRm(caller, SO_ERR_48, TRUE); break;
                        }
                        enabled = OSDisableInterrupts();
                    } else {
                        switch (nwc24Error) {
                            case NWC24_ERR_INPROGRESS: result = SO_ERR_26; break;
                            case NWC24_ERR_FAILED:     result = SO_ERR_NOT_INITIALIZED; break;
                            case NWC24_ERR_DONE:       result = SO_ERR_48; break;
                            case NWC24_ERR_FATAL:
                            case NWC24_ERR_MUTEX:
                            default:                   result = SO_ERR_FATAL; break;
                        }
                        if (IOS_Close(lbl_8057AAB8.mFd) < 0) {
                            result = SO_ERR_FATAL;
                        }
                        enabled = OSDisableInterrupts();
                        if (result != SO_ERR_FATAL) {
                            lbl_8057AAB8.mFd = -1;
                            lbl_8057AAB8.mRmState = SO_RM_CLOSED;
                        }
                    }
                }
            }
            break;
        case SO_STATE_STARTED:
            if (lbl_8057AAB8.mRmState < SO_RM_OPEN) {
                result = SO_ERR_BUSY;
            } else if (OSGetCurrentThread() == NULL) {
                result = SO_ERR_FATAL;
            } else {
                *isTemporary = FALSE;
                *fd = lbl_8057AAB8.mFd;
            }
            break;
    }

    if (result != SO_SUCCESS) {
        setLastError(result);
    }
    OSRestoreInterrupts(enabled);

    return result;
}

int SOiConcludeTempRm(const char *caller, int result, BOOL isTemporary) {
    BOOL enabled;

    if (isTemporary == TRUE) {
        switch (NWC24iUnlockSocket()) {
            case NWC24_OK:             break;
            case NWC24_ERR_INPROGRESS: result = SO_ERR_26; break;
            case NWC24_ERR_FATAL:
            default:                   result = SO_ERR_FATAL; break;
        }
        if (IOS_Close(lbl_8057AAB8.mFd) < 0) {
            result = SO_ERR_FATAL;
        }
        enabled = OSDisableInterrupts();
        if (result != SO_ERR_FATAL) {
            lbl_8057AAB8.mFd = -1;
            lbl_8057AAB8.mRmState = SO_RM_CLOSED;
        }
    } else {
        enabled = OSDisableInterrupts();
    }

    setLastError(result);
    OSRestoreInterrupts(enabled);

    return result;
}

int SOiWaitForDHCPEx(int timeOut) {
    int result = SO_SUCCESS;
    OSTime deadline = 0;

    if (timeOut != 0) {
        deadline = __OSGetSystemTime() + OSMillisecondsToTicks(timeOut);
    }

    while (TRUE) {
        OSSleepMilliseconds(10);

        int error;
        int length = sizeof(error);
        int optionResult = SOGetInterfaceOpt(NULL, SO_SOL_CONFIG, SO_CONFIG_ERROR, &error, &length);
        if (optionResult != SO_SUCCESS) {
            result = optionResult;
            break;
        }
        if (optionResult == SO_SUCCESS && error != 0) {
            result = error;
            break;
        }
        if (SOGetHostID() != 0) {
            break;
        }
        if (deadline != 0 && deadline < __OSGetSystemTime()) {
            result = SO_ERR_TIMEOUT;
            break;
        }
    }

    return result;
}

#define SO_IS_INVALID_ADDRESS(address)                                                                                 \
    (((const SOSockAddr *)(address))->len > sizeof(SOSockAddr) ||                                                      \
     ((const SOSockAddr *)(address))->len < sizeof(SOSockAddr))

// TODO: creates a socket. Family 23 is refused.
int fn_802F61FC(int pf, int type, int protocol) {
    s32 fd;
    int result = SOiPrepare(NULL, &fd);

    if (result == SO_SUCCESS) {
        if (pf == 23) {
            result = SO_ERR_5;
        } else {
            SOSocketRequest *request =
                (SOSocketRequest *)SOiAlloc(SO_MEMORY_REQUEST, OSRoundUp32B(sizeof(SOSocketRequest)));
            if (request == NULL) {
                result = SO_ERR_NO_MEMORY;
            } else {
                request->mFamily = pf;
                request->mType = type;
                request->mProtocol = protocol;
                result = IOS_Ioctl(fd, SO_IOCTL_SOCKET, request, sizeof(SOSocketRequest), NULL, 0);
                SOiFree(SO_MEMORY_REQUEST, request, OSRoundUp32B(sizeof(SOSocketRequest)));
            }
        }
        result = SOiConclude(NULL, result);
    }

    return result;
}

int SOClose(int s) {
    s32 fd;
    int result = SOiPrepare(NULL, &fd);

    if (result == SO_SUCCESS) {
        s32 *request = (s32 *)SOiAlloc(SO_MEMORY_REQUEST, OSRoundUp32B(sizeof(s32)));
        if (request == NULL) {
            result = SO_ERR_NO_MEMORY;
        } else {
            *request = s;
            result = IOS_Ioctl(fd, SO_IOCTL_CLOSE, request, sizeof(s32), NULL, 0);
            SOiFree(SO_MEMORY_REQUEST, request, OSRoundUp32B(sizeof(s32)));
        }
        result = SOiConclude(NULL, result);
    }

    return result;
}

// TODO: sends request 10 with the socket and one value.
int fn_802F6374(int s, int arg1) {
    s32 fd;
    int result = SOiPrepare(NULL, &fd);

    if (result == SO_SUCCESS) {
        SOTwoValueRequest *request =
            (SOTwoValueRequest *)SOiAlloc(SO_MEMORY_REQUEST, OSRoundUp32B(sizeof(SOTwoValueRequest)));
        if (request == NULL) {
            result = SO_ERR_NO_MEMORY;
        } else {
            request->mSocket = s;
            request->mValue = arg1;
            result = IOS_Ioctl(fd, SO_IOCTL_10, request, sizeof(SOTwoValueRequest), NULL, 0);
            SOiFree(SO_MEMORY_REQUEST, request, OSRoundUp32B(sizeof(SOTwoValueRequest)));
        }
        result = SOiConclude(NULL, result);
    }

    return result;
}

// TODO: sends request 1 with the socket. If an address is given, the answer replaces it.
int fn_802F6428(int s, void *sockAddr) {
    s32 fd;
    u32 size;
    int result = SOiPrepare(NULL, &fd);

    if (result == SO_SUCCESS) {
        if (sockAddr != NULL && SO_IS_INVALID_ADDRESS(sockAddr)) {
            result = SO_ERR_INVALID_ARGUMENT;
        } else {
            size = OSRoundUp32B(sockAddr == NULL ? sizeof(s32) : ((const SOSockAddr *)sockAddr)->len + 32);
            s32 *request = (s32 *)SOiAlloc(SO_MEMORY_REQUEST, size);
            if (request == NULL) {
                result = SO_ERR_NO_MEMORY;
            } else {
                SOSockAddr *output = (SOSockAddr *)((u8 *)request + 32);
                *request = s;
                if (sockAddr == NULL) {
                    result = IOS_Ioctl(fd, SO_IOCTL_1, request, sizeof(s32), NULL, 0);
                } else {
                    memcpy(output, sockAddr, ((const SOSockAddr *)sockAddr)->len);
                    result =
                        IOS_Ioctl(fd, SO_IOCTL_1, request, sizeof(s32), output, ((const SOSockAddr *)sockAddr)->len);
                    if (result >= 0) {
                        memcpy(sockAddr, output, output->len);
                    }
                }
                SOiFree(SO_MEMORY_REQUEST, request, size);
            }
        }
        result = SOiConclude(NULL, result);
    }

    return result;
}

int SOBind(int s, const void *sockAddr) {
    s32 fd;
    int result = SOiPrepare(NULL, &fd);

    if (result == SO_SUCCESS) {
        if (sockAddr == NULL || SO_IS_INVALID_ADDRESS(sockAddr)) {
            result = SO_ERR_INVALID_ARGUMENT;
        } else {
            SOAddressRequest *request =
                (SOAddressRequest *)SOiAlloc(SO_MEMORY_REQUEST, OSRoundUp32B(sizeof(SOAddressRequest)));
            if (request == NULL) {
                result = SO_ERR_NO_MEMORY;
            } else {
                request->mSocket = s;
                request->mHasAddress = TRUE;
                memcpy(request->mAddress, sockAddr, ((const SOSockAddr *)sockAddr)->len);
                result = IOS_Ioctl(fd, SO_IOCTL_BIND, request, sizeof(SOAddressRequest), NULL, 0);
                SOiFree(SO_MEMORY_REQUEST, request, OSRoundUp32B(sizeof(SOAddressRequest)));
            }
        }
        result = SOiConclude(NULL, result);
    }

    return result;
}

int SOConnect(int s, const void *sockAddr) {
    s32 fd;
    int result = SOiPrepare(NULL, &fd);

    if (result == SO_SUCCESS) {
        if (sockAddr == NULL || SO_IS_INVALID_ADDRESS(sockAddr)) {
            result = SO_ERR_INVALID_ARGUMENT;
        } else {
            SOAddressRequest *request =
                (SOAddressRequest *)SOiAlloc(SO_MEMORY_REQUEST, OSRoundUp32B(sizeof(SOAddressRequest)));
            if (request == NULL) {
                result = SO_ERR_NO_MEMORY;
            } else {
                request->mSocket = s;
                request->mHasAddress = TRUE;
                memcpy(request->mAddress, sockAddr, ((const SOSockAddr *)sockAddr)->len);
                result = IOS_Ioctl(fd, SO_IOCTL_CONNECT, request, sizeof(SOAddressRequest), NULL, 0);
                SOiFree(SO_MEMORY_REQUEST, request, OSRoundUp32B(sizeof(SOAddressRequest)));
            }
        }
        result = SOiConclude(NULL, result);
    }

    return result;
}

int SORecvFrom(int s, void *buf, int len, int flags, void *sockFrom) {
    return fn_802F6D84(NULL, s, buf, len, flags, sockFrom);
}

int SORecv(int s, void *buf, int len, int flags) {
    return fn_802F6D84(NULL, s, buf, len, flags, NULL);
}

int SOSendTo(int s, const void *buf, int len, int flags, const void *sockTo) {
    return fn_802F7024(NULL, s, buf, len, flags, sockTo);
}

int SOSend(int s, const void *buf, int len, int flags) {
    return fn_802F7024(NULL, s, buf, len, flags, NULL);
}

int SOFcntl(int s, int cmd, ...) {
    va_list arguments;
    va_start(arguments, cmd);
    int argument = va_arg(arguments, int);
    va_end(arguments);

    s32 fd;
    int result = SOiPrepare(NULL, &fd);

    if (result == SO_SUCCESS) {
        SOFcntlRequest *request = (SOFcntlRequest *)SOiAlloc(SO_MEMORY_REQUEST, OSRoundUp32B(sizeof(SOFcntlRequest)));
        if (request == NULL) {
            result = SO_ERR_NO_MEMORY;
        } else {
            request->mSocket = s;
            request->mCommand = cmd;
            request->mArgument = argument;
            result = IOS_Ioctl(fd, SO_IOCTL_FCNTL, request, sizeof(SOFcntlRequest), NULL, 0);
            SOiFree(SO_MEMORY_REQUEST, request, OSRoundUp32B(sizeof(SOFcntlRequest)));
        }
        result = SOiConclude(NULL, result);
    }

    return result;
}

int SOShutdown(int s, int how) {
    s32 fd;
    int result = SOiPrepare(NULL, &fd);

    if (result == SO_SUCCESS) {
        SOTwoValueRequest *request =
            (SOTwoValueRequest *)SOiAlloc(SO_MEMORY_REQUEST, OSRoundUp32B(sizeof(SOTwoValueRequest)));
        if (request == NULL) {
            result = SO_ERR_NO_MEMORY;
        } else {
            request->mSocket = s;
            request->mValue = how;
            result = IOS_Ioctl(fd, SO_IOCTL_SHUTDOWN, request, sizeof(SOTwoValueRequest), NULL, 0);
            SOiFree(SO_MEMORY_REQUEST, request, OSRoundUp32B(sizeof(SOTwoValueRequest)));
        }
        result = SOiConclude(NULL, result);
    }

    return result;
}

int SOPoll(SOPollFD fds[], u32 nfds, OSTime timeout) {
    s32 fd;
    u32 size;
    u32 fdsSize;
    int result = SOiPrepare(NULL, &fd);

    if (result == SO_SUCCESS) {
        if (fds == NULL) {
            result = SO_ERR_INVALID_ARGUMENT;
        } else {
            fdsSize = nfds * sizeof(SOPollFD);
            size = OSRoundUp32B(fdsSize + 32);
            s64 *request = (s64 *)SOiAlloc(SO_MEMORY_REQUEST, size);
            if (request == NULL) {
                result = SO_ERR_NO_MEMORY;
            } else {
                u8 *output = (u8 *)request + 32;
                if (timeout <= SO_INFTIM) {
                    memcpy(request, &timeout, sizeof(timeout));
                } else {
                    *request = OSTicksToMilliseconds(timeout);
                }
                memcpy(output, fds, fdsSize);
                result = IOS_Ioctl(fd, SO_IOCTL_POLL, request, sizeof(s64), output, fdsSize);
                if (result >= 0) {
                    memcpy(fds, output, fdsSize);
                }
                SOiFree(SO_MEMORY_REQUEST, request, size);
            }
        }
        result = SOiConclude(NULL, result);
    }

    return result;
}

int SOInetAtoN(const char *cp, SOInAddr *inp) {
    s32 fd;
    BOOL isTemporary;
    u32 size;
    int result = SOiPrepareTempRm(NULL, &fd, &isTemporary);

    if (result == SO_SUCCESS) {
        if (cp == NULL) {
            result = SO_ERR_INVALID_ARGUMENT;
        } else {
            size = OSRoundUp32B(strlen(cp) + 32 + 1);
            SOInAddr *output = (SOInAddr *)SOiAlloc(SO_MEMORY_REQUEST, size);
            if (output == NULL) {
                result = SO_ERR_NO_MEMORY;
            } else {
                char *input = (char *)output + 32;
                if (cp != NULL) {
                    strcpy(input, cp);
                }
                result = IOS_Ioctl(fd, SO_IOCTL_INET_ATON, input, strlen(cp), output, sizeof(SOInAddr));
                if (result >= 0 && inp != NULL) {
                    memcpy(inp, output, sizeof(SOInAddr));
                }
                SOiFree(SO_MEMORY_REQUEST, output, size);
            }
        }
        result = SOiConcludeTempRm(NULL, result, isTemporary);
    }

    return result;
}

char *SOInetNtoA(SOInAddr in) {
    const u8 *bytes = (const u8 *)&in;

    sprintf(lbl_8057AAD0, "%d.%d.%d.%d", bytes[0], bytes[1], bytes[2], bytes[3]);
    return lbl_8057AAD0;
}

u32 SONtoHl(u32 netlong) {
    return netlong;
}

u16 SONtoHs(u16 netshort) {
    return netshort;
}

u32 SOHtoNl(u32 hostlong) {
    return hostlong;
}

u16 SOHtoNs(u16 hostshort) {
    return hostshort;
}

s32 SOGetHostID() {
    s32 fd;
    int result;
    s32 hostId = 0;

    result = SOiPrepare(NULL, &fd);

    if (result == SO_SUCCESS) {
        hostId = IOS_Ioctl(fd, SO_IOCTL_GET_HOST_ID, NULL, 0, NULL, 0);
        SOiConclude(NULL, result);
    }

    return hostId;
}

void SOFreeAddrInfo(SOAddrInfo *head) {
    BOOL enabled = OSDisableInterrupts();

    if (SOiIsInitialized() == TRUE && head != NULL) {
        SOiFree(SO_MEMORY_ADDR_INFO, head, SO_ADDR_INFO_SIZE);
    }
    OSRestoreInterrupts(enabled);
}

int SOGetSockOpt(int s, int level, int optname, void *optval, int *optlen) {
    s32 fd;
    int result = SOiPrepare(NULL, &fd);

    if (result == SO_SUCCESS) {
        SOGetSockOptRequest *request =
            (SOGetSockOptRequest *)SOiAlloc(SO_MEMORY_REQUEST, OSRoundUp32B(sizeof(SOGetSockOptRequest)));
        if (request == NULL) {
            result = SO_ERR_NO_MEMORY;
        } else {
            request->mSocket = s;
            request->mLevel = level;
            request->mName = optname;
            result = IOS_Ioctl(fd, SO_IOCTL_GET_SOCK_OPT, NULL, 0, request, sizeof(SOGetSockOptRequest));
            if (result >= 0 && optlen != NULL) {
                if (*optlen >= request->mLength) {
                    if (optval != NULL) {
                        memcpy(optval, request->mValue, request->mLength);
                    }
                    *optlen = request->mLength;
                } else {
                    *optlen = request->mLength;
                    result = SO_ERR_INVALID_ARGUMENT;
                }
            }
            SOiFree(SO_MEMORY_REQUEST, request, OSRoundUp32B(sizeof(SOGetSockOptRequest)));
        }
        result = SOiConclude(NULL, result);
    }

    return result;
}

int SOSetSockOpt(int s, int level, int optname, const void *optval, int optlen) {
    s32 fd;
    int result = SOiPrepare(NULL, &fd);

    if (result == SO_SUCCESS) {
        if (optlen < 0 || optlen > 20) {
            result = SO_ERR_INVALID_ARGUMENT;
        } else {
            SOSetSockOptRequest *request =
                (SOSetSockOptRequest *)SOiAlloc(SO_MEMORY_REQUEST, OSRoundUp32B(sizeof(SOSetSockOptRequest)));
            if (request == NULL) {
                result = SO_ERR_NO_MEMORY;
            } else {
                request->mSocket = s;
                request->mLevel = level;
                request->mName = optname;
                request->mLength = optlen;
                if (optval != NULL) {
                    memcpy(request->mValue, optval, optlen);
                } else {
                    memset(request->mValue, 0, optlen);
                }
                result = IOS_Ioctl(fd, SO_IOCTL_SET_SOCK_OPT, request, sizeof(SOSetSockOptRequest), NULL, 0);
                SOiFree(SO_MEMORY_REQUEST, request, OSRoundUp32B(sizeof(SOSetSockOptRequest)));
            }
        }
        result = SOiConclude(NULL, result);
    }

    return result;
}

extern Unk802FEB18 *lbl_80640228;

enum {
    UNK802F844C_STACK_SIZE  = 0x2000,
    UNK802FAB38_BUFFER_SIZE = 256,
};

static BOOL NHTTPi_CheckHeaderEnd(const char *lastBytes, s32 position);
static Unk802FEB18 *NHTTPi_ControlConnectionList(Unk802FFEEC *lock, void *object, u32 operation);

// TODO: clears the state that NHTTPi_GetBgnEndInfoP returns.
void fn_802F7B34(Unk802FFED0 *arg0) {
    arg0->mSslError = 0;
    arg0->mError = 0;
    arg0->mAllocate = NULL;
    arg0->mFree = NULL;
    arg0->_7CC = 0;
    arg0->mSocket = -1;
    arg0->mIsThreadStopped = FALSE;
    arg0->mThreadStack = NULL;
}

void *NHTTPi_alloc(u32 size, s32 align) {
    Unk802FFED0 *common = &NHTTPi_GetSystemInfoP()->_000;
    if (common->mAllocate != NULL) {
        return common->mAllocate(size, align);
    }
    return NULL;
}

void NHTTPi_free(void *block) {
    Unk802FFED0 *common = &NHTTPi_GetSystemInfoP()->_000;
    if (common->mFree != NULL) {
        common->mFree(block);
    }
}

void NHTTPi_SetError(Unk802FFED0 *arg0, s32 error) {
    arg0->mError = error;
}

void NHTTPi_SetSSLError(Unk802FFED0 *arg0, s32 sslError) {
    arg0->mSslError = sslError;
}

s32 NHTTPi_GetSSLError(Unk802FFED0 *arg0) {
    return arg0->mSslError;
}

// TODO: sets the value of a name in a list, or adds an entry for it.
BOOL fn_802F7E94(Unk802F7E94 **list, Unk802FFED0 *arg1, const char *name, const char *value) {
    BOOL isFound = FALSE;
    Unk802F7E94 *entry = *list;

    if (entry != NULL) {
        if (NHTTPi_compareToken(name, entry->mName) != 0) {
            for (entry = entry->mNext; entry != *list; entry = entry->mNext) {
                if (NHTTPi_compareToken(name, entry->mName) == 0) {
                    isFound = TRUE;
                    break;
                }
            }
        } else {
            isFound = TRUE;
        }
    }
    if (isFound) {
        entry->mValue = value;
    } else {
        entry = static_cast<Unk802F7E94 *>(NHTTPi_alloc(sizeof(Unk802F7E94), 4));
        if (entry == NULL) {
            NHTTPi_SetError(arg1, NHTTP_ERROR_ALLOC);
            return FALSE;
        }
        entry->mName = name;
        entry->mValue = value;
        entry->_10 = 0;
        entry->_14 = 0;
        if (*list != NULL) {
            entry->mPrev = (*list)->mPrev;
            entry->mNext = *list;
            (*list)->mPrev->mNext = entry;
            (*list)->mPrev = entry;
        } else {
            entry->mNext = entry;
            entry->mPrev = entry;
            *list = entry;
        }
    }
    return TRUE;
}

Unk802F7E94 *NHTTPi_getHdrFromList(Unk802F7E94 **list) {
    Unk802F7E94 *entry = *list;
    if (entry != NULL) {
        if (entry != entry->mPrev) {
            entry->mPrev->mNext = entry->mNext;
            entry->mNext->mPrev = entry->mPrev;
            *list = entry->mNext;
        } else {
            *list = NULL;
        }
    }
    return entry;
}

BOOL NHTTP_AddHeaderField(NHTTPRequest *request, Unk802FFED0 *arg1, const char *name, const char *value) {
    if (request->mIsQueued) {
        return FALSE;
    }
    return fn_802F7E94(&request->mHeaders, arg1, name, value);
}

void NHTTPi_InitListInfo(Unk802FFED4 *arg0) {
    arg0->mFirst = NULL;
    arg0->mNextId = 0;
}

s32 NHTTPi_setReqQueue(Unk802FFED4 *arg0, NHTTPRequest *request) {
    s32 id = -1;
    Unk802F81B4 *entry = static_cast<Unk802F81B4 *>(NHTTPi_alloc(sizeof(Unk802F81B4), 4));
    if (entry != NULL) {
        if (arg0->mFirst != NULL) {
            entry->mPrev = arg0->mFirst->mPrev;
            entry->mNext = arg0->mFirst;
            arg0->mFirst->mPrev->mNext = entry;
            arg0->mFirst->mPrev = entry;
        } else {
            entry->mPrev = entry;
            entry->mNext = entry;
            arg0->mFirst = entry;
        }
        entry->mId = arg0->mNextId++;
        entry->mRequest = request;
        entry->mSocket = -1;
        id = entry->mId;
        if (arg0->mNextId < 0) {
            arg0->mNextId = 0;
        }
    }
    return id;
}

BOOL NHTTPi_freeReqQueue(Unk802FFED4 *arg0, Unk802FFEEC *lock, s32 id) {
    Unk802F81B4 *entry;
    Unk802F81B4 *found = NULL;
    BOOL isRemoved = FALSE;
    if (arg0->mFirst != NULL) {
        if (arg0->mFirst->mId == id) {
            found = arg0->mFirst;
        } else {
            for (entry = arg0->mFirst->mNext; entry != arg0->mFirst; entry = entry->mNext) {
                if (entry->mId == id) {
                    found = entry;
                    break;
                }
            }
        }
    }
    if (found != NULL) {
        if (arg0->mFirst != arg0->mFirst->mPrev) {
            found->mPrev->mNext = found->mNext;
            found->mNext->mPrev = found->mPrev;
            if (arg0->mFirst == found) {
                arg0->mFirst = found->mNext;
            }
        } else {
            arg0->mFirst = NULL;
        }
        Unk802FEB18 *connection = NHTTPi_Request2Connection(lock, found->mRequest);
        NHTTPi_destroyRequestObject(lock, found->mRequest);
        NHTTPi_free(found);
        if (connection != NULL) {
            connection->mError = NHTTP_ERROR_CANCELED;
            NHTTPi_CompleteCallback(lock, connection);
        }
        isRemoved = TRUE;
    }
    return isRemoved;
}

void NHTTPi_allFreeReqQueue(Unk802FFED4 *arg0, Unk802FFEEC *lock) {
    while (arg0->mFirst != NULL) {
        NHTTPi_freeReqQueue(arg0, lock, arg0->mFirst->mId);
    }
}

Unk802F81B4 *NHTTPi_getReqFromReqQueue(Unk802FFED4 *arg0) {
    return (Unk802F81B4 *)NHTTPi_getHdrFromList((Unk802F7E94 **)&arg0->mFirst);
}

void NHTTPi_InitMutexInfo(Unk802FFEEC *lock) {
    lock->mIsInitialized = FALSE;
}

void NHTTPi_initLockReqList(Unk802FFEEC *lock) {
    if (!lock->mIsInitialized) {
        OSInitMutex(&lock->mMutex);
        lock->mIsInitialized = TRUE;
    }
}

void NHTTPi_exitLockReqList() {}

void NHTTPi_lockReqList(Unk802FFEEC *lock) {
    OSLockMutex(&lock->mMutex);
}

void NHTTPi_unlockReqList(Unk802FFEEC *lock) {
    OSUnlockMutex(&lock->mMutex);
}

BOOL NHTTPi_createCommThread(Unk802FFEE4 *arg0, OSPriority priority, u8 *stack) {
    if (!NHTTPi_IsCreateCommThreadMessageQueue(arg0)) {
        OSInitMessageQueue(&arg0->mQueue, arg0->mMessages, ARRAY_LENGTH(arg0->mMessages));
        NHTTPi_IsCreateCommThreadMessageQueueOn(arg0);
    }
    OSCreateThread(&arg0->mThread,
                   NHTTPi_CommThreadProc,
                   NULL,
                   stack + UNK802F844C_STACK_SIZE,
                   UNK802F844C_STACK_SIZE,
                   priority,
                   0);
    OSResumeThread(&arg0->mThread);
    return TRUE;
}

void NHTTPi_destroyCommThread(Unk802FFEE4 *arg0, Unk802FFED0 *arg1) {
    arg1->mIsThreadStopped = TRUE;
    OSSendMessage(&arg0->mQueue, NULL, 0);
    OSJoinThread(&arg0->mThread, NULL);
}

void NHTTPi_idleCommThread(Unk802FFEE4 *arg0) {
    OSMessage message;
    OSReceiveMessage(&arg0->mQueue, &message, OS_MESSAGE_BLOCK);
}

void NHTTPi_kickCommThread(Unk802FFEE4 *arg0) {
    OSSendMessage(&arg0->mQueue, NULL, 0);
}

void *NHTTPi_CommThreadProc(void *arg) {
    NHTTPi_CommThreadProcMain();
    return NULL;
}

BOOL NHTTPi_isRecvBufFull(NHTTPResponse *response, u32 position) {
    return position >= response->mBufferSize;
}

s32 NHTTPi_RecvBuf(NHTTPRequest *request, s32 socket, s32 position, s32 flags) {
    return fn_802F9D24(request,
                       socket,
                       request->mResponse->mBuffer + position,
                       request->mResponse->mBufferSize - position,
                       flags);
}

s32 NHTTPi_RecvBufN(NHTTPRequest *request, s32 socket, u32 position, s32 size, s32 flags) {
    if (request->mResponse->mBufferSize <= position) {
        return UNK802F9978_1003;
    }
    s32 available = request->mResponse->mBufferSize - position;
    return fn_802F9D24(request,
                       socket,
                       request->mResponse->mBuffer + position,
                       size > available ? available : size,
                       flags);
}

void NHTTPi_InitRequestInfo(Unk802FFEDC *arg0) {
    arg0->mCurrent = NULL;
}

static inline void freeHdrList(Unk802F7E94 *first) {
    while (first != NULL) {
        Unk802F7E94 *last = first->mPrev;
        if (first != last) {
            Unk802F7E94 *previous = last->mPrev;
            NHTTPi_free(last);
            first->mPrev = previous;
        } else {
            NHTTPi_free(first);
            first = NULL;
        }
    }
}

static inline void freeRequest(NHTTPRequest *request) {
    freeHdrList(request->mHeaders);
    freeHdrList(request->_34);
    NHTTPi_free(request->mUrl);
    NHTTPi_free(request->mHostName);
    NHTTPi_free(request);
}

void NHTTP_DestroyRequest(Unk8057AAE0 *arg0, NHTTPRequest *request) {
    Unk802FFEEC *lock = NHTTPi_GetMutexInfoP(arg0);
    Unk802FEB18 *connection = NHTTPi_Request2Connection(lock, request);
    if (connection != NULL) {
        connection->mResponse = NULL;
    }
    NHTTPi_free(request->mResponse);
    connection = NHTTPi_Request2Connection(lock, request);
    if (connection != NULL) {
        connection->mRequest = NULL;
    }
    freeRequest(request);
}

BOOL NHTTPi_destroyRequestObject(Unk802FFEEC *lock, NHTTPRequest *request) {
    Unk802FEB18 *connection = NHTTPi_Request2Connection(lock, request);
    if (connection != NULL) {
        connection->mRequest = NULL;
    }
    freeRequest(request);
    return TRUE;
}

s32 NHTTP_SendRequestAsync(Unk8057AAE0 *arg0, NHTTPRequest *request) {
    Unk802FFED0 *common = NHTTPi_GetBgnEndInfoP(arg0);
    Unk802FFEE4 *thread = NHTTPi_GetThreadInfoP(arg0);
    Unk802FFEEC *lock = NHTTPi_GetMutexInfoP(arg0);
    if (request->mIsQueued) {
        NHTTPi_SetError(common, NHTTP_ERROR_UNKNOWN);
        return -1;
    }
    NHTTPi_lockReqList(lock);
    s32 id = NHTTPi_setReqQueue(NHTTPi_GetListInfoP(arg0), request);
    if (id >= 0) {
        request->mIsQueued = TRUE;
        NHTTPi_kickCommThread(thread);
    } else {
        NHTTPi_SetError(common, NHTTP_ERROR_ALLOC);
    }
    NHTTPi_unlockReqList(lock);
    return id;
}

BOOL NHTTP_CancelRequestAsync(Unk8057AAE0 *arg0, s32 id) {
    BOOL isFound = FALSE;
    Unk802FFEDC *current = NHTTPi_GetReqInfoP(arg0);
    Unk802FFEEC *lock = NHTTPi_GetMutexInfoP(arg0);
    Unk802F81B4 *entry = current->mCurrent;
    NHTTPi_lockReqList(lock);
    if (entry != NULL && entry->mId == id && !entry->mRequest->mIsCanceled) {
        entry->mRequest->mIsCanceled = TRUE;
        NHTTPi_SocCancel(lock, entry->mRequest, entry->mSocket);
        isFound = TRUE;
    }
    if (!isFound) {
        isFound = NHTTPi_freeReqQueue(NHTTPi_GetListInfoP(arg0), lock, id);
    }
    NHTTPi_unlockReqList(lock);
    return isFound;
}

void NHTTPi_cancelAllRequests(Unk8057AAE0 *arg0) {
    Unk802FFEDC *current = NHTTPi_GetReqInfoP(arg0);
    Unk802FFED4 *queue = NHTTPi_GetListInfoP(arg0);
    Unk802FFEEC *lock = NHTTPi_GetMutexInfoP(arg0);
    Unk802F81B4 *entry = current->mCurrent;
    NHTTPi_lockReqList(lock);
    if (entry != NULL && !entry->mRequest->mIsCanceled) {
        entry->mRequest->mIsCanceled = TRUE;
        NHTTPi_SocCancel(lock, entry->mRequest, entry->mSocket);
    }
    NHTTPi_allFreeReqQueue(queue, lock);
    NHTTPi_unlockReqList(lock);
}

void NHTTP_DestroyResponse(Unk802FFEEC *lock, NHTTPResponse *response) {
    while (response->mHeaderBlocks != NULL) {
        Unk802F8AF8 *next = response->mHeaderBlocks->mNext;
        NHTTPi_free(response->mHeaderBlocks);
        response->mHeaderBlocks = next;
    }
    if (response->_20 != NULL) {
        NHTTPi_free(response->_20);
    }
    if (response->_24 != NULL) {
        NHTTPi_free(response->_24);
    }
    if (response->mRelease != NULL) {
        response->mRelease(response->mBuffer, NHTTPi_free, response->mUserParam);
        response->mBuffer = NULL;
        response->mBufferSize = 0;
    }
    Unk802FEB18 *connection = NHTTPi_Response2Connection(lock, response);
    if (connection != NULL) {
        connection->mResponse = NULL;
    }
    NHTTPi_free(response);
}

s32 NHTTPi_SocOpen(NHTTPRequest *request) {
    s32 socket = fn_802F61FC(SO_PF_INET, SO_SOCK_STREAM, 0);
    int receiveBufferSize = 0;
    if (request != NULL) {
        receiveBufferSize = request->mReceiveBufferSize;
    }
    if (socket >= 0 && receiveBufferSize != 0) {
        SOSetSockOpt(socket, SO_SOL_SOCKET, SO_SO_RCVBUF, &receiveBufferSize, sizeof(receiveBufferSize));
    }
    return socket;
}

s32 NHTTPi_SocClose(Unk802FFEEC *lock, NHTTPRequest *request, s32 socket) {
    NHTTPi_lockReqList(lock);
    if (request->mSslId > 0) {
        fn_8030074C(request->mSslId);
        request->mSslId = -1;
    }
    NHTTPi_unlockReqList(lock);
    return SOClose(socket);
}

s32 NHTTPi_SocConnect(Unk802FFED0 *arg0, Unk802FFEEC *lock, NHTTPRequest *request, s32 socket, u32 address, s32 port) {
    SOSockAddrIn sockAddr;
    sockAddr.len = sizeof(sockAddr);
    sockAddr.family = SO_PF_INET;
    sockAddr.port = SOHtoNs(port);
    sockAddr.addr.addr = address;
    if (SOConnect(socket, &sockAddr) < 0) {
        return request->mIsCanceled ? UNK802F9978_CANCELED : UNK802F9978_FAILED;
    }
    if (request->mIsHttps && !request->mHasProxy) {
        return fn_802F9A38(arg0, lock, request, socket);
    }
    return 0;
}

// TODO: starts SSL on a connected socket.
s32 fn_802F9A38(Unk802FFED0 *arg0, Unk802FFEEC *lock, NHTTPRequest *request, s32 socket) {
    BOOL isDone = FALSE;
    request->mSslId = fn_802FFF1C(request->mVerifyOption, request->mHostName);
    if (request->_C8 == 1) {
        fn_80300964(request->mSslId);
    } else if (request->mClientCert != NULL && request->mPrivateKey != NULL) {
        fn_803007F8(request->mSslId,
                    request->mClientCert,
                    request->mClientCertSize,
                    request->mPrivateKey,
                    request->mPrivateKeySize);
    }
    if (request->mRootCA != NULL) {
        fn_80300A10(request->mSslId, request->mRootCA, request->mRootCASize);
    } else {
        fn_80300B58(request->mSslId);
    }
    if (fn_80300058(request->mSslId, socket) < -1) {
        return UNK802F9978_FAILED;
    }
    while (!isDone) {
        Unk802FEB18 *connection = NHTTPi_Request2Connection(lock, request);
        s32 result = fn_80300120(request->mSslId);
        NHTTPi_SetSSLError(arg0, result);
        if (connection != NULL) {
            connection->mSslError = result;
        }
        switch (result) {
            case 0:  isDone = TRUE; break;
            case -2:
            case -3:
            case -7: break;
            default: return UNK802F9978_FAILED;
        }
    }
    return 0;
}

void NHTTPi_SocCancel(Unk802FFEEC *lock, NHTTPRequest *, s32 socket) {
    NHTTPi_lockReqList(lock);
    if (socket >= 0) {
        SOShutdown(socket, 2);
    }
    NHTTPi_unlockReqList(lock);
}

void NHTTPi_memcpy(void *dest, const void *source, s32 size) {
    memcpy(dest, source, size);
}

s32 NHTTPi_strlen(const char *text) {
    return strlen(text);
}

int NHTTPi_strcmp(const char *arg0, const char *arg1) {
    return strcmp(arg0, arg1);
}

void NHTTPi_memclr(void *dest, s32 size) {
    memset(dest, 0, size);
}

s32 NHTTPi_getUrlEncodedSize2(const char *text, s32 textSize) {
    s32 size = 0;
    char c = *text++;
    for (s32 i = 0; i < textSize; i++) {
        if ((c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || c == ' ') {
            size++;
        } else {
            size += 3;
        }
        c = *text++;
    }
    return size;
}

s32 NHTTPi_encodeUrlChar(char *dest, char c) {
    if (c == ' ') {
        dest[0] = '+';
        return 1;
    }
    if ((c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')) {
        dest[0] = c;
        return 1;
    }
    s32 high = (c >> 4) & 0xF;
    s32 low = c & 0xF;
    dest[0] = '%';
    dest[1] = high < 10 ? high + '0' : high + 'A' - 10;
    dest[2] = low < 10 ? low + '0' : low + 'A' - 10;
    return 3;
}

s32 NHTTPi_strToInt(const char *text, s32 size) {
    if (size > 10) {
        return -1;
    }
    s32 value = 0;
    BOOL hasDigit = FALSE;
    for (s32 i = 0; i < size; i++) {
        char c = text[i];
        if (hasDigit && (c == ' ' || c == '\0')) {
            break;
        }
        if (hasDigit || c != ' ') {
            if (c < '0' || c > '9') {
                return -1;
            }
            s32 previous = value;
            hasDigit = TRUE;
            value = value * 10 + c - '0';
            if (previous > value) {
                return -1;
            }
        }
    }
    return value;
}

void NHTTPi_InitThreadInfo(Unk802FFEE4 *arg0) {
    arg0->mIsQueueInitialized = FALSE;
}

void NHTTPi_IsCreateCommThreadMessageQueueOn(Unk802FFEE4 *arg0) {
    arg0->mIsQueueInitialized = TRUE;
}

BOOL NHTTPi_IsCreateCommThreadMessageQueue(Unk802FFEE4 *arg0) {
    return arg0->mIsQueueInitialized;
}

static BOOL NHTTPi_CheckHeaderEnd(const char *lastBytes, s32 position) {
    if (lastBytes[(position - 2) & 3] == '\r' && lastBytes[(position - 1) & 3] == '\r') {
        return TRUE;
    }
    if (lastBytes[(position - 2) & 3] == '\n' && lastBytes[(position - 1) & 3] == '\n') {
        return TRUE;
    }
    if (lastBytes[(position - 4) & 3] == '\r' && lastBytes[(position - 3) & 3] == '\n' &&
        lastBytes[(position - 2) & 3] == '\r' && lastBytes[(position - 1) & 3] == '\n') {
        return TRUE;
    }
    return FALSE;
}

// TODO: collects data in a buffer of 256 bytes and sends the buffer when it is full.
s32 fn_802FAB38(NHTTPRequest *request, char *buffer, s32 socket, s32 *used, const char *data, s32 size) {
    s32 copySize;
    s32 remaining = size;
    while (remaining > 0) {
        if (request->mIsCanceled) {
            return -1;
        }
        copySize = remaining;
        if (copySize > UNK802FAB38_BUFFER_SIZE - *used) {
            copySize = UNK802FAB38_BUFFER_SIZE - *used;
        }
        NHTTPi_memcpy(buffer + *used, data, copySize);
        *used += copySize;
        data += copySize;
        remaining -= copySize;
        if (*used == UNK802FAB38_BUFFER_SIZE) {
            s32 sent = NHTTPi_SocSend(request, socket, buffer, UNK802FAB38_BUFFER_SIZE, 0);
            if (sent <= 0) {
                return sent;
            }
            *used -= sent;
        }
    }
    return size;
}

// TODO: asks for a new buffer when the buffer of the response is full or missing. Returns whether there is room.
BOOL fn_802FAEAC(Unk802FFEEC *lock, NHTTPResponse *response) {
    BOOL result = FALSE;
    BOOL isFull = NHTTPi_isRecvBufFull(response, response->mBodySize);
    if (response->mBufferSize == 0 || response->mBuffer == NULL || isFull) {
        Unk802FEB18 *connection = NHTTPi_Response2Connection(lock, response);
        if (connection != NULL) {
            NHTTPi_BufferFullCallback(lock, connection);
            if (response->mBuffer != NULL && response->mBufferSize != 0 &&
                !NHTTPi_isRecvBufFull(response, response->mBodySize)) {
                result = TRUE;
            }
        }
    } else if (!isFull) {
        result = TRUE;
    }
    return result;
}

// TODO: sets the address and the port to connect to: those of the proxy when the request has one.
BOOL fn_802FD05C(Unk802FE914 *work) {
    NHTTPRequest *request = NHTTPi_GetReqInfoP(NHTTPi_GetSystemInfoP())->mCurrent->mRequest;
    const char *hostName = request->mHostName;
    if (request->mHasProxy) {
        hostName = request->mProxyHostName;
    }
    if (NHTTPi_strlen(hostName) == 0 || NHTTPi_strcmp(hostName, work->mHostName) != 0) {
        work->mAddress = NHTTPi_resolveHostname(request, hostName);
        if (work->mAddress == 0) {
            if (request->mHasProxy) {
                work->mError = NHTTP_ERROR_DNS_PROXY;
                return FALSE;
            }
            work->mError = NHTTP_ERROR_DNS;
            return FALSE;
        }
    } else {
        work->mAddress = work->mLastAddress;
    }
    NHTTPi_memclr(work->mHostName, sizeof(work->mHostName));
    NHTTPi_memcpy(work->mHostName, hostName, NHTTPi_strlen(hostName));
    work->mPort = request->mPort;
    if (request->mHasProxy) {
        work->mPort = request->mProxyPort;
    }
    if (work->mAddress != work->mLastAddress || work->mPort != work->mLastPort || request->mIsHttps == TRUE) {
        work->_338 = 0;
    }
    work->mLastAddress = work->mAddress;
    work->mLastPort = work->mPort;
    return TRUE;
}

// TODO: receives the header of the response, one byte at a time.
BOOL fn_802FDE70(Unk802FE914 *work) {
    Unk8057AAE0 *library = NHTTPi_GetSystemInfoP();
    NHTTPRequest *request = NHTTPi_GetReqInfoP(library)->mCurrent->mRequest;
    NHTTPResponse *response = request->mResponse;
    Unk802FEB18 *connection = NHTTPi_Request2Connection(NHTTPi_GetMutexInfoP(library), request);
    Unk802FFED0 *common = NHTTPi_GetBgnEndInfoP(library);
    char lastBytes[4] = {0};
    if (connection != NULL) {
        connection->_0 = 3;
    }
    response->mHeaderSize = 0;
    NHTTPi_memclr(work->_304, sizeof(work->_304));
    Unk802F8AF8 *block = response->mHeaderBlocks;
    work->mPosition = 0;
    do {
        s32 received;
        if (request->mIsCanceled) {
            return FALSE;
        }
        if (work->mPosition < (s32)sizeof(response->mHeader)) {
            received = fn_802F9D24(request, common->mSocket, &response->mHeader[work->mPosition], 1, 0);
            lastBytes[work->mPosition & 3] = response->mHeader[work->mPosition];
        } else {
            s32 offset = work->mPosition & (sizeof(block->mData) - 1);
            if (offset == 0) {
                if (block != NULL) {
                    block->mNext = static_cast<Unk802F8AF8 *>(NHTTPi_alloc(sizeof(Unk802F8AF8), 4));
                    block = block->mNext;
                } else {
                    block = static_cast<Unk802F8AF8 *>(NHTTPi_alloc(sizeof(Unk802F8AF8), 4));
                    response->mHeaderBlocks = block;
                }
                if (block == NULL) {
                    work->mError = NHTTP_ERROR_ALLOC;
                    return FALSE;
                }
                block->mNext = NULL;
            }
            received = fn_802F9D24(request, common->mSocket, &block->mData[offset], 1, 0);
            lastBytes[work->mPosition & 3] = block->mData[offset];
        }
        if (received <= 0) {
            work->mError = NHTTP_ERROR_REVOLUTIONWIFI;
            return FALSE;
        }
        work->mPosition += received;
    } while (!NHTTPi_CheckHeaderEnd(lastBytes, work->mPosition));
    response->mHeaderSize = work->mPosition;
    if (response->mHeaderSize == 0) {
        work->mError = NHTTP_ERROR_HTTPPARSE;
        return FALSE;
    }
    return TRUE;
}

// TODO: creates a connection with its request and its response.
Unk802FEB18 *
fn_802FEB18(const char *url, s32 method, char *buffer, u32 bufferSize, Unk802FEB18Callback callback, void *userParam) {
    Unk802FEB18 *connection;
    Unk8057AAE0 *library = NHTTPi_GetSystemInfoP();
    Unk802FFED0 *common = NHTTPi_GetBgnEndInfoP(library);
    Unk802FFEEC *lock = NHTTPi_GetMutexInfoP(library);
    connection = static_cast<Unk802FEB18 *>(NHTTPi_alloc(sizeof(Unk802FEB18), 4));
    if (connection == NULL) {
        NHTTPi_SetError(common, NHTTP_ERROR_ALLOC);
        return NULL;
    }
    connection->mRequest = fn_802F8CC0(common, url, method, buffer, bufferSize, userParam, NULL, NULL);
    if (connection->mRequest == NULL) {
        NHTTPi_free(connection);
        return NULL;
    }
    connection->mResponse = connection->mRequest->mResponse;
    connection->_0 = 0;
    connection->mCallback = callback;
    connection->_40 = NULL;
    connection->_44 = 0;
    connection->mId = -1;
    NHTTPi_CommitConnectionList(lock, connection);
    connection->mError = NHTTP_ERROR_BUSY;
    OSInitCond(&connection->mCond);
    OSInitMutex(&connection->mMutex);
    NHTTPi_SetVirtualContentLength(connection, 0);
    connection->mRequestCallback = NULL;
    return connection;
}

s32 NHTTPStartConnection(Unk802FEB18 *connection) {
    Unk8057AAE0 *library = NHTTPi_GetSystemInfoP();
    connection = NHTTPi_GetConnection(NHTTPi_GetMutexInfoP(library), connection);
    if (connection == NULL) {
        return -1;
    }
    if (connection->mRequest == NULL) {
        return -1;
    }
    connection->mId = NHTTP_SendRequestAsync(library, connection->mRequest);
    if (connection->mId >= 0) {
        connection->_0 = 1;
    }
    return 0;
}

s32 NHTTPGetBodyBuffer(Unk802FEB18 *connection, char **buffer, u32 *bufferSize) {
    Unk802FFEEC *lock = NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP());
    Unk802FEB18 *found = NHTTPi_GetConnection(lock, connection);
    if (found != NULL) {
        NHTTPResponse *response = NHTTPi_Connection2Response(lock, found);
        if (response != NULL) {
            *buffer = response->mBuffer;
            *bufferSize = response->mBufferSize;
            return response->mBodySize;
        }
        return -1;
    }
    return -1;
}

void *NHTTPGetUserParam(Unk802FEB18 *connection) {
    Unk802FFEEC *lock = NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP());
    Unk802FEB18 *found = NHTTPi_GetConnection(lock, connection);
    if (found != NULL) {
        NHTTPResponse *response = NHTTPi_Connection2Response(lock, found);
        return response != NULL ? response->mUserParam : NULL;
    }
    return NULL;
}

s32 NHTTPGetConnectionError(Unk802FEB18 *connection) {
    connection = NHTTPi_GetConnection(NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP()), connection);
    if (connection != NULL) {
        return connection->mError;
    }
    return -1;
}

// TODO: calls fn_802F7C18 on the state of the library.
s32 fn_802FEE28(NHTTPAlloc allocate, NHTTPFree free, OSPriority priority) {
    return fn_802F7C18(NHTTPi_GetSystemInfoP(), allocate, free, priority) ? 0 : -1;
}

void NHTTPCleanupAsync(NHTTPCleanupCallback callback) {
    NHTTPi_CleanupAsync(NHTTPi_GetSystemInfoP(), callback);
}

int NHTTPGetError() {
    return NHTTPi_GetSSLError(&NHTTPi_GetSystemInfoP()->_000);
}

NHTTPRequest *NHTTPCreateRequest(
    const char *url, s32 method, char *buffer, u32 bufferSize, NHTTPRequestCallback requestCallback, void *userParam) {
    return NHTTPCreateRequestEx(url, method, buffer, bufferSize, requestCallback, userParam, NULL, NULL);
}

// TODO: calls NHTTP_AddHeaderField on the request of a connection.
s32 fn_802FF1A0(void *object, const char *name, const char *value) {
    Unk8057AAE0 *library = NHTTPi_GetSystemInfoP();
    NHTTPRequest *request = NHTTPi_GetRequest(NHTTPi_GetMutexInfoP(library), object);
    if (request != NULL) {
        return NHTTP_AddHeaderField(request, NHTTPi_GetBgnEndInfoP(library), name, value) ? 0 : -1;
    }
    return -1;
}

// TODO: calls fn_802F8028 on the request of a connection.
s32 fn_802FF238(void *object, const char *name, const char *value) {
    Unk8057AAE0 *library = NHTTPi_GetSystemInfoP();
    NHTTPRequest *request = NHTTPi_GetRequest(NHTTPi_GetMutexInfoP(library), object);
    if (request != NULL) {
        return fn_802F8028(request, NHTTPi_GetBgnEndInfoP(library), name, value) ? 0 : -1;
    }
    return -1;
}

NHTTPConnection NHTTPSendRequestAsync(NHTTPRequest *request) {
    Unk802FEB18 *connection = NHTTPi_Request2Connection(NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP()), request);
    if (connection != NULL && NHTTPStartConnection(connection) == 0) {
        return connection->mId;
    }
    return -1;
}

int NHTTPCancelRequestAsync(NHTTPConnection id) {
    return NHTTP_CancelRequestAsync(NHTTPi_GetSystemInfoP(), id) ? 0 : -1;
}

void NHTTPDestroyResponse(NHTTPResponse *response) {
    Unk802FFEEC *lock = NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP());
    Unk802FEB18 *connection = NHTTPi_Response2Connection(lock, response);
    if (connection != NULL) {
        if (NHTTPi_Connection2Response(lock, connection) != NULL) {
            NHTTP_DestroyResponse(lock, connection->mResponse);
        }
        NHTTPi_OmitConnectionList(lock, connection);
        NHTTPi_free(connection);
    }
}

s32 NHTTPGetBodyAll(NHTTPResponse *response, char **buffer) {
    Unk802FEB18 *connection = NHTTPi_Response2Connection(NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP()), response);
    if (connection != NULL) {
        u32 bufferSize = 0;
        return NHTTPGetBodyBuffer(connection, buffer, &bufferSize);
    }
    return -1;
}

s32 NHTTPGetResultCode(void *object) {
    NHTTPResponse *response = NHTTPi_GetResponse(NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP()), object);
    if (response == NULL) {
        return -1;
    }
    if (response->mHasResultCode) {
        return response->mResultCode;
    }
    return -1;
}

s32 NHTTPSetVerifyOption(void *object, u32 verifyOption) {
    NHTTPRequest *request = NHTTPi_GetRequest(NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP()), object);
    if (request == NULL) {
        return -1;
    }
    request->mVerifyOption = verifyOption;
    return 0;
}

// TODO: sets _C8 and removes the client certificate of a request.
s32 fn_802FF798(void *object) {
    NHTTPRequest *request = NHTTPi_GetRequest(NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP()), object);
    if (request == NULL) {
        return -1;
    }
    request->_C8 = 1;
    request->mClientCert = NULL;
    request->mClientCertSize = 0;
    request->mPrivateKey = NULL;
    request->mPrivateKeySize = 0;
    return 0;
}

// TODO: removes the root certificate of a request.
s32 fn_802FF800(void *object) {
    NHTTPRequest *request = NHTTPi_GetRequest(NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP()), object);
    if (request == NULL) {
        return -1;
    }
    request->mRootCA = NULL;
    request->mRootCASize = 0;
    return 0;
}

static Unk802FEB18 *NHTTPi_ControlConnectionList(Unk802FFEEC *lock, void *object, u32 operation) {
    Unk802FEB18 *result = NULL;
    NHTTPi_lockReqList(lock);
    if (operation == UNK802FF858_ADD) {
        result = static_cast<Unk802FEB18 *>(object);
        result->mNext = lbl_80640228;
        lbl_80640228 = result;
    } else {
        for (Unk802FEB18 **link = &lbl_80640228; *link != NULL; link = &(*link)->mNext) {
            Unk802FEB18 *connection = *link;
            switch (operation) {
                case UNK802FF858_FIND:
                    if (connection == object) {
                        result = connection;
                    }
                    break;
                case UNK802FF858_FIND_REQUEST:
                    if (connection->mRequest == object) {
                        result = connection;
                    }
                    break;
                case UNK802FF858_FIND_RESPONSE:
                    if (connection->mResponse == object) {
                        result = connection;
                    }
                    break;
                case UNK802FF858_REMOVE:
                    if (connection == object) {
                        result = connection;
                        *link = connection->mNext;
                    }
                    break;
            }
            if (result != NULL) {
                break;
            }
        }
    }
    NHTTPi_unlockReqList(lock);
    return result;
}

s32 NHTTPi_CommitConnectionList(Unk802FFEEC *lock, Unk802FEB18 *connection) {
    return NHTTPi_ControlConnectionList(lock, connection, UNK802FF858_ADD) != (void *)NULL ? 0 : -1;
}

s32 NHTTPi_OmitConnectionList(Unk802FFEEC *lock, Unk802FEB18 *connection) {
    return NHTTPi_ControlConnectionList(lock, connection, UNK802FF858_REMOVE) != (void *)NULL ? 0 : -1;
}

NHTTPRequest *NHTTPi_Connection2Request(Unk802FFEEC *lock, Unk802FEB18 *connection) {
    connection = NHTTPi_ControlConnectionList(lock, connection, UNK802FF858_FIND);
    return connection != NULL ? connection->mRequest : NULL;
}

NHTTPResponse *NHTTPi_Connection2Response(Unk802FFEEC *lock, Unk802FEB18 *connection) {
    connection = NHTTPi_ControlConnectionList(lock, connection, UNK802FF858_FIND);
    return connection != NULL ? connection->mResponse : NULL;
}

Unk802FEB18 *NHTTPi_Request2Connection(Unk802FFEEC *lock, NHTTPRequest *request) {
    return NHTTPi_ControlConnectionList(lock, request, UNK802FF858_FIND_REQUEST);
}

Unk802FEB18 *NHTTPi_Response2Connection(Unk802FFEEC *lock, NHTTPResponse *response) {
    return NHTTPi_ControlConnectionList(lock, response, UNK802FF858_FIND_RESPONSE);
}

Unk802FEB18 *NHTTPi_GetConnection(Unk802FFEEC *lock, Unk802FEB18 *connection) {
    return NHTTPi_ControlConnectionList(lock, connection, UNK802FF858_FIND);
}

NHTTPRequest *NHTTPi_GetRequest(Unk802FFEEC *lock, void *object) {
    Unk802FEB18 *connection = NHTTPi_ControlConnectionList(lock, object, UNK802FF858_FIND);
    return connection != NULL ? connection->mRequest : static_cast<NHTTPRequest *>(object);
}

NHTTPResponse *NHTTPi_GetResponse(Unk802FFEEC *lock, void *object) {
    Unk802FEB18 *connection = NHTTPi_ControlConnectionList(lock, object, UNK802FF858_FIND);
    return connection != NULL ? connection->mResponse : static_cast<NHTTPResponse *>(object);
}

s32 NHTTPi_GetConnectionListLength() {
    s32 count = 0;
    for (Unk802FEB18 *connection = lbl_80640228; connection != NULL; connection = connection->mNext) {
        count++;
    }
    return count;
}

void NHTTPi_CompleteCallback(Unk802FFEEC *lock, Unk802FEB18 *connection) {
    if (NHTTPi_ControlConnectionList(lock, connection, UNK802FF858_FIND) != NULL && connection->mCallback != NULL) {
        connection->mCallback(connection, UNK802FEB18_END, NULL);
    }
}

Unk802FFED0 *NHTTPi_GetBgnEndInfoP(Unk8057AAE0 *arg0) {
    return &arg0->_000;
}

Unk802FFED4 *NHTTPi_GetListInfoP(Unk8057AAE0 *arg0) {
    return &arg0->_800;
}

Unk802FFEDC *NHTTPi_GetReqInfoP(Unk8057AAE0 *arg0) {
    return &arg0->_808;
}

Unk802FFEE4 *NHTTPi_GetThreadInfoP(Unk8057AAE0 *arg0) {
    return &arg0->_840;
}

Unk802FFEEC *NHTTPi_GetMutexInfoP(Unk8057AAE0 *arg0) {
    return &arg0->_80C;
}

void NHTTPi_SetVirtualContentLength(Unk802FEB18 *connection, s32 virtualContentLength) {
    if (connection != NULL) {
        connection->mVirtualContentLength = virtualContentLength;
    }
}

s32 NHTTPi_GetVirtualContentLength(Unk802FEB18 *connection) {
    if (connection != NULL) {
        return connection->mVirtualContentLength;
    }
    return 0;
}

// TODO: sets the key of an RC4 stream. Only the first 16 bytes of the key are used.
void fn_80300C10(Unk80300C10 *state, const u8 *key, u32 keySize) {
    s32 i;
    u8 keyIndex;
    u8 j;
    u8 value;

    if (keySize > 16) {
        keySize = 16;
    }

    u8 *table = state->mTable;
    state->mI = 0;
    state->mJ = 0;
    for (s32 index = 0; index < 256; index++) {
        table[index] = index;
    }

    j = 0;
    keyIndex = 0;
    for (i = 0; i < 256; i++) {
        value = table[i];
        j = j + value + key[keyIndex++];
        if (keyIndex == (u8)keySize) {
            keyIndex = 0;
        }
        table[i] = table[j];
        table[j] = value;
    }
}

// TODO: encrypts or decrypts a buffer with an RC4 stream.
void fn_80300E68(Unk80300C10 *state, u8 *dest, const u8 *source, u32 size) {
    u8 first;
    u8 second;
    u32 i;
    u32 j;
    u8 *table;

    if (size == 0) {
        return;
    }

    i = state->mI;
    j = state->mJ;
    table = state->mTable;
    while (size--) {
        i = (i + 1) & 0xFF;
        first = table[i];
        j = (j + first) & 0xFF;
        second = table[j];
        table[j] = first;
        table[i] = second;
        *dest++ = *source++ ^ table[(first + second) & 0xFF];
    }
    state->mI = i;
    state->mJ = j;
}
}
