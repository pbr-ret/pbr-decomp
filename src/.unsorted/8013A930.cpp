#include ".unsorted/8013A930.hpp"

#include ".unsorted/8000748C.hpp"
#include ".unsorted/800097D8.hpp"
#include ".unsorted/8000ADC0.hpp"
#include ".unsorted/800559D4.hpp"
#include ".unsorted/800598F8.hpp"
#include ".unsorted/8005A588.hpp"
#include ".unsorted/800E4234.hpp"
#include ".unsorted/80158E50.hpp"
#include ".unsorted/8015D390.hpp"
#include ".unsorted/80162784.hpp"
#include ".unsorted/80162B70.hpp"
#include ".unsorted/80249D38.hpp"
#include ".unsorted/80250F18.hpp"
#include ".unsorted/8025DF80.hpp"
#include ".unsorted/802ED204.hpp"
#include ".unsorted/8038F1CC.hpp"
#include "gs/GScache.hpp"
#include "gs/GSmem.hpp"
#include "gs/GSrender.hpp"

#include <cstdio>
#include <cstring>
#include <revolution/arc.h>

#include "common.hpp"

#define SWAP16(x) ((u16)((((x) & 0xFF) << 8) | (((x) >> 8) & 0xFF)))
#define SWAP32(x) (((x) << 24) | (((x) << 8) & 0xFF0000) | (((x) >> 8) & 0xFF00) | (((x) >> 24) & 0xFF))

enum {
    PACKET_DATA_SIZE = 0x68,
    PACKET_COUNT     = 10,
    SEQUENCE_LENGTH  = 72,
    GIFT_FILE_COUNT  = 52,
};

// A part of a gift, as the DS receives it. The numbers are in the byte order of the DS.
// size: 0x70
struct Unk8013B298 {
    /* 0x00 */ u16 _00; // checksum of the gift
    /* 0x02 */ u16 _02; // index of the part, 0xFFFF for the header of the gift
    /* 0x04 */ u32 _04; // size of the gift
    /* 0x08 */ u8 _08[PACKET_DATA_SIZE];
};

// A category of the shop.
// size: 0x6
struct Unk8041D160 {
    /* 0x0 */ u8 _0;  // button
    /* 0x1 */ u8 _1;  // category
    /* 0x2 */ u16 _2; // message with the name
    /* 0x4 */ u16 _4; // message with the description
};

// The animations of a layout.
// size: 0x8
struct Unk8041D1A8 {
    /* 0x0 */ u32 _0; // to open
    /* 0x4 */ u32 _4; // to close
};

extern f32 lbl_8063D988;

/* 0x8063EFA8 */ static Unk8013A930 *lbl_8063EFA8;

/* 0x80482C10 */ static void *lbl_80482C10[GIFT_FILE_COUNT];
/* 0x80482CE0 */ static Unk8013A930 lbl_80482CE0;
/* 0x804833F0 */ static u8 lbl_804833F0[PACKET_COUNT][PACKET_DATA_SIZE];
/* 0x80483800 */ static ARCHandle lbl_80483800;
/* 0x8048381C */ static Unk8013B298 lbl_8048381C[SEQUENCE_LENGTH];
/* 0x8048579C */ static Unk8013B298 lbl_8048579C[PACKET_COUNT];
/* 0x80485BFC */ static u16 lbl_80485BFC[8][32];

