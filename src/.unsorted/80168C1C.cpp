#include ".unsorted/80168C1C.hpp"

#include ".unsorted/80164FA0.hpp"
#include ".unsorted/80169268.hpp"
#include ".unsorted/8025D7CC.hpp"
#include ".unsorted/8025DF80.hpp"

#include <revolution/os.h>
#include <string.h>

#include "common.hpp"

const u32 MESSAGE_BUFFER_SIZE = 0x8000;
const u32 PACKET_BUFFER_SIZE = 0xC000;

/* 0x8063F128 */ s32 lbl_8063F128; // never written; 1 to 3 make fn_80168F5C take one of its error paths
/* 0x8063F12C */ u32 lbl_8063F12C; // offset of the next message in lbl_8063F130
/* 0x8063F130 */ u8 *lbl_8063F130; // messages returned by fn_801691D8
/* 0x8063F134 */ u8 *lbl_8063F134; // packets of lbl_8048CB48
/* 0x8048CB48 */ Unk8025D7CC lbl_8048CB48;
/* 0x8048CB68 */ void *lbl_8048CB68[9]; // destination of the packet being received, by the index of fn_80164C2C

// TODO Name: allocates the copy of a message that fn_801691D8 returns; starts again at the beginning when the buffer
// is full, without checking whether the oldest messages are still in use
void *fn_80168C1C(u32 size) {
    if (lbl_8063F12C + size < MESSAGE_BUFFER_SIZE) {
        void *block = lbl_8063F130 + lbl_8063F12C;
        lbl_8063F12C += size;
        return block;
    }
    lbl_8063F12C = size;
    return lbl_8063F130;
}

// TODO Name: allocates the buffers once and empties the list of received packets; called with fn_801694A0
void fn_80168C48() {
    if (lbl_8063F130 == NULL) {
        lbl_8063F130 = (u8 *)Unk8025DF80::fn_8025DFD0()->fn_8025DFC0(MESSAGE_BUFFER_SIZE);
    }
    if (lbl_8063F134 == NULL) {
        lbl_8063F134 = (u8 *)Unk8025DF80::fn_8025DFD0()->fn_8025DFC0(PACKET_BUFFER_SIZE);
    }
    lbl_8048CB48.fn_8025D7CC(lbl_8063F134, PACKET_BUFFER_SIZE);
}

// TODO Name: reserves room for a packet, 4-byte aligned; only called by fn_80168DF4
void *fn_80168CBC(s32 size, u8 arg1) {
    BOOL enabled = OSDisableInterrupts();
    void *data = lbl_8048CB48.fn_8025D808(ROUNDUP(size, 4), arg1);
    OSRestoreInterrupts(enabled);
    if (data == NULL) {
        return NULL;
    }
    return PTR_ROUNDUP(data, 4);
}

// TODO Name: whether a packet is being received; only called by fn_80168F5C
BOOL fn_80168D34() {
    for (s32 i = 0; i < 9; i++) {
        if (lbl_8048CB68[i] != NULL) {
            return TRUE;
        }
    }
    return FALSE;
}

// TODO Name: called through lbl_8041F444 when a console starts to send "pseudo:fight/wcompack_chain"
s32 fn_80168DF4(u16 idx, const char *name, s32 size) {
    void *data = fn_80168CBC(size, idx);
    if (data == NULL) {
        return -1;
    }
    lbl_8048CB68[idx] = data;
    return size;
}

// TODO Name: called through lbl_8041F444 with the data of "pseudo:fight/wcompack_chain"
s32 fn_80168E58(u16 idx, const char *name, void *data, s32 size) {
    if (lbl_8048CB68[idx] == NULL) {
        return -1;
    }
    memcpy(lbl_8048CB68[idx], data, size);
    lbl_8048CB68[idx] = NULL;
    return 0;
}

