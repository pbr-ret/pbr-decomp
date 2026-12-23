#include ".unsorted/8025FFF8.hpp"

#include ".unsorted/8025E86C.hpp"

#include "common.hpp"

using namespace gsapi;

// TODO Cancels the reception id.
s32 WiFi::fn_802604F8(u16 id) {
    return fn_8025FF0C(id);
}

// TODO Cancels the sending id.
s32 WiFi::fn_802609BC(u16 id) {
    return fn_8025FDCC(id);
}
