// Imported from koopthekoopa/wii-ipl (CC0), libs/RVL_SDK/src/si/SISamplingRate.c
#include ".unsorted/8027738C.hpp"

#include <private/si.h>

extern "C" {

// Static variable of SISamplingRate.c.
/* 0x8063FB70 */ extern u32 SamplingRate;

// TODO Same code as SIRefreshSamplingRate of SISamplingRate.c, whose object already defines that name.
void fn_8027738C() {
    SISetSamplingRate(SamplingRate);
}

} // extern "C"
