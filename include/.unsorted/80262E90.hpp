#pragma once

#include ".unsorted/80263CBC.hpp"

#include <revolution/types.h>

namespace gsapi {

// Values of WiFiMPDL::mRunState. Names from the strings of fn_80263DB8.
enum {
    WIFIMPDL_RUNSTATE_INIT,
    WIFIMPDL_RUNSTATE_START,
    WIFIMPDL_RUNSTATE_ONLINE,
    WIFIMPDL_RUNSTATE_DOWNLOAD,
    WIFIMPDL_RUNSTATE_END,
    WIFIMPDL_RUNSTATE_ERROR
};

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
    void fn_80263050(s32 runState);
    void fn_802631AC(s32 arg0, s32 result);
    void fn_802631B8();
    void fn_802631C4();
    void fn_80263204();
    void fn_8026321C(u32 arg0);
    s32 fn_80263230(char *path, const wchar_t *arg1, const wchar_t *arg2, s32 arg3);
    void fn_80263298();
    void fn_802633D4();
    void fn_8026347C();
    u32 fn_80263674();
    void fn_802636BC();
    void fn_802637D4();
    BOOL fn_8026391C(u16 idx);
    s32 fn_80263960();
    s32 fn_80263A70();

    /* 0xF00 */ s32 mRunState;
    /* 0xF04 */ s32 mPrevRunState;
    /* 0xF08 */ s32 _F08; // step of the run state
    /* 0xF0C */ s32 _F0C;
    /* 0xF10 */ s32 _F10; // asks to go from ONLINE to DOWNLOAD
    /* 0xF14 */ s32 _F14; // asks to go from ONLINE to END
    /* 0xF18 */ s32 _F18;
    /* 0xF1C */ s32 _F1C; // frames left to wait
    /* 0xF20 */ u32 _F20; // last result of fn_802F4CF8
    /* 0xF24 */ u32 _F24; // last result of fn_802F4C20
    /* 0xF28 */ s32 _F28;
    /* 0xF2C */ u32 _F2C; // time in seconds
    /* 0xF30 */ s32 _F30;
    /* 0xF34 */ s32 _F34; // run state before ERROR
    /* 0xF38 */ s32 _F38; // step before ERROR
    /* 0xF3C */ s32 _F3C;
    /* 0xF40 */ s32 _F40; // result of the MP library
    /* 0xF44 */ u32 _F44;
};

} // namespace gsapi
