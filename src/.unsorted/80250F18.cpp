#include ".unsorted/80250F18.hpp"

#include ".unsorted/80249D38.hpp"
#include ".unsorted/80254260.hpp"
#include "gs/GSmem.hpp"
#include "gs/GSrender.hpp"
#include "gs/GSsceneData.hpp"
#include "gs/render/GStexture.hpp"

#include <cstring>

#include "common.hpp"

extern "C" {
// TODO Replace with proper imports: the constructor of GSvertexFormat, and a method of GSrender
void *
fn_8023C814(void *format, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9);
void fn_802380BC(GSrender *render, GSvertexFormat *format);
}

/* 0x804FDAB0 */ Unk80250F18 lbl_804FDAB0;

Unk80249D38::~Unk80249D38() {}

// TODO Name: empties the draw list; arg0 clears only the elements in use
void Unk80250F18::fn_80250F58(bool arg0) {
    u16 i;
    u32 count = arg0 ? _1C : _20;
    for (i = 0; i < count; i++) {
        _18[i]._00 = 0xFFFF;
        _18[i]._02 = 0xFFFF;
        _18[i]._04 = 0xFFFF;
        _18[i]._06 = 0;
        _18[i]._0c._0 = 0xFFFF;
        _18[i]._08 = -1;
        _18[i]._84 = NULL;
    }
    _1C = 0;
}

// TODO Name: allocates the tables for the given number of handles
void Unk80250F18::fn_80250FF8(u16 count) {
    _00 = count;
    _02 = 0;
    _04 = (Unk80250F18_04 *)fn_8025033C(_00 * sizeof(Unk80250F18_04));
    _08 = (Unk80250F18_08 *)fn_8025033C(_00 * sizeof(Unk80250F18_08));
    _0C = (Unk80250F18_0C *)fn_8025033C(_00 * sizeof(Unk80250F18_0C));
    _10 = (s16 *)fn_8025033C(_00 * sizeof(s16));
    for (u16 i = 0; i < _00; i++) {
        _08[i]._04 = -1;
        _08[i]._A4 = NULL;
        _0C[i]._0 = NULL;
        _0C[i]._4 = NULL;
        _0C[i]._8 = NULL;
        _10[i] = -1;
        _08[i]._A1 = 0;
    }

    _18 = (Unk802540F8 *)fn_8025033C(_00 * (64 * sizeof(Unk802540F8)));
    _20 = _00 * 64;
    fn_80250F58(false);

    void *format = operator new(sizeof(GSvertexFormat));
    if (format != NULL) {
        format = fn_8023C814(format, 0, 4, 0, 0, 1, 5, 1, 1, 4);
    }
    _14 = (GSvertexFormat *)format;
    _24 = NULL;
    _28 = NULL;
    _14C = NULL;
    _150 = NULL;
    _154 = NULL;
    for (u16 i = 0; i < 32; i++) {
        _2C[i] = NULL;
        _AC[i] = NULL;
        _12C[i] = 0;
    }
}

// Turns an offset in a file into a pointer.
template <typename T>
static inline T *relocate(T *offset, void *base) {
    return (T *)((u32)base + (u32)offset);
}

