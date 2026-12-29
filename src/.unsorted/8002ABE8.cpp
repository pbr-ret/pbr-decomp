#include ".unsorted/8002ABE8.hpp"

#include ".unsorted/80032FE8.hpp"
#include "gs/GScolor.hpp"
#include "gs/GSmath.hpp"
#include "gs/GSrender.hpp"

#include "common.hpp"

// Inlines that this unit has out of line, from fn_8002BA54 to fn_8002BAF0. 800C5968.cpp has its own GSrender, so the
// header of the structure cannot include that of the engine.
inline f32 Unk80035380::getPixelX0() {
    return _0c._0[0] * GSrender::sInstance->mRenderMode.fbWidth;
}

inline f32 Unk80035380::getPixelY0() {
    return _0c._0[1] * GSrender::sInstance->mRenderMode.efbHeight;
}

inline f32 Unk80035380::getPixelX1() {
    return _0c._0[2] * GSrender::sInstance->mRenderMode.fbWidth;
}

inline f32 Unk80035380::getPixelY1() {
    return _0c._0[3] * GSrender::sInstance->mRenderMode.efbHeight;
}

// TODO Name; the commands of the scripts for the viewports, screen layouts and screen effects of unit 80032FE8
BOOL fn_8002ABE8(AppScript *script, s32 command, Unk8022DD34 *args, Unk8022DD34 *result) {
    GScolor<u8> color;
    Unk80033090 *manager = fn_80033088();
    if (manager == NULL) {
        return 1;
    }
    if (command != 1) {
        if (args[0]._0 != 0x22) {
            return 1;
        }
        fn_80033B7C(manager, args[0]._4.asInt);
    }

    switch (command) {
        case 0x11: {
            Unk80035380 *viewport = fn_80033B7C(manager, args[1].toInt());
            if (viewport != NULL) {
                result->_0 = 0x23;
                result->_2 = 0;
                result->_4.asInt = fn_800353F4(viewport);
            } else {
                result->setInt(0);
            }
            break;
        }
        case 0x12: {
            Unk80035380 *viewport = fn_80033B7C(manager, args[1].toInt());
            if (viewport != NULL) {
                fn_800354FC(viewport, args[2].toFloat(), args[3].toFloat(), args[4].toFloat(), args[5].toFloat());
            }
            return 1;
        }
        case 0x13: {
            Unk80035380 *viewport = fn_80033B7C(manager, args[1].toInt());
            if (viewport != NULL) {
                fn_80035628(viewport);
            }
            return 1;
        }
        case 0x14: {
            Unk80035380 *viewport = fn_80033B7C(manager, args[1].toInt());
            if (viewport != NULL) {
                result->setFloat(viewport->getPixelX0());
            }
            return 1;
        }
        case 0x15: {
            Unk80035380 *viewport = fn_80033B7C(manager, args[1].toInt());
            result->setFloat(viewport->getPixelY0());
            return 1;
        }
        case 0x16: {
            Unk80035380 *viewport = fn_80033B7C(manager, args[1].toInt());
            if (viewport != NULL) {
                result->setFloat(viewport->getPixelX1());
            }
            return 1;
        }
        case 0x17: {
            Unk80035380 *viewport = fn_80033B7C(manager, args[1].toInt());
            if (viewport != NULL) {
                result->setFloat(viewport->getPixelY1());
            }
            return 1;
        }
        case 0x18: {
            Unk80035380 *viewport = fn_80033B7C(manager, args[1].toInt());
            if (viewport != NULL) {
                fn_80035690(viewport,
                            args[2].toFloat(),
                            args[3].toFloat(),
                            args[4].toFloat(),
                            args[5].toFloat(),
                            args[6].toFloat(),
                            args[7].toInt());
            }
            return 1;
        }
        case 0x19: {
            u32 index = args[1].toInt();
            if (index <= 1) {
                Unk80035380 *viewport = fn_80033B7C(manager, index);
                if (viewport != NULL && fn_80035914(viewport) != 0) {
                    result->setInt(1);
                    return 1;
                }
            }

            result->setInt(fn_80034930(manager));
            return 1;
        }
        case 0x1A: fn_80033C0C(manager); return 1;
        case 0x22: fn_80033C6C(manager); return 1;
        case 0x1B: fn_800348BC(manager, args[1].toInt()); return 1;
        case 0x1C:
            fn_800340D0(manager, args[1].toFloat(), args[2].toFloat(), args[3].toFloat(), args[4].toFloat());
            return 1;
        case 0x1E: fn_80034170(manager, args[1].toFloat()); return 1;
        case 0x20: fn_80034280(manager, args[1].toFloat()); return 1;
        case 0x1D:
            fn_80034390(manager,
                        args[1].toFloat(),
                        args[2].toFloat(),
                        args[3].toFloat(),
                        args[4].toFloat(),
                        args[5].toFloat(),
                        args[6].toInt());
            return 1;
        case 0x1F: fn_80034494(manager, args[1].toFloat(), args[2].toFloat(), args[3].toInt()); return 1;
        case 0x21: fn_8003452C(manager, args[1].toFloat(), args[2].toFloat(), args[3].toInt()); return 1;
        case 0x23:
            fn_80034630(manager, args[1].toFloat(), args[2].toInt(), args[3].toFloat(), args[4].toInt());
            return 1;
        case 0x24:
            fn_800345C4(manager, args[1].toFloat(), args[2].toInt(), args[3].toFloat(), args[4].toInt());
            return 1;
        case 0x6A:
            fn_8003469C(manager,
                        args[1].toFloat(),
                        args[2].toFloat(),
                        args[3].toFloat(),
                        args[4].toInt(),
                        args[5].toFloat(),
                        args[6].toFloat(),
                        args[7].toInt());
            break;
        case 0x6B:
            fn_800347BC(manager,
                        args[1].toFloat(),
                        args[2].toFloat(),
                        args[3].toFloat(),
                        args[4].toInt(),
                        args[5].toFloat(),
                        args[6].toFloat(),
                        args[7].toInt());
            break;
        case 0x40: fn_80034E68(manager, args[1].toInt() != 0); break;
        case 0x41: fn_80034EA0(manager, args[1].toFloat()); break;
        case 0x4E: fn_80034EDC(manager, args[1].toFloat(), args[2].toFloat(), args[3].toInt()); break;
        case 0x42: fn_80034FA4(manager, args[1].toInt() != 0); break;
        case 0x43: fn_80034FAC(manager, args[1].toFloat()); break;
        case 0x6F: fn_8003500C(manager, args[1].toFloat(), args[2].toFloat(), args[3].toInt()); break;
        case 0x44: fn_80035078(manager, args[1].toInt() != 0); break;
        case 0x45: fn_80035080(manager, args[1].toInt()); break;
        case 0x46: fn_800350A0(manager, args[1].toInt()); break;
        case 0x6D: fn_800350B4(manager, args[1].toFloat(), args[2].toFloat()); break;
        case 0x6E:
            fn_80035148(manager, args[1].toFloat(), args[2].toFloat(), args[3].toFloat(), args[4].toInt());
            break;
        case 0x47: fn_80035278(manager, args[1].toInt() != 0); break;
        case 0x48: fn_80035280(manager, args[1].toFloat()); break;
        case 0x49: fn_800352AC(manager, args[1].toInt()); break;
        case 0x4A: fn_800352CC(manager, args[1].toInt()); break;
        case 0x69: fn_800352E0(manager, args[1].toInt(), args[2].toFloat(), args[3].toInt()); break;
        case 0x4B: {
            Unk80035380 *viewport = fn_80033B7C(manager, args[1].toInt());
            if (viewport != NULL && args[2]._0 == 0x21) {
                fn_80035A40(viewport, args[2]._4.asModel);
            }
            break;
        }
        case 0x4C: {
            Unk80035380 *viewport = fn_80033B7C(manager, args[1].toInt());
            if (viewport != NULL) {
                fn_80035A50(viewport, args[2].toInt());
            }
            break;
        }
        case 0x4D: {
            Unk80035380 *viewport = fn_80033B7C(manager, args[1].toInt());
            if (viewport != NULL) {
                fn_80035AB8(viewport);
            }
            break;
        }
        case 0x4F: return 1;
        case 0x54: fn_80034A38(manager, args[1].toInt()); return 1;
        case 0x59: fn_80034AB8(manager, args[1].toFloat()); return 1;
        case 0x50:
        case 0x55:
        case 0x5A:
            Unk8002A850<u8>::set(color, args[1].toInt(), args[2].toInt(), args[3].toInt(), args[4].toInt());
            fn_80034B10(manager, &color);
            return 1;
        case 0x51:
        case 0x56:
        case 0x5B: fn_80034B34(manager, args[1].toFloat(), args[2].toFloat()); return 1;
        case 0x52:
        case 0x57:
        case 0x5C: fn_80034B40(manager, args[1].toFloat() * DEG_TO_RAD); return 1;
        case 0x53:
        case 0x58: fn_80034B48(manager, args[1].toFloat(), args[2].toFloat()); return 1;
        case 0x5D:
            Unk8002A850<u8>::set(color, args[1].toInt(), args[2].toInt(), args[3].toInt(), args[4].toInt());
            fn_80034B54(manager, 5, &color, args[5].toFloat(), args[6].toInt());
            return 1;
        case 0x5E:
            fn_80034BA0(manager, args[1].toFloat(), args[2].toFloat(), 5, args[3].toFloat(), args[4].toInt());
            return 1;
        case 0x5F:
            fn_80034C30(manager, args[1].toFloat() * DEG_TO_RAD, 5, args[2].toFloat(), args[3].toInt());
            return 1;
        case 0x60:
            fn_80034C88(manager, args[1].toFloat(), args[2].toFloat(), 5, args[3].toFloat(), args[4].toInt());
            return 1;
        case 0x61:
            Unk8002A850<u8>::set(color, args[1].toInt(), args[2].toInt(), args[3].toInt(), args[4].toInt());
            fn_80034B54(manager, 6, &color, args[5].toFloat(), args[6].toInt());
            return 1;
        case 0x62:
            fn_80034BA0(manager, args[1].toFloat(), args[2].toFloat(), 6, args[3].toFloat(), args[4].toInt());
            return 1;
        case 0x63:
            fn_80034C30(manager, args[1].toFloat() * DEG_TO_RAD, 6, args[2].toFloat(), args[3].toInt());
            return 1;
        case 0x64:
            fn_80034C88(manager, args[1].toFloat(), args[2].toFloat(), 6, args[3].toFloat(), args[4].toInt());
            return 1;
        case 0x65:
            Unk8002A850<u8>::set(color, args[1].toInt(), args[2].toInt(), args[3].toInt(), args[4].toInt());
            fn_80034B54(manager, 7, &color, args[5].toFloat(), args[6].toInt());
            return 1;
        case 0x66:
            fn_80034BA0(manager, args[1].toFloat(), args[2].toFloat(), 7, args[3].toFloat(), args[4].toInt());
            return 1;
        case 0x67:
            fn_80034C30(manager, args[1].toFloat() * DEG_TO_RAD, 7, args[2].toFloat(), args[3].toInt());
            return 1;
        case 0x68: fn_80034D18(manager, args[1].toFloat(), args[2].toFloat(), args[3].toInt()); return 1;
        case 0x6C:
            fn_80034D68(manager,
                        args[1].toFloat(),
                        args[2].toFloat(),
                        args[3].toFloat(),
                        args[4].toInt(),
                        args[5].toFloat(),
                        args[6].toFloat(),
                        args[7].toInt());
            break;
    }
    return 1;
}
