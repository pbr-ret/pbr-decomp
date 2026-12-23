#pragma once

#include ".unsorted/8025E86C.hpp"
#include ".unsorted/8031C124.hpp"

#include <revolution/types.h>

struct DSPokemon;

namespace gsapi {

enum WiFiNetworkRunState {
    WIFINETWORK_RUNSTATE_INIT,
    WIFINETWORK_RUNSTATE_START,
    WIFINETWORK_RUNSTATE_CONNECT,
    WIFINETWORK_RUNSTATE_CONNECT_HOOK,
    WIFINETWORK_RUNSTATE_LOGIN,
    WIFINETWORK_RUNSTATE_LOGIN_HOOK,
    WIFINETWORK_RUNSTATE_ONLINE_HOOK,
    WIFINETWORK_RUNSTATE_ONLINE,
    WIFINETWORK_RUNSTATE_CLIENT,
    WIFINETWORK_RUNSTATE_SERVER,
    WIFINETWORK_RUNSTATE_PEER,
    WIFINETWORK_RUNSTATE_MATCHING,
    WIFINETWORK_RUNSTATE_MATCHED_HOOK,
    WIFINETWORK_RUNSTATE_MATCHED,
    WIFINETWORK_RUNSTATE_DISCONNECT_HOOK,
    WIFINETWORK_RUNSTATE_DISCONNECT,
    WIFINETWORK_RUNSTATE_ERROR,
    WIFINETWORK_RUNSTATE_FATAL
};

// size: 0xB8
struct Unk80264F20 {
    /* 0x00 */ u64 _00;
    /* 0x08 */ s32 _08; // arg1 of fn_80166D6C
    /* 0x0C */ u16 _0C[0x10];
    /* 0x2C */ s32 _2C;
    /* 0x30 */ s32 _30;
    /* 0x34 */ u16 _34;
    /* 0x36 */ u16 _36;
    /* 0x38 */ u8 _38[0x80]; // data of fn_80166D6C
};

// size: 0x8
struct Unk80265074 {
    /* 0x0 */ u8 _0;
    /* 0x1 */ u8 _1;
    /* 0x2 */ u8 _2;
    /* 0x3 */ u8 _3;
    /* 0x4 */ s32 _4;
};

// size: 0x22
struct Unk80264938 {
    /* 0x00 */ u16 _00[0x10];
    /* 0x20 */ u16 _20;
};

// size: 0x10
struct Unk80263D28 {
    /* 0x0 */ s32 _0;
    /* 0x4 */ s32 _4;
    /* 0x8 */ s32 _8;
    /* 0xC */ s32 _C;
};

// size: 0x8
struct Unk80266274 {
    /* 0x0 */ u8 _0;
    /* 0x4 */ s32 _4;
};

// What the game keeps about a friend; the records are searched by _00.
// size: 0x40
struct Unk80267F6C {
    /* 0x00 */ s32 _00; // 0 for a free record
    /* 0x04 */ u8 _unk4[0x4];
    /* 0x08 */ u64 _08;           // number the friend was added with
    /* 0x10 */ wchar_t _10[0x10]; // name
    /* 0x30 */ s32 _30;
    /* 0x34 */ s32 _34;
    /* 0x38 */ s32 _38; // set with fn_80166E88
    /* 0x3C */ s32 _3C; // set with fn_80166F1C
};

// size: 0xD28
struct Unk802674CC {
    /* 0x000 */ Unk80333578 _000;
    /* 0x040 */ Unk803331D0 _040[30];
    /* 0x1A8 */ Unk80267F6C _1A8[46];
};

// Name known from RTTI.
// size: 0x66A8
class WiFiNetwork : public WiFi {
public:
    WiFiNetwork();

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

    void fn_80263CBC();
    void fn_80264300();
    void fn_80264348(u8 idx);
    void fn_802643AC();
    BOOL fn_802644F0();
    s32 fn_802645EC();
    void fn_8026461C(s32 runState);
    void fn_80264684();
    void fn_802646A0();
    void fn_80264718();
    void fn_80264764();
    void fn_80264790();
    void fn_802648B4();
    s32 fn_802648FC();
    s32 fn_80264938(const u16 *name);
    void fn_802649C8();
    void fn_802649E0(const u16 *name);
    void fn_80264A70();
    void fn_80264DC8();
    void fn_80265074(s32 idx);
    void fn_802650EC();
    void fn_802651B0();
    s32 fn_80265488(s32 *out, s32 max);
    void fn_80265714();
    void fn_80265784();
    void fn_802657D8();
    s32 fn_80265978(s32 reg, s32 win, s32 dis);
    s32 fn_80265A80(u8 arg0, const char *filter, s32 arg2, u8 arg3);
    s32 fn_80265BB0(u8 arg0);
    s32 fn_80265C1C(s32 idx);
    s32 fn_80265D2C();
    s32 fn_80265DEC();
    s32 fn_80265E2C(const u16 *name, s32 length);
    void fn_80266068();
    void fn_80266118();
    void fn_80266274();
    u32 fn_80266538();
    void fn_80266550();
    u32 fn_80266660();
    void fn_80266784();
    void fn_802668B0();
    s32 fn_80266A7C();
    void fn_80266B80();
    void fn_80266BDC();
    void fn_80266BEC();
    void fn_80266F3C(s32 code);
    s32 fn_80266F7C();
    void fn_80266FBC();
    void fn_80266FC8();
    s32 fn_80267098();
    void fn_802672E8();
    void fn_80267324();
    void fn_80267378();
    void fn_802673B8();
    s32 fn_802673BC(const DSPokemon *pokemon, s32 count);
    s32 fn_8026745C(s32 *out);

