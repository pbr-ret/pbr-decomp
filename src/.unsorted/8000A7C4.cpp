#include ".unsorted/8000A7C4.hpp"

#include ".unsorted/8000AAC4.hpp"
#include ".unsorted/8000ADC0.hpp"
#include ".unsorted/80024DBC.hpp"
#include "gs/GScache.hpp"
#include "gs/GSfsys.hpp"
#include "gs/GSmem.hpp"
#include "main.hpp"

#include <stdlib.h>

#include "common.hpp"

/* 0x8063E940 */ static Unk8000AA04 *lbl_8063E940;

void free(void *ptr) {
    GSmem::freeToHeap(gUnkHeap2, ptr);
}

FloorGlobalFuntion::~FloorGlobalFuntion() {}

void FloorGlobalFuntion::fn_8000A810(u32 floorId, u32) {}

// TODO Runs "preprocess" of the scripts, and plays the sound of the floor.
void FloorGlobalFuntion::fn_8000A814(u32 floorId, u32) {
    _04 = true;
    Unk80024914 *scripts = lbl_8063E9B0;
    if (scripts) {
        fn_80025278(scripts, 1, "preprocess", floorId, 0, 0, 0);
    }
    PBRFloor *floor = fn_8000AB3C();
    if (floor) {
        switch (floor->fn_8000AACC()) {
            case 1:
            case 2:
            case 3: break;
            case 4:
                GSfsys::loadFsys(12);
                if (scripts) {
                    fn_800252EC(scripts, 0, "preprocess", floorId, 0, 0, 0);
                }
                break;
        }
        if (fn_8000708C() && floor->fn_8000AB24()) {
            fn_8000B170(floor->fn_8000AB24(), 0, 1.f);
        }
    }
}

// TODO Runs "main" of the script of the floor once.
void FloorGlobalFuntion::fn_8000A91C(u32 floorId, u32) {
    if (_04) {
        _04 = false;
        if (lbl_8063E9B0) {
            fn_80025278(lbl_8063E9B0, 1, "main", floorId, 0, 0, 0);
        }
    }
}

// TODO Runs "postprocess" of the script of the floor, and frees the archive that fn_8000A814 loads.
void FloorGlobalFuntion::fn_8000A95C(u32 floorId, u32) {
    if (lbl_8063E9B0) {
        fn_80025278(lbl_8063E9B0, 1, "postprocess", floorId, 0, 0, 0);
    }
    GSfsys::fn_80249890(12);
    GScache::freeFsysCacheEntries(12);
}

void FloorGlobalFuntion::fn_8000A9B4(u32 floorId, u32) {}

// TODO Called by fn_8000AC94; creates the module once.
void fn_8000A9B8() {
    if (lbl_8063F640 && !lbl_8063E940) {
        lbl_8063E940 = new Unk8000AA04();
    }
}

Unk8000AA04::Unk8000AA04() {
    if (!lbl_8063F640) {
        return;
    }
    _00 = new FloorGlobalFuntion();
    if (lbl_8063F640->_00) {
        lbl_8063F640->_00->fn_802280E8(0, 0, _00);
    }
}
