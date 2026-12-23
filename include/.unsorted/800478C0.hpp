#pragma once

#include <revolution/types.h>

struct Unk80036F88;

// A playing effect sequence, one of the 48 of unit 8004D724.
// size: 0x38
struct Unk800478E4 {
    /* 0x00 */ u32 _00; // bit 0: in use
    /* 0x04 */ u8 _unk04[0x8];
    /* 0x0C */ f32 _0c;
    /* 0x10 */ f32 _10;
    /* 0x14 */ u8 _unk14[0xC];
    /* 0x20 */ u32 _20;
    /* 0x24 */ u8 _unk24[0x10];
    /* 0x34 */ Unk80036F88 *_34;
};

// TODO Name; loads the sequence of a file, returns whether it was found
BOOL fn_80047B7C(Unk800478E4 *sequence, char *fileName);
// TODO Name; the same with the file of an fsys archive
BOOL fn_80047BDC(Unk800478E4 *sequence, u32 fsysId, u32 fileId);
void fn_80047EE4(Unk800478E4 *sequence, Unk80036F88 *model);
// TODO Name; fn_80048208 with _10, at most 0
void fn_800481EC(Unk800478E4 *sequence);
// TODO Name; starts the sequence, _0c is set to arg1
void fn_80048208(Unk800478E4 *sequence, f32 arg1);
// TODO Name; bit 1 of _00 if arg1 is 0, or 0
BOOL fn_8004828C(Unk800478E4 *sequence, s32 arg1);
// TODO Name; clears bit 1 of _00
void fn_800482AC(Unk800478E4 *sequence);
