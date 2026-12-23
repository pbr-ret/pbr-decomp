#include ".unsorted/8003E03C.hpp"

#include ".unsorted/80036F88.hpp"
#include ".unsorted/8038F1CC.hpp"
#include "gs/GScache.hpp"
#include "gs/GSfsys.hpp"
#include "main.hpp"

#include <string.h>

#include "common.hpp"

// TODO Defined by a gs unit that has no header for it yet.
extern "C" void fn_8023EB58(void *arg0, void (*arg1)(), void (*arg2)(), s32 arg3, s32 arg4);

extern void *lbl_8063F778;

/* 0x8063EA80 */ Unk8063EA80 *lbl_8063EA80;

// TODO Called once by fn_800477E8; creates the manager of the models and registers its callbacks.
void fn_8003E03C() {
    if (lbl_8063EA80) {
        delete lbl_8063EA80;
    }
    lbl_8063EA80 = new Unk8063EA80();
    fn_8023EB58(lbl_8063F778, fn_8003E124, fn_8003E158, 3, 0xc);
}

// TODO Frees all objects.
void fn_8003E0A0() {
    if (lbl_8063EA80) {
        for (s32 i = 0; i < 32; i++) {
            if (lbl_8063EA80->_10[i]) {
                delete lbl_8063EA80->_10[i];
                lbl_8063EA80->_10[i] = NULL;
            }
        }
    }
}

// TODO First callback registered by fn_8003E03C, updates the objects.
void fn_8003E124() {
    if (lbl_8063EA80) {
        fn_8003E4B8(lbl_8063EA80, fn_8000739C());
    }
}

// TODO Second callback registered by fn_8003E03C.
void fn_8003E158() {}

// TODO Accessor of the manager for the other units.
Unk8063EA80 *fn_8003E15C() {
    return lbl_8063EA80;
}

Unk8063EA80::Unk8063EA80() {
    _0 = 0;
    memset(_10, 0, sizeof(_10));
    _4 = &lbl_8063CE34._00;
    _8 = &lbl_8063CE34.speciesData;
}

// TODO Creates an object in a free place.
Unk80036F88 *fn_8003E1BC(Unk8063EA80 *arg0) {
    for (s32 i = 0; i < 32; i++) {
        if (!arg0->_10[i]) {
            arg0->_10[i] = new Unk80036F88();
            return arg0->_10[i];
        }
    }
    return NULL;
}

// TODO Frees an object, and the files of its model if no other object uses them.
void fn_8003E238(Unk8063EA80 *arg0, Unk80036F88 *object) {
    if (object) {
        u32 fsysId = object->_C48;
        for (s32 i = 0; i < 32; i++) {
            if (arg0->_10[i] == object) {
                delete object;
                arg0->_10[i] = NULL;
                if (fsysId != 0 && fsysId != 0xc && fn_8003E2F4(arg0, fsysId) == 0) {
                    GSfsys::fn_80249890(fsysId);
                    GScache::freeFsysCacheEntries(fsysId);
                }
                return;
            }
        }
    }
}

// TODO Counts the objects whose model comes from the fsys.
s32 fn_8003E2F4(Unk8063EA80 *arg0, u32 fsysId) {
    s32 count = 0;
    for (s32 i = 0; i < 32; i++) {
        if (arg0->_10[i] && fsysId == arg0->_10[i]->_C48) {
            count++;
        }
    }
    return count;
}

// TODO Sets the table read by fn_80032EEC, and makes the objects forget what they read from the last one.
void fn_8003E388(Unk8063EA80 *arg0, Unk80032E60 *arg1) {
    arg0->_c = arg1;
    for (s32 i = 0; i < 32; i++) {
        if (arg0->_10[i]) {
            arg0->_10[i]->_CB0 = NULL;
        }
    }
}

// TODO The table read by fn_80032EEC when the file of unit 80036F88 is not cached.
Unk80032E60 *fn_8003E42C(Unk8063EA80 *arg0) {
    return arg0->_c;
}

