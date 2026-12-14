#pragma once

#include "gs/GSmath.hpp"
#include "gs/GSsceneData.hpp"
#include "gs/scene/GSnull.hpp"

#include <revolution.h>

// NOTE Name known from RTTI
// Size: 0x148
class GSvolume : public GSnull {
    friend class _UnkClass801FA38C;

private:
    /* 0x104 */ u16 _104;
    // TODO Name. Bit 4: the vertices and face normals must be rebuilt (fn_801DFFFC)
    /* 0x106 */ u16 _106;
    // _120 transformed by mTransform, as an axis-aligned box
    /* 0x108 */ GSvec _108;
    /* 0x114 */ GSvec _114;
    /* 0x120 */ GSboundingBox _120;
    // Vertices, skinned from GSvolumeData::_38 when the volume has its own copy
    /* 0x13C */ GSvec *_13c;
    // Face normals, rebuilt from _13c when the volume has its own copy
    /* 0x140 */ GSvec *_140;
    /* 0x144 */ GSvolumeData *_144;

    void fn_801DF2CC();
    void fn_801DF3F8(const GSmtx &mtx0, const GSmtx &mtx1, u16 weight0, u16 weight1, GSvec *dst, const GSvec *src);
    void fn_801DF528();
    void fn_801DF85C();
    void fn_801DF9D4(u16 animId, u32 arg1, f32 arg2);
    bool fn_801E0058(const _UnkVolumeData_1 *face, const GSvec *point);

public:
    GSvolume(GSobject *parentObject, GSnodeData *data);

    // vtable pointer: 0x100
    /* 0x08 */ virtual ~GSvolume();
    /* 0x0C */ virtual void update(f32 deltaTime);

    void fn_801DFFFC();
    bool
    fn_801E0404(const GSvec *start, const GSvec *end, GSvec *hitNormal, GSvec *hitPos, f32 *hitRatio, bool nearest);
};
