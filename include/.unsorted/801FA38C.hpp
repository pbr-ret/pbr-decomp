#pragma once

#include <revolution.h>

struct GSvec;
class GSvolume;

class _UnkClass801FA38C {
private:
    static _UnkClass801FA38C *sInstance;

private:
    void fn_801FAFE0(f32 deltaTime);

public:
    // TODO Name; adds the node to the instance's list
    static void fn_801FA4A0(GSvolume *node);
    // TODO Name; removes the node from the instance's list
    static void fn_801FA5DC(GSvolume *node);
    // TODO Name; whether any volume lies between pos and eye
    static BOOL fn_801FB068(const GSvec *pos, const GSvec *eye);
    // TODO Name; for each point, whether a volume lies between eye and it.
    // Returns whether any does
    static BOOL fn_801FB11C(u8 *results, const GSvec *eye, const GSvec *points, u16 count);

    static void update(f32 deltaTime) {
        if (sInstance) {
            sInstance->fn_801FAFE0(deltaTime);
        }
    }

    static _UnkClass801FA38C *getInstance() {
        return sInstance;
    }
};
