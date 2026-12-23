#pragma once

#include ".unsorted/80050324.hpp"
#include "gs/GSmath.hpp"

class GScamera;

// size: >= 0xD70
struct Unk80036F88 {
    /* 0x000 */ u32 _00;
    /* 0x004 */ eftseq::AnimNode<f32> _004[15];
    /* 0x220 */ eftseq::AnimNodeSpring _220[3];
    /* 0x460 */ u8 _unk460[0xB0];
    /* 0x510 */ u16 _510;
    /* 0x512 */ u8 _unk512[0x6E4];
    /* 0xBF6 */ u8 _BF6;
    /* 0xBF7 */ u8 _unkBF7;
    /* 0xBF8 */ u16 _BF8;
    /* 0xBFA */ u8 _unkBFA[0x56];
    /* 0xC50 */ u32 _C50;
    /* 0xC54 */ u32 _C54;
    /* 0xC58 */ u8 _unkC58[0x18];
    /* 0xC70 */ f32 _C70;
    /* 0xC74 */ u8 _unkC74[0x40];
    /* 0xCB4 */ GSvec _CB4;
    /* 0xCC0 */ GSvec _CC0;
    /* 0xCCC */ GSvec _CCC;
    /* 0xCD8 */ u8 _unkCD8[0x2C];
    /* 0xD04 */ u8 _D04;
    /* 0xD05 */ u8 _unkD05[0x5F];
    /* 0xD64 */ f32 _D64;
    /* 0xD68 */ f32 _D68;
    /* 0xD6C */ f32 _D6C;
};

// TODO Name; _CB4, a position, or zero without an object at 0xC04
GSvec fn_800387E0(Unk80036F88 *arg0);
// TODO Name; _CC0, whose y unit 800400E8 uses as a yaw, or zero without an object at 0xC04
GSvec fn_80038A94(Unk80036F88 *arg0);
BOOL fn_80039090(Unk80036F88 *arg0, s32 arg1, f32 arg2);
s32 fn_800396D4(Unk80036F88 *arg0);
// TODO Name; fn_8003B674 for the node that fn_80039838 gives for kind
GSvec fn_8003989C(Unk80036F88 *arg0, u32 kind);
// TODO Name; a length read from the node 0x15 or 0x17, for arg1 0 or 1
f32 fn_8003A5EC(Unk80036F88 *arg0, s32 arg1);
// TODO Name; position of a node, or zero
GSvec fn_8003B674(Unk80036F88 *arg0, s32 index);
GScamera *fn_8003CE88(Unk80036F88 *arg0, s32 arg1);

extern "C" {
void fn_8003D82C(Unk80036F88 *obj, u32 kind);

// TODO Replace with proper imports
void fn_8003D4D4(Unk80036F88 *obj, u32 kind);
}
