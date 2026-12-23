#include ".unsorted/80228B0C.hpp"

#include ".unsorted/80024DBC.hpp"
#include ".unsorted/80025390.hpp"
#include ".unsorted/80226364.hpp"
#include "gs/GScache.hpp"
#include "main.hpp"

#include <string.h>

#include "common.hpp"

Unk80228B0C::Unk80228B0C() {
    fn_80228B8C();
    _14 = NULL;
    _1C = NULL;
}

// TODO Makes the script object, unless there is one.
void Unk80228B0C::fn_80228B48() {
    if (!_14) {
        _14 = fn_80024DBC();
    }
}

// TODO Returns the script object.
Unk80025390 *Unk80228B0C::fn_80228B84() {
    return _14;
}

// TODO Resets the floor, but keeps the script object.
void Unk80228B0C::fn_80228B8C() {
    _00 = 0;
    _08 = 0;
    _10 = 0;
    _11 = 0;
    _18 = 1;
    _220 = 0;
    _1C = NULL;
    memset(_20, 0, sizeof(_20));
}

// TODO Marks the floor as entered; read back by fn_80228BF8.
void Unk80228B0C::fn_80228BC0() {
    _10 = 1;
    _11 = 0;
}

// TODO Marks the floor as left.
void Unk80228B0C::fn_80228BD4() {
    _10 = 0;
    _11 = 1;
}

// TODO Clears both marks.
void Unk80228B0C::fn_80228BE8() {
    _10 = 0;
    _11 = 0;
}

// TODO Returns 1 if the floor was entered, 2 if it was left, else 3.
u32 Unk80228B0C::fn_80228BF8() {
    if (_10 != 0) {
        return 1;
    }
    u32 result = 3;
    if (_11 != 0) {
        result = 2;
    }
    return result;
}

// TODO Sets the id of the floor, and a thread id made from it.
void Unk80228B0C::fn_80228C24(u32 floorId) {
    _04 = floorId;
    _00 = floorId + 0x5001;
}

// TODO Sets the thread id, also in the thread.
void Unk80228B0C::fn_80228C34(u32 id) {
    _00 = id;
    if (_1C != NULL) {
        _1C->mID = id + 0x2000;
    }
}

// TODO Sets _08 and _0C.
void Unk80228B0C::fn_80228C50(u32 x, u32 y) {
    _08 = x;
    _0C = y;
}

// TODO Suspends the thread.
void Unk80228B0C::fn_80228C5C() {
    if (_1C != NULL) {
        _1C->suspendThread();
    }
}

// TODO Resumes the thread.
void Unk80228B0C::fn_80228C70() {
    if (_1C != NULL) {
        _1C->resumeThread();
    }
}

// TODO Frees the files.
void Unk80228B0C::fn_80228C84() {
    for (Unk80228B0C_20 *file = _20; file != _20 + 64; file++) {
        if (file->mFsysId) {
            GScache::freeFileCacheEntry(file->mFsysId, file->mFileId);
        }
    }
    memset(_20, 0, sizeof(_20));
}

// TODO Runs the script for a frame.
void Unk80228B0C::fn_80228CF8() {
    if (_14) {
        _14->fn_8022ABA8(fn_8000739C());
    }
}

Unk80228D38::Unk80228D38(u32 count) {
    _00 = new Unk80228B0C[count];
    _04 = 0;
    _08 = count;
    for (u32 i = 0; i < count; i++) {
        _00[i].fn_80228B48();
    }
}

Unk80228D38::~Unk80228D38() {
    if (_00) {
        delete _00; // BUG: should be delete[]
        _00 = NULL;
    }
}

// TODO Enters a floor.
Unk80228B0C *Unk80228D38::fn_80228E44(u32 floorId) {
    _04++;
    Unk80228B0C *floor = getCurrent();
    floor->fn_80228B8C();
    floor->fn_80228BC0();
    floor->fn_80228C24(floorId);
    return floor;
}

// TODO Goes back to the previous floor.
Unk80228B0C *Unk80228D38::fn_80228EAC() {
    _04--;
    Unk80228B0C *floor = getCurrent();
    floor->fn_80228BD4();
    return floor;
}

// TODO Returns 1 or 2 for floors of the kinds 3 and 4, else 0.
s32 Unk80228D38::fn_80228EF4() {
    Unk80228B0C *floor = getCurrent();
    if (!lbl_8063F644) {
        return 0;
    }
    u8 kind = lbl_8063F644->fn_8000AC44(floor->_04)->fn_8000AACC();
    if (kind == 3) {
        return 1;
    }
    s32 result = 0;
    if (kind == 4) {
        result = 2;
    }
    return result;
}

// TODO Returns the data of the current floor.
gsapi::GSfloor *Unk80228D38::fn_80228F80() {
    Unk80228B0C *current = getCurrent();
    if (!lbl_8063F644) {
        return NULL;
    }
    gsapi::GSfloor *floor = lbl_8063F644->fn_8000AC44(current->_04);
    return floor;
}

// TODO See Unk80228B0C::fn_80228BF8.
u32 Unk80228D38::fn_80228FC0() {
    return getCurrent()->fn_80228BF8();
}

// TODO Sets _220 of the current floor.
void Unk80228D38::fn_80228FD4(u32 value) {
    getCurrent()->_220 = value;
}

// TODO See Unk80228B0C::fn_80228C50.
void Unk80228D38::fn_80228FEC(u32 x, u32 y) {
    getCurrent()->fn_80228C50(x, y);
}

// TODO Sets the thread id of the current floor and resumes its thread.
void Unk80228D38::fn_80229000(u32 id) {
    Unk80228B0C *floor = getCurrent();
    floor->fn_80228C34(id);
    floor->fn_80228C70();
}

// TODO Suspends the threads of the current floor.
void Unk80228D38::fn_80229044() {
    GSthreadManager::sInstance->suspendThread(getCurrent()->_00);
    getCurrent()->fn_80228C5C();
}

// TODO Resumes the threads of the current floor.
void Unk80228D38::fn_80229098() {
    GSthreadManager::sInstance->resumeThread(getCurrent()->_00);
    getCurrent()->fn_80228C70();
}
