#include ".unsorted/8025D3B8.hpp"

#include <revolution/os.h>

#include "common.hpp"

const u32 BLOCK_MAGIC = 0xD185;
const u32 BLOCK_ALIGNMENT = 0x20;

// TODO Name; makes the buffer one free block. fn_8025CF9C passes a buffer of 0x7000 bytes.
void PacketAlloc::fn_8025D3B8(void *buffer, u32 size) {
    Unk8025D404 *block = static_cast<Unk8025D404 *>(buffer);
    _0 = block;
    _4 = static_cast<u8 *>(buffer) + size;
    _8 = 1;
    _C = 0;
    block->mNext = NULL;
    block->_04 = BLOCK_MAGIC;
    block->_08 = size;
    block->_0C = size - sizeof(Unk8025D404);
    block->_10 = FALSE;
    block->mPrev = NULL;
    block->_1A = 0;
    block->_1C = 0;
}

// TODO Name; allocates from the smallest free block that fits, or returns NULL
void *PacketAlloc::fn_8025D404(u32 size, u16 tag) {
    u32 dataSize = size;
    size = (size + BLOCK_ALIGNMENT - 1) & ~(BLOCK_ALIGNMENT - 1);
    Unk8025D404 *best = NULL;
    Unk8025D404 *block = _0;
    for (s32 i = 0; i < _8; i++) {
        if (!block->_10 && block->_08 - sizeof(Unk8025D404) >= size) {
            if (best == NULL) {
                best = block;
            } else if (best->_08 > block->_08) {
                best = block;
            }
        }
        block = block->mNext;
    }
    if (best != NULL) {
        u32 blockSize = best->_08;
        if (blockSize >= size + 3 * sizeof(Unk8025D404)) {
            best->_04 = BLOCK_MAGIC;
            best->_08 = size + sizeof(Unk8025D404);
            best->_0C = dataSize;
            best->_10 = TRUE;
            best->mTag = tag;
            best->_1A = 0;
            best->_1C = 0;

            Unk8025D404 *rest = (Unk8025D404 *)((u8 *)best + best->_08);
            rest->mPrev = best;
            rest->mNext = best->mNext;
            best->mNext = rest;
            rest->_04 = BLOCK_MAGIC;
            rest->_08 = blockSize - best->_08;
            rest->_0C = rest->_08 - sizeof(Unk8025D404);
            rest->_10 = FALSE;
            rest->mTag = 0;
            rest->_1A = 0;
            rest->_1C = 0;
            if (rest->mNext != NULL) {
                rest->mNext->mPrev = rest;
            }
            _8++;
            _C++;
        } else {
            best->_04 = BLOCK_MAGIC;
            best->_0C = dataSize;
            best->_10 = TRUE;
            best->mTag = tag;
            best->_1A = 0;
            best->_1C = 0;
            _C++;
        }
        return best + 1;
    }
    return NULL;
}

u32 PacketAlloc::AllocSize(void *ptr) {
    if (ptr == NULL) {
        return 0;
    }
    if ((u32)ptr % BLOCK_ALIGNMENT != 0) {
        OSReport("PacketAlloc::AllocSize: ptr(%p) is not aligned %d\n", ptr, BLOCK_ALIGNMENT);
    }
    return (static_cast<Unk8025D404 *>(ptr) - 1)->_0C;
}

u16 PacketAlloc::Tag(void *ptr) {
    if (ptr == NULL) {
        return 0;
    }
    if ((u32)ptr % BLOCK_ALIGNMENT != 0) {
        OSReport("PacketAlloc::Tag: ptr(%p) is not aligned %d\n", ptr, BLOCK_ALIGNMENT);
    }
    return (static_cast<Unk8025D404 *>(ptr) - 1)->mTag;
}

void PacketAlloc::Free(void *ptr) {
    if (ptr == NULL) {
        return;
    }
    if ((u32)ptr % BLOCK_ALIGNMENT != 0) {
        OSReport("PacketAlloc::Free: ptr(%p) is not aligned %d\n", ptr, BLOCK_ALIGNMENT);
    }
    if (_C == 0) {
        OSReport("PacketAlloc::Free: number of allocated is 0\n");
    }
    Unk8025D404 *block = static_cast<Unk8025D404 *>(ptr) - 1;
    if (!block->_10) {
        OSReport("PacketAlloc::Free: block was already free\n");
    }
    block->_10 = FALSE;
    _C--;

    Unk8025D404 *next = block->mNext;
    if (next != NULL && !next->_10) {
        block->_08 += next->_08;
        block->_0C = block->_08 - sizeof(Unk8025D404);
        block->_10 = FALSE;
        block->_1A = 0;
        block->_1C = 0;
        block->mNext = next->mNext;
        if (block->mNext != NULL) {
            block->mNext->mPrev = block;
        }
        if (_8 == 0) {
            OSReport("PacketAlloc::Free: number of nblocks is 0\n");
        }
        _8--;
    }

    Unk8025D404 *prev = block->mPrev;
    if (prev != NULL && !prev->_10) {
        prev->_08 += prev->mNext->_08;
        prev->_0C = prev->_08 - sizeof(Unk8025D404);
        prev->_10 = FALSE;
        prev->_1A = 0;
        prev->_1C = 0;
        prev->mNext = prev->mNext->mNext;
        if (prev->mNext != NULL) {
            prev->mNext->mPrev = prev;
        }
        if (_8 == 0) {
            OSReport("PacketAlloc::Free: number of nblocks is 0\n");
        }
        _8--;
    }
}
