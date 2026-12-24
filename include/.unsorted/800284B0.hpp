#pragma once

#include ".unsorted/80025390.hpp"
#include ".unsorted/8022D72C.hpp"

#include <revolution/types.h>

struct Unk80036F88;

// TODO Name; a callback for fn_8003C224, with an AppScript in arg2: runs its function "btlmodelipcallback"
void fn_800284B0(Unk80036F88 *model, u8 arg1, u32 arg2, u32 arg3);
// TODO Name; the commands of the scripts for the models of unit 80036F88
BOOL fn_80028564(AppScript *script, s32 command, Unk8022DD34 *args, Unk8022DD34 *result);
