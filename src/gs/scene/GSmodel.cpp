#include "gs/scene/GSmodel.hpp"

#include ".unsorted/8021CAA0.hpp"
#include "gs/GShierarchyModule.hpp"
#include "gs/GSmath.hpp"
#include "gs/GSmem.hpp"
#include "gs/GSobject.hpp"
#include "gs/GSrender.hpp"
#include "gs/GSsceneData.hpp"
#include "gs/render/80236704.hpp"
#include "gs/render/8023B9F4.hpp"
#include "gs/render/GSrenderPass.hpp"
#include "gs/scene/GSjointNode.hpp"
#include "gs/scene/GSmesh.hpp"

#include <cstring>

#include "common.hpp"

// TODO Defined in an unsplit unit
extern GSmatrix lbl_804932B0;

// _UnkModelStruct_2 lbl_804919B0;

GSmaterialData lbl_804919B0;
GSmeshRenderSettings lbl_804919B0_8c(false);
GSmaterial lbl_804919B0_b8(&lbl_804919B0, &lbl_804919B0_8c);

// The SDK only provides OSSetGQR6 and OSSetGQR7; this is the same for GQR3.
static inline void setGQR3(register u32 type, register u32 scale) {
    register u32 val = ((scale << 8 | type) << 16) | ((scale << 8) | type);

    // clang-format off
    asm { mtspr 0x393, val }
    // clang-format on
}

static inline bool isZero(const GSvec &vec) {
    if (!FLOAT_EQUAL(vec.x, 0.f) || !FLOAT_EQUAL(vec.y, 0.f) || !FLOAT_EQUAL(vec.z, 0.f)) {
        return false;
    }
    return true;
}

// TODO Sets up lbl_804919B0 for a translucent single-colour pass
void fn_801EE044() {
    lbl_804919B0._60 = GScolor<u8>(0, 0, 0, 0);
    lbl_804919B0._64 = GScolor<u8>(0, 0, 0, 255);
    lbl_804919B0_8c.mBlendMode = GX_BM_BLEND;
    lbl_804919B0_8c.mBlendSrcFactor = GX_BL_SRCALPHA;
    lbl_804919B0_8c.mBlendDstFactor = GX_BL_INVSRCALPHA;
    lbl_804919B0_8c.mAlphaUpdateEnable = true;
    lbl_804919B0_8c.mZUpdateEnable = false;
    lbl_804919B0_8c.mCullMode = GX_CULL_FRONT;
}

// TODO Blends src transformed by mtx into dst with the given weight (1.0 = 0x10000)
static void fn_801EE0A4(const GSmatrix &mtx, u16 weight, GSposNrm *dst, const GSposNrm *src) {
    f32 w = weight / 65536.f;
    f32 rest = 1.f - w;

    dst->mPos *= rest;
    GSvec v = mtx * src->mPos;
    dst->mPos += v * w;

    dst->mNrm *= rest;
    v = mtx.multVecSR(src->mNrm);
    dst->mNrm += v * w;
}

// TODO Blends src transformed by mtx0 and mtx1 into dst with the given weights (1.0 = 0x10000)
static void
fn_801EE1C4(const GSmatrix &mtx0, const GSmatrix &mtx1, u16 weight0, u16 weight1, GSposNrm *dst, const GSposNrm *src) {
    f32 w0 = weight0 / 65536.f;
    f32 w1 = weight1 / 65536.f;
    f32 rest = 1.f - (w0 + w1);

    dst->mPos *= rest;
    GSvec v = mtx0 * src->mPos;
    dst->mPos += v * w0;
    v = mtx1 * src->mPos;
    dst->mPos += v * w1;

    dst->mNrm *= rest;
    v = mtx0.multVecSR(src->mNrm);
    dst->mNrm += v * w0;
    v = mtx1.multVecSR(src->mNrm);
    dst->mNrm += v * w1;
}

// TODO As fn_801EE0A4, for GSposNbt
static void fn_801EE3A8(const GSmatrix &mtx, u16 weight, GSposNbt *dst, const GSposNbt *src) {
    f32 w = weight / 65536.f;
    f32 rest = 1.f - w;

    dst->mPos *= rest;
    GSvec v = mtx * src->mPos;
    dst->mPos += v * w;

    dst->mNrm *= rest;
    v = mtx.multVecSR(src->mNrm);
    dst->mNrm += v * w;

    dst->mBinormal *= rest;
    v = mtx.multVecSR(src->mBinormal);
    dst->mBinormal += v * w;

    dst->mTangent *= rest;
    v = mtx.multVecSR(src->mTangent);
    dst->mTangent += v * w;
}

// TODO As fn_801EE1C4, for GSposNbt
static void
fn_801EE578(const GSmatrix &mtx0, const GSmatrix &mtx1, u16 weight0, u16 weight1, GSposNbt *dst, const GSposNbt *src) {
    f32 w0 = weight0 / 65536.f;
    f32 w1 = weight1 / 65536.f;
    f32 rest = 1.f - (w0 + w1);

    dst->mPos *= rest;
    GSvec v = mtx0 * src->mPos;
    dst->mPos += v * w0;
    v = mtx1 * src->mPos;
    dst->mPos += v * w1;

    dst->mNrm *= rest;
    v = mtx0.multVecSR(src->mNrm);
    dst->mNrm += v * w0;
    v = mtx1.multVecSR(src->mNrm);
    dst->mNrm += v * w1;

    dst->mBinormal *= rest;
    v = mtx0.multVecSR(src->mBinormal);
    dst->mBinormal += v * w0;
    v = mtx1.multVecSR(src->mBinormal);
    dst->mBinormal += v * w1;

    dst->mTangent *= rest;
    v = mtx0.multVecSR(src->mTangent);
    dst->mTangent += v * w0;
    v = mtx1.multVecSR(src->mTangent);
    dst->mTangent += v * w1;
}

