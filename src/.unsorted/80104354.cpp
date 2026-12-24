#include ".unsorted/80104354.hpp"

#include ".unsorted/8000748C.hpp"
#include ".unsorted/800097D8.hpp"
#include ".unsorted/8000ADC0.hpp"
#include ".unsorted/8005018C.hpp"
#include ".unsorted/80050324.hpp"
#include ".unsorted/800559D4.hpp"
#include ".unsorted/800598F8.hpp"
#include ".unsorted/8006E554.hpp"
#include ".unsorted/8009C1A8.hpp"
#include ".unsorted/800AA470.hpp"
#include ".unsorted/800D7C90.hpp"
#include ".unsorted/800E4234.hpp"
#include ".unsorted/800E96C4.hpp"
#include ".unsorted/801166F8.hpp"
#include ".unsorted/8011B19C.hpp"
#include ".unsorted/8011C974.hpp"
#include ".unsorted/8011E1FC.hpp"
#include ".unsorted/8012F0D8.hpp"
#include ".unsorted/80131CF0.hpp"
#include ".unsorted/8013A930.hpp"
#include ".unsorted/8013F044.hpp"
#include ".unsorted/80158E50.hpp"
#include ".unsorted/8015D390.hpp"
#include ".unsorted/80162784.hpp"
#include ".unsorted/80162B70.hpp"
#include ".unsorted/80164E3C.hpp"
#include ".unsorted/80226364.hpp"
#include ".unsorted/8024052C.hpp"
#include ".unsorted/80249D38.hpp"
#include ".unsorted/80250F18.hpp"
#include ".unsorted/8038F1CC.hpp"
#include "gs/GScache.hpp"
#include "gs/GSfsys.hpp"
#include "gs/GShierarchyModule.hpp"
#include "gs/GSmath.hpp"
#include "gs/GSmem.hpp"
#include "gs/GSobject.hpp"
#include "gs/GSrender.hpp"
#include "gs/GSscene.hpp"
#include "gs/GSsceneData.hpp"
#include "gs/render/GSrenderTarget.hpp"
#include "gs/scene/GScamera.hpp"
#include "gs/scene/GSnull.hpp"
#include "gs/scene/GSparticle.hpp"

#include <string.h>

#include "common.hpp"

/* 0x803FC1D8 */ static const u32 lbl_803FC1D8[] = {0x4C4, 0x4C6, 0x4C8, 0x4C5, 0x4C7};

/* 0x8041AAC8 */ u16 lbl_8041AAC8[3][6] = {
    {0x5060, 0x5061, 0x5062, 0x5063, 0x5064, 0x5065},
    {0x5066, 0x5067, 0x5068, 0x5069, 0x506A, 0x506B},
    {0x506C, 0x506D, 0x506E, 0x506F, 0x5070, 0x5071}
};
/* 0x8041AAEC */ static u16 lbl_8041AAEC[3][6] = {
    {0x5075, 0x5076, 0x5077, 0x5078, 0x5079, 0x507A},
    {0x507B, 0x507C, 0x507D, 0x507E, 0x507F, 0x5080},
    {0x5081, 0x5082, 0x5083, 0x5084, 0x5085, 0x5086}
};
/* 0x8041AB10 */ static u16 lbl_8041AB10[] = {0x45D7, 0x45D8, 0x45D9, 0x45DC, 0x45DD, 0x45DE, 0x45DF, 0x45E3,
                                              0x45E4, 0x45E5, 0x45E6, 0x45E7, 0x45E8, 0x45E9, 0x45EA, 0x45EB,
                                              0x45EC, 0x45ED, 0x45EE, 0x45EF, 0x45F0, 0x45F1, 0x45F2, 0};

/* 0x80480D40 */ static menuRootMenu lbl_80480D40;
/* 0x8063D540 */ menuRootMenu *lbl_8063D540 = &lbl_80480D40;

/* 0x8063EF48 */ Unk80058EA0 *lbl_8063EF48;
/* 0x8063EF50 */ f64 lbl_8063EF50; // time at which the state started, in seconds
/* 0x8063EF58 */ static GSparticle *lbl_8063EF58;

/* 0x8049362C */ extern GSvec lbl_8049362C;
/* 0x8063D988 */ extern f32 lbl_8063D988;

// What fn_80059A6C returns for flags below 0x80: the entry under the cursor, with RESULT_PRESSED if a button was
// pressed on it. 0 is no change.
static const u32 RESULT_PRESSED = 0x80000000;
static const u16 RESULT_CANCELLED = 0xFFFF;

// Entries that every screen numbers alike.
enum {
    ENTRY_ABOVE = 0x50, // above the first line of a list
    ENTRY_BELOW = 0x5A, // below its last line
    ENTRY_BACK  = 0x63, // the back button
};

// Sounds of the entries, for fn_8005A4CC.
enum {
    BUTTON_SOUND_NONE,
    BUTTON_SOUND_PRESS,
    BUTTON_SOUND_BACK,
    BUTTON_SOUND_MOVE,
};

enum {
    SOUND_REFUSED = 0x222,
    SOUND_SCROLL  = 0x223,
    SOUND_OPENING = 0x226,
    SOUND_COUPONS = 0x228,
    SOUND_GIFT    = 0x22A,
    SOUND_FADE    = 0x233,
};

// Layouts of menuRootMenu::_084 that several screens share.
enum {
    LAYOUT_BACK     = 7,
    LAYOUT_ARROWS   = 8,
    LAYOUT_TITLE    = 9,
    LAYOUT_ANSWERS  = 27,
    LAYOUT_COUPONS  = 28,
    LAYOUT_POINTERS = 29,
};

// Positions of a message, for showMessage.
enum {
    MESSAGE_Y     = 0x154,
    MESSAGE_Y_LOW = 0x164, // while menuRootMenu::_220_11 is 0
};

// Variables of the save, for fn_80162A90 and fn_80162940.
enum {
    VARIABLE_SCREEN  = 6, // screen that the menu opens on
    VARIABLE_VISIT   = 7, // progress of the introductions
    VARIABLE_COUPONS = 8,
    VARIABLE_RESULT  = 0x199, // result that the third submenu announces
};

static const u32 MAX_COUPONS = 999999;

// Frames for which the notice of a finished save stays, unless a button is pressed.
static const u16 SAVE_NOTICE_FRAMES = 300;

// TODO GSobject, GSnull and GSvideo have no accessor for these members yet. Only the helpers below read them at their
// offset; they go away once the classes have the accessors.
template <typename T>
static inline T &engineMember(const void *object, u32 offset) {
    return *(T *)((u8 *)object + offset);
}

static inline u16 &getObjectFlags(GSobject *object) {
    return engineMember<u16>(object, 0xDC);
}

static inline u16 getNodeCount(const GSobject *object) {
    return engineMember<const u16>(object, 0xDE);
}

static inline bool hasAnimation(const GSnull *node) {
    return engineMember<GSanimationPlayer *const>(node, 0x4) != NULL;
}

static inline GSnull **getNodes(GSobject *object) {
    return engineMember<GSnull **>(object, 0x8);
}

static inline const GSvec &getPosition(GSobject *object) {
    GSnull **nodes = getNodes(object);
    if (nodes && nodes[0]) {
        return nodes[0]->getLocalTranslation();
    }
    return lbl_8049362C;
}

// TODO Replace with accessors of GSnull once its header has them.
class NodeAccess : public GSnull {
public:
    static void setLocalTranslation(GSnull *node, const GSvec &translation) {
        static_cast<NodeAccess *>(node)->mLocalTranslation = translation;
        node->markNeedsUpdate(true);
    }

    static void setLocalRotation(GSnull *node, const GSquat &rotation) {
        NodeAccess *access = static_cast<NodeAccess *>(node);
        access->mLocalRotationQuat = rotation;
        access->mFlags &= ~FLAG_UPDATE_LOCAL_ROTATION_QUAT;
        node->markNeedsUpdate(true);
    }

    static void setLocalScale(GSnull *node, const GSvec &scale) {
        NodeAccess *access = static_cast<NodeAccess *>(node);
        access->mLocalScale = scale;
        fn_800E0244(&access->mLocalScale.x);
        fn_800E0244(&access->mLocalScale.y);
        fn_800E0244(&access->mLocalScale.z);
        node->markNeedsUpdate(true);
    }
};

static inline f64 &getTotalTime(GSvideo *video) {
    return engineMember<f64>(video, 0xA0);
}

// Starts a message, at MESSAGE_Y or MESSAGE_Y_LOW; fn_802502E4 returns whether it is still shown.
static inline void showMessage(u32 message, s32 y) {
    fn_8025009C(message, 0x28, y, 0, 0, 0xFFFFFFFF, 6, 1);
}

// Shows or hides a layout of menuRootMenu::_084.
static inline void showLayout(s32 index, BOOL isShown) {
    fn_80253DF0(lbl_8063D540->_084[index], 8, isShown);
}

// Plays an animation of a layout of menuRootMenu::_084.
static inline void playLayout(s32 index, u32 animation) {
    fn_80253DB0(lbl_8063D540->_084[index], animation, 0);
}

static inline void setParticleFlags(GSparticle *particle) {
    particle->_104 |= 0x80;
    if (particle->_138) {
        particle->_138->_148 &= ~0x10;
    }
    if (particle->_138) {
        particle->_138->_148 |= 0x8;
    }
}

static inline f32 atan2Float(f32 y, f32 x) {
    return atan2(y, x);
}

// Moves the angle into the turn that contains center.
static inline f32 wrapAngle(f32 angle, f32 center, f32 period) {
    s32 turns = center / period;
    f32 low;
    f32 high;
    if (center < 0.f) {
        high = turns * period;
        low = (turns - 1) * period;
    } else {
        low = turns * period;
        high = (turns + 1) * period;
    }
    while (angle < low) {
        angle += period;
    }
    while (angle > high) {
        angle -= period;
    }
    return angle;
}

// TODO Clears the handles and the members of the menu.
void fn_80104354() {
    for (u32 i = 0; i < 32; i++) {
        lbl_8063D540->_004[i] = NULL;
        lbl_8063D540->_084[i] = -1;
    }
    lbl_8063D540->_0c4 = -1;
    lbl_8063D540->_0ec = 0;
    lbl_8063D540->_0f0 = NULL;
    lbl_8063D540->_0f4 = NULL;
    lbl_8063D540->_165 = 1;
    lbl_8063D540->_166 = 1;
    lbl_8063D540->_167 = 0;
    lbl_8063D540->_114 = -1;
    fn_8013F044();
}

