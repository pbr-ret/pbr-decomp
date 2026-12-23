#pragma once

#include ".unsorted/8022D72C.hpp"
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
class AppScript {
public:
    /* 0x000 */ u8 _unk0[0x914];
    /* 0x914 */ Unk8002A3F4 *_914;
    /* 0x918 */ u8 _unk918[0x88];
    // Where the commands convert a value to a string
    /* 0x9A0 */ char _9A0[0x100];

    // Out of line in unit 800284B0 as fn_8002A3F4.
    void setResult(const GSvec &value) {
        _914->_138 = value;
        _914->_10._4.asVec = &_914->_138;
        _914->_10._0 = 4;
    }
};

// A request to the thread that fn_80025390 creates.
// size: 0x20
struct Unk80025478 {
    // Kind of the request, 0 for none
    /* 0x00 */ s32 _0;
    /* 0x04 */ u32 _4;
    /* 0x08 */ u32 _8;
    /* 0x0C */ u32 _C[5];

    // Out of line in unit 80025390 as fn_80025478.
    Unk80025478() : _0(0), _4(0), _8(0) {}
};

// A ring buffer of requests; it is full when only one entry is free.
// size: 0x10
struct Unk8002A864 {
    /* 0x0 */ s32 _0; // number of entries
    /* 0x4 */ s32 _4; // first entry to read
    /* 0x8 */ s32 _8; // next entry to write
    /* 0xC */ Unk80025478 *_C;

    // Out of line in unit 800284B0 as fn_8002A864.
    bool push(const Unk80025478 &request) {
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
};

extern Unk8002A864 *lbl_8063E9C0;

BOOL fn_80027ECC();
// TODO Name; the vector of the value, the position of a model, or a number in x and y of a static vector
GSvec *fn_800282E0(Unk8022DD34 *value);
// TODO Name; writes the value to buffer and returns it
char *fn_800283B0(Unk8022DD34 *value, char *buffer);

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