// TODO Skins the model's vertices into buffers->_4 with the joints of object
void _UnkModelStruct_1::fn_801EE89C(Unk801EFD3C *buffers, GSobject *object) {
    u16 count;
    u16 vtxCount;

    GSposNrm *dst = (GSposNrm *)buffers->_4;
    GSposNrm *src = (GSposNrm *)mModelData->mVertices;
    if (dst == src) {
        return;
    }

    setGQR3(OS_GQR_TYPE_U16, 16);

    Unk801E24F8 *weights = mModelData->mWeights;
    count = weights->mSingleCount;
    if (count) {
        Unk801E24F8Single *single = weights->mSingles;
        while (count--) {
            vtxCount = single->mVertexCount;
            GSjointNode *joint = static_cast<GSjointNode *>(object->getNode(single->mJoint));
            fn_8021CAFC(joint->_13c, src, dst, vtxCount);
            single++;
            dst += vtxCount;
            src += vtxCount;
        }
    }

    weights = mModelData->mWeights;
    count = weights->mPairCount;
    if (count) {
        Unk801E24F8Pair *pair = weights->mPairs;
        u16 *pairWeights = weights->mPairWeights;
        while (count--) {
            vtxCount = pair->mVertexCount;
            GSjointNode *joint0 = static_cast<GSjointNode *>(object->getNode(pair->mJoints[0]));
            GSjointNode *joint1 = static_cast<GSjointNode *>(object->getNode(pair->mJoints[1]));
            fn_8021CD98(joint0->_13c, joint1->_13c, pairWeights, src, dst, vtxCount);
            pair++;
            pairWeights += vtxCount;
            dst += vtxCount;
            src += vtxCount;
        }
    }

    setGQR3(OS_GQR_TYPE_U16, 0);

    weights = mModelData->mWeights;
    count = weights->mVertexCount;
    if (count) {
        Unk801E24F8Vertex *vertex = weights->mVertices;
        while (count--) {
            u16 index = vertex->mVertex;
            GSjointNode *joint0 = static_cast<GSjointNode *>(object->getNode(vertex->mJoints[0]));
            if (vertex->mWeights[1]) {
                GSjointNode *joint1 = static_cast<GSjointNode *>(object->getNode(vertex->mJoints[1]));
                fn_801EE1C4(joint0->_10c,
                            joint1->_10c,
                            vertex->mWeights[0],
                            vertex->mWeights[1],
                            &((GSposNrm *)buffers->_4)[index],
                            &((GSposNrm *)mModelData->mVertices)[index]);
            } else {
                fn_801EE0A4(joint0->_10c,
                            vertex->mWeights[0],
                            &((GSposNrm *)buffers->_4)[index],
                            &((GSposNrm *)mModelData->mVertices)[index]);
            }
            vertex++;
        }
    }
}

// TODO As fn_801EE89C, for GSposNbt
void _UnkModelStruct_1::fn_801EEB38(Unk801EFD3C *buffers, GSobject *object) {
    u16 count;
    u16 vtxCount;

    GSposNbt *dst = (GSposNbt *)buffers->_4;
    GSposNbt *src = (GSposNbt *)mModelData->mVertices;
    if (dst == src) {
        return;
    }

    setGQR3(OS_GQR_TYPE_U16, 16);

    Unk801E24F8 *weights = mModelData->mWeights;
    count = weights->mSingleCount;
    if (count) {
        Unk801E24F8Single *single = weights->mSingles;
        while (count--) {
            vtxCount = single->mVertexCount;
            GSjointNode *joint = static_cast<GSjointNode *>(object->getNode(single->mJoint));
            fn_8021CB80(joint->_13c, src, dst, vtxCount);
            single++;
            dst += vtxCount;
            src += vtxCount;
        }
    }

    weights = mModelData->mWeights;
    count = weights->mPairCount;
    if (count) {
        Unk801E24F8Pair *pair = weights->mPairs;
        u16 *pairWeights = weights->mPairWeights;
        while (count--) {
            vtxCount = pair->mVertexCount;
            GSjointNode *joint0 = static_cast<GSjointNode *>(object->getNode(pair->mJoints[0]));
            GSjointNode *joint1 = static_cast<GSjointNode *>(object->getNode(pair->mJoints[1]));
            fn_8021CF04(joint0->_13c, joint1->_13c, pairWeights, src, dst, vtxCount);
            pair++;
            pairWeights += vtxCount;
            dst += vtxCount;
            src += vtxCount;
        }
    }

    setGQR3(OS_GQR_TYPE_U16, 0);

    weights = mModelData->mWeights;
    count = weights->mVertexCount;
    if (count) {
        Unk801E24F8Vertex *vertex = weights->mVertices;
        while (count--) {
            u16 index = vertex->mVertex;
            GSjointNode *joint0 = static_cast<GSjointNode *>(object->getNode(vertex->mJoints[0]));
            if (vertex->mWeights[1]) {
                GSjointNode *joint1 = static_cast<GSjointNode *>(object->getNode(vertex->mJoints[1]));
                fn_801EE578(joint0->_10c,
                            joint1->_10c,
                            vertex->mWeights[0],
                            vertex->mWeights[1],
                            &((GSposNbt *)buffers->_4)[index],
                            &((GSposNbt *)mModelData->mVertices)[index]);
            } else {
                fn_801EE3A8(joint0->_10c,
                            vertex->mWeights[0],
                            &((GSposNbt *)buffers->_4)[index],
                            &((GSposNbt *)mModelData->mVertices)[index]);
            }
            vertex++;
        }
    }
}

