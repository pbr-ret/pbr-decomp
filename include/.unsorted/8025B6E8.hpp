#pragma once

#include ".unsorted/8025D3B8.hpp"
#include ".unsorted/8025D7CC.hpp"
#include ".unsorted/802ED204.hpp"
#include "ds/convert_pokemon.hpp"

#include <revolution/types.h>

// size: 0x3C
struct Unk8025BAB8 {
    /* 0x00 */ Unk802F13A0 _00;
    /* 0x38 */ u32 _38;
};

// Queue of the free entries of a pool of Unk8025BAB8.
// size: 0x40C
struct Unk804FE520 {
    /* 0x000 */ s32 _000;
    /* 0x004 */ u32 _004;
    /* 0x008 */ u32 _008;
    /* 0x00C */ Unk8025BAB8 *_00C[256];
};

// Names from include/http/http_b64.h (pokeplatinum), where the last one is misspelled HTTP_B64_ENCORE_ERROR_...
enum HTTPB64EncodeResult {
    HTTP_B64_ENCODE_SUCCESS,
    HTTP_B64_ENCODE_ERROR_ALLOC_FAIL,
    HTTP_B64_ENCODE_ERROR_INSUFFICIENT_BUFFER_SIZE
};

// Names from include/http/http.h (pokeplatinum).
enum HttpPrepareRequestStatus {
    HTTP_PREPARE_STATUS_SUCCESS,
    HTTP_PREPARE_STATUS_NOT_READY,
    HTTP_PREPARE_STATUS_ALLOC_FAILED
};

enum HttpRequestStatus {
    HTTP_STATUS_NONE,
    HTTP_STATUS_IDLE,
    HTTP_STATUS_INITIALIZED,
    HTTP_STATUS_TOKEN_READY,
    HTTP_STATUS_TOKEN_PENDING,
    HTTP_STATUS_REQUEST_READY,
    HTTP_STATUS_REQUEST_PENDING,
    HTTP_STATUS_COMPLETE
};

enum DwcError {
    DWC_ERROR_GHTTP_IN_ERROR,
    DWC_ERROR_GHTTP_INVALID_POST,
    DWC_ERROR_GHTTP_INSUFFICIENT_MEMORY,
    DWC_ERROR_GHTTP_INVALID_FILE_NAME,
    DWC_ERROR_GHTTP_INVALID_BUFFER_SIZE,
    DWC_ERROR_GHTTP_INVALID_URL,
    DWC_ERROR_GHTTP_UNSPECIFIED_ERROR,
    DWC_ERROR_GHTTP_7,
    DWC_ERROR_GHTTP_OUT_OF_MEMORY,
    DWC_ERROR_GHTTP_BUFFER_OVERFLOW,
    DWC_ERROR_GHTTP_PARSE_URL_FAILED,
    DWC_ERROR_GHTTP_HOST_LOOKUP_FAILED,
    DWC_ERROR_GHTTP_SOCKET_FAILED,
    DWC_ERROR_GHTTP_CONNECT_FAILED,
    DWC_ERROR_GHTTP_BAD_RESPONSE,
    DWC_ERROR_GHTTP_REQUEST_REJECTED,
    DWC_ERROR_GHTTP_UNAUTHORIZED,
    DWC_ERROR_GHTTP_FORBIDDEN,
    DWC_ERROR_GHTTP_FILE_NOT_FOUND,
    DWC_ERROR_GHTTP_SERVER_ERROR,
    DWC_ERROR_GHTTP_20,
    DWC_ERROR_GHTTP_21,
    DWC_ERROR_GHTTP_FILE_INCOMPLETE,
    DWC_ERROR_GHTTP_FILE_TOO_BIG,
    DWC_ERROR_GHTTP_24,
    DWC_ERROR_GHTTP_MEMORY_ERROR,
    DWC_ERROR_GHTTP_26,
    DWC_ERROR_GHTTP_27,
    DWC_ERROR_GHTTP_28,
    DWC_ERROR_GHTTP_29,
    DWC_ERROR_GHTTP_30,
    DWC_ERROR_GHTTP_31,
    DWC_ERROR_GHTTP_32
};

// Body of the "[PBRC]" request.
// size: 0x590
struct Unk8025CCA4 {
    /* 0x000 */ u8 _000[8];
    /* 0x008 */ DSPokemon _008[MAX_PARTY_SIZE];
};

