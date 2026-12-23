#include ".unsorted/80055504.hpp"

#include ".unsorted/800097D8.hpp"
#include ".unsorted/8007F8C4.hpp"
#include ".unsorted/8009F6C4.hpp"
#include ".unsorted/800AA038.hpp"
#include ".unsorted/800AA470.hpp"
#include ".unsorted/800B9E10.hpp"
#include ".unsorted/80104354.hpp"
#include ".unsorted/8011E1FC.hpp"
#include ".unsorted/8013F044.hpp"
#include ".unsorted/80225E44.hpp"
#include "gs/GSmath.hpp"

#include "common.hpp"

/* 0x8063EB60 */ static FloorModule_MenuFloor lbl_8063EB60;

/* 0x80475440 */ static Unk80225E44 lbl_80475440(0x7D1, &lbl_8063EB60);
/* 0x80475468 */ static Unk80225E44 lbl_80475468(0x7D2, &lbl_8063EB60);
/* 0x80475490 */ static Unk80225E44 lbl_80475490(0x834, &lbl_8063EB60);
/* 0x804754B8 */ static Unk80225E44 lbl_804754B8(0x898, &lbl_8063EB60);
/* 0x804754E0 */ static Unk80225E44 lbl_804754E0(0x899, &lbl_8063EB60);
/* 0x80475508 */ static Unk80225E44 lbl_80475508(0x8FC, &lbl_8063EB60);
/* 0x80475530 */ static Unk80225E44 lbl_80475530(0x960, &lbl_8063EB60);
/* 0x80475558 */ static Unk80225E44 lbl_80475558(0xAF0, &lbl_8063EB60);
/* 0x80475580 */ static Unk80225E44 lbl_80475580(0xAF1, &lbl_8063EB60);
/* 0x804755A8 */ static Unk80225E44 lbl_804755A8(0xAF2, &lbl_8063EB60);
/* 0x804755D0 */ static Unk80225E44 lbl_804755D0(0xB54, &lbl_8063EB60);
/* 0x804755F8 */ static Unk80225E44 lbl_804755F8(0x835, &lbl_8063EB60);

static inline u32 getRandom() {
    u32 *seed = GSmath::getRandSeed();
    *seed = *seed * 0x343FD + 0x269EC3;
    return *seed >> 16;
}

// TODO Does nothing.
void fn_80055504() {
    lbl_8063EB60.fn_8005555C();
}

FloorModule_MenuFloor::FloorModule_MenuFloor() {}

FloorModule_MenuFloor::~FloorModule_MenuFloor() {}

void FloorModule_MenuFloor::fn_8005555C() {}

void FloorModule_MenuFloor::fn_8000A810(u32 floorId, u32) {
    fn_80009808(1);
}

// TODO Starts a menu.
void FloorModule_MenuFloor::fn_8000A814(u32 floorId, u32) {
    switch (floorId) {
        case 0x7D1: break;
        case 0x7D2: fn_800AA508((s32)getRandom() % 15 + 1, NULL, 0); break;
        case 0x834: fn_801043E0(); break;
        case 0x835: break;
        case 0x898:
            fn_80080B58();
            fn_80081268();
            break;
        case 0x899:
            fn_8009F700();
            fn_8009FD54(NULL, NULL);
            break;
        case 0x8FC: fn_800BA028(); break;
        case 0x960: break;
        case 0xAF0: break;
        case 0xAF1: fn_8011E258(); break;
        case 0xAF2: fn_8013F31C(); break;
        case 0xB54: fn_800AA038(); break;
        default:    break;
    }
    fn_80009808(0);
}

// TODO Runs a menu for a frame.
void FloorModule_MenuFloor::fn_8000A91C(u32 floorId, u32) {
    switch (floorId) {
        case 0x7D1: break;
        case 0x7D2: break;
        case 0x834: fn_80105298(); break;
        case 0x835: break;
        case 0x898: fn_80081308(); break;
        case 0x899: break;
        case 0x8FC: fn_800C2074(); break;
        case 0x960: break;
        case 0xAF0: break;
        case 0xAF1: fn_8011F1C8(); break;
        case 0xAF2: fn_80140068(); break;
        case 0xB54: fn_800AA084(); break;
        default:    break;
    }
}

// TODO Ends a menu.
void FloorModule_MenuFloor::fn_8000A95C(u32 floorId, u32) {
    switch (floorId) {
        case 0x7D1: break;
        case 0x7D2: fn_800AB9EC(); break;
        case 0x834: fn_80105190(); break;
        case 0x835: break;
        case 0x898: fn_80080F0C(); break;
        case 0x899: fn_8009FC9C(); break;
        case 0x8FC: fn_800BA2A8(); break;
        case 0x960: break;
        case 0xAF0: break;
        case 0xAF1: fn_8011F050(); break;
        case 0xAF2: fn_8013FFB8(); break;
        case 0xB54: fn_800AA080(); break;
        default:    break;
    }
}

void FloorModule_MenuFloor::fn_8000A9B4(u32 floorId, u32) {}
