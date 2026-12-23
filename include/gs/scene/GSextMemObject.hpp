#pragma once

#include "gs/GSmem.hpp"

// Name known from RTTI. Like GShierMemObject, but on another heap.
class GSextMemObject {
public:
    inline void *operator new(u32 size) {
        if (!GSmem::isInitialized()) {
            return NULL;
        }
        return GSmem::allocFromHeap(gUnkHeap2, size);
    }

    inline void operator delete(void *ptr) {
        GSmem::freeToHeap(gUnkHeap2, ptr);
    }
};