// TODO Name: adds a layout; returns its handle, or -1 when the file is not valid or no handle is free
s16 Unk80250F18::fn_80251268(Unk80250F18_04 *layout,
                             Unk80253C38Callback0 callback0,
                             Unk80253C38Callback1 callback1,
                             Unk80253C38Callback2 callback2,
                             u32 color,
                             u8 arg5,
                             BOOL arg6,
                             u8 arg7) {
    s16 handle = -1;
    s16 i;
    if (layout == NULL) {
        return -1;
    }
    if (layout->_0 != 4) {
        return -1;
    }
    for (i = _02; i < _00; i++) {
        if (_08[i]._04 == -1) {
            handle = i;
            _08[i]._04 = i;
            break;
        }
    }
    if (handle == -1) {
        for (i = 0; i < _02; i++) {
            if (_08[i]._04 == -1) {
                handle = i;
                _08[i]._04 = i;
                break;
            }
        }
    }
    if (handle == -1) {
        return -1;
    }
    if (_00 == _02) {
        _02 = 0;
    } else {
        _02++;
    }
    for (i = 0; i < _00; i++) {
        if (_10[i] == -1) {
            _10[i] = handle;
            break;
        }
    }

    _08[handle]._A4 = NULL;
    _08[handle]._A8 = 0;
    _08[handle]._AC = 0;
    _08[handle]._A1 = 0;
    _08[handle]._1E = 0;
    _08[handle]._A0 = arg7;
    _08[handle]._00 = layout;
    _04[handle] = *layout;

    // The nodes, channels and textures belong to the file: they are relocated only the first time.
    bool isFirstUse;
    if (!(_04[handle]._4 & 0x8000)) {
        isFirstUse = true;
        layout->_4 |= 0x8000;
    } else {
        isFirstUse = false;
        _04[handle]._4 &= ~0x8000;
    }
    if (_04[handle]._10 != NULL) {
        _04[handle]._10 = relocate(_04[handle]._10, layout);
        if (isFirstUse) {
            fn_802519F4(_04[handle]._10, layout);
        }
    }
    if (_04[handle]._14 != NULL) {
        _04[handle]._14 = relocate(_04[handle]._14, layout);
        if (isFirstUse) {
            for (i = 0; i < _04[handle]._6; i++) {
                if (_04[handle]._14[i]._C != NULL) {
                    _04[handle]._14[i]._C = relocate(_04[handle]._14[i]._C, layout);
                    for (u16 j = 0; j < _04[handle]._14[i]._A; j++) {
                        fn_801E0A54(&_04[handle]._14[i]._C[j], (u32)layout);
                    }
                }
                if (_04[handle]._14[i]._14 != NULL) {
                    _04[handle]._14[i]._14 = relocate(_04[handle]._14[i]._14, layout);
                    for (u16 j = 0; j < _04[handle]._14[i]._10; j++) {
                        fn_801E0A54(&_04[handle]._14[i]._14[j], (u32)layout);
                    }
                }
            }
        }
    }
    if (_04[handle]._18 != NULL) {
        _04[handle]._18 = relocate(_04[handle]._18, layout);
        if (isFirstUse) {
            for (i = 0; i < _04[handle]._0E; i++) {
                if (_04[handle]._18[i]._8 != NULL) {
                    _04[handle]._18[i]._8 = relocate(_04[handle]._18[i]._8, layout);
                }
            }
        }
    }
    if (_04[handle]._1C != NULL) {
        _04[handle]._1C = relocate(_04[handle]._1C, layout);
        if (isFirstUse) {
            for (i = 0; i < _04[handle]._8; i++) {
                if (_04[handle]._1C[i]._20 != NULL) {
                    _04[handle]._1C[i]._20 = relocate(_04[handle]._1C[i]._20, layout);
                }
                if (_04[handle]._1C[i]._24 != NULL) {
                    _04[handle]._1C[i]._24 = relocate(_04[handle]._1C[i]._24, layout);
                }
            }
        }
    }
    if (_04[handle]._20 != NULL) {
        _04[handle]._20 = relocate(_04[handle]._20, layout);
        if (isFirstUse) {
            for (i = 0; i < _04[handle]._A; i++) {
                _04[handle]._20[i] = relocate(_04[handle]._20[i], layout);
                GStexture *texture = _04[handle]._20[i];
                for (u32 j = 0; j < texture->mMipmapCount; j++) {
                    texture->mMipmaps[j] = relocate(texture->mMipmaps[j], texture);
                }
                if (texture->mTlutData != NULL) {
                    texture->mTlutData = relocate(texture->mTlutData, texture);
                }
                texture = fn_8023D6CC(texture);
                if (GSrender::sInstance->get_7a() && texture != NULL) {
                    GXTexFilter magFilter =
                        texture->mMagFilter < GX_NEAR_MIP_NEAR ? GX_NEAR_MIP_NEAR : texture->mMagFilter;
                    GXTexFilter minFilter =
                        texture->mMinFilter < GX_NEAR_MIP_NEAR ? GX_NEAR_MIP_NEAR : texture->mMinFilter;
                    fn_8023E3C8(texture, minFilter, magFilter, texture->mFilterFlags);
                }
                _04[handle]._20[i] = texture;
            }
        }
    }

    _0C[handle]._0 = callback0;
    _0C[handle]._4 = callback1;
    _0C[handle]._8 = callback2;
    _08[handle]._06 = 0;
    for (s32 i = 0; i < 8; i++) {
        _08[handle]._68[i] = 0;
    }
    Unk80250F18_08 *instance = &_08[handle];
    instance->_20 = color >> 24;
    instance->_21 = color >> 16;
    instance->_22 = color >> 8;
    instance->_23 = color;
    _08[handle]._24 = 0.0f;
    _08[handle]._28 = 0.0f;
    _08[handle]._2C = 1.0f;
    _08[handle]._30 = 1.0f;
    _08[handle]._34 = 0.0f;
    _08[handle]._9F = arg5;
    _08[handle]._08 = 0;
    _08[handle]._0C = 0.0f;
    _08[handle]._10 = 0xFFFF;
    _08[handle]._14 = 0.0f;
    _08[handle]._12 = 0;
    _08[handle]._9C = 0;
    _08[handle]._94 = NULL;
    _08[handle]._07 = 1;
    if (arg6) {
        fn_80253A74(handle, 0, 0);
    }
    return handle;
}

// TODO Name: relocates a node and its children
void Unk80250F18::fn_802519F4(Unk802519F4 *node, Unk80250F18_04 *layout) {
    if (node->_8 != NULL && (u32)node->_8 < 0x80000000) {
        node->_8 = relocate(node->_8, layout);
    }
    if (node->_C != NULL && (u32)node->_C < 0x80000000) {
        node->_C = relocate(node->_C, layout);
    }
    if (node->_10 != NULL && (u32)node->_10 < 0x80000000) {
        node->_10 = relocate(node->_10, layout);
    }
    for (u16 i = 0; i < node->_6; i++) {
        fn_802519F4(&node->_10[i], layout);
    }
}

// TODO Name: sets state 2 on a layout, which fn_80251CC8 and fn_80253124 do not tell from 0
void Unk80250F18::fn_80251AD4(u32 handle) {
    if (handle < _00) {
        _08[handle]._06 = 2;
    }
}

