#pragma once

#include ".unsorted/800400E8.hpp"
#include ".unsorted/80050324.hpp"
#include ".unsorted/801FB42C.hpp"
#include ".unsorted/8024052C.hpp"
#include "gs/GScolor.hpp"

class GScamera;
class GSobject;
struct Unk80036F88;

// size: 0x10
struct Unk800354D8 {
    /* 0x0 */ f32 _0[4];
};

// size: 0xB4
struct Unk80035380 {
    /* 0x00 */ u8 _00;
    /* 0x01 */ bool _01;
    /* 0x02 */ u8 _02;
    /* 0x04 */ GScamera *_04;
    /* 0x08 */ u32 _08;
    /* 0x0C */ Unk800354D8 _0c;
    /* 0x1C */ eftseq::AnimNode<f32> _1c[4];
    /* 0xAC */ Unk80036F88 *_ac;
    /* 0xB0 */ GSobject *_b0;

    Unk80035380();

    // The edges in pixels, defined in 8002ABE8.cpp
    f32 getPixelX0();
    f32 getPixelY0();
    f32 getPixelX1();
    f32 getPixelY1();
};

// size: 0x6B4
struct Unk80033090 {
    /* 0x000 */ Unk80035380 _000[2];
    /* 0x168 */ u8 _168;
    /* 0x16C */ f32 _16c;
    /* 0x170 */ u8 _170;
    /* 0x171 */ u8 _171;
    /* 0x174 */ f32 _174;
    /* 0x178 */ s32 _178;
    /* 0x17C */ u8 _17c;
    /* 0x180 */ GSvec2 _180;
    /* 0x188 */ u8 _188;
    /* 0x18C */ f32 _18c;
    /* 0x190 */ s32 _190;
    /* 0x194 */ u8 _194;
    /* 0x198 */ GSvec2 _198;
    /* 0x1A0 */ s32 _1a0;
    /* 0x1A4 */ u8 _1a4;
    /* 0x1A5 */ u8 _1a5;
    /* 0x1A8 */ GSvec2 _1a8;
    /* 0x1B0 */ GSvec2 _1b0;
    /* 0x1B8 */ f32 _1b8;
    /* 0x1BC */ f32 _1bc;
    /* 0x1C0 */ f32 _1c0;
    /* 0x1C4 */ f32 _1c4;
    /* 0x1C8 */ f32 _1c8;
    /* 0x1CC */ f32 _1cc;
    /* 0x1D0 */ f32 _1d0;
    /* 0x1D4 */ f32 _1d4;
    /* 0x1D8 */ f32 _1d8;
    /* 0x1DC */ GScolor<u8> _1dc;
    /* 0x1E0 */ s32 _1e0;
    /* 0x1E4 */ s32 _1e4;
    /* 0x1E8 */ f32 _1e8;
    /* 0x1EC */ f32 _1ec;
    /* 0x1F0 */ f32 _1f0;
    /* 0x1F4 */ f32 _1f4;
    /* 0x1F8 */ f32 _1f8;
    /* 0x1FC */ f32 _1fc;
    /* 0x200 */ s32 _200;
    /* 0x204 */ eftseq::AnimNodeShake _204;
    /* 0x264 */ eftseq::AnimNodeShake _264;
    /* 0x2C4 */ eftseq::AnimNode<f32> _2c4[6];
    /* 0x39C */ eftseq::AnimNodeSpring _39c;
    /* 0x45C */ eftseq::AnimNodeSpring _45c;
    /* 0x51C */ eftseq::AnimNodeSpring _51c;
    /* 0x5DC */ eftseq::AnimNode<f32> _5dc;
    /* 0x600 */ eftseq::AnimNode<f32> _600;
    /* 0x624 */ eftseq::AnimNode<f32> _624;
    /* 0x648 */ eftseq::AnimNode<f32> _648;
    /* 0x66C */ eftseq::AnimNode<f32> _66c;
    /* 0x690 */ eftseq::AnimNode<GScolor<u8> > _690;

    Unk80033090();
};

