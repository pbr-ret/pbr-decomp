#pragma once

#include <revolution/os.h>
#include <revolution/types.h>

struct GSthreadHandle;

// A frame read from the movie.
// size: 0x8
struct Unk8025ACEC {
    /* 0x0 */ u8 *_0; // data of the frame, starting with the size of the next one
    /* 0x4 */ u32 _4; // frame number, counted from the start of playback
};

// A buffer of decoded sound.
// size: 0xC
struct Unk8025B094 {
    /* 0x0 */ s16 *_0; // start of the buffer
    /* 0x4 */ s16 *_4; // next sample to play
    /* 0x8 */ u32 _8;  // samples left
};

// Player of THP movies, the THPPlayer of the SDK samples turned into a class.
// size: >= 0x3D8
class Unk8025716C {
public:
    // .unsorted/8025A710
    Unk8025ACEC *fn_8025ACEC();
    void fn_8025AD58(Unk8025ACEC *frame);

    // .unsorted/8025AD84
    BOOL fn_8025AD84();
    void fn_8025AE20();
    void fn_8025AE34();
    static void *fn_8025AE7C(void *param);
    static void *fn_8025AEF8(void *param);
    void fn_8025AFDC(Unk8025ACEC *frame);
    Unk8025B094 *fn_8025B094();
    bool fn_8025B0C4(Unk8025B094 *buffer);
    Unk8025B094 *fn_8025B0F8();
    void fn_8025B138(Unk8025B094 *buffer);

    /* 0x000 */ u8 _unk0[0x18];
    /* 0x018 */ u32 mNumFrames;
    /* 0x01C */ u8 _unk1C[0x18];
    /* 0x034 */ u32 mNumComponents;
    /* 0x038 */ u8 mFrameComp[16]; // type of each component of a frame, 1 for sound
    /* 0x048 */ u8 _unk48[0x26];
    /* 0x06E */ bool _6E; // whether the movie loops
    /* 0x06F */ u8 _unk6F[0x9];
    /* 0x078 */ u8 *_78; // first frame of the loop, for a movie in memory
    /* 0x07C */ u8 _unk7C[0x10];
    /* 0x08C */ u32 _8C; // size of the first frame to play
    /* 0x090 */ u32 _90; // number of the first frame to play
    /* 0x094 */ u8 _unk94[0x28];
    /* 0x0BC */ u32 _BC; // sound track to play
    /* 0x0C0 */ u8 _unkC0[0xD8];
    /* 0x198 */ u8 *_198; // frames of a movie in memory, NULL when it is read from the disc
    /* 0x19C */ u8 _unk19C[0x6C];
    /* 0x208 */ GSthreadHandle *_208; // sound decoding thread
    /* 0x20C */ u8 _unk20C[0x15C];
    /* 0x368 */ OSMessageQueue _368; // free sound buffers
    /* 0x388 */ OSMessage _388[6];
    /* 0x3A0 */ OSMessageQueue _3A0; // decoded sound buffers
    /* 0x3C0 */ OSMessage _3C0[6];
};
