#pragma once

#include "gs/GSmath.hpp"

#include <revolution.h>

// TODO Name; rotation matrix from three angles; order (0 to 5) is the order of the axes
void fn_802233C8(GSmtx *mtx, const GSvec *angles, s32 order);
