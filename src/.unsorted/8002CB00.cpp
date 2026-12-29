#include ".unsorted/8002CB00.hpp"

#include ".unsorted/80035CB0.hpp"
#include ".unsorted/80044F28.hpp"
#include ".unsorted/80226364.hpp"

#include "common.hpp"

// TODO Name; the commands of the scripts for the battle, on the objects of units 80035CB0 and 80044F28
BOOL fn_8002CB00(AppScript *script, s32 command, Unk8022DD34 *args, Unk8022DD34 *result) {
    Unk8063EAB8 *field = fn_80045590();
    Unk80035CB0 *battle = fn_80035D9C();

    switch (command) {
        case 0x10: result->setInt(fn_80035E38(battle)); return 1;
        case 0x11: result->setInt(fn_80035E48(battle)); return 1;
        case 0x12: result->setInt(fn_80035E58(battle)); return 1;
        case 0x13: result->setInt(fn_80035E68(battle)); return 1;
        case 0x14: result->setInt(fn_80035E78(battle)); return 1;
        case 0x15: result->setInt(fn_80035E88(battle)); return 1;
        case 0x77: result->setInt(lbl_8063F640->fn_8022683C()); return 1;
        case 0x87: result->setInt(fn_80035EA0(battle)); return 1;
        case 0x16: result->setInt(fn_80035ED8(battle)); return 1;
        case 0x17: result->setInt(fn_80035EA8(battle)); return 1;
        case 0x18: result->setInt(fn_80035EFC(battle)); return 1;
        case 0x71: result->setInt(fn_80035F14(battle)); return 1;
        case 0x72: result->setInt(fn_80035F2C(battle)); return 1;
        case 0x19: result->setInt(fn_8003611C(battle, args[1].toInt(), args[2].toInt())); return 1;
        case 0x29: result->setInt(fn_800360D0(battle)); return 1;
        case 0x20: result->setInt(fn_80036418(battle, args[1].toInt(), args[2].toInt())); return 1;
        case 0x2A: result->setInt(fn_80035F68(battle)); return 1;
        case 0x2B: result->setInt(fn_80035F50(battle)); return 1;
        case 0x24: result->setInt(fn_80036554(battle, args[1].toInt(), args[2].toInt(), 0)); return 1;
        case 0x2C: result->setInt(fn_80036554(battle, args[1].toInt(), args[2].toInt(), 1)); return 1;
        case 0x25: result->setInt(fn_80036844(battle, args[1].toInt(), args[2].toInt(), args[3].toInt())); return 1;
        case 0x26: {
            GSvec position;
            GSvec rotation;
            fn_8003684C(args[1].toInt(), &position, &rotation);
            script->setResult(position);
            return 1;
        }
        case 0x27:
            result->setFloat(0.f);
            if (args[1].toInt() & 1) {
                result->setFloat(180.f);
            }
            return 1;
        case 0x28: result->setInt(fn_8003698C(battle, args[1].toInt())); return 1;
        case 0x61: fn_800369C4(battle, args[1].toInt(), args[2].toInt()); return 1;
        case 0x50: fn_80035E40(battle, args[1].toInt()); return 1;
        case 0x51: fn_80035E50(battle, args[1].toInt()); return 1;
        case 0x52: fn_80035E60(battle, args[1].toInt()); return 1;
        case 0x53: fn_80035E70(battle, args[1].toInt()); return 1;
        case 0x54: fn_80035E80(battle, args[1].toInt()); return 1;
        case 0x55: fn_80035E90(battle, args[1].toInt()); return 1;
        case 0x66: result->setInt(lbl_8063F640->fn_8022683C()); return 1;
        case 0x56: fn_80035EE4(battle, args[1].toInt()); return 1;
        case 0x57: fn_80035EB4(battle, args[1].toInt()); return 1;
        case 0x65: result->setInt(fn_80035EC0(battle)); return 1;
        case 0x64: fn_80035ECC(battle, args[1].toInt()); return 1;
        case 0x89: fn_80035F20(battle, args[1].toInt()); return 1;
        case 0x8A: fn_80035F38(battle, args[1].toInt()); return 1;
        case 0x58: fn_80035F08(battle, args[1].toInt()); return 1;
        case 0x59: fn_80036308(battle, args[1].toInt(), args[2].toInt(), args[3].toInt()); return 1;
        case 0x5A: fn_800364BC(battle, args[1].toInt(), args[2].toInt(), args[3].toInt()); return 1;
        case 0x5E: fn_800369F4(battle, args[1].toInt(), args[2].toInt(), args[3].toInt()); return 1;
        case 0x75: fn_80035F5C(battle, args[1].toInt()); return 1;
        case 0x76: fn_80035F74(battle, args[1].toInt()); return 1;
        case 0x41:
            if (field != NULL) {
                Unk80036F88 *model1 = NULL;
                Unk80036F88 *model2 = NULL;
                Unk80036F88 *model3 = NULL;
                if (args[2]._0 == 0x21) {
                    model1 = args[2]._4.asModel;
                }
                if (args[3]._0 == 0x21) {
                    model2 = args[3]._4.asModel;
                }
                if (args[4]._0 == 0x21) {
                    model3 = args[4]._4.asModel;
                }
                fn_80045728(field, args[1].toInt(), model1, model2, model3);
            }
            return 1;
        case 0x42:
            if (field != NULL) {
                fn_800456BC(field);
            }
            return 1;
        case 0x70:
            if (field != NULL) {
                result->_2 = 0;
                result->_4.asModel = fn_80045B00(field, args[1].toInt(), 0);
                if (result->_4.asModel != NULL) {
                    result->_0 = 0x21;
                } else {
                    result->_0 = 1;
                }
            }
            break;
        case 0x67: result->setInt(fn_80036DA0(battle, args[1].toInt())); break;
        case 0x68: result->setInt(fn_80035F44(battle)); break;
        case 0x69: result->setInt(fn_80035F80(battle)); break;
        case 0x73:
            if (field != NULL) {
                fn_800464B0(field, args[1].toInt(), args[2].toInt());
            }
            break;
        case 0x74:
            if (field != NULL) {
                fn_80046928(field, args[1].toInt(), args[2].toInt());
            }
            break;
        case 0x88:
            if (field != NULL) {
                fn_80046860(field);
            }
            break;
        case 0x8B:
            if (field != NULL) {
                fn_80046F9C(field, args[1].toInt() != 0);
            }
            break;
        case 0x78:
            if (field != NULL) {
                fn_800470B4(field, args[1].toInt());
            }
            break;
        case 0x79:
            if (field != NULL) {
                fn_8004746C(field);
            }
            break;
        case 0x80:
            if (field != NULL) {
                fn_800463B4(field);
            }
            break;
        case 0x81:
            if (field != NULL) {
                fn_80046458(field);
            }
            break;
        case 0x82: result->setInt(fn_80035F8C(battle)); break;
        case 0x83:
            if (battle != NULL) {
                fn_80036F20(battle, args[1].toInt());
            }
            break;
        case 0x84:
            result->setInt(0);
            if (battle != NULL) {
                result->setInt(fn_80036F18(battle));
            }
            break;
        case 0x85:
            if (battle != NULL) {
                fn_80036F28(battle, args[1].toInt(), args[2].toInt() != 0);
            }
            break;
        case 0x86:
            if (battle != NULL) {
                result->setInt(fn_80036F50(battle, args[1].toInt()));
            }
            break;
    }
    return 1;
}
