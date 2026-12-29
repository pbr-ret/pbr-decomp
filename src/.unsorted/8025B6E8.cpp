#include ".unsorted/8025B6E8.hpp"

#include ".unsorted/8025DCC0.hpp"
#include ".unsorted/8025E348.hpp"
#include ".unsorted/8031C124.hpp"
#include "decomp.h"

#include <cstdio>
#include <cstring>
#include <revolution/os.h>

#include "common.hpp"

/* 0x80424F60 */ Unk80424F60 lbl_80424F60 = {
    fn_8025E474,
    fn_8025E4D0,
    8,
    1,
    0x3FFF15,
    0xFFFFFFFF,
    0,
    4000,
    200,
    15,
    4,
    4,
    TRUE,
    0,
    4,
};

/* 0x8063F958 */ Unk802F13A0Callback lbl_8063F958;
/* 0x8063F95C */ Unk802F13A0Callback lbl_8063F95C;

/* 0x804FE520 */ Unk804FE520 lbl_804FE520;
/* 0x804FE930 */ Unk8025BAB8 lbl_804FE930[256];

// TODO Name; first step of the DS link start-up, called by fn_80262B00
void fn_8025B6E8() {
    fn_8025BA00();
}

// TODO Name; fn_80262B04 registers fn_80262BDC with index 4
s32 fn_8025B6EC(u32 index, Unk802F0588Callback callback) {
    if (index >= 16) {
        return -1;
    }
    u16 entry = index;
    lbl_80424F60.mPorts[entry].mCallback = callback;
    lbl_80424F60.mPorts[entry]._4 = 2;
    return 0;
}

// TODO Name; called back when a message of fn_8025B768 completes
s32 fn_8025B720(Unk802F13A0Callback callback) {
    lbl_8063F95C = callback;
    return 0;
}

// TODO Name; completion of the messages queued by fn_8025B768
void fn_8025B72C(s32 result, Unk802F13A0 *message) {
    lbl_8063F95C(result, message);
    // The message is the first member of its pool entry
    fn_8025BB50((Unk8025BAB8 *)message);
}

// TODO Name; fn_802620F0 passes a mask of stations, 4 and an outgoing packet
s32 fn_8025B768(u16 arg0, u32 arg1, void *data, u32 size) {
    u32 stations = arg0;
    Unk8025BAB8 *entry = fn_8025BAB8();
    if (entry == NULL) {
        return MP_RESULT_NOT_ENOUGH_MEMORY;
    }
    entry->_00._00 = data;
    return fn_802F13A0(static_cast<const u8 *>(data), size, stations, arg1, &entry->_38, fn_8025B72C, &entry->_00);
}

// TODO Name; called back when a message of fn_8025B838 completes
s32 fn_8025B7F0(Unk802F13A0Callback callback) {
    lbl_8063F958 = callback;
    return 0;
}

// TODO Name; completion of the messages queued by fn_8025B838
void fn_8025B7FC(s32 result, Unk802F13A0 *message) {
    lbl_8063F958(result, message);
    // The message is the first member of its pool entry
    fn_8025BB50((Unk8025BAB8 *)message);
}

// TODO Name; replaces the 0x70 bytes set by fn_8025B968 while the library runs
s32 fn_8025B838(const void *data, u32 size) {
    Unk8025BAB8 *entry = fn_8025BAB8();
    if (entry == NULL) {
        return MP_RESULT_NOT_ENOUGH_MEMORY;
    }
    s32 result = fn_802F1234(static_cast<const u8 *>(data), size);
    if (result < 0) {
        return result;
    }
    return fn_802F39C8(fn_8025B7FC, &entry->_00);
}

// TODO Name
void fn_8025B8B4(u32 arg0) {
    lbl_80424F60._28 = arg0;
}

// TODO Name
void fn_8025B8C4(u32 arg0) {
    lbl_80424F60._2C = arg0;
}

// TODO Name
void fn_8025B8D4(u32 arg0) {
    lbl_80424F60._10 = arg0;
}

// TODO Name
void fn_8025B8E4(u32 arg0) {
    lbl_80424F60._14 = arg0;
}

// TODO Name; fn_80261A64 uses it as the maximum number of queued messages
s32 fn_8025B8F4() {
    return lbl_80424F60._38;
}

// TODO Name; arg1 also applies the flag to the running library
void fn_8025B904(BOOL arg0, BOOL arg1) {
    lbl_80424F60._30 = arg0 != 0;
    if (arg1) {
        fn_802F1308(arg0);
        fn_802F38A8();
    }
}

// TODO Name
void fn_8025B948(u32 arg0) {
    lbl_80424F60._24 = arg0;
}

// TODO Name
void fn_8025B958(u16 arg0) {
    lbl_80424F60._20 = arg0;
}

// TODO Name; data that fn_8025B838 replaces once the library runs
void fn_8025B968(const void *data, u32 size) {
    if (size > sizeof(lbl_80424F60.mData)) {
        size = sizeof(lbl_80424F60.mData);
    }
    memset(lbl_80424F60.mData, 0, sizeof(lbl_80424F60.mData));
    memcpy(lbl_80424F60.mData, data, size);
    lbl_80424F60.mDataSize = size;
}