// size: >= 0x4A4
struct Unk8063F410 {
    /* 0x000 */ u8 unk000[0x10];
    /* 0x010 */ u32 _10;
    /* 0x014 */ u8 unk014[0x3D8];
    /* 0x3EC */ Unk801FB80C *_3ec;
    /* 0x3F0 */ GXColor *_3f0;
    /* 0x3F4 */ u8 unk3f4[0x18];
    /* 0x40C */ u8 _40c;
    /* 0x40D */ u8 _40d;
    /* 0x40E */ u8 _40e;
    /* 0x40F */ u8 _40f;
    /* 0x410 */ u8 unk410[0x8];
    /* 0x418 */ s32 _418;
    /* 0x41C */ u8 unk41c[0x8];
    /* 0x424 */ Vec2 _424;
    /* 0x42C */ f32 _42c;
    /* 0x430 */ u8 _430;
    /* 0x431 */ u8 _431;
    /* 0x434 */ s32 _434;
    /* 0x438 */ GSvec2 _438;
    /* 0x440 */ f32 _440;
    /* 0x444 */ f32 _444;
    /* 0x448 */ u8 _448;
    /* 0x44C */ s32 _44c;
    /* 0x450 */ f32 _450;
    /* 0x454 */ u8 _unk454[0x4];
    /* 0x458 */ f32 _458;
    /* 0x45C */ f32 _45c;
    /* 0x460 */ u8 _460;
    /* 0x461 */ u8 _461;
    /* 0x462 */ u16 _462;
    /* 0x464 */ u8 _unk464[0x4];
    /* 0x468 */ u8 _468;
    /* 0x469 */ u8 _unk469[0xB];
    /* 0x474 */ f32 _474;
    /* 0x478 */ f32 _478;
    /* 0x47C */ u8 _unk47c[0x18];
    /* 0x494 */ u8 _494;
    /* 0x495 */ u8 _495;
    /* 0x496 */ u8 _496;
    /* 0x497 */ u8 _497;
    /* 0x498 */ u8 _unk498[0x4];
    /* 0x49C */ u32 _49c;
    /* 0x4A0 */ void *_4a0;

    void set_40e(u8 arg0) {
        if (_418 != 0) {
            _40e = arg0;
        } else {
            _40e = 0;
        }
    }

    GXColor *getColor(Unk801FB80C *entry) {
        return entry->_1 ? &_3f0[entry->_0] : NULL;
    }
};

extern Unk8063F410 *lbl_8063F410;

