#include ".unsorted/80249D38.hpp"

#include "gs/GSmem.hpp"
#include "gs/GSrender.hpp"

#include <string.h>

#include "common.hpp"

extern "C" {
// TODO Replace with proper imports: the constructor of GSvertexFormat, a method of GSrender, a function that returns
// the vertex format of the given kind and a setter of GStexture
void *
fn_8023C814(void *format, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9);
void fn_802380BC(GSrender *render, GSvertexFormat *format);
GSvertexFormat *fn_8023CF30(u8 arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4, u8 arg5, u8 arg6, u32 arg7, u32 arg8);
void fn_8023E36C(GStexture *texture, GXTexWrapMode wrapS, GXTexWrapMode wrapT);
}

// Kinds of control codes, the high four bits of the unit that follows 0xFFFF.
#define CODE_KIND(code) ((code) & 0xF000)

/* 0x803FD8C8 */ static const s16 lbl_803FD8C8[10] = {24, 20, 15, 24, 20, 15, 20, 15, 20, 15};
/* 0x803FD8DC */ static const s16 lbl_803FD8DC[10] = {37, 31, 17, 37, 31, 17, 31, 17, 31, 17};
/* 0x803FD8F0 */ static const u16 lbl_803FD8F0[10] = {22, 18, 13, 22, 18, 13, 18, 13, 18, 13};
/* 0x803FD904 */ static const u8 lbl_803FD904[10] = {22, 18, 13, 22, 18, 13, 18, 13, 18, 13};
/* 0x803FD910 */ static const u16 lbl_803FD910[10] = {4, 4, 2, 4, 4, 2, 4, 2, 4, 2};

// clang-format off
/* 0x80424A80 */ static u16 lbl_80424A80[6][8] = {
    {0x4C, 0x76}, {0x4C, 0x76}, {0x4C, 0x76, 0x2E}, {0x4E, 0x2E}, {0x4C, 0x2E}, {0x4E, 0x76, 0x2E},
};
/* 0x80424AE0 */ static u16 lbl_80424AE0[6][8] = {
    {0x4E, 0x6F, 0x2E}, {0x4E, 0x6F, 0x2E}, {0x4E, 0x72, 0x2E}, {0x4E, 0xB0}, {0x4E, 0xB0}, {0x4E, 0x2E, 0xBA},
};
/* 0x80424B40 */ static u16 lbl_80424B40[6][8] = {
    {0x48, 0x50}, {0x48, 0x50}, {0x4B, 0x50}, {0x50, 0x56}, {0x50, 0x53}, {0x50, 0x53},
};
/* 0x80424BA0 */ static u16 lbl_80424BA0[6][8] = {
    {0x50, 0x50}, {0x50, 0x50}, {0x41, 0x50}, {0x50, 0x50}, {0x50, 0x50}, {0x50, 0x50},
};
// clang-format on
/* 0x80424C00 */ static f32 lbl_80424C00[10][4] = {
    {10.0f, 20.0f, 16.0f, 16.0f},
    {10.0f, 20.0f, 12.0f, 16.0f},
    {10.0f, 20.0f,  8.0f, 18.0f},
    {10.0f, 20.0f, 16.0f, 16.0f},
    {10.0f, 20.0f, 12.0f, 16.0f},
    {10.0f, 20.0f,  8.0f, 18.0f},
    {10.0f, 20.0f, 12.0f, 16.0f},
    {10.0f, 20.0f,  8.0f, 18.0f},
    {10.0f, 20.0f, 12.0f, 16.0f},
    {10.0f, 20.0f,  8.0f, 18.0f},
};
/* 0x80424CA0 */ static u16 lbl_80424CA0[16] = {
    0x0000,
    0x2111,
    0x4111,
    0x6111,
    0x8842,
    0x9084,
    0xA108,
    0xB18C,
    0xC210,
    0xD294,
    0xE318,
    0xF39C,
    0xF39C,
    0x6EEE,
    0x4EEE,
    0x2EEE,
};

/* 0x80497FEC */ Unk80249D38 lbl_80497FEC;
/* 0x804FD4A0 */ static u16 lbl_804FD4A0[256];
/* 0x804FD6A0 */ static u8 lbl_804FD6A0[0x200];
/* 0x804FD8A0 */ static u16 lbl_804FD8A0[256];

/* 0x8063D9A8 */ static u16 lbl_8063D9A8 = 0xC100;
/* 0x8063D9AA */ static u16 lbl_8063D9AA = 0xC101;
/* 0x8063D9AC */ static u16 lbl_8063D9AC = 0xC080;
/* 0x8063D9AE */ static u16 lbl_8063D9AE = 0xC081;
/* 0x8063D9B0 */ static u16 lbl_8063D9B0 = 0xC082;
/* 0x8063D9B2 */ static u16 lbl_8063D9B2 = 0xC083;
/* 0x8063D9B4 */ static u16 lbl_8063D9B4 = 0xC7FF;
/* 0x8063D9B6 */ static u16 lbl_8063D9B6 = 0xC7FE;
/* 0x8063D9B8 */ static u8 lbl_8063D9B8 = 1;

/* 0x8063F8CE */ static u8 lbl_8063F8CE;
/* 0x8063F8D0 */ static u16 *lbl_8063F8D0;
/* 0x8063F8D4 */ static s16 lbl_8063F8D4;
/* 0x8063F8D6 */ static u8 lbl_8063F8D6;
/* 0x8063F8D8 */ static f32 lbl_8063F8D8;
/* 0x8063F8DC */ static s32 lbl_8063F8DC;
/* 0x8063F8E0 */ static s32 lbl_8063F8E0;
/* 0x8063F8E4 */ static u8 lbl_8063F8E4;

// TODO Name: puts a unit in the output of fn_8024B364, and counts it.
static inline void putUnit(u16 unit) {
    if (lbl_8063F8D0 != NULL) {
        *lbl_8063F8D0 = unit;
        lbl_8063F8D0++;
    }
    lbl_8063F8D4++;
}

// TODO Name: sets the texts, the glyphs and the callbacks, and makes the textures and the vertex formats.
void Unk80249D38::fn_80249D38(const u16 *glyphs,
                              u32 *messageIndex,
                              Unk80249D38Callback0 arg2,
                              Unk80249D38Callback1 arg3,
                              Unk80249D38Callback2 arg4,
                              u16 *heights,
                              s16 *lineHeights) {
    if (_D2C != NULL) {
        fn_8024FF4C(_D2C);
        _D2C = NULL;
    }
    if (_D38 != NULL) {
        fn_8024FF4C(_D38);
        _D38 = NULL;
    }
    _D2C = static_cast<u16 *>(fn_8024FF3C(0x20000));
    memcpy(_D2C, glyphs, 0x20000);
    _D30 = messageIndex[0];
    _D34 = messageIndex[1];
    _D38 = static_cast<Unk80249D38_D38 *>(fn_8024FF3C(_D34 * sizeof(Unk80249D38_D38)));
    memcpy(_D38, messageIndex + 2, _D34 * sizeof(Unk80249D38_D38));
    s32 i;
    s32 j;
    for (i = 0; i < 8; i++) {
        _64F0C[i] = 0;
        for (j = 0; j < 10; j++) {
            _64DCC[i][j] = NULL;
        }
    }
    for (i = 0; i < 10; i++) {
        memset(&_D94[i], 0, sizeof(_D94[i]));
    }
    for (i = 0; i < 8; i++) {
        _64F34[i] = NULL;
        _64F54[i] = 0;
    }
    for (i = 0; i < 8; i++) {
        memset(&_64F94[i], 0, sizeof(_64F94[i]));
    }
    for (i = 0; i < 2; i++) {
        _00[i] = fn_8023D974(512, 512, GS_TF_C4, 3, 0, 0);
        fn_8023E36C(_00[i], GX_REPEAT, GX_REPEAT);
        fn_8023E3C8(_00[i], GX_NEAR_MIP_NEAR, GX_NEAR_MIP_NEAR, 2);
    }
    _08 = 0;
    memset(_0C, 0, sizeof(_0C));
    memset(_C0C, 0, sizeof(_C0C));
    for (i = 0; i < 256; i++) {
        _80C[i][0] = i % 16 * 32;
        _80C[i][1] = i / 16 * 32;
    }
    void *format = operator new(sizeof(GSvertexFormat));
    if (format != NULL) {
        format = fn_8023C814(format, 0, 3, 0, 0, 1, 5, 1, 1, 4);
    }
    _D18 = static_cast<GSvertexFormat *>(format);
    _D18->fn_8023CAD8(GX_VA_TEX0, GX_TEX_ST, GX_U16, 8);
    memset(fn_8023E434(_00[0], 0), 0, 0x20000);
    _00[0]->flush();
    memset(fn_8023E434(_00[1], 0), 0, 0x20000);
    _00[1]->flush();
    memcpy(_00[0]->getTlut(), lbl_80424CA0, sizeof(lbl_80424CA0));
    _00[0]->flushTlut();
    memcpy(_00[1]->getTlut(), lbl_80424CA0, sizeof(lbl_80424CA0));
    _00[1]->flushTlut();
    void *format2 = operator new(sizeof(GSvertexFormat));
    if (format2 != NULL) {
        format2 = fn_8023C814(format2, 0, 4, 0, 0, 1, 5, 1, 1, 4);
    }
    _D1C = static_cast<GSvertexFormat *>(format2);
    _64DC0 = arg2;
    _64DC4 = arg3;
    _64DC8 = arg4;
    for (i = 0; i < 10; i++) {
        _D80[i] = heights[i];
        _D6C[i] = lineHeights[i];
    }
    if (_64DC8 != NULL) {
        lbl_8063D9A8 = _64DC8(0x18);
        lbl_8063D9AA = _64DC8(0x19);
        lbl_8063D9AC = _64DC8(0x1A);
        lbl_8063D9AE = _64DC8(0x1B);
        lbl_8063D9B0 = _64DC8(0x1C);
        lbl_8063D9B2 = _64DC8(0x1D);
        lbl_8063D9B4 = _64DC8(0x2E);
        lbl_8063D9B6 = _64DC8(0x2F);
        _64DC8(0x1E);
    }
    lbl_8063F8D6 = 1;
}

// TODO Name: whether a text ID has a text in the tables that are open.
bool fn_8024A410(u32 textID) {
    bool result = false;
    if (lbl_8063F8D6 != 0 && lbl_80497FEC.fn_8024AFFC(textID) != NULL) {
        result = true;
    }
    return result;
}

