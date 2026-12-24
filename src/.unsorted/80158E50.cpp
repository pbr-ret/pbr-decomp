#include ".unsorted/80158E50.hpp"

#include ".unsorted/8000ADC0.hpp"
#include ".unsorted/800559D4.hpp"
#include ".unsorted/800598F8.hpp"
#include ".unsorted/8005A588.hpp"
#include ".unsorted/8013F044.hpp"
#include ".unsorted/8015D390.hpp"
#include ".unsorted/80249D38.hpp"
#include "gs/GSrender.hpp"

#include <revolution/gx.h>

#include "common.hpp"

extern "C" {
// TODO Replace with proper imports: the constructor of GSvertexFormat, and a method of GSrender
void *
fn_8023C814(void *format, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9);
void fn_802380BC(GSrender *render, GSvertexFormat *format);
}

// size: 0x8
struct Unk8041E9B8 {
    /* 0x0 */ s16 _0;
    /* 0x2 */ s16 _2;
    /* 0x4 */ s16 _4;
    /* 0x6 */ s16 _6;
};

// size: 0xC
struct Unk8041EA28 {
    /* 0x0 */ f32 _0;
    /* 0x4 */ f32 _4;
    /* 0x8 */ f32 _8;
};

/* 0x803FC3E8 */ static const wchar_t lbl_803FC3E8[] = L"0123456789ABCDEF-,.: ";
/* 0x803FC414 */ static const wchar_t lbl_803FC414[] = L"0123456789ABCDEF-,.: ";

/* 0x8048773C */ Unk8048773C lbl_8048773C;
/* 0x8063EFF0 */ s32 lbl_8063EFF0;

// TODO Stores the value that the control code `id` inserts; called by fn_8015C308.
void Unk8048773C::fn_80158E50(s32 id, const void *value) {
    switch (id) {
        case 0xFFFD: fn_80159660(value); break;
        case 0xC021: fn_80159668(value); break;
        case 0xC022: fn_80159670(value); break;
        case 0xC023: fn_80159678(value); break;
        case 0x17:
        case 0x1B:
        case 0xC003:
        case 0xC004:
        case 0xC005:
        case 0xC006:
        case 0xC007:
        case 0xC008: fn_80159680((s32)value); break;
        case 0x18:
        case 0x1C:
        case 0xC00B:
        case 0xC00C:
        case 0xC00D:
        case 0xC00E:
        case 0xC00F:
        case 0xC010: fn_80159688((s32)value); break;
        case 0x8:
        case 0x9:
        case 0xA:
        case 0xB:
        case 0x1A:
        case 0xC014:
        case 0xC016:
        case 0xC018: fn_80159690((s32)value); break;
        case 0x1F:
        case 0x22:
        case 0xC01B:
        case 0xC01C:
        case 0xC01D:
        case 0xC01E:
        case 0xC01F:
        case 0xC020: fn_80159698((s32)value); break;
        case 0xC02C: fn_801596A0(value); break;
        case 0xC02D: fn_801596A8(value); break;
        case 0x68:
        case 0x69:   fn_801596B0((s32)value); break;
        case 0xC:
        case 0xC031: fn_801596B8((s32)value); break;
        case 0xE:    fn_801596C0(value); break;
        case 0xF:    fn_801596C8(value); break;
        case 0x10:   fn_801596D0(value); break;
        case 0x6:
        case 0x7:    fn_801596D8((s32)value); break;
        case 0xC037: fn_801596E0(value); break;
        case 0x15:   fn_801596E8(value); break;
        case 0x21:   fn_801596F0(value); break;
        case 0x1D:   fn_801596F8(value); break;
        case 0xC03B: fn_80159770(value); break;
        case 0x51:   fn_80159700(value); break;
        case 0x52:   fn_80159708(value); break;
        case 0x53:   fn_80159710(value); break;
        case 0xC043: fn_80159718(value); break;
        case 0x5F:   fn_80159720(value); break;
        case 0x60:   fn_80159728(value); break;
        case 0x61:   fn_80159730(value); break;
        case 0x62:   fn_80159738(value); break;
        case 0x63:   fn_80159740(value); break;
        case 0x64:   fn_80159748(value); break;
        case 0x65:   fn_80159750(value); break;
        case 0x66:   fn_80159758(value); break;
        case 0x5C:   fn_80159760(value); break;
        case 0x5D:   fn_80159768(value); break;
        case 0xC03D: fn_80159778(value); break;
        case 0x27:   fn_80159780(value); break;
        case 0x54:   fn_80159788(value); break;
        case 0x55:   fn_80159790(value); break;
        case 0x56:   fn_80159798(value); break;
        case 0x57:   fn_801597A0(value); break;
        case 0x58:   fn_801597A8(value); break;
        case 0x59:   fn_801597B0(value); break;
        case 0x5A:   fn_801597B8(value); break;
        case 0x1E:   fn_801597C0(value); break;
        case 0x5B:   fn_801597C8(value); break;
        case 0xC0C9: fn_801597D0(value); break;
        case 0xC0CA: fn_801597D8(value); break;
        case 0xC0CB: fn_801597E0(value); break;
        case 0xC0CC: fn_801597E8(value); break;
        case 0xC0CD: fn_801597F0(value); break;
        case 0x5E:   fn_801597F8(value); break;
        case 0xC0CF: fn_80159800(value); break;
        case 0x16:   fn_80159808(value); break;
        case 0x20:   fn_80159810(value); break;
        case 0x6A:   fn_80159818(value); break;
        case 0x6B:   fn_80159820(value); break;
        case 0xC0E4: fn_80159828(value); break;
        case 0xC0E5: fn_80159830(value); break;
        case 0x4E:   fn_80159838(value); break;
        case 0x4F:   fn_80159840(value); break;
        case 0x38:   fn_80159848(value); break;
        case 0x35:   fn_80159850(value); break;
        case 0x34:   fn_80159858(value); break;
        case 0x36:   fn_80159860(value); break;
        case 0xC207: fn_80159868(value); break;
        case 0xC208: fn_80159870(value); break;
        case 0x39:   fn_80159878(value); break;
        case 0x25:   fn_80159880(value); break;
        case 0x31:   fn_80159888(value); break;
        case 0x2E:   fn_80159890(value); break;
        case 0x48:   fn_80159898(value); break;
        case 0x4C:   fn_801598A0(value); break;
        case 0x44:   fn_801598A8(value); break;
        case 0x33:   fn_801598B0(value); break;
        case 0x32:   fn_801598B8(value); break;
        case 0x3C:   fn_801598C0(value); break;
        case 0x43:   fn_801598C8(value); break;
        case 0xC214: fn_801598D0(value); break;
        case 0xC215: fn_801598D8(value); break;
        case 0x3E:   fn_801598E0(value); break;
        case 0x46:   fn_801598E8(value); break;
        case 0x2F:   fn_801598F0(value); break;
        case 0x3A:   fn_801598F8(value); break;
        case 0x3D:   fn_80159900(value); break;
        case 0x4D:   fn_80159908(value); break;
        case 0x2B:   fn_80159910(value); break;
        case 0x37:   fn_80159918(value); break;
        case 0x3F:   fn_80159920(value); break;
        case 0x2C:   fn_80159928(value); break;
        case 0x40:   fn_80159930(value); break;
        case 0x49:   fn_80159938(value); break;
        case 0x42:   fn_80159940(value); break;
        case 0x4B:   fn_80159948(value); break;
        case 0x41:   fn_80159950(value); break;
        case 0xC226: fn_80159958(value); break;
        case 0x47:   fn_80159960(value); break;
        case 0x4A:   fn_80159968(value); break;
        case 0x26:
        case 0xC22A: fn_80159970((s32)value); break;
        case 0x45:
        case 0xC22C: fn_80159978((s32)value); break;
        case 0x2D:
        case 0xC22E: fn_80159980((s32)value); break;
        case 0x30:   fn_80159988(value); break;
        case 0x29:   fn_80159990(value); break;
        case 0x2A:   fn_80159998(value); break;
        case 0x3B:   fn_801599A0(value); break;
    }
}

// TODO Up to fn_801599A0: one setter per inserted value, called by fn_80158E50.
void Unk8048773C::fn_80159660(const void *text) {
    _00 = text;
}

void Unk8048773C::fn_80159668(const void *text) {
    _04 = text;
}

void Unk8048773C::fn_80159670(const void *text) {
    _08 = text;
}

void Unk8048773C::fn_80159678(const void *text) {
    _0C = text;
}

void Unk8048773C::fn_80159680(s32 value) {
    _10 = value;
}

void Unk8048773C::fn_80159688(s32 value) {
    _14 = value;
}

void Unk8048773C::fn_80159690(s32 value) {
    _18 = value;
}

void Unk8048773C::fn_80159698(s32 value) {
    _1C = value;
}

void Unk8048773C::fn_801596A0(const void *text) {
    _20 = text;
}

void Unk8048773C::fn_801596A8(const void *text) {
    _24 = text;
}

void Unk8048773C::fn_801596B0(s32 value) {
    _28 = value;
}

