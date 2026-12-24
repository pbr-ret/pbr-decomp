#include ".unsorted/800284B0.hpp"

#include ".unsorted/80024914.hpp"
#include ".unsorted/80036F88.hpp"
#include ".unsorted/8003E03C.hpp"
#include ".unsorted/80044F28.hpp"
#include "gs/GScolor.hpp"
#include "gs/GSmath.hpp"

#include <cmath>

#include "common.hpp"

#define RAD_TO_DEG 57.29578f

static inline Unk80024914 *getScripts() {
    return lbl_8063E9B0;
}

// TODO Name; a callback for fn_8003C224, with an AppScript in arg2: runs its function "btlmodelipcallback"
void fn_800284B0(Unk80036F88 *model, u8 arg1, u32 arg2, u32 arg3) {
    AppScript *script = (AppScript *)arg2;
    if (script != NULL) {
        s32 function = script->fn_8022D02C("btlmodelipcallback");
        if (function > 0) {
            Unk8022DD34 args[3];
            args[0]._0 = 0x21;
            args[0]._4.asModel = model;
            args[1].setInt(arg1);
            args[2].setInt(arg3);
            script->fn_8022A2B4(function, args, 3, 1);
        }
    }
}

// TODO Name; the commands of the scripts for the models of unit 80036F88
BOOL fn_80028564(AppScript *script, s32 command, Unk8022DD34 *args, Unk8022DD34 *result) {
    Unk80036F88 *model;
    GSvec vec;
    GScolor<u8> color;
    Unk80025478 request;
    GSvec2 vec2;

    if (command != 1) {
        if (args[0]._0 != 0x21) {
            return 1;
        }
        model = args[0]._4.asModel;
    } else {
        model = result->_4.asModel;
    }

    switch (command) {
        case 0x01:
            result->_0 = 0x21;
            result->_2 = 1;
            result->_4.asModel = fn_8003E1BC(fn_8003E15C());
            if (result->_4.asModel != NULL) {
                result->_0 = 0x21;
            } else {
                result->_0 = 1;
            }
            break;
        case 0x02:
            if (model != NULL) {
                fn_8003E238(fn_8003E15C(), model);
                args[0]._2 = 0;
                args[0]._4.asInt = 0;
            }
            break;
        case 0x10: {
            if (model != NULL) {
                fn_8003E238(fn_8003E15C(), model);
            }
            Unk8063EAB8 *field = fn_80045590();
            if (field != NULL) {
                args[0]._4.asModel = fn_80045B00(field, args[1].toInt(), args[2].toInt());
                args[0]._0 = 0x21;
                args[0]._2 = 0;
                result->setInt(1);
            } else {
                result->setInt(0);
            }
            break;
        }
        case 0x11:
            if (model != NULL) {
                fn_80037D28(model);
                fn_8003E238(fn_8003E15C(), model);
                args[0]._0 = 1;
                args[0]._2 = 0;
                args[0]._4.asInt = 0;
            }
            break;
        case 0x12: fn_80037D2C(model, args[1].toInt() != 0); break;
        case 0xA6: result->setInt(model->isVisible()); break;
        case 0x13: fn_80037FD4(model, args[1].toInt() != 0, args[2].toInt() != 0); break;
        case 0x3C: result->setInt(model->getSpecies()); break;
        case 0x3D: model->setSpecies(args[1].toInt(), args[2].toInt() != 0, args[3].toInt(), args[4].toInt(), 0); break;
        case 0x3E: model->set50E(args[1].toInt()); break;
        case 0x3F: result->setInt(model->get512()); break;
        case 0x40: result->setInt(model->get516()); break;
        case 0x43: result->setInt(fn_800396D4(model)); break;
        case 0x96: result->setInt(fn_80039718(model)); break;
        case 0x97: result->setInt(model->get514()); break;
        case 0x83: result->setInt(model->get518()); break;
        case 0x5F: result->setFloat(fn_8003D2A0(model)); break;
        case 0x15: fn_80038530(model, args[1].toInt()); break;
        case 0x16:
            vec = fn_800387E0(model);
            vec.x = args[1].toFloat();
            vec.z = args[2].toFloat();
            fn_8003881C(model, &vec);
            break;
        case 0x17:
            vec = fn_800387E0(model);
            vec.x = args[1].toFloat();
            fn_8003881C(model, &vec);
            break;
        case 0x18:
            vec = fn_800387E0(model);
            vec.y = args[1].toFloat();
            fn_8003881C(model, &vec);
            break;
        case 0x19:
            vec = fn_800387E0(model);
            vec.z = args[1].toFloat();
            fn_8003881C(model, &vec);
            break;
        case 0x1A: fn_8003881C(model, toVec(&args[1])); break;
        case 0x5B: fn_800388C4(model, toVec(&args[1])); break;
        case 0x1B:
            vec = *toVec(&args[1]);
            vec.x = DEG_TO_RAD * vec.x;
            vec.y = DEG_TO_RAD * vec.y;
            vec.z = DEG_TO_RAD * vec.z;
            fn_80038AD0(model, &vec);
            break;
        case 0x4A: fn_80038B8C(model, toVec(&args[1])); break;
        case 0x1C: fn_80038950(model, toVec(&args[1])); break;
        case 0x26:
            vec = fn_800387E0(model);
            result->setFloat(vec.x);
            break;
        case 0x27:
            vec = fn_800387E0(model);
            result->setFloat(vec.y);
            break;
        case 0x28:
            vec = fn_800387E0(model);
            result->setFloat(vec.z);
            break;
        case 0x29:
            vec = fn_800387E0(model);
            script->setResult(vec);
            break;
        case 0x2A:
            vec = fn_80038A94(model);
            result->setFloat(RAD_TO_DEG * vec.x);
            break;
        case 0x2B:
            vec = fn_80038A94(model);
            result->setFloat(RAD_TO_DEG * vec.y);
            break;
        case 0x2C:
            vec = fn_80038A94(model);
            result->setFloat(RAD_TO_DEG * vec.z);
            break;
        case 0x2D:
            vec = fn_80038A94(model);
            vec.x = RAD_TO_DEG * vec.x;
            vec.y = RAD_TO_DEG * vec.y;
            vec.z = RAD_TO_DEG * vec.z;
            script->setResult(vec);
            break;
        case 0x39:
            vec = fn_80038914(model);
            script->setResult(vec);
            break;
        case 0x46:
            vec = fn_8003B6F4(model);
            script->setResult(vec);
            break;
        case 0x47:
            vec = fn_8003B744(model);
            script->setResult(vec);
            break;
        case 0x1E: fn_8003AB30(model, toVec(&args[1]), args[2].toFloat(), args[3].toInt(), args[4].toInt()); break;
        case 0x1D:
            fn_8003ABF4(model,
                        args[1].toFloat(),
                        args[2].toFloat(),
                        args[3].toFloat(),
                        args[4].toInt(),
                        args[5].toInt());
            break;
        case 0x3A: fn_8003AC9C(model, args[1].toFloat(), args[2].toFloat(), args[3].toInt(), args[4].toInt()); break;
        case 0x20:
            vec = *toVec(&args[1]);
            vec.x = DEG_TO_RAD * vec.x;
            vec.y = DEG_TO_RAD * vec.y;
            vec.z = DEG_TO_RAD * vec.z;
            fn_8003AD04(model, &vec, args[2].toFloat(), args[3].toInt(), 0);
            break;
        case 0x1F: fn_8003ADC8(model, DEG_TO_RAD * args[1].toFloat(), args[2].toFloat(), args[3].toInt(), 0); break;
        case 0x41: {
            vec = *toVec(&args[1]);
            vec -= fn_800387E0(model);
            f32 yaw = atan2f(vec.x, vec.z);
            fn_8003ADC8(model, yaw, args[2].toFloat(), args[3].toInt(), 0);
            break;
        }
        case 0x42: {
            vec = *toVec(&args[1]);
            vec -= fn_800387E0(model);
            f32 yaw = atan2f(vec.x, vec.z);
            fn_8003AE30(model, yaw, args[2].toFloat(), args[3].toInt(), 0);
            break;
        }
        case 0x3B: fn_8003AE84(model, toVec(&args[1]), args[2].toFloat(), -1, args[3].toInt()); break;
        case 0x21: model->setD80(args[1].toFloat()); break;
        case 0x22: model->setD84(args[1].toFloat()); break;
        case 0xA5: model->setD88(args[1].toFloat() != 0.f); break;
        case 0x23:
            fn_80039634(model, script->mFsysId, script->_994);
            fn_800399C8(model, args[1].toInt(), 0.f, 1.f);
            break;
        case 0x4B:
            fn_80039634(model, script->mFsysId, script->_994);
            fn_800399C8(model, args[1].toInt(), args[2].toFloat(), 1.f);
            break;
        case 0x60:
            fn_80039634(model, script->mFsysId, script->_994);
            fn_800399C8(model, args[1].toInt(), args[2].toFloat(), args[3].toFloat());
            break;
        case 0x24: fn_80039090(model, args[1].toInt(), 0.f); break;
        case 0x89:
            fn_80039634(model, script->mFsysId, script->_994);
            fn_80039200(model, args[1].toInt(), 0.f);
            break;
        case 0x2E: result->setInt(fn_80039460(model)); break;
        case 0x2F: result->setFloat(fn_80039F44(model)); break;
        case 0x25: result->setInt(model->get50E()); break;
        case 0x30:
            fn_80039634(model, script->mFsysId, script->_994);
            result->setFloat(fn_80039CF0(model, args[1].toInt(), args[2].toInt()));
            break;
        case 0x87:
            fn_80039634(model, script->mFsysId, script->_994);
            result->setFloat(fn_80039DC0(model, args[1].toInt(), args[2].toInt()));
            break;
        case 0x38: {
            fn_80039634(model, script->mFsysId, script->_994);
            s8 *sequence = fn_8003967C(model, args[1].toInt());
            result->setInt(sequence != NULL);
            break;
        }
        case 0x31: {
            fn_80039634(model, script->mFsysId, script->_994);
            s8 *sequence = fn_8003967C(model, args[1].toInt());
            if (sequence != NULL) {
                result->setInt(sequence[0]);
            } else {
                result->setInt(-1);
            }
            break;
        }
        case 0x5D:
            fn_80039634(model, script->mFsysId, script->_994);
            result->setInt(fn_80039468(model, args[1].toInt()));
            break;
        case 0x9C: fn_80039A54(model, 0.f, args[1].toInt() != 0); break;
        case 0xA0: fn_80039A54(model, args[2].toFloat(), args[1].toInt() != 0); break;
        case 0x9D:
            result->setInt(0);
            if (fn_8003DFC0(model)) {
                result->setInt(1);
            }
            break;
        case 0x84:
            if (args[1].toInt() != 0) {
                fn_8003D4CC(model);
            } else {
                fn_8003D824(model);
            }
            break;
        case 0x8F:
            if (args[1].toInt() != 0) {
                fn_8003D4B4(model);
            } else {
                fn_8003D80C(model);
            }
            break;
        case 0x8C: model->setFlag1000(args[1].toInt() != 0); break;
        case 0xA1: model->setFlag400000(args[1].toInt() != 0); break;
        case 0x92:
            if (args[1].toInt() != 0) {
                fn_8003D4BC(model);
            } else {
                fn_8003D814(model);
            }
            break;
        case 0x93:
            if (args[1].toInt() != 0) {
                fn_8003D4C4(model);
            } else {
                fn_8003D81C(model);
            }
            break;
        case 0xA3: model->setFlag800000(args[1].toInt() != 0); break;
        case 0x8D:
            result->setInt(0);
            if (model->hasFlag1000()) {
                result->setInt(1);
            }
            break;
        case 0xA2:
            result->setInt(0);
            if (model->hasFlag400000()) {
                result->setInt(1);
            }
            break;
        case 0x8E:
            result->setInt(0);
            if (model->hasFlag2000()) {
                result->setInt(1);
            }
            break;
        case 0x90:
            result->setInt(0);
            if (model->hasFlag4000()) {
                result->setInt(1);
            }
            break;
        case 0x94:
            result->setInt(0);
            if (model->hasFlag80000()) {
                result->setInt(1);
            }
            break;
        case 0x95:
            result->setInt(0);
            if (model->hasFlag100000()) {
                result->setInt(1);
            }
            break;
        case 0xA4:
            result->setInt(0);
            if (model->hasFlag800000()) {
                result->setInt(1);
            }
            break;
        case 0x9F: fn_8003837C(model, args[1].toInt() != 0); break;
        case 0x32:
            fn_80039634(model, script->mFsysId, script->_994);
            result->setFloat(fn_8003A1E4(model,
                                         args[1].toInt(),
                                         args[2].toFloat(),
                                         args[3].toFloat(),
                                         args[4].toInt(),
                                         args[5].toInt()));
            break;
        case 0x4C:
            fn_80039634(model, script->mFsysId, script->_994);
            vec = fn_80039F60(model,
                              args[1].toInt(),
                              args[2].toFloat(),
                              args[3].toFloat(),
                              args[4].toInt(),
                              args[5].toInt());
            script->setResult(vec);
            break;
        case 0x4D:
            fn_80039634(model, script->mFsysId, script->_994);
            result->setFloat(fn_8003A230(model,
                                         args[1].toInt(),
                                         args[2].toFloat(),
                                         args[3].toFloat(),
                                         args[4].toInt(),
                                         args[5].toInt()));
            break;
        case 0x4E:
            fn_80039634(model, script->mFsysId, script->_994);
            vec = fn_8003A270(model, args[1].toInt(), args[2].toFloat(), args[3].toInt());
            script->setResult(vec);
            break;
        case 0x33: result->setInt(fn_8003B388(model)); break;
        case 0x34: result->setInt(fn_8003B41C(model)); break;
        case 0x35: result->setInt(fn_8003B54C(model)); break;
        case 0x36:
            if (fn_8003775C(model, toString(&args[1], script->_9A0))) {
                result->setInt(1);
            } else {
                result->setInt(0);
            }
            break;
        case 0x44: fn_80039544(model, TRUE); break;
        case 0x45: fn_80039544(model, FALSE); break;
        case 0x48: result->setFloat(model->getRadius()); break;
        case 0x49:
            vec = fn_8003989C(model, args[1].toInt());
            script->setResult(vec);
            break;
        case 0x50: result->setFloat(fn_8003A5EC(model, args[1].toInt())); break;
        case 0x70:
            Unk8002A850<u8>::set(color, args[1].toInt(), args[2].toInt(), args[3].toInt(), args[4].toInt());
            fn_8003C2C4(model, color);
            break;
        case 0x71:
            Unk8002A850<u8>::set(color, args[1].toInt(), args[2].toInt(), args[3].toInt(), args[4].toInt());
            fn_8003C41C(model, color, args[5].toFloat(), args[6].toInt());
            break;
        case 0x72:
            Unk8002A850<u8>::set(color, args[1].toInt(), args[2].toInt(), args[3].toInt(), args[4].toInt());
            fn_8003C4BC(model, color);
            break;
        case 0x73:
            Unk8002A850<u8>::set(color, args[1].toInt(), args[2].toInt(), args[3].toInt(), args[4].toInt());
            fn_8003C614(model, color, args[5].toFloat(), args[6].toInt());
            break;
        case 0x75: fn_8003C6B4(model, args[1].toFloat()); break;
        case 0x76: {
            Unk8002A5C0 *parameters = model->getDB4();
            switch (args[1].toInt()) {
                case 1: parameters->_00 = args[2].toInt() != 0; break;
                case 2: parameters->_01 = args[2].toInt() != 0; break;
                case 3: parameters->_02 = args[2].toInt() != 0; break;
                case 4: parameters->_04 = args[2].toFloat(); break;
                case 5: parameters->_08 = args[2].toFloat(); break;
                case 6:
                    Unk8002A850<u8>::set(parameters->_0C,
                                         args[2].toInt(),
                                         args[3].toInt(),
                                         args[4].toInt(),
                                         args[5].toInt());
                    break;
                case 7:
                    if (args[2]._0 == 4) {
                        parameters->_10 = *toVec(&args[2]);
                    } else {
                        parameters->_10.set(args[2].toFloat(), args[3].toFloat(), args[4].toFloat());
                    }
                    break;
                case 8:
                    if (args[2]._0 == 4) {
                        parameters->_1C = *toVec(&args[2]);
                    } else {
                        parameters->_1C.set(args[2].toFloat(), args[3].toFloat(), args[4].toFloat());
                    }
                    break;
                case 9:
                    if (args[2]._0 == 4) {
                        parameters->_28 = *toVec(&args[2]);
                    } else {
                        parameters->_28.set(args[2].toFloat(), args[3].toFloat(), args[4].toFloat());
                    }
                    break;
                case 10: parameters->_34 = args[2].toFloat(); break;
                case 11:
                    if (args[2]._0 == 4) {
                        parameters->_38 = *toVec(&args[2]);
                    } else {
                        parameters->_38.set(args[2].toFloat(), args[3].toFloat(), args[4].toFloat());
                    }
                    break;
            }
            break;
        }
        case 0x74: fn_8003CD4C(model); break;
        case 0x7B: fn_8003C83C(model, args[1].toInt() != 0); break;
        case 0x7C: fn_8003C858(model, args[1].toInt()); break;
        case 0x7D: fn_8003C8C4(model, args[1].toInt(), args[2].toFloat(), args[3].toInt()); break;
        case 0x7E: fn_8003C974(model, args[1].toInt(), args[2].toInt(), args[3].toInt()); break;
        case 0x7F: fn_8003CB04(model); break;
        case 0x80:
            vec = *toVec(&args[1]);
            vec2.x = vec.x;
            vec2.y = vec.y;
            fn_8003CB90(model, &vec2);
            break;
        case 0x81:
            vec = *toVec(&args[1]);
            vec2.x = vec.x;
            vec2.y = vec.y;
            fn_8003CBA4(model, &vec2);
            break;
        case 0x82: fn_8003CB4C(model, args[1].toFloat(), args[2].toFloat(), args[3].toFloat()); break;
        case 0x77: fn_8003CDA4(model); break;
        case 0x4F: result->setInt(fn_800394F0(model)); break;
        case 0x51: result->setFloat(model->getRadiusXZ()); break;
        case 0x52: result->setFloat(model->getRadiusXY()); break;
        case 0x53: result->setFloat(model->getRadiusYZ()); break;
        case 0x54: result->setFloat(model->getSizeX()); break;
        case 0x55: result->setFloat(model->getSizeZ()); break;
        case 0x56: result->setFloat(model->getSizeY()); break;
        case 0x57: result->setFloat(fn_8003B794(model)); break;
        case 0x59: result->setFloat(fn_8003B7FC(model)); break;
        case 0x5A:
            vec = fn_8003B890(model);
            script->setResult(vec);
            break;
        case 0x5C:
            vec = fn_8003A430(model, args[1].toInt(), args[2].toFloat());
            script->setResult(vec);
            break;
        case 0x5E:
            fn_8003AF50(model, toVec(&args[1]), args[2].toInt(), args[3].toFloat(), args[4].toFloat(), args[5].toInt());
            break;
        case 0x79:
            request._0 = REQUEST_SPECIES_MODEL;
            request._4.asModel = model;
            request._8 = args[1].toInt();
            request._C[0] = args[2].toInt();
            request._C[1] = args[3].toInt();
            request._C[2] = args[4].toInt();
            request._C[3] = args[5].toInt();
            lbl_8063E9C0->push(request);
            model->setFlag8000(TRUE);
            break;
        case 0x7A:
            request._0 = REQUEST_TRAINER_MODEL;
            request._4.asModel = model;
            request._8 = args[1].toInt();
            request._C[0] = args[2].toInt();
            lbl_8063E9C0->push(request);
            model->setFlag8000(TRUE);
            break;
        case 0x37:
            if (model->hasFlag8000()) {
                result->setInt(1);
            } else {
                result->setInt(0);
            }
            break;
        case 0x61: {
            Unk8063EAB8 *field = fn_80045590();
            if (field != NULL) {
                Unk80036F88 *target = fn_80045B00(field, args[1].toInt(), 0);
                if (target != NULL) {
                    fn_80038D08(model, target, args[2].toFloat(), args[3].toInt());
                }
            }
            break;
        }
        case 0x9E: {
            Unk8063EAB8 *field = fn_80045590();
            if (field != NULL) {
                Unk80036F88 *target = fn_80045B00(field, args[1].toInt(), 0);
                if (target != NULL) {
                    fn_80038E58(model, target);
                }
            }
            break;
        }
        case 0x62: fn_80038FB0(model); break;
        case 0x66: fn_8003DB24(model); break;
        case 0x63: fn_8003DB34(model, args[1].toFloat(), args[2].toFloat()); break;
        case 0x67: fn_8003DD90(model); break;
        case 0x64: fn_8003DDA4(model, args[1].toInt()); break;
        case 0x68: result->setInt(fn_8003DE50(model)); break;
        case 0x65: fn_8003DE58(model); break;
        case 0x69:
            request._0 = REQUEST_FILE_MODEL;
            request._4.asModel = model;
            request._8 = args[1].toInt();
            request._C[0] = args[2].toInt();
            lbl_8063E9C0->push(request);
            model->setFlag8000(TRUE);
            break;
        case 0x98: {
            result->setInt(0);
            Unk80024914 *scripts = getScripts();
            if (scripts != NULL) {
                if (fn_80037924(model, fn_80025368(scripts), args[1].toInt())) {
                    fn_8003B8D4(model, 0.f);
                    model->set50C(0);
                    result->setInt(1);
                }
            }
            break;
        }
        case 0x85: fn_8003B044(model, args[1]._4.asModel, args[2].toInt(), args[3].toInt()); break;
        case 0x86: fn_8003B14C(model); break;
        case 0x99:
            fn_8003B1CC(model, DEG_TO_RAD * args[1].toFloat(), DEG_TO_RAD * args[2].toFloat(), args[3].toFloat());
            break;
        case 0x9A:
            fn_8003B2D0(model,
                        DEG_TO_RAD * args[1].toFloat(),
                        DEG_TO_RAD * args[2].toFloat(),
                        args[3].toFloat(),
                        args[4].toFloat(),
                        args[5].toInt());
            break;
        case 0x88: result->setInt(model->getTrainer()); break;
        case 0x8A: fn_8003C224(model, fn_800284B0, (u8)args[1].toInt(), (u32)script, args[2].toInt()); break;
        case 0x8B:
            result->setInt(0);
            if (model->get520()) {
                result->setInt(1);
            }
            break;
        case 0x91: model->setFlag20000(args[1].toInt() != 0); break;
        case 0x9B: fn_8003DF1C(model, args[1].toInt() != 0); break;
    }
    return 1;
}
