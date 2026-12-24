#include ".unsorted/80044F28.hpp"

#include ".unsorted/80032FE8.hpp"
#include ".unsorted/80035CB0.hpp"
#include ".unsorted/80036F88.hpp"
#include ".unsorted/8003E03C.hpp"
#include ".unsorted/8004DE88.hpp"
#include ".unsorted/8011C974.hpp"
#include ".unsorted/8038F1CC.hpp"
#include "gs/GScache.hpp"
#include "gs/GShierarchyModule.hpp"
#include "gs/GSobject.hpp"
#include "gs/GSscene.hpp"
#include "gs/GSthread.hpp"
#include "gs/scene/GSlensFlare.hpp"
#include "gs/scene/GSparticle.hpp"

#include <string.h>

#include "common.hpp"

/* 0x8063EAB8 */ static Unk8063EAB8 *lbl_8063EAB8;

static inline void makeNonzero(f32 &value) {
    if (value < EPSILON && value > -EPSILON) {
        value = (value < 0.f) ? -EPSILON : EPSILON;
    }
}

// TODO Replace with accessors of GSnull once its header has them.
class NodeAccess : public GSnull {
public:
    static u16 &getFlags(GSnull *node) {
        return static_cast<NodeAccess *>(node)->mFlags;
    }

    static void setLocalTranslation(GSnull *node, const GSvec &translation) {
        static_cast<NodeAccess *>(node)->mLocalTranslation = translation;
        node->markNeedsUpdate(true);
    }

    static void setLocalRotation(GSnull *node, const GSquat &rotation) {
        static_cast<NodeAccess *>(node)->mLocalRotationQuat = rotation;
        getFlags(node) &= ~FLAG_UPDATE_LOCAL_ROTATION_QUAT;
        node->markNeedsUpdate(true);
    }

    static void setLocalScale(GSnull *node, const GSvec &scale) {
        GSvec &localScale = static_cast<NodeAccess *>(node)->mLocalScale;
        localScale = scale;
        makeNonzero(localScale.x);
        makeNonzero(localScale.y);
        makeNonzero(localScale.z);
        node->markNeedsUpdate(true);
    }
};

static inline GSscene *getScene(const Unk80036F88 *object) {
    return object->_C00;
}

static inline u16 getSceneObjectCount(const GSscene *scene) {
    return scene->getObjectCount();
}

static inline u8 getPart(const Unk8003E910 *model, u8 index) {
    return model->_018[index]._01;
}

static inline Unk8003E910 *getModel(Unk80036F88 *object) {
    return &object->_51C._008;
}

static inline void startParticle(GSparticle *particle, f32 delay) {
    particle->_104 = (particle->_104 | (1 << 0)) & ~((1 << 1) | (1 << 2));
    particle->_108 = delay;
}

Unk80044F28::Unk80044F28() {
    _40 = false;
    for (s32 i = 0; i < 2; i++) {
        _41[i] = false;
    }
    _10 = false;
    for (s32 i = 0; i < 2; i++) {
        _11[i] = false;
    }
    fn_80044F74();
}

// TODO Name; empties the place
void Unk80044F28::fn_80044F74() {
    _04 = NULL;
    for (s32 i = 0; i < 2; i++) {
        _08[i] = NULL;
    }
    _3c = 0;
    _3e = 0;
    _43 = 0;
    _3f = false;
    _40 = false;
    for (s32 i = 0; i < 2; i++) {
        _41[i] = false;
    }
    _10 = false;
    for (s32 i = 0; i < 2; i++) {
        _11[i] = false;
    }
}

// TODO Name; whether the place is in use
bool Unk80044F28::fn_80044FB0() {
    return _3f;
}

// TODO Name; the number of pokemon
s32 Unk80044F28::fn_80044FB8() {
    s32 count = 0;
    for (s32 i = 0; i < 2; i++) {
        if (_08[i] != NULL) {
            count++;
        }
    }
    return count;
}

// TODO Name; fills the place with objects that it does not free
void Unk80044F28::fn_80044FE4(s32 index, Unk80036F88 *trainer, Unk80036F88 *pokemon0, Unk80036F88 *pokemon1) {
    _3f = true;
    _00 = index;
    _04 = trainer;
    _08[0] = pokemon0;
    _08[1] = pokemon1;
    _40 = false;
    _41[0] = false;
    _41[1] = false;
}

// TODO Name; frees the objects that the place created
void Unk80044F28::fn_80045010() {
    if (_3f) {
        if (_40) {
            fn_8003CF0C(_04);
            _04 = NULL;
            _40 = false;
        }
        fn_8004506C();
    }
}

