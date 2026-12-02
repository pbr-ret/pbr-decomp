#pragma once

#include "gs/GSmath.hpp"

// Names from XD's map (GSmath/GSmtx44.o), which has these three unmangled.
extern "C" {
void GSmtx44Frustum(GSmtx44 *m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 f);
void GSmtx44Ortho(GSmtx44 *m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 f);
void GSmtx44Perspective(GSmtx44 *m, f32 fovY, f32 aspect, f32 n, f32 f);
}
