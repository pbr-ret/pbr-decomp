#pragma once

#include ".unsorted/8004E9F0.hpp"

#include <revolution/types.h>

// Owner of the effect sequences, particles and decals.
// size: 0x3694
struct Unk8063EAF0 {
    /* 0x0000 */ u8 _unk0000[0x34C0];
    /* 0x34C0 */ Unk8004E9F0 _34c0;
    /* 0x3510 */ u8 _unk3510[0x184];
};

Unk8063EAF0 *fn_8004D80C();
