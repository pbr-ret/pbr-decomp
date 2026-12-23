#include ".unsorted/8025E348.hpp"

#include "gs/GSmem.hpp"

#include "common.hpp"

/* lbl_8063F9B0 */ extern MEMHeapHandle lbl_8063F9B0;

// TODO Name: fn_8025DF80 passes the heap given by 80162B70
void fn_8025E40C(MEMHeapHandle heap) {
    lbl_8063F9B0 = heap;
}

// TODO Name: allocates from the heap set by fn_8025E40C
void *fn_8025E474(u32 size) {
    return fn_8025E414(size, 0x20);
}

void fn_8025E4D0(void *block) {
    if (block != NULL) {
        GSmem::freeToHeap(lbl_8063F9B0, block);
    }
}
