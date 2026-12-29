// Imported from SMGCommunity/Petari (CC0), src/RVL_SDK/mtx/vec.c
#include ".unsorted/8027CE24.hpp"

#include <revolution/mtx.h>

extern "C" {

// TODO C_VECHalfAngle: its last statement copies a Vec with integer registers, which the compiler does only in C.

// Not in the imported source: written from the original binary.
void C_VECReflect(const Vec *src, const Vec *normal, Vec *dst) {
    Vec back, unitNormal;
    f32 cosA;

    back.x = -src->x;
    back.y = -src->y;
    back.z = -src->z;

    PSVECNormalize(&back, &back);
    PSVECNormalize(normal, &unitNormal);
    cosA = PSVECDotProduct(&back, &unitNormal);

    dst->x = 2.0f * unitNormal.x * cosA - back.x;
    dst->y = 2.0f * unitNormal.y * cosA - back.y;
    dst->z = 2.0f * unitNormal.z * cosA - back.z;
    PSVECNormalize(dst, dst);
}

// clang-format off
f32 PSVECDistance( const register Vec *a, const register Vec *b )
{
    register f32    v0yz, v1yz, v0xy, v1xy;
    register f32    dyz, dxy, sqdist, rdist;
    register f32    nwork0, nwork1;
    register f32    c_half, c_three, c_zero;

    asm
    {
        psq_l       v0yz, 4(a), 0, 0
        psq_l       v1yz, 4(b), 0, 0
        ps_sub      dyz, v0yz, v1yz

        psq_l       v0xy, 0(a), 0, 0
        psq_l       v1xy, 0(b), 0, 0
        ps_mul      dyz, dyz, dyz
        ps_sub      dxy, v0xy, v1xy
    }
    c_half  = 0.5F;

    asm
    {
        ps_madd     sqdist, dxy, dxy, dyz
        fsubs       c_zero, c_half, c_half
        ps_sum0     sqdist, sqdist, dyz, dyz
        fcmpu       cr0, c_zero, sqdist
        beq-        __exit
    }
    c_three = 3.0F;

    asm
    {
        frsqrte     rdist, sqdist
        fmuls       nwork0, rdist, rdist
        fmuls       nwork1, rdist, c_half
        fnmsubs     nwork0, nwork0, sqdist, c_three
        fmuls       rdist, nwork0, nwork1
        fmuls       sqdist, sqdist, rdist

    __exit:
    }

    return sqdist;
}
// clang-format on

} // extern "C"
