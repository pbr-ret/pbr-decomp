#pragma once

#include ".unsorted/8003E854.hpp"
#include ".unsorted/80050324.hpp"
#include "gs/GScolor.hpp"
#include "gs/GSmath.hpp"

#include <revolution.h>

struct GSsceneData;
struct Unk80032E60;
struct Unk8004DF4C;
class GScamera;
class GSeffect;
class GSnull;
class GSobject;
class GSparticle;
class GSscene;
class GStexture;

struct Unk80036F88;

typedef void (*Unk8003C224)(Unk80036F88 *object, u8 arg1, u32 arg2, u32 arg3);

// size: 0x8
struct Unk800375A4 {
    /* 0x0 */ u32 fsysId;
    /* 0x4 */ u32 fileId;
};

// size: 0x2C
struct Unk80037000 {
    /* 0x00 */ u32 _00;
    /* 0x04 */ u32 fsysId;
    /* 0x08 */ u32 fileId;
    /* 0x0C */ GSparticle *_0C[8];
};

// TODO Particles spawned one after the other under the nodes that are near the ground.
// size: 0x2C
struct Unk800370F4 {
    /* 0x00 */ u8 _00;
    // Height below which a node spawns a particle
    /* 0x04 */ f32 _04;
    // Time between two spawns
    /* 0x08 */ f32 _08;
    // Time since the last spawn
    /* 0x0C */ f32 _0C;
    // Index of the next entry of _14 to use
    /* 0x10 */ s32 _10;
    /* 0x14 */ Unk8004DF4C *_14[6];
};

// TODO A texture projected on the object, with its duration and its fades.
// size: 0x34
struct Unk8003C91C {
    // Index that GSobject::fn_801F88EC returned
    /* 0x00 */ u8 _00;
    // Duration
    /* 0x04 */ f32 _04;
    // Duration of the fade out
    /* 0x08 */ f32 _08;
    // Duration of the fade in
    /* 0x0C */ f32 _0C;
    // Time since the start
    /* 0x10 */ f32 _10;
    /* 0x14 */ u8 _14;
    // Scale of the texture coordinates
    /* 0x18 */ GSvec2 _18;
    // Movement of the texture coordinates per update
    /* 0x20 */ GSvec2 _20;
    // Offset of the texture coordinates
    /* 0x28 */ GSvec2 _28;
    /* 0x30 */ f32 _30;
};

// TODO A trainer model.
// size: 0x6D8
struct Unk8003D0C0 {
    // Row of the table lbl_8063CE34._28
    /* 0x000 */ u16 _000;
    /* 0x002 */ s16 _002;
    /* 0x004 */ u8 _004;
    /* 0x005 */ u8 _005;
    /* 0x008 */ Unk8003E910 _008;
};

// size: 0xC
struct Unk8003D304 {
    /* 0x0 */ u16 _0;
    /* 0x2 */ u8 _2[10];
};

// TODO Name; the parameters of ModelBreak
// size: 0x44
struct Unk8002A5C0 {
    /* 0x00 */ bool _00;
    /* 0x01 */ bool _01;
    /* 0x02 */ bool _02;
    /* 0x04 */ f32 _04;
    /* 0x08 */ f32 _08;
    /* 0x0C */ GScolor<u8> _0C;
    /* 0x10 */ GSvec _10;
    /* 0x1C */ GSvec _1C;
    /* 0x28 */ GSvec _28;
    /* 0x34 */ f32 _34;
    /* 0x38 */ GSvec _38;
};