// TODO Writes buffers->_4 moved along the normals by scale into buffers->_0
void _UnkModelStruct_1::fn_801EEDD4(Unk801EFD3C *buffers, f32 scale) {
    GSposNrm *dst = (GSposNrm *)buffers->_0;
    if (!dst) {
        return;
    }

    GSposNrm *src = (GSposNrm *)buffers->_4;
    u16 count = mModelData->mVertexCount;
    for (u16 i = 0; i < count; i++, dst++, src++) {
        dst->mNrm = src->mNrm;
        dst->mPos = src->mPos;
        dst->mPos += dst->mNrm * scale;
    }
}

// TODO As fn_801EEDD4, for GSposNbt
void _UnkModelStruct_1::fn_801EEEAC(Unk801EFD3C *buffers, f32 scale) {
    GSposNbt *dst = (GSposNbt *)buffers->_0;
    if (!dst) {
        return;
    }

    GSposNbt *src = (GSposNbt *)buffers->_4;
    u16 count = mModelData->mVertexCount;
    for (u16 i = 0; i < count; i++, dst++, src++) {
        dst->mNrm = src->mNrm;
        dst->mPos = src->mPos;
        dst->mPos += dst->mNrm * scale;
    }
}

// TODO Rotates the vertices of buffers->_4 about rotAxis by angle, scaled by their distance from origin along
// axis over length
void _UnkModelStruct_1::fn_801EEF84(const GSmatrix &mtx,
                                    Unk801EFD3C *buffers,
                                    const GSvec *origin,
                                    const GSvec *axis,
                                    const GSvec *rotAxis,
                                    f32 length,
                                    f32 angle) {
    if (isZero(*axis) || isZero(*rotAxis)) {
        return;
    }

    GSposNrm *dst = (GSposNrm *)buffers->_4;
    GSposNrm *src = (GSposNrm *)mModelData->mVertices;
    u16 count = mModelData->mVertexCount;
    u16 i;
    bool rigid = mModelData->mWeights == NULL;

    GSmatrix inv;
    if (rigid) {
        inv = mtx.inverse();
    }

    for (i = 0; i < count; i++, dst++, src++) {
        if (rigid) {
            dst->mPos = mtx * src->mPos;
            dst->mNrm = mtx.multVecSR(src->mNrm);
        }

        GSvec offset;
        offset = dst->mPos - *origin;
        GSquat rot;
        f32 t = VECDotProduct(&offset, axis) / length;
        t *= angle;
        QUATRotAxisRad(&rot, rotAxis, t);
        GSmath::rotateVec3ByQuat(&dst->mPos, &rot);
        GSmath::rotateVec3ByQuat(&dst->mNrm, &rot);

        if (rigid) {
            MTXMultVec(inv, &dst->mPos, &dst->mPos);
            MTXMultVecSR(inv, &dst->mNrm, &dst->mNrm);
        }
    }
}

// TODO As fn_801EEF84, for GSposNbt
void _UnkModelStruct_1::fn_801EF1D4(const GSmatrix &mtx,
                                    Unk801EFD3C *buffers,
                                    const GSvec *origin,
                                    const GSvec *axis,
                                    const GSvec *rotAxis,
                                    f32 length,
                                    f32 angle) {
    if (isZero(*axis)) {
        return;
    }

    GSposNbt *dst = (GSposNbt *)buffers->_4;
    GSposNbt *src = (GSposNbt *)mModelData->mVertices;
    u16 count = mModelData->mVertexCount;
    u16 i;
    bool rigid = mModelData->mWeights == NULL;

    GSmatrix inv;
    if (rigid) {
        inv = mtx.inverse();
    }

    for (i = 0; i < count; i++, dst++, src++) {
        if (rigid) {
            dst->mPos = mtx * src->mPos;
            dst->mNrm = mtx.multVecSR(src->mNrm);
            dst->mBinormal = mtx.multVecSR(src->mBinormal);
            dst->mTangent = mtx.multVecSR(src->mTangent);
        }

        dst->mPos -= *origin;
        GSquat rot;
        f32 t = VECDotProduct(&dst->mPos, axis) / length;
        t *= angle;
        QUATRotAxisRad(&rot, rotAxis, t);
        GSmath::rotateVec3ByQuat(&dst->mPos, &rot);
        dst->mPos += *origin;
        GSmath::rotateVec3ByQuat(&dst->mNrm, &rot);
        GSmath::rotateVec3ByQuat(&dst->mBinormal, &rot);
        GSmath::rotateVec3ByQuat(&dst->mTangent, &rot);

        if (rigid) {
            MTXMultVec(inv, &dst->mPos, &dst->mPos);
            MTXMultVecSR(inv, &dst->mNrm, &dst->mNrm);
            MTXMultVecSR(inv, &dst->mBinormal, &dst->mBinormal);
            MTXMultVecSR(inv, &dst->mTangent, &dst->mTangent);
        }
    }
}

// TODO Sets up _4._4 for GSposNrm vertices, copying them if the model is skinned
void _UnkModelStruct_1::fn_801EF448() {
    u16 count = mModelData->mVertexCount;
    _1a = false;
    _4._4 = mModelData->mVertices;

    if (mModelData->mWeights) {
        u32 size = count * sizeof(GSposNrm);
        void *vertices = GSmem::allocAligned(size, 32);
        if (vertices) {
            _1b = true;
            memcpy(vertices, mModelData->mVertices, size);
            DCFlushRange(vertices, size);
            _4._4 = vertices;
        }
    }
}

// TODO As fn_801EF448, for GSposNbt
void _UnkModelStruct_1::fn_801EF4E8() {
    u16 count = mModelData->mVertexCount;
    _1a = true;
    _4._4 = mModelData->mVertices;

    if (mModelData->mWeights) {
        u32 size = count * sizeof(GSposNbt);
        void *vertices = GSmem::allocAligned(size, 32);
        if (vertices) {
            _1b = true;
            memcpy(vertices, mModelData->mVertices, size);
            DCFlushRange(vertices, size);
            _4._4 = vertices;
        }
    }
}

