#pragma once

#include <revolution/types.h>

struct GSvec;
struct Unk8022DD34;
struct Unk80036F88;
struct Unk800478E4;

s32 fn_8022DD34(Unk8022DD34 *arg0);
f32 fn_8022DD78(Unk8022DD34 *arg0);

// A value of the script interpreter.
// size: 0x8
struct Unk8022DD34 {
    // Type of the value: 1 integer, 2 float, 3 string, 4 vector, 7 array, 0x21 model (Unk80036F88), 0x2A text
    // (Unk80044B64), 0x2B message (Unk80044A04), 0x2C effect sequence (Unk800478E4), 0x2D particle. 0x2A and 0x2B hold
    // an index, 0x2D an id.
    /* 0x0 */ s16 _0;
    /* 0x2 */ u16 _2;
    /* 0x4 */ union {
        s32 asInt;
        f32 asFloat;
        char *asString;
        GSvec *asVec;
        void *asArray;
        Unk80036F88 *asModel;
        Unk800478E4 *asSequence;
    } _4;

    // Out of line in unit 800284B0 as fn_80028554.
    void setInt(s32 value) {
        _0 = 1;
        _4.asInt = value;
    }

    void setArray(void *value) {
        _0 = 7;
        _4.asArray = value;
    }

    // Out of line in unit 800284B0 as fn_8002A34C.
    void setFloat(f32 value) {
        _0 = 2;
        _4.asFloat = value;
    }

    // Out of line in unit 800284B0 as fn_8002A29C. fn_8022DD34 converts a string with atoi and reports "integer convert
    // error" for any other type.
    s32 toInt() {
        if (_0 == 1) {
            return _4.asInt;
        }
        if (_0 == 2) {
            return _4.asFloat;
        }
        return fn_8022DD34(this);
    }

    // Out of line in unit 800284B0 as fn_8002A378. fn_8022DD78 converts a string with atof and reports "single convert
    // error" for any other type.
    f32 toFloat() {
        if (_0 == 1) {
            return _4.asInt;
        }
        if (_0 == 2) {
            return _4.asFloat;
        }
        return fn_8022DD78(this);
    }
};
