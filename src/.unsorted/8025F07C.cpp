#include ".unsorted/8025F07C.hpp"

#include ".unsorted/8025E348.hpp"
#include ".unsorted/8025E86C.hpp"
#include ".unsorted/8025FFF8.hpp"
#include ".unsorted/802609E0.hpp"

#include "common.hpp"

using namespace gsapi;

// Values of Unk8026419C::_00.
const u8 KIND_RECEIVE = 1;
const u8 KIND_SEND = 2;

/* 0x8063F9D6 */ static u16 lbl_8063F9D6; // counter of fn_8025FAB8

// TODO Cancels every transfer.
void WiFi::fn_8025F07C() {
    for (s32 i = 0; i < 32; i++) {
        if (!_024[i].fn_802609E0()) {
            fn_8025FF74(&_024[i]);
        }
    }
}

// TODO Clears every transfer, without freeing what they hold.
void WiFi::fn_8025F0E8() {
    for (s32 i = 0; i < 32; i++) {
        _024[i].fn_80260AD4();
    }
}

// TODO Handles a packet of type 3, a piece of a reception.
void WiFi::fn_8025F134(Unk8025EBA4 *packet, u8 idx) {
    Unk80260FA0 *data = reinterpret_cast<Unk80260FA0 *>(packet);
    Unk8026419C *transfer = fn_8025FB64(KIND_RECEIVE, data->_04);
    if (transfer == NULL) {
        return;
    }

    switch (transfer->fn_80260FA0(data)) {
        case 3: break; // nothing was missing
        case 0: {
            Unk8025F134 reply;
            reply.mType = 12;
            reply.mSize = sizeof(reply);
            reply._4 = data->_04;
            fn_80267100(&reply, sizeof(reply), idx);
            if (transfer->fn_802609F8() & 8) {
                char *name = transfer->fn_80260E88();
                if (_EF0 != NULL) {
                    if (_EF0(idx, name, transfer->fn_80260D48(), transfer->fn_80260DC8()) != 0) {
                        transfer->fn_802609F0(transfer->fn_802609F8() & ~2);
                    }
                    fn_8025FF0C(transfer->_02);
                }
            }
            break;
        }
        case 2:
            if (transfer->fn_80260C8C()) {
                transfer->_30 = fn_80263D28();
                Unk80260FA0 reply;
                reply.mType = 4;
                reply.mSize = sizeof(reply);
                reply._04 = data->_04;
                reply._06 = 0;
                reply._08 = transfer->_10;
                reply._0C = transfer->_14;
                fn_80267100(&reply, sizeof(reply), idx);
            }
            break;
    }
}

// TODO Handles a packet of type 12, the end of a sending, or of type 13, which asks for it.
void WiFi::fn_8025F2E0(Unk8025EBA4 *packet, u16 idx) {
    u16 id = packet->_4;
    switch (packet->mType) {
        case 12: {
            Unk8026419C *transfer = fn_8025FB64(KIND_SEND, id);
            if (transfer != NULL) {
                transfer->fn_80260A00();
                if (idx != transfer->fn_80260E08()) {
                    transfer->fn_80260E08(); // the result is not used
                }
                if (transfer->fn_802609F8() & 4) {
                    fn_8025FDCC(id);
                }
            }
            break;
        }
        case 13: {
            Unk8026419C *transfer = fn_8025FB64(KIND_RECEIVE, id);
            if (transfer == NULL || transfer->fn_80260B10()) {
                Unk8025F134 reply;
                reply.mType = 12;
                reply.mSize = sizeof(reply);
                reply._4 = id;
                fn_80267100(&reply, sizeof(reply), idx);
            } else {
                transfer->fn_80260CFC();
                Unk80260FA0 reply;
                reply.mType = 4;
                reply.mSize = sizeof(reply);
                reply._04 = transfer->_02;
                reply._06 = 0;
                reply._08 = transfer->_10;
                reply._0C = transfer->_14;
                if (fn_80267100(&reply, sizeof(reply), transfer->fn_80260E08()) < 0) {
                    if (fn_8026725C(transfer->fn_80260E08()) == 0) {
                        fn_8025FF0C(transfer->_02);
                    }
                }
            }
            break;
        }
    }
}

// TODO Handles a packet of type 4, the offset from which a sending goes on.
void WiFi::fn_8025F49C(Unk8025EBA4 *packet, u8 idx) {
    u32 offset = reinterpret_cast<Unk80260FA0 *>(packet)->_08;
    Unk8026419C *transfer = fn_8025FB64(KIND_SEND, packet->_4);
    if (transfer != NULL) {
        transfer->fn_80260A88(offset);
    }
}

