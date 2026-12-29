#include ".unsorted/8000AAC4.hpp"

#include ".unsorted/8000A7C4.hpp"
#include ".unsorted/80225E44.hpp"
#include ".unsorted/8038F424.hpp"
#include "gs/GSthread.hpp"
#include "main.hpp"

extern DataTableHeader lbl_8044E5B0;
extern Unk8000AAC4Sub lbl_8044E5E0[]; // rows of lbl_8044E5B0

/* 0x8063E948 */ static PBRFloorData *lbl_8063E948;

// TODO Sets the row of the table.
void PBRFloor::fn_8000AAC4(Unk8000AAC4Sub *row) {
    _04 = row;
}

// TODO Returns the kind of floor.
s32 PBRFloor::fn_8000AACC() {
    return _04->_05;
}

// TODO Name
u32 PBRFloor::fn_8000AAD8() {
    return _04->_08;
}

// TODO Name: returns the same as fn_8000AAD8
u32 PBRFloor::fn_8000AAE4() {
    return _04->_08;
}

// TODO Returns the id of the floor.
u32 PBRFloor::fn_8000AAF0() {
    return _04->_06;
}

// TODO Name
BOOL PBRFloor::fn_8000AAFC() {
    return _04->_10 < 0;
}

// TODO Returns the id of the scene file.
u32 PBRFloor::fn_8000AB0C() {
    return _04->_0C;
}

// TODO Name
u32 PBRFloor::fn_8000AB18() {
    return _04->_02;
}

// TODO Returns the sound that fn_8000A814 plays.
u16 PBRFloor::fn_8000AB24() {
    return _04->_00;
}

// TODO Name
u8 PBRFloor::fn_8000AB30() {
    return _04->_03;
}

// TODO Returns the current floor.
PBRFloor *fn_8000AB3C() {
    return (PBRFloor *)lbl_8063F640->fn_802275FC(lbl_8063F640->fn_8022683C());
}

PBRFloorData::PBRFloorData() {
    Unk8000AAC4Sub *row = lbl_8044E5E0;
    _04 = &lbl_8044E5B0;
    _08 = new PBRFloor[_04->rowCount];
    for (u32 i = 0; i < _04->rowCount; i++, row++) {
        _08[i].fn_8000AAC4(row);
    }
}

// TODO Finds a floor by its id.
gsapi::GSfloor *PBRFloorData::fn_8000AC44(u32 id) {
    PBRFloor *floor = getFloors();
    for (u32 i = 0; i < _04->rowCount; i++, floor++) {
        if (id == _08[i]._04->_06) {
            return floor;
        }
    }
    return NULL;
}

// TODO Called once by main; creates the floors and their manager.
void fn_8000AC94() {
    lbl_8063E948 = new PBRFloorData();
    fn_802276A4(4, 0x20, lbl_8063E948);
    lbl_8063F640->fn_802265DC(1);
    fn_8000A9B8();
}

// TODO Thread that fn_8000AD18 creates; it does nothing.
static void *fn_8000ACE8(void *) {
    while (true) {
        GSthreadManager::sInstance->sleepCurrentThread();
        GSthreadManager::sInstance->sleepCurrentThread();
        GSthreadManager::sInstance->sleepCurrentThread();
        GSthreadManager::sInstance->sleepCurrentThread();
    }
}

// TODO First callback of lbl_80474F0C; creates the thread of the floor.
static void fn_8000AD18(u32 floorId, u32) {
    fn_80227574(fn_8000ACE8, (void *)floorId, 0x2000, 9, 1);
}

// TODO Second callback of lbl_80474F0C; changes to floor 2000.
static void fn_8000AD34(u32, u32) {
    if (lbl_8063E8FC) {
        lbl_8063F640->fn_802267A8(2000);
    }
}

// TODO Third callback of lbl_80474F0C.
static void fn_8000AD50(u32, u32) {
    GSthreadManager::sInstance->fn_80224584(false);
}

// Callbacks of floor 1.
/* 0x80474F0C */ static Unk80225E44 lbl_80474F0C(1, fn_8000AD18, fn_8000AD34, fn_8000AD50);
