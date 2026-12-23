#include ".unsorted/8000ADC0.hpp"

#include ".unsorted/800097D8.hpp"
#include ".unsorted/80024914.hpp"
#include ".unsorted/80044F28.hpp"
#include ".unsorted/8005CEAC.hpp"
#include ".unsorted/8007F8C4.hpp"
#include ".unsorted/8011C974.hpp"
#include ".unsorted/80162784.hpp"
#include ".unsorted/8016EFCC.hpp"
#include ".unsorted/801708DC.hpp"
#include ".unsorted/80226364.hpp"
#include ".unsorted/80254460.hpp"
#include ".unsorted/8038F1CC.hpp"
#include "ds/battle/battle_lib.hpp"
#include "ds/battle/battle_system.hpp"
#include "gs/GSmath.hpp"
#include "gs/GSthread.hpp"

#include <string.h>

#include "common.hpp"

// TODO Replace with proper imports
extern "C" {
void *fn_802544D0();
void fn_802549D0();
int fn_80255890(void *);
void fn_802556A8(void *, int, int);
void fn_802554A0(void *, int, int);
u32 fn_802557AC(void *, int);
int fn_802557E0(void *, int);
void fn_80255520(void *, int, f32);
u32 fn_80255738(void *, int);
int fn_80255710(void *, int);
int fn_802553B8(void *, int, int);
void fn_80255350(void *, int, int);
void fn_8025643C(void *, int, int, void *, int);
int fn_802552AC(void *, int, int);
void fn_80024924();
void fn_80024A34();
void fn_80024BCC();
void fn_80024D80();
int fn_80024AEC(int);
int fn_80024A70(int, u32);
u32 fn_80255834(void *, int);
int fn_8016FA3C();
int fn_80254E70(void *, int, int, int, int);
int fn_802550F8(void *, int, int, int, int);
void fn_80254460(void *, void *, int, Unk8000ADC0 *, int);
u8 fn_80024B50(int, int);
u32 fn_80256E24(void *);
void fn_802565C0(void *, int, int, int, int, int);
void fn_80256850(void *, int, int, int);
int fn_80254A30(void *, int, int, int);
u32 fn_802568BC(void *);
void fn_80255684(void *, int, f32);
void fn_8025565C(void *, int, int, f32);
void fn_80255628(void *, int, int, f32);
u32 fn_80254B80(void *, int);
u32 fn_80254B24(void *, int);
u32 fn_80254C18(void *, int);
u32 fn_80256890(void *, int);
void fn_802567E8(void *);
void fn_80254AD0(void *, int);
void fn_80256BC0(void *, int);
void fn_802563D8(void *, int, void *, int);
void fn_80255C6C(void *, int, f32, f32, f32, f32, f32, f32);
void fn_80255DF0(void *, int, f32, f32, f32, f32, f32, f32);
void fn_80255F74(void *, int, f32, f32, f32, f32, f32);
void fn_80256264(void *, int, f32, f32, f32);
void fn_802560F0(void *, int, f32, f32, f32);
}

extern f32 lbl_8063D318;
extern f32 lbl_8063D31C;
extern f32 lbl_8063D324;
extern u8 lbl_8063D328;
extern Unk8039325C *lbl_8063E958;
extern Unk80392E10 *lbl_8063E954;
extern f32 lbl_8063D320;
extern void *lbl_8063E95C;
extern void *lbl_8063E960;
extern void *lbl_8063E964;
extern char lbl_804084E6[];
extern char lbl_80408D04[];
extern char lbl_80408D3C[];
extern char lbl_80408D7D[];
extern char lbl_80408DBE[];
extern char lbl_80409170[];
extern f32 lbl_80640698;
extern char lbl_80407AE4[];
extern char lbl_804088F0[];
extern char lbl_8040933C[];
extern Unk800217CC lbl_804086FC[];
extern Unk800217CC lbl_80408914[];
extern f32 lbl_80640678;
extern char lbl_80409278[];
extern char lbl_8040848E[];
extern char lbl_804087B6[];
extern char lbl_804087EB[];
extern char lbl_8040662D[];
extern char lbl_8040665A[];
extern char lbl_804061BA[];
extern char lbl_804062B4[];
extern char lbl_804093EB[];
extern char lbl_804093CD[];
extern int lbl_8063E974;
extern int lbl_8063E978;
extern char lbl_80408750[];
extern char lbl_80408786[];
extern char lbl_804089BC[];
extern char lbl_804089EA[];
extern char lbl_8063D335[3];
extern char lbl_8063D330[5];
extern char lbl_804092D6[];
extern Unk8000ADC0 lbl_803FB738;
extern Unk803930B8 *lbl_8063E950;
extern DataTableHeader lbl_8044E9B8;
extern DataTableHeader lbl_8044EA30;
extern DataTableHeader lbl_80458D98;
extern char lbl_80407C3D[];
extern char lbl_804066A5[];
extern const f32 lbl_80640690;
extern const f32 lbl_80640688;
extern f32 lbl_8063D988;
extern char lbl_804072A2[];
extern char lbl_8040803A[];
// TODO A table of strings read as lbl_80405FC0 + offset; split it with the .data of the unit.
extern char lbl_80405FC0[];
extern char lbl_80408A04[];
extern char lbl_80408890[];
extern char lbl_80408B2E[];
extern char lbl_80408C47[];
extern char lbl_80408C90[];
extern char lbl_80408CC2[];
extern Unk80393740 *lbl_8063E988;
extern Unk80394ADC *lbl_8063E9A0;
extern char lbl_80407304[];
extern char lbl_80408AB9[];
extern char lbl_80406534[];
extern int lbl_8063E980;
extern char lbl_80406312[];
extern char lbl_8040639E[];
extern const f32 lbl_8064067C;
extern char lbl_804072BB[];
extern char lbl_80408422[];
extern char lbl_8040844A[];
extern char lbl_804067D4[];
extern char lbl_804067F7[];
extern char lbl_80407494[];
extern char lbl_804074C2[];
extern const f32 lbl_806406A0;
extern char lbl_80406820[];
extern char lbl_80406844[];
extern char lbl_8040601C[];
extern char lbl_804084BD[];
extern char lbl_804082E1[];
extern char lbl_804082B2[];
extern char lbl_80409258[];
extern char lbl_80406873[];
extern char lbl_80406891[];
extern char lbl_804068E0[];
extern char lbl_804088C5[];
extern char lbl_80408508[];
extern char lbl_80408A51[];

#pragma optimize_for_size on
#pragma dont_inline on

// TODO Initialises the sound archive a with heap b and creates the three sound tables.
void fn_8000ADC0(char *a, MEMHeapHandle b) {
    Unk8000ADC0 buf = lbl_803FB738;
    fn_80254460(a, b, 3, &buf, 0);
    lbl_8063E950 = new Unk803930B8(&lbl_8044E9B8);
    lbl_8063E954 = new Unk80392E10(&lbl_8044EA30);
    lbl_8063E958 = new Unk8039325C(&lbl_80458D98);
    fn_8000B914(1, 0);
    fn_8000B914(2, 0);
    fn_8000B914(4, 0);
}

// TODO Calls fn_802549D0 on the sound system.
void fn_8000AE8C() {
    fn_802544D0();
    fn_802549D0();
}

// TODO Picks the output mode from k and applies it to the sound system.
void fn_8000AEB0(u8 k) {
    switch (k) {
        case 1:  lbl_8063E980 = 1; break;
        case 2:  lbl_8063E980 = 3; break;
        case 3:  lbl_8063E980 = 2; break;
        case 4:  lbl_8063E980 = 4; break;
        default: lbl_8063E980 = 0; break;
    }
    fn_80254A30(fn_802544D0(), 0, 0, 0);
    switch (lbl_8063E980) {
        case 1:  fn_80254A30(fn_802544D0(), 0xac0, 0, 0); break;
        case 3:  fn_80254A30(fn_802544D0(), 0x1116, 0, 0); break;
        case 2:  fn_80254A30(fn_802544D0(), 0x657, 0, 0); break;
        case 4:  fn_80254A30(fn_802544D0(), 0x157f, 0, 0); break;
        default: fn_80254A30(fn_802544D0(), 1, 0, 0); break;
    }
}

// TODO Returns 0 when sound x has category 0x14 and lbl_8063D328 is clear, 1 otherwise.
int fn_8000AFE0(int x) {
    if (lbl_8063D328 == 0) {
        switch (lbl_8063E954->fn_80393084(x)) {
            case 0x14: return 0;
        }
    }
    return 1;
}

// TODO Applies the table settings of sound a to the playing handle h, with value b and volume f.
void fn_8000B030(int h, int a, int b, f32 f) {
    u8 d;
    u8 c;
    int idx;
    f32 v;
    idx = lbl_8063E954->fn_80393050(a);
    v = lbl_8063E958->fn_80393468(idx);
    if ((f32)__fabs(v - lbl_80640678) > lbl_8064067C) {
        fn_80255684(fn_802544D0(), h, v);
    }
    c = lbl_8063E958->fn_803934D0(idx);
    d = lbl_8063E958->fn_80393434(idx);
    v = lbl_8063E958->fn_8039349C(idx);
    if (c && d != 0xff && v > lbl_8064067C) {
        int o = fn_8000BBB4(idx);
        fn_8025565C(fn_802544D0(), h, o, v);
    }
    if ((f32)__fabs(lbl_80640678 - f) > lbl_8064067C) {
        fn_80255628(fn_802544D0(), h, b, f);
    }
}

// TODO Starts sound a with value b and volume f; returns 1 on success.
int fn_8000B170(int a, int b, f32 f) {
    int v;
    int r;
    if (!fn_8000AFE0(a)) {
        return 0;
    }
    v = lbl_8063E954->fn_80392FE8(a);
    r = fn_80254E70(fn_802544D0(), v, b, 0, 0);
    if (r < 0) {
        return 0;
    }
    fn_8000B030(r, a, b, f);
    return 1;
}

// TODO Starts sound a through fn_802550F8 with value b and volume f; returns 1 on success.
int fn_8000B210(int a, int b, f32 f) {
    int v;
    int r;
    if (!fn_8000AFE0(a)) {
        return 0;
    }
    v = lbl_8063E954->fn_80392FE8(a);
    lbl_8063E954->fn_80393050(a);
    lbl_8063E954->fn_80393084(a);
    r = fn_802550F8(fn_802544D0(), v, b, 0, 0);
    if (r < 0) {
        return 0;
    }
    fn_8000B030(r, a, b, f);
    return 1;
}

// TODO Returns lbl_8063D328.
u8 fn_8000B2C8() {
    return lbl_8063D328;
}

// TODO Returns whether fn_802553B8 accepts sound x.
int fn_8000B2D0(int x) {
    int v = lbl_8063E954->fn_80392FE8(x);
    return fn_802553B8(fn_802544D0(), v, 0) >= 0;
}

// TODO Starts sound x through fn_802553B8 and waits up to 120 frames for it; returns 1 when it is ready.
int fn_8000B31C(int x) {
    int v = lbl_8063E954->fn_80392FE8(x);
    int r = fn_802553B8(fn_802544D0(), v, 0);
    int i;
    if (r < 0) {
        return 0;
    }
    for (i = 0; i < 0x78; i++) {
        if (fn_80255834(fn_802544D0(), r) == 1) {
            return 1;
        }
        GSthreadManager::sInstance->sleepCurrentThread();
    }
    return 0;
}

// TODO Starts sound x through fn_802552AC with value y; returns 1 on success.
int fn_8000B3B4(int x, int y) {
    int v = lbl_8063E954->fn_80392FE8(x);
    int r = fn_802552AC(fn_802544D0(), v, y);
    if (r < 0) {
        return 0;
    }
    fn_8000B030(r, x, y, lbl_80640678);
    return 1;
}

// TODO Returns the fn_80255738 state of sound x.
u32 fn_8000B42C(int x) {
    int v = lbl_8063E954->fn_80392FE8(x);
    return fn_80255738(fn_802544D0(), v);
}

// TODO Calls fn_80255350 on sound x with value y.
void fn_8000B46C(int x, int y) {
    int v = lbl_8063E954->fn_80392FE8(x);
    fn_80255350(fn_802544D0(), v, y);
}

// TODO Calls fn_80255710 on sound x and returns its result.
int fn_8000B4C0(int x) {
    int v = lbl_8063E954->fn_80392FE8(x);
    return fn_80255710(fn_802544D0(), v);
}

// TODO Calls fn_802556A8 on group 1 with x.
void fn_8000B500(int x) {
    fn_802556A8(fn_802544D0(), 1, x);
}

// TODO Calls fn_802556A8 on group 0 with x.
void fn_8000B538(int x) {
    fn_802556A8(fn_802544D0(), 0, x);
}

// TODO Calls fn_802554A0 on group 2 with x.
void fn_8000B570(int x) {
    fn_802554A0(fn_802544D0(), 2, x);
}

// TODO Returns the fn_802557AC value of group 2.
u32 fn_8000B5A8() {
    return fn_802557AC(fn_802544D0(), 2);
}

// TODO Calls fn_802554A0 on group 0 with x.
void fn_8000B5D0(int x) {
    fn_802554A0(fn_802544D0(), 0, x);
}

// TODO Calls fn_802554A0 on group 1 with x.
void fn_8000B608(int x) {
    fn_802554A0(fn_802544D0(), 1, x);
}

// TODO Calls fn_802554A0 on group 3 with x.
void fn_8000B640(int x) {
    fn_802554A0(fn_802544D0(), 3, x);
}

// TODO Calls fn_802554A0 on group 4 with x.
void fn_8000B678(int x) {
    fn_802554A0(fn_802544D0(), 4, x);
}

// TODO Calls fn_802554A0 on group 5 with x.
void fn_8000B6B0(int x) {
    fn_802554A0(fn_802544D0(), 5, x);
}

// TODO Calls fn_802554A0 on group 6 with x.
void fn_8000B6E8(int x) {
    fn_802554A0(fn_802544D0(), 6, x);
}

// TODO Returns the fn_802557AC value of group 3.
u32 fn_8000B720() {
    return fn_802557AC(fn_802544D0(), 3);
}

// TODO Stores f in lbl_8063D318 and sets the volume of group 2.
void fn_8000B748(f32 f) {
    lbl_8063D318 = f;
    fn_80255520(fn_802544D0(), 2, f);
}

// TODO Stores f in lbl_8063D31C and sets the volume of groups 0 and 1.
void fn_8000B784(f32 f) {
    lbl_8063D31C = f;
    fn_80255520(fn_802544D0(), 0, f);
    fn_80255520(fn_802544D0(), 1, f);
}

// TODO Stores f in lbl_8063D320 and sets the volume of group 3.
void fn_8000B7D0(f32 f) {
    lbl_8063D320 = f;
    fn_80255520(fn_802544D0(), 3, f);
}

// TODO Stores f in lbl_8063D324 and sets the volume of group 5.
void fn_8000B80C(f32 f) {
    lbl_8063D324 = f;
    fn_80255520(fn_802544D0(), 5, f);
}

// TODO Returns lbl_8063D318.
f32 fn_8000B848() {
    return lbl_8063D318;
}

// TODO Returns lbl_8063D31C.
f32 fn_8000B850() {
    return lbl_8063D31C;
}

// TODO Returns lbl_8063D324.
f32 fn_8000B858() {
    return lbl_8063D324;
}

// TODO Fills lbl_8063E95C, lbl_8063E960 and lbl_8063E964 through fn_8025643C.
void fn_8000B860() {
    fn_8025643C(fn_802544D0(), 0, 0xfa, &lbl_8063E95C, 0);
    fn_8025643C(fn_802544D0(), 1, 0xfa, &lbl_8063E960, 0);
    fn_8025643C(fn_802544D0(), 2, 0xfa, &lbl_8063E964, 0);
}

// TODO Applies the effects 1, 2 and 4 with the stored settings, then clears them.
void fn_8000B8C4() {
    fn_8000B914(1, lbl_8063E95C);
    fn_8000B914(2, lbl_8063E960);
    fn_8000B914(4, lbl_8063E964);
    lbl_8063E95C = 0;
    lbl_8063E960 = 0;
    lbl_8063E964 = 0;
}

// TODO Applies effect idx, from settings when given or from the table otherwise.
void fn_8000B914(int idx, void *settings) {
    u8 type = lbl_8063E958->fn_803934D0(idx);
    int output;
    f32 a, b, c, d, e;
    f32 common;
    f32 x, y, z;
    if (!type) {
        return;
    }
    output = fn_8000BBB4(idx);
    if (settings) {
        fn_802563D8(fn_802544D0(), output, settings, 0);
        return;
    }
    common = lbl_8063E958->fn_80393504(idx);
    switch (type) {
        case 8:
            a = lbl_8063E958->fn_80393538(idx);
            b = lbl_8063E958->fn_8039356C(idx);
            c = lbl_8063E958->fn_803935A0(idx);
            d = lbl_8063E958->fn_803935D4(idx);
            e = lbl_8063E958->fn_80393608(idx);
            fn_80255C6C(fn_802544D0(), output, a, b, c, d, e, common);
            break;
        case 9:
            a = lbl_8063E958->fn_80393538(idx);
            b = lbl_8063E958->fn_8039356C(idx);
            c = lbl_8063E958->fn_803935A0(idx);
            d = lbl_8063E958->fn_803935D4(idx);
            e = lbl_8063E958->fn_80393608(idx);
            fn_80255DF0(fn_802544D0(), output, a, b, c, d, e, common);
            break;
        case 10:
            a = lbl_8063E958->fn_80393538(idx);
            b = lbl_8063E958->fn_8039356C(idx);
            c = lbl_8063E958->fn_803935A0(idx);
            d = lbl_8063E958->fn_803935D4(idx);
            fn_80255F74(fn_802544D0(), output, a, b, c, d, common);
            break;
        case 11:
            y = lbl_8063E958->fn_8039363C(idx);
            z = lbl_8063E958->fn_80393670(idx);
            fn_80256264(fn_802544D0(), output, y, z, common);
            break;
        case 12:
            x = lbl_8063E958->fn_803936A4(idx);
            y = lbl_8063E958->fn_803936D8(idx);
            z = lbl_8063E958->fn_8039370C(idx);
            fn_802560F0(fn_802544D0(), output, x, y, z);
            break;
    }
}

// TODO Returns the output index (0 to 2) of table entry x.
int fn_8000BBB4(int x) {
    switch (lbl_8063E958->fn_80393434(x)) {
        case 0xf:  return 0;
        case 0x10: return 1;
        case 0x11: return 2;
    }
    return 0;
}

// TODO Returns the table volume of entry x.
f32 fn_8000BC20(int x) {
    return lbl_8063E958->fn_8039349C(x);
}

// TODO Returns the fn_80255890 value of the sound system.
int fn_8000BC2C() {
    return fn_80255890(fn_802544D0());
}

// TODO Returns the fn_802557E0 value of group 3.
int fn_8000BC50() {
    return fn_802557E0(fn_802544D0(), 3);
}

// TODO Returns the table index of sound x.
int fn_8000BC78(int x) {
    return lbl_8063E954->fn_80392FE8(x);
}

// TODO Returns the fn_8039301C value of sound x.
s16 fn_8000BCA4(int x) {
    return lbl_8063E954->fn_8039301C(x);
}

// TODO Returns 1 when the 0x51C value of table entry idx is 4, 5, 6 or 8.
int fn_8000BCB0(int idx) {
    Unk8000BCB0 *s = fn_80045590()->_00C[idx]._04;
    switch (s->_51c) {
        case 1:
        case 2:
        case 3:
        case 7: return 0;
        case 4:
        case 5:
        case 6:
        case 8: return 1;
    }
    return 0;
}

// TODO Thread body: updates the lbl_8063E970 object while it is active.
void fn_8000BD2C() {
    while (1) {
        Unk8063E970 *p = lbl_8063E970;
        if (p->_0000 == 1 && p->_0004 != 0) {
            fn_8000D1B8(p);
            fn_8000CD70(lbl_8063E970);
        }
        GSthreadManager::sInstance->sleepCurrentThread();
    }
}

// TODO Returns whether the flag that matches k is set in the 0x266C word.
int fn_8000BD6C(Unk8063E970 *p, u32 k) {
    switch (k) {
        case 0x79:
        case 0xf2:
        case 0xf3:
        case 0xf5:
        case 0xf6:
        case 0x173:
        case 0x1b8: return (p->_266c & 0x1) != 0;
        case 0xf7:
        case 0xf8:  return (p->_266c & 0x1001) != 0;
        case 0xf1:  return (p->_266c & 0x2001) != 0;
        case 0x77:
        case 0x78:
        case 0x1b7: return (p->_266c & 0x2) != 0;
        case 0xf9:  return (p->_266c & 0x1004) != 0;
        case 0x7b:  return (p->_266c & 0x200000) != 0;
        case 0x7a:  return (p->_266c & 0x400000) != 0;
        case 0x74:
        case 0x75:
        case 0x1b9:
        case 0x1ba: return (p->_266c & 0x10) != 0;
        case 0xea:  return (p->_266c & 0x20) != 0;
        case 0x104:
        case 0x105:
        case 0x106:
        case 0x107: return (p->_266c & 0x820) != 0;
        case 0xec:  return (p->_266c & 0x40) != 0;
        case 0x122: return (p->_266c & 0x100040) != 0;
        case 0xed:  return (p->_266c & 0x80) != 0;
        case 0x124: return (p->_266c & 0x100080) != 0;
        case 0x123: return (p->_266c & 0x100000) != 0;
        case 0xee:  return (p->_266c & 0x100) != 0;
        case 0x126: return (p->_266c & 0x100100) != 0;
        case 0xef:  return (p->_266c & 0x201) != 0;
        case 0x125: return (p->_266c & 0x100201) != 0;
        case 0xeb:  return (p->_266c & 0x400) != 0;
        case 0xf0:  return (p->_266c & 0x2000) != 0;
        case 0x100:
        case 0x155:
        case 0x15a:
        case 0x15f: return (p->_266c & 0x10000) != 0;
        case 0x101: return (p->_266c & 0x20000) != 0;
        case 0x102:
        case 0x103: return (p->_266c & 0x40000) != 0;
        case 0x85:  return (p->_266c & 0x80000) != 0;
        case 0x76:
        case 0xf4:  break;
    }
    return 0;
}

// TODO Sets the flag that matches k in the 0x266C word.
void fn_8000C04C(Unk8063E970 *p, u32 k) {
    switch (k) {
        case 0x79:
        case 0xf2:
        case 0xf3:
        case 0xf5:
        case 0xf6:
        case 0x173:
        case 0x1b8: p->_266c |= 0x1; break;
        case 0xf7:
        case 0xf8:  p->_266c |= 0x1001; break;
        case 0xf1:  p->_266c |= 0x2001; break;
        case 0x77:
        case 0x78:
        case 0x1b7: p->_266c |= 0x2; break;
        case 0xf9:  p->_266c |= 0x1004; break;
        case 0x7b:  p->_266c |= 0x200000; break;
        case 0x7a:  p->_266c |= 0x400000; break;
        case 0x74:
        case 0x75:
        case 0x1b9:
        case 0x1ba: p->_266c |= 0x10; break;
        case 0xea:  p->_266c |= 0x20; break;
        case 0x104:
        case 0x105:
        case 0x106:
        case 0x107: p->_266c |= 0x820; break;
        case 0xec:  p->_266c |= 0x40; break;
        case 0x122: p->_266c |= 0x100040; break;
        case 0xed:  p->_266c |= 0x80; break;
        case 0x124: p->_266c |= 0x100080; break;
        case 0x123: p->_266c |= 0x100000; break;
        case 0xee:  p->_266c |= 0x100; break;
        case 0x126: p->_266c |= 0x100100; break;
        case 0xef:  p->_266c |= 0x201; break;
        case 0x125: p->_266c |= 0x100201; break;
        case 0xeb:  p->_266c |= 0x400; break;
        case 0x108:
        case 0x109:
        case 0x110: p->_266c |= 0x800; break;
        case 0x127:
        case 0x128: p->_266c |= 0x1000; break;
        case 0xf0:  p->_266c |= 0x2000; break;
        case 0x100:
        case 0x155:
        case 0x15a:
        case 0x15f: p->_266c |= 0x10000; break;
        case 0x101: p->_266c |= 0x20000; break;
        case 0x102:
        case 0x103: p->_266c |= 0x40000; break;
        case 0x85:  p->_266c |= 0x80000; break;
        case 0x76:
        case 0xf4:  break;
    }
}

// TODO Picks an id from the 0x10 value of the fn_8011C974 object and returns fn_80162A90 of it.
int fn_8000C378(Unk8063E970 *arg0) {
    Unk8011C974 *q = fn_8011C974();
    u32 id = 0xFFFFFFFF;
    switch (q->_0010) {
        case 1000:
            if (q->_0014 == 0) {
                id = 0x23;
            } else {
                id = 0x1b1;
            }
            break;
        case 1001:
            if (q->_009a == 1) {
                id = 0x24;
            } else {
                id = 0x1b2;
            }
            break;
        case 1002:
            if (q->_009a == 1) {
                id = 0x25;
            } else {
                id = 0x1b3;
            }
            break;
        case 1003:
            if (q->_009a == 1) {
                id = 0x26;
            } else {
                id = 0x1b4;
            }
            break;
        case 1004:
            if (q->_009a == 1) {
                id = 0x27;
            } else {
                id = 0x1b5;
            }
            break;
        case 1005:
            if (q->_0014 == 6) {
                if (q->_009a == 1) {
                    id = 0x28;
                } else {
                    id = 0x1b6;
                }
            } else {
                id = 0x1b7;
            }
            break;
        case 1006:
            if (q->_009a == 1) {
                id = 0x29;
            } else {
                id = 0x1b8;
            }
            break;
        case 1007:
            if (q->_0014 == 10) {
                if (q->_009a == 1) {
                    id = 0x2a;
                } else {
                    id = 0x1b9;
                }
            } else {
                id = 0x1ba;
            }
            break;
        case 1008:
            if (q->_009a == 1) {
                id = 0x2b;
            } else {
                id = 0x1bb;
            }
            break;
        case 1009: id = !fn_80162A90(0x39) ? 0x2c : 0x1bc; break;
    }
    if (id == 0xFFFFFFFF) {
        fn_8000C52C(lbl_80405FC0);
        return 0;
    }
    return fn_80162A90(id);
}

// TODO Debug print; empty in this build.
void fn_8000C52C(const char *fmt, ...) {}

// TODO Picks a second id from the 0x10 value of the fn_8011C974 object and returns fn_80162A90 of it.
int fn_8000C57C(Unk8063E970 *arg0) {
    Unk8011C974 *q = fn_8011C974();
    u32 id = 0xFFFFFFFF;
    switch (q->_0010) {
        case 1000:
            if (q->_0014 == 0) {
                id = 0x19;
            } else {
                id = 0x251;
            }
            break;
        case 1001:
            if (q->_009a == 1) {
                id = 0x1a;
            } else {
                id = 0x252;
            }
            break;
        case 1002:
            if (q->_009a == 1) {
                id = 0x1b;
            } else {
                id = 0x253;
            }
            break;
        case 1003:
            if (q->_009a == 1) {
                id = 0x1c;
            } else {
                id = 0x254;
            }
            break;
        case 1004:
            if (q->_009a == 1) {
                id = 0x1d;
            } else {
                id = 0x255;
            }
            break;
        case 1005:
            if (q->_0014 == 6) {
                if (q->_009a == 1) {
                    id = 0x1e;
                } else {
                    id = 0x256;
                }
            } else {
                id = 0x257;
            }
            break;
        case 1006:
            if (q->_009a == 1) {
                id = 0x1f;
            } else {
                id = 0x258;
            }
            break;
        case 1007:
            if (q->_0014 == 10) {
                if (q->_009a == 1) {
                    id = 0x20;
                } else {
                    id = 0x259;
                }
            } else {
                id = 0x25a;
            }
            break;
        case 1008:
            if (q->_009a == 1) {
                id = 0x21;
            } else {
                id = 0x25b;
            }
            break;
        case 1009:
            if (fn_80162A90(0x39) == 0) {
                id = 0x22;
            } else {
                id = (q->_0145 < fn_80162A90(0x249)) ? 0x25c : 0;
            }
            break;
    }
    if (id == 0) {
        return 0;
    }
    if (id == 0xFFFFFFFF) {
        fn_8000C52C(lbl_8040601C);
        return 0;
    }
    return fn_80162A90(id);
}

// TODO Creates the lbl_8063E970 object and its thread.
void fn_8000C764() {
    Unk8063E970 *p = new Unk8063E970;
    lbl_8063E970 = p;
    p->_9dc0 = GSthreadManager::sInstance->createThread(0x136, (void *(*)(void *))fn_8000BD2C, 0, 0x4000, 8, 1);
    fn_80024924();
    fn_80024A34();
    fn_80024BCC();
    fn_80024D80();
}

// TODO Returns lbl_8063E970.
Unk8063E970 *fn_8000C7E8() {
    return lbl_8063E970;
}

// TODO Name: clears the fields and sets up the volume of the sounds; called by fn_8000C764
Unk8063E970::Unk8063E970()
    : _0000(1),
      _0004(0),
      _0008(0),
      _003c(0),
      _003d(0),
      _0040(0),
      _0044(0),
      _0048(0),
      _004c(0),
      _0050(0),
      _0054(0),
      _0058(0),
      _005c(0),
      _0064(0),
      _1068(0),
      _106c(0),
      _106e(0),
      _106f(0xff),
      _1170(0),
      _1264(0),
      _2668(-1),
      _2669(0),
      _266c(0),
      _9dae(0),
      _9daf(0xff),
      _9db0(0),
      _9db1(0),
      _9db2(0),
      _9dbc(0),
      _9dbd(0),
      _9ddc(0),
      _9de0(0) {
    int i;
    memset(_0068, 0, sizeof(_0068));
    memset(_2688, 0, sizeof(_2688));
    fn_8000B7D0(0.9f);
    for (i = 0; i < 5; i++) {
        _2674[i] = _2688[i];
    }
    _0000 = 1;
    for (i = 0; i < 4; i++) {
        _9a58[i]._08 = i;
    }
    int output = fn_8000BBB4(2);
    f32 volume = fn_8000BC20(2);
    if (volume > 0.0001f) {
        fn_80256880(&_1070, 1, volume, output);
        for (i = 0; i < 20; i++) {
            fn_80256880(&_1268[i], 1, volume, output);
        }
    }
    OSInitMutex(&_9dc4);
    OSInitMutex(&_9de4);
    memset(_2824, 0, sizeof(_2824));
    memset(_282c, 0, sizeof(_282c));
    memset(_2834, 0, sizeof(_2834));
    memset(_2844, 0, sizeof(_2844));
    memset(_284c, 0, sizeof(_284c));
    memset(_285c, 0, sizeof(_285c));
    memset(_285e, 0, sizeof(_285e));
    memset(_2860, 0, sizeof(_2860));
    memset(_2878, 0, sizeof(_2878));
    memset(_2890, 0, sizeof(_2890));
    memset(_2898, 0, sizeof(_2898));
    memset(_289c, 0, sizeof(_289c));
    memset(_28a0, 0, sizeof(_28a0));
    memset(_28b0, 0, sizeof(_28b0));
    memset(_28b4, 0, sizeof(_28b4));
    memset(_28b8, 0, sizeof(_28b8));
    memset(_28bc, 0, sizeof(_28bc));
}

// This destructor and the three functions after it are probably inline in the game. They are defined here because an
// inline destructor is expanded into itself with the inlining settings of the end of the file.
Unk80035CB0::~Unk80035CB0() {
    delete lbl_8063EA68;
}

Unk8000CC84::Unk8000CC84() {
    _00 = 0;
    _04 = 0;
    _08 = 0xff;
    _09 = 0;
    _0a = 0;
    _0b = 0;
    _0c = 0;
    _0d = 0;
    _12 = 0;
    _13 = 0;
    _14 = 0;
    _15 = 0;
    _16 = 0;
    _17 = 0;
    _18 = 0;
    _1d = 0xff;
    _20 = 0;
    _24 = 0;
    _26 = 0;
    _28 = 0;
    _2c = 0;
    _30 = 0;
    _50 = 0;
    _54 = 0;
}

Unk8000CC84::~Unk8000CC84() {}

Unk80019380::~Unk80019380() {}

// TODO Name: advances the queued battle messages ("PLAY BATTLE MSG", "SKIP BATTLE MSG") and ends the current sound
void fn_8000CD70(Unk8063E970 *arg0) {
    char *str = lbl_80405FC0;
    lbl_8063E974++;
    if (fn_80256E24(&arg0->_1070) == 1 && fn_80256C34(&arg0->_1070) == 0) {
        fn_80015234(arg0, 0);
    }
    if (arg0->_0004 <= 1) {
        lbl_8063E974--;
        return;
    }
    if (arg0->_1170 > 0 && arg0->_2669 < arg0->_1170) {
        if (fn_80256E24(&arg0->_1268[arg0->_2669]) == 1) {
            if (fn_80256C34(&arg0->_1268[arg0->_2669]) == 0) {
                fn_802567E8(&arg0->_1268[arg0->_2669]);
                arg0->_2669++;
            }
        } else if (arg0->_1070._00 == 0 && arg0->_2669 <= arg0->_2668) {
            if (arg0->_1264 & (1 << arg0->_2669)) {
                Unk80035CB0 *current = fn_80035D9C();
                u8 actClient = fn_80035ED8(current);
                u8 client = arg0->_11d8[arg0->_2669];
                if (fn_80035EA8(current) == 0x1001) {
                    if (arg0->_1174[arg0->_2669] >= 0xe0 && arg0->_1174[arg0->_2669] <= 0x1b6) {
                        s16 number = lbl_8063E988->fn_8039394C(arg0->_1174[arg0->_2669]);
                        s8 kind = lbl_8063E988->fn_80393918(arg0->_1174[arg0->_2669]);
                        fn_8000C52C(str + 0xbc, arg0->_2669, kind, number, arg0->_1174[arg0->_2669]);
                        arg0->_2669++;
                    } else {
                        s16 number = lbl_8063E988->fn_8039394C(arg0->_1174[arg0->_2669]);
                        s8 kind = lbl_8063E988->fn_80393918(arg0->_1174[arg0->_2669]);
                        fn_8000C52C(str + 0x113, arg0->_2669, kind, number, arg0->_1174[arg0->_2669]);
                        if (fn_80009838() == 1) {
                            fn_8000C52C(str + 0x141);
                            arg0->_2669++;
                        } else {
                            fn_802568BC(&arg0->_1268[arg0->_2669]);
                            if (fn_80009838() == 1) {
                                fn_8000C52C(str + 0x141);
                                fn_80256BC0(&arg0->_1268[arg0->_2669], 5);
                            }
                        }
                    }
                } else if (actClient == client || client == 0xff) {
                    s16 number = lbl_8063E988->fn_8039394C(arg0->_1174[arg0->_2669]);
                    s8 kind = lbl_8063E988->fn_80393918(arg0->_1174[arg0->_2669]);
                    fn_8000C52C(str + 0x113, arg0->_2669, kind, number, arg0->_1174[arg0->_2669]);
                    if (fn_80009838() == 1) {
                        fn_8000C52C(str + 0x141);
                        arg0->_2669++;
                    } else {
                        fn_802568BC(&arg0->_1268[arg0->_2669]);
                        if (fn_80009838() == 1) {
                            fn_8000C52C(str + 0x141);
                            fn_80256BC0(&arg0->_1268[arg0->_2669], 5);
                        }
                    }
                } else {
                    s16 number = lbl_8063E988->fn_8039394C(arg0->_1174[arg0->_2669]);
                    s8 kind = lbl_8063E988->fn_80393918(arg0->_1174[arg0->_2669]);
                    fn_8000C52C(str + 0x175, arg0->_2669, kind, number, arg0->_1174[arg0->_2669]);
                    arg0->_2669++;
                }
            } else if (arg0->_1174[arg0->_2669] < 0x1bb || arg0->_1174[arg0->_2669] > 0x1d4) {
                s16 number = lbl_8063E988->fn_8039394C(arg0->_1174[arg0->_2669]);
                s8 kind = lbl_8063E988->fn_80393918(arg0->_1174[arg0->_2669]);
                fn_8000C52C(str + 0x1b3, arg0->_2669, kind, number, arg0->_1174[arg0->_2669]);
                arg0->_2669++;
            }
        }
    }
    lbl_8063E974--;
}

// TODO Per-frame update of the object.
void fn_8000D1B8(Unk8063E970 *p) {
    fn_8000D8AC(p);
    Unk80035CB0 *object = fn_80035D9C();
    if (object) {
        int r = fn_80035E38(object);
        p->_0040 = r;
        if (p->_0004 == 2) {
            switch (r) {
                case 4:
                    if (fn_8000D230(p) == 1) {
                        fn_8000E2C8(p);
                        fn_8000E4A0(p);
                    }
                    break;
            }
        }
    }
}

// TODO Returns whether the battle system and its context exist.
bool fn_8000D230(void *) {
    BattleSystem *battleSys = fn_803AC828();
    if (battleSys == NULL) {
        return 0;
    }
    return BattleSystem_GetBattleContext(battleSys) != NULL;
}

// TODO Resets the object for state 1 and prints the heap sizes.
void fn_8000D26C(Unk8063E970 *bp) {
    char *str = lbl_80405FC0;
    if (bp->_0000) {
        fn_8000C52C(str + 0x1fa, str + 0x1eb);
        if (fn_80254B80(fn_802544D0(), 1) > 0x100 || fn_80254B80(fn_802544D0(), 2) > 0x100) {
            fn_8000C52C(str + 0x20e, fn_80254B80(fn_802544D0(), 1), fn_80254B80(fn_802544D0(), 2));
        }
        bp->_9dae = 0;
        bp->_003c = 0;
        bp->_0044 = 0;
        bp->_0048 = 0;
        bp->_005c = 0;
        bp->_0004 = 1;
        fn_8000C52C(str + 0x23f,
                    fn_80254B80(fn_802544D0(), 1) >> 10,
                    fn_80254C18(fn_802544D0(), 1) >> 10,
                    fn_80254B24(fn_802544D0(), 1) >> 10);
        fn_8000C52C(str + 0x286,
                    fn_80254B80(fn_802544D0(), 2) >> 10,
                    fn_80254C18(fn_802544D0(), 2) >> 10,
                    fn_80254B24(fn_802544D0(), 2) >> 10);
    }
}

// TODO Resets the object for state 2.
void fn_8000D3C4(Unk8063E970 *bp) {
    char *str = lbl_80405FC0;
    if (bp->_0000) {
        Unk80035CB0 *x;
        fn_8000C52C(str + 0x1fa, str + 0x2cd);
        x = fn_80035D9C();
        if (x) {
            int v = fn_80035E58(x);
            bp->_003d = v;
            bp->_003e = !(u8)v ? 2 : 4;
            bp->_003f = fn_80035E68(x) == 2 ? 2 : 4;
        } else {
            fn_8000C52C(str + 0x2d9);
        }
        bp->_0040 = 0;
        bp->_0044 = 0;
        bp->_0048 = 0;
        bp->_004c = 0;
        bp->_0050 = 0;
        bp->_0054 = 0;
        bp->_0058 = 0;
        bp->_1068 = 0;
        bp->_106c = 0;
        bp->_106e = 0;
        bp->_106f = 0xff;
        bp->_280e = 0;
        bp->_2810 = 0;
        bp->_2812 = 0;
        bp->_281c = 0;
        bp->_285c[1] = 0;
        bp->_285c[0] = 0;
        bp->_285e[1] = 0;
        bp->_285e[0] = 0;
        bp->_281e = 0;
        bp->_281f[1] = 0;
        bp->_281f[0] = 0;
        bp->_2821[1] = 0;
        bp->_2821[0] = 0;
        memset(bp->_2824, 0, 8);
        memset(bp->_282c, 0, 8);
        memset(bp->_2834, 0, 0x10);
        memset(bp->_2844, 0, 8);
        memset(bp->_284c, 0, 0x10);
        memset(bp->_285c, 0, 2);
        memset(bp->_285e, 0, 2);
        memset(bp->_2860, 0, 0x18);
        memset(bp->_2878, 0, 0x18);
        memset(bp->_2890, 0, 8);
        memset(bp->_2898, 0, 4);
        memset(bp->_289c, 0, 4);
        memset(bp->_28a0, 0, 0x10);
        memset(bp->_28b0, 0, 4);
        memset(bp->_28b4, 0, 4);
        memset(bp->_28b8, 0, 4);
        memset(bp->_28bc, 0, 4);
        bp->_28c0 = 0;
        bp->_28c4 = 0;
        bp->_28c8 = 0;
        bp->_28cc = 0;
        bp->_28ce = 0;
        bp->_28cf = 0;
        bp->_28d0 = 0;
        bp->_9daf = 0xff;
        bp->_9db0 = 0;
        bp->_9db1 = 0;
        bp->_9db2 = 0;
        bp->_9db3 = 0;
        bp->_9db4 = 0;
        bp->_9db5 = 0;
        bp->_9db6 = 0;
        bp->_9db7 = 0;
        bp->_0004 = 2;
        bp->_28dc = 0;
        bp->_6198 = 0;
        bp->_9a54 = 0;
        bp->_9bc8 = 0;
        fn_80019310(&bp->_9d3c[0]);
        fn_80019310(&bp->_9d3c[1]);
        memset(bp->_9bb8, 0, 0x10);
        memset(bp->_9d2c, 0, 0x10);
        bp->_9dac = 0;
        bp->_9dad = 0;
    }
}

// TODO Queues request 8, waits for the queue to empty and resets the object.
void fn_8000D68C(Unk8063E970 *p) {
    if (p->_0000) {
        fn_8000C52C(lbl_804061BA, lbl_804062B4);
        fn_8000D818(p, 8, 0, 0);
        while ((int)fn_8000D734(p) > 0) {
            GSthreadManager::sInstance->sleepCurrentThread();
        }
        fn_8000EEBC(p);
        p->_0004 = 0;
        p->_004c = 0;
        p->_0050 = 0;
        p->_1068 = 0;
        memset(p->_2890, 0, 8);
    }
}

// TODO Returns the number of queued requests, under the 0x9DC4 mutex.
u32 fn_8000D734(Unk8063E970 *p) {
    Unk8000D780 lock(&p->_9dc4);
    return p->_0008;
}

// TODO Sets the first byte of the object to v.
void fn_8000D810(Unk8063E970 *p, u8 v) {
    p->_0000 = v;
}

// TODO Queues request (a, b, c), under the 0x9DC4 mutex; at most four.
void fn_8000D818(Unk8063E970 *p, int a, int b, int c) {
    int n;
    Unk8000D780 lock(&p->_9dc4);
    n = p->_0008;
    if (n >= 4) {
        return;
    }
    p->_000c[n]._0 = a;
    p->_000c[n]._4 = b;
    p->_000c[n]._8 = c;
    p->_0008 = p->_0008 + 1;
}

// TODO Name: runs the requests queued by fn_8000D818, under the 0x9DC4 mutex, then packs the ones queued meanwhile
void fn_8000D8AC(Unk8063E970 *arg0) {
    char *str = lbl_80405FC0;
    int i;
    int j;
    int k;
    Unk8000D780 lock(&arg0->_9dc4);
    int count = arg0->_0008;
    if (count == 0) {
        return;
    }
    for (i = 0; i < count; i++) {
        switch (arg0->_000c[i]._0) {
            case 1:
                fn_8000DE70(arg0);
                arg0->_000c[i]._0 = 0;
                arg0->_0008--;
                break;
            case 2:
                if (arg0->_1070._00 == 0) {
                    int id = arg0->_000c[i]._4;
                    int side = arg0->_000c[i]._8 & 1;
                    int value = (u32)arg0->_000c[i]._8 >> 16;
                    if (arg0->_1170 > 0 && (u32)fn_800241D4(arg0, id) == 1) {
                        s16 number = lbl_8063E988->fn_8039394C(id);
                        fn_8000C52C(str + 0x2fe, (s8)lbl_8063E988->fn_80393918(id), number, id);
                    } else {
                        fn_800153A8(arg0, id, -1, side, value);
                        if (fn_80009838() == 1) {
                            fn_8000C52C(str + 0x352);
                            fn_80015234(arg0, 0);
                        } else {
                            if (fn_802568BC(&arg0->_1070) == 1) {
                                fn_8000C52C(str + 0x385, id);
                            } else {
                                fn_8000C52C(str + 0x3bb, id);
                            }
                            if (fn_80009838() == 1) {
                                fn_8000C52C(str + 0x3de);
                                fn_80015234(arg0, 5);
                            }
                        }
                    }
                } else {
                    s16 number = lbl_8063E988->fn_8039394C(arg0->_000c[i]._4);
                    s8 kind = lbl_8063E988->fn_80393918(arg0->_000c[i]._4);
                    fn_8000C52C(str + 0x415, kind, number, arg0->_000c[i]._4);
                }
                arg0->_000c[i]._0 = 0;
                arg0->_0008--;
                break;
            case 3:
                if (arg0->_1070._00 == 0 && fn_8000B720() == 0) {
                    int species = arg0->_000c[i]._4;
                    int sound = (s16)fn_80024C88(species, 2);
                    int value = (s16)fn_80024D04(species, 2);
                    int prefix = arg0->_000c[i]._8;
                    if (sound > 0 && value > 0) {
                        int sounds[2] = {sound, 0};
                        int values[2] = {value, 0};
                        int n = 1;
                        if (prefix != 0) {
                            n = 2;
                            sounds[1] = fn_8000BC78((s16)fn_80024960(1));
                            values[1] = fn_8000BCA4((s16)fn_80024960(1));
                        }
                        for (j = 0; j < n; j++) {
                            fn_80254A30(fn_802544D0(), values[j], 1, 0xC000);
                            GSthreadManager::sInstance->sleepCurrentThread();
                            fn_8000CD70(arg0);
                        }
                        fn_802565C0(&arg0->_1070, n, 0, 0, -1, 0);
                        for (j = 0; j < n; j++) {
                            fn_80256850(&arg0->_1070, j, sounds[j], 0);
                        }
                        if (fn_80009838() == 1) {
                            fn_8000C52C(str + 0x352);
                            fn_80015234(arg0, 0);
                        } else {
                            if (fn_802568BC(&arg0->_1070) == 1) {
                                fn_8000C52C(str + 0x448);
                            } else {
                                fn_8000C52C(str + 0x47c);
                            }
                            if (fn_80009838() == 1) {
                                fn_8000C52C(str + 0x3de);
                                fn_80015234(arg0, 5);
                            }
                        }
                    } else {
                        fn_8000C52C(str + 0x4b2, species);
                    }
                } else {
                    fn_8000C52C(str + 0x4f1);
                }
                arg0->_000c[i]._0 = 0;
                arg0->_0008--;
                break;
            case 4:
                fn_80011514(arg0);
                arg0->_000c[i]._0 = 0;
                arg0->_0008--;
                break;
            case 5: {
                fn_80016640(arg0, arg0->_000c[i]._4, 0, arg0->_000c[i]._8);
                int queued = arg0->_1170;
                fn_8001FC94(arg0);
                if (queued != arg0->_1170) {
                    arg0->_0054 = 3;
                }
                arg0->_000c[i]._0 = 0;
                arg0->_0008--;
                break;
            }
            case 6: {
                u8 start = arg0->_9a54;
                fn_80016640(arg0, arg0->_000c[i]._4, 1, arg0->_000c[i]._8);
                int queued = arg0->_1170;
                fn_8001FBDC(arg0, start);
                if (queued != arg0->_1170) {
                    arg0->_0054 = 3;
                }
                arg0->_000c[i]._0 = 0;
                arg0->_0008--;
                break;
            }
            case 7:
                fn_8000E194(arg0, arg0->_000c[i]._4);
                arg0->_000c[i]._0 = 0;
                arg0->_0008--;
                break;
            case 8:
                fn_80015234(arg0, 0);
                fn_80020D44(arg0);
                arg0->_000c[i]._0 = 0;
                arg0->_0008--;
                break;
            case 9:
                arg0->_000c[i]._0 = 0;
                arg0->_0008--;
                break;
            case 0: break;
        }
    }
    if (count != arg0->_0008) {
        for (j = 0; j < arg0->_0008; j++) {
            if (arg0->_000c[j]._0 == 0) {
                for (k = count - 1; k > j; k--) {
                    if (arg0->_000c[k]._0 != 0) {
                        arg0->_000c[j]._0 = arg0->_000c[k]._0;
                        arg0->_000c[j]._4 = arg0->_000c[k]._4;
                        arg0->_000c[j]._8 = arg0->_000c[k]._8;
                        arg0->_000c[k]._0 = 0;
                        count--;
                        break;
                    }
                }
            }
        }
        fn_8000C52C(str + 0x527, count, arg0->_0008);
    }
}

// TODO Stops the sounds of the object when one is active.
void fn_8000DE70(Unk8063E970 *p) {
    if (p->_1070._00 != 0 || p->_1170 != 0) {
        fn_80015234(p, 0);
        fn_80020BF8(p);
    }
}

// TODO Counts the entries of each side and flags 0x3C when one of them has the 0x9F value.
void fn_8000DEC4(Unk8063E970 *bp) {
    u32 found;
    u8 i;
    u32 j;
    if (bp->_003f == 2 || bp->_003f == 4) {
        found = 0;
        memset(bp->_9db8, 0, 4);
        for (i = 0; i < bp->_003f; i++) {
            for (j = 0; j < 6; j++) {
                u16 v = fn_8000DFC4(bp, i, j, 5, 0);
                if (v != 0 && v != 0xffff) {
                    bp->_9db8[i]++;
                    if ((u8)fn_8000DFC4(bp, i, j, 0x9f, 0)) {
                        found = 1;
                    }
                }
            }
        }
        if (found == 1) {
            bp->_003c |= 2;
        }
    }
}

// TODO Returns fn_803DAE64 for side a, entry b and value c, folding a for two sides.
u32 fn_8000DFC4(Unk8063E970 *p, int a, u8 b, int c, void *d) {
    u8 m;
    if (b >= 7) {
        fn_8000C52C(lbl_804093EB);
    }
    m = p->_003f;
    if (m == 4) {
        return fn_803DAE64(a, b, c, d);
    }
    if (m != 2) {
        fn_8000C52C(lbl_804093CD, m);
    }
    return fn_803DAE64(a & 1, b, c, d);
}

// TODO Starts a new step of the object.
void fn_8000E06C(Unk8063E970 *p) {
    if (p->_0050 > p->_004c) {
        return;
    }
    p->_0050 = p->_004c + 1;
    p->_9daf = 0xff;
    p->_9db2 = 0;
    p->_106c = 0;
    p->_106e = 0;
    p->_106f = 0xff;
    p->_0044 = 0;
    p->_0048 = 0;
    fn_8000E88C(p);
    fn_8000EBAC(p, fn_803C9158());
    p->_28c0 = fn_803C9158();
    p->_28cc = 0;
    p->_28ce = 0;
    p->_28cf = 0;
    p->_28d4[0] = 0;
    p->_28d4[1] = 0;
    p->_285e[0] = p->_285c[0];
    p->_285e[1] = p->_285c[1];
    fn_80015E7C(p, p->_285c, &p->_285c[1], p->_2824, p->_282c, p->_2834, p->_2844, p->_284c);
    p->_2670 = p->_266c;
    p->_9dad = p->_9dac;
    p->_9dac = 0;
    fn_8000C52C(lbl_80406534, fn_8000BC2C(), fn_8000BC50());
    if (p->_9db7) {
        p->_9db7--;
    }
}

// TODO Stops the sounds, plays the next ones and moves to state 3.
void fn_8000E194(Unk8063E970 *p, int x) {
    int r;
    fn_80015234(p, 0);
    fn_80020D44(p);
    GSthreadManager::sInstance->sleepCurrentThread();
    fn_8000CD70(p);
    int a[8] = {0};
    int b[8] = {0};
    r = fn_8000EEF4(p, a, b, x);
    fn_80015608(p, r, a, b);
    if (p->_1070._00 > 0) {
        if (fn_80009838() == 1) {
            fn_8000C52C(lbl_80406312);
            fn_80015234(p, 0);
        } else {
            fn_802568BC(&p->_1070);
            if (fn_80009838() == 1) {
                fn_8000C52C(lbl_8040639E);
                fn_80015234(p, 5);
            }
        }
    }
    p->_0044 = 0;
    p->_0048 = 0;
    p->_005c = 0;
    p->_0004 = 3;
}

// TODO Updates the 0x54 state of the object.
void fn_8000E2C8(Unk8063E970 *p) {
    char *str = lbl_80405FC0;
    switch (p->_0054) {
        case 1: {
            int t = fn_8016FA3C();
            if (p->_004c < t) {
                fn_8000C52C(str + 0x5a5, t);
                p->_106c = 0;
                p->_106e = 1;
                p->_106f = 0xff;
                p->_004c = t;
                p->_9db6 = 0;
                if (p->_1170 > 0 && p->_2669 < p->_1170 && fn_80256E24(&p->_1268[p->_2669]) == 1) {
                    p->_9db6 = 1;
                    s16 a = lbl_8063E988->fn_8039394C(p->_1174[p->_2669]);
                    s8 b = lbl_8063E988->fn_80393918(p->_1174[p->_2669]);
                    fn_8000C52C(str + 0x5d1, p->_2669, b, a, p->_1174[p->_2669]);
                }
                fn_80020D44(p);
                GSthreadManager::sInstance->sleepCurrentThread();
                fn_8000CD70(p);
                fn_80016580(p);
                p->_0054 = 2;
                if (p->_1170 == 0) {
                    fn_8000C52C(str + 0x618);
                }
            }
            break;
        }
        case 2: break;
        case 3:
            if (p->_1170 > 0) {
                fn_80020E34(p);
                p->_0054 = 4;
                if (p->_1170 > 0 && p->_123c[0] == 0x1d && p->_2668 < 0) {
                    p->_2668 = 0;
                }
            } else {
                fn_8000C52C(str + 0x639);
                p->_0054 = 4;
            }
            break;
    }
}

// TODO Name: called by fn_8000D1B8; starts the message of a new step (fn_8001297C or fn_800138FC), then plays an idle
// message (fn_80014EE8) once the 0x106C count reaches 10 or 15 seconds
void fn_8000E4A0(Unk8063E970 *arg0) {
    u8 waiting = fn_8005F198();
    if (waiting > 3 && waiting < 0xff) {
        if (arg0->_003f == 4) {
            if (waiting > 0xf && waiting < 0xff) {
                fn_8000C52C(lbl_8040662D);
            }
        } else {
            fn_8000C52C(lbl_8040662D);
        }
    }
    if (arg0->_0050 > 0 && arg0->_0050 <= arg0->_004c) {
        waiting = 0xff;
    }
    u32 active = waiting != 0xff;
    if (arg0->_005c != active) {
        arg0->_005c = active;
        arg0->_106c = 0;
        arg0->_106f = 0xff;
        if (arg0->_005c == 1) {
            if (arg0->_0050 == 0) {
                fn_8000E06C(arg0);
                fn_8000DEC4(arg0);
                fn_80015234(arg0, 0);
                GSthreadManager::sInstance->sleepCurrentThread();
                fn_8000CD70(arg0);
                fn_8001297C(arg0);
                arg0->_1068 = arg0->_0050;
            } else if (arg0->_1068 < arg0->_0050) {
                arg0->_1068 = arg0->_0050;
                fn_800138FC(arg0);
            }
        }
    }
    if (arg0->_005c != 0) {
        Unk8011C974 *info = fn_8011C974();
        int limit = (int)(0.5f + 900.0f * lbl_8063D988);
        int side = 0xff;
        if (fn_8011C974()->_001b == 1) {
            if (arg0->_0044 != arg0->_0048) {
                arg0->_0044 = arg0->_0048;
                arg0->_106c = 0;
            } else if (arg0->_0050 == arg0->_004c) {
                arg0->_106c = 0;
            } else if (arg0->_106e == 0) {
                side = 0;
                arg0->_106c++;
            }
        } else if (waiting == 0xff) {
            arg0->_106c = 0;
            arg0->_106f = 0xff;
        } else {
            switch (info->_000c) {
                case 2:
                    if (arg0->_106f != waiting) {
                        arg0->_106f = waiting;
                        arg0->_106c = 0;
                    } else {
                        int count = (waiting & 1) + ((waiting >> 1) & 1) + ((waiting >> 2) & 1) + ((waiting >> 3) & 1);
                        if (count == 1) {
                            arg0->_106c++;
                            side = (waiting & 5) == 0;
                            limit = (int)(0.5f + 600.0f * lbl_8063D988);
                        } else if (count == arg0->_003f) {
                            side = 0xff;
                            arg0->_106c++;
                            limit = (int)(0.5f + 900.0f * lbl_8063D988);
                        } else {
                            arg0->_106c = 0;
                        }
                    }
                    break;
                case 1:
                    if (arg0->_106f != waiting) {
                        arg0->_106f = waiting;
                        arg0->_106c = 0;
                    } else if (arg0->_106e == 0) {
                        side = waiting & 1;
                        arg0->_106c++;
                        limit = (int)(0.5f + 900.0f * lbl_8063D988);
                    }
                    break;
                default: arg0->_106c = 0; break;
            }
        }
        if (arg0->_106e == 0 && arg0->_106c >= limit && arg0->_0050 > fn_8016FA3C()) {
            if (fn_80256E24(&arg0->_1070) == 1) {
                fn_8000C52C(lbl_8040665A);
            }
            fn_80015234(arg0, 0);
            GSthreadManager::sInstance->sleepCurrentThread();
            fn_8000CD70(arg0);
            fn_80014EE8(arg0, side, info->_000c == 2);
            arg0->_106c = 0;
            arg0->_106e++;
            arg0->_106f = 0xff;
        }
    }
}

// TODO Fills the per-side tables at 0x2890.
void fn_8000E88C(Unk8063E970 *p) {
    u8 i;
    u8 n;
    memset(p->_2890, 0, 8);
    memset(p->_2898, 0, 4);
    memset(p->_289c, 0, 4);
    memset(p->_28a0, 0, 0x10);
    memset(p->_28b0, 0, 4);
    memset(p->_28b4, 0, 4);
    memset(p->_28b8, 0, 4);
    memset(p->_28bc, 0, 4);
    n = p->_003e;
    for (i = 0; i < n; i++) {
        BattleSystem *battleSys;
        int v;
        p->_2890[i] = fn_8000EA70(p, i);
        battleSys = fn_803AC828();
        v = BattleContext_Get(battleSys, BattleSystem_GetBattleContext(battleSys), BATTLECTX_SELECTED_PARTY_SLOT, i);
        p->_2898[i] = v;
        if ((u8)v <= 5) {
            u32 t;
            p->_289c[i] = BattleMon_Get(BattleSystem_GetBattleContext(fn_803AC828()), i, BATTLEMON_ABILITY, NULL);
            p->_28a0[i] =
                BattleMon_Get(BattleSystem_GetBattleContext(fn_803AC828()), i, BATTLEMON_MOVE_EFFECTS_MASK, NULL);
            p->_28b0[i] = BattleMon_Get(BattleSystem_GetBattleContext(fn_803AC828()), i, BATTLEMON_ROLLOUT_COUNT, NULL);
            t = BattleMon_Get(BattleSystem_GetBattleContext(fn_803AC828()), i, BATTLEMON_VOLATILE_STATUS, NULL);
            p->_28b4[i] = (t >> 10) & 3;
            p->_28b8[i] = (t >> 4) & 7;
            p->_28bc[i] =
                BattleMon_Get(BattleSystem_GetBattleContext(fn_803AC828()), i, BATTLEMON_PERISH_SONG_TURNS, NULL);
        } else {
            p->_289c[i] = 0;
            p->_28a0[i] = 0;
            p->_28b0[i] = 0;
            p->_28b4[i] = 0;
            p->_28b8[i] = 0;
            p->_28bc[i] = 0;
        }
    }
}

// TODO Returns the 5 value of entry x.
u16 fn_8000EA70(Unk8063E970 *p, int x) {
    BattleSystem *battleSys = fn_803AC828();
    BattleContext *battleCtx = BattleSystem_GetBattleContext(battleSys);
    return fn_8000DFC4(p, x, BattleContext_Get(battleSys, battleCtx, BATTLECTX_SELECTED_PARTY_SLOT, x), 5, 0);
}

// TODO Sets the per-side table entry k from value v.
void fn_8000EAE0(Unk8063E970 *p, u8 k, u16 v) {
    Unk80035CB0 *x;
    if (v != 0) {
        x = fn_80035D9C();
        if (v != fn_80036554(x, k, 0, 0)) {
            fn_8000C52C(lbl_804066A5);
        }
        p->_2890[k] = v;
        p->_2898[k] = fn_80036E6C(x, k, 0);
        p->_289c[k] = fn_80036E94(x, k, 0);
        p->_28a0[k] = 0;
        p->_28b0[k] = 0;
        p->_28b4[k] = 0;
        p->_28b8[k] = 0;
        p->_28bc[k] = 0;
    }
}

// TODO Stores v in 0x28C4 and flags 0x3C when some bits were cleared.
void fn_8000EBAC(Unk8063E970 *p, u32 v) {
    u32 old = p->_28c4;
    if ((old & 0x80ff) != (v & 0x80ff) && p->_0050 >= 2) {
        if ((old & 3) && !(v & 3)) {
            p->_003c |= 4;
        } else if ((old & 0xC0) && !(v & 0xC0)) {
            p->_003c |= 0x20;
        } else if ((old & 0xC) && !(v & 0xC)) {
            p->_003c |= 8;
        } else if ((old & 0x30) && !(v & 0x30)) {
            p->_003c |= 0x10;
        }
    }
    p->_28c8 = p->_28c4;
    p->_28c4 = v;
}

// TODO Updates the 0x28C0 flags from the entries of block qi.
void fn_8000EC58(Unk8063E970 *p, Unk80035CB0 *q) {
    int n = fn_80035F68(q);
    int i;
    for (i = 0; i < n; i++) {
        u32 x;
        switch (q->_96c[i]._04) {
            case 0x13:
                x = p->_28c0;
                if (!(x & 3)) {
                    p->_28c0 = (x & 0xFFFF7F00) | 2;
                }
                break;
            case 0x14:
                x = p->_28c0;
                if (!(x & 0xC0)) {
                    p->_28c0 = (x & 0xFFFF7F00) | 0x80;
                }
                break;
            case 0x15:
                x = p->_28c0;
                if (!(x & 0xC)) {
                    p->_28c0 = (x & 0xFFFF7F00) | 8;
                }
                break;
            case 0x16:
                x = p->_28c0;
                if (!(x & 0x30)) {
                    p->_28c0 = (x & 0xFFFF7F00) | 0x20;
                }
                break;
            case 0x12: p->_28c0 |= 0x8000; break;
            case 0x74:
            case 0x75:
            case 0x76:
            case 0x77: p->_28c0 &= 0xFFFF7F00; break;
            case 0x78: p->_28c0 &= ~0x8000; break;
        }
    }
}

// TODO Copies the current entries and blocks to the previous ones and clears the current ones.
void fn_8000EDB0(Unk8063E970 *bp) {
    int i;
    bp->_9bc8 = bp->_9a54;
    memcpy(bp->_9bcc, bp->_9a58, bp->_9a54 * sizeof(Unk8000CC84));
    bp->_6198 = bp->_28dc;
    memcpy(bp->_619c, bp->_28e0, bp->_28dc * 0x974);
    memset(bp->_9d2c, 0, sizeof(bp->_9d2c));
    for (i = 0; i < bp->_9bc8; i++) {
        bp->_9bcc[i]._04 = &bp->_619c[bp->_9bcc[i]._00];
        bp->_9d2c[bp->_9bcc[i]._1d] = &bp->_9bcc[i];
    }
    memcpy(bp->_9d74, bp->_9d3c, sizeof(bp->_9d3c));
    bp->_9d74[0]._00 = 0;
    bp->_9d74[1]._00 = 0;
    bp->_9a54 = 0;
    bp->_28dc = 0;
    fn_80019310(&bp->_9d3c[0]);
    fn_80019310(&bp->_9d3c[1]);
}

// TODO Rotates the five 0x2674 buffers and clears the first one.
void fn_8000EEBC(Unk8063E970 *p) {
    u8 *last = p->_2674[4];
    int i;
    for (i = 4; i > 0; i--) {
        p->_2674[i] = p->_2674[i - 1];
    }
    p->_2674[0] = last;
    memset(p->_2688, 0, 0x4e);
}

// TODO Name: writes to arg1 the ids of the messages that announce the result of the battle, and to arg2 the side of
// each; the low byte of arg3 is the result (0 for a win, 2 for a draw) and its next byte holds flags; returns the
// number of messages
int fn_8000EEF4(Unk8063E970 *arg0, int *arg1, int *arg2, int arg3) {
    char *str = lbl_80405FC0;
    int count = 0;
    Unk8011C974 *info = fn_8011C974();
    u8 bit27;
    u8 result = arg3;
    u8 flags = arg3 >> 8;
    if (info->_0014 == 3 && fn_8000FF64(arg0, result) == 0) {
        fn_800101FC(arg0, &count, arg1, arg2, arg3);
        return count;
    }
    bool win = result == 0;
    bool draw = result == 2;
    bool flagged = false;
    if (flags & 0xC0) {
        flagged = true;
    }
    u8 rule = info->_0014;
    bit27 = info->_0000_27;
    int number = info->_0016;
    int wins = 0;
    int losses = 0;
    int draws = 0;
    if (rule == 3) {
        int total = fn_80010078(arg0, &wins, &losses, &draws, result);
        win = total == 0;
        draw = total == 2;
        flagged = false;
    }
    if (draw == true) {
        arg1[count] = 0x1D6;
        count++;

    } else {
        arg1[count] = fn_8000FE58(arg0, 0x1D5, 0x1D6, 0x1D7, 0x1D8);
        count++;
    }
    if (!fn_8000D230(arg0)) {
        fn_8000C52C(str + 0x719);
        return count;
    }
    f32 ratios[4] = {0.0f};
    u8 left0 = 0;
    u8 left1 = 0;
    u32 words[4];
    u16 species[4];
    u16 status[4];
    u16 hp[4];
    int total0 = arg0->_9db8[0] + arg0->_9db8[2];
    int total1 = arg0->_9db8[1] + arg0->_9db8[3];
    bool close = false;
    if (!flagged) {
        fn_80015E7C(arg0, &left0, &left1, species, status, words, hp, ratios);
        if (rule != 3) {
            if (total0 == 1 && total1 == 1) {
                if ((left0 == 1 && ratios[0] + ratios[2] < 0.1f && ratios[1] + ratios[3] < 0.0001f) ||
                    (left1 == 1 && ratios[1] + ratios[3] < 0.1f && ratios[0] + ratios[2] < 0.0001f)) {
                    close = true;
                }
            } else {
                if ((left0 == 1 && ratios[0] + ratios[2] < 0.5f && ratios[1] + ratios[3] < 0.0001f) ||
                    (left1 == 1 && ratios[1] + ratios[3] < 0.5f && ratios[0] + ratios[2] < 0.0001f)) {
                    close = true;
                }
            }
        } else if (arg0->_003d == 0) {
            if (wins == 2 && losses == 1 &&
                ((left0 == 1 && ratios[0] + ratios[2] < 0.5f) || (left1 == 1 && ratios[1] + ratios[3] < 0.5f))) {
                close = true;
            }
        } else {
            if (wins == 3 && losses == 2 &&
                (((left0 == 1 || left0 == 2) && ratios[0] + ratios[2] < 0.5f) ||
                 ((left1 == 1 || left1 == 2) && ratios[1] + ratios[3] < 0.5f))) {
                close = true;
            }
        }
    }
    if (draw == true) {
        if (rule != 3) {
            if (flagged == true) {
                arg1[count] = 0x1E6;
                count++;

            } else {
                arg1[count] = 0x1E7;
                count++;
            }
        }
    } else if (info->_000c != 0 && rule != 3 && flagged == true) {
        arg2[count] = win;
        arg1[count] = 0x1E5;
        count++;

    } else if (fn_8011C974()->_001b == 1 && !win) {
        if (close == true) {
            arg2[count] = 0;
            arg1[count] = 0x1D9;
            count++;

        } else {
            arg2[count] = 0;
            arg1[count] = 0x1DA;
            count++;
        }
    } else if (close == true) {
        arg2[count] = !win;
        arg1[count] = 0x1DB;
        count++;

    } else {
        int kind;
        if (rule != 3) {
            if ((win == true && left0 == total0) || (!win && left1 == total1)) {
                if (total0 <= 2 && total1 <= 2) {
                    kind = 1;
                } else {
                    kind = 3;
                }
            } else if ((total0 >= 3 && left0 >= total0 / 2) || (total1 >= 3 && left1 >= total1 / 2)) {
                kind = 1;
            } else if ((left0 >= 2 && left1 == 0 && ratios[0] + ratios[2] >= 1.0f) ||
                       (left0 == 0 && left1 >= 2 && ratios[1] + ratios[3] >= 1.0f)) {
                kind = 2;
            } else {
                kind = 0;
            }
        } else {
            if (draws <= 1 && ((wins >= 1 && losses == 0) || (wins == 0 && losses >= 1))) {
                kind = 3;
            } else if (draws <= 1 && ((wins >= 2 && losses == 1) || (wins == 1 && losses >= 2))) {
                kind = 2;
            } else if ((arg0->_003d == 0 && left0 >= 1 && ratios[0] + ratios[2] >= 0.5f) ||
                       (left1 >= 1 && ratios[1] + ratios[3] >= 0.5f)) {
                kind = 1;
            } else if ((arg0->_003d == 1 && left0 >= 2 && ratios[0] + ratios[2] >= 0.5f) ||
                       (left1 >= 2 && ratios[1] + ratios[3] >= 0.5f)) {
                kind = 1;
            } else {
                kind = 0;
            }
        }
        switch (kind) {
            case 0:
                arg1[count] = win ? 0x1DD : 0x1DE;
                count++;
                break;
            case 1:
                arg2[count] = !win;
                arg1[count] = fn_8000FECC(100) < 50 ? 0x1DC : 0x1DD;
                if (arg1[count] == 0x1DD && !win) {
                    arg1[count] = 0x1DE;
                }
                count++;
                break;
            case 2:
                arg2[count] = !win;
                arg1[count] = win ? 0x1E0 : 0x1E1;
                count++;
                break;
            case 3:
                arg2[count] = !win;
                arg1[count] = win ? 0x1E3 : 0x1E4;
                count++;
                break;
        }
    }
    u32 floor = lbl_8063F640->fn_8022683C();
    if (rule == 8 && bit27 == 0) {
        if (floor != 0x3EE) {
            fn_8000C52C(str + 0x749);
        }
        fn_80010AF0(arg0, &count, arg1, arg2, result);
        return count;
    }
    if (rule == 0xB) {
        fn_80011290(arg0, &count, arg1, arg2, result);
        return count;
    }
    if (info->_000c == 0) {
        if (draw == true) {
            if (rule != 8 && rule != 0xB) {
                if (bit27 == 1) {
                    arg1[count] = (u8)fn_8000BCB0(0) == 0 ? 0x245 : 0x246;
                    count++;

                } else {
                    switch (rule) {
                        case 5:
                            arg1[count] = 0x247;
                            count++;
                            break;
                        case 2:
                        case 6:
                        case 0xA:
                            arg1[count] = (u8)fn_8000BCB0(0) == 0 ? 0x243 : 0x244;
                            count++;
                            break;
                    }
                }
            }
            return count;
        }
        if (win == true) {
            if (bit27 == 1) {
                switch (rule) {
                    case 0:
                        arg1[count] = (u8)fn_8000BCB0(0) == 0 ? 0x20C : 0x20D;
                        count++;
                        break;
                    case 1:
                        arg1[count] = (u8)fn_8000BCB0(0) == 0 ? 0x20F : 0x210;
                        count++;
                        break;
                    case 4:
                        arg1[count] = (u8)fn_8000BCB0(0) == 0 ? 0x211 : 0x212;
                        count++;
                        break;
                    case 5:
                        arg1[count] = (u8)fn_8000BCB0(0) == 0 ? 0x213 : 0x214;
                        count++;
                        break;
                    case 2:
                    case 6:
                    case 0xA:
                        arg1[count] = (u8)fn_8000BCB0(0) == 0 ? 0x215 : 0x216;
                        count++;
                        break;
                    case 7:
                        arg1[count] = (u8)fn_8000BCB0(0) == 0 ? 0x217 : 0x218;
                        count++;
                        break;
                    case 8:
                        arg1[count] = (u8)fn_8000BCB0(0) == 0 ? 0x21D : 0x21E;
                        count++;
                        break;
                    case 9:
                        arg1[count] = (u8)fn_8000BCB0(0) == 0 ? 0x219 : 0x21A;
                        count++;
                        break;

                    case 0xD:
                        switch (info->_0145) {
                            case 0:
                                arg1[count] = (u8)fn_8000BCB0(0) == 0 ? 0x222 : 0x223;
                                count++;
                                break;
                            case 1:
                                arg1[count] = (u8)fn_8000BCB0(0) == 0 ? 0x224 : 0x225;
                                count++;
                                break;
                            case 2:
                                arg1[count] = (u8)fn_8000BCB0(0) == 0 ? 0x226 : 0x227;
                                count++;
                                break;
                            case 3:
                                arg1[count] = (u8)fn_8000BCB0(0) == 0 ? 0x228 : 0x229;
                                count++;
                                break;
                            case 4:
                                arg1[count] = (u8)fn_8000BCB0(0) == 0 ? 0x22A : 0x22B;
                                count++;
                                break;
                            case 5:
                                arg1[count] = (u8)fn_8000BCB0(0) == 0 ? 0x22C : 0x22D;
                                count++;
                                break;
                            case 6:
                                arg1[count] = (u8)fn_8000BCB0(0) == 0 ? 0x22E : 0x22F;
                                count++;
                                break;
                            case 7:
                                arg1[count] = (u8)fn_8000BCB0(0) == 0 ? 0x230 : 0x231;
                                count++;
                                break;

                            default: fn_8000C52C(str + 0x77C, info->_0145); break;
                        }
                        break;
                    case 3:
                    case 0xB:
                    case 0xC: break;
                    default:  fn_8000C52C(str + 0x7A3); break;
                }
                return count;
            }
        } else if (number == 1) {
            arg1[count] = (u8)fn_8000BCB0(0) == 0 ? 0x232 : 0x233;
            return count + 1;

        } else if (bit27 == 1) {
            if (rule == 0xC) {
                arg1[count] = 0x236;
                return count + 1;
            }
            switch (rule) {
                case 0:
                case 1:
                case 6:
                case 7: arg1[count] = (u8)fn_8000BCB0(0) == 0 ? 0x234 : 0x235; return count + 1;

                case 0xD:
                    switch (info->_0145) {
                        case 3:
                        case 7: arg1[count] = (u8)fn_8000BCB0(0) == 0 ? 0x234 : 0x235; return count + 1;
                    }
                    break;
            }
        } else if (info->_0000_26_25 == 1) {
            arg1[count] = (u8)fn_8000BCB0(0) == 0 ? 0x237 : 0x238;
            return count + 1;

        } else {
            arg1[count] = (u8)fn_8000BCB0(0) == 0 ? 0x239 : 0x23A;
            return count + 1;
        }
    }
    return count;
}

// TODO Returns a, b, c or d at random.
u32 fn_8000FE58(void *p, u32 a, u32 b, u32 c, u32 d) {
    u32 r = fn_8000FECC(100);
    if (r < 25) {
        return a;
    }
    if (r < 50) {
        return b;
    }
    if (r < 75) {
        d = c;
    }
    return d;
}

// TODO Returns a random number below n.
#pragma push
#pragma optimize_for_size off
u32 fn_8000FECC(u32 n) {
    u32 *seed = GSmath::getRandSeed();
    u32 lo, hi;
    if (n != 0) {
        lo = (u16)fn_8000FF40(seed);
        hi = fn_8000FF40(seed);
        return ((hi << 16) | lo) % n;
    }
    return 0;
}
#pragma pop

// TODO Advances the random seed p and returns its high half.
u32 fn_8000FF40(u32 *p) {
    *p = *p * 0x343FD + 0x269EC3;
    return *p >> 16;
}

// TODO Returns whether the counts from fn_80010078 reach the limit for the 0x3D mode.
int fn_8000FF64(Unk8063E970 *p, int x) {
    Unk8011C974 *q = fn_8011C974();
    u8 m = p->_003d;
    int t = q->_0018;
    int a, b, c;
    if ((m == 0 && t == 5) || (m == 1 && t == 3)) {
        return 1;
    }
    a = 0;
    b = 0;
    c = 0;
    fn_80010078(p, &a, &b, &c, x);
    m = p->_003d;
    if ((m == 0 && (a == 3 || b == 3)) || (m == 1 && (a == 2 || b == 2))) {
        return 1;
    }
    if (m == 0 && c == 2 && (a == 2 || b == 2)) {
        return 1;
    }
    return 0;
}

// TODO Counts the 0, 1 and 2 values of the 0x80 table of the fn_8011C974 object, then k.
int fn_80010078(void *p, int *a, int *b, int *c, int k) {
    Unk8011C974 *q = fn_8011C974();
    int i;
    int n = q->_0018;
    for (i = 0; i < n - 1; i++) {
        if (i >= 10) {
            fn_8000C52C(lbl_804067D4, n);
            break;
        }
        switch (q->_0080[i]) {
            case 0:  (*a)++; break;
            case 1:  (*b)++; break;
            case 2:  (*c)++; break;
            default: fn_8000C52C(lbl_804067F7, i + 1, q->_0080[i]); break;
        }
    }
    switch (k) {
        case 0:  (*a)++; break;
        case 1:  (*b)++; break;
        case 2:  (*c)++; break;
        default: fn_8000C52C(lbl_804067F7, n, k); break;
    }
    if (*a == *b) {
        return 2;
    }
    return *a <= *b;
}

// TODO Name: appends to arg2 the id that matches the win, loss and draw counts of fn_80010078, and the side to arg3;
// the low byte of arg4 is the result of the battle and its high byte holds flags; called by fn_8000EEF4
int fn_800101FC(Unk8063E970 *arg0, int *arg1, int *arg2, int *arg3, int arg4) {
    Unk8011C974 *info = fn_8011C974();
    u8 result = arg4;
    bool win = result == 0;
    bool draw = result == 2;
    int count = info->_0018;
    bool flagged = false;
    if ((arg4 >> 8) & 0xc0) {
        flagged = true;
    }
    int wins = 0;
    int losses = 0;
    int draws = 0;
    fn_80010078(arg0, &wins, &losses, &draws, result);
    if (draw == true) {
        if (wins + losses == 0) {
            switch (draws) {
                case 1:
                    arg2[*arg1] = 0x67;
                    (*arg1)++;
                    break;
                case 2:
                    if (arg0->_003d == 0) {
                        arg2[*arg1] = 0x69;
                        (*arg1)++;
                    } else {
                        arg2[*arg1] = 0x68;
                        (*arg1)++;
                    }
                    break;
                case 3:
                    arg2[*arg1] = 0x6a;
                    (*arg1)++;
                    break;
                case 4:
                    arg2[*arg1] = 0x6b;
                    (*arg1)++;
                    break;
            }
            return *arg1;
        }
        arg2[*arg1] = 0x6e;
        (*arg1)++;
        return *arg1;
    }
    Unk8000CC84 *entry0 = arg0->_9bb8[0];
    Unk8000CC84 *entry1 = arg0->_9bb8[1];
    if (count == 1 && arg0->_004c == 1 && !flagged && arg0->_003d == 0 &&
        ((entry0 && entry0->_0e[1] == 100) || (entry1 && entry1->_0e[0] == 100))) {
        if (fn_8011C974()->_001b == 1) {
            if (win == true) {
                arg3[*arg1] = 0;
                arg2[*arg1] = 0x5a;
                (*arg1)++;
            } else {
                arg3[*arg1] = 0;
                arg2[*arg1] = 0x5b;
                (*arg1)++;
            }
        } else {
            arg3[*arg1] = !win;
            arg2[*arg1] = 0x5a;
            (*arg1)++;
        }
        return *arg1;
    }
    if (wins == 2 && losses == 2) {
        arg2[*arg1] = 0x66;
        (*arg1)++;
        return *arg1;
    }
    if (wins == 1 && losses == 1) {
        if (arg0->_003d == 0) {
            arg2[*arg1] = 0x62;
            (*arg1)++;
            return *arg1;
        }
        arg2[*arg1] = 0x63;
        (*arg1)++;
        return *arg1;
    }
    if (fn_8011C974()->_001b == 1) {
        if (win == true) {
            if (wins == 1 && losses == 0 && draws == 0) {
                arg3[*arg1] = 0;
                arg2[*arg1] = 0x5c;
                (*arg1)++;
                return *arg1;
            }
            if (wins == 2 && losses == 0) {
                if (draws == 2) {
                    arg3[*arg1] = 0;
                    arg2[*arg1] = 0x5f;
                    (*arg1)++;
                    return *arg1;
                }
                arg3[*arg1] = 0;
                arg2[*arg1] = 0x5e;
                (*arg1)++;
                return *arg1;
            }
            if (wins == 2 && losses == 1) {
                arg3[*arg1] = 0;
                arg2[*arg1] = 0x64;
                (*arg1)++;
                return *arg1;
            }
            arg3[*arg1] = 0;
            arg2[*arg1] = 0x6c;
            (*arg1)++;
            return *arg1;
        }
        if (wins == 0 && losses == 1 && draws == 0) {
            arg3[*arg1] = 0;
            arg2[*arg1] = 0x5d;
            (*arg1)++;
            return *arg1;
        }
        if (wins == 0 && losses == 2) {
            arg3[*arg1] = 0;
            arg2[*arg1] = fn_8000FECC(100) < 50 ? 0x60 : 0x61;
            (*arg1)++;
            return *arg1;
        }
        if (wins == 2 && losses == 1) {
            arg3[*arg1] = 0;
            arg2[*arg1] = 0x65;
            (*arg1)++;
            return *arg1;
        }
        arg3[*arg1] = 0;
        arg2[*arg1] = 0x6d;
        (*arg1)++;
        return *arg1;
    }
    if ((wins == 0 && losses == 1 && draws == 0) || (wins == 1 && losses == 0 && draws == 0)) {
        arg3[*arg1] = !win;
        arg2[*arg1] = 0x5c;
        (*arg1)++;
        return *arg1;
    }
    if ((wins == 0 && losses == 2) || (wins == 2 && losses == 0)) {
        if (draws == 2) {
            arg3[*arg1] = !win;
            arg2[*arg1] = 0x5f;
            (*arg1)++;
            return *arg1;
        }
        arg3[*arg1] = !win;
        arg2[*arg1] = 0x5e;
        (*arg1)++;
        return *arg1;
    }
    if ((wins == 1 && losses == 2) || (wins == 2 && losses == 1)) {
        arg3[*arg1] = !win;
        arg2[*arg1] = 0x64;
        (*arg1)++;
        return *arg1;
    }
    arg3[*arg1] = !win;
    arg2[*arg1] = 0x6c;
    (*arg1)++;
    return *arg1;
}

// TODO Counts the 0, 1 and 2 values of the 0x1C table of the fn_8011C974 object, then k.
int fn_80010968(void *p, int *a, int *b, int *c, int k) {
    Unk8011C974 *q = fn_8011C974();
    int n = q->_0016;
    int i;
    for (i = 0; i < n - 1; i++) {
        if (i >= 100) {
            fn_8000C52C(lbl_80406820, n);
            break;
        }
        switch (q->_001c[i]) {
            case 0:  (*a)++; break;
            case 1:  (*b)++; break;
            case 2:  (*c)++; break;
            default: fn_8000C52C(lbl_80406844, n, q->_001c[i]); break;
        }
    }
    switch (k) {
        case 0:  (*a)++; break;
        case 1:  (*b)++; break;
        case 2:  (*c)++; break;
        default: fn_8000C52C(lbl_80406844, n, q->_001c[i]); break;
    }
    if (*a == *b) {
        return 2;
    }
    return *a <= *b;
}

// TODO Name: appends to arg2 the id that matches the win, loss and draw counts of fn_80010968, or the league points
// once the 0x16 count of the fn_8011C974 object is 5; arg4 is the result of the battle; called by fn_8000EEF4
int fn_80010AF0(Unk8063E970 *arg0, int *arg1, int *arg2, int *arg3, int arg4) {
    int count = fn_8011C974()->_0016;
    if (count <= 4) {
        int wins = 0;
        int losses = 0;
        int draws = 0;
        fn_80010968(arg0, &wins, &losses, &draws, arg4);
        switch (arg4) {
            case 0:
                switch (losses) {
                    case 0:
                        if (draws == 0) {
                            switch (wins) {
                                case 1:
                                    arg2[*arg1] = 0x1f1;
                                    (*arg1)++;
                                    break;
                                case 2:
                                    arg2[*arg1] = 0x1f2;
                                    (*arg1)++;
                                    break;
                                case 3:
                                    arg2[*arg1] = 0x1f3;
                                    (*arg1)++;
                                    break;
                                case 4:
                                    arg2[*arg1] = 0x1f5;
                                    (*arg1)++;
                                    break;
                            }
                        } else {
                            if (wins >= 2) {
                                arg2[*arg1] = 0x1f8;
                                (*arg1)++;
                            } else {
                                arg2[*arg1] = 0x1f4;
                                (*arg1)++;
                            }
                        }
                        break;
                    case 1:
                        switch (wins) {
                            case 1:
                                arg2[*arg1] = 0x1f6;
                                (*arg1)++;
                                break;
                            case 2:
                                arg2[*arg1] = 0x1f7;
                                (*arg1)++;
                                break;
                            case 3:
                                arg2[*arg1] = 0x1f8;
                                (*arg1)++;
                                break;
                        }
                        break;
                    case 2:
                        if (wins == 1) {
                            arg2[*arg1] = 0x1f9;
                            (*arg1)++;
                        } else {
                            arg2[*arg1] = 0x1f6;
                            (*arg1)++;
                        }
                        break;
                    case 3:
                        arg2[*arg1] = 0x1f9;
                        (*arg1)++;
                        break;
                }
                break;
            case 1:
                switch (wins) {
                    case 0:
                        if (draws == 0) {
                            switch (losses) {
                                case 1:
                                    arg2[*arg1] = 0x1e8;
                                    (*arg1)++;
                                    break;
                                case 2:
                                    arg2[*arg1] = 0x1e9;
                                    (*arg1)++;
                                    break;
                                case 3:
                                    arg2[*arg1] = fn_8000FECC(100) < 50 ? 0x1ea : 0x1eb;
                                    (*arg1)++;
                                    break;
                                case 4:
                                    arg2[*arg1] = 0x1ec;
                                    (*arg1)++;
                                    break;
                            }
                        } else {
                            if (losses == 3) {
                                arg2[*arg1] = 0x1ec;
                                (*arg1)++;
                            } else {
                                arg2[*arg1] = 0x1ea;
                                (*arg1)++;
                            }
                        }
                        break;
                    case 1:
                        switch (losses) {
                            case 1:
                                arg2[*arg1] = 0x1ed;
                                (*arg1)++;
                                break;
                            case 2:
                                arg2[*arg1] = 0x1ee;
                                (*arg1)++;
                                break;
                            case 3:
                                arg2[*arg1] = 0x1ef;
                                (*arg1)++;
                                break;
                        }
                        break;
                    case 2:
                        if (losses == 1) {
                            arg2[*arg1] = 0x1f0;
                            (*arg1)++;
                        } else {
                            arg2[*arg1] = 0x1ed;
                            (*arg1)++;
                        }
                        break;
                    case 3:
                        arg2[*arg1] = 0x1f0;
                        (*arg1)++;
                        break;
                }
                break;
            case 2:
                if (wins == 1 && losses == 1) {
                    arg2[*arg1] = 0x1fd;
                    (*arg1)++;
                } else if (wins + losses == 0) {
                    switch (draws) {
                        case 1: break;
                        case 2:
                        case 3:
                            arg2[*arg1] = 0x1fb;
                            (*arg1)++;
                            break;
                        case 4:
                            arg2[*arg1] = 0x1fc;
                            (*arg1)++;
                            break;
                    }
                } else if (draws == 1 && wins + losses == 1) {
                    arg2[*arg1] = 0x1fa;
                    (*arg1)++;
                } else if (wins > losses) {
                    arg2[*arg1] = 0x1fe;
                    (*arg1)++;
                } else if (wins < losses) {
                    arg2[*arg1] = 0x1ff;
                    (*arg1)++;
                } else {
                    fn_8000C52C(lbl_80406873, wins, losses, draws);
                }
                break;
        }
    } else if (count == 5) {
        u8 order = fn_80083184(0);
        u8 points = fn_80082CA0(0);
        u8 lastPoints = fn_80082CA0(5);
        u8 highestPoints = 0;
        for (int i = 1; i < 5; i++) {
            if (highestPoints < fn_80082CA0(i)) {
                highestPoints = fn_80082CA0(i);
            }
        }
        if (order != 0xff && points != 0xff && highestPoints != 0xff) {
            fn_8000C52C(lbl_80406891, order, points, lastPoints, highestPoints);
            if (order == 1) {
                if (arg4 == 0 && points - lastPoints >= 0 &&
                    ((arg0->_003d == 0 && points - highestPoints >= 4) ||
                     (arg0->_003d == 1 && points - highestPoints >= 5))) {
                    arg2[*arg1] = 0x208;
                    (*arg1)++;
                }
            } else if ((arg0->_003d == 0 && highestPoints - points >= 4) ||
                       (arg0->_003d == 1 && highestPoints - points >= 5)) {
                arg2[*arg1] = 0x20b;
                (*arg1)++;
            }
        }
    }
    return *arg1;
}

// TODO Appends to out the id that matches the 0x16 count of the fn_8011C974 object.
int fn_80011290(void *p, int *cnt, int *out, int *unused, int k) {
    Unk8011C974 *q = fn_8011C974();
    int l = fn_80162A90(0x38);
    fn_8000C52C(lbl_804068E0, q->_0016, l, k);
    switch (k) {
        case 0: {
            u16 t = q->_0016;
            if (l >= 5 && t == l + 1) {
                out[*cnt] = !(u8)fn_8000BCB0(0) ? 0x206 : 0x207;
                (*cnt)++;
            } else {
                switch (t) {
                    case 10:
                        out[*cnt] = !(u8)fn_8000BCB0(0) ? 0x200 : 0x201;
                        (*cnt)++;
                        break;
                    case 0x32:
                        out[*cnt] = !(u8)fn_8000BCB0(0) ? 0x202 : 0x203;
                        (*cnt)++;
                        break;
                    case 0x64:
                        out[*cnt] = !(u8)fn_8000BCB0(0) ? 0x204 : 0x205;
                        (*cnt)++;
                        break;
                }
            }
            break;
        }
        case 1:
        case 2: {
            int t = q->_0016 - 1;
            if (l >= 5 && t > l) {
                if (t >= 100) {
                    out[*cnt] = !(u8)fn_8000BCB0(0) ? 0x23b : 0x23c;
                    (*cnt)++;
                } else {
                    out[*cnt] = !(u8)fn_8000BCB0(0) ? 0x23d : 0x23e;
                    (*cnt)++;
                }
            } else if (t >= 8) {
                out[*cnt] = !(u8)fn_8000BCB0(0) ? 0x23f : 0x240;
                (*cnt)++;
            } else {
                out[*cnt] = !(u8)fn_8000BCB0(0) ? 0x241 : 0x242;
                (*cnt)++;
            }
            break;
        }
    }
    return *cnt;
}

// TODO Name: picks the opening messages from the rule, the place and the results so far, and plays them. The log string
// at 0x967 is "AppearTrainerSoundMsg is called by not-introduce stage.".
// TODO Does not match yet: map and, in the cases 4 to 0xB of the switch on rule when played is 0, id are in r21, not
// r22.
void fn_80011514(Unk8063E970 *arg0) {
    char *str = lbl_80405FC0;
    if (arg0->_0004 != 1) {
        fn_8000C52C(str + 0x967);
        return;
    }
    fn_80015234(arg0, 0);
    GSthreadManager::sInstance->sleepCurrentThread();
    fn_8000CD70(arg0);
    Unk8011C974 *info = fn_8011C974();
    int count = 0;
    int sounds[8] = {0};
    int map = info->_0010;
    if (map != lbl_8063F640->fn_8022683C()) {
        fn_8000C52C(str + 0x9AC, map);
    }
    if (info->_000c == 0) {
        u32 floor = lbl_8063F640->fn_8022683C();
        if (floor < 1000 || floor > 1009) {
            fn_8000C52C(str + 0x9E5);
            return;
        }
        u8 rule = info->_0014;
        int number = info->_0016;
        u8 bit27 = info->_0000_27;
        u32 played = fn_8000C57C(arg0);
        u32 last = fn_8000C378(arg0);
        if (rule == 0xD) {
            if (floor == 0x3F1) {
                if (number == 1) {
                    switch (info->_0145) {
                        case 0:
                            sounds[count] = (s16)fn_80024960(0x2);
                            count++;
                            break;
                        case 1:
                            sounds[count] = (s16)fn_80024960(0x3);
                            count++;
                            break;
                        case 2:
                            sounds[count] = (s16)fn_80024960(0x4);
                            count++;
                            break;
                        case 3:
                            sounds[count] = (s16)fn_80024960(0x5);
                            count++;
                            break;
                        case 4:
                            sounds[count] = (s16)fn_80024960(0x6);
                            count++;
                            break;
                        case 5:
                            sounds[count] = (s16)fn_80024960(0x7);
                            count++;
                            break;
                        case 6:
                            sounds[count] = (s16)fn_80024960(0x8);
                            count++;
                            break;
                        case 7:
                            sounds[count] = (s16)fn_80024960(0x9);
                            count++;
                            break;
                        default: fn_8000C52C(str + 0x77C, info->_0145); break;
                    }
                    if (played == 0) {
                        switch (info->_0145) {
                            case 0:
                                sounds[count] = (s16)fn_80024960(0xA);
                                count++;
                                break;
                            case 1:
                            case 2:
                            case 3:
                            case 4:
                            case 5:
                            case 6: {
                                int first;
                                int second;
                                int third;
                                third = (s16)fn_80024960((u8)fn_8000BCB0(0) == 0 ? 0xD : 0xE);
                                second = (s16)fn_80024960(0xC);
                                first = (s16)fn_80024960(0xB);
                                u32 roll = fn_8000FECC(100);
                                sounds[count] = roll < 33 ? first : (roll < 66 ? second : third);
                                count++;
                            } break;
                            case 7: {
                                int first;
                                int second;
                                int third;
                                third = (s16)fn_80024960((u8)fn_8000BCB0(0) == 0 ? 0xD : 0xE);
                                second = (s16)fn_80024960(0xC);
                                first = (s16)fn_80024960(0xF);
                                u32 roll = fn_8000FECC(100);
                                sounds[count] = roll < 33 ? first : (roll < 66 ? second : third);
                                count++;
                            } break;
                        }
                    } else if (played >= 1) {
                        switch (last) {
                            case 1:
                                sounds[count] = (s16)fn_80024960((u8)fn_8000BCB0(0) == 0 ? 0x12 : 0x13);
                                count++;
                                break;
                            case 2:
                                sounds[count] = (s16)fn_80024960((u8)fn_8000BCB0(0) == 0 ? 0x14 : 0x15);
                                count++;
                                break;
                            default: fn_8000C52C(str + 0xA12); break;
                        }
                    }
                }
            } else {
                fn_8000C52C(str + 0xA34);
            }
        } else if (number == 1) {
            if (floor < 1000 || floor > 1009) {
                fn_8000C52C(str + 0xA62);
            }
            switch (rule) {
                case 0x0:
                    if (floor == 0x3E8) {
                        sounds[count] = (s16)fn_80024960(0x18);
                        count++;
                    } else {
                        fn_8000C52C(str + 0xA91);
                    }
                    break;
                case 0x1:
                    if (floor == 0x3E8) {
                        sounds[count] = (s16)fn_80024960(0x19);
                        count++;
                    } else {
                        fn_8000C52C(str + 0xABE);
                    }
                    break;
                case 0x2:
                    if (floor == 0x3E9) {
                        sounds[count] = (s16)fn_80024960(0x1A);
                        count++;
                    } else {
                        fn_8000C52C(str + 0xAEC);
                    }
                    break;
                case 0x3:
                    if (floor == 0x3EA) {
                        sounds[count] = (s16)fn_80024960(0x1B);
                        count++;
                    } else {
                        fn_8000C52C(str + 0xB18);
                    }
                    break;
                case 0x4:
                    if (floor == 0x3EB) {
                        sounds[count] = (s16)fn_80024960(0x1C);
                        count++;
                    } else {
                        fn_8000C52C(str + 0xB43);
                    }
                    break;
                case 0x5:
                    if (floor == 0x3EC) {
                        sounds[count] = (s16)fn_80024960(0x1D);
                        count++;
                    } else {
                        fn_8000C52C(str + 0xB71);
                    }
                    break;
                case 0x6:
                    if (floor == 0x3ED) {
                        sounds[count] = (s16)fn_80024960(0x1E);
                        count++;
                    } else {
                        fn_8000C52C(str + 0xBA1);
                    }
                    break;
                case 0x7:
                    if (floor == 0x3ED) {
                        sounds[count] = (s16)fn_80024960(0x1F);
                        count++;
                    } else {
                        fn_8000C52C(str + 0xBD3);
                    }
                    break;
                case 0x8:
                    if (floor == 0x3EE) {
                        sounds[count] = (s16)fn_80024960(0x20);
                        count++;
                    } else {
                        fn_8000C52C(str + 0xBFD);
                    }
                    break;
                case 0x9:
                    if (floor == 0x3F0) {
                        sounds[count] = (s16)fn_80024960(0x21);
                        count++;
                    } else {
                        fn_8000C52C(str + 0xC2A);
                    }
                    break;
                case 0xa:
                    if (floor == 0x3EF) {
                        sounds[count] = (s16)fn_80024960(0x22);
                        count++;
                    } else {
                        fn_8000C52C(str + 0xC5A);
                    }
                    break;
                case 0xb:
                    if (floor == 0x3EF) {
                        if (played >= 1 && last == 1) {
                            sounds[count] = (s16)fn_80024960((u8)fn_8000BCB0(0) == 0 ? 0x23 : 0x24);
                            count++;
                        } else {
                            sounds[count] = (s16)fn_80024960(0x25);
                            count++;
                        }
                    } else {
                        fn_8000C52C(str + 0xC87);
                    }
                    break;
                case 0xc:
                    if (floor == 0x3F1) {
                        sounds[count] = (s16)fn_80024960(0x26);
                        count++;
                    } else {
                        fn_8000C52C(str + 0xCB6);
                    }
                    break;
                case 0xd: break;
                default:  fn_8000C52C(str + 0xCE6); break;
            }
            if (played == 0) {
                switch (rule) {
                    case 0:
                    case 1:
                    case 2:
                    case 7: {
                        int first;
                        int second;
                        int third;
                        third = (s16)fn_80024960((u8)fn_8000BCB0(0) == 0 ? 0xD : 0xE);
                        second = (s16)fn_80024960(0xC);
                        first = (s16)fn_80024960(0xB);
                        u32 roll = fn_8000FECC(100);
                        sounds[count] = roll < 33 ? first : (roll < 66 ? second : third);
                        count++;
                    } break;
                    case 3:
                        if (floor == 0x3EA) {
                            int first;
                            int second;
                            int third;
                            int fourth;
                            int fifth;
                            fifth = (s16)fn_80024960(0x28);
                            fourth = (s16)fn_80024960(0x27);
                            third = (s16)fn_80024960((u8)fn_8000BCB0(0) == 0 ? 0xD : 0xE);
                            second = (s16)fn_80024960(0xC);
                            first = (s16)fn_80024960(0xB);
                            u32 roll = fn_8000FECC(100);
                            sounds[count] =
                                roll < 20 ? first :
                                            (roll < 40 ? second : (roll < 60 ? third : (roll < 80 ? fourth : fifth)));
                            count++;
                        } else {
                            fn_8000C52C(str + 0xB18);
                        }
                        break;
                    case 0x4:
                        if (floor == 0x3EB) {
                            int id = (u8)fn_8000BCB0(0) == 0 ? 0xD : 0xE;
                            sounds[count] = fn_80012908(arg0,
                                                        (s16)fn_80024960(0xB),
                                                        (s16)fn_80024960(0xC),
                                                        (s16)fn_80024960(id),
                                                        (s16)fn_80024960(0x29));
                            count++;
                        } else {
                            fn_8000C52C(str + 0xB43);
                        }
                        break;
                    case 0x5:
                        if (floor == 0x3EC) {
                            int id = (u8)fn_8000BCB0(0) == 0 ? 0xD : 0xE;
                            sounds[count] = fn_80012908(arg0,
                                                        (s16)fn_80024960(0xB),
                                                        (s16)fn_80024960(0xC),
                                                        (s16)fn_80024960(id),
                                                        (s16)fn_80024960(0x2A));
                            count++;
                        } else {
                            fn_8000C52C(str + 0xD05);
                        }
                        break;
                    case 0x6:
                        if (floor == 0x3ED) {
                            int id = (u8)fn_8000BCB0(0) == 0 ? 0xD : 0xE;
                            sounds[count] = fn_80012908(arg0,
                                                        (s16)fn_80024960(0xB),
                                                        (s16)fn_80024960(0xC),
                                                        (s16)fn_80024960(id),
                                                        (s16)fn_80024960(0x2B));
                            count++;
                        } else {
                            fn_8000C52C(str + 0xBA1);
                        }
                        break;
                    case 0x8:
                        if (floor == 0x3EE) {
                            int id = (u8)fn_8000BCB0(0) == 0 ? 0xD : 0xE;
                            sounds[count] = fn_80012908(arg0,
                                                        (s16)fn_80024960(0xB),
                                                        (s16)fn_80024960(0xC),
                                                        (s16)fn_80024960(id),
                                                        (s16)fn_80024960(0x2C));
                            count++;
                        } else {
                            fn_8000C52C(str + 0xBFD);
                        }
                        break;
                    case 0x9:
                        if (floor == 0x3F0) {
                            int id = (u8)fn_8000BCB0(0) == 0 ? 0xD : 0xE;
                            sounds[count] = fn_80012908(arg0,
                                                        (s16)fn_80024960(0xB),
                                                        (s16)fn_80024960(0xC),
                                                        (s16)fn_80024960(id),
                                                        (s16)fn_80024960(0x2D));
                            count++;
                        } else {
                            fn_8000C52C(str + 0xC2A);
                        }
                        break;
                    case 0xa:
                        if (floor == 0x3EF) {
                            int id = (u8)fn_8000BCB0(0) == 0 ? 0xD : 0xE;
                            sounds[count] = fn_80012908(arg0,
                                                        (s16)fn_80024960(0xB),
                                                        (s16)fn_80024960(0xC),
                                                        (s16)fn_80024960(id),
                                                        (s16)fn_80024960(0x2E));
                            count++;
                        } else {
                            fn_8000C52C(str + 0xC2A);
                        }
                        break;
                    case 0xb:
                        if (floor == 0x3EF) {
                            u32 other = (u8)fn_8000BCB0(0) == 0 ? 0x10 : 0x11;
                            int id = (u8)fn_8000BCB0(0) == 0 ? 0xD : 0xE;
                            sounds[count] = fn_80012908(arg0,
                                                        (s16)fn_80024960(0xB),
                                                        (s16)fn_80024960(0xC),
                                                        (s16)fn_80024960(id),
                                                        (s16)fn_80024960(other));
                            count++;
                        } else {
                            fn_8000C52C(str + 0xC87);
                        }
                        break;
                    case 0xc:
                    case 0xd: break;
                    default:  fn_8000C52C(str + 0xCE6); break;
                }
            } else if (last == 1) {
                switch (rule) {
                    case 0:
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                    case 5:
                    case 6:
                    case 7:
                    case 8:
                    case 9:
                    case 0xa:
                        if ((u8)fn_8000BCB0(0) == 0) {
                            int first;
                            int second;
                            second = (s16)fn_80024960(0x12);
                            first = (s16)fn_80024960(0x10);
                            u32 roll = fn_8000FECC(100);
                            sounds[count] = roll < 50 ? first : second;
                        } else {
                            int first;
                            int second;
                            second = (s16)fn_80024960(0x13);
                            first = (s16)fn_80024960(0x11);
                            u32 roll = fn_8000FECC(100);
                            sounds[count] = roll < 50 ? first : second;
                        }
                        count++;
                        break;
                    case 0xb:
                    case 0xc:
                    case 0xd: break;
                    default:  fn_8000C52C(str + 0xCE6); break;
                }
            } else if (last == 2) {
                switch (rule) {
                    case 0:
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                    case 5:
                    case 6:
                    case 7:
                    case 8:
                    case 9:
                    case 0xa:
                        if ((u8)fn_8000BCB0(0) == 0) {
                            int first;
                            int second;
                            int third;
                            third = (s16)fn_80024960(0x33);
                            second = (s16)fn_80024960(0x31);
                            first = (s16)fn_80024960(0x2F);
                            u32 roll = fn_8000FECC(100);
                            sounds[count] = roll < 33 ? first : (roll < 66 ? second : third);
                        } else {
                            int first;
                            int second;
                            int third;
                            third = (s16)fn_80024960(0x34);
                            second = (s16)fn_80024960(0x32);
                            first = (s16)fn_80024960(0x30);
                            u32 roll = fn_8000FECC(100);
                            sounds[count] = roll < 33 ? first : (roll < 66 ? second : third);
                        }
                        count++;
                        break;
                    case 0xb:
                    case 0xc:
                    case 0xd: break;
                    default:  fn_8000C52C(str + 0xCE6); break;
                }
            } else {
                fn_8000C52C(str + 0xA12);
            }
        } else if (rule == 0xB) {
            if (number % 10 == 0) {
                switch (number) {
                    case 10:
                        sounds[count] = (s16)fn_80024960((u8)fn_8000BCB0(0) == 0 ? 0x35 : 0x36);
                        count++;
                        break;
                    case 50:
                        sounds[count] = (s16)fn_80024960((u8)fn_8000BCB0(0) == 0 ? 0x37 : 0x38);
                        count++;
                        break;
                    case 100:
                        sounds[count] = (s16)fn_80024960((u8)fn_8000BCB0(0) == 0 ? 0x39 : 0x3A);
                        count++;
                        break;
                }
            }
        } else if (bit27 == 1) {
            switch (rule) {
                case 0xC:
                    if (played == 0) {
                        sounds[count] = (s16)fn_80024960(0x3B);
                        count++;
                    }
                    break;
                default:
                    if (played == 0) {
                        int first;
                        int second;
                        second = (s16)fn_80024960((u8)fn_8000BCB0(0) == 0 ? 0x3D : 0x3E);
                        first = (s16)fn_80024960(0x3C);
                        u32 roll = fn_8000FECC(100);
                        sounds[count] = roll < 50 ? first : second;
                        count++;
                    }
                    break;
            }
        } else if (rule == 8) {
            if (number == 5) {
                sounds[count] = (s16)fn_80024960(0x3F);
                count++;
                u8 order = fn_80083184(0);
                u8 points = fn_80082CA0(0);
                u8 lastPoints = fn_80082CA0(5);
                u8 highestPoints = 0;
                for (int i = 1; i < 5; i++) {
                    if (highestPoints < fn_80082CA0(i)) {
                        highestPoints = fn_80082CA0(i);
                    }
                }
                if (order != 0xff && points != 0xff && highestPoints != 0xff) {
                    fn_8000C52C(str + 0x8D1, order, points, lastPoints, highestPoints);
                    if ((arg0->_003d == 0 && points - highestPoints >= 4 && points - lastPoints >= 4) ||
                        (arg0->_003d == 1 && points - highestPoints >= 5 && points - lastPoints >= 5)) {
                        sounds[count] = (s16)fn_80024960(0x54);
                        count++;
                        sounds[count] = (s16)fn_80024960(0x40);
                        count++;
                    } else if ((arg0->_003d == 0 && points - highestPoints >= 4 && points - lastPoints >= 0) ||
                               (arg0->_003d == 1 && points - highestPoints >= 5 && points - lastPoints >= 0)) {
                        sounds[count] = (s16)fn_80024960(0x54);
                        count++;
                        sounds[count] = (s16)fn_80024960(0x41);
                        count++;
                    } else if ((arg0->_003d == 0 && points - highestPoints >= -2 && points - lastPoints >= -2) ||
                               (arg0->_003d == 1 && points - highestPoints >= -3 && points - lastPoints >= -3)) {
                        sounds[count] = (s16)fn_80024960(0x54);
                        count++;
                        sounds[count] = (s16)fn_80024960(0x42);
                        count++;
                    } else {
                        sounds[count] = (s16)fn_80024960(0x54);
                        count++;
                        sounds[count] = (s16)fn_80024960(0x43);
                        count++;
                    }
                }
            }
        }
        if (count == 0 && rule == 0xB && number >= 12 && fn_8000FECC(100) < 30) {
            switch (number % 3) {
                case 0:
                    sounds[count] = (s16)fn_80024960((u8)fn_8000BCB0(0) == 0 ? 0x44 : 0x45);
                    count++;
                    break;
                case 1:
                    sounds[count] = (s16)fn_80024960((u8)fn_8000BCB0(0) == 0 ? 0x46 : 0x47);
                    count++;
                    break;
                case 2:
                    sounds[count] = (s16)fn_80024960((u8)fn_8000BCB0(0) == 0 ? 0x48 : 0x49);
                    count++;
                    break;
            }
        }
    } else if (info->_000c == 2 && info->_0014 == 5 && info->_0016 == 1) {
        if (lbl_8063F640->fn_8022683C() == 0x3F2) {
            sounds[count] = (s16)fn_80024960(0x4A);
            count++;
        } else {
            fn_8000C52C(str + 0xD36);
        }
    }
    if (count == 0 && info->_0014 == 5 && info->_0000_26_25 == 2) {
        sounds[count] = (s16)fn_80024960(0x4B);
        count++;
        int first;
        int second;
        second = (s16)fn_80024960(0xC);
        first = (s16)fn_80024960(0xB);
        u32 roll = fn_8000FECC(100);
        sounds[count] = roll < 50 ? first : second;
        count++;
    }
    if (count > 0) {
        fn_80015740(arg0, count, sounds);
        fn_8000C52C(str + 0xD60, sounds[0]);
        arg0->_003c |= 1;
        if (fn_80009838() == 1) {
            fn_8000C52C(str + 0x352);
            fn_80015234(arg0, 0);
        } else {
            fn_802568BC(&arg0->_1070);
            if (fn_80009838() == 1) {
                fn_8000C52C(str + 0x3DE);
                fn_80015234(arg0, 5);
            }
        }
    } else {
        fn_8000C52C(str + 0xD8C);
    }
}

// TODO Returns a, b, c or d at random.
u32 fn_80012908(void *p, u32 a, u32 b, u32 c, u32 d) {
    u32 r = fn_8000FECC(100);
    if (r < 25) {
        return a;
    }
    if (r < 50) {
        return b;
    }
    if (r < 75) {
        d = c;
    }
    return d;
}

// TODO Name: picks the second opening message (0xBE to 0xC1, 0x249 to 0x25D, or one built from the names of the
// species) and plays it
void fn_8001297C(Unk8063E970 *arg0) {
    char *str = lbl_80405FC0;
    Unk8011C974 *info = fn_8011C974();
    int sounds[8];
    int groups[8];
    Unk800137EC party[4];
    int nameSounds[4];
    int nameGroups[4];
    int count = 0;
    if (info->_0014 == 3 && info->_0018 >= 2) {
        switch (info->_0018) {
            case 2:  fn_8001585C(arg0, 0xBE, sounds, groups, &count, 8); break;
            case 3:  fn_8001585C(arg0, 0xBF, sounds, groups, &count, 8); break;
            case 4:  fn_8001585C(arg0, 0xC0, sounds, groups, &count, 8); break;
            case 5:  fn_8001585C(arg0, 0xC1, sounds, groups, &count, 8); break;
            default: fn_8000C52C(str + 0xE44, info->_0018); break;
        }
    }
    fn_800137EC(arg0, party);
    u8 i;
    u8 clients = arg0->_003e;
    if (count == 0) {
        int atLeast5 = 0;
        int onlyType7 = 0;
        int onlyType15 = 0;
        int onlyType10 = 0;
        int onlyType1 = 0;
        int type7 = 0;
        int type15 = 0;
        int type10 = 0;
        int type1 = 0;
        int type11 = 0;
        for (i = 0; i < clients; i++) {
            Unk800137EC *member = &party[i];
            if (member->_0 >= 1 && member->_0 <= 0x1ED) {
                if (member->_4 >= 5) {
                    atLeast5++;
                }
                if (member->_5 == member->_6) {
                    switch (member->_5) {
                        case 0x7:
                            onlyType7++;
                            type7++;
                            break;
                        case 0xa:
                            onlyType10++;
                            type10++;
                            break;
                        case 0x1:
                            onlyType1++;
                            type1++;
                            break;
                        case 0xf:
                            onlyType15++;
                            type15++;
                            break;
                        case 0xb: type11++; break;
                    }
                } else {
                    switch (member->_5) {
                        case 0x7: type7++; break;
                        case 0xa: type10++; break;
                        case 0x1: type1++; break;
                        case 0xf: type15++; break;
                        case 0xb: type11++; break;
                    }

                    switch (member->_6) {
                        case 0x7: type7++; break;
                        case 0xa: type10++; break;
                        case 0x1: type1++; break;
                        case 0xf: type15++; break;
                        case 0xb: type11++; break;
                    }
                }
            }
        }
        if (count == 0 && atLeast5 >= 2) {
            fn_8001585C(arg0, 0x24E, sounds, groups, &count, 8);
        }
        if (count == 0 && onlyType7 + onlyType15 >= 1 && type7 + type15 >= 2 && type10 == 0) {
            fn_8001585C(arg0, 0x24F, sounds, groups, &count, 8);
        }
        if (count == 0 && onlyType10 + onlyType1 >= 1 && type10 + type1 >= 2 && type7 + type15 + type11 == 0) {
            fn_8001585C(arg0, 0x250, sounds, groups, &count, 8);
        }
        if (count == 0 && (u32)fn_803C9180(0x8000) == 1) {
            fn_8001585C(arg0, 0x251, sounds, groups, &count, 8);
        }
        if (count == 0 && !(arg0->_003c & 1)) {
            switch (lbl_8063F640->fn_8022683C()) {
                case 1000: fn_8001585C(arg0, 0x25C, sounds, groups, &count, 8); break;
                case 1001: fn_8001585C(arg0, 0x25D, sounds, groups, &count, 8); break;
                case 1002: fn_8001585C(arg0, 0x255, sounds, groups, &count, 8); break;
                case 1003: fn_8001585C(arg0, 0x258, sounds, groups, &count, 8); break;
                case 1004: fn_8001585C(arg0, 0x25B, sounds, groups, &count, 8); break;
                case 1005:
                    if (info->_0014 == 7) {
                        fn_8001585C(arg0, fn_8000FECC(100) < 50 ? 0x256 : 0x257, sounds, groups, &count, 8);
                    } else {
                        fn_8001585C(arg0, 0x256, sounds, groups, &count, 8);
                    }
                    break;
                case 1006: fn_8001585C(arg0, 0x254, sounds, groups, &count, 8); break;
                case 1007: fn_8001585C(arg0, 0x259, sounds, groups, &count, 8); break;
                case 1008: fn_8001585C(arg0, 0x253, sounds, groups, &count, 8); break;
                case 1009: fn_8001585C(arg0, 0x25A, sounds, groups, &count, 8); break;
            }
            if (count == 0 && info->_0014 != 0xB && !info->_0000_27) {
                if (fn_8000FECC(100) < 50) {
                    fn_8001585C(arg0, 0x249, sounds, groups, &count, 8);
                } else {
                    fn_8001585C(arg0, 0x24A, sounds, groups, &count, 8);
                }
            }
        }
    }
    if (count == 0) {
        u32 roll = fn_8000FECC(100);
        if (arg0->_003d == 1 && (party[0]._0 == 0 || party[1]._0 == 0 || party[2]._0 == 0 || party[3]._0 == 0)) {
            roll = 99;
        }
        if (info->_0014 == 0xB) {
            roll = 99;
        }
        if (roll < 30) {
            s16 first;
            s16 middle;
            s16 last;
            if (roll & 1) {
                first = fn_80024960(0x4C);
                middle = fn_80024960(0x4E);
                last = fn_80024960(0x4F);
            } else {
                first = fn_80024960(0x4C);
                middle = fn_80024960(0x4E);
                last = fn_80024960(0x50);
            }
            if (arg0->_003d == 0) {
                for (i = 0; i < 2; i++) {
                    u16 species = party[i]._0;
                    int variant = fn_80024970(i);
                    nameSounds[i] = (s16)fn_80024C88(species, variant);
                    nameGroups[i] = (s16)fn_80024D04(species, variant);
                    if (nameSounds[i] == 0) {
                        nameSounds[i] = fn_8000BC78((s16)fn_80024960(0x5C));
                        nameGroups[i] = fn_8000BCA4((s16)fn_80024960(0x5C));
                    }
                }
                sounds[count] = fn_8000BC78(first);
                groups[count] = fn_8000BCA4(first);
                count++;
                sounds[count] = nameSounds[0];
                groups[count] = nameGroups[0];
                count++;
                sounds[count] = fn_8000BC78((s16)fn_80024960(0x5C));
                groups[count] = fn_8000BCA4((s16)fn_80024960(0x5C));
                count++;
                sounds[count] = fn_8000BC78(middle);
                groups[count] = fn_8000BCA4(middle);
                count++;
                sounds[count] = nameSounds[1];
                groups[count] = nameGroups[1];
                count++;
                sounds[count] = fn_8000BC78(last);
                groups[count] = fn_8000BCA4(last);
                count++;
            } else {
                for (i = 0; i < 4; i++) {
                    u16 species = party[i]._0;
                    if (species != 0) {
                        int variant;
                        if (i <= 1) {
                            variant = fn_80024970(2);
                        } else {
                            variant = fn_80024970(3);
                        }
                        nameSounds[i] = (s16)fn_80024C88(species, variant);
                        nameGroups[i] = (s16)fn_80024D04(species, variant);
                    } else {
                        nameSounds[i] = 0;
                        nameGroups[i] = 0;
                    }
                    if (nameSounds[i] == 0) {
                        nameSounds[i] = fn_8000BC78((s16)fn_80024960(0x5C));
                        nameGroups[i] = fn_8000BCA4((s16)fn_80024960(0x5C));
                    }
                }
                sounds[count] = fn_8000BC78(first);
                groups[count] = fn_8000BCA4(first);
                count++;
                if (nameSounds[0] != 0) {
                    sounds[count] = nameSounds[0];
                    groups[count] = nameGroups[0];
                    count++;
                }
                if (nameSounds[2] != 0) {
                    sounds[count] = nameSounds[2];
                    groups[count] = nameGroups[2];
                    count++;
                }
                sounds[count] = fn_8000BC78((s16)fn_80024960(0x5C));
                groups[count] = fn_8000BCA4((s16)fn_80024960(0x5C));
                count++;
                sounds[count] = fn_8000BC78(middle);
                groups[count] = fn_8000BCA4(middle);
                count++;
                if (nameSounds[1] != 0) {
                    sounds[count] = nameSounds[1];
                    groups[count] = nameGroups[1];
                    count++;
                }
                if (nameSounds[3] != 0) {
                    sounds[count] = nameSounds[3];
                    groups[count] = nameGroups[3];
                    count++;
                }
                sounds[count] = fn_8000BC78(last);
                groups[count] = fn_8000BCA4(last);
                count++;
            }
        } else if (info->_0014 != 0xB && fn_8000FECC(100) < 50) {
            fn_8001585C(arg0, 0x24B, sounds, groups, &count, 8);
        } else if (arg0->_003c & 1) {
            fn_8001585C(arg0, 0x24C, sounds, groups, &count, 8);
        } else if (info->_0014 == 0xB) {
            if (fn_8000FECC(100) < 40) {
                u16 hp = fn_8001370C(arg0, 0);
                u16 maxHp = fn_8001377C(arg0, 0);
                fn_8000C52C(str + 0xE6C, hp, maxHp);
                if (hp >= maxHp * 9 / 10) {
                    if (arg0->_003d == 0) {
                        fn_8001585C(arg0, 0x24D, sounds, groups, &count, 8);
                    } else {
                        hp = fn_8001370C(arg0, 2);
                        maxHp = fn_8001377C(arg0, 2);
                        fn_8000C52C(str + 0xE8D, hp, maxHp);
                        if (hp >= maxHp * 9 / 10) {
                            fn_8001585C(arg0, 0x24D, sounds, groups, &count, 8);
                        }
                    }
                }
            }
        } else {
            fn_8001585C(arg0, 0x24D, sounds, groups, &count, 8);
        }
    }
    if (count > 0) {
        int j;
        int group;
        int skip;
        fn_802565C0(&arg0->_1070, count, 0, 0, -1, 0);
        for (j = 0; j < count; j++) {
            fn_80256850(&arg0->_1070, j, sounds[j], 0);
            group = groups[j];
            switch (group) {
                case 0:
                case 1:
                case 0x657:
                case 0xAC0:
                case 0x1116:
                case 0x157F: skip = 1; break;
                default:     skip = 0; break;
            }
            if (!skip && group != -1) {
                fn_80254A30(fn_802544D0(), group, 1, 0xC000);
                GSthreadManager::sInstance->sleepCurrentThread();
                fn_8000CD70(arg0);
            }
        }
        fn_8000C52C(str + 0xEAE, sounds[0]);
        if (fn_80009838() == 1) {
            fn_8000C52C(str + 0x352);
            fn_80015234(arg0, 0);
        } else {
            fn_802568BC(&arg0->_1070);
            if (fn_80009838() == 1) {
                fn_8000C52C(str + 0x3DE);
                fn_80015234(arg0, 5);
            }
        }
    } else {
        fn_8000C52C(str + 0xEDC);
    }
}

// TODO Returns the 0xA2 value of entry x.
u16 fn_8001370C(Unk8063E970 *p, int x) {
    BattleSystem *battleSys = fn_803AC828();
    BattleContext *battleCtx = BattleSystem_GetBattleContext(battleSys);
    return fn_8000DFC4(p, x, BattleContext_Get(battleSys, battleCtx, BATTLECTX_SELECTED_PARTY_SLOT, x), 0xa2, 0);
}

// TODO Returns the 0xA3 value of entry x.
u16 fn_8001377C(Unk8063E970 *p, int x) {
    BattleSystem *battleSys = fn_803AC828();
    BattleContext *battleCtx = BattleSystem_GetBattleContext(battleSys);
    return fn_8000DFC4(p, x, BattleContext_Get(battleSys, battleCtx, BATTLECTX_SELECTED_PARTY_SLOT, x), 0xa3, 0);
}

// TODO Fills out with the values of each entry.
void fn_800137EC(Unk8063E970 *p, Unk800137EC *out) {
    u16 v;
    BattleSystem *battleSys;
    u8 i;
    u8 n;
    Unk800137EC *o;
    n = p->_003e;
    for (i = 0; i < n; i++) {
        o = &out[i];
        v = fn_8000EA70(p, i);
        if (v == 0 || v == 0xffff) {
            o->_0 = 0;
            o->_2 = 0;
            continue;
        }
        o->_0 = v;
        battleSys = fn_803AC828();
        o->_2 = fn_8000DFC4(
            p,
            i,
            BattleContext_Get(battleSys, BattleSystem_GetBattleContext(battleSys), BATTLECTX_SELECTED_PARTY_SLOT, i),
            0x9f,
            0);
        u16 idx = lbl_8063CE34.speciesData.fn_80391FFC(v);
        o->_4 = lbl_8063CE34._00.fn_80391200(idx);
        o->_5 = lbl_8063CE34.speciesData.fn_803919C4(v);
        o->_6 = lbl_8063CE34.speciesData.fn_803919F8(v);
    }
}

// TODO Picks a message id from the state kept in arg0 and plays it. Called by fn_8000E4A0.
void fn_800138FC(Unk8063E970 *arg0) {
    char *str = lbl_80405FC0;
    Unk8000EC58 *record;
    int mask10;
    int mask20;
    int side;
    int value;
    int id;
    int k;
    u8 i;
    u8 limit;
    Unk8000CC84 *entry;
    u8 j;
    Unk80035CB0 *obj;
    int m;
    u8 first;
    u8 second;
    int gap;
    Unk8011C974 *info;
    u32 roll;
    int total;
    u16 bits;
    int n;
    u16 ids[4];
    u16 flags[4];
    u32 words[4];
    f32 ratios[4];
    int out;

    if (arg0->_0040 != 4) {
        return;
    }
    if (fn_80256E24(&arg0->_1070) == 1) {
        fn_80020D44(arg0);
        fn_8000C52C(str + 0xfec);
    }
    fn_80015234(arg0, 0);
    info = fn_8011C974();
    if (info->_0014 == 3) {
        return;
    }
    fn_80015D38(arg0);
    first = arg0->_285c[0];
    second = arg0->_285c[1];
    memcpy(ids, arg0->_2824, sizeof(ids));
    memcpy(flags, arg0->_282c, sizeof(flags));
    memcpy(words, arg0->_2834, sizeof(words));
    memcpy(ratios, arg0->_284c, sizeof(ratios));
    fn_8000C52C(str + 0x1012, first, second);
    gap = first - second;
    if (gap < 0) {
        gap = -gap;
    }
    side = -1;
    out = -1;
    value = -1;
    id = 0;
    roll = fn_8000FECC(100);
    total = arg0->_281f[0] + arg0->_281f[1];
    if (arg0->_004c == 1) {
        if (total > 0) {
            switch (total) {
                case 1:
                    id = 1;
                    side = arg0->_281f[0] <= arg0->_281f[1];
                    break;
                case 2:
                    if (arg0->_281f[0] == arg0->_281f[1]) {
                        id = 2;
                    } else {
                        id = 3;
                        side = arg0->_281f[0] <= arg0->_281f[1];
                    }
                    break;
                case 3:
                case 4: id = 4; break;
            }
            if (!fn_800150E0(arg0, id, &out)) {
                id = 0;
            }
        }
        if (id == 0 && info->_0014 != 0xb) {
            int low0 = ratios[0] > 0.0001f && ratios[0] < 0.5f;
            int low1 = ratios[1] > 0.0001f && ratios[1] < 0.5f;
            if (arg0->_003d == 0) {
                if (low0 && low1) {
                    id = 5;
                }
            } else {
                int low2 = ratios[2] > 0.0001f && ratios[2] < 0.5f;
                int low3 = ratios[3] > 0.0001f && ratios[3] < 0.5f;
                if ((low0 || low2) && (low1 || low3)) {
                    id = 5;
                } else if ((low0 && low2) == TRUE && (low1 && low3) == FALSE) {
                    id = 6;
                    side = 1;
                } else if ((low0 && low2) == FALSE && (low1 && low3) == TRUE) {
                    id = 6;
                    side = 0;
                }
            }
            if (!fn_800150E0(arg0, id, &out)) {
                id = 0;
            }
        }
        if (id == 0 && !(arg0->_003c & 2)) {
            int count = ((u8)flags[0] ? 1 : 0) + ((u8)flags[1] ? 1 : 0) + ((u8)flags[2] ? 1 : 0) +
                        ((u8)flags[3] ? 1 : 0) + ((words[0] & 7) ? 1 : 0) + ((words[1] & 7) ? 1 : 0) +
                        ((words[2] & 7) ? 1 : 0) + ((words[3] & 7) ? 1 : 0);
            if (count == 1) {
                u16 all = flags[0] | flags[1] | flags[2] | flags[3];
                if (all & 0x88) {
                    id = 7;
                    side = !((flags[0] | flags[2]) & 0x88);
                } else if (all & 0x10) {
                    id = 0xb;
                    side = !((flags[0] | flags[2]) & 0x10);
                } else if (all & 7) {
                    id = 8;
                    side = !((flags[0] | flags[2]) & 7);
                } else if (all & 0x20) {
                    id = 0xa;
                    side = !((flags[0] | flags[2]) & 0x20);
                }
            } else if (count >= 2) {
                id = 0xc;
                if (count == 2) {
                    if ((flags[0] & 7) && (flags[2] & 7)) {
                        side = 0;
                        id = 9;
                    } else if ((flags[1] & 7) && (flags[3] & 7)) {
                        side = 1;
                        id = 9;
                    }
                }
            }
            if (!fn_800150E0(arg0, id, &out)) {
                id = 0;
            }
        }
        if (id == 0 && total == 0) {
            id = arg0->_2821[0] + arg0->_2821[1] > 0 ? 0xd : 0xe;
            if (!fn_800150E0(arg0, id, &out)) {
                id = 0;
            }
        }
    } else {
        u32 other = fn_8011C974()->_001b != 1;
        if (arg0->_0058 == 0) {
            if (total == 1) {
                if (arg0->_004c >= 4) {
                    if (other == 1) {
                        id = arg0->_281f[0] < arg0->_281f[1] ? 0x10 : 0x11;
                        side = arg0->_281f[0] >= arg0->_281f[1];
                    } else {
                        id = arg0->_281f[0] < arg0->_281f[1] ? 0x10 : 0x12;
                        side = 0;
                    }
                } else {
                    if (other == 1) {
                        id = arg0->_281f[0] < arg0->_281f[1] ? 0x14 : 0x15;
                        side = arg0->_281f[0] >= arg0->_281f[1];
                    } else {
                        id = arg0->_281f[0] < arg0->_281f[1] ? 0x14 : 0x12;
                        side = 0;
                    }
                }
            } else if (total == 2) {
                if (arg0->_281f[0] == arg0->_281f[1]) {
                    id = 0x16;
                } else if (other == 1) {
                    id = arg0->_281f[0] < arg0->_281f[1] ? 0x18 : 0x19;
                    side = arg0->_281f[0] >= arg0->_281f[1];
                } else {
                    id = arg0->_281f[0] < arg0->_281f[1] ? 0x18 : 0x1b;
                    side = 0;
                }
            } else if (total == 3) {
                id = 0x1d;
            } else if (arg0->_281e >= 3) {
                bool high0 = arg0->_003d == 0 ? ratios[0] > 0.5f : ratios[0] > 0.5f && ratios[2] > 0.5f;
                bool high1 = arg0->_003d == 0 ? ratios[1] > 0.5f : ratios[1] > 0.5f && ratios[3] > 0.5f;
                if (arg0->_28d0 == 0 && high0 == 1 && high1 == 1) {
                    switch (roll / 25) {
                        case 0: id = 0x1e; break;
                        case 1: id = 0x1f; break;
                        case 2: id = 0x20; break;
                    }
                }
            }
            if (!fn_800150E0(arg0, id, &out)) {
                id = 0;
            }
        } else if (arg0->_0058 == 1) {
            if (total >= 1) {
                if (first > 1 && second > 1) {
                    if ((first > second && arg0->_281f[0] <= arg0->_281f[1]) ||
                        (first < second && arg0->_281f[0] >= arg0->_281f[1])) {
                        if (gap >= 3) {
                            if (other == 1) {
                                id = 0x21;
                                side = first <= second;
                            } else {
                                id = first > second ? 0x21 : 0x23;
                                side = 0;
                            }
                        } else if (gap == 2) {
                            if (other == 1) {
                                id = 0x25;
                                side = first <= second;
                            } else {
                                id = first > second ? 0x25 : 0x26;
                                side = 0;
                            }
                        } else if (gap == 1) {
                            if (other == 1) {
                                id = 0x27;
                                side = first <= second;
                            } else {
                                id = first > second ? 0x27 : 0x28;
                                side = 0;
                            }
                        }
                    }
                    if (!fn_800150E0(arg0, id, &out)) {
                        id = 0;
                    }
                }
                if (id == 0 && gap == 0) {
                    if (fn_80024178(arg0, 0x21, 0) == 1 || fn_80024178(arg0, 0x22, 0) == 1 ||
                        fn_80024178(arg0, 0x23, 0) == 1 || fn_80024178(arg0, 0x25, 0) == 1 ||
                        fn_80024178(arg0, 0x26, 0) == 1) {
                        if (arg0->_281f[0] != arg0->_281f[1]) {
                            if (arg0->_281f[0] < arg0->_281f[1]) {
                                if (arg0->_285e[0] < arg0->_285e[1]) {
                                    id = 0x29;
                                    side = 0;
                                }
                            } else if (arg0->_285e[0] > arg0->_285e[1]) {
                                id = 0x29;
                                side = 1;
                            }
                        }
                    } else {
                        id = 0x2a;
                    }
                    if (!fn_800150E0(arg0, id, &out)) {
                        id = 0;
                    }
                }
            } else if (arg0->_281e >= 3) {
                id = fn_8000FECC(100) < 50 ? 0x2b : 0x2c;
                if (!fn_800150E0(arg0, id, &out)) {
                    id = 0;
                }
                if (id == 0 && arg0->_281e >= 2) {
                    if ((ratios[0] > 0.0001f && ratios[0] < 0.2f) || (ratios[1] > 0.0001f && ratios[1] < 0.2f)) {
                        id = 0x2e;
                    } else if (arg0->_003d == 1 && ((ratios[2] > 0.0001f && ratios[2] < 0.2f) ||
                                                    (ratios[3] > 0.0001f && ratios[3] < 0.2f))) {
                        id = 0x2e;
                    }
                    if (id == 0) {
                        id = 0x2d;
                    }
                    if (!fn_800150E0(arg0, id, &out)) {
                        id = 0;
                    }
                }
            }
        } else {
            if (total >= 1) {
                if (arg0->_003d == 1) {
                    if ((first == 1 && second >= 2) || (first >= 2 && second == 1)) {
                        side = first != 1;
                        if (ratios[side] > 0.0001f) {
                            value = ids[side];
                        } else {
                            value = ids[side + 2];
                        }
                        if (value >= 1 && value <= 0x1ed) {
                            id = fn_8000FECC(100) < 50 ? 0x2f : 0x30;
                        } else {
                            fn_8000C52C(str + 0x1039, value);
                        }
                    }
                }
                if (id == 0) {
                    if (first == 1 && second == 1) {
                        id = 0x33;
                    } else if (gap >= 2) {
                        // Never true: both orders of first and second are required, where the 0x21 block uses ||.
                        if (first > second && arg0->_281f[1] != 0 && arg0->_281f[0] == 0 && first < second &&
                            arg0->_281f[0] != 0 && arg0->_281f[1] == 0) {
                            id = 0x31;
                            side = first >= second;
                        }
                    } else {
                        if (first > second && arg0->_281f[0] != 0 && arg0->_281f[1] == 0 && first < second &&
                            arg0->_281f[1] != 0 && arg0->_281f[0] == 0) {
                            id = 0x32;
                            side = first >= second;
                        }
                    }
                }
                if (!fn_800150E0(arg0, id, &out)) {
                    id = 0;
                }
            }
            if (id == 0 && (first == 1 || second == 1)) {
                if (first == 1) {
                    if ((ratios[0] > 0.0001f && ratios[0] < 0.2f) ||
                        (arg0->_003d == 1 && ratios[2] > 0.0001f && ratios[2] < 0.2f)) {
                        if (ratios[0] > 0.0001f) {
                            value = ids[0];
                        } else {
                            value = ids[2];
                        }
                        if (value >= 1 && value <= 0x1ed) {
                            id = 0x34;
                        } else {
                            fn_8000C52C(str + 0x106c, value);
                        }
                    }
                }
                if (second == 1) {
                    if ((ratios[1] > 0.0001f && ratios[1] < 0.2f) ||
                        (arg0->_003d == 1 && ratios[3] > 0.0001f && ratios[3] < 0.2f)) {
                        if (ratios[1] > 0.0001f) {
                            value = ids[1];
                        } else {
                            value = ids[3];
                        }
                        if (value >= 1 && value <= 0x1ed) {
                            id = 0x34;
                        } else {
                            fn_8000C52C(str + 0x106c, value);
                        }
                    }
                }
                if (!fn_800150E0(arg0, id, &out)) {
                    id = 0;
                }
            }
            if (id == 0) {
                int weak0 = first == 1 && ratios[0] + ratios[2] < 0.2f;
                int weak1 = second == 1 && ratios[1] + ratios[3] < 0.2f;
                if (weak0 && weak1) {
                    id = 0x35;
                } else if (weak0 || weak1) {
                    switch (roll / 35) {
                        case 0:
                            id = weak0 ? 0x37 : 0x38;
                            side = !weak0;
                            break;
                        case 1:
                            id = 0x39;
                            side = !weak0;
                            break;
                    }
                }
                if (!fn_800150E0(arg0, id, &out)) {
                    id = 0;
                }
            }
        }
    }

    if (id == 0) {
        limit = arg0->_003e;
        for (i = 0; i < limit; i++) {
            entry = arg0->_9bb8[i];
            if (entry == NULL) {
                continue;
            }
            if (i != entry->_1d) {
                fn_8000C52C(str + 0x109a, i, entry->_1d);
                continue;
            }
            if (entry->_30 != arg0->_2898[i] || entry->_30 > 5) {
                continue;
            }
            bits = arg0->_282c[i];
            if ((u8)bits == 0) {
                continue;
            }
            mask10 = bits & 0x10;
            mask20 = bits & 0x20;
            for (j = 0; j < arg0->_9a54; j++) {
                obj = arg0->_9a58[j]._04;
                if (obj == NULL) {
                    continue;
                }
                n = fn_80035F68(obj);
                for (k = 0; k < n; k++) {
                    record = &obj->_96c[k];
                    if (record->_00 != i) {
                        continue;
                    }
                    for (m = 0; m < 2; m++) {
                        if (bits & 7) {
                            switch (record->_0c[m]) {
                                case 0:    break;
                                case 0x32:
                                case 0xcd:
                                case 0xd0:
                                    if (entry->_20 == 0x9c) {
                                        value = ids[entry->_1d];
                                        if (value >= 1 && value <= 0x1ed) {
                                            id = 0x3b;
                                        } else {
                                            fn_8000C52C(str + 0x10ca, value);
                                        }
                                    } else if (record->_00 <= 3) {
                                        value = ids[record->_00];
                                        if (value >= 1 && value <= 0x1ed) {
                                            id = 0x3a;
                                        } else {
                                            fn_8000C52C(str + 0x10f8, value);
                                        }
                                    }
                                    break;
                            }
                        } else if ((bits & 8) || (bits & 0x80) || mask10) {
                            switch (record->_0c[m]) {
                                case 0:     break;
                                case 0x3f:
                                case 0x42:
                                case 0x4f:
                                case 0x55:
                                case 0x490:
                                case 0x493:
                                    if (record->_00 <= 3 && arg0->_289c[record->_00] != 0x5a &&
                                        arg0->_289c[record->_00] != 0x62) {
                                        value = ids[record->_00];
                                        if (value >= 1 && value <= 0x1ed) {
                                            id = 0x3c;
                                        } else {
                                            fn_8000C52C(str + 0x1126, value);
                                        }
                                    }
                                    break;
                            }
                        } else if (mask20) {
                            switch (record->_0c[m]) {
                                case 0:    break;
                                case 0x65:
                                case 0x68:
                                    if (record->_00 <= 3) {
                                        value = ids[record->_00];
                                        if (value >= 1 && value <= 0x1ed) {
                                            id = 0x3d;
                                        } else {
                                            fn_8000C52C(str + 0x1154, value);
                                        }
                                    }
                                    break;
                            }
                        }
                    }
                    if (id != 0) {
                        break;
                    }
                }
                if (id != 0) {
                    break;
                }
            }
            if (id != 0) {
                if (!fn_800150E0(arg0, id, &out)) {
                    id = 0;
                }
                if (id != 0) {
                    break;
                }
            }
        }

        if (arg0->_28c0 != 0) {
            if (id == 0 && (arg0->_28c0 & 0xFFFF7F00)) {
                if (arg0->_28c0 & 0x70000) {
                    id = 0x4e;
                    if (!fn_800150E0(arg0, id, &out)) {
                        id = 0;
                    }
                }
                if (id == 0 && (arg0->_28c0 & 0x7000)) {
                    id = 0x4f;
                    if (!fn_800150E0(arg0, id, &out)) {
                        id = 0;
                    }
                }
            }
            if (id == 0 && (arg0->_28c0 & 0x80FF)) {
                u32 state = arg0->_28c0;
                if (state & 3) {
                    if (arg0->_003c & 4) {
                        id = 0x43;
                    } else if (state == arg0->_28c8) {
                        id = 0x3e;
                    }
                } else if (state & 0xc) {
                    if (arg0->_003c & 8) {
                        id = 0x44;
                    } else if (state == arg0->_28c8) {
                        id = 0x3f;
                    }
                } else if (state & 0x30) {
                    if (arg0->_003c & 0x10) {
                        id = 0x45;
                    } else if (state == arg0->_28c8) {
                        id = 0x40;
                    }
                } else if (state & 0xc0) {
                    if (arg0->_003c & 0x20) {
                        id = 0x46;
                    } else if (state == arg0->_28c8) {
                        id = 0x41;
                    }
                } else if (state & 0x8000) {
                    id = 0x42;
                }
                if (!fn_800150E0(arg0, id, &out)) {
                    id = 0;
                }
            }
        }

        if (id == 0) {
            if (arg0->_281c != 0) {
                switch (lbl_8063CE34.moveData.fn_80392BD4(arg0->_281c)) {
                    case 10: id = 0x47; break;
                    case 13: id = 0x48; break;
                    case 17: id = 0x49; break;
                    case 15: id = 0x4a; break;
                    case 12:
                        switch (arg0->_281c) {
                            case 0xe6:
                            case 0x138: id = 0x4c; break;
                            case 0x140: id = 0x4d; break;
                        }
                        break;
                    case 0:
                        if (arg0->_281c == 0x2f) {
                            id = 0x4d;
                        }
                        break;
                }
            }
            if (!fn_800150E0(arg0, id, &out)) {
                id = 0;
            }
        }

        if (id == 0) {
            if (arg0->_0058 == 2) {
                id = fn_80014E88(arg0, 0x50, 0x51, 0x52);
            } else if (arg0->_0058 == 1) {
                id = 0x53;
            }
            if (id == 0) {
                id = fn_8000FECC(100) < 50 ? 0x54 : 0x55;
            }
            if (!fn_800150E0(arg0, id, &out)) {
                id = 0;
            }
        }
    }

    if (id != 0) {
        fn_80020D44(arg0);
        GSthreadManager::sInstance->sleepCurrentThread();
        fn_8000CD70(arg0);
        fn_800153A8(arg0, id, out, side, value);
        if (arg0->_005c == 0) {
            fn_8000C52C(str + 0x1182, id);
            fn_80015234(arg0, 0);
            return;
        }
        if (fn_80009838() == 1) {
            fn_8000C52C(str + 0x352);
            fn_80015234(arg0, 0);
        } else {
            if (fn_802568BC(&arg0->_1070) != 1) {
                fn_8000C52C(str + 0x11bf, id);
            }
            if (fn_80009838() == 1) {
                fn_8000C52C(str + 0x3de);
                fn_80015234(arg0, 5);
            }
            fn_800241A8(arg0, id, 0);
        }
    } else {
        fn_8000C52C(str + 0x11e8);
    }
    arg0->_280e = id;
}

// TODO Returns a, b or c at random.
u32 fn_80014E88(void *p, u32 a, u32 b, u32 c) {
    u32 r = fn_8000FECC(100);
    if (r < 0x21) {
        return a;
    }
    if (r < 0x42) {
        c = b;
    }
    return c;
}

// TODO Picks a message for step k and plays it.
void fn_80014EE8(Unk8063E970 *p, int k, u32 flag) {
    char *str = lbl_80405FC0;
    int id;
    int out;
    if (p->_004c == 0) {
        if (flag == 1) {
            if (!k || k == 1) {
                id = 0x70;
            } else {
                id = fn_8000FECC(100) < 50 ? 0x70 : 0x71;
            }
        } else {
            if (!k || k == 1) {
                id = fn_8000FECC(100) < 50 ? 0x70 : 0x71;
            } else {
                id = fn_8000FECC(100) < 50 ? 0x70 : 0x71;
            }
        }
    } else {
        if (!k || k == 1) {
            id = fn_8000FE58(p, 0x56, 0x57, 0x58, 0x59);
        } else {
            id = fn_80014E88(p, 0x56, 0x58, 0x59);
        }
    }
    out = -1;
    if (!fn_800150E0(p, id, &out)) {
        id = 0;
    }
    if (id) {
        fn_800153A8(p, id, out, k, 0);
        if (fn_80009838() == 1) {
            fn_8000C52C(str + 0x352);
            fn_80015234(p, 0);
        } else {
            if (fn_802568BC(&p->_1070) == 1) {
                fn_8000C52C(str + 0x1250, id);
            } else {
                fn_8000C52C(str + 0x128b, id);
            }
            if (fn_80009838() == 1) {
                fn_8000C52C(str + 0x3de);
                fn_80015234(p, 5);
            }
            fn_800241A8(p, id, 0);
        }
    } else {
        fn_8000C52C(str + 0x12bd);
    }
    p->_2810 = id;
}

// TODO Returns whether message n can be used now.
bool fn_800150E0(Unk8063E970 *p, int n, void *x) {
    if (n <= 0 || n >= 0x26a) {
        return 0;
    }
    return !fn_80023E28(p, n) ? false : fn_8001515C(p, n, x) != 0;
}

// TODO Picks a variant of message n at random; returns whether one was picked.
int fn_8001515C(void *p, int n, void *x) {
    int *out = (int *)x;
    u32 r;
    u8 c;
    int i;
    u8 cnt;
    u32 sum;
    if (n <= 0 || n >= 0x26a) {
        return 0;
    }
    *out = -1;
    r = fn_8000FECC(100);
    c = fn_80024B50(n, 0);
    if (c) {
        return r < c;
    }
    {
        cnt = fn_80024AEC(n);
        sum = 0;
        for (i = 1; i < cnt; i++) {
            u8 w = fn_80024B50(n, i);
            if (w) {
                sum += w;
                if (r < sum) {
                    *out = i;
                    return 1;
                }
            }
        }
    }
    return 0;
}

// TODO Stops the sound at 0x1070 and waits for it, with mode.
void fn_80015234(Unk8063E970 *p, int x) {
    int i;
    if (p->_1070._00 != 0) {
        if (x > 0) {
            fn_80256BC0(&p->_1070, x);
            i = 0;
            while (fn_8000B720() == 1) {
                if (fn_80009838() != 1) {
                    if (!(i++ < (int)(lbl_80640688 + lbl_80640690 * lbl_8063D988))) {
                        fn_8000C52C(lbl_804072A2);
                        break;
                    }
                }
                GSthreadManager::sInstance->sleepCurrentThread();
                fn_8000CD70(p);
            }
        }
        i = 0;
        while (fn_80256E24(&p->_1070) == 1) {
            if (fn_80009838() != 1) {
                if (!(i++ < (int)(lbl_80640688 + lbl_80640690 * lbl_8063D988))) {
                    fn_8000C52C(lbl_804072A2);
                    break;
                }
            }
            GSthreadManager::sInstance->sleepCurrentThread();
            fn_8000CD70(p);
        }
        fn_802567E8(&p->_1070);
        p->_106c = 0;
        p->_106f = 0xff;
        fn_80254AD0(fn_802544D0(), 1);
    }
}

// TODO Plays message n, variant sel.
void fn_800153A8(Unk8063E970 *p, int n, int c, int x, int y) {
    int buf1[4];
    int buf2[4];
    u8 m;
    int cnt;
    int i;
    if (n <= 0 || n >= 0x26a) {
        return;
    }
    {
        if (p->_1070._00) {
            if (fn_80256E24(&p->_1070) == 1) {
                fn_8000C52C(lbl_804072BB);
            } else {
                fn_80015234(p, 0);
                fn_8000C52C(lbl_804072BB);
            }
        }
        m = fn_80024AEC(n);
        buf1[0] = 0;
        buf1[1] = 0;
        buf1[2] = 0;
        buf1[3] = 0;
        buf2[0] = 0;
        buf2[1] = 0;
        buf2[2] = 0;
        buf2[3] = 0;
        cnt = 0;
        for (i = 0; i < m; i++) {
            s16 id = fn_80024A70(n, i);
            int v;
            if (i > 0 && c != -1 && fn_80024B50(n, i) && i != c) {
                continue;
            }
            v = fn_8000BC78(id);
            if (v < 0x4a38) {
                buf1[cnt] = v;
                buf2[cnt] = fn_8000BCA4(id);
            } else {
                fn_80015968(p, v, x, y, &buf1[cnt], &buf2[cnt]);
            }
            cnt++;
        }
        fn_802565C0(&p->_1070, cnt, 0, 0, -1, 0);
        for (i = 0; i < cnt; i++) {
            int v;
            int skip;
            fn_80256850(&p->_1070, i, buf1[i], 0);
            v = buf2[i];
            switch (v) {
                case 0:
                case 1:
                case 0x657:
                case 0xac0:
                case 0x1116:
                case 0x157f: skip = 1; break;
                default:     skip = 0; break;
            }
            if (!skip && v != -1) {
                fn_80254A30(fn_802544D0(), v, 1, 0xC000);
                GSthreadManager::sInstance->sleepCurrentThread();
                fn_8000CD70(p);
            }
        }
    }
}

// TODO Plays the n messages of ids.
void fn_80015608(Unk8063E970 *p, int n, int *a, int *b) {
    int buf[16];
    int l1;
    int l2;
    int cnt;
    int j;
    int i;
    u8 m;
    s16 id;
    if (!n) {
        return;
    }
    if (p->_1070._00) {
        if (fn_80256E24(&p->_1070) == 1) {
            fn_8000C52C(lbl_804072BB);
        } else {
            fn_80015234(p, 0);
            fn_8000C52C(lbl_804072BB);
        }
    }
    cnt = 0;
    for (i = 0; i < n; i++) {
        m = fn_80024AEC(a[i]);
        for (j = 0; j < m; j++) {
            int v;
            id = fn_80024A70(a[i], j);
            v = fn_8000BC78(id);
            if (v < 0x4a38) {
                buf[cnt] = id;
            } else {
                buf[cnt] = fn_80015968(p, v, b[i], 0, &l1, &l2);
            }
            cnt++;
        }
    }
    fn_80015740(p, cnt, buf);
}

// TODO Plays the n sounds of ids.
void fn_80015740(Unk8063E970 *p, int n, int *a) {
    int i;
    int v;
    int skip;
    fn_802565C0(&p->_1070, n, 0, 0, -1, 0);
    for (i = 0; i < n; i++) {
        fn_80256850(&p->_1070, i, fn_8000BC78(a[i]), 0);
        v = fn_8000BCA4(a[i]);
        switch (v) {
            case 0:
            case 1:
            case 0x657:
            case 0xac0:
            case 0x1116:
            case 0x157f: skip = 1; break;
            default:     skip = 0; break;
        }
        if (!skip && v != -1) {
            fn_80254A30(fn_802544D0(), v, 1, 0xC000);
            GSthreadManager::sInstance->sleepCurrentThread();
            fn_8000CD70(p);
        }
    }
}

// TODO Appends the sounds of message n to outA and outB.
void fn_8001585C(Unk8063E970 *p, int n, int *a, int *b, int *cnt, u32 max) {
    u32 i;
    u8 c;
    if (!fn_80023E28(p, n)) {
        return;
    }
    s16 v = lbl_8063E988->fn_8039394C(n);
    fn_8000C52C(lbl_80407304, (s8)lbl_8063E988->fn_80393918(n), v);
    c = fn_80024AEC(n);
    if (*cnt + c > max) {
        return;
    }
    for (i = 0; i < c; i++) {
        s16 id = fn_80024A70(n, i);
        a[*cnt] = fn_8000BC78(id);
        b[*cnt] = fn_8000BCA4(id);
        (*cnt)++;
    }
    fn_800241A8(p, n, 0);
}

// TODO Name: picks the sound of commentary arg1 (0x4A43 to 0x4A5A) and fills arg4 and arg5 from it
int fn_80015968(void *arg0, int arg1, int arg2, int arg3, int *arg4, int *arg5) {
    char *str = lbl_80405FC0;
    *arg4 = 0;
    switch (arg1) {
        case 0x4a43:
            arg1 = (s16)fn_80024960(0x5c);
            if (arg3 >= 1 && arg3 <= 0x1ed) {
                *arg4 = (s16)fn_80024C88(arg3, 0);
                *arg5 = (s16)fn_80024D04(arg3, 0);
            } else {
                *arg4 = 0;
                *arg5 = 0;
                fn_8000C52C(str + 0x136b, arg3);
            }
            break;
        case 0x4a44:
            arg1 = (s16)fn_80024960(0x5c);
            if (arg3 >= 1 && arg3 <= 0x1ed) {
                *arg4 = (s16)fn_80024C88(arg3, 1);
                *arg5 = (s16)fn_80024D04(arg3, 1);
            } else {
                *arg4 = 0;
                *arg5 = 0;
                fn_8000C52C(str + 0x1397, arg3);
            }
            break;
        case 0x4a45:
            arg1 = (s16)fn_80024960(0x5c);
            if (arg3 >= 1 && arg3 <= 0x1ed) {
                *arg4 = (s16)fn_80024C88(arg3, 2);
                *arg5 = (s16)fn_80024D04(arg3, 2);
            } else {
                *arg4 = 0;
                *arg5 = 0;
                fn_8000C52C(str + 0x13c3, arg3);
            }
            break;
        case 0x4a46:
            arg1 = (s16)fn_80024960(0x5c);
            if (arg3 >= 1 && arg3 <= 0x1ed) {
                *arg4 = (s16)fn_80024C88(arg3, 3);
                *arg5 = (s16)fn_80024D04(arg3, 3);
            } else {
                *arg4 = 0;
                *arg5 = 0;
                fn_8000C52C(str + 0x13ef, arg3);
            }
            break;
        case 0x4a47:
            arg1 = (s16)fn_80024960(0x5c);
            if (arg3 >= 1 && arg3 <= 0x1ed) {
                *arg4 = (s16)fn_80024C88(arg3, 4);
                *arg5 = (s16)fn_80024D04(arg3, 4);
            } else {
                *arg4 = 0;
                *arg5 = 0;
                fn_8000C52C(str + 0x141b, arg3);
            }
            break;
        case 0x4a4d: arg1 = (s16)fn_80024960(0x5c); break;
        case 0x4a57:
            arg1 = (s16)(arg2 == 0 ? fn_80024960(0x54) : fn_80024960(0x55));
            *arg4 = fn_8000BC78(arg1);
            *arg5 = fn_8000BCA4(arg1);
            break;
        case 0x4a58:
            arg1 = (s16)(arg2 == 0 ? fn_80024960(0x56) : fn_80024960(0x57));
            *arg4 = fn_8000BC78(arg1);
            *arg5 = fn_8000BCA4(arg1);
            break;
        case 0x4a59:
            arg1 = (s16)(arg2 == 0 ? fn_80024960(0x58) : fn_80024960(0x59));
            *arg4 = fn_8000BC78(arg1);
            *arg5 = fn_8000BCA4(arg1);
            break;
        case 0x4a5a:
            arg1 = (s16)(arg2 == 0 ? fn_80024960(0x5a) : fn_80024960(0x5b));
            *arg4 = fn_8000BC78(arg1);
            *arg5 = fn_8000BCA4(arg1);
            break;
        default: fn_8000C52C(str + 0x1447, arg1); break;
    }
    if (*arg4 == 0) {
        arg1 = (s16)fn_80024960(0x5c);
        *arg4 = fn_8000BC78(arg1);
        *arg5 = fn_8000BCA4(arg1);
    }
    return arg1;
}

// TODO Updates the 0x58 state from the 0x281F and 0x285C values.
void fn_80015D38(Unk8063E970 *p) {
    if (p->_0058 == 0 && p->_281f[0] + p->_281f[1] > 0) {
        p->_0058 = 1;
        fn_8000C52C(lbl_80407494);
    }
    if (p->_0058 <= 1 && p->_004c >= 3) {
        if (p->_003d == 0) {
            if (p->_285c[0] == 1 || p->_285c[1] == 1) {
                p->_0058 = 2;
                fn_8000C52C(lbl_804074C2);
            }
        } else {
            f32 x = p->_2844[0] + p->_2844[2];
            f32 y = p->_2844[1] + p->_2844[3];
            if ((p->_285c[0] <= 2 && x < lbl_806406A0) || (p->_285c[1] <= 2 && y < lbl_806406A0)) {
                p->_0058 = 2;
                fn_8000C52C(lbl_804074C2);
            }
        }
    }
}

// TODO Name: counts the usable party members of each side in arg1 and arg2, fills the 0x2860 and 0x2878 tables, then
// copies the species, status, volatile status, HP and HP ratio of each battler; called by fn_8000E06C
// TODO Does not match yet: the loop indices and the HP and status locals take other registers.
void fn_80015E7C(Unk8063E970 *arg0, u8 *arg1, u8 *arg2, u16 *arg3, u16 *arg4, u32 *arg5, u16 *arg6, f32 *arg7) {
    u16 hp0, hp1, hp2, hp3, maxHp0, maxHp1, maxHp2, maxHp3, status0, status1, status2, status3;
    u8 count;
    *arg1 = 0;
    *arg2 = 0;
    count = arg0->_003e;
    if (arg0->_003f == 2) {
        for (u8 i = 0; i < 6; i++) {
            status0 = fn_8000DFC4(arg0, 0, i, 0x9f, 0);
            status1 = fn_8000DFC4(arg0, 1, i, 0x9f, 0);
            arg0->_2860[0][i] = status0;
            arg0->_2860[1][i] = status1;
            maxHp0 = fn_8000DFC4(arg0, 0, i, 0xa3, 0);
            maxHp1 = fn_8000DFC4(arg0, 1, i, 0xa3, 0);
            hp0 = fn_8000DFC4(arg0, 0, i, 0xa2, 0);
            hp1 = fn_8000DFC4(arg0, 1, i, 0xa2, 0);
            arg0->_2878[0][i] = maxHp0 ? hp0 * 100 / maxHp0 : 0;
            arg0->_2878[1][i] = maxHp1 ? hp1 * 100 / maxHp1 : 0;
            if ((u16)fn_8000DFC4(arg0, 0, i, 5, 0) && hp0) {
                (*arg1)++;
            }
            if ((u16)fn_8000DFC4(arg0, 1, i, 5, 0) && hp1) {
                (*arg2)++;
            }
        }
        for (u8 i = 0; i < count; i++) {
            int side = i & 1;
            BattleSystem *battleSys = fn_803AC828();
            u8 slot = BattleContext_Get(battleSys,
                                        BattleSystem_GetBattleContext(battleSys),
                                        BATTLECTX_SELECTED_PARTY_SLOT,
                                        i);
            u16 hp = fn_8000DFC4(arg0, side, slot, 0xa2, 0);
            if (slot < 6 && hp) {
                u16 species = fn_8000DFC4(arg0, side, slot, 5, 0);
                arg3[i] = species;
                u16 status = BattleMon_Get(BattleSystem_GetBattleContext(fn_803AC828()), i, BATTLEMON_STATUS, NULL);
                arg4[i] = status;
                u32 volatileStatus =
                    BattleMon_Get(BattleSystem_GetBattleContext(fn_803AC828()), i, BATTLEMON_VOLATILE_STATUS, NULL);
                arg5[i] = volatileStatus;
                arg6[i] = hp;
                u16 maxHp = fn_8000DFC4(arg0, side, slot, 0xa3, 0);
                arg7[i] = (f32)hp / (f32)maxHp;
            } else {
                arg3[i] = 0;
                arg4[i] = 0;
                arg5[i] = 0;
                arg6[i] = 0;
                arg7[i] = 0.0f;
            }
        }
    } else {
        for (u8 i = 0; i < 6; i++) {
            status0 = fn_8000DFC4(arg0, 0, i, 0x9f, 0);
            status1 = fn_8000DFC4(arg0, 1, i, 0x9f, 0);
            status2 = fn_8000DFC4(arg0, 2, i, 0x9f, 0);
            status3 = fn_8000DFC4(arg0, 3, i, 0x9f, 0);
            arg0->_2860[0][i] = status0;
            arg0->_2860[1][i] = status1;
            arg0->_2860[2][i] = status2;
            arg0->_2860[3][i] = status3;
            maxHp0 = fn_8000DFC4(arg0, 0, i, 0xa3, 0);
            maxHp1 = fn_8000DFC4(arg0, 1, i, 0xa3, 0);
            maxHp2 = fn_8000DFC4(arg0, 2, i, 0xa3, 0);
            maxHp3 = fn_8000DFC4(arg0, 3, i, 0xa3, 0);
            hp0 = fn_8000DFC4(arg0, 0, i, 0xa2, 0);
            hp1 = fn_8000DFC4(arg0, 1, i, 0xa2, 0);
            hp2 = fn_8000DFC4(arg0, 2, i, 0xa2, 0);
            hp3 = fn_8000DFC4(arg0, 3, i, 0xa2, 0);
            arg0->_2878[0][i] = maxHp0 ? hp0 * 100 / maxHp0 : 0;
            arg0->_2878[1][i] = maxHp1 ? hp1 * 100 / maxHp1 : 0;
            arg0->_2878[2][i] = maxHp2 ? hp2 * 100 / maxHp2 : 0;
            arg0->_2878[3][i] = maxHp3 ? hp3 * 100 / maxHp3 : 0;
            if ((u16)fn_8000DFC4(arg0, 0, i, 5, 0) && hp0) {
                (*arg1)++;
            }
            if ((u16)fn_8000DFC4(arg0, 2, i, 5, 0) && hp2) {
                (*arg1)++;
            }
            if ((u16)fn_8000DFC4(arg0, 1, i, 5, 0) && hp1) {
                (*arg2)++;
            }
            if ((u16)fn_8000DFC4(arg0, 3, i, 5, 0) && hp3) {
                (*arg2)++;
            }
        }
        for (u8 i = 0; i < 4; i++) {
            BattleSystem *battleSys = fn_803AC828();
            u8 slot = BattleContext_Get(battleSys,
                                        BattleSystem_GetBattleContext(battleSys),
                                        BATTLECTX_SELECTED_PARTY_SLOT,
                                        i);
            u16 hp = fn_8000DFC4(arg0, i, slot, 0xa2, 0);
            if (slot < 6 && hp) {
                u16 species = fn_8000DFC4(arg0, i, slot, 5, 0);
                arg3[i] = species;
                u16 status = BattleMon_Get(BattleSystem_GetBattleContext(fn_803AC828()), i, BATTLEMON_STATUS, NULL);
                arg4[i] = status;
                u32 volatileStatus =
                    BattleMon_Get(BattleSystem_GetBattleContext(fn_803AC828()), i, BATTLEMON_VOLATILE_STATUS, NULL);
                arg5[i] = volatileStatus;
                arg6[i] = hp;
                u16 maxHp = fn_8000DFC4(arg0, i, slot, 0xa3, 0);
                arg7[i] = (f32)hp / (f32)maxHp;
            } else {
                arg3[i] = 0;
                arg4[i] = 0;
                arg5[i] = 0;
                arg6[i] = 0;
                arg7[i] = 0.0f;
            }
        }
    }
}

// TODO Ends a step of the object.
void fn_80016580(Unk8063E970 *bp) {
    bp->_9daf = 0xff;
    bp->_9db0 = 0;
    bp->_9db1 = 0;
    bp->_9db2 = 0;
    bp->_281c = 0;
    if (bp->_004c >= 2 && bp->_281f[0] == 0 && bp->_281f[1] == 0) {
        bp->_281e++;
    } else {
        bp->_281e = 0;
    }
    bp->_281f[1] = 0;
    bp->_281f[0] = 0;
    bp->_2821[1] = 0;
    bp->_2821[0] = 0;
    fn_8000EDB0(bp);
    fn_80016640(bp, 0, 1, bp->_9de0);
    fn_800195A8(bp);
}

// TODO Name: reads the battle log from offset arg1 into the 0x28E0 records and prints each step; when arg2 is 1, sets
// the 0x9BB8 pointers to the entries read; arg3 is the 0x9DDC count the request was made with; returns 1 when done. Its
// "Battle Log is Empty in LogSysGetLogInfo" message may give the original name.
int fn_80016640(Unk8063E970 *arg0, u32 arg1, u8 arg2, u32 arg3) {
    char *str = lbl_80405FC0;
    Unk80170EE8 reader;
    Unk8000D780 lock(&arg0->_9de4);
    if (arg3 != arg0->_9ddc) {
        fn_8000C52C(str + 0x1531);
        return 0;
    }
    u8 *log = arg0->_0068;
    u32 size = arg0->_0064;
    if (size == 0) {
        fn_8000C52C(str + 0x157d);
        return 0;
    }
    memset(&reader, 0, sizeof(reader));
    reader._00 = log;
    reader._0C = arg1;
    reader._08 = size;
    reader._1F = arg0->_005d;
    if (size <= arg1) {
        fn_8000C52C(str + 0x15b3);
        return 0;
    }
    reader._1B = 1;
    if (arg1 != 0) {
        reader._14 |= 1;
    }
    if ((reader._14 & 1) != (arg0->_0060 & 1)) {
        fn_8000C52C(str + 0x15e0);
        return 0;
    }
    for (;;) {
        if (arg0->_28dc >= 6) {
            fn_8000C52C(str + 0x160b, reader._00[reader._0C]);
            fn_8000C52C(str + 0x1640, arg1, reader._0C);
            fn_8000C52C(str + 0x165d, reader._08);
            fn_8000C52C(str + 0x1674, reader._00[reader._0C]);
            break;
        }
        Unk80035CB0 *info = &arg0->_28e0[arg0->_28dc];
        fn_80036EBC(info);
        bool script = false;
        u8 *command = reader._00 + reader._0C;
        fn_80170EE8(&reader, info);
        arg0->_28dc++;
        if (reader._10 & 1) {
            fn_8000C52C(str + 0x168b, fn_80035E38(info), fn_80035E48(info));
        }
        if (reader._10 & 4) {
            fn_8000C52C(str + 0x16b5);
        }
        if (reader._10 & 0x80) {
            fn_8000C52C(str + 0x16e0);
        }
        if (reader._10 & 2) {
            script = true;
            fn_8000C52C(str + 0x16fc, fn_80035ED8(info), fn_80035EA8(info), fn_80035EF0(info), fn_80035F68(info));
            if (fn_80035ED8(info) > 3 || fn_80035EA8(info) == 0x1000 || fn_80035EA8(info) == 0x1001) {
                switch (fn_80035EA8(info)) {
                    case 0x1000:
                        fn_8000C52C(str + 0x173f);
                        fn_80019380(&arg0->_9d3c[0], arg0->_28dc - 1, info);
                        break;
                    case 0x1001:
                        fn_8000C52C(str + 0x1761);
                        fn_80019380(&arg0->_9d3c[1], arg0->_28dc - 1, info);
                        if (arg0->_9d3c[1]._06 != 0) {
                            for (int i = 0; i < arg0->_003e; i++) {
                                if (arg0->_9d3c[1]._07 & (1 << i)) {
                                    arg0->_281f[i & 1]++;
                                }
                            }
                            if (arg0->_281f[0] > 2) {
                                fn_8000C52C(str + 0x1781);
                                arg0->_281f[0] = 2;
                            }
                            if (arg0->_281f[1] > 2) {
                                fn_8000C52C(str + 0x17ae);
                                arg0->_281f[1] = 2;
                            }
                        }
                        break;
                    default: fn_8000C52C(str + 0x17da, fn_80035ED8(info), fn_80035EA8(info)); break;
                }
            } else {
                bool skip = false;
                if (info->_970->_06 == 0) {
                    switch (fn_80035EA8(info)) {
                        case 0x76:
                        case 0x77:
                        case 0xd6:
                        case 0x10b:
                        case 0x112:
                        case 0x17e:
                        case 0x17f: skip = true; break;
                        default:
                            if (command[0] == 0x18) {
                                fn_8000C52C(str + 0x1809, fn_80035ED8(info), fn_80035EA8(info));
                                skip = true;
                            }
                            break;
                    }
                }
                if (skip == true) {
                    fn_80036EBC(info);
                    arg0->_28dc--;
                } else {
                    Unk8000CC84 *entry = NULL;
                    if (arg0->_003d == 0) {
                        if (arg0->_9a54 < 2) {
                            entry = &arg0->_9a58[arg0->_9a54];
                            fn_80017E00(entry, arg0->_28dc - 1, info);
                            entry->_22 = reader._18;
                            arg0->_9a54++;
                        } else {
                            fn_8000C52C(str + 0x1859);
                            fn_8000C52C(str + 0x188c, command - reader._00);
                            fn_80036EBC(info);
                            arg0->_28dc--;
                            fn_8000C52C(str + 0x1674, command[0]);
                        }
                    } else {
                        if (arg0->_9a54 < 4) {
                            entry = &arg0->_9a58[arg0->_9a54];
                            fn_80017E00(entry, arg0->_28dc - 1, info);
                            entry->_22 = reader._18;
                            arg0->_9a54++;
                        } else {
                            fn_8000C52C(str + 0x18a3);
                            fn_8000C52C(str + 0x188c, command - reader._00);
                            fn_8000C52C(str + 0x1674, command[0]);
                            fn_80036EBC(info);
                            arg0->_28dc--;
                        }
                    }
                    if (entry) {
                        arg0->_2814[entry->_1d] = entry->_20;
                        if (entry->_09 != 0 || entry->_18 != 0) {
                            u8 count = arg0->_003e;
                            for (u8 i = 0; i < count; i++) {
                                int mask = 1 << i;
                                int side = i & 1;
                                if (!!(entry->_0d & mask) == 1) {
                                    arg0->_2821[side]++;
                                }
                                if (!!(entry->_18 & mask) == 1) {
                                    arg0->_281f[side]++;
                                }
                            }
                        }
                        if (arg0->_281f[0] > 2) {
                            fn_8000C52C(str + 0x1781);
                            arg0->_281f[0] = 2;
                        }
                        if (arg0->_281f[1] > 2) {
                            fn_8000C52C(str + 0x17ae);
                            arg0->_281f[1] = 2;
                        }
                    }
                }
            }
        }
        if (reader._10 & 4) {
            fn_8000C52C(str + 0x18d6);
        }
        if (reader._10 & 0x40) {
            fn_8000C52C(str + 0x1900);
            if (reader._1F == 1) {
                break;
            }
        }
        if (reader._10 & 0x10) {
            fn_8000C52C(str + 0x1918);
            break;
        }
        if (reader._10 & 0x20) {
            fn_8000C52C(str + 0x1931);
            break;
        }
        if (reader._08 == reader._0C) {
            break;
        }
        if (reader._00[reader._0C] == 0x18) {
            arg0->_28d0 = 1;
            if (fn_800242D0(arg0, 4, reader._0C) <= 0) {
                break;
            }
            arg0->_28cf = 0xff;
        } else if (reader._00[reader._0C] == 2) {
            break;
        }
        if (!script && command[0] == 3 && command[4] == 4) {
            fn_80036EBC(info);
            arg0->_28dc--;
        }
    }
    if (arg2 == 1) {
        memset(arg0->_9bb8, 0, sizeof(arg0->_9bb8));
        for (u8 i = 0; i < arg0->_9a54; i++) {
            if (arg0->_9a58[i]._1d <= 3) {
                arg0->_9bb8[arg0->_9a58[i]._1d] = &arg0->_9a58[i];
            }
        }
        if (arg0->_9a54 > 0) {
            Unk8000CC84 *last = &arg0->_9a58[arg0->_9a54 - 1];
            if (last->_24 != 0 && last->_09 != 0 && (last->_28 & 1) == 1) {
                arg0->_281c = last->_20;
            }
        }
    }
    return 1;
}

// TODO Name: queues the commentary messages of the move of entry arg1 through fn_800210FC. Its
// "SetupBattleSoundMsgActHinshi() is called, but hinshi is zero." message may give the original name.
u32 fn_80016EE0(Unk8063E970 *arg0, u8 arg1) {
    u16 _26;
    u16 move;
    u8 slot;
    char *str = lbl_80405FC0;
    Unk8000CC84 *entry = &arg0->_9a58[arg1];
    if (entry->_12 == 0 && entry->_18 == 0) {
        fn_8000C52C(str + 0x194C);
        return 0;
    }
    slot = entry->_1d;
    move = entry->_20;
    _26 = entry->_26;
    int _14 = entry->_14;
    int _13 = entry->_13;
    int _15 = entry->_15;
    fn_8000FECC(100);
    if (_15 >= 1) {
        if (fn_8001D204(arg0, arg1) != 1 && arg1 == 0 && entry->_24 != 0 && arg0->_004c >= 2 &&
            fn_80256E24(&arg0->_1070) == 0) {
            if (arg0->_9db6 == 1) {
                fn_8000C52C(str + 0x1999);
            } else if (!(arg0->_2670 & 0x10000) && fn_8000FECC(100) < 10 &&
                       fn_800210FC(arg0, 0x100, arg1, slot, move, entry->_32[slot], 0xFF, 1) == 1) {
                arg0->_266c |= 0x10000;
                fn_800210CC(arg0, 0);
            }
        }
        int messageId = lbl_8063E9A0->fn_80394CB4(move, lbl_8063E980) > 0 ? 0x72 : 0;
        if (messageId == 0) {
            if (arg0->_004c == 1) {
                if (arg1 == 0) {
                    fn_800210FC(arg0, fn_80017B08(arg0, 0x77, 0x79), arg1, slot, move, move, 0xFF, 1);
                    messageId = 0x73;
                } else if (move == 0x78 || move == 0x99) {
                    messageId = fn_80017B08(arg0, 0x77, 0x79);
                } else {
                    messageId = fn_80017BB4(arg0, 0x75, 0x77, 0x79, 0x7A);
                }
            } else {
                messageId = fn_80017BB4(arg0, 0x7B, 0x77, 0x79, 0x7A);
            }
        }
        fn_800210FC(arg0, messageId, arg1, slot, move, move, 0xFF, 1);
        if (move == 0x171 && entry->_17 == 0) {
            return 1;
        }
        int lastId = 0;
        if (move == 0x78 || move == 0x99) {
            if (!!(entry->_18 & (1 << slot)) == 1) {
                lastId = 0x88;
            }
        } else if (_14 == 1) {
            if (((slot + 2) & 3) == fn_80017CE8(entry)) {
                lastId = 0x8A;
            } else {
                lastId = 0x89;
            }
        } else if (_13 == 1 || !!(entry->_18 & (1 << slot)) == 1) {
            if (slot == fn_80017CE8(entry)) {
                lastId = 0x88;
            } else {
                if (((entry->_28 >> 24) & 1) == 1) {
                    fn_800210FC(arg0, 0x8E, arg1, slot, move, 0, 0xFF, 1);
                } else {
                    int id;
                    if (((entry->_28 >> 25) & 1) == 1) {
                        bool found6A = false;
                        bool found18 = false;
                        u8 i;
                        u8 count = arg0->_003e;
                        for (i = 0; i < count; i++) {
                            if ((u16)entry->_32[i] != 0) {
                                switch (fn_80019170(entry, i)) {
                                    case 0x6A:
                                        if (entry->_0d & (1 << i)) {
                                            found6A = true;
                                        }
                                        break;
                                    case 0:
                                    case 0x18: found18 = true; break;
                                }
                            }
                        }
                        bool none = false;
                        if (found6A == true && !found18) {
                            none = true;
                        }
                        id = 0x8B;
                        if (none) {
                            id = 0x8F;
                        }
                        fn_800210FC(arg0, id, arg1, slot, move, 0, 0xFF, 1);
                    } else {
                        id = 0x8B;
                        fn_800210FC(arg0, id, arg1, slot, move, 0, 0xFF, 1);
                    }
                    if (_15 >= 1) {
                        fn_800210FC(arg0, id == 0x8B ? 0x8C : 0x8D, arg1, slot, move, 0, 0xFF, 1);
                    }
                }
                return 1;
            }
        }
        if (_15 == 1) {
            int id = 0;
            Unk8002267C *hit = NULL;
            if (entry->_09 == 1) {
                hit = &entry->_04->_970->_2c[0];
            } else {
                for (int i = 0; i < entry->_09; i++) {
                    hit = &entry->_04->_970->_2c[i];
                    if (hit->_02 != 0 && hit->_04 == 0 && ((hit->_00 + slot) & 1)) {
                        break;
                    }
                }
            }
            bool first = true;
            for (int i = 0; i < arg1; i++) {
                Unk8000CC84 *previous = &arg0->_9a58[i];
                if (!!(previous->_0d & (1 << hit->_00)) == 1 && previous->_09 != 0 && previous->_24 != 0) {
                    Unk8002267C *previousHit = &previous->_04->_970->_2c[0];
                    if (previousHit->_00 == hit->_00 && previousHit->_02 > previousHit->_04) {
                        first = false;
                        break;
                    }
                }
            }
            if (first == true) {
                f32 ratio = (f32)hit->_02 / (f32)hit->_06;
                if (arg0->_004c == 1) {
                    id = fn_8000FECC(100) < 50 ? 0x7C : 0x7D;
                } else if (ratio < 0.2f) {
                    id = fn_8000FECC(100) < 70 ? 0x7E : 0;
                } else if (ratio >= 0.5f) {
                    id = fn_8000FECC(100) < 50 ? 0x7F : 0x80;
                } else {
                    id = 0;
                }
            } else if (_14 == 0 && _26 != 8) {
                if (arg0->_004c == 1) {
                    id = 0x81;
                } else {
                    switch (move) {
                        case 0x3:
                        case 0x4:
                        case 0x18:
                        case 0x1F:
                        case 0x2A:
                        case 0x83:
                        case 0x8C:
                        case 0x9A:
                        case 0x9B:
                        case 0xA7:
                        case 0xC6:
                        case 0xFB:
                        case 0x124:
                        case 0x14B:
                        case 0x14D:
                        case 0x15E:
                        case 0x1CA: id = 0x83; break;
                        default:    id = 0x82; break;
                    }
                }
            }
            if (id == 0) {
                id = fn_80017B08(arg0, 0x85, 0x83);
            }
            fn_800210FC(arg0, id, arg1, slot, move, 0, 0xFF, 1);
        } else {
            fn_800210FC(arg0, 0x87, arg1, slot, move, (slot + 1) & 1, 0xFF, 1);
        }
        if (lastId != 0) {
            fn_800210FC(arg0, lastId, arg1, slot, move, 0, 0xFF, 1);
        }
        return 1;
    }
    if (!!(entry->_18 & (1 << slot)) == 1) {
        switch (move) {
            case 0x78:
            case 0x99:
                if ((entry->_28 & 1) == 1) {
                    fn_800210FC(arg0, _14 == 0 ? 0x90 : 0x91, arg1, slot, move, slot & 1, 0xFF, 1);
                    return 1;
                }
                break;
            case 0x106:
                if ((entry->_28 & 1) == 1) {
                    fn_800210FC(arg0, 0x9A, arg1, slot, move, (u16)entry->_32[slot], 0xFF, 1);
                    return 1;
                }
                break;
            case 0x169:
                if ((entry->_28 & 1) == 1) {
                    fn_800210FC(arg0, 0x9B, arg1, slot, move, 0, 0xFF, 1);
                    return 1;
                }
                break;
            case 0x1CD:
                if ((entry->_28 & 1) == 1) {
                    fn_800210FC(arg0, 0x9C, arg1, slot, move, 0, 0xFF, 1);
                    return 1;
                }
                break;
        }
    }
    if (_14 == 1 && entry->_26 != 8) {
        fn_800210FC(arg0, arg0->_004c == 1 ? 0x93 : 0x94, arg1, slot, move, slot & 1, 0xFF, 1);
        return 1;
    }
    if (((entry->_18 & (1 << slot)) ? true : false) == true) {
        if (((entry->_28 >> 16) & 1) == 1) {
            fn_800210FC(arg0, 0x99, arg1, slot, move, 0, 0xFF, 1);
            return 1;
        }
        if (move == 0xAE) {
            fn_800210FC(arg0, 0x97, arg1, slot, move, 0, 0xFF, 1);
            return 1;
        }
        fn_800210FC(arg0, fn_8000FECC(100) < 50 ? 0x95 : 0x96, arg1, slot, move, 0, 0xFF, 1);
        return 1;
    }
    if (_14 == 1 && entry->_26 == 8) {
        fn_800210FC(arg0, 0x98, arg1, slot, move, 0, 0xFF, 1);
        return 1;
    }
    if (entry->_28 >> 31 == 1) {
        if (entry->_09 == 0 && entry->_12 == 0 && entry->_17 == 1) {
            fn_800210FC(arg0, fn_80017D10(arg0, 0x77, 0x78, 0x7A), arg1, slot, move, 0, 0xFF, 1);
            fn_800210FC(arg0, 0x84, arg1, slot, move, 0, 0xFF, 1);
            return 1;
        }
        fn_8000C52C(str + 0x19D0);
    } else if (entry->_09 == 1 && entry->_12 == 0 && entry->_17 == 1) {
        Unk8002267C *hit = &entry->_04->_970->_2c[0];
        if (hit && hit->_08 >= 1) {
            fn_800210FC(arg0, fn_80017D10(arg0, 0x77, 0x78, 0x7A), arg1, slot, move, 0, 0xFF, 1);
            fn_800210FC(arg0, 0x84, arg1, slot, move, 0, 0xFF, 1);
            return 1;
        }
    }
    return 1;
}

// TODO Picks a or b at random, preferring a flag that is not set yet, and sets it.
u32 fn_80017B08(Unk8063E970 *p, u32 a, u32 b) {
    u32 r = fn_8000FECC(100);
    if (r < 50 && !fn_8000BD6C(p, a)) {
        fn_8000C04C(p, a);
        return a;
    }
    if (!fn_8000BD6C(p, b)) {
        fn_8000C04C(p, b);
        return b;
    }
    if (r < 50) {
        b = a;
    }
    return b;
}

// TODO Picks a, b, c or d at random, preferring a flag that is not set yet, and sets it.
u32 fn_80017BB4(Unk8063E970 *p, u32 a, u32 b, u32 c, u32 d) {
    u32 r = fn_8000FECC(100);
    if (r < 25 && !fn_8000BD6C(p, a)) {
        fn_8000C04C(p, a);
        return a;
    }
    if (r < 50 && !fn_8000BD6C(p, b)) {
        fn_8000C04C(p, b);
        return b;
    }
    if (r < 75 && !fn_8000BD6C(p, c)) {
        fn_8000C04C(p, c);
        return c;
    }
    if (!fn_8000BD6C(p, d)) {
        fn_8000C04C(p, d);
        return d;
    }
    if (r < 25) {
        return a;
    }
    if (r < 50) {
        return b;
    }
    if (r < 75) {
        d = c;
    }
    return d;
}

// TODO Returns the last value added to _19, which holds _17 values, or 0xFF when _17 is 0 or more than 4.
u8 fn_80017CE8(Unk8000CC84 *p) {
    u8 v = p->_17;
    if (v >= 1 && v <= 4) {
        return p->_19[v - 1];
    }
    return 0xff;
}

// TODO Picks a, b or c at random, preferring a flag that is not set yet, and sets it.
u32 fn_80017D10(Unk8063E970 *p, u32 a, u32 b, u32 c) {
    u32 r = fn_8000FECC(100);
    if (r < 33 && !fn_8000BD6C(p, a)) {
        fn_8000C04C(p, a);
        return a;
    }
    if (r < 66 && !fn_8000BD6C(p, b)) {
        fn_8000C04C(p, b);
        return b;
    }
    if (!fn_8000BD6C(p, c)) {
        fn_8000C04C(p, c);
        return c;
    }
    if (r < 33) {
        return a;
    }
    if (r < 66) {
        c = b;
    }
    return c;
}

// TODO Name: fills the entry arg0 from the result arg2 of a move: the entries hit, the clients that fainted and the
// messages shown (as bits of _28), then updates the state kept in lbl_8063E970
void fn_80017E00(Unk8000CC84 *arg0, int arg1, Unk80035CB0 *arg2) {
    char *str = lbl_80405FC0;
    arg0->_00 = arg1;
    arg0->_04 = arg2;
    arg0->_1d = fn_80035ED8(arg2);
    arg0->_20 = fn_80035EA8(arg2);
    arg0->_24 = lbl_8063CE34.moveData.fn_80392BA0(arg0->_20);
    arg0->_26 = lbl_8063CE34.moveData.fn_80392CA4(arg0->_20);
    arg0->_09 = fn_800360D0(arg2);
    arg0->_0c = 0;
    arg0->_0a = 0;
    arg0->_0b = 0;
    arg0->_0d = 0;
    arg0->_12 = 0;
    arg0->_15 = 0;
    arg0->_13 = 0;
    arg0->_14 = 0;
    arg0->_16 = 0;
    memset(arg0->_0e, 0, sizeof(arg0->_0e));
    arg0->_17 = 0;
    arg0->_18 = 0;
    memset(arg0->_19, 0, sizeof(arg0->_19));
    Unk8002267C *hit;
    int mask;
    int i;
    u8 client;
    for (i = 0; i < arg0->_09; i++) {
        hit = &arg2->_970->_2c[i];
        client = hit->_00;
        mask = 1 << client;
        arg0->_0d |= mask;
        if ((arg0->_1d + client) & 1) {
            arg0->_0c++;
        } else if (arg0->_1d == client) {
            arg0->_0a++;
        } else {
            arg0->_0b++;
        }
        if (arg0->_24 != 0 && hit->_01 <= 0x11) {
            u16 hp = hit->_04;
            if (hit->_02 > hp && hit->_06 != 0) {
                if (hit->_08 >= 1 && hit->_08 <= 4 && hp > hit->_0C[hit->_08 - 1]) {
                    hp = hit->_0C[hit->_08 - 1];
                }
                arg0->_0e[client] = (hit->_02 - hp) * 100 / hit->_06;
                if (arg0->_0e[client] > 100) {
                    fn_8000C52C(str + 0x19F0, arg0->_0e[client]);
                }
            }
            if (hit->_02 != 0 && hit->_04 == 0) {
                arg0->_16 |= mask;
                if ((arg0->_1d + client) & 1) {
                    arg0->_15++;
                } else if (arg0->_1d == client) {
                    arg0->_13++;
                } else {
                    arg0->_14++;
                }
                arg0->_12++;
            }
        }
    }
    memcpy(arg0->_4c, lbl_8063E970->_289c, sizeof(arg0->_4c));
    memcpy(arg0->_3c, lbl_8063E970->_28a0, sizeof(arg0->_3c));
    Unk80035CB0Sub *sub = arg2->_970;
    arg0->_50 = lbl_8063E970->_28c0;
    arg0->_28 = 0;
    arg0->_2c = 0;
    if (sub) {
        switch (sub->_06) {
            case 0: arg0->_28 |= 0x1; break;
            case 2: arg0->_28 |= 0x2; break;
            case 3: arg0->_28 |= 0x4; break;
        }
        Unk8000EC58 *record;
        int i;
        Unk8000EC58 *previous = NULL;
        int count = fn_80035F68(arg0->_04);
        for (i = 0; i < count; i++) {
            record = &arg0->_04->_96c[i];
            switch (record->_04) {
                case 0x64:
                    if (arg0->_17 < 4) {
                        arg0->_19[arg0->_17] = record->_00;
                        arg0->_17++;
                    } else {
                        fn_8000C52C(str + 0x1A14);
                    }
                    arg0->_18 |= 1 << record->_00;
                    if (previous) {
                        for (int j = 0; j < 2; j++) {
                            switch (previous->_0c[j]) {
                                case 0:     break;
                                case 0x44B: arg0->_28 |= 0x2000000; break;
                                case 0x1E1:
                                    if (arg0->_20 == 0xFB) {
                                        arg0->_28 |= 0x80000000;
                                    }
                                    break;
                            }
                        }
                    }
                    break;
                case 0x88:
                    for (int j = 0; j < 2; j++) {
                        switch (record->_0c[j]) {
                            case 0:     break;
                            case 0x187: arg0->_28 |= 0x1000000; break;
                        }
                    }
                    break;
                case 0x89: break;
                case 0x8A:
                    if (i == 0 && arg0->_1d == record->_00 && sub->_26 == 0) {
                        arg0->_28 |= 0x100000;
                    }
                    break;
                case 0x8B:
                    if (i == 0 && arg0->_1d == record->_00 && sub->_26 == 0) {
                        arg0->_28 |= 0x200000;
                    }
                    break;
            }
            if (record->_04 == 0 && i == 0 && arg0->_1d == record->_00) {
                for (int j = 0; j < 2; j++) {
                    switch (record->_0c[j]) {
                        case 0:    break;
                        case 0x99:
                        case 0x9A:
                        case 0x9B: arg0->_28 |= 0x400000; break;
                    }
                }
            }
            previous = record;
        }
        if (sub->_06 == 2) {
            u8 hitCount = arg0->_09;
            for (int i = 0; i < hitCount; i++) {
                switch (arg2->_970->_2c[i]._20) {
                    case 0x1B:
                    case 0x25F:
                    case 0x27E: arg0->_28 |= 0x8; break;
                }
            }
            int count = fn_80035F68(arg0->_04);
            Unk8000EC58 *record;
            for (int i = 0; i < count; i++) {
                record = &arg0->_04->_96c[i];
                for (int j = 0; j < 2; j++) {
                    switch (record->_0c[j]) {
                        case 0:     break;
                        case 0x10C: arg0->_28 |= 0x20000; break;
                    }
                }
            }
        } else if (sub->_06 == 3) {
            int count = fn_80035F68(arg0->_04);
            Unk8000EC58 *record;
            for (int i = 0; i < count; i++) {
                record = &arg0->_04->_96c[i];
                switch (record->_04) {
                    case 0x1: arg0->_28 |= 0x400; break;
                    case 0x4: arg0->_28 |= 0x200; break;
                    case 0x5: arg0->_28 |= 0x2000; break;
                }
                for (int j = 0; j < 2; j++) {
                    switch (record->_0c[j]) {
                        case 0:     break;
                        case 0xAC:  arg0->_28 |= 0x4000; break;
                        case 0x340: arg0->_28 |= 0x100; break;
                        case 0x168: arg0->_28 |= 0x800; break;
                        case 0xB5:  arg0->_28 |= 0x1000; break;
                        case 0x265:
                        case 0x268:
                        case 0x3E9: arg0->_28 |= 0x8000; break;
                        case 0x31D: arg0->_28 |= 0x10000; break;
                        case 0x26B: arg0->_50 = 0x2; break;
                        case 0x2BA: arg0->_50 = 0x20; break;
                        case 0x2B7: arg0->_50 = 0x8; break;
                        case 0x2BD: arg0->_50 = 0x80; break;
                    }
                }
            }
        } else if (sub->_06 == 0) {
            if (arg0->_08 == 1 && ((1 << arg0->_1d) & lbl_8063E970->_28cc) && lbl_8063E970->_281f[arg0->_1d & 1] == 0) {
                arg0->_28 |= 0x800000;
            }
            Unk8000EC58 *record;
            int i;
            u8 own66 = 0;
            u8 own6A = 0;
            u8 partner6A = 0;
            u8 other66 = 0;
            u8 count6A = 0;
            u16 kind = 0;
            u32 client = 0xFF;
            int count = fn_80035F68(arg0->_04);
            for (i = 0; i < count; i++) {
                record = &arg0->_04->_96c[i];
                switch (record->_04) {
                    case 0x66:
                    case 0x67:
                    case 0x68:
                    case 0x69:
                        if (record->_00 == arg0->_1d) {
                            arg0->_28 |= 0x10;
                            own66 = 1;
                        } else {
                            other66 = 1;
                            if (fn_80019090(arg0, record->_00) == 1) {
                                arg0->_28 |= 0x80;
                            }
                        }
                        break;
                    case 0x6A:
                    case 0x6B:
                    case 0x6C:
                    case 0x6D:
                        if (record->_00 == arg0->_1d) {
                            arg0->_28 |= 0x20;
                            own6A = 1;
                        } else {
                            arg0->_28 |= 0x40;
                            if (kind == 0) {
                                kind = record->_04;
                                count6A++;
                            } else if (kind == record->_04 && client != record->_00) {
                                client = record->_00;
                                count6A++;
                            }
                            if (fn_80019090(arg0, record->_00) == 1) {
                                partner6A = 1;
                            }
                        }
                        lbl_8063E970->_9dac |= 1;
                        break;
                    case 0xC:
                    case 0xD:  fn_8000C52C(str + 0x1A41); break;
                    case 0x95: arg0->_28 |= 0x20000000; break;
                    case 0x8E:
                        if (i == 1) {
                            arg0->_28 |= 0x4000000;
                        }
                        break;
                }
                for (int j = 0; j < 2; j++) {
                    switch (record->_0c[j]) {
                        case 0: break;
                        case 0x383:
                            if (record->_14 < record->_16 && record->_00 <= 3) {
                                arg0->_2c |= 1 << record->_00;
                                lbl_8063E970->_28ce |= (u8)(1 << record->_00);
                            } else {
                                fn_8000C52C(str + 0x1A66, record->_14, record->_16);
                            }
                            break;
                        case 0x4E3:
                            if (sub->_04 == 2) {
                                arg0->_28 |= 0x10000000;
                            }
                            break;
                        case 0x1F7: lbl_8063E970->_28cc |= 1 << ((arg0->_1d + 2) & 3); break;
                        case 0x2D0: arg0->_28 |= 0x8000000; break;
                        case 0x36B:
                        case 0x36E:
                        case 0x371:
                        case 0x374:
                        case 0x377:
                        case 0x37A:
                            if (i == 1 && record->_04 == 0xE && fn_800191D4(arg0, record->_0c[j]) == 1) {
                                arg0->_28 |= 0x80000;
                            }
                            break;
                        case 0x162:
                            if (arg0->_09 == 1 && arg0->_20 != 0xFB) {
                                Unk8002267C *hit = &arg2->_970->_2c[0];
                                int limit = hit->_08;
                                int k;
                                for (k = 0; k < limit; k++) {
                                    if (hit->_0C[k] != 0) {
                                        break;
                                    }
                                }
                                if (k == limit) {
                                    arg0->_2c |= (1 << hit->_00) << 4;
                                }
                            }
                            break;
                        case 0x4E6:
                            if (i == 0) {
                                arg0->_28 |= 0x40000000;
                            }
                            break;
                    }
                }
            }
            if (own6A == 1) {
                arg0->_28 &= ~0x10;
            }
            if (own66 == 1) {
                arg0->_28 &= ~0x20;
            }
            if (other66 == 1 && count6A != fn_80035F68(arg0->_04)) {
                arg0->_28 &= ~0x40;
            }
            if (partner6A == 1) {
                arg0->_28 &= ~0x80;
            }
            switch (arg0->_20) {
                case 0x69:
                case 0x87:
                case 0xD0:
                case 0xEA:
                case 0xEB:
                case 0xEC:
                case 0x12F:
                case 0x163:
                case 0x1C8:
                    if (arg0->_09 == 1) {
                        Unk80035CB0Sub *result = arg2->_970;
                        if (result->_2c[0]._02 < result->_2c[0]._04) {
                            if (arg0->_1d == result->_2c[0]._00 && !(result->_2c[0]._37 & 1)) {
                                arg0->_28 |= 0x40000;
                            } else {
                                fn_8000C52C(str + 0x1A9D, arg0->_1d, result->_2c[0]._00);
                            }
                            lbl_8063E970->_28ce |= (u8)(1 << result->_2c[0]._00);
                        }
                    }
                    break;
                case 0xF0:  arg0->_50 = 0x1; break;
                case 0xF1:  arg0->_50 = 0x10; break;
                case 0x102: arg0->_50 = 0x40; break;
                case 0xC9:  arg0->_50 = 0x4; break;
                case 0x1B0:
                    if (arg0->_50 == 0x8000) {
                        arg0->_50 = 0;
                    }
                    break;
                case 0x11D:
                    if (arg0->_09 == 1) {
                        u8 target = arg2->_970->_2c[0]._00;
                        if (target <= 3) {
                            u8 value = arg0->_4c[target];
                            arg0->_4c[target] = arg0->_4c[arg0->_1d];
                            arg0->_4c[arg0->_1d] = value;
                        }
                    }
                    break;
                case 0x90:
                case 0x110:
                    if (arg0->_09 == 1) {
                        u8 target = arg2->_970->_2c[0]._00;
                        if (target <= 3) {
                            arg0->_4c[arg0->_1d] = arg0->_4c[target];
                        }
                    }
                    break;
                case 0x17C: arg0->_3c[arg0->_1d] |= 0x200000; break;
                case 0x13:
                    if (arg0->_3c[arg0->_1d] & 0x40) {
                        arg0->_3c[arg0->_1d] &= ~0x40;
                    } else {
                        arg0->_3c[arg0->_1d] |= 0x40;
                    }
                    if (arg0->_28 & 0x10000000) {
                        arg0->_3c[arg0->_1d] &= ~0x40;
                    }
                    break;
                case 0x5B:
                    if (arg0->_3c[arg0->_1d] & 0x80) {
                        arg0->_3c[arg0->_1d] &= ~0x80;
                    } else {
                        arg0->_3c[arg0->_1d] |= 0x80;
                    }
                    if (arg0->_28 & 0x10000000) {
                        arg0->_3c[arg0->_1d] &= ~0x80;
                    }
                    break;
                case 0x122: break;
                case 0x123:
                    if (arg0->_3c[arg0->_1d] & 0x40000) {
                        arg0->_3c[arg0->_1d] &= ~0x40000;
                    } else {
                        arg0->_3c[arg0->_1d] |= 0x40000;
                    }
                    if (arg0->_28 & 0x10000000) {
                        arg0->_3c[arg0->_1d] &= ~0x40000;
                    }
                    break;
                case 0x154:
                    if (arg0->_3c[arg0->_1d] & 0x40) {
                        arg0->_3c[arg0->_1d] &= ~0x40;
                    } else {
                        arg0->_3c[arg0->_1d] |= 0x40;
                    }
                    if (arg0->_28 & 0x10000000) {
                        arg0->_3c[arg0->_1d] &= ~0x40;
                    }
                    break;
                case 0x72:
                case 0xF4:
                case 0x115:
                case 0x121:
                case 0x17B:
                case 0x181:
                case 0x187: lbl_8063E970->_9dac |= 1; break;
            }
        }
    }
    arg0->_30 = lbl_8063E970->_2898[arg0->_1d];
    memcpy(arg0->_32, lbl_8063E970->_2890, sizeof(arg0->_32));
    memcpy(lbl_8063E970->_289c, arg0->_4c, sizeof(arg0->_4c));
    memcpy(lbl_8063E970->_28a0, arg0->_3c, sizeof(arg0->_3c));
    lbl_8063E970->_28c0 = arg0->_50;
    arg0->_54 = 0;
    if ((arg0->_28 & 1) == 1) {
        switch (arg0->_20) {
            case 0x12:
            case 0x2E:
                if (arg0->_09 == 1) {
                    u8 target = arg2->_970->_2c[0]._00;
                    if (target <= 3) {
                        lbl_8063E970->_2890[target] = 0;
                        lbl_8063E970->_2898[target] = 0xFF;
                        lbl_8063E970->_289c[target] = 0;
                        lbl_8063E970->_28a0[target] = 0;
                        lbl_8063E970->_28b0[target] = 0;
                        lbl_8063E970->_28b4[target] = 0;
                        lbl_8063E970->_28b8[target] = 0;
                        lbl_8063E970->_28bc[target] = 0;
                    } else {
                        fn_8000C52C(str + 0x1AC8, arg0->_20);
                    }
                } else {
                    fn_8000C52C(str + 0x1AF7, arg0->_20);
                }
                break;
            case 0xE2:
            case 0x169:
            case 0x171:
            case 0x1CD:
                lbl_8063E970->_2890[arg0->_1d] = 0;
                lbl_8063E970->_2898[arg0->_1d] = 0xFF;
                lbl_8063E970->_289c[arg0->_1d] = 0;
                lbl_8063E970->_28a0[arg0->_1d] = 0;
                lbl_8063E970->_28b0[arg0->_1d] = 0;
                lbl_8063E970->_28b4[arg0->_1d] = 0;
                lbl_8063E970->_28b8[arg0->_1d] = 0;
                lbl_8063E970->_28bc[arg0->_1d] = 0;
                break;
        }
    }
}

// TODO Returns whether the 0x1D value of the entry differs from v with the same parity.
u32 fn_80019090(Unk8000CC84 *p, u32 v) {
    u8 a = p->_1d;
    int r = 0;
    if (((a + v) & 1) == 0) {
        if (a != v) {
            r = 1;
        }
    }
    return r;
}

// TODO Returns whether one of the values of the entry is 0, 0xD or 0x4C.
int fn_800190B4(Unk8000CC84 *p) {
    u8 i;
    u8 n = lbl_8063E970->_003e;
    for (i = 0; i < n; i++) {
        switch (fn_80019170(p, i)) {
            case 0xd:
            case 0x4c: return 1;
            case 0:    return 1;
        }
    }
    return 0;
}

// TODO Returns the number of set bits among the low four bits of 0x2C.
u32 fn_8001914C(Unk8000CC84 *p) {
    return (p->_2c & 1) + ((p->_2c >> 1) & 1) + ((p->_2c >> 2) & 1) + ((p->_2c >> 3) & 1);
}

// TODO Returns value idx of the entry, or 0 when it is unset or out of range.
u8 fn_80019170(Unk8000CC84 *p, u8 idx) {
    if (p->_3c[idx] & 0x200000) {
        return 0;
    }
    u8 v = p->_4c[idx];
    if (v < 1 || v > 0x7b) {
        fn_8000C52C(lbl_80407AE4);
        return 0;
    }
    return v;
}

// TODO Returns whether v matches the first value of the block of the entry.
u32 fn_800191D4(Unk8000CC84 *p, int v) {
    switch (p->_04->_96c->_0c[0]) {
        case 0x78: return v == 0x36b;
        case 0x3f:
        case 0x4f: return v == 0x36e;
        case 0x55: return v == 0x371;
        case 0x65: return v == 0x374;
        case 0x2f: return v == 0x377;
        case 0x9c: return v == 0x37a;
    }
    return 0;
}

Unk80019380::Unk80019380() {
    _00 = 0;
    _04 = 0;
    _05 = 0;
    _06 = 0;
    _07 = 0;
    memset(_08, 0, 8);
    memset(_10, 0, 8);
    memset(_18, 0, 4);
}

// TODO Clears p.
void fn_80019310(Unk80019380 *p) {
    p->_00 = 0;
    p->_04 = 0;
    p->_05 = 0;
    p->_06 = 0;
    p->_07 = 0;
    memset(p->_08, 0, 8);
    memset(p->_10, 0, 8);
    memset(p->_18, 0, 4);
}

// TODO Fills out from the entries of block q and updates the 0x28C0 flags.
// TODO Does not match yet: the target keeps the loaded values in r4, r5 and r7 instead of r0, r4 and r8, and reads
// e->_00 before it increments out->_06.
void fn_80019380(Unk80019380 *out, int k, Unk80035CB0 *q) {
    u32 f = lbl_8063E970->_28c0;
    u8 i;
    out->_00 = q;
    out->_04 = k;
    out->_05 = fn_80035F68(q);
    out->_06 = 0;
    out->_07 = 0;
    memset(out->_08, 0, 8);
    for (i = 0; i < out->_05; i++) {
        Unk8000EC58 *e = &q->_96c[i];
        switch (e->_04) {
            case 0x64:
                out->_06++;
                out->_07 |= 1 << e->_00;
                break;
            case 2:
                if (e->_14 > e->_16 && e->_00 <= 3) {
                    out->_08[e->_00] |= 1;
                }
                break;
            case 3:
                if (e->_14 > e->_16 && e->_00 <= 3) {
                    out->_08[e->_00] |= 2;
                }
                break;
            case 0x68:
                if (e->_0c[0] == 0x26e && e->_00 <= 3) {
                    out->_08[e->_00] |= 4;
                }
                break;
            case 0x12: f = 0x8000; break;
            case 0x13: f = 2; break;
            case 0x14: f = 0x80; break;
            case 0x15: f = 8; break;
            case 0x16: f = 0x20; break;
            case 0x74:
            case 0x75:
            case 0x76:
            case 0x77:
            case 0x78: f = 0; break;
        }
    }
    memcpy(out->_10, lbl_8063E970->_2890, 8);
    memcpy(out->_18, lbl_8063E970->_2898, 4);
    lbl_8063E970->_28c0 = f;
}

// TODO Name: queues the commentary messages of a turn: one about the hits of the first entry of _9a58, then the ones of
// each entry, in a random order when it does not matter; returns 0 when _28dc is null or _9a54 is 0, else 1. The log
// strings call these entries "Turn Topic Action".
// TODO Does not match yet: hitCount and power (r30 and r29), first in the second draw (r30), the pointer to order,
// index and the base of _9a58 (r28, r29 and r30), and i, the offset and move in the last loop (r26, r21 and r22) are in
// other registers.
int fn_800195A8(Unk8063E970 *arg0) {
    u8 power;
    u16 range;
    char *str;
    Unk80035CB0Sub *sub;
    str = lbl_80405FC0;
    Unk8011C974 *info = fn_8011C974();
    u32 isRule3 = info->_0014 == 3;
    int number = info->_0018;
    if (arg0->_004c == 1 && (isRule3 == 0 || (isRule3 == 1 && number == 1))) {
        if (fn_800210FC(arg0, fn_80014E88(arg0, 0xDD, 0xDE, 0xDF), 0xFF, 0xFF, 0xFFFF, 0, 0xFF, 1) == 1) {
            fn_800210CC(arg0, 0);
        }
    }
    if (!arg0->_28dc) {
        return 0;
    }
    if (arg0->_9a54 == 0) {
        fn_8000C52C(str + 0x1B4E);
        return 0;
    }
    int queued = arg0->_1170;
    if (arg0->_004c == 1 && isRule3 == 0) {
        Unk8000CC84 *entry = &arg0->_9a58[0];
        if (!fn_8001A544(entry)) {
            Unk80035CB0 *result = entry->_04;
            sub = result->_970;
            u16 move = fn_80035EA8(result);
            range = entry->_26;
            power = entry->_24;
            u8 slot = fn_80035ED8(result);
            if (((entry->_28 >> 2) & 1) != 1 &&
                ((entry->_28 & 2) || (power != 0 && (range == 0 || range == 4 || range == 8))) &&
                ((entry->_0d & (1 << ((slot + 1) & 3))) || (entry->_0d & (1 << ((slot + 3) & 3))))) {
                int hitCount = fn_800360D0(result);
                if (((entry->_28 >> 1) & 1) == 1) {
                    if (((entry->_28 >> 3) & 1) == 1) {
                        s16 side = slot & 1;
                        if (fn_800210FC(arg0, side == 0 ? 0xE4 : 0xE5, 0, slot, move, side, 0xFF, 1) == 1) {
                            fn_800210CC(arg0, 1);
                        }
                    } else {
                        s16 side = slot & 1;
                        int id;
                        if (sub->_1C == 0xC) {
                            id = side == 0 ? 0xE7 : 0xE8;
                        } else {
                            id = 0x16D;
                        }
                        if (fn_800210FC(arg0, id, 0, slot, move, side, 0xFF, 1) == 1) {
                            fn_800210CC(arg0, 1);
                        }
                    }
                } else {
                    s16 side = slot & 1;
                    fn_800210FC(arg0, side == 0 ? 0xE1 : 0xE2, 0, slot, move, side, 0xFF, 1);
                    queued = arg0->_1170;
                    Unk8002267C *hit = &result->_970->_2c[0];
                    u16 hp = hit->_04;
                    if (hit->_08 >= 1 && hit->_08 <= 4 && hp > hit->_0C[hit->_08 - 1]) {
                        hp = hit->_0C[hit->_08 - 1];
                    }
                    f32 ratio = (f32)(hit->_02 - hp) / hit->_06;
                    if (ratio > 1.001f) {
                        fn_8000C52C(str + 0x1B76, ratio);
                    }
                    f32 secondRatio = 0.0f;
                    if (hitCount >= 2) {
                        Unk8002267C *second = &result->_970->_2c[1];
                        u16 maxHp = second->_06;
                        if (maxHp != 0) {
                            u16 secondHp = second->_04;
                            if (second->_08 >= 1 && second->_08 <= 4) {
                                secondHp = second->_0C[second->_08 - 1];
                            }
                            secondRatio = (f32)(second->_02 - secondHp) / maxHp;
                        }
                    }
                    if ((range == 0 || range == 4) && (hitCount == 1 || hitCount == 2) &&
                        ((ratio > 0.0001f && secondRatio < 0.0001f) || (ratio < 0.0001f && secondRatio > 0.0001f))) {
                        if (lbl_8063CE34.moveData.fn_80392C3C(move) == 5 || power >= 120) {
                            fn_800210FC(arg0, 0xE9, 0, slot, move, 0, 0xFF, 1);
                        } else {
                            int id;
                            ratio = ratio > secondRatio ? ratio : secondRatio;
                            if (ratio >= 0.8f) {
                                if (hit->_08 >= 1) {
                                    id = 0xEB;
                                    fn_8000C04C(arg0, 0xEB);
                                } else {
                                    id = fn_80017B08(arg0, 0xEA, 0xEB);
                                }
                                fn_800210FC(arg0, id, 0, slot, move, 0, 0xFF, 1);
                            } else if (hit->_09 == 1 || hit->_0A == 1) {
                                if (hit->_08 >= 1) {
                                    id = 0xED;
                                    fn_8000C04C(arg0, 0xED);
                                } else {
                                    id = fn_80017B08(arg0, 0xEC, 0xED);
                                }
                                fn_800210FC(arg0, id, 0, slot, move, 0, 0xFF, 1);
                            } else if ((hit->_09 == 2 && hit->_0A != 3) || (hit->_0A == 2 && hit->_09 != 3)) {
                                if (hit->_08 >= 1) {
                                    id = 0xEF;
                                    fn_8000C04C(arg0, 0xEF);
                                } else {
                                    id = fn_80017B08(arg0, 0xEE, 0xEF);
                                }
                                fn_800210FC(arg0, id, 0, slot, move, 0, 0xFF, 1);
                            } else if (ratio >= 0.4f) {
                                fn_800210FC(arg0, fn_80017B08(arg0, 0xF0, 0xF2), 0, slot, move, 0, 0xFF, 1);
                            } else if (ratio >= 0.2f) {
                                fn_800210FC(arg0, fn_80017B08(arg0, 0xF3, 0xF4), 0, slot, move, 0, 0xFF, 1);
                            } else {
                                fn_800210FC(arg0, fn_80017D10(arg0, 0xF3, 0xF5, 0xF6), 0, slot, move, 0, 0xFF, 1);
                            }
                        }
                    } else if (hitCount == 2 && range == 4) {
                        int count = (entry->_0e[0] ? 1 : 0) + (entry->_0e[1] ? 1 : 0) + (entry->_0e[2] ? 1 : 0) +
                                    (entry->_0e[3] ? 1 : 0);
                        if (count == 2) {
                            if (ratio >= 0.4f || secondRatio >= 0.4f) {
                                fn_800210FC(arg0, 0x118, 0, slot, move, 0, 0xFF, 1);
                            } else {
                                fn_800210FC(arg0, 0x119, 0, slot, move, 0, 0xFF, 1);
                            }
                        } else {
                            fn_8000C52C(str + 0x1B9F, count);
                        }
                    } else if (range == 8) {
                        int i;
                        u8 own = 0;
                        u8 other = 0;
                        for (i = 0; i < arg0->_003e; i++) {
                            if (entry->_0e[i] != 0) {
                                if ((slot + i) & 1) {
                                    other++;
                                }
                                if (!((slot + i) & 1)) {
                                    own++;
                                }
                            }
                        }
                        if (other >= 1 && own == 1) {
                            fn_800210FC(arg0, 0xFC, 0, slot, move, 0, 0xFF, 1);
                        } else if (other == 2 && own == 0) {
                            int i;
                            for (i = 0; i < 3; i++) {
                                Unk8002267C *current = &result->_970->_2c[i];
                                if (current->_00 <= 3 && !((slot + current->_00) & 1) && current->_02 != current->_04) {
                                    fn_8000C52C(str + 0x1BD9);
                                    break;
                                }
                            }
                            if (i == 3) {
                                fn_800210FC(arg0, 0xFD, 0, slot, move, 0, 0xFF, 1);
                            }
                        } else if (other == 0 && own == 1) {
                            int i;
                            for (i = 0; i < 3; i++) {
                                Unk8002267C *current = &result->_970->_2c[i];
                                if (current->_00 <= 3 && ((slot + current->_00) & 1) && current->_02 != current->_04) {
                                    fn_8000C52C(str + 0x1BF1);
                                    break;
                                }
                            }
                            if (i == 3) {
                                fn_800210FC(arg0, 0xFE, 0, slot, move, 0, 0xFF, 1);
                            }
                        } else {
                            fn_800210FC(arg0, 0xFF, 0, slot, move, 0, 0xFF, 1);
                        }
                    }
                }
            }
        }
    }
    u8 count;
    u8 random0 = 0;
    u8 random2 = 0;
    u8 order[4];
    if (queued != arg0->_1170) {
        count = arg0->_9a54 <= arg0->_003e ? arg0->_9a54 : arg0->_003e;
        if (count != 0) {
            count--;
        }
        switch (count) {
            case 0: fn_8000C52C(str + 0x1C09); return 1;
            case 1: order[0] = 1; break;
            case 2:
                if ((arg0->_9a58[1]._28 & 1) == 1 || (arg0->_9a58[2]._28 & 1) == 1 ||
                    fn_8001A544(&arg0->_9a58[1]) == 1 || fn_8001A544(&arg0->_9a58[2]) == 1) {
                    order[0] = 1;
                    order[1] = 2;
                } else {
                    random0 = 1;
                    u32 first = fn_8000FECC(2) + 1;
                    order[0] = first;
                    order[1] = (first & 1) + 1;
                }
                break;
            case 3:
                if ((arg0->_9a58[1]._28 & 1) == 1 || (arg0->_9a58[2]._28 & 1) == 1 ||
                    fn_8001A544(&arg0->_9a58[1]) == 1 || fn_8001A544(&arg0->_9a58[2]) == 1) {
                    order[0] = 1;
                    order[1] = 2;
                } else {
                    random0 = 1;
                    u32 first = fn_8000FECC(2) + 1;
                    order[0] = first;
                    order[1] = (first & 1) + 1;
                }
                order[2] = 3;
                break;
        }
    } else {
        u32 first = fn_8000FECC(2);
        count = arg0->_9a54 < arg0->_003e ? arg0->_9a54 : arg0->_003e;
        switch (count) {
            case 1: order[0] = 0; break;
            case 2:
                if (((arg0->_9a58[0]._28 >> 2) & 1) != 1 || ((arg0->_9a58[1]._28 >> 2) & 1) != 1 ||
                    fn_8001A544(&arg0->_9a58[0]) == 1 || fn_8001A544(&arg0->_9a58[1]) == 1) {
                    order[0] = 0;
                    order[1] = 1;
                } else {
                    random0 = 1;
                    order[0] = first;
                    order[1] = (first + 1) & 1;
                }
                break;
            case 3:
                if (((arg0->_9a58[0]._28 >> 2) & 1) != 1 || ((arg0->_9a58[1]._28 >> 2) & 1) != 1 ||
                    fn_8001A544(&arg0->_9a58[0]) == 1 || fn_8001A544(&arg0->_9a58[1]) == 1) {
                    order[0] = 0;
                    order[1] = 1;
                } else {
                    random0 = 1;
                    order[0] = first;
                    order[1] = (first + 1) & 1;
                }
                order[2] = 2;
                break;
            case 4:
                if (((arg0->_9a58[0]._28 >> 2) & 1) != 1 || ((arg0->_9a58[1]._28 >> 2) & 1) != 1 ||
                    fn_8001A544(&arg0->_9a58[0]) == 1 || fn_8001A544(&arg0->_9a58[1]) == 1) {
                    order[0] = 0;
                    order[1] = 1;
                } else {
                    random0 = 1;
                    order[0] = first;
                    order[1] = (first + 1) & 1;
                }
                if (((arg0->_9a58[2]._28 >> 2) & 1) != 1 || ((arg0->_9a58[3]._28 >> 2) & 1) != 1 ||
                    fn_8001A544(&arg0->_9a58[2]) == 1 || fn_8001A544(&arg0->_9a58[3]) == 1) {
                    order[2] = 2;
                    order[3] = 3;
                } else {
                    random2 = 1;
                    first = fn_8000FECC(2);
                    order[2] = first + 2;
                    order[3] = ((first + 1) & 1) + 2;
                }
                break;
        }
    }
    u8 last = 0;
    for (u8 i = 0; i < count; i++) {
        if (i < arg0->_9a54) {
            u8 index = order[i];
            if (index < arg0->_9a54) {
                if (last > index) {
                    fn_8000C52C(str + 0x1C2C);
                    break;
                }
                if (fn_8001A544(&arg0->_9a58[index]) == 1) {
                    if (fn_80016EE0(arg0, index) == 1) {
                        fn_8000C52C(str + 0x1C56, index);
                        last = index;
                    } else {
                        fn_8000C52C(str + 0x1C7D);
                    }
                } else if (fn_8001A56C(arg0, index) == 1) {
                    fn_8000C52C(str + 0x1CA9, index);
                    last = index;
                    int next = i + 1;
                    if (next < count && fn_8001A544(&arg0->_9a58[order[next]]) != 1) {
                        switch (i) {
                            case 0:
                                if (random0 == 1) {
                                    i++;
                                }
                                break;
                            case 2:
                                if (random2 == 1) {
                                    return 1;
                                }
                                break;
                            case 3: return 1;
                        }
                    }
                }
            }
        }
    }
    if (queued == arg0->_1170) {
        for (int i = arg0->_9a54 - 1; i >= 0; i--) {
            Unk8000CC84 *entry = &arg0->_9a58[i];
            if ((entry->_28 & 1) == 1 && entry->_0a == 0 && entry->_0b == 0 && entry->_0c >= 1) {
                u8 slot = entry->_1d;
                u16 move = entry->_20;
                if (entry->_24 != 0 && entry->_0e[0] + entry->_0e[1] + entry->_0e[2] + entry->_0e[3] > 0 &&
                    entry->_04 && fn_80035F68(entry->_04) == 0) {
                    fn_800210FC(arg0, 0x1BA, i, slot, move, 0, 0xFF, 1);
                    break;
                }
            }
        }
        if (queued == arg0->_1170) {
            fn_8000C52C(str + 0x1CC9, arg0->_0050);
        }
    }
    return 1;
}

// TODO Returns whether the 0x12 or 0x18 byte of the entry is set.
u32 fn_8001A544(Unk8000CC84 *p) {
    return p->_12 != 0 || p->_18 != 0;
}

// TODO Name: queues the commentary messages of the entry arg1 of _9a58, from what its move did; returns 1 when it
// queued one, and also in some cases where it queued none, for instance when fn_8001ECE4 gives no message.
// TODO Does not match yet: entry, result, queued and hit are in r21, r20, r19 and r18, one register lower than here,
// and some loop counters differ too. The stores at the entry are in another order. In the first loop that adds the
// values of _0e, r0 and r4 are swapped and the additions are in another order; in the second one clients, lost0 and the
// address of lbl_8063CE34 are in other registers. The target reads _2c again on each turn of the loop on its bits 4
// to 7.
u32 fn_8001A56C(Unk8063E970 *arg0, u8 arg1) {
    u16 lost0;
    u16 lost1;
    u8 hitCount;
    u8 power;
    u16 move;
    u8 slot;
    char *str;
    Unk80035CB0Sub *sub;
    Unk8000CC84 *entry;
    Unk80035CB0 *result;
    int queued;
    Unk8002267C *hit;
    s16 value;
    int id;
    str = lbl_80405FC0;
    entry = &arg0->_9a58[arg1];
    result = entry->_04;
    if (!result) {
        return 0;
    }
    Unk8002267C *hits[4] = {0};
    sub = result->_970;
    u32 range = entry->_26;
    hitCount = entry->_09;
    queued = arg0->_1170;
    slot = entry->_1d;
    move = entry->_20;
    power = entry->_24;
    for (int i = 0; i < hitCount; i++) {
        hits[i] = &result->_970->_2c[i];
        if (!hits[i] || hits[i]->_00 > 3) {
            return 0;
        }
    }
    if (result->_970->_2c[0]._37 & 1) {
        fn_8000C52C(str + 0x1CF0, arg1);
        return 0;
    }
    if ((entry->_28 & 1) == 1 && fn_8001D204(arg0, arg1) != 1) {
        if (sub->_04 == 1 && power != 0 && hitCount == 0) {
            if ((slot & 1) || arg1 < arg0->_9a54 - 1) {
                value = entry->_32[slot];
                if (value >= 1 && value <= 0x1ED) {
                    id = fn_8001EBF4(arg0, sub->_10);
                    if (id) {
                        if (fn_800210FC(arg0, id, arg1, slot, move, value, 0xFF, 1) == 1) {
                            fn_800210CC(arg0, 0);
                        }
                        return 1;
                    }
                }
            }
        } else if (arg1 == 0 && move >= 1 && move <= 0x1D3 && arg0->_004c >= 2 && fn_80256E24(&arg0->_1070) == 0) {
            if (power != 0) {
                if (hitCount == 0) {
                    if (move != 0xFB) {
                        fn_8000C52C(str + 0x1D17, move, sub->_04);
                    }
                } else if (arg0->_9db6 == 1) {
                    fn_8000C52C(str + 0x1D50);
                } else if (!(arg0->_2670 & 0x10000) && fn_8000FECC(100) < 30) {
                    switch (move) {
                        case 0x75:
                        case 0xF8:
                        case 0x161: break;
                        default:    {
                            value = entry->_32[slot];
                            if (fn_800210FC(arg0, 0x100, arg1, slot, move, value, 0xFF, 1) == 1) {
                                arg0->_266c |= 0x10000;
                                fn_800210CC(arg0, 0);
                            }
                            break;
                        }
                    }
                }
            } else {
                switch (move) {
                    case 0xCB:
                        if ((arg0->_003d == 0 && fn_8000FECC(100) < 80) || arg0->_003d == 1) {
                            value = entry->_32[slot];
                            if (fn_800210FC(arg0, 0x103, arg1, slot, move, value, 0xFF, 1) == 1) {
                                arg0->_266c |= 0x40000;
                                fn_800210CC(arg0, 0);
                            }
                        }
                        break;
                }
            }
        }
    }
    if (hitCount >= 1 && move == 0xF3) {
        if (fn_8011C974()->_001b == 1 && (slot & 1)) {
            fn_800210FC(arg0, 0x11F, arg1, slot, move, 0, 0xFF, 1);
            return 1;
        }
        fn_800210FC(arg0, 0x121, arg1, slot, move, 0, 0xFF, 1);
        return 1;
    }
    if (hitCount == 1) {
        hit = hits[0];
        if (power != 0) {
            if (hit->_02 > hit->_04 && hit->_06 != 0) {
                f32 maxHp = hit->_06;
                f32 before = (f32)hit->_02 / maxHp;
                f32 after = (f32)hit->_04 / maxHp;
                f32 lost = before - after;
                if (((slot + hit->_00) & 1) && hit->_06 != 0) {
                    if (hit->_08 == 0) {
                        if (arg0->_003d == 1 && ((entry->_28 >> 23) & 1) == 1 && hit->_09 != 3 && hit->_0A != 3) {
                            fn_800210FC(arg0, 0x11D, arg1, slot, move, 0, 0xFF, 1);
                            return 1;
                        }
                        if ((before >= 0.8f && after < 0.2f) || (before >= 0.5f && after < 0.05f)) {
                            if ((arg0->_266c & 0x20) && !(arg0->_266c & 0x400) &&
                                ((arg0->_003d == 0 && fn_8000FECC(100) < 70) ||
                                 (arg0->_003d == 1 && fn_8000FECC(100) < 30))) {
                                id = 0xEB;
                            } else if (arg0->_003d == 0) {
                                id = 0x104;
                                value = hit->_00 & 1;
                            } else {
                                id = 0x105;
                                value = entry->_32[hit->_00];
                            }
                            if (fn_800210FC(arg0, id, arg1, slot, move, value, 0xFF, 1) == 1) {
                                fn_8000C04C(arg0, id);
                                return 1;
                            }
                        }
                        if (lost > 0.5f) {
                            if ((arg0->_266c & 0x20) && !(arg0->_266c & 0x400) &&
                                ((arg0->_003d == 0 && fn_8000FECC(100) < 70) ||
                                 (arg0->_003d == 1 && fn_8000FECC(100) < 30))) {
                                id = 0xEB;
                                fn_8000C04C(arg0, 0xEB);
                            } else {
                                id = fn_80017B08(arg0, 0x106, 0x107);
                            }
                            if (fn_800210FC(arg0, id, arg1, slot, move, 0, 0xFF, 1) == 1) {
                                if (((entry->_2c & 0xF) ? true : false) == true && fn_8001D1E0(entry, slot) == 0 &&
                                    fn_8001914C(entry) == 1) {
                                    fn_800210FC(arg0, 0x14E, arg1, slot, move, entry->_32[hit->_00], 0xFF, 1);
                                }
                                return 1;
                            }
                        }
                    }
                    if (arg0->_003d == 1 && arg0->_285c[hit->_00 & 1] >= 2 && arg1 != 0) {
                        for (int i = arg1 - 1; i >= 0; i--) {
                            Unk8000CC84 *other = &arg0->_9a58[i];
                            if ((other->_1d + slot) & 1) {
                                if ((other->_28 & 1) == 1 && other->_24 != 0) {
                                    break;
                                }
                            } else if (other->_09 == 1 && other->_0c == 1 &&
                                       ((other->_0d & (1 << hit->_00)) ? true : false) == true && other->_24 != 0 &&
                                       other->_04->_970->_2c[0]._02 > other->_04->_970->_2c[0]._04) {
                                if (before > 0.2f && after < 0.2f && lost > 0.1f) {
                                    if (fn_800210FC(arg0, 0x110, arg1, slot, move, entry->_32[hit->_00], 0xFF, 1) ==
                                        1) {
                                        fn_8000C04C(arg0, 0x110);
                                        return 1;
                                    }
                                } else {
                                    if (fn_800210FC(arg0, 0x111, arg1, slot, move, 0, 0xFF, 1) == 1) {
                                        return 1;
                                    }
                                }
                            }
                        }
                    }
                    if (before > 0.2f && after < 0.2f && lost > 0.25f && hit->_09 != 3 && hit->_0A != 3) {
                        if (arg0->_003d == 0) {
                            if (fn_800210FC(arg0, 0x10A, arg1, slot, move, hit->_00 & 1, 0xFF, 1) == 1) {
                                return 1;
                            }
                        } else {
                            if (fn_800210FC(arg0, 0x10B, arg1, slot, move, entry->_32[hit->_00], 0xFF, 1) == 1) {
                                return 1;
                            }
                        }
                    }
                } else {
                    if (arg0->_003d == 1 && entry->_26 == 0 && slot != hit->_00) {
                        fn_800210FC(arg0, fn_8000FECC(100) < 50 ? 0x148 : 0x149, arg1, slot, move, 0, 0xFF, 1);
                        return 1;
                    }
                }
                if (arg0->_003d == 1 && entry->_24 != 0 && arg1 == 3) {
                    u8 clients = 0;
                    lost0 = 0;
                    lost1 = 0;
                    for (int i = 0; i <= arg1; i++) {
                        if (arg0->_9a58[i]._24 != 0 && (arg0->_9a58[i]._28 & 1) == 1) {
                            clients |= arg0->_9a58[i]._0d;
                            lost0 = lost0 + (arg0->_9a58[i]._0e[0] + arg0->_9a58[i]._0e[2]);
                            lost1 = lost1 + (arg0->_9a58[i]._0e[1] + arg0->_9a58[i]._0e[3]);
                        }
                    }
                    if ((clients & 1) + ((clients >> 1) & 1) + ((clients >> 2) & 1) + ((clients >> 3) & 1) >= 3 &&
                        hit->_06 != 0) {
                        if (lost0 >= 20 && lost1 >= 20) {
                            if ((hit->_02 - hit->_04) * 100 / hit->_06 >= 20) {
                                if (fn_800210FC(arg0,
                                                fn_8000FECC(100) < 50 ? 0x112 : 0x113,
                                                arg1,
                                                slot,
                                                move,
                                                0,
                                                0xFF,
                                                1) == 1) {
                                    return 1;
                                }
                            } else {
                                if (fn_800210FC(arg0, 0x113, arg1, slot, move, 0, 0xFF, 1) == 1) {
                                    return 1;
                                }
                            }
                        } else if (lost0 != 0 && lost0 < 20 && lost1 != 0 && lost1 < 20) {
                            if (fn_800210FC(arg0, 0x114, arg1, slot, move, 0, 0xFF, 1) == 1) {
                                return 1;
                            }
                        }
                    }
                }
                if (lbl_8063CE34.moveData.fn_80392C3C(move) == 5 || power >= 120) {
                    if ((hit->_09 == 3 && hit->_0A != 2) || (hit->_0A == 3 && hit->_09 != 2)) {
                        s16 moveValue = lbl_8063E9A0->fn_80394CB4(move, lbl_8063E980);
                        int messageId = moveValue > 0 ? 0x72 : 0;
                        id = messageId ? 0x127 : 0x128;
                        if (fn_800210FC(arg0, id, arg1, slot, move, move, 0xFF, 1) == 1) {
                            fn_8000C04C(arg0, id);
                            return 1;
                        }
                    }
                    if (fn_800190B4(entry) == 0) {
                        u8 type = lbl_8063CE34.moveData.fn_80392BD4(move);
                        if (type == 0xA && (entry->_50 & 3)) {
                            s16 moveValue = lbl_8063E9A0->fn_80394CB4(move, lbl_8063E980);
                            int messageId = moveValue > 0 ? 0x72 : 0;
                            if (fn_800210FC(arg0, messageId ? 0x129 : 0x12A, arg1, slot, move, move, 0xFF, 1) == 1) {
                                return 1;
                            }
                        }
                        if (type == 0xB && (entry->_50 & 0x30)) {
                            s16 moveValue = lbl_8063E9A0->fn_80394CB4(move, lbl_8063E980);
                            int messageId = moveValue > 0 ? 0x72 : 0;
                            if (fn_800210FC(arg0, messageId ? 0x12B : 0x12C, arg1, slot, move, move, 0xFF, 1) == 1) {
                                return 1;
                            }
                        }
                    }
                }
                if (arg0->_004c >= 2) {
                    Unk8000CC84 *last = arg0->_9d2c[slot];
                    if (last && ((last->_28 >> 1) & 1) == 1 && last->_22 == move && last->_1d == entry->_1d &&
                        last->_30 == entry->_30 && last->_30 <= 5) {
                        if (fn_800210FC(arg0, 0x12F, arg1, slot, move, 0, 0xFF, 1) == 1) {
                            return 1;
                        }
                    }
                }
                if (move == 0xA5) {
                    fn_800210FC(arg0, 0x130, arg1, slot, move, 0, 0xFF, 1);
                    return queued != arg0->_1170;
                }
                if (hit->_08 >= 1 && move != 0xFB) {
                    fn_800210FC(arg0, 0x117, arg1, slot, move, 0, 0xFF, 1);
                    return queued != arg0->_1170;
                }
                if (arg0->_003d == 0 && arg1 == 1) {
                    u8 found = 0;
                    u8 clients = 0;
                    lost0 = 0;
                    lost1 = 0;
                    for (int i = 0; i <= arg1; i++) {
                        if (arg0->_9a58[i]._24 != 0 && (arg0->_9a58[i]._28 & 1) == 1) {
                            clients |= arg0->_9a58[i]._0d;
                            lost0 = lost0 + arg0->_9a58[i]._0e[0];
                            lost1 = lost1 + arg0->_9a58[i]._0e[1];
                            if (arg0->_9a58[i]._26 == 8 || lbl_8063CE34.moveData.fn_80392C3C(move) == 5) {
                                found = 1;
                            }
                        }
                    }
                    if (clients == 3) {
                        if (lost0 >= 20 && lost1 >= 20) {
                            fn_800210FC(arg0, 0x115, arg1, slot, move, 0, 0xFF, 1);
                            return queued != arg0->_1170;
                        }
                        if (lost0 != 0 && lost0 < 20 && lost1 != 0 && lost1 < 20 && found == 0) {
                            fn_800210FC(arg0, 0x116, arg1, slot, move, 0, 0xFF, 1);
                            return queued != arg0->_1170;
                        }
                    }
                }
                if (arg0->_004c >= 2) {
                    switch (entry->_20) {
                        case 0x25:
                        case 0x50:
                        case 0xC8:
                        case 0xCD:
                        case 0xFD:
                        case 0x12D:
                            if (arg0->_28b0[slot] != 0 || arg0->_28b4[slot] != 0 || arg0->_28b8[slot] != 0) {
                                Unk8000CC84 *last = arg0->_9d2c[slot];
                                if (last && last->_09 != 0 && last->_20 == entry->_20 && last->_1d == entry->_1d &&
                                    last->_30 == entry->_30 && last->_30 <= 5) {
                                    if (arg0->_003d == 0) {
                                        fn_800210FC(arg0, 0x12D, arg1, slot, move, slot & 1, 0xFF, 1);
                                        return queued != arg0->_1170;
                                    }
                                    fn_800210FC(arg0, 0x12E, arg1, slot, move, 0, 0xFF, 1);
                                    return queued != arg0->_1170;
                                }
                            }
                            break;
                    }
                }
                u8 done = 0;
                if (hit->_09 == 1 || hit->_0A == 1) {
                    id = lost >= 0.3f ? fn_80017BB4(arg0, 0x122, 0x123, 0x124, 0xEC) : fn_80017B08(arg0, 0xEC, 0xED);
                    if (fn_800210FC(arg0, id, arg1, slot, move, 0, 0xFF, 1) == 1) {
                        done = 1;
                    }
                } else if ((hit->_09 == 2 && hit->_0A != 3) || (hit->_0A == 2 && hit->_09 != 3)) {
                    id = lost >= 0.3f ? fn_80017D10(arg0, 0x125, 0x126, 0xEE) : fn_80017B08(arg0, 0xEE, 0xEF);
                    if (fn_800210FC(arg0, id, arg1, slot, move, 0, 0xFF, 1) == 1) {
                        done = 1;
                    }
                } else if (lost >= 0.3f) {
                    if (fn_800210FC(arg0, fn_80017BB4(arg0, 0xF1, 0xF2, 0xF0, 0x131), arg1, slot, move, 0, 0xFF, 1) ==
                        1) {
                        done = 1;
                    }
                } else if (lost > 0.01f) {
                    if (fn_8000FECC(100) < 60 &&
                        ((hit->_09 == 3 && hit->_0A != 2) || (hit->_0A == 3 && hit->_09 != 2))) {
                        if (arg0->_266c & 0x1000) {
                            id = 0;
                            fn_8000C52C(str + 0x1D90, arg1);
                        } else {
                            id = fn_80017B08(arg0, 0xF8, 0xF9);
                        }
                        if (id != 0) {
                            if (arg0->_9db7 == 1) {
                                id = 0;
                                fn_8000C52C(str + 0x1DC6);
                            } else {
                                arg0->_9db7 = 2;
                            }
                        }
                        if (fn_800210FC(arg0, id, arg1, slot, move, 0, 0xFF, 1) == 1) {
                            done = 1;
                        }
                    } else if (lost >= 0.15f) {
                        id = fn_8000FECC(100) < 40 ? fn_80017B08(arg0, 0xF3, 0x1BA) :
                                                     fn_80017D10(arg0, 0x173, 0x1B7, 0x1B8);
                        if (fn_800210FC(arg0, id, arg1, slot, move, 0, 0xFF, 1) == 1) {
                            done = 1;
                        }
                    } else if (lost > 0.01f) {
                        id = fn_8000FECC(100) < 50 ? fn_80017D10(arg0, 0xF5, 0xF6, 0x1B7) :
                                                     fn_80017D10(arg0, 0x173, 0xF3, 0x1B9);
                        if (fn_800210FC(arg0, id, arg1, slot, move, 0, 0xFF, 1) == 1) {
                            done = 1;
                        }
                    }
                }
                if (fn_80035F68(result) > 0) {
                    if (((entry->_2c & 0xF) ? true : false) == true && fn_8001D1E0(entry, slot) == 0 &&
                        fn_8001914C(entry) == 1) {
                        fn_800210FC(arg0, 0x14E, arg1, slot, move, entry->_32[hit->_00], 0xFF, 1);
                        return 1;
                    }
                    if (before >= 0.3f && after < 0.02f && !(arg0->_266c & 0x800)) {
                        if (arg0->_003d == 0) {
                            if (fn_800210FC(arg0, 0x108, arg1, slot, move, hit->_00 & 1, 0xFF, 1) == 1) {
                                fn_8000C04C(arg0, 0x108);
                            }
                            return 1;
                        }
                        if (fn_800210FC(arg0, 0x109, arg1, slot, move, entry->_32[hit->_00], 0xFF, 1) == 1) {
                            fn_8000C04C(arg0, 0x109);
                        }
                        return 1;
                    }
                    if (((entry->_28 >> 19) & 1) == 1 && fn_80035F68(result) == 2 && result->_96c[1]._04 == 0xA &&
                        result->_96c[1]._00 <= 3) {
                        fn_800210FC(arg0, 0xC8, arg1, slot, move, entry->_32[result->_96c[1]._00], 0xFF, 1);
                        return 1;
                    }
                    if (fn_80035F68(result) == 1 && fn_8001F3B0(arg0, arg1, result->_96c) == 1) {
                        return 1;
                    }
                    if ((((entry->_28 >> 6) & 1) == 1 || ((entry->_28 >> 5) & 1) == 1) &&
                        (fn_80035F68(result) == 1 ||
                         (arg0->_003d == 1 && fn_80035F68(result) == 2 && ((entry->_28 >> 6) & 1) == 1))) {
                        Unk8000EC58 *record = result->_96c;
                        id = fn_8001F024(arg0, record->_04, move, fn_80035F68(result));
                        if (id && fn_800210FC(arg0, id, arg1, slot, move, 0, 0xFF, 1) == 1) {
                            return 1;
                        }
                    }
                }
                if (done == 1) {
                    return 1;
                }
            }
        } else if (power == 0 && ((entry->_28 >> 18) & 1) == 1) {
            if (fn_800210FC(arg0, 0x14D, arg1, slot, move, entry->_32[slot], 0xFF, 1) == 1) {
                fn_800210CC(arg0, 0);
            }
            return 1;
        }
        if (((entry->_28 & 1) == 1 || ((entry->_28 >> 1) & 1) == 1) && slot == hit->_00) {
            switch (hit->_20) {
                case 0x23E:
                    if (fn_8011C974()->_001b == 1 && !(slot & 1)) {
                        fn_800210FC(arg0, 0x11E, arg1, slot, move, 0, 0xFF, 1);
                        return 1;
                    }
                    fn_800210FC(arg0, 0x120, arg1, slot, move, 0, 0xFF, 1);
                    return 1;
            }
        }
    }
    if (range == 4 && entry->_0c == 2) {
        if (entry->_09 == 2) {
            u8 both = 1;
            u8 large = 0;
            for (int i = 0; i < 2; i++) {
                Unk8002267C *current = hits[i];
                if (current->_02 == current->_04) {
                    both = 0;
                    break;
                }
                if (entry->_0e[current->_00] >= 25) {
                    large = 1;
                }
            }
            if (both == 1) {
                if (large == 1) {
                    fn_800210FC(arg0, 0x118, arg1, slot, move, 0, 0xFF, 1);
                    return 1;
                }
                fn_800210FC(arg0, 0x119, arg1, slot, move, 0, 0xFF, 1);
                return 1;
            }
            fn_8000C52C(str + 0x1DF7);
        } else {
            fn_8000C52C(str + 0x1E39, entry->_09);
        }
    }
    if (range == 8 && arg0->_003d == 1) {
        if (entry->_0b == 1 && entry->_0c >= 1) {
            int i;
            u8 own = 0;
            u8 other = 0;
            for (i = 0; i < arg0->_003e; i++) {
                if (entry->_0e[i] != 0) {
                    if ((slot + i) & 1) {
                        other++;
                    }
                    if (!((slot + i) & 1)) {
                        own++;
                    }
                }
            }
            if (own != 0 && other != 0) {
                fn_800210FC(arg0, 0x11A, arg1, slot, move, 0, 0xFF, 1);
                return 1;
            }
            if (own == 0 && other == entry->_0c) {
                int i;
                for (i = 0; i < 3; i++) {
                    Unk8002267C *current = &result->_970->_2c[i];
                    if (current->_00 <= 3 && !((slot + current->_00) & 1) && current->_02 != current->_04) {
                        fn_8000C52C(str + 0x1E71);
                        break;
                    }
                }
                if (i == 3 && fn_8000FECC(100) < 70) {
                    if (lbl_8063E9A0->fn_80394CB4(move, lbl_8063E980) > 0) {
                        fn_800210FC(arg0, fn_8000FECC(100) < 50 ? 0x11B : 0x11C, arg1, slot, move, move, 0xFF, 1);
                        return 1;
                    }
                    fn_800210FC(arg0, 0x11C, arg1, slot, move, 0, 0xFF, 1);
                    return 1;
                }
                fn_800210FC(arg0, fn_80017D10(arg0, 0x1B7, 0x1B8, 0x1BA), arg1, slot, move, 0, 0xFF, 1);
                return 1;
            }
        }
        if (entry->_0b == 0 && entry->_0c == 2 && entry->_0e[(slot + 1) & 1] != 0 &&
            entry->_0e[((slot + 1) & 1) + 2] != 0) {
            fn_800210FC(arg0, fn_80017B08(arg0, 0x1B7, 0x1B8), arg1, slot, move, 0, 0xFF, 1);
            return 1;
        }
    }
    if (((entry->_28 >> 2) & 1) == 1) {
        if (arg1 == 0 && fn_80256E24(&arg0->_1070) == 1) {
            fn_8000C52C(str + 0x1E8C);
        } else if (fn_8001D544(arg0, arg1, queued) == 1) {
            return queued != arg0->_1170;
        }
    } else if (((entry->_28 >> 1) & 1) == 1) {
        if (sub->_04 == 1 && hitCount == 0 && ((slot & 1) || arg1 < arg0->_9a54 - 1)) {
            id = fn_8001EBF4(arg0, sub->_10);
            fn_8000C52C(str + 0x1EB3, move);
            if (id) {
                if (fn_800210FC(arg0, id, arg1, slot, move, entry->_32[slot], 0xFF, 1) == 1) {
                    fn_800210CC(arg0, 0);
                }
                return 1;
            }
        }
        if (((entry->_28 >> 17) & 1) == 1) {
            fn_800210FC(arg0, 0x14C, arg1, slot, move, 0, 0xFF, 1);
            return 1;
        }
        if (arg1 == 0 && fn_80256E24(&arg0->_1070) == 1) {
            fn_8000C52C(str + 0x1ED8);
        } else {
            if (sub->_1C == 0x4D2) {
                return queued != arg0->_1170;
            }
            if (fn_8001DF6C(arg0, arg1, queued) == 1) {
                return queued != arg0->_1170;
            }
        }
    } else if ((entry->_28 & 1) == 1) {
        if (((entry->_28 >> 27) & 1) == 1) {
            fn_800210FC(arg0, 0x178, arg1, slot, move, 0, 0xFF, 1);
            return 1;
        }
        if (((entry->_2c & 0xF0) ? true : false) == true) {
            for (int i = 0; i < hitCount; i++) {
                Unk8002267C *current = hits[i];
                if (((((entry->_2c & 0xF0) >> 4) & (1 << current->_00)) ? true : false) == true) {
                    fn_800210FC(arg0, 0x172, arg1, slot, move, 0, 0xFF, 1);
                    return 1;
                }
            }
        }
        if (((entry->_28 >> 4) & 1) == 1) {
            if ((entry->_26 == 0x10 || entry->_26 == 0x200) && !(lbl_8063E970->_9dad & 1) &&
                !(lbl_8063E970->_9dac & 1)) {
                Unk8000CC84 *last = arg0->_9d2c[slot];
                if (last && ((last->_28 >> 4) & 1) == 1) {
                    if (arg0->_003d == 0) {
                        if (fn_800210FC(arg0, 0x14F, arg1, slot, move, slot & 1, 0xFF, 1) == 1) {
                            return 1;
                        }
                    } else {
                        if (fn_800210FC(arg0, 0x150, arg1, slot, move, entry->_32[slot], 0xFF, 1) == 1) {
                            fn_800210CC(arg0, 0);
                            return 1;
                        }
                    }
                }
            }
            if (fn_80035F68(result) == 1) {
                id = fn_8001ECE4(arg0, result->_96c[0]._04, move);
                if (id) {
                    fn_800210FC(arg0, id, arg1, slot, move, 0, 0xFF, 1);
                    return 1;
                }
                return 1;
            }
            if (fn_80035F68(result) == 2) {
                if (move == 0x10C) {
                    if (queued == arg0->_1170 && result->_96c[1]._04 == 0x67 && result->_96c[1]._00 == slot) {
                        if (fn_800210FC(arg0, 0x1AC, arg1, slot, move, entry->_32[slot], 0xFF, 1) == 1) {
                            return 1;
                        }
                    }
                } else {
                    id = fn_8001EF1C(arg0, result->_96c[0]._04, move);
                    if (id) {
                        fn_800210FC(arg0, id, arg1, slot, move, 0, 0xFF, 1);
                        return 1;
                    }
                    return 1;
                }
            }
        } else if (((entry->_28 >> 6) & 1) == 1 || ((entry->_28 >> 5) & 1) == 1) {
            if (fn_80035F68(result) == 1 ||
                (arg0->_003d == 1 && fn_80035F68(result) == 2 && ((entry->_28 >> 6) & 1) == 1) ||
                (move == 0x141 && fn_80035F68(result) == 2)) {
                Unk8000EC58 *record = result->_96c;
                id = fn_8001F024(arg0, record->_04, move, fn_80035F68(result));
                if (id) {
                    fn_800210FC(arg0, id, arg1, slot, move, 0, 0xFF, 1);
                    return 1;
                }
            }
            return 1;
        }
        switch (entry->_20) {
            case 0xFB:
                if (fn_80035F68(result) >= 2 && result->_96c[0]._0c[0] == 0x1E1 && result->_96c[1]._0c[0] == 0x1E1) {
                    if (fn_800210FC(arg0, 0x12E, arg1, slot, move, 0, 0xFF, 1) == 1) {
                        return queued != arg0->_1170;
                    }
                }
                break;
            case 0xA4:
                if (fn_800210FC(arg0, 0x171, arg1, slot, move, 0, 0xFF, 1) == 1) {
                    fn_800210CC(arg0, 0);
                }
                return queued != arg0->_1170;
            case 0x90:
                if (fn_80035F68(result) >= 1) {
                    switch (result->_96c[0]._0c[0]) {
                        case 0x159:
                            if (fn_800210FC(arg0, 0x174, arg1, slot, move, entry->_32[slot], 0xFF, 1) == 1) {
                                fn_800210CC(arg0, 0);
                            }
                            return 1;
                        default: fn_8000C52C(str + 0x1F00); break;
                    }
                }
                break;
            case 0x187:
                if (fn_80035F68(result) >= 1) {
                    switch (result->_96c[0]._0c[0]) {
                        case 0x400:
                            if (fn_800210FC(arg0, 0x175, arg1, slot, move, 0, 0xFF, 1) == 1) {
                                fn_800210CC(arg0, 0);
                            }
                            return 1;
                        default: fn_8000C52C(str + 0x1F26); break;
                    }
                }
                break;
            case 0x1D0:
                if (fn_80035F68(result) >= 1) {
                    Unk8000EC58 *record = result->_96c;
                    if (record->_0c[0] == 0x2F && record->_00 <= 3) {
                        int found = 0;
                        int count = fn_80035F68(result);
                        for (int i = 1; i < count; i++) {
                            if (result->_96c[i]._04 == 0xE) {
                                found = 1;
                                break;
                            }
                        }
                        if (!found) {
                            fn_800210FC(arg0, 0x176, arg1, slot, move, entry->_32[record->_00], 0xFF, 1);
                        }
                    }
                }
                return 1;
            case 0x1B1:
                if (fn_80035F68(result) >= 1) {
                    switch (result->_96c[0]._0c[0]) {
                        case 0x42E:
                            if (fn_800210FC(arg0, 0x179, arg1, slot, move, 0, 0xFF, 1) == 1) {
                                fn_800210CC(arg0, 0);
                            }
                            return 1;
                        case 0x431:
                            if (fn_800210FC(arg0, 0x17A, arg1, slot, move, 0, 0xFF, 1) == 1) {
                                fn_800210CC(arg0, 0);
                            }
                            return 1;
                        default: fn_8000C52C(str + 0x1F52); break;
                    }
                }
                break;
            case 0xBF:
            case 0x186:
            case 0x1BE:
                if (fn_8000FECC(100) < 50) {
                    id = fn_80017B08(arg0, 0x101, 0x102);
                    if (fn_800210FC(arg0, id, arg1, slot, move, entry->_32[slot], 0xFF, 1) == 1) {
                        fn_8000C04C(arg0, id);
                        fn_800210CC(arg0, 0);
                    }
                    return queued != arg0->_1170;
                }
                break;
            case 0x16F:
                if (((entry->_28 >> 7) & 1) == 1 && fn_80035F68(result) == 1 && fn_8000FECC(100) < 80) {
                    id = fn_8001ECE4(arg0, result->_96c[0]._04, move);
                    if (id) {
                        fn_800210FC(arg0, id, arg1, slot, move, 0, 0xFF, 1);
                        return 1;
                    }
                }
                break;
        }
        if (((entry->_2c & 0xF) ? true : false) == true && fn_8001914C(entry) == 1 && fn_8001D1E0(entry, slot) == 1) {
            fn_800210FC(arg0, 0x14E, arg1, slot, move, entry->_32[slot], 0xFF, 1);
            return 1;
        }
        if (((entry->_28 >> 19) & 1) == 1 && fn_80035F68(result) == 2 && result->_96c[1]._04 == 0xA &&
            result->_96c[1]._00 <= 3) {
            fn_800210FC(arg0, 0xC8, arg1, slot, move, entry->_32[result->_96c[1]._00], 0xFF, 1);
            return 1;
        }
        if (((entry->_28 >> 26) & 1) == 1 && fn_80035F68(result) >= 2) {
            Unk8000EC58 *record = result->_96c;
            if (record[1]._00 <= 3 &&
                (fn_80019170(entry, record[1]._00) == 0x3B || (u16)entry->_32[record[1]._00] == 0x1A5)) {
                value = entry->_32[record[1]._00];
                if (value >= 1 && value <= 0x1ED) {
                    fn_800210FC(arg0, 0xD6, arg1, slot, move, value, 0xFF, 1);
                    return 1;
                }
                fn_8000C52C(str + 0x1F7E, value);
            }
        }
        if (fn_80035F68(result) >= 1) {
            Unk8000EC58 *record = result->_96c;
            Unk8000EC58 *second = fn_80035F68(result) >= 2 ? &result->_96c[1] : NULL;
            switch (move) {
                case 0xF0:
                    if (record->_0c[0] == 0x31F || (second && second->_0c[0] == 0x31F)) {
                        if (fn_800210FC(arg0, 0xC3, arg1, slot, move, 0, 0xFF, 1) == 1) {
                            fn_800210CC(arg0, 0);
                            return 1;
                        }
                    }
                    break;
                case 0xC9:
                    if (record->_0c[0] == 0x324 || (second && second->_0c[0] == 0x324)) {
                        if (fn_800210FC(arg0, 0xDB, arg1, slot, move, 0, 0xFF, 1) == 1) {
                            fn_800210CC(arg0, 0);
                            return 1;
                        }
                    }
                    break;
                case 0xF1:
                    if (record->_0c[0] == 0x327 || (second && second->_0c[0] == 0x327)) {
                        if (fn_800210FC(arg0, 0xC5, arg1, slot, move, 0, 0xFF, 1) == 1) {
                            fn_800210CC(arg0, 0);
                            return 1;
                        }
                    }
                    break;
                case 0x102:
                    if (record->_0c[0] == 0x32A || (second && second->_0c[0] == 0x32A)) {
                        if (fn_800210FC(arg0, 0xD9, arg1, slot, move, 0, 0xFF, 1) == 1) {
                            fn_800210CC(arg0, 0);
                            return 1;
                        }
                    }
                    break;
                case 0x1B1:
                    switch (record->_0c[0]) {
                        case 0x42E: fn_800210FC(arg0, 0x179, arg1, slot, move, 0, 0xFF, 1); return 1;

                        case 0x431: fn_800210FC(arg0, 0x17A, arg1, slot, move, 0, 0xFF, 1); return 1;

                        default:    fn_8000C52C(str + 0x1FAB); break;
                    }
                    break;
            }
        }
    }
    if (queued == arg0->_1170) {
        if ((entry->_28 & 1) == 1) {
            switch (fn_80035F68(result)) {
                case 1:
                    if (fn_8001F3B0(arg0, arg1, result->_96c) == 1) {
                        return 1;
                    }
                    break;
                case 2:
                    if (fn_8001FA9C(arg0, arg1, &result->_96c[1]) == 1) {
                        return 1;
                    }
                    break;
            }
            switch (move) {
                case 0xB6:
                case 0xC5:
                    if (fn_800210FC(arg0, 0x188, arg1, slot, move, entry->_32[slot], 0xFF, 1) == 1) {
                        fn_800210CC(arg0, 0);
                    }
                    return 1;
            }
            if (power == 0 && move >= 1 && move <= 0x1D3 && arg0->_004c >= 2 && fn_80256E24(&arg0->_1070) == 0 &&
                ((arg1 == 0 && fn_8000FECC(100) < 50) || (arg1 != 0 && fn_8000FECC(100) < 20))) {
                if (entry->_0c >= 1) {
                    value = entry->_32[slot];
                    switch (move) {
                        case 0x119:
                        case 0x14F: id = fn_8000FECC(100) < 50 ? 0x101 : 0x102; break;
                        default:    id = 0x102; break;
                    }
                    if (fn_800210FC(arg0, id, arg1, slot, move, value, 0xFF, 1) == 1) {
                        fn_8000C04C(arg0, id);
                        fn_800210CC(arg0, 0);
                    }
                    return 1;
                }
                if (fn_800210FC(arg0, 0x102, arg1, slot, move, entry->_32[slot], 0xFF, 1) == 1) {
                    arg0->_266c |= 0x40000;
                    fn_800210CC(arg0, 0);
                }
                return 1;
            }
        } else if (fn_8001D204(arg0, arg1) == 1) {
            return 1;
        }
    }
    return queued != arg0->_1170;
}

// TODO Returns whether bit n of the low four bits of 0x2C is set.
#pragma push
#pragma optimize_for_size off
u32 fn_8001D1E0(Unk8000CC84 *p, int n) {
    return (p->_2c & ((1 << n) & 0xF)) != 0;
}
#pragma pop

// TODO Name: queues commentary messages 0x17B to 0x1A0 through fn_800210FC for the move of entry arg1
// TODO Does not match yet: the target compares arg0->_1070._00 with 0 before the last call and ignores the result
// (0x338 bytes instead of 0x340).
u32 fn_8001D204(Unk8063E970 *arg0, u8 arg1) {
    u16 move;
    u8 slot;
    Unk8000CC84 *entry = &arg0->_9a58[arg1];
    slot = entry->_1d;
    move = entry->_20;

    if ((entry->_28 & 1) == 1) {
        if (((entry->_28 >> 28) & 1) == 1) {
            if (fn_800210FC(arg0, 0x17E, arg1, slot, move, 0, 0xFF, 1) == 1) {
                fn_800210CC(arg0, 0);
                return 1;
            }
        } else if (((entry->_28 >> 29) & 1) == 1 && arg1 == 0) {
            if (fn_800210FC(arg0, 0x17D, arg1, slot, move, 0, 0xFF, 1) == 1) {
                fn_800210CC(arg0, 0);
                return 1;
            }
        } else if (((entry->_28 >> 30) & 1) == 1 && arg1 == 0) {
            if (fn_800210FC(arg0, 0x17B, arg1, slot, move, 0, 0xFF, 1) == 1) {
                fn_800210CC(arg0, 0);
                return 1;
            }
        } else if (entry->_08 == 0 && arg0->_9a54 == arg0->_003e) {
            // Quick Attack, Mach Punch, ExtremeSpeed, Vacuum Wave, Bullet Punch, Ice Shard, Shadow Sneak and Aqua Jet:
            // eight of the moves with priority +1 (Fake Out, Sucker Punch and Bide are not listed).
            switch (move) {
                case 0x62:
                case 0xB7:
                case 0xF5:
                case 0x19A:
                case 0x1A2:
                case 0x1A4:
                case 0x1A9:
                case 0x1C5:
                    if (fn_800210FC(arg0, 0x17C, arg1, slot, move, 0, 0xFF, 1) == 1) {
                        fn_800210CC(arg0, 0);
                        return 1;
                    }
                    break;
            }
        }
    }

    if (((entry->_28 >> 20) & 1) == 1) {
        int id;
        s16 value = entry->_32[slot];
        if (arg0->_1070._00 != 0 && (entry->_28 & 1) == 1 && entry->_24 != 0) {
            id = 0x19F;
        } else {
            id = 0x1A0;
        }
        if (fn_800210FC(arg0, id, arg1, slot, move, value, 0xFF, 1) == 1) {
            fn_800210CC(arg0, 0);
            return 1;
        }
    } else if (((entry->_28 >> 21) & 1) == 1) {
        if (fn_800210FC(arg0, 0x19E, arg1, slot, move, entry->_32[slot], 0xFF, 1) == 1) {
            fn_800210CC(arg0, 0);
            return 1;
        }
    } else if (((entry->_28 >> 22) & 1) == 1) {
        if (fn_800210FC(arg0, 0x19B, arg1, slot, move, entry->_32[slot], 0xFF, 1) == 1) {
            fn_800210CC(arg0, 0);
            return 1;
        }
    }
    return 0;
}

// TODO Name: queues commentary messages 0x132 to 0x14B through fn_800210FC for the result of the move of entry arg1
u32 fn_8001D544(Unk8063E970 *arg0, u8 arg1, int arg2) {
    u16 move;
    u8 slot;
    Unk8000CC84 *entry = &arg0->_9a58[arg1];
    Unk80035CB0 *result = entry->_04;
    if (!result) {
        return 0;
    }
    slot = entry->_1d;
    move = entry->_20;
    if (((entry->_28 >> 16) & 1) == 1) {
        if (arg0->_004c >= 2) {
            Unk8000CC84 *last = arg0->_9d2c[slot];
            if (last && (last->_28 & 0x10000) && last->_1d == slot && last->_30 == entry->_30 && last->_30 <= 5) {
                fn_800210FC(arg0, 0x14A, arg1, slot, move, 0, 0xFF, 1);
                return 1;
            }
        }
        fn_800210FC(arg0, 0x14B, arg1, slot, move, 0, 0xFF, 1);
        return 1;
    }
    if ((arg0->_003d == 0 && arg1 == 1) || (arg0->_003d == 1 && arg1 == 3)) {
        int count = 0;
        for (int i = 0; i < arg0->_003e; i++) {
            if (!arg0->_9bb8[i] || !(arg0->_9bb8[i]->_28 & 4)) {
                break;
            }
            count++;
        }
        if (count == arg0->_003e) {
            int id = 0x132;
            if (((entry->_28 >> 14) & 1) == 1) {
                if (fn_80035F68(result) >= 2 && result->_96c[0]._04 == 7 &&
                    (result->_96c[1]._0c[0] == 0xAC || result->_96c[1]._0c[1] == 0xAC)) {
                    id = 0x133;
                } else {
                    id = 0;
                }
            }
            if (id != 0) {
                fn_800210FC(arg0, id, arg1, slot, move, 0, 0xFF, 1);
            }
            return 1;
        }
    }
    if (arg0->_003d == 1) {
        int partner = (slot + 2) & 3;
        Unk8000CC84 *other = arg0->_9bb8[partner];
        if (other && (other->_28 & 4) && other->_08 < entry->_08) {
            int count = 0;
            for (int i = 0; i < entry->_08; i++) {
                u8 bits = arg0->_9a58[i]._16;
                if (!!(bits & (1 << partner)) == 1) {
                    break;
                }
                bits = arg0->_9a58[i]._18;
                if (!!(bits & (1 << partner)) == 1) {
                    break;
                }
                count++;
            }
            if (count == entry->_08) {
                int id = 0x142;
                if (((entry->_28 >> 14) & 1) == 1) {
                    if (fn_80035F68(result) >= 2 && result->_96c[0]._04 == 7 &&
                        (result->_96c[1]._0c[0] == 0xAC || result->_96c[1]._0c[1] == 0xAC)) {
                        id = 0x143;
                    } else {
                        id = 0;
                    }
                }
                if (id != 0) {
                    fn_800210FC(arg0, id, arg1, slot, move, slot & 1, 0xFF, 1);
                }
                return 1;
            }
        }
    }
    if (arg0->_004c >= 2) {
        Unk8000CC84 *last = arg0->_9d2c[slot];
        if (last && ((last->_28 >> 2) & 1) == 1 && last->_1d == slot && last->_30 == entry->_30 && last->_30 <= 5) {
            if (arg0->_003d == 0) {
                int id = 0x144;
                if (((entry->_28 >> 14) & 1) == 1) {
                    if (fn_80035F68(result) >= 2 && result->_96c[0]._04 == 7 &&
                        (result->_96c[1]._0c[0] == 0xAC || result->_96c[1]._0c[1] == 0xAC)) {
                        id = 0x145;
                    } else {
                        id = 0;
                    }
                }
                if (id != 0 && fn_800210FC(arg0, id, arg1, slot, move, slot & 1, 0xFF, 1) == 1) {
                    fn_800210CC(arg0, 0);
                    return 1;
                }
                if (!(!!(entry->_28 & 0xFF00) == 1 && fn_8000FECC(100) < 80)) {
                    return 1;
                }
            } else {
                int id = 0x146;
                if (((entry->_28 >> 14) & 1) == 1) {
                    if (fn_80035F68(result) >= 2 && result->_96c[0]._04 == 7 &&
                        (result->_96c[1]._0c[0] == 0xAC || result->_96c[1]._0c[1] == 0xAC)) {
                        id = 0x147;
                    } else {
                        id = 0;
                    }
                }
                if (id != 0 && fn_800210FC(arg0, id, arg1, slot, move, entry->_32[slot], 0xFF, 1) == 1) {
                    fn_800210CC(arg0, 0);
                }

                return 1;
            }
        }
    }
    u32 flags = entry->_28;
    if (!!(flags & 0xFF00) == 1) {
        switch (flags & 0xFF00) {
            case 0x100:
                if (arg0->_003d == 1 && arg0->_285c[slot & 1] >= 2) {
                    if (fn_800210FC(arg0, 0x135, arg1, slot, move, entry->_32[slot], 0xFF, 1) == 1) {
                        fn_800210CC(arg0, 0);
                    }
                } else {
                    if (fn_800210FC(arg0, 0x134, arg1, slot, move, slot & 1, 0xFF, 1) == 1) {
                        fn_800210CC(arg0, 0);
                    }
                }
                return 1;
            case 0x200:
                if (!(arg0->_1170 >= 1 &&
                      (arg0->_1174[arg0->_1170 - 1] == 0x191 || arg0->_1174[arg0->_1170 - 1] == 0x192))) {
                    if (arg0->_003d == 1 && arg0->_285c[slot & 1] >= 2) {
                        if (fn_800210FC(arg0, 0x137, arg1, slot, move, entry->_32[slot], 0xFF, 1) == 1) {
                            fn_800210CC(arg0, 0);
                        }
                    } else {
                        if (fn_800210FC(arg0, 0x136, arg1, slot, move, slot & 1, 0xFF, 1) == 1) {
                            fn_800210CC(arg0, 0);
                        }
                    }
                }
                return 1;
            case 0x400:
                if (!(arg0->_1170 >= 1 &&
                      (arg0->_1174[arg0->_1170 - 1] == 0x189 || arg0->_1174[arg0->_1170 - 1] == 0x18A ||
                       arg0->_1174[arg0->_1170 - 1] == 0x176))) {
                    if (arg0->_003d == 1 && arg0->_285c[slot & 1] >= 2) {
                        if (fn_800210FC(arg0, 0x13B, arg1, slot, move, entry->_32[slot], 0xFF, 1) == 1) {
                            fn_800210CC(arg0, 0);
                        }
                    } else {
                        Unk8000CC84 *last = arg0->_9d2c[slot];
                        if (last && (last->_28 & 0x400) && last->_1d == entry->_1d && last->_30 == entry->_30 &&
                            last->_30 <= 5) {
                            s16 side = slot & 1;
                            if (fn_800210FC(arg0, side == 0 ? 0x139 : 0x13A, arg1, slot, move, side, 0xFF, 1) == 1) {
                                fn_800210CC(arg0, 0);
                            }
                        }
                    }
                }
                return 1;
            case 0x800:
                if (arg0->_003d == 1 && arg0->_285c[slot & 1] >= 2) {
                    if (fn_800210FC(arg0, 0x13D, arg1, slot, move, entry->_32[slot], 0xFF, 1) == 1) {
                        fn_800210CC(arg0, 0);
                    }
                } else {
                    if (fn_800210FC(arg0, 0x13C, arg1, slot, move, slot & 1, 0xFF, 1) == 1) {
                        fn_800210CC(arg0, 0);
                    }
                }
                return 1;
            case 0x1000:
            case 0x2000:
            case 0x4000:
            case 0x8000:
                if (!(arg0->_1170 >= 1 &&
                      (arg0->_1174[arg0->_1170 - 1] == 0x18B || arg0->_1174[arg0->_1170 - 1] == 0x18C ||
                       arg0->_1174[arg0->_1170 - 1] == 0x199 || arg0->_1174[arg0->_1170 - 1] == 0x19A))) {
                    int id = 0x13E;
                    if (((flags >> 14) & 1) == 1) {
                        if (fn_80035F68(result) >= 2 && result->_96c[0]._04 == 7 &&
                            (result->_96c[1]._0c[0] == 0xAC || result->_96c[1]._0c[1] == 0xAC)) {
                            id = 0x13F;
                        } else {
                            id = 0;
                        }
                    }
                    if (id != 0) {
                        if (arg0->_003d == 1 && arg0->_285c[slot & 1] >= 2) {
                            s16 value = entry->_32[slot];
                            if (fn_800210FC(arg0, id == 0x13E ? 0x140 : 0x141, arg1, slot, move, value, 0xFF, 1) == 1) {
                                fn_800210CC(arg0, 0);
                            }
                        } else {
                            if (fn_800210FC(arg0, id, arg1, slot, move, slot & 1, 0xFF, 1) == 1) {
                                fn_800210CC(arg0, 0);
                            }
                        }
                    }
                }
                return 1;
        }
    }
    return 0;
}

// TODO Name: queues the commentary messages of the move of entry arg1 when it failed (0x100, 0x102, 0x151 to 0x170,
// 0x1B5 and 0x1B6) through fn_800210FC; returns whether the move was handled
// TODO Does not match yet: in the 0xF case the target reads arg0->_9bb8[target] again before it compares the move with
// 0xC5.
u32 fn_8001DF6C(Unk8063E970 *arg0, u8 arg1, int arg2) {
    u8 count;
    u16 move;
    char *str = lbl_80405FC0;
    u8 slot;
    Unk80035CB0Sub *sub;
    Unk8000CC84 *entry = &arg0->_9a58[arg1];
    Unk80035CB0 *result = entry->_04;
    if (!result) {
        return 0;
    }
    sub = result->_970;
    if (sub->_1C != 0 && sub->_10 != 0) {
        return 1;
    }
    slot = entry->_1d;
    move = entry->_20;
    count = entry->_09;
    if (arg0->_004c >= 2) {
        Unk8000CC84 *last = arg0->_9d2c[slot];
        if (last && (last->_28 & 2) && last->_1d == slot && last->_30 == entry->_30 && last->_30 <= 5) {
            if (arg0->_003d == 0) {
                if (fn_800210FC(arg0, 0x16A, arg1, slot, move, slot & 1, 0xFF, 1) == 1) {
                    fn_800210CC(arg0, 0);
                }
                return 1;
            } else {
                if (fn_800210FC(arg0, 0x16B, arg1, slot, move, entry->_32[slot], 0xFF, 1) == 1) {
                    fn_800210CC(arg0, 0);
                }
                return 1;
            }
        }
    }
    if (arg0->_003d == 0 && arg1 == 1 && ((arg0->_9a58[0]._28 >> 1) & 1) == 1) {
        fn_800210FC(arg0, 0x16C, arg1, slot, move, 0, 0xFF, 1);
        return 1;
    }
    if (count == 1) {
        u8 target = sub->_2c[0]._00;
        u32 status = entry->_3c[target];
        u16 triedMove = entry->_22;
        if (triedMove >= 1 && triedMove <= 0x1D3) {
            if ((status & 0x40) && triedMove != 0x57 && triedMove != 0xEF && triedMove != 0x10 && triedMove != 0x147) {
                Unk8000CC84 *current = arg0->_9bb8[target];
                Unk8000CC84 *last = arg0->_9d2c[target];
                if (current) {
                    if (current->_20 == 0x13 || (last && last->_20 == 0x13 && current->_20 != 0x154)) {
                        int id;
                        s16 value;
                        if (arg0->_003d == 0) {
                            value = slot & 1;
                            if (value == 0) {
                                id = arg2 != arg0->_1170 ? 0x151 : 0x153;
                            } else {
                                id = arg2 != arg0->_1170 ? 0x151 : 0x154;
                            }
                        } else {
                            value = entry->_32[slot];
                            id = arg2 != arg0->_1170 ? 0x151 : 0x155;
                        }
                        if (fn_800210FC(arg0, id, arg1, slot, move, value, 0xFF, 1) == 1 && id != 0x151) {
                            fn_8000C04C(arg0, id);
                            fn_800210CC(arg0, 0);
                        }
                        return 1;
                    }
                    if (current->_20 == 0x154 || (last && last->_20 == 0x154 && current->_20 != 0x13)) {
                        int id;
                        s16 value;
                        if (arg0->_003d == 0) {
                            value = slot & 1;
                            if (value == 0) {
                                id = arg2 != arg0->_1170 ? 0x156 : 0x158;
                            } else {
                                id = arg2 != arg0->_1170 ? 0x156 : 0x159;
                            }
                        } else {
                            value = entry->_32[slot];
                            id = arg2 != arg0->_1170 ? 0x156 : 0x15A;
                        }
                        if (fn_800210FC(arg0, id, arg1, slot, move, value, 0xFF, 1) == 1 && id != 0x156) {
                            fn_8000C04C(arg0, id);
                            fn_800210CC(arg0, 0);
                        }
                        return 1;
                    }
                }
            } else if ((status & 0x40000) && triedMove != 0x39 && triedMove != 0xFA) {
                int id;
                s16 value;
                if (arg0->_003d == 0) {
                    value = slot & 1;
                    if (value == 0) {
                        id = arg2 != arg0->_1170 ? 0x15B : 0x15D;
                    } else {
                        id = arg2 != arg0->_1170 ? 0x15B : 0x15E;
                    }
                } else {
                    value = entry->_32[slot];
                    id = arg2 != arg0->_1170 ? 0x15B : 0x15F;
                }
                if (fn_800210FC(arg0, id, arg1, slot, move, value, 0xFF, 1) == 1 && id != 0x15B) {
                    fn_8000C04C(arg0, id);
                    fn_800210CC(arg0, 0);
                }
                return 1;
            } else if ((status & 0x80) && triedMove != 0x59 && triedMove != 0xDE) {
                int id;
                s16 value;
                if (arg0->_003d == 0) {
                    value = slot & 1;
                    if (value == 0) {
                        id = arg2 != arg0->_1170 ? 0x160 : 0x162;
                    } else {
                        id = arg2 != arg0->_1170 ? 0x160 : 0x163;
                    }
                } else {
                    value = entry->_32[slot];
                    id = arg2 != arg0->_1170 ? 0x160 : 0x164;
                }
                if (fn_800210FC(arg0, id, arg1, slot, move, value, 0xFF, 1) == 1 && id != 0x160) {
                    fn_8000C04C(arg0, id);
                    fn_800210CC(arg0, 0);
                }
                return 1;
            }
        } else {
            fn_8000C52C(str + 0x1FD7, triedMove);
        }
        if (((entry->_28 >> 3) & 1) == 1) {
            if (arg2 == arg0->_1170) {
                if (arg0->_9db6 == 1) {
                    fn_8000C52C(str + 0x1D50);
                } else if (fn_8000FECC(100) < 50) {
                    if (entry->_24 != 0) {
                        if (!(arg0->_2670 & 0x10000)) {
                            if (fn_800210FC(arg0, 0x100, arg1, slot, move, entry->_32[slot], 0xFF, 1) == 1) {
                                arg0->_266c |= 0x10000;
                                fn_800210CC(arg0, 0);
                            }
                        }
                    } else {
                        if (!(arg0->_2670 & 0x40000)) {
                            if (fn_800210FC(arg0, 0x102, arg1, slot, move, entry->_32[slot], 0xFF, 1) == 1) {
                                arg0->_266c |= 0x40000;
                                fn_800210CC(arg0, 0);
                            }
                        }
                    }
                }
            }
            if (arg2 != arg0->_1170) {
                fn_800210FC(arg0, 0x165, arg1, slot, move, 0, 0xFF, 0);
            } else {
                fn_800210FC(arg0, 0x16D, arg1, slot, move, 0, 0xFF, 1);
            }
            return 1;
        }
        switch (sub->_1C) {
            case 0: break;
            case 0xC:
                if (fn_800210FC(arg0, fn_80014E88(arg0, 0x16E, 0x170, 0x16D), arg1, slot, move, 0, 0xFF, 1) == 1) {
                    return 1;
                }
                break;
            case 0x18:
                if (fn_800210FC(arg0, 0x170, arg1, slot, move, 0, 0xFF, 1) == 1) {
                    return 1;
                }
                break;
            case 0x31C:
                if (fn_800210FC(arg0, 0x16D, arg1, slot, move, 0, 0xFF, 1) == 1) {
                    return 1;
                }
                break;
        }
    }
    switch (sub->_1C) {
        case 0:
        case 0x14F: break;
        case 0xC:
        case 0x18:
        case 0xBB:
        case 0x31C:
        case 0x333:
        case 0x4D2:
            if (fn_800210FC(arg0, 0x16D, arg1, slot, move, 0, 0xFF, 1) == 1) {
                fn_800210CC(arg0, 0);
            }
            return 1;
        default:
            fn_8000C52C(str + 0x1FFB, sub->_1C);
            if (fn_800210FC(arg0, 0x16D, arg1, slot, move, 0, 0xFF, 1) == 1) {
                fn_800210CC(arg0, 0);
            }
            return 1;
    }
    switch (sub->_2c[0]._20) {
        case 0xF: {
            u8 target = sub->_2c[0]._00;
            if (target <= 3) {
                Unk8000CC84 *current = arg0->_9bb8[target];
                if (current && (current->_28 & 1) == 1 && current->_08 < entry->_08 &&
                    (current->_20 == 0xB6 || current->_20 == 0xC5)) {
                    bool detect = false;
                    if (arg0->_9bb8[target]->_20 == 0xC5) {
                        detect = true;
                    }
                    if (arg0->_003d == 0) {
                        s16 value = (slot + 1) & 1;
                        if (fn_800210FC(arg0, detect ? 0x168 : 0x166, arg1, slot, move, value, 0xFF, 1) == 1) {
                            fn_800210CC(arg0, 0);
                        }
                        return 1;
                    } else if (entry->_09 == 1) {
                        s16 value = entry->_32[target];
                        if (fn_800210FC(arg0, detect ? 0x169 : 0x167, arg1, slot, move, value, 0xFF, 1) == 1) {
                            fn_800210CC(arg0, 0);
                        }
                        return 1;
                    }
                }
            }
            break;
        }
        case 0x125:
            if (count == 1 && sub->_2c[0]._00 <= 3 && fn_80035F68(result) == 0 && entry->_22 == 0x49) {
                if (fn_8000FECC(100) < 50) {
                    int id;
                    s16 value;
                    if (arg0->_003d == 0) {
                        id = 0x168;
                        value = (slot + 1) & 1;
                    } else {
                        id = 0x169;
                        value = entry->_32[sub->_2c[0]._00];
                    }
                    if (fn_800210FC(arg0, id, arg1, slot, move, value, 0xFF, 1) == 1) {
                        fn_800210CC(arg0, 0);
                    }
                    return 1;
                }
            } else {
                fn_8000C52C(str + 0x201F, entry->_22);
            }
            break;
        case 0x8E:
            if (fn_800210FC(arg0, 0x1B5, arg1, slot, move, 0, 0xFF, 1) == 1) {
                fn_800210CC(arg0, 0);
                return 1;
            }
            break;
        case 0x91:
            if (fn_800210FC(arg0, 0x1B6, arg1, slot, move, 0, 0xFF, 1) == 1) {
                fn_800210CC(arg0, 0);
                return 1;
            }
            break;
        case 0x29D:
            if (arg2 == arg0->_1170) {
                if (fn_800210FC(arg0, 0x102, arg1, slot, move, entry->_32[slot], 0xFF, 1) == 1) {
                    arg0->_266c |= 0x40000;
                    fn_800210CC(arg0, 0);
                }
            }
            if (arg2 != arg0->_1170) {
                fn_800210FC(arg0, 0x165, arg1, slot, move, 0, 0xFF, 0);
            }
            return 1;
    }
    if (entry->_09 == 1) {
        if (sub->_2c[0]._20 != 0) {
            if (fn_800210FC(arg0, 0x16D, arg1, slot, move, 0, 0xFF, 1) == 1) {
                fn_800210CC(arg0, 0);
                return 1;
            }
        } else {
            fn_8000C52C(str + 0x2050, result->_970->_1C);
        }
    }
    return 0;
}

// TODO Returns the id that matches k.
int fn_8001EBF4(void *p, int k) {
    int r = 0;
    switch (k) {
        case 0xdf:  r = 0x17f; break;
        case 0xe8:  r = 0x180; break;
        case 0xe2:  r = 0x181; break;
        case 0xe5:  r = 0x182; break;
        case 0xd3:  r = 0x183; break;
        case 0xdc:  r = 0x184; break;
        case 0xd9:  r = 0x185; break;
        case 0x43a: r = 0x186; break;
        case 0xd6:  r = 0x187; break;
        default:    fn_8000C52C(lbl_8040803A, k); break;
    }
    return r;
}

// TODO Returns the id that matches a and b.
int fn_8001ECE4(void *p, int a, int b) {
    char *str = lbl_80405FC0;
    int r = 0;
    switch (a) {
        case 0x66:
            switch (b) {
                case 0xe:
                case 0x60:
                case 0x9f:
                case 0xbb:
                case 0xe8:
                case 0x135:
                case 0x150: r = 0x1a7; break;
                case 0x4a:
                case 0x126:
                case 0x1a1:
                case 0x1c3: r = 0x1a8; break;
                case 0x16f: r = 0x1a1; break;
                default:    fn_8000C52C(str + 0x209d, b); break;
            }
            break;
        case 0x67:
            switch (b) {
                case 0x6a:
                case 0x6e:
                case 0x6f:
                case 0x70:
                case 0x97:
                case 0xd3:
                case 0x14e: r = 0x1a9; break;
                case 0x68:  r = 0x1a5; break;
                case 0x85:  r = 0x1aa; break;
                case 0x16f: r = 0x1a1; break;
                case 0x69:
                default:    fn_8000C52C(str + 0x20bf, b); break;
            }
            break;
        case 0x68:
            switch (b) {
                case 0x61:
                case 0x16f:
                case 0x18d: r = 0x1a4; break;
                default:    fn_8000C52C(str + 0x20e3, b); break;
            }
            break;
        case 0x69:
            switch (b) {
                case 0x16f: r = 0x1a6; break;
                default:    fn_8000C52C(str + 0x20e3, b); break;
            }
            break;
        default:
            r = 0;
            fn_8000C52C(str + 0x2106);
            break;
    }
    return r;
}

// TODO Returns the second id that matches a and b.
int fn_8001EF1C(void *p, int a, int b) {
    char *str = lbl_80405FC0;
    int r = 0;
    switch (a) {
        case 0x66:
            switch (b) {
                case 0x153:
                case 0x15b:
                case 0x15d: r = 0x1a1; break;
                default:    fn_8000C52C(str + 0x209d, b); break;
            }
            break;
        case 0x67:
            switch (b) {
                case 0x142:
                case 0x1c7: r = 0x1a1; break;
                default:    fn_8000C52C(str + 0x209d, b); break;
            }
            break;
        case 0x68: fn_8000C52C(str + 0x20e3, b); break;
        case 0x69: fn_8000C52C(str + 0x20e3, b); break;
        default:
            r = 0;
            fn_8000C52C(str + 0x2106);
            break;
    }
    return r;
}

// TODO Name: maps the event pair (arg1, arg2) to a commentary id, like fn_8001EBF4, fn_8001ECE4 and fn_8001EF1C
int fn_8001F024(void *arg0, int arg1, int arg2, u8 arg3) {
    char *str = lbl_80405FC0;
    int r = 0;
    switch (arg1) {
        case 0x6a:
            switch (arg2) {
                case 0x2d:
                case 0x3e:
                case 0xcc:
                case 0x129: r = 0x1b0; break;
                case 0x128:
                case 0x13b:
                case 0x162:
                case 0x1b2:
                case 0x1b5:
                case 0x1bd: r = 0x1b1; break;
                case 0x141: r = 0x1a3; break;
                default:    fn_8000C52C(str + 0x213c, arg2); break;
            }
            break;
        case 0x6b:
            switch (arg2) {
                case 0x27:
                case 0x2b:
                case 0x67:
                case 0xe7:
                case 0xf2:
                case 0xf9:
                case 0x132: r = 0x1b2; break;
                case 0x33:
                case 0x5e:
                case 0xf7:
                case 0x127:
                case 0x139:
                case 0x13f:
                case 0x195:
                case 0x19b:
                case 0x19c:
                case 0x19e:
                case 0x1ae:
                case 0x1d1: r = 0x1b3; break;
                case 0xe6:  r = 0x1ae; break;
                case 0x1b0:
                    if (arg3 == 1) {
                        r = 0x1ae;
                    }
                    break;
                case 0x172: break;
                default:    fn_8000C52C(str + 0x2160, arg2); break;
            }
            break;
        case 0x6c:
            switch (arg2) {
                case 0x3d:
                case 0x51:
                case 0x84:
                case 0x91:
                case 0xb2:
                case 0xb8:
                case 0xc4:
                case 0x13d:
                case 0x155:
                case 0x167: r = 0x1ad; break;
                default:    fn_8000C52C(str + 0x2186, arg2); break;
            }
            break;
        case 0x6d:
            switch (arg2) {
                case 0x1c:
                case 0x6c:
                case 0x86:
                case 0x94:
                case 0xbd:
                case 0xbe:
                case 0x14a:
                case 0x1aa:
                case 0x1ad: r = 0x1af; break;
                default:    fn_8000C52C(str + 0x21ab, arg2); break;
            }
            break;
        default:
            r = 0;
            fn_8000C52C(str + 0x21d0, arg1, arg2);
            break;
    }
    return r;
}

// TODO Name: queues the message (0x189 to 0x19A) of the condition in record for entry arg1; returns 1 when queued. The
// prints name the cases: SleepBeginMine, MahiMine (paralysis), DokuMine (poison), YakedoMine (burn), KonranMine
// (confusion)
// TODO Does not match yet: i and species swap registers r25 and r27.
u32 fn_8001F3B0(Unk8063E970 *arg0, u8 arg1, Unk8000EC58 *record) {
    u16 move;
    u8 slot;
    char *str = lbl_80405FC0;
    int i;
    Unk8000CC84 *entry = &arg0->_9a58[arg1];
    slot = entry->_1d;
    move = entry->_20;
    for (i = 0; i < 2; i++) {
        switch (record->_0c[i]) {
            case 0x2f:
                if (arg0->_003d == 1 && move == 0x1d0) {
                    break;
                }
                if (record->_00 <= 3) {
                    int id;
                    s16 species = entry->_32[record->_00];
                    if (entry->_08 < arg0->_9a54 - 1 && species >= 1 && species <= 0x1ed) {
                        id = fn_8000FECC(100) < 50 ? 0x189 : 0x18a;
                        if (id == 0x189 && arg0->_1170 > 0 &&
                            (u32)fn_800241D4(arg0, arg0->_1174[arg0->_1170 - 1]) == 1) {
                            id = 0x18a;
                        }
                    } else {
                        id = 0x18a;
                    }
                    if (fn_800210FC(arg0, id, arg1, slot, move, species, 0xff, 1) == 1) {
                        return 1;
                    }
                } else {
                    fn_8000C52C(str + 0x2208);
                }
                break;
            case 0x78:
                if (record->_00 <= 3) {
                    int id;
                    s16 species = entry->_32[record->_00];
                    if (entry->_08 < arg0->_9a54 - 1 && species >= 1 && species <= 0x1ed) {
                        id = fn_8000FECC(100) < 50 ? 0x18b : 0x18c;
                        if (id == 0x18b && arg0->_1170 > 0 &&
                            (u32)fn_800241D4(arg0, arg0->_1174[arg0->_1170 - 1]) == 1) {
                            id = 0x18c;
                        }
                    } else {
                        id = 0x18c;
                    }
                    if (fn_800210FC(arg0, id, arg1, slot, move, species, 0xff, 1) == 1) {
                        return 1;
                    }
                } else {
                    fn_8000C52C(str + 0x223b);
                }
                break;
            case 0x3f:
                if (record->_00 <= 3) {
                    int id;
                    s16 species = entry->_32[record->_00];
                    if (entry->_08 < arg0->_9a54 - 1 && species >= 1 && species <= 0x1ed) {
                        id = fn_8000FECC(100) < 50 ? 0x18d : 0x18e;
                        if (id == 0x18d && arg0->_1170 > 0 &&
                            (u32)fn_800241D4(arg0, arg0->_1174[arg0->_1170 - 1]) == 1) {
                            id = 0x18e;
                        }
                    } else {
                        id = 0x18e;
                    }
                    if (fn_800210FC(arg0, id, arg1, slot, move, species, 0xff, 1) == 1) {
                        return 1;
                    }
                } else {
                    fn_8000C52C(str + 0x2268);
                }
                break;
            case 0x4f:
                if (record->_00 <= 3) {
                    int id;
                    s16 species = entry->_32[record->_00];
                    if (entry->_08 < arg0->_9a54 - 1 && species >= 1 && species <= 0x1ed) {
                        id = fn_8000FECC(100) < 50 ? 0x18f : 0x190;
                        if (id == 0x18f && arg0->_1170 > 0 &&
                            (u32)fn_800241D4(arg0, arg0->_1174[arg0->_1170 - 1]) == 1) {
                            id = 0x190;
                        }
                    } else {
                        id = 0x190;
                    }
                    if (fn_800210FC(arg0, id, arg1, slot, move, species, 0xff, 1) == 1) {
                        return 1;
                    }
                } else {
                    fn_8000C52C(str + 0x2268);
                }
                break;
            case 0x65:
                if (record->_00 <= 3) {
                    int id;
                    s16 species = entry->_32[record->_00];
                    if (entry->_08 < arg0->_9a54 - 1 && species >= 1 && species <= 0x1ed) {
                        id = fn_8000FECC(100) < 50 ? 0x191 : 0x192;
                        if (id == 0x191 && arg0->_1170 > 0 &&
                            (u32)fn_800241D4(arg0, arg0->_1174[arg0->_1170 - 1]) == 1) {
                            id = 0x192;
                        }
                    } else {
                        id = 0x192;
                    }
                    if (fn_800210FC(arg0, id, arg1, slot, move, species, 0xff, 1) == 1) {
                        return 1;
                    }
                } else {
                    fn_8000C52C(str + 0x2295);
                }
                break;
            case 0x55:
                if (record->_00 <= 3) {
                    int id;
                    s16 species = entry->_32[record->_00];
                    if (entry->_08 < arg0->_9a54 - 1 && species >= 1 && species <= 0x1ed) {
                        id = fn_8000FECC(100) < 50 ? 0x193 : 0x194;
                        if (id == 0x193 && arg0->_1170 > 0 &&
                            (u32)fn_800241D4(arg0, arg0->_1174[arg0->_1170 - 1]) == 1) {
                            id = 0x194;
                        }
                    } else {
                        id = 0x194;
                    }
                    if (fn_800210FC(arg0, id, arg1, slot, move, species, 0xff, 1) == 1) {
                        return 1;
                    }
                } else {
                    fn_8000C52C(str + 0x22c3);
                }
                break;
            case 0x9c:
                if (record->_00 <= 3) {
                    int id;
                    s16 species = entry->_32[record->_00];
                    if (species >= 1 && species <= 0x1ed) {
                        id = fn_8000FECC(100) < 50 ? 0x195 : 0x197;
                        if (id == 0x195 && arg0->_1170 > 0 &&
                            (u32)fn_800241D4(arg0, arg0->_1174[arg0->_1170 - 1]) == 1) {
                            id = 0x197;
                        }
                    } else {
                        id = 0x197;
                    }
                    if (fn_800210FC(arg0, id, arg1, slot, move, species, 0xff, 1) == 1) {
                        return 1;
                    }
                } else {
                    fn_8000C52C(str + 0x22f2);
                }
                break;
            case 0xa2:
                if (fn_800210FC(arg0, 0x19a, arg1, slot, move, 0, 0xff, 1) == 1) {
                    return 1;
                }
                break;
            case 0: break;
        }
    }
    return 0;
}

// TODO Queues message 0x196 or 0x198 for entry idx when s asks for it; returns 1 when queued.
u32 fn_8001FA9C(Unk8063E970 *bp, u8 idx, Unk8000EC58 *s) {
    u16 w;
    u8 b;
    Unk8000CC84 *e;
    int i;
    e = &bp->_9a58[idx];
    w = e->_20;
    b = e->_1d;
    if (w != 0x104) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        switch (s->_0c[i]) {
            case 0x9c:
                if (s->_00 <= 3) {
                    switch (w) {
                        case 0xcf:
                        case 0x104: {
                            u32 roll = fn_8000FECC(100);
                            if (fn_800210FC(bp, roll < 50 ? 0x196 : 0x198, idx, b, w, e->_32[s->_00], 0xff, 1) == 1) {
                                return 1;
                            }
                            break;
                        }
                        default: fn_8000C52C(lbl_804082E1, w); break;
                    }
                } else {
                    fn_8000C52C(lbl_804082B2);
                }
                break;
            case 0: break;
        }
    }
    return 0;
}

// TODO Updates the entries from start on.
void fn_8001FBDC(Unk8063E970 *bp, u8 start) {
    u8 i;
    for (i = start; i < bp->_9a54; i++) {
        if (fn_8001A544(&bp->_9a58[i]) == 1) {
            if (fn_80016EE0(bp, i) != 1) {
                fn_8000C52C(lbl_80407C3D);
            }
        } else if ((bp->_9a58[i]._28 & 1) == 1) {
            fn_8001A56C(bp, i);
        }
    }
}

// TODO Calls fn_8002062C or fn_8001FCAC, from the 0x06 byte of the second 0x9D3C entry.
void fn_8001FC94(Unk8063E970 *p) {
    if (p->_9d3c[1]._06) {
        fn_8002062C(p);
    } else {
        fn_8001FCAC(p);
    }
}

// TODO Name: picks the message (0x1BB to 0x1D2) of the most important effect at the end of the turn and queues it, then
// one about the HP left (0x1D3 or 0x1D4)
// The test for 0x1CE (less than 20 and more than 30 percent) is never true in the game either, like two tests of
// fn_800138FC.
// TODO Does not match yet: the record table, slotNow and nextIndex take other volatile registers (r5, r6 and r4 in the
// target).
void fn_8001FCAC(Unk8063E970 *arg0) {
    char *str = lbl_80405FC0;
    int out;
    Unk8000EC58 *record;
    Unk80035CB0 *turnEnd = arg0->_9d3c[1]._00;
    if (!turnEnd) {
        return;
    }
    if (fn_80035EA8(turnEnd) != 0x1001) {
        fn_8000C52C(str + 0x2349, fn_80035EA8(turnEnd));
        return;
    }
    bool first = true;
    u8 i;
    u8 count = arg0->_9d3c[1]._05;
    Unk8000EC58 *previous = NULL;
    int id = 0;
    u8 priority = 0xff;
    u8 client = 0xff;
    u8 index = 0xff;
    f32 ratio = 1.0f;
    for (i = 0; i < count; i++) {
        record = &turnEnd->_96c[i];
        int newId = 0;
        u8 newPriority = 0xff;
        u8 newClient = record->_00;
        u16 flags = 0;
        u8 slotBefore = 0xff;
        u8 slotNow = 0xff;
        if (newClient <= 3) {
            flags = arg0->_9d74[1]._08[newClient];
            slotBefore = arg0->_9d74[1]._18[newClient];
            slotNow = arg0->_9d3c[1]._18[newClient];
        }
        switch (record->_04) {
            case 0xa:
            case 0xe:
                if (record->_14 < record->_16 && newClient <= 3) {
                    for (int j = 0; j < 2; j++) {
                        switch (record->_0c[j]) {
                            case 0: break;
                            case 0x215:
                                newId = 0x1bb;
                                newPriority = 1;
                                break;
                            default:
                                if (arg0->_28ce & (1 << newClient)) {
                                    newId = 0x1cd;
                                    newPriority = 1;
                                } else if (record->_18 != 0 && record->_14 * 100 / record->_18 < 20 &&
                                           record->_14 * 100 / record->_18 > 30) {
                                    newId = 0x1ce;
                                    newPriority = 1;
                                } else if (!(previous && previous->_04 == 0x20) && priority > 2) {
                                    newId = 0x1cf;
                                    newPriority = 2;
                                }
                                break;
                        }
                    }
                } else if (record->_14 == record->_16) {
                    for (int j = 0; j < 2; j++) {
                        switch (record->_0c[j]) {
                            case 0: break;
                            case 0x37a:
                                newId = 0x1c7;
                                newPriority = 1;
                                break;
                            case 0x37d:
                                newId = 0x1c6;
                                newPriority = 1;
                                break;
                        }
                    }
                }
                break;
            case 2:
                if (record->_14 > record->_16 && newClient <= 3) {
                    bool toxic = false;
                    if (arg0->_282c[newClient] & 0xf00) {
                        toxic = true;
                    }
                    if (arg0->_004c >= 2 && toxic == true && slotBefore == slotNow && slotBefore <= 5 && (flags & 1)) {
                        newId = 0x1bd;
                        newPriority = 1;
                    } else if (priority > 2) {
                        newId = 0x1bc;
                        newPriority = 2;
                    }
                }
                break;
            case 3:
                if (record->_14 > record->_16 && newClient <= 3 && priority > 2) {
                    newId = 0x1be;
                    newPriority = 2;
                }
                break;
            case 1:
                for (int j = 0; j < 2; j++) {
                    switch (record->_0c[j]) {
                        case 0: break;
                        case 0x2f:
                            if (record->_18 != 0 && record->_14 * 100 / record->_18 < 20) {
                                newId = 0x1c3;
                            } else {
                                newId = 0x1c5;
                            }
                            newPriority = 1;
                            break;
                    }
                }
                break;
            case 6: {
                int nextIndex = i + 1;
                for (int j = 0; j < 2; j++) {
                    switch (record->_0c[j]) {
                        case 0: break;
                        case 0x152:
                            if (nextIndex < count) {
                                bool found = false;
                                if (turnEnd->_96c[nextIndex]._00 == newClient &&
                                    turnEnd->_96c[nextIndex]._14 == turnEnd->_96c[nextIndex]._16) {
                                    for (int k = 0; k < 2; k++) {
                                        switch (turnEnd->_96c[nextIndex]._0c[k]) {
                                            case 0:     break;
                                            case 0x37a: found = true; break;
                                        }
                                    }
                                }
                                if (found == true) {
                                    break;
                                }
                            }
                            newId = 0x1c2;
                            newPriority = 1;
                            break;
                    }
                }
                break;
            }
            case 0x20:
                if (record->_14 > record->_16 && newClient <= 3 && priority > 2) {
                    newId = 0x1c1;
                    newPriority = 2;
                }
                break;
            case 0x85:
                if (record->_14 > record->_16 && newClient <= 3) {
                    newId = 0x1c8;
                    newPriority = 1;
                }
                break;
            case 0x86:
                if (first == true && newClient <= 3) {
                    first = false;
                    switch (arg0->_28bc[newClient]) {
                        case 0:
                            newId = 0x1cb;
                            newPriority = 1;
                            break;
                        case 2:
                            if (slotBefore == slotNow && slotBefore <= 5) {
                                newId = 0x1ca;
                                newPriority = 1;
                            } else {
                                fn_8000C52C(str + 0x237e, newClient);
                            }
                            break;
                        case 1:
                            if ((slotBefore == slotNow) & (slotBefore <= 5)) {
                                newId = 0x1cc;
                                newPriority = 1;
                            } else {
                                fn_8000C52C(str + 0x237e, newClient);
                            }
                            break;
                        default: fn_8000C52C(str + 0x23b6, arg0->_28bc[newClient]); break;
                    }
                }
                break;
            case 0x87:
                if (newClient <= 3 && slotBefore == slotNow && slotBefore <= 5) {
                    newId = 0x1c9;
                    newPriority = 1;
                    fn_8000C52C(str + 0x23d7, arg0->_28bc[newClient]);
                }
                break;
            case 0x88:
                if (record->_14 > record->_16 && newClient <= 3) {
                    for (int j = 0; j < 2; j++) {
                        switch (record->_0c[j]) {
                            case 0: break;
                            case 0x11d:
                                if (previous) {
                                    switch (previous->_04) {
                                        case 0x14:
                                            if (priority > 2) {
                                                newId = 0x1bf;
                                                newPriority = 2;
                                            }
                                            break;
                                        case 0x15:
                                            if (priority > 2) {
                                                newId = 0x1c0;
                                                newPriority = 2;
                                            }
                                            break;
                                    }
                                }
                                break;
                        }
                    }
                }
                break;
            case 0x8a:
                if (record->_0c[0] == 0x131 && newClient <= 3 && priority > 3) {
                    newId = 0x1c4;
                    newPriority = 3;
                }
                break;
            case 0x68:
                if (newClient <= 3 && (arg0->_9d3c[1]._08[newClient] & 4) && arg0->_004c >= 2 &&
                    slotBefore == slotNow && slotBefore <= 5 && (flags & 4) && priority > 3) {
                    newId = 0x1d2;
                    newPriority = 3;
                }
                break;
            default:
                if (record->_14 > record->_16 && newClient <= 3 && priority > 3) {
                    newId = fn_8000FECC(100) < 50 ? 0x1d0 : 0x1d1;
                    newPriority = 3;
                }
                break;
        }
        previous = record;
        if (newId != 0 && fn_80023E28(arg0, newId) && fn_8001515C(arg0, newId, &out) &&
            fn_80024254(arg0, newClient) != 1) {
            id = newId;
            ratio = 1.0f;
            priority = newPriority;
            client = newClient;
            index = i;
            if (record->_18 != 0 && record->_14 > record->_16) {
                switch (newId) {
                    case 0x1bc:
                    case 0x1bd:
                    case 0x1be:
                    case 0x1bf:
                    case 0x1c0:
                    case 0x1c1:
                    case 0x1d0:
                    case 0x1d1: ratio = (f32)record->_16 / (f32)record->_18; break;
                }
            }
            if (newPriority == 1) {
                break;
            }
        }
    }
    if (id != 0) {
        int ratioId;
        s16 species = client <= 3 ? arg0->_9d3c[1]._10[client] : 0;
        if (fn_800210FC(arg0, id, 0xff, client, fn_80035EA8(turnEnd), species, index, 0) == 1) {
            arg0->_2812 = id;
            if (id == 0x1d2) {
                fn_800241A8(arg0, id, 0);
            }
        } else if (fn_8000FECC(100) < 50) {
            arg0->_2812 = 0;
        }
        ratioId = 0;
        if (ratio < 0.2f) {
            ratioId = 0x1d3;
        } else if (ratio < 0.25f) {
            ratioId = 0x1d4;
        }
        if (ratioId != 0 && fn_800150E0(arg0, ratioId, &out) == 1 &&
            fn_800210FC(arg0, ratioId, 0xff, client, fn_80035EA8(turnEnd), species, index, 1) == 1) {
            fn_800241A8(arg0, ratioId, 0);
        }
    }
}

// TODO Name: queues the message (0x9D to 0xB4) of a Pokemon that faints at the end of the turn ("Turn End FightInfo");
// called by fn_8001FC94
// TODO Does not match yet: the address of record and the record table swap registers r5 and r6.
void fn_8002062C(Unk8063E970 *arg0) {
    char *str = lbl_80405FC0;
    Unk8000EC58 *previous, *cause;
    Unk80035CB0 *turnEnd = arg0->_9d3c[1]._00;
    int i;
    if (turnEnd == NULL) {
        return;
    }
    if (fn_80035EA8(turnEnd) != 0x1001) {
        fn_8000C52C(str + 0x2349, fn_80035EA8(turnEnd));
        return;
    }
    int count = arg0->_9d3c[1]._05;
    int id = 0;
    u8 client = 0xff;
    u8 index = 0xff;
    for (i = count - 1; i > 0; i--) {
        index = i;
        Unk8000EC58 *record = &turnEnd->_96c[i];
        client = record->_00;
        if (client > 3) {
            continue;
        }
        u16 oldFlags = arg0->_9d74[1]._08[client];
        u8 oldSlot = arg0->_9d74[1]._18[client];
        u8 slot = arg0->_9d3c[1]._18[client];
        switch (record->_04) {
            case 0x64:
                if (id == 0) {
                    previous = &turnEnd->_96c[i - 1];
                    if (client == previous->_00) {
                        switch (previous->_04) {
                            case 2:
                                if (previous->_14 != 0 && previous->_16 == 0) {
                                    if (arg0->_004c >= 2 && oldSlot == slot && oldSlot <= 5 && (oldFlags & 1)) {
                                        id = 0xa4;
                                    } else {
                                        id = 0xa3;
                                    }
                                }
                                break;
                            case 3:
                                if (previous->_14 != 0 && previous->_16 == 0) {
                                    if (arg0->_004c >= 2 && oldSlot == slot && oldSlot <= 5 && (oldFlags & 2)) {
                                        id = 0xa6;
                                    } else {
                                        id = 0xa5;
                                    }
                                }
                                break;
                            case 0x21:
                                if (previous->_14 != 0 && previous->_16 == 0) {
                                    id = 0xaa;
                                }
                                break;
                            case 0x22:
                                if (previous->_14 != 0 && previous->_16 == 0) {
                                    id = 0xab;
                                }
                                break;
                            case 0x23:
                                if (previous->_14 != 0 && previous->_16 == 0) {
                                    id = 0xac;
                                }
                                break;
                            case 0x25:
                                if (previous->_14 != 0 && previous->_16 == 0) {
                                    id = 0xad;
                                }
                                break;
                            case 0x26:
                                if (previous->_14 != 0 && previous->_16 == 0) {
                                    id = 0xae;
                                }
                                break;
                            case 0x27:
                                if (previous->_14 != 0 && previous->_16 == 0) {
                                    id = 0xaf;
                                }
                                break;
                            case 0x24:
                                if (previous->_14 != 0 && previous->_16 == 0) {
                                    id = 0xb0;
                                }
                                break;
                            case 0x85:
                                if (previous->_14 != 0 && previous->_16 == 0) {
                                    id = 0xb2;
                                }
                                break;
                            case 0x8c:
                                if (previous->_14 != 0 && previous->_16 == 0) {
                                    id = 0xb3;
                                }
                                break;
                            case 0x87: id = 0x9d; break;
                        }
                        u8 found = 0;
                        if (id == 0) {
                            for (int j = 0; j < 2; j++) {
                                int message = previous->_0c[j];
                                switch (message) {
                                    case 0x11d:
                                    case 0x442:
                                    case 0x448:
                                        for (int k = i - 2; k >= 0; k--) {
                                            cause = &turnEnd->_96c[k];
                                            if (cause->_04 == 0x15) {
                                                id = 0x9f;
                                                break;
                                            }
                                            if (cause->_04 == 0x14) {
                                                id = 0xa0;
                                                break;
                                            }
                                            if (cause->_04 == 0x16) {
                                                switch (message) {
                                                    case 0x442: id = 0xa1; break;
                                                    case 0x448: id = 0xa2; break;
                                                }
                                            } else {
                                                int weather = 1;
                                                for (int m = 0; m < 2; m++) {
                                                    switch (cause->_0c[m]) {
                                                        case 0:
                                                        case 0x11d:
                                                        case 0x442:
                                                        case 0x448: break;
                                                        case 0x1e:
                                                            i = k + 1;
                                                            found = 1;
                                                            weather = 0;
                                                            break;
                                                        default: weather = 0; break;
                                                    }
                                                }
                                                if (weather == 0) {
                                                    fn_8000C52C(str + 0x240c);
                                                    break;
                                                }
                                            }
                                        }
                                        break;
                                    case 0x19e: id = 0xa7; break;
                                    case 0x1a8: id = 0xa8; break;
                                    case 0x461: id = 0xa9; break;
                                    case 0:     break;
                                }
                            }
                        }
                        if (found != 1 && id == 0) {
                            id = 0xb4;
                        }
                    } else {
                        for (int j = 0; j < 2; j++) {
                            switch (previous->_0c[j]) {
                                case 0x128: id = 0xb1; break;
                                case 0:     break;
                            }
                        }
                    }
                }
                break;
            default:
                if (record->_14 != 0 && record->_16 == 0) {
                    fn_8000C52C(str + 0x2439);
                    id = 0xb4;
                }
                break;
        }
        if (id != 0) {
            break;
        }
    }
    if (id != 0) {
        if (id == 0x9d) {
            client = 0xff;
            if (count >= 2 && turnEnd->_96c[0]._04 == 0x87 && turnEnd->_96c[1]._04 == 0x64) {
                client = turnEnd->_96c[1]._00;
                index = 1;
                id = 0x9e;
            }
        }
        fn_800210FC(arg0, id, 0xff, client, fn_80035EA8(turnEnd), 0xff, index, 0);
    }
}

// TODO Stops the queued messages and clears the queue.
void fn_80020BF8(Unk8063E970 *p) {
    u32 r;
    int i;
    if (p->_1070._00 > 0) {
        u32 v = fn_80256890(&p->_1070, 0);
        if (v >= 0x76b && v <= 0x110b) {
            u32 d = v - 0x76b;
            r = d % 5;
            fn_8000C52C(lbl_80408422, d / 5 + 1, r + 1);
            if (r == 2) {
                fn_80015234(p, 0);
            }
        }
    }
    if (p->_2669 < p->_1170) {
        s16 a = lbl_8063E988->fn_8039394C(p->_1174[p->_2669]);
        s8 b = lbl_8063E988->fn_80393918(p->_1174[p->_2669]);
        fn_8000C52C(lbl_8040844A, p->_2669, b, a, p->_1174[p->_2669]);
    }
    for (i = 0; i < 0x14; i++) {
        fn_802567E8(&p->_1268[i]);
    }
    fn_80254AD0(fn_802544D0(), 2);
    p->_1170 = 0;
    p->_1264 = 0;
    p->_2668 = -1;
    p->_2669 = 0;
    p->_266c = 0;
}

// TODO Waits for the current queued message, then clears the queue.
void fn_80020D44(Unk8063E970 *p) {
    int i;
    if (p->_1170 != 0) {
        if (p->_2669 < p->_1170) {
            i = 0;
            while (fn_80256E24(&p->_1268[p->_2669]) == 1) {
                if (fn_80009838() != 1) {
                    if (!(i++ < (int)(lbl_80640688 + lbl_80640690 * lbl_8063D988))) {
                        fn_8000C52C(lbl_804072A2);
                        break;
                    }
                }
                GSthreadManager::sInstance->sleepCurrentThread();
                fn_8000CD70(p);
            }
        }
        fn_80020BF8(p);
    }
}

// TODO Plays the queued messages that have not started yet.
void fn_80020E34(Unk8063E970 *p) {
    int i;
    if (p->_1170) {
        for (i = 0; i < p->_1170; i++) {
            if (!(p->_1264 & (1 << i))) {
                fn_80020EB8(p, i);
            }
        }
        fn_8000C52C(lbl_8040848E);
    }
}

// TODO Plays queued message k.
// TODO Does not match yet: the target computes the addresses indexed by k again at each use (0x214 bytes instead of
// 0x1FC).
void fn_80020EB8(Unk8063E970 *p, int k) {
    int buf1[4];
    int buf2[4];
    u8 n;
    int i;
    n = fn_80024AEC(p->_1174[k]);
    for (i = 0; i < n; i++) {
        s16 id = fn_80024A70(p->_1174[k], i);
        buf1[i] = fn_8000BC78(id);
        buf2[i] = fn_8000BCA4(id);
        if (buf1[i] >= 0x4a38) {
            fn_800213D0(p, buf1[i], p->_1214[k], &buf1[i], &buf2[i]);
        }
    }
    if (p->_1268[k]._00) {
        fn_8000C52C(lbl_804084BD);
    }
    fn_802565C0(&p->_1268[k], n, 0, 0, -1, 0);
    for (i = 0; i < n; i++) {
        int v;
        int skip;
        fn_80256850(&p->_1268[k], i, buf1[i], 0);
        v = buf2[i];
        switch (v) {
            case 0:
            case 1:
            case 0x657:
            case 0xac0:
            case 0x1116:
            case 0x157f: skip = 1; break;
            default:     skip = 0; break;
        }
        if (!skip && v != -1) {
            if (fn_80254A30(fn_802544D0(), v, 2, 0xC000) == 0) {
                fn_802567E8(&p->_1268[k]);
                break;
            }
            GSthreadManager::sInstance->sleepCurrentThread();
            fn_8000CD70(p);
        }
    }
    p->_1264 |= 1 << k;
}

// TODO Plays queued message n when it is the last one.
void fn_800210CC(Unk8063E970 *p, int n) {
    int c = p->_1170;
    if (c <= 0) {
        fn_8000C52C(lbl_804084E6);
        return;
    }
    if (n + 1 == c) {
        fn_80020EB8(p, n);
    }
}

// TODO Queues message id with its parameters; returns 1 when queued.
u32 fn_800210FC(Unk8063E970 *m, int id, u8 a, u8 b, u16 w, s16 v, u8 e, u32 flag) {
    Unk8063E970 *bp = m;
    int local;
    if (id == 0) {
        return 0;
    }
    if (id >= 0x26a) {
        return 0;
    }
    if (m->_1170 >= 20) {
        return 0;
    }
    if (m->_1070._00 && (u32)fn_800241D4(m, id) == 1) {
        return 0;
    }
    if (flag == 1) {
        if ((id >= 0x72 && id <= 0x9c) || (id >= 0x9d && id <= 0xb4)) {
            int c = m->_1170;
            if (c >= 1) {
                switch (id) {
                    case 0x73:
                    case 0x7c:
                    case 0x7d:
                    case 0x81:
                    case 0x93: {
                        int i;
                        for (i = 0; i < c - 1; i++) {
                            if (id == m->_1174[i]) {
                                if (id != 0x73) {
                                    s16 s1 = lbl_8063E988->fn_8039394C(id);
                                    fn_8000C52C(lbl_80408508, (s8)lbl_8063E988->fn_80393918(id), s1, id);
                                }
                                return 0;
                            }
                        }
                        break;
                    }
                }
            }
        } else {
            int c;
            if (!fn_80023E28(m, id)) {
                return 0;
            }
            if (!fn_8001515C(m, id, &local)) {
                return 0;
            }
            c = m->_1170;
            if (c >= 1 && id == m->_1174[c - 1]) {
                return 0;
            }
            if (b <= 3) {
                Unk8000CC84 *x = bp->_9d2c[b];
                Unk8000CC84 *y = bp->_9bb8[b];
                if (x && y && x->_54 == id && x->_30 == y->_30 && x->_30 <= 5) {
                    return 0;
                }
            }
        }
    }
    m->_1174[m->_1170] = id;
    m->_11c4[m->_1170] = a;
    m->_11d8[m->_1170] = b;
    m->_11ec[m->_1170] = w;
    m->_1214[m->_1170] = v;
    m->_123c[m->_1170] = lbl_8063E988->fn_803939B4(id);
    m->_1250[m->_1170] = e;
    m->_1170++;
    if (a < 4) {
        bp->_9a58[a]._54 = id;
    }
    return 1;
}

// TODO Name: gives the sound pair (arg3, arg4) of the variable commentary sound arg1 (0x4A43 to 0x4A5A), like
// fn_80015968; called by fn_80020EB8
void fn_800213D0(void *arg0, int arg1, int arg2, int *arg3, int *arg4) {
    char *str = lbl_80405FC0;
    int id;
    *arg3 = 0;
    switch (arg1) {
        case 0x4a43:
            if (arg2 >= 1 && arg2 <= 0x1ed) {
                *arg3 = (s16)fn_80024C88(arg2, 0);
                *arg4 = (s16)fn_80024D04(arg2, 0);
                if (*arg3 == 0) {
                    fn_8000C52C(str + 0x257f, arg2);
                }
            } else {
                fn_8000C52C(str + 0x25b4, arg2);
            }
            break;
        case 0x4a44:
            if (arg2 >= 1 && arg2 <= 0x1ed) {
                *arg3 = (s16)fn_80024C88(arg2, 1);
                *arg4 = (s16)fn_80024D04(arg2, 1);
                if (*arg3 == 0) {
                    fn_8000C52C(str + 0x25d6, arg2);
                }
            } else {
                fn_8000C52C(str + 0x25b4, arg2);
            }
            break;
        case 0x4a45:
            if (arg2 >= 1 && arg2 <= 0x1ed) {
                *arg3 = (s16)fn_80024C88(arg2, 2);
                *arg4 = (s16)fn_80024D04(arg2, 2);
                if (*arg3 == 0) {
                    fn_8000C52C(str + 0x260b, arg2);
                }
            } else {
                fn_8000C52C(str + 0x25b4, arg2);
            }
            break;
        case 0x4a46:
            if (arg2 >= 1 && arg2 <= 0x1ed) {
                *arg3 = (s16)fn_80024C88(arg2, 3);
                *arg4 = (s16)fn_80024D04(arg2, 3);
                if (*arg3 == 0) {
                    fn_8000C52C(str + 0x2640, arg2);
                }
            } else {
                fn_8000C52C(str + 0x25b4, arg2);
            }
            break;
        case 0x4a47:
            if (arg2 >= 1 && arg2 <= 0x1ed) {
                *arg3 = (s16)fn_80024C88(arg2, 4);
                *arg4 = (s16)fn_80024D04(arg2, 4);
                if (*arg3 == 0) {
                    fn_8000C52C(str + 0x2675, arg2);
                }
            } else {
                fn_8000C52C(str + 0x25b4, arg2);
            }
            break;
        case 0x4a4d:
            *arg3 = lbl_8063E9A0->fn_80394CB4(arg2, lbl_8063E980);
            *arg4 = lbl_8063E9A0->fn_80394D08(arg2, lbl_8063E980);
            break;
        case 0x4a57:
            id = (s16)(arg2 == 0 ? fn_80024960(0x54) : fn_80024960(0x55));
            *arg3 = fn_8000BC78(id);
            *arg4 = fn_8000BCA4(id);
            break;
        case 0x4a58:
            id = (s16)(arg2 == 0 ? fn_80024960(0x56) : fn_80024960(0x57));
            *arg3 = fn_8000BC78(id);
            *arg4 = fn_8000BCA4(id);
            break;
        case 0x4a59:
            id = (s16)(arg2 == 0 ? fn_80024960(0x58) : fn_80024960(0x59));
            *arg3 = fn_8000BC78(id);
            *arg4 = fn_8000BCA4(id);
            break;
        case 0x4a5a:
            id = (s16)(arg2 == 0 ? fn_80024960(0x5a) : fn_80024960(0x5b));
            *arg3 = fn_8000BC78(id);
            *arg4 = fn_8000BCA4(id);
            break;
        default: fn_8000C52C(str + 0x26aa); break;
    }
    if (*arg3 == 0) {
        id = (s16)fn_80024960(0x5c);
        *arg3 = fn_8000BC78(id);
        *arg4 = fn_8000BCA4(id);
    }
}

// TODO Calls handler idx of lbl_804086FC with arg.
void fn_800217CC(Unk8063E970 *p, int idx, u32 arg) {
    if (p->_0000) {
        p->_9dbd++;
        (p->*lbl_804086FC[idx])(arg);
        p->_9dbd--;
    }
}

// TODO Waits up to 30 frames for the step to start.
void fn_8002183C(Unk8063E970 *p) {
    int i;
    if (p->_004c != fn_8016FA3C() || p->_0054 < 2) {
        for (i = 0; i < 0x1e; i++) {
            if (p->_004c == fn_8016FA3C() && p->_0054 >= 2) {
                break;
            }
            GSthreadManager::sInstance->sleepCurrentThread();
        }
        fn_8000C52C(lbl_80408750, i + 1);
        if (i == 0x1e) {
            fn_8000C52C(lbl_80408786);
        }
    }
}

// TODO Waits up to 30 frames for the 0x54 state to reach 4.
void fn_800218E8(Unk8063E970 *p) {
    int i;
    if (p->_0054 < 4) {
        for (i = 0; i < 0x1e; i++) {
            if (p->_0054 >= 4) {
                break;
            }
            GSthreadManager::sInstance->sleepCurrentThread();
        }
        fn_8000C52C(lbl_804087B6, i + 1);
        if (i == 0x1e) {
            fn_8000C52C(lbl_804087EB);
        }
    }
}

// TODO Handles the current event, or starts a new step.
void fn_80021974(Unk8063E970 *bp) {
    Unk80035CB0 *x = fn_80035D9C();
    if (fn_80035EA8(x) == 0x1000) {
        fn_8000EC58(bp, x);
    } else if (fn_80035EA8(x) == 0x1001) {
        fn_8000EC58(bp, x);
    } else if (bp->_004c != fn_8016FA3C()) {
        bp->_0054 = 1;
        bp->_9de0 = bp->_9ddc;
    }
}

// TODO Name: runs before each commentary script ("PreScriptRun" at lbl_80405FC0 + 0x285F)
void fn_80021A0C(Unk8063E970 *arg0) {
    char *str = lbl_80405FC0;
    Unk80035CB0 *second;
    Unk80035CB0 *first = fn_80035D9C();
    second = fn_80035D9C();
    fn_8000C52C(str + 0x285f, fn_80035ED8(second), fn_80035EA8(first));
    Unk80035CB0 *current = fn_80035D9C();
    arg0->_106c = 0;
    arg0->_106f = 0xff;
    u16 move = fn_80035EA8(current);
    if (move != 0x1000) {
        fn_8002183C(arg0);
        if (arg0->_0054 < 2) {
            fn_8000C52C(str + 0x289f);
        } else if (arg0->_0054 == 2) {
            if (arg0->_1170 > 0) {
                arg0->_0054 = 3;
            } else {
                arg0->_0054 = 4;
            }
        }
        arg0->_9db0 = 0;
        arg0->_9db1 = 0;
        arg0->_9db2 = 0;
        arg0->_9daf = fn_80035ED8(current);
        if (move != 0x1000 && move != 0x1001 && arg0->_1170 > 0) {
            s8 i;
            for (i = (u8)arg0->_2668 + 1; i < arg0->_1170; i++) {
                if (arg0->_123c[i] == 0x1e && arg0->_11d8[i] == fn_80035ED8(current) &&
                    arg0->_11ec[i] == fn_80035EA8(current)) {
                    fn_8000C52C(str + 0x28d0, i);
                    arg0->_2668 = i;
                }
            }
        }
    }
}

// TODO Copies the incoming packet and queues the requests it carries.
void fn_80021BA8(Unk8063E970 *bp, int x) {
    u32 len;
    u8 *data;
    int off;
    if (bp->_0050 > fn_8016FA3C()) {
        return;
    }
    data = fn_8016F3FC(&len);
    if (len == 0) {
        return;
    }
    Unk8000D780 lock(&bp->_9de4);
    bp->_9ddc++;
    bp->_005d = x >> 28;
    bp->_0060 = x & 0x0FFFFFFF;
    off = bp->_0064 - 4;
    bp->_0064 = len;
    memcpy(bp->_0068, data, len + 2);
    if (bp->_0054 == 4) {
        if ((u32)len >= (u32)(off + 8) && data[off] == 0x15) {
            fn_8000D818(bp, 5, off, bp->_9ddc);
            fn_800218E8(bp);
        } else if (data[0] == 0x18) {
            int r = fn_800242D0(bp, 4, 0);
            if (r > 0) {
                u8 sl = data[1];
                int r2;
                if (sl <= 3) {
                    bp->_2890[sl] = 0;
                    bp->_2898[sl] = 0xff;
                    bp->_289c[sl] = 0;
                    bp->_28a0[sl] = 0;
                    bp->_28b0[sl] = 0;
                    bp->_28b4[sl] = 0;
                    bp->_28b8[sl] = 0;
                    bp->_28bc[sl] = 0;
                }
                r2 = fn_800242D0(bp, 3, 0);
                if ((u32)r2 == (u32)(r + 4)) {
                    fn_8000D818(bp, 6, r2, bp->_9ddc);
                    fn_800218E8(bp);
                }
            }
        }
    } else if (bp->_0054 == 3) {
        fn_8000C52C(lbl_804088C5);
    }
}

// TODO Catches the 0x4C step up and starts a new step.
void fn_80021D78(Unk8063E970 *p) {
    if (p->_004c < p->_0050) {
        fn_8000C52C(lbl_804088F0);
        p->_004c = p->_0050;
    }
    fn_8000E06C(p);
}

// TODO Calls fn_8000EAE0 with the fields of x.
void fn_80021DD0(Unk8063E970 *p, u32 x) {
    fn_8000EAE0(p, (x >> 16) & 3, x & 0xFFFF);
}

// TODO Queues request 7 with x and waits for the queue to empty.
void fn_80021DE0(Unk8063E970 *p, u32 x) {
    fn_8000D818(p, 7, x, 0);
    while ((int)fn_8000D734(p) > 0) {
        GSthreadManager::sInstance->sleepCurrentThread();
    }
}

// TODO Stores the low half of x in 0x48 when fn_8005F198 allows it.
void fn_80021E34(Unk8063E970 *p, u32 x) {
    if (fn_8011C974()->_001b == 1) {
        u8 r = fn_8005F198();
        if (r != 0 && r != 2 && r != 0xff) {
            fn_8000C52C(lbl_8040662D, r);
        }
        if (r <= 3 && r == 0) {
            p->_0048 = (u16)x;
        }
    }
}

// TODO Calls handler idx of lbl_80408914 with arg.
void fn_80021EC4(Unk8063E970 *p, int idx, u32 arg) {
    if (p->_0000) {
        p->_9dbc++;
        (p->*lbl_80408914[idx])(arg);
        p->_9dbc--;
    }
}

// TODO Handles notification k.
void fn_80021F34(Unk8063E970 *bp, int k) {
    fn_8000C52C(lbl_804089BC, k);
    switch (k) {
        case 1:
            if (bp->_9dae == 0) {
                fn_8000D818(bp, 4, 0, 0);
                int value = fn_8000BCB0(0);
                fn_8000C52C(lbl_804089EA, (u8)value == 0 ? lbl_8063D330 : lbl_8063D335);
            }
            bp->_9dae++;
            break;
        case 0: break;
    }
}

// TODO Marks the queued messages that match the current event.
// TODO Does not match yet: the object of the loop and the address of entry i swap registers r28 and r29.
void fn_80021FE8(Unk8063E970 *p) {
    Unk80035CB0 *b;
    Unk80035CB0 *a = fn_80035D9C();
    b = fn_80035D9C();
    fn_8000C52C(lbl_80408A04, fn_80035ED8(b), fn_80035EA8(a));
    if (p->_1170 > 0) {
        Unk80035CB0 *q = fn_80035D9C();
        if (q) {
            s8 i;
            for (i = (u8)p->_2668 + 1; i < p->_1170; i++) {
                if (p->_123c[i] == 0x1f && p->_11d8[i] == fn_80035ED8(q) && p->_11ec[i] == fn_80035EA8(q)) {
                    fn_8000C52C(lbl_80408890, i);
                    p->_2668 = i;
                }
            }
        }
    }
}

// TODO Handles message msg.
// TODO Does not match yet: a and v swap registers r29 and r27.
void fn_800220F0(Unk8063E970 *p, u32 m) {
    u32 b = ((Unk800220F0 *)&m)->b31_28;
    u32 v = m & 0xFFFF;
    u32 k = (m >> 16) & 0xFF;
    u32 a = (m >> 24) & 0xF;
    fn_8000C52C(lbl_80408A51, m >> 28, a, k, v);
    switch (k) {
        case 2:
            if (p->_1070._00 == 0) {
                int s = b & 1;
                int e = 0;
                switch (++p->_28d4[s]) {
                    case 1:
                        if (p->_28d4[!s] == 0) {
                            e = !p->_004c ? 0xb6 : 0xb7;
                        } else {
                            e = 0xba;
                        }
                        break;
                    case 2: e = 0xb9; break;
                }
                if (e) {
                    fn_8000D818(p, 2, e, s);
                }
            }
            break;
        case 3:
            p->_28d0 = 1;
            if (p->_28cf != 0xff) {
                p->_28cf++;
            }
            if (p->_1070._00 == 0) {
                int flag = 0;
                if (p->_28cf == 1) {
                    Unk80035CB0 *x = fn_80035D9C();
                    u8 r;
                    if (!x) {
                        return;
                    }
                    r = fn_80036E6C(x, a, 0);
                    if (r <= 5) {
                        if (p->_2860[b][r] & 0xF8) {
                            flag = 1;
                        } else if (p->_2878[b][r] < 0x21 && p->_2878[b][r] != 0) {
                            flag = 1;
                        }
                    }
                }
                fn_8000D818(p, 3, v, flag);
            }
            break;
    }
}

// TODO Name: marks the queued commentary messages that follow the move of the current client; the "Miss" print and
// the TPC_MENU_SHOW_FIGHTINFO_MES string (lbl_80405FC0 + 0x2B29) cover the miss case
// TODO Does not match yet: arg0, arg1, the three loop indices and the entry address take other registers (the target
// reuses the register of arg1 for the second and third indices).
void fn_800222A0(Unk8063E970 *arg0, int arg1) {
    char *str = lbl_80405FC0;
    Unk80035CB0Sub *sub;
    Unk80035CB0 *current = fn_80035D9C();
    if (current == NULL) {
        return;
    }
    sub = current->_970;
    if (arg0->_1170 <= 0) {
        return;
    }
    switch (sub->_06) {
        case 0:
            for (s8 i = arg0->_2668 + 1; i < arg0->_1170; i++) {
                if (arg0->_123c[i] == 0x39 && sub->_0A == arg1) {
                    u8 found;
                    switch (sub->_10) {
                        case 0xd3:
                        case 0xd6:
                        case 0xd9:
                        case 0xdc:
                        case 0xdf:
                        case 0xe2:
                        case 0xe5:
                        case 0xe8:
                        case 0x43a: found = 1; break;
                        default:    found = 0; break;
                    }
                    if (found == 1 && arg0->_11d8[i] == fn_80035ED8(current) &&
                        arg0->_11ec[i] == fn_80035EA8(current)) {
                        fn_8000C52C(str + 0x28d0, i);
                        arg0->_2668 = i;
                    }
                }
            }
            break;
        case 2:
            if (fn_800360D0(current) == 1) {
                switch (current->_970->_2c[0]._20) {
                    case 0x23e:
                        for (s8 i = arg0->_2668 + 1; i < arg0->_1170; i++) {
                            if (arg0->_123c[i] == 0x25 && arg0->_11d8[i] == fn_80035ED8(current) &&
                                arg0->_11ec[i] == fn_80035EA8(current)) {
                                fn_8000C52C(str + 0x2af9, i);
                                arg0->_2668 = i;
                            }
                        }
                        break;
                }
            }
            break;
        case 3:
            fn_8000C52C(str + 0x2b29);
            for (s8 i = arg0->_2668 + 1; i < arg0->_1170; i++) {
                if (arg0->_123c[i] == 0x1e && arg0->_11d8[i] == fn_80035ED8(current) &&
                    arg0->_11ec[i] == fn_80035EA8(current)) {
                    fn_8000C52C(str + 0x28d0, i);
                    arg0->_2668 = i;
                }
            }
            break;
    }
}

// TODO Name: handles commentary event TPC_JIKKYO_WAZA_START (string at lbl_80408B2E) with count arg1
void fn_8002255C(Unk8063E970 *arg0, int arg1) {
    Unk80035CB0 *second;
    Unk80035CB0 *first = fn_80035D9C();
    second = fn_80035D9C();
    fn_8000C52C(lbl_80408B2E, fn_80035ED8(second), fn_80035EA8(first), arg1);
    if (arg1 != 0) {
        if (arg1 == 1) {
            if (arg0->_1170 != 0) {
                Unk80035CB0 *current = fn_80035D9C();
                if (current) {
                    s8 i;
                    for (i = (u8)arg0->_2668 + 1; i < arg0->_1170; i++) {
                        if (arg0->_123c[i] == 0x23 && arg0->_11d8[i] == fn_80035ED8(current) &&
                            arg0->_11ec[i] == fn_80035EA8(current)) {
                            fn_8000C52C(lbl_80408890, i);
                            arg0->_2668 = i;
                        }
                    }
                }
            }
        }
    }
}

// TODO Name: handles commentary event TPC_JIKKYO_DAMAGE (lbl_80405FC0 + 0x2BBF) for damage count _9db0
// TODO Does not match yet: the second object of the opening print takes r27 instead of r30.
void fn_8002267C(Unk8063E970 *arg0) {
    char *str = lbl_80405FC0;
    Unk80035CB0 *second;
    Unk80035CB0 *first = fn_80035D9C();
    second = fn_80035D9C();
    fn_8000C52C(str + 0x2bbf, arg0->_9db0, fn_80035ED8(second), fn_80035EA8(first));
    arg0->_9db0++;
    if (arg0->_1170 == 0) {
        return;
    }
    Unk80035CB0 *current = fn_80035D9C();
    if (current == NULL) {
        return;
    }
    if (arg0->_9db0 == 0 || arg0->_9db0 > fn_800360D0(current)) {
        if (fn_80035EA8(current) != 0xfb) {
            fn_8000C52C(str + 0x2c08, arg0->_9db0, fn_800360D0(current), fn_80035EA8(current));
            return;
        }
    }
    for (s8 i = arg0->_2668 + 1; i < arg0->_1170; i++) {
        if (arg0->_11d8[i] == fn_80035ED8(current) && arg0->_11ec[i] == fn_80035EA8(current)) {
            switch (arg0->_123c[i]) {
                case 0x22:
                    if (arg0->_9db0 == 1) {
                        fn_8000C52C(str + 0x2c55, i);
                        arg0->_2668 = i;
                    }
                    break;
                case 0x23:
                    if (arg0->_9db0 == 2) {
                        fn_8000C52C(str + 0x2c55, i);
                        arg0->_2668 = i;
                    }
                    break;
                case 0x24:
                    if (arg0->_9db0 == fn_800360D0(current)) {
                        fn_8000C52C(str + 0x2c55, i);
                        arg0->_2668 = i;
                    }
                    break;
                case 0x25: {
                    u8 actClient = fn_80035ED8(current);
                    Unk8002267C *entry = &current->_970->_2c[arg0->_9db0 - 1];
                    if (entry->_00 <= 3 && actClient == entry->_00) {
                        fn_8000C52C(str + 0x2c55, i);
                        arg0->_2668 = i;
                    }
                    break;
                }
                case 0x26: {
                    u8 actClient = fn_80035ED8(current);
                    Unk8002267C *entry = &current->_970->_2c[arg0->_9db0 - 1];
                    if (entry->_00 <= 3 && actClient != entry->_00 && !((actClient + entry->_00) & 1)) {
                        fn_8000C52C(str + 0x2c55, i);
                        arg0->_2668 = i;
                    }
                    break;
                }
            }
        }
    }
}

// TODO Name: handles commentary event TPC_JIKKYO_HINSHI (string at lbl_80408C47)
void fn_80022938(Unk8063E970 *arg0) {
    Unk80035CB0 *second;
    Unk80035CB0 *first = fn_80035D9C();
    second = fn_80035D9C();
    fn_8000C52C(lbl_80408C47, arg0->_9db1, fn_80035ED8(second), fn_80035EA8(first));
    if (arg0->_1170 != 0) {
        Unk80035CB0 *current = fn_80035D9C();
        if (current) {
            s8 i;
            u8 actClient = fn_80035ED8(current);
            u16 move = fn_80035EA8(current);
            for (i = (u8)arg0->_2668 + 1; i < arg0->_1170; i++) {
                if ((actClient == arg0->_11d8[i] && move == arg0->_11ec[i]) || move == 0x1001) {
                    switch (arg0->_123c[i]) {
                        case 0x2e:
                            fn_8000C52C(lbl_80408C90, i);
                            arg0->_2668 = i;
                            break;
                    }
                }
            }
        }
    }
}

// TODO Name: handles commentary event TPC_JIKKYO_MISS (string at lbl_80408CC2)
void fn_80022A58(Unk8063E970 *arg0) {
    Unk80035CB0 *second;
    Unk80035CB0 *first = fn_80035D9C();
    second = fn_80035D9C();
    fn_8000C52C(lbl_80408CC2, fn_80035ED8(second), fn_80035EA8(first));
    if (arg0->_1170 != 0) {
        Unk80035CB0 *current = fn_80035D9C();
        if (current) {
            s8 i;
            for (i = (u8)arg0->_2668 + 1; i < arg0->_1170; i++) {
                if (arg0->_123c[i] == 0x31 && arg0->_11d8[i] == fn_80035ED8(current) &&
                    arg0->_11ec[i] == fn_80035EA8(current)) {
                    fn_8000C52C(lbl_80408AB9, i);
                    arg0->_2668 = i;
                }
            }
        }
    }
}

// TODO Prints the current event.
void fn_80022B60() {
    fn_8000C52C(lbl_80408D04, fn_80035ED8(fn_80035D9C()));
}

// TODO Prints the current event.
void fn_80022B98() {
    fn_8000C52C(lbl_80408D3C, fn_80035ED8(fn_80035D9C()));
}

// TODO Prints the current event.
void fn_80022BD0() {
    fn_8000C52C(lbl_80408D7D, fn_80035ED8(fn_80035D9C()));
}

// TODO Prints the current event.
void fn_80022C08() {
    fn_8000C52C(lbl_80408DBE, fn_80035ED8(fn_80035D9C()));
}

// TODO Name: queues the message for entry arg1 of the effect table of fn_80035D9C, or passes the entry on to
// fn_8002347C, fn_80023790 or fn_800239DC
void fn_80022C40(Unk8063E970 *arg0, int arg1) {
    char *str = lbl_80405FC0;
    fn_8000C52C(str + 0x2e37, fn_80035ED8(fn_80035D9C()), arg1);
    Unk80035CB0 *system = fn_80035D9C();
    if (!system) {
        return;
    }
    if (arg1 >= fn_80035F68(system)) {
        fn_8000C52C(str + 0x2e7e);
        return;
    }
    Unk8000EC58 *record = &system->_96c[arg1];
    if (record->_04 == 0x64 && arg1 >= 1) {
        Unk8000EC58 *previous = &system->_96c[arg1 - 1];
        switch (previous->_04) {
            case 0x90:
            case 0x93:
                if (previous->_14 != 0 && previous->_16 == 0) {
                    fn_8000D818(arg0, 2, 0xb8, 0);
                } else {
                    fn_8000C52C(str + 0x2eb8, previous->_04, previous->_14, previous->_16);
                }
                return;
        }
    }
    if (fn_80035EA8(system) == 0x1000) {
        Unk8000EC58 *entry = &system->_96c[arg1];
        int client = fn_80035ED8(system);
        for (int j = 0; j < 2; j++) {
            switch (entry->_0c[j]) {
                case 0: break;
                case 0xb8:
                    switch (entry->_0c[j == 0]) {
                        case 0: break;
                        case 0x3ed:
                            if (fn_80023E28(arg0, 0xbc) == 1) {
                                fn_8000D818(arg0, 2, 0xbc, 0);
                                fn_800241A8(arg0, 0xbc, 0);
                                return;
                            }
                            break;
                        case 0x3ee:
                            if (fn_80023E28(arg0, 0xbd) == 1) {
                                fn_8000D818(arg0, 2, 0xbd, 0);
                                fn_800241A8(arg0, 0xbd, 0);
                                return;
                            }
                            break;
                    }
                    break;
                case 0x26b:
                    fn_80024480(arg0, system);
                    if (client <= 3 && fn_80036554(system, client, 0, 0) == 0x17e) {
                        int count = 0;
                        if (client == 0) {
                            int clients = arg0->_003d == 0 ? 2 : 4;
                            for (int i = 0; i < clients; i++) {
                                switch (fn_80036554(system, i, 0, 0)) {
                                    case 0x89:
                                    case 0xe9:
                                    case 0x118:
                                    case 0x119:
                                    case 0x11a: count++; break;
                                }
                            }
                        }
                        if (count == 0 && fn_80024688(arg0) == 1 && fn_80023E28(arg0, 0xc2) == 1) {
                            fn_8000D818(arg0, 2, 0xc2, 0);
                            fn_800241A8(arg0, 0xc2, 0);
                            return;
                        }
                    }
                    if (!(arg0->_28c0 & 3)) {
                        arg0->_28c0 = (arg0->_28c0 & 0xFFFF7F00) | 2;
                    }
                    break;
                case 0x2ba:
                    fn_80024480(arg0, system);
                    if (client <= 3 && fn_80036554(system, client, 0, 0) == 0x17f) {
                        int count = 0;
                        if (client == 0) {
                            int clients = arg0->_003d == 0 ? 2 : 4;
                            for (int i = 0; i < clients; i++) {
                                switch (fn_80036554(system, i, 0, 0)) {
                                    case 0x89:
                                    case 0xe9:
                                    case 0x118:
                                    case 0x119:
                                    case 0x11a: count++; break;
                                }
                            }
                        }
                        if (count == 0 && fn_80024688(arg0) == 1 && fn_80023E28(arg0, 0xc4) == 1) {
                            fn_8000D818(arg0, 2, 0xc4, 0);
                            fn_800241A8(arg0, 0xc4, 0);
                            return;
                        }
                    }
                    if (!(arg0->_28c0 & 0x30)) {
                        arg0->_28c0 = (arg0->_28c0 & 0xFFFF7F00) | 0x20;
                    }
                    break;
                case 0x2b7:
                    fn_80024480(arg0, system);
                    if (fn_80024688(arg0) == 1 && fn_80023E28(arg0, 0xda) == 1) {
                        fn_8000D818(arg0, 2, 0xda, 0);
                        fn_800241A8(arg0, 0xda, 0);
                        return;
                    }
                    if (!(arg0->_28c0 & 0xc)) {
                        arg0->_28c0 = (arg0->_28c0 & 0xFFFF7F00) | 8;
                    }
                    break;
                case 0x2bd:
                    fn_80024480(arg0, system);
                    if (fn_80024688(arg0) == 1 && fn_80023E28(arg0, 0xd8) == 1) {
                        fn_8000D818(arg0, 2, 0xd8, 0);
                        fn_800241A8(arg0, 0xd8, 0);
                        return;
                    }
                    if (!(arg0->_28c0 & 0xc0)) {
                        arg0->_28c0 = (arg0->_28c0 & 0xFFFF7F00) | 0x80;
                    }
                    break;
                case 0x296: {
                    u8 target = 0xff;
                    if (arg0->_003d == 0) {
                        target = entry->_00 == 0;
                    } else {
                        u8 foe0 = (entry->_00 + 1) & 3;
                        u8 foe1 = (entry->_00 + 3) & 3;
                        u8 ability0 = arg0->_289c[foe0];
                        u8 ability1 = arg0->_289c[foe1];
                        if (ability0 == 0x16 && ability1 != 0x16 && ability1 != 0x24) {
                            target = foe0;
                        } else if (ability0 != 0x16 && ability0 != 0x24 && ability1 == 0x16) {
                            target = foe1;
                        }
                    }
                    if (target <= 3) {
                        if ((arg0->_003d == 0 && arg0->_004c == 0) || arg0->_289c[target] == 0x16) {
                            if (fn_80023E28(arg0, 0xc6) == 1) {
                                u32 species = fn_80036554(system, target, 0, 0);
                                fn_8000D818(arg0, 2, 0xc6, species << 16);
                                fn_800241A8(arg0, 0xc6, 0);
                                return;
                            }
                        } else if (arg0->_003d != 1 || arg0->_004c != 0) {
                            fn_8000C52C(str + 0x2eeb);
                            fn_8000C52C(str + 0x2f17, target, arg0->_289c[target], entry->_00);
                        }
                    }
                    break;
                }
                case 0x2d1: {
                    const u8 target = entry->_00;
                    if (target <= 3 && arg0->_289c[target] == 0x3b && fn_80023E28(arg0, 0xd5) == 1) {
                        u32 species = fn_80036554(system, target, 0, 0);
                        fn_8000D818(arg0, 2, 0xd5, species << 16);
                        fn_800241A8(arg0, 0xd5, 0);
                        return;
                    }
                    break;
                }
                case 0x458: {
                    const u8 target = entry->_00;
                    if (target <= 3 && arg0->_289c[target] == 0x70 && fn_80023E28(arg0, 0xd7) == 1) {
                        u32 species = fn_80036554(system, target, 0, 0);
                        if (species == 0x1e6) {
                            fn_8000D818(arg0, 2, 0xd7, species << 16);
                            fn_800241A8(arg0, 0xd7, 0);
                            return;
                        }
                    }
                    break;
                }
            }
        }
    }
    if (arg0->_1170 != 0) {
        if (record->_04 == 0x64) {
            fn_8002347C(arg0, system, record, arg1);
        } else {
            switch (fn_80035EA8(system)) {
                case 0x1000: break;
                case 0x1001: fn_80023790(arg0, system, record, arg1); break;
                default:     fn_800239DC(arg0, system, record, arg1); break;
            }
        }
    }
}

// TODO Name: marks the queued faint commentary ("hinshi") messages that match arg1 and the client in arg2
void fn_8002347C(Unk8063E970 *arg0, Unk80035CB0 *arg1, Unk8000EC58 *arg2, u8 arg3) {
    char *str = lbl_80405FC0;
    u8 client = arg2->_00;
    arg0->_9db1++;
    arg0->_9db2 |= 1 << client;
    u16 move = fn_80035EA8(arg1);
    for (s8 i = arg0->_2668 + 1; i < arg0->_1170; i++) {
        if (move == 0x1001) {
            switch (arg0->_123c[i]) {
                case 0x2f:
                    if (arg2->_00 == arg0->_11d8[i] && i == arg0->_1170 - 1) {
                        if (arg3 == arg0->_1250[i]) {
                            fn_8000C52C(str + 0x2f4f, i);
                            arg0->_2668 = i;
                        } else {
                            fn_8000C52C(str + 0x2f8a, arg3, arg0->_1250[i]);
                        }
                    }
                    break;
            }
        } else {
            u8 actClient = fn_80035ED8(arg1);
            if (move == arg0->_11ec[i] && actClient == arg0->_11d8[i]) {
                switch (arg0->_123c[i]) {
                    case 0x27:
                        if (arg0->_9db1 == 1) {
                            fn_8000C52C(str + 0x2cd0, i);
                            arg0->_2668 = i;
                        }
                        break;
                    case 0x28:
                        if (arg0->_9db1 == 2) {
                            fn_8000C52C(str + 0x2fb3, i);
                            arg0->_2668 = i;
                        }
                        break;
                    case 0x29:
                        if ((arg2->_00 + actClient) & 1) {
                            fn_8000C52C(str + 0x2fec, i);
                            arg0->_2668 = i;
                        }
                        break;
                    case 0x2a:
                        if (arg0->_9db1 >= 2 && ((arg2->_00 + actClient) & 1) &&
                            (arg0->_9db2 & (u8)(1 << ((arg2->_00 + 2) & 3)))) {
                            fn_8000C52C(str + 0x2fec, i);
                            arg0->_2668 = i;
                        }
                        break;
                    case 0x2b:
                        if (i > 0 && i - 1 == arg0->_2668 &&
                            (arg0->_123c[i - 1] == 0x27 || arg0->_123c[i - 1] == 0x29 || arg0->_123c[i - 1] == 0x2a)) {
                            fn_8000C52C(str + 0x2fec, i);
                            arg0->_2668 = i;
                        }
                        break;
                    case 0x2c:
                        if (arg2->_00 == actClient) {
                            fn_8000C52C(str + 0x2fec, i);
                            arg0->_2668 = i;
                        }
                        break;
                    case 0x2d:
                        if (!((arg2->_00 + actClient) & 1) && arg2->_00 != actClient) {
                            fn_8000C52C(str + 0x2fec, i);
                            arg0->_2668 = i;
                        }
                        break;
                    case 0x38:
                        if (arg3 == 1) {
                            for (int j = 0; j < 2; j++) {
                                switch (arg2->_0c[j]) {
                                    case 0x31d:
                                        fn_8000C52C(str + 0x3023, i);
                                        arg0->_2668 = i;
                                        break;
                                    case 0: break;
                                }
                            }
                        }
                        break;
                }
            }
        }
    }
}

// TODO Marks the queued messages that match entry e for slot.
void fn_80023790(Unk8063E970 *m, Unk80035CB0 *unused, Unk8000EC58 *e, u8 c) {
    char *str = lbl_80405FC0;
    Unk8063E970 *mi;
    s8 i;
    for (i = m->_2668 + 1; i < m->_1170; i++) {
        if (m->_11ec[i] != 0x1001) {
            continue;
        }
        // TODO The shifted pointer keeps r29 and r30 in the order of the original.
        mi = (Unk8063E970 *)((u8 *)m + i);
        switch (mi->_123c[0]) {
            case 0x22:
                if (c == mi->_1250[0]) {
                    if (e->_14 > e->_16 && e->_00 == mi->_11d8[0]) {
                        fn_8000C52C(str + 0x30b0);
                        m->_2668 = i;
                    } else {
                        fn_8000C52C(str + 0x30eb);
                    }
                }
                break;
            case 0x20:
                if (c == mi->_1250[0]) {
                    switch (e->_04) {
                        case 0xa:
                        case 0xe:
                        case 0x89:
                            if (e->_00 == mi->_11d8[0]) {
                                fn_8000C52C(str + 0x30b0, i);
                                m->_2668 = i;
                            } else {
                                fn_8000C52C(str + 0x311f);
                            }
                            break;
                    }
                }
                break;
            case 0x1e:
                if (c == mi->_1250[0]) {
                    int j;
                    for (j = 0; j < 2; j++) {
                        switch (e->_0c[j]) {
                            case 0x2f:
                            case 0x131:
                            case 0x152:
                            case 0x26e:
                                if (e->_00 == mi->_11d8[0]) {
                                    fn_8000C52C(str + 0x3023, i);
                                    m->_2668 = i;
                                } else {
                                    fn_8000C52C(str + 0x311f);
                                }
                                break;
                            case 0: break;
                        }
                    }
                }
                break;
            case 0x34:
                if (c == mi->_1250[0] && e->_04 == 0x86) {
                    fn_8000C52C(str + 0x2f4f);
                    m->_2668 = i;
                }
                break;
            case 0x35:
                if (e->_04 == 0x87) {
                    fn_8000C52C(str + 0x2f4f);
                    m->_2668 = i;
                }
                break;
        }
    }
}

// TODO Marks the queued messages that match the values of s.
int fn_800239DC(Unk8063E970 *p, Unk80035CB0 *x, Unk8000EC58 *s, u8 y) {
    u8 a = fn_80035ED8(x);
    u16 b = fn_80035EA8(x);
    int r = 0;
    if (s->_04) {
        r = fn_80023AB0(p, s->_04, y, a, b, x);
    }
    if (!r && s->_0c[0]) {
        r = fn_80023BC0(p, s->_0c[0], y, a, b, x);
    }
    if (!r && s->_0c[1]) {
        r = fn_80023BC0(p, s->_0c[1], y, a, b, x);
    }
    return r;
}

// TODO Marks the queued messages that match k and y; returns whether k is handled.
int fn_80023AB0(Unk8063E970 *p, u16 k, u32 y, u8 a, u16 b, Unk80035CB0 *x) {
    u32 t = 0;
    s8 i;
    switch (k) {
        case 0: break;
        case 0x8e:
            if (y == 1) {
                t = 0x38;
            }
            break;
        case 0x66:
        case 0x67:
        case 0x68:
        case 0x69:
        case 0x6a:
        case 0x6b:
        case 0x6c:
        case 0x6d:
            if (y == 0) {
                t = 0x37;
            } else if (y == 1) {
                t = 0x38;
            }
            break;
    }
    if (t) {
        for (i = (u8)p->_2668 + 1; i < p->_1170; i++) {
            int j = i;
            if (t == p->_123c[j] && a == p->_11d8[j] && b == p->_11ec[j]) {
                fn_8000C52C(lbl_80408AB9);
                p->_2668 = i;
            }
        }
    }
    return t != 0;
}

// TODO Name: called by fn_800239DC; maps arg1 and arg2 to a message type and marks the queued messages of that type
// for client arg3 and move arg4, like fn_80023AB0
int fn_80023BC0(Unk8063E970 *arg0, int arg1, u32 arg2, u8 arg3, u16 arg4, Unk80035CB0 *arg5) {
    u32 type = 0;
    switch (arg1) {
        case 0x10c:
        case 0x2d0:
        case 0x31d: type = 0x25; break;
        case 0x383: type = 0x21; break;
        case 0x2f:
        case 0x3f:
        case 0x4f:
        case 0x55:
        case 0x65:
        case 0x78:
        case 0x9c:
        case 0xa2:
            if (arg2 == 0) {
                type = 0x37;
            } else if (arg2 == 1) {
                type = 0x38;
            }
            break;
        case 0xac:
        case 0x36b:
        case 0x36e:
        case 0x371:
        case 0x374:
        case 0x377:
        case 0x37a:
            if (arg2 == 1) {
                type = 0x38;
            }
            break;
        case 0x72:
        case 0x75:
        case 0x99:
        case 0x12e:
        case 0x131:
            if (arg2 == 0) {
                type = 0x37;
            }
            break;
        case 0: break;
    }

    if (type != 0) {
        for (s8 i = arg0->_2668 + 1; i < arg0->_1170; i++) {
            if (type == arg0->_123c[i] && arg3 == arg0->_11d8[i] && arg4 == arg0->_11ec[i]) {
                fn_8000C52C(lbl_80408AB9, i);
                arg0->_2668 = i;
            }
        }
    }
    return type != 0;
}

// TODO Prints the current event.
void fn_80023DF0() {
    fn_8000C52C(lbl_80409170, fn_80035ED8(fn_80035D9C()));
}

// TODO Returns whether message id can be queued.
u32 fn_80023E28(Unk8063E970 *p, int id) {
    int r;
    u8 t;
    if (id <= 0 || id >= 0x26a) {
        return 0;
    }
    t = lbl_8063E988->fn_80393980(id);
    r = 0;
    switch (t) {
        case 0: r = 1; break;
        case 0x3b:
            if ((u32)fn_80024178(p, id, 0) == 1) {
                r = 0;
            } else {
                r = 1;
            }
            break;
        case 0x3c:
            if ((u32)fn_80024178(p, id, 0) == 1 || (u32)fn_80024178(p, id, 1) == 1) {
                r = 0;
            } else {
                r = 1;
            }
            break;
        case 0x3d:
            if ((u32)fn_80024178(p, id, 0) == 1 || (u32)fn_80024178(p, id, 1) == 1 || (u32)fn_80024178(p, id, 2) == 1) {
                r = 0;
            } else {
                r = 1;
            }
            break;
        case 0x3e:
            if ((u32)fn_80024178(p, id, 0) == 1 || (u32)fn_80024178(p, id, 1) == 1 || (u32)fn_80024178(p, id, 2) == 1 ||
                (u32)fn_80024178(p, id, 3) == 1) {
                r = 0;
            } else {
                r = 1;
            }
            break;
        case 0x3f:
            if ((u32)fn_80024178(p, id, 0) == 1 || (u32)fn_80024178(p, id, 1) == 1 || (u32)fn_80024178(p, id, 2) == 1 ||
                (u32)fn_80024178(p, id, 3) == 1 || (u32)fn_80024178(p, id, 4) == 1) {
                r = 0;
            } else {
                r = 1;
            }
            break;
        case 0x40: {
            int c = p->_1170;
            r = 1;
            if (c >= 1 && id >= 0xea && id <= 0x1ba) {
                int i;
                for (i = 0; i < c; i++) {
                    if (id == p->_1174[i]) {
                        r = 0;
                        break;
                    }
                }
            }
            break;
        }
        case 0x41:
            if (id == p->_280e || id == p->_2810 || id == p->_2812) {
                r = 0;
            } else {
                r = 1;
                switch (id) {
                    case 0x1cd:
                    case 0x1ce:
                    case 0x1cf:
                        switch (p->_2812) {
                            case 0x1cd:
                            case 0x1ce:
                            case 0x1cf: r = 0; break;
                        }
                        break;
                    case 0x1d0:
                    case 0x1d1:
                        switch (p->_2812) {
                            case 0x1d0:
                            case 0x1d1: r = 0; break;
                        }
                        break;
                }
            }
            break;
        case 0x42: r = 1; break;
    }
    return r;
}

// TODO Returns bit bit of buffer idx.
bool fn_80024178(Unk8063E970 *p, int bit, int idx) {
    u8 *buf = p->_2674[idx];
    return !!(buf[bit >> 3] & (1 << (bit & 7)));
}

// TODO Sets bit bit of buffer idx.
void fn_800241A8(Unk8063E970 *p, int bit, int idx) {
    u8 *buf = p->_2674[idx];
    buf[bit >> 3] |= (1 << (bit & 7));
}

// TODO Returns whether one of the sounds of x is 0x145D to 0x1461.
int fn_800241D4(void *p, int x) {
    u32 i;
    u8 n = fn_80024AEC(x);
    for (i = 0; i < n; i++) {
        switch ((s16)fn_80024A70(x, i)) {
            case 0x145d:
            case 0x145e:
            case 0x145f:
            case 0x1460:
            case 0x1461: return 1;
        }
    }
    return 0;
}

// TODO Returns whether side k is empty or used by an entry.
u32 fn_80024254(Unk8063E970 *bp, u8 k) {
    int n;
    u8 mask;
    u8 i;
    if (bp->_2890[k] == 0) {
        return 1;
    }
    n = bp->_28dc;
    mask = 1 << k;
    for (i = 0; i < n; i++) {
        Unk8000CC84 *e = &bp->_9a58[i];
        if ((e->_16 & mask) || (e->_18 & mask)) {
            return 1;
        }
    }
    return 0;
}

// TODO Returns the offset of the first record of type key in the packet, or -1.
int fn_800242D0(Unk8063E970 *p, u8 k, u32 start) {
    char *str;
    u32 total;
    u32 pos;
    u8 *end;
    u8 *cur;
    total = p->_0064;
    str = lbl_80405FC0;
    cur = p->_0068 + start;
    end = p->_0068 + total;
    pos = start;
    while (cur < end) {
        u8 t = *cur;
        int sz;
        if (k == t) {
            return pos;
        }
        sz = 0;
        switch (t) {
            case 1:  sz = 4; break;
            case 2:  sz = 4; break;
            case 3:  sz = 4; break;
            case 4:  sz = 4; break;
            case 5:  sz = 4; break;
            case 6:  sz = 4; break;
            case 7:  sz = 8; break;
            case 8:  sz = 8; break;
            case 9:  sz = 8; break;
            case 10: sz = 8; break;
            case 11: sz = 4; break;
            case 12: sz = 8; break;
            case 13: sz = 8; break;
            case 14: sz = 8; break;
            case 15: sz = 4; break;
            case 16: sz = 8; break;
            case 17: sz = 8; break;
            case 18: sz = 8; break;
            case 19: sz = 4; break;
            case 20: sz = 4; break;
            case 21: sz = 4; break;
            case 22: sz = 4; break;
            case 23: sz = 4; break;
            case 24: sz = 4; break;
            case 25: sz = 4; break;
            case 26: sz = 4; break;
            case 30: sz = 4; break;
            default:
                fn_8000C52C(str + 0x31ea, t);
                fn_8000C52C(str + 0x1640, start, pos);
                fn_8000C52C(str + 0x165d, total);
                cur = end;
                break;
        }
        cur += sz;
        pos += sz;
    }
    return -1;
}

// TODO Counts the entries of the first step and stores the result in 0x9DB4.
void fn_80024480(Unk8063E970 *bp, Unk80035CB0 *x) {
    u8 c0, c1, c2, c3, c4;
    u8 n;
    u8 i;
    if (bp->_0050 > 0) {
        return;
    }
    if (bp->_9db5 < 4) {
        bp->_9db5++;
    }
    if (bp->_9db3 == 1) {
        return;
    }
    fn_8000C52C(lbl_80409258);
    bp->_9db3 = 1;
    c0 = 0;
    c1 = 0;
    c2 = 0;
    c3 = 0;
    c4 = 0;
    n = !fn_80035E58(x) ? 2 : 4;
    for (i = 0; i < n; i++) {
        switch (fn_8000EA70(bp, i)) {
            case 0x17e:
                if (i) {
                    bp->_9db4 = 0;
                    return;
                }
                c0++;
                break;
            case 0x17f:
                if (i) {
                    bp->_9db4 = 0;
                    return;
                }
                c1++;
                break;
            case 0x1cb:
            case 0x1cc: c3++; break;
            case 0xf8:
            case 0x1c1:
            case 0x1c2: c2++; break;
            case 0x89:
            case 0xe9:
            case 0x118:
            case 0x119:
            case 0x11a: c4++; break;
        }
    }
    {
        u8 sum = c0 + c1 + c3 + c2;
        if (sum == 0 || c4 != 0 || c0 >= 2 || c1 >= 2 || c3 >= 2 || c2 >= 2) {
            bp->_9db4 = 0;
            return;
        }
        bp->_9db4 = sum;
    }
}

// TODO Returns 0 while the 0x9DB5 count is below the 0x9DB4 count.
u32 fn_80024688(Unk8063E970 *p) {
    if (p->_0050 == 0 && p->_9db4 != 0) {
        fn_8000C52C(lbl_80409278, p->_9db5, p->_9db4);
        if (p->_9db5 < p->_9db4) {
            return 0;
        }
    }
    return 1;
}

// TODO Starts the sound of the current event; returns 1 when it is ready.
int fn_80024700() {
    Unk80035CB0 *x = fn_80035D9C();
    lbl_8063E978 = 0;
    if (fn_80035EA8(x) == 0x2d) {
        int k = fn_80035ED8(x);
        if (k >= 0 && k <= 3) {
            int n = fn_80036554(x, k, 0, 0);
            if (n >= 1 && n <= 0x1ed) {
                lbl_8063E978 = n + 0x2f;
                if ((u32)fn_8000B31C(n + 0x2f) == 1) {
                    return 1;
                }
            }
        }
    }
    fn_8000C52C(lbl_804092D6);
    return 0;
}

// TODO Plays the sound started by fn_80024700 when it matches n.
int fn_800247AC(u32 n) {
    char *str = lbl_80405FC0;
    int r;
    fn_8000C52C(str + 0x333e, fn_80035ED8(fn_80035D9C()));
    if (n < 1 || n > 0x1ed) {
        if (n != 0x259) {
            fn_8000C52C(str + 0x337c, n);
        }
        return 0;
    }
    if (lbl_8063E978 == 0) {
        fn_8000C52C(str + 0x33b9);
        return 0;
    }
    r = 0;
    if (lbl_8063E978 == n + 0x2f) {
        if (fn_8000B42C(lbl_8063E978) == 1) {
            r = fn_8000B3B4(lbl_8063E978, 0);
        } else {
            fn_8000C52C(str + 0x33dd);
            fn_8000B46C(lbl_8063E978, 0);
        }
    }
    lbl_8063E978 = 0;
    return r;
}

// TODO Starts sound n + 0x2F.
int fn_800248A0(u32 n) {
    if (n < 1 || n > 0x1ed) {
        if (n != 0x259) {
            fn_8000C52C(lbl_8040933C, n);
        }
        return 0;
    }
    return fn_8000B170(n + 0x2f, 0, lbl_80640698);
}

#pragma optimize_for_size off
#pragma dont_inline off