// TODO Name
void fn_8025B9DC(u32 arg0) {
    lbl_80424F60._18 = arg0;
}

// TODO Name; starts the MP library
s32 fn_8025B9EC() {
    return fn_802F0588(&lbl_80424F60);
}

// TODO Name; stops the MP library
s32 fn_8025B9F8() {
    return fn_802F0760();
}

// TODO Name; the caller passes the index of a connected station
s32 fn_8025B9FC(u32 arg0) {
    return fn_802F1BB8(arg0);
}

// TODO Name; marks every entry of the message pool as free
void fn_8025BA00() {
    lbl_804FE520._000 = ARRAY_LENGTH(lbl_804FE930);
    lbl_804FE520._004 = 0;
    lbl_804FE520._008 = 0;
    for (s32 i = 0; i < 256; i++) {
        lbl_804FE520._00C[i] = &lbl_804FE930[i];
    }
}

// TODO Name; takes a cleared entry from the message pool
Unk8025BAB8 *fn_8025BAB8() {
    if (lbl_804FE520._000 == 0) {
        return NULL;
    }
    BOOL enabled = OSDisableInterrupts();
    Unk8025BAB8 *entry = lbl_804FE520._00C[lbl_804FE520._008];
    lbl_804FE520._000--;
    lbl_804FE520._008++;
    if (lbl_804FE520._008 >= ARRAY_LENGTH(lbl_804FE520._00C)) {
        lbl_804FE520._008 = 0;
    }
    OSRestoreInterrupts(enabled);
    memset(entry, 0, sizeof(Unk8025BAB8));
    return entry;
}

// TODO Name; returns an entry to the message pool
void fn_8025BB50(Unk8025BAB8 *entry) {
    BOOL enabled = OSDisableInterrupts();
    lbl_804FE520._000++;
    lbl_804FE520._00C[lbl_804FE520._004] = entry;
    lbl_804FE520._004++;
    if (lbl_804FE520._004 >= ARRAY_LENGTH(lbl_804FE520._00C)) {
        lbl_804FE520._004 = 0;
    }
    OSRestoreInterrupts(enabled);
}

// Percentages, in descending order.
/* 0x803FD928 */ static const u8 lbl_803FD928[101] = {
    100, 99, 99, 99, 99, 99, 99, 99, 98, 98, 98, 98, 97, 97, 97, 96, 96, 95, 95, 94, 94, 93, 92, 92, 91, 90,
    89,  88, 87, 86, 85, 84, 82, 81, 80, 78, 77, 75, 73, 72, 70, 68, 67, 65, 63, 61, 59, 57, 55, 53, 51, 49,
    47,  45, 43, 41, 39, 37, 35, 34, 32, 30, 28, 27, 25, 23, 22, 21, 19, 18, 17, 15, 14, 13, 12, 11, 10, 9,
    9,   8,  7,  6,  6,  5,  5,  4,  4,  3,  3,  3,  2,  2,  2,  2,  2,  1,  1,  1,  1,  1,  0,
};

// TODO Name; inverse of lbl_803FD928
// TODO Does not match yet: the counter is cleared after the address of the table is complete, not before.
u8 fn_8025BBC0(s32 arg0) {
    u8 i;
    for (i = 0; i <= 100; i++) {
        if (arg0 >= lbl_803FD928[i]) {
            return i;
        }
    }
    return 100;
}

// TODO Name; writes the "win" part of the matchmaking filter, wider by 10 per unit of arg2
s32 fn_8025BBFC(char *dst, s32 arg1, s32 arg2) {
    s32 low;
    s32 high;

    if (arg1 < 0) {
        arg1 = 0;
    }
    if (arg1 > 100) {
        arg1 = 100;
    }

    s32 center = lbl_803FD928[arg1];
    if (center <= 15) {
        low = 0;
        high = 30;
    } else if (center <= 85) {
        low = center - 15;
        high = center + 15;
    } else {
        low = 70;
        high = 100;
    }

    low -= arg2 * 10;
    high += arg2 * 10;
    if (low < 0) {
        low = 0;
    }
    if (high > 100) {
        high = 100;
    }

    s32 min = fn_8025BBC0(high);
    s32 max = fn_8025BBC0(low);
    sprintf(dst, "win >= %d and win <= %d", min, max);
    return 0;
}

/* 0x80502530 */ OSMutex lbl_80502530;
/* 0x8063F960 */ s32 lbl_8063F960;

// TODO Name; allocation callback of the SO library
void *fn_8025BCD8(u32 name, s32 size) {
    void *block = NULL;
    if (size > 0) {
        OSLockMutex(&lbl_80502530);
        block = fn_8025E47C(size);
        OSUnlockMutex(&lbl_80502530);
    }
    return block;
}

// TODO Name; free callback of the SO library
void fn_8025BD40(u32 name, void *block, s32 size) {
    if (block != NULL && size > 0) {
        OSLockMutex(&lbl_80502530);
        fn_8025E4D0(block);
        OSUnlockMutex(&lbl_80502530);
    }
}

