#include ".unsorted/8025FFF8.hpp"

#include ".unsorted/8025E348.hpp"
#include ".unsorted/8025E86C.hpp"
#include ".unsorted/802609E0.hpp"

#include <cstring>

#include "common.hpp"

using namespace gsapi;

// TODO Handles the packets that ask for data (type 7) or announce it (type 9), and their answers (types 8, 10, 11).
void WiFi::fn_8025FFF8(Unk8025EBA4 *packet, u16 idx) {
    Unk80260394 *request = reinterpret_cast<Unk80260394 *>(packet);
    switch (packet->mType) {
        case 7: {
            s32 size = request->_08;
            void *data = NULL;
            Unk8026419C *transfer = fn_8025FB64(KIND_SEND, request->_04);
            if (transfer != NULL) {
                transfer->fn_80260A88(0);
                break;
            }
            if (size > 0) {
                if (_EE8 != NULL) {
                    if (_EE4 != NULL) {
                        s32 dataSize = _EE4(request->_0C, size);
                        if (dataSize > 0 && dataSize < size) {
                            size = dataSize;
                        }
                    }
                    data = fn_8025E474(size);
                } else {
                    data = NULL;
                }
            }
            if (data != NULL) {
                if (_EE8(request->_0C, data, size) < 0) {
                    fn_8025E4D0(data);
                    data = NULL;
                } else {
                    s32 result = fn_8025FE34(request->_04, idx, request->_0C);
                    if (result >= 0) {
                        result = fn_8025FD4C(request->_04, data, size, idx, 7);
                    }
                    if (result < 0) {
                        fn_8025E4D0(data);
                        data = NULL;
                    } else {
                        transfer = fn_8025FB64(KIND_SEND, request->_04);
                        if (transfer != NULL) {
                            transfer->fn_80260A1C();
                        }
                    }
                }
            }
            if (data == NULL) {
                request->mType = 8;
                request->_08 = -1;
                fn_80267100(request, request->mSize, idx);
            }
            break;
        }
        case 9: {
            Unk8026419C *transfer = fn_8025FB64(KIND_RECEIVE, request->_04);
            if (transfer != NULL) {
                request->mType = 10;
                fn_80267100(request, request->mSize, idx);
                break;
            }
            s32 size = 0;
            void *data = NULL;
            s32 sentSize = request->_08;
            if (sentSize > 0 && _EEC != NULL) {
                s32 dataSize = _EEC(idx, request->_0C, sentSize);
                if (dataSize > 0) {
                    size = dataSize;
                    data = fn_8025E474(size);
                }
            }
            if (size != 0 && data != NULL) {
                s32 result = fn_8025FEA0(request->_04, idx, request->_0C);
                if (result >= 0) {
                    result = fn_8025FCD4(request->_04, data, size, 11);
                }
                if (result < 0) {
                    fn_8025E4D0(data);
                    data = NULL;
                } else {
                    transfer = fn_8025FB64(KIND_RECEIVE, request->_04);
                    if (transfer != NULL) {
                        transfer->fn_80260A1C();
                    }
                    request->mType = 10;
                    fn_80267100(request, request->mSize, idx);
                }
            }
            if (data == NULL) {
                request->mType = 11;
                request->_08 = -1;
                fn_80267100(request, request->mSize, idx);
            }
            break;
        }
        case 8: {
            Unk8026419C *transfer = fn_8025FB64(KIND_RECEIVE, request->_04);
            if (transfer != NULL) {
                fn_8025FF0C(transfer->_02);
            }
            break;
        }
        case 10: {
            Unk8026419C *transfer = fn_8025FB64(KIND_SEND, request->_04);
            if (transfer != NULL) {
                transfer->fn_80260A1C();
            }
            break;
        }
        case 11: {
            Unk8026419C *transfer = fn_8025FB64(KIND_SEND, request->_04);
            if (transfer != NULL && idx == transfer->fn_80260E08()) {
                fn_8025FDCC(transfer->_02);
            }
            break;
        }
    }
}

// TODO Fills a packet of type 7 or 9, and returns its size, or -1 when the name is too long.
s32 WiFi::fn_80260394(Unk80260394 *packet, u16 type, u16 id, u32 size, const char *name) {
    u32 length;
    if (name != NULL) {
        length = strlen(name);
    } else {
        length = 0;
    }
    if (length >= sizeof(packet->_0C)) {
        return -1;
    }
    s32 packetSize = length + 13;
    if (name != NULL) {
        memcpy(packet->_0C, name, length);
        packet->_0C[length] = '\0';
        if (packetSize & 1) {
            length++;
            packetSize++;
            packet->_0C[length] = '\0';
        }
    }
    packet->mType = type;
    packet->mSize = packetSize;
    packet->_04 = id;
    packet->_06 = length;
    packet->_08 = size;
    return packetSize;
}

