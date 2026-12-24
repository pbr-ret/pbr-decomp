#pragma once

// Declarations shared by the scaffolding of 8039A068 and the battle units.
// Each unit moves to its own module header as it is decompiled.

#include "ds/DSbridge.hpp"

#include <revolution/arc.h>
#include <revolution/kpad.h>
#include <revolution/mem.h>
#include <revolution/os.h>

typedef s32 (*Unk80009DB0)(s32 arg0, s32 arg1);

// size: 0x40
struct Unk80009E04 {
    /* 0x00 */ void *_00;
    /* 0x04 */ void *_04;
    /* 0x08 */ void *_08;
    /* 0x0C */ void *_0C;
    /* 0x10 */ void *_10;
    /* 0x14 */ Unk80009DB0 _14;
    /* 0x18 */ u32 _18;
    /* 0x1C */ u32 _1C; // language
    /* 0x20 */ u32 _20;
    /* 0x24 */ u8 _unk24[8];
    /* 0x2C */ u32 _2C;
    /* 0x30 */ f32 _30;
    /* 0x34 */ f32 _34;
    /* 0x38 */ f32 _38;
    /* 0x3C */ MEMAllocator *_3C;
};

// size: 0x10
struct Unk8039A258 {
    /* 0x0 */ KPADStatus *_0;
    /* 0x4 */ f32 _4;
    /* 0x8 */ f32 _8;
    /* 0xC */ u32 _C; // WPAD device type
};

extern "C" {
void fn_8039A080(const Unk80009E04 *info);
void fn_8039A1A8(void);
void fn_8039A22C(void);
s32 fn_8039A258(const Unk8039A258 *controllers);
void fn_8039A29C(void);
s32 fn_8039A3C8(void);
void fn_8039A3E8(BOOL arg0);
void fn_8039A3F4(void);
BOOL fn_8039A3FC(void);
void fn_8039A408(const char *path, void *buffer, u32 size);
void fn_8039A4EC(void);
void fn_8039A520(void);
}

// An entry of Unk803A5C30, indexed by fn_803A6070, fn_803A608C and fn_803A60BC.
// size: 0x68
struct Unk803A6070 {
    /* 0x00 */ OSAlarm _00;
    /* 0x30 */ u8 _unk30[0x38];
};

// Constructed by fn_803A5B78, destroyed by fn_803A5C30. fn_803A5B48 writes it through
// lbl_806405B8.
// size: 0x1F8
struct Unk803A5C30 {
    /* 0x000 */ Unk803A6070 _000[4];
    /* 0x1A0 */ OSAlarm _1a0;
    /* 0x1D0 */ ARCHandle _1d0;
    /* 0x1EC */ u8 _1ec;
    /* 0x1ED */ u8 _unk1ed[0x3];
    // vtable pointer: 0x1F0
    /* 0x1F0 */ u8 *_1f0; // lbl_80473058, destructor fn_803A5C30
    /* 0x1F4 */ u8 _unk1f4[0x4];
};

extern "C" {
extern u8 *lbl_806405A0;
void fn_8039B278(u8 *p, u32 v);
void fn_8039B280(u8 *p, u8 v);
void fn_8039B288(u8 *p, u32 v);
u32 fn_803A3070(u8 *p);
void fn_803A36A0(void);
void fn_803A36A4(void);
void fn_803A36A8(void);
void fn_803A36AC(void);
void fn_803A36B0(void);
void fn_803A36B4(void);
s32 fn_803A3D2C(void);
void fn_803A3D40(void);
u32 fn_803A3D64(u8 *p);
void fn_803A3D78(void);
void fn_803A3D7C(void);
void fn_803A3F94(u8 *p, u32 v);
u8 fn_803A416C(u8 *p);
void fn_803A4764(u8 *p, u32 v);
u32 fn_803A49D8(u8 *p);
u32 fn_803A4C78(u8 *p);
s32 fn_803A4D54(void);
void fn_803A4D5C(u8 *p, u32 v);
void fn_803A4D64(void);
s32 fn_803A4D94(void);
void fn_803A5414(void);
void fn_803A5418(u8 *p, f32 v);
void fn_803A576C(void);
}

