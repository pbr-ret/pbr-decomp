#pragma once

#include "gs/GSlinkedList.hpp"

#include <revolution.h>

struct GSvec;
class GSnull;
class GSobject;
class GSvolume;

// TODO Name; one end of a volume's bounds, kept in a sorted list per axis
// size: 0x20
struct Unk801FA87C {
    /* 0x00 */ GSvolume *_0;
    // The bound's coordinates
    /* 0x04 */ const f32 *_4;
    /* 0x08 */ Unk801FA87C *_8[3];
    /* 0x14 */ Unk801FA87C *_14[3];
};

// TODO Name; a registered volume
// size: 0x44
struct Unk801FA4A0 {
    /* 0x00 */ GSvolume *_0;
    /* 0x04 */ Unk801FA87C _4;
    /* 0x24 */ Unk801FA87C _24;
};

// TODO Name; a pair of volume slots whose bounds may overlap
// size: 0xC
struct Unk801FA6BC {
    /* 0x0 */ u16 _0;
    /* 0x2 */ u16 _2;
    /* 0x4 */ Unk801FA6BC *_4;
    /* 0x8 */ u8 _8;
    // Bit n: the bounds overlap on axis n
    /* 0x9 */ u8 _9;
};

// size: 0x2C
class _UnkClass801FA38C {
private:
    /* 0x00 */ GSsinglyLinkedList _0;
    /* 0x04 */ BOOL (*_4)(GSnull *node, GSvolume *volume);
    /* 0x08 */ BOOL (*_8)(
        GSnull *parent, GSnull *node, GSvolume *volume, GSvec *hitNormal, GSvec *hitPos, f32 hitRatio);
    /* 0x0C */ void (*_c)(void *arg, GSvolume *volume, GSvec *hitNormal, GSvec *hitPos, f32 hitRatio);
    /* 0x10 */ Unk801FA4A0 *_10;
    /* 0x14 */ u16 _14;
    /* 0x18 */ Unk801FA6BC *_18;
    /* 0x1C */ Unk801FA6BC *_1c;
    /* 0x20 */ Unk801FA87C *_20[3];

    static _UnkClass801FA38C *sInstance;

    GSvolume *fn_801FA46C(u16 index);
    Unk801FA6BC *fn_801FA6BC(GSvolume *a, GSvolume *b);
    void fn_801FA750(GSvolume *a, GSvolume *b, s32 axis);
    void fn_801FA7C4();
    void fn_801FA7F8();
    void fn_801FA87C(Unk801FA87C *bound);
    void fn_801FA8E4(Unk801FA87C *bound);
    void fn_801FA960(Unk801FA87C *&a, Unk801FA87C *&b, s32 axis);
    void fn_801FA9F8();
    void fn_801FAB0C();
    void fn_801FABB8(GSobject *object, GSvolume *volume);
    void fn_801FACE0(GSobject *object, GSvolume *volume);
    void fn_801FAEB8(Unk801FA6BC *pair);
    void fn_801FAFE0(f32 deltaTime);

public:
    _UnkClass801FA38C(u16 capacity);

    // TODO Name; adds the node to the instance's list
    static void fn_801FA4A0(GSvolume *node);
    // TODO Name; removes the node from the instance's list
    static void fn_801FA5DC(GSvolume *node);
    // TODO Name; whether any volume lies between pos and eye
    static BOOL fn_801FB068(const GSvec *pos, const GSvec *eye);
    // TODO Name; for each point, whether a volume lies between eye and it.
    // Returns whether any does
    static BOOL fn_801FB11C(u8 *results, const GSvec *eye, const GSvec *points, u16 count);
    static BOOL fn_801FB290(
        const GSvec *start, const GSvec *end, GSvec *hitNormal, GSvec *hitPos, f32 *hitRatio, void *arg, bool nearest);

    static void update(f32 deltaTime) {
        if (sInstance) {
            sInstance->fn_801FAFE0(deltaTime);
        }
    }

    static _UnkClass801FA38C *getInstance() {
        return sInstance;
    }
};
