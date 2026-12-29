#include ".unsorted/802609E0.hpp"

#include ".unsorted/8025E348.hpp"
#include ".unsorted/8025E86C.hpp"

#include <string.h>

#include "common.hpp"

using namespace gsapi;

// TODO Whether the entry is free.
BOOL Unk8026419C::fn_802609E0() {
    return _00 == KIND_NONE;
}

// TODO Name: flags 1, 2, 4 and 8 are tested in 8025F07C
void Unk8026419C::fn_802609F0(u8 flags) {
    _06 = flags;
}

// TODO Name
u8 Unk8026419C::fn_802609F8() {
    return _06;
}

// TODO Called when the other console ends the transfer.
void Unk8026419C::fn_80260A00() {
    _07 |= 1;
}

// TODO Name: the bit that fn_80260A00 sets when the other console ends the transfer
BOOL Unk8026419C::fn_80260A10() {
    return _07 & 1;
}

// TODO Sets the bit that fn_80260A2C returns.
void Unk8026419C::fn_80260A1C() {
    _07 |= 2;
}

// TODO Name
BOOL Unk8026419C::fn_80260A2C() {
    return _07 & 2;
}

// TODO Whether this console sends the data.
BOOL Unk8026419C::fn_80260A38() {
    return _00 == KIND_SEND;
}

// TODO Whether this console receives the data.
BOOL Unk8026419C::fn_80260A4C() {
    return _00 == KIND_RECEIVE;
}

// TODO Whether this is the transfer with the given kind and id.
BOOL Unk8026419C::fn_80260A60(u8 kind, u16 id) {
    if (kind == _00 && id == _02) {
        return TRUE;
    }
    return FALSE;
}

// TODO Goes back to an earlier offset of the data.
s32 Unk8026419C::fn_80260A88(u32 offset) {
    if (offset > _14 || offset > _0C || offset > _10) {
        return -1;
    }
    _10 = offset;
    if (!_01) {
        _01 = 1;
    }
    return 0;
}

// TODO Frees the entry.
void Unk8026419C::fn_80260AD4() {
    _00 = KIND_NONE;
    _01 = 0;
    _02 = 0;
    _04 = 0;
    _06 = 0;
    _07 = 0;
    _08 = NULL;
    _0C = 0;
    _10 = 0;
    _14 = 0;
    _18 = 0;
    _1C = 0;
    _34[0] = 0;
}

// TODO Whether all data was sent or received.
BOOL Unk8026419C::fn_80260B10() {
    if (fn_802609E0()) {
        return FALSE;
    }
    if (_14 == 0) {
        return FALSE;
    }
    if (_10 >= _14 || _10 >= _0C) {
        return TRUE;
    }
    return FALSE;
}

// TODO Whether no data packet was sent or received for too long.
BOOL Unk8026419C::fn_80260B84() {
    if (fn_802609E0()) {
        return FALSE;
    }
    if (_18 == 0) {
        return FALSE;
    }
    u32 timeout = _28;
    if (fn_80260A4C()) {
        timeout = _28 * 2;
    }
    if (fn_8025E370() - _18 >= timeout) {
        return TRUE;
    }
    return FALSE;
}

// TODO Whether it is time to send the packet again.
BOOL Unk8026419C::fn_80260C18() {
    if (fn_802609E0()) {
        return FALSE;
    }
    if (_1C == 0) {
        return FALSE;
    }
    return fn_8025E370() - _1C >= _2C;
}

// TODO Whether enough time passed since the last call.
BOOL Unk8026419C::fn_80260C8C() {
    BOOL result = FALSE;
    if (fn_802609E0()) {
        return FALSE;
    }
    if (fn_8025E370() - _20 >= _30) {
        result = TRUE;
    }
    _20 = fn_8025E370();
    return result;
}

// TODO Stores the time of the last packet.
void Unk8026419C::fn_80260CFC() {
    if (!fn_802609E0()) {
        _1C = fn_8025E370();
        if (_1C == 0) {
            _1C = -1;
        }
    }
}

// TODO The data.
void *Unk8026419C::fn_80260D48() {
    if (fn_802609E0()) {
        return NULL;
    }
    return _08;
}

// TODO The size of the data.
u32 Unk8026419C::fn_80260D88() {
    if (fn_802609E0()) {
        return 0;
    }
    return _0C;
}

// TODO How much of the data was sent or received so far.
u32 Unk8026419C::fn_80260DC8() {
    if (fn_802609E0()) {
        return 0;
    }
    return _10;
}

