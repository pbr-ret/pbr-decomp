#pragma once

#include <cwchar>
#include <private/ios/types.h>
#include <revolution/nhttp.h>
#include <revolution/os.h>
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
    /* 0x010 */ u8 mData[0x330];
    /* 0x340 */ u8 *mAddresses[72]; // ends with NULL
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

// The driver reads the first 4 bytes and writes the address.
// size: 0x28
struct SOGetSockNameWork {
    /* 0x00 */ s32 mSocket;
    /* 0x04 */ u8 _unk04[0x1C];
    /* 0x20 */ SOSockAddr mAddress;
};

// size: 0x28
struct SOSendToInput {
    /* 0x00 */ s32 mSocket;
    /* 0x04 */ s32 mFlags;
    /* 0x08 */ BOOL mHasAddress;
    /* 0x0C */ u8 mAddress[28];
};

// size: 0x48
struct SOSendToWork {
    /* 0x00 */ IOSIoVector mVectors[2];
    /* 0x10 */ u8 _unk10[0x10];
    /* 0x20 */ SOSendToInput mInput;
};

// size: 0x8
struct SORecvFromInput {
    /* 0x00 */ s32 mSocket;
    /* 0x04 */ s32 mFlags;
};

// What the driver reads, then what it writes, each at a multiple of 32 bytes.
// size: 0x28
struct SORecvFromBlocks {
    /* 0x00 */ SORecvFromInput mInput;
    /* 0x08 */ u8 _unk08[0x18];
    /* 0x20 */ SOSockAddr mAddress;
};