// TODO Name: frees a layout and its handle
void Unk80250F18::fn_80251AF8(s16 handle) {
    if (handle < 0 || handle >= _00) {
        return;
    }
    if (_08[handle]._04 == -1) {
        return;
    }
    _08[handle]._04 = -1;
    if (_08[handle]._A4 != NULL) {
        fn_80250360(_08[handle]._A4);
        _08[handle]._A4 = NULL;
    }
    _08[handle]._1E = 0;
    if (_04[handle]._20 != NULL) {
        for (u16 i = 0; i < _04[handle]._A; i++) {
            _04[handle]._20[i]->fn_8023E2D0();
        }
    }
    for (u16 i = 0; i < _00; i++) {
        if (handle == _10[i]) {
            for (; i < _00 - 1; i++) {
                _10[i] = _10[i + 1];
            }
            _10[_00 - 1] = -1;
            break;
        }
    }
    for (u16 i = 0; i < _1C; i++) {
        if (handle == _18[i]._00) {
            _18[i]._00 = 0x68;
        }
    }
    if (_08[handle]._A0 && _08[handle]._00 != NULL && _08[handle]._00->_0 == 4) {
        GSmem::free(_08[handle]._00);
    }
}

static inline void scaleBy(GSmtx &mtx, f32 x, f32 y, f32 z) {
    MTXScaleApply(mtx, mtx, x, y, z);
}

static inline void translateBy(GSmtx &mtx, f32 x, f32 y, f32 z) {
    MTXTransApply(mtx, mtx, x, y, z);
}

static inline void copyColumn(const GSmtx &mtx, s32 column, GSvec &result) {
    result.x = mtx(0, column);
    result.y = mtx(1, column);
    result.z = mtx(2, column);
}

static inline void rotateZ(GSmtx &mtx, f32 angle) {
    GSmtx rotation;
    rotation.setRotRad('Z', angle);
    mtx.preConcat(rotation);
}

// TODO Name: advances the layouts and fills the draw list; returns whether a layout in use has _A1 set
bool Unk80250F18::fn_80251CC8(f32 deltaTime) {
    bool result = false;
    GSmtx identity;
    MTXIdentity(identity);
    for (u16 i = 0; i < _00; i++) {
        if (_08[i]._04 == -1) {
            continue;
        }
        if (_0C[i]._0 != NULL) {
            _0C[i]._0(i);
        }
        if (_08[i]._06 == 3) {
            fn_80251AF8(_08[i]._04);
            continue;
        }
        if (!_08[i]._9F) {
            continue;
        }
        if (_08[i]._A1) {
            result = true;
        }
        if (_08[i]._08 != 0xFFFFFFFF) {
            _08[i]._08++;
        }
        _08[i]._0C += deltaTime;
        switch (_08[i]._12) {
            case 0: break;
            case 1:
                _08[i]._14 = 0.0f;
                _08[i]._12 = 2;
                _08[i]._9E = 0;
                break;
            case 2:
                if (_08[i]._1E & 0xF) {
                    if (_08[i]._1E & 1) {
                        _08[i]._14 += deltaTime / 8.0f;
                    } else if (_08[i]._1E & 2) {
                        _08[i]._14 += 2.0f * deltaTime;
                    } else if (_08[i]._1E & 4) {
                        _08[i]._14 += 4.0f * deltaTime;
                    } else {
                        _08[i]._14 += 8.0f * deltaTime;
                    }
                } else {
                    _08[i]._14 += deltaTime;
                }
                if (_08[i]._14 >= _08[i]._18) {
                    if (_08[i]._1C & 0x8000) {
                        _08[i]._14 -= _08[i]._18;
                    } else {
                        _08[i]._14 = _08[i]._18;
                        _08[i]._12 = 3;
                    }
                }
                break;
            case 3: _08[i]._14 = _08[i]._18; break;
        }

        MTXIdentity(_08[i]._38);
        GSmtx scale;
        MTXIdentity(scale);
        GSmtx rotation;
        MTXIdentity(rotation);
        scaleBy(scale, _08[i]._2C, _08[i]._30, 1.0f);
        rotateZ(rotation, _08[i]._34);
        MTXConcat(rotation, scale, _08[i]._38);
        translateBy(_08[i]._38, _08[i]._24, _08[i]._28, 0.0f);
        fn_802520C4(i, _04[i]._10, _08[i]._10, identity, _08[i]._14);
    }

    if (_24 != NULL) {
        _24(deltaTime);
    }
    for (u16 i = 0; i < 32; i++) {
        if (_12C[i] && _2C[i] != NULL) {
            _2C[i](deltaTime);
        }
    }
    if (_14C != NULL) {
        _14C(deltaTime);
    }
    return result;
}

// The flags of a node, tested by fn_802520C4.
enum {
    NODE_FLAG_SCALE          = 1 << 0,
    NODE_FLAG_ROTATE         = 1 << 1,
    NODE_FLAG_TRANSLATE      = 1 << 2,
    NODE_FLAG_CONCAT_PARENT  = 1 << 3,
    NODE_FLAG_SCALE_PIVOT    = 1 << 4,
    NODE_FLAG_ROTATE_PIVOT   = 1 << 5,
    NODE_FLAG_SCALE_ELEMENTS = 1 << 6
};

