// Imported from SMGCommunity/Petari (CC0), src/RVL_SDK/mtx/vec.c
#include ".unsorted/8027CCC4.hpp"

#include <revolution/mtx.h>

extern "C" {

// clang-format off
#define V1_XY   fp2
#define V1_Z    fp3
#define V2_XY   fp4
#define V2_Z    fp5
#define D1_XY   fp6
#define D1_Z    fp7

asm void PSVECAdd
(
    const register Vec *vec1,
    const register Vec *vec2,
    register Vec *dst
)
{
    nofralloc;

    psq_l     V1_XY,  0(vec1), 0, 0;
    psq_l     V2_XY,  0(vec2), 0, 0;
    ps_add  D1_XY, V1_XY, V2_XY;
    psq_st    D1_XY,  0(dst), 0, 0;
    psq_l     V1_Z,   8(vec1), 1, 0;
    psq_l     V2_Z,   8(vec2), 1, 0;
    ps_add  D1_Z, V1_Z, V2_Z;
    psq_st    D1_Z,   8(dst), 1, 0;

    blr
}

asm void PSVECSubtract
(
    const register Vec *vec1,
    const register Vec *vec2,
          register Vec *dst
)
{
    nofralloc
    psq_l     V1_XY,  0(vec1), 0, 0;
    psq_l     V2_XY,  0(vec2), 0, 0;
    ps_sub  D1_XY, V1_XY, V2_XY;
    psq_st    D1_XY, 0(dst), 0, 0;
    psq_l     V1_Z,   8(vec1), 1, 0;
    psq_l     V2_Z,   8(vec2), 1, 0;
    ps_sub  D1_Z, V1_Z, V2_Z;
    psq_st    D1_Z,  8(dst), 1, 0;

    blr
}

void PSVECScale
(
    const register Vec *src,
          register Vec *dst,
          register f32 mult
)
{
    register f32    vxy, vz, rxy, rz;

    asm
    {
        psq_l     vxy, 0(src), 0, 0
        psq_l     vz,  8(src), 1, 0
        ps_muls0    rxy, vxy, mult
        psq_st    rxy, 0(dst), 0, 0
        ps_muls0    rz,  vz,  mult
        psq_st    rz,  8(dst), 1, 0
    }

}
// clang-format on

} // extern "C"
