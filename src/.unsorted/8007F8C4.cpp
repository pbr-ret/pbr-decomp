#include ".unsorted/8007F8C4.hpp"

#include ".unsorted/8000ADC0.hpp"
#include ".unsorted/80036F88.hpp"
#include ".unsorted/8003E03C.hpp"
#include ".unsorted/8005018C.hpp"
#include ".unsorted/800559D4.hpp"
#include ".unsorted/800598F8.hpp"
#include ".unsorted/8005A588.hpp"
#include ".unsorted/8006E554.hpp"
#include ".unsorted/8008A2D4.hpp"
#include ".unsorted/8008D8CC.hpp"
#include ".unsorted/80091268.hpp"
#include ".unsorted/80094DC0.hpp"
#include ".unsorted/8009598C.hpp"
#include ".unsorted/8009A2BC.hpp"
#include ".unsorted/800E4234.hpp"
#include ".unsorted/800F8AC4.hpp"
#include ".unsorted/8011C974.hpp"
#include ".unsorted/80131CF0.hpp"
#include ".unsorted/8014FEA8.hpp"
#include ".unsorted/8015D390.hpp"
#include ".unsorted/80162784.hpp"
#include ".unsorted/80177C24.hpp"
#include ".unsorted/80226364.hpp"
#include ".unsorted/8024052C.hpp"
#include ".unsorted/80249D38.hpp"
#include ".unsorted/80250F18.hpp"
#include ".unsorted/80253FEC.hpp"
#include ".unsorted/8038F1CC.hpp"
#include ".unsorted/8038F424.hpp"
#include "ds/pokemon.hpp"
#include "gs/GScache.hpp"
#include "gs/GSfsys.hpp"
#include "gs/GSmath.hpp"
#include "gs/GSmenuModule.hpp"
#include "gs/GSrender.hpp"
#include "gs/GSscene.hpp"
#include "gs/render/GSrenderTarget.hpp"
#include "gs/scene/GScamera.hpp"

#include <math.h>
#include <revolution/os.h>
#include <string.h>

#include "common.hpp"

extern f32 lbl_8063D988;

// The models of the trainers, and the scene that shows them.
// size: 0x1C
struct Unk8063ED68 {
    /* 0x00 */ u8 _unk00[0x8];
    /* 0x08 */ Unk80036F88 *_08[4];
    /* 0x18 */ GSscene *_18;

    Unk8063ED68();
};

// A file of the archives of the unit and its index in the array of files. The lists end with a file id of 0.
// size: 0x8
struct Unk8040D010 {
    /* 0x0 */ u32 _0;
    /* 0x4 */ u8 _4;
};

// size: 0x8
struct Unk803FB950 {
    /* 0x0 */ u32 _0; // archive
    /* 0x4 */ u32 _4; // file
};

// The buttons to select from one button with up, left, right and down. The lists end with 0xFF.
// size: 0x4
struct Unk803FB978 {
    /* 0x0 */ u8 _0;
    /* 0x1 */ u8 _1;
    /* 0x2 */ u8 _2;
    /* 0x3 */ u8 _3;
};

// How the trainer models of the two sides stand before the battle.
// size: 0x18
struct Unk803FBA48 {
    /* 0x00 */ f32 _00;
    /* 0x04 */ f32 _04;
    /* 0x08 */ f32 _08;
    /* 0x0C */ f32 _0c;
    /* 0x10 */ f32 _10;
    /* 0x14 */ s32 _14; // animation
};

// The module of the menus, with a member that GSmenuModule does not declare.
// size: >= 0x11C
class Unk80203950 : public GSmenuModule {
public:
    /* 0x118 */ GSscene *_118;
};

/* 0x8047A9B0 */ u8 lbl_8047A9B0[14];
/* 0x8047A9C0 */ static void *lbl_8047A9C0[7];
/* 0x8047A9E0 */ static void *lbl_8047A9E0[12];
/* 0x8047AA10 */ static void *lbl_8047AA10[20];
/* 0x8047AA60 */ s16 lbl_8047AA60[7];
/* 0x8047AA70 */ s16 lbl_8047AA70[12];
/* 0x8047AA88 */ s16 lbl_8047AA88[20];
/* 0x8047AAB0 */ u8 lbl_8047AAB0[20];
/* 0x8047AAC8 */ s32 lbl_8047AAC8[12];
/* 0x8047AAF8 */ u8 lbl_8047AAF8[12];
/* 0x8047AB08 */ s32 lbl_8047AB08[12];
/* 0x8047AB38 */ static Unk80058FD4 lbl_8047AB38;
/* 0x8047AB58 */ static Unk80058FD4 lbl_8047AB58;
/* 0x8047AB78 */ static Unk80058FD4 lbl_8047AB78;
/* 0x8047AB98 */ static Unk80058FD4 lbl_8047AB98;
/* 0x8047ABB8 */ Unk80058EA0_1FC lbl_8047ABB8[4];
/* 0x8047ADE8 */ Unk80058EA0_1FC lbl_8047ADE8[4];
/* 0x8047B018 */ s32 lbl_8047B018[10];
/* 0x8047B040 */ static u8 lbl_8047B040[32];
/* 0x8047B060 */ u16 lbl_8047B060[32];
/* 0x8047B0A0 */ GScolor<u8> lbl_8047B0A0[12][2];
/* 0x8047B100 */ Unk80058EA0_1FC lbl_8047B100[12];
/* 0x8047B790 */ static GSvec lbl_8047B790;
/* 0x8047B79C */ static GSvec lbl_8047B79C;

/* 0x8063ECD8 */ static void *lbl_8063ECD8[1];
/* 0x8063ECDC */ static GSsceneData *lbl_8063ECDC;
/* 0x8063ECE0 */ s16 lbl_8063ECE0[1];
/* 0x8063ECE2 */ u16 lbl_8063ECE2;
/* 0x8063ECE4 */ u16 lbl_8063ECE4;
/* 0x8063ECE8 */ u32 lbl_8063ECE8;
/* 0x8063ECEC */ u32 lbl_8063ECEC;
/* 0x8063ECF0 */ static s32 lbl_8063ECF0;
/* 0x8063ECF4 */ s32 lbl_8063ECF4;
/* 0x8063ECF8 */ s32 lbl_8063ECF8;
/* 0x8063ECFC */ u8 lbl_8063ECFC;
/* 0x8063ED00 */ static f32 lbl_8063ED00;
/* 0x8063ED04 */ s32 lbl_8063ED04;
/* 0x8063ED08 */ s32 lbl_8063ED08;
/* 0x8063ED0C */ u8 lbl_8063ED0C;
/* 0x8063ED0D */ static u8 lbl_8063ED0D;
/* 0x8063ED0E */ static u8 lbl_8063ED0E;
/* 0x8063ED0F */ static u8 lbl_8063ED0F;
/* 0x8063ED10 */ u8 lbl_8063ED10;
/* 0x8063ED11 */ u8 lbl_8063ED11;
/* 0x8063ED14 */ s32 lbl_8063ED14;
/* 0x8063ED18 */ s32 lbl_8063ED18;
/* 0x8063ED1C */ s32 lbl_8063ED1C;
/* 0x8063ED20 */ static u8 lbl_8063ED20;
/* 0x8063ED21 */ static u8 lbl_8063ED21;
/* 0x8063ED22 */ static u8 lbl_8063ED22;
/* 0x8063ED23 */ u8 lbl_8063ED23;
/* 0x8063ED24 */ u8 lbl_8063ED24;
/* 0x8063ED28 */ static s32 lbl_8063ED28;
/* 0x8063ED2C */ s32 lbl_8063ED2C;
/* 0x8063ED30 */ static u8 lbl_8063ED30;
/* 0x8063ED31 */ u8 lbl_8063ED31;
/* 0x8063ED32 */ u8 lbl_8063ED32;
/* 0x8063ED33 */ u8 lbl_8063ED33;
/* 0x8063ED34 */ s32 lbl_8063ED34;
/* 0x8063ED38 */ s32 lbl_8063ED38;
/* 0x8063ED3C */ s32 lbl_8063ED3C;
/* 0x8063ED40 */ u32 lbl_8063ED40;
/* 0x8063ED44 */ u32 lbl_8063ED44;
/* 0x8063ED48 */ u32 lbl_8063ED48;
/* 0x8063ED4C */ u32 lbl_8063ED4C;
/* 0x8063ED50 */ f32 lbl_8063ED50;
/* 0x8063ED54 */ f32 lbl_8063ED54;
/* 0x8063ED58 */ u8 lbl_8063ED58;
/* 0x8063ED5C */ s32 lbl_8063ED5C;
/* 0x8063ED60 */ s32 lbl_8063ED60;
/* 0x8063ED64 */ static u8 lbl_8063ED64[4];
/* 0x8063ED68 */ static Unk8063ED68 *lbl_8063ED68;
/* 0x8063ED6C */ static f32 lbl_8063ED6C;
/* 0x8063ED70 */ static f32 lbl_8063ED70;
/* 0x8063ED74 */ static s32 lbl_8063ED74;
/* 0x8063ED78 */ static f32 lbl_8063ED78;
/* 0x8063ED7C */ static f32 lbl_8063ED7C;
/* 0x8063ED80 */ static f32 lbl_8063ED80;
/* 0x8063ED84 */ static f32 lbl_8063ED84;
/* 0x8063ED88 */ u8 lbl_8063ED88;
/* 0x8063ED8C */ static f32 lbl_8063ED8C;
/* 0x8063ED90 */ Unk8011C974 *lbl_8063ED90;
/* 0x8063ED94 */ s32 lbl_8063ED94;
/* 0x8063ED98 */ static u8 lbl_8063ED98;
/* 0x8063ED9C */ s32 lbl_8063ED9C;
/* 0x8063EDA0 */ s32 lbl_8063EDA0;
/* 0x8063EDA8 */ u8 lbl_8063EDA8[8];
/* 0x8063EDB0 */ u8 lbl_8063EDB0[8];
/* 0x8063EDB8 */ s32 lbl_8063EDB8;
/* 0x8063EDBC */ static u8 lbl_8063EDBC;
/* 0x8063EDBD */ u8 lbl_8063EDBD;
/* 0x8063EDC0 */ static f32 lbl_8063EDC0;
/* 0x8063EDC4 */ static u8 lbl_8063EDC4;
/* 0x8063EDC8 */ GSvec2 lbl_8063EDC8;
/* 0x8063EDD0 */ static s32 lbl_8063EDD0;
/* 0x8063EDD4 */ s32 lbl_8063EDD4;
/* 0x8063EDD8 */ static u8 lbl_8063EDD8;
/* 0x8063EDD9 */ static u8 lbl_8063EDD9;
/* 0x8063EDDA */ static u8 lbl_8063EDDA;
/* 0x8063EDDC */ f32 lbl_8063EDDC;
/* 0x8063EDE0 */ u8 lbl_8063EDE0;
/* 0x8063EDE1 */ u8 lbl_8063EDE1;
/* 0x8063EDE4 */ s32 lbl_8063EDE4;
/* 0x8063EDE8 */ s32 lbl_8063EDE8;
/* 0x8063EDEC */ s32 lbl_8063EDEC;
/* 0x8063EDF0 */ s32 lbl_8063EDF0;
/* 0x8063EDF4 */ s32 lbl_8063EDF4;
/* 0x8063EDF8 */ s32 lbl_8063EDF8;
/* 0x8063EDFC */ static f32 lbl_8063EDFC;
/* 0x8063EE00 */ static f32 lbl_8063EE00;
/* 0x8063EE04 */ static f32 lbl_8063EE04;
/* 0x8063EE08 */ static f32 lbl_8063EE08;
/* 0x8063EE0C */ static f32 lbl_8063EE0C;
/* 0x8063EE10 */ static f32 lbl_8063EE10;
/* 0x8063EE14 */ static f32 lbl_8063EE14;
/* 0x8063EE18 */ static f32 lbl_8063EE18;
/* 0x8063EE1C */ static f32 lbl_8063EE1C;
/* 0x8063EE20 */ static f32 lbl_8063EE20;
/* 0x8063EE24 */ static u8 lbl_8063EE24;
/* 0x8063EE28 */ GSvec2 lbl_8063EE28;
/* 0x8063EE30 */ s16 lbl_8063EE30;
/* 0x8063EE32 */ u16 lbl_8063EE32;
/* 0x8063EE34 */ static f32 lbl_8063EE34; // field of view of the camera before the scene
/* 0x8063EE38 */ static f32 lbl_8063EE38; // aspect ratio of the camera before the scene
/* 0x8063EE3C */ u8 lbl_8063EE3C;

/* 0x8040CFF8 */ u32 lbl_8040CFF8[5] = {1230, 1232, 1234, 1231, 1233};
/* 0x8040D010 */ static Unk8040D010 lbl_8040D010[11] = {
    {0x1CF41A00, 11},
    {0x0BC81A00,  0},
    {0x1CD81A00, 10},
    {0x12CB1A00,  1},
    {0x12CC1A00,  2},
    {0x163B1A00,  3},
    {0x163C1A00,  4},
    {0x163D1A00,  5},
    {0x19941A00,  6},
    {0x23541A00,  9},
    {         0,  0},
};
/* 0x8040D068 */ static Unk8040D010 lbl_8040D068[3] = {
    {0x163B1A00, 8},
    {0x163D1A00, 7},
    {         0, 0},
};
/* 0x8040D080 */ static Unk8040D010 lbl_8040D080[17] = {
    {0x1AB51A00,  0},
    {0x1BD21A00,  1},
    {0x0BCC1A00,  2},
    {0x122C1A00,  3},
    {0x16791A00,  5},
    {0x1BF91A00,  6},
    {0x1BFA1A00,  7},
    {0x274D1A00, 12},
    {0x1C0D1A00,  8},
    {0x23531A00,  9},
    {0x0BCA1A00, 10},
    {0x276E1A00, 17},
    {0x27831A00, 18},
    {0x1CF51A00, 11},
    {0x21331A00, 13},
    {0x27BC1A00, 19},
    {         0,  0},
};
/* 0x8040D108 */ static Unk8040D010 lbl_8040D108[3] = {
    {0x274D1A00, 14},
    {0x122C1A00, 16},
    {         0,  0},
};

// TODO Name: sets the field of view of a camera in perspective.
static inline void fn_8007FA58Inline1(GScamera *camera, f32 fieldOfView) {
    if ((camera->_104 & CAMERA_PROJECTION_MASK) == GS_CAMERA_PERSPECTIVE) {
        camera->_168 = fieldOfView;
        camera->_104 |= CAMERA_FLAG_PROJECTION_DIRTY;
    }
}

// TODO Name: sets the aspect ratio of a camera in perspective.
static inline void fn_8007FA58Inline2(GScamera *camera, f32 aspectRatio) {
    if ((camera->_104 & CAMERA_PROJECTION_MASK) == GS_CAMERA_PERSPECTIVE) {
        camera->_16c = aspectRatio;
        camera->_104 |= CAMERA_FLAG_PROJECTION_DIRTY;
    }
}

// TODO Name: the field of view of a camera, or 0 when it is not in perspective.
static inline f32 fn_8007FA58Inline3(GScamera *camera) {
    if ((camera->_104 & CAMERA_PROJECTION_MASK) == GS_CAMERA_PERSPECTIVE) {
        return camera->_168;
    }
    return 0.0f;
}

// TODO Name: the aspect ratio of a camera.
static inline f32 fn_8007FA58Inline4(GScamera *camera) {
    if ((camera->_104 & CAMERA_PROJECTION_MASK) == GS_CAMERA_PERSPECTIVE) {
        return camera->_16c;
    }
    return fabsf(camera->_174 - camera->_170) / fabsf(camera->_16c - camera->_168);
}

// TODO Name: converts a number of frames at 60 Hz to the refresh rate of the screen.
static inline s32 getFrameCount(f32 frames) {
    return static_cast<s32>(0.5f + frames * lbl_8063D988);
}

static inline u16 random(u32 *seed) {
    *seed = *seed * 0x343FD + 0x269EC3;
    return *seed >> 16;
}

static inline u32 random32(u32 *seed) {
    u32 low = random(seed);
    u32 high = random(seed);
    return (high << 16) | low;
}

// TODO Name: loads the scene of the two models, and gives it to lbl_8063ED68.
static inline void fn_80080B58Inline() {
    if (!lbl_8063ED68->_18) {
        GSsceneData *sceneData = static_cast<GSsceneData *>(fn_80055D98(1007, 0x27510000));
        lbl_8063ECDC = sceneData;
        fn_801E34DC(sceneData, reinterpret_cast<u32>(sceneData));
        lbl_8063ED68->_18 = new GSscene(sceneData);
    }
}

inline Unk8063ED68::Unk8063ED68() {
    lbl_8047B790.x = 0.0f;
    lbl_8047B790.y = 13.0f;
    lbl_8047B790.z = 16.0f;
    lbl_8047B79C.x = 0.0f;
    lbl_8047B79C.y = 13.0f;
    lbl_8047B79C.z = 0.0f;
    lbl_8063EE34 = 40.0f;
    lbl_8063EE38 = 1.28f;
    lbl_8063ED88 = 0;
    _18 = NULL;
    memset(_08, 0, sizeof(_08));
}

// TODO Name: gives to fn_800599C8 the buttons that fn_8008BFAC selects.
static inline void fn_800834E0Inline(int id, u16 up, u16 left, u16 right, u16 down) {
    fn_800599C8(id, up, left, right, down, 0);
}

// TODO Name: argument arg1 (level rule) of Battle::fn_8017AC3C for a level rule _009a: 1 is 30 Open, 2 is 50 All, 4 is
// 5 Max.
s32 fn_8007F8C4(u16 arg0) {
    switch (arg0) {
        case 1:  return 1;
        case 2:  return 2;
        case 4:  return 6;
        case 3:
        default: return 1;
    }
}

// TODO Name: puts the pictures of the two Battle Passes (fn_800E71B0) out of the screen.
void fn_8007F90C() {
    f32 width;
    f32 leftStart;
    f32 offset = 300.0f;
    f32 top = 164.0f;
    f32 left = 44.0f;
    f32 right = 364.0f;
    width = 234.0f;
    lbl_8063ED8C = offset;
    leftStart = left - offset;
    lbl_8047AB58._00[0] = leftStart;
    lbl_8047AB58._00[1] = width + left - offset;
    lbl_8047AB58._00[2] = width + left - offset;
    lbl_8047AB58._00[3] = leftStart;
    lbl_8047AB58._10[0] = top;
    lbl_8047AB58._10[1] = top;
    lbl_8047AB58._10[2] = 148.0f + top;
    lbl_8047AB58._10[3] = 148.0f + top;
    f32 rightEnd = width + right;
    lbl_8047AB38._00[0] = right + offset;
    lbl_8047AB38._00[1] = rightEnd + offset;
    lbl_8047AB38._00[2] = rightEnd + offset;
    lbl_8047AB38._00[3] = right + offset;
    lbl_8047AB38._10[0] = top;
    lbl_8047AB38._10[1] = top;
    lbl_8047AB38._10[2] = 148.0f + top;
    lbl_8047AB38._10[3] = 148.0f + top;
    fn_800E71B0(0, lbl_8047AB58);
    fn_800E71B0(1, lbl_8047AB38);
}