// TODO Name; frees the pokemon that the place created
void Unk80044F28::fn_8004506C() {
    for (s32 i = 0; i < 2; i++) {
        if (_41[i]) {
            fn_8003CF0C(_08[i]);
            _08[i] = NULL;
            _41[i] = false;
        }
    }
}

// TODO Name; creates the trainer
void Unk80044F28::fn_800450D8(s32 index, u16 trainer, s32 arg3, s8 arg4, u8 *parts) {
    fn_8003CF0C(_04);
    _04 = fn_8003E1BC(fn_8003E15C());
    if (_04 != NULL) {
        fn_8003D0C0(_04, trainer, arg3, arg4, parts);
        _04->_50C = 2;
        _40 = true;
    }
    _10 = false;
    _3f = true;
    _00 = index;
}

// TODO Name; creates the trainer again, with the same parts
// TODO Does not match yet: the original compares _50C as unsigned, a switch compares it as signed here.
void Unk80044F28::fn_80045174(s32 index, s32 arg2) {
    Unk80036F88 *old = _04;
    if (old == NULL) {
        return;
    }
    switch (old->_50C) {
        case 2: {
            u8 parts[10];
            u16 trainer = old->_51C._000;
            s8 arg4 = old->_51C._005;
            for (s32 i = 0; i < 10; i++) {
                parts[i] = getPart(getModel(old), i);
            }
            fn_8003CF0C(_04);
            _04 = fn_8003E1BC(fn_8003E15C());
            if (_04 != NULL) {
                fn_8003D0C0(_04, trainer, arg2, arg4, parts);
                _04->_50C = 2;
                _40 = true;
            }
            _10 = false;
            _3f = true;
            _00 = index;
            break;
        }
    }
}

// TODO Name; creates a pokemon
void Unk80044F28::fn_800452F8(s32 slot, u16 species, u8 arg3, u16 arg4, u8 arg5, u32 spotOffsets) {
    fn_8003CF0C(_08[slot]);
    _08[slot] = fn_8003E1BC(fn_8003E15C());
    if (_08[slot] != NULL) {
        fn_8003CF54(_08[slot], species, arg3, arg4, arg5, spotOffsets);
        _41[slot] = true;
    }
    _11[slot] = false;
    _3f = true;
}

// TODO Name; sets where fn_8004546C puts the trainer
void Unk80044F28::fn_8004539C(const GSvec *position) {
    if (position != NULL) {
        _14 = *position;
    }
}

// TODO Name; sets where fn_800454C8 puts the pokemon
void Unk80044F28::fn_800453C0(const GSvec *position0, const GSvec *position1) {
    if (position0 != NULL) {
        _20[0] = *position0;
    }
    if (position1 != NULL) {
        _20[1] = *position1;
    }
}

// TODO Name; the position of the trainer
void Unk80044F28::fn_80045404(GSvec *position) {
    if (position != NULL) {
        *position = _14;
    }
}

// TODO Name; the positions of the pokemon
void Unk80044F28::fn_80045428(GSvec *position0, GSvec *position1) {
    if (position0 != NULL) {
        *position0 = _20[0];
    }
    if (position1 != NULL) {
        *position1 = _20[1];
    }
}

// TODO Name; moves the trainer to its position
void Unk80044F28::fn_8004546C() {
    GSvec rotation(0.f, _38, 0.f);
    if (_04 != NULL) {
        fn_8003881C(_04, &_14);
        fn_80038AD0(_04, &rotation);
    }
}

// TODO Name; moves the pokemon to their positions
void Unk80044F28::fn_800454C8() {
    GSvec rotation(0.f, _38, 0.f);
    for (s32 i = 0; i < 2; i++) {
        if (_08[i] != NULL) {
            fn_8003881C(_08[i], &_20[i]);
            fn_80038AD0(_08[i], &rotation);
        }
    }
}

// TODO Name; creates the field once
void fn_80045550() {
    if (lbl_8063EAB8 == NULL) {
        lbl_8063EAB8 = new Unk8063EAB8;
    }
}

// TODO Name; the field, or NULL before fn_80045550
Unk8063EAB8 *fn_80045590() {
    return lbl_8063EAB8;
}

Unk8063EAB8::Unk8063EAB8() {
    fn_800455F8(this);
}

