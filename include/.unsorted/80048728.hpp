#pragma once

#include "gs/GScolor.hpp"
#include "gs/GSmath.hpp"

#include <revolution/types.h>

class GStexture;
struct GSsceneData;
struct _UnkLensFlareData_1;

// Values of Unk80048B54::_0a, named after the RTTI of the eftseq class fn_80047C4C creates for each of them.
enum {
    EFT_SEQ_NODE            = 0,
    EFT_SEQ_NODE_MODEL      = 1,
    EFT_SEQ_NODE_PARTICLE   = 2,
    EFT_SEQ_NODE_PROGRAM    = 3,
    EFT_SEQ_NODE_SOUND      = 4,
    EFT_SEQ_NODE_EVENT      = 5,
    EFT_SEQ_NODE_LENS_FLARE = 6
};

// Values of Unk80048E90::_00, named after the RTTI of the class that EftSeqNodeProgram::fn_800491F8 creates for each.
enum {
    PROGRAM_EFFECT_FILTER        = 0,
    PROGRAM_EFFECT_BONE_FILL     = 1,
    PROGRAM_EFFECT_FALLING_LEAFS = 5,
    PROGRAM_EFFECT_ENV_MAP       = 6,
    PROGRAM_EFFECT_MOTION_BLUR   = 7,
    PROGRAM_EFFECT_BILLBOARD     = 9,
    PROGRAM_EFFECT_MODEL_BREAK   = 10,
    PROGRAM_EFFECT_NEEDLES       = 11,
    PROGRAM_EFFECT_EXPAND        = 12,
    PROGRAM_EFFECT_DECAL         = 13,
    PROGRAM_EFFECT_PROJECTION    = 14
};

// Node of an effect sequence file, followed by the data of its type. The pointers are offsets from the start of the
// file until it is loaded.
// size: 0x38
struct Unk80048B54 {
    // Bit 0: a model or particle is not attached to a node; a lens flare is placed at a node "attach_glf" of object
    // 0x100 of the field instead of one of the pokemon. 1: attached to a node of the model of the sequence instead of
    // one of the pokemon. 2: does not follow the node after the start. 3: does not take the scale of the pokemon.
    /* 0x00 */ u32 _00;
    /* 0x04 */ f32 _04; // duration, or 0 for that of the data
    /* 0x08 */ u16 _08; // index in the nodes of the sequence
    /* 0x0A */ u16 _0a; // type
    /* 0x0C */ u8 _0c;  // which node it is attached to
    // What it takes from the node. EftSeqNode::fn_80049128 reads bits, 0: translation, 1: rotation, 2: scale.
    // EftSeqNodeModel::fn_80049918 reads a value, 1: translation, 2: rotation, 3: scale, 4: translation and rotation,
    // 5: rotation and scale, 6: translation and scale, 7: all three.
    /* 0x0D */ u8 _0d;
    // The node starts _10 times its own duration after its parent, or after its track. _14 is then added if _0e is 1,
    // else subtracted, and if _0f is 1, the start of section _18 of the animation of the track is added.
    /* 0x0E */ u8 _0e;
    /* 0x0F */ u8 _0f;
    /* 0x10 */ f32 _10;
    /* 0x14 */ f32 _14;
    /* 0x18 */ s32 _18;
    /* 0x1C */ Unk80048B54 *_1c;
    /* 0x20 */ Unk80048B54 *_20; // next node
    /* 0x24 */ void *_24;
    /* 0x28 */ Unk80048B54 *_28; // first child
    /* 0x2C */ char *_2c;        // name
    /* 0x30 */ u8 _unk30[0x8];
};

// Data after an EFT_SEQ_NODE_MODEL.
// size: >= 0x14
struct Unk80048D9C {
    // Bit 0: moves the pokemon to the node "attach_poke". 1: stays until the sequence stops. 4: moved to the center of
    // the pokemon.
    /* 0x00 */ u32 _00;
    /* 0x04 */ u8 _04; // index of the animation
    /* 0x05 */ u8 _05; // type of the animation, see GSobject::startAnimation
    /* 0x06 */ u8 _unk06[0x6];
    /* 0x0C */ GSsceneData *_0c;
    /* 0x10 */ GSsceneData *_10; // _0c once its pointers are set up
};

// Data after an EFT_SEQ_NODE_PARTICLE.
// size: >= 0x10
struct Unk80048E04 {
    /* 0x00 */ u8 _unk00[0x8];
    /* 0x08 */ void *_08;
    /* 0x0C */ void *_0c; // what fn_80206D8C makes of _08
};

// Data of PROGRAM_EFFECT_FILTER, read by fn_8004B2F0.
// size: >= 0x14
struct Unk8004B2F0 {
    // size: 0xC
    struct Key {
        /* 0x00 */ GScolor<u8> _00; // color at the start
        /* 0x04 */ GScolor<u8> _04; // color at the end
        /* 0x08 */ f32 _08;         // duration
    };

