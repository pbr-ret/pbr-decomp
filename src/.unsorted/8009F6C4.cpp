#include ".unsorted/8009F6C4.hpp"

#include ".unsorted/800097D8.hpp"
#include ".unsorted/8000ADC0.hpp"
#include ".unsorted/800559D4.hpp"
#include ".unsorted/800598F8.hpp"
#include ".unsorted/8005A588.hpp"
#include ".unsorted/800AA470.hpp"
#include ".unsorted/8011C974.hpp"
#include ".unsorted/8011E1FC.hpp"
#include ".unsorted/80158E50.hpp"
#include ".unsorted/8015D390.hpp"
#include ".unsorted/80162784.hpp"
#include ".unsorted/80249D38.hpp"
#include ".unsorted/80250F18.hpp"
#include ".unsorted/80253FEC.hpp"
#include ".unsorted/8038F1CC.hpp"
#include "gs/GScache.hpp"
#include "gs/GSfsys.hpp"
#include "gs/GSrender.hpp"

#include <math.h>
#include <string.h>

#include "common.hpp"

// The menu that chooses and changes the rules of a battle.
// size: 0x118
struct Unk8063D4F8 {
    /* 0x000 */ void *_000[16];      // files of the layouts
    /* 0x040 */ s16 _040[16];        // handles of the layouts
    /* 0x060 */ Unk803978A8 _060[3]; // copies of Unk8015F6E0::_660b8
    /* 0x08A */ Unk803978A8 _08a;
    /* 0x098 */ const u16 *_098;
    /* 0x09C */ u16 _09c[12];    // name of the chosen rules
    /* 0x0B4 */ u16 _0b4[3][12]; // copies of Unk8015F6E0::_660e2
    /* 0x0FC */ u16 _0fc;        // state of fn_800A04EC
    /* 0x0FE */ u8 _unk0FE[0x2];
    /* 0x100 */ f64 _100;           // time when the page started to change
    /* 0x108 */ u32 _108_31_29 : 3; // chosen rules, the argument of fn_8011DDA8, or 7 for none
    /* 0x108 */ u32 _108_28_27 : 2; // page, from 0 to 2
    /* 0x108 */ u32 _108_26_25 : 2; // direction of the change of page, 1 to go back, 2 to go forward
    /* 0x108 */ u32 _108_24_23 : 2; // rule that is changed: 0 _00 to _04, 1 _06, 2 _0a, 3 _08
    /* 0x108 */ u32 _108_22 : 1;
    /* 0x108 */ u32 _108_21 : 1; // fn_8009FD54 got the rules from its caller
    /* 0x108 */ u32 _108_20_0 : 21;
    /* 0x10C */ u32 _10c; // result of fn_80059A6C
    /* 0x110 */ u32 _110; // button in _10c
    /* 0x114 */ u16 _114; // text of element 1 of layout 7
    /* 0x116 */ u8 _116;  // selected button
    /* 0x117 */ u8 _unk117[0x1];
};

static void fn_800A04EC(f32 deltaTime);
static void fn_800A6944();
static void fn_800A6AFC(s16 handle, Unk8025402C *element);
static void fn_800A6BA8(s16 handle, Unk8025402C *element);
static void fn_800A6C54(s16 handle, Unk8025402C *element);
static void fn_800A6F38(s16 handle, Unk8025402C *element);
static void fn_800A6F3C(s16 handle, Unk8025402C *element);
static void fn_800A7090(s16 handle, Unk8025402C *element);
static void fn_800A7310(s16 handle, Unk8025402C *element);
static void fn_800A74D0(s16 handle, Unk8025402C *element);
static void fn_800A7780(s16 handle, Unk8025402C *element);
static void fn_800A787C(s16 handle, Unk8025402C *element);
static void fn_800A7A80(s16 handle, Unk8025402C *element);
static void fn_800A7AE4(s16 handle, Unk8025402C *element);
static void fn_800A7C8C(s16 handle);
static void fn_800A7E08(s16 handle);
static void fn_800A7E4C(s16 handle, Unk802540F8 *element);
static void fn_800A7EEC(s16 handle, Unk802540F8 *element);
static void fn_800A7F84(s16 handle, Unk802540F8 *element);
static void fn_800A806C(s16 handle, Unk802540F8 *element);
static void fn_800A8BCC(s16 handle, Unk802540F8 *element);
static void fn_800A9138(s16 handle, Unk802540F8 *element);
static void fn_800A92F8(s16 handle, Unk802540F8 *element);
static void fn_800A9688(s16 handle, Unk802540F8 *element);
static void fn_800A98A8(s16 handle, Unk802540F8 *element);
static void fn_800A9B70(s16 handle, Unk802540F8 *element);
static void fn_800A9CB0(s16 handle, Unk802540F8 *element);
static void fn_800A9D88(s16 handle, Unk802540F8 *element);
static void fn_800A9E60(s16 handle, Unk802540F8 *element);
static void fn_800A9F5C(s16 handle, Unk8025402C *element);

/* 0x8047BDE0 */ static Unk8063D4F8 lbl_8047BDE0;
/* 0x8047BEF8 */ static u16 lbl_8047BEF8[12][32]; // texts of the elements
/* 0x8063D4F8 */ static Unk8063D4F8 *lbl_8063D4F8 = &lbl_8047BDE0;
/* 0x8063D4FC */ static u16 lbl_8063D4FC[2] = {0xFF0D, 0};

// TODO Replace with a getter of this quotient in GSvideo: with a getter of _a0 alone, two functions do not match.
class VideoAccess : public GSrender {
public:
    // The seconds that the video has run for.
    static f64 getTime() {
        VideoAccess *video = static_cast<VideoAccess *>(GSrender::sInstance);
        return video->_a0 / video->getRefreshRate();
    }
};

// TODO Name: called by fn_8009F700. Clears the chosen rules and the page.
void fn_8009F6C4() {
    lbl_8063D4F8->_100 = 0.0;
    lbl_8063D4F8->_108_31_29 = 0;
    lbl_8063D4F8->_108_28_27 = 0;
    lbl_8063D4F8->_108_26_25 = 0;
}

// TODO Name: loads the layouts of the menu, for scene 0x899 and 8011E1FC, 8012F0D8 and 8013F044
void fn_8009F700() {
    fn_8009F6C4();
    GSfsys::loadFsys(0x400);
    lbl_8063D4F8->_000[0] = fn_80055D98(0x400, 0x23561A00);
    lbl_8063D4F8->_040[0] = fn_80253C38(lbl_8063D4F8->_000[0], NULL, fn_800A6AFC, fn_800A7EEC, -1, 0, TRUE, 0);
    lbl_8063D4F8->_000[1] = fn_80055D98(0x400, 0x23571A00);
    lbl_8063D4F8->_040[1] = fn_80253C38(lbl_8063D4F8->_000[1], NULL, fn_800A6BA8, fn_800A7F84, -1, 0, TRUE, 0);
    lbl_8063D4F8->_000[2] = fn_80055D98(0x400, 0x1DB81A00);
    lbl_8063D4F8->_040[2] = fn_80253C38(lbl_8063D4F8->_000[2], fn_800A7C8C, fn_800A6C54, fn_800A806C, -1, 0, TRUE, 0);
    lbl_8063D4F8->_000[3] = fn_80055D98(0x400, 0x1DB81A00);
    lbl_8063D4F8->_040[3] = fn_80253C38(lbl_8063D4F8->_000[3], fn_800A7C8C, fn_800A6C54, fn_800A806C, -1, 0, TRUE, 0);
    lbl_8063D4F8->_000[4] = fn_80055D98(0x400, 0x21CD1A00);
    lbl_8063D4F8->_040[4] = fn_80253C38(lbl_8063D4F8->_000[4], fn_800A7C8C, fn_800A6F38, fn_800A8BCC, -1, 0, TRUE, 0);
    lbl_8063D4F8->_000[8] = fn_80055D98(0x400, 0x1DBA1A00);
    lbl_8063D4F8->_040[8] = fn_80253C38(lbl_8063D4F8->_000[8], NULL, fn_800A6F3C, fn_800A9138, -1, 0, TRUE, 0);
    lbl_8063D4F8->_000[10] = fn_80055D98(0x400, 0x1DBB1A00);
    lbl_8063D4F8->_040[10] = fn_80253C38(lbl_8063D4F8->_000[10], NULL, fn_800A7090, fn_800A92F8, -1, 0, TRUE, 0);
    lbl_8063D4F8->_000[11] = fn_80055D98(0x400, 0x1DBC1A00);
    lbl_8063D4F8->_040[11] = fn_80253C38(lbl_8063D4F8->_000[11], NULL, fn_800A7310, fn_800A9688, -1, 0, TRUE, 0);
    lbl_8063D4F8->_000[12] = fn_80055D98(0x400, 0x1DBD1A00);
    lbl_8063D4F8->_040[12] = fn_80253C38(lbl_8063D4F8->_000[12], NULL, fn_800A74D0, fn_800A98A8, -1, 0, TRUE, 0);
    lbl_8063D4F8->_000[13] = fn_80055D98(0x400, 0x1DBE1A00);
    lbl_8063D4F8->_040[13] = fn_80253C38(lbl_8063D4F8->_000[13], NULL, fn_800A7780, fn_800A9B70, -1, 0, TRUE, 0);
    lbl_8063D4F8->_000[9] = fn_80055D98(0x400, 0x1DBF1A00);
    lbl_8063D4F8->_040[9] = fn_80253C38(lbl_8063D4F8->_000[9], NULL, fn_800A787C, fn_800A9CB0, -1, 0, TRUE, 0);
    GSfsys::fn_80249890(0x400);
    GScache::freeFsysCacheEntries(0x400);
    lbl_8063D4F8->_000[6] = fn_80055D98(0xE, 0x44E1A00);
    lbl_8063D4F8->_040[6] = fn_80253C38(lbl_8063D4F8->_000[6], NULL, NULL, fn_800A9D88, -1, 0, TRUE, 0);
    lbl_8063D4F8->_000[5] = fn_80055D98(0xE, 0x44F1A00);
    lbl_8063D4F8->_040[5] = fn_80253C38(lbl_8063D4F8->_000[5], NULL, NULL, fn_800A9E60, -1, 0, TRUE, 0);
    lbl_8063D4F8->_000[7] = fn_80055D98(0xE, 0x19A51A00);
    lbl_8063D4F8->_040[7] = fn_80253C38(lbl_8063D4F8->_000[7], NULL, fn_800A7A80, NULL, -1, 0, TRUE, 0);
    fn_800AA508(0xE, lbl_8063D4F8->_09c, 0);
    fn_800AAE2C(0);
    lbl_8063D4F8->_000[14] = fn_80055D98(0xE, 0x44B1A00);
    lbl_8063D4F8->_040[14] = fn_80253C38(lbl_8063D4F8->_000[14], fn_800A7E08, fn_800A9F5C, NULL, -1, 0, TRUE, 0);
    lbl_8063D4F8->_000[15] = fn_80055D98(0xE, 0x4501A00);
    lbl_8063D4F8->_040[15] = fn_80253C38(lbl_8063D4F8->_000[15], NULL, fn_800A7AE4, fn_800A7E4C, -1, 0, TRUE, 0);
    fn_80253DF0(lbl_8063D4F8->_040[2], 9, 0);
    fn_80253DF0(lbl_8063D4F8->_040[3], 9, 0);
    fn_80253DF0(lbl_8063D4F8->_040[4], 9, 0);
}

// TODO Name: frees the layouts and the files of fn_8009F700
void fn_8009FC9C() {
    for (int i = 0; i < 16; i++) {
        fn_80253CCC(lbl_8063D4F8->_040[i]);
        lbl_8063D4F8->_040[i] = -1;
    }
    for (int i = 0; i < 16; i++) {
        fn_80250360(lbl_8063D4F8->_000[i]);
        lbl_8063D4F8->_000[i] = NULL;
    }
    lbl_8063D4F8->_0fc = 0x42;
    fn_800AB9EC();
    fn_80253F54(NULL, NULL);
}

// TODO Name: starts the menu. fn_8013F044 passes the rules to change and their name, the other callers NULL to choose
// some.
void fn_8009FD54(Unk8011C974 *arg0, const u16 *arg1) {
    Unk8011C974 *rules = fn_8011C974();
    Unk8015F6E0 *save = fn_8015F6E0();
    for (u8 i = 0; i < 3; i++) {
        lbl_8063D4F8->_060[i] = save->_660b8[i];
        memcpy(lbl_8063D4F8->_0b4[i], save->_660e2[i], sizeof(lbl_8063D4F8->_0b4[i]));
    }
    lbl_8063D4F8->_08a = rules->_008a;
    fn_80253F54(fn_800A04EC, fn_800A6944);
    lbl_8063D4F8->_108_24_23 = 0;
    lbl_8063D4F8->_108_26_25 = 0;
    lbl_8063D4F8->_098 = arg1;
    if (arg0 != NULL) {
        *rules = *arg0;
        lbl_8063D4F8->_0fc = 5;
        fn_80253DF0(lbl_8063D4F8->_040[6], 8, 1);
        fn_80253DF0(lbl_8063D4F8->_040[2], 8, 1);
        fn_80253DF0(lbl_8063D4F8->_040[3], 8, 1);
        fn_80253DF0(lbl_8063D4F8->_040[4], 8, 1);
        fn_80253DF0(lbl_8063D4F8->_040[5], 8, 1);
        fn_80253DF0(lbl_8063D4F8->_040[8], 8, 1);
        fn_80253DB0(lbl_8063D4F8->_040[6], 4, 0);
        fn_80253DB0(lbl_8063D4F8->_040[2], 10, 0);
        fn_80253DB0(lbl_8063D4F8->_040[3], 8, 0);
        fn_80253DB0(lbl_8063D4F8->_040[4], 8, 0);
        fn_80253DB0(lbl_8063D4F8->_040[5], 6, 0);
        fn_80253DB0(lbl_8063D4F8->_040[8], 8, 0);
        lbl_8063D4F8->_0fc = 5;
        fn_8015C308(0xE, lbl_8063D4F8->_098);
        lbl_8063D4F8->_114 = 0x306F;
        lbl_8063D4F8->_108_31_29 = 6;
        lbl_8063D4F8->_108_21 = 1;
    } else {
        lbl_8063D4F8->_0fc = 0;
        fn_80253DF0(lbl_8063D4F8->_040[6], 8, 1);
        fn_80253DF0(lbl_8063D4F8->_040[7], 8, 1);
        fn_80253DF0(lbl_8063D4F8->_040[1], 8, 1);
        fn_80253DB0(lbl_8063D4F8->_040[6], 4, 0);
        fn_80253DB0(lbl_8063D4F8->_040[7], 2, 0);
        fn_80253DB0(lbl_8063D4F8->_040[1], 12, 0);
        lbl_8063D4F8->_116 = 10;
        lbl_8063D4F8->_114 = 0x5035;
        lbl_8063D4F8->_108_31_29 = 7;
        lbl_8063D4F8->_108_21 = 0;
    }
    if (fn_80162A90(0x25F) != 0 || lbl_8063D4F8->_108_21) {
        lbl_8063D4F8->_108_22 = 1;
    } else {
        lbl_8063D4F8->_108_22 = 0;
    }
}

// TODO Name: the rules chosen in the menu, 0x8000 if it was left without, or 0xFFFF while it is open
u16 fn_800A04B0() {
    if (lbl_8063D4F8->_0fc == 0x41) {
        if (lbl_8063D4F8->_108_31_29 == 7) {
            return 0x8000;
        }
        return lbl_8063D4F8->_108_31_29;
    }
    return 0xFFFF;
}

