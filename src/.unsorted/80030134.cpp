#include ".unsorted/80030134.hpp"

#include ".unsorted/800447E4.hpp"

#include "common.hpp"

// TODO Script functions that get one of the texts of Unk8063EAA8 by its index.
s32 fn_80030134(Unk80025390 *script, s32 function, Unk8022898C *args, Unk8022898C *result) {
    Unk8063EAA8 *texts = fn_80044848();
    switch (function) {
        case 17:
            if (texts->get_000(args[1].toInt())) {
                result->_00 = SCRIPT_VALUE_80044B64;
                result->_02 = 0;
                result->_04 = args[1].toInt();
            }
            break;
        case 18:
            if (texts->get_780(args[1].toInt())) {
                // Not SCRIPT_VALUE_80044A04, which fn_80030BA0 asks for
                result->_00 = SCRIPT_VALUE_80044B64;
                result->_02 = 0;
                result->_04 = args[1].toInt();
            }
            break;
    }
    return SCRIPT_CALL_DONE;
}