// TODO Name; empties the field
void fn_800455F8(Unk8063EAB8 *arg0) {
    for (s32 i = 0; i < 4; i++) {
        arg0->_00C[i].fn_80044F74();
    }
    arg0->_000 = 1;
    arg0->_124 = 1;
    arg0->_11e = 0;
    arg0->_120 = 0;
    arg0->_128 = 0;
    arg0->_008 = NULL;
    arg0->_164 = NULL;
    arg0->_168 = 0;
    arg0->_11c = 0;
    memset(arg0->_12c, 0, sizeof(arg0->_12c));
    memset(arg0->_13c, 0, sizeof(arg0->_13c));
    memset(arg0->_14c, 0, sizeof(arg0->_14c));
    memset(arg0->_15c, 0, sizeof(arg0->_15c));
}

// TODO Name; empties the places and frees the objects that they created
void fn_800456BC(Unk8063EAB8 *arg0) {
    for (s32 i = 0; i < 4; i++) {
        arg0->_00C[i].fn_80045010();
        arg0->_00C[i].fn_80044F74();
    }
    arg0->_11e = 0;
    arg0->_120 = 0;
}

// TODO Name; fills a place with objects that the field does not free
void fn_80045728(Unk8063EAB8 *arg0, s32 index, Unk80036F88 *trainer, Unk80036F88 *pokemon0, Unk80036F88 *pokemon1) {
    if (index >= 0 && index <= 3) {
        arg0->_00C[index].fn_80044FE4(index, trainer, pokemon0, pokemon1);
        arg0->_11e++;
    }
}

// TODO Name; creates the trainer of a place
void fn_8004577C(Unk8063EAB8 *arg0, s32 index, u16 arg2, s32 arg3, s32 arg4, u8 *arg5) {
    if (index >= 0 && index <= 3) {
        arg0->_00C[index].fn_800450D8(index, arg2, arg3, arg4, arg5);
        arg0->_11e = 0;
        for (s32 i = 0; i < 4; i++) {
            if (arg0->_00C[i].fn_80044FB0()) {
                arg0->_11e++;
            }
        }
    }
}

// TODO Name; creates the trainer of a place again
void fn_80045814(Unk8063EAB8 *arg0, s32 index, s32 arg2) {
    if (index >= 0 && index <= 3) {
        arg0->_00C[index].fn_80045174(index, arg2);
    }
}

// TODO Name; whether fn_80045864 was called since the trainer was created
bool fn_80045838(const Unk8063EAB8 *arg0, s32 index) {
    if (index < 0 || index > 3) {
        return false;
    }
    return arg0->_00C[index & 3]._10;
}

// TODO Name; marks the trainer of a place, for fn_80045838
void fn_80045864(Unk8063EAB8 *arg0, s32 index, s32 arg2) {
    if (index < 0 || index > 3) {
        return;
    }
    arg0->_00C[index & 3]._10 = true;
}

// TODO Name; creates the pokemon of a battler
void fn_80045890(Unk8063EAB8 *arg0, s32 index, u16 species, u8 arg3, u16 arg4, u8 arg5, u32 spotOffsets) {
    Unk80035CB0 *battle = fn_80035D9C();
    if (index < 0 || index > 3) {
        return;
    }
    Unk80044F28 *place;
    s32 slot;
    if (arg0->_11e == 2) {
        place = &arg0->_00C[index & 1];
        slot = (index >> 1) & 1;
    } else if (arg0->_11e == 4) {
        place = &arg0->_00C[index];
        slot = 0;
    } else {
        return;
    }
    place->fn_800452F8(slot, species, arg3, arg4, arg5, spotOffsets);
    fn_80036CEC(battle, index);
}

// TODO Name; whether fn_800459C8 was called since the pokemon was created
bool fn_8004595C(const Unk8063EAB8 *arg0, s32 index) {
    if (index < 0 || index > 3) {
        return false;
    }
    const Unk80044F28 *place;
    s32 slot;
    if (arg0->_11e == 2) {
        place = &arg0->_00C[index & 1];
        slot = (index >> 1) & 1;
    } else if (arg0->_11e == 4) {
        place = &arg0->_00C[index];
        slot = 0;
    } else {
        return false;
    }
    return place->_11[slot];
}

// TODO Name; marks the pokemon of a battler, for fn_8004595C
void fn_800459C8(Unk8063EAB8 *arg0, s32 index, s32 arg2) {
    if (index < 0 || index > 3) {
        return;
    }
    Unk80044F28 *place;
    s32 slot;
    if (arg0->_11e == 2) {
        place = &arg0->_00C[index & 1];
        slot = (index >> 1) & 1;
    } else if (arg0->_11e == 4) {
        place = &arg0->_00C[index];
        slot = 0;
    } else {
        return;
    }
    place->_11[slot] = true;
}