void Unk8048773C::fn_801596B8(s32 value) {
    _2C = value;
}

void Unk8048773C::fn_801596C0(const void *text) {
    _30 = text;
}

void Unk8048773C::fn_801596C8(const void *text) {
    _34 = text;
}

void Unk8048773C::fn_801596D0(const void *text) {
    _38 = text;
}

void Unk8048773C::fn_801596D8(s32 value) {
    _3C = value;
}

void Unk8048773C::fn_801596E0(const void *text) {
    _40 = text;
}

void Unk8048773C::fn_801596E8(const void *text) {
    _44 = text;
}

void Unk8048773C::fn_801596F0(const void *text) {
    _48 = text;
}

void Unk8048773C::fn_801596F8(const void *text) {
    _4C = text;
}

void Unk8048773C::fn_80159700(const void *text) {
    _5C = text;
}

void Unk8048773C::fn_80159708(const void *text) {
    _60 = text;
}

void Unk8048773C::fn_80159710(const void *text) {
    _64 = text;
}

void Unk8048773C::fn_80159718(const void *text) {
    _68 = text;
}

void Unk8048773C::fn_80159720(const void *text) {
    _6C = text;
}

void Unk8048773C::fn_80159728(const void *text) {
    _70 = text;
}

void Unk8048773C::fn_80159730(const void *text) {
    _74 = text;
}

void Unk8048773C::fn_80159738(const void *text) {
    _78 = text;
}

void Unk8048773C::fn_80159740(const void *text) {
    _7C = text;
}

void Unk8048773C::fn_80159748(const void *text) {
    _80 = text;
}

void Unk8048773C::fn_80159750(const void *text) {
    _84 = text;
}

void Unk8048773C::fn_80159758(const void *text) {
    _88 = text;
}

void Unk8048773C::fn_80159760(const void *text) {
    _8C = text;
}

void Unk8048773C::fn_80159768(const void *text) {
    _90 = text;
}

void Unk8048773C::fn_80159770(const void *text) {
    _50 = text;
}

void Unk8048773C::fn_80159778(const void *text) {
    _54 = text;
}

void Unk8048773C::fn_80159780(const void *text) {
    _58 = text;
}

void Unk8048773C::fn_80159788(const void *text) {
    _94 = text;
}

void Unk8048773C::fn_80159790(const void *text) {
    _98 = text;
}

void Unk8048773C::fn_80159798(const void *text) {
    _9C = text;
}

void Unk8048773C::fn_801597A0(const void *text) {
    _A0 = text;
}

void Unk8048773C::fn_801597A8(const void *text) {
    _A4 = text;
}

void Unk8048773C::fn_801597B0(const void *text) {
    _A8 = text;
}

void Unk8048773C::fn_801597B8(const void *text) {
    _AC = text;
}

void Unk8048773C::fn_801597C0(const void *text) {
    _B0 = text;
}

void Unk8048773C::fn_801597C8(const void *text) {
    _B4 = text;
}

void Unk8048773C::fn_801597D0(const void *text) {
    _B8 = text;
}

void Unk8048773C::fn_801597D8(const void *text) {
    _BC = text;
}

void Unk8048773C::fn_801597E0(const void *text) {
    _C0 = text;
}

void Unk8048773C::fn_801597E8(const void *text) {
    _C4 = text;
}

void Unk8048773C::fn_801597F0(const void *text) {
    _C8 = text;
}

void Unk8048773C::fn_801597F8(const void *text) {
    _CC = text;
}

void Unk8048773C::fn_80159800(const void *text) {
    _D0 = text;
}

void Unk8048773C::fn_80159808(const void *text) {
    _D4 = text;
}

void Unk8048773C::fn_80159810(const void *text) {
    _D8 = text;
}

void Unk8048773C::fn_80159818(const void *text) {
    _DC = text;
}

void Unk8048773C::fn_80159820(const void *text) {
    _E0 = text;
}

void Unk8048773C::fn_80159828(const void *text) {
    _E4 = text;
}

void Unk8048773C::fn_80159830(const void *text) {
    _E8 = text;
}

void Unk8048773C::fn_80159838(const void *text) {
    _EC = text;
}

void Unk8048773C::fn_80159840(const void *text) {
    _F0 = text;
}

void Unk8048773C::fn_80159848(const void *text) {
    _F4 = text;
}

void Unk8048773C::fn_80159850(const void *text) {
    _F8 = text;
}

void Unk8048773C::fn_80159858(const void *text) {
    _FC = text;
}

void Unk8048773C::fn_80159860(const void *text) {
    _100 = text;
}

void Unk8048773C::fn_80159868(const void *text) {
    _104 = text;
}

void Unk8048773C::fn_80159870(const void *text) {
    _108 = text;
}

void Unk8048773C::fn_80159878(const void *text) {
    _10C = text;
}

void Unk8048773C::fn_80159880(const void *text) {
    _110 = text;
}

void Unk8048773C::fn_80159888(const void *text) {
    _114 = text;
}

void Unk8048773C::fn_80159890(const void *text) {
    _118 = text;
}

void Unk8048773C::fn_80159898(const void *text) {
    _11C = text;
}

void Unk8048773C::fn_801598A0(const void *text) {
    _120 = text;
}

void Unk8048773C::fn_801598A8(const void *text) {
    _124 = text;
}

void Unk8048773C::fn_801598B0(const void *text) {
    _128 = text;
}

void Unk8048773C::fn_801598B8(const void *text) {
    _12C = text;
}

void Unk8048773C::fn_801598C0(const void *text) {
    _130 = text;
}

void Unk8048773C::fn_801598C8(const void *text) {
    _134 = text;
}

void Unk8048773C::fn_801598D0(const void *text) {
    _138 = text;
}

void Unk8048773C::fn_801598D8(const void *text) {
    _13C = text;
}

void Unk8048773C::fn_801598E0(const void *text) {
    _140 = text;
}

void Unk8048773C::fn_801598E8(const void *text) {
    _144 = text;
}

void Unk8048773C::fn_801598F0(const void *text) {
    _148 = text;
}

void Unk8048773C::fn_801598F8(const void *text) {
    _14C = text;
}

void Unk8048773C::fn_80159900(const void *text) {
    _150 = text;
}

void Unk8048773C::fn_80159908(const void *text) {
    _154 = text;
}

void Unk8048773C::fn_80159910(const void *text) {
    _158 = text;
}

void Unk8048773C::fn_80159918(const void *text) {
    _15C = text;
}

void Unk8048773C::fn_80159920(const void *text) {
    _160 = text;
}

void Unk8048773C::fn_80159928(const void *text) {
    _164 = text;
}

void Unk8048773C::fn_80159930(const void *text) {
    _168 = text;
}

void Unk8048773C::fn_80159938(const void *text) {
    _16C = text;
}

void Unk8048773C::fn_80159940(const void *text) {
    _170 = text;
}

void Unk8048773C::fn_80159948(const void *text) {
    _174 = text;
}

void Unk8048773C::fn_80159950(const void *text) {
    _178 = text;
}

void Unk8048773C::fn_80159958(const void *text) {
    _17C = text;
}

void Unk8048773C::fn_80159960(const void *text) {
    _180 = text;
}

void Unk8048773C::fn_80159968(const void *text) {
    _184 = text;
}

void Unk8048773C::fn_80159970(s32 value) {
    _198 = value;
}

void Unk8048773C::fn_80159978(s32 value) {
    _19C = value;
}

void Unk8048773C::fn_80159980(s32 value) {
    _1A0 = value;
}

void Unk8048773C::fn_80159988(const void *text) {
    _188 = text;
}

void Unk8048773C::fn_80159990(const void *text) {
    _18C = text;
}

void Unk8048773C::fn_80159998(const void *text) {
    _190 = text;
}

void Unk8048773C::fn_801599A0(const void *text) {
    _194 = text;
}

