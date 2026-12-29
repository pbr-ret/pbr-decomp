#include ".unsorted/80007940.hpp"

#include <revolution/sc.h>

// Textures compressed with LZ, one for each language.
static const u8 lbl_803E22E8[] = {
#include ".unsorted/lbl_803E22E8.inc"
};
static const u8 lbl_803E3328[] = {
#include ".unsorted/lbl_803E3328.inc"
};
static const u8 lbl_803E40E4[] = {
#include ".unsorted/lbl_803E40E4.inc"
};
static const u8 lbl_803E5098[] = {
#include ".unsorted/lbl_803E5098.inc"
};
static const u8 lbl_803E5C68[] = {
#include ".unsorted/lbl_803E5C68.inc"
};

// TODO Name: the compressed texture that GSrender shows while the cover is open, or without the right disc, in the
// language of the console
const void *fn_80007940() {
    switch (SCGetLanguage()) {
        case SC_LANG_GERMAN:  return lbl_803E40E4;
        case SC_LANG_FRENCH:  return lbl_803E3328;
        case SC_LANG_SPANISH: return lbl_803E5C68;
        case SC_LANG_ITALIAN: return lbl_803E5098;
        default:              return lbl_803E22E8;
    }
}
