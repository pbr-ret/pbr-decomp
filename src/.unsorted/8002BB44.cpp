#include ".unsorted/8002BB44.hpp"

#include ".unsorted/800400E8.hpp"
#include "gs/GSmath.hpp"

#include "common.hpp"

#define RAD_TO_DEG 57.29578f

// TODO Probably a member of GSvec, which has none that clears it.
inline void setZero(GSvec *vec) {
    vec->x = 0.f;
    vec->y = 0.f;
    vec->z = 0.f;
}

// TODO Name; never written: the shake commands do nothing when it is 0
/* 0x8063D388 */ s32 lbl_8063D388 = 1;

// TODO Name; the commands of the scripts for the cameras of unit 800400E8
BOOL fn_8002BB44(AppScript *script, s32 command, Unk8022DD34 *args, Unk8022DD34 *result) {
    Unk80040EA4 *camera = NULL;
    Unk80040274 *manager = fn_800401F4();
    GSvec vec;
    // Neither is used, but their constructors are called.
    GSvec unusedVec;
    GSquat unusedQuat;
    if (manager == NULL) {
        return 1;
    }
    if (command != 1) {
        camera = fn_80040384(manager, args[0]._4.asInt);
        if (camera == NULL) {
            return 1;
        }
    }

    switch (command) {
        case 0x01: {
            u32 id = fn_800402D4(manager);
            if (id != 0) {
                result->_0 = 0x23;
                result->_2 = 1;
                result->_4.asInt = id;
            }
            return 1;
        }
        case 0x02: fn_80040358(manager, args[0]._4.asInt); return 1;
        case 0x10: camera->set4E0(args[1].toFloat()); return 1;
        case 0x11: result->setFloat(camera->get4E0()); return 1;
        case 0x12: fn_80041070(camera, args[1].toFloat(), args[2].toFloat(), args[3].toInt()); return 1;
        case 0x13: fn_800410AC(camera, *toVec(&args[1])); return 1;
        case 0x14: fn_800410AC(camera, GSvec(args[1].toFloat(), args[2].toFloat(), args[3].toFloat())); return 1;
        case 0x48: fn_800410BC(camera, GSvec(args[1].toFloat(), args[2].toFloat(), args[3].toFloat())); return 1;
        case 0x46:
            fn_8004111C(camera, args[1].toFloat() * DEG_TO_RAD, args[2].toFloat() * DEG_TO_RAD, args[3].toFloat());
            return 1;
        case 0x15: script->setResult(*fn_80041204(camera)); return 1;
        case 0x1E:
            fn_80041690(camera,
                        args[1].toFloat() * DEG_TO_RAD,
                        args[2].toInt(),
                        args[3].toFloat(),
                        args[4].toFloat(),
                        args[5].toInt());
            return 1;
        case 0x16:
            if (args[1]._0 == 0x21) {
                fn_8004198C(camera, args[1]._4.asModel, args[2].toInt(), toVec(&args[3]));
            }
            return 1;
        case 0x43: fn_800419E4(camera, toVec(&args[1])); return 1;
        case 0x44:
            fn_80041A88(camera, args[1].toFloat() * DEG_TO_RAD, args[2].toFloat() * DEG_TO_RAD, args[3].toFloat());
            return 1;
        case 0x45: fn_800419E4(camera, NULL); return 1;
        case 0x23: fn_8004283C(camera, toVec(&args[1]), args[2].toFloat(), args[3].toInt()); break;
        case 0x24: fn_80042A0C(camera, args[1].toFloat(), args[2].toFloat(), args[3].toInt()); break;
        case 0x25:
            fn_80042A84(camera, args[1].toFloat() * DEG_TO_RAD, args[2].toFloat(), args[3].toInt(), args[4].toInt());
            break;
        case 0x17: fn_80042534(camera, *toVec(&args[1])); return 1;
        case 0x18: fn_80042534(camera, GSvec(args[1].toFloat(), args[2].toFloat(), args[3].toFloat())); return 1;
        case 0x19: script->setResult(*fn_80042590(camera)); return 1;
        case 0x1A:
            if (args[1]._0 == 0x21) {
                fn_800425AC(camera, args[1]._4.asModel, args[2].toInt(), toVec(&args[3]));
            }
            return 1;
        case 0x26: fn_80042EA8(camera, toVec(&args[1]), args[2].toFloat(), args[3].toInt()); break;
        case 0x27: fn_80042F60(camera, args[1].toFloat(), args[2].toFloat(), args[3].toInt()); break;
        case 0x1B: fn_800425FC(camera, args[1].toFloat()); return 1;
        case 0x1C: result->setFloat(fn_8004274C(camera)); return 1;
        case 0x1D: fn_8004279C(camera, args[1].toFloat(), args[2].toFloat(), args[3].toInt()); return 1;
        case 0x20:
            setZero(&vec);
            if (args[1]._0 == 0x21) {
                fn_80042FCC(camera, args[1]._4.asModel, args[2].toInt(), args[3].toFloat(), args[4].toFloat(), &vec);
            }
            return 1;
        case 0x41:
            if (args[1]._0 == 0x21) {
                fn_80042FCC(camera,
                            args[1]._4.asModel,
                            args[2].toInt(),
                            args[3].toFloat(),
                            args[4].toFloat(),
                            toVec(&args[5]));
            }
            return 1;
        case 0x21:
            setZero(&vec);
            if (args[1]._0 == 0x21 && args[2]._0 == 0x21) {
                fn_80043310(camera,
                            args[1]._4.asModel,
                            0,
                            args[2]._4.asModel,
                            0,
                            args[3].toFloat(),
                            args[4].toFloat(),
                            &vec);
            }
            return 1;
        case 0x47:
            setZero(&vec);
            if (args[1]._0 == 0x21 && args[3]._0 == 0x21) {
                fn_80043310(camera,
                            args[1]._4.asModel,
                            args[2].toInt(),
                            args[3]._4.asModel,
                            args[4].toInt(),
                            args[5].toFloat(),
                            args[6].toFloat(),
                            &vec);
            }
            return 1;
        case 0x4B:
            if (args[1]._0 == 0x21 && args[3]._0 == 0x21) {
                fn_80043310(camera,
                            args[1]._4.asModel,
                            args[2].toInt(),
                            args[3]._4.asModel,
                            args[4].toInt(),
                            args[5].toFloat(),
                            args[6].toFloat(),
                            toVec(&args[7]));
            }
            return 1;
        case 0x42:
            if (args[1]._0 == 0x21 && args[2]._0 == 0x21) {
                fn_80043310(camera,
                            args[1]._4.asModel,
                            0,
                            args[2]._4.asModel,
                            0,
                            args[3].toFloat(),
                            args[4].toFloat(),
                            toVec(&args[5]));
            }
            return 1;
        case 0x22: fn_80043B60(camera, args[1].toFloat()); return 1;
        case 0x28: result->setInt(fn_800444A0(camera)); return 1;
        case 0x29: result->setFloat(fn_80042794(camera)); return 1;
        case 0x2A: fn_800426CC(camera, args[1].toFloat() * DEG_TO_RAD); return 1;
        case 0x2B: result->setFloat(fn_80042708(camera) * RAD_TO_DEG); return 1;
        case 0x2C: fn_80042710(camera, args[1].toFloat() * DEG_TO_RAD, args[2].toFloat(), args[3].toInt()); return 1;
        case 0x2D:
            if (lbl_8063D388) {
                fn_80041AE0(camera, args[1].toFloat(), args[2].toInt(), args[3].toFloat(), args[4].toInt());
            }
            break;
        case 0x2E:
            if (lbl_8063D388) {
                fn_80041AF8(camera, args[1].toFloat(), args[2].toInt(), args[3].toFloat(), args[4].toInt());
            }
            break;
        case 0x2F:
            fn_8004215C(camera, args[1].toFloat() * DEG_TO_RAD, args[2].toFloat() * DEG_TO_RAD, args[3].toFloat());
            break;
        case 0x4C: fn_800421F0(camera, args[1].toFloat() * DEG_TO_RAD, args[2].toFloat(), args[3].toFloat()); break;
        case 0x30:
            fn_8004231C(camera,
                        args[1].toFloat() * DEG_TO_RAD,
                        args[2].toFloat() * DEG_TO_RAD,
                        args[3].toFloat(),
                        args[4].toFloat(),
                        args[5].toInt());
            break;
        case 0x4D:
            fn_800423D8(camera,
                        args[1].toFloat() * DEG_TO_RAD,
                        args[2].toFloat(),
                        args[3].toFloat(),
                        args[4].toFloat(),
                        args[5].toInt());
            break;
        case 0x31:
            fn_80042B34(camera,
                        args[1].toFloat() * DEG_TO_RAD,
                        args[2].toFloat() * DEG_TO_RAD,
                        args[3].toFloat(),
                        args[4].toInt(),
                        args[5].toInt());
            break;
        case 0x32:
            fn_80042CB0(camera, args[1].toFloat() * DEG_TO_RAD, args[2].toFloat(), args[3].toInt(), args[4].toInt());
            break;
        case 0x33:
            fn_80042DC0(camera, args[1].toFloat() * DEG_TO_RAD, args[2].toFloat(), args[3].toInt(), args[4].toInt());
            break;
        case 0x34: fn_8004120C(camera, args[1].toFloat()); return 1;
        case 0x35: fn_8004121C(camera); return 1;
        case 0x36: fn_800416E8(camera, args[1].toFloat() * DEG_TO_RAD, args[2].toFloat(), args[3].toFloat()); return 1;
        case 0x37: fn_8004173C(camera, args[1].toInt(), args[2].toFloat(), args[3].toFloat()); return 1;
        case 0x38: fn_80041794(camera, args[1].toInt(), args[2].toFloat(), args[3].toFloat()); return 1;
        case 0x49: fn_800417E8(camera, args[1].toFloat(), args[2].toFloat(), args[3].toFloat()); return 1;
        case 0x39: fn_800418AC(camera, args[1].toInt()); return 1;
        case 0x4E: fn_80041950(camera, args[1].toFloat(), args[2].toFloat(), args[3].toInt()); return 1;
        case 0x3A: fn_80043988(camera); return 1;
        case 0x3B: result->setFloat(fn_800439EC(camera, args[1]._4.asModel, args[2].toInt())); return 1;
        case 0x3C: result->setFloat(fn_80043B10(camera, args[1].toInt())); return 1;
        case 0x3D:
            setZero(&vec);
            if (args[1]._0 == 0x21) {
                fn_8004363C(camera, args[1]._4.asModel, args[2].toInt(), args[3].toFloat(), args[4].toFloat(), &vec);
            }
            return 1;
        case 0x3F:
            if (lbl_8063D388) {
                fn_80041B10(camera,
                            args[1].toFloat() * DEG_TO_RAD,
                            args[2].toInt(),
                            args[3].toFloat(),
                            args[4].toInt());
            }
            break;
        case 0x40:
            if (lbl_8063D388) {
                fn_80041B28(camera,
                            args[1].toFloat() * DEG_TO_RAD,
                            args[2].toInt(),
                            args[3].toFloat(),
                            args[4].toInt());
            }
            break;
        case 0x3E:
            if (lbl_8063D388) {
                fn_80041B40(camera, args[1].toFloat(), args[2].toInt(), args[3].toFloat(), args[4].toInt());
            }
            break;
        case 0x4A:
            fn_80044554(camera, toVec(&args[1]), &vec);
            script->setResult(vec);
            break;
    }
    return 1;
}
