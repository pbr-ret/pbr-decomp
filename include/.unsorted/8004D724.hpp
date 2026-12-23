#pragma once

#include ".unsorted/8004E9F0.hpp"

#include <revolution/types.h>

struct Unk800478E4;
struct Unk8004DF4C;

// Owner of the effect sequences, particles and decals.
// size: 0x3694
struct Unk8063EAF0 {
    /* 0x0000 */ u8 _unk0000[0x34C0];
    /* 0x34C0 */ Unk8004E9F0 _34c0;
    /* 0x3510 */ u8 _unk3510[0x184];
};

Unk8063EAF0 *fn_8004D80C();
// TODO Name; takes a free entry for the effect sequence of a file, unless the file has one
void fn_8004DB54(Unk8063EAF0 *pool, u32 fsysId, u32 fileId);
// TODO Name; frees the entry of the effect sequence of a file
void fn_8004DBBC(Unk8063EAF0 *pool, u32 fsysId, u32 fileId);
// TODO Name; takes a free entry of the particle pool, or returns NULL
Unk8004DF4C *fn_8004DC50(Unk8063EAF0 *pool);
// TODO Name; gives an entry back to the particle pool
void fn_8004DCAC(Unk8063EAF0 *pool, Unk8004DF4C *entry);
// TODO Name; takes a free effect sequence of the pool, or returns NULL
Unk800478E4 *fn_8004DD98(Unk8063EAF0 *pool);
// TODO Name; stops an effect sequence and gives it back to the pool
void fn_8004DDCC(Unk8063EAF0 *pool, Unk800478E4 *sequence);
// TODO Name; the particle entry with this id, or NULL
Unk8004DF4C *fn_8004DE28(Unk8063EAF0 *pool, u32 id);
