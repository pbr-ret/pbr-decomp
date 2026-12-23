#pragma once

#include <revolution/types.h>

struct GSvec;
struct Unk80036F88;

// Types of a script value, which Unk8022898C::_00 holds.
enum {
    SCRIPT_VALUE_INT      = 1,
    SCRIPT_VALUE_FLOAT    = 2,
    SCRIPT_VALUE_STRING   = 3,
    SCRIPT_VALUE_VECTOR   = 4,
    SCRIPT_VALUE_80036F88 = 0x21, // pointer to an Unk80036F88
    SCRIPT_VALUE_80044B64 = 0x2A, // index of an Unk80044B64
    SCRIPT_VALUE_80044A04 = 0x2B  // index of an Unk80044A04
};

// What a function called by a script returns.
enum {
    SCRIPT_CALL_DONE = 1,
    SCRIPT_CALL_WAIT = 2
};

// Value of a script: an argument or the result of a function.
// size: 0x8
struct Unk8022898C {
    /* 0x0 */ s16 _00; // type
    /* 0x2 */ s16 _02;
    /* 0x4 */ union {
        u32 _04;
        s32 asInt;
        f32 asFloat;
        const char *asString;
        GSvec *asVector;
        Unk80036F88 *as80036F88;
    };

    GSvec *fn_800282E0();                  // makes a vector of the other types
    s32 fn_8022DD34();                     // converts a string
    f32 fn_8022DD78();                     // converts a string
    const char *fn_800283B0(char *buffer); // writes the value to the buffer

    s32 toInt() {
        if (_00 == SCRIPT_VALUE_INT) {
            return asInt;
        }
        if (_00 == SCRIPT_VALUE_FLOAT) {
            return asFloat;
        }
        return fn_8022DD34();
    }

    f32 toFloat() {
        if (_00 == SCRIPT_VALUE_INT) {
            return asInt;
        }
        if (_00 == SCRIPT_VALUE_FLOAT) {
            return asFloat;
        }
        return fn_8022DD78();
    }

    GSvec *toVector() {
        if (_00 == SCRIPT_VALUE_VECTOR) {
            return asVector;
        }
        return fn_800282E0();
    }

    const char *toString(char *buffer) {
        if (_00 == SCRIPT_VALUE_STRING) {
            return asString;
        }
        return fn_800283B0(buffer);
    }

    void setInt(s32 value) {
        _00 = SCRIPT_VALUE_INT;
        asInt = value;
    }

    void setFloat(f32 value) {
        _00 = SCRIPT_VALUE_FLOAT;
        asFloat = value;
    }
};

// Runs the functions of a script file.
// size: 0x98C
struct Unk80228A54 {
    void fn_80229F44();
    u32 fn_8022A2B4(u32 function, Unk8022898C *args, s32 count, BOOL arg3);
    void fn_8022A9AC(u32 arg0);
    void fn_8022ABA8(f32 deltaTime);
    u32 fn_8022D02C(const char *name); // id of a function
    void fn_8022D6C0();

    /* 0x000 */ u8 _unk000[0x93C];
    /* 0x93C */ u8 _93C;
    /* 0x940 */ u32 _940; // number of functions
    /* 0x944 */ u8 _unk944[0x44];
    /* 0x988 */ void *_988; // vtable
};