// TODO Sets up the vertex colours, copying them if they are animated
void _UnkModelStruct_1::fn_801EF58C() {
    u16 count = mModelData->_4;
    if (!count) {
        return;
    }

    _4.mVertexColors = mModelData->mVertexColors;

    if ((mModelData->mFlags & (1 << 3))) {
        GScolor<u8> *colors = new GScolor<u8>[count];
        if (colors) {
            _1b = true;
            memcpy(colors, mModelData->mVertexColors, count * sizeof(GScolor<u8>));
            DCFlushRange(colors, count * sizeof(GScolor<u8>));
            _4.mVertexColors = colors;
        }
    }
}

// TODO Sets up the texture coordinates, copying them if they are animated
void _UnkModelStruct_1::fn_801EF644() {
    u16 count = mModelData->_6;
    if (!count) {
        return;
    }

    _4._c = mModelData->_14;

    if ((mModelData->mFlags & (1 << 4))) {
        _UnkModelData_2 *sets = new _UnkModelData_2[count];
        if (sets) {
            memcpy(sets, mModelData->_14, count * sizeof(_UnkModelData_2));
            DCFlushRange(sets, count * sizeof(_UnkModelData_2));

            _UnkModelData_2 *orig = mModelData->_14;
            _UnkModelData_2 *set = sets;
            for (u8 i = 0; i < count; i++, set++, orig++) {
                GSvec2 *texCoords = new GSvec2[orig->mCount];
                if (!texCoords) {
                    break;
                }
                _1b = true;
                memcpy(texCoords, orig->mTexCoords, orig->mCount * sizeof(GSvec2));
                DCFlushRange(texCoords, orig->mCount * sizeof(GSvec2));
                set->mTexCoords = texCoords;
            }

            _4._c = sets;
        }
    }
}

// TODO Allocates _4._0 as a copy of _4._4
void _UnkModelStruct_1::fn_801EF75C() {
    u16 count = mModelData->mVertexCount;
    if (_1a) {
        if (!_4._0) {
            u32 size = count * sizeof(GSposNbt);
            _4._0 = GSmem::allocAligned(size, 32);
            if (_4._0) {
                memcpy(_4._0, _4._4, size);
                DCFlushRange(_4._0, size);
            }
        }
    } else {
        if (!_4._0) {
            u32 size = count * sizeof(GSposNrm);
            _4._0 = GSmem::allocAligned(size, 32);
            if (_4._0) {
                memcpy(_4._0, _4._4, size);
                DCFlushRange(_4._0, size);
            }
        }
    }
}

// TODO Frees _4._0
void _UnkModelStruct_1::fn_801EF824() {
    if (_4._0) {
        waitDrawDone();
        GSmem::free(_4._0);
        _4._0 = NULL;
    }
}

// TODO Skins the vertices with the joints of object, if the model is skinned
void _UnkModelStruct_1::fn_801EF890(GSobject *object) {
    if (!object || !mModelData->mWeights) {
        return;
    }

    Unk801EFD3C *buffers = &_4;
    if (_1a) {
        fn_801EEB38(buffers, object);
    } else {
        fn_801EE89C(buffers, object);
    }
}

// TODO fn_801EEF84/fn_801EF1D4 with the parameters moved into the space of the root node of object
void _UnkModelStruct_1::fn_801EF8CC(GSobject *object,
                                    const GSmatrix &mtx,
                                    const GSvec *origin,
                                    const GSvec *axis,
                                    const GSvec *rotAxis,
                                    f32 length,
                                    f32 angle) {
    GSmatrix localMtx(mtx);
    GSvec localOrigin = *origin;
    GSvec localAxis = *axis;
    GSvec localRotAxis = *rotAxis;

    if (object) {
        const GSmatrix *rootMtx;
        if (object->mNodes && object->mNodes[0]) {
            rootMtx = object->mNodes[0]->getTransform();
        } else {
            rootMtx = &lbl_804932B0;
        }

        GSmatrix inv;
        MTXInverse(*rootMtx, inv);
        MTXConcat(inv, localMtx, localMtx);
        MTXMultVec(inv, &localOrigin, &localOrigin);
        MTXMultVecSR(inv, &localAxis, &localAxis);
        MTXMultVecSR(inv, &localRotAxis, &localRotAxis);
    }

    Unk801EFD3C *buffers = &_4;
    if (_1a) {
        fn_801EF1D4(localMtx, buffers, &localOrigin, &localAxis, &localRotAxis, length, angle);
    } else {
        fn_801EEF84(localMtx, buffers, &localOrigin, &localAxis, &localRotAxis, length, angle);
    }
}

// TODO fn_801EEDD4/fn_801EEEAC on _4
void _UnkModelStruct_1::fn_801EFA54(f32 scale) {
    Unk801EFD3C *buffers = &_4;
    if (_1a) {
        fn_801EEEAC(buffers, scale);
    } else {
        fn_801EEDD4(buffers, scale);
    }
}

