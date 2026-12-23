#include ".unsorted/80162B70.hpp"

#include ".unsorted/800097D8.hpp"
#include ".unsorted/8016340C.hpp"
#include ".unsorted/80163674.hpp"
#include ".unsorted/80167298.hpp"
#include ".unsorted/80167994.hpp"
#include ".unsorted/801679F8.hpp"
#include ".unsorted/80168798.hpp"
#include ".unsorted/80168C1C.hpp"
#include ".unsorted/80169268.hpp"
#include ".unsorted/8025DF80.hpp"
#include ".unsorted/802ED204.hpp"
#include "gs/GSthread.hpp"

#include <revolution/sc.h>

#include "common.hpp"

extern f32 lbl_8063D988;

/* 0x8063D5B8 */ static u8 lbl_8063D5B8 = SC_LANG_ENGLISH;
/* 0x8063D5BC */ static u32 lbl_8063D5BC = 250;
/* 0x8063D5C0 */ static s32 lbl_8063D5C0 = 4;
/* 0x8063D5C4 */ static char *lbl_8063D5C4 = "wifi/child0.srl";
/* 0x8063D5C8 */ static char *lbl_8063D5C8 = "wifi/child0_us.srl";
/* 0x8063D5CC */ static char *lbl_8063D5CC = "wifi/child0_gr.srl";
/* 0x8063D5D0 */ static char *lbl_8063D5D0 = "wifi/child0_fr.srl";
/* 0x8063D5D4 */ static char *lbl_8063D5D4 = "wifi/child0_sp.srl";
/* 0x8063D5D8 */ static char *lbl_8063D5D8 = "wifi/child0_it.srl";

/* 0x8063F048 */ static s32 lbl_8063F048; // requested connection, 1 to 7 as in fn_8016315C; 0 for none
/* 0x8063F04C */ static s32 lbl_8063F04C; // current connection, 8 while it changes
/* 0x8063F050 */ static s32 lbl_8063F050; // connection to request once connection 4 has ended
/* 0x8063F054 */ static void *lbl_8063F054;
/* 0x8063F058 */ static u32 lbl_8063F058;
/* 0x8063F05C */ static s32 lbl_8063F05C; // frames left before fn_8016315C disconnects

// TODO Name: the connection requested last; the callers compare it with 0, 1, 2, 5 and 7
s32 fn_80162B70() {
    if (lbl_8063F050 != 0) {
        return lbl_8063F050;
    }
    return lbl_8063F048;
}

// TODO Name: called before connections 1 and 4 start
void fn_80162B88() {}

// TODO Name: called before the active object disconnects
void fn_80162B8C() {}

// TODO Name: starts connection 1
s32 fn_80162B90() {
    fn_80162B88();
    Unk8025DF80::fn_8025DFD0()->fn_8025E30C()->fn_802615A0(0x371);
    Unk8025DF80::fn_8025DFD0()->fn_8025E30C()->fn_80262550(0, NULL);
    s32 result = Unk8025DF80::fn_8025DFD0()->fn_8025E0F0();
    if (result != 0) {
        return result;
    }
    fn_80167A60();
    return Unk8025DF80::fn_8025DFD0()->fn_8025E30C()->fn_80261800(5);
}

// TODO Name: starts connection 2
s32 fn_80162BFC() {
    Unk8025DF80::fn_8025DFD0()->fn_8025E30C()->fn_802615A0(0x371);
    Unk8025DF80::fn_8025DFD0()->fn_8025E30C()->fn_80262550(0, NULL);
    s32 result = Unk8025DF80::fn_8025DFD0()->fn_8025E0F0();
    if (result != 0) {
        return result;
    }
    fn_80167A60();
    return Unk8025DF80::fn_8025DFD0()->fn_8025E30C()->fn_80261800(2);
}

// TODO Name: 8013A930 passes lbl_8048381C and 0x48
void fn_80162C64(void *arg0, u32 arg1) {
    lbl_8063F054 = arg0;
    lbl_8063F058 = arg1;
}

// TODO Name: called by 8013A930 before fn_80163098
void fn_80162C70(u32 arg0) {
    lbl_8063D5BC = arg0;
}