// TODO Name: runs one state of the menu each frame. fn_8009FD54 registers it with fn_80253F54.
static void fn_800A04EC(f32 deltaTime) {
    /* 0x8063EE98 */ static u16 lbl_8063EE98[4]; // values of the rules before they are changed
    Unk8011C974 *rules = fn_8011C974();
    Unk8015F6E0 *save = fn_8015F6E0();
    switch (lbl_8063D4F8->_0fc) {
        case 0x0:
            if (fn_80253DD0(lbl_8063D4F8->_040[1]) == 3) {
                lbl_8063D4F8->_0fc = 1;
                fn_800598F8(0, 0);
                fn_800599C8(1, 14, 0, 0, 0, 0);
                fn_800599C8(10, 0, 0, 11, 12, 0);
                fn_800599C8(11, 0, 10, 0, 13, 0);
                fn_800599C8(12, 10, 0, 13, 1, 0);
                fn_800599C8(13, 11, 12, 0, 14, 0);
                fn_800599C8(14, 13, 12, 0, 1, 0);
            }
            break;
        case 0x1:
            lbl_8063D4F8->_10c = fn_80059A6C(0x2D, lbl_8063D4F8->_116, 0, 1);
            lbl_8063D4F8->_110 = lbl_8063D4F8->_10c & 0xFFFF;
            if (lbl_8063D4F8->_10c & 0x80000000) {
                switch (lbl_8063D4F8->_110) {
                    case 1:
                    case 0xFFFF:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 1, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[1], 10, 0);
                        lbl_8063D4F8->_0fc = 2;
                        fn_8005A4CC(2);
                        lbl_8063D4F8->_116 = 1;
                        break;
                    case 10:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[1], 1, 0);
                        lbl_8063D4F8->_116 = 10;
                        lbl_8063D4F8->_0fc = 2;
                        fn_8005A4CC(1);
                        break;
                    case 11:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[1], 3, 0);
                        lbl_8063D4F8->_0fc = 2;
                        lbl_8063D4F8->_116 = 11;
                        fn_8005A4CC(1);
                        break;
                    case 12:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[1], 5, 0);
                        lbl_8063D4F8->_116 = 12;
                        lbl_8063D4F8->_0fc = 2;
                        fn_8005A4CC(1);
                        break;
                    case 13:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[1], 7, 0);
                        lbl_8063D4F8->_116 = 13;
                        lbl_8063D4F8->_0fc = 2;
                        fn_8005A4CC(1);
                        break;
                    case 14:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[1], 9, 0);
                        lbl_8063D4F8->_116 = 14;
                        lbl_8063D4F8->_0fc = 2;
                        fn_8005A4CC(1);
                        break;
                }
            } else {
                switch (lbl_8063D4F8->_110) {
                    case 1:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 0, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[1], 10, 0);
                        lbl_8063D4F8->_116 = 1;
                        break;
                    case 10:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[1], 0, 0);
                        lbl_8063D4F8->_116 = 10;
                        break;
                    case 11:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[1], 2, 0);
                        lbl_8063D4F8->_116 = 11;
                        break;
                    case 12:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[1], 4, 0);
                        lbl_8063D4F8->_116 = 12;
                        break;
                    case 13:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[1], 6, 0);
                        lbl_8063D4F8->_116 = 13;
                        break;
                    case 14:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[1], 8, 0);
                        lbl_8063D4F8->_116 = 14;
                        break;
                    case 0:
                    case 2:
                    case 3:
                    case 4:
                    case 5:
                    case 6:
                    case 7:
                    case 8:
                    case 9: break;
                }
            }
            break;
        case 0x2:
            if (fn_80253DD0(lbl_8063D4F8->_040[6]) == 3 || fn_80253DE0(lbl_8063D4F8->_040[6]) == 4) {
                if (fn_80253DD0(lbl_8063D4F8->_040[1]) == 3 || fn_80253DE0(lbl_8063D4F8->_040[1]) == 10) {
                    if (lbl_8063D4F8->_116 == 1) {
                        lbl_8063D4F8->_0fc = 3;
                        fn_80253DB0(lbl_8063D4F8->_040[6], 3, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[7], 1, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[1], 11, 0);
                        rules->_008a = lbl_8063D4F8->_08a;
                    } else {
                        fn_80253DB0(lbl_8063D4F8->_040[1], 11, 0);
                        lbl_8063D4F8->_0fc = 4;
                        lbl_8063D4F8->_108_28_27 = 0;
                    }
                }
            }
            break;
        case 0x3:
            if (fn_80253DD0(lbl_8063D4F8->_040[1]) == 3) {
                fn_80253DF0(lbl_8063D4F8->_040[6], 8, 0);
                fn_80253DF0(lbl_8063D4F8->_040[7], 8, 0);
                fn_80253DF0(lbl_8063D4F8->_040[1], 8, 0);
                lbl_8063D4F8->_108_31_29 = 7;
                lbl_8063D4F8->_0fc = 0x41;
            }
            break;
        case 0x4:
            if (fn_80253DD0(lbl_8063D4F8->_040[1]) == 3) {
                fn_80253DF0(lbl_8063D4F8->_040[1], 8, 0);
                switch (lbl_8063D4F8->_116) {
                    case 10:
                        lbl_8063D4F8->_108_31_29 = 0;
                        lbl_8063D4F8->_114 = 0x3069;
                        break;
                    case 11:
                        lbl_8063D4F8->_108_31_29 = 3;
                        lbl_8063D4F8->_114 = 0x306F;
                        memcpy(lbl_8063D4F8->_09c, lbl_8063D4F8->_0b4[0], sizeof(lbl_8063D4F8->_09c));
                        fn_8015C308(0xE, lbl_8063D4F8->_09c);
                        break;
                    case 12:
                        lbl_8063D4F8->_108_31_29 = 1;
                        lbl_8063D4F8->_114 = 0x306A;
                        break;
                    case 13:
                        lbl_8063D4F8->_108_31_29 = 4;
                        lbl_8063D4F8->_114 = 0x306F;
                        memcpy(lbl_8063D4F8->_09c, lbl_8063D4F8->_0b4[1], sizeof(lbl_8063D4F8->_09c));
                        fn_8015C308(0xE, lbl_8063D4F8->_09c);
                        break;
                    case 14:
                        lbl_8063D4F8->_108_31_29 = 5;
                        lbl_8063D4F8->_114 = 0x306F;
                        memcpy(lbl_8063D4F8->_09c, lbl_8063D4F8->_0b4[2], sizeof(lbl_8063D4F8->_09c));
                        fn_8015C308(0xE, lbl_8063D4F8->_09c);
                        break;
                }
                fn_8011DDA8(lbl_8063D4F8->_108_31_29);
                lbl_8063D4F8->_0fc = 5;
                fn_80253DF0(lbl_8063D4F8->_040[2], 8, 1);
                fn_80253DF0(lbl_8063D4F8->_040[3], 8, 1);
                fn_80253DF0(lbl_8063D4F8->_040[4], 8, 1);
                fn_80253DF0(lbl_8063D4F8->_040[5], 8, 1);
                fn_80253DF0(lbl_8063D4F8->_040[8], 8, 1);
                fn_80253DF0(lbl_8063D4F8->_040[8], 9, 2);
                fn_80253DB0(lbl_8063D4F8->_040[2], 10, 0);
                fn_80253DB0(lbl_8063D4F8->_040[3], 8, 0);
                fn_80253DB0(lbl_8063D4F8->_040[4], 8, 0);
                fn_80253DB0(lbl_8063D4F8->_040[5], 6, 0);
                fn_80253DB0(lbl_8063D4F8->_040[8], 8, 0);
                lbl_8063D4F8->_0fc = 5;
            }
            break;
        case 0x5:
            if (fn_80253DD0(lbl_8063D4F8->_040[2]) == 3) {
                lbl_8063D4F8->_0fc = 6;
                lbl_8063D4F8->_116 = 14;
                fn_800598F8(0, 0);
                if (lbl_8063D4F8->_108_31_29 <= 2 || lbl_8063D4F8->_108_22) {
                    fn_800599C8(2, 0, 0, 0, 3, 0);
                    fn_800599C8(3, 2, 0, 0, 1, 0);
                    fn_800599C8(1, 3, 14, 0, 0, 0);
                    fn_800599C8(14, 0, 0, 1, 0, 0);
                } else {
                    fn_800599C8(2, 0, 10, 0, 3, 0);
                    fn_800599C8(3, 2, 12, 0, 1, 0);
                    fn_800599C8(1, 3, 16, 0, 0, 0);
                    fn_800599C8(10, 0, 0, 2, 11, 0);
                    fn_800599C8(11, 10, 0, 2, 12, 0);
                    fn_800599C8(12, 11, 0, 3, 13, 0);
                    fn_800599C8(13, 12, 0, 3, 14, 0);
                    fn_800599C8(14, 13, 0, 15, 0, 0);
                    fn_800599C8(15, 13, 14, 16, 0, 0);
                    fn_800599C8(16, 13, 15, 1, 0, 0);
                }
            }
            break;
        case 0x6:
            lbl_8063D4F8->_10c = fn_80059A6C(0x2D, lbl_8063D4F8->_116, 0, 1);
            lbl_8063D4F8->_110 = lbl_8063D4F8->_10c & 0xFFFF;
            if (lbl_8063D4F8->_10c & 0x80000000) {
                switch (lbl_8063D4F8->_110) {
                    case 1:
                    case 0xFFFF:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 1, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[5], 4, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[2], 8, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[3], 8, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[4], 6, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[8], 6, 0);
                        if (lbl_8063D4F8->_108_21 != 0) {
                            lbl_8063D4F8->_0fc = 0x39;
                        } else {
                            lbl_8063D4F8->_0fc = 0xA;
                        }
                        lbl_8063D4F8->_116 = 1;
                        fn_8005A4CC(2);
                        break;
                    case 2:
                        if (lbl_8063D4F8->_108_28_27 == 0) {
                            fn_8000B170(0x222, 0, 1.0f);
                        } else {
                            fn_8000B170(0x223, 0, 1.0f);
                            fn_80253DB0(lbl_8063D4F8->_040[5], 2, 0);
                            fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                            fn_80253DB0(lbl_8063D4F8->_040[2], 8, 0);
                            fn_80253DB0(lbl_8063D4F8->_040[3], 8, 0);
                            fn_80253DB0(lbl_8063D4F8->_040[4], 6, 0);
                            fn_80253DB0(lbl_8063D4F8->_040[8], 6, 0);
                            lbl_8063D4F8->_0fc = 0xD;
                            lbl_8063D4F8->_100 = VideoAccess::getTime();
                            lbl_8063D4F8->_108_26_25 = 1;
                        }
                        break;
                    case 3:
                        if (lbl_8063D4F8->_108_28_27 == 2) {
                            fn_8000B170(0x222, 0, 1.0f);
                        } else {
                            fn_80253DB0(lbl_8063D4F8->_040[5], 3, 0);
                            fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                            fn_80253DB0(lbl_8063D4F8->_040[2], 8, 0);
                            fn_80253DB0(lbl_8063D4F8->_040[3], 8, 0);
                            fn_80253DB0(lbl_8063D4F8->_040[4], 6, 0);
                            fn_80253DB0(lbl_8063D4F8->_040[8], 6, 0);
                            lbl_8063D4F8->_0fc = 0xD;
                            lbl_8063D4F8->_100 = VideoAccess::getTime();
                            lbl_8063D4F8->_108_26_25 = 2;
                            fn_8000B170(0x223, 0, 1.0f);
                        }
                        break;
                    case 10:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[5], 4, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[8], 6, 0);
                        if (lbl_8063D4F8->_108_28_27 == 0) {
                            fn_80253DB0(lbl_8063D4F8->_040[2], 1, 0);
                            lbl_8063D4F8->_0fc = 9;
                            lbl_8063D4F8->_108_24_23 = 0;
                        } else if (lbl_8063D4F8->_108_28_27 == 1) {
                            fn_80253DB0(lbl_8063D4F8->_040[3], 1, 0);
                            rules->_008a._0c_0 = !rules->_008a._0c_0;
                        } else {
                            fn_80253DB0(lbl_8063D4F8->_040[4], 1, 0);
                            rules->_008a._0c_4 = !rules->_008a._0c_4;
                        }
                        lbl_8063D4F8->_116 = 10;
                        fn_8005A4CC(1);
                        break;
                    case 11:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[5], 4, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[8], 6, 0);
                        if (lbl_8063D4F8->_108_28_27 == 0) {
                            fn_80253DB0(lbl_8063D4F8->_040[2], 3, 0);
                            lbl_8063D4F8->_108_24_23 = 1;
                            lbl_8063D4F8->_0fc = 9;
                        } else if (lbl_8063D4F8->_108_28_27 == 1) {
                            fn_80253DB0(lbl_8063D4F8->_040[3], 3, 0);
                            rules->_008a._0c_1 = !rules->_008a._0c_1;
                        } else {
                            fn_80253DB0(lbl_8063D4F8->_040[4], 3, 0);
                            rules->_008a._0c_5 = !rules->_008a._0c_5;
                        }
                        lbl_8063D4F8->_116 = 11;
                        fn_8005A4CC(1);
                        break;
                    case 12:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[5], 4, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[8], 6, 0);
                        if (lbl_8063D4F8->_108_28_27 == 0) {
                            fn_80253DB0(lbl_8063D4F8->_040[2], 5, 0);
                            lbl_8063D4F8->_108_24_23 = 2;
                            lbl_8063D4F8->_0fc = 9;
                        } else if (lbl_8063D4F8->_108_28_27 == 1) {
                            fn_80253DB0(lbl_8063D4F8->_040[3], 5, 0);
                            rules->_008a._0c_2 = !rules->_008a._0c_2;
                        } else {
                            fn_80253DB0(lbl_8063D4F8->_040[4], 5, 0);
                            rules->_008a._0c_6 = !rules->_008a._0c_6;
                        }
                        lbl_8063D4F8->_116 = 12;
                        fn_8005A4CC(1);
                        break;
                    case 13:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[5], 4, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[8], 6, 0);
                        if (lbl_8063D4F8->_108_28_27 == 0) {
                            fn_80253DB0(lbl_8063D4F8->_040[2], 7, 0);
                            lbl_8063D4F8->_108_24_23 = 3;
                            lbl_8063D4F8->_0fc = 9;
                        } else {
                            fn_80253DB0(lbl_8063D4F8->_040[3], 7, 0);
                            rules->_008a._0c_3 = !rules->_008a._0c_3;
                        }
                        lbl_8063D4F8->_116 = 13;
                        fn_8005A4CC(1);
                        break;
                    case 14:
                        fn_80253DB0(lbl_8063D4F8->_040[8], 1, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[5], 4, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[2], 8, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[3], 8, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[4], 6, 0);
                        lbl_8063D4F8->_116 = 14;
                        if (lbl_8063D4F8->_108_21 != 0) {
                            lbl_8063D4F8->_0fc = 0x39;
                        } else {
                            lbl_8063D4F8->_0fc = 0x30;
                        }
                        fn_8005A4CC(1);
                        break;
                    case 15:
                        fn_80253DB0(lbl_8063D4F8->_040[8], 3, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[5], 4, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[2], 8, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[3], 8, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[4], 6, 0);
                        lbl_8063D4F8->_116 = 15;
                        lbl_8063D4F8->_0fc = 0xF;
                        fn_8005A4CC(1);
                        break;
                    case 16:
                        fn_80253DB0(lbl_8063D4F8->_040[8], 5, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[5], 4, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[2], 8, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[3], 8, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[4], 6, 0);
                        lbl_8063D4F8->_116 = 16;
                        lbl_8063D4F8->_0fc = 0x3B;
                        fn_8005A4CC(1);
                        break;
                }
            } else {
                switch (lbl_8063D4F8->_110) {
                    case 1:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 0, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[5], 4, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[2], 8, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[3], 8, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[4], 6, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[8], 6, 0);
                        lbl_8063D4F8->_116 = 1;
                        break;
                    case 2:
                        fn_80253DB0(lbl_8063D4F8->_040[5], 0, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[2], 8, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[3], 8, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[4], 6, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[8], 6, 0);
                        lbl_8063D4F8->_116 = 2;
                        break;
                    case 3:
                        fn_80253DB0(lbl_8063D4F8->_040[5], 1, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[2], 8, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[3], 8, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[4], 6, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[8], 6, 0);
                        lbl_8063D4F8->_116 = 3;
                        break;
                    case 10:
                        fn_80253DB0(lbl_8063D4F8->_040[2], 0, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[3], 0, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[4], 0, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[5], 4, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[8], 6, 0);
                        lbl_8063D4F8->_116 = 10;
                        break;
                    case 11:
                        fn_80253DB0(lbl_8063D4F8->_040[2], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[3], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[4], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[5], 4, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[8], 6, 0);
                        lbl_8063D4F8->_116 = 11;
                        break;
                    case 12:
                        fn_80253DB0(lbl_8063D4F8->_040[2], 4, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[3], 4, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[4], 4, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[5], 4, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[8], 6, 0);
                        lbl_8063D4F8->_116 = 12;
                        break;
                    case 13:
                        fn_80253DB0(lbl_8063D4F8->_040[2], 6, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[3], 6, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[5], 4, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[8], 6, 0);
                        lbl_8063D4F8->_116 = 13;
                        break;
                    case 14:
                        fn_80253DB0(lbl_8063D4F8->_040[8], 0, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[5], 4, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[2], 8, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[3], 8, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[4], 6, 0);
                        lbl_8063D4F8->_116 = 14;
                        break;
                    case 15:
                        fn_80253DB0(lbl_8063D4F8->_040[8], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[5], 4, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[2], 8, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[3], 8, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[4], 6, 0);
                        lbl_8063D4F8->_116 = 15;
                        break;
                    case 16:
                        fn_80253DB0(lbl_8063D4F8->_040[8], 4, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[5], 4, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[2], 8, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[3], 8, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[4], 6, 0);
                        lbl_8063D4F8->_116 = 16;
                        break;
                    case 0:
                    case 4:
                    case 5:
                    case 6:
                    case 7:
                    case 8:
                    case 9: break;
                }
            }
            break;
        case 0xD:
            if (VideoAccess::getTime() - lbl_8063D4F8->_100 >= 0.25) {
                if (lbl_8063D4F8->_108_26_25 == 1) {
                    lbl_8063D4F8->_108_28_27 = (lbl_8063D4F8->_108_28_27 - 1);
                } else {
                    lbl_8063D4F8->_108_28_27 = (lbl_8063D4F8->_108_28_27 + 1);
                }
                lbl_8063D4F8->_108_26_25 = 0;
                lbl_8063D4F8->_0fc = 6;
                if (lbl_8063D4F8->_108_31_29 <= 2 || lbl_8063D4F8->_108_22) {
                    fn_800599C8(2, 0, 0, 0, 3, 0);
                    fn_800599C8(3, 2, 0, 0, 1, 0);
                    fn_800599C8(1, 3, 14, 0, 0, 0);
                    fn_800599C8(14, 0, 0, 1, 0, 0);
                } else if (lbl_8063D4F8->_108_28_27 < 2) {
                    fn_800599C8(2, 0, 10, 0, 3, 0);
                    fn_800599C8(3, 2, 12, 0, 1, 0);
                    fn_800599C8(1, 3, 16, 0, 0, 0);
                    fn_800599C8(10, 0, 0, 2, 11, 0);
                    fn_800599C8(11, 10, 0, 2, 12, 0);
                    fn_800599C8(12, 11, 0, 3, 13, 0);
                    fn_800599C8(13, 12, 0, 3, 14, 0);
                    fn_800599C8(14, 13, 0, 15, 0, 0);
                    fn_800599C8(15, 13, 14, 16, 0, 0);
                    fn_800599C8(16, 13, 15, 1, 0, 0);
                } else {
                    fn_800599C8(2, 0, 10, 0, 3, 0);
                    fn_800599C8(3, 2, 12, 0, 1, 0);
                    fn_800599C8(1, 3, 16, 0, 0, 0);
                    fn_800599C8(10, 0, 0, 2, 11, 0);
                    fn_800599C8(11, 10, 0, 2, 12, 0);
                    fn_800599C8(12, 11, 0, 3, 14, 0);
                    fn_800599C8(14, 12, 0, 15, 0, 0);
                    fn_800599C8(15, 12, 14, 16, 0, 0);
                    fn_800599C8(16, 12, 15, 1, 0, 0);
                }
            }
            break;
        case 0x9:
            if (fn_80253DD0(lbl_8063D4F8->_040[2]) == 3) {
                fn_80253DB0(lbl_8063D4F8->_040[2], 9, 0);
                fn_80253DB0(lbl_8063D4F8->_040[8], 7, 0);
                fn_80253DB0(lbl_8063D4F8->_040[5], 5, 0);
                fn_80253DF0(lbl_8063D4F8->_040[3], 8, 0);
                fn_80253DF0(lbl_8063D4F8->_040[4], 8, 0);
                switch (lbl_8063D4F8->_108_24_23) {
                    case 0: lbl_8063D4F8->_0fc = 0x12; break;
                    case 1: lbl_8063D4F8->_0fc = 0x2B; break;
                    case 2: lbl_8063D4F8->_0fc = 0x21; break;
                    case 3: lbl_8063D4F8->_0fc = 0x26; break;
                }
            }
            break;
        case 0x21:
            if (fn_80253DD0(lbl_8063D4F8->_040[2]) == 3) {
                lbl_8063D4F8->_0fc = 0x22;
                lbl_8063D4F8->_114 = 0x3073;
                fn_80253DF0(lbl_8063D4F8->_040[2], 8, 0);
                fn_80253DF0(lbl_8063D4F8->_040[8], 8, 0);
                fn_80253DF0(lbl_8063D4F8->_040[5], 8, 0);
                fn_80253DF0(lbl_8063D4F8->_040[9], 8, 1);
                fn_80253DB0(lbl_8063D4F8->_040[9], 8, 0);
                fn_80253DF0(lbl_8063D4F8->_040[12], 8, 1);
                fn_80253DB0(lbl_8063D4F8->_040[12], 6, 0);
                lbl_8063EE98[0] = rules->_008a._0a;
            }
            break;
        case 0x22:
            if (fn_80253DD0(lbl_8063D4F8->_040[12]) == 3) {
                fn_800598F8(0, 0);
                fn_800599C8(1, 0, 21, 0, 0, 0);
                fn_800599C8(10, 0, 0, 11, 12, 0);
                fn_800599C8(11, 0, 10, 0, 13, 0);
                fn_800599C8(12, 10, 0, 13, 20, 0);
                fn_800599C8(13, 11, 12, 0, 21, 0);
                fn_800599C8(20, 12, 0, 21, 0, 0);
                fn_800599C8(21, 13, 20, 1, 0, 0);
                lbl_8063D4F8->_0fc = 0x23;
                lbl_8063D4F8->_116 = 20;
            }
            break;
        case 0x23:
            lbl_8063D4F8->_10c = fn_80059A6C(0x2D, lbl_8063D4F8->_116, 0, 1);
            lbl_8063D4F8->_110 = lbl_8063D4F8->_10c & 0xFFFF;
            if (lbl_8063D4F8->_10c & 0x80000000) {
                switch (lbl_8063D4F8->_110) {
                    case 1:
                    case 0xFFFF:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 1, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[12], 4, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[9], 6, 0);
                        lbl_8063D4F8->_0fc = 0x24;
                        lbl_8063D4F8->_116 = 1;
                        fn_8005A4CC(2);
                        break;
                    case 10:
                        if (rules->_008a._0a == 0) {
                            fn_8000B170(0x222, 0, 1.0f);
                        } else {
                            if (rules->_008a._0a + 10 <= 99) {
                                rules->_008a._0a += 10;
                                fn_8000B170(0x223, 0, 1.0f);
                            } else {
                                fn_8000B170(0x222, 0, 1.0f);
                            }
                        }
                        break;
                    case 11:
                        if (rules->_008a._0a == 0) {
                            fn_8000B170(0x222, 0, 1.0f);
                        } else {
                            if (rules->_008a._0a + 1 <= 99) {
                                rules->_008a._0a++;
                                fn_8000B170(0x223, 0, 1.0f);
                            } else {
                                fn_8000B170(0x222, 0, 1.0f);
                            }
                        }
                        break;
                    case 12: {
                        u8 tens = rules->_008a._0a / 10;
                        if (rules->_008a._0a - 10 > 0) {
                            rules->_008a._0a -= 10;
                            fn_8000B170(0x223, 0, 1.0f);
                        } else if (rules->_008a._0a == 1) {
                            fn_8000B170(0x222, 0, 1.0f);
                        } else if (tens == 1 && rules->_008a._0a - 10 == 0) {
                            rules->_008a._0a = 1;
                            fn_8000B170(0x223, 0, 1.0f);
                        } else {
                            fn_8000B170(0x222, 0, 1.0f);
                        }
                        break;
                    }
                    case 13:
                        if (rules->_008a._0a - 1 > 0) {
                            rules->_008a._0a--;
                            fn_8000B170(0x223, 0, 1.0f);
                        } else {
                            fn_8000B170(0x222, 0, 1.0f);
                        }
                        break;
                    case 20:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[12], 4, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[9], 1, 0);
                        lbl_8063D4F8->_116 = 20;
                        lbl_8063D4F8->_0fc = 0x24;
                        fn_8005A4CC(1);
                        break;
                    case 21:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[12], 4, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[9], 3, 0);
                        lbl_8063D4F8->_116 = 21;
                        if (rules->_008a._0a == 0) {
                            rules->_008a._0a = 20;
                        } else {
                            rules->_008a._0a = 0;
                        }
                        fn_8005A4CC(1);
                        break;
                }
            } else {
                switch (lbl_8063D4F8->_110) {
                    case 1:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 0, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[12], 4, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[9], 6, 0);
                        lbl_8063D4F8->_116 = 1;
                        break;
                    case 10:
                    case 11:
                    case 12:
                    case 13:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[12], (u16)(lbl_8063D4F8->_110 - 10), 0);
                        fn_80253DB0(lbl_8063D4F8->_040[9], 6, 0);
                        lbl_8063D4F8->_116 = (lbl_8063D4F8->_110 - 10);
                        break;
                    case 20:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[12], 4, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[9], 0, 0);
                        lbl_8063D4F8->_116 = 20;
                        break;
                    case 21:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[12], 4, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[9], 2, 0);
                        lbl_8063D4F8->_116 = 21;
                        break;
                }
            }
            break;
        case 0x24:
            if (fn_80253DD0(lbl_8063D4F8->_040[6]) == 3 || fn_80253DE0(lbl_8063D4F8->_040[6]) == 4) {
                if (fn_80253DD0(lbl_8063D4F8->_040[9]) == 3 || fn_80253DE0(lbl_8063D4F8->_040[9]) == 6) {
                    lbl_8063D4F8->_0fc = 0x2F;
                    fn_80253DB0(lbl_8063D4F8->_040[12], 5, 0);
                    fn_80253DB0(lbl_8063D4F8->_040[9], 7, 0);
                    if (lbl_8063D4F8->_116 != 20) {
                        rules->_008a._0a = lbl_8063EE98[0];
                    }
                }
            }
            break;
        case 0x26:
            if (fn_80253DD0(lbl_8063D4F8->_040[2]) == 3) {
                lbl_8063D4F8->_0fc = 0x27;
                lbl_8063D4F8->_114 = 0x3074;
                fn_80253DF0(lbl_8063D4F8->_040[2], 8, 0);
                fn_80253DF0(lbl_8063D4F8->_040[8], 8, 0);
                fn_80253DF0(lbl_8063D4F8->_040[5], 8, 0);
                fn_80253DF0(lbl_8063D4F8->_040[9], 8, 1);
                fn_80253DB0(lbl_8063D4F8->_040[9], 8, 0);
                fn_80253DF0(lbl_8063D4F8->_040[12], 8, 1);
                fn_80253DB0(lbl_8063D4F8->_040[12], 6, 0);
                lbl_8063EE98[0] = rules->_008a._08;
            }
            break;
        case 0x27:
            if (fn_80253DD0(lbl_8063D4F8->_040[12]) == 3) {
                fn_800598F8(0, 0);
                fn_800599C8(1, 0, 21, 0, 0, 0);
                fn_800599C8(10, 0, 0, 11, 12, 0);
                fn_800599C8(11, 0, 10, 0, 13, 0);
                fn_800599C8(12, 10, 0, 13, 20, 0);
                fn_800599C8(13, 11, 12, 0, 21, 0);
                fn_800599C8(20, 12, 0, 21, 0, 0);
                fn_800599C8(21, 13, 20, 1, 0, 0);
                lbl_8063D4F8->_0fc = 0x28;
                lbl_8063D4F8->_116 = 20;
            }
            break;
        case 0x28:
            lbl_8063D4F8->_10c = fn_80059A6C(0x2D, lbl_8063D4F8->_116, 0, 1);
            lbl_8063D4F8->_110 = lbl_8063D4F8->_10c & 0xFFFF;
            if (lbl_8063D4F8->_10c & 0x80000000) {
                switch (lbl_8063D4F8->_110) {
                    case 1:
                    case 0xFFFF:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 1, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[12], 4, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[9], 6, 0);
                        lbl_8063D4F8->_0fc = 0x29;
                        lbl_8063D4F8->_116 = 1;
                        fn_8005A4CC(2);
                        break;
                    case 10:
                        if (rules->_008a._08 == 0) {
                            fn_8000B170(0x222, 0, 1.0f);
                        } else {
                            if (rules->_008a._08 + 10 <= 99) {
                                rules->_008a._08 += 10;
                                fn_8000B170(0x223, 0, 1.0f);
                            } else {
                                fn_8000B170(0x222, 0, 1.0f);
                            }
                        }
                        break;
                    case 11:
                        if (rules->_008a._08 == 0) {
                            fn_8000B170(0x222, 0, 1.0f);
                        } else {
                            if (rules->_008a._08 + 1 <= 99) {
                                rules->_008a._08++;
                                fn_8000B170(0x223, 0, 1.0f);
                            } else {
                                fn_8000B170(0x222, 0, 1.0f);
                            }
                        }
                        break;
                    case 12:
                        if (rules->_008a._08 - 10 >= 20) {
                            rules->_008a._08 -= 10;
                            fn_8000B170(0x223, 0, 1.0f);
                        } else {
                            fn_8000B170(0x222, 0, 1.0f);
                        }
                        break;
                    case 13:
                        if (rules->_008a._08 - 1 >= 20) {
                            rules->_008a._08--;
                            fn_8000B170(0x223, 0, 1.0f);
                        } else {
                            fn_8000B170(0x222, 0, 1.0f);
                        }
                        break;
                    case 20:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[12], 4, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[9], 1, 0);
                        lbl_8063D4F8->_116 = 20;
                        lbl_8063D4F8->_0fc = 0x29;
                        fn_8005A4CC(1);
                        break;
                    case 21:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[12], 4, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[9], 3, 0);
                        lbl_8063D4F8->_116 = 21;
                        if (rules->_008a._08 == 0) {
                            rules->_008a._08 = 60;
                        } else {
                            rules->_008a._08 = 0;
                        }
                        fn_8005A4CC(1);
                        break;
                }
            } else {
                switch (lbl_8063D4F8->_110) {
                    case 1:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 0, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[12], 4, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[9], 6, 0);
                        lbl_8063D4F8->_116 = 1;
                        break;
                    case 10:
                    case 11:
                    case 12:
                    case 13:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[12], (u16)(lbl_8063D4F8->_110 - 10), 0);
                        fn_80253DB0(lbl_8063D4F8->_040[9], 6, 0);
                        lbl_8063D4F8->_116 = (lbl_8063D4F8->_110 - 10);
                        break;
                    case 20:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[12], 4, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[9], 0, 0);
                        lbl_8063D4F8->_116 = 20;
                        break;
                    case 21:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[12], 4, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[9], 2, 0);
                        lbl_8063D4F8->_116 = 21;
                        break;
                }
            }
            break;
        case 0x29:
            if (fn_80253DD0(lbl_8063D4F8->_040[6]) == 3 || fn_80253DE0(lbl_8063D4F8->_040[6]) == 4) {
                if (fn_80253DD0(lbl_8063D4F8->_040[9]) == 3 || fn_80253DE0(lbl_8063D4F8->_040[9]) == 6) {
                    lbl_8063D4F8->_0fc = 0x2F;
                    fn_80253DB0(lbl_8063D4F8->_040[12], 5, 0);
                    fn_80253DB0(lbl_8063D4F8->_040[9], 7, 0);
                    if (lbl_8063D4F8->_116 != 20) {
                        rules->_008a._08 = lbl_8063EE98[0];
                    }
                }
            }
            break;
        case 0x2B:
            if (fn_80253DD0(lbl_8063D4F8->_040[2]) == 3) {
                lbl_8063D4F8->_0fc = 0x2C;
                lbl_8063D4F8->_114 = 0x3075;
                fn_80253DF0(lbl_8063D4F8->_040[2], 8, 0);
                fn_80253DF0(lbl_8063D4F8->_040[8], 8, 0);
                fn_80253DF0(lbl_8063D4F8->_040[5], 8, 0);
                fn_80253DF0(lbl_8063D4F8->_040[9], 8, 1);
                fn_80253DB0(lbl_8063D4F8->_040[9], 8, 0);
                fn_80253DF0(lbl_8063D4F8->_040[13], 8, 1);
                fn_80253DB0(lbl_8063D4F8->_040[13], 4, 0);
                lbl_8063EE98[0] = rules->_008a._06;
            }
            break;
        case 0x2C:
            if (fn_80253DD0(lbl_8063D4F8->_040[13]) == 3) {
                fn_800598F8(0, 0);
                fn_800599C8(1, 0, 21, 0, 0, 0);
                fn_800599C8(10, 0, 0, 0, 11, 0);
                fn_800599C8(11, 10, 0, 0, 20, 0);
                fn_800599C8(20, 10, 0, 21, 0, 0);
                fn_800599C8(21, 11, 20, 1, 0, 0);
                lbl_8063D4F8->_0fc = 0x2D;
                lbl_8063D4F8->_116 = 20;
            }
            break;
        case 0x2D:
            lbl_8063D4F8->_10c = fn_80059A6C(0x2D, lbl_8063D4F8->_116, 0, 1);
            lbl_8063D4F8->_110 = lbl_8063D4F8->_10c & 0xFFFF;
            if (lbl_8063D4F8->_10c & 0x80000000) {
                switch (lbl_8063D4F8->_110) {
                    case 1:
                    case 0xFFFF:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 1, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[13], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[9], 6, 0);
                        lbl_8063D4F8->_0fc = 0x1A;
                        lbl_8063D4F8->_116 = 1;
                        lbl_8063D4F8->_0fc = 0x2E;
                        fn_8005A4CC(2);
                        break;
                    case 10: {
                        u8 count = rules->_008a._06 % 10;
                        if (count != 0 && count < 6) {
                            rules->_008a._06++;
                            fn_8000B170(0x223, 0, 1.0f);
                        } else {
                            fn_8000B170(0x222, 0, 1.0f);
                        }
                        break;
                    }
                    case 11: {
                        u8 count = rules->_008a._06 % 10;
                        if (count > 1) {
                            rules->_008a._06--;
                            fn_8000B170(0x223, 0, 1.0f);
                        } else {
                            fn_8000B170(0x222, 0, 1.0f);
                        }
                        break;
                    }
                    case 20:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[13], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[9], 1, 0);
                        lbl_8063D4F8->_116 = 20;
                        lbl_8063D4F8->_0fc = 0x2E;
                        fn_8005A4CC(1);
                        break;
                    case 21:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[13], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[9], 3, 0);
                        lbl_8063D4F8->_116 = 21;
                        if (rules->_008a._06 == 0) {
                            rules->_008a._06 = 6;
                        } else {
                            rules->_008a._06 = 0;
                        }
                        fn_8005A4CC(1);
                        break;
                }
            } else {
                switch (lbl_8063D4F8->_110) {
                    case 1:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 0, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[13], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[9], 6, 0);
                        lbl_8063D4F8->_116 = 1;
                        break;
                    case 10:
                    case 11:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[13], (u16)(lbl_8063D4F8->_110 - 10), 0);
                        fn_80253DB0(lbl_8063D4F8->_040[9], 6, 0);
                        lbl_8063D4F8->_116 = (lbl_8063D4F8->_110 - 10);
                        break;
                    case 20:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[13], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[9], 0, 0);
                        lbl_8063D4F8->_116 = 20;
                        break;
                    case 21:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[13], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[9], 2, 0);
                        lbl_8063D4F8->_116 = 21;
                        break;
                }
            }
            break;
        case 0x2E:
            if (fn_80253DD0(lbl_8063D4F8->_040[6]) == 3 || fn_80253DE0(lbl_8063D4F8->_040[6]) == 4) {
                if (fn_80253DD0(lbl_8063D4F8->_040[9]) == 3 || fn_80253DE0(lbl_8063D4F8->_040[9]) == 6) {
                    lbl_8063D4F8->_0fc = 0x2F;
                    fn_80253DB0(lbl_8063D4F8->_040[13], 3, 0);
                    fn_80253DB0(lbl_8063D4F8->_040[9], 7, 0);
                    if (lbl_8063D4F8->_116 != 20) {
                        rules->_008a._06 = lbl_8063EE98[0];
                    }
                }
            }
            break;
        case 0x2F:
            if (fn_80253DD0(lbl_8063D4F8->_040[2]) == 3) {
                lbl_8063D4F8->_0fc = 5;
                fn_80253DF0(lbl_8063D4F8->_040[13], 8, 0);
                fn_80253DF0(lbl_8063D4F8->_040[12], 8, 0);
                fn_80253DF0(lbl_8063D4F8->_040[9], 8, 0);
                fn_80253DF0(lbl_8063D4F8->_040[2], 8, 1);
                fn_80253DF0(lbl_8063D4F8->_040[3], 8, 1);
                fn_80253DF0(lbl_8063D4F8->_040[4], 8, 1);
                fn_80253DF0(lbl_8063D4F8->_040[8], 8, 1);
                fn_80253DF0(lbl_8063D4F8->_040[5], 8, 1);
                fn_80253DF0(lbl_8063D4F8->_040[6], 8, 1);
                fn_80253DF0(lbl_8063D4F8->_040[7], 8, 1);
                fn_80253DB0(lbl_8063D4F8->_040[2], 10, 0);
                fn_80253DB0(lbl_8063D4F8->_040[3], 10, 0);
                fn_80253DB0(lbl_8063D4F8->_040[4], 8, 0);
                fn_80253DB0(lbl_8063D4F8->_040[8], 8, 0);
                fn_80253DB0(lbl_8063D4F8->_040[5], 6, 0);
                fn_80253DB0(lbl_8063D4F8->_040[6], 4, 0);
                fn_80253DB0(lbl_8063D4F8->_040[7], 2, 0);
                lbl_8063D4F8->_114 = 0x306F;
                fn_8015C308(0xE, lbl_8063D4F8->_09c);
            }
            break;
        case 0x12:
            if (fn_80253DD0(lbl_8063D4F8->_040[2]) == 3) {
                lbl_8063D4F8->_0fc = 0x13;
                fn_80253DF0(lbl_8063D4F8->_040[2], 8, 0);
                fn_80253DF0(lbl_8063D4F8->_040[8], 8, 0);
                fn_80253DF0(lbl_8063D4F8->_040[5], 8, 0);
                fn_80253DF0(lbl_8063D4F8->_040[0], 8, 1);
                fn_80253DB0(lbl_8063D4F8->_040[0], 8, 0);
                lbl_8063D4F8->_114 = 0x3070;
                lbl_8063EE98[3] = rules->_008a._0c_7;
            }
            break;
        case 0x13:
            if (fn_80253DD0(lbl_8063D4F8->_040[0]) == 3) {
                fn_800598F8(0, 0);
                fn_800599C8(1, 4, 0, 0, 0, 0);
                fn_800599C8(2, 0, 0, 3, 1, 0);
                fn_800599C8(3, 0, 2, 4, 1, 0);
                fn_800599C8(4, 0, 3, 0, 1, 0);
                lbl_8063D4F8->_0fc = 0x14;
                lbl_8063D4F8->_116 = 2;
            }
            break;
        case 0x14:
            lbl_8063D4F8->_10c = fn_80059A6C(0x2D, lbl_8063D4F8->_116, 0, 1);
            lbl_8063D4F8->_110 = lbl_8063D4F8->_10c & 0xFFFF;
            if (lbl_8063D4F8->_10c & 0x80000000) {
                switch (lbl_8063D4F8->_110) {
                    case 1:
                    case 0xFFFF:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 1, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[0], 6, 0);
                        lbl_8063D4F8->_0fc = 0x15;
                        lbl_8063D4F8->_116 = 1;
                        fn_8005A4CC(2);
                        break;
                    case 2:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[0], 1, 0);
                        lbl_8063D4F8->_116 = 2;
                        lbl_8063D4F8->_0fc = 0x15;
                        fn_8005A4CC(1);
                        break;
                    case 3:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[0], 3, 0);
                        lbl_8063D4F8->_116 = 3;
                        lbl_8063D4F8->_0fc = 0x15;
                        fn_8005A4CC(1);
                        break;
                    case 4:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[0], 5, 0);
                        lbl_8063D4F8->_116 = 4;
                        lbl_8063D4F8->_0fc = 0x15;
                        fn_8005A4CC(1);
                        break;
                }
            } else {
                switch (lbl_8063D4F8->_110) {
                    case 1:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 0, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[0], 6, 0);
                        lbl_8063D4F8->_116 = 1;
                        break;
                    case 2:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[0], 0, 0);
                        lbl_8063D4F8->_116 = 2;
                        break;
                    case 3:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[0], 2, 0);
                        lbl_8063D4F8->_116 = 3;
                        break;
                    case 4:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[0], 4, 0);
                        lbl_8063D4F8->_116 = 4;
                        break;
                }
            }
            break;
        case 0x15:
            if (fn_80253DD0(lbl_8063D4F8->_040[6]) == 3 || fn_80253DE0(lbl_8063D4F8->_040[6]) == 4) {
                if (fn_80253DD0(lbl_8063D4F8->_040[0]) == 3 || fn_80253DE0(lbl_8063D4F8->_040[0]) == 6) {
                    fn_80253DB0(lbl_8063D4F8->_040[0], 7, 0);
                    lbl_8063D4F8->_0fc = 0x16;
                    switch (lbl_8063D4F8->_116) {
                        case 1: rules->_008a._0c_7 = lbl_8063EE98[3]; break;
                        case 2:
                            rules->_008a._0c_7 = 2;
                            rules->_008a._00 = lbl_8063CE34._5c.fn_803978DC(1);
                            rules->_008a._02 = lbl_8063CE34._5c.fn_80397910(1);
                            rules->_008a._04 = lbl_8063CE34._5c.fn_80397944(1);
                            break;
                        case 3:
                            rules->_008a._0c_7 = 1;
                            rules->_008a._00 = lbl_8063CE34._5c.fn_803978DC(0);
                            rules->_008a._02 = lbl_8063CE34._5c.fn_80397910(0);
                            rules->_008a._04 = lbl_8063CE34._5c.fn_80397944(0);
                            break;
                        case 4:
                            rules->_008a._0c_7 = 3;
                            lbl_8063D4F8->_0fc = 0x17;
                            break;
                    }
                }
            }
            break;
        case 0x16:
            if (fn_80253DD0(lbl_8063D4F8->_040[0]) == 3) {
                fn_80253DF0(lbl_8063D4F8->_040[0], 8, 0);
                fn_80253DF0(lbl_8063D4F8->_040[2], 8, 1);
                fn_80253DF0(lbl_8063D4F8->_040[3], 8, 1);
                fn_80253DF0(lbl_8063D4F8->_040[4], 8, 1);
                fn_80253DF0(lbl_8063D4F8->_040[8], 8, 1);
                fn_80253DF0(lbl_8063D4F8->_040[5], 8, 1);
                fn_80253DB0(lbl_8063D4F8->_040[2], 10, 0);
                fn_80253DB0(lbl_8063D4F8->_040[3], 10, 0);
                fn_80253DB0(lbl_8063D4F8->_040[4], 8, 0);
                fn_80253DB0(lbl_8063D4F8->_040[8], 8, 0);
                fn_80253DB0(lbl_8063D4F8->_040[5], 6, 0);
                lbl_8063D4F8->_0fc = 5;
                lbl_8063D4F8->_114 = 0x306F;
                fn_8015C308(0xE, lbl_8063D4F8->_09c);
            }
            break;
        case 0x17:
            if (fn_80253DD0(lbl_8063D4F8->_040[0]) == 3) {
                fn_80253DF0(lbl_8063D4F8->_040[0], 8, 0);
                lbl_8063D4F8->_114 = 0x3071;
                fn_80253DF0(lbl_8063D4F8->_040[9], 8, 1);
                fn_80253DF0(lbl_8063D4F8->_040[10], 8, 1);
                fn_80253DB0(lbl_8063D4F8->_040[9], 8, 0);
                fn_80253DB0(lbl_8063D4F8->_040[10], 14, 0);
                lbl_8063D4F8->_0fc = 0x18;
                lbl_8063EE98[0] = rules->_008a._00;
                lbl_8063EE98[1] = rules->_008a._02;
            }
            break;
        case 0x18:
            if (fn_80253DD0(lbl_8063D4F8->_040[9]) == 3) {
                fn_800598F8(0, 0);
                fn_800599C8(1, 21, 22, 0, 0, 0);
                fn_800599C8(10, 0, 0, 11, 16, 0);
                fn_800599C8(11, 0, 10, 12, 17, 0);
                fn_800599C8(12, 0, 11, 13, 18, 0);
                fn_800599C8(13, 0, 12, 14, 19, 0);
                fn_800599C8(14, 0, 13, 15, 20, 0);
                fn_800599C8(15, 0, 14, 0, 21, 0);
                fn_800599C8(16, 10, 0, 17, 22, 0);
                fn_800599C8(17, 11, 16, 18, 22, 0);
                fn_800599C8(18, 12, 17, 19, 22, 0);
                fn_800599C8(19, 13, 18, 20, 22, 0);
                fn_800599C8(20, 14, 19, 21, 22, 0);
                fn_800599C8(21, 15, 20, 0, 22, 0);
                fn_800599C8(22, 21, 0, 1, 0, 0);
                lbl_8063D4F8->_0fc = 0x19;
                lbl_8063D4F8->_116 = 22;
            }
            break;
        case 0x19:
            lbl_8063D4F8->_10c = fn_80059A6C(0x2D, lbl_8063D4F8->_116, 0, 1);
            lbl_8063D4F8->_110 = lbl_8063D4F8->_10c & 0xFFFF;
            if (lbl_8063D4F8->_10c & 0x80000000) {
                switch (lbl_8063D4F8->_110) {
                    case 1:
                    case 0xFFFF:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 1, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[10], 12, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[9], 6, 0);
                        lbl_8063D4F8->_0fc = 0x1A;
                        lbl_8063D4F8->_116 = 1;
                        fn_8005A4CC(2);
                        break;
                    case 10: {
                        u8 hundreds = rules->_008a._00 / 100;
                        if (hundreds == 0) {
                            rules->_008a._00 = 100;
                        } else {
                            fn_8000B170(0x222, 0, 1.0f);
                            break;
                        }
                        if (rules->_008a._02 < rules->_008a._00) {
                            rules->_008a._02 = rules->_008a._00;
                        }
                        fn_8000B170(0x223, 0, 1.0f);
                        break;
                    }
                    case 11: {
                        u8 tens = rules->_008a._00 % 100 / 10;
                        if (rules->_008a._00 + 10 <= 100) {
                            rules->_008a._00 += 10;
                        } else if (tens == 9 && rules->_008a._00 + 10 > 100) {
                            rules->_008a._00 = 100;
                        } else {
                            fn_8000B170(0x222, 0, 1.0f);
                            break;
                        }
                        if (rules->_008a._02 < rules->_008a._00) {
                            rules->_008a._02 = rules->_008a._00;
                        }
                        fn_8000B170(0x223, 0, 1.0f);
                        break;
                    }
                    case 12:
                        if (rules->_008a._00 + 1 <= 100) {
                            rules->_008a._00++;
                        } else {
                            fn_8000B170(0x222, 0, 1.0f);
                            break;
                        }
                        if (rules->_008a._02 < rules->_008a._00) {
                            rules->_008a._02 = rules->_008a._00;
                        }
                        fn_8000B170(0x223, 0, 1.0f);
                        break;
                    case 13: {
                        u8 hundreds = rules->_008a._02 / 100;
                        if (hundreds == 0) {
                            rules->_008a._02 = 100;
                        } else {
                            fn_8000B170(0x222, 0, 1.0f);
                            break;
                        }
                        fn_8000B170(0x223, 0, 1.0f);
                        break;
                    }
                    case 14: {
                        u8 tens = rules->_008a._02 % 100 / 10;
                        if (rules->_008a._02 + 10 <= 100) {
                            rules->_008a._02 += 10;
                        } else if (tens == 9 && rules->_008a._02 + 10 > 100) {
                            rules->_008a._02 = 100;
                        } else {
                            fn_8000B170(0x222, 0, 1.0f);
                            break;
                        }
                        fn_8000B170(0x223, 0, 1.0f);
                        break;
                    }
                    case 15:
                        if (rules->_008a._02 + 1 <= 100) {
                            rules->_008a._02++;
                        } else {
                            fn_8000B170(0x222, 0, 1.0f);
                            break;
                        }
                        fn_8000B170(0x223, 0, 1.0f);
                        break;
                    case 16: {
                        u8 hundreds = rules->_008a._00 / 100;
                        if (hundreds == 1) {
                            rules->_008a._00 = 1;
                            fn_8000B170(0x223, 0, 1.0f);
                        } else {
                            fn_8000B170(0x222, 0, 1.0f);
                        }
                        break;
                    }
                    case 17:
                        if (rules->_008a._00 - 10 > 0) {
                            rules->_008a._00 -= 10;
                            fn_8000B170(0x223, 0, 1.0f);
                        } else if (rules->_008a._00 - 10 == 0) {
                            rules->_008a._00 = 1;
                            fn_8000B170(0x223, 0, 1.0f);
                        } else {
                            fn_8000B170(0x222, 0, 1.0f);
                        }
                        break;
                    case 18:
                        if (rules->_008a._00 - 1 >= 1) {
                            rules->_008a._00--;
                            fn_8000B170(0x223, 0, 1.0f);
                        } else {
                            fn_8000B170(0x222, 0, 1.0f);
                        }
                        break;
                    case 19: {
                        u8 hundreds = rules->_008a._02 / 100;
                        if (hundreds == 1) {
                            rules->_008a._02 = 1;
                            fn_8000B170(0x223, 0, 1.0f);
                        } else {
                            fn_8000B170(0x222, 0, 1.0f);
                            break;
                        }
                        if (rules->_008a._02 < rules->_008a._00) {
                            rules->_008a._00 = rules->_008a._02;
                        }
                        break;
                    }
                    case 20:
                        if (rules->_008a._02 - 10 > 0) {
                            rules->_008a._02 -= 10;
                        } else if (rules->_008a._02 == 10) {
                            rules->_008a._02 = 1;
                        } else {
                            fn_8000B170(0x222, 0, 1.0f);
                            break;
                        }
                        if (rules->_008a._02 < rules->_008a._00) {
                            rules->_008a._00 = rules->_008a._02;
                        }
                        fn_8000B170(0x223, 0, 1.0f);
                        break;
                    case 21:
                        if (rules->_008a._02 - 1 >= 1) {
                            rules->_008a._02--;
                        } else {
                            fn_8000B170(0x222, 0, 1.0f);
                            break;
                        }
                        if (rules->_008a._02 < rules->_008a._00) {
                            rules->_008a._00 = rules->_008a._02;
                        }
                        fn_8000B170(0x223, 0, 1.0f);
                        break;
                    case 22:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[10], 12, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[9], 5, 0);
                        lbl_8063D4F8->_116 = 22;
                        lbl_8063D4F8->_0fc = 0x1A;
                        fn_8005A4CC(1);
                        break;
                }
            } else {
                switch (lbl_8063D4F8->_110) {
                    case 1:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 0, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[10], 12, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[9], 6, 0);
                        lbl_8063D4F8->_116 = 1;
                        break;
                    case 10:
                    case 11:
                    case 12:
                    case 13:
                    case 14:
                    case 15:
                    case 16:
                    case 17:
                    case 18:
                    case 19:
                    case 20:
                    case 21:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[10], (u16)(lbl_8063D4F8->_110 - 10), 0);
                        fn_80253DB0(lbl_8063D4F8->_040[9], 6, 0);
                        lbl_8063D4F8->_116 = (lbl_8063D4F8->_110 - 10);
                        break;
                    case 22:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[10], 12, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[9], 4, 0);
                        lbl_8063D4F8->_116 = 22;
                        break;
                }
            }
            break;
        case 0x1A:
            if (fn_80253DD0(lbl_8063D4F8->_040[6]) == 3 || fn_80253DE0(lbl_8063D4F8->_040[6]) == 4) {
                if (fn_80253DD0(lbl_8063D4F8->_040[10]) == 3 || fn_80253DE0(lbl_8063D4F8->_040[10]) == 5) {
                    fn_80253DB0(lbl_8063D4F8->_040[10], 13, 0);
                    if (lbl_8063D4F8->_116 != 22) {
                        fn_80253DB0(lbl_8063D4F8->_040[9], 7, 0);
                    }
                    lbl_8063D4F8->_0fc = 0x1B;
                }
            }
            break;
        case 0x1B:
            if (fn_80253DD0(lbl_8063D4F8->_040[10]) == 3) {
                fn_80253DF0(lbl_8063D4F8->_040[10], 8, 0);
                if (lbl_8063D4F8->_116 == 22) {
                    fn_80253DF0(lbl_8063D4F8->_040[11], 8, 1);
                    fn_80253DB0(lbl_8063D4F8->_040[11], 8, 0);
                    lbl_8063D4F8->_114 = 0x3072;
                    lbl_8063D4F8->_0fc = 0x1D;
                    lbl_8063EE98[2] = rules->_008a._04;
                    rules->_008a._04 = (rules->_008a._02 * 6);
                } else {
                    fn_80253DF0(lbl_8063D4F8->_040[9], 8, 0);
                    lbl_8063D4F8->_0fc = 0x13;
                    fn_80253DF0(lbl_8063D4F8->_040[0], 8, 1);
                    fn_80253DB0(lbl_8063D4F8->_040[0], 8, 0);
                    lbl_8063D4F8->_114 = 0x3070;
                    rules->_008a._00 = lbl_8063EE98[0];
                    rules->_008a._02 = lbl_8063EE98[1];
                }
            }
            break;
        case 0x1D:
            if (fn_80253DD0(lbl_8063D4F8->_040[11]) == 3) {
                fn_800598F8(0, 0);
                fn_800599C8(1, 0, 22, 0, 0, 0);
                fn_800599C8(10, 0, 0, 11, 13, 0);
                fn_800599C8(11, 0, 10, 12, 14, 0);
                fn_800599C8(12, 0, 11, 13, 15, 0);
                fn_800599C8(13, 10, 12, 14, 22, 0);
                fn_800599C8(14, 11, 13, 15, 22, 0);
                fn_800599C8(15, 12, 14, 0, 22, 0);
                fn_800599C8(22, 14, 0, 1, 0, 0);
                lbl_8063D4F8->_0fc = 0x1E;
                lbl_8063D4F8->_116 = 22;
            }
            break;
        case 0x1E:
            lbl_8063D4F8->_10c = fn_80059A6C(0x2D, lbl_8063D4F8->_116, 0, 1);
            lbl_8063D4F8->_110 = lbl_8063D4F8->_10c & 0xFFFF;
            if (lbl_8063D4F8->_10c & 0x80000000) {
                u16 highest = rules->_008a._02 * 6;
                u16 lowest = rules->_008a._00 * 6;
                switch (lbl_8063D4F8->_110) {
                    case 1:
                    case 0xFFFF:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 1, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[11], 6, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[9], 6, 0);
                        lbl_8063D4F8->_0fc = 0x1F;
                        lbl_8063D4F8->_116 = 1;
                        fn_8005A4CC(2);
                        break;
                    case 10:
                        if (rules->_008a._04 + 100 <= highest) {
                            rules->_008a._04 += 100;
                        } else {
                            fn_8000B170(0x222, 0, 1.0f);
                            break;
                        }
                        fn_8000B170(0x223, 0, 1.0f);
                        break;
                    case 11:
                        if (rules->_008a._04 + 10 <= highest) {
                            rules->_008a._04 += 10;
                        } else {
                            fn_8000B170(0x222, 0, 1.0f);
                            break;
                        }
                        fn_8000B170(0x223, 0, 1.0f);
                        break;
                    case 12:
                        if (rules->_008a._04 + 1 <= highest) {
                            rules->_008a._04++;
                        } else {
                            fn_8000B170(0x222, 0, 1.0f);
                            break;
                        }
                        fn_8000B170(0x223, 0, 1.0f);
                        break;
                    case 13:
                        if (rules->_008a._04 - 100 >= lowest) {
                            rules->_008a._04 -= 100;
                        } else {
                            fn_8000B170(0x222, 0, 1.0f);
                            break;
                        }
                        fn_8000B170(0x223, 0, 1.0f);
                        break;
                    case 14:
                        if (rules->_008a._04 - 10 >= lowest) {
                            rules->_008a._04 -= 10;
                        } else {
                            fn_8000B170(0x222, 0, 1.0f);
                            break;
                        }
                        fn_8000B170(0x223, 0, 1.0f);
                        break;
                    case 15:
                        if (rules->_008a._04 - 1 >= lowest) {
                            rules->_008a._04--;
                        } else {
                            fn_8000B170(0x222, 0, 1.0f);
                            break;
                        }
                        fn_8000B170(0x223, 0, 1.0f);
                        break;
                    case 22:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[11], 6, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[9], 5, 0);
                        lbl_8063D4F8->_116 = 22;
                        lbl_8063D4F8->_0fc = 0x1F;
                        fn_8005A4CC(1);
                        break;
                }
            } else {
                switch (lbl_8063D4F8->_110) {
                    case 1:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 0, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[11], 6, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[9], 6, 0);
                        lbl_8063D4F8->_116 = 1;
                        break;
                    case 10:
                    case 11:
                    case 12:
                    case 13:
                    case 14:
                    case 15:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[11], (u16)(lbl_8063D4F8->_110 - 10), 0);
                        fn_80253DB0(lbl_8063D4F8->_040[9], 6, 0);
                        lbl_8063D4F8->_116 = (lbl_8063D4F8->_110 - 10);
                        break;
                    case 22:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[11], 6, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[9], 4, 0);
                        lbl_8063D4F8->_116 = 22;
                        break;
                }
            }
            break;
        case 0x1F:
            if (fn_80253DD0(lbl_8063D4F8->_040[6]) == 3 || fn_80253DE0(lbl_8063D4F8->_040[6]) == 4) {
                if (fn_80253DD0(lbl_8063D4F8->_040[9]) == 3 || fn_80253DE0(lbl_8063D4F8->_040[9]) == 5) {
                    fn_80253DB0(lbl_8063D4F8->_040[11], 7, 0);
                    if (lbl_8063D4F8->_116 == 22) {
                        fn_80253DB0(lbl_8063D4F8->_040[9], 7, 0);
                    }
                    lbl_8063D4F8->_0fc = 0x20;
                }
            }
            break;
        case 0x20:
            if (fn_80253DD0(lbl_8063D4F8->_040[11]) == 3) {
                fn_80253DF0(lbl_8063D4F8->_040[11], 8, 0);
                if (lbl_8063D4F8->_116 == 22) {
                    fn_80253DF0(lbl_8063D4F8->_040[9], 8, 0);
                    fn_80253DF0(lbl_8063D4F8->_040[2], 8, 1);
                    fn_80253DF0(lbl_8063D4F8->_040[3], 8, 1);
                    fn_80253DF0(lbl_8063D4F8->_040[4], 8, 1);
                    fn_80253DF0(lbl_8063D4F8->_040[8], 8, 1);
                    fn_80253DF0(lbl_8063D4F8->_040[5], 8, 1);
                    fn_80253DB0(lbl_8063D4F8->_040[2], 10, 0);
                    fn_80253DB0(lbl_8063D4F8->_040[3], 10, 0);
                    fn_80253DB0(lbl_8063D4F8->_040[4], 8, 0);
                    fn_80253DB0(lbl_8063D4F8->_040[8], 8, 0);
                    fn_80253DB0(lbl_8063D4F8->_040[5], 6, 0);
                    lbl_8063D4F8->_114 = 0x306F;
                    fn_8015C308(0xE, lbl_8063D4F8->_09c);
                    lbl_8063D4F8->_0fc = 5;
                } else {
                    fn_80253DF0(lbl_8063D4F8->_040[10], 8, 1);
                    fn_80253DB0(lbl_8063D4F8->_040[10], 14, 0);
                    lbl_8063D4F8->_114 = 0x3071;
                    lbl_8063D4F8->_0fc = 0x18;
                    rules->_008a._04 = lbl_8063EE98[2];
                }
            }
            break;
        case 0xF:
            if (fn_80253DD0(lbl_8063D4F8->_040[8]) == 3) {
                fn_80253DB0(lbl_8063D4F8->_040[2], 9, 0);
                fn_80253DB0(lbl_8063D4F8->_040[3], 9, 0);
                fn_80253DB0(lbl_8063D4F8->_040[4], 7, 0);
                fn_80253DB0(lbl_8063D4F8->_040[8], 7, 0);
                fn_80253DB0(lbl_8063D4F8->_040[5], 5, 0);
                fn_80253DB0(lbl_8063D4F8->_040[6], 3, 0);
                fn_80253DB0(lbl_8063D4F8->_040[7], 1, 0);
                lbl_8063D4F8->_0fc = 0x10;
            }
            break;
        case 0x10:
            if (fn_80253DD0(lbl_8063D4F8->_040[2]) == 3) {
                fn_80253DF0(lbl_8063D4F8->_040[2], 8, 0);
                fn_80253DF0(lbl_8063D4F8->_040[3], 8, 0);
                fn_80253DF0(lbl_8063D4F8->_040[4], 8, 0);
                fn_80253DF0(lbl_8063D4F8->_040[8], 8, 0);
                fn_80253DF0(lbl_8063D4F8->_040[5], 8, 0);
                fn_80253DF0(lbl_8063D4F8->_040[6], 8, 0);
                fn_80253DF0(lbl_8063D4F8->_040[7], 8, 0);
                fn_800AAE2C(0xE);
                lbl_8063D4F8->_0fc = 0x11;
            }
            break;
        case 0x11:
            if (!fn_800ABAE8()) {
                fn_80253DF0(lbl_8063D4F8->_040[2], 8, 1);
                fn_80253DF0(lbl_8063D4F8->_040[3], 8, 1);
                fn_80253DF0(lbl_8063D4F8->_040[4], 8, 1);
                fn_80253DF0(lbl_8063D4F8->_040[8], 8, 1);
                fn_80253DF0(lbl_8063D4F8->_040[5], 8, 1);
                fn_80253DF0(lbl_8063D4F8->_040[6], 8, 1);
                fn_80253DF0(lbl_8063D4F8->_040[7], 8, 1);
                fn_80253DB0(lbl_8063D4F8->_040[2], 10, 0);
                fn_80253DB0(lbl_8063D4F8->_040[3], 10, 0);
                fn_80253DB0(lbl_8063D4F8->_040[4], 8, 0);
                fn_80253DB0(lbl_8063D4F8->_040[8], 8, 0);
                fn_80253DB0(lbl_8063D4F8->_040[5], 6, 0);
                fn_80253DB0(lbl_8063D4F8->_040[6], 4, 0);
                fn_80253DB0(lbl_8063D4F8->_040[7], 2, 0);
                lbl_8063D4F8->_114 = 0x306F;
                fn_8015C308(0xE, lbl_8063D4F8->_09c);
                lbl_8063D4F8->_0fc = 5;
            }
            break;
        case 0x39:
            if ((lbl_8063D4F8->_108_21 == 0 && fn_80253DD0(lbl_8063D4F8->_040[8]) == 3) ||
                (lbl_8063D4F8->_108_21 == 1 && fn_80253DD0(lbl_8063D4F8->_040[6]) == 3)) {
                fn_80253DB0(lbl_8063D4F8->_040[2], 9, 0);
                fn_80253DB0(lbl_8063D4F8->_040[3], 9, 0);
                fn_80253DB0(lbl_8063D4F8->_040[4], 7, 0);
                fn_80253DB0(lbl_8063D4F8->_040[8], 7, 0);
                fn_80253DB0(lbl_8063D4F8->_040[5], 5, 0);
                fn_80253DB0(lbl_8063D4F8->_040[6], 3, 0);
                fn_80253DB0(lbl_8063D4F8->_040[7], 1, 0);
                lbl_8063D4F8->_0fc = 0x3A;
            }
            break;
        case 0x3A:
            if (fn_80253DD0(lbl_8063D4F8->_040[2]) == 3) {
                if (lbl_8063D4F8->_116 == 1) {
                    lbl_8063D4F8->_108_31_29 = 7;
                }
                lbl_8063D4F8->_0fc = 0x41;
            }
            break;
        case 0x30:
            if (fn_80253DD0(lbl_8063D4F8->_040[8]) == 3) {
                fn_80253DB0(lbl_8063D4F8->_040[2], 9, 0);
                fn_80253DB0(lbl_8063D4F8->_040[3], 9, 0);
                fn_80253DB0(lbl_8063D4F8->_040[4], 7, 0);
                fn_80253DB0(lbl_8063D4F8->_040[8], 7, 0);
                fn_80253DB0(lbl_8063D4F8->_040[5], 5, 0);
                fn_80253DB0(lbl_8063D4F8->_040[6], 3, 0);
                fn_80253DB0(lbl_8063D4F8->_040[7], 1, 0);
                lbl_8063D4F8->_0fc = 0x31;
            }
            break;
        case 0x31:
            if (fn_80253DD0(lbl_8063D4F8->_040[2]) == 3) {
                save = fn_8015F6E0();
                fn_80253DF0(lbl_8063D4F8->_040[2], 8, 0);
                fn_80253DF0(lbl_8063D4F8->_040[3], 8, 0);
                fn_80253DF0(lbl_8063D4F8->_040[4], 8, 0);
                fn_80253DF0(lbl_8063D4F8->_040[8], 8, 0);
                fn_80253DF0(lbl_8063D4F8->_040[5], 8, 0);
                fn_80253DF0(lbl_8063D4F8->_040[7], 8, 0);
                fn_80253DF0(lbl_8063D4F8->_040[6], 8, 0);
                switch (lbl_8063D4F8->_108_31_29) {
                    case 3:
                        memcpy(lbl_8063D4F8->_0b4[0], lbl_8063D4F8->_09c, sizeof(lbl_8063D4F8->_0b4[0]));
                        lbl_8063D4F8->_060[0] = rules->_008a;
                        break;
                    case 4:
                        memcpy(lbl_8063D4F8->_0b4[1], lbl_8063D4F8->_09c, sizeof(lbl_8063D4F8->_0b4[1]));
                        lbl_8063D4F8->_060[1] = rules->_008a;
                        break;
                    case 5:
                        memcpy(lbl_8063D4F8->_0b4[2], lbl_8063D4F8->_09c, sizeof(lbl_8063D4F8->_0b4[2]));
                        lbl_8063D4F8->_060[2] = rules->_008a;
                        break;
                }
                u8 i;
                for (i = 0; i < 3; i++) {
                    if (save->_660b8[i]._00 != lbl_8063D4F8->_060[i]._00 ||
                        save->_660b8[i]._02 != lbl_8063D4F8->_060[i]._02 ||
                        save->_660b8[i]._04 != lbl_8063D4F8->_060[i]._04 ||
                        save->_660b8[i]._06 != lbl_8063D4F8->_060[i]._06 ||
                        save->_660b8[i]._08 != lbl_8063D4F8->_060[i]._08 ||
                        save->_660b8[i]._0a != lbl_8063D4F8->_060[i]._0a ||
                        save->_660b8[i]._0c_0 != lbl_8063D4F8->_060[i]._0c_0 ||
                        save->_660b8[i]._0c_1 != lbl_8063D4F8->_060[i]._0c_1 ||
                        save->_660b8[i]._0c_2 != lbl_8063D4F8->_060[i]._0c_2 ||
                        save->_660b8[i]._0c_3 != lbl_8063D4F8->_060[i]._0c_3 ||
                        save->_660b8[i]._0c_4 != lbl_8063D4F8->_060[i]._0c_4 ||
                        save->_660b8[i]._0c_5 != lbl_8063D4F8->_060[i]._0c_5 ||
                        save->_660b8[i]._0c_6 != lbl_8063D4F8->_060[i]._0c_6 ||
                        save->_660b8[i]._0c_7 != lbl_8063D4F8->_060[i]._0c_7) {
                        break;
                    }
                    u8 j;
                    for (j = 0; j < 12; j++) {
                        if (save->_660e2[i][j] != lbl_8063D4F8->_0b4[i][j]) {
                            break;
                        }
                    }
                    if (j != 12) {
                        break;
                    }
                }
                if (i == 3) {
                    lbl_8063D4F8->_0fc = 0x41;
                } else if (fn_8015E610() == 0) {
                    save = fn_8015F6E0();
                    for (u8 i = 0; i < 3; i++) {
                        save->_660b8[i] = lbl_8063D4F8->_060[i];
                        memcpy(save->_660e2[i], lbl_8063D4F8->_0b4[i], sizeof(save->_660e2[i]));
                    }
                    lbl_8063D4F8->_0fc = 0x41;
                } else {
                    save = fn_8015F6E0();
                    if (save->_0_31 == 0) {
                        for (u8 i = 0; i < 3; i++) {
                            save->_660b8[i] = lbl_8063D4F8->_060[i];
                            memcpy(save->_660e2[i], lbl_8063D4F8->_0b4[i], sizeof(save->_660e2[i]));
                        }
                        lbl_8063D4F8->_0fc = 0x41;
                    } else {
                        fn_80253DF0(lbl_8063D4F8->_040[14], 8, 1);
                        fn_80253DF0(lbl_8063D4F8->_040[15], 8, 1);
                        fn_80253DB0(lbl_8063D4F8->_040[14], 0, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[15], 6, 0);
                        lbl_8063D4F8->_0fc = 0x32;
                    }
                }
            }
            break;
        case 0x32:
            if (fn_80253DD0(lbl_8063D4F8->_040[15]) == 3) {
                fn_800598F8(0, 0);
                fn_800599C8(10, 0, 0, 11, 0, 0);
                fn_800599C8(11, 0, 10, 0, 0, 0);
                lbl_8063D4F8->_116 = 10;
                lbl_8063D4F8->_0fc = 0x33;
            }
            break;
        case 0x33:
            lbl_8063D4F8->_10c = fn_80059A6C(0x2D, lbl_8063D4F8->_116, 0, 1);
            lbl_8063D4F8->_110 = lbl_8063D4F8->_10c & 0xFFFF;
            if (lbl_8063D4F8->_10c & 0x80000000) {
                switch (lbl_8063D4F8->_110) {
                    case 10:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[15], 2, 0);
                        lbl_8063D4F8->_116 = 10;
                        lbl_8063D4F8->_0fc = 0x36;
                        fn_8005A4CC(1);
                        fn_800097F0();
                        break;
                    case 11:
                    case 0xFFFF:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[15], 3, 0);
                        lbl_8063D4F8->_0fc = 0x34;
                        lbl_8063D4F8->_116 = 11;
                        fn_8005A4CC(2);
                        break;
                }
            } else {
                switch (lbl_8063D4F8->_110) {
                    case 10:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[15], 0, 0);
                        lbl_8063D4F8->_116 = 10;
                        break;
                    case 11:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[15], 1, 0);
                        lbl_8063D4F8->_116 = 11;
                        break;
                }
            }
            break;
        case 0x34:
            if (fn_80253DD0(lbl_8063D4F8->_040[15]) == 3) {
                lbl_8063D4F8->_0fc = 0x35;
                fn_80253DB0(lbl_8063D4F8->_040[14], 2, 0);
                fn_80253DB0(lbl_8063D4F8->_040[15], 5, 0);
            }
            break;
        case 0x35:
            if (fn_80253DD0(lbl_8063D4F8->_040[15]) == 3) {
                fn_80253DF0(lbl_8063D4F8->_040[14], 8, 0);
                fn_80253DF0(lbl_8063D4F8->_040[15], 8, 0);
                fn_80253DF0(lbl_8063D4F8->_040[2], 8, 1);
                fn_80253DF0(lbl_8063D4F8->_040[3], 8, 1);
                fn_80253DF0(lbl_8063D4F8->_040[4], 8, 1);
                fn_80253DF0(lbl_8063D4F8->_040[8], 8, 1);
                fn_80253DF0(lbl_8063D4F8->_040[5], 8, 1);
                fn_80253DF0(lbl_8063D4F8->_040[7], 8, 1);
                fn_80253DF0(lbl_8063D4F8->_040[6], 8, 1);
                fn_80253DB0(lbl_8063D4F8->_040[2], 10, 0);
                fn_80253DB0(lbl_8063D4F8->_040[3], 10, 0);
                fn_80253DB0(lbl_8063D4F8->_040[4], 8, 0);
                fn_80253DB0(lbl_8063D4F8->_040[8], 8, 0);
                fn_80253DB0(lbl_8063D4F8->_040[5], 6, 0);
                fn_80253DB0(lbl_8063D4F8->_040[7], 2, 0);
                fn_80253DB0(lbl_8063D4F8->_040[6], 4, 0);
                lbl_8063D4F8->_114 = 0x306F;
                fn_8015C308(0xE, lbl_8063D4F8->_09c);
                lbl_8063D4F8->_0fc = 5;
            }
            break;
        case 0x36:
            if (fn_80253DD0(lbl_8063D4F8->_040[15]) == 3) {
                save = fn_8015F6E0();
                for (u8 i = 0; i < 3; i++) {
                    save->_660b8[i] = lbl_8063D4F8->_060[i];
                    memcpy(save->_660e2[i], lbl_8063D4F8->_0b4[i], sizeof(save->_660e2[i]));
                }
                if (fn_8015E610() != 0) {
                    fn_8012EE40();
                    fn_8015E634(3, 1);
                }
                lbl_8063D4F8->_0fc = 0x37;
            }
            break;
        case 0x37:
            if (fn_8015E784() != 0) {
                fn_80253DB0(lbl_8063D4F8->_040[14], 2, 0);
                fn_80253DB0(lbl_8063D4F8->_040[15], 5, 0);
                lbl_8063D4F8->_0fc = 0x38;
                fn_8012EF60();
                fn_800097D8();
            }
            break;
        case 0x38:
            if (fn_80253DD0(lbl_8063D4F8->_040[15]) == 3) {
                fn_80253DF0(lbl_8063D4F8->_040[14], 8, 0);
                fn_80253DF0(lbl_8063D4F8->_040[15], 8, 0);
                lbl_8063D4F8->_0fc = 0x41;
            }
            break;
        case 0x3B:
            if (fn_80253DD0(lbl_8063D4F8->_040[8]) == 3) {
                fn_80253DB0(lbl_8063D4F8->_040[2], 9, 0);
                fn_80253DB0(lbl_8063D4F8->_040[3], 9, 0);
                fn_80253DB0(lbl_8063D4F8->_040[4], 7, 0);
                fn_80253DB0(lbl_8063D4F8->_040[8], 7, 0);
                fn_80253DB0(lbl_8063D4F8->_040[5], 5, 0);
                fn_80253DB0(lbl_8063D4F8->_040[7], 1, 0);
                lbl_8063D4F8->_0fc = 0x3C;
            }
            break;
        case 0x3C:
            if (fn_80253DD0(lbl_8063D4F8->_040[2]) == 3) {
                fn_80253DF0(lbl_8063D4F8->_040[2], 8, 0);
                fn_80253DF0(lbl_8063D4F8->_040[3], 8, 0);
                fn_80253DF0(lbl_8063D4F8->_040[4], 8, 0);
                fn_80253DF0(lbl_8063D4F8->_040[8], 8, 0);
                fn_80253DF0(lbl_8063D4F8->_040[5], 8, 0);
                fn_80253DF0(lbl_8063D4F8->_040[7], 8, 0);
                fn_80253DF0(lbl_8063D4F8->_040[14], 8, 1);
                fn_80253DF0(lbl_8063D4F8->_040[15], 8, 1);
                fn_80253DB0(lbl_8063D4F8->_040[14], 0, 0);
                fn_80253DB0(lbl_8063D4F8->_040[15], 6, 0);
                lbl_8063D4F8->_0fc = 0x3D;
            }
            break;
        case 0x3D:
            if (fn_80253DD0(lbl_8063D4F8->_040[15]) == 3) {
                fn_800598F8(0, 0);
                fn_800599C8(1, 11, 0, 0, 0, 0);
                fn_800599C8(10, 0, 0, 11, 1, 0);
                fn_800599C8(11, 0, 10, 0, 1, 0);
                lbl_8063D4F8->_116 = 1;
                lbl_8063D4F8->_0fc = 0x3E;
            }
            break;
        case 0x3E:
            lbl_8063D4F8->_10c = fn_80059A6C(0x2D, lbl_8063D4F8->_116, 0, 1);
            lbl_8063D4F8->_110 = lbl_8063D4F8->_10c & 0xFFFF;
            if (lbl_8063D4F8->_10c & 0x80000000) {
                switch (lbl_8063D4F8->_110) {
                    case 1:
                    case 0xFFFF:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 1, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[15], 4, 0);
                        lbl_8063D4F8->_0fc = 0x3F;
                        lbl_8063D4F8->_116 = 1;
                        fn_8005A4CC(2);
                        break;
                    case 10:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[15], 2, 0);
                        lbl_8063D4F8->_116 = 10;
                        lbl_8063D4F8->_0fc = 0x3F;
                        fn_8005A4CC(1);
                        break;
                    case 11:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[15], 3, 0);
                        lbl_8063D4F8->_0fc = 0x3F;
                        lbl_8063D4F8->_116 = 11;
                        fn_8005A4CC(1);
                        break;
                }
            } else {
                switch (lbl_8063D4F8->_110) {
                    case 1:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 0, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[15], 4, 0);
                        lbl_8063D4F8->_116 = 1;
                        break;
                    case 10:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[15], 0, 0);
                        lbl_8063D4F8->_116 = 10;
                        break;
                    case 11:
                        fn_80253DB0(lbl_8063D4F8->_040[6], 2, 0);
                        fn_80253DB0(lbl_8063D4F8->_040[15], 1, 0);
                        lbl_8063D4F8->_116 = 11;
                        break;
                }
            }
            break;
        case 0x3F:
            if (fn_80253DD0(lbl_8063D4F8->_040[6]) == 3 || fn_80253DE0(lbl_8063D4F8->_040[6]) == 4) {
                if (fn_80253DD0(lbl_8063D4F8->_040[15]) == 3 || fn_80253DE0(lbl_8063D4F8->_040[15]) == 4) {
                    lbl_8063D4F8->_0fc = 0x40;
                    if (lbl_8063D4F8->_116 == 10) {
                        rules->_008a._00 = 1;
                        rules->_008a._02 = 100;
                        rules->_008a._04 = 600;
                        rules->_008a._06 = 4;
                        rules->_008a._08 = 0;
                        rules->_008a._0a = 0;
                        rules->_008a._0c_0 = 1;
                        rules->_008a._0c_1 = 1;
                        rules->_008a._0c_2 = 1;
                        rules->_008a._0c_3 = 1;
                        rules->_008a._0c_4 = 0;
                        rules->_008a._0c_5 = 0;
                        rules->_008a._0c_6 = 0;
                        rules->_008a._0c_7 = 3;
                    } else if (lbl_8063D4F8->_116 == 11) {
                        fn_8011DDA8(lbl_8063D4F8->_108_31_29);
                    }
                    fn_80253DB0(lbl_8063D4F8->_040[14], 2, 0);
                    fn_80253DB0(lbl_8063D4F8->_040[15], 5, 0);
                }
            }
            break;
        case 0x40:
            if (fn_80253DD0(lbl_8063D4F8->_040[15]) == 3) {
                fn_80253DF0(lbl_8063D4F8->_040[14], 8, 0);
                fn_80253DF0(lbl_8063D4F8->_040[15], 8, 0);
                fn_80253DF0(lbl_8063D4F8->_040[2], 8, 1);
                fn_80253DF0(lbl_8063D4F8->_040[3], 8, 1);
                fn_80253DF0(lbl_8063D4F8->_040[4], 8, 1);
                fn_80253DF0(lbl_8063D4F8->_040[8], 8, 1);
                fn_80253DF0(lbl_8063D4F8->_040[5], 8, 1);
                fn_80253DF0(lbl_8063D4F8->_040[7], 8, 1);
                fn_80253DB0(lbl_8063D4F8->_040[2], 10, 0);
                fn_80253DB0(lbl_8063D4F8->_040[3], 10, 0);
                fn_80253DB0(lbl_8063D4F8->_040[4], 8, 0);
                fn_80253DB0(lbl_8063D4F8->_040[8], 8, 0);
                fn_80253DB0(lbl_8063D4F8->_040[5], 6, 0);
                fn_80253DB0(lbl_8063D4F8->_040[7], 2, 0);
                lbl_8063D4F8->_114 = 0x306F;
                fn_8015C308(0xE, lbl_8063D4F8->_09c);
                lbl_8063D4F8->_0fc = 5;
            }
            break;
        case 0xA:
            if (fn_80253DD0(lbl_8063D4F8->_040[6]) == 3) {
                fn_80253DB0(lbl_8063D4F8->_040[5], 5, 0);
                fn_80253DB0(lbl_8063D4F8->_040[8], 7, 0);
                fn_80253DB0(lbl_8063D4F8->_040[2], 9, 0);
                fn_80253DB0(lbl_8063D4F8->_040[3], 9, 0);
                fn_80253DB0(lbl_8063D4F8->_040[4], 7, 0);
                lbl_8063D4F8->_0fc = 0xB;
            }
            break;
        case 0xB:
            if (fn_80253DD0(lbl_8063D4F8->_040[6]) == 3) {
                fn_80253DF0(lbl_8063D4F8->_040[5], 8, 0);
                fn_80253DF0(lbl_8063D4F8->_040[2], 8, 0);
                fn_80253DF0(lbl_8063D4F8->_040[3], 8, 0);
                fn_80253DF0(lbl_8063D4F8->_040[4], 8, 0);
                fn_80253DF0(lbl_8063D4F8->_040[8], 8, 0);
                fn_80253DF0(lbl_8063D4F8->_040[1], 8, 1);
                fn_80253DB0(lbl_8063D4F8->_040[1], 12, 0);
                lbl_8063D4F8->_0fc = 0xC;
                lbl_8063D4F8->_114 = 0x5035;
                switch (lbl_8063D4F8->_108_31_29) {
                    case 3:
                        lbl_8063D4F8->_060[0] = save->_660b8[0];
                        memcpy(lbl_8063D4F8->_0b4[0], save->_660e2[0], sizeof(lbl_8063D4F8->_0b4[0]));
                        break;
                    case 4:
                        lbl_8063D4F8->_060[1] = save->_660b8[1];
                        memcpy(lbl_8063D4F8->_0b4[1], save->_660e2[1], sizeof(lbl_8063D4F8->_0b4[1]));
                        break;
                    case 5:
                        lbl_8063D4F8->_060[2] = save->_660b8[2];
                        memcpy(lbl_8063D4F8->_0b4[2], save->_660e2[2], sizeof(lbl_8063D4F8->_0b4[2]));
                        break;
                }
            }
            break;
        case 0xC:
            if (fn_80253DD0(lbl_8063D4F8->_040[1]) == 3) {
                lbl_8063D4F8->_0fc = 1;
                lbl_8063D4F8->_116 = 1;
                fn_800598F8(0, 0);
                fn_800599C8(1, 14, 0, 0, 0, 0);
                fn_800599C8(10, 0, 0, 11, 12, 0);
                fn_800599C8(11, 0, 10, 0, 13, 0);
                fn_800599C8(12, 10, 0, 13, 1, 0);
                fn_800599C8(13, 11, 12, 0, 14, 0);
                fn_800599C8(14, 13, 12, 0, 1, 0);
            }
            break;
        case 0x7:
        case 0x8:
        case 0xE:
        case 0x1C:
        case 0x25:
        case 0x2A: break;
    }
}

