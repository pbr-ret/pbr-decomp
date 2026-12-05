#include "gs/GSrender.hpp"
#include "gs/render/GSmodelViewStack.hpp"

#include "gs/GSmem.hpp"

#include "common.hpp"

GSmodelViewStack::GSmodelViewStack(u32 stackSize) {
    mList = (GSmodelView *)GSmem::allocAndClear(stackSize * sizeof(*mList));
    mHead = mList;
    mTail = mList + (stackSize - 1);
    MTXIdentity(mHead->mPosMtx);
    mHead->mFlags |= (1 << 2) | GS_MODELVIEW_NRM_MTX_DIRTY | (1 << 0);
}

GSmodelViewStack::~GSmodelViewStack() {
    if (mList) {
        GSmem::free(mList);
    }
}

void GSmodelViewStack::loadMatrix(GSmtx *mtx) {
    mHead++;

    if (!mtx) {
        mHead->mPosMtx = (mHead - 1)->mPosMtx;
        if (((mHead - 1)->mFlags & (1 << 3))) {
            mHead->mFlags |= (1 << 3);
        } else {
            mHead->mFlags &= ~(1 << 3);
        }
    } else {
        mHead->mPosMtx = *mtx;
        mHead->mFlags &= ~(1 << 3);
    }

    mHead->mFlags |= (1 << 2) | GS_MODELVIEW_NRM_MTX_DIRTY | (1 << 0);
}

void GSmodelViewStack::pushMatrix(GSmtx *mtx) {
    mHead++;

    if (!mtx) {
        mHead->mPosMtx = (mHead - 1)->mPosMtx;
        if (((mHead - 1)->mFlags & (1 << 3))) {
            mHead->mFlags |= (1 << 3);
        } else {
            mHead->mFlags &= ~(1 << 3);
        }
    } else {
        mHead->mPosMtx = (mHead - 1)->mPosMtx * *mtx;
        mHead->mFlags &= ~(1 << 3);
    }

    mHead->mFlags |= (1 << 2) | GS_MODELVIEW_NRM_MTX_DIRTY | (1 << 0);
}
