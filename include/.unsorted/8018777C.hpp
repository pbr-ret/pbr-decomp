#pragma once

#include ".unsorted/8017CC8C.hpp"

#include <revolution/types.h>

BOOL fn_8019BE08(Unk8048DFA8 *trainer, Unk8048DFB8 *battler, u32 battleType);

inline u32 fn_8018E388(Unk8063F248 *field) {
    if (field == NULL) {
        return 0;
    }
    return field->fieldConditionsMask;
}