// TODO Cancels the transfers that timed out, and sends again the packets left without an answer.
void WiFi::fn_8025F4E0() {
    for (s32 i = 0; i < 32; i++) {
        Unk8026419C *transfer = &_024[i];
        if (transfer->fn_80260A38()) {
            if ((transfer->fn_802609F8() & 1) && transfer->fn_80260B84()) {
                fn_8025FDCC(_024[i]._02);
            }
            if (transfer->fn_80260A2C() && transfer->fn_80260B10() && !transfer->fn_80260A10() &&
                transfer->fn_80260C18()) {
                transfer->fn_80260CFC();
                Unk8025F134 packet;
                packet.mType = 13;
                packet.mSize = sizeof(packet);
                packet._4 = transfer->_02;
                if (fn_80267100(&packet, sizeof(packet), transfer->fn_80260E08()) < 0) {
                    if (fn_8026725C(transfer->fn_80260E08()) == 0) {
                        fn_8025FDCC(_024[i]._02);
                    }
                }
            }
            if (transfer->fn_80260C18() && !transfer->fn_80260A2C()) {
                transfer->fn_80260CFC();
                Unk80260394 packet;
                fn_80260394(&packet, 9, transfer->_02, transfer->fn_80260D88(), transfer->fn_80260E88());
                if (fn_80267100(&packet, packet.mSize, transfer->fn_80260E08()) < 0) {
                    if (fn_8026725C(transfer->fn_80260E08()) == 0) {
                        fn_8025FDCC(_024[i]._02);
                    }
                }
            }
        }
    }

    for (s32 i = 0; i < 32; i++) {
        Unk8026419C *transfer = &_024[i];
        if (transfer->fn_80260A4C()) {
            if ((transfer->fn_802609F8() & 1) && !transfer->fn_80260B10() && transfer->fn_80260B84()) {
                fn_8025FF0C(_024[i]._02);
                fn_802671E4(transfer->fn_80260E08());
            }
            if (transfer->fn_80260C18() && transfer->fn_80260A2C()) {
                transfer->fn_80260CFC();
                Unk80260FA0 packet;
                packet.mType = 4;
                packet.mSize = sizeof(packet);
                packet._04 = transfer->_02;
                packet._06 = 0;
                packet._08 = transfer->_10;
                packet._0C = transfer->_14;
                if (fn_80267100(&packet, sizeof(packet), transfer->fn_80260E08()) < 0) {
                    if (fn_8026725C(transfer->fn_80260E08()) == 0) {
                        fn_8025FF0C(_024[i]._02);
                    }
                }
            }
            if (transfer->fn_80260C18() && !transfer->fn_80260A2C() && !transfer->fn_80260B10()) {
                transfer->fn_80260CFC();
                // the results are not used
                transfer->fn_80260E88();
                transfer->fn_80260E08();
                Unk80260394 packet;
                fn_80260394(&packet, 7, transfer->_02, transfer->fn_80260D88(), transfer->fn_80260E88());
                if (fn_80267100(&packet, packet.mSize, transfer->fn_80260E08()) < 0) {
                    if (fn_8026725C(transfer->fn_80260E08()) == 0) {
                        fn_8025FF0C(_024[i]._02);
                    }
                }
            }
        }
    }
}

// TODO Sends up to count pieces of the sendings, the oldest sending of each player first, and returns how many.
s32 WiFi::fn_8025F934(s32 count) {
    s32 sent = 0;
    u32 packetSize = fn_802670F8();
    Unk80260FA0 *packet = static_cast<Unk80260FA0 *>(fn_8025E474(packetSize + 0x40));
    if (packet == NULL) {
        return 0;
    }

    for (s32 i = 0; i < count; i++) {
        for (s32 player = 0; player <= 15; player++) {
            Unk8026419C *transfer;
            u32 oldest = 0xFFFFFFFF;
            s32 oldestIndex = -1;
            for (s32 j = 0; j < 32; j++) {
                transfer = &_024[j];
                if (transfer->fn_80260A38() && player == transfer->fn_80260E08() && transfer->fn_80260E48() < oldest) {
                    oldest = transfer->fn_80260E48();
                    oldestIndex = j;
                }
            }
            if (oldestIndex >= 0) {
                transfer = &_024[oldestIndex];
                u16 idx;
                if (transfer->fn_80260A2C() && transfer->fn_802611E8(packet, packetSize, &idx) == 0 &&
                    fn_80267100(packet, packet->mSize, idx) >= 0) {
                    transfer->fn_802612B8(packet);
                    sent++;
                }
            }
            if (sent >= count) {
                break;
            }
        }
        if (sent >= count) {
            break;
        }
    }
    fn_8025E4D0(packet);
    return sent;
}