// TODO Name; error of the last fn_8025BDA4
s32 fn_8025BD9C() {
    return lbl_8063F960;
}

// TODO Name; starts the SO library
// TODO Does not match yet: its strings are addressed from the start of the data of this file, not from the first of
// them.
BOOL fn_8025BDA4() {
    OSInitMutex(&lbl_80502530);

    OSReport("SOInit() ");
    SOLibraryConfig config;
    memset(&config, 0, sizeof(config));
    config.alloc = fn_8025BCD8;
    config.free = fn_8025BD40;
    s32 result = SOInit(&config);
    if (result != 0) {
        OSReport("failed (%d)\n", result);
        lbl_8063F960 = result;
        return FALSE;
    }
    OSReport("success\n");

    OSReport("SOStartup() ");
    result = SOStartup();
    if (result != 0) {
        OSReport("SOFinish() ");
        SOFinish();
        OSReport("failed (%d)\n", result);
        lbl_8063F960 = result;
        return FALSE;
    }
    OSReport("success\n");
    lbl_8063F960 = 0;
    return TRUE;
}

// TODO Name; stops the SO library
void fn_8025BEB4() {
    OSReport("SOCleanup() ");
    SOCleanup();
    OSReport("SOFinish() ");
    SOFinish();
    OSReport("Done\n");
}

#define ENC_SEED_ENC_MAGIC 0xA4B3C2D1

/* 0x8063F968 */ static s32 sEncryptStreamState;

static void SeedKeyStream(u32 seed) {
    sEncryptStreamState = seed | (seed << 16);
}

static u8 KeyStreamNext() {
    sEncryptStreamState = (69 * sEncryptStreamState + 4369) % 0x80000000;
    return (sEncryptStreamState >> 16) & 0xFF;
}

HTTPB64EncodeResult HTTPB64_EncryptAndEncodeB64(u32 dwcProfileID, const u8 *in, s32 length, u8 *out, s32 outSize) {
    u8 *buffer;
    u32 encryptionSeed = 0;
    s32 i;

    if (outSize < (s32)HTTPB64_CalcEncodedSize(length + 8) + 1) {
        return HTTP_B64_ENCODE_ERROR_INSUFFICIENT_BUFFER_SIZE;
    }

    buffer = (u8 *)fn_8031C8EC(0, length + 8);
    if (buffer == NULL) {
        return HTTP_B64_ENCODE_ERROR_ALLOC_FAIL;
    }

    encryptionSeed += (u8)((dwcProfileID >> 24) & 0xFF);
    encryptionSeed += (u8)((dwcProfileID >> 16) & 0xFF);
    encryptionSeed += (u8)((dwcProfileID >> 8) & 0xFF);
    encryptionSeed += (u8)((dwcProfileID >> 0) & 0xFF);

    for (i = 0; i < length; i++) {
        encryptionSeed += in[i];
    }

    SeedKeyStream(encryptionSeed);

    buffer[4] = ((dwcProfileID >> 0) & 0xFF) ^ KeyStreamNext();
    buffer[5] = ((dwcProfileID >> 8) & 0xFF) ^ KeyStreamNext();
    buffer[6] = ((dwcProfileID >> 16) & 0xFF) ^ KeyStreamNext();
    buffer[7] = ((dwcProfileID >> 24) & 0xFF) ^ KeyStreamNext();

    for (i = 0; i < length; i++) {
        buffer[8 + i] = in[i] ^ KeyStreamNext();
    }

    encryptionSeed ^= ENC_SEED_ENC_MAGIC;

    buffer[0] = (encryptionSeed >> 24) & 0xFF;
    buffer[1] = (encryptionSeed >> 16) & 0xFF;
    buffer[2] = (encryptionSeed >> 8) & 0xFF;
    buffer[3] = (encryptionSeed >> 0) & 0xFF;

    fn_803390EC((const char *)buffer, (char *)out, length + 8, 2);

    out[HTTPB64_CalcEncodedSize(length + 8)] = '\0';

    fn_8031C988(0, buffer, 0);

    return HTTP_B64_ENCODE_SUCCESS;
}

u32 HTTPB64_CalcEncodedSize(u32 decodedSize) {
    u32 padding = (decodedSize % 3 != 0) ? 1 : 0;
    return (decodedSize / 3 + padding) * 4;
}

#define HASH_SIZE 20

/* 0x80425110 */ static struct {
    /* 0x00 */ s32 readyState;
    /* 0x04 */ s32 requestHandle;
    /* 0x08 */ s32 errorCode;
    /* 0x0C */ s32 responseLength;
    /* 0x10 */ s32 dwcProfileID;
    /* 0x14 */ void *data;
    /* 0x18 */ s32 dataSize;
    /* 0x1C */ void *response;
    /* 0x20 */ s32 maxResponseLength;
    /* 0x24 */ char *url;
    /* 0x28 */ char *hashStr;
    /* 0x2C */ char *b64DataStr;
    /* 0x30 */ s32 encodedDataSize;
} sHttpData = {HTTP_STATUS_IDLE, 0, 0, 0};

