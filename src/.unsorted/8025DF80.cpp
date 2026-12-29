#include ".unsorted/8025DF80.hpp"

#include ".unsorted/8025E348.hpp"
#include "gs/GSmem.hpp"

#include "common.hpp"

/* 0x8063F998 */ static Unk8025DF80 *lbl_8063F998;

// TODO Name: creates the instance; 80162B70 calls it with a heap
void Unk8025DF80::fn_8025DF80(MEMHeapHandle heap) {
    if (lbl_8063F998 == NULL) {
        fn_8025E40C(heap);
        fn_8025E348();
        lbl_8063F998 = new Unk8025DF80;
        lbl_8063F998->fn_8025DFD8();
    }
}

// TODO Name: allocates from the heap given to fn_8025DF80
void *Unk8025DF80::fn_8025DFC0(u32 size) {
    return fn_8025E474(size);
}

// TODO Name: frees a block of fn_8025DFC0
void Unk8025DF80::fn_8025DFC8(void *block) {
    fn_8025E4D0(block);
}

// TODO Name: instance getter, called before every use of the class
Unk8025DF80 *Unk8025DF80::fn_8025DFD0() {
    return lbl_8063F998;
}

// TODO Name: only called by fn_8025DF80, which ignores the result
s32 Unk8025DF80::fn_8025DFD8() {
    /* 0x8063F99C */ static BOOL lbl_8063F99C = FALSE;
    if (!lbl_8063F99C) {
        _14 = new Unk8025CEF8;
        _08 = new gsapi::WiFiMP;
        _0C = new gsapi::WiFiMPDL;
        _10 = new gsapi::WiFiNetwork;
        _00 = GSmem::allocAligned(0x8000, 0x20);
        lbl_8063F99C = TRUE;
    }
    _14->fn_8025CF0C(_00, 0x8000);
    _04 = 0;
    return 0;
}

// TODO Name: 80162B70, 80164CE8 and 80165534 branch on the result
s32 Unk8025DF80::fn_8025E0A8() {
    return _04;
}

// TODO Name: disconnects the active object; called by fn_80162F20
s32 Unk8025DF80::fn_8025E0B0() {
    gsapi::WiFi *active = fn_8025E2B8();
    if (active != NULL) {
        return active->fn_80264454();
    }
    return -1;
}

// TODO Name: connects the WiFiMP object; 80162B70 treats a nonzero result as a failure
s32 Unk8025DF80::fn_8025E0F0() {
    if (_04 != 0) {
        return -1;
    }
    _04 = 1;
    return _08->fn_8026441C();
}

// TODO Name: connects the WiFiMPDL object; called by 80162B70
s32 Unk8025DF80::fn_8025E124() {
    if (_04 != 0) {
        return -1;
    }
    _04 = 2;
    return _0C->fn_8026441C();
}

// TODO Name: connects the WiFiNetwork object; called by fn_80162EDC
s32 Unk8025DF80::fn_8025E158() {
    if (_04 != 0) {
        return -1;
    }
    _04 = 3;
    return _10->fn_8026441C();
}

// TODO Name: per-frame update, called by the main loop of 80162B70
void Unk8025DF80::fn_8025E18C() {
    gsapi::WiFi *active = fn_8025E2B8();
    if (active != NULL) {
        active->fn_80266CE0();
        if (active->fn_802644D4() == 0 && !active->fn_802644DC()) {
            _14->fn_8025CF50();
            _04 = 0;
        } else {
            active->fn_8025E9A0();
        }
    } else {
        if (_08 != NULL && _08->fn_802644D4() != 0) {
            _04 = 1;
        }
        if (_0C != NULL && _0C->fn_802644D4() != 0) {
            _04 = 2;
        }
        if (_10 != NULL && _10->fn_802644D4() != 0) {
            _04 = 3;
        }
    }
}

// TODO Name: active object, or NULL
gsapi::WiFi *Unk8025DF80::fn_8025E2B8() {
    switch (_04) {
        case 0: break;
        case 1: return _08;
        case 2: return _0C;
        case 3: return _10;
    }
    return NULL;
}

// TODO Name: only called by 8025EC68
Unk8025CEF8 *Unk8025DF80::fn_8025E304() {
    return _14;
}

// TODO Name
gsapi::WiFiMP *Unk8025DF80::fn_8025E30C() {
    return _08;
}

// TODO Name
gsapi::WiFiMPDL *Unk8025DF80::fn_8025E314() {
    return _0C;
}

// TODO Name
gsapi::WiFiNetwork *Unk8025DF80::fn_8025E31C() {
    return _10;
}

// TODO Name: only called by 80166D6C, which ignores the result
u32 Unk8025DF80::fn_8025E324() {
    return fn_8025E370();
}