// TODO Runs the control code in _90 of `track`; called by fn_8015C320.
bool Unk8048773C::fn_801599A8(Unk8015AAF0 *track) {
    u16 id = track->_90;
    u16 *args = track->_8C;
    u16 arg = track->_94;
    bool result = 1;
    switch (id & 0x7FFF) {
        case 0x17:   result = fn_8015B664(track); break;
        case 0x1B:   result = fn_8015B670(track); break;
        case 0xC003: result = fn_8015B67C(track); break;
        case 0xC004: result = fn_8015B688(track); break;
        case 0xC005: result = fn_8015B694(track); break;
        case 0xC006: result = fn_8015B6A0(track); break;
        case 0xC007: result = fn_8015B6AC(track); break;
        case 0xC008: result = fn_8015B6B8(track); break;
        case 0x18:   result = fn_8015B6C4(track); break;
        case 0x1C:   result = fn_8015B6D0(track); break;
        case 0xC00B: result = fn_8015B6DC(track); break;
        case 0xC00C: result = fn_8015B6E8(track); break;
        case 0xC00D: result = fn_8015B6F4(track); break;
        case 0xC00E: result = fn_8015B700(track); break;
        case 0xC00F: result = fn_8015B70C(track); break;
        case 0xC010: result = fn_8015B718(track); break;
        case 0x8:    result = fn_8015B724(track); break;
        case 0x1A:   result = fn_8015B730(track); break;
        case 0x9:    result = fn_8015B73C(track); break;
        case 0xC014: result = fn_8015B748(track); break;
        case 0xA:    result = fn_8015B754(track); break;
        case 0xC016: result = fn_8015B760(track); break;
        case 0xB:    result = fn_8015B76C(track); break;
        case 0xC018: result = fn_8015B778(track); break;
        case 0x1F:   result = fn_8015B784(track); break;
        case 0x22:   result = fn_8015B790(track); break;
        case 0xC01B: result = fn_8015B79C(track); break;
        case 0xC01C: result = fn_8015B7A8(track); break;
        case 0xC01D: result = fn_8015B7B4(track); break;
        case 0xC01E: result = fn_8015B7C0(track); break;
        case 0xC01F: result = fn_8015B7CC(track); break;
        case 0xC020: result = fn_8015B7D8(track); break;
        case 0xC021: fn_8015B7E4(track); break;
        case 0xC022: fn_8015B7E8(track); break;
        case 0xC023: fn_8015B7EC(track); break;
        case 0x4:
            fn_8015B7F0(track, args[0]);
            track->_92++;
            break;
        case 0x2:
            result = fn_8015B80C(track, args[0], arg);
            track->_92++;
            break;
        case 0x3:
            fn_8015B8A0(track, args[0]);
            track->_92++;
            break;
        case 0x5:
            fn_8015B8AC(track, args[0]);
            track->_92++;
            break;
        case 0x19:
            fn_8015B910(track, args[0], args[1]);
            track->_92++;
            track->_92++;
            break;
        case 0x12:
            fn_8015B91C(track, args[0], args[1]);
            track->_92++;
            track->_92++;
            break;
        case 0x11:
            fn_8015B928(track, args[0], args[1]);
            track->_92++;
            track->_92++;
            break;
        case 0x1:
            fn_8015B934(track, args[0], args + 1);
            track->_92++;
            break;
        case 0xC02C: fn_8015BB14(track); break;
        case 0xC02D: fn_8015BB18(track); break;
        case 0x68:   result = fn_8015BB1C(track); break;
        case 0x69:   result = fn_8015BB28(track); break;
        case 0xC:    result = fn_8015BB34(track); break;
        case 0xC031: result = fn_8015BB40(track); break;
        case 0xE:    result = fn_8015BB4C(track); break;
        case 0xF:    result = fn_8015BB54(track); break;
        case 0x10:   result = fn_8015BB5C(track); break;
        case 0x6:    result = fn_8015BB64(track); break;
        case 0x7:    result = fn_8015BB70(track); break;
        case 0xC037: fn_8015BB7C(track); break;
        case 0x15:   result = fn_8015BB80(track); break;
        case 0x21:   result = fn_8015BB88(track); break;
        case 0x1D:   result = fn_8015BB90(track); break;
        case 0xC03B: fn_8015BB98(track); break;
        case 0x50:   result = fn_8015BB9C(track); break;
        case 0x51:   result = fn_8015BBE8(track); break;
        case 0x52:   result = fn_8015BBF0(track); break;
        case 0x53:   result = fn_8015BBF8(track); break;
        case 0xC043: result = fn_8015BC00(track); break;
        case 0x5F:   result = fn_8015BC08(track); break;
        case 0x60:   result = fn_8015BC10(track); break;
        case 0x61:   result = fn_8015BC18(track); break;
        case 0x62:   result = fn_8015BC20(track); break;
        case 0x63:   result = fn_8015BC28(track); break;
        case 0x64:   result = fn_8015BC30(track); break;
        case 0x65:   result = fn_8015BC38(track); break;
        case 0x66:   result = fn_8015BC40(track); break;
        case 0x5C:   result = fn_8015BC48(track); break;
        case 0x5D:   result = fn_8015BC50(track); break;
        case 0xC03D: fn_8015BC58(track); break;
        case 0x27:   fn_8015BC5C(track); break;
        case 0x28:   fn_8015BC84(track); break;
        case 0x54:   result = fn_8015BCA8(track); break;
        case 0x55:   result = fn_8015BCB0(track); break;
        case 0x56:   result = fn_8015BCB8(track); break;
        case 0x57:   result = fn_8015BCC0(track); break;
        case 0x58:   result = fn_8015BCC8(track); break;
        case 0x59:   result = fn_8015BCD0(track); break;
        case 0x5A:   result = fn_8015BCD8(track); break;
        case 0x1E:   result = fn_8015BCE0(track); break;
        case 0x5B:   result = fn_8015BCE8(track); break;
        case 0xC0C9: result = fn_8015BCF0(track); break;
        case 0xC0CA: result = fn_8015BCF8(track); break;
        case 0xC0CB: result = fn_8015BD00(track); break;
        case 0xC0CC: result = fn_8015BD08(track); break;
        case 0xC0CD: result = fn_8015BD10(track); break;
        case 0x5E:   result = fn_8015BD18(track); break;
        case 0xC0CF: result = fn_8015BD20(track); break;
        case 0x16:   result = fn_8015BD28(track); break;
        case 0x20:   result = fn_8015BD30(track); break;
        case 0x6A:   result = fn_8015BD38(track); break;
        case 0x6B:   result = fn_8015BD40(track); break;
        case 0xC0E4: result = fn_8015BD48(track); break;
        case 0xC0E5: result = fn_8015BD50(track); break;
        case 0xC080: result = fn_8015BEF8(track, arg); break;
        case 0xC081: result = fn_8015BF00(track, arg); break;
        case 0x67:   result = fn_8015BF08(track, arg); break;
        case 0xD:    result = fn_8015BF10(track, arg); break;
        case 0xC084: fn_8015C0A0(track); break;
        case 0xC029:
        case 0xC02A:
            track->_92++;
            track->_92++;
            break;
        case 0x13: track->_44 = 1; break;
        case 0x14: track->_44 = 0; break;
        case 0x23:
            fn_8015C11C(track);
            result = 1;
            break;
        case 0x24:
            fn_8015C224(track);
            result = 1;
            break;
        case 0x4E:   result = fn_8015BD58(track); break;
        case 0x4F:   result = fn_8015BD60(track); break;
        case 0x38:   result = fn_8015BD68(track); break;
        case 0x35:   result = fn_8015BD70(track); break;
        case 0x34:   result = fn_8015BD78(track); break;
        case 0x36:   result = fn_8015BD80(track); break;
        case 0xC207: result = fn_8015BD88(track); break;
        case 0xC208: result = fn_8015BD90(track); break;
        case 0x39:   result = fn_8015BD98(track); break;
        case 0x25:   result = fn_8015BDA0(track); break;
        case 0x31:   result = fn_8015BDA8(track); break;
        case 0x2E:   result = fn_8015BDB0(track); break;
        case 0x48:   result = fn_8015BDB8(track); break;
        case 0x4C:   result = fn_8015BDC0(track); break;
        case 0x44:   result = fn_8015BDC8(track); break;
        case 0x33:   result = fn_8015BDD0(track); break;
        case 0x32:   result = fn_8015BDD8(track); break;
        case 0x3C:   result = fn_8015BDE0(track); break;
        case 0x43:   result = fn_8015BDE8(track); break;
        case 0xC214: result = fn_8015BDF0(track); break;
        case 0xC215: result = fn_8015BDF8(track); break;
        case 0x3E:   result = fn_8015BE00(track); break;
        case 0x46:   result = fn_8015BE08(track); break;
        case 0x2F:   result = fn_8015BE10(track); break;
        case 0x3A:   result = fn_8015BE18(track); break;
        case 0x3D:   result = fn_8015BE20(track); break;
        case 0x4D:   result = fn_8015BE28(track); break;
        case 0x2B:   result = fn_8015BE30(track); break;
        case 0x37:   result = fn_8015BE38(track); break;
        case 0x3F:   result = fn_8015BE40(track); break;
        case 0x2C:   result = fn_8015BE48(track); break;
        case 0x40:   result = fn_8015BE50(track); break;
        case 0x49:   result = fn_8015BE58(track); break;
        case 0x42:   result = fn_8015BE60(track); break;
        case 0x4B:   result = fn_8015BE68(track); break;
        case 0x41:   result = fn_8015BE70(track); break;
        case 0xC226: result = fn_8015BE78(track); break;
        case 0x47:   result = fn_8015BE80(track); break;
        case 0x4A:   result = fn_8015BE88(track); break;
        case 0x26:   result = fn_8015BE90(track); break;
        case 0xC22A: result = fn_8015BE9C(track); break;
        case 0x45:   result = fn_8015BEA8(track); break;
        case 0xC22C: result = fn_8015BEB4(track); break;
        case 0x2D:   result = fn_8015BEC0(track); break;
        case 0xC22E: result = fn_8015BECC(track); break;
        case 0x30:   result = fn_8015BED8(track); break;
        case 0x29:   result = fn_8015BEE0(track); break;
        case 0x2A:   result = fn_8015BEE8(track); break;
        case 0x3B:   result = fn_8015BEF0(track); break;
        default:
            if (id == 0xFFFD) {
                result = fn_8015B65C(track);
            }
            break;
    }
    return result;
}