static void HTTP_SetErrorCode(s32 requestHandle) {
    switch (requestHandle) {
        case DWC_GHTTP_IN_ERROR:            sHttpData.errorCode = DWC_ERROR_GHTTP_IN_ERROR; break;
        case DWC_GHTTP_INVALID_POST:        sHttpData.errorCode = DWC_ERROR_GHTTP_INVALID_POST; break;
        case DWC_GHTTP_INSUFFICIENT_MEMORY: sHttpData.errorCode = DWC_ERROR_GHTTP_INSUFFICIENT_MEMORY; break;
        case DWC_GHTTP_INVALID_FILE_NAME:   sHttpData.errorCode = DWC_ERROR_GHTTP_INVALID_FILE_NAME; break;
        case DWC_GHTTP_INVALID_BUFFER_SIZE: sHttpData.errorCode = DWC_ERROR_GHTTP_INVALID_BUFFER_SIZE; break;
        case DWC_GHTTP_INVALID_URL:         sHttpData.errorCode = DWC_ERROR_GHTTP_INVALID_URL; break;
        case DWC_GHTTP_UNSPECIFIED_ERROR:   sHttpData.errorCode = DWC_ERROR_GHTTP_UNSPECIFIED_ERROR; break;
        default:                            sHttpData.errorCode = DWC_ERROR_GHTTP_IN_ERROR;
    }
}

// TODO Does not match yet: sHttpData and the strings are addressed from the start of the data of this file, not from
// sHttpData.
static void HTTP_RequestCompletedCallback(const char *responseText, s32 length, s32 result, void *unused) {
    sHttpData.requestHandle = -1;

    if (sHttpData.readyState == HTTP_STATUS_IDLE) {
        return;
    }

    if (result == UNK_80353C6C_SUCCESS) {
        switch (sHttpData.readyState) {
            case HTTP_STATUS_TOKEN_PENDING:
                if (length == 32) {
                    // The digest is stored in the second half of the hash string, which is overwritten when the
                    // digest is turned into hexadecimal
                    u8 *responseHash = (u8 *)(sHttpData.hashStr + HASH_SIZE);
                    char saltedResponseText[20 + 32 + 1];
                    const char hexDigits[] = "0123456789abcdef";

                    strcpy(saltedResponseText, "YsAdeqvoLeC53r16DvWo");
                    strncat(saltedResponseText, responseText, (u32)length);

                    fn_80331A4C(responseHash, (const u8 *)saltedResponseText, strlen(saltedResponseText));

                    strcat(sHttpData.url, "&hash=");

                    for (int i = 0; i < HASH_SIZE; i++) {
                        sHttpData.hashStr[i * 2] = hexDigits[responseHash[i] >> 4];
                        sHttpData.hashStr[i * 2 + 1] = hexDigits[responseHash[i] & 0xF];
                    }

                    sHttpData.hashStr[HASH_SIZE * 2] = '\0';
                    strcat(sHttpData.url, "&data=");
                    HTTPB64EncodeResult b64EncodeResult = HTTPB64_EncryptAndEncodeB64((u32)sHttpData.dwcProfileID,
                                                                                      (u8 *)sHttpData.data,
                                                                                      sHttpData.dataSize,
                                                                                      (u8 *)sHttpData.b64DataStr,
                                                                                      sHttpData.encodedDataSize);

                    switch (b64EncodeResult) {
                        case HTTP_B64_ENCODE_SUCCESS:          break;
                        case HTTP_B64_ENCODE_ERROR_ALLOC_FAIL:
                        case HTTP_B64_ENCODE_ERROR_INSUFFICIENT_BUFFER_SIZE:
                            sHttpData.readyState = HTTP_STATUS_IDLE;
                            return;
                    }

                    sHttpData.readyState = HTTP_STATUS_REQUEST_READY;
                } else {
                    sHttpData.readyState = HTTP_STATUS_IDLE;
                }
                break;
            case HTTP_STATUS_REQUEST_PENDING:
                if (length == 22) {
                    if (strncmp(responseText, "error: check sum      ", 22) == 0) {
                        sHttpData.readyState = HTTP_STATUS_IDLE;
                        sHttpData.errorCode = DWC_ERROR_GHTTP_26;
                        break;
                    } else if (strncmp(responseText, "error: pid            ", 22) == 0) {
                        sHttpData.readyState = HTTP_STATUS_IDLE;
                        sHttpData.errorCode = DWC_ERROR_GHTTP_27;
                        break;
                    } else if (strncmp(responseText, "error: data length    ", 22) == 0) {
                        sHttpData.readyState = HTTP_STATUS_IDLE;
                        sHttpData.errorCode = DWC_ERROR_GHTTP_28;
                        break;
                    } else if (strncmp(responseText, "error: token not found", 22) == 0) {
                        sHttpData.readyState = HTTP_STATUS_IDLE;
                        sHttpData.errorCode = DWC_ERROR_GHTTP_29;
                        break;
                    } else if (strncmp(responseText, "error: token expired  ", 22) == 0) {
                        sHttpData.readyState = HTTP_STATUS_IDLE;
                        sHttpData.errorCode = DWC_ERROR_GHTTP_30;
                        break;
                    } else if (strncmp(responseText, "error: incorrect hash ", 22) == 0) {
                        sHttpData.readyState = HTTP_STATUS_IDLE;
                        sHttpData.errorCode = DWC_ERROR_GHTTP_31;
                        break;
                    }
                }

                if (length <= sHttpData.maxResponseLength) {
                    memcpy(sHttpData.response, responseText, (u32)length);
                    sHttpData.readyState = HTTP_STATUS_COMPLETE;
                } else {
                    memcpy(sHttpData.response, responseText, (u32)sHttpData.maxResponseLength);
                    sHttpData.readyState = HTTP_STATUS_IDLE;
                    sHttpData.errorCode = DWC_ERROR_GHTTP_32;
                }

                sHttpData.responseLength = length;
                break;
        }
    } else {
        sHttpData.readyState = HTTP_STATUS_IDLE;

        switch (result) {
            case UNK_80353C6C_OUT_OF_MEMORY: sHttpData.errorCode = DWC_ERROR_GHTTP_OUT_OF_MEMORY; break;
            case UNK_80353C6C_BUFFER_FULL:   sHttpData.errorCode = DWC_ERROR_GHTTP_BUFFER_OVERFLOW; break;
            case UNK_80353C6C_BAD_ADDRESS:   sHttpData.errorCode = DWC_ERROR_GHTTP_PARSE_URL_FAILED; break;
            case UNK_80353C6C_NO_HOST:       sHttpData.errorCode = DWC_ERROR_GHTTP_HOST_LOOKUP_FAILED; break;
            case UNK_80353C6C_SOCKET_ERROR:  sHttpData.errorCode = DWC_ERROR_GHTTP_SOCKET_FAILED; break;
            case UNK_80353C6C_NOT_CONNECTED: sHttpData.errorCode = DWC_ERROR_GHTTP_CONNECT_FAILED; break;
            case UNK_80353C6C_BAD_ANSWER:    sHttpData.errorCode = DWC_ERROR_GHTTP_BAD_RESPONSE; break;
            case UNK_80353C6C_4XX:           sHttpData.errorCode = DWC_ERROR_GHTTP_REQUEST_REJECTED; break;
            case UNK_80353C6C_401:           sHttpData.errorCode = DWC_ERROR_GHTTP_UNAUTHORIZED; break;
            case UNK_80353C6C_403:           sHttpData.errorCode = DWC_ERROR_GHTTP_FORBIDDEN; break;
            case UNK_80353C6C_404:           sHttpData.errorCode = DWC_ERROR_GHTTP_FILE_NOT_FOUND; break;
            case UNK_80353C6C_5XX:           sHttpData.errorCode = DWC_ERROR_GHTTP_SERVER_ERROR; break;
            case UNK_80353C6C_INCOMPLETE:    sHttpData.errorCode = DWC_ERROR_GHTTP_FILE_INCOMPLETE; break;
            case UNK_80353C6C_TOO_LONG:      sHttpData.errorCode = DWC_ERROR_GHTTP_FILE_TOO_BIG; break;
            // DWC_GHTTP_MEMORY_ERROR in pokeplatinum
            case 20:                         sHttpData.errorCode = DWC_ERROR_GHTTP_MEMORY_ERROR; break;
        }
    }
}

