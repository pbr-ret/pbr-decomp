#pragma once

#include ".unsorted/80050324.hpp"
#include "gs/GSmath.hpp"

class GScamera;
struct Unk80036F88;

// size: 0x8
struct Unk800404F8 {
    /* 0x0 */ Unk80036F88 *_0;
    /* 0x4 */ u32 _4;
};

struct Unk80040EA4;

// size: 0x78
struct Unk800404A8 {
    /* 0x00 */ u8 _00;
    /* 0x04 */ u32 _04;
    /* 0x08 */ f32 _08;
    /* 0x0C */ f32 _0c;
    /* 0x10 */ s32 _10;
    /* 0x14 */ GSvec _14;
    /* 0x20 */ GSvec _20;
    /* 0x2C */ GSvec _2c;
    /* 0x38 */ GSvec _38;
    /* 0x44 */ GSvec _44;
    /* 0x50 */ f32 _50;
    /* 0x54 */ Unk80040EA4 *_54;
    /* 0x58 */ Unk800404F8 _58[4];
};

// size: 0x6FC
struct Unk80040EA4 {
    /* 0x000 */ u8 _000;
    /* 0x001 */ u8 _001;
    /* 0x002 */ u8 _002;
    /* 0x003 */ u8 _003;
    /* 0x004 */ eftseq::AnimNode<f32> _004[12];
    /* 0x1B4 */ eftseq::AnimNodeShake _1b4[5];
    /* 0x394 */ eftseq::AnimNodeShake _394;
    /* 0x3F4 */ eftseq::AnimNodeShake _3f4;
    /* 0x454 */ eftseq::AnimNodeShake _454;
    /* 0x4B4 */ u32 _4b4;
    /* 0x4B8 */ u32 _4b8;
    /* 0x4BC */ u32 _4bc;
    /* 0x4C0 */ f32 _4c0;
    /* 0x4C4 */ u32 _4c4;
    /* 0x4C8 */ f32 _4c8;
    /* 0x4CC */ f32 _4cc;
    /* 0x4D0 */ f32 _4d0;
    /* 0x4D4 */ u32 _4d4;
    /* 0x4D8 */ f32 _4d8;
    /* 0x4DC */ f32 _4dc;
    /* 0x4E0 */ f32 _4e0;
    /* 0x4E4 */ f32 _4e4;
    /* 0x4E8 */ Unk800404A8 _4e8[4];
    /* 0x6C8 */ f32 _6c8;
    /* 0x6CC */ GScamera *_6cc;
    /* 0x6D0 */ u32 _6d0;
    /* 0x6D4 */ f32 _6d4;
    /* 0x6D8 */ f32 _6d8;
    /* 0x6DC */ f32 _6dc;
    /* 0x6E0 */ f32 _6e0;
    /* 0x6E4 */ f32 _6e4;
    /* 0x6E8 */ f32 _6e8;
    /* 0x6EC */ f32 _6ec;
    /* 0x6F0 */ f32 _6f0;
    /* 0x6F4 */ f32 _6f4;
    /* 0x6F8 */ u8 _6f8;

    Unk80040EA4();

    // Out of line in unit 8002BB44 as fn_8002CA78 and fn_8002CAB4.

    void set4E0(f32 value) {
        _4e0 = value;
        _004[0].fn_80050388();
        _001 = 1;
    }

    f32 get4E0() {
        return _4e0;
    }
};

// size: 0x37E4
struct Unk80040274 {
    /* 0x0 */ u8 _0;
    /* 0x4 */ Unk80040EA4 _4[8];

    Unk80040274();
};

