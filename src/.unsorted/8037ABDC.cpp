#include ".unsorted/8037ABDC.hpp"

#include <nw4r/snd.h>

#include "common.hpp"

namespace nw4r {
namespace snd {

int SoundPlayer::detail_GetOutputLine() const {
    return mOutputLineFlag;
}

bool SoundPlayer::detail_IsEnabledOutputLine() const {
    return mOutputLineFlagEnable;
}

} // namespace snd
} // namespace nw4r

extern "C" {

void fn_8037BE70(u8 *p, u16 v) {
    *(u16 *)(p + 0x26) = v;
}
}