// The order in which the parts of a gift are sent: 0 for the header, else the index of the part plus 1.
/* 0x8041D118 */ static s8 lbl_8041D118[SEQUENCE_LENGTH] = {
    1, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 5, 0, 0, 0,
    0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0, 0, 0, 0, 9, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x8041D160 */ static Unk8041D160 lbl_8041D160[10] = {
    {21, 0, 0x2E9C, 0x2E91},
    {22, 1, 0x2E9D, 0x2E92},
    {23, 2, 0x2E9E, 0x2E93},
    {24, 8, 0x2E9F, 0x2E94},
    {25, 3, 0x2EA0, 0x2E95},
    {26, 6, 0x2EA1, 0x2E96},
    {27, 4, 0x2EA2, 0x2E97},
    {28, 5, 0x2EA3, 0x2E98},
    {29, 9, 0x2EA4, 0x2E99},
    {30, 7, 0x2EA5, 0x2E9A},
};

/* 0x8041D19C */ static u16 lbl_8041D19C[6] = {0x2EBA, 0x2EBB, 0x2EBC, 0x2EBD, 0x2EBE, 0x2EBF};

/* 0x8041D1A8 */ static Unk8041D1A8 lbl_8041D1A8[13] = {
    { 0,  0},
    { 4,  3},
    {24, 23},
    { 6,  5},
    { 2,  1},
    {14, 13},
    { 2,  1},
    { 4,  3},
    { 4,  3},
    { 6,  5},
    { 4,  3},
    { 4,  3},
    { 0,  0},
};

// TODO Name: called once by fn_800559D4, with the other scenes.
void fn_8013A930() {
    lbl_8063EFA8 = &lbl_80482CE0;
    for (int i = 0; i < 13; i++) {
        lbl_8063EFA8->_004[i] = NULL;
        lbl_8063EFA8->_038[i] = -1;
        lbl_8063EFA8->_6FC[i] = 0;
    }
    lbl_8063EFA8->_6A0 = 0;
    lbl_8063EFA8->_688 = -1;
    lbl_8063EFA8->_6AC = -1;
    lbl_8063EFA8->_6B4 = 50;
}

// TODO Name: called by the scene 0x834 to load the layouts and the gifts.
void fn_8013A9BC() {
    lbl_8063EFA8->_004[1] = fn_80055D98(14, 0x044E1A00);
    lbl_8063EFA8->_004[4] = fn_80055D98(14, 0x19A51A00);
    lbl_8063EFA8->_004[3] = fn_80055D98(14, 0x044F1A00);
    lbl_8063EFA8->_004[2] = fn_80055D98(1020, 0x1D5C1A00);
    lbl_8063EFA8->_004[5] = fn_80055D98(1020, 0x1D5E1A00);
    lbl_8063EFA8->_004[6] = fn_80055D98(1020, 0x1D5D1A00);
    lbl_8063EFA8->_004[7] = fn_80055D98(1020, 0x1D5B1A00);
    lbl_8063EFA8->_004[8] = fn_80055D98(1020, 0x235B1A00);
    lbl_8063EFA8->_004[9] = fn_80055D98(1020, 0x23821A00);
    lbl_8063EFA8->_004[10] = fn_80055D98(1020, 0x23591A00);
    lbl_8063EFA8->_004[11] = fn_80055D98(1020, 0x235A1A00);
    lbl_8063EFA8->_004[12] = fn_80055D98(1020, 0x23581A00);
    lbl_8063EFA8->_038[1] = fn_80253C38(lbl_8063EFA8->_004[1], NULL, NULL, fn_8013B478, -1, 0, TRUE, 0);
    lbl_8063EFA8->_038[4] = fn_80253C38(lbl_8063EFA8->_004[4], NULL, fn_8013B550, NULL, -1, 0, TRUE, 0);
    lbl_8063EFA8->_038[7] = fn_80253C38(lbl_8063EFA8->_004[7], NULL, fn_8013BF80, fn_8013BF84, -1, 0, TRUE, 0);
    lbl_8063EFA8->_038[3] = fn_80253C38(lbl_8063EFA8->_004[3], NULL, NULL, fn_8013B66C, -1, 0, TRUE, 0);
    lbl_8063EFA8->_038[2] = fn_80253C38(lbl_8063EFA8->_004[2], NULL, fn_8013B768, fn_8013B820, -1, 0, TRUE, 0);
    lbl_8063EFA8->_038[5] = fn_80253C38(lbl_8063EFA8->_004[5], NULL, fn_8013B9C8, fn_8013BA8C, -1, 0, TRUE, 0);
    lbl_8063EFA8->_038[6] = fn_80253C38(lbl_8063EFA8->_004[6], NULL, fn_8013BD3C, fn_8013BE0C, -1, 0, TRUE, 0);
    lbl_8063EFA8->_038[8] = fn_80253C38(lbl_8063EFA8->_004[8], NULL, fn_8013C3AC, fn_8013C434, -1, 0, TRUE, 0);
    lbl_8063EFA8->_038[9] = fn_80253C38(lbl_8063EFA8->_004[9], NULL, fn_8013C59C, fn_8013C6E4, -1, 0, TRUE, 0);
    lbl_8063EFA8->_038[10] = fn_80253C38(lbl_8063EFA8->_004[10], NULL, fn_8013C75C, fn_8013C7E4, -1, 0, TRUE, 0);
    lbl_8063EFA8->_038[11] = fn_80253C38(lbl_8063EFA8->_004[11], NULL, fn_8013C8D4, fn_8013CAF0, -1, 0, TRUE, 0);
    lbl_8063EFA8->_038[12] = fn_80253C38(lbl_8063EFA8->_004[12], NULL, NULL, NULL, -1, 0, TRUE, 0);
    fn_80253DF0(lbl_8063EFA8->_038[5], 10, 1);
    lbl_8063EFA8->_690 = 0;
    lbl_8063EFA8->_684 = 0x4000;
    lbl_8063EFA8->_680 = fn_80253F6C(NULL, NULL, -1);
    u32 fileId = 0x2B7F0000;
    switch (fn_80058BA4()) {
        case 4: fileId = 0x2BA20000; break;
        case 3: fileId = 0x2BA00000; break;
        case 1: fileId = 0x2BA10000; break;
        case 2: fileId = 0x2BA30000; break;
    }
    ARCInitHandle(GScache::getCachedFile(1020, fileId), &lbl_80483800);
    for (int i = 0; i < GIFT_FILE_COUNT; i++) {
        char path[64];
        ARCFileInfo file;
        sprintf(path, "%02d.bin", i + 1);
        if (ARCFastOpen(&lbl_80483800, ARCConvertPathToEntrynum(&lbl_80483800, path), &file)) {
            lbl_80482C10[i] = ARCGetStartAddrInMem(&file);
        } else {
            lbl_80482C10[i] = NULL;
        }
    }
    lbl_8063EFA8->_698 = fn_80162A90(8);
    lbl_8063EFA8->_6CA = 1;
    lbl_8063EFA8->_6CB = 1;
    lbl_8063EFA8->_6C4 = -1;
}

// TODO Name: called by the scene 0x834 once fn_8013A9BC is done, with 0 for the shop and 1 for the gifts.
void fn_8013AEE0(BOOL arg0) {
    lbl_8063EFA8->_000 = arg0;
    if (arg0 == 0) {
        lbl_8063EFA8->_690 = 0;
        lbl_8063EFA8->_68C = 21;
        lbl_8063EFA8->_688 = 21;
    } else {
        lbl_8063EFA8->_690 = 7;
        lbl_8063EFA8->_688 = 99;
    }
    fn_80253F6C(fn_8013D0F0, fn_8013EE50, lbl_8063EFA8->_680);
    fn_800579FC(2);
}

// TODO Name: called by the scene 0x834 when fn_8013B03C returns 0xC000.
void fn_8013AF6C() {
    for (int i = 0; i < 13; i++) {
        if (lbl_8063EFA8->_038[i] != -1) {
            fn_80253CCC(lbl_8063EFA8->_038[i]);
        }
        if (lbl_8063EFA8->_004[i] != NULL) {
            fn_80055E30(lbl_8063EFA8->_004[i]);
        }
        lbl_8063EFA8->_004[i] = NULL;
        lbl_8063EFA8->_038[i] = -1;
    }
    fn_80253F8C(lbl_8063EFA8->_680);
    lbl_8063EFA8->_680 = -1;
    lbl_8063EFA8->_684 = 0x4000;
}

// TODO Name: read by the scene 0x834 to find the menu to go back to.
BOOL fn_8013B030() {
    return lbl_8063EFA8->_000;
}

// TODO Name: polled by the scene 0x834, which goes on when it gets 0xC000.
u32 fn_8013B03C() {
    return lbl_8063EFA8->_684;
}

// TODO Name: checksum of a gift, whose numbers are in the byte order of the DS.
u16 fn_8013B048(const u16 *data, int size) {
    u16 value;
    u16 sum = 0;
    for (u16 i = 0; i < size / 2; i++) {
        value = sum + SWAP16(data[i]);
        sum = (value << 1) | (value >> 15);
    }
    return sum;
}

// TODO Name: encrypts a gift and prepares the packets that are sent to the DS.
void fn_8013B094(void *data, int size) {
    int i;
    u16 checksum;
    u32 swappedSize = SWAP32(size);
    checksum = SWAP16(fn_8013B048(static_cast<u16 *>(data), size));
    u16 key[4];
    NETGetWirelessMacAddress(key);
    u16 mask = 0x3FA2;
    key[0] = SWAP16(key[0]);
    key[1] = SWAP16(key[1]);
    key[2] = SWAP16(key[2]);
    key[3] = key[1];
    key[1] = SWAP16(checksum);
    for (i = 0; i < 4; i++) {
        key[i] = mask ^ key[i];
        mask = key[i];
    }
    key[0] = SWAP16(key[0]);
    key[1] = SWAP16(key[1]);
    key[2] = SWAP16(key[2]);
    key[3] = SWAP16(key[3]);
    Unk80300C10 *state = static_cast<Unk80300C10 *>(GSmem::allocFromHeap(gUnkHeap2, OSRoundUp32B(sizeof(Unk80300C10))));
    fn_80300C10(state, reinterpret_cast<u8 *>(key), sizeof(key));
    fn_80300E68(state, lbl_804833F0[0], static_cast<u8 *>(data), size);
    GSmem::freeToHeap(gUnkHeap2, state);
    for (i = 0; i < PACKET_COUNT; i++) {
        lbl_8048579C[i]._00 = checksum;
        lbl_8048579C[i]._02 = SWAP16(static_cast<u8>(i));
        lbl_8048579C[i]._04 = swappedSize;
        memcpy(lbl_8048579C[i]._08, lbl_804833F0[i], PACKET_DATA_SIZE);
    }
    lbl_8048579C[PACKET_COUNT - 1]._00 = checksum;
    lbl_8048579C[PACKET_COUNT - 1]._02 = 0xFFFF;
    lbl_8048579C[PACKET_COUNT - 1]._04 = swappedSize;
    memcpy(lbl_8048579C[PACKET_COUNT - 1]._08, data, PACKET_DATA_SIZE);
    for (i = 0; i < SEQUENCE_LENGTH; i++) {
        if (lbl_8041D118[i] == 0) {
            lbl_8048381C[i] = lbl_8048579C[PACKET_COUNT - 1];
        } else {
            lbl_8048381C[i] = lbl_8048579C[lbl_8041D118[i] - 1];
        }
    }
}

// TODO Name: sets the help message that fn_8013EE50 shows.
void fn_8013B2D8(s32 arg0, u32 message) {
    lbl_8063EFA8->_6DC = arg0;
    lbl_8063EFA8->_6D8 = message;
}

// TODO Name: converts a button or a category with lbl_8041D160: 0 button to category, 1 category to name, 2 button to
// description, 3 category to button, 4 button to index, 5 button to name.
u32 fn_8013B2EC(s32 value, int kind) {
    switch (kind) {
        case 0:
            for (int i = 0; i < 10; i++) {
                if (value == lbl_8041D160[i]._0) {
                    return lbl_8041D160[i]._1;
                }
            }
            break;
        case 1:
            for (int i = 0; i < 10; i++) {
                if (value == lbl_8041D160[i]._1) {
                    return lbl_8041D160[i]._2;
                }
            }
            break;
        case 2:
            for (int i = 0; i < 10; i++) {
                if (value == lbl_8041D160[i]._0) {
                    return lbl_8041D160[i]._4;
                }
            }
            break;
        case 3:
            for (int i = 0; i < 10; i++) {
                if (value == lbl_8041D160[i]._1) {
                    return lbl_8041D160[i]._0;
                }
            }
            break;
        case 4:
            for (int i = 0; i < 10; i++) {
                if (value == lbl_8041D160[i]._0) {
                    return i;
                }
            }
            break;
        case 5:
            for (int i = 0; i < 10; i++) {
                if (value == lbl_8041D160[i]._0) {
                    return lbl_8041D160[i]._2;
                }
            }
            break;
    }
    return 0;
}

// TODO Name: third callback of layout 1, the return button.
void fn_8013B478(s16 handle, Unk802540F8 *element) {
    u32 id;
    fn_80253EDC(handle, element, 3, &id);
    Unk80058FD4 quad;
    Unk8005AF78 texCoords;
    switch (id) {
        case 0:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(99, &quad);
            break;
        case 1:
            texCoords._0[0][0] = texCoords._0[0][1] = texCoords._0[3][0] = texCoords._0[1][1] = 0.0f;
            texCoords._0[1][0] = texCoords._0[2][1] = texCoords._0[2][0] = texCoords._0[3][1] = 1.0f;
            fn_80253F04(handle, element, 2, fn_8005A9F8(27));
            fn_80253F04(handle, element, 1, &texCoords);
            break;
    }
}

// TODO Name: second callback of layout 4, the title of the screen.
void fn_8013B550(s16 handle, Unk8025402C *element) {
    u32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 1:
            switch (lbl_8063EFA8->_6AC) {
                case -1: fn_80253EB4(handle, element, 2, 0x2E86); break;
                case -2: fn_80253EB4(handle, element, 2, 0x2EB4); break;
                case -3: fn_80253EB4(handle, element, 2, 0x2EB5); break;
                case -4: fn_80253EB4(handle, element, 2, 0x2EA6); break;
                case -5: fn_80253EB4(handle, element, 2, 0x43E4); break;
                default: fn_80253EB4(handle, element, 2, static_cast<u16>(fn_8013B2EC(lbl_8063EFA8->_688, 1))); break;
            }
            break;
    }
}

