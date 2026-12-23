#include ".unsorted/8000748C.hpp"

#include ".unsorted/800097D8.hpp"
#include ".unsorted/8000ADC0.hpp"
#include ".unsorted/800559D4.hpp"
#include ".unsorted/80162B70.hpp"
#include ".unsorted/80226364.hpp"
#include "gs/GSrender.hpp"
#include "main.hpp"

#include <revolution/wpad.h>

#include "common.hpp"

/* 0x8063E918 */ static Unk8000748C *lbl_8063E918;

// Floors without the check, when _01 is set.
/* 0x803E22D8 */ static const s16 lbl_803E22D8[] = {0, 1, 2000, 3100, -1};

// TODO Called once by main; creates the object.
void fn_8000748C() {
    lbl_8063E918 = new Unk8000748C();
}

// TODO Called by main in each frame; checks the controllers.
void fn_800074C0() {
    if (lbl_8063E918) {
        lbl_8063E918->fn_8000764C();
    }
}

// TODO Sets _06 for the next check.
void fn_800074D4() {
    if (lbl_8063E918) {
        lbl_8063E918->fn_800077C0();
    }
}

// TODO Turns the check on.
void fn_800074E8() {
    if (lbl_8063E918) {
        lbl_8063E918->_00 = 1;
    }
}

// TODO Turns the check off, and continues the game.
void fn_80007500() {
    if (lbl_8063E918) {
        lbl_8063E918->_00 = 0;
        lbl_8063E918->fn_80007890(TRUE);
    }
}

// TODO Sets whether the check covers a controller.
void fn_80007524(s32 channel, BOOL inUse) {
    if (lbl_8063E918) {
        u16 mask = 1 << channel;
        if (inUse) {
            lbl_8063E918->_0C |= mask;
        } else {
            lbl_8063E918->_0C &= ~mask;
        }
    }
}

// TODO Sets whether some floors turn the check off.
void fn_80007564(u8 v) {
    if (lbl_8063E918) {
        lbl_8063E918->_01 = v;
    }
}

// TODO Sets which volumes are turned down, and returns the old value.
u32 fn_80007578(u32 v) {
    u32 old = 0;
    if (lbl_8063E918) {
        old = lbl_8063E918->_10;
        lbl_8063E918->_10 = v;
    }
    return old;
}

Unk8000748C::Unk8000748C() {
    _02 = 0;
    _04 = 0;
    _06 = 0;
    _00 = 1;
    _0C = 1;
    _01 = 1;
    _10 = 1;
    _14 = 1.f;
    _18 = 1.f;
    _1C = 1.f;
}

// TODO Whether the game may be stopped now. While fn_80162B70 returns 1, that takes a call of fn_800074D4 before each
// check.
BOOL Unk8000748C::fn_800075D0() {
    if (fn_8000981C() || (lbl_8063F640 && lbl_8063F640->_14) || lbl_8063E904 || (fn_80162B70() == 1 && !_06)) {
        return FALSE;
    }
    return TRUE;
}

// TODO Checks the controllers; stops the game after 4 failed checks, and continues it when all are back.
void Unk8000748C::fn_8000764C() {
    BOOL missing = FALSE;
    u16 connected = 0;
    for (s32 i = 0; i < WPAD_MAX_CONTROLLERS; i++) {
        if (_0C & (1 << i)) {
            u32 type;
            BOOL noController = WPADProbe(i, &type) == WPAD_ERR_NO_CONTROLLER;
            if (noController) {
                missing = TRUE;
            }
            if (!noController) {
                connected |= (1 << i);
            }
        }
    }

    BOOL enabled = TRUE;
    if (lbl_8063F640 && _01) {
        u32 floor = lbl_8063F640->fn_8022683C();
        for (const s16 *id = lbl_803E22D8; *id >= 0; id++) {
            if (floor == *id) {
                enabled = FALSE;
            }
        }
    }

    if (_00 && enabled && !fn_80009838() && fn_800075D0()) {
        if (missing) {
            _04++;
            if (_04 >= 4) {
                _04 = 4;
                fn_800077CC();
            }
        }
        if (connected == _0C) {
            fn_80007890(TRUE);
            _04 = 0;
        }
    } else {
        fn_80007890(FALSE);
        _04 = 0;
    }
    _06 = 0;
}

// TODO Sets _06 for the next check.
void Unk8000748C::fn_800077C0() {
    _06 = 1;
}

// TODO Stops the game, turns the volume down and shows a message.
void Unk8000748C::fn_800077CC() {
    if (!_02 && !GSrender::sInstance->_unkCondition1()) {
        fn_800564AC(0x5288);
        _14 = fn_8000B850();
        _18 = fn_8000B858();
        if (fn_80009854()) {
            if (_10 & (1 << 0)) {
                fn_8000B784(0.f);
            }
            if (_10 & (1 << 1)) {
                fn_8000B80C(0.f);
            }
            fn_8000705C();
            GSrender::sInstance->set_83(true);
        }
        _02 = 1;
    }
}

// TODO Undoes fn_800077CC. The game itself only continues when resume is set.
void Unk8000748C::fn_80007890(BOOL resume) {
    if (_02) {
        if (_10 & (1 << 0)) {
            fn_8000B784(_14);
        }
        if (_10 & (1 << 1)) {
            fn_8000B80C(_18);
        }
        if (resume) {
            GSrender::sInstance->set_83(false);
            fn_80007070();
        }
        fn_800564AC(0);
        _02 = 0;
    }
}
