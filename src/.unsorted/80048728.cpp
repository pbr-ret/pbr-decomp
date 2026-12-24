#include ".unsorted/80048728.hpp"

#include ".unsorted/80205954.hpp"
#include "gs/GScache.hpp"
#include "gs/GSfile.hpp"
#include "gs/GSmem.hpp"
#include "gs/GSsceneData.hpp"
#include "gs/render/GStexture.hpp"
#include "gs/scene/GSlensFlare.hpp"

#include <stdio.h>
#include <string.h>

#include "common.hpp"

// TODO Defined by a gs unit whose header does not declare it yet.
extern "C" void fn_8023E36C(GStexture *texture, GXTexWrapMode wrapS, GXTexWrapMode wrapT);

Unk80048728::Unk80048728() {
    _94 = NULL;
    _04 = NULL;
    _00 = false;
    _98 = NULL;
    _88 = 0;
    _01 = false;
}

Unk80048728::~Unk80048728() {
    fn_8004879C();
}

// TODO Name: unloads the file
void Unk80048728::fn_8004879C() {
    if (_94 != NULL && _98 != NULL) {
        for (u32 i = 0; i < _94->_10; i++) {
            if (_98[i]._10 != NULL) {
                fn_80048CD8(_98[i]._10);
            }
        }
    }
    if (_01 && _04 != NULL) {
        GSmem::free(_04);
        _04 = NULL;
    }
    _98 = NULL;
    _94 = NULL;
    _00 = false;
    _88 = 0;
}

// TODO Name: loads a file of the disc by its name
bool Unk80048728::fn_80048864(char *fileName) {
    u32 size;
    void *file = GSfile::loadFile(fileName, &size);
    if (file == NULL) {
        return false;
    }
    if (_01 && _04 != NULL) {
        GSmem::free(_04);
    }
    _01 = true;
    bool loaded = fn_800489C4(file);
    strncpy(_08, fileName, sizeof(_08));
    return loaded;
}

// TODO Name: loads a file of the cache, whose name becomes its two ids
bool Unk80048728::fn_80048908(u32 fsysId, u32 fileId) {
    void *file = GScache::getCachedFile(fsysId, fileId);
    if (file == NULL) {
        return false;
    }
    if (_01 && _04 != NULL) {
        GSmem::free(_04);
    }
    bool loaded = fn_800489C4(file);
    sprintf(_08, "%08x:%08x", fsysId, fileId);
    _8c = fsysId;
    _90 = fileId;
    return loaded;
}

// TODO Name: sets up the pointers and resources of a file; fails when its node count is wrong
bool Unk80048728::fn_800489C4(void *file) {
    _04 = file;
    _94 = (Unk800489C4 *)file;
    if (_94->_0c) {
        _00 = true;
        return true;
    }
    _94->_0c = true;
    _98 = (Unk8004879C *)((u8 *)file + _94->_18);
    for (u32 i = 0; i < _94->_10; i++) {
        fixPointer(&_98[i]._08);
        fixPointer(&_98[i]._0c);
        fixPointer(&_98[i]._10);
        fixPointer(&_98[i]._14);
    }
    u32 total = 0;
    for (u32 i = 0; i < _94->_10; i++) {
        u32 count = 0;
        if (_98[i]._10 != NULL) {
            fn_80048B54(_98[i]._10, &count);
        }
        total += count;
    }
    if (total != _94->_14) {
        return false;
    }
    _08[0] = '\0';
    _00 = true;
    return true;
}

// TODO Name: sets up the pointers and resources of a node, of the nodes after it and of their children
void Unk80048728::fn_80048B54(Unk80048B54 *node, u32 *count) {
    while (node != NULL) {
        fixPointer(&node->_1c);
        fixPointer(&node->_20);
        fixPointer(&node->_24);
        fixPointer(&node->_28);
        fixPointer(&node->_2c);
        switch (node->_0a) {
            case EFT_SEQ_NODE:            fn_80048D98(node); break;
            case EFT_SEQ_NODE_MODEL:      fn_80048D9C(node); break;
            case EFT_SEQ_NODE_PARTICLE:   fn_80048E04(node); break;
            case EFT_SEQ_NODE_PROGRAM:    fn_80048E90(node); break;
            case EFT_SEQ_NODE_SOUND:      fn_80048FB8(node); break;
            case EFT_SEQ_NODE_EVENT:      fn_80048FBC(node); break;
            case EFT_SEQ_NODE_LENS_FLARE: fn_80048FC0(node); break;
        }
        (*count)++;
        if (node->_28 != NULL) {
            fn_80048B54(node->_28, count);
        }
        node = node->_20;
    }
}

// TODO Name: releases the resources of a node, of the nodes after it and of their children
void Unk80048728::fn_80048CD8(Unk80048B54 *node) {
    while (node != NULL) {
        switch (node->_0a) {
            case EFT_SEQ_NODE_MODEL:      fn_80048DC4(node); break;
            case EFT_SEQ_NODE_PARTICLE:   fn_80048E50(node); break;
            case EFT_SEQ_NODE_PROGRAM:    fn_80048FB4(node); break;
            case EFT_SEQ_NODE_LENS_FLARE: fn_8004900C(node); break;
        }
        if (node->_28 != NULL) {
            fn_80048CD8(node->_28);
        }
        node = node->_20;
    }
}