void HTTP_Init() {
    sHttpData.readyState = HTTP_STATUS_INITIALIZED;
    sHttpData.requestHandle = -1;

    if (!fn_8031CE5C(NULL)) {
        sHttpData.readyState = HTTP_STATUS_IDLE;
    }
}

// TODO Does not match yet: sHttpData.url is kept in a register across the strlen calls instead of being read again.
s32 HTTP_PrepareRequest(
    const char *url, s32 dwcProfileID, const void *data, s32 dataSize, u8 *response, s32 maxResponseLength) {
    if (sHttpData.readyState != HTTP_STATUS_INITIALIZED) {
        return HTTP_PREPARE_STATUS_NOT_READY;
    }

    sHttpData.dwcProfileID = dwcProfileID;
    sHttpData.data = (void *)data;
    sHttpData.dataSize = dataSize;
    sHttpData.response = response;
    sHttpData.maxResponseLength = maxResponseLength;
    sHttpData.url =
        (char *)fn_8031C8EC(0, strlen(url) + (2 * HASH_SIZE) + 28 + HTTPB64_CalcEncodedSize(8 + (u32)dataSize) + 1);

    if (sHttpData.url == NULL) {
        return HTTP_PREPARE_STATUS_ALLOC_FAILED;
    }

    sprintf(sHttpData.url, "%s?pid=%d", url, dwcProfileID);

    sHttpData.hashStr = sHttpData.url + strlen(sHttpData.url) + strlen("&hash=");
    sHttpData.b64DataStr = sHttpData.hashStr + (2 * HASH_SIZE) + strlen("&data=");
    sHttpData.encodedDataSize = (s32)(HTTPB64_CalcEncodedSize(8 + (u32)dataSize) + 1);
    sHttpData.readyState = HTTP_STATUS_TOKEN_READY;

    return HTTP_PREPARE_STATUS_SUCCESS;
}

