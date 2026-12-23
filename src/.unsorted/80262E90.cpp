#include ".unsorted/80262E90.hpp"

#include ".unsorted/8025E348.hpp"
#include ".unsorted/802ED204.hpp"
#include "gs/GSfile.hpp"
#include "gs/GSmem.hpp"

#include <cstdio>
#include <cstring>

#include "common.hpp"

using namespace gsapi;

extern f32 lbl_8063D988;

// TODO Does not match yet: in .data and .sdata, the strings of fn_80263DB8 and of the constructor come before this
// variable and its strings, although both functions are the last ones of .text.
/* 0x80425B80 */ static Unk802F4650 lbl_80425B80 ATTRIBUTE_ALIGN(32) = {
    fn_8025E474,
    fn_8025E4D0,
    2,
    0x3FFF14,
    -1,
    0,
    0,
    L"Wii",
    L"P B R",
    L"Pokemon Battle Revolution!",
    9,
};

// TODO Name
s32 WiFiMPDL::fn_80263D18() {
    return 200;
}

// TODO Name
s32 WiFiMPDL::fn_80263D20() {
    return 5;
}

// TODO Name
s32 WiFiMPDL::fn_80263D28() {
    return 1;
}

// TODO Name: returns the name of the last result
char *WiFiMPDL::fn_802640DC() {
    return fn_8025E518(_F40);
}

// TODO Name
s32 WiFiMPDL::fn_80264414() {
    return 0;
}

// TODO Name: starts the connection
s32 WiFiMPDL::fn_8026441C() {
    if (_F0C != 0) {
        return -1;
    }
    if (_F30 != 0) {
        return -1;
    }
    _F0C = 1;
    return 0;
}

// TODO Name: ends the connection
s32 WiFiMPDL::fn_80264454() {
    if (_F0C == 0) {
        return -1;
    }
    fn_80266EE8();
    _F0C = 0;
    _F14 = 1;
    return 0;
}

// TODO Name
s32 WiFiMPDL::fn_802644CC() {
    return fn_802F1CD4();
}

// TODO Name: tells whether the connection is started
s32 WiFiMPDL::fn_802644D4() {
    return _F0C;
}

// TODO Name
BOOL WiFiMPDL::fn_802644DC() {
    return mRunState != WIFIMPDL_RUNSTATE_INIT;
}

// TODO Name
s32 WiFiMPDL::fn_80264504() {
    return mRunState == WIFIMPDL_RUNSTATE_ONLINE;
}

// TODO Name
s32 WiFiMPDL::fn_80264570() {
    return 0;
}

// TODO Name
s32 WiFiMPDL::fn_802645C4() {
    return 0;
}

// TODO Name: gets the address of station idx
s32 WiFiMPDL::fn_802672E0(s32 idx, u8 *address) {
    Unk802F4B30 info;
    if (!fn_802F4B30(idx, &info)) {
        return -1;
    }
    memcpy(address, info._1E, sizeof(info._1E));
    return 0;
}

// TODO Name: only called by fn_8016615C, which copies data when the result is not 0
s32 WiFiMPDL::fn_80262FEC(s32 idx) {
    Unk802F4B30 info;
    if (!fn_802F4B30(idx, &info)) {
        return -1;
    }
    if (info._08 == 1 && info._0A[0] == 0) {
        return 1;
    }
    return 0;
}

// TODO Name: returns the run state
s32 WiFiMPDL::fn_80264614() {
    return mRunState;
}

// TODO Name: changes the run state
void WiFiMPDL::fn_80263050(s32 runState) {
    mRunState = runState;
    _F08 = 0;
}

