#include ".unsorted/8038F1CC.hpp"

/* 0x8063CE34 */ Unk8063CE34 lbl_8063CE34;

// TODO Name; stores in each row of _30 the length of its range
void fn_8038F1CC(Unk8063CE34 *tables) {
    for (u32 i = 0; i < tables->_30.fn_80395A88(); i++) {
        tables->_30.fn_80395B40(i, tables->_30.fn_80395AD8(i) - tables->_30.fn_80395AA4(i) + 1);
    }
}
