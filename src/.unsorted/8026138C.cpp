#include ".unsorted/8026138C.hpp"

#include ".unsorted/8025B6E8.hpp"
#include ".unsorted/8025E348.hpp"
#include ".unsorted/8025F07C.hpp"
#include ".unsorted/80262B00.hpp"
#include ".unsorted/802ED204.hpp"

#include <cstdio>
#include <cstring>
#include <revolution/os.h>

#include "common.hpp"

using namespace gsapi;

extern f32 lbl_8063D988;

/* 0x8063F9F0 */ static u32 lbl_8063F9F0; // time of fn_80264414 in seconds, never read

// TODO Name
s32 WiFiMP::fn_80263D18() {
    return 200;
}

// TODO Name
s32 WiFiMP::fn_80263D20() {
    return 5;
}

// TODO Name
s32 WiFiMP::fn_80263D28() {
    return 1;
}

// TODO Name: forgets every station
void WiFiMP::fn_802613A4() {
    _F08 = 0;
    _F0A = 0;
    memset(_F0C, 0, sizeof(_F0C));
    _F04++;
}

// TODO Name: gets the address of station idx
s32 WiFiMP::fn_802672E0(u16 idx, u8 *address) {
    if (fn_8026725C(idx)) {
        memcpy(address, _F0C[idx], sizeof(_F0C[idx]));
        return 0;
    }
    return -1;
}

WiFiMP::WiFiMP() {
    mRunState = WIFIMP_RUNSTATE_INIT;
    mPrevRunState = WIFIMP_RUNSTATE_INIT;
    _FC4 = 0;
    _100C = 0;
    fn_80262548(10);
    fn_802615A0(0x3FFF15);
    _F00 = 0;
    fn_802613A4();
    fn_8025F0E8();
    _FC8 = 0;
    _FCC = 0;
    _FD0 = 0;
    _FDC = 0;
    _FE0 = 0;
    _FE4 = 0;
    _FE8 = 0;
    _F04 = 0;
    fn_8026274C();
}

// TODO Name: 80162B70 passes the ID it also gives to fn_8026321C of WiFiMPDL, chosen by language
void WiFiMP::fn_802615A0(u32 arg0) {
    _1000 = arg0;
}

// TODO Name: tells whether the connection is started
s32 WiFiMP::fn_802644D4() {
    return _FC4;
}

// TODO Name
BOOL WiFiMP::fn_802644DC() {
    return mRunState != WIFIMP_RUNSTATE_INIT;
}

// TODO Handler of WIFIMP_RUNSTATE_INIT.
void WiFiMP::fn_802615C4() {
    if (_FC4 != 0) {
        fn_802625D0(WIFIMP_RUNSTATE_START);
    }
}

// TODO Handler of WIFIMP_RUNSTATE_START.
void WiFiMP::fn_802615DC() {
    switch (_FB4) {
        case 0:
            fn_80262B00();
            _FB4++;
            break;
        case 1: _FB4++; break;
        case 2:
            fn_80262B04();
            _FB4++;
            break;
        case 3: _FB4++; break;
        case 4:
            fn_802627A0();
            fn_802625D0(WIFIMP_RUNSTATE_ONLINE_HOOK);
            break;
    }
}

// TODO Handler of WIFIMP_RUNSTATE_END.
void WiFiMP::fn_80261684() {
    switch (_FB4) {
        case 0:
            fn_802627D4();
            _FB4++;
            break;
        case 1: fn_802625D0(WIFIMP_RUNSTATE_INIT); break;
    }
}

// TODO Handler of WIFIMP_RUNSTATE_ONLINE_HOOK.
void WiFiMP::fn_802616E4() {
    if (_FC4 != 0 && _FDC != 0) {
        _FDC = 0;
    }
    _FE0 = 0;
    _F00 = 0;
    fn_802613A4();
    fn_80262808();
    fn_802625D0(WIFIMP_RUNSTATE_ONLINE);
}

// TODO Handler of WIFIMP_RUNSTATE_ONLINE.
void WiFiMP::fn_80261754() {
    if (_FC4 == 0) {
        _FDC = 1;
    }
    if (_FDC != 0) {
        _FDC = 0;
        fn_802625D0(WIFIMP_RUNSTATE_END);
        return;
    }
    if (_FE0 != 0) {
        _FE0 = 0;
    }
    if (_FCC != 0) {
        fn_8026182C(_F02);
    }
    if (_FD0 != 0) {
        _FD0 = 0;
        fn_802625D0(WIFIMP_RUNSTATE_LISTEN);
    }
}

