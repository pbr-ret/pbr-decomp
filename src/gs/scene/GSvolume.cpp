#include "gs/scene/GSvolume.hpp"

#include ".unsorted/801FA38C.hpp"
#include ".unsorted/8021CAA0.hpp"
#include "gs/GSmath.hpp"
#include "gs/GSobject.hpp"
#include "gs/GSsceneData.hpp"
#include "gs/scene/GSjoint.hpp"

#include <cstring>
#include <revolution.h>

#include "common.hpp"

extern "C" {
f32 PSVECMag(const Vec *v);
}

#define VOLUME_DATA_FLAG_OWN_VERTICES (1 << 1)

GSvolume::GSvolume(GSobject *parentObject, GSnodeData *data)
    : GSnull(parentObject, data),
      _104(0xffff),
      _106((1 << 1) | (1 << 2) | (1 << 4)),
      _13c(NULL),
      _140(NULL),
      _144(static_cast<GSvolumeData *>(data)) {
    _108.set(0.f, 0.f, 0.f);
    _114.set(0.f, 0.f, 0.f);
    _120.mTransform = &mTransform;

    GSvolumeData *volumeData = static_cast<GSvolumeData *>(data);
    if (volumeData->_30 & VOLUME_DATA_FLAG_OWN_VERTICES) {
        if (volumeData->_32) {
            _13c = new GSvec[volumeData->_32];
            memcpy(_13c, volumeData->_38, volumeData->_32 * sizeof(GSvec));
            DCFlushRange(_13c, volumeData->_32 * sizeof(GSvec));
        }
        if (volumeData->_34) {
            _140 = new GSvec[volumeData->_34];
            memcpy(_140, volumeData->_3c, volumeData->_34 * sizeof(GSvec));
            DCFlushRange(_140, volumeData->_34 * sizeof(GSvec));
        }
    } else {
        _13c = volumeData->_38;
        _140 = volumeData->_3c;
    }

    _UnkModelData_1 *boxData = _144->_68;
    _120.mMin = boxData->mBoundingBoxMin;
    _120.mMax = boxData->mBoundingBoxMax;

    _UnkClass801FA38C::fn_801FA4A0(this);
    PPCSync();
}

GSvolume::~GSvolume() {
    _UnkClass801FA38C::fn_801FA5DC(this);

    if (_144) {
        if (_140 && _140 != _144->_3c) {
            delete[] _140;
        }
        if (_13c && _13c != _144->_38) {
            delete[] _13c;
        }
    }
}

// TODO Recomputes _108/_114 from the corners of _120
void GSvolume::fn_801DF2CC() {
    GSvec *corners = GSmath::fn_80220AF0(&_120);

    _108 = corners[0];
    _114 = corners[0];
    for (s32 i = 1; i < 8; i++) {
        f32 x = corners[i].x;
        if (_108.x > x) {
            _108.x = x;
        }
        if (_114.x < x) {
            _114.x = x;
        }

        f32 y = corners[i].y;
        if (_108.y > y) {
            _108.y = y;
        }
        if (_114.y < y) {
            _114.y = y;
        }

        f32 z = corners[i].z;
        if (_108.z > z) {
            _108.z = z;
        }
        if (_114.z < z) {
            _114.z = z;
        }
    }

    _108.x -= 0.000005f;
    _108.y -= 0.000005f;
    _108.z -= 0.000005f;
    _114.x += 0.000005f;
    _114.y += 0.000005f;
    _114.z += 0.000005f;
}

// TODO Blends src transformed by mtx0 and mtx1 into dst with the given weights (1.0 = 0x10000)
void GSvolume::fn_801DF3F8(
    const GSmtx &mtx0, const GSmtx &mtx1, u16 weight0, u16 weight1, GSvec *dst, const GSvec *src) {
    f32 w0 = weight0 / 65536.f;
    f32 w1 = weight1 / 65536.f;
    f32 rest = 1.f - (w0 + w1);

    *dst *= rest;
    GSvec v = mtx0 * *src;
    *dst += v * w0;
    v = mtx1 * *src;
    *dst += v * w1;
}

// TODO Blends src transformed by mtx into dst with the given weight (1.0 = 0x10000)
static inline void blendVec(const GSmtx &mtx, u16 weight, GSvec *dst, const GSvec *src) {
    f32 w = weight / 65536.f;
    f32 rest = 1.f - w;

    *dst *= rest;
    GSvec v = mtx * *src;
    *dst += v * w;
}

