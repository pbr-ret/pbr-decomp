#include ".unsorted/802ED204.hpp"

#include ".unsorted/8025E348.hpp"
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
#include <revolution/wpad.h>

#include "common.hpp"

extern "C" {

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
    NCD_PROFILE_WIRED   = 0x1,
    NCD_PROFILE_DHCP    = (1 << NCD_DHCP_FLAG) | (1 << NCD_DNS_FLAG),
    NCD_PROFILE_PROXY   = 0x10,
    NCD_PROFILE_ENABLED = 0x80,
};

// Values of NCDWirelessProfile::configMethod.
enum {
    NCD_CONFIG_METHOD_1 = 1, // in a list of its own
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
static int GetStartupErrorCode(int error, int connectionType);

/* 0x80579060 */ static OSMutex sMutex;
/* 0x80579080 */ static NCDResult sResult ALIGN32;
/* 0x805790A0 */ static IOSIoVector sVector[4] ALIGN32;
/* 0x8063DEA8 */ const char *__NCDVersion = "<< RVL_SDK - NCD \trelease build: Mar  9 2007 15:08:17 (0x4199_60831) >>";
/* 0x806401F0 */ static u32 sFlags;
/* 0x806401F4 */ static NCDWork *sWork;

extern WDi_Work_ wdifWork;

#define WDi_Work WDi_GetWork()
#define WDi_WorkSize sizeof(WDi_Work_)

enum {
    WD_IOCTLV_1002 = 0x1002,
    WD_IOCTLV_1003 = 0x1003,
    WD_IOCTLV_1006 = 0x1006,
    WD_IOCTLV_1007 = 0x1007,
    WD_IOCTLV_1010 = 0x1010,
    WD_IOCTLV_8000 = 0x8000,
};

extern const char *lbl_8063DEC0;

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
    SO_ERR_62               = -62,
    SO_ERR_68               = -68,
    SO_ERR_TIMEOUT          = -76,
    SO_ERR_100              = -100,
    SO_ERR_101              = -101,
    SO_ERR_102              = -102,
    SO_ERR_111              = -111,
    SO_ERR_112              = -112,
    SO_ERR_121              = -121,
    SO_ERR_FATAL            = 0x80000000,
};

enum {
    SO_IOCTL_1                  = 1,
    SO_IOCTL_BIND               = 2,
    SO_IOCTL_CLOSE              = 3,
    SO_IOCTL_CONNECT            = 4,
    SO_IOCTL_FCNTL              = 5,
    SO_IOCTL_GET_SOCK_NAME      = 7,
    SO_IOCTL_GET_SOCK_OPT       = 8,
    SO_IOCTL_SET_SOCK_OPT       = 9,
    SO_IOCTL_10                 = 10,
    SO_IOCTL_POLL               = 11,
    SO_IOCTLV_RECV_FROM         = 12,
    SO_IOCTLV_SEND_TO           = 13,
    SO_IOCTL_SHUTDOWN           = 14,
    SO_IOCTL_SOCKET             = 15,
    SO_IOCTL_GET_HOST_ID        = 16,
    SO_IOCTL_GET_HOST_BY_NAME   = 17,
    SO_IOCTL_INET_ATON          = 21,
    SO_IOCTLV_GET_ADDR_INFO     = 24,
    SO_IOCTLV_GET_INTERFACE_OPT = 28,
    SO_IOCTL_31                 = 31,
};

