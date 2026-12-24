#include ".unsorted/802973F8.hpp"

#include <revolution/mem.h>

extern "C" {

u32 MEMGetSizeForMBlockExpHeap(const void *block) {
    return ((const MEMiExpHeapMBlockHead *)block - 1)->blockSize;
}

u16 MEMGetGroupIDForMBlockExpHeap(const void *block) {
    return ((const MEMiExpHeapMBlockHead *)block - 1)->attribute.fields.groupID;
}

} // extern "C"
