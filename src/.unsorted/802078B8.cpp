#include ".unsorted/802078B8.hpp"

#include "common.hpp"

peContainer::peContainer(Unk802078B8Owner *owner, u32 entrySize, u32 count) {
    mOwner = owner;
    _04 = 0;
    mBuffer = NULL;
    mFree = NULL;
    mUsed = NULL;
    mUsedCount = 0;
    mMaxCount = count;
    _18 = false;

    u32 size = count * entrySize;
    bool own = (owner->_FC->mFlags & 0x40) != 0;
    if (own) {
        size += count * sizeof(Unk802078B8AC);
    }
    mBuffer = GSmem::allocFromHeapAndClear(gUnkHeap2, size);
    if (!mBuffer) {
        return;
    }

    Unk802078B8Entry *entry;
    u8 *next = (u8 *)mBuffer;
    mFree = (Unk802078B8Entry *)next;
    Unk802078B8Entry *prev = NULL;
    for (u32 i = 0; i < count; i++) {
        entry = (Unk802078B8Entry *)next;
        next += entrySize;
        if (own) {
            entry->_20 = (Unk802078B8AC *)next;
            next += sizeof(Unk802078B8AC);
        } else {
            entry->_20 = &owner->_AC;
        }
        entry->mPrev = prev;
        if (prev) {
            prev->mNext = entry;
        }
        prev = entry;
    }
}

peContainer::~peContainer() {
    if (mBuffer) {
        GSmem::freeToHeap(gUnkHeap2, mBuffer);
        mBuffer = NULL;
    }
}

// TODO Turns the container on.
void peContainer::fn_80207A30() {
    _18 = true;
}

// TODO Turns the container off and frees all entries.
void peContainer::fn_80207A3C() {
    if (_18) {
        _18 = false;
        fn_80207B8C();
    }
}

// TODO Takes a free entry and puts it at the start of the used ones. Returns NULL if there is none.
Unk802078B8Entry *peContainer::fn_80207A58() {
    Unk802078B8Entry *entry = mFree;
    if (!entry) {
        return NULL;
    }
    mFree = entry->mNext;
    Unk802078B8Entry *used = mUsed;
    entry->mNext = used;
    if (used) {
        used->mPrev = entry;
    }
    entry->mPrev = NULL;
    mUsed = entry;
    mUsedCount++;
    return entry;
}

// TODO Takes up to count free entries. Returns how many it took.
u16 peContainer::fn_80207AA8(u32 count) {
    Unk802078B8Entry *next;
    Unk802078B8Entry *first = mFree;
    if (!first) {
        return 0;
    }
    Unk802078B8Entry *last = first;
    u16 taken = 1;
    while ((next = last->mNext) != NULL && taken < count) {
        last = next;
        taken++;
    }
    if (next) {
        next->mPrev = NULL;
    }
    mFree = last->mNext;
    Unk802078B8Entry *used = mUsed;
    last->mNext = used;
    if (used) {
        used->mPrev = last;
    }
    first->mPrev = NULL;
    mUsed = first;
    mUsedCount += taken;
    return taken;
}

// TODO Frees an entry.
void peContainer::fn_80207B34(Unk802078B8Entry *entry) {
    Unk802078B8Entry *next = entry->mNext;
    Unk802078B8Entry *prev = entry->mPrev;
    if (next) {
        next->mPrev = prev;
    }
    if (prev) {
        prev->mNext = next;
    } else {
        mUsed = next;
    }
    entry->mPrev = NULL;
    Unk802078B8Entry *free = mFree;
    entry->mNext = free;
    if (free) {
        free->mPrev = entry;
    }
    mFree = entry;
    mUsedCount--;
}

// TODO Frees all entries.
void peContainer::fn_80207B8C() {
    Unk802078B8Entry *last = mUsed;
    if (!last) {
        return;
    }
    while (last->mNext) {
        last = last->mNext;
    }
    Unk802078B8Entry *free = mFree;
    last->mNext = free;
    if (free) {
        free->mPrev = last;
    }
    mFree = mUsed;
    mUsed = NULL;
    mUsedCount = 0;
}

// TODO Moves a used entry in front of another one.
void peContainer::fn_80207BDC(Unk802078B8Entry *entry, Unk802078B8Entry *position) {
    Unk802078B8Entry *next = entry->mNext;
    Unk802078B8Entry *prev = entry->mPrev;
    if (next) {
        next->mPrev = prev;
    }
    if (prev) {
        prev->mNext = next;
    } else {
        mUsed = next;
    }
    prev = position->mPrev;
    position->mPrev = entry;
    entry->mNext = position;
    entry->mPrev = prev;
    if (prev) {
        prev->mNext = entry;
    } else {
        mUsed = entry;
    }
}
