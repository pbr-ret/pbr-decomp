#include ".unsorted/8025716C.hpp"

#include "common.hpp"

extern "C" {

u8 fn_8025821C(u8 *p) {
    return *(u8 *)(p + 0x69);
}
}

// TODO Name: does nothing. Called by 800097D8 when the HOME menu opens, and by fn_80007090 of main.cpp when it reports
// a disc error.
void fn_80259930() {}

// TODO Name: does nothing. Called by 800097D8 when the HOME menu closes, and by fn_80007164 of main.cpp when it clears
// the disc error.
void fn_80259934() {}