// First argument of the allocator, one for each use.
enum {
    SO_MEMORY_ADDR_INFO = 10,
    SO_MEMORY_HOST_ENT  = 11,
    SO_MEMORY_REQUEST   = 12,
    SO_MEMORY_RECEIVE   = 13,
    SO_MEMORY_SEND      = 14,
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

#define OPEN_SSL_IOS() IOS_Open("/dev/net/ssl", 0)

enum {
    SSL_IOCTL_NEW = 1,
    SSL_IOCTL_CONNECT,
    SSL_IOCTL_DO_HANDSHAKE,
    SSL_IOCTL_READ,
    SSL_IOCTL_WRITE,
    SSL_IOCTL_SHUTDOWN,
    SSL_IOCTL_SET_CLIENT_CERT,
    SSL_IOCTL_8,
    SSL_IOCTL_SET_ROOT_CA = 10,
    SSL_IOCTL_11,
};

#define MAX_IOS_VECS 4

extern SOSysWork lbl_8057AAB8;
extern char lbl_8057AAD0[16];
extern const char *lbl_8063DEC8;
extern BOOL lbl_8063DECC;
extern u8 lbl_80640218;
extern s32 lbl_8064021C;
extern BOOL lbl_80640220;

// Values of 16 and 32 bits are stored with the least significant byte first.
#define LOAD_LE16(bytes) ((bytes)[0] | (bytes)[1] << 8)
#define LOAD_LE32(bytes) ((bytes)[0] | (bytes)[1] << 8 | (bytes)[2] << 16 | (bytes)[3] << 24)

enum {
    // Not one of the results that fn_8025E518 names. Returned when a wait of MP_WAIT ends without success.
    MP_RESULT_235 = -235,
};

#define MP_STATIONS 16
#define MP_PERIOD 16720 // of mPeriodAlarm, in microseconds
#define MP_WAIT 30000   // for the wireless driver, in milliseconds

extern WD_Info lbl_805790C0;
extern Unk802EE38C lbl_80579160;
extern const char *lbl_8063DEB0;
extern s32 lbl_8063DEB4; // result of NCDLockWirelessDriver, -1 when the driver is not locked
extern BOOL lbl_8063DEB8;
extern BOOL lbl_806401F8; // TRUE while MP is running
extern BOOL lbl_806401FC;
extern Unk802F0858 *const lbl_80643030;
extern const u8 lbl_80643038[6]; // address of an unused station

enum {
    MPDL_ERR_NOT_RUNNING = -236, // fn_802F4650 also returns it when MPDL is already running
};

extern Unk802F4B30 lbl_80579200[16];
extern Unk802F433C lbl_80579480;
extern Unk802F13A0 lbl_80579540;
extern u8 lbl_80579580[];
extern OSThread lbl_805797A0;
extern Unk802F4910 *volatile lbl_80640200;
extern u32 lbl_80640204;
extern BOOL lbl_80640208;
extern u32 lbl_8064020C;
extern s32 lbl_80640210;           // number of entries put in state 1 and not back in state 0
extern volatile BOOL lbl_80640214; // set by fn_802F4650, even when it fails, and cleared by fn_802F4910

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

s32 NCDiGetEnabledConfigList(u32 *wired, u32 *wireless, u32 *other) {
    s32 result;
    u32 wiredList = 0;
    u32 wirelessList = 0;
    u32 otherList = 0;

    LockRight();
    result = ExecConfigCommand("NCDiGetEnabledConfigList", NULL, NCD_IOCTLV_READ_CONFIG);
    if (result == 0) {
        for (s32 i = 0; i < 3; i++) {
            const NCDProfile *profile = &sWork->mConfig.profiles[i];
            if (profile->flags & NCD_PROFILE_ENABLED) {
                if (profile->flags & NCD_PROFILE_WIRED) {
                    wiredList |= 1 << i;
                } else if (profile->netif.wireless.configMethod != NCD_CONFIG_METHOD_1) {
                    wirelessList |= 1 << i;
                } else {
                    otherList |= 1 << i;
                }
            }
        }
    }
    OSUnlockMutex(&sMutex);

    if (wired != NULL) {
        *wired = wiredList;
    }
    if (wireless != NULL) {
        *wireless = wirelessList;
    }
    if (other != NULL) {
        *other = otherList;
    }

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

// Imported from koopthekoopa/wii-ipl (CC0), libs/RevoEX/src/wd/wd_misc.c
struct WDi_Work_ *WDi_GetWork() {
    return &wdifWork;
}

s32 WDi_Ioctlv(s32 cmd, u32 readCount, u32 writeCount, IOSIoVector *vec) {
    s32 fd;
    if (wdifWork.IOSFd < 0) {
        return WD_INTERNAL_ERR_INVALID_FD;
    }
    fd = wdifWork.IOSFd;
    return IOS_Ioctlv(fd, cmd, readCount, writeCount, vec);
}

s32 WDi_SetupHeap(u32 size) {
    u8 *lo = (u8 *)IPCGetBufferLo();

    if (wdifWork.IOSHeap == -1) {
        u8 *hi = (u8 *)IPCGetBufferHi();
        if ((lo + size) > hi) {
            return IPC_RESULT_ALLOC_FAILED;
        }

        wdifWork.IOSHeap = iosCreateHeap(lo, size);
        if (wdifWork.IOSHeap < 0) {
            return wdifWork.IOSHeap;
        }
        IPCSetBufferLo((void *)((u32)lo + size));
    }

    return WD_INTERNAL_ERR_OK;
}

s32 WDi_CleanupHeap() {
    return WD_INTERNAL_ERR_OK;
}

// Written from the binary, on the model of WD_GetInfo in koopthekoopa/wii-ipl (CC0),
// libs/RevoEX/src/wd/wd_request.c

// TODO: the MP library calls it with 1 when it starts and with 0 when it stops, then polls fn_802EDED8.
s32 fn_802EDE50(u32 arg0) {
    s32 result;
    struct Request {
        IOSIoVector vec[1];
        u32 arg0;
    } *request;

    request = (Request *)iosAllocAligned(WDi_Work->IOSHeap, sizeof(*request), DEFAULT_ALIGN);

    request->vec[0].base = (u8 *)&request->arg0;
    request->arg0 = arg0;

    request->vec[0].length = sizeof(request->arg0);

    result = WDi_Ioctlv(WD_IOCTLV_1002, 1, 0, request->vec);

    iosFree(WDi_Work->IOSHeap, request);

    return result;
}

// TODO: returns the state that fn_802EDE50 sets.
s32 fn_802EDED8() {
    return WDi_Ioctlv(WD_IOCTLV_1003, 0, 0, NULL);
}

// TODO: sends a number and a block of 0x80 bytes.
s32 fn_802EDFC4(u16 arg0, const void *arg1) {
    s32 result;
    struct Request {
        IOSIoVector vec[2];
        u16 arg0;
    } *request;

    request = (Request *)iosAllocAligned(WDi_Work->IOSHeap, sizeof(*request), DEFAULT_ALIGN);

    request->vec[0].base = (u8 *)&request->arg0;
    request->arg0 = arg0;
    request->vec[1].base = (u8 *)arg1;

    request->vec[0].length = sizeof(request->arg0);
    request->vec[1].length = 0x80;

    result = WDi_Ioctlv(WD_IOCTLV_1006, 2, 0, request->vec);

    iosFree(WDi_Work->IOSHeap, request);

    return result;
}

// TODO: sends the number that fn_802EDFC4 also takes.
s32 fn_802EE064(u16 arg0) {
    s32 result;
    struct Request {
        IOSIoVector vec[1];
        u16 arg0;
    } *request;

    request = (Request *)iosAllocAligned(WDi_Work->IOSHeap, sizeof(*request), DEFAULT_ALIGN);

    request->arg0 = arg0;
    request->vec[0].base = (u8 *)&request->arg0;
    request->vec[0].length = sizeof(request->arg0);

    result = WDi_Ioctlv(WD_IOCTLV_1010, 1, 0, request->vec);

    iosFree(WDi_Work->IOSHeap, request);

    return result;
}

// TODO: the MP library passes the MAC address of a station.
s32 fn_802EE0EC(const u8 *macAddr) {
    s32 result;
    struct Request {
        IOSIoVector vec[1];
        u8 macAddr[WD_BSSID_LENGTH];
    } *request;

    request = (Request *)iosAllocAligned(WDi_Work->IOSHeap, sizeof(*request), DEFAULT_ALIGN);

    request->vec[0].base = request->macAddr;
    memcpy(request->macAddr, macAddr, WD_BSSID_LENGTH);

    request->vec[0].length = WD_BSSID_LENGTH;

    result = WDi_Ioctlv(WD_IOCTLV_1007, 1, 0, request->vec);

    iosFree(WDi_Work->IOSHeap, request);

    return result;
}

// TODO: fills a buffer for the receiving thread of the MP library.
s32 fn_802EE464(void *buffer, u16 size) {
    s32 result;
    IOSIoVector *vec;

    vec = (IOSIoVector *)iosAllocAligned(WDi_Work->IOSHeap, sizeof(IOSIoVector), DEFAULT_ALIGN);

    vec[0].base = (u8 *)buffer;
    vec[0].length = size;

    result = WDi_Ioctlv(WD_IOCTLV_8000, 0, 1, vec);

    iosFree(WDi_Work->IOSHeap, vec);

    return result;
}

// Imported from koopthekoopa/wii-ipl (CC0), libs/RevoEX/src/wd/wd_init.c
s32 WD_Startup(u32 flags) {
    s32 result;

    BOOL enabled = OSDisableInterrupts();

    if (!(WDi_Work->IOSFd < 0)) {
        result = WD_INTERNAL_ERR_ALREADY_INITIALIZED;
    } else {
        if (!WDi_Work->initialized) {
            memset(WDi_Work, 0, WDi_WorkSize);
            WDi_Work->initialized = TRUE;
            WDi_Work->IOSHeap = -1;
        }
        WDi_Work->IOSFd = IOS_Open("/dev/net/wd/command", flags | 0x10000);
        if (WDi_Work->IOSFd < 0) {
            result = WDi_Work->IOSFd;
        } else {
            result = WDi_SetupHeap(0x1000);
        }
    }

    OSRestoreInterrupts(enabled);
    return result;
}

s32 WD_Cleanup() {
    BOOL enabled = OSDisableInterrupts();

    s32 result = IOS_Close(WDi_Work->IOSFd);
    if (result >= 0) {
        WDi_Work->IOSFd = -1;
        result = WDi_CleanupHeap(); // always OK.
    }

    OSRestoreInterrupts(enabled);
    return result;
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

static inline u32 getCrc8(const u8 *table, const u8 *data, u32 size) {
    u32 crc = 0;

    for (u32 i = 0; i < size; i++) {
        crc = table[(crc ^ *data++) & 0xFF];
    }
    return crc;
}

// TODO: CRC-8 of a buffer, with the table of fn_802EE638.
u8 fn_802EE778(const u8 *table, const u8 *data, u32 size) {
    return getCrc8(table, data, size);
}

// TODO: CRC-32 of a buffer, with the table of fn_802EE6D8.
u32 fn_802EE848(const u32 *table, const u8 *data, u32 size) {
    u32 crc = 0xFFFFFFFF;

    for (u32 i = 0; i < size; i++) {
        crc = (crc >> 8) ^ table[(crc ^ *data++) & 0xFF];
    }

    return ~crc;
}

// TODO: number of bits set.
u8 fn_802EE98C(u32 value) {
    u32 count = value - ((value >> 1) & 0x55555555);

    count = (count & 0x33333333) + ((count >> 2) & 0x33333333);
    count += count >> 4;
    count &= 0x0F0F0F0F;
    count += count >> 8;
    count += count >> 16;
    return count;
}

// TODO: checksum of 51 values of 16 bits: complement of their sum, with the carries added back.
u16 fn_802EE9E4(const u8 *data) {
    u32 sum = 0;

    for (s32 i = 0; i < 51; i++) {
        sum += LOAD_LE16(data);
        data += 2;
    }
    sum = (sum >> 16) + (sum & 0xFFFF);
    sum = (sum >> 16) + (sum & 0xFFFF);
    return ~sum;
}

// TODO: compares two buffers. Returns the difference of the first bytes that differ, or 0.
int fn_802EEB4C(const u8 *left, const u8 *right, u32 size) {
    int difference = 0;

    for (u32 i = 0; difference == 0 && i < size; i++) {
        difference = left[i] - right[i];
    }
    return difference;
}

// TODO: copies a text and fills the rest with zeros. Returns its length.
u32 fn_802EEB88(u8 *dest, u32 size, const u16 *text) {
    u32 maxLength = size / 2;
    u32 i;
    u32 length;

    for (i = 0; i < maxLength; i++) {
        u16 character = *text++;
        if (character == 0) {
            break;
        }
        *dest++ = character;
        *dest++ = character >> 8;
    }
    length = i;
    for (; i < maxLength; i++) {
        *dest++ = 0;
        *dest++ = 0;
    }
    return length;
}

static inline BOOL isInside(u32 address, u32 size, u32 start, u32 end) {
    return address >= start && address + size <= end;
}

// TODO: checks the region of a segment. With arg3, segment 2 may also lie in two regions further up, and *arg4 tells
// that it does. arg4 may be NULL.
BOOL fn_802EEC4C(s32 segment, u32 address, u32 size, BOOL arg3, BOOL *arg4) {
    BOOL result = FALSE;

    if (arg4 != NULL) {
        *arg4 = FALSE;
    }
    if (segment < UNK802EEC4C_COUNT && ((address | size) & 0x80000000) == 0) {
        switch (segment) {
            case UNK802EEC4C_0: result = isInside(address, size, 0x027FFE00, 0x027FFF60); break;
            case UNK802EEC4C_1: result = isInside(address, size, 0x02000000, 0x022C0000); break;
            case UNK802EEC4C_2:
                if (isInside(address, size, 0x02000000, 0x02300000)) {
                    result = TRUE;
                } else if (arg3) {
                    if (isInside(address, size, 0x02300000, 0x023FE800) && size <= 0x40000) {
                        result = TRUE;
                        if (arg4 != NULL) {
                            *arg4 = TRUE;
                        }
                    } else if (isInside(address, size, 0x037F8000, 0x0380F000)) {
                        result = TRUE;
                        if (arg4 != NULL) {
                            *arg4 = TRUE;
                        }
                    }
                }
                break;
        }
    }
    return result;
}

// TODO: creates the block-transfer information. A message holds 6 bytes besides the block. Returns the number of
// blocks, 0 when it fails.
u32 fn_802EEDC8(Unk802EEDC8 *blocks, const Unk802EEDC8Header *header, u32 messageSize) {
    Unk802EEC4C i;
    u32 blockCount;
    u32 blockSize;

    blockSize = messageSize - 6;
    blockCount = 0;
    for (i = UNK802EEC4C_0; i < UNK802EEC4C_COUNT; i = (Unk802EEC4C)(i + 1)) {
        const Unk802EEDC8Segment *segment = &header->mSegments[i];
        u32 size = LOAD_LE32(segment->mSize);
        u32 address = LOAD_LE32(segment->mAddress);
        if (!fn_802EEC4C(i, address, size, TRUE, NULL)) {
            blockCount = 0;
            break;
        }
        blocks->mFirstBlock[i] = blockCount;
        blockCount += (size + blockSize - 1) / blockSize;
    }
    if (blockCount >= 0x3000) {
        blockCount = 0;
    }
    blocks->mBlockCount = blockCount;
    blocks->mBlockSize = (u16)blockSize;
    fn_802F400C(header, &blocks->mHeader, sizeof(blocks->mHeader));
    return blockCount;
}

// TODO: finds the segment, the offset and the size of a block. Returns FALSE when there is no such block.
BOOL fn_802EEEC8(const Unk802EEDC8 *blocks, u32 block, Unk802EEEC8 *result) {
    BOOL isFound = FALSE;

    if (block < blocks->mBlockCount) {
        for (s32 i = UNK802EEC4C_COUNT; --i >= 0;) {
            s32 index = block - blocks->mFirstBlock[i];
            if (index >= 0) {
                result->mSegment = i;
                u32 size = LOAD_LE32(blocks->mHeader.mSegments[i].mSize);
                result->mOffset = index * blocks->mBlockSize;
                result->mSize = size - result->mOffset;
                if (result->mSize > blocks->mBlockSize) {
                    result->mSize = blocks->mBlockSize;
                }
                isFound = TRUE;
                break;
            }
        }
    }
    return isFound;
}

// TODO: sets a bit. Returns FALSE when it was already set or is out of range, TRUE when there are no bits.
BOOL fn_802EEF54(u32 *bits, u32 count, u32 index) {
    BOOL result = bits == (void *)NULL;

    if (!result && index < count) {
        u32 bit = 1 << (index % 32);
        result = (bits[index / 32] & bit) == 0;
        if (result) {
            bits[index / 32] |= bit;
        }
    }
    return result;
}

static inline Unk802EF9A0 *getNextTransfer(Unk802EF150 *parent, Unk802EF9A0 *transfer) {
    if (transfer != NULL && transfer->mNext != NULL) {
        return transfer->mNext;
    }
    return parent->mFirst;
}

// TODO: takes the next transfer of the list for _10. Returns FALSE when the list is empty.
BOOL fn_802EEFA0(Unk802EF150 *parent) {
    BOOL result = FALSE;

    if (parent->mFirst == NULL) {
        parent->_10 = NULL;
    } else {
        Unk802EF9A0 *transfer = getNextTransfer(parent, parent->_10);
        parent->_10 = transfer;
        parent->_16 = 0;
        parent->_17 = transfer->_36A;
        parent->_14 = 1;
        result = TRUE;
    }
    return result;
}

// TODO: changes the state of an entry and calls the callback with event 0.
void fn_802EF004(Unk802EF150 *parent, s32 index, s32 state) {
    Unk802EF004 *entry = &parent->mEntries[index];
    Unk802EF9A0 *transfer = entry->mTransfer;
    s32 bit = 1 << index;
    u16 mask = bit;

    switch (entry->mState) {
        case 1: parent->_368 &= ~mask; break;
        case 7:
            transfer->_5D4 &= ~mask;
            parent->_36A &= ~mask;
            break;
        case 6: parent->_36E &= ~mask; break;
    }
    entry->mState = state;
    switch (state) {
        case 1: parent->_368 |= mask; break;
        case 7:
            transfer->_5D4 |= mask;
            parent->_36A |= mask;
            transfer->mEntries |= bit;
            transfer->_4DA |= bit;
            transfer->_5D2 |= (u16)bit;
            break;
        case 4:
            transfer->_5D0 |= bit;
            transfer->mBlock = 0;
            break;
        case 6: parent->_36E |= mask; break;
    }
    if (parent->mCallback != NULL) {
        parent->mCallback(parent, 0, index);
    }
}

static inline void resetEntry(Unk802EF150 *parent, s32 index) {
    Unk802EF004 *entry = &parent->mEntries[index];

    fn_802EF004(parent, index, 0);
    entry->mTransfer = NULL;
    fn_802F4008(&entry->_8, 0, sizeof(entry->_8));
    fn_802F4008(entry->mReceivedParts, 0, sizeof(entry->mReceivedParts));
    entry->mReceivedPartCount = 0;
    entry->mBlock = 0;
}

static inline void lockParent(Unk802EF150 *parent) {
    BOOL enabled = OSDisableInterrupts();

    if (++parent->mLockCount == 1) {
        parent->mInterrupts = enabled;
    }
}

static inline void unlockParent(Unk802EF150 *parent) {
    if (--parent->mLockCount == 0) {
        OSRestoreInterrupts(parent->mInterrupts);
    }
}

// TODO: initializes the parent. The text goes to the first entry.
void fn_802EF150(Unk802EF150 *parent, Unk802EF150Callback callback, const u16 *text, u32 arg3, u32 messageSize) {
    parent->mCallback = callback;
    parent->mMessageSize = messageSize;
    parent->mFirst = NULL;
    parent->_10 = NULL;
    parent->_18 = NULL;
    parent->_1C = NULL;
    parent->_17 = 0;
    parent->_20 = 0;
    parent->_368 = 0;
    parent->_36A = 0;
    parent->_36C = 0;
    parent->_36E = 0;
    parent->_370 = 0;
    parent->_372 = 0;
    parent->mLockCount = 0;
    parent->mEntries[0]._8.mText.mLength =
        fn_802EEB88(parent->mEntries[0]._8.mText.mText, sizeof(parent->mEntries[0]._8.mText.mText), text);
    parent->mEntries[0]._8.mText._0_0 = arg3;
    for (s32 i = 1; i < (s32)ARRAY_LENGTH(parent->mEntries); i++) {
        resetEntry(parent, i);
    }
}

// TODO: puts an entry in state 1.
void fn_802EF76C(Unk802EF150 *parent, s32 index) {
    lockParent(parent);
    resetEntry(parent, index);
    parent->_20 |= 1 << index;
    fn_802EF004(parent, index, 1);
    unlockParent(parent);
}

static inline void removeFromTransfer(Unk802EF004 *entry, u32 bit) {
    Unk802EF9A0 *transfer = entry->mTransfer;

    if (transfer != NULL) {
        transfer->mEntries &= ~bit;
        transfer->_5D2 &= ~bit;
        transfer->_5D0 &= ~bit;
        transfer->_4DA |= bit;
    }
}

static inline void notifyEntry(Unk802EF150 *parent, s32 index) {
    const Unk802EF004 *entry = &parent->mEntries[index];

    if (entry->mState == 6 && parent->mCallback != NULL) {
        parent->mCallback(parent, 8, index);
    }
}

// TODO: puts an entry back in state 0.
void fn_802EF850(Unk802EF150 *parent, s32 index) {
    u32 bit = 1 << index;
    Unk802EF004 *entry = &parent->mEntries[index];

    lockParent(parent);
    parent->_36C &= ~bit;
    parent->_370 &= ~bit;
    fn_802F4008(&entry->_8.mText, 0, sizeof(entry->_8.mText));
    removeFromTransfer(entry, bit);
    notifyEntry(parent, index);
    resetEntry(parent, index);
    unlockParent(parent);
}

// TODO: writes the next message to send, and the set of entries that receive it.
void fn_802EF9A0(Unk802EF150 *parent, Unk802EF9A0Message *message) {
    u8 *data = message->mData;

    lockParent(parent);
    data[0] = 0;
    message->mSize = 1;
    message->mEntries = 0xFFFF;
    if (parent->_36E != 0) {
        data[0] = 5;
        message->mEntries = parent->_36E;
    } else if (parent->_368 != 0) {
        data[0] = 1;
        message->mEntries = parent->_368;
    } else if (parent->_370 != 0) {
        data[0] = 6;
        message->mEntries = parent->_370;
    } else if (parent->_36C != 0) {
        data[0] = 2;
        message->mEntries = parent->_36C;
    } else if (parent->_36A != 0) {
        Unk802EF9A0 *transfer;
        s32 i;
        u32 mask;

        transfer = parent->_18 != NULL ? parent->_18 : parent->mFirst;
        mask = 0;
        for (i = 1; i < (s32)ARRAY_LENGTH(parent->mEntries); i++) {
            const Unk802EF004 *entry = &parent->mEntries[i];
            if (parent->_36A & (1 << i)) {
                mask = 1 << entry->_8._1C;
                break;
            }
        }
        if (transfer != NULL) {
            do {
                transfer = transfer->mNext != NULL ? transfer->mNext : parent->mFirst;
            } while ((mask & (1 << transfer->_368_2)) == 0);
            parent->_18 = transfer;
            data[0] = 3;
            fn_802F400C(&transfer->mBlocks.mHeader, data + 1, sizeof(transfer->mBlocks.mHeader));
            message->mSize += sizeof(transfer->mBlocks.mHeader);
            message->mEntries = transfer->_5D4;
        }
    } else {
        Unk802EF9A0 *first = parent->_1C != NULL ? parent->_1C : parent->mFirst;
        Unk802EF9A0 *transfer = first;

        if (transfer != NULL) {
            do {
                transfer = transfer->mNext != NULL ? transfer->mNext : parent->mFirst;
            } while (transfer->_5D0 == 0 && transfer != first);
            if (transfer->_5D0 != 0) {
                Unk802EEEC8 block;

                parent->_1C = transfer;
                if (parent->_372 & (1 << transfer->_368_2)) {
                    s32 difference = transfer->mBlock - transfer->mLastBlock;
                    if (difference >= 0 && difference <= 2) {
                        transfer->mBlock++;
                        if (transfer->mBlock >= transfer->mBlocks.mBlockCount) {
                            transfer->mBlock = transfer->mLastBlock;
                        }
                    } else {
                        transfer->mBlock = transfer->mLastBlock;
                    }
                }
                u16 index = transfer->mBlock;
                if (fn_802EEEC8(&transfer->mBlocks, index, &block) && transfer->mRead(transfer, data + 5, &block)) {
                    data[0] = 4;
                    s32 number = transfer->_368_2;
                    data[1] = number;
                    data[2] = number >> 8;
                    data[3] = index;
                    data[4] = index >> 8;
                    message->mSize += block.mSize + 4;
                    message->mEntries = transfer->_5D0;
                }
            }
        }
    }
    message->mSize = (message->mSize + 1) & ~1;
    for (Unk802EF9A0 *transfer = parent->mFirst; transfer != NULL; transfer = transfer->mNext) {
        transfer->mLastBlock = 0;
    }
    parent->_372 = 0;
    unlockParent(parent);
}

// Puts an entry in a set, takes it out of _368 and calls the callback with event 1.
static inline void sendEvent1(Unk802EF150 *parent, s32 index, u16 *entries, s32 arg3) {
    Unk802F0418 argument;
    argument.mEntry = index;
    argument._4 = arg3;
    u32 bit = 1 << index;
    *entries |= bit;
    parent->_368 &= ~bit;
    if (parent->mCallback != NULL) {
        parent->mCallback(parent, 1, (u32)&argument);
    }
}

// TODO: handles a message from an entry.
void fn_802EFCD0(Unk802EF150 *parent, s32 index, const Unk802EF9A0Message *message) {
    Unk802EF004 *entry = &parent->mEntries[index];
    const u8 *data = message->mData;
    s32 state = entry->mState;

    lockParent(parent);
    switch (data[0]) {
        case 7:
            if (state == 1) {
                u32 part = data[1];
                if (fn_802EEF54(entry->mReceivedParts, 5, part)) {
                    u8 *dest = (u8 *)&entry->_8;
                    u32 offset = part * 6;
                    fn_802F400C(data + 2, dest + offset, 30 - offset < 6 ? 30 - offset : 6);
                    entry->mReceivedPartCount++;
                    if (entry->mReceivedPartCount >= 5) {
                        Unk802EF9A0 *transfer = parent->mFirst;
                        while (transfer != NULL &&
                               (fn_802EEB4C(transfer->_364, entry->_8._0, sizeof(transfer->_364)) != 0 ||
                                transfer->_368_2 != entry->_8._1C)) {
                            transfer = transfer->mNext;
                        }
                        entry->mTransfer = transfer;
                        entry->_8.mText._0_4 = index;
                        if (transfer == NULL) {
                            sendEvent1(parent, index, &parent->_36C, 5);
                        } else if (fn_802EE98C(transfer->mEntries) >= transfer->mMaxEntries) {
                            sendEvent1(parent, index, &parent->_370, 6);
                        } else {
                            fn_802EF004(parent, index, 2);
                        }
                    }
                }
            }
            break;
        case 8:
            if (state == 7) {
                fn_802EF004(parent, index, 3);
            }
            break;
        case 9:
            if (state == 4) {
                Unk802EF9A0 *transfer = entry->mTransfer;
                if (transfer != NULL) {
                    u16 block = LOAD_LE16(&data[1]);
                    entry->mBlock = LOAD_LE16(&data[3]);
                    if (transfer->mLastBlock < block) {
                        transfer->mLastBlock = block;
                    }
                    parent->_372 |= 1 << transfer->_368_2;
                    if (parent->mCallback != NULL) {
                        parent->mCallback(parent, 0, index);
                    }
                }
            }
            break;
        case 10:
            if (state == 4) {
                Unk802EF9A0 *transfer = entry->mTransfer;
                transfer->_5D0 &= ~(1 << index);
                entry->mBlock = transfer->mBlocks.mBlockCount;
                fn_802EF004(parent, index, 5);
            }
            break;
    }
    unlockParent(parent);
}

// TODO: moves an entry on from state 2, 3 or 5. arg2 is the choice. Returns FALSE when it does not apply.
BOOL fn_802F0418(Unk802EF150 *parent, s32 index, s32 arg2) {
    BOOL result = FALSE;

    lockParent(parent);
    switch (parent->mEntries[index].mState) {
        case 2:
            if (arg2 == 3) {
                fn_802EF004(parent, index, 7);
                result = TRUE;
            } else if (arg2 == 0) {
                sendEvent1(parent, index, &parent->_36C, 6);
                result = TRUE;
            }
            break;
        case 3:
            if (arg2 == 4) {
                fn_802EF004(parent, index, 4);
                result = TRUE;
            }
            break;
        case 5:
            if (arg2 == 6) {
                fn_802EF004(parent, index, 6);
                result = TRUE;
            }
            break;
    }
    unlockParent(parent);
    return result;
}

static inline s32 lockWirelessDriver() {
    s32 id;
    if (lbl_8063DEB4 >= 0) {
        return MP_RESULT_ALREADY_IN_USE;
    }
    id = NCDLockWirelessDriver();
    if (id < 0 && id != -2) {
        return MP_RESULT_ALREADY_IN_USE;
    }
    lbl_8063DEB4 = id;
    return 0;
}

static inline s32 unlockWirelessDriver() {
    s32 id = lbl_8063DEB4;
    if (id >= 0) {
        lbl_8063DEB4 = -1;
        if (NCDUnlockWirelessDriver(id) < 0) {
            return MP_RESULT_ALREADY_IN_USE;
        }
    }
    return 0;
}

// TODO: starts MP with a copy of the configuration.
s32 fn_802F0588(const Unk80424F60 *configuration) {
    BOOL enabled;
    s32 result;

    result = lockWirelessDriver();
    if (result < 0) {
        return result;
    }
    enabled = OSDisableInterrupts();
    if (lbl_806401F8 == TRUE) {
        OSRestoreInterrupts(enabled);
        unlockWirelessDriver();
        return MP_RESULT_ILLEGAL_STATE;
    }
    lbl_806401F8 = FALSE;
    OSRegisterVersion(lbl_8063DEB0);
    if ((result = fn_802F0858(configuration)) >= 0 && (result = fn_802F1DB8()) >= 0 && (result = fn_802F1488()) >= 0 &&
        (lbl_80643030->mConfiguration._0C != 1 || (result = fn_802F2404()) >= 0) && (result = fn_802F3158()) >= 0 &&
        (result = fn_802F3AB0()) >= 0 && (result = fn_802F3320()) >= 0) {
        lbl_806401F8 = TRUE;
    }
    OSRestoreInterrupts(enabled);
    if (result < 0) {
        fn_802F0760();
        return result;
    }
    if ((result = fn_802F14E4()) >= 0 && (result = fn_802F3428()) >= 0 && (result = fn_802F0C30()) >= 0 &&
        (lbl_80643030->mConfiguration._0C != 1 || (result = fn_802F254C()) >= 0)) {
        result = fn_802F31A4();
    }
    if (result < 0) {
        fn_802F0760();
        return result;
    }
    return 0;
}

static inline void freeWork() {
    if (lbl_80643030 != (void *)NULL) {
        void (*release)(void *) = lbl_80643030->mConfiguration.mFree;
        memset(lbl_80643030->mMessages, 0, sizeof(lbl_80643030->mMessages));
        memset(lbl_80643030, 0, sizeof(*lbl_80643030));
        release((u8 *)lbl_80643030 - ((u8 *)lbl_80643030)[-1]);
    }
    *(Unk802F0858 **)&lbl_80643030 = NULL;
}

// TODO: stops MP and frees its memory. Always returns 0.
s32 fn_802F0760() {
    BOOL enabled;

    fn_802F0D74();
    unlockWirelessDriver();
    fn_802F320C();
    fn_802F2760();
    fn_802F156C();
    enabled = OSDisableInterrupts();
    lbl_806401F8 = FALSE;
    fn_802F34EC();
    fn_802F3B2C();
    fn_802F3264();
    if (lbl_80643030 != (void *)NULL && lbl_80643030->mConfiguration._0C == 1) {
        fn_802F2808();
    }
    fn_802F1628();
    fn_802F1EA4();
    freeWork();
    OSRestoreInterrupts(enabled);
    return 0;
}

static inline BOOL isMem2(const void *address) {
    return SO_IS_MEM2(address);
}

// TODO: allocates the work and initializes it.
s32 fn_802F0858(const Unk80424F60 *configuration) {
    Unk802F13A0 *messages;
    OSMessageQueue *queue;
    Unk802F0858 *work;
    s32 i;
    u8 *block;

    if (configuration->mAllocate == NULL || configuration->mFree == NULL) {
        return MP_RESULT_ILLEGAL_PARAMETER;
    }
    block = (u8 *)configuration->mAllocate(sizeof(Unk802F0858) + 64);
    work = (Unk802F0858 *)(((u32)block + 32) & ~31);
    ((u8 *)work)[-1] = (u8 *)work - block; // for mFree
    if (lbl_8063DEB8 && work != NULL && !isMem2(work)) {
        configuration->mFree((u8 *)work - ((u8 *)work)[-1]);
        work = NULL;
    }
    if (work == NULL) {
        *(Unk802F0858 **)&lbl_80643030 = NULL;
        return MP_RESULT_NOT_ENOUGH_MEMORY;
    }
    *(Unk802F0858 **)&lbl_80643030 = work;
    memset(work, 0, sizeof(*work));
    memcpy(&work->mConfiguration, configuration, sizeof(work->mConfiguration));
    messages = work->mMessages;
    memset(messages, 0, sizeof(work->mMessages));
    queue = &work->mFreeMessageQueue;
    OSInitMessageQueue(queue, work->mFreeMessageSlots, ARRAY_LENGTH(work->mFreeMessageSlots));
    for (i = 0; i < (s32)ARRAY_LENGTH(work->mMessages); i++) {
        OSSendMessage(queue, &messages[i], 0);
    }
    return 0;
}

// TODO: takes an unused message, and waits for one with OS_MESSAGE_BLOCK.
s32 fn_802F09B0(Unk802F13A0 **message, s32 flags) {
    OSMessage free;

    if (flags == OS_MESSAGE_BLOCK) {
        OSReceiveMessage(&lbl_80643030->mFreeMessageQueue, &free, OS_MESSAGE_BLOCK);
    } else if (!OSReceiveMessage(&lbl_80643030->mFreeMessageQueue, &free, 0)) {
        *message = NULL;
        return MP_RESULT_BUSY;
    }
    *message = (Unk802F13A0 *)free;
    if (free == NULL) {
        return MP_RESULT_CLOSED;
    }
    return 0;
}

// TODO: puts a message back with the unused ones.
BOOL fn_802F0A44(Unk802F13A0 *message) {
    return OSSendMessage(&lbl_80643030->mFreeMessageQueue, message, 0);
}

// TODO: queues a message. With OS_MESSAGE_BLOCK, waits until the message is done.
s32 fn_802F0A58(OSMessageQueue *queue, Unk802F13A0 *message, s32 flags) {
    if (flags == OS_MESSAGE_BLOCK) {
        BOOL enabled;
        OSInitSemaphore(&message->mSemaphore, 0);
        enabled = OSDisableInterrupts();
        OSSendMessage(queue, message, OS_MESSAGE_BLOCK);
        OSWaitSemaphore(&message->mSemaphore);
        OSRestoreInterrupts(enabled);
    } else if (!OSSendMessage(queue, message, 0)) {
        return MP_RESULT_BUSY;
    }
    return 0;
}

// TODO: ends a message: signals its semaphore or calls its callback.
void fn_802F0AF0(s32 result, Unk802F13A0 *message) {
    message->mResult = result;
    if (message->mWait == TRUE) {
        OSSignalSemaphore(&message->mSemaphore);
    } else {
        message->mCallback(result, message);
    }
}

// TODO: compares two addresses. Returns TRUE when they are the same.
BOOL fn_802F0B14(const u8 *left, const u8 *right) {
    for (s32 i = 0; i < 6; i++) {
        if (left[i] != right[i]) {
            return FALSE;
        }
    }
    return TRUE;
}

// TODO: lowest 16 bits of the time.
u32 fn_802F0BAC() {
    return OSGetTime() & 0xFFFF;
}

// TODO: number of bits set.
u8 fn_802F0BD8(u32 value) {
    value = value - ((value >> 1) & 0x55555555);
    value = (value & 0x33333333) + ((value >> 2) & 0x33333333);
    value = value + (value >> 4);
    value &= 0x0F0F0F0F;
    value += value >> 8;
    value += value >> 16;
    return value;
}

static inline s32 readInformation() {
    s32 result = WD_GetInfo(&lbl_805790C0);
    if (result < 0) {
        return result;
    }
    memcpy(lbl_80643030->mAddress, lbl_805790C0.MAC, sizeof(lbl_80643030->mAddress));
    lbl_80643030->mChannels = lbl_805790C0.NTRallowedChannel;
    return 0;
}

// TODO: starts the wireless driver, with up to 30 seconds for it to be ready, and reads the address and the channels.
s32 fn_802F0C30() {
    s32 mode;
    s32 result;
    OSTime end;

    switch (lbl_80643030->mConfiguration._0C) {
        case 1:  mode = 1; break;
        default: return MP_RESULT_ILLEGAL_PARAMETER;
    }
    end = OSGetTime() + OSMillisecondsToTicks(MP_WAIT);
    while (TRUE) {
        result = WD_Startup(mode);
        if (result != -6) {
            break;
        }
        OSSleepMilliseconds(10);
        if (OSGetTime() > end) {
            return MP_RESULT_235;
        }
    }
    if (result < 0) {
        return result;
    }
    readInformation();
    result = fn_802F107C();
    if (result < 0) {
        WD_Cleanup();
        return result;
    }
    return 0;
}

static inline s32 setParameters() {
    s32 result;
    Unk802EDEEC *parameters = &lbl_80643030->_55E0;

    memset(parameters, 0, sizeof(*parameters));
    parameters->_AC = 4;
    parameters->_AE = lbl_80643030->mConfiguration._20;
    parameters->_B0 = lbl_80643030->mConfiguration._24;
    parameters->_B2 = 0;
    parameters->_138 = 0;
    parameters->_B1 = 0;
    parameters->_B4 = lbl_80643030->mConfiguration._18;
    result = fn_802EDEEC(parameters, 0x3007F00000000);
    if (result < 0) {
        return result;
    }
    return 0;
}

static inline s32 countStations() {
    u32 own = lbl_80643030->mStation;
    u32 i;
    s32 count = 0;
    for (i = 0; i < ARRAY_LENGTH(lbl_80643030->mAddresses); i++) {
        if (i != own && !fn_802F0B14(lbl_80643030->mAddresses[i], lbl_80643038)) {
            count++;
        }
    }
    return count;
}

static inline s32 stop() {
    OSTime end;
    s32 result = fn_802EDE50(0);

    if (result < 0) {
        return result;
    }
    end = OSGetTime() + OSMillisecondsToTicks(MP_WAIT);
    while (fn_802EDED8() == 1) {
        OSSleepMilliseconds(10);
        if (OSGetTime() > end) {
            return MP_RESULT_235;
        }
    }
    return 0;
}

// TODO: disconnects all the stations and stops the wireless driver.
void fn_802F0D74() {
    if (lbl_80643030 != (void *)NULL) {
        s32 delay;
        lbl_80643030->mConfiguration._24 = 0;
        setParameters();
        if (fn_802F1308(FALSE) == 0) {
            fn_802F3D40();
        }
        delay = countStations() * lbl_80643030->mConfiguration._20;
        if (delay < 600) {
            delay = 600;
        }
        if (delay > 4000) {
            delay = 4000;
        }
        fn_802F1C1C();
        OSSleepMilliseconds((u32)delay);
    }
    if (fn_802EDED8() == 1) {
        stop();
    }
    WD_Cleanup();
}

// TODO: calls fn_802EE180. Returns 0 or an error.
s32 fn_802F0F80(const void *data, u32 size, const Unk802EE180 *arg2) {
    s32 result = fn_802EE180(data, size, arg2);
    return result < 0 ? result : 0;
}

// TODO: receives a block. Returns its size or an error.
s32 fn_802F0FAC(void *buffer, u32 size) {
    s32 result = fn_802EE464(buffer, size);
    u32 received;

    if (result < 0) {
        return result;
    }
    received = result;
    return received;
}

// TODO: calls fn_802EDFC4 with the time of fn_802F3F18. Returns 0 or an error.
s32 fn_802F0FD4(const void *arg0) {
    s32 result = fn_802EDFC4(fn_802F3F18(), arg0);
    return result < 0 ? result : 0;
}

// TODO: calls fn_802EE064 with the time of fn_802F3F18. Returns 0 or an error.
s32 fn_802F1014() {
    s32 result = fn_802EE064(fn_802F3F18());
    return result < 0 ? result : 0;
}

// TODO: calls fn_802EE0EC with the address of a station. Returns MP_RESULT_ILLEGAL_PARAMETER for
// MP_RESULT_WD_ILLEGAL_PARAMETER.
s32 fn_802F1044(const u8 *address) {
    s32 result = fn_802EE0EC(address);
    return result == MP_RESULT_WD_ILLEGAL_PARAMETER ? MP_RESULT_ILLEGAL_PARAMETER : result;
}

// TODO: sets the parameters of the wireless driver, unless the channel of the configuration is not allowed, calls
// fn_802EDE50, waits until fn_802EDED8 no longer returns 0 and gives WPAD the channel that the driver uses.
s32 fn_802F107C() {
    s32 result;
    OSTime end;
    u8 *block;

    if (lbl_80643030->mChannels == 0 || (lbl_80643030->mConfiguration._18 != 0 &&
                                         (lbl_80643030->mChannels & (1 << lbl_80643030->mConfiguration._18)) == 0)) {
        return MP_RESULT_NOT_ALLOWED;
    }
    result = setParameters();
    if (result < 0) {
        return result;
    }
    result = fn_802F3D40();
    if (result < 0) {
        return result;
    }
    result = fn_802EDE50(1);
    if (result < 0) {
        return result;
    }
    end = OSGetTime() + OSMillisecondsToTicks(MP_WAIT);
    while (fn_802EDED8() == 0) {
        OSSleepMilliseconds(10);
        if (OSGetTime() > end) {
            return MP_RESULT_235;
        }
    }
    block = (u8 *)OSRoundDown32B(OSPhysicalToCached(OS_ADDR_WIFI_AFH_CHANNEL));
    DCInvalidateRange(block, 0x20);
    if (block[2] != 0) {
        fn_802A7AE0(block[2]);
    }
    return 0;
}

// TODO: sets the data that MP announces, up to 112 bytes.
s32 fn_802F1234(const u8 *arg0, u32 size) {
    BOOL enabled;
    if (!lbl_806401F8) {
        return MP_RESULT_ILLEGAL_STATE;
    }
    if (lbl_806401FC) {
        return MP_RESULT_FATAL_ERROR;
    }
    if (size > sizeof(lbl_80643030->mConfiguration.mData)) {
        return MP_RESULT_ILLEGAL_PARAMETER;
    }
    if (arg0 == (void *)NULL) {
        return MP_RESULT_ILLEGAL_PARAMETER;
    }
    enabled = OSDisableInterrupts();
    lbl_80643030->mConfiguration.mDataSize = size;
    memcpy(lbl_80643030->mConfiguration.mData, arg0, size);
    if (size < sizeof(lbl_80643030->mConfiguration.mData)) {
        memset(lbl_80643030->mConfiguration.mData + size, 0, sizeof(lbl_80643030->mConfiguration.mData) - size);
    }
    OSRestoreInterrupts(enabled);
    return 0;
}

// TODO: sets whether MP accepts new stations.
s32 fn_802F1308(BOOL arg0) {
    if (!lbl_806401F8) {
        return MP_RESULT_ILLEGAL_STATE;
    }
    if (lbl_806401FC) {
        return MP_RESULT_FATAL_ERROR;
    }
    lbl_80643030->mConfiguration._30 = arg0 ? TRUE : FALSE;
    return 0;
}

// TODO: sets _34 of the configuration.
s32 fn_802F1354(BOOL arg0) {
    if (!lbl_806401F8) {
        return MP_RESULT_ILLEGAL_STATE;
    }
    if (lbl_806401FC) {
        return MP_RESULT_FATAL_ERROR;
    }
    lbl_80643030->mConfiguration._34 = arg0 ? TRUE : FALSE;
    return 0;
}

// TODO: queues a message for a set of stations. *arg4 receives the stations that did not answer.
s32 fn_802F13A0(
    const u8 *data, u32 size, u32 stations, s32 flags, u32 *arg4, Unk802F13A0Callback callback, Unk802F13A0 *message) {
    s32 result;
    if (!lbl_806401F8) {
        return MP_RESULT_ILLEGAL_STATE;
    }
    if (lbl_806401FC) {
        return MP_RESULT_FATAL_ERROR;
    }
    message->mCallback = callback;
    message->mWait = FALSE;
    message->mData = data;
    message->mSize = size;
    message->mFlags = flags;
    message->mStations = stations;
    message->mRemaining = stations;
    message->_30 = arg4;
    if (flags & 8) {
        BOOL enabled = OSDisableInterrupts();
        u16 number = lbl_80643030->mSent[flags & 7]++;
        OSRestoreInterrupts(enabled);
        message->mNumber = number;
    } else {
        message->mNumber = 0;
    }
    message->mRemaining &= fn_802F1D98();
    result = fn_802F0A58(&lbl_80643030->mSendQueue, message, 0);
    if (result < 0) {
        return result;
    }
    return 0;
}

// TODO: initializes the queues of the messages to send.
s32 fn_802F1488() {
    OSInitMessageQueue(&lbl_80643030->mSendQueue, lbl_80643030->mSendSlots, ARRAY_LENGTH(lbl_80643030->mSendSlots));
    OSInitMessageQueue(&lbl_80643030->mResendQueue,
                       lbl_80643030->mResendSlots,
                       ARRAY_LENGTH(lbl_80643030->mResendSlots));
    OSInitMessageQueue(&lbl_80643030->mSentQueue, lbl_80643030->mSentSlots, ARRAY_LENGTH(lbl_80643030->mSentSlots));
    return 0;
}

static inline void emptyQueue(OSMessageQueue *queue) {
    OSMessage message;
    while (OSReceiveMessage(queue, &message, 0)) {}
}

// TODO: empties the queues of the messages to send.
s32 fn_802F14E4() {
    emptyQueue(&lbl_80643030->mSendQueue);
    emptyQueue(&lbl_80643030->mResendQueue);
    emptyQueue(&lbl_80643030->mSentQueue);
    return 0;
}

static inline void cancelMessages(OSMessageQueue *queue, OSMessage *message) {
    while (OSReceiveMessage(queue, message, 0)) {
        fn_802F3604(MP_RESULT_CLOSED, (Unk802F13A0 *)*message);
    }
}

// TODO: ends the messages that are still in the queues, with MP_RESULT_CLOSED.
void fn_802F156C() {
    if (lbl_80643030 != NULL) {
        OSMessage message;
        cancelMessages(&lbl_80643030->mSendQueue, &message);
        cancelMessages(&lbl_80643030->mResendQueue, &message);
        cancelMessages(&lbl_80643030->mSentQueue, &message);
    }
}

// TODO: clears the slots of the queues.
void fn_802F1628() {
    if (lbl_80643030 != NULL) {
        memset(lbl_80643030->mSendSlots, 0, sizeof(lbl_80643030->mSendSlots));
        memset(lbl_80643030->mResendSlots, 0, sizeof(lbl_80643030->mResendSlots));
        memset(lbl_80643030->mSentSlots, 0, sizeof(lbl_80643030->mSentSlots));
    }
}

static inline u16 swap16(u16 value) {
    return ((value >> 8) & 0xFF) | ((value << 8) & 0xFF00);
}

// last is twice the last number received, or 1 before the first one.
static inline BOOL isNewNumber(u16 last, u32 number) {
    if (last & 1) {
        return TRUE;
    }
    return (u16)(last - (number << 1)) >= 256;
}

// TODO: reads the messages that a station sent in one block and calls fn_802F361C for each one that is for this console
// and new. The first two bytes of the block come separately, in header.
void fn_802F1688(u32 station, u16 header, const u8 *data, s32 size) {
    s32 remaining;
    u16 word;
    BOOL first;
    const u8 *cursor;
    u32 own;
    u32 length;
    u32 port;
    u32 number;
    u32 stations;
    BOOL hasNumber;
    BOOL hasStations;
    const u8 *payload;
    u32 extra;
    u32 total;

    if (size != 0 && (size & 1) == 0) {
        remaining = size;
        cursor = data;
        word = header;
        own = 1 << lbl_80643030->mStation;
        first = TRUE;
        while (remaining > 0) {
            if (!first) {
                word = swap16(*(const u16 *)cursor);
                cursor += 2;
                remaining -= 2;
            } else {
                first = FALSE;
            }
            length = (word & 0xFF) << 1;
            if (length == 0) {
                length = 512;
            }
            port = (word >> 8) & 0xF;
            hasStations = (word >> 12) & 1;
            hasNumber = (word >> 11) & 1;
            extra = (hasStations ? 2 : 0) + (hasNumber ? 2 : 0);
            total = length;
            total += extra;
            if (total > remaining) {
                return;
            }
            payload = cursor;
            cursor += length;
            remaining -= length;
            if (hasNumber) {
                number = swap16(*(const u16 *)cursor);
                cursor += 2;
                remaining -= 2;
            } else {
                number = 0;
            }
            if (hasStations) {
                stations = swap16(*(const u16 *)cursor);
                cursor += 2;
                remaining -= 2;
            } else {
                stations = 0xFFFF;
            }
            if (stations & own) {
                if (hasNumber) {
                    if (!isNewNumber(lbl_80643030->mReceived[port & 7][station], number)) {
                        continue;
                    }
                    lbl_80643030->mReceived[port & 7][station] = number << 1;
                }
                fn_802F361C(port, station, (void *)payload, length, number);
            }
        }
    }
}

static inline void requeue(OSMessageQueue *queue, Unk802F13A0 *message) {
    message->mRemaining &= fn_802F1D98();
    if (message->mRemaining != 0) {
        OSSendMessage(queue, message, 0);
    } else {
        fn_802F3604(0, message);
    }
}

// TODO: handles the sent messages when the set of stations that answered is known: ends them or queues them again.
void fn_802F1820(u32 stations) {
    OSMessage received;
    u32 missing = fn_802F1D98() & ~stations;
    OSMessageQueue *resend = &lbl_80643030->mResendQueue;
    OSMessageQueue *sent = &lbl_80643030->mSentQueue;

    while (OSReceiveMessage(sent, &received, 0) == TRUE) {
        u32 remaining;
        Unk802F13A0 *message;

        remaining = missing & ((Unk802F13A0 *)received)->mRemaining;
        ((Unk802F13A0 *)received)->mRemaining = remaining;
        message = (Unk802F13A0 *)received;
        if ((message->mFlags & 8) && remaining != 0) {
            requeue(resend, message);
        } else {
            fn_802F3604(0, message);
        }
    }
}

static inline BOOL receiveAny(OSMessageQueue *first, OSMessageQueue *second, OSMessage *message) {
    BOOL found = OSReceiveMessage(first, message, 0);

    if (!found) {
        found = OSReceiveMessage(second, message, 0);
    }
    return found;
}

// TODO: writes the next message of the queues, or an empty one, to a buffer. Returns its size or an error.
s32 fn_802F18FC(u8 *buffer, u32 size, u32 stations, BOOL last) {
    OSMessage received;
    Unk802F13A0 *message;
    BOOL found;
    const void *data;
    u32 dataSize;
    u32 destinations;
    u32 flags;
    u32 number;
    BOOL hasStations;
    u32 total;
    u8 length;
    BOOL hasNumber;
    u16 header;
    u32 index;

    found = receiveAny(&lbl_80643030->mResendQueue, &lbl_80643030->mSendQueue, &received);
    if (found) {
        message = (Unk802F13A0 *)received;
        if (message->mRemaining == 0) {
            fn_802F3604(0, message);
            found = FALSE;
        } else if ((message->mRemaining & ~stations) == 0) {
            data = message->mData;
            dataSize = message->mSize;
            flags = message->mFlags;
            destinations = message->mStations;
            number = message->mNumber;
            hasStations = (destinations & 0xFFFE) != 0xFFFE;
            OSSendMessage(&lbl_80643030->mSentQueue, message, 0);
        } else {
            found = FALSE;
            requeue(&lbl_80643030->mResendQueue, message);
        }
    }
    if (!found) {
        data = NULL;
        destinations = 0xFFFF;
        dataSize = 0;
        flags = 0;
        number = 0;
        hasStations = FALSE;
    }
    hasNumber = (flags & 8) != 0;
    total = 2 + dataSize + (hasNumber ? 2 : 0) + (hasStations ? 2 : 0);
    if (total > size) {
        return MP_RESULT_ILLEGAL_PARAMETER;
    }
    length = (dataSize + 1) >> 1;
    header = swap16((hasStations ? 0x1000 : 0) | ((flags << 8) & 0xF00) | length);
    *(u16 *)buffer = swap16(header);
    if (data != NULL) {
        memcpy(buffer + 2, data, dataSize);
    }
    index = length + 1;
    if (hasNumber) {
        ((u16 *)buffer)[index] = swap16(number);
        index++;
    }
    if (hasStations) {
        ((u16 *)buffer)[index] = swap16(destinations);
    }
    if (last) {
        *(u16 *)buffer |= 0x8000;
    }
    return total;
}

// TODO: ends the next messages without sending them, up to a number of them.
void fn_802F1B0C(s32 count) {
    OSMessage message;
    u32 stations = fn_802F1D98();

    while (receiveAny(&lbl_80643030->mResendQueue, &lbl_80643030->mSendQueue, &message)) {
        ((Unk802F13A0 *)message)->mRemaining &= stations;
        fn_802F3604(0, (Unk802F13A0 *)message);
        if (--count <= 0) {
            break;
        }
    }
}

static inline u32 getStations() {
    if (lbl_806401F8) {
        return lbl_80643030->mStations;
    }
    return 0;
}

// TODO: disconnects a station.
s32 fn_802F1BB8(u32 station) {
    u32 stations;

    if (!lbl_806401F8) {
        return MP_RESULT_ILLEGAL_STATE;
    }
    if (lbl_806401FC) {
        return MP_RESULT_FATAL_ERROR;
    }
    stations = getStations();
    if ((stations & (1 << station)) == 0) {
        return MP_RESULT_ILLEGAL_PARAMETER;
    }
    return fn_802F1F30(station, FALSE, FALSE);
}

// TODO: disconnects all the stations.
s32 fn_802F1C1C() {
    u32 i;
    u32 own;
    s32 result;

    if (!lbl_806401F8) {
        return MP_RESULT_ILLEGAL_STATE;
    }
    if (lbl_806401FC) {
        return MP_RESULT_FATAL_ERROR;
    }
    own = lbl_80643030->mStation;
    for (i = 0; i < ARRAY_LENGTH(lbl_80643030->mAddresses); i++) {
        if (i != own && !fn_802F0B14(lbl_80643030->mAddresses[i], lbl_80643038)) {
            result = fn_802F1F30(i, FALSE, FALSE);
            if (result < 0) {
                return result;
            }
        }
    }
    return 0;
}

// TODO: lowest level of the connected stations, from 0 to 3.
s32 fn_802F1CD4() {
    u32 stations;
    u32 i;
    s32 lowest;
    s32 level;

    if (!lbl_806401F8) {
        return MP_RESULT_ILLEGAL_STATE;
    }
    if (lbl_806401FC) {
        return MP_RESULT_FATAL_ERROR;
    }
    stations = lbl_80643030->mStations;
    if (stations == 0) {
        return 0;
    }
    lowest = 4;
    for (i = 0; i < MP_STATIONS; i++) {
        if (stations & (1 << i)) {
            level = fn_802F232C(i);
            if (level < lowest) {
                lowest = level;
            }
        }
    }
    if (lowest == 4) {
        lowest = 0;
    }
    return lowest;
}

// TODO: set of the connected stations, 0 when MP is not running.
u32 fn_802F1D98() {
    return getStations();
}

// TODO: initializes the list of stations. This console is the first one.
s32 fn_802F1DB8() {
    lbl_80643030->mStations = 0;
    memset(lbl_80643030->mAddresses, 0, sizeof(lbl_80643030->mAddresses));
    memset(lbl_80643030->mReasons, 0, sizeof(lbl_80643030->mReasons));
    memset(lbl_80643030->mLevels, 0, sizeof(lbl_80643030->mLevels));
    memset(lbl_80643030->mLevelIndices, 0, sizeof(lbl_80643030->mLevelIndices));
    memset(lbl_80643030->mLastTicks, 0, sizeof(lbl_80643030->mLastTicks));
    switch (lbl_80643030->mConfiguration._0C) {
        case 1: {
            BOOL enabled = OSDisableInterrupts();
            lbl_80643030->mStation = 0;
            memcpy(lbl_80643030->mAddresses[0], lbl_80643030->mAddress, sizeof(lbl_80643030->mAddress));
            lbl_80643030->mReasons[0] = 0;
            OSRestoreInterrupts(enabled);
            break;
        }
        default: return MP_RESULT_ILLEGAL_PARAMETER;
    }
    return 0;
}

// TODO: clears the list of stations.
void fn_802F1EA4() {
    if (lbl_80643030 != NULL) {
        lbl_80643030->mStation = 0;
        lbl_80643030->mStations = 0;
        memset(lbl_80643030->mAddresses, 0, sizeof(lbl_80643030->mAddresses));
        memset(lbl_80643030->mReasons, 0, sizeof(lbl_80643030->mReasons));
        memset(lbl_80643030->mLevels, 0, sizeof(lbl_80643030->mLevels));
        memset(lbl_80643030->mLevelIndices, 0, sizeof(lbl_80643030->mLevelIndices));
        memset(lbl_80643030->mLastTicks, 0, sizeof(lbl_80643030->mLastTicks));
    }
}

// TODO: disconnects a station. arg1 chooses the reason. With arg2, the station leaves the list at once.
s32 fn_802F1F30(u32 station, BOOL arg1, BOOL arg2) {
    u8 address[6];
    u32 result;
    u16 reason;
    BOOL enabled;

    if (station >= MP_STATIONS) {
        return MP_RESULT_ILLEGAL_PARAMETER;
    }
    reason = arg1 ? 0x8001 : 0xF002;
    enabled = OSDisableInterrupts();
    memcpy(address, lbl_80643030->mAddresses[station], sizeof(address));
    lbl_80643030->mReasons[station] = reason;
    OSRestoreInterrupts(enabled);
    if (fn_802F0B14(lbl_80643030->mAddresses[station], lbl_80643038)) {
        return MP_RESULT_ILLEGAL_PARAMETER;
    }
    result = fn_802F1044(address);
    if (result == MP_RESULT_ILLEGAL_PARAMETER) {
        arg2 = TRUE;
    }
    if (arg2) {
        fn_802F2158(station, reason, address);
    }
    return result;
}

static inline s32 addStation(u32 station, const u8 *address, const u8 *arg2, u32 arg3) {
    BOOL enabled;
    BOOL accepted = FALSE;
    if (station >= MP_STATIONS) {
        return MP_RESULT_ILLEGAL_PARAMETER;
    }
    if (lbl_80643030->mConfiguration._30) {
        accepted = TRUE;
    }
    enabled = OSDisableInterrupts();
    memcpy(lbl_80643030->mAddresses[station], address, 6);
    lbl_80643030->mReasons[station] = 0;
    memset(lbl_80643030->mLevels[station], 0, sizeof(lbl_80643030->mLevels[station]));
    lbl_80643030->mLevelIndices[station] = 0;
    lbl_80643030->mLastTicks[station] = OSGetTick();
    if (accepted) {
        lbl_80643030->mStations |= 1 << station;
    } else {
        lbl_80643030->mStations &= ~(1 << station);
    }
    fn_802F35CC(station);
    OSRestoreInterrupts(enabled);
    if (!accepted) {
        fn_802F1044(address);
    } else {
        fn_802F36FC(station, address, arg2, arg3);
    }
    return 0;
}

// TODO: adds a station to the list, or disconnects it when MP does not accept new stations.
void fn_802F2018(u32 station, const u8 *address, const u8 *arg2, u32 arg3) {
    addStation(station, address, arg2, arg3);
}

// TODO: forgets a station and calls fn_802F37DC if it was connected.
void fn_802F2158(u32 station, u32 reason, const u8 *address) {
    if (station >= MP_STATIONS) {
        return;
    }
    bool connected;
    BOOL enabled = OSDisableInterrupts();
    fn_802F35CC(station);
    connected = ((1 << station) & lbl_80643030->mStations) != 0;
    if (connected && fn_802F0B14(lbl_80643030->mAddresses[station], address) && lbl_80643030->mReasons[station] != 0) {
        reason = lbl_80643030->mReasons[station];
    }
    memset(lbl_80643030->mAddresses[station], 0, sizeof(lbl_80643030->mAddresses[station]));
    lbl_80643030->mReasons[station] = 0;
    lbl_80643030->mStations &= ~(1 << station);
    memset(lbl_80643030->mLevels[station], 0, sizeof(lbl_80643030->mLevels[station]));
    lbl_80643030->mLevelIndices[station] = 0;
    lbl_80643030->mLastTicks[station] = 0;
    OSRestoreInterrupts(enabled);
    if (connected) {
        fn_802F37DC(station, reason, address);
    }
}

// TODO: keeps a level of a station.
void fn_802F2280(u32 station, s32 level) {
    u32 index = lbl_80643030->mLevelIndices[station];
    lbl_80643030->mLevels[station][index++] = level;
    if (index >= ARRAY_LENGTH(lbl_80643030->mLevels[station])) {
        index = 0;
    }
    lbl_80643030->mLevelIndices[station] = index;
}

// TODO: keeps the time of the last data of a station.
void fn_802F22BC(u32 station) {
    lbl_80643030->mLastTicks[station] = OSGetTick();
}

// TODO: returns TRUE when the last data of a station is older than the time.
BOOL fn_802F22F8(u32 station, u32 tick) {
    return (s32)(lbl_80643030->mLastTicks[station] - tick) < 0;
}

// TODO: disconnects a station with the reason 0x8001.
s32 fn_802F2314(u32 station) {
    return fn_802F1F30(station, TRUE, FALSE);
}

// TODO: disconnects a station with the reason 0x8001, and the station leaves the list at once.
s32 fn_802F2320(u32 station) {
    return fn_802F1F30(station, TRUE, TRUE);
}

// TODO: level of a station, from 0 to 3: mean of its last 16 values.
s32 fn_802F232C(u32 station) {
    if (station >= MP_STATIONS) {
        return MP_RESULT_ILLEGAL_PARAMETER;
    }
    s32 sum = 0;
    for (u32 i = 0; i < ARRAY_LENGTH(lbl_80643030->mLevels[station]); i++) {
        sum += lbl_80643030->mLevels[station][i];
    }
    sum /= (s32)ARRAY_LENGTH(lbl_80643030->mLevels[station]);
    if (sum >= 189) {
        return 3;
    }
    if (sum >= 180) {
        return 2;
    }
    return sum >= 176;
}

static inline void setUpBlocks(OSMessageQueue *queue, OSMessage *slots, Unk802F28AC *blocks) {
    s32 i;

    memset(slots, 0, sizeof(lbl_80643030->mBlockSlots));
    OSInitMessageQueue(queue, slots, ARRAY_LENGTH(lbl_80643030->mBlockSlots));
    memset(blocks, 0, sizeof(lbl_80643030->mBlocks));
    for (i = 0; i < (s32)ARRAY_LENGTH(lbl_80643030->mBlocks); i++) {
        OSSendMessage(queue, &blocks[i], 0);
    }
}

// TODO: initializes the queues, the alarms and the threads that send and receive.
s32 fn_802F2404() {
    lbl_80643030->_6DE0 = 0;
    OSCreateAlarm(&lbl_80643030->mPauseAlarm);
    OSCreateAlarm(&lbl_80643030->mPeriodAlarm);
    OSCreateAlarm(&lbl_80643030->mCheckAlarm);
    OSInitSemaphore(&lbl_80643030->mPeriodSemaphore, 0);
    OSInitSemaphore(&lbl_80643030->mPauseSemaphore, 0);
    OSInitMessageQueue(&lbl_80643030->mPeriodQueue,
                       lbl_80643030->mPeriodSlots,
                       ARRAY_LENGTH(lbl_80643030->mPeriodSlots));
    OSInitMessageQueue(&lbl_80643030->mReceivedQueue,
                       lbl_80643030->mReceivedSlots,
                       ARRAY_LENGTH(lbl_80643030->mReceivedSlots));
    OSInitMessageQueue(&lbl_80643030->mCheckQueue, lbl_80643030->mCheckSlots, ARRAY_LENGTH(lbl_80643030->mCheckSlots));
    setUpBlocks(&lbl_80643030->mBlockQueue, lbl_80643030->mBlockSlots, lbl_80643030->mBlocks);
    memset(lbl_80643030->mReceiveStack, 0, sizeof(lbl_80643030->mReceiveStack));
    memset(&lbl_80643030->mReceiveThread, 0, sizeof(lbl_80643030->mReceiveThread));
    memset(lbl_80643030->mSendStack, 0, sizeof(lbl_80643030->mSendStack));
    memset(&lbl_80643030->mSendThread, 0, sizeof(lbl_80643030->mSendThread));
    return 0;
}

// TODO: starts the threads that send and receive, and the alarms.
s32 fn_802F254C() {
    if (!OSCreateThread(&lbl_80643030->mReceiveThread,
                        fn_802F28AC,
                        NULL,
                        lbl_80643030->mReceiveStack + sizeof(lbl_80643030->mReceiveStack),
                        sizeof(lbl_80643030->mReceiveStack),
                        lbl_80643030->mConfiguration.mPriority + 1,
                        0)) {
        return MP_RESULT_NOT_ENOUGH_RESOURCE;
    }
    OSResumeThread(&lbl_80643030->mReceiveThread);
    setUpBlocks(&lbl_80643030->mBlockQueue, lbl_80643030->mBlockSlots, lbl_80643030->mBlocks);
    emptyQueue(&lbl_80643030->mReceivedQueue);
    if (!OSCreateThread(&lbl_80643030->mSendThread,
                        fn_802F2958,
                        NULL,
                        lbl_80643030->mSendStack + sizeof(lbl_80643030->mSendStack),
                        sizeof(lbl_80643030->mSendStack),
                        lbl_80643030->mConfiguration.mPriority,
                        0)) {
        return MP_RESULT_NOT_ENOUGH_RESOURCE;
    }
    OSResumeThread(&lbl_80643030->mSendThread);
    lbl_80643030->mNextPeriod = OSGetTime() + OSMicrosecondsToTicks(MP_PERIOD);
    OSSetPeriodicAlarm(&lbl_80643030->mPeriodAlarm, OSGetTime(), OSMicrosecondsToTicks(MP_PERIOD), fn_802F30B4);
    OSSetPeriodicAlarm(&lbl_80643030->mCheckAlarm, OSGetTime(), OSMicrosecondsToTicks(1000000), fn_802F3144);
    return 0;
}

// TODO: waits for the end of the two threads and cancels the alarms.
void fn_802F2760() {
    if (lbl_80643030 != NULL) {
        if (lbl_80643030->mSendThread.state != 0) {
            OSJoinThread(&lbl_80643030->mSendThread, NULL);
        }
        memset(&lbl_80643030->mSendThread, 0, sizeof(lbl_80643030->mSendThread));
        if (lbl_80643030->mReceiveThread.state != 0) {
            OSJoinThread(&lbl_80643030->mReceiveThread, NULL);
        }
        memset(&lbl_80643030->mReceiveThread, 0, sizeof(lbl_80643030->mReceiveThread));
        OSCancelAlarm(&lbl_80643030->mCheckAlarm);
        OSCancelAlarm(&lbl_80643030->mPeriodAlarm);
        OSCancelAlarm(&lbl_80643030->mPauseAlarm);
    }
}

// TODO: clears the slots of two queues.
void fn_802F2808() {
    if (lbl_80643030 != NULL) {
        memset(lbl_80643030->mReceivedSlots, 0, sizeof(lbl_80643030->mReceivedSlots));
        memset(lbl_80643030->mCheckSlots, 0, sizeof(lbl_80643030->mCheckSlots));
    }
}

// TODO: queues an empty block for the thread that sends.
void fn_802F2858() {
    OSMessage message;
    OSReceiveMessage(&lbl_80643030->mBlockQueue, &message, OS_MESSAGE_BLOCK);
    Unk802F28AC *block = (Unk802F28AC *)message;
    block->mData = NULL;
    block->mSize = 0;
    OSSendMessage(&lbl_80643030->mReceivedQueue, block, OS_MESSAGE_BLOCK);
}

// TODO: thread that receives the blocks and queues them for the thread that sends.
void *fn_802F28AC(void *arg) {
    OSMessageQueue *blocks;
    OSMessageQueue *received;
    Unk802F0858 *work = lbl_80643030;
    Unk802F2DFC *buffer;
    s32 size;
    OSMessage message;
    Unk802F28AC *block;

    if (work == NULL) {
        return NULL;
    }
    buffer = (Unk802F2DFC *)work->mReceiveBuffer;
    blocks = &work->mBlockQueue;
    received = &work->mReceivedQueue;
    while (TRUE) {
        size = fn_802F0FAC(buffer, sizeof(work->mReceiveBuffer));
        if (size == MP_RESULT_WD_CLOSED) {
            OSSendMessage(&work->mReceivedQueue, NULL, OS_MESSAGE_BLOCK);
            break;
        }
        OSReceiveMessage(blocks, &message, OS_MESSAGE_BLOCK);
        block = (Unk802F28AC *)message;
        block->mData = buffer;
        block->mSize = size;
        OSSendMessage(received, block, OS_MESSAGE_BLOCK);
    }
    return NULL;
}

static inline BOOL hasNoStations() {
    return lbl_80643030->mStations == 0;
}

static inline void pauseOneMillisecond() {
    OSSetAlarm(&lbl_80643030->mPauseAlarm, OSMicrosecondsToTicks(1000), fn_802F3078);
    OSWaitSemaphore(&lbl_80643030->mPauseSemaphore);
}

// TODO Does not match yet: thread that sends the blocks to the stations and waits for their answers. The game has a
// conditional branch over a jump where the compiler makes one branch, at the continue, the goto and the two breaks.
void *fn_802F2958(void *arg) {
    u32 stations = 0;
    BOOL last;
    Unk802F28AC *block;
    Unk802F2DFC *data;
    s32 size;
    u16 asked;
    u32 answered;
    s32 count;
    s32 result;

    while (TRUE) {
        OSMessage message;

        while (hasNoStations()) {
            if (OSReceiveMessage(&lbl_80643030->mReceivedQueue, &message, 0) && message == (void *)NULL) {
                goto end;
            }
            fn_802F1B0C(32);
            pauseOneMillisecond();
            OSWaitSemaphore(&lbl_80643030->mPeriodSemaphore);
        }
        if (OSReceiveMessage(&lbl_80643030->mCheckQueue, &message, 0)) {
            fn_802F2CA0();
            if (lbl_80643030->mConfiguration._38 == 0) {
                fn_802F1014();
            }
        }
        if (OSReceiveMessage(&lbl_80643030->mPeriodQueue, &message, 0)) {
            if (lbl_80643030->mConfiguration._38 != 0) {
                fn_802F1014();
            }
            count = lbl_80643030->mConfiguration._38;
            if (count <= 0 || count > 6) {
                count = 6;
            }
            lbl_80643030->_6DE0 = count;
            stations = (u16)lbl_80643030->mStations;
        }
        if (lbl_80643030->_6DE0 <= 1) {
            last = TRUE;
        } else {
            last = FALSE;
        }
        result = fn_802F18FC(lbl_80643030->mSendBuffer, sizeof(lbl_80643030->mSendBuffer), stations, last);
        if (result < 0) {
            continue;
        }
        size = result;
        memset(&lbl_80643030->_5540, 0, sizeof(lbl_80643030->_5540));
        lbl_80643030->_5540._0 = 0;
        lbl_80643030->_5540._2 = 0;
        lbl_80643030->_5540._4 = 0;
        lbl_80643030->_5540._6 = lbl_80643030->mConfiguration._2C + 4;
        lbl_80643030->_5540.mStations = stations;
        if (last) {
            lbl_80643030->_5540._A = fn_802F2FA8(size, lbl_80643030->_5540._6, lbl_80643030->_5540.mStations);
        } else {
            lbl_80643030->_5540._A = 0;
        }
        lbl_80643030->_5540._C = 0;
        asked = lbl_80643030->_5540.mStations;
        if (fn_802F0F80(lbl_80643030->mSendBuffer, size, &lbl_80643030->_5540) == 0) {
            OSMessage received;

            OSReceiveMessage(&lbl_80643030->mReceivedQueue, &received, OS_MESSAGE_BLOCK);
            block = (Unk802F28AC *)received;
            if (block == (void *)NULL) {
                break;
            }
            data = block->mData;
            size = block->mSize;
            memset(block, 0, sizeof(*block));
            OSSendMessage(&lbl_80643030->mBlockQueue, block, OS_MESSAGE_BLOCK);
            answered = fn_802F2DFC(data, size, asked);
        } else {
            OSMessage received;

            if (OSReceiveMessage(&lbl_80643030->mReceivedQueue, &received, 0) == TRUE && received == (void *)NULL) {
                break;
            }
            answered = 0;
        }
        if ((asked & 0xFFFE) == answered) { // without station 0
            BOOL enabled = OSDisableInterrupts();
            lbl_80643030->_6DE0--;
            OSRestoreInterrupts(enabled);
        } else if (last) {
            stations &= ~answered;
        }
        pauseOneMillisecond();
        if (lbl_80643030->_6DE0 <= 0) {
            OSWaitSemaphore(&lbl_80643030->mPeriodSemaphore);
        }
    }
end:
    return NULL;
}

// TODO: disconnects the stations that sent nothing for the time of the configuration.
void fn_802F2CA0() {
    OSTick veryLateTick;
    u32 timeout = lbl_80643030->mConfiguration.mTimeout;

    if (timeout != 0) {
        u32 i;
        u32 late;
        u32 veryLate;
        u32 stations;
        OSTick lateTick;
        BOOL enabled;

        veryLateTick = OSGetTick() - OSMillisecondsToTicks(timeout * 2);
        lateTick = OSGetTick() - OSMillisecondsToTicks(timeout);
        late = 0;
        veryLate = 0;
        enabled = OSDisableInterrupts();
        stations = fn_802F1D98();
        for (i = 1; i < MP_STATIONS; i++) {
            if ((stations & (1 << i)) && fn_802F22F8(i, lateTick)) {
                if (lbl_80643030->mReasons[i] == 0) {
                    late |= 1 << i;
                } else if (fn_802F22F8(i, veryLateTick)) {
                    veryLate |= 1 << i;
                }
            }
        }
        OSRestoreInterrupts(enabled);
        for (i = 1; i < MP_STATIONS; i++) {
            if (late & (1 << i)) {
                fn_802F2314(i);
            } else if (veryLate & (1 << i)) {
                fn_802F2320(i);
            }
        }
    }
}

// TODO: reads a received block, with the data of up to 15 stations. Returns the set of stations that sent something.
u32 fn_802F2DFC(const Unk802F2DFC *data, u32 size, u16 stations) {
    const Unk802F2DFCEntry *entries[MP_STATIONS - 1] = {NULL};
    u32 result = 0;
    s32 i;
    const Unk802F2DFCEntry *entry;

    if (data != NULL) {
        if (size != (u16)(data->mCount * data->mEntrySize + 10)) {
            return 0;
        }
        fn_802F3DB8(data->_2);
        entry = (const Unk802F2DFCEntry *)data->mEntries;
        for (i = 0; i < data->mCount; i++) {
            u16 station = entry->mStation;
            if (station != 0) {
                if (station == 0 || station >= MP_STATIONS) {
                    break;
                }
                if (entry->mSize != 0xFFFF && entry->mSize != 0) {
                    entries[station - 1] = entry;
                    result |= 1 << station;
                }
            }
            entry = (const Unk802F2DFCEntry *)((const u8 *)entry + data->mEntrySize);
        }
    }
    for (i = 0; i < MP_STATIONS - 1; i++) {
        u8 station = i + 1;
        const Unk802F2DFCEntry *received = entries[i];
        if (received != NULL) {
            fn_802F1688(station, swap16(received->mHeader), received->mData, received->mSize - 2);
            fn_802F2280(station, entries[i]->_2 & 0xFF);
            fn_802F22BC(station);
        } else if (stations & (1 << station)) {
            fn_802F2280(station, 175);
        }
    }
    fn_802F1820(result);
    return result;
}

static inline u32 getDuration(s32 size, u16 arg1, u16 stations) {
    u32 perStation;
    u32 count;
    u32 duration;

    perStation = (arg1 & 0x8000) ? arg1 & 0x7FFF : (arg1 + 28) * 4 + 102;
    count = fn_802F0BD8(stations);
    duration = (size + 34) * 4 + 96;
    duration += perStation * count + 904;
    return duration;
}

// TODO: time left before the next period, less 200 microseconds, in units of 10 microseconds, or 0 when a block does
// not fit in it.
u16 fn_802F2FA8(s32 size, u16 arg1, u16 stations) {
    u32 duration = getDuration(size, arg1, stations);
    s32 remaining = OSTicksToMicroseconds((u32)lbl_80643030->mNextPeriod - (u32)OSGetTime()) / 10 - 20;

    if (remaining < 0) {
        remaining = 0;
    }
    if (remaining * 10 < duration) {
        remaining = 0;
    }
    return remaining;
}

// TODO: handler of mPauseAlarm, which ends a pause of 1 millisecond in fn_802F2958.
void fn_802F3078(OSAlarm *alarm, OSContext *context) {
    OSTryWaitSemaphore(&lbl_80643030->mPauseSemaphore);
    OSSignalSemaphore(&lbl_80643030->mPauseSemaphore);
}

// TODO: handler of mPeriodAlarm.
void fn_802F30B4(OSAlarm *alarm, OSContext *context) {
    lbl_80643030->mNextPeriod = OSGetTime() + OSMicrosecondsToTicks(MP_PERIOD);
    OSTryWaitSemaphore(&lbl_80643030->mPeriodSemaphore);
    OSSignalSemaphore(&lbl_80643030->mPeriodSemaphore);
    OSSendMessage(&lbl_80643030->mPeriodQueue, NULL, 0);
}

// TODO: handler of mCheckAlarm.
void fn_802F3144(OSAlarm *alarm, OSContext *context) {
    OSSendMessage(&lbl_80643030->mCheckQueue, NULL, 0);
}

// TODO: clears the thread of the notifications.
s32 fn_802F3158() {
    memset(lbl_80643030->mNotificationStack, 0, sizeof(lbl_80643030->mNotificationStack));
    memset(&lbl_80643030->mNotificationThread, 0, sizeof(lbl_80643030->mNotificationThread));
    return 0;
}

// TODO: starts the thread of the notifications.
s32 fn_802F31A4() {
    if (!OSCreateThread(&lbl_80643030->mNotificationThread,
                        fn_802F3268,
                        NULL,
                        lbl_80643030->mNotificationStack + sizeof(lbl_80643030->mNotificationStack),
                        sizeof(lbl_80643030->mNotificationStack),
                        lbl_80643030->mConfiguration.mPriority + 2,
                        0)) {
        return MP_RESULT_NOT_ENOUGH_RESOURCE;
    }
    OSResumeThread(&lbl_80643030->mNotificationThread);
    return 0;
}

// TODO: waits for the end of the thread of the notifications.
void fn_802F320C() {
    if (lbl_80643030 != NULL) {
        if (lbl_80643030->mNotificationThread.state != 0) {
            OSJoinThread(&lbl_80643030->mNotificationThread, NULL);
        }
        memset(&lbl_80643030->mNotificationThread, 0, sizeof(lbl_80643030->mNotificationThread));
    }
}

void fn_802F3264(void) {}

// TODO Does not match yet: thread of the notifications. Adds and removes stations, ends the announces and wakes the
// thread that sends. For the end of the loop the game has a bne and a b instead of one beq.
void *fn_802F3268(void *arg) {
    Unk802EE38C *notification = &lbl_80579160;
    s32 result;

    while (TRUE) {
        result = fn_802EE38C(&lbl_80579160);
        if (result == MP_RESULT_WD_CLOSED) {
            break;
        }
        switch (notification->mType) {
            case 0: {
                const Unk802EE38CStation *data = &notification->_8;
                fn_802F2018(data->mStation, data->mAddress, data->_C, data->_8);
                break;
            }
            case 1: fn_802F2158(notification->_8.mStation, notification->_8._8, notification->_8.mAddress); break;
            case 2: break;
            case 3: fn_802F3BD4(); break;
            case 4: break;
            case 5: fn_802F2858(); break;
            case 6: break;
        }
    }
    return NULL;
}

// TODO: initializes the events and the numbers of the messages.
s32 fn_802F3320() {
    OSInitMutex(&lbl_80643030->mEventMutex);
    memset(lbl_80643030->mSent, 0, sizeof(lbl_80643030->mSent));
    memset(lbl_80643030->mReceived, 0, sizeof(lbl_80643030->mReceived));
    for (u32 station = 0; station < MP_STATIONS; station++) {
        for (u32 port = 0; port < 8; port++) {
            lbl_80643030->mReceived[port][station] = 1;
        }
    }
    return 0;
}

static inline Unk802F361C *lockEvent(Unk802F0858 *work) {
    OSLockMutex(&work->mEventMutex);
    memset(&work->mEvent, 0, sizeof(work->mEvent));
    return &work->mEvent;
}

static inline void unlockEvent(Unk802F0858 *work) {
    OSUnlockMutex(&work->mEventMutex);
}

// Calls the callbacks of all the ports.
static inline void sendEvent(Unk802F0858 *work, Unk802F361C *event, s32 type) {
    const Unk80424F60 *configuration = &work->mConfiguration;
    u32 i;

    event->_00 = 0;
    event->_04 = type;
    for (i = 0; i < ARRAY_LENGTH(work->mConfiguration.mPorts); i++) {
        event->_08 = i;
        if (configuration->mPorts[i].mCallback != NULL) {
            configuration->mPorts[i].mCallback(type, event);
        }
    }
}

// TODO: calls the callbacks with event 1. Returns 0 or -1.
s32 fn_802F3428() {
    s32 result;
    Unk802F361C *event = lockEvent(lbl_80643030);

    if (event != NULL) {
        sendEvent(lbl_80643030, event, 1);
        result = 0;
        unlockEvent(lbl_80643030);
    } else {
        result = -1;
    }
    return result;
}

// TODO: calls the callbacks with event 2 and clears the numbers of the messages.
void fn_802F34EC() {
    if (lbl_80643030 != NULL) {
        Unk802F361C *event = lockEvent(lbl_80643030);
        if (event != NULL) {
            sendEvent(lbl_80643030, event, 2);
            unlockEvent(lbl_80643030);
        }
        memset(lbl_80643030->mSent, 0, sizeof(lbl_80643030->mSent));
        memset(lbl_80643030->mReceived, 0, sizeof(lbl_80643030->mReceived));
    }
}

// TODO: forgets the numbers of the messages received from a station.
void fn_802F35CC(u32 station) {
    u16(*received)[16] = lbl_80643030->mReceived;
    u32 port;

    for (port = 0; port < 8; port++) {
        received[port][station] = 1;
    }
}

// TODO: ends a message after storing the stations that did not answer.
void fn_802F3604(s32 result, Unk802F13A0 *message) {
    if (message->_30 != NULL) {
        *message->_30 = message->mRemaining;
    }
    fn_802F0AF0(result, message);
}

static inline void sendPortEvent(Unk802F0858 *work, u32 port, Unk802F361C *event, s32 type) {
    if (port < ARRAY_LENGTH(work->mConfiguration.mPorts)) {
        event->_00 = 0;
        event->_08 = port;
        event->_04 = type;
        const Unk80424F60 *configuration = &work->mConfiguration;
        if (configuration->mPorts[port].mCallback != NULL) {
            configuration->mPorts[port].mCallback(type, event);
        }
    }
}

// TODO: calls the callback of a port with event 3: data from a station.
void fn_802F361C(u32 port, s32 station, void *data, u32 size, u32 arg4) {
    if (size != 0 && port < ARRAY_LENGTH(lbl_80643030->mConfiguration.mPorts) && size < 516) {
        Unk802F361C *event = lockEvent(lbl_80643030);
        if (event != NULL) {
            event->_00 = 0;
            event->_10 = station;
            event->_14.data = data;
            event->_18.size = size;
            event->_18.number = arg4;
            sendPortEvent(lbl_80643030, port, event, 3);
            unlockEvent(lbl_80643030);
        }
    }
}

// TODO: calls the callbacks with event 4: a station was added.
void fn_802F36FC(s32 station, const u8 *address, const u8 *arg2, u32 arg3) {
    Unk802F361C *event = lockEvent(lbl_80643030);

    if (event != NULL) {
        event->_00 = 0;
        event->_10 = station;
        event->_14._14 = arg3;
        memcpy(event->_18.address, address, sizeof(event->_18.address));
        memcpy(event->_18._1E, arg2, sizeof(event->_18._1E));
        sendEvent(lbl_80643030, event, 4);
        unlockEvent(lbl_80643030);
    }
}

// TODO: calls the callbacks with event 5: a station left.
void fn_802F37DC(s32 station, u32 reason, const u8 *address) {
    Unk802F361C *event = lockEvent(lbl_80643030);

    if (event != NULL) {
        event->_00 = 0;
        event->_10 = station;
        event->_14.reason = reason;
        memcpy(event->_18.address, address, sizeof(event->_18.address));
        sendEvent(lbl_80643030, event, 5);
        unlockEvent(lbl_80643030);
    }
}

static inline s32 announce(Unk802F0858 *work) {
    s32 result;
    OSLockMutex(&work->mAnnounceMutex);
    Unk802F3C18 *data = &work->_5560;
    if (data == NULL) {
        OSUnlockMutex(&work->mAnnounceMutex);
        return MP_RESULT_NOT_ENOUGH_MEMORY;
    }
    fn_802F3C18(data);
    result = fn_802F0FD4(data);
    OSUnlockMutex(&work->mAnnounceMutex);
    return result < 0 ? result : 0;
}

static inline s32 queueAnnounce(Unk802F13A0Callback callback, Unk802F13A0 *message, s32 flags) {
    s32 result = announce(lbl_80643030);
    if (result < 0) {
        return result;
    }
    message->mCallback = callback;
    message->mWait = flags == OS_MESSAGE_BLOCK;
    message->mData = NULL;
    message->mSize = 0;
    return fn_802F0A58(&lbl_80643030->mAnnounceQueue, message, flags);
}

// TODO: announces the data of the configuration and waits until this is done.
s32 fn_802F38A8() {
    Unk802F13A0 *message;
    s32 result;
    if (!lbl_806401F8) {
        return MP_RESULT_ILLEGAL_STATE;
    }
    if (lbl_806401FC) {
        return MP_RESULT_FATAL_ERROR;
    }
    result = fn_802F09B0(&message, OS_MESSAGE_BLOCK);
    if (result < 0) {
        return result;
    }
    result = queueAnnounce(NULL, message, OS_MESSAGE_BLOCK);
    fn_802F0A44(message);
    if (result < 0) {
        return result;
    }
    return 0;
}

// TODO: announces the data of the configuration. The callback is called when this is done.
s32 fn_802F39C8(Unk802F13A0Callback callback, Unk802F13A0 *message) {
    s32 result;
    if (!lbl_806401F8) {
        return MP_RESULT_ILLEGAL_STATE;
    }
    if (lbl_806401FC) {
        return MP_RESULT_FATAL_ERROR;
    }
    result = queueAnnounce(callback, message, 0);
    if (result < 0) {
        return result;
    }
    return 0;
}

static inline void clearTimes(Unk802F0858 *work) {
    work->_65F4 = 0;
    memset(work->_65F8, 0, sizeof(work->_65F8));
    work->_660C = 0;
    work->_6610 = 0;
}

// TODO: initializes the announces.
s32 fn_802F3AB0() {
    OSInitMessageQueue(&lbl_80643030->mAnnounceQueue,
                       lbl_80643030->mAnnounceSlots,
                       ARRAY_LENGTH(lbl_80643030->mAnnounceSlots));
    OSInitMutex(&lbl_80643030->mAnnounceMutex);
    memset(&lbl_80643030->_5560, 0, sizeof(lbl_80643030->_5560));
    clearTimes(lbl_80643030);
    return 0;
}

// TODO: ends the waiting announces with MP_RESULT_CLOSED.
void fn_802F3B2C() {
    if (lbl_80643030 != NULL) {
        OSMessage message;
        while (OSReceiveMessage(&lbl_80643030->mAnnounceQueue, &message, 0)) {
            fn_802F0AF0(MP_RESULT_CLOSED, (Unk802F13A0 *)message);
        }
        memset(lbl_80643030->mAnnounceSlots, 0, sizeof(lbl_80643030->mAnnounceSlots));
        memset(&lbl_80643030->_5560, 0, sizeof(lbl_80643030->_5560));
        clearTimes(lbl_80643030);
    }
}

// TODO: ends the next waiting announce.
void fn_802F3BD4() {
    OSMessage message;
    if (OSReceiveMessage(&lbl_80643030->mAnnounceQueue, &message, 0)) {
        fn_802F0AF0(0, (Unk802F13A0 *)message);
    }
}

static inline u32 swap32(u32 value) {
    return ((value & 0xFF000000) >> 24) | ((value & 0xFF0000) >> 8) | ((value & 0xFF00) << 8) | ((value & 0xFF) << 24);
}

// TODO: fills the data to announce.
void fn_802F3C18(Unk802F3C18 *arg0) {
    u32 number = lbl_80643030->mConfiguration._14;
    if (number == 0xFFFFFFFF) {
        number = fn_802F0BAC();
        lbl_80643030->mConfiguration._14 = number;
    }
    u32 size = lbl_80643030->mConfiguration.mDataSize;
    if (size > sizeof(arg0->mData)) {
        size = sizeof(arg0->mData);
    }
    u32 flags = 0;
    if (lbl_80643030->mConfiguration._30) {
        flags |= 1;
    }
    if (lbl_80643030->mConfiguration._34) {
        flags |= 2;
    }
    memset(arg0, 0, sizeof(*arg0));
    arg0->_0 = 0x100;
    arg0->_2 = 1;
    arg0->_3 = 8;
    arg0->_4 = swap32(lbl_80643030->mConfiguration._10);
    arg0->_8 = swap16(number);
    arg0->mDataSize = size;
    memcpy(arg0->mData, lbl_80643030->mConfiguration.mData, size);
    arg0->_B = flags;
    arg0->_C = swap16(lbl_80643030->mConfiguration._28);
    arg0->_E = swap16(lbl_80643030->mConfiguration._2C);
}

// TODO: announces the data of the configuration without a message.
s32 fn_802F3D40() {
    return announce(lbl_80643030);
}

// TODO: keeps how far a received time is from the time of this console. _65F4 is the highest of the last values.
void fn_802F3DB8(u16 arg0) {
    s32 index;
    s32 last;
    u32 count;
    u16 *samples;
    BOOL enabled;
    s32 min;
    s32 max;
    s32 wrapped; // highest value with 0x8000 added, for values on both sides of 0
    u32 i;
    OSTime now = OSGetTime();

    enabled = OSDisableInterrupts();
    index = lbl_80643030->_660C;
    count = lbl_80643030->_6610;
    samples = lbl_80643030->_65F8;
    samples[index] = arg0 - (OSTicksToMicroseconds(now) >> 6);
    last = index;
    count++;
    if (count > ARRAY_LENGTH(lbl_80643030->_65F8)) {
        count = ARRAY_LENGTH(lbl_80643030->_65F8);
    }
    index++;
    lbl_80643030->_6610 = count;
    if (index >= ARRAY_LENGTH(lbl_80643030->_65F8)) {
        index = 0;
    }
    lbl_80643030->_660C = index;
    OSRestoreInterrupts(enabled);
    min = 0x7FFFFFFF;
    wrapped = -1;
    max = -1;
    for (i = 0; i < count; i++) {
        u16 value;

        if (last < 0) {
            last += ARRAY_LENGTH(lbl_80643030->_65F8);
        }
        value = samples[last];
        if (value < min) {
            min = value;
        }
        if (value > max) {
            max = value;
        }
        if ((u16)(value + 0x8000) > wrapped) {
            wrapped = (u16)(value + 0x8000);
        }
        last--;
    }
    lbl_80643030->_65F4 = max - min < 0x8000 ? (u16)max : (u16)(wrapped - 0x8000);
}

// TODO: time for the announce, in units of 64 microseconds.
u32 fn_802F3F18() {
    OSTime time = lbl_80643030->mNextPeriod - OSMicrosecondsToTicks(6500);
    if (OSGetTime() > time) {
        time += OSMicrosecondsToTicks(MP_PERIOD);
    }
    return (OSTicksToMicroseconds(time) >> 6) + lbl_80643030->_65F4;
}

// TODO: memset for wdp_parent.c.
void *fn_802F4008(void *dest, int value, u32 size) {
    return memset(dest, value, size);
}

// TODO: memcpy for wdp_parent.c, with the source first.
void *fn_802F400C(const void *source, void *dest, u32 size) {
    return memcpy(dest, source, size);
}

static inline void setInformation(Unk802EF150 *parent, u16 index) {
    Unk802EEB88 *text = &parent->mEntries[index]._8.mText;
    Unk802F4B30 *information = &lbl_80579200[index];

    information->_00 = text->_0_4;
    information->_04 = text->_0_0;
    information->_08 = text->mLength;
    memcpy(information->_0A, text->mText, sizeof(information->_0A));
    information->_24 = 0;
}

// TODO: callback of the parent.
void fn_802F40FC(Unk802EF150 *parent, s32 event, u32 arg) {
    u16 index;

    switch (event) {
        case 0:
            index = arg;
            switch (parent->mEntries[index].mState) {
                case 2:
                    if (!lbl_80640208) {
                        fn_802F0418(parent, index, 3);
                        setInformation(parent, index);
                    } else {
                        fn_802F0418(parent, index, 0);
                    }
                    break;
                case 3:
                    if (lbl_80640208) {
                        fn_802F0418(parent, index, 4);
                    }
                    break;
                case 4:
                    lbl_80579200[index]._24 =
                        parent->mEntries[index].mBlock * 100 / parent->mEntries[index].mTransfer->mBlocks.mBlockCount;
                    break;
                case 5:
                    lbl_80579200[index]._24 = 100;
                    fn_802F0418(parent, index, 6);
                    break;
            }
            break;
        case 1:
        case 2:
        case 3: break;
        case 8: lbl_8064020C |= 1 << (u16)arg; break;
    }
}

// TODO: copies a block to dest.
BOOL fn_802F428C(Unk802EF9A0 *transfer, u8 *dest, const Unk802EEEC8 *block) {
    const Unk802F428C *source = transfer->mSource;
    const u8 *segment = NULL;

    switch (block->mSegment) {
        case UNK802EEC4C_0: segment = (const u8 *)source; break;
        case UNK802EEC4C_1: segment = (const u8 *)source + LOAD_LE32(source->_20); break;
        case UNK802EEC4C_2: segment = (const u8 *)source + LOAD_LE32(source->_30); break;
    }
    memcpy(dest, segment + block->mOffset, block->mSize);
    return TRUE;
}

static inline Unk802F4910 *getWork() {
    return lbl_80640200;
}

// TODO: thread of MPDL. Runs until lbl_80640214 is FALSE.
void *fn_802F433C(void *arg) {
    while (lbl_80640214) {
        BOOL enabled = OSDisableInterrupts();
        fn_802F1234(lbl_80579480._50, fn_802EF244(getWork()->mParent, &lbl_80579480));
        fn_802F1308(!lbl_80640208 && getWork()->_38);
        fn_802F1354(getWork()->_3C);
        OSRestoreInterrupts(enabled);
        fn_802F38A8();
        OSSleepTicks(OSMillisecondsToTicks((s64)100));
    }
    return NULL;
}

// TODO: sends the next message of the parent while there are entries. It is also the callback of that sending.
void fn_802F4420(s32 result, Unk802F13A0 *sent) {
    if (lbl_80640214 && lbl_80640210 > 0) {
        Unk802EF9A0Message message;

        message.mData = lbl_80579580;
        message.mSize = getWork()->mMessageSize;
        message.mEntries = 0xFFFE;
        fn_802EF9A0(getWork()->mParent, &message);
        fn_802F13A0(message.mData, message.mSize, message.mEntries, 1, &lbl_80640204, fn_802F4420, &lbl_80579540);
    }
}

// TODO: stops MPDL and frees its memory.
s32 fn_802F4910() {
    s32 result;
    Unk802F4910 *work = lbl_80640200;

    if (!lbl_80640214) {
        OSReport("MPDL is not running now.\n");
        result = MPDL_ERR_NOT_RUNNING;
    } else {
        lbl_80640214 = FALSE;
        OSJoinThread(&lbl_805797A0, NULL);
        result = fn_802F0760();
        work->mFree(work->mParent);
        work->mParent = NULL;
        work->mFree(work->mTransfer);
        work->mTransfer = NULL;
        lbl_80640200 = NULL;
    }
    return result;
}

// Set of the entries in the states 2 to 6.
static inline u32 getActiveEntries() {
    u32 entries = 0;

    if (lbl_80640214) {
        const Unk802EF150 *parent = getWork()->mParent;
        for (s32 i = 1; i < (s32)ARRAY_LENGTH(parent->mEntries); i++) {
            if (parent->mEntries[i].mState >= 2 && parent->mEntries[i].mState <= 6) {
                entries |= 1 << i;
            }
        }
    }
    return entries;
}

// TODO: moves the active entries on with choice 4 and sets lbl_80640208. Returns their set.
u32 fn_802F49BC() {
    u32 entries = 0;
    BOOL enabled = OSDisableInterrupts();
    Unk802F4910 *work = lbl_80640200;

    if (work == NULL) {
        OSReport("MPDL is not running now.\n");
    } else {
        Unk802EF150 *parent = work->mParent;
        entries = getActiveEntries();
        for (s32 i = 1; i < (s32)ARRAY_LENGTH(parent->mEntries); i++) {
            if (entries & (1 << i)) {
                fn_802F0418(parent, i, 4);
            }
        }
        lbl_80640208 = TRUE;
    }
    OSRestoreInterrupts(enabled);
    return entries;
}

// TODO: set of the active entries.
u32 fn_802F4C20() {
    return getActiveEntries();
}

// TODO: set of the entries that event 8 was called for.
u32 fn_802F4CF8() {
    return lbl_8064020C;
}

// TODO: sets _38 and _3C of the configuration.
void fn_802F4D00(BOOL arg0, BOOL arg1) {
    Unk802F4910 *work = lbl_80640200;

    if (work != NULL) {
        work->_38 = arg0;
        work->_3C = arg1;
    }
}

// TODO: connection type of the first enabled network configuration, 99 when none is enabled, when the enabled ones are
// of several kinds, or when they cannot be read.
int fn_802F4D18() {
    u32 wired;
    u32 wireless;
    u32 other;
    int connectionType = 99;

    if (NCDiGetEnabledConfigList(&wired, &wireless, &other) >= 0) {
        connectionType = NETiGetConnectionTypeFromConfigList(wired, wireless, other);
    }
    return connectionType;
}

static inline s32 getFirstConfig(u32 list) {
    s32 i;
    u32 mask;

    for (i = 0, mask = 1; i < 32; i++, mask <<= 1) {
        if (list & mask) {
            return i;
        }
    }
    return -1;
}

int NETiGetConnectionTypeFromConfigList(u32 wired, u32 wireless, u32 other) {
    int connectionType = 99;

    if (wired != 0) {
        if (wireless == 0 && other == 0) {
            connectionType = getFirstConfig(wired) + 20;
        }
    } else if (wireless != 0) {
        if (other == 0) {
            connectionType = getFirstConfig(wireless) + 30;
        }
    } else if (other != 0) {
        connectionType = getFirstConfig(other) + 40;
    }
    return connectionType;
}

int NETGetStartupErrorCodeEx(int error, int connectionType) {
    return GetStartupErrorCode(error, connectionType) - connectionType;
}

static int GetStartupErrorCode(int error, int connectionType) {
    if (error >= 0) {
        return 0;
    }
    switch (error) {
        case SO_ERR_45:               return -50200;
        case SO_ERR_INVALID_ARGUMENT: return -50300;
        case SO_ERR_62:               return -50400;
        case SO_ERR_111:              return -52700;
        case SO_ERR_121:
            if (connectionType >= 20 && connectionType < 30) {
                return -51400;
            }
            return -51000;
        case SO_ERR_NOT_INITIALIZED:
        case SO_ERR_48:
        case SO_ERR_TIMEOUT:
        case SO_ERR_112:
            if (connectionType >= 20 && connectionType < 30) {
                return -51400;
            }
            return -51300;
        case SO_ERR_100:
        case SO_ERR_101:
        case SO_ERR_102:   return -52000;
        case SO_ERR_FATAL: return -50100;
        default:           OSReport("Unknown SOStartup Error: %d\n", error); return -50100;
    }
}

// Imported from doldecomp/ogws (CC0), src/revolution/NET/NETVersion.c
const char *NETGetRexPPCVersionPrintable(void) {
    return lbl_8063DEC0;
}

// Imported from koopthekoopa/wii-ipl (CC0), libs/RevoEX/src/net/wireless_macaddr.c
int NETGetWirelessMacAddress(void *data) {
    return NCDiGetWirelessMacAddress((u8 *)data);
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

// TODO Does not match yet: before the first memcpy, the target sets r3 after r4 and r5, the compiler before them. It
// matches with a second pointer to the block of the answer, which nothing else supports.
int SOGetSockName(int s, void *sockAddr) {
    s32 fd;
    u32 size;
    int result;
    SOGetSockNameWork *request;
    SOSockAddr *address;

    result = SOiPrepare(NULL, &fd);
    if (result == SO_SUCCESS) {
        if (sockAddr == NULL || SO_IS_INVALID_ADDRESS(sockAddr)) {
            result = SO_ERR_INVALID_ARGUMENT;
        } else {
            size = OSRoundUp32B(((const SOSockAddr *)sockAddr)->len + offsetof(SOGetSockNameWork, mAddress));
            request = (SOGetSockNameWork *)SOiAlloc(SO_MEMORY_REQUEST, size);
            if (request == NULL) {
                result = SO_ERR_NO_MEMORY;
            } else {
                request->mSocket = s;
                address = &request->mAddress;
                memcpy(address, sockAddr, ((const SOSockAddr *)sockAddr)->len);
                result = IOS_Ioctl(fd,
                                   SO_IOCTL_GET_SOCK_NAME,
                                   request,
                                   sizeof(request->mSocket),
                                   address,
                                   ((const SOSockAddr *)sockAddr)->len);
                if (result >= 0) {
                    memcpy(sockAddr, address, address->len);
                }
                SOiFree(SO_MEMORY_REQUEST, request, size);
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

// Whether the driver can use the caller's buffer without a copy.
static inline BOOL isUsableByDriver(const void *buffer, int length) {
    return (u32)buffer % 32 == 0 && length % 32 == 0 && (!SOiIsBufferAddrCheck() || SO_IS_MEM2(buffer));
}

// TODO: receives data for a caller, and the address of the sender if one is asked for.
int fn_802F6D84(const char *caller, int s, void *buf, int len, int flags, void *sockFrom) {
    s32 fd;
    BOOL isDirect;
    u8 *data;
    u32 size;
    int result;
    SORecvFromWork *request;
    SOSockAddr *address;
    SORecvFromBlocks *blocks;

    result = SOiPrepare(caller, &fd);
    if (result == SO_SUCCESS) {
        if (sockFrom != NULL && SO_IS_INVALID_ADDRESS(sockFrom)) {
            result = SO_ERR_INVALID_ARGUMENT;
        } else if (len < 0 || (len > 0 && buf == NULL)) {
            result = SO_ERR_INVALID_ARGUMENT;
        } else {
            isDirect = len == 0 || isUsableByDriver(buf, len);
            size = OSRoundUp32B((sockFrom == NULL ? 0 : ((const SOSockAddr *)sockFrom)->len) +
                                offsetof(SORecvFromWork, mBlocks.mAddress));
            request = (SORecvFromWork *)SOiAlloc(SO_MEMORY_REQUEST, size);
            data = (u8 *)(!isDirect ? SOiAlloc(SO_MEMORY_RECEIVE, OSRoundUp32B(len)) : buf);
            if (request == NULL || data == NULL) {
                result = SO_ERR_NO_MEMORY;
            } else {
                blocks = &request->mBlocks;
                address = &blocks->mAddress;
                blocks->mInput.mSocket = s;
                blocks->mInput.mFlags = flags;
                request->mVectors[0].base = (u8 *)&blocks->mInput;
                request->mVectors[0].length = sizeof(SORecvFromInput);
                request->mVectors[1].base = data;
                request->mVectors[1].length = len;
                if (sockFrom == NULL) {
                    request->mVectors[2].base = NULL;
                    request->mVectors[2].length = 0;
                    result = IOS_Ioctlv(fd, SO_IOCTLV_RECV_FROM, 1, 2, request->mVectors);
                } else {
                    memcpy(address, sockFrom, ((const SOSockAddr *)sockFrom)->len);
                    request->mVectors[2].base = (u8 *)address;
                    request->mVectors[2].length = ((const SOSockAddr *)sockFrom)->len;
                    result = IOS_Ioctlv(fd, SO_IOCTLV_RECV_FROM, 1, 2, request->mVectors);
                    if (result >= 0) {
                        u32 length = ((const SOSockAddr *)sockFrom)->len;
                        memcpy(sockFrom, address, length > address->len ? address->len : length);
                    }
                }
                if (result >= 0 && !isDirect) {
                    memcpy(buf, data, len);
                }
            }
            if (!isDirect) {
                SOiFree(SO_MEMORY_RECEIVE, data, OSRoundUp32B(len));
            }
            SOiFree(SO_MEMORY_REQUEST, request, size);
        }
        result = SOiConclude(caller, result);
    }
    return result;
}

// TODO: sends data for a caller, to an address if one is given.
int fn_802F7024(const char *caller, int s, const void *buf, int len, int flags, const void *sockTo) {
    s32 fd;
    BOOL isDirect;
    u8 *data;
    SOSendToInput *input;
    SOSendToWork *request;
    int result;

    result = SOiPrepare(caller, &fd);
    if (result == SO_SUCCESS) {
        if (sockTo != NULL && SO_IS_INVALID_ADDRESS(sockTo)) {
            result = SO_ERR_INVALID_ARGUMENT;
        } else if (len < 0 || (len > 0 && buf == NULL)) {
            result = SO_ERR_INVALID_ARGUMENT;
        } else {
            isDirect = len == 0 || isUsableByDriver(buf, len);
            request = (SOSendToWork *)SOiAlloc(SO_MEMORY_REQUEST, OSRoundUp32B(sizeof(SOSendToWork)));
            data = (u8 *)(!isDirect ? SOiAlloc(SO_MEMORY_SEND, OSRoundUp32B(len)) : (void *)buf);
            if (request == NULL || data == NULL) {
                result = SO_ERR_NO_MEMORY;
            } else {
                input = &request->mInput;
                input->mSocket = s;
                input->mFlags = flags;
                if (sockTo == NULL) {
                    input->mHasAddress = FALSE;
                } else {
                    input->mHasAddress = TRUE;
                    memcpy(input->mAddress, sockTo, ((const SOSockAddr *)sockTo)->len);
                }
                if (!isDirect) {
                    memcpy(data, buf, len);
                }
                request->mVectors[0].base = data;
                request->mVectors[0].length = len;
                request->mVectors[1].base = (u8 *)input;
                request->mVectors[1].length = sizeof(SOSendToInput);
                result = IOS_Ioctlv(fd, SO_IOCTLV_SEND_TO, 2, 0, request->mVectors);
            }
            if (!isDirect) {
                SOiFree(SO_MEMORY_SEND, data, OSRoundUp32B(len));
            }
            SOiFree(SO_MEMORY_REQUEST, request, OSRoundUp32B(sizeof(SOSendToWork)));
        }
        result = SOiConclude(caller, result);
    }
    return result;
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

SOHostEnt *SOGetHostByName(const char *name) {
    s32 fd;
    int result;
    int length;
    u32 size;
    s32 offset;
    SOHostEnt *hostEnt = NULL;
    char *request;
    SOHostEntBuffer *buffer;

    result = SOiPrepare(NULL, &fd);
    if (result == SO_SUCCESS) {
        if (name == NULL) {
            result = SO_ERR_INVALID_ARGUMENT;
        } else {
            length = strlen(name);
            size = OSRoundUp32B(length + 1);
            request = (char *)SOiAlloc(SO_MEMORY_REQUEST, size);
            buffer = SOiGetSysWork()->mHostEnt;
            if (request == NULL) {
                result = SO_ERR_NO_MEMORY;
            } else {
                strcpy(request, name);
                result = IOS_Ioctl(fd, SO_IOCTL_GET_HOST_BY_NAME, request, length + 1, buffer, sizeof(SOHostEntBuffer));
                if (result >= 0) {
                    // The driver gives addresses of its own. The name is at the start of the data.
                    offset = buffer->mData - (u8 *)buffer->mHostEnt.name;
                    for (u8 **address = buffer->mAddresses; *address != NULL; address++) {
                        *address += offset;
                    }
                    buffer->mHostEnt.aliases = (char **)((u8 *)buffer->mHostEnt.aliases + offset);
                    buffer->mHostEnt.name += offset;
                    buffer->mHostEnt.addrList = (u8 **)((u8 *)buffer->mHostEnt.addrList + offset);
                    hostEnt = &buffer->mHostEnt;
                }
                SOiFree(SO_MEMORY_REQUEST, request, size);
            }
        }
        SOiConclude(NULL, result);
    }

    return hostEnt;
}

// The size of the service name is taken from the node name, except in its vector.
int SOGetAddrInfo(const char *nodeName, const char *servName, const SOAddrInfo *hints, SOAddrInfo **res) {
    s32 fd;
    int result;
    u32 size;
    SOAddrInfo *info;
    SOAddrInfoBuffer *buffer;
    IOSIoVector *vectors;
    char *node;
    char *service;
    SOAddrInfo *request;
    u32 servSize;
    u32 nodeSize;
    u8 *address;

    result = SOiPrepare(NULL, &fd);

    if (result == SO_SUCCESS) {
        servSize = servName == NULL ? 0 : strlen(nodeName) + 1;
        nodeSize = nodeName == NULL ? 0 : strlen(nodeName) + 1;
        size = OSRoundUp32B(OSRoundUp32B(nodeSize) + OSRoundUp32B(servSize) + 64);
        vectors = (IOSIoVector *)SOiAlloc(SO_MEMORY_REQUEST, size);
        if (vectors == NULL) {
            result = SO_ERR_NO_MEMORY;
        } else {
            buffer = (SOAddrInfoBuffer *)SOiAlloc(SO_MEMORY_ADDR_INFO, OSRoundUp32B(sizeof(SOAddrInfoBuffer)));
            if (buffer == NULL) {
                SOiFree(SO_MEMORY_REQUEST, vectors, size);
                result = SO_ERR_NO_MEMORY;
            } else {
                node = (char *)vectors + 32;
                service = node + OSRoundUp32B(nodeName == NULL ? 0 : strlen(nodeName) + 1);
                request = (SOAddrInfo *)(service + OSRoundUp32B(servName == NULL ? 0 : strlen(nodeName) + 1));

                if (nodeName != NULL) {
                    strcpy(node, nodeName);
                }
                vectors[0].base = (u8 *)(nodeName != NULL ? node : NULL);
                vectors[0].length = nodeName == NULL ? 0 : strlen(nodeName);
                if (servName != NULL) {
                    strcpy(service, servName);
                }
                vectors[1].base = (u8 *)(servName != NULL ? service : NULL);
                vectors[1].length = servName == NULL ? 0 : strlen(servName);
                if (hints != NULL) {
                    memcpy(request, hints, sizeof(SOAddrInfo));
                } else {
                    memset(request, 0, sizeof(SOAddrInfo));
                }
                if (request->family == 0) {
                    request->family = SO_PF_INET;
                }
                if (request->family == 23) {
                    *res = NULL;
                    result = SO_ERR_68;
                    SOiFree(SO_MEMORY_ADDR_INFO, buffer, OSRoundUp32B(sizeof(SOAddrInfoBuffer)));
                } else {
                    vectors[2].base = (u8 *)request;
                    vectors[2].length = sizeof(SOAddrInfo);
                    vectors[3].base = (u8 *)buffer;
                    vectors[3].length = sizeof(SOAddrInfoBuffer);
                    result = IOS_Ioctlv(fd, SO_IOCTLV_GET_ADDR_INFO, 3, 1, vectors);
                    if (result >= 0) {
                        *res = buffer->mInfos;
                        address = buffer->mAddresses[0];
                        for (info = buffer->mInfos; info != NULL; info = info->next) {
                            info->addr = address;
                            if (info->next != NULL) {
                                info->next = info + 1;
                            }
                            address += sizeof(buffer->mAddresses[0]);
                        }
                    } else {
                        *res = NULL;
                        SOiFree(SO_MEMORY_ADDR_INFO, buffer, OSRoundUp32B(sizeof(SOAddrInfoBuffer)));
                    }
                }
                SOiFree(SO_MEMORY_REQUEST, vectors, size);
            }
        }
        result = SOiConclude(NULL, result);
    }

    return result;
}

void SOFreeAddrInfo(SOAddrInfo *head) {
    BOOL enabled = OSDisableInterrupts();

    if (SOiIsInitialized() == TRUE && head != NULL) {
        SOiFree(SO_MEMORY_ADDR_INFO, head, OSRoundUp32B(sizeof(SOAddrInfoBuffer)));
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

static inline int getLength(const int *optlen) {
    return optlen == NULL || *optlen < 0 ? 0 : *optlen;
}

int SOGetInterfaceOpt(void *unk, int level, int optname, void *optval, int *optlen) {
    s32 fd;
    BOOL isTemporary;
    u32 size;
    int result;
    SOInterfaceOptRequest *request;
    s32 *length;
    u8 *value;
    s32 *input;

    result = SOiPrepareTempRm(NULL, &fd, &isTemporary);
    if (result == SO_SUCCESS) {
        if (optname == SO_CONFIG_FILTER_INPUT || optname == SO_CONFIG_FILTER_OUTPUT) {
            result = SO_ERR_INVALID_ARGUMENT;
        } else {
            size = OSRoundUp32B(getLength(optlen) + 96);
            request = (SOInterfaceOptRequest *)SOiAlloc(SO_MEMORY_REQUEST, size);
            if (request == NULL) {
                result = SO_ERR_NO_MEMORY;
            } else {
                request->mLevel = level;
                request->mName = optname;
                // The length and the value lie at the next multiples of 32 bytes.
                input = &request->mLevel;
                length = input + 8;
                value = (u8 *)(length + 8);
                *length = getLength(optlen);
                request->mVectors[0].base = (u8 *)input;
                request->mVectors[0].length = 8;
                request->mVectors[1].base = value;
                request->mVectors[1].length = getLength(optlen);
                request->mVectors[2].base = (u8 *)length;
                request->mVectors[2].length = sizeof(*length);
                result = IOS_Ioctlv(fd, SO_IOCTLV_GET_INTERFACE_OPT, 1, 2, request->mVectors);
                if (result >= 0 && optlen != NULL) {
                    if (*optlen >= *length) {
                        if (optval != NULL) {
                            memcpy(optval, value, *length);
                        }
                        *optlen = *length;
                    } else {
                        *optlen = *length;
                        result = SO_ERR_INVALID_ARGUMENT;
                    }
                }
                SOiFree(SO_MEMORY_REQUEST, request, size);
            }
        }
        result = SOiConcludeTempRm(NULL, result, isTemporary);
    }

    return result;
}

static const s32 HTTP_SIZE = sizeof("http://") - 1;
static const s32 HTTPS_SIZE = sizeof("https://") - 1;
extern const char NHTTPi_strMultipartBound[];
extern const char lbl_803FE1BC[];
extern Unk802FEB18 *lbl_80640228;

enum {
    UNK802F844C_STACK_SIZE  = 0x2000,
    UNK802F8AF8_SHIFT       = 9, // the data of a block of the header is 1 << 9 bytes
    UNK802FAB38_BUFFER_SIZE = 256,
    UNK802FF514_NAME_SIZE   = 32,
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

void *NHTTPi_alloc(u32 size, int align) {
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
        entry->mValueSize = 0;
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

static inline u8 nextBoundaryCharacter(u8 c) {
    c++;
    if (c == 'z' + 1) {
        c = '0';
    } else if (c == 'Z' + 1) {
        c = 'a';
    } else if (c == '9' + 1) {
        c = 'A';
    }
    return c;
}

// Changes the boundary of the request until it is not in the value. FALSE when there is no such boundary.
static inline BOOL chooseBoundary(NHTTPRequest *request, const char *value, s32 valueSize) {
    if (fn_802FA7C8(value, valueSize, &request->mMultipartBound[2], sizeof(request->mMultipartBound) - 2) < 0) {
        return TRUE;
    }
    for (s32 i = sizeof(request->mMultipartBound) - 1; i >= 2; i--) {
        char c = request->mMultipartBound[i];
        while (TRUE) {
            c = nextBoundaryCharacter(c);
            request->mMultipartBound[i] = c;
            if (c == NHTTPi_strMultipartBound[i]) {
                break;
            }
            if (fn_802FA7C8(value, valueSize, &request->mMultipartBound[2], sizeof(request->mMultipartBound) - 2) < 0) {
                return TRUE;
            }
        }
    }
    return FALSE;
}

// TODO: adds a field to the body of a request, or replaces its value.
BOOL fn_802F8028(NHTTPRequest *request, Unk802FFED0 *arg1, const char *name, const char *value) {
    BOOL isAdded = FALSE;
    s32 valueSize = 0;
    if (request->mIsQueued) {
        return FALSE;
    }
    if (request->_10 != 0) {
        return FALSE;
    }
    if (value != NULL) {
        valueSize = NHTTPi_strlen(value);
    }
    if (chooseBoundary(request, value, valueSize)) {
        isAdded = fn_802F7E94(&request->mPostFields, arg1, name, value);
        if (isAdded) {
            request->mPostFields->mPrev->mValueSize = valueSize;
        }
    }
    return isAdded;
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

static inline Unk802F8AF8 *findHeaderBlock(const NHTTPResponse *response, s32 position, s32 *offset) {
    if (position < (s32)sizeof(response->mHeader)) {
        *offset = position;
        return NULL;
    }
    position -= sizeof(response->mHeader);
    Unk802F8AF8 *block = response->mHeaderBlocks;
    for (s32 count = position >> UNK802F8AF8_SHIFT; count != 0; count--) {
        block = block->mNext;
    }
    *offset = position & (sizeof(block->mData) - 1);
    return block;
}

// Reads one character. *block is NULL while the position is in mHeader.
static inline char readHeaderCharacter(const NHTTPResponse *response, Unk802F8AF8 **block, s32 *offset) {
    if (*block == NULL) {
        if (*offset < (s32)sizeof(response->mHeader)) {
            s32 c = response->mHeader[(*offset)++];
            return c;
        }
        *block = response->mHeaderBlocks;
        *offset = 0;
    } else if (*offset == (s32)sizeof((*block)->mData)) {
        *offset = 0;
        *block = (*block)->mNext;
    }
    return (*block)->mData[(*offset)++];
}

// Position of the line after start, 0 when the header ends there, -1 without a line end.
// *colon receives the position of the first colon of the line, or -1.
s32 NHTTPi_findNextLineHdrRecvBuf(const NHTTPResponse *response, s32 start, s32 end, s32 *colon, s32 *lineEndSize) {
    if (colon != NULL) {
        *colon = -1;
    }
    if (start < end) {
        Unk802F8AF8 *block;
        s32 offset;
        s32 result = -1;
        BOOL isAfterReturn = FALSE;
        block = findHeaderBlock(response, start, &offset);
        for (; start < end; start++) {
            char c = readHeaderCharacter(response, &block, &offset);
            if (c == ':' && colon != NULL && *colon < 0) {
                *colon = start;
            }
            if (isAfterReturn) {
                if (c == '\n') {
                    result = start == end - 1 ? 0 : start + 1;
                    if (lineEndSize != NULL) {
                        *lineEndSize = 2;
                    }
                }
                return result;
            }
            if (c == '\r') {
                isAfterReturn = TRUE;
                result = start == end - 1 ? 0 : start + 1;
                if (lineEndSize != NULL) {
                    *lineEndSize = 1;
                }
            }
            if (c == '\n') {
                result = start == end - 1 ? 0 : start + 1;
                if (lineEndSize != NULL) {
                    *lineEndSize = 1;
                }
                return result;
            }
        }
    }
    return -1;
}

s32 NHTTPi_skipSpaceHdrRecvBuf(const NHTTPResponse *response, s32 start, s32 end) {
    s32 offset;
    if (start < end) {
        Unk802F8AF8 *block = findHeaderBlock(response, start, &offset);
        for (; start < end; start++) {
            if (readHeaderCharacter(response, &block, &offset) != ' ') {
                return start;
            }
        }
    }
    return -1;
}

// Copies a part of the header, which mHeader and the chain of blocks hold.
BOOL NHTTPi_loadFromHdrRecvBuf(const NHTTPResponse *response, char *dest, s32 position, s32 size) {
    s32 copySize;
    Unk802F8AF8 *block;
    if (position + size <= response->mHeaderSize) {
        if (size != 0) {
            if (position < (s32)sizeof(response->mHeader)) {
                copySize = size;
                if (copySize > (s32)sizeof(response->mHeader) - position) {
                    copySize = (s32)sizeof(response->mHeader) - position;
                }
                NHTTPi_memcpy(dest, &response->mHeader[position], copySize);
                position += copySize;
                size -= copySize;
                dest += copySize;
            }
            if (size != 0) {
                block = response->mHeaderBlocks;
                position -= sizeof(response->mHeader);
                s32 count = position >> UNK802F8AF8_SHIFT;
                position &= sizeof(block->mData) - 1;
                for (; count != 0; count--) {
                    block = block->mNext;
                }
                while (size != 0) {
                    copySize = size;
                    if (copySize > (s32)sizeof(block->mData) - position) {
                        copySize = (s32)sizeof(block->mData) - position;
                    }
                    NHTTPi_memcpy(dest, &block->mData[position], copySize);
                    position += copySize;
                    block = block->mNext;
                    position &= sizeof(block->mData) - 1;
                    size -= copySize;
                    dest += copySize;
                }
            }
        }
        return TRUE;
    }
    return FALSE;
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
    freeHdrList(request->mPostFields);
    NHTTPi_free(request->mUrl);
    NHTTPi_free(request->mHostName);
    NHTTPi_free(request);
}

// TODO: creates a request and its response. The escapes of the host name are decoded, those of the path are kept.
NHTTPRequest *fn_802F8CC0(Unk802FFED0 *arg0,
                          const char *url,
                          s32 method,
                          char *buffer,
                          u32 bufferSize,
                          void *userParam,
                          Unk802F8618Resize resize,
                          Unk802F8618Release release) {
    char copy[256];
    s32 hostNameSize;
    s32 allocSize;
    s32 urlSize;
    s32 i;
    s32 escapeCount;
    s32 digits;
    s32 schemeSize;
    s32 restSize;
    s32 decodedSize;
    BOOL isPath;
    char *rest;
    char *host;
    NHTTPRequest *request = NULL;
    if (method >= UNK802F8CC0_METHOD_COUNT || method < 0) {
        NHTTPi_SetError(arg0, NHTTP_ERROR_UNKNOWN);
        goto failed;
    }
    request = static_cast<NHTTPRequest *>(NHTTPi_alloc(sizeof(NHTTPRequest), 4));
    if (request == NULL) {
        NHTTPi_SetError(arg0, NHTTP_ERROR_ALLOC);
        goto failed;
    }
    NHTTPi_memclr(request, sizeof(NHTTPRequest));
    request->mResponse = static_cast<NHTTPResponse *>(NHTTPi_alloc(sizeof(NHTTPResponse), 4));
    if (request->mResponse == NULL) {
        NHTTPi_SetError(arg0, NHTTP_ERROR_ALLOC);
        goto failed;
    }
    NHTTPi_memclr(request->mResponse, sizeof(NHTTPResponse));
    request->mResponse->mBuffer = buffer;
    request->mResponse->mBufferSize = bufferSize;
    request->mResponse->mResize = resize;
    request->mResponse->mRelease = release;
    urlSize = NHTTPi_strlen(url);
    if (urlSize <= HTTP_SIZE) {
        NHTTPi_SetError(arg0, NHTTP_ERROR_DNS);
        goto failed;
    }
    NHTTPi_memclr(copy, urlSize);
    NHTTPi_memcpy(copy, url, urlSize);
    request->mPort = 80;
    schemeSize = HTTP_SIZE;
    if (NHTTPi_strnicmp(copy, "http://", HTTP_SIZE) != 0) {
        if (NHTTPi_strnicmp(copy, "https://", HTTPS_SIZE) != 0) {
            NHTTPi_SetError(arg0, NHTTP_ERROR_DNS);
            goto failed;
        }
        request->mIsHttps = TRUE;
        schemeSize = HTTPS_SIZE;
        request->mPort = 443;
    }
    rest = &copy[schemeSize];
    restSize = urlSize - schemeSize;
    if (restSize <= 0) {
        NHTTPi_SetError(arg0, NHTTP_ERROR_DNS);
        goto failed;
    }
    i = 0;
    escapeCount = 0;
    digits = 0;
    for (; i < restSize && rest[i] != '/'; i++) {
        if (digits == 2) {
            digits--;
        } else if (digits == 1) {
            char c = NHTTPi_strToHex(&rest[i - 1], 2);
            digits--;
            if (c < 0) {
                NHTTPi_SetError(arg0, NHTTP_ERROR_DNS);
                goto failed;
            }
            if (c == '/') {
                escapeCount--;
                break;
            }
        } else if (rest[i] == '%') {
            digits = 2;
            escapeCount++;
        }
    }
    if (digits != 0) {
        NHTTPi_SetError(arg0, NHTTP_ERROR_DNS);
        goto failed;
    }
    allocSize = schemeSize + restSize - escapeCount * 2 + 1;
    request->mUrl = static_cast<char *>(NHTTPi_alloc(allocSize, 4));
    if (request->mUrl == NULL) {
        NHTTPi_SetError(arg0, NHTTP_ERROR_ALLOC);
        goto failed;
    }
    NHTTPi_memclr(request->mUrl, allocSize);
    NHTTPi_memcpy(request->mUrl, copy, schemeSize);
    i = 0;
    decodedSize = 0;
    digits = 0;
    isPath = FALSE;
    for (; i < restSize; i++) {
        if (digits == 2) {
            digits--;
        } else if (digits == 1) {
            char c = NHTTPi_strToHex(&rest[i - 1], 2);
            request->mUrl[schemeSize + decodedSize - 1] = c;
            digits--;
            if (c == '/') {
                isPath = TRUE;
            }
        } else {
            if (rest[i] == '/') {
                isPath = TRUE;
            }
            if (!isPath & rest[i] == '%') {
                digits = 2;
            } else {
                request->mUrl[schemeSize + decodedSize] = rest[i];
            }
            decodedSize++;
        }
    }
    request->mUrl[decodedSize + schemeSize] = '\0';
    host = &request->mUrl[schemeSize];
    for (i = 0; i < decodedSize; i++) {
        if (host[i] == '/' || host[i] == ':') {
            request->mHostEnd = i + schemeSize;
            break;
        }
    }
    if (i == decodedSize) {
        request->mHostEnd = i + schemeSize;
        request->mPathStart = i + schemeSize;
    } else if (host[i] == '/') {
        request->mPathStart = request->mHostEnd;
    } else if (host[i] == ':') {
        for (; i < decodedSize; i++) {
            if (host[i] == '/') {
                request->mPathStart = i + schemeSize;
                break;
            }
        }
        if (i == decodedSize) {
            request->mPathStart = i + schemeSize;
        } else {
            s32 port =
                NHTTPi_strtonum(&request->mUrl[request->mHostEnd + 1], request->mPathStart - (request->mHostEnd + 1));
            if (port < 0) {
                port = request->mPort;
            } else if (port > 0xFFFF) {
                NHTTPi_SetError(arg0, NHTTP_ERROR_DNS);
                goto failed;
            }
            request->mPort = (u16)port;
        }
    }
    hostNameSize = request->mHostEnd - (request->mIsHttps ? HTTPS_SIZE : HTTP_SIZE);
    request->mHostName = static_cast<char *>(NHTTPi_alloc(hostNameSize + 1, 4));
    if (request->mHostName == NULL) {
        NHTTPi_SetError(arg0, NHTTP_ERROR_ALLOC);
        goto failed;
    }
    NHTTPi_memclr(request->mHostName, hostNameSize + 1);
    NHTTPi_memcpy(request->mHostName, &request->mUrl[request->mIsHttps ? HTTPS_SIZE : HTTP_SIZE], hostNameSize);
    NHTTPi_memcpy(request->mMultipartBound, NHTTPi_strMultipartBound, sizeof(request->mMultipartBound));
    request->mMethod = method;
    request->mSslId = 0;
    request->mClientCert = NULL;
    request->mClientCertSize = 0;
    request->mPrivateKey = NULL;
    request->mPrivateKeySize = 0;
    request->mRootCA = NULL;
    request->mRootCASize = 0;
    request->_C8 = 0;
    request->mVerifyOption = 0;
    request->mResponse->mUserParam = userParam;
    request->mHasProxy = FALSE;
    request->mReceiveBufferSize = 0;
    return request;
failed:
    if (request != NULL) {
        if (request->mUrl != NULL) {
            NHTTPi_free(request->mUrl);
        }
        if (request->mHostName != NULL) {
            NHTTPi_free(request->mHostName);
        }
        if (request->mResponse != NULL) {
            NHTTPi_free(request->mResponse);
        }
        NHTTPi_free(request);
    }
    return NULL;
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

// TODO: finds a field of the header. Returns the size of its value and gives its position, -1 without the field.
// Returns 0 without writing *position when the colon is the last character of the header.
s32 fn_802F974C(const NHTTPResponse *response, const char *name, s32 *position) {
    s32 colon;
    s32 lineEndSize = 0;
    s32 start = NHTTPi_findNextLineHdrRecvBuf(response, UNK802F974C_START, response->mHeaderSize, &colon, &lineEndSize);
    while (start > 0) {
        s32 next = NHTTPi_findNextLineHdrRecvBuf(response, start, response->mHeaderSize, &colon, &lineEndSize);
        if (colon > 0 && fn_802F8908(response, start, colon, name, '\0') == 0) {
            if (colon + 1 < response->mHeaderSize) {
                s32 end;
                s32 result =
                    NHTTPi_findNextLineHdrRecvBuf(response, colon + 1, response->mHeaderSize, NULL, &lineEndSize);
                if (result <= 0) {
                    end = response->mHeaderSize;
                } else if (result < lineEndSize) {
                    return -1;
                } else {
                    end = result - lineEndSize;
                }
                s32 value = NHTTPi_skipSpaceHdrRecvBuf(response, colon + 1, end);
                if (value < 0) {
                    value = end;
                }
                *position = value;
                return end - value;
            }
            return 0;
        }
        start = next;
    }
    return -1;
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
        SSLShutdown(request->mSslId);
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
    request->mSslId = SSLNew(request->mVerifyOption, request->mHostName);
    if (request->_C8 == 1) {
        fn_80300964(request->mSslId);
    } else if (request->mClientCert != NULL && request->mPrivateKey != NULL) {
        SSLSetClientCert(request->mSslId,
                         request->mClientCert,
                         request->mClientCertSize,
                         request->mPrivateKey,
                         request->mPrivateKeySize);
    }
    if (request->mRootCA != NULL) {
        SSLSetRootCA(request->mSslId, request->mRootCA, request->mRootCASize);
    } else {
        fn_80300B58(request->mSslId);
    }
    if (SSLConnect(request->mSslId, socket) < -1) {
        return UNK802F9978_FAILED;
    }
    while (!isDone) {
        Unk802FEB18 *connection = NHTTPi_Request2Connection(lock, request);
        s32 result = SSLDoHandshake(request->mSslId);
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

// TODO: receives data. The parts of dest that are not aligned to 32 bytes go through an aligned buffer.
s32 fn_802F9B80(s32 socket, char *dest, s32 size, s32 flags) {
    char buffer[DEFAULT_ALIGN] ALIGN32;
    u32 chunkSize = (u32)dest % DEFAULT_ALIGN ? DEFAULT_ALIGN - (u32)dest % DEFAULT_ALIGN : 0;
    s32 total = 0;
    s32 received;
    NHTTPi_memclr(buffer, sizeof(buffer));
    if (chunkSize != 0) {
        if (chunkSize > size) {
            chunkSize = size;
        }
        received = SORecv(socket, buffer, chunkSize, flags);
        if (received > 0) {
            total = received;
            NHTTPi_memcpy(dest, buffer, received);
            if (received < chunkSize) {
                return total;
            }
            dest += received;
            size -= received;
        } else {
            return received;
        }
    }
    if (size > 0) {
        u32 middleSize = size & ~(DEFAULT_ALIGN - 1);
        if (middleSize != 0) {
            received = SORecv(socket, dest, middleSize, flags);
            if (received > 0) {
                total += received;
                if (received < middleSize) {
                    return total;
                }
                dest += received;
                size -= received;
            } else {
                if (total > 0) {
                    return total;
                }
                return received;
            }
        }
    }
    if (size > 0) {
        u32 endSize = size & (DEFAULT_ALIGN - 1);
        if (endSize != 0) {
            NHTTPi_memclr(buffer, sizeof(buffer));
            received = SORecv(socket, buffer, endSize, flags);
            if (received > 0) {
                total += received;
                NHTTPi_memcpy(dest, buffer, received);
            } else {
                if (total > 0) {
                    return total;
                }
                return received;
            }
        }
    }
    return total;
}

// TODO: receives data, through SSL when mSslId is set. The three errors UNK802F9D24 return 0.
s32 fn_802F9D24(const NHTTPRequest *request, s32 socket, char *dest, s32 size, s32 flags) {
    s32 received;
    if (request->mSslId > 0) {
        received = SSLRead(request->mSslId, dest, size);
    } else {
        received = fn_802F9B80(socket, dest, size, flags);
    }
    if (received < 0) {
        if (request->mIsCanceled) {
            return UNK802F9978_CANCELED;
        }
        if (request->mSslId > 0) {
            if (received == UNK802F9D24_SSL_7 || received == UNK802F9D24_SSL_6) {
                return 0;
            }
        } else if (received == UNK802F9D24_SOCKET_56) {
            return 0;
        }
        return UNK802F9978_FAILED;
    }
    return received;
}

// Sends data. The parts that are not aligned to 32 bytes go through an aligned buffer.
s32 NHTTPi_SocSend_sub(s32 socket, const char *data, s32 size, s32 flags) {
    char buffer[DEFAULT_ALIGN] ALIGN32;
    u32 chunkSize = (u32)data % DEFAULT_ALIGN ? DEFAULT_ALIGN - (u32)data % DEFAULT_ALIGN : 0;
    s32 total = 0;
    s32 sent;
    NHTTPi_memclr(buffer, sizeof(buffer));
    if (chunkSize != 0) {
        if (chunkSize > size) {
            chunkSize = size;
        }
        NHTTPi_memcpy(buffer, data, chunkSize);
        sent = SOSend(socket, buffer, chunkSize, flags);
        if (sent > 0) {
            total = sent;
            if (sent < chunkSize) {
                return sent;
            }
            data += sent;
            size -= sent;
        } else {
            return sent;
        }
    }
    if (size > 0) {
        u32 middleSize = size & ~(DEFAULT_ALIGN - 1);
        if (middleSize != 0) {
            sent = SOSend(socket, data, middleSize, flags);
            if (sent > 0) {
                total += sent;
                if (sent < middleSize) {
                    return total;
                }
                data += sent;
                size -= sent;
            } else {
                if (total > 0) {
                    return total;
                }
                return sent;
            }
        }
    }
    if (size > 0) {
        u32 endSize = size & (DEFAULT_ALIGN - 1);
        if (endSize != 0) {
            NHTTPi_memclr(buffer, sizeof(buffer));
            NHTTPi_memcpy(buffer, data, endSize);
            sent = SOSend(socket, buffer, endSize, flags);
            if (sent > 0) {
                total += sent;
            } else {
                if (total > 0) {
                    return total;
                }
                return sent;
            }
        }
    }
    return total;
}

// Sends data, through SSL when mSslId is set. The three errors UNK802F9D24 return 0.
s32 NHTTPi_SocSend(const NHTTPRequest *request, s32 socket, const char *data, s32 size, s32 flags) {
    s32 sent;
    if (request->mSslId > 0) {
        sent = SSLWrite(request->mSslId, data, size);
    } else {
        sent = NHTTPi_SocSend_sub(socket, data, size, flags);
    }
    if (sent < 0) {
        if (request->mIsCanceled) {
            return UNK802F9978_CANCELED;
        }
        if (request->mSslId > 0) {
            if (sent == UNK802F9D24_SSL_7 || sent == UNK802F9D24_SSL_6) {
                return 0;
            }
        } else if (sent == UNK802F9D24_SOCKET_56) {
            return 0;
        }
        return UNK802F9978_FAILED;
    }
    return sent;
}

void NHTTPi_SocCancel(Unk802FFEEC *lock, NHTTPRequest *, s32 socket) {
    NHTTPi_lockReqList(lock);
    if (socket >= 0) {
        SOShutdown(socket, 2);
    }
    NHTTPi_unlockReqList(lock);
}

u32 NHTTPi_resolveHostname(NHTTPRequest *request, const char *name) {
    u32 address = 0;
    SOAddrInfo *info;
    if (SOGetAddrInfo(name, NULL, NULL, &info) == 0) {
        NHTTPi_memcpy(&address, &static_cast<SOSockAddrIn *>(info->addr)->addr, sizeof(address));
        SOFreeAddrInfo(info);
    } else {
        address = 0;
    }
    return address;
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

// Size of the text once NHTTPi_encodeUrlChar has encoded each character.
s32 NHTTPi_getUrlEncodedSize(const char *text) {
    s32 size = 0;
    for (char c = *text++; c != '\0'; c = *text++) {
        if ((c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || c == ' ') {
            size++;
        } else {
            size += 3;
        }
    }
    return size;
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

static inline char toLower(char c) {
    return (c >= 'A') & (c <= 'Z') ? c + ('a' - 'A') : c;
}

// Reads a hexadecimal number of at most 31 bits. -1 when it is not valid.
s32 NHTTPi_strToHex(const char *text, s32 size) {
    if (size > 8) {
        return -1;
    }
    if (size == 8 & *text > '7') {
        return -1;
    }
    s32 value = 0;
    BOOL hasDigit = FALSE;
    for (s32 i = 0; i < size; i++) {
        char c = toLower(text[i]);
        if (c >= '0' && c <= '9') {
            value = (value << 4) + c - '0';
            hasDigit = TRUE;
        } else if (c >= 'a' && c <= 'f') {
            value = (value << 4) + c - 'a' + 10;
            hasDigit = TRUE;
        } else if (hasDigit && (c == ' ' || c == '\0')) {
            break;
        } else if (hasDigit || c != ' ') {
            return -1;
        }
    }
    return value;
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

// Writes the value in decimal, without a terminator, and returns the number of digits.
s32 NHTTPi_intToStr(char *dest, u32 value) {
    u32 divisors[] = {1000000000, 100000000, 10000000, 1000000, 100000, 10000, 1000, 100, 10};
    s32 i;
    BOOL hasDigit;
    s32 size;
    size = 0;
    hasDigit = FALSE;
    for (i = 0; i < ARRAY_LENGTH(divisors); i++) {
        if (value >= divisors[i]) {
            u32 digit = value / divisors[i];
            value %= divisors[i];
            dest[size++] = digit + '0';
            hasDigit = TRUE;
        } else if (hasDigit) {
            dest[size++] = '0';
        }
    }
    dest[size] = value + '0';
    return size + 1;
}

// Reads a decimal number and skips the other characters. -1 without a digit or with more than 9 of them.
s32 NHTTPi_strtonum(const char *text, u32 size) {
    char c;
    s32 value;
    s32 count;
    count = 0;
    value = 0;
    for (; size != 0; size--, text++) {
        c = *text;
        if (c != ' ' && (c >= '0') & (c <= '9')) {
            value = value * 10 + c - '0';
            count++;
            if (count > 9) {
                return -1;
            }
        }
    }
    return count != 0 ? value : -1;
}

// TODO: 0 when the pattern is in the text, -1 when it is not.
s32 fn_802FA7C8(const char *text, s32 size, const char *pattern, s32 patternSize) {
    if (size < patternSize) {
        return -1;
    }
    for (s32 i = 0; i < size - patternSize + 1; i++) {
        if (pattern[0] == text[i]) {
            const char *candidate = &text[i];
            s32 j;
            for (j = 1; j < patternSize; j++) {
                if (candidate[j] != pattern[j]) {
                    break;
                }
            }
            if (j == patternSize) {
                return 0;
            }
        }
    }
    return -1;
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

// Collects data in a buffer of 256 bytes and sends the buffer when it is full.
static s32 NHTTPi_SaveBuf(NHTTPRequest *request, char *buffer, s32 socket, s32 *used, const char *data, s32 size) {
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

// Asks the callback of the request for all the parts of the body and adds up their sizes.
static BOOL
NHTTPi_GetPostContentlength(Unk802FFEEC *lock, NHTTPRequest *request, const char *name, s32 *length, s32 encoding) {
    u32 position = 0;
    Unk802FEB18 *connection = NHTTPi_Request2Connection(lock, request);
    if (connection == NULL) {
        return FALSE;
    }
    connection->mPostData = NULL;
    while (TRUE) {
        if (request->mIsCanceled) {
            return FALSE;
        }
        connection->mPostDataSize = 0;
        if (NHTTPi_PostSendCallback(lock, connection, name, position) < 0) {
            return FALSE;
        }
        const char *data = connection->mPostData;
        u32 size = connection->mPostDataSize;
        if (size == 0) {
            break;
        }
        if (data == NULL) {
            return FALSE;
        }
        position += size;
        switch (encoding) {
            case UNK802FAC18_RAW:
            case UNK802FAC18_MULTIPART:   *length += size; break;
            case UNK802FAC18_URL_ENCODED: *length += NHTTPi_getUrlEncodedSize2(data, size); break;
        }
    }
    return TRUE;
}

// Asks the callback of the request for each part of the body and sends it.
static s32 NHTTPi_SendPostData(
    Unk802FFEEC *lock, NHTTPRequest *request, char *buffer, const char *name, s32 socket, s32 *used, s32 encoding) {
    u32 position = 0;
    u32 size;
    u32 i;
    Unk802FEB18 *connection = NHTTPi_Request2Connection(lock, request);
    if (connection == NULL) {
        return UNK802FAD1C_NO_DATA;
    }
    connection->mPostData = NULL;
    while (TRUE) {
        if (request->mIsCanceled) {
            return UNK802FAD1C_NO_DATA;
        }
        connection->mPostDataSize = 0;
        if (NHTTPi_PostSendCallback(lock, connection, name, position) < 0) {
            return UNK802FAD1C_NO_DATA;
        }
        size = connection->mPostDataSize;
        const char *data = connection->mPostData;
        if (size == 0) {
            break;
        }
        if (data == NULL) {
            return UNK802FAD1C_NO_DATA;
        }
        position += size;
        switch (encoding) {
            case UNK802FAC18_RAW:
            case UNK802FAC18_MULTIPART: {
                s32 sent = NHTTPi_SaveBuf(request, buffer, socket, used, data, size);
                if (sent < 0) {
                    return UNK802FAD1C_FAILED;
                }
                if (sent == 0) {
                    return UNK802FAD1C_CLOSED;
                }
                break;
            }
            case UNK802FAC18_URL_ENCODED:
                for (i = 0; i < size; i++) {
                    char encoded[3];
                    NHTTPi_memclr(encoded, sizeof(encoded));
                    s32 sent =
                        NHTTPi_SaveBuf(request, buffer, socket, used, encoded, NHTTPi_encodeUrlChar(encoded, data[i]));
                    if (sent < 0) {
                        return UNK802FAD1C_FAILED;
                    }
                    if (sent == 0) {
                        return UNK802FAD1C_CLOSED;
                    }
                }
                break;
        }
    }
    return UNK802FAD1C_SENT;
}

// Asks for a new buffer when the buffer of the response is full or missing. Returns whether there is room.
static BOOL NHTTPi_BufFull(Unk802FFEEC *lock, NHTTPResponse *response) {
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

static inline s32 NHTTPi_SendData(Unk802FE914 *work, const char *data, s32 size) {
    Unk8057AAE0 *library = NHTTPi_GetSystemInfoP();
    Unk802FFED0 *common = NHTTPi_GetBgnEndInfoP(library);
    Unk802FFEE4 *thread = NHTTPi_GetThreadInfoP(library);
    Unk802FFEDC *current = NHTTPi_GetReqInfoP(library);
    s32 sent =
        NHTTPi_SaveBuf(current->mCurrent->mRequest, thread->mBuffer, common->mSocket, &work->mBufferUsed, data, size);
    if (sent < 0) {
        return UNK802FAD1C_FAILED;
    }
    if (sent == 0) {
        return UNK802FAD1C_CLOSED;
    }
    return UNK802FAD1C_SENT;
}

// TODO: receives the response of the proxy to "CONNECT ". Returns whether its result code is 200.
BOOL fn_802FB714(Unk802FE914 *) {
    Unk8057AAE0 *library = NHTTPi_GetSystemInfoP();
    Unk802FFEDC *current = NHTTPi_GetReqInfoP(library);
    Unk802FFEE4 *thread = NHTTPi_GetThreadInfoP(library);
    Unk802FFED0 *common = NHTTPi_GetBgnEndInfoP(library);
    char *buffer = thread->mBuffer;
    NHTTPRequest *request = current->mCurrent->mRequest;
    NHTTPResponse *response = request->mResponse;
    BOOL isConnected = FALSE;
    s32 size = 0;
    char header[512];
    while (TRUE) {
        s32 received = fn_802F9D24(request, common->mSocket, &header[size], sizeof(header) - size, 0);
        size += received;
        response->mResultCode = NHTTPi_strToInt(&header[9], 3);
        if (NHTTPi_strnicmp(header, "HTTP/", 5) == 0 && header[8] == ' ' && response->mResultCode == 200) {
            isConnected = TRUE;
        }
        s32 i = 0;
        BOOL isComplete = FALSE;
        for (; i < size; i++) {
            if (i > 1 && header[i - 1] == '\r' && header[i] == '\r') {
                isComplete = TRUE;
            } else if (i > 1 && header[i - 1] == '\n' && header[i] == '\n') {
                isComplete = TRUE;
            } else if (i > 3 && header[i - 3] == '\r' && header[i - 2] == '\n' && header[i - 1] == '\r' &&
                       header[i] == '\n') {
                isComplete = TRUE;
            }
        }
        if (isComplete) {
            return isConnected != FALSE;
        }
        if (received < 0) {
            return FALSE;
        }
        if (size >= (s32)sizeof(header)) {
            s32 result = fn_802F9D24(request, common->mSocket, buffer, 1, 0);
            if (result < 0) {
                return FALSE;
            }
            if (result != 0) {
                return FALSE;
            }
        }
    }
}

// TODO: sends the headers of the request and frees them.
s32 fn_802FB8F8(Unk802FE914 *work) {
    NHTTPRequest *request = NHTTPi_GetReqInfoP(NHTTPi_GetSystemInfoP())->mCurrent->mRequest;
    s32 result;
    for (Unk802F7E94 *header = NHTTPi_getHdrFromList(&request->mHeaders); header != NULL;
         header = NHTTPi_getHdrFromList(&request->mHeaders)) {
        if ((result = NHTTPi_SendData(work, header->mName, NHTTPi_strlen(header->mName))) != UNK802FAD1C_SENT) {
            return result;
        }
        if ((result = NHTTPi_SendData(work, ": ", 2)) != UNK802FAD1C_SENT) {
            return result;
        }
        if ((result = NHTTPi_SendData(work, header->mValue, NHTTPi_strlen(header->mValue))) != UNK802FAD1C_SENT) {
            return result;
        }
        if ((result = NHTTPi_SendData(work, "\r\n", 2)) != UNK802FAD1C_SENT) {
            return result;
        }
        NHTTPi_free(header);
    }
    return UNK802FAD1C_SENT;
}

// TODO: sends the content length and the raw body of the request.
s32 fn_802FBB50(Unk802FE914 *work) {
    Unk8057AAE0 *library = NHTTPi_GetSystemInfoP();
    Unk802FFEEC *lock = NHTTPi_GetMutexInfoP(library);
    NHTTPRequest *request = NHTTPi_GetReqInfoP(library)->mCurrent->mRequest;
    Unk802FFEE4 *thread = NHTTPi_GetThreadInfoP(library);
    Unk802FFED0 *common = NHTTPi_GetBgnEndInfoP(library);
    s32 contentLength = 0;
    char *buffer = thread->mBuffer;
    char text[12];
    s32 result;
    if (request->mPostData == NULL) {
        if (!NHTTPi_GetPostContentlength(lock, request, NULL, &contentLength, UNK802FAC18_RAW)) {
            return UNK802FAD1C_NO_DATA;
        }
    } else {
        contentLength = request->mPostDataSize;
    }
    s32 textSize = NHTTPi_intToStr(text, contentLength);
    if ((result = NHTTPi_SendData(work, "Content-Length: ", 16)) != UNK802FAD1C_SENT) {
        return result;
    }
    if ((result = NHTTPi_SendData(work, text, textSize)) != UNK802FAD1C_SENT) {
        return result;
    }
    if ((result = NHTTPi_SendData(work, "\r\n", 2)) != UNK802FAD1C_SENT) {
        return result;
    }
    if ((result = NHTTPi_SendData(work, "\r\n", 2)) != UNK802FAD1C_SENT) {
        return result;
    }
    if (request->mPostData == NULL) {
        if ((result = NHTTPi_SendPostData(lock,
                                          request,
                                          buffer,
                                          NULL,
                                          common->mSocket,
                                          &work->mBufferUsed,
                                          UNK802FAC18_RAW)) != UNK802FAD1C_SENT) {
            return result;
        }
    } else {
        if ((result = NHTTPi_SendData(work, request->mPostData, request->mPostDataSize)) != UNK802FAD1C_SENT) {
            return result;
        }
    }
    return UNK802FAD1C_SENT;
}

// TODO: sends the content type, the content length and the fields of the request in URL encoding.
s32 fn_802FC850(Unk802FE914 *work) {
    Unk8057AAE0 *library = NHTTPi_GetSystemInfoP();
    Unk802FFEEC *lock = NHTTPi_GetMutexInfoP(library);
    NHTTPRequest *request = NHTTPi_GetReqInfoP(library)->mCurrent->mRequest;
    Unk802FFEE4 *thread = NHTTPi_GetThreadInfoP(library);
    Unk802FFED0 *common = NHTTPi_GetBgnEndInfoP(library);
    s32 contentLength = 0;
    char *buffer = thread->mBuffer;
    char text[12];
    s32 result;
    s32 encodedSize;
    s32 i;
    Unk802F7E94 *entry;
    for (entry = request->mPostFields; entry != NULL; entry = entry->mNext) {
        contentLength += NHTTPi_getUrlEncodedSize(entry->mName);
        contentLength++;
        if (entry->mValue == NULL) {
            if (!NHTTPi_GetPostContentlength(lock, request, entry->mName, &contentLength, UNK802FAC18_URL_ENCODED)) {
                return UNK802FAD1C_NO_DATA;
            }
        } else {
            contentLength += NHTTPi_getUrlEncodedSize(entry->mValue);
        }
        if (entry == request->mPostFields->mPrev) {
            break;
        }
        contentLength++;
    }
    s32 textSize = NHTTPi_intToStr(text, contentLength);
    if ((result = NHTTPi_SendData(work, lbl_803FE1BC, 49)) != UNK802FAD1C_SENT) {
        return result;
    }
    if ((result = NHTTPi_SendData(work, "Content-Length: ", 16)) != UNK802FAD1C_SENT) {
        return result;
    }
    if ((result = NHTTPi_SendData(work, text, textSize)) != UNK802FAD1C_SENT) {
        return result;
    }
    if ((result = NHTTPi_SendData(work, "\r\n", 2)) != UNK802FAD1C_SENT) {
        return result;
    }
    if ((result = NHTTPi_SendData(work, "\r\n", 2)) != UNK802FAD1C_SENT) {
        return result;
    }
    for (entry = request->mPostFields; entry != NULL; entry = entry->mNext) {
        for (i = 0; entry->mName[i] != '\0'; i++) {
            encodedSize = NHTTPi_encodeUrlChar(text, entry->mName[i]);
            if ((result = NHTTPi_SendData(work, text, encodedSize)) != UNK802FAD1C_SENT) {
                return result;
            }
        }
        if ((result = NHTTPi_SendData(work, "=", 1)) != UNK802FAD1C_SENT) {
            return result;
        }
        if (entry->mValue == NULL) {
            if ((result = NHTTPi_SendPostData(lock,
                                              request,
                                              buffer,
                                              entry->mName,
                                              common->mSocket,
                                              &work->mBufferUsed,
                                              UNK802FAC18_URL_ENCODED)) != UNK802FAD1C_SENT) {
                return result;
            }
        } else {
            for (i = 0; entry->mValue[i] != '\0'; i++) {
                encodedSize = NHTTPi_encodeUrlChar(text, entry->mValue[i]);
                if ((result = NHTTPi_SendData(work, text, encodedSize)) != UNK802FAD1C_SENT) {
                    return result;
                }
            }
        }
        if (entry == request->mPostFields->mPrev) {
            break;
        }
        if ((result = NHTTPi_SendData(work, "&", 1)) != UNK802FAD1C_SENT) {
            return result;
        }
    }
    return UNK802FAD1C_SENT;
}

// Ends the current request: frees it, sets its result and calls the callback of the connection.
static void NHTTPi_ThreadReqEnd(Unk802FE914 *work) {
    Unk8057AAE0 *library = NHTTPi_GetSystemInfoP();
    Unk802FFED0 *common = NHTTPi_GetBgnEndInfoP(library);
    Unk802FFEDC *current = NHTTPi_GetReqInfoP(library);
    Unk802FFEEC *lock = NHTTPi_GetMutexInfoP(library);
    NHTTPRequest *request = current->mCurrent->mRequest;
    NHTTPResponse *response = request->mResponse;
    Unk802FEB18 *connection = NHTTPi_Request2Connection(lock, request);
    if (request->mIsCanceled) {
        work->mError = NHTTP_ERROR_CANCELED;
        work->mIsKeepAlive = FALSE;
    }
    if (!work->mIsKeepAlive && common->mSocket >= 0) {
        if (NHTTPi_SocClose(lock, request, common->mSocket) < 0) {
            work->mError = NHTTP_ERROR_REVOLUTIONWIFI;
        }
        common->mSocket = -1;
    }
    if (work->mError == NHTTP_ERROR_NONE) {
        response->_10 = TRUE;
    } else {
        response->_10 = FALSE;
        NHTTPi_SetError(common, work->mError);
        if (response->mBuffer == work->mDiscardBuffer) {
            response->mBuffer = NULL;
            response->mBufferSize = 0;
        }
    }
    if (connection != NULL) {
        connection->mError = work->mError;
    }
    NHTTPi_lockReqList(lock);
    NHTTPi_free(current->mCurrent);
    current->mCurrent = NULL;
    NHTTPi_unlockReqList(lock);
    NHTTPi_destroyRequestObject(lock, request);
    if (connection != NULL && response->_10) {
        connection->_0 = 5;
    }
    NHTTPi_CompleteCallback(lock, connection);
    if (connection != NULL) {
        OSSignalCond(&connection->mCond);
    }
}

// Takes the next request of the queue. Without one the thread sleeps.
static BOOL NHTTPi_ThreadExecReqQueue(Unk802FE914 *work) {
    Unk8057AAE0 *library = NHTTPi_GetSystemInfoP();
    Unk802FFEEC *lock = NHTTPi_GetMutexInfoP(library);
    NHTTPi_lockReqList(lock);
    Unk802F81B4 *entry = NHTTPi_getReqFromReqQueue(NHTTPi_GetListInfoP(library));
    if (entry != NULL) {
        Unk802FFEDC *current = NHTTPi_GetReqInfoP(library);
        work->mId = entry->mId;
        current->mCurrent = entry;
    } else {
        work->mId = -1;
    }
    NHTTPi_unlockReqList(lock);
    if (work->mId < 0) {
        NHTTPi_idleCommThread(NHTTPi_GetThreadInfoP(library));
        return FALSE;
    }
    return TRUE;
}

// Sets the address and the port to connect to: those of the proxy when the request has one.
static BOOL NHTTPi_ThreadHostAddrProc(Unk802FE914 *work) {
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
        work->mIsKeepAlive = FALSE;
    }
    work->mLastAddress = work->mAddress;
    work->mLastPort = work->mPort;
    return TRUE;
}

// TODO: opens the socket and connects it, unless the connection is kept.
BOOL fn_802FD1B0(Unk802FE914 *work) {
    Unk8057AAE0 *library = NHTTPi_GetSystemInfoP();
    Unk802FFED0 *common = NHTTPi_GetBgnEndInfoP(library);
    Unk802FFEDC *current = NHTTPi_GetReqInfoP(library);
    NHTTPRequest *request = current->mCurrent->mRequest;
    Unk802FFEEC *lock = NHTTPi_GetMutexInfoP(library);
    if (!work->mIsKeepAlive) {
        if (common->mSocket >= 0 && NHTTPi_SocClose(lock, request, common->mSocket) < 0) {
            common->mSocket = -1;
            work->mError = NHTTP_ERROR_REVOLUTIONWIFI;
            return FALSE;
        }
        common->mSocket = NHTTPi_SocOpen(request);
        if (common->mSocket < 0) {
            work->mError = NHTTP_ERROR_SOCKET;
            return FALSE;
        }
        NHTTPi_lockReqList(lock);
        current->mCurrent->mSocket = common->mSocket;
        NHTTPi_unlockReqList(lock);
        if (request->mIsCanceled) {
            return FALSE;
        }
        if (NHTTPi_SocConnect(common, lock, request, common->mSocket, work->mAddress, work->mPort) < 0) {
            if (request->mHasProxy) {
                work->mError = NHTTP_ERROR_CONNECT_PROXY;
                work->mLastAddress = work->mAddress;
                return FALSE;
            }
            if (NHTTPi_GetSSLError(common) != 0) {
                work->mError = NHTTP_ERROR_SSL;
                return FALSE;
            }
            work->mError = NHTTP_ERROR_CONNECT;
            return FALSE;
        }
    } else {
        NHTTPi_lockReqList(lock);
        current->mCurrent->mSocket = common->mSocket;
        NHTTPi_unlockReqList(lock);
    }
    return TRUE;
}

// TODO: with "https://" and a proxy, asks the proxy for the connection and starts SSL.
s32 fn_802FD338(Unk802FE914 *work) {
    Unk8057AAE0 *library = NHTTPi_GetSystemInfoP();
    Unk802FFED0 *common = NHTTPi_GetBgnEndInfoP(library);
    Unk802FFEDC *current = NHTTPi_GetReqInfoP(library);
    Unk802FFEEC *lock = NHTTPi_GetMutexInfoP(library);
    NHTTPRequest *request = current->mCurrent->mRequest;
    work->mError = NHTTP_ERROR_REVOLUTIONWIFI;
    if (request->mIsHttps && request->mHasProxy) {
        s32 result = fn_802FAF78(work);
        if (result != UNK802FAD1C_SENT) {
            return result;
        }
        if (!fn_802FB714(work)) {
            return UNK802FAD1C_FAILED;
        }
        if (fn_802F9A38(common, lock, request, common->mSocket) != 0) {
            if (NHTTPi_GetSSLError(common) != 0) {
                work->mError = NHTTP_ERROR_SSL;
            }
            return UNK802FAD1C_FAILED;
        }
    }
    return UNK802FAD1C_SENT;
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

static inline s32 skipLine(NHTTPRequest *request, s32 socket) {
    s32 index;
    s32 size = 0;
    char lastBytes[2];
    lastBytes[0] = '\0';
    lastBytes[1] = '\0';
    for (index = 0; lastBytes[index & 1] != '\r' || lastBytes[(index - 1) & 1] != '\n'; index++) {
        s32 received = fn_802F9D24(request, socket, &lastBytes[index & 1], 1, 0);
        if (received <= 0) {
            return received;
        }
        size += received;
    }
    return size;
}

// When the buffer of the response is full, the rest is received in mDiscardBuffer.
static inline void checkBuffer(Unk802FE914 *work, Unk802FFEEC *lock, NHTTPResponse *response) {
    if (!NHTTPi_BufFull(lock, response)) {
        work->mError = NHTTP_ERROR_BUFFULL;
        response->mBuffer = work->mDiscardBuffer;
        response->mBufferSize = sizeof(work->mDiscardBuffer);
    }
}

// TODO: receives the body of the response.
BOOL fn_802FE34C(Unk802FE914 *work) {
    Unk8057AAE0 *library = NHTTPi_GetSystemInfoP();
    NHTTPRequest *request = NHTTPi_GetReqInfoP(library)->mCurrent->mRequest;
    NHTTPResponse *response = request->mResponse;
    Unk802FFED0 *common = NHTTPi_GetBgnEndInfoP(library);
    Unk802FFEEC *lock = NHTTPi_GetMutexInfoP(library);
    Unk802FEB18 *connection = NHTTPi_Request2Connection(lock, request);
    char *buffer = NHTTPi_GetThreadInfoP(library)->mBuffer;
    s32 received;
    // These responses have no body.
    if (request->mMethod == UNK802F8CC0_HEAD || response->mResultCode == 204 || response->mResultCode == 304 ||
        (response->mResultCode >= 100 && response->mResultCode < 200)) {
        return TRUE;
    }
    NHTTPi_SetVirtualContentLength(connection, 0);
    if (connection != NULL) {
        connection->_0 = 4;
    }
    if (work->mContentLength >= 0) {
        NHTTPi_SetVirtualContentLength(connection, work->mContentLength);
        while (work->mContentLength > 0) {
            if (work->mError != NHTTP_ERROR_BUFFULL) {
                checkBuffer(work, lock, response);
            }
            if (work->mError == NHTTP_ERROR_BUFFULL) {
                received = NHTTPi_RecvBufN(request, common->mSocket, 0, work->mContentLength, 0);
            } else {
                received = NHTTPi_RecvBufN(request, common->mSocket, response->mBodySize, work->mContentLength, 0);
            }
            if (received < 0) {
                return FALSE;
            }
            if (received == 0) {
                break;
            }
            if (work->mError != NHTTP_ERROR_BUFFULL) {
                response->mBodySize += received;
                response->_8 += received;
            }
            work->mContentLength -= received;
        }
        if (work->mError != NHTTP_ERROR_BUFFULL) {
            if (work->mContentLength != 0) {
                work->mError = NHTTPi_isRecvBufFull(response, response->mBodySize) ? NHTTP_ERROR_BUFFULL :
                                                                                     NHTTP_ERROR_REVOLUTIONWIFI;
            } else {
                work->mError = NHTTP_ERROR_NONE;
            }
        }
    } else {
        work->mError = NHTTP_ERROR_REVOLUTIONWIFI;
        if (work->mIsChunked) {
            s32 chunkSize = -1;
            char lastBytes[2];
            while (TRUE) {
                lastBytes[0] = '\0';
                lastBytes[1] = '\0';
                for (work->mPosition = 0; work->mPosition < UNK802FAB38_BUFFER_SIZE; work->mPosition++) {
                    if (fn_802F9D24(request, common->mSocket, buffer + work->mPosition, 1, 0) < 0) {
                        return FALSE;
                    }
                    s32 position = work->mPosition;
                    lastBytes[position & 1] = buffer[position];
                    if (lastBytes[position & 1] == ';' ||
                        (lastBytes[position & 1] == '\n' && lastBytes[(position - 1) & 1] == '\r')) {
                        if (lastBytes[position & 1] == '\n') {
                            position--;
                        } else if (skipLine(request, common->mSocket) <= 0) {
                            return FALSE;
                        }
                        if (position == 0) {
                            return FALSE;
                        }
                        chunkSize = NHTTPi_strToHex(buffer, position);
                        if (chunkSize < 0) {
                            return FALSE;
                        }
                        break;
                    }
                }
                if (work->mPosition == UNK802FAB38_BUFFER_SIZE) {
                    work->mError = NHTTP_ERROR_HTTPPARSE;
                    return FALSE;
                }
                if (chunkSize <= 0) {
                    break;
                }
                NHTTPi_SetVirtualContentLength(connection, chunkSize);
                while (chunkSize > 0) {
                    if (work->mError != NHTTP_ERROR_BUFFULL) {
                        checkBuffer(work, lock, response);
                    }
                    if (work->mError == NHTTP_ERROR_BUFFULL) {
                        received = NHTTPi_RecvBufN(request, common->mSocket, 0, chunkSize, 0);
                    } else {
                        received = NHTTPi_RecvBufN(request, common->mSocket, response->mBodySize, chunkSize, 0);
                    }
                    if (received <= 0) {
                        return FALSE;
                    }
                    response->mBodySize += received;
                    response->_8 += received;
                    chunkSize -= received;
                    if (chunkSize == 0 && fn_802F9D24(request, common->mSocket, buffer, 2, 0) <= 0) {
                        return FALSE;
                    }
                }
            }
            skipLine(request, common->mSocket);
            work->mError = NHTTP_ERROR_NONE;
        } else {
            while (TRUE) {
                checkBuffer(work, lock, response);
                if (work->mError == NHTTP_ERROR_BUFFULL) {
                    received = NHTTPi_RecvBuf(request, common->mSocket, 0, 0);
                } else {
                    received = NHTTPi_RecvBuf(request, common->mSocket, response->mBodySize, 0);
                }
                if (received < 0) {
                    return FALSE;
                }
                if (received == 0) {
                    if (work->mError != NHTTP_ERROR_BUFFULL) {
                        work->mError = NHTTP_ERROR_NONE;
                    }
                    break;
                }
                response->mBodySize += received;
                response->_8 += received;
            }
        }
    }
    connection = NHTTPi_Response2Connection(lock, response);
    if (work->mError == NHTTP_ERROR_NONE && connection != NULL) {
        NHTTPi_ReceivedCallback(lock, connection);
    }
    return TRUE;
}

void NHTTPi_CommThreadProcMain() {
    Unk8057AAE0 *library = NHTTPi_GetSystemInfoP();
    Unk802FFED0 *common = NHTTPi_GetBgnEndInfoP(library);
    Unk802FFEDC *current = NHTTPi_GetReqInfoP(library);
    Unk802FE914 work;
    work.mId = -1;
    NHTTPi_memclr(work.mHostName, sizeof(work.mHostName));
    NHTTPi_memclr(work.mDiscardBuffer, sizeof(work.mDiscardBuffer));
    work.mAddress = -1;
    work.mLastAddress = -1;
    work.mBufferUsed = 0;
    work.mIsKeepAlive = FALSE;
    work.mIsChunked = FALSE;
    work.mIsRetry = FALSE;
    work.mContentLength = 0;
    work.mError = NHTTP_ERROR_NONE;
    while (!common->mIsThreadStopped) {
        if (!work.mIsRetry) {
            if (!NHTTPi_ThreadExecReqQueue(&work)) {
                continue;
            }
            if (current->mCurrent->mRequest->mIsCanceled) {
                NHTTPi_ThreadReqEnd(&work);
                continue;
            }
            if (!NHTTPi_ThreadHostAddrProc(&work)) {
                NHTTPi_ThreadReqEnd(&work);
                continue;
            }
        }
        if (work.mIsRetry == TRUE) {
            work.mIsRetry = FALSE;
        }
        if (!fn_802FD1B0(&work)) {
            NHTTPi_ThreadReqEnd(&work);
            continue;
        }
        switch (fn_802FD338(&work)) {
            case UNK802FAD1C_CLOSED: work.mIsRetry = TRUE; continue;
            case UNK802FAD1C_FAILED: NHTTPi_ThreadReqEnd(&work); continue;
            case UNK802FAD1C_SENT:   break;
        }
        switch (fn_802FD434(&work)) {
            case UNK802FAD1C_CLOSED:  work.mIsRetry = TRUE; continue;
            case UNK802FAD1C_FAILED:
            case UNK802FAD1C_NO_DATA: NHTTPi_ThreadReqEnd(&work); continue;
            case UNK802FAD1C_SENT:    break;
        }
        if (current->mCurrent->mRequest->mIsCanceled) {
            NHTTPi_ThreadReqEnd(&work);
            continue;
        }
        if (!fn_802FDE70(&work)) {
            NHTTPi_ThreadReqEnd(&work);
            continue;
        }
        if (!fn_802FE050(&work)) {
            NHTTPi_ThreadReqEnd(&work);
            continue;
        }
        fn_802FE34C(&work);
        NHTTPi_ThreadReqEnd(&work);
    }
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
    connection->mPostData = NULL;
    connection->mPostDataSize = 0;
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

static inline s32 callPostSend(Unk802FFEEC *lock, Unk802FEB18 *connection, Unk802FFAF8 *event) {
    if (connection != NULL) {
        NHTTPRequest *request = NHTTPi_Connection2Request(lock, connection);
        if (request != NULL) {
            Unk802FEEE0PostSend callback = request->mPostSendCallback;
            if (callback != NULL) {
                return callback(event->mName,
                                &event->mPostData,
                                &event->mPostDataSize,
                                event->mPosition,
                                NHTTPGetUserParam(connection));
            }
        }
    }
    return -1;
}

static inline s32 callResize(Unk802FFEEC *lock, Unk802FEB18 *connection, Unk802FFBE0 *event) {
    if (connection != NULL) {
        NHTTPResponse *response = NHTTPi_Connection2Response(lock, connection);
        if (response != NULL) {
            Unk802F8618Resize resize = response->mResize;
            if (resize != NULL) {
                char *buffer = event->mBuffer;
                s32 virtualContentLength = NHTTPi_GetVirtualContentLength(connection);
                event->mBuffer = resize(&buffer,
                                        &event->mBufferSize,
                                        virtualContentLength,
                                        NHTTPi_alloc,
                                        NHTTPi_free,
                                        NHTTPGetUserParam(connection));
                if (event->mBuffer != NULL && buffer != NULL) {
                    event->mBodySize = 0;
                }
            }
        }
    }
    return 0;
}

static inline s32 callRequestCallback(Unk802FFEEC *lock, Unk802FEB18 *connection) {
    if (connection != NULL) {
        NHTTPRequestCallback callback = connection->mRequestCallback;
        if (callback != NULL) {
            NHTTPResponse *response = NHTTPi_Connection2Response(lock, connection);
            if (response != NULL) {
                s32 error = NHTTPGetConnectionError(connection);
                callback(error, response, NHTTPGetUserParam(connection));
            }
        }
    }
    return 0;
}

// TODO: callback of the connections that NHTTPCreateRequestEx makes. Passes each event to the callback of the request.
s32 fn_802FEEE0(Unk802FEB18 *connection, s32 event, void *arg) {
    Unk802FFEEC *lock = NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP());
    connection = NHTTPi_GetConnection(lock, connection);
    s32 result = 0;
    switch (event) {
        case UNK802FEB18_POST_SEND:   result = callPostSend(lock, connection, static_cast<Unk802FFAF8 *>(arg)); break;
        case UNK802FEB18_BUFFER_FULL: result = callResize(lock, connection, static_cast<Unk802FFBE0 *>(arg)); break;
        case UNK802FEB18_END:         result = callRequestCallback(lock, connection); break;
    }
    return result;
}

NHTTPRequest *NHTTPCreateRequest(
    const char *url, s32 method, char *buffer, u32 bufferSize, NHTTPRequestCallback requestCallback, void *userParam) {
    return NHTTPCreateRequestEx(url, method, buffer, bufferSize, requestCallback, userParam, NULL, NULL);
}

NHTTPRequest *NHTTPCreateRequestEx(const char *url,
                                   s32 method,
                                   char *buffer,
                                   u32 bufferSize,
                                   NHTTPRequestCallback requestCallback,
                                   void *userParam,
                                   Unk802F8618Resize resize,
                                   Unk802F8618Release release) {
    Unk802FEB18 *connection = fn_802FEB18(url, method, buffer, bufferSize, fn_802FEEE0, userParam);
    NHTTPRequest *request = NULL;
    if (connection != NULL) {
        Unk8057AAE0 *library = NHTTPi_GetSystemInfoP();
        Unk802FFEEC *lock = NHTTPi_GetMutexInfoP(library);
        connection = NHTTPi_GetConnection(lock, connection);
        request = NHTTPi_Connection2Request(lock, connection);
        if (request != NULL) {
            if (request->mResponse != NULL) {
                connection->mRequestCallback = requestCallback;
                request->mResponse->mResize = resize;
                request->mResponse->mRelease = release;
                return request;
            }
            NHTTP_DestroyRequest(library, request);
            NHTTPi_OmitConnectionList(lock, connection);
            NHTTPi_free(connection);
            request = NULL;
        }
    }
    return request;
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

// TODO: sets the proxy of a request. The name and the password have at most 32 characters.
s32 fn_802FF514(void *object, const char *hostName, s32 port, const char *name, const char *password) {
    NHTTPRequest *request = NHTTPi_GetRequest(NHTTPi_GetMutexInfoP(NHTTPi_GetSystemInfoP()), object);
    if (request == NULL || hostName == NULL) {
        return -1;
    }
    s32 hostNameSize = NHTTPi_strlen(hostName);
    if (hostNameSize > (s32)sizeof(request->mProxyHostName)) {
        return -1;
    }
    NHTTPi_memcpy(request->mProxyHostName, hostName, hostNameSize);
    request->mProxyPort = port;
    if (name != NULL && password != NULL) {
        char text[UNK802FF514_NAME_SIZE * 2 + 1];
        s32 nameSize = NHTTPi_strlen(name);
        s32 passwordSize = NHTTPi_strlen(password);
        if (nameSize <= UNK802FF514_NAME_SIZE && passwordSize <= UNK802FF514_NAME_SIZE) {
            NHTTPi_memclr(text, sizeof(text));
            NHTTPi_memcpy(text, name, nameSize);
            NHTTPi_memcpy(&text[nameSize], ":", 1);
            NHTTPi_memcpy(&text[nameSize + 1], password, passwordSize);
            request->mProxyAuthorizationSize = NHTTPi_Base64Encode(request->mProxyAuthorization, text);
        } else {
            return -1;
        }
    }
    request->mHasProxy = TRUE;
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

// Imported from koopthekoopa/wii-ipl (CC0), libs/RevoEX/src/ssl/ssl_api.c; adapted to the older version in this game
static inline SSLResult SSL_read(s32 fd, SSLId i_sslId, char *o_buf, u32 i_bufSize);
static inline SSLResult SSL_write(s32 fd, SSLId i_sslId, const char *i_buf, u32 i_bufSize);
static inline u32 SSL_strnlen(const char *s, u32 n);

SSLId SSLNew(u32 i_verifyOption, const char *i_serverName) {
    s32 fd = OPEN_SSL_IOS();

    if (fd < 0) {
        return SSL_RESULT_INVALID;
    } else {
        IOSIoVector vec[MAX_IOS_VECS] ALIGN32;
        char server_name[SSL_SERVER_NAME_LENGTH];
        u32 name_len = SSL_strnlen(i_serverName, sizeof(server_name));
        SSLId ssl_id[SSL_MAX] ALIGN32;
        u32 verify_option[SSL_MAX] ALIGN32;
        s32 err;

        if (name_len == 0) {
            return SSL_RESULT_INVALID;
        }

        memset(server_name, 0, sizeof(server_name));
        if (name_len > SSL_SERVER_NAME_LENGTH) {
            name_len = SSL_SERVER_NAME_LENGTH;
        }

        memcpy(server_name, i_serverName, name_len);

        ssl_id[0] = SSL_RESULT_INVALID;
        verify_option[0] = i_verifyOption;

        vec[0].base = (u8 *)ssl_id;
        vec[0].length = sizeof(ssl_id);
        vec[1].base = (u8 *)verify_option;
        vec[1].length = sizeof(verify_option);
        vec[2].base = (u8 *)server_name;
        vec[2].length = sizeof(server_name);
        err = IOS_Ioctlv(fd, SSL_IOCTL_NEW, 1, 2, vec);

        IOS_Close(fd);

        return *(int *)vec[0].base;
    }
}

SSLResult SSLConnect(SSLId i_sslId, SSLSocket i_socket) {
    s32 fd = OPEN_SSL_IOS();

    if (fd < 0) {
        return SSL_RESULT_INVALID;
    } else {
        IOSIoVector vec[MAX_IOS_VECS] ALIGN32;
        SSLId ssl_id[SSL_MAX] ALIGN32;
        SSLSocket socket[SSL_MAX] ALIGN32;
        SSLResult result[SSL_MAX] ALIGN32;
        s32 err;

        *ssl_id = i_sslId;
        *socket = i_socket;
        *result = SSL_RESULT_INVALID;

        vec[0].base = (u8 *)result;
        vec[0].length = sizeof(result);
        vec[1].base = (u8 *)ssl_id;
        vec[1].length = sizeof(ssl_id);
        vec[2].base = (u8 *)socket;
        vec[2].length = sizeof(socket);
        err = IOS_Ioctlv(fd, SSL_IOCTL_CONNECT, 1, 2, vec);

        IOS_Close(fd);

        return *result;
    }
}

SSLResult SSLDoHandshake(SSLId i_sslId) {
    s32 fd = OPEN_SSL_IOS();

    if (fd < 0) {
        return SSL_RESULT_INVALID;
    } else {
        IOSIoVector vec[MAX_IOS_VECS] ALIGN32;
        SSLId ssl_id[SSL_MAX] ALIGN32;
        SSLResult result[SSL_MAX] ALIGN32;
        s32 err;

        *ssl_id = i_sslId;
        *result = SSL_RESULT_INVALID;

        vec[0].base = (u8 *)result;
        vec[0].length = sizeof(result);
        vec[1].base = (u8 *)ssl_id;
        vec[1].length = sizeof(ssl_id);
        err = IOS_Ioctlv(fd, SSL_IOCTL_DO_HANDSHAKE, 1, 1, vec);

        IOS_Close(fd);

        return *result;
    }
}

SSLResult SSLRead(SSLId i_sslId, char *o_buf, u32 i_bufSize) {
    s32 fd = OPEN_SSL_IOS();
    SSLResult ret = SSL_RESULT_INVALID;

    if (fd < 0) {
        return SSL_RESULT_INVALID;
    } else {
        char tmp[32] ALIGN32;
        u32 align = (u32)o_buf & 31;
        u32 front_bytes = align != 0 ? (32 - align) : 0;
        u32 rest = i_bufSize;
        int total_read = 0;

        memset(tmp, 0, sizeof(tmp));
        if (front_bytes != 0) {
            if (front_bytes > i_bufSize) {
                front_bytes = i_bufSize;
            }
            ret = SSL_read(fd, i_sslId, tmp, front_bytes);
            if (ret > 0) {
                total_read += ret;
                memcpy(o_buf, tmp, ret);
                if (ret < front_bytes) {
                    IOS_Close(fd);
                    return total_read;
                } else {
                    o_buf += ret;
                    rest -= ret;
                }
            } else {
                IOS_Close(fd);
                return ret;
            }
        }

        if (rest != 0) {
            u32 body_bytes = (rest & ~31);
            if (body_bytes != 0) {
                ret = SSL_read(fd, i_sslId, o_buf, body_bytes);
                if (ret > 0) {
                    total_read += ret;
                    if (ret < body_bytes) {
                        IOS_Close(fd);
                        return total_read;
                    } else {
                        o_buf += ret;
                        rest -= ret;
                    }
                } else {
                    IOS_Close(fd);
                    if (total_read > 0) {
                        return total_read;
                    } else {
                        return ret;
                    }
                }
            }
        }
        if (rest != 0) {
            u32 back_bytes = (rest & 31);
            if (back_bytes != 0) {
                memset(tmp, 0, sizeof(tmp));
                ret = SSL_read(fd, i_sslId, tmp, back_bytes);
                if (ret > 0) {
                    total_read += ret;
                    memcpy(o_buf, tmp, ret);
                } else {
                    IOS_Close(fd);
                    if (total_read > 0) {
                        return total_read;
                    } else {
                        return ret;
                    }
                }
            }
        }

        if (total_read > 0) {
            ret = total_read;
        }
        IOS_Close(fd);
    }
    return ret;
}

SSLResult SSLWrite(SSLId i_sslId, const char *i_buf, u32 i_bufSize) {
    s32 fd;
    SSLResult ret;

    fd = OPEN_SSL_IOS();
    ret = SSL_RESULT_INVALID;
    if (fd < 0) {
        return SSL_RESULT_INVALID;
    } else {
        char tmp[32] ALIGN32;
        u32 align;
        u32 front_bytes;
        u32 rest;
        int total_write;

        align = (u32)i_buf & 31;
        front_bytes = align != 0 ? (32 - align) : 0;
        rest = i_bufSize;
        total_write = 0;
        memset(tmp, 0, sizeof(tmp));
        if (front_bytes != 0) {
            if (front_bytes > i_bufSize) {
                front_bytes = i_bufSize;
            }
            memcpy(tmp, i_buf, front_bytes);
            ret = SSL_write(fd, i_sslId, tmp, front_bytes);
            if (ret > 0) {
                total_write += ret;
                if (ret < front_bytes) {
                    IOS_Close(fd);
                    return ret;
                } else {
                    i_buf += ret;
                    rest -= ret;
                }
            } else {
                IOS_Close(fd);
                return ret;
            }
        }
        if (rest != 0) {
            u32 body_bytes = (rest & ~31);
            if (body_bytes != 0) {
                ret = SSL_write(fd, i_sslId, i_buf, body_bytes);
                if (ret > 0) {
                    total_write += ret;
                    if (ret < body_bytes) {
                        IOS_Close(fd);
                        return total_write;
                    } else {
                        i_buf += ret;
                        rest -= ret;
                    }
                } else {
                    IOS_Close(fd);
                    if (total_write > 0) {
                        return total_write;
                    } else {
                        return ret;
                    }
                }
            }
        }
        if (rest != 0) {
            u32 back_bytes = (rest & 31);
            if (back_bytes != 0) {
                memset(tmp, 0, sizeof(tmp));
                memcpy(tmp, i_buf, back_bytes);
                ret = SSL_write(fd, i_sslId, tmp, back_bytes);
                if (ret > 0) {
                    total_write += ret;
                } else {
                    IOS_Close(fd);
                    if (total_write > 0) {
                        return total_write;
                    } else {
                        return ret;
                    }
                }
            }
        }
        if (total_write > 0) {
            ret = total_write;
        }
        IOS_Close(fd);
    }
    return ret;
}

SSLResult SSLShutdown(SSLId i_sslId) {
    s32 fd = OPEN_SSL_IOS();

    if (fd < 0) {
        return SSL_RESULT_INVALID;
    } else {
        IOSIoVector vec[MAX_IOS_VECS] ALIGN32;
        SSLId ssl_id[SSL_MAX] ALIGN32;
        SSLResult result[SSL_MAX] ALIGN32;
        s32 err;

        *ssl_id = i_sslId;
        *result = SSL_RESULT_INVALID;

        vec[0].base = (u8 *)result;
        vec[0].length = sizeof(result);
        vec[1].base = (u8 *)ssl_id;
        vec[1].length = sizeof(ssl_id);

        err = IOS_Ioctlv(fd, SSL_IOCTL_SHUTDOWN, 1, 1, vec);
        IOS_Close(fd);

        return *result;
    }
}

// TODO: not in wii-ipl, follows its SSLSetBuiltinClientCert. The HTTP library calls it for a connection that uses the
// built-in client certificate.
SSLResult fn_80300964(SSLId i_sslId) {
    s32 fd = OPEN_SSL_IOS();

    if (fd < 0) {
        return SSL_RESULT_INVALID;
    } else {
        IOSIoVector vec[MAX_IOS_VECS] ALIGN32;
        SSLResult result[SSL_MAX] ALIGN32;
        SSLId ssl_id[SSL_MAX] ALIGN32;
        s32 err;

        *result = SSL_RESULT_INVALID;
        *ssl_id = i_sslId;

        vec[0].base = (u8 *)result;
        vec[0].length = sizeof(result);
        vec[1].base = (u8 *)ssl_id;
        vec[1].length = sizeof(ssl_id);

        err = IOS_Ioctlv(fd, SSL_IOCTL_8, 1, 1, vec);
        IOS_Close(fd);

        return *result;
    }
}

// TODO: not in wii-ipl, follows its SSLSetBuiltinRootCA. The HTTP library calls it for a connection that has no root
// certificate of its own.
SSLResult fn_80300B58(SSLId i_sslId) {
    s32 fd = OPEN_SSL_IOS();

    if (fd < 0) {
        return SSL_RESULT_INVALID;
    } else {
        IOSIoVector vec[MAX_IOS_VECS] ALIGN32;
        SSLResult result[SSL_MAX] ALIGN32;
        SSLId ssl_id[SSL_MAX] ALIGN32;
        s32 err;

        *result = SSL_RESULT_INVALID;
        *ssl_id = i_sslId;

        vec[0].base = (u8 *)result;
        vec[0].length = sizeof(result);
        vec[1].base = (u8 *)ssl_id;
        vec[1].length = sizeof(ssl_id);

        err = IOS_Ioctlv(fd, SSL_IOCTL_11, 1, 1, vec);
        IOS_Close(fd);

        return *result;
    }
}

static inline SSLResult SSL_read(s32 fd, SSLId i_sslId, char *o_buf, u32 i_bufSize) {
    IOSIoVector vec[MAX_IOS_VECS] ALIGN32;
    SSLId ssl_id[SSL_MAX] ALIGN32;
    SSLResult result[SSL_MAX] ALIGN32;
    s32 err;

    *ssl_id = i_sslId;
    *result = SSL_RESULT_INVALID;

    vec[0].base = (u8 *)result;
    vec[0].length = sizeof(result);
    vec[1].base = (u8 *)o_buf;
    vec[1].length = i_bufSize;
    vec[2].base = (u8 *)ssl_id;
    vec[2].length = sizeof(ssl_id);

    err = IOS_Ioctlv(fd, SSL_IOCTL_READ, 2, 1, vec);

    return *result;
}

static inline SSLResult SSL_write(s32 fd, SSLId i_sslId, const char *i_buf, u32 i_bufSize) {
    IOSIoVector vec[MAX_IOS_VECS] ALIGN32;
    SSLId ssl_id[SSL_MAX] ALIGN32;
    SSLResult result[SSL_MAX] ALIGN32;
    s32 err;

    *ssl_id = i_sslId;
    *result = SSL_RESULT_INVALID;

    vec[0].base = (u8 *)result;
    vec[0].length = sizeof(result);
    vec[1].base = (u8 *)ssl_id;
    vec[1].length = sizeof(ssl_id);
    vec[2].base = (u8 *)i_buf;
    vec[2].length = i_bufSize;

    err = IOS_Ioctlv(fd, SSL_IOCTL_WRITE, 1, 2, vec);

    return *result;
}

static inline u32 SSL_strnlen(const char *s, u32 n) {
    int i;
    const char *t;

    for (i = 0, t = s; i < n && *t != 0; i++, t += 1) {}
    return t - s;
}

// Imported from koopthekoopa/wii-ipl (CC0), libs/RevoEX/src/ssl/ssl_mutex.c
void SSL_InitMutex(OSMutex *mutex_p) {
    OSInitMutex(mutex_p);
}

void SSL_LockMutex(OSMutex *mutex_p) {
    OSLockMutex(mutex_p);
}

void SSL_UnlockMutex(OSMutex *mutex_p) {
    OSUnlockMutex(mutex_p);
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