// TODO Name: sets the number of stations to wait for, or 0 for none
s32 WiFiMP::fn_80261800(s32 count) {
    if (count == 0) {
        _FCC = 0;
        _F02 = 0;
    } else {
        _F02 = count;
        _FCC = 1;
    }
    return 0;
}

// TODO Name: asks for WIFIMP_RUNSTATE_LISTEN with count stations, this one included
s32 WiFiMP::fn_8026182C(u8 count) {
    if (_FD0 != 0) {
        return -1;
    }
    switch (mRunState) {
        case WIFIMP_RUNSTATE_ONLINE_HOOK:
        case WIFIMP_RUNSTATE_ONLINE:      break;
        default:                          return -1;
    }
    if (count < 1 || count > 16) {
        return -1;
    }
    _FD0 = 1;
    _F03 = count - 1;
    return 0;
}

// TODO Handler of WIFIMP_RUNSTATE_LISTEN: configures and starts the MP library.
void WiFiMP::fn_8026188C() {
    switch (_FB4) {
        case 0:
            _F08 = 0;
            _F0A = 0;
            _FD4 = 0;
            _FD8 = 0;
            _FB4++;
            break;
        case 1:
            fn_8025B8B4(0x90);
            fn_8025B8C4(0x50);
            fn_8025B8D4(_1000);
            fn_8025B8E4(-1);
            if (_F03 == 0) {
                fn_8025B904(FALSE, FALSE);
                fn_8025B948(8);
                fn_8025B958(_1004);
            } else {
                fn_8025B904(TRUE, FALSE);
                fn_8025B948(_F03);
                fn_8025B958(107);
            }
            fn_8025B9DC(0);
            if (_100C != 0) {
                fn_8025B968(_1010, sizeof(*_1010));
            }
            _FB4++;
            break;
        case 2: {
            s32 result = fn_8025B9EC();
            if (result != 0) {
                fn_80262734(0, result);
                fn_80262740();
            } else {
                _FB4++;
            }
            break;
        }
        case 3: fn_802625D0(WIFIMP_RUNSTATE_PARENT); break;
    }
}

// TODO Name: returns the next station that was connected or that left, or 0
u16 WiFiMP::fn_802619DC(u16 *left) {
    u16 changes = _F08 ^ _F0A;
    if (changes != 0) {
        _F04++;
        for (u16 i = 1; i < 16; i++) {
            s32 mask = 1 << i;
            if (changes & mask) {
                if (_F0A & mask) {
                    _F0A &= ~mask;
                    *left = TRUE;
                } else {
                    _F0A |= mask;
                    *left = FALSE;
                }
                return i;
            }
        }
    }
    return 0;
}

// TODO Name: gives the packets to send to the MP library, and returns how many
s32 WiFiMP::fn_80261A64() {
    s32 count = 0;
    for (s32 i = 0; i < fn_8025B8F4(); i++) {
        if (_F00 > 12) {
            break;
        }
        if (fn_802620F0() != 0) {
            break;
        }
        count++;
    }
    return count;
}

// TODO Name: 80164CE8 calls it when every expected player is ready, or when fn_80263674 of WiFiMPDL is over 30 seconds
void WiFiMP::fn_80261ADC() {
    if (_FD8 == 0) {
        _FD4 = 1;
    }
}