// TODO Skins the vertices into _13c with the joints of mParentObject
void GSvolume::fn_801DF528() {
    u16 count;
    u16 vtxCount;

    GSvec *dst = _13c;
    GSvec *src = _144->_38;
    if (dst == src) {
        return;
    }

    setGQR3(OS_GQR_TYPE_U16, 16);

    Unk801E24F8 *weights = &_144->_48;
    count = weights->mSingleCount;
    if (count) {
        Unk801E24F8Single *single = weights->mSingles;
        while (count--) {
            vtxCount = single->mVertexCount;
            GSjoint *joint = static_cast<GSjoint *>(mParentObject->getNode(single->mJoint));
            fn_8021CAA0(joint->_13c, src, dst, vtxCount);
            single++;
            dst += vtxCount;
            src += vtxCount;
        }
    }

    weights = &_144->_48;
    count = weights->mPairCount;
    if (count) {
        Unk801E24F8Pair *pair = weights->mPairs;
        u16 *pairWeights = weights->mPairWeights;
        while (count--) {
            vtxCount = pair->mVertexCount;
            GSjoint *joint0 = static_cast<GSjoint *>(mParentObject->getNode(pair->mJoints[0]));
            GSjoint *joint1 = static_cast<GSjoint *>(mParentObject->getNode(pair->mJoints[1]));
            fn_8021CC54(joint0->_13c, joint1->_13c, pairWeights, src, dst, vtxCount);
            pair++;
            pairWeights += vtxCount;
            dst += vtxCount;
            src += vtxCount;
        }
    }

    setGQR3(OS_GQR_TYPE_U16, 0);

    weights = &_144->_48;
    count = weights->mVertexCount;
    if (count) {
        Unk801E24F8Vertex *vertex = weights->mVertices;
        while (count--) {
            u16 index = vertex->mVertex;
            GSjoint *joint0 = static_cast<GSjoint *>(mParentObject->getNode(vertex->mJoints[0]));
            if (vertex->mWeights[1]) {
                GSjoint *joint1 = static_cast<GSjoint *>(mParentObject->getNode(vertex->mJoints[1]));
                fn_801DF3F8(joint0->_10c,
                            joint1->_10c,
                            vertex->mWeights[0],
                            vertex->mWeights[1],
                            &_13c[index],
                            &_144->_38[index]);
            } else {
                blendVec(joint0->_10c, vertex->mWeights[0], &_13c[index], &_144->_38[index]);
            }
            vertex++;
        }
    }
}

// TODO Rebuilds the face normals _140 from the vertices _13c
void GSvolume::fn_801DF85C() {
    if (_140 == _144->_3c) {
        return;
    }

    u16 count = _144->_34;
    _UnkVolumeData_1 *face = _144->_40;
    for (u16 i = 0; i < count; i++, face++) {
        GSvec *normal = &_140[face->_0];
        GSvec *v0 = &_13c[face->_4[0]];
        GSvec *v1 = &_13c[face->_4[1]];
        GSvec *v2 = &_13c[face->_4[2]];

        GSvec edge0 = *v1 - *v0;
        GSvec edge1 = *v2 - *v0;
        *normal = edge0.cross(&edge1);

        f32 mag = PSVECMag(normal);
        if (mag > EPSILON) {
            *normal *= 1.f / ensure_nonzero(mag);
        }
    }
}