// TODO Name; a Pokemon, a trainer or another model shown in a battle.
// size: 0xDF8
struct Unk80036F88 {
    // Bit 0x1: the object is visible. 0x2 and 0x4: shown in the first and in the second viewport. 0x10: the scene
    // data is ready and fn_800379A8 has to create the scene. 0x80: the scene data belongs to this object instead of
    // the file cache. 0x200 and 0x400: fn_8003D434 and fn_80038530 have to be called. 0x40000: _CAC has to be called.
    // 0x4000, 0x80000, 0x100000 and 0x2000: the states 0 to 3 of fn_8003D4D4 are active.
    /* 0x000 */ u32 _00;
    // x, y and z of _CB4, _CC0 and _CCC, then two that are never started, _C70, and _D64, _D68 and _D6C
    /* 0x004 */ eftseq::AnimNode<f32> _004[15];
    // x, y and z of _CCC
    /* 0x220 */ eftseq::AnimNodeSpring _220[3];
    // _C78
    /* 0x460 */ eftseq::AnimNode<GSvec> _460;
    // _C28
    /* 0x494 */ eftseq::AnimNode<GScolor<f32> > _494;
    // _C38
    /* 0x4D0 */ eftseq::AnimNode<GScolor<f32> > _4D0;
    // 1 for a Pokemon, 2 for a trainer
    /* 0x50C */ u16 _50C;
    /* 0x50E */ u16 _50E;
    // Species, or 999 plus the row of the trainer
    /* 0x510 */ u16 _510;
    /* 0x512 */ u16 _512;
    /* 0x514 */ u16 _514;
    /* 0x516 */ u8 _516;
    // Offsets of the spots of the species 0x147
    /* 0x518 */ u32 _518;
    /* 0x51C */ Unk8003D0C0 _51C;
    /* 0xBF4 */ u16 _BF4;
    /* 0xBF6 */ u8 _BF6;
    /* 0xBF8 */ u16 _BF8;
    /* 0xBFC */ GSsceneData *_BFC;
    /* 0xC00 */ GSscene *_C00;
    // The first object of the scene
    /* 0xC04 */ GSobject *_C04;
    /* 0xC08 */ GSeffect *_C08;
    /* 0xC0C */ GSboundingBox _C0C;
    /* 0xC28 */ GScolor<f32> _C28;
    /* 0xC38 */ GScolor<f32> _C38;
    /* 0xC48 */ u32 _C48;
    /* 0xC4C */ u32 _C4C;
    /* 0xC50 */ u32 _C50;
    /* 0xC54 */ u32 _C54;
    /* 0xC58 */ Unk800375A4 _C58[2];
    // Place on the field; 0x100 stands for the origin
    /* 0xC68 */ u16 _C68;
    // Time until the animation of kind 0x13 starts again; it only starts when its name begins with "tx_"
    /* 0xC6C */ f32 _C6C;
    // Alpha, 0 to 1
    /* 0xC70 */ f32 _C70;
    // Kind of the node that _C78 rotates
    /* 0xC74 */ u32 _C74;
    /* 0xC78 */ GSvec _C78;
    /* 0xC84 */ GSvec _C84;
    // The particles of the states 0 to 3 of fn_8003D4D4
    /* 0xC90 */ GSparticle *_C90[4];
    /* 0xCA0 */ u8 _CA0;
    /* 0xCA4 */ u32 _CA4;
    /* 0xCA8 */ u32 _CA8;
    /* 0xCAC */ Unk8003C224 _CAC;
    // The animations that follow the current one, ended by a negative value
    /* 0xCB0 */ s8 *_CB0;
    // Position
    /* 0xCB4 */ Vec _CB4;
    // Rotation, three angles
    /* 0xCC0 */ Vec _CC0;
    // Scale
    /* 0xCCC */ Vec _CCC;
    /* 0xCD8 */ Unk80037000 _CD8;
    /* 0xD04 */ Unk800370F4 _D04;
    /* 0xD30 */ Unk8003C91C _D30;
    /* 0xD64 */ f32 _D64;
    /* 0xD68 */ f32 _D68;
    /* 0xD6C */ f32 _D6C;
    // The object whose node _D74 carries this one
    /* 0xD70 */ Unk80036F88 *_D70;
    /* 0xD74 */ u32 _D74;
    /* 0xD78 */ f32 _D78;
    /* 0xD7C */ f32 _D7C;
    /* 0xD80 */ f32 _D80;
    /* 0xD84 */ f32 _D84;
    /* 0xD88 */ bool _D88;
    /* 0xD89 */ bool _D89;
    /* 0xD8C */ f32 _D8C;
    /* 0xD90 */ f32 _D90;
    /* 0xD94 */ char _D94[0x20];
    // The parameters of ModelBreak
    /* 0xDB4 */ Unk8002A5C0 _DB4;

