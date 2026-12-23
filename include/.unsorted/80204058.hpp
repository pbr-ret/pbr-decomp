#pragma once

#include <revolution.h>

class GScamera;
class GSparticle;
class GSvolume;
struct GSvec;

// Called when a particle hits a volume.
typedef BOOL (*Unk802054E0Callback)(
    GSparticle *particle, GSvolume *volume, GSvec *hitNormal, GSvec *hitPos, f32 hitRatio);

void fn_80204058();
void fn_80204270();
void fn_802042E0(f32 deltaTime);
void fn_802046E0(GScamera *camera);
void fn_802054E0(Unk802054E0Callback callback);