// TODO Restores the vertex buffers from the model data
void _UnkModelStruct_1::fn_801EFA6C() {
    waitDrawDone();

    if (_4._4 != mModelData->mVertices) {
        if (_1a) {
            memcpy(_4._4, mModelData->mVertices, mModelData->mVertexCount * sizeof(GSposNbt));
            DCFlushRange(_4._4, mModelData->mVertexCount * sizeof(GSposNbt));
        } else {
            memcpy(_4._4, mModelData->mVertices, mModelData->mVertexCount * sizeof(GSposNrm));
            DCFlushRange(_4._4, mModelData->mVertexCount * sizeof(GSposNrm));
        }
    }

    if (_4.mVertexColors && _4.mVertexColors != mModelData->mVertexColors) {
        memcpy(_4.mVertexColors, mModelData->mVertexColors, mModelData->_4 * sizeof(GScolor<u8>));
        DCFlushRange(_4.mVertexColors, mModelData->_4 * sizeof(GScolor<u8>));
    }

    if (_4._c && _4._c != mModelData->_14) {
        _UnkModelData_2 *orig = mModelData->_14;
        _UnkModelData_2 *set = _4._c;
        for (u8 i = 0; i < mModelData->_6; i++, set++, orig++) {
            if (set->mTexCoords != orig->mTexCoords) {
                memcpy(set->mTexCoords, orig->mTexCoords, orig->mCount * sizeof(GSvec2));
                DCFlushRange(set->mTexCoords, orig->mCount * sizeof(GSvec2));
            }
        }
    }
}

// TODO Points the vertex arrays of arg0 at the buffers, _4._0 instead of _4._4 if arg1 and it exists
void _UnkModelStruct_1::fn_801EFBE4(_UnkClass8023C09C *arg0, bool arg1) {
    if (_1a) {
        if (arg1 && _4._0) {
            arg0->fn_8023C290(GX_VA_POS, _4._0);
            arg0->fn_8023C290(GX_VA_NBT, &((GSposNbt *)_4._0)->mNrm);
        } else {
            arg0->fn_8023C290(GX_VA_POS, _4._4);
            arg0->fn_8023C290(GX_VA_NBT, &((GSposNbt *)_4._4)->mNrm);
        }
    } else {
        if (arg1 && _4._0) {
            arg0->fn_8023C290(GX_VA_POS, _4._0);
            arg0->fn_8023C290(GX_VA_NRM, &((GSposNrm *)_4._0)->mNrm);
        } else {
            arg0->fn_8023C290(GX_VA_POS, _4._4);
            arg0->fn_8023C290(GX_VA_NRM, &((GSposNrm *)_4._4)->mNrm);
        }
    }

    arg0->fn_8023C290(GX_VA_CLR0, _4.mVertexColors);

    u16 count = mModelData->_6;
    for (u16 i = 0; i < count; i++) {
        arg0->fn_8023C290((GXAttr)(GX_VA_TEX0 + i), _4._c[i].mTexCoords);
    }
}

_UnkModelStruct_1::_UnkModelStruct_1(GSmodelData *modelData) : mModelData(modelData), _14(0), _1a(false), _1b(false) {
    memset(&_4, 0, sizeof(_4));

    if ((mModelData->mFlags & (1 << 5))) {
        fn_801EF4E8();
    } else {
        fn_801EF448();
    }

    fn_801EF58C();
    fn_801EF644();
}

_UnkModelStruct_1::~_UnkModelStruct_1() {
    waitDrawDone();

    waitDrawDone();
    if (_4._0) {
        GSmem::free(_4._0);
    }

    if (_4._c != mModelData->_14) {
        _UnkModelData_2 *orig = mModelData->_14;
        _UnkModelData_2 *set = _4._c;
        for (u16 i = 0; i < mModelData->_6; i++, set++, orig++) {
            if (set->mTexCoords != orig->mTexCoords) {
                delete[] set->mTexCoords;
            }
        }
        delete[] _4._c;
    }

    if (_4.mVertexColors != mModelData->mVertexColors) {
        delete[] _4.mVertexColors;
    }

    if (_4._4 != mModelData->mVertices) {
        GSmem::free(_4._4);
    }
}

GSmodel::GSmodel(GSobject *parentObject, GSmodelNodeData *data)
    : GSnull(parentObject, data),
      _104((1 << 0)),
      mCenter(0.f, 0.f, 0.f),
      _130(0.f),
      _134(0, 0, 0, 0),
      _138(0.f, 0.f, 0.f),
      _144(0.f, 1.f, 0.f),
      _150(1.f),
      _154(GSmath::sYAxis),
      _160(PI),
      mModelData(data->mModelData),
      _168(data->_34),
      _16c(data->mModelData),
      mFirstMesh() {
    mBoundingBox.mTransform = &mTransform;

    GSmeshData *meshData = mModelData->mFirstMesh;
    GSmesh *prev = NULL;
    while (meshData) {
        GSmesh *mesh = new GSmesh(this, meshData);
        if (!mesh) {
            break;
        }

        if (prev) {
            prev->mNext = mesh;
        } else {
            mFirstMesh = mesh;
        }

        prev = mesh;
        meshData = meshData->mNext;
    }

    PPCSync();
}

GSmodel::GSmodel(Unk801F0098 *data)
    : GSnull(GS_NODE_MODEL),
      _104((1 << 0)),
      mCenter(0.f, 0.f, 0.f),
      _130(0.f),
      _134(0, 0, 0, 0),
      _138(0.f, 0.f, 0.f),
      _144(0.f, 1.f, 0.f),
      _150(1.f),
      _154(GSmath::sYAxis),
      _160(PI),
      mModelData(data->mModelData),
      _168(NULL),
      _16c(data->mModelData),
      mFirstMesh() {
    mBoundingBox.mTransform = &mTransform;

    GSmeshData *meshData = mModelData->mFirstMesh;
    GSmesh *prev = NULL;
    while (meshData) {
        GSmesh *mesh = new GSmesh(this, meshData);
        if (!mesh) {
            break;
        }

        if (prev) {
            prev->mNext = mesh;
        } else {
            mFirstMesh = mesh;
        }

        prev = mesh;
        meshData = meshData->mNext;
    }

    initTransform(false);

    PPCSync();
}

GSmodel::~GSmodel() {
    GSmesh *mesh = mFirstMesh;
    while (mesh) {
        GSmesh *nextMesh = mesh->mNext;
        delete mesh;
        mesh = nextMesh;
    }
}

