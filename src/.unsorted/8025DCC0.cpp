#include ".unsorted/8025DCC0.hpp"

#include <revolution/os.h>

#include "common.hpp"

// TODO Name; one's complement checksum of the 16-bit words
u32 fn_8025DCC0(const u16 *data, s32 size) {
    u16 sum = 0;
    for (s32 i = 0; i < size; i += 2) {
        u16 previous = sum;
        sum += *data++;
        if (previous > sum) {
            sum++;
        }
    }
    return (u16)~sum;
}

// TODO Name; seeds the generator that fn_8025DD14 advances
void Unk8025DD34::fn_8025DD0C(u32 seed) {
    _0 = seed;
}

// TODO Name; next word of the key stream
u32 Unk8025DD34::fn_8025DD14() {
    _0 = _0 * 1103515245 + 12345;
    return (u16)_0;
}

// TODO Name; the packet code always passes 0xDE52
void Unk8025DD34::fn_8025DD34(u16 key) {
    _A = key;
}

// TODO Name; the packet code passes the low half of OSGetTick
void Unk8025DD34::fn_8025DD3C(u16 seed) {
    _8 = seed;
}

// TODO Name; encrypts a packet and returns the encrypted size, or 0 when dst is too small
u16 Unk8025DD34::fn_8025DD44(const u16 *src, u16 size, u16 *dst, u16 dstSize) {
    u32 checksum = fn_8025DCC0(src, size);
    if (dstSize < (size + 1) / 2 * 2 + 4) {
        return 0;
    }

    fn_8025DD0C(_8);
    _8 ^= _A;
    *dst++ = _8;
    u16 encryptedSize = 2;
    while (size != 0) {
        u32 word = *src;
        src++;
        word ^= fn_8025DD14();
        word ^= _8;
        *dst++ = word;
        _8 = word;
        encryptedSize += 2;
        size -= 2;
    }
    checksum ^= fn_8025DD14();
    checksum ^= _8;
    *dst = checksum;
    return encryptedSize + 2;
}

// TODO Name; decrypts a packet and returns the decrypted size, or 0 when the checksum is wrong
u16 Unk8025DD34::fn_8025DE44(const u16 *src, u16 *dst, s32 size) {
    s32 left;
    u16 *start = dst;
    if (size < 4) {
        return 0;
    }

    _8 = *src++ ^ _A;
    fn_8025DD0C(_8);
    _8 ^= _A;
    left = size - 4;
    while (left > 0) {
        u16 encrypted = *src++;
        u16 word = encrypted ^ _8;
        _8 = encrypted;
        word ^= fn_8025DD14();
        *dst++ = word;
        left -= 2;
    }
    u16 checksum = *src ^ _8;
    checksum ^= fn_8025DD14();
    s32 decryptedSize = size - 4;
    if (checksum != (u16)fn_8025DCC0(start, decryptedSize)) {
        OSReport("checksum error %04x != %04x\n", (u16)fn_8025DCC0(start, decryptedSize), checksum);
        return 0;
    }
    return decryptedSize;
}