namespace nw4r {
namespace ut {
struct List;
void *List_GetNth(const List *pList, u16 n);
} // namespace ut
} // namespace nw4r

extern "C" {
extern MEMAllocator *lbl_8063E80C;
extern const f32 lbl_80642FC4;
void fn_803A3078(u8 *p);
void fn_803A2E70(u8 *p, u32 a);
void fn_803A5F58(u8 *p, u32 a);
u32 fn_803A60BC(u8 *p, u32 a);
void fn_803A5D64(Unk803A5C30 *p);
void *fn_8039A068(u32 size);
void fn_8039A074(void *p);
u8 fn_803A3D34(u8 *p, s32 i);
void fn_803A3D6C(u8 *p, s32 i, u8 v);
u8 fn_803A4C6C(u8 *p);
void fn_803A53F4(u8 *p);
void fn_803A5404(u8 *p);
void fn_803A5514(u8 *p);
void fn_803A575C(u8 *p);
void fn_803A53E0(u8 *p);
}
struct VObj {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18(u8 *a);
};

extern "C" {
extern u8 lbl_80472EF0[];
extern u8 lbl_806405B0[4];
extern u32 lbl_806405A8;
void fn_803A57D4(void *p);
void fn_803A36B8(u8 *p);
void fn_803A58C8(s32 *p);
u32 fn_803A6070(u8 *p, s32 i);
void fn_803A37FC(u8 *p);
void fn_803A3D44(u8 *p);
void fn_803A44C0(u8 *o, u8 *b);
void fn_803A5888(s32 i, s32 a);
u8 fn_803A58A8(s32 *p);
void fn_8039DE00(OSAlarm *alarm, OSContext *context);
}
struct VObj2 {
    virtual void v00();
    virtual void v01(u8 *a);
};

extern "C" {
extern const char *lbl_8063E808;
extern MEMAllocator lbl_8063CEC8;
extern u8 *lbl_806405B8;
void fn_8039B474(u8 *p);
void fn_803A357C(u8 *p);
void fn_803A5D9C(s32 a, s32 b);
void fn_803A5E90(s32 a, s32 b);
void fn_803A3EA4(u8 *p);
u32 fn_803A3F9C(u8 *p, u32 x);
void fn_803A4D68(u8 *p, VObj2 *o);
void fn_8039DEEC(s32 a, s32 b);
void fn_803A4174(u8 *p, u32 m, f32 *v);
void fn_803A5B48(void);
void fn_803A5D6C(OSAlarm *alarm, OSContext *context);
void fn_803A5E60(OSAlarm *alarm, OSContext *context);
u32 fn_803A608C(u8 *p, s32 i, s32 v);
void fn_803A37C4(u8 *p, s32 m, f32 a, f32 b, f32 c);
u8 *fn_8039B238(u8 *p, s32 del);
u8 *fn_803A36D4(u8 *p, s32 del);
u8 *fn_803A4440(u8 *p, s32 del);
u8 *fn_803A4480(u8 *p, s32 del);
void fn_8039BD7C(u8 *p, const Unk8039A258 *controllers);
struct Unk803A50E8;
void fn_803A5208(Unk803A50E8 *p);
u32 fn_803A54B4(s32 *p, s32 v);
void fn_803A5770(s32 *p);
}
struct VObj3 {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
};

extern "C" {
extern u8 *lbl_8063D070[];
void fn_803A3E3C(u8 *p);
void fn_803A41A4(u8 *p);
void fn_803A420C(u8 *p);
void fn_803A4FC0(OSAlarm *alarm, OSContext *context);
extern OSAlarm lbl_8063CEF0[];
extern OSAlarm lbl_8063CFB0[];
s32 fn_803A5804(s32 *p, void *info);
Unk803A50E8 *fn_803A50E8(Unk803A50E8 *p, s32 del);
void fn_803A4274(u8 *p, u8 *arg);
u8 *fn_803A476C(u8 *p, u32 key);
extern u8 lbl_80473058[];
Unk803A5C30 *fn_803A5C30(Unk803A5C30 *p, s32 del);
}