// TODO Name: third callback of layout 3, the two arrows.
void fn_8013B66C(s16 handle, Unk802540F8 *element) {
    u32 id;
    fn_80253EDC(handle, element, 3, &id);
    Unk80058FD4 quad;
    switch (id) {
        case 0:
        case 1:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(id + 1, &quad);
            break;
        case 2:
            if (lbl_8063EFA8->_6CA == 0) {
                element->_0c._2 >>= 2;
                element->_0c._3 >>= 2;
                element->_0c._4 >>= 2;
            }
            break;
        case 3:
            if (lbl_8063EFA8->_6CB == 0) {
                element->_0c._2 >>= 2;
                element->_0c._3 >>= 2;
                element->_0c._4 >>= 2;
            }
            break;
    }
}

// TODO Name: second callback of layout 2, the description of the current category.
void fn_8013B768(s16 handle, Unk8025402C *element) {
    u32 id;
    u16 message = 0xFFFF;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 32:
            if (lbl_8063EFA8->_68C == 0) {
                message = 0x2E9B;
            } else {
                int index = lbl_8063EFA8->_68C - 21;
                if (lbl_8063EFA8->_658[index] == 0) {
                    message = 0x5235;
                } else {
                    message = fn_8013B2EC(lbl_8063EFA8->_68C, 2);
                }
            }
            break;
    }
    if (message != 0xFFFF) {
        fn_80253EB4(handle, element, 2, message);
    }
}

// TODO Name: third callback of layout 2, the list of the categories.
void fn_8013B820(s16 handle, Unk802540F8 *element) {
    u32 id;
    int index;
    u16 message = 0xFFFF;
    fn_80253EDC(handle, element, 3, &id);
    Unk80058FD4 quad;
    switch (id) {
        case 21:
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
        case 27:
        case 28:
        case 29:
        case 30:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(id, &quad);
            break;
        case 1:
            index = 0;
            message = 0x2E87;
            break;
        case 3:
            index = 1;
            message = 0x2E88;
            break;
        case 5:
            index = 2;
            message = 0x2E89;
            break;
        case 7:
            index = 3;
            message = 0x2E8A;
            break;
        case 9:
            index = 4;
            message = 0x2E8B;
            break;
        case 11:
            index = 5;
            message = 0x2E8C;
            break;
        case 13:
            index = 6;
            message = 0x2E8D;
            break;
        case 15:
            index = 7;
            message = 0x2E8E;
            break;
        case 17:
            index = 8;
            message = 0x2E8F;
            break;
        case 19:
            index = 9;
            message = 0x2E90;
            break;
    }
    if (message != 0xFFFF) {
        fn_80253EDC(handle, element, 6, &quad);
        u32 alpha = element->_0c._5;
        u32 color = alpha | 0x3F3F3F00;
        if (lbl_8063EFA8->_658[index] != 0) {
            color = alpha | 0xFFFFFF00;
        }
        s32 x;
        s32 y;
        s16 width = quad._00[1] - quad._00[0];
        s16 height = quad._10[2] - quad._10[0];
        x = quad._00[0];
        y = quad._10[0];
        fn_80250134(message, x, y, width, height, color);
    }
}

// TODO Name: second callback of layout 5, the number of lines.
void fn_8013B9C8(s16 handle, Unk8025402C *element) {
    lbl_8063EFA8->_6B0 += lbl_8063EFA8->_6B8;
    lbl_8063EFA8->_6B8 = 0;
    if (fn_80253DE0(handle) <= 1) {
        lbl_8063EFA8->_6C0 = TRUE;
    } else {
        lbl_8063EFA8->_6C0 = FALSE;
    }
    u32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 25:
            fn_8015C308(8, reinterpret_cast<const void *>(lbl_8063EFA8->_654));
            fn_80253EB4(handle, element, 2, 0x2CD9);
            break;
    }
}

// TODO Name: third callback of layout 5, the names and the prices of the lines.
void fn_8013BA8C(s16 handle, Unk802540F8 *element) {
    u32 id;
    u32 color;
    s32 x;
    s32 y;
    s16 width;
    s16 height;
    u32 message;
    u16 index = 0xFFFF;
    fn_80253EDC(handle, element, 3, &id);
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 6, &quad);
    switch (id) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            if (id + lbl_8063EFA8->_6B0 + 1 < lbl_8063EFA8->_654) {
                fn_80059A3C(id + 50, &quad);
            }
            break;
    }
    u8 alpha = element->_0c._5;
    color = alpha | 0xFFFFFF00;
    width = quad._00[1] - quad._00[0];
    height = quad._10[2] - quad._10[0];
    x = quad._00[0];
    y = quad._10[0];
    switch (id) {
        case 7:
            if (lbl_8063EFA8->_6C0 == TRUE) {
                index = 0;
            }
            break;
        case 9:  index = 1; break;
        case 13: index = 2; break;
        case 16: index = 3; break;
        case 19: index = 4; break;
        case 22: index = 5; break;
    }
    if (index != 0xFFFF) {
        index += lbl_8063EFA8->_6B0;
        if (lbl_8063EFA8->_054[index]._4 != 0) {
            if (lbl_8063EFA8->_054[index]._7 == 0) {
                color = alpha | 0x3F3F3F00;
            }
            fn_80250134(lbl_8063EFA8->_054[index]._4, x, y, width, height, color);
        }
    } else {
        switch (id) {
            case 8:
                if (lbl_8063EFA8->_6C0 == TRUE) {
                    index = 0;
                    message = 0x2EAD;
                }
                break;
            case 10:
                index = 1;
                message = 0x2EAE;
                break;
            case 14:
                index = 2;
                message = 0x2EAF;
                break;
            case 17:
                index = 3;
                message = 0x2EB0;
                break;
            case 20:
                index = 4;
                message = 0x2EB1;
                break;
            case 23:
                index = 5;
                message = 0x2EB2;
                break;
        }
        if (index != 0xFFFF) {
            index += lbl_8063EFA8->_6B0;
            if (lbl_8063EFA8->_054[index]._4 != 0) {
                if (lbl_8063EFA8->_054[index]._7 != 0) {
                    fn_8015C308(105, reinterpret_cast<const void *>(lbl_8063EFA8->_054[index]._0));
                    fn_80250134(message, x, y, width, height, color);
                } else {
                    fn_80250134(0x2EB3, x, y, width, height, color);
                }
            }
        }
    }
}

// TODO Name: second callback of layout 6; hides the elements that the screen does not use.
void fn_8013BD3C(s16 handle, Unk8025402C *element) {
    u32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 15:
            if (lbl_8063EFA8->_6A0 != 2) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            if (lbl_8063EFA8->_6A0 != 1) {
                fn_80253EB4(handle, element, 1, 0);
            } else if (id != 2) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
    }
}

// TODO Name: third callback of layout 6, the money and the texts that _6C8 lights.
void fn_8013BE0C(s16 handle, Unk802540F8 *element) {
    u32 id;
    fn_80253EDC(handle, element, 3, &id);
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 6, &quad);
    u8 alpha = element->_0c._5;
    u32 color = alpha | 0xFFFFFF00;
    s32 x;
    s32 y;
    s16 width = quad._00[1] - quad._00[0];
    s16 height = quad._10[2] - quad._10[0];
    x = quad._00[0];
    y = quad._10[0];
    switch (id) {
        case 1:
            fn_80250134(0x2E84, x, y, width, height, color);
            fn_8015C308(104, reinterpret_cast<const void *>(fn_80162A90(8)));
            fn_80250134(0x2E85, x, y + 30, width, height, color);
            break;
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
            if (lbl_8063EFA8->_6A0 == 1) {
                int index = id - 9;
                if (!(lbl_8063EFA8->_6C8 & (1 << index))) {
                    color = alpha | 0x80808000;
                }
                fn_80250134(lbl_8041D19C[index], x - 18, y, width, height, color);
            }
            break;
    }
}

// TODO Name: second callback of layout 7.
void fn_8013BF80(s16 handle, Unk8025402C *element) {}

