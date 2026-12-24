#include ".unsorted/800E96C4.hpp"

#include ".unsorted/8000ADC0.hpp"
#include ".unsorted/800559D4.hpp"
#include ".unsorted/800598F8.hpp"
#include ".unsorted/8005A588.hpp"
#include ".unsorted/8005B4A4.hpp"
#include ".unsorted/800AA470.hpp"
#include ".unsorted/800B9E10.hpp"
#include ".unsorted/800E4234.hpp"
#include ".unsorted/800F8AC4.hpp"
#include ".unsorted/8011C954.hpp"
#include ".unsorted/80158E50.hpp"
#include ".unsorted/8015D390.hpp"
#include ".unsorted/80176EB4.hpp"
#include ".unsorted/80249D38.hpp"
#include ".unsorted/80250F18.hpp"
#include ".unsorted/80253FEC.hpp"
#include ".unsorted/8038F1CC.hpp"
#include "decomp.h"
#include "ds/constants/species.hpp"
#include "ds/constants/types.hpp"
#include "ds/pokemon.hpp"
#include "gs/GScache.hpp"
#include "gs/GSfsys.hpp"
#include "gs/GSmath.hpp"
#include "gs/GSmem.hpp"
#include "gs/GSrender.hpp"
#include "gs/render/GStexture.hpp"

#include <math.h>
#include <revolution/os.h>
#include <string.h>

#include "common.hpp"

// TODO Name of the unit unknown: the storage screen.

/* 0x8047D978 */ Unk8047D978 lbl_8047D978[174];
/* 0x8047DAE0 */ Unk8047DAE0 lbl_8047DAE0;
/* 0x804802D0 */ u16 lbl_804802D0[10][32];

/* 0x80417570 */ u8 lbl_80417570[17] = {
    TYPE_NORMAL,
    TYPE_FIGHTING,
    TYPE_FIRE,
    TYPE_WATER,
    TYPE_POISON,
    TYPE_GROUND,
    TYPE_ELECTRIC,
    TYPE_GRASS,
    TYPE_FLYING,
    TYPE_BUG,
    TYPE_ICE,
    TYPE_PSYCHIC,
    TYPE_ROCK,
    TYPE_GHOST,
    TYPE_DRAGON,
    TYPE_DARK,
    TYPE_STEEL,
};

/* 0x8063EF18 */ u16 lbl_8063EF18[2];
/* 0x8063EF1C */ u16 lbl_8063EF1C[2];
/* 0x8063EF20 */ u16 lbl_8063EF20[2];
/* 0x8063EF24 */ u8 lbl_8063EF24;

// fn_80059A6C gives the number of the selected button, and this bit when it was pressed.
#define INPUT_PRESSED 0x80000000
#define INPUT_BACK 0xFFFF

// What fn_80253DD0 gives for an animation that played to its end.
#define ANIMATION_DONE 3

#define SOUND_REFUSED 0x222
#define SOUND_MOVED 0x223

static inline Unk80250F18_88 *getText(s16 handle, const Unk8025402C *element) {
    Unk80250F18_88 *text;
    fn_80253E8C(handle, element, 5, &text);
    return text;
}

static inline BoxPokemon *getPartyPokemon(Unk8015F6E0 *save, u32 slot) {
    return Pokemon_GetBoxPokemon(save->_000cc[slot].mon());
}

// The Pokemon at a place of the shown list.
static inline BoxPokemon *getFoundPokemon(Unk8015F6E0 *save, Unk8047DAE0 *screen, u32 place) {
    u16 index = screen->_22f2[place];
    if (index < MAX_PARTY_SIZE) {
        return Pokemon_GetBoxPokemon(save->_000cc[index].mon());
    }
    return save->_005f8[index - MAX_PARTY_SIZE].boxMon();
}

// The Pokemon at an index of a list: 0 to 5 for the party, then the boxes.
static inline BoxPokemon *getPokemon(Unk8015F6E0 *save, u16 index) {
    if (index < MAX_PARTY_SIZE) {
        return getPartyPokemon(save, index);
    }
    return save->_005f8[index - MAX_PARTY_SIZE].boxMon();
}

// Adds a Pokemon to the shown list and to the list of the search.
static inline void addFound(Unk8047DAE0 *screen, u16 list, u16 &count, u16 index) {
    screen->_22f2[count] = index;
    screen->_00d2[list][count] = index;
    count++;
}

// The list that a search fills: the one after the current list, except for the last.
static inline u16 getNextList(const Unk8047DAE0 *screen) {
    if (screen->_00d0_13_11 < UNK_8047DAE0_SEARCH_COUNT) {
        return screen->_00d0_13_11 + 1;
    }
    return screen->_00d0_13_11;
}

// Lists the items from first to last that a Pokemon holds.
static inline void addItems(const Unk8047DAE0 *screen, u16 &count, u16 first, u16 last) {
    for (u16 item = first; item <= last; item++) {
        if ((screen->_275d[item >> 3] >> (item & 7)) & 1) {
            lbl_8047D978[count++]._0_15_1 = item;
        }
    }
}

// Makes the addresses in a texture file that was already used relative to the start of the file again.
static inline void makeRelative(GStexture *file) {
    file->mFlags &= ~1;
    if (reinterpret_cast<u32>(file->mMipmaps[0]) & 0x80000000) {
        file->mMipmaps[0] =
            reinterpret_cast<void *>(reinterpret_cast<u32>(file->mMipmaps[0]) - reinterpret_cast<u32>(file));
    }
    if (file->mTextureFormat <= GS_TF_C8 && (reinterpret_cast<u32>(file->mTlutData) & 0x80000000)) {
        file->mTlutData =
            reinterpret_cast<void *>(reinterpret_cast<u32>(file->mTlutData) - reinterpret_cast<u32>(file));
    }
}

// The place in the party of a cell of the grid of 6 by 5, whose middle columns show the party.
static inline u32 getPartySlot(u32 cell) {
    switch (cell) {
        case 2:  return 0;
        case 3:  return 1;
        case 8:  return 2;
        case 9:  return 3;
        case 14: return 4;
        case 15: return 5;
        default: return 0;
    }
}

// TODO Replace with a getter of this quotient in GSvideo once its header has one.
class VideoAccess : public GSrender {
public:
    // The seconds that the video has run for.
    static f64 getTime() {
        VideoAccess *video = static_cast<VideoAccess *>(GSrender::sInstance);
        return video->_a0 / video->getRefreshRate();
    }
};

static inline void playAnimation(u32 layout, u32 animation, u32 speed = 0) {
    fn_80253DB0(fn_800EA380(layout), animation, speed);
}

static inline void setShown(u32 layout, BOOL isShown) {
    fn_80253DF0(fn_800EA380(layout), 8, isShown);
}

static inline u16 getAnimationState(u32 layout) {
    return fn_80253DD0(fn_800EA380(layout));
}

// Puts the ways to search that are not in the first count places of _2756 after them.
static inline void completeSearches(Unk8047DAE0 *screen, u32 count) {
    u8 used;
    u32 i;
    for (i = 0, used = 0; i < count; i++) {
        used |= 1 << screen->_2756[i];
    }
    for (; count < UNK_8047DAE0_SEARCH_COUNT; count++) {
        for (u8 way = 0; way < UNK_8047DAE0_SEARCH_COUNT; way++) {
            u32 bit = 1 << way;
            if (!(used & bit)) {
                screen->_2756[count] = way;
                used |= bit;
                break;
            }
        }
    }
}

// The same with 16-bit indices, for fn_800F3E9C.
static inline void completeSearches16(Unk8047DAE0 *screen, u16 count) {
    u8 used;
    u16 i;
    for (i = 0, used = 0; i < count; i++) {
        used |= 1 << screen->_2756[i];
    }
    for (; count < UNK_8047DAE0_SEARCH_COUNT; count++) {
        for (u8 way = 0; way < UNK_8047DAE0_SEARCH_COUNT; way++) {
            u32 bit = 1 << way;
            if (!(used & bit)) {
                screen->_2756[count] = way;
                used |= bit;
                break;
            }
        }
    }
}

// The buttons of a page of the list of held items.
static inline void setItemButtons() {
    fn_800598F8(0, 0);
    fn_800599C8(1, 3, 14, 0, 0, 0);
    fn_800599C8(2, 0, 10, 0, 3, 0);
    fn_800599C8(3, 2, 13, 0, 1, 0);
    fn_800599C8(10, 20, 0, 2, 11, 0);
    fn_800599C8(11, 10, 0, 2, 12, 0);
    fn_800599C8(12, 11, 0, 3, 13, 0);
    fn_800599C8(13, 12, 0, 3, 14, 0);
    fn_800599C8(14, 13, 0, 1, 21, 0);
}

// The Pokemon of the team that the chosen one may replace, or NULL.
static inline BoxPokemon *getReplacedPokemon() {
    Unk80058EA0_1FC *member = fn_800E5DEC(fn_800BA7EC(12), lbl_8047CE18[fn_800BA7EC(11)]._0_7_1);
    if (member->_8a_7) {
        return member->boxMon();
    }
    return NULL;
}

Unk8047D604::Unk8047D604() {}

Unk8047D604::~Unk8047D604() {
    for (s32 i = 0; i < 4; i++) {
        _18[i]->fn_8023E2D0();
        _18[i] = NULL;
    }
}

// TODO Clears the object of the storage screen.
void fn_800E9740() {
    for (u32 i = 0; i < 15; i++) {
        lbl_8047DAE0._0048[i] = NULL;
        lbl_8047DAE0._00b0[i] = -1;
    }
    lbl_8047DAE0._0084 = NULL;
    memset(lbl_8047DAE0._0000, 0, sizeof(lbl_8047DAE0._0000));
    lbl_8047DAE0._00a8 = UNK_8047DAE0_SEARCH_SPECIES;
    lbl_8047DAE0._00aa = 0;
    lbl_8047DAE0._00ac = 0;
    lbl_8047DAE0._27ec = 0;
    lbl_8047DAE0._00d0_6_1 = 0;
    memset(lbl_8047DAE0._27a8, 0, sizeof(lbl_8047DAE0._27a8));
}

// TODO Name: loads the files of the storage screen and creates its layouts. arg0 is the mode that the callers later
// give to fn_800E9F50; the status screen gets the mode 2 for 0, else 1.
void fn_800E9838(int arg0) {
    Unk8047DAE0 *screen = &lbl_8047DAE0;
    GSfsys::loadFsys(0x3F5);
    screen->_0048[13] = fn_800F8094(0xE, 0x44E1A00);
    screen->_0048[14] = fn_800F8094(0xE, 0x19A51A00);
    screen->_0048[0] = fn_800F8094(0x3F5, 0x195E1A00);
    screen->_0048[1] = fn_800F8094(0x3F5, 0x195E1A00);
    screen->_0048[2] = fn_800F8094(0x3F5, 0x195F1A00);
    screen->_0048[3] = fn_800F8094(0x3F5, 0x195F1A00);
    screen->_0048[4] = fn_800F8094(0x3F5, 0x19601A00);
    screen->_0048[5] = fn_800F8094(0x3F5, 0x19611A00);
    screen->_0048[6] = fn_800F8094(0x3F5, 0x19621A00);
    screen->_0048[7] = fn_800F8094(0x3F5, 0x19631A00);
    screen->_0048[8] = fn_800F8094(0x3F5, 0x19681A00);
    screen->_0048[9] = fn_800F8094(0x3F5, 0x1B741A00);
    screen->_0048[10] = fn_800F8094(0x3F5, 0x1B741A00);
    screen->_0048[11] = fn_800F8094(0x3F5, 0x19661A00);
    screen->_0048[12] = fn_800F8094(0x3F5, 0x19671A00);
    screen->_00b0[0] = fn_80253C38(screen->_0048[0], fn_800ED200, fn_800EDB00, fn_800F0CCC, -1, 0, TRUE, 0);
    screen->_00b0[1] = fn_80253C38(screen->_0048[1], fn_800ED200, fn_800EDB00, fn_800F0CCC, -1, 0, TRUE, 0);
    screen->_00b0[2] = fn_80253C38(screen->_0048[2], fn_800ED418, NULL, fn_800F1938, -1, 0, TRUE, 0);
    screen->_00b0[3] = fn_80253C38(screen->_0048[3], fn_800ED418, NULL, fn_800F1938, -1, 0, TRUE, 0);
    screen->_00b0[4] = fn_80253C38(screen->_0048[4], NULL, fn_800EDA78, fn_800EF304, -1, 0, TRUE, 0);
    screen->_00b0[5] = fn_80253C38(screen->_0048[5], NULL, fn_800EDF30, fn_800F1B50, -1, 0, TRUE, 0);
    screen->_00b0[6] = fn_80253C38(screen->_0048[6], NULL, fn_800EE730, fn_800F27C4, -1, 0, TRUE, 0);
    screen->_00b0[7] = fn_80253C38(screen->_0048[7], fn_800ED608, fn_800EEAF8, fn_800F2D80, -1, 0, TRUE, 0);
    screen->_00b0[8] = fn_80253C38(screen->_0048[8], fn_800ED608, fn_800EEFE0, fn_800F2F38, -1, 0, TRUE, 0);
    screen->_00b0[9] = fn_80253C38(screen->_0048[9], fn_800ED730, fn_800EF044, fn_800F3114, -1, 0, TRUE, 0);
    screen->_00b0[10] = fn_80253C38(screen->_0048[10], fn_800ED730, fn_800EF044, NULL, -1, 0, TRUE, 0);
    screen->_00b0[11] = fn_80253C38(screen->_0048[11], NULL, fn_800EDF30, fn_800F2134, -1, 0, TRUE, 0);
    screen->_00b0[12] = fn_80253C38(screen->_0048[12], fn_800ED608, fn_800EE98C, fn_800F2BB4, -1, 0, TRUE, 0);
    screen->_00b0[13] = fn_80253C38(screen->_0048[13], NULL, NULL, fn_800EF22C, -1, 0, TRUE, 0);
    screen->_00b0[14] = fn_80253C38(screen->_0048[14], NULL, fn_800ED9E8, NULL, -1, 0, TRUE, 0);
    fn_80253DF0(screen->_00b0[0], 10, 1);
    fn_80253DF0(screen->_00b0[1], 10, 1);
    fn_80253DF0(screen->_00b0[2], 10, 1);
    fn_80253DF0(screen->_00b0[3], 10, 1);
    fn_80253DF0(screen->_00b0[9], 10, 1);
    fn_80253DF0(screen->_00b0[10], 10, 1);
    screen->_0088 = fn_80253F6C(NULL, NULL, -1);

    u32 size = GScache::getCachedFileSize(0x3F5, 0x195D0C00);
    screen->_0084 = GSmem::allocFromHeap(gUnkHeap1, OSRoundUp32B(size));
    GStexture *texture = static_cast<GStexture *>(GScache::getCachedFile(0x3F5, 0x195D0C00));
    makeRelative(texture);
    memcpy(screen->_0084, texture, size);
    texture = fn_8023D6CC(screen->_0084);
    if (GSrender::sInstance->get_7a() && texture) {
        fn_8023E3C8(texture,
                    texture->mMinFilter < GX_NEAR_MIP_NEAR ? GX_NEAR_MIP_NEAR : texture->mMinFilter,
                    texture->mMagFilter < GX_NEAR_MIP_NEAR ? GX_NEAR_MIP_NEAR : texture->mMagFilter,
                    texture->mFilterFlags);
    }
    DCFlushRange(texture, size);
    GSrender::sInstance->invalidateTextureCache();
    GScache::freeFileCacheEntry(0x3F5, 0x195D0C00);
    GSfsys::fn_80249890(0x3F5);
    GScache::freeFsysCacheEntries(0x3F5);

    fn_800AA508(12, lbl_8063EF18, 0);
    fn_800AAE2C(0);
    if (arg0 == 0) {
        fn_800F8BF4(2);
    } else {
        fn_800F8BF4(1);
    }
    memset(lbl_8047D978, 0, sizeof(lbl_8047D978));
    screen->_00ae = 0x4000;
    lbl_8063EF18[0] = lbl_8063EF18[1] = 0xFFFF;
    lbl_8063EF20[0] = lbl_8063EF20[1] = 0xFFFF;
    lbl_8063EF1C[0] = lbl_8063EF1C[1] = 0xFFFF;
}

// TODO Name: ends the storage screen.
void fn_800E9E50() {
    s32 i;
    for (i = 0; i < 15; i++) {
        if (lbl_8047DAE0._00b0[i] != -1) {
            fn_80253CCC(lbl_8047DAE0._00b0[i]);
        }
        if (lbl_8047DAE0._0048[i]) {
            fn_800F8114(lbl_8047DAE0._0048[i]);
        }
        lbl_8047DAE0._00b0[i] = -1;
        lbl_8047DAE0._0048[i] = NULL;
    }
    if (lbl_8047DAE0._0084) {
        fn_800F8114(lbl_8047DAE0._0084);
        lbl_8047DAE0._0084 = NULL;
    }
    fn_80253F8C(lbl_8047DAE0._0088);
    lbl_8047DAE0._0088 = -1;
    for (i = 0; i < MAX_PC_BOXES; i++) {
        if (lbl_8047DAE0._0000[i]) {
            lbl_8047DAE0._0000[i]->fn_8023E2D0();
            lbl_8047DAE0._0000[i] = NULL;
        }
    }
    fn_800F92D8();
    fn_800AB9EC();
    lbl_8047DAE0._00ae = 0x4000;
}

// TODO Name: opens the storage screen, and draws the small pictures of the boxes.
void fn_800E9F50(u32 arg0) {
    u16 box;
    u32 i;
    u16 color;
    u8 x;
    u8 count;
    u8 left;
    Unk8047DAE0 *screen = &lbl_8047DAE0;
    Unk8015F6E0 *save = fn_8015F6E0();
    fn_80253F6C(fn_800EA3A8, fn_800ED1FC, screen->_0088);
    screen->_00ce_2_1 = arg0;
    if (screen->_00ce_2_1 == 0) {
        fn_800562BC();
    }
    fn_800E553C();
    if (arg0 == 0) {
        fn_800579FC(2);
    }
    for (box = 0; box < MAX_PC_BOXES; box++) {
        u16 *texels = NULL;
        lbl_8047DAE0._0000[box] = fn_8023D974(44, 36, GS_TF_RG5A3, 0, 0, 0);
        if (lbl_8047DAE0._0000[box]) {
            texels = reinterpret_cast<u16 *>(fn_8023E434(lbl_8047DAE0._0000[box], 0));
            memset(texels, 0, 44 * 36 * sizeof(u16));
        }
        count = 0;
        for (i = 0; i < MAX_MONS_PER_BOX; i++) {
            if (fn_80056BD4(save->_005f8[(u16)i + box * MAX_MONS_PER_BOX].boxMon())) {
                count++;
                color = 0xFFFF;
            } else {
                color = 0x2FFF;
            }
            if (texels) {
                // A square of 6 texels for each cell; the picture is in tiles of 4 by 4 texels of 16 bits.
                left = (u16)i % 6 * 7;
                u8 top = (u16)i / 6 * 7;
                for (u8 y = top; y < top + 6; y++) {
                    for (x = left; x < left + 6; x++) {
                        texels[(y & 3) * 4 + ((x & 3) + ((x >> 2) + (y >> 2) * 11) * 16)] = color;
                    }
                }
            }
        }
        screen->_2796[box] = count;
        if (texels) {
            lbl_8047DAE0._0000[box]->flush();
        }
    }
    screen->_00ae = 0xFFFF;
    memset(screen->_2748, 0, sizeof(screen->_2748));
    lbl_8047DAE0._00a8 = UNK_8047DAE0_SEARCH_SPECIES;
    lbl_8047DAE0._00aa = 0;
    lbl_8047DAE0._00ac = 0;
    screen->_00d0_15_14 = UNK_8047DAE0_ORDER_NONE;
}

// TODO The result of the screen: 0xFFFF open, 0x8000 left without a choice, 0x4000 not open, or the place of the chosen
// Pokemon.
s32 fn_800EA338() {
    if (lbl_8047DAE0._00ae == 0xFFFF) {
        return 0xFFFF;
    }
    if (lbl_8047DAE0._00ae == 0x8000) {
        return 0x8000;
    }
    if (lbl_8047DAE0._00ae == 0x4000) {
        return 0x4000;
    }
    return lbl_8047DAE0._00ae;
}

// TODO The handle of a layout.
s16 fn_800EA380(u32 layout) {
    if (layout >= 15) {
        return -1;
    }
    return lbl_8047DAE0._00b0[(u16)layout];
}

