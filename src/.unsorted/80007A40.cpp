#include ".unsorted/80007A40.hpp"

#include <revolution/sc.h>

// Textures compressed with LZ, one for each language.
static const u8 lbl_803EEF80[] = {
#include ".unsorted/lbl_803EEF80.inc"
};
static const u8 lbl_803F1848[] = {
#include ".unsorted/lbl_803F1848.inc"
};
static const u8 lbl_803F3DF8[] = {
#include ".unsorted/lbl_803F3DF8.inc"
};
static const u8 lbl_803F6B94[] = {
#include ".unsorted/lbl_803F6B94.inc"
};
static const u8 lbl_803F9170[] = {
#include ".unsorted/lbl_803F9170.inc"
};

// TODO Name: the compressed texture that GSrender shows for DVD_ERROR_FATAL, in the language of the console
const void *fn_80007A40() {
    switch (SCGetLanguage()) {
        case SC_LANG_GERMAN:  return lbl_803F3DF8;
        case SC_LANG_FRENCH:  return lbl_803F1848;
        case SC_LANG_SPANISH: return lbl_803F9170;
        case SC_LANG_ITALIAN: return lbl_803F6B94;
        default:              return lbl_803EEF80;
    }
}