// TODO Handler of WIFIMP_RUNSTATE_PARENT.
void WiFiMP::fn_80261AF4() {
    switch (_FB4) {
        case 0:
            if (_100C != 0) {
                fn_8025B838(_1010, sizeof(*_1010));
            }
            _FB4++;
            break;
        case 1: {
            s32 count = -1;
            if (_FD4 != 0) {
                _FD8 = 1;
                fn_8025B904(FALSE, TRUE);
                _FD4 = 0;
            }
            u16 left;
            u32 station;
            while ((station = fn_802619DC(&left)) != 0) {
                count = 0;
                for (s32 i = 1; i < 16; i++) {
                    if (_F0A & (1 << i)) {
                        count++;
                    }
                }
                if (left == FALSE) {
                    if (count == _F03) {
                        fn_8025B904(FALSE, TRUE);
                    } else if (count > _F03) {
                        fn_8025B9FC(station);
                    }
                } else if (count == _F03 - 1 && _FD8 == 0) {
                    fn_8025B904(TRUE, TRUE);
                }
            }
            if (count == 0) {
                break;
            }
            if (count < 0) {
                count = 0;
                for (s32 i = 1; i < 16; i++) {
                    if (_F0A & (1 << i)) {
                        count++;
                    }
                }
            }
            if (count > 0) {
                fn_8025F934(2);
                s32 sent = fn_80261A64();
                BOOL expired = FALSE;
                u32 now = fn_8025E370();
                for (u16 i = 1; i < 16; i++) {
                    if (_F0A & (1 << i)) {
                        if (now - _F6C[i] >= 20) {
                            expired = TRUE;
                            break;
                        }
                    }
                }
                if (expired) {
                    Unk8025F134 packet;
                    packet.mType = 14;
                    packet.mSize = sizeof(packet);
                    packet._4 = 0;
                    fn_80267100(&packet, sizeof(packet), 0);
                    for (u16 i = 1; i < 16; i++) {
                        if (_F0A & (1 << i)) {
                            _F6C[i] = now;
                        }
                    }
                }
                sent += fn_80261A64();
                if (sent < fn_8025B8F4() && _F00 < 12) {
                    s32 missing = 4 - sent;
                    for (s32 i = 0; i < missing; i++) {
                        Unk8025F134 packet;
                        packet.mType = 14;
                        packet.mSize = sizeof(packet);
                        packet._4 = 0;
                        fn_80267100(&packet, sizeof(packet), 0);
                    }
                    fn_80261A64();
                }
            }
            if (_FE0 != 0 || _FDC != 0) {
                _FE0 = 0;
                _FB4 = 50;
            }
            break;
        }
        case 50: {
            fn_80262550(0, NULL);
            fn_80262B98(2);
            s32 result = fn_8025B9F8();
            if (result != 0) {
                fn_80262734(0, result);
            } else {
                _FC0 = (s32)(0.5f + 300.0f * lbl_8063D988);
                _FB4++;
            }
            break;
        }
        case 51:
            if (fn_80262BC8(2)) {
                _FB4++;
            } else if (_FC0-- <= 0) {
                _FB4++;
            }
            break;
        case 52:
        default: fn_802625D0(WIFIMP_RUNSTATE_ONLINE_HOOK); break;
    }
}

// TODO Name: gives the oldest packet to send to the MP library
s32 WiFiMP::fn_802620F0() {
    if (fn_8025EF54() == 0) {
        return -1;
    }
    u16 size;
    u16 idx;
    void *data = fn_8025EFA4(&size, &idx);
    if (data == NULL) {
        return -1;
    }
    u16 stations = _F0A;
    if (idx != 0) {
        stations = 1 << idx;
    }
    s32 result = fn_8025B768(stations, 4, data, size);
    if (result == 0) {
        u32 now = fn_8025E370();
        for (s32 i = 0; i < 16; i++) {
            if (stations & (1 << i)) {
                _F6C[i] = now;
            }
        }
    }
    if (result != 0) {
        return -1;
    }
    _F00++;
    fn_8025F00C();
    return 0;
}

// TODO Handler of WIFIMP_RUNSTATE_ERROR.
void WiFiMP::fn_80262280() {
    if (_FC8 == 0) {
        switch (_FB8) {
            case WIFIMP_RUNSTATE_INIT: break;
            case WIFIMP_RUNSTATE_START:
                _FC4 = 0;
                fn_802625D0(WIFIMP_RUNSTATE_END);
                break;
            case WIFIMP_RUNSTATE_END:         fn_802625D0(WIFIMP_RUNSTATE_INIT); break;
            case WIFIMP_RUNSTATE_ONLINE_HOOK:
            case WIFIMP_RUNSTATE_ONLINE:
                _FC4 = 0;
                fn_802625D0(WIFIMP_RUNSTATE_END);
                break;
            case WIFIMP_RUNSTATE_LISTEN:
            case WIFIMP_RUNSTATE_PARENT:
                if (fn_80266FFC()) {
                    _FC4 = 0;
                    _FDC = 1;
                }
                fn_802625D0(WIFIMP_RUNSTATE_ONLINE_HOOK);
                break;
            case WIFIMP_RUNSTATE_ERROR: break;
        }
        fn_8026274C();
    }
}

// TODO Name
s32 WiFiMP::fn_80264414() {
    lbl_8063F9F0 = OSTicksToSeconds(OSGetTime());
    return 0;
}

