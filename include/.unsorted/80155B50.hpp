#pragma once

#include "ds/constants/types.hpp"
#include "gs/GScolor.hpp"
#include "gs/GSmath.hpp"

#include <revolution/types.h>

class GScamera;
class GSlight;
class GSobject;
class GSparticle;
class GSscene;
class GStexture;
struct GSsceneData;

// The HP gauge of a Pokemon, in front of the scene.
// size: 0x74
struct Unk80155B50_014 {
    /* 0x00 */ GSscene *_00[2];
    /* 0x08 */ GSobject *_08[2]; // first object of each scene: the panel and the gauge
    /* 0x10 */ GSparticle *_10;
    /* 0x14 */ GStexture *_14; // texture of the text of _1c
    /* 0x18 */ GStexture *_18; // same in white, for the outline
    /* 0x1C */ u16 _1c[24];    // text: two control codes, then the nickname
    /* 0x4C */ f32 _4c;        // HP at the end
    /* 0x50 */ f32 _50;        // HP lost each frame
    /* 0x54 */ f32 _54;        // HP shown
    /* 0x58 */ f32 _58;        // maximum HP
    /* 0x5C */ f32 _5c;        // length of the animation of the gauge for one HP
    /* 0x60 */ u32 _60;        // frames, from 0x40000000 once the gauge moves
    /* 0x64 */ u8 _64;         // state of fn_80156C28
    /* 0x65 */ u8 _65;         // index in lbl_8041E818, also the animation of the panel
    /* 0x66 */ u8 _66;         // PokemonType
    /* 0x67 */ u8 _67;         // whether the gauge is used
    /* 0x68 */ u32 _68;        // Pokemon: argument of fn_80036D3C
    /* 0x6C */ u8 _6c;         // index of _14 in the textures of the panel
    /* 0x6D */ u8 _6d;         // the same for the four sides of the outline
    /* 0x6E */ u8 _6e;
    /* 0x6F */ u8 _6f;
    /* 0x70 */ u8 _70;
    /* 0x71 */ u8 _71; // index of this gauge
    /* 0x72 */ u8 _unk72[0x2];
};

// The HP gauges in front of the scene, with their own camera and light.
// size: 0x1F8
class Unk80155B50 {
public:
    Unk80155B50(const u32 *fileIds);
    ~Unk80155B50();

    s32 fn_80155CBC(f32 x, f32 y, GSvec rotation, u32 hp, u32 previousHp, u32 maxHp, u32 arg6, u32 type, GSvec scale);
    BOOL fn_801564E4(Unk80155B50_014 *gauge, s32 index);
    void fn_801565E4(Unk80155B50_014 *gauge, u32 arg1, const GScolor<u8> &color, BOOL outline);
    BOOL fn_80156B60();
    static void fn_80156C28(f32 deltaTime);
    static void fn_80157188();
    BOOL fn_8015718C();
    BOOL fn_801572AC();
    BOOL fn_80157314(Unk80155B50_014 *gauge, s32 index);
    BOOL fn_801573E4(Unk80155B50_014 *gauge, s32 index);
    void fn_801574B4();
    void fn_80157524(Unk80155B50_014 *gauge);
    f32 fn_80157680(Unk80155B50_014 *gauge, s32 index);
    void fn_80157730();

    /* 0x000 */ GSsceneData *_000[2];
    /* 0x008 */ GScamera *_008;
    /* 0x00C */ GScamera *_00c; // camera of the render target before fn_8015718C
    /* 0x010 */ GSlight *_010;
    /* 0x014 */ Unk80155B50_014 _014[4];
    /* 0x1E4 */ u8 _1e4[TYPE_DARK + 1]; // for each type, one bit for each gauge that plays its sound
    /* 0x1F6 */ u8 _unk1F6[0x2];
};

BOOL fn_801577C4();