GSmesh *GSmodel::getMesh(u16 index) const {
    GSmesh *mesh = mFirstMesh;
    u16 i = 0;

    while (mesh) {
        if (i == index) {
            return mesh;
        }
        mesh = mesh->mNext;
        i++;
    }

    return NULL;
}

u16 GSmodel::countMeshes() const {
    GSmesh *mesh = mFirstMesh;
    u16 count = 0;
    while (mesh) {
        mesh = mesh->mNext;
        count++;
    }
    return count;
}

void GSmodel::update(f32 deltaTime) {
    if (fn_801F3C7C()) {
        deltaTime = 0.f;
    }

    bool _unk1 = (mFlags & (1 << 0));

    GSnull::update(deltaTime);

    if (_unk1) {
        if (_168) {
            mTransform = mTransform * *_168;
        }

        GSnull *parent;
        bool _unk4 = false;
        GSnull *node = this;

        while (node) {
            if (node->mLocalScale.x < 0.f) {
                _unk4 ^= true;
            }
            if (node->mLocalScale.y < 0.f) {
                _unk4 ^= true;
            }
            if (node->mLocalScale.z < 0.f) {
                _unk4 ^= true;
            }

            parent = node->mParent;
            if (!node->mParent) {
                parent = NULL;
            } else if (!node->unkBool()) {
                parent = NULL;
            } else if ((node->mInheritFlags & (1 << 2))) {
                parent = node->mParent;
            } else {
                parent = parent->mRoot;
            }

            node = parent;
        }

        if (_unk4) {
            _104 |= (1 << 1);
        } else {
            _104 &= ~(1 << 1);
        }
    }

    if (mParentObject) {
        s32 baseAnimId = getAnimId();
        f32 baseAnimProg;
        if (baseAnimId != GS_ANIM_NULL) {
            baseAnimProg = getAnimProgress();
        } else {
            baseAnimId = mParentObject->getBaseAnimId();
            baseAnimProg = mParentObject->fn_801F5B44();
        }
        fn_801F15EC(baseAnimId, 0, baseAnimProg);

        bool _unk5;
        if (mBlendPlayer) {
            _unk5 = mBlendPlayer->isPlaying();
        } else {
            _unk5 = false;
        }

        if (_unk5 || mParentObject->fn_801F5EBC()) {
            s32 blendAnimId = getBlendAnimId();
            f32 blendAnimProg;
            if (blendAnimId != GS_ANIM_NULL) {
                blendAnimProg = getBlendAnimProgress();
            } else {
                blendAnimId = mParentObject->getBlendAnimId();
                blendAnimProg = mParentObject->fn_801F5C60();
            }

            if (blendAnimId != GS_ANIM_NULL) {
                fn_801F15EC(blendAnimId, 1, blendAnimProg);
            }
        }
    } else {
        fn_801F15EC(0, 0, 0.f);
    }

    mCenter = GSmath::calcBoundingBoxCenter(&mBoundingBox);

    GSmesh *mesh = mFirstMesh;
    while (mesh) {
        mesh->update(deltaTime);
        mesh = mesh->mNext;
    }

    _104 |= (1 << 0);
}

// TODO Updates the deformed vertices and the transform before drawing; false if the scale is degenerate
bool GSmodel::fn_801F06E4(GScamera *arg0) {
    GSvec scale;
    scale.x = safe_sqrt(mTransform(0, 0) * mTransform(0, 0) + mTransform(1, 0) * mTransform(1, 0) +
                        mTransform(2, 0) * mTransform(2, 0));
    scale.y = safe_sqrt(mTransform(0, 1) * mTransform(0, 1) + mTransform(1, 1) * mTransform(1, 1) +
                        mTransform(2, 1) * mTransform(2, 1));
    scale.z = safe_sqrt(mTransform(0, 2) * mTransform(0, 2) + mTransform(1, 2) * mTransform(1, 2) +
                        mTransform(2, 2) * mTransform(2, 2));

    if (FLOAT_EQUAL(scale.x, 0.f) || FLOAT_EQUAL(scale.y, 0.f) || FLOAT_EQUAL(scale.z, 0.f)) {
        return false;
    }

    if ((_104 & (1 << 0))) {
        _104 &= ~(1 << 0);

        _16c.waitDrawDone();
        _16c.fn_801EF890(mParentObject);

        if ((_104 & (1 << 5))) {
            _16c.fn_801EF8CC(mParentObject, mTransform, &_138, &_144, &_154, _150, _160);
        }

        if ((_104 & (1 << 4))) {
            _16c.fn_801EFA54(_130);
        }

        GSmesh *mesh = mFirstMesh;
        while (mesh) {
            if (mesh->_18) {
                _16c.fn_801EFBE4(mesh->_18, false);
            }
            mesh = mesh->mNext;
        }

        PPCSync();
    }

    if ((_104 & (1 << 2))) {
        markNeedsUpdate(false);
        updateTransform();

        mTransform = arg0->fn_801DEA3C(mTransform, (_104 & (1 << 3)));

        if (_168) {
            mTransform = mTransform * *_168;
        }

        GSnull *parent;
        bool _unk4 = false;
        GSnull *node = this;

        while (node) {
            if (node->mLocalScale.x < 0.f) {
                _unk4 ^= true;
            }
            if (node->mLocalScale.y < 0.f) {
                _unk4 ^= true;
            }
            if (node->mLocalScale.z < 0.f) {
                _unk4 ^= true;
            }

            parent = node->mParent;
            if (!node->mParent) {
                parent = NULL;
            } else if (!node->unkBool()) {
                parent = NULL;
            } else if ((node->mInheritFlags & (1 << 2))) {
                parent = node->mParent;
            } else {
                parent = parent->mRoot;
            }

            node = parent;
        }

        if (_unk4) {
            _104 |= (1 << 1);
        } else {
            _104 &= ~(1 << 1);
        }
    }

    return true;
}