s32 HTTP_GetRequestStatus() {
    BOOL success;

    switch (sHttpData.readyState) {
        case HTTP_STATUS_NONE:        break;
        case HTTP_STATUS_IDLE:        break;
        case HTTP_STATUS_INITIALIZED: break;
        case HTTP_STATUS_TOKEN_READY:
            sHttpData.requestHandle = fn_8031D0E8(sHttpData.url, HTTP_RequestCompletedCallback, &sHttpData);
            HTTP_SetErrorCode(sHttpData.requestHandle);

            if (sHttpData.requestHandle >= 0) {
                sHttpData.readyState = HTTP_STATUS_TOKEN_PENDING;
            } else {
                sHttpData.readyState = HTTP_STATUS_IDLE;
            }
            break;
        case HTTP_STATUS_TOKEN_PENDING:
            success = fn_8031CF54();

            if (!success) {
                sHttpData.readyState = HTTP_STATUS_IDLE;
                break;
            }
            break;
        case HTTP_STATUS_REQUEST_READY:
            sHttpData.requestHandle = fn_8031D0E8(sHttpData.url, HTTP_RequestCompletedCallback, &sHttpData);
            HTTP_SetErrorCode(sHttpData.requestHandle);

            if (sHttpData.requestHandle >= 0) {
                sHttpData.readyState = HTTP_STATUS_REQUEST_PENDING;
            } else {
                sHttpData.readyState = HTTP_STATUS_IDLE;
            }
            break;
        case HTTP_STATUS_REQUEST_PENDING:
            success = fn_8031CF54();

            if (!success) {
                sHttpData.readyState = HTTP_STATUS_IDLE;
                break;
            }
            break;
        case HTTP_STATUS_COMPLETE: break;
    }

    return sHttpData.readyState;
}

// TODO Name; not in pokeplatinum, drops the pending request when fn_8025CACC times out
void fn_8025C9EC() {
    if (sHttpData.requestHandle >= 0) {
        fn_8031D280(sHttpData.requestHandle);
    }
    sHttpData.readyState = HTTP_STATUS_NONE;
}

void HTTP_Shutdown() {
    if (sHttpData.url != NULL) {
        fn_8031C988(0, sHttpData.url, 0);
        sHttpData.url = NULL;
    }

    fn_8031CEA0();

    sHttpData.readyState = HTTP_STATUS_IDLE;
}

s32 HTTP_GetErrorCode() {
    return sHttpData.errorCode;
}

s32 HTTP_GetResponseLength() {
    return sHttpData.responseLength;
}

/* 0x80502548 */ Unk80502548 lbl_80502548;

// TODO Name; probably the counterpart of BattleTowerHttp_Init (pokeplatinum)
void fn_8025CAA8(u64 arg0) {
    lbl_80502548._000 = 1;
    lbl_80502548._004 = 0;
    lbl_80502548._008 = arg0;
}

// TODO Name; probably the counterpart of BattleTowerHttp_Update (pokeplatinum), gives up after 10 seconds
void fn_8025CACC() {
    switch (lbl_80502548._000) {
        case 0: break;
        case 1: break;
        case 2:
            switch (HTTP_GetRequestStatus()) {
                case HTTP_STATUS_IDLE:
                    lbl_80502548._000 = 3;
                    lbl_80502548._004 = fn_8025CDD4(HTTP_GetErrorCode());
                    HTTP_Shutdown();
                    break;
                case HTTP_STATUS_COMPLETE:
                    lbl_80502548._000 = 3;
                    if (HTTP_GetResponseLength() > 0) {
                        if (lbl_80502548._018[0] < 0x40) {
                            lbl_80502548._004 = lbl_80502548._018[0];
                        } else {
                            lbl_80502548._004 = -2;
                        }
                    } else {
                        OSReport("[PBRC] server timeout.\n");
                        lbl_80502548._004 = -1;
                    }
                    HTTP_Shutdown();
                    break;
                default:
                    if (OSTicksToMilliseconds(OSGetTime() - lbl_80502548._010) > 10000) {
                        fn_8025C9EC();
                        HTTP_Shutdown();
                        lbl_80502548._004 = -1;
                        OSReport("[PBRC] client timeout.\n");
                        lbl_80502548._000 = 3;
                    }
                    break;
            }
            break;
        case 3: break;
    }
}

// TODO Name
void fn_8025CC38() {
    lbl_80502548._000 = 0;
}

// TODO Name; probably the counterpart of BattleTowerHttp_IsDone (pokeplatinum)
BOOL fn_8025CC48() {
    switch (lbl_80502548._000) {
        case 1: return TRUE;
        case 3: lbl_80502548._000 = 1; return TRUE;
    }
    return FALSE;
}