// TODO Name: draws the help of the selected button. fn_8009FD54 registers it with fn_80253F54.
static void fn_800A6944() {
    u32 text = 0;
    switch (lbl_8063D4F8->_0fc) {
        case 0:
        case 1:
        case 2:
            switch (fn_80253DE0(lbl_8063D4F8->_040[1])) {
                case 0:
                case 1: text = 0x312F; break;
                case 2:
                case 3:
                    text = 0x3135;
                    if (lbl_8063D4F8->_108_22) {
                        text = 0x3131;
                    }
                    fn_8015C308(0xE, lbl_8063D4F8->_0b4[0]);
                    break;
                case 4:
                case 5: text = 0x3130; break;
                case 6:
                case 7:
                    text = 0x3135;
                    if (lbl_8063D4F8->_108_22) {
                        text = 0x3131;
                    }
                    fn_8015C308(0xE, lbl_8063D4F8->_0b4[1]);
                    break;
                case 8:
                case 9:
                    text = 0x3135;
                    if (lbl_8063D4F8->_108_22) {
                        text = 0x3131;
                    }
                    fn_8015C308(0xE, lbl_8063D4F8->_0b4[2]);
                    break;
            }
            switch (fn_80253DE0(lbl_8063D4F8->_040[6])) {
                case 0:
                case 1: text = 0x314F; break;
            }
            fn_8015C4F4(2, text);
            break;
        case 3:    break;
        case 0x13:
        case 0x14:
        case 0x15:
        case 0x16:
            switch (fn_80253DE0(lbl_8063D4F8->_040[0])) {
                case 0:
                case 1: text = 0x308F; break;
                case 2:
                case 3: text = 0x3091; break;
                case 4:
                case 5: text = 0x3092; break;
            }
            fn_8015C4F4(2, text);
            break;
    }
    fn_8005A44C();
}

