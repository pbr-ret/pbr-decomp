#include ".unsorted/8025716C.hpp"
#include ".unsorted/8029B918.hpp"
#include "gs/GSrender.hpp"
#include "gs/GSthread.hpp"

#include "common.hpp"

// TODO Name: creates the sound decoding thread and its message queues; only called by fn_80257E4C
BOOL Unk8025716C::fn_8025AD84() {
    _208 = GSthreadManager::sInstance->createThread(0x1F34C7C,
                                                    _198 != NULL ? fn_8025AEF8 : fn_8025AE7C,
                                                    this,
                                                    0x1000,
                                                    10,
                                                    1);
    if (_208 == NULL) {
        return FALSE;
    }
    OSInitMessageQueue(&_368, _388, 6);
    OSInitMessageQueue(&_3A0, _3C0, 6);
    return TRUE;
}

// TODO Name: starts the sound decoding thread; only called by fn_80257E4C
void Unk8025716C::fn_8025AE20() {
    if (_208 != NULL) {
        _208->resumeThread();
    }
}

// TODO Name: stops the sound decoding thread; called once, by .unsorted/8025716C
void Unk8025716C::fn_8025AE34() {
    if (_208 != NULL) {
        _208->stopThread(false);
        _208 = NULL;
    }
}

// TODO Name: sound decoding thread of a movie read from the disc
void *Unk8025716C::fn_8025AE7C(void *param) {
    Unk8025716C *player = static_cast<Unk8025716C *>(param);
    while (true) {
        if (!GSrender::sInstance->_unkCondition1() && !GSrender::sInstance->mHomeMenuActive) {
            Unk8025ACEC *frame = player->fn_8025ACEC();
            player->fn_8025AFDC(frame);
            player->fn_8025AD58(frame);
        }
        player->_208->sleepThread();
    }
}

// TODO Name: sound decoding thread of a movie in memory
void *Unk8025716C::fn_8025AEF8(void *param) {
    Unk8025716C *player = static_cast<Unk8025716C *>(param);
    Unk8025ACEC frame;
    u32 size = player->_8C;
    u32 count = 0;
    frame._0 = player->_198;
    while (true) {
        if (!GSrender::sInstance->_unkCondition1() && !GSrender::sInstance->mHomeMenuActive) {
            frame._4 = count;
            player->fn_8025AFDC(&frame);
            u32 number = (count + player->_90) % player->mNumFrames;
            if (number == player->mNumFrames - 1) {
                if (player->_6E) {
                    size = *(u32 *)frame._0;
                    frame._0 = player->_78;
                } else {
                    player->_208->suspendThread();
                }
            } else {
                u32 nextSize = *(u32 *)frame._0;
                frame._0 += size;
                size = nextSize;
            }
            count++;
        }
        player->_208->sleepThread();
    }
}

// TODO Name: decodes the sound of a frame
void Unk8025716C::fn_8025AFDC(Unk8025ACEC *frame) {
    Unk8025B094 *buffer;
    u32 i;
    u32 *sizes = (u32 *)(frame->_0 + 8);
    u8 *data = (u8 *)(sizes + mNumComponents);
    buffer = fn_8025B094();
    for (i = 0; i < mNumComponents; i++) {
        switch (mFrameComp[i]) {
            case 1:
                buffer->_8 = THPAudioDecode(buffer->_0, data + *sizes * _BC, 0);
                buffer->_4 = buffer->_0;
                fn_8025B138(buffer);
                break;
        }
        data += *sizes;
        sizes++;
    }
}

// TODO Name: waits for a free sound buffer
Unk8025B094 *Unk8025716C::fn_8025B094() {
    OSMessage message;
    OSReceiveMessage(&_368, &message, OS_MESSAGE_BLOCK);
    return static_cast<Unk8025B094 *>(message);
}

// TODO Name: gives a sound buffer back
bool Unk8025716C::fn_8025B0C4(Unk8025B094 *buffer) {
    return OSSendMessage(&_368, buffer, 0);
}

// TODO Name: next decoded sound buffer, or NULL when there is none
Unk8025B094 *Unk8025716C::fn_8025B0F8() {
    OSMessage message;
    if (OSReceiveMessage(&_3A0, &message, 0)) {
        return static_cast<Unk8025B094 *>(message);
    }
    return NULL;
}

// TODO Name: queues a decoded sound buffer
void Unk8025716C::fn_8025B138(Unk8025B094 *buffer) {
    OSSendMessage(&_3A0, buffer, OS_MESSAGE_BLOCK);
}