// TODO Name: starts connection 3
s32 fn_80162C78() {
    u32 id;
    switch (fn_801633E4()) {
        case SC_LANG_ENGLISH: id = 0x400318; break;
        case SC_LANG_GERMAN:  id = 0x8000CE; break;
        case SC_LANG_FRENCH:  id = 0x8000CD; break;
        case SC_LANG_SPANISH: id = 0x8000D0; break;
        case SC_LANG_ITALIAN: id = 0x8000CF; break;
        default:              id = 0x400318; break;
    }
    Unk8025DF80::fn_8025DFD0()->fn_8025E30C()->fn_802615A0(id);
    Unk8025DF80::fn_8025DFD0()->fn_8025E30C()->fn_80262548(lbl_8063D5BC);
    Unk8025DF80::fn_8025DFD0()->fn_8025E30C()->fn_80262550(lbl_8063F058, lbl_8063F054);
    s32 result = Unk8025DF80::fn_8025DFD0()->fn_8025E0F0();
    if (result != 0) {
        return result;
    }
    return Unk8025DF80::fn_8025DFD0()->fn_8025E30C()->fn_80261800(1);
}

// TODO Name: sets the program and the fourth argument that fn_80162D78 passes to fn_80263230
void fn_80162D6C(char *arg0, s32 arg1) {
    lbl_8063D5C4 = arg0;
    lbl_8063D5C0 = arg1;
}

// TODO Name: starts connection 4, which loads a DS program (.srl) to send
s32 fn_80162D78() {
    char *path = lbl_8063D5C4;
    switch (fn_801633E4()) {
        case SC_LANG_ENGLISH: path = lbl_8063D5C8; break;
        case SC_LANG_GERMAN:  path = lbl_8063D5CC; break;
        case SC_LANG_FRENCH:  path = lbl_8063D5D0; break;
        case SC_LANG_SPANISH: path = lbl_8063D5D4; break;
        case SC_LANG_ITALIAN: path = lbl_8063D5D8; break;
    }
    fn_80162B88();
    s32 result = Unk8025DF80::fn_8025DFD0()->fn_8025E314()->fn_80263230(path, L"PBR", L"PBR", lbl_8063D5C0);
    if (result != 0) {
        return result;
    }
    if (lbl_8063F048 != 4) {
        return -1;
    }
    if (result == 0) {
        u32 id;
        switch (fn_801633E4()) {
            case SC_LANG_ENGLISH: id = 0x400286; break;
            case SC_LANG_GERMAN:  id = 0x8000ED; break;
            case SC_LANG_FRENCH:  id = 0x8000EC; break;
            case SC_LANG_SPANISH: id = 0x8000EF; break;
            case SC_LANG_ITALIAN: id = 0x8000EE; break;
            default:              id = 0x400286; break;
        }
        Unk8025DF80::fn_8025DFD0()->fn_8025E314()->fn_8026321C(id);
        result = Unk8025DF80::fn_8025DFD0()->fn_8025E124();
        fn_80167A60();
    }
    return result;
}

// TODO Name: connects the WiFiNetwork object
s32 fn_80162EDC() {
    s32 result = Unk8025DF80::fn_8025DFD0()->fn_8025E158();
    fn_80167A60();
    return result;
}

// TODO Name: starts connection 5
s32 fn_80162F14() {
    return fn_80162EDC();
}

// TODO Name: starts connection 6
s32 fn_80162F18() {
    return fn_80162EDC();
}

// TODO Name: starts connection 7
s32 fn_80162F1C() {
    return fn_80162EDC();
}

// TODO Name: disconnects the active object
s32 fn_80162F20() {
    fn_80162B8C();
    return Unk8025DF80::fn_8025DFD0()->fn_8025E0B0();
}

// TODO Name: called once by fn_80006A88 with gUnkHeap4; starts the thread of fn_8016315C
void fn_80162F48(MEMHeapHandle heap) {
    fn_8016340C();
    NCDSetNwc24Permission(FALSE);
    Unk8025DF80::fn_8025DFD0()->fn_8025DF80(heap);
    fn_80163B7C(heap);
    fn_80167A60();
    fn_80168C48();
    fn_801694A0();
    fn_801687C8(0x300);
    GSthreadManager::sInstance->createThread(6000, fn_8016315C, NULL, 0x4000, 8, 1);
    fn_801633CC(SCGetLanguage());
}

// TODO Name: requests the end of the connection
void fn_80162FD4() {
    fn_80163674();
    lbl_8063F048 = 0;
    lbl_8063F050 = 0;
}

