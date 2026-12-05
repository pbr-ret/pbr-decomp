#pragma once

#include "gs/GSsceneData.hpp"
#include "gs/scene/GShierMemObject.hpp"

#define GS_ANIM_NULL 0xffff

#define GS_ANIM_TYPE_ONESHOT 0
#define GS_ANIM_TYPE_CYCLE 1
#define GS_ANIM_TYPE_OSCILLATE 2

#define ANIM_FLAG_PLAYING (1 << 0)
#define ANIM_FLAG_STEPPED (1 << 1)
#define ANIM_FLAG_LOOPED (1 << 2)
#define ANIM_FLAG_FINISHED (1 << 3)
#define ANIM_FLAG_LOCKED (1 << 4)

class GSanimationObject;

// Size: 0x10
class GSanimationPlayer : public GShierMemObject {
private:
    /* 0x0 */ GSkeyframeData *mAnimData;
    /* 0x4 */ u16 mAnimType;
    /* 0x6 */ u16 mFlags;
    /* 0x8 */ f32 mSpeed;
    /* 0xc */ f32 mCursor;

public:
    GSanimationPlayer()
        : mAnimData(NULL),
          mAnimType(0),
          mFlags(ANIM_FLAG_FINISHED | ANIM_FLAG_LOOPED),
          mSpeed(1.f),
          mCursor(0.f) {}

    u16 getAnimId() const {
        if (mAnimData) {
            return mAnimData->mAnimId;
        }
        return GS_ANIM_NULL;
    }

    f32 getAnimProgress() const {
        if (!mAnimData) {
            return 0.f;
        }
        if (mSpeed < 0.f) {
            return mAnimData->mAnimLength - mCursor;
        }
        return mCursor;
    }

    bool isPlaying() const {
        return mAnimData && (mFlags & ANIM_FLAG_PLAYING);
    }

    bool isFinished() const {
        return (mFlags & ANIM_FLAG_FINISHED) || !isPlaying();
    }

    void lock() {
        mFlags |= ANIM_FLAG_LOCKED;
    }

    void unlock() {
        mFlags &= ~ANIM_FLAG_LOCKED;
    }

    void reset() {
        mFlags &= ~ANIM_FLAG_LOCKED;
        mFlags |= ANIM_FLAG_STEPPED | ANIM_FLAG_LOOPED | ANIM_FLAG_FINISHED;
        mCursor = 0.f;
    }

    void setFlag(u16 flag) {
        mFlags |= flag;
    }

    void startAnimation(GSkeyframeData *animData, f32 startTime, f32 speed, u16 animType) {
        if (!(mFlags & ANIM_FLAG_LOCKED)) {
            mAnimData = animData;
            mCursor = startTime;
            mSpeed = speed;
            // TODO(samm) Revisit this
            mAnimType = animType & 0xff;
            mFlags = ANIM_FLAG_STEPPED | ANIM_FLAG_PLAYING;
        }
    }

    void setAnimType(u16 animType) {
        if (!(mFlags & ANIM_FLAG_LOCKED)) {
            mAnimType = animType & 0xff;
        }
    }

    void stop() {
        if (!(mFlags & ANIM_FLAG_LOCKED)) {
            mFlags &= ~ANIM_FLAG_PLAYING;
        }
    }

    void updateCursor(f32 deltaTime);
    void updateChannels(GSanimationObject *object, bool blend);
};