// TODO Name: applies the animation to a node, then adds its elements and those of its children to the draw list
void Unk80250F18::fn_802520C4(s32 handle, Unk802519F4 *node, u16 animation, GSmtx parent, f32 time) {
    u16 i;
    u16 j;
    Unk8025402C element;
    Unk8025402C *elementPointer;
    u16 channelsIndex;
    GSmtx transform;
    GSmtx pivotScale;
    GSmtx scalePivot;
    GSmtx inverseScalePivot;
    GSmtx scale;
    GSmtx pivotRotation;
    GSmtx rotationPivot;
    GSmtx inverseRotationPivot;
    GSmtx rotation;
    GSmtx world;
    GSvec translation;
    channelsIndex = 0xFFFF;
    elementPointer = &element;
    translation.x = node->_20;
    translation.y = node->_24;
    if (node->_8 != NULL && animation < _04[handle]._0E) {
        channelsIndex = node->_8[animation];
        if (!_08[handle]._9E) {
            _08[handle]._9E = 1;
            _08[handle]._18 = _04[handle]._18[animation]._0;
            _08[handle]._1C = _04[handle]._18[animation]._4;
        }
        for (j = 0; j < _04[handle]._14[channelsIndex]._A; j++) {
            GSchannelData *channel = &_04[handle]._14[channelsIndex]._C[j];
            switch (channel->mChannel) {
                case 0:
                    switch (channel->mComponent) {
                        case 1: fn_801E10C0(channel, time, &translation.x); break;
                        case 2: fn_801E10C0(channel, time, &translation.y); break;
                        case 3: {
                            u8 value;
                            fn_801E1504(channel, time, &value);
                            node->_1C = value;
                            break;
                        }
                    }
                    break;
                case 1:
                    if (channel->mComponent == 3) {
                        f32 value;
                        fn_801E10C0(channel, time, &value);
                        node->_28 = value;
                    }
                    break;
                case 2:
                    switch (channel->mComponent) {
                        case 1: {
                            f32 value;
                            fn_801E10C0(channel, time, &value);
                            node->_2C = value;
                            break;
                        }
                        case 2: {
                            f32 value;
                            fn_801E10C0(channel, time, &value);
                            node->_30 = value;
                            break;
                        }
                    }
                    break;
            }
        }
    }

    MTXIdentity(scale);
    MTXIdentity(rotation);
    if (node->_94 & NODE_FLAG_SCALE) {
        if (node->_94 & NODE_FLAG_SCALE_PIVOT) {
            MTXIdentity(pivotScale);
            MTXIdentity(scalePivot);
            translateBy(scalePivot, node->_14, node->_18, 0.0f);
            MTXInverse(scalePivot, inverseScalePivot);
            scaleBy(pivotScale, node->_2C, node->_30, 1.0f);
            MTXConcat(inverseScalePivot, pivotScale, transform);
            MTXConcat(transform, scalePivot, scale);
        } else {
            scaleBy(scale, node->_2C, node->_30, 1.0f);
        }
    }
    if (node->_94 & NODE_FLAG_ROTATE) {
        if (node->_94 & NODE_FLAG_ROTATE_PIVOT) {
            MTXIdentity(pivotRotation);
            MTXIdentity(rotationPivot);
            translateBy(rotationPivot, node->_14, node->_18, 0.0f);
            MTXInverse(rotationPivot, inverseRotationPivot);
            rotateZ(pivotRotation, node->_28);
            MTXConcat(inverseRotationPivot, pivotRotation, transform);
            MTXConcat(transform, rotationPivot, rotation);
        } else {
            rotateZ(rotation, node->_28);
        }
    }
    MTXConcat(rotation, scale, transform);
    if (node->_94 & NODE_FLAG_TRANSLATE) {
        translateBy(transform, translation.x, translation.y, 0.0f);
    }
    if (node->_94 & NODE_FLAG_CONCAT_PARENT) {
        MTXConcat(parent, transform, transform);
    }

    for (i = 0; i < node->_4; i++) {
        _08[handle]._9C = node->_0;
        _08[handle]._94 = NULL;
        _08[handle]._98 = -1;
        _08[handle]._88._0 = NULL;
        _08[handle]._88._8 = 0;
        _08[handle]._88._A = 0;
        _08[handle]._88._9 = 0;
        const Unk8025402C &source = _04[handle]._1C[node->_C[i]];
        GScolor<u8> &color = _08[handle]._88._4;
        color.r = source._2;
        color.g = source._3;
        color.b = source._4;
        color.a = source._5;
        element = _04[handle]._1C[node->_C[i]];
        if (node->_8 != NULL && channelsIndex != 0xFFFF) {
            for (j = 0; j < _04[handle]._14[channelsIndex]._10; j++) {
                GSchannelData *channel = &_04[handle]._14[channelsIndex]._14[j];
                switch (channel->mChannel) {
                    case 20:
                        switch (channel->mComponent) {
                            case 1: {
                                f32 value;
                                fn_801E10C0(channel, time, &value);
                                element._C = value;
                                break;
                            }
                            case 2: {
                                f32 value;
                                fn_801E10C0(channel, time, &value);
                                element._10 = value;
                                break;
                            }
                        }
                        break;
                    case 21: {
                        f32 value;
                        fn_801E10C0(channel, time, &value);
                        element._14 = value;
                        break;
                    }
                    case 22:
                        switch (channel->mComponent) {
                            case 1: {
                                f32 value;
                                fn_801E10C0(channel, time, &value);
                                element._18 = value;
                                break;
                            }
                            case 2: {
                                f32 value;
                                fn_801E10C0(channel, time, &value);
                                element._1C = value;
                                break;
                            }
                        }
                        break;
                    case 24: {
                        u8 value;
                        fn_801E1504(channel, time, &value);
                        switch (channel->mComponent) {
                            case 1: element._2 = value; break;
                            case 2: element._3 = value; break;
                            case 3: element._4 = value; break;
                            case 4: element._5 = value; break;
                        }
                        break;
                    }
                }
            }
        }
        if (_0C[handle]._4 != NULL) {
            _0C[handle]._4(handle, elementPointer);
        }

        Unk802540F8_38 positions;
        Unk802540F8_38 corners;
        if (!(element._A & 0x8000)) {
            corners._00 = corners._0C = element._24[0];
            corners._10 = corners._14 = element._24[1];
            corners._04 = corners._08 = element._24[0] + element._24[2];
            corners._18 = corners._1C = element._24[1] - element._24[3];
        } else {
            corners._00 = element._24[0];
            corners._04 = element._24[2];
            corners._08 = element._24[4];
            corners._0C = element._24[6];
            corners._10 = element._24[1];
            corners._14 = element._24[3];
            corners._18 = element._24[5];
            corners._1C = element._24[7];
        }
        MTXConcat(_08[handle]._38, transform, world);
        if (node->_94 & NODE_FLAG_SCALE_ELEMENTS) {
            GSvec scales;
            scales.x = VECMag((Vec *)world.mMatrix[0]);
            scales.y = VECMag((Vec *)world.mMatrix[1]);
            scales.z = VECMag((Vec *)world.mMatrix[2]);
            GSvec origin = world.getTrans();
            positions._00 = origin.x + corners._00 * scales.x;
            positions._10 = origin.y + corners._10 * scales.y;
            positions._04 = origin.x + corners._04 * scales.x;
            positions._14 = origin.y + corners._14 * scales.y;
            positions._08 = origin.x + corners._08 * scales.x;
            positions._18 = origin.y + corners._18 * scales.y;
            positions._0C = origin.x + corners._0C * scales.x;
            positions._1C = origin.y + corners._1C * scales.y;
        } else {
            GSvec axisX;
            GSvec axisY;
            GSvec origin;
            copyColumn(world, 3, origin);
            copyColumn(world, 0, axisX);
            copyColumn(world, 1, axisY);
            positions._00 = origin.x + (corners._00 * axisX.x + corners._10 * axisY.x);
            positions._10 = origin.y + (corners._00 * axisX.y + corners._10 * axisY.y);
            positions._04 = origin.x + (corners._04 * axisX.x + corners._14 * axisY.x);
            positions._14 = origin.y + (corners._04 * axisX.y + corners._14 * axisY.y);
            positions._08 = origin.x + (corners._08 * axisX.x + corners._18 * axisY.x);
            positions._18 = origin.y + (corners._08 * axisX.y + corners._18 * axisY.y);
            positions._0C = origin.x + (corners._0C * axisX.x + corners._1C * axisY.x);
            positions._1C = origin.y + (corners._0C * axisX.y + corners._1C * axisY.y);
        }
        for (s32 j = 0; j < 4; j++) {
            positions[j + 4] = -positions[j + 4];
        }
        for (s32 j = 0; j < 4; j++) {
            positions[j] += 320.0f;
        }
        for (s32 j = 0; j < 4; j++) {
            positions[j + 4] += 240.0f;
        }
        fn_80252BE4(handle, node, elementPointer, &positions);
    }
    for (i = 0; i < node->_6; i++) {
        fn_802520C4(handle, &node->_10[i], animation, transform, time);
    }
}