// TODO Name: requests connection 4, then 1
void fn_80163000() {
    if (fn_80009838() == 0) {
        fn_80163674();
        fn_80162D6C("wifi/child0.srl", 4);
        lbl_8063F048 = 4;
        lbl_8063F050 = 1;
    }
}

// TODO Name: requests connection 4, then 2
void fn_8016304C() {
    if (fn_80009838() == 0) {
        fn_80163674();
        fn_80162D6C("wifi/child0.srl", 1);
        lbl_8063F048 = 4;
        lbl_8063F050 = 2;
    }
}

// TODO Name: requests connection 3
void fn_80163098() {
    if (fn_80009838() == 0) {
        fn_80163674();
        lbl_8063F048 = 3;
    }
}

// TODO Name: whether fn_80266FFC is nonzero for the WiFiMP or the WiFiMPDL object
BOOL fn_801630CC() {
    if (Unk8025DF80::fn_8025DFD0()->fn_8025E30C()->fn_80266FFC() != 0) {
        return TRUE;
    }
    return Unk8025DF80::fn_8025DFD0()->fn_8025E314()->fn_80266FFC() != 0;
}

// TODO Name: requests connection 5
void fn_80163134() {
    fn_80163674();
    lbl_8063F048 = 5;
}

// TODO Name: thread that ends the current connection and starts the requested one
void *fn_8016315C(void *arg0) {
    while (TRUE) {
        if (lbl_8063F04C != lbl_8063F048) {
            lbl_8063F04C = 8;
            switch (Unk8025DF80::fn_8025DFD0()->fn_8025E0A8()) {
                case 0: {
                    switch (lbl_8063F048) {
                        case 0: break;
                        case 1: fn_80162B90(); break;
                        case 2: fn_80162BFC(); break;
                        case 3: fn_80162C78(); break;
                        case 4: fn_80162D78(); break;
                        case 5: fn_80162F14(); break;
                        case 6: fn_80162F18(); break;
                        case 7: fn_80162F1C(); break;
                    }
                    gsapi::WiFi *active = Unk8025DF80::fn_8025DFD0()->fn_8025E2B8();
                    if (active != NULL) {
                        active->fn_8025EB58(fn_801674E4);
                        active->fn_8025EB50(fn_801675B8);
                        active->fn_8025EB48(fn_80167670);
                        active->fn_8025EB40(fn_80167734);
                        active->fn_8025EB60(fn_80167994);
                        active->fn_8025EB68(fn_801679D0);
                        active->fn_8025EB70(fn_801679D4);
                    }
                    lbl_8063F05C = 0;
                    lbl_8063F04C = lbl_8063F048;
                    break;
                }
                case 1:
                case 2:
                case 3: {
                    s32 frames;
                    if (lbl_8063F05C == 0 && fn_801641C4() != 0) {
                        frames = (s32)(0.5f + 180.0f * lbl_8063D988);
                        lbl_8063F05C = frames;
                    }
                    if (lbl_8063F05C != 0 && fn_801641C4() == 0) {
                        lbl_8063F05C = 0;
                    }
                    frames = (s32)(0.5f + 180.0f * lbl_8063D988);
                    if (lbl_8063F05C > frames || --lbl_8063F05C <= 1) {
                        lbl_8063F05C = 0;
                        fn_80162F20();
                    }
                    break;
                }
            }
        }
        if (lbl_8063F04C == 4 && Unk8025DF80::fn_8025DFD0()->fn_8025E0A8() == 0) {
            lbl_8063F048 = lbl_8063F050;
            lbl_8063F050 = 0;
        }
        Unk8025DF80::fn_8025DFD0()->fn_8025E18C();
        fn_801634F4();
        fn_80163E78();
        fn_8016408C();
        fn_801644EC();
        GSthreadManager::sInstance->sleepCurrentThread();
    }
}

// TODO Name: fn_8026703C of the active object, or -1
s32 fn_80163384() {
    gsapi::WiFi *active = Unk8025DF80::fn_8025DFD0()->fn_8025E2B8();
    if (active != NULL) {
        return active->fn_8026703C();
    }
    return -1;
}

// TODO Name: sets the language that selects the IDs and the DS program; Dutch uses the English ones
void fn_801633CC(u8 language) {
    lbl_8063D5B8 = language;
    if (language == SC_LANG_DUTCH) {
        lbl_8063D5B8 = SC_LANG_ENGLISH;
    }
}

// TODO Name: the language set by fn_801633CC
u8 fn_801633E4() {
    return lbl_8063D5B8;
}
