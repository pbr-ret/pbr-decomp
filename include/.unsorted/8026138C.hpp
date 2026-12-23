#pragma once

#include ".unsorted/80263CBC.hpp"

#include <revolution/types.h>

namespace gsapi {

// size: 0x70
struct Unk80262D68 {
    /* 0x00 */ u8 _unk00[0x70];
};

// Name known from RTTI. The names of the virtual functions are those of the WiFiNetwork overrides.
// size: 0x1014
class WiFiMP : public WiFi {
public:
    WiFiMP();

    virtual s32 fn_80264414();
    virtual s32 fn_8026441C();
    virtual s32 fn_80264454();
    virtual s32 fn_802644CC();
    virtual s32 fn_802644D4();
    virtual BOOL fn_802644DC();
    virtual s32 fn_80264504();
    virtual s32 fn_80264570();
    virtual s32 fn_802645C4();
    virtual s32 fn_802672E0(s32 idx, u8 *address);
    virtual s32 fn_80264614();
    virtual char *fn_80263DB8(u32 runState);
    virtual s32 fn_80266CE0();
    virtual s32 fn_80266EE8();
    virtual char *fn_802640DC();
    virtual s32 fn_80266F44();
    virtual s32 fn_80266FFC();
    virtual s32 fn_80267034();
    virtual u16 fn_8026703C();
    virtual u16 fn_802670F8();
    virtual s32 fn_8026725C(u16 idx);
    virtual s32 fn_80267100(void *data, u16 size, u16 idx);
    virtual s32 fn_802671E4(u16 idx);
    virtual s32 fn_80263D18();
    virtual s32 fn_80263D20();
    virtual s32 fn_80263D28();

    void fn_802615A0(u32 arg0);
    s32 fn_80261800(s32 arg0);
    void fn_80261ADC();
    void fn_80262548(u32 arg0);
    s32 fn_80262550(u32 arg0, void *arg1);

    /* 0x0F00 */ u16 _F00;
    /* 0x0F02 */ u8 _unkF02[0x6];
    /* 0x0F08 */ u16 _F08; // mask of the connected stations
    /* 0x0F0A */ u8 _unkF0A[0x2];
    /* 0x0F0C */ u8 _F0C[16][6]; // address of each station
    /* 0x0F6C */ u8 _unkF6C[0x80];
    /* 0x0FEC */ u32 _FEC; // error code, see fn_8025E6C0
    /* 0x0FF0 */ u8 _unkFF0[0x10];
    /* 0x1000 */ u32 _1000;
    /* 0x1004 */ u32 _1004;
    /* 0x1008 */ s32 _1008; // entry of _1010 in use
    /* 0x100C */ s32 _100C; // number of entries of _1010
    /* 0x1010 */ Unk80262D68 *_1010;
};

} // namespace gsapi
