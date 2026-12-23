#include ".unsorted/8004D724.hpp"

#include "main.hpp"

#include <string.h>

#include "common.hpp"

// TODO Defined by a gs unit that has no header for it yet.
extern "C" void fn_8023EB58(void *arg0, void (*arg1)(), void (*arg2)(), s32 arg3, s32 arg4);

extern void *lbl_8063F778;

/* 0x8063EAF0 */ Unk8063EAF0 *lbl_8063EAF0;

// TODO Called once by main; creates the effect manager and registers its callbacks.
void fn_8004D724() {
    if (lbl_8063EAF0) {
        delete lbl_8063EAF0;
    }
    lbl_8063EAF0 = new Unk8063EAF0();
    fn_8023EB58(lbl_8063F778, fn_8004D814, fn_8004D848, 3, 0xc);
    fn_8004E920();
}

// TODO Accessor of the effect manager for the other units.
Unk8063EAF0 *fn_8004D80C() {
    return lbl_8063EAF0;
}

// TODO First callback registered by fn_8004D724, updates the effects.
void fn_8004D814() {
    if (lbl_8063EAF0) {
        lbl_8063EAF0->fn_8004D9D8(fn_8000739C());
    }
}

// TODO Second callback registered by fn_8004D724.
void fn_8004D848() {
    if (lbl_8063EAF0) {
        lbl_8063EAF0->fn_8004DA84();
    }
}

Unk8063EAF0::Unk8063EAF0() {
    _3510.fn_8004F12C();
    fn_8004D904();
}

// TODO Releases all files, particles and decals.
void Unk8063EAF0::fn_8004D904() {
    for (Unk80048728 *file = _0000; file != &_0000[48]; file++) {
        file->fn_8004879C();
    }
    fn_8004DCCC();
    _3510.fn_8004F300();
}

// TODO Releases the files and particles, except those of some fsys IDs.
void Unk8063EAF0::fn_8004D96C() {
    for (Unk80048728 *file = _0000; file != &_0000[48]; file++) {
        if (file->_8c != 0xc) {
            file->fn_8004879C();
        }
    }
    fn_8004DD24();
}

// TODO Updates all effects.
void Unk8063EAF0::fn_8004D9D8(f32 deltaTime) {
    for (Unk800478E4 *sequence = _1d40; sequence != &_1d40[48]; sequence++) {
        sequence->fn_80048350(deltaTime);
    }
    for (Unk8004DE88 *particle = _27c0; particle != &_27c0[32]; particle++) {
        if (particle->_34 & 1) {
            particle->fn_8004E5D4(deltaTime);
        }
    }
    _34c0.fn_8004ECE0(deltaTime);
    _3510.fn_8004F2A4(deltaTime);
}

// TODO Does nothing.
void Unk8063EAF0::fn_8004DA84() {}

// TODO Adds a user to the file with the given name; loads the file if needed.
Unk80048728 *Unk8063EAF0::fn_8004DA88(char *name) {
    for (Unk80048728 *file = _0000; file != &_0000[48]; file++) {
        if (file->_00 && strcmp(file->_08, name) == 0) {
            file->_88++;
            return file;
        }
    }
    Unk80048728 *file = fn_8004DC28();
    if (file && file->fn_80048864(name)) {
        file->_88++;
        return file;
    }
    return NULL;
}

// TODO Sets up an entry for a file of GScache, unless there is one already.
void Unk8063EAF0::fn_8004DB54(u32 fsysId, u32 fileId) {
    if (!fn_8004DBE8(fsysId, fileId)) {
        Unk80048728 *file = fn_8004DC28();
        if (file) {
            file->fn_80048908(fsysId, fileId);
        }
    }
}

// TODO Releases the entry of a file of GScache.
void Unk8063EAF0::fn_8004DBBC(u32 fsysId, u32 fileId) {
    Unk80048728 *file = fn_8004DBE8(fsysId, fileId);
    if (file) {
        file->fn_8004879C();
    }
}

// TODO Finds the entry of a file of GScache.
Unk80048728 *Unk8063EAF0::fn_8004DBE8(u32 fsysId, u32 fileId) {
    for (Unk80048728 *file = _0000; file != &_0000[48]; file++) {
        if (file->_00 && fsysId == file->_8c && fileId == file->_90) {
            return file;
        }
    }
    return NULL;
}

// TODO Finds a free file entry.
Unk80048728 *Unk8063EAF0::fn_8004DC28() {
    for (Unk80048728 *file = _0000; file != &_0000[48]; file++) {
        if (!file->_00) {
            return file;
        }
    }
    return NULL;
}

// TODO Finds a free particle and gives it a new handle.
Unk8004DE88 *Unk8063EAF0::fn_8004DC50() {
    for (Unk8004DE88 *particle = _27c0; particle != &_27c0[32]; particle++) {
        if (!(particle->_34 & 1)) {
            particle->fn_8004DF4C();
            return particle;
        }
    }
    return NULL;
}

// TODO Releases a particle.
void Unk8063EAF0::fn_8004DCAC(Unk8004DE88 *particle) {
    if (particle && particle->_34 & 1) {
        particle->fn_8004DF78();
    }
}

// TODO Releases all particles.
void Unk8063EAF0::fn_8004DCCC() {
    for (Unk8004DE88 *particle = _27c0; particle != &_27c0[32]; particle++) {
        if (particle->_34 & 1) {
            particle->fn_8004DF78();
        }
    }
}

// TODO Releases the particles, except those of some fsys IDs.
void Unk8063EAF0::fn_8004DD24() {
    for (Unk8004DE88 *particle = _27c0; particle != &_27c0[32]; particle++) {
        if (particle->_34 & 1 && particle->_44 != 0xc && (particle->_44 < 100 || particle->_44 > 115)) {
            particle->fn_8004DF78();
        }
    }
}

// TODO Finds a free sequence.
Unk800478E4 *Unk8063EAF0::fn_8004DD98() {
    for (Unk800478E4 *sequence = _1d40; sequence != &_1d40[48]; sequence++) {
        if (!(sequence->_00 & 1)) {
            return sequence;
        }
    }
    return NULL;
}

// TODO Releases a sequence, and its file if nothing else uses it.
void Unk8063EAF0::fn_8004DDCC(Unk800478E4 *sequence) {
    if (sequence && sequence->_00 & 1) {
        Unk80048728 *file = sequence->_24;
        sequence->fn_80047AA8();
        if (--file->_88 == 0) {
            file->fn_8004879C();
        }
    }
}

// TODO Finds the particle with the given handle.
Unk8004DE88 *Unk8063EAF0::fn_8004DE28(u32 handle) {
    for (int i = 0; i < 32; i++) {
        if (handle == _27c0[i]._50) {
            return &_27c0[i];
        }
    }
    return NULL;
}
