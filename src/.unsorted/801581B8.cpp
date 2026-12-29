#include ".unsorted/801581B8.hpp"

#include ".unsorted/8000ADC0.hpp"
#include ".unsorted/800559D4.hpp"
#include ".unsorted/800598F8.hpp"
#include ".unsorted/8007F8C4.hpp"
#include ".unsorted/8011C974.hpp"
#include ".unsorted/80158E50.hpp"
#include ".unsorted/80162784.hpp"
#include ".unsorted/80249D38.hpp"
#include ".unsorted/80250F18.hpp"
#include ".unsorted/80253FEC.hpp"
#include ".unsorted/8038F1CC.hpp"
#include "ds/pokemon.hpp"
#include "gs/GScache.hpp"
#include "gs/GSfsys.hpp"
#include "gs/GSrender.hpp"

#include "common.hpp"

#define SOUND_ID 42

// Values of Unk801581B8::_1C.
enum {
    STATE_OPENING = 0,
    STATE_OPENED  = 1,
    STATE_SHOWN   = 2,
    STATE_CLOSING = 0xF0,
    STATE_CLOSED  = 0xFF,
};

static void fn_80158450(f32 deltaTime);
static void fn_80158644();
static void fn_80158674(s16 handle, Unk8025402C *element);
static void fn_80158C68(s16 handle, Unk802540F8 *element);

/* 0x804875B0 */ static Unk801581B8 lbl_804875B0;
/* 0x804875D8 */ static u16 lbl_804875D8[4][32]; // names of the two sides
/* 0x804876D8 */ static u16 lbl_804876D8[12];
/* 0x804876F0 */ static u16 lbl_804876F0[32];
/* 0x8063D5A0 */ static Unk801581B8 *lbl_8063D5A0 = &lbl_804875B0;

// TODO Replace with an accessor of GSvideo once its header has one.
class VideoAccess : public GSrender {
public:
    // The seconds that the video has run for.
    static f64 getTime() {
        VideoAccess *video = static_cast<VideoAccess *>(GSrender::sInstance);
        return video->_a0 / video->getRefreshRate();
    }
};

// TODO Name: called once, by fn_800559D4. Marks the screen as closed.
void fn_801581B8() {
    lbl_8063D5A0->_08 = NULL;
    lbl_8063D5A0->_12 = -1;
    lbl_8063D5A0->_18 = 0;
    lbl_8063D5A0->_14 = NULL;
    lbl_8063D5A0->_0C = -1;
    lbl_8063D5A0->_1C = STATE_CLOSED;
    lbl_8063D5A0->_00 = 0.0;
    lbl_8063D5A0->_10 = 0;
}

// TODO Loads the layout and stores what the screen shows: the title, the text of element 2 and the flag for element 3.
void fn_80158208(s32 arg0, const u16 *arg1, u8 arg2) {
    lbl_8063D5A0->_18 = arg0;
    lbl_8063D5A0->_14 = arg1;
    lbl_8063D5A0->_10 = arg2;
    lbl_8063D5A0->_0C = fn_80253F6C(NULL, NULL, -1);
    GSfsys::loadFsysEntry(0x409, 0xBCC1A00);
    lbl_8063D5A0->_08 = fn_80055D98(0x409, 0xBCC1A00);
    lbl_8063D5A0->_12 = fn_80253C38(lbl_8063D5A0->_08, NULL, fn_80158674, fn_80158C68, -1, 0, 1, 0);
    GScache::freeFileCacheEntry(0x409, 0xBCC1A00);
    if (fn_80162A90(0x261) == 2) {
        fn_8008A124(0);
    }
}

// TODO Shows the screen that fn_80158208 loaded.
void fn_801582DC() {
    fn_80253DF0(lbl_8063D5A0->_12, 8, 1);
    fn_80253DB0(lbl_8063D5A0->_12, 1, 0);
    fn_80253F6C(fn_80158450, fn_80158644, lbl_8063D5A0->_0C);
    fn_80056458(FALSE);
    fn_800562BC();
    lbl_8063D5A0->_1C = STATE_OPENING;
    lbl_8063D5A0->_1D_7 = 0;
}

// TODO Frees the layout and stops the sound.
void fn_80158364() {
    if (lbl_8063D5A0->_12 != -1) {
        fn_80253CCC(lbl_8063D5A0->_12);
    }
    if (lbl_8063D5A0->_08 != NULL) {
        fn_80055E30(lbl_8063D5A0->_08);
    }
    lbl_8063D5A0->_12 = -1;
    lbl_8063D5A0->_08 = NULL;
    if (lbl_8063D5A0->_0C != -1) {
        fn_80253F8C(lbl_8063D5A0->_0C);
    }
    lbl_8063D5A0->_0C = -1;
    lbl_8063D5A0->_1C = STATE_CLOSED;
    lbl_8063D5A0->_14 = NULL;
    if (fn_80162A90(0x261) == 2) {
        fn_8008A124(2);
    }
    if (lbl_8063D5A0->_1D_7) {
        lbl_8063D5A0->_1D_7 = 0;
        fn_8000B46C(SOUND_ID, 0);
    }
}

