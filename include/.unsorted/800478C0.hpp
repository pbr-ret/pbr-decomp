#pragma once

#include ".unsorted/80048728.hpp"

#include <revolution/types.h>

namespace eftseq {
class EftSeqNode;
}
struct Unk80036F88;
class GScamera;

// Playing effect sequence.
// size: 0x38
class Unk800478E4 {
public:
    /* 0x00 */ u32 _00; // flags, bit 0: in use
    /* 0x04 */ u8 _unk04[0x4];
    /* 0x08 */ u32 _08; // number of elements of _30
    /* 0x0C */ f32 _0c;
    /* 0x10 */ u8 _unk10[0x8];
    /* 0x18 */ f32 _18;
    /* 0x1C */ f32 _1c;
    /* 0x20 */ u32 _20; // index of the viewport, see fn_80033B7C
    /* 0x24 */ Unk80048728 *_24;
    /* 0x28 */ u8 _unk28[0x4];
    /* 0x2C */ void *_2c;
    /* 0x30 */ eftseq::EftSeqNode **_30; // nodes
    /* 0x34 */ Unk80036F88 *_34;         // the pokemon that it is played on

    Unk800478E4();
    ~Unk800478E4();

    // TODO Names
    // The node with this index, or NULL
    eftseq::EftSeqNode *fn_80047A48(u16 index);
    void fn_80047AA8();
    // The camera of the viewport
    GScamera *fn_800481A0();
    // Stops the sequence
    void fn_800482AC();
    void fn_80048350(f32 deltaTime);
};
