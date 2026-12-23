#include ".unsorted/8004DE88.hpp"

#include ".unsorted/80032FE8.hpp"
#include ".unsorted/80044F28.hpp"
#include ".unsorted/8004D724.hpp"
#include ".unsorted/80204058.hpp"
#include ".unsorted/80205954.hpp"
#include "gs/GScache.hpp"
#include "gs/GSfile.hpp"
#include "gs/GSmem.hpp"
#include "gs/GSvideo.hpp"
#include "gs/scene/GSparticle.hpp"

#include <stdio.h>

#include "common.hpp"

/* 0x8063D448 */ static u32 sNextHandle = 1;

Unk8004DE88::Unk8004DE88() {
    _40 = NULL;
    _3c = NULL;
    _38 = NULL;
    _4c = 0.f;
    _34 = 0;
    _44 = 0;
    _48 = 0;
    _54 = 0;
    fn_8004DF4C();
    _5c.x = 0.f;
    _5c.y = 0.f;
    _5c.z = 0.f;
}

Unk8004DE88::~Unk8004DE88() {
    fn_8004DF78();
}

// TODO Gives the entry a new handle.
void Unk8004DE88::fn_8004DF4C() {
    _50 = sNextHandle++ | 0x82900000;
    if (sNextHandle > 0x10000) {
        sNextHandle = 1;
    }
}

// TODO Frees the particle and its data.
void Unk8004DE88::fn_8004DF78() {
    if (_40) {
        delete _40;
        _40 = NULL;
    }
    if (_3c && _34 & (1 << 1)) {
        _34 &= ~(1 << 1);
        fn_80206DF4(_3c);
    }
    _3c = NULL;
    if (_38) {
        GSmem::free(_38);
        _38 = NULL;
    }
    if (_34 & (1 << 6)) {
        GScache::decrementRefCount(_44, _48);
        _44 = 0;
        _48 = 0;
    }
    _34 = 0;
}

// TODO Creates the particle from a file in the gpd folder.
BOOL Unk8004DE88::fn_8004E044(const char *name) {
    char path[256];
    u32 size;
    sprintf(path, "%sgpd/%s", "script/", name);
    void *file = GSfile::loadFile(path, &size);
    if (!file) {
        return FALSE;
    }
    void *data = fn_80206D8C(file);
    if (!data) {
        GSmem::free(file);
        return FALSE;
    }
    GSparticle *particle = new GSparticle(data);
    if (!particle) {
        fn_80206DF4(data);
        GSmem::free(file);
        return FALSE;
    }
    u32 flags = _34 & (1 << 2);
    fn_8004DF78();
    _38 = file;
    _3c = data;
    _40 = particle;
    _34 |= flags | (1 << 0) | (1 << 1);
    _44 = 0x1edc;
    _48 = 0;
    return TRUE;
}

// TODO Attaches the particle to a node.
void Unk8004DE88::fn_8004E168(GSnull *node, u32 inheritFlags) {
    if (!(inheritFlags & 0x80000000)) {
        if (inheritFlags & (1 << 3)) {
            inheritFlags &= ~(1 << 3);
            if (inheritFlags & (1 << 0)) {
                inheritFlags |= (1 << 6);
            }
            if (inheritFlags & (1 << 1)) {
                inheritFlags |= (1 << 7);
            }
            if (inheritFlags & (1 << 2)) {
                inheritFlags |= (1 << 8);
            }
        }
        if (!(inheritFlags & (1 << 0))) {
            inheritFlags |= (1 << 0) | (1 << 3);
        }
        if (!(inheritFlags & (1 << 1))) {
            inheritFlags |= (1 << 1) | (1 << 4);
        }
    }
    if (node && _40) {
        if (_40->getParent()) {
            _40->getParent()->unattachChild(_40);
        }
        node->attachChild((u16)inheritFlags, _40, NULL, 3);
    }
}

// TODO Creates the particle from a file of GScache.
BOOL Unk8004DE88::fn_8004E234(u32 fsysId, u32 fileId, BOOL addRef) {
    if (((fileId >> 9) & 0x3f) != 5) {
        return FALSE;
    }
    fileId = (fileId & 0x7fff0000) | 0xe00;
    void *data = GScache::getCachedFile(fsysId, fileId);
    if (!data) {
        return FALSE;
    }
    GSparticle *particle = new GSparticle(data);
    if (!particle) {
        return FALSE;
    }
    particle->_13c = _50;
    u32 flags = _34 & (1 << 2);
    fn_8004DF78();
    _38 = NULL;
    _3c = data;
    _40 = particle;
    _44 = fsysId;
    _48 = fileId;
    if (addRef) {
        GScache::incrementRefCount(fsysId, fileId);
        _34 |= (1 << 6);
    }
    _34 |= flags | (1 << 0);
    return TRUE;
}