// TODO Name; creates the pokemon of all battlers
void fn_80045A30(Unk8063EAB8 *arg0, BOOL visible) {
    Unk80035CB0 *battle = fn_80035D9C();
    for (s32 i = 0; i < 4; i++) {
        const Unk80036D14 *battler = fn_80036D14(battle, i);
        if (battler->_00 != 0) {
            fn_80045890(arg0, i, battler->_00, battler->_04, battler->_02, battler->_05, battler->_0C);
            GSthreadManager::sInstance->sleepCurrentThread();
            Unk80036F88 *pokemon = fn_80045B00(arg0, i, 0);
            if (!visible && pokemon != NULL) {
                fn_80037D2C(pokemon, FALSE);
            }
        }
    }
    fn_80045CFC(arg0, 1);
}

// TODO Name; 0x100 stands for the field, 0x101 for _004, and 0x80 to 0x83 for the trainers
Unk80036F88 *fn_80045B00(const Unk8063EAB8 *arg0, s32 arg1, s32 arg2) {
    Unk80036F88 *object = NULL;
    if (arg1 == 0x100) {
        return arg0->_008;
    }
    if (arg1 == 0x101) {
        return arg0->_004;
    }
    if (arg1 & 0x80) {
        return arg0->_00C[arg1 & 3]._04;
    }
    if (arg0->_11e == 2) {
        object = arg0->_00C[arg1 & 1]._08[(arg1 >> 1) & 1];
    } else if (arg0->_11e == 4) {
        object = arg0->_00C[arg1 & 3]._08[0];
    }
    return object;
}

// TODO Name; where the trainer of a place stands; also moves the trainer there
BOOL fn_80045B88(Unk8063EAB8 *arg0, u32 index, GSvec *position, f32 *yaw) {
    Unk80044F28 *place = &arg0->_00C[index & 3];
    if (place == NULL) {
        return FALSE;
    }
    if (!place->fn_80044FB0()) {
        return FALSE;
    }
    place->fn_80045404(position);
    place->fn_8004546C();
    *yaw = place->_38;
    return TRUE;
}

// TODO Name; where the pokemon of a battler stands; arg4 computes the places again first
BOOL fn_80045C18(Unk8063EAB8 *arg0, s32 index, GSvec *position, f32 *yaw, BOOL arg4) {
    if (arg4) {
        fn_80045CFC(arg0, 0);
    }
    if (arg0->_11e == 4) {
        Unk80044F28 *place = &arg0->_00C[index];
        place->fn_80045428(position, NULL);
        *yaw = place->_38;
    } else if (arg0->_11e == 2) {
        Unk80044F28 *place = &arg0->_00C[index & 1];
        *yaw = place->_38;
        if (index & 2) {
            place->fn_80045428(NULL, position);
        } else {
            place->fn_80045428(position, NULL);
        }
    } else {
        return FALSE;
    }
    return TRUE;
}