// TODO Draws `text` with a copy of the state of `track`, which then resumes where the text ended.
void Unk8048773C::fn_8015A840(Unk8015AAF0 *track, const void *text) {
    Unk8015AAF0 copy;
    copy._1C = 0;
    copy._08 = track->_2C;
    copy._0C = track->_30;
    copy._10 = track->_10;
    copy._12 = track->_12;
    copy._14 = track->_14;
    copy._5C = track->_5C;
    copy._60 = track->_60;
    copy._18 = track->_18;
    copy._19 = track->_19;
    copy._1A = track->_1A;
    copy._1E = track->_1E;
    copy._20 = track->_20;
    copy._22 = track->_22;
    copy._24 = track->_24;
    copy._1B = track->_1B;
    copy._26 = track->_26;
    copy._40 = track->_40;
    copy._34 = track->_34;
    copy._38 = track->_38;
    copy._3C = track->_3C;
    copy._5A = track->_5A;
    copy._59 = track->_59;
    copy._64 = 1;
    copy._44 = track->_44;
    for (int i = 0; i < 8; i++) {
        copy._68[i] = NULL;
    }
    copy._00 = text;
    if (text != NULL) {
        fn_8025032C(&copy);
        fn_80250388(&copy);
    }
    track->_2C = copy._2C;
    track->_30 = copy._30;
    track->_5C = copy._5C;
    track->_60 = copy._60;
}

// TODO Starts `nested` on `text` from the current state of `track`.
void Unk8048773C::fn_8015A98C(Unk8015AAF0 *track, Unk8015AAF0 *nested, const void *text) {
    nested->_08 = track->_2C;
    nested->_0C = track->_30;
    nested->_10 = track->_10;
    nested->_12 = track->_12;
    nested->_14 = track->_14;
    nested->_18 = track->_18;
    nested->_19 = track->_19;
    nested->_1A = track->_1A;
    nested->_1E = track->_1E;
    nested->_20 = track->_20;
    nested->_22 = track->_22;
    nested->_24 = track->_24;
    nested->_1C = 1;
    nested->_1B = track->_1B;
    nested->_26 = track->_26;
    nested->_40 = track->_40;
    nested->_34 = track->_34;
    nested->_38 = track->_38;
    nested->_3C = track->_3C;
    nested->_5A = track->_5A;
    nested->_59 = track->_59;
    nested->_64 = 1;
    nested->_44 = track->_44;
    for (int i = 0; i < 8; i++) {
        nested->_68[i] = NULL;
    }
    nested->_00 = text;
}

// TODO Advances `nested` and moves `track` along with it; returns 1 once the nested text is complete.
bool Unk8048773C::fn_8015AA6C(Unk8015AAF0 *track, Unk8015AAF0 *nested) {
    if (nested->_00 != NULL) {
        fn_8025032C(nested);
    }
    track->_2C = nested->_2C;
    track->_30 = nested->_30;
    if (nested->_1E == -1 && nested->_20 == -1) {
        nested->_64 = 1;
        return 1;
    }
    return 0;
}

// TODO Inserts `text`, at once or over several calls through a nested track; returns 1 once it is complete.
bool Unk8048773C::fn_8015AAF0(Unk8015AAF0 *track, const void *text) {
    if (text == NULL) {
        return 1;
    }
    if (track->_1E == -1) {
        fn_8015A840(track, text);
        return 1;
    }
    if (track->_68[track->_88] == NULL) {
        track->_68[track->_88] = (Unk8015AAF0 *)fn_8025033C(sizeof(Unk8015AAF0));
        fn_8015A98C(track, track->_68[track->_88], text);
    }
    bool result = fn_8015AA6C(track, track->_68[track->_88]);
    if (result == 1) {
        track->_88++;
    }
    return result;
}

// TODO Inserts `value` as digits: signed, unsigned, padded, hexadecimal, grouped or as a time, by `format`.
bool Unk8048773C::fn_8015ABD8(Unk8015AAF0 *track, u32 value, u32 format) {
    u16 text[20];
    u16 digits[20];
    u16 reversed[20];
    u16 number[20];
    s16 i;
    s16 pos;
    s16 count;
    s16 out;
    for (i = 0; i < 20; i++) {
        text[i] = 0;
        digits[i] = 0xFFFF;
        reversed[i] = 0xFFFF;
        number[i] = 0xFFFF;
    }

    switch (format) {
        case 0:
        case 7: {
            s32 signedValue = value;
            u32 negative = (signedValue >> 31) != 0;
            if (negative == 1) {
                signedValue = -signedValue;
            }
            for (pos = 9; pos >= 0; pos--) {
                reversed[pos] = signedValue % 10;
                signedValue /= 10;
                if (signedValue == 0) {
                    break;
                }
            }
            count = 0;
            if (negative == 1) {
                digits[count++] = 16;
            }
            for (; pos < 10; pos++, count++) {
                digits[count] = reversed[pos];
            }
            break;
        }
        case 1:
        case 8: {
            for (pos = 9; pos >= 0; pos--) {
                reversed[pos] = value % 10;
                value /= 10;
                if (value == 0) {
                    break;
                }
            }
            count = 0;
            for (; pos < 10; pos++, count++) {
                digits[count] = reversed[pos];
            }
            break;
        }
        case 2:
        case 9: {
            for (pos = 9; pos >= 0; pos--) {
                digits[pos] = value % 10;
                value /= 10;
            }
            break;
        }
        case 3:
        case 10: {
            for (pos = 7; pos >= 0; pos--) {
                digits[pos] = value & 0xF;
                value >>= 4;
            }
            break;
        }
        case 4:
        case 11: {
            for (pos = 9; pos >= 0; pos--) {
                reversed[pos] = value % 10;
                value /= 10;
                if (value == 0) {
                    break;
                }
            }
            count = 0;
            for (; pos < 10; pos++) {
                number[count] = reversed[pos];
                count++;
            }
            out = 0;
            for (i = 0; i < count; i++) {
                digits[out++] = number[i];
                int left = count - i - 1;
                if (left != 0 && left % 3 == 0) {
                    switch (fn_80058BA4()) {
                        case 1:
                        case 3: digits[out++] = 20; break;
                        case 2:
                        case 4:
                            if (count != 4) {
                                digits[out++] = 20;
                            }
                            break;
                        case 5:
                        default: digits[out++] = 17; break;
                    }
                }
            }
            break;
        }
        case 5:
        case 12: {
            u32 minutes;
            u32 hours = value / 3600;
            minutes = value % 3600 / 60;
            if (hours >= 1000) {
                digits[0] = digits[1] = digits[2] = 9;
                digits[3] = 19;
                digits[4] = 5;
                digits[5] = 9;
            } else {
                if (hours >= 100) {
                    digits[0] = hours / 100;
                } else {
                    digits[0] = 20;
                }
                if (hours >= 10) {
                    digits[1] = hours % 100 / 10;
                } else {
                    digits[1] = 20;
                }
                digits[2] = hours % 10;
                digits[3] = 19;
                digits[4] = minutes / 10;
                digits[5] = minutes % 10;
                for (pos = 0; pos < 2; pos++) {
                    if (digits[0] == 20) {
                        for (i = 0; i < 6; i++) {
                            digits[i] = digits[i + 1];
                        }
                    }
                }
            }
            break;
        }
    }

    for (i = 0; i < 20; i++) {
        if (digits[i] != 0xFFFF) {
            if (format < 6) {
                text[i] = lbl_803FC414[digits[i]];
            } else {
                text[i] = lbl_803FC3E8[digits[i]];
            }
        }
    }
    if (track->_1E == -1) {
        fn_8015A840(track, text);
        return 1;
    }
    if (track->_68[track->_88] == NULL) {
        track->_68[track->_88] = (Unk8015AAF0 *)fn_8025033C(sizeof(Unk8015AAF0));
        fn_8015A98C(track, track->_68[track->_88], text);
    }
    bool result = fn_8015AA6C(track, track->_68[track->_88]);
    if (result == 1) {
        track->_88++;
    }
    return result;
}

// TODO Up to fn_8015BF10: one function per control code, called by fn_801599A8.
bool Unk8048773C::fn_8015B65C(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _00);
}

bool Unk8048773C::fn_8015B664(Unk8015AAF0 *track) {
    return fn_8015ABD8(track, _10, 0);
}

bool Unk8048773C::fn_8015B670(Unk8015AAF0 *track) {
    return fn_8015ABD8(track, _10, 7);
}

bool Unk8048773C::fn_8015B67C(Unk8015AAF0 *track) {
    return fn_8015ABD8(track, _10, 1);
}

bool Unk8048773C::fn_8015B688(Unk8015AAF0 *track) {
    return fn_8015ABD8(track, _10, 8);
}

