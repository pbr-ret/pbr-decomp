#pragma once

#include <revolution/mtx.h>

// The library is C code.
extern "C" {
void C_VECReflect(const Vec *src, const Vec *normal, Vec *dst);
}