// TODO Name: runs the handler of the run state, and tells whether the run state changed
s32 WiFiMPDL::fn_80266CE0() {
    s32 changed = FALSE;
    switch (mRunState) {
        case WIFIMPDL_RUNSTATE_INIT:     fn_80263204(); break;
        case WIFIMPDL_RUNSTATE_START:    fn_80263298(); break;
        case WIFIMPDL_RUNSTATE_ONLINE:   fn_802633D4(); break;
        case WIFIMPDL_RUNSTATE_DOWNLOAD: fn_8026347C(); break;
        case WIFIMPDL_RUNSTATE_END:      fn_802636BC(); break;
        case WIFIMPDL_RUNSTATE_ERROR:    fn_802637D4(); break;
    }
    if (mRunState != WIFIMPDL_RUNSTATE_ERROR && fn_80266F44() && !fn_80266FFC()) {
        _F34 = mRunState;
        _F38 = _F08;
        _F18 = 1;
        fn_80263050(WIFIMPDL_RUNSTATE_ERROR);
    }
    if (mPrevRunState != mRunState) {
        changed = TRUE;
        _F28++;
        mPrevRunState = mRunState;
    }
    return changed;
}

// TODO Name: leaves WIFIMPDL_RUNSTATE_ERROR
s32 WiFiMPDL::fn_80266EE8() {
    if (_F18 == 0) {
        return -1;
    }
    _F18 = 0;
    return 0;
}

// TODO Name: sets the result that fn_802640DC names
void WiFiMPDL::fn_802631AC(s32 arg0, s32 result) {
    _F3C = arg0;
    _F40 = result;
}

// TODO Name: called when the library or the program is missing
void WiFiMPDL::fn_802631B8() {
    _F30 = 1;
}

// TODO Name: clears what fn_802631AC sets
void WiFiMPDL::fn_802631C4() {
    _F40 = 0;
    _F3C = 0;
}

// TODO Name: tells whether there was an error
s32 WiFiMPDL::fn_80266F44() {
    BOOL result = FALSE;
    if (_F40 != 0 || _F30 != 0) {
        result = TRUE;
    }
    return result;
}

// TODO Name: returns what fn_802631B8 sets
s32 WiFiMPDL::fn_80266FFC() {
    return _F30;
}

// TODO Handler of WIFIMPDL_RUNSTATE_INIT.
void WiFiMPDL::fn_80263204() {
    if (_F0C != 0) {
        fn_80263050(WIFIMPDL_RUNSTATE_START);
    }
}

// TODO Name: 80162B70 passes an ID chosen by language
void WiFiMPDL::fn_8026321C(u32 arg0) {
    _F44 = arg0;
    lbl_80425B80._0C = arg0;
}

// TODO Name: loads the DS program to send
s32 WiFiMPDL::fn_80263230(char *path, const wchar_t *arg1, const wchar_t *arg2, s32 arg3) {
    lbl_80425B80._0C = _F44;
    lbl_80425B80._20 = arg1;
    lbl_80425B80._24 = arg2;
    lbl_80425B80._28 = arg3 + 1;
    u32 size;
    lbl_80425B80._2C = GSfile::loadFile(path, &size);
    if (lbl_80425B80._2C == NULL) {
        return -1;
    }
    size = OSRoundUp32B(size); // unused: only the presence of an assignment is certain
    return 0;
}

// TODO Handler of WIFIMPDL_RUNSTATE_START.
void WiFiMPDL::fn_80263298() {
    switch (_F08) {
        case 0:
            if (lbl_80425B80._2C == NULL) {
                fn_802631AC(0, MP_RESULT_NOT_ENOUGH_MEMORY);
                fn_802631B8();
                fn_80263050(WIFIMPDL_RUNSTATE_INIT);
            } else {
                _F08++;
            }
            break;
        case 1: {
            s32 result = fn_802F4650(&lbl_80425B80);
            if (result != 0) {
                fn_802631AC(0, result);
                fn_802631B8();
                fn_80263050(WIFIMPDL_RUNSTATE_INIT);
            } else {
                _F08++;
            }
            break;
        }
        case 2:
            fn_802F4D00(1, 0);
            _F08++;
            break;
        default: {
            _F08++;
            s32 frames = (s32)(0.5f + 60.0f * lbl_8063D988);
            if (_F08 >= frames) {
                fn_80263050(WIFIMPDL_RUNSTATE_ONLINE);
            }
            break;
        }
    }
}

