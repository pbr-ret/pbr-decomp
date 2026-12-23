#include ".unsorted/80032BC8.hpp"

#include ".unsorted/8000ADC0.hpp"

#include "common.hpp"

// TODO Script functions for the announcer of the battles.
s32 fn_80032BC8(Unk80025390 *script, s32 function, Unk8022898C *args, Unk8022898C *result) {
    switch (function) {
        case 17: fn_80021EC4(fn_8000C7E8(), 0, args[1].toInt()); break;
        case 33:
            if (args[1]._00 == SCRIPT_VALUE_INT) {
                fn_80021EC4(fn_8000C7E8(), 4, args[1].toInt());
            } else {
                fn_80021EC4(fn_8000C7E8(), 4, 0);
            }
            break;
        case 34: fn_80021EC4(fn_8000C7E8(), 5, 0); break;
        case 35: fn_80021EC4(fn_8000C7E8(), 6, 0); break;
        case 36: fn_80021EC4(fn_8000C7E8(), 7, 0); break;
        case 37: fn_80021EC4(fn_8000C7E8(), 8, 0); break;
        case 38: fn_80021EC4(fn_8000C7E8(), 9, 0); break;
        case 39: fn_80021EC4(fn_8000C7E8(), 10, 0); break;
        case 40: fn_80021EC4(fn_8000C7E8(), 11, 0); break;
        case 49: fn_80021EC4(fn_8000C7E8(), 12, args[1].toInt()); break;
        case 50: fn_800247AC((u16)args[1].toInt()); break;
        case 51: fn_800248A0((u16)args[1].toInt()); break;
        default: fn_80021EC4(fn_8000C7E8(), 13, 0); break;
    }
    return SCRIPT_CALL_DONE;
}
