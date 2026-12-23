// Imported from koopthekoopa/wii-ipl (CC0), libs/RVL_SDK/src/mtx/vec.c
// PSVECMag and PSVECDotProduct from SMGCommunity/Petari (CC0), src/RVL_SDK/mtx/vec.c
#include <math.h>
#include <revolution/mtx.h>

// clang-format off

void C_VECNormalize(const Vec* src, Vec* unit) {
    f32 mag;

    mag = (src->z * src->z) + ((src->x * src->x) + (src->y * src->y));

    mag = 1.0f/ sqrtf(mag);
    unit->x = src->x * mag;
    unit->y = src->y * mag;
    unit->z = src->z * mag;
}

void PSVECNormalize(const register Vec* src, register Vec* unit) {
    register float c_half = 0.5f;
    register float c_three = 3.0f;
    register float v1_xy;
    register float v1_z;
    register float xx_zz;
    register float xx_yy;
    register float sqsum;
    register float rsqrt;
    register float nwork0;
    register float nwork1;

    asm {
        psq_l v1_xy, 0x0(src), 0, 0
        ps_mul xx_yy, v1_xy, v1_xy
        psq_l v1_z, 0x8(src), 1, 0
        ps_madd xx_zz, v1_z, v1_z, xx_yy
        ps_sum0 sqsum, xx_zz, v1_z, xx_yy
        frsqrte rsqrt, sqsum
        fmuls nwork0, rsqrt, rsqrt
        fmuls nwork1, rsqrt, c_half
        fnmsubs nwork0, nwork0, sqsum, c_three
        fmuls rsqrt, nwork0, nwork1
        ps_muls0 v1_xy, v1_xy, rsqrt
        psq_st v1_xy, 0x0(unit), 0, 0
        ps_muls0 v1_z, v1_z, rsqrt
        psq_st v1_z, 0x8(unit), 1, 0
    }
}

// Not in the imported source: written from the original binary.
f32 PSVECSquareMag(register Vec* v) {
    register f32 xy, z;

    asm {
        psq_l xy, Vec.x(v), 0, 0
        ps_mul xy, xy, xy
        lfs z, Vec.z(v)
        ps_madd z, z, z, xy
        ps_sum0 z, z, xy, xy
    }

    return z;
}

f32 PSVECMag ( const register Vec *v )
{
    register f32    vxy, vzz, sqmag;
    register f32    rmag, nwork0, nwork1;
    register f32    c_three, c_half, c_zero;

    c_half = 0.5F;

    asm
    {
        psq_l       vxy, 0(v), 0, 0
        ps_mul      vxy, vxy, vxy
        lfs         vzz, 8(v)
        fsubs       c_zero, c_half, c_half
        ps_madd     sqmag, vzz, vzz, vxy
        ps_sum0     sqmag, sqmag, vxy, vxy
        fcmpu       cr0, sqmag, c_zero
        beq-        __exit
        frsqrte     rmag, sqmag
    }
    c_three = 3.0F;

    asm
    {
        fmuls       nwork0, rmag, rmag
        fmuls       nwork1, rmag, c_half
        fnmsubs     nwork0, nwork0, sqmag, c_three
        fmuls       rmag, nwork0, nwork1
        fmuls       sqmag, sqmag, rmag

    __exit:
    }

    return sqmag;
}

asm f32 PSVECDotProduct(const register Vec *vec1, const register Vec *vec2)
{
    nofralloc;

    psq_l    fp2, 4(vec1), 0, 0;
    psq_l    fp3, 4(vec2), 0, 0;

    ps_mul   fp2, fp2, fp3;

    psq_l    fp5, 0(vec1), 0, 0;
    psq_l    fp4, 0(vec2), 0, 0;

    ps_madd  fp3, fp5, fp4, fp2;
    ps_sum0  fp1, fp3, fp2, fp2;

    blr;
}

void C_VECCrossProduct(const Vec* a, const Vec* b, Vec* axb) {
    Vec vTmp;

    vTmp.x = (a->y * b->z) - (a->z * b->y);
    vTmp.y = (a->z * b->x) - (a->x * b->z);
    vTmp.z = (a->x * b->y) - (a->y * b->x);
    axb->x = vTmp.x;
    axb->y = vTmp.y;
    axb->z = vTmp.z;
}

asm void PSVECCrossProduct(const register Vec* a, const register Vec* b, register Vec* axb) {
    psq_l f1, Vec.x(b), 0, 0
    lfs f2, Vec.z(a)
    psq_l f0, Vec.x(a), 0, 0
    ps_merge10 f6, f1, f1
    lfs f3, Vec.z(b)
    ps_mul f4, f1, f2
    ps_muls0 f7, f1, f0
    ps_msub f5, f0, f3, f4
    ps_msub f8, f0, f6, f7
    ps_merge11 f9, f5, f5
    ps_merge01 f10, f5, f8
    psq_st f9, Vec.x(axb), 1, 0
    ps_neg f10, f10
    psq_st f10, Vec.y(axb), 0, 0
}

// clang-format on
