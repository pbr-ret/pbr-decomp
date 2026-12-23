// Imported from doldecomp/ogws (CC0), src/nw4r/snd/snd_SoundThread.cpp
#include <nw4r/snd.h>
#include <nw4r/ut.h>

#include <revolution/os.h>

namespace nw4r {
namespace snd {
namespace detail {

SoundThread::SoundThread() : mStackEnd(NULL), mCreateFlag(false) {
    OSInitMessageQueue(&mMsgQueue, mMsgBuffer, MSG_QUEUE_CAPACITY);
    OSInitThreadQueue(&mThreadQueue);
    OSInitMutex(&mMutex);
}

SoundThread& SoundThread::GetInstance() {
    static SoundThread instance;
    return instance;
}

bool SoundThread::Create(s32 priority, void* pStack, u32 stackSize) {
    if (mCreateFlag) {
        return true;
    }

    mCreateFlag = true;
    mStackEnd = pStack;

    BOOL success = OSCreateThread(&mThread, SoundThreadFunc, &GetInstance(),
                                  static_cast<u8*>(pStack) + stackSize,
                                  stackSize, priority, 0);

    if (success) {
        OSResumeThread(&mThread);
    }

    return success;
}

void SoundThread::Shutdown() {
    if (!mCreateFlag) {
        return;
    }

    OSJamMessage(&GetInstance().mMsgQueue,
                 reinterpret_cast<OSMessage>(MSG_SHUTDOWN), OS_MESSAGE_BLOCK);

    OSJoinThread(&mThread, NULL);
    mCreateFlag = false;
}

void SoundThread::AxCallbackFunc() {
    GetInstance().AxCallbackProc();
}

void SoundThread::AxCallbackProc() {
    OSSendMessage(&mMsgQueue, reinterpret_cast<OSMessage>(MSG_AX_CALLBACK), 0);

    NW4R_UT_LINKLIST_FOREACH_SAFE (it, mPlayerCallbackList,
                                   { it->OnUpdateVoiceSoundThread(); })

    VoiceManager::GetInstance().NotifyVoiceUpdate();
}

void* SoundThread::SoundThreadFunc(void* pArg) {
    SoundThread* p = static_cast<SoundThread*>(pArg);

    AxManager::GetInstance().RegisterCallback(&p->mAxCallbackNode,
                                              AxCallbackFunc);

    p->SoundThreadProc();

    AxManager::GetInstance().UnregisterCallback(&p->mAxCallbackNode);

    return NULL;
}

void SoundThread::RegisterPlayerCallback(PlayerCallback* pCallback) {
    ut::AutoInterruptLock lock;
    mPlayerCallbackList.PushBack(pCallback);
}

void SoundThread::UnregisterPlayerCallback(PlayerCallback* pCallback) {
    ut::AutoInterruptLock lock;
    mPlayerCallbackList.Erase(pCallback);
}

void SoundThread::SoundThreadProc() {
    OSMessage msg;

    while (true) {
        OSReceiveMessage(&mMsgQueue, &msg, OS_MESSAGE_BLOCK);

        if (reinterpret_cast<u32>(msg) == MSG_AX_CALLBACK) {
            ut::detail::AutoLock<OSMutex> lock(mMutex);

            {
                BOOL enabled = OSDisableInterrupts();
                ut::AutoInterruptLock lock;
                NW4R_UT_LINKLIST_FOREACH_SAFE (it, mSoundFrameCallbackList, {
                    OSRestoreInterrupts(enabled);
                    it->OnBeginSoundFrame();
                    enabled = OSDisableInterrupts();
                })
                OSRestoreInterrupts(enabled);
            }

            OSTick start = OSGetTick();
            {
                AxVoiceManager::GetInstance().FreeAllReservedAxVoice();
                AxManager::GetInstance().Update();

                if (!AxManager::GetInstance().IsDiskError()) {
                    BOOL enabled = OSDisableInterrupts();
                    NW4R_UT_LINKLIST_FOREACH_SAFE (it, mPlayerCallbackList, {
                        OSRestoreInterrupts(enabled);
                        it->OnUpdateFrameSoundThread();
                        enabled = OSDisableInterrupts();
                    })
                    OSRestoreInterrupts(enabled);

                    ChannelManager::GetInstance().UpdateAllChannel();
                }

                (void)Util::CalcRandom();
                VoiceManager::GetInstance().UpdateAllVoices();
            }
            mProcessTick = OSGetTick() - start;

            {
                BOOL enabled = OSDisableInterrupts();
                NW4R_UT_LINKLIST_FOREACH_SAFE (it, mSoundFrameCallbackList, {
                    OSRestoreInterrupts(enabled);
                    it->OnEndSoundFrame();
                    OSDisableInterrupts();
                })
                OSRestoreInterrupts(enabled);
            }
        } else if (reinterpret_cast<u32>(msg) == MSG_SHUTDOWN) {
            BOOL enabled = OSDisableInterrupts();
            NW4R_UT_LINKLIST_FOREACH_SAFE (it, mPlayerCallbackList, {
                OSRestoreInterrupts(enabled);
                it->OnShutdownSoundThread();
                OSDisableInterrupts();
            })
            OSRestoreInterrupts(enabled);

            break;
        }
    }
}

} // namespace detail
} // namespace snd
} // namespace nw4r
