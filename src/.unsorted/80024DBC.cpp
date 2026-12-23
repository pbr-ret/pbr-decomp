#include ".unsorted/80024DBC.hpp"

#include ".unsorted/80025390.hpp"
#include ".unsorted/8002DE2C.hpp"
#include ".unsorted/80226364.hpp"
#include ".unsorted/8022910C.hpp"
#include "gs/GScache.hpp"
#include "main.hpp"

#include <string.h>

#include "common.hpp"

// TODO Replace with proper imports
extern "C" void fn_8023EB58(void *arg0, void (*arg1)(), void (*arg2)(), s32 arg3, s32 arg4);

extern void *lbl_8063F778;

Unk80024914 *lbl_8063E9B0;

// TODO Creates a script object, or returns NULL.
Unk80025390 *fn_80024DBC() {
    Unk80025390 *object = new Unk80025390();
    if (object) {
        object->_93C = 1;
        return object;
    }
    return NULL;
}

// TODO Callback registered by fn_80024E54; updates the scripts.
void fn_80024E04() {
    Unk80024914 *obj = lbl_8063E9B0;
    if (obj) {
        fn_80024FC0(obj, fn_8000739C());
    }
}

// TODO Callback registered by fn_80024E54, next to fn_80024E04.
void fn_80024E40() {
    if (lbl_8063E9B0) {
        fn_80025024(lbl_8063E9B0);
    }
}

// TODO Called once by main; registers the callbacks and creates the object.
void fn_80024E54() {
    fn_8023EB58(lbl_8063F778, fn_80024E04, fn_80024E40, 3, 0xc);
    lbl_8063E9B0 = new Unk80024914();
}

Unk80024914::Unk80024914() {
    _00 = new Unk80025390();
    _00->_93C = 1;
    _04 = new Unk80025390();
    _04->_93C = 1;
    _08 = 0;
    _0C = 0;
    for (s32 i = 0; i < 4; i++) {
        _10[i]._00 = 0;
        _10[i]._06 = 12;
        _10[i]._08 = 12;
        _10[i]._02 = 0;
        _10[i]._04 = 0;
        _10[i]._0A = 255;
        _10[i]._0B = 255;
        _10[i]._0C = 255;
        _10[i]._0D = 255;
    }
}

// TODO Updates both script objects.
void fn_80024FC0(Unk80024914 *obj, f32 deltaTime) {
    if (obj->_00) {
        obj->_00->fn_8022ABA8(deltaTime);
    }
    if (obj->_04) {
        obj->_04->fn_8022ABA8(deltaTime);
    }
    fn_80030070(deltaTime);
}

// TODO Name: the function that it calls is empty
void fn_80025024(Unk80024914 *obj) {
    if (obj->_00 && obj->_08) {
        obj->_00->fn_8022D6C0();
    }
}

// TODO Loads a script file, unless the cached file is of another type.
void fn_80025048(Unk80024914 *obj, int arg1, u32 fsysId, u32 fileId) {
    void *file = GScache::getCachedFile(fsysId, fileId);
    if (file == NULL || memcmp(file, "TCOD", 4) == 0) {
        if (arg1 == 0) {
            obj->_04->fn_800254EC(fsysId, fileId);
        } else {
            obj->_00->fn_800254EC(fsysId, fileId);
        }
    }
}

// TODO Returns a script object by its number; 1 is the one of the floor.
Unk80228A54 *fn_800250E8(Unk80024914 *obj, int arg1) {
    if (arg1 == 0) {
        return obj->_04;
    }
    if (arg1 == 2) {
        return obj->_00;
    }
    if (arg1 == 1) {
        return (Unk80228A54 *)fn_80226910(lbl_8063F640);
    }
    return NULL;
}

// TODO Clears a script object.
void fn_80025120(Unk80024914 *obj, int arg1) {
    if (arg1 == 0) {
        obj->_04->fn_80229F44();
    } else {
        obj->_00->fn_8022A9AC(fn_80226868(lbl_8063F640));
        obj->_00->fn_80229F44();
    }
}

// TODO Calls a script function by its id. Passes 1 to fn_8022A2B4 where fn_800251F8 passes 0.
u32 fn_80025178(Unk80024914 *obj, int arg1, u32 function, u32 arg3, u32 arg4, u32 arg5, u32 arg6) {
    u32 result = 0;
    Unk8022898C args[4];
    args[0]._00 = 1;
    args[0]._04 = arg3;
    args[1]._00 = 1;
    args[1]._04 = arg4;
    args[2]._00 = 1;
    args[2]._04 = arg5;
    args[3]._00 = 1;
    args[3]._04 = arg6;
    Unk80228A54 *script = fn_800250E8(obj, arg1);
    if (script) {
        result = script->fn_8022A2B4(function, args, 4, 1);
    }
    return result;
}

// TODO Calls a script function by its id.
u32 fn_800251F8(Unk80024914 *obj, int arg1, u32 function, u32 arg3, u32 arg4, u32 arg5, u32 arg6) {
    u32 result = 0;
    Unk8022898C args[4];
    args[0]._00 = 1;
    args[0]._04 = arg3;
    args[1]._00 = 1;
    args[1]._04 = arg4;
    args[2]._00 = 1;
    args[2]._04 = arg5;
    args[3]._00 = 1;
    args[3]._04 = arg6;
    Unk80228A54 *script = fn_800250E8(obj, arg1);
    if (script) {
        result = script->fn_8022A2B4(function, args, 4, 0);
    }
    return result;
}

// TODO Calls a script function by its name, through fn_800251F8.
u32 fn_80025278(Unk80024914 *obj, int arg1, const char *name, u32 arg3, u32 arg4, u32 arg5, u32 arg6) {
    return fn_800251F8(obj, arg1, fn_800250E8(obj, arg1)->fn_8022D02C(name), arg3, arg4, arg5, arg6);
}

// TODO Calls a script function by its name, through fn_80025178.
u32 fn_800252EC(Unk80024914 *obj, int arg1, const char *name, u32 arg3, u32 arg4, u32 arg5, u32 arg6) {
    return fn_80025178(obj, arg1, fn_800250E8(obj, arg1)->fn_8022D02C(name), arg3, arg4, arg5, arg6);
}

// TODO Stores the id of the archive that the scripts are from.
void fn_80025360(Unk80024914 *obj, u32 fsysId) {
    obj->_0C = fsysId;
}

// TODO Returns the id of the archive that the scripts are from.
u32 fn_80025368(Unk80024914 *obj) {
    return obj->_0C;
}