bool Unk8048773C::fn_8015B694(Unk8015AAF0 *track) {
    return fn_8015ABD8(track, _10, 2);
}

bool Unk8048773C::fn_8015B6A0(Unk8015AAF0 *track) {
    return fn_8015ABD8(track, _10, 9);
}

bool Unk8048773C::fn_8015B6AC(Unk8015AAF0 *track) {
    return fn_8015ABD8(track, _10, 3);
}

bool Unk8048773C::fn_8015B6B8(Unk8015AAF0 *track) {
    return fn_8015ABD8(track, _10, 10);
}

bool Unk8048773C::fn_8015B6C4(Unk8015AAF0 *track) {
    return fn_8015ABD8(track, _14, 0);
}

bool Unk8048773C::fn_8015B6D0(Unk8015AAF0 *track) {
    return fn_8015ABD8(track, _14, 7);
}

bool Unk8048773C::fn_8015B6DC(Unk8015AAF0 *track) {
    return fn_8015ABD8(track, _14, 1);
}

bool Unk8048773C::fn_8015B6E8(Unk8015AAF0 *track) {
    return fn_8015ABD8(track, _14, 8);
}

bool Unk8048773C::fn_8015B6F4(Unk8015AAF0 *track) {
    return fn_8015ABD8(track, _14, 2);
}

bool Unk8048773C::fn_8015B700(Unk8015AAF0 *track) {
    return fn_8015ABD8(track, _14, 9);
}

bool Unk8048773C::fn_8015B70C(Unk8015AAF0 *track) {
    return fn_8015ABD8(track, _14, 3);
}

bool Unk8048773C::fn_8015B718(Unk8015AAF0 *track) {
    return fn_8015ABD8(track, _14, 10);
}

bool Unk8048773C::fn_8015B724(Unk8015AAF0 *track) {
    return fn_8015ABD8(track, _18, 0);
}

bool Unk8048773C::fn_8015B730(Unk8015AAF0 *track) {
    return fn_8015ABD8(track, _18, 7);
}

bool Unk8048773C::fn_8015B73C(Unk8015AAF0 *track) {
    return fn_8015ABD8(track, _18, 1);
}

bool Unk8048773C::fn_8015B748(Unk8015AAF0 *track) {
    return fn_8015ABD8(track, _18, 8);
}

bool Unk8048773C::fn_8015B754(Unk8015AAF0 *track) {
    return fn_8015ABD8(track, _18, 2);
}

bool Unk8048773C::fn_8015B760(Unk8015AAF0 *track) {
    return fn_8015ABD8(track, _18, 9);
}

bool Unk8048773C::fn_8015B76C(Unk8015AAF0 *track) {
    return fn_8015ABD8(track, _18, 3);
}

bool Unk8048773C::fn_8015B778(Unk8015AAF0 *track) {
    return fn_8015ABD8(track, _18, 10);
}

bool Unk8048773C::fn_8015B784(Unk8015AAF0 *track) {
    return fn_8015ABD8(track, _1C, 0);
}

bool Unk8048773C::fn_8015B790(Unk8015AAF0 *track) {
    return fn_8015ABD8(track, _1C, 7);
}

bool Unk8048773C::fn_8015B79C(Unk8015AAF0 *track) {
    return fn_8015ABD8(track, _1C, 1);
}

bool Unk8048773C::fn_8015B7A8(Unk8015AAF0 *track) {
    return fn_8015ABD8(track, _1C, 8);
}

bool Unk8048773C::fn_8015B7B4(Unk8015AAF0 *track) {
    return fn_8015ABD8(track, _1C, 2);
}

bool Unk8048773C::fn_8015B7C0(Unk8015AAF0 *track) {
    return fn_8015ABD8(track, _1C, 9);
}

bool Unk8048773C::fn_8015B7CC(Unk8015AAF0 *track) {
    return fn_8015ABD8(track, _1C, 3);
}

bool Unk8048773C::fn_8015B7D8(Unk8015AAF0 *track) {
    return fn_8015ABD8(track, _1C, 10);
}

void Unk8048773C::fn_8015B7E4(Unk8015AAF0 *) {}

void Unk8048773C::fn_8015B7E8(Unk8015AAF0 *) {}

void Unk8048773C::fn_8015B7EC(Unk8015AAF0 *) {}

void Unk8048773C::fn_8015B7F0(Unk8015AAF0 *track, u16 index) {
    if (index != 0) {
        index--;
    }
    fn_80250370(track, index);
}

// TODO Counts _22 down from `arg1` once per call unless the home menu is active; returns 1 at the end.
// TODO Does not match yet: mHomeMenuActive is read twice, because GSvideo::_unkCondition1 is not const (0x9C bytes
// instead of 0x94).
bool Unk8048773C::fn_8015B80C(Unk8015AAF0 *track, u16 arg1, s16 arg2) {
    if (track->_1E == -1) {
        return 1;
    }
    if (track->_24 < arg2 && track->_22 == -1) {
        track->_24 = arg2;
        track->_22 = arg1;
    }
    if (track->_22 == -1) {
        return 1;
    }
    if (GSrender::sInstance->getHomeMenuActive() || GSrender::sInstance->_unkCondition1()) {
        return 0;
    }
    track->_22--;
    return 0;
}

void Unk8048773C::fn_8015B8A0(Unk8015AAF0 *track, u16 arg1) {
    track->_1A = arg1;
    fn_802503F0(track);
}

// TODO Sets the text color of `track` from a palette.
void Unk8048773C::fn_8015B8AC(Unk8015AAF0 *track, u16 index) {
    /* 0x803FC440 */ const u32 colors[] =
        {0xFFFFFFFF, 0xFF4682FF, 0x3CB4FFFF, 0xFFE628FF, 0x47FF25FF, 0xFFFFFFFF, 0x282828FF};
    if (index > 6) {
        index = 0;
    }
    track->_40 = colors[index];
}

void Unk8048773C::fn_8015B910(Unk8015AAF0 *track, u16 high, u16 low) {
    track->_40 = (high << 16) | low;
}

void Unk8048773C::fn_8015B91C(Unk8015AAF0 *track, u16 high, u16 low) {
    track->_38 = (high << 16) | low;
}

void Unk8048773C::fn_8015B928(Unk8015AAF0 *track, u16 high, u16 low) {
    track->_3C = (high << 16) | low;
}

void Unk8048773C::fn_8015B934(Unk8015AAF0 *track, u16 lengths, u16 *text) {
    u16 first[0x100];
    u16 second[0x100];
    u32 firstLength = (lengths >> 8) & 0xFF;
    u32 secondLength = lengths & 0xFF;
    track->_92 = firstLength;
    u32 i;
    for (i = 0; i < firstLength; i++) {
        first[i] = *text;
        text++;
    }
    first[i] = 0;
    for (i = 0; i < secondLength; i++) {
        second[i] = *text;
        text++;
    }
    second[i] = 0;
    switch (track->_18) {
        case 0:
        case 1:
        case 4: fn_80250400(track, first, second); break;
    }
}

void Unk8048773C::fn_8015BB14(Unk8015AAF0 *) {}

void Unk8048773C::fn_8015BB18(Unk8015AAF0 *) {}

bool Unk8048773C::fn_8015BB1C(Unk8015AAF0 *track) {
    return fn_8015ABD8(track, _28, 4);
}

bool Unk8048773C::fn_8015BB28(Unk8015AAF0 *track) {
    return fn_8015ABD8(track, _28, 11);
}

bool Unk8048773C::fn_8015BB34(Unk8015AAF0 *track) {
    return fn_8015ABD8(track, _2C, 4);
}

bool Unk8048773C::fn_8015BB40(Unk8015AAF0 *track) {
    return fn_8015ABD8(track, _2C, 11);
}

bool Unk8048773C::fn_8015BB4C(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _30);
}

bool Unk8048773C::fn_8015BB54(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _34);
}

bool Unk8048773C::fn_8015BB5C(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _38);
}

bool Unk8048773C::fn_8015BB64(Unk8015AAF0 *track) {
    return fn_8015ABD8(track, _3C, 5);
}

bool Unk8048773C::fn_8015BB70(Unk8015AAF0 *track) {
    return fn_8015ABD8(track, _3C, 12);
}

void Unk8048773C::fn_8015BB7C(Unk8015AAF0 *) {}

bool Unk8048773C::fn_8015BB80(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _44);
}

bool Unk8048773C::fn_8015BB88(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _48);
}

bool Unk8048773C::fn_8015BB90(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _4C);
}

void Unk8048773C::fn_8015BB98(Unk8015AAF0 *) {}

bool Unk8048773C::fn_8015BB9C(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, fn_8015F6E0()->_00010._00);
}

bool Unk8048773C::fn_8015BBE8(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _5C);
}

bool Unk8048773C::fn_8015BBF0(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _60);
}

bool Unk8048773C::fn_8015BBF8(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _64);
}

bool Unk8048773C::fn_8015BC00(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _68);
}

bool Unk8048773C::fn_8015BC08(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _6C);
}

bool Unk8048773C::fn_8015BC10(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _70);
}