// TODO Name: runs the storage screen for one frame; _00aa is its state. The other functions of the frame move the
// layouts and set the times back to 0 when they arrive.
void fn_800EA3A8(f32) {
    Unk8047DAE0 *screen = &lbl_8047DAE0;
    Unk8015F6E0 *save = fn_8015F6E0();
    const u8 hovered[20] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19};
    const u8 chosen[20] = {20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39};
    const u8 buttons[10] = {0, 1, 2, 3, 4, 5, 9, 10, 11, 12};
    const u8 cells[15] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14};
    BoxPokemon *boxMon;
    BoxPokemon *replaced;
    if (screen->_00ae == 0x8000) {
        return;
    }
    switch (screen->_00aa) {
        // The choice of a box: 0 and 1 show it, 2 waits for the input.
        case 0:
            setShown(4, TRUE);
            setShown(14, TRUE);
            setShown(13, TRUE);
            playAnimation(4, 42);
            playAnimation(14, 2);
            playAnimation(13, 4);
            screen->_00aa = 1;
            screen->_00ce_15_10 = 0;
            screen->_00ce_9_5 = 0;
            screen->_00ce_4_3 = 0;
            break;
        case 1:
            if (getAnimationState(4) == ANIMATION_DONE) {
                setShown(0, FALSE);
                setShown(5, FALSE);
                fn_800598F8(0, 0);
                fn_800599C8(1, 29, 28, 0, 0, 0);
                fn_800599C8(10, 0, 0, 29, 11, 0);
                fn_800599C8(11, 10, 0, 12, 17, 0);
                fn_800599C8(12, 10, 11, 13, 18, 0);
                fn_800599C8(13, 10, 12, 14, 19, 0);
                fn_800599C8(14, 10, 13, 15, 20, 0);
                fn_800599C8(15, 10, 14, 16, 21, 0);
                fn_800599C8(16, 10, 15, 1, 22, 0);
                fn_800599C8(17, 11, 0, 18, 23, 0);
                fn_800599C8(18, 12, 17, 19, 24, 0);
                fn_800599C8(19, 13, 18, 20, 25, 0);
                fn_800599C8(20, 14, 19, 21, 26, 0);
                fn_800599C8(21, 15, 20, 22, 27, 0);
                fn_800599C8(22, 16, 21, 1, 28, 0);
                fn_800599C8(23, 17, 0, 24, 1, 0);
                fn_800599C8(24, 18, 23, 25, 1, 0);
                fn_800599C8(25, 19, 24, 26, 1, 0);
                fn_800599C8(26, 20, 25, 27, 1, 0);
                fn_800599C8(27, 21, 26, 28, 1, 0);
                fn_800599C8(28, 22, 27, 1, 1, 0);
                fn_800599C8(29, 0, 10, 0, 1, 0);
                screen->_00aa = 2;
            }
            break;
        case 2: {
            u32 result = fn_80059A6C(45, 10, 0, 1);
            u32 input = (u16)result;
            if (result & INPUT_PRESSED) {
                if (input == 1 || input == INPUT_BACK) {
                    playAnimation(13, 1);
                    playAnimation(4, 40);
                    screen->_00aa = 23;
                    fn_8005A4CC(2);
                } else if (input >= 10 && input <= 29) {
                    playAnimation(13, 2);
                    playAnimation(4, chosen[input - 10]);
                    screen->_00aa = 3;
                    screen->_00ce_15_10 = input - 10;
                    screen->_00ce_9_5 = UNK_8047DAE0_CELL_NONE;
                    fn_8005A4CC(1);
                }
            } else if (input == 1) {
                playAnimation(13, 0);
                playAnimation(4, 40);
            } else if (input >= 10 && input <= 29) {
                playAnimation(13, 2);
                playAnimation(4, hovered[input - 10]);
                if (input < 29) {
                    screen->_00ce_15_10 = input - 10;
                } else {
                    screen->_00ce_9_5 = UNK_8047DAE0_CELL_NONE;
                }
            }
            break;
        }
        // 23 and 24 leave the screen without a choice.
        case 23:
            if (getAnimationState(13) == ANIMATION_DONE) {
                playAnimation(4, 41);
                playAnimation(14, 1);
                playAnimation(13, 3);
                screen->_00aa = 24;
                if (screen->_00ce_2_1 == 0) {
                    fn_80056274();
                }
            }
            break;
        case 24:
            if (getAnimationState(13) == ANIMATION_DONE && fn_800562F8()) {
                setShown(4, FALSE);
                setShown(14, FALSE);
                setShown(13, FALSE);
                if (screen->_00ce_2_1 == 0) {
                    fn_80057FB4(2);
                }
                screen->_00ae = 0x8000;
            }
            break;
        // 3 and 4 close the choice of a box, and show the chosen one or the search.
        case 3:
            if (getAnimationState(4) == ANIMATION_DONE) {
                playAnimation(4, 41);
                if (screen->_00ce_15_10 == UNK_8047DAE0_CHOICE_SEARCH) {
                    playAnimation(14, 1);
                    playAnimation(13, 3);
                }
                screen->_00aa = 4;
            }
            break;
        case 4:
            if (getAnimationState(4) == ANIMATION_DONE) {
                setShown(4, FALSE);
                if (screen->_00ce_15_10 == UNK_8047DAE0_CHOICE_SEARCH) {
                    setShown(13, FALSE);
                    setShown(14, FALSE);
                    setShown(11, TRUE);
                    setShown(6, TRUE);
                    setShown(2, TRUE);
                    setShown(3, TRUE);
                    playAnimation(11, 5);
                    playAnimation(6, 8);
                    playAnimation(2, 17);
                    playAnimation(3, 17);
                    screen->_00aa = 5;
                    u32 count = 0;
                    for (u32 i = 0; i < MAX_PARTY_SIZE; i++) {
                        if (fn_80056C4C(save->_000cc[i].mon()) && !fn_80056E2C(getPartyPokemon(save, i))) {
                            screen->_00d2[0][count] = screen->_22f2[count] = i;
                            count++;
                        }
                    }
                    for (u32 i = 0; i < UNK_8047DAE0_MAX_BOX_POKEMON; i++) {
                        if (fn_80056BD4(save->_005f8[i].boxMon()) && !fn_80056E2C(save->_005f8[i].boxMon())) {
                            screen->_00d2[0][count] = screen->_22f2[count] = i + MAX_PARTY_SIZE;
                            count++;
                        }
                    }
                    screen->_2736[0] = count;
                    for (u32 i = 0; i < UNK_8047DAE0_SEARCH_COUNT; i++) {
                        screen->_2756[i] = i;
                        screen->_2748[i] = 0;
                    }
                    screen->_00d0_15_14 = UNK_8047DAE0_ORDER_NONE;
                    screen->_00ce_15_10 = 0;
                    screen->_00d0_13_11 = 0;
                    lbl_8063EF18[0] = lbl_8063EF18[1] = 0xFFFF;
                    lbl_8063EF20[0] = lbl_8063EF20[1] = 0xFFFF;
                    lbl_8063EF1C[0] = lbl_8063EF1C[1] = 0xFFFF;
                } else {
                    setShown(5, TRUE);
                    setShown(0, TRUE);
                    setShown(1, TRUE);
                    playAnimation(5, 6);
                    playAnimation(0, 2);
                    playAnimation(1, 2);
                    screen->_00aa = 15;
                    if (screen->_00ce_15_10 != 0) {
                        lbl_8063EF24 = 10;
                    } else {
                        lbl_8063EF24 = 12;
                    }
                }
            }
            break;
        // The search: 5 shows it, 6 waits for the input.
        case 5:
            if (getAnimationState(11) == ANIMATION_DONE) {
                fn_800598F8(0, 0);
                fn_800599C8(1, 3, 24, 0, 0, 0);
                fn_800599C8(2, 0, 12, 0, 3, 0);
                fn_800599C8(3, 2, 18, 0, 1, 0);
                fn_800599C8(10, 32, 25, 11, 13, 0);
                fn_800599C8(11, 33, 10, 12, 14, 0);
                fn_800599C8(12, 34, 11, 2, 15, 0);
                fn_800599C8(13, 10, 27, 14, 16, 0);
                fn_800599C8(14, 11, 13, 15, 17, 0);
                fn_800599C8(15, 12, 14, 2, 18, 0);
                fn_800599C8(16, 13, 28, 17, 19, 0);
                fn_800599C8(17, 14, 16, 18, 20, 0);
                fn_800599C8(18, 15, 17, 3, 21, 0);
                fn_800599C8(19, 16, 29, 20, 22, 0);
                fn_800599C8(20, 17, 19, 21, 23, 0);
                fn_800599C8(21, 18, 20, 3, 24, 0);
                fn_800599C8(22, 19, 31, 23, 0, 0);
                fn_800599C8(23, 20, 22, 24, 0, 0);
                fn_800599C8(24, 21, 23, 1, 0, 0);
                fn_800599C8(25, 0, 0, 10, 26, 0);
                fn_800599C8(26, 25, 0, 13, 27, 0);
                fn_800599C8(27, 26, 0, 16, 28, 0);
                fn_800599C8(28, 27, 0, 16, 29, 0);
                fn_800599C8(29, 28, 0, 16, 30, 0);
                fn_800599C8(30, 29, 0, 19, 31, 0);
                fn_800599C8(31, 30, 0, 22, 0, 0);
                fn_800599C8(32, 0, 25, 33, 10, 0);
                fn_800599C8(33, 0, 32, 34, 11, 0);
                fn_800599C8(34, 0, 33, 0, 12, 0);
                screen->_00aa = 6;
            }
            break;
        case 6: {
            u32 result = fn_80059A6C(45, 10, 0, 1);
            u32 input = (u16)result;
            if (result & INPUT_PRESSED) {
                if (input == 1 || input == INPUT_BACK) {
                    playAnimation(11, 6);
                    playAnimation(2, 15);
                    playAnimation(6, 6);
                    screen->_00aa = 9;
                    screen->_00ce_9_5 = UNK_8047DAE0_CELL_NONE;
                    screen->_00ce_0 = 0;
                    fn_8005A4CC(2);
                } else if (input == 2) {
                    if (screen->_00ce_15_10 == 0) {
                        fn_8000B170(SOUND_REFUSED, 0, 1.f);
                    } else {
                        fn_8000B170(SOUND_MOVED, 0, 1.f);
                        screen->_00ce_4_3 = 1;
                        screen->_0090 = VideoAccess::getTime();
                        screen->_00aa = 7;
                        playAnimation(2, 15);
                        playAnimation(6, 6);
                    }
                } else if (input == 3) {
                    if (screen->_00ce_15_10 + 1 == (screen->_2736[screen->_00d0_13_11] + UNK_8047DAE0_PAGE_SIZE - 1) /
                                                       UNK_8047DAE0_PAGE_SIZE ||
                        screen->_2736[screen->_00d0_13_11] == 0) {
                        fn_8000B170(SOUND_REFUSED, 0, 1.f);
                    } else {
                        fn_8000B170(SOUND_MOVED, 0, 1.f);
                        screen->_00ce_4_3 = 2;
                        screen->_0090 = VideoAccess::getTime();
                        screen->_00aa = 7;
                        playAnimation(2, 15);
                        playAnimation(6, 6);
                    }
                } else if (input >= 10 && input <= 24) {
                    u8 isMarked;
                    screen->_00ce_9_5 = input - 10;
                    if (screen->_00ce_9_5 + screen->_00ce_15_10 * UNK_8047DAE0_PAGE_SIZE <
                        screen->_2736[screen->_00d0_13_11]) {
                        u32 index = screen->_22f2[screen->_00ce_9_5 + screen->_00ce_15_10 * UNK_8047DAE0_PAGE_SIZE];
                        if (index < MAX_PARTY_SIZE) {
                            boxMon = getPartyPokemon(save, index);
                            isMarked = (screen->_00d0_6_1 >> index) & 1;
                        } else {
                            u16 boxIndex = index - MAX_PARTY_SIZE;
                            isMarked = (screen->_27a8[boxIndex >> 3] >> (boxIndex & 7)) & 1;
                            boxMon = save->_005f8[boxIndex].boxMon();
                        }
                        if (screen->_00ce_2_1 == 0) {
                            isMarked = FALSE;
                        }
                        if (fn_80056BD4(boxMon) && !isMarked && !fn_80056E2C(boxMon)) {
                            fn_8005A4CC(1);
                            playAnimation(11, 3);
                            playAnimation(2, 15);
                            playAnimation(6, 6);
                            screen->_00aa = 20;
                            playAnimation(11, 4);
                            playAnimation(2, 16);
                            playAnimation(6, 7);
                        } else {
                            fn_8000B170(SOUND_REFUSED, 0, 1.f);
                        }
                    }
                } else if (input >= 25 && input <= 31) {
                    fn_8000B170(SOUND_MOVED, 0, 1.f);
                    playAnimation(11, 4);
                    playAnimation(2, 16);
                    playAnimation(3, 16);
                    playAnimation(6, 6);
                    screen->_00a8 = screen->_2756[input - 25];
                    fn_800F8270();
                    screen->_27ec = screen->_00d0_13_11;
                    if (input - 25 < screen->_00d0_13_11 && screen->_00d0_13_11 != 0) {
                        screen->_27ec = input - 25;
                        for (u32 i = screen->_27ec + 1; i < UNK_8047DAE0_SEARCH_COUNT; i++) {
                            screen->_2748[screen->_2756[i]] = 0;
                            if (screen->_2756[i] == UNK_8047DAE0_SEARCH_SPECIES) {
                                lbl_8063EF20[0] = lbl_8063EF20[1] = 0xFFFF;
                            }
                            if (screen->_2756[i] == UNK_8047DAE0_SEARCH_NICKNAME) {
                                lbl_8063EF1C[0] = lbl_8063EF1C[1] = 0xFFFF;
                            }
                        }
                        completeSearches(screen, screen->_27ec);
                    }
                    screen->_2756[screen->_27ec] = screen->_00a8;
                    completeSearches(screen, screen->_27ec + 1);
                    screen->_00aa = 11;
                    screen->_00d0_10_9 = 2;
                    screen->_00d0_13_11 = screen->_27ec;
                } else if (input >= 32 && input <= 34) {
                    playAnimation(2, 15);
                    playAnimation(6, 6);
                    screen->_00ce_9_5 = UNK_8047DAE0_CELL_NONE;
                    if (screen->_00d0_15_14 == (u16)(input - 31)) {
                        screen->_00d0_15_14 = UNK_8047DAE0_ORDER_NONE;
                    } else {
                        screen->_00d0_15_14 = input - 31;
                    }
                    fn_800F7A70(screen->_00d0_15_14);
                    screen->_00aa = 8;
                    screen->_00ce_15_10 = 0;
                    fn_8005A4CC(1);
                }
            } else if (input == 1) {
                playAnimation(11, 2);
                playAnimation(2, 15);
                playAnimation(6, 6);
                screen->_00ce_9_5 = UNK_8047DAE0_CELL_NONE;
            } else if (input == 2) {
                playAnimation(11, 0);
                playAnimation(2, 15);
                playAnimation(6, 6);
                screen->_00ce_9_5 = UNK_8047DAE0_CELL_NONE;
            } else if (input == 3) {
                playAnimation(11, 1);
                playAnimation(2, 15);
                playAnimation(6, 6);
                screen->_00ce_9_5 = UNK_8047DAE0_CELL_NONE;
            } else if (input >= 10 && input <= 24) {
                playAnimation(11, 3);
                playAnimation(2, cells[input - 10]);
                playAnimation(6, 6);
                screen->_00ce_9_5 = input - 10;
            } else if (input >= 25 && input <= 34) {
                screen->_00ce_9_5 = UNK_8047DAE0_CELL_NONE;
                playAnimation(11, 3);
                playAnimation(2, 15);
                playAnimation(6, buttons[input - 25]);
            }
            break;
        }
        // The next or previous page of the found Pokemon moves in.
        case 7:
            if (screen->_0090 == 0) {
                screen->_00aa = 6;
            }
            break;
        // The list was sorted.
        case 8: screen->_00aa = 6; break;
        // 11 and 12 show the choices for one kind of search, 13 is fn_800F3E9C, and 14 hides them.
        case 11:
            if (getAnimationState(2) == ANIMATION_DONE) {
                screen->_0098 = VideoAccess::getTime();
                switch (screen->_00a8) {
                    case UNK_8047DAE0_SEARCH_SPECIES:
                    case UNK_8047DAE0_SEARCH_NICKNAME:  screen->_0098 = 0; break;
                    case UNK_8047DAE0_SEARCH_LEVEL:
                    case UNK_8047DAE0_SEARCH_HELD_ITEM:
                    case UNK_8047DAE0_SEARCH_GENDER:
                    case UNK_8047DAE0_SEARCH_MARKINGS:
                        setShown(7, TRUE);
                        playAnimation(7, 18);
                        break;
                    case UNK_8047DAE0_SEARCH_TYPE:
                        setShown(12, TRUE);
                        playAnimation(12, 36);
                        break;
                }
                screen->_00aa = 12;
            }
            break;
        case 12:
            if (screen->_0098 == 0) {
                screen->_00aa = 13;
                setShown(2, FALSE);
                setShown(3, FALSE);
                setShown(11, FALSE);
                fn_800F3818();
            }
            break;
        case 13: fn_800F3E9C(0); break;
        case 14:
            if (screen->_0098 == 0) {
                if (screen->_00a8 != UNK_8047DAE0_SEARCH_SPECIES && screen->_00a8 != UNK_8047DAE0_SEARCH_NICKNAME) {
                    setShown(2, TRUE);
                    setShown(3, TRUE);
                    setShown(11, TRUE);
                    playAnimation(11, 5);
                    playAnimation(2, 17);
                    playAnimation(3, 17);
                }
                screen->_00aa = 5;
                fn_800F684C();
            }
            break;
        // 9 and 10 go back from the search to the choice of a box.
        case 9:
            if (getAnimationState(11) == ANIMATION_DONE) {
                screen->_00aa = 10;
                playAnimation(11, 4);
                playAnimation(2, 16);
                playAnimation(6, 7);
            }
            break;
        case 10:
            if (getAnimationState(11) == ANIMATION_DONE) {
                screen->_00aa = 0;
                setShown(11, FALSE);
                setShown(2, FALSE);
                setShown(3, FALSE);
                setShown(6, FALSE);
            }
            break;
        // 20 opens the status screen for a found Pokemon, 22 waits for its end.
        case 20:
            if (getAnimationState(11) == ANIMATION_DONE) {
                setShown(11, FALSE);
                setShown(2, FALSE);
                setShown(3, FALSE);
                setShown(6, FALSE);
                screen->_00aa = 22;
                boxMon =
                    getFoundPokemon(save, screen, screen->_00ce_9_5 + screen->_00ce_15_10 * UNK_8047DAE0_PAGE_SIZE);
                switch (screen->_00ce_2_1) {
                    case 0: replaced = boxMon; break;
                    case 1: replaced = getReplacedPokemon(); break;
                    case 2: replaced = NULL; break;
                }
                fn_800F9404(boxMon,
                            replaced,
                            screen->_00ce_9_5 + screen->_00ce_15_10 * UNK_8047DAE0_PAGE_SIZE,
                            fn_800F346C,
                            fn_800F3648);
            }
            break;
        case 22:
            if (fn_800F95AC() != 0xFFFFFFFF) {
                if (screen->_00ce_2_1 != 0 && fn_800F95AC() != 0xFFFFFFFE) {
                    setShown(4, FALSE);
                    setShown(14, FALSE);
                    setShown(13, FALSE);
                    screen->_00ae = screen->_22f2[fn_800F95AC()];
                } else {
                    screen->_00aa = 5;
                    setShown(11, TRUE);
                    setShown(2, TRUE);
                    setShown(3, TRUE);
                    setShown(6, TRUE);
                    playAnimation(11, 5);
                    playAnimation(2, 17);
                    playAnimation(3, 17);
                    playAnimation(6, 8);
                }
            }
            break;
        // A box, or the party: 15 shows it, 16 waits for the input.
        case 15:
            if (getAnimationState(5) == ANIMATION_DONE) {
                fn_800598F8(0, 0);
                if (screen->_00ce_15_10 != 0) {
                    fn_800599C8(1, 0, 39, 0, 0, 0);
                    fn_800599C8(2, 0, 0, 3, 10, 0);
                    fn_800599C8(3, 0, 2, 0, 15, 0);
                    fn_800599C8(10, 2, 0, 11, 16, 0);
                    fn_800599C8(11, 2, 10, 12, 17, 0);
                    fn_800599C8(12, 2, 11, 13, 18, 0);
                    fn_800599C8(13, 3, 12, 14, 19, 0);
                    fn_800599C8(14, 3, 13, 15, 20, 0);
                    fn_800599C8(15, 3, 14, 1, 21, 0);
                    fn_800599C8(16, 10, 0, 17, 22, 0);
                    fn_800599C8(17, 11, 16, 18, 23, 0);
                    fn_800599C8(18, 12, 17, 19, 24, 0);
                    fn_800599C8(19, 13, 18, 20, 25, 0);
                    fn_800599C8(20, 14, 19, 21, 26, 0);
                    fn_800599C8(21, 15, 20, 1, 27, 0);
                    fn_800599C8(22, 16, 0, 23, 28, 0);
                    fn_800599C8(23, 17, 22, 24, 29, 0);
                    fn_800599C8(24, 18, 23, 25, 30, 0);
                    fn_800599C8(25, 19, 24, 26, 31, 0);
                    fn_800599C8(26, 20, 25, 27, 32, 0);
                    fn_800599C8(27, 21, 26, 1, 33, 0);
                    fn_800599C8(28, 22, 0, 29, 34, 0);
                    fn_800599C8(29, 23, 28, 30, 35, 0);
                    fn_800599C8(30, 24, 29, 31, 36, 0);
                    fn_800599C8(31, 25, 30, 32, 37, 0);
                    fn_800599C8(32, 26, 31, 33, 38, 0);
                    fn_800599C8(33, 27, 32, 1, 39, 0);
                    fn_800599C8(34, 28, 0, 35, 0, 0);
                    fn_800599C8(35, 29, 34, 36, 0, 0);
                    fn_800599C8(36, 30, 35, 37, 0, 0);
                    fn_800599C8(37, 31, 36, 38, 0, 0);
                    fn_800599C8(38, 32, 37, 39, 0, 0);
                    fn_800599C8(39, 33, 38, 1, 0, 0);
                } else {
                    fn_800599C8(1, 0, 25, 0, 0, 0);
                    fn_800599C8(2, 0, 0, 3, 12, 0);
                    fn_800599C8(3, 0, 2, 0, 13, 0);
                    fn_800599C8(12, 2, 0, 13, 18, 0);
                    fn_800599C8(13, 3, 12, 1, 19, 0);
                    fn_800599C8(18, 12, 0, 19, 24, 0);
                    fn_800599C8(19, 13, 18, 1, 25, 0);
                    fn_800599C8(24, 18, 0, 25, 0, 0);
                    fn_800599C8(25, 19, 24, 1, 0, 0);
                }
                screen->_00aa = 16;
            }
            break;
        case 16: {
            u32 result = fn_80059A6C(45, lbl_8063EF24, 0, 1);
            u32 input = (u16)result;
            if (result & INPUT_PRESSED) {
                if (input == 1 || input == INPUT_BACK) {
                    playAnimation(13, 1);
                    playAnimation(5, 4);
                    screen->_00aa = 18;
                    screen->_00ce_9_5 = UNK_8047DAE0_CELL_NONE;
                    screen->_00ce_0 = 1;
                    fn_8005A4CC(2);
                } else if (input == 2) {
                    fn_8000B170(SOUND_MOVED, 0, 1.f);
                    screen->_00ce_4_3 = 1;
                    screen->_0090 = VideoAccess::getTime();
                    playAnimation(13, 2);
                    playAnimation(5, 2);
                    screen->_00aa = 17;
                    lbl_8063EF24 = 2;
                } else if (input == 3) {
                    fn_8000B170(SOUND_MOVED, 0, 1.f);
                    screen->_00ce_4_3 = 2;
                    screen->_0090 = VideoAccess::getTime();
                    playAnimation(13, 2);
                    playAnimation(5, 3);
                    screen->_00aa = 17;
                    lbl_8063EF24 = 3;
                } else if (input >= 10 && input <= 39) {
                    u8 isMarked;
                    playAnimation(13, 2);
                    screen->_00ce_9_5 = input - 10;
                    if (screen->_00ce_15_10 == 0) {
                        u32 slot;
                        switch (screen->_00ce_9_5) {
                            case 2:  slot = 0; break;
                            case 3:  slot = 1; break;
                            case 8:  slot = 2; break;
                            case 9:  slot = 3; break;
                            case 14: slot = 4; break;
                            case 15: slot = 5; break;
                            default: slot = 0; break;
                        }
                        boxMon = getPartyPokemon(save, slot);
                        isMarked = (screen->_00d0_6_1 >> slot) & 1;
                    } else {
                        u16 index = screen->_00ce_9_5 + (screen->_00ce_15_10 - 1) * MAX_MONS_PER_BOX;
                        boxMon = save->_005f8[index].boxMon();
                        isMarked = (screen->_27a8[index >> 3] >> (index & 7)) & 1;
                    }
                    if (screen->_00ce_2_1 == 0) {
                        isMarked = FALSE;
                    }
                    if (fn_80056BD4(boxMon) && !isMarked && !fn_80056E2C(boxMon)) {
                        screen->_00aa = 18;
                        playAnimation(5, 5);
                        playAnimation(0, 1);
                        playAnimation(13, 3);
                        playAnimation(14, 1);
                        screen->_00ce_0 = 0;
                        fn_8005A4CC(1);
                    } else if (isMarked) {
                        fn_8000B170(SOUND_REFUSED, 0, 1.f);
                    }
                    lbl_8063EF24 = input;
                }
            } else if (input == 1) {
                playAnimation(13, 0);
                playAnimation(5, 4);
                screen->_00ce_9_5 = UNK_8047DAE0_CELL_NONE;
            } else if (input == 2) {
                playAnimation(13, 2);
                playAnimation(5, 0);
                screen->_00ce_9_5 = UNK_8047DAE0_CELL_NONE;
            } else if (input == 3) {
                playAnimation(13, 2);
                playAnimation(5, 1);
                screen->_00ce_9_5 = UNK_8047DAE0_CELL_NONE;
            } else if (input >= 10 && input <= 39) {
                playAnimation(13, 2);
                playAnimation(5, 4);
                screen->_00ce_9_5 = input - 10;
            }
            break;
        }
        // The next or previous box moves in.
        case 17:
            if (screen->_0090 == 0) {
                screen->_00aa = 15;
            }
            break;
        // 18 opens the status screen, or goes back to the choice of a box with 19.
        case 18:
            if (getAnimationState(13) == ANIMATION_DONE) {
                if (!screen->_00ce_0) {
                    u32 slot;
                    if (screen->_00ce_15_10 == 0) {
                        slot = getPartySlot(screen->_00ce_9_5);
                        boxMon = getPartyPokemon(save, slot);
                    } else {
                        slot = screen->_00ce_9_5;
                        boxMon = save->_005f8[(u16)(slot + (screen->_00ce_15_10 - 1) * MAX_MONS_PER_BOX)].boxMon();
                    }
                    screen->_00aa = 21;
                    setShown(5, FALSE);
                    setShown(0, FALSE);
                    setShown(1, FALSE);
                    setShown(13, FALSE);
                    switch (screen->_00ce_2_1) {
                        case 0: replaced = boxMon; break;
                        case 1: replaced = getReplacedPokemon(); break;
                        case 2: replaced = NULL; break;
                    }
                    fn_800F9404(boxMon, replaced, (u16)slot, fn_800F3294, NULL);
                } else {
                    screen->_00aa = 19;
                    playAnimation(5, 5);
                    playAnimation(0, 1);
                }
            }
            break;
        case 19:
            if (getAnimationState(5) == ANIMATION_DONE) {
                setShown(5, FALSE);
                setShown(0, FALSE);
                setShown(1, FALSE);
                setShown(4, TRUE);
                playAnimation(4, 42);
                screen->_00aa = 1;
                screen->_00ce_9_5 = 0;
                screen->_00ce_15_10 = 0;
            }
            break;
        // The end of the status screen.
        case 21:
            if (fn_800F95AC() != 0xFFFFFFFF) {
                if (screen->_00ce_2_1 != 0 && fn_800F95AC() != 0xFFFFFFFE) {
                    setShown(4, FALSE);
                    setShown(14, FALSE);
                    setShown(13, FALSE);
                    if (screen->_00ce_15_10 == 0) {
                        screen->_00ae = fn_800F95AC();
                    } else {
                        screen->_00ae = (screen->_00ce_15_10 - 1) * MAX_MONS_PER_BOX + fn_800F95AC() + MAX_PARTY_SIZE;
                    }
                } else {
                    screen->_00aa = 15;
                    setShown(5, TRUE);
                    setShown(0, TRUE);
                    setShown(1, TRUE);
                    setShown(13, TRUE);
                    playAnimation(5, 6);
                    playAnimation(0, 2);
                    playAnimation(1, 2);
                    playAnimation(13, 4);
                    playAnimation(14, 2);
                }
            }
            break;
    }
}

