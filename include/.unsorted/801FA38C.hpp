#pragma once

#include <revolution.h>

class GSvolumeNode;

class _UnkClass801FA38C {
private:
    static _UnkClass801FA38C *sInstance;

private:
    void fn_801FAFE0(f32 deltaTime);

public:
    // TODO Name; adds the node to the instance's list
    static void fn_801FA4A0(GSvolumeNode *node);
    // TODO Name; removes the node from the instance's list
    static void fn_801FA5DC(GSvolumeNode *node);

    static void update(f32 deltaTime) {
        if (sInstance) {
            sInstance->fn_801FAFE0(deltaTime);
        }
    }

    static _UnkClass801FA38C *getInstance() {
        return sInstance;
    }
};
