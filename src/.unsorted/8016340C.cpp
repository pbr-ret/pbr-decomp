#include ".unsorted/8016340C.hpp"

#include <revolution/os.h>
#include <string.h>

#include "common.hpp"

/* 0x8063F068 */ static OSTime lbl_8063F068;
/* 0x8063F070 */ static Unk80163614 *lbl_8063F070;

// TODO Name: starts the clock of fn_80163434
void fn_8016340C() {
    lbl_8063F068 = OSGetTime();
}

// TODO Name: time since fn_8016340C, in units of 10 ms
u32 fn_80163434() {
    return OSTicksToMilliseconds(OSGetTime() - lbl_8063F068) / 10;
}

// TODO Name: inserts a timer at the head of the list
void fn_80163498(Unk80163614 *arg0) {
    arg0->_00 = NULL;
    arg0->_04 = lbl_8063F070;
    if (lbl_8063F070 != NULL) {
        lbl_8063F070->_00 = arg0;
    }
    lbl_8063F070 = arg0;
}

// TODO Name: removes a timer from the list
void fn_801634C0(Unk80163614 *arg0) {
    if (arg0->_00 != NULL) {
        // The original links the previous timer back to the removed one instead of the next one.
        arg0->_00->_04 = arg0;
    } else {
        lbl_8063F070 = arg0->_04;
    }
    if (arg0->_04 != NULL) {
        arg0->_04->_00 = arg0->_00;
    }
}

// TODO Name: called on each pass of the thread of fn_8016315C; calls the timers that have expired
void fn_801634F4() {
    u32 now = fn_80163434();
    Unk80163614 *timer = lbl_8063F070;
    while (timer != NULL) {
        Unk80163614 *next = timer->_04;
        if (timer->_14 <= now) {
            fn_801634C0(timer);
            timer->_18 = 2;
            timer->_08(timer->_0C, timer->_10);
        }
        timer = next;
    }
}

// TODO Name: called by fn_801694A0 on its timer; clears the size of a pointer, not of the timer
void fn_80163580(Unk80163614 *arg0) {
    memset(arg0, 0, sizeof(arg0));
}

// TODO Name: sets the callback of a timer and starts it
void fn_8016358C(Unk80163614 *arg0, s32 arg1, Unk8016358C arg2, void *arg3, void *arg4) {
    arg0->_08 = arg2;
    arg0->_0C = arg3;
    arg0->_10 = arg4;
    fn_8016359C(arg0, arg1);
}

// TODO Name: starts a timer; the delay is in ms
void fn_8016359C(Unk80163614 *arg0, s32 arg1) {
    if (arg0->_18 == 1) {
        fn_801634C0(arg0);
    }
    u32 now = fn_80163434();
    arg0->_14 = now + arg1 / 10;
    arg0->_18 = 1;
    fn_80163498(arg0);
}

// TODO Name: stops a timer
void fn_80163614(Unk80163614 *arg0) {
    if (arg0->_18 == 1) {
        fn_801634C0(arg0);
    }
    arg0->_18 = 0;
}