// TODO Name: third callback of layout 7, the page of a line.
void fn_8013BF84(s16 handle, Unk802540F8 *element) {
    u32 id;
    fn_80253EDC(handle, element, 3, &id);
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 6, &quad);
    u8 alpha = element->_0c._5;
    u32 color = alpha | 0xFFFFFF00;
    u32 buttonColor = color;
    s32 x;
    s32 y;
    s16 width = quad._00[1] - quad._00[0];
    s16 height = quad._10[2] - quad._10[0];
    x = quad._00[0];
    y = quad._10[0];
    switch (id) {
        case 0:
            if (lbl_8063EFA8->_054[lbl_8063EFA8->_6C4]._7 == 1) {
                fn_80059A3C(id + 10, &quad);
            } else {
                quad._00[0] = quad._10[0] = quad._00[1] = quad._10[1] = quad._00[2] = quad._10[2] = quad._00[3] =
                    quad._10[3] = 0.0f;
                fn_80059A3C(id + 10, &quad);
            }
            break;
        case 3: fn_80250134(lbl_8063EFA8->_054[lbl_8063EFA8->_6C4]._4, x, y, width, height, buttonColor); break;
        case 2:
            fn_8015C308(104, reinterpret_cast<const void *>(lbl_8063EFA8->_054[lbl_8063EFA8->_6C4]._0));
            fn_80250134(0x2EB7, x, y, width, height, color);
            break;
        case 4:
            if (lbl_8063EFA8->_000 == 0) {
                u32 message = fn_800E8DAC(lbl_8063EFA8->_688, lbl_8063EFA8->_054[lbl_8063EFA8->_6C4]._A);
                fn_80250134(message, x, y, width, height, color);
            }
            break;
        case 10:
            if (lbl_8063EFA8->_000 == 1) {
                u32 message = lbl_8063CE34._6c.fn_80398C90(lbl_8063EFA8->_054[lbl_8063EFA8->_6C4]._A);
                fn_80250134(message, x, y, width, height, color);
            }
            break;
        case 6:
            if (lbl_8063EFA8->_054[lbl_8063EFA8->_6C4]._0 > lbl_8063EFA8->_69C) {
                buttonColor = alpha | 0x80808000;
            }
            if (lbl_8063EFA8->_054[lbl_8063EFA8->_6C4]._7 == 1) {
                fn_80250134(0x2EC0, x, y, width, height, buttonColor);
            } else {
                fn_80250134(0x503C, x, y, width, height, color);
            }
            break;
        case 9:
            switch (lbl_8063EFA8->_6D0) {
                case 99: fn_80250134(0x5175, x, y, width, height, buttonColor); break;
                case 1:  fn_80250134(0x5173, x, y, width, height, buttonColor); break;
                case 2:  fn_80250134(0x5174, x, y, width, height, buttonColor); break;
                default:
                    if (lbl_8063EFA8->_054[lbl_8063EFA8->_6C4]._0 <= lbl_8063EFA8->_69C) {
                        if (lbl_8063EFA8->_000 == 1) {
                            fn_80250134(0x2EC1, x, y, width, height, color);
                        } else {
                            fn_80250134(0x5172, x, y, width, height, color);
                        }
                    } else {
                        fn_80250134(0x503D, x, y, width, height, color);
                    }
                    break;
            }
            break;
        case 7:
            if (lbl_8063EFA8->_054[lbl_8063EFA8->_6C4]._0 > lbl_8063EFA8->_69C) {
                element->_0c._2 >>= 2;
                element->_0c._3 >>= 2;
                element->_0c._4 >>= 2;
            }
            if (lbl_8063EFA8->_054[lbl_8063EFA8->_6C4]._7 == 0) {
                fn_80253F04(handle, element, 2, NULL);
            }
            break;
    }
}

// TODO Name: second callback of layout 8, the titles of the explanation.
void fn_8013C3AC(s16 handle, Unk8025402C *element) {
    u32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 3: fn_80253EB4(handle, element, 2, 0x43E4); break;
        case 7: fn_80253EB4(handle, element, 2, 0x43E9); break;
    }
}

// TODO Name: third callback of layout 8, the explanation of the gifts.
void fn_8013C434(s16 handle, Unk802540F8 *element) {
    u32 id;
    fn_80253EDC(handle, element, 3, &id);
    Unk80058FD4 quad;
    switch (id) {
        case 0:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(id + 1, &quad);
            break;
        case 5: {
            fn_80253EDC(handle, element, 6, &quad);
            u32 message;
            switch (lbl_8063EFA8->_6D4) {
                case 0: message = 0x43E5; break;
                case 1: message = 0x43E6; break;
                case 2: message = 0x43E7; break;
                case 3: message = 0x43E8; break;
                case 4: message = 0x51D9; break;
                case 5:
                case 6: message = 0x5510; break;
            }
            u32 color = element->_0c._5 | 0xFFFFFF00;
            s32 x = quad._00[0];
            s32 y = quad._10[0];
            s32 width = quad._00[1] - quad._00[0];
            s32 height = quad._10[2] - quad._10[0];
            fn_80250134(message, x - 30, y, width, height, color);
            break;
        }
    }
}

// TODO Name: second callback of layout 9, the question before the connection.
void fn_8013C59C(s16 handle, Unk8025402C *element) {
    u32 id;
    void *value;
    Unk80250F18_88 *text;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 4: fn_80253EB4(handle, element, 2, 0x43EA); break;
        case 7:
            fn_80253E8C(handle, element, 5, &value);
            text = static_cast<Unk80250F18_88 *>(value);
            text->_0 = lbl_80485BFC[0];
            fn_802503D8(0x43EB, text->_0);
            text->_4.r = 0xFF;
            text->_4.g = 0xFF;
            text->_4.b = 0xFF;
            text->_4.a = element->_5;
            text->_9 = 0x84;
            fn_80253EB4(handle, element, 2, -2);
            break;
        case 9:
            fn_80253E8C(handle, element, 5, &value);
            text = static_cast<Unk80250F18_88 *>(value);
            text->_0 = lbl_80485BFC[1];
            fn_802503D8(0x43EC, text->_0);
            text->_4.r = 0xFF;
            text->_4.g = 0xFF;
            text->_4.b = 0xFF;
            text->_4.a = element->_5;
            text->_9 = 0x84;
            fn_80253EB4(handle, element, 2, -2);
            break;
    }
}

// TODO Name: third callback of layout 9, its two buttons.
void fn_8013C6E4(s16 handle, Unk802540F8 *element) {
    u32 id;
    fn_80253EDC(handle, element, 3, &id);
    Unk80058FD4 quad;
    switch (id) {
        case 1:
        case 2:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(id, &quad);
            break;
    }
}

// TODO Name: second callback of layout 10.
void fn_8013C75C(s16 handle, Unk8025402C *element) {
    u32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 4: fn_80253EB4(handle, element, 2, 0x43ED); break;
        case 8: fn_80253EB4(handle, element, 2, 0x43EF); break;
    }
}

// TODO Name: third callback of layout 10.
void fn_8013C7E4(s16 handle, Unk802540F8 *element) {
    u32 id;
    fn_80253EDC(handle, element, 3, &id);
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 6, &quad);
    u32 color = element->_0c._5 | 0xFFFFFF00;
    s32 x = quad._00[0];
    s32 y = quad._10[0];
    s32 width = quad._00[1] - quad._00[0];
    s32 height = quad._10[2] - quad._10[0];
    switch (id) {
        case 6: fn_80250134(0x43EE, x - 30, y, width, height, color); break;
        case 2: fn_80253F04(handle, element, 2, NULL); break;
    }
}

// TODO Name: second callback of layout 11, the texts while the gift is sent and after.
void fn_8013C8D4(s16 handle, Unk8025402C *element) {
    u32 id;
    void *value;
    Unk80250F18_88 *text;
    int message = 0;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 3:
            if (lbl_8063EFA8->_6E8 != 0) {
                message = 0x43F0;
            } else {
                message = 0x43F3;
            }
            break;
        case 5:
            if (lbl_8063EFA8->_6E8 != 0) {
                message = 0x43F1;
            } else {
                message = 0x43F4;
            }
            break;
        case 10: message = 0x43F6; break;
        case 7:
            if (lbl_8063EFA8->_6E8 != 0) {
                message = 0x43F2;
            } else {
                message = 0x43F5;
            }
            break;
        case 12:
            if (lbl_8063EFA8->_6E8 != 0) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 11: {
            fn_80253E8C(handle, element, 5, &value);
            text = static_cast<Unk80250F18_88 *>(value);
            text->_0 = lbl_80485BFC[2];
            u8 refreshRate = GSvideo::getInstance()->getRefreshRate();
            fn_8015C308(23, reinterpret_cast<const void *>((refreshRate + lbl_8063EFA8->_6E8 - 1) / refreshRate));
            fn_802503D8(0x50A3, text->_0);
            text->_4.r = 0xFF;
            text->_4.g = 0xFF;
            text->_4.b = 0xFF;
            text->_4.a = element->_5;
            text->_9 = 0x84;
            fn_80253EB4(handle, element, 2, -2);
            break;
        }
        case 13:
            if (lbl_8063EFA8->_6E8 == 0) {
                fn_80253E8C(handle, element, 5, &value);
                text = static_cast<Unk80250F18_88 *>(value);
                text->_0 = lbl_80485BFC[3];
                fn_802503D8(0x46DD, text->_0);
                text->_4.r = 0xFF;
                text->_4.g = 0xFF;
                text->_4.b = 0xFF;
                text->_4.a = element->_5;
                text->_9 = 0x84;
                fn_80253EB4(handle, element, 2, -2);
            }
            break;
    }
    if (message != 0) {
        fn_80253EB4(handle, element, 2, message);
    }
}

// TODO Name: third callback of layout 11.
void fn_8013CAF0(s16 handle, Unk802540F8 *element) {}

// TODO Name: starts an animation of a layout.
void fn_8013CAF4(s32 layout, u32 arg1, u32 arg2, u32 arg3) {
    fn_80253DF0(lbl_8063EFA8->_038[layout], static_cast<u16>(arg1), 1);
    fn_80253DB0(lbl_8063EFA8->_038[layout], static_cast<u16>(arg2), static_cast<u16>(arg3));
}

// TODO Name: opens a layout.
void fn_8013CB5C(s32 layout) {
    BOOL isShown;
    fn_80253E4C(lbl_8063EFA8->_038[layout], 8, &isShown);
    if (!isShown) {
        fn_8013CAF4(layout, 8, lbl_8041D1A8[layout]._0, 0);
    }
}

