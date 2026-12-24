#pragma once

#include ".unsorted/80048728.hpp"
#include ".unsorted/80049084.hpp"
#include ".unsorted/80050324.hpp"
#include "gs/GScolor.hpp"
#include "gs/GSmath.hpp"

#include <revolution.h>

struct Unk80036F88;
class Unk800478E4;
class Decal;
class GSobject;
class GSeffect;
class ModelBreak;
class Needles;

namespace eftseq {

class ProgramEffect;

// NOTE Name known from RTTI
// size: 0x30
class EftSeqNodeProgram : public EftSeqNode {
public:
    /* 0x2C */ ProgramEffect *_2c;

    EftSeqNodeProgram();

    /* 0x08 */ virtual void fn_8004927C();
    /* 0x0C */ virtual void fn_800492AC();
    /* 0x10 */ virtual void fn_80049334(f32 deltaTime);
    /* 0x14 */ virtual void fn_800491F8(Unk80048B54 *data, Unk800478E4 *sequence);
    /* 0x18 */ virtual ~EftSeqNodeProgram();
    /* 0x1C */ virtual void fn_8004911C();
    /* 0x24 */ virtual f32 fn_800491FC() const;
};

// NOTE Name known from RTTI, like those of the classes derived from it
// What an EftSeqNodeProgram shows.
// size: 0x14
class ProgramEffect {
public:
    /* 0x00 */ bool _00; // running
    /* 0x04 */ EftSeqNode *_04;
    /* 0x08 */ Unk80048B54 *_08; // data of the node
    /* 0x0C */ Unk80048E90 *_0c; // data of the program, after that of the node

    ProgramEffect(EftSeqNode *node);

    // vtable pointer: 0x10
    // TODO Names
    /* 0x08 */ virtual ~ProgramEffect();
    // Called when the node starts
    /* 0x0C */ virtual void fn_8004B104();
    // Called when the node stops
    /* 0x10 */ virtual void fn_8004B128();
    // Called for each frame while the node plays
    /* 0x14 */ virtual void fn_8004B14C(f32 deltaTime);
    // Duration
    /* 0x18 */ virtual f32 fn_8004B220();

    // The pokemon that the sequence is played on, or NULL
    Unk80036F88 *fn_8004B1B4();
    // The scene object of this pokemon, or NULL
    GSobject *fn_8004B1E4();
};

// size: 0x8C
class ProgramEffectFilter : public ProgramEffect {
public:
    /* 0x14 */ Unk8004B2F0 *_14;
    /* 0x18 */ Unk8004B2F0::Key *_18; // current key
    /* 0x1C */ AnimNode<GScolor<f32> > _1c;
    /* 0x58 */ GScolor<f32> _58; // animated by _1c from _68 to _78
    /* 0x68 */ GScolor<f32> _68;
    /* 0x78 */ GScolor<f32> _78;
    /* 0x88 */ s32 _88; // index of the next key

    ProgramEffectFilter(EftSeqNode *node);

    /* 0x08 */ virtual ~ProgramEffectFilter();
    /* 0x0C */ virtual void fn_8004B104();
    /* 0x10 */ virtual void fn_8004B128();
    /* 0x14 */ virtual void fn_8004B14C(f32 deltaTime);
    /* 0x18 */ virtual f32 fn_8004B220();

    // TODO Names
    void fn_8004B2F0();
    void fn_8004B4CC(GScolor<u8> &color);
};

// size: 0x14
class ProgramEffectBoneFill : public ProgramEffect {
public:
    ProgramEffectBoneFill(EftSeqNode *node);

    /* 0x08 */ virtual ~ProgramEffectBoneFill();
    /* 0x0C */ virtual void fn_8004B104();
    /* 0x10 */ virtual void fn_8004B128();
    /* 0x14 */ virtual void fn_8004B14C(f32 deltaTime);
};

// size: 0x14
class ProgramEffectFallingLeafs : public ProgramEffect {
public:
    ProgramEffectFallingLeafs(EftSeqNode *node);

    /* 0x08 */ virtual ~ProgramEffectFallingLeafs();
    /* 0x0C */ virtual void fn_8004B104();
    /* 0x10 */ virtual void fn_8004B128();
    /* 0x14 */ virtual void fn_8004B14C(f32 deltaTime);
};

// size: 0x48
class ProgramEffectEnvMap : public ProgramEffect {
public:
    /* 0x14 */ Unk8004B900 *_14;
    /* 0x18 */ Unk8004B900::Key *_18; // current key
    /* 0x1C */ AnimNode<f32> _1c;
    /* 0x40 */ f32 _40; // animated by _1c
    /* 0x44 */ s32 _44; // index of the next key

    ProgramEffectEnvMap(EftSeqNode *node);

    /* 0x08 */ virtual ~ProgramEffectEnvMap();
    /* 0x0C */ virtual void fn_8004B104();
    /* 0x10 */ virtual void fn_8004B128();
    /* 0x14 */ virtual void fn_8004B14C(f32 deltaTime);
    /* 0x18 */ virtual f32 fn_8004B220();

    // TODO Name
    void fn_8004B900();
};

// size: 0x48
class ProgramEffectMotionBlur : public ProgramEffect {
public:
    /* 0x14 */ Unk8004BC8C *_14;
    /* 0x18 */ Unk8004BC8C::Key *_18; // current key
    /* 0x1C */ AnimNode<f32> _1c;
    /* 0x40 */ f32 _40; // animated by _1c
    /* 0x44 */ s32 _44; // index of the next key

    ProgramEffectMotionBlur(EftSeqNode *node);