// TODO Name: sets the font made of polygons from a file, which starts with 'F3'.
void Unk80249D38::fn_8024A464(void *file) {
    u16 *header = static_cast<u16 *>(file);
    _D40 = NULL;
    if (header[0] != 'F3') {
        _D3C = 0;
        return;
    }
    _D3C = header[1];
    u32 *offsets = reinterpret_cast<u32 *>(header + 2);
    _D40 = static_cast<Unk80249D38_D40 *>(fn_8024FF3C(_D3C * sizeof(Unk80249D38_D40)));
    _D44 = static_cast<Unk80249D38_D44 *>(fn_8024FF3C(_D3C * sizeof(Unk80249D38_D44)));
    u16 *glyph;
    u32 i;
    for (i = 0; i < _D3C; i++) {
        glyph = reinterpret_cast<u16 *>(static_cast<u8 *>(file) + *offsets);
        _D40[i]._0 = glyph[0];
        u32 size = glyph[1] << 16 | glyph[2];
        _D40[i]._4 = size;
        if (size != 0) {
            _D40[i]._8 = reinterpret_cast<Unk80249D38_D40_8 *>(glyph + 3);
            _D44[i]._0 = glyph[3];
            _D44[i]._2 = glyph[4];
            _D44[i]._4 = glyph[5];
            _D44[i]._6 = glyph[6];
            _D44[i]._0 >>= 5;
            _D44[i]._2 >>= 5;
            _D44[i]._4 >>= 5;
            _D44[i]._6 >>= 5;
        } else {
            _D40[i]._8 = NULL;
            _D44[i]._0 = -2400;
            _D44[i]._2 = 2400;
            _D44[i]._4 = -2400;
            _D44[i]._6 = 2400;
        }
        offsets++;
    }
    void *format = operator new(sizeof(GSvertexFormat));
    if (format != NULL) {
        format = fn_8023C814(format, 0, 4, 0, 0, 1, 5, 0, 1, 4);
    }
    _D20 = static_cast<GSvertexFormat *>(format);
    void *format2 = operator new(sizeof(GSvertexFormat));
    if (format2 != NULL) {
        format2 = fn_8023C814(format2, 0, 4, 0, 0, 1, 5, 1, 1, 4);
    }
    _D24 = static_cast<GSvertexFormat *>(format2);
    _D58 = NULL;
    fn_8024F958(10);
    GScolor<u8> outlineColor(1, 1, 1, 255);
    fn_8024F86C(1, outlineColor);
    GScolor<u8> shadowColor(0, 0, 0, 255);
    fn_8024F86C(0, shadowColor);
    memset(lbl_80424AE0, 0, sizeof(lbl_80424AE0));
    memset(lbl_80424A80, 0, sizeof(lbl_80424A80));
    memset(lbl_80424B40, 0, sizeof(lbl_80424B40));
    memset(lbl_80424BA0, 0, sizeof(lbl_80424BA0));
    fn_80250ED4();
}

// TODO Name: opens a file of bitmap fonts. Returns its slot, or -1 when none is free.
s32 Unk80249D38::fn_8024A758(void *file) {
    s32 slot;
    u32 headerSize;
    u32 *header = static_cast<u32 *>(file);
    headerSize = header[0];
    slot = fn_8024A978();
    if (slot == -1) {
        return -1;
    }
    _64F0C[slot] = 1;
    _64F14[slot] = file;
    u32 offsets[10];
    offsets[0] = header[0];
    offsets[1] = header[1];
    offsets[2] = header[2];
    offsets[3] = header[3];
    offsets[4] = header[4];
    offsets[5] = header[5];
    if (headerSize == 10 * sizeof(u32)) {
        offsets[6] = header[6];
        offsets[7] = header[7];
        offsets[8] = header[8];
        offsets[9] = header[9];
    }
    u8 *fonts[10];
    fonts[0] = static_cast<u8 *>(file);
    fonts[1] = static_cast<u8 *>(file);
    fonts[2] = static_cast<u8 *>(file);
    fonts[3] = static_cast<u8 *>(file);
    fonts[4] = static_cast<u8 *>(file);
    fonts[5] = static_cast<u8 *>(file);
    if (headerSize == 10 * sizeof(u32)) {
        fonts[6] = static_cast<u8 *>(file);
        fonts[7] = static_cast<u8 *>(file);
        fonts[8] = static_cast<u8 *>(file);
        fonts[9] = static_cast<u8 *>(file);
    }
    fonts[0] += offsets[0];
    fonts[1] += offsets[1];
    fonts[2] += offsets[2];
    fonts[3] += offsets[3];
    fonts[4] += offsets[4];
    fonts[5] += offsets[5];
    if (headerSize == 10 * sizeof(u32)) {
        fonts[6] += offsets[6];
        fonts[7] += offsets[7];
        fonts[8] += offsets[8];
        fonts[9] += offsets[9];
    }
    _64DCC[slot][0] = reinterpret_cast<Unk8024AA80 *>(fonts[0]);
    _64DCC[slot][1] = reinterpret_cast<Unk8024AA80 *>(fonts[1]);
    _64DCC[slot][2] = reinterpret_cast<Unk8024AA80 *>(fonts[2]);
    _64DCC[slot][3] = reinterpret_cast<Unk8024AA80 *>(fonts[3]);
    _64DCC[slot][4] = reinterpret_cast<Unk8024AA80 *>(fonts[4]);
    _64DCC[slot][5] = reinterpret_cast<Unk8024AA80 *>(fonts[5]);
    if (headerSize == 10 * sizeof(u32)) {
        _64DCC[slot][6] = reinterpret_cast<Unk8024AA80 *>(fonts[6]);
        _64DCC[slot][7] = reinterpret_cast<Unk8024AA80 *>(fonts[7]);
        _64DCC[slot][8] = reinterpret_cast<Unk8024AA80 *>(fonts[8]);
        _64DCC[slot][9] = reinterpret_cast<Unk8024AA80 *>(fonts[9]);
    } else {
        _64DCC[slot][6] = NULL;
        _64DCC[slot][7] = NULL;
        _64DCC[slot][8] = NULL;
        _64DCC[slot][9] = NULL;
    }
    fn_8024AA80(_64DCC[slot][0], 0, slot);
    fn_8024AA80(_64DCC[slot][1], 1, slot);
    fn_8024AA80(_64DCC[slot][2], 2, slot);
    fn_8024AA80(_64DCC[slot][3], 3, slot);
    fn_8024AA80(_64DCC[slot][4], 4, slot);
    fn_8024AA80(_64DCC[slot][5], 5, slot);
    fn_8024AA80(_64DCC[slot][6], 6, slot);
    fn_8024AA80(_64DCC[slot][7], 7, slot);
    fn_8024AA80(_64DCC[slot][8], 8, slot);
    fn_8024AA80(_64DCC[slot][9], 9, slot);
    return slot;
}

// TODO Name: returns the first free slot of the font files, or -1.
s32 Unk80249D38::fn_8024A978() {
    for (s32 i = 0; i < 8; i++) {
        if (_64F0C[i] == 0) {
            return i;
        }
    }
    return -1;
}

// TODO Name: adds the glyphs of one font of a file.
void Unk80249D38::fn_8024AA80(Unk8024AA80 *table, u32 font, u8 slot) {
    if (table == NULL) {
        return;
    }
    Unk8024AA80_8 *entry = table->_8;
    s16 count = table->_4;
    _D94[font]._0 = table->_6;
    _D94[font]._1 = table->_7;
    u8 width;
    u16 *glyphs;
    u16 glyph;
    for (s16 i = 0; i < count; i++) {
        width = entry->_2;
        glyphs = _D2C;
        glyphs += entry->_0;
        glyph = *glyphs;
        if (glyph != 0xFFFF) {
            _D94[font]._4[glyph]._4 = width;
            u8 top = entry->_3;
            top = top - 1;
            _D94[font]._4[glyph]._5 = top;
            _D94[font]._4[glyph]._6 = entry->_4;
            u8 base = entry->_5;
            base = base - 1;
            _D94[font]._4[glyph]._7 = base;
            u8 *pixels = reinterpret_cast<u8 *>(table);
            pixels += *reinterpret_cast<u32 *>(entry->_6);
            _D94[font]._4[glyph]._0 = pixels;
            u16 slotBit = 1 << slot;
            _D94[font]._8004[glyph] |= slotBit;
            entry++;
        } else {
            entry++;
        }
    }
}

// TODO Name: closes a file of bitmap fonts.
void Unk80249D38::fn_8024AB50(const void *file) {
    for (s32 i = 0; i < 8; i++) {
        if (file == _64F14[i]) {
            fn_8024AB88(i);
            return;
        }
    }
}

// TODO Name: frees a slot of the font files, then sets the glyphs again from the files that are left.
void Unk80249D38::fn_8024AB88(s32 slot) {
    u16 slotBit = 1 << slot;
    // A bug of the original: the mask is 0 for the slots 0 to 7, so the loop clears nothing.
    u16 mask = !slotBit;
    _64F0C[slot] = 0;
    _64F14[slot] = NULL;
    for (s32 i = 0; i < 10; i++) {
        _64DCC[slot][i] = NULL;
        for (s32 j = 0; j < 0x1000; j++) {
            if (_D94[i]._8004[j] & mask) {
                _D94[i]._8004[j] &= mask;
                _D94[i]._4[j]._0 = NULL;
                _D94[i]._4[j]._4 = 0;
                _D94[i]._4[j]._5 = 0;
                _D94[i]._4[j]._6 = 0;
                _D94[i]._4[j]._7 = 0;
            }
        }
    }
    fn_8024AD04();
}

// TODO Name: sets the glyphs from all the font files.
void Unk80249D38::fn_8024AD04() {
    for (s32 i = 0; i < 8; i++) {
        if (_64F0C[i] == 1) {
            fn_8024AA80(_64DCC[i][0], 0, i);
            fn_8024AA80(_64DCC[i][1], 1, i);
            fn_8024AA80(_64DCC[i][2], 2, i);
            fn_8024AA80(_64DCC[i][3], 3, i);
            fn_8024AA80(_64DCC[i][4], 4, i);
            fn_8024AA80(_64DCC[i][5], 5, i);
            fn_8024AA80(_64DCC[i][6], 6, i);
            fn_8024AA80(_64DCC[i][7], 7, i);
            fn_8024AA80(_64DCC[i][8], 8, i);
            fn_8024AA80(_64DCC[i][9], 9, i);
        }
    }
}

// TODO Name: opens a table of texts. Returns its slot, or -1 when none is free.
s32 Unk80249D38::fn_8024AE58(u32 *file) {
    s32 i = fn_8024AEC0();
    if (i == -1) {
        return -1;
    }
    _64F34[i] = file;
    _64F54[i] = file[2];
    _64F74[i] = file[3];
    return i;
}

// TODO Name: returns the first free slot of the tables of texts, or -1.
s32 Unk80249D38::fn_8024AEC0() {
    for (s32 i = 0; i < 8; i++) {
        if (_64F54[i] == 0) {
            return i;
        }
    }
    return -1;
}

// TODO Name: closes a table of texts.
void Unk80249D38::fn_8024AFA4(const void *file) {
    for (s32 i = 0; i < 8; i++) {
        if (file == _64F34[i]) {
            fn_8024AFDC(i);
            return;
        }
    }
}

// TODO Name: frees a slot of the tables of texts.
void Unk80249D38::fn_8024AFDC(s32 slot) {
    _64F74[slot] = 0;
    _64F54[slot] = 0;
    _64F34[slot] = NULL;
}

// TODO Name: returns the text with the given ID, or null when it is not in an open table.
const void *Unk80249D38::fn_8024AFFC(u32 textID) {
    if (textID < 1 || textID > _D34) {
        return NULL;
    }
    u16 table = _D38[textID - 1]._00;
    u16 entry = _D38[textID - 1]._02;
    for (s32 i = 0; i < 8; i++) {
        if (_64F54[i] == table) {
            u32 *file = _64F34[i];
            return (u8 *)file + file[entry + 3];
        }
    }
    return NULL;
}

// TODO Name: measures a text. Returns the height in the high half and the width in the low half, 0 for an unknown ID.
u32 Unk80249D38::fn_8024B084(u32 textID, u8 arg1, u8 arg2) {
    Unk8015AAF0 track;
    track._00 = fn_8024AFFC(textID);
    if (track._00 == NULL) {
        return 0;
    }
    track._04 = textID;
    return fn_8024B180(&track, 0, 0, arg2, 1, 0, 0, 0, arg1);
}

