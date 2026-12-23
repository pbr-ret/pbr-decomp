#pragma once

#include "ds/pokemon.hpp"

#include <revolution/types.h>

class GStexture;
class Unk803906B0;
class Unk803967C0;
struct Unk8005AF78;

// An icon of a Pokemon.
// size: 0x28
struct Unk80478178_024_00 {
    // The species, with the gender at bit 16 and the form at bit 18 when they change the icon. 0 when unused.
    /* 0x00 */ u32 mKey;
    /* 0x04 */ u16 mSpecies;
    /* 0x06 */ u8 mGender;
    /* 0x08 */ GStexture *mTexture;
    /* 0x0C */ bool mIsLoaded;
    /* 0x0D */ u8 mState;
    // Updates before the entry can be used for another icon.
    /* 0x0E */ u8 mUseTimer;
    /* 0x10 */ u16 mForm;
    /* 0x14 */ u32 mFileId;
    /* 0x18 */ u8 _unk18[0x10];
};

// size: 0x84
struct Unk80478178_024 {
    /* 0x00 */ Unk80478178_024_00 *mEntries;
    /* 0x04 */ u32 mCount;
    // Where to look first for an entry to use.
    /* 0x08 */ u32 mNext;
    // The files to load, and the entry of each one.
    /* 0x0C */ u32 mFileIds[17];
    /* 0x50 */ u16 mFileEntries[17];
    /* 0x72 */ u16 mFileCount;
    /* 0x74 */ bool mIsLoading;
    /* 0x78 */ u8 _unk78[0xC];
};

// TODO The icons of Pokemon in memory. A and B are the two sets of icons, from the archives 0x3E9 and 0x3EE.
// size: 0x130
class Unk80478178 {
public:
    ~Unk80478178();

    void fn_8005B4A4(u32 count);
    void fn_8005B5BC(u32 count);
    int fn_8005B6D4(int species, u8 gender, u32 form);
    GStexture *fn_8005B95C(int species, u8 gender, int isShiny, int arg3, Unk8005AF78 *texCoords, u32 form);
    void fn_8005BC54(u16);
    void fn_8005BCA0();
    int fn_8005C06C(int species, u8 gender, u32 form);
    GStexture *fn_8005C2F4(int species, u8 gender, int isShiny, Unk8005AF78 *texCoords, u32 form);
    void fn_8005C590(u16);
    void fn_8005C5DC();

private:
    /* 0x000 */ u8 _unk000[0x20];
    /* 0x020 */ Unk803906B0 *mTableA;
    /* 0x024 */ Unk80478178_024 mCacheA;
    /* 0x0A8 */ Unk803967C0 *mTableB;
    /* 0x0AC */ Unk80478178_024 mCacheB;
};

void fn_8005C9A8(u32 count);
void fn_8005C9B8(u32 count);
void fn_8005C9C8();
int fn_8005CA00(BoxPokemon *boxMon);
GStexture *fn_8005CB24(BoxPokemon *boxMon, int arg1, Unk8005AF78 *texCoords);
GStexture *fn_8005CCD4(BoxPokemon *boxMon, int arg1, Unk8005AF78 *texCoords);
