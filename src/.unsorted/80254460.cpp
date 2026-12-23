#include ".unsorted/80254460.hpp"

#include <nw4r/snd/snd_SoundArchive.h>

#include "common.hpp"

extern "C" {

extern u32 lbl_8063F908;

u32 fn_802544D0(void) {
    return lbl_8063F908;
}
s32 fn_80256520(void) {
    return 1;
}
}

#include "common.hpp"

extern "C" {

u32 fn_802558FC(nw4r::snd::SoundArchive **archive) {
    return (*archive)->GetSoundCount();
}
void fn_80256E34(u8 *p) {
    *(u32 *)(p + 0x0) = 0x0;
}
void fn_80256E80(u8 *p) {
    *(u32 *)(p + 0x0) = 0x0;
}
}
