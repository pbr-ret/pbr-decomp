#include "gs/scene/801FA38C.hpp"

#include "gs/GSmath.hpp"
#include "gs/GSobject.hpp"
#include "gs/scene/GSvolume.hpp"

#include <cstring>
#include <revolution.h>

#include "common.hpp"

extern GSvec lbl_8049362C;

/* 0x8063F400 */ _UnkClass801FA38C *_UnkClass801FA38C::sInstance;

// Index of the pair (lo, hi), lo < hi, in a table of the pairs of count slots
static inline s32 getPairIndex(s32 lo, s32 hi, s32 count) {
    return hi + (lo * (count - 2) - (lo - 1) * lo / 2) - 1;
}

_UnkClass801FA38C::_UnkClass801FA38C(u16 capacity)
    : _4(NULL),
      _8(NULL),
      _c(NULL),
      _10(NULL),
      _14(capacity),
      _18(NULL),
      _1c(NULL),
      _20() {
    _10 = new Unk801FA4A0[capacity];
    if (_10) {
        memset(_10, 0, capacity * sizeof(Unk801FA4A0));
    }

    s32 n = _14 - 1;
    s32 count = n + ((n * (n - 1)) >> 1);
    _1c = new Unk801FA6BC[count];
    if (_1c) {
        memset(_1c, 0, count * sizeof(Unk801FA6BC));
        fn_801FA7F8();
    }

    memset(_20, 0, sizeof(_20));
    sInstance = this;
}

// TODO Name; the volume in the given slot
GSvolume *_UnkClass801FA38C::fn_801FA46C(u16 index) {
    if (index == 0xFFFF) {
        return NULL;
    }
    if (index >= _14) {
        return NULL;
    }
    return _10[index]._0;
}

void _UnkClass801FA38C::fn_801FA4A0(GSvolume *node) {
    sInstance->_0.append(node);

    Unk801FA4A0 *entry = sInstance->_10;
    if (entry && node->_104 == 0xFFFF) {
        for (u16 i = 0; i < sInstance->_14; i++, entry++) {
            if (!entry->_0) {
                memset(entry, 0, sizeof(Unk801FA4A0));
                entry->_0 = node;
                entry->_4._0 = node;
                entry->_4._4 = &node->_108.x;
                entry->_24._0 = node;
                entry->_24._4 = &node->_114.x;
                sInstance->fn_801FA87C(&entry->_24);
                sInstance->fn_801FA87C(&entry->_4);
                node->_104 = i;
                break;
            }
        }
    }
}

void _UnkClass801FA38C::fn_801FA5DC(GSvolume *node) {
    sInstance->_0.remove(node);

    if (sInstance->_10 && node->_104 != 0xFFFF) {
        Unk801FA4A0 *entry = &sInstance->_10[node->_104];
        sInstance->fn_801FA8E4(&entry->_4);
        sInstance->fn_801FA8E4(&entry->_24);
        entry->_0 = NULL;
        node->_104 = 0xFFFF;
    }
}

// TODO Name; the pair of the two volumes' slots
Unk801FA6BC *_UnkClass801FA38C::fn_801FA6BC(GSvolume *a, GSvolume *b) {
    u16 indexB;
    u16 indexA;

    indexA = a->_104;
    indexB = b->_104;
    if (indexA == 0xFFFF || indexB == 0xFFFF) {
        return NULL;
    }

    s32 index;
    if (indexB > indexA) {
        index = getPairIndex(indexA, indexB, _14);
    } else {
        index = getPairIndex(indexB, indexA, _14);
    }
    return &_1c[index];
}

// TODO Name; records that the two volumes' bounds overlap on the axis
void _UnkClass801FA38C::fn_801FA750(GSvolume *a, GSvolume *b, s32 axis) {
    Unk801FA6BC *pair = fn_801FA6BC(a, b);
    if (!pair) {
        return;
    }

    if (!pair->_8) {
        pair->_4 = _18;
        _18 = pair;
        pair->_8 = TRUE;
    }
    pair->_9 |= 1 << axis;
}

// TODO Name; clears the list of overlapping pairs
void _UnkClass801FA38C::fn_801FA7C4() {
    Unk801FA6BC *pair = _18;
    while (pair) {
        Unk801FA6BC *next = pair->_4;
        pair->_8 = FALSE;
        pair->_4 = NULL;
        pair->_9 = 0;
        pair = next;
    }
    _18 = NULL;
}

// TODO Name; sets up the pair table
void _UnkClass801FA38C::fn_801FA7F8() {
    for (s32 i = 0; i < _14 - 1; i++) {
        s32 index = i * (_14 - 1) - (i - 1) * i / 2;
        for (s32 j = i + 1; j < _14; j++, index++) {
            Unk801FA6BC *pair = &_1c[index];
            pair->_0 = i;
            pair->_2 = j;
            pair->_8 = FALSE;
            pair->_4 = NULL;
            pair->_9 = 0;
        }
    }
    _18 = NULL;
}

