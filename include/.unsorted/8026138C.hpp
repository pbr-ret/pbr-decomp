#pragma once

#include ".unsorted/80263CBC.hpp"

#include <revolution/types.h>

namespace gsapi {

// Values of WiFiMP::mRunState. Names from the strings of fn_80263DB8.
enum {
    WIFIMP_RUNSTATE_INIT,
    WIFIMP_RUNSTATE_START,
    WIFIMP_RUNSTATE_END,
    WIFIMP_RUNSTATE_ONLINE_HOOK,
    WIFIMP_RUNSTATE_ONLINE,
    WIFIMP_RUNSTATE_LISTEN,
    WIFIMP_RUNSTATE_PARENT,
    WIFIMP_RUNSTATE_ERROR
};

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
    virtual s32 fn_802672E0(u16 idx, u8 *address);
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

    void fn_802613A4();
    void fn_802615A0(u32 arg0);
    void fn_802615C4();
    void fn_802615DC();
    void fn_80261684();
    void fn_802616E4();
    void fn_80261754();
    s32 fn_80261800(s32 count);
    s32 fn_8026182C(u8 count);
    void fn_8026188C();
    u16 fn_802619DC(u16 *left);
    s32 fn_80261A64();
    void fn_80261ADC();
    void fn_80261AF4();
    s32 fn_802620F0();
    void fn_80262280();
    BOOL fn_802624B0();
    BOOL fn_802624C4();
    void fn_80262548(u32 arg0);
    s32 fn_80262550(u32 count, void *entries);
    void fn_802625D0(s32 runState);
    void fn_80262734(s32 arg0, s32 code);
    void fn_80262740();
    void fn_8026274C();
    void fn_802627A0();
    void fn_802627D4();
    void fn_80262808();

    /* 0x0F00 */ u16 _F00; // packets given to the MP library and not sent yet
    /* 0x0F02 */ u8 _F02;  // argument of fn_80261800
    /* 0x0F03 */ u8 _F03;  // number of other stations
    /* 0x0F04 */ s32 _F04;
    /* 0x0F08 */ u16 _F08;       // mask of the connected stations
    /* 0x0F0A */ u16 _F0A;       // stations of _F08 that fn_802619DC has reported
    /* 0x0F0C */ u8 _F0C[16][6]; // address of each station
    /* 0x0F6C */ u32 _F6C[16];   // time of the last packet for each station, from fn_8025E370
    /* 0x0FAC */ s32 mRunState;
    /* 0x0FB0 */ s32 mPrevRunState;
    /* 0x0FB4 */ s32 _FB4; // step of the run state
    /* 0x0FB8 */ s32 _FB8; // run state before ERROR
    /* 0x0FBC */ s32 _FBC; // step before ERROR
    /* 0x0FC0 */ s32 _FC0; // frames left to wait
    /* 0x0FC4 */ s32 _FC4;
    /* 0x0FC8 */ s32 _FC8;
    /* 0x0FCC */ s32 _FCC; // asks for fn_8026182C with _F02
    /* 0x0FD0 */ s32 _FD0; // asks to go from ONLINE to LISTEN
    /* 0x0FD4 */ s32 _FD4;
    /* 0x0FD8 */ s32 _FD8;
    /* 0x0FDC */ s32 _FDC; // asks to go from ONLINE to END
    /* 0x0FE0 */ s32 _FE0;
    /* 0x0FE4 */ s32 _FE4;
    /* 0x0FE8 */ s32 _FE8;
    /* 0x0FEC */ s32 _FEC; // error code, see fn_8025E6C0
    /* 0x0FF0 */ s32 _FF0;
    /* 0x0FF4 */ s32 _FF4;
    /* 0x0FF8 */ s32 _FF8;
    /* 0x0FFC */ s32 _FFC;
    /* 0x1000 */ u32 _1000;
    /* 0x1004 */ u32 _1004;
    /* 0x1008 */ s32 _1008; // entry of _1010 in use
    /* 0x100C */ s32 _100C; // number of entries of _1010
    /* 0x1010 */ Unk80262D68 *_1010;
};

} // namespace gsapi
