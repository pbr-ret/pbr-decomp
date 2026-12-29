#pragma once

#include ".unsorted/80048728.hpp"

#include <revolution/types.h>

namespace eftseq {
class EftSeqNode;
}
struct Unk80036F88;
class GScamera;

// State of a track of a playing effect sequence. A track covers one animation of the pokemon.
// size: 0x24
struct Unk800478C0 {
    /* 0x00 */ Unk8004879C *_00;
    /* 0x04 */ Unk800478C0 *_04; // previous track
    /* 0x08 */ Unk800478C0 *_08; // next track
    /* 0x0C */ s32 _0c;          // index of the track
    // Bit 0: waits until bit 3 of Unk800478E4::_00 is set. 1: its animation is 0x11 or 0x12. 2: its nodes do not start.
    /* 0x10 */ u32 _10;
    /* 0x14 */ f32 _14; // time at which the track starts
    /* 0x18 */ f32 _18; // time at which its first node starts
    /* 0x1C */ f32 _1c; // duration of the blend into the animation
    /* 0x20 */ f32 _20; // time at which the animation starts

    Unk800478C0();
};

// Playing effect sequence.
// size: 0x38
class Unk800478E4 {
public:
    /* 0x00 */ u32 _00;                  // flags, bit 0: in use, bit 1: playing, bit 5: freed when it ends
    /* 0x04 */ u32 _04;                  // number of elements of _2c
    /* 0x08 */ u32 _08;                  // number of elements of _30
    /* 0x0C */ f32 _0c;                  // time
    /* 0x10 */ f32 _10;                  // time at which the first node starts
    /* 0x14 */ f32 _14;                  // added to the start times of the tracks and nodes
    /* 0x18 */ f32 _18;                  // time until bit 3 of _00 is set
    /* 0x1C */ f32 _1c;                  // time left
    /* 0x20 */ u32 _20;                  // index of the viewport, see fn_80033B7C
    /* 0x24 */ Unk80048728 *_24;         // file that it plays
    /* 0x28 */ Unk800478C0 *_28;         // next track to start
    /* 0x2C */ Unk800478C0 *_2c;         // tracks
    /* 0x30 */ eftseq::EftSeqNode **_30; // nodes
    /* 0x34 */ Unk80036F88 *_34;         // the pokemon that it is played on

    Unk800478E4();
    ~Unk800478E4();

    // TODO Names
    void fn_8004795C(Unk80048728 *file);
    // The node with this index, or NULL
    eftseq::EftSeqNode *fn_80047A48(u16 index);
    void fn_80047AA8();
    BOOL fn_80047B7C(char *fileName);
    BOOL fn_80047BDC(u32 fsysId, u32 fileId);
    void
    fn_80047C4C(Unk80048B54 *data, Unk8004879C *track, Unk80036F88 *pokemon, u32 trackIndex, f32 *firstStart, f32 time);
    void fn_80047EE4(Unk80036F88 *pokemon);
    GScamera *fn_800481A0();
    void fn_800481EC();
    void fn_80048208(f32 time);
    BOOL fn_8004828C(s32 arg1);
    // Stops the sequence
    void fn_800482AC();
    void fn_80048350(f32 deltaTime);
};
