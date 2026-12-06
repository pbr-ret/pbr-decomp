#pragma once

#include "gs/GSmath.hpp"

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
    friend class GSrender;

private:
    /* 0x0 */ GSmodelView *mList;
    /* 0x4 */ GSmodelView *mHead;
    /* 0x8 */ GSmodelView *mTail;

public:
    GSmodelViewStack(u32 stackSize);
    ~GSmodelViewStack();

    void load(GSmtx *mtx);
    void push(GSmtx *mtx);

    GSmodelView *top() const {
        return mHead;
    }

    GSmodelView *pop() {
        return mHead--;
    }

    void updateNormalMtx() {
        if ((mHead->mFlags & GS_MODELVIEW_NRM_MTX_DIRTY)) {
            mHead->mNrmMtx = mHead->mPosMtx.invXpose();
            mHead->mFlags &= ~GS_MODELVIEW_NRM_MTX_DIRTY;
        }
    }

    void _unkFunc_1();

    // TODO Name; sets the top matrix to identity
    void _unkFunc_2() {
        MTXIdentity(mHead->mPosMtx);
        mHead->mFlags &= ~(1 << 3);
        mHead->mFlags |= (1 << 2) | GS_MODELVIEW_NRM_MTX_DIRTY | (1 << 0);
    }

    // TODO Name; multiplies the top matrix by mtx
    void _unkFunc_3(const GSmtx &mtx) {
        mHead->mPosMtx *= mtx;

        mHead->mFlags &= ~(1 << 3);
        mHead->mFlags |= (1 << 2) | GS_MODELVIEW_NRM_MTX_DIRTY | (1 << 0);
    }
};

// Included here rather than at the top: GSrender.hpp includes this header at its end
// and needs GSmodelViewStack complete there.
#include "gs/GSrender.hpp"

inline void GSmodelViewStack::_unkFunc_1() {
    updateNormalMtx();
    GSrender::sInstance->loadMatrix(GS_TEX_MTX_0, &mHead->mNrmMtx, true);
}
