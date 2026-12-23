#include ".unsorted/802ED204.hpp"

#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <private/ios.h>
#include <private/ipc.h>
#include <private/nwc24/NWC24Schedule.h>
#include <private/os.h>
#include <revolution/ncd.h>
#include <revolution/os.h>
#include <revolution/soex.h>

#include "common.hpp"

extern "C" {

extern u32 lbl_8063DEC0;
extern u32 lbl_8064020C;
extern u8 lbl_80445BB0[];
void fn_802F7FC0();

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

void fn_802F7C00(u8 *p, u32 v) {
    *(u32 *)(p + 0x7d8) = v;
}
void fn_802F7C08(u8 *p, u32 v) {
    *(u32 *)(p + 0x7d4) = v;
}
u32 fn_802F7C10(u8 *p) {
    return *(u32 *)(p + 0x7d4);
}
void fn_802F83F0(void) {
    fn_802F7FC0();
}
void fn_802F8440(void) {}
u32 fn_802FAA68(u8 *p) {
    return *(u32 *)(p + 0x348);
}
void fn_802FFED0(void) {}
u8 *fn_802FFED4(u8 *p) {
    return p + 0x800;
}
u8 *fn_802FFEDC(u8 *p) {
    return p + 0x808;
}
u8 *fn_802FFEE4(u8 *p) {
    return p + 0x840;
}
u8 *fn_802FFEEC(u8 *p) {
    return p + 0x80c;
}
void fn_802F83F4(u8 *p) {
    *(u32 *)(p + 0x18) = 0x0;
}
void fn_802F8CB4(u8 *p) {
    *(u32 *)(p + 0x0) = 0x0;
}
void fn_802FAA50(u8 *p) {
    *(u32 *)(p + 0x348) = 0x0;
}
void fn_802FAA5C(u8 *p) {
    *(u32 *)(p + 0x348) = 0x1;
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
