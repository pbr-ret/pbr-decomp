#pragma once

#include "gs/GSmath.hpp"
#include "gs/GSrender.hpp"
#include "gs/scene/GSmaterial.hpp"
#include "gs/scene/GSnull.hpp"

#include <revolution.h>

struct GSmodelData;
struct GSmodelNodeData;
class GSmesh;
class GSobject;
class _UnkClass8023C09C;

// TODO(samm) Move?
void fn_801EE044();

// size: 0x10
struct Unk801EFD3C {
    // GSposNrm or GSposNbt, as _4
    /* 0x0 */ void *_0;
    // GSposNrm or GSposNbt, see _UnkModelStruct_1::_1a
    /* 0x4 */ void *_4;
    /* 0x8 */ GScolor<u8> *mVertexColors;
    /* 0xC */ _UnkModelData_2 *_c;
};

// size: 0x1C
struct _UnkModelStruct_1 {
    /* 0x00 */ GSmodelData *mModelData;
    /* 0x04 */ Unk801EFD3C _4;
    /* 0x14 */ u32 _14;
    /* 0x18 */ u8 _pad_18[0x2];
    // Whether the vertices are GSposNbt rather than GSposNrm
    /* 0x1A */ bool _1a;
    /* 0x1B */ bool _1b;

    _UnkModelStruct_1(GSmodelData *modelData);
    ~_UnkModelStruct_1();

    void fn_801EE89C(Unk801EFD3C *buffers, GSobject *object);
    void fn_801EEB38(Unk801EFD3C *buffers, GSobject *object);
    void fn_801EEDD4(Unk801EFD3C *buffers, f32 scale);
    void fn_801EEEAC(Unk801EFD3C *buffers, f32 scale);
    void fn_801EEF84(const GSmtx &mtx,
                     Unk801EFD3C *buffers,
                     const GSvec *origin,
                     const GSvec *axis,
                     const GSvec *rotAxis,
                     f32 length,
                     f32 angle);
    void fn_801EF1D4(const GSmtx &mtx,
                     Unk801EFD3C *buffers,
                     const GSvec *origin,
                     const GSvec *axis,
                     const GSvec *rotAxis,
                     f32 length,
                     f32 angle);
    void fn_801EF448();
    void fn_801EF4E8();
    void fn_801EF58C();
    void fn_801EF644();
    void fn_801EF75C();
    void fn_801EF824();
    void fn_801EF890(GSobject *object);
    void fn_801EF8CC(GSobject *object,
                     const GSmtx &mtx,
                     const GSvec *origin,
                     const GSvec *axis,
                     const GSvec *rotAxis,
                     f32 length,
                     f32 angle);
    void fn_801EFA54(f32 scale);
    void fn_801EFA6C();
    void fn_801EFBE4(_UnkClass8023C09C *arg0, bool arg1);

    void waitDrawDone() {
        if (_1b && _14) {
            GSrender::sInstance->fn_8023B88C(_14);
            _14 = 0;
        }
    }
};

// size: >= 0x20
struct Unk801F0098 {
    /* 0x00 */ u8 _unk0[0x1c];
    /* 0x1C */ GSmodelData *mModelData;
};

// Size: 0x18c
class GSmodel : public GSnull {
private:
    /* 0x104 */ u32 _104;
    /* 0x108 */ GSboundingBox mBoundingBox;
    /* 0x124 */ GSvec mCenter;
    /* 0x130 */ f32 _130;
    /* 0x134 */ GScolor<u8> _134;
    // _138 to _160 are the origin, axis, rotation axis, length and angle
    // passed to _UnkModelStruct_1::fn_801EF8CC
    /* 0x138 */ GSvec _138;
    /* 0x144 */ GSvec _144;
    /* 0x150 */ f32 _150;
    /* 0x154 */ GSvec _154;
    /* 0x160 */ f32 _160;
    /* 0x164 */ GSmodelData *mModelData;
    /* 0x168 */ GSmtx *_168;
    /* 0x16C */ _UnkModelStruct_1 _16c;
    /* 0x188 */ GSmesh *mFirstMesh;

public:
    GSmodel(GSobject *parentObject, GSmodelNodeData *data);
    GSmodel(Unk801F0098 *data);

    /* 0x08 */ virtual ~GSmodel();
    /* 0x0C */ virtual void update(f32 deltaTime);
    /* 0x10 */ virtual void initTransform(bool recursive);

    bool fn_801F06E4(GScamera *camera);
    bool fn_801F0B50(GScamera *camera);
    bool fn_801F0B7C(GScamera *camera, bool arg1);
    bool fn_801F0FD8(GScamera *camera, bool arg1);
    bool fn_801F113C(GScamera *camera);
    bool fn_801F134C(GScamera *camera);
    void fn_801F15EC(u16 animId, u32 arg1, f32 arg2);
    f32 fn_801F19A8(const GSvec *point, const GSvec *dir) const;

    // TODO(samm) Name
    bool checkUnkFlag(u16 flag) const {
        return (_104 & flag) == flag;
    }

    // TODO(samm) Name
    bool checkDataFlag(u16 flag) const {
        return (mModelData->mFlags & flag) == flag;
    }

    // TODO Name; bit 4 of _104 makes update() call _16c.fn_801EFA54(_130)
    void set_104Bit4(bool enable) {
        if (enable) {
            if (!(_104 & (1 << 4))) {
                _16c.fn_801EF75C();
                _104 |= (1 << 4);
            }
        } else if ((_104 & (1 << 4))) {
            _16c.fn_801EF824();
            _104 &= ~(1 << 4);
        }
    }

    void set_130(f32 value) {
        _130 = value;
    }

    void set_134(const GScolor<u8> &color) {
        _134 = color;
    }

    GSboundingBox *getBoundingBox() {
        return &mBoundingBox;
    }

    GSmesh *getMesh(u16 index) const;
    u16 countMeshes() const;

    static void fn_801F1554(GSanimationObject *animObj, GSchannelData *channel, f32 cursor, bool blend);
};
