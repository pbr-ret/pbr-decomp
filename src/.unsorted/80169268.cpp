#include ".unsorted/80169268.hpp"

#include ".unsorted/8016340C.hpp"
#include ".unsorted/80163674.hpp"
#include ".unsorted/801679F8.hpp"
#include ".unsorted/8025DF80.hpp"
#include "decomp.h"

#include <revolution/os.h>
#include <string.h>

#include "common.hpp"

const u32 BUFFER_SIZE = 0x8000;

/* 0x8063F140 */ u32 lbl_8063F140;          // size of the data in lbl_8063F144
/* 0x8063F144 */ Unk80169268 *lbl_8063F144; // messages waiting to be sent
/* 0x8063F148 */ u32 lbl_8063F148;          // size of the buffer lbl_8063F144
/* 0x8048CB90 */ OSMutex lbl_8048CB90;      // held while fn_80169268 and fn_801693B0 use the variables above
/* 0x8048CBA8 */ Unk80163614 lbl_8048CBA8;  // calls fn_801693B0 after a delay, or again after a failure

// TODO Name: adds a message to the buffer. The size of the first one is rounded up in its entry, that of the next ones
// is not, and ROUNDUP(size, 3) clears bit 1 only: both have no effect because fn_8016950C returns multiples of 4.
s32 fn_80169268(void *message, u32 size) {
    OSLockMutex(&lbl_8048CB90);
    if (lbl_8063F140 == 0) {
        if (size > lbl_8063F148) {
            OSUnlockMutex(&lbl_8048CB90);
            return -1;
        }
        Unk80169268 *packet = lbl_8063F144;
        Unk80169268Entry *entry = (Unk80169268Entry *)packet->_C;
        packet->_0 = UNK_80169268_MAGIC;
        packet->_4 = 1;
        packet->_8 = 0;
        entry->_0 = UNK_80169268_MAGIC;
        entry->_4 = ROUNDUP(size, 4);
        memcpy(entry->_8, message, size);
        lbl_8063F140 = sizeof(Unk80169268) + sizeof(Unk80169268Entry) + ROUNDUP(size, 3);
        OSUnlockMutex(&lbl_8048CB90);
        return 0;
    }

    if (size + sizeof(Unk80169268Entry) > lbl_8063F148 - lbl_8063F140) {
        OSUnlockMutex(&lbl_8048CB90);
        return -1;
    }
    Unk80169268 *packet = lbl_8063F144;
    packet->_4++;
    Unk80169268Entry *entry = (Unk80169268Entry *)((u8 *)packet + lbl_8063F140);
    entry->_0 = UNK_80169268_MAGIC;
    entry->_4 = size;
    memcpy(entry->_8, message, size);
    lbl_8063F140 += ROUNDUP(size + sizeof(Unk80169268Entry), 4);
    OSUnlockMutex(&lbl_8048CB90);
    return 0;
}

// TODO Name: sends the buffer; also the callback of its own timer. arg0 is the player of 80163674, arg1 the delay
// before the buffer is sent, 0 to send it now. -5 is the result of fn_80164794 when it is still busy.
void fn_801693B0(void *arg0, void *arg1) {
    s32 player = (s32)arg0;
    s32 delay = (s32)arg1;
    if (!OSTryLockMutex(&lbl_8048CB90)) {
        OSLockMutex(&lbl_8048CB90);
    }
    fn_80163614(&lbl_8048CBA8);
    if (lbl_8063F140 == 0) {
        OSUnlockMutex(&lbl_8048CB90);
        return;
    }
    s32 result;
    if (delay == 0) {
        result = fn_80164794(player, "pseudo:fight/wcompack_chain", lbl_8063F144, lbl_8063F140);
        delay = 300;
    } else {
        result = -5;
    }
    if (result == 0) {
        lbl_8063F140 = 0;
    } else if (result == -5) {
        fn_8016358C(&lbl_8048CBA8, delay, fn_801693B0, (void *)player, NULL);
    }
    OSUnlockMutex(&lbl_8048CB90);
}

// TODO Name: allocates the buffer once and empties it; called with fn_80168C48
void fn_801694A0() {
    if (lbl_8063F144 == NULL) {
        lbl_8063F144 = (Unk80169268 *)Unk8025DF80::fn_8025DFD0()->fn_8025DFC0(BUFFER_SIZE);
        lbl_8063F148 = BUFFER_SIZE;
        OSInitMutex(&lbl_8048CB90);
    }
    lbl_8063F140 = 0;
    fn_80163580(&lbl_8048CBA8);
}

// TODO Name: size of a message once fn_80169560 has packed it
u32 fn_8016950C(Unk8016950C *arg0) {
    u32 size = sizeof(Unk8016950C);
    size += ROUNDUP(arg0->_0C, 4);
    size += ROUNDUP(arg0->_14, 4);
    size += ROUNDUP(arg0->_1C, 4);
    size += ROUNDUP(arg0->_24, 4);
    size += ROUNDUP(arg0->_2C, 4);
    return size;
}

// TODO Name: packs arg0 into arg1, whose pointers become offsets; fn_80168EBC does the opposite
void fn_80169560(Unk8016950C *arg0, Unk8016950C *arg1) {
    memset(arg1, 0, sizeof(Unk8016950C));
    u8 *out = (u8 *)(arg1 + 1);
    arg1->_00 = arg0->_00;
    arg1->_04 = arg0->_04;
    arg1->_05 = arg0->_05;
    arg1->_06 = arg0->_06;
    arg1->_07 = arg0->_07;

    memcpy(out, arg0->_08, arg0->_0C);
    arg1->_08 = (void *)(out - (u8 *)arg1);
    arg1->_0C = arg0->_0C;
    out += ROUNDUP(arg0->_0C, 4);

    memcpy(out, arg0->_10, arg0->_14);
    arg1->_10 = (void *)(out - (u8 *)arg1);
    arg1->_14 = arg0->_14;
    out += ROUNDUP(arg0->_14, 4);

    memcpy(out, arg0->_18, arg0->_1C);
    arg1->_18 = (void *)(out - (u8 *)arg1);
    arg1->_1C = arg0->_1C;
    out += ROUNDUP(arg0->_1C, 4);

    memcpy(out, arg0->_20, arg0->_24);
    arg1->_20 = (void *)(out - (u8 *)arg1);
    arg1->_24 = arg0->_24;
    out += ROUNDUP(arg0->_24, 4);

    memcpy(out, arg0->_28, arg0->_2C);
    arg1->_28 = (void *)(out - (u8 *)arg1);
    arg1->_2C = arg0->_2C;
}

// TODO Name: sends a message after a delay of arg2; only called by fn_80168B48
s32 fn_801696B8(u32 arg0, Unk8016950C *arg1, s32 arg2) {
    s32 player = fn_80167A30(arg0);
    if (player < 0) {
        return -1;
    }
    if (!fn_80164C04(player)) {
        return -2;
    }
    u32 size = fn_8016950C(arg1);
    Unk8016950C *packed = (Unk8016950C *)Unk8025DF80::fn_8025DFD0()->fn_8025DFC0(size);
    if (packed == NULL) {
        return -1;
    }
    fn_80169560(arg1, packed);
    s32 result = fn_80169268(packed, size);
    Unk8025DF80::fn_8025DFD0()->fn_8025DFC8(packed);
    if (result != 0) {
        return -1;
    }
    fn_801693B0((void *)player, (void *)arg2);
    return 0;
}