void fn_80032FE8();
void fn_8003301C();
void fn_80033020();
Unk80033090 *fn_80033088();
void fn_80033488(Unk80033090 *manager);
void fn_80033494(Unk80033090 *manager);
void fn_800334A0(Unk80033090 *manager, f32 deltaTime);
Unk80035380 *fn_80033B7C(Unk80033090 *manager, u16 index);
s32 fn_80033B98(Unk80033090 *manager, u32 id);
void fn_80033C0C(Unk80033090 *manager);
void fn_80033C6C(Unk80033090 *manager);
void fn_800340D0(Unk80033090 *manager, f32 x0, f32 y0, f32 x1, f32 y1);
void fn_80034170(Unk80033090 *manager, f32 y);
void fn_80034280(Unk80033090 *manager, f32 x);
void fn_80034390(Unk80033090 *manager, f32 x0, f32 y0, f32 x1, f32 y1, f32 duration, u32 easing);
void fn_80034494(Unk80033090 *manager, f32 y, f32 duration, u32 easing);
void fn_8003452C(Unk80033090 *manager, f32 x, f32 duration, u32 easing);
void fn_800345C4(Unk80033090 *manager, f32 arg1, s32 arg2, f32 arg3, u32 arg4);
void fn_80034630(Unk80033090 *manager, f32 arg1, s32 arg2, f32 arg3, u32 arg4);
void fn_8003469C(Unk80033090 *manager, f32 arg1, f32 arg2, f32 arg3, s32 arg4, f32 arg5, f32 arg6, u32 arg7);
void fn_800347BC(Unk80033090 *manager, f32 arg1, f32 arg2, f32 arg3, s32 arg4, f32 arg5, f32 arg6, u32 arg7);
void fn_800348BC(Unk80033090 *manager, s32 mode);
void fn_80034918();
s32 fn_80034930(Unk80033090 *manager);
void fn_800349B4(Unk80033090 *manager);
void fn_80034A00(Unk80033090 *manager);
void fn_80034A38(Unk80033090 *manager, s32 arg1);
void fn_80034AB8(Unk80033090 *manager, f32 arg1);
void fn_80034B10(Unk80033090 *manager, GScolor<u8> *color);
void fn_80034B34(Unk80033090 *manager, f32 arg1, f32 arg2);
void fn_80034B40(Unk80033090 *manager, f32 arg1);
void fn_80034B48(Unk80033090 *manager, f32 arg1, f32 arg2);
void fn_80034B54(Unk80033090 *manager, s32 mode, const GScolor<u8> *target, f32 duration, u32 easing);
void fn_80034BA0(Unk80033090 *manager, f32 arg1, f32 arg2, s32 mode, f32 duration, u32 easing);
void fn_80034C30(Unk80033090 *manager, f32 arg1, s32 mode, f32 duration, u32 easing);
void fn_80034C88(Unk80033090 *manager, f32 arg1, f32 arg2, s32 mode, f32 duration, u32 easing);
void fn_80034D18(Unk80033090 *manager, f32 arg1, f32 duration, u32 easing);
void fn_80034D68(Unk80033090 *manager, f32 arg1, f32 arg2, f32 arg3, s32 arg4, f32 arg5, f32 arg6, u32 arg7);
void fn_80034E68(Unk80033090 *manager, bool arg1);
void fn_80034EA0(Unk80033090 *manager, f32 value);
void fn_80034EDC(Unk80033090 *manager, f32 value, f32 duration, u32 easing);
void fn_80034F48(Unk80033090 *manager);
void fn_80034FA4(Unk80033090 *manager, bool arg1);
void fn_80034FAC(Unk80033090 *manager, f32 value);
void fn_8003500C(Unk80033090 *manager, f32 value, f32 duration, u32 easing);
void fn_80035078(Unk80033090 *manager, bool arg1);
void fn_80035080(Unk80033090 *manager, s32 value);
void fn_800350A0(Unk80033090 *manager, u8 value);
void fn_800350B4(Unk80033090 *manager, f32 x, f32 y);
void fn_80035148(Unk80033090 *manager, f32 x, f32 y, f32 duration, u32 easing);
void fn_80035228(Unk80033090 *manager);
void fn_80035278(Unk80033090 *manager, bool arg1);
void fn_80035280(Unk80033090 *manager, f32 value);
void fn_800352AC(Unk80033090 *manager, s32 value);
void fn_800352CC(Unk80033090 *manager, u8 value);
void fn_800352E0(Unk80033090 *manager, u8 value, f32 duration, u32 easing);
void fn_80035354(f32 *value);
u32 fn_800353F4(Unk80035380 *viewport);
void fn_800353FC(Unk80035380 *viewport, u32 id);
void fn_800354D8(Unk80035380 *viewport, const Unk800354D8 *rect);
void fn_800354FC(Unk80035380 *viewport, f32 x0, f32 y0, f32 x1, f32 y1);
void fn_80035628(Unk80035380 *viewport);
void fn_80035690(Unk80035380 *viewport, f32 x0, f32 y0, f32 x1, f32 y1, f32 duration, u32 easing);
void fn_80035828(Unk80035380 *viewport, f32 deltaTime);
void fn_800358C8(Unk80035380 *viewport);
s32 fn_80035914(Unk80035380 *viewport);
GScamera *fn_80035970(Unk80035380 *viewport);
void fn_80035A40(Unk80035380 *viewport, Unk80036F88 *arg1);
void fn_80035A48(Unk80035380 *viewport, GSobject *object);
void fn_80035A50(Unk80035380 *viewport, s32 arg1);
void fn_80035AB8(Unk80035380 *viewport);
