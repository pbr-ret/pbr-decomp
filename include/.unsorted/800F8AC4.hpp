#pragma once

#include "ds/pokemon.hpp"
#include "gs/GSmath.hpp"

#include <revolution/types.h>

struct Unk800F8AC4 {
    /* 0x00 */ u8 unk00[0xCC];
    /* 0xCC */ u32 _CC;
    // size: unknown
};

/* lbl_8063D530 */ extern Unk800F8AC4 *lbl_8063D530;

// Pokemon after or before the shown one, or NULL; index is updated.
typedef BoxPokemon *(*Unk800F9404Callback0)(BoxPokemon *boxMon, u32 *index, BOOL previous);
// Whether there is a Pokemon after or before the shown one.
typedef BOOL (*Unk800F9404Callback1)(BoxPokemon *boxMon, u32 index, BOOL previous);

// How the status screen places and scales the model of a species.
// size: 0x10
struct Unk80418508 {
    /* 0x0 */ GSvec _0;
    /* 0xC */ f32 _c;
};

/* 0x80418508 */ extern Unk80418508 lbl_80418508[495]; // indexed by species

void fn_800F8B04();
void fn_800F8BF4(u32 arg0);
void fn_800F92D8();
void fn_800F9404(
    BoxPokemon *boxMon, BoxPokemon *arg1, u32 index, Unk800F9404Callback0 callback0, Unk800F9404Callback1 callback1);
u32 fn_800F95AC();
void fn_80101C18();