// TODO Returns an unused id for a transfer, made of the own connection index and a counter, or -1.
s32 WiFi::fn_8025FAB8(u8 kind) {
    s32 id;
    s32 result = -1;
    for (s32 i = 0; i < 32; i++) {
        if (++lbl_8063F9D6 == 0) {
            ++lbl_8063F9D6;
        }
        id = (fn_8026703C() & 0xF) << 8 | (lbl_8063F9D6 & 0xFF);
        if (id != 0 && fn_8025FB64(kind, id) == NULL) {
            result = static_cast<u16>(id);
            break;
        }
    }
    return result;
}

// TODO Finds a transfer.
Unk8026419C *WiFi::fn_8025FB64(u8 kind, u16 id) {
    for (s32 i = 0; i < 32; i++) {
        if (_024[i].fn_80260A60(kind, id)) {
            return &_024[i];
        }
    }
    return NULL;
}

// TODO Starts a transfer; returns NULL when the id is in use or no transfer is free.
Unk8026419C *WiFi::fn_8025FBE0(u8 kind, u16 id) {
    if (fn_8025FB64(kind, id) != NULL) {
        return NULL;
    }
    for (s32 i = 0; i < 32; i++) {
        if (_024[i].fn_802609E0()) {
            _024[i].fn_80260AD4();
            _024[i]._02 = id;
            _024[i]._00 = kind;
            _024[i]._28 = fn_80263D18();
            _024[i]._2C = fn_80263D20();
            _024[i]._30 = fn_80263D28();
            return &_024[i];
        }
    }
    return NULL;
}

// TODO Gives the reception id its buffer.
s32 WiFi::fn_8025FCD4(u16 id, void *data, u32 size, u8 flags) {
    Unk8026419C *transfer = fn_8025FB64(KIND_RECEIVE, id);
    if (transfer == NULL) {
        return -1;
    }
    transfer->fn_802609F0(flags);
    return transfer->fn_80260F20(id, data, size);
}

// TODO Gives the sending id its data.
s32 WiFi::fn_8025FD4C(u16 id, void *data, u32 size, u16 idx, u8 flags) {
    Unk8026419C *transfer = fn_8025FB64(KIND_SEND, id);
    if (transfer == NULL) {
        return -1;
    }
    transfer->fn_802609F0(flags);
    return transfer->fn_802610F0(id, data, size, idx);
}

// TODO Cancels the sending id.
s32 WiFi::fn_8025FDCC(u16 id) {
    Unk8026419C *transfer = fn_8025FB64(KIND_SEND, id);
    if (transfer == NULL) {
        return -1;
    }
    fn_8025FF74(transfer);
    transfer->fn_80260AD4();
    return 0;
}

// TODO Starts the sending id to player idx.
s32 WiFi::fn_8025FE34(u16 id, u16 idx, const char *name) {
    Unk8026419C *transfer = fn_8025FBE0(KIND_SEND, id);
    if (transfer == NULL) {
        return -1;
    }
    transfer->fn_80260EC8(idx, name);
    return id;
}

// TODO Starts the reception id from player idx.
s32 WiFi::fn_8025FEA0(u16 id, u16 idx, const char *name) {
    Unk8026419C *transfer = fn_8025FBE0(KIND_RECEIVE, id);
    if (transfer == NULL) {
        return -1;
    }
    transfer->fn_80260EC8(idx, name);
    return id;
}

// TODO Cancels the reception id.
s32 WiFi::fn_8025FF0C(u16 id) {
    Unk8026419C *transfer = fn_8025FB64(KIND_RECEIVE, id);
    if (transfer == NULL) {
        return -1;
    }
    fn_8025FF74(transfer);
    transfer->fn_80260AD4();
    return 0;
}

// TODO Clears a transfer, and frees its data when the transfer owns it.
void WiFi::fn_8025FF74(Unk8026419C *transfer) {
    if (!transfer->fn_802609E0()) {
        if (transfer->fn_802609F8() & 2) {
            void *data = transfer->fn_80260D48();
            if (data != NULL) {
                fn_8025E4D0(data);
            }
        }
        transfer->fn_80260AD4();
    }
}