// TODO Loads the layouts, registers their callbacks and picks the first state from variable 6.
void fn_801043E0() {
    BOOL fade = TRUE;
    lbl_8063D540->_114 = 0;
    lbl_8063D540->_160 = 7;
    switch (fn_80162A90(VARIABLE_SCREEN)) {
        case 1:
        case 10:
        case 12:
        case 13: break;
        case 5:
            if (fn_80162A90(0x261) == 2 && (fn_80162A90(0x260) == 1 || fn_80162A90(0x260) == 2)) {
                break;
            }
            // fall through
        default: fn_800563EC(lbl_8063D540->_160, 1); break;
    }
    GSfsys::loadFsys(lbl_803FC1D8[fn_80058BA4()]);
    GSfsys::loadFsys(0x402);
    GSfsys::loadFsys(0x3FC);
    GSfsys::loadFsys(0x3F1);
    GSfsys::loadFsys(0x3FF);
    lbl_8063D540->_004[0] = fn_80055D98(0x3FF, 0x1CE81A00);
    lbl_8063D540->_004[1] = fn_80055D98(0x3F1, 0x19B21A00);
    lbl_8063D540->_004[2] = fn_80055D98(0x3F1, 0x19691A00);
    lbl_8063D540->_004[3] = fn_80055D98(0x3F1, 0x19691A00);
    lbl_8063D540->_004[4] = fn_80055D98(0x3F1, 0x19691A00);
    lbl_8063D540->_004[5] = fn_80055D98(0x3F1, 0x19691A00);
    lbl_8063D540->_004[6] = fn_80055D98(0x3F1, 0x1CEA1A00);
    lbl_8063D540->_004[7] = fn_80055D98(0xE, 0x44E1A00);
    lbl_8063D540->_004[8] = fn_80055D98(0xE, 0x44F1A00);
    lbl_8063D540->_004[9] = fn_80055D98(0xE, 0x19A51A00);
    lbl_8063D540->_004[10] = fn_80055D98(0x3F1, 0x19691A00);
    lbl_8063D540->_004[11] = fn_80055D98(0x3F1, 0x19691A00);
    lbl_8063D540->_004[12] = fn_80055D98(0x3F1, 0x19691A00);
    lbl_8063D540->_004[13] = fn_80055D98(0x3FF, 0x1CE71A00);
    lbl_8063D540->_004[14] = fn_80055D98(0x3FF, 0x1CE81A00);
    lbl_8063D540->_004[15] = fn_80055D98(0x3FF, 0x1CE91A00);
    lbl_8063D540->_004[16] = fn_80055D98(0x3FF, 0x1CE91A00);
    lbl_8063D540->_004[17] = fn_80055D98(0x3FF, 0x1CE91A00);
    lbl_8063D540->_004[18] = fn_80055D98(0x3F1, 0x19691A00);
    lbl_8063D540->_004[19] = fn_80055D98(0x3F1, 0x19691A00);
    lbl_8063D540->_004[20] = fn_80055D98(0x3F1, 0x21461A00);
    lbl_8063D540->_004[21] = fn_80055D98(0x3F1, 0x21391A00);
    lbl_8063D540->_004[22] = fn_80055D98(0x3F1, 0x196A1A00);
    lbl_8063D540->_004[23] = fn_80055D98(0x3F1, 0x21481A00);
    lbl_8063D540->_004[24] = fn_80055D98(0x3F1, 0x21491A00);
    lbl_8063D540->_004[25] = fn_80055D98(0x3F1, 0x21471A00);
    lbl_8063D540->_004[26] = fn_80055D98(0xE, 0x44F1A00);
    lbl_8063D540->_004[27] = fn_80055D98(0x3F1, 0x19691A00);
    lbl_8063D540->_004[28] = fn_80055D98(0x3F1, 0x19691A00);
    lbl_8063D540->_004[29] = fn_80055D98(0x3F1, 0x278B1A00);
    lbl_8063D540->_004[30] = fn_80055D98(0x3FF, 0x273B1A00);
    lbl_8063D540->_004[31] = fn_80055D98(0xE, 0x19A51A00);
    lbl_8063D540->_084[0] = fn_80253C38(lbl_8063D540->_004[0], NULL, fn_80116708, fn_8011670C, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8063D540->_084[1] = fn_80253C38(lbl_8063D540->_004[1], NULL, fn_80116DC4, fn_80116DC8, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8063D540->_084[2] = fn_80253C38(lbl_8063D540->_004[2], NULL, fn_80116FA4, fn_801170B4, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8063D540->_084[3] = fn_80253C38(lbl_8063D540->_004[3], NULL, fn_801172F4, fn_801173F0, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8063D540->_084[4] = fn_80253C38(lbl_8063D540->_004[4], NULL, fn_80117630, fn_801176AC, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8063D540->_084[5] = fn_80253C38(lbl_8063D540->_004[5], NULL, fn_8011785C, fn_801178CC, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8063D540->_084[6] = fn_80253C38(lbl_8063D540->_004[6], NULL, fn_80117B0C, fn_80117BE0, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8063D540->_084[7] = fn_80253C38(lbl_8063D540->_004[7], NULL, fn_80118138, fn_801181B4, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8063D540->_084[8] = fn_80253C38(lbl_8063D540->_004[8], NULL, fn_80118224, fn_801182EC, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8063D540->_084[9] = fn_80253C38(lbl_8063D540->_004[9], NULL, fn_8011838C, fn_80118390, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8063D540->_084[10] =
        fn_80253C38(lbl_8063D540->_004[10], NULL, fn_8011851C, fn_801185E0, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8063D540->_084[11] =
        fn_80253C38(lbl_8063D540->_004[11], NULL, fn_80118790, fn_8011880C, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8063D540->_084[12] =
        fn_80253C38(lbl_8063D540->_004[12], NULL, fn_801189BC, fn_80118A2C, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8063D540->_084[13] =
        fn_80253C38(lbl_8063D540->_004[13], NULL, fn_80118C84, fn_80118D00, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8063D540->_084[14] =
        fn_80253C38(lbl_8063D540->_004[14], NULL, fn_80118E48, fn_80118F84, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8063D540->_084[15] =
        fn_80253C38(lbl_8063D540->_004[15], NULL, fn_8011986C, fn_8011999C, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8063D540->_084[16] =
        fn_80253C38(lbl_8063D540->_004[16], NULL, fn_80119B68, fn_80119DC8, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8063D540->_084[17] =
        fn_80253C38(lbl_8063D540->_004[17], NULL, fn_80119C98, fn_80119DC8, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8063D540->_084[18] =
        fn_80253C38(lbl_8063D540->_004[18], NULL, fn_8009D800, fn_8009D87C, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8063D540->_084[19] =
        fn_80253C38(lbl_8063D540->_004[19], NULL, fn_8009DA2C, fn_8009DAA8, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8063D540->_084[20] =
        fn_80253C38(lbl_8063D540->_004[20], NULL, fn_8009DC58, fn_8009DD08, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8063D540->_084[21] =
        fn_80253C38(lbl_8063D540->_004[21], NULL, fn_8009DDD8, fn_8009E0EC, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8063D540->_084[22] =
        fn_80253C38(lbl_8063D540->_004[22], NULL, fn_8009E324, fn_8009E734, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8063D540->_084[23] =
        fn_80253C38(lbl_8063D540->_004[23], NULL, fn_8009EA08, fn_8009EAA4, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8063D540->_084[24] =
        fn_80253C38(lbl_8063D540->_004[24], NULL, fn_8009EBAC, fn_8009EF28, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8063D540->_084[26] =
        fn_80253C38(lbl_8063D540->_004[26], NULL, fn_8009F53C, fn_8009F604, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8063D540->_084[25] =
        fn_80253C38(lbl_8063D540->_004[25], NULL, fn_8009F21C, fn_8009F510, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8063D540->_084[27] =
        fn_80253C38(lbl_8063D540->_004[27], NULL, fn_80119F94, fn_8011A250, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8063D540->_084[28] =
        fn_80253C38(lbl_8063D540->_004[28], NULL, fn_8011A2F0, fn_8011A36C, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8063D540->_084[29] = fn_80253C38(lbl_8063D540->_004[29], fn_8011A470, NULL, NULL, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8063D540->_084[30] =
        fn_80253C38(lbl_8063D540->_004[30], NULL, fn_8011C788, fn_8011C87C, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8063D540->_084[31] =
        fn_80253C38(lbl_8063D540->_004[31], NULL, fn_8009F080, fn_8009F0E0, 0xFFFFFFFF, 0, TRUE, 0);
    fn_80253DF0(lbl_8063D540->_084[24], 9, 0);
    fn_80253DF0(lbl_8063D540->_084[25], 9, 2);
    lbl_8063D540->_220_15 = 0;
    lbl_8063D540->_12c = 0;
    lbl_8063D540->_0dc = 0;
    lbl_8063D540->_220_4 = 0;
    lbl_8063D540->_15c = 0xFF;
    lbl_8063D540->_0c4 = fn_80253F6C(fn_80106128, fn_80114790, -1);
    if (fn_80162A90(VARIABLE_SCREEN) != 1) {
        lbl_8063D540->fn_80114B5C();
    }
    GSfsys::fn_80249890(0x3FF);
    GScache::freeFsysCacheEntries(0x3FF);
    GSfsys::fn_80249890(0x3F1);
    GScache::freeFsysCacheEntries(0x3F1);
    switch (fn_80162A90(VARIABLE_SCREEN)) {
        case 12:
        case 13: break;
        default:
            fn_800AA508(1, NULL, 0);
            fn_800AAE2C(0);
            break;
    }
    fn_800576B0();
    switch (fn_80162A90(VARIABLE_SCREEN)) {
        case 1:
            lbl_8063D540->_0dc = 1;
            lbl_8063D540->_0e1 = 5;
            fn_80162940(VARIABLE_SCREEN, 2, 1);
            lbl_8063D540->_118 = 0;
            lbl_8063D540->_11c = 0;
            break;
        case 2:
            lbl_8063D540->_0dc = 0x2B;
            lbl_8063D540->_0e1 = 5;
            break;
        case 3: lbl_8063D540->_0dc = 0x30; break;
        case 4: lbl_8063D540->_0dc = 0x37; break;
        case 5:
            lbl_8063D540->_0dc = 0x3D;
            fn_80007524(1, 0);
            if (fn_80162A90(0x260) == 1) {
                fn_80162940(0x260, 0, 1);
                fade = FALSE;
                lbl_8063D540->_0dc = 0x8E;
            }
            if (fn_80162A90(0x260) == 2) {
                fn_80162940(0x260, 0, 1);
                lbl_8063D540->_0dc = 0xCB;
                fn_800579FC(1);
                fade = FALSE;
            }
            break;
        case 6:
            lbl_8063D540->_0dc = 0x45;
            fn_800074E8();
            fn_80162940(0x261, 1, 1);
            break;
        case 7:  lbl_8063D540->_0dc = 0x4A; break;
        case 8:  lbl_8063D540->_0dc = 0x50; break;
        case 9:  lbl_8063D540->_0dc = 0x5F; break;
        case 10: lbl_8063D540->_0dc = 0x107; break;
        case 11: lbl_8063D540->_0dc = 0x119; break;
        case 12:
        case 13:
            lbl_8063D540->_0dc = 0x90;
            fn_800579FC(1);
            lbl_8063D540->_220_15 = 0;
            lbl_8063D540->fn_80114A70(false);
            fn_8012F0D8(2);
            fn_80162940(VARIABLE_SCREEN, 5, 1);
            break;
        case 0:
        default:
            lbl_8063D540->_0dc = 1;
            fn_80162940(VARIABLE_SCREEN, 2, 1);
            break;
    }
    if (fade) {
        fn_800562BC();
    }
    fn_8015D350(0x249);
}

// TODO Frees the layouts.
void fn_80105190() {
    lbl_8063D540->_114 = 0;
    lbl_8063D540->fn_80114CDC();
    for (u32 i = 0; i < 32; i++) {
        if (lbl_8063D540->_004[(u16)i]) {
            fn_80253CCC(lbl_8063D540->_084[(u16)i]);
            fn_80055E30(lbl_8063D540->_004[(u16)i]);
            lbl_8063D540->_084[(u16)i] = -1;
            lbl_8063D540->_004[(u16)i] = NULL;
        }
    }
    fn_80253F8C(lbl_8063D540->_0c4);
    lbl_8063D540->_0c4 = -1;
    fn_800AB9EC();
    GSfsys::fn_80249890(0x3FC);
    GScache::freeFsysCacheEntries(0x3FC);
    GSfsys::fn_80249890(0x402);
    GScache::freeFsysCacheEntries(0x402);
    GSfsys::fn_80249890(lbl_803FC1D8[fn_80058BA4()]);
    GScache::freeFsysCacheEntries(lbl_803FC1D8[fn_80058BA4()]);
}

/* 0x8041ABB0 */ static u8 lbl_8041ABB0[24] = {
    0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0,
};

// TODO Loads and unloads the scenes around the main menu, one step of the state at a time.
void fn_80105298() {
    switch (lbl_8063D540->_0dc) {
        case 0x24:
            if (fn_800562F8()) {
                lbl_8063D540->_0dc = 0x25;
                fn_80056458(FALSE);
            }
            break;
        case 0x25:
            GSfsys::loadFsys(0x6F);
            lbl_8063D540->fn_80114D94();
            fn_800563EC(7, TRUE);
            fn_800562BC();
            lbl_8063D540->_0dc = 0x26;
            break;
        case 0x26:
            if (!lbl_8063D540->fn_80114FCC()) {
                lbl_8063D540->_0dc = 0x27;
            }
            break;
        case 0x27: lbl_8063D540->_0dc = 0x28; break;
        case 0x28:
            lbl_8063D540->_0dc = 0x29;
            fn_80056274();
            break;
        case 0x29:
            if (fn_800562F8()) {
                lbl_8063D540->_0dc = 0x2A;
                lbl_8063D540->fn_80114F50();
            }
            break;
        case 0x2A:
            GSfsys::fn_80249890(0x6F);
            GScache::freeFsysCacheEntries(0x6F);
            lbl_8063D540->fn_80114B5C();
            fn_800562BC();
            lbl_8063D540->_0dc = 0x2B;
            break;
        case 0x34:
            if (lbl_8063D540->_0e1 == 0xFF) {
                if (fn_80253DD0(lbl_8063D540->_084[10]) == 3) {
                    showLayout(10, FALSE);
                    lbl_8063D540->_0dc = 0x2B;
                    fn_80162940(VARIABLE_SCREEN, 3, TRUE);
                    showLayout(LAYOUT_BACK, FALSE);
                    showLayout(LAYOUT_TITLE, FALSE);
                    lbl_8063D540->_0dc = 0x2B;
                    lbl_8063D540->_0e1 = 5;
                }
            } else if (fn_800562F8()) {
                showLayout(10, FALSE);
                lbl_8063D540->_0dc = 0x2B;
                fn_80162940(VARIABLE_SCREEN, 3, TRUE);
                switch (lbl_8063D540->_0e1) {
                    case 1:
                        showLayout(LAYOUT_BACK, FALSE);
                        showLayout(LAYOUT_TITLE, FALSE);
                        lbl_8063D540->_0dc = 0x36;
                        fn_800AB9EC();
                        fn_800579FC(2);
                        fn_8011EC4C();
                        lbl_8063D540->_220_15 = 0;
                        lbl_8063D540->fn_80114A70(false);
                        break;
                    case 2:
                        showLayout(LAYOUT_BACK, FALSE);
                        showLayout(LAYOUT_TITLE, FALSE);
                        lbl_8063D540->_0dc = 0x35;
                        lbl_8063D540->_220_15 = 0;
                        lbl_8063D540->fn_80114A70(false);
                        fn_800AB9EC();
                        fn_800E9838(FALSE);
                        fn_800562BC();
                        fn_800E9F50(0);
                        break;
                }
            }
            break;
        case 0x35:
            if ((u16)fn_800EA338() == 0x8000) {
                lbl_8063D540->_0dc = 0x30;
                fn_800E9E50();
                fn_800AA508(1, NULL, 0);
                fn_800AAE2C(0);
                fn_800562BC();
            }
            break;
        case 0x36:
            if (fn_8012C274()) {
                fn_8011F050();
                fn_800AA508(1, NULL, 0);
                fn_800AAE2C(0);
                fn_80057FB4(2);
                lbl_8063D540->_0dc = 0x30;
                fn_800562BC();
                fn_80162FD4();
                fn_800074E8();
            }
            break;
        case 0x44:
            if (fn_800502BC()) {
                lbl_8063D540->_0dc = 0;
                Unk8011C974 *state = fn_8011C974();
                fn_800578BC();
                lbl_8063F640->fn_802267A8(state->_0010);
            }
            break;
        case 0x8E:
            if (fn_8011C974()->_0000_24 == TRUE) {
                fn_80007524(TRUE, TRUE);
            }
            fn_80056274();
            lbl_8063D540->_0dc = 0x8F;
            fn_80056458(TRUE);
            break;
        case 0x8F:
            if (fn_800562F8()) {
                fn_800563EC(0x21, FALSE);
                fn_800AB9EC();
                fn_800579FC(1);
                showLayout(LAYOUT_BACK, FALSE);
                showLayout(LAYOUT_TITLE, FALSE);
                lbl_8063D540->_220_15 = 0;
                lbl_8063D540->fn_80114A70(false);
                fn_8012F0D8(0);
                lbl_8063D540->_0dc = 0x90;
            }
            break;
        case 0x90: {
            u16 result = fn_8012F684(0);
            switch (result) {
                case 0xFFFF:
                    fn_8011F050();
                    fn_800AA508(1, NULL, 0);
                    fn_800AAE2C(0);
                    fn_80057FB4(1);
                    lbl_8063D540->_0dc = 0x3D;
                    fn_800562BC();
                    fn_800563EC(7, TRUE);
                    break;
                case 1: lbl_8063D540->_0dc = 0x91; break;
            }
            break;
        }
        case 0x91:
            fn_8011F050();
            fn_800AA508(1, NULL, 0);
            fn_800AAE2C(0);
            fn_800E7044();
            lbl_8063D540->_0dc = 0x8D;
            break;
        case 0x18:
            if (!fn_8015E610()) {
                fn_800563EC(0x224, TRUE);
                lbl_80475338.fn_80055064();
                lbl_8063D540->_0dc = 0x1A;
                fn_800562BC();
            } else if (fn_800562F8()) {
                fn_800563EC(0x224, TRUE);
                lbl_80475338.fn_80055064();
                lbl_8063D540->_0dc = 0x1A;
                fn_800562BC();
            }
            break;
        case 0x19: break;
        case 0x1A:
            if (fn_800562F8()) {
                fn_800563EC(0x225, TRUE);
                lbl_8063D540->_0dc = 0x1B;
                fn_8025009C(0x462B, 0x28, 0x150, 0x230, 0x5A, 0xFFFFFFFF, 0, 1);
                lbl_8063EF58 = new GSparticle(GScache::getCachedFile(0x402, 0x237F0A00));
                if (lbl_8063EF58) {
                    NodeAccess::setLocalScale(lbl_8063EF58, GSvec(1.f, 1.f, 1.f));
                    GSparticle *particle = lbl_8063EF58;
                    setParticleFlags(particle);
                    GSparticle *delayed = lbl_8063EF58; // the original reads it before it writes the flags
                    particle->_104 = (particle->_104 | 1) & ~6;
                    delayed->_108 = 0.f;
                    NodeAccess::setLocalTranslation(lbl_8063EF58, GSvec(0.f, 0.f, 0.f));
                    Unk80242A00 *target = static_cast<Unk80242A00 *>(GSrenderTarget::findTarget(2));
                    if (target) {
                        GScamera *camera = reinterpret_cast<GScamera *>(target->_c);
                        GSvec center(11.49f, 8.79f, 7.62f);
                        GSvec eye(9.48f, 8.04f, 75.85f);
                        camera->setLookAt(eye, GSmath::sYAxis, center);
                        if ((camera->_104 & 3) == 1) {
                            camera->_168 = 60.f;
                            camera->_104 |= CAMERA_FLAG_PROJECTION_DIRTY;
                        }
                    }
                }
            }
            break;
        case 0x1B:
            if (!fn_802502E4(0x462B)) {
                fn_800563EC(6, TRUE);
                fn_800AAE2C(1);
                lbl_8063D540->_0dc = 0x1C;
            }
            break;
        case 0x1C:
            if (!fn_800ABAE8()) {
                fn_8000B46C(6, (s32)(0.5f + 5.f * lbl_8063D988));
                fn_800562D0();
                lbl_8063D540->_0dc = 0x1D;
            }
            break;
        case 0x1D:
            if (fn_800562F8()) {
                fn_8000B46C(0x224, 0);
                fn_8000B170(SOUND_OPENING, 0, 1.f);
                fn_800563EC(5, TRUE);
                delete lbl_8063EF58;
                lbl_8063EF58 = NULL;
                lbl_80475338.fn_80054A34(3);
                lbl_80475338.fn_80054E58();
                GSobject *object = lbl_80475338.fn_80055278();
                if (object) {
                    object->startAnimation(0, 0, 0.f, 1.f, false, false, false);
                }
                fn_800562E4();
                lbl_8063D540->_0dc = 0x1E;
                lbl_8063EF50 = getTotalTime(GSrender::sInstance) / GSrender::sInstance->getRefreshRate();
            }
            break;
        case 0x1E:
            if (getTotalTime(GSrender::sInstance) / GSrender::sInstance->getRefreshRate() - lbl_8063EF50 >= 4.0) {
                fn_80056274();
                lbl_8063D540->_0dc = 0x1F;
            }
            break;
        case 0x1F:
            if (fn_800562F8()) {
                fn_8000B46C(SOUND_OPENING, 0);
                lbl_80475338.fn_80055064();
                lbl_80475338.fn_80054A34(1);
                lbl_80475338.fn_80054E58();
                GSobject *object = lbl_80475338.fn_80055278();
                if (object) {
                    object->startAnimation(0, 0, 0.f, 1.f, false, false, false);
                }
                fn_800562BC();
                lbl_8063D540->_0dc = 0x20;
            }
            break;
        case 0x20:
            if (fn_800562F8()) {
                lbl_8063EF50 = getTotalTime(GSrender::sInstance) / GSrender::sInstance->getRefreshRate();
                lbl_8063D540->_0dc = 0x21;
            }
            break;
        case 0x21:
            if (getTotalTime(GSrender::sInstance) / GSrender::sInstance->getRefreshRate() - lbl_8063EF50 >= 6.0) {
                fn_8000B46C(5, (s32)(0.5f + 15.f * lbl_8063D988));
                fn_80056274();
                lbl_8063D540->_0dc = 0x22;
            }
            break;
        case 0x22:
            if (fn_800562F8()) {
                lbl_80475338.fn_80055064();
                lbl_8063D540->fn_80114B5C();
                fn_800562BC();
                lbl_8063D540->_0dc = 0x23;
            }
            break;
        case 0x23:
            if (fn_800562F8()) {
                fn_80055EB4(TRUE);
                lbl_80475338.fn_80055064();
                lbl_8063D540->fn_80114B5C();
                lbl_8063D540->_0dc = 0x2B;
            }
            break;
        case 0x4F:
            if ((s32)fn_8013B03C() == 0xC000) {
                fn_800AA508(1, NULL, 0);
                fn_800AAE2C(0);
                fn_800562BC();
            }
            break;
        case 0x6B: break;
        case 0x78: {
            Unk80058FD4 quad;
            quad._00[0] = quad._00[3] = 150.f;
            quad._00[1] = quad._00[2] = 491.f;
            quad._10[0] = quad._10[1] = 104.f;
            quad._10[2] = quad._10[3] = 317.f;
            fn_800E64E0();
            fn_800E69A4(0, FALSE, TRUE, FALSE);
            fn_800E71B0(0, quad);
            break;
        }
        case 0x6D:          break;
        case 0x83 ... 0x8D:
        case 0x96 ... 0xE3: fn_8009C1A8(); break;
        case 0xE4:
            if (fn_800562F8()) {
                fn_800563EC(0xC, FALSE);
                fn_80162940(VARIABLE_SCREEN, 0xA, TRUE);
                lbl_8063D540->_220_15 = 1;
                lbl_8063D540->fn_80114A70(false);
                fn_800579FC(1);
                fn_8005983C(2);
                fn_800562BC();
                lbl_8063D540->_0dc = 0xE5;
            }
            break;
        case 0xEA:
            if (fn_800562F8()) {
                fn_80059884(2);
                showLayout(20, FALSE);
                showLayout(LAYOUT_BACK, FALSE);
                fn_80162940(VARIABLE_SCREEN, 5, TRUE);
                fn_80057FB4(1);
                fn_800562BC();
                showLayout(LAYOUT_TITLE, FALSE);
                lbl_8063D540->_0e1 = 3;
                if (!fn_80162A90(0x1DD)) {
                    BOOL isComplete = TRUE;
                    for (u16 i = 0; i < 0x14; i++) {
                        if (!lbl_8041ABB0[i]) {
                            break;
                        }
                        u32 counts = fn_8013314C(lbl_8063D540->_168, lbl_8041ABB0[i], 0x30);
                        s32 seen = (counts >> 8) & 0xFF;
                        s32 total = counts & 0xFF;
                        if (seen != total) {
                            isComplete = FALSE;
                        }
                    }
                    if (isComplete) {
                        fn_80162940(0x1DD, 1, TRUE);
                        fn_80162940(0x1DE, 1, TRUE);
                        fn_80162940(0x22F, 1, TRUE);
                        fn_80162940(0x22F, 2, TRUE);
                        fn_80162940(0x83, 1, TRUE);
                    }
                }
                lbl_8063D540->_0dc = 0x3D;
                fn_800563EC(lbl_8063D540->_160, FALSE);
            }
            break;
    }
}

// TODO The states of the main menu.
// TODO Does not match yet: states 0x14D, 0x15D and 0x229 read GSvideo::mHomeMenuActive twice, which a const
// GSvideo::_unkCondition1 avoids.
void fn_80106128(f32) {
    fn_8011B19C();
    if (!fn_8011A970()) {
        switch (lbl_8063D540->_0dc) {
            // TODO States from 1: choice between a new game and a saved one, then of one of the four saves
            case 1:
                lbl_8063D540->_220_14 = 0;
                lbl_8063D540->_0c8[0] = fn_8015F6B0(0);
                lbl_8063D540->_0c8[1] = fn_8015F6B0(1);
                lbl_8063D540->_0c8[2] = fn_8015F6B0(2);
                lbl_8063D540->_0c8[3] = fn_8015F6B0(3);
                for (u16 i = 0; i < 4; i++) {
                    if (lbl_8063D540->_0c8[i]->_0_31) {
                        lbl_8063D540->_220_14 = 1;
                    }
                }
                if (!fn_8015E610()) {
                    lbl_8063EB6E = 1;
                    fn_80057688();
                    lbl_8063D540->_15c = 0xFF;
                    lbl_8063D540->_0d8 = fn_8015F6E0();
                    fn_80164E3C();
                    lbl_8063D540->_0e1 = 5;
                    lbl_8063D540->_0dc = 0x18;
                    fn_80056344();
                    fn_80056458(TRUE);
                } else {
                    showLayout(13, TRUE);
                    playLayout(13, 6);
                    showLayout(LAYOUT_BACK, TRUE);
                    playLayout(LAYOUT_BACK, 4);
                    showLayout(LAYOUT_TITLE, TRUE);
                    playLayout(LAYOUT_TITLE, 2);
                    lbl_8063D540->_12c = 0xF;
                    lbl_8063D540->_0dc = 2;
                }
                break;
            case 2:
                if (fn_80253DD0(lbl_8063D540->_084[13]) == 3) {
                    lbl_8063D540->_0dc = 3;
                    fn_800598F8(0, 0);
                    fn_800599C0(ENTRY_BACK);
                    if (!lbl_8063D540->_220_14) {
                        fn_800599C8(2, 0, 0, ENTRY_BACK, ENTRY_BACK, 0);
                        fn_800599C8(ENTRY_BACK, 2, 2, 0, 0, 0);
                    } else {
                        fn_800599C8(1, 0, 0, 2, ENTRY_BACK, 0);
                        fn_800599C8(2, 0, 1, ENTRY_BACK, ENTRY_BACK, 0);
                        fn_800599C8(ENTRY_BACK, 2, 1, 0, 0, 0);
                    }
                    if (lbl_8063D540->_220_14) {
                        lbl_8063D540->_0e0 = 1;
                    } else {
                        lbl_8063D540->_0e0 = 2;
                    }
                }
                break;
            case 3: {
                lbl_8063EB6E = 1;
                u32 result = fn_80059A6C(1, lbl_8063D540->_0e0, 0, 1);
                if (result) {
                    if (result & RESULT_PRESSED) {
                        switch ((u16)result) {
                            case 1:
                                if (lbl_8063D540->_220_14) {
                                    playLayout(13, 2);
                                    playLayout(LAYOUT_BACK, 2);
                                    lbl_8063D540->_0dc = 4;
                                    lbl_8063D540->_0e1 = 1;
                                }
                                break;
                            case 2:
                                playLayout(13, 3);
                                playLayout(LAYOUT_BACK, 2);
                                lbl_8063D540->_0dc = 4;
                                lbl_8063D540->_0e1 = 2;
                                break;
                            case ENTRY_BACK:
                            case RESULT_CANCELLED:
                                playLayout(13, 4);
                                playLayout(LAYOUT_BACK, 1);
                                lbl_8063D540->_0dc = 4;
                                lbl_8063D540->_0e1 = 0;
                                break;
                        }
                    } else {
                        switch (result) {
                            case 1:
                                playLayout(13, 0);
                                playLayout(LAYOUT_BACK, 2);
                                break;
                            case 2:
                                playLayout(13, 1);
                                playLayout(LAYOUT_BACK, 2);
                                break;
                            case ENTRY_BACK:
                                playLayout(13, 4);
                                playLayout(LAYOUT_BACK, 0);
                                break;
                        }
                    }
                }
                break;
            }
            case 4:
                if (!lbl_8063D540->_0e1) {
                    if (fn_80253DD0(lbl_8063D540->_084[LAYOUT_BACK]) == 3) {
                        lbl_8063D540->_0dc = 5;
                    }
                } else if (fn_80253DD0(lbl_8063D540->_084[13]) == 3) {
                    lbl_8063D540->_0dc = 5;
                }
                if (lbl_8063D540->_0dc == 5) {
                    playLayout(13, 5);
                    playLayout(LAYOUT_BACK, 3);
                    playLayout(LAYOUT_TITLE, 1);
                }
                break;
            case 5:
                if (fn_80253DD0(lbl_8063D540->_084[13]) == 3) {
                    showLayout(13, FALSE);
                    showLayout(LAYOUT_BACK, FALSE);
                    showLayout(LAYOUT_TITLE, FALSE);
                    switch (lbl_8063D540->_0e1) {
                        case 0:
                            fn_80056274();
                            lbl_8063D540->_0dc = 6;
                            break;
                        case 1: lbl_8063D540->_0dc = 0x12; break;
                        case 2: lbl_8063D540->_0dc = 7; break;
                    }
                }
                break;
            case 6:
                if (fn_800562F8()) {
                    fn_80056458(FALSE);
                    lbl_8063F640->fn_802267A8(0x7D0);
                }
                break;
            case 7:
                showLayout(0, TRUE);
                playLayout(0, 0xA);
                showLayout(LAYOUT_BACK, TRUE);
                playLayout(LAYOUT_BACK, 4);
                showLayout(LAYOUT_TITLE, TRUE);
                playLayout(LAYOUT_TITLE, 2);
                lbl_8063D540->_12c = 0x10;
                lbl_8063D540->_0dc = 8;
                lbl_8063D540->_15c = fn_8015F748();
                break;
            case 8:
                if (fn_80253DD0(lbl_8063D540->_084[0]) == 3) {
                    lbl_8063D540->_0dc = 9;
                    fn_800598F8(0, 0);
                    fn_800599C0(ENTRY_BACK);
                    fn_800599C8(1, 0, 0, 2, 3, 0);
                    fn_800599C8(2, 0, 1, 0, 4, 0);
                    fn_800599C8(3, 1, 0, 4, ENTRY_BACK, 0);
                    fn_800599C8(4, 2, 3, 0, ENTRY_BACK, 0);
                    fn_800599C8(ENTRY_BACK, 4, 3, 0, 0, 0);
                    lbl_8063D540->_0e0 = fn_8015F748() + 1;
                }
                break;
            case 9: {
                u32 result = fn_80059A6C(1, lbl_8063D540->_0e0, 0, 1);
                if (result) {
                    if (result & RESULT_PRESSED) {
                        switch ((u16)result) {
                            case 1:
                                playLayout(0, 4);
                                playLayout(LAYOUT_BACK, 2);
                                fn_8015F72C(0);
                                lbl_8063D540->_0dc = 0xA;
                                lbl_8063D540->_0e1 = 1;
                                lbl_8063D540->_15c = 0;
                                break;
                            case 2:
                                playLayout(0, 5);
                                playLayout(LAYOUT_BACK, 2);
                                fn_8015F72C(1);
                                lbl_8063D540->_0dc = 0xA;
                                lbl_8063D540->_0e1 = 2;
                                lbl_8063D540->_15c = 1;
                                break;
                            case 3:
                                playLayout(0, 6);
                                playLayout(LAYOUT_BACK, 2);
                                fn_8015F72C(2);
                                lbl_8063D540->_0dc = 0xA;
                                lbl_8063D540->_0e1 = 3;
                                lbl_8063D540->_15c = 2;
                                break;
                            case 4:
                                playLayout(0, 7);
                                playLayout(LAYOUT_BACK, 2);
                                fn_8015F72C(3);
                                lbl_8063D540->_0dc = 0xA;
                                lbl_8063D540->_0e1 = 4;
                                lbl_8063D540->_15c = 3;
                                break;
                            case ENTRY_BACK:
                            case RESULT_CANCELLED:
                                playLayout(0, 8);
                                playLayout(LAYOUT_BACK, 1);
                                lbl_8063D540->_0dc = 0xA;
                                lbl_8063D540->_0e1 = 0;
                                lbl_8063D540->_15c = 4;
                                break;
                        }
                    } else {
                        switch (result) {
                            case 1:
                                playLayout(0, 0);
                                playLayout(LAYOUT_BACK, 2);
                                lbl_8063D540->_15c = 0;
                                break;
                            case 2:
                                playLayout(0, 1);
                                playLayout(LAYOUT_BACK, 2);
                                lbl_8063D540->_15c = 1;
                                break;
                            case 3:
                                playLayout(0, 2);
                                playLayout(LAYOUT_BACK, 2);
                                lbl_8063D540->_15c = 2;
                                break;
                            case 4:
                                playLayout(0, 3);
                                playLayout(LAYOUT_BACK, 2);
                                lbl_8063D540->_15c = 3;
                                break;
                            case ENTRY_BACK:
                                playLayout(0, 8);
                                playLayout(LAYOUT_BACK, 0);
                                lbl_8063D540->_15c = 4;
                                break;
                        }
                    }
                }
                break;
            }
            case 0xA:
                if (!lbl_8063D540->_0e1) {
                    if (fn_80253DD0(lbl_8063D540->_084[LAYOUT_BACK]) == 3) {
                        lbl_8063D540->_0dc = 0xB;
                    }
                } else if (fn_80253DD0(lbl_8063D540->_084[0]) == 3) {
                    fn_80057688();
                    lbl_8063D540->_0dc = 0xB;
                }
                if (lbl_8063D540->_0dc == 0xB) {
                    playLayout(0, 9);
                    playLayout(LAYOUT_BACK, 3);
                    playLayout(LAYOUT_TITLE, 1);
                    lbl_8063D540->_15c = 0xFF;
                }
                break;
            case 0xB:
                if (fn_80253DD0(lbl_8063D540->_084[0]) == 3 && !fn_8005769C()) {
                    showLayout(0, FALSE);
                    showLayout(LAYOUT_BACK, FALSE);
                    showLayout(LAYOUT_TITLE, FALSE);
                    if (!lbl_8063D540->_0e1) {
                        showLayout(13, TRUE);
                        playLayout(13, 6);
                        showLayout(LAYOUT_BACK, TRUE);
                        playLayout(LAYOUT_BACK, 4);
                        showLayout(LAYOUT_TITLE, TRUE);
                        playLayout(LAYOUT_TITLE, 2);
                        lbl_8063D540->_12c = 0xF;
                        lbl_8063D540->_0dc = 2;
                    } else {
                        lbl_8063D540->_0d8 = fn_8015F6E0();
                        fn_80164E3C();
                        lbl_8063D540->_0e1 = 5;
                        if (lbl_8063D540->_0d8->_0_31) {
                            lbl_8063D540->_0dc = 0xD;
                        } else {
                            lbl_8063D540->_0dc = 0x18;
                            fn_80056274();
                            fn_80056458(TRUE);
                        }
                    }
                }
                break;
            case 0xC:
                if (!fn_800ABAE8()) {
                    lbl_8063D540->_0dc = 0x2B;
                    fn_80055EB4(TRUE);
                    lbl_80475338.fn_80055064();
                    lbl_8063D540->fn_80114B5C();
                }
                break;
            // TODO States from 0xD: question before the saved game of the chosen entry is replaced
            case 0xD:
                showLayout(15, TRUE);
                playLayout(15, 6);
                lbl_8063D540->_0dc = 0xE;
                break;
            case 0xE:
                if (fn_80253DD0(lbl_8063D540->_084[15]) == 3) {
                    lbl_8063D540->_0dc = 0xF;
                    fn_800598F8(0, 0);
                    fn_800599C8(3, 0, 0, 4, 0, 0);
                    fn_800599C8(4, 0, 3, 0, 0, 0);
                    lbl_8063D540->_0e0 = 4;
                }
                break;
            case 0xF: {
                u32 result = fn_80059A6C(0, lbl_8063D540->_0e0, 0, 1);
                if (result) {
                    if (result & RESULT_PRESSED) {
                        switch ((u16)result) {
                            case 3:
                                playLayout(15, 2);
                                lbl_8063D540->_0dc = 0x10;
                                lbl_8063D540->_0e1 = 3;
                                break;
                            case 4:
                                playLayout(15, 3);
                                lbl_8063D540->_0dc = 0x10;
                                lbl_8063D540->_0e1 = 4;
                                break;
                        }
                    } else {
                        switch (result) {
                            case 3: playLayout(15, 0); break;
                            case 4: playLayout(15, 1); break;
                        }
                    }
                }
                break;
            }
            case 0x10:
                if (fn_80253DD0(lbl_8063D540->_084[15]) == 3) {
                    lbl_8063D540->_0dc = 0x11;
                    playLayout(15, 5);
                }
                break;
            case 0x11:
                if (fn_80253DD0(lbl_8063D540->_084[15]) == 3) {
                    showLayout(15, FALSE);
                    switch (lbl_8063D540->_0e1) {
                        case 3:
                            lbl_8063D540->_0dc = 0x18;
                            fn_80056274();
                            fn_80056458(TRUE);
                            lbl_8063D540->_0e1 = 5;
                            break;
                        default:
                            showLayout(0, TRUE);
                            playLayout(0, 0xA);
                            showLayout(LAYOUT_BACK, TRUE);
                            playLayout(LAYOUT_BACK, 4);
                            showLayout(LAYOUT_TITLE, TRUE);
                            playLayout(LAYOUT_TITLE, 2);
                            lbl_8063D540->_12c = 0x10;
                            lbl_8063D540->_0dc = 8;
                            lbl_8063D540->_15c = fn_8015F748();
                            break;
                    }
                }
                break;
            // TODO States from 0x12: choice of the save to continue; fn_8011B128 refuses an empty one, or one of
            // another language
            case 0x12:
                showLayout(14, TRUE);
                playLayout(14, 0xA);
                showLayout(LAYOUT_BACK, TRUE);
                playLayout(LAYOUT_BACK, 4);
                showLayout(LAYOUT_TITLE, TRUE);
                playLayout(LAYOUT_TITLE, 2);
                lbl_8063D540->_12c = 0x11;
                lbl_8063D540->_0dc = 0x13;
                lbl_8063D540->_15c = fn_8015F748() + 0xA;
                break;
            case 0x13:
                if (fn_80253DD0(lbl_8063D540->_084[14]) == 3) {
                    lbl_8063D540->_0dc = 0x14;
                    fn_800598F8(0, 0);
                    fn_800599C8(1, 0, 0, 2, 3, 0);
                    fn_800599C8(2, 0, 1, 0, 4, 0);
                    fn_800599C8(3, 1, 0, 4, ENTRY_BACK, 0);
                    fn_800599C8(4, 2, 3, 0, ENTRY_BACK, 0);
                    fn_800599C8(ENTRY_BACK, 4, 3, 0, 0, 0);
                    lbl_8063D540->_0e0 = fn_8015F748() + 1;
                }
                break;
            case 0x14: {
                u32 result = fn_80059A6C(0x29, lbl_8063D540->_0e0, 0, 1);
                if (result) {
                    if (result & RESULT_PRESSED) {
                        int sound = BUTTON_SOUND_NONE;
                        switch ((u16)result) {
                            case 1:
                                if (fn_8011B128(0)) {
                                    playLayout(14, 4);
                                    playLayout(LAYOUT_BACK, 2);
                                    fn_8015F72C(0);
                                    lbl_8063D540->_0dc = 0x15;
                                    lbl_8063D540->_0e1 = 1;
                                    sound = BUTTON_SOUND_PRESS;
                                } else {
                                    fn_8000B170(SOUND_REFUSED, 0, 1.f);
                                }
                                lbl_8063D540->_15c = 0xA;
                                break;
                            case 2:
                                if (fn_8011B128(1)) {
                                    playLayout(14, 5);
                                    playLayout(LAYOUT_BACK, 2);
                                    fn_8015F72C(1);
                                    lbl_8063D540->_0dc = 0x15;
                                    lbl_8063D540->_0e1 = 2;
                                    sound = BUTTON_SOUND_PRESS;
                                } else {
                                    fn_8000B170(SOUND_REFUSED, 0, 1.f);
                                }
                                lbl_8063D540->_15c = 0xB;
                                break;
                            case 3:
                                if (fn_8011B128(2)) {
                                    playLayout(14, 6);
                                    playLayout(LAYOUT_BACK, 2);
                                    fn_8015F72C(2);
                                    lbl_8063D540->_0dc = 0x15;
                                    lbl_8063D540->_0e1 = 3;
                                    sound = BUTTON_SOUND_PRESS;
                                } else {
                                    fn_8000B170(SOUND_REFUSED, 0, 1.f);
                                }
                                lbl_8063D540->_15c = 0xC;
                                break;
                            case 4:
                                if (fn_8011B128(3)) {
                                    playLayout(14, 7);
                                    playLayout(LAYOUT_BACK, 2);
                                    fn_8015F72C(3);
                                    lbl_8063D540->_0dc = 0x15;
                                    lbl_8063D540->_0e1 = 4;
                                    sound = BUTTON_SOUND_PRESS;
                                } else {
                                    fn_8000B170(SOUND_REFUSED, 0, 1.f);
                                }
                                lbl_8063D540->_15c = 0xD;
                                break;
                            case ENTRY_BACK:
                            case RESULT_CANCELLED:
                                playLayout(14, 8);
                                playLayout(LAYOUT_BACK, 1);
                                lbl_8063D540->_0dc = 0x15;
                                lbl_8063D540->_0e1 = 0;
                                lbl_8063D540->_15c = 4;
                                sound = BUTTON_SOUND_BACK;
                                break;
                        }
                        if (sound) {
                            fn_8005A4CC(sound);
                        }
                    } else {
                        switch (result) {
                            case 1:
                                playLayout(14, 0);
                                playLayout(LAYOUT_BACK, 2);
                                lbl_8063D540->_15c = 0xA;
                                break;
                            case 2:
                                playLayout(14, 1);
                                playLayout(LAYOUT_BACK, 2);
                                lbl_8063D540->_15c = 0xB;
                                break;
                            case 3:
                                playLayout(14, 2);
                                playLayout(LAYOUT_BACK, 2);
                                lbl_8063D540->_15c = 0xC;
                                break;
                            case 4:
                                playLayout(14, 3);
                                playLayout(LAYOUT_BACK, 2);
                                lbl_8063D540->_15c = 0xD;
                                break;
                            case ENTRY_BACK:
                                playLayout(14, 8);
                                playLayout(LAYOUT_BACK, 0);
                                lbl_8063D540->_15c = 4;
                                break;
                        }
                    }
                }
                break;
            }
            case 0x15:
                if (!lbl_8063D540->_0e1) {
                    if (fn_80253DD0(lbl_8063D540->_084[LAYOUT_BACK]) == 3) {
                        lbl_8063D540->_0dc = 0x16;
                    }
                } else if (fn_80253DD0(lbl_8063D540->_084[14]) == 3) {
                    fn_80057688();
                    lbl_8063D540->_0dc = 0x16;
                }
                if (lbl_8063D540->_0dc == 0x16) {
                    playLayout(14, 9);
                    playLayout(LAYOUT_BACK, 3);
                    playLayout(LAYOUT_TITLE, 1);
                    lbl_8063D540->_15c = 0xFF;
                }
                break;
            case 0x16:
                if (fn_80253DD0(lbl_8063D540->_084[14]) == 3 && !fn_8005769C()) {
                    showLayout(14, FALSE);
                    showLayout(LAYOUT_BACK, FALSE);
                    showLayout(LAYOUT_TITLE, FALSE);
                    if (!lbl_8063D540->_0e1) {
                        showLayout(13, TRUE);
                        playLayout(13, 6);
                        showLayout(LAYOUT_BACK, TRUE);
                        playLayout(LAYOUT_BACK, 4);
                        showLayout(LAYOUT_TITLE, TRUE);
                        playLayout(LAYOUT_TITLE, 2);
                        lbl_8063D540->_12c = 0xF;
                        lbl_8063D540->_0dc = 2;
                    } else {
                        fn_80055EB4(TRUE);
                        lbl_8063D540->_0dc = 0x24;
                        lbl_8063D540->_0d8 = fn_8015F6E0();
                        fn_80164E3C();
                        lbl_8063D540->_0e1 = 5;
                        lbl_80475338.fn_80055064();
                        fn_80056274();
                    }
                }
                break;
            // TODO States from 0x2B: main menu with its seven entries; _0e1 is the chosen one
            case 0x2B:
                fn_80162940(VARIABLE_SCREEN, 2, TRUE);
                if (fn_80162A90(VARIABLE_VISIT) == 1) {
                    lbl_8063D540->_0dc = 0x10D;
                    lbl_8063D540->_20e = 0;
                    lbl_8063D540->_220_12 = 1;
                    lbl_8063D540->_220_11 = 1;
                    lbl_8063D540->_220_8 = 1;
                    fn_80162940(VARIABLE_VISIT, 2, TRUE);
                    fn_800563EC(lbl_8063D540->_160, FALSE);
                    fn_80118070(lbl_8063D540, FALSE);
                    lbl_8063D540->_12c = 0;
                    lbl_8063D540->fn_8011563C(1);
                    lbl_8063D540->fn_80115ECC(2);
                    lbl_8063D540->_114 = 1;
                } else {
                    lbl_8063D540->_220_8 = 0;
                    if (fn_80162A90(VARIABLE_VISIT) == 3 && !fn_80162A90(0x185)) {
                        lbl_8063D540->_0dc = 0x131;
                        fn_80162940(0x185, 1, TRUE);
                        lbl_8063D540->_20e = 0;
                        lbl_8063D540->_220_12 = 1;
                        lbl_8063D540->_220_11 = 1;
                        fn_80162940(VARIABLE_VISIT, 2, TRUE);
                        fn_800563EC(lbl_8063D540->_160, FALSE);
                        fn_80118070(lbl_8063D540, FALSE);
                        lbl_8063D540->_12c = 0;
                        lbl_8063D540->fn_8011563C(1);
                        lbl_8063D540->fn_80115ECC(0);
                        lbl_8063D540->_114 = 1;
                        lbl_8063D540->_11c = 0;
                    } else {
                        lbl_8063D540->_220_12 = 0;
                        lbl_8063D540->_220_11 = 0;
                        if (fn_80162A90(VARIABLE_VISIT) != 2) {
                            fn_800563EC(lbl_8063D540->_160, FALSE);
                            fn_80118070(lbl_8063D540, FALSE);
                            lbl_8063D540->_12c = 0;
                            lbl_8063D540->fn_8011563C(1);
                            showLayout(1, TRUE);
                            playLayout(1, 0x10);
                        }
                        lbl_8063D540->_0dc = 0x2C;
                        fn_80162940(0x185, 1, TRUE);
                        switch (lbl_8063D540->_0e1) {
                            case 1:
                                lbl_8063D540->_118 = 0x2AFA;
                                lbl_8063D540->_11c = 0x2AF3;
                                break;
                            case 2:
                                lbl_8063D540->_118 = 0x2AFB;
                                lbl_8063D540->_11c = 0x2AF4;
                                break;
                            case 3:
                                lbl_8063D540->_118 = 0x2AFE;
                                lbl_8063D540->_11c = 0x2AF7;
                                break;
                            case 4:
                                lbl_8063D540->_118 = 0x2AFF;
                                lbl_8063D540->_11c = 0x2AF8;
                                break;
                            case 5:
                                lbl_8063D540->_118 = 0x2AF9;
                                lbl_8063D540->_11c = 0x2AF2;
                                break;
                            case 6:
                                lbl_8063D540->_118 = 0x2AFC;
                                lbl_8063D540->_11c = 0x2AF5;
                                break;
                            case 7:
                                lbl_8063D540->_118 = 0x2AFD;
                                lbl_8063D540->_11c = 0x2AF6;
                                break;
                        }
                    }
                }
                break;
            case 0x2C: {
                BOOL isReady = FALSE;
                if (fn_80162A90(VARIABLE_VISIT) == 2) {
                    isReady = TRUE;
                } else if (fn_80253DD0(lbl_8063D540->_084[1]) == 3) {
                    isReady = TRUE;
                }
                if (isReady) {
                    if (fn_8005756C()) {
                        return;
                    }
                    if (fn_80162A90(VARIABLE_VISIT) == 2) {
                        fn_80162940(VARIABLE_VISIT, 3, TRUE);
                    }
                    lbl_8063D540->_0dc = 0x2D;
                    fn_800598F8(0, 0);
                    fn_800599C8(5, 0, 0, 1, 6, 0);
                    fn_800599C8(1, 0, 5, 2, 7, 0);
                    fn_800599C8(2, 0, 1, 0, 3, 0);
                    fn_800599C8(6, 5, 0, 7, 4, 0);
                    fn_800599C8(7, 1, 6, 3, 4, 0);
                    fn_800599C8(3, 2, 7, 0, 4, 0);
                    fn_800599C8(4, 6, 0, 3, 0, 0);
                    lbl_8063D540->_0e0 = lbl_8063D540->_0e1;
                }
                break;
            }
            case 0x2D: {
                u32 result = fn_80059A6C(0, lbl_8063D540->_0e0, 0, 1);
                if (result) {
                    if (result & RESULT_PRESSED) {
                        switch ((u16)result) {
                            case 1:
                                playLayout(1, 8);
                                lbl_8063D540->_0dc = 0x2E;
                                lbl_8063D540->_0e1 = 1;
                                break;
                            case 2:
                                playLayout(1, 9);
                                lbl_8063D540->_0dc = 0x2E;
                                lbl_8063D540->_0e1 = 2;
                                break;
                            case 3:
                                playLayout(1, 0xC);
                                lbl_8063D540->_0dc = 0x2E;
                                lbl_8063D540->_0e1 = 3;
                                break;
                            case 4:
                                playLayout(1, 0xD);
                                lbl_8063D540->_0dc = 0x2E;
                                lbl_8063D540->_0e1 = 4;
                                break;
                            case 5:
                                playLayout(1, 7);
                                lbl_8063D540->_0dc = 0x2E;
                                lbl_8063D540->_0e1 = 5;
                                break;
                            case 6:
                                playLayout(1, 0xA);
                                lbl_8063D540->_0dc = 0x2E;
                                lbl_8063D540->_0e1 = 6;
                                break;
                            case 7:
                                playLayout(1, 0xB);
                                lbl_8063D540->_0dc = 0x2E;
                                lbl_8063D540->_0e1 = 7;
                                break;
                        }
                    } else {
                        switch (result) {
                            case 1:
                                playLayout(1, 1);
                                lbl_8063D540->_118 = 0x2AFA;
                                lbl_8063D540->_11c = 0x2AF3;
                                break;
                            case 2:
                                playLayout(1, 2);
                                lbl_8063D540->_118 = 0x2AFB;
                                lbl_8063D540->_11c = 0x2AF4;
                                break;
                            case 3:
                                playLayout(1, 5);
                                lbl_8063D540->_118 = 0x2AFE;
                                lbl_8063D540->_11c = 0x2AF7;
                                break;
                            case 4:
                                playLayout(1, 6);
                                lbl_8063D540->_118 = 0x2AFF;
                                lbl_8063D540->_11c = 0x2AF8;
                                break;
                            case 5:
                                playLayout(1, 0);
                                lbl_8063D540->_118 = 0x2AF9;
                                lbl_8063D540->_11c = 0x2AF2;
                                break;
                            case 6:
                                playLayout(1, 3);
                                lbl_8063D540->_118 = 0x2AFC;
                                lbl_8063D540->_11c = 0x2AF5;
                                break;
                            case 7:
                                playLayout(1, 4);
                                lbl_8063D540->_118 = 0x2AFD;
                                lbl_8063D540->_11c = 0x2AF6;
                                break;
                        }
                    }
                }
                break;
            }
            case 0x2E:
                if (fn_80253DD0(lbl_8063D540->_084[1]) == 3) {
                    playLayout(1, 0xF);
                    lbl_8063D540->_0dc = 0x2F;
                }
                break;
            case 0x2F:
                if (fn_80253DD0(lbl_8063D540->_084[1]) == 3) {
                    showLayout(1, FALSE);
                    switch (lbl_8063D540->_0e1) {
                        case 1:
                            lbl_8063D540->_0dc = 0x37;
                            lbl_8063D540->_0e1 = 1;
                            break;
                        case 2:
                            lbl_8063D540->_0dc = 0x3D;
                            lbl_8063D540->_0e1 = 1;
                            break;
                        case 3:
                            lbl_8063D540->_0dc = 0x50;
                            lbl_8063D540->_0e1 = 1;
                            break;
                        case 4:
                            lbl_8063D540->_0dc = 0x5F;
                            lbl_8063D540->_0e1 = 1;
                            break;
                        case 5:
                            lbl_8063D540->_0dc = 0x30;
                            lbl_8063D540->_0e1 = 1;
                            break;
                        case 6:
                            lbl_8063D540->_0dc = 0x45;
                            lbl_8063D540->_0e1 = 1;
                            break;
                        case 7:
                            lbl_8063D540->_0dc = 0x4A;
                            lbl_8063D540->_0e1 = 1;
                            break;
                    }
                }
                break;
            // TODO States from 0x30: first submenu (storage), layout 10
            case 0x30:
                fn_8011C974()->_0014 = 0x14;
                if (fn_80162A90(9) && fn_8013A6CC()) {
                    fn_80118070(lbl_8063D540, FALSE);
                    lbl_8063D540->fn_8011563C(2);
                    lbl_8063D540->fn_80115ECC(0);
                    lbl_8063D540->_220_12 = 1;
                    lbl_8063D540->_220_11 = 1;
                    lbl_8063D540->_20e = 0;
                    lbl_8063D540->_0dc = 0x25D;
                } else {
                    fn_80118070(lbl_8063D540, TRUE);
                    lbl_8063D540->_12c = 1;
                    lbl_8063D540->fn_8011563C(2);
                    fn_80162940(VARIABLE_SCREEN, 2, TRUE);
                    showLayout(10, TRUE);
                    playLayout(10, 0xA);
                    lbl_8063D540->_0dc = 0x31;
                    switch (lbl_8063D540->_0e1) {
                        case 1: lbl_8063D540->_118 = 0x2B03; break;
                        case 2:
                            if (fn_80162A90(9)) {
                                lbl_8063D540->_118 = 0x2B04;
                            } else {
                                lbl_8063D540->_118 = 0x30B1;
                            }
                            break;
                    }
                    if (!fn_80162A90(0x17E)) {
                        lbl_8063D540->_118 = 0;
                        lbl_8063D540->_220_8 = 1;
                    }
                }
                break;
            case 0x31:
                if (fn_80253DD0(lbl_8063D540->_084[10]) == 3) {
                    lbl_8063D540->_0dc = 0x32;
                    fn_800598F8(0, 0);
                    fn_800599C8(1, 0, 0, 2, ENTRY_BACK, 0);
                    fn_800599C8(2, 0, 1, 0, ENTRY_BACK, 0);
                    fn_800599C8(ENTRY_BACK, 2, 1, 0, 0, 0);
                    lbl_8063D540->_0e0 = lbl_8063D540->_0e1;
                    if (!fn_80162A90(0x17E)) {
                        lbl_8063D540->_0dc = 0x162;
                    }
                }
                break;
            case 0x32: {
                u32 result = fn_80059A6C(0x29, lbl_8063D540->_0e0, 0, 1);
                if (result) {
                    if (result & RESULT_PRESSED) {
                        int sound = BUTTON_SOUND_NONE;
                        switch ((u16)result) {
                            case 1:
                                playLayout(10, 4);
                                playLayout(LAYOUT_BACK, 2);
                                lbl_8063D540->_0dc = 0x33;
                                lbl_8063D540->_0e1 = 1;
                                sound = BUTTON_SOUND_PRESS;
                                break;
                            case 2:
                                if (fn_80162A90(9)) {
                                    playLayout(10, 5);
                                    playLayout(LAYOUT_BACK, 2);
                                    lbl_8063D540->_0dc = 0x33;
                                    lbl_8063D540->_0e1 = 2;
                                    sound = BUTTON_SOUND_PRESS;
                                } else {
                                    fn_8000B170(SOUND_REFUSED, 0, 1.f);
                                }
                                break;
                            case ENTRY_BACK:
                            case RESULT_CANCELLED:
                                playLayout(10, 8);
                                playLayout(LAYOUT_BACK, 1);
                                lbl_8063D540->_0dc = 0x33;
                                lbl_8063D540->_0e1 = 0xFF;
                                sound = BUTTON_SOUND_BACK;
                                break;
                        }
                        if (sound) {
                            fn_8005A4CC(sound);
                        }
                    } else {
                        switch (result) {
                            case 1:
                                playLayout(10, 0);
                                playLayout(LAYOUT_BACK, 2);
                                lbl_8063D540->_118 = 0x2B03;
                                break;
                            case 2:
                                playLayout(10, 1);
                                playLayout(LAYOUT_BACK, 2);
                                if (fn_80162A90(9)) {
                                    lbl_8063D540->_118 = 0x2B04;
                                } else {
                                    lbl_8063D540->_118 = 0x30B1;
                                }
                                break;
                            case ENTRY_BACK:
                                playLayout(10, 8);
                                playLayout(LAYOUT_BACK, 0);
                                lbl_8063D540->_118 = 0;
                                break;
                        }
                    }
                }
                break;
            }
            case 0x33:
                if (lbl_8063D540->_0e1 == 0xFF) {
                    if (fn_80253DD0(lbl_8063D540->_084[LAYOUT_BACK]) == 3) {
                        playLayout(10, 9);
                        playLayout(LAYOUT_BACK, 3);
                        playLayout(LAYOUT_TITLE, 1);
                        lbl_8063D540->_0dc = 0x34;
                    }
                } else if (fn_80253DD0(lbl_8063D540->_084[10]) == 3) {
                    fn_80056274();
                    lbl_8063D540->_0dc = 0x34;
                }
                break;
            // TODO States from 0x37: second submenu (Battle Pass), layout 2
            case 0x37:
                fn_80118070(lbl_8063D540, TRUE);
                lbl_8063D540->_12c = 2;
                fn_8011C974()->_0014 = 0x14;
                lbl_8063D540->fn_8011563C(3);
                fn_80162940(VARIABLE_SCREEN, 2, TRUE);
                showLayout(2, TRUE);
                playLayout(2, 0xA);
                lbl_8063D540->_0dc = 0x38;
                switch (lbl_8063D540->_0e1) {
                    case 1:
                        if (fn_80162A90(9)) {
                            lbl_8063D540->_118 = 0x2B0A;
                        } else {
                            lbl_8063D540->_118 = 0x5050;
                        }
                        break;
                    case 2: lbl_8063D540->_118 = 0x2B0B; break;
                    case 3:
                        if (fn_800E5224(8, -1)) {
                            lbl_8063D540->_118 = 0x2B0C;
                        } else {
                            lbl_8063D540->_118 = 0x30B2;
                        }
                        break;
                }
                if (!fn_80162A90(0x17F)) {
                    lbl_8063D540->_118 = 0;
                    lbl_8063D540->_220_8 = 1;
                }
                break;
            case 0x38:
                if (fn_80253DD0(lbl_8063D540->_084[2]) == 3) {
                    lbl_8063D540->_0dc = 0x39;
                    fn_800598F8(0, 0);
                    fn_800599C8(1, 0, 0, 2, 3, 0);
                    fn_800599C8(2, 0, 1, 0, ENTRY_BACK, 0);
                    fn_800599C8(3, 1, 0, ENTRY_BACK, ENTRY_BACK, 0);
                    fn_800599C8(ENTRY_BACK, 2, 0, 0, 0, 0);
                    lbl_8063D540->_0e0 = lbl_8063D540->_0e1;
                    if (!fn_80162A90(0x17F)) {
                        lbl_8063D540->_0dc = 0x16B;
                    }
                }
                break;
            case 0x39: {
                u32 result = fn_80059A6C(0x29, lbl_8063D540->_0e0, 0, 1);
                if (result) {
                    if (result & RESULT_PRESSED) {
                        int sound = BUTTON_SOUND_NONE;
                        switch ((u16)result) {
                            case 1:
                                if (fn_80162A90(9)) {
                                    playLayout(2, 4);
                                    playLayout(LAYOUT_BACK, 2);
                                    lbl_8063D540->_0dc = 0x3A;
                                    lbl_8063D540->_0e1 = 1;
                                    sound = BUTTON_SOUND_PRESS;
                                } else {
                                    fn_8000B170(SOUND_REFUSED, 0, 1.f);
                                }
                                break;
                            case 2:
                                playLayout(2, 5);
                                playLayout(LAYOUT_BACK, 2);
                                lbl_8063D540->_0dc = 0x3A;
                                lbl_8063D540->_0e1 = 2;
                                sound = BUTTON_SOUND_PRESS;
                                break;
                            case 3:
                                if (fn_800E5224(8, -1)) {
                                    playLayout(2, 6);
                                    playLayout(LAYOUT_BACK, 2);
                                    lbl_8063D540->_0dc = 0x3A;
                                    lbl_8063D540->_0e1 = 3;
                                    sound = BUTTON_SOUND_PRESS;
                                } else {
                                    fn_8000B170(SOUND_REFUSED, 0, 1.f);
                                }
                                break;
                            case ENTRY_BACK:
                            case RESULT_CANCELLED:
                                playLayout(2, 8);
                                playLayout(LAYOUT_BACK, 1);
                                lbl_8063D540->_0dc = 0x3A;
                                lbl_8063D540->_0e1 = 0xFF;
                                sound = BUTTON_SOUND_BACK;
                                break;
                        }
                        if (sound) {
                            fn_8005A4CC(sound);
                        }
                    } else {
                        switch (result) {
                            case 1:
                                playLayout(2, 0);
                                playLayout(LAYOUT_BACK, 2);
                                if (fn_80162A90(9)) {
                                    lbl_8063D540->_118 = 0x2B0A;
                                } else {
                                    lbl_8063D540->_118 = 0x5050;
                                }
                                break;
                            case 2:
                                playLayout(2, 1);
                                playLayout(LAYOUT_BACK, 2);
                                lbl_8063D540->_118 = 0x2B0B;
                                break;
                            case 3:
                                playLayout(2, 2);
                                playLayout(LAYOUT_BACK, 2);
                                if (fn_800E5224(8, -1)) {
                                    lbl_8063D540->_118 = 0x2B0C;
                                } else {
                                    lbl_8063D540->_118 = 0x30B2;
                                }
                                break;
                            case ENTRY_BACK:
                                playLayout(2, 8);
                                playLayout(LAYOUT_BACK, 0);
                                lbl_8063D540->_118 = 0;
                                break;
                        }
                    }
                }
                break;
            }
            case 0x3A:
                if (lbl_8063D540->_0e1 == 0xFF) {
                    if (fn_80253DD0(lbl_8063D540->_084[LAYOUT_BACK]) == 3) {
                        playLayout(2, 9);
                        playLayout(LAYOUT_BACK, 3);
                        playLayout(LAYOUT_TITLE, 1);
                        lbl_8063D540->_0dc = 0x3C;
                    }
                } else if (fn_80253DD0(lbl_8063D540->_084[2]) == 3) {
                    fn_80056274();
                    fn_80056458(TRUE);
                    lbl_8063D540->_0dc = 0x3B;
                }
                break;
            case 0x3B:
                if (fn_800562F8()) {
                    showLayout(2, FALSE);
                    lbl_8063D540->_0dc = 0x2B;
                    fn_80162940(VARIABLE_SCREEN, 4, TRUE);
                    fn_80162940(0x261, 0, TRUE);
                    switch (lbl_8063D540->_0e1) {
                        case 1:
                            fn_80162940(0x18, 1, TRUE);
                            lbl_8063D540->_0dc = 0;
                            fn_800E6228(0, 0, 0, 1);
                            break;
                        case 2:
                            fn_80162940(0x18, 2, TRUE);
                            lbl_8063D540->_0dc = 0;
                            fn_800E6228(0, 0, 0, 1);
                            break;
                        case 3:
                            fn_80162940(0x18, 3, TRUE);
                            lbl_8063D540->_0dc = 0;
                            fn_800E6228(1, 0, 0, 1);
                            break;
                    }
                }
                break;
            case 0x3C:
                if (fn_80253DD0(lbl_8063D540->_084[2]) == 3) {
                    showLayout(2, FALSE);
                    lbl_8063D540->_0dc = 0x2B;
                    fn_80162940(VARIABLE_SCREEN, 4, TRUE);
                    showLayout(LAYOUT_BACK, FALSE);
                    showLayout(LAYOUT_TITLE, FALSE);
                    lbl_8063D540->_0dc = 0x2B;
                    lbl_8063D540->_0e1 = 1;
                }
                break;
            // TODO States from 0x3D: third submenu (battle), layout 3; it first announces the result left in variable
            // 0x199
            case 0x3D: {
                BOOL isHandled = FALSE;
                if (fn_80162A90(VARIABLE_RESULT)) {
                    Unk8011C974 *state = fn_8011C974();
                    if (!state->_000c && state->_0010 == 0x3EF && state->_0014 == 0xB) {
                        if (fn_80162A90(VARIABLE_RESULT) == 7 || fn_80162A90(VARIABLE_RESULT) == 6) {
                            if (fn_80162A90(0x38) < state->_0016) {
                                fn_80162940(0x38, state->_0016, TRUE);
                            }
                        } else if (fn_80162A90(VARIABLE_RESULT) == 2 && fn_80162A90(0x38) < state->_0016 - 1) {
                            fn_80162940(0x38, state->_0016 - 1, TRUE);
                        }
                    }
                    switch (fn_80162A90(VARIABLE_RESULT)) {
                        case 1:
                            fn_801163C8();
                            lbl_8063D540->_0dc = 0x1B6;
                            isHandled = TRUE;
                            fn_80162940(0x280, 0, TRUE);
                            break;
                        case 2:
                            fn_801163C8();
                            lbl_8063D540->_0dc = 0x1D2;
                            isHandled = TRUE;
                            if (fn_80162A90(0x280)) {
                                Unk8011C974 *state = fn_8011C974();
                                for (u8 rank = RECORD_GROUP_1; rank < RECORD_GROUP_2; rank++) {
                                    if (state->_3bac[0]._544_7_1 == fn_800E5224(0, rank)) {
                                        fn_800E5460(4, 0, rank);
                                        break;
                                    }
                                }
                                fn_80162940(0x280, 0, TRUE);
                            }
                            break;
                        case 3:
                            fn_801163C8();
                            lbl_8063D540->_0dc = 0x1E6;
                            isHandled = TRUE;
                            break;
                        case 4:
                            fn_801163C8();
                            lbl_8063D540->_0dc = 0x1FA;
                            isHandled = TRUE;
                            if (fn_80162A90(0x280)) {
                                Unk8011C974 *state = fn_8011C974();
                                for (u8 rank = RECORD_GROUP_1; rank < RECORD_GROUP_2; rank++) {
                                    if (state->_3bac[0]._544_7_1 == fn_800E5224(0, rank)) {
                                        fn_800E5460(4, 0, rank);
                                        break;
                                    }
                                }
                                fn_80162940(0x280, 0, TRUE);
                            }
                            break;
                        case 5:
                            fn_801163C8();
                            lbl_8063D540->_0dc = 0x20E;
                            isHandled = TRUE;
                            fn_80162940(0x280, 0, TRUE);
                            break;
                        case 6:
                            fn_801163C8();
                            lbl_8063D540->_0dc = 0x231;
                            isHandled = TRUE;
                            break;
                        case 7:
                            fn_801163C8();
                            lbl_8063D540->_0dc = 0x24F;
                            isHandled = TRUE;
                            break;
                    }
                }
                if (fn_80162A90(9) && fn_80162A90(0x1DD) == 1) {
                    fn_80137448();
                    if (fn_801371A8(0x11)) {
                        fn_801163C8();
                        lbl_8063D540->_0dc = 0x253;
                        fn_80162940(0x1DD, 2, TRUE);
                        fn_80162940(0x1DE, 2, TRUE);
                        break;
                    }
                }
                if (!isHandled) {
                    fn_80118070(lbl_8063D540, TRUE);
                    lbl_8063D540->fn_8011563C(4);
                    fn_80162940(VARIABLE_SCREEN, 2, TRUE);
                    lbl_8063D540->_0dc = 0x3E;
                }
                break;
            }
            case 0x3E:
                lbl_8063D540->_12c = 3;
                fn_80007524(TRUE, FALSE);
                showLayout(3, TRUE);
                playLayout(3, 0xA);
                lbl_8063D540->_0dc = 0x3F;
                switch (lbl_8063D540->_0e1) {
                    case 1: lbl_8063D540->_118 = 0x2B12; break;
                    case 2:
                        lbl_8063D540->_118 = 0x2B13;
                        if ((u32)(fn_800E5224(8, -1) + fn_800E5224(6, -1) + fn_800E5224(7, -1)) < 2) {
                            lbl_8063D540->_118 = 0x517E;
                        }
                        break;
                    case 3: lbl_8063D540->_118 = 0x2B14; break;
                }
                if (!fn_80162A90(0x180)) {
                    lbl_8063D540->_118 = 0;
                    lbl_8063D540->_220_8 = 1;
                }
                break;
            case 0x3F:
                if (fn_80253DD0(lbl_8063D540->_084[3]) == 3) {
                    lbl_8063D540->_0dc = 0x40;
                    fn_800598F8(0, 0);
                    fn_800599C0(ENTRY_BACK);
                    fn_800599C8(1, 0, 0, 2, 3, 0);
                    fn_800599C8(2, 0, 1, 0, ENTRY_BACK, 0);
                    fn_800599C8(3, 1, 0, ENTRY_BACK, ENTRY_BACK, 0);
                    fn_800599C8(ENTRY_BACK, 2, 0, 0, 0, 0);
                    lbl_8063D540->_0e0 = lbl_8063D540->_0e1;
                    if (!fn_80162A90(0x180)) {
                        lbl_8063D540->_0dc = 0x17A;
                    }
                }
                break;
            case 0x40: {
                u32 result = fn_80059A6C(0x29, lbl_8063D540->_0e0, 0, 1);
                if (result) {
                    if (result & RESULT_PRESSED) {
                        int sound = BUTTON_SOUND_NONE;
                        switch ((u16)result) {
                            case 1:
                                playLayout(3, 4);
                                playLayout(LAYOUT_BACK, 2);
                                lbl_8063D540->_0dc = 0x41;
                                lbl_8063D540->_0e1 = 1;
                                sound = BUTTON_SOUND_PRESS;
                                break;
                            case 2:
                                if ((u32)(fn_800E5224(8, -1) + fn_800E5224(6, -1) + fn_800E5224(7, -1)) >= 2) {
                                    playLayout(3, 5);
                                    playLayout(LAYOUT_BACK, 2);
                                    lbl_8063D540->_0dc = 0x41;
                                    lbl_8063D540->_0e1 = 2;
                                    sound = BUTTON_SOUND_PRESS;
                                } else {
                                    fn_8000B170(SOUND_REFUSED, 0, 1.f);
                                }
                                break;
                            case 3:
                                playLayout(3, 6);
                                playLayout(LAYOUT_BACK, 2);
                                lbl_8063D540->_0dc = 0x41;
                                lbl_8063D540->_0e1 = 4;
                                sound = BUTTON_SOUND_PRESS;
                                break;
                            case ENTRY_BACK:
                            case RESULT_CANCELLED:
                                playLayout(3, 8);
                                playLayout(LAYOUT_BACK, 1);
                                lbl_8063D540->_0dc = 0x41;
                                lbl_8063D540->_0e1 = 0xFF;
                                sound = BUTTON_SOUND_BACK;
                                break;
                        }
                        if (sound) {
                            fn_8005A4CC(sound);
                        }
                    } else {
                        switch (result) {
                            case 1:
                                playLayout(3, 0);
                                playLayout(LAYOUT_BACK, 2);
                                lbl_8063D540->_118 = 0x2B12;
                                break;
                            case 2:
                                playLayout(3, 1);
                                playLayout(LAYOUT_BACK, 2);
                                lbl_8063D540->_118 = 0x2B13;
                                if ((u32)(fn_800E5224(8, -1) + fn_800E5224(6, -1) + fn_800E5224(7, -1)) < 2) {
                                    lbl_8063D540->_118 = 0x517E;
                                }
                                break;
                            case 3:
                                playLayout(3, 2);
                                playLayout(LAYOUT_BACK, 2);
                                lbl_8063D540->_118 = 0x2B14;
                                break;
                            case ENTRY_BACK:
                                playLayout(3, 8);
                                playLayout(LAYOUT_BACK, 0);
                                lbl_8063D540->_118 = 0;
                                break;
                        }
                    }
                }
                break;
            }
            case 0x41:
                if (lbl_8063D540->_0e1 == 0xFF) {
                    if (fn_80253DD0(lbl_8063D540->_084[LAYOUT_BACK]) == 3) {
                        playLayout(3, 9);
                        playLayout(LAYOUT_BACK, 3);
                        playLayout(LAYOUT_TITLE, 1);
                        lbl_8063D540->_0dc = 0x42;
                    }
                } else if (fn_80253DD0(lbl_8063D540->_084[3]) == 3) {
                    playLayout(3, 9);
                    lbl_8063D540->_0dc = 0x42;
                }
                break;
            case 0x42:
                if (fn_80253DD0(lbl_8063D540->_084[3]) == 3) {
                    showLayout(3, FALSE);
                    lbl_8063D540->_0dc = 0x2B;
                    fn_80162940(VARIABLE_SCREEN, 5, TRUE);
                    switch (lbl_8063D540->_0e1) {
                        case 1:
                            fn_80162940(0x37, 0, TRUE);
                            fn_80162940(0x263, 0, TRUE);
                            fn_80162940(0x264, 0, TRUE);
                            fn_80056274();
                            fn_80056458(TRUE);
                            lbl_8063D540->_0dc = 0x43;
                            break;
                        case 2:
                            lbl_8063D540->_0dc = 0x83;
                            lbl_8063D540->_0e2 = 1;
                            break;
                        case 4:
                            fn_80056274();
                            fn_80056458(TRUE);
                            lbl_8063D540->_0dc = 0xE4;
                            lbl_8063D540->_0e2 = 1;
                            break;
                        case 0xFF:
                            showLayout(LAYOUT_BACK, FALSE);
                            showLayout(LAYOUT_TITLE, FALSE);
                            lbl_8063D540->_0dc = 0x2B;
                            lbl_8063D540->_0e1 = 2;
                            break;
                    }
                }
                break;
            case 0x43:
                if (fn_800562F8()) {
                    fn_8011C974();
                    fn_8011DBF0(1, 0, 9, 0x3F0, 6, 1);
                    fn_8011DDA8(0);
                    fn_80162940(0x260, 0, TRUE);
                    fn_801332E8(0);
                    fn_80162940(0x261, 1, TRUE);
                    lbl_8063F640->fn_802267A8(0x898);
                }
                break;
            // TODO States from 0x45: fourth submenu (Nintendo WFC), layout 11
            case 0x45:
                if (fn_800E5224(8, -1) >= 0x14 && !fn_80162A90(0x1F0)) {
                    fn_80162940(0x1F0, 1, TRUE);
                }
                if (fn_800E5224(8, -1) >= 0x28 && !fn_80162A90(0x1F2)) {
                    fn_80162940(0x1F2, 1, TRUE);
                }
                if (fn_800E5224(8, -1) >= 0x3C && !fn_80162A90(0x1F4)) {
                    fn_80162940(0x1F4, 1, TRUE);
                }
                if (fn_80162A90(9) && (fn_80162A90(0x1F0) == 1 || fn_80162A90(0x1F2) == 1 || fn_80162A90(0x1F4) == 1) &&
                    fn_8013A6CC()) {
                    fn_80118070(lbl_8063D540, FALSE);
                    lbl_8063D540->fn_8011563C(5);
                    lbl_8063D540->fn_80115ECC(0);
                    lbl_8063D540->_220_12 = 1;
                    lbl_8063D540->_220_11 = 1;
                    lbl_8063D540->_20e = 0;
                    lbl_8063D540->_0dc = 0x273;
                } else {
                    fn_80118070(lbl_8063D540, TRUE);
                    lbl_8063D540->_12c = 6;
                    lbl_8063D540->fn_8011563C(5);
                    fn_80162940(VARIABLE_SCREEN, 2, TRUE);
                    showLayout(11, TRUE);
                    playLayout(11, 0xA);
                    lbl_8063D540->_0dc = 0x46;
                    switch (lbl_8063D540->_0e1) {
                        case 1: lbl_8063D540->_118 = 0x2B1A; break;
                        case 2: lbl_8063D540->_118 = 0x2B1C; break;
                    }
                    if (!fn_80162A90(0x181)) {
                        lbl_8063D540->_118 = 0;
                        lbl_8063D540->_220_8 = 1;
                    }
                }
                break;
            case 0x46:
                if (fn_80253DD0(lbl_8063D540->_084[11]) == 3) {
                    lbl_8063D540->_0dc = 0x47;
                    fn_800598F8(0, 0);
                    fn_800599C0(ENTRY_BACK);
                    fn_800599C8(1, 0, 0, 2, ENTRY_BACK, 0);
                    fn_800599C8(2, 0, 1, 0, ENTRY_BACK, 0);
                    fn_800599C8(ENTRY_BACK, 2, 0, 0, 0, 0);
                    lbl_8063D540->_0e0 = lbl_8063D540->_0e1;
                    if (!fn_80162A90(0x181)) {
                        lbl_8063D540->_0dc = 0x186;
                    }
                }
                break;
            case 0x47: {
                u32 result = fn_80059A6C(1, lbl_8063D540->_0e0, 0, 1);
                if (result) {
                    if (result & RESULT_PRESSED) {
                        switch ((u16)result) {
                            case 1:
                                playLayout(11, 4);
                                playLayout(LAYOUT_BACK, 2);
                                lbl_8063D540->_0dc = 0x48;
                                lbl_8063D540->_0e1 = 1;
                                break;
                            case 2:
                                playLayout(11, 5);
                                playLayout(LAYOUT_BACK, 2);
                                lbl_8063D540->_0dc = 0x48;
                                lbl_8063D540->_0e1 = 2;
                                break;
                            case ENTRY_BACK:
                            case RESULT_CANCELLED:
                                playLayout(11, 8);
                                playLayout(LAYOUT_BACK, 1);
                                lbl_8063D540->_0dc = 0x48;
                                lbl_8063D540->_0e1 = 0xFF;
                                break;
                        }
                    } else {
                        switch (result) {
                            case 1:
                                playLayout(11, 0);
                                playLayout(LAYOUT_BACK, 2);
                                lbl_8063D540->_118 = 0x2B1A;
                                break;
                            case 2:
                                playLayout(11, 1);
                                playLayout(LAYOUT_BACK, 2);
                                lbl_8063D540->_118 = 0x2B1C;
                                break;
                            case ENTRY_BACK:
                                playLayout(11, 8);
                                playLayout(LAYOUT_BACK, 0);
                                lbl_8063D540->_118 = 0;
                                break;
                        }
                    }
                }
                break;
            }
            case 0x48:
                if (lbl_8063D540->_0e1 == 0xFF) {
                    if (fn_80253DD0(lbl_8063D540->_084[LAYOUT_BACK]) == 3) {
                        playLayout(11, 9);
                        playLayout(LAYOUT_BACK, 3);
                        playLayout(LAYOUT_TITLE, 1);
                        lbl_8063D540->_0dc = 0x49;
                    }
                } else if (fn_80253DD0(lbl_8063D540->_084[11]) == 3) {
                    lbl_8063D540->_0dc = 0x49;
                    fn_80056274();
                    fn_80056458(TRUE);
                }
                break;
            case 0x49:
                if (lbl_8063D540->_0e1 == 0xFF) {
                    if (fn_80253DD0(lbl_8063D540->_084[11]) == 3) {
                        showLayout(11, FALSE);
                        showLayout(LAYOUT_BACK, FALSE);
                        showLayout(LAYOUT_TITLE, FALSE);
                        fn_80162940(VARIABLE_SCREEN, 6, TRUE);
                        lbl_8063D540->_0dc = 0x2B;
                        lbl_8063D540->_0e1 = 6;
                    }
                } else if (fn_800562F8()) {
                    lbl_8063D540->_0dc = 0;
                    fn_80162940(VARIABLE_SCREEN, 6, TRUE);
                    fn_80162940(0x25E, lbl_8063D540->_0e1, TRUE);
                    lbl_8063F640->fn_802267A8(0xAF2);
                }
                break;
            // TODO States from 0x4A: fifth submenu (shop), layout 12
            case 0x4A:
                fn_80118070(lbl_8063D540, TRUE);
                lbl_8063D540->_12c = 7;
                lbl_8063D540->fn_8011563C(6);
                fn_80162940(VARIABLE_SCREEN, 2, TRUE);
                showLayout(12, TRUE);
                playLayout(12, 0xA);
                lbl_8063D540->_0dc = 0x4B;
                switch (lbl_8063D540->_0e1) {
                    case 1: lbl_8063D540->_118 = 0x2B23; break;
                    case 2: lbl_8063D540->_118 = 0x2B24; break;
                }
                if (!fn_80162A90(0x182)) {
                    lbl_8063D540->_118 = 0;
                    lbl_8063D540->_220_8 = 1;
                }
                break;
            case 0x4B:
                if (fn_80253DD0(lbl_8063D540->_084[12]) == 3) {
                    lbl_8063D540->_0dc = 0x4C;
                    fn_800598F8(0, 0);
                    fn_800599C0(ENTRY_BACK);
                    fn_800599C8(1, 0, 0, 2, ENTRY_BACK, 0);
                    fn_800599C8(2, 0, 1, 0, ENTRY_BACK, 0);
                    fn_800599C8(ENTRY_BACK, 2, 1, 0, 0, 0);
                    lbl_8063D540->_0e0 = lbl_8063D540->_0e1;
                    if (!fn_80162A90(0x182)) {
                        lbl_8063D540->_0dc = 0x195;
                    }
                }
                break;
            case 0x4C: {
                u32 result = fn_80059A6C(1, lbl_8063D540->_0e0, 0, 1);
                if (result) {
                    if (result & RESULT_PRESSED) {
                        switch ((u16)result) {
                            case 1:
                                playLayout(12, 4);
                                playLayout(LAYOUT_BACK, 2);
                                lbl_8063D540->_0dc = 0x4D;
                                lbl_8063D540->_0e1 = 1;
                                break;
                            case 2:
                                playLayout(12, 5);
                                playLayout(LAYOUT_BACK, 2);
                                lbl_8063D540->_0dc = 0x4D;
                                lbl_8063D540->_0e1 = 2;
                                break;
                            case ENTRY_BACK:
                            case RESULT_CANCELLED:
                                playLayout(12, 8);
                                playLayout(LAYOUT_BACK, 1);
                                lbl_8063D540->_0dc = 0x4D;
                                lbl_8063D540->_0e1 = 0xFF;
                                break;
                        }
                    } else {
                        switch (result) {
                            case 1:
                                playLayout(12, 0);
                                playLayout(LAYOUT_BACK, 2);
                                lbl_8063D540->_118 = 0x2B23;
                                break;
                            case 2:
                                playLayout(12, 1);
                                playLayout(LAYOUT_BACK, 2);
                                lbl_8063D540->_118 = 0x2B24;
                                break;
                            case ENTRY_BACK:
                                playLayout(12, 8);
                                playLayout(LAYOUT_BACK, 0);
                                lbl_8063D540->_118 = 0;
                                break;
                        }
                    }
                }
                break;
            }
            case 0x4D:
                if (lbl_8063D540->_0e1 == 0xFF) {
                    if (fn_80253DD0(lbl_8063D540->_084[LAYOUT_BACK]) == 3) {
                        playLayout(12, 9);
                        playLayout(LAYOUT_BACK, 3);
                        playLayout(LAYOUT_TITLE, 1);
                        lbl_8063D540->_0dc = 0x4E;
                    }
                } else if (fn_80253DD0(lbl_8063D540->_084[12]) == 3) {
                    playLayout(12, 9);
                    fn_80056274();
                    lbl_8063D540->_0dc = 0x4E;
                }
                break;
            case 0x4E:
                if (fn_800562F8()) {
                    if (fn_80253DD0(lbl_8063D540->_084[12]) == 3) {
                        showLayout(12, FALSE);
                        lbl_8063D540->_0dc = 0x2B;
                        fn_80162940(VARIABLE_SCREEN, 7, TRUE);
                        switch (lbl_8063D540->_0e1) {
                            case 1:
                            case 2:
                                showLayout(LAYOUT_BACK, FALSE);
                                showLayout(LAYOUT_TITLE, FALSE);
                                lbl_8063D540->_0dc = 0x4F;
                                lbl_8063D540->_220_15 = 0;
                                lbl_8063D540->fn_80114A70(false);
                                fn_800AB9EC();
                                fn_8013A9BC();
                                fn_800562BC();
                                if (lbl_8063D540->_0e1 == 1) {
                                    fn_8013AEE0(FALSE);
                                } else {
                                    fn_8013AEE0(TRUE);
                                }
                                break;
                            default:
                                showLayout(LAYOUT_BACK, FALSE);
                                showLayout(LAYOUT_TITLE, FALSE);
                                lbl_8063D540->_0dc = 0x2B;
                                lbl_8063D540->_0e1 = 7;
                                break;
                        }
                    }
                    break;
                }
            // fall through: while the fade is not finished, the result of the previous visit is still read
            case 0x4F:
                if ((s32)fn_8013B03C() == 0xC000) {
                    lbl_8063D540->_0dc = 0x4A;
                    lbl_8063D540->_0e1 = fn_8013B030() == 0 ? 1 : 2;
                    fn_8013AF6C();
                }
                break;
            // TODO States from 0x50: sixth submenu (profile), layout 4
            case 0x50:
                lbl_8063D540->_318 = fn_8011A5F0();
                if (lbl_8063D540->_318 != 0xFFFF) {
                    fn_801164A0();
                    return;
                }
                fn_801150AC();
                fn_80118070(lbl_8063D540, TRUE);
                lbl_8063D540->_12c = 8;
                lbl_8063D540->fn_8011563C(7);
                fn_80162940(VARIABLE_SCREEN, 2, TRUE);
                showLayout(4, TRUE);
                playLayout(4, 0xA);
                lbl_8063D540->_0dc = 0x51;
                switch (lbl_8063D540->_0e1) {
                    case 2: break;
                    case 1: lbl_8063D540->_118 = 0x2B29; break;
                    case 3:
                        lbl_8063D540->_118 = 0x2B2B;
                        lbl_8063D540->_0e1 = 2;
                        break;
                }
                if (!fn_80162A90(0x183)) {
                    lbl_8063D540->_118 = 0;
                    lbl_8063D540->_220_8 = 1;
                }
                break;
            case 0x51:
                if (fn_80253DD0(lbl_8063D540->_084[4]) == 3) {
                    lbl_8063D540->_0dc = 0x52;
                    fn_800598F8(0, 0);
                    fn_800599C8(1, 0, 0, 2, ENTRY_BACK, 0);
                    fn_800599C8(2, 0, 1, 0, ENTRY_BACK, 0);
                    fn_800599C8(ENTRY_BACK, 2, 0, 0, 0, 0);
                    lbl_8063D540->_0e0 = lbl_8063D540->_0e1;
                    if (!fn_80162A90(0x183)) {
                        lbl_8063D540->_0dc = 0x19E;
                    }
                }
                break;
            case 0x52: {
                u32 result = fn_80059A6C(0x29, lbl_8063D540->_0e0, 0, 1);
                if (result) {
                    if (result & RESULT_PRESSED) {
                        int sound = BUTTON_SOUND_NONE;
                        switch ((u16)result) {
                            case 1:
                                playLayout(4, 4);
                                playLayout(LAYOUT_BACK, 2);
                                lbl_8063D540->_0dc = 0x53;
                                lbl_8063D540->_0e1 = 1;
                                sound = BUTTON_SOUND_PRESS;
                                break;
                            case 2:
                                playLayout(4, 5);
                                playLayout(LAYOUT_BACK, 2);
                                lbl_8063D540->_0dc = 0x53;
                                lbl_8063D540->_0e1 = 3;
                                sound = BUTTON_SOUND_PRESS;
                                break;
                            case ENTRY_BACK:
                            case RESULT_CANCELLED:
                                playLayout(4, 8);
                                playLayout(LAYOUT_BACK, 1);
                                lbl_8063D540->_0dc = 0x53;
                                lbl_8063D540->_0e1 = 0xFF;
                                sound = BUTTON_SOUND_BACK;
                                break;
                        }
                        if (sound) {
                            fn_8005A4CC(sound);
                        }
                    } else {
                        switch (result) {
                            case 1:
                                playLayout(4, 0);
                                playLayout(LAYOUT_BACK, 2);
                                lbl_8063D540->_118 = 0x2B29;
                                break;
                            case 2:
                                playLayout(4, 1);
                                playLayout(LAYOUT_BACK, 2);
                                lbl_8063D540->_118 = 0x2B2B;
                                break;
                            case ENTRY_BACK:
                                playLayout(4, 8);
                                playLayout(LAYOUT_BACK, 0);
                                lbl_8063D540->_118 = 0;
                                break;
                        }
                    }
                }
                break;
            }
            case 0x53:
                if (lbl_8063D540->_0e1 == 0xFF) {
                    if (fn_80253DD0(lbl_8063D540->_084[LAYOUT_BACK]) == 3) {
                        lbl_8063D540->_0dc = 0x54;
                        playLayout(4, 9);
                        playLayout(LAYOUT_BACK, 3);
                        playLayout(LAYOUT_TITLE, 1);
                    }
                } else if (fn_80253DD0(lbl_8063D540->_084[4]) == 3) {
                    lbl_8063D540->_0dc = 0x55;
                    fn_80056274();
                }
                break;
            case 0x54:
                if (fn_80253DD0(lbl_8063D540->_084[4]) == 3) {
                    showLayout(4, FALSE);
                    lbl_8063D540->_0dc = 0x2B;
                    fn_80162940(VARIABLE_SCREEN, 8, TRUE);
                    showLayout(LAYOUT_BACK, FALSE);
                    showLayout(LAYOUT_TITLE, FALSE);
                    lbl_8063D540->_0dc = 0x2B;
                    lbl_8063D540->_0e1 = 3;
                }
                break;
            case 0x55:
                if (fn_800562F8()) {
                    showLayout(4, FALSE);
                    lbl_8063D540->_0dc = 0x2B;
                    fn_80162940(VARIABLE_SCREEN, 8, TRUE);
                    switch (lbl_8063D540->_0e1) {
                        case 2: break;
                        case 1:
                            showLayout(LAYOUT_BACK, FALSE);
                            showLayout(LAYOUT_TITLE, FALSE);
                            lbl_8063D540->_0dc = 0x56;
                            lbl_8063D540->_220_15 = 0;
                            lbl_8063D540->fn_80114A70(false);
                            fn_800579FC(2);
                            fn_800562BC();
                            break;
                        case 3:
                            showLayout(LAYOUT_TITLE, FALSE);
                            lbl_8063D540->_0dc = 0x59;
                            lbl_8063D540->_220_15 = 0;
                            lbl_8063D540->fn_80114A70(false);
                            fn_800579FC(2);
                            fn_800562BC();
                            break;
                    }
                }
                break;
            case 0x56:
                lbl_8063D540->_260 = fn_8015F6E0()->_00010;
                fn_800AAE2C(2);
                lbl_8063D540->_0dc = 0x57;
                break;
            case 0x57:
                if (!fn_800ABAE8()) {
                    lbl_8063D540->_0dc = 0x58;
                }
                break;
            case 0x58:
                if (fn_800562F8()) {
                    fn_800562BC();
                    fn_80057FB4(2);
                    lbl_8063D540->_0dc = 0x50;
                }
                break;
            // TODO States from 0x59: list of the sixth submenu, layout 6, that the arrows scroll by one line
            case 0x59:
                showLayout(6, TRUE);
                showLayout(LAYOUT_ARROWS, TRUE);
                playLayout(6, 2);
                playLayout(LAYOUT_ARROWS, 6);
                lbl_8063D540->_124 = 0;
                lbl_8063D540->_126 = 0;
                lbl_8063D540->_128 = lbl_8063D540->_15a;
                lbl_8063D540->_0dc = 0x5A;
                break;
            case 0x5A:
                if (fn_80253DD0(lbl_8063D540->_084[6]) == 3) {
                    lbl_8063D540->_0dc = 0x5B;
                    fn_800598F8(0, 0);
                    fn_800599C8(7, 0, 0, 0, 8, 0);
                    fn_800599C8(8, 7, 0, 0, ENTRY_BACK, 0);
                    fn_800599C8(ENTRY_BACK, 8, 0, 0, 0, 0);
                }
                break;
            case 0x5B: {
                u32 result = fn_80059A6C(0x2F, ENTRY_BACK, 0, 1);
                if (result) {
                    lbl_8063D540->_120 = (u16)result;
                    if (result & RESULT_PRESSED) {
                        int sound = BUTTON_SOUND_NONE;
                        switch (lbl_8063D540->_120) {
                            case 7:
                                if (lbl_8063D540->_124) {
                                    playLayout(6, 3);
                                    playLayout(LAYOUT_BACK, 2);
                                    playLayout(LAYOUT_ARROWS, 4);
                                    lbl_8063D540->_0dc = 0x5C;
                                    fn_8000B170(SOUND_SCROLL, 0, 1.f);
                                } else {
                                    fn_8000B170(SOUND_REFUSED, 0, 1.f);
                                }
                                break;
                            case 8:
                                if (lbl_8063D540->_124 + 6 < lbl_8063D540->_128) {
                                    playLayout(6, 4);
                                    playLayout(LAYOUT_BACK, 2);
                                    playLayout(LAYOUT_ARROWS, 4);
                                    lbl_8063D540->_0dc = 0x5C;
                                    lbl_8063D540->_126 = lbl_8063D540->_124 + 1;
                                    lbl_8063D540->_12a = 4;
                                    fn_8000B170(SOUND_SCROLL, 0, 1.f);
                                } else {
                                    fn_8000B170(SOUND_REFUSED, 0, 1.f);
                                }
                                break;
                            case ENTRY_BACK:
                            case RESULT_CANCELLED:
                                playLayout(6, 0);
                                playLayout(LAYOUT_BACK, 1);
                                playLayout(LAYOUT_ARROWS, 4);
                                lbl_8063D540->_120 = 0x14;
                                lbl_8063D540->_0dc = 0x5D;
                                sound = BUTTON_SOUND_BACK;
                                break;
                        }
                        if (sound) {
                            fn_8005A4CC(sound);
                        }
                    } else {
                        switch (result) {
                            case 7:
                                playLayout(6, 0);
                                playLayout(LAYOUT_BACK, 2);
                                playLayout(LAYOUT_ARROWS, 0);
                                break;
                            case 8:
                                playLayout(6, 0);
                                playLayout(LAYOUT_BACK, 2);
                                playLayout(LAYOUT_ARROWS, 1);
                                break;
                            case ENTRY_BACK:
                                playLayout(6, 0);
                                playLayout(LAYOUT_BACK, 0);
                                playLayout(LAYOUT_ARROWS, 4);
                                break;
                        }
                    }
                }
                break;
            }
            case 0x5C:
                if (fn_80253DD0(lbl_8063D540->_084[6]) == 3) {
                    playLayout(6, 0);
                    if (lbl_8063D540->_120 == 7) {
                        playLayout(LAYOUT_ARROWS, 0);
                        lbl_8063D540->_126 = lbl_8063D540->_124 - 1;
                        lbl_8063D540->_12a = 0;
                    } else {
                        playLayout(LAYOUT_ARROWS, 1);
                    }
                    lbl_8063D540->_0dc = 0x5B;
                }
                break;
            case 0x5D:
                if (fn_80253DD0(lbl_8063D540->_084[LAYOUT_BACK]) == 3) {
                    fn_80056274();
                    lbl_8063D540->_0dc = 0x5E;
                }
                break;
            case 0x5E:
                if (fn_800562F8()) {
                    showLayout(6, FALSE);
                    showLayout(LAYOUT_ARROWS, FALSE);
                    playLayout(LAYOUT_BACK, 2);
                    fn_800562BC();
                    lbl_8063D540->_0dc = 0x50;
                    fn_80057FB4(2);
                }
                break;
            // TODO States from 0xE5: choice of a group (layout 20), then of one of its parts (layout 21)
            case 0xE5:
                lbl_8063D540->_12c = 0xB;
                showLayout(20, TRUE);
                playLayout(20, 8);
                lbl_8063D540->_0dc = 0xE6;
                switch (lbl_8063D540->_165) {
                    case 1: lbl_8063D540->_118 = 0x5072; break;
                    case 2: lbl_8063D540->_118 = 0x5073; break;
                    case 3: lbl_8063D540->_118 = 0x5074; break;
                }
                break;
            case 0xE6:
                if (fn_80253DD0(lbl_8063D540->_084[20]) == 3) {
                    lbl_8063D540->_0dc = 0xE7;
                    fn_800598F8(0, 0);
                    fn_800599C0(ENTRY_BACK);
                    fn_800599C8(1, 0, 0, 2, ENTRY_BACK, 0);
                    fn_800599C8(2, 0, 1, 3, ENTRY_BACK, 0);
                    fn_800599C8(3, 0, 2, 0, ENTRY_BACK, 0);
                    fn_800599C8(ENTRY_BACK, 3, 1, 0, 0, 0);
                    lbl_8063D540->_164 = 0;
                }
                break;
            case 0xE7: {
                u32 result = fn_80059A6C(1, lbl_8063D540->_165, 0, 1);
                if (result) {
                    if (result & RESULT_PRESSED) {
                        switch ((u16)result) {
                            case 1:
                                playLayout(20, 1);
                                playLayout(LAYOUT_BACK, 2);
                                lbl_8063D540->_0dc = 0xE8;
                                if (lbl_8063D540->_165 != 1) {
                                    lbl_8063D540->_166 = 1;
                                    lbl_8063D540->_167 = 0;
                                }
                                lbl_8063D540->_165 = 1;
                                break;
                            case 2:
                                playLayout(20, 3);
                                playLayout(LAYOUT_BACK, 2);
                                lbl_8063D540->_0dc = 0xE8;
                                if (lbl_8063D540->_165 != 2) {
                                    lbl_8063D540->_166 = 1;
                                    lbl_8063D540->_167 = 0;
                                }
                                lbl_8063D540->_165 = 2;
                                break;
                            case 3:
                                playLayout(20, 5);
                                playLayout(LAYOUT_BACK, 2);
                                lbl_8063D540->_0dc = 0xE8;
                                if (lbl_8063D540->_165 != 3) {
                                    lbl_8063D540->_166 = 1;
                                    lbl_8063D540->_167 = 0;
                                }
                                lbl_8063D540->_165 = 3;
                                break;
                            case ENTRY_BACK:
                            case RESULT_CANCELLED:
                                playLayout(20, 6);
                                playLayout(LAYOUT_BACK, 1);
                                lbl_8063D540->_0dc = 0xE8;
                                lbl_8063D540->_164 = 1;
                                break;
                        }
                    } else {
                        switch (result) {
                            case 1:
                                playLayout(20, 0);
                                playLayout(LAYOUT_BACK, 2);
                                lbl_8063D540->_118 = 0x5072;
                                break;
                            case 2:
                                playLayout(20, 2);
                                playLayout(LAYOUT_BACK, 2);
                                lbl_8063D540->_118 = 0x5073;
                                break;
                            case 3:
                                playLayout(20, 4);
                                playLayout(LAYOUT_BACK, 2);
                                lbl_8063D540->_118 = 0x5074;
                                break;
                            case ENTRY_BACK:
                                playLayout(20, 6);
                                playLayout(LAYOUT_BACK, 0);
                                lbl_8063D540->_118 = 0;
                                break;
                        }
                    }
                }
                break;
            }
            case 0xE8:
                if (lbl_8063D540->_164) {
                    if (fn_80253DD0(lbl_8063D540->_084[LAYOUT_BACK]) == 3) {
                        fn_80056274();
                        fn_80056458(TRUE);
                        lbl_8063D540->_0dc = 0xEA;
                    }
                } else if (fn_80253DD0(lbl_8063D540->_084[20]) == 3) {
                    playLayout(20, 7);
                    lbl_8063D540->_0dc = 0xE9;
                }
                break;
            case 0xE9:
                if (fn_80253DD0(lbl_8063D540->_084[20]) == 3) {
                    showLayout(20, FALSE);
                    lbl_8063D540->_0dc = 0xEB;
                }
                break;
            case 0xEB:
                lbl_8063D540->_12c = 0xC;
                lbl_8063D540->_220_15 = 1;
                showLayout(21, TRUE);
                playLayout(21, 0xE);
                lbl_8063D540->_0dc = 0xEC;
                switch (lbl_8063D540->_166) {
                    case 1: lbl_8063D540->_118 = lbl_8041AAEC[lbl_8063D540->_165 - 1][0]; break;
                    case 2: lbl_8063D540->_118 = lbl_8041AAEC[lbl_8063D540->_165 - 1][1]; break;
                    case 3: lbl_8063D540->_118 = lbl_8041AAEC[lbl_8063D540->_165 - 1][2]; break;
                    case 4: lbl_8063D540->_118 = lbl_8041AAEC[lbl_8063D540->_165 - 1][3]; break;
                    case 5: lbl_8063D540->_118 = lbl_8041AAEC[lbl_8063D540->_165 - 1][4]; break;
                    case 6: lbl_8063D540->_118 = lbl_8041AAEC[lbl_8063D540->_165 - 1][5]; break;
                }
                break;
            case 0xEC: {
                if (fn_80253DD0(lbl_8063D540->_084[21]) == 3) {
                    lbl_8063D540->_0dc = 0xED;
                    s16 last = -1;
                    fn_800598F8(0, 0);
                    fn_800599C0(ENTRY_BACK);
                    for (u32 i = 0; i < 6; i++) {
                        if (lbl_8041AAC8[lbl_8063D540->_165 - 1][i] == 0) {
                            break;
                        }
                        last++;
                    }
                    // The up, left, right and down links of the entries, for each number of entries; the last row is
                    // the back button.
                    u16 links[6][7][4] = {
                        {{0, 0, 0, ENTRY_BACK},
                         {0, 0, 0, 0},
                         {0, 0, 0, 0},
                         {0, 0, 0, 0},
                         {0, 0, 0, 0},
                         {0, 0, 0, 0},
                         {1, 1, 0, 0}},
                        {{0, 0, 2, ENTRY_BACK},
                         {0, 1, 0, ENTRY_BACK},
                         {0, 0, 0, 0},
                         {0, 0, 0, 0},
                         {0, 0, 0, 0},
                         {0, 0, 0, 0},
                         {2, 1, 0, 0}},
                        {         {0, 0, 2, 3},
                         {0, 1, 0, ENTRY_BACK},
                         {1, 0, 2, ENTRY_BACK},
                         {0, 0, 0, 0},
                         {0, 0, 0, 0},
                         {0, 0, 0, 0},
                         {2, 3, 0, 0}},
                        {         {0, 0, 2, 3},
                         {0, 1, 0, 4},
                         {1, 0, 4, ENTRY_BACK},
                         {2, 3, 0, ENTRY_BACK},
                         {0, 0, 0, 0},
                         {0, 0, 0, 0},
                         {4, 3, 0, 0}},
                        {         {0, 0, 2, 3},
                         {0, 1, 0, 4},
                         {1, 0, 4, 5},
                         {2, 3, 0, ENTRY_BACK},
                         {3, 4, 0, ENTRY_BACK},
                         {0, 0, 0, 0},
                         {4, 5, 0, 0}},
                        {         {0, 0, 2, 3},
                         {0, 1, 0, 4},
                         {1, 0, 4, 5},
                         {2, 3, 0, 6},
                         {3, 0, 6, ENTRY_BACK},
                         {4, 5, 0, ENTRY_BACK},
                         {6, 5, 0, 0}}
                    };
                    fn_800599C8(1, links[last][0][0], links[last][0][1], links[last][0][2], links[last][0][3], 0);
                    fn_800599C8(2, links[last][1][0], links[last][1][1], links[last][1][2], links[last][1][3], 0);
                    fn_800599C8(3, links[last][2][0], links[last][2][1], links[last][2][2], links[last][2][3], 0);
                    fn_800599C8(4, links[last][3][0], links[last][3][1], links[last][3][2], links[last][3][3], 0);
                    fn_800599C8(5, links[last][4][0], links[last][4][1], links[last][4][2], links[last][4][3], 0);
                    fn_800599C8(6, links[last][5][0], links[last][5][1], links[last][5][2], links[last][5][3], 0);
                    fn_800599C8(ENTRY_BACK,
                                links[last][6][0],
                                links[last][6][1],
                                links[last][6][2],
                                links[last][6][3],
                                0);
                    lbl_8063D540->_164 = 0;
                }
                break;
            }
            case 0xED: {
                u32 result = fn_80059A6C(1, lbl_8063D540->_166, 0, 1);
                if (result) {
                    if (result & RESULT_PRESSED) {
                        switch ((u16)result) {
                            case 1:
                                playLayout(21, 1);
                                playLayout(LAYOUT_BACK, 2);
                                lbl_8063D540->_0dc = 0xEE;
                                if (lbl_8063D540->_166 != 1) {
                                    lbl_8063D540->_167 = 0;
                                }
                                lbl_8063D540->_166 = 1;
                                break;
                            case 2:
                                playLayout(21, 3);
                                playLayout(LAYOUT_BACK, 2);
                                lbl_8063D540->_0dc = 0xEE;
                                if (lbl_8063D540->_166 != 2) {
                                    lbl_8063D540->_167 = 0;
                                }
                                lbl_8063D540->_166 = 2;
                                break;
                            case 3:
                                playLayout(21, 5);
                                playLayout(LAYOUT_BACK, 2);
                                lbl_8063D540->_0dc = 0xEE;
                                if (lbl_8063D540->_166 != 3) {
                                    lbl_8063D540->_167 = 0;
                                }
                                lbl_8063D540->_166 = 3;
                                break;
                            case 4:
                                playLayout(21, 7);
                                playLayout(LAYOUT_BACK, 2);
                                lbl_8063D540->_0dc = 0xEE;
                                if (lbl_8063D540->_166 != 4) {
                                    lbl_8063D540->_167 = 0;
                                }
                                lbl_8063D540->_166 = 4;
                                break;
                            case 5:
                                playLayout(21, 9);
                                playLayout(LAYOUT_BACK, 2);
                                lbl_8063D540->_0dc = 0xEE;
                                if (lbl_8063D540->_166 != 5) {
                                    lbl_8063D540->_167 = 0;
                                }
                                lbl_8063D540->_166 = 5;
                                break;
                            case 6:
                                playLayout(21, 0xB);
                                playLayout(LAYOUT_BACK, 2);
                                lbl_8063D540->_0dc = 0xEE;
                                if (lbl_8063D540->_166 != 6) {
                                    lbl_8063D540->_167 = 0;
                                }
                                lbl_8063D540->_166 = 6;
                                break;
                            case ENTRY_BACK:
                            case RESULT_CANCELLED:
                                playLayout(21, 0xC);
                                playLayout(LAYOUT_BACK, 1);
                                lbl_8063D540->_0dc = 0xEE;
                                lbl_8063D540->_164 = 1;
                                break;
                        }
                    } else {
                        switch (result) {
                            case 1:
                                playLayout(21, 0);
                                playLayout(LAYOUT_BACK, 2);
                                lbl_8063D540->_118 = lbl_8041AAEC[lbl_8063D540->_165 - 1][0];
                                break;
                            case 2:
                                playLayout(21, 2);
                                playLayout(LAYOUT_BACK, 2);
                                lbl_8063D540->_118 = lbl_8041AAEC[lbl_8063D540->_165 - 1][1];
                                break;
                            case 3:
                                playLayout(21, 4);
                                playLayout(LAYOUT_BACK, 2);
                                lbl_8063D540->_118 = lbl_8041AAEC[lbl_8063D540->_165 - 1][2];
                                break;
                            case 4:
                                playLayout(21, 6);
                                playLayout(LAYOUT_BACK, 2);
                                lbl_8063D540->_118 = lbl_8041AAEC[lbl_8063D540->_165 - 1][3];
                                break;
                            case 5:
                                playLayout(21, 8);
                                playLayout(LAYOUT_BACK, 2);
                                lbl_8063D540->_118 = lbl_8041AAEC[lbl_8063D540->_165 - 1][4];
                                break;
                            case 6:
                                playLayout(21, 0xA);
                                playLayout(LAYOUT_BACK, 2);
                                lbl_8063D540->_118 = lbl_8041AAEC[lbl_8063D540->_165 - 1][5];
                                break;
                            case ENTRY_BACK:
                                playLayout(21, 0xC);
                                playLayout(LAYOUT_BACK, 0);
                                lbl_8063D540->_118 = 0;
                                break;
                        }
                    }
                }
                break;
            }
            case 0xEE:
                if (lbl_8063D540->_164) {
                    if (fn_80253DD0(lbl_8063D540->_084[LAYOUT_BACK]) == 3) {
                        playLayout(21, 0xD);
                        lbl_8063D540->_0dc = 0xF0;
                    }
                } else if (fn_80253DD0(lbl_8063D540->_084[21]) == 3) {
                    playLayout(21, 0xD);
                    lbl_8063D540->_0dc = 0xEF;
                }
                break;
            case 0xEF:
                if (fn_80253DD0(lbl_8063D540->_084[21]) == 3) {
                    showLayout(21, FALSE);
                    lbl_8063D540->_0dc = 0xF1;
                }
                break;
            case 0xF0:
                if (fn_80253DD0(lbl_8063D540->_084[21]) == 3) {
                    showLayout(21, FALSE);
                    lbl_8063D540->_0dc = 0xE5;
                }
                break;
            // TODO States from 0xF1: list of the part, six lines at a time (layout 22)
            case 0xF1: {
                lbl_8063D540->_12c = 0xD;
                u16 count = (u8)fn_8013314C(lbl_8063D540->_168, (lbl_8063D540->_165 << 4) | lbl_8063D540->_166, 0x30);
                lbl_8063D540->_124 = lbl_8063D540->_167;
                lbl_8063D540->_126 = lbl_8063D540->_167;
                lbl_8063D540->_128 = count;
                lbl_8063D540->_1c8 = count;
                lbl_8063D540->_120 = 1;
                if (lbl_8063D540->_124 + 6 >= lbl_8063D540->_128) {
                    if (lbl_8063D540->_128 - 6 >= 0) {
                        lbl_8063D540->_120 = 7 - (lbl_8063D540->_128 - lbl_8063D540->_124);
                        lbl_8063D540->_126 = lbl_8063D540->_124 = lbl_8063D540->_128 - 6;
                    } else {
                        lbl_8063D540->_120 = lbl_8063D540->_167 + 1;
                        lbl_8063D540->_124 = 0;
                        lbl_8063D540->_126 = 0;
                    }
                }
                lbl_8063D540->_220_15 = 0;
                showLayout(22, TRUE);
                playLayout(22, 0xE);
                showLayout(LAYOUT_ARROWS, TRUE);
                playLayout(LAYOUT_ARROWS, 6);
                lbl_8063D540->_0dc = 0xF2;
                break;
            }
            case 0xF2:
                if (fn_80253DD0(lbl_8063D540->_084[22]) == 3) {
                    lbl_8063D540->_0dc = 0xF3;
                    fn_800598F8(0, 0);
                    lbl_8063D540->_220_7 = 0;
                    fn_800599C8(1, ENTRY_ABOVE, 0, 7, 2, 0);
                    fn_800599C8(2, 1, 0, 7, 3, 0);
                    fn_800599C8(3, 2, 0, 8, 4, 0);
                    fn_800599C8(4, 3, 0, 8, 5, 0);
                    fn_800599C8(5, 4, 0, 8, 6, 0);
                    fn_800599C8(6, 5, 0, ENTRY_BACK, ENTRY_BELOW, 0);
                    fn_800599C8(7, 0, 2, 0, 8, 0);
                    fn_800599C8(8, 7, 4, 0, ENTRY_BACK, 0);
                    fn_800599C8(ENTRY_BACK, 8, 6, 0, 0, 0);
                    fn_800599C8(ENTRY_ABOVE, 0, 0, 0, 0, 0);
                    fn_800599C8(ENTRY_BELOW, 0, 0, 0, 0, 0);
                    lbl_8063D540->_164 = 0;
                }
                break;
            case 0xF3: {
                u32 result = fn_80059A6C(0x3F, (u8)lbl_8063D540->_120, 0, 1);
                if (result) {
                    lbl_8063D540->_120 = (u16)result;
                    if (result & RESULT_PRESSED) {
                        int sound = BUTTON_SOUND_NONE;
                        switch (lbl_8063D540->_120) {
                            case 1:
                                if (lbl_8063D540->_128 >= 1) {
                                    playLayout(22, 6);
                                    playLayout(LAYOUT_BACK, 2);
                                    playLayout(LAYOUT_ARROWS, 4);
                                    lbl_8063D540->_0dc = 0xF5;
                                    sound = BUTTON_SOUND_PRESS;
                                }
                                break;
                            case 2:
                                if (lbl_8063D540->_128 >= 2) {
                                    playLayout(22, 7);
                                    playLayout(LAYOUT_BACK, 2);
                                    playLayout(LAYOUT_ARROWS, 4);
                                    lbl_8063D540->_0dc = 0xF5;
                                    sound = BUTTON_SOUND_PRESS;
                                }
                                break;
                            case 3:
                                if (lbl_8063D540->_128 >= 3) {
                                    playLayout(22, 8);
                                    playLayout(LAYOUT_BACK, 2);
                                    playLayout(LAYOUT_ARROWS, 4);
                                    lbl_8063D540->_0dc = 0xF5;
                                    sound = BUTTON_SOUND_PRESS;
                                }
                                break;
                            case 4:
                                if (lbl_8063D540->_128 >= 4) {
                                    playLayout(22, 9);
                                    playLayout(LAYOUT_BACK, 2);
                                    playLayout(LAYOUT_ARROWS, 4);
                                    lbl_8063D540->_0dc = 0xF5;
                                    sound = BUTTON_SOUND_PRESS;
                                }
                                break;
                            case 5:
                                if (lbl_8063D540->_128 >= 5) {
                                    playLayout(22, 0xA);
                                    playLayout(LAYOUT_BACK, 2);
                                    playLayout(LAYOUT_ARROWS, 4);
                                    lbl_8063D540->_0dc = 0xF5;
                                    sound = BUTTON_SOUND_PRESS;
                                }
                                break;
                            case 6:
                                if (lbl_8063D540->_128 >= 6) {
                                    playLayout(22, 0xB);
                                    playLayout(LAYOUT_BACK, 2);
                                    playLayout(LAYOUT_ARROWS, 4);
                                    lbl_8063D540->_0dc = 0xF5;
                                    sound = BUTTON_SOUND_PRESS;
                                }
                                break;
                            case 7:
                                if (lbl_8063D540->_124) {
                                    playLayout(22, 0xF);
                                    playLayout(LAYOUT_BACK, 2);
                                    playLayout(LAYOUT_ARROWS, 4);
                                    lbl_8063D540->_0dc = 0xF4;
                                    fn_8000B170(SOUND_SCROLL, 0, 1.f);
                                } else {
                                    fn_8000B170(SOUND_REFUSED, 0, 1.f);
                                }
                                break;
                            case 8:
                                if (lbl_8063D540->_124 + 6 < lbl_8063D540->_128) {
                                    playLayout(22, 0x10);
                                    playLayout(LAYOUT_BACK, 2);
                                    playLayout(LAYOUT_ARROWS, 4);
                                    lbl_8063D540->_0dc = 0xF4;
                                    lbl_8063D540->_126 = lbl_8063D540->_124 + 1;
                                    lbl_8063D540->_12a = 0x10;
                                    fn_8000B170(SOUND_SCROLL, 0, 1.f);
                                } else {
                                    fn_8000B170(SOUND_REFUSED, 0, 1.f);
                                }
                                break;
                            case ENTRY_BACK:
                            case RESULT_CANCELLED:
                                playLayout(22, 0xC);
                                playLayout(LAYOUT_BACK, 1);
                                playLayout(LAYOUT_ARROWS, 4);
                                lbl_8063D540->_164 = 1;
                                lbl_8063D540->_0dc = 0xF5;
                                sound = BUTTON_SOUND_BACK;
                                break;
                        }
                        if (sound) {
                            fn_8005A4CC(sound);
                        }
                    } else {
                        int sound = BUTTON_SOUND_NONE;
                        switch (result) {
                            case 1:
                                playLayout(22, 0);
                                playLayout(LAYOUT_BACK, 2);
                                playLayout(LAYOUT_ARROWS, 4);
                                sound = BUTTON_SOUND_MOVE;
                                break;
                            case 2:
                                playLayout(22, 1);
                                playLayout(LAYOUT_BACK, 2);
                                playLayout(LAYOUT_ARROWS, 4);
                                sound = BUTTON_SOUND_MOVE;
                                break;
                            case 3:
                                playLayout(22, 2);
                                playLayout(LAYOUT_BACK, 2);
                                playLayout(LAYOUT_ARROWS, 4);
                                sound = BUTTON_SOUND_MOVE;
                                break;
                            case 4:
                                playLayout(22, 3);
                                playLayout(LAYOUT_BACK, 2);
                                playLayout(LAYOUT_ARROWS, 4);
                                sound = BUTTON_SOUND_MOVE;
                                break;
                            case 5:
                                playLayout(22, 4);
                                playLayout(LAYOUT_BACK, 2);
                                playLayout(LAYOUT_ARROWS, 4);
                                sound = BUTTON_SOUND_MOVE;
                                break;
                            case 6:
                                playLayout(22, 5);
                                playLayout(LAYOUT_BACK, 2);
                                playLayout(LAYOUT_ARROWS, 4);
                                sound = BUTTON_SOUND_MOVE;
                                break;
                            case 7:
                                playLayout(22, 0xC);
                                playLayout(LAYOUT_BACK, 2);
                                playLayout(LAYOUT_ARROWS, 0);
                                sound = BUTTON_SOUND_MOVE;
                                break;
                            case 8:
                                playLayout(22, 0xC);
                                playLayout(LAYOUT_BACK, 2);
                                playLayout(LAYOUT_ARROWS, 1);
                                sound = BUTTON_SOUND_MOVE;
                                break;
                            case ENTRY_BACK:
                                playLayout(22, 0xC);
                                playLayout(LAYOUT_BACK, 0);
                                playLayout(LAYOUT_ARROWS, 4);
                                sound = BUTTON_SOUND_MOVE;
                                break;
                            case ENTRY_ABOVE:
                                if (lbl_8063D540->_124) {
                                    playLayout(22, 0xF);
                                    playLayout(LAYOUT_BACK, 2);
                                    playLayout(LAYOUT_ARROWS, 4);
                                    lbl_8063D540->_0dc = 0xF4;
                                    fn_8000B170(SOUND_SCROLL, 0, 1.f);
                                } else {
                                    fn_8000B170(SOUND_REFUSED, 0, 1.f);
                                    playLayout(22, 0);
                                    playLayout(LAYOUT_BACK, 2);
                                    playLayout(LAYOUT_ARROWS, 4);
                                }
                                fn_8005A438(1);
                                break;
                            case ENTRY_BELOW:
                                if (lbl_8063D540->_124 + 6 < lbl_8063D540->_128) {
                                    playLayout(22, 0x10);
                                    playLayout(LAYOUT_BACK, 2);
                                    playLayout(LAYOUT_ARROWS, 4);
                                    lbl_8063D540->_0dc = 0xF4;
                                    lbl_8063D540->_126 = lbl_8063D540->_124 + 1;
                                    lbl_8063D540->_12a = 0x10;
                                    fn_8000B170(SOUND_SCROLL, 0, 1.f);
                                } else {
                                    fn_8000B170(SOUND_REFUSED, 0, 1.f);
                                    playLayout(22, 5);
                                    playLayout(LAYOUT_BACK, 2);
                                    playLayout(LAYOUT_ARROWS, 4);
                                }
                                fn_8005A438(6);
                                break;
                        }
                        if (sound) {
                            if (lbl_8063D540->_220_7) {
                                fn_8005A4CC(sound);
                            } else {
                                lbl_8063D540->_220_7 = 1;
                            }
                        }
                    }
                }
                break;
            }
            case 0xF4:
                if (fn_80253DD0(lbl_8063D540->_084[22]) == 3) {
                    playLayout(22, 0xC);
                    switch (lbl_8063D540->_120) {
                        case 7:
                            playLayout(LAYOUT_ARROWS, 0);
                            lbl_8063D540->_126 = lbl_8063D540->_124 - 1;
                            lbl_8063D540->_12a = 0xC;
                            break;
                        case 8: playLayout(LAYOUT_ARROWS, 1); break;
                        case ENTRY_ABOVE:
                            playLayout(22, 0);
                            lbl_8063D540->_126 = lbl_8063D540->_124 - 1;
                            lbl_8063D540->_12a = 0;
                            break;
                        case ENTRY_BELOW: playLayout(22, 5); break;
                    }
                    lbl_8063D540->_0dc = 0xF3;
                }
                break;
            case 0xF5:
                if (lbl_8063D540->_164) {
                    if (fn_80253DD0(lbl_8063D540->_084[LAYOUT_BACK]) == 3) {
                        playLayout(LAYOUT_ARROWS, 5);
                        playLayout(22, 0xD);
                        lbl_8063D540->_0dc = 0xF7;
                    }
                } else if (fn_80253DD0(lbl_8063D540->_084[22]) == 3) {
                    lbl_8063D540->_167 = lbl_8063D540->_124 + (lbl_8063D540->_120 - 1);
                    playLayout(LAYOUT_ARROWS, 5);
                    playLayout(22, 0xD);
                    lbl_8063D540->_0dc = 0xF6;
                }
                break;
            case 0xF6:
                if (fn_80253DD0(lbl_8063D540->_084[22]) == 3) {
                    showLayout(LAYOUT_ARROWS, FALSE);
                    showLayout(22, FALSE);
                    lbl_8063D540->_0dc = 0xF8;
                }
                break;
            case 0xF7:
                if (fn_80253DD0(lbl_8063D540->_084[22]) == 3) {
                    showLayout(LAYOUT_ARROWS, FALSE);
                    showLayout(22, FALSE);
                    lbl_8063D540->_0dc = 0xEB;
                }
                break;
            // TODO States from 0xF8: details of a line of the list (layouts 23, 24 and 31)
            case 0xF8:
                lbl_8063D540->_220_15 = 0;
                showLayout(23, TRUE);
                playLayout(23, 2);
                showLayout(26, TRUE);
                playLayout(26, 6);
                lbl_8063D540->_0dc = 0xF9;
                lbl_8063D540->_120 = 0xFF;
                break;
            case 0xF9: {
                if (!fn_80162A90(lbl_8063CE34._70.fn_80398F80(lbl_8063D540->_168[lbl_8063D540->_167]))) {
                    fn_80162940(lbl_8063CE34._70.fn_80398F80(lbl_8063D540->_168[lbl_8063D540->_167]), 1, TRUE);
                }
                lbl_8063D540->_220_13 = 0;
                lbl_8063D540->_1ea = 0;
                lbl_8063D540->_126 = 0;
                lbl_8063D540->_1eb = 0;
                for (u32 i = 0; i < 16; i++) {
                    lbl_8063D540->_1ca[i] = 0;
                }
                Unk8015F690 *battle = fn_8015F690();
                for (u32 i = 0; i < 16; i++) {
                    switch (battle->_48) {
                        case 0:
                            lbl_8063D540->_1ca[i] =
                                lbl_8063CE34._70.fn_80399050(lbl_8063D540->_168[lbl_8063D540->_167], i);
                            break;
                        case 3:
                            lbl_8063D540->_1ca[i] =
                                lbl_8063CE34._70.fn_803990A8(lbl_8063D540->_168[lbl_8063D540->_167], i);
                            break;
                        case 1:
                            lbl_8063D540->_1ca[i] =
                                lbl_8063CE34._70.fn_80399100(lbl_8063D540->_168[lbl_8063D540->_167], i);
                            break;
                        case 4:
                            lbl_8063D540->_1ca[i] =
                                lbl_8063CE34._70.fn_80399158(lbl_8063D540->_168[lbl_8063D540->_167], i);
                            break;
                        case 2:
                            lbl_8063D540->_1ca[i] =
                                lbl_8063CE34._70.fn_803991B0(lbl_8063D540->_168[lbl_8063D540->_167], i);
                            break;
                    }
                    if (lbl_8063D540->_1ca[i] == 0) {
                        break;
                    }
                    lbl_8063D540->_1eb++;
                }
                showLayout(24, TRUE);
                playLayout(24, 6);
                showLayout(31, TRUE);
                playLayout(31, 2);
                lbl_8063D540->_0dc = 0xFA;
                break;
            }
            case 0xFA:
                if (fn_80253DD0(lbl_8063D540->_084[24]) == 3) {
                    lbl_8063D540->_0dc = 0xFB;
                    fn_800598F8(1, 0);
                    if (lbl_8063CE34._70.fn_80398FE8(lbl_8063D540->_168[lbl_8063D540->_167]) == 0x81) {
                        fn_800599C8(1, 0, 0, 7, 2, 0);
                        fn_800599C8(2, 1, 0, 8, 0, 0);
                        fn_800599C8(7, 0, 1, 0, 8, 0);
                        fn_800599C8(8, 7, 2, 0, ENTRY_BACK, 0);
                        fn_800599C8(ENTRY_BACK, 8, 2, 0, 0, 0);
                        if (lbl_8063D540->_120 == 0xFF) {
                            lbl_8063D540->_120 = ENTRY_BACK;
                        }
                    } else {
                        fn_800599C8(1, 0, 0, 7, 2, 0);
                        fn_800599C8(2, 1, 0, 8, 3, 0);
                        fn_800599C8(3, 2, 0, ENTRY_BACK, 0, 0);
                        fn_800599C8(7, 0, 1, 0, 8, 0);
                        fn_800599C8(8, 7, 2, 0, ENTRY_BACK, 0);
                        fn_800599C8(ENTRY_BACK, 8, 3, 0, 0, 0);
                        if (lbl_8063D540->_120 == 0xFF) {
                            lbl_8063D540->_120 = 3;
                        }
                    }
                    lbl_8063D540->_164 = 0;
                }
                break;
            case 0xFB: {
                u32 result = fn_80059A6C(0x2F, (u8)lbl_8063D540->_120, 0, 1);
                if (result) {
                    lbl_8063D540->_120 = (u16)result;
                    if (result & RESULT_PRESSED) {
                        int sound = BUTTON_SOUND_NONE;
                        switch (lbl_8063D540->_120) {
                            case 1:
                                if (lbl_8063D540->_1ea) {
                                    playLayout(24, 8);
                                    playLayout(LAYOUT_BACK, 2);
                                    playLayout(26, 4);
                                    lbl_8063D540->_0dc = 0xFC;
                                    lbl_8063D540->_126 = lbl_8063D540->_1ea - 1;
                                    lbl_8063D540->_12a = 8;
                                    fn_8000B170(SOUND_SCROLL, 0, 1.f);
                                } else {
                                    fn_8000B170(SOUND_REFUSED, 0, 1.f);
                                }
                                break;
                            case 2:
                                if (lbl_8063D540->_1ea + 1 != lbl_8063D540->_1eb) {
                                    playLayout(24, 7);
                                    playLayout(LAYOUT_BACK, 2);
                                    playLayout(26, 4);
                                    lbl_8063D540->_0dc = 0xFC;
                                    fn_8000B170(SOUND_SCROLL, 0, 1.f);
                                } else {
                                    fn_8000B170(SOUND_REFUSED, 0, 1.f);
                                }
                                break;
                            case 3:
                                playLayout(24, 3);
                                playLayout(LAYOUT_BACK, 2);
                                playLayout(26, 4);
                                lbl_8063D540->_0dc = 0xFD;
                                sound = BUTTON_SOUND_PRESS;
                                break;
                            case 7:
                                if (lbl_8063D540->_167) {
                                    playLayout(24, 4);
                                    playLayout(LAYOUT_BACK, 2);
                                    playLayout(26, 2);
                                    lbl_8063D540->_0dc = 0xFE;
                                    fn_8000B170(SOUND_SCROLL, 0, 1.f);
                                } else {
                                    fn_8000B170(SOUND_REFUSED, 0, 1.f);
                                }
                                break;
                            case 8:
                                if (lbl_8063D540->_167 + 1 < lbl_8063D540->_1c8) {
                                    playLayout(24, 4);
                                    playLayout(LAYOUT_BACK, 2);
                                    playLayout(26, 3);
                                    lbl_8063D540->_0dc = 0xFE;
                                    fn_8000B170(SOUND_SCROLL, 0, 1.f);
                                } else {
                                    fn_8000B170(SOUND_REFUSED, 0, 1.f);
                                }
                                break;
                            case ENTRY_BACK:
                            case RESULT_CANCELLED:
                                playLayout(24, 4);
                                playLayout(LAYOUT_BACK, 1);
                                playLayout(26, 4);
                                lbl_8063D540->_164 = 1;
                                lbl_8063D540->_0dc = 0xFD;
                                sound = BUTTON_SOUND_BACK;
                                break;
                        }
                        if (sound) {
                            fn_8005A4CC(sound);
                        }
                    } else {
                        switch (result) {
                            case 1:
                                playLayout(24, 0);
                                playLayout(LAYOUT_BACK, 2);
                                playLayout(26, 4);
                                break;
                            case 2:
                                playLayout(24, 1);
                                playLayout(LAYOUT_BACK, 2);
                                playLayout(26, 4);
                                break;
                            case 3:
                                playLayout(24, 2);
                                playLayout(LAYOUT_BACK, 2);
                                playLayout(26, 4);
                                break;
                            case 7:
                                playLayout(24, 4);
                                playLayout(LAYOUT_BACK, 2);
                                playLayout(26, 0);
                                break;
                            case 8:
                                playLayout(24, 4);
                                playLayout(LAYOUT_BACK, 2);
                                playLayout(26, 1);
                                break;
                            case ENTRY_BACK:
                                playLayout(24, 4);
                                playLayout(LAYOUT_BACK, 0);
                                playLayout(26, 4);
                                break;
                        }
                    }
                }
                break;
            }
            case 0xFC:
                if (fn_80253DD0(lbl_8063D540->_084[24]) == 3) {
                    if (lbl_8063D540->_120 == 1) {
                        playLayout(24, 0);
                    } else {
                        playLayout(24, 1);
                        lbl_8063D540->_126 = lbl_8063D540->_1ea + 1;
                        lbl_8063D540->_12a = 1;
                    }
                    lbl_8063D540->_0dc = 0xFB;
                }
                break;
            case 0xFE:
                if (fn_80253DD0(lbl_8063D540->_084[26]) == 3) {
                    playLayout(24, 5);
                    playLayout(31, 1);
                    lbl_8063D540->_0dc = 0xFF;
                }
                break;
            case 0xFF:
                if (fn_80253DD0(lbl_8063D540->_084[24]) == 3) {
                    showLayout(24, FALSE);
                    showLayout(31, FALSE);
                    if (lbl_8063D540->_120 == 7) {
                        lbl_8063D540->_167--;
                    } else {
                        lbl_8063D540->_167++;
                    }
                    lbl_8063D540->_0dc = 0xF9;
                }
                break;
            case 0xFD:
                if (lbl_8063D540->_164) {
                    if (fn_80253DD0(lbl_8063D540->_084[LAYOUT_BACK]) == 3) {
                        playLayout(23, 1);
                        playLayout(26, 5);
                        playLayout(24, 5);
                        playLayout(31, 1);
                        lbl_8063D540->_0dc = 0x103;
                    }
                } else if (fn_80253DD0(lbl_8063D540->_084[24]) == 3) {
                    if (lbl_8063CE34._70.fn_80398FE8(lbl_8063D540->_168[lbl_8063D540->_167]) == 0x82) {
                        lbl_8063D540->_0dc = 0x100;
                    } else {
                        lbl_8063D540->_0dc = 0x104;
                    }
                }
                break;
            case 0x104: {
                Unk8011C974 *state = fn_8011C974();
                for (u16 i = 2; i < 6; i++) {
                    memset(&state->_044c[0]._1fc[i]._00, 0, sizeof(state->_044c[0]._1fc[i]._00));
                    memset(&state->_1224[0]._1fc[i]._00, 0, sizeof(state->_1224[0]._1fc[i]._00));
                }
                lbl_8063D540->_0dc = 0x105;
                fn_8011DBF0(1, 4, 0x14, 0x3F2, 4, 1);
                fn_8011DDA8(0);
                fn_8000D810(fn_8000C7E8(), 0);
                fn_80162940(0x260, 0, TRUE);
                break;
            }
            case 0x105:
                fn_8005018C(2, 2.f);
                fn_80056458(TRUE);
                fn_8000B170(SOUND_FADE, 0, 1.f);
                lbl_8063D540->_0dc = 0x106;
                break;
            case 0x106:
                if (fn_800502BC()) {
                    fn_80057FB4(1);
                    Unk8011C974 *state = fn_8011C974();
                    fn_800578BC();
                    lbl_8063F640->fn_802267A8(state->_0010);
                }
                break;
            case 0x103:
                if (fn_80253DD0(lbl_8063D540->_084[24]) == 3) {
                    showLayout(23, FALSE);
                    showLayout(26, FALSE);
                    showLayout(24, FALSE);
                    showLayout(31, FALSE);
                    lbl_8063D540->_0dc = 0xF1;
                }
                break;
            case 0x100:
                showLayout(25, TRUE);
                playLayout(25, 2);
                lbl_8063D540->_0dc = 0x101;
                break;
            case 0x101:
                if (fn_80253DD0(lbl_8063D540->_084[25]) == 3 && fn_80059A6C(0x80, 0, 0, 1)) {
                    playLayout(25, 1);
                    lbl_8063D540->_0dc = 0x102;
                }
                break;
            case 0x102:
                if (fn_80253DD0(lbl_8063D540->_084[25]) == 3) {
                    showLayout(25, FALSE);
                    lbl_8063D540->_0dc = 0xFB;
                }
                break;
            // TODO States from 0x107: details of a line again, when the menu opens on them
            case 0x107: {
                fn_800563EC(0xC, FALSE);
                Unk8011C974 *state = fn_8011C974();
                Unk8015F690 *battle = fn_8015F690();
                fn_8000D810(fn_8000C7E8(), battle->_45);
                if (!state->_001c[0] || state->_001c[0] == 3) {
                    if (fn_80162A90(lbl_8063CE34._70.fn_80398F80(lbl_8063D540->_168[lbl_8063D540->_167])) == 1) {
                        fn_80162940(lbl_8063CE34._70.fn_80398F80(lbl_8063D540->_168[lbl_8063D540->_167]), 2, TRUE);
                    }
                }
                lbl_8063D540->_220_13 = 1;
                lbl_8063D540->_220_15 = 0;
                fn_800579FC(1);
                lbl_8063D540->_120 = 0xFF;
                lbl_8063D540->_1ea = 0;
                lbl_8063D540->_126 = 0;
                lbl_8063D540->_1eb = 0;
                for (u32 i = 0; i < 16; i++) {
                    lbl_8063D540->_1ca[i] = 0;
                }
                for (u32 i = 0; i < 4; i++) {
                    if (state->_001c[0] == 0) {
                        lbl_8063D540->_1ca[i] = lbl_8063CE34._70.fn_80399208(lbl_8063D540->_168[lbl_8063D540->_167], i);
                    } else {
                        lbl_8063D540->_1ca[i] = lbl_8063CE34._70.fn_80399260(lbl_8063D540->_168[lbl_8063D540->_167], i);
                    }
                    if (lbl_8063D540->_1ca[i] == 0) {
                        break;
                    }
                    lbl_8063D540->_1eb++;
                }
                showLayout(23, TRUE);
                playLayout(23, 2);
                showLayout(24, TRUE);
                playLayout(24, 6);
                showLayout(LAYOUT_BACK, TRUE);
                playLayout(LAYOUT_BACK, 4);
                lbl_8063D540->_0dc = 0x108;
                break;
            }
            case 0x108:
                if (fn_80253DD0(lbl_8063D540->_084[24]) == 3) {
                    lbl_8063D540->_0dc = 0x109;
                    fn_800598F8(0, 0);
                    fn_800599C8(1, 0, 0, ENTRY_BACK, 2, 0);
                    fn_800599C8(2, 1, 0, ENTRY_BACK, ENTRY_BACK, 0);
                    fn_800599C8(ENTRY_BACK, 2, 2, 0, 0, 0);
                    lbl_8063D540->_120 = ENTRY_BACK;
                }
                break;
            case 0x109: {
                u32 result = fn_80059A6C(0x2F, (u8)lbl_8063D540->_120, 0, 1);
                if (result) {
                    lbl_8063D540->_120 = (u16)result;
                    if (result & RESULT_PRESSED) {
                        int sound = BUTTON_SOUND_NONE;
                        switch (lbl_8063D540->_120) {
                            case 1:
                                if (lbl_8063D540->_1ea) {
                                    playLayout(24, 8);
                                    playLayout(LAYOUT_BACK, 2);
                                    lbl_8063D540->_0dc = 0x10A;
                                    lbl_8063D540->_126 = lbl_8063D540->_1ea - 1;
                                    lbl_8063D540->_12a = 8;
                                    fn_8000B170(SOUND_SCROLL, 0, 1.f);
                                } else {
                                    fn_8000B170(SOUND_REFUSED, 0, 1.f);
                                }
                                break;
                            case 2:
                                if (lbl_8063D540->_1ea + 1 != lbl_8063D540->_1eb) {
                                    playLayout(24, 7);
                                    playLayout(LAYOUT_BACK, 2);
                                    lbl_8063D540->_0dc = 0x10A;
                                    fn_8000B170(SOUND_SCROLL, 0, 1.f);
                                } else {
                                    fn_8000B170(SOUND_REFUSED, 0, 1.f);
                                }
                                break;
                            case ENTRY_BACK:
                            case RESULT_CANCELLED:
                                playLayout(24, 4);
                                playLayout(LAYOUT_BACK, 1);
                                lbl_8063D540->_0dc = 0x10B;
                                sound = BUTTON_SOUND_BACK;
                                break;
                        }
                        if (sound) {
                            fn_8005A4CC(sound);
                        }
                    } else {
                        switch (result) {
                            case 1:
                                playLayout(24, 0);
                                playLayout(LAYOUT_BACK, 2);
                                break;
                            case 2:
                                playLayout(24, 1);
                                playLayout(LAYOUT_BACK, 2);
                                break;
                            case ENTRY_BACK:
                                playLayout(24, 4);
                                playLayout(LAYOUT_BACK, 0);
                                break;
                        }
                    }
                }
                break;
            }
            case 0x10A:
                if (fn_80253DD0(lbl_8063D540->_084[24]) == 3) {
                    if (lbl_8063D540->_120 == 1) {
                        playLayout(24, 0);
                    } else {
                        playLayout(24, 1);
                        lbl_8063D540->_126 = lbl_8063D540->_1ea + 1;
                        lbl_8063D540->_12a = 1;
                    }
                    lbl_8063D540->_0dc = 0x109;
                }
                break;
            case 0x10B:
                if (fn_80253DD0(lbl_8063D540->_084[LAYOUT_BACK]) == 3) {
                    playLayout(23, 1);
                    playLayout(24, 5);
                    playLayout(31, 1);
                    lbl_8063D540->_0dc = 0x10C;
                }
                break;
            case 0x10C:
                if (fn_80253DD0(lbl_8063D540->_084[24]) == 3) {
                    showLayout(23, FALSE);
                    showLayout(24, FALSE);
                    showLayout(31, FALSE);
                    lbl_8063D540->_0dc = 0xF1;
                }
                break;
            // TODO States from 0x10D: first introduction: messages, then a question
            case 0x10D:
                if (!lbl_8063D540->fn_80115E3C()) {
                    lbl_8063D540->fn_80115ECC(0);
                    lbl_8063D540->_114 = 2;
                    lbl_8063D540->_20c = 0;
                    lbl_8063D540->_220_10 = 1;
                    showMessage(lbl_8041AB10[lbl_8063D540->_20c], MESSAGE_Y);
                    lbl_8063D540->_0dc = 0x10E;
                }
                break;
            case 0x10E:
                if (!fn_802502E4(lbl_8041AB10[lbl_8063D540->_20c])) {
                    lbl_8063D540->_20c++;
                    if (lbl_8063D540->_20c == 2) {
                        lbl_8063D540->_0dc = 0x10F;
                    } else {
                        showMessage(lbl_8041AB10[lbl_8063D540->_20c], MESSAGE_Y);
                    }
                } else if (lbl_8063D540->_20c == 1 && fn_80059A6C(0x80000000, 0, 0, 1) && lbl_8063D540->_220_10) {
                    lbl_8063D540->_114 = 4;
                    lbl_8063D540->_220_10 = 0;
                }
                break;
            case 0x10F:
                if (lbl_8063D540->_114 == 0xFFFFFFFF) {
                    lbl_8063D540->_114 = 1;
                    lbl_8063D540->fn_80115ECC(3);
                    lbl_8063D540->_0dc = 0x110;
                }
                break;
            case 0x110:
                if (!lbl_8063D540->fn_80115E3C()) {
                    showMessage(lbl_8041AB10[lbl_8063D540->_20c], MESSAGE_Y);
                    lbl_8063D540->_0dc = 0x111;
                    lbl_8063D540->_114 = 2;
                }
                break;
            case 0x111:
                if (!fn_802502E4(lbl_8041AB10[lbl_8063D540->_20c])) {
                    lbl_8063D540->_20e = lbl_8041AB10[lbl_8063D540->_20c];
                    lbl_8063D540->_20c++;
                    lbl_8063D540->_0dc = 0x112;
                    lbl_8063D540->_114 = 3;
                    lbl_8063D540->_210 = fn_8015F7A0();
                }
                break;
            case 0x112:
                if (fn_8015F7A0() - lbl_8063D540->_210 >= 1.0) {
                    showLayout(LAYOUT_ANSWERS, TRUE);
                    playLayout(LAYOUT_ANSWERS, 0xA);
                    lbl_8063D540->_0dc = 0x113;
                }
                break;
            case 0x113:
                if (fn_80253DD0(lbl_8063D540->_084[LAYOUT_ANSWERS]) == 3) {
                    fn_800598F8(0, 0);
                    fn_800599C8(1, 0, 0, 2, 0, 0);
                    fn_800599C8(2, 0, 1, 0, 0, 0);
                    lbl_8063D540->_0dc = 0x114;
                }
                break;
            case 0x114: {
                u32 result = fn_80059A6C(0, 1, 0, 1);
                if (result) {
                    if (result & RESULT_PRESSED) {
                        lbl_8063D540->_120 = (u16)result;
                        switch (lbl_8063D540->_120) {
                            case 1:
                                playLayout(LAYOUT_ANSWERS, 4);
                                lbl_8063D540->_0dc = 0x115;
                                break;
                            case 2:
                                playLayout(LAYOUT_ANSWERS, 5);
                                lbl_8063D540->_0dc = 0x115;
                                break;
                        }
                    } else {
                        switch (result) {
                            case 1: playLayout(LAYOUT_ANSWERS, 0); break;
                            case 2: playLayout(LAYOUT_ANSWERS, 1); break;
                        }
                    }
                }
                break;
            }
            case 0x115:
                if (fn_80253DD0(lbl_8063D540->_084[LAYOUT_ANSWERS]) == 3) {
                    playLayout(LAYOUT_ANSWERS, 9);
                    lbl_8063D540->_0dc = 0x116;
                }
                break;
            case 0x116:
                if (fn_80253DD0(lbl_8063D540->_084[LAYOUT_ANSWERS]) == 3) {
                    showLayout(LAYOUT_ANSWERS, FALSE);
                    lbl_8063D540->_0dc = 0x117;
                    lbl_8063D540->_20e = 0;
                    if (lbl_8063D540->_120 == 1) {
                        showMessage(lbl_8041AB10[lbl_8063D540->_20c], MESSAGE_Y);
                        lbl_8063D540->_114 = 2;
                    } else {
                        lbl_8063D540->_20c++;
                        showMessage(lbl_8041AB10[lbl_8063D540->_20c], MESSAGE_Y);
                        lbl_8063D540->_114 = 2;
                    }
                }
                break;
            case 0x117:
                if (!fn_802502E4(lbl_8041AB10[lbl_8063D540->_20c])) {
                    lbl_8063D540->_20c++;
                    if (lbl_8063D540->_20c == 5) {
                        lbl_8063D540->_0dc = 0x118;
                        lbl_8063D540->_114 = 1;
                        fn_80056274();
                    } else {
                        showMessage(lbl_8041AB10[lbl_8063D540->_20c], MESSAGE_Y);
                    }
                }
                break;
            case 0x118:
                if (fn_800562F8()) {
                    lbl_8063D540->fn_80114A70(false);
                    fn_80162940(VARIABLE_SCREEN, 0xB, TRUE);
                    fn_80162940(0x18, 2, TRUE);
                    lbl_8063D540->_0dc = 0;
                    fn_800E6228(0, 0, 0, 1);
                    fn_800562BC();
                }
                break;
            // TODO States from 0x119: first introduction, continued: a second question, then a pointer (layout 29) on
            // each entry of the main menu
            case 0x119:
                lbl_8063D540->_220_12 = 1;
                lbl_8063D540->_220_11 = 1;
                fn_80118070(lbl_8063D540, FALSE);
                lbl_8063D540->_12c = 0;
                lbl_8063D540->fn_8011563C(1);
                if (lbl_8063D540->_120 == 2) {
                    lbl_8063D540->fn_80115ECC(4);
                } else {
                    lbl_8063D540->fn_80115ECC(0);
                }
                lbl_8063D540->fn_80114A70(true);
                lbl_8063D540->_114 = 1;
                lbl_8063D540->_0dc = 0x11A;
                fn_80162940(VARIABLE_SCREEN, 2, TRUE);
                fn_80056230();
                break;
            case 0x11A:
                if (fn_800562F8()) {
                    if (lbl_8063D540->_120 == 2) {
                        lbl_8063D540->_0dc = 0x12E;
                        lbl_8063D540->_220_11 = 0;
                        showLayout(1, TRUE);
                        playLayout(1, 0x10);
                    } else {
                        showMessage(lbl_8041AB10[lbl_8063D540->_20c], MESSAGE_Y);
                        lbl_8063D540->_114 = 2;
                        lbl_8063D540->_0dc = 0x11B;
                    }
                }
                break;
            case 0x11B:
                if (!fn_802502E4(lbl_8041AB10[lbl_8063D540->_20c])) {
                    lbl_8063D540->_20c++;
                    lbl_8063D540->_0dc = 0x11C;
                    lbl_8063D540->_114 = 1;
                    lbl_8063D540->fn_80115ECC(3);
                }
                break;
            case 0x11C:
                if (!lbl_8063D540->fn_80115E3C()) {
                    showMessage(lbl_8041AB10[lbl_8063D540->_20c], MESSAGE_Y);
                    lbl_8063D540->_114 = 2;
                    lbl_8063D540->_0dc = 0x11D;
                }
                break;
            case 0x11D:
                if (!fn_802502E4(lbl_8041AB10[lbl_8063D540->_20c])) {
                    lbl_8063D540->_20e = lbl_8041AB10[lbl_8063D540->_20c];
                    lbl_8063D540->_20c++;
                    lbl_8063D540->_0dc = 0x11E;
                    lbl_8063D540->_114 = 3;
                    lbl_8063D540->_210 = fn_8015F7A0();
                }
                break;
            case 0x11E:
                if (fn_8015F7A0() - lbl_8063D540->_210 >= 1.0) {
                    showLayout(LAYOUT_ANSWERS, TRUE);
                    playLayout(LAYOUT_ANSWERS, 0xA);
                    lbl_8063D540->_0dc = 0x11F;
                }
                break;
            case 0x11F:
                if (fn_80253DD0(lbl_8063D540->_084[LAYOUT_ANSWERS]) == 3) {
                    fn_800598F8(0, 0);
                    fn_800599C8(1, 2, 2, 2, 2, 0);
                    fn_800599C8(2, 1, 1, 1, 1, 0);
                    lbl_8063D540->_0dc = 0x120;
                }
                break;
            case 0x120: {
                u32 result = fn_80059A6C(0, 1, 0, 1);
                if (result) {
                    if (result & RESULT_PRESSED) {
                        lbl_8063D540->_120 = (u16)result;
                        switch (lbl_8063D540->_120) {
                            case 1:
                                playLayout(LAYOUT_ANSWERS, 4);
                                lbl_8063D540->_0dc = 0x121;
                                break;
                            case 2:
                                playLayout(LAYOUT_ANSWERS, 5);
                                lbl_8063D540->_0dc = 0x121;
                                break;
                        }
                    } else {
                        switch (result) {
                            case 1: playLayout(LAYOUT_ANSWERS, 0); break;
                            case 2: playLayout(LAYOUT_ANSWERS, 1); break;
                        }
                    }
                }
                break;
            }
            case 0x121:
                if (fn_80253DD0(lbl_8063D540->_084[LAYOUT_ANSWERS]) == 3) {
                    playLayout(LAYOUT_ANSWERS, 9);
                    lbl_8063D540->_0dc = 0x122;
                }
                break;
            case 0x122:
                if (fn_80253DD0(lbl_8063D540->_084[LAYOUT_ANSWERS]) == 3) {
                    showLayout(LAYOUT_ANSWERS, FALSE);
                    lbl_8063D540->_20e = 0;
                    if (lbl_8063D540->_120 == 1) {
                        showMessage(lbl_8041AB10[lbl_8063D540->_20c], MESSAGE_Y);
                        lbl_8063D540->_114 = 2;
                        lbl_8063D540->_0dc = 0x123;
                    } else {
                        lbl_8063D540->_20c = lbl_8063D540->_20c + 5;
                        showMessage(lbl_8041AB10[lbl_8063D540->_20c], MESSAGE_Y);
                        lbl_8063D540->_114 = 2;
                        lbl_8063D540->_0dc = 0x123;
                    }
                }
                break;
            case 0x123:
                if (!fn_802502E4(lbl_8041AB10[lbl_8063D540->_20c])) {
                    lbl_8063D540->_20c++;
                    if (lbl_8063D540->_20c == 9 || lbl_8063D540->_20c == 0xD) {
                        lbl_8063D540->_0dc = 0x124;
                        fn_80118070(lbl_8063D540, FALSE);
                        lbl_8063D540->_12c = 0;
                        lbl_8063D540->_114 = 1;
                        lbl_8063D540->_220_11 = 0;
                        showLayout(1, TRUE);
                        playLayout(1, 0x10);
                        lbl_8063D540->_11c = 0;
                    } else {
                        showMessage(lbl_8041AB10[lbl_8063D540->_20c], MESSAGE_Y);
                    }
                }
                break;
            case 0x124:
                if (fn_80253DD0(lbl_8063D540->_084[1]) == 3) {
                    showMessage(lbl_8041AB10[lbl_8063D540->_20c], MESSAGE_Y_LOW);
                    lbl_8063D540->_114 = 2;
                    lbl_8063D540->_0dc = 0x125;
                }
                break;
            case 0x125:
                if (!fn_802502E4(lbl_8041AB10[lbl_8063D540->_20c])) {
                    lbl_8063D540->_20c++;
                    showMessage(lbl_8041AB10[lbl_8063D540->_20c], MESSAGE_Y_LOW);
                    lbl_8063D540->_0dc = 0x126;
                    lbl_8063D540->_114 = 3;
                    lbl_8063D540->_210 = fn_8015F7A0();
                }
                break;
            case 0x126:
                if (fn_8015F7A0() - lbl_8063D540->_210 >= 1.0) {
                    showLayout(LAYOUT_POINTERS, TRUE);
                    playLayout(LAYOUT_POINTERS, 0xE);
                    lbl_8063D540->_11c = 0x2AF2;
                    lbl_8063D540->_0dc = 0x127;
                }
                break;
            case 0x127:
                if (lbl_8063D540->_114 == 0xFFFFFFFF) {
                    lbl_8063D540->_114 = 2;
                    lbl_8063D540->_0dc = 0x128;
                }
                break;
            case 0x128:
                if (!fn_802502E4(lbl_8041AB10[lbl_8063D540->_20c])) {
                    lbl_8063D540->_20c++;
                    if (lbl_8063D540->_20c == 0xC || lbl_8063D540->_20c == 0xF) {
                        lbl_8063D540->_20c = 0xF;
                        playLayout(1, 0xE);
                        lbl_8063D540->_11c = 0;
                        showMessage(lbl_8041AB10[lbl_8063D540->_20c], MESSAGE_Y_LOW);
                        lbl_8063D540->_114 = 2;
                        lbl_8063D540->_0dc = 0x12A;
                    } else {
                        showMessage(lbl_8041AB10[lbl_8063D540->_20c], MESSAGE_Y_LOW);
                    }
                }
                break;
            case 0x129:
                showMessage(lbl_8041AB10[lbl_8063D540->_20c], MESSAGE_Y_LOW);
                lbl_8063D540->_114 = 2;
                lbl_8063D540->_0dc = 0x12A;
                break;
            case 0x12A:
                if (!fn_802502E4(lbl_8041AB10[lbl_8063D540->_20c])) {
                    lbl_8063D540->_20c++;
                    lbl_8063D540->_0dc = 0x12B;
                    lbl_8063D540->_114 = 3;
                    lbl_8063D540->_210 = fn_8015F7A0();
                }
                break;
            case 0x12B:
                if (fn_8015F7A0() - lbl_8063D540->_210 >= 1.0) {
                    switch (lbl_8063D540->_20c) {
                        case 0x10:
                            showLayout(LAYOUT_POINTERS, TRUE);
                            playLayout(LAYOUT_POINTERS, 1);
                            lbl_8063D540->_11c = 0x2AF3;
                            break;
                        case 0x11:
                            showLayout(LAYOUT_POINTERS, TRUE);
                            playLayout(LAYOUT_POINTERS, 3);
                            lbl_8063D540->_11c = 0x2AF4;
                            break;
                        case 0x12:
                            showLayout(LAYOUT_POINTERS, TRUE);
                            playLayout(LAYOUT_POINTERS, 5);
                            lbl_8063D540->_11c = 0x2AF5;
                            break;
                        case 0x13:
                            showLayout(LAYOUT_POINTERS, TRUE);
                            playLayout(LAYOUT_POINTERS, 7);
                            lbl_8063D540->_11c = 0x2AF6;
                            break;
                        case 0x14:
                            showLayout(LAYOUT_POINTERS, TRUE);
                            playLayout(LAYOUT_POINTERS, 9);
                            lbl_8063D540->_11c = 0x2AF7;
                            break;
                        case 0x15:
                            showLayout(LAYOUT_POINTERS, TRUE);
                            playLayout(LAYOUT_POINTERS, 0xB);
                            lbl_8063D540->_11c = 0x2AF8;
                            break;
                    }
                    lbl_8063D540->_0dc = 0x12C;
                }
                break;
            case 0x12C:
                if (lbl_8063D540->_114 == 0xFFFFFFFF) {
                    lbl_8063D540->_114 = 2;
                    showMessage(lbl_8041AB10[lbl_8063D540->_20c], MESSAGE_Y_LOW);
                    lbl_8063D540->_0dc = 0x12D;
                }
                break;
            case 0x12D:
                if (!fn_802502E4(lbl_8041AB10[lbl_8063D540->_20c])) {
                    playLayout(1, 0xE);
                    lbl_8063D540->_11c = 0;
                    lbl_8063D540->_20c++;
                    if (lbl_8063D540->_20c == 0x16) {
                        lbl_8063D540->_0dc = 0x12E;
                        showLayout(LAYOUT_POINTERS, TRUE);
                        playLayout(LAYOUT_POINTERS, 0xD);
                    } else {
                        lbl_8063D540->_0dc = 0x12B;
                        lbl_8063D540->_114 = 3;
                        lbl_8063D540->_210 = fn_8015F7A0();
                    }
                }
                break;
            case 0x12E:
                lbl_8063D540->_20c = 0x16;
                lbl_8063D540->_114 = 2;
                showMessage(lbl_8041AB10[lbl_8063D540->_20c], MESSAGE_Y_LOW);
                lbl_8063D540->_0dc = 0x12F;
                break;
            case 0x12F:
                if (!fn_802502E4(lbl_8041AB10[lbl_8063D540->_20c])) {
                    lbl_8063D540->_0dc = 0x130;
                    lbl_8063D540->_114 = 4;
                }
                break;
            case 0x130:
                if (lbl_8063D540->_114 == 0xFFFFFFFF) {
                    lbl_8063D540->_114 = 1;
                    lbl_8063D540->_0dc = 0x2B;
                }
                break;
            // TODO States from 0x131: greeting of a player who comes back
            case 0x131:
                if (lbl_8063D540->_0d8->_585ec._0000_31) {
                    lbl_8063D540->_114 = 4;
                    lbl_8063D540->_0d8->_585ec._0000_31 = 0;
                    lbl_8063D540->_0dc = 0x13A;
                } else {
                    lbl_8063D540->_114 = 2;
                    lbl_8063D540->_0dc = 0x132;
                    showMessage(0x45F3, MESSAGE_Y);
                }
                break;
            case 0x132:
                if (!fn_802502E4(0x45F3)) {
                    lbl_8063D540->_114 = 4;
                    lbl_8063D540->_0dc = 0x133;
                }
                break;
            case 0x133:
                if (lbl_8063D540->_114 == 0xFFFFFFFF) {
                    lbl_8063D540->fn_80115ECC(3);
                    lbl_8063D540->_114 = 1;
                    lbl_8063D540->_0dc = 0x134;
                }
                break;
            case 0x134:
                if (!lbl_8063D540->fn_80115E3C()) {
                    showLayout(1, TRUE);
                    playLayout(1, 0x10);
                    lbl_8063D540->_0dc = 0x135;
                }
                break;
            case 0x135:
                if (fn_80253DD0(lbl_8063D540->_084[1]) == 3) {
                    lbl_8063D540->_0dc = 0x2B;
                }
                break;
            // TODO States from 0x13A: the save has a battle in progress (_585ec._0000_31): it is resumed, or deleted,
            // and the game is saved
            case 0x13A:
                if (lbl_8063D540->_114 == 0xFFFFFFFF) {
                    showMessage(0x462C, MESSAGE_Y);
                    lbl_8063D540->_114 = 2;
                    lbl_8063D540->_0dc = 0x13B;
                }
                break;
            case 0x13B:
                if (!fn_802502E4(0x462C)) {
                    lbl_8063D540->_114 = 1;
                    lbl_8063D540->fn_80115ECC(3);
                    lbl_8063D540->_0dc = 0x13C;
                }
                break;
            case 0x13C:
                if (!lbl_8063D540->fn_80115E3C()) {
                    lbl_8063D540->_0dc = 0x13D;
                    lbl_8063D540->_20e = 0;
                    lbl_8063D540->_220_6_5 = 1;
                }
                break;
            case 0x13D:
                lbl_8063D540->_220_11 = 0;
                fn_80116518();
                showMessage(0x462D, MESSAGE_Y_LOW);
                lbl_8063D540->_114 = 2;
                lbl_8063D540->_0dc = 0x13E;
                break;
            case 0x13E:
                if (!fn_802502E4(0x462D)) {
                    lbl_8063D540->_20e = 0x462D;
                    lbl_8063D540->_0dc = 0x13F;
                    lbl_8063D540->_114 = 3;
                    lbl_8063D540->_210 = fn_8015F7A0();
                }
                break;
            case 0x13F:
                if (fn_8015F7A0() - lbl_8063D540->_210 >= 1.0) {
                    showLayout(LAYOUT_ANSWERS, TRUE);
                    playLayout(LAYOUT_ANSWERS, 0xA);
                    lbl_8063D540->_0dc = 0x140;
                }
                break;
            case 0x140:
                if (fn_80253DD0(lbl_8063D540->_084[LAYOUT_ANSWERS]) == 3) {
                    fn_800598F8(0, 0);
                    fn_800599C8(1, 0, 0, 2, 0, 0);
                    fn_800599C8(2, 0, 1, 0, 0, 0);
                    lbl_8063D540->_0dc = 0x141;
                }
                break;
            case 0x141: {
                u32 result = fn_80059A6C(0, lbl_8063D540->_220_6_5, 0, 1);
                if (result) {
                    if (result & RESULT_PRESSED) {
                        lbl_8063D540->_120 = (u16)result;
                        switch (lbl_8063D540->_120) {
                            case 1:
                                playLayout(LAYOUT_ANSWERS, 4);
                                lbl_8063D540->_0dc = 0x142;
                                lbl_8063D540->_114 = 1;
                                break;
                            case 2:
                                playLayout(LAYOUT_ANSWERS, 5);
                                lbl_8063D540->_0dc = 0x152;
                                lbl_8063D540->_114 = 1;
                                break;
                        }
                    } else {
                        switch (result) {
                            case 1: playLayout(LAYOUT_ANSWERS, 0); break;
                            case 2: playLayout(LAYOUT_ANSWERS, 1); break;
                        }
                    }
                }
                break;
            }
            case 0x142:
                if (fn_80253DD0(lbl_8063D540->_084[LAYOUT_ANSWERS]) == 3) {
                    playLayout(LAYOUT_ANSWERS, 9);
                    lbl_8063D540->_0dc = 0x143;
                }
                break;
            case 0x143:
                if (fn_80253DD0(lbl_8063D540->_084[LAYOUT_ANSWERS]) == 3) {
                    showLayout(LAYOUT_ANSWERS, FALSE);
                    showMessage(0x5267, MESSAGE_Y_LOW);
                    lbl_8063D540->_0dc = 0x144;
                    lbl_8063D540->_20e = 0;
                }
                break;
            case 0x144:
                if (!fn_802502E4(0x5267)) {
                    lbl_8063D540->_20e = 0x5267;
                    lbl_8063D540->_0dc = 0x145;
                    lbl_8063D540->_114 = 3;
                    lbl_8063D540->_210 = fn_8015F7A0();
                }
                break;
            case 0x145:
                if (fn_8015F7A0() - lbl_8063D540->_210 >= 1.0) {
                    showLayout(LAYOUT_ANSWERS, TRUE);
                    playLayout(LAYOUT_ANSWERS, 0xA);
                    lbl_8063D540->_0dc = 0x146;
                }
                break;
            case 0x146:
                if (fn_80253DD0(lbl_8063D540->_084[LAYOUT_ANSWERS]) == 3) {
                    fn_800598F8(0, 0);
                    fn_800599C8(1, 0, 0, 2, 0, 0);
                    fn_800599C8(2, 0, 1, 0, 0, 0);
                    lbl_8063D540->_0dc = 0x147;
                    lbl_8063D540->_220_4 = 0;
                }
                break;
            case 0x147: {
                u32 result = fn_80059A6C(0, 1, 0, 1);
                if (result) {
                    if (result & RESULT_PRESSED) {
                        lbl_8063D540->_120 = (u16)result;
                        switch (lbl_8063D540->_120) {
                            case 1:
                                playLayout(LAYOUT_ANSWERS, 4);
                                lbl_8063D540->_0dc = 0x14A;
                                fn_800097F0();
                                break;
                            case 2:
                                playLayout(LAYOUT_ANSWERS, 5);
                                lbl_8063D540->_0dc = 0x148;
                                lbl_8063D540->_114 = 1;
                                break;
                        }
                    } else {
                        switch (result) {
                            case 1: playLayout(LAYOUT_ANSWERS, 0); break;
                            case 2: playLayout(LAYOUT_ANSWERS, 1); break;
                        }
                    }
                }
                break;
            }
            case 0x148:
                if (fn_80253DD0(lbl_8063D540->_084[LAYOUT_ANSWERS]) == 3) {
                    playLayout(LAYOUT_ANSWERS, 9);
                    lbl_8063D540->_0dc = 0x149;
                }
                break;
            case 0x149:
                if (fn_80253DD0(lbl_8063D540->_084[LAYOUT_ANSWERS]) == 3) {
                    showLayout(LAYOUT_ANSWERS, FALSE);
                    lbl_8063D540->_20e = 0;
                    lbl_8063D540->_220_6_5 = 1;
                    lbl_8063D540->_0dc = 0x13D;
                }
                break;
            case 0x14A:
                if (fn_80253DD0(lbl_8063D540->_084[LAYOUT_ANSWERS]) == 3) {
                    playLayout(LAYOUT_ANSWERS, 9);
                    lbl_8063D540->_0dc = 0x14B;
                }
                break;
            case 0x14B:
                if (fn_80253DD0(lbl_8063D540->_084[LAYOUT_ANSWERS]) == 3) {
                    showLayout(LAYOUT_ANSWERS, FALSE);
                    lbl_8063D540->_20e = 0;
                    lbl_8063D540->_0dc = 0x14C;
                    fn_80162940(VARIABLE_VISIT, 3, TRUE);
                    fn_800097F0();
                    lbl_8063D540->_258 = fn_80162A90(0x27F);
                    lbl_8063D540->_25c = fn_80162A90(0x280);
                    fn_80162940(0x27F, 0, TRUE);
                    if (fn_80162A90(0x280)) {
                        Unk8011C974 *state = fn_8011C974();
                        for (u8 rank = RECORD_GROUP_1; rank < RECORD_GROUP_2; rank++) {
                            if (state->_3bac[0]._544_7_1 == fn_800E5224(0, rank)) {
                                fn_800E5460(4, 0, rank);
                                break;
                            }
                        }
                        fn_80162940(0x280, 0, TRUE);
                    }
                    fn_8015E634(8, 1);
                    lbl_8063D540->_220_4 = 0;
                }
                break;
            case 0x14C:
                lbl_8063D540->_220_4 = 1;
                if (fn_8015E784()) {
                    lbl_8063D540->_0dc = 0x14D;
                    lbl_8063D540->_1ec = SAVE_NOTICE_FRAMES;
                    fn_800097D8();
                    fn_80162940(VARIABLE_VISIT, 2, TRUE);
                    fn_80162940(0x27F, lbl_8063D540->_258, TRUE);
                    fn_80162940(0x280, lbl_8063D540->_25c, TRUE);
                    if (fn_80162A90(0x280)) {
                        Unk8011C974 *state = fn_8011C974();
                        for (u8 rank = RECORD_GROUP_1; rank < RECORD_GROUP_2; rank++) {
                            if (state->_3bac[0]._544_7_1 == fn_800E5224(0, rank)) {
                                fn_800E5460(4, 1, rank);
                                break;
                            }
                        }
                    }
                }
                break;
            case 0x14D:
                if (!GSrender::sInstance->getHomeMenuActive() && !GSrender::sInstance->_unkCondition1()) {
                    lbl_8063D540->_1ec--;
                    if (fn_80059A6C(0x80, 1, 0, 1) == RESULT_PRESSED) {
                        lbl_8063D540->_1ec = 0;
                    }
                    if (!lbl_8063D540->_1ec) {
                        lbl_8063D540->_0dc = 0x14E;
                        lbl_8063D540->_220_4 = 0;
                    }
                }
                break;
            case 0x14E:
                lbl_8063D540->_114 = 2;
                lbl_8063D540->_0dc = 0x14F;
                showMessage(0x4633, MESSAGE_Y_LOW);
                break;
            case 0x14F:
                if (!fn_802502E4(0x4633)) {
                    lbl_8063D540->_114 = 4;
                    lbl_8063D540->_0dc = 0x150;
                    lbl_8063D540->_210 = fn_8015F7A0();
                }
                break;
            case 0x150:
                if (fn_8015F7A0() - lbl_8063D540->_210 >= 1.25) {
                    fn_80162940(VARIABLE_VISIT, 3, TRUE);
                    switch (lbl_8063D540->_0d8->_585ec._0000_30_28) {
                        case 7:
                            fn_80133344();
                            fn_80162940(VARIABLE_SCREEN, 5, TRUE);
                            fn_801332E8(0);
                            fn_8005018C(2, 2.f);
                            fn_80056458(TRUE);
                            fn_8000B170(SOUND_FADE, 0, 1.f);
                            lbl_8063D540->_0dc = 0x44;
                            lbl_8063D540->_0e1 = 1;
                            break;
                        default:
                            fn_80133344();
                            fn_80162940(VARIABLE_SCREEN, 5, TRUE);
                            fn_80056458(TRUE);
                            fn_80056274();
                            fn_80162940(0x37, 3, TRUE);
                            fn_801332E8(0);
                            lbl_8063D540->_0dc = 0x151;
                            lbl_8063D540->_0e1 = 1;
                            break;
                    }
                }
                break;
            case 0x151:
                if (fn_800562F8()) {
                    lbl_8063D540->_0dc = 0;
                    fn_80162940(0x261, 1, TRUE);
                    lbl_8063F640->fn_802267A8(0x898);
                }
                break;
            case 0x152:
                if (fn_80253DD0(lbl_8063D540->_084[LAYOUT_ANSWERS]) == 3) {
                    playLayout(LAYOUT_ANSWERS, 9);
                    lbl_8063D540->_0dc = 0x153;
                }
                break;
            case 0x153:
                if (fn_80253DD0(lbl_8063D540->_084[LAYOUT_ANSWERS]) == 3) {
                    showLayout(LAYOUT_ANSWERS, FALSE);
                    showMessage(0x4630, MESSAGE_Y_LOW);
                    lbl_8063D540->_0dc = 0x154;
                    lbl_8063D540->_20e = 0;
                }
                break;
            case 0x154:
                if (!fn_802502E4(0x4630)) {
                    lbl_8063D540->_20e = 0x4630;
                    lbl_8063D540->_0dc = 0x155;
                    lbl_8063D540->_114 = 3;
                    lbl_8063D540->_210 = fn_8015F7A0();
                }
                break;
            case 0x155:
                if (fn_8015F7A0() - lbl_8063D540->_210 >= 1.0) {
                    showLayout(LAYOUT_ANSWERS, TRUE);
                    playLayout(LAYOUT_ANSWERS, 0xA);
                    lbl_8063D540->_0dc = 0x156;
                }
                break;
            case 0x156:
                if (fn_80253DD0(lbl_8063D540->_084[LAYOUT_ANSWERS]) == 3) {
                    fn_800598F8(0, 0);
                    fn_800599C8(1, 0, 0, 2, 0, 0);
                    fn_800599C8(2, 0, 1, 0, 0, 0);
                    lbl_8063D540->_0dc = 0x157;
                }
                break;
            case 0x157: {
                u32 result = fn_80059A6C(0, 2, 0, 1);
                if (result) {
                    if (result & RESULT_PRESSED) {
                        lbl_8063D540->_120 = (u16)result;
                        switch (lbl_8063D540->_120) {
                            case 1:
                                playLayout(LAYOUT_ANSWERS, 4);
                                lbl_8063D540->_0dc = 0x15A;
                                fn_800097F0();
                                break;
                            case 2:
                                playLayout(LAYOUT_ANSWERS, 5);
                                lbl_8063D540->_0dc = 0x158;
                                lbl_8063D540->_114 = 1;
                                break;
                        }
                    } else {
                        switch (result) {
                            case 1: playLayout(LAYOUT_ANSWERS, 0); break;
                            case 2: playLayout(LAYOUT_ANSWERS, 1); break;
                        }
                    }
                }
                break;
            }
            case 0x158:
                if (fn_80253DD0(lbl_8063D540->_084[LAYOUT_ANSWERS]) == 3) {
                    playLayout(LAYOUT_ANSWERS, 9);
                    lbl_8063D540->_0dc = 0x159;
                }
                break;
            case 0x159:
                if (fn_80253DD0(lbl_8063D540->_084[LAYOUT_ANSWERS]) == 3) {
                    showLayout(LAYOUT_ANSWERS, FALSE);
                    lbl_8063D540->_20e = 0;
                    lbl_8063D540->_220_6_5 = 2;
                    lbl_8063D540->_0dc = 0x13D;
                }
                break;
            case 0x15A:
                if (fn_80253DD0(lbl_8063D540->_084[LAYOUT_ANSWERS]) == 3) {
                    playLayout(LAYOUT_ANSWERS, 9);
                    lbl_8063D540->_0dc = 0x15B;
                }
                break;
            case 0x15B:
                if (fn_80253DD0(lbl_8063D540->_084[LAYOUT_ANSWERS]) == 3) {
                    showLayout(LAYOUT_ANSWERS, FALSE);
                    lbl_8063D540->_20e = 0;
                    lbl_8063D540->_0dc = 0x15C;
                    fn_80162940(VARIABLE_VISIT, 3, TRUE);
                    fn_8007C3E0(0);
                    fn_800097F0();
                    fn_80162940(0x27F, 0, TRUE);
                    if (fn_80162A90(0x280)) {
                        Unk8011C974 *state = fn_8011C974();
                        for (u8 rank = RECORD_GROUP_1; rank < RECORD_GROUP_2; rank++) {
                            if (state->_3bac[0]._544_7_1 == fn_800E5224(0, rank)) {
                                fn_800E5460(4, 0, rank);
                                break;
                            }
                        }
                        fn_80162940(0x280, 0, TRUE);
                    }
                    fn_8015E634(8, 1);
                }
                break;
            case 0x15C:
                if (fn_8015E784()) {
                    lbl_8063D540->_0dc = 0x15D;
                    lbl_8063D540->_1ec = SAVE_NOTICE_FRAMES;
                    fn_800097D8();
                    fn_80162940(VARIABLE_VISIT, 2, TRUE);
                }
                break;
            case 0x15D:
                if (!GSrender::sInstance->getHomeMenuActive() && !GSrender::sInstance->_unkCondition1()) {
                    lbl_8063D540->_1ec--;
                    if (fn_80059A6C(0x80, 1, 0, 1) == RESULT_PRESSED) {
                        lbl_8063D540->_1ec = 0;
                    }
                    if (!lbl_8063D540->_1ec) {
                        lbl_8063D540->_0dc = 0x15E;
                    }
                }
                break;
            case 0x15E:
                lbl_8063D540->_114 = 2;
                lbl_8063D540->_0dc = 0x15F;
                showMessage(0x4633, MESSAGE_Y_LOW);
                break;
            case 0x15F:
                if (!fn_802502E4(0x4633)) {
                    lbl_8063D540->_114 = 4;
                    lbl_8063D540->_0dc = 0x160;
                }
                break;
            case 0x160:
                if (lbl_8063D540->_114 == 0xFFFFFFFF) {
                    showLayout(1, TRUE);
                    playLayout(1, 0x10);
                    lbl_8063D540->_118 = 0x2AFA;
                    lbl_8063D540->_11c = 0x2AF3;
                    lbl_8063D540->_0dc = 0x161;
                }
                break;
            case 0x161:
                if (fn_80253DD0(lbl_8063D540->_084[1]) == 3) {
                    lbl_8063D540->_0dc = 0x2B;
                    lbl_8063D540->_0e1 = 5;
                }
                break;
            // TODO States from 0x162: explanation of the first submenu (storage), shown once (variable 0x17E)
            case 0x162:
                showMessage(0x460D, MESSAGE_Y_LOW);
                lbl_8063D540->_114 = 2;
                lbl_8063D540->_0dc = 0x163;
                break;
            case 0x163:
                if (!fn_802502E4(0x460D)) {
                    lbl_8063D540->_114 = 3;
                    lbl_8063D540->_0dc = 0x164;
                    lbl_8063D540->_210 = fn_8015F7A0();
                }
                break;
            case 0x164:
                if (fn_8015F7A0() - lbl_8063D540->_210 >= 1.0) {
                    showLayout(LAYOUT_POINTERS, TRUE);
                    playLayout(LAYOUT_POINTERS, 0xF);
                    lbl_8063D540->_0dc = 0x165;
                }
                break;
            case 0x165:
                if (lbl_8063D540->_114 == 0xFFFFFFFF) {
                    lbl_8063D540->_114 = 2;
                    showMessage(0x460E, MESSAGE_Y_LOW);
                    lbl_8063D540->_0dc = 0x166;
                }
                break;
            case 0x166:
                if (!fn_802502E4(0x460E)) {
                    playLayout(10, 8);
                    lbl_8063D540->_114 = 3;
                    lbl_8063D540->_210 = fn_8015F7A0();
                    lbl_8063D540->_0dc = 0x167;
                }
                break;
            case 0x167:
                if (fn_8015F7A0() - lbl_8063D540->_210 >= 1.0) {
                    showLayout(LAYOUT_POINTERS, TRUE);
                    playLayout(LAYOUT_POINTERS, 0x11);
                    lbl_8063D540->_0dc = 0x168;
                }
                break;
            case 0x168:
                if (lbl_8063D540->_114 == 0xFFFFFFFF) {
                    lbl_8063D540->_114 = 2;
                    showMessage(0x460F, MESSAGE_Y_LOW);
                    lbl_8063D540->_0dc = 0x169;
                }
                break;
            case 0x169:
                if (!fn_802502E4(0x460F)) {
                    playLayout(10, 8);
                    lbl_8063D540->_114 = 4;
                    lbl_8063D540->_0dc = 0x16A;
                    showLayout(LAYOUT_POINTERS, TRUE);
                    playLayout(LAYOUT_POINTERS, 0x17);
                }
                break;
            case 0x16A:
                if (lbl_8063D540->_114 == 0xFFFFFFFF) {
                    fn_80162940(0x17E, 1, TRUE);
                    playLayout(10, 0);
                    // Bug of the original: the help message is the one of the second entry.
                    if (fn_80162A90(9)) {
                        lbl_8063D540->_118 = 0x2B04;
                    } else {
                        lbl_8063D540->_118 = 0x30B1;
                    }
                    lbl_8063D540->_220_8 = 0;
                    lbl_8063D540->_0dc = 0x32;
                }
                break;
            // TODO States from 0x16B: explanation of the second submenu (Battle Pass), shown once (variable 0x17F)
            case 0x16B:
                showMessage(0x4610, MESSAGE_Y_LOW);
                lbl_8063D540->_114 = 2;
                lbl_8063D540->_0dc = 0x16C;
                break;
            case 0x16C:
                if (!fn_802502E4(0x4610)) {
                    lbl_8063D540->_114 = 3;
                    lbl_8063D540->_0dc = 0x16D;
                    lbl_8063D540->_210 = fn_8015F7A0();
                }
                break;
            case 0x16D:
                if (fn_8015F7A0() - lbl_8063D540->_210 >= 1.0) {
                    showLayout(LAYOUT_POINTERS, TRUE);
                    playLayout(LAYOUT_POINTERS, 0xF);
                    lbl_8063D540->_0dc = 0x16E;
                }
                break;
            case 0x16E:
                if (lbl_8063D540->_114 == 0xFFFFFFFF) {
                    lbl_8063D540->_114 = 2;
                    showMessage(0x4611, MESSAGE_Y_LOW);
                    lbl_8063D540->_0dc = 0x16F;
                }
                break;
            case 0x16F:
                if (!fn_802502E4(0x4611)) {
                    playLayout(2, 8);
                    lbl_8063D540->_114 = 3;
                    lbl_8063D540->_210 = fn_8015F7A0();
                    lbl_8063D540->_0dc = 0x170;
                }
                break;
            case 0x170:
                if (fn_8015F7A0() - lbl_8063D540->_210 >= 1.0) {
                    showLayout(LAYOUT_POINTERS, TRUE);
                    playLayout(LAYOUT_POINTERS, 0x11);
                    lbl_8063D540->_0dc = 0x171;
                }
                break;
            case 0x171:
                if (lbl_8063D540->_114 == 0xFFFFFFFF) {
                    lbl_8063D540->_114 = 2;
                    showMessage(0x4612, MESSAGE_Y_LOW);
                    lbl_8063D540->_0dc = 0x172;
                }
                break;
            case 0x172:
                if (!fn_802502E4(0x4612)) {
                    playLayout(2, 8);
                    lbl_8063D540->_114 = 3;
                    lbl_8063D540->_210 = fn_8015F7A0();
                    lbl_8063D540->_0dc = 0x173;
                }
                break;
            case 0x173:
                if (fn_8015F7A0() - lbl_8063D540->_210 >= 1.0) {
                    showLayout(LAYOUT_POINTERS, TRUE);
                    playLayout(LAYOUT_POINTERS, 0x13);
                    lbl_8063D540->_0dc = 0x174;
                }
                break;
            case 0x174:
                if (lbl_8063D540->_114 == 0xFFFFFFFF) {
                    lbl_8063D540->_114 = 2;
                    showMessage(0x4613, MESSAGE_Y_LOW);
                    lbl_8063D540->_0dc = 0x175;
                }
                break;
            case 0x175:
                if (!fn_802502E4(0x4613)) {
                    playLayout(2, 8);
                    lbl_8063D540->_114 = 4;
                    lbl_8063D540->_0dc = 0x179;
                    showLayout(LAYOUT_POINTERS, TRUE);
                    playLayout(LAYOUT_POINTERS, 0x18);
                }
                break;
            case 0x179:
                if (lbl_8063D540->_114 == 0xFFFFFFFF) {
                    fn_80162940(0x17F, 1, TRUE);
                    playLayout(2, 0);
                    if (fn_80162A90(9)) {
                        lbl_8063D540->_118 = 0x2B0A;
                    } else {
                        lbl_8063D540->_118 = 0x5050;
                    }
                    lbl_8063D540->_220_8 = 0;
                    lbl_8063D540->_0dc = 0x39;
                }
                break;
            // TODO States from 0x17A: explanation of the third submenu (battle), shown once (variable 0x180)
            case 0x17A:
                showMessage(0x4615, MESSAGE_Y_LOW);
                lbl_8063D540->_114 = 2;
                lbl_8063D540->_0dc = 0x17B;
                break;
            case 0x17B:
                if (!fn_802502E4(0x4615)) {
                    lbl_8063D540->_114 = 3;
                    lbl_8063D540->_0dc = 0x17C;
                    lbl_8063D540->_210 = fn_8015F7A0();
                }
                break;
            case 0x17C:
                if (fn_8015F7A0() - lbl_8063D540->_210 >= 1.0) {
                    showLayout(LAYOUT_POINTERS, TRUE);
                    playLayout(LAYOUT_POINTERS, 0xF);
                    lbl_8063D540->_0dc = 0x17D;
                }
                break;
            case 0x17D:
                if (lbl_8063D540->_114 == 0xFFFFFFFF) {
                    lbl_8063D540->_114 = 2;
                    showMessage(0x4616, MESSAGE_Y_LOW);
                    lbl_8063D540->_0dc = 0x17E;
                }
                break;
            case 0x17E:
                if (!fn_802502E4(0x4616)) {
                    playLayout(3, 8);
                    lbl_8063D540->_114 = 3;
                    lbl_8063D540->_210 = fn_8015F7A0();
                    lbl_8063D540->_0dc = 0x17F;
                }
                break;
            case 0x17F:
                if (fn_8015F7A0() - lbl_8063D540->_210 >= 1.0) {
                    showLayout(LAYOUT_POINTERS, TRUE);
                    playLayout(LAYOUT_POINTERS, 0x11);
                    lbl_8063D540->_0dc = 0x180;
                }
                break;
            case 0x180:
                if (lbl_8063D540->_114 == 0xFFFFFFFF) {
                    lbl_8063D540->_114 = 2;
                    showMessage(0x4617, MESSAGE_Y_LOW);
                    lbl_8063D540->_0dc = 0x181;
                }
                break;
            case 0x181:
                if (!fn_802502E4(0x4617)) {
                    playLayout(3, 8);
                    lbl_8063D540->_114 = 3;
                    lbl_8063D540->_210 = fn_8015F7A0();
                    lbl_8063D540->_0dc = 0x182;
                }
                break;
            case 0x182:
                if (fn_8015F7A0() - lbl_8063D540->_210 >= 1.0) {
                    showLayout(LAYOUT_POINTERS, TRUE);
                    playLayout(LAYOUT_POINTERS, 0x13);
                    lbl_8063D540->_0dc = 0x183;
                }
                break;
            case 0x183:
                if (lbl_8063D540->_114 == 0xFFFFFFFF) {
                    lbl_8063D540->_114 = 2;
                    showMessage(0x4618, MESSAGE_Y_LOW);
                    lbl_8063D540->_0dc = 0x184;
                }
                break;
            case 0x184:
                if (!fn_802502E4(0x4618)) {
                    playLayout(3, 8);
                    lbl_8063D540->_114 = 4;
                    lbl_8063D540->_0dc = 0x185;
                    showLayout(LAYOUT_POINTERS, TRUE);
                    playLayout(LAYOUT_POINTERS, 0x18);
                }
                break;
            case 0x185:
                if (lbl_8063D540->_114 == 0xFFFFFFFF) {
                    fn_80162940(0x180, 1, TRUE);
                    playLayout(3, 0);
                    lbl_8063D540->_118 = 0x2B12;
                    lbl_8063D540->_220_8 = 0;
                    lbl_8063D540->_0dc = 0x40;
                }
                break;
            // TODO States from 0x186: explanation of the fourth submenu (Nintendo WFC), shown once (variable 0x181)
            case 0x186:
                showMessage(0x4619, MESSAGE_Y_LOW);
                lbl_8063D540->_114 = 2;
                lbl_8063D540->_0dc = 0x187;
                break;
            case 0x187:
                if (!fn_802502E4(0x4619)) {
                    lbl_8063D540->_114 = 3;
                    lbl_8063D540->_0dc = 0x188;
                    lbl_8063D540->_210 = fn_8015F7A0();
                }
                break;
            case 0x188:
                if (fn_8015F7A0() - lbl_8063D540->_210 >= 1.0) {
                    showLayout(LAYOUT_POINTERS, TRUE);
                    playLayout(LAYOUT_POINTERS, 0xF);
                    lbl_8063D540->_0dc = 0x189;
                }
                break;
            case 0x189:
                if (lbl_8063D540->_114 == 0xFFFFFFFF) {
                    lbl_8063D540->_114 = 2;
                    showMessage(0x461A, MESSAGE_Y_LOW);
                    lbl_8063D540->_0dc = 0x18A;
                }
                break;
            case 0x18A:
                if (!fn_802502E4(0x461A)) {
                    playLayout(11, 8);
                    lbl_8063D540->_114 = 3;
                    lbl_8063D540->_210 = fn_8015F7A0();
                    lbl_8063D540->_0dc = 0x18B;
                }
                break;
            case 0x18B:
                if (fn_8015F7A0() - lbl_8063D540->_210 >= 1.0) {
                    showLayout(LAYOUT_POINTERS, TRUE);
                    playLayout(LAYOUT_POINTERS, 0x11);
                    lbl_8063D540->_0dc = 0x18C;
                }
                break;
            case 0x18C:
                if (lbl_8063D540->_114 == 0xFFFFFFFF) {
                    lbl_8063D540->_114 = 2;
                    showMessage(0x461B, MESSAGE_Y_LOW);
                    lbl_8063D540->_0dc = 0x190;
                }
                break;
            case 0x190:
                if (!fn_802502E4(0x461B)) {
                    playLayout(11, 8);
                    lbl_8063D540->_114 = 4;
                    lbl_8063D540->_0dc = 0x194;
                    showLayout(LAYOUT_POINTERS, TRUE);
                    playLayout(LAYOUT_POINTERS, 0x17);
                }
                break;
            case 0x194:
                if (lbl_8063D540->_114 == 0xFFFFFFFF) {
                    fn_80162940(0x181, 1, TRUE);
                    // Bug of the original: the layout of this submenu is _084[11].
                    playLayout(2, 0);
                    lbl_8063D540->_118 = 0x2B1A;
                    lbl_8063D540->_220_8 = 0;
                    lbl_8063D540->_0dc = 0x47;
                }
                break;
            // TODO States from 0x195: explanation of the fifth submenu (shop), shown once (variable 0x182)
            case 0x195:
                showMessage(0x461E, MESSAGE_Y_LOW);
                lbl_8063D540->_114 = 2;
                lbl_8063D540->_0dc = 0x196;
                break;
            case 0x196:
                if (!fn_802502E4(0x461E)) {
                    lbl_8063D540->_114 = 3;
                    lbl_8063D540->_0dc = 0x197;
                    lbl_8063D540->_210 = fn_8015F7A0();
                }
                break;
            case 0x197:
                if (fn_8015F7A0() - lbl_8063D540->_210 >= 1.0) {
                    showLayout(LAYOUT_POINTERS, TRUE);
                    playLayout(LAYOUT_POINTERS, 0xF);
                    lbl_8063D540->_0dc = 0x198;
                }
                break;
            case 0x198:
                if (lbl_8063D540->_114 == 0xFFFFFFFF) {
                    lbl_8063D540->_114 = 2;
                    showMessage(0x461F, MESSAGE_Y_LOW);
                    lbl_8063D540->_0dc = 0x199;
                }
                break;
            case 0x199:
                if (!fn_802502E4(0x461F)) {
                    playLayout(12, 8);
                    lbl_8063D540->_114 = 3;
                    lbl_8063D540->_210 = fn_8015F7A0();
                    lbl_8063D540->_0dc = 0x19A;
                }
                break;
            case 0x19A:
                if (fn_8015F7A0() - lbl_8063D540->_210 >= 1.0) {
                    showLayout(LAYOUT_POINTERS, TRUE);
                    playLayout(LAYOUT_POINTERS, 0x11);
                    lbl_8063D540->_0dc = 0x19B;
                }
                break;
            case 0x19B:
                if (lbl_8063D540->_114 == 0xFFFFFFFF) {
                    lbl_8063D540->_114 = 2;
                    showMessage(0x4620, MESSAGE_Y_LOW);
                    lbl_8063D540->_0dc = 0x19C;
                }
                break;
            case 0x19C:
                if (!fn_802502E4(0x4620)) {
                    playLayout(12, 8);
                    lbl_8063D540->_114 = 4;
                    lbl_8063D540->_0dc = 0x19D;
                    showLayout(LAYOUT_POINTERS, TRUE);
                    playLayout(LAYOUT_POINTERS, 0x17);
                }
                break;
            case 0x19D:
                if (lbl_8063D540->_114 == 0xFFFFFFFF) {
                    fn_80162940(0x182, 1, TRUE);
                    playLayout(12, 0);
                    lbl_8063D540->_118 = 0x2B23;
                    lbl_8063D540->_220_8 = 0;
                    lbl_8063D540->_0dc = 0x4C;
                }
                break;
            // TODO States from 0x19E: explanation of the sixth submenu (profile), shown once (variable 0x183)
            case 0x19E:
                showMessage(0x4621, MESSAGE_Y_LOW);
                lbl_8063D540->_114 = 2;
                lbl_8063D540->_0dc = 0x19F;
                break;
            case 0x19F:
                if (!fn_802502E4(0x4621)) {
                    lbl_8063D540->_114 = 3;
                    lbl_8063D540->_0dc = 0x1A0;
                    lbl_8063D540->_210 = fn_8015F7A0();
                }
                break;
            case 0x1A0:
                if (fn_8015F7A0() - lbl_8063D540->_210 >= 1.0) {
                    showLayout(LAYOUT_POINTERS, TRUE);
                    playLayout(LAYOUT_POINTERS, 0xF);
                    lbl_8063D540->_0dc = 0x1A1;
                }
                break;
            case 0x1A1:
                if (lbl_8063D540->_114 == 0xFFFFFFFF) {
                    lbl_8063D540->_114 = 2;
                    showMessage(0x4622, MESSAGE_Y_LOW);
                    lbl_8063D540->_0dc = 0x1A2;
                }
                break;
            case 0x1A2:
                if (!fn_802502E4(0x4622)) {
                    playLayout(4, 8);
                    lbl_8063D540->_114 = 3;
                    lbl_8063D540->_210 = fn_8015F7A0();
                    lbl_8063D540->_0dc = 0x1A3;
                }
                break;
            case 0x1A3:
                if (fn_8015F7A0() - lbl_8063D540->_210 >= 1.0) {
                    showLayout(LAYOUT_POINTERS, TRUE);
                    playLayout(LAYOUT_POINTERS, 0x11);
                    lbl_8063D540->_0dc = 0x1A4;
                }
                break;
            case 0x1A4:
                if (lbl_8063D540->_114 == 0xFFFFFFFF) {
                    lbl_8063D540->_114 = 2;
                    showMessage(0x4624, MESSAGE_Y_LOW);
                    lbl_8063D540->_0dc = 0x1A8;
                }
                break;
            case 0x1A8:
                if (!fn_802502E4(0x4624)) {
                    playLayout(4, 8);
                    lbl_8063D540->_114 = 4;
                    lbl_8063D540->_0dc = 0x1A9;
                    showLayout(LAYOUT_POINTERS, TRUE);
                    playLayout(LAYOUT_POINTERS, 0x17);
                }
                break;
            case 0x1A9:
                if (lbl_8063D540->_114 == 0xFFFFFFFF) {
                    fn_80162940(0x183, 1, TRUE);
                    playLayout(4, 0);
                    lbl_8063D540->_118 = 0x2B29;
                    lbl_8063D540->_220_8 = 0;
                    lbl_8063D540->_0dc = 0x52;
                }
                break;
            // TODO States from 0x1AA: explanation of the seventh submenu (save, state 0x5F), shown once (variable
            // 0x184)
            case 0x1AA:
                showMessage(0x4625, MESSAGE_Y_LOW);
                lbl_8063D540->_114 = 2;
                lbl_8063D540->_0dc = 0x1AB;
                break;
            case 0x1AB:
                if (!fn_802502E4(0x4625)) {
                    lbl_8063D540->_114 = 3;
                    lbl_8063D540->_0dc = 0x1AC;
                    lbl_8063D540->_210 = fn_8015F7A0();
                }
                break;
            case 0x1AC:
                if (fn_8015F7A0() - lbl_8063D540->_210 >= 1.0) {
                    showLayout(LAYOUT_POINTERS, TRUE);
                    playLayout(LAYOUT_POINTERS, 0xF);
                    lbl_8063D540->_0dc = 0x1AD;
                }
                break;
            case 0x1AD:
                if (lbl_8063D540->_114 == 0xFFFFFFFF) {
                    lbl_8063D540->_114 = 2;
                    showMessage(0x4626, MESSAGE_Y_LOW);
                    lbl_8063D540->_0dc = 0x1AE;
                }
                break;
            case 0x1AE:
                if (!fn_802502E4(0x4626)) {
                    playLayout(5, 8);
                    lbl_8063D540->_114 = 3;
                    lbl_8063D540->_210 = fn_8015F7A0();
                    lbl_8063D540->_0dc = 0x1AF;
                }
                break;
            case 0x1AF:
                if (fn_8015F7A0() - lbl_8063D540->_210 >= 1.0) {
                    showLayout(LAYOUT_POINTERS, TRUE);
                    playLayout(LAYOUT_POINTERS, 0x11);
                    lbl_8063D540->_0dc = 0x1B0;
                }
                break;
            case 0x1B0:
                if (lbl_8063D540->_114 == 0xFFFFFFFF) {
                    lbl_8063D540->_114 = 2;
                    showMessage(0x4627, MESSAGE_Y_LOW);
                    lbl_8063D540->_0dc = 0x1B1;
                }
                break;
            case 0x1B1:
                if (!fn_802502E4(0x4627)) {
                    playLayout(5, 8);
                    lbl_8063D540->_114 = 3;
                    lbl_8063D540->_210 = fn_8015F7A0();
                    lbl_8063D540->_0dc = 0x1B2;
                }
                break;
            case 0x1B2:
                if (fn_8015F7A0() - lbl_8063D540->_210 >= 1.0) {
                    showLayout(LAYOUT_POINTERS, TRUE);
                    playLayout(LAYOUT_POINTERS, 0x13);
                    lbl_8063D540->_0dc = 0x1B3;
                }
                break;
            case 0x1B3:
                if (lbl_8063D540->_114 == 0xFFFFFFFF) {
                    lbl_8063D540->_114 = 2;
                    showMessage(0x4628, MESSAGE_Y_LOW);
                    lbl_8063D540->_0dc = 0x1B4;
                }
                break;
            case 0x1B4:
                if (!fn_802502E4(0x4628)) {
                    playLayout(5, 8);
                    lbl_8063D540->_114 = 4;
                    lbl_8063D540->_0dc = 0x1B5;
                    showLayout(LAYOUT_POINTERS, TRUE);
                    playLayout(LAYOUT_POINTERS, 0x18);
                }
                break;
            case 0x1B5:
                if (lbl_8063D540->_114 == 0xFFFFFFFF) {
                    fn_80162940(0x184, 1, TRUE);
                    playLayout(5, 0);
                    lbl_8063D540->_118 = 0x2B2F;
                    lbl_8063D540->_220_8 = 0;
                    lbl_8063D540->_0dc = 0x61;
                }
                break;
            // TODO States from 0x1B6: announcement of a result, then of the Poke Coupons (layout 28)
            case 0x1B6:
                lbl_8063D540->_114 = 4;
                lbl_8063D540->_0dc = 0x1B7;
                break;
            case 0x1B7:
                if (lbl_8063D540->_114 == 0xFFFFFFFF) {
                    lbl_8063D540->_0dc = 0x1B8;
                    lbl_8063D540->_114 = 1;
                }
                break;
            case 0x1B8:
                fn_80116518();
                lbl_8063D540->_224 = fn_80133B84();
                fn_8015C308(0x68, reinterpret_cast<const void *>(lbl_8063D540->_224));
                showMessage(0x45F5, MESSAGE_Y);
                lbl_8063D540->_114 = 2;
                lbl_8063D540->_0dc = 0x1B9;
                break;
            case 0x1B9:
                if (!fn_802502E4(0x45F5)) {
                    lbl_8063D540->_114 = 1;
                    lbl_8063D540->_0dc = 0x1BA;
                }
                break;
            case 0x1BA:
                showLayout(LAYOUT_COUPONS, TRUE);
                playLayout(LAYOUT_COUPONS, 0xA);
                lbl_8063D540->_0dc = 0x1BB;
                break;
            case 0x1BB:
                if (fn_80253DD0(lbl_8063D540->_084[LAYOUT_COUPONS]) == 3) {
                    if (fn_80162A90(VARIABLE_RESULT) != 7) {
                        showMessage(0x45FC, MESSAGE_Y);
                    } else {
                        showMessage(0x5037, MESSAGE_Y);
                    }
                    lbl_8063D540->_114 = 2;
                    lbl_8063D540->_0dc = 0x1BC;
                }
                break;
            case 0x1BC:
                if (!fn_802502E4(fn_80162A90(VARIABLE_RESULT) != 7 ? 0x45FC : 0x5037)) {
                    lbl_8063D540->_114 = 1;
                    lbl_8063D540->_0dc = 0x1BD;
                }
                break;
            case 0x1BD:
                lbl_8063D540->_0dc = 0x1BE;
                fn_80162940(VARIABLE_COUPONS, lbl_8063D540->_224 + fn_80162A90(VARIABLE_COUPONS), TRUE);
                if (fn_80162A90(VARIABLE_COUPONS) > MAX_COUPONS) {
                    fn_80162940(VARIABLE_COUPONS, MAX_COUPONS, TRUE);
                }
                lbl_8063D540->_20e = 0x45FD;
                lbl_8063D540->_210 = fn_8015F7A0();
                fn_8000B210(SOUND_COUPONS, 0, 1.f);
                break;
            case 0x1BE:
                if (fn_8015F7A0() - lbl_8063D540->_210 >= 2.5) {
                    lbl_8063D540->_0dc = 0x1BF;
                }
                break;
            case 0x1BF:
                playLayout(LAYOUT_COUPONS, 9);
                lbl_8063D540->_0dc = 0x1C0;
                break;
            case 0x1C0:
                if (fn_80253DD0(lbl_8063D540->_084[LAYOUT_COUPONS]) == 3) {
                    showLayout(LAYOUT_COUPONS, FALSE);
                    lbl_8063D540->_20e = 0;
                    lbl_8063D540->_0dc = 0x1C1;
                }
                break;
            case 0x1C1:
                lbl_8063D540->_228 = fn_80135568(&lbl_8063D540->_22a, &lbl_8063D540->_22c);
                if (!lbl_8063D540->_228) {
                    lbl_8063D540->_0dc = 0x1C5;
                } else {
                    showMessage(lbl_8063D540->_228, MESSAGE_Y);
                    lbl_8063D540->_114 = 2;
                    lbl_8063D540->_0dc = 0x1C2;
                }
                break;
            case 0x1C2:
                if (!fn_802502E4(lbl_8063D540->_228)) {
                    lbl_8063D540->_114 = 1;
                    lbl_8063D540->_0dc = 0x1C3;
                }
                break;
            case 0x1C3:
                if (lbl_8063D540->_22a && lbl_8063D540->_22c) {
                    lbl_8063D540->_20e = 0x4604;
                    fn_8015C308(0xE, fn_802502F4(lbl_8063D540->_22a));
                } else {
                    if (lbl_8063D540->_22a) {
                        fn_8015C308(0xE, fn_802502F4(lbl_8063D540->_22a));
                        lbl_8063D540->_20e = 0x4605;
                    }
                    if (lbl_8063D540->_22c) {
                        lbl_8063D540->_20e = 0x4606;
                    }
                }
                if (!lbl_8063D540->_20e) {
                    // Bug of the original: the next line overwrites this state.
                    lbl_8063D540->_0dc = 0x1C5;
                }
                lbl_8063D540->_0dc = 0x1C4;
                lbl_8063D540->_210 = fn_8015F7A0();
                fn_8000B210(SOUND_GIFT, 0, 1.f);
                break;
            case 0x1C4:
                if (fn_8015F7A0() - lbl_8063D540->_210 >= 2.5) {
                    lbl_8063D540->_20e = 0;
                    lbl_8063D540->_0dc = 0x1C5;
                }
                break;
            case 0x1C5:
                lbl_8063D540->_228 = fn_8013A51C();
                if (!lbl_8063D540->_228) {
                    lbl_8063D540->_0dc = 0x1CC;
                } else {
                    showMessage(lbl_8063D540->_228, MESSAGE_Y);
                    lbl_8063D540->_114 = 2;
                    lbl_8063D540->_0dc = 0x1C6;
                }
                break;
            case 0x1C6:
                if (!fn_802502E4(lbl_8063D540->_228)) {
                    lbl_8063D540->_114 = 1;
                    lbl_8063D540->_0dc = 0x1CC;
                }
                break;
            case 0x1C7: lbl_8063D540->_0dc = 0x1C8; break;
            case 0x1C8: lbl_8063D540->_0dc = 0x1C9; break;
            case 0x1C9: lbl_8063D540->_0dc = 0x1CA; break;
            case 0x1CA: lbl_8063D540->_0dc = 0x1CB; break;
            case 0x1CB: lbl_8063D540->_0dc = 0x1CC; break;
            case 0x1CC:
                if (fn_80162A90(0x194) == 1 || fn_80162A90(0x195) == 1 || fn_80162A90(0x196) == 1 ||
                    fn_80162A90(0x197) == 1) {
                    showMessage(0x525F, MESSAGE_Y);
                    lbl_8063D540->_114 = 2;
                    lbl_8063D540->_0dc = 0x1CD;
                } else {
                    lbl_8063D540->_0dc = 0x1CE;
                }
                break;
            case 0x1CD:
                if (!fn_802502E4(0x525F)) {
                    if (fn_80162A90(0x194) == 1) {
                        if (fn_80162A90(0x1FF) == 1) {
                            fn_80162940(0x1FF, 2, TRUE);
                            fn_801371A8(0x22);
                            fn_80162940(0x200, 2, TRUE);
                        }
                        fn_80162940(0x194, 2, TRUE);
                    }
                    if (fn_80162A90(0x195) == 1) {
                        if (fn_80162A90(0x201) == 1) {
                            fn_80162940(0x201, 2, TRUE);
                            fn_801371A8(0x23);
                            fn_80162940(0x202, 2, TRUE);
                        }
                        fn_80162940(0x195, 2, TRUE);
                    }
                    if (fn_80162A90(0x196) == 1) {
                        if (fn_80162A90(0x203) == 1) {
                            fn_80162940(0x203, 2, TRUE);
                            fn_801371A8(0x24);
                            fn_80162940(0x204, 2, TRUE);
                        }
                        fn_80162940(0x196, 2, TRUE);
                    }
                    if (fn_80162A90(0x197) == 1) {
                        if (fn_80162A90(0x205) == 1) {
                            fn_80162940(0x205, 2, TRUE);
                            fn_801371A8(0x25);
                            fn_80162940(0x206, 2, TRUE);
                        }
                        fn_80162940(0x197, 2, TRUE);
                    }
                    lbl_8063D540->_114 = 4;
                    lbl_8063D540->_0dc = 0x1CE;
                }
                break;
            case 0x1CE:
                showMessage(0x45FA, MESSAGE_Y);
                lbl_8063D540->_114 = 2;
                lbl_8063D540->_0dc = 0x1CF;
                break;
            case 0x1CF:
                if (!fn_802502E4(0x45FA)) {
                    lbl_8063D540->_114 = 4;
                    lbl_8063D540->_0dc = 0x1D0;
                }
                break;
            case 0x1D0:
                if (lbl_8063D540->_114 == 0xFFFFFFFF) {
                    lbl_8063D540->fn_80115ECC(3);
                    lbl_8063D540->_0dc = 0x1D1;
                }
                break;
            case 0x1D1:
                if (!lbl_8063D540->fn_80115E3C()) {
                    lbl_8063D540->_220_12 = 0;
                    lbl_8063D540->_220_11 = 0;
                    fn_801332E8(0);
                    lbl_8063D540->_0e1 = 1;
                    lbl_8063D540->_0dc = 0x3D;
                }
                break;
            // TODO States from 0x1D2: announcement of a result without coupons
            case 0x1D2:
                lbl_8063D540->_114 = 4;
                lbl_8063D540->_0dc = 0x1D3;
                break;
            case 0x1D3:
                if (lbl_8063D540->_114 == 0xFFFFFFFF) {
                    lbl_8063D540->_0dc = 0x1D4;
                    lbl_8063D540->_114 = 1;
                }
                break;
            case 0x1D4:
                showMessage(0x45F6, MESSAGE_Y);
                lbl_8063D540->_114 = 2;
                lbl_8063D540->_0dc = 0x1D5;
                break;
            case 0x1D5:
                if (!fn_802502E4(0x45F6)) {
                    lbl_8063D540->_114 = 1;
                    lbl_8063D540->_0dc = 0x1D6;
                }
                break;
            case 0x1D6:
                showMessage(0x45FA, MESSAGE_Y);
                lbl_8063D540->_114 = 2;
                lbl_8063D540->_0dc = 0x1D7;
                break;
            case 0x1D7:
                if (!fn_802502E4(0x45FA)) {
                    lbl_8063D540->_114 = 1;
                    lbl_8063D540->fn_80115ECC(3);
                    lbl_8063D540->_0dc = 0x1D8;
                }
                break;
            case 0x1D8:
                if (!lbl_8063D540->fn_80115E3C()) {
                    lbl_8063D540->_220_12 = 0;
                    lbl_8063D540->_220_11 = 0;
                    fn_801332E8(0);
                    lbl_8063D540->_0e1 = 1;
                    lbl_8063D540->_0dc = 0x3D;
                }
                break;
            // TODO States from 0x1E6: a battle was saved in progress: message, then the menu is left
            case 0x1E6:
                lbl_8063D540->_114 = 4;
                lbl_8063D540->_0dc = 0x1E7;
                break;
            case 0x1E7:
                if (lbl_8063D540->_114 == 0xFFFFFFFF) {
                    lbl_8063D540->_0dc = 0x1E8;
                    lbl_8063D540->_114 = 1;
                }
                break;
            case 0x1E8:
                showMessage(0x45F7, MESSAGE_Y);
                lbl_8063D540->_114 = 2;
                lbl_8063D540->_0dc = 0x1E9;
                break;
            case 0x1E9:
                if (!fn_802502E4(0x45F7)) {
                    lbl_8063D540->_114 = 1;
                    lbl_8063D540->_0dc = 0x1EA;
                }
                break;
            case 0x1EA:
                showMessage(0x45FB, MESSAGE_Y);
                lbl_8063D540->_114 = 2;
                lbl_8063D540->_0dc = 0x1EB;
                break;
            case 0x1EB:
                if (!fn_802502E4(0x45FB)) {
                    lbl_8063D540->_114 = 4;
                    lbl_8063D540->_0dc = 0x1EC;
                    lbl_8063D540->_210 = fn_8015F7A0();
                }
                break;
            case 0x1EC:
                if (fn_8015F7A0() - lbl_8063D540->_210 >= 1.25) {
                    lbl_8063D540->_0dc = 0x1ED;
                }
                break;
            case 0x1ED:
                fn_80056458(TRUE);
                fn_80056274();
                lbl_8063D540->_0dc = 0x1EE;
                break;
            case 0x1EE:
                if (fn_800562F8()) {
                    lbl_8063F640->fn_802267A8(0x7D0);
                    lbl_8063D540->_0dc = 0;
                }
                break;
            // TODO States from 0x1FA: announcement of a result without coupons
            case 0x1FA:
                lbl_8063D540->_114 = 4;
                lbl_8063D540->_0dc = 0x1FB;
                break;
            case 0x1FB:
                if (lbl_8063D540->_114 == 0xFFFFFFFF) {
                    lbl_8063D540->_0dc = 0x1FC;
                    lbl_8063D540->_114 = 1;
                }
                break;
            case 0x1FC:
                showMessage(0x45F8, MESSAGE_Y);
                lbl_8063D540->_114 = 2;
                lbl_8063D540->_0dc = 0x1FD;
                break;
            case 0x1FD:
                if (!fn_802502E4(0x45F8)) {
                    lbl_8063D540->_114 = 1;
                    lbl_8063D540->_0dc = 0x1FE;
                }
                break;
            case 0x1FE:
                showMessage(0x45FA, MESSAGE_Y);
                lbl_8063D540->_114 = 2;
                lbl_8063D540->_0dc = 0x1FF;
                break;
            case 0x1FF:
                if (!fn_802502E4(0x45FA)) {
                    lbl_8063D540->_114 = 1;
                    lbl_8063D540->fn_80115ECC(3);
                    lbl_8063D540->_0dc = 0x200;
                }
                break;
            case 0x200:
                if (!lbl_8063D540->fn_80115E3C()) {
                    lbl_8063D540->_220_12 = 0;
                    lbl_8063D540->_220_11 = 0;
                    fn_801332E8(0);
                    lbl_8063D540->_0e1 = 1;
                    lbl_8063D540->_0dc = 0x3D;
                }
                break;
            // TODO States from 0x20E: announcement of a result with coupons, then questions
            case 0x20E:
                lbl_8063D540->_114 = 4;
                lbl_8063D540->_0dc = 0x20F;
                break;
            case 0x20F:
                if (lbl_8063D540->_114 == 0xFFFFFFFF) {
                    lbl_8063D540->_0dc = 0x210;
                    lbl_8063D540->_114 = 1;
                }
                break;
            case 0x210:
                fn_80116518();
                lbl_8063D540->_224 = fn_80133B84();
                fn_8015C308(0x68, reinterpret_cast<const void *>(lbl_8063D540->_224));
                showMessage(0x45F4, MESSAGE_Y);
                lbl_8063D540->_114 = 2;
                lbl_8063D540->_0dc = 0x211;
                break;
            case 0x211:
                if (!fn_802502E4(0x45F4)) {
                    lbl_8063D540->_114 = 1;
                    lbl_8063D540->_0dc = 0x212;
                }
                break;
            case 0x212:
                showLayout(LAYOUT_COUPONS, TRUE);
                playLayout(LAYOUT_COUPONS, 0xA);
                lbl_8063D540->_0dc = 0x213;
                break;
            case 0x213:
                if (fn_80253DD0(lbl_8063D540->_084[LAYOUT_COUPONS]) == 3) {
                    showMessage(0x45FC, MESSAGE_Y);
                    lbl_8063D540->_114 = 2;
                    lbl_8063D540->_0dc = 0x214;
                }
                break;
            case 0x214:
                if (!fn_802502E4(0x45FC)) {
                    lbl_8063D540->_114 = 1;
                    lbl_8063D540->_0dc = 0x215;
                }
                break;
            case 0x215:
                lbl_8063D540->_0dc = 0x216;
                fn_80162940(VARIABLE_COUPONS, lbl_8063D540->_224 + fn_80162A90(VARIABLE_COUPONS), TRUE);
                if (fn_80162A90(VARIABLE_COUPONS) > MAX_COUPONS) {
                    fn_80162940(VARIABLE_COUPONS, MAX_COUPONS, TRUE);
                }
                lbl_8063D540->_20e = 0x45FD;
                lbl_8063D540->_210 = fn_8015F7A0();
                fn_8000B210(SOUND_COUPONS, 0, 1.f);
                break;
            case 0x216:
                if (fn_8015F7A0() - lbl_8063D540->_210 >= 2.5) {
                    lbl_8063D540->_0dc = 0x217;
                }
                break;
            case 0x217:
                playLayout(LAYOUT_COUPONS, 9);
                lbl_8063D540->_0dc = 0x218;
                break;
            case 0x218:
                if (fn_80253DD0(lbl_8063D540->_084[LAYOUT_COUPONS]) == 3) {
                    showLayout(LAYOUT_COUPONS, FALSE);
                    lbl_8063D540->_20e = 0;
                    lbl_8063D540->_0dc = 0x219;
                }
                break;
            case 0x219:
                lbl_8063D540->_228 = fn_80135568(&lbl_8063D540->_22a, &lbl_8063D540->_22c);
                if (!lbl_8063D540->_228) {
                    lbl_8063D540->_0dc = 0x21D;
                } else {
                    showMessage(lbl_8063D540->_228, MESSAGE_Y);
                    lbl_8063D540->_114 = 2;
                    lbl_8063D540->_0dc = 0x21A;
                }
                break;
            case 0x21A:
                if (!fn_802502E4(lbl_8063D540->_228)) {
                    lbl_8063D540->_114 = 1;
                    lbl_8063D540->_0dc = 0x21B;
                }
                break;
            case 0x21B:
                if (lbl_8063D540->_22a && lbl_8063D540->_22c) {
                    lbl_8063D540->_20e = 0x4604;
                    fn_8015C308(0xE, fn_802502F4(lbl_8063D540->_22a));
                } else {
                    if (lbl_8063D540->_22a) {
                        fn_8015C308(0xE, fn_802502F4(lbl_8063D540->_22a));
                        lbl_8063D540->_20e = 0x4605;
                    }
                    if (lbl_8063D540->_22c) {
                        lbl_8063D540->_20e = 0x4606;
                    }
                }
                if (!lbl_8063D540->_20e) {
                    // Bug of the original: the next line overwrites this state.
                    lbl_8063D540->_0dc = 0x21D;
                }
                lbl_8063D540->_0dc = 0x21C;
                lbl_8063D540->_210 = fn_8015F7A0();
                fn_8000B210(SOUND_GIFT, 0, 1.f);
                break;
            case 0x21C:
                if (fn_8015F7A0() - lbl_8063D540->_210 >= 2.5) {
                    lbl_8063D540->_20e = 0;
                    lbl_8063D540->_0dc = 0x21D;
                }
                break;
            case 0x21D:
                showMessage(0x4609, MESSAGE_Y);
                lbl_8063D540->_114 = 2;
                lbl_8063D540->_0dc = 0x21E;
                break;
            case 0x21E:
                if (!fn_802502E4(0x4609)) {
                    lbl_8063D540->_114 = 1;
                    lbl_8063D540->_0dc = 0x21F;
                }
                break;
            case 0x21F:
                showMessage(0x45F9, MESSAGE_Y);
                lbl_8063D540->_114 = 2;
                lbl_8063D540->_0dc = 0x220;
                break;
            case 0x220:
                if (!fn_802502E4(0x45F9)) {
                    lbl_8063D540->_114 = 4;
                    lbl_8063D540->_0dc = 0x221;
                    lbl_8063D540->_210 = fn_8015F7A0();
                }
                break;
            case 0x221:
                if (fn_8015F7A0() - lbl_8063D540->_210 >= 1.25) {
                    lbl_8063D540->_0dc = 0x222;
                    fn_80056458(TRUE);
                    fn_80056274();
                }
                break;
            case 0x222:
                fn_80162940(0x39, 1, TRUE);
                if (fn_800562F8()) {
                    if (fn_8015E610()) {
                        showLayout(LAYOUT_BACK, FALSE);
                        showLayout(LAYOUT_TITLE, FALSE);
                        lbl_8063D540->_220_15 = 0;
                        lbl_8063D540->fn_80114A70(false);
                        fn_800579FC(2);
                        showLayout(17, TRUE);
                        playLayout(17, 6);
                        fn_800562BC();
                        lbl_8063D540->_0dc = 0x223;
                    } else {
                        lbl_8063D540->_0dc = 0x230;
                    }
                }
                break;
            case 0x223:
                if (fn_80253DD0(lbl_8063D540->_084[17]) == 3 && fn_800562F8()) {
                    lbl_8063D540->_0dc = 0x224;
                    fn_800598F8(0, 0);
                    fn_800599C8(3, 0, 0, 4, 0, 0);
                    fn_800599C8(4, 0, 3, 0, 0, 0);
                }
                break;
            case 0x224: {
                u32 result = fn_80059A6C(0, 3, 0, 1);
                if (result) {
                    if (result & RESULT_PRESSED) {
                        switch ((u16)result) {
                            case 3:
                                playLayout(17, 2);
                                lbl_8063D540->_0dc = 0x225;
                                lbl_8063D540->_0e1 = 3;
                                fn_800097F0();
                                break;
                            case 4:
                                playLayout(17, 3);
                                lbl_8063D540->_0dc = 0x225;
                                lbl_8063D540->_0e1 = 4;
                                break;
                        }
                    } else {
                        switch (result) {
                            case 3: playLayout(17, 0); break;
                            case 4: playLayout(17, 1); break;
                        }
                    }
                }
                break;
            }
            case 0x225:
                if (fn_80253DD0(lbl_8063D540->_084[17]) == 3) {
                    playLayout(17, 5);
                    lbl_8063D540->_0dc = 0x226;
                }
                break;
            case 0x226:
                if (fn_80253DD0(lbl_8063D540->_084[17]) == 3) {
                    showLayout(17, FALSE);
                    if (lbl_8063D540->_0e1 == 3) {
                        lbl_8063D540->_0dc = 0x227;
                    } else {
                        lbl_8063D540->_0dc = 0x22A;
                    }
                }
                break;
            case 0x227:
                fn_800097F0();
                fn_8015E634(3, 1);
                lbl_8063D540->_0dc = 0x228;
                break;
            case 0x228:
                if (fn_8015E784()) {
                    lbl_8063D540->_0dc = 0x229;
                    lbl_8063D540->_1ec = SAVE_NOTICE_FRAMES;
                    fn_800097D8();
                }
                break;
            case 0x229:
                if (!GSrender::sInstance->getHomeMenuActive() && !GSrender::sInstance->_unkCondition1()) {
                    lbl_8063D540->_1ec--;
                    if (fn_80059A6C(0x80, 1, 0, 1) == RESULT_PRESSED) {
                        lbl_8063D540->_1ec = 0;
                    }
                    if (!lbl_8063D540->_1ec) {
                        lbl_8063D540->_0dc = 0x230;
                    }
                }
                break;
            case 0x22A:
                showLayout(16, TRUE);
                playLayout(16, 6);
                lbl_8063D540->_0dc = 0x22B;
                break;
            case 0x22B:
                if (fn_80253DD0(lbl_8063D540->_084[16]) == 3 && fn_800562F8()) {
                    lbl_8063D540->_0dc = 0x22C;
                    fn_800598F8(0, 0);
                    fn_800599C8(3, 0, 0, 4, 0, 0);
                    fn_800599C8(4, 0, 3, 0, 0, 0);
                }
                break;
            case 0x22C: {
                u32 result = fn_80059A6C(0, 4, 0, 1);
                if (result) {
                    if (result & RESULT_PRESSED) {
                        switch ((u16)result) {
                            case 3:
                                playLayout(16, 2);
                                lbl_8063D540->_0dc = 0x22D;
                                lbl_8063D540->_0e1 = 3;
                                break;
                            case 4:
                                playLayout(16, 3);
                                lbl_8063D540->_0dc = 0x22D;
                                lbl_8063D540->_0e1 = 4;
                                break;
                        }
                    } else {
                        switch (result) {
                            case 3: playLayout(16, 0); break;
                            case 4: playLayout(16, 1); break;
                        }
                    }
                }
                break;
            }
            case 0x22D:
                if (fn_80253DD0(lbl_8063D540->_084[16]) == 3) {
                    playLayout(16, 5);
                    lbl_8063D540->_0dc = 0x22E;
                }
                break;
            case 0x22E:
                if (fn_80253DD0(lbl_8063D540->_084[16]) == 3) {
                    showLayout(16, FALSE);
                    if (lbl_8063D540->_0e1 == 3) {
                        lbl_8063D540->_0dc = 0x230;
                    } else {
                        lbl_8063D540->_0dc = 0x22F;
                    }
                }
                break;
            case 0x22F:
                showLayout(17, TRUE);
                playLayout(17, 6);
                lbl_8063D540->_0dc = 0x223;
                break;
            case 0x230:
                fn_800578BC();
                lbl_8063F640->fn_802267A8(0xC1C);
                break;
            // TODO States from 0x231: announcement of a result with coupons
            case 0x231:
                lbl_8063D540->_114 = 4;
                lbl_8063D540->_0dc = 0x232;
                break;
            case 0x232:
                if (lbl_8063D540->_114 == 0xFFFFFFFF) {
                    lbl_8063D540->_0dc = 0x233;
                    lbl_8063D540->_114 = 1;
                }
                break;
            case 0x233:
                fn_80116518();
                lbl_8063D540->_224 = fn_80133B84();
                fn_8015C308(0x68, reinterpret_cast<const void *>(lbl_8063D540->_224));
                showMessage(0x5031, MESSAGE_Y);
                lbl_8063D540->_114 = 2;
                lbl_8063D540->_0dc = 0x234;
                break;
            case 0x234:
                if (!fn_802502E4(0x5031)) {
                    lbl_8063D540->_114 = 1;
                    lbl_8063D540->_0dc = 0x235;
                }
                break;
            case 0x235:
                showLayout(LAYOUT_COUPONS, TRUE);
                playLayout(LAYOUT_COUPONS, 0xA);
                lbl_8063D540->_0dc = 0x236;
                break;
            case 0x236:
                if (fn_80253DD0(lbl_8063D540->_084[LAYOUT_COUPONS]) == 3) {
                    showMessage(0x45FC, MESSAGE_Y);
                    lbl_8063D540->_114 = 2;
                    lbl_8063D540->_0dc = 0x237;
                }
                break;
            case 0x237:
                if (!fn_802502E4(0x45FC)) {
                    lbl_8063D540->_114 = 1;
                    lbl_8063D540->_0dc = 0x238;
                }
                break;
            case 0x238:
                lbl_8063D540->_0dc = 0x239;
                fn_80162940(VARIABLE_COUPONS, lbl_8063D540->_224 + fn_80162A90(VARIABLE_COUPONS), TRUE);
                if (fn_80162A90(VARIABLE_COUPONS) > MAX_COUPONS) {
                    fn_80162940(VARIABLE_COUPONS, MAX_COUPONS, TRUE);
                }
                lbl_8063D540->_20e = 0x45FD;
                lbl_8063D540->_210 = fn_8015F7A0();
                fn_8000B210(SOUND_COUPONS, 0, 1.f);
                break;
            case 0x239:
                if (fn_8015F7A0() - lbl_8063D540->_210 >= 2.5) {
                    lbl_8063D540->_0dc = 0x23B;
                }
                break;
            case 0x23B:
                playLayout(LAYOUT_COUPONS, 9);
                lbl_8063D540->_0dc = 0x23C;
                break;
            case 0x23C:
                if (fn_80253DD0(lbl_8063D540->_084[LAYOUT_COUPONS]) == 3) {
                    showLayout(LAYOUT_COUPONS, FALSE);
                    lbl_8063D540->_20e = 0;
                    lbl_8063D540->_0dc = 0x23D;
                }
                break;
            case 0x23D:
                lbl_8063D540->_228 = fn_80135568(&lbl_8063D540->_22a, &lbl_8063D540->_22c);
                if (!lbl_8063D540->_228) {
                    lbl_8063D540->_0dc = 0x245;
                } else {
                    showMessage(lbl_8063D540->_228, MESSAGE_Y);
                    lbl_8063D540->_114 = 2;
                    lbl_8063D540->_0dc = 0x23E;
                }
                break;
            case 0x23E:
                if (!fn_802502E4(lbl_8063D540->_228)) {
                    lbl_8063D540->_114 = 1;
                    lbl_8063D540->_0dc = 0x23F;
                }
                break;
            case 0x23F:
                if (lbl_8063D540->_22a && lbl_8063D540->_22c) {
                    lbl_8063D540->_20e = 0x4604;
                    fn_8015C308(0xE, fn_802502F4(lbl_8063D540->_22a));
                } else {
                    if (lbl_8063D540->_22a) {
                        fn_8015C308(0xE, fn_802502F4(lbl_8063D540->_22a));
                        lbl_8063D540->_20e = 0x4605;
                    }
                    if (lbl_8063D540->_22c) {
                        lbl_8063D540->_20e = 0x4606;
                    }
                }
                if (!lbl_8063D540->_20e) {
                    // Bug of the original: the next line overwrites this state.
                    lbl_8063D540->_0dc = 0x245;
                }
                lbl_8063D540->_0dc = 0x240;
                lbl_8063D540->_210 = fn_8015F7A0();
                fn_8000B210(SOUND_GIFT, 0, 1.f);
                break;
            case 0x240:
                if (fn_8015F7A0() - lbl_8063D540->_210 >= 2.5) {
                    lbl_8063D540->_20e = 0;
                    lbl_8063D540->_0dc = 0x245;
                }
                break;
            case 0x245: lbl_8063D540->_0dc = 0x24C; break;
            case 0x24C:
                showMessage(0x4634, MESSAGE_Y);
                lbl_8063D540->_114 = 2;
                lbl_8063D540->_0dc = 0x24D;
                break;
            case 0x24D:
                if (!fn_802502E4(0x4634)) {
                    lbl_8063D540->_114 = 4;
                    lbl_8063D540->_0dc = 0x1D0;
                }
                break;
            // TODO States from 0x24F: announcement of a result; the coupons follow in state 0x1BA
            case 0x24F:
                lbl_8063D540->_114 = 4;
                lbl_8063D540->_0dc = 0x250;
                break;
            case 0x250:
                if (lbl_8063D540->_114 == 0xFFFFFFFF) {
                    lbl_8063D540->_0dc = 0x251;
                    lbl_8063D540->_114 = 1;
                }
                break;
            case 0x251:
                fn_80116518();
                lbl_8063D540->_224 = fn_80133B84();
                fn_8015C308(0x18, reinterpret_cast<const void *>(fn_8011C974()->_0016));
                showMessage(0x5036, MESSAGE_Y);
                lbl_8063D540->_114 = 2;
                lbl_8063D540->_0dc = 0x252;
                break;
            case 0x252:
                if (!fn_802502E4(0x5036)) {
                    lbl_8063D540->_114 = 1;
                    lbl_8063D540->_0dc = 0x1BA;
                    fn_8015C308(0x68, reinterpret_cast<const void *>(lbl_8063D540->_224));
                }
                break;
            // TODO States from 0x253: notice of something new, before the third submenu (battle)
            case 0x253:
                lbl_8063D540->_114 = 4;
                lbl_8063D540->_0dc = 0x254;
                break;
            case 0x254:
                if (lbl_8063D540->_114 == 0xFFFFFFFF) {
                    lbl_8063D540->_0dc = 0x255;
                    lbl_8063D540->_114 = 1;
                }
                break;
            case 0x255:
                showMessage(0x460B, MESSAGE_Y);
                lbl_8063D540->_114 = 2;
                lbl_8063D540->_0dc = 0x256;
                break;
            case 0x256:
                if (!fn_802502E4(0x460B)) {
                    lbl_8063D540->_114 = 1;
                    lbl_8063D540->_20e = 0x460C;
                    lbl_8063D540->_210 = fn_8015F7A0();
                    lbl_8063D540->_0dc = 0x257;
                    fn_8000B210(SOUND_GIFT, 0, 1.f);
                }
                break;
            case 0x257:
                if (fn_8015F7A0() - lbl_8063D540->_210 >= 2.5) {
                    lbl_8063D540->_20e = 0;
                    lbl_8063D540->_114 = 4;
                    lbl_8063D540->_0dc = 0x258;
                }
                break;
            case 0x258:
                if (lbl_8063D540->_114 == 0xFFFFFFFF) {
                    lbl_8063D540->fn_80115ECC(3);
                    lbl_8063D540->_0dc = 0x259;
                }
                break;
            case 0x259:
                if (!lbl_8063D540->fn_80115E3C()) {
                    lbl_8063D540->_220_12 = 0;
                    lbl_8063D540->_220_11 = 0;
                    lbl_8063D540->_0e1 = 3;
                    lbl_8063D540->_0dc = 0x3D;
                }
                break;
            // TODO States from 0x25D: notice of something new, before the first submenu (storage)
            case 0x25D:
                lbl_8063D540->_114 = 4;
                lbl_8063D540->_0dc = 0x25E;
                break;
            case 0x25E:
                if (lbl_8063D540->_114 == 0xFFFFFFFF) {
                    lbl_8063D540->_0dc = 0x25F;
                    lbl_8063D540->_114 = 1;
                }
                break;
            case 0x25F:
                showMessage(0x4635, MESSAGE_Y);
                lbl_8063D540->_114 = 2;
                lbl_8063D540->_0dc = 0x260;
                break;
            case 0x260:
                if (!fn_802502E4(0x4635)) {
                    lbl_8063D540->_114 = 1;
                    lbl_8063D540->_20e = 0x460C;
                    lbl_8063D540->_210 = fn_8015F7A0();
                    lbl_8063D540->_0dc = 0x261;
                    fn_8000B210(SOUND_GIFT, 0, 1.f);
                }
                break;
            case 0x261:
                if (fn_8015F7A0() - lbl_8063D540->_210 >= 2.5) {
                    lbl_8063D540->_20e = 0;
                    lbl_8063D540->_114 = 4;
                    lbl_8063D540->_0dc = 0x262;
                }
                break;
            case 0x262:
                if (lbl_8063D540->_114 == 0xFFFFFFFF) {
                    lbl_8063D540->fn_80115ECC(3);
                    lbl_8063D540->_0dc = 0x263;
                }
                break;
            case 0x263:
                if (!lbl_8063D540->fn_80115E3C()) {
                    lbl_8063D540->_220_12 = 0;
                    lbl_8063D540->_220_11 = 0;
                    lbl_8063D540->_0e1 = 1;
                    if (fn_80162A90(0x1DD) == 1) {
                        fn_80137448();
                        if (fn_801371A8(0x11)) {
                            fn_80162940(0x1DD, 2, TRUE);
                            fn_80162940(0x1DE, 2, TRUE);
                        }
                    }
                    lbl_8063D540->_0dc = 0x30;
                }
                break;
            // TODO States from 0x267: asked in place of the seventh submenu (state 0x5F) while variable 0x25D is 1: go
            // back to the main menu, or leave the menu
            case 0x267:
                lbl_8063D540->_220_11 = 0;
                if (!fn_8015E610()) {
                    lbl_8063D540->_0dc = 0x268;
                    lbl_8063D540->_20e = 0x5319;
                } else {
                    showMessage(0x5056, MESSAGE_Y_LOW);
                    lbl_8063D540->_114 = 2;
                    lbl_8063D540->_0dc = 0x269;
                }
                break;
            case 0x268:
                if (fn_80059A6C(0x4000000, 0, 0, 1)) {
                    showMessage(0x5056, MESSAGE_Y_LOW);
                    lbl_8063D540->_114 = 2;
                    lbl_8063D540->_0dc = 0x269;
                    lbl_8063D540->_20e = 0;
                }
                break;
            case 0x269:
                if (!fn_802502E4(0x5056)) {
                    lbl_8063D540->_20e = 0x5056;
                    lbl_8063D540->_114 = 3;
                    lbl_8063D540->_210 = fn_8015F7A0();
                    lbl_8063D540->_0dc = 0x26A;
                }
                break;
            case 0x26A:
                if (fn_8015F7A0() - lbl_8063D540->_210 >= 1.0) {
                    showLayout(LAYOUT_ANSWERS, TRUE);
                    playLayout(LAYOUT_ANSWERS, 0xA);
                    lbl_8063D540->_0dc = 0x26B;
                }
                break;
            case 0x26B:
                if (fn_80253DD0(lbl_8063D540->_084[LAYOUT_ANSWERS]) == 3) {
                    fn_800598F8(0, 0);
                    fn_800599C8(1, 0, 0, 2, 0, 0);
                    fn_800599C8(2, 0, 1, 0, 0, 0);
                    lbl_8063D540->_0dc = 0x26C;
                }
                break;
            case 0x26C: {
                u32 result = fn_80059A6C(0, 1, 0, 1);
                if (result) {
                    if (result & RESULT_PRESSED) {
                        lbl_8063D540->_120 = (u16)result;
                        switch (lbl_8063D540->_120) {
                            case 1:
                                playLayout(LAYOUT_ANSWERS, 4);
                                lbl_8063D540->_0dc = 0x26D;
                                break;
                            case 2:
                                playLayout(LAYOUT_ANSWERS, 5);
                                lbl_8063D540->_0dc = 0x26D;
                                break;
                        }
                    } else {
                        switch (result) {
                            case 1: playLayout(LAYOUT_ANSWERS, 0); break;
                            case 2: playLayout(LAYOUT_ANSWERS, 1); break;
                        }
                    }
                }
                break;
            }
            case 0x26D:
                if (fn_80253DD0(lbl_8063D540->_084[LAYOUT_ANSWERS]) == 3) {
                    playLayout(LAYOUT_ANSWERS, 9);
                    lbl_8063D540->_0dc = 0x26E;
                }
                break;
            case 0x26E:
                if (fn_80253DD0(lbl_8063D540->_084[LAYOUT_ANSWERS]) == 3) {
                    showLayout(LAYOUT_ANSWERS, FALSE);
                    lbl_8063D540->_20e = 0;
                    if (lbl_8063D540->_120 == 1) {
                        fn_80162940(0x25D, 0, TRUE);
                        lbl_8063D540->_220_12 = 0;
                        lbl_8063D540->_220_11 = 0;
                        lbl_8063D540->_0dc = 0x2B;
                        fn_80162940(VARIABLE_SCREEN, 9, TRUE);
                        showLayout(LAYOUT_BACK, FALSE);
                        showLayout(LAYOUT_TITLE, FALSE);
                        lbl_8063D540->_0dc = 0x2B;
                        lbl_8063D540->_0e1 = 4;
                    } else {
                        showMessage(0x5059, MESSAGE_Y_LOW);
                        lbl_8063D540->_114 = 2;
                        lbl_8063D540->_0dc = 0x26F;
                    }
                }
                break;
            case 0x26F:
                if (!fn_802502E4(0x5059)) {
                    lbl_8063D540->_20e = 0x5059;
                    lbl_8063D540->_114 = 4;
                    lbl_8063D540->_0dc = 0x270;
                    lbl_8063D540->_210 = fn_8015F7A0();
                }
                break;
            case 0x270:
                if (fn_8015F7A0() - lbl_8063D540->_210 >= 1.25) {
                    lbl_8063D540->_0dc = 0x271;
                }
                break;
            case 0x271:
                fn_80056458(TRUE);
                fn_80056274();
                lbl_8063D540->_0dc = 0x272;
                break;
            case 0x272:
                if (fn_800562F8()) {
                    lbl_8063F640->fn_802267A8(0x7D0);
                    lbl_8063D540->_0dc = 0;
                }
                break;
            // TODO States from 0x273: notice of something new, before the fourth submenu (Nintendo WFC)
            case 0x273:
                lbl_8063D540->_114 = 4;
                lbl_8063D540->_0dc = 0x274;
                break;
            case 0x274:
                if (lbl_8063D540->_114 == 0xFFFFFFFF) {
                    lbl_8063D540->_0dc = 0x275;
                    lbl_8063D540->_114 = 1;
                }
                break;
            case 0x275:
                fn_8015C308(0x17, reinterpret_cast<const void *>(fn_800E5224(8, -1)));
                showMessage(0x460A, MESSAGE_Y);
                lbl_8063D540->_114 = 2;
                lbl_8063D540->_0dc = 0x276;
                break;
            case 0x276:
                if (!fn_802502E4(0x460A)) {
                    lbl_8063D540->_114 = 1;
                    lbl_8063D540->_20e = 0x460C;
                    lbl_8063D540->_210 = fn_8015F7A0();
                    lbl_8063D540->_0dc = 0x277;
                    fn_8000B210(SOUND_GIFT, 0, 1.f);
                }
                break;
            case 0x277:
                if (fn_8015F7A0() - lbl_8063D540->_210 >= 2.5) {
                    lbl_8063D540->_20e = 0;
                    lbl_8063D540->_114 = 4;
                    lbl_8063D540->_0dc = 0x278;
                }
                break;
            case 0x278:
                if (lbl_8063D540->_114 == 0xFFFFFFFF) {
                    lbl_8063D540->fn_80115ECC(3);
                    lbl_8063D540->_0dc = 0x279;
                }
                break;
            case 0x279:
                if (!lbl_8063D540->fn_80115E3C()) {
                    lbl_8063D540->_220_12 = 0;
                    lbl_8063D540->_220_11 = 0;
                    lbl_8063D540->_0e1 = 1;
                    lbl_8063D540->_0dc = 0x45;
                }
                break;
            // TODO States from 0x27A: notice of something new, before the seventh submenu (save)
            case 0x27A:
                lbl_8063D540->_114 = 4;
                lbl_8063D540->_0dc = 0x27B;
                break;
            case 0x27B:
                if (lbl_8063D540->_114 == 0xFFFFFFFF) {
                    lbl_8063D540->_0dc = 0x27C;
                    lbl_8063D540->_114 = 1;
                }
                break;
            case 0x27C:
                fn_8015C308(0x17, reinterpret_cast<const void *>(fn_800E5224(8, -1)));
                showMessage(0x460A, MESSAGE_Y);
                lbl_8063D540->_114 = 2;
                lbl_8063D540->_0dc = 0x27D;
                break;
            case 0x27D:
                if (!fn_802502E4(0x460A)) {
                    lbl_8063D540->_114 = 1;
                    lbl_8063D540->_20e = 0x460C;
                    lbl_8063D540->_210 = fn_8015F7A0();
                    lbl_8063D540->_0dc = 0x27E;
                    fn_8000B210(SOUND_GIFT, 0, 1.f);
                }
                break;
            case 0x27E:
                if (fn_8015F7A0() - lbl_8063D540->_210 >= 2.5) {
                    lbl_8063D540->_20e = 0;
                    lbl_8063D540->_114 = 4;
                    lbl_8063D540->_0dc = 0x27F;
                }
                break;
            case 0x27F:
                if (lbl_8063D540->_114 == 0xFFFFFFFF) {
                    lbl_8063D540->fn_80115ECC(3);
                    lbl_8063D540->_0dc = 0x280;
                }
                break;
            case 0x280:
                if (!lbl_8063D540->fn_80115E3C()) {
                    lbl_8063D540->_220_12 = 0;
                    lbl_8063D540->_220_11 = 0;
                    lbl_8063D540->_0e1 = 3;
                    lbl_8063D540->_0dc = 0x5F;
                }
                break;
        }
    }
    if (lbl_8063D540->_110) {
        lbl_8063D540->fn_80115A38();
    }
    if (lbl_8063D540->_104) {
        lbl_8063D540->fn_80115C44();
    }
    lbl_8063D540->fn_80115FAC();
    if (lbl_8063D540->_0f0 && lbl_8063D540->_0e8) {
        // _0f8 turns to face the first object of _0f0, whose camera shows the scene. The angle stays in the turn that
        // contains reference.
        GSvec position = getPosition(lbl_8063D540->_0f0->getObject(0));
        GSvec rotation(0.f, 0.f, 0.f);
        f32 turn = 2.f * PI;
        f32 reference = 0.f;
        GSvec direction = position - rotation;
        rotation.y = wrapAngle(atan2Float(direction.x, direction.z), reference, turn);
        GSquat quat;
        GSmath::eulerToQuat(&quat, &rotation);
        GSnull **nodes = getNodes(lbl_8063D540->_0f8);
        if (nodes && nodes[0]) {
            NodeAccess::setLocalRotation(nodes[0], quat);
        }
    }
}

// TODO Second callback given to fn_80253F6C: sets the help texts of the state and of the save under the cursor.
void fn_80114790() {
    if (lbl_8063D540->_220_15) {
        s32 value;
        fn_80253E4C(lbl_8063D540->_084[LAYOUT_BACK], 8, &value);
        if (value) {
            if (lbl_8063D540->_118 == 0 && !(lbl_8063D540->_220_8)) {
                switch (lbl_8063D540->_0dc) {
                    case 0x8E:
                    case 0x8F:
                    case 0x98:
                    case 0x99:
                    case 0x9F:
                    case 0xA0:
                    case 0xA1:
                    case 0xA6:
                    case 0xA7:
                    case 0xA8:
                    case 0xA9:
                    case 0xAC:
                    case 0xC9: fn_8015C4F4(2, 0); break;
                    default:   fn_8015C4F4(2, 0x2A57); break;
                }
            } else {
                fn_8015C4F4(2, lbl_8063D540->_118);
            }
        } else if (!(lbl_8063D540->_220_4 == 1 && (lbl_8063D540->_0dc == 0x14C || lbl_8063D540->_0dc == 0x14D))) {
            if (lbl_8063D540->_220_12) {
                if (lbl_8063D540->_220_11) {
                    fn_8015C4F4(1, lbl_8063D540->_20e);
                } else {
                    fn_8015C4F4(3, lbl_8063D540->_20e);
                }
            } else {
                fn_8015C4F4(3, lbl_8063D540->_118);
            }
        }
    }
    if (lbl_8063D540->_15c != 0xFF) {
        switch (lbl_8063D540->_15c) {
            case 0:
            case 1:
            case 2:
            case 3:
                if (lbl_8063D540->_0c8[lbl_8063D540->_15c]->_0_31) {
                    fn_8015C4F4(2, 0x2F26);
                } else {
                    fn_8015C4F4(2, 0x2F25);
                }
                break;
            case 10:
            case 11:
            case 12:
            case 13:
                if (fn_8011B128(lbl_8063D540->_15c - 10)) {
                    fn_8015C4F4(2, 0x2F26);
                } else {
                    Unk8015F6E0 *save = lbl_8063D540->_0c8[lbl_8063D540->_15c - 10];
                    if (!save->_0_31) {
                        fn_8015C4F4(2, 0x2F25);
                    } else {
                        u32 messages[6] = {0x5512, 0x5513, 0x5515, 0x5514, 0x5516, 0x5512};
                        fn_8015C308(15, fn_802502F4(messages[save->_4]));
                        fn_8015C4F4(2, 0x5511);
                    }
                }
                break;
            default: fn_8015C4F4(2, 0x2A57); break;
        }
    }
    switch (lbl_8063D540->_0dc) {
        case 0x6C:  break;
        case 0x6D:
        case 0x14D:
        case 0x15D:
        case 0x228: fn_800564B8(1, fn_8015F660()); break;
    }
}

// TODO Shows or hides every object of both scenes.
void menuRootMenu::fn_80114A70(bool visible) {
    if (_0e8 != visible) {
        if (_0f0) {
            u32 count = _0f0->getObjectCount();
            for (u32 i = 0; i < count; i++) {
                fn_80114B34(_0f0->getObject(i), visible);
            }
        }
        if (_0f4) {
            u32 count = _0f4->getObjectCount();
            for (u32 i = 0; i < count; i++) {
                fn_80114B34(_0f4->getObject(i), visible);
            }
        }
        _0e8 = visible;
        _114 = 0;
    }
}

// TODO Sets or clears bit 0 of the flags of an object.
void fn_80114B34(GSobject *object, bool visible) {
    if (visible) {
        getObjectFlags(object) |= 1;
    } else {
        getObjectFlags(object) &= ~1;
    }
}

// TODO Loads the two scenes of fsys 0x70.
void menuRootMenu::fn_80114B5C() {
    GSsceneData *data = static_cast<GSsceneData *>(GScache::getCachedFile(0x70, 0x16B60400));
    if (!data) {
        return;
    }
    if (_0f0 == GShierarchyModule::sInstance->getCurrentScene() && _0f0) {
        return;
    }
    if (_0f0) {
        delete _0f0;
    }
    fn_801E34DC(data, reinterpret_cast<u32>(data));
    _0f0 = new GSscene(data);
    if (_0f0->getEnvData()) {
        GShierarchyModule::setCurrentScene(_0f0);
    }
    data = static_cast<GSsceneData *>(GScache::getCachedFile(0x70, 0x20E20400));
    if (data) {
        fn_801E34DC(data, reinterpret_cast<u32>(data));
        _0f4 = new GSscene(data);
        _0f8 = _0f4->getObject(0);
        _0f8->startAnimation(0, 1, 0.f, 1.f, false, false, false);
    }
    _0e8 = true;
    fn_80114A70(false);
    Unk80242A00 *target = static_cast<Unk80242A00 *>(GSrenderTarget::findTarget(2));
    lbl_8063D540->_0fc = reinterpret_cast<GScamera *>(target->_c);
    lbl_8063D540->_100 = 0xFF;
    lbl_8063D540->_108 = 0xFF;
    fn_80114A70(true);
    lbl_8063D540->fn_8011563C(0);
    fn_80114A70(false);
}

// TODO Deletes the two scenes and restores the camera.
void menuRootMenu::fn_80114CDC() {
    Unk80242A00 *target = static_cast<Unk80242A00 *>(GSrenderTarget::findTarget(2));
    if (lbl_8063D540->_0fc) {
        target->_c = reinterpret_cast<u32>(lbl_8063D540->_0fc);
    }
    if (_0f4) {
        delete _0f4;
        _0f4 = NULL;
        _0f8 = NULL;
    }
    if (_0f0) {
        delete _0f0;
        _0f0 = NULL;
    }
    GSsceneData *data = static_cast<GSsceneData *>(GScache::getCachedFile(0x70, 0x16B60400));
    if (data) {
        fn_801E37F0(data);
    }
    data = static_cast<GSsceneData *>(GScache::getCachedFile(0x70, 0x20E20400));
    if (data) {
        fn_801E37F0(data);
    }
}

// TODO Loads the scene of fsys 0x6F and plays its animation 1 through its camera.
void menuRootMenu::fn_80114D94() {
    GSsceneData *data = static_cast<GSsceneData *>(GScache::getCachedFile(0x6F, 0xB510400));
    if (!data) {
        return;
    }
    if (_0f0 == GShierarchyModule::sInstance->getCurrentScene() && _0f0) {
        return;
    }
    if (_0f0) {
        delete _0f0;
    }
    fn_801E34DC(data, reinterpret_cast<u32>(data));
    _0f0 = new GSscene(data);
    if (_0f0->getEnvData()) {
        GShierarchyModule::setCurrentScene(_0f0);
    }
    bool visible = true; // in a register that the loop keeps, as in fn_80114A70
    u32 count = _0f0->getObjectCount();
    for (u32 i = 0; i < count; i++) {
        fn_80114B34(_0f0->getObject(i), visible);
    }
    Unk80242A00 *target = static_cast<Unk80242A00 *>(GSrenderTarget::findTarget(2));
    lbl_8063D540->_0fc = reinterpret_cast<GScamera *>(target->_c);
    GSobject *object = _0f0->getObject(0);
    GScamera *camera = object->getCamera(0);
    if (camera) {
        target->_c = reinterpret_cast<u32>(camera);
    }
    object->startAnimation(1, 0, 0.f, 1.f, false, false, false);
    _0e8 = false;
}

// TODO Deletes the scene of fsys 0x6F and restores the camera.
void menuRootMenu::fn_80114F50() {
    Unk80242A00 *target = static_cast<Unk80242A00 *>(GSrenderTarget::findTarget(2));
    if (lbl_8063D540->_0fc) {
        target->_c = reinterpret_cast<u32>(lbl_8063D540->_0fc);
    }
    if (_0f0) {
        delete _0f0;
        _0f0 = NULL;
    }
    GSsceneData *sceneData = static_cast<GSsceneData *>(GScache::getCachedFile(0x6F, 0xB510400));
    if (sceneData) {
        fn_801E37F0(sceneData);
    }
}

// TODO Returns FALSE once a node of the first object of _0f0 has finished its animation.
BOOL menuRootMenu::fn_80114FCC() {
    GSobject *object = _0f0->getObject(0);
    u16 count = getNodeCount(object);
    for (u16 i = 0; i < count; i++) {
        GSnull *node = object->getNode(i);
        if (node && hasAnimation(node) && node->isAnimFinished()) {
            return FALSE;
        }
    }
    return TRUE;
}

// TODO Fills _12e with the available entries and counts them in _15a.
void fn_801150AC() {
    lbl_8063D540->_15d = fn_80162A90(0xE) | fn_80162A90(0xF) | fn_80162A90(0x10) | fn_80162A90(0x11) |
                         fn_80162A90(0x12) | fn_80162A90(0x13) | fn_80162A90(0x14) | fn_80162A90(0x15) |
                         fn_80162A90(0x16) | fn_80162A90(0x17);
    for (u16 i = 0; i < ARRAY_LENGTH(lbl_8063D540->_12e); i++) {
        lbl_8063D540->_12e[i] = 0xFFFF;
    }
    lbl_8063D540->_15a = 0;
    for (u32 i = 0; i < ARRAY_LENGTH(lbl_8063D540->_12e); i++) {
        switch ((u16)i) {
            case 0:
                lbl_8063D540->_12e[lbl_8063D540->_15a] = i;
                lbl_8063D540->_15a++;
                break;
            case 1:
                lbl_8063D540->_12e[lbl_8063D540->_15a] = i;
                lbl_8063D540->_15a++;
                break;
            case 2:
                if (fn_80162A90(9)) {
                    lbl_8063D540->_12e[lbl_8063D540->_15a] = i;
                    lbl_8063D540->_15a++;
                }
                break;
            case 3:
                lbl_8063D540->_12e[lbl_8063D540->_15a] = i;
                lbl_8063D540->_15a++;
                break;
            case 4:
                if (fn_800E5224(7, -1)) {
                    lbl_8063D540->_12e[lbl_8063D540->_15a] = i;
                    lbl_8063D540->_15a++;
                }
                break;
            case 5:
                if (fn_800E5224(6, -1)) {
                    lbl_8063D540->_12e[lbl_8063D540->_15a] = i;
                    lbl_8063D540->_15a++;
                }
                break;
            case 6:
                if (fn_800E5224(8, -1)) {
                    lbl_8063D540->_12e[lbl_8063D540->_15a] = i;
                    lbl_8063D540->_15a++;
                }
                break;
            case 7:
                if (fn_800E5224(9, -1)) {
                    lbl_8063D540->_12e[lbl_8063D540->_15a] = i;
                    lbl_8063D540->_15a++;
                }
                break;
            case 8:
                lbl_8063D540->_12e[lbl_8063D540->_15a] = i;
                lbl_8063D540->_15a++;
                break;
            case 9:
                lbl_8063D540->_12e[lbl_8063D540->_15a] = i;
                lbl_8063D540->_15a++;
                break;
            case 10:
                lbl_8063D540->_12e[lbl_8063D540->_15a] = i;
                lbl_8063D540->_15a++;
                break;
            case 11:
                if (fn_80164F58()) {
                    lbl_8063D540->_12e[lbl_8063D540->_15a] = i;
                    lbl_8063D540->_15a++;
                }
                break;
            case 12:
                if (fn_80162A90(0xE)) {
                    lbl_8063D540->_12e[lbl_8063D540->_15a] = i;
                    lbl_8063D540->_15a++;
                }
                break;
            case 13:
                if (fn_80162A90(0xF)) {
                    lbl_8063D540->_12e[lbl_8063D540->_15a] = i;
                    lbl_8063D540->_15a++;
                }
                break;
            case 14:
                if (fn_80162A90(0x10)) {
                    lbl_8063D540->_12e[lbl_8063D540->_15a] = i;
                    lbl_8063D540->_15a++;
                }
                break;
            case 15:
                if (fn_80162A90(0x11)) {
                    lbl_8063D540->_12e[lbl_8063D540->_15a] = i;
                    lbl_8063D540->_15a++;
                }
                break;
            case 16:
                if (fn_80162A90(0x12)) {
                    lbl_8063D540->_12e[lbl_8063D540->_15a] = i;
                    lbl_8063D540->_15a++;
                }
                break;
            case 17:
                if (fn_80162A90(0x13)) {
                    lbl_8063D540->_12e[lbl_8063D540->_15a] = i;
                    lbl_8063D540->_15a++;
                }
                break;
            case 18:
                if (fn_80162A90(0x14)) {
                    lbl_8063D540->_12e[lbl_8063D540->_15a] = i;
                    lbl_8063D540->_15a++;
                }
                break;
            case 20:
                if (fn_80162A90(0x15)) {
                    lbl_8063D540->_12e[lbl_8063D540->_15a] = i;
                    lbl_8063D540->_15a++;
                }
                break;
            case 19:
                if (fn_80162A90(0x16)) {
                    lbl_8063D540->_12e[lbl_8063D540->_15a] = i;
                    lbl_8063D540->_15a++;
                }
                break;
            case 21:
                if (fn_80162A90(0x17)) {
                    lbl_8063D540->_12e[lbl_8063D540->_15a] = i;
                    lbl_8063D540->_15a++;
                }
                break;
        }
    }
}

// Row 0: the object of each part. Row n: the animation of each object when part n is current.
/* 0x8041B6C4 */ static u16 lbl_8041B6C4[10][9] = {
    {2, 3, 4, 5, 6, 7, 8, 9, 10},
    {1, 0, 0, 0, 0, 0, 0, 0,  0},
    {0, 1, 0, 0, 0, 0, 0, 0,  0},
    {0, 0, 1, 0, 0, 0, 0, 0,  0},
    {0, 0, 0, 1, 0, 0, 0, 0,  0},
    {0, 0, 0, 0, 1, 0, 0, 0,  0},
    {0, 0, 0, 0, 0, 1, 0, 0,  0},
    {0, 0, 0, 0, 0, 0, 1, 0,  0},
    {0, 0, 0, 0, 0, 0, 0, 1,  0},
    {0, 0, 0, 0, 0, 0, 0, 0,  1},
};

// TODO Goes to the part arg0 of the scene; 0 is the one of variable 6.
void menuRootMenu::fn_8011563C(u32 arg0) {
    switch (arg0) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            if (lbl_8063D540->_108 != 1) {
                fn_80115ECC(4);
                lbl_8063D540->_108 = 1;
            }
            break;
    }
    if (lbl_8063D540->_100 == arg0) {
        return;
    }
    lbl_8063D540->_104 = true;
    lbl_8063D540->_10c = lbl_8063D540->_100;
    lbl_8063D540->_110 = 1;
    switch (arg0) {
        case 0:
            switch (fn_80162A90(VARIABLE_SCREEN)) {
                case 0:
                case 1:
                case 2:
                default: lbl_8063D540->_100 = 1; break;
                case 3:  lbl_8063D540->_100 = 2; break;
                case 4:  lbl_8063D540->_100 = 3; break;
                case 5:  lbl_8063D540->_100 = 4; break;
                case 6:  lbl_8063D540->_100 = 5; break;
                case 7:  lbl_8063D540->_100 = 6; break;
                case 8:  lbl_8063D540->_100 = 7; break;
                case 9:  lbl_8063D540->_100 = 8; break;
            }
            for (u32 i = 0; i < 9; i++) {
                GSobject *object = _0f0->getObject(lbl_8041B6C4[0][i]);
                if (i + 1 == lbl_8063D540->_100) {
                    object->startAnimation(lbl_8041B6C4[lbl_8063D540->_100][i], 1, 0.f, 1.f, false, false, false);
                } else {
                    object->startAnimation(lbl_8041B6C4[lbl_8063D540->_100][i], 0, 0.f, 0.f, false, false, false);
                }
            }
            if (fn_80162A90(VARIABLE_SCREEN) == 1) {
                fn_80115ECC(2);
                lbl_8063D540->_108 = 0;
            } else {
                fn_80115ECC(4);
                lbl_8063D540->_108 = 1;
            }
            return;
        case 1:
            if (lbl_8063D540->_100 != 0) {
                _0f0->getObject(2)->startAnimation(0, 0, 0.f, 1.f, false, false, false);
            }
            break;
        case 2: _0f0->getObject(3)->startAnimation(0, 0, 0.f, 1.f, false, false, false); break;
        case 3: _0f0->getObject(4)->startAnimation(0, 0, 0.f, 1.f, false, false, false); break;
        case 4: _0f0->getObject(5)->startAnimation(0, 0, 0.f, 1.f, false, false, false); break;
        case 5: _0f0->getObject(6)->startAnimation(0, 0, 0.f, 1.f, false, false, false); break;
        case 6: _0f0->getObject(7)->startAnimation(0, 0, 0.f, 1.f, false, false, false); break;
        case 7: _0f0->getObject(8)->startAnimation(0, 0, 0.f, 1.f, false, false, false); break;
        case 8: _0f0->getObject(9)->startAnimation(0, 0, 0.f, 1.f, false, false, false); break;
        case 9: _0f0->getObject(10)->startAnimation(0, 0, 0.f, 1.f, false, false, false); break;
    }
    lbl_8063D540->_100 = arg0;
}

// TODO Counts _110 down, then plays animation 2 of the part that is left.
void menuRootMenu::fn_80115A38() {
    lbl_8063D540->_110--;
    if (lbl_8063D540->_110 != 0) {
        return;
    }
    switch (lbl_8063D540->_10c) {
        case 0: break;
        case 1: _0f0->getObject(2)->startAnimation(2, 0, 0.f, 1.f, false, false, false); break;
        case 2: _0f0->getObject(3)->startAnimation(2, 0, 0.f, 1.f, false, false, false); break;
        case 3: _0f0->getObject(4)->startAnimation(2, 0, 0.f, 1.f, false, false, false); break;
        case 4: _0f0->getObject(5)->startAnimation(2, 0, 0.f, 1.f, false, false, false); break;
        case 5: _0f0->getObject(6)->startAnimation(2, 0, 0.f, 1.f, false, false, false); break;
        case 6: _0f0->getObject(7)->startAnimation(2, 0, 0.f, 1.f, false, false, false); break;
        case 7: _0f0->getObject(8)->startAnimation(2, 0, 0.f, 1.f, false, false, false); break;
        case 8: _0f0->getObject(9)->startAnimation(2, 0, 0.f, 1.f, false, false, false); break;
        case 9: _0f0->getObject(10)->startAnimation(2, 0, 0.f, 1.f, false, false, false); break;
    }
}

// TODO Loops animation 1 of the current part once its first animation has ended.
void menuRootMenu::fn_80115C44() {
    if (!_0f0) {
        return;
    }
    switch (lbl_8063D540->_100) {
        case 0: break;
        case 1: lbl_8063D540->fn_80115D8C(_0f0->getObject(2), 1); break;
        case 2: lbl_8063D540->fn_80115D8C(_0f0->getObject(3), 1); break;
        case 3: lbl_8063D540->fn_80115D8C(_0f0->getObject(4), 1); break;
        case 4: lbl_8063D540->fn_80115D8C(_0f0->getObject(5), 1); break;
        case 5: lbl_8063D540->fn_80115D8C(_0f0->getObject(6), 1); break;
        case 6: lbl_8063D540->fn_80115D8C(_0f0->getObject(7), 1); break;
        case 7: lbl_8063D540->fn_80115D8C(_0f0->getObject(8), 1); break;
        case 8: lbl_8063D540->fn_80115D8C(_0f0->getObject(9), 1); break;
        case 9: lbl_8063D540->fn_80115D8C(_0f0->getObject(10), 1); break;
    }
}

// TODO Loops an animation of the object once one of its nodes has finished the current one.
void menuRootMenu::fn_80115D8C(GSobject *object, u16 animId) {
    u16 count = getNodeCount(object);
    for (u16 i = 0; i < count; i++) {
        GSnull *node = object->getNode(i);
        if (node && hasAnimation(node) && node->isAnimFinished()) {
            object->startAnimation(animId, 1, 0.f, 1.f, false, false, false);
            lbl_8063D540->_104 = false;
            return;
        }
    }
}

// TODO Returns FALSE once a node of the first object of _0f0 has finished its animation.
BOOL menuRootMenu::fn_80115E3C() {
    GSobject *object = _0f0->getObject(0);
    u16 count = getNodeCount(object);
    for (u16 i = 0; i < count; i++) {
        GSnull *node = object->getNode(i);
        if (node && hasAnimation(node) && node->isAnimFinished()) {
            return FALSE;
        }
    }
    return TRUE;
}

// TODO Plays one of the animations 0 to 4 of the camera object.
void menuRootMenu::fn_80115ECC(s8 animId) {
    if (animId < 0 || animId >= 5) {
        return;
    }
    Unk80242A00 *target = static_cast<Unk80242A00 *>(GSrenderTarget::findTarget(2));
    GSobject *object = _0f0->getObject(0);
    GScamera *camera = object->getCamera(0);
    if (camera) {
        target->_c = reinterpret_cast<u32>(camera);
    }
    object->startAnimation(animId, 0, 0.f, 1.f, false, false, false);
}

// TODO Fades with the sound 0x233.
void fn_80115F6C() {
    fn_8005018C(2, 2.f);
    fn_80056458(1);
    fn_8000B170(SOUND_FADE, 0, 1.f);
}

// TODO Updates the animation of _0f8 from _114.
void menuRootMenu::fn_80115FAC() {
    switch (lbl_8063D540->_114) {
        case 0: break;
        case 1:
            lbl_8063D540->_0f8->fn_801F5364(0, 1, 0.f, 1.f, true, true, false, 0.5f, false, false);
            lbl_8063D540->_114 |= 0x80000000;
            break;
        case 2:
            lbl_8063D540->_0f8->fn_801F5364(1, 1, 0.f, 1.f, true, true, false, 0.5f, false, false);
            lbl_8063D540->_114 = 0x61;
            lbl_8063D540->_218 = fn_8015F7A0();
            break;
        case 3:
            lbl_8063D540->_0f8->fn_801F5364(2, 0, 0.f, 1.f, true, true, false, 0.5f, false, false);
            lbl_8063D540->_114 = 0x63;
            break;
        case 4:
            lbl_8063D540->_0f8->fn_801F5364(3, 0, 0.f, 1.f, true, true, false, 0.5f, false, false);
            lbl_8063D540->_114 = 0x62;
            break;
        case 0x60:
            if (fn_8015F7A0() - lbl_8063D540->_218 >= 0.5 && fn_80059A6C(0x10000000, 0, 0, 1)) {
                lbl_8063D540->_114 = 2;
            }
            break;
        case 0x61:
            if (fn_8015F7A0() - lbl_8063D540->_218 >= 4.0) {
                lbl_8063D540->_0f8->fn_801F5364(0, 1, 0.f, 1.f, true, true, false, 0.5f, false, false);
                lbl_8063D540->_114 = 0x60;
                lbl_8063D540->_218 = fn_8015F7A0();
            } else if (fn_80059A6C(0x80000000, 0, 0, 1)) {
                lbl_8063D540->_218 = fn_8015F7A0();
            }
            break;
        case 0x62:
            if (lbl_8063D540->fn_801162BC()) {
                lbl_8063D540->_0f8->fn_801F5364(0, 1, 0.f, 1.f, true, true, false, 0.5f, false, false);
                lbl_8063D540->_114 = -1;
            }
            break;
        case 0x63:
            if (lbl_8063D540->fn_801162BC()) {
                lbl_8063D540->_0f8->fn_801F5364(0, 1, 0.f, 1.f, true, true, false, 0.5f, false, false);
                lbl_8063D540->_114 = -1;
            }
            break;
    }
}

// TODO Returns whether a node of _0f8 has finished its animation.
BOOL menuRootMenu::fn_801162BC() {
    GSobject *object = lbl_8063D540->_0f8;
    u16 count = getNodeCount(object);
    for (u16 i = 0; i < count; i++) {
        GSnull *node = object->getNode(i);
        if (node && hasAnimation(node) && node->isAnimFinished()) {
            return TRUE;
        }
    }
    return FALSE;
}

// TODO Clears _220_9.
void menuRootMenu::fn_80116344() {
    lbl_8063D540->_220_9 = 0;
}

// TODO Sets _220_9.
void menuRootMenu::fn_80116358() {
    lbl_8063D540->_220_9 = 1;
}

// TODO Registers the menu as the listener of the home button.
void menuRootMenu::fn_8011636C() {
    fn_8000A72C(fn_8000A734(), reinterpret_cast<u32>(this));
}

// TODO Removes the listener.
void menuRootMenu::fn_801163A0() {
    fn_8000A72C(fn_8000A734(), 0);
}

// TODO Prepares an announcement on part 4.
void fn_801163C8() {
    fn_80118070(lbl_8063D540, FALSE);
    lbl_8063D540->fn_8011563C(4);
    lbl_8063D540->fn_80115ECC(0);
    lbl_8063D540->_220_12 = 1;
    lbl_8063D540->_220_11 = 1;
    lbl_8063D540->_20e = 0;
}

// TODO Prepares an announcement on part 8.
void fn_80116434() {
    fn_80118070(lbl_8063D540, FALSE);
    lbl_8063D540->fn_8011563C(8);
    lbl_8063D540->fn_80115ECC(0);
    lbl_8063D540->_220_12 = 1;
    lbl_8063D540->_220_11 = 0;
    lbl_8063D540->_20e = 0;
}

// TODO Prepares an announcement on part 7 and goes to state 0x281.
void fn_801164A0() {
    fn_80118070(lbl_8063D540, FALSE);
    lbl_8063D540->fn_8011563C(7);
    lbl_8063D540->fn_80115ECC(0);
    lbl_8063D540->_220_12 = 1;
    lbl_8063D540->_220_11 = 1;
    lbl_8063D540->_20e = 0;
    lbl_8063D540->_0dc = 0x281;
}

// TODO Sets the text values 14 and 15 from _585ec._0010 and _0014.
void fn_80116518() {
    u32 title = 0;
    u32 name = 0;
    switch (lbl_8063D540->_0d8->_585ec._0010) {
        case 1000: title = 0x29C6; break;
        case 1001: title = 0x29C7; break;
        case 1002: title = 0x29C8; break;
        case 1003: title = 0x29C9; break;
        case 1004: title = 0x29CA; break;
        case 1005: title = 0x29CB; break;
        case 1006: title = 0x29CC; break;
        case 1007: title = 0x29CE; break;
        case 1008: title = 0x29CD; break;
        case 1009: title = 0x29CF; break;
    }
    switch (lbl_8063D540->_0d8->_585ec._0014) {
        case 0:  name = 0x29E6; break;
        case 1:  name = 0x29E7; break;
        case 2:  name = 0x29E8; break;
        case 3:  name = 0x29E9; break;
        case 4:  name = 0x29EA; break;
        case 5:  name = 0x29EB; break;
        case 6:  name = 0x29EC; break;
        case 7:  name = 0x29ED; break;
        case 8:  name = 0x29EE; break;
        case 9:  name = 0x29EF; break;
        case 10: name = 0x29F0; break;
        case 11: name = 0x29F1; break;
        case 12: name = 0x29F2; break;
        case 13: name = 0x29F3; break;
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
        case 20: name = 0; break;
    }
    fn_8015C308(14, fn_802502F4(title));
    fn_8015C308(15, fn_802502F4(name));
}

// TODO Empty.
void fn_80116684() {}

// TODO Plays an animation of a layout.
void menuRootMenu::fn_80116688(s32 layout, u32 arg1) {
    playLayout(layout, arg1);
}

// TODO Shows or hides a layout.
void menuRootMenu::fn_801166A4(u16 layout, u32 arg1) {
    fn_80253DF0(lbl_8063D540->_084[layout], 8, arg1);
}