// TODO Name; probably the counterpart of BattleTowerHttp_GetResult (pokeplatinum)
s32 fn_8025CC94() {
    return lbl_80502548._004;
}

// TODO Name; sends the Pokemon that fn_80163CB4 converts to the DS format to the server
void fn_8025CCA4(const DSPokemon *pokemon, s32 count) {
    fn_8025CEB0(lbl_80502548._01C._000, lbl_80502548._008);
    memcpy(lbl_80502548._01C._008, pokemon, count * sizeof(DSPokemon));

    HTTP_Init();

    if (fn_8025CD68("http://gamestats2.gs.nintendowifi.net/pokebattlewii/web/pbrcheck/check.asp",
                    &lbl_80502548._01C,
                    count * sizeof(DSPokemon) + sizeof(lbl_80502548._01C._000),
                    lbl_80502548._018,
                    sizeof(lbl_80502548._018))) {
        lbl_80502548._000 = 2;
        lbl_80502548._010 = OSGetTime();
    } else {
        lbl_80502548._000 = 3;
        lbl_80502548._004 = -2;
        HTTP_Shutdown();
    }
}

// TODO Name; probably the counterpart of BattleTowerNetworking_PrepareRequest (pokeplatinum)
BOOL fn_8025CD68(const char *url, const void *data, s32 dataSize, u8 *response, s32 maxResponseLength) {
    switch (HTTP_PrepareRequest(url, lbl_80502548._008 & 0x7FFFFFFF, data, dataSize, response, maxResponseLength)) {
        case HTTP_PREPARE_STATUS_SUCCESS:      return TRUE;
        case HTTP_PREPARE_STATUS_NOT_READY:    break;
        case HTTP_PREPARE_STATUS_ALLOC_FAILED: break;
    }

    return FALSE;
}

// TODO Name; probably the counterpart of BattleTowerHttp_GetPublicErrorCode (pokeplatinum)
// TODO Does not match yet: its strings are addressed from the start of the data of this file, not from
// "[PBRC] server timeout.\n".
s32 fn_8025CDD4(s32 errorCode) {
    s32 result;

    OSReport("[PBRC TR] ghttp error: %d\n", errorCode);

    switch (errorCode) {
        case DWC_ERROR_GHTTP_IN_ERROR:
        case DWC_ERROR_GHTTP_INVALID_POST:
        case DWC_ERROR_GHTTP_INVALID_FILE_NAME:
        case DWC_ERROR_GHTTP_INVALID_BUFFER_SIZE:
        case DWC_ERROR_GHTTP_INVALID_URL:
        case DWC_ERROR_GHTTP_UNSPECIFIED_ERROR:
        case DWC_ERROR_GHTTP_BUFFER_OVERFLOW:
        case DWC_ERROR_GHTTP_PARSE_URL_FAILED:
        case DWC_ERROR_GHTTP_FILE_TOO_BIG:
        case DWC_ERROR_GHTTP_FILE_INCOMPLETE:
        case DWC_ERROR_GHTTP_20:
        case DWC_ERROR_GHTTP_21:
        case DWC_ERROR_GHTTP_BAD_RESPONSE:
        case DWC_ERROR_GHTTP_32:                  result = -2; break;
        case DWC_ERROR_GHTTP_INSUFFICIENT_MEMORY:
        case DWC_ERROR_GHTTP_OUT_OF_MEMORY:
        case DWC_ERROR_GHTTP_MEMORY_ERROR:        result = -2; break;
        case DWC_ERROR_GHTTP_HOST_LOOKUP_FAILED:
            OSReport("[PBRC TR] dns lookup failed.\n");
            result = -3;
            break;
        case DWC_ERROR_GHTTP_SOCKET_FAILED:
        case DWC_ERROR_GHTTP_CONNECT_FAILED:
            OSReport("[PBRC TR] socket error.\n");
            result = -3;
            break;
        case DWC_ERROR_GHTTP_UNAUTHORIZED:
        case DWC_ERROR_GHTTP_FORBIDDEN:
        case DWC_ERROR_GHTTP_FILE_NOT_FOUND:
        case DWC_ERROR_GHTTP_SERVER_ERROR:
        case DWC_ERROR_GHTTP_26:
        case DWC_ERROR_GHTTP_27:
        case DWC_ERROR_GHTTP_28:
        case DWC_ERROR_GHTTP_29:
        case DWC_ERROR_GHTTP_31:
            OSReport("[PBRC TR] server internal error.  please contact server administrator.\n");
            result = -1;
            break;
        case DWC_ERROR_GHTTP_REQUEST_REJECTED:
        case DWC_ERROR_GHTTP_30:
            OSReport("[PBRC TR] server is now heavy.\n");
            result = -1;
            break;
        default: result = -2; break;
    }

    if (result != -2) {
        fn_8031C550();
    }

    return result;
}