    Unk80036F88();
    ~Unk80036F88();

    // Unit 800284B0 has these out of line, from fn_8002A2EC to fn_8002A824.

    BOOL isVisible() {
        return _00 & 1;
    }

    s32 getSpecies() {
        return _510;
    }

    void setSpecies(u16 species, u8 arg1, u16 arg2, u8 arg3, u32 spotOffsets) {
        _510 = species;
        _512 = arg3;
        _516 = arg1;
        _514 = arg2;
        _518 = spotOffsets;
        _50C = 1;
    }

    void set50E(u16 value) {
        _50E = value;
    }

    u16 get512() {
        return _512;
    }

    s32 get516() {
        return _516;
    }

    u16 get514() {
        return _514 & 0xFF;
    }

    u32 get518() {
        return _518;
    }

    void setD80(f32 value) {
        _D80 = value;
    }

    void setD84(f32 value) {
        _D84 = value;
    }

    void setD88(bool value) {
        _D88 = value;
    }

    s32 get50E() {
        return _50E;
    }

    void setFlag1000(BOOL set) {
        if (set) {
            _00 |= 0x1000;
        } else {
            _00 &= ~0x1000;
        }
    }

    void setFlag400000(BOOL set) {
        if (set) {
            _00 |= 0x400000;
        } else {
            _00 &= ~0x400000;
        }
    }

    void setFlag800000(BOOL set) {
        if (set) {
            _00 |= 0x800000;
        } else {
            _00 &= ~0x800000;
        }
    }

    BOOL hasFlag1000() {
        return (_00 & 0x1000) != 0;
    }

    BOOL hasFlag400000() {
        return (_00 & 0x400000) != 0;
    }

    BOOL hasFlag2000() {
        return (_00 & 0x2000) != 0;
    }

    BOOL hasFlag4000() {
        return (_00 & 0x4000) != 0;
    }

    BOOL hasFlag80000() {
        return (_00 & 0x80000) != 0;
    }

    BOOL hasFlag100000() {
        return (_00 & 0x100000) != 0;
    }

    BOOL hasFlag800000() {
        return (_00 & 0x800000) != 0;
    }

    // Half of the diagonal of the bounding box
    f32 getRadius() {
        return 0.5f * PSVECDistance(&_C0C.mMin, &_C0C.mMax);
    }

    Unk8002A5C0 *getDB4() {
        return &_DB4;
    }

    f32 getRadiusXZ() {
        GSvec size;
        size = _C0C.mMax - _C0C.mMin;
        size.y = 0.f;
        return 0.5f * VECMag(&size);
    }

    f32 getRadiusXY() {
        GSvec size;
        size = _C0C.mMax - _C0C.mMin;
        size.z = 0.f;
        return 0.5f * VECMag(&size);
    }

    f32 getRadiusYZ() {
        GSvec size;
        size = _C0C.mMax - _C0C.mMin;
        size.x = 0.f;
        return 0.5f * VECMag(&size);
    }

    f32 getSizeX() {
        GSboundingBox *box = &_C0C;
        if (box == NULL) {
            return 0.f;
        }
        GSvec size;
        size = box->mMax - box->mMin;
        return size.x;
    }

    f32 getSizeZ() {
        GSboundingBox *box = &_C0C;
        if (box == NULL) {
            return 0.f;
        }
        GSvec size;
        size = box->mMax - box->mMin;
        return size.z;
    }

    f32 getSizeY() {
        GSboundingBox *box = &_C0C;
        if (box == NULL) {
            return 0.f;
        }
        GSvec size;
        size = box->mMax - box->mMin;
        return size.y;
    }

    void setFlag8000(BOOL set) {
        if (set) {
            _00 |= 0x8000;
        } else {
            _00 &= ~0x8000;
        }
    }

    BOOL hasFlag8000() {
        return (_00 & 0x8000) != 0;
    }

