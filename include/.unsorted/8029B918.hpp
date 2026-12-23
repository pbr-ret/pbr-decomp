#pragma once

#include <revolution/types.h>

#ifdef __cplusplus
extern "C" {
#endif

u32 THPAudioDecode(s16 *audioBuffer, u8 *audioFrame, s32 flag);

#ifdef __cplusplus
}
#endif
