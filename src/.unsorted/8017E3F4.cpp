#include ".unsorted/8017E3F4.hpp"

#include ".unsorted/8011C974.hpp"
#include ".unsorted/801BF200.hpp"
#include "gs/GSmath.hpp"

#include "common.hpp"

// TODO Called by fn_801862C4, which uses the value as an index into the table of functions at 0x804211E0.
u8 fn_8017E3F4(u32 arg0) {
    Unk8011C974 *obj = fn_8011C974();
    return obj->_0118._04[arg0];
}

// TODO Called by fn_801862C4, which skips the entry of fn_8017E3F4 when this is 0.
u8 fn_8017E428(u32 arg0) {
    Unk8011C974 *obj = fn_8011C974();
    return obj->_0118._08[arg0];
}

// TODO Writes the slots of the Pokemon that fn_8017E4EC can still pick to slots and returns their number: all of them
// (0), those with bit 6 (1), with bit 5 (2) or with neither (3).
u8 fn_8017E45C(Unk80058EA0_1FC **mons, u8 *slots, u32 arg2) {
    u8 count = 0;
    for (u8 i = 0; i < MAX_PARTY_SIZE; i++) {
        Unk80058EA0_1FC *mon = mons[i];
        if (mon != NULL && mon->_8a_7) {
            if (arg2 == 0) {
            } else if (arg2 == 1) {
                if (!mon->_8a_6) {
                    continue;
                }
            } else if (arg2 == 2) {
                if (!mon->_8a_5) {
                    continue;
                }
            } else if (arg2 == 3) {
                if (mon->_8a_6 || mon->_8a_5) {
                    continue;
                }
            }
            slots[count++] = i;
        }
    }
    return count;
}

// TODO Called by fn_8016E72C to pick at random the Pokemon that an opponent brings to the battle. arg3 is the 0x8 value
// of the fn_8011C974 object. Those with bit 6 come first and those with bit 5 last, one or two of each.
void fn_8017E4EC(Unk80058EA0 *arg0, u8 *order, u8 count, s32 arg3) {
    Unk80058EA0_1FC *mons[MAX_PARTY_SIZE];
    u8 slots[MAX_PARTY_SIZE];
    u8 orderCount = 0;
    u8 count1;
    u8 count2;
    u8 found;
    u8 pick;
    u8 i;

    for (i = 0; i < MAX_PARTY_SIZE; i++) {
        mons[i] = NULL;
        order[i] = 0xFF;
        slots[i] = i;
    }

    for (i = 0; i < MAX_PARTY_SIZE; i++) {
        if (arg0->_1fc[i]._8a_7) {
            slots[i] = i;
            mons[i] = &arg0->_1fc[i];
        }
    }

    count1 = fn_8017E45C(mons, slots, 1);
    count2 = fn_8017E45C(mons, slots, 2);

    if (fn_801C170C() == 1) {
        if (count1 > 1) {
            count1 = 1;
        }
        if (count2 > 1) {
            count2 = 1;
        }
    } else if (arg3 == 1 || arg3 == 1) {
        // The original has one compare with 1, then a beq and a bne. The second condition can never be true.
        if (count1 > 2) {
            count1 = 2;
        }
        if (count2 > 2) {
            count2 = 2;
        }
    } else {
        if (count1 > 1) {
            count1 = 1;
        }
        if (count2 > 1) {
            count2 = 1;
        }
    }

    if (fn_801C16A0() == 1) {
        while (TRUE) {
            if (orderCount >= count) {
                return;
            }
            found = 0;
            for (i = 0; i < MAX_PARTY_SIZE; i++) {
                Unk80058EA0_1FC *mon = mons[i];
                if (mon != NULL && mon->_8a_7) {
                    slots[found++] = i;
                }
            }
            if (found == 0) {
                return;
            }
            pick = fn_8017E900() % found;
            order[orderCount] = slots[pick];
            mons[slots[pick]] = NULL;
            orderCount++;
        }
    }

    i = 0;
    while (TRUE) {
        if (i >= count1) {
            break;
        }
        found = fn_8017E45C(mons, slots, 1);
        if (found == 0) {
            break;
        }
        pick = fn_8017E900() % found;
        order[orderCount] = slots[pick];
        mons[slots[pick]] = NULL;
        orderCount++;
        i++;
    }

    while (TRUE) {
        if (orderCount >= count - count2) {
            break;
        }
        found = fn_8017E45C(mons, slots, 3);
        if (found == 0) {
            break;
        }
        pick = fn_8017E900() % found;
        order[orderCount] = slots[pick];
        mons[slots[pick]] = NULL;
        orderCount++;
    }

    i = 0;
    while (TRUE) {
        if (i >= count2) {
            break;
        }
        found = fn_8017E45C(mons, slots, 2);
        if (found == 0) {
            break;
        }
        pick = fn_8017E900() % found;
        order[orderCount] = slots[pick];
        mons[slots[pick]] = NULL;
        orderCount++;
        i++;
    }

    while (TRUE) {
        if (orderCount >= count) {
            break;
        }
        found = 0;
        for (i = 0; i < MAX_PARTY_SIZE; i++) {
            Unk80058EA0_1FC *mon = mons[i];
            if (mon != NULL && mon->_8a_7) {
                slots[found++] = i;
            }
        }
        if (found == 0) {
            break;
        }
        pick = fn_8017E900() % found;
        order[orderCount] = slots[pick];
        mons[slots[pick]] = NULL;
        orderCount++;
    }
}

// TODO Random number of the opponents: called by units 8017E954 to 8019BEC4.
u16 fn_8017E900() {
    u32 *seed = GSmath::getRandSeed();
    *seed = *seed * 0x343FD + 0x269EC3;
    return *seed >> 16;
}
