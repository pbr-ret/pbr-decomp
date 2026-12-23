#include ".unsorted/800310D8.hpp"

#include ".unsorted/80024DBC.hpp"
#include ".unsorted/800478C0.hpp"
#include ".unsorted/8004D724.hpp"

#include <stdio.h>

#include "common.hpp"

// TODO Name: the commands of the AppScript dispatcher fn_800256E4 for the effect sequences of unit 800478C0
BOOL fn_800310D8(AppScript *script, s32 command, Unk8022DD34 *args, Unk8022DD34 *result) {
    Unk800478E4 *sequence = NULL;
    Unk8063EAF0 *pool = fn_8004D80C();
    if (pool == NULL) {
        return TRUE;
    }

    if (command != 1 && args[0]._0 == 0x2C) {
        sequence = args[0]._4.asSequence;
        if (sequence == NULL) {
            return TRUE;
        }
    }

    switch (command) {
        case 0x1: {
            Unk800478E4 *newSequence = pool->fn_8004DD98();
            if (newSequence != NULL) {
                result->_0 = 0x2C;
                result->_2 = 1;
                result->_4.asSequence = newSequence;
            }
            break;
        }
        case 0x2:
            if (sequence != NULL) {
                pool->fn_8004DDCC(sequence);
                args[0]._0 = 1;
                args[0]._2 = 0;
                args[0]._4.asInt = 0;
            }
            break;
        case 0x11: {
            char path[0x80];
            sprintf(path, "script/esq/%s", toString(&args[1], script->_9A0));
            if (sequence->fn_80047B7C(path)) {
                result->setInt(1);
            } else {
                result->setInt(0);
            }
            break;
        }
        case 0x18:
            if (args[1]._0 == 0x21 && args[1]._4.asModel != NULL) {
                sequence->fn_80047EE4(args[1]._4.asModel);
            } else {
                sequence->fn_80047EE4(NULL);
            }
            break;
        case 0x12: sequence->fn_80048208(args[1].toFloat()); break;
        case 0x23: sequence->fn_800481EC(); break;
        case 0x13: sequence->fn_800482AC(); break;
        case 0x15: result->setInt(sequence->fn_8004828C(args[1].toInt())); break;
        case 0x21: result->setInt(sequence->fn_8004828C(0)); break;
        case 0x16: result->setFloat(sequence->_10); break;
        case 0x17: result->setFloat(sequence->_0c); break;
        case 0x19:
            result->setInt(0);
            if (args[1]._0 == 1) {
                Unk80024914 *obj = lbl_8063E9B0;
                if (obj != NULL && sequence->fn_80047BDC(fn_80025368(obj), args[1].toInt())) {
                    result->setInt(1);
                }
            }
            break;
        case 0x20:
            result->setInt(0);
            if (args[1]._0 == 1) {
                if (sequence->fn_80047BDC(args[1].toInt(), args[2].toInt())) {
                    result->setInt(1);
                }
            }
            break;
        case 0x22: sequence->_20 = args[1].toInt(); break;
        case 0x24:
            result->_2 = 0;
            result->_4.asModel = sequence->_34;
            if (result->_4.asModel != NULL) {
                result->_0 = 0x21;
            } else {
                result->_0 = 1;
            }
            break;
        case 0x25: sequence->_00 |= 0x20; break;
    }
    return TRUE;
}
