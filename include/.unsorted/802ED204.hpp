#pragma once

#include <private/ios/types.h>
#include <revolution/soex.h>
#include <revolution/types.h>

// State of an RC4 stream.
// size: 0x104
struct Unk80300C10 {
    /* 0x0 */ u8 mI;
    /* 0x1 */ u8 mJ;
    /* 0x2 */ u8 _unk2[0x2];
    /* 0x4 */ u8 mTable[256];
};

// Buffer of the answer to SOGetHostByName.
// size: 0x460
struct SOHostEntBuffer {
    /* 0x000 */ SOHostEnt mHostEnt;
    /* 0x010 */ u8 _unk10[0x450];
};

// State of the socket library.
// size: 0x18
struct SOSysWork {
    /* 0x00 */ SOAlloc mAlloc;
    /* 0x04 */ SOFree mFree;
    /* 0x08 */ s32 mRmState; // SO_RM_*
    /* 0x0C */ IOSFd mFd;    // /dev/net/ip/top
    /* 0x10 */ SOHostEntBuffer *mHostEnt;
    /* 0x14 */ s32 mAllocCount;
};

// Requests to the socket driver.
// size: 0xC
struct SOSocketRequest {
    /* 0x00 */ s32 mFamily;
    /* 0x04 */ s32 mType;
    /* 0x08 */ s32 mProtocol;
};

// size: 0x24
struct SOAddressRequest {
    /* 0x00 */ s32 mSocket;
    /* 0x04 */ BOOL mHasAddress;
    /* 0x08 */ u8 mAddress[28];
};

// size: 0x8
struct SOTwoValueRequest {
    /* 0x00 */ s32 mSocket;
    /* 0x04 */ s32 mValue;
};

// size: 0xC
struct SOFcntlRequest {
    /* 0x00 */ s32 mSocket;
    /* 0x04 */ s32 mCommand;
    /* 0x08 */ s32 mArgument;
};

// size: 0x18
struct SOGetSockOptRequest {
    /* 0x00 */ s32 mSocket;
    /* 0x04 */ s32 mLevel;
    /* 0x08 */ s32 mName;
    /* 0x0C */ s32 mLength;
    /* 0x10 */ u8 mValue[8];
};

// size: 0x24
struct SOSetSockOptRequest {
    /* 0x00 */ s32 mSocket;
    /* 0x04 */ s32 mLevel;
    /* 0x08 */ s32 mName;
    /* 0x0C */ s32 mLength;
    /* 0x10 */ u8 mValue[20];
};

// The libraries are C code.
extern "C" {
s32 NCDSetNwc24Permission(BOOL permission);
s32 NCDiGetWirelessMacAddress(u8 *macAddress);
void fn_802EE638(u8 *table, u32 polynomial);
void fn_802EE6D8(u32 *table, u32 polynomial);
u32 fn_802EE848(const u32 *table, const u8 *data, u32 size);
s32 fn_802F4D18();
s32 fn_802F4FE8(s32 arg0, s32 arg1);
void fn_802F5198(void *arg0);
SOSysWork *SOiGetSysWork();
BOOL SOiIsBufferAddrCheck();
BOOL SOiIsInitialized();
void *SOiAlloc(u32 name, s32 size);
void SOiFree(u32 name, void *buffer, s32 size);
int SOiPrepare(const char *caller, s32 *fd);
int SOiConclude(const char *caller, int result);
int SOiPrepareTempRm(const char *caller, s32 *fd, BOOL *isTemporary);
int SOiConcludeTempRm(const char *caller, int result, BOOL isTemporary);
int SOiWaitForDHCPEx(int timeOut);
int fn_802F61FC(int pf, int type, int protocol);
int fn_802F6374(int s, int arg1);
int fn_802F6428(int s, void *sockAddr);
int fn_802F6D84(const char *caller, int s, void *buf, int len, int flags, void *sockFrom);
int fn_802F7024(const char *caller, int s, const void *buf, int len, int flags, const void *sockTo);
void fn_80300C10(Unk80300C10 *state, const u8 *key, u32 keySize);
void fn_80300E68(Unk80300C10 *state, u8 *dest, const u8 *source, u32 size);
}
