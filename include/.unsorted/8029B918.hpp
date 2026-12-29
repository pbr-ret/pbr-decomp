#pragma once

#include <revolution/thp.h>
#include <revolution/types.h>

#define CX_LZ_WINDOW_SIZE 4096
#define CX_LZ_BYTE_VALUES 256
#define CX_LZ_MIN_LENGTH 3
#define CX_LZ_MAX_LENGTH 18
#define CX_LZ_MIN_DISTANCE 2

// The last bytes of the source that CXCompressLZ has read, which it can refer to. The positions of each byte value form
// a list, from the oldest to the newest.
// size: 0x10
typedef struct {
    /* 0x00 */ u16 start; // position of the oldest byte
    /* 0x02 */ u16 length;
    /* 0x04 */ s16 *next;  // for each position, the next one with the same byte value, or -1
    /* 0x08 */ s16 *first; // for each byte value, its oldest position, or -1
    /* 0x0C */ s16 *last;  // for each byte value, its newest position, or -1
} CXLZWindow;

// The library is C code.
extern "C" {
void __THPInverseDCTY8(THPCoeff *in, u32 xPos);

// Static in the library. KPADRead, which registers it, is not written here.
void KPADiSamplingCallback(s32 chan);

u8 SearchLZ(const CXLZWindow *window, const u8 *src, u32 remaining, u16 *distance);
void SlideByte(CXLZWindow *window, const u8 *src);
}
