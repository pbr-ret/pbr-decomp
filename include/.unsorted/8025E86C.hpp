#pragma once

#include <revolution/types.h>

namespace gsapi {

// size: >= 0x8
struct Unk8025EBA4 {
    /* 0x0 */ u16 mType;
    /* 0x2 */ u16 mSize;
    /* 0x4 */ u16 _4;
    /* 0x6 */ u16 _6;
    /* 0x8 */ u8 mData[];
};

typedef s32 (*Unk8025EB40)(const char *name, void *buffer, s32 size);
typedef s32 (*Unk8025EB48)(const char *name, s32 size);
typedef s32 (*Unk8025EB50)(u8 idx, const char *name, void *arg2, s32 arg3);
typedef s32 (*Unk8025EB58)(u16 idx, const char *name, s32 size);
typedef void (*Unk8025EB60)(u8 idx, void *data, u16 size);

struct Unk80260394;
struct Unk80260FA0;

// Values of Unk8026419C::_00.
const u8 KIND_NONE = 0;
const u8 KIND_RECEIVE = 1;
const u8 KIND_SEND = 2;

// Transfer of a block of data to or from another console, in packets.
// size: 0x74
struct Unk8026419C {
    Unk8026419C() {
        _00 = 0;
        _01 = 0;
        _02 = 0;
        _04 = 0;
        _06 = 0;
        _07 = 0;
        _08 = 0;
        _0C = 0;
        _10 = 0;
        _14 = 0;
        _18 = 0;
        _1C = 0;
        _20 = 0;
        _24 = 0;
        _28 = 200;
        _2C = 50;
        _30 = 10;
    }

    // TODO Defined in unit 802609E0.
    BOOL fn_802609E0();
    void fn_802609F0(u8 flags);
    u8 fn_802609F8();
    void fn_80260A00();
    BOOL fn_80260A10();
    void fn_80260A1C();
    BOOL fn_80260A2C();
    BOOL fn_80260A38();
    BOOL fn_80260A4C();
    BOOL fn_80260A60(u8 kind, u16 id);
    s32 fn_80260A88(u32 offset);
    void fn_80260AD4();
    BOOL fn_80260B10();
    BOOL fn_80260B84();
    BOOL fn_80260C18();
    BOOL fn_80260C8C();
    void fn_80260CFC();
    void *fn_80260D48();
    u32 fn_80260D88();
    u32 fn_80260DC8();
    u16 fn_80260E08();
    u32 fn_80260E48();
    char *fn_80260E88();
    void fn_80260EC8(u16 idx, const char *name);
    s32 fn_80260F20(u16 id, void *data, u32 size);
    s32 fn_80260FA0(Unk80260FA0 *packet);
    s32 fn_802610F0(u16 id, void *data, u32 size, u16 idx);
    s32 fn_80261178();
    s32 fn_802611E8(Unk80260FA0 *packet, u32 packetSize, u16 *idx);
    s32 fn_802612B8(Unk80260FA0 *packet);

    /* 0x00 */ u8 _00;
    /* 0x01 */ u8 _01;
    /* 0x02 */ u16 _02;
    /* 0x04 */ u16 _04;
    /* 0x06 */ u8 _06;
    /* 0x07 */ u8 _07;
    /* 0x08 */ void *_08;      // the data
    /* 0x0C */ u32 _0C;        // size of the data
    /* 0x10 */ u32 _10;        // how much of the data was sent or received so far
    /* 0x14 */ u32 _14;        // size of the data; 0 on the receiving side until a packet arrives
    /* 0x18 */ u32 _18;        // time of the last data packet, sent or received
    /* 0x1C */ u32 _1C;        // time of the last packet
    /* 0x20 */ u32 _20;        // time of the last call of fn_80260C8C
    /* 0x24 */ u32 _24;        // time the name was set
    /* 0x28 */ u32 _28;        // time without a data packet after which the transfer fails, twice that for a reception
    /* 0x2C */ u32 _2C;        // time after which a packet is sent again
    /* 0x30 */ u32 _30;        // least time between two calls of fn_80260C8C
    /* 0x34 */ char _34[0x40]; // name
};

// Name known from RTTI. Every virtual function is pure; the names are those of the WiFiNetwork overrides.
// size: 0xF00
class WiFi {
public:
    WiFi() {
        _EE4 = NULL;
        _EE8 = NULL;
        _EEC = NULL;
        _EF0 = NULL;
    }

