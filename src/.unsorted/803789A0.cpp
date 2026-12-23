#include ".unsorted/803789A0.hpp"

#include <nw4r/snd/snd_SoundArchive.h>

#include "common.hpp"

// Only the member that fn_8037A8AC reads is known.
struct Unk8037A8AC {
    /* 0x00 */ u8 _unk00[0x10];
    /* 0x10 */ const nw4r::snd::SoundArchive *_10;
};

extern "C" {

void fn_80379B54(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);
void fn_80378CBC(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7);

u32 fn_8037A8AC(Unk8037A8AC *p, const char *label) {
    return p->_10->ConvertLabelStringToSoundId(label);
}
void fn_8037A914(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    fn_80379B54(a0 - 0xc, a1, a2, a3, a4, a5, a6, a7);
}
void fn_8037A91C(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    fn_80378CBC(a0 - 0xc, a1, a2, a3, a4, a5, a6, a7);
}
}
