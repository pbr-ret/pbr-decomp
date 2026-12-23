#pragma once

#include <revolution/mem.h>
#include <revolution/types.h>

struct Unk80058EA0;
struct Unk80165894;

// Address of a player's console.
// size: 0x6
struct Unk801639A0 {
    void clear() {
        _0[0] = 0;
        _0[1] = 0;
        _0[2] = 0;
        _0[3] = 0;
        _0[4] = 0;
        _0[5] = 0;
    }

    BOOL isClear() const {
        if (_0[5] != 0 || _0[4] != 0 || _0[3] != 0 || _0[2] != 0 || _0[1] != 0 || _0[0] != 0) {
            return FALSE;
        }
        return TRUE;
    }

    BOOL differs(const Unk801639A0 *other) const {
        if (_0[5] != other->_0[5] || _0[4] != other->_0[4] || _0[3] != other->_0[3] || _0[2] != other->_0[2] ||
            _0[1] != other->_0[1] || _0[0] != other->_0[0]) {
            return TRUE;
        }
        return FALSE;
    }

    /* 0x0 */ u8 _0[6];
};

void fn_80163674();
void fn_80163764();
BOOL fn_80163794();
BOOL fn_801638B4();
u16 fn_801639A0(u16 arg0, Unk801639A0 *arg1);
void fn_80163AA4(u32 arg0);
s32 fn_80163AFC(s32 arg0);
s32 fn_80163B30(u16 arg0);
void fn_80163B7C(MEMHeapHandle heap);
void fn_80163C10();
void fn_80163C74(BOOL arg0);
s32 fn_80163CB4(Unk80058EA0 *arg0);
s32 fn_80163DC4(s32 arg0);
s32 fn_80163E70();
void fn_80163E78();
void fn_8016408C();
s32 fn_801640FC(u16 arg0, u16 arg1, const char *name, void *data, s32 size, u16 arg5);
s32 fn_801641C4();
BOOL fn_8016429C(u16 arg0);
BOOL fn_801643C4(u16 arg0);
void fn_801644EC();
void fn_8016450C();
void fn_80164518();
s32 fn_80164794(s32 arg0, const char *name, void *data, s32 size);
s32 fn_80164824(s32 arg0, const char *name, void *data, s32 size);
s32 fn_8016482C(s32 arg0, const char *name, void *data, s32 size, u16 arg4);
s32 fn_80164970(s32 arg0, const char *name, void *data, s32 size);
s32 fn_80164978(s32 arg0, const char *name, void *data, s32 size, u16 arg4);
s32 fn_80164B14(s32 arg0, const void *data, u32 size);
s32 fn_80164BA8();
BOOL fn_80164C04(s32 arg0);
Unk80165894 *fn_80164C2C(s32 arg0);
Unk80165894 *fn_80164C6C(s32 arg0);