// TODO Index of the animation of a table row that has the role arg2, or 0xFFFF.
u16 fn_8003E434(Unk8063EA80 *arg0, u32 arg1, u16 arg2) {
    // Lets the row after the last one through.
    if (arg0->_4->fn_8039117C() < arg1) {
        return 0xffff;
    }
    u8 index = arg0->_4->fn_803912C4(arg1, arg2);
    if (index == 0xff) {
        return 0xffff;
    }
    return index;
}

// TODO Updates the objects, and frees those that asked for it.
void fn_8003E4B8(Unk8063EA80 *arg0, f32 deltaTime) {
    for (s32 i = 0; i < 32; i++) {
        Unk80036F88 *object = arg0->_10[i];
        if (object) {
            if (object->_00 & (1 << 8)) {
                fn_8003E238(arg0, object);
            } else {
                fn_8003B8D4(object, deltaTime);
            }
        }
    }
}

// TODO Index of the table row of a species.
s32 fn_8003E544(Unk8063EA80 *arg0, u16 species, u8 arg2, u32 arg3) {
    s32 result = -1;
    s32 count = arg0->_4->fn_8039117C();
    if (arg3 >= 2) {
        arg3 = 0;
    }
    for (s32 i = 0; i < count; i++) {
        u16 rowSpecies = arg0->_4->fn_80391198(i);
        u8 row2 = arg0->_4->fn_803911CC(i);
        u32 row3 = arg0->_4->fn_80391238(i);
        if (rowSpecies == species && row2 == arg2) {
            result = i;
            if (arg3 == row3) {
                return i;
            }
        }
    }
    return result;
}

// TODO A size class (0 to 6) of the species.
s32 fn_8003E610(Unk8063EA80 *arg0, u16 species) {
    s32 row = fn_8003E544(arg0, species, 0, 0xff);
    if (row >= 0) {
        return arg0->_4->fn_80391200(row);
    }
    return -1;
}

// TODO A value of the species that fn_80039718 compares with 100 to 2000.
s32 fn_8003E660(Unk8063EA80 *arg0, u16 species) {
    if (arg0->_8) {
        return arg0->_8->fn_80391DEC(species);
    }
    return -1;
}

// TODO Fsys ID of the model of a species.
u32 fn_8003E698(Unk8063EA80 *arg0, u16 species, u8 arg2, u16 arg3) {
    s32 row = fn_8003E544(arg0, species, arg2, arg3);
    if (row >= 0) {
        return arg0->_4->fn_80391318(row);
    }
    return 0;
}

// TODO File ID of the model of a species.
u32 fn_8003E6E0(Unk8063EA80 *arg0, u16 species, u8 arg2, u8 arg3, u16 arg4) {
    s32 row = fn_8003E544(arg0, species, arg3, arg4);
    if (row >= 0) {
        if (arg2) {
            return arg0->_4->fn_80391380(row);
        }
        return arg0->_4->fn_8039134C(row);
    }
    return 0;
}

// TODO Index of the node of a species that has the role kind.
s32 fn_8003E750(Unk8063EA80 *arg0, u16 species, s32 kind, u8 arg3, u8 arg4) {
    if (kind < 0) {
        return 0;
    }
    s32 row = fn_8003E544(arg0, species, arg3, arg4);
    if (row >= 0) {
        return arg0->_4->fn_80391270(row, kind);
    }
    return -1;
}

// TODO Index of the animation of a species that has the role kind.
u32 fn_8003E7C4(Unk8063EA80 *arg0, u16 species, s32 kind, u8 arg3, u8 arg4) {
    if (kind < 0) {
        kind = 0;
    }
    s32 row = fn_8003E544(arg0, species, arg3, arg4);
    if (row < 0) {
        row = 0;
    }
    return arg0->_4->fn_803912C4(row, kind);
}