// TODO Does nothing: fn_8005A44C is empty.
void fn_800ED1FC() {
    fn_8005A44C();
}

// TODO Moves the layouts 0 and 1 sideways to the box before or after, for half a second.
void fn_800ED200(s16 handle) {
    Unk8047DAE0 *screen = &lbl_8047DAE0;
    u32 isShown;
    f32 progress = (f32)(VideoAccess::getTime() - screen->_0090) / 0.5f;
    f32 position = 0.f;
    fn_80253E4C(handle, 8, &isShown);
    if (!isShown) {
        return;
    }
    if (screen->_0090 == 0) {
        if (handle == fn_800EA380(1)) {
            position = -640.f;
        }
        fn_80253E10(handle, 3, position);
        if (screen->_00ce_4_3 == 0) {
            return;
        }
        if (screen->_00ce_4_3 == 1) {
            if (screen->_00ce_15_10 != 0) {
                screen->_00ce_15_10--;
            } else {
                screen->_00ce_15_10 = MAX_PC_BOXES;
            }
        } else {
            if (screen->_00ce_15_10 < MAX_PC_BOXES) {
                screen->_00ce_15_10++;
            } else {
                screen->_00ce_15_10 = 0;
            }
        }
        screen->_00ce_4_3 = 0;
        return;
    }
    if (progress >= 1.f) {
        progress = 1.f;
    }
    position = 640.f * sinf(DEG_TO_RAD * (90.f * progress));
    if (screen->_00ce_4_3 == 2) {
        position *= -1.f;
    }
    if (handle == fn_800EA380(1)) {
        if (screen->_00ce_4_3 == 1) {
            position -= 640.f;
        } else {
            position += 640.f;
        }
    }
    fn_80253E10(handle, 3, position);
    if (progress == 1.f && handle == fn_800EA380(1)) {
        screen->_0090 = 0;
    }
}

// TODO Moves the layouts 2 and 3 up or down to the page before or after of the found Pokemon, for half a second.
void fn_800ED418(s16 handle) {
    Unk8047DAE0 *screen = &lbl_8047DAE0;
    u32 isShown;
    f32 progress = (f32)(VideoAccess::getTime() - screen->_0090) / 0.5f;
    fn_80253E4C(handle, 8, &isShown);
    if (!isShown) {
        return;
    }
    f32 position = 0.f;
    if (screen->_0090 == 0) {
        if (handle == fn_800EA380(3)) {
            position = -480.f;
        }
        fn_80253E10(handle, 4, position);
        if (screen->_00ce_4_3 == 0) {
            return;
        }
        if (screen->_00ce_4_3 == 1) {
            screen->_00ce_15_10--;
        } else {
            screen->_00ce_15_10++;
        }
        screen->_00ce_4_3 = 0;
        return;
    }
    if (progress >= 1.f) {
        progress = 1.f;
    }
    position = 480.f * sinf(DEG_TO_RAD * (90.f * progress));
    if (screen->_00ce_4_3 == 1) {
        position *= -1.f;
    }
    if (handle == fn_800EA380(3)) {
        if (screen->_00ce_4_3 == 2) {
            position -= 480.f;
        } else {
            position += 480.f;
        }
    }
    fn_80253E10(handle, 4, position);
    if (progress == 1.f && handle == fn_800EA380(3)) {
        screen->_0090 = 0;
    }
}

// TODO Moves the choices of a search sideways, onto the screen or out of it.
void fn_800ED608(s16 handle) {
    Unk8047DAE0 *screen = &lbl_8047DAE0;
    u32 isShown;
    f32 progress = (f32)(VideoAccess::getTime() - screen->_0098) / 0.3f;
    fn_80253E4C(handle, 8, &isShown);
    if (!isShown) {
        return;
    }
    f32 position = 0.f;
    if (screen->_0098 == 0) {
        fn_80253E10(handle, 3, position);
        return;
    }
    if (progress >= 1.f) {
        progress = 1.f;
    }
    position = 480.f * sinf(DEG_TO_RAD * (90.f * progress));
    if (screen->_00d0_10_9 == 2) {
        position = 480.f - position;
    }
    fn_80253E10(handle, 3, position);
    if (progress == 1.f) {
        screen->_0098 = 0;
    }
}

// TODO Moves the layouts of the held items: sideways with the choices, up or down to the page before or after.
void fn_800ED730(s16 handle) {
    Unk8047DAE0 *screen = &lbl_8047DAE0;
    u32 isShown;
    fn_80253E4C(handle, 8, &isShown);
    if (!isShown) {
        return;
    }
    f32 position = 0.f;
    if (screen->_0098 == 0) {
        f32 progress = (f32)(VideoAccess::getTime() - screen->_00a0) / 0.5f;
        if (screen->_00a0 == 0) {
            if (handle == fn_800EA380(10)) {
                position = -480.f;
            }
            fn_80253E10(handle, 4, position);
            fn_80253E10(handle, 3, 0.f);
            if (screen->_00d0_8_7 == 0) {
                return;
            }
            if (screen->_00d0_8_7 == 1) {
                screen->_2794--;
            } else {
                screen->_2794++;
            }
            screen->_00d0_8_7 = 0;
            return;
        }
        if (progress >= 1.f) {
            progress = 1.f;
        }
        position = 480.f * sinf(DEG_TO_RAD * (90.f * progress));
        if (screen->_00d0_8_7 == 1) {
            position *= -1.f;
        }
        if (handle == fn_800EA380(10)) {
            if (screen->_00d0_8_7 == 2) {
                position -= 480.f;
            } else {
                position += 480.f;
            }
        }
        fn_80253E10(handle, 4, position);
        if (progress == 1.f && handle == fn_800EA380(10)) {
            screen->_00a0 = 0;
        }
    } else {
        f32 progress = (f32)(VideoAccess::getTime() - screen->_0098) / 0.5f;
        if (screen->_0098 == 0) {
            fn_80253E10(handle, 3, position);
            return;
        }
        if (progress >= 1.f) {
            progress = 1.f;
        }
        position = 480.f * sinf(DEG_TO_RAD * (90.f * progress));
        if (screen->_00d0_10_9 == 2) {
            position = 480.f - position;
        }
        fn_80253E10(handle, 3, position);
        if (progress == 1.f) {
            screen->_0098 = 0;
        }
    }
}

// TODO Sets the message of the layout 14, which depends on the mode _00ce_2_1.
void fn_800ED9E8(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 1:
            if (lbl_8047DAE0._00ce_2_1 != 0) {
                fn_80253EB4(handle, element, 2, 0x2DBF);
            } else {
                fn_80253EB4(handle, element, 2, 0x512E);
            }
            break;
    }
}

// TODO Sets the two fixed messages of the choice of a box.
void fn_800EDA78(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 4:  fn_80253EB4(handle, element, 2, 0x2DC0); break;
        case 80: fn_80253EB4(handle, element, 2, 0x2DC1); break;
    }
}

// TODO Colors a part of the background of a box, or of the party.
void fn_800EDB00(s16 handle, Unk8025402C *element) {
    Unk8047DAE0 *screen = &lbl_8047DAE0;
    u8 colors[MAX_PC_BOXES + 1][3] = {
        {0xFF, 0xFF, 0xFF},
        {0x7E, 0xD7, 0x68},
        {0xAF, 0xAF, 0xAF},
        {0xE8, 0xD2, 0x86},
        {0xA9, 0x9C, 0x54},
        {0xA6, 0x76, 0xD5},
        {0xC1, 0x70, 0x61},
        {0x9E, 0xBF, 0xCC},
        {0xA2, 0x8E, 0x83},
        {0xC8, 0xA5, 0x8C},
        {0x48, 0x61, 0xA9},
        {0x68, 0xC1, 0xD5},
        {0x8E, 0xAD, 0xC1},
        {0xD7, 0xA4, 0x68},
        {0xA2, 0xAF, 0x94},
        {0xCD, 0x88, 0xD2},
        {0xB1, 0xD2, 0x7A},
        {0x72, 0xB2, 0x63},
        {0x8B, 0x8B, 0x8B},
    };
    u8 box = screen->_00ce_15_10;
    if (handle == fn_800EA380(1)) {
        if (screen->_00ce_4_3 == 1) {
            if (box != 0) {
                box--;
            } else {
                box = MAX_PC_BOXES;
            }
        } else {
            if (box < MAX_PC_BOXES) {
                box++;
            } else {
                box = 0;
            }
        }
    }
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 1:
            if (box == 0) {
                fn_80253EB4(handle, element, 1, 0);
            } else {
                element->_2 = colors[box][0];
                element->_3 = colors[box][1];
                element->_4 = colors[box][2];
            }
            break;
        case 0:
            if (box != 0) {
                fn_80253EB4(handle, element, 1, 0);
            } else {
                element->_2 = colors[box][0];
                element->_3 = colors[box][1];
                element->_4 = colors[box][2];
            }
            break;
    }
}

// TODO Shows the values of the selected Pokemon.
void fn_800EDF30(s16 handle, Unk8025402C *element) {
    Unk8047DAE0 *screen = &lbl_8047DAE0;
    Unk8015F6E0 *save = fn_8015F6E0();
    BoxPokemon *boxMon = NULL;
    BOOL exists = FALSE;
    BOOL isEgg = FALSE;
    BOOL isBadEgg = FALSE;
    u32 id;
    fn_80253E8C(handle, element, 3, &id);
    if (handle == fn_800EA380(11)) {
        if (screen->_00ce_9_5 != UNK_8047DAE0_CELL_NONE &&
            screen->_00ce_9_5 + screen->_00ce_15_10 * UNK_8047DAE0_PAGE_SIZE < screen->_2736[screen->_00d0_13_11]) {
            u32 index = screen->_22f2[screen->_00ce_9_5 + screen->_00ce_15_10 * UNK_8047DAE0_PAGE_SIZE];
            if (index < MAX_PARTY_SIZE) {
                boxMon = getPartyPokemon(save, index);
            } else if (index < UNK_8047DAE0_MAX_POKEMON) {
                boxMon = save->_005f8[index - MAX_PARTY_SIZE].boxMon();
            }
            if (boxMon) {
                exists = fn_80056BD4(boxMon);
                isEgg = fn_80056E2C(boxMon);
                isBadEgg = fn_80056EDC(boxMon);
            }
        }
        // The same elements have other numbers in this layout: these are turned into the numbers of the layout 5.
        switch (id) {
            case 10: id = 11; break;
            case 11: id = 12; break;
            case 15: id = 16; break;
            case 17: id = 18; break;
            case 12: id = 13; break;
            case 13: id = 14; break;
            case 14: id = 15; break;
            case 18: id = 19; break;
            case 16: id = 17; break;
            case 6:  id = 7; break;
            case 7:  id = 8; break;
            case 29: id = 30; break;
            case 27: id = 28; break;
            case 25: id = 26; break;
            case 23: id = 24; break;
            case 21: id = 22; break;
            case 19: id = 20; break;
            case 1:  id = 3; break;
            case 2:  id = 4; break;
            default: return;
        }
    } else if (screen->_00ce_9_5 != UNK_8047DAE0_CELL_NONE) {
        if (screen->_00ce_15_10 != 0) {
            u32 index = screen->_00ce_9_5 + (screen->_00ce_15_10 - 1) * MAX_MONS_PER_BOX;
            if (index < UNK_8047DAE0_MAX_BOX_POKEMON) {
                boxMon = save->_005f8[index].boxMon();
            }
        } else {
            boxMon = getPartyPokemon(save, getPartySlot(screen->_00ce_9_5));
        }
        if (boxMon) {
            exists = fn_80056BD4(boxMon);
            isEgg = fn_80056E2C(boxMon);
            isBadEgg = fn_80056EDC(boxMon);
        }
    }
    GStexture *typeTexture;
    switch (id) {
        case 11:
            if (isEgg || !exists || BoxPokemon_GetValue(boxMon, MON_DATA_CHECKSUM_FAILED, NULL)) {
                typeTexture = NULL;
            } else {
                typeTexture = fn_8005A9F8(lbl_8041BFE0[fn_80056F68(boxMon, 0)]);
            }
            fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(typeTexture));
            break;
        case 12:
            if (!exists) {
                fn_80253EB4(handle, element, 1, 0);
            } else if (fn_80056F68(boxMon, 0) != fn_80056F68(boxMon, 1)) {
                if (isEgg || BoxPokemon_GetValue(boxMon, MON_DATA_CHECKSUM_FAILED, NULL)) {
                    typeTexture = NULL;
                } else {
                    typeTexture = fn_8005A9F8(lbl_8041BFE0[fn_80056F68(boxMon, 1)]);
                }
                fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(typeTexture));
            }
            break;
        case 16:
            if (exists) {
                fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005AE1C(boxMon)));
            }
            break;
        case 13:
            if (exists) {
                fn_8015C308(21, fn_80056CC4(boxMon));
                fn_80253EB4(handle, element, 2, 0x2DC3);
            } else {
                fn_80253EB4(handle, element, 2, 0x2DF8);
            }
            break;
        case 14:
            if (exists && (!isEgg || (isEgg && !isBadEgg))) {
                fn_8015C308(33, fn_8005697C(boxMon));
                fn_80253EB4(handle, element, 2, 0x2DC4);
            } else {
                fn_80253EB4(handle, element, 2, 0x2DF8);
            }
            break;
        case 15:
            if (exists && !isEgg) {
                switch (fn_80056A5C(boxMon)) {
                    case GENDER_MALE:   fn_80253EB4(handle, element, 2, 0xE8D); break;
                    case GENDER_FEMALE: fn_80253EB4(handle, element, 2, 0xE90); break;
                }
            }
            break;
        case 17:
            if (exists && !isEgg) {
                fn_8015C308(8, reinterpret_cast<void *>(BoxPokemon_GetValue(boxMon, MON_DATA_LEVEL, NULL)));
                fn_80253EB4(handle, element, 2, 0x2DC6);
            } else {
                fn_80253EB4(handle, element, 2, 0x2DFB);
            }
            break;
        case 7: fn_80253EB4(handle, element, 2, 0xE99); break;
        case 8:
            if (exists && !isEgg) {
                fn_80253EB4(handle, element, 2, 0x2DC7);
            } else {
                fn_80253EB4(handle, element, 2, 0x2DFA);
            }
            break;
        case 30:
            if (!exists) {
                fn_80253EB4(handle, element, 1, 0);
            } else if (!(BoxPokemon_GetValue(boxMon, MON_DATA_MARKINGS, NULL) & (1 << 0))) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 28:
            if (!exists) {
                fn_80253EB4(handle, element, 1, 0);
            } else if (!(BoxPokemon_GetValue(boxMon, MON_DATA_MARKINGS, NULL) & (1 << 1))) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 26:
            if (!exists) {
                fn_80253EB4(handle, element, 1, 0);
            } else if (!(BoxPokemon_GetValue(boxMon, MON_DATA_MARKINGS, NULL) & (1 << 2))) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 24:
            if (!exists) {
                fn_80253EB4(handle, element, 1, 0);
            } else if (!(BoxPokemon_GetValue(boxMon, MON_DATA_MARKINGS, NULL) & (1 << 3))) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 22:
            if (!exists) {
                fn_80253EB4(handle, element, 1, 0);
            } else if (!(BoxPokemon_GetValue(boxMon, MON_DATA_MARKINGS, NULL) & (1 << 4))) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 20:
            if (!exists) {
                fn_80253EB4(handle, element, 1, 0);
            } else if (!(BoxPokemon_GetValue(boxMon, MON_DATA_MARKINGS, NULL) & (1 << 5))) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
    }
}

// TODO Sets the fixed messages of the search, and hides the marks of the searches and of the sort orders that are not
// in use.
void fn_800EE730(s16 handle, Unk8025402C *element) {
    Unk8047DAE0 *screen = &lbl_8047DAE0;
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 17: fn_80253EB4(handle, element, 2, 0x2DC9); break;
        case 38: fn_80253EB4(handle, element, 2, 0x2DD3); break;
        case 39: fn_80253EB4(handle, element, 2, 0x2DD4); break;
        case 40: fn_80253EB4(handle, element, 2, 0x2DD5); break;
        case 1:
        case 41:
            if (screen->_00d0_13_11 == 0) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 2:
        case 11:
            if (screen->_00d0_13_11 <= 1) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 3:
        case 12:
            if (screen->_00d0_13_11 <= 2) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 4:
        case 13:
            if (screen->_00d0_13_11 <= 3) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 5:
        case 14:
            if (screen->_00d0_13_11 <= 4) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 6:
        case 15:
            if (screen->_00d0_13_11 <= 5) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 7:
        case 16:
            if (screen->_00d0_13_11 != UNK_8047DAE0_SEARCH_COUNT) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 8:
            if (screen->_00d0_15_14 != UNK_8047DAE0_ORDER_LEVEL_FALLING) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 9:
            if (screen->_00d0_15_14 != UNK_8047DAE0_ORDER_LEVEL_RISING) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 10:
            if (screen->_00d0_15_14 != UNK_8047DAE0_ORDER_TYPE) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
    }
}

// TODO Shows the list of types, and the chosen one.
void fn_800EE98C(s16 handle, Unk8025402C *element) {
    u8 index = 0;
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 34: index++;
        case 32: index++;
        case 30: index++;
        case 28: index++;
        case 26: index++;
        case 24: index++;
        case 22: index++;
        case 20: index++;
        case 18: index++;
        case 16: index++;
        case 14: index++;
        case 12: index++;
        case 10: index++;
        case 8:  index++;
        case 6:  index++;
        case 4:  index++;
        case 2:
            fn_80253EB4(handle, element, 1, reinterpret_cast<u32>(fn_8005A9F8(lbl_8041BFE0[lbl_80417570[index]])));
            break;
        case 56: index++;
        case 55: index++;
        case 54: index++;
        case 53: index++;
        case 52: index++;
        case 51: index++;
        case 50: index++;
        case 49: index++;
        case 48: index++;
        case 47: index++;
        case 46: index++;
        case 45: index++;
        case 44: index++;
        case 43: index++;
        case 42: index++;
        case 41: index++;
        case 40: index++;
        case 39:
            if (index + 10 != lbl_8047DAE0._2748[lbl_8047DAE0._00a8]) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
    }
}