// TODO Name; places the trainers and the pokemon from the size of the largest pokemon, and moves them if arg1 is not 0
void fn_80045CFC(Unk8063EAB8 *arg0, s32 arg1) {
    s32 j;
    s32 i;
    f32 yaw;
    s32 largest;
    f32 scale = 1.f;
    s32 count;
    if (fn_8003E15C() != NULL) {
        largest = -1;
        for (i = 0; i < 4; i++) {
            Unk80044F28 *place = &arg0->_00C[i];
            if (place->fn_80044FB0()) {
                for (j = 0; j < 2; j++) {
                    if (place->_08[j] != NULL) {
                        s32 size = fn_800396D4(place->_08[j]);
                        if (largest < size) {
                            largest = size;
                        }
                    }
                }
            }
        }
        if (largest <= 2) {
            scale = 0.875f;
        }
        if (largest == 3) {
            scale = 1.f;
        }
        if (largest == 4) {
            scale = 1.4f;
        }
        if (largest == 5) {
            scale = 1.8f;
        }
        if (largest >= 6) {
            scale = 2.4f;
        }
        arg0->_124 = largest;
        if (largest < 1) {
            arg0->_124 = 1;
        }
    }
    for (s32 placeIndex = 0; placeIndex < 4; placeIndex++) {
        Unk80044F28 *place = &arg0->_00C[placeIndex];
        if (!place->fn_80044FB0()) {
            continue;
        }
        GSvec trainer(0.f, 0.f, 0.f);
        GSvec pokemon(0.f, 0.f, 0.f);
        if ((placeIndex & 1) == 0) {
            trainer.z = 70.f * -scale;
            pokemon.z = 40.f * -scale;
            yaw = 0.f;
        } else {
            trainer.z = 70.f * scale;
            pokemon.z = 40.f * scale;
            yaw = PI;
        }
        count = 0;
        if (arg0->_00C[placeIndex & 1].fn_80044FB0()) {
            count = 1;
        }
        if (arg0->_00C[(placeIndex & 1) | 2].fn_80044FB0()) {
            count++;
        }
        if (count == 1) {
            trainer.x = 0.f;
        } else if (count == 2) {
            s32 index = placeIndex & 3;
            if (index == 0 || index == 3) {
                trainer.x = 30.f * scale;
            } else {
                trainer.x = 30.f * -scale;
            }
        }
        pokemon.x = trainer.z;
        switch (place->fn_80044FB8()) {
            case 1:
                if (arg0->_000 == 0) {
                    pokemon.x = 0.f;
                    trainer.x += -15.f * scale;
                } else if (arg0->_000 == 2) {
                    s32 index = placeIndex & 3;
                    pokemon.x = trainer.x;
                    if (index == 0 || index == 3) {
                        trainer.x += -15.f * scale;
                    } else {
                        trainer.x += -15.f * -scale;
                    }
                }
                place->fn_8004539C(&trainer);
                place->fn_800453C0(&pokemon, &pokemon);
                place->_38 = yaw;
                break;
            case 2: {
                GSvec other = pokemon;
                if (arg0->_000 == 0) {
                    pokemon.x = trainer.x;
                } else {
                    pokemon.x = trainer.x + 30.f * scale;
                    other.x = trainer.x - 30.f * scale;
                }
                place->fn_8004539C(&trainer);
                if ((placeIndex & 1) != 0) {
                    place->fn_800453C0(&other, &pokemon);
                } else {
                    place->fn_800453C0(&pokemon, &other);
                }
                place->_38 = yaw;
                break;
            }
            default: place->fn_8004539C(&trainer); break;
        }
    }
    if (arg1 != 0) {
        for (s32 placeIndex = 0; placeIndex < arg0->_11e; placeIndex++) {
            if (arg0->_00C[placeIndex].fn_80044FB0()) {
                arg0->_00C[placeIndex].fn_8004546C();
                arg0->_00C[placeIndex].fn_800454C8();
            }
        }
    }
    fn_800469E4(arg0);
}

// TODO Name; loads the model of the field
void fn_80046104(Unk8063EAB8 *arg0, u32 fsysId, u32 fileId) {
    Unk8063EA80 *objects = fn_8003E15C();
    if (objects != NULL) {
        if (arg0->_008 != NULL) {
            fn_8003E238(objects, arg0->_008);
        }
        arg0->_008 = fn_8003E1BC(objects);
        if (arg0->_008 != NULL) {
            fn_80037924(arg0->_008, fsysId, fileId);
            arg0->_008->_50C = 3;
            arg0->_008->_C68 = 0x100;
            if (arg0->_008->_C00 != NULL) {
                GShierarchyModule::setCurrentScene(arg0->_008->_C00);
            }
        }
    }
}

// TODO Name; frees the model of the field and the particles
void fn_800461B8(Unk8063EAB8 *arg0) {
    Unk8063EA80 *objects = fn_8003E15C();
    if (objects == NULL) {
        return;
    }
    fn_80046860(arg0);
    if (arg0->_164 != NULL) {
        delete arg0->_164;
        arg0->_164 = NULL;
    }
    for (s32 i = 0; i < 2; i++) {
        if (arg0->_15c[i] != NULL) {
            delete arg0->_15c[i];
            arg0->_15c[i] = NULL;
        }
    }
    if (arg0->_008 != NULL) {
        fn_8003E238(objects, arg0->_008);
        arg0->_008 = NULL;
    }
}

// TODO Name; whether the volume belongs to the model of the field
// TODO Does not match yet: the same instructions, with other registers for the scene, the counts and the object.
BOOL fn_8004628C(Unk8063EAB8 *arg0, GSvolume *volume) {
    if (arg0->_008 == NULL) {
        return FALSE;
    }
    GSscene *scene = getScene(arg0->_008);
    if (scene == NULL) {
        return FALSE;
    }
    u16 objectCount = getSceneObjectCount(scene);
    for (u16 i = 0; i < objectCount; i++) {
        GSobject *object = scene->getObject(i);
        if (object == NULL) {
            return FALSE;
        }
        u16 volumeCount = object->getVolumeCount();
        for (u16 j = 0; j < volumeCount; j++) {
            if (volume == object->getVolume(j)) {
                return TRUE;
            }
        }
    }
    return FALSE;
}