// TODO Name: resets the variables of the scene and its camera.
void fn_8007FA58() {
    lbl_8063ED90 = fn_8011C974();
    memset(lbl_8047A9C0, 0, sizeof(lbl_8047A9C0));
    memset(lbl_8047A9E0, 0, sizeof(lbl_8047A9E0));
    memset(lbl_8047AA10, 0, sizeof(lbl_8047AA10));
    lbl_8063ECDC = NULL;
    memset(lbl_8047AA60, -1, sizeof(lbl_8047AA60));
    memset(lbl_8047AA70, -1, sizeof(lbl_8047AA70));
    memset(lbl_8047AA88, -1, sizeof(lbl_8047AA88));
    memset(lbl_8063ED64, 0, sizeof(lbl_8063ED64));
    memset(lbl_8047A9B0, 1, sizeof(lbl_8047A9B0));
    memset(lbl_8047B040, 0, 10);
    memset(lbl_8047AB08, 0, sizeof(lbl_8047AB08));
    memset(lbl_8047AAB0, 0, sizeof(lbl_8047AAB0));
    lbl_8063EDDC = 0.0f;
    lbl_8063EDC4 = 0;
    lbl_8063EDB8 = 1;
    lbl_8063EDD0 = 0;
    lbl_8063EDD4 = 0;
    lbl_8063EDD8 = 0;
    lbl_8063EDD9 = 0;
    lbl_8063EDDA = 0;
    lbl_8047A9B0[1] = 0;
    lbl_8047A9B0[2] = 1;
    lbl_8047A9B0[3] = 0;
    lbl_8047A9B0[4] = 0;
    lbl_8047A9B0[5] = 1;
    lbl_8047A9B0[6] = 0;
    lbl_8047A9B0[7] = 1;
    lbl_8047A9B0[8] = 1;
    lbl_8047A9B0[9] = 0;
    lbl_8047A9B0[10] = 1;
    lbl_8047A9B0[11] = 0;
    lbl_8047A9B0[12] = 0;
    lbl_8063EDFC = 0.0f;
    lbl_8063EE00 = 0.0f;
    lbl_8063EE04 = 0.0f;
    lbl_8063EE08 = 0.0f;
    lbl_8063EE0C = 0.0f;
    lbl_8063EE10 = 0.0f;
    lbl_8063EE14 = 0.0f;
    lbl_8063EE18 = 0.0f;
    lbl_8063EE1C = 0.0f;
    lbl_8063EE20 = 1.0f;
    lbl_8063EE24 = 1;
    lbl_8063ECE2 = 0;
    lbl_8063ECE4 = 0;
    lbl_8063ECEC = 1;
    lbl_8063ECF0 = 1;
    lbl_8063ED04 = getFrameCount(30.0f);
    lbl_8063ED0C = 1;
    lbl_8063ED0D = 1;
    lbl_8063ED0F = 1;
    lbl_8063ED10 = 1;
    lbl_8063ED11 = 1;
    lbl_8063ED98 = 0;
    lbl_8063ED20 = 0;
    lbl_8063ED21 = 0;
    lbl_8063ED22 = 0;
    lbl_8063ED23 = 0;
    lbl_8063ED24 = 0;
    lbl_8063ED2C = getFrameCount(30.0f);
    lbl_8063ED30 = 1;
    lbl_8063ED31 = 0;
    lbl_8063ED32 = 0;
    lbl_8063ED33 = 1;
    lbl_8063EDBD = 0;
    lbl_8063ED9C = 0;
    lbl_8063EDA0 = 0;
    lbl_8063EDE1 = 0;
    lbl_8063EDBC = 0;
    lbl_8063ED18 = 0;
    lbl_8063ED1C = 0;
    lbl_8063ED40 = 0;
    lbl_8063ED44 = 0;
    memset(lbl_8047AAF8, 0, sizeof(lbl_8047AAF8));
    lbl_8063ED50 = 0.0f;
    lbl_8063ED58 = 0;
    lbl_8063ED5C = 0;
    lbl_8063ED60 = 0;
    lbl_8063ED34 = 0;
    lbl_8063ED6C = 10.0f;
    lbl_8063ED70 = -10.0f;
    lbl_8063ED74 = getFrameCount(30.0f);
    lbl_8063ED78 = 0.0f;
    lbl_8063ED7C = 0.0f;
    lbl_8063ED80 = 0.0f;
    lbl_8063ED84 = 0.0f;
    memset(lbl_8063EDA8, 0, sizeof(lbl_8063EDA8));
    memset(lbl_8063EDB0, 0, sizeof(lbl_8063EDB0));
    if (!lbl_8063ED68) {
        lbl_8063ED68 = new Unk8063ED68();
    }
    Unk80242A00 *target = static_cast<Unk80242A00 *>(GSrenderTarget::findTarget(4));
    GScamera *camera = reinterpret_cast<GScamera *>(target->_c);
    if (camera) {
        GSvec eye(0.0f, 13.0f, 16.0f);
        GSvec lookAt(0.0f, 13.0f, 0.0f);
        lbl_8047B790 = camera->_1ac;
        lbl_8047B79C = camera->_1c4;
        lbl_8063EE34 = fn_8007FA58Inline3(camera);
        lbl_8063EE38 = fn_8007FA58Inline4(camera);
        camera->setLookAt(eye, GSmath::sYAxis, lookAt);
        fn_8007FA58Inline1(camera, 40.0f);
        fn_8007FA58Inline2(camera, 1.28f);
    }
    lbl_8063EDC0 = 0.0f;
    memset(lbl_8047B018, 0, sizeof(lbl_8047B018));
    lbl_8063ED90 = fn_8011C974();
    fn_800576B0();
    lbl_8047B060[0] = 0;
}

// TODO Name: loads the files that every state of the scene needs.
void fn_8007FF20() {
    GSfsys::loadFsys(lbl_8040CFF8[fn_80058B10(false)]);
    GSfsys::loadFsys(1007);
    lbl_8047A9C0[0] = fn_80055D98(14, 0x19A51A00);
    lbl_8047A9C0[1] = fn_80055D98(14, 0x044B1A00);
    lbl_8047A9C0[2] = fn_80055D98(14, 0x044E1A00);
    lbl_8047A9C0[3] = fn_80055D98(14, 0x044C1A00);
    lbl_8047A9C0[4] = fn_80055D98(14, 0x04501A00);
    lbl_8047A9C0[5] = fn_80055D98(14, 0x206E1A00);
    lbl_8047A9C0[6] = fn_80055D98(14, 0x1D571A00);
}

// TODO Name: loads the files of the states before the battles.
void fn_8007FFFC() {
    /* 0x8063EE40 */ static const Unk8040D010 *lbl_8063EE40;
    GSfsys::loadFsys(1034);
    for (lbl_8063EE40 = lbl_8040D010; lbl_8063EE40->_0 != 0; lbl_8063EE40++) {
        lbl_8047A9E0[lbl_8063EE40->_4] = GScache::getCachedFile(1034, lbl_8063EE40->_0);
    }
    u32 copyId = 0x2100;
    for (lbl_8063EE40 = lbl_8040D068; lbl_8063EE40->_0 != 0; lbl_8063EE40++) {
        if (GScache::copyCacheEntry(1034, lbl_8063EE40->_0, gUnkHeap2, 1034, copyId, NULL)) {
            lbl_8047A9E0[lbl_8063EE40->_4] = GScache::getCachedFile(1034, copyId);
        }
        copyId++;
    }
}

// TODO Name: loads the files of the states between the battles.
void fn_800800E8() {
    /* 0x8063EE44 */ static const Unk8040D010 *lbl_8063EE44;
    GSfsys::loadFsys(1035);
    for (lbl_8063EE44 = lbl_8040D080; lbl_8063EE44->_0 != 0; lbl_8063EE44++) {
        lbl_8047AA10[lbl_8063EE44->_4] = GScache::getCachedFile(1035, lbl_8063EE44->_0);
    }
    u32 copyId = 0x2000;
    for (lbl_8063EE44 = lbl_8040D108; lbl_8063EE44->_0 != 0; lbl_8063EE44++) {
        if (GScache::copyCacheEntry(1035, lbl_8063EE44->_0, gUnkHeap2, 1035, copyId, NULL)) {
            lbl_8047AA10[lbl_8063EE44->_4] = GScache::getCachedFile(1035, copyId);
        }
        copyId++;
    }
}

// TODO Name: gets the file of the layout lbl_8063ECD8 and frees its archive.
static inline void fn_800801D4Inline(const Unk803FB950 &file, u32 fsysId) {
    lbl_8063ECD8[0] = fn_80055D98(file._0, file._4);
    GSfsys::fn_80249890(fsysId);
    GScache::freeFsysCacheEntries(file._0);
}

// TODO Name: loads the layout lbl_8063ECD8 for the language.
void fn_800801D4() {
    // One file for each value of fn_80058BA4.
    Unk803FB950 files[5] = {
        {1032, 0x27971A00},
        {1043, 0x2BAB1A00},
        {1044, 0x2BAC1A00},
        {1042, 0x2BAA1A00},
        {1041, 0x2BA91A00},
    };
    u8 language = fn_80058BA4();
    u32 fsysId = files[language]._0;
    GSfsys::loadFsys(fsysId);
    fn_800801D4Inline(files[language], fsysId);
}

