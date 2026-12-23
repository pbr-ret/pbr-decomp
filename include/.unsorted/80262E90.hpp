#pragma once

#include ".unsorted/80263CBC.hpp"

#include <revolution/types.h>

namespace gsapi {

// Name known from RTTI. The names of the virtual functions are those of the WiFiNetwork overrides.
// size: 0xF48
class WiFiMPDL : public WiFi {
public:
    WiFiMPDL();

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

    s32 fn_80262FEC(s32 idx);
    void fn_8026321C(u32 arg0);
    s32 fn_80263230(char *arg0, const wchar_t *arg1, const wchar_t *arg2, s32 arg3);
    u32 fn_80263674();
    s32 fn_80263960();
    s32 fn_80263A70();

    /* 0xF00 */ u8 _unkF00[0x40];
    /* 0xF40 */ s32 _F40; // result of the MP library
    /* 0xF44 */ u8 _unkF44[0x4];
};

} // namespace gsapi