void GSmodel::initTransform(bool recursive) {
    GSnull::initTransform(recursive);

    if ((mModelData->mFlags & (1 << 6))) {
        _104 |= (1 << 2);
    }

    if ((mModelData->mFlags & (1 << 7))) {
        _104 |= (1 << 3) | (1 << 2);
    }

    _16c.fn_801EFA6C();

    _UnkModelData_1 *_unk1 = mModelData->_1c;
    mBoundingBox.mMin = _unk1->mBoundingBoxMin;
    mBoundingBox.mMax = _unk1->mBoundingBoxMax;

    mCenter = GSmath::calcBoundingBoxCenter(&mBoundingBox);

    GSmesh *mesh = mFirstMesh;
    while (mesh) {
        mesh->initTransform();
        mesh = mesh->mNext;
    }
}

bool GSmodel::fn_801F0B50(GScamera *arg0) {
    u32 _unk1;
    if (GSrenderPass::getActiveRenderPass()) {
        _unk1 = GSrenderPass::getActiveRenderPass()->get_0();
    } else {
        _unk1 = 0;
    }
    return fn_801F0B7C(arg0, _unk1 != 8);
}

bool GSmodel::fn_801F0B7C(GScamera *arg0, bool arg1) {
    if (!fn_801F3CE0()) {
        return false;
    }

    switch (GSmath::fn_80220B18(&mBoundingBox)) {
        case 2:  GSrender::sInstance->setClipMode(GX_CLIP_DISABLE); break;
        case 0:  return false;
        default: GSrender::sInstance->setClipMode(GX_CLIP_ENABLE); break;
    }

    if (!fn_801F06E4(arg0)) {
        return false;
    }

    bool inverted = (_104 & (1 << 1));

    GSrender::sInstance->get_16e8()->fn_80236878(&mTransform);

    GShierarchyModule::fn_802027FC(&mCenter);
    GShierarchyModule::applyLights();

    GSrender::sInstance->get_16e8()->_unkFunc_1();

    bool _unk4 = false;
    bool _unk5 = checkDataFlag((1 << 5));
    bool _unk6 = (checkUnkFlag((1 << 4)) && !arg1);

    GSmesh *mesh = mFirstMesh;
    while (mesh) {
        if ((mesh->mFlags & (1 << 0)) == (1 << 0)) {
            if (_unk6) {
                _UnkClass8023C09C *_unk7 = mesh->_18;
                if (_unk7) {
                    GSmaterial *_unk8 = mesh->mMaterial;
                    _16c.fn_801EFBE4(_unk7, true);

                    mesh->mMaterial = &lbl_804919B0_b8;
                    lbl_804919B0._60 = _134;
                    lbl_804919B0._64 = _134;

                    u8 alpha = _134.a;
                    lbl_804919B0_8c.mZUpdateEnable = (alpha == 255);

                    if (mesh->fn_801ED62C(arg0, &mTransform, inverted, 0)) {
                        _unk4 = true;
                    }

                    mesh->mMaterial = _unk8;

                    _16c.fn_801EFBE4(_unk7, false);
                }
            }

            bool _unk9 = false;
            if ((mesh->mFlags & (1 << 1)) == (1 << 1) || mesh->mMaterial->getAlpha() != 255) {
                _unk9 = true;
            }

            if (arg1 != _unk9) {
                if (mesh->fn_801ED62C(arg0, &mTransform, inverted, _unk5)) {
                    _unk4 = true;
                }
            }
        }
        mesh = mesh->mNext;
    }

    GSrender::sInstance->get_16e8()->_4--;

    if (_unk4) {
        if (_16c._1b) {
            _16c._14 = GSrender::sInstance->fn_8023B948(&_16c);
        }
        return true;
    }

    return false;
}

bool GSmodel::fn_801F0FD8(GScamera *arg0, bool arg1) {
    if (!fn_801F3CE0() || !checkDataFlag((1 << 9))) {
        return false;
    }

    if (!fn_801F06E4(arg0)) {
        return false;
    }

    bool _unk1 = !checkUnkFlag((1 << 1));

    GSrender::sInstance->setClipMode(GX_CLIP_DISABLE);

    GSrender::sInstance->get_16e8()->fn_80236878(&mTransform);

    bool _unk4 = false;

    GSmesh *mesh = mFirstMesh;
    while (mesh) {
        // TODO(samm) Inlining
        if ((mesh->mFlags & (1 << 0)) == (1 << 0)) {
            if (arg1 == !((mesh->mFlags & (1 << 1)) == (1 << 1))) {
                if (mesh->fn_801EDDFC(arg0, &mTransform, _unk1)) {
                    _unk4 = true;
                }
            }
        }
        mesh = mesh->mNext;
    }

    GSrender::sInstance->get_16e8()->_4--;

    if (_unk4) {
        if (_16c._1b) {
            _16c._14 = GSrender::sInstance->fn_8023B948(&_16c);
        }
        return true;
    }

    return false;
}