// TODO Name: same as fn_8024B084 for a text given by address.
u32 Unk80249D38::fn_8024B11C(const void *text, u8 arg1, u8 arg2) {
    Unk8015AAF0 track;
    track._00 = text;
    if (text == NULL) {
        return 0;
    }
    track._04 = -1;
    return fn_8024B180(&track, 0, 0, arg2, 1, 0, 0, 0, arg1);
}

// TODO Name: measures the text of a state. With arg8, the height includes a whole line for the last one, else the
// height of its font.
u32 Unk80249D38::fn_8024B180(
    Unk8015AAF0 *track, u8 font, s16 arg2, u8 arg3, u8 arg4, s32 arg5, s32 arg6, s32 arg7, u8 arg8) {
    track->_18 = font;
    track->_26 = arg2;
    track->_28 = arg3;
    track->_59 = arg4;
    track->_08 = 0;
    track->_0C = 0;
    track->_10 = 0;
    track->_12 = 0;
    track->_14 = 0;
    track->_19 = 0;
    track->_1A = 0;
    track->_1E = -1;
    track->_20 = -1;
    track->_22 = -1;
    track->_24 = -1;
    track->_1C = 0;
    track->_1B = 0;
    switch (_64F74[0]) {
        case 'JPJP': track->_44 = 0; break;
        case 'USUK':
        case 'GRGR':
        case 'FRFR':
        case 'ITIT':
        case 'SPSP': track->_44 = 1; break;
    }
    track->_40 = -1;
    track->_34 = arg5;
    track->_38 = arg6;
    track->_3C = arg7;
    track->_5A = 0;
    track->_5C = 0;
    track->_60 = 0;
    track->_64 = 1;
    for (s32 i = 0; i < 8; i++) {
        track->_68[i] = NULL;
    }
    fn_8024C504(track);
    fn_8024C440(track);
    if (arg8 != 0) {
        track->_60 += track->_26 + track->_3C;
    } else {
        track->_60 += _D80[track->_18] + track->_3C;
    }
    return track->_60 << 16 | track->_5C;
}

// TODO Name: writes a text with its control codes replaced. Returns the number of units, the last one included; arg1
// can be null.
s16 Unk80249D38::fn_8024B364(u32 textID, u16 *arg1) {
    lbl_8063F8D0 = arg1;
    lbl_8063F8CE = 1;
    lbl_8063F8D4 = 0;
    fn_8024B084(textID, 1, 0);
    if (lbl_8063F8D0 != NULL) {
        *lbl_8063F8D0 = 0;
    }
    s16 count = lbl_8063F8D4 + 1;
    lbl_8063F8D0 = NULL;
    lbl_8063F8D4 = count;
    lbl_8063F8CE = 0;
    return count;
}

// TODO Name: removes all the texts on screen.
void Unk80249D38::fn_8024B3D4() {
    for (s32 i = 0; i < 8; i++) {
        _64F94[i]._04 = 0;
        fn_8024C440(&_64F94[i]);
    }
}

// TODO Name: removes a text from the screen. Returns 1 when it was there.
u32 Unk80249D38::fn_8024B440(u32 textID) {
    for (s32 i = 0; i < 8; i++) {
        if (_64F94[i]._04 == textID) {
            _64F94[i]._04 = 0;
            fn_8024C440(&_64F94[i]);
            return 1;
        }
    }
    return 0;
}

// TODO Name: whether a text is on screen.
BOOL Unk80249D38::fn_8024B4B0(u32 textID) {
    return fn_8024BB74(textID);
}

// TODO Name: draws a text at once with arg6, else puts it on screen until it ends or is removed. Returns 0 for an
// unknown ID, or when eight texts are on screen.
u32 Unk80249D38::fn_8024B4B4(u32 textID, s32 x, s32 y, s16 width, s16 height, u32 color, u8 arg6, u8 arg7, s16 arg8) {
    if (arg6 == 1) {
        Unk8015AAF0 track;
        track._00 = fn_8024AFFC(textID);
        if (track._00 == NULL) {
            return 0;
        }
        track._04 = textID;
        track._08 = x;
        track._0C = y;
        track._10 = width;
        track._12 = height;
        track._14 = color;
        track._18 = 0;
        track._19 = 0;
        track._1A = 0;
        track._1E = -1;
        track._20 = -1;
        track._22 = -1;
        track._24 = -1;
        track._1C = 0;
        track._1B = 0;
        track._26 = 0;
        track._28 = 0;
        track._40 = -1;
        track._34 = 0;
        track._38 = 0;
        track._3C = 0;
        track._5A = 1;
        track._59 = 1;
        track._64 = 1;
        switch (_64F74[0]) {
            case 'JPJP': track._44 = 0; break;
            case 'USUK':
            case 'GRGR':
            case 'FRFR':
            case 'ITIT':
            case 'SPSP': track._44 = 1; break;
        }
        for (s32 i = 0; i < 8; i++) {
            track._68[i] = NULL;
        }
        fn_8024C504(&track);
        fn_8024C440(&track);
        return 1;
    }
    for (s32 i = 0; i < 8; i++) {
        if (_64F94[i]._04 == 0) {
            _64F94[i]._00 = fn_8024AFFC(textID);
            if (_64F94[i]._00 == NULL) {
                return 0;
            }
            _64F94[i]._04 = textID;
            _64F94[i]._08 = x;
            _64F94[i]._0C = y;
            _64F94[i]._10 = width;
            _64F94[i]._12 = height;
            _64F94[i]._14 = color;
            _64F94[i]._18 = 0;
            const u16 *text = static_cast<const u16 *>(_64F94[i]._00);
            u16 first = text[0];
            u16 code = text[1];
            if (first == 0xFFFF) {
                switch (code) {
                    case 0xF000: _64F94[i]._18 = 0; break;
                    case 0xF001: _64F94[i]._18 = 1; break;
                    case 0xF002: _64F94[i]._18 = 2; break;
                    case 0xF003: _64F94[i]._18 = 3; break;
                    case 0xF004: _64F94[i]._18 = 4; break;
                    case 0xF005: _64F94[i]._18 = 5; break;
                    case 0xF006: _64F94[i]._18 = 6; break;
                    case 0xF007: _64F94[i]._18 = 7; break;
                    case 0xF008: _64F94[i]._18 = 8; break;
                    case 0xF009: _64F94[i]._18 = 9; break;
                }
            }
            _64F94[i]._19 = 0;
            _64F94[i]._1A = 0;
            _64F94[i]._1E = arg8;
            _64F94[i]._20 = arg8;
            _64F94[i]._22 = -1;
            _64F94[i]._24 = -1;
            _64F94[i]._1C = 1;
            _64F94[i]._1B = 0;
            _64F94[i]._26 = 0;
            _64F94[i]._28 = 0;
            _64F94[i]._54 = -1;
            _64F94[i]._48 = 0;
            _64F94[i]._4C = 0;
            _64F94[i]._50 = 0;
            _64F94[i]._5A = 1;
            _64F94[i]._59 = 1;
            _64F94[i]._64 = 1;
            _64F94[i]._98 = arg7;
            if (width + height == 0) {
                u32 size = fn_8024B084(textID, 1, 0);
                _64F94[i]._10 = size;
                _64F94[i]._12 = size >> 16;
            }
            switch (_64F74[0]) {
                case 'JPJP': _64F94[i]._58 = 0; break;
                case 'USUK':
                case 'GRGR':
                case 'FRFR':
                case 'ITIT':
                case 'SPSP': _64F94[i]._58 = 1; break;
            }
            fn_8024BEA4(&_64F94[i]);
            for (s32 j = 0; j < 8; j++) {
                _64F94[i]._68[j] = NULL;
            }
            return 1;
        }
    }
    return 0;
}

// TODO Name: draws a text at once, after it is set as the text that arg1 shows.
u32 Unk80249D38::fn_8024B8FC(const u16 *text, u32 arg1, s32 x, s32 y, s16 width, s16 height, u32 color) {
    if (_64DC4 == NULL || _64DC8 == NULL) {
        return 0;
    }
    _64DC4(0xFFFD, text);
    return lbl_80497FEC.fn_8024B4B4(_64DC8(arg1), x, y, width, height, color, 1, 0, 1);
}

// TODO Name: draws arg1 centered above arg2, whose glyphs come next in the text of the state.
void Unk80249D38::fn_8024B9C4(Unk8015AAF0 *track, const void *arg1, const void *arg2) {
    if (track->_5A == 0) {
        return;
    }
    Unk8015AAF0 above;
    above._00 = arg2;
    s16 width = (u16)fn_8024B180(&above, track->_18, track->_26, track->_28, 1, track->_34, track->_38, track->_3C, 1);
    s32 glyphHeight = (_D80[track->_18] + 1) / 2;
    above._00 = arg1;
    u32 size = fn_8024B180(&above, track->_18, glyphHeight, 0, 0, 0, 0, 0, 1);
    s16 aboveWidth = (u16)size;
    s16 aboveHeight = size >> 16;
    s32 x = track->_2C - (aboveWidth - width) / 2;
    s32 y = track->_30 - aboveHeight;
    above._08 = x;
    above._0C = y;
    above._10 = track->_10;
    above._12 = track->_12;
    above._14 = track->_14;
    above._19 = track->_19;
    above._1A = 0;
    above._1E = -1;
    above._20 = -1;
    above._22 = -1;
    above._24 = -1;
    above._1C = 0;
    above._1B = track->_1B;
    above._40 = track->_40;
    above._34 = 0;
    above._38 = 0;
    above._3C = 0;
    above._5A = track->_5A;
    above._59 = 0;
    above._64 = 1;
    above._44 = track->_44;
    for (s32 i = 0; i < 8; i++) {
        above._68[i] = NULL;
    }
    fn_8024C504(&above);
    fn_8024C440(&above);
}

// TODO Name: whether a text is on screen.
BOOL Unk80249D38::fn_8024BB74(u32 textID) {
    for (s32 i = 0; i < 8; i++) {
        if (_64F94[i]._04 == textID) {
            return TRUE;
        }
    }
    return FALSE;
}

// TODO Name: draws the texts on screen with their windows, then frees the cells of the glyphs that were not used.
void Unk80249D38::fn_8024BC58() {
    if (lbl_8063F8D6 == 0) {
        return;
    }
    if (lbl_8063D9B8 != 0) {
        if (_64DC8 != 0) {
            fn_8024FC4C();
        }
        lbl_8063D9B8 = 0;
    }
    for (u32 i = 0; i < 8; i++) {
        if (_64F94[i]._04 == 0) {
            continue;
        }
        Unk8015AAF0 *track = &_64F94[i];
        switch (_64F94[i]._98) {
            case 1:  fn_8024C19C(i); break;
            case 2:  fn_8024C42C(i); break;
            case 3:  fn_8024C430(i); break;
            case 4:  fn_8024C434(i); break;
            case 5:  fn_8024C438(i); break;
            case 6:  fn_8024C43C(i); break;
            default: fn_8024BED0(i); break;
        }
        fn_8024BEA4(track);
        fn_8024C504(track);
        if (_64F94[i]._64 == 0) {
            _64F94[i]._04 = 0;
            fn_8024C440(track);
        }
    }
    for (s32 j = 0; j < 256; j++) {
        if (_C0C[j] == 0) {
            _0C[j][_08] = NULL;
        }
    }
    memset(_C0C, 0, 256);
    _08 ^= 1;
}