// TODO Samples the bounding box animation animId at progress into _120, or expands _120 by it
void GSvolume::fn_801DF9D4(u16 animId, u32 arg1, f32 arg2) {
    _UnkModelData_1 *boxData = _144->_68;
    if (!boxData->_18) {
        return;
    }

    s32 index = animId;
    if (index >= boxData->_18) {
        index = 0;
    }

    Unk801E294C *anim = &boxData->_1c[index];
    if (!anim->_0) {
        return;
    }

    s32 frame = anim->_2 * arg2;
    if (frame < 0) {
        frame = 0;
    } else if (frame >= anim->_0) {
        frame = anim->_0 - 1;
    }

    GSboundingBox box;
    switch (anim->_3 & 0xf) {
        case 0: {
            Unk801F15EC *src = &((Unk801F15EC *)anim->_4)[frame];
            if (arg1) {
                box.mMin = src->mMin;
                box.mMax = src->mMax;
                _120.mTransform = NULL;
                GSmath::expandBoundingBox(&_120, &box);
                _120.mTransform = &mTransform;
            } else {
                _120.mMin = src->mMin;
                _120.mMax = src->mMax;
            }
        } break;
        case 8: {
            Unk801F15ECFixed *src = &((Unk801F15ECFixed *)anim->_4)[frame];
            u32 frac = (anim->_3 >> 4) & 0xf;
            if (arg1) {
                box.mMin.x = src->mMin[0] / (f32)(1 << frac);
                box.mMin.y = src->mMin[1] / (f32)(1 << frac);
                box.mMin.z = src->mMin[2] / (f32)(1 << frac);
                box.mMax.x = src->mMax[0] / (f32)(1 << frac);
                box.mMax.y = src->mMax[1] / (f32)(1 << frac);
                box.mMax.z = src->mMax[2] / (f32)(1 << frac);
                _120.mTransform = NULL;
                GSmath::expandBoundingBox(&_120, &box);
                _120.mTransform = &mTransform;
            } else {
                _120.mMin.x = src->mMin[0] / (f32)(1 << frac);
                _120.mMin.y = src->mMin[1] / (f32)(1 << frac);
                _120.mMin.z = src->mMin[2] / (f32)(1 << frac);
                _120.mMax.x = src->mMax[0] / (f32)(1 << frac);
                _120.mMax.y = src->mMax[1] / (f32)(1 << frac);
                _120.mMax.z = src->mMax[2] / (f32)(1 << frac);
            }
        } break;
    }
}

void GSvolume::update(f32 deltaTime) {
    if (fn_801F3C7C()) {
        deltaTime = 0.f;
    }

    bool _unk1 = (mFlags & (1 << 0));

    GSnull::update(deltaTime);

    if (mParentObject) {
        s32 baseAnimId = getAnimId();
        f32 baseAnimProg;
        if (baseAnimId != GS_ANIM_NULL) {
            baseAnimProg = getAnimProgress();
        } else {
            baseAnimId = mParentObject->getBaseAnimId();
            baseAnimProg = mParentObject->fn_801F5B44();
        }
        fn_801DF9D4(baseAnimId, 0, baseAnimProg);

        bool _unk2;
        if (mBlendPlayer) {
            _unk2 = mBlendPlayer->isPlaying();
        } else {
            _unk2 = false;
        }

        if (_unk2 || mParentObject->fn_801F5EBC()) {
            s32 blendAnimId = getBlendAnimId();
            f32 blendAnimProg;
            if (blendAnimId != GS_ANIM_NULL) {
                blendAnimProg = getBlendAnimProgress();
            } else {
                blendAnimId = mParentObject->getBlendAnimId();
                blendAnimProg = mParentObject->fn_801F5C60();
            }

            if (blendAnimId != GS_ANIM_NULL) {
                fn_801DF9D4(blendAnimId, 1, blendAnimProg);
            }
        }
    }

    fn_801DF2CC();

    if (_unk1 && _144->_64) {
        GSmtx _unk3;
        MTXConcat(mTransform, *_144->_64, _unk3);
        MTXCopy(_unk3, mTransform);
    }

    _106 |= (1 << 4);
}

// TODO Skins the vertices and rebuilds the face normals if bit 4 of _106 is set
void GSvolume::fn_801DFFFC() {
    if (!mParentObject || !(_106 & (1 << 4))) {
        return;
    }

    fn_801DF528();
    fn_801DF85C();
    _106 &= ~(1 << 4);
}