// TODO Name: turns the offsets of a message packed by fn_80169560 back into pointers
Unk8016950C *fn_80168EBC(Unk8016950C *arg0) {
    arg0->_08 = (u8 *)arg0->_08 + (u32)arg0;
    if (arg0->_14 == 0) {
        arg0->_10 = NULL;
    } else {
        arg0->_10 = (u8 *)arg0->_10 + (u32)arg0;
    }
    if (arg0->_1C == 0) {
        arg0->_18 = NULL;
    } else {
        arg0->_18 = (u8 *)arg0->_18 + (u32)arg0;
    }
    if (arg0->_24 == 0) {
        arg0->_20 = NULL;
    } else {
        arg0->_20 = (u8 *)arg0->_20 + (u32)arg0;
    }
    if (arg0->_2C == 0) {
        arg0->_28 = NULL;
    } else {
        arg0->_28 = (u8 *)arg0->_28 + (u32)arg0;
    }
    return arg0;
}

// TODO Name: the next message of the received packets, still in its packet; only called by fn_801691D8
Unk8016950C *fn_80168F5C(u16 *size, u8 *idx) {
    BOOL enabled = OSDisableInterrupts();
    s32 count = lbl_8048CB48.fn_8025D7F8();
    OSRestoreInterrupts(enabled);
    if (count == 0) {
        return NULL;
    }

    while (TRUE) {
        u16 packetSize;
        u8 packetIdx;

        enabled = OSDisableInterrupts();
        count = lbl_8048CB48.fn_8025D7F8();
        OSRestoreInterrupts(enabled);
        if (count == 1 && fn_80168D34()) {
            return NULL;
        }

        enabled = OSDisableInterrupts();
        void *data = lbl_8048CB48.Peek(&packetSize, &packetIdx);
        OSRestoreInterrupts(enabled);
        if (data == NULL) {
            return NULL;
        }

        Unk80169268 *packet = (Unk80169268 *)PTR_ROUNDUP(data, 4);
        if (packet->_0 != UNK_80169268_MAGIC || lbl_8063F128 == 1) {
            enabled = OSDisableInterrupts();
            lbl_8048CB48.Next(&packetSize, &packetIdx);
            lbl_8048CB48.Dispose();
            OSRestoreInterrupts(enabled);
            fn_8016532C();
            return NULL;
        }
        if (packet->_4 == 0 || lbl_8063F128 == 2) {
            packet->_0 = 0xDEAD;
            enabled = OSDisableInterrupts();
            lbl_8048CB48.Next(&packetSize, &packetIdx);
            lbl_8048CB48.Dispose();
            OSRestoreInterrupts(enabled);
            fn_8016532C();
            return NULL;
        }
        if (packet->_8 >= packet->_4) {
            packet->_0 = 0xDEAD;
            enabled = OSDisableInterrupts();
            lbl_8048CB48.Next(&packetSize, &packetIdx);
            lbl_8048CB48.Dispose();
            OSRestoreInterrupts(enabled);
            continue;
        }

        Unk80169268Entry *entry = (Unk80169268Entry *)packet->_C;
        for (u32 i = 0; i < packet->_4; i++) {
            if (packet->_0 != UNK_80169268_MAGIC || lbl_8063F128 == 3) {
                enabled = OSDisableInterrupts();
                lbl_8048CB48.Next(&packetSize, &packetIdx);
                lbl_8048CB48.Dispose();
                OSRestoreInterrupts(enabled);
                fn_8016532C();
                return NULL;
            }
            if (i == packet->_8) {
                packet->_8++;
                if (size != NULL) {
                    *size = entry->_4;
                }
                if (idx != NULL) {
                    *idx = packetIdx;
                }
                return fn_80168EBC((Unk8016950C *)entry->_8);
            }
            entry = (Unk80169268Entry *)(entry->_8 + entry->_4);
        }
        return NULL;
    }
}

// TODO Name: a copy of the next received message, or NULL; _00 is the index of the sender, as fn_80164C2C takes it
Unk8016950C *fn_801691D8(void) {
    u16 size;
    u8 idx;
    Unk8016950C *received = fn_80168F5C(&size, &idx);
    if (received == NULL) {
        return NULL;
    }
    Unk8016950C *message = (Unk8016950C *)fn_80168C1C(size);
    memcpy(message, received, size);
    message->_00 = idx;
    return message;
}