// size: 0x5B0
struct Unk80502548 {
    /* 0x000 */ s32 _000;
    /* 0x004 */ s32 _004;
    /* 0x008 */ u64 _008;
    /* 0x010 */ s64 _010;
    /* 0x018 */ u8 _018[2];
    /* 0x01C */ Unk8025CCA4 _01C;
};

// Outgoing and incoming packet queues.
// size: 0x605C
class Unk8025CEF8 {
public:
    Unk8025CEF8();

    void fn_8025CF0C(void *buffer, u32 size);
    void fn_8025CF50();
    void fn_8025CF9C();
    void fn_8025CFF0();
    s32 fn_8025D000(const void *data, u16 size, u8 arg2, BOOL encrypted);
    s32 fn_8025D0D0(void *data, u16 size, BOOL encrypt, u16 tag);
    void *fn_8025D218(u16 *size, u16 *tag);
    s32 fn_8025D2CC();
    s32 fn_8025D2E8();
    void fn_8025D304(void *ptr);
    void *fn_8025D31C(u16 *size, u8 *arg1);
    s32 fn_8025D390();

    /* 0x0000 */ u8 _0000[0x6000];
    /* 0x6000 */ PacketAlloc _6000;
    /* 0x6010 */ Unk8025D7CC _6010;
    /* 0x6030 */ Unk8025D7CC _6030;
    /* 0x6050 */ u8 *_6050;
    /* 0x6054 */ u32 _6054;
    /* 0x6058 */ BOOL _6058;
};

void fn_8025B6E8();
s32 fn_8025B6EC(u32 index, Unk802F0588Callback callback);
s32 fn_8025B720(Unk802F13A0Callback callback);
void fn_8025B72C(s32 result, Unk802F13A0 *message);
s32 fn_8025B768(u16 arg0, u32 arg1, void *data, u32 size);
s32 fn_8025B7F0(Unk802F13A0Callback callback);
void fn_8025B7FC(s32 result, Unk802F13A0 *message);
s32 fn_8025B838(const void *data, u32 size);
void fn_8025B8B4(u32 arg0);
void fn_8025B8C4(u32 arg0);
void fn_8025B8D4(u32 arg0);
void fn_8025B8E4(u32 arg0);
s32 fn_8025B8F4();
void fn_8025B904(BOOL arg0, BOOL arg1);
void fn_8025B948(u32 arg0);
void fn_8025B958(u16 arg0);
void fn_8025B968(const void *data, u32 size);
void fn_8025B9DC(u32 arg0);
s32 fn_8025B9EC();
s32 fn_8025B9F8();
s32 fn_8025B9FC(u32 arg0);
void fn_8025BA00();
Unk8025BAB8 *fn_8025BAB8();
void fn_8025BB50(Unk8025BAB8 *entry);
u8 fn_8025BBC0(s32 arg0);
s32 fn_8025BBFC(char *dst, s32 arg1, s32 arg2);
void *fn_8025BCD8(u32 name, s32 size);
void fn_8025BD40(u32 name, void *block, s32 size);
s32 fn_8025BD9C();
BOOL fn_8025BDA4();
void fn_8025BEB4();
HTTPB64EncodeResult HTTPB64_EncryptAndEncodeB64(u32 dwcProfileID, const u8 *in, s32 length, u8 *out, s32 outSize);
u32 HTTPB64_CalcEncodedSize(u32 decodedSize);
void HTTP_Init();
s32 HTTP_PrepareRequest(
    const char *url, s32 dwcProfileID, const void *data, s32 dataSize, u8 *response, s32 maxResponseLength);
s32 HTTP_GetRequestStatus();
void fn_8025C9EC();
void HTTP_Shutdown();
s32 HTTP_GetErrorCode();
s32 HTTP_GetResponseLength();
void fn_8025CAA8(u64 arg0);
void fn_8025CACC();
void fn_8025CC38();
BOOL fn_8025CC48();
s32 fn_8025CC94();
void fn_8025CCA4(const DSPokemon *pokemon, s32 count);
BOOL fn_8025CD68(const char *url, const void *data, s32 dataSize, u8 *response, s32 maxResponseLength);
s32 fn_8025CDD4(s32 errorCode);
void fn_8025CEB0(u8 *dst, u64 value);
