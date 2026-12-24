#pragma once

#include <revolution/ax.h>
#include <revolution/types.h>

// The library is C code.
extern "C" {
u16 fn_80297944(s32 gain);
void fn_80297980();
void fn_80297A88(void *memory);
void fn_80297B98();
void fn_80297BAC(u32 mode);
void fn_80297BB4(AXVPB *voice,
                 u32 flags,
                 s32 voiceGain,
                 s32 auxAGain,
                 s32 auxBGain,
                 s32 auxCGain,
                 s32 pan,
                 s32 surroundPan,
                 s32 mainGain);
void MIXReleaseChannel(AXVPB *voice);
void fn_8029928C(AXVPB *voice, s32 voiceGain);
void fn_802992B0(AXVPB *voice, s32 mainGain);
void fn_802992D4();
void fn_8029A964(u32 index, AXVPB *voice);
void fn_8029ADA0(u32 index);
}
