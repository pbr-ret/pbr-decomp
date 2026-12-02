#include ".unsorted/80223694.hpp"

#include "common.hpp"

void GSmtx44Frustum(GSmtx44 *m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 f) {
    MTXFrustum(m->mMatrix, t, b, l, r, n, f);
}

void GSmtx44Ortho(GSmtx44 *m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 f) {
    MTXOrtho(m->mMatrix, t, b, l, r, n, f);
}

void GSmtx44Perspective(GSmtx44 *m, f32 fovY, f32 aspect, f32 n, f32 f) {
    MTXPerspective(m->mMatrix, fovY, aspect, n, f);
}