// TODO Name: adds an element to the draw list
void Unk80250F18::fn_80252BE4(s32 handle, Unk802519F4 *node, Unk8025402C *element, Unk802540F8_38 *positions) {
    if (_1C == _20) {
        return;
    }
    _18[_1C]._00 = handle;
    _18[_1C]._02 = node->_0;
    _18[_1C]._04 = element->_0;
    _18[_1C]._06 = node->_1C;
    _18[_1C]._0c = *element;
    _18[_1C]._08 = _08[handle]._98;
    _18[_1C]._38Corners = *positions;
    _18[_1C]._84 = _08[handle]._94;
    _18[_1C]._88 = 0;
    memcpy(&_18[_1C]._78, &_08[handle]._88, sizeof(Unk80250F18_88));
    if (element->_8 != -1 || _18[_1C]._84 != NULL) {
        if (element->_20 == NULL) {
            _18[_1C]._58._00 = 0.0f;
            _18[_1C]._58._08 = 1.0f;
            _18[_1C]._58._10 = 1.0f;
            _18[_1C]._58._18 = 0.0f;
            _18[_1C]._58._04 = 0.0f;
            _18[_1C]._58._0C = 0.0f;
            _18[_1C]._58._14 = 1.0f;
            _18[_1C]._58._1C = 1.0f;
        } else {
            _18[_1C]._58 = *element->_20;
        }

        Unk802540F8_38 *texCoords = &_18[_1C]._58;
        GSmtx transform;
        MTXIdentity(transform);
        // The texture rotates about its center.
        if (element->_A & 2) {
            GSmtx rotation;
            MTXIdentity(rotation);
            GSmtx pivot;
            MTXIdentity(pivot);
            translateBy(pivot, 0.5f, 0.5f, 0.0f);
            GSmtx inversePivot;
            MTXInverse(pivot, inversePivot);
            rotateZ(rotation, element->_14);
            GSmtx pivotRotation;
            MTXConcat(pivot, rotation, pivotRotation);
            MTXConcat(pivotRotation, inversePivot, transform);
        }
        if (element->_A & 1) {
            GSmtx scale;
            MTXIdentity(scale);
            scaleBy(scale, element->_18, element->_1C, 1.0f);
            transform.preConcat(scale);
        }
        if (element->_A & 4) {
            translateBy(transform, element->_C, element->_10, 0.0f);
        }
        GSvec axisX;
        GSvec axisY;
        GSvec origin;
        copyColumn(transform, 3, origin);
        copyColumn(transform, 0, axisX);
        copyColumn(transform, 1, axisY);
        for (s32 i = 0; i < 4; i++) {
            f32 x = (*texCoords)[i * 2];
            f32 y = (*texCoords)[i * 2 + 1];
            (*texCoords)[i * 2] = origin.x + (x * axisX.x + y * axisY.x);
            (*texCoords)[i * 2 + 1] = origin.y + (x * axisX.y + y * axisY.y);
        }
    }
    _1C++;
}

