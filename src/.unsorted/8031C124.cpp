#include ".unsorted/8031C124.hpp"

#include ".unsorted/802ED204.hpp"
#include ".unsorted/80336CA4.hpp"
#include ".unsorted/8033F008.hpp"

#include <cctype>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <revolution/os.h>
#include <revolution/so/SOOption.h>

#include "common.hpp"

#define BUFFER_GROWTH 0x4000
#define RECEIVE_LIMIT 0x20000 // number of bytes after which fn_8033F854 stops reading
#define PEER_TIME_LIMIT 300   // seconds

#define SOCKET_ERROR -1

#define QUESTION_LENGTH 32

// Times in ms after which fn_803496FC sends something.
#define SENT_TIME_LIMIT 30000   // since the last message
#define AGAIN_TIME_LIMIT 1000   // since a message without an answer
#define RECEIVED_TIME_LIMIT 100 // since UNK_8034C1C4_RECEIVED is due

// Start of a message of fn_8034C1C4: lbl_8063E580, type, number of the message and next number that is expected.
#define MESSAGE_TYPE_OFFSET 2
#define MESSAGE_NUMBER_OFFSET 3
#define MESSAGE_NEXT_NUMBER_OFFSET 5
#define MESSAGE_SHORT_HEADER_SIZE 3 // of a message without a number
#define MESSAGE_HEADER_SIZE 7

#define LOCAL_ADDRESS 0x7F000001 // 127.0.0.1

#define LOCAL_TIME_LIMIT 2000  // time in ms during which servers of the local network are searched
#define ANSWER_TIME_LIMIT 2500 // time in ms that a server has to send its keys

#define MASTER_SERVER_PORT 27900
#define OWN_ADDRESS_COUNT 5
#define ALL_KEYS 0xFF        // in place of a number of keys
#define ANSWER_HEADER_SIZE 5 // bytes at the start of each packet of an answer
#define LAST_PART 7

#define ENCRYPTED_HEADER_SIZE 5     // type, 3, 0 and length
#define DIGEST_SIZE 16              // hash at the end of what is encrypted
#define SECOND_DIGEST_SIZE 20       // hash of fn_8033C430
#define HASHES_MESSAGE_SIZE 40      // message of type UNK_80352BB0_HASHES
#define ENCRYPTED_SIZE_LIMIT 0x3F01 // number of bytes of an element that are encrypted at once

// What follows the key in the two steps of each hash with a key.
#define HASH_PADDING_1 "666666666666666666666666666666666666666666666666"
#define HASH_PADDING_2                                                                                                 \
    "\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\\"
#define HASH_PADDING_SIZE 48
#define SECOND_HASH_PADDING_SIZE 40

#define NATNEG_MESSAGE_SIZE 21
#define ADDRESS_TIME_LIMIT 10000 // ms

#define SHORT_WORD_COUNT 32 // number of words up to which big numbers are multiplied word by word

#define KEY_COUNT 154
#define CRC32_POLYNOMIAL 0xEDB88320
#define CRC8_POLYNOMIAL 0x07
// Version of the SBCM commands ("Got different version SBcommand."), also the value of the keys VER and dwc_mver.
#define SB_COMMAND_VERSION 3

extern "C" {

extern const char *lbl_8063DFE8;
extern s32 lbl_806402D0;
extern s32 lbl_806402D4;
extern u32 lbl_806402D8;
extern Unk8031C598Free lbl_806402E0;
extern Unk8031C598Alloc lbl_806402E4;
extern u32 lbl_806402E8;
extern Unk8031CF8C *lbl_806402F0;
extern s32 lbl_806402F4;
extern Unk8031D4B0 *lbl_806402F8;
extern Unk8031E1E8 *lbl_806402FC;
extern Unk8031D528 *lbl_80640300;
extern Unk8031F4AC *lbl_80640308;
extern s32 lbl_8064030C;
extern Unk80320E98 *lbl_80640310;
extern Unk80322E90 *lbl_80640318;
extern s32 lbl_8064031C;
extern Unk8032708C *lbl_80640328;
extern Unk80330FF4 *lbl_80640330;
extern void *lbl_80640320;
extern Unk80640324 *lbl_80640324;
extern Unk8064032C lbl_8064032C;
extern s32 lbl_80640348;
extern Unk8033408C *lbl_8064034C;
extern s32 lbl_80640350;
extern s32 lbl_80640364;
extern u32 lbl_8063E1F0;   // state of the random numbers
extern u8 lbl_8063E1F8[3]; // start of the answer that fn_803394D4 reads
extern const char lbl_80642AB8[4];
extern const char lbl_80642ABC[4];
extern const char lbl_80642AC0[4];
extern Unk80610928 lbl_80610928;
extern Unk80610B78 lbl_80610B78;
extern Unk80610BD0 lbl_80610BD0[9];
extern u64 lbl_8060FBF0[3];
extern Unk80349DB8 *lbl_8060FC08[32];
extern Unk803231FC lbl_8060FC88[32];
extern Unk80324440 lbl_8060FD88[KEY_COUNT];
extern u8 lbl_806104C0[32];
extern Unk8033401C lbl_806104E0;
extern u8 lbl_806106B0[0x174];
extern u8 lbl_8044A3E0[0x40];
extern u8 lbl_8063E580[2]; // two bytes 0xFE that start the messages
extern s32 lbl_80640370;   // buffer that fn_8034DB4C used last
extern char lbl_80620C60[2][22];
extern Unk8034E5C0 *lbl_8063E5A8; // lbl_8044B608
extern Unk8034E5C0 lbl_8044B608;
extern char lbl_8044B5E0[33];               // text of 32 characters, from which fn_80348644 takes two
extern char lbl_8044BFF8[];                 // characters that fn_80354A68 sends as they are
extern u32 lbl_80620C90[OWN_ADDRESS_COUNT]; // own IP addresses
extern char lbl_80620CA8[64];               // host in place of "%s.master.gs.nintendowifi.net". No code writes it
extern s32 lbl_80640378;                    // number of addresses in lbl_80620C90
extern const char *lbl_8044BB78[254];       // names of the keys
extern char lbl_80620CE8[256];
extern char lbl_80620DE8[256];
extern char lbl_80620EE8[256];
extern s32 lbl_8063E650;   // number of bytes to read at once when the speed is limited
extern s32 lbl_8063E654;   // time in ms between two reads when the speed is limited
extern u16 lbl_80640380;   // port to connect to with lbl_80640384
extern char *lbl_80640384; // host to connect to for all requests
extern s32 lbl_80640388;   // number of requests that were made
extern s32 lbl_8064038C;   // number of requests in use
extern s32 lbl_80640390;   // number of elements of lbl_80640394
extern Unk80351284 **lbl_80640394;
extern s32 lbl_80640398; // number of calls of fn_80353EC8 minus those of fn_80353F18
// Lengths for fn_803543A0. Its first call sets them all, for the elements of that call. In front of the first element,
// the "\r\n" of lbl_806403A4 and lbl_806403A8 is not sent, and lbl_806403AC makes up for it.
extern s32 lbl_806403A0; // of "--Qr4G823s23d---<<><><<<>--7d118e0536", or 12
extern s32 lbl_806403A4; // of what is always in front of the data of an element of type UNK_803542DC_TEXT
extern s32 lbl_806403A8; // the same, for UNK_803542DC_FILE and UNK_803542DC_2
extern s32 lbl_806403AC; // of what follows the last element, less that "\r\n"
extern s32 lbl_806403B0; // the same as lbl_806403A4, for UNK_803542DC_BUFFER
// 0 until fn_803394D4 ends. It stores 2 if bit 0 of the answer is set, else 3 if bit 1 is set, else 1. It also stores 1
// when it has no socket, or no answer 2000 ms after it sent its packet again.
extern s32 lbl_80640368;
extern const Unk80402560 lbl_80402560[1];
extern const u8 lbl_80402570[9];   // nine bytes that fn_80352BB0 expects in front of the key
extern s32 lbl_806403B8;           // last integer of the functions from fn_80357438 to fn_80357CAC, and of fn_803580A0
extern f64 lbl_806403C0;           // last floating-point number of the same functions
extern Unk80336828 **lbl_806403C8; // table for the functions that get none. No code writes it
extern Unk80359D64 *lbl_806403D0;  // object for the functions that get none. No code writes it
extern char *lbl_806403D4;         // received text
extern s32 lbl_806403D8;           // size of its memory, without the end
extern s32 lbl_806403DC;           // its length
extern s32 lbl_8063E6F0;           // socket for "gamestats.gs.nintendowifi.net", or -1
extern const char *lbl_8063E6F4;   // characters for changeText
extern char lbl_8044C318[16];      // "\0rojectAphex"; no code writes the first letter
extern Unk80335EE8 *lbl_806403E4;  // Unk80359C10
extern s32 lbl_806403E8;           // buffer that getText used last
extern char lbl_80620FE8[2][256];
extern char lbl_806211E8[2][22];
extern s32 lbl_806403F0;          // buffer that fn_8035A44C used last
extern u8 lbl_80621218[0x200];    // what fn_8035A5CC receives
extern const u8 lbl_8063E768[];   // six bytes that start the messages of the NAT negotiation
extern BOOL lbl_8064040C;         // whether the answer 1 came
extern BOOL lbl_80640408;         // whether the answer 2 came
extern BOOL lbl_80640404;         // whether the answer 3 came
extern BOOL lbl_80640400;         // whether the address 0 came
extern BOOL lbl_806403F8;         // whether the address 1 came
extern BOOL lbl_806403F4;         // whether the address 2 came
extern BOOL lbl_806403FC;         // whether the address 3 came
extern Unk80335EE8 *lbl_80640410; // Unk8035B548
extern Unk8035A8F4 lbl_80621418;
extern s32 lbl_8063E770;                 // socket for fn_8035B128, or -1. No code stores another value
extern s32 lbl_8063E774;                 // the same
extern Unk8035A8F4Kind lbl_8063E778;     // from lbl_80621418, UNK_8035A8F4_UNKNOWN at the start
extern Unk8035A8F4Ports lbl_80640424;    // from lbl_80621418
extern u32 lbl_80640428;                 // time at which fn_8035B128 starts to count. No code writes it
extern Unk8035B128Callback lbl_8064042C; // No code writes it
extern Unk80336828 *lbl_80640440;        // Unk8035F12C
extern Unk8035D660 *lbl_80640448;
extern char *lbl_80640450;        // host to connect to in place of "%s.ms%d.gs.nintendowifi.net"
extern Unk8035F028 *lbl_80640454; // list that fn_8035ED94 sorts
s32 fn_801C9584(void *data, u32 size, u32 count, FILE *stream);
void fn_801CA0F4(FILE *stream);

// TODO Encodes data in base64 with the alphabet of lbl_8063DFE8 and '*' as padding; returns the length.
s32 fn_8031C124(const u8 *src, u32 srcSize, char *dst, u32 dstSize) {
    u8 block[3];
    int length;
    u32 count;
    const u8 *in;
    const u8 *end;
    char *out;
    u32 size = srcSize / 3 * 4 + (srcSize % 3 != 0 ? 4 : 0);

    if (dst == NULL) {
        return size;
    }
    if (dstSize < size) {
        return -1;
    }

    in = src;
    out = dst;
    end = src + srcSize;
    while (in != end) {
        int left = end - in;
        count = left * 8u / 6 + (left * 8u % 6 != 0 ? 1 : 0);
        length = left < 3 ? left : 3;
        memset(block, 0, sizeof(block));
        memcpy(block, in, length);
        out[0] = lbl_8063DFE8[block[0] >> 2];
        if (count >= 2) {
            out[1] = lbl_8063DFE8[(block[0] & 0x3) << 4 | block[1] >> 4];
        } else {
            out[1] = '*';
        }
        if (count >= 3) {
            out[2] = lbl_8063DFE8[(block[1] & 0xF) << 2 | block[2] >> 6];
        } else {
            out[2] = '*';
        }
        if (count >= 4) {
            out[3] = lbl_8063DFE8[block[2] & 0x3F];
        } else {
            out[3] = '*';
        }
        in += length;
        out += 4;
    }
    return out - dst;
}

// TODO Decodes the text of fn_8031C124; returns the length, which is all it does when dst is NULL.
s32 fn_8031C2B4(const char *src, u32 srcSize, void *dst, u32 dstSize) {
    char *start = static_cast<char *>(dst);
    int written;
    int size;
    int i;
    int j;
    char *out;
    char values[4];

    if (srcSize % 4 != 0) {
        return -1;
    }
    size = 0;
    for (i = 0; i < static_cast<int>(srcSize); i++) {
        if (src[i] != '*') {
            size += 6;
        }
    }
    size /= 8;
    if (start == NULL) {
        return size;
    }
    if (dstSize < size) {
        return -1;
    }
    if (srcSize == 0) {
        *start = 0;
        return 0;
    }

    out = start;
    while (true) {
        for (j = 0; j < 4; j++) {
            if (src[j] >= 'A' && src[j] <= 'Z') {
                values[j] = src[j] - 'A';
            } else if (src[j] >= 'a' && src[j] <= 'z') {
                values[j] = src[j] - 'a' + 26;
            } else if (src[j] >= '0' && src[j] <= '9') {
                values[j] = src[j] - '0' + 52;
            } else if (src[j] == '.') {
                values[j] = 62;
            } else if (src[j] == '-') {
                values[j] = 63;
            } else {
                values[j] = 0;
            }
        }
        src += 4;
        out[0] = values[0] << 2 | values[1] >> 4;
        written = out + 1 - start;
        if (written >= size) {
            break;
        }
        out[1] = values[1] << 4 | values[2] >> 2;
        written = out + 2 - start;
        if (written >= size) {
            break;
        }
        out[2] = values[2] << 6 | values[3];
        out += 3;
        written = out - start;
        if (written >= size) {
            break;
        }
    }
    return written;
}

// TODO Reads the last error and its code, set by fn_8031C580.
s32 fn_8031C48C(s32 *code) {
    if (code != NULL) {
        *code = lbl_806402D4;
    }
    return lbl_806402D0;
}

// TODO Clears the last error; error 9 stays.
void fn_8031C550() {
    if (lbl_806402D0 != 9) {
        lbl_806402D0 = 0;
        lbl_806402D4 = 0;
    }
}

// TODO Most entry points of the library do nothing while it returns TRUE.
BOOL fn_8031C56C() {
    return lbl_806402D0 != 0;
}

// TODO Sets the last error; error 9 stays.
void fn_8031C580(s32 error, s32 code) {
    if (lbl_806402D0 != 9) {
        lbl_806402D0 = error;
        lbl_806402D4 = code;
    }
}

// TODO Passes the functions that allocate and free memory to fn_803392F8.
void fn_8031C890() {
    fn_803392F8(fn_8031C9A4, fn_8031CAB4, fn_8031C9F8, fn_8031CAD8);
    fn_803380D8("clear");
}

// TODO Returns the game code given to fn_8031C598.
u32 fn_8031C8D8(void) {
    return lbl_806402D8;
}

// TODO Keeps the memory functions given to fn_8031C598.
void fn_8031C8E0(Unk8031C598Alloc alloc, Unk8031C598Free free) {
    lbl_806402E4 = alloc;
    lbl_806402E0 = free;
}

// TODO Allocates a block aligned to 0x20 with a Unk8031C8EC in front of it.
void *fn_8031C8EC(u32 arg0, u32 size) {
    Unk8031C8EC *header = static_cast<Unk8031C8EC *>(lbl_806402E4(arg0, size + sizeof(Unk8031C8EC), 0x20));

    header->_00 = 'DWCM';
    header->_04 = size;
    return header + 1;
}

// TODO fn_8031C8EC with the alignment as a parameter.
void *fn_8031C93C(u32 arg0, u32 size, s32 align) {
    Unk8031C8EC *header = static_cast<Unk8031C8EC *>(lbl_806402E4(arg0, size + sizeof(Unk8031C8EC), align));

    header->_00 = 'DWCM';
    header->_04 = size;
    return header + 1;
}

// TODO Frees a block of fn_8031C8EC or fn_8031C93C; most callers pass 0 as the size.
void fn_8031C988(u32 arg0, void *block, u32 size) {
    if (block != NULL) {
        lbl_806402E0(arg0, static_cast<Unk8031C8EC *>(block) - 1, size);
    }
}

// TODO Sets the mask of the Unk8031CB34 levels that are printed; the game passes 0.
void fn_8031CB2C(s32 arg0) {
    lbl_806402E8 = arg0;
}

// TODO Prints a message of the library after the name of its level.
void fn_8031CB34(s32 level, const char *format, ...) {
    va_list args;

    if (level & lbl_806402E8) {
        switch (level) {
            case DWC_INFO:        printf("DWC_INFO     :"); break;
            case DWC_ERROR:       printf("++DWC_ERROR  :"); break;
            case DWC_DEBUG:       printf("DWC_DEBUG    :"); break;
            case DWC_WARN:        printf("DWC_WARN     :"); break;
            case DWC_ACHECK:      printf("DWC_ACHECK   :"); break;
            case DWC_LOGIN:       printf("DWC_LOGIN    :"); break;
            case DWC_MATCH_NN:    printf("DWC_MATCH_NN :"); break;
            case DWC_MATCH_GT2:   printf("DWC_MATCH_GT2:"); break;
            case DWC_TRANSPORT:   printf("DWC_TRANSPORT:"); break;
            case DWC_QR2_REQ:     printf("DWC_QR2_REQ  :"); break;
            case DWC_SB_UPDATE:   printf("DWC_SB_UPDATE:"); break;
            case DWC_SEND:        printf("DWC_SEND     :"); break;
            case DWC_RECV:        printf("DWC_RECV     :"); break;
            case DWC_UPDATE_SV:   printf("DWC_UPDATE_SV:"); break;
            case DWC_CONNECTINET: printf("DWC_CONNECTINET:"); break;
            case DWC_AUTH:        printf("DWC_AUTH     :"); break;
            case DWC_AC:          printf("DWC_AC       :"); break;
            case DWC_BM:          printf("DWC_BM       :"); break;
            case DWC_UTIL:        printf("DWC_UTIL     :"); break;
            case DWC_OPTION_CF:   printf("DWC_OPTION_CF:"); break;
            case DWC_GAMESPY:     printf("DWC_GAMESPY  :"); break;
            default:              printf("DWC_UNKNOWN  :"); break;
        }
        va_start(args, format);
        vprintf(format, args);
        va_end(args);
    }
}

// TODO DWC_InitGHTTP, from the message it prints; counts its calls for fn_8031CEA0.
BOOL fn_8031CE5C(void *arg0) {
    fn_8031CB34(DWC_DEBUG, "DWC_InitGHTTP\n");
    fn_80353EC8();
    lbl_806402F4++;
    return TRUE;
}

// TODO DWC_ShutdownGHTTP, from the message it prints; the last call frees the list lbl_806402F0.
BOOL fn_8031CEA0() {
    fn_8031CB34(DWC_DEBUG, "DWC_ShutdownGHTTP\n");
    if (lbl_806402F4 <= 0) {
        return TRUE;
    }
    fn_80353F18();
    if (--lbl_806402F4 == 0) {
        Unk8031CF8C *entry;
        Unk8031CF8C *next = lbl_806402F0;

        while (next != NULL) {
            entry = next;
            next = next->_18;
            if (entry->_10 != NULL) {
                fn_8031C988(6, entry->_10, 0);
            }
            fn_8031C988(6, entry, 0);
        }
        lbl_806402F0 = NULL;
    }
    return TRUE;
}

// TODO ghttp function, from its counterparts fn_8031CE5C and fn_8031CEA0; fn_803541D0 goes through a list.
BOOL fn_8031CF54() {
    if (fn_8031C56C()) {
        return FALSE;
    }
    fn_803541D0();
    return TRUE;
}

// TODO GHTTPCompleteCallback, from the message it prints; gives the data to the callback of fn_8031D0E8.
BOOL fn_8031CF8C(s32 arg0, Unk80353C6CResult result, const char *data, s32 size, void *param) {
    Unk8031CF8C *entry = static_cast<Unk8031CF8C *>(param);
    Unk8031D0E8Callback callback = entry->_00._4;
    s32 isFreed = entry->_00._C;

    fn_8031CB34(DWC_DEBUG, "GHTTPCompleteCallback result : %d\n", result);
    if (callback != NULL) {
        if (result == 0) {
            callback(data, size, result, entry->_00._0);
        } else {
            if (size > 0) {
                char *text = static_cast<char *>(fn_8031C8EC(6, size + 1));

                memcpy(text, data, size);
                text[size] = '\0';
                fn_8031CB34(DWC_DEBUG, "%s\n", data);
                fn_8031C988(6, text, 0);
            }
            fn_8031D2FC(result);
            callback(NULL, 0, result, entry->_00._0);
        }
    } else {
        fn_8031CB34(DWC_DEBUG, "Callback is NULL\n");
    }
    if (result != 0 || isFreed == 1) {
        if (entry->_10 != NULL) {
            fn_8031C988(6, entry->_10, 0);
        } else {
            isFreed = 1;
        }
    }
    fn_8031D424(entry);
    return isFreed != 0;
}

// Adds an entry to the list lbl_806402F0.
static inline Unk8031CF8C *addEntry(const Unk8031D0E8 *params) {
    Unk8031CF8C *entry = static_cast<Unk8031CF8C *>(fn_8031C8EC(6, sizeof(Unk8031CF8C)));

    if (entry == NULL) {
        return NULL;
    }
    entry->_00 = *params;
    entry->_18 = NULL;
    entry->_10 = NULL;
    if (lbl_806402F0 == NULL) {
        lbl_806402F0 = entry;
        return entry;
    }
    entry->_18 = lbl_806402F0;
    lbl_806402F0 = entry;
    return entry;
}

// TODO DWC_GetGHTTPData, from the message it prints.
s32 fn_8031D0E8(const char *address, Unk8031D0E8Callback callback, void *param) {
    Unk8031D0E8 params;
    const Unk8031D0E8 *source = &params;
    Unk8031CF8C *entry;
    s32 id;

    fn_8031CB34(DWC_DEBUG, "DWC_GetGHTTPData\n");
    if (fn_8031C56C()) {
        return 0;
    }
    params._0 = param;
    params._4 = callback;
    params._8 = 0;
    params._C = 1;
    entry = addEntry(source);
    if (entry == NULL) {
        fn_8031D2FC(-5);
        fn_8031CB34(DWC_DEBUG, "DWC_Alloc Error\n");
        callback(NULL, 0, -5, param);
        return -5;
    }
    id = fn_80353F74(address, 0, fn_8031CF8C, entry);
    if (id < 0) {
        fn_8031D2FC(id);
        callback(NULL, 0, id, param);
        fn_8031D424(entry);
    }
    entry->_14 = id;
    fn_80354208(id, 1);
    return id;
}

// TODO Passes the value that fn_8031D0E8 returned to fn_803541DC, then frees the entry.
void fn_8031D280(s32 id) {
    Unk8031CF8C *entry;

    fn_803541DC(id);
    entry = lbl_806402F0;
    while (entry != NULL && entry->_14 != id) {
        entry = entry->_18;
    }
    if (entry != NULL) {
        if (entry->_10 != NULL) {
            fn_8031C988(6, entry->_10, 0);
        }
        fn_8031D424(entry);
    }
}

// TODO Turns a ghttp error into an error and a code for fn_8031C580 ("Main, DWCGHTTP error"); returns the ghttp error.
s32 fn_8031D2FC(s32 result) {
    s32 code = -98000;
    s32 error = 7;

    if (result == 0) {
        return 0;
    }
    fn_8031CB34(DWC_ERROR, "Main, DWCGHTTP error %d\n", result);
    switch (result) {
        case -7: code -= 800; break;
        case -6: code -= 810; break;
        case -5: code -= 840; break;
        case -4:
        case -3:
        case -2: code -= 820; break;
        case -1: code -= 830; break;
        case 1:
        case 20:
            error = 9;
            code -= 1;
            break;
        case 2:  code -= 840; break;
        case 3:  code -= 850; break;
        case 4:  code -= 30; break;
        case 5:  code -= 50; break;
        case 6:
        case 11:
        case 12: code -= 20; break;
        case 7:  code -= 860; break;
        case 8:
        case 9:
        case 10: code -= 870; break;
        case 13:
        case 14: code -= 880; break;
        case 15: code -= 890; break;
        case 16: code -= 900; break;
        case 17: code -= 910; break;
    }
    fn_8031C580(error, code);
    return result;
}

// TODO Takes an entry out of the list lbl_806402F0 and frees it.
void fn_8031D424(Unk8031CF8C *entry) {
    Unk8031CF8C *previous;

    if (lbl_806402F0 == NULL) {
        return;
    }
    if (lbl_806402F0 == entry) {
        Unk8031CF8C *next = lbl_806402F0->_18;

        fn_8031C988(6, lbl_806402F0, 0);
        lbl_806402F0 = next;
        return;
    }
    previous = lbl_806402F0;
    while (previous->_18 != NULL) {
        Unk8031CF8C *current = previous->_18;

        if (current != entry) {
            previous = current;
            continue;
        }
        previous->_18 = current->_18;
        fn_8031C988(6, current, 0);
        break;
    }
}

// TODO Allocates the state of the LAN match, lbl_806402F8; the memset only clears the size of a pointer.
void fn_8031D4B0(u32 *arg0) {
    lbl_806402F8 = static_cast<Unk8031D4B0 *>(fn_8031C8EC(5, sizeof(Unk8031D4B0)));
    memset(lbl_806402F8, 0, sizeof(lbl_806402F8));
    lbl_806402F8->_000 = 0;
    lbl_806402F8->_174 = -1;
    lbl_806402F8->_208 = OSGetTime();
}

// TODO Sets the callback of the data received by fn_8031E444.
void fn_8031D510(Unk8031D510Callback callback) {
    lbl_806402F8->_200 = callback;
}

// TODO Sets the callback of the data sent by fn_8031E0B0.
void fn_8031D51C(Unk8031D51CCallback callback) {
    lbl_806402F8->_204 = callback;
}

// TODO Sets the number of connections of the LAN match, and the callback of its start or failure.
s32 fn_8031DFFC(u8 arg0, Unk8031DFFCCallback callback) {
    lbl_806402F8->_178 = arg0;
    lbl_806402F8->_1FC = callback;
    return TRUE;
}

// TODO Closes the LAN match and frees lbl_806402F8.
void fn_8031E014() {
    fn_8034E634(NULL);
    fn_8035E49C(lbl_80640300->_00);
    lbl_80640300 = NULL;
    fn_80349D50(lbl_806402FC->_00);
    fn_803499F8(lbl_806402FC->_00);
    lbl_806402FC = NULL;
    if (lbl_806402F8 != NULL) {
        fn_8031C988(5, lbl_806402F8, 0);
        lbl_806402F8 = NULL;
    }
}

// TODO Returns the index of its own address, _170, in the LAN match, or -1 before it starts.
s32 fn_8031E08C() {
    if (lbl_806402F8->_000 >= 8 && lbl_806402F8->_174 >= 0) {
        return lbl_806402F8->_174;
    }
    return -1;
}

static inline Unk8031E340 *getConnection(s32 idx) {
    if (lbl_806402FC->_94[idx] == -1) {
        return NULL;
    }
    return &lbl_806402FC->_14[lbl_806402FC->_94[idx]];
}

static inline s32 getConnectionIndex(Unk80349DB8 *connection) {
    s32 i;

    for (i = 0; i < 16; i++) {
        if (connection == lbl_806402FC->_14[i]._0) {
            return lbl_806402FC->_14[i]._4;
        }
    }
    return -1;
}

// TODO Sends data to a connection of the LAN match.
s32 fn_8031E0B0(s32 idx, void *data, s32 size, s32 arg3) {
    fn_80349C3C(getConnection(idx)->_0, data, size, arg3);
    if (lbl_806402F8->_000 == 8) {
        lbl_806402F8->_204(size, idx);
    }
    return TRUE;
}

// TODO cn_sockerror, from its assertion; socket error callback of fn_8031E1E8.
void fn_8031E144(Unk80349DE8 *socket) {
    OSPanic("dwc_lanmatch.c", 424, "cn_sockerror\n");
}

// TODO CBServerBrowsing, from the message it prints; callback that fn_8031D528 gives to fn_8035E3B8.
void fn_8031E160(Unk8035E8B0 *browser, Unk8035E3B8Event event, Unk8035D660 *server, void *param) {
    fn_8031CB34(DWC_INFO, "CBServerBrowsing:(%d)\n", event);
    switch (event) {
        case UNK_8035E3B8_END:     lbl_806402F8->_008._04 = TRUE; return;
        case UNK_8035E3B8_NO_KEYS: return;
        case UNK_8035E3B8_REMOVED: return;
    }
}

// TODO QR2 callback that fn_8031D528 sets.
void fn_8031E1CC(void) {}

// TODO QR2 callback that fn_8031D528 sets.
void fn_8031E1D0(void) {}

// TODO QR2 callback that fn_8031D528 sets.
void fn_8031E1D4(void) {}

// TODO QR2 callback that fn_8031D528 sets.
void fn_8031E1D8(void) {}

// TODO QR2 callback that fn_8031D528 sets.
s32 fn_8031E1DC(void) {
    return 0;
}

// TODO QR2 callback that fn_8031D528 sets.
void fn_8031E1E4(void) {}

// TODO Opens the socket of the LAN match on port 12345.
void fn_8031E1E8(u32 address) {
    s32 i;

    lbl_806402FC = &lbl_806402F8->_054;
    lbl_806402FC->_D4 = 1;
    memset(lbl_806402FC->_94, -1, sizeof(lbl_806402FC->_94));
    for (i = 0; i < 16; i++) {
        lbl_806402FC->_14[i]._4 = -1;
    }
    memset(&lbl_806402FC->_04, 0, sizeof(lbl_806402FC->_04));
    lbl_806402FC->_04._0 = fn_8031E340;
    lbl_806402FC->_04._4 = fn_8031E444;
    lbl_806402FC->_04._8 = fn_8031E5A4;
    fn_803499F0(&lbl_806402FC->_00, fn_8034DB4C(address, 12345, NULL), 0, 0, fn_8031E144);
    fn_80349A88(lbl_806402FC->_00, fn_8031E5BC);
}

// TODO Connected callback of fn_8031E1E8; drops the connection when it failed.
void fn_8031E340(Unk80349DB8 *connection, s32 result, void *message, s32 size) {
    if (result == 0) {
        lbl_806402F8->_000 = 3;
    } else {
        s32 idx;
        s32 slot;

        lbl_806402F8->_000 = 1;
        idx = getConnectionIndex(connection);
        slot = lbl_806402FC->_94[idx];
        if (slot != -1) {
            lbl_806402FC->_94[idx] = -1;
            lbl_806402FC->_14[slot]._4 = -1;
            fn_80349D3C(lbl_806402FC->_14[slot]._0);
        }
    }
    fn_8031CB34(DWC_INFO, "connect to %s (%d)\n", fn_8034DB4C(fn_80349DB8(connection), 0, NULL), result);
}

// TODO Received callback of fn_8031E1E8; reads the address list, the replies to it, then the data of the game.
void fn_8031E444(Unk80349DB8 *connection, void *data, s32 size, s32 arg3) {
    s32 i = 0;
    s32 idx;
    u32 address;
    Unk8031E5BC *message = static_cast<Unk8031E5BC *>(data);

    switch (lbl_806402F8->_000) {
        case 8: lbl_806402F8->_200(getConnectionIndex(connection), data, size); break;
        case 3:
            while ((address = message->_04[i]) != 0) {
                lbl_806402F8->_17C[i]._0 = address;
                if (address == lbl_806402F8->_170) {
                    lbl_806402F8->_174 = i;
                } else {
                    lbl_806402FC->_D4++;
                }
                i++;
            }
            break;
        case 4:
            idx = getConnectionIndex(connection);
            lbl_806402F8->_17C[idx]._4 = TRUE;
            fn_8031CB34(DWC_INFO, "%d complete\n", idx);
            break;
        case 7:
            lbl_806402F8->_000 = 8;
            lbl_806402F8->_1FC(0);
            break;
    }
}

// TODO cn_closed, from the message it prints; closed callback of fn_8031E1E8.
void fn_8031E5A4(Unk80349DB8 *connection, s32 reason) {
    fn_8031CB34(DWC_INFO, "cn_closed (%d)\n", reason);
}

// TODO Writes a key and its value between separators; returns the length of the text.
s32 fn_8031EDEC(const char *key, const char *value, char *text, char separator) {
    snprintf(text, 0x1000, "%c%s%c%s", separator, key, separator, value);
    return strlen(text);
}

// TODO fn_8031EDEC at the end of the text; the first strlen has no use.
s32 fn_8031EE44(const char *key, const char *value, char *text, char separator) {
    char *end = strchr(text, '\0');

    snprintf(end, 0x1000, "%c%s%c%s", separator, key, separator, value);
    strlen(end);
    return strlen(text);
}

// TODO Copies the value of a key of the text of fn_8031EDEC; returns its length, or -1 without the key.
s32 fn_8031EED4(const char *key, char *value, const char *text, char separator) {
    const char *begin;
    const char *end;
    s32 length;

    if (value == NULL) {
        return -1;
    }
    begin = strchr(text, separator);
    if (begin == NULL) {
        return -1;
    }
    while (true) {
        if (strncmp(begin + 1, key, strlen(key)) == 0 && separator == begin[strlen(key) + 1]) {
            break;
        }
        begin = strchr(begin + 1, separator);
        if (begin == NULL) {
            return -1;
        }
        begin = strchr(begin + 1, separator);
        if (begin == NULL) {
            return -1;
        }
    }
    begin = strchr(begin + 1, separator);
    if (begin == NULL) {
        return -1;
    }
    end = strchr(begin + 1, separator);
    if (end != NULL) {
        length = end - (begin + 1);
    } else {
        length = strlen(begin + 1);
    }
    strncpy(value, begin + 1, length);
    value[length] = '\0';
    return length;
}

// TODO Returns a random number below max, or any number when max is 0; the first call makes the seed.
u32 fn_8031F02C(u32 max) {
    if (lbl_8060FBF0[0] == 0 && lbl_8060FBF0[1] == 0 && lbl_8060FBF0[2] == 0) {
        u64 seed;
        u64 time;

        NETGetWirelessMacAddress(&seed);
        time = OSGetTime();
        seed = (seed >> 24 & 0xFFFFFF) | time << 24;
        lbl_8060FBF0[0] = seed;
        lbl_8060FBF0[1] = 0x5D588B656C078965;
        lbl_8060FBF0[2] = 0x269EC3;
    }
    lbl_8060FBF0[0] = lbl_8060FBF0[1] * lbl_8060FBF0[0] + lbl_8060FBF0[2];
    if (max == 0) {
        return lbl_8060FBF0[0] >> 32;
    }
    return (lbl_8060FBF0[0] >> 32) * max >> 32;
}

// TODO Returns the length of a text of u16.
s32 fn_8031F174(const u16 *text) {
    s32 length = 0;

    while (*text != 0) {
        text++;
        length++;
    }
    return length;
}

// TODO Returns the status of a friend; in status 6, reads the keys SCM and SCN of the first text.
u8 fn_8031F198(const Unk803331D0 *friendData, u8 *scm, u8 *scn, char *text) {
    Unk8033D5AC status;
    char value[8];

    if (fn_803203F0(friendData, &status)) {
        if (status._004 == 6) {
            if (scm != NULL) {
                if (fn_8031EED4("SCM", value, status._008, '/') > 0) {
                    *scm = strtoul(value, NULL, 10);
                } else {
                    *scm = 0;
                }
            }
            if (scn != NULL) {
                if (fn_8031EED4("SCN", value, status._008, '/') > 0) {
                    *scn = strtoul(value, NULL, 10);
                } else {
                    *scn = 0;
                }
            }
        } else {
            if (scm != NULL) {
                *scm = 0;
            }
            if (scn != NULL) {
                *scn = 0;
            }
        }
        if (text != NULL) {
            strcpy(text, status._108);
        }
        return status._004;
    }

    if (scm != NULL) {
        *scm = 0;
    }
    if (scn != NULL) {
        *scn = 0;
    }
    return 0;
}

// TODO Gives data in base64 to fn_8031FC50, as the locationString of its message.
s32 fn_8031F2E4(const void *data, u32 size) {
    char text[0x100];
    s32 length;

    if (lbl_80640308 == NULL || !fn_80321BD4()) {
        return FALSE;
    }
    length = fn_8031C124(static_cast<const u8 *>(data), size, text, sizeof(text) - 1);
    if (length == -1) {
        return FALSE;
    }
    text[length] = '\0';
    return fn_8031FC50(-1, NULL, text) == 0;
}

// TODO Returns FALSE while fn_8031F57C goes through the friend list.
BOOL fn_8031F37C() {
    if (lbl_80640308 != NULL && (lbl_80640308->_22 == 1 || lbl_80640308->_22 == 2)) {
        return FALSE;
    }
    return TRUE;
}

// TODO DWC_DeleteBuddyFriendData, from the messages it prints.
void fn_8031F3AC(Unk803331D0 *friendData) {
    s32 profileId;

    if (lbl_80640308 != NULL && fn_80321BD4() && fn_803211B4() != NULL &&
        (profileId = fn_803336FC(fn_803211B4(), friendData)) != 0 && profileId != -1 &&
        fn_8033D794(lbl_80640308->_04, profileId)) {
        fn_8033D80C(lbl_80640308->_04, profileId);
        fn_8031CB34(DWC_DEBUG, "DWC_DeleteBuddyFriendData : Deleted buddy.\n");
    } else {
        fn_8031CB34(DWC_DEBUG, "DWC_DeleteBuddyFriendData : Only clear data.\n");
    }
    memset(friendData, 0, sizeof(Unk803331D0));
}

// TODO Sets a callback of the friend list; fn_80320704 and fn_80320BFC call it with an index of the list.
BOOL fn_8031F484(Unk8031F484Callback callback, void *param) {
    if (lbl_80640308 == NULL) {
        return FALSE;
    }
    lbl_80640308->_48 = callback;
    lbl_80640308->_4C = param;
    return TRUE;
}

// TODO Sets up lbl_80640308, the state of the friend list.
void fn_8031F4AC(
    Unk8031F4AC *control, Unk8033DB54 **arg1, const u16 *ingamesn, Unk803331D0 *friendList, s32 friendCount) {
    lbl_80640308 = control;
    lbl_80640308->_00 = 0;
    lbl_80640308->_04 = arg1;
    lbl_80640308->_08 = 0;
    lbl_80640308->_10 = 0;
    lbl_80640308->_18 = friendCount;
    lbl_80640308->_1C = friendList;
    lbl_80640308->_20 = 0;
    lbl_80640308->_21 = 0;
    lbl_80640308->_22 = 0;
    lbl_80640308->_23 = 0;
    lbl_80640308->_24 = 0;
    lbl_80640308->_28 = 0;
    lbl_80640308->_2C = ingamesn;
    lbl_80640308->_30 = NULL;
    lbl_80640308->_34 = NULL;
    lbl_80640308->_38 = NULL;
    lbl_80640308->_3C = NULL;
    lbl_80640308->_40 = NULL;
    lbl_80640308->_44 = NULL;
    lbl_80640308->_48 = NULL;
    lbl_80640308->_4C = NULL;
    lbl_80640308->_50 = NULL;
    lbl_80640308->_54 = NULL;
    lbl_80640308->_58 = 0;
    lbl_80640308->_5C = 0;
}

// TODO Updates the friend list every 300 ms and calls the update callback of fn_803223C4 once both parts are done.
void fn_8031F57C() {
    if (lbl_80640308 == NULL || lbl_80640308->_1C == NULL || fn_8031C56C()) {
        return;
    }
    if ((lbl_80640308->_24 != 0 || fn_8035858C()) && !fn_803585A4()) {
        fn_8031CB34(DWC_WARN, "Connection to the stats server was lost\n");
    }
    if (lbl_80640308->_04 != NULL && *lbl_80640308->_04 != NULL) {
        s32 result = 0;
        OSTime now = OSGetTime();

        if (OSTicksToMilliseconds(now - lbl_80640308->_10) >= 300) {
            lbl_80640308->_08++;
            result = fn_8033CE38(lbl_80640308->_04);
            now = OSGetTime();
            lbl_80640308->_10 = now;
        }
        if (result != 0) {
            return;
        }
        if (lbl_80640308->_1C != NULL && lbl_80640308->_22 != 3 && lbl_80640308->_08 > 7) {
            if (lbl_80640308->_22 <= 1) {
                fn_8031FD74(lbl_80640308->_1C, lbl_80640308->_18);
            }
            if (lbl_80640308->_20 >= lbl_80640308->_18) {
                lbl_80640308->_22 = 3;
                lbl_80640308->_23++;
            }
        }
    }
    if (lbl_80640308->_23 >= 2) {
        lbl_80640308->_23 = 0;
        lbl_80640308->_30(0, lbl_80640308->_21, lbl_80640308->_34);
        lbl_80640308->_00 = 2;
    }
}

// TODO Starts the update of the friend list with the callbacks of fn_803223C4; fn_803223C4 passes two texts it ignores.
void fn_8031F760(const char *arg0,
                 const char *arg1,
                 Unk803223C4UpdateCallback updateCallback,
                 void *updateParam,
                 Unk803223C4StatusCallback statusCallback,
                 void *statusParam,
                 Unk803223C4SameFriendCallback sameFriendCallback,
                 void *sameFriendParam) {
    lbl_80640308->_30 = updateCallback;
    lbl_80640308->_34 = updateParam;
    lbl_80640308->_38 = statusCallback;
    lbl_80640308->_3C = statusParam;
    lbl_80640308->_40 = sameFriendCallback;
    lbl_80640308->_44 = sameFriendParam;
    lbl_80640308->_21 = 0;
    lbl_80640308->_22 = 0;
    lbl_80640308->_23 = 0;
    lbl_80640308->_20 = 0;
    lbl_80640308->_00 = 1;
    if (lbl_80640308->_1C == NULL) {
        lbl_80640308->_23++;
    }
    lbl_80640308->_23++;
}

// TODO Stops the update of the friend list with an error.
void fn_8031F7F0(s32 error, s32 code) {
    if (lbl_80640308 == NULL || error == 0) {
        return;
    }
    fn_8031C580(error, code);
    if (lbl_80640308->_00 != 0 && lbl_80640308->_00 != 2) {
        lbl_80640308->_30(error, lbl_80640308->_21, lbl_80640308->_34);
    }
    if (lbl_80640308 != NULL) {
        lbl_80640308->_00 = 0;
        lbl_80640308->_22 = 0;
        lbl_80640308->_23 = 0;
    }
}

// TODO Buddy request callback, from the message it prints; looks the sender up with fn_80320A10 as the callback.
void fn_8031F888(Unk8033DB54 **arg0, void *arg1, void *param) {
    Unk8031F888 *request = static_cast<Unk8031F888 *>(arg1);

    fn_8031CB34(DWC_UPDATE_SV, "Received buddy request from %u\n", request->_000);
    if (lbl_80640308->_1C != NULL) {
        fn_8031CB34(DWC_UPDATE_SV, "Begin to search gpInfo.\n");
        fn_8033D13C(arg0, request->_000, 0, 0, fn_80320A10, NULL);
    }
}

// TODO Returns the profile ID of an entry of the friend list, or 0.
s32 fn_8031FADC(s32 idx) {
    s32 profileId;
    const Unk803331D0 *friendList = lbl_80640308->_1C;

    if (friendList == NULL) {
        return 0;
    }
    profileId = fn_803336FC(fn_803211B4(), &friendList[idx]);
    if (!profileId || profileId == -1) {
        return 0;
    }
    return profileId;
}

// TODO Restarts the delay of fn_8031F57C once the login is done.
void fn_8031FC10() {
    if (lbl_80640308 != NULL) {
        lbl_80640308->_08 = 0;
        lbl_80640308->_10 = OSGetTime();
    }
}

// TODO Drops the state of the friend list; fn_80321E84 calls it.
void fn_8031FD68(void) {
    lbl_80640308 = NULL;
}

// TODO Reads the status of a friend; returns FALSE when the friend is not a buddy.
BOOL fn_803203F0(const Unk803331D0 *friendData, Unk8033D5AC *status) {
    s32 idx = 0;
    s32 profileId;
    u8 isRead;

    if (lbl_80640308 == NULL || !fn_80321BD4()) {
        return FALSE;
    }
    profileId = fn_803336FC(fn_803211B4(), friendData);
    if (profileId > 0 && fn_8033D6FC(lbl_80640308->_04, profileId, &idx) != 0) {
        return FALSE;
    }
    if (profileId <= 0 || idx == -1) {
        return FALSE;
    }
    isRead = fn_8033D5AC(lbl_80640308->_04, idx, status) == 0;
    return isRead;
}

// Sets the last error after a "persistent error", resets the state of the stats server and calls _50.
static inline void stopStats(s32 error, s32 code) {
    if (lbl_80640308 == NULL || error == 0) {
        return;
    }
    fn_8031C580(error, code);
    fn_80358364();
    lbl_8064030C = 0;
    if (lbl_80640308 != NULL) {
        lbl_80640308->_24 = 0;
    }
    if (lbl_80640308->_50 != NULL) {
        lbl_80640308->_50(error, lbl_80640308->_54);
    }
}

// TODO Converts a "persistent error" for stopStats when lbl_8064030C is 1; returns the error.
s32 fn_803205E4(s32 error) {
    s32 type;
    s32 code;

    if (error == 0) {
        return 0;
    }
    fn_8031CB34(DWC_ERROR, "Friend, persistent error %d\n", error);
    switch (error) {
        case 1:
            type = 6;
            code = -50;
            break;
        case 2:
            type = 6;
            code = -30;
            break;
        case 3:
            type = 6;
            code = -20;
            break;
        case 5:
            type = 6;
            code = -40;
            break;
        case 7:
            type = 6;
            code = -70;
            break;
    }
    // The switch gives type and code no value for a result that it does not list, as in the game.
    if (lbl_8064030C == 1) {
        stopStats(type, code - 92000);
    }
    return error;
}

// TODO Starts the login of lbl_80640310 when fn_80321554 accepts it.
BOOL fn_80320FEC() {
    if (fn_80321554()) {
        lbl_80640310->_04 = 1;
        lbl_80640310->_30 = 0;
        return TRUE;
    }
    return FALSE;
}

// TODO Returns the ids that fn_80321BFC gives to the login.
Unk80333578 *fn_803211B4() {
    if (lbl_80640310 != NULL) {
        return lbl_80640310->_1C;
    }
    return NULL;
}

// TODO Stops the login with an error.
void fn_803211D0(s32 error, s32 code) {
    if (lbl_80640310 == NULL || error == 0) {
        return;
    }
    fn_8031C580(error, code);
    if (lbl_80640310->_14 != NULL) {
        lbl_80640310->_14(error, 0, lbl_80640310->_18);
    }
    if (lbl_80640310 != NULL) {
        lbl_80640310->_04 = 0;
        lbl_80640310->_30 = 0;
    }
}

// TODO Drops lbl_80640310, the state of the login.
void fn_80321254() {
    if (!fn_803349C8()) {
        fn_80334238();
    }
    lbl_80640310 = NULL;
}

// TODO Tells whether the login is done.
BOOL fn_80321BD4() {
    if (lbl_80640310 != NULL && lbl_80640310->_04 == 5) {
        return TRUE;
    }
    return FALSE;
}

// TODO DWC_InitFriendsMatch, from the message it prints.
void fn_80321BFC(void *control,
                 Unk80333578 *loginIds,
                 s32 arg2,
                 const char *arg3,
                 const char *arg4,
                 s32 arg5,
                 s32 arg6,
                 Unk803331D0 *friendList,
                 s32 friendCount) {
    s32 length;

    fn_8031CB34(DWC_DEBUG, "!!DWC_InitFriendsMatch() was called!!\n");
    lbl_80640318 = static_cast<Unk80322E90 *>(fn_8031C8EC(4, sizeof(Unk80322E90)));
    memset(lbl_80640318, 0, sizeof(Unk80322E90));
    fn_8031C550();
    lbl_80640318->_000 = NULL;
    lbl_80640318->_004._0 = fn_80326A5C;
    lbl_80640318->_004._4 = fn_80323E20;
    lbl_80640318->_004._8 = fn_80323E24;
    lbl_80640318->_004._C = fn_80324278;
    lbl_80640318->_014 = arg5 != 0 ? arg5 : 0x2000;
    lbl_80640318->_018 = arg6 != 0 ? arg6 : 0x2000;
    lbl_80640318->_01C = NULL;
    lbl_80640318->_020 = loginIds;
    lbl_80640318->_024 = 0;
    lbl_80640318->_028 = 0;
    lbl_80640318->_02C = 0;
    lbl_80640318->_02D = 0;
    lbl_80640318->_064 = 0;
    lbl_80640318->_068 = lbl_80620DE8;
    lbl_80640318->_06C = lbl_80620EE8;
    lbl_80640318->_070 = NULL;
    lbl_80640318->_074 = NULL;
    lbl_80640318->_078 = NULL;
    lbl_80640318->_07C = NULL;
    lbl_80640318->_080 = NULL;
    lbl_80640318->_084 = NULL;
    lbl_80640318->_088 = NULL;
    lbl_80640318->_08C = NULL;
    lbl_80640318->_090 = NULL;
    lbl_80640318->_094 = NULL;
    memset(lbl_8060FC08, 0, sizeof(lbl_8060FC08));
    memset(lbl_8060FC88, 0, sizeof(lbl_8060FC88));
    fn_80320E98(&lbl_80640318->_098,
                loginIds,
                &lbl_80640318->_01C,
                arg2,
                loginIds->_24,
                lbl_80640318->_02E,
                fn_803234D4,
                NULL);
    fn_8031F4AC(&lbl_80640318->_300, &lbl_80640318->_01C, lbl_80640318->_02E, friendList, friendCount);
    fn_80324A0C(&lbl_80640318->_360,
                &lbl_80640318->_01C,
                &lbl_80640318->_000,
                &lbl_80640318->_004,
                lbl_80620DE8,
                lbl_80620EE8,
                friendList,
                friendCount);
    fn_80330FF4(&lbl_80640318->_7F8);
    length = strlen(arg4) < sizeof(lbl_80620EE8) ? strlen(arg4) : sizeof(lbl_80620EE8) - 1;
    memcpy(lbl_80620EE8, arg4, length);
    lbl_80620EE8[length] = '\0';
}

// Frees what fn_8034DE38 sets up for QR2 ("QR2 is already set up").
static inline void closeQR2() {
    if (lbl_80640318->_360._010 != NULL) {
        fn_8034E634(lbl_80640318->_360._010);
        lbl_80640318->_360._010 = NULL;
    }
    lbl_80640318->_360._018 = 0;
}

// TODO DWC_ShutdownFriendsMatch, from the message it prints.
void fn_80321E84() {
    fn_8031CB34(DWC_DEBUG, "!!DWC_ShutdownFriendsMatch() was called!! stpDwcCnt = 0x%x\n", lbl_80640318);
    if (lbl_80640318 == NULL) {
        return;
    }
    closeQR2();
    if (lbl_80640318->_360._0E4 != NULL) {
        fn_8035E49C(lbl_80640318->_360._0E4);
        lbl_80640318->_360._0E4 = NULL;
    }
    fn_8035ABB4();
    fn_80358364();
    if (lbl_80640318->_01C != NULL) {
        fn_8033CE74(&lbl_80640318->_01C, 0, NULL, NULL);
        fn_8033CE74(&lbl_80640318->_01C, 3, NULL, NULL);
        fn_8033CE74(&lbl_80640318->_01C, 1, NULL, NULL);
        fn_8033CE74(&lbl_80640318->_01C, 2, NULL, NULL);
        fn_8033CE38(&lbl_80640318->_01C);
        fn_8033CE18(&lbl_80640318->_01C);
        lbl_80640318->_01C = NULL;
    }
    fn_80321254();
    fn_8031FD68();
    fn_80327E8C();
    fn_80331450();
    if (lbl_80640318->_000 != NULL) {
        fn_803499F8(lbl_80640318->_000);
        lbl_80640318->_000 = NULL;
    }
    fn_8031C988(4, lbl_80640318, 0);
    lbl_80640318 = NULL;
}

// Changes the state and keeps the one before.
static inline void setState(s32 state) {
    lbl_80640318->_028 = lbl_80640318->_024;
    lbl_80640318->_024 = state;
}

// TODO Runs the part of the library that the state of lbl_80640318 calls for.
void fn_80321FEC() {
    if (lbl_80640318 == NULL || lbl_80640318->_024 == 0 || fn_8031C56C()) {
        return;
    }
    switch (lbl_80640318->_024) {
        case 1:
            switch (fn_803394D4()) {
                case 1:
                    fn_8031CB34(DWC_ACHECK, "Confirmed the backend of GameSpy server.\n");
                    if (fn_8032328C(fn_8033CDEC(&lbl_80640318->_01C, lbl_80640318->_098._08, 16, 11)) != 0) {
                        return;
                    }
                    if (fn_8032328C(fn_8033CE74(&lbl_80640318->_01C, 0, fn_80323834, NULL)) != 0) {
                        return;
                    }
                    if (fn_8032328C(fn_8033CE74(&lbl_80640318->_01C, 3, fn_80323CA4, NULL)) != 0) {
                        return;
                    }
                    if (fn_8032328C(fn_8033CE74(&lbl_80640318->_01C, 1, fn_8031F888, NULL)) != 0) {
                        return;
                    }
                    if (fn_8032328C(fn_8033CE74(&lbl_80640318->_01C, 2, fn_8031F9C0, NULL)) != 0) {
                        return;
                    }
                    setState(2);
                    if (!fn_80320FEC()) {
                        fn_803211D0(2, -20100);
                    }
                    break;
                case 2: fn_803211D0(3, -20110); return;
                case 3: fn_803211D0(4, -20101); return;
            }
            break;
        case 2: fn_80321038(); break;
        case 3:
        case 4:
            fn_8031F57C();
            fn_803254A8(FALSE);
            break;
        case 5:
            fn_803254A8(TRUE);
            fn_8031F57C();
            break;
        case 6:
            fn_803311C0();
            fn_8031F57C();
            if (lbl_80640318->_360._015 == 2 || lbl_80640318->_360._015 == 3) {
                fn_803254A8(TRUE);
            } else if (lbl_80640318->_000 != NULL) {
                fn_803254A8(FALSE);
            }
            break;
    }
    if (lbl_80640318->_360._018 == 1) {
        closeQR2();
    }
}

// TODO DWC_UpdateServersAsync, from the message it prints.
s32 fn_803223C4(s32 arg0,
                Unk803223C4UpdateCallback updateCallback,
                void *updateParam,
                Unk803223C4StatusCallback statusCallback,
                void *statusParam,
                Unk803223C4SameFriendCallback sameFriendCallback,
                void *sameFriendParam) {
    fn_8031CB34(DWC_DEBUG, "!!DWC_UpdateServersAsync() was called!!\n");
    if (fn_8031C56C() || lbl_80640318->_024 < 3 || lbl_80640318->_024 == 4) {
        fn_8031CB34(DWC_DEBUG, "But ignored.\n");
        return FALSE;
    }
    lbl_80640318->_078 = updateCallback;
    lbl_80640318->_07C = updateParam;
    lbl_80640318->_028 = lbl_80640318->_024;
    lbl_80640318->_024 = 4;
    fn_8031F760(lbl_80640318->_098._04C,
                lbl_80640318->_098._14C,
                fn_80323574,
                NULL,
                statusCallback,
                statusParam,
                sameFriendCallback,
                sameFriendParam);
    return TRUE;
}

// TODO DWC_ConnectToAnybodyAsync, from the message it prints.
s32 fn_803224B0(u8 arg0,
                const char *filter,
                Unk803224B0Callback callback,
                void *param,
                Unk803224B0EvalCallback evalCallback,
                void *evalParam) {
    fn_8031CB34(DWC_DEBUG, "!!DWC_ConnectToAnybodyAsync() was called!!\n");
    if (fn_8031C56C() || lbl_80640318->_024 != 3) {
        fn_8031CB34(DWC_DEBUG, "But ignored.\n");
        return 0;
    }
    memset(lbl_8060FC08, 0, sizeof(lbl_8060FC08));
    memset(lbl_8060FC88, 0, sizeof(lbl_8060FC88));
    lbl_80640318->_080 = callback;
    lbl_80640318->_084 = param;
    lbl_80640318->_028 = lbl_80640318->_024;
    lbl_80640318->_024 = 5;
    fn_80324D14(arg0 - 1, filter, fn_803235A8, NULL, evalCallback, evalParam);
    return 1;
}

// TODO DWC_SetupGameServer, from the message it prints.
s32 fn_803225B8(u8 arg0,
                Unk803225B8Callback callback,
                void *param,
                Unk803225B8NewClientCallback newClientCallback,
                void *newClientParam) {
    fn_8031CB34(DWC_DEBUG, "!!DWC_SetupGameServer() was called!!\n");
    if (fn_8031C56C() || lbl_80640318->_024 != 3) {
        fn_8031CB34(DWC_DEBUG, "But ignored.\n");
        return 0;
    }
    memset(lbl_8060FC08, 0, sizeof(lbl_8060FC08));
    memset(lbl_8060FC88, 0, sizeof(lbl_8060FC88));
    lbl_80640318->_088 = callback;
    lbl_80640318->_08C = param;
    lbl_80640318->_02C = 0;
    lbl_80640318->_028 = lbl_80640318->_024;
    lbl_80640318->_024 = 5;
    fn_803250F8(arg0 - 1, fn_803235A8, NULL, newClientCallback, newClientParam);
    return 1;
}

// TODO Sets a callback of lbl_80640318.
BOOL fn_80322950(Unk80322950Callback callback, void *param) {
    if (lbl_80640318 == NULL) {
        return FALSE;
    }
    lbl_80640318->_090 = callback;
    lbl_80640318->_094 = param;
    return TRUE;
}

// TODO Returns the number of hosts ("numHost" in the message of fn_8032C540) plus one.
s32 fn_80322B9C() {
    if (lbl_80640318 == NULL) {
        return 0;
    }
    if (lbl_80640318->_360._015 == 2 || lbl_80640318->_360._015 == 3) {
        return fn_80327BDC() + 1;
    }
    return fn_80327BC0() + 1;
}

// TODO Returns the aid that fn_80330EEC does not ping.
u8 fn_80322BF8() {
    if (lbl_80640318 != NULL) {
        return lbl_80640318->_02C;
    }
    return 0;
}

// TODO Gives the list of the aids; returns its length.
s32 fn_80322C14(u8 **aidList) {
    if (lbl_80640318 == NULL) {
        return 0;
    }
    *aidList = lbl_80640318->_360._2E0;
    if (lbl_80640318->_360._015 == 2 || lbl_80640318->_360._015 == 3) {
        return fn_80327D00(aidList);
    }
    return fn_80327CD4(aidList);
}

// TODO Returns the state of lbl_80640318; fn_803243B0 cancels in state 5.
s32 fn_80322E74() {
    if (lbl_80640318 != NULL) {
        return lbl_80640318->_024;
    }
    return 0;
}

// TODO Opens the gt2 socket on a random port from 0xC000 to 0xFFFF.
s32 fn_80322E90() {
    u16 port;
    s32 result;

    if (lbl_80640318->_000 != NULL) {
        fn_8031CB34(DWC_WARN, "gt2Socket is already made.\n");
        return 0;
    }
    port = fn_8031F02C(0x4000) + 0xC000;
    fn_8031CB34(DWC_MATCH_NN, "--- Private port = %d ---\n", port);
    result = fn_803499F0(&lbl_80640318->_000,
                         fn_8034DB4C(0, port, NULL),
                         lbl_80640318->_014,
                         lbl_80640318->_018,
                         fn_803242D0);
    if (fn_80323404(result)) {
        return result;
    }
    fn_80349A88(lbl_80640318->_000, fn_80326510);
    fn_80349DF0(lbl_80640318->_000, fn_8032639C);
    return result;
}

// TODO Returns the connection to an aid.
Unk80349DB8 *fn_80322F88(u8 aid) {
    s32 i;

    if (lbl_80640318 == NULL) {
        return NULL;
    }
    for (i = 0; i < 32; i++) {
        if (lbl_8060FC08[i] != NULL && aid == fn_80349E00(lbl_8060FC08[i])->_1) {
            return lbl_8060FC08[i];
        }
    }
    return NULL;
}

// TODO Returns the aid of a connection.
u8 fn_80323024(Unk80349DB8 *connection) {
    return fn_80349E00(connection)->_1;
}

// TODO Returns the index of a free entry of lbl_8060FC08, or -1.
s32 fn_80323048() {
    s32 i;

    for (i = 0; i < 32; i++) {
        if (lbl_8060FC08[i] == NULL) {
            return i;
        }
    }
    return -1;
}

// TODO Returns the entry of lbl_8060FC08 for a connection.
Unk80349DB8 **fn_803230EC(s32 idx) {
    return &lbl_8060FC08[idx];
}

// TODO Returns the data attached to the connection with the same index in lbl_8060FC08.
Unk803231FC *fn_803231FC(s32 idx) {
    return &lbl_8060FC88[idx];
}

// TODO Tells whether there is a connection to an aid.
BOOL fn_80323210(u8 aid) {
    s32 i;

    for (i = 0; i < 32; i++) {
        if (lbl_8060FC08[i] != NULL && aid == fn_80349E00(lbl_8060FC08[i])->_1) {
            return TRUE;
        }
    }
    return FALSE;
}

// TODO Turns a GP error into an error and a code for the state of lbl_80640318; returns the GP error.
s32 fn_8032328C(s32 result) {
    s32 code;
    s32 error;

    if (result == 0) {
        return 0;
    }
    fn_8031CB34(DWC_ERROR, "Main, GP error %d\n", result);
    switch (result) {
        case 1:
            error = 9;
            code = -1;
            break;
        case 2:
            error = 9;
            code = -2;
            break;
        case 3:
            error = 6;
            code = -10;
            break;
        case 4:
            error = 6;
            code = -20;
            break;
    }
    switch (lbl_80640318->_024) {
        case 1:
            code -= 61000;
            fn_803211D0(error, code);
            break;
        case 2:
            code -= 61000;
            if (lbl_80640318->_098._04 < 1) {
                fn_803211D0(error, code);
            } else {
                fn_8031CB34(DWC_ERROR, "Not handle an error here.\n");
            }
            break;
        case 5:
            code -= 81000;
            fn_80326F00(error, code);
            break;
        case 4:  code -= 71000; break;
        case 3:
        default: code -= 91000; break;
    }
    fn_8031F7F0(error, code);
    return result;
}

// TODO Stops the login on a "GT2 error"; returns the error.
s32 fn_80323404(s32 result) {
    s32 error;
    s32 code;

    if (result == 0) {
        return 0;
    }
    fn_8031CB34(DWC_ERROR, "Main, GT2 error %d\n", result);
    switch (result) {
        case 1:
            error = 9;
            code = -1;
            break;
        case 2:
        case 5:
            error = 0;
            code = 0;
            result = 0;
            break;
        case 3:
            error = 6;
            code = -10;
            break;
        case 4:
            error = 6;
            code = -30;
            break;
        case 6:
            error = 6;
            code = -70;
            break;
        case 7:
            error = 6;
            code = -80;
            break;
    }
    // The switch gives error and code no value for a result that it does not list, as in the game.
    if (error != 0) {
        fn_803211D0(error, code - 67000);
    }
    return result;
}

// TODO Login callback that fn_80321BFC sets.
void fn_803234D4(s32 error, s32 profileId, void *param) {
    if (error == 0) {
        lbl_80640318->_064 = profileId;
        lbl_80640318->_028 = lbl_80640318->_024;
        lbl_80640318->_024 = 3;
        fn_8031FC10();
    } else {
        lbl_80640318->_028 = lbl_80640318->_024;
        lbl_80640318->_024 = 0;
    }
    if (lbl_80640318->_070 != NULL) {
        lbl_80640318->_070(error, profileId, lbl_80640318->_074);
    }
}

// TODO Update callback that fn_803223C4 gives to fn_8031F760; goes back to the state before the update.
void fn_80323574(s32 error, s32 changed, void *param) {
    s32 state = lbl_80640318->_028;

    if (state != 4) {
        lbl_80640318->_028 = lbl_80640318->_024;
        lbl_80640318->_024 = state;
    }
    lbl_80640318->_078(error, changed, lbl_80640318->_07C);
}

// Returns the "AID bitmap" of a list, with the bit of each aid.
static inline u32 getAidBitmap(const u8 *aids, s32 count) {
    u32 bitmap = 0;
    s32 i;

    for (i = 0; i < count; i++) {
        bitmap |= 1 << aids[i];
    }
    return bitmap;
}

// TODO Matching callback that fn_803224B0, fn_803225B8 and fn_803226C4 give; calls the callback of these functions.
void fn_803235A8(s32 result, s32 arg1, s32 arg2, s32 arg3, s32 idx, void *param) {
    s32 i;

    if (result == 0 && arg1 != 0) {
        if (lbl_80640318->_360._1A4 == 0) {
            fn_8032708C();
            setState(3);
        }
    } else if (result == 0) {
        setState(6);
        for (i = 0; i <= lbl_80640318->_360._00D; i++) {
            if (lbl_80640318->_064 == lbl_80640318->_360._0F8[i]) {
                lbl_80640318->_02C = lbl_80640318->_360._2E0[i];
                break;
            }
        }
    }
    lbl_80640318->_360._300 = getAidBitmap(lbl_80640318->_360._2E0, lbl_80640318->_360._00D + 1);
    fn_80327BF8();
    if (lbl_80640318->_360._015 == 2 || lbl_80640318->_360._015 == 3) {
        lbl_80640318->_088(result, arg1, arg2, arg3, idx, lbl_80640318->_08C);
    } else {
        lbl_80640318->_080(result, arg1, lbl_80640318->_084);
    }
    if (result != 0 && lbl_80640318 != NULL && lbl_80640318->_024 == 5) {
        setState(3);
    }
}

// TODO Received callback that fn_80321BFC sets.
void fn_80323E20(Unk80349DB8 *connection, void *message, s32 size, s32 arg3) {
    fn_8033102C(connection, message, size, arg3);
}

// TODO Ping callback that fn_80321BFC sets.
void fn_80324278(Unk80349DB8 *connection, s32 latency) {
    fn_8031CB34(DWC_TRANSPORT, "Ping: %dms\n", latency);
    fn_80331168(connection, latency);
}

// TODO Error callback of the gt2 socket.
void fn_803242D0(Unk80349DE8 *socket) {
    lbl_8064031C = fn_80337FA8(fn_80349DE8(socket));
    fn_8031CB34(DWC_ERROR, "Socket fatal error! (%d)\n", lbl_8064031C);
    fn_8031C580(9, -97003);
    lbl_80640318->_000 = NULL;
}

// TODO DWC_RegisterMatchingStatus, from the message it prints.
BOOL fn_8032432C() {
    fn_8031CB34(DWC_DEBUG, "!!DWC_RegisterMatchingStatus() was called!!\n");
    if (lbl_80640328 == NULL || lbl_80640328->_210 == 0 || fn_8031C56C()) {
        fn_8031CB34(DWC_DEBUG, "But ignored.\n");
        return FALSE;
    }
    return fn_80324B90(lbl_80640328->_210) == 0;
}

static inline BOOL isAbleToCancel() {
    if (fn_8031C56C()) {
        return FALSE;
    }
    if (lbl_80640328 == NULL || fn_80322E74() != 5 || lbl_80640328->_1AD != 0) {
        return FALSE;
    }
    return TRUE;
}

// TODO Cancels the matching, from the message of fn_8032C540.
s32 fn_803243B0() {
    if (isAbleToCancel()) {
        fn_8032C540();
        return TRUE;
    }
    fn_8031CB34(DWC_DEBUG, "Now unable to cancel.\n");
    return FALSE;
}

// TODO Returns the value of a key of a server that was found, such as those of fn_80324440.
s32 fn_80324800(s32 idx, const char *name, s32 defaultValue) {
    Unk8035D660 *server;

    if (lbl_80640328 == NULL || fn_8031C56C()) {
        return defaultValue;
    }
    server = fn_8035E8B0(lbl_80640328->_0E4, idx);
    if (server != NULL) {
        return fn_8035D660(server, name, defaultValue);
    }
    return defaultValue;
}

// TODO DWC_SetMatchingOption, from the message it prints.
s32 fn_8032488C(s32 option, const void *value, s32 size) {
    const Unk8032488C *source;

    fn_8031CB34(DWC_DEBUG, "!!DWC_SetMatchingOption() was called!! type %d\n", option);
    if (lbl_80640328 == NULL) {
        return 1;
    }
    if (value == NULL) {
        return 3;
    }
    switch (option) {
        case 0:
            if (lbl_80640328->_1A4 == 19) {
                return 1;
            }
            source = static_cast<const Unk8032488C *>(value);
            if (source->_0 != 0 && source->_1 <= 1) {
                return 3;
            }
            if (lbl_80640324 == NULL) {
                lbl_80640324 = static_cast<Unk80640324 *>(fn_8031C8EC(4, sizeof(Unk80640324)));
                if (lbl_80640324 == NULL) {
                    return 4;
                }
            }
            lbl_80640324->_00 = source->_0;
            lbl_80640324->_01 = source->_1;
            lbl_80640324->_02 = 0;
            lbl_80640324->_03 = 0;
            lbl_80640324->_04 = source->_4;
            lbl_80640324->_08 = 0;
            lbl_80640324->_0C = 0;
            lbl_80640324->_10 = OSGetTime();
            lbl_80640324->_18 = OSGetTime();
            return 0;
        case 1:
            lbl_8064032C._0 = *static_cast<const BOOL *>(value) != 0;
            lbl_8064032C._1 = 0;
            return 0;
        default: return 2;
    }
}

// Frees the keys of lbl_8060FD88.
static inline void clearKeys() {
    s32 i;

    for (i = 0; i < KEY_COUNT; i++) {
        if (lbl_8060FD88[i]._4 != NULL) {
            fn_8031C988(4, lbl_8060FD88[i]._4, 0);
        }
    }
    memset(lbl_8060FD88, 0, sizeof(lbl_8060FD88));
}

// TODO Sets up lbl_80640328, the state of the matching.
void fn_80324A0C(Unk8032708C *control,
                 Unk8033DB54 **arg1,
                 Unk80349DE8 **socket,
                 const Unk80349A8C *callbacks,
                 const char *arg4,
                 const char *arg5,
                 Unk803331D0 *friendList,
                 s32 friendCount) {
    lbl_80640328 = control;
    lbl_80640328->_000 = arg1;
    lbl_80640328->_004 = socket;
    lbl_80640328->_008 = callbacks;
    lbl_80640328->_010 = NULL;
    lbl_80640328->_01C = 0;
    lbl_80640328->_01A = 0;
    lbl_80640328->_0E4 = NULL;
    lbl_80640328->_1A4 = 0;
    lbl_80640328->_00F = 0;
    lbl_80640328->_019 = 0;
    lbl_80640328->_1B3 = 0;
    lbl_80640328->_1BA = 0;
    lbl_80640328->_1E8 = 0;
    lbl_80640328->_210 = 0;
    lbl_80640328->_304 = arg4;
    lbl_80640328->_308 = arg5;
    lbl_80640328->_30C = friendList;
    lbl_80640328->_310 = friendCount;
    memset(lbl_80640328->_314, 0, sizeof(lbl_80640328->_314));
    lbl_80640328->_354 = 0;
    lbl_80640328->_478 = NULL;
    lbl_80640328->_47C = NULL;
    lbl_80640328->_488 = NULL;
    lbl_80640328->_48C = NULL;
    lbl_80640328->_490 = NULL;
    lbl_80640328->_494 = NULL;
    lbl_80640328->_178 = 0;
    clearKeys();
    lbl_8064032C._0 = 0;
    lbl_8064032C._1 = 0;
    lbl_8064032C._2 = 0;
    fn_80327F64(0);
}

// TODO Sets QR2 up ("QR2 is already set up"); tries up to 5 times while the result is 3.
s32 fn_80324B90(s32 arg0) {
    s32 i;
    s32 result;

    if (lbl_80640328->_010 != NULL) {
        fn_8031CB34(DWC_MATCH_NN, "QR2 is already set up.\n");
        return 0;
    }
    lbl_80640328->_210 = arg0;
    for (i = 0; i < 5; i++) {
        Unk8032708C *control = lbl_80640328;

        result = fn_8034DE38(&control->_010,
                             fn_80349DE8(*control->_004),
                             fn_80349DC0(*control->_004),
                             control->_304,
                             control->_308,
                             1,
                             1,
                             fn_8032FBE8,
                             fn_8032FE1C,
                             fn_8032FE20,
                             fn_8032FE24,
                             fn_8032FF14,
                             fn_8032FF1C,
                             NULL);
        if (result == 0) {
            break;
        }
        if (result == 3 && i != 4) {
            continue;
        }
        fn_8032E6C4(result);
        return result;
    }
    lbl_80640328->_01C = 0;
    lbl_80640328->_01A = 0;
    fn_8034E2CC(lbl_80640328->_010, fn_8032FF84);
    fn_8034E2A4(lbl_80640328->_010, fn_8032FFE4);
    fn_8034E2B8(lbl_80640328->_010, fn_803300D0);
    fn_8034E5C0(lbl_80640328->_010);
    return result;
}

// TODO Reads a received command ("RECV-0x%02x"): one byte, then numbers between separators.
void fn_80326E3C(s32 arg0, s32 profileId, char *text) {
    char number[16];
    u32 values[128];
    s32 i;

    fn_8031CB34(DWC_MATCH_NN, "<GP> RECV-0x%02x <- [--------:-----] [pid=%u]\n", text[0], profileId);
    for (i = 0; i < 128; i++) {
        if (fn_80328CAC(number, &text[1], i) == -1) {
            break;
        }
        values[i] = strtoul(number, NULL, 10);
    }
    fn_80328D70(text[0], profileId, 0, 0, values, i);
}

// The state of the matching, where the result of a call goes into it or is given to its callback.
static inline Unk8032708C *getControl() {
    return lbl_80640328;
}

// Closes all the connections; fn_80327860 does nothing while _1AC is 2.
static inline void closeConnections() {
    lbl_80640328->_1AC = 2;
    fn_80349D70(*lbl_80640328->_004);
    lbl_80640328->_1AC = 0;
}

// Closes the matching, from the message it prints.
static inline void closeMatching() {
    fn_8031CB34(DWC_MATCH_NN, " Close Matching....\n");
    if (lbl_80640328 == NULL) {
        return;
    }
    if (lbl_80640328->_0E4 != NULL) {
        fn_8035E49C(lbl_80640328->_0E4);
        lbl_80640328->_0E4 = NULL;
    }
    fn_8035ABB4();
    lbl_80640328->_1A4 = 0;
    if (lbl_80640320 != NULL) {
        fn_8031C988(4, lbl_80640320, 0);
        lbl_80640320 = NULL;
    }
    clearKeys();
    lbl_80640328->_018 = 1;
}

// TODO Closes the matching after an error and gives the error to the callback _478.
void fn_80326F00(s32 error, s32 code) {
    if (lbl_80640328 == NULL || error == 0) {
        return;
    }
    closeConnections();
    fn_8031C580(error, code);
    fn_8031FC50(1, "", NULL);
    getControl()->_478(error,
                       0,
                       getControl()->_21C == 0 ? TRUE : FALSE,
                       getControl()->_015 == 2 ? TRUE : FALSE,
                       fn_8031FB48(getControl()->_21C),
                       getControl()->_47C);
    closeMatching();
}

// TODO Resets _014, the "numHost nn" of fn_8032C540, and calls QR2, except in state 2.
void fn_8032708C() {
    if (lbl_80640328->_015 != 2) {
        lbl_80640328->_014 = 0;
        lbl_80640328->_016 = 0;
        fn_8034E5C0(lbl_80640328->_010);
    }
}

// TODO Handles a received SYN packet, from the message it prints; fn_8033145C calls it.
void fn_803270BC(u8 aid, u16 type, u8 *data) {
    fn_8031CB34(DWC_MATCH_GT2, "Received SYN %d packet from aid %d.\n", type - 2, aid);
    switch (type) {
        case 2:
            if (lbl_80640328->_1A4 == 1) {
                u8 idx;

                if (data[0] == 1) {
                    lbl_80640328->_21C = 0;
                }
                idx = data[1];
                lbl_80640328->_2E0[idx] = data[2];
                lbl_80640328->_0F8[idx] = lbl_80640328->_210;
                if (lbl_80640328->_015 == 0 || lbl_80640328->_015 == 1) {
                    lbl_80640328->_016 = lbl_80640328->_00D;
                }
                lbl_80640328->_1B1 = 0;
                lbl_80640328->_1A4 = 9;
            }
            fn_8032D05C(aid, 3);
            break;
        case 3:
            if (lbl_80640328->_1A4 == 16) {
                Unk8032708C *control;
                s32 latency;
                u32 aidMask;
                s32 i;

                lbl_80640328->_1E0 |= 1 << aid;
                control = lbl_80640328;
                latency = data[0] | data[1] << 8;
                if (latency > control->_1B4) {
                    control->_1B4 = latency;
                }
                aidMask = 0;
                for (i = 1; i <= lbl_80640328->_00D; i++) {
                    aidMask |= 1 << lbl_80640328->_2E0[i];
                }
                if (aidMask == lbl_80640328->_1E0) {
                    for (i = 1; i <= lbl_80640328->_00D; i++) {
                        fn_8032D05C(lbl_80640328->_2E0[i], 4);
                    }
                    lbl_80640328->_1A4 = 17;
                    fn_8031CB34(DWC_MATCH_GT2, "Wait max latency %d msec.\n", lbl_80640328->_1B4);
                }
            } else {
                fn_8032D05C(aid, 4);
            }
            break;
        case 4:
            if (lbl_80640328->_1A4 == 9) {
                fn_8032BB1C(4);
            }
            break;
    }
}

// TODO fn_80323E24 calls it when a connection closes.
void fn_80327860(s32 arg0) {
    if (lbl_80640328->_1AC != 2) {
        fn_8032B4BC(arg0);
    }
}

// TODO Returns the "numHost gt2" of fn_8032C540; fn_80322B9C uses it outside states 2 and 3.
s32 fn_80327BC0() {
    if (lbl_80640328 != NULL) {
        return lbl_80640328->_00D;
    }
    return 0;
}

// TODO Returns the count of fn_80327BF8; fn_80322B9C uses it in states 2 and 3.
s32 fn_80327BDC() {
    if (lbl_80640328 != NULL) {
        return lbl_80640328->_00E;
    }
    return 0;
}

// TODO Counts the aids of the bitmap _300, less one.
void fn_80327BF8() {
    s32 count = -1;
    s32 i;

    for (i = 0; i < 32; i++) {
        if (1 << i & lbl_80640328->_300) {
            count++;
        }
    }
    if (count == -1) {
        lbl_80640328->_00E = 0;
    } else {
        lbl_80640328->_00E = count;
    }
}

// TODO Gives the list of the aids; returns its length.
s32 fn_80327CD4(u8 **aidList) {
    if (lbl_80640328 == NULL) {
        return 0;
    }
    *aidList = lbl_80640328->_2E0;
    return lbl_80640328->_00D + 1;
}

// TODO fn_80327CD4 for the aids that are in the bitmap _300.
s32 fn_80327D00(u8 **aidList) {
    s32 i;

    if (lbl_80640328 == NULL) {
        return 0;
    }
    memset(lbl_806104C0, 0, sizeof(lbl_806104C0));
    for (i = 0; i <= lbl_80640328->_00E; i++) {
        if (!(lbl_80640328->_300 & 1 << lbl_80640328->_2E0[i])) {
            break;
        }
        lbl_806104C0[i] = lbl_80640328->_2E0[i];
    }
    *aidList = lbl_806104C0;
    return lbl_80640328->_00E + 1;
}

// TODO Gives the keys SCM, SCN and VER to fn_8031FC50 when _015 is 2.
s32 fn_80327DB8() {
    char number[12];
    char text[32];

    if (lbl_80640328->_015 != 2) {
        return 0;
    }
    snprintf(number, sizeof(number), "%u", lbl_80640328->_016 + 1);
    fn_8031EDEC("SCM", number, text, '/');
    snprintf(number, sizeof(number), "%u", lbl_80640328->_00D + 1);
    fn_8031EE44("SCN", number, text, '/');
    snprintf(number, sizeof(number), "%u", SB_COMMAND_VERSION);
    fn_8031EE44("VER", number, text, '/');
    return fn_8031FC50(6, text, NULL);
}

// TODO Drops the state of the matching and frees its blocks; fn_80321E84 calls it.
void fn_80327E8C() {
    lbl_80640328 = NULL;
    if (lbl_80640320 != NULL) {
        fn_8031C988(4, lbl_80640320, 0);
        lbl_80640320 = NULL;
    }
    clearKeys();
    if (lbl_80640324 != NULL) {
        fn_8031C988(4, lbl_80640324, 0);
        lbl_80640324 = NULL;
    }
    lbl_8064032C._0 = 0;
    lbl_8064032C._1 = 0;
}

// TODO fn_80323E24 calls it when a connection closes.
BOOL fn_80327F54() {
    return lbl_80640328 == NULL;
}

// TODO Clears the state of the matching: all of it for 0, less for 1, the least for 2.
void fn_80327F64(s32 level) {
    lbl_80640328->_00C = 0;
    lbl_80640328->_180 = 0;
    Unk8032708C *control = lbl_80640328;

    control->_182 = fn_8031F02C(0x10000);
    lbl_80640328->_184 = 0;
    lbl_80640328->_188 = 0;
    lbl_80640328->_190 = 0;
    lbl_80640328->_1A8 = 0;
    lbl_80640328->_1AD = 0;
    lbl_80640328->_1AE = 0;
    lbl_80640328->_1AF = 0;
    lbl_80640328->_1B0 = 0;
    lbl_80640328->_1AB = 0;
    lbl_80640328->_1AC = 0;
    lbl_80640328->_1B6 = 0;
    lbl_80640328->_1B8 = 0;
    lbl_80640328->_1BC = 0;
    lbl_80640328->_1F0 = 0;
    lbl_80640328->_200 = 0;
    memset(&lbl_80640328->_3E0, 0, sizeof(lbl_80640328->_3E0));
    if (level == 2) {
        lbl_80640328->_014 = lbl_80640328->_00D;
        if (lbl_80640328->_015 == 3) {
            lbl_80640328->_1A4 = 1;
        } else if (lbl_80640328->_015 == 2) {
            lbl_80640328->_1A4 = 10;
        }
        return;
    }
    lbl_80640328->_00D = 0;
    lbl_80640328->_00E = 0;
    lbl_80640328->_014 = 0;
    lbl_80640328->_017 = 0;
    lbl_80640328->_020 = 0;
    lbl_80640328->_0E8 = 0;
    lbl_80640328->_1A9 = 0;
    lbl_80640328->_1B4 = 0;
    lbl_80640328->_1C0 = 0;
    lbl_80640328->_1C8 = 0;
    lbl_80640328->_1D0 = 0;
    lbl_80640328->_1D8 = 0;
    lbl_80640328->_1E0 = 0;
    lbl_80640328->_214 = 0;
    lbl_80640328->_218 = 0;
    lbl_80640328->_300 = 0;
    memset(lbl_80640328->_024, 0, sizeof(lbl_80640328->_024));
    memset(lbl_80640328->_0A4, 0, sizeof(lbl_80640328->_0A4));
    memset(lbl_80640328->_0F8, 0, sizeof(lbl_80640328->_0F8));
    memset(&lbl_80640328->_198, 0, sizeof(lbl_80640328->_198));
    memset(lbl_80640328->_220, 0, sizeof(lbl_80640328->_220));
    memset(lbl_80640328->_2A0, 0, sizeof(lbl_80640328->_2A0));
    memset(lbl_80640328->_2E0, 0, sizeof(lbl_80640328->_2E0));
    memset(lbl_80640328->_358, 0, sizeof(lbl_80640328->_358));
    if (level == 1) {
        if (lbl_80640328->_015 == 0) {
            lbl_80640328->_1A4 = 3;
        } else if (lbl_80640328->_015 == 1) {
            lbl_80640328->_1A4 = 4;
        }
        return;
    }
    lbl_80640328->_015 = 0;
    lbl_80640328->_016 = 0;
    lbl_80640328->_018 = 0;
    lbl_80640328->_21C = 0;
    lbl_80640328->_1AA = 0;
    lbl_80640328->_1B2 = 0;
    lbl_80640328->_1B1 = 0;
    lbl_80640328->_208 = 0;
    lbl_80640328->_480 = NULL;
    lbl_80640328->_484 = NULL;
}

// Sends a command of the matching as a buddy message: "GPCM", the version, 'v', "MAT", the command and its values.
static inline s32 sendBuddyMessage(Unk8033DB54 **connection, s32 profileId, u8 command, const char *text) {
    char message[0x200];
    s32 length = snprintf(message, sizeof(message), "%s%dv%s", "GPCM", SB_COMMAND_VERSION, "MAT");
    char *end = &message[1];
    s32 textLength;

    message[length] = command;
    end += length;
    end[0] = '\0';
    textLength = strlen(text);
    memcpy(end, text, textLength);
    end[textLength] = '\0';
    return fn_8033DABC(connection, profileId, message);
}

// TODO Sends a command with values, with fn_80328B6C or as a buddy message ("<GP> SEND-0x%02x").
s32 fn_80328944(u8 command, s32 profileId, u32 address, u16 port, const u32 *values, s32 count) {
    s32 length = 0;
    const u32 *value;
    s32 numberLength;
    s32 i;
    s32 result;
    OSTime now;

    if (lbl_80640328->_015 == 0 || ((lbl_80640328->_015 == 3 || lbl_80640328->_1AA != 0) && command == 6)) {
        result = fn_80328B6C(command, address, port, values, count);
    } else {
        char text[0x200];

        if (values != NULL && count != 0) {
            length = snprintf(text, sizeof(text), "%u", values[0]);
            value = &values[1];
            for (i = 1; i < count; i++) {
                char number[16];

                numberLength = snprintf(number, sizeof(number), "/%u", *value);
                memcpy(&text[length], number, numberLength);
                length += numberLength;
                value++;
            }
        }
        text[length] = '\0';
        result = sendBuddyMessage(lbl_80640328->_000, profileId, command, text);
        fn_8031CB34(DWC_MATCH_NN, "<GP> SEND-0x%02x -> [--------:-----] [pid=%u]\n", command, profileId);
    }
    if (command == 2 || command == 6 || command == 8 || command == 9) {
        lbl_80640328->_3E0._00 = command;
        lbl_80640328->_3E0._02 = port;
        lbl_80640328->_3E0._04 = address;
        lbl_80640328->_3E0._88 = profileId;
        lbl_80640328->_3E0._8C = count;
        now = OSGetTime();
        lbl_80640328->_3E0._90 = now;
        if (values != NULL && count != 0) {
            memcpy(lbl_80640328->_3E0._08, values, count * sizeof(u32));
        }
    }
    return result;
}

// Reverses the bytes of a value.
static inline u32 swap32(u32 v) {
    u32 w = v >> 8 & 0x00FF00FF | v << 8 & 0xFF00FF00;

    return w >> 16 | w << 16;
}

// Reverses the bytes of a value.
static inline u16 swap16(u16 v) {
    return v >> 8 | v << 8;
}

// TODO Sends a command to an address ("<SB> SEND-0x%02x"); tries up to 5 times while the result is 2.
s32 fn_80328B6C(u8 command, u32 address, u16 port, const void *data, s32 count) {
    Unk80328B6C packet;
    Unk8032708C *control;
    s32 i;
    s32 result;

    if (data != NULL && count != 0) {
        memcpy(packet._14, data, count * 4);
    } else {
        count = 0;
    }
    strcpy(packet._00, "SBCM");
    packet._04 = swap32(SB_COMMAND_VERSION);
    packet._08 = command;
    packet._09 = count * 4;
    packet._0A = swap16(lbl_80640328->_01A);
    packet._0C = lbl_80640328->_01C;
    packet._10 = swap32(lbl_80640328->_210);
    fn_8031CB34(DWC_MATCH_NN, "<SB> SEND-0x%02x -> [%08x:%d] [pid=--------]\n", command, address, port);
    for (i = 0; i < 5; i++) {
        control = lbl_80640328;
        result = fn_8035E6DC(control->_0E4,
                             fn_8034DB4C(address, 0, NULL),
                             port,
                             &packet,
                             offsetof(Unk80328B6C, _14) + packet._09);
        if (result == 0) {
            break;
        }
        if (result != 2) {
            break;
        }
    }
    return result;
}

// TODO Copies the number at an index of the text of fn_80326E3C; returns its length, or -1 when there is none.
s32 fn_80328CAC(char *dst, const char *text, s32 idx) {
    const char *end = strchr(text, '\0');
    const char *next;
    s32 length;
    s32 i;

    for (i = 0; i < idx; i++) {
        next = strchr(text, '/');
        if (next == NULL) {
            return -1;
        }
        text = next + 1;
    }
    next = strchr(text, '/');
    if (next == NULL) {
        next = end;
    }
    if (text == next) {
        return -1;
    }
    length = next - text;
    memcpy(dst, text, length);
    dst[length] = '\0';
    return length;
}

// Gives the result of a call to fn_8032E498 when _015 is 0, and to fn_8032E290 otherwise.
static inline s32 reportResult(s32 result) {
    if (lbl_80640328->_015 == 0) {
        return fn_8032E498(result);
    }
    return fn_8032E290(result);
}

// Sends command 5 to a profile ID, and stops waiting for a reservation.
static inline s32 cancelReservation(s32 profileId) {
    s32 result = fn_80328944(5, profileId, lbl_80640328->_024[0], lbl_80640328->_0A4[0], NULL, 0);

    lbl_80640328->_214 = 0;
    return result;
}

// Tells whether the profile ID of a friend is in _314.
static inline BOOL isInFriendIdxList(s32 profileId) {
    s32 i;

    if (lbl_80640328->_30C == NULL) {
        return FALSE;
    }
    for (i = 0; i < lbl_80640328->_354; i++) {
        s32 friendId = fn_8031FADC(lbl_80640328->_314[i]);

        if (friendId > 0 && friendId == profileId) {
            return TRUE;
        }
    }
    return FALSE;
}

// TODO Decides the answer to the reservation of a profile, which fn_80328D70 sends: 2 accepts it.
u8 fn_8032A7A8(s32 profileId, u32 address, u16 port, u32 type, BOOL arg4) {
    u8 answer;

    switch (lbl_80640328->_015) {
        case 1:
            if (!fn_8033D794(lbl_80640328->_000, profileId)) {
                answer = 0xFF;
                break;
            }
            if (!isInFriendIdxList(profileId)) {
                answer = 3;
                fn_8031CB34(DWC_MATCH_NN, "This friend doesn't exist in friendIdxList.\n");
                break;
            }
        case 0:
            if (type != lbl_80640328->_015 || lbl_80640328->_1AD != 0 || lbl_80640328->_014 == lbl_80640328->_016 ||
                (lbl_80640328->_017 != 0 && lbl_80640328->_020 == lbl_80640328->_210)) {
                answer = 3;
                if (lbl_80640328->_015 == 0 && lbl_80640328->_010->_0B4 == 0 && lbl_80640328->_017 != 0 &&
                    lbl_80640328->_020 == lbl_80640328->_210) {
                    fn_8034E5C0(lbl_80640328->_010);
                }
                break;
            }
            if ((lbl_80640328->_1A4 != 3 && lbl_80640328->_1A4 != 4) ||
                (lbl_80640328->_01C == 0 && lbl_80640328->_01A == 0) || (address == 0 && port == 0)) {
                answer = 4;
                break;
            }
            if (lbl_80640328->_214 != 0) {
                if (profileId == lbl_80640328->_214) {
                    if (arg4 != 0 || (lbl_80640328->_210 < profileId && profileId != lbl_80640328->_218)) {
                        answer = 2;
                        break;
                    }
                    answer = 0xFF;
                    break;
                }
                if (arg4 != 0 || (lbl_80640328->_210 < profileId && lbl_80640328->_218 == 0)) {
                    if (reportResult(cancelReservation(lbl_80640328->_214))) {
                        return 0xFF;
                    }
                    answer = 2;
                    break;
                }
                answer = 3;
                break;
            }
            answer = 2;
            break;
        case 2:
            if (!fn_8033D794(lbl_80640328->_000, profileId)) {
                answer = 0xFF;
                break;
            }
            if (type != 3 || lbl_80640328->_014 == lbl_80640328->_016) {
                answer = 3;
                break;
            }
            if (lbl_8064032C._0 == 1 && lbl_8064032C._1 == 1) {
                answer = 19;
                break;
            }
            if (lbl_80640328->_1A4 != 10 || (lbl_80640328->_01C == 0 && lbl_80640328->_01A == 0) ||
                (address == 0 && port == 0)) {
                answer = 4;
                break;
            }
            answer = 2;
            break;
    }
    // The switch gives answer no value when _015 is above 2, as in the game.
    return answer;
}

// Forgets the polls of the option of fn_8032488C.
static inline void resetOption() {
    if (lbl_80640324 != NULL && lbl_80640324->_00 != 0) {
        lbl_80640324->_08 = 0;
        lbl_80640324->_0C = 0;
        lbl_80640324->_02 = 0;
        lbl_80640324->_18 = OSGetTime();
    }
}

// Returns the index of an aid in _2E0, or _014 + 1 when no client has it.
static inline s32 findAidIndex(u8 aid) {
    s32 i;

    for (i = 0; i <= lbl_80640328->_014; i++) {
        if (aid == lbl_80640328->_2E0[i]) {
            break;
        }
    }
    return i;
}

// The profile ID becomes the client after the last one, with the first free aid. Command 7 sends both to the others.
// TODO Stores a profile ID with its address as a client.
s32 fn_8032AAFC(s32 profileId, u32 address, u16 port) {
    u32 data[2];
    s32 result;
    u8 aid;
    s32 i;

    if (lbl_80640328->_017 != 0 && profileId == lbl_80640328->_020) {
        return 0;
    }
    lbl_80640328->_017 = 1;
    lbl_80640328->_020 = profileId;
    lbl_80640328->_1C0 = 0;
    lbl_80640328->_1D0 = 0;
    fn_8034E5C0(lbl_80640328->_010);
    lbl_80640328->_214 = 0;
    lbl_80640328->_0F8[lbl_80640328->_014 + 1] = profileId;
    lbl_80640328->_024[lbl_80640328->_014 + 1] = address;
    lbl_80640328->_0A4[lbl_80640328->_014 + 1] = port;
    lbl_80640328->_1BC = address;
    lbl_80640328->_1B8 = port;
    for (aid = 0; aid < 32; aid++) {
        if (findAidIndex(aid) > lbl_80640328->_014) {
            break;
        }
    }
    lbl_80640328->_2E0[lbl_80640328->_014 + 1] = aid;
    data[0] = swap32(profileId);
    data[1] = swap32(lbl_80640328->_2E0[lbl_80640328->_014 + 1]);
    for (i = 1; i <= lbl_80640328->_014; i++) {
        result = fn_80328944(7, lbl_80640328->_0F8[i], lbl_80640328->_024[i], lbl_80640328->_0A4[i], data, 2);
        if (result != 0) {
            return result;
        }
    }
    resetOption();
    return 0;
}

// TODO Sends the reservation, command 1 or 11, to a profile ("Delay ResvCommand" when it has to wait).
s32 fn_8032AE08(s32 profileId, s32 arg1) {
    u32 data[3];
    s32 count;
    u8 command;
    OSTime now;

    if (arg1 != 0 || (lbl_80640328->_01C == 0 && lbl_80640328->_01A == 0)) {
        lbl_80640328->_1C0 = 1;
        now = OSGetTime();
        lbl_80640328->_1C8 = now;
        lbl_80640328->_0F8[0] = profileId;
        if (arg1 == 0) {
            fn_8031CB34(DWC_DEBUG, "Delay ResvCommand - qr2IP & qr2Port = 0.\n");
        }
        return 0;
    }
    if (lbl_80640328->_015 == 0) {
        Unk8035D660 *server = fn_8035E8B0(lbl_80640328->_0E4, 0);

        getControl()->_0F8[0] = fn_8035D660(server, "dwc_pid", 0);
        getControl()->_024[0] = fn_8035D824(server);
        getControl()->_0A4[0] = fn_8035D82C(server);
        count = 1;
        lbl_80640328->_214 = lbl_80640328->_0F8[0];
    } else {
        if (lbl_80640328->_015 == 1) {
            lbl_80640328->_0F8[0] = profileId;
        }
        count = 3;
        lbl_80640328->_214 = profileId;
        data[1] = lbl_80640328->_01C;
        data[2] = swap32(lbl_80640328->_01A);
    }
    lbl_80640328->_1D0 = 6000;
    now = OSGetTime();
    lbl_80640328->_1D8 = now;
    lbl_80640328->_1C0 = 0;
    command = lbl_80640328->_218 != 0 ? 11 : 1;
    data[0] = swap32(lbl_80640328->_015);
    return fn_80328944(command, profileId, lbl_80640328->_024[0], lbl_80640328->_0A4[0], data, count);
}

// TODO Looks for the next friend in _314 whose status has the values of this matching and gives it to fn_8032AE08.
s32 fn_8032AFF4(s32 arg0, s32 arg1, s32 arg2) {
    BOOL isFirst;
    s32 lastIdx;
    s32 profileId;
    BOOL isNext;
    s32 i;
    Unk8033D5AC status;
    char version[12];
    char fme[4];
    s32 buddyIdx;
    char mdf[4];
    OSTime now;

    if (arg1 != 0) {
        lastIdx = lbl_80640328->_1A9;
    } else {
        lastIdx = lbl_80640328->_1A9 < lbl_80640328->_354 - 1 ? lbl_80640328->_1A9 + 1 : 0;
    }
    isFirst = arg1 == 0;
    isNext = FALSE;
    while (TRUE) {
        s32 foundResult;
        s32 statusResult;
        s32 versionLength;
        s32 fmeLength;
        s32 mdfLength;

        if (isFirst || isNext) {
            lbl_80640328->_1A9++;
            if (lbl_80640328->_1A9 >= lbl_80640328->_354) {
                lbl_80640328->_1A9 = 0;
            }
        }
        if (isNext && lastIdx == lbl_80640328->_1A9) {
            lbl_80640328->_1D0 = 3000;
            now = OSGetTime();
            lbl_80640328->_1D8 = now;
            lbl_80640328->_1C0 = 0;
            return 0;
        }
        isNext = TRUE;
        profileId = fn_803336FC(fn_803211B4(), &lbl_80640328->_30C[lbl_80640328->_314[lbl_80640328->_1A9]]);
        if (profileId == 0 || profileId == -1) {
            continue;
        }
        if (!fn_803331E8(&lbl_80640328->_30C[lbl_80640328->_314[lbl_80640328->_1A9]])) {
            continue;
        }
        for (i = 1; i <= lbl_80640328->_00D; i++) {
            if (profileId == lbl_80640328->_0F8[i]) {
                break;
            }
        }
        if (i <= lbl_80640328->_00D) {
            continue;
        }
        foundResult = fn_8033D6FC(lbl_80640328->_000, profileId, &buddyIdx);
        statusResult = fn_8033D5AC(lbl_80640328->_000, buddyIdx, &status);
        if ((foundResult | statusResult) != 0) {
            continue;
        }
        if (status._004 != 4) {
            continue;
        }
        versionLength = fn_8031EED4("VER", version, status._008, '/');
        fmeLength = fn_8031EED4("FME", fme, status._008, '/');
        mdfLength = fn_8031EED4("MDF", mdf, status._008, '/');
        if (versionLength <= 0 || fmeLength <= 0 || mdfLength <= 0) {
            continue;
        }
        if (strtoul(version, NULL, 10) != SB_COMMAND_VERSION) {
            continue;
        }
        if (strtoul(fme, NULL, 10) != getControl()->_016) {
            continue;
        }
        break;
    }
    if (profileId == arg2) {
        arg0 = 1;
    }
    return fn_8032AE08(profileId, arg0);
}

// Closes the matching after a cancel and calls the callback of the matching.
static inline void finishCancel() {
    if (fn_8032E290(fn_8031FC50(1, "", NULL))) {
        return;
    }
    closeMatching();
    getControl()->_478(0,
                       1,
                       getControl()->_21C == 0 ? TRUE : FALSE,
                       getControl()->_21C != 0 ? TRUE : getControl()->_015 == 2,
                       fn_8031FB48(getControl()->_21C),
                       getControl()->_47C);
    lbl_80640328->_1AD = 0;
}

// Sends command 12 to the profile ID of _020, unless it is the own one.
static inline s32 cancelNextProfile() {
    u32 data = 0;
    s32 result = 0;

    if (lbl_80640328->_017 != 0 && lbl_80640328->_020 != 0 && lbl_80640328->_020 != lbl_80640328->_210) {
        s32 idx = lbl_80640328->_00D + 1;

        result = fn_80328944(12, lbl_80640328->_020, lbl_80640328->_024[idx], lbl_80640328->_0A4[idx], &data, 1);
        lbl_80640328->_017 = 0;
        lbl_80640328->_020 = 0;
    }
    return result;
}

// TODO Cancels the matching, from the message it prints.
void fn_8032C540() {
    fn_8031CB34(DWC_DEBUG,
                "CANCEL! state %d, numHost nn=%d gt2=%d.\n",
                lbl_80640328->_1A4,
                lbl_80640328->_014,
                lbl_80640328->_00D);
    lbl_80640328->_21C = 0;
    if (lbl_80640328->_1A4 == 2) {
        finishCancel();
        return;
    }
    lbl_80640328->_1AD = 1;
    if (lbl_80640328->_015 == 3) {
        lbl_80640328->_1AD = 1;
        if (lbl_80640328->_00D != 0) {
            fn_80349D70(*lbl_80640328->_004);
        } else if (reportResult(cancelReservation(lbl_80640328->_0F8[0]))) {
            return;
        }
        finishCancel();
        return;
    }
    if (lbl_80640328->_1A4 == 4 || lbl_80640328->_1A4 == 5 || lbl_80640328->_1A4 == 6 || lbl_80640328->_1A4 == 7 ||
        lbl_80640328->_1A4 == 11 || lbl_80640328->_1A4 == 12) {
        if (lbl_80640328->_214 != 0 && reportResult(cancelReservation(lbl_80640328->_0F8[0]))) {
            return;
        }
        if (reportResult(cancelNextProfile())) {
            return;
        }
    }
    if (lbl_80640328->_198._8 != 0) {
        fn_8035B548(lbl_80640328->_198._8);
        lbl_80640328->_198._8 = 0;
    }
    if (lbl_80640328->_00D != 0) {
        lbl_80640328->_1AD = 1;
        fn_80349D70(*lbl_80640328->_004);
    }
    finishCancel();
}

// TODO DWCi_RestartFromCancel, from the message it prints; level 0 closes the matching.
void fn_8032CB70(s32 level) {
    if (level == 0) {
        finishCancel();
        return;
    }
    fn_80327F64(level);
    if (lbl_80640328->_015 == 2 || lbl_80640328->_015 == 3) {
        getControl()->_478(0,
                           1,
                           getControl()->_21C == 0 ? TRUE : FALSE,
                           0,
                           fn_8031FB48(getControl()->_21C),
                           getControl()->_47C);
    } else if (lbl_80640328->_015 == 0) {
        if (level == 1 && fn_8032E498(fn_80328240(0))) {
            return;
        }
    } else if (lbl_80640328->_015 == 1) {
        if (level == 1) {
            fn_8032AFF4(0, 0, 0);
        }
    } else {
        fn_8031CB34(DWC_ERROR, "ERROR - DWCi_RestartFromCancel : matchType %d, level %d\n", lbl_80640328->_015, level);
    }
}

// TODO Goes back to state 3 or 4 of _1A4 and calls the function for it.
s32 fn_8032CDC0() {
    s32 result;

    lbl_80640328->_017 = 0;
    lbl_80640328->_020 = 0;
    lbl_80640328->_1AC = 0;
    if (lbl_80640328->_218 != 0) {
        if (lbl_80640328->_015 == 0) {
            lbl_80640328->_1A4 = 3;
            result = fn_80328240(0);
            if (fn_8032E498(result)) {
                return result;
            }
        } else if (lbl_80640328->_015 == 1) {
            lbl_80640328->_1A4 = 4;
            result = fn_8032AE08(lbl_80640328->_218, 0);
            if (reportResult(result)) {
                return result;
            }
        }
    } else {
        fn_8032CB70(1);
    }
    return 0;
}

// Returns the aid of a profile ID, or 0xFF when there is none.
static inline u8 findAid(s32 profileId) {
    s32 i;

    for (i = 1; i <= lbl_80640328->_00D; i++) {
        if (profileId == lbl_80640328->_0F8[i]) {
            return lbl_80640328->_2E0[i];
        }
    }
    return 0xFF;
}

// TODO Sends command 16, with the profile IDs that a bitmap of aids leaves out, to the ones it holds.
s32 fn_8032CEA4(u32 aidMask) {
    u32 others[32];
    s32 selected[32];
    s32 i;
    s32 result;
    s32 otherCount = 0;
    s32 selectedCount = 0;

    for (i = 1; i <= lbl_80640328->_00D; i++) {
        if (aidMask & 1 << lbl_80640328->_2E0[i]) {
            selected[selectedCount] = lbl_80640328->_0F8[i];
            selectedCount++;
        } else {
            others[otherCount] = swap32(lbl_80640328->_0F8[i]);
            otherCount++;
        }
    }
    for (i = 0; i < selectedCount; i++) {
        result = fn_80328944(16, selected[i], 0, 0, others, otherCount);
        if (lbl_80640328->_015 == 0) {
            result = fn_8032E498(result);
        } else {
            result = fn_8032E290(result);
        }
        if (result) {
            return 0;
        }
    }
    lbl_80640328->_1AC = 2;
    for (i = 0; i < otherCount; i++) {
        u8 aid = findAid(others[i]);

        if (aid != 0xFF) {
            fn_80322A70(aid);
        }
    }
    lbl_80640328->_1AC = 0;
    return 1;
}

// TODO Sends a SYN packet to an aid, from the message it prints.
void fn_8032D05C(u8 aid, u16 type) {
    u8 data[4];
    u8 i;

    fn_8031CB34(DWC_MATCH_GT2, "Sent SYN %d packet to aid %d.\n", type - 2, aid);
    switch (type) {
        case 2:
            data[0] = aid == lbl_80640328->_2E0[lbl_80640328->_00D];
            for (i = 1; i <= lbl_80640328->_00D; i++) {
                if (aid == lbl_80640328->_2E0[i]) {
                    data[1] = i;
                    data[2] = aid;
                    break;
                }
            }
            break;
        case 3:
            data[0] = lbl_80640328->_1B4;
            data[1] = lbl_80640328->_1B4 >> 8 & 0xFF;
            break;
    }
    fn_80330B0C(type, aid, data, sizeof(data));
    lbl_80640328->_1F0 = OSGetTime();
}

// Sends a CANCEL SYN command, from the message it prints.
static inline BOOL sendCancelSyn(s32 type, s32 profileId) {
    u32 data;
    s32 result;

    fn_8031CB34(DWC_MATCH_GT2, "Sent CANCEL SYN %d command to %u.\n", type, profileId);
    if (type == 0) {
        data = swap32(lbl_80640328->_21C);
        result = fn_80328944(13, profileId, 0, 0, &data, 1);
    } else if (type == 1) {
        result = fn_80328944(14, profileId, 0, 0, &data, 0);
    } else {
        result = fn_80328944(15, profileId, 0, 0, &data, 0);
    }
    if (reportResult(result)) {
        return FALSE;
    }
    lbl_80640328->_1F8 = OSGetTime();
    return TRUE;
}

// TODO Follows the time limits of the CANCEL SYN commands, from the messages it prints.
s32 fn_8032D888() {
    u64 elapsed;
    s32 i;

    if (lbl_80640328->_1A4 == 8 || lbl_80640328->_1A4 == 14 || lbl_80640328->_1A4 == 15) {
        elapsed = OSTicksToMilliseconds(OSGetTime() - getControl()->_1F8);
    } else {
        return TRUE;
    }
    switch (lbl_80640328->_1A4) {
        case 8:
            if (elapsed > 6000 && !sendCancelSyn(1, lbl_80640328->_0F8[0])) {
                return FALSE;
            }
            break;
        case 14:
            if (elapsed > 6000) {
                lbl_80640328->_1B0++;
                if (lbl_80640328->_1B0 > 5) {
                    fn_8031CB34(DWC_MATCH_NN, "Timeout: wait cancel SYN-ACK (aidbitmap 0x%x).\n", lbl_80640328->_1E4);
                    if (!fn_8032CEA4(lbl_80640328->_1E4)) {
                        return FALSE;
                    }
                    if (lbl_80640328->_00D != 0) {
                        lbl_80640328->_1B0 = 0;
                        lbl_80640328->_1F8 = OSGetTime();
                    } else {
                        fn_8032CB70(2);
                    }
                } else {
                    for (i = 1; i <= lbl_80640328->_00D; i++) {
                        if (!(lbl_80640328->_1E4 & 1 << lbl_80640328->_2E0[i]) &&
                            !sendCancelSyn(0, lbl_80640328->_0F8[i])) {
                            return FALSE;
                        }
                    }
                }
            }
            break;
        case 15:
            if (elapsed > lbl_80640328->_1B6) {
                fn_8032CB70(2);
            }
            break;
    }
    return TRUE;
}

#define EVAL_LIMIT 0x7FFFFF

// Sets the key "dwc_eval" of a server from the callback _488, or deletes it when the value is not above 0.
static inline void evaluateServer(Unk8035D660 *server, s32 *idx, BOOL *isDeleted) {
    if (lbl_80640328->_488 != NULL) {
        s32 value = lbl_80640328->_488(*idx, lbl_80640328->_48C);

        if (value > 0) {
            if (value > EVAL_LIMIT) {
                value = EVAL_LIMIT;
            }
            fn_8035D594(server, "dwc_eval", value << 8 | fn_8031F02C(0x100));
        } else {
            fn_8035E7B4(lbl_80640328->_0E4, server);
            fn_8031CB34(DWC_SB_UPDATE, "Deleted server [%d] (eval point is %d).\n", *idx, value);
            *isDeleted = TRUE;
            (*idx)--;
        }
    } else {
        fn_8035D594(server, "dwc_eval", fn_8031F02C(0x80));
    }
}

// TODO Sets the key "dwc_eval" of each server from the callback _488; returns FALSE when no server stays.
BOOL fn_8032F848(BOOL isSorted) {
    BOOL isDeleted = FALSE;
    s32 i;
    Unk8035D660 *server;

    for (i = 0; i < fn_8035E8B8(lbl_80640328->_0E4); i++) {
        server = fn_8035E8B0(lbl_80640328->_0E4, i);
        if (lbl_80640328->_015 == 0) {
            s32 profileId = fn_8035D660(server, "dwc_pid", 0);
            BOOL isKnown = FALSE;
            s32 j;

            for (j = 1; j <= lbl_80640328->_00D; j++) {
                if (profileId == lbl_80640328->_0F8[j]) {
                    fn_8035E7B4(lbl_80640328->_0E4, server);
                    isKnown = TRUE;
                    i--;
                    break;
                }
            }
            if (isKnown) {
                continue;
            }
        }
        evaluateServer(server, &i, &isDeleted);
    }
    if (isSorted && fn_8035E8B8(lbl_80640328->_0E4) != 0) {
        fn_8035E8C0(lbl_80640328->_0E4, FALSE, "dwc_eval", UNK_8035ED94_INTEGER);
    }
    if (isDeleted && fn_8035E8B8(lbl_80640328->_0E4) == 0) {
        return FALSE;
    }
    return TRUE;
}

#define SERVER_LIMIT 6

// TODO Draws a server by its place in the list and puts it first ("Server[%d] is selected").
void fn_8032FA30() {
    static const s32 weights[SERVER_LIMIT] = {3, 3, 2, 2, 1, 1};
    s32 thresholds[SERVER_LIMIT];
    u32 number;
    s32 highestValue = 0;
    s32 weightSum = 0;
    s32 i;

    if (fn_8035E8B8(lbl_80640328->_0E4) <= 1) {
        return;
    }
    for (i = 0; i < fn_8035E8B8(lbl_80640328->_0E4); i++) {
        s32 value = fn_8035D660(fn_8035E8B0(lbl_80640328->_0E4, i), "dwc_eval", -1);

        if (value > highestValue) {
            highestValue = value;
        }
        weightSum += weights[i];
    }
    number = fn_8031F02C(100);
    for (i = 0; i < fn_8035E8B8(lbl_80640328->_0E4); i++) {
        if (i == fn_8035E8B8(lbl_80640328->_0E4) - 1) {
            thresholds[i] = 100;
            break;
        }
        thresholds[i] = weights[i] * 100 / weightSum + (i > 0 ? thresholds[i - 1] : 0);
        if (number < thresholds[i]) {
            break;
        }
    }
    fn_8031CB34(DWC_MATCH_NN, "Server[%d] is selected (%d/100: rand %d)\n", i, thresholds[i], number);
    if (highestValue < 0x7FFFFFFF) {
        highestValue++;
    }
    fn_8035D594(fn_8035E8B0(lbl_80640328->_0E4, i), "dwc_eval", highestValue);
    fn_8035E8C0(lbl_80640328->_0E4, FALSE, "dwc_eval", UNK_8035ED94_INTEGER);
}

// TODO QR2 callback for the value of a server key ("Received ServerKeyReq").
void fn_8032FBE8(s32 keyId, Unk8034E714 *arg1, void *) {
    switch (keyId) {
        case 8:
            fn_8034E714(arg1, lbl_80640328->_014);
            fn_8031CB34(DWC_QR2_REQ, "QR2, Received ServerKeyReq : keyID %d - %d\n", keyId, lbl_80640328->_014);
            break;
        case 10:
            fn_8034E714(arg1, lbl_80640328->_016);
            fn_8031CB34(DWC_QR2_REQ, "QR2, Received ServerKeyReq : keyID %d - %d\n", keyId, lbl_80640328->_016);
            break;
        case 50:
            fn_8034E714(arg1, lbl_80640328->_210);
            fn_8031CB34(DWC_QR2_REQ, "QR2, Received ServerKeyReq : keyID %d - %d\n", keyId, lbl_80640328->_210);
            break;
        case 51:
            fn_8034E714(arg1, lbl_80640328->_015);
            fn_8031CB34(DWC_QR2_REQ, "QR2, Received ServerKeyReq : keyID %d - %d\n", keyId, lbl_80640328->_015);
            break;
        case 52:
            fn_8034E714(arg1, lbl_80640328->_020);
            fn_8031CB34(DWC_QR2_REQ, "QR2, Received ServerKeyReq : keyID %d - %d\n", keyId, lbl_80640328->_020);
            break;
        case 53:
            fn_8034E714(arg1, SB_COMMAND_VERSION);
            fn_8031CB34(DWC_QR2_REQ, "QR2, Received ServerKeyReq : keyID %d - %d\n", keyId, SB_COMMAND_VERSION);
            break;
        case 54:
            fn_8034E714(arg1, 1);
            fn_8031CB34(DWC_QR2_REQ, "QR2, Received ServerKeyReq : keyID %d - %d\n", keyId, 1);
            break;
        default:
            keyId -= 100;
            if (keyId >= 0 && keyId < KEY_COUNT && lbl_8060FD88[keyId]._0 != 0) {
                if (lbl_8060FD88[keyId]._1 != 0) {
                    fn_8034E7B4(arg1, static_cast<const char *>(lbl_8060FD88[keyId]._8));
                } else {
                    fn_8034E714(arg1, *static_cast<const s32 *>(lbl_8060FD88[keyId]._8));
                }
            }
            break;
    }
}

// TODO QR2 callback that fn_80324B90 sets.
void fn_8032FE1C(s32, s32, Unk8034E714 *, void *) {}

// TODO QR2 callback that fn_80324B90 sets.
void fn_8032FE20(s32, s32, Unk8034E714 *, void *) {}

// TODO QR2 callback for the list of the keys ("Received KeyListReq").
void fn_8032FE24(Unk8034EEB4Type keyType, Unk8034E6D4 *keys, void *) {
    s32 i;

    switch (keyType) {
        case UNK_8034EEB4_SERVER:
            fn_8034E6D4(keys, 8);
            fn_8034E6D4(keys, 10);
            fn_8034E6D4(keys, 50);
            fn_8034E6D4(keys, 51);
            fn_8034E6D4(keys, 52);
            fn_8034E6D4(keys, 53);
            fn_8034E6D4(keys, 54);
            for (i = 0; i < KEY_COUNT; i++) {
                if (lbl_8060FD88[i]._0 != 0) {
                    fn_8034E6D4(keys, lbl_8060FD88[i]._0);
                }
            }
            break;
        case UNK_8034EEB4_INDEXED_1: break;
        case UNK_8034EEB4_INDEXED_2: break;
    }
    fn_8031CB34(DWC_QR2_REQ, "QR2, Received KeyListReq : keytype %d\n", keyType);
}

// TODO QR2 callback that fn_80324B90 sets.
s32 fn_8032FF14(Unk8034EEB4Type, void *) {
    return 0;
}

// TODO QR2 error callback, from the message it prints.
void fn_8032FF1C(s32 error, const char *message, void *) {
    fn_8031CB34(DWC_ERROR, "QR2 Failed query addition to master server %d\n", error);
    fn_8031CB34(DWC_ERROR, "%s\n", message);
    fn_8032E6C4(error);
}

// TODO QR2 callback; keeps the address and port that it prints.
void fn_8032FF84(u32 address, u16 port, void *) {
    fn_8031CB34(DWC_MATCH_NN, "Got my query IP %08x & port %d.\n", address, port);
    lbl_80640328->_01C = address;
    lbl_80640328->_01A = port;
}

// TODO QR2 callback for an NN request with its cookie ("Got NN request").
void fn_8032FFE4(s32 cookie, void *) {
    fn_8031CB34(DWC_MATCH_NN, "Got NN request, cookie = %x.\n", cookie);
    if (lbl_80640328->_1A4 == 1) {
        lbl_80640328->_1A4 = 6;
    } else if (lbl_80640328->_1A4 != 6 && lbl_80640328->_1A4 != 11) {
        fn_8031CB34(DWC_MATCH_NN, "But already canceled reservation.\n");
        return;
    }
    if (cookie == lbl_80640328->_184) {
        lbl_80640328->_180++;
    } else {
        lbl_80640328->_180 = 0;
        lbl_80640328->_184 = cookie;
    }
    lbl_80640328->_188 = 0;
    if (fn_8032E940(fn_8032854C(1, cookie, 0)) == 0) {
        lbl_80640328->_3E0._00 = 0xFF;
    }
}

// TODO Prints the state of the NN ("NN, Got state update").
void fn_80330288(s32 state) {
    fn_8031CB34(DWC_MATCH_NN, "NN, Got state update: %d\n", state);
}

// TODO Sends data to an aid ("SendUnreliable" in its message).
s32 fn_80330D88(u8 aid, void *data, s32 size) {
    if (fn_8031C56C()) {
        return FALSE;
    }
    if (!fn_80322DC8(aid)) {
        fn_8031CB34(DWC_WARN, "aid %d is now unavailable.\n", aid);
        return FALSE;
    }
    if (size > lbl_80640330->_710) {
        fn_8031CB34(DWC_SEND, "+++ SendUnreliable size is too large ( %d > %d )\n", size, lbl_80640330->_710);
        return FALSE;
    }
    fn_80349C3C(fn_80322F88(aid), data, size, 0);
    if (lbl_80640330->_700 != NULL) {
        lbl_80640330->_700(size, aid);
    }
    return TRUE;
}

// fn_80331798 reads the state from the aid again before the calls of its message, and compares it as signed.
static inline s32 getRecvState(u8 aid) {
    return lbl_80640330->_000[aid]._1D;
}

// TODO Sets the receive buffer of an aid.
s32 fn_80330E7C(u8 aid, void *buffer, u32 size) {
    Unk80330E7C *connection = &lbl_80640330->_000[aid];

    if (getRecvState(aid) == 2) {
        fn_8031CB34(DWC_RECV, "+++ Cannot set recv buffer\n");
        return FALSE;
    }
    connection->_04 = static_cast<u8 *>(buffer);
    connection->_08 = size;
    connection->_1D = 1;
    connection->_10 = 0;
    connection->_18 = 0;
    return TRUE;
}

// TODO DWC_Ping, from the message it prints.
BOOL fn_80330EEC(u8 aid) {
    Unk80349DB8 *connection;

    if (fn_8031C56C()) {
        return FALSE;
    }
    connection = fn_80322F88(aid);
    if (aid == fn_80322BF8() || connection == NULL || fn_80349D84(connection) != 1) {
        fn_8031CB34(DWC_SEND, "DWC_Ping:not connected yet:%d\n", aid);
        return FALSE;
    }
    fn_80349D38(connection);
    return TRUE;
}

// TODO Sets the callback of the data sent.
s32 fn_80330F94(Unk80330F94Callback callback) {
    if (lbl_80640330 == NULL) {
        return FALSE;
    }
    lbl_80640330->_700 = callback;
    return TRUE;
}

// TODO Sets the callback of the data received.
s32 fn_80330FB4(Unk80330FB4Callback callback) {
    if (lbl_80640330 == NULL) {
        return FALSE;
    }
    lbl_80640330->_704 = callback;
    return TRUE;
}

// TODO Sets the callback of fn_80330EEC.
s32 fn_80330FD4(Unk80330FD4Callback callback) {
    if (lbl_80640330 == NULL) {
        return FALSE;
    }
    lbl_80640330->_70C = callback;
    return TRUE;
}

// TODO Sets up lbl_80640330, the state of the transport.
void fn_80330FF4(Unk80330FF4 *control) {
    lbl_80640330 = control;
    memset(control, 0, sizeof(Unk80330FF4));
    lbl_80640330->_710 = 1465;
}

// TODO Received callback of the transport: gives the data to the callback of fn_80330FB4 ("Recv data size").
void fn_8033102C(Unk80349DB8 *connection, void *message, s32 size, s32 arg3) {
    u8 aid;
    Unk80330E7C *transfer;

    if (lbl_80640330 == NULL) {
        return;
    }
    if (message == NULL || size == 0) {
        fn_8031CB34(DWC_WARN, "Recv NULL message %x, size = %d\n", message, size);
        return;
    }
    if (arg3 != 0) {
        fn_8033145C(connection, message, size);
        return;
    }
    aid = fn_80323024(connection);
    transfer = &lbl_80640330->_000[aid];
    if (transfer->_04 != NULL && transfer->_08 >= size) {
        memcpy(transfer->_04, message, size);
    } else {
        fn_8031CB34(DWC_RECV, "Recv data size is too large (%d > %d)\n", size, transfer->_08);
        return;
    }
    if (lbl_80640330->_704 != NULL) {
        lbl_80640330->_704(aid, transfer->_04, size);
    }
    if (lbl_80640330->_708 != NULL && transfer->_30 != 0) {
        transfer->_28 = OSGetTime();
    }
}

// TODO Gives the latency of a ping to the callback of fn_80330FD4.
void fn_80331168(Unk80349DB8 *connection, s32 latency) {
    if (lbl_80640330->_70C != NULL) {
        lbl_80640330->_70C(latency, fn_80323024(connection));
    }
}

// The value is compared as signed, as the one of getRecvState is.
static inline s32 getSendState(u8 aid) {
    return lbl_80640330->_000[aid]._1C;
}

// Free space for an aid without a margin of 519 bytes, or 0.
static inline s32 getFreeSpace(u8 aid) {
    s32 size = fn_80349DD8(fn_80322F88(aid)) - 519;

    return size > 0 ? size : 0;
}

// Sends data to the connection of an aid.
static inline void sendData(u8 aid, const void *data, s32 size) {
    Unk80349DB8 *connection = fn_80322F88(aid);

    fn_80349C3C(connection, data, size, TRUE);
}

// Sends the next part of the data of an aid, and calls the callback of fn_80330F94 once all of it is sent.
static inline void sendNextPart(u8 aid) {
    Unk80330E7C *transfer = &lbl_80640330->_000[aid];
    s32 size;
    s32 freeSpace;
    s32 total;

    if (getSendState(aid) != 1) {
        return;
    }
    size = transfer->_14 - transfer->_0C;
    if (size > lbl_80640330->_710) {
        size = lbl_80640330->_710;
    }
    freeSpace = getFreeSpace(aid);
    if (freeSpace < size) {
        fn_8031CB34(DWC_SEND, "DWCi_TransportProcess:freeSpace < sendSize:aid:%d, %d < %d\n", aid, freeSpace, size);
        return;
    }
    sendData(aid, transfer->_00 + transfer->_0C, size);
    transfer->_0C += size;
    total = transfer->_14;
    if (transfer->_0C == total) {
        transfer->_1C = 0;
        transfer->_00 = NULL;
        transfer->_0C = 0;
        transfer->_14 = 0;
        if (lbl_80640330->_700 != NULL) {
            lbl_80640330->_700(total, aid);
        }
    }
}

// TODO DWCi_TransportProcess, from the messages it prints: reports the aids that time out and sends the waiting data.
void fn_803311C0() {
    Unk80330E7C *transfer;
    s32 i;
    u8 aid;
    s32 count;
    u8 *aidList;

    if (lbl_80640330 == NULL) {
        return;
    }
    count = fn_80322C14(&aidList);
    for (i = 0; i < count; i++) {
        aid = aidList[i];
        if (fn_80322DC8(aid)) {
            transfer = &lbl_80640330->_000[aid];
            if (lbl_80640330->_708 != NULL && transfer->_30 != 0) {
                OSTime now = OSGetTime();
                u32 elapsed = OSTicksToMilliseconds(now - transfer->_28);

                if (elapsed > transfer->_30) {
                    fn_8031CB34(DWC_RECV,
                                "DWCi_TransportProcess:timeout aid=%d,time=%d[ms],timeout time=%d[ms]\n",
                                aid,
                                elapsed,
                                transfer->_30);
                    lbl_80640330->_708(aid);
                    transfer->_28 = now;
                }
            }
        }
        if (aid != fn_80322BF8()) {
            sendNextPart(aid);
        }
    }
}

// TODO Clears the transfers of an aid; the receive buffer stays.
void fn_803313D4(s32 aid) {
    if (lbl_80640330 == NULL) {
        return;
    }
    lbl_80640330->_000[aid]._0C = 0;
    lbl_80640330->_000[aid]._10 = 0;
    lbl_80640330->_000[aid]._14 = 0;
    lbl_80640330->_000[aid]._18 = 0;
    lbl_80640330->_000[aid]._1C = 0;
    if (lbl_80640330->_000[aid]._1D != 0) {
        lbl_80640330->_000[aid]._1D = 1;
    }
    lbl_80640330->_000[aid]._22 = 0;
}

// TODO Drops the state of the transport; fn_80321E84 calls it.
void fn_80331450(void) {
    lbl_80640330 = NULL;
}

// Reads a value whose bytes are reversed.
static inline u32 readSwapped32(const u32 *value) {
    return swap32(*value);
}

// Reads a value whose bytes are reversed.
static inline u16 readSwapped16(const u16 *value) {
    return *value >> 8 | *value << 8;
}

// Returns the type in a header, or 0 for data without the mark.
static inline u16 getType(const void *data) {
    Unk80331618 header;

    memcpy(&header, data, sizeof(header));
    if (memcmp(header._6, "DT", sizeof(header._6)) == 0) {
        return swap16(header._4);
    }
    return 0;
}

// Copies a header and puts its numbers in the order of the console.
static inline void readHeader(Unk80331618 *header, const void *data) {
    memcpy(header, data, sizeof(*header));
    header->_0 = readSwapped32(&header->_0);
    header->_4 = readSwapped16(&header->_4);
}

// TODO Reads the header of a message and sets the state of its aid.
void fn_80331618(u8 aid, const void *data, s32 size) {
    Unk80330E7C *transfer = &lbl_80640330->_000[aid];
    Unk80331618 header;
    u16 type;

    transfer->_1E = transfer->_1D;
    type = getType(data);
    switch (type) {
        case 1:
            if (size != sizeof(header)) {
                fn_8031CB34(DWC_RECV, "+++ Invalid header from aid %d\n", aid);
                return;
            }
            readHeader(&header, data);
            transfer->_18 = header._0;
            transfer->_10 = 0;
            if (transfer->_04 != NULL && transfer->_08 >= transfer->_18) {
                transfer->_1D = 2;
            } else {
                transfer->_1D = 4;
            }
            break;
        case 2:
        case 3:
        case 4:
            fn_8031CB34(DWC_RECV, "Received system header.\n");
            transfer->_1D = 3;
            break;
        default: fn_8031CB34(DWC_RECV, "+++ Invalid header from aid %d\n", aid); break;
    }
    transfer->_22 = type;
}

// TODO Adds received data to the buffer of an aid; calls the callback of fn_80330FB4 once all of it is there.
void fn_80331798(u8 aid, const void *data, s32 size) {
    Unk80330E7C *connection = &lbl_80640330->_000[aid];
    s32 total;

    if (getRecvState(aid) == 2) {
        if (connection->_10 + size > connection->_08) {
            fn_8031CB34(DWC_ERROR, "Recv buffer over flow.\n");
            fn_8031C580(6, -97620);
            return;
        }
        memcpy(connection->_04 + connection->_10, data, size);
    }
    connection->_10 += size;
    fn_8031CB34(DWC_RECV,
                "aid = %d size = %d/%d state = %d incoming buffer = %d\n",
                aid,
                connection->_10,
                connection->_18,
                getRecvState(aid),
                fn_80349DC8(fn_80322F88(aid)));
    total = connection->_18;
    if (connection->_10 == total) {
        connection->_1D = 1;
        connection->_10 = 0;
        connection->_18 = 0;
        if (lbl_80640330->_704 != NULL) {
            lbl_80640330->_704(aid, connection->_04, total);
        }
    }
    if (lbl_80640330->_708 != NULL && connection->_30 != 0) {
        connection->_28 = OSGetTime();
    }
}

#define BLOCK_SIZE 0x40

#define LENGTH_OFFSET 0x38 // of the length in the last block

// Size left when the end of the data takes one padded block, which is then the first one.
#define SINGLE_BLOCK_LEFT (BLOCK_SIZE - 1)

#define ROTATE_LEFT(value, count) (((value) << (count)) | ((value) >> (32 - (count))))

#define CHOOSE(x, y, z) (((x) & (y)) | (~(x) & (z)))

#define PARITY(x, y, z) ((x) ^ (y) ^ (z))

#define MAJORITY(x, y, z) (((x) & (y)) | ((x) & (z)) | ((y) & (z)))

#define ROUND(function, constant)                                                                                      \
    do {                                                                                                               \
        mixed = function(b, c, d);                                                                                     \
        temp = ROTATE_LEFT(a, 5);                                                                                      \
        temp += mixed + e + constant + *word++;                                                                        \
        e = d;                                                                                                         \
        d = c;                                                                                                         \
        c = ROTATE_LEFT(b, 30);                                                                                        \
        b = a;                                                                                                         \
        a = temp;                                                                                                      \
    } while (0)

#define ROUNDS(function, constant)                                                                                     \
    do {                                                                                                               \
        ROUND(function, constant);                                                                                     \
        ROUND(function, constant);                                                                                     \
        ROUND(function, constant);                                                                                     \
        ROUND(function, constant);                                                                                     \
        ROUND(function, constant);                                                                                     \
    } while (0)

// TODO Computes the SHA-1 of the data.
void fn_80331A4C(u8 *digest, const u8 *data, u32 size) {
    u8 padded[BLOCK_SIZE * 2]; // end of the data, 0x80, zeros, then the length in bits
    u32 words[80];
    u32 h0 = 0x67452301;
    u32 h1 = 0xEFCDAB89;
    u32 h2 = 0x98BADCFE;
    u32 h3 = 0x10325476;
    u32 h4 = 0xC3D2E1F0;
    s32 rest = size & (BLOCK_SIZE - 1);
    u32 *word;

    if (rest > 0) {
        memcpy(padded, data + (size - rest), rest);
    }
    padded[rest++] = 0x80;
    if (rest <= LENGTH_OFFSET) {
        memset(padded + rest, 0, LENGTH_OFFSET - rest);
        rest = LENGTH_OFFSET;
    } else {
        memset(padded + rest, 0, BLOCK_SIZE + LENGTH_OFFSET - rest);
        rest = BLOCK_SIZE + LENGTH_OFFSET;
    }
    padded[rest++] = 0;
    padded[rest++] = 0;
    padded[rest++] = 0;
    padded[rest++] = 0;
    padded[rest++] = size >> 21;
    padded[rest++] = size >> 13;
    padded[rest++] = size >> 5;
    padded[rest++] = size << 3;

    // From here on, the size left.
    rest = rest == BLOCK_SIZE ? (size + 8) | (BLOCK_SIZE - 1) : ((size + 8) | (BLOCK_SIZE - 1)) + 1;

    while (rest > 0) {
        const u32 *block;
        u32 a;
        u32 b;
        u32 c;
        u32 d;
        u32 e;
        u32 mixed;
        u32 temp;
        s32 i;

        // SHA-1 reads the bytes as big-endian words, which a load of the console gives.
        switch (rest) {
            case SINGLE_BLOCK_LEFT: block = (const u32 *)padded; break;
            case BLOCK_SIZE:        block = &((const u32 *)padded)[BLOCK_SIZE / sizeof(u32)]; break;
            case BLOCK_SIZE * 2:    block = (const u32 *)padded; break;
            default:
                block = (const u32 *)data;
                data += BLOCK_SIZE;
                break;
        }

        word = words;
        for (i = 0; i < 16; i++) {
            *word++ = *block++;
        }
        for (i = 16; i < 80; i++) {
            u32 value = word[-3] ^ word[-8] ^ word[-14] ^ word[-16];
            *word++ = ROTATE_LEFT(value, 1);
        }

        word = words;
        a = h0;
        b = h1;
        c = h2;
        d = h3;
        e = h4;
        ROUNDS(CHOOSE, 0x5A827999);
        ROUNDS(CHOOSE, 0x5A827999);
        ROUNDS(CHOOSE, 0x5A827999);
        ROUNDS(CHOOSE, 0x5A827999);

        ROUNDS(PARITY, 0x6ED9EBA1);
        ROUNDS(PARITY, 0x6ED9EBA1);
        ROUNDS(PARITY, 0x6ED9EBA1);
        ROUNDS(PARITY, 0x6ED9EBA1);

        ROUNDS(MAJORITY, 0x8F1BBCDC);
        ROUNDS(MAJORITY, 0x8F1BBCDC);
        ROUNDS(MAJORITY, 0x8F1BBCDC);
        ROUNDS(MAJORITY, 0x8F1BBCDC);

        ROUNDS(PARITY, 0xCA62C1D6);
        ROUNDS(PARITY, 0xCA62C1D6);
        ROUNDS(PARITY, 0xCA62C1D6);
        ROUNDS(PARITY, 0xCA62C1D6);

        h0 += a;
        h1 += b;
        h2 += c;
        h3 += d;
        h4 += e;
        rest -= BLOCK_SIZE;
    }

    word = (u32 *)digest;
    word[0] = h0;
    word[1] = h1;
    word[2] = h2;
    word[3] = h3;
    word[4] = h4;
}

// Flags of a friend entry or of an id of the login.
static inline u32 getFlags(const Unk803331D0 *ids) {
    return ids->_0 >> 11;
}

// Leaves the entry as it is when the flags do not fit.
static inline void setFlags(Unk803331D0 *ids, u32 flags) {
    if (flags & ~0x1FFFFF) {
        return;
    }
    ids->_0 = (ids->_0 & 0x7FF) | flags << 11;
}

// CRC-32 of the words of the ids with their bytes reversed, without the last word, which holds it.
static inline u32 getChecksum(const Unk80333578 *loginIds) {
    const s32 wordCount = sizeof(Unk80333578) / sizeof(u32);
    u32 table[256];
    u32 words[wordCount];
    s32 i;

    fn_802EE6D8(table, CRC32_POLYNOMIAL);
    for (i = 0; i < wordCount; i++) {
        words[i] = swap32(reinterpret_cast<const u32 *>(loginIds)[i]);
    }
    return fn_802EE848(table, reinterpret_cast<const u8 *>(words), offsetof(Unk80333578, _3C));
}

// TODO Returns the "UserID" that fn_80320E98 prints.
u64 fn_80332B0C(const Unk803331D0 *ids) {
    return static_cast<u64>(ids->_0 & 0x7FF) << 32 | ids->_4;
}

// TODO Returns the "PlayerID" that fn_80320E98 prints.
u32 fn_80332B1C(const Unk803331D0 *arg0) {
    return arg0->_8;
}

// TODO Sets the "UserID" of fn_80332B0C; fn_80321720 calls it.
void fn_80332B24(Unk803331D0 *ids, u64 id) {
    u32 high = id >> 32;

    if ((high & ~0x7FF) == 0) {
        ids->_0 = (ids->_0 & ~0x7FF) | high;
    }
    ids->_4 = id;
}

// TODO Sets the "PlayerID" of fn_80332B1C; fn_80321554 calls it.
void fn_80332B44(Unk803331D0 *arg0, u32 arg1) {
    arg0->_8 = arg1;
}

// TODO Tells whether flag 4 of a friend entry of type 3 is set; the friend list functions test it.
BOOL fn_80332B4C(const Unk803331D0 *friendData) {
    if ((getFlags(friendData) & 3) == 3) {
        return (getFlags(friendData) & 4) != 0;
    }
    return FALSE;
}

// TODO Bits 11 and 12 of a friend entry; the friend list functions test them.
u32 fn_80332B70(const Unk803331D0 *arg0) {
    return arg0->_0 >> 11 & 0x3;
}

// TODO Sets the flag of fn_80332B4C.
void fn_80332B7C(Unk803331D0 *friendData) {
    u32 flags = getFlags(friendData);

    if ((flags & 3) == 3) {
        setFlags(friendData, (flags & ~4) | 4);
    }
}

// TODO Clears the flag of fn_80332B4C.
void fn_80332BB4(Unk803331D0 *friendData) {
    if ((getFlags(friendData) & 3) == 3) {
        setFlags(friendData, getFlags(friendData) & ~4);
    }
}

// Copies words with the bytes of each reversed.
static inline void swapWords(u32 *to, const u32 *from, s32 count) {
    s32 i;

    for (i = 0; i < count; i++, to++, from++) {
        *to = swap32(*from);
    }
}

// Bits 0 to 6 of the CRC-8 of a profile ID and of the game code, with the bytes of both reversed. It is the high word
// of a friend entry of type 2.
static inline s32 getFriendCheck(u32 profileId, u32 gameCode) {
    u8 table[256];
    u32 words[2];
    u32 values[2] = {profileId, gameCode};

    fn_802EE638(table, CRC8_POLYNOMIAL);
    swapWords(words, values, 2);
    return fn_802EE778(table, reinterpret_cast<const u8 *>(words), sizeof(words)) & 0x7F;
}

// TODO Tells whether the high word of a friend key is the one that fn_803338A4 makes for its low word, a profile ID.
// Returns FALSE when bit 31 of the low word is set.
BOOL fn_80332BE8(const Unk80333578 *loginIds, u64 friendKey) {
    u32 gameCode = loginIds->_24;
    s32 check;

    if (friendKey & 0x80000000) {
        return FALSE;
    }
    check = getFriendCheck(friendKey, gameCode);
    return check == friendKey >> 32;
}

// TODO Tells whether ids are of type 1; fn_80321554 tests the ones of the login.
BOOL fn_803331A0(const Unk803331D0 *ids) {
    return (getFlags(ids) & 3) == 1;
}

// TODO Tells whether the authentic ids of the login are of type 1.
BOOL fn_803331B8(const Unk80333578 *loginIds) {
    return (getFlags(&loginIds->_10) & 3) == 1;
}

// TODO Tells whether a friend entry has a type.
s32 fn_803331D0(const Unk803331D0 *friendData) {
    return (getFlags(friendData) & 3) != 0;
}

// TODO Same code as fn_803331D0; fn_8032AFF4 calls it.
BOOL fn_803331E8(const Unk803331D0 *friendData) {
    return (getFlags(friendData) & 3) != 0;
}

// TODO Makes the ids of the login for the game code of fn_8031C598.
void fn_80333200(Unk80333578 *loginIds) {
    fn_80332E30(loginIds, fn_8031C8D8());
}

// TODO Tells whether the CRC of the ids of the login is right.
BOOL fn_80333238(const Unk80333578 *loginIds) {
    u32 checksum = getChecksum(loginIds);
    if (checksum == loginIds->_3C) {
        return TRUE;
    }
    return FALSE;
}

// TODO Tells whether the ids of the login have authentic ids and a profile ID.
BOOL fn_803333B4(const Unk80333578 *loginIds) {
    BOOL result = (getFlags(&loginIds->_10) & 3) == 1 && loginIds->_1C > 0;
    return result != FALSE;
}

// TODO Sets the authentic ids and the profile ID of the login; fn_8032196C calls it.
void fn_803333E8(Unk80333578 *loginIds, const Unk803331D0 *ids, s32 profileId) {
    loginIds->_10 = *ids;
    loginIds->_1C = profileId;
    loginIds->_3C = getChecksum(loginIds);
    loginIds->_20 |= 1;
}

// TODO The game tests it after the login, then calls fn_80333584.
s32 fn_80333578(const Unk80333578 *loginIds) {
    return loginIds->_20 & 0x1;
}

// TODO The game calls it when fn_80333578 returns 1; fn_80333588 clears that bit.
void fn_80333584(Unk80333578 *loginIds) {
    fn_80333588(loginIds);
}

// TODO Clears the bit that fn_80333578 returns and makes the CRC again.
void fn_80333588(Unk80333578 *loginIds) {
    loginIds->_20 &= ~1;
    loginIds->_3C = getChecksum(loginIds);
}

// TODO Returns the friend key of the profile ID of the login, 0 without a profile ID. The low word is the profile ID.
u64 fn_803338A4(const Unk80333578 *loginIds) {
    u32 profileId = loginIds->_1C;
    u64 friendKey = 0;

    if (profileId != 0) {
        friendKey = static_cast<u64>(getFriendCheck(profileId, loginIds->_24)) << 32 | profileId;
    }
    return friendKey;
}

// TODO Makes a friend entry of type 2 from a 64-bit value.
void fn_80333948(Unk803331D0 *friendData, u64 arg1) {
    memset(friendData, 0, sizeof(*friendData));
    friendData->_4 = arg1;
    friendData->_8 = arg1 >> 32;
    setFlags(friendData, (getFlags(friendData) & ~3) | 2);
}

// TODO Makes a friend entry from the ids of the login: the profile ID with authentic ids, else the pseudo ids.
void fn_803339C0(const Unk80333578 *loginIds, Unk803331D0 *friendData) {
    memset(friendData, 0, sizeof(*friendData));
    if ((getFlags(&loginIds->_10) & 3) == 1) {
        friendData->_4 = loginIds->_1C;
        setFlags(friendData, (getFlags(friendData) & ~3) | 3);
    } else {
        *friendData = loginIds->_04;
    }
}

// TODO Makes a friend entry of type 3 from a profile ID.
void fn_80333A5C(Unk803331D0 *friendData, s32 profileId) {
    memset(friendData, 0, sizeof(*friendData));
    friendData->_4 = profileId;
    setFlags(friendData, (getFlags(friendData) & ~3) | 3);
}

// TODO Clears the state of the authentication; fn_8031C598 calls it.
void fn_8033401C(s32 arg0) {
    memset(&lbl_806104E0, 0, sizeof(lbl_806104E0));
    memset(lbl_806106B0, 0, sizeof(lbl_806106B0));
    lbl_8064034C = NULL;
    lbl_80640350 = 0;
    lbl_80640348 = arg0;
    lbl_806104E0._1B8 = 0;
}

// TODO Stops the authentication: waits for its result, then for fn_80335C34.
void fn_80334238() {
    NHTTPCancelRequestAsync(lbl_8064034C->_55D0);
    while (true) {
        if (lbl_806104E0._000 != 0) {
            break;
        }
        OSSleepTicks(OSMillisecondsToTicks(1));
    }
    if (lbl_806104E0._1C8 != NULL) {
        fn_8031CB34(DWC_AUTH, "NHTTPDestroyResponse()\n");
        NHTTPDestroyResponse(lbl_806104E0._1C8);
        lbl_806104E0._1C8 = NULL;
    }
    lbl_80640350 = 24;
    NHTTPCleanupAsync(fn_80335C34);
    while (true) {
        if (lbl_80640350 == 25) {
            break;
        }
        OSSleepTicks(OSMillisecondsToTicks(1));
    }
    lbl_80640350 = 26;
    lbl_806104E0._000 = -20100;
}

// TODO Tells whether the authentication is over: state 0, or 25, which becomes 26.
s32 fn_803349C8() {
    if (lbl_80640350 == 25) {
        lbl_80640350 = 26;
        return TRUE;
    }
    if (lbl_80640350 == 0 || lbl_80640350 == 26) {
        return TRUE;
    }
    return FALSE;
}

// TODO Tells whether the result of the authentication is 1; fn_80321720 tests it.
BOOL fn_80334A04() {
    return lbl_806104E0._000 == 1;
}

// TODO Returns the result of the authentication.
s32 fn_80334A1C() {
    return lbl_806104E0._000;
}

// TODO Copies the two texts that the authentication got; fn_80321720 reads them.
void fn_80334A28(char *arg0, char *arg1) {
    strcpy(arg0, lbl_806104E0._004);
    strcpy(arg1, lbl_806104E0._131);
}

// TODO Returns the id that fn_80321720 gives to fn_80332B24.
u64 fn_80334A74() {
    return lbl_806104E0._1B0;
}

// TODO fn_80335DB4 returns this value to 80263CBC.
s32 fn_80334A88() {
    return lbl_806104E0._1B8;
}

// TODO Allocates a block for NHTTP; fn_8033408C gives it to fn_802FEE28 ("failed to start NHTTP").
void *fn_80334A98(u32 size) {
    return lbl_8064034C->_571C(12, size);
}

// TODO Frees a block of fn_80334A98.
void fn_80334AB0(void *block) {
    lbl_8064034C->_5720(12, block, 0);
}

// TODO Callback that fn_80334340 gives to NANDPrivateOpenAsync; keeps the result.
void fn_80334ACC(s32 result, NANDCommandBlock *block) {
    lbl_8064034C->_55C8 = 1;
    lbl_8064034C->_55CC = result;
}

// TODO DWCi_Auth_EndProcess, from the message it prints.
void fn_80335C34() {
    fn_8031CB34(DWC_AUTH, "DWCi_Auth_EndProcess()\n");
    lbl_8064034C->_5720(0, lbl_8064034C, 0);
    lbl_8064034C = NULL;
    lbl_80640350 = 25;
}

// TODO The game compares the result with 2.
s32 fn_80335DB4(void) {
    return fn_80334A88();
}

// TODO Makes an array.
Unk80335EE8 *fn_80335DB8(s32 elementSize, s32 count, Unk80335DB8FreeCallback freeCallback) {
    Unk80335EE8 *array = static_cast<Unk80335EE8 *>(fn_80339314(sizeof(Unk80335EE8)));

    if (count == 0) {
        count = 8;
    }
    array->_00 = 0;
    array->_04 = count;
    array->_08 = elementSize;
    array->_0C = count;
    array->_10 = freeCallback;
    if (array->_04 != 0) {
        array->_14 = fn_80339314(array->_04 * array->_08);
    } else {
        array->_14 = NULL;
    }
    return array;
}

// TODO Returns the length of an array.
s32 fn_80335EE8(const Unk80335EE8 *array) {
    return array->_00;
}

// TODO Returns an element of an array, or NULL for an index out of range.
void *fn_80335EF0(const Unk80335EE8 *array, s32 index) {
    if (index < 0 || index >= array->_00) {
        return NULL;
    }
    return static_cast<u8 *>(array->_14) + array->_08 * index;
}

// TODO Sorts an array.
void fn_80336418(Unk80335EE8 *array, Unk80336430CompareCallback compareCallback) {
    qsort(array->_14, array->_00, array->_08, compareCallback);
}

// TODO fn_80336828 with buckets of 4 elements.
Unk80336828 *fn_8033680C(s32 elementSize,
                         s32 bucketCount,
                         Unk80336828HashCallback hashCallback,
                         Unk80336430CompareCallback compareCallback,
                         Unk80335DB8FreeCallback freeCallback) {
    return fn_80336828(elementSize, bucketCount, 4, hashCallback, compareCallback, freeCallback);
}

// TODO Makes a hash table, whose buckets are arrays.
Unk80336828 *fn_80336828(s32 elementSize,
                         s32 bucketCount,
                         s32 bucketSize,
                         Unk80336828HashCallback hashCallback,
                         Unk80336430CompareCallback compareCallback,
                         Unk80335DB8FreeCallback freeCallback) {
    Unk80336828 *table = static_cast<Unk80336828 *>(fn_80339314(sizeof(Unk80336828)));
    s32 i;

    table->_00 = static_cast<Unk80335EE8 **>(fn_80339314(bucketCount * sizeof(Unk80335EE8 *)));
    for (i = 0; i < bucketCount; i++) {
        table->_00[i] = fn_80335DB8(elementSize, bucketSize, freeCallback);
    }
    table->_04 = bucketCount;
    table->_08 = freeCallback;
    table->_10 = compareCallback;
    table->_0C = hashCallback;
    return table;
}

// TODO Frees a hash table.
void fn_803368CC(Unk80336828 *table) {
    s32 i;

    if (table == NULL) {
        return;
    }
    for (i = 0; i < table->_04; i++) {
        fn_80335E54(table->_00[i]);
    }
    fn_80339338(table->_00);
    fn_80339338(table);
}

// TODO Returns the number of elements of a hash table.
s32 fn_80336948(const Unk80336828 *table) {
    s32 i;
    s32 count = 0;

    if (table == NULL) {
        return 0;
    }
    for (i = 0; i < table->_04; i++) {
        count += fn_80335EE8(table->_00[i]);
    }
    return count;
}

// TODO Puts an element in a hash table, in place of the one that compares equal.
void fn_803369D0(Unk80336828 *table, const void *element) {
    s32 bucket;
    s32 idx;

    if (table == NULL) {
        return;
    }
    bucket = table->_0C(element, table->_04);
    idx = fn_80336430(table->_00[bucket], element, table->_10, 0, 0);
    if (idx == -1) {
        fn_80335F20(table->_00[bucket], element);
    } else {
        fn_80336360(table->_00[bucket], element, idx);
    }
}

// TODO Removes an element from a hash table; tells whether it was there.
BOOL fn_80336A78(Unk80336828 *table, const void *element) {
    s32 bucket;
    s32 idx;

    if (table == NULL) {
        return FALSE;
    }
    bucket = table->_0C(element, table->_04);
    idx = fn_80336430(table->_00[bucket], element, table->_10, 0, 0);
    if (idx == -1) {
        return FALSE;
    }
    fn_80336270(table->_00[bucket], idx);
    return TRUE;
}

// TODO Returns the element of a hash table that compares equal, or NULL.
void *fn_80336B1C(const Unk80336828 *table, const void *element) {
    s32 bucket;
    s32 idx;

    if (table == NULL) {
        return NULL;
    }
    bucket = table->_0C(element, table->_04);
    idx = fn_80336430(table->_00[bucket], element, table->_10, 0, 0);
    if (idx == -1) {
        return NULL;
    }
    return fn_80335EF0(table->_00[bucket], idx);
}

// TODO Calls fn_803365C8 for each bucket of a hash table.
void fn_80336BBC(Unk80336828 *table, Unk803365C8Callback callback, void *param) {
    s32 i;

    for (i = 0; i < table->_04; i++) {
        fn_803365C8(table->_00[i], callback, param);
    }
}

// TODO Calls fn_80336664 for each bucket of a hash table until it finds an element.
void *fn_80336C28(Unk80336828 *table, Unk80336664Callback callback, void *param) {
    s32 i;

    for (i = 0; i < table->_04; i++) {
        void *element = fn_80336664(table->_00[i], callback, param);

        if (element != NULL) {
            return element;
        }
    }
    return NULL;
}

// TODO Starts a hash; the four constants and those of fn_80336F54 are the ones of MD5.
void fn_80336CA4(Unk80336CA4 *state) {
    state->_10[0] = state->_10[1] = 0;
    state->_00[0] = 0x67452301;
    state->_00[1] = 0xEFCDAB89;
    state->_00[2] = 0x98BADCFE;
    state->_00[3] = 0x10325476;
}

// TODO Adds data to a hash.
void fn_80336CE4(Unk80336CA4 *state, const u8 *data, u32 size) {
    u32 used = state->_10[0] / 8 % sizeof(state->_18);
    u32 bits = size * 8;
    u32 offset;

    state->_10[0] += bits;
    if (state->_10[0] < bits) {
        state->_10[1]++;
    }
    state->_10[1] += size >> 29;
    offset = sizeof(state->_18) - used;
    if (size >= offset) {
        memcpy(&state->_18[used], data, offset);
        fn_80336F54(state->_00, state->_18);
        while (offset + sizeof(state->_18) - 1 < size) {
            fn_80336F54(state->_00, (u8 *)&data[offset]);
            offset += sizeof(state->_18);
        }
        used = 0;
    } else {
        offset = 0;
    }
    memcpy(&state->_18[used], &data[offset], size - offset);
}

// Writes a word, low byte first.
static inline void writeWord(u8 *bytes, const u32 *word) {
    bytes[0] = *word;
    bytes[1] = *word >> 8;
    bytes[2] = *word >> 16;
    bytes[3] = *word >> 24;
}

// TODO Ends a hash and clears its state.
void fn_80336DD0(u8 *digest, Unk80336CA4 *state) {
    u8 bits[8];
    u32 used;

    writeWord(&bits[0], &state->_10[0]);
    writeWord(&bits[4], &state->_10[1]);
    used = state->_10[0] / 8 % sizeof(state->_18);
    fn_80336CE4(state, lbl_8044A3E0, used < 0x38 ? 0x38 - used : 0x78 - used);
    fn_80336CE4(state, bits, sizeof(bits));
    writeWord(&digest[0], &state->_00[0]);
    writeWord(&digest[4], &state->_00[1]);
    writeWord(&digest[8], &state->_00[2]);
    writeWord(&digest[12], &state->_00[3]);
    memset(state, 0, sizeof(*state));
}

static inline u32 rotateLeft(u32 value, s32 bits) {
    return value << bits | value >> (32 - bits);
}

static inline u32 mixFirst(u32 second, u32 third, u32 fourth) {
    return (second & third) | (~second & fourth);
}

static inline u32 mixSecond(u32 second, u32 third, u32 fourth) {
    return (second & fourth) | (third & ~fourth);
}

static inline u32 mixThird(u32 second, u32 third, u32 fourth) {
    return second ^ third ^ fourth;
}

static inline u32 mixFourth(u32 second, u32 third, u32 fourth) {
    return third ^ (second | ~fourth);
}

// One of the 64 steps of fn_80336F54. It changes the first of the four words of the state.
#define HASH_STEP(mix, first, second, third, fourth, word, constant, bits)                                             \
    do {                                                                                                               \
        first += mix(second, third, fourth) + (word) + (constant);                                                     \
        first = rotateLeft(first, bits);                                                                               \
        first += second;                                                                                               \
    } while (0)

// Reads words, low byte first.
static inline void readWords(u32 *words, u8 *bytes, u32 size) {
    u32 i;
    u32 offset;

    for (i = 0, offset = 0; offset < size; i++, offset += 4) {
        words[i] = bytes[offset] | bytes[offset + 1] << 8 | bytes[offset + 2] << 16 | bytes[offset + 3] << 24;
    }
}

// TODO Name: adds a block of 64 bytes to a hash
void fn_80336F54(u32 *state, u8 *block) {
    u32 state0 = state[0];
    u32 state1 = state[1];
    u32 state2 = state[2];
    u32 state3 = state[3];
    u32 words[16];

    readWords(words, block, sizeof(words));

    HASH_STEP(mixFirst, state0, state1, state2, state3, words[0], 0xD76AA478, 7);
    HASH_STEP(mixFirst, state3, state0, state1, state2, words[1], 0xE8C7B756, 12);
    HASH_STEP(mixFirst, state2, state3, state0, state1, words[2], 0x242070DB, 17);
    HASH_STEP(mixFirst, state1, state2, state3, state0, words[3], 0xC1BDCEEE, 22);
    HASH_STEP(mixFirst, state0, state1, state2, state3, words[4], 0xF57C0FAF, 7);
    HASH_STEP(mixFirst, state3, state0, state1, state2, words[5], 0x4787C62A, 12);
    HASH_STEP(mixFirst, state2, state3, state0, state1, words[6], 0xA8304613, 17);
    HASH_STEP(mixFirst, state1, state2, state3, state0, words[7], 0xFD469501, 22);
    HASH_STEP(mixFirst, state0, state1, state2, state3, words[8], 0x698098D8, 7);
    HASH_STEP(mixFirst, state3, state0, state1, state2, words[9], 0x8B44F7AF, 12);
    HASH_STEP(mixFirst, state2, state3, state0, state1, words[10], 0xFFFF5BB1, 17);
    HASH_STEP(mixFirst, state1, state2, state3, state0, words[11], 0x895CD7BE, 22);
    HASH_STEP(mixFirst, state0, state1, state2, state3, words[12], 0x6B901122, 7);
    HASH_STEP(mixFirst, state3, state0, state1, state2, words[13], 0xFD987193, 12);
    HASH_STEP(mixFirst, state2, state3, state0, state1, words[14], 0xA679438E, 17);
    HASH_STEP(mixFirst, state1, state2, state3, state0, words[15], 0x49B40821, 22);

    HASH_STEP(mixSecond, state0, state1, state2, state3, words[1], 0xF61E2562, 5);
    HASH_STEP(mixSecond, state3, state0, state1, state2, words[6], 0xC040B340, 9);
    HASH_STEP(mixSecond, state2, state3, state0, state1, words[11], 0x265E5A51, 14);
    HASH_STEP(mixSecond, state1, state2, state3, state0, words[0], 0xE9B6C7AA, 20);
    HASH_STEP(mixSecond, state0, state1, state2, state3, words[5], 0xD62F105D, 5);
    HASH_STEP(mixSecond, state3, state0, state1, state2, words[10], 0x02441453, 9);
    HASH_STEP(mixSecond, state2, state3, state0, state1, words[15], 0xD8A1E681, 14);
    HASH_STEP(mixSecond, state1, state2, state3, state0, words[4], 0xE7D3FBC8, 20);
    HASH_STEP(mixSecond, state0, state1, state2, state3, words[9], 0x21E1CDE6, 5);
    HASH_STEP(mixSecond, state3, state0, state1, state2, words[14], 0xC33707D6, 9);
    HASH_STEP(mixSecond, state2, state3, state0, state1, words[3], 0xF4D50D87, 14);
    HASH_STEP(mixSecond, state1, state2, state3, state0, words[8], 0x455A14ED, 20);
    HASH_STEP(mixSecond, state0, state1, state2, state3, words[13], 0xA9E3E905, 5);
    HASH_STEP(mixSecond, state3, state0, state1, state2, words[2], 0xFCEFA3F8, 9);
    HASH_STEP(mixSecond, state2, state3, state0, state1, words[7], 0x676F02D9, 14);
    HASH_STEP(mixSecond, state1, state2, state3, state0, words[12], 0x8D2A4C8A, 20);

    HASH_STEP(mixThird, state0, state1, state2, state3, words[5], 0xFFFA3942, 4);
    HASH_STEP(mixThird, state3, state0, state1, state2, words[8], 0x8771F681, 11);
    HASH_STEP(mixThird, state2, state3, state0, state1, words[11], 0x6D9D6122, 16);
    HASH_STEP(mixThird, state1, state2, state3, state0, words[14], 0xFDE5380C, 23);
    HASH_STEP(mixThird, state0, state1, state2, state3, words[1], 0xA4BEEA44, 4);
    HASH_STEP(mixThird, state3, state0, state1, state2, words[4], 0x4BDECFA9, 11);
    HASH_STEP(mixThird, state2, state3, state0, state1, words[7], 0xF6BB4B60, 16);
    HASH_STEP(mixThird, state1, state2, state3, state0, words[10], 0xBEBFBC70, 23);
    HASH_STEP(mixThird, state0, state1, state2, state3, words[13], 0x289B7EC6, 4);
    HASH_STEP(mixThird, state3, state0, state1, state2, words[0], 0xEAA127FA, 11);
    HASH_STEP(mixThird, state2, state3, state0, state1, words[3], 0xD4EF3085, 16);
    HASH_STEP(mixThird, state1, state2, state3, state0, words[6], 0x04881D05, 23);
    HASH_STEP(mixThird, state0, state1, state2, state3, words[9], 0xD9D4D039, 4);
    HASH_STEP(mixThird, state3, state0, state1, state2, words[12], 0xE6DB99E5, 11);
    HASH_STEP(mixThird, state2, state3, state0, state1, words[15], 0x1FA27CF8, 16);
    HASH_STEP(mixThird, state1, state2, state3, state0, words[2], 0xC4AC5665, 23);

    HASH_STEP(mixFourth, state0, state1, state2, state3, words[0], 0xF4292244, 6);
    HASH_STEP(mixFourth, state3, state0, state1, state2, words[7], 0x432AFF97, 10);
    HASH_STEP(mixFourth, state2, state3, state0, state1, words[14], 0xAB9423A7, 15);
    HASH_STEP(mixFourth, state1, state2, state3, state0, words[5], 0xFC93A039, 21);
    HASH_STEP(mixFourth, state0, state1, state2, state3, words[12], 0x655B59C3, 6);
    HASH_STEP(mixFourth, state3, state0, state1, state2, words[3], 0x8F0CCC92, 10);
    HASH_STEP(mixFourth, state2, state3, state0, state1, words[10], 0xFFEFF47D, 15);
    HASH_STEP(mixFourth, state1, state2, state3, state0, words[1], 0x85845DD1, 21);
    HASH_STEP(mixFourth, state0, state1, state2, state3, words[8], 0x6FA87E4F, 6);
    HASH_STEP(mixFourth, state3, state0, state1, state2, words[15], 0xFE2CE6E0, 10);
    HASH_STEP(mixFourth, state2, state3, state0, state1, words[6], 0xA3014314, 15);
    HASH_STEP(mixFourth, state1, state2, state3, state0, words[13], 0x4E0811A1, 21);
    HASH_STEP(mixFourth, state0, state1, state2, state3, words[4], 0xF7537E82, 6);
    HASH_STEP(mixFourth, state3, state0, state1, state2, words[11], 0xBD3AF235, 10);
    HASH_STEP(mixFourth, state2, state3, state0, state1, words[2], 0x2AD7D2BB, 15);
    HASH_STEP(mixFourth, state1, state2, state3, state0, words[9], 0xEB86D391, 21);

    state[0] += state0;
    state[1] += state1;
    state[2] += state2;
    state[3] += state3;
    memset(words, 0, sizeof(words));
}

// Keeps the error if the result of a function of sockets is one.
static inline s32 checkResult(s32 result) {
    if (result >= 0) {
        return result;
    }
    lbl_80640364 = result;
    return SOCKET_ERROR;
}

// TODO Name: opens a socket. The callers give a protocol, which is not passed on.
s32 fn_80337BC4(s32 family, s32 type, s32) {
    return checkResult(fn_802F61FC(family, type, 0));
}

// TODO Name: closes a socket
s32 fn_80337BFC(s32 socket) {
    return checkResult(SOClose(socket));
}

// TODO Name: fn_80341520 calls it just before it closes a socket
s32 fn_80337C30(s32 socket, s32 how) {
    return checkResult(SOShutdown(socket, how));
}

// TODO Name: fn_8034E0A8 calls it for one port after the other until one is free
s32 fn_80337C64(s32 socket, const SOSockAddrIn *address, s32 length) {
    SOSockAddrIn copy;

    if (address->port == 0) {
        return 0;
    }
    memcpy(&copy, address, sizeof(copy));
    copy.len = length;
    return checkResult(SOBind(socket, &copy));
}

// TODO Name: connects a socket
s32 fn_80337CDC(s32 socket, const SOSockAddrIn *address, s32 length) {
    SOSockAddrIn copy;

    memcpy(&copy, address, sizeof(copy));
    copy.len = length;
    return checkResult(SOConnect(socket, &copy));
}

// TODO Name: fn_80340120 calls it with 5 after fn_80337C64
s32 fn_80337D40(s32 socket, s32 arg1) {
    return checkResult(fn_802F6374(socket, arg1));
}

// TODO Name: fn_80344C7C uses the result as a new socket
s32 fn_80337D74(s32 socket, SOSockAddrIn *address, s32 *length) {
    s32 result;

    address->len = *length;
    result = fn_802F6428(socket, address);
    *length = address->len;
    return checkResult(result);
}

// TODO Name: receives data from the other side of a connection
s32 fn_80337DD0(s32 socket, void *data, s32 length, s32 flags) {
    return checkResult(SORecv(socket, data, length, flags));
}

// TODO Name: receives data and the address of the sender
s32 fn_80337E04(s32 socket, void *data, s32 length, s32 flags, SOSockAddrIn *address, s32 *addressLength) {
    s32 result;

    address->len = *addressLength;
    result = SORecvFrom(socket, data, length, flags, address);
    *addressLength = address->len;
    return checkResult(result);
}

// TODO Name: sends data to the other side of a connection
s32 fn_80337E60(s32 socket, const void *data, s32 length, s32 flags) {
    return checkResult(SOSend(socket, data, length, flags));
}

// TODO Name: sends data to an address
s32 fn_80337E94(s32 socket, const void *data, s32 length, s32 flags, const SOSockAddrIn *address, s32 addressLength) {
    SOSockAddrIn copy;

    memcpy(&copy, address, sizeof(copy));
    copy.len = addressLength;
    return checkResult(SOSendTo(socket, data, length, flags, &copy));
}

// TODO Name: fn_8034E0A8 calls it to know the port of a new socket
s32 fn_80337F14(s32 socket, SOSockAddrIn *address, s32 *length) {
    s32 result;

    address->len = *length;
    result = SOGetSockName(socket, address);
    *length = address->len;
    return checkResult(result);
}

// TODO Name: reads an address of the form "1.2.3.4"; returns -1 for another text.
u32 fn_80337F70(const char *address) {
    SOInAddr result;

    return !SOInetAtoN(address, &result) ? -1 : result.addr;
}

// TODO Returns the last socket error; the callers pass a socket.
s32 fn_80337FA8(s32 arg0) {
    return lbl_80640364;
}

// TODO Name: tests what a socket is ready for, without waiting
s32 fn_80337FB0(s32 socket, BOOL *readable, BOOL *writable, BOOL *failed) {
    SOPollFD poll;
    s32 result;

    poll.fd = socket;
    poll.events = 0;
    if (readable != NULL) {
        poll.events |= SO_POLLRDNORM;
    }
    if (writable != NULL) {
        poll.events |= SO_POLLWRNORM;
    }
    poll.revents = 0;
    result = SOPoll(&poll, 1, 0);
    if (result < 0) {
        return SOCKET_ERROR;
    }
    if (readable != NULL) {
        if (result > 0 && poll.revents & (SO_POLLRDNORM | SO_POLLHUP)) {
            *readable = TRUE;
        } else {
            *readable = FALSE;
        }
    }
    if (writable != NULL) {
        if (result > 0 && poll.revents & SO_POLLWRNORM) {
            *writable = TRUE;
        } else {
            *writable = FALSE;
        }
    }
    if (failed != NULL) {
        if (result > 0 && poll.revents & SO_POLLERR) {
            *failed = TRUE;
        } else {
            *failed = FALSE;
        }
    }
    return result;
}

// TODO Name: sets whether the functions wait on a socket
BOOL fn_80338654(s32 socket, BOOL blocking) {
    s32 flags = SOFcntl(socket, SO_F_GETFL, 0);

    if (blocking) {
        flags &= ~SO_O_NONBLOCK;
    } else {
        flags |= SO_O_NONBLOCK;
    }
    if (SOFcntl(socket, SO_F_SETFL, flags) == 0) {
        return TRUE;
    }
    return FALSE;
}

// TODO Name: sets the size of the receive buffer
BOOL fn_803386CC(s32 socket, s32 size) {
    return checkResult(SOSetSockOpt(socket, SO_SOL_SOCKET, SO_SO_RCVBUF, &size, sizeof(size))) != SOCKET_ERROR;
}

// TODO Name: sets the size of the send buffer
BOOL fn_80338728(s32 socket, s32 size) {
    return checkResult(SOSetSockOpt(socket, SO_SOL_SOCKET, SO_SO_SNDBUF, &size, sizeof(size))) != SOCKET_ERROR;
}

// TODO Name: size of the receive buffer
s32 fn_80338784(s32 socket) {
    s32 size;
    int length = sizeof(size);

    if (checkResult(SOGetSockOpt(socket, SO_SOL_SOCKET, SO_SO_RCVBUF, &size, &length)) == SOCKET_ERROR) {
        return SOCKET_ERROR;
    }
    return size;
}

// TODO Name: size of the send buffer
s32 fn_803387E8(s32 socket) {
    s32 size;
    int length = sizeof(size);

    if (checkResult(SOGetSockOpt(socket, SO_SOL_SOCKET, SO_SO_SNDBUF, &size, &length)) == SOCKET_ERROR) {
        return SOCKET_ERROR;
    }
    return size;
}

// TODO Name: whether there is something to read on a socket
BOOL fn_8033884C(s32 socket) {
    BOOL readable = FALSE;

    if (fn_80337FB0(socket, &readable, NULL, NULL) == 1) {
        return readable;
    }
    return FALSE;
}

// TODO Name: whether a socket can be written to
BOOL fn_80338894(s32 socket) {
    BOOL writable = FALSE;

    if (fn_80337FB0(socket, NULL, &writable, NULL) == 1) {
        return writable;
    }
    return FALSE;
}

// TODO Name: whether an address is one of a private network
BOOL fn_80338A90(SOInAddr *address) {
    u32 number = SONtoHl(address->addr);
    s32 first = number >> 24;
    s32 second = number >> 16 & 0xFF;

    if (first == 10) {
        return TRUE;
    }
    if (first == 172 && second >= 16 && second <= 31) {
        return TRUE;
    }
    if (first == 192 && second == 168) {
        return TRUE;
    }
    return FALSE;
}

// TODO Name: time in seconds
s64 fn_80338B08(s64 *time) {
    s64 seconds = OSTicksToSeconds(OSGetTime());

    if (time != NULL) {
        *time = seconds;
    }
    return seconds;
}

// TODO Name: copies a text
char *fn_80338F04(const char *text) {
    char *copy;

    if (text == NULL) {
        return NULL;
    }
    copy = (char *)lbl_80610928.mAllocate(strlen(text) + 1);
    if (copy != NULL) {
        strcpy(copy, text);
    }
    return copy;
}

// TODO Name: changes a text to lower case
char *fn_80338F74(char *text) {
    char *start = text;

    while (*text != '\0') {
        *text = tolower(*text);
        text++;
    }
    return start;
}

// TODO The GameSpy functions call it, with fn_80338FD4 as its counterpart.
void fn_80338FD0(void) {}

// TODO The GameSpy functions call it, with fn_80338FD0 as its counterpart.
void fn_80338FD4(void) {}

// TODO Name: time in ms
u32 fn_80338FD8() {
    return OSTicksToMilliseconds(OSGetTime());
}

// TODO The functions around 803399C0 call it.
// In assembly because the callers use a result that the function never sets, which is a warning in C++.
asm u32 fn_80339020() {
    // clang-format off
    nofralloc
    blr
    // clang-format on
}

// TODO Name: waits for a number of ms
void fn_80339024(u32 time) {
    OSSleepMilliseconds(time);
}

// TODO Name: sets the state of the random numbers of fn_80339078, which must not be 0
void fn_80339060(u32 seed) {
    lbl_8063E1F0 = seed != 0 ? seed & 0x7FFFFFFF : 1;
}

// Multiplies the state of the random numbers by 16807, modulo 2^31 - 1.
static inline u32 nextRandom() {
    u32 low = (lbl_8063E1F0 & 0xFFFF) * 16807;
    u32 high = (lbl_8063E1F0 >> 16) * 16807;

    low += (high & 0x7FFF) << 16;
    if (low > 0x7FFFFFFF) {
        low &= 0x7FFFFFFF;
        low++;
    }
    low += high >> 15;
    if (low > 0x7FFFFFFF) {
        low &= 0x7FFFFFFF;
        low++;
    }
    lbl_8063E1F0 = low;
    return low;
}

// TODO Name: random number from low to high, without high
s32 fn_80339078(s32 low, s32 high) {
    s32 range = high - low;

    if (range == 0) {
        return low;
    }
    s32 number = nextRandom() % range;
    return number + low;
}

// Encodes up to 3 bytes as 4 numbers below 64.
static inline void encodeBlock(const char *source, char *destination, s32 length) {
    s32 i;
    u8 block[3];

    for (i = 0; i < (length < 3 ? length : 3); i++) {
        block[i] = source[i];
    }
    for (; i < 3; i++) {
        block[i] = 0;
    }
    destination[0] = block[0] >> 2;
    destination[1] = (block[0] & 0x3) << 4 | block[1] >> 4;
    destination[2] = (block[1] & 0xF) << 2 | block[2] >> 6;
    destination[3] = block[2] & 0x3F;
}

// TODO Name: encodes data in base64. The alphabet gives the last two characters and the padding: 1 for "[]_", 2 for
// "-_=", else "+/=".
void fn_803390EC(const char *source, char *destination, s32 length, s32 alphabet) {
    const char *symbols;
    char *start = destination;
    char *end;
    s32 remaining = length;

    switch (alphabet) {
        case 1:  symbols = lbl_80642ABC; break;
        case 2:  symbols = lbl_80642AC0; break;
        default: symbols = lbl_80642AB8; break;
    }
    while (remaining > 0) {
        encodeBlock(source, destination, remaining);
        source += 3;
        remaining -= 3;
        destination += 4;
    }
    end = destination;
    if (length % 3 == 1) {
        end -= 2;
    } else if (length % 3 == 2) {
        end -= 1;
    }
    *destination = '\0';
    while (destination > start) {
        destination--;
        if (destination >= end) {
            *destination = symbols[2];
        } else if (*destination <= 25) {
            *destination += 'A';
        } else if (*destination <= 51) {
            *destination += 'a' - 26;
        } else if (*destination <= 61) {
            *destination += '0' - 52;
        } else if (*destination == 62) {
            *destination = symbols[0];
        } else if (*destination == 63) {
            *destination = symbols[1];
        }
    }
}

// TODO Name: fn_8031C890 gives it the functions that allocate and free memory
void fn_803392F8(void *(*allocate)(u32 size),
                 void (*free)(void *block),
                 void *(*reallocate)(void *block, u32 size),
                 void *(*allocateAligned)(u32 align, u32 size)) {
    lbl_80610928.mAllocate = allocate;
    lbl_80610928.mFree = free;
    lbl_80610928.mReallocate = reallocate;
    lbl_80610928.mAllocateAligned = allocateAligned;
}

// TODO Name
void *fn_80339314(u32 size) {
    return lbl_80610928.mAllocate(size);
}

// TODO Name
void *fn_80339324(void *block, u32 size) {
    return lbl_80610928.mReallocate(block, size);
}

// TODO Name
void fn_80339338(void *block) {
    if (block != NULL) {
        lbl_80610928.mFree(block);
    }
}

// Reads the answer to the question of fn_80339358; returns whether it is not one.
static inline BOOL readAvailability(const u8 *data, s32 length, const SOSockAddrIn *address, u32 *flags) {
    if (length < 7) {
        return TRUE;
    }
    if (memcmp(&address->addr, &lbl_80610B78._04.addr, sizeof(address->addr)) != 0) {
        return TRUE;
    }
    if (address->port != lbl_80610B78._04.port) {
        return TRUE;
    }
    if (memcmp(data, lbl_8063E1F8, 3) != 0) {
        return TRUE;
    }
    u32 value = data[3] << 24 & 0xFF000000;
    value |= data[4] << 16 & 0xFF0000;
    value |= data[5] << 8 & 0xFF00;
    value |= data[6] & 0xFF;
    *flags = value;
    return FALSE;
}

// TODO Name: waits for the answer to fn_80339358, and sends the question once more after 2000 ms. See lbl_80640368.
s32 fn_803394D4() {
    u8 data[64];
    SOSockAddrIn address;
    s32 addressLength = sizeof(address);
    u32 flags;

    if (lbl_80610B78._00 == SOCKET_ERROR) {
        lbl_80640368 = 1;
        return 1;
    }
    if (fn_8033884C(lbl_80610B78._00)) {
        s32 length = fn_80337E04(lbl_80610B78._00, data, sizeof(data), 0, &address, &addressLength);

        if (!readAvailability(data, length, &address, &flags)) {
            fn_80337BFC(lbl_80610B78._00);
            if (flags & 0x1) {
                lbl_80640368 = 2;
            } else if (flags & 0x2) {
                lbl_80640368 = 3;
            } else {
                lbl_80640368 = 1;
            }
            return lbl_80640368;
        }
    }
    if (fn_80338FD8() > lbl_80610B78._50 + 2000) {
        if (lbl_80610B78._54 == 1) {
            fn_80337BFC(lbl_80610B78._00);
            lbl_80640368 = 1;
            return 1;
        }
        fn_80337E94(lbl_80610B78._00,
                    lbl_80610B78._0C,
                    lbl_80610B78._4C,
                    0,
                    &lbl_80610B78._04,
                    sizeof(lbl_80610B78._04));
        lbl_80610B78._50 = fn_80338FD8();
        lbl_80610B78._54++;
    }
    return 0;
}

// Measures the time of a function. The caller gives the index of its element in lbl_80610BD0.
static inline void startTimer(s32 index) {
    if (lbl_80610BD0[index]._C == 0) {
        lbl_80610BD0[index]._8++;
        lbl_80610BD0[index]._0 = fn_80339020();
        lbl_80610BD0[index]._C = 1;
    }
}

static inline void stopTimer(s32 index) {
    if (lbl_80610BD0[index]._C == 1) {
        lbl_80610BD0[index]._4 += fn_80339020() - lbl_80610BD0[index]._0;
        lbl_80610BD0[index]._C = 0;
    }
}

// Removes the words 0 at the end of a number.
static inline void trimNumber(Unk8033BF10 *number) {
    while (number->_000 != 0 && number->_004[number->_000 - 1] == 0) {
        number->_000--;
    }
}

// TODO Name: encrypts data with key, a modulus and an exponent; random bytes precede the data
s32 fn_80339694(const Unk80339694 *key, const u8 *data, u32 length, u8 *destination) {
    Unk8033BF10 number;
    u32 i;
    Unk80339694Block *block = (Unk80339694Block *)number._004;
    u32 count;

    if (length > sizeof(block->_02) - 9) {
        return -1;
    }
    block->_00 = 0;
    block->_01 = 2;
    fn_80339060(fn_80338FD8());
    count = sizeof(block->_02) - 1 - length;
    for (i = 0; i < count; i++) {
        block->_02[i] = fn_80339078(0, 255) + 1;
    }
    block->_02[count] = 0;
    memcpy(&block->_02[sizeof(block->_02) - length], data, length);
    number._000 = sizeof(*block) / sizeof(u32);
    if (!fn_8033BF10(&number) || !fn_8033B3E8(&number, &key->_104, &key->_000, &number) || !fn_8033BF10(&number)) {
        return -1;
    }
    memcpy(destination, number._004, sizeof(*block));
    return 0;
}

// TODO Name: changes the number of words of a number; fails if the number is longer
BOOL fn_803397B0(Unk8033BF10 *number, u32 count) {
    if (count > ARRAY_LENGTH(number->_004)) {
        return FALSE;
    }
    if (number->_000 >= count) {
        while (number->_000 > count && number->_004[number->_000 - 1] == 0) {
            number->_000--;
        }
        if (number->_000 == count) {
            return TRUE;
        }
        return FALSE;
    }
    memset(&number->_004[number->_000], 0, (count - number->_000) * sizeof(u32));
    number->_000 = count;
    return TRUE;
}

// TODO Name: finds the power of 2 that is not below the number of words of two numbers
BOOL fn_80339868(const Unk8033BF10 *number0, const Unk8033BF10 *number1, u32 *count) {
    s32 count0 = number0->_000;
    s32 count1 = number1->_000;
    u32 power;

    while (count0 > 0 && number0->_004[count0 - 1] == 0) {
        count0--;
    }
    while (count1 > 0 && number1->_004[count1 - 1] == 0) {
        count1--;
    }
    *count = count0 > count1 ? count0 : count1;
    power = 1;
    while (power < *count) {
        power <<= 1;
    }
    *count = power;
    return power <= ARRAY_LENGTH(number0->_004);
}

// TODO Name: compares two numbers; returns -1, 0 or 1
s32 fn_80339904(const u32 *words0, u32 count0, const u32 *words1, u32 count1) {
    while (words0[count0 - 1] == 0 && count0 != 0) {
        count0--;
    }
    while (words1[count1 - 1] == 0 && count1 != 0) {
        count1--;
    }
    if (count0 < count1) {
        return -1;
    }
    if (count0 > count1) {
        return 1;
    }
    while (count0 != 0) {
        if (words0[count0 - 1] < words1[count0 - 1]) {
            return -1;
        }
        if (words0[count0 - 1] > words1[count0 - 1]) {
            return 1;
        }
        count0--;
    }
    return 0;
}

// TODO Name: adds two numbers
BOOL fn_803399C0(
    const u32 *words0, u32 count0, const u32 *words1, u32 count1, u32 *result, u32 *resultCount, u32 limit) {
    u32 count;
    const u32 *longer;
    u32 i = 0;
    u64 sum = 0;

    startTimer(3);
    if (limit < count0 || limit < count1) {
        return FALSE;
    }
    if (count0 < count1) {
        count = count0;
        longer = words1;
    } else {
        count = count1;
        count1 = count0;
        longer = words0;
    }
    for (; i < count; i++) {
        sum += words0[i];
        sum += words1[i];
        result[i] = sum;
        sum >>= 32;
    }
    while (sum != 0 && i < count1) {
        sum += longer[i];
        result[i] = sum;
        sum >>= 32;
        i++;
    }
    if (sum != 0) {
        if (limit <= i) {
            return FALSE;
        }
        result[i] = sum;
        sum = 0;
        i++;
    }
    if (i < count1) {
        if (&result[i] != &longer[i]) {
            memcpy(&result[i], &longer[i], (count1 - i) * sizeof(u32));
        }
        i = count1;
    }
    *resultCount = i;
    stopTimer(3);
    if (sum != 0) {
        return FALSE;
    }
    return TRUE;
}

// TODO Name: subtracts the first number from the second; fails if the result is negative
BOOL fn_80339C48(const u32 *words0, u32 count0, const u32 *words1, u32 count1, u32 *result, u32 *resultCount) {
    u64 borrow = 0;
    u32 count = count0 < count1 ? count0 : count1;
    u32 i = 0;

    startTimer(4);
    for (; i < count; i++) {
        u64 difference = (u64)words1[i] - words0[i] - borrow;
        result[i] = difference;
        borrow = difference >> 63;
    }
    for (; i < count1; i++) {
        u64 difference = (u64)words1[i] - borrow;
        result[i] = difference;
        borrow = difference >> 63;
    }
    if (borrow != 0) {
        stopTimer(4);
        return FALSE;
    }
    for (; i < count0; i++) {
        if (words0[i] != 0) {
            stopTimer(4);
            return FALSE;
        }
    }
    *resultCount = count1;
    stopTimer(4);
    return TRUE;
}

// TODO Name: multiplies two numbers
BOOL fn_80339F94(
    const u32 *words0, u32 count0, const u32 *words1, u32 count1, u32 *result, u32 *resultCount, u32 limit) {
    Unk8033BF10 product;
    u32 i;
    u32 j;

    memset(&product, 0, sizeof(product));
    *resultCount = 0;
    startTimer(0);
    for (i = 0; i < count1; i++) {
        if (words1[i] == 0) {
            continue;
        }
        for (j = 0; j < count0; j++) {
            u64 value = (u64)words0[j] * words1[i];
            u32 position = i + j;
            if (position >= limit) {
                stopTimer(0);
                return FALSE;
            }
            while (value != 0) {
                value += product._004[position];
                product._004[position] = value;
                value >>= 32;
                position++;
                if (position > limit || (position == limit && value != 0)) {
                    stopTimer(0);
                    return FALSE;
                }
            }
            if (position > product._000) {
                product._000 = position;
            }
        }
    }
    trimNumber(&product);
    *resultCount = product._000;
    memcpy(result, product._004, *resultCount * sizeof(u32));
    stopTimer(0);
    return TRUE;
}

// TODO Name: divides a number
BOOL fn_8033A1CC(
    const u32 *words, u32 count, const Unk8033BF10 *divisor, Unk8033BF10 *quotient, Unk8033BF10 *remainder) {
    Unk8033BF10 result;
    u32 rest[128];
    u32 digit;
    s32 bit = 31;
    s32 position;
    s32 length;
    u32 dividendCount = count;
    const u32 *divisorWords = divisor->_004;
    u32 divisorCount = divisor->_000;
    BOOL done = FALSE;

    startTimer(5);
    if (dividendCount > ARRAY_LENGTH(result._004) && quotient != NULL) {
        return FALSE;
    }
    while (dividendCount != 0 && words[dividendCount - 1] == 0) {
        dividendCount--;
    }
    while (divisorCount != 0 && divisorWords[divisorCount - 1] == 0) {
        divisorCount--;
    }
    memcpy(rest, words, dividendCount * sizeof(u32));
    memset(&result, 0, sizeof(result));
    if (dividendCount == 0 || divisorCount == 0) {
        if (quotient != NULL) {
            quotient->_004[0] = 0;
            quotient->_000 = 0;
        }
        if (remainder != NULL) {
            remainder->_004[0] = 0;
            remainder->_000 = 0;
        }
        stopTimer(5);
        if (divisorCount == 0) {
            return FALSE;
        }
        return TRUE;
    }
    if (fn_80339904(rest, dividendCount, divisorWords, divisorCount) == -1) {
        if (quotient != NULL) {
            quotient->_000 = 0;
            quotient->_004[0] = 0;
        }
        remainder->_000 = dividendCount;
        memcpy(remainder->_004, rest, dividendCount * sizeof(u32));
        stopTimer(5);
        return TRUE;
    }
    while (((1 << bit) & divisorWords[(s32)(divisorCount - 1)]) == 0 && bit >= 0) {
        bit--;
    }
    if (bit == -1) {
        stopTimer(5);
        return FALSE;
    }
    bit += (divisorCount - 1) * 32;
    position = dividendCount - divisorCount;
    length = divisorCount;
    do {
        s32 order = fn_80339904(&rest[position], length, divisorWords, divisorCount);
        if (order == -1) {
            if (position > 0) {
                position--;
                length++;
            } else {
                done = TRUE;
            }
        } else if (order == 0) {
            memset(&rest[position], 0, length * sizeof(u32));
            result._004[position]++;
            if (result._000 < position + length) {
                result._000 = position + length;
            }
            position -= length;
            length = 1;
            if (position < 0) {
                done = TRUE;
            }
        } else {
            digit = 0;
            if (!fn_8033A67C(&rest[position], length, divisorWords, divisorCount, bit, &digit)) {
                stopTimer(5);
                return FALSE;
            }
            result._004[position] += digit;
            if (result._000 < position + length) {
                result._000 = position + length;
            }
            while (rest[position + length - 1] == 0 && length > 1) {
                length--;
            }
            while (rest[position + length - 1] == 0 && position > 1) {
                position--;
            }
        }
    } while (!done);
    if (position >= 0) {
        memcpy(remainder->_004, &rest[position], length * sizeof(u32));
        remainder->_000 = length;
    } else {
        remainder->_004[0] = 0;
        remainder->_000 = 0;
    }
    if (quotient != NULL) {
        memcpy(quotient->_004, result._004, result._000 * sizeof(u32));
        quotient->_000 = result._000;
    }
    stopTimer(5);
    return TRUE;
}

// TODO Name: finds one word of a quotient and subtracts its product with the divisor
BOOL fn_8033A67C(u32 *words, u32 count, const u32 *divisor, u32 divisorCount, s32, u32 *digit) {
    Unk8033BF10 product;
    Unk8033BF10 quotient;
    u64 value;

    startTimer(6);
    if (count > divisorCount) {
        value = ((u64)words[(s32)(count - 1)] << 32) | (words[(s32)(count - 2)] & divisor[(s32)(divisorCount - 1)]);
    } else {
        value = words[(s32)(count - 1)];
    }
    value /= divisor[(s32)(divisorCount - 1)];
    memset(&quotient, 0, sizeof(quotient));
    quotient._004[0] = value;
    quotient._004[1] = value >> 32;
    if (quotient._004[1] != 0) {
        quotient._004[0] = 0xFFFFFFFF;
        quotient._004[1] = 0;
    }
    quotient._000 = 1;
    if (!fn_80339F94(divisor,
                     divisorCount,
                     quotient._004,
                     quotient._000,
                     product._004,
                     &product._000,
                     ARRAY_LENGTH(product._004))) {
        stopTimer(6);
        return FALSE;
    }
    while (fn_80339904(product._004, product._000, words, count) == 1) {
        quotient._004[0] >>= 1;
        if (!fn_80339F94(divisor,
                         divisorCount,
                         quotient._004,
                         quotient._000,
                         product._004,
                         &product._000,
                         ARRAY_LENGTH(product._004))) {
            stopTimer(6);
            return FALSE;
        }
    }
    fn_80339C48(product._004, product._000, words, count, words, &count);
    *digit = quotient._004[0];
    stopTimer(6);
    return TRUE;
}

// TODO Name: multiplies two numbers, with fn_8033AB70 for long numbers
BOOL fn_8033A8DC(const Unk8033BF10 *number0, const Unk8033BF10 *number1, Unk8033BF10 *result) {
    u32 count = 0;
    BOOL success;

    if (number0->_000 == 0 || number1->_000 == 0) {
        result->_000 = 0;
        return TRUE;
    }
    if ((number0->_000 > number1->_000 ? number0->_000 : number1->_000) < SHORT_WORD_COUNT) {
        success = fn_80339F94(number0->_004,
                              number0->_000,
                              number1->_004,
                              number1->_000,
                              result->_004,
                              &result->_000,
                              ARRAY_LENGTH(result->_004));
        if (!success) {
            memset(result, 0, sizeof(*result));
        }
        return success;
    }
    if (!fn_80339868(number0, number1, &count) || count > SHORT_WORD_COUNT) {
        success = fn_80339F94(number0->_004,
                              number0->_000,
                              number1->_004,
                              number1->_000,
                              result->_004,
                              &result->_000,
                              ARRAY_LENGTH(result->_004));
        if (!success) {
            memset(result, 0, sizeof(*result));
        }
        return success;
    }
    startTimer(2);
    Unk8033BF10 product;
    memset(&product, 0, sizeof(product));
    product._000 = 0;
    if (number0->_000 != count || number1->_000 != count) {
        Unk8033BF10 copy0;
        Unk8033BF10 copy1;
        memcpy(&copy0, number0, sizeof(copy0));
        memcpy(&copy1, number1, sizeof(copy1));
        fn_803397B0(&copy0, count);
        fn_803397B0(&copy1, count);
        success = fn_8033AB70(copy0._004, copy1._004, count, product._004, &product._000, ARRAY_LENGTH(product._004));
    } else {
        success =
            fn_8033AB70(number0->_004, number1->_004, count, product._004, &product._000, ARRAY_LENGTH(product._004));
    }
    if (success) {
        trimNumber(&product);
        memcpy(result, &product, sizeof(*result));
    }
    stopTimer(2);
    return success;
}

// TODO Name: multiplies two numbers of the same length, a power of 2, from three products of their halves
BOOL fn_8033AB70(const u32 *words0, const u32 *words1, u32 count, u32 *result, u32 *resultCount, u32 limit) {
    Unk8033BF10 sum0;
    Unk8033BF10 sum1;
    Unk8033BF10 middle;
    u32 half;

    if (count <= SHORT_WORD_COUNT) {
        return fn_80339F94(words0, count, words1, count, result, resultCount, limit);
    }
    half = count / 2;
    sum0._000 = 0;
    sum1._000 = 0;
    middle._000 = 0;
    fn_8033AB70(&words0[half], &words1[half], half, &result[count], resultCount, limit - count);
    fn_8033AB70(words0, words1, half, result, resultCount, limit);
    fn_803399C0(&words0[half], half, words0, half, sum0._004, &sum0._000, ARRAY_LENGTH(sum0._004));
    fn_803399C0(&words1[half], half, words1, half, sum1._004, &sum1._000, ARRAY_LENGTH(sum1._004));
    memset(&middle, 0, sizeof(middle));
    if (sum0._000 > half || sum1._000 > half) {
        fn_80339F94(sum0._004,
                    sum0._000,
                    sum1._004,
                    sum1._000,
                    &middle._004[half],
                    &middle._000,
                    ARRAY_LENGTH(middle._004) - half);
    } else {
        if (!fn_80339868(&sum0, &sum1, resultCount)) {
            return FALSE;
        }
        fn_803397B0(&sum0, *resultCount);
        fn_803397B0(&sum1, *resultCount);
        fn_8033AB70(sum0._004,
                    sum1._004,
                    *resultCount,
                    &middle._004[half],
                    &middle._000,
                    ARRAY_LENGTH(middle._004) - half);
    }
    middle._000 += half;
    memset(middle._004, 0, half * sizeof(u32));
    fn_80339C48(&result[count], count, &middle._004[half], middle._000 - half, &middle._004[half], &middle._000);
    middle._000 += half;
    fn_80339C48(result, count, &middle._004[half], middle._000 - half, &middle._004[half], &middle._000);
    middle._000 += half;
    fn_803399C0(result, count * 2, middle._004, middle._000, result, resultCount, limit);
    while (*resultCount != 0 && result[*resultCount - 1] == 0) {
        (*resultCount)--;
    }
    return TRUE;
}

// TODO Name: remainder of the square of a number
BOOL fn_8033ADE8(const Unk8033BF10 *number, const Unk8033BF10 *modulus, Unk8033BF10 *result) {
    u32 squares[128];
    u32 products[128];
    s32 length = number->_000;
    u64 sum = 0;
    u32 count = 0;
    u32 carry = 0;
    u32 *word;
    s32 i;
    s32 j;
    BOOL success;

    startTimer(7);
    memset(squares, 0, sizeof(squares));
    memset(products, 0, sizeof(products));
    for (i = 1; i < length; i++) {
        for (j = 0; j < i; j++) {
            sum = (u64)number->_004[i] * number->_004[j] + sum + products[i + j];
            products[i + j] = sum;
            sum >>= 32;
        }
        if (sum != 0) {
            products[i + j] = sum;
            sum >>= 32;
        }
    }
    s32 remaining = length * 2;
    word = products;
    while (remaining-- > 0) {
        u32 next = (*word & 0x80000000) ? 1 : 0;
        *word = carry + (*word << 1);
        carry = next;
        word++;
    }
    for (i = 0; i < length; i++) {
        u64 square = (u64)number->_004[i] * number->_004[i];
        squares[i << 1] = square;
        squares[(i << 1) + 1] = square >> 32;
    }
    count = length << 1;
    fn_803399C0(products, count, squares, count, squares, &count, ARRAY_LENGTH(squares));
    success = fn_8033A1CC(squares, count, modulus, NULL, result);
    stopTimer(7);
    return success;
}

// TODO Name: remainder of a power of a number
BOOL fn_8033B3E8(const Unk8033BF10 *base,
                 const Unk8033BF10 *exponent,
                 const Unk8033BF10 *modulus,
                 Unk8033BF10 *result) {
    Unk8033BF10 power;
    Unk8033BF10 remainder;
    Unk8033BF10 square;
    Unk8033BF10 one;
    Unk8033BF10 factor;
    Unk8033BF10 baseCopy;
    Unk8033BF10 exponentCopy;
    Unk8033BF10 modulusCopy;
    s32 bit;
    s32 i;

    startTimer(8);
    memset(&power, 0, sizeof(power));
    memset(&remainder, 0, sizeof(remainder));
    memset(&square, 0, sizeof(square));
    memset(&one, 0, sizeof(one));
    memset(&factor, 0, sizeof(factor));
    memcpy(&baseCopy, base, sizeof(baseCopy));
    memcpy(&exponentCopy, exponent, sizeof(exponentCopy));
    memcpy(&modulusCopy, modulus, sizeof(modulusCopy));
    trimNumber(&baseCopy);
    trimNumber(&exponentCopy);
    trimNumber(&modulusCopy);
    if (modulusCopy._000 == 0) {
        result->_000 = 0;
        stopTimer(8);
        return FALSE;
    }
    if (modulusCopy._000 == 1 && modulusCopy._004[0] == 1) {
        result->_000 = 0;
        result->_004[0] = 0;
        stopTimer(8);
        return TRUE;
    }
    if (exponentCopy._000 == 0) {
        result->_000 = 1;
        result->_004[0] = 1;
        stopTimer(8);
        return TRUE;
    }
    if ((modulusCopy._004[0] & 1) == 0) {
        result->_000 = 0;
        result->_004[0] = 0;
        stopTimer(8);
        return FALSE;
    }
    if (fn_80339904(baseCopy._004, baseCopy._000, modulusCopy._004, modulusCopy._000) != -1) {
        fn_8033A1CC(baseCopy._004, baseCopy._000, &modulusCopy, NULL, &baseCopy);
    }
    if (baseCopy._000 == 0) {
        result->_000 = 0;
        result->_004[0] = 0;
        stopTimer(8);
        return TRUE;
    }
    bit = 32;
    while ((exponentCopy._004[(s32)(exponentCopy._000 - 1)] & (1 << (bit - 1))) == 0) {
        bit--;
    }
    bit += (exponentCopy._000 - 1) * 32;
    memset(&power, 0, sizeof(power));
    power._000 = modulusCopy._000 + 1;
    if (power._000 > ARRAY_LENGTH(power._004)) {
        return FALSE;
    }
    power._004[(s32)(power._000 - 1)] = 1;

    u64 inverse;
    u64 bitValue;
    u32 lowWord = modulusCopy._004[0];
    bitValue = 2;
    inverse = 1;
    for (i = 2; i <= 32; i++) {
        u64 product = inverse * lowWord;
        if (bitValue < (product & (bitValue * 2 - 1))) {
            inverse += bitValue;
        }
        bitValue <<= 1;
    }
    u32 negativeInverse = bitValue - inverse;
    if (!fn_8033A1CC(power._004, power._000, &modulusCopy, NULL, &remainder)) {
        stopTimer(8);
        return FALSE;
    }
    if (!fn_8033ADE8(&remainder, &modulusCopy, &square)) {
        stopTimer(8);
        return FALSE;
    }
    if (!fn_8033BA0C(&baseCopy, &square, &modulusCopy, negativeInverse, &factor)) {
        stopTimer(8);
        return FALSE;
    }
    memcpy(result, &remainder, sizeof(*result));
    for (i = bit - 1; i >= 0; i--) {
        fn_8033BA0C(result, result, &modulusCopy, negativeInverse, result);
        u32 mask = 1 << i;
        if ((mask & exponentCopy._004[i / 32]) == mask) {
            fn_8033BA0C(result, &factor, &modulusCopy, negativeInverse, result);
        }
    }
    one._000 = 1;
    one._004[0] = 1;
    fn_8033BA0C(result, &one, &modulusCopy, negativeInverse, result);
    stopTimer(8);
    return TRUE;
}

// TODO Name: remainder of a product, divided by the power of 2^32 that follows the modulus
BOOL fn_8033BA0C(
    Unk8033BF10 *number0, Unk8033BF10 *number1, const Unk8033BF10 *modulus, u32 inverse, Unk8033BF10 *result) {
    Unk8033BF10 sum;
    Unk8033BF10 product;
    Unk8033BF10 term;
    s32 count;
    u32 i;

    startTimer(1);
    trimNumber(number0);
    trimNumber(number1);
    count = modulus->_000;
    while (count > 0 && modulus->_004[count - 1] == 0) {
        count--;
    }
    if (count == 0) {
        result->_004[0] = 0;
        result->_000 = 0;
        stopTimer(1);
        return FALSE;
    }
    if (number0->_000 == 0) {
        result->_000 = 0;
        result->_004[0] = 0;
        stopTimer(1);
        return TRUE;
    }
    if (number1->_000 == 0) {
        result->_000 = 0;
        result->_004[0] = 0;
        stopTimer(1);
        return TRUE;
    }
    fn_803397B0(number0, modulus->_000);
    fn_803397B0(number1, modulus->_000);
    memset(&sum, 0, sizeof(sum));
    memset(&term, 0, sizeof(term));
    memset(&product, 0, sizeof(product));
    for (i = 0; i < modulus->_000; i++) {
        u64 digit = (u64)number0->_004[i] * number1->_004[0];
        digit += sum._004[0];
        digit *= inverse;

        memset(term._004, 0, number1->_000 * sizeof(u32));
        term._004[0] = number0->_004[i];
        term._000 = number1->_000;
        if (!fn_80339F94(term._004,
                         term._000,
                         number1->_004,
                         number1->_000,
                         product._004,
                         &product._000,
                         ARRAY_LENGTH(product._004))) {
            result->_000 = 0;
            result->_004[0] = 0;
            stopTimer(1);
            return FALSE;
        }
        memset(term._004, 0, modulus->_000 * sizeof(u32));
        term._004[0] = digit;
        term._000 = modulus->_000;
        if (!fn_8033A8DC(&term, modulus, &term)) {
            result->_000 = 0;
            result->_004[0] = 0;
            stopTimer(1);
            return FALSE;
        }
        if (!fn_803399C0(product._004, product._000, sum._004, sum._000, sum._004, &sum._000, ARRAY_LENGTH(sum._004))) {
            result->_000 = 0;
            result->_004[0] = 0;
            stopTimer(1);
            return FALSE;
        }
        if (!fn_803399C0(term._004, term._000, sum._004, sum._000, sum._004, &sum._000, ARRAY_LENGTH(sum._004))) {
            result->_000 = 0;
            result->_004[0] = 0;
            stopTimer(1);
            return FALSE;
        }
        if (sum._000 > 1) {
            memmove(&sum._004[0], &sum._004[1], (sum._000 - 1) * sizeof(u32));
            sum._004[sum._000 - 1] = 0;
            sum._000--;
        } else {
            sum._000 = 0;
            sum._004[0] = 0;
        }
    }
    if (fn_80339904(sum._004, sum._000, modulus->_004, modulus->_000) != -1) {
        fn_80339C48(modulus->_004, modulus->_000, sum._004, sum._000, result->_004, &result->_000);
    } else {
        memcpy(result, &sum, sizeof(*result));
    }
    stopTimer(1);
    return TRUE;
}

static inline void swapBytes(u8 *byte0, u8 *byte1) {
    u8 value = *byte0;
    *byte0 = *byte1;
    *byte1 = value;
}

// TODO Name: reverses the bytes of a number
BOOL fn_8033BF10(Unk8033BF10 *number) {
    if (number->_000 == 0) {
        return TRUE;
    }
    u8 *first = (u8 *)number->_004;
    u8 *last = (u8 *)number->_004 + number->_000 * sizeof(u32) - 1;
    while (first < last) {
        u8 byte = *first;
        *first++ = *last;
        *last-- = byte;
    }
    return TRUE;
}

// TODO Name: sets the state of a cipher from a key
void fn_8033BF60(Unk8033C2A4 *cipher, const u8 *key, s32 length) {
    u8 position = 0;
    u8 keyPosition = 0;
    s32 i;

    if (key == NULL || length == 0) {
        return;
    }
    cipher->_000 = 0;
    cipher->_001 = 0;
    for (i = 0; i < (s32)ARRAY_LENGTH(cipher->_002); i++) {
        cipher->_002[i] = i;
    }
    for (i = 0; i < (s32)ARRAY_LENGTH(cipher->_002); i++) {
        position = position + cipher->_002[i] + key[keyPosition];
        swapBytes(&cipher->_002[i], &cipher->_002[position]);
        keyPosition = (keyPosition + 1) % length;
    }
}

// TODO Name: encrypts or decrypts data
void fn_8033C2A4(Unk8033C2A4 *cipher, const u8 *source, u8 *destination, s32 length) {
    s32 i;

    for (i = 0; i < length; i++) {
        cipher->_000++;
        cipher->_001 += cipher->_002[cipher->_000];
        swapBytes(&cipher->_002[cipher->_000], &cipher->_002[cipher->_001]);
        destination[i] = source[i] ^ cipher->_002[(u8)(cipher->_002[cipher->_000] + cipher->_002[cipher->_001])];
    }
}

// TODO Name: starts a hash
s32 fn_8033C430(Unk8033C430 *state) {
    if (state == NULL) {
        return UNK_8033C430_NO_POINTER;
    }
    state->_14 = 0;
    state->_18 = 0;
    state->_1C = 0;
    state->_00[0] = 0x67452301;
    state->_00[1] = 0xEFCDAB89;
    state->_00[2] = 0x98BADCFE;
    state->_00[3] = 0x10325476;
    state->_00[4] = 0xC3D2E1F0;
    state->_60 = FALSE;
    state->_64 = UNK_8033C430_NONE;
    return UNK_8033C430_NONE;
}

// TODO Name: ends a hash
s32 fn_8033C49C(Unk8033C430 *state, u8 *hash) {
    s32 i;

    if (state == NULL || hash == NULL) {
        return UNK_8033C430_NO_POINTER;
    }
    if (state->_64 != UNK_8033C430_NONE) {
        return state->_64;
    }
    if (!state->_60) {
        fn_8033CCB4(state);
        for (i = 0; i < (s32)ARRAY_LENGTH(state->_1E); i++) {
            state->_1E[i] = 0;
        }
        state->_14 = 0;
        state->_18 = 0;
        state->_60 = TRUE;
    }
    for (i = 0; i < (s32)sizeof(state->_00); i++) {
        hash[i] = state->_00[i >> 2] >> 8 * (3 - (i & 3));
    }
    return UNK_8033C430_NONE;
}

// TODO Name: adds data to a hash
s32 fn_8033C68C(Unk8033C430 *state, const u8 *data, u32 size) {
    if (size == 0) {
        return UNK_8033C430_NONE;
    }
    if (state == NULL || data == NULL) {
        return UNK_8033C430_NO_POINTER;
    }
    if (state->_60) {
        state->_64 = UNK_8033C430_ENDED;
        return UNK_8033C430_ENDED;
    }
    if (state->_64 != UNK_8033C430_NONE) {
        return state->_64;
    }
    while (size-- && state->_64 == UNK_8033C430_NONE) {
        state->_1E[state->_1C++] = *data;
        state->_14 += 8;
        if (state->_14 == 0) {
            state->_18++;
            if (state->_18 == 0) {
                state->_64 = UNK_8033C430_NO_POINTER;
            }
        }
        if (state->_1C == (s32)ARRAY_LENGTH(state->_1E)) {
            fn_8033C7A0(state);
        }
        data++;
    }
    return UNK_8033C430_NONE;
}

// TODO Name: adds the block in the state to a hash
void fn_8033C7A0(Unk8033C430 *state) {
    const u32 constants[4] = {0x5A827999, 0x6ED9EBA1, 0x8F1BBCDC, 0xCA62C1D6};
    s32 i;
    u32 words[80];
    u32 word0;
    u32 word1;
    u32 word2;
    u32 word3;
    u32 word4;
    u32 next;

    for (i = 0; i < 16; i++) {
        s32 j = i * 4;
        // The masks change nothing, but the compiler unrolls the loop eight times without them.
        words[i] = ((state->_1E[j] & 0xFF) << 24) & 0xFF000000;
        words[i] |= ((state->_1E[j + 1] & 0xFF) << 16) & 0xFF0000;
        words[i] |= ((state->_1E[j + 2] & 0xFF) << 8) & 0xFF00;
        words[i] |= state->_1E[j + 3];
    }
    for (i = 16; i < 80; i++) {
        words[i] = (words[i - 3] ^ words[i - 8] ^ words[i - 14] ^ words[i - 16]) << 1;
        words[i] |= (words[i - 3] ^ words[i - 8] ^ words[i - 14] ^ words[i - 16]) >> 31;
    }
    word0 = state->_00[0];
    word1 = state->_00[1];
    word2 = state->_00[2];
    word3 = state->_00[3];
    word4 = state->_00[4];
    for (i = 0; i < 20; i++) {
        next = rotateLeft(word0, 5) + ((word1 & word2) | (~word1 & word3)) + word4 + words[i] + constants[0];
        word4 = word3;
        word3 = word2;
        word2 = rotateLeft(word1, 30);
        word1 = word0;
        word0 = next;
    }
    for (i = 20; i < 40; i++) {
        next = rotateLeft(word0, 5) + (word1 ^ word2 ^ word3) + word4 + words[i] + constants[1];
        word4 = word3;
        word3 = word2;
        word2 = rotateLeft(word1, 30);
        word1 = word0;
        word0 = next;
    }
    for (i = 40; i < 60; i++) {
        next = rotateLeft(word0, 5) + ((word1 & word2) | (word1 & word3) | (word2 & word3)) + word4 + words[i] +
               constants[2];
        word4 = word3;
        word3 = word2;
        word2 = rotateLeft(word1, 30);
        word1 = word0;
        word0 = next;
    }
    for (i = 60; i < 80; i++) {
        next = rotateLeft(word0, 5) + (word1 ^ word2 ^ word3) + word4 + words[i] + constants[3];
        word4 = word3;
        word3 = word2;
        word2 = rotateLeft(word1, 30);
        word1 = word0;
        word0 = next;
    }
    state->_00[0] += word0;
    state->_00[1] += word1;
    state->_00[2] += word2;
    state->_00[3] += word3;
    state->_00[4] += word4;
    state->_1C = 0;
}

// TODO Name: adds the end of the data to a hash: a byte 0x80, bytes 0 and the number of bits
void fn_8033CCB4(Unk8033C430 *state) {
    if (state->_1C > 55) {
        state->_1E[state->_1C++] = 0x80;
        while (state->_1C < 64) {
            state->_1E[state->_1C++] = 0;
        }
        fn_8033C7A0(state);
        while (state->_1C < 56) {
            state->_1E[state->_1C++] = 0;
        }
    } else {
        state->_1E[state->_1C++] = 0x80;
        while (state->_1C < 56) {
            state->_1E[state->_1C++] = 0;
        }
    }
    state->_1E[56] = state->_18 >> 24;
    state->_1E[57] = state->_18 >> 16;
    state->_1E[58] = state->_18 >> 8;
    state->_1E[59] = state->_18;
    state->_1E[60] = state->_14 >> 24;
    state->_1E[61] = state->_14 >> 16;
    state->_1E[62] = state->_14 >> 8;
    state->_1E[63] = state->_14;
    fn_8033C7A0(state);
}

// TODO fn_80354C14 calls it.
char *fn_8033CDDC(const Unk8033CDDC *arg0) {
    return arg0->_0;
}

// TODO The http functions call it.
s32 fn_8033CDE4(const Unk8033CDDC *arg0) {
    return arg0->_4;
}

// TODO Name: makes a connection
Unk8033FC68Result fn_8033CDEC(Unk8033DB54 **connection, s32 arg1, s32 arg2, s32 arg3) {
    if (lbl_80640368 != 1) {
        return UNK_8033FC68_2;
    }
    if (connection == NULL) {
        return UNK_8033FC68_2;
    }
    return fn_8033DB54(connection, arg1, arg2, arg3);
}

// TODO Name: ends a connection and frees it
void fn_8033CE18(Unk8033DB54 **connection) {
    if (connection == NULL || *connection == NULL) {
        return;
    }
    fn_8033DD18(connection);
}

// TODO Name: reads what the server and the peers sent, and makes the calls that wait
Unk8033FC68Result fn_8033CE38(Unk8033DB54 **connection) {
    if (connection == NULL || *connection == NULL) {
        return UNK_8033FC68_2;
    }
    Unk8033DB54 *data = *connection;
    if (data->_108) {
        return UNK_8033FC68_SUCCESS;
    }
    return fn_8033E1AC(connection, 0);
}

// TODO Name: sets one of the callbacks of a connection
Unk8033FC68Result fn_8033CE74(Unk8033DB54 **connection, s32 index, Unk8033CE74Callback callback, void *param) {
    if (connection == NULL || *connection == NULL) {
        return UNK_8033FC68_2;
    }
    Unk8033DB54 *data = *connection;
    if (index < 0 || index >= (s32)ARRAY_LENGTH(data->_1A8)) {
        fn_80348458(connection, "Invalid func.");
        return UNK_8033FC68_2;
    }
    data->_1A8[index]._0 = callback;
    data->_1A8[index]._4 = param;
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: starts the login with two texts that cannot be empty
Unk8033FC68Result fn_8033CEE4(Unk8033DB54 **connection,
                              const char *arg1,
                              const char *arg2,
                              s32 arg3,
                              BOOL wait,
                              Unk8033CE74Callback callback,
                              void *param) {
    if (connection == NULL || *connection == NULL) {
        return UNK_8033FC68_2;
    }
    Unk8033DB54 *data = *connection;
    if (arg1 == NULL || arg1[0] == '\0') {
        return UNK_8033FC68_2;
    }
    if (arg2 == NULL || arg2[0] == '\0') {
        return UNK_8033FC68_2;
    }
    if (callback == NULL) {
        fn_80348458(connection, "No callback.");
        return UNK_8033FC68_2;
    }
    if (data->_108) {
        Unk80340D04 answer;
        memset(&answer, 0, sizeof(answer));
        callback(connection, &answer, param);
        return UNK_8033FC68_SUCCESS;
    }
    return fn_8034046C(connection, "", "", "", "", arg1, arg2, NULL, arg3, 0, wait, callback, param);
}

// TODO Name: closes a connection, which can then be used again
void fn_8033D010(Unk8033DB54 **connection) {
    if (connection == NULL || *connection == NULL) {
        return;
    }
    Unk8033DB54 *data = *connection;
    if (!data->_108) {
        fn_80341520(connection, TRUE);
        fn_8033DD88(connection);
    }
}

// TODO Name: starts a search for profiles with one of the texts
Unk8033FC68Result fn_8033D06C(Unk8033DB54 **connection,
                              const char *arg1,
                              const char *arg2,
                              const char *arg3,
                              const char *arg4,
                              const char *arg5,
                              s32 arg6,
                              BOOL wait,
                              Unk8033CE74Callback callback,
                              void *param) {
    if (connection == NULL || *connection == NULL) {
        return UNK_8033FC68_2;
    }
    Unk8033DB54 *data = *connection;
    if (callback == NULL) {
        fn_80348458(connection, "No callback.");
        return UNK_8033FC68_2;
    }
    if (data->_108) {
        Unk80346AC0 answer;
        memset(&answer, 0, sizeof(answer));
        answer._8 = UNK_80346AC0_DONE;
        callback(connection, &answer, param);
        return UNK_8033FC68_SUCCESS;
    }
    return fn_80345FD0(connection, arg1, arg2, arg3, arg4, arg5, arg6, 0, wait, callback, param);
}

// TODO Name: asks for the profile of a player
Unk8033FC68Result
fn_8033D13C(Unk8033DB54 **connection, s32 profileId, s32 arg2, BOOL wait, Unk8033CE74Callback callback, void *param) {
    if (connection == NULL || *connection == NULL || profileId == 0) {
        return UNK_8033FC68_2;
    }
    Unk8033DB54 *data = *connection;
    if (callback == NULL) {
        fn_80348458(connection, "No callback.");
        return UNK_8033FC68_2;
    }
    if (data->_108) {
        Unk80343854 answer;
        memset(&answer, 0, sizeof(answer));
        callback(connection, &answer, param);
        return UNK_8033FC68_SUCCESS;
    }
    if (data->_1F4 == UNK_80341390_DISCONNECTED) {
        fn_80348458(connection, "The connection has already been disconnected.");
        return UNK_8033FC68_2;
    }
    return fn_80343854(connection, profileId, arg2, wait, callback, param);
}

// TODO Name: changes one text of the own profile
Unk8033FC68Result fn_8033D21C(Unk8033DB54 **connection, s32 arg1, const char *arg2) {
    if (connection == NULL || *connection == NULL) {
        return UNK_8033FC68_2;
    }
    Unk8033DB54 *data = *connection;
    if (data->_108) {
        return UNK_8033FC68_SUCCESS;
    }
    if (data->_1F4 == UNK_80341390_DISCONNECTED) {
        fn_80348458(connection, "The connection has already been disconnected.");
        return UNK_8033FC68_2;
    }
    return fn_80342C80(connection, arg1, arg2);
}

// TODO Name: accepts the request of a profile to add this one to its friends
Unk8033FC68Result fn_8033D3FC(Unk8033DB54 **connection, s32 profileId) {
    if (connection == NULL || *connection == NULL) {
        return UNK_8033FC68_2;
    }
    Unk8033DB54 *data = *connection;
    if (data->_108) {
        return UNK_8033FC68_SUCCESS;
    }
    if (data->_1F4 == UNK_80341390_DISCONNECTED) {
        fn_80348458(connection, "The connection has already been disconnected.");
        return UNK_8033FC68_2;
    }
    return fn_8033F008(connection, profileId);
}

// TODO Name: ends one use of what fn_8033E350 kept about a profile; the last one frees it
Unk8033FC68Result fn_8033D46C(Unk8033DB54 **connection, s32 profileId) {
    Unk80345578 *profile;
    if (connection == NULL || *connection == NULL) {
        return UNK_8033FC68_2;
    }
    Unk8033DB54 *data = *connection;
    if (data->_108) {
        return UNK_8033FC68_SUCCESS;
    }
    if (data->_1F4 == UNK_80341390_DISCONNECTED) {
        fn_80348458(connection, "The connection has already been disconnected.");
        return UNK_8033FC68_2;
    }
    if (!fn_803458D0(connection, profileId, &profile)) {
        return UNK_8033FC68_SUCCESS;
    }
    profile->_14--;
    if (!data->_100 && profile->_14 <= 0) {
        fn_80339338(profile->_10);
        profile->_10 = NULL;
        if (fn_80345CC4(profile)) {
            fn_80345AB0(connection, profile);
        }
    }
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: number of friends
Unk8033FC68Result fn_8033D564(Unk8033DB54 **connection, s32 *count) {
    if (connection == NULL || *connection == NULL) {
        return UNK_8033FC68_2;
    }
    Unk8033DB54 *data = *connection;
    if (data->_108) {
        *count = 0;
        return UNK_8033FC68_SUCCESS;
    }
    *count = data->_44C;
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: status of a friend
Unk8033FC68Result fn_8033D5AC(Unk8033DB54 **connection, s32 index, Unk8033D5AC *status) {
    if (connection == NULL || *connection == NULL) {
        return UNK_8033FC68_2;
    }
    Unk8033DB54 *data = *connection;
    if (data->_108) {
        memset(status, 0, sizeof(*status));
        return UNK_8033FC68_SUCCESS;
    }
    if (status == NULL) {
        fn_80348458(connection, "Invalid status.");
        return UNK_8033FC68_2;
    }
    s32 count = data->_44C;
    if (index < 0 || index >= count) {
        fn_80348458(connection, "Invalid index.");
        return UNK_8033FC68_2;
    }
    Unk80345578 *profile = fn_80345C68(connection, index);
    if (profile == NULL) {
        fn_80348458(connection, "Invalid index.");
        return UNK_8033FC68_2;
    }
    Unk8033F178 *source = profile->_08;
    status->_000 = profile->_00;
    status->_004 = source->_04;
    if (source->_08 != NULL) {
        fn_80347F50(status->_008, source->_08, sizeof(status->_008));
    } else {
        status->_008[0] = '\0';
    }
    if (source->_0C != NULL) {
        fn_80347F50(status->_108, source->_0C, sizeof(status->_108));
    } else {
        status->_108[0] = '\0';
    }
    status->_208 = source->_10;
    status->_20C = source->_14;
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: index of a friend, -1 for another profile
Unk8033FC68Result fn_8033D6FC(Unk8033DB54 **connection, s32 profileId, s32 *index) {
    Unk80345578 *profile;
    if (connection == NULL || *connection == NULL) {
        return UNK_8033FC68_2;
    }
    Unk8033DB54 *data = *connection;
    if (data->_108) {
        *index = 0;
        return UNK_8033FC68_SUCCESS;
    }
    if (fn_803458D0(connection, profileId, &profile) && profile->_08 != NULL) {
        *index = profile->_08->_00;
    } else {
        *index = -1;
    }
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: whether a profile is a friend
BOOL fn_8033D794(Unk8033DB54 **connection, s32 profileId) {
    Unk80345578 *profile;
    if (connection == NULL || *connection == NULL) {
        return FALSE;
    }
    Unk8033DB54 *data = *connection;
    if (data->_108) {
        return FALSE;
    }
    if (fn_803458D0(connection, profileId, &profile) && profile->_08 != NULL) {
        return TRUE;
    }
    return FALSE;
}

// TODO Name: removes a friend
Unk8033FC68Result fn_8033D80C(Unk8033DB54 **connection, s32 profileId) {
    if (connection == NULL || *connection == NULL) {
        return UNK_8033FC68_2;
    }
    Unk8033DB54 *data = *connection;
    if (data->_108) {
        return UNK_8033FC68_SUCCESS;
    }
    if (data->_1F4 == UNK_80341390_DISCONNECTED) {
        fn_80348458(connection, "The connection has already been disconnected.");
        return UNK_8033FC68_2;
    }
    Unk8033FC68Result result = fn_8033F1A0(connection, profileId, TRUE);
    if (result != UNK_8033FC68_SUCCESS) {
        return result;
    }
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: sends a message to a friend
Unk8033FC68Result fn_8033DABC(Unk8033DB54 **connection, s32 profileId, const char *message) {
    if (connection == NULL || *connection == NULL) {
        return UNK_8033FC68_2;
    }
    Unk8033DB54 *data = *connection;
    if (data->_108) {
        return UNK_8033FC68_SUCCESS;
    }
    if (data->_1F4 == UNK_80341390_DISCONNECTED) {
        fn_80348458(connection, "The connection has already been disconnected.");
        return UNK_8033FC68_2;
    }
    if (message == NULL) {
        fn_80348458(connection, "Invalid message.");
        return UNK_8033FC68_2;
    }
    return fn_8033EED0(connection, profileId, 1, message, 0);
}

// TODO Name: frees a connection
void fn_8033DD18(Unk8033DB54 **connection) {
    Unk8033DB54 *data = *connection;
    fn_80341520(connection, TRUE);
    fn_803368CC(data->_444);
    fn_80339338(data);
    *connection = NULL;
}

// TODO Name: called by fn_8033DD88 for each profile
BOOL fn_8033DD6C(Unk8033DB54 **, Unk80345578 *profile, void *) {
    profile->_08 = NULL;
    profile->_10 = NULL;
    profile->_14 = 0;
    profile->_18 = NULL;
    return TRUE;
}

static inline void clearBuffer(Unk8033F31C *buffer) {
    buffer->mLength = 0;
    buffer->_C = 0;
    buffer->mSize = 0;
    fn_80339338(buffer->mData);
    buffer->mData = NULL;
}

// TODO Name: puts a connection back in its first state
Unk8033FC68Result fn_8033DD88(Unk8033DB54 **connection) {
    Unk8033DB54 *data = *connection;
    data->_110[0] = '\0';
    data->_12F[0] = '\0';
    data->_144[0] = '\0';
    data->_1F0 = -1;
    data->_1F4 = UNK_80341390_CLOSED;
    clearBuffer(&data->_1F8);
    data->_20C = 0;
    fn_80339338(data->_208);
    data->_208 = NULL;
    clearBuffer(&data->_210);
    clearBuffer(&data->_45C);
    clearBuffer(&data->_46C);
    data->_220 = -1;
    data->_228 = 2;
    while (data->_440 != NULL) {
        fn_8034405C(connection, data->_440);
    }
    data->_440 = NULL;
    data->_44C = 0;
    fn_80345BF0(connection, fn_8033DD6C, NULL);
    data->_19C = 0;
    data->_1A0 = 0;
    data->_198 = 0;
    data->_22C = 0;
    data->_438 = FALSE;
    data->_450 = NULL;
    data->_230 = -1;
    data->_234[0] = '\0';
    data->_334[0] = '\0';
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: does the work of a connection; id is the number of the request to wait for, or 0
Unk8033FC68Result fn_8033E1AC(Unk8033DB54 **connection, s32 id) {
    Unk8033DB54 *data = *connection;
    Unk8033FC68Result result = UNK_8033FC68_SUCCESS;
    Unk80343EDC *request;
    if (data->_1F4 == UNK_80341390_CONNECTING) {
        Unk80345CC4Bool waits;
        do {
            result = fn_80341390(connection);
            waits = result == UNK_8033FC68_SUCCESS && id != 0 && data->_1F4 == UNK_80341390_CONNECTING ?
                        UNK_80345CC4_TRUE :
                        UNK_80345CC4_FALSE;
            if (waits) {
                fn_80339024(10);
            }
        } while (waits);
        if (result != UNK_8033FC68_SUCCESS && fn_803440A8(connection, &request, 1)) {
            request->_1C = UNK_8033FC68_SERVER_ERROR;
        }
    }
    if (data->_1F4 == UNK_80341390_LOGGED_IN || data->_1F4 == UNK_80341390_CONNECTED || data->_1F4 == UNK_80341390_5) {
        if (result == UNK_8033FC68_SUCCESS) {
            result = fn_8033DEC8(connection);
        }
        if (result == UNK_8033FC68_SUCCESS) {
            result = fn_80344C7C(connection);
        }
    }
    if (result == UNK_8033FC68_SUCCESS) {
        result = fn_80347BEC(connection);
    }
    request = data->_440;
    while (request != NULL) {
        if (request->_1C != UNK_8033FC68_SUCCESS) {
            fn_80343B64(connection, request);
            Unk80343EDC *ended = request;
            request = request->_20;
            fn_8034405C(connection, ended);
        } else {
            request = request->_20;
        }
    }
    Unk8033FC68Result callResult = fn_80340000(connection, id);
    if (callResult != UNK_8033FC68_SUCCESS) {
        return callResult;
    }
    if (data->_438) {
        fn_80341520(connection, FALSE);
        fn_8033DD88(connection);
    }
    return result;
}

// TODO Name: sends a message to a profile through the server
Unk8033FC68Result fn_8033EDDC(Unk8033DB54 **connection, s32 profileId, s32 type, const char *message) {
    char text[3501];
    Unk8033DB54 *data = *connection;
    fn_80347F50(text, message, sizeof(text));
    fn_8033F4A0(connection, &data->_210, "\\bm\\");
    fn_8033F4FC(connection, &data->_210, type);
    fn_8033F4A0(connection, &data->_210, "\\sesskey\\");
    fn_8033F4FC(connection, &data->_210, data->_198);
    fn_8033F4A0(connection, &data->_210, "\\t\\");
    fn_8033F4FC(connection, &data->_210, profileId);
    fn_8033F4A0(connection, &data->_210, "\\msg\\");
    fn_8033F4A0(connection, &data->_210, text);
    fn_8033F4A0(connection, &data->_210, "\\final\\");
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: sends a message to a profile, directly if possible
Unk8033FC68Result fn_8033EED0(Unk8033DB54 **connection, s32 profileId, s32 type, const char *message, s32 arg4) {
    Unk80345578 *profile;
    Unk80344F40 *peer = fn_80344ED0(connection, profileId);
    if (peer == NULL) {
        if (!fn_803458D0(connection, profileId, &profile) || profile->_08 == NULL || profile->_08->_14 == 0) {
            if (arg4 == 0xB00) {
                return UNK_8033FC68_SOCKET_ERROR;
            }
            return fn_8033EDDC(connection, profileId, type, message);
        }
        peer = fn_80344F40(connection, profileId, TRUE);
        if (peer == NULL) {
            return UNK_8033FC68_OUT_OF_MEMORY;
        }
        if (profile->_18 == NULL) {
            Unk8033FC68Result result = fn_80345010(connection, peer);
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
        } else {
            Unk8033FC68Result result = fn_80345098(connection, peer);
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
        }
    }
    Unk8033FC68Result result = fn_80345290(connection, peer, type, message);
    if (result != UNK_8033FC68_SUCCESS) {
        return result;
    }
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: called by fn_8033F1A0 for each profile after it removed an index: lowers the indices above it
BOOL fn_8033F178(Unk8033DB54 **, Unk80345578 *profile, void *index) {
    Unk8033F178 *status = profile->_08;
    if (status != NULL && status->_00 > (s32)index) {
        status->_00--;
    }
    return TRUE;
}

// TODO Name: appends a character to a buffer
Unk8033FC68Result fn_8033F31C(Unk8033DB54 **connection, Unk8033F31C *buffer, char value) {
    int length = buffer->mLength;
    s32 size = buffer->mSize;
    char *data = buffer->mData;

    if (size == length) {
        size += BUFFER_GROWTH;
        data = (char *)fn_80339324(data, size + 1);
        if (data == NULL) {
            fn_80348458(connection, "Out of memory.");
            return UNK_8033FC68_OUT_OF_MEMORY;
        }
    }
    data[length] = value;
    data[length + 1] = '\0';
    buffer->mSize = size;
    buffer->mLength++;
    buffer->mData = data;
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: appends text to a buffer
Unk8033FC68Result fn_8033F3C4(Unk8033DB54 **connection, Unk8033F31C *buffer, const char *source, int sourceLength) {
    if (source == NULL) {
        return UNK_8033FC68_SUCCESS;
    }
    int length = buffer->mLength;
    s32 size = buffer->mSize;
    char *data = buffer->mData;

    if (size - length < sourceLength) {
        size += (sourceLength < BUFFER_GROWTH) ? BUFFER_GROWTH : sourceLength;
        data = (char *)fn_80339324(data, size + 1);
        if (data == NULL) {
            fn_80348458(connection, "Out of memory.");
            return UNK_8033FC68_OUT_OF_MEMORY;
        }
    }
    memcpy(data + length, source, sourceLength);
    data[length + sourceLength] = '\0';
    buffer->mSize = size;
    buffer->mLength += sourceLength;
    buffer->mData = data;
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: appends a string to a buffer
Unk8033FC68Result fn_8033F4A0(Unk8033DB54 **connection, Unk8033F31C *buffer, const char *string) {
    return fn_8033F3C4(connection, buffer, string, strlen(string));
}

// TODO Name: sends data. For "PR", an error does not reach the callback of fn_8033FC68
Unk8033FC68Result fn_8033F55C(
    Unk8033DB54 **connection, s32 socket, const char *data, s32 length, BOOL *closed, s32 *sent, const char *kind) {
    s32 count = fn_80337E60(socket, data, length, 0);
    if (count == -1) {
        s32 error = fn_80337FA8(socket);
        if (error != UNK_80337FA8_6 && error != UNK_80337FA8_26 && error != UNK_80337FA8_76) {
            if (kind[0] == 'P' && kind[1] == 'R') {
                return UNK_8033FC68_SOCKET_ERROR;
            }
            fn_80348408(connection, UNK_80348408_SOCKET_ERROR, "There was an error sending on a socket.");
            fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_FALSE);
            return UNK_8033FC68_SOCKET_ERROR;
        }
        *sent = 0;
        *closed = FALSE;
    } else if (count == 0) {
        *sent = 0;
        *closed = TRUE;
    } else {
        *sent = count;
        *closed = FALSE;
    }
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: sends a character to a peer, or appends it to what is to be sent
Unk8033FC68Result fn_8033F660(Unk8033DB54 **connection, Unk80344F40 *peer, char value) {
    if (peer->_2C.mLength - peer->_2C._C == 0 && fn_80335EE8(peer->_3C) == 0) {
        BOOL closed;
        s32 sent;
        Unk8033FC68Result result = fn_8033F55C(connection, peer->_08, &value, 1, &closed, &sent, "PT");
        if (result != UNK_8033FC68_SUCCESS) {
            return result;
        }
        if (sent != 0) {
            return UNK_8033FC68_SUCCESS;
        }
    }
    return fn_8033F31C(connection, &peer->_2C, value);
}

// TODO Name: sends data to a peer, and appends what is left to what is to be sent
Unk8033FC68Result fn_8033F70C(Unk8033DB54 **connection, Unk80344F40 *peer, const char *data, s32 length) {
    BOOL closed;
    s32 sent;
    s32 total = 0;
    s32 left = length;
    if (left == 0) {
        return UNK_8033FC68_SUCCESS;
    }
    if (peer->_2C.mLength - peer->_2C._C == 0 && fn_80335EE8(peer->_3C) == 0) {
        do {
            Unk8033FC68Result result = fn_8033F55C(connection, peer->_08, data + total, left, &closed, &sent, "PT");
            if (result != UNK_8033FC68_SUCCESS) {
                return result;
            }
            if (sent != 0) {
                total += sent;
                left -= sent;
            }
        } while (sent != 0 && left != 0);
    }
    if (left != 0) {
        Unk8033FC68Result result = fn_8033F3C4(connection, &peer->_2C, data + total, left);
        if (result != UNK_8033FC68_SUCCESS) {
            return result;
        }
    }
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: sends a string to a peer
Unk8033FC68Result fn_8033F7F8(Unk8033DB54 **connection, Unk80344F40 *peer, const char *string) {
    return fn_8033F70C(connection, peer, string, strlen(string));
}

// TODO Name: appends what a socket received to a buffer
Unk8033FC68Result
fn_8033F854(Unk8033DB54 **connection, s32 socket, Unk8033F31C *buffer, s32 *received, BOOL *closed, const char *) {
    char *data = buffer->mData;
    s32 length = buffer->mLength;
    s32 size = buffer->mSize;
    s32 total = 0;
    BOOL end = FALSE;
    s32 count;

    do {
        if (length + BUFFER_GROWTH > size) {
            size = length + BUFFER_GROWTH;
            data = (char *)fn_80339324(data, size + 1);
            if (data == NULL) {
                fn_80348458(connection, "Out of memory.");
                return UNK_8033FC68_OUT_OF_MEMORY;
            }
        }
        count = fn_80337DD0(socket, data + length, size - length, 0);
        if (count == -1) {
            s32 error = fn_80337FA8(socket);
            if (error != UNK_80337FA8_6 && error != UNK_80337FA8_26 && error != UNK_80337FA8_76) {
                fn_80348458(connection, "There was an error reading from a socket.");
                return UNK_8033FC68_SOCKET_ERROR;
            }
        } else if (count == 0) {
            end = TRUE;
        } else {
            length += count;
            total += count;
        }
        data[length] = '\0';
    } while (count >= 0 && !end && total < RECEIVE_LIMIT);

    buffer->mData = data;
    buffer->mLength = length;
    buffer->mSize = size;
    *received = total;
    *closed = end;
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: sends what is left of a buffer. The bytes that were sent are removed when remove is TRUE, or counted in _C
Unk8033FC68Result
fn_8033F994(Unk8033DB54 **connection, s32 socket, Unk8033F31C *buffer, BOOL *closed, BOOL remove, const char *kind) {
    BOOL end;
    s32 sent;
    s32 total = 0;
    s32 left;
    char *data;
    s32 start;
    s32 length;

    length = buffer->mLength;
    start = buffer->_C;
    data = buffer->mData;
    left = length - start;

    if (left == 0) {
        return UNK_8033FC68_SUCCESS;
    }
    do {
        Unk8033FC68Result result = fn_8033F55C(connection, socket, data + (start + total), left, &end, &sent, kind);
        if (result != UNK_8033FC68_SUCCESS) {
            return result;
        }
        if (sent != 0) {
            total += sent;
            left -= sent;
        }
    } while (sent != 0 && left != 0);

    if (remove) {
        if (total > 0) {
            memmove(data, data + total, left + 1);
            length -= total;
        }
    } else {
        start += total;
    }
    buffer->mLength = length;
    buffer->_C = start;
    if (closed != NULL) {
        *closed = end;
    }
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: finds the next message of a peer; message stays NULL when it is not complete
Unk8033FC68Result fn_8033FA94(Unk8033DB54 **, Unk8033F31C *buffer, char **message, s32 *type, s32 *length) {
    char value[16];
    *message = NULL;
    if (buffer->mLength < 5) {
        return UNK_8033FC68_SUCCESS;
    }
    char *end = strchr(buffer->mData, '\n');
    if (end != NULL) {
        if (strncmp(end - 5, "\\msg\\", 5) != 0) {
            return UNK_8033FC68_SOCKET_ERROR;
        }
        *end = '\0';
        if (!fn_8034808C(buffer->mData, "\\m\\", value, sizeof(value))) {
            return UNK_8033FC68_SOCKET_ERROR;
        }
        *type = atoi(value);
        if (!fn_8034808C(buffer->mData, "\\len\\", value, sizeof(value))) {
            return UNK_8033FC68_SOCKET_ERROR;
        }
        int count = atoi(value);
        if (buffer->mLength > (end - buffer->mData) + count + 1) {
            if (end[count + 1] != '\0') {
                return UNK_8033FC68_SOCKET_ERROR;
            }
            *message = end + 1;
            *length = count;
            buffer->_C = (end - buffer->mData) + count + 2;
        } else {
            *end = '\n';
        }
    }
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: removes the bytes of a buffer that were read
Unk8033FC68Result fn_8033FBE8(Unk8033DB54 **, Unk8033F31C *buffer) {
    if (buffer == NULL || buffer->mData == NULL || buffer->_C == 0) {
        return UNK_8033FC68_SUCCESS;
    }
    buffer->mLength -= buffer->_C;
    if (buffer->mLength != 0) {
        memmove(buffer->mData, buffer->mData + buffer->_C, buffer->mLength);
    }
    buffer->mData[buffer->mLength] = '\0';
    buffer->_C = 0;
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: prepares the call of the first function set by fn_8033CE74, with the last error
void fn_8033FC68(Unk8033DB54 **connection, Unk8033FC68Result result, Unk80345CC4Bool fatal) {
    Unk8033DB54 *data = *connection;
    if (fatal == UNK_80345CC4_TRUE) {
        data->_438 = TRUE;
    }
    Unk8033CE74 callback = data->_1A8[0];
    if (callback._0 != NULL) {
        Unk8033FC68 *error = (Unk8033FC68 *)fn_80339314(sizeof(Unk8033FC68));
        if (error != NULL) {
            error->_0 = result;
            error->_C = fatal;
            error->_4 = data->_434;
            error->_8 = data->_000;
        }
        fn_8033FD28(connection, callback, error, NULL, UNK_8033FD28_ERROR);
    }
}

// TODO Name: adds a call for fn_80340000
Unk8033FC68Result fn_8033FD28(
    Unk8033DB54 **connection, Unk8033CE74 callback, void *callData, const Unk80343EDC *request, Unk8033FD28Type type) {
    Unk8033DB54 *data = *connection;
    Unk8033FD28 *call = (Unk8033FD28 *)fn_80339314(sizeof(Unk8033FD28));
    if (call == NULL) {
        fn_80348458(connection, "Out of memory.");
        return UNK_8033FC68_OUT_OF_MEMORY;
    }
    call->_00 = callback;
    call->_08 = callData;
    if (request != NULL) {
        call->_10 = request->_18;
    } else {
        call->_10 = 0;
    }
    call->_0C = type;
    call->_14 = NULL;
    if (data->_454 == NULL) {
        data->_454 = call;
    }
    if (data->_458 != NULL) {
        data->_458->_14 = call;
    }
    data->_458 = call;
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: makes a call and frees its data
void fn_8033FDF8(Unk8033DB54 **connection, Unk8033FD28 *call) {
    call->_00._0(connection, call->_08, call->_00._4);
    if (call->_0C == UNK_8033FD28_2) {
        fn_80339338(((Unk8033E4C0 *)call->_08)->_8);
        ((Unk8033E4C0 *)call->_08)->_8 = NULL;
    } else if (call->_0C == UNK_8033FD28_11) {
        fn_80339338(((Unk8033E4C0 *)call->_08)->_8);
        ((Unk8033E4C0 *)call->_08)->_8 = NULL;
    } else if (call->_0C == UNK_8033FD28_3) {
        s32 i;
        Unk80346F10 *result = (Unk80346F10 *)call->_08;
        for (i = 0; i < result->_38; i++) {
            fn_80339338(result->_3C[i]);
            result->_3C[i] = NULL;
            fn_80339338(result->_40[i]);
            result->_40[i] = NULL;
        }
        fn_80339338(result->_3C);
        result->_3C = NULL;
        fn_80339338(result->_40);
        result->_40 = NULL;
    } else if (call->_0C == UNK_8033FD28_4) {
        Unk803471CC *result = (Unk803471CC *)call->_08;
        fn_80339338(result->_C);
        result->_C = NULL;
    } else if (call->_0C == UNK_8033FD28_7) {
        Unk8033FDF8 *result = (Unk8033FDF8 *)call->_08;
        if (result->_10 != NULL) {
            fn_80339338(result->_10);
            result->_10 = NULL;
        }
    } else if (call->_0C == UNK_8033FD28_8) {
        Unk803476CC *result = (Unk803476CC *)call->_08;
        if (result->_8 != NULL) {
            fn_80339338(result->_8);
            result->_8 = NULL;
        }
    } else if (call->_0C == UNK_8033FD28_9) {
        s32 i;
        Unk803479D8 *result = (Unk803479D8 *)call->_08;
        for (i = 0; i < result->_4; i++) {
            fn_80339338(result->_8[i]);
            result->_8[i] = NULL;
        }
        fn_80339338(result->_8);
        result->_8 = NULL;
    } else if (call->_0C == UNK_8033FD28_12) {
        fn_8033F1A0(connection, ((Unk8033E8C8 *)call->_08)->_0, FALSE);
    }
    fn_80339338(call->_08);
    call->_08 = NULL;
    fn_80339338(call);
}

// TODO Name: makes the calls that wait: those for a request and the errors, or all with id 0
Unk8033FC68Result fn_80340000(Unk8033DB54 **connection, s32 id) {
    Unk8033DB54 *data = *connection;
    Unk8033FD28 *next;
    Unk8033FD28 *first;
    Unk8033FD28 *last;
    Unk8033FD28 *following;
    Unk8033FD28 *previous;
    Unk8033FD28 *call;

    if (id != 0) {
        first = data->_454;
        last = data->_458;
        data->_454 = NULL;
        data->_458 = NULL;
        previous = NULL;
        for (call = first; call != NULL; call = next) {
            next = call->_14;
            if (call->_10 == id || call->_0C == UNK_8033FD28_ERROR) {
                if (previous != NULL) {
                    previous->_14 = next;
                } else {
                    first = next;
                }
                if (last == call) {
                    last = previous;
                }
                fn_8033FDF8(connection, call);
            } else {
                previous = call;
            }
        }
        if (data->_454 != NULL) {
            data->_458->_14 = first;
            data->_458 = last;
        } else {
            data->_454 = first;
            data->_458 = last;
        }
        return UNK_8033FC68_SUCCESS;
    }
    while (data->_454 != NULL) {
        call = data->_454;
        data->_454 = NULL;
        data->_458 = NULL;
        while (call != NULL) {
            following = call->_14;
            fn_8033FDF8(connection, call);
            call = following;
        }
    }
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: tests whether the connection to the server is made
Unk8033FC68Result fn_80341390(Unk8033DB54 **connection) {
    Unk8033DB54 *data = *connection;
    Unk80348138State state;
    Unk8033FC68Result result = fn_80348138(connection, data->_1F0, &state);
    if (result != UNK_8033FC68_SUCCESS) {
        return result;
    }
    if (state == UNK_80348138_FAILED) {
        fn_80348408(connection, UNK_80348408_REFUSED, "The server has refused the connection.");
        fn_8033FC68(connection, UNK_8033FC68_SERVER_ERROR, UNK_80345CC4_TRUE);
        return UNK_8033FC68_SERVER_ERROR;
    }
    if (state == UNK_80348138_WAITING) {
        return UNK_8033FC68_SUCCESS;
    }
    data->_1F4 = UNK_80341390_CONNECTED;
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: called by fn_80341520 for each profile: clears it, or removes it and returns FALSE
BOOL fn_80341430(Unk8033DB54 **connection, Unk80345578 *profile, void *) {
    Unk8033DB54 *data = *connection;
    if (profile->_08 != NULL && !data->_104) {
        fn_80339338(profile->_08->_08);
        profile->_08->_08 = NULL;
        fn_80339338(profile->_08->_0C);
        profile->_08->_0C = NULL;
        fn_80339338(profile->_08);
        profile->_08 = NULL;
    }
    fn_80339338(profile->_10);
    profile->_10 = NULL;
    fn_80339338(profile->_18);
    profile->_18 = NULL;
    profile->_14 = 0;
    if (profile->_0C == NULL || (data->_104 == TRUE && profile->_08 == NULL)) {
        fn_80345AB0(connection, profile);
        return FALSE;
    }
    return TRUE;
}

// TODO Name: closes the connection to the server and frees what depends on it; tell sends "\logout\" first
void fn_80341520(Unk8033DB54 **connection, BOOL tell) {
    Unk8033DB54 *data = *connection;
    if (data->_1F4 == UNK_80341390_DISCONNECTED) {
        return;
    }
    if (data->_1F4 != UNK_80341390_CLOSED) {
        BOOL closed;
        if (tell && data->_1F4 == UNK_80341390_LOGGED_IN) {
            fn_8033F4A0(connection, &data->_210, "\\logout\\\\sesskey\\");
            fn_8033F4FC(connection, &data->_210, data->_198);
            fn_8033F4A0(connection, &data->_210, "\\final\\");
        }
        fn_8033F994(connection, data->_1F0, &data->_210, &closed, TRUE, "CM");
        if (data->_1F0 != -1) {
            fn_80337C30(data->_1F0, 2);
            fn_80337BFC(data->_1F0);
            data->_1F0 = -1;
        }
        if (data->_220 != -1) {
            fn_80337C30(data->_220, 2);
            fn_80337BFC(data->_220);
            data->_220 = -1;
        }
        data->_1F4 = UNK_80341390_DISCONNECTED;
        data->_19C = 0;
        data->_1A0 = 0;
    }
    fn_80339338(data->_1F8.mData);
    data->_1F8.mData = NULL;
    fn_80339338(data->_208);
    data->_208 = NULL;
    fn_80339338(data->_210.mData);
    data->_210.mData = NULL;
    fn_80339338(data->_45C.mData);
    data->_45C.mData = NULL;
    fn_80339338(data->_46C.mData);
    data->_46C.mData = NULL;
    while (data->_440 != NULL) {
        fn_8034405C(connection, data->_440);
    }
    data->_440 = NULL;
    Unk80344F40 *peer = data->_450;
    while (peer != NULL) {
        Unk80344F40 *freed = peer;
        peer = peer->_40;
        fn_80344AEC(connection, freed);
    }
    data->_450 = NULL;
    while (!fn_80345BF0(connection, fn_80341430, NULL)) {}
}

// TODO Name: whether a day, a month and a year are a date from 1900 to 6 June 2079, or are all 0. The day may also be 0
// alone, or with the month
BOOL fn_803416CC(s32 day, s32 month, s32 year) {
    if (day == 0 && month == 0 && year == 0) {
        return TRUE;
    }
    if (day < 0 || month < 0 || year < 0) {
        return FALSE;
    }
    switch (month) {
        case 0:
            if (day != 0) {
                return FALSE;
            }
            break;
        case 1:
        case 3:
        case 5:
        case 7:
        case 8:
        case 10:
        case 12:
            if (day > 31) {
                return FALSE;
            }
            break;
        case 4:
        case 6:
        case 9:
        case 11:
            if (day > 30) {
                return FALSE;
            }
            break;
        case 2:
            if ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0) {
                if (day > 29) {
                    return FALSE;
                }
            } else if (day > 28) {
                return FALSE;
            }
            break;
        default: return FALSE;
    }
    if (year < 1900) {
        return FALSE;
    }
    if (year > 2079) {
        return FALSE;
    }
    if (year == 2079) {
        if (month > 6) {
            return FALSE;
        }
        if (month == 6 && day > 6) {
            return FALSE;
        }
    }
    return TRUE;
}

// TODO Name: copies what is known about a profile to the answer to a request of type UNK_80343EDC_PROFILE
void fn_80341830(const Unk80343A90 *source, Unk80343854 *destination) {
    if (source->_00 != NULL) {
        fn_80347F50(destination->_008, source->_00, sizeof(destination->_008));
    } else {
        destination->_008[0] = '\0';
    }
    if (source->_04 != NULL) {
        fn_80347F50(destination->_027, source->_04, sizeof(destination->_027));
    } else {
        destination->_027[0] = '\0';
    }
    if (source->_08 != NULL) {
        fn_80347F50(destination->_03C, source->_08, sizeof(destination->_03C));
    } else {
        destination->_03C[0] = '\0';
    }
    if (source->_0C != NULL) {
        fn_80347F50(destination->_06F, source->_0C, sizeof(destination->_06F));
    } else {
        destination->_06F[0] = '\0';
    }
    if (source->_10 != NULL) {
        fn_80347F50(destination->_08E, source->_10, sizeof(destination->_08E));
    } else {
        destination->_08E[0] = '\0';
    }
    if (source->_14 != NULL) {
        fn_80347F50(destination->_0AD, source->_14, sizeof(destination->_0AD));
    } else {
        destination->_0AD[0] = '\0';
    }
    destination->_0FC = source->_18;
    fn_80347F50(destination->_100, source->_1C, sizeof(destination->_100));
    fn_80347F50(destination->_10B, source->_27, sizeof(destination->_10B));
    destination->_110 = source->_2C;
    destination->_114 = source->_30;
    if (source->_34 != NULL) {
        fn_80347F50(destination->_118, source->_34, sizeof(destination->_118));
    } else {
        destination->_118[0] = '\0';
    }
    destination->_198 = source->_B4;
    destination->_19C = source->_B8;
    destination->_1A0 = source->_BC;
    destination->_1A4 = source->_C0;
    destination->_1A8 = source->_C4;
    if (source->_C8 != NULL) {
        fn_80347F50(destination->_1AC, source->_C8, sizeof(destination->_1AC));
    } else {
        destination->_1AC[0] = '\0';
    }
    destination->_0FC = source->_18;
    destination->_110 = source->_2C;
    destination->_114 = source->_30;
    destination->_198 = source->_B4;
    destination->_19C = source->_B8;
    destination->_1A0 = source->_BC;
    destination->_1A4 = source->_C0;
    destination->_1A8 = source->_C4;
    destination->_1E0 = source->_CC;
    destination->_1E4 = source->_D0;
    destination->_1E8 = source->_D4;
    destination->_1EC = source->_D8;
    destination->_1F0 = source->_DC;
    destination->_1F4 = source->_E0;
    destination->_1F8 = source->_E4;
    destination->_1FC = source->_E8;
    destination->_200 = source->_EC;
}

// TODO Name: asks for a profile
Unk8033FC68Result fn_80343790(Unk8033DB54 **connection, s32 profileId, s32 id) {
    Unk8033DB54 *data = *connection;
    fn_8033F4A0(connection, &data->_210, "\\getprofile\\\\sesskey\\");
    fn_8033F4FC(connection, &data->_210, data->_198);
    fn_8033F4A0(connection, &data->_210, "\\profileid\\");
    fn_8033F4FC(connection, &data->_210, profileId);
    fn_8033F4A0(connection, &data->_210, "\\id\\");
    fn_8033F4FC(connection, &data->_210, id);
    fn_8033F4A0(connection, &data->_210, "\\final\\");
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: frees what "\pi\" gave about a profile
void fn_80343A90(Unk80345578 *profile) {
    if (profile->_0C == NULL) {
        return;
    }
    fn_80339338(profile->_0C->_00);
    profile->_0C->_00 = NULL;
    fn_80339338(profile->_0C->_04);
    profile->_0C->_04 = NULL;
    fn_80339338(profile->_0C->_08);
    profile->_0C->_08 = NULL;
    fn_80339338(profile->_0C->_0C);
    profile->_0C->_0C = NULL;
    fn_80339338(profile->_0C->_10);
    profile->_0C->_10 = NULL;
    fn_80339338(profile->_0C->_14);
    profile->_0C->_14 = NULL;
    fn_80339338(profile->_0C->_C8);
    profile->_0C->_C8 = NULL;
    fn_80339338(profile->_0C);
    profile->_0C = NULL;
}

// TODO Name: prepares the call of a request that failed
Unk8033FC68Result fn_80343B64(Unk8033DB54 **connection, const Unk80343EDC *request) {
    Unk8033DB54 *data = *connection;
    Unk8033CE74 callback = request->_0C;

    if (callback._0 != NULL) {
        switch (request->_00) {
            case UNK_80343EDC_LOGIN: {
                Unk80340D04 *result = (Unk80340D04 *)fn_80339314(sizeof(Unk80340D04));
                if (result == NULL) {
                    fn_80348458(connection, "Out of memory.");
                    return UNK_8033FC68_OUT_OF_MEMORY;
                }
                memset(result, 0, sizeof(Unk80340D04));
                result->_00 = request->_1C;
                if (data->_434 == UNK_80348408_201) {
                    result->_04 = data->_1A0;
                    data->_1A0 = 0;
                }
                Unk8033FC68Result queued = fn_8033FD28(connection, callback, result, request, UNK_8033FD28_NOTHING);
                if (queued != UNK_8033FC68_SUCCESS) {
                    return queued;
                }
                break;
            }
            case UNK_80343EDC_NPR: {
                Unk80345674 *result = (Unk80345674 *)fn_80339314(sizeof(Unk80345674));
                if (result == NULL) {
                    fn_80348458(connection, "Out of memory.");
                    return UNK_8033FC68_OUT_OF_MEMORY;
                }
                memset(result, 0, sizeof(Unk80345674));
                result->_0 = request->_1C;
                Unk8033FC68Result queued = fn_8033FD28(connection, callback, result, request, UNK_8033FD28_NOTHING);
                if (queued != UNK_8033FC68_SUCCESS) {
                    return queued;
                }
                break;
            }
            case UNK_80343EDC_DPR: {
                Unk80345674 *result = (Unk80345674 *)fn_80339314(sizeof(Unk80345674));
                if (result == NULL) {
                    fn_80348458(connection, "Out of memory.");
                    return UNK_8033FC68_OUT_OF_MEMORY;
                }
                memset(result, 0, sizeof(Unk80345674));
                result->_0 = request->_1C;
                Unk8033FC68Result queued = fn_8033FD28(connection, callback, result, request, UNK_8033FD28_NOTHING);
                if (queued != UNK_8033FC68_SUCCESS) {
                    return queued;
                }
                break;
            }
            case UNK_80343EDC_PROFILE: {
                Unk80343854 *result = (Unk80343854 *)fn_80339314(sizeof(Unk80343854));
                if (result == NULL) {
                    fn_80348458(connection, "Out of memory.");
                    return UNK_8033FC68_OUT_OF_MEMORY;
                }
                memset(result, 0, sizeof(Unk80343854));
                result->_000 = request->_1C;
                Unk8033FC68Result queued = fn_8033FD28(connection, callback, result, request, UNK_8033FD28_NOTHING);
                if (queued != UNK_8033FC68_SUCCESS) {
                    return queued;
                }
                break;
            }
            case UNK_80343EDC_SEARCH: {
                Unk803471CC *result = (Unk803471CC *)fn_80339314(sizeof(Unk803471CC));
                if (result == NULL) {
                    fn_80348458(connection, "Out of memory.");
                    return UNK_8033FC68_OUT_OF_MEMORY;
                }
                memset(result, 0, sizeof(Unk803471CC));
                result->_0 = request->_1C;
                result->_C = NULL;
                Unk8033FC68Result queued = fn_8033FD28(connection, callback, result, request, UNK_8033FD28_NOTHING);
                if (queued != UNK_8033FC68_SUCCESS) {
                    return queued;
                }
                break;
            }
            case UNK_80343EDC_RN: {
                Unk80347E24 *result = (Unk80347E24 *)fn_80339314(sizeof(Unk80347E24));
                if (result == NULL) {
                    fn_80348458(connection, "Out of memory.");
                    return UNK_8033FC68_OUT_OF_MEMORY;
                }
                memset(result, 0, sizeof(Unk80347E24));
                result->_0 = request->_1C;
                Unk8033FC68Result queued = fn_8033FD28(connection, callback, result, request, UNK_8033FD28_NOTHING);
                if (queued != UNK_8033FC68_SUCCESS) {
                    return queued;
                }
                break;
            }
        }
    }
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: adds a request
Unk8033FC68Result fn_80343EDC(Unk8033DB54 **connection,
                              Unk80343EDCType type,
                              void *requestData,
                              Unk80343EDC **request,
                              BOOL wait,
                              Unk8033CE74Callback callback,
                              void *param) {
    Unk8033DB54 *data = *connection;
    Unk80343EDC *created = (Unk80343EDC *)fn_80339314(sizeof(Unk80343EDC));
    if (created == NULL) {
        fn_80348458(connection, "Out of memory.");
        return UNK_8033FC68_OUT_OF_MEMORY;
    }
    created->_00 = type;
    created->_04 = requestData;
    created->_08 = wait;
    created->_14 = 0;
    if (type == UNK_80343EDC_LOGIN) {
        created->_18 = 1;
    } else {
        created->_18 = data->_228++;
        if (data->_228 < 2) {
            data->_228 = 2;
        }
    }
    created->_1C = UNK_8033FC68_SUCCESS;
    created->_0C._0 = callback;
    created->_0C._4 = param;
    created->_20 = data->_440;
    data->_440 = created;
    *request = created;
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: frees a request
void fn_80343FBC(Unk8033DB54 **connection, Unk80343EDC *request) {
    Unk8033DB54 *data = *connection;
    if (request->_00 == UNK_80343EDC_SEARCH) {
        Unk80345EE4 *search = (Unk80345EE4 *)request->_04;
        data->_22C--;
        fn_80337C30(search->_004, 2);
        fn_80337BFC(search->_004);
        fn_80339338(search->_018.mData);
        search->_018.mData = NULL;
        fn_80339338(search->_008.mData);
        search->_008.mData = NULL;
    }
    fn_80339338(request->_04);
    request->_04 = NULL;
    fn_80339338(request);
}

// TODO Name: removes a request and frees it
void fn_8034405C(Unk8033DB54 **connection, Unk80343EDC *request) {
    Unk8033DB54 *data = *connection;
    Unk80343EDC *current;
    Unk80343EDC *previous = NULL;
    for (current = data->_440; current != NULL; current = current->_20) {
        if (current == request) {
            if (previous == NULL) {
                data->_440 = current->_20;
            } else {
                previous->_20 = request->_20;
            }
            fn_80343FBC(connection, request);
            return;
        }
        previous = current;
    }
}

// TODO Name: finds a request by its number
BOOL fn_803440A8(Unk8033DB54 **connection, Unk80343EDC **request, s32 id) {
    for (Unk80343EDC *current = (*connection)->_440; current != NULL; current = current->_20) {
        if (current->_18 == id) {
            if (request != NULL) {
                *request = current;
            }
            return TRUE;
        }
    }
    if (request != NULL) {
        *request = NULL;
    }
    return FALSE;
}

// TODO Name: whether a request other than a search is to be waited for
BOOL fn_803440F8(Unk8033DB54 **connection) {
    for (Unk80343EDC *current = (*connection)->_440; current != NULL; current = current->_20) {
        if (current->_08 && current->_00 != UNK_80343EDC_SEARCH) {
            return TRUE;
        }
    }
    return FALSE;
}

// TODO Name: reads the answer to a request
Unk8033FC68Result fn_80344138(Unk8033DB54 **connection, Unk80343EDC *request, const char *text) {
    Unk8033FC68Result result = UNK_8033FC68_SUCCESS;
    switch (request->_00) {
        case UNK_80343EDC_LOGIN:   result = fn_80340D04(connection, request, text); break;
        case UNK_80343EDC_NPR:     result = fn_80345674(connection, request, text); break;
        case UNK_80343EDC_DPR:     result = fn_80345924(connection, request, text); break;
        case UNK_80343EDC_PROFILE: result = fn_80341A6C(connection, request, text); break;
        case UNK_80343EDC_RN:      result = fn_80347E24(connection, request, text); break;
        case UNK_80343EDC_SEARCH:  break;
    }
    if (result != UNK_8033FC68_SUCCESS) {
        request->_1C = result;
    }
    return result;
}

// TODO Name: reads the first message of a peer that connected: checks its signature and answers
Unk8033FC68Result fn_80344544(Unk8033DB54 **connection, Unk80344F40 *peer) {
    char text[0x100];
    char signature[33];
    char digest[33];
    char nick[31];
    char number[16];
    s32 received;
    BOOL closed;
    s32 profileId;
    char *end;
    Unk8033DB54 *data = *connection;
    Unk8033FC68Result result = fn_8033F854(connection, peer->_08, &peer->_1C, &received, &closed, "PR");

    if (result != UNK_8033FC68_SUCCESS) {
        return result;
    }
    if (closed) {
        peer->_00 = UNK_80344F40_CLOSED;
        return UNK_8033FC68_SUCCESS;
    }
    end = strstr(peer->_1C.mData, "\\final\\");
    if (end != NULL) {
        *end = '\0';
        if (strncmp(peer->_1C.mData, "\\auth\\", 6) == 0) {
            if (!fn_8034808C(peer->_1C.mData, "\\pid\\", number, sizeof(number))) {
                peer->_00 = UNK_80344F40_CLOSED;
                return UNK_8033FC68_SUCCESS;
            }
            profileId = atoi(number);
            if (!fn_8034808C(peer->_1C.mData, "\\nick\\", nick, sizeof(nick))) {
                peer->_00 = UNK_80344F40_CLOSED;
                return UNK_8033FC68_SUCCESS;
            }
            if (!fn_8034808C(peer->_1C.mData, "\\sig\\", signature, sizeof(signature))) {
                peer->_00 = UNK_80344F40_CLOSED;
                return UNK_8033FC68_SUCCESS;
            }
            sprintf(text, "%s%d%d", data->_177, data->_1A0, profileId);
            fn_80337A0C(text, strlen(text), digest);
            if (strcmp(signature, digest) != 0) {
                fn_8033F4A0(connection, &peer->_2C, "\\anack\\");
                fn_8033F4A0(connection, &peer->_2C, "\\final\\");
                peer->_00 = UNK_80344F40_CLOSED;
                return UNK_8033FC68_SUCCESS;
            }
            fn_8033F4A0(connection, &peer->_2C, "\\aack\\");
            fn_8033F4A0(connection, &peer->_2C, "\\final\\");
            peer->_0C = profileId;
            peer->_00 = UNK_80344F40_OPEN;
        } else {
            peer->_00 = UNK_80344F40_CLOSED;
            return UNK_8033FC68_SUCCESS;
        }
        peer->_1C.mLength = 0;
    }
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: closes the connection to a peer and frees it
void fn_80344AEC(Unk8033DB54 **, Unk80344F40 *peer) {
    fn_80337C30(peer->_08, 2);
    fn_80337BFC(peer->_08);
    fn_80339338(peer->_1C.mData);
    peer->_1C.mData = NULL;
    fn_80339338(peer->_2C.mData);
    peer->_2C.mData = NULL;
    if (peer->_3C != NULL) {
        fn_80335E54(peer->_3C);
        peer->_3C = NULL;
    }
    fn_80339338(peer);
}

// TODO Name: finds the open connection to a profile
Unk80344F40 *fn_80344ED0(Unk8033DB54 **connection, s32 profileId) {
    for (Unk80344F40 *peer = (*connection)->_450; peer != NULL; peer = peer->_40) {
        if (peer->_0C == profileId && peer->_00 == UNK_80344F40_OPEN) {
            return peer;
        }
    }
    return NULL;
}

// TODO Name: called by fn_80335E54 and fn_80336270 for each message to a peer
void fn_80344F08(void *element) {
    Unk80345290 *message = (Unk80345290 *)element;
    fn_80339338(message->_00.mData);
    message->_00.mData = NULL;
}

// TODO Name: adds a connection to a peer
Unk80344F40 *fn_80344F40(Unk8033DB54 **connection, s32 profileId, BOOL here) {
    Unk80344F40 *peer;
    Unk8033DB54 *data = *connection;
    peer = (Unk80344F40 *)fn_80339314(sizeof(Unk80344F40));
    if (peer == NULL) {
        return NULL;
    }
    memset(peer, 0, sizeof(Unk80344F40));
    peer->_00 = UNK_80344F40_CREATED;
    peer->_04 = here;
    peer->_08 = -1;
    peer->_0C = profileId;
    peer->_10 = fn_80338B08(NULL) + PEER_TIME_LIMIT;
    peer->_40 = data->_450;
    peer->_3C = fn_80335DB8(sizeof(Unk80345290), 0, fn_80344F08);
    data->_450 = peer;
    return peer;
}

// TODO Name: asks for the profile of a peer
Unk8033FC68Result fn_80345010(Unk8033DB54 **connection, Unk80344F40 *peer) {
    Unk80343EDC *request;
    Unk8033FC68Result result = fn_80343EDC(connection, UNK_80343EDC_PROFILE, NULL, &request, FALSE, NULL, NULL);
    if (result != UNK_8033FC68_SUCCESS) {
        return result;
    }
    result = fn_80343790(connection, peer->_0C, request->_18);
    if (result != UNK_8033FC68_SUCCESS) {
        return result;
    }
    peer->_00 = UNK_80344F40_PROFILE_REQUESTED;
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: adds a message to the array of a peer
Unk8033FC68Result fn_80345290(Unk8033DB54 **connection, Unk80344F40 *peer, s32 type, const char *text) {
    Unk80345290 message;
    s32 length = strlen(text);
    memset(&message, 0, sizeof(message));
    message._10 = type;
    Unk8033FC68Result result = fn_8033F4A0(connection, &message._00, "\\m\\");
    if (result != UNK_8033FC68_SUCCESS) {
        return result;
    }
    result = fn_8033F4FC(connection, &message._00, type);
    if (result != UNK_8033FC68_SUCCESS) {
        return result;
    }
    result = fn_8033F4A0(connection, &message._00, "\\len\\");
    if (result != UNK_8033FC68_SUCCESS) {
        return result;
    }
    result = fn_8033F4FC(connection, &message._00, length);
    if (result != UNK_8033FC68_SUCCESS) {
        return result;
    }
    result = fn_8033F4A0(connection, &message._00, "\\msg\\\n");
    if (result != UNK_8033FC68_SUCCESS) {
        return result;
    }
    message._14 = message._00.mLength;
    result = fn_8033F3C4(connection, &message._00, text, length);
    if (result != UNK_8033FC68_SUCCESS) {
        return result;
    }
    result = fn_8033F31C(connection, &message._00, '\0');
    if (result != UNK_8033FC68_SUCCESS) {
        return result;
    }
    fn_80335F20(peer->_3C, &message);
    peer->_10 = fn_80338B08(NULL) + PEER_TIME_LIMIT;
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: sends a header with "\xfer\" to a peer
Unk8033FC68Result fn_803453EC(Unk8033DB54 **connection, Unk80344F40 *peer, s32 type, const Unk80347D3C *transfer) {
    char text[64];
    sprintf(text, "\\m\\%d\\xfer\\%d %u %u", type, transfer->_0, transfer->_4, transfer->_8);
    return fn_8033F7F8(connection, peer, text);
}

// TODO Name: sends the end of a header and the text of the message; a length of -1 stands for the length of the string
Unk8033FC68Result fn_80345454(Unk8033DB54 **connection, Unk80344F40 *peer, const char *text, s32 length) {
    char header[32];
    if (text == NULL) {
        text = "";
    }
    if (length == -1) {
        length = strlen(text);
    }
    sprintf(header, "\\len\\%d\\msg\\\n", length);
    Unk8033FC68Result result = fn_8033F7F8(connection, peer, header);
    if (result != UNK_8033FC68_SUCCESS) {
        return result;
    }
    result = fn_8033F70C(connection, peer, text, length);
    if (result != UNK_8033FC68_SUCCESS) {
        return result;
    }
    result = fn_8033F660(connection, peer, '\0');
    if (result != UNK_8033FC68_SUCCESS) {
        return result;
    }
    peer->_10 = fn_80338B08(NULL) + PEER_TIME_LIMIT;
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: hash of a profile
s32 fn_80345554(const void *element, s32 bucketCount) {
    return ((const Unk80345578 *)element)->_00 % bucketCount;
}

// TODO Name: compares the ids of two profiles
int fn_80345568(const void *element0, const void *element1) {
    return ((const Unk80345578 *)element0)->_00 - ((const Unk80345578 *)element1)->_00;
}

// TODO Name: frees the members of a profile
void fn_80345578(void *element) {
    Unk80345578 *profile = (Unk80345578 *)element;
    if (profile->_08 != NULL) {
        fn_80339338(profile->_08->_08);
        profile->_08->_08 = NULL;
        fn_80339338(profile->_08->_0C);
        profile->_08->_0C = NULL;
        fn_80339338(profile->_08);
        profile->_08 = NULL;
    }
    fn_80343A90(profile);
    fn_80339338(profile->_10);
    profile->_10 = NULL;
    fn_80339338(profile->_18);
    profile->_18 = NULL;
}

// TODO Name: makes the table of the profiles
BOOL fn_8034560C(Unk8033DB54 **connection) {
    Unk8033DB54 *data = *connection;
    data->_44C = 0;
    data->_448 = 0;
    data->_444 = fn_8033680C(sizeof(Unk80345578), 32, fn_80345554, fn_80345568, fn_80345578);
    return data->_444 != NULL;
}

// Shared by the functions below that look for a profile by its id.
static inline Unk80345578 *findProfile(Unk8033DB54 **connection, s32 profileId) {
    Unk8033DB54 *data = *connection;
    Unk80345578 key;
    key._00 = profileId;
    return (Unk80345578 *)fn_80336B1C(data->_444, &key);
}

// TODO Name: finds a profile, or adds it
Unk80345578 *fn_803457FC(Unk8033DB54 **connection, s32 profileId) {
    Unk8033DB54 *data = *connection;
    if (profileId <= 0) {
        return NULL;
    }
    Unk80345578 *profile = findProfile(connection, profileId);
    if (profile != NULL) {
        return profile;
    }
    Unk80345578 created;
    memset(&created, 0, sizeof(created));
    created._00 = profileId;
    created._04 = 0;
    created._0C = NULL;
    created._10 = NULL;
    created._18 = NULL;
    created._14 = 0;
    fn_803369D0(data->_444, &created);
    data->_448++;
    profile = findProfile(connection, profileId);
    if (profile != NULL) {
        return profile;
    }
    return NULL;
}

// TODO Name: finds a profile
BOOL fn_803458D0(Unk8033DB54 **connection, s32 profileId, Unk80345578 **profile) {
    Unk80345578 *found = findProfile(connection, profileId);
    if (profile != NULL) {
        *profile = found;
    }
    return found != NULL;
}

// TODO Name: reads the answer "\dpr\"
Unk8033FC68Result fn_80345924(Unk8033DB54 **connection, Unk80343EDC *request, const char *text) {
    Unk8033DB54 *data = *connection;
    if (fn_80347F94(connection, text, TRUE)) {
        return UNK_8033FC68_SERVER_ERROR;
    }
    if (strncmp(text, "\\dpr\\", 5) != 0) {
        fn_80348408(connection, UNK_80348408_UNEXPECTED_DATA, "Unexpected data was received from the server.");
        fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
        return UNK_8033FC68_SOCKET_ERROR;
    }
    Unk8033CE74 callback = request->_0C;
    if (callback._0 != NULL) {
        Unk80345674 *result = (Unk80345674 *)fn_80339314(sizeof(Unk80345674));
        if (result == NULL) {
            fn_80348458(connection, "Out of memory.");
            return UNK_8033FC68_OUT_OF_MEMORY;
        }
        result->_4 = data->_1A0;
        result->_0 = UNK_8033FC68_SUCCESS;
        Unk8033FC68Result queued = fn_8033FD28(connection, callback, result, request, UNK_8033FD28_NOTHING);
        if (queued != UNK_8033FC68_SUCCESS) {
            return queued;
        }
    }
    fn_8034405C(connection, request);
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: removes a profile by its id
void fn_80345A64(Unk8033DB54 **connection, s32 profileId) {
    Unk8033DB54 *data = *connection;
    Unk80345578 *profile = findProfile(connection, profileId);
    if (profile != NULL) {
        fn_80336A78(data->_444, profile);
    }
}

// TODO Name: removes a profile
void fn_80345AB0(Unk8033DB54 **connection, Unk80345578 *profile) {
    fn_80336A78((*connection)->_444, profile);
}

// TODO Name: called by fn_80345B48 for each profile; FALSE when two strings are those of the profile
BOOL fn_80345ABC(Unk8033DB54 **, Unk80345578 *profile, void *param) {
    Unk80345ABC *search = (Unk80345ABC *)param;
    Unk80343A90 *info = profile->_0C;
    if (info != NULL && strcmp(search->_0, info->_00) == 0 && strcmp(search->_4, info->_08) == 0) {
        *search->_8 = profile;
        search->_C = TRUE;
        return FALSE;
    }
    return TRUE;
}

// TODO Name: called by fn_80336C28 for each profile
BOOL fn_80345BD0(void *element, void *param) {
    Unk80345BD0 *call = (Unk80345BD0 *)param;
    return call->_4(call->_0, (Unk80345578 *)element, call->_8);
}

// TODO Name: calls a function for each profile until it returns FALSE; TRUE when it never does
BOOL fn_80345BF0(Unk8033DB54 **connection, Unk80345BF0Callback callback, void *param) {
    Unk8033DB54 *data = *connection;
    Unk80345BD0 call;
    call._0 = connection;
    call._4 = callback;
    call._8 = param;
    return fn_80336C28(data->_444, fn_80345BD0, &call) == NULL;
}

// TODO Name: called by fn_80345C68 for each profile; FALSE when the index is that of the profile
BOOL fn_80345C38(Unk8033DB54 **, Unk80345578 *profile, void *param) {
    Unk80345C38 *search = (Unk80345C38 *)param;
    if (profile->_08 != NULL && search->_0 == profile->_08->_00) {
        search->_4 = profile;
        return FALSE;
    }
    return TRUE;
}

// TODO Name: whether nothing is known about a profile but its id
Unk80345CC4Bool fn_80345CC4(const Unk80345578 *profile) {
    return (profile != NULL && profile->_0C == NULL && profile->_08 == NULL && profile->_18 == NULL &&
            profile->_10 == NULL) ?
               UNK_80345CC4_TRUE :
               UNK_80345CC4_FALSE;
}

// TODO Name: allocates the data of a search
Unk8033FC68Result fn_80345EE4(Unk8033DB54 **connection, Unk80345EE4 **search, Unk80345EE4Type type) {
    Unk80345EE4 *created = (Unk80345EE4 *)fn_80339314(sizeof(Unk80345EE4));
    if (created == NULL) {
        fn_80348458(connection, "Out of memory.");
        return UNK_8033FC68_OUT_OF_MEMORY;
    }
    memset(created, 0, sizeof(Unk80345EE4));
    created->_000 = type;
    created->_004 = -1;
    created->_008.mData = NULL;
    created->_008.mLength = 0;
    created->_008._C = 0;
    created->_008.mSize = 0;
    created->_018.mLength = 0;
    created->_018._C = 0;
    created->_018.mSize = 0x1000;
    created->_018.mData = (char *)fn_80339314(created->_018.mSize + 1);
    if (created->_018.mData == NULL) {
        fn_80348458(connection, "Out of memory.");
        return UNK_8033FC68_OUT_OF_MEMORY;
    }
    created->_140 = FALSE;
    created->_144 = FALSE;
    *search = created;
    return UNK_8033FC68_SUCCESS;
}

// Makes the request of a search and starts its connection.
static inline Unk8033FC68Result
startSearch(Unk8033DB54 **connection, Unk80345EE4 *search, BOOL wait, Unk8033CE74Callback callback, void *param) {
    Unk8033DB54 *data = *connection;
    Unk80343EDC *request;
    Unk8033FC68Result result;

    data->_22C++;
    result = fn_80343EDC(connection, UNK_80343EDC_SEARCH, search, &request, wait, callback, param);
    if (result != UNK_8033FC68_SUCCESS) {
        return result;
    }
    result = fn_80345D14(connection, request);
    if (result != UNK_8033FC68_SUCCESS) {
        return result;
    }
    if (request->_08) {
        result = fn_8033E1AC(connection, request->_18);
        if (result != UNK_8033FC68_SUCCESS) {
            return result;
        }
    }
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: starts a search of type UNK_80345EE4_SEARCH
Unk8033FC68Result fn_80345FD0(Unk8033DB54 **connection,
                              const char *arg1,
                              const char *arg2,
                              const char *arg3,
                              const char *arg4,
                              const char *arg5,
                              s32 arg6,
                              s32 arg7,
                              BOOL wait,
                              Unk8033CE74Callback callback,
                              void *param) {
    Unk80345EE4 *search;
    Unk8033FC68Result result;

    if ((arg1 == NULL || arg1[0] == '\0') && (arg3 == NULL || arg3[0] == '\0') && (arg4 == NULL || arg4[0] == '\0') &&
        (arg5 == NULL || arg5[0] == '\0') && arg6 == 0 && (arg2 == NULL || arg2[0] == '\0')) {
        fn_80348458(connection, "No search criteria.");
        return UNK_8033FC68_2;
    }
    result = fn_80345EE4(connection, &search, UNK_80345EE4_SEARCH);
    if (result != UNK_8033FC68_SUCCESS) {
        return result;
    }
    if (arg1 == NULL) {
        search->_028[0] = '\0';
    } else {
        fn_80347F50(search->_028, arg1, sizeof(search->_028));
    }
    if (arg2 == NULL) {
        search->_047[0] = '\0';
    } else {
        fn_80347F50(search->_047, arg2, sizeof(search->_047));
    }
    if (arg3 == NULL) {
        search->_05C[0] = '\0';
    } else {
        fn_80347F50(search->_05C, arg3, sizeof(search->_05C));
    }
    fn_80338F74(search->_05C);
    if (arg4 == NULL) {
        search->_08F[0] = '\0';
    } else {
        fn_80347F50(search->_08F, arg4, sizeof(search->_08F));
    }
    if (arg5 == NULL) {
        search->_0AE[0] = '\0';
    } else {
        fn_80347F50(search->_0AE, arg5, sizeof(search->_0AE));
    }
    search->_134 = arg6;
    if (arg7 < 0) {
        arg7 = 0;
    }
    search->_138 = arg7;
    result = startSearch(connection, search, wait, callback, param);
    if (result != UNK_8033FC68_SUCCESS) {
        return result;
    }
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: handles the searches, and frees those that ended
Unk8033FC68Result fn_80347BEC(Unk8033DB54 **connection) {
    s32 i;
    Unk80343EDC **searches;
    s32 count = 0;
    Unk80343EDC *request;
    Unk8033DB54 *data = *connection;

    if (data->_22C > 0) {
        searches = (Unk80343EDC **)fn_80339314(data->_22C * sizeof(Unk80343EDC *));
        if (searches == NULL) {
            fn_80348458(connection, "Out of memory.");
            return UNK_8033FC68_OUT_OF_MEMORY;
        }
        for (request = data->_440; request != NULL; request = request->_20) {
            if (request->_00 == UNK_80343EDC_SEARCH && request->_14 != 5 && !((Unk80345EE4 *)request->_04)->_140) {
                searches[count++] = request;
                ((Unk80345EE4 *)request->_04)->_140 = TRUE;
            }
        }
        for (i = 0; i < count; i++) {
            Unk8033FC68Result result = fn_80346260(connection, searches[i]);
            if (result != UNK_8033FC68_SUCCESS) {
                searches[i]->_1C = result;
            }
        }
        for (i = 0; i < count; i++) {
            Unk80345EE4 *search = (Unk80345EE4 *)searches[i]->_04;
            search->_140 = FALSE;
            if (search->_144) {
                fn_8034405C(connection, searches[i]);
            }
        }
        fn_80339338(searches);
    }
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: answers a message with "\xfer\": sends a header with the same numbers and an empty text
void fn_80347D3C(Unk8033DB54 **connection, Unk80344F40 *peer, s32, const char *text, const char *, s32) {
    char value[64];
    Unk80347D3C transfer;
    if (fn_8034808C(text, "\\xfer\\", value, sizeof(value)) &&
        sscanf(value, "%d %u %u", &transfer._0, &transfer._4, &transfer._8) == 3) {
        const char *message = "";
        if (fn_803453EC(connection, peer, 201, &transfer) != UNK_8033FC68_SUCCESS) {
            return;
        }
        char reply[32];
        sprintf(reply, "\\version\\%d\\result\\%d", 1, 2);
        if (fn_8033F7F8(connection, peer, reply) != UNK_8033FC68_SUCCESS) {
            return;
        }
        fn_80345454(connection, peer, message, -1);
    }
}

// TODO Name: reads the answer "\rn\"
Unk8033FC68Result fn_80347E24(Unk8033DB54 **connection, Unk80343EDC *request, const char *text) {
    if (fn_80347F94(connection, text, TRUE)) {
        return UNK_8033FC68_SERVER_ERROR;
    }
    if (strncmp(text, "\\rn\\", 4) != 0) {
        fn_80348408(connection, UNK_80348408_UNEXPECTED_DATA, "Unexpected data was received from the server.");
        fn_8033FC68(connection, UNK_8033FC68_SOCKET_ERROR, UNK_80345CC4_TRUE);
        return UNK_8033FC68_SOCKET_ERROR;
    }
    Unk8033CE74 callback = request->_0C;
    if (callback._0 != NULL) {
        Unk80347E24 *result = (Unk80347E24 *)fn_80339314(sizeof(Unk80347E24));
        if (result == NULL) {
            fn_80348458(connection, "Out of memory.");
            return UNK_8033FC68_OUT_OF_MEMORY;
        }
        result->_0 = UNK_8033FC68_SUCCESS;
        Unk8033FC68Result queued = fn_8033FD28(connection, callback, result, request, UNK_8033FD28_NOTHING);
        if (queued != UNK_8033FC68_SUCCESS) {
            return queued;
        }
    }
    fn_8034405C(connection, request);
    return UNK_8033FC68_SUCCESS;
}

// TODO Name: strncpy that always ends the string
void fn_80347F50(char *destination, const char *source, s32 size) {
    strncpy(destination, source, size);
    destination[size - 1] = '\0';
}

// TODO Name: whether the server sent "\error\". Stores the number and the text of the error
BOOL fn_80347F94(Unk8033DB54 **connection, const char *text, BOOL report) {
    char value[16];
    Unk8033DB54 *data = *connection;
    if (strncmp(text, "\\error\\", 7) == 0) {
        if (fn_8034808C(text, "\\err\\", value, sizeof(value))) {
            data->_434 = atoi(value);
        }
        if (!fn_8034808C(text, "\\errmsg\\", data->_000, sizeof(data->_000))) {
            data->_000[0] = '\0';
        }
        if (report) {
            BOOL fatal = strstr(text, "\\fatal\\") != NULL;
            fn_8033FC68(connection, UNK_8033FC68_SERVER_ERROR, fatal ? UNK_80345CC4_TRUE : UNK_80345CC4_FALSE);
        }
        return TRUE;
    }
    return FALSE;
}

// TODO Name: copies the value that follows a key
BOOL fn_8034808C(const char *text, const char *key, char *value, s32 size) {
    char separator = key[0];
    const char *found = strstr(text, key);
    if (found == NULL) {
        return FALSE;
    }
    found += strlen(key);
    s32 i;
    char c;
    for (i = 0; i < size - 1 && (c = found[i]) != '\0' && c != separator; i++) {
        value[i] = c;
    }
    value[i] = '\0';
    return TRUE;
}

// TODO Name: stores the number and the text of an error
void fn_80348408(Unk8033DB54 **connection, s32 errorCode, const char *text) {
    Unk8033DB54 *data = *connection;
    strncpy(data->_000, text, sizeof(data->_000));
    data->_000[sizeof(data->_000) - 1] = '\0';
    data->_434 = errorCode;
}

// TODO Name: stores the text of an error
void fn_80348458(Unk8033DB54 **connection, const char *text) {
    Unk8033DB54 *data = *connection;
    strncpy(data->_000, text, sizeof(data->_000));
    data->_000[sizeof(data->_000) - 1] = '\0';
}

// TODO Name: hides a string: combines it with numbers of fn_80339078 and encodes the result
void fn_80348494(const char *source, char *destination) {
    char text[32];
    u32 i;
    u32 length = strlen(source);

    fn_80339060(0x79707367);
    for (i = 0; i < length; i++) {
        char value = fn_80339078(0, 0xFF);
        text[i] = value ^ source[i];
    }
    text[i] = '\0';
    fn_803390EC(text, destination, length, 1);
}

// Questions and answers hold characters from '!' to '}'. fn_80348534 can also store '~', as it adds 1 to some of them.
#define FIRST_CHARACTER '!'

#define CHARACTER_COUNT 93

// Computes whether "byte" is odd, from its index, the first byte of the question, the byte before it and whether that
// one was odd.
static inline BOOL isOdd(const u8 *byte, u8 first, s32 index, BOOL previousOdd) {
    return previousOdd ^ ((index ^ byte[-1]) & 1) ^ (first & 1) ^
           (first < FIRST_CHARACTER + CHARACTER_COUNT / 2 ? 1 : 0) ^ (byte[-1] < first ? 1 : 0);
}

// TODO Name: makes the 32 bytes that the other side has to answer
u8 *fn_80348534(u8 *question) {
    s32 i;
    BOOL odd;

    srand(fn_80338FD8());
    question[0] = rand() % CHARACTER_COUNT + FIRST_CHARACTER;
    odd = FALSE;
    for (i = 1; i < QUESTION_LENGTH; i++) {
        odd = isOdd(&question[i], question[0], i, odd);
        question[i] = rand() % CHARACTER_COUNT + FIRST_CHARACTER;
        if ((odd && (question[i] & 1) == 0) || (!odd && (question[i] & 1) == 1)) {
            question[i]++;
        }
    }
    return question;
}

// Tells whether a question comes from fn_80348534.
static inline BOOL isRight(const u8 *question) {
    s32 i;
    BOOL odd = FALSE;

    for (i = 1; i < QUESTION_LENGTH; i++) {
        odd = isOdd(&question[i], question[0], i, odd);
        if ((odd && (question[i] & 1) == 0) || (!odd && (question[i] & 1) == 1)) {
            return FALSE;
        }
    }
    return TRUE;
}

// TODO Name: computes the answer to a question
u8 *fn_80348644(u8 *answer, const u8 *question) {
    s32 length = strlen(lbl_8044B5E0);
    BOOL right = isRight(question);
    s32 i;

    for (i = 0; i < QUESTION_LENGTH; i++) {
        if (!right || i == 0 || i == 13) {
            answer[i] = rand() % CHARACTER_COUNT + FIRST_CHARACTER;
        } else {
            char previous;

            if (i == 1 || i == 14) {
                previous = question[i];
            } else {
                previous = question[i - 1];
            }
            answer[i] = abs(question[(i * question[i] + lbl_8044B5E0[(question[i] + i) % length]) % QUESTION_LENGTH] ^
                            lbl_8044B5E0[previous * (i * 0x4647) % length]) %
                            CHARACTER_COUNT +
                        FIRST_CHARACTER;
        }
    }
    return answer;
}

// TODO Name: whether two answers of fn_80348644 are the same. Bytes 0 and 13 are random and not compared
BOOL fn_80348834(const u8 *answer0, const u8 *answer1) {
    for (s32 i = 0; i < QUESTION_LENGTH; i++) {
        if (i != 0 && i != 13 && answer0[i] != answer1[i]) {
            return FALSE;
        }
    }
    return TRUE;
}

// TODO Name: allocates a buffer
BOOL fn_803488F8(Unk80348950 *buffer, s32 size) {
    buffer->mData = (u8 *)fn_80339314(size);
    if (buffer->mData == NULL) {
        return FALSE;
    }
    buffer->mSize = size;
    return TRUE;
}

// TODO Name: free space of a buffer
s32 fn_80348950(const Unk80348950 *buffer) {
    return buffer->mSize - buffer->mLength;
}

// TODO Name: appends a byte
void fn_80348960(Unk80348950 *buffer, u8 value) {
    buffer->mData[buffer->mLength++] = value;
}

// TODO Name: appends a 16-bit value, high byte first
void fn_80348978(Unk80348950 *buffer, u16 value) {
    buffer->mData[buffer->mLength++] = value >> 8;
    buffer->mData[buffer->mLength++] = value;
}

// TODO Name: appends data; a length of -1 stands for the length of the string
void fn_803489A4(Unk80348950 *buffer, const void *data, s32 length) {
    if (data == NULL || length == 0) {
        return;
    }
    if (length == -1) {
        length = strlen((const char *)data);
    }
    memcpy(buffer->mData + buffer->mLength, data, length);
    buffer->mLength += length;
}

// TODO Name: removes data; a start of -1 stands for the last bytes of the buffer
void fn_80348A30(Unk80348950 *buffer, s32 start, s32 length) {
    if (start == -1) {
        start = buffer->mLength - length;
    }
    memmove(buffer->mData + start, buffer->mData + start + length, buffer->mLength - start - length);
    buffer->mLength -= length;
}

// TODO Name: calls the function at 0x24 of a socket. Like the next functions, returns FALSE when that call freed the
// socket
BOOL fn_80348A9C(Unk80349DE8 *socket) {
    if (socket == NULL) {
        return TRUE;
    }
    if (socket->_24 == NULL) {
        return TRUE;
    }

    socket->_1C++;
    socket->_24(socket);
    socket->_1C--;

    if (socket->_14 && socket->_1C == 0) {
        fn_8034D29C(socket);
        return FALSE;
    }
    return TRUE;
}

// TODO Name: calls the function at 0x20 of a socket
BOOL fn_80348B30(
    Unk80349DE8 *socket, Unk80349DB8 *connection, u32 address, u16 port, s32 time, void *message, s32 length) {
    if (socket == NULL || connection == NULL) {
        return TRUE;
    }
    if (socket->_20 == NULL) {
        return TRUE;
    }
    if (length == 0 || message == NULL) {
        message = NULL;
        length = 0;
    }

    socket->_1C++;
    connection->_24++;
    socket->_20(socket, connection, address, port, time, message, length);
    socket->_1C--;
    connection->_24--;

    if (socket->_14 && socket->_1C == 0) {
        fn_8034D29C(socket);
        return FALSE;
    }
    return TRUE;
}

// TODO Name: stores the result of a connection and calls its function at 0x28
BOOL fn_80348C18(Unk80349DB8 *connection, Unk8034D060Result result, void *message, s32 length) {
    if (connection == NULL) {
        return TRUE;
    }
    connection->_18 = result;
    if (connection->_28._0 == NULL) {
        return TRUE;
    }
    if (length == 0 || message == NULL) {
        message = NULL;
        length = 0;
    }

    connection->_24++;
    connection->_08->_1C++;
    connection->_28._0(connection, result, message, length);
    connection->_24--;
    connection->_08->_1C--;

    if (connection->_08->_14 && connection->_08->_1C == 0) {
        fn_8034D29C(connection->_08);
        return FALSE;
    }
    return TRUE;
}

// TODO Name: calls the function at 0x2C of a connection
BOOL fn_80348CF4(Unk80349DB8 *connection, void *message, s32 length, BOOL numbered) {
    if (connection == NULL) {
        return TRUE;
    }
    if (connection->_28._4 == NULL) {
        return TRUE;
    }
    if (length == 0 || message == NULL) {
        message = NULL;
        length = 0;
    }

    connection->_24++;
    connection->_08->_1C++;
    connection->_28._4(connection, message, length, numbered);
    connection->_24--;
    connection->_08->_1C--;

    if (connection->_08->_14 && connection->_08->_1C == 0) {
        fn_8034D29C(connection->_08);
        return FALSE;
    }
    return TRUE;
}

// TODO Name: calls the function at 0x30 of a connection
BOOL fn_80348DCC(Unk80349DB8 *connection, Unk80348DCCReason reason) {
    if (connection == NULL) {
        return TRUE;
    }
    if (connection->_28._8 == NULL) {
        return TRUE;
    }

    connection->_24++;
    connection->_08->_1C++;
    connection->_28._8(connection, reason);
    connection->_24--;
    connection->_08->_1C--;

    if (connection->_08->_14 && connection->_08->_1C == 0) {
        fn_8034D29C(connection->_08);
        return FALSE;
    }
    return TRUE;
}

// TODO Name: calls the function at 0x34 of a connection
BOOL fn_80348E88(Unk80349DB8 *connection, s32 time) {
    if (connection == NULL) {
        return TRUE;
    }
    if (connection->_28._C == NULL) {
        return TRUE;
    }

    connection->_24++;
    connection->_08->_1C++;
    connection->_28._C(connection, time);
    connection->_24--;
    connection->_08->_1C--;

    if (connection->_08->_14 && connection->_08->_1C == 0) {
        fn_8034D29C(connection->_08);
        return FALSE;
    }
    return TRUE;
}

// TODO Name: calls a function of the array at 0x98 of a connection
BOOL fn_80348F44(Unk80349DB8 *connection, s32 index, const void *message, s32 length, BOOL numbered) {
    if (connection == NULL) {
        return TRUE;
    }
    Unk80348F44Callback *callback = (Unk80348F44Callback *)fn_80335EF0(connection->_98, index);
    if (callback == NULL) {
        return TRUE;
    }
    if (length == 0 || message == NULL) {
        message = NULL;
        length = 0;
    }

    connection->_24++;
    connection->_08->_1C++;
    (*callback)(connection, index, message, length, numbered);
    connection->_24--;
    connection->_08->_1C--;

    if (connection->_08->_14 && connection->_08->_1C == 0) {
        fn_8034D29C(connection->_08);
        return FALSE;
    }
    return TRUE;
}

// TODO Name: calls a function of the array at 0x9C of a connection
BOOL fn_8034904C(Unk80349DB8 *connection, s32 index, const void *message, s32 length, BOOL numbered) {
    if (connection == NULL) {
        return TRUE;
    }
    Unk80348F44Callback *callback = (Unk80348F44Callback *)fn_80335EF0(connection->_9C, index);
    if (callback == NULL) {
        return TRUE;
    }
    if (length == 0 || message == NULL) {
        message = NULL;
        length = 0;
    }

    connection->_24++;
    connection->_08->_1C++;
    (*callback)(connection, index, message, length, numbered);
    connection->_24--;
    connection->_08->_1C--;

    if (connection->_08->_14 && connection->_08->_1C == 0) {
        fn_8034D29C(connection->_08);
        return FALSE;
    }
    return TRUE;
}

// TODO Name: calls the function at 0x28 of a socket for a message that is sent, or at 0x2C for one that is received
BOOL fn_80349154(Unk80349DE8 *socket,
                 Unk80349DB8 *connection,
                 u32 address,
                 u16 port,
                 BOOL noMessage,
                 const void *message,
                 s32 length,
                 BOOL sent) {
    Unk80349154Callback callback;

    if (socket == NULL) {
        return TRUE;
    }
    if (sent) {
        callback = socket->_28;
    } else {
        callback = socket->_2C;
    }
    if (callback == NULL) {
        return TRUE;
    }
    if (length == 0 || message == NULL) {
        message = NULL;
        length = 0;
    }

    socket->_1C++;
    if (connection != NULL) {
        connection->_24++;
    }
    callback(socket, connection, address, port, noMessage, message, length);
    socket->_1C--;
    if (connection != NULL) {
        connection->_24--;
    }

    if (socket->_14 && socket->_1C == 0) {
        fn_8034D29C(socket);
        return FALSE;
    }
    return TRUE;
}

// TODO Name: calls the function at 0x30 of a socket
BOOL fn_80349250(Unk80349DE8 *socket, u32 address, u16 port, void *message, s32 length, BOOL *handled) {
    *handled = FALSE;
    if (socket == NULL) {
        return TRUE;
    }
    if (socket->_30 == NULL) {
        return TRUE;
    }
    if (length == 0 || message == NULL) {
        message = NULL;
        length = 0;
    }

    socket->_1C++;
    *handled = socket->_30(socket, address, port, message, length);
    socket->_1C--;

    if (socket->_14 && socket->_1C == 0) {
        fn_8034D29C(socket);
        return FALSE;
    }
    return TRUE;
}

// TODO Name: makes a connection in state UNK_80349DB8_STARTED_HERE
Unk8034D060Result fn_8034931C(Unk80349DE8 *socket, Unk80349DB8 **connection, u32 address, u16 port) {
    Unk8034D060Result result = fn_8034D308(socket, connection, address, port);
    if (result != UNK_8034D060_SUCCESS) {
        return result;
    }
    (*connection)->_0C = UNK_80349DB8_STARTED_HERE;
    (*connection)->_10 = TRUE;
    return UNK_8034D060_SUCCESS;
}

// TODO Name: makes a connection in state UNK_80349DB8_STARTED_BY_PEER
Unk8034D060Result fn_80349370(Unk80349DE8 *socket, Unk80349DB8 **connection, u32 address, u16 port) {
    Unk8034D060Result result = fn_8034D308(socket, connection, address, port);
    if (result != UNK_8034D060_SUCCESS) {
        return result;
    }
    (*connection)->_0C = UNK_80349DB8_STARTED_BY_PEER;
    (*connection)->_10 = FALSE;
    return UNK_8034D060_SUCCESS;
}

// TODO Name: sends a message of type UNK_8034C1C4_REFUSE to a connection in state UNK_80349DB8_UNDECIDED
void fn_8034953C(Unk80349DB8 *connection, const void *message, s32 length) {
    connection->_14 = FALSE;
    if (connection->_0C != UNK_80349DB8_UNDECIDED) {
        return;
    }
    fn_8034DDD4(&message, &length);
    fn_8034C704(connection, message, length);
    connection->_0C = UNK_80349DB8_CLOSING;
}

// TODO Name: sends data to the address of a connection
BOOL fn_803495A4(Unk80349DB8 *connection, const void *message, s32 length) {
    if (!fn_8034D648(connection->_08, connection->_00, connection->_04, message, length)) {
        return FALSE;
    }
    connection->_88 = fn_80338FD8();
    return TRUE;
}

// Sends a message of type UNK_8034C1C4_EMPTY when nothing was sent for a while.
static inline BOOL sendEmpty(Unk80349DB8 *connection, u32 time) {
    if (time - connection->_88 > SENT_TIME_LIMIT) {
        if (!fn_8034C8C0(connection)) {
            return FALSE;
        }
    }
    return TRUE;
}

// Sends again the messages that the other side did not receive yet.
static inline BOOL sendAgain(Unk80349DB8 *connection, u32 time) {
    s32 count = fn_80335EE8(connection->_60);
    s32 i;

    for (i = 0; i < count; i++) {
        Unk8034CE0C *message = (Unk8034CE0C *)fn_80335EF0(connection->_60, i);
        if (time - message->_C > AGAIN_TIME_LIMIT) {
            if (!fn_8034CE0C(connection, message)) {
                return FALSE;
            }
        }
    }
    return TRUE;
}

// Sends a message of type UNK_8034C1C4_RECEIVED if one is due for a while.
static inline BOOL sendReceived(Unk80349DB8 *connection, u32 time) {
    if (!connection->_90) {
        return TRUE;
    }
    if (time - connection->_94 > RECEIVED_TIME_LIMIT) {
        if (!fn_8034CAB4(connection)) {
            return FALSE;
        }
    }
    return TRUE;
}

// TODO Name: sends what is due on a connection
BOOL fn_803496FC(Unk80349DB8 *connection, u32 time) {
    if (!fn_80349600(connection, time)) {
        return FALSE;
    }
    if (!sendEmpty(connection, time)) {
        return FALSE;
    }
    if (!sendAgain(connection, time)) {
        return FALSE;
    }
    if (!sendReceived(connection, time)) {
        return FALSE;
    }
    return TRUE;
}

// TODO Name: sets the state UNK_80349DB8_CLOSED and moves the connection to the array at 0x10 of its socket
void fn_803498F0(Unk80349DB8 *connection) {
    if (connection->_0C != UNK_80349DB8_CLOSED) {
        connection->_0C = UNK_80349DB8_CLOSED;
        fn_80336A78(connection->_08->_0C, &connection);
        fn_80335F20(connection->_08->_10, &connection);
    }
}

// TODO Name: frees a connection
void fn_8034994C(Unk80349DB8 *connection) {
    if (connection->_38 != NULL) {
        fn_80339338(connection->_38);
    }
    if (connection->_44.mData != NULL) {
        fn_80339338(connection->_44.mData);
    }
    if (connection->_50.mData != NULL) {
        fn_80339338(connection->_50.mData);
    }
    if (connection->_5C != NULL) {
        fn_80335E54(connection->_5C);
    }
    if (connection->_60 != NULL) {
        fn_80335E54(connection->_60);
    }
    if (connection->_98 != NULL) {
        fn_80335E54(connection->_98);
    }
    if (connection->_9C != NULL) {
        fn_80335E54(connection->_9C);
    }
    fn_80339338(connection);
}

// TODO Name: opens a socket whose messages have nothing in front
Unk8034D060Result fn_803499F0(Unk80349DE8 **socket,
                              const char *ownAddress,
                              s32 sendBufferSize,
                              s32 receiveBufferSize,
                              Unk803499F0Callback callback) {
    return fn_8034D060(socket, ownAddress, sendBufferSize, receiveBufferSize, callback, 0);
}

// TODO Name: closes a socket and its connections
void fn_803499F8(Unk80349DE8 *socket) {
    fn_80336BBC(socket->_0C, fn_80349D64, NULL);
    fn_8034D29C(socket);
}

// TODO Name: calls fn_8034BF94, fn_8034D980 and fn_8034D9CC until one of them reports that the socket is gone
void fn_80349A3C(Unk80349DE8 *socket) {
    if (fn_8034BF94(socket) && fn_8034D980(socket)) {
        fn_8034D9CC(socket);
    }
}

// TODO Name: forwards to fn_8034D300
void fn_80349A88(Unk80349DE8 *socket, Unk80349A88Callback callback) {
    fn_8034D300(socket, callback);
}

// TODO Name: forwards to fn_80349498
BOOL fn_80349A8C(Unk80349DB8 *connection, const Unk80349A8C *callbacks) {
    return fn_80349498(connection, callbacks);
}

// TODO Name: forwards to fn_8034953C
void fn_80349A90(Unk80349DB8 *connection, const void *message, s32 length) {
    fn_8034953C(connection, message, length);
}

// TODO Name: sends a message, or gives it to function 0 of the array at 0x98 when there is one
Unk8034D060Result fn_80349C3C(Unk80349DB8 *connection, const void *message, s32 length, BOOL numbered) {
    if (connection->_0C != UNK_80349DB8_OPEN) {
        return UNK_8034D060_NOT_OPEN;
    }
    fn_8034DDD4(&message, &length);
    if (numbered && connection->_08->_40 == UNK_80349DE8_LENGTH_IN_FRONT) {
        u16 dataLength;
        memcpy(&dataLength, message, sizeof(dataLength));
        if (length != dataLength + connection->_08->_44) {
            return UNK_8034D060_BAD_LENGTH;
        }
    }
    if (fn_80335EE8(connection->_98) != 0) {
        fn_80348F44(connection, 0, message, length, numbered);
        return UNK_8034D060_SUCCESS;
    }
    if (!fn_8034CEC8(connection, message, length, numbered)) {
        return UNK_8034D060_SEND_FAILED;
    }
    return UNK_8034D060_SUCCESS;
}

// TODO Name: forwards to fn_8034CC6C
BOOL fn_80349D38(Unk80349DB8 *connection) {
    return fn_8034CC6C(connection);
}

// TODO Name: closes a connection without a message of type UNK_8034C1C4_END
void fn_80349D3C(Unk80349DB8 *connection) {
    fn_80349848(connection, TRUE);
}

// TODO Name: called by fn_80349D50 for each connection
void fn_80349D44(void *element, void *) {
    fn_80349848(*(Unk80349DB8 **)element, FALSE);
}

// TODO Name: sends a message of type UNK_8034C1C4_END to each connection of a socket
void fn_80349D50(Unk80349DE8 *socket) {
    fn_80336BBC(socket->_0C, fn_80349D44, NULL);
}

// TODO Name: called by fn_80349D70 and fn_803499F8 for each connection
void fn_80349D64(void *element, void *) {
    fn_80349848(*(Unk80349DB8 **)element, TRUE);
}

// TODO Name: closes each connection of a socket without a message of type UNK_8034C1C4_END
void fn_80349D70(Unk80349DE8 *socket) {
    fn_80336BBC(socket->_0C, fn_80349D64, NULL);
}

// TODO Name: state of a connection
Unk80349D84State fn_80349D84(const Unk80349DB8 *connection) {
    if (connection->_0C < UNK_80349DB8_OPEN) {
        return UNK_80349D84_STARTING;
    }
    if (connection->_0C == UNK_80349DB8_OPEN) {
        return UNK_80349D84_OPEN;
    }
    if (connection->_0C == UNK_80349DB8_CLOSING) {
        return UNK_80349D84_CLOSING;
    }
    return UNK_80349D84_CLOSED;
}

// TODO Name: IP address of the other side of a connection
u32 fn_80349DB8(const Unk80349DB8 *connection) {
    return connection->_00;
}

// TODO Name: port of a socket
u16 fn_80349DC0(const Unk80349DE8 *socket) {
    return socket->_08;
}

// TODO Name: free space of the buffer at 0x44 of a connection
s32 fn_80349DC8(const Unk80349DB8 *connection) {
    return connection->_44.mSize - connection->_44.mLength;
}

// TODO Name: free space of the buffer at 0x50 of a connection
s32 fn_80349DD8(const Unk80349DB8 *connection) {
    return connection->_50.mSize - connection->_50.mLength;
}

// TODO Name: number that fn_80337BC4 gave to a socket
s32 fn_80349DE8(const Unk80349DE8 *socket) {
    return socket->_00;
}

// TODO Name: sets the function that fn_80349250 calls
void fn_80349DF0(Unk80349DE8 *socket, Unk80349DF0Callback callback) {
    socket->_30 = callback;
}

// TODO Name: sets the data that fn_80349E00 returns
void fn_80349DF8(Unk80349DB8 *connection, Unk803231FC *data) {
    connection->_40 = data;
}

// TODO Name: data set by fn_80349DF8
Unk803231FC *fn_80349E00(const Unk80349DB8 *connection) {
    return connection->_40;
}

// TODO Name: removes the messages before a number from the buffer at 0x50
BOOL fn_80349E08(Unk80349DB8 *connection, u16 number) {
    s32 count = fn_80335EE8(connection->_60);
    if (count == 0) {
        return TRUE;
    }

    s32 i;
    for (i = 0; i < count; i++) {
        const Unk8034CE0C *message = (const Unk8034CE0C *)fn_80335EF0(connection->_60, i);
        if ((s16)(message->_8 - number) >= 0) {
            break;
        }
    }
    if (i == 0) {
        return TRUE;
    }
    while (i--) {
        fn_80336270(connection->_60, i);
    }

    count = fn_80335EE8(connection->_60);
    if (count == 0) {
        connection->_50.mLength = 0;
        return TRUE;
    }

    s32 start = ((Unk8034CE0C *)fn_80335EF0(connection->_60, 0))->mStart;
    for (i = 0; i < count; i++) {
        Unk8034CE0C *message = (Unk8034CE0C *)fn_80335EF0(connection->_60, i);
        message->mStart -= start;
    }
    fn_80348A30(&connection->_50, 0, start);
    return TRUE;
}

// Closes a connection. The function at 0x28 gets the result if this side started the connection and it was not open
// yet, and the function at 0x30 gets the reason if it was open.
static inline BOOL closeConnection(Unk80349DB8 *connection, Unk8034D060Result result, Unk80348DCCReason reason) {
    if (connection->_0C < UNK_80349DB8_OPEN) {
        if (connection->_10) {
            fn_803498F0(connection);
            if (!fn_80348C18(connection, result, NULL, 0)) {
                return FALSE;
            }
        } else {
            if (connection->_0C == UNK_80349DB8_UNDECIDED) {
                connection->_14 = TRUE;
            }
            fn_803498F0(connection);
        }
    } else if (connection->_0C != UNK_80349DB8_CLOSED) {
        fn_803498F0(connection);
        if (!fn_80348DCC(connection, reason)) {
            return FALSE;
        }
    }
    return TRUE;
}

// Closes a connection because of a message that cannot be right.
static inline BOOL closeForMessage(Unk80349DB8 *connection) {
    return closeConnection(connection, UNK_8034D060_BAD_MESSAGE, UNK_80348DCC_BAD_MESSAGE) != FALSE;
}

// Sends the last message of the buffer at 0x50.
static inline BOOL sendLastMessage(Unk80349DB8 *connection) {
    const Unk8034CE0C *message = (const Unk8034CE0C *)fn_80335EF0(connection->_60, fn_80335EE8(connection->_60) - 1);

    if (!fn_803495A4(connection, connection->_50.mData + message->mStart, message->mLength)) {
        return FALSE;
    }
    connection->_90 = FALSE;
    return TRUE;
}

// Sends a message of type UNK_8034C1C4_ANSWER.
static inline BOOL sendAnswer(Unk80349DB8 *connection, const u8 *answer, const void *data, s32 length) {
    BOOL overflow;

    if (!fn_8034C1C4(connection,
                     UNK_8034C1C4_ANSWER,
                     length + connection->_08->_44 + MESSAGE_HEADER_SIZE + QUESTION_LENGTH,
                     &overflow)) {
        return FALSE;
    }
    if (overflow) {
        return TRUE;
    }
    fn_803489A4(&connection->_50, answer, QUESTION_LENGTH);
    fn_803489A4(&connection->_50, data, length);
    return sendLastMessage(connection) != FALSE;
}

// TODO Name: handles a message of type UNK_8034C1C4_QUESTION_AND_ANSWER
BOOL fn_80349F38(Unk80349DB8 *connection, const u8 *message, s32 length) {
    u8 answer[QUESTION_LENGTH];

    if (connection->_0C != UNK_80349DB8_STARTED_HERE) {
        return closeForMessage(connection);
    }
    if (length < QUESTION_LENGTH * 2) {
        return closeForMessage(connection);
    }
    if (!fn_80348834(message, connection->_68)) {
        return closeForMessage(connection);
    }
    fn_80348644(answer, message + QUESTION_LENGTH);
    if (!sendAnswer(connection, answer, connection->_38, connection->_3C)) {
        return FALSE;
    }
    if (connection->_38 != NULL) {
        fn_80339338(connection->_38);
        connection->_38 = NULL;
    }
    connection->_0C = UNK_80349DB8_ANSWER_SENT;
    return TRUE;
}

// Sends a message of type UNK_8034C1C4_NO_CONNECTION. fn_8034B7F0 and fn_8034C1C4 have the same code.
static inline BOOL sendNoConnection(Unk80349DE8 *socket, u32 address, u16 port) {
    u8 message[5];
    s32 length = 0;

    if (socket->_40 == UNK_80349DE8_LENGTH_IN_FRONT) {
        u16 dataLength = 3;
        memcpy(message, &dataLength, 2);
        length = 2;
    }
    memcpy(message + length, lbl_8063E580, 2);
    length += 2;
    message[length++] = UNK_8034C1C4_NO_CONNECTION;
    return fn_8034D648(socket, address, port, message, length) != FALSE;
}

// Tells the other side that it has no connection here.
static inline BOOL sendClosed(Unk80349DB8 *connection) {
    return sendNoConnection(connection->_08, connection->_00, connection->_04);
}

// TODO Name: handles a message of type UNK_8034C1C4_ANSWER
BOOL fn_8034A26C(Unk80349DB8 *connection, u8 *message, s32 length) {
    s32 time;

    if (connection->_0C != UNK_80349DB8_QUESTION_SENT) {
        return closeForMessage(connection);
    }
    if (length < QUESTION_LENGTH) {
        return closeForMessage(connection);
    }
    if (!fn_80348834(message, connection->_68)) {
        return closeForMessage(connection);
    }
    if (connection->_08->_20 == NULL) {
        if (!sendClosed(connection)) {
            return FALSE;
        }
        fn_803498F0(connection);
        return TRUE;
    }
    connection->_0C = UNK_80349DB8_UNDECIDED;
    time = fn_80338FD8() - connection->_8C;
    message += QUESTION_LENGTH;
    length -= QUESTION_LENGTH;
    return fn_80348B30(connection->_08, connection, connection->_00, connection->_04, time, message, length) != FALSE;
}

// Handles a message of type UNK_8034C1C4_DATA.
static inline BOOL receiveData(Unk80349DB8 *connection, u8 *message, s32 length) {
    if (connection->_0C != UNK_80349DB8_OPEN && connection->_0C != UNK_80349DB8_CLOSING) {
        if (!closeForMessage(connection)) {
            return FALSE;
        }
    } else {
        if (fn_80335EE8(connection->_9C) != 0) {
            if (!fn_8034904C(connection, 0, message, length, TRUE)) {
                return FALSE;
            }
            return TRUE;
        }
        if (!fn_80348CF4(connection, message, length, TRUE)) {
            return FALSE;
        }
    }
    return TRUE;
}

// Sends a message of type UNK_8034C1C4_QUESTION_AND_ANSWER.
static inline BOOL sendQuestionAndAnswer(Unk80349DB8 *connection, const u8 *answer, const u8 *question) {
    BOOL overflow;

    if (!fn_8034C1C4(connection,
                     UNK_8034C1C4_QUESTION_AND_ANSWER,
                     connection->_08->_44 + MESSAGE_HEADER_SIZE + QUESTION_LENGTH * 2,
                     &overflow)) {
        return FALSE;
    }
    if (overflow) {
        return TRUE;
    }
    fn_803489A4(&connection->_50, answer, QUESTION_LENGTH);
    fn_803489A4(&connection->_50, question, QUESTION_LENGTH);
    if (!sendLastMessage(connection)) {
        return FALSE;
    }
    connection->_8C = connection->_88;
    return TRUE;
}

// Handles a message of type UNK_8034C1C4_QUESTION.
static inline BOOL receiveQuestion(Unk80349DB8 *connection, const u8 *message, s32 length) {
    u8 answer[QUESTION_LENGTH];
    u8 question[QUESTION_LENGTH];

    if (connection->_0C != UNK_80349DB8_STARTED_BY_PEER) {
        if (!closeForMessage(connection)) {
            return FALSE;
        }
        return TRUE;
    }
    if (length < QUESTION_LENGTH) {
        if (!closeForMessage(connection)) {
            return FALSE;
        }
        return TRUE;
    }
    fn_80348644(answer, message);
    fn_80348534(question);
    fn_80348644(connection->_68, question);
    if (!sendQuestionAndAnswer(connection, answer, question)) {
        return FALSE;
    }
    connection->_0C = UNK_80349DB8_QUESTION_SENT;
    return TRUE;
}

// Handles a message of type UNK_8034C1C4_ACCEPT.
static inline BOOL receiveAccept(Unk80349DB8 *connection) {
    if (connection->_0C != UNK_80349DB8_ANSWER_SENT) {
        if (!closeForMessage(connection)) {
            return FALSE;
        }
        return TRUE;
    }
    connection->_0C = UNK_80349DB8_OPEN;
    return fn_80348C18(connection, UNK_8034D060_SUCCESS, NULL, 0) != FALSE;
}

// Handles a message of type UNK_8034C1C4_REFUSE.
static inline BOOL receiveRefuse(Unk80349DB8 *connection, u8 *message, s32 length) {
    if (connection->_0C != UNK_80349DB8_ANSWER_SENT) {
        if (!closeForMessage(connection)) {
            return FALSE;
        }
        return TRUE;
    }
    fn_803498F0(connection);
    if (!sendClosed(connection)) {
        return FALSE;
    }
    if (!fn_80348C18(connection, UNK_8034D060_REFUSED, message, length)) {
        return FALSE;
    }
    return TRUE;
}

// Closes a connection that the other side does not have or has no more.
static inline BOOL closeForPeer(Unk80349DB8 *connection) {
    bool isClosing = connection->_0C == UNK_80349DB8_CLOSING;
    return closeConnection(connection,
                           UNK_8034D060_REFUSED,
                           isClosing ? UNK_80348DCC_OWN_END : UNK_80348DCC_OTHER_END) != FALSE;
}

// Handles a message of type UNK_8034C1C4_END.
static inline BOOL receiveEnd(Unk80349DB8 *connection) {
    if (!sendClosed(connection)) {
        return FALSE;
    }
    return closeForPeer(connection);
}

// TODO Name: handles a message with the number that is expected
BOOL fn_8034A574(Unk80349DB8 *connection, s32 type, u8 *message, s32 length) {
    connection->_66++;
    if (type == UNK_8034C1C4_DATA) {
        if (!receiveData(connection, message, length)) {
            return FALSE;
        }
    } else if (type == UNK_8034C1C4_QUESTION) {
        if (!receiveQuestion(connection, message, length)) {
            return FALSE;
        }
    } else if (type == UNK_8034C1C4_QUESTION_AND_ANSWER) {
        if (!fn_80349F38(connection, message, length)) {
            return FALSE;
        }
    } else if (type == UNK_8034C1C4_ANSWER) {
        if (!fn_8034A26C(connection, message, length)) {
            return FALSE;
        }
    } else if (type == UNK_8034C1C4_ACCEPT) {
        if (!receiveAccept(connection)) {
            return FALSE;
        }
    } else if (type == UNK_8034C1C4_REFUSE) {
        if (!receiveRefuse(connection, message, length)) {
            return FALSE;
        }
    } else if (type == UNK_8034C1C4_END) {
        if (!receiveEnd(connection)) {
            return FALSE;
        }
    }
    return TRUE;
}

// TODO Name: compares the numbers of two elements of the array at 0x5C of a connection
int fn_8034AD30(const void *element0, const void *element1) {
    const Unk8034AD44 *message0 = (const Unk8034AD44 *)element0;
    const Unk8034AD44 *message1 = (const Unk8034AD44 *)element1;
    return (s16)(message0->_C - message1->_C);
}

// TODO Name: keeps a message that came too early, and asks for those that are missing before it. overflow tells whether
// there is no space for it
BOOL fn_8034AD44(Unk80349DB8 *connection, s32 type, u16 number, const u8 *message, s32 length, BOOL *overflow) {
    Unk8034AD44 newMessage;
    s32 count = fn_80335EE8(connection->_5C);

    for (s32 i = 0; i < count; i++) {
        const Unk8034AD44 *other = (const Unk8034AD44 *)fn_80335EF0(connection->_5C, i);
        if (other->_C == number) {
            *overflow = FALSE;
            return TRUE;
        }
        if ((s16)(other->_C - number) > 0) {
            break;
        }
    }
    if (fn_80348950(&connection->_44) < length) {
        *overflow = TRUE;
        return TRUE;
    }
    newMessage.mStart = connection->_44.mLength;
    newMessage.mLength = length;
    newMessage._8 = type;
    newMessage._C = number;
    fn_80336044(connection->_5C, &newMessage, fn_8034AD30);
    if (fn_80335EE8(connection->_5C) != count + 1) {
        *overflow = TRUE;
        return TRUE;
    }
    fn_803489A4(&connection->_44, message, length);
    if (count == 0) {
        if (!fn_8034CB78(connection, connection->_66, number - 1)) {
            return FALSE;
        }
    } else {
        const Unk8034AD44 *last = (const Unk8034AD44 *)fn_80335EF0(connection->_5C, count);
        if (last->_C == number) {
            const Unk8034AD44 *previous = (const Unk8034AD44 *)fn_80335EF0(connection->_5C, count - 1);
            if ((u16)(number - previous->_C) > 1) {
                if (!fn_8034CB78(connection, previous->_C + 1, number - 1)) {
                    return FALSE;
                }
            }
        }
    }
    *overflow = FALSE;
    return TRUE;
}

// Remembers that a message of type UNK_8034C1C4_RECEIVED is due.
static inline void setReceived(Unk80349DB8 *connection) {
    if (!connection->_90) {
        connection->_90 = TRUE;
        connection->_94 = fn_80338FD8();
    }
}

// Takes a message out of the buffer at 0x44.
static inline void removeKept(Unk80349DB8 *connection, const Unk8034AD44 *message, s32 index) {
    s32 start = message->mStart;
    s32 length = message->mLength;
    s32 end = 0; // end of the last message, not used
    s32 count;
    s32 i;

    fn_80336270(connection->_5C, index);
    count = fn_80335EE8(connection->_5C);
    for (i = 0; i < count; i++) {
        Unk8034AD44 *other = (Unk8034AD44 *)fn_80335EF0(connection->_5C, i);
        if (other->mStart > start) {
            other->mStart -= length;
            s32 otherEnd = other->mStart + other->mLength;
            end = end > otherEnd ? end : otherEnd;
        }
    }
    fn_80348A30(&connection->_44, start, length);
}

// Handles the messages that came too early and whose number is now expected.
static inline BOOL receiveKept(Unk80349DB8 *connection) {
    s32 i;

restart:
    for (i = fn_80335EE8(connection->_5C) - 1; i >= 0; i--) {
        const Unk8034AD44 *message = (const Unk8034AD44 *)fn_80335EF0(connection->_5C, i);
        if (message->_C == connection->_66) {
            if (!fn_8034A574(connection, message->_8, connection->_44.mData + message->mStart, message->mLength)) {
                return FALSE;
            }
            removeKept(connection, message, i);
            goto restart;
        }
    }
    return TRUE;
}

// Closes a connection because a buffer has no space for a message.
static inline BOOL closeForSpace(Unk80349DB8 *connection) {
    if (!sendClosed(connection)) {
        return FALSE;
    }
    return closeConnection(connection, UNK_8034D060_OUT_OF_MEMORY, UNK_80348DCC_NO_SPACE);
}

// Reads a 16-bit value, high byte first.
static inline u16 readShort(const u8 *data) {
    return (data[0] << 8) | data[1];
}

// TODO Name: handles a message with a number
BOOL fn_8034AEF0(Unk80349DB8 *connection, s32 type, u8 *message, s32 length) {
    s32 headerSize = connection->_08->_44 + MESSAGE_HEADER_SIZE;
    s32 dataLength;
    u8 *data;
    u16 number;
    u16 nextNumber;
    BOOL overflow;

    if (length < headerSize) {
        return closeForMessage(connection);
    }
    number = readShort(message + connection->_08->_44 + MESSAGE_NUMBER_OFFSET);
    nextNumber = readShort(message + connection->_08->_44 + MESSAGE_NEXT_NUMBER_OFFSET);
    if (connection->_08->_40 == UNK_80349DE8_LENGTH_IN_FRONT && type == UNK_8034C1C4_DATA) {
        // The length is put again before the data, over the next number.
        message[connection->_08->_44 + MESSAGE_NEXT_NUMBER_OFFSET] = message[0];
        s32 to = connection->_08->_44 + MESSAGE_NEXT_NUMBER_OFFSET + 1;
        message[to] = message[1];
        data = message + (headerSize - connection->_08->_44);
        dataLength = length - (headerSize - connection->_08->_44);
    } else {
        data = message + headerSize;
        dataLength = length - headerSize;
    }
    if (!fn_80349E08(connection, nextNumber)) {
        return FALSE;
    }
    if (number == connection->_66) {
        setReceived(connection);
        if (!fn_8034A574(connection, type, data, dataLength)) {
            return FALSE;
        }
        if (!receiveKept(connection)) {
            return FALSE;
        }
        return TRUE;
    }
    if ((s16)(number - connection->_66) < 0) {
        setReceived(connection);
        return TRUE;
    }
    if (!fn_8034AD44(connection, type, number, data, dataLength, &overflow)) {
        return FALSE;
    }
    if (overflow) {
        if (!closeForSpace(connection)) {
            return FALSE;
        }
    }
    return TRUE;
}

// Handles a message of type UNK_8034C1C4_RECEIVED.
static inline BOOL receiveReceived(Unk80349DB8 *connection, const u8 *data, s32 length) {
    if (length != 2) {
        if (!closeForMessage(connection)) {
            return FALSE;
        }
        return TRUE;
    }
    return fn_80349E08(connection, readShort(data)) != FALSE;
}

// Handles a message of type UNK_8034C1C4_TIME_BACK.
static inline BOOL receiveTime(Unk80349DB8 *connection, const u8 *data, s32 length) {
    u32 time;

    if (connection->_28._C == NULL) {
        return TRUE;
    }
    if (length != 4 + sizeof(time)) {
        return TRUE;
    }
    if (memcmp(data, "time", 4) != 0) {
        return TRUE;
    }
    memcpy(&time, data + 4, sizeof(time));
    return fn_80348E88(connection, fn_80338FD8() - time) != FALSE;
}

// Handles a message of type UNK_8034C1C4_NO_CONNECTION.
static inline BOOL receiveNoConnection(Unk80349DB8 *connection) {
    if (connection->_0C == UNK_80349DB8_CLOSED) {
        return TRUE;
    }
    return closeForPeer(connection);
}

// TODO Name: handles a message without a number
BOOL fn_8034B528(Unk80349DB8 *connection, s32 type, u8 *message, s32 length) {
    u8 *data = message + (connection->_08->_44 + MESSAGE_SHORT_HEADER_SIZE);
    s32 dataLength = length - (connection->_08->_44 + MESSAGE_SHORT_HEADER_SIZE);

    if (type == UNK_8034C1C4_RECEIVED) {
        if (!receiveReceived(connection, data, dataLength)) {
            return FALSE;
        }
    } else if (type == UNK_8034C1C4_MISSING) {
        if (!fn_8034B340(connection, data, dataLength)) {
            return FALSE;
        }
    } else if (type == UNK_8034C1C4_TIME) {
        message[MESSAGE_TYPE_OFFSET] = UNK_8034C1C4_TIME_BACK;
        if (!fn_803495A4(connection, message, length)) {
            return FALSE;
        }
    } else if (type == UNK_8034C1C4_TIME_BACK) {
        if (!receiveTime(connection, data, dataLength)) {
            return FALSE;
        }
    } else if (type == UNK_8034C1C4_NO_CONNECTION) {
        if (!receiveNoConnection(connection)) {
            return FALSE;
        }
    }
    return TRUE;
}

// Handles a message that does not start with lbl_8063E580.
static inline BOOL receivePlain(Unk80349DB8 *connection, u8 *message, s32 length) {
    if (connection->_0C != UNK_80349DB8_OPEN && connection->_0C != UNK_80349DB8_CLOSING) {
        return TRUE;
    }
    if (fn_80335EE8(connection->_9C) != 0) {
        if (!fn_8034904C(connection, 0, message, length, FALSE)) {
            return FALSE;
        }
        return TRUE;
    }
    return fn_80348CF4(connection, message, length, FALSE) != FALSE;
}

// TODO Name: handles what a socket received from an address
BOOL fn_8034B7F0(Unk80349DE8 *socket, u8 *message, s32 length, u32 address, u16 port) {
    Unk80349DB8 *connection;
    BOOL hasHeader;
    s32 headerLength;
    BOOL handled;
    s32 type;
    u8 *header;

    header = message + socket->_44;
    headerLength = length - socket->_44;
    connection = fn_8034D014(socket, address, port);
    if (socket->_2C != NULL) {
        if (!fn_80349154(socket, connection, address, port, FALSE, message, length, FALSE)) {
            return FALSE;
        }
    }
    hasHeader = headerLength > 2 && memcmp(header, lbl_8063E580, 2) == 0;
    if (connection == NULL) {
        if (!fn_80349250(socket, address, port, message, length, &handled)) {
            return FALSE;
        }
        if (handled) {
            return TRUE;
        }
        if (!hasHeader || header[MESSAGE_TYPE_OFFSET] != UNK_8034C1C4_QUESTION) {
            if (!hasHeader || header[MESSAGE_TYPE_OFFSET] != UNK_8034C1C4_NO_CONNECTION) {
                if (!sendNoConnection(socket, address, port)) {
                    return FALSE;
                }
            }
            return TRUE;
        }
        if (socket->_20 == NULL) {
            return TRUE;
        }
        Unk8034D060Result result = fn_80349370(socket, &connection, address, port);
        if (result != UNK_8034D060_SUCCESS) {
            if (result != UNK_8034D060_EXISTS) {
                if (!sendNoConnection(socket, address, port)) {
                    return FALSE;
                }
            }
            return TRUE;
        }
    }
    if (connection->_0C == UNK_80349DB8_CLOSED) {
        if (!hasHeader || header[MESSAGE_TYPE_OFFSET] != UNK_8034C1C4_NO_CONNECTION) {
            if (!sendClosed(connection)) {
                return FALSE;
            }
        }
        return TRUE;
    }
    if (hasHeader && headerLength >= 4 && memcmp(header + 2, lbl_8063E580, 2) == 0) {
        hasHeader = FALSE;
        length -= 2;
        message[3] = message[1];
        message[2] = message[0];
        message = header;
        header += socket->_44;
    }
    if (!hasHeader) {
        return receivePlain(connection, message, length) != FALSE;
    }
    type = header[MESSAGE_TYPE_OFFSET];
    if (type < UNK_8034C1C4_NUMBERED_COUNT) {
        return fn_8034AEF0(connection, type, message, length) != FALSE;
    }
    return fn_8034B528(connection, type, message, length) != FALSE;
}

// TODO Name: closes the connection to an address after error -15 of the socket. In state UNK_80349DB8_STARTED_HERE, it
// is closed only if its time limit is over
BOOL fn_8034BC4C(Unk80349DE8 *socket, u32 address, u16 port) {
    Unk80349DB8 *connection = fn_8034D014(socket, address, port);

    if (socket->_2C != NULL) {
        if (!fn_80349154(socket, connection, address, port, TRUE, NULL, 0, FALSE)) {
            return FALSE;
        }
    }
    if (connection == NULL) {
        return TRUE;
    }
    if (connection->_0C == UNK_80349DB8_STARTED_HERE) {
        if (connection->_20 == 0 || fn_80338FD8() - connection->_1C < connection->_20) {
            return TRUE;
        }
        if (!closeConnection(connection, UNK_8034D060_NO_ANSWER, UNK_80348DCC_OTHER_END)) {
            return FALSE;
        }
    } else {
        if (!closeConnection(connection, UNK_8034D060_REFUSED, UNK_80348DCC_OTHER_END)) {
            return FALSE;
        }
    }
    return TRUE;
}

// TODO Name: closes the connection to an address after error -23 of the socket
BOOL fn_8034BE64(Unk80349DE8 *socket, u32 address, u16 port, BOOL sent) {
    Unk80349DB8 *connection = fn_8034D014(socket, address, port);

    if (socket->_2C != NULL) {
        if (!fn_80349154(socket, connection, address, port, TRUE, NULL, 0, sent)) {
            return FALSE;
        }
    }
    if (connection == NULL) {
        return TRUE;
    }
    return closeConnection(connection, UNK_8034D060_NO_ANSWER, UNK_80348DCC_OTHER_END) != FALSE;
}

// Adds a message to the array at 0x60.
static inline BOOL addMessage(Unk80349DB8 *connection, s32 length) {
    u16 number = connection->_64;
    Unk8034CE0C message;
    s32 count;

    memset(&message, 0, sizeof(message));
    message.mStart = connection->_50.mLength;
    message.mLength = length;
    message._8 = number;
    message._C = fn_80338FD8();
    count = fn_80335EE8(connection->_60);
    fn_80335F20(connection->_60, &message);
    return fn_80335EE8(connection->_60) == count + 1;
}

// TODO Name: puts the start of a message with a number in the buffer at 0x50. overflow tells whether there is no space
// for the message; the connection is then closed
BOOL fn_8034C1C4(Unk80349DB8 *connection, s32 type, s32 length, BOOL *overflow) {
    u16 dataLength = length - connection->_08->_44;

    if (fn_80348950(&connection->_50) < length) {
        if (!closeForSpace(connection)) {
            return FALSE;
        }
        *overflow = TRUE;
        return TRUE;
    }
    if (!addMessage(connection, length)) {
        if (!closeForSpace(connection)) {
            return FALSE;
        }
        *overflow = TRUE;
        return TRUE;
    }
    if (connection->_08->_40 == UNK_80349DE8_LENGTH_IN_FRONT) {
        fn_803489A4(&connection->_50, &dataLength, connection->_08->_44);
    }
    fn_803489A4(&connection->_50, lbl_8063E580, 2);
    fn_80348960(&connection->_50, type);
    fn_80348978(&connection->_50, connection->_64++);
    fn_80348978(&connection->_50, connection->_66);
    *overflow = FALSE;
    return TRUE;
}

// TODO Name: sends a message of type UNK_8034C1C4_QUESTION
BOOL fn_8034C558(Unk80349DB8 *connection, const char *question) {
    BOOL overflow;

    if (!fn_8034C1C4(connection,
                     UNK_8034C1C4_QUESTION,
                     connection->_08->_44 + MESSAGE_HEADER_SIZE + QUESTION_LENGTH,
                     &overflow)) {
        return FALSE;
    }
    if (overflow) {
        return TRUE;
    }
    fn_803489A4(&connection->_50, question, QUESTION_LENGTH);
    if (!sendLastMessage(connection)) {
        return FALSE;
    }
    return TRUE;
}

// TODO Name: sends a message of type UNK_8034C1C4_ACCEPT
BOOL fn_8034C63C(Unk80349DB8 *connection) {
    BOOL overflow;

    if (!fn_8034C1C4(connection, UNK_8034C1C4_ACCEPT, connection->_08->_44 + MESSAGE_HEADER_SIZE, &overflow)) {
        return FALSE;
    }
    if (overflow) {
        return TRUE;
    }
    if (!sendLastMessage(connection)) {
        return FALSE;
    }
    return TRUE;
}

// TODO Name: sends a message of type UNK_8034C1C4_REFUSE
BOOL fn_8034C704(Unk80349DB8 *connection, const void *message, s32 length) {
    BOOL overflow;

    if (!fn_8034C1C4(connection, UNK_8034C1C4_REFUSE, length + connection->_08->_44 + MESSAGE_HEADER_SIZE, &overflow)) {
        return FALSE;
    }
    if (overflow) {
        return TRUE;
    }
    fn_803489A4(&connection->_50, message, length);
    if (!sendLastMessage(connection)) {
        return FALSE;
    }
    return TRUE;
}

// TODO Name: sends a message of type UNK_8034C1C4_END
BOOL fn_8034C7F8(Unk80349DB8 *connection) {
    BOOL overflow;

    if (!fn_8034C1C4(connection, UNK_8034C1C4_END, connection->_08->_44 + MESSAGE_HEADER_SIZE, &overflow)) {
        return FALSE;
    }
    if (overflow) {
        return TRUE;
    }
    if (!sendLastMessage(connection)) {
        return FALSE;
    }
    return TRUE;
}

// TODO Name: sends a message of type UNK_8034C1C4_EMPTY
BOOL fn_8034C8C0(Unk80349DB8 *connection) {
    BOOL overflow;

    if (!fn_8034C1C4(connection, UNK_8034C1C4_EMPTY, connection->_08->_44 + MESSAGE_HEADER_SIZE, &overflow)) {
        return FALSE;
    }
    if (overflow) {
        return TRUE;
    }
    if (!sendLastMessage(connection)) {
        return FALSE;
    }
    return TRUE;
}

// TODO Name: sends a message without a header. When it starts with lbl_8063E580, these bytes are sent twice
BOOL fn_8034C988(Unk80349DB8 *connection, const void *message, s32 length) {
    if (length < 2 || memcmp((const u8 *)message + connection->_08->_44, lbl_8063E580, 2) != 0) {
        if (!fn_803495A4(connection, message, length)) {
            return FALSE;
        }
        return TRUE;
    }

    s32 escapedLength = length + 2;
    if (fn_80348950(&connection->_50) < escapedLength) {
        return TRUE;
    }
    u8 *start = connection->_50.mData + connection->_50.mLength;
    if (connection->_08->_40 == UNK_80349DE8_LENGTH_IN_FRONT) {
        fn_803489A4(&connection->_50, message, 2);
    }
    fn_803489A4(&connection->_50, lbl_8063E580, 2);
    fn_803489A4(&connection->_50, (const u8 *)message + connection->_08->_44, length - connection->_08->_44);
    if (!fn_803495A4(connection, start, escapedLength)) {
        return FALSE;
    }
    fn_80348A30(&connection->_50, -1, escapedLength);
    return TRUE;
}

// Writes a 16-bit value, high byte first.
static inline void writeShort(u8 *buffer, s32 position, u16 value) {
    buffer[position++] = (value >> 8) & 0xFF;
    buffer[position] = value;
}

// TODO Name: sends a message of type UNK_8034C1C4_RECEIVED
BOOL fn_8034CAB4(Unk80349DB8 *connection) {
    u8 message[7];
    s32 length = 0;

    if (connection->_08->_40 == UNK_80349DE8_LENGTH_IN_FRONT) {
        u16 dataLength = 5;
        memcpy(message, &dataLength, 2);
        length = 2;
    }
    memcpy(message + length, lbl_8063E580, 2);
    length += 2;
    message[length++] = UNK_8034C1C4_RECEIVED;
    writeShort(message, length, connection->_66);
    length += 2;
    if (!fn_803495A4(connection, message, length)) {
        return FALSE;
    }
    connection->_90 = FALSE;
    return TRUE;
}

// TODO Name: sends a message of type UNK_8034C1C4_MISSING
BOOL fn_8034CB78(Unk80349DB8 *connection, u16 first, u16 last) {
    u8 message[9];
    s32 length = 0;

    if (connection->_08->_40 == UNK_80349DE8_LENGTH_IN_FRONT) {
        u16 dataLength = 7;
        memcpy(message, &dataLength, 2);
        length = 2;
    }
    memcpy(message + length, lbl_8063E580, 2);
    length += 2;
    message[length++] = UNK_8034C1C4_MISSING;
    writeShort(message, length, first);
    length += 2;
    if (first != last) {
        writeShort(message, length, last);
        length += 2;
    }
    if (!fn_803495A4(connection, message, length)) {
        return FALSE;
    }
    return TRUE;
}

// TODO Name: sends a message of type UNK_8034C1C4_TIME
BOOL fn_8034CC6C(Unk80349DB8 *connection) {
    u8 message[13];
    s32 length = 0;

    if (connection->_08->_40 == UNK_80349DE8_LENGTH_IN_FRONT) {
        u16 dataLength = 11;
        memcpy(message, &dataLength, 2);
        length = 2;
    }
    memcpy(message + length, lbl_8063E580, 2);
    length += 2;
    message[length++] = UNK_8034C1C4_TIME;
    memcpy(message + length, "time", 4);
    length += 4;
    u32 time = fn_80338FD8();
    memcpy(message + length, &time, 4);
    length += 4;
    if (!fn_803495A4(connection, message, length)) {
        return FALSE;
    }
    return TRUE;
}

// TODO Name: sends a message of type UNK_8034C1C4_NO_CONNECTION
BOOL fn_8034CD54(Unk80349DB8 *connection) {
    return sendNoConnection(connection->_08, connection->_00, connection->_04);
}

// TODO Name: sends a message of the buffer at 0x50 again
BOOL fn_8034CE0C(Unk80349DB8 *connection, Unk8034CE0C *message) {
    writeShort(connection->_50.mData,
               message->mStart + connection->_08->_44 + MESSAGE_NEXT_NUMBER_OFFSET,
               connection->_66);
    if (!fn_803495A4(connection, connection->_50.mData + message->mStart, message->mLength)) {
        return FALSE;
    }
    message->_C = connection->_88;
    s32 position = message->mStart + connection->_08->_44 + MESSAGE_TYPE_OFFSET;
    s32 type = connection->_50.mData[position];
    if (type == UNK_8034C1C4_QUESTION_AND_ANSWER) {
        connection->_8C = connection->_88;
    }
    return TRUE;
}

// TODO Name: sends a message, with a header when numbered is TRUE
BOOL fn_8034CEC8(Unk80349DB8 *connection, const void *message, s32 length, BOOL numbered) {
    if (numbered) {
        BOOL overflow;

        if (!fn_8034C1C4(connection, UNK_8034C1C4_DATA, length + MESSAGE_HEADER_SIZE, &overflow)) {
            return FALSE;
        }
        if (overflow) {
            return TRUE;
        }
        fn_803489A4(&connection->_50, message, length);
        return sendLastMessage(connection) != FALSE;
    }
    return fn_8034C988(connection, message, length);
}

// TODO Name: hash of the address and port of a connection
s32 fn_8034CFB8(const void *element, s32 bucketCount) {
    const Unk80349DB8 *connection = *(const Unk80349DB8 *const *)element;
    return connection->_00 * connection->_04 % bucketCount;
}

// TODO Name: compares the addresses and ports of two connections
int fn_8034CFD8(const void *element0, const void *element1) {
    const Unk80349DB8 *connection0 = *(const Unk80349DB8 *const *)element0;
    const Unk80349DB8 *connection1 = *(const Unk80349DB8 *const *)element1;
    if (connection0->_00 != connection1->_00) {
        return connection0->_00 - connection1->_00;
    }
    return (s16)(connection0->_04 - connection1->_04);
}

// TODO Name: called for each element of the array at 0x10 of a socket
void fn_8034D00C(void *element) {
    fn_8034994C(*(Unk80349DB8 **)element);
}

// TODO Name: connection of a socket to an address and port, NULL for none
Unk80349DB8 *fn_8034D014(Unk80349DE8 *socket, u32 address, u16 port) {
    Unk80349DB8 key;
    Unk80349DB8 *keyPointer;

    key._00 = address;
    key._04 = port;
    keyPointer = &key;
    Unk80349DB8 **element = (Unk80349DB8 **)fn_80336B1C(socket->_0C, &keyPointer);
    if (element != NULL) {
        return *element;
    }
    return NULL;
}

// TODO Name: opens a socket
Unk8034D060Result fn_8034D060(Unk80349DE8 **socket,
                              const char *ownAddress,
                              s32 sendBufferSize,
                              s32 receiveBufferSize,
                              Unk803499F0Callback callback,
                              s32 prefix) {
    SOSockAddrIn socketAddress;
    u32 address;
    s32 addressLength;
    u16 port;
    Unk80349DE8 *newSocket;

    fn_80338FD0();
    if (receiveBufferSize == 0) {
        receiveBufferSize = 0x10000;
    }
    if (sendBufferSize == 0) {
        sendBufferSize = 0x10000;
    }
    if (!fn_8034DC30(ownAddress, &address, &port)) {
        return UNK_8034D060_BAD_ADDRESS;
    }
    newSocket = (Unk80349DE8 *)fn_80339314(sizeof(Unk80349DE8));
    if (newSocket == NULL) {
        return UNK_8034D060_OUT_OF_MEMORY;
    }
    memset(newSocket, 0, sizeof(Unk80349DE8));
    newSocket->_00 = -1;
    newSocket->_3C = receiveBufferSize;
    newSocket->_38 = sendBufferSize;
    newSocket->_24 = callback;
    newSocket->_0C = fn_80336828(sizeof(Unk80349DB8 *), 32, 2, fn_8034CFB8, fn_8034CFD8, NULL);
    if (newSocket->_0C == NULL) {
        fn_80339338(newSocket);
        return UNK_8034D060_OUT_OF_MEMORY;
    }
    newSocket->_10 = fn_80335DB8(sizeof(Unk80349DB8 *), 4, fn_8034D00C);
    if (newSocket->_10 == NULL) {
        fn_803368CC(newSocket->_0C);
        fn_80339338(newSocket);
        return UNK_8034D060_OUT_OF_MEMORY;
    }
    newSocket->_00 = fn_80337BC4(SO_PF_INET, SO_SOCK_DGRAM, SO_IPPROTO_UDP);
    newSocket->_40 = prefix;
    if (prefix == UNK_80349DE8_NO_ADDRESS) {
        newSocket->_44 = 0;
    } else {
        newSocket->_44 = prefix;
    }
    if (newSocket->_00 == -1) {
        fn_803368CC(newSocket->_0C);
        fn_80335E54(newSocket->_10);
        fn_80339338(newSocket);
        return UNK_8034D060_SOCKET_ERROR;
    }

    memset(&socketAddress, 0, sizeof(socketAddress));
    socketAddress.family = SO_PF_INET;
    socketAddress.addr.addr = address;
    socketAddress.port = SOHtoNs(port);
    if (prefix != UNK_80349DE8_NO_ADDRESS) {
        prefix = fn_80337C64(newSocket->_00, &socketAddress, sizeof(socketAddress));
    }
    if (prefix == -1) {
        fn_80337BFC(newSocket->_00);
        fn_803368CC(newSocket->_0C);
        fn_80335E54(newSocket->_10);
        fn_80339338(newSocket);
        return UNK_8034D060_SOCKET_ERROR;
    }
    addressLength = sizeof(socketAddress);
    fn_80337F14(newSocket->_00, &socketAddress, &addressLength);
    newSocket->_04 = socketAddress.addr.addr;
    newSocket->_08 = SONtoHs(socketAddress.port);
    *socket = newSocket;
    return UNK_8034D060_SUCCESS;
}

// TODO Name: frees a socket, or leaves it to the function that is calling back
void fn_8034D29C(Unk80349DE8 *socket) {
    if (socket->_1C != 0) {
        socket->_14 = TRUE;
        return;
    }
    fn_80337BFC(socket->_00);
    fn_803368CC(socket->_0C);
    fn_80335E54(socket->_10);
    fn_80339338(socket);
    fn_80338FD4();
}

// TODO Name: sets the function that fn_80348B30 calls
void fn_8034D300(Unk80349DE8 *socket, Unk80349A88Callback callback) {
    socket->_20 = callback;
}

// TODO Name: takes a connection out of its socket, unless it is in use
void fn_8034D57C(Unk80349DB8 *connection) {
    if (connection->_14 || connection->_24 != 0) {
        return;
    }
    if (connection->_0C == UNK_80349DB8_CLOSED) {
        s32 count = fn_80335EE8(connection->_08->_10);
        for (s32 i = 0; i < count; i++) {
            if (connection == *(Unk80349DB8 **)fn_80335EF0(connection->_08->_10, i)) {
                fn_80336270(connection->_08->_10, i);
                return;
            }
        }
    } else {
        fn_80336A78(connection->_08->_0C, &connection);
    }
}

// TODO Name: calls fn_8034D864 for each connection until it returns FALSE
BOOL fn_8034D980(Unk80349DE8 *socket) {
    u32 time = fn_80338FD8();
    return fn_80336C28(socket->_0C, fn_8034D864, &time) == NULL;
}

// TODO Name: writes an IP address and a port, in one of two buffers when string is NULL
const char *fn_8034DB4C(u32 address, u16 port, char *string) {
    char *result;

    if (string != NULL) {
        result = string;
    } else {
        lbl_80640370 ^= 1;
        result = lbl_80620C60[lbl_80640370];
    }
    if (address != 0) {
        SOInAddr networkAddress;
        networkAddress.addr = address;
        if (port != 0) {
            sprintf(result, "%s:%d", SOInetNtoA(networkAddress), port);
        } else {
            sprintf(result, "%s", SOInetNtoA(networkAddress));
        }
    } else if (port != 0) {
        sprintf(result, ":%d", port);
    } else {
        result[0] = '\0';
    }
    return result;
}

// TODO Name: reads an IP address or host name and a port, both optional
BOOL fn_8034DC30(const char *string, u32 *address, u16 *port) {
    char host[256 + 1];
    u32 hostAddress = 0;
    u16 hostPort;

    if (string == NULL || string[0] == '\0') {
        hostAddress = 0;
        hostPort = 0;
    } else {
        const char *colon = strchr(string, ':');
        if (colon == NULL) {
            hostPort = 0;
        } else {
            if (colon == string) {
                string = NULL;
                hostAddress = 0;
            } else {
                s32 length = colon - string;
                memcpy(host, string, length);
                host[length] = '\0';
                string = host;
            }
            for (const char *digit = colon + 1; *digit != '\0'; digit++) {
                if (!isdigit(*digit)) {
                    return FALSE;
                }
            }
            s32 number = atoi(colon + 1);
            if (number < 0 || number > 0xFFFF) {
                return FALSE;
            }
            hostPort = number;
        }
        if (string != NULL) {
            hostAddress = fn_80337F70(string);
            if (hostAddress == 0xFFFFFFFF) {
                SOHostEnt *entry = fn_803380D8(string);
                if (entry == NULL) {
                    return FALSE;
                }
                hostAddress = ((const SOInAddr *)entry->addrList[0])->addr;
            }
        }
    }
    if (address != NULL) {
        *address = hostAddress;
    }
    if (port != NULL) {
        *port = hostPort;
    }
    return TRUE;
}

// TODO Name: replaces NULL with an empty message, and the length -1 with the size of the string
void fn_8034DDD4(const void **message, s32 *length) {
    if (*message == NULL) {
        *message = "";
        *length = 0;
    } else if (*length == -1) {
        *length = strlen((const char *)*message) + 1;
    }
}

// TODO Name: starts to report a server on a socket that is already open
Unk8034DE38Result fn_8034DE38(Unk8034E5C0 **result,
                              s32 socket,
                              s32 port,
                              const char *gameName,
                              const char *key,
                              BOOL reported,
                              BOOL arg6,
                              Unk8034DE38KeyCallback keyCallback,
                              Unk8034DE38IndexedKeyCallback indexedKeyCallback1,
                              Unk8034DE38IndexedKeyCallback indexedKeyCallback2,
                              Unk8034DE38KeyListCallback keyListCallback,
                              Unk8034DE38CountCallback countCallback,
                              Unk8034DE38ErrorCallback errorCallback,
                              void *param) {
    char host[64];
    Unk8034E5C0 *server;
    SOHostEnt *entry;
    BOOL found;
    s32 i;

    if (result == NULL) {
        server = &lbl_8044B608;
    } else {
        server = (Unk8034E5C0 *)fn_80339314(sizeof(*server));
        *result = server;
    }
    srand(fn_80338FD8());
    strcpy(server->_004, gameName);
    strcpy(server->_044, key);
    server->_0C0 = port;
    server->_0AC = 0;
    server->_0B0 = 0;
    server->_000 = socket;
    server->_0B8 = 1;
    server->_10C = param;
    server->_088 = keyCallback;
    server->_08C = indexedKeyCallback1;
    server->_090 = indexedKeyCallback2;
    server->_094 = keyListCallback;
    server->_098 = countCallback;
    server->_09C = errorCallback;
    server->_0A0 = NULL;
    server->_0A4 = NULL;
    server->_0D4 = NULL;
    server->_0BC = reported;
    server->_0C4 = FALSE;
    server->_0C8 = arg6;
    server->_104 = 0;
    server->_108 = 0;
    server->_0A8 = NULL;
    server->_0B4 = FALSE;
    server->_110 = 0;
    for (i = 0; i < (s32)ARRAY_LENGTH(server->_084); i++) {
        server->_084[i] = rand() % 255;
    }
    for (i = 0; i < (s32)ARRAY_LENGTH(server->_0D8); i++) {
        server->_0D8[i] = -1;
    }
    server->_100 = 0;
    memset(server->_114, 0, sizeof(server->_114));
    entry = fn_803388DC();
    if (entry != NULL) {
        for (lbl_80640378 = 0; lbl_80640378 < OWN_ADDRESS_COUNT; lbl_80640378++) {
            if (entry->addrList[lbl_80640378] == NULL) {
                break;
            }
            memcpy(&lbl_80620C90[lbl_80640378], entry->addrList[lbl_80640378], sizeof(lbl_80620C90[0]));
        }
    }
    if (reported) {
        BOOL hasHost = lbl_80620CA8[0];
        if (!hasHost) {
            sprintf(host, "%s.master.gs.nintendowifi.net", gameName);
        }
        found = fn_8034E84C(hasHost ? lbl_80620CA8 : host, MASTER_SERVER_PORT, &server->_0CC, NULL);
        if (found == TRUE) {
            SOInetNtoA(server->_0CC.addr); // the text is not used
        }
    } else {
        found = TRUE;
    }
    return found ? UNK_8034DE38_SUCCESS : UNK_8034DE38_NO_HOST;
}

// TODO Name: opens a socket on the first free port of a range of 100
Unk8034DE38Result fn_8034E0A8(s32 *socket, const char *ownAddress, s32 *port) {
    s32 newSocket;
    s32 endPort;
    s32 result = 0;
    s32 newPort = *port;
    SOSockAddrIn address;

    fn_80338FD0();
    newSocket = fn_80337BC4(SO_PF_INET, SO_SOCK_DGRAM, SO_IPPROTO_UDP);
    if (newSocket == -1) {
        return UNK_8034DE38_NO_SOCKET;
    }
    endPort = newPort + 100;
    for (; newPort < endPort; newPort++) {
        fn_8034E84C(ownAddress, newPort, &address, NULL);
        if (address.addr.addr == SOHtoNl(LOCAL_ADDRESS)) {
            address.addr.addr = 0;
        }
        result = fn_80337C64(newSocket, &address, sizeof(address));
        if (result == 0) {
            break;
        }
    }
    if (result != 0) {
        return UNK_8034DE38_SOCKET_ERROR;
    }
    if (newPort == 0) {
        s32 length = sizeof(address);
        if (fn_80337F14(newSocket, &address, &length) != 0) {
            return UNK_8034DE38_SOCKET_ERROR;
        }
        newPort = SONtoHs(address.port);
    }
    *socket = newSocket;
    *port = newPort;
    return UNK_8034DE38_SUCCESS;
}

// TODO Name: starts to report a server on a new socket
Unk8034DE38Result fn_8034E1CC(Unk8034E5C0 **result,
                              const char *ownAddress,
                              s32 port,
                              const char *gameName,
                              const char *key,
                              BOOL reported,
                              BOOL arg6,
                              Unk8034DE38KeyCallback keyCallback,
                              Unk8034DE38IndexedKeyCallback indexedKeyCallback1,
                              Unk8034DE38IndexedKeyCallback indexedKeyCallback2,
                              Unk8034DE38KeyListCallback keyListCallback,
                              Unk8034DE38CountCallback countCallback,
                              Unk8034DE38ErrorCallback errorCallback,
                              void *param) {
    s32 socket;
    Unk8034DE38Result error = fn_8034E0A8(&socket, ownAddress, &port);
    if (error != UNK_8034DE38_SUCCESS) {
        fn_80338FD4();
        return error;
    }
    error = fn_8034DE38(result,
                        socket,
                        port,
                        gameName,
                        key,
                        reported,
                        arg6,
                        keyCallback,
                        indexedKeyCallback1,
                        indexedKeyCallback2,
                        keyListCallback,
                        countCallback,
                        errorCallback,
                        param);
    if (result == NULL) {
        result = &lbl_8063E5A8;
    }
    (*result)->_0C4 = TRUE;
    return error;
}

// TODO Name: sets the function at 0xA0
void fn_8034E2A4(Unk8034E5C0 *server, Unk8034E2A4Callback callback) {
    if (server == NULL) {
        server = lbl_8063E5A8;
    }
    server->_0A0 = callback;
}

// TODO Name: sets the function at 0xA4
void fn_8034E2B8(Unk8034E5C0 *server, Unk8034E2B8Callback callback) {
    if (server == NULL) {
        server = lbl_8063E5A8;
    }
    server->_0A4 = callback;
}

// TODO Name: sets the function at 0xA8
void fn_8034E2CC(Unk8034E5C0 *server, Unk8034E2CCCallback callback) {
    if (server == NULL) {
        server = lbl_8063E5A8;
    }
    server->_0A8 = callback;
}

// TODO Name: reports to the master server, reads the socket and frees the old elements at 0x114
void fn_8034E2E0(Unk8034E5C0 *server) {
    if (server == NULL) {
        server = lbl_8063E5A8;
    }
    if (server->_0BC) {
        fn_8034E4AC(server);
    }
    fn_8034E3F8(server);

    s32 i = 0;
    u32 now = fn_80338FD8();
    for (; i < 40; i++) {
        if (server->_114[i]._0.addr.addr != 0 && now - server->_114[i]._C > 4000) {
            server->_114[i]._0.addr.addr = 0;
        }
    }
}

// TODO Name: gives each message of the socket to fn_8034F81C
void fn_8034E3F8(Unk8034E5C0 *server) {
    SOSockAddrIn address;
    s32 addressLength = sizeof(address);

    if (!server->_0C4) {
        return;
    }
    while (fn_8033884C(server->_000)) {
        s32 length = fn_80337E04(server->_000, lbl_80620CE8, sizeof(lbl_80620CE8) - 1, 0, &address, &addressLength);
        if (length != -1) {
            lbl_80620CE8[length] = '\0';
            fn_8034F81C(server, lbl_80620CE8, length, &address);
        }
    }
}

// TODO Name: reports to the master server when it is time to
void fn_8034E4AC(Unk8034E5C0 *server) {
    u32 now = fn_80338FD8();

    if (server->_000 == -1) {
        return;
    }
    if (server->_0B8 > 0 && now - server->_0AC > 10000) {
        if (server->_0B8 >= 4) {
            server->_0B8 = 0;
            server->_09C(5, "No challenge value was received from the master server.", server->_10C);
            return;
        }
        fn_8035008C(server, UNK_8035008C_START);
        server->_0B8++;
    } else if (server->_0B4 && now - server->_0AC > 10000) {
        fn_8035008C(server, UNK_8035008C_CHANGE);
    } else if (now - server->_0AC > 60000 || server->_0AC == 0 || now < server->_0AC) {
        fn_8035008C(server, UNK_8035008C_AGAIN);
    }
    if (fn_80338FD8() - server->_0B0 > 20000) {
        fn_80350018(server);
    }
}

// TODO Name: reports a change, 10 seconds after the last report at the earliest
void fn_8034E5C0(Unk8034E5C0 *server) {
    if (server == NULL) {
        server = lbl_8063E5A8;
    }
    if (!server->_0BC) {
        return;
    }
    if (fn_80338FD8() - server->_0AC < 10000) {
        server->_0B4 = TRUE;
        return;
    }
    fn_8035008C(server, UNK_8035008C_CHANGE);
    server->_0B4 = FALSE;
}

// TODO Name: makes a last report, and closes the socket if it is its own
void fn_8034E634(Unk8034E5C0 *server) {
    if (server == NULL) {
        server = lbl_8063E5A8;
    }
    if (server->_0BC) {
        fn_8035008C(server, UNK_8035008C_END);
    }
    if (server->_000 != -1 && server->_0C4) {
        fn_80337BFC(server->_000);
    }
    server->_000 = -1;
    server->_0AC = 0;
    if (server->_0C4) {
        fn_80338FD4();
    }
    if (server != &lbl_8044B608) {
        fn_80339338(server);
    }
}

// TODO Name: adds the number of a key to a list
BOOL fn_8034E6D4(Unk8034E6D4 *keys, s32 key) {
    if (keys->mLength >= 254) {
        return FALSE;
    }
    if (key < 1 || key > 254) {
        return FALSE;
    }
    keys->mData[keys->mLength++] = key;
    return TRUE;
}

// Adds a text to a message, cut if it is too long.
static inline BOOL addText(Unk8034E714 *message, const char *text) {
    s32 length = strlen(text) + 1;
    if (length > (s32)(sizeof(message->mData) - message->mLength)) {
        length = sizeof(message->mData) - message->mLength;
    }
    if (length <= 0) {
        return FALSE;
    }
    memcpy(message->mData + message->mLength, text, length);
    message->mLength += length;
    message->mData[message->mLength - 1] = '\0';
    return TRUE;
}

// TODO Name: adds a number to a message, as text
BOOL fn_8034E714(Unk8034E714 *message, s32 value) {
    char text[20];
    sprintf(text, "%d", value);
    return addText(message, text);
}

// TODO Name: adds a text to a message
BOOL fn_8034E7B4(Unk8034E714 *message, const char *text) {
    return addText(message, text);
}

// TODO Name: makes an address from an IP address or the name of a host
BOOL fn_8034E84C(const char *host, s32 port, SOSockAddrIn *address, SOHostEnt **hostEntry) {
    SOHostEnt *entry = NULL;

    address->family = SO_PF_INET;
    address->port = SOHtoNs(port);
    if (host == NULL) {
        address->addr.addr = 0;
    } else {
        address->addr.addr = fn_80337F70(host);
    }
    if (address->addr.addr == 0xFFFFFFFF && strcmp(host, "255.255.255.255") != 0) {
        entry = fn_803380D8(host);
        if (entry == NULL) {
            return FALSE;
        }
        address->addr.addr = ((const SOInAddr *)entry->addrList[0])->addr;
    }
    if (hostEntry != NULL) {
        *hostEntry = entry;
    }
    return TRUE;
}

// Returns the character of 6 bits in the alphabet A-Z, a-z, 0-9, + and /.
static inline u8 encode(u8 value) {
    if (value < 26) {
        return value + 'A';
    }
    if (value < 52) {
        return value - 26 + 'a';
    }
    if (value < 62) {
        return value - 52 + '0';
    }
    if (value == 62) {
        return '+';
    }
    if (value == 63) {
        return '/';
    }
    return 0;
}

// TODO Name: writes data in base 64. Zeros complete the last three bytes, and no '=' marks them
void fn_8034E930(const u8 *data, s32 length, char *text) {
    s32 i = 0;
    s32 j;
    u8 in[3];
    u8 out[4];
    while (i < length) {
        for (j = 0; j < 3; j++, i++) {
            if (i < length) {
                in[j] = *data++;
            } else {
                in[j] = 0;
            }
        }
        out[0] = in[0] >> 2;
        out[1] = ((in[0] & 0x03) << 4) + (in[1] >> 4);
        out[2] = ((in[1] & 0x0F) << 2) + (in[2] >> 6);
        out[3] = in[2] & 0x3F;
        for (j = 0; j < 4; j++) {
            *text++ = encode(out[j]);
        }
    }
    *text = '\0';
}

// TODO Name: encodes data in place with a key. fn_8034F81C calls it with _044 of the server, before fn_8034E930.
void fn_8034EAC8(const u8 *key, s32 keyLength, u8 *data, s32 length) {
    u8 idx;
    u8 swapIdx;
    u8 value;
    u8 sumIdx;
    s16 i;
    u8 state[256];

    for (i = 0; i < 256; i++) {
        state[i] = i;
    }
    idx = 0;
    swapIdx = 0;
    for (i = 0; i < 256; i++) {
        swapIdx = (swapIdx + state[i] + key[idx]) % 256;
        idx = (idx + 1) % keyLength;
        value = state[i];
        state[i] = state[swapIdx];
        state[swapIdx] = value;
    }
    idx = 0;
    swapIdx = 0;
    for (i = 0; i < length; i++) {
        idx = (idx + data[i] + 1) % 256;
        swapIdx = (state[idx] + swapIdx) % 256;
        value = state[idx];
        state[idx] = state[swapIdx];
        state[swapIdx] = value;
        sumIdx = (state[idx] + state[swapIdx]) % 256;
        data[i] ^= state[sumIdx];
    }
}

// TODO Name: adds the values of keys to a message
void fn_8034EEB4(Unk8034E5C0 *server, Unk8034E714 *message, Unk8034EEB4Type type, s32 count, const u8 *keys) {
    Unk8034E6D4 list;
    s32 elementCount;
    s32 length;
    s32 i;
    s32 j;

    list.mLength = 0;
    if (count == 0) {
        return;
    }
    if (type == UNK_8034EEB4_INDEXED_1 || type == UNK_8034EEB4_INDEXED_2) {
        if (sizeof(message->mData) - message->mLength < sizeof(u16)) {
            return;
        }
        elementCount = server->_098(type, server->_10C);
        u16 value = SOHtoNs(elementCount);
        memcpy(message->mData + message->mLength, &value, sizeof(value));
        message->mLength += sizeof(value);
    } else {
        elementCount = 1;
    }
    if (count == ALL_KEYS) {
        server->_094(type, &list, server->_10C);
        for (i = 0; i < list.mLength; i++) {
            const char *name = lbl_8044BB78[list.mData[i]];
            if (name == NULL) {
                name = "unknown";
            }
            addText(message, name);
            if (type == UNK_8034EEB4_SERVER) {
                length = message->mLength;
                server->_088(list.mData[i], message, server->_10C);
                if (length == message->mLength) {
                    addText(message, "");
                }
            }
        }
        if ((s32)sizeof(message->mData) - message->mLength < 1) {
            return;
        }
        message->mData[message->mLength++] = '\0';
        keys = list.mData;
        count = list.mLength;
        if (type == UNK_8034EEB4_SERVER) {
            return;
        }
    }
    for (j = 0; j < elementCount; j++) {
        for (i = 0; i < count; i++) {
            length = message->mLength;
            if (type == UNK_8034EEB4_SERVER) {
                server->_088(keys[i], message, server->_10C);
            } else if (type == UNK_8034EEB4_INDEXED_1) {
                server->_08C(keys[i], j, message, server->_10C);
            } else if (type == UNK_8034EEB4_INDEXED_2) {
                server->_090(keys[i], j, message, server->_10C);
            }
            if (length == message->mLength) {
                addText(message, "");
            }
        }
    }
}

// TODO Name: writes a part of a split answer. Returns whether to send it, and state->_000 is 3 after the last one
BOOL fn_8034F1C8(Unk8034E5C0 *server, Unk8034E714 *message, Unk8034F1C8 *state) {
    if (state->_000 < UNK_8034EEB4_SERVER || state->_000 >= UNK_8034EEB4_COUNT) {
        return FALSE;
    }
    if ((s32)(sizeof(message->mData) - message->mLength) < 32) {
        return FALSE;
    }
    addText(message, "splitnum");
    s32 position = message->mLength++;
    message->mData[position] = state->_004++;
    while (state->_000 < UNK_8034EEB4_COUNT) {
        if (state->_014.mLength == 0) {
            server->_094(state->_000, &state->_014, server->_10C);
        }
        if (state->_00C == 0 && state->_000 != UNK_8034EEB4_SERVER) {
            state->_00C = server->_098(state->_000, server->_10C);
        }
        if ((s32)(sizeof(message->mData) - message->mLength) < 100) {
            return TRUE;
        }
        message->mData[message->mLength++] = state->_000;
        while (state->_008 < state->_014.mLength) {
            u8 key = state->_014.mData[state->_008];
            const char *name = lbl_8044BB78[key];
            if (!addText(message, name)) {
                return TRUE;
            }
            if (state->_000 == UNK_8034EEB4_SERVER) {
                server->_088(key, message, server->_10C);
                if ((s32)(sizeof(message->mData) - message->mLength) < 1) {
                    return TRUE;
                }
            } else {
                if ((s32)(sizeof(message->mData) - message->mLength) < 1) {
                    return TRUE;
                }
                message->mData[message->mLength++] = state->_010;
                while (state->_010 < state->_00C) {
                    if (state->_000 == UNK_8034EEB4_INDEXED_1) {
                        server->_08C(key, state->_010, message, server->_10C);
                    } else if (state->_000 == UNK_8034EEB4_INDEXED_2) {
                        server->_090(key, state->_010, message, server->_10C);
                    }
                    if ((s32)(sizeof(message->mData) - message->mLength) < 1) {
                        return TRUE;
                    }
                    state->_010++;
                }
                if ((s32)(sizeof(message->mData) - message->mLength) > 0) {
                    message->mData[message->mLength++] = '\0';
                }
            }
            state->_010 = 0;
            state->_008++;
        }
        if ((s32)(sizeof(message->mData) - message->mLength) > 0) {
            message->mData[message->mLength++] = '\0';
        }
        state->_008 = 0;
        state->_000 = (Unk8034EEB4Type)(state->_000 + 1);
        state->_00C = 0;
        state->_010 = 0;
        state->_014.mLength = 0;
    }
    message->mData[position] |= 0x80;
    return TRUE;
}

// TODO Name: sends the values of the keys that a packet asks for
void fn_8034F518(Unk8034E5C0 *server, Unk8034E714 *message, const u8 *data, s32 length, const SOSockAddrIn *address) {
    u8 count0;
    u8 count1;
    u8 count2;
    u8 flags = 0;
    const u8 *keys0 = NULL;
    const u8 *keys1 = NULL;
    const u8 *keys2 = NULL;

    if (length < 3) {
        return;
    }
    count0 = *data++;
    length--;
    if (count0 != 0 && count0 != ALL_KEYS) {
        keys0 = data;
        data += count0;
        length -= count0;
    }
    if (length < 2) {
        return;
    }
    count1 = *data++;
    length--;
    if (count1 != 0 && count1 != ALL_KEYS) {
        keys1 = data;
        data += count1;
        length -= count1;
    }
    if (length < 1) {
        return;
    }
    count2 = *data++;
    length--;
    if (count2 != 0 && count2 != ALL_KEYS) {
        keys2 = data;
        data += count2;
        length -= count2;
    }
    if (length < 0) {
        return;
    }
    if (length > 0) {
        flags = *data;
    }
    if ((flags & UNK_8034F518_SPLIT) == UNK_8034F518_SPLIT) {
        Unk8034F1C8 state;
        state._004 = 0;
        state._000 = UNK_8034EEB4_SERVER;
        state._008 = 0;
        state._00C = 0;
        state._010 = 0;
        state._014.mLength = 0;
        while (fn_8034F1C8(server, message, &state) == TRUE) {
            fn_80337E94(server->_000, message->mData, message->mLength, 0, address, sizeof(*address));
            message->mLength = ANSWER_HEADER_SIZE;
            if (state._004 > LAST_PART) {
                break;
            }
        }
    } else {
        fn_8034EEB4(server, message, UNK_8034EEB4_SERVER, count0, keys0);
        fn_8034EEB4(server, message, UNK_8034EEB4_INDEXED_1, count1, keys1);
        fn_8034EEB4(server, message, UNK_8034EEB4_INDEXED_2, count2, keys2);
        fn_80337E94(server->_000, message->mData, message->mLength, 0, address, sizeof(*address));
    }
}

// TODO Name: gives the data of a message to the function at 0xA0 or 0xA4
void fn_8034F6D8(Unk8034E5C0 *server, char *data, s32 length) {
    u8 start[6] = {0xFD, 0xFC, 0x1E, 0x66, 0x6A, 0xB2}; // the bytes of lbl_8063E768
    BOOL found = TRUE;
    s32 cookie;

    if (length >= (s32)(sizeof(start) + sizeof(cookie))) {
        for (s32 i = 0; i < (s32)ARRAY_LENGTH(start); i++) {
            if (start[i] != (u8)data[i]) {
                found = FALSE;
                break;
            }
        }
    } else {
        found = FALSE;
    }
    if (found) {
        memcpy(&cookie, data + sizeof(start), sizeof(cookie));
        if (server->_0A0 != NULL) {
            server->_0A0(SONtoHl(cookie), server->_10C);
        }
    } else if (server->_0A4 != NULL) {
        server->_0A4(data, length, server->_10C);
    }
}

// TODO Name: sends a message of type 8 to the master server
void fn_80350018(Unk8034E5C0 *server) {
    Unk8034E714 message;

    message.mLength = 0;
    message.mData[0] = 8;
    memcpy(&message.mData[1], server->_084, sizeof(server->_084));
    message.mLength = 1 + sizeof(server->_084);
    fn_80337E94(server->_000, message.mData, message.mLength, 0, &server->_0CC, sizeof(server->_0CC));
    server->_0B0 = fn_80338FD8();
}

// TODO Name: gives a name to a key. The keys below 50 have theirs already
void fn_803507CC(s32 key, const char *name) {
    if (key < 50 || key > 254) {
        return;
    }
    lbl_8044BB78[key] = name;
}

// TODO Name: makes a buffer larger
BOOL fn_803507F4(Unk80350ABC *buffer, s32 growth) {
    if (buffer == NULL) {
        return FALSE;
    }
    if (growth <= 0) {
        return FALSE;
    }
    s32 size = buffer->mSize + growth;
    char *data = (char *)fn_80339324(buffer->mData, size);
    if (data == NULL) {
        return FALSE;
    }
    buffer->mData = data;
    buffer->mSize = size;
    return TRUE;
}

// TODO Name: makes an empty buffer in a memory that cannot grow
BOOL fn_80350970(Unk80351284 *request, Unk80350ABC *buffer, char *data, s32 size) {
    if (request == NULL) {
        return FALSE;
    }
    if (buffer == NULL) {
        return FALSE;
    }
    if (data == NULL) {
        return FALSE;
    }
    if (size <= 0) {
        return FALSE;
    }
    buffer->_00 = request;
    buffer->mData = data;
    buffer->mSize = size;
    buffer->mLength = 0;
    buffer->_10 = 0;
    buffer->_14 = 0;
    buffer->_18 = TRUE;
    buffer->_1C = TRUE;
    buffer->_20 = FALSE;
    buffer->mData[0] = '\0';
    return TRUE;
}

// TODO Name: makes a buffer of data that cannot change
BOOL fn_803509E8(Unk80351284 *request, Unk80350ABC *buffer, char *data, s32 size) {
    if (request == NULL) {
        return FALSE;
    }
    if (buffer == NULL) {
        return FALSE;
    }
    if (data == NULL) {
        return FALSE;
    }
    if (size <= 0) {
        return FALSE;
    }
    buffer->_00 = request;
    buffer->mData = data;
    buffer->mSize = size;
    buffer->_10 = 0;
    buffer->_14 = 0;
    buffer->_18 = TRUE;
    buffer->_1C = TRUE;
    buffer->_20 = TRUE;
    buffer->mLength = size;
    return TRUE;
}

// TODO Name: frees the data of a buffer
void fn_80350A5C(Unk80350ABC *buffer) {
    if (buffer != NULL && buffer->mData != NULL) {
        if (!buffer->_1C) {
            fn_80339338(buffer->mData);
        }
        memset(buffer, 0, sizeof(*buffer));
    }
}

// TODO Name: adds a header, "name: value"
BOOL fn_80350E04(Unk80350ABC *buffer, const char *name, const char *value) {
    if (!fn_80350ABC(buffer, name, 0)) {
        return FALSE;
    }
    if (!fn_80350ABC(buffer, ": ", 2)) {
        return FALSE;
    }
    if (!fn_80350ABC(buffer, value, 0)) {
        return FALSE;
    }
    if (!fn_80350ABC(buffer, "\r\n", 2)) {
        return FALSE;
    }
    return TRUE;
}

// TODO Name: adds a number, as text
BOOL fn_80350FE4(Unk80350ABC *buffer, s32 value) {
    char text[16];
    sprintf(text, "%d", value);
    return fn_80350ABC(buffer, text, 0);
}

// TODO Name: empties a buffer
void fn_80351030(Unk80350ABC *buffer) {
    buffer->mLength = 0;
    buffer->_10 = 0;
    if (!buffer->_20) {
        buffer->mData[0] = '\0';
    }
}

// TODO Name: sends the buffer at 0x54 until its end or until the socket is full
BOOL fn_80351054(Unk80351284 *request) {
    BOOL writable;
    BOOL failed;
    s32 result;

    do {
        result = fn_80337FB0(request->_04C, NULL, &writable, &failed);
        if (result == -1 || (result == 1 && failed)) {
            request->_120 = TRUE;
            request->_03C = UNK_80353C6C_SOCKET_ERROR;
            if (result == -1) {
                request->_050 = fn_80337FA8(request->_04C);
            } else {
                request->_050 = 0;
            }
            return FALSE;
        }
        if (result < 1 || !writable) {
            return TRUE;
        }
        result =
            fn_8035157C(request, request->_054.mData + request->_054._10, request->_054.mLength - request->_054._10);
        if (result == -1) {
            return FALSE;
        }
        request->_054._10 += result;
    } while (request->_054._10 < request->_054.mLength);
    return TRUE;
}

// TODO Name: reads bytes from a buffer
BOOL fn_80351148(Unk80350ABC *buffer, void *data, s32 length) {
    if (length == 0) {
        return TRUE;
    }
    if (buffer->mLength < length) {
        return FALSE;
    }
    memcpy(data, buffer->mData + buffer->_10, length);
    buffer->_10 += length;
    return TRUE;
}

// TODO Name: calls the function at 0x44. The data is not freed when it returns FALSE
void fn_803511C4(Unk80351284 *request) {
    if (request->_044 != NULL) {
        char *data;
        if (request->_00C == UNK_803567B0_KEEP) {
            data = request->_0E4.mData;
        } else {
            data = NULL;
        }
        BOOL freeData = request->_044(request->_004, request->_03C, data, request->_124, request->_048);
        if (data != NULL && !freeData) {
            request->_0E4._1C = TRUE;
        }
    }
}

// TODO Name: calls the function at 0x40
void fn_8035124C(Unk80351284 *request, const char *data, s32 length) {
    if (request->_040 != NULL) {
        request->_040(request->_004, request->_010, data, length, request->_124, request->_128, request->_048);
    }
}

// TODO Name: calls the function at 0x174
void fn_80351284(Unk80351284 *request) {
    if (request->_174 != NULL) {
        request->_174(request->_004,
                      request->_16C,
                      request->_170,
                      request->_168,
                      fn_80335EE8(request->_164),
                      request->_048);
    }
}

void fn_803512E4(void) {}

void fn_803512E8(void) {}

void fn_803512EC(void) {}

void fn_803512F0(void) {}

// TODO Name: decrypts the buffer at 0xC0 into the buffer at 0x9C
BOOL fn_803512F4(Unk80351284 *request) {
    s32 sourceLength = 0;
    s32 length = 0;
    Unk80350C2CResult result;

    do {
        do {
            const char *source = request->_0C0.mData + request->_0C0._10;
            sourceLength = request->_0C0.mLength - request->_0C0._10;
            char *destination = request->_09C.mData + request->_09C.mLength;
            length = request->_09C.mSize - request->_09C.mLength;
            result = request->_190._1C(request, &request->_190, source, &sourceLength, destination, &length);
            if (result == UNK_80350C2C_NO_SPACE) {
                if (!fn_803507F4(&request->_09C, request->_09C._14)) {
                    return FALSE;
                }
            } else if (result == UNK_80350C2C_FAILED) {
                return FALSE;
            }
        } while (result == UNK_80350C2C_NO_SPACE && length == 0);
        if (sourceLength > request->_0C0.mLength) {
            return FALSE;
        }
        request->_0C0._10 += sourceLength;
        request->_09C.mLength += length;
    } while (length > 0);

    if (request->_0C0._10 > 255) {
        s32 left = request->_0C0.mLength - request->_0C0._10;
        if (left == 0) {
            fn_80351030(&request->_0C0);
        } else {
            memmove(request->_0C0.mData, request->_0C0.mData + request->_0C0._10, left);
            request->_0C0.mLength = left;
            request->_0C0._10 = 0;
        }
    }
    return TRUE;
}

// TODO Name: reads the socket. The byte after the data is set to 0
Unk80351444Result fn_80351444(Unk80351284 *request, char *data, s32 *length) {
    s32 size = *length - 1;

    if (request->_158) {
        u32 now = fn_80338FD8();
        if (now < request->_15C + lbl_8063E654) {
            return UNK_80351444_NOTHING;
        }
        request->_15C = now;
        size = size < lbl_8063E650 ? size : lbl_8063E650;
    }

    s32 result = fn_80337DD0(request->_04C, data, size, 0);
    if (result == -1) {
        s32 error = fn_80337FA8(request->_04C);
        if (error == UNK_80337FA8_56) {
            request->_154 = TRUE;
            return UNK_80351444_CLOSED;
        }
        if (error == UNK_80337FA8_6 || error == UNK_80337FA8_26 || error == UNK_80337FA8_76) {
            return UNK_80351444_NOTHING;
        }
        request->_050 = error;
        request->_120 = TRUE;
        request->_03C = UNK_80353C6C_SOCKET_ERROR;
        request->_154 = TRUE;
        return UNK_80351444_FAILED;
    }
    if (result == 0) {
        request->_154 = TRUE;
        return UNK_80351444_CLOSED;
    }
    data[result] = '\0';
    *length = result;
    return UNK_80351444_DATA;
}

// TODO Name: writes to the socket and returns the number of bytes, or -1 after an error
s32 fn_8035157C(Unk80351284 *request, const char *data, s32 length) {
    if (data == NULL || length == 0) {
        return 0;
    }
    s32 sent = fn_80337E60(request->_04C, data, length, 0);
    if (sent == -1) {
        s32 error = fn_80337FA8(request->_04C);
        if (error == UNK_80337FA8_6 || error == UNK_80337FA8_26 || error == UNK_80337FA8_76) {
            return 0;
        }
        request->_050 = error;
        request->_120 = TRUE;
        request->_03C = UNK_80353C6C_SOCKET_ERROR;
        return -1;
    }
    if (request->_010 == UNK_80353D2C_SEND_ELEMENTS && !request->_17C) {
        request->_16C += sent;
    }
    return sent;
}

// TODO Name: sends data, encrypted if the connection is. What the socket does not take stays in the buffer at 0x54
Unk80351638Result fn_80351638(Unk80351284 *request, const char *data, s32 length) {
    s32 sent = 0;

    if (request->_190._04 && request->_190._0C == TRUE) {
        if (!fn_80350C2C(&request->_054, data, length)) {
            return UNK_80351638_FAILED;
        }
        if (!fn_80351054(request)) {
            return UNK_80351638_FAILED;
        }
        if (request->_054._10 >= request->_054.mLength) {
            fn_80351030(&request->_054);
            return UNK_80351638_SENT;
        }
        return UNK_80351638_LATER;
    }
    if (request->_054._10 >= request->_054.mLength) {
        sent = fn_8035157C(request, data, length);
        if (sent == -1) {
            return UNK_80351638_FAILED;
        }
        if (sent == length) {
            return UNK_80351638_SENT;
        }
    }
    if (!fn_80350ABC(&request->_054, data + sent, length - sent)) {
        return UNK_80351638_FAILED;
    }
    return UNK_80351638_LATER;
}

// TODO Name: index of a free request. Adds 4 requests when there is none, and returns -1 without memory
s32 fn_80351754() {
    s32 i;

    for (i = 0; i < lbl_80640390; i++) {
        if (!lbl_80640394[i]->_000) {
            return i;
        }
    }

    s32 oldCount = lbl_80640390;
    s32 count = oldCount + 4;
    Unk80351284 **requests = (Unk80351284 **)fn_80339324(lbl_80640394, count * sizeof(*requests));
    if (requests == NULL) {
        return -1;
    }
    lbl_80640394 = requests;
    for (i = oldCount; i < count; i++) {
        lbl_80640394[i] = (Unk80351284 *)fn_80339314(sizeof(Unk80351284));
        if (lbl_80640394[i] == NULL) {
            for (i--; i >= oldCount; i--) {
                fn_80339338(lbl_80640394[i]);
            }
            return -1;
        }
        lbl_80640394[i]->_000 = FALSE;
    }
    lbl_80640390 = count;
    return oldCount;
}

// TODO Name: makes a request, or returns NULL without memory
Unk80351284 *fn_80351860() {
    fn_803512EC();
    s32 index = fn_80351754();
    if (index == -1) {
        fn_803512F0();
        return NULL;
    }

    Unk80351284 *request = lbl_80640394[index];
    memset(request, 0, sizeof(*request));
    request->_000 = TRUE;
    request->_004 = index;
    request->_008 = lbl_80640388++;
    request->_00C = UNK_803567B0_KEEP;
    request->_010 = UNK_80353D2C_START;
    request->_014 = NULL;
    request->_018 = NULL;
    request->_01C = 0;
    request->_020 = 0;
    request->_024 = NULL;
    request->_02C = NULL;
    request->_030 = 0;
    request->_034 = FALSE;
    request->_038 = FALSE;
    request->_03C = UNK_80353C6C_SUCCESS;
    request->_040 = NULL;
    request->_044 = NULL;
    request->_048 = NULL;
    request->_04C = -1;
    request->_050 = 0;
    request->_108 = FALSE;
    request->_10C = 0;
    request->_110 = 0;
    request->_114 = 0;
    request->_118 = 0;
    request->_11C = 0;
    request->_120 = FALSE;
    request->_124 = 0;
    request->_128 = -1;
    request->_12C = NULL;
    request->_130 = 0;
    request->_134 = FALSE;
    request->_150 = FALSE;
    request->_158 = FALSE;
    request->_15C = 0;
    request->_160 = NULL;
    request->_184 = 500;
    request->_18C = 80;
    request->_188 = NULL;
    request->_190._00 = NULL;
    request->_1B0 = NULL;

    BOOL success = fn_80350874(request, &request->_054, 0x800, 0x1000);
    if (success) {
        success = fn_80350874(request, &request->_078, 0x800, 0x400);
    }
    if (success) {
        success = fn_80350874(request, &request->_09C, 0x800, 0x800);
    }
    if (success) {
        success = fn_80350874(request, &request->_0C0, 0x800, 0x400);
    }
    if (!success) {
        fn_80351A24(request);
        fn_803512F0();
        return NULL;
    }
    lbl_8064038C++;
    fn_803512F0();
    return request;
}

// TODO Name: closes the socket of a request and frees its data
BOOL fn_80351A24(Unk80351284 *request) {
    if (request == NULL) {
        return FALSE;
    }
    if (!request->_000) {
        return FALSE;
    }
    if (request->_004 < 0) {
        return FALSE;
    }
    if (request->_004 >= lbl_80640390) {
        return FALSE;
    }
    fn_803512EC();
    fn_80339338(request->_014);
    fn_80339338(request->_018);
    fn_80339338(request->_024);
    fn_80339338(request->_02C);
    fn_80339338(request->_12C);
    fn_80339338(request->_188);
    if (request->_04C != -1) {
        fn_80337C30(request->_04C, 2);
        fn_80337BFC(request->_04C);
    }
    fn_80350A5C(&request->_054);
    fn_80350A5C(&request->_078);
    fn_80350A5C(&request->_09C);
    fn_80350A5C(&request->_0C0);
    fn_80350A5C(&request->_0E4);
    if (request->_164 != NULL) {
        fn_8035498C(request);
    }
    if (request->_160 != NULL && fn_80354240(request->_160)) {
        fn_80354248(request->_160);
        request->_160 = NULL;
    }
    if (request->_190._08) {
        if (request->_190._14 != NULL) {
            request->_190._14(request, &request->_190);
        }
        request->_190._08 = FALSE;
    }
    request->_000 = FALSE;
    lbl_8064038C--;
    fn_803512F0();
    return TRUE;
}

// TODO Name: request of an index, or NULL
Unk80351284 *fn_80351B98(s32 index) {
    fn_803512EC();
    if (index < 0 || index >= lbl_80640390) {
        fn_803512F0();
        return NULL;
    }
    Unk80351284 *request = lbl_80640394[index];
    if (!request->_000) {
        request = NULL;
    }
    fn_803512F0();
    return request;
}

// TODO Name: calls a function for each request
void fn_80351C08(Unk80351C08Callback callback) {
    if (lbl_8064038C <= 0) {
        return;
    }
    fn_803512EC();
    for (s32 i = 0; i < lbl_80640390; i++) {
        if (lbl_80640394[i]->_000) {
            callback(lbl_80640394[i]);
        }
    }
    fn_803512F0();
}

// TODO Name: starts a request again with the address at 0x12C
void fn_80351C94(Unk80351284 *request) {
    request->_010 = UNK_80353D2C_START;
    if (request->_1B0 != NULL) {
        fn_80338D48(request->_1B0);
        fn_80339338(request->_1B0);
        request->_1B0 = NULL;
    }
    fn_80339338(request->_014);
    request->_014 = request->_12C;
    request->_12C = NULL;
    fn_80339338(request->_018);
    request->_018 = NULL;
    request->_01C = 0;
    request->_020 = 0;
    fn_80339338(request->_024);
    request->_024 = NULL;
    fn_80337C30(request->_04C, 2);
    fn_80337BFC(request->_04C);
    request->_04C = -1;
    fn_80351030(&request->_054);
    fn_80351030(&request->_078);
    fn_80351030(&request->_09C);
    fn_80351030(&request->_0C0);
    request->_10C = 0;
    request->_110 = 0;
    request->_114 = 0;
    request->_118 = 0;
    request->_11C = 0;
    request->_154 = FALSE;
    if (request->_190._08) {
        if (request->_190._14 != NULL) {
            request->_190._14(request, &request->_190);
        }
        request->_190._08 = FALSE;
        if (strncmp("https://", request->_014, 8) != 0) {
            request->_190._04 = FALSE;
            request->_190._00 = NULL;
        }
    }
    request->_130++;
}

// TODO Name: sets whether a connection is encrypted. An encryption that has started cannot be removed, and
// "https://" needs one
BOOL fn_80351EA0(s32 index, BOOL encrypted) {
    Unk80351284 *request = fn_80351B98(index);

    if (request == NULL) {
        return FALSE;
    }
    if (request->_190._04 == encrypted) {
        return TRUE;
    }
    if (request->_190._00 != NULL && request->_190._04 != encrypted) {
        return FALSE;
    }
    if (!encrypted && strncmp(request->_014, "https://", 8) == 0) {
        return FALSE;
    }
    request->_190._04 = encrypted;
    if (!encrypted) {
        request->_190._00 = NULL;
        return TRUE;
    }
    request->_190._00 = NULL;
    request->_190._10 = fn_80352550;
    request->_190._14 = fn_80352724;
    request->_190._18 = fn_8035277C;
    request->_190._1C = fn_80352998;
    request->_190._08 = FALSE;
    request->_190._0C = FALSE;
    return TRUE;
}

// Reads a number of at most 4 bytes, highest byte first.
static inline BOOL readNumber(Unk80350ABC *buffer, u32 size, s32 *number) {
    if (size > sizeof(*number)) {
        return FALSE;
    }
    if (!fn_80351148(buffer, (char *)number + (sizeof(*number) - size), size)) {
        return FALSE;
    }
    *number = SOHtoNl(*number);
    return TRUE;
}

// TODO Name: reads the byte 0x30 and a length, which is in the next byte or in the bytes that it counts
BOOL fn_80351FA0(Unk80350ABC *buffer, s32 *length) {
    char byte = '\0';

    if (!fn_80351148(buffer, &byte, sizeof(byte))) {
        return FALSE;
    }
    if (byte != 0x30) {
        return FALSE;
    }
    if (!fn_80351148(buffer, &byte, sizeof(byte))) {
        return FALSE;
    }
    if ((byte & 0x80) == 0x80) {
        s32 number = 0;
        byte ^= 0x80;
        if (!readNumber(buffer, byte, &number)) {
            return FALSE;
        }
        if (number > buffer->mLength - buffer->_10) {
            return FALSE;
        }
        *length = number;
        return TRUE;
    }
    if (byte > buffer->mLength - buffer->_10) {
        return FALSE;
    }
    *length = byte;
    return TRUE;
}

// TODO Name: makes the keys of an encrypted connection from what both sides sent
void fn_803520FC(Unk80352550 *state) {
    Unk8033C430 firstHash;
    Unk80336CA4 hash;
    u8 keys[DIGEST_SIZE * 4];
    u8 digest[SECOND_DIGEST_SIZE];

    fn_8033C430(&firstHash);
    fn_8033C68C(&firstHash, (const u8 *)"A", 1);
    fn_8033C68C(&firstHash, state->_6A4, sizeof(state->_6A4));
    fn_8033C68C(&firstHash, state->_684, sizeof(state->_684));
    fn_8033C68C(&firstHash, state->_664, sizeof(state->_664));
    fn_8033C49C(&firstHash, digest);
    fn_80336CA4(&hash);
    fn_80336CE4(&hash, state->_6A4, sizeof(state->_6A4));
    fn_80336CE4(&hash, digest, sizeof(digest));
    fn_80336DD0(state->_6D4, &hash);

    fn_8033C430(&firstHash);
    fn_8033C68C(&firstHash, (const u8 *)"BB", 2);
    fn_8033C68C(&firstHash, state->_6A4, sizeof(state->_6A4));
    fn_8033C68C(&firstHash, state->_684, sizeof(state->_684));
    fn_8033C68C(&firstHash, state->_664, sizeof(state->_664));
    fn_8033C49C(&firstHash, digest);
    fn_80336CA4(&hash);
    fn_80336CE4(&hash, state->_6A4, sizeof(state->_6A4));
    fn_80336CE4(&hash, digest, sizeof(digest));
    fn_80336DD0(state->_6D4 + DIGEST_SIZE, &hash);

    fn_8033C430(&firstHash);
    fn_8033C68C(&firstHash, (const u8 *)"CCC", 3);
    fn_8033C68C(&firstHash, state->_6A4, sizeof(state->_6A4));
    fn_8033C68C(&firstHash, state->_684, sizeof(state->_684));
    fn_8033C68C(&firstHash, state->_664, sizeof(state->_664));
    fn_8033C49C(&firstHash, digest);
    fn_80336CA4(&hash);
    fn_80336CE4(&hash, state->_6A4, sizeof(state->_6A4));
    fn_80336CE4(&hash, digest, sizeof(digest));
    fn_80336DD0(state->_6D4 + DIGEST_SIZE * 2, &hash);

    fn_8033C430(&firstHash);
    fn_8033C68C(&firstHash, (const u8 *)"A", 1);
    fn_8033C68C(&firstHash, state->_6D4, sizeof(state->_6D4));
    fn_8033C68C(&firstHash, state->_664, sizeof(state->_664));
    fn_8033C68C(&firstHash, state->_684, sizeof(state->_684));
    fn_8033C49C(&firstHash, digest);
    fn_80336CA4(&hash);
    fn_80336CE4(&hash, state->_6D4, sizeof(state->_6D4));
    fn_80336CE4(&hash, digest, sizeof(digest));
    fn_80336DD0(keys, &hash);

    fn_8033C430(&firstHash);
    fn_8033C68C(&firstHash, (const u8 *)"BB", 2);
    fn_8033C68C(&firstHash, state->_6D4, sizeof(state->_6D4));
    fn_8033C68C(&firstHash, state->_664, sizeof(state->_664));
    fn_8033C68C(&firstHash, state->_684, sizeof(state->_684));
    fn_8033C49C(&firstHash, digest);
    fn_80336CA4(&hash);
    fn_80336CE4(&hash, state->_6D4, sizeof(state->_6D4));
    fn_80336CE4(&hash, digest, sizeof(digest));
    fn_80336DD0(keys + DIGEST_SIZE, &hash);

    fn_8033C430(&firstHash);
    fn_8033C68C(&firstHash, (const u8 *)"CCC", 3);
    fn_8033C68C(&firstHash, state->_6D4, sizeof(state->_6D4));
    fn_8033C68C(&firstHash, state->_664, sizeof(state->_664));
    fn_8033C68C(&firstHash, state->_684, sizeof(state->_684));
    fn_8033C49C(&firstHash, digest);
    fn_80336CA4(&hash);
    fn_80336CE4(&hash, state->_6D4, sizeof(state->_6D4));
    fn_80336CE4(&hash, digest, sizeof(digest));
    fn_80336DD0(keys + DIGEST_SIZE * 2, &hash);

    fn_8033C430(&firstHash);
    fn_8033C68C(&firstHash, (const u8 *)"DDDD", 4);
    fn_8033C68C(&firstHash, state->_6D4, sizeof(state->_6D4));
    fn_8033C68C(&firstHash, state->_664, sizeof(state->_664));
    fn_8033C68C(&firstHash, state->_684, sizeof(state->_684));
    fn_8033C49C(&firstHash, digest);
    fn_80336CA4(&hash);
    fn_80336CE4(&hash, state->_6D4, sizeof(state->_6D4));
    fn_80336CE4(&hash, digest, sizeof(digest));
    fn_80336DD0(keys + DIGEST_SIZE * 3, &hash);

    memcpy(state->_320, keys, DIGEST_SIZE);
    memcpy(state->_334, keys + DIGEST_SIZE, DIGEST_SIZE);
    memcpy(state->_348, keys + DIGEST_SIZE * 2, DIGEST_SIZE);
    memcpy(state->_358, keys + DIGEST_SIZE * 3, DIGEST_SIZE);
    state->_388 = DIGEST_SIZE;
    state->_38C = DIGEST_SIZE;
    state->_390 = DIGEST_SIZE;
    state->_394 = DIGEST_SIZE;
    fn_8033BF60(&state->_3A0, state->_348, state->_390);
    fn_8033BF60(&state->_4A2, state->_358, state->_394);
}

// TODO Name: starts the encryption of a connection: sends the first message
Unk80350C2CResult fn_80352550(Unk80351284 *request, Unk80350C2C *encryption) {
    Unk80352550Message message;
    u32 length;
    u32 innerLength;
    u32 zero;

    if (request->_054.mSize - request->_054.mLength < sizeof(message)) {
        return UNK_80350C2C_NO_SPACE;
    }
    encryption->_00 = fn_80339314(sizeof(Unk80352550));
    if (encryption->_00 == NULL) {
        return UNK_80350C2C_FAILED;
    }
    memset(encryption->_00, 0, sizeof(Unk80352550));
    Unk80352550 *state = (Unk80352550 *)encryption->_00;
    encryption->_08 = TRUE;
    encryption->_0C = FALSE;
    fn_80336CA4(&state->_5A4);
    fn_8033C430(&state->_5FC);
    message._00 = UNK_80352998_SETUP;
    message._01 = 3;
    message._02 = 0;
    length = SOHtoNl(sizeof(message) - offsetof(Unk80352550Message, _05));
    memcpy(message._03, (u8 *)&length + 2, sizeof(message._03));
    message._05 = 1;
    message._09 = 3;
    message._0A = 0;
    innerLength = SOHtoNl(sizeof(message) - offsetof(Unk80352550Message, _09));
    memcpy(message._06, (u8 *)&innerLength + 1, sizeof(message._06));
    zero = SOHtoNl(0);
    memcpy(message._0B, &zero, sizeof(message._0B));
    fn_80339060(fn_80338FD8());
    for (s32 i = 0; i < (s32)ARRAY_LENGTH(message._0F); i++) {
        message._0F[i] = fn_80339078(0, 255);
    }
    memcpy(state->_684, message._0B, sizeof(message._0B));
    memcpy(state->_684 + sizeof(message._0B), message._0F, sizeof(message._0F));
    message._2B = 0;
    message._2C = SOHtoNs(sizeof(message._2E));
    for (s32 i = 0; i < (s32)ARRAY_LENGTH(message._2E); i++) {
        message._2E[i] = SOHtoNs(lbl_80402560[i]._0);
    }
    message._30 = 1;
    message._31 = 0;
    fn_80336CE4(&state->_5A4, &message._05, sizeof(message) - offsetof(Unk80352550Message, _05));
    fn_8033C68C(&state->_5FC, &message._05, sizeof(message) - offsetof(Unk80352550Message, _05));
    return !fn_80350ABC(&request->_054, (char *)&message, sizeof(message)) ? UNK_80350C2C_NO_SPACE :
                                                                             UNK_80350C2C_SUCCESS;
}

// TODO Name: ends the encryption of a connection
Unk80350C2CResult fn_80352724(Unk80351284 *, Unk80350C2C *encryption) {
    if (encryption != NULL) {
        if (encryption->_00 != NULL) {
            fn_80339338(encryption->_00);
            encryption->_00 = NULL;
        }
        encryption->_08 = FALSE;
        encryption->_0C = FALSE;
    }
    return UNK_80350C2C_SUCCESS;
}

// TODO Name: encrypts data; adds a header of 5 bytes and the hash of the data
Unk80350C2CResult fn_8035277C(
    Unk80351284 *, Unk80350C2C *encryption, const char *source, s32 sourceLength, char *destination, s32 *length) {
    Unk80336CA4 hash;
    u8 digest[DIGEST_SIZE];
    u32 number;
    u16 shortLength;

    if (encryption != NULL) {
        Unk80352550 *state = (Unk80352550 *)encryption->_00;
        if (state == NULL || !encryption->_0C) {
            if (sourceLength > *length) {
                return UNK_80350C2C_NO_SPACE;
            }
            memcpy(destination, source, sourceLength);
            *length += sourceLength; // the other branch subtracts what it writes
        } else {
            shortLength = SOHtoNs(sourceLength);
            if (*length < sourceLength + ENCRYPTED_HEADER_SIZE) {
                return UNK_80350C2C_NO_SPACE;
            }
            destination[0] = UNK_80352998_DATA;
            destination[1] = 3;
            destination[2] = 0;
            fn_80336CA4(&hash);
            fn_80336CE4(&hash, state->_320, state->_388);
            fn_80336CE4(&hash, (const u8 *)HASH_PADDING_1, HASH_PADDING_SIZE);
            fn_80336CE4(&hash, state->_310, sizeof(state->_310));
            fn_80336CE4(&hash, (const u8 *)"\x17", 1); // UNK_80352998_DATA
            fn_80336CE4(&hash, (u8 *)&shortLength, sizeof(shortLength));
            fn_80336CE4(&hash, (const u8 *)source, sourceLength);
            fn_80336DD0(digest, &hash);
            fn_80336CA4(&hash);
            fn_80336CE4(&hash, state->_320, state->_388);
            fn_80336CE4(&hash, (const u8 *)HASH_PADDING_2, HASH_PADDING_SIZE);
            fn_80336CE4(&hash, digest, sizeof(digest));
            fn_80336DD0(digest, &hash);
            fn_8033C2A4(&state->_3A0, (const u8 *)source, (u8 *)destination + ENCRYPTED_HEADER_SIZE, sourceLength);
            s32 position = sourceLength + ENCRYPTED_HEADER_SIZE;
            fn_8033C2A4(&state->_3A0, digest, (u8 *)destination + position, sizeof(digest));
            number = SOHtoNl(position + sizeof(digest) - ENCRYPTED_HEADER_SIZE);
            memcpy(destination + 3, (u8 *)&number + 2, 2);
            *length -= position + sizeof(digest);
            // Adds 1 to the number in _310, but goes on after the byte that does not overflow: the first byte is then
            // increased until it overflows too.
            s32 i = sizeof(state->_310) - 1;
            do {
                if (state->_310[i] == 0xFF) {
                    state->_310[i] = 0;
                    i--;
                } else {
                    state->_310[i]++;
                    i = 0;
                }
            } while (i >= 0);
        }
    }
    return UNK_80350C2C_SUCCESS;
}

// TODO Name: decrypts data
Unk80350C2CResult fn_80352998(Unk80351284 *request,
                              Unk80350C2C *encryption,
                              const char *source,
                              s32 *sourceLength,
                              char *destination,
                              s32 *length) {
    Unk80350ABC buffer;
    Unk80352550 *state;
    s32 position = 0;
    s32 written = 0;

    if (encryption == NULL || encryption->_00 == NULL) {
        memcpy(destination, source, *sourceLength);
        *length = *sourceLength;
        *sourceLength = 0;
        return UNK_80350C2C_SUCCESS;
    }
    state = (Unk80352550 *)encryption->_00;
    if (state == NULL) {
        return UNK_80350C2C_FAILED;
    }
    while (position < *sourceLength) {
        if ((u32)(*sourceLength - position) < ENCRYPTED_HEADER_SIZE) {
            break;
        }
        const u8 *header = (const u8 *)source + position;
        // SONtoHs changes nothing here, so the first byte is the low one. fn_8035277C writes the high one first.
        u16 size = SONtoHs(header[3] | (header[4] << 8));
        if (*sourceLength < position + size + ENCRYPTED_HEADER_SIZE) {
            break;
        }
        if (request->_190._0C && *length - written < size) {
            *sourceLength = position;
            *length = written;
            return written > 0 ? UNK_80350C2C_SUCCESS : UNK_80350C2C_NO_SPACE;
        }
        switch (header[0]) {
            case UNK_80352998_SETUP: {
                position += ENCRYPTED_HEADER_SIZE;
                if (request->_190._0C) {
                    u8 *data = (u8 *)source + position;
                    fn_8033C2A4(&state->_4A2, data, data, size);
                }
                fn_803509E8(request, &buffer, (char *)source + position, size);
                Unk80350C2CResult result = fn_80352BB0(request, encryption, &buffer);
                if (result != UNK_80350C2C_SUCCESS) {
                    return result;
                }
                break;
            }
            case UNK_80352998_DATA:
                position += ENCRYPTED_HEADER_SIZE;
                if (request->_190._0C) {
                    u8 *data = (u8 *)source + position;
                    fn_8033C2A4(&state->_4A2, data, data, size);
                }
                memcpy(destination + written, source + position, size - DIGEST_SIZE); // the hash is not checked
                written += size - DIGEST_SIZE;
                break;
            case UNK_80352998_ENCRYPTED:
                request->_190._0C = TRUE;
                position += ENCRYPTED_HEADER_SIZE;
                break;
            case UNK_80352998_SKIPPED: position += ENCRYPTED_HEADER_SIZE; break;
            default:                   return UNK_80350C2C_FAILED;
        }
        position += size;
    }
    *sourceLength = position;
    *length = written;
    if (*sourceLength < 0) {
        return UNK_80350C2C_FAILED;
    }
    return UNK_80350C2C_SUCCESS;
}

// TODO Name: handles messages of type UNK_80352998_SETUP. After UNK_80352BB0_LAST, sends the other messages of this
// side
Unk80350C2CResult fn_80352BB0(Unk80351284 *request, Unk80350C2C *encryption, Unk80350ABC *buffer) {
    Unk80352550 *state = (Unk80352550 *)encryption->_00;

    while (buffer->_10 < buffer->mLength) {
        s32 start = buffer->_10;
        char type = 0;

        if (!fn_80351148(buffer, &type, sizeof(type))) {
            return UNK_80350C2C_FAILED;
        }
        if (type == UNK_80352BB0_ANSWER) {
            s32 length = 0;
            s32 number = 0;
            char byte = 0;

            if (state->_000 != 0) {
                return UNK_80350C2C_FAILED;
            }
            if (!readNumber(buffer, 3, &length)) {
                return UNK_80350C2C_FAILED;
            }
            if (length > buffer->mLength - buffer->_10) {
                return UNK_80350C2C_FAILED;
            }
            buffer->_10 += 2;
            if (!fn_80351148(buffer, state->_664, sizeof(state->_664))) {
                return UNK_80350C2C_FAILED;
            }
            if (!fn_80351148(buffer, &byte, sizeof(byte))) {
                return UNK_80350C2C_FAILED;
            }
            if (!fn_80351148(buffer, state->_004, byte)) {
                return UNK_80350C2C_FAILED;
            }
            state->_000 = byte;
            if (!readNumber(buffer, sizeof(state->_104), &number)) {
                return UNK_80350C2C_FAILED;
            }
            state->_104 = number;
            if (!fn_80351148(buffer, &byte, sizeof(byte))) {
                return UNK_80350C2C_FAILED;
            }
            if (byte != 0) {
                return UNK_80350C2C_FAILED;
            }
            s32 size = buffer->_10 - start;
            fn_80336CE4(&state->_5A4, (const u8 *)buffer->mData + start, size);
            fn_8033C68C(&state->_5FC, (const u8 *)buffer->mData + start, size);
        } else if (type == UNK_80352BB0_KEY) {
            s32 length = 0;
            s32 listLength = 0;
            s32 count = 0;
            s32 end;

            if (!readNumber(buffer, 3, &length)) {
                return UNK_80350C2C_FAILED;
            }
            if (!readNumber(buffer, 3, &listLength)) {
                return UNK_80350C2C_FAILED;
            }
            if (length != listLength + 3) {
                return UNK_80350C2C_FAILED;
            }
            end = buffer->_10 + listLength;
            if (listLength > buffer->mLength - buffer->_10) {
                return UNK_80350C2C_FAILED;
            }
            while (buffer->_10 < end) {
                s32 elementLength = 0;
                s32 elementStart;

                if (!readNumber(buffer, 3, &elementLength)) {
                    return UNK_80350C2C_FAILED;
                }
                elementStart = buffer->_10;
                if (elementLength > buffer->mLength - buffer->_10) {
                    return UNK_80350C2C_FAILED;
                }
                if (elementLength > 0xFFFF) {
                    return UNK_80350C2C_FAILED;
                }
                count++;
                // Only the first element is read. Each part of it is a type, a length and the data.
                if (count == 1) {
                    s32 partLength = 0;
                    s32 number;

                    if (!fn_80351FA0(buffer, &partLength)) {
                        return UNK_80350C2C_FAILED;
                    }
                    if (!fn_80351FA0(buffer, &partLength)) {
                        return UNK_80350C2C_FAILED;
                    }
                    if (buffer->mLength - buffer->_10 < 5) {
                        return UNK_80350C2C_FAILED;
                    }
                    if ((u8)buffer->mData[buffer->_10++] != 0xA0) {
                        return UNK_80350C2C_FAILED;
                    }
                    if ((u8)buffer->mData[buffer->_10++] != 3) {
                        return UNK_80350C2C_FAILED;
                    }
                    if ((u8)buffer->mData[buffer->_10++] != 2) {
                        return UNK_80350C2C_FAILED;
                    }
                    if ((u8)buffer->mData[buffer->_10++] != 1) {
                        return UNK_80350C2C_FAILED;
                    }
                    buffer->_10++;
                    if ((u8)buffer->mData[buffer->_10++] != 2) {
                        return UNK_80350C2C_FAILED;
                    }
                    number = (u8)buffer->mData[buffer->_10++];
                    if (buffer->_10 + number > end) {
                        return UNK_80350C2C_FAILED;
                    }
                    buffer->_10 += number;
                    if (!fn_80351FA0(buffer, &partLength)) {
                        return UNK_80350C2C_FAILED;
                    }
                    buffer->_10 += partLength;
                    if (!fn_80351FA0(buffer, &partLength)) {
                        return UNK_80350C2C_FAILED;
                    }
                    buffer->_10 += partLength;
                    if (!fn_80351FA0(buffer, &partLength)) {
                        return UNK_80350C2C_FAILED;
                    }
                    buffer->_10 += partLength;
                    if (!fn_80351FA0(buffer, &partLength)) {
                        return UNK_80350C2C_FAILED;
                    }
                    buffer->_10 += partLength;
                    if (!fn_80351FA0(buffer, &partLength)) {
                        return UNK_80350C2C_FAILED;
                    }
                    if (!fn_80351FA0(buffer, &partLength)) {
                        return UNK_80350C2C_FAILED;
                    }
                    if (partLength != 13) {
                        return UNK_80350C2C_FAILED;
                    }
                    if ((u8)buffer->mData[buffer->_10++] != 6) {
                        return UNK_80350C2C_FAILED;
                    }
                    if ((u8)buffer->mData[buffer->_10++] != sizeof(lbl_80402570)) {
                        return UNK_80350C2C_FAILED;
                    }
                    if (memcmp(buffer->mData + buffer->_10, lbl_80402570, sizeof(lbl_80402570)) != 0) {
                        return UNK_80350C2C_FAILED;
                    }
                    buffer->_10 += sizeof(lbl_80402570);
                    if ((u8)buffer->mData[buffer->_10++] != 5) {
                        return UNK_80350C2C_FAILED;
                    }
                    if ((u8)buffer->mData[buffer->_10++] != 0) {
                        return UNK_80350C2C_FAILED;
                    }
                    if (end - buffer->_10 < 2) {
                        return UNK_80350C2C_FAILED;
                    }
                    if ((u8)buffer->mData[buffer->_10++] != 3) {
                        return UNK_80350C2C_FAILED;
                    }
                    if ((u8)buffer->mData[buffer->_10++] != 0x81) {
                        return UNK_80350C2C_FAILED;
                    }
                    // This is still the length of the part after the first one. The length at _10 is not read.
                    if (number > end - buffer->_10) {
                        return UNK_80350C2C_FAILED;
                    }
                    buffer->_10++;
                    if ((u8)buffer->mData[buffer->_10++] != 0) {
                        return UNK_80350C2C_FAILED;
                    }
                    if (!fn_80351FA0(buffer, &partLength)) {
                        return UNK_80350C2C_FAILED;
                    }
                    if (buffer->mData[buffer->_10++] != 2) {
                        return UNK_80350C2C_FAILED;
                    }
                    if ((buffer->mData[buffer->_10] & 0x80) == 0x80) {
                        s32 size = (u8)buffer->mData[buffer->_10++] & 0x7F;
                        if (size > 4) {
                            return UNK_80350C2C_FAILED;
                        }
                        number = 0;
                        while (size-- > 0) {
                            number = (number << 8) | (u8)buffer->mData[buffer->_10++];
                        }
                    } else {
                        number = (u8)buffer->mData[buffer->_10++];
                    }
                    if (buffer->_10 + number > end) {
                        return UNK_80350C2C_FAILED;
                    }
                    if (buffer->mData[buffer->_10++] != 0) {
                        return UNK_80350C2C_FAILED;
                    }
                    number--;
                    // An Unk8033BF10 has only 0x100 bytes.
                    if (number > 0x800u) {
                        return UNK_80350C2C_FAILED;
                    }
                    state->_108._000._000 = number / 4;
                    memcpy((u8 *)state->_108._000._004 + (4 - number % 4) % 4, buffer->mData + buffer->_10, number);
                    fn_8033BF10(&state->_108._000);
                    buffer->_10 += number;
                    if (buffer->mData[buffer->_10++] != 2) {
                        return UNK_80350C2C_FAILED;
                    }
                    if ((buffer->mData[buffer->_10] & 0x80) == 0x80) {
                        s32 size = (u8)buffer->mData[buffer->_10++] & 0x7F;
                        if (size > 4) {
                            return UNK_80350C2C_FAILED;
                        }
                        number = 0;
                        while (size-- > 0) {
                            number = (number << 8) | (u8)buffer->mData[buffer->_10++];
                        }
                    } else {
                        number = (u8)buffer->mData[buffer->_10++];
                    }
                    if (buffer->_10 + number > end) {
                        return UNK_80350C2C_FAILED;
                    }
                    if (number == 0) {
                        return UNK_80350C2C_FAILED;
                    }
                    if (number > 0x800u) {
                        return UNK_80350C2C_FAILED;
                    }
                    state->_108._104._000 = (number - 1) / 4 + 1;
                    memcpy((u8 *)state->_108._104._004 + (4 - number % 4) % 4, buffer->mData + buffer->_10, number);
                    fn_8033BF10(&state->_108._104);
                    buffer->_10 += number;
                }
                buffer->_10 = elementStart + elementLength;
            }
            if (buffer->_10 != end) {
                return UNK_80350C2C_FAILED;
            }
            s32 size = buffer->_10 - start;
            fn_80336CE4(&state->_5A4, (const u8 *)buffer->mData + start, size);
            fn_8033C68C(&state->_5FC, (const u8 *)buffer->mData + start, size);
        } else if (type == UNK_80352BB0_LAST) {
            s32 length = 0;
            u8 *message;
            u8 *lengthBytes;
            u8 digest[DIGEST_SIZE];
            u8 secondDigest[SECOND_DIGEST_SIZE];
            u8 header[7];

            if (!readNumber(buffer, 3, &length)) {
                return UNK_80350C2C_FAILED;
            }
            if (length != 0) {
                return UNK_80350C2C_FAILED;
            }
            fn_80336CE4(&state->_5A4, (const u8 *)buffer->mData + start, buffer->_10 - start);
            fn_8033C68C(&state->_5FC, (const u8 *)buffer->mData + start, buffer->_10 - start);
            length = state->_108._000._000 * 4 + 9;
            while (request->_054.mSize - request->_054.mLength < length) {
                if (!fn_803507F4(&request->_054, request->_054._14)) {
                    return UNK_80350C2C_FAILED;
                }
            }
            state->_6A4[0] = 3;
            state->_6A4[1] = 0;
            for (s32 i = 2; i < (s32)ARRAY_LENGTH(state->_6A4); i++) {
                fn_80339060(fn_80338FD8());
                state->_6A4[i] = fn_80339078(0, 256);
            }

            // UNK_80352BB0_ENCRYPTED_NUMBER
            message = (u8 *)request->_054.mData + request->_054.mLength;
            request->_054.mLength += 9;
            message[0] = UNK_80352998_SETUP;
            message[1] = 3;
            message[2] = 0;
            u32 messageLength = SOHtoNl(state->_108._000._000 * 4 + 4);
            memcpy(message + 3, (u8 *)&messageLength + 2, 2);
            message[5] = UNK_80352BB0_ENCRYPTED_NUMBER;
            u32 numberLength = SOHtoNl(state->_108._000._000 * 4);
            memcpy(message + 6, (u8 *)&numberLength + 1, 3);
            fn_80339694(&state->_108,
                        state->_6A4,
                        sizeof(state->_6A4),
                        (u8 *)request->_054.mData + request->_054.mLength);
            request->_054.mLength += state->_108._000._000 * 4;
            fn_80336CE4(&state->_5A4, message + ENCRYPTED_HEADER_SIZE, state->_108._000._000 * 4 + 4);
            fn_8033C68C(&state->_5FC, message + ENCRYPTED_HEADER_SIZE, state->_108._000._000 * 4 + 4);

            message = (u8 *)request->_054.mData + request->_054.mLength;
            message[0] = UNK_80352998_ENCRYPTED;
            message[1] = 3;
            message[2] = 0;
            message[3] = 0;
            message[4] = 1;
            request->_054.mLength += ENCRYPTED_HEADER_SIZE;
            request->_054.mData[request->_054.mLength++] = 1;
            fn_803520FC(state);

            // UNK_80352BB0_HASHES: the two hashes of all these messages, and the hash of the message, all encrypted.
            message = (u8 *)request->_054.mData + request->_054.mLength;
            message[0] = UNK_80352998_SETUP;
            message[1] = 3;
            message[2] = 0;
            message[3] = 0;
            message[4] = HASHES_MESSAGE_SIZE + DIGEST_SIZE;
            request->_054.mLength += ENCRYPTED_HEADER_SIZE;
            request->_054.mData[request->_054.mLength++] = UNK_80352BB0_HASHES;
            lengthBytes = (u8 *)request->_054.mData + request->_054.mLength;
            u32 hashesLength = SOHtoNl(DIGEST_SIZE + SECOND_DIGEST_SIZE);
            memcpy(lengthBytes, (u8 *)&hashesLength + 1, 3);
            request->_054.mLength += 3;
            fn_80336CE4(&state->_5A4, (const u8 *)"CLNT", 4);
            fn_80336CE4(&state->_5A4, state->_6D4, sizeof(state->_6D4));
            fn_80336CE4(&state->_5A4, (const u8 *)HASH_PADDING_1, HASH_PADDING_SIZE);
            fn_80336DD0(digest, &state->_5A4);
            fn_8033C68C(&state->_5FC, (const u8 *)"CLNT", 4);
            fn_8033C68C(&state->_5FC, state->_6D4, sizeof(state->_6D4));
            fn_8033C68C(&state->_5FC, (const u8 *)HASH_PADDING_1, SECOND_HASH_PADDING_SIZE);
            fn_8033C49C(&state->_5FC, secondDigest);
            fn_80336CA4(&state->_5A4);
            fn_80336CE4(&state->_5A4, state->_6D4, sizeof(state->_6D4));
            fn_80336CE4(&state->_5A4, (const u8 *)HASH_PADDING_2, HASH_PADDING_SIZE);
            fn_80336CE4(&state->_5A4, digest, sizeof(digest));
            fn_80336DD0(digest, &state->_5A4);
            fn_8033C430(&state->_5FC);
            fn_8033C68C(&state->_5FC, state->_6D4, sizeof(state->_6D4));
            fn_8033C68C(&state->_5FC, (const u8 *)HASH_PADDING_2, SECOND_HASH_PADDING_SIZE);
            fn_8033C68C(&state->_5FC, secondDigest, sizeof(secondDigest));
            fn_8033C49C(&state->_5FC, secondDigest);
            memcpy(request->_054.mData + request->_054.mLength, digest, sizeof(digest));
            request->_054.mLength += sizeof(digest);
            memcpy(request->_054.mData + request->_054.mLength, secondDigest, sizeof(secondDigest));
            request->_054.mLength += sizeof(secondDigest);

            fn_80336CA4(&state->_5A4);
            fn_80336CE4(&state->_5A4, state->_320, DIGEST_SIZE);
            fn_80336CE4(&state->_5A4, (const u8 *)HASH_PADDING_1, HASH_PADDING_SIZE);
            fn_80336CE4(&state->_5A4, state->_310, sizeof(state->_310));
            header[0] = UNK_80352998_SETUP;
            header[1] = 0;
            header[2] = HASHES_MESSAGE_SIZE;
            header[3] = UNK_80352BB0_HASHES;
            header[4] = 0;
            header[5] = 0;
            header[6] = DIGEST_SIZE + SECOND_DIGEST_SIZE;
            fn_80336CE4(&state->_5A4, header, sizeof(header));
            fn_80336CE4(&state->_5A4, digest, sizeof(digest));
            fn_80336CE4(&state->_5A4, secondDigest, sizeof(secondDigest));
            fn_80336DD0(digest, &state->_5A4);
            fn_80336CA4(&state->_5A4);
            fn_80336CE4(&state->_5A4, state->_320, DIGEST_SIZE);
            fn_80336CE4(&state->_5A4, (const u8 *)HASH_PADDING_2, HASH_PADDING_SIZE);
            fn_80336CE4(&state->_5A4, digest, sizeof(digest));
            fn_80336DD0(digest, &state->_5A4);
            memcpy(request->_054.mData + request->_054.mLength, digest, sizeof(digest));
            request->_054.mLength += sizeof(digest);
            memset(state->_310, 0, sizeof(state->_310));
            u32 one = SOHtoNl(1);
            memcpy(state->_310 + 4, &one, 4);
            fn_8033C2A4(&state->_3A0,
                        message + ENCRYPTED_HEADER_SIZE,
                        message + ENCRYPTED_HEADER_SIZE,
                        HASHES_MESSAGE_SIZE + DIGEST_SIZE);
        } else if (type == UNK_80352BB0_HASHES) {
            // The hashes of the other side are not checked.
            buffer->_10 = buffer->mLength;
        } else {
            return UNK_80350C2C_FAILED;
        }
    }
    if (buffer->_10 == buffer->mLength) {
        return UNK_80350C2C_SUCCESS;
    }
    return UNK_80350C2C_FAILED;
}

// TODO Name: sets the result of a request from the status in the answer
void fn_80353C6C(Unk80351284 *request) {
    switch (request->_114 / 100) {
        case 1: return;
        case 2: return;
        case 3: return;
        case 4:
            switch (request->_114) {
                case 401: request->_03C = UNK_80353C6C_401; break;
                case 403: request->_03C = UNK_80353C6C_403; break;
                case 404:
                case 410: request->_03C = UNK_80353C6C_404; break;
                default:  request->_03C = UNK_80353C6C_4XX; break;
            }
            break;
        case 5: request->_03C = UNK_80353C6C_5XX; break;
    }
}

// TODO Name: continues a request, and returns whether it is over
BOOL fn_80353D2C(Unk80351284 *request) {
    if (request->_150) {
        return FALSE;
    }
    request->_150 = TRUE;
    if (request->_010 == UNK_80353D2C_START) {
        fn_80355AE8(request);
    }
    if (request->_010 == UNK_80353D2C_FIND_HOST) {
        fn_80355BA4(request);
    }
    if (request->_010 == UNK_80353D2C_WAIT_HOST) {
        fn_80355CA8(request);
    }
    if (request->_010 == UNK_80353D2C_CONNECT) {
        fn_80355D48(request);
    }
    if (request->_010 == UNK_80353D2C_ENCRYPT) {
        fn_80355F58(request);
    }
    if (request->_010 == UNK_80353D2C_SEND) {
        fn_80356090(request);
    }
    if (request->_010 == UNK_80353D2C_SEND_ELEMENTS) {
        fn_80356364(request);
    }
    if (request->_010 == UNK_80353D2C_WAIT_ANSWER) {
        fn_8035645C(request);
    }
    if (request->_010 == UNK_80353D2C_STATUS) {
        fn_8035662C(request);
    }
    if (request->_010 == UNK_80353D2C_HEADERS) {
        fn_80356B00(request);
    }
    if (request->_010 == UNK_80353D2C_DATA) {
        fn_80357074(request);
    }
    if (request->_12C != NULL) {
        fn_80351C94(request);
    }

    BOOL over = request->_120;
    if (request->_03C == UNK_80353C6C_18 && !over && !fn_8033884C(request->_04C)) {
        request->_120 = TRUE;
    }
    if (request->_120) {
        fn_80353C6C(request);
        fn_803511C4(request);
        fn_80351A24(request);
    } else {
        request->_150 = FALSE;
    }
    return over;
}

// TODO Name: starts the http library. Only the first call does more than count
void fn_80353EC8() {
    fn_803512EC();
    lbl_80640398++;
    if (lbl_80640398 == 1) {
        fn_803512E4();
        lbl_8063E650 = 125;
        lbl_8063E654 = 250;
    } else {
        fn_803512F0();
    }
}

// TODO Name: ends the http library, at the last of as many calls as fn_80353EC8 had
void fn_80353F18() {
    fn_803512EC();
    lbl_80640398--;
    if (lbl_80640398 == 0) {
        fn_80351DD8();
        if (lbl_80640384 != NULL) {
            fn_80339338(lbl_80640384);
            lbl_80640384 = NULL;
        }
        fn_803512F0();
        fn_803512E8();
    } else {
        fn_803512F0();
    }
}

// TODO Name: starts a request whose answer is kept in memory
s32 fn_80353F74(const char *address, BOOL wait, Unk803511C4Callback callback, void *param) {
    return fn_80353FB8(address, NULL, NULL, 0, NULL, FALSE, wait, NULL, callback, param);
}

// TODO Name: continues each request
void fn_803541D0() {
    fn_80351C08(fn_80353D2C);
}

// TODO Name: ends a request without a call of its functions
void fn_803541DC(s32 index) {
    Unk80351284 *request = fn_80351B98(index);
    if (request != NULL) {
        fn_80351A24(request);
    }
}

// TODO Name: sets the time after which fn_80357074 stops reading
void fn_80354208(s32 index, u32 time) {
    Unk80351284 *request = fn_80351B98(index);
    if (request != NULL) {
        request->_184 = time;
    }
}

// TODO Name: whether the elements to send are freed with the request
BOOL fn_80354240(const Unk80354240 *elements) {
    return elements->_18;
}

// TODO Name: frees the elements to send
void fn_80354248(Unk80354240 *elements) {
    fn_80335E54(elements->_00);
    fn_80339338(elements);
}

// Adds the bytes that make a length a multiple of 4.
static inline void addPadding(s32 *total, s32 length) {
    s32 padding = 4 - length % 4;
    if (padding != 4) {
        *total += padding;
    }
}

// TODO Name: number of bytes to send for the elements, joined by one byte each
s32 fn_803542DC(Unk80351284 *request) {
    const Unk80354240 *elements = request->_160;
    s32 i;
    s32 total = 0;
    s32 count = fn_80335EE8(elements->_00);

    if (count == 0) {
        return 0;
    }
    for (i = 0; i < count; i++) {
        const Unk803542DC *element = (const Unk803542DC *)fn_80335EF0(elements->_00, i);
        if (element->_00 == UNK_803542DC_TEXT) {
            total += strlen(element->_04);
            total += element->mText._0C;
            total += element->mText._14 * 2;
            total++;
        } else if (element->_00 == UNK_803542DC_BUFFER) {
            total += fn_8033CDE4((const Unk8033CDDC *)element->_08);
        }
    }
    return total + count - 1;
}

// TODO Name: number of bytes to send for the elements, with what comes before each one and after the last one
s32 fn_803543A0(Unk80351284 *request) {
    const Unk80354240 *elements = request->_160;
    s32 i;
    s32 length;
    s32 total = 0;
    s32 count;

    if (lbl_806403A0 == 0) {
        if (elements->_14) {
            lbl_806403A0 = 12;
            lbl_806403A4 = 12;
            lbl_806403A8 = 12;
            lbl_806403B0 = 12;
            lbl_806403AC = 0;
        } else {
            lbl_806403A0 = strlen("--Qr4G823s23d---<<><><<<>--7d118e0536");
            lbl_806403A4 = lbl_806403A0 + 47;
            lbl_806403A8 = lbl_806403A0 + 76;
            lbl_806403B0 = 0;
            lbl_806403AC = lbl_806403A0 + 4;
        }
    }
    count = fn_80335EE8(elements->_00);
    for (i = 0; i < count; i++) {
        const Unk803542DC *element = (const Unk803542DC *)fn_80335EF0(elements->_00, i);
        if (element->_00 == UNK_803542DC_TEXT) {
            total += lbl_806403A4;
            total += strlen(element->_04);
            total += element->mText._0C;
        } else if (element->_00 == UNK_803542DC_FILE) {
            total += lbl_806403A8;
            total += strlen(element->_04);
            total += strlen(element->mFile._10);
            length = ((const Unk80354720 *)fn_80335EF0(request->_164, i))->_C;
            total += length;
            if (!elements->_14) {
                total += strlen(element->mFile._0C);
            }
            if (elements->_14) {
                addPadding(&total, strlen(element->_04));
                addPadding(&total, strlen(element->mFile._10));
                addPadding(&total, length);
            }
        } else if (element->_00 == UNK_803542DC_2) {
            total += lbl_806403A8;
            total += strlen(element->_04);
            total += strlen(element->m2._14);
            total += element->m2._0C;
            if (!elements->_14) {
                total += strlen(element->m2._10);
            }
            if (elements->_14) {
                addPadding(&total, strlen(element->_04));
                addPadding(&total, strlen(element->m2._14));
                addPadding(&total, element->m2._0C);
            }
        } else if (element->_00 == UNK_803542DC_BUFFER) {
            total += lbl_806403B0;
            total += fn_8033CDE4((const Unk8033CDDC *)element->_08);
            addPadding(&total, fn_8033CDE4((const Unk8033CDDC *)element->_08));
            total += strlen("cid:id0");
            addPadding(&total, strlen("cid:id0"));
            total += strlen("http://schemas.xmlsoap.org/soap/envelope/");
            addPadding(&total, strlen("http://schemas.xmlsoap.org/soap/envelope/"));
        } else {
            return 0;
        }
    }
    return total + lbl_806403AC;
}

// TODO Name: prepares an element for sending. Finds the length of a file
BOOL fn_80354720(Unk80354720 *element) {
    Unk803542DCType type = element->_0->_00;

    element->_4 = -1;
    if (type != UNK_803542DC_TEXT) {
        if (type == UNK_803542DC_FILE) {
            if (element->_8 == NULL) {
                return FALSE;
            }
            if (fseek(element->_8, 0, SEEK_END) != 0) {
                return FALSE;
            }
            element->_C = ftell(element->_8);
            if (element->_C == -1) {
                return FALSE;
            }
            fn_801CA0F4(element->_8);
        } else if (type != UNK_803542DC_2 && type != UNK_803542DC_BUFFER) {
            return FALSE;
        }
    }
    return TRUE;
}

// Closes the file of an element.
static inline void closeElement(Unk80354720 *element) {
    if (element->_0->_00 == UNK_803542DC_TEXT) {
        return;
    }
    if (element->_0->_00 == UNK_803542DC_FILE) {
        if (element->_8 != NULL) {
            fclose(element->_8);
        }
        element->_8 = NULL;
    }
}

// Returns the number of bytes to send for the elements of a request.
static inline s32 getLength(Unk80351284 *request) {
    if (request->_160 == NULL) {
        return 0;
    }
    if (request->_160->_0C) {
        return fn_803543A0(request);
    }
    return fn_803542DC(request);
}

// TODO Name: prepares the elements of a request to be sent
BOOL fn_803547DC(Unk80351284 *request) {
    Unk80354720 element;
    s32 count;
    s32 i;

    if (request->_160 == NULL) {
        return FALSE;
    }
    request->_168 = 0;
    request->_16C = 0;
    request->_170 = 0;
    request->_180 = FALSE;
    request->_174 = request->_160->_04;
    request->_178 = request->_160->_08;
    count = fn_80335EE8(request->_160->_00);
    request->_164 = fn_80335DB8(sizeof(Unk80354720), count, NULL);
    if (request->_164 == NULL) {
        return FALSE;
    }
    for (i = 0; i < count; i++) {
        Unk803542DC *source = (Unk803542DC *)fn_80335EF0(request->_160->_00, i);
        memset(&element, 0, sizeof(element));
        element._0 = source;
        if (!fn_80354720(&element)) {
            for (i--; i >= 0; i--) {
                closeElement((Unk80354720 *)fn_80335EF0(request->_164, i));
            }
            fn_80335E54(request->_164);
            request->_164 = NULL;
            return FALSE;
        }
        fn_80335F20(request->_164, &element);
    }
    request->_170 = getLength(request);
    request->_17C = TRUE;
    return TRUE;
}

// TODO Name: sends an element of type UNK_803542DC_TEXT. If _10 of the element is set, and neither _0C nor _10 of
// Unk80354240 is, a space becomes "+", and the characters that are not in lbl_8044BFF8 become "%" and two digits
Unk80351638Result fn_80354A68(Unk80354720 *element, Unk80351284 *request) {
    if (element->_0->mText._0C == 0) {
        return UNK_80351638_SENT;
    }
    if (!request->_160->_0C && !request->_160->_10 && element->_0->mText._10) {
        const char *text = (const char *)element->_0->_08;
        static char digits[] = "0123456789ABCDEF";
        char code[4] = "%00";
        s32 character;
        Unk80350ABC *buffer = !request->_190._04 ? &request->_054 : &request->_078;
        while ((character = *text) != '\0') {
            if (strchr(lbl_8044BFF8, character) != NULL) {
                fn_80350EAC(buffer, character);
            } else if (character == ' ') {
                fn_80350EAC(buffer, '+');
            } else {
                code[1] = digits[character / 16];
                code[2] = digits[character % 16];
                fn_80350ABC(buffer, code, 3);
            }
            text++;
        }
    } else {
        if (fn_80351638(request, (const char *)element->_0->_08, element->_0->mText._0C) == UNK_80351638_FAILED) {
            return UNK_80351638_FAILED;
        }
        return UNK_80351638_SENT;
    }
    if (!request->_190._04) {
        if (!fn_80351054(request)) {
            return UNK_80351638_FAILED;
        }
        if (request->_054._10 == request->_054.mLength) {
            fn_80351030(&request->_054);
        }
        return UNK_80351638_SENT;
    }
    return UNK_80351638_SENT;
}

// TODO Name: sends an element of type UNK_803542DC_BUFFER
Unk80351638Result fn_80354C14(Unk80354720 *element, Unk80351284 *request) {
    s32 length;
    const Unk8033CDDC *buffer = (const Unk8033CDDC *)element->_0->_08;
    char padding[3] = {0};
    s32 count = 0;

    if (request->_160->_14) {
        count = 4 - fn_8033CDE4(buffer) % 4;
        if (count == 4) {
            count = 0;
        }
    }
    if (!request->_190._04) {
        length = fn_8033CDE4(buffer);
        if (fn_80351638(request, fn_8033CDDC(buffer), length) == UNK_80351638_FAILED) {
            return UNK_80351638_FAILED;
        }
        if (fn_80351638(request, padding, count) == UNK_80351638_FAILED) {
            return UNK_80351638_FAILED;
        }
        return UNK_80351638_SENT;
    }
    length = fn_8033CDE4(buffer);
    if (!fn_80350ABC(&request->_078, fn_8033CDDC(buffer), length) || !fn_80350ABC(&request->_078, padding, count) ||
        !fn_80350C2C(&request->_054, request->_078.mData, request->_078.mLength)) {
        return UNK_80351638_FAILED;
    }
    fn_80351030(&request->_078);
    if (!fn_80351054(request)) {
        return UNK_80351638_FAILED;
    }
    if (request->_054._10 == request->_054.mLength) {
        fn_80351030(&request->_054);
    }
    return UNK_80351638_SENT;
}

// TODO Name: sends an element of type UNK_803542DC_FILE
Unk80351638Result fn_80354DA8(Unk80354720 *element, Unk80351284 *request) {
    char data[0x1000];
    s32 size;
    Unk80351638Result result;

    do {
        size = fn_801C9584(data, 1, sizeof(data), element->_8);
        if (size <= 0) {
            request->_120 = TRUE;
            request->_03C = UNK_80353C6C_FILE_ERROR;
            return UNK_80351638_FAILED;
        }
        element->_4 += size;
        if (element->_4 > element->_C) {
            request->_120 = TRUE;
            request->_03C = UNK_80353C6C_FILE_ERROR;
            return UNK_80351638_FAILED;
        }
        result = fn_80351638(request, data, size);
        if (result == UNK_80351638_FAILED) {
            return UNK_80351638_FAILED;
        }
        if (element->_4 == element->_C) {
            if (request->_160->_14) {
                char padding[3] = {0};
                s32 count = 4 - element->_C % 4;
                if (count != 4 && count > 0) {
                    if (fn_80351638(request, padding, count) == UNK_80351638_FAILED) {
                        return UNK_80351638_FAILED;
                    }
                }
            }
            return UNK_80351638_SENT;
        }
    } while (result == UNK_80351638_SENT);
    return UNK_80351638_LATER;
}

// TODO Name: sends an element of type UNK_803542DC_TEXT
Unk80351638Result fn_80354EE8(Unk80354720 *element, Unk80351284 *request) {
    s32 size;
    Unk80351638Result result;

    if (element->_0->mText._0C == 0) {
        return UNK_80351638_SENT;
    }
    if (!request->_190._04) {
        do {
            size = fn_8035157C(request, (char *)element->_0->_08 + element->_4, element->_0->mText._0C - element->_4);
            if (size == -1) {
                return UNK_80351638_FAILED;
            }
            element->_4 += size;
            if (element->_0->mText._0C == element->_4) {
                if (request->_160->_14) {
                    char padding[3] = {0};
                    s32 count = 4 - element->_0->mText._0C % 4;
                    if (count != 4 && count > 0) {
                        if (fn_80351638(request, padding, count) == UNK_80351638_FAILED) {
                            return UNK_80351638_FAILED;
                        }
                    }
                }
                return UNK_80351638_SENT;
            }
        } while (size != 0);
        return UNK_80351638_LATER;
    }
    do {
        size = ENCRYPTED_SIZE_LIMIT;
        if (size > element->_0->mText._0C - element->_4) {
            size = element->_0->mText._0C - element->_4;
        }
        result = fn_80351638(request, (char *)element->_0->_08 + element->_4, size);
        if (result == UNK_80351638_FAILED) {
            return UNK_80351638_FAILED;
        }
        element->_4 += size;
        if (element->_0->mText._0C == element->_4) {
            if (request->_160->_14) {
                char padding[3] = {0};
                s32 count = 4 - element->_0->mText._0C % 4;
                if (count != 4 && count > 0) {
                    if (fn_80351638(request, padding, count) == UNK_80351638_FAILED) {
                        return UNK_80351638_FAILED;
                    }
                }
            }
            return UNK_80351638_SENT;
        }
    } while (result == UNK_80351638_SENT);
    return UNK_80351638_LATER;
}

// TODO Name: sends the elements of a request
Unk80351638Result fn_803556F0(Unk80351284 *request) {
    s32 count = fn_80335EE8(request->_164);
    Unk80351638Result result;

    if (request->_054._10 < request->_054.mLength) {
        if (!fn_80351054(request)) {
            return UNK_80351638_FAILED;
        }
        if (request->_054._10 < request->_054.mLength) {
            return UNK_80351638_LATER;
        }
        fn_80351030(&request->_054);
        if (request->_17C) {
            return UNK_80351638_3;
        }
        if (request->_168 == count) {
            return UNK_80351638_SENT;
        }
    }
    if (request->_17C) {
        if (request->_160->_0C || request->_160->_10) {
            result = fn_80351638(request, "\r\n", strlen("\r\n"));
            if (result == UNK_80351638_FAILED) {
                return UNK_80351638_FAILED;
            }
            if (result == UNK_80351638_LATER) {
                return UNK_80351638_LATER;
            }
            if (request->_17C == TRUE) {
                return UNK_80351638_3;
            }
        } else {
            request->_17C = FALSE;
        }
    }
    for (; request->_168 < count; request->_168++) {
        Unk80354720 *element = (Unk80354720 *)fn_80335EF0(request->_164, request->_168);
        result = fn_803550E0(element, request, request->_168 == 0, request->_168 == fn_80335EE8(request->_164) - 1);
        if (result == UNK_80351638_FAILED) {
            return UNK_80351638_FAILED;
        }
        if (result == UNK_80351638_LATER) {
            return UNK_80351638_LATER;
        }
    }
    if (request->_190._04 && request->_078.mLength > 0) {
        if (!fn_80350C2C(&request->_054, request->_078.mData, request->_078.mLength)) {
            return UNK_80351638_FAILED;
        }
        fn_80351030(&request->_078);
    }
    if (request->_160->_0C && !request->_160->_14) {
        if (fn_80351638(request,
                        "\r\n--Qr4G823s23d---<<><><<<>--7d118e0536--\r\n",
                        strlen("\r\n--Qr4G823s23d---<<><><<<>--7d118e0536--\r\n")) == UNK_80351638_FAILED) {
            return UNK_80351638_FAILED;
        }
    }
    if (request->_054._10 < request->_054.mLength) {
        return UNK_80351638_LATER;
    }
    return UNK_80351638_SENT;
}

// TODO Name: finds the host, the port and the rest in the address of a request
BOOL fn_8035593C(Unk80351284 *request) {
    char *text;
    char *space;
    s32 length;
    char last;

    if (request == NULL) {
        return FALSE;
    }
    if (request->_014 == NULL) {
        return FALSE;
    }
    text = request->_014;
    if (strncmp(text, "http://", 7) == 0) {
        request->_028 = 0;
        text += 7;
    } else if (strncmp(text, "https://", 8) == 0) {
        request->_028 = 1;
        text += 8;
    } else {
        return FALSE;
    }
    length = strcspn(text, ":/");
    last = text[length];
    text[length] = '\0';
    request->_018 = fn_80338F04(text);
    if (request->_018 == NULL) {
        return FALSE;
    }
    text[length] = last;
    text += length;
    if (*text == ':') {
        text++;
        request->_020 = atoi(text);
        if (request->_020 == 0) {
            return FALSE;
        }
        do {
            text++;
        } while (*text != '\0' && *text != '/');
    } else if (request->_028 == 1) {
        request->_020 = 443;
    } else {
        request->_020 = 80;
    }
    if (*text == '\0') {
        text = "/";
    }
    request->_024 = fn_80338F04(text);
    while ((space = strchr(request->_024, ' ')) != NULL) {
        *space = '+';
    }
    return request->_024 != NULL;
}

// TODO Name: state UNK_80353D2C_START
void fn_80355AE8(Unk80351284 *request) {
    fn_8035124C(request, NULL, 0);
    fn_80338FD0();
    if (!fn_8035593C(request)) {
        request->_120 = TRUE;
        request->_03C = UNK_80353C6C_BAD_ADDRESS;
        return;
    }
    if (request->_028 == 1 && !request->_190._04) {
        fn_80351EA0(request->_004, TRUE);
    } else if (request->_028 != 1 && request->_190._04) {
        fn_80351EA0(request->_004, FALSE);
    }
    request->_010 = UNK_80353D2C_FIND_HOST;
    fn_8035124C(request, NULL, 0);
}

// TODO Name: state UNK_80353D2C_FIND_HOST
void fn_80355BA4(Unk80351284 *request) {
    const char *host;

    if (request->_1B0 != NULL) {
        request->_010 = UNK_80353D2C_WAIT_HOST;
        fn_8035124C(request, NULL, 0);
        return;
    }
    if (request->_188 != NULL) {
        host = request->_188;
    } else if (lbl_80640384 != NULL) {
        host = lbl_80640384;
    } else {
        host = request->_018;
    }
    request->_01C = fn_80337F70(host);
    if (request->_01C == 0xFFFFFFFF) {
        if (fn_80338C14(host, &request->_1B0) == -1) {
            request->_1B0 = NULL;
            request->_120 = TRUE;
            request->_03C = UNK_80353C6C_NO_HOST;
            return;
        }
    }
    if (request->_01C == 0xFFFFFFFF) {
        request->_010 = UNK_80353D2C_WAIT_HOST;
        fn_8035124C(request, NULL, 0);
        return;
    }
    request->_010 = UNK_80353D2C_CONNECT;
    fn_8035124C(request, NULL, 0);
}

// TODO Name: state UNK_80353D2C_WAIT_HOST
void fn_80355CA8(Unk80351284 *request) {
    request->_01C = fn_80338E10(request->_1B0);
    if (request->_01C == 0xFFFFFFFF) {
        request->_1B0 = NULL;
        request->_120 = TRUE;
        request->_03C = UNK_80353C6C_NO_HOST;
    } else if (request->_01C == 0) {
        request->_010 = UNK_80353D2C_WAIT_HOST;
        fn_8035124C(request, NULL, 0);
    } else {
        request->_1B0 = NULL;
        request->_010 = UNK_80353D2C_CONNECT;
        fn_8035124C(request, NULL, 0);
    }
}

// TODO Name: state UNK_80353D2C_CONNECT
void fn_80355D48(Unk80351284 *request) {
    if (request->_04C == -1) {
        request->_04C = fn_80337BC4(SO_PF_INET, SO_SOCK_STREAM, SO_IPPROTO_TCP);
        if (request->_04C == -1) {
            request->_120 = TRUE;
            request->_03C = UNK_80353C6C_SOCKET_ERROR;
            request->_050 = fn_80337FA8(request->_04C);
            return;
        }
        if (!fn_80338654(request->_04C, FALSE)) {
            request->_120 = TRUE;
            request->_03C = UNK_80353C6C_SOCKET_ERROR;
            request->_050 = fn_80337FA8(request->_04C);
            return;
        }
        if (request->_158) {
            fn_803386CC(request->_04C, lbl_8063E650);
        }

        SOSockAddrIn address;
        memset(&address, 0, sizeof(address));
        address.family = SO_PF_INET;
        if (request->_188 != NULL) {
            address.port = SOHtoNs(request->_18C);
        } else if (lbl_80640384 != NULL) {
            address.port = SOHtoNs(lbl_80640380);
        } else {
            address.port = SOHtoNs(request->_020);
        }
        address.addr.addr = request->_01C;
        if (fn_80337CDC(request->_04C, &address, sizeof(address)) == -1) {
            s32 error = fn_80337FA8(request->_04C);
            if (error != UNK_80337FA8_6 && error != UNK_80337FA8_26 && error != UNK_80337FA8_76) {
                request->_120 = TRUE;
                request->_03C = UNK_80353C6C_NOT_CONNECTED;
                request->_050 = error;
                return;
            }
        }
    }

    BOOL writable;
    BOOL failed;
    s32 result = fn_80337FB0(request->_04C, NULL, &writable, &failed);
    if (result == -1 || (result == 1 && failed)) {
        request->_120 = TRUE;
        request->_03C = UNK_80353C6C_NOT_CONNECTED;
        if (result == -1) {
            request->_050 = fn_80337FA8(request->_04C);
        } else {
            request->_050 = 0;
        }
        return;
    }
    if (result == 1 && writable) {
        if (!request->_190._04) {
            request->_010 = UNK_80353D2C_SEND;
        } else {
            request->_010 = UNK_80353D2C_ENCRYPT;
        }
        fn_8035124C(request, NULL, 0);
    }
}

// TODO Name: state UNK_80353D2C_ENCRYPT
void fn_80355F58(Unk80351284 *request) {
    char data[1025];
    s32 length;

    if (!request->_190._08 && request->_190._10(request, &request->_190) == UNK_80350C2C_FAILED) {
        request->_120 = TRUE;
        request->_03C = UNK_80353C6C_ENCRYPTION;
        return;
    }
    if (request->_054._10 < request->_054.mLength) {
        if (!fn_80351054(request)) {
            return;
        }
        if (request->_054._10 < request->_054.mLength) {
            return;
        }
        fn_80351030(&request->_054);
    }
    length = sizeof(data);
    Unk80351444Result result = fn_80351444(request, data, &length);
    if (result == UNK_80351444_CLOSED || result == UNK_80351444_FAILED) {
        request->_120 = TRUE;
        request->_03C = UNK_80353C6C_ENCRYPTION;
        return;
    }
    if (result == UNK_80351444_DATA) {
        if (!fn_80350ABC(&request->_0C0, data, length)) {
            return;
        }
        if (!fn_803512F4(request)) {
            request->_120 = TRUE;
            request->_03C = UNK_80353C6C_ENCRYPTION;
            return;
        }
        if (request->_190._0C) {
            request->_010 = UNK_80353D2C_SEND;
            fn_8035124C(request, NULL, 0);
        }
    }
}

// TODO Name: state UNK_80353D2C_SEND_ELEMENTS
void fn_80356364(Unk80351284 *request) {
    s32 sentBefore = request->_16C;
    Unk80351638Result result = fn_803556F0(request);

    if (result == UNK_80351638_FAILED) {
        BOOL readable = FALSE;
        fn_8035498C(request);
        if (fn_80337FB0(request->_04C, &readable, NULL, NULL) == 1 && readable) {
            request->_010 = UNK_80353D2C_STATUS;
            fn_8035124C(request, NULL, 0);
        }
    } else if (result == UNK_80351638_3) {
        request->_17C = FALSE;
    } else {
        if (sentBefore != request->_16C) {
            fn_80351284(request);
        }
        if (result == UNK_80351638_SENT) {
            fn_8035498C(request);
            request->_180 = TRUE;
            request->_010 = UNK_80353D2C_WAIT_ANSWER;
            fn_8035124C(request, NULL, 0);
        }
    }
}

// TODO Name: state UNK_80353D2C_WAIT_ANSWER
void fn_8035645C(Unk80351284 *request) {
    BOOL readable;
    BOOL failed;
    s32 result = fn_80337FB0(request->_04C, &readable, NULL, &failed);

    if (result == -1 || (result == 1 && failed)) {
        request->_120 = TRUE;
        request->_03C = UNK_80353C6C_SOCKET_ERROR;
        if (result == -1) {
            request->_050 = fn_80337FA8(request->_04C);
        } else {
            request->_050 = 0;
        }
        return;
    }
    if (result == 1 && readable) {
        request->_010 = UNK_80353D2C_STATUS;
        fn_8035124C(request, NULL, 0);
    }
}

// TODO Name: reads the first line of the answer
BOOL fn_80356514(Unk80351284 *request) {
    s32 major;
    s32 minor;
    s32 status;
    s32 offset;

    if (sscanf(request->_09C.mData, "HTTP/%d.%d %d%n", &major, &minor, &status, &offset) != 3 || major < 1 ||
        status < 100 || status >= 600) {
        request->_120 = TRUE;
        request->_03C = UNK_80353C6C_BAD_ANSWER;
        return FALSE;
    }

    char character;
    while ((character = request->_09C.mData[offset]) != '\0' && isspace(character)) {
        offset++;
    }
    request->_10C = major;
    request->_110 = minor;
    request->_114 = status;
    request->_118 = offset;
    return TRUE;
}

// TODO Name: state UNK_80353D2C_STATUS
void fn_8035662C(Unk80351284 *request) {
    char data[1024];
    s32 length = sizeof(data);
    Unk80351444Result result = fn_80351444(request, data, &length);

    if (result == UNK_80351444_FAILED) {
        return;
    }
    if (result == UNK_80351444_NOTHING) {
        return;
    }
    if (result == UNK_80351444_DATA) {
        if (request->_190._04) {
            if (!fn_80350ABC(&request->_0C0, data, length)) {
                return;
            }
            if (!fn_803512F4(request)) {
                request->_120 = TRUE;
                request->_03C = UNK_80353C6C_ENCRYPTION;
                return;
            }
        } else if (!fn_80350ABC(&request->_09C, data, length)) {
            return;
        }
    }

    char *lineEnd = strstr(request->_09C.mData, "\r\n");
    if (lineEnd != NULL) {
        *lineEnd = '\0';
        s32 lineLength = lineEnd - request->_09C.mData;
        if (!fn_80356514(request)) {
            return;
        }
        request->_11C = lineLength + 2;
        if (request->_114 == 100 && request->_17C) {
            request->_17C = FALSE;
            fn_80351030(&request->_09C);
            request->_010 = UNK_80353D2C_SEND_ELEMENTS;
            fn_8035124C(request, NULL, 0);
            return;
        }
        request->_010 = UNK_80353D2C_HEADERS;
        fn_8035124C(request, NULL, 0);
    } else if (result == UNK_80351444_CLOSED) {
        request->_120 = TRUE;
        request->_03C = UNK_80353C6C_BAD_ANSWER;
        request->_050 = fn_80337FA8(request->_04C);
    }
}

// TODO Name: keeps the data that comes, and gives it to the function at 0x40
BOOL fn_803567B0(Unk80351284 *request, const char *data, s32 length) {
    const char *givenData = NULL;
    s32 givenLength = 0;

    request->_124 += length;
    if (request->_124 == request->_128 || request->_154) {
        request->_120 = TRUE;
    }
    if (request->_00C == UNK_803567B0_KEEP) {
        if (!fn_80350ABC(&request->_0E4, data, length)) {
            return FALSE;
        }
        givenData = request->_0E4.mData;
        givenLength = request->_0E4.mLength;
    } else if (request->_00C == UNK_803567B0_1) {
        if (length != 0) {
            request->_120 = TRUE;
            request->_03C = UNK_80353C6C_13;
            return FALSE;
        }
        givenData = data;
        givenLength = length;
    } else if (request->_00C == UNK_803567B0_GIVE) {
        givenData = data;
        givenLength = length;
    }
    fn_8035124C(request, givenData, givenLength);
    return TRUE;
}

// Adds characters to the size of the next part, cut if there are too many.
static inline void addSizeText(Unk80351284 *request, const char *data, s32 length) {
    if (length != 0 && request->_144 < (s32)sizeof(request->_138) - 1) {
        if ((s32)sizeof(request->_138) - 1 - request->_144 < length) {
            length = (s32)sizeof(request->_138) - 1 - request->_144;
        }
        memcpy(request->_138 + request->_144, data, length);
        request->_144 += length;
        request->_138[request->_144] = '\0';
    }
}

// Returns the number that a text in hexadecimal starts with, or -1.
static inline s32 readSize(const char *text) {
    s32 size;
    if (sscanf(text, "%x", &size) != 1) {
        return -1;
    }
    return size;
}

// TODO Name: handles data that was received, in parts if the answer has "Transfer-Encoding: chunked"
BOOL fn_80356894(Unk80351284 *request, const char *data, s32 length) {
    s32 size;
    const char *end;

    if (request->_134) {
        while (length > 0) {
            if (request->_14C == UNK_80356894_SIZE) {
                end = strchr(data, '\n');
                if (end != NULL) {
                    addSizeText(request, data, end - data);
                    end++;
                    length -= end - data;
                    data = end;
                    request->_148 = readSize(request->_138);
                    if (request->_148 == -1) {
                        request->_120 = TRUE;
                        request->_03C = UNK_80353C6C_BAD_ANSWER;
                        return FALSE;
                    }
                    if (request->_148 == 0) {
                        request->_14C = UNK_80356894_END;
                    } else {
                        request->_14C = UNK_80356894_DATA;
                    }
                } else {
                    addSizeText(request, data, length);
                    return TRUE;
                }
            } else if (request->_14C == UNK_80356894_DATA) {
                size = request->_148 < length ? request->_148 : length;
                if (!fn_803567B0(request, data, size)) {
                    return FALSE;
                }
                data += size;
                length -= size;
                request->_148 -= size;
                if (request->_148 == 0) {
                    request->_14C = UNK_80356894_DATA_END;
                }
            } else if (request->_14C == UNK_80356894_DATA_END) {
                end = strchr(data, '\n');
                if (end == NULL) {
                    return TRUE;
                }
                end++;
                length -= end - data;
                data = end;
                request->_138[0] = '\0';
                request->_144 = 0;
                request->_148 = 0;
                request->_14C = UNK_80356894_SIZE;
            } else if (request->_14C == UNK_80356894_END) {
                request->_120 = TRUE;
                return TRUE;
            } else {
                return FALSE;
            }
        }
        return TRUE;
    }
    return fn_803567B0(request, data, length);
}

// TODO Name: state UNK_80353D2C_DATA
void fn_80357074(Unk80351284 *request) {
    char data[0x2000];
    s32 length;
    u32 start = fn_80338FD8();
    u32 elapsed = 0;

    while (!request->_120 && elapsed < request->_184) {
        length = sizeof(data);
        Unk80351444Result result = fn_80351444(request, data, &length);
        if (result == UNK_80351444_FAILED) {
            return;
        }
        if (result == UNK_80351444_NOTHING) {
            return;
        }
        if (result == UNK_80351444_CLOSED) {
            request->_120 = TRUE;
            if (request->_128 > 0 && request->_124 < request->_128) {
                request->_03C = UNK_80353C6C_INCOMPLETE;
            }
            return;
        }
        if (request->_190._04) {
            if (!fn_80350ABC(&request->_0C0, data, length)) {
                return;
            }
            request->_09C.mLength = request->_09C._10;
            if (!fn_803512F4(request)) {
                request->_120 = TRUE;
                request->_03C = UNK_80353C6C_ENCRYPTION;
                return;
            }
            s32 decryptedLength = request->_09C.mLength - request->_09C._10;
            if (decryptedLength != 0) {
                if (!fn_80356894(request, request->_09C.mData + request->_09C._10, decryptedLength)) {
                    return;
                }
            }
        } else if (!fn_80356894(request, data, length)) {
            return;
        }
        elapsed = fn_80338FD8() - start;
    }
}

// Copies a text, with '/' in place of '\\'.
static inline char *copyText(const char *text) {
    char *c;
    char *copy;
    if (text == NULL) {
        return NULL;
    }
    c = fn_80338F04(text);
    copy = c;
    while (*c != '\0') {
        if (*c == '\\') {
            *c = '/';
        }
        c++;
    }
    return copy;
}

static inline void setValue(Unk803571CC *element, const void *value) {
    if (element->_04 == UNK_803571CC_INTEGER) {
        element->_10.mInteger = *(const s32 *)value;
    } else if (element->_04 == UNK_803571CC_FLOAT) {
        element->_10.mFloat = *(const f64 *)value;
    } else if (element->_04 == UNK_803571CC_STRING) {
        if (element->_10.mString != NULL) {
            fn_80339338(element->_10.mString);
        }
        element->_10.mString = copyText((const char *)value);
    }
}

// Returns the string of an element, or the address of its number.
static inline void *getValue(Unk803571CC *element) {
    if (element == NULL) {
        return NULL;
    }
    if (element->_04 == UNK_803571CC_STRING) {
        return element->_10.mString;
    }
    return &element->_10;
}

static inline Unk803571CC *findElement(Unk80336828 **table, const char *name) {
    Unk803571CC key;
    if (table == NULL) {
        table = lbl_806403C8;
    }
    key._00 = (char *)name;
    return (Unk803571CC *)fn_80336B1C(*table, &key);
}

// TODO Name: adds a value to a table and returns its copy
void *fn_803571CC(Unk80336828 **table, const char *name, Unk803571CCType type, const void *value) {
    Unk803571CC element;

    if (table == NULL) {
        table = lbl_806403C8;
    }
    element._00 = fn_80338F04(name);
    element._04 = type;
    element._10.mString = NULL;
    element._08 = 1;
    setValue(&element, value);
    fn_803369D0(*table, &element);
    return getValue(findElement(table, name));
}

// TODO Name: changes a value of a table and returns its copy
void *fn_8035731C(Unk80336828 **table, const char *name, const void *value) {
    Unk803571CC *element = findElement(table, name);

    if (element == NULL) {
        return NULL;
    }
    element->_08 = 0;
    setValue(element, value);
    return getValue(element);
}

// Changes the value of an element, then returns what getValue gives for it.
static inline void *changeValue(Unk803571CC *element, const void *value) {
    setValue(element, value);
    return getValue(element);
}

// TODO Name: subtracts a number from a value of a table and returns the result
void *fn_803577DC(Unk80336828 **table, const char *name, const void *value) {
    Unk803571CC *element = findElement(table, name);

    if (element == NULL) {
        return NULL;
    }
    if (element->_04 == UNK_803571CC_INTEGER) {
        lbl_806403B8 = *(const s32 *)getValue(element) - *(const s32 *)value;
        const s32 *result = &lbl_806403B8;
        return changeValue(element, result);
    }
    if (element->_04 == UNK_803571CC_FLOAT) {
        lbl_806403C0 = *(const f64 *)getValue(element) - *(const f64 *)value;
        const f64 *result = &lbl_806403C0;
        return changeValue(element, result);
    }
    return getValue(element);
}

// TODO Name: multiplies a value of a table by a number and returns the result
void *fn_80357A48(Unk80336828 **table, const char *name, const void *value) {
    Unk803571CC *element = findElement(table, name);

    if (element == NULL) {
        return NULL;
    }
    if (element->_04 == UNK_803571CC_INTEGER) {
        lbl_806403B8 = *(const s32 *)value * *(const s32 *)getValue(element);
        const s32 *result = &lbl_806403B8;
        return changeValue(element, result);
    }
    if (element->_04 == UNK_803571CC_FLOAT) {
        lbl_806403C0 = *(const f64 *)value * *(const f64 *)getValue(element);
        const f64 *result = &lbl_806403C0;
        return changeValue(element, result);
    }
    return getValue(element);
}

// TODO Name: divides a value of a table by a number and returns the result
void *fn_80357CAC(Unk80336828 **table, const char *name, const void *value) {
    Unk803571CC *element = findElement(table, name);

    if (element == NULL) {
        return NULL;
    }
    if (element->_04 == UNK_803571CC_INTEGER) {
        lbl_806403B8 = *(const s32 *)getValue(element) / *(const s32 *)value;
        const s32 *result = &lbl_806403B8;
        return changeValue(element, result);
    }
    if (element->_04 == UNK_803571CC_FLOAT) {
        lbl_806403C0 = *(const f64 *)getValue(element) / *(const f64 *)value;
        const f64 *result = &lbl_806403C0;
        return changeValue(element, result);
    }
    return getValue(element);
}

// TODO Name: adds text to the end of a value of a table and returns the result
void *fn_80357F18(Unk80336828 **table, const char *name, const char *text) {
    Unk803571CC *element = findElement(table, name);

    if (element == NULL) {
        return NULL;
    }
    const char *start = (const char *)getValue(element);
    char *both = (char *)fn_80339314(strlen(start) + strlen(text) + 1);
    strcpy(both, start);
    strcat(both, text);
    setValue(element, both);
    fn_80339338(both);
    return getValue(element);
}

// TODO Name: puts a number in the average that a value of a table holds
void *fn_803580A0(Unk80336828 **table, const char *name, void *value) {
    Unk803571CC *element = findElement(table, name);

    if (element == NULL) {
        return NULL;
    }
    if (element->_04 == UNK_803571CC_INTEGER) {
        s32 sum = *(const s32 *)value + element->_08 * *(const s32 *)getValue(element);
        element->_08++;
        lbl_806403B8 = sum / element->_08;
        const s32 *result = &lbl_806403B8;
        return changeValue(element, result);
    }
    if (element->_04 == UNK_803571CC_FLOAT) {
        f64 sum = *(const f64 *)value + element->_08 * *(const f64 *)getValue(element);
        element->_08++;
        lbl_806403C0 = sum / element->_08;
        const f64 *result = &lbl_806403C0;
        return changeValue(element, result);
    }
    return getValue(element);
}

// Combines each character of a text with one of lbl_8063E6F4.
static inline void changeText(char *text, s32 length) {
    s32 i;
    const char *position;

    position = lbl_8063E6F4;
    for (i = 0; i < length; i++) {
        text[i] ^= *position++;
        if (*position == '\0') {
            position = lbl_8063E6F4;
        }
    }
}

// Removes the requests after a call of their functions.
static inline void removeRequests() {
    if (lbl_806403E4 != NULL) {
        for (s32 i = fn_80335EE8(lbl_806403E4) - 1; i >= 0; i--) {
            char text[] =
                "\x13\x1D\x01\x04\0\0\0(\x1F\x06"
                "E4?\x01\x1B";
            lbl_8063E6F4 = lbl_8044C318;
            changeText(text, sizeof(text) - 1);
            fn_80359C10(i, 0, 0, text, 0);
        }
        fn_80335E54(lbl_806403E4);
        lbl_806403E4 = NULL;
    }
}

// TODO Name: closes the socket, removes the requests after a call of their functions, and frees the received text
void fn_80358364() {
    if (lbl_8063E6F0 != -1) {
        fn_80337C30(lbl_8063E6F0, 2);
        fn_80337BFC(lbl_8063E6F0);
    }
    lbl_8063E6F0 = -1;
    removeRequests();
    if (lbl_806403D4 != NULL) {
        fn_80339338(lbl_806403D4);
        lbl_806403D4 = NULL;
        lbl_806403D8 = 0;
        lbl_806403DC = 0;
    }
}

// TODO Name: whether the socket for "gamestats.gs.nintendowifi.net" exists
s32 fn_8035858C() {
    return lbl_8063E6F0 != -1;
}

// Returns the value of a key in a text, or NULL. It stays until the second call after this one.
static inline char *getText(const char *text, const char *name) {
    char key[256] = "\\";

    lbl_806403E8 ^= 1;
    strcat(key, name);
    strcat(key, "\\");
    const char *position = strstr(text, key);
    if (position == NULL) {
        return NULL;
    }
    position += strlen(key);

    char *result = lbl_80620FE8[lbl_806403E8];
    char *copy = result;
    while (*position != '\0' && *position != '\\') {
        *copy++ = *position++;
    }
    *copy = '\0';
    return result;
}

// Returns the value of a key in a text, or an empty text.
static inline const char *getTextOrEmpty(const char *text, const char *name) {
    const char *value = getText(text, name);
    return value != NULL ? value : "";
}

// Returns the index of a request in lbl_806403E4, or -1.
static inline s32 findRequest(Unk80359C10Type type, s32 localId, s32 profileId) {
    if (lbl_806403E4 == NULL) {
        return -1;
    }
    for (s32 i = 0; i < fn_80335EE8(lbl_806403E4); i++) {
        Unk80359C10 *request = (Unk80359C10 *)fn_80335EF0(lbl_806403E4, i);
        if (request->_00 == type && request->_04 == localId && request->_08 == profileId) {
            return i;
        }
    }
    return -1;
}

// TODO Name: handles an answer that starts with "\getpdr\"
void fn_80358A58(const char *text, s32) {
    s32 success = atoi(getTextOrEmpty(text, "getpdr"));
    s32 localId = atoi(getTextOrEmpty(text, "lid"));
    s32 profileId = atoi(getTextOrEmpty(text, "pid"));
    s64 time = atoi(getTextOrEmpty(text, "mod"));
    s32 request = findRequest(UNK_80359C10_GETPDR, localId, profileId);
    if (request != -1) {
        s32 length = atoi(getTextOrEmpty(text, "length"));
        const char *data = strstr(text, "\\data\\");
        if (data == NULL) {
            length = 0;
            data = "";
        } else {
            data += sizeof("\\data\\") - 1;
        }
        fn_80359C10(request, success, time, data, length);
    }
}

// TODO Name: calls the function of a request and removes the request
void fn_80359C10(s32 index, s32 success, s64 time, const char *data, s32 length) {
    if (index < 0 || index >= fn_80335EE8(lbl_806403E4)) {
        return;
    }
    Unk80359C10 *request = (Unk80359C10 *)fn_80335EF0(lbl_806403E4, index);
    if (request->_18.mAny != NULL) {
        switch (request->_00) {
            case UNK_80359C10_PAUTHR:
                request->_18.mPauthr(request->_04, request->_08, success, data, request->_14);
                break;
            case UNK_80359C10_GETPDR:
                request->_18.mGetpdr(request->_04,
                                     request->_08,
                                     request->_0C,
                                     request->_10,
                                     success,
                                     time,
                                     data,
                                     length,
                                     request->_14);
                break;
            case UNK_80359C10_SETPDR:
                request->_18.mSetpdr(request->_04,
                                     request->_08,
                                     request->_0C,
                                     request->_10,
                                     success,
                                     time,
                                     request->_14);
                break;
            case UNK_80359C10_GETPIDR: request->_18.mGetpidr(request->_04, request->_08, success, request->_14); break;
        }
    }
    fn_80336270(lbl_806403E4, index);
}

// TODO Name: returns what the callback finds for a name, or adds an integer
s32 fn_80359D64(Unk80359D64 *arg0, const char *name, Unk80359D64Callback callback, s32 value) {
    const void *result;

    if (arg0 == NULL) {
        arg0 = lbl_806403D0;
    }
    if (arg0 == NULL) {
        result = &value;
    } else {
        result = callback(arg0->_0C, name, &value);
        if (result == NULL) {
            result = fn_803571CC(arg0->_0C, name, UNK_803571CC_INTEGER, &value);
        }
    }
    return *(const s32 *)result;
}

// TODO Name: the same with a floating point number
f64 fn_80359DF0(Unk80359D64 *arg0, const char *name, Unk80359D64Callback callback, f64 value) {
    const void *result;

    if (arg0 == NULL) {
        arg0 = lbl_806403D0;
    }
    if (arg0 == NULL) {
        result = &value;
    } else {
        result = callback(arg0->_0C, name, &value);
        if (result == NULL) {
            result = fn_803571CC(arg0->_0C, name, UNK_803571CC_FLOAT, &value);
        }
    }
    return *(const f64 *)result;
}

// TODO Name: the same with a string
const char *fn_80359E7C(Unk80359D64 *arg0, const char *name, Unk80359D64Callback callback, const char *value) {
    const void *result;

    if (arg0 == NULL) {
        arg0 = lbl_806403D0;
    }
    if (arg0 == NULL) {
        result = value;
    } else {
        result = callback(arg0->_0C, name, value);
        if (result == NULL) {
            result = fn_803571CC(arg0->_0C, name, UNK_803571CC_STRING, value);
        }
    }
    return (const char *)result;
}

// TODO Name: writes an IP address and a port, like fn_8034DB4C
const char *fn_8035A44C(u32 address, u16 port, char *string) {
    char *result;

    if (string != NULL) {
        result = string;
    } else {
        lbl_806403F0 ^= 1;
        result = lbl_806211E8[lbl_806403F0];
    }
    if (address != 0) {
        SOInAddr networkAddress;
        networkAddress.addr = address;
        if (port != 0) {
            sprintf(result, "%s:%d", SOInetNtoA(networkAddress), port);
        } else {
            sprintf(result, "%s", SOInetNtoA(networkAddress));
        }
    } else if (port != 0) {
        sprintf(result, ":%d", port);
    } else {
        result[0] = '\0';
    }
    return result;
}

// TODO Name: returns an own IP address: the first private one, else the last one
u32 fn_8035A530() {
    SOHostEnt *entry;
    SOInAddr *address;
    u32 result = 0;

    entry = fn_803388DC();
    if (entry == NULL) {
        return 0;
    }
    for (s32 i = 0;; i++) {
        address = (SOInAddr *)entry->addrList[i];
        if (address == NULL) {
            break;
        }
        if (address->addr != SOHtoNl(LOCAL_ADDRESS)) {
            result = address->addr;
            if (fn_80338A90(address)) {
                return result;
            }
        }
    }
    return result;
}

// Returns the port of a socket, or 0.
static inline u16 getPort(s32 socket) {
    SOSockAddrIn address;
    s32 length = sizeof(address);
    if (fn_80337F14(socket, &address, &length) == -1) {
        return 0;
    }
    return address.port;
}

// Writes the two addresses as text, which is not used.
static inline void formatAddresses(const Unk8035A8F4Addresses *addresses) {
    if (addresses != NULL) {
        fn_8035A44C(addresses->_0._0, addresses->_0._4, NULL);
        fn_8035A44C(addresses->_8._0, addresses->_8._4, NULL);
    }
}

// TODO Name: reads the answers and the addresses that come to a socket; returns whether some are still to come
BOOL fn_8035A5CC(s32 socket, Unk8035A8F4 *result) {
    s32 addressLength = sizeof(SOSockAddrIn);
    SOSockAddrIn address;
    Unk8035A5CC message;
    s32 length;

    if (lbl_8064040C && lbl_80640408 && lbl_80640404 && lbl_80640400 && lbl_806403FC && lbl_806403F8 && lbl_806403F4) {
        return FALSE;
    }
    if (socket != -1) {
        do {
            if (!fn_8033884C(socket)) {
                break;
            }
            length = fn_80337E04(socket, lbl_80621218, sizeof(lbl_80621218), 0, &address, &addressLength);
            if (length == -1) {
                fn_80337FA8(socket);
                break;
            }
            if (memcmp(lbl_80621218, lbl_8063E768, sizeof(message._00)) != 0) {
                return TRUE;
            }
            u8 type = lbl_80621218[offsetof(Unk8035A5CC, _07)];
            if (length < NATNEG_MESSAGE_SIZE) {
                return TRUE;
            }
            if (type == UNK_8035A5CC_ANSWER) {
                memcpy(&message, lbl_80621218, NATNEG_MESSAGE_SIZE);
                switch (message._0C) {
                    case 1:
                        lbl_8064040C = TRUE;
                        fn_8035A44C(address.addr.addr, SONtoHs(address.port), NULL);
                        break;
                    case 2:
                        result->_80 = FALSE;
                        lbl_80640408 = TRUE;
                        fn_8035A44C(address.addr.addr, SONtoHs(address.port), NULL);
                        break;
                    case 3:
                        result->_84 = FALSE;
                        lbl_80640404 = TRUE;
                        fn_8035A44C(address.addr.addr, SONtoHs(address.port), NULL);
                        break;
                }
            } else if (type == UNK_8035A5CC_ADDRESS) {
                memcpy(&message, lbl_80621218, NATNEG_MESSAGE_SIZE);
                message._08 = SONtoHl(message._08);
                switch (message._08) {
                    case 0: lbl_80640400 = TRUE; break;
                    case 3: lbl_806403FC = TRUE; break;
                    case 1: lbl_806403F8 = TRUE; break;
                    case 2: lbl_806403F4 = TRUE; break;
                }
                result->_94[message._08]._0._0 = fn_8035A530();
                result->_94[message._08]._0._4 = SONtoHs(getPort(socket));
                result->_94[message._08]._8._0 = message._0F;
                result->_94[message._08]._8._4 = SONtoHs(message._13);
                fn_8035A44C(address.addr.addr, SONtoHs(address.port), NULL);
                formatAddresses(&result->_94[message._08]);
            }
        } while (socket != -1);
    }
    return TRUE;
}

// TODO Name: calls fn_8035A5CC
BOOL fn_8035A8F0(s32 socket, Unk8035A8F4 *result) {
    return fn_8035A5CC(socket, result);
}

// TODO Name: compares the received addresses and ports with the own ones
BOOL fn_8035A8F4(Unk8035A8F4 *result) {
    const Unk8035A8F4Addresses *addresses = result->_94;

    result->_8C = UNK_8035A8F4_UNKNOWN;
    result->_88 = UNK_8035A8F4_ANSWERS_UNUSED;
    result->_D4 = TRUE;
    if (addresses[0]._8._0 == 0 || addresses[1]._8._0 == 0 || addresses[2]._8._0 == 0) {
        return FALSE;
    }
    if (!result->_84 && !result->_80 && addresses[0]._8._0 == addresses[0]._0._0) {
        result->_8C = UNK_8035A8F4_OWN_ADDRESS;
    } else if (addresses[0]._8._0 == addresses[0]._0._0) {
        result->_8C = UNK_8035A8F4_OWN_ADDRESS_NO_ANSWER;
    } else if (!result->_80 && !result->_84 && abs(addresses[2]._8._4 - addresses[1]._8._4) >= 1) {
        result->_8C = UNK_8035A8F4_OTHER_PORT;
        result->_88 = UNK_8035A8F4_ANSWERS_2_AND_3;
    } else if (result->_80 && !result->_84 && abs(addresses[2]._8._4 - addresses[1]._8._4) >= 1) {
        result->_8C = UNK_8035A8F4_OTHER_PORT;
        result->_88 = UNK_8035A8F4_ANSWER_3;
    } else if (!result->_80 && result->_84 && abs(addresses[2]._8._4 - addresses[1]._8._4) >= 1) {
        result->_8C = UNK_8035A8F4_OTHER_PORT;
        result->_88 = UNK_8035A8F4_ANSWER_2;
    } else if (result->_80 && result->_84 && abs(addresses[2]._8._4 - addresses[1]._8._4) >= 1) {
        result->_8C = UNK_8035A8F4_OTHER_PORT;
        result->_88 = UNK_8035A8F4_NO_ANSWER;
    } else if (result->_84) {
        result->_8C = UNK_8035A8F4_SAME_PORT_NO_ANSWER_3;
    } else if (result->_80 && !result->_84) {
        result->_8C = UNK_8035A8F4_SAME_PORT_NO_ANSWER_2;
    } else if (!result->_80 && !result->_84) {
        result->_8C = UNK_8035A8F4_SAME_PORT;
    } else {
        result->_8C = UNK_8035A8F4_UNKNOWN;
    }
    if (addresses[0]._8._4 == addresses[0]._0._4 && addresses[1]._8._4 == addresses[1]._0._4 &&
        addresses[2]._8._4 == addresses[2]._0._4) {
        result->_90 = UNK_8035A8F4_PORTS_OWN;
    } else if (addresses[0]._8._4 == addresses[1]._8._4 && addresses[1]._8._4 == addresses[2]._8._4) {
        result->_90 = UNK_8035A8F4_PORTS_SAME;
    } else if (addresses[0]._8._4 == addresses[0]._0._4 && addresses[2]._8._4 - addresses[1]._8._4 == 1) {
        result->_90 = UNK_8035A8F4_PORTS_OWN_THEN_NEXT;
    } else if (addresses[2]._8._4 - addresses[1]._8._4 == 1) {
        result->_90 = UNK_8035A8F4_PORTS_NEXT;
    } else {
        result->_90 = UNK_8035A8F4_PORTS_UNKNOWN;
    }
    if (addresses[3]._8._4 != 0 && addresses[0]._8._4 != addresses[3]._8._4) {
        result->_D4 = FALSE;
    }
    return TRUE;
}

// TODO Name: frees lbl_80640410
void fn_8035ABB4() {
    if (lbl_80640410 != NULL) {
        fn_80335E54(lbl_80640410);
        lbl_80640410 = NULL;
    }
}

// TODO Name: the same as fn_8035A530
u32 fn_8035ABE8() {
    SOHostEnt *entry;
    SOInAddr *address;
    u32 result = 0;

    entry = fn_803388DC();
    if (entry == NULL) {
        return 0;
    }
    for (s32 i = 0;; i++) {
        address = (SOInAddr *)entry->addrList[i];
        if (address == NULL) {
            break;
        }
        if (address->addr != SOHtoNl(LOCAL_ADDRESS)) {
            result = address->addr;
            if (fn_80338A90(address)) {
                return result;
            }
        }
    }
    return result;
}

// TODO Name: reads messages for 10 seconds, then gives the result to lbl_8064042C
BOOL fn_8035B128(s32 socket) {
    BOOL waiting = TRUE;

    if (socket != -1) {
        if (fn_80338FD8() - lbl_80640428 < ADDRESS_TIME_LIMIT) {
            waiting = fn_8035A8F0(socket, &lbl_80621418);
        } else {
            waiting = FALSE;
        }
        if (!waiting) {
            BOOL success = fn_8035A8F4(&lbl_80621418);
            lbl_8064042C(success, lbl_80621418);
            lbl_8063E778 = lbl_80621418._8C;
            lbl_80640424 = lbl_80621418._90;
            if (lbl_8063E770 != -1) {
                fn_80337BFC(lbl_8063E770);
            }
            lbl_8063E770 = -1;
            if (lbl_8063E774 != -1) {
                fn_80337BFC(lbl_8063E774);
            }
            lbl_8063E774 = -1;
        }
    }
    return waiting;
}

static inline Unk8035B548 *findNegotiation(s32 id) {
    if (lbl_80640410 == NULL) {
        return NULL;
    }
    for (s32 i = 0; i < fn_80335EE8(lbl_80640410); i++) {
        Unk8035B548 *negotiation = (Unk8035B548 *)fn_80335EF0(lbl_80640410, i);
        if (negotiation->_08 == id) {
            return negotiation;
        }
    }
    return NULL;
}

// TODO Name: ends the negotiation with a number
void fn_8035B548(s32 id) {
    Unk8035B548 *negotiation = findNegotiation(id);

    if (negotiation == NULL) {
        return;
    }
    if (negotiation->_00 != -1) {
        fn_80337BFC(negotiation->_00);
    }
    negotiation->_00 = -1;
    negotiation->_10 = UNK_8035B548_END;
}

// TODO Name: calls fn_8035B5F4 for each negotiation
void fn_8035BADC() {
    if (lbl_80640410 == NULL || fn_80335EE8(lbl_80640410) == 0) {
        fn_8035B5F4(NULL);
        return;
    }
    for (s32 i = fn_80335EE8(lbl_80640410) - 1; i >= 0; i--) {
        fn_8035B5F4((Unk8035B548 *)fn_80335EF0(lbl_80640410, i));
    }
}

// TODO Name: returns a number from 0 to limit that depends on the key
u8 fn_8035C4F4(const u8 *table, u32 limit, const u8 *key, u32 keyLength, u8 *sum, u32 *position) {
    u32 tries;
    u32 mask;
    u32 value;

    if (limit == 0) {
        return 0;
    }
    tries = 0;
    mask = 1;
    while (mask < limit) {
        mask = (mask << 1) + 1;
    }
    do {
        *sum = table[*sum] + key[(*position)++];
        if (*position >= keyLength) {
            *position = 0;
            *sum += keyLength;
        }
        value = mask & *sum;
        if (++tries > 11) {
            value %= limit;
        }
    } while (value > limit);
    return value;
}

// Sets up a cipher without a key.
static inline void initCipher(Unk8035C848 *cipher) {
    s32 i;
    s32 j;
    cipher->_100 = 1;
    cipher->_101 = 3;
    cipher->_102 = 5;
    cipher->_103 = 7;
    cipher->_104 = 11;
    for (i = 0, j = 255; i < 256; i++, j--) {
        cipher->_000[i] = j;
    }
}

// TODO Name: sets up a cipher from a key
void fn_8035C59C(Unk8035C848 *cipher, const u8 *key, u32 keyLength) {
    s32 i;
    u32 position;
    u8 sum;
    u8 other;
    u8 value;

    if (keyLength < 1) {
        initCipher(cipher);
        return;
    }
    for (i = 0; i < 256; i++) {
        cipher->_000[i] = i;
    }
    position = 0;
    sum = 0;
    for (i = 255; i >= 0; i--) {
        other = fn_8035C4F4(cipher->_000, i, key, keyLength, &sum, &position);
        value = cipher->_000[i];
        cipher->_000[i] = cipher->_000[other];
        cipher->_000[other] = value;
    }
    cipher->_100 = cipher->_000[1];
    cipher->_101 = cipher->_000[3];
    cipher->_102 = cipher->_000[5];
    cipher->_103 = cipher->_000[7];
    cipher->_104 = cipher->_000[sum];
}

// TODO Name: decrypts data in place
void fn_8035C848(Unk8035C848 *cipher, u8 *data, s32 length) {
    for (s32 i = 0; i < length; i++, data++) {
        u8 encrypted = *data;
        cipher->_101 += cipher->_000[cipher->_100];
        cipher->_100++;
        u8 value = cipher->_000[cipher->_104];
        cipher->_000[cipher->_104] = cipher->_000[cipher->_101];
        cipher->_000[cipher->_101] = cipher->_000[cipher->_103];
        cipher->_000[cipher->_103] = cipher->_000[cipher->_100];
        cipher->_000[cipher->_100] = value;
        cipher->_102 += cipher->_000[value];
        cipher->_103 = encrypted ^ cipher->_000[(u8)(cipher->_000[cipher->_102] + cipher->_000[cipher->_100])] ^
                       cipher->_000[cipher->_000[(u8)(cipher->_000[cipher->_101] +
                                                      (cipher->_000[cipher->_103] + cipher->_000[cipher->_104]))]];
        cipher->_104 = encrypted;
        *data = cipher->_103;
    }
}

// TODO Name: takes a server out of a linked list; returns whether it was there
BOOL fn_8035C928(Unk8035C928 *servers, Unk8035D660 *server) {
    Unk8035D660 *current;
    Unk8035D660 *previous;

    for (current = servers->mFirst, previous = NULL; current != NULL; current = current->_24) {
        if (current == server) {
            if (previous != NULL) {
                previous->_24 = current->_24;
            }
            if (servers->mFirst == current) {
                servers->mFirst = current->_24;
            }
            if (servers->mLast == current) {
                servers->mLast = previous;
            }
            servers->mCount--;
            return TRUE;
        }
        previous = current;
    }
    return FALSE;
}

// Writes the request for UNK_8035CC1C_BINARY; returns its length.
static inline s32 writeBinaryRequest(Unk8035CC1C *query, Unk8035D660 *server, u8 *data) {
    s32 length = 0;

    if (server->_14 & UNK_8035D660_NUMBER_FIRST) {
        data[length++] = 0xFE;
        data[length++] = 0xFD;
        data[length++] = 9;
        memcpy(data + length, &server->_1C, sizeof(server->_1C));
        length += sizeof(server->_1C);
        return length;
    }
    u32 number = SOHtoNl(server->_20);
    data[length++] = 0xFE;
    data[length++] = 0xFD;
    data[length++] = 0;
    memcpy(data + length, &server->_1C, sizeof(server->_1C));
    length += sizeof(server->_1C);
    if (number != 0) {
        memcpy(data + length, &number, sizeof(number));
        length += sizeof(number);
    }
    if (server->_14 & UNK_8035D660_ASK_SOME_KEYS) {
        data[length++] = query->_40;
        for (s32 i = 0; i < query->_40; i++) {
            data[length++] = query->_2C[i];
        }
        data[length++] = 0;
        data[length++] = 0;
        return length;
    }
    data[length++] = 0xFF;
    data[length++] = 0xFF;
    data[length++] = 0xFF;
    data[length++] = 1;
    return length;
}

// Adds a server at the end of a linked list.
static inline void appendServer(Unk8035C928 *servers, Unk8035D660 *server) {
    if (servers->mLast != NULL) {
        servers->mLast->_24 = server;
    }
    servers->mLast = server;
    server->_24 = NULL;
    if (servers->mFirst == NULL) {
        servers->mFirst = server;
    }
    servers->mCount++;
}

// TODO Name: asks a server for its keys and adds it to the servers that were asked
void fn_8035C99C(Unk8035CC1C *query, Unk8035D660 *server) {
    SOSockAddrIn address;
    u8 data[256];
    s32 length;
    BOOL sent = FALSE;

    address.family = SO_PF_INET;
    server->_1C = fn_80338FD8();
    if (!(server->_14 & UNK_8035D660_ASK_NOTHING)) {
        if (query->_00 == UNK_8035CC1C_BINARY) {
            length = writeBinaryRequest(query, server, data);
        } else if (server->_14 & UNK_8035D660_ASK_SOME_KEYS) {
            memcpy(data, "\\basic\\\\info\\", 13);
            length = 13;
        } else {
            memcpy(data, "\\status\\", 8);
            length = 8;
        }
        if (server->_00 == query->_28 && (server->_15 & UNK_803605F0_PRIVATE_ADDRESS)) {
            address.addr.addr = server->_08;
            address.port = server->_0C;
        } else {
            address.addr.addr = server->_00;
            address.port = server->_04;
        }
        fn_80337E94(query->_20, data, length, 0, &address, sizeof(address));
        sent = TRUE;
    }
    if (sent) {
        appendServer(&query->_08, server);
    } else {
        server->_1C = 0;
    }
}

// Empties a linked list without freeing its servers.
static inline void emptyServers(Unk8035C928 *servers) {
    servers->mLast = NULL;
    servers->mFirst = NULL;
    servers->mCount = 0;
}

// TODO Name: does nothing unless lbl_80640368 is 1 or noCheck is set
void fn_8035CC1C(
    Unk8035CC1C *query, s32 limit, Unk8035CC1CKind kind, BOOL noCheck, Unk8035CC1CCallback callback, void *param) {
    if (!noCheck && lbl_80640368 != 1) {
        return;
    }
    fn_80338FD0();
    query->_00 = kind;
    query->_04 = limit;
    query->_40 = 0;
    query->_44 = callback;
    query->_48 = param;
    query->_28 = 0;
    query->_20 = fn_80337BC4(SO_PF_INET, SO_SOCK_DGRAM, SO_IPPROTO_UDP);
    emptyServers(&query->_14);
    emptyServers(&query->_08);
}

// TODO
void fn_8035CCBC(Unk8035CC1C *query, u32 ownAddress) {
    query->_28 = ownAddress;
}

// TODO Name: forgets all servers
void fn_8035CCC4(Unk8035CC1C *query) {
    emptyServers(&query->_14);
    emptyServers(&query->_08);
}

// TODO Name: closes the socket and forgets all servers
void fn_8035CCE4(Unk8035CC1C *query) {
    fn_80337BFC(query->_20);
    query->_20 = -1;
    emptyServers(&query->_14);
    emptyServers(&query->_08);
}

// TODO Name: asks a server for its keys now, or later if too many servers were asked
void fn_8035CD38(Unk8035CC1C *query, Unk8035D660 *server, BOOL first, Unk8035CD38Type type, BOOL numberFirst) {
    server->_14 &= UNK_8035D660_KEYS | UNK_8035D660_ANSWERED;
    server->_28 = 0;
    server->_20 = 0;
    if (type == UNK_8035CD38_NOTHING) {
        return;
    }
    if (type == UNK_8035CD38_SOME_KEYS) {
        server->_14 |= UNK_8035D660_ASK_SOME_KEYS;
    } else if (type == UNK_8035CD38_ALL_KEYS) {
        server->_14 |= UNK_8035D660_ASK_ALL_KEYS;
    } else if (type == UNK_8035CD38_NOTHING) {
        server->_14 |= UNK_8035D660_ASK_NOTHING;
    } else {
        return;
    }
    if (numberFirst && (type == UNK_8035CD38_SOME_KEYS || type == UNK_8035CD38_ALL_KEYS)) {
        server->_14 |= UNK_8035D660_NUMBER_FIRST;
    }
    if (query->_08.mCount < query->_04) {
        fn_8035C99C(query, server);
        return;
    }
    if (first) {
        server->_24 = query->_14.mFirst;
        query->_14.mFirst = server;
        if (query->_14.mLast == NULL) {
            query->_14.mLast = server;
        }
        query->_14.mCount++;
    } else {
        appendServer(&query->_14, server);
    }
}

// Calls the function of a query for a server that answered.
static inline void endQuery(Unk8035CC1C *query, Unk8035D660 *server) {
    server->_14 &= (u8)~UNK_8035D660_ASK;
    server->_1C = fn_80338FD8() - server->_1C;
    fn_8035C928(&query->_08, server);
    query->_44(query, UNK_8035CC1C_ANSWER, server, query->_48);
}

// TODO Name: reads the answer of a server for UNK_8035CC1C_BINARY
void fn_8035CE34(Unk8035CC1C *query, Unk8035D660 *server, const char *data, s32 length) {
    if (data[0] != 0 && data[0] != 9) {
        return;
    }
    data += 5;
    length -= 5;
    if (server->_14 & UNK_8035D660_NUMBER_FIRST) {
        server->_14 &= ~UNK_8035D660_NUMBER_FIRST;
        if (length > 0) {
            server->_20 = atoi(data);
            fn_8035C928(&query->_08, server);
            fn_8035C99C(query, server);
            query->_44(query, UNK_8035CC1C_NUMBER, server, query->_48);
            return;
        }
    } else if (server->_14 & UNK_8035D660_ASK_SOME_KEYS) {
        for (s32 i = 0; i < query->_40; i++) {
            s32 valueLength = fn_8035F214(data, length);
            if (valueLength < 0) {
                break;
            }
            fn_8035D538(server, lbl_8044BB78[query->_2C[i]], data);
            data += valueLength;
            length -= valueLength;
        }
        server->_14 |= UNK_8035D660_SOME_KEYS | UNK_8035D660_ANSWERED;
    } else if (data[0] != '\0' && strncmp("splitnum", data, 8) == 0) {
        fn_8035DC34(server, data, length);
        if (server->_28 != 0xFF) {
            return;
        }
        server->_14 |= UNK_8035D660_KEYS | UNK_8035D660_ANSWERED;
    } else {
        fn_8035DA50(server, data, length);
        server->_14 |= UNK_8035D660_KEYS | UNK_8035D660_ANSWERED;
    }
    endQuery(query, server);
}

// TODO Name: reads the answers that came. With discard, reads socket 0 in place of the socket of the query and does not
// use what it reads. The only caller does not set it.
void fn_8035D00C(Unk8035CC1C *query, BOOL discard) {
    SOSockAddrIn address;
    s32 addressLength = sizeof(address);
    char data[2048];
    Unk8035D660 *server;
    s32 length;
    s32 socket = 0;

    if (!discard) {
        socket = query->_20;
    }
    while (fn_8033884C(socket)) {
        length = fn_80337E04(socket, data, sizeof(data) - 1, 0, &address, &addressLength);
        if (length == -1) {
            break;
        }
        data[length] = '\0';
        for (server = query->_08.mFirst; server != NULL; server = server->_24) {
            if ((discard && (server->_15 & UNK_803605F0_ADDRESS_10) && server->_10 == address.addr.addr) ||
                (server->_00 == address.addr.addr && (server->_04 == address.port || discard)) ||
                (server->_00 == query->_28 && (server->_15 & UNK_803605F0_PRIVATE_ADDRESS) &&
                 server->_08 == address.addr.addr && server->_0C == address.port)) {
                if (!discard) {
                    if (query->_00 == UNK_8035CC1C_BINARY) {
                        fn_8035CE34(query, server, data, length);
                    } else {
                        BOOL final = strstr(data, "\\final\\") != NULL;
                        fn_8035D894(server, data);
                        if (final) {
                            if (server->_14 & UNK_8035D660_ASK_SOME_KEYS) {
                                server->_14 |= UNK_8035D660_SOME_KEYS | UNK_8035D660_ANSWERED;
                            } else {
                                server->_14 |= UNK_8035D660_ALL_KEYS | UNK_8035D660_ANSWERED;
                            }
                            endQuery(query, server);
                        }
                    }
                }
                break;
            }
        }
    }
}

// Takes the first server out of a linked list.
static inline Unk8035D660 *removeFirstServer(Unk8035C928 *servers) {
    Unk8035D660 *server = servers->mFirst;
    if (server != NULL) {
        servers->mFirst = server->_24;
        if (servers->mFirst == NULL) {
            servers->mLast = NULL;
        }
        servers->mCount--;
    }
    return server;
}

// TODO Name: reads the answers, gives up the servers that did not answer and asks the next ones
void fn_8035D1E8(Unk8035CC1C *query) {
    if (query->_08.mCount == 0) {
        return;
    }
    fn_8035D00C(query, FALSE);
    u32 now = fn_80338FD8();
    while (query->_08.mFirst != NULL) {
        if (now <= query->_08.mFirst->_1C + ANSWER_TIME_LIMIT) {
            break;
        }
        query->_08.mFirst->_15 |= UNK_8035D660_NO_ANSWER;
        query->_08.mFirst->_1C = ANSWER_TIME_LIMIT;
        query->_08.mFirst->_15 &= (u8)~UNK_8035D660_ANY_ASK;
        query->_44(query, UNK_8035CC1C_NO_ANSWER, query->_08.mFirst, query->_48);
        removeFirstServer(&query->_08);
    }
    if (query->_14.mCount > 0) {
        while (query->_08.mCount < query->_04 && query->_14.mCount > 0) {
            fn_8035C99C(query, removeFirstServer(&query->_14));
        }
    }
    if (query->_08.mCount == 0) {
        query->_44(query, UNK_8035CC1C_END, NULL, query->_48);
    }
}

// TODO Name: adds a key to ask for
void fn_8035D364(Unk8035CC1C *query, u8 key) {
    if (query->_40 >= 20) {
        return;
    }
    query->_2C[query->_40++] = key;
}

// TODO Name: stops asking a server
void fn_8035D384(Unk8035CC1C *query, Unk8035D660 *server) {
    if (!fn_8035C928(&query->_08, server)) {
        fn_8035C928(&query->_14, server);
    }
}

// Hash of a text, without regard to case.
static inline u32 hashText(const char *text) {
    u32 hash = 0;
    while (*text != '\0') {
        hash = hash * 0x9CCF9319 + tolower(*text);
        text++;
    }
    return hash;
}

// TODO Name: hash of a string, whatever the case of its letters
s32 fn_8035D3D4(const void *element, s32 bucketCount) {
    return hashText(((const Unk8035F12C *)element)->_0) % bucketCount;
}

// TODO
int fn_8035D448(const void *element0, const void *element1) {
    return strcmpi(((const Unk8035F12C *)element0)->_0, ((const Unk8035F12C *)element1)->_0);
}

// TODO Name: frees the string that an element points to
void fn_8035D454(void *element) {
    fn_80339338(*(char **)element);
}

// TODO Name: table of the strings that are shared, created at the first call
Unk80336828 *fn_8035D45C(Unk8035F028 *) {
    if (lbl_80640440 == NULL) {
        lbl_80640440 = fn_80336828(sizeof(Unk8035F12C), 500, 4, fn_8035D3D4, fn_8035D448, fn_8035D454);
    }
    return lbl_80640440;
}

// TODO Name: frees the table of the strings that are shared if it is empty
void fn_8035D4B4(Unk8035F028 *) {
    if (lbl_80640440 != NULL && fn_80336948(lbl_80640440) == 0) {
        fn_803368CC(lbl_80640440);
        lbl_80640440 = NULL;
    }
}

// TODO Name: frees a server
void fn_8035D4F8(Unk8035D660 **element) {
    Unk8035D660 *server = *element;
    fn_803368CC(server->_18);
    server->_18 = NULL;
    fn_80339338(server);
}

// TODO Name: sets the value of a key
void fn_8035D538(Unk8035D660 *server, const char *name, const char *value) {
    Unk8035D538 key;
    key._0 = fn_8035F12C(NULL, name);
    key._4 = fn_8035F12C(NULL, value);
    fn_803369D0(server->_18, &key);
}

// TODO Name: value of a key
const char *fn_8035D604(Unk8035D660 *server, const char *name, const char *defaultValue) {
    Unk8035D538 key;
    const Unk8035D538 *found;

    if (server == NULL) {
        return NULL;
    }
    key._0 = name;
    found = (const Unk8035D538 *)fn_80336B1C(server->_18, &key);
    if (found == NULL) {
        return defaultValue;
    }
    return found->_4;
}

// TODO fn_8032F5D0 prints the result with "SBServerGetPublicAddress      = %s".
char *fn_8035D7F8(const Unk8035D660 *server) {
    SOInAddr address;
    address.addr = server->_00;
    return SOInetNtoA(address);
}

// TODO fn_8032F5D0 prints the result with "SBServerGetPublicInetAddres   = %x".
u32 fn_8035D824(const Unk8035D660 *server) {
    return server->_00;
}

// TODO fn_8032F5D0 prints the result with "SBServerGetPublicQueryPort    = %d".
u16 fn_8035D82C(const Unk8035D660 *server) {
    return SONtoHs(server->_04);
}

// TODO Name: public port in network order
u16 fn_8035D834(const Unk8035D660 *server) {
    return server->_04;
}

// TODO fn_8032F5D0 prints the result with "SBServerHasPrivateAddress     = %d".
BOOL fn_8035D83C(const Unk8035D660 *server) {
    return (server->_15 & UNK_803605F0_PRIVATE_ADDRESS) != 0;
}

// TODO fn_8032F5D0 prints the result with "SBServerGetPrivateAddress     = %s".
char *fn_8035D848(const Unk8035D660 *server) {
    SOInAddr address;
    address.addr = server->_08;
    return SOInetNtoA(address);
}

// TODO fn_8032F5D0 prints the result with "SBServerGetPrivateInetAddress = %x".
u32 fn_8035D874(const Unk8035D660 *server) {
    return server->_08;
}

// TODO fn_8032F5D0 prints the result with "SBServerGetPrivateQueryPort   = %d".
u16 fn_8035D87C(const Unk8035D660 *server) {
    return SONtoHs(server->_0C);
}

// TODO
void fn_8035D884(Unk8035D660 *server, Unk8035D660 *next) {
    server->_24 = next;
}

// TODO
Unk8035D660 *fn_8035D88C(const Unk8035D660 *server) {
    return server->_24;
}

// TODO Name: gives back the two strings of a key
void fn_8035DEA0(void *element) {
    Unk8035D538 *key = (Unk8035D538 *)element;
    fn_8035F1B4(NULL, key->_0);
    fn_8035F1B4(NULL, key->_4);
}

// TODO Name: hash of the name of a key. The DOL holds this function twice, see fn_8035D3D4.
s32 fn_8035DEE0(const void *element, s32 bucketCount) {
    return hashText(((const Unk8035D538 *)element)->_0) % bucketCount;
}

// TODO
int fn_8035DF54(const void *element0, const void *element1) {
    const Unk8035D538 *key0 = (const Unk8035D538 *)element0;
    const Unk8035D538 *key1 = (const Unk8035D538 *)element1;

    if (key0->_0 == NULL || key1->_0 == NULL) {
        return 1;
    }
    return strcmpi(key0->_0, key1->_0);
}

// TODO Name: allocates a server
Unk8035D660 *fn_8035DF7C(Unk8035F028 *, u32 address, u16 port) {
    Unk8035D660 *server = (Unk8035D660 *)fn_80339314(sizeof(Unk8035D660));
    if (server == NULL) {
        return NULL;
    }
    server->_18 = fn_80336828(sizeof(Unk8035D538), 8, 4, fn_8035DEE0, fn_8035DF54, fn_8035DEA0);
    if (server->_18 == NULL) {
        fn_80339338(server);
        return NULL;
    }
    server->_14 = 0;
    server->_15 = 0;
    server->_24 = NULL;
    server->_1C = 0;
    server->_10 = 0;
    server->_00 = address;
    server->_04 = port;
    server->_08 = 0;
    server->_0C = 0;
    return server;
}

// TODO
void fn_8035E044(Unk8035D660 *server, u8 flags) {
    server->_15 = flags;
}

// TODO Name: sets the private address and port, in network order
void fn_8035E04C(Unk8035D660 *server, u32 address, u16 port) {
    server->_08 = address;
    server->_0C = port;
}

// TODO
void fn_8035E058(Unk8035D660 *server, u32 address) {
    server->_10 = address;
}

// TODO
void fn_8035E060(Unk8035D660 *server, u8 state) {
    server->_14 = state;
}

// TODO
u8 fn_8035E068(const Unk8035D660 *server) {
    return server->_14;
}

// TODO Name: whether fn_8035DF7C failed. No code writes lbl_80640448, which is NULL.
BOOL fn_8035E070(const Unk8035D660 *server) {
    return server == lbl_80640448;
}

// Clears _830 if a server has its address.
static inline void clearAddress(Unk8035E8B0 *browser, const Unk8035D660 *server) {
    if (server != NULL && server->_00 == browser->_830 && server->_04 == browser->_834) {
        browser->_830 = 0;
    }
}

// TODO Name: function that the list of servers calls
void fn_8035E084(Unk8035F028 *list, Unk8035F028Event event, Unk8035D660 *server, void *param) {
    Unk8035E8B0 *browser = (Unk8035E8B0 *)param;

    switch (event) {
        case UNK_8035F028_ADDED:
            browser->_838(browser, UNK_8035E3B8_ADDED, server, browser->_83C);
            if ((!(server->_14 & UNK_8035D660_KEYS) || !(server->_14 & UNK_8035D660_ANSWERED)) &&
                !(server->_14 & UNK_8035D660_ANY_ASK) && !browser->_82C) {
                Unk8035CD38Type type;
                if (server->_15 & UNK_803605F0_1) {
                    if (browser->_04C._000 == UNK_8035F028_LOCAL || browser->_000._40 == 0) {
                        type = UNK_8035CD38_ALL_KEYS;
                    } else {
                        type = UNK_8035CD38_SOME_KEYS;
                    }
                } else {
                    type = UNK_8035CD38_NOTHING;
                }
                if (list->_7D0 & UNK_8035F028_NUMBER_FIRST) {
                    fn_8035CD38(&browser->_000, server, FALSE, type, TRUE);
                } else {
                    fn_8035CD38(&browser->_000, server, FALSE, type, FALSE);
                }
            }
            break;
        case UNK_8035F028_UPDATED:
            if (!(server->_14 & (UNK_8035D660_KEYS | UNK_8035D660_ANSWERED))) {
                browser->_838(browser, UNK_8035E3B8_NO_KEYS, server, browser->_83C);
            } else {
                browser->_838(browser, UNK_8035E3B8_KEYS, server, browser->_83C);
            }
            break;
        case UNK_8035F028_REMOVED:
            if (server->_14 & UNK_8035D660_ANY_ASK) {
                fn_8035D384(&browser->_000, server);
            }
            browser->_838(browser, UNK_8035E3B8_REMOVED, server, browser->_83C);
            break;
        case UNK_8035F028_END:
            if (browser->_828) {
                fn_80360044(list);
            }
            if (fn_80335EE8(list->_004) == 0 || browser->_000._08.mCount == 0) {
                browser->_838(browser, UNK_8035E3B8_END, NULL, browser->_83C);
            }
            break;
        case UNK_8035F028_ERROR:        browser->_838(browser, UNK_8035E3B8_ERROR, NULL, browser->_83C); break;
        case UNK_8035F028_OWN_ADDRESS:  fn_8035CCBC(&browser->_000, browser->_04C._6A4); break;
        case UNK_8035F028_DISCONNECTED:
        case UNK_8035F028_7:            break;
    }
    clearAddress(browser, server);
}

// TODO Name: function that is called when servers send their keys
void fn_8035E2BC(Unk8035CC1C *, Unk8035CC1CEvent event, Unk8035D660 *server, void *param) {
    Unk8035E8B0 *browser = (Unk8035E8B0 *)param;

    switch (event) {
        case UNK_8035CC1C_NO_ANSWER: browser->_838(browser, UNK_8035E3B8_NO_KEYS, server, browser->_83C); break;
        case UNK_8035CC1C_ANSWER:    browser->_838(browser, UNK_8035E3B8_KEYS, server, browser->_83C); break;
        case UNK_8035CC1C_END:       browser->_838(browser, UNK_8035E3B8_END, server, browser->_83C); break;
        case UNK_8035CC1C_NUMBER:    browser->_838(browser, UNK_8035E3B8_NUMBER, server, browser->_83C); return;
    }
    clearAddress(browser, server);
}

// TODO Name: allocates a search for servers; returns NULL unless lbl_80640368 is 1 or noCheck is set
Unk8035E8B0 *fn_8035E3B8(const char *arg0,
                         const char *arg1,
                         const char *arg2,
                         s32 arg3,
                         s32 limit,
                         Unk8035CC1CKind kind,
                         BOOL noCheck,
                         Unk8035E3B8Callback callback,
                         void *param) {
    if (!noCheck && lbl_80640368 != 1) {
        return NULL;
    }
    Unk8035E8B0 *browser = (Unk8035E8B0 *)fn_80339314(sizeof(Unk8035E8B0));
    if (browser == NULL) {
        return NULL;
    }
    browser->_838 = callback;
    browser->_83C = param;
    browser->_82C = FALSE;
    fn_8035F24C(&browser->_04C, arg0, arg1, arg2, arg3, noCheck, fn_8035E084, browser);
    fn_8035CC1C(&browser->_000, limit, kind, noCheck, fn_8035E2BC, browser);
    return browser;
}

// TODO Name: frees a search for servers
void fn_8035E49C(Unk8035E8B0 *browser) {
    fn_803601B0(&browser->_04C);
    fn_8035CCE4(&browser->_000);
    fn_80339338(browser);
}

// TODO Name: asks for the list of servers; without async, returns when it is complete and all servers were asked
Unk8035F028Result fn_8035E4DC(Unk8035E8B0 *browser,
                              BOOL async,
                              BOOL disconnect,
                              const u8 *keys,
                              s32 keyCount,
                              const char *filter,
                              s32 options,
                              s32 limit) {
    char names[256] = {0};
    const char *name;
    s32 length = 0;
    Unk8035F028Result result;

    browser->_828 = disconnect;
    browser->_000._40 = 0;
    for (s32 i = 0; i < keyCount; i++) {
        name = lbl_8044BB78[keys[i]];
        s32 nameLength = strlen(name);
        if (length + nameLength + 1 >= 256) {
            break;
        }
        length += sprintf(names + length, "\\%s", name);
        fn_8035D364(&browser->_000, keys[i]);
    }
    result = fn_8035F880(&browser->_04C, names, filter, options, limit);
    if (result != UNK_8035F028_SUCCESS) {
        return result;
    }
    if (!async) {
        while (browser->_04C._000 == UNK_8035F028_LIST ||
               (browser->_000._08.mCount > 0 && result == UNK_8035F028_SUCCESS)) {
            fn_80339024(10);
            fn_8035D1E8(&browser->_000);
            result = fn_80362518(&browser->_04C);
        }
    }
    return result;
}

// TODO
Unk8035F028Result fn_8035E620(
    Unk8035E8B0 *browser, BOOL async, BOOL disconnect, const u8 *keys, s32 keyCount, const char *filter, s32 limit) {
    return fn_8035E4DC(browser, async, disconnect, keys, keyCount, filter, UNK_8035E4DC_LIMIT, limit);
}

// TODO Name: searches servers in the local network, on the ports from firstPort to lastPort
Unk8035F028Result fn_8035E62C(Unk8035E8B0 *browser, BOOL async, u16 firstPort, u16 lastPort) {
    Unk8035F028Result result = UNK_8035F028_SUCCESS;

    fn_80360044(&browser->_04C);
    fn_8035CCC4(&browser->_000);
    fn_8035FD80(&browser->_04C, firstPort, lastPort, browser->_000._00);
    if (!async) {
        while (browser->_04C._000 == UNK_8035F028_LOCAL ||
               (browser->_000._08.mCount > 0 && result == UNK_8035F028_SUCCESS)) {
            fn_80339024(10);
            fn_8035D1E8(&browser->_000);
            result = fn_80362518(&browser->_04C);
        }
    }
    return result;
}

// TODO Name: sends data to a server through the server that gives the list
Unk8035F028Result fn_8035E6DC(Unk8035E8B0 *browser, const char *address, u16 port, const void *data, s32 size) {
    return fn_803621E4(&browser->_04C, fn_80337F70(address), SOHtoNs(port), data, size);
}

// TODO Name: sends a number to a server through the server that gives the list
Unk8035F028Result fn_8035E744(Unk8035E8B0 *browser, const char *address, u16 port, u32 cookie) {
    return fn_803622E8(&browser->_04C, fn_80337F70(address), SOHtoNs(port), cookie);
}

// TODO Name: removes a server from the list; fn_8032F848 then prints "Deleted server [%d]"
void fn_8035E7B4(Unk8035E8B0 *browser, Unk8035D660 *server) {
    s32 index = fn_8035EF00(&browser->_04C, server);
    if (index != -1) {
        fn_8035EF88(&browser->_04C, index);
    }
}

// TODO Name: reads what came from the servers and for the list
Unk8035F028Result fn_8035E7F8(Unk8035E8B0 *browser) {
    fn_8035D1E8(&browser->_000);
    return fn_80362518(&browser->_04C);
}

// TODO Name: stops and removes all servers
void fn_8035E82C(Unk8035E8B0 *browser) {
    fn_80360044(&browser->_04C);
    fn_8035CCC4(&browser->_000);
    fn_8035F050(&browser->_04C);
}

// TODO
Unk8035E86CState fn_8035E86C(Unk8035E8B0 *browser) {
    if (browser->_000._08.mCount > 0) {
        return UNK_8035E86C_SERVERS;
    }
    if (browser->_04C._000 == UNK_8035F028_LIST || browser->_04C._000 == UNK_8035F028_LOCAL) {
        return UNK_8035E86C_LIST;
    }
    if (browser->_04C._000 == UNK_8035F028_CLOSED) {
        return UNK_8035E86C_CLOSED;
    }
    return UNK_8035E86C_OPEN;
}

// TODO Returns a server of the list; fn_8032F848 prints its index ("Deleted server [%d]").
Unk8035D660 *fn_8035E8B0(Unk8035E8B0 *browser, s32 index) {
    return fn_8035F028(&browser->_04C, index);
}

// TODO Name: number of servers
s32 fn_8035E8B8(Unk8035E8B0 *browser) {
    return fn_8035F020(&browser->_04C);
}

// TODO Name: sorts the servers by the value of a key
void fn_8035E8C0(Unk8035E8B0 *browser, BOOL ascending, const char *name, Unk8035ED94Type type) {
    Unk8035ED94 key;
    key._100 = type;
    strcpy(key._000, name);
    fn_8035ED94(&browser->_04C, ascending, key);
}

// TODO
u32 fn_8035E940(Unk8035E8B0 *browser) {
    return browser->_04C._6A4;
}

// Sign of a number, as 1, 0 or -1.
static inline s32 getSign(f32 value) {
    if (value > 0.0f) {
        return 1;
    }
    return value < 0.0f ? -1 : 0;
}

// TODO Name: compares two servers by the second key
s32 fn_8035E948(Unk8035D660 *server0, Unk8035D660 *server1) {
    const Unk8035ED94 *key = &lbl_80640454->_59C;
    s32 result;
    f64 difference;

    switch (key->_100) {
        case UNK_8035ED94_INTEGER:
            result = fn_8035D660(server0, key->_000, 0) - fn_8035D660(server1, key->_000, 0);
            break;
        case UNK_8035ED94_FLOAT:
            difference = fn_8035D784(server0, key->_000, 0.0) - fn_8035D784(server1, key->_000, 0.0);
            if (!lbl_80640454->_6A0) {
                difference = -difference;
            }
            return getSign(difference);
        case UNK_8035ED94_STRING:
            result = strcmp(fn_8035D604(server0, key->_000, ""), fn_8035D604(server1, key->_000, ""));
            break;
        case UNK_8035ED94_STRING_CASE_INSENSITIVE:
            result = strcmpi(fn_8035D604(server0, key->_000, ""), fn_8035D604(server1, key->_000, ""));
            break;
        default: return 0;
    }
    if (!lbl_80640454->_6A0) {
        result = -result;
    }
    return result;
}

// TODO Name: UNK_8035ED94_INTEGER
int fn_8035EAD8(const void *element0, const void *element1) {
    Unk8035D660 *server0 = *(Unk8035D660 *const *)element0;
    Unk8035D660 *server1 = *(Unk8035D660 *const *)element1;
    const Unk8035ED94 *key = &lbl_80640454->_498;
    s32 result = fn_8035D660(server0, key->_000, 0) - fn_8035D660(server1, key->_000, 0);

    if (result == 0) {
        return fn_8035E948(server0, server1);
    }
    if (!lbl_80640454->_6A0) {
        result = -result;
    }
    return result;
}

// TODO Name: UNK_8035ED94_FLOAT
int fn_8035EB74(const void *element0, const void *element1) {
    Unk8035D660 *server0 = *(Unk8035D660 *const *)element0;
    Unk8035D660 *server1 = *(Unk8035D660 *const *)element1;
    const Unk8035ED94 *key = &lbl_80640454->_498;
    f64 difference = fn_8035D784(server0, key->_000, 0.0) - fn_8035D784(server1, key->_000, 0.0);

    if (!((f32)difference > 0.0f) && !((f32)difference < 0.0f)) {
        return fn_8035E948(server0, server1);
    }
    if (!lbl_80640454->_6A0) {
        difference = -difference;
    }
    return getSign(difference);
}

// TODO Name: UNK_8035ED94_STRING
int fn_8035EC4C(const void *element0, const void *element1) {
    Unk8035D660 *server0 = *(Unk8035D660 *const *)element0;
    Unk8035D660 *server1 = *(Unk8035D660 *const *)element1;
    const Unk8035ED94 *key = &lbl_80640454->_498;
    s32 result = strcmp(fn_8035D604(server0, key->_000, ""), fn_8035D604(server1, key->_000, ""));

    if (result == 0) {
        return fn_8035E948(server0, server1);
    }
    if (!lbl_80640454->_6A0) {
        result = -result;
    }
    return result;
}

// TODO Name: UNK_8035ED94_STRING_CASE_INSENSITIVE
int fn_8035ECF0(const void *element0, const void *element1) {
    Unk8035D660 *server0 = *(Unk8035D660 *const *)element0;
    Unk8035D660 *server1 = *(Unk8035D660 *const *)element1;
    const Unk8035ED94 *key = &lbl_80640454->_498;
    s32 result = strcmpi(fn_8035D604(server0, key->_000, ""), fn_8035D604(server1, key->_000, ""));

    if (result == 0) {
        return fn_8035E948(server0, server1);
    }
    if (!lbl_80640454->_6A0) {
        result = -result;
    }
    return result;
}

// TODO Name: index of a server, -1 if it is not in the list
s32 fn_8035EF00(Unk8035F028 *list, const Unk8035D660 *server) {
    s32 count = fn_80335EE8(list->_004);

    for (s32 i = 0; i < count; i++) {
        if (server == *(Unk8035D660 **)fn_80335EF0(list->_004, i)) {
            return i;
        }
    }
    return -1;
}

// Adds a server to those that freeRemovedServers frees.
static inline void addRemovedServer(Unk8035F028 *list, Unk8035D660 *server) {
    if (list->_7D8 == NULL) {
        fn_8035D884(server, NULL);
    } else {
        fn_8035D884(server, list->_7D8);
    }
    list->_7D8 = server;
}

// TODO Name: removes a server
void fn_8035EF88(Unk8035F028 *list, s32 index) {
    Unk8035D660 *server = *(Unk8035D660 **)fn_80335EF0(list->_004, index);
    list->_488(list, UNK_8035F028_REMOVED, server, list->_494);
    fn_80336270(list->_004, index);
    addRemovedServer(list, server);
}

// TODO Name: number of servers
s32 fn_8035F020(Unk8035F028 *list) {
    return fn_80335EE8(list->_004);
}

// TODO
Unk8035D660 *fn_8035F028(Unk8035F028 *list, s32 index) {
    return *(Unk8035D660 **)fn_80335EF0(list->_004, index);
}

// Frees the servers that addRemovedServer kept.
static inline void freeRemovedServers(Unk8035F028 *list) {
    Unk8035D660 *server;
    Unk8035D660 *next;

    if (list->_7D8 == NULL) {
        return;
    }
    for (server = list->_7D8; server != NULL; server = next) {
        next = fn_8035D88C(server);
        fn_8035D4F8(&server);
    }
    list->_7D8 = NULL;
}

// TODO Name: removes and frees all servers
void fn_8035F050(Unk8035F028 *list) {
    s32 count = fn_80335EE8(list->_004);

    for (s32 i = 0; i < count; i++) {
        addRemovedServer(list, *(Unk8035D660 **)fn_80335EF0(list->_004, i));
    }
    fn_80336708(list->_004);
    freeRemovedServers(list);
}

// TODO Name: copy of a string that is shared by all that ask for it
const char *fn_8035F12C(Unk8035F028 *list, const char *string) {
    Unk8035F12C shared;
    Unk8035F12C *found;

    shared._0 = string;
    found = (Unk8035F12C *)fn_80336B1C(fn_8035D45C(list), &shared);
    if (found != NULL) {
        found->_4++;
        return found->_0;
    }
    shared._0 = fn_80338F04(string);
    shared._4 = 1;
    fn_803369D0(fn_8035D45C(list), &shared);
    return shared._0;
}

// TODO Name: gives back a string from fn_8035F12C
void fn_8035F1B4(Unk8035F028 *list, const char *string) {
    Unk8035F12C shared;
    Unk8035F12C *found;

    shared._0 = string;
    found = (Unk8035F12C *)fn_80336B1C(fn_8035D45C(list), &shared);
    if (found != NULL) {
        found->_4--;
        if (found->_4 == 0) {
            fn_80336A78(fn_8035D45C(list), &shared);
        }
    }
}

// TODO Name: length of a string with its last zero, -1 if the zero is not in the data
s32 fn_8035F214(const char *data, s32 length) {
    for (s32 i = 0; i < length; i++) {
        if (data[i] == '\0') {
            return i + 1;
        }
    }
    return -1;
}

// TODO Name: does nothing unless lbl_80640368 is 1 or noCheck is set
void fn_8035F24C(Unk8035F028 *list,
                 const char *arg1,
                 const char *arg2,
                 const char *arg3,
                 s32 arg4,
                 BOOL noCheck,
                 Unk8035F028Callback callback,
                 void *param) {
    if (!noCheck && lbl_80640368 != 1) {
        return;
    }
    list->_000 = UNK_8035F028_CLOSED;
    list->_004 = fn_80335DB8(sizeof(Unk8035D660 *), 100, NULL);
    list->_7D8 = NULL;
    fn_8035D45C(list);
    strcpy(list->_00C, arg1);
    strcpy(list->_030, arg2);
    strcpy(list->_054, arg3);
    list->_488 = callback;
    list->_48C = NULL;
    list->_494 = param;
    list->_6A4 = 0;
    list->_6B4 = -1;
    list->_07C = NULL;
    list->_080 = 0;
    list->_008 = NULL;
    list->_484 = -1;
    list->_480 = 0;
    list->_6A8 = 0;
    list->_6BC = arg4;
    strcpy(list->_498._000, "");
    strcpy(list->_59C._000, "");
    list->_6B0 = "";
    list->_7D4 = NULL;
    list->_7D0 = UNK_8035F028_NUMBER_FIRST;
    srand(fn_80338FD8());
    fn_80338FD0();
}

// TODO Name: connects to the server that gives the list; the name of the game gives the number in its host
Unk8035F028Result fn_8035F364(Unk8035F028 *list) {
    SOSockAddrIn address;
    char host[128];
    s32 number = hashText(list->_00C) % 20;
    if (lbl_80640450 != NULL) {
        strcpy(host, lbl_80640450);
    } else {
        sprintf(host, "%s.ms%d.gs.nintendowifi.net", list->_00C, number);
    }
    address.family = SO_PF_INET;
    address.port = SOHtoNs(28910);
    address.addr.addr = fn_80337F70(host);
    if (address.addr.addr == 0xFFFFFFFF) {
        SOHostEnt *hostEntry = fn_803380D8(host);
        if (hostEntry == NULL) {
            return UNK_8035F028_NO_HOST;
        }
        memcpy(&address.addr, hostEntry->addrList[0], sizeof(address.addr));
    }
    if (list->_6B4 == -1) {
        list->_6B4 = fn_80337BC4(SO_PF_INET, SO_SOCK_STREAM, SO_IPPROTO_TCP);
        if (list->_6B4 == -1) {
            return UNK_8035F028_NO_SOCKET;
        }
    }
    if (fn_80337CDC(list->_6B4, &address, sizeof(address)) != 0) {
        fn_80337BFC(list->_6B4);
        list->_6B4 = -1;
        return UNK_8035F028_CONNECTION_FAILED;
    }
    return UNK_8035F028_SUCCESS;
}

// TODO Name: reads what fn_8036190C or fn_803608C0 found: a server and its keys; returns the length of what was read
s32 fn_803605F0(Unk8035F028 *list, Unk8035D660 *server, const char *data, s32 length, BOOL indexed) {
    u32 address;
    u16 value;
    u16 port;
    s32 start = length;
    u8 flags = data[0];

    fn_8035E044(server, flags);
    data += 5;
    length -= 5;
    if (flags & UNK_803605F0_PORT) {
        data += 2;
        length -= 2;
    }
    if (flags & UNK_803605F0_PRIVATE_ADDRESS) {
        memcpy(&address, data, sizeof(address));
        data += 4;
        length -= 4;
    } else {
        address = 0;
    }
    if (flags & UNK_803605F0_PRIVATE_PORT) {
        memcpy(&port, data, sizeof(port));
        data += 2;
        length -= 2;
    } else {
        port = list->_6AC;
    }
    fn_8035E04C(server, address, port);
    if (flags & UNK_803605F0_ADDRESS_10) {
        memcpy(&address, data, sizeof(address));
        data += 4;
        length -= 4;
        fn_8035E058(server, address);
    }
    if (flags & UNK_803605F0_SOME_KEYS) {
        s32 count = fn_80335EE8(list->_008);
        for (s32 i = 0; i < count; i++) {
            const Unk8035F028Key *key = (const Unk8035F028Key *)fn_80335EF0(list->_008, i);
            switch (key->_4) {
                case 1:
                    fn_8035D594(server, key->_0, (u8)data[0]);
                    data++;
                    length--;
                    break;
                case 2:
                    memcpy(&value, data, sizeof(value));
                    fn_8035D594(server, key->_0, SONtoHs(value));
                    data += 2;
                    length -= 2;
                    break;
                case 0: {
                    s32 index;
                    if (indexed) {
                        index = (u8)data[0];
                        data++;
                        length--;
                    } else {
                        index = 0xFF;
                    }
                    if (index == 0xFF) {
                        fn_8035D538(server, key->_0, data);
                        s32 size = strlen(data) + 1;
                        data += size;
                        length -= size;
                    } else {
                        fn_8035D538(server, key->_0, list->_084[index]);
                    }
                    break;
                }
            }
        }
        fn_8035E060(server, fn_8035E068(server) | UNK_8035D660_SOME_KEYS);
    }
    if (flags & UNK_803605F0_ALL_KEYS) {
        while (data[0] != '\0' && length > 0) {
            const char *name = data;
            s32 size = strlen(data) + 1;
            data += size;
            length -= size;
            fn_8035D538(server, name, data);
            size = strlen(data) + 1;
            data += size;
            length -= size;
        }
        length--;
        fn_8035E060(server, fn_8035E068(server) | UNK_8035D660_ALL_KEYS);
    }
    u8 state = fn_8035E068(server);
    if (!(flags & (UNK_803605F0_SOME_KEYS | UNK_803605F0_ALL_KEYS)) && (state & UNK_8035D660_KEYS)) {
        fn_8035E060(server, state & ~UNK_8035D660_KEYS);
    }
    return start - length;
}

// Reads the public address and port of a server. Leaves them as they are if data is missing.
static inline void readAddress(Unk8035F028 *list, const char *data, s32 length, u32 *address, u16 *port) {
    if (length < 5) {
        return;
    }
    u8 flags = data[0];
    memcpy(address, data + 1, sizeof(*address));
    if (flags & UNK_803605F0_PORT) {
        if (length - 5 < 2) {
            return;
        }
        memcpy(port, data + 5, sizeof(*port));
    } else {
        *port = list->_6AC;
    }
}

// Adds a server to the list.
static inline void addServer(Unk8035F028 *list, Unk8035D660 *server) {
    fn_80335F20(list->_004, &server);
    list->_488(list, UNK_8035F028_ADDED, server, list->_494);
}

// TODO Name: reads a server of the list; returns the length of what was read, 0 if data is missing, -1 at the end of
// the list and -2 without memory
s32 fn_803608C0(Unk8035F028 *list, const char *data, s32 length) {
    u32 address;
    u16 port;

    if (length < 1) {
        return 0;
    }
    u8 flags = data[0];
    s32 size = 5;
    if (flags & UNK_803605F0_PRIVATE_ADDRESS) {
        size += 4;
    }
    if (flags & UNK_803605F0_ADDRESS_10) {
        size += 4;
    }
    if (flags & UNK_803605F0_PORT) {
        size += 2;
    }
    if (flags & UNK_803605F0_PRIVATE_PORT) {
        size += 2;
    }
    if (length < size) {
        return 0;
    }
    if ((flags & UNK_803605F0_SOME_KEYS) && !fn_803604B8(list, data + size, length - size)) {
        return 0;
    }
    if ((flags & UNK_803605F0_ALL_KEYS) && !fn_803603E0(data + size, length - size)) {
        return 0;
    }
    if (memcmp(data + 1, "\xFF\xFF\xFF\xFF", 4) == 0) {
        return -1;
    }
    readAddress(list, data, length, &address, &port);
    Unk8035D660 *server = fn_8035DF7C(list, address, port);
    if (fn_8035E070(server)) {
        return -2;
    }
    s32 read = fn_803605F0(list, server, data, length, TRUE);
    addServer(list, server);
    return read;
}

// Index of the server that has an address and a port, both in network order; -1 if there is none.
static inline s32 findServer(Unk8035F028 *list, u32 address, u16 port) {
    Unk8035D660 *server;
    s32 count = fn_80335EE8(list->_004);

    for (s32 i = 0; i < count; i++) {
        server = *(Unk8035D660 **)fn_80335EF0(list->_004, i);
        if (address == fn_8035D824(server) && port == fn_8035D834(server)) {
            return i;
        }
    }
    return -1;
}

// TODO Name: reads a server that was added or that changed
Unk8035F028Result fn_8036190C(Unk8035F028 *list, const char *data, s32 length) {
    u32 address;
    u16 port;
    Unk8035D660 *server;

    if (length < 5) {
        return UNK_8035F028_BAD_DATA;
    }
    readAddress(list, data, length, &address, &port);
    s32 index = findServer(list, address, port);
    if (index == -1) {
        server = fn_8035DF7C(list, address, port);
        if (fn_8035E070(server)) {
            return UNK_8035F028_OUT_OF_MEMORY;
        }
    } else {
        server = *(Unk8035D660 **)fn_80335EF0(list->_004, index);
    }
    if (fn_803605F0(list, server, data, length, FALSE) < 0) {
        return UNK_8035F028_BAD_DATA;
    }
    if (index == -1) {
        addServer(list, server);
    }
    list->_488(list, UNK_8035F028_UPDATED, server, list->_494);
    return UNK_8035F028_SUCCESS;
}

// TODO Name: sends data to a server through the server that gives the list. The address and the port are in network
// order.
Unk8035F028Result fn_803621E4(Unk8035F028 *list, u32 address, u16 port, const void *data, s32 size) {
    char message[9];
    u16 length;

    if (list->_000 == UNK_8035F028_CLOSED) {
        fn_8035F880(list, NULL, NULL, 2, 0);
    }
    if (list->_000 == UNK_8035F028_CLOSED) {
        return UNK_8035F028_CONNECTION_FAILED;
    }
    length = SOHtoNs(size + sizeof(message));
    memcpy(message, &length, sizeof(length));
    message[2] = 2;
    memcpy(message + 3, &address, sizeof(address));
    memcpy(message + 7, &port, sizeof(port));
    Unk8035F028Result result = fn_8035F4F0(list, message, sizeof(message));
    if (result != UNK_8035F028_SUCCESS) {
        return result;
    }
    if (fn_80337E60(list->_6B4, data, size, 0) < 0) {
        return UNK_8035F028_CONNECTION_FAILED;
    }
    return UNK_8035F028_SUCCESS;
}

// TODO Name: sends a number to a server through the server that gives the list
Unk8035F028Result fn_803622E8(Unk8035F028 *list, u32 address, u16 port, u32 cookie) {
    u8 message[10];

    message[0] = 0xFD;
    message[1] = 0xFC;
    message[2] = 0x1E;
    message[3] = 0x66;
    message[4] = 0x6A;
    message[5] = 0xB2;
    cookie = SOHtoNl(cookie);
    memcpy(message + 6, &cookie, sizeof(cookie));
    return fn_803621E4(list, address, port, message, sizeof(message));
}

// TODO Name: UNK_8035F028_LOCAL, adds each server that answers
Unk8035F028Result fn_80362390(Unk8035F028 *list) {
    SOSockAddrIn address;
    s32 addressLength = sizeof(address);
    char data[1500];

    while (fn_8033884C(list->_6B4)) {
        if (fn_80337E04(list->_6B4, data, sizeof(data) - 1, 0, &address, &addressLength) == -1) {
            continue;
        }
        if (findServer(list, address.addr.addr, address.port) == -1) {
            Unk8035D660 *server = fn_8035DF7C(list, address.addr.addr, address.port);
            if (fn_8035E070(server)) {
                return UNK_8035F028_OUT_OF_MEMORY;
            }
            fn_8035E044(server, UNK_803605F0_1 | UNK_803605F0_PORT);
            addServer(list, server);
        }
    }
    if (fn_80338FD8() - list->_6B8 > LOCAL_TIME_LIMIT) {
        fn_80337BFC(list->_6B4);
        list->_6B4 = -1;
        list->_000 = UNK_8035F028_CLOSED;
        list->_488(list, UNK_8035F028_END, lbl_80640448, list->_494);
    }
    return UNK_8035F028_SUCCESS;
}

// TODO Name: reads what came for the list
Unk8035F028Result fn_80362518(Unk8035F028 *list) {
    freeRemovedServers(list);
    switch (list->_000) {
        case UNK_8035F028_OPEN:
        case UNK_8035F028_LIST:  return fn_80361F0C(list);
        case UNK_8035F028_LOCAL: return fn_80362390(list);
        default:                 return UNK_8035F028_SUCCESS;
    }
}
}