void fn_800400E8(GSvec *out, const GSvec *from, const GSvec *to, f32 t);
void fn_80040134();
void fn_80040174();
void fn_800401A0();
Unk80040274 *fn_800401F4();
void fn_800401FC(Unk80040274 *manager, Unk80036F88 *object);
u32 fn_800402D4(Unk80040274 *manager);
void fn_80040358(Unk80040274 *manager, u32 id);
Unk80040EA4 *fn_80040384(Unk80040274 *manager, u32 id);
void fn_800403B0(Unk80040274 *manager, f32 t);
void fn_80040434(Unk80040274 *manager);
void fn_800404A8(Unk800404A8 *controller, Unk80040EA4 *owner);
BOOL fn_800404F8(Unk800404A8 *controller, s32 slotIndex, GSvec *out);
void fn_80040580(Unk800404A8 *controller);
void fn_80040588(Unk800404A8 *controller, BOOL force);
f32 fn_800407B0(const Unk800404A8 *controller);
void fn_80040928(Unk800404A8 *controller, const GSvec *position);
void fn_80040950(Unk800404A8 *controller);
s32 fn_80040960(Unk800404A8 *controller, GSvec *out, const GSvec *point);
void fn_80040AE0(Unk800404A8 *controller, Unk80036F88 *object, u32 kind, const GSvec *offset);
void fn_80040B10(Unk800404A8 *controller, const GSvec *offset);
void fn_80040B38(
    Unk800404A8 *controller, Unk80036F88 *object, u32 kind, Unk80036F88 *object2, u32 kind2, f32 radius, GSvec *offset);
