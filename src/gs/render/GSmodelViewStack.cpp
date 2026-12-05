#include "gs/GSrender.hpp"
#include "gs/render/GSmodelViewStack.hpp"

#include "gs/GSmem.hpp"

#include "common.hpp"

GSmodelViewStack::GSmodelViewStack(u32 param1) {
    mList = (GSrenderStruct8 *)GSmem::allocAndClear(param1 * sizeof(*mList));
    mHead = mList;
    mTail = mList + (param1 - 1);
    MTXIdentity(mHead->mPosMtx);
    mHead->mFlags |= (1 << 2) | (1 << 1) | (1 << 0);
}

GSmodelViewStack::~GSmodelViewStack() {
    if (mList) {
        GSmem::free(mList);
    }
}

void GSmodelViewStack::fn_802367D4(GSmtx *arg0) {
    mHead++;

    if (!arg0) {
        mHead->mPosMtx = (mHead - 1)->mPosMtx;
        if (((mHead - 1)->mFlags & (1 << 3))) {
            mHead->mFlags |= (1 << 3);
        } else {
            mHead->mFlags &= ~(1 << 3);
        }
    } else {
        mHead->mPosMtx = *arg0;
        mHead->mFlags &= ~(1 << 3);
    }

    mHead->mFlags |= (1 << 2) | (1 << 1) | (1 << 0);
}

void GSmodelViewStack::fn_80236878(GSmtx *arg0) {
    mHead++;

    if (!arg0) {
        mHead->mPosMtx = (mHead - 1)->mPosMtx;
        if (((mHead - 1)->mFlags & (1 << 3))) {
            mHead->mFlags |= (1 << 3);
        } else {
            mHead->mFlags &= ~(1 << 3);
        }
    } else {
        mHead->mPosMtx = (mHead - 1)->mPosMtx * *arg0;
        mHead->mFlags &= ~(1 << 3);
    }

    mHead->mFlags |= (1 << 2) | (1 << 1) | (1 << 0);
}
