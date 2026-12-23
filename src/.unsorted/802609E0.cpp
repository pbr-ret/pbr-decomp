#include ".unsorted/802609E0.hpp"

#include ".unsorted/8025E86C.hpp"

#include "common.hpp"

using namespace gsapi;

// TODO Name: flags 1, 2, 4 and 8 are tested in 8025F07C
void Unk8026419C::fn_802609F0(u8 flags) {
    _06 = flags;
}

// TODO Name
u8 Unk8026419C::fn_802609F8() {
    return _06;
}

// TODO Name: the bit that fn_80260A00 sets when the other console ends the transfer
BOOL Unk8026419C::fn_80260A10() {
    return _07 & 1;
}
