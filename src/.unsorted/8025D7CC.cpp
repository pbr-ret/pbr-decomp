#include ".unsorted/8025D7CC.hpp"

#include <revolution/os.h>

#include "common.hpp"

const u8 PACKET_MAGIC = 0x77;

static inline void initPacket(Unk8025D808 *packet, u8 arg1, u16 packetSize, u16 size) {
    packet->mMagic = PACKET_MAGIC;
    packet->_1 = arg1;
    packet->_2 = packetSize;
    packet->mSize = size;
    packet->_6 = 0;
}

// TODO Name; sets the buffer and empties it. Called by the packet queues of 8025B6E8 and by 80168C1C.
void Unk8025D7CC::fn_8025D7CC(void *buffer, u32 size) {
    u8 *start = static_cast<u8 *>(buffer);
    _00 = start;
    _04 = start + size;
    _08 = start;
    _0C = start;
    _10 = start;
    _14 = start + size;
    _18 = 0;
    _1C = 0;
}

// TODO Name; packets not yet disposed of
s32 Unk8025D7CC::fn_8025D7F8() {
    return _1C;
}

// TODO Name; packets not yet passed by Next
s32 Unk8025D7CC::fn_8025D800() {
    return _18;
}

// TODO Name; reserves a packet and returns its data, or NULL when the buffer is full
void *Unk8025D7CC::fn_8025D808(u16 size, u8 arg1) {
    if (size == 0) {
        return NULL;
    }
    size += 1;
    size &= ~1;
    u16 dataSize = size;
    size += sizeof(Unk8025D808);
    size = (size + 7) / 8 * 8;

    if (_10 > _08) {
        if ((u32)(_04 - _10) >= size) {
            Unk8025D808 *packet = (Unk8025D808 *)_10;
            initPacket(packet, arg1, size, dataSize);
            _10 += size;
            _18++;
            _1C++;
            return packet->mData + packet->_6;
        }
        if ((u32)(_08 - _00) >= size) {
            Unk8025D808 *packet = (Unk8025D808 *)_00;
            initPacket(packet, arg1, size, dataSize);
            _14 = _10;
            _10 = _00 + size;
            _18++;
            _1C++;
            return packet->mData + packet->_6;
        }
    } else if (_10 < _08) {
        if ((u32)(_08 - _10) >= size) {
            Unk8025D808 *packet = (Unk8025D808 *)_10;
            initPacket(packet, arg1, size, dataSize);
            _10 += size;
            _18++;
            _1C++;
            return packet->mData + packet->_6;
        }
    } else if (_1C == 0) {
        if ((u32)(_04 - _00) >= size) {
            Unk8025D808 *packet = (Unk8025D808 *)_00;
            initPacket(packet, arg1, size, dataSize);
            _08 = _00;
            _0C = _00;
            _14 = _04;
            _10 = _00 + size;
            _18++;
            _1C++;
            return packet->mData + packet->_6;
        }
    }
    return NULL;
}

void *Unk8025D7CC::Peek(u16 *size, u8 *arg1) {
    if (_18 == 0) {
        return NULL;
    }
    if (_0C >= _14) {
        _0C = _00;
    }
    Unk8025D808 *packet = (Unk8025D808 *)_0C;
    if (packet->mMagic != PACKET_MAGIC) {
        OSReport("Peek: Bad Magic = 0x%04x\n", packet->mMagic);
    }
    if (size != NULL) {
        *size = packet->mSize;
    }
    if (arg1 != NULL) {
        *arg1 = packet->_1;
    }
    return packet->mData + packet->_6;
}

void *Unk8025D7CC::Next(u16 *size, u8 *arg1) {
    if (_18 == 0) {
        return NULL;
    }
    if (_0C >= _14) {
        _0C = _00;
    }
    Unk8025D808 *packet = (Unk8025D808 *)_0C;
    if (packet->mMagic != PACKET_MAGIC) {
        OSReport("Next: Bad Magic = 0x%04x\n", packet->mMagic);
    }
    u8 *next = (u8 *)packet + packet->_2;
    if (next >= _14) {
        _0C = _00;
    } else {
        _0C = next;
    }
    _18--;
    if (size != NULL) {
        *size = packet->mSize;
    }
    if (arg1 != NULL) {
        *arg1 = packet->_1;
    }
    return packet->mData + packet->_6;
}

s32 Unk8025D7CC::Dispose() {
    if (_1C == 0) {
        return -1;
    }
    Unk8025D808 *packet = (Unk8025D808 *)_08;
    if (packet->mMagic != PACKET_MAGIC) {
        OSReport("Dispose: Bad Magic = 0x%04x\n", packet->mMagic);
    }
    packet->mMagic = 0;
    u8 *next = (u8 *)packet + packet->_2;
    if (_18 == _1C) {
        if (next >= _14) {
            _0C = _00;
            _08 = _00;
            _14 = _04;
        } else {
            _0C = next;
            _08 = next;
        }
        _18--;
        _1C--;
    } else {
        if (next >= _14) {
            _08 = _00;
            _14 = _04;
        } else {
            _08 = next;
        }
        _1C--;
    }
    return 0;
}