// TODO Handler of WIFIMPDL_RUNSTATE_ONLINE.
void WiFiMPDL::fn_802633D4() {
    if (_F0C == 0) {
        _F14 = 1;
    }
    if (fn_80266FFC()) {
        _F14 = 1;
    }
    if (_F14 != 0) {
        _F14 = 0;
        _F10 = 0;
        fn_80263050(WIFIMPDL_RUNSTATE_END);
    } else if (_F10 != 0) {
        _F10 = 0;
        fn_80263050(WIFIMPDL_RUNSTATE_DOWNLOAD);
    }
}

// TODO Handler of WIFIMPDL_RUNSTATE_DOWNLOAD. Nothing goes on from step 2.
void WiFiMPDL::fn_8026347C() {
    if (fn_80266FFC()) {
        fn_80263050(WIFIMPDL_RUNSTATE_END);
    }
    switch (_F08) {
        case 0:
            if (fn_802F4C20() != 0) {
                _F08 = 10;
            } else {
                _F08++;
            }
            break;
        case 1:
            if (fn_802F4C20() != 0) {
                _F08++;
            }
            break;
        case 2: _F1C = (s32)(0.5f + 120.0f * lbl_8063D988); break;
        case 3:
            if (_F1C-- <= 0) {
                _F08 = 10;
            }
            break;
        case 10:
            _F1C = (s32)(0.5f + 60.0f * lbl_8063D988);
            _F08++;
            break;
        case 11:
            if (_F1C-- <= 0) {
                _F08++;
            }
            break;
        case 12:
            fn_802F49BC();
            _F08++;
            break;
        case 13:
            _F2C = fn_8025E3D4();
            if (fn_802F4C20() == 0) {
                _F08++;
            }
            break;
        case 14:
            _F1C = (s32)(0.5f + 120.0f * lbl_8063D988);
            _F08++;
            break;
        case 15:
            if (_F1C-- <= 0) {
                _F08++;
            }
            break;
        case 16:
            _F2C = fn_8025E3D4();
            _F08++;
            break;
        case 17: fn_80263050(WIFIMPDL_RUNSTATE_END); break;
    }
}

// TODO Name: returns the seconds since the last station left, or -1
u32 WiFiMPDL::fn_80263674() {
    if (_F2C == 0) {
        return -1;
    }
    return fn_8025E3D4() - _F2C;
}

// TODO Handler of WIFIMPDL_RUNSTATE_END.
void WiFiMPDL::fn_802636BC() {
    switch (_F08) {
        case 0: {
            void *program = lbl_80425B80._2C;
            s32 result = fn_802F4910();
            if (result < 0) {
                fn_802631AC(0, result);
            }
            if (program != NULL) {
                GSmem::free(program);
                lbl_80425B80._2C = NULL;
            }
            if (result >= 0) {
                _F08++;
            }
            break;
        }
        case 1:
            _F0C = 0;
            _F08++;
            break;
        default: {
            _F14 = 0;
            _F10 = 0;
            _F08++;
            s32 frames = (s32)(0.5f + 60.0f * lbl_8063D988);
            if (_F08 >= frames) {
                fn_80263050(WIFIMPDL_RUNSTATE_INIT);
            }
            break;
        }
    }
}

// TODO Handler of WIFIMPDL_RUNSTATE_ERROR.
void WiFiMPDL::fn_802637D4() {
    if (_F18 == 0) {
        switch (_F34) {
            case WIFIMPDL_RUNSTATE_START:
                _F0C = 0;
                fn_80263050(WIFIMPDL_RUNSTATE_END);
                break;
            case WIFIMPDL_RUNSTATE_END: fn_80263050(WIFIMPDL_RUNSTATE_INIT); break;
            case WIFIMPDL_RUNSTATE_ONLINE:
                _F0C = 0;
                fn_80263050(WIFIMPDL_RUNSTATE_END);
                break;
            case WIFIMPDL_RUNSTATE_DOWNLOAD:
            case WIFIMPDL_RUNSTATE_ERROR:    break;
        }
        fn_802631C4();
    }
}