bool Unk8048773C::fn_8015BC18(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _74);
}

bool Unk8048773C::fn_8015BC20(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _78);
}

bool Unk8048773C::fn_8015BC28(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _7C);
}

bool Unk8048773C::fn_8015BC30(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _80);
}

bool Unk8048773C::fn_8015BC38(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _84);
}

bool Unk8048773C::fn_8015BC40(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _88);
}

bool Unk8048773C::fn_8015BC48(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _8C);
}

bool Unk8048773C::fn_8015BC50(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _90);
}

void Unk8048773C::fn_8015BC58(Unk8015AAF0 *) {}

void Unk8048773C::fn_8015BC5C(Unk8015AAF0 *track) {
    if (track->_1E != -1 && lbl_8063EFF0 != 0) {
        fn_8000B210(lbl_8063EFF0, 0, 1.f);
    }
}

void Unk8048773C::fn_8015BC84(Unk8015AAF0 *track) {
    if (track->_1E != -1 && lbl_8063EFF0 != 0) {
        fn_8000B46C(lbl_8063EFF0, 0);
    }
}

bool Unk8048773C::fn_8015BCA8(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _94);
}

bool Unk8048773C::fn_8015BCB0(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _98);
}

bool Unk8048773C::fn_8015BCB8(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _9C);
}

bool Unk8048773C::fn_8015BCC0(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _A0);
}

bool Unk8048773C::fn_8015BCC8(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _A4);
}

bool Unk8048773C::fn_8015BCD0(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _A8);
}

bool Unk8048773C::fn_8015BCD8(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _AC);
}

bool Unk8048773C::fn_8015BCE0(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _B0);
}

bool Unk8048773C::fn_8015BCE8(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _B4);
}

bool Unk8048773C::fn_8015BCF0(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _B8);
}

bool Unk8048773C::fn_8015BCF8(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _BC);
}

bool Unk8048773C::fn_8015BD00(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _C0);
}

bool Unk8048773C::fn_8015BD08(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _C4);
}

bool Unk8048773C::fn_8015BD10(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _C8);
}

bool Unk8048773C::fn_8015BD18(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _CC);
}

bool Unk8048773C::fn_8015BD20(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _D0);
}

bool Unk8048773C::fn_8015BD28(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _D4);
}

bool Unk8048773C::fn_8015BD30(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _D8);
}

bool Unk8048773C::fn_8015BD38(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _DC);
}

bool Unk8048773C::fn_8015BD40(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _E0);
}

bool Unk8048773C::fn_8015BD48(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _E4);
}

bool Unk8048773C::fn_8015BD50(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _E8);
}

bool Unk8048773C::fn_8015BD58(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _EC);
}

bool Unk8048773C::fn_8015BD60(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _F0);
}

bool Unk8048773C::fn_8015BD68(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _F4);
}

bool Unk8048773C::fn_8015BD70(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _F8);
}

bool Unk8048773C::fn_8015BD78(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _FC);
}

bool Unk8048773C::fn_8015BD80(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _100);
}

bool Unk8048773C::fn_8015BD88(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _104);
}

bool Unk8048773C::fn_8015BD90(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _108);
}

bool Unk8048773C::fn_8015BD98(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _10C);
}

bool Unk8048773C::fn_8015BDA0(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _110);
}

bool Unk8048773C::fn_8015BDA8(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _114);
}

bool Unk8048773C::fn_8015BDB0(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _118);
}

bool Unk8048773C::fn_8015BDB8(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _11C);
}

bool Unk8048773C::fn_8015BDC0(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _120);
}

bool Unk8048773C::fn_8015BDC8(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _124);
}

bool Unk8048773C::fn_8015BDD0(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _128);
}

bool Unk8048773C::fn_8015BDD8(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _12C);
}

bool Unk8048773C::fn_8015BDE0(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _130);
}

bool Unk8048773C::fn_8015BDE8(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _134);
}

bool Unk8048773C::fn_8015BDF0(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _138);
}

bool Unk8048773C::fn_8015BDF8(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _13C);
}

bool Unk8048773C::fn_8015BE00(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _140);
}

bool Unk8048773C::fn_8015BE08(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _144);
}

bool Unk8048773C::fn_8015BE10(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _148);
}

bool Unk8048773C::fn_8015BE18(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _14C);
}

bool Unk8048773C::fn_8015BE20(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _150);
}

bool Unk8048773C::fn_8015BE28(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _154);
}

bool Unk8048773C::fn_8015BE30(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _158);
}

bool Unk8048773C::fn_8015BE38(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _15C);
}

bool Unk8048773C::fn_8015BE40(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _160);
}

bool Unk8048773C::fn_8015BE48(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _164);
}

bool Unk8048773C::fn_8015BE50(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _168);
}

bool Unk8048773C::fn_8015BE58(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _16C);
}

bool Unk8048773C::fn_8015BE60(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _170);
}

bool Unk8048773C::fn_8015BE68(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _174);
}

bool Unk8048773C::fn_8015BE70(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _178);
}

bool Unk8048773C::fn_8015BE78(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _17C);
}

bool Unk8048773C::fn_8015BE80(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _180);
}

bool Unk8048773C::fn_8015BE88(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _184);
}

bool Unk8048773C::fn_8015BE90(Unk8015AAF0 *track) {
    return fn_8015ABD8(track, _198, 1);
}

bool Unk8048773C::fn_8015BE9C(Unk8015AAF0 *track) {
    return fn_8015ABD8(track, _198, 8);
}

bool Unk8048773C::fn_8015BEA8(Unk8015AAF0 *track) {
    return fn_8015ABD8(track, _19C, 1);
}

bool Unk8048773C::fn_8015BEB4(Unk8015AAF0 *track) {
    return fn_8015ABD8(track, _19C, 8);
}

bool Unk8048773C::fn_8015BEC0(Unk8015AAF0 *track) {
    return fn_8015ABD8(track, _1A0, 4);
}

bool Unk8048773C::fn_8015BECC(Unk8015AAF0 *track) {
    return fn_8015ABD8(track, _1A0, 11);
}

bool Unk8048773C::fn_8015BED8(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _188);
}

bool Unk8048773C::fn_8015BEE0(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _18C);
}

bool Unk8048773C::fn_8015BEE8(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _190);
}

bool Unk8048773C::fn_8015BEF0(Unk8015AAF0 *track) {
    return fn_8015AAF0(track, _194);
}

bool Unk8048773C::fn_8015BEF8(Unk8015AAF0 *track, s16 arg1) {
    return fn_8015BF18(track, arg1);
}

bool Unk8048773C::fn_8015BF00(Unk8015AAF0 *track, s16 arg1) {
    return fn_8015BF18(track, arg1);
}

bool Unk8048773C::fn_8015BF08(Unk8015AAF0 *track, s16 arg1) {
    return fn_8015BF18(track, arg1);
}

bool Unk8048773C::fn_8015BF10(Unk8015AAF0 *track, s16 arg1) {
    return fn_8015BF18(track, arg1);
}

// TODO Waits for a button press before the message goes on; returns 1 when nothing is left to draw after it.
bool Unk8048773C::fn_8015BF18(Unk8015AAF0 *track, s16) {
    if (track->_5A != 0) {
        u32 pressed = fn_80059A6C(0x10000000, lbl_8048773C._1B8, 0, 1);
        if (track->_1E == -1) {
            pressed = 0;
        }
        if (pressed == 0) {
            if (_1A4 == NULL) {
                _1A4 = fn_8005A9F8(0x20);
            }
            if (_1A4 != NULL) {
                fn_8015D038(track);
            }
        } else {
            if (track->_8C[0] == 0xFFFF && track->_8C[1] == 0xFFFE) {
                track->_8C += 2;
            }
            if (track->_8C[0] == 0xFFFF && track->_8C[1] == 0xFFFF) {
                return 1;
            }
            track->_00 = track->_8C;
            track->_1C = 1;
            track->_24 = -1;
            track->_48 = track->_34;
            track->_4C = track->_38;
            track->_50 = track->_3C;
            track->_54 = track->_40;
            track->_58 = track->_44;
            fn_80250388(track);
            return 0;
        }
    } else {
        track->_2C = track->_08;
        track->_30 = track->_0C;
        if (track->_8C[0] == 0xFFFF && track->_8C[1] == 0xFFFE) {
            track->_92++;
            track->_92++;
        }
        return 1;
    }
    return 0;
}

// TODO Name: the handler of control code 0xC084.
void Unk8048773C::fn_8015C0A0(Unk8015AAF0 *) {}

/* 0x8041E9B8 */ static Unk8041E9B8 lbl_8041E9B8[10] = {
    {4, 8, 6, 13},
    {4, 4, 6,  9},
    {1, 1, 3,  4},
    {4, 8, 6, 13},
    {4, 4, 6,  9},
    {1, 1, 3,  4},
    {4, 4, 6,  9},
    {1, 1, 3,  4},
    {4, 4, 6,  9},
    {1, 1, 3,  4},
};