// TODO Name: element callback of layout 0, where _0c_7 is chosen
static void fn_800A6AFC(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 4: fn_80253EB4(handle, element, 2, 0x3087); break;
        case 6: fn_80253EB4(handle, element, 2, 0x3089); break;
        case 8: fn_80253EB4(handle, element, 2, 0x308A); break;
    }
}

// TODO Name: element callback of layout 1, the choice of the rules
static void fn_800A6BA8(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 8:  fn_80253EB4(handle, element, 2, 0x3069); break;
        case 10:
        case 14:
        case 16: fn_80253EB4(handle, element, 2, 0x306F); break;
        case 12: fn_80253EB4(handle, element, 2, 0x306A); break;
    }
}

// TODO Name: element callback of layouts 2 and 3, the first two pages of the rules
static void fn_800A6C54(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    Unk8011C974 *rules = fn_8011C974();
    if (lbl_8063D4F8->_040[2] == handle) {
        switch (id) {
            case 6: break;
            case 7:
                switch (rules->_008a._0c_7) {
                    case 1: fn_80253EB4(handle, element, 2, 0x50A8); break;
                    case 2: fn_80253EB4(handle, element, 2, 0x50A7); break;
                }
                break;
            case 8:
                if (rules->_008a._0c_7 == 3) {
                    fn_80253EB4(handle, element, 2, 0x3094);
                }
                break;
            case 13:
                if (lbl_8063D4F8->_108_31_29 != 1) {
                    if (rules->_008a._06 == 0) {
                        fn_80253EB4(handle, element, 2, 0x5034);
                    } else if (rules->_008a._06 != 7) {
                        fn_80253EB4(handle, element, 2, 0x3095);
                    }
                }
                break;
            case 14:
                if (lbl_8063D4F8->_108_31_29 == 1) {
                    fn_80253EB4(handle, element, 2, 0x5032);
                } else if (rules->_008a._06 == 7) {
                    fn_80253EB4(handle, element, 2, 0x5032);
                }
                break;
            case 15:
                if (lbl_8063D4F8->_108_31_29 == 1) {
                    fn_80253EB4(handle, element, 2, 0x5033);
                } else if (rules->_008a._06 == 7) {
                    fn_80253EB4(handle, element, 2, 0x5033);
                }
                break;
            case 18:
                if (fn_80162A90(0x261) != 4) {
                    if (rules->_008a._0a == 0) {
                        fn_80253EB4(handle, element, 2, 0x5034);
                    } else {
                        fn_80253EB4(handle, element, 2, 0x3096);
                    }
                } else {
                    if (rules->_008a._08 == 0) {
                        fn_80253EB4(handle, element, 2, 0x5034);
                    } else {
                        fn_80253EB4(handle, element, 2, 0x3097);
                    }
                }
                break;
            case 23:
                if (fn_80162A90(0x261) != 4) {
                    if (rules->_008a._08 == 0) {
                        fn_80253EB4(handle, element, 2, 0x5034);
                    } else {
                        fn_80253EB4(handle, element, 2, 0x3097);
                    }
                }
                break;
            case 21:
                if (fn_80162A90(0x261) == 4) {
                    fn_80253EB4(handle, element, 1, 0);
                }
                break;
        }
    }
}