// TODO Name: starts the connection
s32 WiFiMP::fn_8026441C() {
    if (_FC4 != 0) {
        return -1;
    }
    if (_FE4 != 0) {
        return -1;
    }
    _FC4 = 1;
    return 0;
}

// TODO Name: ends the connection
s32 WiFiMP::fn_80264454() {
    if (_FC4 == 0) {
        return -1;
    }
    fn_80266EE8();
    _FC4 = 0;
    _FDC = 1;
    _FE0 = 1;
    return 0;
}

// TODO Name
s32 WiFiMP::fn_80264504() {
    switch (mRunState) {
        case WIFIMP_RUNSTATE_ONLINE_HOOK:
        case WIFIMP_RUNSTATE_ONLINE:
        case WIFIMP_RUNSTATE_LISTEN:
        case WIFIMP_RUNSTATE_PARENT:      return TRUE;
    }
    return FALSE;
}

// TODO Name
s32 WiFiMP::fn_80264570() {
    switch (mRunState) {
        case WIFIMP_RUNSTATE_LISTEN:
        case WIFIMP_RUNSTATE_PARENT: return TRUE;
    }
    return _FD0 != 0;
}

// TODO Name: tells whether packets can be sent
s32 WiFiMP::fn_802645C4() {
    switch (mRunState) {
        case WIFIMP_RUNSTATE_PARENT: return TRUE;
    }
    return FALSE;
}

// TODO Name
BOOL WiFiMP::fn_802624B0() {
    return mRunState == WIFIMP_RUNSTATE_PARENT;
}

// TODO Name: fn_802670F8 calls it for the other packet size
BOOL WiFiMP::fn_802624C4() {
    return FALSE;
}

// TODO Name: tells whether station idx is connected, or any station when idx is 0
s32 WiFiMP::fn_8026725C(u16 idx) {
    if (fn_802624B0()) {
        if (idx == 0) {
            if (_F0A != 0) {
                return TRUE;
            }
        } else if (_F0A & (1 << idx)) {
            return TRUE;
        }
    }
    return FALSE;
}

// TODO Name: fn_80162C78 passes the value given to fn_80162C70
void WiFiMP::fn_80262548(u32 arg0) {
    _1004 = arg0;
}

// TODO Name: sets the array _1010
s32 WiFiMP::fn_80262550(u32 count, void *entries) {
    BOOL enabled = OSDisableInterrupts();
    _1008 = 0;
    if (count == 0) {
        _1008 = 0;
        _100C = 0;
        _1010 = NULL;
    } else {
        _1008 = 0;
        _100C = count;
        _1010 = static_cast<Unk80262D68 *>(entries);
    }
    OSRestoreInterrupts(enabled);
    return 0;
}

// TODO Name: returns the run state
s32 WiFiMP::fn_80264614() {
    return mRunState;
}

// TODO Name: changes the run state
void WiFiMP::fn_802625D0(s32 runState) {
    mRunState = runState;
    _FB4 = 0;
}

// TODO Name
s32 WiFiMP::fn_802644CC() {
    return fn_802F1CD4();
}

// TODO Name: runs the handler of the run state, and tells whether the run state changed
s32 WiFiMP::fn_80266CE0() {
    s32 changed = FALSE;
    fn_8025F4E0();
    switch (mRunState) {
        case WIFIMP_RUNSTATE_INIT:        fn_802615C4(); break;
        case WIFIMP_RUNSTATE_START:       fn_802615DC(); break;
        case WIFIMP_RUNSTATE_END:         fn_80261684(); break;
        case WIFIMP_RUNSTATE_ONLINE_HOOK: fn_802616E4(); break;
        case WIFIMP_RUNSTATE_ONLINE:      fn_80261754(); break;
        case WIFIMP_RUNSTATE_LISTEN:      fn_8026188C(); break;
        case WIFIMP_RUNSTATE_PARENT:      fn_80261AF4(); break;
        case WIFIMP_RUNSTATE_ERROR:       fn_80262280(); break;
    }
    if (mRunState != WIFIMP_RUNSTATE_ERROR && fn_80266F44()) {
        _FB8 = mRunState;
        _FBC = _FB4;
        _FC8 = 1;
        fn_802625D0(WIFIMP_RUNSTATE_ERROR);
    }
    if (mPrevRunState != mRunState) {
        changed = TRUE;
        _F04++;
        mPrevRunState = mRunState;
    }
    return changed;
}

