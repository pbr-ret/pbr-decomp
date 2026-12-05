#pragma once

#include "gs/GSmath.hpp"
#include "gs/GSrender.hpp"

#include <revolution.h>

// size: 0x94
struct GSrenderStruct8 {
    /* 0x0 */ u32 mFlags;
    /* 0x4 */ GSmtx mPosMtx;
    /* 0x34 */ GSmtx _34;
    /* 0x64 */ GSmtx mNrmMtx;
};

// size: 0xC
class _UnkClass80236704 {
    // TODO(samm) Make private
public:
    /* 0x0 */ GSrenderStruct8 *mList;
    /* 0x4 */ GSrenderStruct8 *mHead;
    /* 0x8 */ GSrenderStruct8 *mTail;

public:
    _UnkClass80236704(u32 param1);
    ~_UnkClass80236704();

    void fn_802367D4(GSmtx *arg0);
    void fn_80236878(GSmtx *arg0);

    GSrenderStruct8 *get_4() const {
        return mHead;
    }

    void updateNrmMtx() {
        if ((mHead->mFlags & (1 << 1))) {
            mHead->mNrmMtx = mHead->mPosMtx.invXpose();
            mHead->mFlags &= ~(1 << 1);
        }
    }

    void _unkFunc_1() {
        updateNrmMtx();
        GSrender::sInstance->loadMatrix(GS_TEX_MTX_0, &mHead->mNrmMtx, true);
    }
};