// TODO Name: closes a layout. fn_8013CC50 hides it at the end of the animation.
void fn_8013CBCC(s32 layout) {
    BOOL isShown;
    fn_80253E4C(lbl_8063EFA8->_038[layout], 8, &isShown);
    if (isShown) {
        lbl_8063EFA8->_6FC[layout] = 1;
        fn_8013CAF4(layout, 8, lbl_8041D1A8[layout]._4, 0);
    }
}

// TODO Name: hides the layouts that fn_8013CBCC closed.
void fn_8013CC50() {
    for (int i = 0; i < 13; i++) {
        if (lbl_8063EFA8->_6FC[i] == 1) {
            lbl_8063EFA8->_6FC[i] = 0;
            fn_80253DF0(lbl_8063EFA8->_038[i], 8, 0);
        }
    }
}

// TODO Name: changes the state once the animation of a layout is over, or at once for 0.
void fn_8013CCC8(s32 layout, u32 state) {
    if (layout != 0) {
        lbl_8063EFA8->_6A4 = layout;
        lbl_8063EFA8->_6A8 = state;
        lbl_8063EFA8->_690 = 46;
    } else {
        lbl_8063EFA8->_690 = state;
    }
}

// TODO Name: changes the state after a delay.
void fn_8013CCFC(s32 frameCount, u32 state) {
    lbl_8063EFA8->_6E0 = frameCount;
    if (frameCount != 0) {
        lbl_8063EFA8->_6A8 = state;
        lbl_8063EFA8->_690 = 47;
    } else {
        lbl_8063EFA8->_690 = state;
    }
}

// TODO Name: counts the lines of each category.
void fn_8013CD30() {
    int i;
    int j;
    int availableCount;
    int count;
    u8 category;
    for (i = 0; i < 10; i++) {
        category = lbl_8041D160[i]._1;
        count = fn_800E8AA0(category);
        availableCount = 0;
        for (j = 0; j < count; j++) {
            if (fn_800E9018(category, j) == 1) {
                availableCount++;
            }
        }
        lbl_8063EFA8->_658[i] = availableCount;
    }
}

// TODO Name: lists the lines of a category, or the gifts for 99.
void fn_8013CDD4(s32 category) {
    int i;
    int count;
    int lineCount;
    Unk8013A930_054 *line = lbl_8063EFA8->_054;
    for (i = 0; i < 0x80; i++) {
        line[i]._4 = 0;
    }
    lineCount = 0;
    if (category == 99) {
        count = lbl_8063CE34._6c.fn_80398C0C();
        for (i = 0; i < count; i++) {
            if (fn_80162A90(lbl_8063CE34._6c.fn_80398CC4(i)) == 1) {
                line->_0 = lbl_8063CE34._6c.fn_80398C28(i) * 100;
                line->_4 = lbl_8063CE34._6c.fn_80398C5C(i);
                line->_7 = 1;
                line->_8 = 0;
                line->_A = i;
                line++;
                lineCount++;
            }
        }
        lbl_8063EFA8->_654 = lineCount;
    } else {
        count = fn_800E8AA0(category);
        for (i = 0; i < count; i++) {
            if (fn_800E9018(category, i) == 1) {
                line->_0 = fn_800E8B74(category, i);
                line->_4 = fn_800E8C98(category, i);
                line->_7 = fn_800E91A4(category, i) != 1;
                line->_8 = fn_800E8EC0(category, i);
                line->_A = i;
                line++;
                lineCount++;
            }
        }
        lbl_8063EFA8->_654 = lineCount;
    }
}

// TODO Name: the line at an offset from the current one, or the current one at the ends.
s32 fn_8013CF60(s32 offset) {
    s32 index = lbl_8063EFA8->_6C4 + offset;
    if (index < 0 || index == lbl_8063EFA8->_654) {
        return lbl_8063EFA8->_6C4;
    }
    return index;
}

// TODO Name: buys a line. Returns FALSE when the money is short.
BOOL fn_8013CF84(s32 category, s32 index) {
    u32 price = lbl_8063EFA8->_054[index]._0;
    u32 money = fn_80162A90(8);
    if (money < price) {
        return FALSE;
    }
    fn_80162940(8, money - price, TRUE);
    fn_800E9330(category, lbl_8063EFA8->_054[index]._A);
    return TRUE;
}

// TODO Name: links the buttons of the page of a line, with or without the button to buy.
void fn_8013D004(BOOL arg0) {
    if (arg0) {
        fn_800599C8(10, 0, 0, 1, 0, 0);
        fn_800599C8(1, 0, 10, 0, 2, 0);
        fn_800599C8(2, 1, 10, 0, 99, 0);
        fn_800599C8(99, 2, 10, 0, 0, 0);
    } else {
        fn_800599C8(1, 0, 0, 0, 2, 0);
        fn_800599C8(2, 1, 0, 0, 99, 0);
        fn_800599C8(99, 2, 0, 0, 0, 0);
    }
}