// TODO Name; starts the particles _164
void fn_800463B4(Unk8063EAB8 *arg0) {
    if (arg0->_164 == NULL) {
        void *file = GScache::getCachedFile(12, 0x20FE0E00);
        if (file != NULL) {
            arg0->_164 = new GSparticle(file);
            startParticle(arg0->_164, 0.f);
        }
    }
}

// TODO Name; ends the particles _164
void fn_80046458(Unk8063EAB8 *arg0) {
    if (arg0->_164 != NULL) {
        delete arg0->_164;
        arg0->_164 = NULL;
    }
}

// TODO Name; starts particles under a pokemon, at its size
void fn_800464B0(Unk8063EAB8 *arg0, u8 kind, s32 index) {
    if (index < 0 || index > 3) {
        return;
    }
    u32 fileId;
    GSparticle **particle;
    switch (kind) {
        case 0:
            fileId = 0x1D520A00;
            particle = &arg0->_12c[index];
            break;
        case 1:
            fileId = 0x1D510A00;
            particle = &arg0->_13c[index];
            break;
        case 2:
            fileId = 0x27770A00;
            particle = &arg0->_14c[index];
            break;
        default: return;
    }
    Unk80036F88 *pokemon = fn_80045B00(arg0, index, 0);
    void *file = GScache::getCachedFile(12, (fileId & 0x7FFF0000) | 0xE00);
    if (file == NULL) {
        return;
    }
    if (*particle != NULL) {
        delete *particle;
    }
    *particle = new GSparticle(file);
    GSvec position;
    f32 yaw;
    fn_80045C18(arg0, index, &position, &yaw, TRUE);
    NodeAccess::setLocalTranslation(*particle, position);
    GSquat rotation;
    GSvec angles(0.f, yaw, 0.f);
    GSmath::eulerToQuat(&rotation, &angles);
    NodeAccess::setLocalRotation(*particle, rotation);
    if (pokemon != NULL) {
        f32 scale = fn_8004E49C(fn_800396D4(pokemon), 1.f);
        NodeAccess::setLocalScale(*particle, GSvec(scale, scale, scale));
    } else {
        NodeAccess::setLocalScale(*particle, GSvec(1.f, 1.f, 1.f));
    }
    startParticle(*particle, 0.f);
    if ((*particle)->_138 != NULL) {
        (*particle)->_138->_148 &= ~(1 << 3);
    }
}

// TODO Name; ends the particles under all pokemon
void fn_80046860(Unk8063EAB8 *arg0) {
    for (s32 i = 0; i < 4; i++) {
        if (arg0->_12c[i] != NULL) {
            delete arg0->_12c[i];
            arg0->_12c[i] = NULL;
        }
        if (arg0->_13c[i] != NULL) {
            delete arg0->_13c[i];
            arg0->_13c[i] = NULL;
        }
        if (arg0->_14c[i] != NULL) {
            delete arg0->_14c[i];
            arg0->_14c[i] = NULL;
        }
    }
}

// TODO Name; ends particles under a pokemon
void fn_80046928(Unk8063EAB8 *arg0, u8 kind, s32 index) {
    if (index < 0 || index > 3) {
        return;
    }
    GSparticle **particle;
    switch (kind) {
        case 0:  particle = &arg0->_12c[index]; break;
        case 1:  particle = &arg0->_13c[index]; break;
        case 2:  particle = &arg0->_14c[index]; break;
        default: return;
    }
    if (*particle != NULL) {
        delete *particle;
        *particle = NULL;
    }
}

// TODO Name; moves the particles to the places of the pokemon
void fn_800469E4(Unk8063EAB8 *arg0) {
    for (u8 kind = 0; kind < 3; kind++) {
        for (u8 i = 0; i < 4; i++) {
            GSparticle **particle;
            if (kind == 0) {
                particle = &arg0->_12c[i];
            } else if (kind == 1) {
                particle = &arg0->_13c[i];
            } else if (kind == 2) {
                particle = &arg0->_14c[i];
            } else {
                continue;
            }
            if (*particle == NULL) {
                continue;
            }
            Unk80036F88 *pokemon = fn_80045B00(arg0, i, 0);
            GSvec position;
            f32 yaw;
            fn_80045C18(arg0, i, &position, &yaw, FALSE);
            yaw = 0.f;
            if (i & 1) {
                yaw = PI;
            }
            NodeAccess::setLocalTranslation(*particle, position);
            GSquat rotation;
            GSvec angles(0.f, yaw, 0.f);
            GSmath::eulerToQuat(&rotation, &angles);
            NodeAccess::setLocalRotation(*particle, rotation);
            f32 scale;
            if (pokemon != NULL) {
                scale = fn_8004E49C(fn_800396D4(pokemon), 1.f);
            } else {
                scale = 1.f;
            }
            NodeAccess::setLocalScale(*particle, GSvec(scale, scale, scale));
            startParticle(*particle, 0.f);
            if ((*particle)->_138 != NULL) {
                (*particle)->_138->_148 |= 1 << 3;
            }
        }
    }
}