// TODO Name; adds the bound to the front of each axis list
void _UnkClass801FA38C::fn_801FA87C(Unk801FA87C *bound) {
    for (s32 i = 0; i < 3; i++) {
        bound->_14[i] = _20[i];
        if (_20[i]) {
            _20[i]->_8[i] = bound;
        }
        _20[i] = bound;
        bound->_8[i] = NULL;
    }
}

// TODO Name; removes the bound from each axis list
void _UnkClass801FA38C::fn_801FA8E4(Unk801FA87C *bound) {
    for (s32 i = 0; i < 3; i++) {
        Unk801FA87C *prev = bound->_8[i];
        Unk801FA87C *next = bound->_14[i];
        if (prev) {
            prev->_14[i] = next;
        } else {
            _20[i] = next;
        }
        if (next) {
            next->_8[i] = prev;
        }
    }
}

// TODO Name; swaps two neighbouring bounds in the axis list, and the pointers to them
void _UnkClass801FA38C::fn_801FA960(Unk801FA87C *&a, Unk801FA87C *&b, s32 axis) {
    Unk801FA87C *prev = a->_8[axis];
    Unk801FA87C *next = b->_14[axis];

    if (prev) {
        prev->_14[axis] = b;
    } else {
        _20[axis] = b;
    }
    if (next) {
        next->_8[axis] = a;
    }

    a->_8[axis] = b;
    a->_14[axis] = next;
    b->_8[axis] = prev;
    b->_14[axis] = a;

    Unk801FA87C *tmp = a;
    a = b;
    b = tmp;
}

// TODO Name; insertion-sorts each axis list
void _UnkClass801FA38C::fn_801FA9F8() {
    for (s32 i = 0; i < 3; i++) {
        Unk801FA87C *cur = _20[i];
        while (cur) {
            Unk801FA87C *next = cur->_14[i];
            if (!next) {
                break;
            }

            if (cur->_4[i] > next->_4[i]) {
                fn_801FA960(cur, next, i);
                Unk801FA87C *resume = next;
                while (cur) {
                    Unk801FA87C *prev = cur->_8[i];
                    if (!prev || !(prev->_4[i] > cur->_4[i])) {
                        break;
                    }
                    fn_801FA960(prev, cur, i);
                    cur = prev;
                }
                cur = resume;
            } else {
                cur = next;
            }
        }
    }
}

// TODO Name; records each pair whose bounds overlap on some axis
void _UnkClass801FA38C::fn_801FAB0C() {
    Unk801FA4A0 *entry = _10;
    for (u16 i = 0; i < _14; i++, entry++) {
        if (!entry->_0) {
            continue;
        }

        Unk801FA87C *min = &entry->_4;
        Unk801FA87C *max = &entry->_24;
        for (s32 axis = 0; axis < 3; axis++) {
            Unk801FA87C *bound = min;
            while (true) {
                bound = bound->_14[axis];
                if (bound == max) {
                    break;
                }
                fn_801FA750(min->_0, bound->_0, axis);
            }
        }
    }
}

// TODO Name; calls _4 for each of the object's joints inside the volume
void _UnkClass801FA38C::fn_801FABB8(GSobject *object, GSvolume *volume) {
    u16 count = object->getJointCount();
    for (u16 i = 1; i < count; i++) {
        GSnull *joint = object->getJoint(i);
        if (!joint) {
            continue;
        }

        GSvec pos = joint->getTransform()->getTrans();
        if (!GSmath::fn_80220B88(&volume->_120, &pos)) {
            continue;
        }

        if (!_4(joint, volume) || !_4 || (volume->_106 & 3) != 1) {
            return;
        }
    }
}

// TODO Name; calls _8 for each of the object's bones that crosses the volume
void _UnkClass801FA38C::fn_801FACE0(GSobject *object, GSvolume *volume) {
    GSvec hitNormal = lbl_8049362C;
    GSvec hitPos = lbl_8049362C;
    f32 hitRatio = 1.f;

    u16 count = object->getJointCount();
    for (u16 i = 1; i < count; i++) {
        GSnull *joint = object->getJoint(i);
        if (!joint) {
            continue;
        }

        GSvec end = joint->getTransform()->getTrans();

        GSnull *parent = NULL;
        for (GSnull *node = joint->getParent(); node; node = node->getParent()) {
            parent = node->getNodeType() == GS_NODE_JOINT ? node : NULL;
            if (parent) {
                break;
            }
        }
        if (!parent) {
            continue;
        }

        GSvec start = parent->getTransform()->getTrans();
        if (!volume->fn_801E0404(&start, &end, &hitNormal, &hitPos, &hitRatio, true)) {
            continue;
        }

        if (!_8(parent, joint, volume, &hitNormal, &hitPos, hitRatio) || !_8 || (volume->_106 & 2) != 2) {
            return;
        }
    }
}

