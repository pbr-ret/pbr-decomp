#include ".unsorted/800478C0.hpp"

#include ".unsorted/80032FE8.hpp"
#include ".unsorted/80036F88.hpp"
#include ".unsorted/80048728.hpp"
#include ".unsorted/80049084.hpp"
#include ".unsorted/8004ACF4.hpp"
#include ".unsorted/8004D724.hpp"

#include "common.hpp"

// The index of a node in the nodes of its sequence
static inline u16 getIndex(const eftseq::EftSeqNode *node) {
    return node->_14 != NULL ? node->_14->_08 : 0;
}

Unk800478C0::Unk800478C0() {
    _00 = NULL;
    _04 = NULL;
    _08 = NULL;
    _0c = 0;
    _10 = 0;
    _14 = 0.f;
}

Unk800478E4::Unk800478E4() {
    _00 = 0;
    _2c = NULL;
    _30 = NULL;
    _20 = 0;
    _1c = 0.f;
    _0c = 0.f;
}

Unk800478E4::~Unk800478E4() {
    fn_80047AA8();
}

// TODO Name; makes the sequence play the file
void Unk800478E4::fn_8004795C(Unk80048728 *file) {
    fn_80047AA8();
    _24 = file;
    _00 |= 1 << 0;
    _04 = file->getTrackCount();
    _08 = _24->getNodeCount();
    _2c = new Unk800478C0[_04];
    _30 = new eftseq::EftSeqNode *[_08];
    for (u32 i = 0; i < _08; i++) {
        _30[i] = NULL;
    }
}

// TODO Name; EftSeqNodeModel::fn_8004819C calls it with the index in the data of its node
eftseq::EftSeqNode *Unk800478E4::fn_80047A48(u16 index) {
    for (u32 i = 0; i < _08; i++) {
        if (index == getIndex(_30[i])) {
            return _30[i];
        }
    }
    return NULL;
}

// TODO Name; empties the sequence, so that it can play another file
void Unk800478E4::fn_80047AA8() {
    _00 &= ~(1 << 0);
    if (_2c != NULL) {
        delete[] _2c;
        _2c = NULL;
    }
    if (_30 != NULL) {
        for (u32 i = 0; i < _08; i++) {
            delete _30[i];
        }
        delete[] _30;
        _30 = NULL;
    }
    _2c = NULL;
    _00 = 0;
    _34 = NULL;
}

// TODO Name; makes the sequence play a file of the disc
BOOL Unk800478E4::fn_80047B7C(char *fileName) {
    Unk80048728 *file = fn_8004D80C()->fn_8004DA88(fileName);
    if (file != NULL) {
        fn_8004795C(file);
        return TRUE;
    }
    return FALSE;
}

// TODO Name; makes the sequence play a file of an fsys archive
BOOL Unk800478E4::fn_80047BDC(u32 fsysId, u32 fileId) {
    Unk80048728 *file = fn_8004D80C()->fn_8004DBE8(fsysId, fileId);
    if (file != NULL) {
        fn_8004795C(file);
        return TRUE;
    }
    return FALSE;
}

static inline eftseq::EftSeqNode *createNode(const Unk80048B54 *data) {
    switch (data->_0a) {
        case EFT_SEQ_NODE:            return new eftseq::EftSeqNode;
        case EFT_SEQ_NODE_MODEL:      return new eftseq::EftSeqNodeModel;
        case EFT_SEQ_NODE_PARTICLE:   return new eftseq::EftSeqNodeParticle;
        case EFT_SEQ_NODE_PROGRAM:    return new eftseq::EftSeqNodeProgram;
        case EFT_SEQ_NODE_SOUND:      return new eftseq::EftSeqNodeSound;
        case EFT_SEQ_NODE_EVENT:      return new eftseq::EftSeqNodeEvent;
        case EFT_SEQ_NODE_LENS_FLARE: return new eftseq::EftSeqNodeLensFlare;
        default:                      return new eftseq::EftSeqNode;
    }
}

