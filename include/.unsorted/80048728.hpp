#pragma once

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

// Values of Unk80048E90::_00, named after the RTTI of the eftseq class fn_8004AF3C creates for each of them.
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
    /* 0x00 */ u8 _unk00[0x8];
    /* 0x08 */ u16 _08; // index in the nodes of the sequence
    /* 0x0A */ u16 _0a; // type
    /* 0x0C */ u8 _unk0c[0x10];
    /* 0x1C */ void *_1c;
    /* 0x20 */ Unk80048B54 *_20; // next node
    /* 0x24 */ void *_24;
    /* 0x28 */ Unk80048B54 *_28; // first child
    /* 0x2C */ void *_2c;
    /* 0x30 */ u8 _unk30[0x8];
};

// Data after an EFT_SEQ_NODE_MODEL.
// size: >= 0x14
struct Unk80048D9C {
    /* 0x00 */ u8 _unk00[0xC];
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

// Data of PROGRAM_EFFECT_NEEDLES, read by fn_8004C4D4.
// size: >= 0x20
struct Unk8004C4D4 {
    /* 0x00 */ u8 _unk00[0x18];
    /* 0x18 */ void *_18;
    /* 0x1C */ GStexture *_1c; // made from _18
};

// Data of PROGRAM_EFFECT_DECAL, read by fn_8004CC2C.
// size: >= 0x30
struct Unk8004CC2C {
    /* 0x00 */ u8 _unk00[0x28];
    /* 0x28 */ void *_28;
    /* 0x2C */ GStexture *_2c; // made from _28
};

// Data of PROGRAM_EFFECT_PROJECTION, read by fn_8004D2F4.
// size: >= 0x28
struct Unk8004D2F4 {
    /* 0x00 */ u32 _00; // bits 0 and 1: repeat and mirror in S; bits 2 and 3: the same in T
    /* 0x04 */ u8 _unk04[0x1C];
    /* 0x20 */ void *_20;
    /* 0x24 */ GStexture *_24; // made from _20
};

// Data after an EFT_SEQ_NODE_PROGRAM.
// size: >= 0x38
struct Unk80048E90 {
    /* 0x00 */ u16 _00; // which program effect
    /* 0x02 */ u8 _unk02[0x6];
    /* 0x08 */ union {
        Unk8004C4D4 needles;
        Unk8004CC2C decal;
        Unk8004D2F4 projection;
    };
};

// Data after an EFT_SEQ_NODE_LENS_FLARE.
// size: >= 0x14
struct Unk80048FC0 {
    /* 0x00 */ u8 _unk00[0xC];
    /* 0x0C */ _UnkLensFlareData_1 *_0c;
    /* 0x10 */ s32 _10; // GSlensFlare handle
};

// Track of an effect sequence file. The pointers are offsets like those of a node.
// size: 0x20
struct Unk8004879C {
    /* 0x00 */ u8 _unk00[0x8];
    /* 0x08 */ void *_08;
    /* 0x0C */ void *_0c;
    /* 0x10 */ Unk80048B54 *_10; // first node
    /* 0x14 */ void *_14;
    /* 0x18 */ u8 _unk18[0x8];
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