    /* 0x08 */ virtual ~ProgramEffectMotionBlur();
    /* 0x0C */ virtual void fn_8004B104();
    /* 0x10 */ virtual void fn_8004B128();
    /* 0x14 */ virtual void fn_8004B14C(f32 deltaTime);
    /* 0x18 */ virtual f32 fn_8004B220();

    // TODO Name
    void fn_8004BC8C();
};

// size: 0x14
class ProgramEffectBillboard : public ProgramEffect {
public:
    ProgramEffectBillboard(EftSeqNode *node);

    /* 0x08 */ virtual ~ProgramEffectBillboard();
    /* 0x0C */ virtual void fn_8004B104();
    /* 0x10 */ virtual void fn_8004B128();
    /* 0x14 */ virtual void fn_8004B14C(f32 deltaTime);
};

// size: 0x1C
class ProgramEffectModelBreak : public ProgramEffect {
public:
    /* 0x14 */ Unk8004C0E0 *_14;
    /* 0x18 */ ModelBreak *_18;

    ProgramEffectModelBreak(EftSeqNode *node);

    /* 0x08 */ virtual ~ProgramEffectModelBreak();
    /* 0x0C */ virtual void fn_8004B104();
    /* 0x10 */ virtual void fn_8004B128();
    /* 0x14 */ virtual void fn_8004B14C(f32 deltaTime);
    /* 0x18 */ virtual f32 fn_8004B220();
};

// size: 0x1C
class ProgramEffectNeedles : public ProgramEffect {
public:
    /* 0x14 */ Unk8004C4D4 *_14;
    /* 0x18 */ Needles *_18;

    ProgramEffectNeedles(EftSeqNode *node);

    /* 0x08 */ virtual ~ProgramEffectNeedles();
    /* 0x0C */ virtual void fn_8004B104();
    /* 0x10 */ virtual void fn_8004B128();
    /* 0x14 */ virtual void fn_8004B14C(f32 deltaTime);
};

// size: 0xB8
class ProgramEffectExpand : public ProgramEffect {
public:
    /* 0x14 */ Unk8004C7E4 *_14;
    /* 0x18 */ Unk8004C7E4::Key *_18; // current key
    /* 0x1C */ AnimNode<f32> _1c;
    /* 0x40 */ AnimNode<GScolor<f32> > _40;
    /* 0x7C */ f32 _7c;          // animated by _1c
    /* 0x80 */ GScolor<f32> _80; // animated by _40 from _90 to _a0
    /* 0x90 */ GScolor<f32> _90;
    /* 0xA0 */ GScolor<f32> _a0;
    /* 0xB0 */ s32 _b0; // index of the next key
    /* 0xB4 */ GSobject *_b4;

    ProgramEffectExpand(EftSeqNode *node);

    /* 0x08 */ virtual ~ProgramEffectExpand();
    /* 0x0C */ virtual void fn_8004B104();
    /* 0x10 */ virtual void fn_8004B128();
    /* 0x14 */ virtual void fn_8004B14C(f32 deltaTime);
    /* 0x18 */ virtual f32 fn_8004B220();

    // TODO Name
    void fn_8004C7E4();
};

// size: 0x48
class ProgramEffectDecal : public ProgramEffect {
public:
    /* 0x14 */ Unk8004CC2C *_14;
    /* 0x18 */ Decal *_18; // on the ground; not used when the texture is projected on the pokemon
    /* 0x1C */ u16 _1c;    // index that GSobject::fn_801F88EC returned, or 0xFFFF
    /* 0x20 */ GSvec2 _20; // offset of the texture coordinates
    /* 0x28 */ u8 _unk28[0xC];
    /* 0x34 */ u8 _34;  // alpha
    /* 0x38 */ f32 _38; // time at which the fade out starts
    /* 0x3C */ f32 _3c; // duration of the fade out
    /* 0x40 */ f32 _40; // duration
    /* 0x44 */ f32 _44; // time since the start

    ProgramEffectDecal(EftSeqNode *node);

    /* 0x08 */ virtual ~ProgramEffectDecal();
    /* 0x0C */ virtual void fn_8004B104();
    /* 0x10 */ virtual void fn_8004B128();
    /* 0x14 */ virtual void fn_8004B14C(f32 deltaTime);
};

// size: 0x4C
class ProgramEffectProjection : public ProgramEffect {
public:
    /* 0x14 */ Unk8004D2F4 *_14;
    /* 0x18 */ GSeffect *_18;
    /* 0x1C */ u16 _1c;    // index that GSobject::fn_801F88EC returned, or 0xFFFF
    /* 0x20 */ GSvec2 _20; // offset of the texture coordinates
    /* 0x28 */ u8 _unk28[0xC];
    /* 0x34 */ u8 _34;  // alpha
    /* 0x38 */ f32 _38; // time at which the fade out starts
    /* 0x3C */ f32 _3c; // duration of the fade out
    /* 0x40 */ f32 _40; // duration
    /* 0x44 */ f32 _44; // time since the start
    /* 0x48 */ f32 _48; // scale of the texture coordinates, from the size of the pokemon

    ProgramEffectProjection(EftSeqNode *node);

    /* 0x08 */ virtual ~ProgramEffectProjection();
    /* 0x0C */ virtual void fn_8004B104();
    /* 0x10 */ virtual void fn_8004B128();
    /* 0x14 */ virtual void fn_8004B14C(f32 deltaTime);
};

} // namespace eftseq

// TODO Names; conversions between the two kinds of colors
void fn_8004ACF4(const GScolor<u8> &color, GScolor<f32> &out);
void fn_8004AD60(const GScolor<f32> &color, GScolor<u8> &out);
