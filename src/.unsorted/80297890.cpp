#include ".unsorted/80297890.hpp"

#include <cstring>
#include <revolution/ax.h>
#include <revolution/os.h>

// The volume from GAIN_MAX up. A gain of 0 dB gives 32767.
#define VOLUME_MAX 65380

// Gains are in tenths of a decibel.
enum {
    GAIN_MIN             = -904,
    GAIN_MAX             = 60,
    GAIN_OFF             = -960,
    SURROUND_ATTENUATION = 30,
};

enum {
    PAN_CENTER = 64,
    PAN_MAX    = 127,
};

enum {
    CHANNEL_AUX_A_WITHOUT_MAIN_GAIN = 1 << 0,
    CHANNEL_AUX_B_WITHOUT_MAIN_GAIN = 1 << 1,
    CHANNEL_AUX_C_WITHOUT_MAIN_GAIN = 1 << 2,
    CHANNEL_MUTE                    = 1 << 3,
    CHANNEL_USER_FLAGS              = CHANNEL_AUX_A_WITHOUT_MAIN_GAIN | CHANNEL_AUX_B_WITHOUT_MAIN_GAIN |
        CHANNEL_AUX_C_WITHOUT_MAIN_GAIN | CHANNEL_MUTE,
    CHANNEL_VOICE_GAIN_CHANGED = 1 << 28,
    CHANNEL_VOICE_GAIN_RAMP    = 1 << 29,
    CHANNEL_MIX_CHANGED        = 1 << 30,
    CHANNEL_MIX_RAMP           = 1 << 31,
};

// A voice of the mixer. The volumes are linear, and each one moves to its target in one frame.
// A pan of 0 is at the left, 127 at the right. A surround pan of 0 is at the surround channel, 127 at the front.
// size: 0x70
struct Unk805311E8 {
    /* 0x00 */ AXVPB *voice;
    /* 0x04 */ u32 flags;
    /* 0x08 */ s32 voiceGain;
    /* 0x0C */ s32 auxAGain;
    /* 0x10 */ s32 auxBGain;
    /* 0x14 */ s32 auxCGain;
    /* 0x18 */ s32 pan;
    /* 0x1C */ s32 surroundPan;
    /* 0x20 */ s32 mainGain;
    /* 0x24 */ s32 leftGain;
    /* 0x28 */ s32 rightGain;
    /* 0x2C */ s32 frontGain;
    /* 0x30 */ s32 surroundGain;
    /* 0x34 */ s32 rearLeftGain;
    /* 0x38 */ s32 rearRightGain;
    /* 0x3C */ u16 volume;
    /* 0x3E */ u16 volumeTarget;
    /* 0x40 */ u16 left;
    /* 0x42 */ u16 leftTarget;
    /* 0x44 */ u16 right;
    /* 0x46 */ u16 rightTarget;
    /* 0x48 */ u16 surround;
    /* 0x4A */ u16 surroundTarget;
    /* 0x4C */ u16 auxALeft;
    /* 0x4E */ u16 auxALeftTarget;
    /* 0x50 */ u16 auxARight;
    /* 0x52 */ u16 auxARightTarget;
    /* 0x54 */ u16 auxASurround;
    /* 0x56 */ u16 auxASurroundTarget;
    /* 0x58 */ u16 auxBLeft;
    /* 0x5A */ u16 auxBLeftTarget;
    /* 0x5C */ u16 auxBRight;
    /* 0x5E */ u16 auxBRightTarget;
    /* 0x60 */ u16 auxBSurround;
    /* 0x62 */ u16 auxBSurroundTarget;
    /* 0x64 */ u16 auxCLeft;
    /* 0x66 */ u16 auxCLeftTarget;
    /* 0x68 */ u16 auxCRight;
    /* 0x6A */ u16 auxCRightTarget;
    /* 0x6C */ u16 auxCSurround;
    /* 0x6E */ u16 auxCSurroundTarget;
};

enum {
    REMOTE_AUX_0_WITHOUT_MAIN_GAIN = 1 << 0,
    REMOTE_AUX_1_WITHOUT_MAIN_GAIN = 1 << 1,
    REMOTE_AUX_2_WITHOUT_MAIN_GAIN = 1 << 2,
    REMOTE_AUX_3_WITHOUT_MAIN_GAIN = 1 << 3,
    REMOTE_MIX_CHANGED             = 1 << 30,
    REMOTE_MIX_RAMP                = 1 << 31,
};

// The outputs of a voice to the four Wii Remotes.
// size: 0x44
struct Unk80533BE8 {
    /* 0x00 */ u32 flags;
    /* 0x04 */ s32 mainGain[4];
    /* 0x14 */ s32 auxGain[4];
    /* 0x24 */ u16 main0;
    /* 0x26 */ u16 main0Target;
    /* 0x28 */ u16 aux0;
    /* 0x2A */ u16 aux0Target;
    /* 0x2C */ u16 main1;
    /* 0x2E */ u16 main1Target;
    /* 0x30 */ u16 aux1;
    /* 0x32 */ u16 aux1Target;
    /* 0x34 */ u16 main2;
    /* 0x36 */ u16 main2Target;
    /* 0x38 */ u16 aux2;
    /* 0x3A */ u16 aux2Target;
    /* 0x3C */ u16 main3;
    /* 0x3E */ u16 main3Target;
    /* 0x40 */ u16 aux3;
    /* 0x42 */ u16 aux3Target;
};

enum {
    SOUND_MODE_MONO,
    SOUND_MODE_STEREO,
    SOUND_MODE_SURROUND,
    SOUND_MODE_DPL2,
};

// Bit 31 of the mixer control, which AXPB.h does not declare: aux bus C carries the right surround channel.
#define MIXER_CTRL_DPL2 (1 << 31)

