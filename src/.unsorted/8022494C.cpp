#include ".unsorted/8022494C.hpp"

#include <string.h>

#include "common.hpp"

CChank::CChank() {
    mFile = NULL;
}

// TODO Returns the chunk with a tag and an index, or NULL.
const Unk8022494CChunk *CChank::fn_80224964(const char *tag, s32 index) {
    if (!mFile) {
        return NULL;
    }
    s32 count = mCount;
    const Unk8022494CChunk *chunk = (const Unk8022494CChunk *)(mFile + 1);
    for (s32 i = 0; i < count; i++) {
        if (chunk->mIndex == index && memcmp(chunk->mTag, tag, 4) == 0) {
            return chunk;
        }
        chunk = (const Unk8022494CChunk *)((const u8 *)chunk + chunk->mSize);
    }
    return NULL;
}

// TODO Sets the file and counts its chunks. Returns false if a tag is given and the file has another one.
bool CChank::fn_80224A00(const Unk8022494CHeader *file, const char *tag) {
    u32 size;
    const Unk8022494CChunk *chunk;
    const Unk8022494CChunk *end;

    mFile = file;
    if (!file) {
        return true;
    }
    if (tag && memcmp(file->mTag, tag, 4) != 0) {
        return false;
    }
    mCount = 0;
    chunk = (const Unk8022494CChunk *)(mFile + 1);
    end = (const Unk8022494CChunk *)((const u8 *)mFile + file->mSize);
    mEnd = end;
    while (end > chunk) {
        size = chunk->mSize;
        mCount++;
        chunk = (const Unk8022494CChunk *)((const u8 *)chunk + size);
    }
    return true;
}

CChank::~CChank() {}
