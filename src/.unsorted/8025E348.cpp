#include ".unsorted/8025E348.hpp"

#include "gs/GSmem.hpp"

#include <cstdio>
#include <cstring>
#include <revolution/os.h>

#include "common.hpp"

/* 0x8063F9A8 */ static OSTime lbl_8063F9A8;
/* 0x8063F9B0 */ static MEMHeapHandle lbl_8063F9B0;
/* 0x8063F9B4 */ static s32 lbl_8063F9B4; // next buffer of lbl_80502AF8
/* 0x80502AF8 */ static char lbl_80502AF8[16][0x100];

// TODO Name: starts the clock of fn_8025E370
void fn_8025E348() {
    lbl_8063F9A8 = OSGetTime();
}

// TODO Name: returns the tenths of a second since fn_8025E348
u32 fn_8025E370() {
    return OSTicksToMilliseconds(OSGetTime() - lbl_8063F9A8) / 100;
}

// TODO Name: returns the time in seconds
u32 fn_8025E3D4() {
    return OSTicksToSeconds(OSGetTime());
}

// TODO Name: sets the heap of the allocation functions
void fn_8025E40C(MEMHeapHandle heap) {
    lbl_8063F9B0 = heap;
}

// TODO Name: allocates zeroed memory from the heap set by fn_8025E40C
void *fn_8025E414(u32 size, s32 align) {
    void *block = GSmem::allocFromHeapAligned(lbl_8063F9B0, size, static_cast<u16>(align));
    if (block != NULL) {
        memset(block, 0, size);
    }
    return block;
}

// TODO Name: allocates from the heap set by fn_8025E40C
void *fn_8025E474(u32 size) {
    return fn_8025E414(size, 0x20);
}

// TODO Name: allocates memory whose zeroes are flushed from the data cache
void *fn_8025E47C(u32 size) {
    void *block = fn_8025E414(size + 0x20, 0x20);
    if (block != NULL) {
        DCFlushRange(block, size + 0x20);
    }
    return block;
}

// TODO Name: frees a block of the allocation functions
void fn_8025E4D0(void *block) {
    if (block != NULL) {
        GSmem::freeToHeap(lbl_8063F9B0, block);
    }
}

// TODO Name: returns the next of 16 text buffers, which are used in turn
char *fn_8025E4E8() {
    char *buffer = lbl_80502AF8[lbl_8063F9B4];
    if (++lbl_8063F9B4 >= 16) {
        lbl_8063F9B4 = 0;
    }
    return buffer;
}

// TODO Name: returns the name of a result of the MP library
char *fn_8025E518(s32 result) {
    switch (result) {
        case MP_RESULT_OK:                     return "MP_RESULT_OK";
        case MP_RESULT_CLOSED:                 return "MP_RESULT_CLOSED";
        case MP_RESULT_ILLEGAL_PARAMETER:      return "MP_RESULT_ILLEGAL_PARAMETER";
        case MP_RESULT_ALREADY_IN_USE:         return "MP_RESULT_ALREADY_IN_USE";
        case MP_RESULT_NOT_ENOUGH_MEMORY:      return "MP_RESULT_NOT_ENOUGH_MEMORY";
        case MP_RESULT_NOT_ENOUGH_RESOURCE:    return "MP_RESULT_NOT_ENOUGH_RESOURCE";
        case MP_RESULT_NOT_ALLOWED:            return "MP_RESULT_NOT_ALLOWED";
        case MP_RESULT_BUSY:                   return "MP_RESULT_BUSY";
        case MP_RESULT_ILLEGAL_STATE:          return "MP_RESULT_ILLEGAL_STATE";
        case MP_RESULT_FATAL_ERROR:            return "MP_RESULT_FATAL_ERROR";
        case MP_RESULT_WD_CLOSED:              return "MP_RESULT_WD_CLOSED";
        case MP_RESULT_WD_ILLEGAL_PARAMETER:   return "MP_RESULT_WD_ILLEGAL_PARAMETER";
        case MP_RESULT_WD_UNAVAILABLE_COMMAND: return "MP_RESULT_WD_UNAVAILABLE_COMMAND";
        case MP_RESULT_WL_FAILURE:             return "MP_RESULT_WL_FAILURE";
        case MP_RESULT_WD_INSUFFICIENT_BUFFER: return "MP_RESULT_WD_INSUFFICIENT_BUFFER";
        case MP_RESULT_WD_FAIL_IOBUF:          return "MP_RESULT_WD_FAIL_IOBUF";
        case MP_RESULT_WD_ALREADY_IN_USE:      return "MP_RESULT_WD_ALREADY_IN_USE";
    }
    char *buffer = fn_8025E4E8();
    sprintf(buffer, "MP_RESULT_unknown_%08x", result);
    return buffer;
}

// TODO Name: returns the text of an error code, from 0x40000000 to 0x4000FFFF, or of a result of the MP library
char *fn_8025E6C0(u32 code) {
    if (code >= 0x40000000 && code <= 0x4000FFFF) {
        switch (code) {
            case 0x40000036: return "Connection reset by peer";
            case 0x4000003D: return "Connection refused";
            case 0x4000003C: return "Operation timed out";
        }
        char *buffer = fn_8025E4E8();
        sprintf(buffer, "WIFI_ERRCODE_unknown_%08x", code);
        return buffer;
    }
    return fn_8025E518(code);
}

// TODO Name: one's complement checksum of the 16-bit words
u16 fn_8025E78C(const void *data, s32 size) {
    const u16 *words = static_cast<const u16 *>(data);
    u16 sum = 0;
    for (s32 i = 0; i < size; i += 2) {
        u16 previous = sum;
        sum += *words++;
        if (previous > sum) {
            sum++;
        }
    }
    return ~sum;
}

// TODO Name: wcsncpy without padding
u16 *fn_8025E7D8(u16 *dst, const u16 *src, s32 count) {
    u16 *start = dst;
    for (s32 i = 0; i < count; i++) {
        if ((*dst++ = *src++) == 0) {
            break;
        }
    }
    return start;
}

// TODO Name: wcsncmp
s32 fn_8025E80C(const u16 *str1, const u16 *str2, s32 count) {
    for (s32 i = 0; i < count; i++) {
        if (*str1 != *str2) {
            return *str1 - *str2;
        }
        if (*str1++ == 0) {
            break;
        }
        str2++;
    }
    return 0;
}

// TODO Nothing refers to it.
/* 0x804257FC */ char lbl_804257FC[] = "0123456789ABCDEF";