// TODO Name: draws the elements of the layouts whose _A1 is arg0, of layers 0 to 2 or, when arg1 is set, of layer 3
void Unk80250F18::fn_80253124(bool arg0, bool arg1) {
    u16 i;
    u16 j;
    u16 order;
    u16 layer;
    u16 endLayer;
    if (arg1) {
        layer = 3;
        endLayer = 4;
    } else {
        layer = 0;
        endLayer = 3;
    }
    for (; layer < endLayer; layer++) {
        for (i = 0; i < _00; i++) {
            if (_10[i] == -1) {
                continue;
            }
            if (_08[_10[i]]._04 == -1 || !_08[_10[i]]._9F || layer != _08[_10[i]]._07 || _08[_10[i]]._06 == 3 ||
                arg0 != _08[_10[i]]._A1) {
                continue;
            }
            for (order = 0; order < 32; order++) {
                for (j = 0; j < _1C; j++) {
                    if (_18[j]._00 != _10[i] || order != _18[j]._06) {
                        continue;
                    }
                    if (_18[j]._0c._8 != -1) {
                        _18[j]._84 = _04[_18[j]._00]._20[_18[j]._0c._8];
                    }
                    if (_0C[_18[j]._00]._8 != NULL) {
                        _0C[_18[j]._00]._8(_18[j]._00, &_18[j]);
                    }
                    if (_18[j]._08 == -1) {
                        s16 textureIndex = _18[j]._0c._8;
                        if (textureIndex != -1 || _18[j]._84 != NULL) {
                            Unk802540F8_38 positions = _18[j]._38Corners;
                            Unk802540F8_38 texCoords = _18[j]._58;
                            const Unk8025402C &source = _18[j]._0c;
                            GScolor<u8> color;
                            color.r = source._2;
                            color.g = source._3;
                            color.b = source._4;
                            color.a = source._5;
                            GStexture *texture;
                            if (textureIndex != -1) {
                                texture = _04[_18[j]._00]._20[textureIndex];
                            } else {
                                texture = _18[j]._84;
                            }
                            GSrender::sInstance->setCullMode(GX_CULL_BACK);
                            GSrender::sInstance->setBlend(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA);
                            GSrender::sInstance->setEfbUpdate(true, true, false);
                            GSrender::sInstance->setAlphaCompare(true, GX_ALWAYS, 0);
                            GSrender::sInstance->setZCompare(false, GX_LEQUAL);
                            fn_802380BC(GSrender::sInstance, _14);
                            GSrender::sInstance->setPrimitiveType(GX_QUADS);
                            GSrender::sInstance->setTexture(0, texture);
                            color.r = color.r * _08[_18[j]._00]._20 / 255;
                            color.g = color.g * _08[_18[j]._00]._21 / 255;
                            color.b = color.b * _08[_18[j]._00]._22 / 255;
                            color.a = color.a * _08[_18[j]._00]._23 / 255;
                            GSrender::sInstance->fn_8023352C(4);
                            GXPosition2f32(positions._00, positions._10);
                            GXColor1u32(*(u32 *)&color);
                            GXTexCoord2f32(texCoords._00, texCoords._04);
                            GXPosition2f32(positions._04, positions._14);
                            GXColor1u32(*(u32 *)&color);
                            GXTexCoord2f32(texCoords._08, texCoords._0C);
                            GXPosition2f32(positions._08, positions._18);
                            GXColor1u32(*(u32 *)&color);
                            GXTexCoord2f32(texCoords._10, texCoords._14);
                            GXPosition2f32(positions._0C, positions._1C);
                            GXColor1u32(*(u32 *)&color);
                            GXTexCoord2f32(texCoords._18, texCoords._1C);
                            GSrender::sInstance->fn_80233580();
                        }
                    } else if (_18[j]._08 != 0xFFFFFFFE) {
                        u32 alpha = _18[j]._0c._5 * _08[_18[j]._00]._23;
                        fn_80250134(_18[j]._08,
                                    _18[j]._38Corners._00,
                                    _18[j]._38Corners._10,
                                    _18[j]._38Corners._04 - _18[j]._38Corners._00,
                                    _18[j]._38Corners._18 - _18[j]._38Corners._10,
                                    0xFFFFFF00 | (u8)(alpha / 255));
                    } else {
                        s32 x;
                        s32 y;
                        if (_18[j]._78._9 & 0x80) {
                            x = _18[j]._38Corners._00 + (_18[j]._38Corners._04 - _18[j]._38Corners._00) / 2.0f;
                            y = _18[j]._38Corners._10 + (_18[j]._38Corners._18 - _18[j]._38Corners._10) / 2.0f;
                        } else if (_18[j]._78._A & 1) {
                            x = _18[j]._38Corners._00;
                            y = _18[j]._38Corners._10;
                            s32 width = (s16)(_18[j]._38Corners._04 - _18[j]._38Corners._00);
                            s32 textWidth;
                            if (_18[j]._78._8 == 0) {
                                textWidth = fn_80250560(_18[j]._78._0,
                                                        (_18[j]._38Corners._18 - _18[j]._38Corners._10) / 160.0f);
                            } else {
                                textWidth = fn_80250560(_18[j]._78._0, _18[j]._78._8 / 100.0f);
                            }
                            x += (s16)(width - textWidth);
                        } else {
                            x = _18[j]._38Corners._00;
                            y = _18[j]._38Corners._10;
                        }
                        if (_18[j]._78._8 == 0) {
                            fn_80250420(_18[j]._78._0,
                                        x,
                                        y,
                                        _18[j]._78._4,
                                        (_18[j]._38Corners._18 - _18[j]._38Corners._10) / 160.0f,
                                        _18[j]._78._9);
                        } else {
                            fn_80250420(_18[j]._78._0, x, y, _18[j]._78._4, _18[j]._78._8 / 100.0f, _18[j]._78._9);
                        }
                    }
                    if (_18[j]._88 & 1) {
                        _0C[_18[j]._00]._8(_18[j]._00 | 0x8000, &_18[j]);
                    }
                }
            }
        }
    }

    if (arg0) {
        return;
    }
    if (arg1) {
        fn_80250F58(true);
        return;
    }
    if (_28 != NULL) {
        _28();
    }
    for (u16 i = 0; i < 32; i++) {
        if (_12C[i] && _AC[i] != NULL) {
            _AC[i]();
        }
    }
    if (_150 != NULL) {
        _150();
    }
}