    // vtable pointer: 0x0
    /* 0x08 */ virtual s32 fn_80264414() = 0;
    /* 0x0C */ virtual s32 fn_8026441C() = 0;
    /* 0x10 */ virtual s32 fn_80264454() = 0;
    /* 0x14 */ virtual s32 fn_802644CC() = 0;
    /* 0x18 */ virtual s32 fn_802644D4() = 0;
    /* 0x1C */ virtual BOOL fn_802644DC() = 0;
    /* 0x20 */ virtual s32 fn_80264504() = 0;
    /* 0x24 */ virtual s32 fn_80264570() = 0;
    /* 0x28 */ virtual s32 fn_802645C4() = 0;
    /* 0x2C */ virtual s32 fn_802672E0(u16 idx, u8 *address) = 0;
    /* 0x30 */ virtual s32 fn_80264614() = 0;
    /* 0x34 */ virtual char *fn_80263DB8(u32 runState) = 0;
    /* 0x38 */ virtual s32 fn_80266CE0() = 0;
    /* 0x3C */ virtual s32 fn_80266EE8() = 0;
    /* 0x40 */ virtual char *fn_802640DC() = 0;
    /* 0x44 */ virtual s32 fn_80266F44() = 0;
    /* 0x48 */ virtual s32 fn_80266FFC() = 0;
    /* 0x4C */ virtual s32 fn_80267034() = 0;
    /* 0x50 */ virtual u16 fn_8026703C() = 0;
    /* 0x54 */ virtual u16 fn_802670F8() = 0;
    /* 0x58 */ virtual s32 fn_8026725C(u16 idx) = 0;
    /* 0x5C */ virtual s32 fn_80267100(void *data, u16 size, u16 idx) = 0;
    /* 0x60 */ virtual s32 fn_802671E4(u16 idx) = 0;
    /* 0x64 */ virtual s32 fn_80263D18() = 0;
    /* 0x68 */ virtual s32 fn_80263D20() = 0;
    /* 0x6C */ virtual s32 fn_80263D28() = 0;

    void fn_8025E86C(const u16 *key, s32 length);
    void fn_8025E8D8(u16 idx, u32 arg1);
    u32 fn_8025E938(u16 idx);
    s32 fn_8025E9A0();
    void fn_8025EB40(Unk8025EB40 callback);
    void fn_8025EB48(Unk8025EB48 callback);
    void fn_8025EB50(Unk8025EB50 callback);
    void fn_8025EB58(Unk8025EB58 callback);
    void fn_8025EB60(Unk8025EB60 callback);
    void fn_8025EB68(Unk8025EB60 callback);
    void fn_8025EB70(Unk8025EB60 callback);
    s32 fn_8025EB78(u16 idx, const void *data, u32 size);
    s32 fn_8025EBA4(u16 type, u16 packetSize, u16 idx, const void *data, u32 size);

    // TODO Defined in unit 8025EC68.
    void fn_8025EC68(void *data, u16 size, u8 idx, BOOL arg3);
    s32 fn_8025ECF8(void *data, u16 size, BOOL arg2, u16 idx);
    void fn_8025EDC8(void *data);
    void fn_8025EE18();
    Unk8025EBA4 *fn_8025EE6C(u8 *idx);
    s32 fn_8025EF04();
    s32 fn_8025EF54();
    void *fn_8025EFA4(u16 *size, u16 *idx);
    s32 fn_8025F00C();

    // TODO Defined in unit 8025F07C.
    void fn_8025F07C();
    void fn_8025F0E8();
    void fn_8025F134(Unk8025EBA4 *packet, u8 idx);
    void fn_8025F2E0(Unk8025EBA4 *packet, u16 idx);
    void fn_8025F49C(Unk8025EBA4 *packet, u8 idx);
    void fn_8025F4E0();
    s32 fn_8025F934(s32 count);
    s32 fn_8025FAB8(u8 kind);
    Unk8026419C *fn_8025FB64(u8 kind, u16 id);
    Unk8026419C *fn_8025FBE0(u8 kind, u16 id);
    s32 fn_8025FCD4(u16 id, void *data, u32 size, u8 flags);
    s32 fn_8025FD4C(u16 id, void *data, u32 size, u16 idx, u8 flags);
    s32 fn_8025FDCC(u16 id);
    s32 fn_8025FE34(u16 id, u16 idx, const char *name);
    s32 fn_8025FEA0(u16 id, u16 idx, const char *name);
    s32 fn_8025FF0C(u16 id);
    void fn_8025FF74(Unk8026419C *transfer);

    // Unit 8025FFF8.
    void fn_8025FFF8(Unk8025EBA4 *packet, u16 idx);
    s32 fn_80260394(Unk80260394 *packet, u16 type, u16 id, u32 size, const char *name);
    BOOL fn_80260458(u16 id);
    s32 fn_8026049C(u16 id);
    s32 fn_802604F8(u16 id);
    s32 fn_802604FC(u16 idx, const char *name);
    s32 fn_80260580(u16 id, void *data, s32 size);
    s32 fn_80260678(u16 idx, const char *name);
    s32 fn_802606FC(u16 id, void *data, s32 size);
    s32 fn_802607F8(u16 id);
    BOOL fn_802608CC(u16 id);
    s32 fn_80260950(u16 id);
    s32 fn_802609BC(u16 id);

    /* 0x004 */ u16 _004[0x10];
    /* 0x024 */ Unk8026419C _024[32];
    /* 0xEA4 */ u32 _EA4[16];
    /* 0xEE4 */ Unk8025EB48 _EE4;
    /* 0xEE8 */ Unk8025EB40 _EE8;
    /* 0xEEC */ Unk8025EB58 _EEC;
    /* 0xEF0 */ Unk8025EB50 _EF0;
    /* 0xEF4 */ Unk8025EB60 _EF4;
    /* 0xEF8 */ Unk8025EB60 _EF8;
    /* 0xEFC */ Unk8025EB60 _EFC;
};

} // namespace gsapi
