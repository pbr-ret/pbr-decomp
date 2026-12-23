#pragma once

#include <revolution/types.h>

class GStexture;

// TODO Names; these load, start, look at and free the movie of an archive.
void fn_80259798(u32 fsysId, bool param2, bool inMemory, bool loop, GStexture *texture);
void fn_80259844(u32 fsysId);
void fn_802598A0(u32 fsysId);
bool fn_802598D8(u32 fsysId);