// TODO Name; creates the nodes of a track, and lowers firstStart to the start time of the first one
void Unk800478E4::fn_80047C4C(
    Unk80048B54 *data, Unk8004879C *track, Unk80036F88 *pokemon, u32 trackIndex, f32 *firstStart, f32 time) {
    for (; data != NULL; data = data->_20) {
        eftseq::EftSeqNode *node = createNode(data);
        _30[data->_08] = node;
        node->fn_80049128(data, this);
        node->_20 = trackIndex;
        f32 start;
        if (data->_0e == 1) {
            start = time + data->_10 * node->fn_800491FC();
            start += data->_14;
            switch (data->_0f) {
                case 1: start += fn_80039E80(pokemon, track->_05, data->_18); break;
                case 2: break;
            }
        } else {
            start = time + data->_10 * node->fn_800491FC();
            start -= data->_14;
            switch (data->_0f) {
                case 1: start += fn_80039E80(pokemon, track->_05, data->_18); break;
                case 2: break;
            }
        }
        node->_0c = start;
        if (*firstStart > start) {
            *firstStart = start;
        }
        if (data->_28 != NULL) {
            fn_80047C4C(data->_28, track, pokemon, trackIndex, firstStart, start);
        }
    }
}

// TODO Name; creates the nodes of the sequence for a pokemon, which can be NULL
void Unk800478E4::fn_80047EE4(Unk80036F88 *pokemon) {
    f32 time = 0.f;
    bool isWaiting = false;
    bool isSkipped = false;
    s32 i = 0;
    Unk8004879C *track = _24->_98;
    for (; track != NULL; i++, track = track->_0c) {
        Unk800478C0 *state = &_2c[i];
        if (isWaiting) {
            isWaiting = false;
            state->_10 |= 1 << 0;
        }
        if (isSkipped) {
            state->_10 |= 1 << 2;
        }
        state->_0c = i;
        if (track->_08 != NULL) {
            state->_04 = state - 1;
        }
        if (track->_0c != NULL) {
            state->_08 = state + 1;
        }
        state->_00 = track;
        if (track->_10 != NULL) {
            f32 firstStart = 100000000.f;
            fn_80047C4C(track->_10, track, pokemon, i, &firstStart, time);
            state->_18 = firstStart;
        }
        track->_18 = time;
        state->_14 = time;
        state->_1c = 0.f;
        state->_20 = 0.f;
        if (track->_05 == 0x11 || track->_05 == 0x12) {
            time = 0.f;
            isWaiting = true;
            isSkipped = true;
            state->_10 |= 1 << 1;
        } else if (pokemon != NULL) {
            if (track->_05 == 0 && pokemon->_50C == 1) {
                if ((pokemon->_00 & 0x1000) && fn_8003DFC0(pokemon)) {
                    track->_05 = 10;
                }
            } else if (track->_05 == 10 && pokemon->_50C == 1) {
                if (!(pokemon->_00 & 0x1000)) {
                    track->_05 = 0;
                }
            }
            time += fn_80039E80(pokemon, track->_05, -1);
        }
    }
    for (u32 i = 0; i < _08; i++) {
        if (_30[i] != NULL) {
            _30[i]->fn_8004819C();
        }
    }
    _10 = 1000000000000.f;
    for (u32 i = 0; i < _24->getNodeCount(); i++) {
        eftseq::EftSeqNode *node = _30[i];
        if (!(_2c[node->_20]._10 & (1 << 0))) {
            f32 start = node->_0c;
            if (_10 > start) {
                _10 = start;
            }
        }
    }
    _34 = pokemon;
}

// TODO Name; only EftSeqNodeModel overrides it, to find the node "attach_esn" that carries it
void eftseq::EftSeqNode::fn_8004819C() {}

// TODO Name; the camera of the viewport the sequence is shown in
GScamera *Unk800478E4::fn_800481A0() {
    Unk80035380 *viewport = fn_80033B7C(fn_80033088(), _20);
    if (viewport == NULL) {
        return NULL;
    }
    return fn_80035970(viewport);
}

// TODO Name; plays the sequence from its first node
void Unk800478E4::fn_800481EC() {
    if (_10 < 0.f) {
        fn_80048208(_10);
    } else {
        fn_80048208(0.f);
    }
}

// TODO Name; plays the sequence from a time
void Unk800478E4::fn_80048208(f32 time) {
    _0c = time;
    _00 = (_00 | (1 << 1)) & ~((1 << 2) | (1 << 3));
    _28 = _2c;
    if (time > 0.f) {
        _28->_20 = time;
    }
    if (_34 != NULL) {
        _28->_1c = _34->_D80;
    }
    _14 = 0.f;
    _18 = 0.f;
    _1c = _24->fn_80049058();
}