bool GSmodel::fn_801F113C(GScamera *arg0) {
    if (!fn_801F3CE0() || !checkDataFlag((1 << 10))) {
        return false;
    }

    // TODO(samm) Move to inline in GSrenderPass?
    u32 _unk1;
    if (GSrenderPass::getActiveRenderPass()) {
        _unk1 = GSrenderPass::getActiveRenderPass()->get_0();
    } else {
        _unk1 = 0;
    }

    bool _unk2 = (_unk1 != 8);

    switch (GSmath::fn_80220B18(&mBoundingBox)) {
        case 2:  GSrender::sInstance->setClipMode(GX_CLIP_DISABLE); break;
        case 0:  return false;
        default: GSrender::sInstance->setClipMode(GX_CLIP_ENABLE); break;
    }

    if (!fn_801F06E4(arg0)) {
        return false;
    }

    bool inverted = (_104 & (1 << 1));

    GSrender::sInstance->get_16e8()->fn_80236878(&mTransform);
    GSrender::sInstance->fn_802345F8(0, &mTransform, 0);

    bool _unk4 = false;

    GSmesh *mesh = mFirstMesh;
    while (mesh) {
        if ((mesh->mFlags & (1 << 0)) == (1 << 0)) {
            bool _unk5 = false;
            if ((mesh->mFlags & (1 << 1)) != (1 << 1) && mesh->mMaterial->getAlpha() == 255) {
                _unk5 = true;
            }

            if (_unk2 == _unk5) {
                if (mesh->fn_801EDEDC(inverted)) {
                    _unk4 = true;
                }
            }
        }
        mesh = mesh->mNext;
    }

    GSrender::sInstance->get_16e8()->_4--;

    if (_unk4) {
        if (_16c._1b) {
            _16c._14 = GSrender::sInstance->fn_8023B948(&_16c);
        }
        return true;
    }

    return false;
}

bool GSmodel::fn_801F134C(GScamera *arg0) {
    if (!fn_801F3CE0() || !checkDataFlag((1 << 11))) {
        return false;
    }

    // TODO(samm) Move to inline in GSrenderPass?
    u32 _unk1;
    if (GSrenderPass::getActiveRenderPass()) {
        _unk1 = GSrenderPass::getActiveRenderPass()->get_0();
    } else {
        _unk1 = 0;
    }

    bool _unk2 = (_unk1 != 8);

    switch (GSmath::fn_80220B18(&mBoundingBox)) {
        case 2:  GSrender::sInstance->setClipMode(GX_CLIP_DISABLE); break;
        case 0:  return false;
        default: GSrender::sInstance->setClipMode(GX_CLIP_ENABLE); break;
    }

    if (!fn_801F06E4(arg0)) {
        return false;
    }

    bool inverted = (_104 & (1 << 1));

    GSrender::sInstance->get_16e8()->fn_80236878(&mTransform);
    GSrender::sInstance->fn_802345F8(0, &mTransform, 0);

    bool _unk4 = false;

    GSmesh *mesh = mFirstMesh;
    while (mesh) {
        if ((mesh->mFlags & (1 << 0)) == (1 << 0)) {
            bool _unk5 = false;
            if ((mesh->mFlags & (1 << 1)) != (1 << 1) && mesh->mMaterial->getAlpha() == 255) {
                _unk5 = true;
            }

            if (_unk2 == _unk5) {
                _unk4 = true;
                mesh->fn_801EDF84(inverted);
            }
        }
        mesh = mesh->mNext;
    }

    GSrender::sInstance->get_16e8()->_4--;

    if (_unk4) {
        if (_16c._1b) {
            _16c._14 = GSrender::sInstance->fn_8023B948(&_16c);
        }
        return true;
    }

    return false;
}

void GSmodel::fn_801F1554(GSanimationObject *animObj, GSchannelData *channel, f32 cursor, bool blend) {
    if (blend) {
        return;
    }

    GSmodel *model = static_cast<GSmodel *>(animObj);
    GSmodelData *modelData = model->mModelData;

    switch (channel->mChannel) {
        case 17: {
            GScolor<u8> *vtxColors = model->_16c._4.mVertexColors;

            if (vtxColors && vtxColors != modelData->mVertexColors) {
                fn_801E1440(channel, cursor, &vtxColors[channel->mIndex]);
            }
        } break;
        case 18: {
            _UnkModelData_2 *_unk1 = model->_16c._4._c;

            if (_unk1 && _unk1 != modelData->_14) {
                GSvec2 *texCoords = _unk1[channel->_3].mTexCoords;
                if (texCoords != modelData->_14[channel->_3].mTexCoords) {
                    fn_801E13B8(channel, cursor, &texCoords[channel->mIndex]);
                }
            }
        } break;
    }
}

// TODO Samples the bounding box animation animId at progress into mBoundingBox, or expands mBoundingBox by it
void GSmodel::fn_801F15EC(u16 animId, u32 arg1, f32 arg2) {
    _UnkModelData_1 *boxData = mModelData->_1c;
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
                mBoundingBox.mTransform = NULL;
                GSmath::expandBoundingBox(&mBoundingBox, &box);
                mBoundingBox.mTransform = &mTransform;
            } else {
                mBoundingBox.mMin = src->mMin;
                mBoundingBox.mMax = src->mMax;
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
                mBoundingBox.mTransform = NULL;
                GSmath::expandBoundingBox(&mBoundingBox, &box);
                mBoundingBox.mTransform = &mTransform;
            } else {
                mBoundingBox.mMin.x = src->mMin[0] / (f32)(1 << frac);
                mBoundingBox.mMin.y = src->mMin[1] / (f32)(1 << frac);
                mBoundingBox.mMin.z = src->mMin[2] / (f32)(1 << frac);
                mBoundingBox.mMax.x = src->mMax[0] / (f32)(1 << frac);
                mBoundingBox.mMax.y = src->mMax[1] / (f32)(1 << frac);
                mBoundingBox.mMax.z = src->mMax[2] / (f32)(1 << frac);
            }
        } break;
    }
}

// TODO Distance along dir from point to the centre of the model's bounding sphere (_20), plus _20->_4
f32 GSmodel::fn_801F19A8(const GSvec *point, const GSvec *dir) const {
    GSvec center;
    if (mModelData->_20->_0) {
        center = mTransform * *mModelData->_20->_0;
    } else {
        center = mCenter;
    }

    center -= *point;
    return mModelData->_20->_4 + VECDotProduct(&center, dir);
}