// TODO Name: sets the state back to that of the start of the text.
void Unk80249D38::fn_8024BEA4(Unk8015AAF0 *track) {
    track->_34 = track->_48;
    track->_38 = track->_4C;
    track->_3C = track->_50;
    track->_40 = track->_54;
    track->_44 = track->_58;
}

// TODO Name: draws the window of a text: a frame, or a gray rectangle until the textures of the frame are loaded.
void Unk80249D38::fn_8024BED0(u32 slot) {
    f32 left = _64F94[slot]._08 - lbl_80424C00[_64F94[slot]._18][0];
    f32 right = left + _64F94[slot]._10 + lbl_80424C00[_64F94[slot]._18][1];
    f32 top = _64F94[slot]._0C - lbl_80424C00[_64F94[slot]._18][2];
    f32 bottom = top + _64F94[slot]._12 + lbl_80424C00[_64F94[slot]._18][3];
    if (fn_80250670(left, right, top, bottom)) {
        return;
    }
    GScolor<u8> color(0x20, 0x20, 0x20, 0xA0);
    GSrender::sInstance->setCullMode(GX_CULL_BACK);
    GSrender::sInstance->setBlend(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA);
    fn_802380BC(GSrender::sInstance, fn_8023CF30(0, 4, 0, 0, 1, 5, 0, 1, 4));
    GSrender::sInstance->setEfbUpdate(true, true, false);
    GSrender::sInstance->setZCompare(false, GX_LEQUAL);
    GSrender::sInstance->setPrimitiveType(GX_QUADS);
    GSrender::sInstance->fn_8023352C(4);
    GXPosition2f32(left, top);
    GXColor1u32(*(u32 *)&color);
    GXPosition2f32(right, top);
    GXColor1u32(*(u32 *)&color);
    GXPosition2f32(right, bottom);
    GXColor1u32(*(u32 *)&color);
    GXPosition2f32(left, bottom);
    GXColor1u32(*(u32 *)&color);
    GSrender::sInstance->fn_80233580();
}

// TODO Name: same as fn_8024BED0 with a blue rectangle.
void Unk80249D38::fn_8024C19C(u32 slot) {
    f32 left = _64F94[slot]._08 - lbl_80424C00[_64F94[slot]._18][0];
    f32 right = left + _64F94[slot]._10 + lbl_80424C00[_64F94[slot]._18][1];
    f32 top = _64F94[slot]._0C - lbl_80424C00[_64F94[slot]._18][2];
    f32 bottom = top + _64F94[slot]._12 + lbl_80424C00[_64F94[slot]._18][3];
    if (fn_80250670(left, right, top, bottom)) {
        return;
    }
    GScolor<u8> color(0x20, 0x20, 0x50, 0xA0);
    GSrender::sInstance->setCullMode(GX_CULL_BACK);
    fn_802380BC(GSrender::sInstance, fn_8023CF30(0, 4, 0, 0, 1, 5, 0, 1, 4));
    GSrender::sInstance->setEfbUpdate(true, true, false);
    GSrender::sInstance->setZCompare(false, GX_LEQUAL);
    GSrender::sInstance->setPrimitiveType(GX_QUADS);
    GSrender::sInstance->fn_8023352C(4);
    GXPosition2f32(left, top);
    GXColor1u32(*(u32 *)&color);
    GXPosition2f32(right, top);
    GXColor1u32(*(u32 *)&color);
    GXPosition2f32(right, bottom);
    GXColor1u32(*(u32 *)&color);
    GXPosition2f32(left, bottom);
    GXColor1u32(*(u32 *)&color);
    GSrender::sInstance->fn_80233580();
}

// TODO Names: the windows of the styles 2 to 6.
void Unk80249D38::fn_8024C42C(u32) {}
void Unk80249D38::fn_8024C430(u32) {}
void Unk80249D38::fn_8024C434(u32) {}
void Unk80249D38::fn_8024C438(u32) {}
void Unk80249D38::fn_8024C43C(u32) {}

// TODO Name: frees the texts that a text includes.
void Unk80249D38::fn_8024C440(Unk8015AAF0 *track) {
    for (s32 i = 0; i < 8; i++) {
        if (track->_68[i] != NULL) {
            fn_8024C440(track->_68[i]);
            fn_8024FF4C(track->_68[i]);
            track->_68[i] = NULL;
        }
    }
}

// TODO Name: puts a control code in the output of fn_8024B364, and counts its two units.
void fn_8024C4C0(u16 code) {
    if (lbl_8063F8D0 != NULL) {
        *lbl_8063F8D0 = 0xFFFF;
        lbl_8063F8D0++;
        *lbl_8063F8D0 = code;
        lbl_8063F8D0++;
    }
    lbl_8063F8D4 += 2;
}

static inline void setUpDrawing(Unk80249D38 *object) {
    GSrender::sInstance->setCullMode(GX_CULL_BACK);
    GSrender::sInstance->setBlend(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA);
    GSrender::sInstance->setEfbUpdate(true, true, false);
    GSrender::sInstance->setAlphaCompare(false, GX_ALWAYS, 0);
    GSrender::sInstance->setZCompare(false, GX_LEQUAL);
    fn_802380BC(GSrender::sInstance, object->_D18);
    GSrender::sInstance->setTexture(0, object->_00[object->_08]);
}

// TODO Name: lays out a text from the start of its state, and draws it when the state says so.
void Unk80249D38::fn_8024C504(Unk8015AAF0 *track) {
    u16 code;
    u16 *text = static_cast<u16 *>(const_cast<void *>(track->_00));
    u16 glyphCount = 0;
    if (track->_5A != 0) {
        setUpDrawing(this);
        GSrender::sInstance->setPrimitiveType(GX_QUADS);
    }
    track->_2C = track->_08;
    track->_30 = track->_0C;
    bool running = track->_64 != 0;
    track->_88 = 0;
    do {
        if (track->_5A == 0) {
            if (track->_5C <= track->_2C) {
                track->_5C = track->_2C;
            }
            if (track->_60 <= track->_30) {
                track->_60 = track->_30;
            }
        }
        code = *text++;
        if (code == 0xFFFF) {
            code = *text++;
            switch (CODE_KIND(code)) {
                case 0x0000:
                case 0x8000:
                    switch (code & 0xFFF) {
                        case 0:
                            fn_8024FA5C(track);
                            running = track->_64 != 0;
                            break;
                        default:
                            if (lbl_8063F8CE != 0) {
                                s32 control = code;
                                if (control == 5) {
                                    fn_8024C4C0(control);
                                    putUnit(*text++);
                                    break;
                                }
                                if (lbl_8063D9A8 == control) {
                                    fn_8024C4C0(control);
                                    break;
                                }
                                if (lbl_8063D9AA == control) {
                                    fn_8024C4C0(control);
                                    break;
                                }
                            }
                            if (track->_5A == 0 && (code == lbl_8063D9AC || code == lbl_8063D9AE ||
                                                    code == lbl_8063D9B0 || code == lbl_8063D9B2)) {
                                track->_2C = track->_2C + track->_38 + track->_34 + lbl_803FD904[track->_18];
                                if (track->_5C <= track->_2C) {
                                    track->_5C = track->_2C;
                                }
                            }
                            track->_8C = text;
                            track->_90 = code;
                            track->_92 = 0;
                            track->_94 = glyphCount;
                            if (_64DC0 != NULL) {
                                _64DC0(track);
                            }
                            if (track->_5A != 0 && (code == lbl_8063D9B4 || code == lbl_8063D9B6)) {
                                setUpDrawing(this);
                            }
                            if (track->_92 != 0) {
                                while (track->_92 != 0) {
                                    text++;
                                    track->_92--;
                                }
                            }
                            running = track->_96;
                            break;
                    }
                    continue;
                case 0xF000:
                    switch (code) {
                        case 0xFFFB:
                            if (lbl_8063F8CE != 0) {
                                fn_8024C4C0(code);
                                continue;
                            }
                            switch (_64F74[0]) {
                                case 'JPJP': code = 0x2500; break;
                                case 'USUK': code = 0x2502; break;
                                case 'GRGR': code = 0x2502; break;
                                case 'FRFR': code = 0x250C; break;
                                case 'ITIT': code = 0x2518; break;
                                case 'SPSP': code = 0x2510; break;
                            }
                            break;
                        case 0xFFFC:
                            if (lbl_8063F8CE != 0) {
                                fn_8024C4C0(code);
                                continue;
                            }
                            switch (_64F74[0]) {
                                case 'JPJP': code = 0x2514; break;
                                case 'USUK': code = 0x2514; break;
                                case 'GRGR': code = 0x251C; break;
                                case 'FRFR': code = 0x252C; break;
                                case 'ITIT': code = 0x252C; break;
                                case 'SPSP': code = 0x2524; break;
                            }
                            break;
                        case 0xFFFA:
                            if (lbl_8063F8CE != 0) {
                                fn_8024C4C0(code);
                                continue;
                            }
                            switch (_64F74[0]) {
                                case 'JPJP': code = 0x2534; break;
                                case 'USUK': code = 0x2534; break;
                                case 'GRGR': code = 0x253C; break;
                                case 'FRFR': code = 0x2501; break;
                                case 'ITIT': code = 0x2503; break;
                                case 'SPSP': code = 0x2503; break;
                            }
                            break;
                        case 0xFFF9:
                            if (lbl_8063F8CE != 0) {
                                fn_8024C4C0(code);
                                continue;
                            }
                            switch (_64F74[0]) {
                                case 'JPJP': code = 0x250F; break;
                                case 'USUK': code = 0x250F; break;
                                case 'GRGR': code = 0x2513; break;
                                case 'FRFR': code = 0x250F; break;
                                case 'ITIT': code = 0x250F; break;
                                case 'SPSP': code = 0x250F; break;
                            }
                            break;
                        case 0xFFFD:
                            track->_8C = text;
                            track->_90 = code;
                            track->_92 = 0;
                            track->_94 = glyphCount;
                            if (_64DC0 != NULL) {
                                _64DC0(track);
                            }
                            if (track->_92 != 0) {
                                while (track->_92 != 0) {
                                    text++;
                                    track->_92--;
                                }
                            }
                            running = track->_96;
                            continue;
                        case 0xFFFE: fn_8024F9C4(track); continue;
                        case 0xFFFF:
                            fn_8024FA5C(track);
                            running = track->_64 != 0;
                            continue;
                        case 0xF000: fn_8024F970(track, 0); continue;
                        case 0xF001: fn_8024F970(track, 1); continue;
                        case 0xF002: fn_8024F970(track, 2); continue;
                        case 0xF003: fn_8024F970(track, 3); continue;
                        case 0xF004: fn_8024F970(track, 4); continue;
                        case 0xF005: fn_8024F970(track, 5); continue;
                        case 0xF006: fn_8024F970(track, 6); continue;
                        case 0xF007: fn_8024F970(track, 7); continue;
                        case 0xF008: fn_8024F970(track, 8); continue;
                        case 0xF009: fn_8024F970(track, 9); continue;
                        case 0xF00A:
                        case 0xF00B:
                        case 0xF00C:
                        case 0xF00D:
                        case 0xF00E:
                        case 0xF00F: continue;
                        default:
                            if (code >= 0xF100 && code <= 0xF1FF) {
                                fn_8024F9B8(track, code & 0xFF);
                            }
                            continue;
                    }
                    break;
                default: continue;
            }
        } else if (code == 0xD) {
            if (*text == 0xA) {
                text++;
            }
            fn_8024F9C4(track);
            continue;
        } else if (code == 0xA) {
            fn_8024F9C4(track);
            continue;
        }
        if (code == 0) {
            fn_8024FA5C(track);
            running = track->_64 != 0;
            continue;
        }
        u16 glyph = _D2C[code];
        Unk80249D38_D94_4 *entry = &_D94[track->_18]._4[glyph];
        if (track->_5A != 0) {
            if (glyph == 0xFFFF || entry->_0 == NULL) {
                glyph = _D2C[0x25A0];
            }
            fn_8024D270(track, glyph);
        } else if (lbl_8063F8CE != 0) {
            putUnit(code);
        }
        glyphCount++;
        if (track->_44 != 0) {
            if (track->_59 != 0) {
                track->_2C = track->_2C + track->_38 + track->_34 + entry->_4;
            } else {
                track->_2C += (entry->_4 + track->_38 + 1) / 2;
            }
        } else {
            if (track->_59 != 0) {
                track->_2C = track->_2C + track->_38 + track->_34 + lbl_803FD904[track->_18];
            } else {
                s32 width = lbl_803FD904[track->_18];
                width += track->_38;
                track->_2C += (width + 1) / 2;
            }
        }
        if (track->_1E > 0 && glyphCount == track->_1C) {
            if (track->_20 == 0) {
                track->_1C++;
                track->_20 = track->_1E;
            }
            if (track->_20 != 0) {
                track->_20--;
            }
            break;
        }
    } while (running);
}