// TODO The index of the other console.
u16 Unk8026419C::fn_80260E08() {
    if (fn_802609E0()) {
        return 0;
    }
    return _04;
}

// TODO The time at which the name was set.
u32 Unk8026419C::fn_80260E48() {
    if (fn_802609E0()) {
        return 0;
    }
    return _24;
}

// TODO The name.
char *Unk8026419C::fn_80260E88() {
    if (fn_802609E0()) {
        return NULL;
    }
    return _34;
}

// TODO Sets the index of the other console and the name.
void Unk8026419C::fn_80260EC8(u16 idx, const char *name) {
    strncpy(_34, name, sizeof(_34));
    _34[sizeof(_34) - 1] = 0;
    _04 = idx;
    _24 = fn_8025E370();
}

// TODO Starts to receive data into the buffer.
s32 Unk8026419C::fn_80260F20(u16 id, void *data, u32 size) {
    if (_02 != id) {
        return -1;
    }
    _00 = KIND_RECEIVE;
    _01 = 1;
    _08 = data;
    _0C = size;
    _10 = 0;
    _14 = 0;
    _18 = fn_8025E370();
    if (_18 == 0) {
        _18 = -1;
    }
    _1C = _18;
    return 0;
}

// TODO Copies the data of a packet to the buffer; returns 0 when everything arrived, 2 when a packet is missing.
s32 Unk8026419C::fn_80260FA0(Unk80260FA0 *packet) {
    if (packet->mType != 3) {
        return -1;
    }
    if (packet->_04 != _02) {
        return -1;
    }
    if (_00 != KIND_RECEIVE) {
        return -1;
    }
    if (!_01) {
        return 3;
    }
    _18 = fn_8025E370();
    if (_18 == 0) {
        _18 = -1;
    }
    _1C = _18;
    u32 offset = packet->_08;
    u32 size = packet->_06;
    _14 = packet->_0C;
    if (offset > _10) {
        return 2;
    }
    if (offset >= _0C) {
        offset = _0C;
        size = 0;
    }
    if (offset + size >= _0C) {
        size = _0C - offset;
    }
    u32 end = offset + size;
    if (_10 < end && size != 0) {
        memcpy((u8 *)_08 + offset, packet->mData, size);
        _10 = end;
    }
    if (_10 >= _0C || _10 >= _14) {
        _01 = 0;
        return 0;
    }
    return 1;
}

// TODO Starts to send data.
s32 Unk8026419C::fn_802610F0(u16 id, void *data, u32 size, u16 idx) {
    if (_02 != id) {
        return -1;
    }
    _00 = KIND_SEND;
    _01 = 1;
    _04 = idx;
    _08 = data;
    _0C = size;
    _10 = 0;
    _14 = size;
    _18 = fn_8025E370();
    if (_18 == 0) {
        _18 = -1;
    }
    _1C = _18;
    return 0;
}

// TODO Starts to send the data from the beginning again.
s32 Unk8026419C::fn_80261178() {
    if (fn_802609E0()) {
        return -1;
    }
    if (_00 != KIND_SEND) {
        return -1;
    }
    if (!_01) {
        return -1;
    }
    _10 = 0;
    return 0;
}

// TODO Fills a packet with the next part of the data.
s32 Unk8026419C::fn_802611E8(Unk80260FA0 *packet, u32 packetSize, u16 *idx) {
    if (_00 != KIND_SEND || !_01) {
        return -1;
    }
    u32 maxSize = packetSize - sizeof(Unk80260FA0);
    u32 size = _14 - _10;
    // the copy below can read one byte past the end of data with an odd size, as in the original
    if (size & 1) {
        size++;
    }
    if (size > maxSize) {
        size = maxSize;
    }
    packet->mType = 3;
    packet->mSize = size + sizeof(Unk80260FA0);
    packet->_04 = _02;
    packet->_06 = size;
    packet->_08 = _10;
    packet->_0C = _14;
    memcpy(packet->mData, (u8 *)_08 + _10, size);
    if (idx) {
        *idx = _04;
    }
    return 0;
}

// TODO Counts a packet as sent, once fn_80267100 has taken it.
s32 Unk8026419C::fn_802612B8(Unk80260FA0 *packet) {
    if (_00 != KIND_SEND || !_01) {
        return -1;
    }
    if (packet->_04 != _02) {
        return -1;
    }
    _18 = fn_8025E370();
    if (_18 == 0) {
        _18 = -1;
    }
    _1C = _18;
    _10 += packet->_06;
    if (_10 >= _14) {
        _01 = 0;
    }
    return 0;
}
