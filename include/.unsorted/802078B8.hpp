#pragma once

#include "gs/scene/GSextMemObject.hpp"

#include <revolution/types.h>

// TODO Name
// size: unknown
struct Unk802078B8FC {
    /* 0x00 */ u32 mFlags; // 0x40: each entry of the container has its own Unk802078B8AC
};

// TODO Name; the part of an owner that its entries share, or that each entry has for itself
// size: 0x28
struct Unk802078B8AC {
    /* 0x00 */ u8 _unk00[0x28];
};

// TODO Name; the owner of a container
// size: unknown
struct Unk802078B8Owner {
    /* 0x00 */ u8 _unk00[0xAC];
    /* 0xAC */ Unk802078B8AC _AC;
    /* 0xD4 */ u8 _unkD4[0x28];
    /* 0xFC */ Unk802078B8FC *_FC;
};

// TODO Name; an entry of a container. The kinds of containers add their own data after it.
// size: unknown
struct Unk802078B8Entry {
    /* 0x00 */ u8 _unk00[0x20];
    /* 0x20 */ Unk802078B8AC *_20;
    /* 0x24 */ u8 _unk24[0x4];
    /* 0x28 */ Unk802078B8Entry *mNext;
    /* 0x2C */ Unk802078B8Entry *mPrev;
};

// A pool of entries, with a list of the free ones and one of those in use. The name is from its RTTI.
// size: 0x20
class peContainer : public GSextMemObject {
public:
    /* 0x00 */ Unk802078B8Owner *mOwner;
    /* 0x04 */ u32 _04;
    /* 0x08 */ void *mBuffer;
    /* 0x0C */ Unk802078B8Entry *mFree;
    /* 0x10 */ Unk802078B8Entry *mUsed;
    /* 0x14 */ u16 mUsedCount;
    /* 0x16 */ u16 mMaxCount;
    /* 0x18 */ u8 _18; // whether it is active

    peContainer(Unk802078B8Owner *owner, u32 entrySize, u32 count);

    // vtable pointer: 0x1C
    // TODO Names
    /* 0x08 */ virtual ~peContainer();
    /* 0x0C */ virtual void fn_80207A30();
    /* 0x10 */ virtual void _unkVirtual_1() = 0;
    /* 0x14 */ virtual void _unkVirtual_2() = 0;
    /* 0x18 */ virtual void _unkVirtual_3() = 0;
    /* 0x1C */ virtual void fn_80207A3C();

    Unk802078B8Entry *fn_80207A58();
    u16 fn_80207AA8(u32 count);
    void fn_80207B34(Unk802078B8Entry *entry);
    void fn_80207B8C();
    void fn_80207BDC(Unk802078B8Entry *entry, Unk802078B8Entry *position);
};