// TODO Name; whether the sequence plays, or FALSE when arg1 is not 0
BOOL Unk800478E4::fn_8004828C(s32 arg1) {
    switch (arg1) {
        case 0:  return (_00 >> 1) & 1;
        default: return FALSE;
    }
}

// TODO Name; stops the sequence
void Unk800478E4::fn_800482AC() {
    if (_00 != 0) {
        for (u32 i = 0; i < _24->getNodeCount(); i++) {
            if (_30[i] != NULL) {
                _30[i]->fn_80049280();
            }
        }
        _00 &= ~(1 << 1);
        _14 = 0.f;
    }
}

static inline Unk8004879C *getTrack(const Unk800478C0 *state) {
    return state->_00;
}

static inline f32 getAnimationTime(const Unk800478C0 *state) {
    return state->_20;
}

static inline f32 getStartTime(const Unk800478C0 *state) {
    return state->_14;
}

static inline f32 getStartTime(const eftseq::EftSeqNode *node) {
    return node->_0c;
}

// Gives the sequence back to the pool
static inline void freeSequence(Unk800478E4 *sequence) {
    Unk8063EAF0 *manager = fn_8004D80C();
    if (manager != NULL) {
        manager->fn_8004DDCC(sequence);
    }
}

// TODO Name; the update of each frame: plays the animations and the nodes, and ends the sequence after the last one
void Unk800478E4::fn_80048350(f32 deltaTime) {
    if (!(_00 & (1 << 1))) {
        return;
    }
    if (_34 != NULL && _34->_C04 == NULL) {
        return;
    }
    if (_1c > 0.f) {
        _1c -= deltaTime;
        if (_1c <= 0.f) {
            fn_800482AC();
            if (_00 & (1 << 5)) {
                freeSequence(this);
                return;
            }
            return;
        }
    }
    _0c += deltaTime;
    if (_18 > 0.f) {
        _18 -= deltaTime;
        if (_18 <= 0.f) {
            _00 |= 1 << 3;
        }
    }
    f32 blendDuration = _34 != NULL ? _34->_D80 : 0.f;
    if (_34 != NULL && !(_00 & (1 << 16)) && _28 != NULL && _0c >= _14 + getStartTime(_28)) {
        bool isReady = true;
        if (_28->_10 & (1 << 0)) {
            if (_00 & (1 << 3)) {
                u8 kind = _28->_00->_05;
                s32 section = 0;
                if (_28->_00->_00 & (1 << 1)) {
                    section = 1;
                }
                if (_28->_00->_00 & (1 << 2)) {
                    section = 2;
                }
                f32 start = fn_80039E80(_34, kind, section);
                f32 end = fn_80039E80(_34, kind, section + 1);
                _28->_20 = start;
                _28->_1c = 0.4f * (end - start);
                _14 += -start;
                _28->_10 &= ~(1 << 2);
                _00 &= ~(1 << 3);
            } else {
                isReady = false;
            }
        }
        if (isReady) {
            _34->_D80 = _28->_1c;
            if ((_00 & (1 << 4)) || fn_800394F0(_34) != getTrack(_28)->_05) {
                fn_80039200(_34, getTrack(_28)->_05, getAnimationTime(_28));
            }
            _34->_D80 = blendDuration;
            _28 = _28->_08;
        }
    }
    for (u32 i = 0; i < _24->getNodeCount(); i++) {
        eftseq::EftSeqNode *node = _30[i];
        if (!(_2c[node->_20]._10 & (1 << 2)) && _0c >= _14 + getStartTime(node)) {
            if (!(node->_08 & (1 << 0)) && !(node->_08 & (1 << 1))) {
                node->fn_80049218();
            }
        }
    }
    BOOL hasNodes = FALSE;
    for (u32 i = 0; i < _24->getNodeCount(); i++) {
        eftseq::EftSeqNode *node = _30[i];
        if (node->_08 & (1 << 0)) {
            node->fn_800492B0(deltaTime);
        }
        if (!(node->_08 & (1 << 1))) {
            hasNodes = TRUE;
        }
    }
    if (!hasNodes) {
        fn_800482AC();
        if (_00 & (1 << 5)) {
            freeSequence(this);
        }
    }
}