// TODO Name: element callback of layout 4, the third page of the rules
static void fn_800A6F38(s16 handle, Unk8025402C *element) {}

// TODO Name: element callback of layout 8, the buttons below the pages
static void fn_800A6F3C(s16 handle, Unk8025402C *element) {
    BOOL canChange = FALSE;
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    if (lbl_8063D4F8->_108_31_29 > 2 && lbl_8063D4F8->_108_22 == 0) {
        canChange = TRUE;
    }
    switch (id) {
        case 6:
            if (lbl_8063D4F8->_108_21) {
                fn_80253EB4(handle, element, 2, 0x3159);
            } else {
                fn_80253EB4(handle, element, 2, 0x3084);
            }
            break;
        case 8:
            if (canChange) {
                fn_80253EB4(handle, element, 2, 0x3085);
            }
            break;
        case 10:
            if (canChange) {
                fn_80253EB4(handle, element, 2, 0x3086);
            }
            break;
        case 7:
            if (!canChange) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 9:
            if (!canChange) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
    }
}

// TODO Name: element callback of layout 10, where _00 and _02 are changed
static void fn_800A7090(s16 handle, Unk8025402C *element) {
    Unk8011C974 *rules = fn_8011C974();
    s32 buffer = -1;
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 29: fn_80253EB4(handle, element, 2, 0x30A1); break;
        case 33: fn_80253EB4(handle, element, 2, 0x30A2); break;
        case 30:
            buffer = 0;
            fn_8015C308(0x17, reinterpret_cast<const void *>(rules->_008a._00 / 100));
            break;
        case 31:
            buffer = 2;
            fn_8015C308(0x17, reinterpret_cast<const void *>(rules->_008a._00 % 100 / 10));
            break;
        case 32:
            buffer = 4;
            fn_8015C308(0x17, reinterpret_cast<const void *>(rules->_008a._00 % 10));
            break;
        case 34:
            buffer = 6;
            fn_8015C308(0x17, reinterpret_cast<const void *>(rules->_008a._02 / 100));
            break;
        case 35:
            buffer = 8;
            fn_8015C308(0x17, reinterpret_cast<const void *>(rules->_008a._02 % 100 / 10));
            break;
        case 36:
            buffer = 10;
            fn_8015C308(0x17, reinterpret_cast<const void *>(rules->_008a._02 % 10));
            break;
    }
    if (buffer >= 0) {
        Unk80250F18_88 *query;
        fn_80253E8C(handle, element, 5, &query);
        Unk80250F18_88 *text = query;
        text->_0 = lbl_8047BEF8[buffer];
        fn_802503D8(0x309F, lbl_8047BEF8[buffer]);
        text->_4.r = text->_4.g = text->_4.b = 0xFF;
        text->_4.a = element->_5;
        text->_9 = 0x84;
        fn_80253EB4(handle, element, 2, -2);
    }
}

