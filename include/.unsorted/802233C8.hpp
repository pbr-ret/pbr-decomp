#pragma once

#include "gs/GSmath.hpp"

#include <revolution.h>

extern GSmtx lbl_804932B0; // the identity
extern GSmtx lbl_804932E0; // scales by 0

// TODO Name; rotation matrix from three angles; order (0 to 5) is the order of the axes
GSmtx *fn_802233C8(GSmtx *mtx, const GSvec *angles, s32 order);
