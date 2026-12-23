#include ".unsorted/80025390.hpp"

#include "common.hpp"

extern "C" {

extern u8 lbl_8063E9BF;

s32 fn_800254E4(void) {
    return 1;
}
s32 fn_80027B44(void) {
    return 0;
}
}

// TODO Name: fn_8016A7E0 waits until it returns FALSE when a battle ends with the result 7
BOOL fn_80027ECC() {
    return lbl_8063E9BF;
}