// TODO Name: called by fn_8009C1A8 and fn_8011F1C8.
BOOL fn_80158438() {
    return lbl_8063D5A0->_1C == STATE_CLOSED;
}

// TODO Runs the state of the screen, once per frame.
static void fn_80158450(f32) {
    switch (lbl_8063D5A0->_1C) {
        case STATE_OPENING:
            if (fn_800562F8()) {
                if (fn_80162A90(0x261) == 2) {
                    if (fn_8008A124(1)) {
                        lbl_8063D5A0->_1C = STATE_OPENED;
                    }
                } else {
                    lbl_8063D5A0->_1C = STATE_OPENED;
                }
            }
            break;
        case STATE_OPENED:
            lbl_8063D5A0->_1C = STATE_SHOWN;
            lbl_8063D5A0->_00 = VideoAccess::getTime();
            lbl_8063D5A0->_1D_7 = 1;
            fn_8000B170(SOUND_ID, 0, 1.0f);
            break;
        case STATE_SHOWN: {
            BOOL arg3 = fn_80162A90(0x261) == 2;
            if (VideoAccess::getTime() - lbl_8063D5A0->_00 >= 7.5) {
                lbl_8063D5A0->_1C = STATE_CLOSING;
                fn_80056274();
            } else if (fn_80059A6C(0x4000000, 0, 0, arg3) || fn_80059A6C(0x4000000, 1, 0, arg3)) {
                lbl_8063D5A0->_1C = STATE_CLOSING;
                fn_80056274();
            }
            break;
        }
        case STATE_CLOSING:
            if (fn_800562F8()) {
                lbl_8063D5A0->_1C = STATE_CLOSED;
                lbl_8063D5A0->_1D_7 = 0;
                fn_8000B46C(SOUND_ID, 0);
            }
            break;
        case STATE_CLOSED: break;
    }
}

// TODO Name: the second callback given to fn_80253F6C.
static void fn_80158644() {
    if (fn_80162A90(0x261) == 2) {
        fn_8008A27C();
    }
}