// TODO Name: address of a pixel of the glyph texture.
u8 *Unk80249D38::fn_8024D228(s32 x, s32 y) {
    s32 block = x / 8 + y / 8 * 64;
    s32 pixel = (x & 7) + (y & 7) * 8;
    return _64DBC + block * 32 + pixel / 2;
}

// TODO Name: draws a glyph of a bitmap font, after it is copied to the glyph texture if it is not there yet.
void Unk80249D38::fn_8024D270(Unk8015AAF0 *track, u16 glyph) {
    s16 right;
    Unk80249D38_D94_4 *entry;
    u16 u1;
    u16 u;
    u16 freeCell;
    s16 left;
    u8 font;
    const u8 *pixels;
    u16 v;
    s16 top;
    s16 bottom;
    u16 u0;
    u16 v0;
    s16 height;
    u8 found;
    u16 v1;
    u16 cell;
    u32 x;
    u32 y;
    s32 column;
    s32 line;
    s32 rowCount;
    s32 columnCount;
    u16 i;
    u16 rowSize;
    u16 row;
    u16 end;
    font = track->_18;
    entry = &_D94[font]._4[glyph];
    pixels = entry->_0;
    found = 0;
    for (cell = 0; cell < 256; cell++) {
        if (_0C[cell][_08] == pixels) {
            found = 1;
            break;
        }
    }
    if (found == 1) {
        _C0C[cell] = 1;
        u = _80C[cell][0];
        v = _80C[cell][1];
    } else {
        for (freeCell = 0; freeCell < 256; freeCell++) {
            if (_C0C[freeCell] == 0 && _0C[freeCell][_08] == NULL) {
                _C0C[freeCell] = 1;
                _0C[freeCell][_08] = pixels;
                break;
            }
        }
        if (freeCell == 256) {
            return;
        }
        _64DBC = fn_8023E434(_00[_08], 0);
        memset(lbl_804FD6A0, 0, sizeof(lbl_804FD6A0));
        if (entry->_7 >= _D80[font]) {
            s32 shift = entry->_7 - _D80[font];
            row = entry->_5 - shift;
            end = entry->_6 - shift;
        } else {
            s32 shift = _D80[font] - entry->_7;
            row = entry->_5 - shift;
            end = entry->_6 - shift;
        }
        rowSize = (entry->_4 + 1) / 2;
        for (; row < end; row++) {
            for (i = 0; i < rowSize; i++) {
                lbl_804FD6A0[row * 16 + i] = *pixels;
                pixels++;
            }
        }
        u = _80C[freeCell][0];
        v = _80C[freeCell][1];
        rowCount = _D80[font] + 4;
        columnCount = (entry->_4 + 3) / 2;
        for (line = 0; line < rowCount; line++) {
            y = v + line;
            x = u;
            for (column = 0; column < columnCount; column += 2) {
                u8 *dst = fn_8024D228(x, y);
                dst[0] = lbl_804FD6A0[line * 16 + column];
                dst[1] = lbl_804FD6A0[line * 16 + column + 1];
                x += 4;
            }
        }
        _00[_08]->flush();
    }
    top = track->_30;
    height = _D80[font] + lbl_803FD910[font];
    bottom = top + height;
    if (track->_44 != 0) {
        left = track->_2C;
        right = left + entry->_4;
    } else {
        left = track->_2C + (lbl_803FD904[font] - entry->_4) / 2;
        right = left + entry->_4;
    }
    if (track->_59 == 0) {
        right = left + (entry->_4 + 1) / 2;
        bottom = top + (height + 3) / 2;
    }
    u0 = u / 2;
    u1 = (u + entry->_4 + 1) / 2 * 2 / 2;
    v0 = v / 2;
    v1 = (v + height + 1) / 2 * 2 / 2;
    GScolor<u8> color;
    color.r = track->_14 >> 24;
    color.g = track->_14 >> 16;
    color.b = track->_14 >> 8;
    color.a = track->_14;
    if (track->_40 != 0xFFFFFFFF) {
        color.r = (track->_40 >> 24) * color.r / 255;
        color.g = (track->_40 >> 16 & 0xFF) * color.g / 255;
        color.b = (track->_40 >> 8 & 0xFF) * color.b / 255;
        color.a = (track->_40 & 0xFF) * color.a / 255;
    }
    GSrender::sInstance->fn_8023352C(4);
    GXPosition2s16(left, top);
    GXColor1u32(*(u32 *)&color);
    GXTexCoord2u16(u0, v0);
    GXPosition2s16(right, top);
    GXColor1u32(*(u32 *)&color);
    GXTexCoord2u16(u1, v0);
    GXPosition2s16(right, bottom);
    GXColor1u32(*(u32 *)&color);
    GXTexCoord2u16(u1, v1);
    GXPosition2s16(left, bottom);
    GXColor1u32(*(u32 *)&color);
    GXTexCoord2u16(u0, v1);
    GSrender::sInstance->fn_80233580();
}

/* 0x80424CE8 */ static u32 lbl_80424CE8[7] = {
    0xFFFFFFFF,
    0xFF4682FF,
    0x3CB4FFFF,
    0xFFE628FF,
    0x47FF25FF,
    0xFFFFFFFF,
    0x282828FF,
};

// TODO Name: row of the current language in the tables of texts at 0x80424A80.
static inline u8 getLanguageIndex(u32 language) {
    u8 result = 0;
    switch (language) {
        case 'JPJP': result = 0; break;
        case 'USUK': result = 1; break;
        case 'GRGR': result = 2; break;
        case 'FRFR': result = 3; break;
        case 'ITIT': result = 4; break;
        case 'SPSP': result = 5; break;
    }
    return result;
}

// TODO Name: draws a text with the font made of polygons, or with arg6 at 0 measures it. Returns the height in the high
// half and the width in the low half.
u32 Unk80249D38::fn_8024D918(const u16 *text, s32 x, s32 y, u16 scale, const GScolor<u8> &color, u8 flags, BOOL arg6) {
    s16 dx;
    const u16 *included;
    s16 dy;
    s16 scale2;
    bool running;
    u32 right;
    u32 bottom;
    running = true;
    right = 0;
    bottom = 0;
    s32 offsetX = 0;
    s32 offsetY = 75;
    if (arg6 && (flags & 0x80)) {
        s16 width = (u16)fn_8024D918(text, 0, 0, 0x4000, GScolor<u8>(0, 0, 0, 0), 0, FALSE);
        offsetY = 0;
        offsetX = (s16) - (width / 2);
    }
    scale2 = scale;
    dx = offsetX * scale2 / 16384;
    dy = offsetY * scale2 / 16384;
    s16 spacing = _D54;
    switch (_64F74[0]) {
        case 'JPJP': lbl_8063F8E4 = 0; break;
        case 'USUK':
        case 'GRGR':
        case 'FRFR':
        case 'ITIT':
        case 'SPSP': lbl_8063F8E4 = 1; break;
    }
    lbl_8063F8DC = x << 5;
    lbl_8063F8E0 = y << 5;
    if (arg6) {
        _D48 = color;
        GSrender::sInstance->setCullMode(GX_CULL_NONE);
        GSrender::sInstance->setEfbUpdate(true, true, false);
        GSrender::sInstance->setZCompare(false, GX_LEQUAL);
        fn_802380BC(GSrender::sInstance, _D20);
    }
    do {
        u16 code = *text++;
        if (code == 0xFFFF) {
            s32 control = *text++;
            switch (CODE_KIND(control)) {
                case 0x0000:
                case 0x8000:
                    switch (control & 0xFFF) {
                        case 0: running = false; break;
                        case 5: {
                            u16 value = *text++;
                            if (value == 0) {
                                _D48 = color;
                            } else {
                                u32 packed = lbl_80424CE8[value];
                                value = packed >> 24;
                                _D48.r = value * color.r / 255;
                                value = packed >> 16 & 0xFF;
                                _D48.g = value * color.g / 255;
                                value = packed >> 8 & 0xFF;
                                _D48.b = value * color.b / 255;
                                value = packed & 0xFF;
                                _D48.a = value * color.a / 255;
                            }
                            break;
                        }
                        default:
                            if (lbl_8063D9A8 == control) {
                                lbl_8063F8E4 = 1;
                            } else if (lbl_8063D9AA == control) {
                                lbl_8063F8E4 = 0;
                            }
                            break;
                    }
                    break;
                case 0xF000:
                    switch (control) {
                        case 0xFFFE:
                            if (!arg6) {
                                if (right < lbl_8063F8DC) {
                                    right = lbl_8063F8DC;
                                }
                                if (bottom < lbl_8063F8E0) {
                                    bottom = lbl_8063F8E0;
                                }
                            }
                            lbl_8063F8DC = x << 5;
                            lbl_8063F8E0 += 5760 * scale2 / 16384;
                            break;
                        case 0xFFFF: running = false; break;
                        case 0xFFFB: {
                            included = lbl_80424A80[getLanguageIndex(_64F74[0])];
                            for (u8 i = 0; i < 8; i++) {
                                if (included[i] != 0) {
                                    fn_8024E7F8(included[i], dx, dy, scale2, flags, arg6);
                                }
                            }
                            break;
                        }
                        case 0xFFFC: {
                            included = lbl_80424AE0[getLanguageIndex(_64F74[0])];
                            for (u8 i = 0; i < 8; i++) {
                                if (included[i] != 0) {
                                    fn_8024E7F8(included[i], dx, dy, scale2, flags, arg6);
                                }
                            }
                            break;
                        }
                        case 0xFFFA: {
                            included = lbl_80424B40[getLanguageIndex(_64F74[0])];
                            for (u8 i = 0; i < 8; i++) {
                                if (included[i] != 0) {
                                    fn_8024E7F8(included[i], dx, dy, scale2, flags, arg6);
                                }
                            }
                            break;
                        }
                        case 0xFFF9: {
                            included = lbl_80424BA0[getLanguageIndex(_64F74[0])];
                            for (u8 i = 0; i < 8; i++) {
                                if (included[i] != 0) {
                                    fn_8024E7F8(included[i], dx, dy, scale2, flags, arg6);
                                }
                            }
                            break;
                        }
                        case 0xFFFD: break;
                    }
                    break;
            }
        } else if (code == 0) {
            running = false;
        } else if (code == 0x3000 || code == 0x20) {
            if (lbl_8063F8E4 != 0) {
                lbl_8063F8DC += (s16)(1600 * scale2 / 16384);
            } else if (code == 0x20) {
                lbl_8063F8DC += (s16)((spacing + 2400) * scale2 / 16384);
            } else {
                lbl_8063F8DC += (s16)((spacing + 4800) * scale2 / 16384);
            }
        } else {
            fn_8024E7F8(code, dx, dy, scale2, flags, arg6);
        }
    } while (running);
    if (!arg6) {
        if (right < lbl_8063F8DC) {
            right = lbl_8063F8DC;
        }
        if (lbl_8063F8E4 != 0) {
            f32 space = scale2 / 16384.0f * lbl_8063F8D8;
            right = right - space * (_D54 * 3);
        } else {
            f32 ratio = scale2 / 16384.0f;
            right = right - _D54 * ratio;
        }
        lbl_8063F8E0 += 5760 * scale2 / 16384;
        if (bottom < lbl_8063F8E0) {
            bottom = lbl_8063F8E0;
        }
        right >>= 5;
        bottom >>= 5;
    }
    return bottom << 16 | right;
}