// TODO Name: opens the layouts of the states before the battles.
void fn_8008029C() {
    lbl_8047AA70[11] = fn_80253C38(lbl_8047A9E0[11], NULL, fn_80091440, fn_8008E4F0, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8047AA60[6] = fn_80253C38(lbl_8047A9C0[6], NULL, fn_80094800, fn_80090BC0, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8047AA70[2] = fn_80253C38(lbl_8047A9E0[2], NULL, NULL, NULL, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8047AA60[5] = fn_80253C38(lbl_8047A9C0[5], NULL, fn_80094794, fn_80090B94, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8047AA70[9] = fn_80253C38(lbl_8047A9E0[9], NULL, fn_80095858, fn_800958CC, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8047AA70[0] = fn_80253C38(lbl_8047A9E0[0], NULL, fn_80091268, fn_8008D8CC, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8047AA70[1] = fn_80253C38(lbl_8047A9E0[1], NULL, fn_80091444, fn_8008E4F4, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8047AA70[3] = fn_80253C38(lbl_8047A9E0[3], NULL, fn_80095598, fn_800956F0, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8047AA70[8] = fn_80253C38(lbl_8047A9E0[8], NULL, NULL, NULL, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8047AA70[4] = fn_80253C38(lbl_8047A9E0[4], NULL, fn_800916B8, fn_8008E7A8, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8047AA70[5] = fn_80253C38(lbl_8047A9E0[5], NULL, fn_8009187C, fn_8008E8A8, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8047AA70[6] = fn_80253C38(lbl_8047A9E0[6], NULL, fn_80091880, fn_8008EB48, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8047AA70[7] = fn_80253C38(lbl_8047A9E0[7], NULL, fn_80091A38, fn_8008ED70, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8047AA70[10] = fn_80253C38(lbl_8047A9E0[10], NULL, fn_80091294, fn_8008E3DC, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8047AA60[1] = fn_80253C38(lbl_8047A9C0[1], NULL, fn_800945EC, fn_80090AA0, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8047AA60[0] = fn_80253C38(lbl_8047A9C0[0], NULL, fn_800947FC, fn_80090878, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8047AA60[2] = fn_80253C38(lbl_8047A9C0[2], NULL, NULL, fn_800906C8, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8047AA60[3] = fn_80253C38(lbl_8047A9C0[3], NULL, NULL, fn_800907A0, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8047AA60[4] = fn_80253C38(lbl_8047A9C0[4], NULL, fn_80094804, fn_80090588, 0xFFFFFFFF, 0, TRUE, 0);
}

// TODO Name: opens the layouts of the states between the battles.
void fn_80080658() {
    lbl_8047AA60[5] = fn_80253C38(lbl_8047A9C0[5], NULL, fn_80094794, fn_80090B94, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8047AA88[0] = fn_80253C38(lbl_8047AA10[0], NULL, fn_80091AB4, fn_8008EFEC, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8047AA88[1] = fn_80253C38(lbl_8047AA10[1], NULL, fn_80091CC8, fn_8008F50C, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8047AA88[2] = fn_80253C38(lbl_8047AA10[2], NULL, fn_80094028, fn_800904C0, 0xFFFFFFFF, 0, TRUE, 0);
    fn_80253DF0(lbl_8047AA88[2], 9, 2);
    lbl_8047AA88[9] = fn_80253C38(lbl_8047AA10[9], NULL, fn_80094948, fn_80090628, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8047AA88[3] = fn_80253C38(lbl_8047AA10[3], NULL, fn_80098818, fn_800990DC, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8047AA88[5] = fn_80253C38(lbl_8047AA10[5], NULL, fn_80098BEC, fn_80099658, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8047AA88[6] = fn_80253C38(lbl_8047AA10[6], NULL, fn_80092930, fn_8008F644, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8047AA88[7] = fn_80253C38(lbl_8047AA10[7], NULL, fn_800930FC, fn_8008FA68, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8047AA88[11] = fn_80253C38(lbl_8047AA10[11], NULL, fn_8009B6B4, fn_8009BC1C, 0xFFFFFFFF, 0, TRUE, 0);
    fn_80253E10(lbl_8047AA88[11], 4, 6.0f);
    lbl_8047AA88[12] = fn_80253C38(lbl_8047AA10[12], NULL, fn_800933F8, fn_8008FE48, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8047AA88[14] = fn_80253C38(lbl_8047AA10[14], NULL, fn_800935AC, NULL, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8047AA88[8] = fn_80253C38(lbl_8047AA10[8], NULL, fn_80093658, fn_8008FF00, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8047AA88[10] = fn_80253C38(lbl_8047AA10[10], NULL, fn_80097E74, fn_80098D88, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8047AA88[16] = fn_80253C38(lbl_8047AA10[16], NULL, fn_80098318, fn_80098F3C, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8047AA88[17] = fn_80253C38(lbl_8047AA10[17], NULL, NULL, fn_80098F40, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8047AA88[18] = fn_80253C38(lbl_8047AA10[18], NULL, fn_8009868C, fn_80098FD8, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8063ECE0[0] = fn_80253C38(lbl_8063ECD8[0], NULL, fn_800986EC, fn_80099044, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8047AA88[13] = fn_80253C38(lbl_8047AA10[13], NULL, fn_800937C0, fn_80090340, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8047AA88[19] = fn_80253C38(lbl_8047AA10[19], NULL, NULL, fn_8009A1C4, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8047AA60[0] = fn_80253C38(lbl_8047A9C0[0], NULL, fn_800947FC, fn_80090878, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8047AA60[1] = fn_80253C38(lbl_8047A9C0[1], NULL, fn_800945EC, fn_80090AA0, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8047AA60[2] = fn_80253C38(lbl_8047A9C0[2], NULL, NULL, fn_800906C8, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8047AA60[3] = fn_80253C38(lbl_8047A9C0[3], NULL, NULL, fn_800907A0, 0xFFFFFFFF, 0, TRUE, 0);
    lbl_8047AA60[4] = fn_80253C38(lbl_8047A9C0[4], NULL, fn_80094804, fn_80090588, 0xFFFFFFFF, 0, TRUE, 0);
}

// TODO Name: first step of the scene, that loads its files and opens its layouts.
void fn_80080B58() {
    if (!fn_80162A90(55)) {
        fn_8007FA58();
        fn_8007FF20();
        fn_8007FFFC();
        fn_8008029C();
    }
    if (fn_80162A90(55) == 1) {
        fn_8007FA58();
        fn_8007FF20();
        fn_8007FFFC();
        fn_8008029C();
    }
    if (fn_80162A90(55) == 3) {
        fn_8007FA58();
        switch (lbl_8063ED90->_0010) {
            case 1000:
                if (fn_80162A90(639)) {
                    lbl_8063ECE2 = 53;
                } else {
                    lbl_8063ECE2 = 113;
                }
                break;
            case 1004: lbl_8063ECE2 = 93; break;
            case 1006: lbl_8063ECE2 = 144; break;
            case 1007:
                if (fn_80162A90(57) && lbl_8063ED90->_0016 > 1) {
                    lbl_8063ECE2 = 55;
                } else {
                    lbl_8063ECE2 = 113;
                }
                break;
            default: lbl_8063ECE2 = 113; break;
        }
        lbl_8063ED90 = fn_8011C974();
        fn_8007FF20();
        fn_800800E8();
        fn_800801D4();
        fn_80080658();
        fn_80080B58Inline();
    }
    if (fn_80162A90(55) == 2) {
        fn_8007FA58();
        fn_8007FF20();
        fn_800800E8();
        fn_800801D4();
        fn_80080658();
        fn_80080B58Inline();
    }
}

// TODO Name: frees the models and puts the camera back.
void fn_80080D90() {
    if (!lbl_8063ED68) {
        return;
    }
    if (lbl_8063ED68->_18) {
        delete lbl_8063ED68->_18;
        lbl_8063ED68->_18 = NULL;
    }
    static_cast<Unk80203950 *>(GSmenuModule::getInstance())->_118 = NULL;
    Unk80036F88 *model;
    for (s32 i = 0; i < 4; i++) {
        model = lbl_8063ED68->_08[i];
        if (model) {
            fn_8003E238(fn_8003E15C(), model);
            lbl_8063ED68->_08[i] = NULL;
        }
    }
    Unk80242A00 *target = static_cast<Unk80242A00 *>(GSrenderTarget::findTarget(4));
    GScamera *camera = reinterpret_cast<GScamera *>(target->_c);
    if (camera) {
        camera->setLookAt(lbl_8047B790, GSmath::sYAxis, lbl_8047B79C);
        fn_8007FA58Inline1(camera, lbl_8063EE34);
        fn_8007FA58Inline2(camera, lbl_8063EE38);
    }
}

// TODO Name: last step of the scene, that closes its layouts and frees its files.
void fn_80080F0C() {
    if (!fn_80162A90(55) || fn_80162A90(55) == 1) {
        for (s32 i = 0; i < 7; i++) {
            fn_80253CCC(lbl_8047AA60[i]);
            lbl_8047AA60[i] = -1;
        }
        for (s32 i = 0; i < 12; i++) {
            fn_80253CCC(lbl_8047AA70[i]);
            lbl_8047AA70[i] = -1;
        }
        for (s32 i = 0; i < 7; i++) {
            fn_80055E30(lbl_8047A9C0[i]);
            lbl_8047A9C0[i] = NULL;
        }
        for (s32 i = 0; i < 12; i++) {
            lbl_8047A9E0[i] = NULL;
        }
        memset(lbl_8047A9E0, 0, sizeof(lbl_8047A9E0));
        GSfsys::fn_80249890(1034);
        GScache::freeFsysCacheEntries(1034);
        lbl_8063ECE2 = 0;
        fn_80253F54(NULL, NULL);
        GSfsys::fn_80249890(1007);
        GScache::freeFsysCacheEntries(1007);
        GSfsys::fn_80249890(lbl_8040CFF8[fn_80058B10(false)]);
        GScache::freeFsysCacheEntries(lbl_8040CFF8[fn_80058B10(false)]);
        if (lbl_8063ED68) {
            delete lbl_8063ED68;
        }
        lbl_8063ED68 = NULL;
    }
    if (fn_80162A90(55) == 2 || fn_80162A90(55) == 3) {
        for (s32 i = 0; i < 6; i++) {
            fn_80253CCC(lbl_8047AA60[i]);
            lbl_8047AA60[i] = -1;
        }
        for (s32 i = 0; i < 20; i++) {
            fn_80253CCC(lbl_8047AA88[i]);
            lbl_8047AA88[i] = -1;
        }
        for (s32 i = 0; i < 1; i++) {
            fn_80253CCC(lbl_8063ECE0[i]);
            lbl_8063ECE0[i] = -1;
        }
        for (s32 i = 0; i < 7; i++) {
            fn_80055E30(lbl_8047A9C0[i]);
            lbl_8047A9C0[i] = NULL;
        }
        for (s32 i = 0; i < 20; i++) {
            lbl_8047AA10[i] = NULL;
        }
        GSfsys::fn_80249890(1035);
        GScache::freeFsysCacheEntries(1035);
        for (s32 i = 0; i < 1; i++) {
            fn_80055E30(lbl_8063ECD8[i]);
            lbl_8063ECD8[i] = NULL;
        }
        if (lbl_8063ECDC) {
            fn_801E37F0(lbl_8063ECDC);
            delete lbl_8063ED68->_18;
            fn_80055E30(lbl_8063ECDC);
            lbl_8063ECDC = NULL;
        }
        lbl_8063ECE2 = 0;
        fn_80253F54(NULL, NULL);
        GSfsys::fn_80249890(1007);
        GScache::freeFsysCacheEntries(1007);
        GSfsys::fn_80249890(lbl_8040CFF8[fn_80058B10(false)]);
        GScache::freeFsysCacheEntries(lbl_8040CFF8[fn_80058B10(false)]);
        if (lbl_8063ED68) {
            delete lbl_8063ED68;
        }
        lbl_8063ED68 = NULL;
    }
}

// TODO Name: second step of the scene, that starts the states.
void fn_80081268() {
    GSrenderTarget::findTarget(4);
    if (!fn_80162A90(55)) {
        lbl_8063ECE2 = 1;
    }
    if (fn_80162A90(55) == 1) {
        if (fn_80162A90(6) == 13) {
            fn_800563EC(33, FALSE);
            lbl_8063ECE2 = 36;
            fn_80162940(6, 5, TRUE);
        } else {
            lbl_8063ECE2 = 31;
        }
    }
    fn_80253F54(fn_800834E0, fn_80089BE8);
}

// TODO Name: update of the scene outside the drawing, for the states that load files.
// TODO Does not match yet: mHomeMenuActive is loaded twice, because GSvideo::_unkCondition1 is not const (0x1858 bytes
// instead of 0x1850).
void fn_80081308() {
    if (GSrender::sInstance->getHomeMenuActive() || GSrender::sInstance->_unkCondition1()) {
        return;
    }
    if (!fn_80162A90(55) && !lbl_8047B040[0]) {
        lbl_8047B040[0] = 1;
    }
    if (fn_80162A90(55) == 1 && !lbl_8047B040[1]) {
        lbl_8047B040[1] = 1;
    }
    if (fn_80162A90(55) == 2 && !lbl_8047B040[2]) {
        lbl_8047B040[2] = 1;
        switch (lbl_8063ED90->_0010) {
            case 1000:
                if (fn_80162A90(639)) {
                    lbl_8063ECE2 = 53;
                } else {
                    lbl_8063ECE2 = 113;
                }
                break;
            case 1004: lbl_8063ECE2 = 149; break;
            case 1006: lbl_8063ECE2 = 150; break;
            default:   lbl_8063ECE2 = 113; break;
        }
        lbl_8063ED64[0] = fn_800E64BC(0);
        lbl_8063ED90->_3bac[0] = *fn_800E5AD0(lbl_8063ED64[0]);
        switch (lbl_8063ECE2) {
            case 115:
                fn_8011C99C(1, &lbl_8063ED90->_3bac[0]);
                if (fn_80162A90(609) != 2) {
                    Battle *battle = new Battle();
                    fn_8005983C(0);
                    GSfsys::loadFsys(1015);
                    GSfsys::loadFsys(200);
                    battle->fn_8017AB4C(fn_8008A5D4(),
                                        fn_8007F8C4(lbl_8063ED90->_009a),
                                        lbl_8063ED90->_0008,
                                        0,
                                        lbl_8063ED90->_0016 - 1,
                                        lbl_8063ED90);
                    GScache::freeFsysCacheEntries(200);
                    GSfsys::fn_80249890(200);
                    GScache::freeFsysCacheEntries(1015);
                    GSfsys::fn_80249890(1015);
                    fn_80059884(0);
                    delete battle;
                }
                fn_80089C24(lbl_8063ED90->_3bac[0]._000._020._0, 0);
                fn_80089C24(lbl_8063ED90->_4984[0]._000._020._0, 1);
                fn_8011C99C(2, &lbl_8063ED90->_4984[0]);
                fn_800E64E0();
                fn_800E69A4(0, 0, TRUE, 0);
                fn_800E69A4(1, 0, TRUE, fn_8008B344());
                lbl_8063ECE2 = 117;
                break;
            case 120:
                fn_80080D90();
                lbl_8063ECE2 = 121;
                break;
            case 149: {
                lbl_8063ED90->_1ffc[0] = lbl_8063ED90->_3bac[0];
                Battle *battle = new Battle();
                fn_8005983C(0);
                GSfsys::loadFsys(1015);
                GSfsys::loadFsys(200);
                for (s32 i = 1; i < 16; i++) {
                    battle->fn_8017AC3C(fn_8008A5D4(),
                                        fn_8007F8C4(lbl_8063ED90->_009a),
                                        lbl_8063ED90->_0008,
                                        0,
                                        i - 1,
                                        FALSE,
                                        lbl_8063ED90);
                    memcpy(&lbl_8063ED90->_6c0c[i], &lbl_8063ED90->_4984[0], sizeof(Unk80058EA0));
                    Unk8011C974 *settings = lbl_8063ED90;
                    settings->_0158[i]._0 = settings->_0118._00[0];
                    settings->_0158[i]._2 = settings->_0118._00[1];
                    settings->_0158[i]._4[0] = settings->_0118._04[0];
                    settings->_0158[i]._4[1] = settings->_0118._04[1];
                    settings->_0158[i]._4[2] = settings->_0118._04[2];
                    settings->_0158[i]._4[3] = settings->_0118._04[3];
                    settings->_0158[i]._8[0] = settings->_0118._08[0];
                    settings->_0158[i]._8[1] = settings->_0118._08[1];
                    settings->_0158[i]._8[2] = settings->_0118._08[2];
                    settings->_0158[i]._8[3] = settings->_0118._08[3];
                    lbl_8063ED90->_0158[i]._c = lbl_8063ED90->_0118._0c;
                }
                GScache::freeFsysCacheEntries(200);
                GSfsys::fn_80249890(200);
                GScache::freeFsysCacheEntries(1015);
                GSfsys::fn_80249890(1015);
                fn_80059884(0);
                delete battle;
                lbl_8063EDE0 = 0;
                lbl_8063ED90->_6c0c[0] = lbl_8063ED90->_1ffc[0];
                lbl_8063ED90->_3bac[0] = lbl_8063ED90->_1ffc[0];
                lbl_8063ECE2 = 93;
                break;
            }
            case 150: {
                lbl_8063ED90->_1ffc[0] = lbl_8063ED90->_3bac[0];
                Battle *battle = new Battle();
                fn_8005983C(0);
                GSfsys::loadFsys(1015);
                GSfsys::loadFsys(200);
                for (s32 i = 0; i < 6; i++) {
                    battle->fn_8017AB4C(fn_8008A5D4(),
                                        fn_8007F8C4(lbl_8063ED90->_009a),
                                        lbl_8063ED90->_0008,
                                        0,
                                        i,
                                        lbl_8063ED90);
                    memcpy(&lbl_8063ED90->_6c0c[i], &lbl_8063ED90->_4984[0], sizeof(Unk80058EA0));
                    Unk8011C974 *settings = lbl_8063ED90;
                    settings->_0158[i]._0 = settings->_0118._00[0];
                    settings->_0158[i]._2 = settings->_0118._00[1];
                    settings->_0158[i]._4[0] = settings->_0118._04[0];
                    settings->_0158[i]._4[1] = settings->_0118._04[1];
                    settings->_0158[i]._4[2] = settings->_0118._04[2];
                    settings->_0158[i]._4[3] = settings->_0118._04[3];
                    settings->_0158[i]._8[0] = settings->_0118._08[0];
                    settings->_0158[i]._8[1] = settings->_0118._08[1];
                    settings->_0158[i]._8[2] = settings->_0118._08[2];
                    settings->_0158[i]._8[3] = settings->_0118._08[3];
                    lbl_8063ED90->_0158[i]._c = lbl_8063ED90->_0118._0c;
                }
                GScache::freeFsysCacheEntries(200);
                GSfsys::fn_80249890(200);
                GScache::freeFsysCacheEntries(1015);
                GSfsys::fn_80249890(1015);
                fn_80059884(0);
                delete battle;
                lbl_8063ED90->_3bac[0] = lbl_8063ED90->_1ffc[0];
                lbl_8063ECE2 = 144;
                break;
            }
        }
    }
    if (fn_80162A90(55) == 3 && !lbl_8047B040[3]) {
        lbl_8047B040[3] = 1;
    }
    switch (lbl_8063ECE2) {
        case 115: {
            BOOL isNewOpponent = TRUE;
            if (fn_8008A9D8() && lbl_8063ED90->_0016 < 5) {
                isNewOpponent = FALSE;
            }
            if (fn_8008AA14() && lbl_8063ED90->_0016 < 6) {
                isNewOpponent = FALSE;
            }
            fn_8011C99C(1, &lbl_8063ED90->_3bac[0]);
            if (!fn_8008AA14() && !fn_8008A9D8() && lbl_8063ED90->_0004_21) {
                lbl_8063ED90->_0004_21 = 0;
                isNewOpponent = FALSE;
                lbl_8063ED90->_1224[0] = lbl_8063ED90->_2dd4[0] = lbl_8063ED90->_4984[0];
                if (lbl_8063ED90->_0014 == 9) {
                    lbl_8063ED90->_044c[0] = lbl_8063ED90->_1ffc[0] = lbl_8063ED90->_3bac[0];
                }
                if (lbl_8063ED90->_009a == 2) {
                    fn_8011E0AC(50);
                }
            }
            if (isNewOpponent && fn_80162A90(609) != 2) {
                Battle *battle = new Battle();
                fn_8005983C(0);
                GSfsys::loadFsys(1015);
                GSfsys::loadFsys(200);
                battle->fn_8017AB4C(fn_8008A5D4(),
                                    fn_8007F8C4(lbl_8063ED90->_009a),
                                    lbl_8063ED90->_0008,
                                    0,
                                    lbl_8063ED90->_0016 - 1,
                                    lbl_8063ED90);
                GScache::freeFsysCacheEntries(200);
                GSfsys::fn_80249890(200);
                GScache::freeFsysCacheEntries(1015);
                GSfsys::fn_80249890(1015);
                fn_80059884(0);
                delete battle;
            }
            lbl_8063ED90->_0004_21 = 0;
            fn_80089C24(lbl_8063ED90->_3bac[0]._000._020._0, 0);
            fn_80089C24(lbl_8063ED90->_4984[0]._000._020._0, 1);
            fn_8011C99C(2, &lbl_8063ED90->_4984[0]);
            fn_800E64E0();
            fn_800E69A4(0, 0, TRUE, 0);
            fn_800E69A4(1, 0, TRUE, fn_8008B344());
            lbl_8063ECE2 = 117;
            break;
        }
        case 120:
            fn_80080D90();
            lbl_8063ECE2 = 121;
            break;
        case 124:
            fn_8011C99C(1, &lbl_8063ED90->_4984[0]);
            fn_8011C99C(2, &lbl_8063ED90->_4984[0]);
            fn_8011C99C(4, &lbl_8063ED90->_4984[0]);
            fn_8011C99C(8, &lbl_8063ED90->_4984[0]);
            fn_800E64E0();
            fn_800E69A4(0, 0, TRUE, 0);
            fn_800E69A4(1, 0, TRUE, 0);
            fn_800E69A4(2, 0, TRUE, 0);
            fn_800E69A4(3, 0, TRUE, 0);
            fn_800E71B0(0, lbl_8047AB98);
            fn_800E71B0(1, lbl_8047AB78);
            fn_800E71B0(2, lbl_8047AB98);
            fn_800E71B0(3, lbl_8047AB78);
            lbl_8063ECE2 = 125;
            break;
        case 99:
            fn_800F8BF4(2);
            lbl_8063ECE2 = 100;
            break;
        case 106:
            fn_800F92D8();
            lbl_8063ECE2 = 107;
            break;
        case 131:
            fn_800F8BF4(2);
            lbl_8063ECE2 = 132;
            break;
        case 142:
            fn_800F92D8();
            lbl_8063ECE2 = 143;
            break;
        case 53:
            fn_800F8BF4(3);
            lbl_8063ECE2 = 43;
            break;
    }
}

// TODO Name: day of the league on which a battle between two other trainers takes place (entries 50 to 69 of _001c,
// colosseum 1006).
u8 fn_80082B58(u32 arg0) {
    if (arg0 == 50) {
        return 1;
    }
    if (arg0 == 51) {
        return 1;
    }
    if (arg0 == 52) {
        return 1;
    }
    if (arg0 == 53) {
        return 1;
    }
    if (arg0 == 54) {
        return 2;
    }
    if (arg0 == 55) {
        return 2;
    }
    if (arg0 == 56) {
        return 2;
    }
    if (arg0 == 57) {
        return 2;
    }
    if (arg0 == 58) {
        return 3;
    }
    if (arg0 == 59) {
        return 3;
    }
    if (arg0 == 60) {
        return 3;
    }
    if (arg0 == 61) {
        return 3;
    }
    if (arg0 == 62) {
        return 4;
    }
    if (arg0 == 63) {
        return 4;
    }
    if (arg0 == 64) {
        return 4;
    }
    if (arg0 == 65) {
        return 4;
    }
    if (arg0 == 66) {
        return 5;
    }
    if (arg0 == 67) {
        return 5;
    }
    if (arg0 == 68) {
        return 5;
    }
    if (arg0 == 69) {
        return 5;
    }
    return 0;
}

// TODO Name: score of one of the six trainers.
u8 fn_80082CA0(u8 arg0) {
    u8 total = 0;
    switch (arg0) {
        case 0:
            for (s32 i = 0; i < 5; i++) {
                if (lbl_8063ED90->_001c[i + 0x1e] != 255) {
                    total += lbl_8063ED90->_001c[i + 0x1e];
                }
            }
            break;
        case 1:
            if (lbl_8063ED90->_001c[40] != 255) {
                total += lbl_8063ED90->_001c[40];
            }
            if (fn_80082B58(54) < lbl_8063ED90->_0016 && lbl_8063ED90->_001c[54] != 255) {
                total += lbl_8063ED90->_001c[54];
            }
            if (fn_80082B58(58) < lbl_8063ED90->_0016 && lbl_8063ED90->_001c[58] != 255) {
                total += lbl_8063ED90->_001c[58];
            }
            if (fn_80082B58(62) < lbl_8063ED90->_0016 && lbl_8063ED90->_001c[62] != 255) {
                total += lbl_8063ED90->_001c[62];
            }
            if (fn_80082B58(66) < lbl_8063ED90->_0016 && lbl_8063ED90->_001c[66] != 255) {
                total += lbl_8063ED90->_001c[66];
            }
            break;
        case 2:
            if (lbl_8063ED90->_001c[41] != 255) {
                total += lbl_8063ED90->_001c[41];
            }
            if (fn_80082B58(50) < lbl_8063ED90->_0016 && lbl_8063ED90->_001c[50] != 255) {
                total += lbl_8063ED90->_001c[50];
            }
            if (fn_80082B58(60) < lbl_8063ED90->_0016 && lbl_8063ED90->_001c[60] != 255) {
                total += lbl_8063ED90->_001c[60];
            }
            if (fn_80082B58(63) < lbl_8063ED90->_0016 && lbl_8063ED90->_001c[63] != 255) {
                total += lbl_8063ED90->_001c[63];
            }
            if (fn_80082B58(68) < lbl_8063ED90->_0016 && lbl_8063ED90->_001c[68] != 255) {
                total += lbl_8063ED90->_001c[68];
            }
            break;
        case 3:
            if (lbl_8063ED90->_001c[42] != 255) {
                total += lbl_8063ED90->_001c[42];
            }
            if (fn_80082B58(51) < lbl_8063ED90->_0016 && lbl_8063ED90->_001c[51] != 255) {
                total += lbl_8063ED90->_001c[51];
            }
            if (fn_80082B58(56) < lbl_8063ED90->_0016 && lbl_8063ED90->_001c[56] != 255) {
                total += lbl_8063ED90->_001c[56];
            }
            if (fn_80082B58(64) < lbl_8063ED90->_0016 && lbl_8063ED90->_001c[64] != 255) {
                total += lbl_8063ED90->_001c[64];
            }
            if (fn_80082B58(67) < lbl_8063ED90->_0016 && lbl_8063ED90->_001c[67] != 255) {
                total += lbl_8063ED90->_001c[67];
            }
            break;
        case 4:
            if (lbl_8063ED90->_001c[43] != 255) {
                total += lbl_8063ED90->_001c[43];
            }
            if (fn_80082B58(52) < lbl_8063ED90->_0016 && lbl_8063ED90->_001c[52] != 255) {
                total += lbl_8063ED90->_001c[52];
            }
            if (fn_80082B58(57) < lbl_8063ED90->_0016 && lbl_8063ED90->_001c[57] != 255) {
                total += lbl_8063ED90->_001c[57];
            }
            if (fn_80082B58(59) < lbl_8063ED90->_0016 && lbl_8063ED90->_001c[59] != 255) {
                total += lbl_8063ED90->_001c[59];
            }
            if (fn_80082B58(69) < lbl_8063ED90->_0016 && lbl_8063ED90->_001c[69] != 255) {
                total += lbl_8063ED90->_001c[69];
            }
            break;
        case 5:
            if (lbl_8063ED90->_001c[44] != 255) {
                total += lbl_8063ED90->_001c[44];
            }
            if (fn_80082B58(53) < lbl_8063ED90->_0016 && lbl_8063ED90->_001c[53] != 255) {
                total += lbl_8063ED90->_001c[53];
            }
            if (fn_80082B58(55) < lbl_8063ED90->_0016 && lbl_8063ED90->_001c[55] != 255) {
                total += lbl_8063ED90->_001c[55];
            }
            if (fn_80082B58(61) < lbl_8063ED90->_0016 && lbl_8063ED90->_001c[61] != 255) {
                total += lbl_8063ED90->_001c[61];
            }
            if (fn_80082B58(65) < lbl_8063ED90->_0016 && lbl_8063ED90->_001c[65] != 255) {
                total += lbl_8063ED90->_001c[65];
            }
            break;

        default: total = 255; break;
    }
    return total;
}

// TODO Name: rank of one of the six trainers, from 1.
u8 fn_80083184(u8 arg0) {
    u8 rank = 1;
    u8 scores[6];
    scores[0] = fn_80082CA0(0);
    scores[1] = fn_80082CA0(1);
    scores[2] = fn_80082CA0(2);
    scores[3] = fn_80082CA0(3);
    scores[4] = fn_80082CA0(4);
    scores[5] = fn_80082CA0(5);
    switch (arg0) {
        case 0:
            for (s32 i = 0; i < 6; i++) {
                if (scores[0] < scores[i]) {
                    rank++;
                }
            }
            break;
        case 1:
            for (s32 i = 0; i < 6; i++) {
                if (scores[1] < scores[i]) {
                    rank++;
                }
            }
            break;
        case 2:
            for (s32 i = 0; i < 6; i++) {
                if (scores[2] < scores[i]) {
                    rank++;
                }
            }
            break;
        case 3:
            for (s32 i = 0; i < 6; i++) {
                if (scores[3] < scores[i]) {
                    rank++;
                }
            }
            break;
        case 4:
            for (s32 i = 0; i < 6; i++) {
                if (scores[4] < scores[i]) {
                    rank++;
                }
            }
            break;
        case 5:
            for (s32 i = 0; i < 6; i++) {
                if (scores[5] < scores[i]) {
                    rank++;
                }
            }
            break;

        default: rank = 255; break;
    }
    return rank;
}

// TODO Name: gives the buttons of a table to fn_800599C8.
void fn_8008347C(const Unk803FB978 *links) {
    s32 i = 0;
    while (TRUE) {
        if (links->_0 == 0xFF) {
            break;
        }
        fn_800599C8(i + 1, links->_0, links->_1, links->_2, links->_3, 0);
        i++;
        links++;
    }
}

/* 0x803FB978 */ static const Unk803FB978 lbl_803FB978[12] = {
    {  10,  4,  6, 30},
    {   0,  3, 10,  1},
    {   0,  8,  2,  4},
    {   3,  9,  1,  0},
    {   0, 10,  7,  6},
    {   5,  1,  7, 30},
    {   0,  6,  0, 30},
    {   0,  0,  3,  9},
    {   8,  0,  4,  0},
    {   0,  2,  5,  1},
    {0xFF,  0,  0,  0}
};
/* 0x803FB9A8 */ static const Unk803FB978 lbl_803FB9A8[10] = {
    {   2, 4, 6, 30},
    {   0, 3, 5,  1},
    {   0, 8, 2,  4},
    {   3, 9, 1,  0},
    {   0, 2, 7,  6},
    {   5, 1, 7, 30},
    {   0, 6, 0, 30},
    {   0, 0, 3,  9},
    {   8, 0, 4,  0},
    {0xFF, 0, 0,  0}
};
/* 0x803FB9D0 */ static const Unk803FB978 lbl_803FB9D0[9] = {
    {   2, 4, 6, 30},
    {   0, 3, 5,  1},
    {   0, 8, 2,  4},
    {   3, 0, 1,  0},
    {   0, 2, 7,  6},
    {   5, 1, 7, 30},
    {   0, 6, 0, 30},
    {   0, 0, 3,  0},
    {0xFF, 0, 0,  0}
};
/* 0x803FB9F4 */ static const Unk803FB978 lbl_803FB9F4[7] = {
    {   2, 4, 6, 30},
    {   0, 3, 5,  1},
    {   0, 0, 2,  4},
    {   3, 0, 1,  0},
    {   0, 2, 0,  6},
    {   5, 1, 0, 30},
    {0xFF, 0, 0,  0}
};
/* 0x803FBA10 */ static const Unk803FB978 lbl_803FBA10[6] = {
    {   2, 4, 0, 30},
    {   0, 3, 5,  1},
    {   0, 0, 2,  4},
    {   3, 0, 1,  0},
    {   0, 2, 0,  1},
    {0xFF, 0, 0,  0}
};
/* 0x803FBA28 */ static const Unk803FB978 lbl_803FBA28[4] = {
    {   2, 2, 0, 30},
    {   3, 3, 1,  1},
    {   0, 0, 2,  2},
    {0xFF, 0, 0,  0}
};
/* 0x803FBA38 */ static const Unk803FB978 lbl_803FBA38[4] = {
    {   2, 0, 0, 30},
    {   0, 0, 0,  1},
    {0xFF, 0, 0,  0}
};
/* 0x803FBA48 */ static const Unk803FBA48 lbl_803FBA48[12] = {
    {-1.0f,  0.0f, 1.0f,  0.0f, 1.0f, 11},
    {-0.6f, -1.0f, 0.6f, -1.0f, 1.0f, 11},
    {-0.8f, -1.2f, 0.8f, -1.2f, 1.0f, 11},
    {-0.8f,  0.0f, 0.8f,  0.0f, 1.0f, 11},
    { 0.0f, -0.8f, 0.0f, -0.8f, 1.0f, 11},
    {-0.5f,  1.0f, 0.5f,  1.0f, 1.0f, 11},
    { 0.0f,  0.0f, 0.0f,  0.0f, 1.0f, 10},
    { 0.0f,  0.0f, 0.0f,  0.0f, 1.0f, 10},
    { 0.0f, -1.0f, 0.0f, -1.0f, 1.0f, 16},
    { 0.0f,  0.0f, 0.0f,  0.0f, 1.0f, 15},
    { 0.0f, -1.7f, 0.0f, -1.7f, 1.0f, 15},
    { 0.0f,  4.9f, 0.0f,  4.9f, 0.8f, 15},
};
// Alpha of the text "VS" of fn_80094028 (message 0x2A5A) while it appears.
/* 0x80640D28 */ static const u8 lbl_80640D28[8] = {0xFF, 0xF5, 0xDB, 0xB5, 0x88, 0x58, 0x29, 0x00};

// TODO Name: update of the scene, one case for each state.
// TODO Does not match yet: the same load as in fn_80081308, and state 50 swaps r30 and r31 (0x6710 bytes instead of
// 0x6708).
void fn_800834E0(f32 deltaTime) {
    if (GSrender::sInstance->getHomeMenuActive() || GSrender::sInstance->_unkCondition1()) {
        return;
    }
    if (fn_80094DC0()) {
        return;
    }
    if (fn_80095A24()) {
        return;
    }
    if (fn_8009A5A8()) {
        return;
    }
    switch (lbl_8063ECE2) {
        case 1:
            fn_800563EC(33, FALSE);
            lbl_8063ED90->_0010 = 1001;
            lbl_8063ED0C = 2;
            lbl_8063ED0E = 2;
            lbl_8063ECE2 = 2;
            break;
        case 2:
            fn_800598F8(0, 0);
            lbl_8063ED04 = getFrameCount(30.0f);
            fn_800562BC();
            lbl_8063ECE4 = 4;
            fn_80253DF0(lbl_8047AA60[0], 8, 1);
            fn_80253DB0(lbl_8047AA60[0], 2, 0);
            fn_80253DF0(lbl_8047AA70[0], 8, 1);
            fn_80253DB0(lbl_8047AA70[0], 21, 0);
            fn_80253DF0(lbl_8047AA70[10], 8, 1);
            fn_80253DB0(lbl_8047AA70[10], 1, 0);
            fn_80253DF0(lbl_8047AA70[11], 8, 1);
            fn_80253DB0(lbl_8047AA70[11], 0, 0);
            fn_80253DF0(lbl_8047AA70[11], 2, 0xFFFFFFFF);
            fn_80253DF0(lbl_8047AA60[3], 8, 1);
            fn_80253DB0(lbl_8047AA60[3], 5, 0);
            lbl_8063ECE2 = 3;
            break;
        case 3:
            if (fn_80253DD0(lbl_8047AA70[0]) == 3) {
                lbl_8063ECE2 = 4;
                fn_800598F8(0, 0);
            }
            break;
        case 4:
            lbl_8063ECE2 = 5;
            if (fn_80162A90(45) && fn_80162A90(46) && fn_80162A90(47) && fn_80162A90(48) && fn_80162A90(49) &&
                fn_80162A90(50) && fn_80162A90(51) && fn_80162A90(53) && fn_80162A90(52) && fn_80162A90(54)) {
                fn_8008347C(lbl_803FB978);
                fn_800599C8(30, 6, 0, 0, 0, 0);
            } else {
                if (fn_80162A90(45) && fn_80162A90(46) && fn_80162A90(47) && fn_80162A90(48) && fn_80162A90(49) &&
                    fn_80162A90(50) && fn_80162A90(51) && fn_80162A90(53) && fn_80162A90(52)) {
                    fn_8008347C(lbl_803FB9A8);
                    fn_800599C8(30, 6, 0, 0, 0, 0);
                } else {
                    if (fn_80162A90(45) && fn_80162A90(46) && fn_80162A90(47) && fn_80162A90(48) && fn_80162A90(49) &&
                        fn_80162A90(50) && fn_80162A90(51) && fn_80162A90(53)) {
                        fn_8008347C(lbl_803FB9D0);
                        fn_800599C8(30, 6, 0, 0, 0, 0);
                    } else {
                        if (fn_80162A90(45) && fn_80162A90(46) && fn_80162A90(47) && fn_80162A90(48) &&
                            fn_80162A90(49) && fn_80162A90(50)) {
                            fn_8008347C(lbl_803FB9F4);
                            fn_800599C8(30, 6, 0, 0, 0, 0);
                        } else {
                            if (fn_80162A90(45) && fn_80162A90(46) && fn_80162A90(47) && fn_80162A90(48) &&
                                fn_80162A90(49)) {
                                fn_8008347C(lbl_803FBA10);
                                fn_800599C8(30, 1, 0, 0, 0, 0);
                            } else {
                                if (fn_80162A90(45) && fn_80162A90(46) && fn_80162A90(47)) {
                                    fn_8008347C(lbl_803FBA28);
                                    fn_800599C8(30, 1, 0, 0, 0, 0);
                                } else {
                                    fn_8008347C(lbl_803FBA38);
                                    fn_800599C8(30, 1, 0, 0, 0, 0);
                                }
                            }
                        }
                    }
                }
            }
            break;
        case 5:
            fn_800599C0(30);
            lbl_8063ECE8 = fn_80059A6C(1, lbl_8063ED0C, 0, 1);
            lbl_8063ECEC = lbl_8063ECE8 & 0xFFFF;
            if (lbl_8063ECE8 & 0x80000000) {
                lbl_8063ECE2 = 6;
                switch (lbl_8063ECEC) {
                    case 1:
                        fn_80253DB0(lbl_8047AA70[0], 10, 0);
                        fn_80253DB0(lbl_8047AA60[3], 6, 0);
                        lbl_8063ED0C = 1;
                        lbl_8063ED90->_0010 = 1000;
                        if (!fn_80162A90(57)) {
                            lbl_8063ED90->_0014 = 0;
                        } else {
                            if (fn_80162A90(57) == 1) {
                                lbl_8063ED90->_0014 = 1;
                            }
                        }
                        break;
                    case 2:
                        fn_80253DB0(lbl_8047AA70[0], 11, 0);
                        fn_80253DB0(lbl_8047AA60[3], 6, 0);
                        lbl_8063ED0C = 2;
                        lbl_8063ED90->_0010 = 1001;
                        lbl_8063ED90->_0014 = 2;
                        break;
                    case 3:
                        fn_80253DB0(lbl_8047AA70[0], 12, 0);
                        fn_80253DB0(lbl_8047AA60[3], 6, 0);
                        lbl_8063ED0C = 3;
                        lbl_8063ED90->_0010 = 1002;
                        lbl_8063ED90->_0014 = 3;
                        break;
                    case 4:
                        fn_80253DB0(lbl_8047AA70[0], 13, 0);
                        fn_80253DB0(lbl_8047AA60[3], 6, 0);
                        lbl_8063ED0C = 4;
                        lbl_8063ED90->_0010 = 1003;
                        lbl_8063ED90->_0014 = 4;
                        break;
                    case 5:
                        fn_80253DB0(lbl_8047AA70[0], 14, 0);
                        fn_80253DB0(lbl_8047AA60[3], 6, 0);
                        lbl_8063ED0C = 5;
                        lbl_8063ED90->_0010 = 1004;
                        lbl_8063ED90->_0014 = 5;
                        break;
                    case 6:
                        fn_80253DB0(lbl_8047AA70[0], 15, 0);
                        fn_80253DB0(lbl_8047AA60[3], 6, 0);
                        lbl_8063ED0C = 6;
                        lbl_8063ED90->_0010 = 1005;
                        if (!fn_80162A90(57)) {
                            lbl_8063ED90->_0014 = 6;
                        } else {
                            if (fn_80162A90(57) == 1) {
                                lbl_8063ED90->_0014 = 7;
                            }
                        }
                        break;
                    case 7:
                        fn_80253DB0(lbl_8047AA70[0], 16, 0);
                        fn_80253DB0(lbl_8047AA60[3], 6, 0);
                        lbl_8063ED0C = 7;
                        lbl_8063ED90->_0010 = 1006;
                        lbl_8063ED90->_0014 = 8;
                        break;
                    case 8:
                        fn_80253DB0(lbl_8047AA70[0], 17, 0);
                        fn_80253DB0(lbl_8047AA60[3], 6, 0);
                        lbl_8063ED0C = 8;
                        lbl_8063ED90->_0010 = 1008;
                        lbl_8063ED90->_0014 = 9;
                        break;
                    case 9:
                        fn_80253DB0(lbl_8047AA70[0], 18, 0);
                        fn_80253DB0(lbl_8047AA60[3], 6, 0);
                        lbl_8063ED0C = 9;
                        lbl_8063ED90->_0010 = 1007;
                        if (!fn_80162A90(57)) {
                            lbl_8063ED90->_0014 = 10;
                        } else {
                            if (fn_80162A90(57) == 1) {
                                lbl_8063ED90->_0014 = 11;
                            }
                        }
                        break;
                    case 10:
                        fn_80253DB0(lbl_8047AA70[0], 19, 0);
                        fn_80253DB0(lbl_8047AA60[3], 6, 0);
                        lbl_8063ED0C = 10;
                        lbl_8063ED90->_0010 = 1009;
                        if (!fn_80162A90(57)) {
                            lbl_8063ED90->_0014 = 12;
                        } else {
                            if (fn_80162A90(57) == 1) {
                                lbl_8063ED90->_0014 = 13;
                            }
                        }
                        break;
                    case 30:
                    case 0xFFFF:
                        fn_80253DB0(lbl_8047AA70[0], 22, 0);
                        fn_80253DB0(lbl_8047AA60[3], 1, 0);
                        lbl_8063ED0C = 11;
                        break;
                }
            } else {
                switch (lbl_8063ECEC) {
                    case 1:
                        fn_80253DB0(lbl_8047AA70[0], 0, 0);
                        fn_80253DB0(lbl_8047AA60[3], 6, 0);
                        lbl_8063ED90->_0010 = 1000;
                        lbl_8063ED0C = 1;
                        break;
                    case 2:
                        fn_80253DB0(lbl_8047AA70[0], 1, 0);
                        fn_80253DB0(lbl_8047AA60[3], 6, 0);
                        lbl_8063ED90->_0010 = 1001;
                        lbl_8063ED0C = 2;
                        break;
                    case 3:
                        if (fn_80162A90(47)) {
                            fn_80253DB0(lbl_8047AA70[0], 2, 0);
                            fn_80253DB0(lbl_8047AA60[3], 6, 0);
                            lbl_8063ED90->_0010 = 1002;
                            lbl_8063ED0C = 3;
                        }
                        break;
                    case 4:
                        if (fn_80162A90(48)) {
                            fn_80253DB0(lbl_8047AA70[0], 3, 0);
                            fn_80253DB0(lbl_8047AA60[3], 6, 0);
                            lbl_8063ED90->_0010 = 1003;
                            lbl_8063ED0C = 4;
                        }
                        break;
                    case 5:
                        if (fn_80162A90(49)) {
                            fn_80253DB0(lbl_8047AA70[0], 4, 0);
                            fn_80253DB0(lbl_8047AA60[3], 6, 0);
                            lbl_8063ED90->_0010 = 1004;
                            lbl_8063ED0C = 5;
                        }
                        break;
                    case 6:
                        if (fn_80162A90(50)) {
                            fn_80253DB0(lbl_8047AA70[0], 5, 0);
                            fn_80253DB0(lbl_8047AA60[3], 6, 0);
                            lbl_8063ED90->_0010 = 1005;
                            lbl_8063ED0C = 6;
                        }
                        break;
                    case 7:
                        if (fn_80162A90(51)) {
                            fn_80253DB0(lbl_8047AA70[0], 6, 0);
                            fn_80253DB0(lbl_8047AA60[3], 6, 0);
                            lbl_8063ED90->_0010 = 1006;
                            lbl_8063ED0C = 7;
                        }
                        break;
                    case 8:
                        if (fn_80162A90(53)) {
                            fn_80253DB0(lbl_8047AA70[0], 7, 0);
                            fn_80253DB0(lbl_8047AA60[3], 6, 0);
                            lbl_8063ED90->_0010 = 1008;
                            lbl_8063ED0C = 8;
                        }
                        break;
                    case 9:
                        if (fn_80162A90(52)) {
                            fn_80253DB0(lbl_8047AA70[0], 8, 0);
                            fn_80253DB0(lbl_8047AA60[3], 6, 0);
                            lbl_8063ED90->_0010 = 1007;
                            lbl_8063ED0C = 9;
                        }
                        break;
                    case 10:
                        if (fn_80162A90(54)) {
                            fn_80253DB0(lbl_8047AA70[0], 9, 0);
                            fn_80253DB0(lbl_8047AA60[3], 6, 0);
                            lbl_8063ED90->_0010 = 1009;
                            lbl_8063ED0C = 10;
                        }
                        break;
                    case 30:
                        fn_80253DB0(lbl_8047AA70[0], 22, 0);
                        fn_80253DB0(lbl_8047AA60[3], 0, 0);
                        lbl_8063ED0C = 11;
                        break;
                }
            }
            break;
        case 6:
            if (!--lbl_8063ED04) {
                fn_80056274();
                fn_80253DB0(lbl_8047AA60[0], 1, 0);
                fn_80253DB0(lbl_8047AA60[3], 4, 0);
                fn_80253DB0(lbl_8047AA70[0], 20, 0);
                fn_80253DB0(lbl_8047AA70[10], 0, 0);
                lbl_8063ECE2 = 7;
                lbl_8063ED04 = getFrameCount(30.0f);
                fn_8008AA2C();
            }
            break;
        case 7:
            if (fn_80253DD0(lbl_8047AA70[0]) == 3) {
                lbl_8063ED0E = lbl_8063ED0C;
                lbl_8063ECE2 = 8;
                fn_80253DF0(lbl_8047AA60[0], 8, 0);
                fn_80253DF0(lbl_8047AA70[0], 8, 0);
                fn_80253DF0(lbl_8047AA70[10], 8, 0);
                fn_80253DF0(lbl_8047AA60[3], 8, 0);
                switch (lbl_8063ED0C) {
                    case 1:
                    case 2:  break;
                    case 11: lbl_8063F640->fn_802267A8(2100); break;
                }
            }
            break;
        case 8:
            lbl_8063ED0D = lbl_8063ED0C;
            lbl_8063ED0C = 1;
            lbl_8063ED32 = 0;
            fn_800598F8(0, 0);
            lbl_8063ED04 = getFrameCount(30.0f);
            fn_80253DF0(lbl_8047AA70[11], 8, 1);
            fn_80253DB0(lbl_8047AA70[11], 0, 0);
            fn_80253DF0(lbl_8047AA70[11], 2, 0x808080FF);
            fn_80253DF0(lbl_8047AA70[1], 8, 1);
            fn_80253DB0(lbl_8047AA70[1], 1, 0);
            lbl_8063ECE4 = 1;
            fn_80253DF0(lbl_8047AA60[0], 8, 1);
            fn_80253DB0(lbl_8047AA60[0], 2, 0);
            fn_80253DF0(lbl_8047AA60[5], 8, 1);
            fn_80253DB0(lbl_8047AA60[5], 2, 0);
            fn_80253DF0(lbl_8047AA60[2], 8, 1);
            fn_80253DB0(lbl_8047AA60[2], 2, 0);
            fn_800562BC();
            lbl_8063ECE2 = 9;
            break;
        case 9:
            if (fn_80253DD0(lbl_8047AA70[1]) == 3) {
                lbl_8063ECE2 = 10;
                fn_800598F8(0, 0);
                fn_800599C8(1, 0, 0, 2, 0, 0);
                fn_800599C8(2, 0, 1, 30, 0, 0);
                fn_800599C8(30, 0, 2, 0, 0, 0);
            }
            break;
        case 10:
            fn_800599C0(30);
            if (lbl_8063ED32) {
                if (fn_80059A6C(0x8000000, 0, 0, 1)) {
                    break;
                }
                lbl_8063ECE8 = fn_80059A6C(0x4000008, lbl_8063ED0C, 0, 1);
                u16 sound = lbl_8063CE34._60.fn_80398340(fn_8008A5D4());
                if (lbl_8063ED33 == 1) {
                    fn_8025009C(sound, 40, 325, 0, 0, -1, 6, 1);
                    lbl_8063ED33 = 2;
                } else if (lbl_8063ED33 == 2) {
                    lbl_8063EDE1 = fn_802502E4(sound);
                    if (!lbl_8063EDE1) {
                        fn_802502D4(sound);
                        lbl_8063ED32 = 0;
                        fn_800598F8(0, 0);
                        fn_800599C8(1, 0, 0, 2, 0, 0);
                        fn_800599C8(2, 0, 1, 30, 0, 0);
                        fn_800599C8(30, 0, 2, 0, 0, 0);
                        lbl_8063ED33 = 1;
                        fn_80253DB0(lbl_8047AA60[2], 4, 0);
                        fn_80253DB0(lbl_8047AA60[5], 2, 0);
                        fn_80253DB0(lbl_8047AA70[2], 0, 0);
                        fn_80253DB0(lbl_8047AA70[1], 3, 0);
                    }
                }
            } else {
                lbl_8063ECE8 = fn_80059A6C(41, lbl_8063ED0C, 0, 1);
                lbl_8063ECEC = lbl_8063ECE8 & 0xFFFF;
                if (lbl_8063ECE8 & 0x80000000) {
                    lbl_8063ECE2 = 11;
                    switch (lbl_8063ECEC) {
                        case 2:
                            fn_80253DB0(lbl_8047AA70[1], 5, 0);
                            lbl_8063ECE2 = 13;
                            fn_8005A4CC(1);
                            lbl_8063ED0C = 2;
                            break;
                        case 1:
                            fn_80253DB0(lbl_8047AA70[1], 6, 0);
                            fn_80253DB0(lbl_8047AA60[2], 2, 0);
                            fn_8005A4CC(1);
                            lbl_8063ED0C = 1;
                            break;
                        case 30:
                        case 0xFFFF:
                            fn_80253DB0(lbl_8047AA70[1], 2, 0);
                            fn_80253DB0(lbl_8047AA60[2], 1, 0);
                            fn_8005A4CC(2);
                            lbl_8063ED0C = 3;
                            break;
                    }
                } else {
                    switch (lbl_8063ECEC) {
                        case 2:
                            fn_80253DB0(lbl_8047AA70[1], 3, 0);
                            fn_80253DB0(lbl_8047AA60[2], 2, 0);
                            lbl_8063ED0C = 2;
                            break;
                        case 1:
                            fn_80253DB0(lbl_8047AA70[1], 4, 0);
                            fn_80253DB0(lbl_8047AA60[2], 2, 0);
                            lbl_8063ED0C = 1;
                            break;
                        case 30:
                            fn_80253DB0(lbl_8047AA70[1], 2, 0);
                            fn_80253DB0(lbl_8047AA60[2], 0, 0);
                            lbl_8063ED0C = 3;
                            break;
                    }
                }
            }

            break;
        case 13:
            if (!--lbl_8063ED04) {
                lbl_8063ED32 = 1;
                lbl_8063ECE2 = 11;
                lbl_8063ED04 = getFrameCount(30.0f);
                fn_800598F8(0, 0);
                fn_80253DB0(lbl_8047AA60[2], 3, 0);
                fn_80253DB0(lbl_8047AA60[5], 1, 0);
                fn_80253DF0(lbl_8047AA70[2], 8, 1);
                fn_80253DB0(lbl_8047AA70[2], 1, 0);
            }
            break;
        case 11:
            if (lbl_8063ED0C != 2) {
                fn_80056274();
            }
            if (!--lbl_8063ED04) {
                lbl_8063ED04 = getFrameCount(30.0f);
                if (!lbl_8063ED32) {
                    fn_80253DB0(lbl_8047AA60[2], 3, 0);
                    fn_80253DB0(lbl_8047AA60[0], 1, 0);
                    fn_80253DB0(lbl_8047AA70[1], 0, 0);
                    fn_80253DB0(lbl_8047AA60[5], 1, 0);
                }
                lbl_8063ECE2 = 14;
            }
            break;
        case 14:
            if (!--lbl_8063ED04) {
                lbl_8063ED04 = getFrameCount(30.0f);
                if (lbl_8063ED0C != 2) {
                    fn_80253DF0(lbl_8047AA70[1], 8, 0);
                    fn_80253DF0(lbl_8047AA60[0], 8, 0);
                    fn_80253DF0(lbl_8047AA60[5], 8, 0);
                    fn_80253DF0(lbl_8047AA60[2], 8, 0);
                }
                switch (lbl_8063ED0C) {
                    case 2: lbl_8063ECE2 = 10; break;
                    case 1:
                        lbl_8063ED0C = 1;
                        if (lbl_8063ED90->_0010 == 1009) {
                            if (lbl_8063ED90->_0014 == 13) {
                                lbl_8063ECE2 = 15;
                            } else {
                                lbl_8063ECE2 = 30;
                            }
                        } else {
                            lbl_8063ECE2 = 30;
                        }
                        break;
                    case 3:
                        lbl_8063ECE2 = 2;
                        lbl_8063ED0C = lbl_8063ED0E;
                        break;
                }
            }
            break;
        case 20:
            fn_800598F8(0, 0);
            lbl_8063ED04 = getFrameCount(30.0f);
            fn_80253DF0(lbl_8047AA70[11], 8, 1);
            fn_80253DB0(lbl_8047AA70[11], 0, 0);
            fn_80253DF0(lbl_8047AA70[4], 8, 1);
            fn_80253DB0(lbl_8047AA70[4], 6, 0);
            lbl_8063ECE4 = 13;
            fn_80253DF0(lbl_8047AA60[0], 8, 1);
            fn_80253DB0(lbl_8047AA60[0], 2, 0);
            fn_80253DF0(lbl_8047AA60[2], 8, 1);
            fn_80253DB0(lbl_8047AA60[2], 2, 0);
            fn_800562BC();
            lbl_8063ECE2 = 21;
            break;
        case 21:
            if (fn_80253DD0(lbl_8047AA70[4]) == 3) {
                lbl_8063ECE2 = 22;
                fn_800598F8(0, 0);
                fn_800599C8(1, 0, 0, 2, 0, 0);
                fn_800599C8(2, 0, 1, 0, 30, 0);
                fn_800599C8(30, 2, 0, 0, 0, 0);
            }
            break;
        case 22:
            fn_800599C0(30);
            lbl_8063ECE8 = fn_80059A6C(1, lbl_8063ED0C, 0, 1);
            lbl_8063ECEC = lbl_8063ECE8 & 0xFFFF;
            if (lbl_8063ECE8 & 0x80000000) {
                lbl_8063ECE2 = 23;
                switch (lbl_8063ECEC) {
                    case 1:
                        fn_80253DB0(lbl_8047AA70[4], 2, 0);
                        fn_80253DB0(lbl_8047AA60[2], 2, 0);
                        lbl_8063ED90->_009a = 1;
                        lbl_8063ED0C = 1;
                        break;
                    case 2:
                        fn_80253DB0(lbl_8047AA70[4], 3, 0);
                        fn_80253DB0(lbl_8047AA60[2], 2, 0);
                        lbl_8063ED90->_009a = 2;
                        lbl_8063ED0C = 2;
                        break;
                    case 30:
                    case 0xFFFF:
                        fn_80253DB0(lbl_8047AA70[4], 4, 0);
                        fn_80253DB0(lbl_8047AA60[2], 1, 0);
                        lbl_8063ED0C = 3;
                        break;
                }
            } else {
                switch (lbl_8063ECEC) {
                    case 1:
                        fn_80253DB0(lbl_8047AA70[4], 0, 0);
                        fn_80253DB0(lbl_8047AA60[2], 2, 0);
                        lbl_8063ED0C = 1;
                        break;
                    case 2:
                        fn_80253DB0(lbl_8047AA70[4], 1, 0);
                        fn_80253DB0(lbl_8047AA60[2], 2, 0);
                        lbl_8063ED0C = 2;
                        break;
                    case 30:
                        fn_80253DB0(lbl_8047AA70[4], 4, 0);
                        fn_80253DB0(lbl_8047AA60[2], 0, 0);
                        lbl_8063ED0C = 3;
                        break;
                }
            }
            break;
        case 23:
            fn_80056274();
            if (!--lbl_8063ED04) {
                fn_80253DB0(lbl_8047AA60[2], 3, 0);
                fn_80253DB0(lbl_8047AA60[0], 1, 0);
                fn_80253DB0(lbl_8047AA70[4], 5, 0);
                lbl_8063ECE2 = 24;
                lbl_8063ED04 = getFrameCount(30.0f);
            }
            break;
        case 24:
            if (fn_80253DD0(lbl_8047AA70[4]) == 3) {
                fn_80253DF0(lbl_8047AA70[4], 8, 0);
                fn_80253DF0(lbl_8047AA60[0], 8, 0);
                fn_80253DF0(lbl_8047AA60[2], 8, 0);
                lbl_8063ECE2 = 31;
                lbl_8063ED0C = 1;
                lbl_8063ED31 = 3;
            }
            break;
        case 25:
            fn_800598F8(0, 0);
            lbl_8063ED04 = getFrameCount(30.0f);
            fn_80253DF0(lbl_8047AA70[11], 8, 1);
            fn_80253DB0(lbl_8047AA70[11], 0, 0);
            fn_80253DF0(lbl_8047AA70[5], 8, 1);
            fn_80253DB0(lbl_8047AA70[5], 6, 0);
            lbl_8063ECE4 = 14;
            fn_80253DF0(lbl_8047AA60[0], 8, 1);
            fn_80253DB0(lbl_8047AA60[0], 2, 0);
            fn_80253DF0(lbl_8047AA60[2], 8, 1);
            fn_80253DB0(lbl_8047AA60[2], 2, 0);
            fn_800562BC();
            lbl_8063ECE2 = 26;
            break;
        case 26:
            if (fn_80253DD0(lbl_8047AA70[5]) == 3) {
                lbl_8063ECE2 = 27;
                fn_800598F8(0, 0);
                fn_800599C8(1, 0, 0, 2, 0, 0);
                fn_800599C8(2, 0, 1, 0, 30, 0);
                fn_800599C8(30, 2, 0, 0, 0, 0);
            }
            break;
        case 27:
            fn_800599C0(30);
            lbl_8063ECE8 = fn_80059A6C(1, lbl_8063ED0C, 0, 1);
            lbl_8063ECEC = lbl_8063ECE8 & 0xFFFF;
            if (lbl_8063ECE8 & 0x80000000) {
                lbl_8063ECE2 = 28;
                switch (lbl_8063ECEC) {
                    case 1:
                        fn_80253DB0(lbl_8047AA70[5], 2, 0);
                        fn_80253DB0(lbl_8047AA60[2], 2, 0);
                        lbl_8063ED90->_0008 = 2;
                        fn_8008AA2C();
                        lbl_8063ED0C = 1;
                        break;
                    case 2:
                        fn_80253DB0(lbl_8047AA70[5], 3, 0);
                        fn_80253DB0(lbl_8047AA60[2], 2, 0);
                        lbl_8063ED90->_0008 = 1;
                        fn_8008AA2C();
                        lbl_8063ED0C = 2;
                        break;
                    case 30:
                    case 0xFFFF:
                        fn_80253DB0(lbl_8047AA70[5], 4, 0);
                        fn_80253DB0(lbl_8047AA60[2], 1, 0);
                        lbl_8063ED0C = 3;
                        break;
                }
            } else {
                switch (lbl_8063ECEC) {
                    case 1:
                        fn_80253DB0(lbl_8047AA70[5], 0, 0);
                        fn_80253DB0(lbl_8047AA60[2], 2, 0);
                        lbl_8063ED0C = 1;
                        break;
                    case 2:
                        fn_80253DB0(lbl_8047AA70[5], 1, 0);
                        fn_80253DB0(lbl_8047AA60[2], 2, 0);
                        lbl_8063ED0C = 2;
                        break;
                    case 30:
                        fn_80253DB0(lbl_8047AA70[5], 4, 0);
                        fn_80253DB0(lbl_8047AA60[2], 0, 0);
                        lbl_8063ED0C = 3;
                        break;
                }
            }
            break;
        case 28:
            fn_80056274();
            if (!--lbl_8063ED04) {
                fn_80253DB0(lbl_8047AA60[2], 3, 0);
                fn_80253DB0(lbl_8047AA60[0], 1, 0);
                fn_80253DB0(lbl_8047AA70[5], 5, 0);
                lbl_8063ECE2 = 29;
                lbl_8063ED04 = getFrameCount(30.0f);
            }
            break;
        case 29:
            if (fn_80253DD0(lbl_8047AA70[5]) == 3) {
                fn_80253DF0(lbl_8047AA70[5], 8, 0);
                fn_80253DF0(lbl_8047AA60[0], 8, 0);
                fn_80253DF0(lbl_8047AA60[2], 8, 0);
                lbl_8063ECE2 = 31;
                lbl_8063ED0C = 2;
                lbl_8063ED31 = 3;
            }
            break;
        case 36:
            fn_800598F8(0, 0);
            fn_800579FC(1);
            lbl_8063ED04 = getFrameCount(30.0f);
            fn_80253DF0(lbl_8047AA70[7], 8, 1);
            fn_80253DB0(lbl_8047AA70[7], 6, 0);
            lbl_8063ECE4 = 19;
            fn_80253DF0(lbl_8047AA60[0], 8, 1);
            fn_80253DB0(lbl_8047AA60[0], 2, 0);
            fn_80253DF0(lbl_8047AA60[2], 8, 1);
            fn_80253DB0(lbl_8047AA60[2], 2, 0);
            lbl_8063ED31 = 4;
            fn_800562BC();
            lbl_8063ECE2 = 37;
            break;
        case 37:
            if (fn_80253DD0(lbl_8047AA70[7]) == 3) {
                lbl_8063ECE2 = 38;
                fn_800598F8(0, 0);
                fn_800599C8(1, 0, 0, 2, 0, 0);
                fn_800599C8(2, 0, 1, 0, 30, 0);
                fn_800599C8(30, 2, 0, 0, 0, 0);
                lbl_8063ED0C = 1;
            }
            break;
        case 38:
            fn_800599C0(30);
            lbl_8063ECE8 = fn_80059A6C(41, lbl_8063ED0C, 0, 1);
            lbl_8063ECEC = lbl_8063ECE8 & 0xFFFF;
            if (lbl_8063ECE8 & 0x80000000) {
                lbl_8063ECE2 = 39;
                switch (lbl_8063ECEC) {
                    case 1:
                        fn_80253DB0(lbl_8047AA70[7], 2, 0);
                        fn_80253DB0(lbl_8047AA60[2], 2, 0);
                        fn_8005A4CC(1);
                        lbl_8063ED0C = 1;
                        break;
                    case 2:
                        if (!fn_800E5224(12, -1)) {
                            fn_8000B170(546, 0, 1.0f);
                            lbl_8063ECE2 = 38;
                        } else {
                            fn_8005A4CC(1);
                            fn_80253DB0(lbl_8047AA70[7], 3, 0);
                            fn_80253DB0(lbl_8047AA60[2], 2, 0);
                            lbl_8063ED0C = 2;
                        }
                        break;
                    case 30:
                    case 0xFFFF:
                        fn_80253DB0(lbl_8047AA70[7], 4, 0);
                        fn_80253DB0(lbl_8047AA60[2], 1, 0);
                        lbl_8063ED0C = 3;
                        fn_8005A4CC(2);
                        break;
                }
            } else {
                switch (lbl_8063ECEC) {
                    case 1:
                        fn_80253DB0(lbl_8047AA70[7], 0, 0);
                        fn_80253DB0(lbl_8047AA60[2], 2, 0);
                        lbl_8063ED0C = 1;
                        break;
                    case 2:
                        fn_80253DB0(lbl_8047AA70[7], 1, 0);
                        fn_80253DB0(lbl_8047AA60[2], 2, 0);
                        lbl_8063ED0C = 2;
                        break;
                    case 30:
                        fn_80253DB0(lbl_8047AA70[7], 4, 0);
                        fn_80253DB0(lbl_8047AA60[2], 0, 0);
                        lbl_8063ED0C = 3;
                        break;
                }
            }
            break;
        case 41:
            if (fn_80253DD0(lbl_8047AA70[7]) == 3) {
                lbl_8063ECE2 = 38;
            }
            break;
        case 39:
            fn_80056274();
            if (!--lbl_8063ED04) {
                fn_80253DB0(lbl_8047AA60[2], 3, 0);
                fn_80253DB0(lbl_8047AA60[0], 1, 0);
                fn_80253DB0(lbl_8047AA70[7], 7, 0);
                fn_80253DF0(lbl_8047AA70[7], 8, 0);
                lbl_8063ECE2 = 40;
                lbl_8063ED04 = getFrameCount(30.0f);
            }
            break;
        case 40:
            if (!--lbl_8063ED04) {
                lbl_8063ED04 = getFrameCount(30.0f);
                fn_80253DF0(lbl_8047AA70[7], 8, 0);
                fn_80253DF0(lbl_8047AA60[0], 8, 0);
                fn_80253DF0(lbl_8047AA60[2], 8, 0);
                fn_80057FB4(1);
                switch (lbl_8063ED0C) {
                    case 1:
                        fn_80162940(6, 13, TRUE);
                        fn_80162940(24, 2, TRUE);
                        fn_800E6228(2, 0, 0, TRUE);
                        break;
                    case 2:
                        fn_80162940(6, 13, TRUE);
                        fn_80162940(24, 2, TRUE);
                        fn_800E6228(3, 0, 0, TRUE);
                        break;
                    case 3: lbl_8063ECE2 = 31; break;
                }
            }
            break;
        case 43:
            fn_8011DBC0(1);
            fn_800598F8(0, 0);
            fn_800579FC(1);
            lbl_8063ED04 = getFrameCount(30.0f);
            fn_80162940(639, 0, TRUE);
            fn_80253DF0(lbl_8047AA88[0], 8, 1);
            fn_80253DB0(lbl_8047AA88[0], 20, 0);
            lbl_8063ECE4 = 20;
            fn_80253DF0(lbl_8047AA60[0], 8, 1);
            fn_80253DB0(lbl_8047AA60[0], 2, 0);
            fn_800562BC();
            lbl_8063ECE2 = 44;
            lbl_8063ED9C = 0;
            lbl_8063EDA0 = 0;
            break;
        case 44:
            if (fn_80253DD0(lbl_8047AA88[0]) == 3) {
                fn_800598F8(0, 0);
                lbl_8063ECE2 = 45;
                if (lbl_8063ED90->_0008 == 2) {
                    fn_800599C8(1, 0, 0, 5, 2, 0);
                    fn_800599C8(2, 1, 0, 6, 3, 0);
                    fn_800599C8(3, 2, 0, 7, 9, 0);
                    fn_800599C8(5, 0, 1, 0, 6, 0);
                    fn_800599C8(6, 5, 2, 0, 7, 0);
                    fn_800599C8(7, 6, 3, 0, 9, 0);
                    fn_800599C8(9, 7, 7, 0, 0, 0);
                } else {
                    fn_800599C8(1, 0, 0, 5, 2, 0);
                    fn_800599C8(2, 1, 0, 6, 3, 0);
                    fn_800599C8(3, 2, 0, 7, 4, 0);
                    fn_800599C8(4, 3, 0, 8, 9, 0);
                    fn_800599C8(5, 0, 1, 0, 6, 0);
                    fn_800599C8(6, 5, 2, 0, 7, 0);
                    fn_800599C8(7, 6, 3, 0, 8, 0);
                    fn_800599C8(8, 7, 4, 0, 9, 0);
                    fn_800599C8(9, 8, 8, 0, 0, 0);
                }
            }
            break;
        case 45:
            lbl_8063ECE8 = fn_80059A6C(40, lbl_8063ED0C, 0, 1);
            if (lbl_8063ECE8 & 0x80000000) {
                lbl_8063ECEC = lbl_8063ECE8 & 0xF;
                lbl_8063EDE4 = lbl_8063ECEC + 8;
                lbl_8063ED0C = lbl_8063ECEC;
                if (lbl_8063ECEC >= 1 && lbl_8063ECEC <= 4) {
                    fn_80253DB0(lbl_8047AA88[0], 19, 0);
                    fn_80253DB0(lbl_8047AA60[0], 1, 0);
                    lbl_8063ECE2 = 51;
                    fn_8005A4CC(1);
                } else if (lbl_8063ECEC >= 5 && lbl_8063ECEC <= 8) {
                    fn_80253DB0(lbl_8047AA88[0], 19, 0);
                    fn_80253DB0(lbl_8047AA60[0], 1, 0);
                    lbl_8063ECE2 = 51;
                    fn_8005A4CC(1);
                } else if (lbl_8063ECEC == 9) {
                    lbl_8063ED9C = 0;
                    lbl_8063EDA0 = 0;
                    lbl_8063ECE2 = 49;
                    fn_80253DB0(lbl_8047AA88[0], (u16)lbl_8063EDE4, 0);
                    fn_8005A4CC(1);
                }
            } else if (lbl_8063ECE8) {
                lbl_8063EDE8 = lbl_8063ECE8 - 1;
                fn_80253DB0(lbl_8047AA88[0], (u16)lbl_8063EDE8, 0);
                lbl_8063ED0C = lbl_8063ECE8;
            }
            break;
        case 51:
            if (fn_80253DD0(lbl_8047AA88[0]) == 3) {
                lbl_8063ECE2 = 52;
                fn_80253DF0(lbl_8047AA88[0], 8, 0);
                fn_80253DF0(lbl_8047AA60[0], 8, 0);
                BoxPokemon *boxMon;
                u32 index;
                if (lbl_8063ECEC >= 1 && lbl_8063ECEC <= 4) {
                    index = lbl_8063ECEC - 1;
                    boxMon = Pokemon_GetBoxPokemon(lbl_8063ED90->_575c[0]._004[index].mon());
                } else if (lbl_8063ECEC >= 5 && lbl_8063ECEC <= 8) {
                    index = lbl_8063ECEC - 5;
                    boxMon = Pokemon_GetBoxPokemon(lbl_8063ED90->_61b4[0]._004[index].mon());
                }
                fn_800F9404(boxMon, NULL, index, fn_80089E24, NULL);
            }
            break;
        case 52:
            if (fn_800F95AC() != 0xFFFFFFFF) {
                if (fn_800F95AC() != 0xFFFFFFFE) {
                    if (lbl_8063ECEC >= 1 && lbl_8063ECEC <= 4) {
                        lbl_8063ED9C = fn_800F95AC() + 1;
                    } else if (lbl_8063ECEC >= 5 && lbl_8063ECEC <= 8) {
                        lbl_8063EDA0 = fn_800F95AC() + 1;
                    }
                }
                fn_80253DF0(lbl_8047AA88[0], 8, 1);
                fn_80253DF0(lbl_8047AA60[0], 8, 1);
                fn_80253DB0(lbl_8047AA88[0], 20, 0);
                fn_80253DB0(lbl_8047AA60[0], 2, 0);
                lbl_8063ECE2 = 44;
                if (lbl_8063ED9C && lbl_8063EDA0) {
                    fn_800598F8(0, 0);
                    lbl_8063EDBD = 1;
                    lbl_8063ECE2 = 46;
                    lbl_8063ED34 = 3;
                    fn_80253DF0(lbl_8047AA60[4], 8, 1);
                    fn_80253DB0(lbl_8047AA60[4], 6, 0);
                    fn_80253E10(lbl_8047AA60[0], 4, -160.0f);
                    fn_80253E10(lbl_8047AA60[4], 4, -80.0f);
                    fn_800599C8(1, 0, 0, 2, 0, 0);
                    fn_800599C8(2, 0, 1, 0, 0, 0);
                    lbl_8063ED0C = 2;
                }
            }
            break;
        case 46:
            if (fn_80253DD0(lbl_8047AA60[0]) == 3) {
                lbl_8063ECE8 = fn_80059A6C(1, lbl_8063ED0C, 0, 1);
                if ((lbl_8063ECE8 & 0xF) <= 2) {
                    if (lbl_8063ECE8 & 0x80000000) {
                        lbl_8063ECEC = lbl_8063ECE8 & 0xF;
                        lbl_8063EDE4 = lbl_8063ECEC + 1;
                        lbl_8063EDE8 = lbl_8063ECEC - 1;
                        fn_80253DB0(lbl_8047AA60[4], (u16)lbl_8063EDE4, 0);
                        lbl_8063ED0C = lbl_8063ECEC;
                        if (lbl_8063ED0C == 1) {
                            lbl_8063ECE2 = 49;
                        } else {
                            lbl_8063ECE2 = 47;
                        }
                    } else if (lbl_8063ECE8) {
                        lbl_8063EDE8 = lbl_8063ECE8 - 1;
                        fn_80253DB0(lbl_8047AA60[4], (u16)lbl_8063EDE8, 0);
                        lbl_8063ED0C = lbl_8063ECE8;
                    }
                }
            }
            break;
        case 47:
            if (fn_80253DD0(lbl_8047AA60[4]) == 3) {
                fn_80253DB0(lbl_8047AA60[4], 5, 0);
                lbl_8063ECE2 = 48;
            }
            break;
        case 48:
            if (fn_80253DD0(lbl_8047AA60[4]) == 3) {
                lbl_8063ECE2 = 45;
                fn_80253DF0(lbl_8047AA60[4], 8, 0);
                fn_80253DF0(lbl_8047AA60[1], 8, 0);
                fn_800598F8(0, 0);
                if (lbl_8063ED90->_0008 == 2) {
                    fn_800599C8(1, 0, 0, 5, 2, 0);
                    fn_800599C8(2, 1, 0, 6, 3, 0);
                    fn_800599C8(3, 2, 0, 7, 9, 0);
                    fn_800599C8(5, 0, 1, 0, 6, 0);
                    fn_800599C8(6, 5, 2, 0, 7, 0);
                    fn_800599C8(7, 6, 3, 0, 9, 0);
                    fn_800599C8(9, 7, 7, 0, 0, 0);
                } else {
                    fn_800599C8(1, 0, 0, 5, 2, 0);
                    fn_800599C8(2, 1, 0, 6, 3, 0);
                    fn_800599C8(3, 2, 0, 7, 4, 0);
                    fn_800599C8(4, 3, 0, 8, 9, 0);
                    fn_800599C8(5, 0, 1, 0, 6, 0);
                    fn_800599C8(6, 5, 2, 0, 7, 0);
                    fn_800599C8(7, 6, 3, 0, 8, 0);
                    fn_800599C8(8, 7, 4, 0, 9, 0);
                    fn_800599C8(9, 8, 8, 0, 0, 0);
                }
                lbl_8063ED0C = 1;
                lbl_8063ED9C = 0;
                lbl_8063EDA0 = 0;
                lbl_8063EDBD = 0;
                fn_80253E10(lbl_8047AA60[0], 4, 0.0f);
            }
            break;
        case 49:
            if (fn_80253DD0(lbl_8047AA88[0]) == 3) {
                fn_80056274();
                lbl_8063ECE2 = 50;
                lbl_8063ED04 = getFrameCount(30.0f);
            }
            break;
        case 50:
            if (fn_80253DD0(lbl_8047AA88[0]) == 3) {
                fn_80253DF0(lbl_8047AA88[0], 8, 0);
                fn_80253DF0(lbl_8047AA60[0], 8, 0);
                fn_80253DF0(lbl_8047AA60[4], 8, 0);
                fn_80253DF0(lbl_8047AA60[1], 8, 0);
                fn_800F92D8();
                fn_80057FB4(1);
                lbl_8063ECE2 = 113;
                fn_80253E10(lbl_8047AA60[0], 4, 0.0f);
                if (lbl_8063ED9C <= 5 && lbl_8063EDA0 <= 5) {
                    lbl_8063ED9C--;
                    lbl_8063EDA0--;
                    Unk800570E8 met;
                    OSCalendarTime date;
                    OSTicksToCalendarTime(OSGetTime(), &date);
                    for (u8 i = 0; i < 6; i++) {
                        BoxPokemon *given = Pokemon_GetBoxPokemon(lbl_8063ED90->_575c[0]._004[lbl_8063ED9C].mon());
                        Unk80058EA0_1FC *mon = &lbl_8063ED90->_3bac[0]._1fc[i];
                        if (BoxPokemon_GetValue(mon->boxMon(), 0, NULL) == BoxPokemon_GetValue(given, 0, NULL) &&
                            lbl_8063ED90->_3bac[0]._1fc[i]._8a_7) {
                            fn_80150FA8(3903, TRUE);
                            Unk80058EA0_1FC_00 *taken = reinterpret_cast<Unk80058EA0_1FC_00 *>(
                                Pokemon_GetBoxPokemon(lbl_8063ED90->_61b4[0]._004[lbl_8063EDA0].mon()));
                            lbl_8063ED90->_3bac[0]._1fc[i]._00 = *taken;
                            BoxPokemon *boxMon = lbl_8063ED90->_3bac[0]._1fc[i].boxMon();
                            if (fn_80056BD4(boxMon)) {
                                met._0 = date.year - 2000;
                                met._2 = date.mon + 1;
                                met._4 = date.mday;
                                met._6 = BoxPokemon_GetValue(boxMon, 160, NULL);
                                met._8 = BoxPokemon_GetValue(boxMon, 7, NULL);
                                fn_802503D8(21270, met._c);
                                fn_800570E8(boxMon, &met);
                                break;
                            }
                        }
                    }
                    if (fn_80162A90(409) == 1) {
                        for (u8 i = 37; i < 43; i++) {
                            if (lbl_8063ED90->_3bac[0]._544_7_1 == (u8)fn_800E5224(0, i)) {
                                for (u8 j = 0; j < 6; j++) {
                                    Unk80058EA0 *team = fn_800E5AD0(i);
                                    team->_1fc[j] = lbl_8063ED90->_3bac[0]._1fc[j];
                                    team->_1fc[j]._8a_7 = 1;
                                }
                                break;
                            }
                        }
                        fn_80056274();
                        lbl_8063ECE2 = 54;
                    }
                }
            }
            break;
        case 54:
            if (fn_800562F8()) {
                fn_80080D90();
                fn_800578BC();
                fn_80162940(6, 5, TRUE);
                fn_80162940(608, 0, TRUE);
                lbl_8063F640->fn_802267A8(2100);
            }
            break;
        case 93:
            fn_800598F8(0, 0);
            fn_800579FC(1);
            lbl_8063ED04 = getFrameCount(30.0f);
            fn_80253DF0(lbl_8047AA88[1], 8, 1);
            fn_80253DB0(lbl_8047AA88[1], 35, 0);
            lbl_8063ECE4 = 22;
            fn_80253DF0(lbl_8047AA60[0], 8, 1);
            fn_80253DB0(lbl_8047AA60[0], 2, 0);
            fn_800562BC();
            lbl_8063ECE2 = 94;
            break;
        case 94:
            if (fn_80253DD0(lbl_8047AA88[1]) == 3) {
                fn_800598F8(0, 0);
                fn_800599C8(1, 0, 0, 0, 0, 0);
                fn_80253DB0(lbl_8047AA88[1], 16, 0);
                lbl_8063ECE2 = 95;
            }
            break;
        case 95:
            lbl_8063ECE8 = fn_80059A6C(0, 1, 0, 1);
            lbl_8063ECEC = lbl_8063ECE8 & 0xFFFF;
            if (lbl_8063ECE8 & 0x80000000) {
                fn_80253DB0(lbl_8047AA88[1], 33, 0);
                lbl_8063ECE2 = 96;
            }
            break;
        case 96:
            fn_80056274();
            if (fn_80253DD0(lbl_8047AA88[1]) == 3) {
                fn_80253DB0(lbl_8047AA60[0], 1, 0);
                fn_80253DB0(lbl_8047AA88[1], 28, 0);
                fn_80057FB4(1);
                lbl_8063ECE2 = 97;
            }
            break;
        case 97:
            if (fn_80253DD0(lbl_8047AA88[1]) == 3) {
                fn_80253DF0(lbl_8047AA88[1], 8, 0);
                fn_80253DF0(lbl_8047AA60[0], 8, 0);
                fn_8008AFB4(lbl_8063ED90->_0016, lbl_8063ED90);
                lbl_8063ECE2 = 113;
            }
            break;
        case 30:
            fn_8008A2D4();
            fn_8008A390();
            fn_8008AA2C();
            lbl_8063ECE2 = 31;
            // fallthrough
        case 31:
            fn_800563EC(33, FALSE);
            fn_800598F8(0, 0);
            lbl_8063ED0C = 3;
            lbl_8063ED04 = getFrameCount(30.0f);
            fn_80253DF0(lbl_8047AA70[11], 8, 1);
            fn_80253DB0(lbl_8047AA70[11], 0, 0);
            fn_80253DF0(lbl_8047AA70[11], 2, 0x808080FF);
            fn_80253E10(lbl_8047AA70[6], 4, 20.0f);
            fn_80253DF0(lbl_8047AA70[6], 8, 1);
            fn_80253DB0(lbl_8047AA70[6], 8, 0);
            lbl_8063ECE4 = 18;
            fn_80253DF0(lbl_8047AA60[0], 8, 1);
            fn_80253DB0(lbl_8047AA60[0], 2, 0);
            fn_80253DF0(lbl_8047AA60[2], 8, 1);
            fn_80253DB0(lbl_8047AA60[2], 2, 0);
            lbl_8063ED31 = 3;
            fn_800562BC();
            lbl_8063ECE2 = 32;
            lbl_8063EE3C = 0;
            if (lbl_8063ED90->_0014 == 7 || lbl_8063ED90->_0014 == 13) {
                lbl_8063EE3C = fn_8008D5D8();
            }
            break;
        case 32:
            if (fn_80253DD0(lbl_8047AA70[6]) == 3) {
                lbl_8063ECE2 = 33;
                fn_800598F8(0, 0);
                if (fn_8008A4B4() && fn_8008A418()) {
                    fn_800599C8(1, 0, 0, 2, 3, 0);
                    fn_800599C8(2, 0, 1, 0, 3, 0);
                    fn_800599C8(3, 1, 0, 30, 30, 0);
                    fn_800599C8(30, 3, 3, 0, 0, 0);
                } else if (!fn_8008A4B4() && !fn_8008A418()) {
                    fn_800599C8(3, 0, 0, 0, 30, 0);
                    fn_800599C8(30, 3, 0, 0, 0, 0);
                } else if (!fn_8008A4B4() && fn_8008A418()) {
                    fn_800599C8(2, 0, 0, 0, 3, 0);
                    fn_800599C8(3, 2, 0, 0, 30, 0);
                    fn_800599C8(30, 3, 0, 0, 0, 0);
                } else if (fn_8008A4B4() && !fn_8008A418()) {
                    fn_800599C8(1, 0, 0, 0, 3, 0);
                    fn_800599C8(3, 1, 0, 0, 30, 0);
                    fn_800599C8(30, 3, 0, 0, 0, 0);
                }
            }
            break;
        case 33:
            fn_800599C0(30);
            lbl_8063ECE8 = fn_80059A6C(9, lbl_8063ED0C, 0, 1);
            lbl_8063ECEC = lbl_8063ECE8 & 0xFFFF;
            if (lbl_8063ECE8 & 0x80000000) {
                switch (lbl_8063ECEC) {
                    case 1:
                        if (!fn_8008A4B4()) {
                            fn_8000B170(546, 0, 1.0f);
                        } else {
                            fn_8005A4CC(1);
                            fn_80253DB0(lbl_8047AA70[6], 3, 0);
                            fn_80253DB0(lbl_8047AA60[2], 2, 0);
                            lbl_8063ED0C = 1;
                            lbl_8063ECE2 = 34;
                        }
                        break;
                    case 2:
                        if (!fn_8008A418()) {
                            fn_8000B170(546, 0, 1.0f);
                        } else {
                            fn_8005A4CC(1);
                            fn_80253DB0(lbl_8047AA70[6], 4, 0);
                            fn_80253DB0(lbl_8047AA60[2], 2, 0);
                            lbl_8063ED0C = 2;
                            lbl_8063ECE2 = 34;
                        }
                        break;
                    case 3:
                        if (lbl_8063EE3C) {
                            fn_8000B170(546, 0, 1.0f);
                        } else {
                            fn_8005A4CC(1);
                            fn_80253DB0(lbl_8047AA70[6], 5, 0);
                            fn_80253DB0(lbl_8047AA60[2], 2, 0);
                            lbl_8063ED0C = 3;
                            lbl_8063ECE2 = 34;
                        }
                        break;
                    case 30:
                    case 0xFFFF:
                        fn_80253DB0(lbl_8047AA70[6], 6, 0);
                        fn_80253DB0(lbl_8047AA60[2], 1, 0);
                        lbl_8063ED0C = 4;
                        lbl_8063ECE2 = 34;
                        break;
                }
            } else {
                switch (lbl_8063ECEC) {
                    case 1:
                        fn_80253DB0(lbl_8047AA70[6], 0, 0);
                        fn_80253DB0(lbl_8047AA60[2], 2, 0);
                        lbl_8063ED0C = 1;
                        break;
                    case 2:
                        fn_80253DB0(lbl_8047AA70[6], 1, 0);
                        fn_80253DB0(lbl_8047AA60[2], 2, 0);
                        lbl_8063ED0C = 2;
                        break;
                    case 3:
                        fn_80253DB0(lbl_8047AA70[6], 2, 0);
                        fn_80253DB0(lbl_8047AA60[2], 2, 0);
                        lbl_8063ED0C = 3;
                        break;
                    case 30:
                        fn_80253DB0(lbl_8047AA70[6], 6, 0);
                        fn_80253DB0(lbl_8047AA60[2], 0, 0);
                        lbl_8063ED0C = 4;
                        break;
                }
            }
            break;
        case 34:
            if (lbl_8063ED90->_0010 != 1000 || fn_800E5224(6, -1) >= 6) {
                fn_80056274();
            }
            if (!--lbl_8063ED04) {
                fn_80253DB0(lbl_8047AA60[2], 3, 0);
                fn_80253DB0(lbl_8047AA60[0], 1, 0);
                fn_80253DB0(lbl_8047AA70[6], 7, 0);
                lbl_8063ECE2 = 35;
                lbl_8063ED04 = getFrameCount(30.0f);
            }
            break;
        case 35:
            if (fn_80253DD0(lbl_8047AA70[6]) == 3) {
                lbl_8063ED04 = getFrameCount(30.0f);
                fn_80253E10(lbl_8047AA70[6], 4, -20.0f);
                fn_80253DF0(lbl_8047AA70[11], 8, 0);
                fn_80253DF0(lbl_8047AA70[6], 8, 0);
                fn_80253DF0(lbl_8047AA60[0], 8, 0);
                fn_80253DF0(lbl_8047AA60[2], 8, 0);
                fn_8008AA2C();
                switch (lbl_8063ED0C) {
                    case 1:
                        lbl_8063ECE2 = 20;
                        if (lbl_8063ED90->_009a == 1) {
                            lbl_8063ED0C = 1;
                        } else {
                            if (lbl_8063ED90->_009a == 2) {
                                lbl_8063ED0C = 2;
                            }
                        }
                        lbl_8063ED31 = 1;
                        break;
                    case 2:
                        lbl_8063ECE2 = 25;
                        if (lbl_8063ED90->_0008 == 2) {
                            lbl_8063ED0C = 1;
                        } else {
                            if (lbl_8063ED90->_0008 == 1) {
                                lbl_8063ED0C = 2;
                            }
                        }
                        lbl_8063ED31 = 2;
                        break;
                    case 3:
                        lbl_8063ECE2 = 0;
                        if (lbl_8063ED90->_0010 == 1000) {
                            fn_80162940(24, 2, TRUE);
                            if (fn_800E5224(13, -1) < 6) {
                                lbl_8063ECE2 = 36;
                            } else {
                                fn_800E6228(2, 0, 0, TRUE);
                                lbl_8063ED31 = 0;
                            }
                        } else {
                            if (!fn_800E5224(7, -1)) {
                                fn_80162940(24, 2, TRUE);
                            } else {
                                fn_80162940(24, 1, TRUE);
                            }
                            fn_800E6228(2, 0, 0, TRUE);
                            lbl_8063ED31 = 0;
                        }
                        if (lbl_8063ECE2 != 36) {
                            fn_80056458(1);
                        }
                        break;
                    case 4:
                        if (lbl_8063ED90->_0010 == 1009) {
                            if (lbl_8063ED90->_0014 == 13) {
                                lbl_8063ECE2 = 15;
                            } else {
                                lbl_8063ECE2 = 8;
                                lbl_8063ED31 = 0;
                            }
                        } else {
                            lbl_8063ECE2 = 8;
                            lbl_8063ED31 = 0;
                        }
                        break;
                }
            }
            break;
        case 113:
            lbl_8063ED98 = 0;
            fn_800598F8(0, 0);
            fn_800579FC(1);
            lbl_8063ED04 = getFrameCount(30.0f);
            fn_8007F90C();
            fn_800562BC();
            fn_8000B170(42, 0, 1.0f);
            lbl_8063ECE2 = 115;
            lbl_8063ED00 = 2.0f;
            break;
        case 117: {
            s32 step = 30;
            fn_80253DF0(lbl_8047AA88[2], 8, 1);

            if ((lbl_8063ED8C -= step) >= 0.0f) {
                lbl_8047AB58._00[0] += step;
                lbl_8047AB58._00[1] += step;
                lbl_8047AB58._00[2] += step;
                lbl_8047AB58._00[3] += step;
                lbl_8047AB38._00[0] -= step;
                lbl_8047AB38._00[1] -= step;
                lbl_8047AB38._00[2] -= step;
                lbl_8047AB38._00[3] -= step;
            }
            fn_800E71B0(0, lbl_8047AB58);
            fn_800E71B0(1, lbl_8047AB38);

            lbl_8063ED00 -= deltaTime;
            if (fn_80059A6C(0x4000000, 0, 0, 1)) {
                fn_8000B170(543, 0, 1.0f);
                lbl_8063ED00 = -1.0f;
            }
            if (lbl_8063ED00 < 0.0f) {
                fn_80253DB0(lbl_8047AA88[2], 3, 0);
                lbl_8063ECE2 = 114;
            }
        } break;
        case 114:
            fn_800E7044();
            lbl_8063ECE2 = 116;
            break;
        case 116: {
            const Unk803FBA48 *left = NULL;
            const Unk803FBA48 *right = NULL;
            if (lbl_8063ED90->_3bac[0]._000._020._0 >= 1 && lbl_8063ED90->_3bac[0]._000._020._0 <= 12) {
                left = &lbl_803FBA48[lbl_8063ED90->_3bac[0]._000._020._0 - 1];
            }
            if (lbl_8063ED90->_4984[0]._000._020._0 >= 1 && lbl_8063ED90->_4984[0]._000._020._0 <= 12) {
                right = &lbl_803FBA48[lbl_8063ED90->_4984[0]._000._020._0 - 1];
            }
            lbl_8063ED78 = left->_00;
            lbl_8063ED80 = left->_04;
            lbl_8063ED7C = right->_08;
            lbl_8063ED84 = right->_0c;
            if (lbl_8063ED6C > 0.0f) {
                lbl_8063ED6C -= 0.6f;
            }
            if (lbl_8063ED70 < 0.0f) {
                lbl_8063ED70 += 0.6f;
            }
            GSvec position(-3.5f + lbl_8063ED70 + lbl_8063ED78, lbl_8063ED80, 0.0f);
            GSvec rotation(0.0f, 0.8f + lbl_8063EE08, 0.0f);
            GSvec scale(left->_10, left->_10, left->_10);
            fn_8003881C(lbl_8063ED68->_08[0], &position);
            fn_80038AD0(lbl_8063ED68->_08[0], &rotation);
            fn_80038950(lbl_8063ED68->_08[0], &scale);
            fn_80039090(lbl_8063ED68->_08[0], left->_14, 0.0f);
            position.set(3.5f + lbl_8063ED6C + lbl_8063ED7C, lbl_8063ED84, 0.0f);
            rotation.set(0.0f, -0.8f + lbl_8063EE18, 0.0f);
            scale.set(right->_10, right->_10, right->_10);
            fn_8003881C(lbl_8063ED68->_08[1], &position);
            fn_80038AD0(lbl_8063ED68->_08[1], &rotation);
            fn_80038950(lbl_8063ED68->_08[1], &scale);
            fn_80039090(lbl_8063ED68->_08[1], right->_14, 0.0f);
            if (fn_8008B344()) {
                GScolor<u8> color(0, 0, 0, 255);
                fn_8003C4BC(lbl_8063ED68->_08[1], color);
                fn_8008B3A8();
            }
            lbl_8063ED74--;
            if (lbl_8063ED74 < 16) {
                lbl_8063ED88 = lbl_80640D28[lbl_8063ED74 / 2];
            }
            if (lbl_8063ED74 == 0) {
                lbl_8063ECE2 = 118;
            }
            lbl_8063EDD0 = getFrameCount(300.0f);
        } break;
        case 118: lbl_8063ECE2 = 119; break;
        case 119:
            if (!fn_8000B5A8() && --lbl_8063EDD0 <= 0) {
                lbl_8063ED98 = 1;
            }
            if (fn_80059A6C(0x4000000, 0, 0, 1)) {
                if (!lbl_8063ED98) {
                    fn_8000B170(543, 0, 1.0f);
                }
                lbl_8063ED98 = 1;
            }
            if (lbl_8063ED98) {
                if (lbl_8063ED90->_0010 == 1007 && lbl_8063ED90->_0014 == 11) {
                    lbl_8063ECE2 = 105;
                    fn_8005018C(2, 2.0f);
                    fn_8000B170(563, 0, 1.0f);
                    lbl_8063ED48 = 6;
                    lbl_8063ED04 = getFrameCount(120.0f);
                    break;
                }
                if (lbl_8063ED70 > -10.0f) {
                    lbl_8063ED70 -= 0.6f;
                }
                if (lbl_8063ED6C < 10.0f) {
                    lbl_8063ED6C += 0.6f;
                }
                GSvec left(-3.5f + lbl_8063ED70 + lbl_8063ED78, lbl_8063ED80, 0.0f);
                fn_8003881C(lbl_8063ED68->_08[0], &left);
                GSvec right(3.5f + lbl_8063ED6C + lbl_8063ED7C, lbl_8063ED84, 0.0f);
                fn_8003881C(lbl_8063ED68->_08[1], &right);
                if (lbl_8063ED6C >= 10.0f) {
                    fn_80056274();
                    fn_80253DF0(lbl_8047AA88[2], 8, 0);
                    lbl_8063ECE2 = 120;
                    lbl_8063ED04 = getFrameCount(30.0f);
                }
            }
            break;
        case 121:
            fn_8000B46C(42, 0);
            if (!--lbl_8063ED04) {
                switch (lbl_8063ED90->_0010) {
                    case 1003: lbl_8063ECE2 = 71; break;
                    case 1008: lbl_8063ECE2 = 129; break;
                    default:   lbl_8063ECE2 = 98; break;
                }
                lbl_8063ED04 = getFrameCount(30.0f);
                fn_80057FB4(1);
            }
            break;
        case 122:
            fn_800598F8(0, 0);
            fn_800579FC(1);
            lbl_8063ED04 = getFrameCount(30.0f);
            fn_80253DF0(lbl_8047AA88[2], 8, 1);
            fn_80253DB0(lbl_8047AA88[2], 0, 0);
            fn_80253DF0(lbl_8047AA88[9], 8, 1);
            fn_80253DB0(lbl_8047AA88[9], 8, 0);
            fn_800562BC();
            lbl_8063ECE2 = 124;
            break;
        case 125: {
            s32 step = 30;

            if ((lbl_8063ED8C -= step) >= 0.0f) {
                lbl_8047AB58._00[0] += step;
                lbl_8047AB58._00[1] += step;
                lbl_8047AB58._00[2] += step;
                lbl_8047AB58._00[3] += step;
                lbl_8047AB38._00[0] -= step;
                lbl_8047AB38._00[1] -= step;
                lbl_8047AB38._00[2] -= step;
                lbl_8047AB38._00[3] -= step;
            }
            fn_800E71B0(0, lbl_8047AB58);
            fn_800E71B0(1, lbl_8047AB38);

            if (fn_80059A6C(0x4000000, 0, 0, 1)) {
                fn_8000B170(543, 0, 1.0f);
                lbl_8063ECE2 = 123;
            }
        } break;
        case 123:
            fn_800E7044();
            lbl_8063ECE2 = 126;
            break;
        case 126:
            lbl_8063ECE2 = 127;
            lbl_8063ED04 = getFrameCount(60.0f);
            break;
        case 127:
            fn_80056274();
            if (fn_80059A6C(0x4000000, 0, 0, 1)) {
                fn_8000B170(543, 0, 1.0f);
                fn_80253DF0(lbl_8047AA88[2], 8, 0);
                lbl_8063ECE2 = 128;
            }
            break;
        case 128:
            if (!--lbl_8063ED04) {
                fn_80057FB4(1);
            }
            break;
        case 98:
            fn_800563EC(10, FALSE);
            lbl_8063ED0C = 1;
            lbl_8063ED40 = 0;
            lbl_8063ED44 = 0;
            lbl_8063ED28 = 120;
            fn_8008AA2C();
            fn_800598F8(0, 0);
            fn_800579FC(1);
            for (s32 i = 0; i < 6; i++) {
                lbl_8047B100[i] = lbl_8063ED90->_1ffc[0]._1fc[i];
            }

            lbl_8063ED04 = getFrameCount(30.0f);
            lbl_8063ECE2 = 99;
            lbl_8063ED38 = fn_8015F690()->_4c;
            fn_80253DF0(lbl_8047AA88[6], 8, 1);
            fn_80253DB0(lbl_8047AA88[6], 13, 0);
            fn_80253DF0(lbl_8047AA88[7], 8, 1);
            fn_80253DB0(lbl_8047AA88[7], 13, 0);
            fn_80253DF0(lbl_8047AA88[12], 8, 1);
            fn_80253DB0(lbl_8047AA88[12], 4, 0);
            fn_80253DF0(lbl_8047AA88[14], 8, 1);
            fn_80253DB0(lbl_8047AA88[14], 4, 0);
            fn_80253E10(lbl_8047AA88[14], 3, 312.0f);
            lbl_8063ECE4 = 8;
            fn_80253DF0(lbl_8047AA60[0], 8, 1);
            fn_80253DB0(lbl_8047AA60[0], 2, 0);
            for (s32 i = 0; i < 6; i++) {
                if (lbl_8063ED90->_3bac[0]._1fc[i]._8a_7 == 1) {
                    lbl_8063ED40++;
                }
            }
            for (s32 i = 0; i < 6; i++) {
                if (lbl_8063ED90->_4984[0]._1fc[i]._8a_7 == 1) {
                    lbl_8063ED44++;
                }
            }
            {
                s32 i;
                BOOL found = FALSE;
                for (i = 0; i < 6; i++) {
                    if (BoxPokemon_GetValue(lbl_8063ED90->_3bac[0]._1fc[0].boxMon(), 160, NULL) <= 5) {
                        found = TRUE;
                    }
                }
                if (!found) {
                    lbl_8063EDBC = 1;
                }
                fn_800562BC();
            }
            break;
        case 100:
            if (!--lbl_8063ED04) {
                lbl_8063ECE2 = 101;
                lbl_8063ED04 = getFrameCount(30.0f);
                fn_800598F8(0, 0);
                if (lbl_8063ED40 == 1) {
                    fn_800599C8(1, 0, 0, 0, 0, 0);
                } else {
                    if (lbl_8063ED40 == 2) {
                        fn_800599C8(1, 0, 0, 2, 0, 0);
                        fn_800599C8(2, 0, 1, 0, 0, 0);
                    } else {
                        if (lbl_8063ED40 == 3) {
                            fn_800599C8(1, 0, 0, 2, 3, 0);
                            fn_800599C8(2, 0, 1, 0, 0, 0);
                            fn_800599C8(3, 1, 0, 0, 0, 0);
                        } else {
                            if (lbl_8063ED40 == 4) {
                                fn_800599C8(1, 0, 0, 2, 3, 0);
                                fn_800599C8(2, 0, 1, 0, 4, 0);
                                fn_800599C8(3, 1, 0, 4, 0, 0);
                                fn_800599C8(4, 2, 3, 0, 0, 0);
                            } else {
                                if (lbl_8063ED40 == 5) {
                                    fn_800599C8(1, 0, 0, 2, 3, 0);
                                    fn_800599C8(2, 0, 1, 0, 4, 0);
                                    fn_800599C8(3, 1, 0, 4, 5, 0);
                                    fn_800599C8(4, 2, 3, 0, 0, 0);
                                    fn_800599C8(5, 3, 0, 0, 0, 0);
                                } else {
                                    if (lbl_8063ED40 == 6) {
                                        fn_800599C8(1, 0, 0, 2, 3, 0);
                                        fn_800599C8(2, 0, 1, 0, 4, 0);
                                        fn_800599C8(3, 1, 0, 4, 5, 0);
                                        fn_800599C8(4, 2, 3, 0, 6, 0);
                                        fn_800599C8(5, 3, 0, 6, 0, 0);
                                        fn_800599C8(6, 4, 5, 0, 0, 0);
                                    }
                                }
                            }
                        }
                    }
                }
            }
            break;
        case 101:
            if (!lbl_8063ED23) {
                lbl_8063ECE8 = fn_80059A6C(64, lbl_8063ED0C, 0, 1);
            } else if (lbl_8063ED23 == 1) {
                lbl_8063ECE8 = fn_80059A6C(72, 20, 0, 1);
            } else {
                lbl_8063ECE8 = fn_80059A6C(56, lbl_8063ED0C, 0, 1);
            }
            lbl_8063ECEC = lbl_8063ECE8 & 0xFFFF;
            if (!lbl_8063ED23 && (lbl_8063ECE8 & 0x4000)) {
                s32 index = (lbl_8063ECE8 & 0xF) - 1;
                if (lbl_8063ED48 != lbl_8063ED18) {
                    lbl_8063ECE2 = 103;
                } else if (!lbl_8047AAF8[index]) {
                    for (s32 i = 0; i < 6; i++) {
                        if (lbl_8063ED18 - 1 == lbl_8047AAC8[i]) {
                            lbl_8047AAF8[i] = 0;
                        }
                    }

                    lbl_8063ED18--;
                } else {
                    lbl_8047AAF8[index] = 0;
                    lbl_8063ED18--;
                    for (s32 i = 0; i < 6; i++) {
                        if (lbl_8047AAC8[i] > lbl_8047AAC8[index]) {
                            lbl_8047AAC8[i]--;
                        }
                    }
                }
            } else if (lbl_8063ECE8 & 0x80000000) {
                if (!lbl_8063ED23) {
                    s32 index = (lbl_8063ECE8 & 0xF) - 1;
                    if (lbl_8063ED40 > index && index < 20 && index < 6) {
                        lbl_8063EDE4 = index + 6;
                        fn_80253DB0(lbl_8047AA88[6], (u16)lbl_8063EDE4, 0);
                        if (lbl_8063ED48 > lbl_8063ED18 && !lbl_8047AAF8[index]) {
                            lbl_8047AAC8[index] = lbl_8063ED18++;
                        }
                        if (lbl_8047AAF8[index]) {
                            lbl_8047AAF8[index] = 0;
                            lbl_8063ED18--;
                            for (s32 i = 0; i < 6; i++) {
                                if (lbl_8047AAC8[i] > lbl_8047AAC8[index]) {
                                    lbl_8047AAC8[i]--;
                                }
                            }

                            lbl_8063EDD4 = 6;
                            if (lbl_8063ED48 == lbl_8063ED18) {
                                lbl_8063ED23 = 0;
                            }
                            lbl_8063EDE8 = lbl_8063ECE8 - 1;
                            fn_80253DB0(lbl_8047AA88[6], (u16)lbl_8063EDE8, 0);
                        } else {
                            lbl_8047AAF8[index] = 1;
                            if (lbl_8063ED48 == lbl_8063ED18) {
                                lbl_8063ED23 = 1;
                                fn_800598F8(0, 0);
                                fn_800599C8(20, 0, 0, 25, 0, 0);
                                fn_800599C8(25, 0, 20, 0, 0, 0);
                                fn_80253DB0(lbl_8047AA88[12], 0, 0);
                            }
                        }
                    }
                } else if (lbl_8063ED23 == 1) {
                    lbl_8063ECEC = lbl_8063ECE8 & 0xFFFF;
                    switch (lbl_8063ECEC) {
                        case 1:
                        case 20:
                            fn_8005A4CC(1);
                            fn_80253DB0(lbl_8047AA88[12], 1, 0);
                            lbl_8063ED23 = 2;
                            fn_80253DB0(lbl_8047AA88[12], 2, 0);
                            break;
                        case 2:
                        case 25:
                        case 0x4001:
                        case 0x4002:
                        case 0x4014:
                        case 0x4019:
                            fn_8005A4CC(2);
                            fn_80253DB0(lbl_8047AA88[12], 6, 0);

                            for (s32 i = 0; i < 6; i++) {
                                if (lbl_8063ED18 - 1 == lbl_8047AAC8[i]) {
                                    lbl_8047AAF8[i] = 0;
                                }
                            }

                            lbl_8063ED18--;
                            lbl_8063EDD4 = 6;
                            lbl_8063ED0C = 1;
                            lbl_8063ED23 = 0;
                            lbl_8063ECE2 = 100;
                            fn_80253DB0(lbl_8047AA88[12], 2, 0);
                            break;
                    }
                }
            } else if (lbl_8063ECE8) {
                if (!lbl_8063ED23) {
                    if (lbl_8063ED40 >= lbl_8063ECE8) {
                        fn_80253DB0(lbl_8047AA88[12], 2, 0);
                        lbl_8063EDE8 = lbl_8063ECE8 - 1;
                        fn_80253DB0(lbl_8047AA88[6], (u16)lbl_8063EDE8, 0);
                        lbl_8063ED0C = lbl_8063ECE8;
                    }
                } else if (lbl_8063ED23 == 1) {
                    lbl_8063ECEC = lbl_8063ECE8 & 0xFFFF;
                    switch (lbl_8063ECEC) {
                        case 1:
                        case 20: fn_80253DB0(lbl_8047AA88[12], 0, 0); break;
                        case 2:
                        case 25: fn_80253DB0(lbl_8047AA88[12], 5, 0); break;
                    }
                }
            } else {
                if (!--lbl_8063ED2C) {
                    lbl_8063ED2C = getFrameCount(30.0f);
                    if (lbl_8063ED4C > lbl_8063ED1C) {
                        lbl_8063ED1C++;
                    }
                    if (lbl_8063ED4C == lbl_8063ED1C && lbl_8063ED24 != 2) {
                        lbl_8063ED24 = 2;
                    }
                }
                if (lbl_8063ED23 == 2 && lbl_8063ED24 == 2 && !--lbl_8063ED04) {
                    lbl_8063ED04 = getFrameCount(30.0f);
                    fn_80253DB0(lbl_8047AA60[0], 1, 0);
                    fn_80253DB0(lbl_8047AA88[6], 12, 0);
                    fn_80253DB0(lbl_8047AA88[7], 12, 0);
                    lbl_8063ECE2 = 105;
                    fn_8005018C(2, 2.0f);
                    fn_8000B170(563, 0, 1.0f);
                    lbl_8063ED04 = getFrameCount(120.0f);
                    for (s32 i = lbl_8063ED48; i < 6; i++) {
                        lbl_8063ED90->_044c[0]._1fc[i]._8a_7 = 0;
                        memset(&lbl_8063ED90->_044c[0]._1fc[i]._00, 0, sizeof(Unk80058EA0_1FC_00));
                        lbl_8063ED90->_1ffc[0]._1fc[i]._8a_7 = 0;
                        memset(&lbl_8063ED90->_1ffc[0]._1fc[i]._00, 0, sizeof(Unk80058EA0_1FC_00));
                    }
                }
            }
            break;
        case 103:
            fn_80253DB0(lbl_8047AA88[14], 3, 0);
            fn_80253DB0(lbl_8047AA60[0], 1, 0);
            fn_80253DB0(lbl_8047AA88[6], 12, 0);
            fn_80253DB0(lbl_8047AA88[7], 12, 0);
            fn_800F9404(lbl_8047B100[lbl_8063ED0C - 1].boxMon(), NULL, lbl_8063ED0C - 1, fn_80089D50, NULL);
            lbl_8063ECE2 = 104;
            break;
        case 104:
            if (fn_80253DD0(lbl_8047AA88[6]) == 3) {
                fn_80253DF0(lbl_8047AA88[6], 8, 0);
                fn_80253DF0(lbl_8047AA88[7], 8, 0);
                fn_80253DF0(lbl_8047AA60[0], 8, 0);
                if (fn_800F95AC() == 0xFFFFFFFE) {
                    fn_80253DF0(lbl_8047AA88[6], 8, 1);
                    fn_80253DF0(lbl_8047AA88[7], 8, 1);
                    fn_80253DF0(lbl_8047AA60[0], 8, 1);
                    fn_80253DB0(lbl_8047AA88[6], 13, 0);
                    fn_80253DB0(lbl_8047AA88[7], 13, 0);
                    fn_80253DB0(lbl_8047AA60[0], 2, 0);
                    fn_80253DB0(lbl_8047AA88[14], 4, 0);
                    lbl_8063ECE2 = 100;
                }
            }
            break;
        case 105:
            if (!--lbl_8063ED04) {
                if (lbl_8063ED90->_0010 == 1007 && lbl_8063ED90->_0014 == 11) {
                    fn_80080D90();
                }
                fn_80057FB4(1);
                lbl_8063ECE2 = 106;
                lbl_8063ED04 = getFrameCount(30.0f);
                switch (lbl_8063ED90->_009a) {
                    case 1: {
                        s32 highest = 30;
                        for (s32 i = 0; i < lbl_8063ED48; i++) {
                            s32 level = BoxPokemon_GetValue(lbl_8063ED90->_1ffc[0]._1fc[i].boxMon(), 160, NULL);
                            if (level > highest) {
                                highest = level;
                            }
                        }
                        break;
                    }
                    case 2: fn_8011E0AC(50); break;
                    case 3: break;
                    case 4: fn_8011E158(5); break;
                }
                for (s32 i = 0; i < lbl_8063ED48; i++) {
                    lbl_8063ED90->_044c[0]._1fc[i] = lbl_8063ED90->_1ffc[0]._1fc[i];
                }
                lbl_8063ED90->_1224[0]._1fc[0] = lbl_8063ED90->_2dd4[0]._1fc[0];
                lbl_8063ED90->_1224[0]._1fc[1] = lbl_8063ED90->_2dd4[0]._1fc[1];
                lbl_8063ED90->_1224[0]._1fc[2] = lbl_8063ED90->_2dd4[0]._1fc[2];
                lbl_8063ED90->_1224[0]._1fc[3] = lbl_8063ED90->_2dd4[0]._1fc[3];
                lbl_8063ED90->_1224[0]._1fc[4] = lbl_8063ED90->_2dd4[0]._1fc[4];
                lbl_8063ED90->_1224[0]._1fc[5] = lbl_8063ED90->_2dd4[0]._1fc[5];
            }
            break;
        case 107:
            fn_80056458(1);
            fn_80089F50(lbl_8063ED90->_0010);
            break;
        case 108:
            fn_80253DF0(lbl_8047AA88[8], 8, 1);
            fn_80253DB0(lbl_8047AA88[8], 13, 0);
            fn_80253DF0(lbl_8047AA60[2], 8, 1);
            fn_80253DB0(lbl_8047AA60[2], 2, 0);
            lbl_8063ECE2 = 109;
            lbl_8063ED04 = getFrameCount(30.0f);
            break;
        case 109:
            if (fn_80253DD0(lbl_8047AA88[8]) == 3) {
                lbl_8063ECE2 = 110;
                fn_800598F8(0, 0);
                fn_800834E0Inline(1, fn_8008BFAC(1, 1), fn_8008BFAC(1, 2), fn_8008BFAC(1, 3), fn_8008BFAC(1, 4));
                fn_800834E0Inline(2, fn_8008BFAC(2, 1), fn_8008BFAC(2, 2), fn_8008BFAC(2, 3), fn_8008BFAC(2, 4));
                fn_800834E0Inline(3, fn_8008BFAC(3, 1), fn_8008BFAC(3, 2), fn_8008BFAC(3, 3), fn_8008BFAC(3, 4));
                fn_800834E0Inline(4, fn_8008BFAC(4, 1), fn_8008BFAC(4, 2), fn_8008BFAC(4, 3), fn_8008BFAC(4, 4));
                fn_800834E0Inline(5, fn_8008BFAC(5, 1), fn_8008BFAC(5, 2), fn_8008BFAC(5, 3), fn_8008BFAC(5, 4));
                fn_800834E0Inline(6, fn_8008BFAC(6, 1), fn_8008BFAC(6, 2), fn_8008BFAC(6, 3), fn_8008BFAC(6, 4));
                fn_800834E0Inline(7, fn_8008BFAC(7, 1), fn_8008BFAC(7, 2), fn_8008BFAC(7, 3), fn_8008BFAC(7, 4));
                fn_800834E0Inline(8, fn_8008BFAC(8, 1), fn_8008BFAC(8, 2), fn_8008BFAC(8, 3), fn_8008BFAC(8, 4));
                fn_800834E0Inline(9, fn_8008BFAC(9, 1), fn_8008BFAC(9, 2), fn_8008BFAC(9, 3), fn_8008BFAC(9, 4));
                fn_800834E0Inline(10, fn_8008BFAC(10, 1), fn_8008BFAC(10, 2), fn_8008BFAC(10, 3), fn_8008BFAC(10, 4));
                fn_800834E0Inline(11, fn_8008BFAC(11, 1), fn_8008BFAC(11, 2), fn_8008BFAC(11, 3), fn_8008BFAC(11, 4));
                fn_800834E0Inline(12, fn_8008BFAC(12, 1), fn_8008BFAC(12, 2), fn_8008BFAC(12, 3), fn_8008BFAC(12, 4));
                fn_800834E0Inline(30, fn_8008BFAC(13, 1), fn_8008BFAC(13, 2), fn_8008BFAC(13, 3), fn_8008BFAC(13, 4));
            }
            break;
        case 110:
            fn_800599C0(30);
            lbl_8063ECE8 = fn_80059A6C(1, lbl_8063ED0C, 0, 1);
            lbl_8063ECEC = lbl_8063ECE8 & 0xFFFF;
            if (lbl_8063ECE8 & 0x80000000) {
                switch (lbl_8063ECEC) {
                    case 30:
                    case 0xFFFF:
                        fn_80253DB0(lbl_8047AA60[2], 1, 0);
                        lbl_8063ECE2 = 111;
                        break;
                }
            } else {
                switch (lbl_8063ECEC) {
                    case 1:
                        fn_80253DB0(lbl_8047AA88[8], 0, 0);
                        fn_80253DB0(lbl_8047AA60[2], 2, 0);
                        lbl_8063ED0C = 1;
                        break;
                    case 2:
                        fn_80253DB0(lbl_8047AA88[8], 1, 0);
                        fn_80253DB0(lbl_8047AA60[2], 2, 0);
                        lbl_8063ED0C = 2;
                        break;
                    case 3:
                        fn_80253DB0(lbl_8047AA88[8], 2, 0);
                        fn_80253DB0(lbl_8047AA60[2], 2, 0);
                        lbl_8063ED0C = 3;
                        break;
                    case 4:
                        fn_80253DB0(lbl_8047AA88[8], 3, 0);
                        fn_80253DB0(lbl_8047AA60[2], 2, 0);
                        lbl_8063ED0C = 4;
                        break;
                    case 5:
                        fn_80253DB0(lbl_8047AA88[8], 4, 0);
                        fn_80253DB0(lbl_8047AA60[2], 2, 0);
                        lbl_8063ED0C = 5;
                        break;
                    case 6:
                        fn_80253DB0(lbl_8047AA88[8], 5, 0);
                        fn_80253DB0(lbl_8047AA60[2], 2, 0);
                        lbl_8063ED0C = 6;
                        break;
                    case 7:
                        fn_80253DB0(lbl_8047AA88[8], 6, 0);
                        fn_80253DB0(lbl_8047AA60[2], 2, 0);
                        lbl_8063ED0C = 7;
                        break;
                    case 8:
                        fn_80253DB0(lbl_8047AA88[8], 7, 0);
                        fn_80253DB0(lbl_8047AA60[2], 2, 0);
                        lbl_8063ED0C = 8;
                        break;
                    case 9:
                        fn_80253DB0(lbl_8047AA88[8], 8, 0);
                        fn_80253DB0(lbl_8047AA60[2], 2, 0);
                        lbl_8063ED0C = 9;
                        break;
                    case 10:
                        fn_80253DB0(lbl_8047AA88[8], 9, 0);
                        fn_80253DB0(lbl_8047AA60[2], 2, 0);
                        lbl_8063ED0C = 10;
                        break;
                    case 30:
                        fn_80253DB0(lbl_8047AA88[8], 14, 0);
                        fn_80253DB0(lbl_8047AA60[2], 0, 0);
                        lbl_8063ED0C = 30;
                        break;
                }
            }
            break;
        case 111:
            if (fn_80253DD0(lbl_8047AA60[2]) == 3) {
                fn_80253DB0(lbl_8047AA60[2], 3, 0);
                fn_80253DB0(lbl_8047AA88[8], 12, 0);
                lbl_8063ECE2 = 112;
                lbl_8063ED04 = getFrameCount(30.0f);
            }
            break;
        case 112:
            if (fn_80253DD0(lbl_8047AA60[2]) == 3) {
                fn_80253DF0(lbl_8047AA88[8], 8, 0);
                fn_80253DF0(lbl_8047AA60[2], 8, 0);
                lbl_8063ECE2 = 100;
                lbl_8063ED0C = 1;
            }
            break;
        case 144:
            lbl_8063ED0C = 7;
            fn_800598F8(0, 0);
            fn_800579FC(1);
            fn_80253DF0(lbl_8047AA88[13], 8, 1);
            fn_80253DB0(lbl_8047AA88[13], 15, 0);
            lbl_8063ECE4 = 2;
            fn_80253DF0(lbl_8047AA60[0], 8, 1);
            fn_80253DB0(lbl_8047AA60[0], 2, 0);
            fn_800562BC();
            lbl_8063ECE2 = 145;
            lbl_8063ED04 = getFrameCount(30.0f);
            if (!lbl_8063EDC4 && lbl_8063ED90->_0016 == 1) {
                lbl_8063EDC4 = 1;
                if (lbl_8063ED90->_0008 == 2) {
                    for (s32 i = 0; i < 20; i++) {
                        lbl_8063ED90->_001c[50 + i] = random32(GSmath::getRandSeed()) % 4;
                        if (i % 2 == 1) {
                            if (lbl_8063ED90->_001c[49 + i] == lbl_8063ED90->_001c[50 + i]) {
                                lbl_8063ED90->_001c[49 + i] = 0;
                                lbl_8063ED90->_001c[50 + i] = 0;
                            } else if (lbl_8063ED90->_001c[49 + i] > lbl_8063ED90->_001c[50 + i]) {
                                lbl_8063ED90->_001c[50 + i] = 0;
                            } else {
                                lbl_8063ED90->_001c[49 + i] = 0;
                            }
                        }
                    }
                } else if (lbl_8063ED90->_0008 == 1) {
                    for (s32 i = 0; i < 20; i++) {
                        lbl_8063ED90->_001c[50 + i] = random32(GSmath::getRandSeed()) % 5;
                        if (i % 2 == 1) {
                            if (lbl_8063ED90->_001c[49 + i] == lbl_8063ED90->_001c[50 + i]) {
                                lbl_8063ED90->_001c[49 + i] = 0;
                                lbl_8063ED90->_001c[50 + i] = 0;
                            } else if (lbl_8063ED90->_001c[49 + i] > lbl_8063ED90->_001c[50 + i]) {
                                lbl_8063ED90->_001c[50 + i] = 0;
                            } else {
                                lbl_8063ED90->_001c[49 + i] = 0;
                            }
                        }
                    }
                }
            }
            break;
        case 145:
            if (fn_80253DD0(lbl_8047AA88[13]) == 3) {
                lbl_8063ECE2 = 146;
                fn_80253DB0(lbl_8047AA88[13], 6, 0);
            }
            break;
        case 146:
            lbl_8063ECE8 = fn_80059A6C(0, lbl_8063ED0C, 0, 1);
            lbl_8063ECEC = lbl_8063ECE8 & 0xFFFF;
            if ((lbl_8063ECE8 & 0x80000000) && lbl_8063ECEC != 0xFFFF) {
                fn_80253DB0(lbl_8047AA88[13], 13, 0);
                lbl_8063ECE2 = 147;
                lbl_8063ED0C = 7;
            }
            break;
        case 147:
            fn_80056274();
            if (fn_80253DD0(lbl_8047AA88[13]) == 3) {
                fn_80253DB0(lbl_8047AA60[0], 1, 0);
                fn_80253DB0(lbl_8047AA88[13], 28, 0);
                fn_80057FB4(1);
                lbl_8063ECE2 = 148;
            }
            break;
        case 148:
            if (fn_80253DD0(lbl_8047AA88[13]) == 3) {
                fn_80253DF0(lbl_8047AA88[13], 8, 0);
                fn_80253DF0(lbl_8047AA60[0], 8, 0);
                switch (lbl_8063ED0C) {
                    case 1: break;
                    case 7:
                        if (lbl_8063ED90->_0016 <= 5) {
                            lbl_8063ED90->_4984[0] = lbl_8063ED90->_6c0c[lbl_8063ED90->_0016 - 1];
                            Unk8011C974 *settings = lbl_8063ED90;
                            Unk8011C974_0158 *opponent = &settings->_0158[settings->_0016 - 1];
                            settings->_0118._00[0] = opponent->_0;
                            settings->_0118._00[1] = opponent->_2;
                            settings->_0118._04[0] = opponent->_4[0];
                            settings->_0118._04[1] = opponent->_4[1];
                            settings->_0118._04[2] = opponent->_4[2];
                            settings->_0118._04[3] = opponent->_4[3];
                            settings->_0118._08[0] = opponent->_8[0];
                            settings->_0118._08[1] = opponent->_8[1];
                            settings->_0118._08[2] = opponent->_8[2];
                            settings->_0118._08[3] = opponent->_8[3];
                            lbl_8063ED90->_0118._0c = lbl_8063ED90->_0158[lbl_8063ED90->_0016 - 1]._c;
                            fn_8011C99C(2, &lbl_8063ED90->_4984[0]);
                            lbl_8063ECE2 = 113;
                        } else if (fn_80083184(0) == 1) {
                            lbl_8063ECE2 = 113;
                        } else {
                            fn_80080D90();
                            fn_800578BC();
                            fn_801332E8(2);
                            fn_8007C3E0(FALSE);
                            lbl_8063F640->fn_802267A8(2100);
                        }
                        break;
                }
            }
            break;
    }
}

// TODO Name: draw of the scene.
void fn_80089BE8() {
    fn_8005A44C();
    if (lbl_8063ED68->_18) {
        static_cast<Unk80203950 *>(GSmenuModule::getInstance())->_118 = lbl_8063ED68->_18;
    }
}

// TODO Name: empty.
void fn_80089C20() {}

// TODO Name: creates the model of the trainer of a team.
void fn_80089C24(u16 arg0, s32 index) {
    if (lbl_8063ED68->_08[index]) {
        return;
    }
    lbl_8063ED68->_08[index] = fn_8003E1BC(fn_8003E15C());
    if (index == 0) {
        fn_8003D304(lbl_8063ED68->_08[index],
                    reinterpret_cast<Unk8003D304 *>(&lbl_8063ED90->_3bac[0]._000._020),
                    TRUE,
                    lbl_8063ED90->_3bac[0]._000._1ee);
    } else if (index == 1) {
        fn_8003D304(lbl_8063ED68->_08[index],
                    reinterpret_cast<Unk8003D304 *>(&lbl_8063ED90->_4984[0]._000._020),
                    TRUE,
                    lbl_8063ED90->_4984[0]._000._1ee);
    } else if (index == 2) {
        fn_8003D304(lbl_8063ED68->_08[index],
                    reinterpret_cast<Unk8003D304 *>(&lbl_8063ED90->_3bac[1]._000._020),
                    TRUE,
                    lbl_8063ED90->_3bac[1]._000._1ee);
    } else if (index == 3) {
        fn_8003D304(lbl_8063ED68->_08[index],
                    reinterpret_cast<Unk8003D304 *>(&lbl_8063ED90->_4984[1]._000._020),
                    TRUE,
                    lbl_8063ED90->_4984[1]._000._1ee);
    }
    fn_8003D48C(lbl_8063ED68->_08[index], TRUE);
}

// TODO Name: callback of fn_800F9404, the next or previous Pokemon among those of lbl_8047B100.
BoxPokemon *fn_80089D50(BoxPokemon *, u32 *index, BOOL isPrevious) {
    BoxPokemon *boxMon;
    u32 i = *index;
    if (isPrevious) {
        do {
            if (i == 0) {
                i = lbl_8063ED40;
            }
            i--;
            boxMon = lbl_8047B100[i].boxMon();
        } while (!BoxPokemon_GetValue(boxMon, MON_DATA_SPECIES, NULL));
        *index = i;
        return boxMon;
    }
    do {
        i++;
        if (i == lbl_8063ED40) {
            i = 0;
        }
        boxMon = lbl_8047B100[i].boxMon();
    } while (!BoxPokemon_GetValue(boxMon, MON_DATA_SPECIES, NULL));
    *index = i;
    return boxMon;
}

// TODO Name: callback of fn_800F9404, the next or previous Pokemon of the team that lbl_8063ECEC selects.
BoxPokemon *fn_80089E24(BoxPokemon *, u32 *index, BOOL isPrevious) {
    fn_8015F6E0();
    u32 i = *index;
    u32 count;
    Unk8011C974_575C *team;
    if (lbl_8063ECEC >= 1 && lbl_8063ECEC <= 4) {
        team = &lbl_8063ED90->_575c[0];
    } else if (lbl_8063ECEC >= 5 && lbl_8063ECEC <= 8) {
        team = &lbl_8063ED90->_61b4[0];
    }
    count = lbl_8063ED90->_0008 == 2 ? 3 : 4;
    BoxPokemon *boxMon;
    if (isPrevious) {
        do {
            if (i == 0) {
                i = count;
            }
            i--;
            boxMon = Pokemon_GetBoxPokemon(team->_004[i].mon());
        } while (!fn_80056BD4(boxMon) || fn_80056E2C(boxMon));
        *index = i;
        return boxMon;
    }
    do {
        i++;
        if (i == count) {
            i = 0;
        }
        boxMon = Pokemon_GetBoxPokemon(team->_004[i].mon());
    } while (!fn_80056BD4(boxMon) || fn_80056E2C(boxMon));
    *index = i;
    return boxMon;
}

// TODO Name: copies the battle rules of the colosseum for the level rule, and leaves the scene.
void fn_80089F50(u32) {
    s32 row = fn_8008A5D4();
    u32 isLevel50 = 0;
    if (lbl_8063ED90->_009a == 2) {
        isLevel50 = 1;
    }
    u8 rule = lbl_8063CE34._60.fn_80397EE0(row, isLevel50);
    lbl_8063ED90->_008a._02 = lbl_8063CE34._5c.fn_80397910(rule);
    lbl_8063ED90->_008a._04 = lbl_8063CE34._5c.fn_80397944(rule);
    lbl_8063ED90->_008a._06 = lbl_8063CE34._5c.fn_80397978(rule);
    lbl_8063ED90->_008a._08 = lbl_8063CE34._5c.fn_803979AC(rule);
    lbl_8063ED90->_008a._0a = lbl_8063CE34._5c.fn_803979E0(rule);
    lbl_8063ED90->_008a._0c_0 = lbl_8063CE34._5c.fn_80397A14(rule);
    lbl_8063ED90->_008a._0c_1 = lbl_8063CE34._5c.fn_80397A4C(rule);
    lbl_8063ED90->_008a._0c_2 = lbl_8063CE34._5c.fn_80397A84(rule);
    lbl_8063ED90->_008a._0c_3 = lbl_8063CE34._5c.fn_80397ABC(rule);
    lbl_8063ED90->_008a._0c_4 = lbl_8063CE34._5c.fn_80397AF4(rule);
    lbl_8063ED90->_008a._0c_5 = lbl_8063CE34._5c.fn_80397B2C(rule);
    lbl_8063ED90->_008a._0c_6 = lbl_8063CE34._5c.fn_80397B64(rule);
    lbl_8063ED90->_008a._0c_7 = lbl_8063CE34._5c.fn_80397B9C(rule);
    lbl_8063ED90->_008a._0c_9 = lbl_8063CE34._5c.fn_80397BD4(rule);
    fn_800578BC();
    lbl_8063F640->fn_802267A8(lbl_8063ED90->_0010);
}

// TODO Name: runs the introduction of a battle: starts it, updates it, then ends it.
BOOL fn_8008A124(s32 step) {
    switch (step) {
        case 0:
            GSfsys::loadFsys(1007);
            fn_8007FA58();
            fn_80080B58Inline();
            fn_80089C24(lbl_8063ED90->_3bac[0]._000._020._0, 0);
            fn_80089C24(lbl_8063ED90->_4984[0]._000._020._0, 1);
            lbl_8063ECE2 = 116;
            return TRUE;
        case 1: fn_800834E0(0.0f); return lbl_8063ECE2 == 118;
        default:
            fn_80080D90();
            if (lbl_8063ECDC) {
                fn_801E37F0(lbl_8063ECDC);
                delete lbl_8063ED68->_18;
                fn_80055E30(lbl_8063ECDC);
                lbl_8063ECDC = NULL;
            }
            if (lbl_8063ED68) {
                delete lbl_8063ED68;
            }
            lbl_8063ED68 = NULL;
            GSfsys::fn_80249890(1007);
            GScache::freeFsysCacheEntries(1007);
            return TRUE;
    }
}

// TODO Name: gives the scene of the models to the module of the menus.
void fn_8008A27C() {
    if (lbl_8063ED68->_18) {
        static_cast<Unk80203950 *>(GSmenuModule::getInstance())->_118 = lbl_8063ED68->_18;
    }
}