// TODO Tells whether the reception id is still going on.
BOOL WiFi::fn_80260458(u16 id) {
    Unk8026419C *transfer = fn_8025FB64(KIND_RECEIVE, id);
    if (transfer == NULL) {
        return FALSE;
    }
    return !transfer->fn_80260B10();
}

// TODO Returns the size of what the reception id received, once it has ended.
s32 WiFi::fn_8026049C(u16 id) {
    Unk8026419C *transfer = fn_8025FB64(KIND_RECEIVE, id);
    if (transfer == NULL) {
        return 0;
    }
    if (transfer->fn_80260B10()) {
        return transfer->_10;
    }
    return 0;
}

// TODO Cancels the reception id.
s32 WiFi::fn_802604F8(u16 id) {
    return fn_8025FF0C(id);
}

// TODO Creates a reception from player idx and returns its id; fn_80260580 starts it.
s32 WiFi::fn_802604FC(u16 idx, const char *name) {
    s32 id = fn_8025FAB8(KIND_RECEIVE);
    if (id < 0) {
        return -1;
    }
    s32 result = fn_8025FEA0(id, idx, name);
    if (result < 0) {
        return -1;
    }
    return result;
}

// TODO Asks for the data of the reception id with a packet of type 7.
s32 WiFi::fn_80260580(u16 id, void *data, s32 size) {
    Unk8026419C *transfer = fn_8025FB64(KIND_RECEIVE, id);
    if (transfer == NULL) {
        return -1;
    }
    if (fn_8025FCD4(id, data, size, 0) < 0) {
        return -1;
    }
    const char *name = transfer->fn_80260E88();
    u16 idx = transfer->fn_80260E08();
    Unk80260394 packet;
    fn_80260394(&packet, 7, id, size, name);
    if (fn_80267100(&packet, packet.mSize, idx) < 0) {
        fn_8025FF0C(id);
        return -1;
    }
    return size;
}

// TODO Creates a sending to player idx and returns its id; fn_802606FC starts it.
s32 WiFi::fn_80260678(u16 idx, const char *name) {
    s32 id = fn_8025FAB8(KIND_SEND);
    if (id < 0) {
        return -1;
    }
    s32 result = fn_8025FE34(id, idx, name);
    if (result < 0) {
        return -1;
    }
    return result;
}

// TODO Announces the data of the sending id with a packet of type 9.
s32 WiFi::fn_802606FC(u16 id, void *data, s32 size) {
    Unk8026419C *transfer = fn_8025FB64(KIND_SEND, id);
    if (transfer == NULL) {
        return -1;
    }
    const char *name = transfer->fn_80260E88();
    u16 idx = transfer->fn_80260E08();
    Unk80260394 packet;
    fn_80260394(&packet, 9, id, size, name);
    if (fn_80267100(&packet, packet.mSize, idx) < 0) {
        fn_8025FDCC(id);
        return -1;
    }
    transfer->fn_802609F0(0);
    if (transfer->fn_802610F0(id, data, size, idx) < 0) {
        return -1;
    }
    return size;
}

// TODO Announces the sending id again and starts it over.
s32 WiFi::fn_802607F8(u16 id) {
    Unk8026419C *transfer = fn_8025FB64(KIND_SEND, id);
    if (transfer == NULL) {
        return -1;
    }
    const char *name = transfer->fn_80260E88();
    u16 idx = transfer->fn_80260E08();
    Unk80260394 packet;
    fn_80260394(&packet, 9, id, transfer->fn_80260D88(), name);
    if (fn_80267100(&packet, packet.mSize, idx) < 0) {
        fn_8025FDCC(id);
        return -1;
    }
    if (transfer->fn_80261178() < 0) {
        return -1;
    }
    return 0;
}

// TODO Tells whether the sending id is still going on, without a timeout.
BOOL WiFi::fn_802608CC(u16 id) {
    Unk8026419C *transfer = fn_8025FB64(KIND_SEND, id);
    if (transfer == NULL) {
        return FALSE;
    }
    if (transfer->fn_80260B84()) {
        return FALSE;
    }
    if (transfer->fn_80260B10() && transfer->fn_80260A10()) {
        return FALSE;
    }
    return TRUE;
}

// TODO Returns the size of what the sending id sent, once the other console has ended it.
s32 WiFi::fn_80260950(u16 id) {
    Unk8026419C *transfer = fn_8025FB64(KIND_SEND, id);
    if (transfer == NULL) {
        return 0;
    }
    if (transfer->fn_80260B10() && transfer->fn_80260A10()) {
        return transfer->_10;
    }
    return 0;
}

// TODO Cancels the sending id.
s32 WiFi::fn_802609BC(u16 id) {
    return fn_8025FDCC(id);
}
