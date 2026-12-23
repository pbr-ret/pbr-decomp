#include ".unsorted/80030320.hpp"

#include ".unsorted/800447E4.hpp"
#include "gs/GScolor.hpp"

#include "common.hpp"

// TODO Name: the commands of the AppScript dispatcher fn_800256E4 for the 8 texts of unit 800447E4
BOOL fn_80030320(AppScript *script, s32 command, Unk8022DD34 *args, Unk8022DD34 *result) {
    Unk8063EAA8 *manager = fn_80044848();
    Unk80044B64 *text;

    if (command != 1) {
        if (args[0]._0 != 0x2A) {
            return TRUE;
        }
        text = manager->getAt000(args[0]._4.asInt);
        if (text == NULL) {
            return TRUE;
        }
    } else {
        return TRUE;
    }

    switch (command) {
        case 0x11: text->fn_80044C20(args[1].toInt()); break;
        case 0x12: text->_00 = args[1].toInt() != 0; break;
        case 0x13: text->setPosition(args[1].toFloat(), args[2].toFloat()); break;
        case 0x14: text->fn_80044D14(args[1].toFloat(), args[2].toFloat(), args[3].toFloat(), args[4].toInt()); break;
        case 0x15: text->_1c = args[1].toInt(); break;
        case 0x17: text->_10 = GScolor<u8>(args[1].toInt(), args[2].toInt(), args[3].toInt(), args[4].toInt()); break;
        case 0x18: text->_01 = args[1].toInt(); break;
        case 0x19: text->_14 = GScolor<u8>(args[1].toInt(), args[2].toInt(), args[3].toInt(), args[4].toInt()); break;
        case 0x1A: text->_18 = GScolor<u8>(args[1].toInt(), args[2].toInt(), args[3].toInt(), args[4].toInt()); break;
        case 0x1B: text->fn_80044C98(args[1].toInt()); break;
        case 0x1C:
            if (args[1].toInt() != 0) {
                text->_20 |= 0x1;
            } else {
                text->_20 &= ~0x1;
            }
            break;
        case 0x1D:
            if (args[1].toInt() == 0) {
                text->_20 &= ~0x80;
            } else {
                text->_20 |= 0x80;
            }
            break;
        case 0x1E: result->setInt(text->fn_80044CD0()); break;
        case 0x1F: text->fn_80044C8C(args[1].toInt(), args[2].toInt()); break;
    }
    return TRUE;
}
