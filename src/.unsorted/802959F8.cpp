// Imported from koopthekoopa/wii-ipl (CC0), libs/RVL_SDK/src/axfx/AXFXChorusExp.c; __InitParams divides by 256.0f
// Imported from koopthekoopa/wii-ipl (CC0), libs/RVL_SDK/src/axfx/AXFXLfoTable.c; unchanged
#include ".unsorted/802959F8.hpp"

#include <cmath>
#include <cstring>
#include <private/axfx.h>
#include <revolution/ax.h>
#include <revolution/axfx.h>
#include <revolution/os.h>

extern "C" {

static BOOL __AllocDelay(AXFX_CHORUS_EXP *chorus);
static BOOL __InitDelay(AXFX_CHORUS_EXP *chorus);
static void __FreeDelay(AXFX_CHORUS_EXP *chorus);
static BOOL __InitParams(AXFX_CHORUS_EXP *chorus);
static void __CalcLFO(s32 *lfoBuf, AXFX_CHORUS_EXP_LFO *lfo);

u32 AXFXChorusExpGetMemSize(const AXFX_CHORUS_EXP *chorus) {
    return 0x3200 * AXFX_STEREO_CHANNEL_MAX;
}

BOOL AXFXChorusExpInit(AXFX_CHORUS_EXP *chorus) {
    BOOL result;
    BOOL enabled;

    enabled = OSDisableInterrupts();

    chorus->active |= 1;

    result = __AllocDelay(chorus);
    if (result == FALSE) {
        AXFXChorusExpShutdown(chorus);
        OSRestoreInterrupts(enabled);
        return FALSE;
    }

    result = __InitDelay(chorus);
    if (result == FALSE) {
        AXFXChorusExpShutdown(chorus);
        OSRestoreInterrupts(enabled);
        return FALSE;
    }

    result = __InitParams(chorus);
    if (result == FALSE) {
        AXFXChorusExpShutdown(chorus);
        OSRestoreInterrupts(enabled);
        return FALSE;
    }

    chorus->active &= ~1;

    OSRestoreInterrupts(enabled);

    return TRUE;
}

BOOL AXFXChorusExpSettings(AXFX_CHORUS_EXP *chorus) {
    BOOL result;
    BOOL enabled = OSDisableInterrupts();

    chorus->active |= 1;

    AXFXChorusExpShutdown(chorus);
    result = AXFXChorusExpInit(chorus);
    if (!result) {
        AXFXChorusExpShutdown(chorus);
        OSRestoreInterrupts(enabled);
        return FALSE;
    }

    chorus->active |= 2;
    chorus->active &= ~1;

    OSRestoreInterrupts(enabled);

    return result;
}

void AXFXChorusExpShutdown(AXFX_CHORUS_EXP *reverb) {
    BOOL enabled = OSDisableInterrupts();

    reverb->active |= 1;

    __FreeDelay(reverb);

    OSRestoreInterrupts(enabled);
}

void AXFXChorusExpCallback(AXFX_BUFFERUPDATE *bus, AXFX_CHORUS_EXP *chorus) {
    u32 i;
    u32 j;
    u32 k;
    s32 lfoBuf[96];
    s32 *busParam[AXFX_STEREO_CHANNEL_MAX];
    s32 *busIn[AXFX_STEREO_CHANNEL_MAX];
    s32 *busOut[AXFX_STEREO_CHANNEL_MAX];
    s32 sp24;
    s32 outPos;
    s32 lastPos;
    u32 sp18;
    s32 sp14;
    u32 sp10;
    f32 *srcCoef;
    u32 srcCoefIndex;
    AXFX_CHORUS_EXP *pChorus;
    f32 var_f30;
    f32 var_f31;
    u32 histIndex;

    if (chorus->active != 0) {
        chorus->active &= ~2;
        return;
    }
    busParam[AX_STEREO_L] = bus->left;
    busParam[AX_STEREO_R] = bus->right;
    busParam[AX_STEREO_S] = bus->surround;
    if (chorus->busIn) {
        busIn[AX_STEREO_L] = chorus->busIn->left;
        busIn[AX_STEREO_R] = chorus->busIn->right;
        busIn[AX_STEREO_S] = chorus->busIn->surround;
    }
    if (chorus->busOut) {
        busOut[AX_STEREO_L] = chorus->busOut->left;
        busOut[AX_STEREO_R] = chorus->busOut->right;
        busOut[AX_STEREO_S] = chorus->busOut->surround;
    }
    pChorus = chorus;
    __CalcLFO(lfoBuf, &chorus->lfo);

    for (i = 0; i < 96; i++) {
        sp24 = lfoBuf[i];
        outPos = pChorus->delay.outPos + sp24;
        if (outPos >= (s32)pChorus->delay.sizeFP) {
            outPos -= pChorus->delay.sizeFP;
        } else if (outPos < 0) {
            outPos += pChorus->delay.sizeFP;
        }
        lastPos = outPos - pChorus->delay.lastPos;
        if (lastPos < 0) {
            lastPos += pChorus->delay.sizeFP;
        }
        sp18 = (lastPos & 0xFFFF0000) >> 0x10U;
        sp14 = lastPos & 0xFFFF;
        sp10 = pChorus->delay.lastPos >> 0x10U;
        histIndex = chorus->histIndex;
        while (sp18--) {
            chorus->history[AX_STEREO_L][histIndex] = pChorus->delay.line[AX_STEREO_L][sp10];
            chorus->history[AX_STEREO_R][histIndex] = pChorus->delay.line[AX_STEREO_R][sp10];
            chorus->history[AX_STEREO_S][histIndex++] = pChorus->delay.line[AX_STEREO_S][sp10++];
            histIndex &= 3;
            if (sp10 >= pChorus->delay.size) {
                sp10 = 0;
            }
        }
        srcCoefIndex = (u32)(sp14 & 0xFE00) >> 9;
        pChorus->delay.lastPos = outPos & 0xFFFF0000;
        srcCoef = __AXFXGetSrcCoef(srcCoefIndex);

        for (j = 0; j < AXFX_STEREO_CHANNEL_MAX; j++) {
            var_f31 = 0.0f;

            for (k = 0; k < 4; k++) {
                var_f31 += srcCoef[k] * chorus->history[j][histIndex++];
                histIndex &= 3;
            }
            if (chorus->busIn) {
                var_f30 = *busParam[j] + *busIn[j]++;
            } else {
                var_f30 = *busParam[j];
            }
            pChorus->delay.line[j][pChorus->delay.inPos] = var_f30 + (var_f31 * chorus->feedback);
            *busParam[j]++ = (var_f31 * chorus->outGain);
            if (chorus->busOut) {
                *busOut[j]++ = (var_f31 * chorus->sendGain);
            }
        }
        chorus->histIndex = histIndex;
        if (++pChorus->delay.inPos >= pChorus->delay.size) {
            pChorus->delay.inPos = 0;
        }
        if ((pChorus->delay.outPos += 0x10000) >= pChorus->delay.sizeFP) {
            pChorus->delay.outPos = 0;
        }
    }
}

static BOOL __AllocDelay(AXFX_CHORUS_EXP *chorus) {
    AXFX_CHORUS_EXP *pChorus = chorus;
    u32 i;

    pChorus->delay.size = 0xC80;
    for (i = 0; i < AXFX_STEREO_CHANNEL_MAX; i++) {
        pChorus->delay.line[i] = static_cast<f32 *>(__AXFXAlloc(pChorus->delay.size * 4));
        ASSERTMSGLINE(443, pChorus->delay.line[i], "Can't allocate the memory.");
        if (!pChorus->delay.line[i]) {
            return FALSE;
        }
    }
    return TRUE;
}

static BOOL __InitDelay(AXFX_CHORUS_EXP *chorus) {
    AXFX_CHORUS_EXP *pChorus = chorus;
    u32 i;

    for (i = 0; i < AXFX_STEREO_CHANNEL_MAX; i++) {
        ASSERTMSGLINE(469, pChorus->delay.line[i], "Buffer is not allocated.");
        if (!pChorus->delay.line[i]) {
            return FALSE;
        }
        memset(pChorus->delay.line[i], 0, pChorus->delay.size * 4);
    }

    pChorus->delay.inPos = 0;
    pChorus->delay.outPos = pChorus->delay.size - (u32)(32.0f * chorus->delayTime);
    pChorus->delay.outPos <<= 0x10;
    pChorus->delay.lastPos = pChorus->delay.outPos;
    pChorus->delay.sizeFP = pChorus->delay.size << 0x10;

    return TRUE;
}

static void __FreeDelay(AXFX_CHORUS_EXP *chorus) {
    u32 i;
    AXFX_CHORUS_EXP *pChorus;

    pChorus = chorus;

    for (i = 0; i < AXFX_STEREO_CHANNEL_MAX; i++) {
        if (pChorus->delay.line[i]) {
            __AXFXFree(pChorus->delay.line[i]);
        }
        pChorus->delay.line[i] = NULL;
    }
}

// TODO Does not match yet: __AXFXGetLfoSinTable is inlined here, because AXFXLfoTable.c is in the same unit (0x1D0
// bytes instead of 0x1F8).
static BOOL __InitParams(AXFX_CHORUS_EXP *chorus) {
    u32 i, j;

    f32 var_f28;
    f32 var_f30;
    f32 var_f29;
    f32 var_f31;

    ASSERTMSGLINE(767,
                  chorus->delayTime >= 0.1f && chorus->delayTime <= 50.0f,
                  "The value of specified parameter is out of range.");
    if (chorus->delayTime < 0.1f || chorus->delayTime > 50.0f) {
        return FALSE;
    }

    ASSERTMSGLINE(767,
                  chorus->depth >= 0.0f && chorus->depth <= 1.0f,
                  "The value of specified parameter is out of range.");
    if (chorus->depth < 0.0f || chorus->depth > 1.0f) {
        return FALSE;
    }

    ASSERTMSGLINE(767,
                  chorus->rate >= 0.1f && chorus->rate <= 2.0f,
                  "The value of specified parameter is out of range.");
    if (chorus->rate < 0.1f || chorus->rate > 2.0f) {
        return FALSE;
    }

    ASSERTMSGLINE(767,
                  chorus->feedback >= 0.0f && chorus->feedback < 1.0f,
                  "The value of specified parameter is out of range.");
    if (chorus->feedback < 0.0f || chorus->feedback >= 1.0f) {
        return FALSE;
    }

    ASSERTMSGLINE(767,
                  chorus->outGain >= 0.0f && chorus->outGain <= 1.0f,
                  "The value of specified parameter is out of range.");
    if (chorus->outGain < 0.0f || chorus->outGain > 1.0f) {
        return FALSE;
    }

    ASSERTMSGLINE(767,
                  chorus->sendGain >= 0.0f && chorus->sendGain <= 1.0f,
                  "The value of specified parameter is out of range.");
    if (chorus->sendGain < 0.0f || chorus->sendGain > 1.0f) {
        return FALSE;
    }

    chorus->lfo.table = __AXFXGetLfoSinTable();

    var_f30 = 32.0f * chorus->delayTime;
    var_f31 = var_f30 * chorus->depth;

    if (var_f31 >= var_f30) {
        var_f31 -= 1.0f;
        if (var_f31 < 0.0f) {
            var_f31 = 0.0f;
        }
    }

    chorus->lfo.depthSamp = (65536.0f * var_f31);
    chorus->lfo.phaseAdd = (65536.0f * ((256.0f * chorus->rate) / 32000.0f));
    var_f29 = (32000.0f / chorus->rate) / 256.0f;
    chorus->lfo.stepSamp = (65536.0f * var_f29);
    var_f28 = var_f31 / var_f29;
    chorus->lfo.gradFactor = (65536.0f * var_f28);
    chorus->lfo.phase = 0;
    chorus->lfo.sign = 0;
    chorus->lfo.lastNum = -1;
    chorus->lfo.lastValue = 0;
    chorus->lfo.grad = 0;

    for (i = 0; i < AXFX_STEREO_CHANNEL_MAX; i++) {
        for (j = 0; j < 4; j++) {
            chorus->history[i][j] = 0.0f;
        }
    }

    chorus->histIndex = 0;

    return TRUE;
}

static void __CalcLFO(s32 *lfoBuf, AXFX_CHORUS_EXP_LFO *lfo) {
    u32 i;

    s32 srcCoefIndex;
    s32 var_r24;
    s32 var_r25;
    s32 var_r30;
    u32 histIndex;
    s64 var_r31;
    s64 var_r28;

    var_r31 = 0;

    for (i = 0; i < 96; i++) {
        histIndex = lfo->phase & 0xFFFF0000;
        if (histIndex != lfo->lastNum) {
            lfo->lastNum = histIndex;
            histIndex = histIndex >> 0x10U;
            var_r25 = histIndex + 1;
            var_r25 &= 0x7F;
            var_r24 = lfo->table[histIndex];
            srcCoefIndex = lfo->table[var_r25];
            var_r28 = srcCoefIndex - var_r24;
            var_r28 = var_r28 * lfo->gradFactor;
            var_r28 = var_r28 >> 0x18;
            lfo->grad = var_r28;
            var_r31 = (s64)var_r24 * (s64)lfo->depthSamp;
            var_r31 = var_r31 >> 0x18;
        } else {
            var_r31 = lfo->lastValue + lfo->grad;
        }
        lfo->lastValue = var_r31;
        if (lfo->sign >= 1) {
            var_r31 *= -1;
        }
        lfo->phase += lfo->phaseAdd;
        if ((lfo->phase & 0xFF800000) != 0) {
            lfo->phase &= 0x7FFFFF;
            lfo->sign ^= 1;
        }
        lfoBuf[i] = var_r31;
    }
}

/* 0x8043A770 */ static s32 __SinTableFixedPoint[128] = {
    0,        411733,   823219,   1234208,  1644454,  2053710,  2461728,  2868264,  3273072,  3675908,  4076531,
    4474698,  4870168,  5262706,  5652074,  6038037,  6420363,  6798821,  7173184,  7543226,  7908725,  8269460,
    8625213,  8975771,  9320922,  9660459,  9994176,  10321874, 10643354, 10958422, 11266890, 11568571, 11863283,
    12150850, 12431098, 12703857, 12968963, 13226258, 13475586, 13716797, 13949746, 14174291, 14390299, 14597637,
    14796184, 14985817, 15166424, 15337895, 15500126, 15653022, 15796488, 15930440, 16054795, 16169479, 16274424,
    16369565, 16454847, 16530216, 16595628, 16651044, 16696429, 16731757, 16757007, 16772163, 16777216, 16772163,
    16757007, 16731757, 16696429, 16651043, 16595628, 16530216, 16454846, 16369565, 16274424, 16169479, 16054794,
    15930439, 15796488, 15653022, 15500126, 15337894, 15166424, 14985817, 14796183, 14597638, 14390298, 14174290,
    13949744, 13716797, 13475586, 13226257, 12968964, 12703856, 12431096, 12150848, 11863283, 11568570, 11266888,
    10958422, 10643353, 10321872, 9994173,  9660458,  9320921,  8975768,  8625213,  8269458,  7908723,  7543227,
    7173183,  6798819,  6420360,  6038037,  5652073,  5262704,  4870169,  4474697,  4076529,  3675906,  3273072,
    2868263,  2461726,  2053710,  1644454,  1234206,  823215,   411733};

s32 *__AXFXGetLfoSinTable() {
    return __SinTableFixedPoint;
}

} // extern "C"
