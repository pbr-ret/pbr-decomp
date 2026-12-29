#include ".unsorted/800079C0.hpp"

#include <revolution/sc.h>

// Textures compressed with LZ, one for each language.
static const u8 lbl_803E6838[] = {
#include ".unsorted/lbl_803E6838.inc"
};
static const u8 lbl_803E8128[] = {
#include ".unsorted/lbl_803E8128.inc"
};
static const u8 lbl_803E9980[] = {
#include ".unsorted/lbl_803E9980.inc"
};
static const u8 lbl_803EB64C[] = {
#include ".unsorted/lbl_803EB64C.inc"
};
static const u8 lbl_803ED538[] = {
#include ".unsorted/lbl_803ED538.inc"
};

// TODO Name: the compressed texture that GSrender shows for DVD_ERROR_RETRY, in the language of the console
const void *fn_800079C0() {
    switch (SCGetLanguage()) {
        case SC_LANG_GERMAN:  return lbl_803E9980;
        case SC_LANG_FRENCH:  return lbl_803E8128;
        case SC_LANG_SPANISH: return lbl_803ED538;
        case SC_LANG_ITALIAN: return lbl_803EB64C;
        default:              return lbl_803E6838;
    }
}