// TODO Name: starts animation arg1 of a layout at speed arg2
void Unk80250F18::fn_80253A74(s32 handle, u32 arg1, u32 arg2) {
    if (_04[handle]._0E <= arg1) {
        return;
    }
    _08[handle]._10 = arg1;
    _08[handle]._12 = 1;
    _08[handle]._1E = arg2;
}

// TODO Name: returns the state of the animation of a layout, or 0 for a handle out of range
u16 Unk80250F18::fn_80253ABC(s16 handle) {
    if (handle < 0 || handle >= _00) {
        return 0;
    }
    return _08[handle]._12;
}

// TODO Name: returns the animation of a layout, or 0xFFFF for a handle out of range
u16 Unk80250F18::fn_80253AEC(s16 handle) {
    if (handle < 0 || handle >= _00) {
        return 0xFFFF;
    }
    return _08[handle]._10;
}

// TODO Name: sets the callbacks called first after the layouts are advanced and drawn
void Unk80250F18::fn_80253B20(Unk80253F6CCallback0 callback0, Unk80253F6CCallback1 callback1) {
    _24 = callback0;
    _28 = callback1;
}

// TODO Name: stores two callbacks in a free entry (index -1) or in the given entry, and returns the entry; -1 when
// full, -2 for an unused entry, -3 for a bad index
s32 Unk80250F18::fn_80253B2C(Unk80253F6CCallback0 callback0, Unk80253F6CCallback1 callback1, s32 index) {
    if (index == -1) {
        for (s32 i = 0; i < 32; i++) {
            if (_12C[i] == 0) {
                _2C[i] = callback0;
                _AC[i] = callback1;
                _12C[i] = 1;
                return i;
            }
        }
        return -1;
    }
    if (index < 0 || index >= 32) {
        return -3;
    }
    if (_12C[index] != 0) {
        _2C[index] = callback0;
        _AC[index] = callback1;
        return index;
    }
    return -2;
}

// TODO Name: frees an entry of fn_80253B2C
void Unk80250F18::fn_80253BC8(s32 index) {
    if (index < 0 || index >= 32) {
        return;
    }
    _2C[index] = NULL;
    _AC[index] = NULL;
    _12C[index] = 0;
}

// TODO Name: sets the callbacks called last after the layouts are advanced and drawn
void Unk80250F18::fn_80253BFC(Unk80253F6CCallback0 callback0, Unk80253F6CCallback1 callback1) {
    _14C = callback0;
    _150 = callback1;
}

// TODO Name: sets the callback that fn_80253D2C calls once layer 3 is drawn
void Unk80250F18::fn_80253C08(Unk80250F18Callback callback) {
    _154 = callback;
}

// TODO Name: called by fn_80253D2C once layer 3 is drawn
void Unk80250F18::fn_80253C10() {
    if (_154 != NULL) {
        _154(this);
    }
}

// TODO Name: allocates the tables for the given number of handles
void fn_80253C28(u16 count) {
    lbl_804FDAB0.fn_80250FF8(count);
}

// TODO Name: adds a layout; returns its handle or -1
s16 fn_80253C38(void *layout,
                Unk80253C38Callback0 callback0,
                Unk80253C38Callback1 callback1,
                Unk80253C38Callback2 callback2,
                u32 color,
                u8 arg5,
                BOOL arg6,
                u8 arg7) {
    return lbl_804FDAB0.fn_80251268((Unk80250F18_04 *)layout, callback0, callback1, callback2, color, arg5, arg6, arg7);
}

