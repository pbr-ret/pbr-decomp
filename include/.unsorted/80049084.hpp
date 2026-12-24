#pragma once

#include <revolution/types.h>

struct Unk80048B54;
class Unk800478E4;
class GSnull;
class GSobject;
class GSparticle;
class GSscene;

namespace eftseq {

// NOTE Name known from RTTI, like those of the classes derived from it
// A node of a playing effect sequence.
// size: 0x2C
class EftSeqNode {
public:
    /* 0x00 */ u32 _00;
    /* 0x04 */ u32 _04;
    /* 0x08 */ u32 _08; // bit 0: playing; bit 1: the sequence no longer waits for this node
    /* 0x0C */ f32 _0c; // time at which the node starts
    /* 0x10 */ f32 _10; // time left
    /* 0x14 */ Unk80048B54 *_14;
    /* 0x18 */ Unk800478E4 *_18;
    /* 0x1C */ GSnull *_1c; // node of the model that carries this one
    /* 0x20 */ u32 _20;     // index of the track
    /* 0x24 */ u32 _24;     // inherit flags of GSnull::attachChild

    EftSeqNode();

    // vtable pointer: 0x28
    // TODO Names
    // Called when the node starts
    /* 0x08 */ virtual void fn_8004927C();
    // Called when the node stops
    /* 0x0C */ virtual void fn_800492AC();
    // Called for each frame while the node plays
    /* 0x10 */ virtual void fn_80049334(f32 deltaTime);
    // Creates what the node shows
    /* 0x14 */ virtual void fn_800491F8(Unk80048B54 *data, Unk800478E4 *sequence);
    /* 0x18 */ virtual ~EftSeqNode();
    // Deletes what the node shows
    /* 0x1C */ virtual void fn_8004911C();
    // Called once all the nodes of the sequence exist
    /* 0x20 */ virtual void fn_8004819C();
    // Duration
    /* 0x24 */ virtual f32 fn_800491FC() const;

    void fn_80049128(Unk80048B54 *data, Unk800478E4 *sequence);
    void fn_80049218();
    void fn_80049280();
    void fn_800492B0(f32 deltaTime);
};

// size: 0x3C
class EftSeqNodeModel : public EftSeqNode {
public:
    /* 0x2C */ GSscene *_2c;
    /* 0x30 */ GSobject *_30; // first object of the scene
    /* 0x34 */ GSnull *_34;   // node "attach_poke", which moves the pokemon
    /* 0x38 */ bool _38;      // the model is a camera

    EftSeqNodeModel();

    /* 0x08 */ virtual void fn_8004927C();
    /* 0x0C */ virtual void fn_800492AC();
    /* 0x10 */ virtual void fn_80049334(f32 deltaTime);
    /* 0x14 */ virtual void fn_800491F8(Unk80048B54 *data, Unk800478E4 *sequence);
    /* 0x18 */ virtual ~EftSeqNodeModel();
    /* 0x1C */ virtual void fn_8004911C();
    /* 0x20 */ virtual void fn_8004819C();
    /* 0x24 */ virtual f32 fn_800491FC() const;

    void fn_80049918(bool arg0);
};

// size: 0x30
class EftSeqNodeParticle : public EftSeqNode {
public:
    /* 0x2C */ GSparticle *_2c;

    EftSeqNodeParticle();

    /* 0x08 */ virtual void fn_8004927C();
    /* 0x0C */ virtual void fn_800492AC();
    /* 0x10 */ virtual void fn_80049334(f32 deltaTime);
    /* 0x14 */ virtual void fn_800491F8(Unk80048B54 *data, Unk800478E4 *sequence);
    /* 0x18 */ virtual ~EftSeqNodeParticle();
    /* 0x1C */ virtual void fn_8004911C();
    /* 0x24 */ virtual f32 fn_800491FC() const;
};

// size: 0x30
class EftSeqNodeLensFlare : public EftSeqNode {
public:
    /* 0x2C */ u32 _2c;

    EftSeqNodeLensFlare();

    /* 0x08 */ virtual void fn_8004927C();
    /* 0x0C */ virtual void fn_800492AC();
    /* 0x10 */ virtual void fn_80049334(f32 deltaTime);
    /* 0x14 */ virtual void fn_800491F8(Unk80048B54 *data, Unk800478E4 *sequence);
    /* 0x18 */ virtual ~EftSeqNodeLensFlare();
    /* 0x1C */ virtual void fn_8004911C();
    /* 0x24 */ virtual f32 fn_800491FC() const;
};

// size: 0x2C
class EftSeqNodeEvent : public EftSeqNode {
public:
    EftSeqNodeEvent();

    /* 0x08 */ virtual void fn_8004927C();
    /* 0x0C */ virtual void fn_800492AC();
    /* 0x10 */ virtual void fn_80049334(f32 deltaTime);
    /* 0x14 */ virtual void fn_800491F8(Unk80048B54 *data, Unk800478E4 *sequence);
    /* 0x18 */ virtual ~EftSeqNodeEvent();
    /* 0x1C */ virtual void fn_8004911C();
    /* 0x24 */ virtual f32 fn_800491FC() const;
};

// size: 0x2C
class EftSeqNodeSound : public EftSeqNode {
public:
    EftSeqNodeSound();

    /* 0x08 */ virtual void fn_8004927C();
    /* 0x0C */ virtual void fn_800492AC();
    /* 0x10 */ virtual void fn_80049334(f32 deltaTime);
    /* 0x14 */ virtual void fn_800491F8(Unk80048B54 *data, Unk800478E4 *sequence);
    /* 0x18 */ virtual ~EftSeqNodeSound();
    /* 0x1C */ virtual void fn_8004911C();
    /* 0x24 */ virtual f32 fn_800491FC() const;
};

} // namespace eftseq

// TODO Name; the first node of the object that is called "attach_esn" and number, or any number when it is negative
GSnull *fn_80049338(GSobject *object, const char *prefix, s32 number);