// size: 0x48
struct SORecvFromWork {
    /* 0x00 */ IOSIoVector mVectors[3];
    /* 0x18 */ u8 _unk18[0x8];
    /* 0x20 */ SORecvFromBlocks mBlocks;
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

struct Unk802F13A0;

typedef void (*Unk802F13A0Callback)(s32 result, Unk802F13A0 *message);

// Message queued by the MP library.
// size: 0x38
struct Unk802F13A0 {
    /* 0x00 */ void *_00;
    /* 0x04 */ BOOL mWait; // for the semaphore instead of the callback
    /* 0x08 */ OSSemaphore mSemaphore;
    /* 0x14 */ s32 mResult;
    /* 0x18 */ Unk802F13A0Callback mCallback;
    /* 0x1C */ const u8 *mData;
    /* 0x20 */ u32 mSize;
    /* 0x24 */ s32
        mFlags; // the port, and 8 for a numbered message that is sent again to the stations that did not answer
    /* 0x28 */ u32 mStations;
    /* 0x2C */ u32 mRemaining; // stations that did not answer
    /* 0x30 */ u32 *_30;       // receives mRemaining
    /* 0x34 */ u32 mNumber;
};

// Event of the MP library.
// size: 0x40
struct Unk802F361C {
    /* 0x00 */ s32 _00;
    /* 0x04 */ s32 _04; // type of the event
    /* 0x08 */ u32 _08; // index of the callback
    /* 0x0C */ u8 _unk0C[0x4];
    /* 0x10 */ s32 _10; // station
    /* 0x14 */ union {
        void *data; // type 3
        s32 reason; // type 5
        u32 _14;    // type 4
    } _14;
    /* 0x18 */ union {
        struct {
            u32 size;
            u32 number;
        }; // type 3
        struct {
            u8 address[6];
            u8 _1E[0x20]; // type 4
        }; // types 4 and 5
    } _18;
};

// Configuration for sending a DS program, kept by fn_802F4650.
// size: 0x184
struct Unk802F4650 {
    /* 0x00 */ void *(*_00)(u32 size);
    /* 0x04 */ void (*_04)(void *block);
    /* 0x08 */ s32 _08;
    /* 0x0C */ u32 _0C;
    /* 0x10 */ s32 _10;
    /* 0x14 */ u32 _14;
    /* 0x18 */ u8 _18;
    /* 0x1C */ const wchar_t *_1C;
    /* 0x20 */ const wchar_t *_20;
    /* 0x24 */ const wchar_t *_24;
    /* 0x28 */ s32 _28;
    /* 0x2C */ void *_2C; // program
    /* 0x30 */ void *_30;
    /* 0x34 */ void *_34;
    /* 0x38 */ s32 _38;
    /* 0x3C */ s32 _3C;
    /* 0x40 */ u8 _unk40[0x144];
};

// Station that receives the program.
// size: 0x28
struct Unk802F4B30 {
    /* 0x00 */ u32 _00;
    /* 0x04 */ u32 _04;
    /* 0x08 */ u16 _08;
    /* 0x0A */ u16 _0A[10];
    /* 0x1E */ u8 _1E[6]; // address
    /* 0x24 */ u32 _24;
};

typedef void (*Unk802F0588Callback)(s32 type, Unk802F361C *event);

// Callback of a port of MP.
// size: 0x8
struct Unk80424F60Port {
    /* 0x0 */ Unk802F0588Callback mCallback;
    /* 0x4 */ s32 _4;
};

// Configuration of MP.
// size: 0x140
struct Unk80424F60 {
    /* 0x000 */ void *(*mAllocate)(u32 size);
    /* 0x004 */ void (*mFree)(void *block);
    /* 0x008 */ s32 mPriority; // of the threads
    /* 0x00C */ u32 _0C;
    /* 0x010 */ u32 _10;
    /* 0x014 */ u32 _14;      // 0xFFFFFFFF for a value taken from the time
    /* 0x018 */ u32 _18;      // channel, 0 for any
    /* 0x01C */ u32 mTimeout; // in milliseconds, 0 for none
    /* 0x020 */ u32 _20;
    /* 0x024 */ u32 _24;
    /* 0x028 */ u32 _28;
    /* 0x02C */ u32 _2C;
    /* 0x030 */ BOOL _30;
    /* 0x034 */ BOOL _34;
    /* 0x038 */ s32 _38;
    /* 0x03C */ u32 mDataSize;
    /* 0x040 */ u8 mData[112];
    /* 0x0B0 */ u8 _unkB0[0x4];
    /* 0x0B4 */ Unk80424F60Port mPorts[16];
    /* 0x134 */ u8 _unk134[0xC];
};

// Data of fn_802EDEEC.
// size: 0x180
struct Unk802EDEEC {
    /* 0x000 */ u8 _unk0[0xAC];
    /* 0x0AC */ u16 _AC;
    /* 0x0AE */ u16 _AE;
    /* 0x0B0 */ u8 _B0;
    /* 0x0B1 */ u8 _B1;
    /* 0x0B2 */ u16 _B2;
    /* 0x0B4 */ u8 _B4;
    /* 0x0B5 */ u8 _unkB5[0x83];
    /* 0x138 */ u16 _138;
    /* 0x13A */ u8 _unk13A[0x46];
};

// Data of fn_802EE180.
// size: 0x10
struct Unk802EE180 {
    /* 0x0 */ u16 _0;
    /* 0x2 */ u16 _2;
    /* 0x4 */ u16 _4;
    /* 0x6 */ u16 _6;
    /* 0x8 */ u16 mStations;
    /* 0xA */ u16 _A;
    /* 0xC */ u16 _C;
    /* 0xE */ u8 _unkE[0x2];
};

// Imported from koopthekoopa/wii-ipl (CC0), libs/RevoEX/include/revolution/wd.h
#define WD_BSSID_LENGTH 6

// size: 0x90
typedef struct WD_Info_ {
    u8 MAC[6];             // 0x00
    u16 enableChannel;     // 0x06
    u16 NTRallowedChannel; // 0x08
    u8 countryCode[4];     // 0x0A
    u8 channel;            // 0x0E
    u8 initialized;        // 0x0F
    u8 version[80];        // 0x10
    u8 _unk60[0x30];       // 0x60
} __attribute__((packed)) WD_Info;

// Imported from koopthekoopa/wii-ipl (CC0), libs/RevoEX/include/private/wd.h
// size: 0xC
struct WDi_Work_ {
    vs32 IOSFd;       // 0x00
    BOOL initialized; // 0x04
    vs32 IOSHeap;     // 0x08
};

enum {
    WD_INTERNAL_ERR_OK                  = 0,
    WD_INTERNAL_ERR_INVALID_FD          = 0x80008000,
    WD_INTERNAL_ERR_BAD_ARGUMENTS       = 0x80008001,
    WD_INTERNAL_ERR_IPC_ERROR           = 0x80008002,
    WD_INTERNAL_ERR_WL_ERROR            = 0x80008003,
    WD_INTERNAL_ERR_4                   = 0x80008004,
    WD_INTERNAL_ERR_ALLOC_FAILED        = 0x80008005,
    WD_INTERNAL_ERR_ALREADY_INITIALIZED = 0x80008006,
};

// Station of a notification.
// size: 0x8C
struct Unk802EE38CStation {
    /* 0x00 */ u8 mAddress[6];
    /* 0x06 */ u16 mStation;
    /* 0x08 */ u16 _8; // the reason when a station leaves
    /* 0x0A */ u8 _unkA[0x2];
    /* 0x0C */ u8 _C[0x80];
};

// Data of fn_802EE38C.
// size: 0x94
struct Unk802EE38C {
    /* 0x00 */ u32 mType;
    /* 0x04 */ u8 _unk4[0x4];
    /* 0x08 */ Unk802EE38CStation _8;
};

// Header of a block that MP receives, before the entries of the stations.
// size: >= 0xA
struct Unk802F2DFC {
    /* 0x0 */ u16 _0;
    /* 0x2 */ u16 _2;
    /* 0x4 */ u16 mCount;
    /* 0x6 */ u16 mEntrySize;
    /* 0x8 */ u8 _unk8[0x2];
    /* 0xA */ u8 mEntries[1];
};

// Entry of a station.
// size: >= 0xC
struct Unk802F2DFCEntry {
    /* 0x0 */ u16 mSize; // of mHeader and mData, 0 or 0xFFFF when the station sent nothing
    /* 0x2 */ u16 _2;    // the level is in the lower half
    /* 0x4 */ u16 mStation;
    /* 0x6 */ u16 _6;
    /* 0x8 */ u16 mHeader;
    /* 0xA */ u8 mData[1];
};

// Block received by the first thread of MP.
// size: 0x8
struct Unk802F28AC {
    /* 0x0 */ Unk802F2DFC *mData;
    /* 0x4 */ s32 mSize;
};

// Data that MP announces.
// size: 0x80
struct Unk802F3C18 {
    /* 0x00 */ u16 _0;
    /* 0x02 */ u8 _2;
    /* 0x03 */ u8 _3;
    /* 0x04 */ u32 _4;
    /* 0x08 */ u16 _8;
    /* 0x0A */ u8 mDataSize;
    /* 0x0B */ u8 _B;
    /* 0x0C */ u16 _C;
    /* 0x0E */ u16 _E;
    /* 0x10 */ u8 mData[112];
};

// Work of MP.
// size: 0x74E0
struct Unk802F0858 {
    /* 0x0000 */ Unk80424F60 mConfiguration ALIGN32;
    /* 0x0140 */ u8 mReceiveStack[0x1000];
    /* 0x1140 */ u8 mSendStack[0x1000];
    /* 0x2140 */ u8 mNotificationStack[0x1000];
    /* 0x3140 */ u8 mReceiveBuffer[0x2000];
    /* 0x5140 */ u8 mSendBuffer[0x400];
    /* 0x5540 */ Unk802EE180 _5540;
    /* 0x5550 */ u8 _unk5550[0x10];
    /* 0x5560 */ Unk802F3C18 _5560;
    /* 0x55E0 */ Unk802EDEEC _55E0;
    /* 0x5760 */ u32 mStation;         // of this console
    /* 0x5764 */ u32 mStations;        // one bit for each connected station
    /* 0x5768 */ u32 mChannels;        // one bit for each channel
    /* 0x576C */ u8 mAddress[6];       // of this console
    /* 0x5772 */ u8 mAddresses[16][6]; // of the stations
    /* 0x57D2 */ u16
        mReceived[8][16];      // twice the last number received, or 1 before the first one, for each port and station
    /* 0x58D2 */ u16 mSent[8]; // next number to send for each port
    /* 0x58E2 */ u8 _unk58E2[0x2];
    /* 0x58E4 */ OSMessageQueue mFreeMessageQueue;
    /* 0x5904 */ OSMessage mFreeMessageSlots[32];
    /* 0x5984 */ Unk802F13A0 mMessages[32];
    /* 0x6084 */ s32 mLevels[16][16]; // last 16 values for each station
    /* 0x6484 */ u32 mLevelIndices[16];
    /* 0x64C4 */ OSTick mLastTicks[16]; // time of the last data of each station
    /* 0x6504 */ u16 mReasons[16];      // for a station that this console disconnects
    /* 0x6524 */ OSMessageQueue mAnnounceQueue;
    /* 0x6544 */ OSMessage mAnnounceSlots[32];
    /* 0x65C4 */ u8 _unk65C4[0x18];
    /* 0x65DC */ OSMutex mAnnounceMutex;
    /* 0x65F4 */ u32 _65F4;
    /* 0x65F8 */ u16 _65F8[10];
    /* 0x660C */ s32 _660C;
    /* 0x6610 */ u32 _6610;
    /* 0x6614 */ OSMessageQueue mReceivedQueue;
    /* 0x6634 */ OSMessage mReceivedSlots[32];
    /* 0x66B4 */ OSMessageQueue mCheckQueue;
    /* 0x66D4 */ OSMessage mCheckSlots[1];
    /* 0x66D8 */ OSThread mReceiveThread;
    /* 0x69F0 */ OSThread mSendThread;
    /* 0x6D08 */ OSAlarm mPauseAlarm;
    /* 0x6D38 */ OSAlarm mPeriodAlarm;
    /* 0x6D68 */ OSAlarm mCheckAlarm;
    /* 0x6D98 */ OSSemaphore mPauseSemaphore;
    /* 0x6DA4 */ OSSemaphore mPeriodSemaphore;
    /* 0x6DB0 */ OSMessageQueue mPeriodQueue;
    /* 0x6DD0 */ OSMessage mPeriodSlots[1];
    /* 0x6DD4 */ u8 _unk6DD4[0x4];
    /* 0x6DD8 */ OSTime mNextPeriod;
    /* 0x6DE0 */ s32 _6DE0;
    /* 0x6DE4 */ OSMessageQueue mSendQueue;
    /* 0x6E04 */ OSMessage mSendSlots[32];
    /* 0x6E84 */ u8 _unk6E84[0x4];
    /* 0x6E88 */ OSMessageQueue mResendQueue;
    /* 0x6EA8 */ OSMessage mResendSlots[32];
    /* 0x6F28 */ OSMessageQueue mSentQueue;
    /* 0x6F48 */ OSMessage mSentSlots[32];
    /* 0x6FC8 */ OSThread mNotificationThread;
    /* 0x72E0 */ OSMutex mEventMutex;
    /* 0x72F8 */ Unk802F361C mEvent;
    /* 0x7338 */ Unk802F28AC mBlocks[32];
    /* 0x7438 */ OSMessageQueue mBlockQueue; // unused elements of mBlocks
    /* 0x7458 */ OSMessage mBlockSlots[32];
    /* 0x74D8 */ u8 _unk74D8[0x8];
};

// Request of SOGetInterfaceOpt, followed by the length and the value of the option.
// size: 0x40
struct SOInterfaceOptRequest {
    /* 0x00 */ IOSIoVector mVectors[3];
    /* 0x18 */ u8 _unk18[0x8];
    /* 0x20 */ s32 mLevel;
    /* 0x24 */ s32 mName;
    /* 0x28 */ u8 _unk28[0x18];
};

// Answer to SOGetAddrInfo.
// size: 0x834
struct SOAddrInfoBuffer {
    /* 0x000 */ SOAddrInfo mInfos[35];
    /* 0x460 */ u8 mAddresses[35][28];
};

struct Unk802EF150;
struct Unk802EF9A0;

// Segments of a transfer.
enum Unk802EEC4C {
    UNK802EEC4C_0,
    UNK802EEC4C_1,
    UNK802EEC4C_2,
    UNK802EEC4C_COUNT,
};

// Text of at most 10 characters. The characters have 16 bits, the least significant byte first.
// size: 0x16
struct Unk802EEB88 {
    /* 0x0 */ u8 _0_4 : 4;
    /* 0x0 */ u8 _0_0 : 4;
    /* 0x1 */ u8 mLength;
    /* 0x2 */ u8 mText[20];
};

// size: 0x20
struct Unk802EFCD0 {
    /* 0x00 */ u8 _0[4];
    /* 0x04 */ Unk802EEB88 mText;
    /* 0x1A */ u8 _unk1A[0x2];
    /* 0x1C */ u8 _1C;
    /* 0x1D */ u8 _unk1D[0x3];
};

// size: 0x34
struct Unk802EF004 {
    /* 0x00 */ s32 mState;
    /* 0x04 */ Unk802EF9A0 *mTransfer;
    /* 0x08 */ Unk802EFCD0 _8;        // received in 5 parts of at most 6 bytes
    /* 0x28 */ u32 mReceivedParts[1]; // one bit for each part
    /* 0x2C */ u32 mReceivedPartCount;
    /* 0x30 */ s32 mBlock;
};

typedef void (*Unk802EF150Callback)(Unk802EF150 *parent, s32 event, u32 arg);

// State of the parent. A set of entries is a u16 with one bit for each entry of mEntries.
// size: 0x378
struct Unk802EF150 {
    /* 0x000 */ Unk802EF150Callback mCallback;
    /* 0x004 */ Unk802EF9A0 *mFirst;
    /* 0x008 */ s32 mLockCount;
    /* 0x00C */ BOOL mInterrupts; // before the first lock
    /* 0x010 */ Unk802EF9A0 *_10;
    /* 0x014 */ u16 _14;
    /* 0x016 */ u8 _16;
    /* 0x017 */ u8 _17;
    /* 0x018 */ Unk802EF9A0 *_18; // last transfer chosen to send its header
    /* 0x01C */ Unk802EF9A0 *_1C; // last transfer chosen to send a block
    /* 0x020 */ u32 _20;
    /* 0x024 */ u32 mMessageSize;
    /* 0x028 */ Unk802EF004 mEntries[16];
    /* 0x368 */ u16 _368; // entries in state 1 that have not sent their 5 parts
    /* 0x36A */ u16 _36A; // entries in state 7
    /* 0x36C */ u16 _36C; // entries that asked for no known transfer, or got the choice 0 in state 2
    /* 0x36E */ u16 _36E; // entries in state 6
    /* 0x370 */ u16 _370; // entries that asked for a transfer without a free place
    /* 0x372 */ u16 _372; // numbers of the transfers for which a block was reported since the last message
    /* 0x374 */ u8 _unk374[0x4];
};

// size: 0x10
struct Unk802EEDC8Segment {
    /* 0x0 */ u8 _unk0[0x4];
    /* 0x4 */ u8 mAddress[4];
    /* 0x8 */ u8 mSize[4];
    /* 0xC */ u8 _unkC[0x4];
};

// size: 0xE4
struct Unk802EEDC8Header {
    /* 0x00 */ u8 _unk0[0xC];
    /* 0x0C */ Unk802EEDC8Segment mSegments[UNK802EEC4C_COUNT];
    /* 0x3C */ u8 _unk3C[0xA8];
};

// Block-transfer information: three segments cut into blocks of one size.
// size: 0xF0
struct Unk802EEDC8 {
    /* 0x00 */ u32 mBlockSize;
    /* 0x04 */ u16 mBlockCount;
    /* 0x06 */ u16 mFirstBlock[UNK802EEC4C_COUNT]; // of each segment
    /* 0x0C */ Unk802EEDC8Header mHeader;
};

// One block.
// size: 0xC
struct Unk802EEEC8 {
    /* 0x0 */ s32 mSegment; // Unk802EEC4C
    /* 0x4 */ u32 mOffset;
    /* 0x8 */ u32 mSize;
};

typedef BOOL (*Unk802EF9A0Read)(Unk802EF9A0 *transfer, u8 *dest, const Unk802EEEC8 *block);

// Start of the data of a transfer, which holds the three segments. The first one starts with this structure.
// size: >= 0x34
struct Unk802F428C {
    /* 0x00 */ u8 _unk0[0x20];
    /* 0x20 */ u8 _20[4]; // offset of segment 1
    /* 0x24 */ u8 _unk24[0xC];
    /* 0x30 */ u8 _30[4]; // offset of segment 2
};

// Something that the parent sends, in a list.
// size: 0x5D8
struct Unk802EF9A0 {
    /* 0x000 */ Unk802EF9A0 *mNext;
    /* 0x004 */ const Unk802F428C *mSource;
    /* 0x008 */ Unk802EF9A0Read mRead;
    /* 0x00C */ u8 _unkC[0x236];
    /* 0x242 */ u8 mMaxEntries;
    /* 0x243 */ u8 _unk243[0x121];
    /* 0x364 */ u8 _364[4];
    /* 0x368 */ u8 _368_2 : 6;
    /* 0x368 */ u8 _368_0 : 2;
    /* 0x369 */ u8 _unk369;
    /* 0x36A */ u8 _36A;
    /* 0x36B */ u8 _unk36B[0x16D];
    /* 0x4D8 */ u16 mEntries;
    /* 0x4DA */ u16 _4DA;
    /* 0x4DC */ Unk802EEDC8 mBlocks;
    /* 0x5CC */ u16 mBlock;
    /* 0x5CE */ u16 mLastBlock;
    /* 0x5D0 */ u16 _5D0; // entries that receive the blocks
    /* 0x5D2 */ u16 _5D2;
    /* 0x5D4 */ u16 _5D4; // entries that receive the header
    /* 0x5D6 */ u8 _unk5D6[0x2];
};

// Message to or from the entries of a set.
// size: 0x8
struct Unk802EF9A0Message {
    /* 0x0 */ u8 *mData;
    /* 0x4 */ u16 mSize;
    /* 0x6 */ u16 mEntries;
};

// Argument of event 1 of the parent.
// size: 0x8
struct Unk802F0418 {
    /* 0x0 */ s32 mEntry;
    /* 0x4 */ s32 _4;
};

// size: 0xC0
struct Unk802F433C {
    /* 0x00 */ u8 _unk0[0x50];
    /* 0x50 */ u8 _50[0x70];
};

// Configuration and work of MPDL.
// size: >= 0x108
struct Unk802F4910 {
    /* 0x00 */ u8 _unk0[0x4];
    /* 0x04 */ void (*mFree)(void *block);
    /* 0x08 */ u8 _unk8[0x28];
    /* 0x30 */ Unk802EF150 *mParent;
    /* 0x34 */ Unk802EF9A0 *mTransfer;
    /* 0x38 */ BOOL _38;
    /* 0x3C */ BOOL _3C;
    /* 0x40 */ u8 _unk40[0x2C];
    /* 0x6C */ u32 mMessageSize;
};

// Imported from koopthekoopa/wii-ipl (CC0), libs/RevoEX/include/revolution/ssl.h
typedef int SSLResult;
typedef int SSLSocket;
typedef int SSLId;

#define SSL_RESULT_INVALID -1
#define SSL_MAX 8
#define SSL_SERVER_NAME_LENGTH 256

// The libraries are C code.
extern "C" {
s32 NCDSetNwc24Permission(BOOL permission);
s32 NCDiGetWirelessMacAddress(u8 *macAddress);
s32 NCDiGetEnabledConfigList(u32 *wired, u32 *wireless, u32 *other);
struct WDi_Work_ *WDi_GetWork();
s32 WDi_Ioctlv(s32 cmd, u32 readCount, u32 writeCount, IOSIoVector *vec);
s32 WDi_SetupHeap(u32 size);
s32 WDi_CleanupHeap();
s32 fn_802EDE50(u32 arg0);
s32 fn_802EDED8();
s32 fn_802EDEEC(const Unk802EDEEC *arg0, u64 arg1);
s32 fn_802EDFC4(u16 arg0, const void *arg1);
s32 fn_802EE064(u16 arg0);
s32 fn_802EE0EC(const u8 *macAddr);
s32 fn_802EE180(const void *data, u16 size, const Unk802EE180 *arg2);
s32 WD_GetInfo(WD_Info *info);
s32 fn_802EE38C(Unk802EE38C *result);
s32 fn_802EE464(void *buffer, u16 size);
s32 WD_Startup(u32 flags);
s32 WD_Cleanup();
void fn_802EE638(u8 *table, u32 polynomial);
void fn_802EE6D8(u32 *table, u32 polynomial);
u8 fn_802EE778(const u8 *table, const u8 *data, u32 size);
u32 fn_802EE848(const u32 *table, const u8 *data, u32 size);
u8 fn_802EE98C(u32 value);
u16 fn_802EE9E4(const u8 *data);
int fn_802EEB4C(const u8 *left, const u8 *right, u32 size);
u32 fn_802EEB88(u8 *dest, u32 size, const u16 *text);
BOOL fn_802EEC4C(s32 segment, u32 address, u32 size, BOOL arg3, BOOL *arg4);
u32 fn_802EEDC8(Unk802EEDC8 *blocks, const Unk802EEDC8Header *header, u32 messageSize);
BOOL fn_802EEEC8(const Unk802EEDC8 *blocks, u32 block, Unk802EEEC8 *result);
BOOL fn_802EEF54(u32 *bits, u32 count, u32 index);
BOOL fn_802EEFA0(Unk802EF150 *parent);
void fn_802EF004(Unk802EF150 *parent, s32 index, s32 state);
void fn_802EF150(Unk802EF150 *parent, Unk802EF150Callback callback, const u16 *text, u32 arg3, u32 messageSize);
s32 fn_802EF244(Unk802EF150 *parent, Unk802F433C *arg1);
void fn_802EF76C(Unk802EF150 *parent, s32 index);
void fn_802EF850(Unk802EF150 *parent, s32 index);
void fn_802EF9A0(Unk802EF150 *parent, Unk802EF9A0Message *message);
void fn_802EFCD0(Unk802EF150 *parent, s32 index, const Unk802EF9A0Message *message);
BOOL fn_802F0418(Unk802EF150 *parent, s32 index, s32 arg2);
s32 fn_802F0588(const Unk80424F60 *configuration);
s32 fn_802F0760();
s32 fn_802F0858(const Unk80424F60 *configuration);
s32 fn_802F09B0(Unk802F13A0 **message, s32 flags);
BOOL fn_802F0A44(Unk802F13A0 *message);
s32 fn_802F0A58(OSMessageQueue *queue, Unk802F13A0 *message, s32 flags);
void fn_802F0AF0(s32 result, Unk802F13A0 *message);
BOOL fn_802F0B14(const u8 *left, const u8 *right);
u32 fn_802F0BAC();
u8 fn_802F0BD8(u32 value);
s32 fn_802F0C30();
void fn_802F0D74();
s32 fn_802F0F80(const void *data, u32 size, const Unk802EE180 *arg2);
s32 fn_802F0FAC(void *buffer, u32 size);
s32 fn_802F0FD4(const void *arg0);
s32 fn_802F1014();
s32 fn_802F1044(const u8 *address);
s32 fn_802F107C();
s32 fn_802F1234(const u8 *arg0, u32 size);
s32 fn_802F1308(BOOL arg0);
s32 fn_802F1354(BOOL arg0);
s32 fn_802F13A0(
    const u8 *data, u32 size, u32 stations, s32 flags, u32 *arg4, Unk802F13A0Callback callback, Unk802F13A0 *message);
s32 fn_802F1488();
s32 fn_802F14E4();
void fn_802F156C();
void fn_802F1628();
void fn_802F1688(u32 station, u16 header, const u8 *data, s32 size);
void fn_802F1820(u32 stations);
s32 fn_802F18FC(u8 *buffer, u32 size, u32 stations, BOOL last);
void fn_802F1B0C(s32 count);
s32 fn_802F1BB8(u32 station);
s32 fn_802F1C1C();
s32 fn_802F1CD4();
u32 fn_802F1D98();
s32 fn_802F1DB8();
void fn_802F1EA4();
s32 fn_802F1F30(u32 station, BOOL arg1, BOOL arg2);
void fn_802F2018(u32 station, const u8 *address, const u8 *arg2, u32 arg3);
void fn_802F2158(u32 station, u32 reason, const u8 *address);
void fn_802F2280(u32 station, s32 level);
void fn_802F22BC(u32 station);
BOOL fn_802F22F8(u32 station, u32 tick);
s32 fn_802F2314(u32 station);
s32 fn_802F2320(u32 station);
s32 fn_802F232C(u32 station);
s32 fn_802F2404();
s32 fn_802F254C();
void fn_802F2760();
void fn_802F2808();
void fn_802F2858();
void *fn_802F28AC(void *arg);
void *fn_802F2958(void *arg);
void fn_802F2CA0();
u32 fn_802F2DFC(const Unk802F2DFC *data, u32 size, u16 stations);
u16 fn_802F2FA8(s32 size, u16 arg1, u16 stations);
void fn_802F3078(OSAlarm *alarm, OSContext *context);
void fn_802F30B4(OSAlarm *alarm, OSContext *context);
void fn_802F3144(OSAlarm *alarm, OSContext *context);
s32 fn_802F3158();
s32 fn_802F31A4();
void fn_802F320C();
void fn_802F3264();
void *fn_802F3268(void *arg);
s32 fn_802F3320();
s32 fn_802F3428();
void fn_802F34EC();
void fn_802F35CC(u32 station);
void fn_802F3604(s32 result, Unk802F13A0 *message);
void fn_802F361C(u32 port, s32 station, void *data, u32 size, u32 arg4);
void fn_802F36FC(s32 station, const u8 *address, const u8 *arg2, u32 arg3);
void fn_802F37DC(s32 station, u32 reason, const u8 *address);
s32 fn_802F38A8();
s32 fn_802F39C8(Unk802F13A0Callback callback, Unk802F13A0 *message);
s32 fn_802F3AB0();
void fn_802F3B2C();
void fn_802F3BD4();
void fn_802F3C18(Unk802F3C18 *arg0);
s32 fn_802F3D40();
void fn_802F3DB8(u16 arg0);
u32 fn_802F3F18();
void *fn_802F4008(void *dest, int value, u32 size);
void *fn_802F400C(const void *source, void *dest, u32 size);
void fn_802F40FC(Unk802EF150 *parent, s32 event, u32 arg);
BOOL fn_802F428C(Unk802EF9A0 *transfer, u8 *dest, const Unk802EEEC8 *block);
void *fn_802F433C(void *arg);
void fn_802F4420(s32 result, Unk802F13A0 *sent);
s32 fn_802F4650(Unk802F4650 *config);
s32 fn_802F4910();
u32 fn_802F49BC();
BOOL fn_802F4B30(s32 station, Unk802F4B30 *info);
u32 fn_802F4C20();
u32 fn_802F4CF8();
void fn_802F4D00(BOOL arg0, BOOL arg1);
int fn_802F4D18();
int NETiGetConnectionTypeFromConfigList(u32 wired, u32 wireless, u32 other);
int NETGetStartupErrorCodeEx(int error, int connectionType);
const char *NETGetRexPPCVersionPrintable(void);
int NETGetWirelessMacAddress(void *data);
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
int SOGetSockName(int s, void *sockAddr);
int fn_802F6D84(const char *caller, int s, void *buf, int len, int flags, void *sockFrom);
int fn_802F7024(const char *caller, int s, const void *buf, int len, int flags, const void *sockTo);
void fn_80300C10(Unk80300C10 *state, const u8 *key, u32 keySize);
void fn_80300E68(Unk80300C10 *state, u8 *dest, const u8 *source, u32 size);
}

// HTTP client library (NHTTP).

struct Unk802FEB18;

// Results of the functions that connect, receive and send.
enum {
    UNK802F9978_FAILED   = -1001,
    UNK802F9978_CANCELED = -1002, // mIsCanceled of the request is set
    UNK802F9978_1003     = -1003, // offset past the end of the buffer
};

// Position from which fn_802F974C looks for the end of the first line. The result code is the 3 characters before it.
enum {
    UNK802F974C_START = 12,
};

// Errors of the socket and SSL functions that fn_802F9D24 and NHTTPi_SocSend report as 0 bytes.
enum {
    UNK802F9D24_SOCKET_56 = -56,
    UNK802F9D24_SSL_7     = -7,
    UNK802F9D24_SSL_6     = -6,
};

// State that NHTTPi_GetBgnEndInfoP returns.
// size: 0x800
struct Unk802FFED0 {
    /* 0x000 */ u8 _unk0[0x7C4];
    /* 0x7C4 */ NHTTPAlloc mAllocate;
    /* 0x7C8 */ NHTTPFree mFree;
    /* 0x7CC */ s32 _7CC;
    /* 0x7D0 */ s32 mSocket;   // -1 when there is none
    /* 0x7D4 */ s32 mSslError; // last result of SSLDoHandshake
    /* 0x7D8 */ s32 mError;    // NHTTPErr
    /* 0x7DC */ BOOL mIsThreadStopped;
    /* 0x7E0 */ void *mThreadStack;
    /* 0x7E4 */ u8 _unk7E4[0x1C];
};

// Entry of a circular list of names and values.
// size: 0x18
struct Unk802F7E94 {
    /* 0x00 */ Unk802F7E94 *mPrev;
    /* 0x04 */ Unk802F7E94 *mNext;
    /* 0x08 */ const char *mName;
    /* 0x0C */ const char *mValue;
    /* 0x10 */ s32 mValueSize;
    /* 0x14 */ s32 _14;
};

// Entry of the circular list of the requests that wait for the thread.
// size: 0x14
struct Unk802F81B4 {
    /* 0x00 */ Unk802F81B4 *mPrev;
    /* 0x04 */ Unk802F81B4 *mNext;
    /* 0x08 */ s32 mId;
    /* 0x0C */ NHTTPRequest *volatile mRequest;
    /* 0x10 */ s32 mSocket;
};

// Queue of the requests, from NHTTPi_GetListInfoP.
// size: 0x8
struct Unk802FFED4 {
    /* 0x0 */ Unk802F81B4 *mFirst;
    /* 0x4 */ s32 mNextId;
};

// Request that the thread handles, from NHTTPi_GetReqInfoP.
// size: 0x4
struct Unk802FFEDC {
    /* 0x0 */ Unk802F81B4 *mCurrent;
};

// Lock of the queue and of the list of connections, from NHTTPi_GetMutexInfoP.
// size: 0x1C
struct Unk802FFEEC {
    /* 0x00 */ OSMutex mMutex;
    /* 0x18 */ BOOL mIsInitialized;
};

// Thread of the library, from NHTTPi_GetThreadInfoP.
// size: 0x460
struct Unk802FFEE4 {
    /* 0x000 */ OSMessageQueue mQueue;
    /* 0x020 */ OSMessage mMessages[3];
    /* 0x030 */ OSThread mThread;
    /* 0x348 */ BOOL mIsQueueInitialized;
    /* 0x34C */ u8 _unk34C[0x14];
    /* 0x360 */ char mBuffer[256];
};

// State of the library, from NHTTPi_GetSystemInfoP.
// size: 0xCA0
struct Unk8057AAE0 {
    /* 0x000 */ Unk802FFED0 _000;
    /* 0x800 */ Unk802FFED4 _800;
    /* 0x808 */ Unk802FFEDC _808;
    /* 0x80C */ Unk802FFEEC _80C;
    /* 0x828 */ u8 _unk828[0x18];
    /* 0x840 */ Unk802FFEE4 _840;
};

// Block of the chain that continues mHeader of NHTTPResponse.
// size: 0x204
struct Unk802F8AF8 {
    /* 0x000 */ Unk802F8AF8 *mNext;
    /* 0x004 */ char mData[512];
};

// Gives the buffer that replaces *buffer when the data no longer fits, and its size.
typedef char *(*Unk802F8618Resize)(
    char **buffer, u32 *size, s32 dataSize, NHTTPAlloc allocate, NHTTPFree free, void *arg);
typedef void (*Unk802F8618Release)(char *buffer, NHTTPFree free, void *arg);

// Response. The first 1024 bytes of the header are in mHeader, the next ones in mHeaderBlocks.
// size: 0x43C
struct NHTTPResponse {
    /* 0x000 */ volatile s32 mHeaderSize;
    /* 0x004 */ s32 mBodySize;
    /* 0x008 */ s32 _8;
    /* 0x00C */ s32 _C;
    /* 0x010 */ BOOL _10;
    /* 0x014 */ BOOL mHasResultCode;
    /* 0x018 */ s32 mResultCode;
    /* 0x01C */ volatile u32 mBufferSize;
    /* 0x020 */ void *_20;
    /* 0x024 */ void *_24;
    /* 0x028 */ char *mBuffer;
    /* 0x02C */ Unk802F8618Resize mResize;
    /* 0x030 */ Unk802F8618Release mRelease;
    /* 0x034 */ Unk802F8AF8 *mHeaderBlocks;
    /* 0x038 */ char mHeader[1024];
    /* 0x438 */ void *mUserParam;
};

// Gives the next part of the body of a request. The name is NULL for a raw body.
typedef s32 (*Unk802FEEE0PostSend)(
    const char *name, const char **postData, u32 *postDataSize, u32 position, void *userParam);

// Request.
// size: 0x248
struct NHTTPRequest {
    /* 0x000 */ BOOL mIsCanceled;
    /* 0x004 */ BOOL mIsQueued;
    /* 0x008 */ BOOL mIsHttps; // the address starts with "https://"
    /* 0x00C */ BOOL mHasProxy;
    /* 0x010 */ s32 _10;
    /* 0x014 */ s32 mHostEnd;   // position in mUrl
    /* 0x018 */ s32 mPathStart; // position in mUrl
    /* 0x01C */ s32 mMethod;
    /* 0x020 */ s32 mPort;
    /* 0x024 */ char *mUrl;
    /* 0x028 */ char *mHostName;
    /* 0x02C */ NHTTPResponse *mResponse;
    /* 0x030 */ Unk802F7E94 *mHeaders;
    /* 0x034 */ Unk802F7E94 *mPostFields;
    /* 0x038 */ char mMultipartBound[20]; // starts with "--"
    /* 0x04C */ u8 _unk4C[0x60];
    /* 0x0AC */ s32 mSslId;
    /* 0x0B0 */ const char *mClientCert;
    /* 0x0B4 */ u32 mClientCertSize;
    /* 0x0B8 */ const char *mPrivateKey;
    /* 0x0BC */ u32 mPrivateKeySize;
    /* 0x0C0 */ const char *mRootCA;
    /* 0x0C4 */ u32 mRootCASize;
    /* 0x0C8 */ s32 _C8;           // 1: fn_80300964 is called and mClientCert is not used
    /* 0x0CC */ u32 mVerifyOption; // first argument of SSLNew
    /* 0x0D0 */ s32 _D0;
    /* 0x0D4 */ char mProxyHostName[256];
    /* 0x1D4 */ s32 mProxyPort;
    /* 0x1D8 */ char mProxyAuthorization[92];
    /* 0x234 */ s32 mProxyAuthorizationSize;
    /* 0x238 */ int mReceiveBufferSize;
    /* 0x23C */ const char *mPostData;
    /* 0x240 */ s32 mPostDataSize;
    /* 0x244 */ Unk802FEEE0PostSend mPostSendCallback;
};

// Methods, in the order of the strings that fn_802FD434 sends for them.
enum {
    UNK802F8CC0_GET          = 0,
    UNK802F8CC0_POST         = 1,
    UNK802F8CC0_HEAD         = 2,
    UNK802F8CC0_METHOD_COUNT = 3,
};

// Forms of the body of a request.
enum {
    UNK802FAC18_RAW         = 0,
    UNK802FAC18_MULTIPART   = 1,
    UNK802FAC18_URL_ENCODED = 2,
};

// Results of the functions that send a request.
enum {
    UNK802FAD1C_SENT   = 0,
    UNK802FAD1C_FAILED = 1,
    // The last send returned 0: the thread repeats the request, and connects again unless mIsKeepAlive is set.
    UNK802FAD1C_CLOSED  = 2,
    UNK802FAD1C_NO_DATA = 3, // the data of the body is missing
};

// Events of the callback of a connection.
enum {
    UNK802FEB18_POST_SEND   = 1,
    UNK802FEB18_BUFFER_FULL = 2,
    UNK802FEB18_END         = 4,
};

// Argument of UNK802FEB18_POST_SEND, which NHTTPi_PostSendCallback fills.
// size: 0x10
struct Unk802FFAF8 {
    /* 0x0 */ const char *mName;
    /* 0x4 */ const char *mPostData;
    /* 0x8 */ u32 mPostDataSize;
    /* 0xC */ u32 mPosition;
};

// Argument of UNK802FEB18_BUFFER_FULL, which NHTTPi_BufferFullCallback fills from the response.
// size: 0xC
struct Unk802FFBE0 {
    /* 0x0 */ char *mBuffer;
    /* 0x4 */ u32 mBufferSize;
    /* 0x8 */ s32 mBodySize;
};

typedef s32 (*Unk802FEB18Callback)(Unk802FEB18 *connection, s32 event, void *arg);

// Connection: a request and its response.
// size: 0x50
struct Unk802FEB18 {
    /* 0x00 */ s32 _0;
    /* 0x04 */ s32 mError;
    /* 0x08 */ s32 mSslError; // last result of SSLDoHandshake
    /* 0x0C */ OSCond mCond;
    /* 0x14 */ OSMutex mMutex;
    /* 0x2C */ NHTTPRequest *mRequest;
    /* 0x30 */ NHTTPResponse *mResponse;
    /* 0x34 */ s32 mId;
    /* 0x38 */ Unk802FEB18Callback mCallback;
    /* 0x3C */ Unk802FEB18 *mNext;
    /* 0x40 */ const char *mPostData;
    /* 0x44 */ u32 mPostDataSize;
    /* 0x48 */ s32 mVirtualContentLength;
    /* 0x4C */ NHTTPRequestCallback mRequestCallback;
};

// Operations of NHTTPi_ControlConnectionList.
enum {
    UNK802FF858_FIND          = 0,
    UNK802FF858_FIND_REQUEST  = 1,
    UNK802FF858_FIND_RESPONSE = 2,
    UNK802FF858_ADD           = 3,
    UNK802FF858_REMOVE        = 4,
};

// Work of NHTTPi_CommThreadProcMain, kept from one request to the next.
// size: >= 0x340
struct Unk802FE914 {
    /* 0x000 */ s32 mId;
    /* 0x004 */ char mHostName[256];
    /* 0x104 */ char mDiscardBuffer[512];
    /* 0x304 */ char _304[14];
    /* 0x312 */ u8 _unk312[0x2];
    /* 0x314 */ u32 mAddress;
    /* 0x318 */ u32 mLastAddress;
    /* 0x31C */ s32 mPort;
    /* 0x320 */ s32 mLastPort;
    /* 0x324 */ s32 mBufferUsed;
    /* 0x328 */ s32 mPosition;
    /* 0x32C */ s32 mContentLength; // -1 when the response does not give it
    /* 0x330 */ s32 mError;
    /* 0x334 */ BOOL mIsRetry;
    /* 0x338 */ BOOL mIsKeepAlive;
    /* 0x33C */ BOOL mIsChunked;
};

// The library is C code.
extern "C" {
void fn_802F7B34(Unk802FFED0 *arg0);
void *NHTTPi_alloc(u32 size, int align);
void NHTTPi_free(void *block);
void NHTTPi_SetError(Unk802FFED0 *arg0, s32 error);
void NHTTPi_SetSSLError(Unk802FFED0 *arg0, s32 sslError);
s32 NHTTPi_GetSSLError(Unk802FFED0 *arg0);
BOOL fn_802F7C18(Unk8057AAE0 *arg0, NHTTPAlloc allocate, NHTTPFree free, OSPriority priority);
void NHTTPi_CleanupAsync(Unk8057AAE0 *arg0, NHTTPCleanupCallback callback);
BOOL fn_802F7E94(Unk802F7E94 **list, Unk802FFED0 *arg1, const char *name, const char *value);
Unk802F7E94 *NHTTPi_getHdrFromList(Unk802F7E94 **list);
BOOL NHTTP_AddHeaderField(NHTTPRequest *request, Unk802FFED0 *arg1, const char *name, const char *value);
BOOL fn_802F8028(NHTTPRequest *request, Unk802FFED0 *arg1, const char *name, const char *value);
void NHTTPi_InitListInfo(Unk802FFED4 *arg0);
s32 NHTTPi_setReqQueue(Unk802FFED4 *arg0, NHTTPRequest *request);
BOOL NHTTPi_freeReqQueue(Unk802FFED4 *arg0, Unk802FFEEC *lock, s32 id);
void NHTTPi_allFreeReqQueue(Unk802FFED4 *arg0, Unk802FFEEC *lock);
Unk802F81B4 *NHTTPi_getReqFromReqQueue(Unk802FFED4 *arg0);
void NHTTPi_InitMutexInfo(Unk802FFEEC *lock);
void NHTTPi_initLockReqList(Unk802FFEEC *lock);
void NHTTPi_exitLockReqList();
void NHTTPi_lockReqList(Unk802FFEEC *lock);
void NHTTPi_unlockReqList(Unk802FFEEC *lock);
BOOL NHTTPi_createCommThread(Unk802FFEE4 *arg0, OSPriority priority, u8 *stack);
void NHTTPi_destroyCommThread(Unk802FFEE4 *arg0, Unk802FFED0 *arg1);
void NHTTPi_idleCommThread(Unk802FFEE4 *arg0);
void NHTTPi_kickCommThread(Unk802FFEE4 *arg0);
void *NHTTPi_CommThreadProc(void *arg);
s32 NHTTPi_findNextLineHdrRecvBuf(const NHTTPResponse *response, s32 start, s32 end, s32 *colon, s32 *lineEndSize);
s32 NHTTPi_skipSpaceHdrRecvBuf(const NHTTPResponse *response, s32 start, s32 end);
s32 fn_802F8908(const NHTTPResponse *response, s32 start, s32 end, const char *text, char terminator);
BOOL NHTTPi_loadFromHdrRecvBuf(const NHTTPResponse *response, char *dest, s32 position, s32 size);
BOOL NHTTPi_isRecvBufFull(NHTTPResponse *response, u32 position);
s32 NHTTPi_RecvBuf(NHTTPRequest *request, s32 socket, s32 position, s32 flags);
s32 NHTTPi_RecvBufN(NHTTPRequest *request, s32 socket, u32 position, s32 size, s32 flags);
void NHTTPi_InitRequestInfo(Unk802FFEDC *arg0);
NHTTPRequest *fn_802F8CC0(Unk802FFED0 *arg0,
                          const char *url,
                          s32 method,
                          char *buffer,
                          u32 bufferSize,
                          void *userParam,
                          Unk802F8618Resize resize,
                          Unk802F8618Release release);
void NHTTP_DestroyRequest(Unk8057AAE0 *arg0, NHTTPRequest *request);
BOOL NHTTPi_destroyRequestObject(Unk802FFEEC *lock, NHTTPRequest *request);
s32 NHTTP_SendRequestAsync(Unk8057AAE0 *arg0, NHTTPRequest *request);
BOOL NHTTP_CancelRequestAsync(Unk8057AAE0 *arg0, s32 id);
void NHTTPi_cancelAllRequests(Unk8057AAE0 *arg0);
void NHTTP_DestroyResponse(Unk802FFEEC *lock, NHTTPResponse *response);
s32 fn_802F974C(const NHTTPResponse *response, const char *name, s32 *position);
s32 NHTTPi_SocOpen(NHTTPRequest *request);
s32 NHTTPi_SocClose(Unk802FFEEC *lock, NHTTPRequest *request, s32 socket);
s32 NHTTPi_SocConnect(Unk802FFED0 *arg0, Unk802FFEEC *lock, NHTTPRequest *request, s32 socket, u32 address, s32 port);
s32 fn_802F9A38(Unk802FFED0 *arg0, Unk802FFEEC *lock, NHTTPRequest *request, s32 socket);
s32 fn_802F9B80(s32 socket, char *dest, s32 size, s32 flags);
s32 fn_802F9D24(const NHTTPRequest *request, s32 socket, char *dest, s32 size, s32 flags);
s32 NHTTPi_SocSend_sub(s32 socket, const char *data, s32 size, s32 flags);
s32 NHTTPi_SocSend(const NHTTPRequest *request, s32 socket, const char *data, s32 size, s32 flags);
void NHTTPi_SocCancel(Unk802FFEEC *lock, NHTTPRequest *request, s32 socket);
u32 NHTTPi_resolveHostname(NHTTPRequest *request, const char *name);
void NHTTPi_memcpy(void *dest, const void *source, s32 size);
s32 NHTTPi_strlen(const char *text);
int NHTTPi_strcmp(const char *arg0, const char *arg1);
void NHTTPi_memclr(void *dest, s32 size);
s32 NHTTPi_strnicmp(const char *arg0, const char *arg1, s32 size);
s32 NHTTPi_getUrlEncodedSize(const char *text);
s32 NHTTPi_getUrlEncodedSize2(const char *text, s32 size);
s32 NHTTPi_encodeUrlChar(char *dest, char character);
s32 NHTTPi_strToHex(const char *text, s32 size);
s32 NHTTPi_strToInt(const char *text, s32 size);
s32 NHTTPi_intToStr(char *dest, u32 value);
s32 NHTTPi_compareToken(const char *arg0, const char *arg1);
s32 NHTTPi_strtonum(const char *text, u32 size);
s32 fn_802FA7C8(const char *text, s32 size, const char *pattern, s32 patternSize);
s32 NHTTPi_Base64Encode(char *dest, const char *source);
void NHTTPi_InitThreadInfo(Unk802FFEE4 *arg0);
void NHTTPi_IsCreateCommThreadMessageQueueOn(Unk802FFEE4 *arg0);
BOOL NHTTPi_IsCreateCommThreadMessageQueue(Unk802FFEE4 *arg0);
s32 fn_802FAF78(Unk802FE914 *work);
BOOL fn_802FB714(Unk802FE914 *work);
s32 fn_802FB8F8(Unk802FE914 *work);
s32 fn_802FBB50(Unk802FE914 *work);
s32 fn_802FC850(Unk802FE914 *work);
BOOL fn_802FD1B0(Unk802FE914 *work);
s32 fn_802FD338(Unk802FE914 *work);
s32 fn_802FD434(Unk802FE914 *work);
BOOL fn_802FDE70(Unk802FE914 *work);
BOOL fn_802FE050(Unk802FE914 *work);
BOOL fn_802FE34C(Unk802FE914 *work);
void NHTTPi_CommThreadProcMain();
Unk802FEB18 *
fn_802FEB18(const char *url, s32 method, char *buffer, u32 bufferSize, Unk802FEB18Callback callback, void *userParam);
s32 NHTTPStartConnection(Unk802FEB18 *connection);
s32 NHTTPGetBodyBuffer(Unk802FEB18 *connection, char **buffer, u32 *bufferSize);
void *NHTTPGetUserParam(Unk802FEB18 *connection);
s32 NHTTPGetConnectionError(Unk802FEB18 *connection);
s32 fn_802FEE28(NHTTPAlloc allocate, NHTTPFree free, OSPriority priority);
s32 fn_802FEEE0(Unk802FEB18 *connection, s32 event, void *arg);
NHTTPRequest *NHTTPCreateRequest(
    const char *url, s32 method, char *buffer, u32 bufferSize, NHTTPRequestCallback requestCallback, void *userParam);
NHTTPRequest *NHTTPCreateRequestEx(const char *url,
                                   s32 method,
                                   char *buffer,
                                   u32 bufferSize,
                                   NHTTPRequestCallback requestCallback,
                                   void *userParam,
                                   Unk802F8618Resize resize,
                                   Unk802F8618Release release);
s32 fn_802FF1A0(void *object, const char *name, const char *value);
s32 fn_802FF238(void *object, const char *name, const char *value);
s32 NHTTPGetBodyAll(NHTTPResponse *response, char **buffer);
s32 NHTTPGetResultCode(void *object);
s32 NHTTPSetVerifyOption(void *object, u32 verifyOption);
s32 fn_802FF514(void *object, const char *hostName, s32 port, const char *name, const char *password);
s32 fn_802FF798(void *object);
s32 fn_802FF800(void *object);
s32 NHTTPi_CommitConnectionList(Unk802FFEEC *lock, Unk802FEB18 *connection);
s32 NHTTPi_OmitConnectionList(Unk802FFEEC *lock, Unk802FEB18 *connection);
NHTTPRequest *NHTTPi_Connection2Request(Unk802FFEEC *lock, Unk802FEB18 *connection);
NHTTPResponse *NHTTPi_Connection2Response(Unk802FFEEC *lock, Unk802FEB18 *connection);
Unk802FEB18 *NHTTPi_Request2Connection(Unk802FFEEC *lock, NHTTPRequest *request);
Unk802FEB18 *NHTTPi_Response2Connection(Unk802FFEEC *lock, NHTTPResponse *response);
Unk802FEB18 *NHTTPi_GetConnection(Unk802FFEEC *lock, Unk802FEB18 *connection);
NHTTPRequest *NHTTPi_GetRequest(Unk802FFEEC *lock, void *object);
NHTTPResponse *NHTTPi_GetResponse(Unk802FFEEC *lock, void *object);
s32 NHTTPi_GetConnectionListLength();
s32 NHTTPi_PostSendCallback(Unk802FFEEC *lock, Unk802FEB18 *connection, const char *name, u32 position);
void NHTTPi_BufferFullCallback(Unk802FFEEC *lock, Unk802FEB18 *connection);
void NHTTPi_ReceivedCallback(Unk802FFEEC *lock, Unk802FEB18 *connection);
void NHTTPi_CompleteCallback(Unk802FFEEC *lock, Unk802FEB18 *connection);
Unk8057AAE0 *NHTTPi_GetSystemInfoP();
Unk802FFED0 *NHTTPi_GetBgnEndInfoP(Unk8057AAE0 *arg0);
Unk802FFED4 *NHTTPi_GetListInfoP(Unk8057AAE0 *arg0);
Unk802FFEDC *NHTTPi_GetReqInfoP(Unk8057AAE0 *arg0);
Unk802FFEE4 *NHTTPi_GetThreadInfoP(Unk8057AAE0 *arg0);
Unk802FFEEC *NHTTPi_GetMutexInfoP(Unk8057AAE0 *arg0);
void NHTTPi_SetVirtualContentLength(Unk802FEB18 *connection, s32 virtualContentLength);
s32 NHTTPi_GetVirtualContentLength(Unk802FEB18 *connection);
SSLId SSLNew(u32 verifyOption, const char *serverName);
SSLResult SSLConnect(SSLId sslId, SSLSocket socket);
SSLResult SSLDoHandshake(SSLId sslId);
SSLResult SSLRead(SSLId sslId, char *buf, u32 bufSize);
SSLResult SSLWrite(SSLId sslId, const char *buf, u32 bufSize);
SSLResult SSLShutdown(SSLId sslId);
SSLResult SSLSetClientCert(
    SSLId sslId, const char *clientCertData, u32 clientCertSize, const char *privateKeyData, u32 privateKeySize);
SSLResult fn_80300964(SSLId sslId);
SSLResult SSLSetRootCA(SSLId sslId, const char *rootCAData, u32 rootCASize);
SSLResult fn_80300B58(SSLId sslId);
void SSL_InitMutex(OSMutex *mutex);
void SSL_LockMutex(OSMutex *mutex);
void SSL_UnlockMutex(OSMutex *mutex);
}