extern "C" {

// The volume of each gain from GAIN_MIN to GAIN_MAX.
/* 0x8043B170 */ static u16 sVolumeTable[] = {
    0,     1,     1,     1,     1,     1,     1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
    1,     1,     1,     1,     1,     1,     1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
    1,     1,     1,     1,     1,     1,     1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
    1,     1,     1,     1,     1,     1,     1,     1,     1,     1,     1,     1,     1,     1,     2,     2,
    2,     2,     2,     2,     2,     2,     2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
    2,     2,     2,     2,     2,     2,     2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
    2,     3,     3,     3,     3,     3,     3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
    3,     3,     3,     3,     3,     3,     3,     3,     3,     3,     4,     4,     4,     4,     4,     4,
    4,     4,     4,     4,     4,     4,     4,     4,     4,     4,     4,     4,     4,     5,     5,     5,
    5,     5,     5,     5,     5,     5,     5,     5,     5,     5,     5,     5,     5,     6,     6,     6,
    6,     6,     6,     6,     6,     6,     6,     6,     6,     6,     7,     7,     7,     7,     7,     7,
    7,     7,     7,     7,     7,     7,     8,     8,     8,     8,     8,     8,     8,     8,     8,     8,
    9,     9,     9,     9,     9,     9,     9,     9,     9,     10,    10,    10,    10,    10,    10,    10,
    10,    10,    11,    11,    11,    11,    11,    11,    11,    12,    12,    12,    12,    12,    12,    12,
    13,    13,    13,    13,    13,    13,    13,    14,    14,    14,    14,    14,    14,    15,    15,    15,
    15,    15,    16,    16,    16,    16,    16,    17,    17,    17,    17,    17,    18,    18,    18,    18,
    18,    19,    19,    19,    19,    19,    20,    20,    20,    20,    21,    21,    21,    21,    22,    22,
    22,    22,    23,    23,    23,    24,    24,    24,    24,    25,    25,    25,    26,    26,    26,    26,
    27,    27,    27,    28,    28,    28,    29,    29,    29,    30,    30,    30,    31,    31,    32,    32,
    32,    33,    33,    33,    34,    34,    35,    35,    35,    36,    36,    37,    37,    38,    38,    38,
    39,    39,    40,    40,    41,    41,    42,    42,    43,    43,    44,    44,    45,    45,    46,    46,
    47,    47,    48,    49,    49,    50,    50,    51,    51,    52,    53,    53,    54,    55,    55,    56,
    56,    57,    58,    58,    59,    60,    61,    61,    62,    63,    63,    64,    65,    66,    66,    67,
    68,    69,    70,    70,    71,    72,    73,    74,    75,    75,    76,    77,    78,    79,    80,    81,
    82,    83,    84,    85,    86,    87,    88,    89,    90,    91,    92,    93,    94,    95,    96,    97,
    98,    100,   101,   102,   103,   104,   106,   107,   108,   109,   111,   112,   113,   114,   116,   117,
    118,   120,   121,   123,   124,   126,   127,   128,   130,   131,   133,   135,   136,   138,   139,   141,
    143,   144,   146,   148,   149,   151,   153,   155,   156,   158,   160,   162,   164,   166,   168,   170,
    171,   173,   175,   178,   180,   182,   184,   186,   188,   190,   192,   195,   197,   199,   202,   204,
    206,   209,   211,   214,   216,   219,   221,   224,   226,   229,   231,   234,   237,   240,   242,   245,
    248,   251,   254,   257,   260,   263,   266,   269,   272,   275,   278,   282,   285,   288,   292,   295,
    298,   302,   305,   309,   312,   316,   320,   323,   327,   331,   335,   339,   343,   347,   351,   355,
    359,   363,   367,   371,   376,   380,   384,   389,   393,   398,   403,   407,   412,   417,   422,   427,
    431,   436,   442,   447,   452,   457,   462,   468,   473,   479,   484,   490,   495,   501,   507,   513,
    519,   525,   531,   537,   543,   550,   556,   562,   569,   576,   582,   589,   596,   603,   610,   617,
    624,   631,   638,   646,   653,   661,   669,   676,   684,   692,   700,   708,   716,   725,   733,   742,
    750,   759,   768,   777,   786,   795,   804,   813,   823,   832,   842,   852,   861,   871,   881,   892,
    902,   912,   923,   934,   945,   955,   967,   978,   989,   1001,  1012,  1024,  1036,  1048,  1060,  1072,
    1085,  1097,  1110,  1123,  1136,  1149,  1162,  1176,  1189,  1203,  1217,  1231,  1245,  1260,  1274,  1289,
    1304,  1319,  1334,  1350,  1365,  1381,  1397,  1414,  1430,  1446,  1463,  1480,  1497,  1515,  1532,  1550,
    1568,  1586,  1604,  1623,  1642,  1661,  1680,  1700,  1719,  1739,  1759,  1780,  1800,  1821,  1842,  1864,
    1885,  1907,  1929,  1951,  1974,  1997,  2020,  2043,  2067,  2091,  2115,  2140,  2164,  2190,  2215,  2241,
    2266,  2293,  2319,  2346,  2373,  2401,  2429,  2457,  2485,  2514,  2543,  2573,  2602,  2632,  2663,  2694,
    2725,  2757,  2789,  2821,  2853,  2887,  2920,  2954,  2988,  3023,  3058,  3093,  3129,  3165,  3202,  3239,
    3276,  3314,  3353,  3391,  3431,  3470,  3511,  3551,  3592,  3634,  3676,  3719,  3762,  3805,  3849,  3894,
    3939,  3985,  4031,  4078,  4125,  4173,  4221,  4270,  4319,  4369,  4420,  4471,  4523,  4575,  4628,  4682,
    4736,  4791,  4846,  4902,  4959,  5017,  5075,  5133,  5193,  5253,  5314,  5375,  5438,  5501,  5564,  5629,
    5694,  5760,  5827,  5894,  5962,  6031,  6101,  6172,  6243,  6316,  6389,  6463,  6538,  6613,  6690,  6767,
    6846,  6925,  7005,  7086,  7168,  7251,  7335,  7420,  7506,  7593,  7681,  7770,  7860,  7951,  8043,  8136,
    8230,  8326,  8422,  8520,  8618,  8718,  8819,  8921,  9025,  9129,  9235,  9342,  9450,  9559,  9670,  9782,
    9895,  10010, 10126, 10243, 10362, 10482, 10603, 10726, 10850, 10976, 11103, 11231, 11361, 11493, 11626, 11761,
    11897, 12035, 12174, 12315, 12458, 12602, 12748, 12895, 13045, 13196, 13349, 13503, 13659, 13818, 13978, 14140,
    14303, 14469, 14636, 14806, 14977, 15151, 15326, 15504, 15683, 15865, 16049, 16234, 16422, 16613, 16805, 17000,
    17196, 17396, 17597, 17801, 18007, 18215, 18426, 18640, 18856, 19074, 19295, 19518, 19744, 19973, 20204, 20438,
    20675, 20914, 21156, 21401, 21649, 21900, 22153, 22410, 22669, 22932, 23197, 23466, 23738, 24013, 24291, 24572,
    24857, 25144, 25436, 25730, 26028, 26329, 26634, 26943, 27255, 27570, 27890, 28213, 28539, 28870, 29204, 29542,
    29884, 30230, 30580, 30934, 31293, 31655, 32022, 32392, 32767, 33147, 33531, 33919, 34312, 34709, 35111, 35518,
    35929, 36345, 36766, 37192, 37622, 38058, 38499, 38944, 39395, 39851, 40313, 40780, 41252, 41730, 42213, 42702,
    43196, 43696, 44202, 44714, 45232, 45756, 46286, 46821, 47364, 47912, 48467, 49028, 49596, 50170, 50751, 51339,
    51933, 52535, 53143, 53758, 54381, 55011, 55648, 56292, 56944, 57603, 58270, 58945, 59627, 60318, 61016, 61723,
    62438, 63161, 63892, 64632, 65380};

// The gain of a side by the distance of the position to it: 0 at that side, 127 at the opposite one.
/* 0x8043B900 */ static s32 sPanTable[] = {
    0,   0,    -1,   -1,   -1,   -2,   -2,   -2,   -3,   -3,   -4,   -4,   -4,   -5,  -5,  -5,  -6,  -6,  -7,
    -7,  -7,   -8,   -8,   -9,   -9,   -10,  -10,  -10,  -11,  -11,  -12,  -12,  -13, -13, -14, -14, -14, -15,
    -15, -16,  -16,  -17,  -17,  -18,  -18,  -19,  -20,  -20,  -21,  -21,  -22,  -22, -23, -23, -24, -25, -25,
    -26, -26,  -27,  -28,  -28,  -29,  -30,  -30,  -31,  -32,  -33,  -33,  -34,  -35, -36, -36, -37, -38, -39,
    -40, -40,  -41,  -42,  -43,  -44,  -45,  -46,  -47,  -48,  -49,  -50,  -51,  -52, -54, -55, -56, -57, -59,
    -60, -61,  -63,  -64,  -66,  -67,  -69,  -71,  -72,  -74,  -76,  -78,  -80,  -83, -85, -87, -90, -93, -96,
    -99, -102, -106, -110, -115, -120, -126, -133, -140, -150, -163, -180, -210, -904};
/* 0x8043BB00 */ static s16 sDpl2FrontPanTable[] = {
    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    -1,   -1,   -1,   -1,   -1,   -2,
    -2,   -2,   -2,   -3,   -3,   -3,   -4,   -4,   -4,   -5,   -5,   -6,   -6,   -6,   -7,   -7,   -8,   -8,   -9,
    -9,   -10,  -11,  -11,  -12,  -12,  -13,  -14,  -14,  -15,  -16,  -17,  -17,  -18,  -19,  -20,  -21,  -21,  -22,
    -23,  -24,  -25,  -26,  -27,  -28,  -29,  -30,  -31,  -32,  -34,  -35,  -36,  -37,  -38,  -40,  -41,  -42,  -44,
    -45,  -47,  -48,  -50,  -52,  -53,  -55,  -57,  -58,  -60,  -62,  -64,  -66,  -68,  -70,  -73,  -75,  -77,  -80,
    -82,  -85,  -88,  -90,  -93,  -96,  -100, -103, -106, -110, -114, -118, -122, -126, -131, -136, -141, -146, -152,
    -159, -166, -173, -181, -190, -201, -212, -225, -241, -261, -286, -321, -381, -960};

// This one is by the distance to the opposite side: 127 at that side.
/* 0x8043BC00 */ static s16 sDpl2RearPanTable[] = {
    -61, -61, -60, -59, -59, -58, -58, -57, -56, -56, -55, -55, -54, -53, -53, -52, -52, -51, -50, -50, -49, -49,
    -48, -48, -47, -47, -46, -46, -45, -45, -44, -44, -43, -43, -42, -42, -41, -41, -40, -40, -39, -39, -38, -38,
    -38, -37, -37, -36, -36, -35, -35, -35, -34, -34, -33, -33, -32, -32, -32, -31, -31, -31, -30, -30, -29, -29,
    -29, -28, -28, -28, -27, -27, -27, -26, -26, -26, -25, -25, -25, -24, -24, -24, -23, -23, -23, -22, -22, -22,
    -21, -21, -21, -20, -20, -20, -20, -19, -19, -19, -18, -18, -18, -18, -17, -17, -17, -17, -16, -16, -16, -16,
    -15, -15, -15, -15, -14, -14, -14, -14, -13, -13, -13, -13, -13, -12, -12, -12, -12, -11};

/* 0x805311E8 */ static Unk805311E8 sDefaultChannels[AX_VOICE_MAX];
/* 0x80533BE8 */ static Unk80533BE8 sDefaultRemoteChannels[AX_VOICE_MAX];

/* 0x8063FF10 */ static Unk805311E8 *sChannels;
/* 0x8063FF14 */ static BOOL sInitialized;
/* 0x8063FF18 */ static u32 sChannelCount;
/* 0x8063FF1C */ static u32 sSoundMode;
/* 0x8063FF20 */ static Unk80533BE8 *sRemoteChannels;

static inline u16 getVolume(s32 gain) {
    if (gain <= GAIN_MIN) {
        return 0;
    }
    if (gain >= GAIN_MAX) {
        return VOLUME_MAX;
    }
    gain -= GAIN_MIN;
    return sVolumeTable[gain];
}

// TODO Name: every function that sets the pan and the surround pan calls it
static void fn_80297890(Unk805311E8 *channel) {
    s32 pan = channel->pan;
    s32 rightPan = PAN_MAX - pan;
    s32 surroundPan = channel->surroundPan;
    s32 frontPan = PAN_MAX - surroundPan;

    if (sSoundMode == SOUND_MODE_DPL2) {
        channel->leftGain = sDpl2FrontPanTable[pan];
        channel->rightGain = sDpl2FrontPanTable[rightPan];
        channel->frontGain = sDpl2FrontPanTable[frontPan];
        channel->surroundGain = sDpl2FrontPanTable[surroundPan];
        channel->rearLeftGain = sDpl2RearPanTable[rightPan];
        channel->rearRightGain = sDpl2RearPanTable[pan];
    } else {
        channel->leftGain = sPanTable[pan];
        channel->rightGain = sPanTable[rightPan];
        channel->frontGain = sPanTable[frontPan];
        channel->surroundGain = sPanTable[surroundPan];
        channel->rearLeftGain = 0;
        channel->rearRightGain = 0;
    }
}

// TODO Name: only fn_8029A964 calls it, fn_80297BB4 and fn_802992D4 have the same code inline
u16 fn_80297944(s32 gain) {
    return getVolume(gain);
}

static inline void initChannel(u32 index) {
    Unk805311E8 *channel;

    sChannels[index].voice = NULL;

    channel = &sChannels[index];
    channel->flags = CHANNEL_VOICE_GAIN_CHANGED | CHANNEL_MIX_CHANGED;
    channel->voiceGain = 0;
    channel->auxAGain = GAIN_OFF;
    channel->auxBGain = GAIN_OFF;
    channel->auxCGain = GAIN_OFF;
    channel->mainGain = 0;
    channel->pan = PAN_CENTER;
    channel->surroundPan = PAN_MAX;
    channel->volume = channel->left = channel->right = channel->surround = channel->auxALeft = channel->auxARight =
        channel->auxASurround = channel->auxBLeft = channel->auxBRight = channel->auxBSurround = channel->auxCLeft =
            channel->auxCRight = channel->auxCSurround = 0;
    fn_80297890(channel);

    fn_8029ADA0(index);
}

// TODO Name: fn_802592DC, which starts the sound system, calls it before it allocates the memory of fn_80297A88
void fn_80297980() {
    if (!AXIsInit()) {
        return;
    }

    sChannelCount = AXGetMaxVoices();
    sChannels = sDefaultChannels;
    sRemoteChannels = sDefaultRemoteChannels;

    for (u32 i = 0; i < sChannelCount; i++) {
        initChannel(i);
    }

    sSoundMode = SOUND_MODE_STEREO;
    sInitialized = TRUE;
}

// TODO Name: fn_802592DC gives it a block of 0xB4 bytes per voice of AX
void fn_80297A88(void *memory) {
    if (!AXIsInit() || memory == NULL) {
        return;
    }

    sChannelCount = AXGetMaxVoices();
    sChannels = (Unk805311E8 *)memory;
    sRemoteChannels = (Unk80533BE8 *)(sChannels + sChannelCount);

    for (u32 i = 0; i < sChannelCount; i++) {
        initChannel(i);
    }

    sSoundMode = SOUND_MODE_STEREO;
    sInitialized = TRUE;
}

// TODO Name: fn_80259390 calls it when it stops the sound system
void fn_80297B98() {
    sChannels = NULL;
    sRemoteChannels = NULL;
    sInitialized = FALSE;
}

// TODO Name: fn_80259408 chooses mode 0 or 1, mono or stereo
void fn_80297BAC(u32 mode) {
    sSoundMode = mode;
}

// TODO Name: fn_80258280 calls it for each voice that it acquires
void fn_80297BB4(AXVPB *voice,
                 u32 flags,
                 s32 voiceGain,
                 s32 auxAGain,
                 s32 auxBGain,
                 s32 auxCGain,
                 s32 pan,
                 s32 surroundPan,
                 s32 mainGain) {
    u16 *mix;
    BOOL enabled;
    Unk805311E8 *channel = &sChannels[voice->index];
    u32 mixerCtrl;

    channel->voice = voice;
    channel->flags = flags & CHANNEL_USER_FLAGS;
    channel->voiceGain = voiceGain;
    channel->auxAGain = auxAGain;
    channel->auxBGain = auxBGain;
    channel->auxCGain = auxCGain;
    channel->pan = pan;
    channel->surroundPan = surroundPan;
    channel->mainGain = mainGain;
    fn_80297890(channel);

    if (channel->flags & CHANNEL_MUTE) {
        channel->volume = 0;
    } else {
        channel->volume = getVolume(voiceGain);
    }

    mixerCtrl = 0;
    switch (sSoundMode) {
        case SOUND_MODE_MONO:
            channel->left = getVolume(channel->mainGain + channel->frontGain);
            channel->right = getVolume(channel->mainGain + channel->frontGain);
            channel->surround = getVolume(channel->mainGain + channel->surroundGain - SURROUND_ATTENUATION);
            if (channel->flags & CHANNEL_AUX_A_WITHOUT_MAIN_GAIN) {
                channel->auxALeft = getVolume(channel->auxAGain + channel->frontGain);
                channel->auxARight = getVolume(channel->auxAGain + channel->frontGain);
                channel->auxASurround = getVolume(channel->auxAGain + channel->surroundGain - SURROUND_ATTENUATION);
            } else {
                channel->auxALeft = getVolume(channel->mainGain + channel->auxAGain + channel->frontGain);
                channel->auxARight = getVolume(channel->mainGain + channel->auxAGain + channel->frontGain);
                channel->auxASurround =
                    getVolume(channel->mainGain + channel->auxAGain + channel->surroundGain - SURROUND_ATTENUATION);
            }
            if (channel->flags & CHANNEL_AUX_B_WITHOUT_MAIN_GAIN) {
                channel->auxBLeft = getVolume(channel->auxBGain + channel->frontGain);
                channel->auxBRight = getVolume(channel->auxBGain + channel->frontGain);
                channel->auxBSurround = getVolume(channel->auxBGain + channel->surroundGain - SURROUND_ATTENUATION);
            } else {
                channel->auxBLeft = getVolume(channel->mainGain + channel->auxBGain + channel->frontGain);
                channel->auxBRight = getVolume(channel->mainGain + channel->auxBGain + channel->frontGain);
                channel->auxBSurround =
                    getVolume(channel->mainGain + channel->auxBGain + channel->surroundGain - SURROUND_ATTENUATION);
            }
            if (channel->flags & CHANNEL_AUX_C_WITHOUT_MAIN_GAIN) {
                channel->auxCLeft = getVolume(channel->auxCGain + channel->frontGain);
                channel->auxCRight = getVolume(channel->auxCGain + channel->frontGain);
                channel->auxCSurround = getVolume(channel->auxCGain + channel->surroundGain - SURROUND_ATTENUATION);
            } else {
                channel->auxCLeft = getVolume(channel->mainGain + channel->auxCGain + channel->frontGain);
                channel->auxCRight = getVolume(channel->mainGain + channel->auxCGain + channel->frontGain);
                channel->auxCSurround =
                    getVolume(channel->mainGain + channel->auxCGain + channel->surroundGain - SURROUND_ATTENUATION);
            }
            break;
        case SOUND_MODE_STEREO:
        case SOUND_MODE_SURROUND:
            channel->left = getVolume(channel->mainGain + channel->leftGain + channel->frontGain);
            channel->right = getVolume(channel->mainGain + channel->rightGain + channel->frontGain);
            channel->surround = getVolume(channel->mainGain + channel->surroundGain - SURROUND_ATTENUATION);
            if (channel->flags & CHANNEL_AUX_A_WITHOUT_MAIN_GAIN) {
                channel->auxALeft = getVolume(channel->auxAGain + channel->leftGain + channel->frontGain);
                channel->auxARight = getVolume(channel->auxAGain + channel->rightGain + channel->frontGain);
                channel->auxASurround = getVolume(channel->auxAGain + channel->surroundGain - SURROUND_ATTENUATION);
            } else {
                channel->auxALeft =
                    getVolume(channel->mainGain + channel->auxAGain + channel->leftGain + channel->frontGain);
                channel->auxARight =
                    getVolume(channel->mainGain + channel->auxAGain + channel->rightGain + channel->frontGain);
                channel->auxASurround =
                    getVolume(channel->mainGain + channel->auxAGain + channel->surroundGain - SURROUND_ATTENUATION);
            }
            if (channel->flags & CHANNEL_AUX_B_WITHOUT_MAIN_GAIN) {
                channel->auxBLeft = getVolume(channel->auxBGain + channel->leftGain + channel->frontGain);
                channel->auxBRight = getVolume(channel->auxBGain + channel->rightGain + channel->frontGain);
                channel->auxBSurround = getVolume(channel->auxBGain + channel->surroundGain - SURROUND_ATTENUATION);
            } else {
                channel->auxBLeft =
                    getVolume(channel->mainGain + channel->auxBGain + channel->leftGain + channel->frontGain);
                channel->auxBRight =
                    getVolume(channel->mainGain + channel->auxBGain + channel->rightGain + channel->frontGain);
                channel->auxBSurround =
                    getVolume(channel->mainGain + channel->auxBGain + channel->surroundGain - SURROUND_ATTENUATION);
            }
            if (channel->flags & CHANNEL_AUX_C_WITHOUT_MAIN_GAIN) {
                channel->auxCLeft = getVolume(channel->auxCGain + channel->leftGain + channel->frontGain);
                channel->auxCRight = getVolume(channel->auxCGain + channel->rightGain + channel->frontGain);
                channel->auxCSurround = getVolume(channel->auxCGain + channel->surroundGain - SURROUND_ATTENUATION);
            } else {
                channel->auxCLeft =
                    getVolume(channel->mainGain + channel->auxCGain + channel->leftGain + channel->frontGain);
                channel->auxCRight =
                    getVolume(channel->mainGain + channel->auxCGain + channel->rightGain + channel->frontGain);
                channel->auxCSurround =
                    getVolume(channel->mainGain + channel->auxCGain + channel->surroundGain - SURROUND_ATTENUATION);
            }
            break;
        case SOUND_MODE_DPL2:
            // Here aux bus C is not a send: it holds the right surround volumes of the main bus and of aux A and B.
            channel->left = getVolume(channel->mainGain + channel->leftGain + channel->frontGain);
            channel->right = getVolume(channel->mainGain + channel->rightGain + channel->frontGain);
            channel->surround = getVolume(channel->mainGain + channel->rearLeftGain + channel->surroundGain);
            channel->auxCLeft = getVolume(channel->mainGain + channel->rearRightGain + channel->surroundGain);
            if (channel->flags & CHANNEL_AUX_A_WITHOUT_MAIN_GAIN) {
                channel->auxALeft = getVolume(channel->auxAGain + channel->leftGain + channel->frontGain);
                channel->auxARight = getVolume(channel->auxAGain + channel->rightGain + channel->frontGain);
                channel->auxASurround = getVolume(channel->auxAGain + channel->rearLeftGain + channel->surroundGain);
                channel->auxCRight = getVolume(channel->auxAGain + channel->rearRightGain + channel->surroundGain);
            } else {
                channel->auxALeft =
                    getVolume(channel->mainGain + channel->auxAGain + channel->leftGain + channel->frontGain);
                channel->auxARight =
                    getVolume(channel->mainGain + channel->auxAGain + channel->rightGain + channel->frontGain);
                channel->auxASurround =
                    getVolume(channel->mainGain + channel->auxAGain + channel->rearLeftGain + channel->surroundGain);
                channel->auxCRight =
                    getVolume(channel->mainGain + channel->auxAGain + channel->rearRightGain + channel->surroundGain);
            }
            if (channel->flags & CHANNEL_AUX_B_WITHOUT_MAIN_GAIN) {
                channel->auxBLeft = getVolume(channel->auxBGain + channel->leftGain + channel->frontGain);
                channel->auxBRight = getVolume(channel->auxBGain + channel->rightGain + channel->frontGain);
                channel->auxBSurround = getVolume(channel->auxBGain + channel->rearLeftGain + channel->surroundGain);
                channel->auxCSurround = getVolume(channel->auxBGain + channel->rearRightGain + channel->surroundGain);
            } else {
                channel->auxBLeft =
                    getVolume(channel->mainGain + channel->auxBGain + channel->leftGain + channel->frontGain);
                channel->auxBRight =
                    getVolume(channel->mainGain + channel->auxBGain + channel->rightGain + channel->frontGain);
                channel->auxBSurround =
                    getVolume(channel->mainGain + channel->auxBGain + channel->rearLeftGain + channel->surroundGain);
                channel->auxCSurround =
                    getVolume(channel->mainGain + channel->auxBGain + channel->rearRightGain + channel->surroundGain);
            }
            mixerCtrl |= MIXER_CTRL_DPL2;
            break;
    }

    fn_8029ADA0(voice->index);

    enabled = OSDisableInterrupts();
    voice->pb.ve.currentVolume = channel->volume;
    voice->pb.ve.currentDelta = 0;
    mix = (u16 *)&voice->pb.mix;
    if ((*mix++ = channel->left) != 0) {
        mixerCtrl |= AX_MIXER_CTRL_L;
    }
    *mix++ = 0;
    if ((*mix++ = channel->right) != 0) {
        mixerCtrl |= AX_MIXER_CTRL_R;
    }
    *mix++ = 0;
    if ((*mix++ = channel->auxALeft) != 0) {
        mixerCtrl |= AX_MIXER_CTRL_AL;
    }
    *mix++ = 0;
    if ((*mix++ = channel->auxARight) != 0) {
        mixerCtrl |= AX_MIXER_CTRL_AR;
    }
    *mix++ = 0;
    if ((*mix++ = channel->auxBLeft) != 0) {
        mixerCtrl |= AX_MIXER_CTRL_BL;
    }
    *mix++ = 0;
    if ((*mix++ = channel->auxBRight) != 0) {
        mixerCtrl |= AX_MIXER_CTRL_BR;
    }
    *mix++ = 0;
    if ((*mix++ = channel->auxCLeft) != 0) {
        mixerCtrl |= AX_MIXER_CTRL_CL;
    }
    *mix++ = 0;
    if ((*mix++ = channel->auxCRight) != 0) {
        mixerCtrl |= AX_MIXER_CTRL_CR;
    }
    *mix++ = 0;
    if ((*mix++ = channel->surround) != 0) {
        mixerCtrl |= AX_MIXER_CTRL_S;
    }
    *mix++ = 0;
    if ((*mix++ = channel->auxASurround) != 0) {
        mixerCtrl |= AX_MIXER_CTRL_AS;
    }
    *mix++ = 0;
    if ((*mix++ = channel->auxBSurround) != 0) {
        mixerCtrl |= AX_MIXER_CTRL_BS;
    }
    *mix++ = 0;
    if ((*mix++ = channel->auxCSurround) != 0) {
        mixerCtrl |= AX_MIXER_CTRL_CS;
    }
    *mix++ = 0;
    voice->pb.mixerCtrl = mixerCtrl;
    voice->sync |= AX_PBSYNC_MIXER_CTRL | AX_PBSYNC_MIX | AX_PBSYNC_VE;
    memset(&voice->pb.rmtMix, 0, sizeof(voice->pb.rmtMix));
    voice->pb.rmtMixerCtrl = 0;
    voice->sync |= AX_PBSYNC_RMT_MIXER_CTRL | AX_PBSYNC_RMTMIX;
    OSRestoreInterrupts(enabled);
}

// Called before AXFreeVoice.
void MIXReleaseChannel(AXVPB *voice) {
    sChannels[voice->index].voice = NULL;
}

// TODO Name: fn_80257FC4 sets both voices of a sound to 0 dB
void fn_8029928C(AXVPB *voice, s32 voiceGain) {
    Unk805311E8 *channel = &sChannels[voice->index];

    channel->voiceGain = voiceGain;
    channel->flags |= CHANNEL_VOICE_GAIN_CHANGED;
}

// TODO Name: fn_80257FC4 sets both voices of a sound to 0 dB
void fn_802992B0(AXVPB *voice, s32 mainGain) {
    Unk805311E8 *channel = &sChannels[voice->index];

    channel->mainGain = mainGain;
    channel->flags |= CHANNEL_MIX_CHANGED;
}

// TODO Name: the callback of AX, fn_802590D4, ends with it
void fn_802992D4() {
    if (!sInitialized) {
        return;
    }

    for (u32 i = 0; i < sChannelCount; i++) {
        BOOL mixChanged;
        BOOL volumeChanged;
        Unk805311E8 *channel = &sChannels[i];
        AXVPB *voice = channel->voice;
        volumeChanged = FALSE;
        mixChanged = FALSE;
        if (voice != NULL) {
            u32 mixerCtrl = 0;
            if (channel->flags & CHANNEL_VOICE_GAIN_RAMP) {
                volumeChanged = TRUE;
                channel->volume = channel->volumeTarget;
                channel->flags &= ~CHANNEL_VOICE_GAIN_RAMP;
            }
            if (channel->flags & CHANNEL_VOICE_GAIN_CHANGED) {
                if (channel->flags & CHANNEL_MUTE) {
                    channel->volumeTarget = 0;
                } else {
                    channel->volumeTarget = getVolume(channel->voiceGain);
                }
                volumeChanged = TRUE;
                channel->flags &= ~CHANNEL_VOICE_GAIN_CHANGED;
                channel->flags |= CHANNEL_VOICE_GAIN_RAMP;
            }
            if (channel->flags & CHANNEL_MIX_RAMP) {
                mixChanged = TRUE;
                channel->left = channel->leftTarget;
                channel->right = channel->rightTarget;
                channel->surround = channel->surroundTarget;
                channel->auxALeft = channel->auxALeftTarget;
                channel->auxARight = channel->auxARightTarget;
                channel->auxASurround = channel->auxASurroundTarget;
                channel->auxBLeft = channel->auxBLeftTarget;
                channel->auxBRight = channel->auxBRightTarget;
                channel->auxBSurround = channel->auxBSurroundTarget;
                channel->auxCLeft = channel->auxCLeftTarget;
                channel->auxCRight = channel->auxCRightTarget;
                channel->auxCSurround = channel->auxCSurroundTarget;
                channel->flags &= ~CHANNEL_MIX_RAMP;
            }
            if (channel->flags & CHANNEL_MIX_CHANGED) {
                switch (sSoundMode) {
                    case SOUND_MODE_MONO:
                        channel->leftTarget = getVolume(channel->mainGain + channel->frontGain);
                        channel->rightTarget = getVolume(channel->mainGain + channel->frontGain);
                        channel->surroundTarget =
                            getVolume(channel->mainGain + channel->surroundGain - SURROUND_ATTENUATION);
                        if (channel->flags & CHANNEL_AUX_A_WITHOUT_MAIN_GAIN) {
                            channel->auxALeftTarget = getVolume(channel->auxAGain + channel->frontGain);
                            channel->auxARightTarget = getVolume(channel->auxAGain + channel->frontGain);
                            channel->auxASurroundTarget =
                                getVolume(channel->auxAGain + channel->surroundGain - SURROUND_ATTENUATION);
                        } else {
                            channel->auxALeftTarget =
                                getVolume(channel->mainGain + channel->auxAGain + channel->frontGain);
                            channel->auxARightTarget =
                                getVolume(channel->mainGain + channel->auxAGain + channel->frontGain);
                            channel->auxASurroundTarget = getVolume(channel->mainGain + channel->auxAGain +
                                                                    channel->surroundGain - SURROUND_ATTENUATION);
                        }
                        if (channel->flags & CHANNEL_AUX_B_WITHOUT_MAIN_GAIN) {
                            channel->auxBLeftTarget = getVolume(channel->auxBGain + channel->frontGain);
                            channel->auxBRightTarget = getVolume(channel->auxBGain + channel->frontGain);
                            channel->auxBSurroundTarget =
                                getVolume(channel->auxBGain + channel->surroundGain - SURROUND_ATTENUATION);
                        } else {
                            channel->auxBLeftTarget =
                                getVolume(channel->mainGain + channel->auxBGain + channel->frontGain);
                            channel->auxBRightTarget =
                                getVolume(channel->mainGain + channel->auxBGain + channel->frontGain);
                            channel->auxBSurroundTarget = getVolume(channel->mainGain + channel->auxBGain +
                                                                    channel->surroundGain - SURROUND_ATTENUATION);
                        }
                        if (channel->flags & CHANNEL_AUX_C_WITHOUT_MAIN_GAIN) {
                            channel->auxCLeftTarget = getVolume(channel->auxCGain + channel->frontGain);
                            channel->auxCRightTarget = getVolume(channel->auxCGain + channel->frontGain);
                            channel->auxCSurroundTarget =
                                getVolume(channel->auxCGain + channel->surroundGain - SURROUND_ATTENUATION);
                        } else {
                            channel->auxCLeftTarget =
                                getVolume(channel->mainGain + channel->auxCGain + channel->frontGain);
                            channel->auxCRightTarget =
                                getVolume(channel->mainGain + channel->auxCGain + channel->frontGain);
                            channel->auxCSurroundTarget = getVolume(channel->mainGain + channel->auxCGain +
                                                                    channel->surroundGain - SURROUND_ATTENUATION);
                        }
                        break;
                    case SOUND_MODE_STEREO:
                    case SOUND_MODE_SURROUND:
                        channel->leftTarget = getVolume(channel->mainGain + channel->leftGain + channel->frontGain);
                        channel->rightTarget = getVolume(channel->mainGain + channel->rightGain + channel->frontGain);
                        channel->surroundTarget =
                            getVolume(channel->mainGain + channel->surroundGain - SURROUND_ATTENUATION);
                        if (channel->flags & CHANNEL_AUX_A_WITHOUT_MAIN_GAIN) {
                            channel->auxALeftTarget =
                                getVolume(channel->auxAGain + channel->leftGain + channel->frontGain);
                            channel->auxARightTarget =
                                getVolume(channel->auxAGain + channel->rightGain + channel->frontGain);
                            channel->auxASurroundTarget =
                                getVolume(channel->auxAGain + channel->surroundGain - SURROUND_ATTENUATION);
                        } else {
                            channel->auxALeftTarget = getVolume(channel->mainGain + channel->auxAGain +
                                                                channel->leftGain + channel->frontGain);
                            channel->auxARightTarget = getVolume(channel->mainGain + channel->auxAGain +
                                                                 channel->rightGain + channel->frontGain);
                            channel->auxASurroundTarget = getVolume(channel->mainGain + channel->auxAGain +
                                                                    channel->surroundGain - SURROUND_ATTENUATION);
                        }
                        if (channel->flags & CHANNEL_AUX_B_WITHOUT_MAIN_GAIN) {
                            channel->auxBLeftTarget =
                                getVolume(channel->auxBGain + channel->leftGain + channel->frontGain);
                            channel->auxBRightTarget =
                                getVolume(channel->auxBGain + channel->rightGain + channel->frontGain);
                            channel->auxBSurroundTarget =
                                getVolume(channel->auxBGain + channel->surroundGain - SURROUND_ATTENUATION);
                        } else {
                            channel->auxBLeftTarget = getVolume(channel->mainGain + channel->auxBGain +
                                                                channel->leftGain + channel->frontGain);
                            channel->auxBRightTarget = getVolume(channel->mainGain + channel->auxBGain +
                                                                 channel->rightGain + channel->frontGain);
                            channel->auxBSurroundTarget = getVolume(channel->mainGain + channel->auxBGain +
                                                                    channel->surroundGain - SURROUND_ATTENUATION);
                        }
                        if (channel->flags & CHANNEL_AUX_C_WITHOUT_MAIN_GAIN) {
                            channel->auxCLeftTarget =
                                getVolume(channel->auxCGain + channel->leftGain + channel->frontGain);
                            channel->auxCRightTarget =
                                getVolume(channel->auxCGain + channel->rightGain + channel->frontGain);
                            channel->auxCSurroundTarget =
                                getVolume(channel->auxCGain + channel->surroundGain - SURROUND_ATTENUATION);
                        } else {
                            channel->auxCLeftTarget = getVolume(channel->mainGain + channel->auxCGain +
                                                                channel->leftGain + channel->frontGain);
                            channel->auxCRightTarget = getVolume(channel->mainGain + channel->auxCGain +
                                                                 channel->rightGain + channel->frontGain);
                            channel->auxCSurroundTarget = getVolume(channel->mainGain + channel->auxCGain +
                                                                    channel->surroundGain - SURROUND_ATTENUATION);
                        }
                        break;
                    case SOUND_MODE_DPL2:
                        // Here aux bus C is not a send: it holds the right surround volumes of the main bus and of aux
                        // A and B.
                        channel->leftTarget = getVolume(channel->mainGain + channel->leftGain + channel->frontGain);
                        channel->rightTarget = getVolume(channel->mainGain + channel->rightGain + channel->frontGain);
                        channel->surroundTarget =
                            getVolume(channel->mainGain + channel->rearLeftGain + channel->surroundGain);
                        channel->auxCLeftTarget =
                            getVolume(channel->mainGain + channel->rearRightGain + channel->surroundGain);
                        if (channel->flags & CHANNEL_AUX_A_WITHOUT_MAIN_GAIN) {
                            channel->auxALeftTarget =
                                getVolume(channel->auxAGain + channel->leftGain + channel->frontGain);
                            channel->auxARightTarget =
                                getVolume(channel->auxAGain + channel->rightGain + channel->frontGain);
                            channel->auxASurroundTarget =
                                getVolume(channel->auxAGain + channel->rearLeftGain + channel->surroundGain);
                            channel->auxCRightTarget =
                                getVolume(channel->auxAGain + channel->rearRightGain + channel->surroundGain);
                        } else {
                            channel->auxALeftTarget = getVolume(channel->mainGain + channel->auxAGain +
                                                                channel->leftGain + channel->frontGain);
                            channel->auxARightTarget = getVolume(channel->mainGain + channel->auxAGain +
                                                                 channel->rightGain + channel->frontGain);
                            channel->auxASurroundTarget = getVolume(channel->mainGain + channel->auxAGain +
                                                                    channel->rearLeftGain + channel->surroundGain);
                            channel->auxCRightTarget = getVolume(channel->mainGain + channel->auxAGain +
                                                                 channel->rearRightGain + channel->surroundGain);
                        }
                        if (channel->flags & CHANNEL_AUX_B_WITHOUT_MAIN_GAIN) {
                            channel->auxBLeftTarget =
                                getVolume(channel->auxBGain + channel->leftGain + channel->frontGain);
                            channel->auxBRightTarget =
                                getVolume(channel->auxBGain + channel->rightGain + channel->frontGain);
                            channel->auxBSurroundTarget =
                                getVolume(channel->auxBGain + channel->rearLeftGain + channel->surroundGain);
                            channel->auxCSurroundTarget =
                                getVolume(channel->auxBGain + channel->rearRightGain + channel->surroundGain);
                        } else {
                            channel->auxBLeftTarget = getVolume(channel->mainGain + channel->auxBGain +
                                                                channel->leftGain + channel->frontGain);
                            channel->auxBRightTarget = getVolume(channel->mainGain + channel->auxBGain +
                                                                 channel->rightGain + channel->frontGain);
                            channel->auxBSurroundTarget = getVolume(channel->mainGain + channel->auxBGain +
                                                                    channel->rearLeftGain + channel->surroundGain);
                            channel->auxCSurroundTarget = getVolume(channel->mainGain + channel->auxBGain +
                                                                    channel->rearRightGain + channel->surroundGain);
                        }
                        mixerCtrl |= MIXER_CTRL_DPL2;
                        break;
                }
                mixChanged = TRUE;
                channel->flags &= ~CHANNEL_MIX_CHANGED;
                channel->flags |= CHANNEL_MIX_RAMP;
            }
            if (volumeChanged) {
                voice->pb.ve.currentVolume = channel->volume;
                voice->pb.ve.currentDelta = (channel->volumeTarget - channel->volume) / AX_SAMPLES_PER_FRAME;
                voice->sync |= AX_PBSYNC_VE;
            }
            if (mixChanged) {
                u16 *mix = (u16 *)&voice->pb.mix;
                if ((*mix++ = channel->left) != 0) {
                    mixerCtrl |= AX_MIXER_CTRL_L;
                }
                if ((*mix++ = (channel->leftTarget - channel->left) / AX_SAMPLES_PER_FRAME) != 0) {
                    mixerCtrl |= AX_MIXER_CTRL_DELTA;
                }
                if ((*mix++ = channel->right) != 0) {
                    mixerCtrl |= AX_MIXER_CTRL_R;
                }
                if ((*mix++ = (channel->rightTarget - channel->right) / AX_SAMPLES_PER_FRAME) != 0) {
                    mixerCtrl |= AX_MIXER_CTRL_DELTA;
                }
                if ((*mix++ = channel->auxALeft) != 0) {
                    mixerCtrl |= AX_MIXER_CTRL_AL;
                }
                if ((*mix++ = (channel->auxALeftTarget - channel->auxALeft) / AX_SAMPLES_PER_FRAME) != 0) {
                    mixerCtrl |= AX_MIXER_CTRL_DELTA_A;
                }
                if ((*mix++ = channel->auxARight) != 0) {
                    mixerCtrl |= AX_MIXER_CTRL_AR;
                }
                if ((*mix++ = (channel->auxARightTarget - channel->auxARight) / AX_SAMPLES_PER_FRAME) != 0) {
                    mixerCtrl |= AX_MIXER_CTRL_DELTA_A;
                }
                if ((*mix++ = channel->auxBLeft) != 0) {
                    mixerCtrl |= AX_MIXER_CTRL_BL;
                }
                if ((*mix++ = (channel->auxBLeftTarget - channel->auxBLeft) / AX_SAMPLES_PER_FRAME) != 0) {
                    mixerCtrl |= AX_MIXER_CTRL_DELTA_B;
                }
                if ((*mix++ = channel->auxBRight) != 0) {
                    mixerCtrl |= AX_MIXER_CTRL_BR;
                }
                if ((*mix++ = (channel->auxBRightTarget - channel->auxBRight) / AX_SAMPLES_PER_FRAME) != 0) {
                    mixerCtrl |= AX_MIXER_CTRL_DELTA_B;
                }
                if ((*mix++ = channel->auxCLeft) != 0) {
                    mixerCtrl |= AX_MIXER_CTRL_CL;
                }
                if ((*mix++ = (channel->auxCLeftTarget - channel->auxCLeft) / AX_SAMPLES_PER_FRAME) != 0) {
                    mixerCtrl |= AX_MIXER_CTRL_DELTA_C;
                }
                if ((*mix++ = channel->auxCRight) != 0) {
                    mixerCtrl |= AX_MIXER_CTRL_CR;
                }
                if ((*mix++ = (channel->auxCRightTarget - channel->auxCRight) / AX_SAMPLES_PER_FRAME) != 0) {
                    mixerCtrl |= AX_MIXER_CTRL_DELTA_C;
                }
                if ((*mix++ = channel->surround) != 0) {
                    mixerCtrl |= AX_MIXER_CTRL_S;
                }
                if ((*mix++ = (channel->surroundTarget - channel->surround) / AX_SAMPLES_PER_FRAME) != 0) {
                    mixerCtrl |= AX_MIXER_CTRL_DELTA_S;
                }
                if ((*mix++ = channel->auxASurround) != 0) {
                    mixerCtrl |= AX_MIXER_CTRL_AS;
                }
                if ((*mix++ = (channel->auxASurroundTarget - channel->auxASurround) / AX_SAMPLES_PER_FRAME) != 0) {
                    mixerCtrl |= AX_MIXER_CTRL_DELTA_AS;
                }
                if ((*mix++ = channel->auxBSurround) != 0) {
                    mixerCtrl |= AX_MIXER_CTRL_BS;
                }
                if ((*mix++ = (channel->auxBSurroundTarget - channel->auxBSurround) / AX_SAMPLES_PER_FRAME) != 0) {
                    mixerCtrl |= AX_MIXER_CTRL_DELTA_BS;
                }
                if ((*mix++ = channel->auxCSurround) != 0) {
                    mixerCtrl |= AX_MIXER_CTRL_CS;
                }
                if ((*mix++ = (channel->auxCSurroundTarget - channel->auxCSurround) / AX_SAMPLES_PER_FRAME) != 0) {
                    mixerCtrl |= AX_MIXER_CTRL_DELTA_CS;
                }
                voice->pb.mixerCtrl = mixerCtrl;
                voice->sync |= AX_PBSYNC_MIXER_CTRL | AX_PBSYNC_MIX;
            }
            fn_8029A964(i, voice);
        }
    }
}

// TODO Name: fn_802992D4 calls it for each voice in use
void fn_8029A964(u32 index, AXVPB *voice) {
    Unk80533BE8 *remote = &sRemoteChannels[index];
    u16 *mix;
    u16 mixerCtrl;

    if ((remote->flags & (REMOTE_MIX_CHANGED | REMOTE_MIX_RAMP)) == 0) {
        return;
    }

    if (remote->flags & REMOTE_MIX_RAMP) {
        remote->main0 = remote->main0Target;
        remote->aux0 = remote->aux0Target;
        remote->main1 = remote->main1Target;
        remote->aux1 = remote->aux1Target;
        remote->main2 = remote->main2Target;
        remote->aux2 = remote->aux2Target;
        remote->main3 = remote->main3Target;
        remote->aux3 = remote->aux3Target;
        remote->flags &= ~REMOTE_MIX_RAMP;
    }

    if (remote->flags & REMOTE_MIX_CHANGED) {
        remote->main0Target = fn_80297944(remote->mainGain[0]);
        remote->main1Target = fn_80297944(remote->mainGain[1]);
        remote->main2Target = fn_80297944(remote->mainGain[2]);
        remote->main3Target = fn_80297944(remote->mainGain[3]);
        if (remote->flags & REMOTE_AUX_0_WITHOUT_MAIN_GAIN) {
            remote->aux0Target = fn_80297944(remote->auxGain[0]);
        } else {
            remote->aux0Target = fn_80297944(remote->mainGain[0] + remote->auxGain[0]);
        }
        if (remote->flags & REMOTE_AUX_1_WITHOUT_MAIN_GAIN) {
            remote->aux1Target = fn_80297944(remote->auxGain[1]);
        } else {
            remote->aux1Target = fn_80297944(remote->mainGain[1] + remote->auxGain[1]);
        }
        if (remote->flags & REMOTE_AUX_2_WITHOUT_MAIN_GAIN) {
            remote->aux2Target = fn_80297944(remote->auxGain[2]);
        } else {
            remote->aux2Target = fn_80297944(remote->mainGain[2] + remote->auxGain[2]);
        }
        if (remote->flags & REMOTE_AUX_3_WITHOUT_MAIN_GAIN) {
            remote->aux3Target = fn_80297944(remote->auxGain[3]);
        } else {
            remote->aux3Target = fn_80297944(remote->mainGain[3] + remote->auxGain[3]);
        }
        remote->flags &= ~REMOTE_MIX_CHANGED;
        remote->flags |= REMOTE_MIX_RAMP;
    }

    mix = (u16 *)&voice->pb.rmtMix;
    mixerCtrl = 0;
    if ((*mix++ = remote->main0) != 0) {
        mixerCtrl |= AX_MIXER_CTRL_RMT_M0;
    }
    if ((*mix++ = (remote->main0Target - remote->main0) / AX_SAMPLES_PER_FRAME_RMT) != 0) {
        mixerCtrl |= AX_MIXER_CTRL_RMT_DELTA_M0;
    }
    if ((*mix++ = remote->aux0) != 0) {
        mixerCtrl |= AX_MIXER_CTRL_RMT_A0;
    }
    if ((*mix++ = (remote->aux0Target - remote->aux0) / AX_SAMPLES_PER_FRAME_RMT) != 0) {
        mixerCtrl |= AX_MIXER_CTRL_RMT_DELTA_A0;
    }
    if ((*mix++ = remote->main1) != 0) {
        mixerCtrl |= AX_MIXER_CTRL_RMT_M1;
    }
    if ((*mix++ = (remote->main1Target - remote->main1) / AX_SAMPLES_PER_FRAME_RMT) != 0) {
        mixerCtrl |= AX_MIXER_CTRL_RMT_DELTA_M1;
    }
    if ((*mix++ = remote->aux1) != 0) {
        mixerCtrl |= AX_MIXER_CTRL_RMT_A1;
    }
    if ((*mix++ = (remote->aux1Target - remote->aux1) / AX_SAMPLES_PER_FRAME_RMT) != 0) {
        mixerCtrl |= AX_MIXER_CTRL_RMT_DELTA_A1;
    }
    if ((*mix++ = remote->main2) != 0) {
        mixerCtrl |= AX_MIXER_CTRL_RMT_M2;
    }
    if ((*mix++ = (remote->main2Target - remote->main2) / AX_SAMPLES_PER_FRAME_RMT) != 0) {
        mixerCtrl |= AX_MIXER_CTRL_RMT_DELTA_M2;
    }
    if ((*mix++ = remote->aux2) != 0) {
        mixerCtrl |= AX_MIXER_CTRL_RMT_A2;
    }
    if ((*mix++ = (remote->aux2Target - remote->aux2) / AX_SAMPLES_PER_FRAME_RMT) != 0) {
        mixerCtrl |= AX_MIXER_CTRL_RMT_DELTA_A2;
    }
    if ((*mix++ = remote->main3) != 0) {
        mixerCtrl |= AX_MIXER_CTRL_RMT_M3;
    }
    if ((*mix++ = (remote->main3Target - remote->main3) / AX_SAMPLES_PER_FRAME_RMT) != 0) {
        mixerCtrl |= AX_MIXER_CTRL_RMT_DELTA_M3;
    }
    if ((*mix++ = remote->aux3) != 0) {
        mixerCtrl |= AX_MIXER_CTRL_RMT_A3;
    }
    if ((*mix++ = (remote->aux3Target - remote->aux3) / AX_SAMPLES_PER_FRAME_RMT) != 0) {
        mixerCtrl |= AX_MIXER_CTRL_RMT_DELTA_A3;
    }
    voice->pb.rmtMixerCtrl = mixerCtrl;
    voice->sync |= AX_PBSYNC_RMT_MIXER_CTRL | AX_PBSYNC_RMTMIX;
}

// TODO Name: called when the mixer starts and when a voice is set up
void fn_8029ADA0(u32 index) {
    Unk80533BE8 *remote = &sRemoteChannels[index];

    remote->flags = 0;
    remote->mainGain[0] = 0;
    remote->mainGain[1] = 0;
    remote->mainGain[2] = 0;
    remote->mainGain[3] = 0;
    remote->auxGain[0] = GAIN_OFF;
    remote->auxGain[1] = GAIN_OFF;
    remote->auxGain[2] = GAIN_OFF;
    remote->auxGain[3] = GAIN_OFF;
    remote->main0 = remote->aux0 = remote->main1 = remote->aux1 = remote->main2 = remote->aux2 = remote->main3 =
        remote->aux3 = 0;
}
}
