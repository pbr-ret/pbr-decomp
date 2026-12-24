#include ".unsorted/80167994.hpp"

#include ".unsorted/80163674.hpp"
#include ".unsorted/80165534.hpp"

#include "common.hpp"

// TODO Name: gsapi::WiFi callback, set with fn_8025EB60 by fn_8016315C
void fn_80167994(u8 idx, void *data, u16 size) {
    Unk80165894 *found = fn_80164C2C(idx);
    if (found != NULL) {
        fn_80166C3C(found, data);
    }
}

// TODO Name: gsapi::WiFi callback, set with fn_8025EB68
void fn_801679D0(u8 idx, void *data, u16 size) {}

// TODO Name: gsapi::WiFi callback, set with fn_8025EB70
void fn_801679D4(u8 idx, void *data, u16 size) {}
