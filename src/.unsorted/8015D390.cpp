#include ".unsorted/8015D390.hpp"

#include "common.hpp"

extern u8 lbl_8063F018;

// TODO Name: once fn_8015D580 returns TRUE, the title goes to its state 30 if this is TRUE, and to 35 otherwise.
BOOL fn_8015E62C() {
    return lbl_8063F018;
}

#include "common.hpp"

extern u8 lbl_80488300[];

// TODO Name: returns the message that the title shows in its states 30 and 35, or 0xFFFFFFFF for none.
u32 fn_8015F660() {
    return *(u32 *)(lbl_80488300 + 0x18);
}