// TODO Name: element callback of layout 11, where _04 is changed
static void fn_800A7310(s16 handle, Unk8025402C *element) {
    Unk8011C974 *rules = fn_8011C974();
    s32 buffer = -1;
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 9: fn_80253EB4(handle, element, 2, 0x30A1); break;
        case 10:
            buffer = 0;
            fn_8015C308(0x17, reinterpret_cast<const void *>(rules->_008a._04 / 100));
            break;
        case 11:
            buffer = 2;
            fn_8015C308(0x17, reinterpret_cast<const void *>(rules->_008a._04 % 100 / 10));
            break;
        case 12:
            buffer = 4;
            fn_8015C308(0x17, reinterpret_cast<const void *>(rules->_008a._04 % 10));
            break;
    }
    if (buffer >= 0) {
        Unk80250F18_88 *query;
        fn_80253E8C(handle, element, 5, &query);
        Unk80250F18_88 *text = query;
        text->_0 = lbl_8047BEF8[buffer];
        fn_802503D8(0x309F, lbl_8047BEF8[buffer]);
        text->_4.r = text->_4.g = text->_4.b = 0xFF;
        text->_4.a = element->_5;
        text->_9 = 0x84;
        fn_80253EB4(handle, element, 2, -2);
    }
}

// TODO Name: element callback of layout 12, where _0a or _08 is changed
static void fn_800A74D0(s16 handle, Unk8025402C *element) {
    Unk8011C974 *rules = fn_8011C974();
    u32 message;
    u16 *buffer = NULL;
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 7:
            if (lbl_8063D4F8->_108_24_23 == 2) {
                fn_80253EB4(handle, element, 2, 0x30A6);
            } else {
                fn_80253EB4(handle, element, 2, 0x30A8);
            }
            break;
        case 8:
            buffer = lbl_8047BEF8[0];
            message = 0x309F;
            if (lbl_8063D4F8->_108_24_23 == 2) {
                fn_8015C308(0x17, reinterpret_cast<const void *>(rules->_008a._0a % 100 / 10));
                if (rules->_008a._0a == 0) {
                    message = 0x312E;
                    buffer = lbl_8063D4FC;
                }
            } else {
                fn_8015C308(0x17, reinterpret_cast<const void *>(rules->_008a._08 % 100 / 10));
                if (rules->_008a._08 == 0) {
                    buffer = lbl_8063D4FC;
                    message = 0x312E;
                }
            }
            break;
        case 9:
            buffer = lbl_8047BEF8[2];
            message = 0x309F;
            if (lbl_8063D4F8->_108_24_23 == 2) {
                fn_8015C308(0x17, reinterpret_cast<const void *>(rules->_008a._0a % 10));
                if (rules->_008a._0a == 0) {
                    message = 0x312E;
                    buffer = lbl_8063D4FC;
                }
            } else {
                fn_8015C308(0x17, reinterpret_cast<const void *>(rules->_008a._08 % 10));
                if (rules->_008a._08 == 0) {
                    buffer = lbl_8063D4FC;
                    message = 0x312E;
                }
            }
            break;
    }
    if (buffer != NULL) {
        Unk80250F18_88 *query;
        fn_80253E8C(handle, element, 5, &query);
        Unk80250F18_88 *text = query;
        text->_0 = buffer;
        if (buffer != lbl_8063D4FC) {
            fn_802503D8(message, const_cast<u16 *>(text->_0));
        }
        text->_4.r = text->_4.g = text->_4.b = 0xFF;
        text->_4.a = element->_5;
        text->_9 = 0x84;
        fn_80253EB4(handle, element, 2, -2);
    }
}