// TODO Name: called for the nodes without a type of their own
void Unk80048728::fn_80048D98(Unk80048B54 *) {}

// TODO Name: sets up the scene of a model node
void Unk80048728::fn_80048D9C(Unk80048B54 *node) {
    Unk80048D9C *model = (Unk80048D9C *)(node + 1);
    fixPointer(&model->_0c);
    model->_10 = model->_0c;
    fn_801E34DC(model->_0c, (u32)model->_0c);
}

// TODO Name: counterpart of fn_80048D9C
void Unk80048728::fn_80048DC4(Unk80048B54 *node) {
    Unk80048D9C *model = (Unk80048D9C *)(node + 1);
    if (model->_10 != NULL) {
        fn_801E37F0(model->_10);
        model->_10 = NULL;
    }
}

// TODO Name: sets up the data of a particle node
void Unk80048728::fn_80048E04(Unk80048B54 *node) {
    Unk80048E04 *particle = (Unk80048E04 *)(node + 1);
    fixPointer(&particle->_08);
    particle->_0c = fn_80206D8C(particle->_08);
}

// TODO Name: counterpart of fn_80048E04
void Unk80048728::fn_80048E50(Unk80048B54 *node) {
    Unk80048E04 *particle = (Unk80048E04 *)(node + 1);
    if (particle->_0c != NULL) {
        fn_80206DF4(particle->_0c);
        particle->_0c = NULL;
    }
}

// TODO Name: sets up the texture of a program node
void Unk80048728::fn_80048E90(Unk80048B54 *node) {
    Unk80048E90 *program = (Unk80048E90 *)(node + 1);
    switch (program->_00) {
        case PROGRAM_EFFECT_FILTER:        break;
        case PROGRAM_EFFECT_BONE_FILL:     break;
        case PROGRAM_EFFECT_FALLING_LEAFS: break;
        case PROGRAM_EFFECT_ENV_MAP:       break;
        case PROGRAM_EFFECT_MOTION_BLUR:   break;
        case PROGRAM_EFFECT_BILLBOARD:     break;
        case PROGRAM_EFFECT_MODEL_BREAK:   break;
        case PROGRAM_EFFECT_NEEDLES:       {
            Unk8004C4D4 *needles = program->getData<Unk8004C4D4>();
            if (needles->_18 != NULL) {
                fixPointer(&needles->_18);
                needles->_1c = fn_8023D6CC(needles->_18);
            }
            break;
        }
        case PROGRAM_EFFECT_EXPAND: break;
        case PROGRAM_EFFECT_DECAL:  {
            Unk8004CC2C *decal = program->getData<Unk8004CC2C>();
            if (decal->_28 != NULL) {
                fixPointer(&decal->_28);
                decal->_2c = fn_8023D6CC(decal->_28);
                fn_8023E36C(decal->_2c, GX_REPEAT, GX_REPEAT);
            }
            break;
        }
        case PROGRAM_EFFECT_PROJECTION: {
            Unk8004D2F4 *projection = program->getData<Unk8004D2F4>();
            if (projection->_20 != NULL) {
                fixPointer(&projection->_20);
                projection->_24 = fn_8023D6CC(projection->_20);
                GXTexWrapMode wrapS = GX_CLAMP;
                if (projection->_00 & 1) {
                    wrapS = GX_REPEAT;
                }
                if (projection->_00 & 2) {
                    wrapS = GX_MIRROR;
                }
                GXTexWrapMode wrapT = GX_CLAMP;
                if (projection->_00 & 4) {
                    wrapT = GX_REPEAT;
                }
                if (projection->_00 & 8) {
                    wrapT = GX_MIRROR;
                }
                fn_8023E36C(projection->_24, wrapS, wrapT);
            }
            break;
        }
    }
}

// TODO Name: counterpart of fn_80048E90; the texture is not released
void Unk80048728::fn_80048FB4(Unk80048B54 *) {}

// TODO Name: called for the sound nodes
void Unk80048728::fn_80048FB8(Unk80048B54 *) {}

// TODO Name: called for the event nodes
void Unk80048728::fn_80048FBC(Unk80048B54 *) {}

// TODO Name: creates the flare of a lens flare node
void Unk80048728::fn_80048FC0(Unk80048B54 *node) {
    Unk80048FC0 *lensFlare = (Unk80048FC0 *)(node + 1);
    fixPointer(&lensFlare->_0c);
    lensFlare->_10 = GSlensFlare::fn_801E4970(lensFlare->_0c);
}

// TODO Name: counterpart of fn_80048FC0
void Unk80048728::fn_8004900C(Unk80048B54 *node) {
    Unk80048FC0 *lensFlare = (Unk80048FC0 *)(node + 1);
    if (lensFlare->_10 != 0) {
        GSlensFlare::fn_801E4BCC(lensFlare->_10, false);
        GSlensFlare::fn_801E4A84(lensFlare->_10);
        lensFlare->_10 = 0;
    }
}

// TODO Name: fn_80048208 and EftSeqNodeLensFlare::fn_800491FC take it as a duration
f32 Unk80048728::fn_80049058() {
    return _94->_1c;
}
