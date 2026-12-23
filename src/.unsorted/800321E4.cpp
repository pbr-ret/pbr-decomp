#include ".unsorted/800321E4.hpp"

#include ".unsorted/8000ADC0.hpp"
#include "gs/GSrender.hpp"

#include "common.hpp"

// TODO Converts seconds to frames.
u32 fn_800321E4(f32 seconds) {
    return seconds * GSrender::sInstance->getRefreshRate();
}

// TODO Script functions that play and stop sounds.
s32 fn_80032228(Unk80025390 *script, s32 function, Unk8022898C *args, Unk8022898C *result) {
    switch (function) {
        case 17: result->setInt(fn_8000B170(args[1].toInt(), fn_800321E4(args[2].toFloat()), args[3].toFloat())); break;
        case 18: {
            s32 sound = args[1].toInt();
            fn_8000B46C(sound, fn_800321E4(args[2].toFloat()));
            break;
        }
        case 19: result->setInt(fn_8000B4C0(args[1].toInt())); break;
    }
    return SCRIPT_CALL_DONE;
}