/* 0x8041EA08 */ static s32 lbl_8041EA08[8] = {0x28, 0x27, 0x26, 0x28, 0x27, 0x26, 0x27, 0x26};

/* 0x8041EA28 */ static Unk8041EA28 lbl_8041EA28[8] = {
    {20.f, 24.f, 20.f},
    {16.f, 19.f, 16.f},
    {11.f, 14.f, 11.f},
    {20.f, 24.f, 20.f},
    {16.f, 19.f, 16.f},
    {11.f, 14.f, 11.f},
    {16.f, 19.f, 16.f},
    {11.f, 14.f, 11.f},
};

/* 0x8041EA88 */ static u32 lbl_8041EA88[80] = {
    0x3D3, 0x3D4, 0x3D5, 0x3D6, 0x3D7, 0x3D8, 0x3D9, 0x3DA, 0x3DB, 0x3DC, 0x3DD,  0x3DE,  0x3E0, 0x3E1, 0x3E2, 0x3E3,
    0x3E4, 0x3E5, 0x3E6, 0x3E7, 0x3E8, 0x3E9, 0x3EA, 0x3EB, 0x13,  0x14,  0xC080, 0xC081, 0x67,  0xD,   0,     0x40C,
    0x40D, 0x40E, 0x40F, 0x410, 0x411, 0x412, 0x413, 0x414, 0x415, 0x416, 0x417,  0,      0,     0,     0x23,  0x24,
};

// TODO Draws a texture chosen by `_18` of `track`, with the alpha of its color.
void fn_8015C0A4(Unk8015AAF0 *track, f32 left, f32 right, f32 top, f32 bottom) {
    u32 color = 0xFFFFFF00 | (track->_14 & 0xFF);
    Unk80058FD4 quad;
    quad._00[0] = quad._00[3] = left;
    quad._00[1] = quad._00[2] = right;
    quad._10[0] = quad._10[1] = top;
    quad._10[2] = quad._10[3] = bottom;
    fn_8005AF78(fn_8005A9F8(lbl_8041EA08[track->_18]), &quad, color, NULL);
}

// TODO Draws the texture of fn_8015C0A4 ten times in a row; control code handler.
void Unk8048773C::fn_8015C11C(Unk8015AAF0 *track) {
    for (u32 i = 0; i < 10; i++) {
        f32 left = track->_2C;
        f32 right = left + lbl_8041EA28[track->_18]._0;
        f32 top = track->_30;
        f32 bottom = top + lbl_8041EA28[track->_18]._4;
        if (track->_5A != 0) {
            fn_8015C0A4(track, left, right, top, bottom);
        }
        track->_2C += lbl_8041EA28[track->_18]._8;
    }
}

// TODO Draws the texture of fn_8015C0A4 once; control code handler.
void Unk8048773C::fn_8015C224(Unk8015AAF0 *track) {
    f32 left = track->_2C;
    f32 right = left + lbl_8041EA28[track->_18]._0;
    f32 top = track->_30;
    f32 bottom = top + lbl_8041EA28[track->_18]._4;
    if (track->_5A != 0) {
        fn_8015C0A4(track, left, right, top, bottom);
    }
    track->_2C += lbl_8041EA28[track->_18]._8;
}

// TODO Sets the value that the control code `id` inserts into messages: a text or a number, depending on the code.
void fn_8015C308(s32 id, const void *value) {
    lbl_8048773C.fn_80158E50(id, value);
}

// TODO Runs the control code of `track`; main.cpp registers this function with the message object lbl_80497FEC.
void fn_8015C320(Unk8015AAF0 *track) {
    track->_96 = lbl_8048773C.fn_801599A8(track);
}

// TODO Looks up `id` for the message object lbl_80497FEC, with which main.cpp registers this function.
u32 fn_8015C35C(s32 id) {
    switch (id) {
        case 0x1E: lbl_8048773C.fn_8015C46C(); return 0;
        case 0x2B:
            if (lbl_8048773C._1AC == NULL) {
                lbl_8048773C._1AC = fn_8005A9F8(0x21);
            }
            return (u32)lbl_8048773C._1AC;
        case 0x2C:
            if (lbl_8048773C._1B0 == NULL) {
                lbl_8048773C._1B0 = fn_8005A9F8(0x22);
            }
            return (u32)lbl_8048773C._1B0;
        case 0x2D:
            if (lbl_8048773C._1B4 == NULL) {
                lbl_8048773C._1B4 = fn_8005A9F8(0x23);
            }
            return (u32)lbl_8048773C._1B4;
    }
    if (id >= 48) {
        return 0;
    }
    return lbl_8041EA88[id];
}

// TODO Resets the drawing state; fn_8023C814 is the constructor of GSvertexFormat, not declared in gs yet.
void Unk8048773C::fn_8015C46C() {
    _1A4 = NULL;
    void *format = operator new(sizeof(GSvertexFormat));
    if (format != NULL) {
        format = fn_8023C814(format, 0, 3, 0, 0, 1, 5, 1, 1, 4);
    }
    _1A8 = (GSvertexFormat *)format;
    _1AC = NULL;
    _1B0 = NULL;
    _1B4 = NULL;
    _1B8 = 0;
}

// TODO Draws `message` in one of the standard message windows.
void fn_8015C4F4(s32 arg0, u32 message) {
    if (message == 0xFFFFFFFF) {
        message = 0;
    }
    switch (arg0) {
        case 0:
            lbl_8048773C.fn_8015C7D4(32.f, 488.f, 324.f, 432.f);
            fn_80250134(message, 40, 340, 0, 0, 0xFFFFFFFF);
            break;
        case 1:
            lbl_8048773C.fn_8015C7D4(32.f, 607.f, 324.f, 432.f);
            fn_80250134(message, 40, 340, 0, 0, 0xFFFFFFFF);
            break;
        case 2:
            lbl_8048773C.fn_8015C7D4(32.f, 510.f, 340.f, 429.f);
            fn_80250134(message, 40, 356, 0, 0, 0xFFFFFFFF);
            break;
        case 3:
            lbl_8048773C.fn_8015C7D4(32.f, 607.f, 340.f, 429.f);
            fn_80250134(message, 40, 356, 0, 0, 0xFFFFFFFF);
            break;
        case 4:
            lbl_8048773C.fn_8015C7D4(32.f, 607.f, 187.f, 292.f);
            fn_80250134(message, 40, 203, 0, 0, 0xFFFFFFFF);
            break;
        case 5:
            lbl_8048773C.fn_8015C7D4(20.f, 600.f, 180.f, 350.f);
            fn_80250134(message, 40, 203, 0, 0, 0xFFFFFFFF);
            break;
        case 6:
            lbl_8048773C.fn_8015C7D4(60.f, 560.f, 180.f, 250.f);
            fn_80250134(message, 40, 203, 500, 35, 0xFFFFFFFF);
            break;
        case 9: {
            lbl_8048773C.fn_8015C7D4(32.f, 607.f, 308.f, 429.f);
            s32 x = 40;
            if (GSrender::sInstance->get_7a() != 0) {
                x = 56;
            }
            fn_80250134(message, x, 324, 0, 0, 0xFFFFFFFF);
            break;
        }
    }
}

// TODO Draws `message` in a window with the given bounds.
void fn_8015C73C(u32 message, f32 left, f32 right, f32 top, f32 bottom) {
    lbl_8048773C.fn_8015C7D4(left, right, top, bottom);
    fn_80250134(message, 8.f + left, 16.f + top, 0, 0, 0xFFFFFFFF);
}