    void set50C(u16 value) {
        _50C = value;
    }

    u16 getTrainer() {
        return _51C._000;
    }

    s32 get520() {
        return _51C._004;
    }

    void setFlag20000(BOOL set) {
        if (set) {
            _00 |= 0x20000;
        } else {
            _00 &= ~0x20000;
        }
    }
};

static inline f32 getWidth(const GSboundingBox *box) {
    if (box == NULL) {
        return 0.f;
    }
    GSvec size;
    size = box->mMax - box->mMin;
    return size.x;
}

static inline f32 getHeight(const GSboundingBox *box) {
    if (box == NULL) {
        return 0.f;
    }
    GSvec size;
    size = box->mMax - box->mMin;
    return size.y;
}

void fn_80036F88(u32 fsysId, u32 fileId);
void fn_80037000(Unk80037000 *arg0);
void fn_800370F4(Unk800370F4 *arg0);
BOOL fn_8003712C(Unk800370F4 *arg0, u32 fileId);
void fn_800371D4(Unk800370F4 *arg0);
void fn_800375A4(Unk80036F88 *object);
BOOL fn_8003775C(Unk80036F88 *object, const char *name);
BOOL fn_80037924(Unk80036F88 *object, u32 fsysId, u32 fileId);
void fn_800379A8(Unk80036F88 *object);
void fn_80037D28(Unk80036F88 *object);
void fn_80037D2C(Unk80036F88 *object, BOOL visible);
void fn_80037FD4(Unk80036F88 *object, BOOL arg1, BOOL arg2);
void fn_80038020(Unk80036F88 *object);
void fn_8003837C(Unk80036F88 *object, BOOL visible);
void fn_80038518(Unk80036F88 *object, const char *name);
void fn_80038530(Unk80036F88 *object, s32 place);
// TODO Name; _CB4, a position, or zero without an object at 0xC04
GSvec fn_800387E0(Unk80036F88 *object);
void fn_8003881C(Unk80036F88 *object, const GSvec *position);
void fn_800388C4(Unk80036F88 *object, const GSvec *position);
GSvec fn_80038914(Unk80036F88 *object);
void fn_80038950(Unk80036F88 *object, const GSvec *scale);
// TODO Name; _CC0, whose y unit 800400E8 uses as a yaw, or zero without an object at 0xC04
GSvec fn_80038A94(Unk80036F88 *object);
void fn_80038AD0(Unk80036F88 *object, const GSvec *rotation);
void fn_80038B8C(Unk80036F88 *object, const GSvec *target);
void fn_80038D08(Unk80036F88 *object, Unk80036F88 *target, f32 duration, u32 easing);
void fn_80038E58(Unk80036F88 *object, Unk80036F88 *target);
void fn_80038FB0(Unk80036F88 *object);
BOOL fn_80039090(Unk80036F88 *object, s32 animId, f32 startTime);
void fn_80039200(Unk80036F88 *object, u16 kind, f32 startTime);
BOOL fn_8003927C(Unk80036F88 *object, s8 *sequence, f32 startTime, f32 speed);
s32 fn_80039460(Unk80036F88 *object);
s32 fn_80039468(Unk80036F88 *object, s32 arg1);
s32 fn_800394F0(Unk80036F88 *object);
BOOL fn_800394F8(Unk80036F88 *object, s32 animId);
void fn_80039544(Unk80036F88 *object, BOOL set);
void fn_80039634(Unk80036F88 *object, u32 fsysId, u32 fileId);
Unk80032E60 *fn_80039640(const Unk80036F88 *object);
s8 *fn_8003967C(Unk80036F88 *object, u32 arg1);
s32 fn_800396D4(Unk80036F88 *object);
s32 fn_80039718(Unk80036F88 *object);
f32 fn_800397BC(Unk80036F88 *object);
s32 fn_80039838(const Unk80036F88 *object, u32 kind);
// TODO Name; fn_8003B674 for the node that fn_80039838 gives for kind
GSvec fn_8003989C(Unk80036F88 *object, u32 kind);
GSnull *fn_800398EC(const Unk80036F88 *object, u32 kind);
GSnull *fn_8003997C(Unk80036F88 *object, s32 index);
BOOL fn_800399C8(Unk80036F88 *object, s32 arg1, f32 startTime, f32 speed);
void fn_80039A54(Unk80036F88 *object, f32 arg1, BOOL arg2);
void fn_80039C10(Unk80036F88 *object);
f32 fn_80039CF0(Unk80036F88 *object, u32 arg1, s32 arg2);
f32 fn_80039DC0(Unk80036F88 *object, u32 kind, s32 arg2);
f32 fn_80039E80(Unk80036F88 *object, u16 kind, s32 arg2);
f32 fn_80039F44(Unk80036F88 *object);
GSvec fn_80039F60(Unk80036F88 *object, u32 arg1, f32 fromTime, f32 toTime, u16 fromKind, u16 toKind);
f32 fn_8003A1E4(Unk80036F88 *object, u32 arg1, f32 fromTime, f32 toTime, u16 fromKind, u16 toKind);
f32 fn_8003A230(Unk80036F88 *object, u32 arg1, f32 fromTime, f32 toTime, u16 fromKind, u16 toKind);
GSvec fn_8003A270(Unk80036F88 *object, u32 arg1, f32 time, u16 kind);
GSvec fn_8003A430(Unk80036F88 *object, u32 arg1, f32 time);
// TODO Name; a length read from the node 0x15 or 0x17, for arg1 0 or 1
f32 fn_8003A5EC(Unk80036F88 *object, s32 arg1);
void fn_8003A6C8(Unk80036F88 *object, const GSvec &angles, u32 kind, u32 easing, f32 duration);
void fn_8003A958(Unk80036F88 *object, const GSvec &angles, u32 kind);
f32 fn_8003AA74(Unk80036F88 *object, f32 angle, f32 reference);
void fn_8003AB30(Unk80036F88 *object, const GSvec *position, f32 duration, u32 arg3, u32 easing);
void fn_8003ABF4(Unk80036F88 *object, f32 x, f32 z, f32 duration, u32 arg4, u32 easing);
void fn_8003AC9C(Unk80036F88 *object, f32 y, f32 duration, u32 arg3, u32 easing);
void fn_8003AD04(Unk80036F88 *object, const GSvec *rotation, f32 duration, u32 arg3, u32 easing);
void fn_8003ADC8(Unk80036F88 *object, f32 yaw, f32 duration, u32 arg3, u32 arg4);
void fn_8003AE30(Unk80036F88 *object, f32 yaw, f32 duration, u32 arg3, u32 arg4);
void fn_8003AE84(Unk80036F88 *object, const GSvec *scale, f32 duration, s32 arg3, u32 easing);
void fn_8003AF50(Unk80036F88 *object, const GSvec *scale, u32 arg2, f32 arg3, f32 arg4, u32 arg5);
void fn_8003B044(Unk80036F88 *object, Unk80036F88 *parent, u32 kind, u32 flags);
void fn_8003B14C(Unk80036F88 *object);
void fn_8003B1CC(Unk80036F88 *object, f32 arg1, f32 arg2, f32 distance);
void fn_8003B2D0(Unk80036F88 *object, f32 arg1, f32 arg2, f32 distance, f32 duration, u32 easing);
u32 fn_8003B388(Unk80036F88 *object);
s32 fn_8003B41C(Unk80036F88 *object);
BOOL fn_8003B54C(Unk80036F88 *object);
// TODO Name; position of a node, or zero
GSvec fn_8003B674(Unk80036F88 *object, s32 index);
GSvec fn_8003B6F4(Unk80036F88 *object);
GSvec fn_8003B744(Unk80036F88 *object);
f32 fn_8003B794(Unk80036F88 *object);
f32 fn_8003B7FC(Unk80036F88 *object);
GSvec fn_8003B890(Unk80036F88 *object);
void fn_8003B8D4(Unk80036F88 *object, f32 deltaTime);
void fn_8003C224(Unk80036F88 *object, Unk8003C224 callback, u32 arg2, u32 arg3, u32 arg4);
u16 fn_8003C25C(Unk80036F88 *object, u16 kind);
void fn_8003C2C4(Unk80036F88 *object, GScolor<u8> &color);
void fn_8003C41C(Unk80036F88 *object, GScolor<u8> &color, f32 duration, u32 easing);
void fn_8003C4BC(Unk80036F88 *object, GScolor<u8> &color);
void fn_8003C614(Unk80036F88 *object, GScolor<u8> &color, f32 duration, u32 easing);
void fn_8003C6B4(Unk80036F88 *object, f32 duration);
void fn_8003C83C(Unk80036F88 *object, BOOL arg1);
void fn_8003C858(Unk80036F88 *object, u8 alpha);
void fn_8003C8C4(Unk80036F88 *object, u8 alpha, f32 duration, u32 easing);
void fn_8003C91C(Unk8003C91C *arg0);
void fn_8003C974(Unk80036F88 *object, u32 fsysId, u32 fileId, u32 cameraIndex);
void fn_8003CB04(Unk80036F88 *object);
void fn_8003CB4C(Unk80036F88 *object, f32 duration, f32 fadeIn, f32 fadeOut);
void fn_8003CB90(Unk80036F88 *object, GSvec2 *arg1);
void fn_8003CBA4(Unk80036F88 *object, GSvec2 *arg1);
void fn_8003CBB8(Unk80036F88 *object, f32 deltaTime);
void fn_8003CD4C(Unk80036F88 *object);
void fn_8003CDA4(Unk80036F88 *object);
GScamera *fn_8003CE88(Unk80036F88 *object, s32 index);
void fn_8003CF0C(Unk80036F88 *object);
BOOL fn_8003CF54(Unk80036F88 *object, u16 species, u8 arg2, u16 arg3, u16 arg4, u32 spotOffsets);
BOOL fn_8003D0C0(Unk80036F88 *object, u16 trainer, u32 arg2, s8 arg3, u8 *parts);
f32 fn_8003D2A0(Unk80036F88 *object);
BOOL fn_8003D304(Unk80036F88 *object, Unk8003D304 *trainer, u32 arg2, s8 arg3);
BOOL fn_8003D32C(Unk80036F88 *object, u32 slot, u32 part);
BOOL fn_8003D3B8(Unk80036F88 *object, u8 *parts);
void fn_8003D434(Unk80036F88 *object);
void fn_8003D48C(Unk80036F88 *object, BOOL arg1);
void fn_8003D4B4(Unk80036F88 *object);
void fn_8003D4BC(Unk80036F88 *object);
void fn_8003D4C4(Unk80036F88 *object);
void fn_8003D4CC(Unk80036F88 *object);
void fn_8003D4D4(Unk80036F88 *object, s32 state);
void fn_8003D80C(Unk80036F88 *object);
void fn_8003D814(Unk80036F88 *object);
void fn_8003D81C(Unk80036F88 *object);
void fn_8003D824(Unk80036F88 *object);
void fn_8003D82C(Unk80036F88 *object, s32 state);
BOOL fn_8003D9FC(Unk80036F88 *object, GStexture *texture, GScamera *camera, GSscene *scene, const GXColor &clearColor);
void fn_8003DB24(Unk80036F88 *object);
void fn_8003DB34(Unk80036F88 *object, f32 height, f32 interval);
void fn_8003DB40(Unk80036F88 *object, f32 deltaTime);
void fn_8003DD90(Unk80036F88 *object);
void fn_8003DDA4(Unk80036F88 *object, BOOL arg1);
s32 fn_8003DE50(Unk80036F88 *object);
void fn_8003DE58(Unk80036F88 *object);
void fn_8003DE90(Unk80036F88 *object, BOOL arg1, BOOL arg2);
void fn_8003DF1C(Unk80036F88 *object, BOOL arg1);
GSnull *fn_8003DF3C(Unk80036F88 *object, u16 objectIndex, u16 nodeIndex);
BOOL fn_8003DFC0(Unk80036F88 *object);
