#pragma once

#include <revolution/mem.h>
#include <revolution/types.h>

struct Unk80058EA0;

// size: 0x196C
struct Unk80165894 {
    /* 0x0000 */ u16 _00;
    /* 0x0002 */ u8 _02[6];
    /* 0x0008 */ u8 _unk8[0x844];
    /* 0x084C */ u32 _84C;
    /* 0x0850 */ u8 _unk850[0x4];
    /* 0x0854 */ u32 _854;
    /* 0x0858 */ u32 _858;
    /* 0x085C */ u32 _85C;
    /* 0x0860 */ s32 _860;
    /* 0x0864 */ BOOL _864;
    /* 0x0868 */ u8 _unk868[0x1014];
    /* 0x187C */ BOOL _187C;
    /* 0x1880 */ Unk80058EA0 *_1880;
    /* 0x1884 */ u8 _unk1884[0x40];
    /* 0x18C4 */ BOOL _18C4;     // whether _18C8 has been received
    /* 0x18C8 */ u8 _18C8[0xC];  // data of "pseudo:fight/battleselect"
    /* 0x18D4 */ BOOL _18D4;     // whether _18D8 has been received
    /* 0x18D8 */ u8 _18D8[0x80]; // data of "pseudo:fight/usermsg"
    /* 0x1958 */ u8 _1958[0x10]; // data of "pseudo:fight/userstat"
    /* 0x1968 */ u32 _1968;      // value of "pseudo:fight/result"
};

void fn_80165894(Unk80165894 *arg0, MEMHeapHandle heap);
BOOL fn_8016592C(Unk80165894 *arg0);
void fn_80165960(Unk80165894 *arg0);
void fn_80165A74(Unk80165894 *arg0, u16 arg1);
void fn_80165B24(Unk80165894 *arg0);
void fn_801660D8(Unk80165894 *arg0);
void fn_80166AA0(Unk80165894 *arg0);
u8 *fn_80166AAC(Unk80165894 *arg0);
u32 fn_80166AB4(Unk80165894 *arg0);
u32 fn_80166ABC(Unk80165894 *arg0);
u32 fn_80166AC4(Unk80165894 *arg0);
u32 fn_80166ACC(Unk80165894 *arg0);
void fn_80166C14(Unk80165894 *arg0, u32 arg1);
u32 fn_80166C1C(Unk80165894 *arg0);
void fn_80166C24(Unk80165894 *arg0);
void fn_80166C3C(Unk80165894 *arg0, const void *arg1);
u8 *fn_80166C78(Unk80165894 *arg0);
void fn_80166C94(Unk80165894 *arg0);
void fn_80166CAC(Unk80165894 *arg0, const void *arg1);
u8 *fn_80166CE8(Unk80165894 *arg0);
void fn_80166D14(Unk80165894 *arg0, const void *arg1);
Unk80058EA0 *fn_80166D20(Unk80165894 *arg0);
void fn_80166D3C(Unk80165894 *arg0, s32 arg1);
s32 fn_80166D44(Unk80165894 *arg0);