    // Bit 0: keeps the alpha of the keys. 1: gray instead of the color of the keys. 2: uses fn_8003C2C4 instead of
    // fn_8003C4BC.
    /* 0x00 */ u32 _00;
    /* 0x04 */ u8 _04; // what is colored; 0: the screen, 1: object 0x100 of the field, 2: the pokemon
    /* 0x05 */ u8 _05; // key count
    /* 0x06 */ u8 _unk06[0x2];
    /* 0x08 */ Key _08[1]; // as many as the key count
};

// Data of PROGRAM_EFFECT_ENV_MAP, read by fn_8004B900.
// size: >= 0x14
struct Unk8004B900 {
    // size: 0xC
    struct Key {
        /* 0x00 */ f32 _00; // value at the start
        /* 0x04 */ f32 _04; // value at the end
        /* 0x08 */ f32 _08; // duration
    };

    /* 0x00 */ u8 _unk00[0x6];
    /* 0x06 */ u16 _06;    // key count
    /* 0x08 */ Key _08[1]; // as many as the key count
};

// Data of PROGRAM_EFFECT_MOTION_BLUR, read by fn_8004BC8C.
// size: >= 0x14
struct Unk8004BC8C {
    // size: 0xC
    struct Key {
        /* 0x00 */ f32 _00; // value at the start
        /* 0x04 */ f32 _04; // value at the end
        /* 0x08 */ f32 _08; // duration
    };

    /* 0x00 */ u32 _00;    // bit 0: the effect is shown
    /* 0x04 */ s32 _04;    // key count
    /* 0x08 */ Key _08[1]; // as many as the key count
};

// Data of PROGRAM_EFFECT_MODEL_BREAK, read by the function at 0x8004C0E0, which copies it into a ModelBreak.
// size: >= 0x44
struct Unk8004C0E0 {
    /* 0x00 */ u32 _00; // bits 0, 1 and 2: ModelBreak::_1e, _20 and _1f
    /* 0x04 */ f32 _04;
    /* 0x08 */ f32 _08;
    /* 0x0C */ GScolor<u8> _0c;
    /* 0x10 */ GSvec _10;
    /* 0x1C */ GSvec _1c;
    /* 0x28 */ GSvec _28;
    /* 0x34 */ f32 _34;
    /* 0x38 */ GSvec _38; // relative to the pokemon
};

// Data of PROGRAM_EFFECT_EXPAND, read by fn_8004C7E4.
// size: >= 0x1C
struct Unk8004C7E4 {
    // size: 0x14
    struct Key {
        /* 0x00 */ f32 _00;         // value at the start
        /* 0x04 */ f32 _04;         // value at the end
        /* 0x08 */ GScolor<u8> _08; // color at the start; the next key has that at the end
        /* 0x0C */ u8 _unk0c[0x4];
        /* 0x10 */ f32 _10; // duration
    };

    /* 0x00 */ u8 _unk00[0x4];
    /* 0x04 */ s32 _04;    // key count
    /* 0x08 */ Key _08[1]; // as many as the key count
};

// Data of PROGRAM_EFFECT_NEEDLES, read by the function at 0x8004C4D4.
// size: >= 0x20
struct Unk8004C4D4 {
    /* 0x00 */ u8 _unk00[0x4];
    /* 0x04 */ u16 _04; // Needles::_24 is 1 if this is 1, else 0
    /* 0x06 */ u8 _unk06[0x2];
    /* 0x08 */ GSvec2 _08;
    /* 0x10 */ GScolor<u8> _10;
    /* 0x14 */ u8 _unk14[0x4];
    /* 0x18 */ void *_18;
    /* 0x1C */ GStexture *_1c; // made from _18
};

// Data of PROGRAM_EFFECT_DECAL, read by the function at 0x8004CC2C.
// size: >= 0x30
struct Unk8004CC2C {
    // Bit 1: the texture scrolls. 2: random angle. 3: projected on the pokemon instead of the ground.
    /* 0x00 */ u32 _00;
    /* 0x04 */ u8 _unk04[0x14];
    /* 0x18 */ GSvec2 _18; // size, or scale of the texture coordinates when projected
    /* 0x20 */ u8 _unk20[0x8];
    /* 0x28 */ void *_28;
    /* 0x2C */ GStexture *_2c; // made from _28
};

// Data of PROGRAM_EFFECT_PROJECTION, read by the function at 0x8004D2F4.
// size: >= 0x28
struct Unk8004D2F4 {
    /* 0x00 */ u32 _00; // bits 0 and 1: repeat and mirror in S; bits 2 and 3: the same in T
    /* 0x04 */ u8 _unk04[0x4];
    /* 0x08 */ GSvec2 _08; // scale of the texture coordinates
    /* 0x10 */ GSvec2 _10; // scroll speed
    /* 0x18 */ f32 _18;    // time at which the fade out starts
    /* 0x1C */ u8 _unk1c[0x4];
    /* 0x20 */ void *_20;
    /* 0x24 */ GStexture *_24; // made from _20
};

