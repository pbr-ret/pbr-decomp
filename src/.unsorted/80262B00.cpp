#include ".unsorted/80262B00.hpp"

#include ".unsorted/8025B6E8.hpp"
#include ".unsorted/8025DF80.hpp"
#include ".unsorted/8025E348.hpp"
#include ".unsorted/8026138C.hpp"

#include <cstring>
#include <revolution/os.h>

#include "common.hpp"

/* 0x80503AF8 */ static u8 lbl_80503AF8[0x100]; // events of the MP library that came, by type

// TODO Name: called first when WiFiMP starts
void fn_80262B00() {
    fn_8025B6E8();
}

// TODO Name: registers the callbacks for the MP library when WiFiMP starts
void fn_80262B04() {
    fn_8025B720(fn_80262B48);
    fn_8025B6EC(4, fn_80262BDC);
    fn_8025B7F0(fn_80262D68);
}

// TODO Name: callback of fn_8025B720, frees the packet that was sent
void fn_80262B48(s32 result, Unk802F13A0 *message) {
    gsapi::WiFiMP *wifi = Unk8025DF80::fn_8025DFD0()->fn_8025E30C();
    wifi->fn_8025EDC8(message->_00);
    if (wifi->_F00 != 0) {
        wifi->_F00--;
    }
}

// TODO Name
void fn_80262B98(u16 type) {
    lbl_80503AF8[type & 0xFF] = 0;
}

// TODO Name
void fn_80262BB0(u16 type) {
    lbl_80503AF8[type & 0xFF] = 1;
}

// TODO Name
BOOL fn_80262BC8(u16 type) {
    return lbl_80503AF8[type & 0xFF];
}

// TODO Name: callback of fn_8025B6EC, receives the events of the MP library
void fn_80262BDC(s32 type, Unk802F361C *event) {
    fn_80262BB0(type);
    s32 mask;
    switch (type) {
        case 4: {
            s32 station = event->_10;
            mask = 1 << station;
            if ((mask & Unk8025DF80::fn_8025DFD0()->fn_8025E30C()->_F08) == 0) {
                Unk8025DF80::fn_8025DFD0()->fn_8025E30C()->_F08 |= mask;
                memcpy(Unk8025DF80::fn_8025DFD0()->fn_8025E30C()->_F0C[station & 0xF],
                       event->_18.address,
                       sizeof(event->_18.address));
            }
            break;
        }
        case 5: {
            mask = 1 << event->_10;
            if (mask & Unk8025DF80::fn_8025DFD0()->fn_8025E30C()->_F08) {
                switch (event->_14.reason) {
                    case 0xF001:
                    case 0xF002: Unk8025DF80::fn_8025DFD0()->fn_8025E30C()->_F08 = 0; break;
                    case 0x8001:
                    case 0xC001:
                    case 0xC002:
                    default:     Unk8025DF80::fn_8025DFD0()->fn_8025E30C()->_F08 &= ~mask; break;
                }
            }
            break;
        }
        case 3: {
            s32 station = event->_10;
            u32 size = event->_18.size;
            void *data = event->_14.data;
            if (size != 0 && size <= 0x50) {
                Unk8025DF80::fn_8025DFD0()->fn_8025E30C()->fn_8025EC68(data, size, station, FALSE);
            }
            break;
        }
    }
}

// TODO Name: callback of fn_8025B7F0, goes on to the next entry of _1010
void fn_80262D68(s32 result, Unk802F13A0 *message) {
    if (Unk8025DF80::fn_8025DFD0()->fn_8025E30C()->_100C > 1) {
        Unk8025DF80::fn_8025DFD0()->fn_8025E30C()->_1008++;
        if (Unk8025DF80::fn_8025DFD0()->fn_8025E30C()->_1008 >= Unk8025DF80::fn_8025DFD0()->fn_8025E30C()->_100C) {
            Unk8025DF80::fn_8025DFD0()->fn_8025E30C()->_1008 = 0;
        }
        void *block = fn_8025E474(0x8000);
        OSSleepMilliseconds(10);
        DCZeroRange(block, 0x8000);
        fn_8025E4D0(block);
        fn_8025B838(&Unk8025DF80::fn_8025DFD0()->fn_8025E30C()->_1010[Unk8025DF80::fn_8025DFD0()->fn_8025E30C()->_1008],
                    sizeof(gsapi::Unk80262D68));
    }
}
