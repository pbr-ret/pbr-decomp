#include ".unsorted/800324A8.hpp"

#include ".unsorted/80036F88.hpp"
#include ".unsorted/8004F37C.hpp"

#include "common.hpp"

// TODO Script functions of the light of 8004F37C.
s32 fn_800324A8(Unk80025390 *script, s32 function, Unk8022898C *args, Unk8022898C *result) {
    Unk8004F424 *owner = fn_8004F41C();
    if (!owner) {
        return SCRIPT_CALL_DONE;
    }
    Unk8004F4D4 *light = owner->fn_8004F4C4();
    if (!light) {
        return SCRIPT_CALL_DONE;
    }
    GScolor<u8> color;
    switch (function) {
        case 35: light->fn_8004F62C(args[1].toInt()); break;
        case 18:
            if (args[1]._00 == SCRIPT_VALUE_80036F88 && args[1].as80036F88) {
                light->fn_8004FA7C(args[1].as80036F88);
            }
            break;
        case 25:
            if (args[1]._00 == SCRIPT_VALUE_80036F88 && args[1].as80036F88) {
                light->fn_8004FBB0(args[1].as80036F88);
            }
            break;
        case 32: light->fn_8004FB10(); break;
        case 17: light->fn_8004FA38(args[1].toInt() != 0); break;
        case 19: light->fn_8004FCE0(*args[1].toVector()); break;
        case 22: light->fn_8004FD5C(*args[1].toVector(), args[2].toFloat(), args[3].toInt()); break;
        case 33: light->fn_8004FDF8(*args[1].toVector()); break;
        case 34: light->fn_8004FE58(*args[1].toVector(), args[2].toFloat(), args[3].toInt()); break;
        case 21:
            if (args[1]._00 == SCRIPT_VALUE_80036F88 && args[1].as80036F88) {
                Unk80036F88 *object = args[1].as80036F88;
                s32 kind = args[2].toInt();
                s32 flags = args[3].toInt();
                light->fn_8004FC14(fn_800398EC(object, kind), flags);
            }
            break;
        case 20:
            color = GScolor<u8>(args[1].toInt(), args[2].toInt(), args[3].toInt(), args[4].toInt());
            light->fn_8004FEF4(color);
            break;
        case 23:
            color = GScolor<u8>(args[1].toInt(), args[2].toInt(), args[3].toInt(), args[4].toInt());
            light->fn_8004FF8C(color, args[5].toFloat(), args[6].toInt());
            break;
        case 24: {
            GSvec rotation = *args[1].toVector();
            rotation.x = DEG_TO_RAD * rotation.x;
            rotation.y = DEG_TO_RAD * rotation.y;
            rotation.z = DEG_TO_RAD * rotation.z;
            light->fn_80050020(rotation);
            break;
        }
    }
    return SCRIPT_CALL_DONE;
}
