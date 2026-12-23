#include ".unsorted/801682D0.hpp"

#include ".unsorted/80176EB4.hpp"
#include "decomp.h"

#include "common.hpp"

// The data goes to a DS (fn_80167D60 sends the party with Party_ToDS), which is little-endian.
static inline u16 swapBytes(u16 value) {
    return ((value & 0xFF) << 8) + ((value >> 8) & 0xFF);
}

// TODO Name: swaps the bytes of count characters; src and dst may be the same
void fn_801682D0(u16 *src, s32 count, u16 *dst) {
    for (s32 i = 0; i < count; i++) {
        dst[i] = swapBytes(src[i]);
    }
}

// TODO Name: converts a text with fn_80176EB4 and swaps its bytes
void fn_80168418(u16 *src, s32 count, u16 *dst) {
    fn_80176EB4(dst, src, count);
    fn_801682D0(dst, count, dst);
}

// TODO Name: length of a text, without the final 0
s32 fn_80168470(u16 *text) {
    u16 *end = text;
    while (*end != 0) {
        end++;
    }
    return end - text;
}

// TODO Name: fn_80168418 for a text of at most size bytes, the final 0 included; returns the size of the result
s32 fn_8016849C(u16 *src, u16 *dst, s32 size) {
    s32 textSize = (fn_80168470(src) + 1) * sizeof(u16);
    if (textSize > size) {
        textSize = size;
    }
    s32 count = textSize / sizeof(u16);
    fn_80168418(src, count, dst);
    return count * sizeof(u16);
}

// TODO Name: converts the texts about a Pokemon
void fn_8016850C(Unk8016850C *src, Unk8016850C *dst) {
    fn_80168418(src->_000, ARRAY_LENGTH(src->_000), dst->_000);
    for (s32 i = 0; i < 4; i++) {
        fn_80168418(src->_040[i], ARRAY_LENGTH(src->_040[i]), dst->_040[i]);
    }
}

// TODO Name: converts the data that fn_80167C94 sends as "pseudo:fight/init_pokedata.lz"
void fn_80168584(Unk80177458 *src, Unk8016850C *dst) {
    for (s32 i = 0; i < MAX_PARTY_SIZE; i++) {
        fn_8016850C(&src->_0004[i], &dst[i]);
    }
}

// TODO Name: converts a move of fn_801686CC
void fn_801685E4(Unk801685E4 *src, Unk801685E4 *dst) {
    fn_80168418(src->_00, ARRAY_LENGTH(src->_00), dst->_00);
    dst->curPP = src->curPP;
    dst->maxPP = src->maxPP;
    dst->_22 = src->_22;
    dst->_23 = src->_23;
    dst->_24 = src->_24;
    dst->_25 = src->_25;
}

// TODO Name: converts a battler of fn_801686CC
void fn_80168654(Unk80168654 *src, Unk80168654 *dst) {
    dst->species = swapBytes(src->species);
    fn_80168418(src->nickname, ARRAY_LENGTH(src->nickname), dst->nickname);
    dst->gender = src->gender;
    dst->_1B = src->_1B;
    dst->_1C = src->_1C;
    dst->form = src->form;
}

// TODO Name: converts the data that fn_80167E20 sends as "pseudo:fight/turn_pokedata.lz"
void fn_801686CC(Unk80177580 *src, Unk801686CC *dst) {
    for (s32 i = 0; i < MAX_PARTY_SIZE; i++) {
        for (s32 j = 0; j < 4; j++) {
            fn_801685E4(&src->_004._000[i][j], &dst->_000[i][j]);
        }
    }
    for (s32 i = 0; i < 4; i++) {
        fn_80168654(&src->_004._390[i], &dst->_390[i]);
    }
}
