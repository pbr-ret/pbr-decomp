#pragma once

#include "gs/GSmath.hpp"
#include "gs/GSrender.hpp"

#include <revolution.h>

#define GS_MODELVIEW_NRM_MTX_DIRTY (1 << 1)

// size: 0x94
struct GSmodelView {
    /* 0x0 */ u32 mFlags;
    /* 0x4 */ GSmtx mPosMtx;
    /* 0x34 */ GSmtx _34;
    /* 0x64 */ GSmtx mNrmMtx;
};

// size: 0xC
class GSmodelViewStack {
    // TODO(samm) Make private
public:
    /* 0x0 */ GSmodelView *mList;
    /* 0x4 */ GSmodelView *mHead;
    /* 0x8 */ GSmodelView *mTail;

public:
    GSmodelViewStack(u32 stackSize);
    ~GSmodelViewStack();

    void loadMatrix(GSmtx *mtx);
    void pushMatrix(GSmtx *mtx);

    GSmodelView *get_4() const {
        return mHead;
    }

    void updateNormalMtx() {
        if ((mHead->mFlags & GS_MODELVIEW_NRM_MTX_DIRTY)) {
            mHead->mNrmMtx = mHead->mPosMtx.invXpose();
            mHead->mFlags &= ~GS_MODELVIEW_NRM_MTX_DIRTY;
        }
    }

    void _unkFunc_1() {
        updateNormalMtx();
        GSrender::sInstance->loadMatrix(GS_TEX_MTX_0, &mHead->mNrmMtx, true);
    }
};
