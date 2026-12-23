#include ".unsorted/800447E4.hpp"

#include ".unsorted/80158E50.hpp"
#include ".unsorted/80249D38.hpp"
#include "decomp.h"
#include "main.hpp"

#include <string.h>

#include "common.hpp"

extern "C" {
// TODO Defined by a gs unit that has no header for it yet.
void fn_8023EB58(void *arg0, void (*arg1)(), void (*arg2)(), s32 arg3, s32 arg4);
}
extern void *lbl_8063F778;

/* 0x8063EAA8 */ static Unk8063EAA8 *lbl_8063EAA8;

static void fn_80044850();
static void fn_80044884();

// TODO Name: creates the manager and registers its callbacks
void fn_800447E4() {
    if (lbl_8063EAA8 != NULL) {
        delete lbl_8063EAA8;
    }
    lbl_8063EAA8 = new Unk8063EAA8;
    fn_8023EB58(lbl_8063F778, fn_80044850, fn_80044884, 3, 0xc);
}

// TODO Name: getter of the manager
Unk8063EAA8 *fn_80044848() {
    return lbl_8063EAA8;
}

// TODO Name: per-frame update callback
static void fn_80044850() {
    if (lbl_8063EAA8 != NULL) {
        lbl_8063EAA8->fn_80044908(fn_8000739C());
    }
}

// TODO Name: draw callback
static void fn_80044884() {
    if (lbl_8063EAA8 != NULL) {
        lbl_8063EAA8->fn_80044990();
    }
}

Unk8063EAA8::Unk8063EAA8() {}

// TODO Name: per-frame update
void Unk8063EAA8::fn_80044908(f32 deltaTime) {
    for (Unk80044A04 *message = _780; message != _780 + ARRAY_LENGTH(_780); message++) {
        message->fn_80044AA8(deltaTime);
    }
    for (Unk80044B64 *text = _000; text != _000 + ARRAY_LENGTH(_000); text++) {
        text->fn_80044D94(deltaTime);
    }
}

// TODO Name: draws the messages and the texts
void Unk8063EAA8::fn_80044990() {
    for (Unk80044A04 *message = _780; message != _780 + ARRAY_LENGTH(_780); message++) {
        message->fn_80044AAC();
    }
    for (Unk80044B64 *text = _000; text != _000 + ARRAY_LENGTH(_000); text++) {
        text->fn_80044DF4();
    }
}

Unk80044A04::Unk80044A04() {
    _00 = false;
    _14 = 0;
    _16 = 0;
    _18 = 0;
    _10 = 0xFFFFFFFF;
    _08 = 0.f;
    _0c = 0.f;
    _04 = 0;
    _01 = false;
}

// TODO Name: sets the message
void Unk80044A04::fn_80044A8C(u32 message, bool arg1) {
    _04 = message;
    _01 = arg1;
}

// TODO Name: does nothing
void Unk80044A04::fn_80044A98() {}

// TODO Name: sets a value that messages can show
void Unk80044A04::fn_80044A9C(s32 id, const void *value) {
    fn_8015C308(id, value);
}

// TODO Name: per-frame update, does nothing
void Unk80044A04::fn_80044AA8(f32) {}

// TODO Name: draws the message
void Unk80044A04::fn_80044AAC() {
    if (_00 && _04 != 0) {
        if (_01) {
            fn_8025009C(_04, (s32)_08, (s32)_0c, _14, _16, _10, 0, 1);
        } else {
            fn_80250134(_04, (s32)_08, (s32)_0c, _14, _16, _10);
        }
    }
}

Unk80044B64::Unk80044B64() {
    _00 = false;
    _01 = 0;
    _04 = 0;
    _08 = 0.f;
    _0c = 0.f;
    _10 = GScolor<u8>(0xAF, 0xAF, 0xAF, 0xFF);
    _14 = GScolor<u8>(0, 0, 0xAF, 0xFF);
    _18 = GScolor<u8>(0, 0, 0, 0xFF);
    _1c = 100;
    _20 = 0;
    _90[0] = 0;
}

// TODO Name: sets the message and copies its text, cut to the size of _90
void Unk80044B64::fn_80044C20(u32 message) {
    u16 text[0x100];
    _04 = message;
    s16 length = fn_802503D8(message, text);
    if (length >= (s32)ARRAY_LENGTH(_90)) {
        length = ARRAY_LENGTH(_90) - 1;
    }
    _90[length] = 0;
    memcpy(_90, text, length * sizeof(_90[0]));
}

// TODO Name: sets a value that messages can show
void Unk80044B64::fn_80044C8C(s32 id, s32 value) {
    fn_8015C308(id, reinterpret_cast<const void *>(value));
}

// TODO Name: sets bit 2 of the flags to arg0 and clears bit 5
void Unk80044B64::fn_80044C98(s32 arg0) {
    if (arg0 == 0) {
        _20 &= ~(1 << 5);
        _20 &= ~(1 << 2);
    } else if (arg0 == 1) {
        _20 &= ~(1 << 5);
        _20 |= 1 << 2;
    }
}

// TODO Name: width of the text
s32 Unk80044B64::fn_80044CD0() {
    return fn_80250560(_90, (u8)_1c);
}

// TODO Name: moves the text to a position in duration
void Unk80044B64::fn_80044D14(f32 x, f32 y, f32 duration, u32 easing) {
    _24[0].fn_8005033C(_08, x, &_08, easing, duration);
    _24[1].fn_8005033C(_0c, y, &_0c, easing, duration);
}

// TODO Name: per-frame update
void Unk80044B64::fn_80044D94(f32 deltaTime) {
    _24[0].fn_80050394(deltaTime);
    _24[1].fn_80050394(deltaTime);
}

// The text that fn_80044DF4 draws, and a second one that nothing uses.
/* 0x8040A430 */ static u16 lbl_8040A430[] = {'0', '1', '2', '3', '4', '5', '6', 0, '0', 0xFF12, 0, 0};

// TODO Name: draws lbl_8040A430, not the text of the message, with the colors of the text
void Unk80044B64::fn_80044DF4() {
    if (_00) {
        fn_802505F0(0, _14);
        fn_802505F0(1, _18);
        fn_80250654(_01);
        fn_80250420(lbl_8040A430, (s16)_08, (s16)_0c, _10, (u8)_1c, _20);
    }
}