// TODO Name: sets state 2 on a layout, which the update and the drawing do not tell from 0
void fn_80253CBC(u32 handle) {
    lbl_804FDAB0.fn_80251AD4(handle);
}

// TODO Name: frees a layout
void fn_80253CCC(u16 handle) {
    lbl_804FDAB0.fn_80251AF8(handle);
}

// TODO Name: advances the layouts
bool fn_80253CE0(f32 deltaTime) {
    bool result = lbl_804FDAB0.fn_80251CC8(deltaTime);
    fn_80253D98(deltaTime);
    return result;
}

// TODO Name: draws the layouts whose _A1 is arg0; when it is false, also those of layer 3
void fn_80253D2C(bool arg0) {
    lbl_804FDAB0.fn_80253124(arg0, false);
    if (!arg0) {
        fn_802502BC();
        fn_80253D9C();
        lbl_804FDAB0.fn_80253124(arg0, true);
        lbl_804FDAB0.fn_80253C10();
    }
}

// TODO Name: called by fn_80253CE0 after the layouts are advanced
void fn_80253D98(f32 deltaTime) {}

// TODO Name: called by fn_80253D2C between layers 0 to 2 and layer 3
void fn_80253D9C() {}

// TODO Name: sets the callback that fn_80253D2C calls once layer 3 is drawn
void fn_80253DA0(Unk80250F18Callback callback) {
    lbl_804FDAB0.fn_80253C08(callback);
}

// TODO Name: starts an animation of a layout
void fn_80253DB0(s16 handle, u32 arg1, u32 arg2) {
    lbl_804FDAB0.fn_80253A74(handle, arg1, arg2);
}

// TODO Name: returns the state of the animation of a layout
u16 fn_80253DD0(s16 handle) {
    return lbl_804FDAB0.fn_80253ABC(handle);
}

// TODO Name: returns the animation of a layout
u16 fn_80253DE0(s16 handle) {
    return lbl_804FDAB0.fn_80253AEC(handle);
}

// TODO Name: sets value arg1 of a layout
void fn_80253DF0(s16 handle, u32 arg1, u32 arg2) {
    fn_80254260(&lbl_804FDAB0, handle, arg1, arg2);
}

// TODO Name: sets value arg1 of a layout, for the ids of the f32 values
void fn_80253E10(s16 handle, u32 arg1, f32 arg2) {
    // fn_80254260 takes the f32 values in the bits of a u32.
    fn_80254260(&lbl_804FDAB0, handle, arg1, *(u32 *)&arg2);
}

// TODO Name: reads value arg1 of a layout
void fn_80253E4C(s16 handle, u32 arg1, void *value) {
    fn_80254334(&lbl_804FDAB0, handle, arg1, (u32 *)value);
}

// TODO Name: reads value arg1 of a layout, for the ids of the f32 values
void fn_80253E6C(s16 handle, u32 arg1, f32 *value) {
    // fn_80254334 returns the f32 values in the bits of a u32.
    fn_80254334(&lbl_804FDAB0, handle, arg1, (u32 *)value);
}

// TODO Name: reads value arg2 of an element, for the second callback of a layout
void fn_80253E8C(s16 handle, const Unk8025402C *element, s32 arg2, void *value) {
    lbl_804FDAB0.fn_8025402C(handle, element, arg2, value);
}

// TODO Name: sets value arg2 of an element, for the second callback of a layout
void fn_80253EB4(s16 handle, Unk8025402C *element, s32 arg2, u32 value) {
    lbl_804FDAB0.fn_80254080(handle, element, arg2, value);
}

// TODO Name: reads value arg2 of an element, for the third callback of a layout
void fn_80253EDC(s16 handle, Unk802540F8 *element, s32 arg2, void *value) {
    lbl_804FDAB0.fn_802540F8(handle, element, arg2, value);
}

// TODO Name: sets value arg2 of an element, for the third callback of a layout
void fn_80253F04(s16 handle, Unk802540F8 *element, s32 arg2, void *value) {
    lbl_804FDAB0.fn_80254188(handle, element, arg2, value);
}

// TODO Name: the same as fn_80253F04
void fn_80253F2C(s16 handle, Unk802540F8 *element, s32 arg2, void *value) {
    lbl_804FDAB0.fn_80254188(handle, element, arg2, value);
}

// TODO Name: sets the callbacks called first after the layouts are advanced and drawn
void fn_80253F54(Unk80253F6CCallback0 callback0, Unk80253F6CCallback1 callback1) {
    lbl_804FDAB0.fn_80253B20(callback0, callback1);
}

// TODO Name: adds or replaces a pair of callbacks for each frame; returns its entry, or a negative error
s32 fn_80253F6C(Unk80253F6CCallback0 callback0, Unk80253F6CCallback1 callback1, s32 index) {
    return lbl_804FDAB0.fn_80253B2C(callback0, callback1, index);
}

// TODO Name: removes a pair of callbacks added by fn_80253F6C
void fn_80253F8C(s32 index) {
    lbl_804FDAB0.fn_80253BC8(index);
}

// TODO Name: sets the callbacks called last after the layouts are advanced and drawn
void fn_80253F9C(Unk80253F6CCallback0 callback0, Unk80253F6CCallback1 callback1) {
    lbl_804FDAB0.fn_80253BFC(callback0, callback1);
}