// TODO Draws a message window: its middle, four edges and four corners.
void Unk8048773C::fn_8015C7D4(f32 left, f32 right, f32 top, f32 bottom) {
    if (_1AC == NULL) {
        _1AC = fn_8005A9F8(0x21);
    }
    if (_1B0 == NULL) {
        _1B0 = fn_8005A9F8(0x22);
    }
    if (_1B4 == NULL) {
        _1B4 = fn_8005A9F8(0x23);
    }
    if (_1AC != NULL && _1B0 != NULL && _1B4 != NULL) {
        Unk80058FD4 quad;
        Unk8005AF78 texCoords;
        quad._00[0] = quad._00[3] = left + 8.f;
        quad._00[1] = quad._00[2] = right - 8.f;
        quad._10[0] = quad._10[1] = top + 8.f;
        quad._10[2] = quad._10[3] = bottom - 8.f;
        texCoords._0[0][0] = 0.f;
        texCoords._0[1][0] = 1.f;
        texCoords._0[2][0] = 1.f;
        texCoords._0[3][0] = 0.f;
        texCoords._0[0][1] = 0.f;
        texCoords._0[1][1] = 0.f;
        texCoords._0[2][1] = 1.f;
        texCoords._0[3][1] = 1.f;
        fn_8005AF78(_1B4, &quad, 0xFFFFFFA0, &texCoords);

        quad._00[0] = quad._00[3] = left + 8.f;
        quad._00[1] = quad._00[2] = right - 8.f;
        quad._10[0] = quad._10[1] = top;
        quad._10[2] = quad._10[3] = top + 8.f;
        texCoords._0[0][0] = 0.f;
        texCoords._0[1][0] = 1.f;
        texCoords._0[2][0] = 1.f;
        texCoords._0[3][0] = 0.f;
        texCoords._0[0][1] = 0.f;
        texCoords._0[1][1] = 0.f;
        texCoords._0[2][1] = 1.f;
        texCoords._0[3][1] = 1.f;
        fn_8005AF78(_1B0, &quad, 0xFFFFFFA0, &texCoords);

        quad._00[0] = quad._00[3] = left + 8.f;
        quad._00[1] = quad._00[2] = right - 8.f;
        quad._10[0] = quad._10[1] = bottom - 8.f;
        quad._10[2] = quad._10[3] = bottom;
        texCoords._0[0][0] = 0.f;
        texCoords._0[1][0] = 1.f;
        texCoords._0[2][0] = 1.f;
        texCoords._0[3][0] = 0.f;
        texCoords._0[0][1] = 1.f;
        texCoords._0[1][1] = 1.f;
        texCoords._0[2][1] = 0.f;
        texCoords._0[3][1] = 0.f;
        fn_8005AF78(_1B0, &quad, 0xFFFFFFA0, &texCoords);

        quad._00[0] = quad._00[3] = left;
        quad._00[1] = quad._00[2] = left + 8.f;
        quad._10[0] = quad._10[1] = top + 8.f;
        quad._10[2] = quad._10[3] = bottom - 8.f;
        texCoords._0[0][0] = 1.f;
        texCoords._0[1][0] = 1.f;
        texCoords._0[2][0] = 0.f;
        texCoords._0[3][0] = 0.f;
        texCoords._0[0][1] = 0.f;
        texCoords._0[1][1] = 1.f;
        texCoords._0[2][1] = 1.f;
        texCoords._0[3][1] = 0.f;
        fn_8005AF78(_1B0, &quad, 0xFFFFFFA0, &texCoords);

        quad._00[0] = quad._00[3] = right - 8.f;
        quad._00[1] = quad._00[2] = right;
        quad._10[0] = quad._10[1] = top + 8.f;
        quad._10[2] = quad._10[3] = bottom - 8.f;
        texCoords._0[0][0] = 0.f;
        texCoords._0[1][0] = 0.f;
        texCoords._0[2][0] = 1.f;
        texCoords._0[3][0] = 1.f;
        texCoords._0[0][1] = 1.f;
        texCoords._0[1][1] = 0.f;
        texCoords._0[2][1] = 0.f;
        texCoords._0[3][1] = 1.f;
        fn_8005AF78(_1B0, &quad, 0xFFFFFFA0, &texCoords);

        quad._00[0] = quad._00[3] = left;
        quad._00[1] = quad._00[2] = left + 8.f;
        quad._10[0] = quad._10[1] = top;
        quad._10[2] = quad._10[3] = top + 8.f;
        texCoords._0[0][0] = 0.f;
        texCoords._0[1][0] = 1.f;
        texCoords._0[2][0] = 1.f;
        texCoords._0[3][0] = 0.f;
        texCoords._0[0][1] = 0.f;
        texCoords._0[1][1] = 0.f;
        texCoords._0[2][1] = 1.f;
        texCoords._0[3][1] = 1.f;
        fn_8005AF78(_1AC, &quad, 0xFFFFFFA0, &texCoords);

        quad._00[0] = quad._00[3] = right - 8.f;
        quad._00[1] = quad._00[2] = right;
        quad._10[0] = quad._10[1] = top;
        quad._10[2] = quad._10[3] = top + 8.f;
        texCoords._0[0][0] = 1.f;
        texCoords._0[1][0] = 0.f;
        texCoords._0[2][0] = 0.f;
        texCoords._0[3][0] = 1.f;
        texCoords._0[0][1] = 0.f;
        texCoords._0[1][1] = 0.f;
        texCoords._0[2][1] = 1.f;
        texCoords._0[3][1] = 1.f;
        fn_8005AF78(_1AC, &quad, 0xFFFFFFA0, &texCoords);

        quad._00[0] = quad._00[3] = left;
        quad._00[1] = quad._00[2] = left + 8.f;
        quad._10[0] = quad._10[1] = bottom - 8.f;
        quad._10[2] = quad._10[3] = bottom;
        texCoords._0[0][0] = 0.f;
        texCoords._0[1][0] = 1.f;
        texCoords._0[2][0] = 1.f;
        texCoords._0[3][0] = 0.f;
        texCoords._0[0][1] = 1.f;
        texCoords._0[1][1] = 1.f;
        texCoords._0[2][1] = 0.f;
        texCoords._0[3][1] = 0.f;
        fn_8005AF78(_1AC, &quad, 0xFFFFFFA0, &texCoords);

        quad._00[0] = quad._00[3] = right - 8.f;
        quad._00[1] = quad._00[2] = right;
        quad._10[0] = quad._10[1] = bottom - 8.f;
        quad._10[2] = quad._10[3] = bottom;
        texCoords._0[0][0] = 1.f;
        texCoords._0[1][0] = 0.f;
        texCoords._0[2][0] = 0.f;
        texCoords._0[3][0] = 1.f;
        texCoords._0[0][1] = 1.f;
        texCoords._0[1][1] = 1.f;
        texCoords._0[2][1] = 0.f;
        texCoords._0[3][1] = 0.f;
        fn_8005AF78(_1AC, &quad, 0xFFFFFFA0, &texCoords);
    }
}

// TODO Sets the value of the control code `id` to the last `digitCount` digits of `value`, zero-padded.
void fn_8015CC78(u32 value, s16 digitCount, s32 id, s32 arg3) {
    u16 *text = lbl_8048773C._1BA[lbl_8048773C._BBA & 0x3F];
    lbl_8048773C._BBA++;
    u16 digits[20];
    for (s16 i = 0; i < 20; i++) {
        text[i] = 0xFFFF;
        digits[i] = 0xFFFF;
    }
    for (s16 pos = digitCount - 1; pos >= 0; pos--) {
        digits[pos] = value % 10;
        value /= 10;
    }
    for (s16 i = 0; i < 20; i++) {
        if (digits[i] != 0xFFFF) {
            if (arg3 != 0) {
                text[i] = lbl_803FC414[digits[i]];
            } else {
                text[i] = lbl_803FC3E8[digits[i]];
            }
        }
    }
    fn_8015C308(id, text);
}

/* 0x8041EBF0 */ static s32 lbl_8041EBF0[7] = {0x41, 0x42, 0x43, 0x44, 0x43, 0x42, 0x41};

// TODO Draws the animated cursor that shows that the message waits for a button press.
void Unk8048773C::fn_8015D038(Unk8015AAF0 *track) {
    /* 0x8063EFF4 */ static u8 sTimer = 0;
    /* 0x8063EFF5 */ static u8 sFrame = 0;
    GScolor<u8> color(255, 255, 255, 255);
    if (sTimer >= 8) {
        sFrame++;
        if (sFrame == 7) {
            sFrame = 0;
        }
        sTimer = 0;
    }
    sTimer++;
    GStexture *texture = fn_8005A9F8(lbl_8041EBF0[sFrame]);
    s16 left = track->_2C + lbl_8041E9B8[track->_18]._0;
    s16 right = left + 18;
    s16 top = track->_30 + lbl_8041E9B8[track->_18]._2;
    s16 bottom = top + 18;
    GSrender::sInstance->setTexture(0, texture);
    GSrender::sInstance->setCullMode(GX_CULL_BACK);
    GSrender::sInstance->setBlend(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA);
    fn_802380BC(GSrender::sInstance, _1A8);
    GSrender::sInstance->setEfbUpdate(true, true, false);
    GSrender::sInstance->setAlphaCompare(true, GX_ALWAYS, 0);
    GSrender::sInstance->setZCompare(false, GX_LEQUAL);
    GSrender::sInstance->fn_8023352C(4);
    GXPosition2s16(left, top);
    GXColor1u32(*reinterpret_cast<u32 *>(&color));
    GXTexCoord2f32(0.f, 0.f);
    GXPosition2s16(right, top);
    GXColor1u32(*reinterpret_cast<u32 *>(&color));
    GXTexCoord2f32(1.f, 0.f);
    GXPosition2s16(right, bottom);
    GXColor1u32(*reinterpret_cast<u32 *>(&color));
    GXTexCoord2f32(1.f, 1.f);
    GXPosition2s16(left, bottom);
    GXColor1u32(*reinterpret_cast<u32 *>(&color));
    GXTexCoord2f32(0.f, 1.f);
    GSrender::sInstance->fn_80233580();
}

// TODO Name: fn_80060B30 gives it the player who chooses, or 0, for its message, and 0 after. fn_8015BF18 passes it to
// fn_80059A6C after the button mask.
void fn_8015D340(u8 arg0) {
    lbl_8048773C._1B8 = arg0;
}

// TODO Sets the first argument that fn_8015BC5C and fn_8015BC84 pass to unit 8000ADC0.
void fn_8015D350(s32 arg0) {
    lbl_8063EFF0 = arg0;
}