// TODO Scales the particle by scale times the factor of a size class (1 to 6).
void Unk8004DE88::fn_8004E354(s32 sizeClass, f32 scale) {
    f32 factors[6] = {0.5f, 0.75f, 1.f, 1.33f, 1.5f, 3.25f};
    if (_40) {
        if (sizeClass < 1 || sizeClass > 6) {
            sizeClass = 3;
        }
        s32 index = sizeClass - 1;
        f32 size = scale * factors[index];
        GSvec vec(size, size, size);
        if (_40) {
            _40->setLocalScale(vec);
        }
    }
}

// TODO Returns scale times the factor of a size class (1 to 6).
f32 fn_8004E49C(s32 sizeClass, f32 scale) {
    f32 factors[6] = {0.5f, 0.75f, 1.f, 1.33f, 1.5f, 3.25f};
    if (sizeClass < 1 || sizeClass > 6) {
        sizeClass = 3;
    }
    s32 index = sizeClass - 1;
    return scale * factors[index];
}

// TODO Returns the position of the particle.
GSvec Unk8004DE88::fn_8004E504() {
    if (_40) {
        return _40->getLocalTranslation();
    }
    return GSvec(0.f, 0.f, 0.f);
}

// TODO Moves the particle to a position in duration.
void Unk8004DE88::fn_8004E540(const GSvec &position, u32 easing, f32 duration) {
    _5c = fn_8004E504();
    _00.fn_8005033C(_5c, position, &_5c, easing, duration);
}

// TODO Updates the position, and frees the entry when its time is over.
void Unk8004DE88::fn_8004E5D4(f32 deltaTime) {
    _4c -= deltaTime;
    if (_00.fn_80050394(deltaTime) && _40) {
        _40->setLocalTranslation(_5c);
    }
    if (_34 & (1 << 2) && _34 & (1 << 3) && _4c < 0.f) {
        fn_8004DF78();
    }
}

// TODO Chooses the viewports that show the particle.
void Unk8004DE88::fn_8004E678(BOOL left, BOOL right) {
    if (_40) {
        Unk80033090 *manager = fn_80033088();
        if (_40->_138) {
            _40->_138->_148 |= (1 << 3);
        }
        if (left && right) {
            _40->_12c = NULL;
        } else if (left) {
            Unk80035380 *viewport;
            if (manager) {
                viewport = fn_80033B7C(manager, 0);
            }
            if (viewport) {
                _40->_12c = fn_80035970(viewport);
            }
        } else if (right) {
            Unk80035380 *viewport;
            if (manager) {
                viewport = fn_80033B7C(manager, 1);
            }
            if (viewport) {
                _40->_12c = fn_80035970(viewport);
            }
        } else if (_40->_138) {
            _40->_138->_148 &= ~(1 << 3);
        }
    }
}

// TODO Makes the particles leave a decal where they hit the field.
void Unk8004DE88::fn_8004E780(u32 decal) {
    _54 = decal;
    _34 |= (1 << 4);
}

// TODO Undoes fn_8004E780.
void Unk8004DE88::fn_8004E794() {
    _34 &= ~(1 << 4);
    if (_40 && _40->_138) {
        _40->_138->_148 &= ~(1 << 5);
    }
}

// TODO Starts the particle after delay.
void Unk8004DE88::fn_8004E7C8(f32 delay) {
    if (_40) {
        GSparticle *particle = _40;
        particle->_104 |= (1 << 0);
        particle->_104 &= ~((1 << 1) | (1 << 2));
        particle->_108 = delay;
        _4c = fn_80207840(_40->_138);
        if (_34 & (1 << 4) && _40->_138) {
            _40->_138->_148 |= (1 << 5);
        }
        _34 |= (1 << 3);
        _58 = 0;
    }
}

// TODO Leaves a decal where a particle hit the field, at most one per frame.
void Unk8004DE88::fn_8004E85C(GSvolume *volume, GSvec *hitNormal, GSvec *hitPos, f32 hitRatio) {
    if (_34 & (1 << 4)) {
        Unk8063EAB8 *field = fn_80045590();
        if (_58 != GSvideo::getInstance()->get_88() && fn_8004628C(field, volume)) {
            _58 = GSvideo::getInstance()->get_88();
            Unk8063EAF0 *manager = fn_8004D80C();
            GSvec position(hitPos->x, hitPos->y - 0.01f, hitPos->z);
            GSvec2 size(1.f, 1.f);
            manager->_3510.fn_8004F1D8(_54, position, size);
        }
    }
}

static BOOL fn_8004E92C(GSparticle *particle, GSvolume *volume, GSvec *hitNormal, GSvec *hitPos, f32 hitRatio);

// TODO Registers fn_8004E92C.
void fn_8004E920() {
    fn_802054E0(fn_8004E92C);
}

// TODO Called when a particle hits a volume.
static BOOL fn_8004E92C(GSparticle *particle, GSvolume *volume, GSvec *hitNormal, GSvec *hitPos, f32 hitRatio) {
    if (!particle) {
        return FALSE;
    }
    Unk8063EAF0 *manager = fn_8004D80C();
    if (manager && particle) {
        Unk8004DE88 *entry = manager->fn_8004DE28(particle->_13c);
        if (entry) {
            entry->fn_8004E85C(volume, hitNormal, hitPos, hitRatio);
        }
    }
    return FALSE;
}