    // Unit 802674CC.
    Unk802674CC *fn_802674CC();
    s32 fn_802674D4();
    Unk80333578 *fn_802674DC();
    Unk803331D0 *fn_802674E4(s32 idx);
    s32 fn_80267504();
    s32 fn_8026750C();
    Unk80264F20 *fn_80267514(s32 idx);
    Unk80265074 *fn_80267524(s32 idx);
    void fn_80267534();
    void fn_802675DC();
    BOOL fn_80267600();
    BOOL fn_8026765C();
    s32 fn_80267688();
    void fn_80267690();
    void fn_802676A8();
    void fn_802676B4(s32 arg0);
    void fn_80267710(s32 arg0);
    u64 fn_802677F8();
    Unk803331D0 *fn_8026781C();
    BOOL fn_80267854();
    s32 fn_8026787C(Unk803331D0 *friendData);
    BOOL fn_80267A08(u64 friendKey);
    s32 fn_80267A4C(u64 friendKey);
    s32 fn_80267B24(s32 id);
    s32 fn_80267BDC(s32 idx);
    s32 fn_80267CE8(const u16 *name, s32 arg1, s32 arg2, s32 arg3, const void *data, u32 size);
    Unk80267F6C *fn_80267DB0(s32 id);
    Unk80267F6C *fn_80267E48(s32 id);
    Unk80267F6C *fn_80267F6C(s32 idx);
    s32 fn_80268004(s32 idx, u64 friendKey);
    s32 fn_8026806C(s32 idx, u64 friendKey, const void *arg2, s32 arg3, s32 arg4);
    s32 fn_802680F4(s32 idx, const wchar_t *name);
    s32 fn_80268158(s32 idx, s32 arg1);
    s32 fn_802681B0(s32 idx, s32 arg1);

    /* 0x0F00 */ Unk802674CC _0F00;
    /* 0x1C28 */ u32 _1C28;
    /* 0x1C2C */ s32 _1C2C;
    /* 0x1C30 */ u8 _unk1C30[0x10];
    /* 0x1C40 */ Unk803331D0 _1C40; // own data, from fn_803339C0
    /* 0x1C4C */ s32 _1C4C;
    /* 0x1C50 */ Unk80264F20 _1C50;
    /* 0x1D08 */ Unk80264F20 _1D08[30];
    /* 0x3298 */ Unk80265074 _3298[30];
    /* 0x3388 */ s32 _3388;
    /* 0x338C */ s32 _338C;
    /* 0x3390 */ s32 _3390;
    /* 0x3394 */ s32 _3394;
    /* 0x3398 */ s32 _3398;
    /* 0x339C */ s32 _339C;
    /* 0x33A0 */ s32 _33A0;
    /* 0x33A4 */ s32 _33A4;
    /* 0x33A8 */ s32 _33A8;
    /* 0x33AC */ s32 _33AC;
    /* 0x33B0 */ s32 _33B0;
    /* 0x33B4 */ s32 _33B4;
    /* 0x33B8 */ Unk80264938 _33B8[64];
    /* 0x3C38 */ s32 mRunState;
    /* 0x3C3C */ s32 mPrevRunState;
    /* 0x3C40 */ s32 _3C40;
    /* 0x3C44 */ s32 _3C44;
    /* 0x3C48 */ s32 _3C48;
    /* 0x3C4C */ s32 _3C4C;
    /* 0x3C50 */ s32 _3C50;
    /* 0x3C54 */ s32 _3C54;
    /* 0x3C58 */ s32 _3C58;
    /* 0x3C5C */ s32 _3C5C;
    /* 0x3C60 */ s32 _3C60;
    /* 0x3C64 */ s32 _3C64;
    /* 0x3C68 */ s32 _3C68;
    /* 0x3C6C */ s32 _3C6C;
    /* 0x3C70 */ s32 _3C70;
    /* 0x3C74 */ s32 _3C74;
    /* 0x3C78 */ s32 _3C78;
    /* 0x3C7C */ u32 _3C7C;
    /* 0x3C80 */ u32 _3C80;
    /* 0x3C84 */ s32 _3C84;
    /* 0x3C88 */ u8 _3C88;
    /* 0x3C89 */ u8 _3C89;
    /* 0x3C8C */ s32 _3C8C;
    /* 0x3C90 */ char _3C90[0x80];
    /* 0x3D10 */ s32 _3D10;
    /* 0x3D14 */ s32 _3D14;
    /* 0x3D18 */ s32 _3D18;
    /* 0x3D1C */ void *_3D1C[2];
    /* 0x3D24 */ u8 _unk3D24[0x7F8];
    /* 0x451C */ u8 _451C[2][0x1000];
    /* 0x651C */ s32 _651C;
    /* 0x6520 */ Unk80263D28 _6520[2];
    /* 0x6540 */ Unk80266274 _6540[4];
    /* 0x6560 */ Unk80266274 _6560[4];
    /* 0x6580 */ s32 _6580[2];
    /* 0x6588 */ u8 _unk6588[0x118];
    /* 0x66A0 */ s32 _66A0;
    /* 0x66A4 */ s32 _66A4;
};

} // namespace gsapi
