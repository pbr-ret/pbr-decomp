#include ".unsorted/80164CE8.hpp"

#include ".unsorted/80163674.hpp"
#include ".unsorted/8025DF80.hpp"

#include "common.hpp"

// TODO Probably belongs to 80163674: when it is inline in the structure, the compiler emits it after the static
// initializer of that unit, which is this address. That unit would then end at 0x80164D04.
Unk80164CE8::Unk80164CE8() {
    _00 = 0;
    _02 = 0;
    _04 = 0;
    _08 = NULL;
    _4C = 0;
}

// TODO Name: called by 8011E1FC and 80165534; 0 when the WiFiMPDL object has accepted fn_80263A70
s32 fn_80164D04() {
    if (Unk8025DF80::fn_8025DFD0()->fn_8025E0A8() != 2) {
        return -1;
    }
    if (Unk8025DF80::fn_8025DFD0()->fn_8025E314()->fn_80263960() <= 0) {
        return -1;
    }
    if (Unk8025DF80::fn_8025DFD0()->fn_8025E314()->fn_80263A70() != 0) {
        return -2;
    }
    fn_80163764();
    return 0;
}

// TODO Name: whether the WiFiMPDL object is the active one
BOOL fn_80164D78() {
    return Unk8025DF80::fn_8025DFD0()->fn_8025E0A8() == 2;
}

// TODO Name: called while fn_80164D78 is false; 1 once every expected player of 80163674 is ready or the wait is over
s32 fn_80164DA8() {
    if (fn_80163794() && fn_801638B4()) {
        Unk8025DF80::fn_8025DFD0()->fn_8025E30C()->fn_80261ADC();
        return 1;
    }
    if (Unk8025DF80::fn_8025DFD0()->fn_8025E314()->fn_80263674() > 30) {
        Unk8025DF80::fn_8025DFD0()->fn_8025E30C()->fn_80261ADC();
        return 1;
    }
    return 0;
}