// Data after an EFT_SEQ_NODE_PROGRAM, followed by the data of its effect.
// size: 0x8
struct Unk80048E90 {
    /* 0x00 */ u16 _00; // which program effect
    /* 0x02 */ u8 _unk02[0x6];

    // The data of the effect: the type T that belongs to _00
    template <typename T>
    T *getData() {
        return (T *)(this + 1);
    }
};

// Data after an EFT_SEQ_NODE_LENS_FLARE.
// size: >= 0x14
struct Unk80048FC0 {
    /* 0x00 */ u8 _unk00[0x4];
    /* 0x04 */ s32 _04; // number of the node "attach_glf"
    /* 0x08 */ u8 _unk08[0x4];
    /* 0x0C */ _UnkLensFlareData_1 *_0c;
    /* 0x10 */ s32 _10; // GSlensFlare handle
};

// Data after an EFT_SEQ_NODE_SOUND.
// size: >= 0xE
struct Unk8004AC50 {
    /* 0x00 */ u8 _unk00[0x4];
    /* 0x04 */ s32 _04; // sound id
    /* 0x08 */ u8 _unk08[0x4];
    /* 0x0C */ s16 _0c; // volume; 0 stands for 1
};

// Data after an EFT_SEQ_NODE_EVENT.
// size: >= 0x10
struct Unk8004A820 {
    /* 0x00 */ u8 _unk00[0x4];
    /* 0x04 */ u32 _04; // which event
    /* 0x08 */ u32 _08; // arguments of the script function of event 10
    /* 0x0C */ u32 _0c;
};

// Track of an effect sequence file. The pointers are offsets like those of a node.
// size: 0x20
struct Unk8004879C {
    /* 0x00 */ u32 _00; // Unk800478E4::fn_80048350 uses section 1 of the animation if bit 1 is set, 2 if bit 2 is
    /* 0x04 */ u8 _unk04[0x1];
    /* 0x05 */ u8 _05; // which animation of the pokemon
    /* 0x06 */ u8 _unk06[0x2];
    /* 0x08 */ Unk8004879C *_08; // previous track
    /* 0x0C */ Unk8004879C *_0c; // next track
    /* 0x10 */ Unk80048B54 *_10; // first node
    /* 0x14 */ void *_14;
    /* 0x18 */ f32 _18; // time at which the track starts
    /* 0x1C */ u8 _unk1c[0x4];
};

// Header of an effect sequence file.
// size: >= 0x20
struct Unk800489C4 {
    /* 0x00 */ u8 _unk00[0xC];
    /* 0x0C */ bool _0c; // the offsets of the file are already replaced by pointers
    /* 0x0D */ u8 _unk0d[0x3];
    /* 0x10 */ u32 _10; // track count
    /* 0x14 */ u32 _14; // node count
    /* 0x18 */ u32 _18; // offset of the tracks
    /* 0x1C */ f32 _1c;
};

// Loaded effect sequence file, one of the 48 of 8004D724.
// size: 0x9C
class Unk80048728 {
public:
    /* 0x00 */ bool _00; // in use
    /* 0x01 */ bool _01; // _04 is freed with the object
    /* 0x04 */ void *_04;
    /* 0x08 */ char _08[0x80]; // file name
    /* 0x88 */ u32 _88;        // number of sequences that play the file
    /* 0x8C */ u32 _8c;        // fsys id
    /* 0x90 */ u32 _90;        // file id
    /* 0x94 */ Unk800489C4 *_94;
    /* 0x98 */ Unk8004879C *_98;

    // Turns an offset of the file into a pointer.
    template <typename T>
    void fixPointer(T **pointer) {
        if (*pointer != NULL) {
            *pointer = (T *)((u8 *)_04 + (u32)*pointer);
        }
    }

    Unk80048728();
    ~Unk80048728();

    // TODO Names
    u32 getTrackCount() const {
        return _94 != NULL ? _94->_10 : 0;
    }

    u32 getNodeCount() const {
        return _94 != NULL ? _94->_14 : 0;
    }

    void fn_8004879C();
    bool fn_80048864(char *fileName);
    bool fn_80048908(u32 fsysId, u32 fileId);
    bool fn_800489C4(void *file);
    void fn_80048B54(Unk80048B54 *node, u32 *count);
    void fn_80048CD8(Unk80048B54 *node);
    void fn_80048D98(Unk80048B54 *node);
    void fn_80048D9C(Unk80048B54 *node);
    void fn_80048DC4(Unk80048B54 *node);
    void fn_80048E04(Unk80048B54 *node);
    void fn_80048E50(Unk80048B54 *node);
    void fn_80048E90(Unk80048B54 *node);
    void fn_80048FB4(Unk80048B54 *node);
    void fn_80048FB8(Unk80048B54 *node);
    void fn_80048FBC(Unk80048B54 *node);
    void fn_80048FC0(Unk80048B54 *node);
    void fn_8004900C(Unk80048B54 *node);
    f32 fn_80049058();
};
