#include ".unsorted/8025E86C.hpp"

#include ".unsorted/8025E348.hpp"

#include <cstring>

#include "common.hpp"

using namespace gsapi;

/* 0x8063F9C0 */ s32 lbl_8063F9C0;

// TODO Called with the text L"Wii" by the constructor at 80263B84.
void WiFi::fn_8025E86C(const u16 *key, s32 length) {
    if (length > 16) {
        length = 16;
    }
    memset(_004, 0, sizeof(_004));
    fn_8025E7D8(_004, key, length);
}

// TODO fn_8025E938 reads the time back as the time elapsed since this call, plus arg1.
void WiFi::fn_8025E8D8(u16 idx, u32 arg1) {
    if (idx < 16) {
        _EA4[idx] = fn_8025E370() - arg1 * 10;
    }
}

// TODO The callers in 80165534 close the connection with player idx when this is above 30.
u32 WiFi::fn_8025E938(u16 idx) {
    if (idx < 16) {
        return (fn_8025E370() - _EA4[idx]) / 10;
    }
    return -1;
}

// TODO Handles every received packet; called by fn_8025E18C on the active connection.
s32 WiFi::fn_8025E9A0() {
    u8 idx;
    Unk8025EBA4 *packet;
    while ((packet = fn_8025EE6C(&idx)) != NULL) {
        if (packet->mType != 0) {
            fn_8025E8D8(idx, 0);
        }
        switch (packet->mType) {
            case 1: {
                u8 *data = packet->mData;
                for (s32 i = 0; i < 64; i++) {
                    if (data[i] != (u8)i) {
                        lbl_8063F9C0++;
                        break;
                    }
                }
                break;
            }
            case 4:  fn_8025F49C(packet, idx); break;
            case 3:  fn_8025F134(packet, idx); break;
            case 12:
            case 13: fn_8025F2E0(packet, idx); break;
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11: fn_8025FFF8(packet, idx); break;
            case 15:
                if (_EF4 != NULL) {
                    _EF4(idx, packet->mData, packet->mSize);
                }
                break;
            case 16:
                if (_EF8 != NULL) {
                    _EF8(idx, packet->mData, packet->mSize);
                }
                break;
            case 17:
                if (_EFC != NULL) {
                    _EFC(idx, packet->mData, packet->mSize);
                }
                break;
        }
        fn_8025EF04();
    }
    return 0;
}

// TODO fn_8025FFF8 calls the callback for packets of type 7, once the buffer is allocated.
void WiFi::fn_8025EB40(Unk8025EB40 callback) {
    _EE8 = callback;
}

// TODO fn_8025FFF8 calls the callback for packets of type 7, to get the size of the buffer to allocate.
void WiFi::fn_8025EB48(Unk8025EB48 callback) {
    _EE4 = callback;
}

// TODO fn_8025F134 calls the callback for packets of type 3.
void WiFi::fn_8025EB50(Unk8025EB50 callback) {
    _EF0 = callback;
}

// TODO fn_8025FFF8 calls the callback for packets of type 9, to get the size of the buffer to allocate.
void WiFi::fn_8025EB58(Unk8025EB58 callback) {
    _EEC = callback;
}

// TODO The callback receives the packets of type 15.
void WiFi::fn_8025EB60(Unk8025EB60 callback) {
    _EF4 = callback;
}

// TODO The callback receives the packets of type 16.
void WiFi::fn_8025EB68(Unk8025EB60 callback) {
    _EF8 = callback;
}

// TODO The callback receives the packets of type 17.
void WiFi::fn_8025EB70(Unk8025EB60 callback) {
    _EFC = callback;
}

// TODO Called by fn_80164B14 with the active connection.
s32 WiFi::fn_8025EB78(u16 idx, const void *data, u32 size) {
    if (size > 16) {
        return -1;
    }
    return fn_8025EBA4(15, 16, idx, data, size);
}

// TODO The packet is not freed here, and packetSize, not size, is what is sent.
s32 WiFi::fn_8025EBA4(u16 type, u16 packetSize, u16 idx, const void *data, u32 size) {
    Unk8025EBA4 *packet = static_cast<Unk8025EBA4 *>(fn_8025E474(size + 0x40));
    if (packet == NULL) {
        return 0;
    }
    packet->mType = type;
    packet->mSize = packetSize;
    packet->_4 = 0;
    packet->_6 = size;
    memcpy(packet->mData, data, size);
    return fn_80267100(packet, packet->mSize, idx);
}
