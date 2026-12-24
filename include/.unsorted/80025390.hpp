#pragma once

#include ".unsorted/80032E60.hpp"
#include ".unsorted/8022910C.hpp"
#include ".unsorted/8022D72C.hpp"
#include "gs/GScolor.hpp"
#include "gs/GSmath.hpp"

#include <revolution/types.h>

// State of the GSscript interpreter that runs a script.
// size: >= 0x144
struct Unk8002A3F4 {
    /* 0x000 */ u8 _unk0[0x10];
    // Value returned to the script by the current command
    /* 0x010 */ Unk8022DD34 _10;
    /* 0x018 */ u8 _unk18[0x120];
    // The vector of _10, when it is one
    /* 0x138 */ GSvec _138;
};

// Name known from RTTI; derives from GSscript::Tiga.
// size: 0xAA0
class AppScript : public GSscript::Tiga {
public:
    // The file of the script, 0 for none
    /* 0x98C */ u32 mFsysId;
    /* 0x990 */ u32 mFileId;
    // Id under which fn_800254EC gives _998 to the file cache
    /* 0x994 */ u32 _994;
    // The animation sequences of the script, read from its chunk "MTBL"
    /* 0x998 */ Unk80032E60 _998;
    // Where the commands convert a value to a string
    /* 0x9A0 */ char _9A0[0x100];

    AppScript();

    // vtable pointer: 0x988
    /* 0x08 */ virtual s32 fn_80229E94(s32 type, s32 command, Unk8022DD34 *args, Unk8022DD34 *result);
    /* 0x0C */ virtual s32 fn_80229E9C(s32 command, Unk8022DD34 *args, Unk8022DD34 *result);
    /* 0x10 */ virtual s32 fn_80229EA4(Unk8022DD34 *result, s32 id);
    /* 0x14 */ virtual s32 fn_80229EAC();
    /* 0x18 */ virtual void fn_8022D708(CChank *blocks);
    /* 0x1C */ virtual void fn_8022D704();
    /* 0x20 */ virtual ~AppScript();

    // Out of line in unit 800284B0 as fn_8002A3F4.
    void setResult(const GSvec &value) {
        _914->_138 = value;
        _914->_10._4.asVec = &_914->_138;
        _914->_10._0 = 4;
    }
};

// Kinds of the requests that the scripts send to the thread fn_80027ED4.
enum Unk80025478Kind {
    REQUEST_NONE = 0,
    // fn_8003D0C0: model, trainer, arg2
    REQUEST_TRAINER_MODEL = 2,
    // The model of a species: model, species, arg2, then the values of _514, _512 and _518
    REQUEST_SPECIES_MODEL = 3,
    // fn_8004577C: place, trainer, arg2
    REQUEST_FILL_PLACE = 6,
    // fn_80045814: place, arg1
    REQUEST_CLEAR_PLACE = 7,
    // fn_80045890: place, species, arg2, then the values of _514, _512 and _518
    REQUEST_FILL_SPECIES_PLACE = 8,
    // fn_80037924: model, fsys id, file id
    REQUEST_FILE_MODEL = 9,
    // fn_8004E234: id of the particle, fsys id, file id
    REQUEST_PARTICLE = 10,
};

// A request to the thread that the constructor of AppScript creates.
// size: 0x20
struct Unk80025478 {
    /* 0x00 */ u32 _0; // Unk80025478Kind
    /* 0x04 */ union {
        u32 asInt; // place on the field, or id of the particle
        Unk80036F88 *asModel;
    } _4;
    /* 0x08 */ u32 _8;
    /* 0x0C */ u32 _C[5];

    // Out of line in unit 80025390 as fn_80025478.
    Unk80025478() {
        _0 = REQUEST_NONE;
        _4.asInt = 0;
        _8 = 0;
    }
};

// A ring buffer of requests; it is full when only one entry is free.
// size: 0x10
template <typename T>
struct Unk8002A864 {
    /* 0x0 */ s32 _0; // number of entries
    /* 0x4 */ s32 _4; // first entry to read
    /* 0x8 */ s32 _8; // next entry to write
    /* 0xC */ T *_C;

    Unk8002A864(s32 capacity) {
        _C = NULL;
        _4 = 0;
        _8 = 0;
        _0 = capacity;
        _C = new T[capacity];
    }

    bool isEmpty() const {
        return _8 == _4;
    }

    // Out of line in unit 800284B0 as fn_8002A864.
    bool push(const T &request) {
        s32 index = _8;
        s32 next = index + 1;
        next = next >= _0 ? 0 : next;
        if (next == _4) {
            return false;
        }
        _C[index] = request;
        _8 = next;
        return true;
    }

    bool pop(T *request) {
        if (isEmpty()) {
            return false;
        }
        s32 index = _4;
        *request = _C[index];
        _4 = index + 1 >= _0 ? 0 : index + 1;
        return true;
    }
};

extern Unk8002A864<Unk80025478> *lbl_8063E9C0;

// TODO Name; loads the script of a cached file
void fn_800254EC(AppScript *script, u32 fsysId, u32 fileId);
// TODO Name; gives the animation sequences of the script to the object of unit 8003E03C
void fn_8002569C(AppScript *script);
// TODO Name; writes format to buffer, with args for its conversions; a size of 0 stands for 0x100
BOOL fn_80027B4C(AppScript *script, char *buffer, u32 size, const char *format, Unk8022DD34 *args);
// TODO Name; whether the thread fn_80027ED4 has a request. fn_8016A7E0 waits until it returns FALSE when a battle ends
// with the result 7.
BOOL fn_80027ECC();
// TODO Name; the thread that loads what the scripts ask for with the requests of lbl_8063E9C0
void *fn_80027ED4(void *arg0);
// TODO Name; the vector of the value, the position of a model, or a number in x and y of a static vector
GSvec *fn_800282E0(Unk8022DD34 *value);
// TODO Name; writes the value to buffer and returns it
char *fn_800283B0(Unk8022DD34 *value, char *buffer);

// Out of line in unit 800284B0 as fn_8002A850, after the constructor of GScolor<u8>, where the compiler puts the
// members of class templates.
// TODO Remove once GScolor has this function.
template <typename T>
struct Unk8002A850 {
    static void set(GScolor<T> &color, T r, T g, T b, T a) {
        color.r = r;
        color.g = g;
        color.b = b;
        color.a = a;
    }
};

// Out of line in unit 800284B0 as fn_8002A3D8.
inline GSvec *toVec(Unk8022DD34 *value) {
    if (value->_0 == 4) {
        return value->_4.asVec;
    }
    return fn_800282E0(value);
}

// Out of line in unit 800284B0 as fn_8002A570.
inline char *toString(Unk8022DD34 *value, char *buffer) {
    if (value->_0 == 3) {
        return value->_4.asString;
    }
    return fn_800283B0(value, buffer);
}
