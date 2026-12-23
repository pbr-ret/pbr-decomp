#pragma once

#include ".unsorted/80226364.hpp"

#include <revolution/types.h>

struct DataTableHeader;

// Row of the table lbl_8044E5B0.
// size: 0x14
struct Unk8000AAC4Sub {
    /* 0x00 */ u16 _00; // sound that fn_8000A814 plays, or 0
    /* 0x02 */ u8 _02;
    /* 0x03 */ u8 _03;
    /* 0x04 */ u8 _unk04;
    /* 0x05 */ u8 _05;  // kind of floor
    /* 0x06 */ u16 _06; // id
    /* 0x08 */ u32 _08;
    /* 0x0C */ u32 _0C; // id of the scene file
    /* 0x10 */ s32 _10; // the sign bit is a flag
};

// Name known from RTTI.
// size: 0x8
class PBRFloor : public gsapi::GSfloor {
public:
    void fn_8000AAC4(Unk8000AAC4Sub *row);
    /* 0x08 */ virtual s32 fn_8000AACC();
    /* 0x0C */ virtual u32 fn_8000AAD8();
    /* 0x10 */ virtual u32 fn_8000AAE4();
    /* 0x18 */ virtual u32 fn_8000AAF0();
    /* 0x1C */ virtual BOOL fn_8000AAFC();
    /* 0x14 */ virtual u32 fn_8000AB0C();
    /* 0x20 */ virtual u32 fn_8000AB18();
    u16 fn_8000AB24();
    u8 fn_8000AB30();

    /* 0x04 */ Unk8000AAC4Sub *_04;
};

// Name known from RTTI.
// size: 0xC
class PBRFloorData : public gsapi::GSfloorData {
public:
    PBRFloorData();

    PBRFloor *getFloors() const {
        return _08;
    }

    /* 0x08 */ virtual gsapi::GSfloor *fn_8000AC44(u32 id);

    /* 0x04 */ DataTableHeader *_04;
    /* 0x08 */ PBRFloor *_08; // one for each row of the table
};

PBRFloor *fn_8000AB3C();
void fn_8000AC94();