// TODO Name: element callback of layout 13, where _06 is changed
static void fn_800A7780(s16 handle, Unk8025402C *element) {
    Unk8011C974 *rules = fn_8011C974();
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 4: {
            int count = rules->_008a._06 % 10;
            if (count == 0) {
                count = 6;
            }
            fn_8015C308(0x17, reinterpret_cast<const void *>(count));
            Unk80250F18_88 *query;
            fn_80253E8C(handle, element, 5, &query);
            Unk80250F18_88 *text = query;
            text->_0 = lbl_8047BEF8[0];
            fn_802503D8(0x309F, lbl_8047BEF8[0]);
            text->_4.r = text->_4.g = text->_4.b = 0xFF;
            text->_4.a = element->_5;
            text->_9 = 0x84;
            fn_80253EB4(handle, element, 2, -2);
            break;
        }
    }
}

// TODO Name: element callback of layout 9, the buttons below a rule
static void fn_800A787C(s16 handle, Unk8025402C *element) {
    Unk8011C974 *rules = fn_8011C974();
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 3:
            if (lbl_8063D4F8->_108_24_23 == 0) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 5:
            if (lbl_8063D4F8->_108_24_23 == 0) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 7:
            if (lbl_8063D4F8->_108_24_23 != 0) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 4:
            if (lbl_8063D4F8->_108_24_23 == 1) {
                // The original compares the value again and uses the same text in both branches.
                if (lbl_8063D4F8->_108_24_23 != 0) {
                    fn_80253EB4(handle, element, 2, 0x308B);
                }
            } else if (lbl_8063D4F8->_108_24_23 != 0) {
                fn_80253EB4(handle, element, 2, 0x308B);
            }
            break;
        case 6: {
            u16 value;
            switch (lbl_8063D4F8->_108_24_23) {
                case 0: return;
                case 1: value = rules->_008a._06; break;
                case 2: value = rules->_008a._0a; break;
                case 3: value = rules->_008a._08; break;
            }
            if (value == 0) {
                fn_80253EB4(handle, element, 2, 0x50A6);
            } else {
                fn_80253EB4(handle, element, 2, 0x308C);
            }
            break;
        }
        case 8:
            if (lbl_8063D4F8->_108_24_23 == 0) {
                fn_80253EB4(handle, element, 2, 0x3084);
            }
            break;
    }
}

// TODO Name: element callback of layout 7, the title
static void fn_800A7A80(s16 handle, Unk8025402C *element) {
    u32 id;
    fn_80253E8C(handle, element, 3, &id);
    if (id == 1) {
        fn_80253EB4(handle, element, 2, lbl_8063D4F8->_114);
    }
}

// TODO Name: element callback of layout 15, yes and no
static void fn_800A7AE4(s16 handle, Unk8025402C *element) {
    s32 id;
    Unk80250F18_88 *query;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 3:
            if (lbl_8063D4F8->_0fc >= 0x30 && lbl_8063D4F8->_0fc <= 0x38) {
                fn_80253E8C(handle, element, 5, &query);
                Unk80250F18_88 *text = query;
                text->_0 = lbl_8047BEF8[0];
                fn_802503D8(0x2A95, lbl_8047BEF8[0]);
                text->_4.r = element->_2;
                text->_4.g = element->_3;
                text->_4.b = element->_4;
                text->_4.a = element->_5;
                text->_9 = 0x84;
                fn_80253EB4(handle, element, 2, -2);
            } else {
                fn_80253EB4(handle, element, 2, 0x308D);
            }
            break;
        case 5:
            if (lbl_8063D4F8->_0fc >= 0x30 && lbl_8063D4F8->_0fc <= 0x38) {
                fn_80253E8C(handle, element, 5, &query);
                Unk80250F18_88 *text = query;
                text->_0 = lbl_8047BEF8[5];
                fn_802503D8(0x2A96, lbl_8047BEF8[5]);
                text->_4.r = element->_2;
                text->_4.g = element->_3;
                text->_4.b = element->_4;
                text->_4.a = element->_5;
                text->_9 = 0x84;
                fn_80253EB4(handle, element, 2, -2);
            } else {
                fn_80253EB4(handle, element, 2, 0x308E);
            }
            break;
    }
}

// TODO Name: callback of layouts 2, 3 and 4. Moves the pages to the side.
static void fn_800A7C8C(s16 handle) {
    f32 time = static_cast<f32>(VideoAccess::getTime() - lbl_8063D4F8->_100) / 0.25f;
    f32 x;
    if (handle == lbl_8063D4F8->_040[2]) {
        x = 480.0f * lbl_8063D4F8->_108_28_27;
    } else if (handle == lbl_8063D4F8->_040[3]) {
        x = 480.0f * lbl_8063D4F8->_108_28_27 - 480.0f;
    } else {
        x = 480.0f * lbl_8063D4F8->_108_28_27 - 960.0f;
    }
    if (lbl_8063D4F8->_108_26_25 == 1) {
        x -= 480.0f * sinf(0.017453292f * (90.0f * time));
    } else if (lbl_8063D4F8->_108_26_25 == 2) {
        x += 480.0f * sinf(0.017453292f * (90.0f * time));
    }
    fn_80253E10(handle, 4, x);
}

// TODO Name: callback of layout 14
static void fn_800A7E08(s16 handle) {
    fn_80253E10(handle, 4, 5.0f);
    fn_80253E10(handle, 6, 2.5f);
}

// TODO Name: callback of layout 15 before it draws an element
static void fn_800A7E4C(s16 handle, Unk802540F8 *element) {
    s32 id;
    Unk80058FD4 corners;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 0:
            fn_80253EDC(handle, element, 6, &corners);
            fn_80059A3C(10, &corners);
            break;
        case 1:
            fn_80253EDC(handle, element, 6, &corners);
            fn_80059A3C(11, &corners);
            break;
    }
}

// TODO Name: callback of layout 0 before it draws an element
static void fn_800A7EEC(s16 handle, Unk802540F8 *element) {
    int button = 2;
    s32 id;
    Unk80058FD4 corners;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 2: button++;
        case 1: button++;
        case 0:
            fn_80253EDC(handle, element, 6, &corners);
            fn_80059A3C(button, &corners);
            break;
    }
}

// TODO Name: callback of layout 1 before it draws an element
static void fn_800A7F84(s16 handle, Unk802540F8 *element) {
    int button = 10;
    fn_8015F6E0();
    s32 id;
    Unk80058FD4 corners;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 6: button++;
        case 5: button++;
        case 4: button++;
        case 3: button++;
        case 2:
            fn_80253EDC(handle, element, 6, &corners);
            fn_80059A3C(button, &corners);
            break;
        case 10: fn_8015C308(0xE, lbl_8063D4F8->_0b4[0]); break;
        case 14: fn_8015C308(0xE, lbl_8063D4F8->_0b4[1]); break;
        case 16: fn_8015C308(0xE, lbl_8063D4F8->_0b4[2]); break;
    }
}

static inline u32 getAlpha(const Unk802540F8 *element) {
    return element->_0c._5;
}

// TODO Name: callback of layouts 2 and 3 before they draw an element
static void fn_800A806C(s16 handle, Unk802540F8 *element) {
    Unk8011C974 *rules = fn_8011C974();
    s32 offset = 0;
    s32 id;
    Unk80058FD4 corners;
    fn_80253EDC(handle, element, 3, &id);
    fn_80253EDC(handle, element, 6, &corners);
    if (lbl_8063D4F8->_040[2] == handle) {
        switch (id) {
            case 8:
                fn_8015C308(0x17, reinterpret_cast<const void *>(rules->_008a._00));
                fn_8015C308(0x18, reinterpret_cast<const void *>(rules->_008a._02));
                fn_8015C308(8, reinterpret_cast<const void *>(rules->_008a._04));
                break;
            case 13: fn_8015C308(0x17, reinterpret_cast<const void *>(rules->_008a._06)); break;
            case 18:
                if (fn_80162A90(0x261) != 4) {
                    fn_8015C308(0x17, reinterpret_cast<const void *>(rules->_008a._0a));
                } else {
                    fn_8015C308(0x17, reinterpret_cast<const void *>(rules->_008a._08));
                }
                break;
            case 23:
                if (fn_80162A90(0x261) != 4) {
                    fn_8015C308(0x17, reinterpret_cast<const void *>(rules->_008a._08));
                }
                break;
            case 1:
                if (lbl_8063D4F8->_108_28_27 == 0 && lbl_8063D4F8->_108_31_29 > 2 && lbl_8063D4F8->_108_22 == 0) {
                    fn_80059A3C(10, &corners);
                }
                break;
            case 2:
                if (lbl_8063D4F8->_108_28_27 == 0 && lbl_8063D4F8->_108_31_29 > 2 && lbl_8063D4F8->_108_22 == 0) {
                    fn_80059A3C(11, &corners);
                }
                break;
            case 3:
                if (lbl_8063D4F8->_108_28_27 == 0 && lbl_8063D4F8->_108_31_29 > 2 && lbl_8063D4F8->_108_22 == 0) {
                    fn_80059A3C(12, &corners);
                }
                break;
            case 4:
                if (lbl_8063D4F8->_108_28_27 == 0 && lbl_8063D4F8->_108_31_29 > 2 && lbl_8063D4F8->_108_22 == 0) {
                    fn_80059A3C(13, &corners);
                }
                break;
            case 6: {
                fn_80250134(0x3078,
                            corners._00[0],
                            corners._10[0],
                            corners._00[1] - corners._00[0],
                            corners._10[2] - corners._10[0],
                            0xFFFFFF00 | getAlpha(element));
                break;
            }
            case 12: {
                fn_80250134(0x3079,
                            corners._00[0],
                            corners._10[0],
                            corners._00[1] - corners._00[0],
                            corners._10[2] - corners._10[0],
                            0xFFFFFF00 | getAlpha(element));
                break;
            }
            case 17:
                if (fn_80162A90(0x261) != 4) {
                    fn_80250134(0x307A,
                                corners._00[0],
                                corners._10[0],
                                corners._00[1] - corners._00[0],
                                corners._10[2] - corners._10[0],
                                0xFFFFFF00 | getAlpha(element));
                } else {
                    fn_80250134(0x307B,
                                corners._00[0],
                                corners._10[0] + offset,
                                corners._00[1] - corners._00[0],
                                corners._10[2] - corners._10[0],
                                0xFFFFFF00 | getAlpha(element));
                }
                break;
            case 22:
                if (fn_80162A90(0x261) != 4) {
                    fn_80250134(0x307B,
                                corners._00[0],
                                corners._10[0] + offset,
                                corners._00[1] - corners._00[0],
                                corners._10[2] - corners._10[0],
                                0xFFFFFF00 | getAlpha(element));
                }
                break;
        }
    } else {
        switch (id) {
            case 1:
                if (lbl_8063D4F8->_108_28_27 == 1 && lbl_8063D4F8->_108_31_29 > 2 && lbl_8063D4F8->_108_22 == 0) {
                    fn_80059A3C(10, &corners);
                }
                break;
            case 2:
                if (lbl_8063D4F8->_108_28_27 == 1 && lbl_8063D4F8->_108_31_29 > 2 && lbl_8063D4F8->_108_22 == 0) {
                    fn_80059A3C(11, &corners);
                }
                break;
            case 3:
                if (lbl_8063D4F8->_108_28_27 == 1 && lbl_8063D4F8->_108_31_29 > 2 && lbl_8063D4F8->_108_22 == 0) {
                    fn_80059A3C(12, &corners);
                }
                break;
            case 4:
                if (lbl_8063D4F8->_108_28_27 == 1 && lbl_8063D4F8->_108_31_29 > 2 && lbl_8063D4F8->_108_22 == 0) {
                    fn_80059A3C(13, &corners);
                }
                break;
            case 8: {
                fn_80250134(0x3098,
                            corners._00[0],
                            corners._10[0],
                            corners._00[1] - corners._00[0],
                            corners._10[2] - corners._10[0],
                            (rules->_008a._0c_0 ? 0xFFFF0000 : 0x7F7F7F00) | getAlpha(element));
                break;
            }
            case 9: {
                fn_80250134(0x3099,
                            corners._00[0],
                            corners._10[0],
                            corners._00[1] - corners._00[0],
                            corners._10[2] - corners._10[0],
                            (rules->_008a._0c_0 ? 0x7F7F7F00 : 0xFFFF0000) | getAlpha(element));
                break;
            }
            case 14: {
                fn_80250134(0x309A,
                            corners._00[0],
                            corners._10[0],
                            corners._00[1] - corners._00[0],
                            corners._10[2] - corners._10[0],
                            (rules->_008a._0c_1 ? 0xFFFF0000 : 0x7F7F7F00) | getAlpha(element));
                break;
            }
            case 15: {
                fn_80250134(0x309B,
                            corners._00[0],
                            corners._10[0],
                            corners._00[1] - corners._00[0],
                            corners._10[2] - corners._10[0],
                            (rules->_008a._0c_1 ? 0x7F7F7F00 : 0xFFFF0000) | getAlpha(element));
                break;
            }
            case 19: {
                fn_80250134(0x3098,
                            corners._00[0],
                            corners._10[0],
                            corners._00[1] - corners._00[0],
                            corners._10[2] - corners._10[0],
                            (rules->_008a._0c_2 ? 0xFFFF0000 : 0x7F7F7F00) | getAlpha(element));
                break;
            }
            case 20: {
                fn_80250134(0x3099,
                            corners._00[0],
                            corners._10[0],
                            corners._00[1] - corners._00[0],
                            corners._10[2] - corners._10[0],
                            (rules->_008a._0c_2 ? 0x7F7F7F00 : 0xFFFF0000) | getAlpha(element));
                break;
            }
            case 24: {
                fn_80250134(0x3098,
                            corners._00[0],
                            corners._10[0],
                            corners._00[1] - corners._00[0],
                            corners._10[2] - corners._10[0],
                            (rules->_008a._0c_3 ? 0xFFFF0000 : 0x7F7F7F00) | getAlpha(element));
                break;
            }
            case 25: {
                fn_80250134(0x3099,
                            corners._00[0],
                            corners._10[0],
                            corners._00[1] - corners._00[0],
                            corners._10[2] - corners._10[0],
                            (rules->_008a._0c_3 ? 0x7F7F7F00 : 0xFFFF0000) | getAlpha(element));
                break;
            }
            case 10: {
                if (fn_80058BA4() == 3 || fn_80058BA4() == 4) {
                    offset = -12;
                }
                fn_80250134(0x307C,
                            corners._00[0],
                            12.0f + corners._10[0] + offset,
                            corners._00[1] - corners._00[0],
                            corners._10[2] - corners._10[0],
                            0xFFFFFF00 | getAlpha(element));
                break;
            }
            case 12: {
                if (fn_80058BA4() == 3 || fn_80058BA4() == 4) {
                    offset = -12;
                }
                fn_80250134(0x307E,
                            corners._00[0],
                            corners._10[0] + offset,
                            corners._00[1] - corners._00[0],
                            corners._10[2] - corners._10[0],
                            0xFFFFFF00 | getAlpha(element));
                break;
            }
            case 17: {
                fn_80250134(0x307F,
                            corners._00[0],
                            corners._10[0] - 12.0f,
                            corners._00[1] - corners._00[0],
                            corners._10[2] - corners._10[0],
                            0xFFFFFF00 | getAlpha(element));
                break;
            }
            case 22: {
                fn_80250134(0x3080,
                            corners._00[0],
                            corners._10[0] - 12.0f,
                            corners._00[1] - corners._00[0],
                            corners._10[2] - corners._10[0],
                            0xFFFFFF00 | getAlpha(element));
                break;
            }
        }
    }
}