// TODO Sets the text and the position of an element of the layout.
static void fn_80158674(s16 handle, Unk8025402C *element) {
    Unk8011C974 *rules = fn_8011C974();
    u32 id;
    void *value;
    Unk80250F18_88 *text;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 0:
            fn_80253E8C(handle, element, 5, &value);
            text = static_cast<Unk80250F18_88 *>(value);
            text->_0 = lbl_804876F0;
            if (fn_80162A90(0x261) == 3) {
                fn_802503D8(0x29F5, text->_0);
            } else if (fn_80162A90(0x261) == 2) {
                fn_802503D8(0x29F4, text->_0);
            } else {
                fn_802503D8(0x29F6, text->_0);
            }
            text->_4.r = 0xFF;
            text->_4.g = element->_3;
            text->_4.b = 0x60;
            text->_4.a = element->_5;
            text->_9 = 0x84;
            fn_80253EB4(handle, element, 2, -2);
            break;
        case 2:
            element->_24[0] = -150.0f;
            fn_8015C308(14, lbl_8063D5A0->_14);
            fn_80253EB4(handle, element, 2, 0x5213);
            break;
        case 3:
            if (lbl_8063D5A0->_10) {
                fn_80253EB4(handle, element, 2, 0x5214);
            } else if (rules->_0008 == 2) {
                fn_80253EB4(handle, element, 2, 0x2A5E);
            } else if (rules->_0008 == 1) {
                fn_80253EB4(handle, element, 2, 0x2A5F);
            } else if (rules->_0008 == 4) {
                fn_80253EB4(handle, element, 2, 0x5214);
            }
            break;
        case 4:
            element->_24[0] = -55.0f;
            element->_24[1] = 12.0f;
            element->_24[3] = 35.0f;
            fn_80253E8C(handle, element, 5, &value);
            text = static_cast<Unk80250F18_88 *>(value);
            text->_0 = lbl_804876D8;
            fn_802503D8(0x2A5A, text->_0);
            text->_4.r = 0xFF;
            text->_4.g = 0x46;
            text->_4.b = 0x1E;
            text->_4.a = element->_5;
            text->_9 = 0x84;
            fn_80253EB4(handle, element, 2, -2);
            break;
        case 7:
            if (fn_80162A90(0x261) != 2) {
                element->_24[0] = -165.0f;
                element->_24[1] = 85.0f;
                element->_24[3] = 60.0f;
            }
            fn_80253E8C(handle, element, 5, &value);
            text = static_cast<Unk80250F18_88 *>(value);
            text->_0 = lbl_804875D8[0];
            fn_8015C308(81, rules->_4984[0]._000._004);
            fn_802503D8(0x2A59, text->_0);
            text->_4.r = 0xFF;
            text->_4.g = 0xFF;
            text->_4.b = 0xFF;
            text->_4.a = element->_5;
            text->_9 = 0x84;
            fn_80253EB4(handle, element, 2, -2);
            break;
        case 6:
            if (fn_80162A90(0x261) != 2) {
                element->_24[0] = -65.0f;
                element->_24[1] = 215.0f;
                element->_24[3] = 60.0f;
            }
            fn_80253E8C(handle, element, 5, &value);
            text = static_cast<Unk80250F18_88 *>(value);
            text->_0 = lbl_804875D8[1];
            fn_8015C308(81, rules->_3bac[0]._000._004);
            fn_802503D8(0x2A59, text->_0);
            text->_4.r = 0xFF;
            text->_4.g = 0xFF;
            text->_4.b = 0xFF;
            text->_4.a = element->_5;
            text->_9 = 0x84;
            fn_80253EB4(handle, element, 2, -2);
            break;
        case 8:
            if (fn_80162A90(0x261) == 2) {
                fn_80253E8C(handle, element, 5, &value);
                text = static_cast<Unk80250F18_88 *>(value);
                text->_0 = lbl_804875D8[2];
                if (rules->_4984[0]._000._1d0[14] == 0xFFFF) {
                    BoxPokemon *boxMon = rules->_4984[0]._1fc[0].boxMon();
                    fn_8015C308(21,
                                fn_802502F4(lbl_8063CE34.speciesData.fn_80391F94(
                                    BoxPokemon_GetValue(boxMon, MON_DATA_SPECIES, NULL))));
                } else {
                    fn_8015C308(21, fn_802502F4(lbl_8063CE34.speciesData.fn_80391F94(rules->_4984[0]._000._1d0[14])));
                }
                fn_8015C308(81, fn_802502F4(rules->_4984[0]._000._01c));
                fn_802503D8(0x2A59, text->_0);
                text->_4.r = 0xFF;
                text->_4.g = 0xFF;
                text->_4.b = 0xFF;
                text->_4.a = element->_5;
                text->_9 = 0x84;
                fn_80253EB4(handle, element, 2, -2);
            } else {
                fn_80253EB4(handle, element, 2, 0);
            }
            break;
        case 5:
            if (fn_80162A90(0x261) == 2) {
                fn_80253E8C(handle, element, 5, &value);
                text = static_cast<Unk80250F18_88 *>(value);
                text->_0 = lbl_804875D8[3];
                if (rules->_3bac[0]._000._1d0[14] == 0xFFFF) {
                    BoxPokemon *boxMon = rules->_3bac[0]._1fc[0].boxMon();
                    fn_8015C308(21,
                                fn_802502F4(lbl_8063CE34.speciesData.fn_80391F94(
                                    BoxPokemon_GetValue(boxMon, MON_DATA_SPECIES, NULL))));
                } else {
                    fn_8015C308(21, fn_802502F4(lbl_8063CE34.speciesData.fn_80391F94(rules->_3bac[0]._000._1d0[14])));
                }
                fn_8015C308(81, fn_802502F4(rules->_3bac[0]._000._01c));
                fn_802503D8(0x2A59, text->_0);
                text->_4.r = 0xFF;
                text->_4.g = 0xFF;
                text->_4.b = 0xFF;
                text->_4.a = element->_5;
                text->_9 = 0x84;
                fn_80253EB4(handle, element, 2, -2);
            } else {
                fn_80253EB4(handle, element, 2, 0);
            }
            break;
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16: fn_80253EB4(handle, element, 2, 0); break;
    }
}

// TODO Draws the title, and sets the color of element 4.
static void fn_80158C68(s16 handle, Unk802540F8 *element) {
    Unk8011C974 *rules = fn_8011C974();
    s32 id;
    f32 corners[8];
    fn_80253EDC(handle, element, 3, &id);
    fn_80253EDC(handle, element, 6, corners);
    switch (id) {
        case 1: {
            u32 message;
            if (fn_80162A90(0x261) == 2 && rules->_001b == 1) {
                message = 0x521A;
            } else {
                switch (lbl_8063D5A0->_18) {
                    case 0: message = 0x50C2; break;
                    case 1: message = 0x50CD; break;
                    case 2: message = 0x46CE; break;
                    case 3: message = 0x46D0; break;
                }
            }
            fn_802501AC(fn_802502F4(message),
                        0,
                        corners[0],
                        corners[4],
                        corners[1] - corners[0],
                        corners[6] - corners[4],
                        0xFFFFFF00 | element->_0c._5);
            break;
        }
        case 4: {
            GScolor<u8> color(0xFF, 0xFF, 0xFF, 0xFF);
            fn_802505F0(1, color);
        }
            element->_88 |= 1;
            if (handle & 0x8000) {
                GScolor<u8> color(1, 1, 1, 0xFF);
                fn_802505F0(1, color);
            }
            break;
    }
}