// TODO Whether point lies inside face, projected onto the plane of its dominant normal axis
bool GSvolume::fn_801E0058(const _UnkVolumeData_1 *face, const GSvec *point) {
    GSvec edge;
    GSvec delta;
    const u16 *index;
    s32 count;
    bool inside = false;
    BOOL curSide;

    GSvec *normal = &_140[face->_0];
    f32 nx = abs(normal->x);
    f32 ny = abs(normal->y);
    f32 nz = abs(normal->z);

    s32 axis;
    if (nx > ny) {
        axis = (nx > nz) ? 0 : 2;
    } else {
        axis = (ny > nz) ? 1 : 2;
    }

    count = face->_3;
    index = face->_4;
    const u16 *prevIndex = &index[count - 1];
    GSvec *prev = &_13c[*prevIndex];

    if (axis == 1) {
        BOOL prevSide = point->x >= prev->x;
        do {
            prev = &_13c[*prevIndex];
            GSvec *cur = &_13c[*index];
            curSide = point->x >= cur->x;
            if (prevSide != curSide) {
                edge = *prev - *cur;
                delta = *cur - *point;
                if (curSide == (delta.x * edge.z >= delta.z * edge.x)) {
                    inside = !inside;
                }
            }
            prevIndex = index;
            prevSide = curSide;
            index++;
        } while (--count);
    } else if (axis == 2) {
        BOOL prevSide = point->y >= prev->y;
        do {
            prev = &_13c[*prevIndex];
            GSvec *cur = &_13c[*index];
            curSide = point->y >= cur->y;
            if (prevSide != curSide) {
                edge = *prev - *cur;
                delta = *cur - *point;
                if (curSide == (delta.y * edge.x >= delta.x * edge.y)) {
                    inside = !inside;
                }
            }
            prevIndex = index;
            prevSide = curSide;
            index++;
        } while (--count);
    } else {
        BOOL prevSide = point->z >= prev->z;
        do {
            prev = &_13c[*prevIndex];
            GSvec *cur = &_13c[*index];
            curSide = point->z >= cur->z;
            if (prevSide != curSide) {
                edge = *prev - *cur;
                delta = *cur - *point;
                if (curSide == (delta.z * edge.y >= delta.y * edge.z)) {
                    inside = !inside;
                }
            }
            prevIndex = index;
            prevSide = curSide;
            index++;
        } while (--count);
    }

    return inside;
}

// TODO Intersects the segment start-end with the faces; on a hit, returns the world-space hit position, normal and
// ratio along the segment. With nearest, keeps the nearest hit instead of the first.
bool GSvolume::fn_801E0404(
    const GSvec *start, const GSvec *end, GSvec *hitNormal, GSvec *hitPos, f32 *hitRatio, bool nearest) {
    if (!fn_801F3CE0()) {
        return false;
    }

    if (!_13c || !_140) {
        return false;
    }

    GSmtx inv = mTransform.inverse();
    GSvec localStart = inv * *start;
    GSvec localEnd = inv * *end;

    if (localEnd.x < _120.mMin.x && localStart.x < _120.mMin.x) {
        return false;
    }
    if (localEnd.y < _120.mMin.y && localStart.y < _120.mMin.y) {
        return false;
    }
    if (localEnd.z < _120.mMin.z && localStart.z < _120.mMin.z) {
        return false;
    }
    if (localEnd.x > _120.mMax.x && localStart.x > _120.mMax.x) {
        return false;
    }
    if (localEnd.y > _120.mMax.y && localStart.y > _120.mMax.y) {
        return false;
    }
    if (localEnd.z > _120.mMax.z && localStart.z > _120.mMax.z) {
        return false;
    }

    if (_106 & (1 << 4)) {
        fn_801DFFFC();
    }

    GSvec dir = localEnd - localStart;

    bool hit = false;
    *hitRatio = 1.f;

    _UnkVolumeData_1 *face = _144->_40;
    u16 count = _144->_34;
    for (u16 i = 0; i < count; i++, face++) {
        GSvec *v0 = &_13c[face->_4[0]];
        GSvec normal = _140[face->_0];
        GSvec point;

        f32 denom = dir.dot(normal);
        if (denom >= 0.f) {
            if (!face->_2) {
                continue;
            }
            denom = -denom;
            normal.x = -normal.x;
            normal.y = -normal.y;
            normal.z = -normal.z;
        }

        f32 num = (*v0 - localStart).dot(normal);
        if (num > 0.f || num <= denom) {
            continue;
        }

        f32 ratio = num / denom;
        point = localStart + dir * ratio;
        if (fn_801E0058(face, &point) && *hitRatio > ratio) {
            *hitPos = *start + (*end - *start) * ratio;
            *hitNormal = normal;
            MTXMultVecSR(mTransform, hitNormal, hitNormal);
            hitNormal->normalize();
            *hitPos += *hitNormal * 0.001f;
            *hitRatio = ratio;
            hit = true;
            if (!nearest) {
                break;
            }
        }
    }

    return hit;
}
