#include ".unsorted/8002A910.hpp"

#include "gs/GSinput.hpp"

#include "common.hpp"

// TODO Script functions that read a controller; args[1] is its channel.
s32 fn_8002A910(Unk80025390 *script, s32 function, Unk8022898C *args, Unk8022898C *result) {
    GSinputDevice *device = GSinput::getDevice(args[1].toInt());
    if (!device) {
        result->setFloat(0.f);
        return SCRIPT_CALL_DONE;
    }
    switch (function) {
        case 1:  break;
        case 17: result->setFloat(device->mStick1PosRaw.x); break;
        case 18: result->setFloat(device->mStick1PosRaw.y); break;
        case 19: result->setFloat(device->mStick2PosRaw.y); break; // probably meant to be x
        case 20: result->setFloat(device->mStick2PosRaw.y); break;
        case 21: result->setFloat(device->mStick1Pos.x); break;
        case 22: result->setFloat(device->mStick1Pos.y); break;
        case 23: result->setFloat(device->mStick2Pos.x); break;
        case 24: result->setFloat(device->mStick2Pos.y); break;
        case 25: result->setInt(device->mButtons); break;
        case 26: result->setInt(device->mButtonsDown); break;
        case 27: result->setInt(device->mButtons & ~device->mButtonsDown); break;
        case 28: result->setInt(device->_884._C); break;
        case 29: result->setInt(device->_8a4._8); break;
        case 30: result->setFloat(device->_28); break;
        case 31: result->setFloat(device->_2c); break;
        case 32: result->setFloat(device->fn_80244168(args[2].toInt())); break;
        case 35: {
            u32 buttons = args[2].toInt();
            s32 status = SCRIPT_CALL_WAIT;
            if (device->mButtonsDown & buttons) {
                status = 0;
            }
            return status;
        }
        default: result->setFloat(0.f); break;
    }
    return SCRIPT_CALL_DONE;
}