// TODO Name; handles a pair whose bounds overlap on every axis
void _UnkClass801FA38C::fn_801FAEB8(Unk801FA6BC *pair) {
    GSobject *objectA;
    GSobject *objectB;

    GSvolume *a = fn_801FA46C(pair->_0);
    if (!a || !a->fn_801F3CE0()) {
        return;
    }

    GSvolume *b = fn_801FA46C(pair->_2);
    if (!b || !b->fn_801F3CE0()) {
        return;
    }

    objectA = a->mParentObject;
    objectB = b->mParentObject;
    if (objectA == objectB) {
        return;
    }

    if (_8) {
        if ((b->_106 & 2) == 2) {
            fn_801FACE0(objectA, b);
        }
        if ((a->_106 & 2) == 2) {
            fn_801FACE0(objectB, a);
        }
    }

    if (_4) {
        if ((b->_106 & 3) == 1) {
            fn_801FABB8(objectA, b);
        }
        if ((a->_106 & 3) == 1) {
            fn_801FABB8(objectB, a);
        }
    }
}

void _UnkClass801FA38C::fn_801FAFE0(f32 deltaTime) {
    fn_801FA9F8();

    if (!_8 && !_4) {
        return;
    }

    fn_801FAB0C();
    for (Unk801FA6BC *pair = _18; pair; pair = pair->_4) {
        if (pair->_9 == 7) {
            fn_801FAEB8(pair);
        }
    }
    fn_801FA7C4();
}

BOOL _UnkClass801FA38C::fn_801FB068(const GSvec *pos, const GSvec *eye) {
    GSvolume *volume;
    GSlistNode *node;

    for (node = sInstance->_0.mHead; node; node = node->sll.mNext) {
        volume = (GSvolume *)node->mData;
        if ((volume->_106 & 4) == 4 && volume->fn_801F3CE0()) {
            GSvec hitNormal;
            GSvec hitPos;
            f32 hitRatio;
            if (volume->fn_801E0404(pos, eye, &hitNormal, &hitPos, &hitRatio, false)) {
                return TRUE;
            }
        }
    }
    return FALSE;
}

BOOL _UnkClass801FA38C::fn_801FB11C(u8 *results, const GSvec *eye, const GSvec *points, u16 count) {
    BOOL any = FALSE;
    GSlistNode *node = sInstance->_0.mHead;

    u8 *result = results;
    for (u16 i = 0; i < count; i++) {
        *result++ = FALSE;
    }

    for (; node; node = node->sll.mNext) {
        GSvolume *volume = (GSvolume *)node->mData;
        if ((volume->_106 & 4) == 4 && volume->fn_801F3CE0()) {
            u8 *result = results;
            for (u16 i = 0; i < count; i++, result++) {
                if (!*result) {
                    GSvec hitNormal;
                    GSvec hitPos;
                    f32 hitRatio;
                    *result = volume->fn_801E0404(eye, &points[i], &hitNormal, &hitPos, &hitRatio, false);
                    if (*result) {
                        any = TRUE;
                    }
                }
            }
        }
    }
    return any;
}

// TODO Name; casts a ray against every volume, and passes the hit to _c
BOOL _UnkClass801FA38C::fn_801FB290(
    const GSvec *start, const GSvec *end, GSvec *hitNormal, GSvec *hitPos, f32 *hitRatio, void *arg, bool nearest) {
    hitNormal->set(0.f, 0.f, 0.f);
    *hitPos = *end;
    *hitRatio = 1.f;

    GSvolume *volume;
    BOOL hit = FALSE;
    GSlistNode *node;
    GSvolume *hitVolume = NULL;
    for (node = sInstance->_0.mHead; node; node = node->sll.mNext) {
        volume = (GSvolume *)node->mData;
        if ((volume->_106 & 4) == 4 && volume->fn_801F3CE0()) {
            GSvec normal;
            GSvec pos;
            f32 ratio;
            if (volume->fn_801E0404(start, end, &normal, &pos, &ratio, nearest) && *hitRatio > ratio) {
                hitVolume = volume;
                hit = TRUE;
                *hitNormal = normal;
                *hitPos = pos;
                *hitRatio = ratio;
                if (!nearest) {
                    break;
                }
            }
        }
    }

    if (hit && arg && sInstance->_c) {
        sInstance->_c(arg, hitVolume, hitNormal, hitPos, *hitRatio);
    }
    return hit;
}
