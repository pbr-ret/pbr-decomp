// From doldecomp/ogws (CC0), include/macros.h
#ifndef RVL_SDK_PRIVATE_MACROS_H
#define RVL_SDK_PRIVATE_MACROS_H
#include <revolution/types.h>

#define FOURCC(c0, c1, c2, c3) (u32)((c0 & 0xFF) << 24 | (c1 & 0xFF) << 16 | (c2 & 0xFF) << 8 | (c3 & 0xFF))

#define ROUND_UP(x, align) (((x) + (align) - 1) & (-(align)))

#endif