// TODO Shows the choices of a search.
void fn_800EEAF8(s16 handle, Unk8025402C *element) {
    Unk8047DAE0 *screen = &lbl_8047DAE0;
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    u8 index = 10;
    u32 message;
    switch (id) {
        case 31: index++;
        case 30: index++;
        case 29: index++;
        case 26: index++;
        case 27: index++;
        case 28: index++;
        case 25: index++;
        case 24: index++;
        case 23:
            if (index != (screen->_2748[screen->_00a8] & 0xFF)) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
        case 21:
            if (screen->_00a8 != UNK_8047DAE0_SEARCH_HELD_ITEM) {
                fn_80253EB4(handle, element, 1, 0);
            }
            break;
    }
    if (screen->_00a8 == UNK_8047DAE0_SEARCH_LEVEL) {
        switch (id) {
            case 2:  message = 0x2DDF; break;
            case 4:  message = 0x2DE0; break;
            case 6:  message = 0x2DE1; break;
            case 8:  message = 0x2DE2; break;
            case 10: message = 0x2DE3; break;
            case 12: message = 0x2DE4; break;
            case 14: message = 0x2DE5; break;
            case 16: message = 0x2DE6; break;
            case 18: message = 0x2DF8; break;
            default: return;
        }
        fn_80253EB4(handle, element, 2, message);
        return;
    }
    if (screen->_00a8 == UNK_8047DAE0_SEARCH_HELD_ITEM) {
        switch (id) {
            case 22:
                switch (fn_80253DE0(handle)) {
                    case 0:
                        if (screen->_2793 & (1 << 0)) {
                            return;
                        }
                        fn_8015C308(14, fn_802502F4(0x521E));
                        break;
                    case 1:
                        if (screen->_2793 & (1 << 1)) {
                            return;
                        }
                        fn_8015C308(14, fn_802502F4(0x521F));
                        break;
                    case 2:
                        if (screen->_2793 & (1 << 2)) {
                            return;
                        }
                        fn_8015C308(14, fn_802502F4(0x5220));
                        break;
                    case 3:
                        if (screen->_2793 & (1 << 3)) {
                            return;
                        }
                        fn_8015C308(14, fn_802502F4(0x5221));
                        break;
                    case 4:
                        if (screen->_2793 & (1 << 4)) {
                            return;
                        }
                        fn_8015C308(14, fn_802502F4(0x5222));
                        break;
                    case 5:
                        if (screen->_2793 & (1 << 5)) {
                            return;
                        }
                        fn_8015C308(14, fn_802502F4(0x5223));
                        break;
                    case 6:
                        if (!(screen->_2793 & (1 << 6))) {
                            fn_80253EB4(handle, element, 2, 0x5317);
                        }
                        return;
                    default: return;
                }
                message = 0x2DEF;
                break;
            case 2:  message = 0x2DE9; break;
            case 4:  message = 0x2DEA; break;
            case 6:  message = 0x2DEB; break;
            case 8:  message = 0x2DEC; break;
            case 10: message = 0x2DED; break;
            case 12: message = 0x2DEE; break;
            case 14: message = 0x2DE8; break;
            case 16: message = 0x2DF8; break;
            case 17: fn_80253EB4(handle, element, 1, 0);
            default: return;
        }
        fn_80253EB4(handle, element, 2, message);
        return;
    }
    if (screen->_00a8 == UNK_8047DAE0_SEARCH_GENDER) {
        switch (id) {
            case 2:
                index = 0;
                message = 0x2DD6;
                break;
            case 4:
                index = 1;
                message = 0x2DD7;
                break;
            case 6:
                index = 2;
                message = 0x2DD8;
                break;
            case 8:  fn_80253EB4(handle, element, 2, 0x2DF8); return;
            case 9:
            case 11:
            case 13:
            case 15:
            case 17: fn_80253EB4(handle, element, 1, 0);
            default: return;
        }
    } else if (screen->_00a8 == UNK_8047DAE0_SEARCH_MARKINGS) {
        switch (id) {
            case 2:
                index = 0;
                message = 0x2DD9;
                break;
            case 4:
                index = 1;
                message = 0x2DDA;
                break;
            case 6:
                index = 2;
                message = 0x2DDB;
                break;
            case 8:
                index = 3;
                message = 0x2DDC;
                break;
            case 10:
                index = 4;
                message = 0x2DDD;
                break;
            case 12:
                index = 5;
                message = 0x2DDE;
                break;
            case 14: fn_80253EB4(handle, element, 2, 0x2DF8); return;
            case 15:
            case 17: fn_80253EB4(handle, element, 1, 0);
            default: return;
        }
    }
    Unk80250F18_88 *value;
    fn_80253E8C(handle, element, 5, &value);
    Unk80250F18_88 &text = *value;
    text._0 = lbl_804802D0[index];
    fn_802503D8(message, lbl_804802D0[index]);
    text._4.b = 0xFF;
    text._4.g = 0xFF;
    text._4.r = 0xFF;
    text._4.a = element->_5;
    text._9 = 0x84;
    fn_80253EB4(handle, element, 2, -2);
}

// TODO Sets the fixed message of the list of held items.
void fn_800EEFE0(s16 handle, Unk8025402C *element) {
    s32 id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 4: fn_80253EB4(handle, element, 2, 0x2DD0); break;
    }
}

// TODO Shows a page of the list of held items.
void fn_800EF044(s16 handle, Unk8025402C *element) {
    s32 row;
    s32 id;
    u32 index;
    Unk8047DAE0 *screen = &lbl_8047DAE0;
    fn_80253E8C(handle, element, 3, &id);
    index = screen->_2794 * 5;
    switch (id) {
        case 1:
        case 2:  row = 0; break;
        case 3:
        case 4:  row = 1; break;
        case 5:
        case 6:  row = 2; break;
        case 7:
        case 8:  row = 3; break;
        case 9:
        case 10: row = 4; break;
        default: return;
    }
    index += row;
    if (handle == fn_800EA380(10)) {
        index = screen->_00d0_8_7 == 1 ? index - 5 : index + 5;
        row += 5;
    }
    switch (id) {
        case 1:
        case 3:
        case 5:
        case 7:
        case 9:
            if (screen->_2795 <= index) {
                element->_4 = 0x80;
                element->_3 = 0x80;
                element->_2 = 0x80;
            }
            break;
        default:
            if (screen->_2795 > index) {
                Unk80250F18_88 *text = getText(handle, element);
                text->_4.a = element->_5;
                text->_9 = 0x84;
                text->_0 = lbl_804802D0[row];
                fn_802503D8(lbl_8063CE34.itemData.fn_803900EC(lbl_8047D978[index]._0_15_1), text->_0);
                text->_4.b = 0xFF;
                text->_4.g = 0xFF;
                text->_4.r = 0xFF;
                if (lbl_8047D978[index]._0_0) {
                    text->_4.b = 0;
                }
                fn_80253EB4(handle, element, 2, -2);
            }
            break;
    }
}

// TODO Gives the button to go back its place, and draws its picture.
void fn_800EF22C(s16 handle, Unk802540F8 *element) {
    s32 id;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 0: {
            Unk80058FD4 quad;
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(1, &quad);
            break;
        }
        case 1: {
            Unk8005AF78 texCoords;
            texCoords._0[0][0] = texCoords._0[0][1] = texCoords._0[3][0] = texCoords._0[1][1] = 0.f;
            texCoords._0[1][0] = texCoords._0[2][1] = texCoords._0[2][0] = texCoords._0[3][1] = 1.f;
            fn_80253F04(handle, element, 2, fn_8005A9F8(27));
            fn_80253F04(handle, element, 1, &texCoords);
            break;
        }
    }
}

// Draws the number of Pokemon of a box in the middle of a quad.
static inline void drawCount(const Unk80058FD4 *quad, s8 count, u32 color) {
    // fn_8015C308 takes the numbers inserted in a message as pointers.
    fn_8015C308(8, reinterpret_cast<const void *>(count));
    u32 margin = (quad->_00[1] - quad->_00[0] - (u16)fn_80250398(0x3ED, 0, 0)) * 0.5f;
    fn_802501AC(fn_802502F4(0x3ED),
                1,
                quad->_00[0] + margin,
                quad->_10[0],
                quad->_00[1] - quad->_00[0],
                quad->_10[2] - quad->_10[0],
                color);
}

// TODO Draws the grid of the boxes: the number of Pokemon and the small picture of each one, and the name of the
// selected one. It also gives the buttons their places.
void fn_800EF304(s16 handle, Unk802540F8 *element) {
    Unk8047DAE0 *screen = &lbl_8047DAE0;
    Unk80058FD4 quad;
    Unk8005AF78 texCoords;
    s32 id;
    texCoords._0[0][1] = texCoords._0[1][1] = texCoords._0[0][0] = texCoords._0[3][0] = 0.f;
    texCoords._0[1][0] = texCoords._0[2][0] = 41.f / 44.f;
    texCoords._0[2][1] = texCoords._0[3][1] = 34.f / 36.f;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 6: {
            fn_80253EDC(handle, element, 6, &quad);
            u16 cell = fn_80253DE0(fn_800EA380(4));
            if (cell == 19 || cell == 39 || screen->_00ce_15_10 == UNK_8047DAE0_CHOICE_SEARCH) {
                fn_80250134(0x3110,
                            quad._00[0],
                            quad._10[0],
                            quad._00[1] - quad._00[0],
                            quad._10[2] - quad._10[0],
                            0xFFFFFF00 | element->_0c._5);
                break;
            }
            u16 choice = fn_80253DE0(fn_800EA380(13));
            if ((choice == 1 || choice == 0 || choice == 3) && fn_80253DE0(fn_800EA380(4)) != 42) {
                fn_80250134(0x3111,
                            quad._00[0],
                            quad._10[0],
                            quad._00[1] - quad._00[0],
                            quad._10[2] - quad._10[0],
                            0xFFFFFF00 | element->_0c._5);
                break;
            }
            fn_8015C308(14, fn_800F3228());
            if (screen->_00ce_15_10 == 0) {
                fn_80250134(0x2D9C,
                            quad._00[0],
                            quad._10[0],
                            quad._00[1] - quad._00[0],
                            quad._10[2] - quad._10[0],
                            0xFFFFFF00 | element->_0c._5);
            } else {
                fn_80250134(0x2DC2,
                            quad._00[0],
                            quad._10[0],
                            quad._00[1] - quad._00[0],
                            quad._10[2] - quad._10[0],
                            0xFFFFFF00 | element->_0c._5);
            }
            break;
        }
        case 9:
            fn_80253EDC(handle, element, 6, &quad);
            drawCount(&quad, screen->_2796[0], 0xFFFFFF00 | element->_0c._5);
            break;
        case 13:
            fn_80253EDC(handle, element, 6, &quad);
            drawCount(&quad, screen->_2796[1], 0xFFFFFF00 | element->_0c._5);
            break;
        case 17:
            fn_80253EDC(handle, element, 6, &quad);
            drawCount(&quad, screen->_2796[2], 0xFFFFFF00 | element->_0c._5);
            break;
        case 21:
            fn_80253EDC(handle, element, 6, &quad);
            drawCount(&quad, screen->_2796[3], 0xFFFFFF00 | element->_0c._5);
            break;
        case 25:
            fn_80253EDC(handle, element, 6, &quad);
            drawCount(&quad, screen->_2796[4], 0xFFFFFF00 | element->_0c._5);
            break;
        case 29:
            fn_80253EDC(handle, element, 6, &quad);
            drawCount(&quad, screen->_2796[5], 0xFFFFFF00 | element->_0c._5);
            break;
        case 33:
            fn_80253EDC(handle, element, 6, &quad);
            drawCount(&quad, screen->_2796[6], 0xFFFFFF00 | element->_0c._5);
            break;
        case 37:
            fn_80253EDC(handle, element, 6, &quad);
            drawCount(&quad, screen->_2796[7], 0xFFFFFF00 | element->_0c._5);
            break;
        case 41:
            fn_80253EDC(handle, element, 6, &quad);
            drawCount(&quad, screen->_2796[8], 0xFFFFFF00 | element->_0c._5);
            break;
        case 45:
            fn_80253EDC(handle, element, 6, &quad);
            drawCount(&quad, screen->_2796[9], 0xFFFFFF00 | element->_0c._5);
            break;
        case 49:
            fn_80253EDC(handle, element, 6, &quad);
            drawCount(&quad, screen->_2796[10], 0xFFFFFF00 | element->_0c._5);
            break;
        case 53:
            fn_80253EDC(handle, element, 6, &quad);
            drawCount(&quad, screen->_2796[11], 0xFFFFFF00 | element->_0c._5);
            break;
        case 57:
            fn_80253EDC(handle, element, 6, &quad);
            drawCount(&quad, screen->_2796[12], 0xFFFFFF00 | element->_0c._5);
            break;
        case 61:
            fn_80253EDC(handle, element, 6, &quad);
            drawCount(&quad, screen->_2796[13], 0xFFFFFF00 | element->_0c._5);
            break;
        case 65:
            fn_80253EDC(handle, element, 6, &quad);
            drawCount(&quad, screen->_2796[14], 0xFFFFFF00 | element->_0c._5);
            break;
        case 69:
            fn_80253EDC(handle, element, 6, &quad);
            drawCount(&quad, screen->_2796[15], 0xFFFFFF00 | element->_0c._5);
            break;
        case 73:
            fn_80253EDC(handle, element, 6, &quad);
            drawCount(&quad, screen->_2796[16], 0xFFFFFF00 | element->_0c._5);
            break;
        case 77:
            fn_80253EDC(handle, element, 6, &quad);
            drawCount(&quad, screen->_2796[17], 0xFFFFFF00 | element->_0c._5);
            break;
        case 3:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(10, &quad);
            break;
        case 7:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(11, &quad);
            break;
        case 11:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(12, &quad);
            break;
        case 15:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(13, &quad);
            break;
        case 19:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(14, &quad);
            break;
        case 23:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(15, &quad);
            break;
        case 27:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(16, &quad);
            break;
        case 31:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(17, &quad);
            break;
        case 35:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(18, &quad);
            break;
        case 39:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(19, &quad);
            break;
        case 43:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(20, &quad);
            break;
        case 47:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(21, &quad);
            break;
        case 51:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(22, &quad);
            break;
        case 55:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(23, &quad);
            break;
        case 59:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(24, &quad);
            break;
        case 63:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(25, &quad);
            break;
        case 67:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(26, &quad);
            break;
        case 71:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(27, &quad);
            break;
        case 75:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(28, &quad);
            break;
        case 79:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(29, &quad);
            break;
        case 10:
            fn_80253F04(handle, element, 2, lbl_8047DAE0._0000[0]);
            fn_80253F04(handle, element, 1, &texCoords);
            break;
        case 14:
            fn_80253F04(handle, element, 2, lbl_8047DAE0._0000[1]);
            fn_80253F04(handle, element, 1, &texCoords);
            break;
        case 18:
            fn_80253F04(handle, element, 2, lbl_8047DAE0._0000[2]);
            fn_80253F04(handle, element, 1, &texCoords);
            break;
        case 22:
            fn_80253F04(handle, element, 2, lbl_8047DAE0._0000[3]);
            fn_80253F04(handle, element, 1, &texCoords);
            break;
        case 26:
            fn_80253F04(handle, element, 2, lbl_8047DAE0._0000[4]);
            fn_80253F04(handle, element, 1, &texCoords);
            break;
        case 30:
            fn_80253F04(handle, element, 2, lbl_8047DAE0._0000[5]);
            fn_80253F04(handle, element, 1, &texCoords);
            break;
        case 34:
            fn_80253F04(handle, element, 2, lbl_8047DAE0._0000[6]);
            fn_80253F04(handle, element, 1, &texCoords);
            break;
        case 38:
            fn_80253F04(handle, element, 2, lbl_8047DAE0._0000[7]);
            fn_80253F04(handle, element, 1, &texCoords);
            break;
        case 42:
            fn_80253F04(handle, element, 2, lbl_8047DAE0._0000[8]);
            fn_80253F04(handle, element, 1, &texCoords);
            break;
        case 46:
            fn_80253F04(handle, element, 2, lbl_8047DAE0._0000[9]);
            fn_80253F04(handle, element, 1, &texCoords);
            break;
        case 50:
            fn_80253F04(handle, element, 2, lbl_8047DAE0._0000[10]);
            fn_80253F04(handle, element, 1, &texCoords);
            break;
        case 54:
            fn_80253F04(handle, element, 2, lbl_8047DAE0._0000[11]);
            fn_80253F04(handle, element, 1, &texCoords);
            break;
        case 58:
            fn_80253F04(handle, element, 2, lbl_8047DAE0._0000[12]);
            fn_80253F04(handle, element, 1, &texCoords);
            break;
        case 62:
            fn_80253F04(handle, element, 2, lbl_8047DAE0._0000[13]);
            fn_80253F04(handle, element, 1, &texCoords);
            break;
        case 66:
            fn_80253F04(handle, element, 2, lbl_8047DAE0._0000[14]);
            fn_80253F04(handle, element, 1, &texCoords);
            break;
        case 70:
            fn_80253F04(handle, element, 2, lbl_8047DAE0._0000[15]);
            fn_80253F04(handle, element, 1, &texCoords);
            break;
        case 74:
            fn_80253F04(handle, element, 2, lbl_8047DAE0._0000[16]);
            fn_80253F04(handle, element, 1, &texCoords);
            break;
        case 78:
            fn_80253F04(handle, element, 2, lbl_8047DAE0._0000[17]);
            fn_80253F04(handle, element, 1, &texCoords);
            break;
    }
}