// TODO Name: first callback of _680, the state machine of the screen.
// TODO Does not match yet: mHomeMenuActive is loaded twice, because GSvideo::_unkCondition1 is not const (0x1D68 bytes
// instead of 0x1D60).
void fn_8013D0F0(f32) {
    if (GSrender::sInstance->getHomeMenuActive() || GSrender::sInstance->_unkCondition1()) {
        return;
    }
    u32 button;
    switch (lbl_8063EFA8->_690) {
        case 0:
            fn_8013CD30();
            fn_8013CB5C(1);
            fn_8013CB5C(4);
            fn_8013CB5C(2);
            fn_8013CB5C(6);
            fn_8013CAF4(2, 8, 0, 0);
            fn_8013CCC8(6, 2);
            lbl_8063EFA8->_6AC = -1;
            lbl_8063EFA8->_6A0 = 0;
            lbl_8063EFA8->_688 = 21;
            break;
        case 1:
            lbl_8063EFA8->_6A0 = 0;
            lbl_8063EFA8->_6AC = -1;
            lbl_8063EFA8->_688 = fn_8013B2EC(lbl_8063EFA8->_688, 3);
            fn_80253DB0(lbl_8063EFA8->_038[2], static_cast<u16>(lbl_8063EFA8->_688), 0);
            fn_80253DB0(lbl_8063EFA8->_038[1], 2, 0);
            fn_8013CB5C(2);
            fn_8013CCC8(2, 2);
            break;
        case 2:
            lbl_8063EFA8->_690 = 3;
            fn_800598F8(0, 0);
            fn_800599C8(21, 0, 0, 22, 24, 0);
            fn_800599C8(22, 0, 21, 23, 25, 0);
            fn_800599C8(23, 0, 22, 23, 26, 0);
            fn_800599C8(24, 21, 0, 25, 27, 0);
            fn_800599C8(25, 22, 24, 26, 28, 0);
            fn_800599C8(26, 23, 25, 0, 29, 0);
            fn_800599C8(27, 24, 0, 28, 30, 0);
            fn_800599C8(28, 25, 27, 29, 0, 0);
            fn_800599C8(29, 26, 28, 0, 99, 0);
            fn_800599C8(30, 27, 0, 99, 0, 0);
            fn_800599C8(99, 29, 30, 0, 0, 0);
            lbl_8063EFA8->_68C = lbl_8063EFA8->_688;
            break;
        case 3:
            button = fn_80059A6C(9, static_cast<u8>(lbl_8063EFA8->_688), 0, 1);
            if (button != 0) {
                if (button & 0x80000000) {
                    u16 id = button;
                    if (id == 99 || id == 0xFFFF) {
                        fn_8013CAF4(1, 8, 1, 0);
                        fn_8013CAF4(2, 8, 22, 0);
                        fn_8013CCC8(1, 4);
                        if (id == 99) {
                            fn_8005A4CC(2);
                        }
                        lbl_8063EFA8->_68C = 0;
                    } else {
                        lbl_8063EFA8->_688 = fn_8013B2EC(id, 0);
                        if (lbl_8063EFA8->_658[fn_8013B2EC(id, 4)] != 0) {
                            fn_80253DB0(lbl_8063EFA8->_038[1], 2, 0);
                            fn_80253DB0(lbl_8063EFA8->_038[2], static_cast<u16>(button - 10), 0);
                            fn_8013CCC8(2, 6);
                            fn_8005A4CC(1);
                        } else {
                            fn_8000B170(0x222, 0, 1.0f);
                        }
                    }
                } else if (button == 99) {
                    fn_80253DB0(lbl_8063EFA8->_038[1], 0, 0);
                    fn_80253DB0(lbl_8063EFA8->_038[2], 22, 0);
                    lbl_8063EFA8->_68C = 0;
                } else {
                    fn_80253DB0(lbl_8063EFA8->_038[1], 2, 0);
                    fn_80253DB0(lbl_8063EFA8->_038[2], static_cast<u16>(button - 21), 0);
                    lbl_8063EFA8->_68C = button;
                }
            }
            break;
        case 4:
            fn_8013CBCC(1);
            fn_8013CBCC(4);
            fn_8013CBCC(2);
            fn_8013CBCC(6);
            fn_8013CBCC(5);
            fn_8013CBCC(3);
            fn_80056274();
            fn_8013CCC8(1, 5);
            break;
        case 5:
            if (fn_800562F8()) {
                fn_80057FB4(2);
                lbl_8063EFA8->_684 = 0xC000;
                lbl_8063EFA8->_690 = 48;
            }
            break;
        case 6:
            fn_8013CBCC(2);
            fn_8013CCC8(2, 8);
            lbl_8063EFA8->_6B0 = -1;
            lbl_8063EFA8->_6CB = 1;
            lbl_8063EFA8->_6C4 = -1;
            break;
        case 7:
            lbl_8063EFA8->_6B0 = -1;
            lbl_8063EFA8->_6CA = 0;
            fn_8013CB5C(6);
            fn_8013CB5C(4);
            lbl_8063EFA8->_690 = 8;
            break;
        case 8:
            lbl_8063EFA8->_6B4 = 50;
            if (lbl_8063EFA8->_000 == 0) {
                lbl_8063EFA8->_6AC = lbl_8063EFA8->_688;
            } else {
                lbl_8063EFA8->_6AC = -4;
            }
            lbl_8063EFA8->_6BC = -1;
            lbl_8063EFA8->_69C = fn_80162A90(8);
            lbl_8063EFA8->_690 = 9;
            break;
        case 9:
            fn_8013CDD4(lbl_8063EFA8->_688);
            if (lbl_8063EFA8->_6C4 == -1) {
                lbl_8063EFA8->_6CC = 1;
            } else {
                lbl_8063EFA8->_6B0 = lbl_8063EFA8->_6C4 - 3;
                if (lbl_8063EFA8->_6B0 < -1 || lbl_8063EFA8->_654 <= 5) {
                    lbl_8063EFA8->_6B0 = -1;
                    lbl_8063EFA8->_6CC = lbl_8063EFA8->_6C4 + 50;
                } else if (lbl_8063EFA8->_6C4 == lbl_8063EFA8->_654 - 1) {
                    lbl_8063EFA8->_6B0 = lbl_8063EFA8->_654 - 6;
                    lbl_8063EFA8->_6CC = 54;
                } else if (lbl_8063EFA8->_6C4 == lbl_8063EFA8->_654 - 2) {
                    lbl_8063EFA8->_6B0 = lbl_8063EFA8->_654 - 6;
                    lbl_8063EFA8->_6CC = 53;
                } else {
                    lbl_8063EFA8->_6CC = 52;
                }
            }
            lbl_8063EFA8->_6CA = lbl_8063EFA8->_6B0 != -1;
            lbl_8063EFA8->_6CB = lbl_8063EFA8->_6B0 + 6 < lbl_8063EFA8->_654;
            fn_8013CB5C(5);
            fn_8013CB5C(3);
            fn_8013CCC8(5, 10);
            break;
        case 10:
            if (lbl_8063EFA8->_000 == 0) {
                lbl_8063EFA8->_6A0 = 1;
            } else {
                lbl_8063EFA8->_6A0 = 2;
            }
            fn_800598F8(0, 0);
            fn_800599C8(50, 88, 0, 1, static_cast<u16>(lbl_8063EFA8->_654 == 1 ? 0 : 51), 0);
            fn_800599C8(51, 50, 0, 1, static_cast<u16>(lbl_8063EFA8->_654 == 2 ? 0 : 52), 0);
            fn_800599C8(52, 51, 0, 1, static_cast<u16>(lbl_8063EFA8->_654 == 3 ? 0 : 53), 0);
            fn_800599C8(53, 52, 0, 2, static_cast<u16>(lbl_8063EFA8->_654 == 4 ? 0 : 54), 0);
            fn_800599C8(54, 53, 0, 2, 89, 0);
            fn_800599C8(1, 0, 50, 0, 2, 0);
            fn_800599C8(2, 1, 53, 0, 99, 0);
            fn_800599C8(99, 2, 0, 0, 0, 0);
            fn_800599C8(88, 0, 0, 0, 0, 0);
            fn_800599C8(89, 0, 0, 0, 0, 0);
            lbl_8063EFA8->_690 = 11;
            break;
        case 11:
            button = fn_80059A6C(0xF, static_cast<u8>(lbl_8063EFA8->_6CC), 0, 1);
            if (button != 0) {
                if (button & 0x80000000) {
                    u16 id = button;
                    switch (id) {
                        case 99:
                            fn_8005A4CC(2);
                            // fallthrough
                        case 0xFFFF:
                            fn_8013CAF4(1, 8, 1, 0);
                            fn_8013CAF4(3, 8, 4, 0);
                            fn_8013CAF4(5, 8, 12, 0);
                            fn_8013CCC8(1, 15);
                            break;
                        case 1:
                            if (lbl_8063EFA8->_6B0 != -1) {
                                if (lbl_8063EFA8->_6B0 == 0) {
                                    lbl_8063EFA8->_6CA = 0;
                                } else {
                                    lbl_8063EFA8->_6CA = 1;
                                }
                                lbl_8063EFA8->_6CB = 1;
                                fn_8013CAF4(3, 8, 2, 0);
                                fn_8013CAF4(5, 8, 0, 2);
                                lbl_8063EFA8->_6BC = 14;
                                fn_8013CCC8(5, 14);
                                fn_8000B170(0x223, 0, 1.0f);
                            } else {
                                lbl_8063EFA8->_6CA = 0;
                                fn_8000B170(0x222, 0, 1.0f);
                            }
                            break;
                        case 2:
                            if (lbl_8063EFA8->_6B0 + 6 < lbl_8063EFA8->_654) {
                                if (lbl_8063EFA8->_6B0 + 7 == lbl_8063EFA8->_654) {
                                    lbl_8063EFA8->_6CB = 0;
                                } else {
                                    lbl_8063EFA8->_6CB = 1;
                                }
                                lbl_8063EFA8->_6CA = 1;
                                fn_8013CAF4(3, 8, 3, 0);
                                fn_8013CAF4(5, 8, 1, 2);
                                lbl_8063EFA8->_6B8 = 1;
                                lbl_8063EFA8->_6BC = 13;
                                fn_8013CCC8(5, 13);
                                fn_8000B170(0x223, 0, 1.0f);
                            } else {
                                lbl_8063EFA8->_6CB = 0;
                                fn_8000B170(0x222, 0, 1.0f);
                            }
                            break;
                        case 50:
                        case 51:
                        case 52:
                        case 53:
                        case 54:
                            lbl_8063EFA8->_6C4 = id + lbl_8063EFA8->_6B0 - 49;
                            fn_8013CAF4(5, 8, id - 43, 0);
                            fn_8013CCC8(5, 12);
                            fn_8005A4CC(1);
                            break;
                    }
                } else {
                    lbl_8063EFA8->_6C8 = 0;
                    if (button == 99) {
                        fn_8013CAF4(1, 8, 0, 0);
                        fn_8013CAF4(3, 8, 4, 0);
                        fn_8013CAF4(5, 8, 12, 0);
                    } else if (button == 1 || button == 2) {
                        fn_8013CAF4(1, 8, 2, 0);
                        fn_8013CAF4(3, 8, static_cast<u16>(button) - 1, 0);
                        fn_8013CAF4(5, 8, 12, 0);
                        fn_800599C8(1, 0, lbl_8063EFA8->_6B4, 0, 2, 0);
                        fn_800599C8(2, 1, lbl_8063EFA8->_6B4, 0, 99, 0);
                        fn_800599C8(99, 2, lbl_8063EFA8->_6B4, 0, 0, 0);
                    } else if (button == 88) {
                        if (lbl_8063EFA8->_6B0 != -1) {
                            if (lbl_8063EFA8->_6B0 == 0) {
                                lbl_8063EFA8->_6CA = 0;
                            } else {
                                lbl_8063EFA8->_6CA = 1;
                            }
                            lbl_8063EFA8->_6CB = 1;
                            fn_8013CAF4(5, 8, 0, 2);
                            lbl_8063EFA8->_6BC = 14;
                            fn_8013CCC8(5, 14);
                            lbl_8063EFA8->_6B6 = 50;
                            lbl_8063EFA8->_6C8 = lbl_8063EFA8->_054[lbl_8063EFA8->_6B0]._8;
                        } else {
                            lbl_8063EFA8->_6CA = 0;
                            fn_8013CAF4(5, 8, 2, 0);
                            lbl_8063EFA8->_6C8 = lbl_8063EFA8->_054[0]._8;
                            fn_8000B5D0(0);
                            fn_8000B170(0x222, 0, 1.0f);
                        }
                        fn_8005A438(50);
                    } else if (button == 89) {
                        if (lbl_8063EFA8->_6B0 + 6 < lbl_8063EFA8->_654) {
                            if (lbl_8063EFA8->_6B0 + 7 == lbl_8063EFA8->_654) {
                                lbl_8063EFA8->_6CB = 0;
                            } else {
                                lbl_8063EFA8->_6CB = 1;
                            }
                            lbl_8063EFA8->_6CA = 1;
                            fn_8013CAF4(5, 8, 1, 2);
                            lbl_8063EFA8->_6B8 = 1;
                            lbl_8063EFA8->_6BC = 13;
                            fn_8013CCC8(5, 13);
                            lbl_8063EFA8->_6B6 = 54;
                            s32 line = lbl_8063EFA8->_6B0 + 6;
                            lbl_8063EFA8->_6C8 = lbl_8063EFA8->_054[line]._8;
                        } else {
                            lbl_8063EFA8->_6CB = 0;
                            fn_8013CAF4(5, 8, 6, 0);
                            s32 line = lbl_8063EFA8->_654 - 1;
                            lbl_8063EFA8->_6C8 = lbl_8063EFA8->_054[line]._8;
                            fn_8000B5D0(0);
                            fn_8000B170(0x222, 0, 1.0f);
                        }
                        fn_8005A438(54);
                    } else {
                        fn_8013CAF4(1, 8, 2, 0);
                        fn_8013CAF4(3, 8, 4, 0);
                        lbl_8063EFA8->_6B4 = button;
                        fn_8013CAF4(5, 8, static_cast<u16>(button - 48), 0);
                        s32 line = button + lbl_8063EFA8->_6B0 - 49;
                        lbl_8063EFA8->_6C8 = lbl_8063EFA8->_054[line]._8;
                    }
                }
            }
            break;
        case 12:
            fn_8013CBCC(5);
            fn_8013CCC8(5, 16);
            break;
        case 14:
            if (lbl_8063EFA8->_6B6 != 0) {
                fn_8013CAF4(5, 8, 2, 0);
            } else {
                fn_8013CAF4(5, 8, 12, 0);
            }
            lbl_8063EFA8->_6B8 = -1;
            lbl_8063EFA8->_6B6 = 0;
            lbl_8063EFA8->_690 = 11;
            break;
        case 13:
            if (lbl_8063EFA8->_6B6 != 0) {
                fn_8013CAF4(5, 8, 6, 0);
            } else {
                fn_8013CAF4(5, 8, 12, 0);
            }
            lbl_8063EFA8->_6B6 = 0;
            lbl_8063EFA8->_690 = 11;
            break;
        case 15:
            if (lbl_8063EFA8->_000 == 0) {
                fn_8013CBCC(5);
                fn_8013CBCC(3);
                fn_8013CCC8(5, 1);
            } else {
                lbl_8063EFA8->_690 = 4;
            }
            break;
        case 16: lbl_8063EFA8->_690 = 17; break;
        case 17:
            if (lbl_8063EFA8->_000 == 0) {
                lbl_8063EFA8->_6AC = -2;
            } else {
                lbl_8063EFA8->_6AC = -3;
            }
            fn_800598F8(0, 0);
            fn_8013D004(lbl_8063EFA8->_054[lbl_8063EFA8->_6C4]._7 == 1);
            lbl_8063EFA8->_6CA = lbl_8063EFA8->_6C4 != 0;
            lbl_8063EFA8->_6CB = lbl_8063EFA8->_6C4 + 1 != lbl_8063EFA8->_654;
            lbl_8063EFA8->_6D0 = lbl_8063EFA8->_054[lbl_8063EFA8->_6C4]._7 == 1 ? 10 : 1;
            fn_8013CB5C(7);
            fn_8013CCC8(7, 18);
            break;
        case 18:
            button = fn_80059A6C(0xD, static_cast<u8>(lbl_8063EFA8->_6D0), 0, 1);
            if (button != 0) {
                if (button & 0x80000000) {
                    switch (static_cast<u16>(button)) {
                        case 99:
                            fn_8005A4CC(2);
                            // fallthrough
                        case 0xFFFF:
                            fn_8013CAF4(1, 8, 1, 0);
                            fn_8013CCC8(1, 20);
                            break;
                        case 1:
                            if (lbl_8063EFA8->_6C4 != 0) {
                                lbl_8063EFA8->_6C4 = fn_8013CF60(-1);
                                lbl_8063EFA8->_6CA = fn_8013CF60(-1) != lbl_8063EFA8->_6C4;
                                lbl_8063EFA8->_6CB = 1;
                                lbl_8063EFA8->_6C8 = lbl_8063EFA8->_054[lbl_8063EFA8->_6C4]._8;
                                fn_8013CAF4(3, 8, 2, 0);
                                fn_8013D004(lbl_8063EFA8->_054[lbl_8063EFA8->_6C4]._7 == 1);
                                fn_8000B170(0x223, 0, 1.0f);
                            } else {
                                lbl_8063EFA8->_6CA = 0;
                                fn_8000B170(0x222, 0, 1.0f);
                            }
                            break;
                        case 2:
                            if (lbl_8063EFA8->_6C4 + 1 != lbl_8063EFA8->_654) {
                                lbl_8063EFA8->_6C4 = fn_8013CF60(1);
                                lbl_8063EFA8->_6CB = fn_8013CF60(1) != lbl_8063EFA8->_6C4;
                                lbl_8063EFA8->_6CA = 1;
                                lbl_8063EFA8->_6C8 = lbl_8063EFA8->_054[lbl_8063EFA8->_6C4]._8;
                                fn_8013CAF4(3, 8, 3, 0);
                                fn_8013D004(lbl_8063EFA8->_054[lbl_8063EFA8->_6C4]._7 == 1);
                                fn_8000B170(0x223, 0, 1.0f);
                            } else {
                                lbl_8063EFA8->_6CB = 0;
                                fn_8000B170(0x222, 0, 1.0f);
                            }
                            break;
                        case 10:
                            if (fn_8013CF84(lbl_8063EFA8->_688, lbl_8063EFA8->_6C4)) {
                                fn_8013CAF4(7, 8, 1, 0);
                                fn_8000B170(0x25D, 0, 1.0f);
                                if (lbl_8063EFA8->_000 == 0) {
                                    fn_8013CCC8(7, 19);
                                    fn_800E9330(lbl_8063EFA8->_688, lbl_8063EFA8->_054[lbl_8063EFA8->_6C4]._A);
                                } else {
                                    fn_8013CCC8(7, 19);
                                }
                            } else {
                                fn_8000B170(0x222, 0, 1.0f);
                            }
                            break;
                    }
                } else {
                    lbl_8063EFA8->_6D0 = button;
                    if (button == 99) {
                        fn_8013CAF4(1, 8, 0, 0);
                        fn_8013CAF4(3, 8, 4, 0);
                        fn_8013CAF4(7, 8, 2, 0);
                    } else if (button == 1 || button == 2) {
                        fn_8013CAF4(1, 8, 2, 0);
                        fn_8013CAF4(3, 8, static_cast<u16>(button) - 1, 0);
                        fn_8013CAF4(7, 8, 2, 0);
                    } else {
                        fn_8013CAF4(1, 8, 2, 0);
                        fn_8013CAF4(3, 8, 4, 0);
                        fn_8013CAF4(7, 8, 0, 0);
                    }
                }
            }
            break;
        case 19:
            fn_8015C308(14, fn_802502F4(lbl_8063EFA8->_054[lbl_8063EFA8->_6C4]._4));
            lbl_8063EFA8->_6DC = 6;
            lbl_8063EFA8->_6D8 = 0x51F4;
            if (lbl_8063EFA8->_000 == 0) {
                fn_8013CCFC(static_cast<s32>(0.5f + 120.0f * lbl_8063D988), 20);
            } else {
                fn_8013CCFC(static_cast<s32>(0.5f + 120.0f * lbl_8063D988), 21);
            }
            break;
        case 20:
            lbl_8063EFA8->_6DC = 1;
            lbl_8063EFA8->_6D8 = 0;
            fn_8013CAF4(3, 8, 4, 0);
            fn_8013CAF4(7, 8, 2, 0);
            fn_8013CBCC(7);
            fn_8013CCC8(7, 8);
            break;
        case 21:
            lbl_8063EFA8->_6DC = 1;
            lbl_8063EFA8->_6D8 = 0;
            fn_8013CBCC(1);
            fn_8013CBCC(4);
            fn_8013CBCC(3);
            fn_8013CBCC(6);
            fn_8013CBCC(5);
            fn_8013CBCC(7);
            fn_8013CCC8(7, 22);
            break;
        case 22:
            lbl_8063EFA8->_6AC = -5;
            lbl_8063EFA8->_6D4 = 0;
            fn_800598F8(0, 0);
            fn_800599C8(1, 0, 0, 0, 0, 0);
            fn_8000B170(0x25F, 0, 1.0f);
            fn_8013CB5C(8);
            fn_8013CCC8(8, 23);
            break;
        case 23:
            fn_8013CAF4(8, 8, 0, 0);
            lbl_8063EFA8->_690 = 24;
            break;
        case 24:
            button = fn_80059A6C(4, 1, 0, 1);
            if (button != 0) {
                if (button & 0x80000000) {
                    switch (static_cast<u16>(button)) {
                        case 1:
                            fn_8013CAF4(8, 8, 1, 0);
                            if (++lbl_8063EFA8->_6D4 == 6) {
                                fn_8013CCC8(8, 25);
                            } else {
                                fn_8013CCC8(8, 23);
                                fn_8000B170(0x25F, 0, 1.0f);
                            }
                            break;
                    }
                }
            }
            break;
        case 25:
            fn_8013CBCC(8);
            if (fn_8015E610()) {
                fn_8013CCC8(8, 26);
            } else {
                fn_8013CCFC(static_cast<s32>(0.5f + 30.0f * lbl_8063D988), 36);
            }
            break;
        case 26:
            fn_800598F8(0, 0);
            fn_800599C8(1, 0, 0, 2, 0, 0);
            fn_800599C8(2, 0, 1, 0, 0, 0);
            fn_8013CB5C(9);
            fn_8013CCC8(9, 27);
            break;
        case 27:
            button = fn_80059A6C(8, 1, 0, 1);
            if (button != 0) {
                if (button & 0x80000000) {
                    if (static_cast<u16>(button) == 1) {
                        fn_800097F0();
                        fn_80007500();
                        fn_8013CAF4(9, 8, 2, 0);
                        fn_8013CCC8(9, 28);
                        fn_8005A4CC(1);
                    } else {
                        fn_8013CAF4(9, 8, 3, 0);
                        fn_8013CCC8(9, 29);
                        fn_8005A4CC(1);
                    }
                } else if (button == 1) {
                    fn_8013CAF4(9, 8, 0, 0);
                } else {
                    fn_8013CAF4(9, 8, 1, 0);
                }
            }
            break;
        case 28:
            fn_8013CBCC(9);
            fn_8015E634(3, 1);
            fn_8013CCC8(9, 30);
            break;
        case 29:
            fn_8013CBCC(9);
            fn_8013CCC8(9, 33);
            break;
        case 30:
            if (fn_8015E784()) {
                lbl_8063EFA8->_690 = 31;
                fn_800097D8();
                fn_800074E8();
            }
            break;
        case 31:
            fn_8013B2D8(1, fn_8015F660());
            fn_8013CCFC(static_cast<s32>(0.5f + 120.0f * lbl_8063D988), 36);
            break;
        case 33: fn_8013CCFC(1, 34); break;
        case 34:
            lbl_8063EFA8->_6DC = 2;
            lbl_8063EFA8->_6D8 = 0x5176;
            fn_80162940(8, lbl_8063EFA8->_698, TRUE);
            lbl_8063EFA8->_6E4 = TRUE;
            fn_8013CCFC(static_cast<s32>(0.5f + 120.0f * lbl_8063D988), 35);
            break;
        case 35:
            lbl_8063EFA8->_6DC = 2;
            lbl_8063EFA8->_6D8 = 0;
            fn_80056274();
            fn_8013CCFC(static_cast<s32>(0.5f + 30.0f * lbl_8063D988), 5);
            break;
        case 36:
            fn_800598F8(0, 0);
            fn_800599C8(1, 0, 0, 0, 0, 0);
            lbl_8063EFA8->_6DC = 1;
            lbl_8063EFA8->_6D8 = 0;
            fn_8013CB5C(10);
            fn_8013CCC8(10, 37);
            break;
        case 37:
            fn_8013CAF4(10, 8, 0, 0);
            lbl_8063EFA8->_690 = 38;
            break;
        case 38:
            button = fn_80059A6C(0, 1, 0, 1);
            if (button != 0) {
                if (button & 0x80000000) {
                    fn_8013CAF4(10, 8, 1, 0);
                    fn_8013CCC8(10, 39);
                    fn_80007500();
                }
            }
            break;
        case 39:
            fn_8013CBCC(10);
            fn_8013CCC8(10, 40);
            lbl_8063EFA8->_6E8 = static_cast<s32>(0.5f + 10800.0f * lbl_8063D988);
            break;
        case 40:
            fn_8013CB5C(11);
            fn_8013CAF4(12, 8, 0, 0);
            fn_800598F8(0, 0);
            fn_800599C8(1, 0, 0, 0, 0, 0);
            fn_8013CCC8(11, 41);
            // 55, but lbl_80482C10 has GIFT_FILE_COUNT entries.
            fn_8013B094(lbl_80482C10[lbl_8063EFA8->_054[lbl_8063EFA8->_6C4]._A % 55],
                        (PACKET_COUNT - 1) * PACKET_DATA_SIZE);
            fn_80162C64(lbl_8048381C, SEQUENCE_LENGTH);
            fn_8013EE8C(0);
            lbl_8063EFA8->_6EC = static_cast<s32>(0.5f + 60.0f * lbl_8063D988);
            break;
        case 41:
            fn_8013CAF4(11, 8, 0, 0);
            lbl_8063EFA8->_690 = 42;
            break;
        case 42:
            fn_8013EE8C(1);
            if (!fn_8013EE8C(1)) {
                lbl_8063EFA8->_6DC = 4;
                lbl_8063EFA8->_6D8 = 0x5231;
                fn_80253DF0(lbl_8063EFA8->_038[12], 8, 0);
                fn_8013CCFC(static_cast<s32>(0.5f + 300.0f * lbl_8063D988), 45);
            } else {
                if (--lbl_8063EFA8->_6E8 == 0) {
                    lbl_8063EFA8->_690 = 43;
                }
                if (lbl_8063EFA8->_6EC == 0) {
                    button = fn_80059A6C(0, 1, 0, 1);
                    if (button != 0) {
                        if (button & 0x80000000) {
                            fn_8013CAF4(11, 8, 1, 0);
                            fn_8013CCC8(11, 43);
                        }
                    }
                } else {
                    lbl_8063EFA8->_6EC--;
                }
            }
            break;
        case 43:
            lbl_8063EFA8->_6E8 = 0;
            fn_80162FD4();
            fn_800097D8();
            fn_80253DF0(lbl_8063EFA8->_038[12], 8, 0);
            fn_8013CAF4(11, 8, 0, 0);
            fn_800074E8();
            lbl_8063EFA8->_690 = 44;
            break;
        case 44:
            button = fn_80059A6C(0, 1, 0, 1);
            if (button != 0) {
                if (button & 0x80000000) {
                    fn_8013CAF4(11, 8, 1, 0);
                    fn_8013CCC8(11, 45);
                }
            }
            break;
        case 45:
            fn_800074E8();
            lbl_8063EFA8->_6DC = 1;
            lbl_8063EFA8->_6D8 = 0;
            fn_8013CBCC(11);
            fn_8013CCC8(11, 35);
            break;
        case 46:
            if (fn_80253DD0(lbl_8063EFA8->_038[lbl_8063EFA8->_6A4]) == 3) {
                fn_8013CC50();
                lbl_8063EFA8->_690 = lbl_8063EFA8->_6A8;
            }
            break;
        case 47:
            if (lbl_8063EFA8->_6E4) {
                if (fn_80059A6C(0x10000000, 0, 0, 1) != 0) {
                    lbl_8063EFA8->_690 = lbl_8063EFA8->_6A8;
                    lbl_8063EFA8->_6E0 = 0;
                    lbl_8063EFA8->_6E4 = FALSE;
                }
            } else {
                if (fn_80059A6C(0x10000000, 0, 0, 1) != 0) {
                    lbl_8063EFA8->_6E0 = 1;
                }
                if (--lbl_8063EFA8->_6E0 == 0) {
                    lbl_8063EFA8->_690 = lbl_8063EFA8->_6A8;
                }
            }
            break;
        case 48: break;
    }
}