// TODO Name; writes value in little-endian order
void fn_8025CEB0(u8 *dst, u64 value) {
    dst[0] = (value >> 0) & 0xFF;
    dst[1] = (value >> 8) & 0xFF;
    dst[2] = (value >> 16) & 0xFF;
    dst[3] = (value >> 24) & 0xFF;
    dst[4] = (value >> 32) & 0xFF;
    dst[5] = (value >> 40) & 0xFF;
    dst[6] = (value >> 48) & 0xFF;
    dst[7] = (value >> 56) & 0xFF;
}

Unk8025CEF8::Unk8025CEF8() {
    _6050 = NULL;
    _6054 = 0;
    _6058 = FALSE;
}

// TODO Name; fn_8025DFD8 passes a buffer of 0x8000 bytes
void Unk8025CEF8::fn_8025CF0C(void *buffer, u32 size) {
    _6054 = size;
    _6050 = (u8 *)buffer;
    fn_8025CF9C();
    _6058 = TRUE;
    fn_8025CFF0();
}

// TODO Name; empties the queues when a buffer is set
void Unk8025CEF8::fn_8025CF50() {
    if (_6050 != NULL && _6054 != 0) {
        fn_8025CF9C();
        fn_8025CFF0();
    }
}

// TODO Name; empties the queue of outgoing packets
void Unk8025CEF8::fn_8025CF9C() {
    u8 *buffer = _6050;
    _6000.fn_8025D3B8(buffer, 0x7000);
    _6010.fn_8025D7CC(buffer + 0x7000, 0x1000);
}

// TODO Name; empties the queue of incoming packets
void Unk8025CEF8::fn_8025CFF0() {
    _6030.fn_8025D7CC(_0000, sizeof(_0000));
}

// TODO Name; queues an incoming packet, whose first halfword is cleared when its checksum is wrong
s32 Unk8025CEF8::fn_8025D000(const void *data, u16 size, u8 arg2, BOOL encrypted) {
    size = (size + 1) / 2 * 2;
    void *packet = _6030.fn_8025D808(size, arg2);
    if (packet == NULL) {
        return -1;
    }
    if (encrypted) {
        Unk8025DD34 cipher;
        cipher.fn_8025DD34(0xDE52);
        if (cipher.fn_8025DE44(static_cast<const u16 *>(data), static_cast<u16 *>(packet), size) == 0) {
            *(u16 *)packet = 0;
        }
    } else {
        memcpy(packet, data, size);
    }
    return 0;
}

// TODO Name; queues an outgoing packet
s32 Unk8025CEF8::fn_8025D0D0(void *data, u16 size, BOOL encrypt, u16 tag) {
    void *packet;

    if (!_6058) {
        return -1;
    }
    if (encrypt) {
        size = (size + 1) / 2 * 2;
        packet = _6000.fn_8025D404(size + 4, tag);
    } else {
        packet = _6000.fn_8025D404(size, tag);
    }
    if (packet == NULL) {
        return -1;
    }

    void **entry = (void **)_6010.fn_8025D808(sizeof(void *), 0);
    if (entry == NULL) {
        _6000.Free(packet);
        return -1;
    }

    if (encrypt) {
        Unk8025DD34 cipher;
        cipher.fn_8025DD34(0xDE52);
        cipher.fn_8025DD3C(OSGetTick());
        if (cipher.fn_8025DD44(static_cast<const u16 *>(data), size, static_cast<u16 *>(packet), size + 4) == 0) {
            *(u16 *)data = 0;
        }
    } else {
        memcpy(packet, data, size);
    }
    *entry = packet;
    return 0;
}

// TODO Name; oldest outgoing packet, left in the queue
void *Unk8025CEF8::fn_8025D218(u16 *size, u16 *tag) {
    if (!_6058) {
        return NULL;
    }
    u16 entrySize;
    void **entry = (void **)_6010.Peek(&entrySize, NULL);
    if (entry == NULL) {
        return NULL;
    }
    if (size != NULL) {
        *size = _6000.AllocSize(*entry);
    }
    if (tag != NULL) {
        *tag = _6000.Tag(*entry);
    }
    return *entry;
}

// TODO Name; number of outgoing packets
s32 Unk8025CEF8::fn_8025D2CC() {
    if (_6058) {
        return _6010.fn_8025D800();
    }
    return 0;
}

// TODO Name; drops the oldest outgoing packet from the queue
s32 Unk8025CEF8::fn_8025D2E8() {
    if (_6058) {
        return _6010.Dispose();
    }
    return 0;
}

// TODO Name; frees an outgoing packet once it is sent
void Unk8025CEF8::fn_8025D304(void *ptr) {
    if (_6058) {
        _6000.Free(ptr);
    }
}

// TODO Name; next incoming packet
void *Unk8025CEF8::fn_8025D31C(u16 *size, u8 *arg1) {
    u16 packetSize;
    u8 packetArg1;
    void *packet = _6030.Next(&packetSize, &packetArg1);
    if (packet == NULL) {
        return NULL;
    }
    if (size != NULL) {
        *size = packetSize;
    }
    if (arg1 != NULL) {
        *arg1 = packetArg1;
    }
    return packet;
}

// TODO Name; drops the oldest incoming packet
s32 Unk8025CEF8::fn_8025D390() {
    return _6030.Dispose();
}