// TODO Draws the Pokemon of a box or of the party, and the cursor. It also gives the buttons their places.
void fn_800F0CCC(s16 handle, Unk802540F8 *element) {
    /* 0x8063EF25 */ static u8 lbl_8063EF25; // alpha of the elements of the last drawn box
    Unk80058FD4 quad;
    Unk8005AF78 texCoords;
    s32 id;
    u8 slot;
    Unk8015F6E0 *save;
    u8 box;
    BoxPokemon *boxMon;
    BOOL isSelected;
    Unk8047DAE0 *screen = &lbl_8047DAE0;
    u32 time = OSTicksToMilliseconds(OSGetTick()) % 1000;
    save = fn_8015F6E0();
    fn_80253EDC(handle, element, 3, &id);
    slot = 0;
    isSelected = FALSE;
    box = screen->_00ce_15_10;
    if (handle == fn_800EA380(1)) {
        if (screen->_00ce_4_3 == 1) {
            if (box != 0) {
                box--;
            } else {
                box = MAX_PC_BOXES;
            }
        } else if (screen->_00ce_4_3 == 2) {
            if (box < MAX_PC_BOXES) {
                box++;
            } else {
                box = 0;
            }
        }
    }
    if (box == 0) {
        switch (id) {
            case 16: lbl_8063EF25 = element->_0c._5; slot++;
            case 17: slot++;
            case 22: slot++;
            case 23: slot++;
            case 28: slot++;
            case 29: {
                boxMon = getPartyPokemon(save, slot);
                if (fn_80056BD4(boxMon)) {
                    fn_80253F04(handle, element, 2, fn_8005CCD4(boxMon, 0, &texCoords));
                    fn_80253F04(handle, element, 1, &texCoords);
                    if (screen->_00ce_2_1 != 0 && ((screen->_00d0_6_1 >> slot) & 1)) {
                        element->_0c._2 = element->_0c._3 = element->_0c._4 = 0x80;
                    }
                }
                break;
            }
        }
    } else {
        switch (id) {
            case 2:  lbl_8063EF25 = element->_0c._5; slot++;
            case 3:  slot++;
            case 4:  slot++;
            case 5:  slot++;
            case 6:  slot++;
            case 7:  slot++;
            case 8:  slot++;
            case 9:  slot++;
            case 10: slot++;
            case 11: slot++;
            case 12: slot++;
            case 13: slot++;
            case 14: slot++;
            case 15: slot++;
            case 16: slot++;
            case 17: slot++;
            case 18: slot++;
            case 19: slot++;
            case 20: slot++;
            case 21: slot++;
            case 22: slot++;
            case 23: slot++;
            case 24: slot++;
            case 25: slot++;
            case 26: slot++;
            case 27: slot++;
            case 28: slot++;
            case 29: slot++;
            case 30: slot++;
            case 31: {
                u32 index = slot + (u8)(box - 1) * MAX_MONS_PER_BOX;
                boxMon = save->_005f8[index].boxMon();
                if (fn_80056BD4(boxMon)) {
                    fn_80253F04(handle, element, 2, fn_8005CCD4(boxMon, 0, &texCoords));
                    fn_80253F04(handle, element, 1, &texCoords);
                    if (screen->_00ce_2_1 != 0 && ((screen->_27a8[index >> 3] >> (index & 7)) & 1)) {
                        element->_0c._2 = element->_0c._3 = element->_0c._4 = 0x80;
                    }
                }
                break;
            }
        }
    }
    if (handle != fn_800EA380(1)) {
        switch (id) {
            case 2:
                if (screen->_00ce_15_10 != 0) {
                    fn_80253EDC(handle, element, 6, &quad);
                    fn_80059A3C(39, &quad);
                }
                break;
            case 3:
                if (screen->_00ce_15_10 != 0) {
                    fn_80253EDC(handle, element, 6, &quad);
                    fn_80059A3C(38, &quad);
                }
                break;
            case 4:
                if (screen->_00ce_15_10 != 0) {
                    fn_80253EDC(handle, element, 6, &quad);
                    fn_80059A3C(37, &quad);
                }
                break;
            case 5:
                if (screen->_00ce_15_10 != 0) {
                    fn_80253EDC(handle, element, 6, &quad);
                    fn_80059A3C(36, &quad);
                }
                break;
            case 6:
                if (screen->_00ce_15_10 != 0) {
                    fn_80253EDC(handle, element, 6, &quad);
                    fn_80059A3C(35, &quad);
                }
                break;
            case 7:
                if (screen->_00ce_15_10 != 0) {
                    fn_80253EDC(handle, element, 6, &quad);
                    fn_80059A3C(34, &quad);
                }
                break;
            case 8:
                if (screen->_00ce_15_10 != 0) {
                    fn_80253EDC(handle, element, 6, &quad);
                    fn_80059A3C(33, &quad);
                }
                break;
            case 9:
                if (screen->_00ce_15_10 != 0) {
                    fn_80253EDC(handle, element, 6, &quad);
                    fn_80059A3C(32, &quad);
                }
                break;
            case 10:
                if (screen->_00ce_15_10 != 0) {
                    fn_80253EDC(handle, element, 6, &quad);
                    fn_80059A3C(31, &quad);
                }
                break;
            case 11:
                if (screen->_00ce_15_10 != 0) {
                    fn_80253EDC(handle, element, 6, &quad);
                    fn_80059A3C(30, &quad);
                }
                break;
            case 12:
                if (screen->_00ce_15_10 != 0) {
                    fn_80253EDC(handle, element, 6, &quad);
                    fn_80059A3C(29, &quad);
                }
                break;
            case 13:
                if (screen->_00ce_15_10 != 0) {
                    fn_80253EDC(handle, element, 6, &quad);
                    fn_80059A3C(28, &quad);
                }
                break;
            case 14:
                if (screen->_00ce_15_10 != 0) {
                    fn_80253EDC(handle, element, 6, &quad);
                    fn_80059A3C(27, &quad);
                }
                break;
            case 15:
                if (screen->_00ce_15_10 != 0) {
                    fn_80253EDC(handle, element, 6, &quad);
                    fn_80059A3C(26, &quad);
                }
                break;
            case 16:
                fn_80253EDC(handle, element, 6, &quad);
                fn_80059A3C(25, &quad);
                break;
            case 17:
                fn_80253EDC(handle, element, 6, &quad);
                fn_80059A3C(24, &quad);
                break;
            case 18:
                if (screen->_00ce_15_10 != 0) {
                    fn_80253EDC(handle, element, 6, &quad);
                    fn_80059A3C(23, &quad);
                }
                break;
            case 19:
                if (screen->_00ce_15_10 != 0) {
                    fn_80253EDC(handle, element, 6, &quad);
                    fn_80059A3C(22, &quad);
                }
                break;
            case 20:
                if (screen->_00ce_15_10 != 0) {
                    fn_80253EDC(handle, element, 6, &quad);
                    fn_80059A3C(21, &quad);
                }
                break;
            case 21:
                if (screen->_00ce_15_10 != 0) {
                    fn_80253EDC(handle, element, 6, &quad);
                    fn_80059A3C(20, &quad);
                }
                break;
            case 22:
                fn_80253EDC(handle, element, 6, &quad);
                fn_80059A3C(19, &quad);
                break;
            case 23:
                fn_80253EDC(handle, element, 6, &quad);
                fn_80059A3C(18, &quad);
                break;
            case 24:
                if (screen->_00ce_15_10 != 0) {
                    fn_80253EDC(handle, element, 6, &quad);
                    fn_80059A3C(17, &quad);
                }
                break;
            case 25:
                if (screen->_00ce_15_10 != 0) {
                    fn_80253EDC(handle, element, 6, &quad);
                    fn_80059A3C(16, &quad);
                }
                break;
            case 26:
                if (screen->_00ce_15_10 != 0) {
                    fn_80253EDC(handle, element, 6, &quad);
                    fn_80059A3C(15, &quad);
                }
                break;
            case 27:
                if (screen->_00ce_15_10 != 0) {
                    fn_80253EDC(handle, element, 6, &quad);
                    fn_80059A3C(14, &quad);
                }
                break;
            case 28:
                fn_80253EDC(handle, element, 6, &quad);
                fn_80059A3C(13, &quad);
                break;
            case 29:
                fn_80253EDC(handle, element, 6, &quad);
                fn_80059A3C(12, &quad);
                break;
            case 30:
                if (screen->_00ce_15_10 != 0) {
                    fn_80253EDC(handle, element, 6, &quad);
                    fn_80059A3C(11, &quad);
                }
                break;
            case 31:
                if (screen->_00ce_15_10 != 0) {
                    fn_80253EDC(handle, element, 6, &quad);
                    fn_80059A3C(10, &quad);
                }
                break;
            case 32:
                if (screen->_00ce_9_5 == 29) {
                    isSelected = TRUE;
                }
                break;
            case 33:
                if (screen->_00ce_9_5 == 28) {
                    isSelected = TRUE;
                }
                break;
            case 34:
                if (screen->_00ce_9_5 == 27) {
                    isSelected = TRUE;
                }
                break;
            case 35:
                if (screen->_00ce_9_5 == 26) {
                    isSelected = TRUE;
                }
                break;
            case 36:
                if (screen->_00ce_9_5 == 25) {
                    isSelected = TRUE;
                }
                break;
            case 37:
                if (screen->_00ce_9_5 == 24) {
                    isSelected = TRUE;
                }
                break;
            case 38:
                if (screen->_00ce_9_5 == 23) {
                    isSelected = TRUE;
                }
                break;
            case 39:
                if (screen->_00ce_9_5 == 22) {
                    isSelected = TRUE;
                }
                break;
            case 40:
                if (screen->_00ce_9_5 == 21) {
                    isSelected = TRUE;
                }
                break;
            case 41:
                if (screen->_00ce_9_5 == 20) {
                    isSelected = TRUE;
                }
                break;
            case 42:
                if (screen->_00ce_9_5 == 19) {
                    isSelected = TRUE;
                }
                break;
            case 43:
                if (screen->_00ce_9_5 == 18) {
                    isSelected = TRUE;
                }
                break;
            case 44:
                if (screen->_00ce_9_5 == 17) {
                    isSelected = TRUE;
                }
                break;
            case 45:
                if (screen->_00ce_9_5 == 16) {
                    isSelected = TRUE;
                }
                break;
            case 46:
                if (screen->_00ce_9_5 == 15) {
                    isSelected = TRUE;
                }
                break;
            case 47:
                if (screen->_00ce_9_5 == 14) {
                    isSelected = TRUE;
                }
                break;
            case 48:
                if (screen->_00ce_9_5 == 13) {
                    isSelected = TRUE;
                }
                break;
            case 49:
                if (screen->_00ce_9_5 == 12) {
                    isSelected = TRUE;
                }
                break;
            case 50:
                if (screen->_00ce_9_5 == 11) {
                    isSelected = TRUE;
                }
                break;
            case 51:
                if (screen->_00ce_9_5 == 10) {
                    isSelected = TRUE;
                }
                break;
            case 52:
                if (screen->_00ce_9_5 == 9) {
                    isSelected = TRUE;
                }
                break;
            case 53:
                if (screen->_00ce_9_5 == 8) {
                    isSelected = TRUE;
                }
                break;
            case 54:
                if (screen->_00ce_9_5 == 7) {
                    isSelected = TRUE;
                }
                break;
            case 55:
                if (screen->_00ce_9_5 == 6) {
                    isSelected = TRUE;
                }
                break;
            case 56:
                if (screen->_00ce_9_5 == 5) {
                    isSelected = TRUE;
                }
                break;
            case 57:
                if (screen->_00ce_9_5 == 4) {
                    isSelected = TRUE;
                }
                break;
            case 58:
                if (screen->_00ce_9_5 == 3) {
                    isSelected = TRUE;
                }
                break;
            case 59:
                if (screen->_00ce_9_5 == 2) {
                    isSelected = TRUE;
                }
                break;
            case 60:
                if (screen->_00ce_9_5 == 1) {
                    isSelected = TRUE;
                }
                break;
            case 61:
                if (screen->_00ce_9_5 == 0) {
                    isSelected = TRUE;
                }
                break;
        }
        if (isSelected) {
            texCoords._0[0][0] = texCoords._0[0][1] = texCoords._0[3][0] = texCoords._0[1][1] = 0.f;
            texCoords._0[1][0] = texCoords._0[2][1] = texCoords._0[2][0] = texCoords._0[3][1] = 1.f;
            fn_80253F04(handle, element, 2, screen->_0084);
            fn_80253F04(handle, element, 1, &texCoords);
            f32 wave = 0.5f * (1.f + (f32)cos(DEG_TO_RAD * (360.f * time / 1000.f)));
            element->_0c._2 = 255.f * (0.65f + 0.35f * wave);
            element->_0c._3 = 255.f * (0.325f + 0.175f * wave);
            element->_0c._4 = 0;
            element->_0c._5 = lbl_8063EF25;
        }
    }
}

// TODO Draws a page of the found Pokemon, and gives the buttons their places.
void fn_800F1938(s16 handle, Unk802540F8 *element) {
    u32 index;
    Unk8015F6E0 *save;
    BoxPokemon *boxMon;
    Unk8047DAE0 *screen = &lbl_8047DAE0;
    s32 id;
    u8 cell;
    u8 page;
    u8 isMarked;
    save = fn_8015F6E0();
    fn_80253EDC(handle, element, 3, &id);
    cell = 10;
    page = screen->_00ce_15_10;
    if (handle == fn_800EA380(3)) {
        if (screen->_00ce_4_3 == 1) {
            page--;
        } else if (screen->_00ce_4_3 == 2) {
            page++;
        }
    }
    switch (id) {
        case 1:  cell++;
        case 2:  cell++;
        case 3:  cell++;
        case 4:  cell++;
        case 5:  cell++;
        case 6:  cell++;
        case 7:  cell++;
        case 8:  cell++;
        case 9:  cell++;
        case 10: cell++;
        case 11: cell++;
        case 12: cell++;
        case 13: cell++;
        case 14: cell++;
        case 15: {
            Unk80058FD4 quad;
            fn_80253EDC(handle, element, 6, &quad);
            if (handle == fn_800EA380(2)) {
                fn_80059A3C(cell, &quad);
            }
            s32 position = cell + page * UNK_8047DAE0_PAGE_SIZE - 10;
            if (position < screen->_2736[screen->_00d0_13_11]) {
                index = screen->_22f2[position];
                if (index < MAX_PARTY_SIZE) {
                    boxMon = getPartyPokemon(save, index);
                    isMarked = (screen->_00d0_6_1 >> index) & 1;
                } else {
                    u32 boxIndex = index - MAX_PARTY_SIZE;
                    boxMon = save->_005f8[boxIndex].boxMon();
                    isMarked = (screen->_27a8[boxIndex >> 3] >> (boxIndex & 7)) & 1;
                }
                Unk8005AF78 texCoords;
                fn_80253F04(handle, element, 2, fn_8005CCD4(boxMon, 0, &texCoords));
                fn_80253F04(handle, element, 1, &texCoords);
                if (screen->_00ce_2_1 != 0 && isMarked) {
                    element->_0c._2 = element->_0c._3 = element->_0c._4 = 0x80;
                }
            }
            break;
        }
    }
}

// TODO Draws the selected Pokemon of a box or of the party.
void fn_800F1B50(s16 handle, Unk802540F8 *element) {
    Unk8047DAE0 *screen = &lbl_8047DAE0;
    Unk8015F6E0 *save = fn_8015F6E0();
    BoxPokemon *boxMon;
    BOOL exists = FALSE;
    BOOL isMarked = FALSE;
    BOOL isEgg = FALSE;
    Unk8011C974_575C_004 mon;
    Unk80058FD4 quad;
    Unk8005AF78 monTexCoords;
    Unk8005AF78 texCoords;
    s32 id;
    fn_80253EDC(handle, element, 3, &id);
    if (screen->_00ce_9_5 != UNK_8047DAE0_CELL_NONE) {
        if (screen->_00ce_15_10 == 0) {
            u32 slot = getPartySlot(screen->_00ce_9_5);
            boxMon = getPartyPokemon(save, slot);
            isMarked = (screen->_00d0_6_1 >> slot) & 1;
        } else {
            u32 index = screen->_00ce_9_5 + (screen->_00ce_15_10 - 1) * MAX_MONS_PER_BOX;
            boxMon = save->_005f8[index].boxMon();
            isMarked = (screen->_27a8[index >> 3] >> (index & 7)) & 1;
        }
        exists = fn_80056BD4(boxMon);
        isEgg = fn_80056E2C(boxMon);
    }
    switch (id) {
        case 6: {
            GStexture *texture;
            if (exists) {
                texture = fn_8005CB24(boxMon, 0, &monTexCoords);
            } else {
                texture = fn_8005CB24(NULL, 0, &monTexCoords);
                element->_0c._5 = element->_0c._5 / 2;
            }
            fn_80253F04(handle, element, 2, texture);
            fn_80253F04(handle, element, 1, &monTexCoords);
            break;
        }
        case 2:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(2, &quad);
            break;
        case 1:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(3, &quad);
            break;
        case 9:
            if (exists && !isEgg) {
                Pokemon_FromBoxPokemon(boxMon, mon.mon());
                fn_8005AC64(handle,
                            element,
                            id,
                            Pokemon_GetValue(mon.mon(), MON_DATA_HP, NULL),
                            Pokemon_GetValue(mon.mon(), MON_DATA_MAX_HP, NULL));
            }
            break;
        case 34:
            fn_80253EDC(handle, element, 6, &quad);
            fn_8015C308(14, fn_800F3228());
            if (screen->_00ce_15_10 == 0) {
                fn_80250134(0x2D9C,
                            quad._00[0],
                            quad._10[0],
                            quad._00[1] - quad._00[0],
                            quad._10[2] - quad._10[0],
                            0xFFFFFF00 | element->_0c._5);
            } else {
                fn_80250134(0x2DC2,
                            quad._00[0],
                            quad._10[0],
                            quad._00[1] - quad._00[0],
                            quad._10[2] - quad._10[0],
                            0xFFFFFF00 | element->_0c._5);
            }
            break;
        case 18:
            if (exists && !isEgg && BoxPokemon_GetValue(boxMon, MON_DATA_HELD_ITEM, NULL)) {
                texCoords._0[0][0] = texCoords._0[3][0] = texCoords._0[0][1] = texCoords._0[1][1] = 0.f;
                texCoords._0[1][0] = texCoords._0[2][0] = texCoords._0[2][1] = texCoords._0[3][1] = 1.f;
                element->_38[0] -= 4.f;
                element->_38[1] -= 4.f;
                element->_38[2] -= 4.f;
                element->_38[3] -= 4.f;
                fn_80253F04(handle, element, 2, fn_8005A9F8(24));
                fn_80253F04(handle, element, 1, &texCoords);
            }
            break;
        case 19:
            fn_80253EDC(handle, element, 6, &quad);
            quad._00[0] -= 5.f;
            if (exists && !isEgg) {
                fn_802501AC(fn_802502F4(lbl_8063CE34.itemData.fn_803900EC(
                                BoxPokemon_GetValue(boxMon, MON_DATA_HELD_ITEM, NULL))),
                            2,
                            quad._00[0],
                            quad._10[0],
                            quad._00[1] - quad._00[0],
                            quad._10[2] - quad._10[0],
                            0xFFFFFF00 | element->_0c._5);
            } else {
                fn_802501AC(fn_802502F4(0x7C7),
                            2,
                            quad._00[0],
                            quad._10[0],
                            quad._00[1] - quad._00[0],
                            quad._10[2] - quad._10[0],
                            0xFFFFFF00 | element->_0c._5);
            }
            break;
        case 32:
            if (!exists || !isMarked || isEgg) {
                fn_80253F04(handle, element, 2, NULL);
            }
            break;
        case 8:
            if (exists && !isEgg) {
                Pokemon_FromBoxPokemon(boxMon, mon.mon());
                fn_8015C308(23, reinterpret_cast<const void *>(Pokemon_GetValue(mon.mon(), MON_DATA_HP, NULL)));
                fn_8015C308(24, reinterpret_cast<const void *>(Pokemon_GetValue(mon.mon(), MON_DATA_MAX_HP, NULL)));
            }
            break;
    }
}

// TODO Draws the selected Pokemon of the list of the found Pokemon, the arrows, the page number and the button to go
// back.
void fn_800F2134(s16 handle, Unk802540F8 *element) {
    Unk8047DAE0 *screen = &lbl_8047DAE0;
    Unk8015F6E0 *save = fn_8015F6E0();
    BoxPokemon *boxMon;
    BOOL exists = FALSE;
    BOOL isMarked = FALSE;
    BOOL isEgg = FALSE;
    Unk8011C974_575C_004 mon;
    Unk80058FD4 quad;
    Unk8005AF78 monTexCoords;
    Unk8005AF78 texCoords;
    s32 id;
    if (screen->_00ce_9_5 != UNK_8047DAE0_CELL_NONE &&
        screen->_00ce_9_5 + screen->_00ce_15_10 * UNK_8047DAE0_PAGE_SIZE < screen->_2736[screen->_00d0_13_11]) {
        s32 index = (s16)screen->_22f2[screen->_00ce_9_5 + screen->_00ce_15_10 * UNK_8047DAE0_PAGE_SIZE];
        if (index >= 0 && index < MAX_PARTY_SIZE) {
            boxMon = getPartyPokemon(save, index);
            isMarked = (screen->_00d0_6_1 >> index) & 1;
        } else {
            s32 boxIndex = index - MAX_PARTY_SIZE;
            boxMon = save->_005f8[boxIndex].boxMon();
            isMarked = (screen->_27a8[boxIndex >> 3] >> (boxIndex & 7)) & 1;
        }
        exists = fn_80056BD4(boxMon);
        isEgg = fn_80056E2C(boxMon);
    }
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 5: {
            GStexture *texture;
            if (exists) {
                texture = fn_8005CB24(boxMon, 0, &monTexCoords);
            } else {
                texture = fn_8005CB24(NULL, 0, &monTexCoords);
                element->_0c._5 = element->_0c._5 / 2;
            }
            fn_80253F04(handle, element, 2, texture);
            fn_80253F04(handle, element, 1, &monTexCoords);
            break;
        }
        case 1:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(2, &quad);
            if (screen->_00ce_15_10 == 0) {
                element->_0c._2 = element->_0c._3 = element->_0c._4 = 0x80;
            }
            break;
        case 2:
            if (screen->_00ce_15_10 + 1 ==
                    (screen->_2736[screen->_00d0_13_11] + UNK_8047DAE0_PAGE_SIZE - 1) / UNK_8047DAE0_PAGE_SIZE ||
                screen->_2736[screen->_00d0_13_11] == 0) {
                element->_0c._2 = element->_0c._3 = element->_0c._4 = 0x80;
            }
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(3, &quad);
            break;
        case 8:
            if (exists && !isEgg) {
                Pokemon_FromBoxPokemon(boxMon, mon.mon());
                fn_8005AC64(handle,
                            element,
                            id,
                            Pokemon_GetValue(mon.mon(), MON_DATA_HP, NULL),
                            Pokemon_GetValue(mon.mon(), MON_DATA_MAX_HP, NULL));
            }
            break;
        case 33: {
            fn_80253EDC(handle, element, 6, &quad);
            fn_8015C308(23, reinterpret_cast<const void *>(screen->_00ce_15_10 + 1));
            s16 pageCount = (screen->_2736[screen->_00d0_13_11] + UNK_8047DAE0_PAGE_SIZE - 1) / UNK_8047DAE0_PAGE_SIZE;
            if (pageCount == 0) {
                pageCount = 1;
            }
            fn_8015C308(24, reinterpret_cast<const void *>(pageCount));
            fn_80250134(0x43E3,
                        quad._00[0],
                        quad._10[0] - 3.f,
                        quad._00[1] - quad._00[0],
                        quad._10[2] - quad._10[0],
                        0xFFFFFF00 | element->_0c._5);
            break;
        }
        case 3:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(1, &quad);
            monTexCoords._0[0][0] = monTexCoords._0[0][1] = monTexCoords._0[3][0] = monTexCoords._0[1][1] = 0.f;
            monTexCoords._0[1][0] = monTexCoords._0[2][1] = monTexCoords._0[2][0] = monTexCoords._0[3][1] = 1.f;
            fn_80253F04(handle, element, 2, fn_8005A9F8(27));
            fn_80253F04(handle, element, 1, &monTexCoords);
            break;
        case 7:
            if (exists && !isEgg) {
                Pokemon_FromBoxPokemon(boxMon, mon.mon());
                fn_8015C308(23, reinterpret_cast<const void *>(Pokemon_GetValue(mon.mon(), MON_DATA_HP, NULL)));
                fn_8015C308(24, reinterpret_cast<const void *>(Pokemon_GetValue(mon.mon(), MON_DATA_MAX_HP, NULL)));
            }
            break;
        case 17:
            if (exists && !isEgg && BoxPokemon_GetValue(boxMon, MON_DATA_HELD_ITEM, NULL)) {
                texCoords._0[0][0] = texCoords._0[3][0] = texCoords._0[0][1] = texCoords._0[1][1] = 0.f;
                texCoords._0[1][0] = texCoords._0[2][0] = texCoords._0[2][1] = texCoords._0[3][1] = 1.f;
                element->_38[0] -= 4.f;
                element->_38[1] -= 4.f;
                element->_38[2] -= 4.f;
                element->_38[3] -= 4.f;
                fn_80253F04(handle, element, 2, fn_8005A9F8(24));
                fn_80253F04(handle, element, 1, &texCoords);
            }
            break;
        case 18:
            fn_80253EDC(handle, element, 6, &quad);
            quad._00[0] -= 5.f;
            if (exists && !isEgg) {
                fn_802501AC(fn_802502F4(lbl_8063CE34.itemData.fn_803900EC(
                                BoxPokemon_GetValue(boxMon, MON_DATA_HELD_ITEM, NULL))),
                            2,
                            quad._00[0],
                            quad._10[0],
                            quad._00[1] - quad._00[0],
                            quad._10[2] - quad._10[0],
                            0xFFFFFF00 | element->_0c._5);
            } else {
                fn_802501AC(fn_802502F4(0x7C7),
                            2,
                            quad._00[0],
                            quad._10[0],
                            quad._00[1] - quad._00[0],
                            quad._10[2] - quad._10[0],
                            0xFFFFFF00 | element->_0c._5);
            }
            break;
        case 31:
            if (!exists || !isMarked || isEgg) {
                fn_80253F04(handle, element, 2, NULL);
            }
            break;
    }
}

// TODO Draws the conditions of a search, the number of all Pokemon without the eggs and the number of the found ones.
// It also gives the buttons their places.
void fn_800F27C4(s16 handle, Unk802540F8 *element) {
    Unk8047DAE0 *screen = &lbl_8047DAE0;
    u16 messages[UNK_8047DAE0_SEARCH_COUNT] = {0x2DCA, 0x2DD2, 0x2DCB, 0x2DCC, 0x2DCD, 0x2DCE, 0x2DCF};
    s32 id;
    fn_80253EDC(handle, element, 3, &id);
    Unk80058FD4 quad;
    u32 condition = 0;
    switch (id) {
        case 37: condition++;
        case 36: condition++;
        case 35:
            fn_80253EDC(handle, element, 6, &quad);
            if (screen->_00aa != 13 && screen->_00aa != 11) {
                fn_80059A3C(condition + 32, &quad);
            }
            break;
        case 31: condition++;
        case 29: condition++;
        case 27: condition++;
        case 25: condition++;
        case 23: condition++;
        case 21: condition++;
        case 19:
            fn_80253EDC(handle, element, 6, &quad);
            if (screen->_00aa != 13 && screen->_00aa != 11) {
                fn_80059A3C(condition + 25, &quad);
            }
            if ((screen->_00aa == 13 || screen->_00aa == 11) && screen->_00d0_13_11 < condition) {
                element->_0c._2 = element->_0c._3 = element->_0c._4 = 0x80;
            }
            break;
        case 33:
            fn_80253EDC(handle, element, 6, &quad);
            fn_8015C308(23, reinterpret_cast<const void *>(screen->_2736[0]));
            fn_80250134(0x30B9,
                        quad._00[0],
                        quad._10[0],
                        quad._00[1] - quad._00[0],
                        quad._10[2] - quad._10[0],
                        0xFFFFFF00 | element->_0c._5);
            break;
        case 42:
            if (screen->_00d0_13_11 != 0) {
                fn_80253EDC(handle, element, 6, &quad);
                s32 count = screen->_2736[screen->_00d0_13_11];
                fn_8015C308(23, reinterpret_cast<const void *>(count));
                if (count == 0) {
                    fn_80250134(0x30BA,
                                quad._00[0],
                                quad._10[0],
                                quad._00[1] - quad._00[0],
                                quad._10[2] - quad._10[0],
                                0xD280FF00 | element->_0c._5);
                } else {
                    fn_80250134(0x30BA,
                                quad._00[0],
                                quad._10[0],
                                quad._00[1] - quad._00[0],
                                quad._10[2] - quad._10[0],
                                0xFFFF0000 | element->_0c._5);
                }
            }
            break;
        case 32: condition++;
        case 30: condition++;
        case 28: condition++;
        case 26: condition++;
        case 24: condition++;
        case 22: condition++;
        case 20: {
            fn_80253EDC(handle, element, 6, &quad);
            u32 color;
            if ((screen->_00aa == 13 || screen->_00aa == 11) && screen->_00d0_13_11 < condition) {
                color = 0x40404000 | element->_0c._5;
            } else {
                color = 0xFFFFFF00 | element->_0c._5;
            }
            fn_80250134(messages[screen->_2756[condition]],
                        quad._00[0],
                        quad._10[0],
                        quad._00[1] - quad._00[0],
                        quad._10[2] - quad._10[0],
                        color);
            break;
        }
    }
}