// TODO Name: callback of layout 4 before it draws an element
static void fn_800A8BCC(s16 handle, Unk802540F8 *element) {
    Unk8011C974 *rules = fn_8011C974();
    s32 id;
    Unk80058FD4 corners;
    fn_80253EDC(handle, element, 3, &id);
    fn_80253EDC(handle, element, 6, &corners);
    switch (id) {
        case 1:
            if (lbl_8063D4F8->_108_28_27 == 2 && lbl_8063D4F8->_108_31_29 > 2 && lbl_8063D4F8->_108_22 == 0) {
                fn_80059A3C(10, &corners);
            }
            break;
        case 2:
            if (lbl_8063D4F8->_108_28_27 == 2 && lbl_8063D4F8->_108_31_29 > 2 && lbl_8063D4F8->_108_22 == 0) {
                fn_80059A3C(11, &corners);
            }
            break;
        case 3:
            if (lbl_8063D4F8->_108_28_27 == 2 && lbl_8063D4F8->_108_31_29 > 2 && lbl_8063D4F8->_108_22 == 0) {
                fn_80059A3C(12, &corners);
            }
            break;
        case 6: {
            fn_80250134(0x309C,
                        corners._00[0],
                        corners._10[0],
                        corners._00[1] - corners._00[0],
                        corners._10[2] - corners._10[0],
                        (rules->_008a._0c_4 ? 0xFFFF0000 : 0x7F7F7F00) | getAlpha(element));
            break;
        }
        case 7: {
            fn_80250134(0x309D,
                        corners._00[0],
                        corners._10[0],
                        corners._00[1] - corners._00[0],
                        corners._10[2] - corners._10[0],
                        (rules->_008a._0c_4 ? 0x7F7F7F00 : 0xFFFF0000) | getAlpha(element));
            break;
        }
        case 10: {
            fn_80250134(0x309C,
                        corners._00[0],
                        corners._10[0],
                        corners._00[1] - corners._00[0],
                        corners._10[2] - corners._10[0],
                        (rules->_008a._0c_5 ? 0xFFFF0000 : 0x7F7F7F00) | getAlpha(element));
            break;
        }
        case 11: {
            fn_80250134(0x309D,
                        corners._00[0],
                        corners._10[0],
                        corners._00[1] - corners._00[0],
                        corners._10[2] - corners._10[0],
                        (rules->_008a._0c_5 ? 0x7F7F7F00 : 0xFFFF0000) | getAlpha(element));
            break;
        }
        case 14: {
            fn_80250134(0x309C,
                        corners._00[0],
                        corners._10[0],
                        corners._00[1] - corners._00[0],
                        corners._10[2] - corners._10[0],
                        (rules->_008a._0c_6 ? 0xFFFF0000 : 0x7F7F7F00) | getAlpha(element));
            break;
        }
        case 15: {
            fn_80250134(0x309D,
                        corners._00[0],
                        corners._10[0],
                        corners._00[1] - corners._00[0],
                        corners._10[2] - corners._10[0],
                        (rules->_008a._0c_6 ? 0x7F7F7F00 : 0xFFFF0000) | getAlpha(element));
            break;
        }
        case 5: {
            fn_80250134(0x3081,
                        corners._00[0],
                        8.0f + corners._10[0],
                        corners._00[1] - corners._00[0],
                        corners._10[2] - corners._10[0],
                        0xFFFFFF00 | getAlpha(element));
            break;
        }
        case 9: {
            fn_80250134(0x3082,
                        corners._00[0],
                        8.0f + corners._10[0],
                        corners._00[1] - corners._00[0],
                        corners._10[2] - corners._10[0],
                        0xFFFFFF00 | getAlpha(element));
            break;
        }
        case 13: {
            fn_80250134(0x3083,
                        corners._00[0],
                        8.0f + corners._10[0],
                        corners._00[1] - corners._00[0],
                        corners._10[2] - corners._10[0],
                        0xFFFFFF00 | getAlpha(element));
            break;
        }
    }
}

// TODO Name: callback of layout 8 before it draws an element
static void fn_800A9138(s16 handle, Unk802540F8 *element) {
    BOOL canChange = FALSE;
    if (lbl_8063D4F8->_108_31_29 > 2 && lbl_8063D4F8->_108_22 == 0) {
        canChange = TRUE;
    }
    s32 id;
    Unk80058FD4 corners;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 2:
            fn_80253EDC(handle, element, 6, &corners);
            fn_80059A3C(14, &corners);
            break;
        case 3:
            fn_80253EDC(handle, element, 6, &corners);
            if (canChange) {
                fn_80059A3C(15, &corners);
            }
            break;
        case 4:
            fn_80253EDC(handle, element, 6, &corners);
            if (canChange) {
                fn_80059A3C(16, &corners);
            }
            break;
        case 12: {
            fn_80253EDC(handle, element, 6, &corners);
            fn_8015C308(0x17, reinterpret_cast<const void *>(lbl_8063D4F8->_108_28_27 + 1));
            fn_8015C308(0x18, reinterpret_cast<const void *>(3));
            fn_80250134(0x309E,
                        corners._00[0],
                        corners._10[0] - 3.0f,
                        corners._00[1] - corners._00[0],
                        corners._10[2] - corners._10[0],
                        0xFFFFFF00 | getAlpha(element));
            break;
        }
    }
}

// TODO Name: callback of layout 10 before it draws an element. Darkens the buttons that change nothing.
static void fn_800A92F8(s16 handle, Unk802540F8 *element) {
    int button = 10;
    Unk8011C974 *rules = fn_8011C974();
    BOOL isOff = FALSE;
    s32 id;
    Unk80058FD4 corners;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 24: button++;
        case 23: button++;
        case 22: button++;
        case 21: button++;
        case 20: button++;
        case 19: button++;
        case 18: button++;
        case 17: button++;
        case 16: button++;
        case 15: button++;
        case 14: button++;
        case 13:
            fn_80253EDC(handle, element, 6, &corners);
            fn_80059A3C(button, &corners);
            break;
        case 1:
            if (rules->_008a._00 == 100) {
                isOff = TRUE;
            }
            break;
        case 2: {
            u8 tens = rules->_008a._00 % 100 / 10;
            if (rules->_008a._00 + 10 <= 100 || (tens == 9 && rules->_008a._00 + 10 > 100)) {
                isOff = FALSE;
            } else {
                isOff = TRUE;
            }
            break;
        }
        case 3:
            if (rules->_008a._00 + 1 > 100) {
                isOff = TRUE;
            }
            break;
        case 4:
            if (rules->_008a._02 == 100) {
                isOff = TRUE;
            }
            break;
        case 5: {
            u8 tens = rules->_008a._02 % 100 / 10;
            if (rules->_008a._02 + 10 <= 100 || (tens == 9 && rules->_008a._02 + 10 > 100)) {
                isOff = FALSE;
            } else {
                isOff = TRUE;
            }
            break;
        }
        case 6:
            if (rules->_008a._02 + 1 > 100) {
                isOff = TRUE;
            }
            break;
        case 7: {
            u8 hundreds = rules->_008a._00 / 100;
            if (hundreds == 0) {
                isOff = TRUE;
            }
            break;
        }
        case 8: {
            u8 tens = rules->_008a._00 % 100 / 10;
            if (rules->_008a._00 != 100 && tens == 0) {
                isOff = TRUE;
            }
            break;
        }
        case 9: {
            u8 ones = rules->_008a._00 % 10;
            if (rules->_008a._00 == 1 && ones == 1) {
                isOff = TRUE;
            }
            break;
        }
        case 10: {
            u8 hundreds = rules->_008a._02 / 100;
            if (hundreds == 0) {
                isOff = TRUE;
            }
            break;
        }
        case 11: {
            u8 tens = rules->_008a._02 % 100 / 10;
            if (rules->_008a._02 != 100 && tens == 0) {
                isOff = TRUE;
            }
            break;
        }
        case 12: {
            u8 ones = rules->_008a._02 % 10;
            if (rules->_008a._02 == 1 && ones == 1) {
                isOff = TRUE;
            }
            break;
        }
    }
    if (isOff) {
        element->_0c._2 = element->_0c._3 = element->_0c._4 = 0x80;
    }
}

// TODO Name: callback of layout 11 before it draws an element. Darkens the buttons that change nothing.
static void fn_800A9688(s16 handle, Unk802540F8 *element) {
    Unk8011C974 *rules = fn_8011C974();
    u8 isOff = FALSE;
    u16 highest = rules->_008a._02 * 6;
    u16 lowest = rules->_008a._00 * 6;
    s32 id;
    Unk80058FD4 corners;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 1:
            if (rules->_008a._04 + 100 > highest) {
                isOff = TRUE;
            }
            fn_80253EDC(handle, element, 6, &corners);
            fn_80059A3C(10, &corners);
            break;
        case 2:
            if (rules->_008a._04 + 10 > highest) {
                isOff = TRUE;
            }
            fn_80253EDC(handle, element, 6, &corners);
            fn_80059A3C(11, &corners);
            break;
        case 3:
            if (rules->_008a._04 + 1 > highest) {
                isOff = TRUE;
            }
            fn_80253EDC(handle, element, 6, &corners);
            fn_80059A3C(12, &corners);
            break;
        case 4:
            isOff = rules->_008a._04 - 100 < lowest;
            fn_80253EDC(handle, element, 6, &corners);
            fn_80059A3C(13, &corners);
            break;
        case 5:
            isOff = rules->_008a._04 - 10 < lowest;
            fn_80253EDC(handle, element, 6, &corners);
            fn_80059A3C(14, &corners);
            break;
        case 6:
            isOff = rules->_008a._04 - 1 < lowest;
            fn_80253EDC(handle, element, 6, &corners);
            fn_80059A3C(15, &corners);
            break;
    }
    if (isOff) {
        element->_0c._2 = element->_0c._3 = element->_0c._4 = 0x80;
    }
}

// TODO Name: callback of layout 12 before it draws an element. Darkens the buttons that change nothing.
static void fn_800A98A8(s16 handle, Unk802540F8 *element) {
    Unk8011C974 *rules = fn_8011C974();
    u8 isOff = FALSE;
    s32 id;
    Unk80058FD4 corners;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 1:
            if (lbl_8063D4F8->_108_24_23 == 2) {
                if (rules->_008a._0a == 0) {
                    isOff = TRUE;
                } else if (rules->_008a._0a + 10 <= 99) {
                    isOff = FALSE;
                } else {
                    isOff = TRUE;
                }
            } else {
                if (rules->_008a._08 == 0) {
                    isOff = TRUE;
                } else {
                    isOff = rules->_008a._08 + 10 > 99;
                }
            }
            fn_80253EDC(handle, element, 6, &corners);
            fn_80059A3C(10, &corners);
            break;
        case 2:
            if (lbl_8063D4F8->_108_24_23 == 2) {
                if (rules->_008a._0a == 0) {
                    isOff = TRUE;
                } else if (rules->_008a._0a + 1 <= 99) {
                    isOff = FALSE;
                } else {
                    isOff = TRUE;
                }
            } else {
                if (rules->_008a._08 == 0) {
                    isOff = TRUE;
                } else {
                    isOff = rules->_008a._08 + 1 > 99;
                }
            }
            fn_80253EDC(handle, element, 6, &corners);
            fn_80059A3C(11, &corners);
            break;
        case 3:
            if (lbl_8063D4F8->_108_24_23 == 2) {
                u8 tens = rules->_008a._0a / 10;
                if (rules->_008a._0a - 10 > 0 || (tens == 1 && rules->_008a._0a - 10 == 0)) {
                    isOff = FALSE;
                } else {
                    isOff = TRUE;
                }
            } else {
                isOff = rules->_008a._08 - 10 < 20;
            }
            fn_80253EDC(handle, element, 6, &corners);
            fn_80059A3C(12, &corners);
            break;
        case 4:
            if (lbl_8063D4F8->_108_24_23 == 2) {
                if (rules->_008a._0a - 1 <= 0) {
                    isOff = TRUE;
                }
            } else {
                if (rules->_008a._08 - 1 < 20) {
                    isOff = TRUE;
                }
            }
            fn_80253EDC(handle, element, 6, &corners);
            fn_80059A3C(13, &corners);
            break;
    }
    if (isOff) {
        element->_0c._2 = element->_0c._3 = element->_0c._4 = 0x80;
    }
}

// TODO Name: callback of layout 13 before it draws an element. Darkens the buttons that change nothing.
static void fn_800A9B70(s16 handle, Unk802540F8 *element) {
    Unk8011C974 *rules = fn_8011C974();
    s32 id;
    Unk80058FD4 corners;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 1: {
            u8 count = rules->_008a._06 % 10;
            if (count == 6 || count == 0) {
                element->_0c._2 = element->_0c._3 = element->_0c._4 = 0x80;
            }
            fn_80253EDC(handle, element, 6, &corners);
            fn_80059A3C(10, &corners);
            break;
        }
        case 2: {
            u8 count = rules->_008a._06 % 10;
            if (count <= 1) {
                element->_0c._2 = element->_0c._3 = element->_0c._4 = 0x80;
            }
            fn_80253EDC(handle, element, 6, &corners);
            fn_80059A3C(11, &corners);
            break;
        }
    }
}

// TODO Name: callback of layout 9 before it draws an element
static void fn_800A9CB0(s16 handle, Unk802540F8 *element) {
    s32 id;
    Unk80058FD4 corners;
    fn_80253EDC(handle, element, 3, &id);
    fn_80253EDC(handle, element, 6, &corners);
    switch (id) {
        case 0:
            if (lbl_8063D4F8->_108_24_23 != 0) {
                fn_80059A3C(20, &corners);
            }
            break;
        case 1:
            if (lbl_8063D4F8->_108_24_23 != 0) {
                fn_80059A3C(21, &corners);
            }
            break;
        case 2:
            if (lbl_8063D4F8->_108_24_23 == 0) {
                fn_80059A3C(22, &corners);
            }
            break;
    }
}

// TODO Name: callback of layout 6 before it draws an element
static void fn_800A9D88(s16 handle, Unk802540F8 *element) {
    s32 id;
    Unk80058FD4 corners;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 0:
            fn_80253EDC(handle, element, 6, &corners);
            fn_80059A3C(1, &corners);
            break;
        case 1: {
            Unk8005AF78 texCoords;
            texCoords._0[0][0] = texCoords._0[0][1] = 0.0f;
            texCoords._0[1][1] = 0.0f;
            texCoords._0[3][0] = 0.0f;
            texCoords._0[2][1] = 1.0f;
            texCoords._0[1][0] = 1.0f;
            texCoords._0[3][1] = 1.0f;
            texCoords._0[2][0] = 1.0f;
            fn_80253F04(handle, element, 2, fn_8005A9F8(27));
            fn_80253F04(handle, element, 1, &texCoords);
            break;
        }
    }
}

// TODO Name: callback of layout 5 before it draws an element. Darkens the arrows that lead to no page.
static void fn_800A9E60(s16 handle, Unk802540F8 *element) {
    s32 id;
    Unk80058FD4 corners;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 0:
            fn_80253EDC(handle, element, 6, &corners);
            fn_80059A3C(2, &corners);
            break;
        case 1:
            fn_80253EDC(handle, element, 6, &corners);
            fn_80059A3C(3, &corners);
            break;
        case 2:
            if (lbl_8063D4F8->_108_28_27 == 0) {
                element->_0c._2 = element->_0c._3 = element->_0c._4 = 0x80;
            }
            break;
        case 3:
            if (lbl_8063D4F8->_108_28_27 == 2) {
                element->_0c._2 = element->_0c._3 = element->_0c._4 = 0x80;
            }
            break;
    }
}

// TODO Name: element callback of layout 14, the question
static void fn_800A9F5C(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 1:
            element->_2 = 0xEF;
            element->_3 = 0xEF;
            element->_4 = 0xEF;
            element->_5 = 0xFF;
            if (lbl_8063D4F8->_0fc >= 0x30 && lbl_8063D4F8->_0fc <= 0x38) {
                element->_24[1] = 9.0f;
                fn_80253EB4(handle, element, 2, 0x2F04);
            } else {
                fn_80253EB4(handle, element, 2, 0x3077);
            }
            fn_80056528();
            break;
    }
}