// TODO Name: leaves WIFIMP_RUNSTATE_ERROR
s32 WiFiMP::fn_80266EE8() {
    if (_FC8 == 0) {
        return -1;
    }
    _FC8 = 0;
    return 0;
}

// TODO Name: sets the error code
void WiFiMP::fn_80262734(s32 arg0, s32 code) {
    _FF0 = arg0;
    _FEC = code;
}

// TODO Name: called when the MP library does not start
void WiFiMP::fn_80262740() {
    _FE4 = 1;
}

// TODO Name: clears the error
void WiFiMP::fn_8026274C() {
    _FFC = 0;
    _FF8 = 0;
    _FEC = 0;
    _FF0 = 0;
    _FF4 = 0;
}

// TODO Name: tells whether there was an error
s32 WiFiMP::fn_80266F44() {
    BOOL result = FALSE;
    if (_FEC != 0 || _FE4 != 0) {
        result = TRUE;
    }
    return result;
}

// TODO Name: returns what fn_80262740 sets
s32 WiFiMP::fn_80266FFC() {
    return _FE4;
}

// TODO Name: returns the text of the last error
char *WiFiMP::fn_802640DC() {
    return fn_8025E6C0(_FEC);
}

// TODO Name: called when the connection starts
void WiFiMP::fn_802627A0() {
    fn_8025F0E8();
    fn_8025EE18();
}

// TODO Name: called when the connection ends
void WiFiMP::fn_802627D4() {
    fn_8025F07C();
    fn_8025EE18();
}

// TODO Name: called before WIFIMP_RUNSTATE_ONLINE
void WiFiMP::fn_80262808() {
    fn_8025EE18();
    fn_8025F07C();
}

// TODO Name: returns a counter of the changes of the run state and of the stations
s32 WiFiMP::fn_80267034() {
    return _F04;
}

// TODO Name
u16 WiFiMP::fn_8026703C() {
    return 0;
}

// TODO Name: returns the largest size of a packet, the value given to fn_8025B8B4 or fn_8025B8C4
u16 WiFiMP::fn_802670F8() {
    if (fn_802624B0()) {
        return 0x90;
    }
    return fn_802624C4() ? 0x50 : 0;
}

// TODO Name: queues a packet for station idx, or for every station when idx is 0
s32 WiFiMP::fn_80267100(void *data, u16 size, u16 idx) {
    s32 sent = size;
    if (fn_802645C4() == 0) {
        return -1;
    }
    if (size > fn_802670F8()) {
        return -1;
    }
    if (fn_8026725C(idx) == 0) {
        return -1;
    }
    s32 result = fn_8025ECF8(data, size, FALSE, idx);
    if (result < 0) {
        sent = result;
    }
    return sent;
}

// TODO Name: disconnects station idx
s32 WiFiMP::fn_802671E4(u16 idx) {
    if (fn_802645C4() == 0) {
        return -1;
    }
    if (fn_8026725C(idx) == 0) {
        return -1;
    }
    s32 result = fn_8025B9FC(idx);
    s32 mask = 1 << idx;
    if (_F08 & mask) {
        _F08 &= ~mask;
    }
    return result;
}

// TODO Name: returns the name of a run state
// TODO Does not match yet: its strings and its jump table come first in .data, although it is the last function of
// .text.
char *WiFiMP::fn_80263DB8(u32 runState) {
    switch (runState) {
        case WIFIMP_RUNSTATE_INIT:        return "WIFIMP_RUNSTATE_INIT";
        case WIFIMP_RUNSTATE_START:       return "WIFIMP_RUNSTATE_START";
        case WIFIMP_RUNSTATE_END:         return "WIFIMP_RUNSTATE_END";
        case WIFIMP_RUNSTATE_ONLINE_HOOK: return "WIFIMP_RUNSTATE_ONLINE_HOOK";
        case WIFIMP_RUNSTATE_ONLINE:      return "WIFIMP_RUNSTATE_ONLINE";
        case WIFIMP_RUNSTATE_LISTEN:      return "WIFIMP_RUNSTATE_LISTEN";
        case WIFIMP_RUNSTATE_PARENT:      return "WIFIMP_RUNSTATE_PARENT";
        case WIFIMP_RUNSTATE_ERROR:       return "WIFIMP_RUNSTATE_ERROR";
    }
    char *buffer = fn_8025E4E8();
    sprintf(buffer, "WIFIMP_RUNSTATE_%d", runState);
    return buffer;
}