// TODO Gives the buttons of the list of types their places, and draws the text of one and the button to go back.
void fn_800F2BB4(s16 handle, Unk802540F8 *element) {
    s32 id;
    u32 choice = 10;
    fn_80253EDC(handle, element, 3, &id);
    Unk80058FD4 quad;
    switch (id) {
        case 35: choice++;
        case 33: choice++;
        case 31: choice++;
        case 29: choice++;
        case 27: choice++;
        case 25: choice++;
        case 23: choice++;
        case 21: choice++;
        case 19: choice++;
        case 17: choice++;
        case 15: choice++;
        case 13: choice++;
        case 11: choice++;
        case 9:  choice++;
        case 7:  choice++;
        case 5:  choice++;
        case 3:  choice++;
        case 1:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(choice, &quad);
            break;
        case 36:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80250134(0x2DF9,
                        quad._00[0],
                        quad._10[0],
                        quad._00[1] - quad._00[0],
                        quad._10[2] - quad._10[0],
                        0xFFFFFF00 | element->_0c._5);
            break;
        case 38: {
            Unk8005AF78 texCoords;
            texCoords._0[0][0] = texCoords._0[0][1] = texCoords._0[3][0] = texCoords._0[1][1] = 0.f;
            texCoords._0[1][0] = texCoords._0[2][1] = texCoords._0[2][0] = texCoords._0[3][1] = 1.f;
            fn_80253F04(handle, element, 2, fn_8005A9F8(27));
            fn_80253F04(handle, element, 1, &texCoords);
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(1, &quad);
            break;
        }
    }
}

// TODO Gives the buttons of a search their places, draws the button to go back, and darkens the groups of items that no
// Pokemon holds.
void fn_800F2D80(s16 handle, Unk802540F8 *element) {
    Unk80058FD4 quad;
    u32 choice = 10;
    u8 group = 0;
    Unk8047DAE0 *screen = &lbl_8047DAE0;
    u32 id;
    fn_80253EDC(handle, element, 3, &id);
    fn_80253EDC(handle, element, 6, &quad);
    switch (id) {
        case 17:
            choice++;
            if (screen->_00a8 != UNK_8047DAE0_SEARCH_LEVEL) {
                return;
            }
        case 15:
            choice++;
            if (screen->_00a8 == UNK_8047DAE0_SEARCH_GENDER) {
                return;
            }
            if (screen->_00a8 == UNK_8047DAE0_SEARCH_MARKINGS) {
                return;
            }
        case 13:
            group++;
            choice++;
            if (screen->_00a8 == UNK_8047DAE0_SEARCH_GENDER) {
                return;
            }
        case 11:
            choice++;
            group++;
            if (screen->_00a8 == UNK_8047DAE0_SEARCH_GENDER) {
                return;
            }
        case 9:
            choice++;
            group++;
            if (screen->_00a8 == UNK_8047DAE0_SEARCH_GENDER) {
                return;
            }
        case 7: choice++; group++;
        case 5: choice++; group++;
        case 3: choice++; group++;
        case 1:
            fn_80059A3C(choice, &quad);
            if (!(screen->_2793 & (1 << group)) && id <= 13 && screen->_00a8 == UNK_8047DAE0_SEARCH_HELD_ITEM) {
                element->_0c._2 = element->_0c._3 = element->_0c._4 = 0x80;
            }
            break;
        case 20: {
            Unk8005AF78 texCoords;
            texCoords._0[0][0] = texCoords._0[0][1] = texCoords._0[3][0] = texCoords._0[1][1] = 0.f;
            texCoords._0[1][0] = texCoords._0[2][1] = texCoords._0[2][0] = texCoords._0[3][1] = 1.f;
            fn_80253F04(handle, element, 2, fn_8005A9F8(27));
            fn_80253F04(handle, element, 1, &texCoords);
            fn_80059A3C(1, &quad);
            break;
        }
        case 21: break;
    }
}

// TODO Draws the arrows and the button to go back of the list of held items, and sets its page number.
void fn_800F2F38(s16 handle, Unk802540F8 *element) {
    Unk8047DAE0 *screen = &lbl_8047DAE0;
    s32 id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 6:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(2, &quad);
            if (screen->_2794 == 0) {
                element->_0c._2 = element->_0c._3 = element->_0c._4 = 0x80;
            }
            break;
        case 7:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(3, &quad);
            if (screen->_2794 + 1 == (screen->_2795 + 4) / 5) {
                element->_0c._2 = element->_0c._3 = element->_0c._4 = 0x80;
            }
            break;
        case 8: {
            fn_80253EDC(handle, element, 6, &quad);
            Unk8005AF78 texCoords;
            texCoords._0[0][0] = texCoords._0[0][1] = texCoords._0[3][0] = texCoords._0[1][1] = 0.f;
            texCoords._0[1][0] = texCoords._0[2][1] = texCoords._0[2][0] = texCoords._0[3][1] = 1.f;
            fn_80253F04(handle, element, 2, fn_8005A9F8(27));
            fn_80253F04(handle, element, 1, &texCoords);
            fn_80059A3C(1, &quad);
            break;
        }
        case 4: {
            fn_8015C308(23, reinterpret_cast<const void *>(screen->_2794 + 1));
            s32 pageCount = (screen->_2795 + 4) / 5;
            if (pageCount == 0) {
                pageCount = 1;
            }
            fn_8015C308(24, reinterpret_cast<const void *>(pageCount));
            break;
        }
    }
}

// TODO Gives the buttons of the list of held items their places.
void fn_800F3114(s16 handle, Unk802540F8 *element) {
    s32 id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 1:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(10, &quad);
            break;
        case 3:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(11, &quad);
            break;
        case 5:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(12, &quad);
            break;
        case 7:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(13, &quad);
            break;
        case 9:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(14, &quad);
            break;
    }
}

// TODO The name of the shown box, or of the party.
const u16 *fn_800F3228() {
    Unk8015F6E0 *save = fn_8015F6E0();
    if (lbl_8047DAE0._00ce_15_10 == 0) {
        return fn_802502F4(0x30B8);
    }
    if (lbl_8047DAE0._00ce_15_10 >= 1 && lbl_8047DAE0._00ce_15_10 <= MAX_PC_BOXES) {
        return save->_582f4[lbl_8047DAE0._00ce_15_10 - 1];
    }
    return NULL;
}

// TODO The Pokemon before or after a place of the shown box, or of the party. Eggs and, unless the mode is 0, the
// Pokemon that are already in the team are left out.
BoxPokemon *fn_800F3294(BoxPokemon *, u32 *position, BOOL previous) {
    u16 count;
    Unk8015F6E0 *save;
    u16 index;
    Unk8047DAE0 *screen = &lbl_8047DAE0;
    BoxPokemon *boxMon;
    u32 slot;
    u8 isMarked;
    save = fn_8015F6E0();
    slot = *position;
    if (screen->_00ce_15_10 == 0) {
        count = MAX_PARTY_SIZE;
    } else {
        count = MAX_MONS_PER_BOX;
    }
    if (previous) {
        do {
            if (slot == 0) {
                slot = count;
            }
            slot--;
            if (screen->_00ce_15_10 == 0) {
                boxMon = getPartyPokemon(save, slot);
                isMarked = (screen->_00d0_6_1 >> slot) & 1;
            } else {
                index = slot + (screen->_00ce_15_10 - 1) * MAX_MONS_PER_BOX;
                boxMon = save->_005f8[index].boxMon();
                isMarked = (screen->_27a8[index >> 3] >> (index & 7)) & 1;
            }
            if (screen->_00ce_2_1 == 0) {
                isMarked = 0;
            }
        } while (!fn_80056BD4(boxMon) || isMarked || fn_80056E2C(boxMon));
        *position = slot;
        return boxMon;
    } else {
        do {
            if (++slot == count) {
                slot = 0;
            }
            if (screen->_00ce_15_10 == 0) {
                boxMon = getPartyPokemon(save, slot);
                isMarked = (screen->_00d0_6_1 >> slot) & 1;
            } else {
                index = slot + (screen->_00ce_15_10 - 1) * MAX_MONS_PER_BOX;
                boxMon = save->_005f8[index].boxMon();
                isMarked = (screen->_27a8[index >> 3] >> (index & 7)) & 1;
            }
            if (screen->_00ce_2_1 == 0) {
                isMarked = 0;
            }
        } while (!fn_80056BD4(boxMon) || isMarked || fn_80056E2C(boxMon));
        *position = slot;
        return boxMon;
    }
}

// TODO The same for the list of the found Pokemon, or NULL past either end.
BoxPokemon *fn_800F346C(BoxPokemon *, u32 *position, BOOL previous) {
    Unk8047DAE0 *screen = &lbl_8047DAE0;
    Unk8015F6E0 *save = fn_8015F6E0();
    u32 slot = *position;
    BoxPokemon *boxMon;
    u16 count = screen->_2736[screen->_00d0_13_11];
    u32 index;
    u16 isMarked;
    if (previous) {
        do {
            if (slot == 0) {
                return NULL;
            }
            slot--;
            index = screen->_22f2[slot];
            if (index < MAX_PARTY_SIZE) {
                boxMon = getPartyPokemon(save, index);
                isMarked = (screen->_00d0_6_1 >> index) & 1;
            } else {
                boxMon = save->_005f8[index - MAX_PARTY_SIZE].boxMon();
                isMarked = (screen->_27a8[(s32)(index - MAX_PARTY_SIZE) >> 3] >> ((index - MAX_PARTY_SIZE) & 7)) & 1;
            }
            if (screen->_00ce_2_1 == 0) {
                isMarked = 0;
            }
        } while (!fn_80056BD4(boxMon) || isMarked || fn_80056E2C(boxMon));
        *position = slot;
        return boxMon;
    } else {
        do {
            if (++slot == count) {
                return NULL;
            }
            index = screen->_22f2[slot];
            if (index < MAX_PARTY_SIZE) {
                boxMon = getPartyPokemon(save, index);
                isMarked = (screen->_00d0_6_1 >> index) & 1;
            } else {
                boxMon = save->_005f8[index - MAX_PARTY_SIZE].boxMon();
                isMarked = (screen->_27a8[(s32)(index - MAX_PARTY_SIZE) >> 3] >> ((index - MAX_PARTY_SIZE) & 7)) & 1;
            }
            if (screen->_00ce_2_1 == 0) {
                isMarked = 0;
            }
        } while (!fn_80056BD4(boxMon) || isMarked || fn_80056E2C(boxMon));
        *position = slot;
        return boxMon;
    }
}

// TODO Whether no Pokemon is before or after a place of the list of the found Pokemon.
BOOL fn_800F3648(BoxPokemon *, u32 slot, BOOL previous) {
    Unk8047DAE0 *screen = &lbl_8047DAE0;
    Unk8015F6E0 *save = fn_8015F6E0();
    BoxPokemon *boxMon;
    u16 count = screen->_2736[screen->_00d0_13_11];
    u32 index;
    u16 isMarked;
    if (previous) {
        do {
            if (slot == 0) {
                return TRUE;
            }
            slot--;
            index = screen->_22f2[slot];
            if (index < MAX_PARTY_SIZE) {
                boxMon = getPartyPokemon(save, index);
                isMarked = (screen->_00d0_6_1 >> index) & 1;
            } else {
                boxMon = save->_005f8[index - MAX_PARTY_SIZE].boxMon();
                isMarked = (screen->_27a8[(s32)(index - MAX_PARTY_SIZE) >> 3] >> ((index - MAX_PARTY_SIZE) & 7)) & 1;
            }
            if (screen->_00ce_2_1 == 0) {
                isMarked = 0;
            }
        } while (!fn_80056BD4(boxMon) || isMarked || fn_80056E2C(boxMon));
        return FALSE;
    } else {
        do {
            if (++slot == count) {
                return TRUE;
            }
            index = screen->_22f2[slot];
            if (index < MAX_PARTY_SIZE) {
                boxMon = getPartyPokemon(save, index);
                isMarked = (screen->_00d0_6_1 >> index) & 1;
            } else {
                boxMon = save->_005f8[index - MAX_PARTY_SIZE].boxMon();
                isMarked = (screen->_27a8[(s32)(index - MAX_PARTY_SIZE) >> 3] >> ((index - MAX_PARTY_SIZE) & 7)) & 1;
            }
            if (screen->_00ce_2_1 == 0) {
                isMarked = 0;
            }
        } while (!fn_80056BD4(boxMon) || isMarked || fn_80056E2C(boxMon));
        return FALSE;
    }
}

// TODO Starts the choice of a value for the kind of search _00a8: sets the state _00ac, and restarts the text entry
// (species, nickname) or links the buttons to each other.
void fn_800F3818() {
    fn_8015F6E0();
    Unk8047DAE0 *screen = &lbl_8047DAE0;
    fn_800598F8(0, 0);
    switch (screen->_00a8) {
        case UNK_8047DAE0_SEARCH_SPECIES:
            screen->_00ac = 0;
            lbl_8063EF18[0] = lbl_8063EF20[0];
            lbl_8063EF18[1] = lbl_8063EF20[1];
            fn_800AAE2C(13);
            break;
        case UNK_8047DAE0_SEARCH_NICKNAME:
            screen->_00ac = 1;
            lbl_8063EF18[0] = lbl_8063EF1C[0];
            lbl_8063EF18[1] = lbl_8063EF1C[1];
            fn_800AAE2C(12);
            break;
        case UNK_8047DAE0_SEARCH_LEVEL:
            fn_800599C8(1, 18, 0, 0, 0, 0);
            fn_800599C8(10, 0, 0, 11, 13, 0);
            fn_800599C8(11, 0, 10, 12, 14, 0);
            fn_800599C8(12, 0, 11, 0, 15, 0);
            fn_800599C8(13, 10, 0, 14, 16, 0);
            fn_800599C8(14, 11, 13, 15, 17, 0);
            fn_800599C8(15, 12, 14, 0, 18, 0);
            fn_800599C8(16, 13, 0, 17, 1, 0);
            fn_800599C8(17, 14, 16, 18, 1, 0);
            fn_800599C8(18, 15, 17, 0, 1, 0);
            screen->_00ac = 2;
            break;
        case UNK_8047DAE0_SEARCH_HELD_ITEM:
            fn_800599C8(1, 17, 0, 0, 0, 0);
            fn_800599C8(10, 0, 0, 11, 13, 0);
            fn_800599C8(11, 0, 10, 12, 14, 0);
            fn_800599C8(12, 0, 11, 0, 15, 0);
            fn_800599C8(13, 10, 0, 14, 16, 0);
            fn_800599C8(14, 11, 13, 15, 17, 0);
            fn_800599C8(15, 12, 14, 0, 1, 0);
            fn_800599C8(16, 13, 0, 17, 1, 0);
            fn_800599C8(17, 14, 16, 0, 1, 0);
            screen->_00ac = 3;
            break;
        case UNK_8047DAE0_SEARCH_GENDER:
            fn_800599C8(1, 12, 0, 0, 0, 0);
            fn_800599C8(10, 0, 0, 11, 13, 0);
            fn_800599C8(11, 0, 10, 12, 1, 0);
            fn_800599C8(12, 0, 11, 0, 1, 0);
            fn_800599C8(13, 10, 0, 0, 1, 0);
            screen->_00ac = 12;
            break;
        case UNK_8047DAE0_SEARCH_MARKINGS:
            fn_800599C8(1, 15, 0, 0, 0, 0);
            fn_800599C8(10, 0, 0, 11, 13, 0);
            fn_800599C8(11, 0, 10, 12, 14, 0);
            fn_800599C8(12, 0, 11, 0, 15, 0);
            fn_800599C8(13, 10, 0, 14, 16, 0);
            fn_800599C8(14, 11, 13, 15, 1, 0);
            fn_800599C8(15, 12, 14, 0, 1, 0);
            fn_800599C8(16, 13, 0, 0, 1, 0);
            screen->_00ac = 13;
            break;
        case UNK_8047DAE0_SEARCH_TYPE:
            fn_800599C8(1, 25, 0, 0, 0, 0);
            fn_800599C8(10, 0, 0, 11, 14, 0);
            fn_800599C8(11, 0, 10, 12, 15, 0);
            fn_800599C8(12, 0, 11, 13, 16, 0);
            fn_800599C8(13, 0, 12, 0, 17, 0);
            fn_800599C8(14, 10, 0, 15, 18, 0);
            fn_800599C8(15, 11, 14, 16, 19, 0);
            fn_800599C8(16, 12, 15, 17, 20, 0);
            fn_800599C8(17, 13, 16, 0, 21, 0);
            fn_800599C8(18, 14, 0, 19, 22, 0);
            fn_800599C8(19, 15, 18, 20, 23, 0);
            fn_800599C8(20, 16, 19, 21, 24, 0);
            fn_800599C8(21, 17, 20, 0, 25, 0);
            fn_800599C8(22, 18, 0, 23, 26, 0);
            fn_800599C8(23, 19, 22, 24, 27, 0);
            fn_800599C8(24, 20, 23, 25, 1, 0);
            fn_800599C8(25, 21, 24, 0, 1, 0);
            fn_800599C8(26, 22, 0, 27, 1, 0);
            fn_800599C8(27, 23, 26, 0, 1, 0);
            screen->_00ac = 14;
            break;
    }
}