Unk80036F88 *fn_80040B7C(const Unk800404A8 *controller, s32 slotIndex);
void fn_80040BA4(Unk800404A8 *controller, s32 mode);
void fn_80040BE4(Unk800404A8 *controller, const GSvec *position);
f32 fn_80040C38(const Unk800404A8 *controller);
void fn_80040CAC(Unk800404A8 *out, Unk800404A8 *from, Unk800404A8 *to, f32 t);
void fn_80040E48(Unk800404A8 *controller, Unk80036F88 *object);
void fn_80040FA0(Unk80040EA4 *camera);
void fn_80041064(Unk80040EA4 *camera);
void fn_80041070(Unk80040EA4 *camera, f32 fovY, f32 duration, u32 easing);
void fn_800410AC(Unk80040EA4 *camera, const GSvec &position);
void fn_800410BC(Unk80040EA4 *camera, const GSvec &position);
void fn_8004111C(Unk80040EA4 *camera, f32 yaw, f32 pitch, f32 distance);
GSvec *fn_80041204(Unk80040EA4 *camera);
void fn_8004120C(Unk80040EA4 *camera, f32 height);
void fn_8004121C(Unk80040EA4 *camera);
void fn_80041228(Unk80040EA4 *camera, Unk800404A8 *controller);
f32 fn_80041524(Unk80040EA4 *camera, const Unk800404A8 *controller);
void fn_80041690(Unk80040EA4 *camera, f32 yaw, u32 pitchMode, f32 threshold, f32 speed, u32 framingMode);
void fn_800416E8(Unk80040EA4 *camera, f32 yaw, f32 threshold, f32 speed);
void fn_8004173C(Unk80040EA4 *camera, u32 pitchMode, f32 threshold, f32 speed);
void fn_80041794(Unk80040EA4 *camera, u32 framingMode, f32 threshold, f32 speed);
void fn_800417E8(Unk80040EA4 *camera, f32 height, f32 threshold, f32 speed);
void fn_800418AC(Unk80040EA4 *camera, u32 flags);
void fn_80041950(Unk80040EA4 *camera, f32 height, f32 duration, u32 easing);
void fn_8004198C(Unk80040EA4 *camera, Unk80036F88 *object, u32 kind, const GSvec *offset);
void fn_800419E4(Unk80040EA4 *camera, const GSvec *newOffset);
void fn_80041A88(Unk80040EA4 *camera, f32 yaw, f32 pitch, f32 distance);
void fn_80041AE0(Unk80040EA4 *camera, f32 arg1, s32 arg2, f32 arg3, u32 arg4);
void fn_80041AF8(Unk80040EA4 *camera, f32 arg1, s32 arg2, f32 arg3, u32 arg4);
void fn_80041B10(Unk80040EA4 *camera, f32 arg1, s32 arg2, f32 arg3, u32 arg4);
void fn_80041B28(Unk80040EA4 *camera, f32 arg1, s32 arg2, f32 arg3, u32 arg4);
void fn_80041B40(Unk80040EA4 *camera, f32 arg1, s32 arg2, f32 arg3, u32 arg4);
GSvec fn_80041B58(Unk80040EA4 *camera, f32 yawOffset, f32 pitch, f32 distance);
void fn_80041ED4(GSvec *position, const GSvec *target);
void fn_8004215C(Unk80040EA4 *camera, f32 yaw, f32 pitch, f32 distance);
void fn_800421F0(Unk80040EA4 *camera, f32 yaw, f32 height, f32 distance);
void fn_8004231C(Unk80040EA4 *camera, f32 yaw, f32 pitch, f32 distance, f32 duration, u32 easing);
void fn_800423D8(Unk80040EA4 *camera, f32 yaw, f32 height, f32 distance, f32 duration, u32 easing);
void fn_80042534(Unk80040EA4 *camera, const GSvec &position);
GSvec *fn_80042590(Unk80040EA4 *camera);
void fn_800425AC(Unk80040EA4 *camera, Unk80036F88 *object, u32 kind, const GSvec *offset);
void fn_800425FC(Unk80040EA4 *camera, f32 distance);
void fn_800426CC(Unk80040EA4 *camera, f32 roll);
f32 fn_80042708(Unk80040EA4 *camera);
void fn_80042710(Unk80040EA4 *camera, f32 roll, f32 duration, u32 easing);
f32 fn_8004274C(Unk80040EA4 *camera);
f32 fn_80042794(Unk80040EA4 *camera);
void fn_8004279C(Unk80040EA4 *camera, f32 distance, f32 duration, u32 easing);
void fn_8004283C(Unk80040EA4 *camera, const GSvec *position, f32 duration, u32 easing);
f32 fn_80042950(Unk80040EA4 *camera, f32 angle, f32 reference);
void fn_80042A0C(Unk80040EA4 *camera, f32 height, f32 duration, u32 easing);
void fn_80042A84(Unk80040EA4 *camera, f32 yaw, f32 duration, u32 easing, u32 arg4);
void fn_80042B34(Unk80040EA4 *camera, f32 yaw, f32 pitch, f32 duration, u32 easing, u32 arg5);
void fn_80042CB0(Unk80040EA4 *camera, f32 yaw, f32 duration, u32 easing, u32 arg4);
void fn_80042DC0(Unk80040EA4 *camera, f32 pitch, f32 duration, u32 easing, u32 arg4);
void fn_80042EA8(Unk80040EA4 *camera, const GSvec *position, f32 duration, u32 easing);
void fn_80042F60(Unk80040EA4 *camera, f32 height, f32 duration, u32 easing);
void fn_80042FCC(Unk80040EA4 *camera, Unk80036F88 *object, u32 kind, f32 radius, f32 duration, GSvec *offset);
void fn_80043310(Unk80040EA4 *camera,
                 Unk80036F88 *object,
                 u32 kind,
                 Unk80036F88 *object2,
                 u32 kind2,
                 f32 radius,
                 f32 duration,
                 GSvec *offset);
void fn_8004363C(Unk80040EA4 *camera, Unk80036F88 *object, u32 kind, f32 radius, f32 duration, GSvec *offset);
void fn_80043988(Unk80040EA4 *camera);
f32 fn_800439EC(Unk80040EA4 *camera, Unk80036F88 *object, s32 mode);
f32 fn_80043B10(Unk80040EA4 *camera, s32 mode);
void fn_80043B60(Unk80040EA4 *camera, f32 value);
void fn_80043B68(Unk80040EA4 *camera, f32 deltaTime);
void fn_8004449C(Unk80040EA4 *camera);
u32 fn_800444A0(Unk80040EA4 *camera);
BOOL fn_80044554(Unk80040EA4 *camera, const GSvec *point, GSvec *out);
void fn_80044770(Unk80040EA4 *camera, Unk80036F88 *object);
