#include ".unsorted/80164FA0.hpp"

#include ".unsorted/80162B70.hpp"
#include ".unsorted/80168798.hpp"
#include ".unsorted/80168C1C.hpp"
#include ".unsorted/80169268.hpp"
#include ".unsorted/80176EB4.hpp"
#include ".unsorted/8025DF80.hpp"

#include "common.hpp"

/* 0x8063F0B0 */ static s32 lbl_8063F0B0;  // third argument of fn_80265978, never set
/* 0x8063F0B4 */ static BOOL lbl_8063F0B4; // whether fn_80165434 always asks for 10 percent, never set

// TODO Name: whether connection 5 or 6 is requested; 7 connects the WiFiNetwork object too, but gives FALSE
BOOL fn_80164FA0() {
    switch (fn_80162B70()) {
        case 5:
        case 6:  return TRUE;
        case 7:  return FALSE;
        default: return FALSE;
    }
}

// TODO Name: 8013F044 passes a text of its 0xD24 object and 8
s32 fn_80164FEC(const u16 *arg0, s32 arg1) {
    if (Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_80264504()) {
        return Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_80265E2C(arg0, arg1);
    }
    Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_8025E86C(arg0, arg1);
    return 0;
}

// TODO Name: whether the online state of the WiFiNetwork object asked for a new login
BOOL fn_80165070() {
    if (fn_80164FA0()) {
        return Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_802644F0();
    }
    return FALSE;
}

// TODO Name: whether the WiFiNetwork object is requested and online
int fn_801650AC() {
    if (!fn_80164FA0()) {
        return 0;
    }
    if (Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_802644F0()) {
        return 1;
    }
    return Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_80264504();
}

// TODO Name: login result of the WiFiNetwork object, -1 while pending
s32 fn_80165110() {
    return Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_802648FC();
}

// TODO Name: whether the WiFiNetwork object is in an error state
BOOL fn_80165138() {
    return Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_802645EC() != 0;
}

// TODO Name: whether the current error of the WiFiNetwork object is fatal
s32 fn_8016516C() {
    return Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_80266FFC();
}

// TODO Name: current error of the WiFiNetwork object
s32 fn_801651A0() {
    return Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_80266F44();
}

// TODO Name: absolute value of the error code of the WiFiNetwork object
s32 fn_801651D4() {
    return Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_80266F7C() > 0 ?
               Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_80266F7C() :
               -Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_80266F7C();
}

// TODO Name: takes the pending error flag of the WiFiNetwork object; -1 for none, otherwise whether the error is light
s32 fn_80165224() {
    return Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_80266EE8();
}

// TODO Name: whether a match is being made or requested
s32 fn_80165258() {
    if (fn_801650AC()) {
        return Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_80264570();
    }
    return 0;
}

// TODO Name: whether a match is made
s32 fn_801652A0() {
    if (fn_801650AC()) {
        return Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_802645C4();
    }
    return 0;
}

// TODO Name: called by 8006E554; the first index that fn_80265488 lists, or -1
s32 fn_801652E8() {
    s32 indices[8];
    if (Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_80265488(indices, 8) <= 0) {
        return -1;
    }
    return indices[0];
}

// TODO Name: cancels the pending match requests
s32 fn_8016532C() {
    return Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_80265DEC();
}

// TODO Name: requests to host a match for two players
s32 fn_80165354() {
    if (!fn_801650AC() || fn_80165258()) {
        return -1;
    }
    fn_80168C48();
    fn_801694A0();
    return Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_80265BB0(2);
}

// TODO Name: requests to join the match hosted by a friend
s32 fn_801653A8(s32 arg0) {
    if (!fn_801650AC() || fn_80165258()) {
        return -1;
    }
    fn_80168C48();
    fn_801694A0();
    return Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_80265C1C(arg0);
}

// TODO Name: length of a text
s32 fn_80165408(const u16 *arg0) {
    const u16 *end = arg0;
    while (*end != 0) {
        end++;
    }
    return end - arg0;
}

// TODO Name: requests a peer match for a region and the percentage arg2 / arg1, set to 10 when arg1 is below 10;
// 8013F044 passes 32, the number of bits set in a word, and 0
s32 fn_80165434(u32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (!fn_801650AC() || fn_80165258()) {
        return -1;
    }
    s32 percent;
    if (arg1 < 10) {
        percent = 10;
    } else {
        percent = arg2 * 100 / arg1;
    }
    if (lbl_8063F0B4) {
        percent = 10;
    }
    s32 dis = lbl_8063F0B0;
    char name[0x20];
    fn_8017714C(name, fn_801689A8(), sizeof(name));
    Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_80265E2C(fn_801689A8(), fn_80165408(fn_801689A8()));
    fn_80168C48();
    fn_801694A0();
    return Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_80265978(arg0, percent, dis);
}