// TODO Name; moves the particles of a pokemon to where it is
void fn_80046C8C(Unk8063EAB8 *arg0, s32 index) {
    if (index < 0 || index > 3) {
        return;
    }
    Unk80036F88 *pokemon = fn_80045B00(arg0, index, 0);
    if (pokemon == NULL) {
        return;
    }
    GSparticle **particle;
    f32 scale = fn_8004E49C(fn_800396D4(pokemon), 1.f);
    for (u8 kind = 0; kind < 3; kind++) {
        if (kind == 0) {
            particle = &arg0->_12c[index];
        } else if (kind == 1) {
            particle = &arg0->_13c[index];
        } else if (kind == 2) {
            particle = &arg0->_14c[index];
        } else {
            continue;
        }
        if (*particle == NULL) {
            continue;
        }
        GSvec position = fn_800387E0(pokemon);
        NodeAccess::setLocalTranslation(*particle, position);
        GSquat rotation;
        GSvec angles = fn_80038A94(pokemon);
        GSmath::eulerToQuat(&rotation, &angles);
        NodeAccess::setLocalRotation(*particle, rotation);
        NodeAccess::setLocalScale(*particle, GSvec(scale, scale, scale));
        startParticle(*particle, 0.f);
        if ((*particle)->_138 != NULL) {
            (*particle)->_138->_148 |= 1 << 3;
        }
    }
}

static inline void setNodeFlag1(GSnull *node, BOOL set) {
    if (set) {
        NodeAccess::getFlags(node) |= 1 << 1;
    } else {
        NodeAccess::getFlags(node) &= ~(1 << 1);
    }
}

// TODO Name; sets or clears a flag of the particles under a pokemon
void fn_80046F00(Unk8063EAB8 *arg0, s32 index, BOOL arg2) {
    if (index < 0 || index > 3) {
        return;
    }
    for (u8 kind = 0; kind < 3; kind++) {
        GSparticle **particle;
        if (kind == 0) {
            particle = &arg0->_12c[index];
        } else if (kind == 1) {
            particle = &arg0->_13c[index];
        } else if (kind == 2) {
            particle = &arg0->_14c[index];
        } else {
            continue;
        }
        if (*particle != NULL) {
            setNodeFlag1(*particle, arg2);
        }
    }
}

// TODO Name; sets or clears a flag of the particles under all pokemon
void fn_80046F9C(Unk8063EAB8 *arg0, BOOL arg1) {
    for (u8 kind = 0; kind < 3; kind++) {
        for (u8 i = 0; i < 4; i++) {
            GSparticle **particle;
            if (kind == 0) {
                particle = &arg0->_12c[i];
            } else if (kind == 1) {
                particle = &arg0->_13c[i];
            } else if (kind == 2) {
                particle = &arg0->_14c[i];
            } else {
                continue;
            }
            if (*particle != NULL) {
                setNodeFlag1(*particle, arg1);
            }
        }
    }
}