// TODO Name: draws the outline of a glyph as line strips.
void fn_8024E338(
    s16 *outline, const GSvec2 &position, const GScolor<u8> &color, const GSvec2 &scale, const GSvec2 &offset) {
    GSvec2 point;
    s16 *data = outline;
    s32 i;
    GSvec2 origin(lbl_8063F8DC / 32.0f, lbl_8063F8E0 / 32.0f);
    origin += position;
    origin += offset;
    GSrender::sInstance->setPrimitiveType(GX_LINESTRIP);
    u16 stripCount = *data++;
    if (stripCount == 0xFFFF) {
        return;
    }
    for (i = 0; i < stripCount; i++) {
        u16 pointCount = *data++;
        GSrender::sInstance->fn_8023352C(pointCount);
        for (s32 j = 0; j < pointCount; j++) {
            point.x = *data++ / 32.0f;
            point.y = *data++ / 32.0f;
            point.x *= scale.x;
            point.y *= scale.y;
            point += origin;
            GXPosition2f32(point.x, point.y);
            GXColor1u32(*(const u32 *)&color);
        }
        GSrender::sInstance->fn_80233580();
    }
}

/* 0x80424D20 */ static f32 lbl_80424D20[4][2] = {
    {-1.0f, -1.0f},
    { 1.0f, -1.0f},
    { 1.0f,  1.0f},
    {-1.0f,  1.0f}
};
/* 0x80424D40 */ static s16 lbl_80424D40[8] = {-64, 64, 64, -64, -96, 96, 0, 0};
/* 0x80424D50 */ static s16 lbl_80424D50[8] = {-64, -64, 64, 64, 0, 0, 96, -96};

// TODO Name: sets the width of lines.
static inline void setLineWidth(u8 width, GXTexOffset texOffsets) {
    GSrender *render = GSrender::sInstance;
    render->getState()->mCurr.mLineWidth = width;
    render->getState()->mCurr.mLineTexOffsets = texOffsets;
    render->getState()->_4 |= 1 << 2;
    render->getState()->_0 |= 1 << 0;
}

// TODO Name: draws a glyph made of polygons if arg5 is set, and moves the position to the next one.
void Unk80249D38::fn_8024E7F8(u16 code, s16 dx, s16 dy, s16 scale, u8 flags, BOOL arg5) {
    s16 spacing = _D54;
    Unk80249D38_D40_8 *shape;
    GSvec2 offset;
    GSvec2 position(dx, dy);
    GSvec2 scales;
    GScolor<u8> color;
    f32 u;
    f32 v;
    f32 uScale;
    f32 vScale;
    f32 scaleX;
    f32 scaleY;
    f32 left = 0.0f;
    f32 x;
    f32 y;
    f32 py;
    f32 px;
    s16 advance;
    s16 width;
    u16 *outline;
    u16 *point;
    s16 i;
    s16 j;
    u16 count;
    u16 pointCount;
    s32 penX;
    s16 offsetX;
    s32 penY;
    s16 offsetY;
    if (!(flags & 0x10)) {
        u = 0.0f;
        v = 0.0f;
        uScale = 1.0f;
        vScale = 1.0f;
    } else {
        u = _D5C;
        v = _D60;
        uScale = _D64;
        vScale = _D68;
    }
    shape = NULL;
    for (s16 glyph = 0; glyph < _D3C; glyph++) {
        if (code == _D40[glyph]._0) {
            shape = _D40[glyph]._8;
            break;
        }
    }
    if (lbl_8063F8E4 != 0) {
        scaleX = scale / 16384.0f * lbl_8063F8D8;
        scaleY = scale / 16384.0f;
        spacing *= 3;
    } else {
        scaleY = scale / 16384.0f;
        scaleX = scaleY;
    }
    scales.x = scaleX;
    scales.y = scaleY;
    if (shape == NULL) {
        color = _D48;
        advance = (spacing + 4800) * scaleX;
        if (arg5) {
            f32 screenX = lbl_8063F8DC / 32.0f + dx;
            f32 screenY = lbl_8063F8E0 / 32.0f + dy;
            if (screenX >= -790.0f && screenX <= 790.0f && screenY >= -630.0f && screenY <= 630.0f) {
                GSrender::sInstance->setPrimitiveType(GX_TRIANGLESTRIP);
                GSrender::sInstance->fn_8023352C(4);
                px = -75.0f;
                left = -75.0f * scaleX;
                py = 75.0f;
                x = px * scaleX;
                x += dx;
                x += lbl_8063F8DC / 32.0f - left;
                y = py * scaleY;
                y += dy;
                y += lbl_8063F8E0 / 32.0f;
                GXPosition2f32(x, y);
                GXColor1u32(*(const u32 *)&color);
                px = -75.0f;
                py = -75.0f;
                x = px * scaleX;
                x += dx;
                x += lbl_8063F8DC / 32.0f - left;
                y = py * scaleY;
                y += dy;
                y += lbl_8063F8E0 / 32.0f;
                GXPosition2f32(x, y);
                GXColor1u32(*(const u32 *)&color);
                px = 75.0f;
                py = 75.0f;
                x = px * scaleX;
                x += dx;
                x += lbl_8063F8DC / 32.0f - left;
                y = py * scaleY;
                y += dy;
                y += lbl_8063F8E0 / 32.0f;
                GXPosition2f32(x, y);
                GXColor1u32(*(const u32 *)&color);
                px = 75.0f;
                py = -75.0f;
                x = px * scaleX;
                x += dx;
                x += lbl_8063F8DC / 32.0f - left;
                y = py * scaleY;
                y += dy;
                y += lbl_8063F8E0 / 32.0f;
                GXPosition2f32(x, y);
                GXColor1u32(*(const u32 *)&color);
                GSrender::sInstance->fn_80233580();
            }
        }
        lbl_8063F8DC += advance;
        return;
    }
    left = shape->_0 / 32 * scaleX;
    width = shape->_2 - shape->_0;
    if (lbl_8063F8E4 == 0 && width != 4800) {
        width = 4800;
        left = -75.0f * scaleX;
    }
    width += spacing;
    advance = width * scaleX;
    if (arg5) {
        f32 screenX = lbl_8063F8DC / 32.0f + dx;
        f32 screenY = lbl_8063F8E0 / 32.0f + dy;
        if (screenX >= -790.0f && screenX <= 790.0f && screenY >= -630.0f && screenY <= 630.0f) {
            // The outline follows the strips.
            point = shape->_A;
            count = shape->_8;
            for (i = 0; i < count; i++) {
                pointCount = *point++;
                for (j = 0; j < pointCount; j++) {
                    point += 3;
                }
            }
            outline = point;
            if (flags & 1) {
                color = _D4C;
                color.a = color.a * _D48.a / 255;
                GSrender::sInstance->setPrimitiveType(GX_TRIANGLESTRIP);
                point = shape->_A;
                count = shape->_8;
                for (i = 0; i < count; i++) {
                    pointCount = *point++;
                    GSrender::sInstance->fn_8023352C(pointCount);
                    for (j = 0; j < pointCount; j++) {
                        px = (s16)point[0] / 32.0f;
                        py = (s16)point[1] / 32.0f;
                        point += 3;
                        px += 15.0f;
                        x = px * scaleX;
                        x += dx;
                        x += lbl_8063F8DC / 32.0f - left;
                        py += 12.0f;
                        y = py * scaleY;
                        y += dy;
                        y += lbl_8063F8E0 / 32.0f;
                        GXPosition2f32(x, y);
                        GXColor1u32(*(const u32 *)&color);
                    }
                    GSrender::sInstance->fn_80233580();
                }
            }
            if (flags & 4) {
                color = _D50;
                color.a = color.a * _D48.a / 255;
                setLineWidth(12, GX_TO_ZERO);
                for (u32 corner = 0; corner < 4; corner++) {
                    GSvec2 direction(lbl_80424D20[corner][0], lbl_80424D20[corner][1]);
                    offset.x = direction.x * scales.x;
                    offset.y = direction.y * scales.y;
                    offset.x -= left;
                    fn_8024E338(reinterpret_cast<s16 *>(outline), position, color, scales, offset);
                }
            }
            if (flags & 0x20) {
                color = _D50;
                color.a = color.a * _D48.a / 255;
                GSrender::sInstance->setPrimitiveType(GX_TRIANGLESTRIP);
                for (u32 copy = 0; copy < 8; copy++) {
                    count = shape->_8;
                    point = shape->_A;
                    for (i = 0; i < count; i++) {
                        pointCount = *point++;
                        GSrender::sInstance->fn_8023352C(pointCount);
                        penX = lbl_8063F8DC;
                        penY = lbl_8063F8E0;
                        offsetX = lbl_80424D40[copy];
                        offsetY = lbl_80424D50[copy];
                        for (j = 0; j < pointCount; j++) {
                            px = (s16)point[0] / 32.0f;
                            py = (s16)point[1] / 32.0f;
                            // Bug of the original: the vertices of the strips are three values long.
                            point += 2;
                            x = px * scaleX;
                            x += dx;
                            x += penX / 32.0f - left;
                            x += offsetX;
                            y = py * scaleY;
                            y += dy;
                            y += penY / 32.0f;
                            y += offsetY;
                            GXPosition2f32(x, y);
                            GXColor1u32(*(const u32 *)&color);
                        }
                        GSrender::sInstance->fn_80233580();
                    }
                }
            }
            color = _D48;
            GSrender::sInstance->setPrimitiveType(GX_TRIANGLESTRIP);
            point = shape->_A;
            count = shape->_8;
            if (!(flags & 8)) {
                for (i = 0; i < count; i++) {
                    pointCount = *point++;
                    GSrender::sInstance->fn_8023352C(pointCount);
                    for (j = 0; j < pointCount; j++) {
                        px = (s16)point[0] / 32.0f;
                        py = (s16)point[1] / 32.0f;
                        point += 3;
                        x = px * scaleX;
                        x += dx;
                        x += lbl_8063F8DC / 32.0f - left;
                        y = py * scaleY;
                        y += dy;
                        y += lbl_8063F8E0 / 32.0f;
                        GXPosition2f32(x, y);
                        GXColor1u32(*(const u32 *)&color);
                    }
                    GSrender::sInstance->fn_80233580();
                }
                if ((flags & 0x44) == 4) {
                    color = _D50;
                    color.a = color.a * _D48.a / 255;
                    color.a = (color.a & 0xFF) / 2;
                    offset.x = -left;
                    offset.y = 0.0f;
                    setLineWidth(6, GX_TO_ZERO);
                    fn_8024E338(reinterpret_cast<s16 *>(outline), position, color, scales, offset);
                }
            } else {
                fn_802380BC(GSrender::sInstance, _D24);
                GSrender::sInstance->setTexture(0, _D58);
                for (i = 0; i < count; i++) {
                    pointCount = *point++;
                    GSrender::sInstance->fn_8023352C(pointCount);
                    for (j = 0; j < pointCount; j++) {
                        const Unk80249D38_Vertex *vertex = reinterpret_cast<const Unk80249D38_Vertex *>(point);
                        u16 s = vertex->_4;
                        u16 t = vertex->_5;
                        px = vertex->_0 / 32.0f;
                        py = vertex->_2 / 32.0f;
                        f32 textureU = (f32)s / _D58->getWidth();
                        f32 textureV = (f32)t / _D58->getHeight();
                        x = px * scaleX;
                        x += dx;
                        x += lbl_8063F8DC / 32.0f - left;
                        y = py * scaleY;
                        y += dy;
                        y += lbl_8063F8E0 / 32.0f;
                        textureU *= uScale;
                        textureU += u;
                        textureV *= vScale;
                        textureV += v;
                        point += 3;
                        GXPosition2f32(x, y);
                        GXColor1u32(*(const u32 *)&color);
                        GXTexCoord2f32(textureU, textureV);
                    }
                    GSrender::sInstance->fn_80233580();
                }
                fn_802380BC(GSrender::sInstance, _D20);
            }
            if (!(flags & 0xE)) {
                count = *outline;
                if (count != 0xFFFF) {
                    point = outline + 1;
                    color = _D48;
                    color.a /= 2;
                    GSrender::sInstance->setPrimitiveType(GX_LINESTRIP);
                    setLineWidth(6, GX_TO_ZERO);
                    for (i = 0; i < count; i++) {
                        pointCount = *point++;
                        GSrender::sInstance->fn_8023352C(pointCount);
                        for (j = 0; j < pointCount; j++) {
                            px = (s16)point[0] / 32.0f;
                            py = (s16)point[1] / 32.0f;
                            point += 2;
                            x = px * scaleX;
                            x += dx;
                            x += lbl_8063F8DC / 32.0f - left;
                            y = py * scaleY;
                            y += dy;
                            y += lbl_8063F8E0 / 32.0f;
                            GXPosition2f32(x, y);
                            GXColor1u32(*(const u32 *)&color);
                        }
                        GSrender::sInstance->fn_80233580();
                    }
                }
            }
        }
    }
    lbl_8063F8DC += advance;
}

