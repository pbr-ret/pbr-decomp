#include ".unsorted/802674CC.hpp"

#include "decomp.h"

#include "common.hpp"

using namespace gsapi;

// TODO fn_80164E3C and fn_80164EA8 copy this buffer from and to the one of fn_8015F704.
Unk802674CC *WiFiNetwork::fn_802674CC() {
    return &_0F00;
}

// TODO Size of the buffer of fn_802674CC.
s32 WiFiNetwork::fn_802674D4() {
    return sizeof(_0F00);
}

// TODO User data given to the DWC library, at the start of the buffer of fn_802674CC.
Unk80333578 *WiFiNetwork::fn_802674DC() {
    return &_0F00._000;
}

// TODO Length of the friend list given to the DWC library.
s32 WiFiNetwork::fn_80267504() {
    return ARRAY_LENGTH(_0F00._040);
}

// TODO Size of the friend list given to the DWC library.
s32 WiFiNetwork::fn_8026750C() {
    return sizeof(_0F00._040);
}

// TODO fn_80164EA8 copies the buffer of fn_802674CC out when this is set.
s32 WiFiNetwork::fn_80267688() {
    return _1C2C;
}

// TODO Called by fn_80164E3C and fn_80164EA8 once the buffer of fn_802674CC is copied.
void WiFiNetwork::fn_802676A8() {
    _1C2C = 0;
}
