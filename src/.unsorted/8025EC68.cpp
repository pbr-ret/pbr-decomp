#include ".unsorted/8025EC68.hpp"

#include ".unsorted/8025DF80.hpp"
#include ".unsorted/8025E86C.hpp"

#include <revolution/os.h>

#include "common.hpp"

using namespace gsapi;

const u16 PACKET_TYPE_COUNT = 18;

// TODO Queues a received packet, and empties the queues when there is no room left.
void WiFi::fn_8025EC68(void *data, u16 size, u8 idx, BOOL arg3) {
    BOOL enabled = OSDisableInterrupts();
    s32 result = Unk8025DF80::fn_8025DFD0()->fn_8025E304()->fn_8025D000(data, size, idx, arg3);
    OSRestoreInterrupts(enabled);
    if (result < 0) {
        enabled = OSDisableInterrupts();
        Unk8025DF80::fn_8025DFD0()->fn_8025E304()->fn_8025CF50();
        OSRestoreInterrupts(enabled);
    }
}

// TODO Queues a packet to send.
s32 WiFi::fn_8025ECF8(void *data, u16 size, BOOL arg2, u16 idx) {
    if (size < 4 || size > 0x400) {
        return -1;
    }
    Unk8025EBA4 *packet = static_cast<Unk8025EBA4 *>(data);
    if (packet == NULL) {
        return -1;
    }
    if (packet->mType >= PACKET_TYPE_COUNT) {
        return -1;
    }
    if (fn_802645C4() == 0) {
        return -1;
    }
    packet->mSize = size;
    BOOL enabled = OSDisableInterrupts();
    s32 result = Unk8025DF80::fn_8025DFD0()->fn_8025E304()->fn_8025D0D0(packet, size, arg2, idx);
    OSRestoreInterrupts(enabled);
    return result;
}

// TODO Frees a packet of fn_8025EFA4.
void WiFi::fn_8025EDC8(void *data) {
    BOOL enabled = OSDisableInterrupts();
    Unk8025DF80::fn_8025DFD0()->fn_8025E304()->fn_8025D304(data);
    OSRestoreInterrupts(enabled);
}

// TODO Drops the packets to send.
void WiFi::fn_8025EE18() {
    BOOL enabled = OSDisableInterrupts();
    if (Unk8025DF80::fn_8025DFD0()->fn_8025E304()->fn_8025D2CC() != 0) {
        Unk8025DF80::fn_8025DFD0()->fn_8025E304()->fn_8025CF9C();
    }
    OSRestoreInterrupts(enabled);
}

// TODO Returns the next received packet, with a type of 0 when it is malformed.
Unk8025EBA4 *WiFi::fn_8025EE6C(u8 *idx) {
    u16 size;
    BOOL enabled = OSDisableInterrupts();
    Unk8025EBA4 *packet =
        static_cast<Unk8025EBA4 *>(Unk8025DF80::fn_8025DFD0()->fn_8025E304()->fn_8025D31C(&size, idx));
    OSRestoreInterrupts(enabled);
    if (packet != NULL) {
        if (packet->mSize > size) {
            packet->mType = 0;
            packet->mSize = 0;
        }
        if (packet->mType >= PACKET_TYPE_COUNT) {
            packet->mType = 0;
            packet->mSize = 0;
        }
    }
    return packet;
}

// TODO Drops the oldest received packet.
s32 WiFi::fn_8025EF04() {
    BOOL enabled = OSDisableInterrupts();
    s32 result = Unk8025DF80::fn_8025DFD0()->fn_8025E304()->fn_8025D390();
    OSRestoreInterrupts(enabled);
    return result;
}

// TODO Returns the number of packets to send.
s32 WiFi::fn_8025EF54() {
    s32 count;
    BOOL enabled = OSDisableInterrupts();
    count = Unk8025DF80::fn_8025DFD0()->fn_8025E304()->fn_8025D2CC();
    OSRestoreInterrupts(enabled);
    return count;
}

// TODO Returns the oldest packet to send, which stays in the queue.
void *WiFi::fn_8025EFA4(u16 *size, u16 *idx) {
    void *data;
    BOOL enabled = OSDisableInterrupts();
    data = Unk8025DF80::fn_8025DFD0()->fn_8025E304()->fn_8025D218(size, idx);
    OSRestoreInterrupts(enabled);
    return data;
}

// TODO Drops the oldest packet to send.
s32 WiFi::fn_8025F00C() {
    s32 result;
    BOOL enabled = OSDisableInterrupts();
    result = Unk8025DF80::fn_8025DFD0()->fn_8025E304()->fn_8025D2E8();
    OSRestoreInterrupts(enabled);
    return result;
}