// TODO Name: returns a counter of the changes of the run state and of the stations
s32 WiFiMPDL::fn_80267034() {
    u32 value1 = fn_802F4CF8();
    u32 value2 = fn_802F4C20();
    if (_F20 != value1 || _F24 != value2) {
        fn_802F4C20();
        fn_802F4CF8();
        Unk802F4B30 info;
        fn_802F4B30(1, &info);
        _F28++;
    }
    _F20 = value1;
    _F24 = value2;
    return _F28;
}

// TODO Name
u16 WiFiMPDL::fn_8026703C() {
    return 0;
}

// TODO Name
u16 WiFiMPDL::fn_802670F8() {
    return 0;
}

// TODO Name
s32 WiFiMPDL::fn_80267100(void *data, u16 size, u16 idx) {
    return -1;
}

// TODO Name
s32 WiFiMPDL::fn_802671E4(u16 idx) {
    return -1;
}

// TODO Name: tells whether station idx is receiving the program
BOOL WiFiMPDL::fn_8026391C(u16 idx) {
    u32 stations = fn_802F4C20();
    return (stations & (1 << idx)) != 0;
}

// TODO Name: returns the number of stations that are receiving the program
s32 WiFiMPDL::fn_80263960() {
    s32 count = 0;
    u32 stations = fn_802F4C20();
    for (s32 i = 0; i < 16; i++) {
        if (stations & (1 << i)) {
            count++;
        }
    }
    return count;
}

// TODO Name: tells whether station idx is receiving the program
s32 WiFiMPDL::fn_8026725C(u16 idx) {
    return fn_8026391C(idx) != 0;
}

// TODO Name: asks for WIFIMPDL_RUNSTATE_DOWNLOAD
s32 WiFiMPDL::fn_80263A70() {
    if (fn_80264504() == 0) {
        return -1;
    }
    _F10 = 1;
    return 0;
}

// TODO Name: returns the name of a run state
char *WiFiMPDL::fn_80263DB8(u32 runState) {
    switch (runState) {
        case WIFIMPDL_RUNSTATE_INIT:     return "WIFIMPDL_RUNSTATE_INIT";
        case WIFIMPDL_RUNSTATE_START:    return "WIFIMPDL_RUNSTATE_START";
        case WIFIMPDL_RUNSTATE_ONLINE:   return "WIFIMPDL_RUNSTATE_ONLINE";
        case WIFIMPDL_RUNSTATE_DOWNLOAD: return "WIFIMPDL_RUNSTATE_DOWNLOAD";
        case WIFIMPDL_RUNSTATE_END:      return "WIFIMPDL_RUNSTATE_END";
        case WIFIMPDL_RUNSTATE_ERROR:    return "WIFIMPDL_RUNSTATE_ERROR";
    }
    char *buffer = fn_8025E4E8();
    sprintf(buffer, "WIFIMPDL_RUNSTATE_%d", runState);
    return buffer;
}

WiFiMPDL::WiFiMPDL() {
    mPrevRunState = WIFIMPDL_RUNSTATE_INIT;
    mRunState = WIFIMPDL_RUNSTATE_INIT;
    _F08 = 0;
    _F0C = 0;
    _F10 = 0;
    _F14 = 0;
    _F18 = 0;
    _F30 = 0;
    _F20 = 0;
    _F24 = 0;
    _F28 = 0;
    _F2C = 0;
    fn_8026321C(0x3FFF14);
    fn_8025E86C(reinterpret_cast<const u16 *>(L"Wii"), 3);
    fn_802631C4();
}