// TODO Name: runs the choices of a search for one frame; _00ac is its state. The found Pokemon go into the next list.
void fn_800F3E9C(u32) {
    /* 0x8063EF28 */ static f64 lbl_8063EF28; // when the wait at the end of a search started
    /* 0x8063EF30 */ static u16 lbl_8063EF30; // the button of the chosen group of held items
    /* 0x8063EF32 */ static u16 lbl_8063EF32; // the value of _00d0_13_11 after that wait
    Unk8047DAE0 *screen = &lbl_8047DAE0;
    BOOL isDone = FALSE;
    const u8 typeHovered[18] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17};
    const u8 typeChosen[18] = {18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35};
    const u8 hovered[9] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
    const u8 chosen[9] = {9, 10, 11, 12, 13, 14, 15, 16, 17};
    const u8 markings[6] = {1, 2, 4, 8, 16, 32};
    const u8 levels[9] = {90, 70, 50, 40, 30, 20, 10, 5, 100};
    const u8 genders[3] = {GENDER_MALE, GENDER_FEMALE, GENDER_NONE};
    u16 i;
    u16 count;
    u16 index;
    u32 result;
    u16 input;
    Unk8015F6E0 *save = fn_8015F6E0();
    if (screen->_00ac == 6) {
        result = fn_80059A6C(61, 10, 0, 1);
        input = result;
    } else if (screen->_00ac > 1) {
        result = fn_80059A6C(45, 10, 0, 1);
        input = result;
    }
    switch (screen->_00ac) {
        // The first letter of a species (0) or of a nickname (1): they wait for the end of the text entry. isDone is
        // already set, so the wait of the state 15 does not happen.
        case 0:
            if (!fn_800ABAE8()) {
                lbl_8063EF20[0] = lbl_8063EF18[0];
                lbl_8063EF20[1] = lbl_8063EF18[1];
                isDone = TRUE;
                if (lbl_8063EF18[0] != 0) {
                    u16 list = getNextList(screen);
                    for (i = 0, count = 0; i < screen->_2736[screen->_00d0_13_11]; i++) {
                        index = screen->_00d2[screen->_00d0_13_11][i];
                        BoxPokemon *boxMon = getPokemon(save, index);
                        if (fn_800F6918(lbl_8063EF18[0], boxMon, FALSE)) {
                            addFound(screen, list, count, index);
                        }
                    }
                    screen->_00d0_13_11 = list;
                    screen->_2736[screen->_00d0_13_11] = count;
                    screen->_2748[UNK_8047DAE0_SEARCH_SPECIES] = lbl_8063EF18[0];
                } else if (screen->_2748[UNK_8047DAE0_SEARCH_SPECIES] != 0) {
                    screen->_2748[UNK_8047DAE0_SEARCH_SPECIES] = 0;
                    screen->_00ac = 15;
                    lbl_8063EF28 = VideoAccess::getTime();
                } else {
                    isDone = TRUE;
                }
            }
            break;
        case 1:
            if (!fn_800ABAE8()) {
                lbl_8063EF1C[0] = lbl_8063EF18[0];
                lbl_8063EF1C[1] = lbl_8063EF18[1];
                isDone = TRUE;
                if (lbl_8063EF18[0] != 0) {
                    u16 list = getNextList(screen);
                    for (i = 0, count = 0; i < screen->_2736[screen->_00d0_13_11]; i++) {
                        index = screen->_00d2[screen->_00d0_13_11][i];
                        BoxPokemon *boxMon = getPokemon(save, index);
                        if (fn_800F6918(lbl_8063EF18[0], boxMon, TRUE)) {
                            addFound(screen, list, count, index);
                        }
                    }
                    screen->_00d0_13_11 = list;
                    screen->_2736[screen->_00d0_13_11] = count;
                    screen->_2748[UNK_8047DAE0_SEARCH_NICKNAME] = lbl_8063EF18[0];
                } else if (screen->_2748[UNK_8047DAE0_SEARCH_NICKNAME] != 0) {
                    screen->_2748[UNK_8047DAE0_SEARCH_NICKNAME] = 0;
                    screen->_00ac = 15;
                    lbl_8063EF28 = VideoAccess::getTime();
                } else {
                    isDone = TRUE;
                }
            }
            break;
        // The level.
        case 2:
            if (result & INPUT_PRESSED) {
                if (input == 1 || input == INPUT_BACK) {
                    if (screen->_2748[UNK_8047DAE0_SEARCH_LEVEL] != 0) {
                        screen->_2748[UNK_8047DAE0_SEARCH_LEVEL] = 0;
                        screen->_00ac = 15;
                        u16 list = screen->_00d0_13_11;
                        lbl_8063EF28 = VideoAccess::getTime();
                        lbl_8063EF32 = list;
                    } else {
                        isDone = TRUE;
                    }
                    playAnimation(7, 22);
                    fn_8005A4CC(2);
                } else if (input >= 10 && input <= 18) {
                    playAnimation(7, chosen[input - 10]);
                    u16 level = levels[input - 10];
                    u16 list = getNextList(screen);
                    for (i = 0, count = 0; i < screen->_2736[screen->_00d0_13_11]; i++) {
                        index = screen->_00d2[screen->_00d0_13_11][i];
                        BoxPokemon *boxMon = getPokemon(save, index);
                        if (level >= BoxPokemon_GetValue(boxMon, MON_DATA_LEVEL, NULL)) {
                            addFound(screen, list, count, index);
                        }
                    }
                    screen->_2736[list] = count;
                    screen->_2748[UNK_8047DAE0_SEARCH_LEVEL] = input;
                    lbl_8063EF28 = VideoAccess::getTime();
                    lbl_8063EF32 = list;
                    screen->_00ac = 15;
                    fn_8005A4CC(1);
                }
            } else if (input == 1) {
                playAnimation(7, 21);
            } else if (input >= 10 && input <= 18) {
                playAnimation(7, hovered[input - 10]);
            }
            break;
        // The groups of held items; 16 is no item, and 17 is any.
        case 3:
            if (result & INPUT_PRESSED) {
                if (input == 1 || input == INPUT_BACK) {
                    if (screen->_2748[UNK_8047DAE0_SEARCH_HELD_ITEM] != 0) {
                        screen->_2748[UNK_8047DAE0_SEARCH_HELD_ITEM] = 0;
                        screen->_00ac = 15;
                        lbl_8063EF28 = VideoAccess::getTime();
                        lbl_8063EF32 = screen->_00d0_13_11;
                    } else {
                        isDone = TRUE;
                    }
                    fn_8005A4CC(2);
                    playAnimation(7, 22);
                } else if (input >= 10 && input <= 15) {
                    if (!(screen->_2793 & (1 << (input - 10)))) {
                        fn_8000B170(SOUND_REFUSED, 0, 1.f);
                        break;
                    }
                    fn_8005A4CC(1);
                    playAnimation(7, 19);
                    screen->_00ac = 4;
                    count = 0;
                    memset(lbl_8047D978, 0, sizeof(lbl_8047D978));
                    switch (input) {
                        case 10:
                            addItems(screen, count, 68, 111);
                            addItems(screen, count, 135, 148);
                            addItems(screen, count, 213, 327);
                            break;
                        case 11: addItems(screen, count, 17, 54); break;
                        case 12: addItems(screen, count, 1, 16); break;
                        case 13: addItems(screen, count, 328, 427); break;
                        case 14: addItems(screen, count, 149, 212); break;
                        case 15: addItems(screen, count, 55, 67); break;
                    }
                    screen->_2795 = count;
                    if ((u8)screen->_2748[UNK_8047DAE0_SEARCH_HELD_ITEM] == input) {
                        lbl_8047D978[screen->_2748[UNK_8047DAE0_SEARCH_HELD_ITEM] >> 8]._0_0 = 1;
                    }
                    lbl_8063EF30 = input;
                } else if (input == 16) {
                    if (!(screen->_2793 & (1 << 6))) {
                        fn_8000B170(SOUND_REFUSED, 0, 1.f);
                        break;
                    }
                    fn_8005A4CC(1);
                    playAnimation(7, chosen[6]);
                    u16 list = getNextList(screen);
                    for (i = 0, count = 0; i < screen->_2736[screen->_00d0_13_11]; i++) {
                        index = screen->_00d2[screen->_00d0_13_11][i];
                        BoxPokemon *boxMon = getPokemon(save, index);
                        if (BoxPokemon_GetValue(boxMon, MON_DATA_HELD_ITEM, NULL) == 0) {
                            addFound(screen, list, count, index);
                        }
                    }
                    screen->_2736[list] = count;
                    screen->_2748[UNK_8047DAE0_SEARCH_HELD_ITEM] = input;
                    lbl_8063EF28 = VideoAccess::getTime();
                    lbl_8063EF32 = list;
                    screen->_00ac = 15;
                } else if (input == 17) {
                    playAnimation(7, chosen[7]);
                    u16 list = getNextList(screen);
                    for (i = 0, count = 0; i < screen->_2736[screen->_00d0_13_11]; i++) {
                        index = screen->_00d2[screen->_00d0_13_11][i];
                        addFound(screen, list, count, index);
                    }
                    isDone = TRUE;
                    screen->_00d0_13_11 = list;
                    screen->_2736[screen->_00d0_13_11] = count;
                    screen->_2748[UNK_8047DAE0_SEARCH_HELD_ITEM] = input;
                    fn_8005A4CC(1);
                }
            } else if (input == 1) {
                playAnimation(7, 21);
            } else if (input >= 10 && input <= 17) {
                playAnimation(7, hovered[input - 10]);
            }
            break;
        // The items of a group: 4 and 5 show them, 6 waits for the input.
        case 4:
            if (getAnimationState(7) == ANIMATION_DONE) {
                setShown(8, TRUE);
                setShown(9, TRUE);
                setShown(10, TRUE);
                playAnimation(8, 2, 2);
                playAnimation(9, 12, 2);
                playAnimation(10, 12, 2);
                screen->_00ac = 5;
                screen->_00d0_8_7 = 0;
                screen->_00a0 = 0;
                screen->_2794 = 0;
            }
            break;
        case 5:
            if (getAnimationState(8) == ANIMATION_DONE) {
                setShown(7, FALSE);
                screen->_00ac = 6;
                setItemButtons();
            }
            break;
        case 6:
            if (result & INPUT_PRESSED) {
                if (input == 1 || input == INPUT_BACK) {
                    playAnimation(8, 1, 2);
                    playAnimation(9, 11, 2);
                    screen->_00ac = 8;
                    fn_8005A4CC(2);
                } else if (input == 2) {
                    if (screen->_2794 == 0) {
                        fn_8000B170(SOUND_REFUSED, 0, 1.f);
                        break;
                    }
                    fn_8005A4CC(1);
                    screen->_00d0_8_7 = 1;
                    screen->_00a0 = VideoAccess::getTime();
                    playAnimation(9, 10);
                    screen->_00ac = 10;
                } else if (input == 3) {
                    if (screen->_2794 + 1 == (screen->_2795 + 4) / 5) {
                        fn_8000B170(SOUND_REFUSED, 0, 1.f);
                        break;
                    }
                    fn_8005A4CC(1);
                    screen->_00d0_8_7 = 2;
                    screen->_00a0 = VideoAccess::getTime();
                    playAnimation(9, 10);
                    screen->_00ac = 10;
                } else if (input >= 10 && input <= 14) {
                    u16 place = input + screen->_2794 * 5 - 10;
                    if (screen->_2795 <= place) {
                        fn_8000B170(SOUND_REFUSED, 0, 1.f);
                        break;
                    }
                    fn_8005A4CC(1);
                    playAnimation(8, 0);
                    playAnimation(9, (u16)(input - 5));
                    u16 list = getNextList(screen);
                    for (i = 0, count = 0; i < screen->_2736[screen->_00d0_13_11]; i++) {
                        index = screen->_00d2[screen->_00d0_13_11][i];
                        BoxPokemon *boxMon = getPokemon(save, index);
                        if (lbl_8047D978[place]._0_15_1 == (u16)BoxPokemon_GetValue(boxMon, MON_DATA_HELD_ITEM, NULL)) {
                            addFound(screen, list, count, index);
                        }
                    }
                    screen->_00d0_13_11 = list;
                    screen->_2736[screen->_00d0_13_11] = count;
                    isDone = TRUE;
                    screen->_2748[UNK_8047DAE0_SEARCH_HELD_ITEM] = (place << 8) | lbl_8063EF30;
                }
            } else if (input == 1) {
                playAnimation(8, 5);
                playAnimation(9, 10);
                fn_8005A4CC(3);
            } else if (input == 2) {
                fn_8005A4CC(3);
                playAnimation(8, 3);
                playAnimation(9, 10);
            } else if (input == 3) {
                playAnimation(9, 10);
                playAnimation(8, 4);
                fn_8005A4CC(3);
            } else if (input >= 10 && input <= 14) {
                playAnimation(8, 0);
                playAnimation(9, (u16)(input - 10));
                fn_8005A4CC(3);
            } else if (input == 20) {
                if (screen->_2794 == 0) {
                    fn_8000B170(SOUND_REFUSED, 0, 1.f);
                    fn_8005A438(10);
                    break;
                }
                fn_8005A4CC(3);
                screen->_00d0_8_7 = 1;
                screen->_00a0 = VideoAccess::getTime();
                playAnimation(9, 10);
                screen->_00ac = 11;
            } else if (input == 21) {
                if (screen->_2794 + 1 == (screen->_2795 + 4) / 5) {
                    fn_8000B170(SOUND_REFUSED, 0, 1.f);
                    fn_8005A438(14);
                    break;
                }
                fn_8005A4CC(3);
                screen->_00d0_8_7 = 2;
                screen->_00a0 = VideoAccess::getTime();
                playAnimation(9, 10);
                screen->_00ac = 11;
            }
            break;
        // The next or previous page of the items moved in, by an arrow or by the edge of the list.
        case 10:
            if (screen->_00a0 == 0) {
                screen->_00ac = 6;
                setItemButtons();
                playAnimation(9, 10);
                if (screen->_00d0_8_7 == 1) {
                    fn_8005A438(2);
                    playAnimation(8, 3);
                } else {
                    fn_8005A438(3);
                    playAnimation(8, 4);
                }
            }
            break;
        case 11:
            if (screen->_00a0 == 0) {
                screen->_00ac = 6;
                setItemButtons();
                if (screen->_00d0_8_7 == 1) {
                    fn_8005A438(10);
                    playAnimation(9, 0);
                } else {
                    fn_8005A438(14);
                    playAnimation(9, 4);
                }
            }
            break;
        // 8 and 9 go back to the groups.
        case 8:
            if (getAnimationState(8) == ANIMATION_DONE) {
                setShown(7, TRUE);
                setShown(8, FALSE);
                setShown(9, FALSE);
                setShown(10, FALSE);
                playAnimation(7, 20, 2);
                screen->_00ac = 9;
            }
            break;
        case 9:
            if (getAnimationState(7) == ANIMATION_DONE) {
                fn_800598F8(0, 0);
                fn_800599C8(1, 17, 0, 0, 0, 0);
                fn_800599C8(10, 0, 0, 11, 13, 0);
                fn_800599C8(11, 0, 10, 12, 14, 0);
                fn_800599C8(12, 0, 11, 0, 15, 0);
                fn_800599C8(13, 10, 0, 14, 16, 0);
                fn_800599C8(14, 11, 13, 15, 17, 0);
                fn_800599C8(15, 12, 14, 0, 1, 0);
                fn_800599C8(16, 13, 0, 17, 1, 0);
                fn_800599C8(17, 14, 16, 0, 1, 0);
                screen->_00ac = 3;
            }
            break;
        // The gender.
        case 12:
            if (result & INPUT_PRESSED) {
                if (input == 1 || input == INPUT_BACK) {
                    if (screen->_2748[UNK_8047DAE0_SEARCH_GENDER] != 0) {
                        screen->_2748[UNK_8047DAE0_SEARCH_GENDER] = 0;
                        screen->_00ac = 15;
                        lbl_8063EF28 = VideoAccess::getTime();
                        lbl_8063EF32 = screen->_00d0_13_11;
                    } else {
                        isDone = TRUE;
                    }
                    fn_8005A4CC(2);
                    playAnimation(7, 22);
                } else if (input >= 10 && input <= 13) {
                    playAnimation(7, chosen[input - 10]);
                    u16 list = getNextList(screen);
                    if (input != 13) {
                        u16 gender = genders[input - 10];
                        for (i = 0, count = 0; i < screen->_2736[screen->_00d0_13_11]; i++) {
                            index = screen->_00d2[screen->_00d0_13_11][i];
                            BoxPokemon *boxMon = getPokemon(save, index);
                            if (BoxPokemon_GetValue(boxMon, MON_DATA_SPECIES, NULL) == SPECIES_NIDORAN_F) {
                                if (gender == GENDER_FEMALE) {
                                    addFound(screen, list, count, index);
                                }
                            } else if (BoxPokemon_GetValue(boxMon, MON_DATA_SPECIES, NULL) == SPECIES_NIDORAN_M) {
                                if (gender == GENDER_MALE) {
                                    addFound(screen, list, count, index);
                                }
                            } else if (fn_80056A5C(boxMon) == gender) {
                                addFound(screen, list, count, index);
                            }
                        }
                    } else {
                        for (i = 0, count = 0; i < screen->_2736[screen->_00d0_13_11]; i++) {
                            index = screen->_00d2[screen->_00d0_13_11][i];
                            addFound(screen, list, count, index);
                        }
                    }
                    fn_8005A4CC(1);
                    screen->_2736[list] = count;
                    screen->_2748[UNK_8047DAE0_SEARCH_GENDER] = input;
                    lbl_8063EF28 = VideoAccess::getTime();
                    lbl_8063EF32 = list;
                    screen->_00ac = 15;
                }
            } else if (input == 1) {
                playAnimation(7, 21);
            } else if (input >= 10 && input <= 13) {
                playAnimation(7, hovered[input - 10]);
            }
            break;
        // The markings.
        case 13:
            if (result & INPUT_PRESSED) {
                if (input == 1 || input == INPUT_BACK) {
                    if (screen->_2748[UNK_8047DAE0_SEARCH_MARKINGS] != 0) {
                        screen->_2748[UNK_8047DAE0_SEARCH_MARKINGS] = 0;
                        screen->_00ac = 15;
                        lbl_8063EF28 = VideoAccess::getTime();
                        lbl_8063EF32 = screen->_00d0_13_11;
                    } else {
                        isDone = TRUE;
                    }
                    fn_8005A4CC(2);
                    playAnimation(7, 22);
                } else if (input >= 10 && input <= 16) {
                    playAnimation(7, chosen[input - 10]);
                    u16 list = getNextList(screen);
                    if (input != 16) {
                        u16 marking = markings[input - 10];
                        for (i = 0, count = 0; i < screen->_2736[screen->_00d0_13_11]; i++) {
                            index = screen->_00d2[screen->_00d0_13_11][i];
                            BoxPokemon *boxMon = getPokemon(save, index);
                            if (BoxPokemon_GetValue(boxMon, MON_DATA_MARKINGS, NULL) & marking) {
                                addFound(screen, list, count, index);
                            }
                        }
                    } else {
                        for (i = 0, count = 0; i < screen->_2736[screen->_00d0_13_11]; i++) {
                            index = screen->_00d2[screen->_00d0_13_11][i];
                            addFound(screen, list, count, index);
                        }
                    }
                    fn_8005A4CC(1);
                    screen->_2736[list] = count;
                    screen->_2748[UNK_8047DAE0_SEARCH_MARKINGS] = input;
                    lbl_8063EF28 = VideoAccess::getTime();
                    lbl_8063EF32 = list;
                    screen->_00ac = 15;
                }
            } else if (input == 1) {
                playAnimation(7, 21);
            } else if (input >= 10 && input <= 16) {
                playAnimation(7, hovered[input - 10]);
            }
            break;
        // The type.
        case 14:
            if (result & INPUT_PRESSED) {
                if (input == 1 || input == INPUT_BACK) {
                    if (screen->_2748[UNK_8047DAE0_SEARCH_TYPE] != 0) {
                        screen->_2748[UNK_8047DAE0_SEARCH_TYPE] = 0;
                        screen->_00ac = 15;
                        lbl_8063EF28 = VideoAccess::getTime();
                        lbl_8063EF32 = screen->_00d0_13_11;
                    } else {
                        isDone = TRUE;
                    }
                    fn_8005A4CC(2);
                    playAnimation(12, 40);
                } else if (input >= 10 && input <= 27) {
                    playAnimation(12, typeChosen[input - 10]);
                    u16 list = getNextList(screen);
                    if (input != 27) {
                        for (i = 0, count = 0; i < screen->_2736[screen->_00d0_13_11]; i++) {
                            index = screen->_00d2[screen->_00d0_13_11][i];
                            BoxPokemon *boxMon = getPokemon(save, index);
                            if (!BoxPokemon_GetValue(boxMon, MON_DATA_CHECKSUM_FAILED, NULL)) {
                                int first = lbl_8041BFE0[fn_80056F68(boxMon, 0)];
                                int second = lbl_8041BFE0[fn_80056F68(boxMon, 1)];
                                int chosenType = lbl_8041BFE0[lbl_80417570[(u16)(input - 10)]];
                                if (chosenType == first) {
                                    addFound(screen, list, count, index);
                                } else if (first != second && chosenType == second) {
                                    addFound(screen, list, count, index);
                                }
                            }
                        }
                    } else {
                        for (i = 0, count = 0; i < screen->_2736[screen->_00d0_13_11]; i++) {
                            index = screen->_00d2[screen->_00d0_13_11][i];
                            addFound(screen, list, count, index);
                        }
                    }
                    fn_8005A4CC(1);
                    screen->_2736[list] = count;
                    screen->_2748[UNK_8047DAE0_SEARCH_TYPE] = input;
                    lbl_8063EF28 = VideoAccess::getTime();
                    lbl_8063EF32 = list;
                    screen->_00ac = 15;
                }
            } else if (input == 1) {
                playAnimation(12, 39);
            } else if (input >= 10 && input <= 27) {
                playAnimation(12, typeHovered[input - 10]);
            }
            break;
        // The result stays for half a second.
        case 15:
            if (VideoAccess::getTime() - lbl_8063EF28 >= 0.5) {
                isDone = TRUE;
                screen->_00d0_13_11 = lbl_8063EF32;
            }
            break;
    }
    if (isDone) {
        screen->_00aa = 14;
        screen->_00d0_10_9 = 1;
        switch (screen->_00a8) {
            case UNK_8047DAE0_SEARCH_SPECIES:
            case UNK_8047DAE0_SEARCH_NICKNAME:
                screen->_0098 = 0;
                setShown(2, TRUE);
                setShown(3, TRUE);
                setShown(11, TRUE);
                playAnimation(11, 5);
                playAnimation(2, 17);
                playAnimation(3, 17);
                break;
            default: screen->_0098 = VideoAccess::getTime(); break;
        }
        completeSearches16(screen, screen->_00d0_13_11);
        fn_800F7A70(screen->_00d0_15_14);
        screen->_00ce_15_10 = 0;
    }
}

// TODO Hides the layouts of the choices of a search.
void fn_800F684C() {
    switch (lbl_8047DAE0._00a8) {
        case UNK_8047DAE0_SEARCH_SPECIES:
        case UNK_8047DAE0_SEARCH_NICKNAME: break;
        case UNK_8047DAE0_SEARCH_HELD_ITEM:
            setShown(8, FALSE);
            setShown(9, FALSE);
            setShown(10, FALSE);
        case UNK_8047DAE0_SEARCH_LEVEL:
        case UNK_8047DAE0_SEARCH_GENDER:
        case UNK_8047DAE0_SEARCH_MARKINGS: setShown(7, FALSE); break;
        case UNK_8047DAE0_SEARCH_TYPE:     setShown(12, FALSE); break;
    }
}

// TODO Whether the nickname of a Pokemon, or the name of its species, starts with a character.
BOOL fn_800F6918(u32 character, BoxPokemon *boxMon, BOOL isNickname) {
    u16 nickname[12];
    u16 text[12];
    if (!fn_80056BD4(boxMon)) {
        return FALSE;
    }
    if (fn_80056E2C(boxMon)) {
        return FALSE;
    }
    if (isNickname) {
        if (BoxPokemon_GetValue(boxMon, MON_DATA_HAS_NICKNAME, NULL)) {
            BoxPokemon_GetValue(boxMon, MON_DATA_NICKNAME, nickname);
            // Presumably turns the full-width characters into the normal ones that the text entry gives.
            if (nickname[0] >= 0xA2 && nickname[0] <= 0xDF) {
                nickname[0] += 0x7F;
            }
            if (nickname[0] == 1) {
                nickname[0] = 0x1DE;
            }
            fn_80177080(text, nickname, MON_NAME_LEN + 1);
        } else {
            return FALSE;
        }
    } else {
        fn_802503D8(lbl_8063CE34.speciesData.fn_80391F94(BoxPokemon_GetValue(boxMon, MON_DATA_SPECIES, NULL)), text);
    }
    if (character != text[0]) {
        return FALSE;
    }
    return TRUE;
}

