#include ".unsorted/8031C124.hpp"

#include ".unsorted/802ED204.hpp"
#include ".unsorted/8033F008.hpp"

#include <cctype>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "common.hpp"

#define QUESTION_LENGTH 32

// Start of a message of fn_8034C1C4: lbl_8063E580, type, number of the message and next number that is expected.
#define MESSAGE_TYPE_OFFSET 2
#define MESSAGE_NEXT_NUMBER_OFFSET 5
#define MESSAGE_HEADER_SIZE 7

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
extern Unk80320E98 *lbl_80640310;
extern Unk80322E90 *lbl_80640318;
extern s32 lbl_8064031C;
extern Unk8032708C *lbl_80640328;
extern Unk80330FF4 *lbl_80640330;
extern s32 lbl_80640364;
extern u64 lbl_8060FBF0[3];
extern Unk80349DB8 *lbl_8060FC08[32];
extern Unk803231FC lbl_8060FC88[32];
extern u8 lbl_806104C0[32];
void fn_8035A5CC();
extern u8 lbl_8063E580[2]; // two bytes 0xFE that start the messages
extern s32 lbl_80640370;   // buffer that fn_8034DB4C used last
extern char lbl_80620C60[2][22];
void fn_8035F020(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);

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

        fn_802F5198(&seed);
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
void fn_8031F4AC(Unk8031F4AC *control, void **arg1, const u16 *ingamesn, Unk803331D0 *friendList, s32 friendCount) {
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
void fn_8031F888(void **arg0, Unk8031F888 *arg1) {
    fn_8031CB34(DWC_UPDATE_SV, "Received buddy request from %u\n", arg1->_000);
    if (lbl_80640308->_1C != NULL) {
        fn_8031CB34(DWC_UPDATE_SV, "Begin to search gpInfo.\n");
        fn_8033D13C(arg0, arg1->_000, 0, 0, fn_80320A10, NULL);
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

// TODO Resets _014, the "numHost nn" of fn_8032C540, and calls QR2, except in state 2.
void fn_8032708C() {
    if (lbl_80640328->_015 != 2) {
        lbl_80640328->_014 = 0;
        lbl_80640328->_016 = 0;
        fn_8034E5C0(lbl_80640328->_010);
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

// TODO fn_80323E24 calls it when a connection closes.
BOOL fn_80327F54() {
    return lbl_80640328 == NULL;
}

// TODO QR2 callback that fn_80324B90 sets.
void fn_8032FE1C(void) {}

// TODO QR2 callback that fn_80324B90 sets.
void fn_8032FE20(void) {}

// TODO QR2 callback that fn_80324B90 sets.
s32 fn_8032FF14(void) {
    return 0;
}

// TODO QR2 error callback, from the message it prints.
void fn_8032FF1C(s32 error, const char *message) {
    fn_8031CB34(DWC_ERROR, "QR2 Failed query addition to master server %d\n", error);
    fn_8031CB34(DWC_ERROR, "%s\n", message);
    fn_8032E6C4(error);
}

// TODO QR2 callback; keeps the address and port that it prints.
void fn_8032FF84(u32 address, u16 port) {
    fn_8031CB34(DWC_MATCH_NN, "Got my query IP %08x & port %d.\n", address, port);
    lbl_80640328->_01C = address;
    lbl_80640328->_01A = port;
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

// TODO Gives the latency of a ping to the callback of fn_80330FD4.
void fn_80331168(Unk80349DB8 *connection, s32 latency) {
    if (lbl_80640330->_70C != NULL) {
        lbl_80640330->_70C(latency, fn_80323024(connection));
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

// TODO Returns the "PlayerID" that fn_80320E98 prints.
u32 fn_80332B1C(const Unk803331D0 *arg0) {
    return arg0->_8;
}

// TODO Sets the "PlayerID" of fn_80332B1C; fn_80321554 calls it.
void fn_80332B44(Unk803331D0 *arg0, u32 arg1) {
    arg0->_8 = arg1;
}

// TODO Bits 11 and 12 of a friend entry; the friend list functions test them.
u32 fn_80332B70(const Unk803331D0 *arg0) {
    return arg0->_0 >> 11 & 0x3;
}

// TODO The game tests it after the login, then calls fn_80333584.
s32 fn_80333578(const Unk80333578 *loginIds) {
    return loginIds->_20 & 0x1;
}

// TODO The game calls it when fn_80333578 returns 1; fn_80333588 clears that bit.
void fn_80333584(Unk80333578 *loginIds) {
    fn_80333588(loginIds);
}

// TODO The game compares the result with 2.
s32 fn_80335DB4(void) {
    return fn_80334A88();
}

// TODO Returns the length of an array.
s32 fn_80335EE8(const Unk80335EE8 *array) {
    return array->_00;
}

// TODO Returns the last socket error; the callers pass a socket.
s32 fn_80337FA8(s32 arg0) {
    return lbl_80640364;
}

// TODO The GameSpy functions call it, with fn_80338FD4 as its counterpart.
void fn_80338FD0(void) {}

// TODO The GameSpy functions call it, with fn_80338FD0 as its counterpart.
void fn_80338FD4(void) {}

// TODO The functions around 803399C0 call it.
void fn_80339020(void) {}

// TODO fn_80354C14 calls it.
u32 fn_8033CDDC(const Unk8033CDDC *arg0) {
    return arg0->_0;
}

// TODO The http functions call it.
u32 fn_8033CDE4(const Unk8033CDDC *arg0) {
    return arg0->_4;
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
BOOL fn_80348DCC(Unk80349DB8 *connection, s32 arg1) {
    if (connection == NULL) {
        return TRUE;
    }
    if (connection->_28._8 == NULL) {
        return TRUE;
    }

    connection->_24++;
    connection->_08->_1C++;
    connection->_28._8(connection, arg1);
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

// Sends the last message of the buffer at 0x50.
static inline BOOL sendLastMessage(Unk80349DB8 *connection) {
    const Unk8034CE0C *message = (const Unk8034CE0C *)fn_80335EF0(connection->_60, fn_80335EE8(connection->_60) - 1);

    if (!fn_803495A4(connection, connection->_50.mData + message->mStart, message->mLength)) {
        return FALSE;
    }
    connection->_90 = FALSE;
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

// fn_8034B7F0 and fn_8034C1C4 have the same code.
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
s32 fn_8034CFD8(const void *element0, const void *element1) {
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

void fn_803512E4(void) {}

void fn_803512E8(void) {}

void fn_803512EC(void) {}

void fn_803512F0(void) {}

u32 fn_80354240(u8 *p) {
    return *(u32 *)(p + 0x18);
}

void fn_8035A8F0(void) {
    fn_8035A5CC();
}

void fn_8035CCBC(u8 *p, u32 v) {
    *(u32 *)(p + 0x28) = v;
}

// TODO Name: frees the string that an element points to
void fn_8035D454(void *element) {
    fn_80339338(*(char **)element);
}

u32 fn_8035D824(u8 *p) {
    return *(u32 *)(p + 0x0);
}

u16 fn_8035D834(u8 *p) {
    return *(u16 *)(p + 0x4);
}

u32 fn_8035D83C(u8 *p) {
    return (*(u8 *)(p + 0x15) >> 1) & 0x1;
}

u32 fn_8035D874(u8 *p) {
    return *(u32 *)(p + 0x8);
}

void fn_8035D884(u8 *p, u32 v) {
    *(u32 *)(p + 0x24) = v;
}

u32 fn_8035D88C(u8 *p) {
    return *(u32 *)(p + 0x24);
}

void fn_8035E044(u8 *p, u8 v) {
    *(u8 *)(p + 0x15) = v;
}

void fn_8035E04C(u8 *p, u32 x, u16 y) {
    *(u32 *)(p + 0x8) = x;
    *(u16 *)(p + 0xc) = y;
}

void fn_8035E058(u8 *p, u32 v) {
    *(u32 *)(p + 0x10) = v;
}

void fn_8035E060(u8 *p, u8 v) {
    *(u8 *)(p + 0x14) = v;
}

u8 fn_8035E068(u8 *p) {
    return *(u8 *)(p + 0x14);
}

// TODO Returns a server of the list; fn_8032F848 prints its index ("Deleted server [%d]").
Unk8035D660 *fn_8035E8B0(Unk8035E8B0 *arg0, s32 idx) {
    return fn_8035F028(&arg0->_04C, idx);
}

void fn_8035E8B8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    fn_8035F020(a0 + 0x4c, a1, a2, a3, a4, a5, a6, a7);
}

u32 fn_8035E940(u8 *p) {
    return *(u32 *)(p + 0x6f0);
}
}
