#include ".unsorted/80031544.hpp"

#include ".unsorted/80024DBC.hpp"
#include ".unsorted/80036F88.hpp"
#include ".unsorted/8004D724.hpp"
#include ".unsorted/8004DE88.hpp"
#include ".unsorted/802233C8.hpp"
#include "gs/GSmath.hpp"
#include "gs/GSmem.hpp"
#include "gs/scene/GSnull.hpp"
#include "gs/scene/GSparticle.hpp"

#include "common.hpp"

// TODO GSnull has no accessor for these members yet. These helpers write them at their offset, like those of
// 80036F88.cpp; they go away once GSnull has the accessors.
template <typename T>
static inline T &nodeMember(GSnull *node, u32 offset) {
    return *(T *)((u8 *)node + offset);
}

static inline void setLocalTranslation(GSnull *node, const GSvec &translation) {
    nodeMember<GSvec>(node, 0x20) = translation;
    node->markNeedsUpdate(true);
}

static inline void setLocalRotation(GSnull *node, const GSquat &rotation) {
    nodeMember<GSquat>(node, 0x2C) = rotation;
    nodeMember<u16>(node, 0x10) &= ~FLAG_UPDATE_LOCAL_ROTATION_QUAT;
    node->markNeedsUpdate(true);
}

// ensure_nonzero_inplace without its local copy of the value, which changes the code of fn_80031544.
static inline void makeNonzero(f32 &value) {
    if (value < EPSILON && value > -EPSILON) {
        value = (value < 0.f) ? -EPSILON : EPSILON;
    }
}

static inline void setLocalScale(GSnull *node, const GSvec &scale) {
    GSvec &localScale = nodeMember<GSvec>(node, 0x48);
    localScale = scale;
    makeNonzero(localScale.x);
    makeNonzero(localScale.y);
    makeNonzero(localScale.z);
    node->markNeedsUpdate(true);
}

// TODO Name: the commands of the AppScript dispatcher fn_800256E4 for the particles of unit 8004DE88
BOOL fn_80031544(AppScript *script, s32 command, Unk8022DD34 *args, Unk8022DD34 *result) {
    Unk8004DF4C *entry = NULL;
    Unk8063EAF0 *pool = fn_8004D80C();
    Unk80025478 request;
    GSvec vector;
    if (pool == NULL) {
        return TRUE;
    }

    if (command != 1) {
        entry = fn_8004DE28(pool, args[0]._4.asInt);
        if (entry == NULL) {
            return TRUE;
        }
    }

    switch (command) {
        case 0x1:
            result->_0 = 0x2D;
            result->_2 = 1;
            result->_4.asInt = fn_8004DC50(pool)->_50;
            break;
        case 0x2:
            if (entry != NULL) {
                fn_8004DCAC(pool, entry);
                args[0]._2 = 0;
                args[0]._4.asInt = 0;
            }
            break;
        case 0x11: {
            char *buffer = (char *)GSmem::alloc(0x100);
            if (fn_8004E044(entry, toString(&args[1], buffer))) {
                result->setInt(1);
            } else {
                result->setInt(0);
            }
            GSmem::free(buffer);
            break;
        }
        case 0x23:
            request._0 = REQUEST_PARTICLE;
            request._4.asInt = entry->_50;
            request._8 = args[1].toInt();
            request._C[0] = args[2].toInt();
            lbl_8063E9C0->push(request);
            entry->_34 |= 0x20;
            result->setInt(1);
            break;
        case 0x25:
            if (entry->_34 & 0x20) {
                result->setInt(1);
            } else {
                result->setInt(0);
            }
            break;
        case 0x1A:
            result->setInt(0);
            if (args[1]._0 == 1) {
                Unk80024914 *object = lbl_8063E9B0;
                if (object != NULL && fn_8004E234(entry, fn_80025368(object), args[1].toInt(), FALSE)) {
                    result->setInt(1);
                }
            }
            break;
        case 0x1B:
            result->setInt(0);
            if (args[1]._0 == 1 && lbl_8063E9B0 != NULL) {
                if (fn_8004E234(entry, args[1].toInt(), args[2].toInt(), FALSE)) {
                    result->setInt(1);
                }
            }
            break;
        case 0x26: fn_8004DF78(entry); break;
        case 0x12: {
            GSvec *position = toVec(&args[1]);
            if (entry->_40 != NULL) {
                setLocalTranslation(entry->_40, *position);
            }
            break;
        }
        case 0x20: {
            GSvec position = fn_8004E504(entry);
            vector = position;
            script->setResult(vector);
            break;
        }
        case 0x21: fn_8004E540(entry, *toVec(&args[1]), args[2].toFloat(), args[3].toInt()); break;
        case 0x13:
            vector = *toVec(&args[1]);
            vector.x = DEG_TO_RAD * vector.x;
            vector.y = DEG_TO_RAD * vector.y;
            vector.z = DEG_TO_RAD * vector.z;
            if (entry->_40 != NULL) {
                GSquat rotation;
                GSmath::eulerToQuat(&rotation, &vector);
                setLocalRotation(entry->_40, rotation);
            }
            break;
        case 0x1F:
            vector = *toVec(&args[1]);
            vector.x = DEG_TO_RAD * vector.x;
            vector.y = DEG_TO_RAD * vector.y;
            vector.z = DEG_TO_RAD * vector.z;
            if (entry->_40 != NULL) {
                GSmtx matrix;
                fn_802233C8(&matrix, &vector, 5);
                GSquat rotation;
                QUATMtx(&rotation, matrix);
                setLocalRotation(entry->_40, rotation);
            }
            break;
        case 0x14: {
            GSvec *scale = toVec(&args[1]);
            if (entry->_40 != NULL) {
                setLocalScale(entry->_40, *scale);
            }
            break;
        }
        case 0x19: fn_8004E354(entry, args[1].toInt(), 1.f); break;
        case 0x22: fn_8004E354(entry, args[1].toInt(), args[2].toFloat()); break;
        case 0x15:
            if (args[1]._0 == 0x21) {
                Unk80036F88 *model = args[1]._4.asModel;
                if (model != NULL) {
                    fn_8004E168(entry, fn_800398EC(model, args[2].toInt()), args[3].toInt());
                }
            }
            break;
        case 0x27:
            if (args[1]._0 == 0x21) {
                Unk80036F88 *model = args[1]._4.asModel;
                if (model != NULL) {
                    fn_8004E168(entry, fn_8003997C(model, args[2].toInt()), args[3].toInt());
                }
            }
            break;
        case 0x28:
            if (args[1]._0 == 0x21) {
                Unk80036F88 *model = args[1]._4.asModel;
                if (model != NULL) {
                    GSnull *node = fn_8003DF3C(model, args[2].toInt(), args[3].toInt());
                    if (node != NULL) {
                        fn_8004E168(entry, node, args[4].toInt());
                    }
                }
            }
            // fallthrough
        case 0x16: fn_8004E7C8(entry, 0.f); break;
        case 0x17: {
            GSparticle *particle = entry->_40;
            if (particle != NULL) {
                particle->_104 |= 0x4;
                particle->_110 = 0.f;
            }
            break;
        }
        case 0x18: result->setInt(entry->_40 != NULL ? entry->_40->_unkCondition1() : FALSE); break;
        case 0x1C: fn_8004E780(entry, args[1].toInt()); break;
        case 0x1D: fn_8004E794(entry); break;
        case 0x1E: entry->_34 |= 0x4; break;
        case 0x24: fn_8004E678(entry, args[1].toInt() != 0, args[2].toInt() != 0); break;
    }
    return TRUE;
}