// TODO Name: sets the color of the shadow with 0, of the outline with 1.
void Unk80249D38::fn_8024F86C(u32 index, GScolor<u8> color) {
    switch (index) {
        case 0: _D4C = color; break;
        case 1: _D50 = color; break;
    }
}

// TODO Name: sets the texture of the glyphs made of polygons, and the part of it that they show.
void Unk80249D38::fn_8024F8C8(GStexture *texture, f32 u, f32 v, f32 uScale, f32 vScale) {
    _D58 = texture;
    _D5C = u;
    _D60 = v;
    _D64 = uScale;
    _D68 = vScale;
    if (GSrender::sInstance->get_7a() && texture != NULL) {
        fn_8023E3C8(texture,
                    texture->mMinFilter < GX_NEAR_MIP_NEAR ? GX_NEAR_MIP_NEAR : texture->mMinFilter,
                    texture->mMagFilter < GX_NEAR_MIP_NEAR ? GX_NEAR_MIP_NEAR : texture->mMagFilter,
                    texture->mFilterFlags);
    }
    fn_8023E36C(texture, GX_REPEAT, GX_REPEAT);
}

// TODO Names: the space between two glyphs made of polygons.
void Unk80249D38::fn_8024F958(u8 spacing) {
    _D54 = spacing << 5;
}

u8 Unk80249D38::fn_8024F964() {
    return (_D54 >> 5) & 0xFF;
}

// TODO Name: sets the font of a text, and its line height unless it has one.
void Unk80249D38::fn_8024F970(Unk8015AAF0 *track, u8 font) {
    track->_18 = font;
    if (track->_26 != 0) {
        return;
    }
    if (track->_28 != 0) {
        track->_26 = lbl_803FD8C8[font];
    } else {
        track->_26 = _D6C[font];
    }
}

// TODO Name: sets the extra width of the glyphs of a text.
void Unk80249D38::fn_8024F9B8(Unk8015AAF0 *track, s8 arg1) {
    track->_34 = arg1;
}

// TODO Name: moves the position to the next line.
void Unk80249D38::fn_8024F9C4(Unk8015AAF0 *track) {
    track->_2C = track->_08;
    s32 y = track->_3C + track->_30;
    track->_30 = y + track->_26;
    if (track->_5A == 0 && lbl_8063F8CE != 0) {
        putUnit(0xFFFF);
        putUnit(0xFFFE);
    }
}

// TODO Name: ends a text.
void Unk80249D38::fn_8024FA5C(Unk8015AAF0 *track) {
    track->_64 = 0;
    track->_1E = -1;
    track->_20 = -1;
}

// TODO Name: moves the position to the start of a line that is centered or right aligned, from the width of what
// follows.
void Unk80249D38::fn_8024FA74(Unk8015AAF0 *track) {
    s16 extent;
    if (track->_10 == 0) {
        track->_2C = track->_08;
        return;
    }
    switch (track->_1A) {
        case 2:
        case 3:  break;
        case 1:
        default: track->_2C = track->_08; return;
    }
    if (_64DC4 == NULL || _64DC8 == NULL) {
        extent = (u16)lbl_80497FEC.fn_8024B084(track->_04, 1, 0);
    } else {
        u32 id = 0;
        if (track->_44 != 0) {
            id = 6;
        }
        switch (track->_18) {
            case 1:
            case 6: id += 1; break;
            case 2:
            case 7: id += 2; break;
            case 3: id += 3; break;
            case 4:
            case 8: id += 4; break;
            case 5:
            case 9: id += 5; break;
        }
        lbl_804FD4A0[0] = 0xFFFF;
        lbl_804FD4A0[1] = track->_34 + 0xF100;
        fn_8024FF60(track->_8C + 1, lbl_804FD4A0 + 2);
        _64DC4(0xFFFD, lbl_804FD4A0);
        extent = (u16)lbl_80497FEC.fn_8024B084(_64DC8(id), 1, 0);
    }
    if (track->_1A == 2) {
        track->_2C = track->_08 + (track->_10 - extent) / 2;
    } else {
        track->_2C = track->_08 + (track->_10 - extent);
    }
}

// TODO Name: reads the tables of texts at 0x80424A80, in the six languages.
void Unk80249D38::fn_8024FC4C() {
    fn_802503D8(_64DC8(0xC), lbl_80424AE0[0]);
    fn_802503D8(_64DC8(0xD), lbl_80424AE0[1]);
    fn_802503D8(_64DC8(0xE), lbl_80424AE0[2]);
    fn_802503D8(_64DC8(0xF), lbl_80424AE0[3]);
    fn_802503D8(_64DC8(0x11), lbl_80424AE0[4]);
    fn_802503D8(_64DC8(0x10), lbl_80424AE0[5]);
    fn_802503D8(_64DC8(0x12), lbl_80424A80[0]);
    fn_802503D8(_64DC8(0x13), lbl_80424A80[1]);
    fn_802503D8(_64DC8(0x14), lbl_80424A80[2]);
    fn_802503D8(_64DC8(0x15), lbl_80424A80[3]);
    fn_802503D8(_64DC8(0x17), lbl_80424A80[4]);
    fn_802503D8(_64DC8(0x16), lbl_80424A80[5]);
    fn_802503D8(_64DC8(0x1F), lbl_80424B40[0]);
    fn_802503D8(_64DC8(0x20), lbl_80424B40[1]);
    fn_802503D8(_64DC8(0x21), lbl_80424B40[2]);
    fn_802503D8(_64DC8(0x22), lbl_80424B40[3]);
    fn_802503D8(_64DC8(0x24), lbl_80424B40[4]);
    fn_802503D8(_64DC8(0x23), lbl_80424B40[5]);
    fn_802503D8(_64DC8(0x25), lbl_80424BA0[0]);
    fn_802503D8(_64DC8(0x26), lbl_80424BA0[1]);
    fn_802503D8(_64DC8(0x27), lbl_80424BA0[2]);
    fn_802503D8(_64DC8(0x28), lbl_80424BA0[3]);
    fn_802503D8(_64DC8(0x2A), lbl_80424BA0[4]);
    fn_802503D8(_64DC8(0x29), lbl_80424BA0[5]);
}

// TODO Name: allocates from the second game heap, with the size rounded up to a multiple of 32.
void *Unk80249D38::fn_8024FF3C(u32 size) {
    return GSmem::allocFromHeap(gUnkHeap2, (size + 0x1F) & ~0x1F);
}

// TODO Name: frees a block of that heap when it is not null.
void Unk80249D38::fn_8024FF4C(void *block) {
    if (block != NULL) {
        GSmem::freeToHeap(gUnkHeap2, block);
    }
}

// TODO Name: copies one line of a text.
void Unk80249D38::fn_8024FF60(u16 *src, u16 *dst) {
    while (true) {
        u16 unit = *src;
        if (unit == 0) {
            break;
        }
        if (unit == 0xFFFF) {
            if (src[1] == 0xFFFF || src[1] == 0xFFFE) {
                break;
            }
            *dst++ = 0xFFFF;
            *dst++ = src[1];
            src += 2;
        } else {
            *dst = unit;
            src++;
            dst++;
        }
    }
    *dst = 0;
}

// TODO Names: the functions below call the methods of the object of the game.
void fn_8024FFC4(const u16 *glyphs,
                 u32 *messageIndex,
                 Unk80249D38Callback0 arg2,
                 Unk80249D38Callback1 arg3,
                 Unk80249D38Callback2 arg4,
                 u16 *heights,
                 s16 *lineHeights) {
    u16 *usedHeights = heights;
    s16 *usedLineHeights = lineHeights;
    if (usedHeights == NULL) {
        usedHeights = const_cast<u16 *>(lbl_803FD8F0);
    }
    if (usedLineHeights == NULL) {
        usedLineHeights = const_cast<s16 *>(lbl_803FD8DC);
    }
    lbl_80497FEC.fn_80249D38(glyphs, messageIndex, arg2, arg3, arg4, usedHeights, usedLineHeights);
}

void fn_8025004C(void *file) {
    lbl_80497FEC.fn_8024A464(file);
}

void fn_8025005C(void *file) {
    lbl_80497FEC.fn_8024A758(file);
}

void fn_8025006C(u32 *file) {
    lbl_80497FEC.fn_8024AE58(file);
}

void fn_8025007C(void *file) {
    lbl_80497FEC.fn_8024AB50(file);
}

void fn_8025008C(void *file) {
    lbl_80497FEC.fn_8024AFA4(file);
}

// TODO Name: puts a text on screen unless it is there.
u32 fn_8025009C(u32 message, s32 x, s32 y, s16 arg3, s16 arg4, u32 color, u8 arg6, s16 arg7) {
    if (lbl_80497FEC.fn_8024BB74(message)) {
        return 1;
    }
    return lbl_80497FEC.fn_8024B4B4(message, x, y, arg3, arg4, color, 0, arg6, arg7);
}