// TODO Name; replaces the particles _15c
void fn_800470B4(Unk8063EAB8 *arg0, s32 arg1) {
    void *file;
    if (arg0->_128 == (u8)arg1) {
        return;
    }
    arg0->_128 = arg1;
    for (s32 i = 0; i < 2; i++) {
        if (arg0->_15c[i] != NULL) {
            delete arg0->_15c[i];
            arg0->_15c[i] = NULL;
        }
    }
    switch (arg1) {
        case 3:
            file = GScache::getCachedFile(12, 0x1A850E00);
            if (file != NULL) {
                arg0->_15c[0] = new GSparticle(file);
                startParticle(arg0->_15c[0], 0.f);
            }
            break;
        case 1:
            file = GScache::getCachedFile(12, 0x1BC10E00);
            if (file != NULL) {
                arg0->_15c[0] = new GSparticle(file);
                startParticle(arg0->_15c[0], 0.f);
            }
            break;
        case 2: {
            Unk80035CB0 *battle = fn_80035D9C();
            file = GScache::getCachedFile(12, 0x209E0E00);
            if (file != NULL) {
                arg0->_15c[0] = new GSparticle(file);
                if (battle != NULL && fn_80036F50(battle, 4)) {
                    GSquat rotation;
                    GSvec angles(0.f, PI, 0.f);
                    GSmath::eulerToQuat(&rotation, &angles);
                    NodeAccess::setLocalRotation(arg0->_15c[0], rotation);
                }
                startParticle(arg0->_15c[0], 0.f);
            }
            break;
        }
        case 4:
            file = GScache::getCachedFile(12, 0x209C0E00);
            if (file != NULL) {
                arg0->_15c[0] = new GSparticle(file);
                startParticle(arg0->_15c[0], 0.f);
            }
            file = GScache::getCachedFile(12, 0x209D0E00);
            if (file != NULL) {
                arg0->_15c[1] = new GSparticle(file);
                startParticle(arg0->_15c[1], 0.f);
            }
            break;
        case 5:
            file = GScache::getCachedFile(12, 0x21E30E00);
            if (file != NULL) {
                arg0->_15c[0] = new GSparticle(file);
                startParticle(arg0->_15c[0], 0.f);
            }
            break;
    }
}

// TODO Name; ends the particles _15c
void fn_8004746C(Unk8063EAB8 *arg0) {
    fn_800470B4(arg0, 0);
}

// TODO Name; adds a lens flare
BOOL fn_80047474(Unk8063EAB8 *arg0, u32 fsysId, u32 fileId, const GSvec *position) {
    s32 handle = (s32)GScache::getCachedFile(fsysId, (fileId & 0x7FFF0000) | 0x2C00);
    if (handle != 0) {
        GSlensFlare::fn_801E4B8C(handle, position);
        GSlensFlare::fn_801E4BCC(handle, true);
        arg0->_168 = handle;
        return TRUE;
    }
    return FALSE;
}

// TODO Name; shows or hides the lens flare
void fn_800474F0(Unk8063EAB8 *arg0, bool enabled) {
    if (arg0->_168 != 0) {
        GSlensFlare::fn_801E4BCC(arg0->_168, enabled);
    }
}

// TODO Name; applies the row of the field to the display manager
void fn_80047504(Unk8063EAB8 *arg0) {
    Unk80033090 *manager = fn_80033088();
    if (arg0->_008 != NULL && manager != NULL) {
        s32 row = fn_8011C974()->_0010 - 1000;
        if (row >= 0) {
            fn_80034FA4(manager, true);
            fn_80035080(manager, 0);
            fn_80035078(manager, lbl_8063CE34._78.fn_80399950(row) != 0);
            fn_800350A0(manager, lbl_8063CE34._78.fn_80399984(row));
            fn_80034FAC(manager, lbl_8063CE34._78.fn_803999B8(row));
        }
    }
}

// TODO Name; a value of the row of the field, at least 0
s32 fn_800475DC(Unk8063EAB8 *arg0, s32 arg1) {
    s32 value = 0;
    Unk8011C974 *settings = fn_8011C974();
    s32 row = settings->_0010 - 1000;
    if (row < 0) {
        row = 0;
    }
    BOOL isSet = settings->_0000_27;
    s32 largest = 0;
    switch (arg1) {
        case 0:
            if (isSet) {
                for (s32 i = 0; i < arg0->_11e; i++) {
                    s32 trainer = fn_80045B00(arg0, i + 0x80, 0)->_51C._000 - 8;
                    if (largest < trainer) {
                        largest = trainer;
                    }
                }
                value = lbl_8063CE34._78.fn_8039984C(largest);
            } else {
                value = lbl_8063CE34._78.fn_80399818(row);
            }
            break;
        case 1:
            if (isSet) {
                value = lbl_8063CE34._78.fn_803998B4(row);
            } else {
                value = lbl_8063CE34._78.fn_80399880(row);
            }
            break;
        case 2: value = lbl_8063CE34._78.fn_803998E8(row); break;
        case 3: value = lbl_8063CE34._78.fn_8039991C(row); break;
    }
    if (value < 0) {
        value = 0;
    }
    return value;
}

// TODO Name; frees the pokemon of all places
void fn_80047758(Unk8063EAB8 *arg0) {
    for (s32 i = 0; i < arg0->_11e; i++) {
        if (arg0->_00C[i].fn_80044FB0()) {
            arg0->_00C[i].fn_8004506C();
        }
    }
}
