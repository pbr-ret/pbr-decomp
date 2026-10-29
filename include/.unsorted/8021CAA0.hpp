#pragma once

#include <revolution.h>

struct GSposNrm;
struct GSposNbt;

extern "C" {
// TODO Paired-single skinning: transforms count positions of src by mtx into dst
void fn_8021CAA0(const ROMtx mtx, const Vec *src, Vec *dst, u16 count);
// TODO Paired-single skinning: blends count positions of src between mtx0 and mtx1 by the u16 weights
void fn_8021CC54(const ROMtx mtx0, const ROMtx mtx1, const u16 *weights, const Vec *src, Vec *dst, u16 count);
}

// TODO Paired-single skinning: transforms count vertices of src by mtx into dst
void fn_8021CAFC(const ROMtx mtx, const GSposNrm *src, GSposNrm *dst, u16 count);
void fn_8021CB80(const ROMtx mtx, const GSposNbt *src, GSposNbt *dst, u16 count);
// TODO Paired-single skinning: blends count vertices of src between mtx0 and mtx1 by the u16 weights
void fn_8021CD98(const ROMtx mtx0, const ROMtx mtx1, const u16 *weights, const GSposNrm *src, GSposNrm *dst, u16 count);
void fn_8021CF04(const ROMtx mtx0, const ROMtx mtx1, const u16 *weights, const GSposNbt *src, GSposNbt *dst, u16 count);