// TODO Name: draws a text at once.
void fn_80250134(u32 message, s32 x, s32 y, s16 arg3, s16 arg4, u32 color) {
    lbl_80497FEC.fn_8024B4B4(message, x, y, arg3, arg4, color, 1, 0, 1);
}

void fn_802501AC(const u16 *text, u32 arg1, s32 x, s32 y, s16 arg4, s16 arg5, u32 color) {
    lbl_80497FEC.fn_8024B8FC(text, arg1, x, y, arg4, arg5, color);
}

// TODO Name: draws a text at once, right aligned.
void fn_80250220(u32 message, s32 x, s32 y, s16 arg3, s16 arg4, u32 color) {
    s16 width = (u16)lbl_80497FEC.fn_8024B084(message, 1, 0);
    x += arg3 - width;
    lbl_80497FEC.fn_8024B4B4(message, x, y, arg3, arg4, color, 1, 0, 1);
}

void fn_802502BC() {
    lbl_80497FEC.fn_8024BC58();
}

void fn_802502C8() {
    lbl_80497FEC.fn_8024B3D4();
}

u32 fn_802502D4(u32 value) {
    return lbl_80497FEC.fn_8024B440(value);
}

// TODO Name: fn_8016A7E0 waits up to 100 frames while it returns TRUE for the text id 0x508A
BOOL fn_802502E4(u32 value) {
    return lbl_80497FEC.fn_8024B4B0(value);
}

// TODO Name: returns the text with the given ID, without the four units that select its font and its spacing.
const u16 *fn_802502F4(u32 textID) {
    const u16 *text = static_cast<const u16 *>(lbl_80497FEC.fn_8024AFFC(textID));
    if (text != NULL) {
        text += 4;
    }
    return text;
}

void fn_8025032C(Unk8015AAF0 *track) {
    lbl_80497FEC.fn_8024C504(track);
}

// TODO Name: allocates from the heap of the object, or returns null for a size of 0.
void *fn_8025033C(u32 size) {
    if (size == 0) {
        return NULL;
    }
    return lbl_80497FEC.fn_8024FF3C(size);
}

void fn_80250360(void *block) {
    lbl_80497FEC.fn_8024FF4C(block);
}

void fn_80250370(Unk8015AAF0 *track, u8 font) {
    lbl_80497FEC.fn_8024F970(track, font);
}

void fn_80250388(Unk8015AAF0 *track) {
    lbl_80497FEC.fn_8024C440(track);
}

u32 fn_80250398(u32 key, u8 flag, u8 arg2) {
    return lbl_80497FEC.fn_8024B084(key, flag, arg2);
}

u32 fn_802503B8(const void *text, u8 arg1, u8 arg2) {
    return lbl_80497FEC.fn_8024B11C(text, arg1, arg2);
}

s16 fn_802503D8(u32 key, u16 *out) {
    return lbl_80497FEC.fn_8024B364(key, out);
}

void fn_802503F0(Unk8015AAF0 *track) {
    lbl_80497FEC.fn_8024FA74(track);
}

void fn_80250400(Unk8015AAF0 *track, const void *arg1, const void *arg2) {
    lbl_80497FEC.fn_8024B9C4(track, arg1, arg2);
}

// TODO Name: draws a text with the font made of polygons.
void fn_80250420(const u16 *text, s16 x, s16 y, GScolor<u8> color, f32 scale, u8 arg5) {
    lbl_80497FEC.fn_8024D918(text, x, y, 16384.0f * scale, GScolor<u8>(color), arg5, TRUE);
}

// TODO Name: same as fn_80250420 for a text ID.
void fn_802504A0(u32 message, s16 x, s16 y, GScolor<u8> color, f32 scale, u8 arg5) {
    lbl_80497FEC.fn_8024B364(message, lbl_804FD8A0);
    lbl_80497FEC.fn_8024D918(lbl_804FD8A0, x, y, 16384.0f * scale, GScolor<u8>(color), arg5, TRUE);
}

// TODO Name: width of a text in the font made of polygons.
u16 fn_80250560(const u16 *text, f32 scale) {
    return fn_80250584(text, scale);
}

// TODO Name: size of a text in the font made of polygons, the height in the high half.
u32 fn_80250584(const u16 *text, f32 scale) {
    return lbl_80497FEC.fn_8024D918(text, 0, 0, 16384.0f * scale, GScolor<u8>(0, 0, 0, 0), 0, FALSE);
}

void fn_802505F0(u32 index, GScolor<u8> color) {
    lbl_80497FEC.fn_8024F86C(index, color);
}

void fn_80250644(GStexture *texture, f32 arg1, f32 arg2, f32 arg3, f32 arg4) {
    lbl_80497FEC.fn_8024F8C8(texture, arg1, arg2, arg3, arg4);
}

void fn_80250654(u8 arg0) {
    lbl_80497FEC.fn_8024F958(arg0);
}

u8 fn_80250664() {
    return lbl_80497FEC.fn_8024F964();
}

// TODO Name: draws the frame of a window. Returns false when one of its textures is missing.
bool Unk80249D38::fn_80250670(f32 left, f32 right, f32 top, f32 bottom) {
    if (_D0C == NULL) {
        _D0C = (GStexture *)_64DC8(0x2B);
    }
    if (_D10 == NULL) {
        _D10 = (GStexture *)_64DC8(0x2C);
    }
    if (_D14 == NULL) {
        _D14 = (GStexture *)_64DC8(0x2D);
    }
    if (_D0C == NULL || _D10 == NULL || _D14 == NULL) {
        return false;
    }
    GScolor<u8> color(0xFF, 0xFF, 0xFF, 0xC0);
    GSrender::sInstance->setCullMode(GX_CULL_BACK);
    GSrender::sInstance->setBlend(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA);
    fn_802380BC(GSrender::sInstance, _D1C);
    GSrender::sInstance->setEfbUpdate(true, true, false);
    GSrender::sInstance->setZCompare(false, GX_LEQUAL);
    GSrender::sInstance->setTexture(0, _D14);
    GSrender::sInstance->setPrimitiveType(GX_QUADS);
    GSrender::sInstance->fn_8023352C(4);
    GXPosition2f32(left + 8.0f, top + 8.0f);
    GXColor1u32(*(u32 *)&color);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition2f32(right - 8.0f, top + 8.0f);
    GXColor1u32(*(u32 *)&color);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition2f32(right - 8.0f, bottom - 8.0f);
    GXColor1u32(*(u32 *)&color);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition2f32(left + 8.0f, bottom - 8.0f);
    GXColor1u32(*(u32 *)&color);
    GXTexCoord2f32(0.0f, 1.0f);
    GSrender::sInstance->fn_80233580();
    GSrender::sInstance->setTexture(0, _D10);
    GSrender::sInstance->fn_8023352C(4);
    GXPosition2f32(left + 8.0f, top);
    GXColor1u32(*(u32 *)&color);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition2f32(right - 8.0f, top);
    GXColor1u32(*(u32 *)&color);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition2f32(right - 8.0f, top + 8.0f);
    GXColor1u32(*(u32 *)&color);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition2f32(left + 8.0f, top + 8.0f);
    GXColor1u32(*(u32 *)&color);
    GXTexCoord2f32(0.0f, 1.0f);
    GSrender::sInstance->fn_80233580();
    GSrender::sInstance->fn_8023352C(4);
    GXPosition2f32(left + 8.0f, bottom - 8.0f);
    GXColor1u32(*(u32 *)&color);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition2f32(right - 8.0f, bottom - 8.0f);
    GXColor1u32(*(u32 *)&color);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition2f32(right - 8.0f, bottom);
    GXColor1u32(*(u32 *)&color);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition2f32(left + 8.0f, bottom);
    GXColor1u32(*(u32 *)&color);
    GXTexCoord2f32(0.0f, 0.0f);
    GSrender::sInstance->fn_80233580();
    GSrender::sInstance->fn_8023352C(4);
    GXPosition2f32(left, top + 8.0f);
    GXColor1u32(*(u32 *)&color);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition2f32(left + 8.0f, top + 8.0f);
    GXColor1u32(*(u32 *)&color);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition2f32(left + 8.0f, bottom - 8.0f);
    GXColor1u32(*(u32 *)&color);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition2f32(left, bottom - 8.0f);
    GXColor1u32(*(u32 *)&color);
    GXTexCoord2f32(0.0f, 0.0f);
    GSrender::sInstance->fn_80233580();
    GSrender::sInstance->fn_8023352C(4);
    GXPosition2f32(right - 8.0f, top + 8.0f);
    GXColor1u32(*(u32 *)&color);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition2f32(right, top + 8.0f);
    GXColor1u32(*(u32 *)&color);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition2f32(right, bottom - 8.0f);
    GXColor1u32(*(u32 *)&color);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition2f32(right - 8.0f, bottom - 8.0f);
    GXColor1u32(*(u32 *)&color);
    GXTexCoord2f32(1.0f, 1.0f);
    GSrender::sInstance->fn_80233580();
    GSrender::sInstance->setTexture(0, _D0C);
    GSrender::sInstance->fn_8023352C(4);
    GXPosition2f32(left, top);
    GXColor1u32(*(u32 *)&color);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition2f32(left + 8.0f, top);
    GXColor1u32(*(u32 *)&color);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition2f32(left + 8.0f, top + 8.0f);
    GXColor1u32(*(u32 *)&color);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition2f32(left, top + 8.0f);
    GXColor1u32(*(u32 *)&color);
    GXTexCoord2f32(0.0f, 1.0f);
    GSrender::sInstance->fn_80233580();
    GSrender::sInstance->fn_8023352C(4);
    GXPosition2f32(right - 8.0f, top);
    GXColor1u32(*(u32 *)&color);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition2f32(right, top);
    GXColor1u32(*(u32 *)&color);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition2f32(right, top + 8.0f);
    GXColor1u32(*(u32 *)&color);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition2f32(right - 8.0f, top + 8.0f);
    GXColor1u32(*(u32 *)&color);
    GXTexCoord2f32(1.0f, 1.0f);
    GSrender::sInstance->fn_80233580();
    GSrender::sInstance->fn_8023352C(4);
    GXPosition2f32(left, bottom - 8.0f);
    GXColor1u32(*(u32 *)&color);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition2f32(left + 8.0f, bottom - 8.0f);
    GXColor1u32(*(u32 *)&color);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition2f32(left + 8.0f, bottom);
    GXColor1u32(*(u32 *)&color);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition2f32(left, bottom);
    GXColor1u32(*(u32 *)&color);
    GXTexCoord2f32(0.0f, 0.0f);
    GSrender::sInstance->fn_80233580();
    GSrender::sInstance->fn_8023352C(4);
    GXPosition2f32(right - 8.0f, bottom - 8.0f);
    GXColor1u32(*(u32 *)&color);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition2f32(right, bottom - 8.0f);
    GXColor1u32(*(u32 *)&color);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition2f32(right, bottom);
    GXColor1u32(*(u32 *)&color);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition2f32(right - 8.0f, bottom);
    GXColor1u32(*(u32 *)&color);
    GXTexCoord2f32(1.0f, 0.0f);
    GSrender::sInstance->fn_80233580();
    return true;
}

// TODO Name: sets how much narrower the glyphs made of polygons are for the languages other than Japanese.
void fn_80250ECC(f32 arg0) {
    lbl_8063F8D8 = arg0;
}

void fn_80250ED4() {
    lbl_8063F8D8 = 0.59f;
}