// TODO Name: second callback of _680, which shows the help message.
void fn_8013EE50() {
    fn_8005A44C();
    if (lbl_8063EFA8->_6D8 != 0) {
        fn_8015C4F4(static_cast<u8>(lbl_8063EFA8->_6DC), lbl_8063EFA8->_6D8);
    }
}

// TODO Name: sends the gift: 0 to start, 1 in each frame, 2 to stop. Returns FALSE when the session failed.
BOOL fn_8013EE8C(int arg0) {
    switch (arg0) {
        case 0:
            lbl_8063EFA8->_6F8 = 0;
            lbl_8063EFA8->_6F0 = 0;
            fn_800097D8();
            break;
        case 1:
            switch (lbl_8063EFA8->_6F0) {
                case 0:
                    fn_80162C70(50 - lbl_8063EFA8->_6F8);
                    fn_80163098();
                    fn_800097F0();
                    lbl_8063EFA8->_6F4 = 0;
                    lbl_8063EFA8->_6F8++;
                    lbl_8063EFA8->_6F0 = 1;
                    break;
                case 1: {
                    if (!GSrender::sInstance->_unkCondition1()) {
                        if (fn_801630CC() == TRUE || !fn_80162B70()) {
                            fn_80162FD4();
                            fn_800097D8();
                            return FALSE;
                        }
                    }
                    s32 limit = static_cast<s32>(0.5f + 3600.0f * lbl_8063D988);
                    if (++lbl_8063EFA8->_6F4 == limit) {
                        fn_80162FD4();
                        lbl_8063EFA8->_6F0 = 2;
                    }
                    break;
                }
                case 2:
                    if (!Unk8025DF80::fn_8025DFD0()->fn_8025E30C()->fn_80264614()) {
                        lbl_8063EFA8->_6F0 = 0;
                    }
                    break;
            }
            break;
        case 2:
            fn_80162FD4();
            fn_800097D8();
            break;
    }
    return TRUE;
}
