#pragma once

#include ".unsorted/800478C0.hpp"
#include ".unsorted/80048728.hpp"
#include ".unsorted/8004DE88.hpp"
#include ".unsorted/8004E9F0.hpp"

#include <revolution/types.h>

// Owner of the effect sequences, particles and decals.
// size: 0x3694
class Unk8063EAF0 {
public:
    /* 0x0000 */ Unk80048728 _0000[48];
    /* 0x1D40 */ Unk800478E4 _1d40[48];
    /* 0x27C0 */ Unk8004DE88 _27c0[32];
    /* 0x34C0 */ Unk8004E9F0 _34c0;
    /* 0x3510 */ Unk8004F0BC _3510;

    Unk8063EAF0();

    void fn_8004D904();
    void fn_8004D96C();
    void fn_8004D9D8(f32 deltaTime);
    void fn_8004DA84();
    Unk80048728 *fn_8004DA88(char *name);
    void fn_8004DB54(u32 fsysId, u32 fileId);
    void fn_8004DBBC(u32 fsysId, u32 fileId);
    Unk80048728 *fn_8004DBE8(u32 fsysId, u32 fileId);
    Unk80048728 *fn_8004DC28();
    Unk8004DE88 *fn_8004DC50();
    void fn_8004DCAC(Unk8004DE88 *particle);
    void fn_8004DCCC();
    void fn_8004DD24();
    Unk800478E4 *fn_8004DD98();
    void fn_8004DDCC(Unk800478E4 *sequence);
    Unk8004DE88 *fn_8004DE28(u32 handle);
};

void fn_8004D724();
Unk8063EAF0 *fn_8004D80C();
void fn_8004D814();
void fn_8004D848();