// TODO Finds the six Pokemon of a team in the party and in the boxes, and copies them into the team.
void fn_800F6A4C(u8 teamIndex, Unk80058EA0 *) {
    Unk8015F6E0 *save;
    s32 i;
    Unk80058EA0_1FC *member;
    Unk8047DAE0 *screen;
    u32 species;
    u32 slot;
    save = fn_8015F6E0();
    screen = &lbl_8047DAE0;
    for (slot = 0; slot < MAX_PARTY_SIZE; slot++) {
        member = fn_800E5DEC(slot, teamIndex);
        if (!member->_8a_7) {
            continue;
        }
        // First the place where the Pokemon was. A Nincada may have become two Pokemon.
        if (BoxPokemon_GetValue(member->boxMon(), MON_DATA_SPECIES, NULL) == SPECIES_NINCADA) {
            if (member->_88 == 0 && member->_89 >= 0) {
                if (fn_800F72F0(member->boxMon(), getPartyPokemon(save, member->_89))) {
                    member->_00 = save->_000cc[member->_89]._00;
                    screen->_00d0_6_1 |= 1 << member->_89;
                    continue;
                }
                species = SPECIES_NINJASK;
                BoxPokemon_SetValue(member->boxMon(), MON_DATA_SPECIES, &species);
                if (fn_800F72F0(member->boxMon(), getPartyPokemon(save, member->_89))) {
                    member->_00 = save->_000cc[member->_89]._00;
                    screen->_00d0_6_1 |= 1 << member->_89;
                    continue;
                }
                species = SPECIES_SHEDINJA;
                BoxPokemon_SetValue(member->boxMon(), MON_DATA_SPECIES, &species);
                if (fn_800F72F0(member->boxMon(), getPartyPokemon(save, member->_89))) {
                    member->_00 = save->_000cc[member->_89]._00;
                    screen->_00d0_6_1 |= 1 << member->_89;
                    continue;
                }
                species = SPECIES_NINCADA;
                BoxPokemon_SetValue(member->boxMon(), MON_DATA_SPECIES, &species);
            } else if (member->_88 > 0 && member->_89 >= 0) {
                s16 index = member->_89 + (member->_88 - 1) * MAX_MONS_PER_BOX;
                BoxPokemon *boxMon = save->_005f8[index].boxMon();
                if (fn_800F72F0(member->boxMon(), boxMon)) {
                    member->_00 = save->_005f8[index];
                    screen->_27a8[index >> 3] |= 1 << (index & 7);
                    continue;
                }
                species = SPECIES_NINJASK;
                BoxPokemon_SetValue(member->boxMon(), MON_DATA_SPECIES, &species);
                if (fn_800F72F0(member->boxMon(), boxMon)) {
                    member->_00 = save->_005f8[index];
                    screen->_27a8[index >> 3] |= 1 << (index & 7);
                    continue;
                }
                species = SPECIES_SHEDINJA;
                BoxPokemon_SetValue(member->boxMon(), MON_DATA_SPECIES, &species);
                if (fn_800F72F0(member->boxMon(), boxMon)) {
                    member->_00 = save->_005f8[index];
                    screen->_27a8[index >> 3] |= 1 << (index & 7);
                    continue;
                }
                species = SPECIES_NINCADA;
                BoxPokemon_SetValue(member->boxMon(), MON_DATA_SPECIES, &species);
            }
        } else if (member->_88 == 0 && member->_89 >= 0) {
            if (fn_800F72F0(member->boxMon(), getPartyPokemon(save, member->_89))) {
                member->_00 = save->_000cc[member->_89]._00;
                screen->_00d0_6_1 |= 1 << member->_89;
                continue;
            }
        } else if (member->_88 > 0 && member->_89 >= 0) {
            s16 index = member->_89 + (member->_88 - 1) * MAX_MONS_PER_BOX;
            BoxPokemon *boxMon = save->_005f8[index].boxMon();
            if (fn_800F72F0(member->boxMon(), boxMon)) {
                member->_00 = save->_005f8[index];
                screen->_27a8[index >> 3] |= 1 << (index & 7);
                continue;
            }
        }
        // Then every place.
        member->_88 = -1;
        member->_89 = -1;
        if (BoxPokemon_GetValue(member->boxMon(), MON_DATA_SPECIES, NULL) == SPECIES_NINCADA) {
            for (species = SPECIES_NINCADA; species <= SPECIES_SHEDINJA; species++) {
                BoxPokemon_SetValue(member->boxMon(), MON_DATA_SPECIES, &species);
                for (i = 0; i < MAX_PARTY_SIZE; i++) {
                    if (!((screen->_00d0_6_1 >> (s16)i) & 1) &&
                        fn_800F72F0(member->boxMon(), Pokemon_GetBoxPokemon(save->_000cc[i].mon()))) {
                        member->_00 = save->_000cc[(s16)i]._00;
                        member->_88 = 0;
                        member->_89 = i;
                        screen->_00d0_6_1 |= 1 << (s16)i;
                        break;
                    }
                }
                if (member->_88 != -1) {
                    // This goes on with the next species, although the Pokemon was found: a Nincada found in the party
                    // ends as a Shedinja in the team.
                    continue;
                }
                for (i = 0; i < UNK_8047DAE0_MAX_BOX_POKEMON; i++) {
                    if (!((screen->_27a8[(s16)i >> 3] >> ((s16)i & 7)) & 1) &&
                        fn_800F72F0(member->boxMon(), save->_005f8[i].boxMon())) {
                        member->_00 = save->_005f8[(s16)i];
                        member->_88 = (s16)i / MAX_MONS_PER_BOX + 1;
                        member->_89 = (s16)i % MAX_MONS_PER_BOX;
                        screen->_27a8[(s16)i >> 3] |= 1 << ((s16)i & 7);
                        break;
                    }
                }
                if (member->_88 != -1) {
                    break;
                }
            }
            if (member->_88 == -1) {
                species = SPECIES_NINCADA;
                BoxPokemon_SetValue(member->boxMon(), MON_DATA_SPECIES, &species);
            }
        } else {
            for (i = 0; i < MAX_PARTY_SIZE; i++) {
                if (!((screen->_00d0_6_1 >> (s16)i) & 1) &&
                    fn_800F72F0(member->boxMon(), Pokemon_GetBoxPokemon(save->_000cc[i].mon()))) {
                    member->_00 = save->_000cc[(s16)i]._00;
                    member->_88 = 0;
                    member->_89 = i;
                    screen->_00d0_6_1 |= 1 << (s16)i;
                    break;
                }
            }
            if (member->_88 != -1) {
                continue;
            }
            for (i = 0; i < UNK_8047DAE0_MAX_BOX_POKEMON; i++) {
                if (!((screen->_27a8[(s16)i >> 3] >> ((s16)i & 7)) & 1) &&
                    fn_800F72F0(member->boxMon(), save->_005f8[i].boxMon())) {
                    member->_00 = save->_005f8[(s16)i];
                    member->_88 = (s16)i / MAX_MONS_PER_BOX + 1;
                    member->_89 = (s16)i % MAX_MONS_PER_BOX;
                    screen->_27a8[(s16)i >> 3] |= 1 << ((s16)i & 7);
                    break;
                }
            }
        }
        if (member->_88 == -1 && !fn_80056BD4(member->boxMon())) {
            member->_8a_7 = 0;
        }
    }
}

// TODO Whether a Pokemon of the party or of a box is the one that a team keeps, or one that it evolved into.
BOOL fn_800F72F0(BoxPokemon *teamMon, BoxPokemon *boxMon) {
    u32 i;
    u32 j;
    u16 teamSpecies;
    u16 boxSpecies;
    u16 evolution;
    if (!fn_80056BD4(teamMon)) {
        return FALSE;
    }
    if (!fn_80056BD4(boxMon)) {
        return FALSE;
    }
    if (BoxPokemon_GetValue(teamMon, MON_DATA_PERSONALITY, NULL) !=
        BoxPokemon_GetValue(boxMon, MON_DATA_PERSONALITY, NULL)) {
        return FALSE;
    }
    if (BoxPokemon_GetValue(teamMon, MON_DATA_OT_ID, NULL) != BoxPokemon_GetValue(boxMon, MON_DATA_OT_ID, NULL)) {
        return FALSE;
    }
    if (BoxPokemon_GetValue(teamMon, MON_DATA_LANGUAGE, NULL) != BoxPokemon_GetValue(boxMon, MON_DATA_LANGUAGE, NULL)) {
        return FALSE;
    }
    if (BoxPokemon_GetValue(teamMon, MON_DATA_MET_GAME, NULL) != BoxPokemon_GetValue(boxMon, MON_DATA_MET_GAME, NULL)) {
        return FALSE;
    }
    if (BoxPokemon_GetValue(teamMon, MON_DATA_EGG_YEAR, NULL) != BoxPokemon_GetValue(boxMon, MON_DATA_EGG_YEAR, NULL)) {
        return FALSE;
    }
    if (BoxPokemon_GetValue(teamMon, MON_DATA_EGG_MONTH, NULL) !=
        BoxPokemon_GetValue(boxMon, MON_DATA_EGG_MONTH, NULL)) {
        return FALSE;
    }
    if (BoxPokemon_GetValue(teamMon, MON_DATA_EGG_DAY, NULL) != BoxPokemon_GetValue(boxMon, MON_DATA_EGG_DAY, NULL)) {
        return FALSE;
    }
    if (BoxPokemon_GetValue(teamMon, MON_DATA_EGG_LOCATION, NULL) !=
        BoxPokemon_GetValue(boxMon, MON_DATA_EGG_LOCATION, NULL)) {
        return FALSE;
    }
    if (BoxPokemon_GetValue(teamMon, MON_DATA_POKEBALL, NULL) != BoxPokemon_GetValue(boxMon, MON_DATA_POKEBALL, NULL)) {
        return FALSE;
    }
    if (BoxPokemon_GetValue(teamMon, MON_DATA_MET_YEAR, NULL) != BoxPokemon_GetValue(boxMon, MON_DATA_MET_YEAR, NULL)) {
        return FALSE;
    }
    if (BoxPokemon_GetValue(teamMon, MON_DATA_MET_MONTH, NULL) !=
        BoxPokemon_GetValue(boxMon, MON_DATA_MET_MONTH, NULL)) {
        return FALSE;
    }
    if (BoxPokemon_GetValue(teamMon, MON_DATA_MET_DAY, NULL) != BoxPokemon_GetValue(boxMon, MON_DATA_MET_DAY, NULL)) {
        return FALSE;
    }
    if (BoxPokemon_GetValue(teamMon, MON_DATA_MET_LOCATION, NULL) !=
        BoxPokemon_GetValue(boxMon, MON_DATA_MET_LOCATION, NULL)) {
        return FALSE;
    }
    if (BoxPokemon_GetValue(teamMon, MON_DATA_HP_IV, NULL) != BoxPokemon_GetValue(boxMon, MON_DATA_HP_IV, NULL)) {
        return FALSE;
    }
    if (BoxPokemon_GetValue(teamMon, MON_DATA_ATK_IV, NULL) != BoxPokemon_GetValue(boxMon, MON_DATA_ATK_IV, NULL)) {
        return FALSE;
    }
    if (BoxPokemon_GetValue(teamMon, MON_DATA_DEF_IV, NULL) != BoxPokemon_GetValue(boxMon, MON_DATA_DEF_IV, NULL)) {
        return FALSE;
    }
    if (BoxPokemon_GetValue(teamMon, MON_DATA_SPEED_IV, NULL) != BoxPokemon_GetValue(boxMon, MON_DATA_SPEED_IV, NULL)) {
        return FALSE;
    }
    if (BoxPokemon_GetValue(teamMon, MON_DATA_SPATK_IV, NULL) != BoxPokemon_GetValue(boxMon, MON_DATA_SPATK_IV, NULL)) {
        return FALSE;
    }
    if (BoxPokemon_GetValue(teamMon, MON_DATA_SPDEF_IV, NULL) != BoxPokemon_GetValue(boxMon, MON_DATA_SPDEF_IV, NULL)) {
        return FALSE;
    }
    teamSpecies = BoxPokemon_GetValue(teamMon, MON_DATA_SPECIES, NULL);
    boxSpecies = BoxPokemon_GetValue(boxMon, MON_DATA_SPECIES, NULL);
    if (teamSpecies == SPECIES_NINCADA) {
        if (teamSpecies != boxSpecies) {
            return FALSE;
        }
    } else if (teamSpecies != boxSpecies) {
        for (i = 0; i < 7; i++) {
            evolution = lbl_8063CE34._14.fn_8039229C(teamSpecies, (u16)i);
            if (boxSpecies == evolution) {
                break;
            }
            if (evolution != 0) {
                for (j = 0; j < 5; j++) {
                    if (boxSpecies == lbl_8063CE34._14.fn_8039229C(evolution, (u16)j)) {
                        break;
                    }
                }
                if ((u16)j != 5) {
                    break;
                }
            }
        }
        if ((u16)i == 7) {
            return FALSE;
        }
    }
    if (teamSpecies == SPECIES_BURMY) {
        if (BoxPokemon_GetValue(teamMon, MON_DATA_MET_TERRAIN, NULL) !=
            BoxPokemon_GetValue(boxMon, MON_DATA_MET_TERRAIN, NULL)) {
            return FALSE;
        }
    } else if (teamSpecies == SPECIES_ARCEUS) {
        if (BoxPokemon_GetValue(teamMon, MON_DATA_FORM, NULL) > 18) {
            return FALSE;
        }
    } else if (teamSpecies != SPECIES_DEOXYS) {
        if (BoxPokemon_GetValue(teamMon, MON_DATA_FORM, NULL) != BoxPokemon_GetValue(boxMon, MON_DATA_FORM, NULL)) {
            return FALSE;
        }
    }
    return TRUE;
}

// TODO 0: the bits of the party members; 1: whether no party member can be used.
u16 fn_800F78A4(u32 arg0) {
    Unk8015F6E0 *save = fn_8015F6E0();
    switch (arg0) {
        case 0: return lbl_8047DAE0._00d0_6_1;
        case 1:
            for (u32 i = 0; i < MAX_PARTY_SIZE; i++) {
                Pokemon *mon = save->_000cc[(u8)i].mon();
                if (fn_80056C4C(mon) && !fn_80056E2C(Pokemon_GetBoxPokemon(mon))) {
                    return FALSE;
                }
            }
            return TRUE;
    }
    return 0xFFFF;
}

// TODO Changes the bits of the Pokemon: 0 sets those of the party, 2 clears all, 3 and 4 set and clear the one of a
// Pokemon of the boxes, 5 and 6 the one of a party member.
void fn_800F796C(u32 arg0, u32 arg1) {
    switch (arg0) {
        case 0: lbl_8047DAE0._00d0_6_1 = arg1; break;
        case 1: break;
        case 2:
            lbl_8047DAE0._00d0_6_1 = 0;
            memset(lbl_8047DAE0._27a8, 0, sizeof(lbl_8047DAE0._27a8));
            break;
        case 3: lbl_8047DAE0._27a8[(u16)arg1 >> 3] |= 1 << (arg1 & 7); break;
        case 4: lbl_8047DAE0._27a8[(u16)arg1 >> 3] &= ~(1 << (arg1 & 7)); break;
        case 5: lbl_8047DAE0._00d0_6_1 |= 1 << arg1; break;
        case 6: lbl_8047DAE0._00d0_6_1 &= ~(1 << arg1); break;
    }
}

// The first and last Pokemon of a list that fn_800F7A70 builds, or -1; next links the others.
// size: 0x4
struct Unk800F7A70 {
    /* 0x0 */ s16 first;
    /* 0x2 */ s16 last;
};

// TODO Makes the shown list from the current list of _00d2, sorted by level or by type.
void fn_800F7A70(s32 order) {
    s16 index;
    Unk800F7A70 lists[MAX_POKEMON_LEVEL + 1];
    s16 next[UNK_8047DAE0_MAX_POKEMON];
    BOOL hasType;
    s32 i;
    s32 level;
    s32 type;
    s32 position;
    u16 count;
    Unk8047DAE0 *screen = &lbl_8047DAE0;
    Unk8015F6E0 *save = fn_8015F6E0();
    BoxPokemon *boxMon;
    memset(lists, -1, sizeof(lists));
    memset(next, -1, sizeof(next));
    count = screen->_2736[screen->_00d0_13_11];
    if (order == UNK_8047DAE0_ORDER_NONE) {
        for (i = 0; i < count; i++) {
            screen->_22f2[i] = screen->_00d2[screen->_00d0_13_11][i];
        }
    } else if (order <= UNK_8047DAE0_ORDER_LEVEL_RISING) {
        for (i = 0; i < count; i++) {
            index = screen->_00d2[screen->_00d0_13_11][i];
            if (index >= 0 && index < MAX_PARTY_SIZE) {
                boxMon = getPartyPokemon(save, index);
            } else {
                boxMon = save->_005f8[index - MAX_PARTY_SIZE].boxMon();
            }
            if (fn_80056BD4(boxMon)) {
                level = BoxPokemon_GetValue(boxMon, MON_DATA_LEVEL, NULL);
                if (lists[level].first == -1) {
                    lists[level].first = lists[level].last = index;
                    next[lists[level].last] = -1;
                } else {
                    next[lists[level].last] = index;
                    lists[level].last = index;
                    next[index] = -1;
                }
            }
        }
        if (order == UNK_8047DAE0_ORDER_LEVEL_FALLING) {
            for (level = MAX_POKEMON_LEVEL, position = 0; level >= 1; level--) {
                if (lists[level].first != -1) {
                    screen->_22f2[position] = lists[level].first;
                    position++;
                    s32 other = next[lists[level].first];
                    while (TRUE) {
                        if (other == -1) {
                            break;
                        }
                        screen->_22f2[position] = other;
                        position++;
                        other = next[other];
                    }
                }
            }
        } else {
            for (level = 1, position = 0; level <= MAX_POKEMON_LEVEL; level++) {
                if (lists[level].first != -1) {
                    screen->_22f2[position] = lists[level].first;
                    position++;
                    s32 other = next[lists[level].first];
                    while (TRUE) {
                        if (other == -1) {
                            break;
                        }
                        screen->_22f2[position] = other;
                        position++;
                        other = next[other];
                    }
                }
            }
        }
    } else if (order == UNK_8047DAE0_ORDER_TYPE) {
        for (i = 0, hasType = FALSE; i < screen->_00d0_13_11; i++) {
            if (screen->_2756[i] == UNK_8047DAE0_SEARCH_TYPE) {
                hasType = TRUE;
                // The original reads past the table when the choice is any type (27).
                type = lbl_80417570[screen->_2748[UNK_8047DAE0_SEARCH_TYPE] - 10];
                break;
            }
        }
        for (i = 0; i < count; i++) {
            index = screen->_00d2[screen->_00d0_13_11][i];
            if (index >= 0 && index < MAX_PARTY_SIZE) {
                boxMon = getPartyPokemon(save, index);
            } else {
                boxMon = save->_005f8[index - MAX_PARTY_SIZE].boxMon();
            }
            if (fn_80056BD4(boxMon)) {
                s32 key;
                if (hasType) {
                    key = fn_80056F68(boxMon, 0);
                    if (key == type) {
                        key = fn_80056F68(boxMon, 1);
                    }
                } else {
                    key = fn_80056F68(boxMon, 0);
                }
                if (lists[key].first == -1) {
                    lists[key].first = lists[key].last = index;
                    next[lists[key].last] = -1;
                } else {
                    next[lists[key].last] = index;
                    lists[key].last = index;
                    next[index] = -1;
                }
            }
        }
        for (i = 0, position = 0; i < ARRAY_LENGTH(lbl_80417570); i++) {
            if (lists[lbl_80417570[i]].first != -1) {
                screen->_22f2[position] = lists[lbl_80417570[i]].first;
                position++;
                s32 other = next[lists[lbl_80417570[i]].first];
                while (TRUE) {
                    if (other == -1) {
                        break;
                    }
                    screen->_22f2[position] = other;
                    position++;
                    other = next[other];
                }
            }
        }
    }
}

// TODO Copies a file of the cache into gUnkHeap1.
void *fn_800F8094(u32 fsysId, u32 fileId) {
    u32 size = GScache::getCachedFileSize(fsysId, fileId);
    void *copy = GSmem::allocFromHeap(gUnkHeap1, OSRoundUp32B(size));
    memcpy(copy, GScache::getCachedFile(fsysId, fileId), size);
    return copy;
}

// TODO Frees a file that fn_800F8094 copied.
void fn_800F8114(void *file) {
    GSmem::freeToHeap(gUnkHeap1, file);
}

// TODO Number of Pokemon in the party (0) or in a box (1 to 18), or in both the party and the boxes.
u16 fn_800F8120(s32 box) {
    u16 count = 0;
    Unk8015F6E0 *save = fn_8015F6E0();
    u32 i;
    if (box == 0) {
        for (i = 0; i < MAX_PARTY_SIZE; i++) {
            if (fn_80056C4C(save->_000cc[(u16)i].mon())) {
                count++;
            }
        }
    } else if (box >= 1 && box <= MAX_PC_BOXES) {
        for (i = 0; i < MAX_MONS_PER_BOX; i++) {
            if (fn_80056BD4(save->_005f8[(u16)i + (box - 1) * MAX_MONS_PER_BOX].boxMon())) {
                count++;
            }
        }
    } else {
        for (i = 0, count = 0; i < MAX_PARTY_SIZE; i++) {
            if (fn_80056C4C(save->_000cc[(u16)i].mon())) {
                count++;
            }
        }
        for (i = 0; i < UNK_8047DAE0_MAX_BOX_POKEMON; i++) {
            if (fn_80056BD4(save->_005f8[(u16)i].boxMon())) {
                count++;
            }
        }
    }
    return count;
}

// TODO Finds which items the Pokemon hold, for the search by held item.
void fn_800F8270() {
    Unk8015F6E0 *save = fn_8015F6E0();
    Unk8047DAE0 *screen = &lbl_8047DAE0;
    switch (screen->_00a8) {
        case UNK_8047DAE0_SEARCH_HELD_ITEM: break;
        default:                            return;
    }
    memset(screen->_275d, 0, sizeof(screen->_275d));
    screen->_2793 = 0;
    s32 i;
    for (i = 0; i < MAX_PARTY_SIZE; i++) {
        BoxPokemon *boxMon = Pokemon_GetBoxPokemon(save->_000cc[i].mon());
        if (fn_80056BD4(boxMon) && !fn_80056E2C(boxMon)) {
            s32 item = BoxPokemon_GetValue(boxMon, MON_DATA_HELD_ITEM, NULL);
            if (item >= 1 && item <= 427) {
                screen->_275d[item >> 3] |= 1 << (item & 7);
            } else if (item == 0) {
                screen->_2793 = 1 << 6;
            }
        }
    }
    for (i = 0; i < UNK_8047DAE0_MAX_BOX_POKEMON; i++) {
        BoxPokemon *boxMon = save->_005f8[i].boxMon();
        if (fn_80056BD4(boxMon) && !fn_80056E2C(boxMon)) {
            s32 item = BoxPokemon_GetValue(boxMon, MON_DATA_HELD_ITEM, NULL);
            if (item >= 1 && item <= 427) {
                screen->_275d[item >> 3] |= 1 << (item & 7);
            } else if (item == 0) {
                screen->_2793 = 1 << 6;
            }
        }
    }
    // The same groups of items as in the state 3 of fn_800F3E9C.
    for (i = 68; i <= 111; i++) {
        if ((screen->_275d[i >> 3] >> (i & 7)) & 1) {
            screen->_2793 |= 1 << 0;
            break;
        }
    }
    if (!(screen->_2793 & 1)) {
        for (i = 135; i <= 148; i++) {
            if ((screen->_275d[i >> 3] >> (i & 7)) & 1) {
                screen->_2793 |= 1 << 0;
                break;
            }
        }
    }
    if (!(screen->_2793 & 1)) {
        for (i = 213; i <= 327; i++) {
            if ((screen->_275d[i >> 3] >> (i & 7)) & 1) {
                screen->_2793 |= 1 << 0;
                break;
            }
        }
    }
    for (i = 17; i <= 54; i++) {
        if ((screen->_275d[i >> 3] >> (i & 7)) & 1) {
            screen->_2793 |= 1 << 1;
            break;
        }
    }
    for (i = 1; i <= 16; i++) {
        if ((screen->_275d[i >> 3] >> (i & 7)) & 1) {
            screen->_2793 |= 1 << 2;
            break;
        }
    }
    for (i = 328; i <= 427; i++) {
        if ((screen->_275d[i >> 3] >> (i & 7)) & 1) {
            screen->_2793 |= 1 << 3;
            break;
        }
    }
    for (i = 149; i <= 212; i++) {
        if ((screen->_275d[i >> 3] >> (i & 7)) & 1) {
            screen->_2793 |= 1 << 4;
            break;
        }
    }
    for (i = 55; i <= 67; i++) {
        if ((screen->_275d[i >> 3] >> (i & 7)) & 1) {
            screen->_2793 |= 1 << 5;
            break;
        }
    }
}
