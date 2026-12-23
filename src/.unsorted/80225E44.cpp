#include ".unsorted/80225E44.hpp"

#include "common.hpp"

/* 0x8063F630 */ static Unk80225E44 *lbl_8063F630; // the first object

Unk80225E44::Unk80225E44(u32 floorId, gsapi::FloorModuleInterface *module) {
    _04 = floorId;
    _08 = NULL;
    _0C = NULL;
    _10 = NULL;
    _18 = module;
    _00 = 1;
    fn_80225F70(floorId);
}

Unk80225E44::Unk80225E44(u32 floorId, Unk80225E94 arg1, Unk80225E94 arg2, Unk80225E94 arg3) {
    _04 = floorId;
    _08 = arg1;
    _0C = arg2;
    _10 = arg3;
    _18 = NULL;
    _00 = 0;
    fn_80225F70(floorId);
}

Unk80225E44::~Unk80225E44() {
    Unk80225E44 *object = lbl_8063F630;
    if (!object) {
        return;
    }
    Unk80225E44 *prev = NULL;
    while (object) {
        if (object == this) {
            if (prev) {
                prev->_14 = object->_14;
            } else {
                lbl_8063F630 = object->_14;
            }
            break;
        }
        prev = object;
        object = object->_14;
    }
}

// TODO Puts the object in the list. BUG: an object with the highest id goes in front of the last one, not after it.
void Unk80225E44::fn_80225F70(u32 floorId) {
    _14 = NULL;
    Unk80225E44 *object = lbl_8063F630;
    if (!object) {
        lbl_8063F630 = this;
        return;
    }
    Unk80225E44 *prev = NULL;
    while (object) {
        if (object->_04 > floorId || !object->_14) {
            break;
        }
        prev = object;
        object = object->_14;
    }
    if (object) {
        if (prev) {
            prev->_14 = this;
        } else {
            lbl_8063F630 = this;
        }
        _14 = object;
    }
}

// TODO Returns the first object of a floor, or NULL.
Unk80225E44 *Unk80225E44::fn_80225FE0(u32 floorId) {
    Unk80225E44 *object = lbl_8063F630;
    if (!object) {
        return NULL;
    }
    while (object) {
        if (object->_04 == floorId) {
            return object;
        }
        object = object->_14;
    }
    return NULL;
}

// TODO Calls the first function of the module.
void Unk80225E44::fn_80226020(u32 floorId, u32 arg1) {
    if (_00 == 1) {
        if (_18) {
            _18->fn_8000A810(floorId, arg1);
        }
    }
}

// TODO Calls the second function of the module, or the first callback.
void Unk80225E44::fn_8022604C(u32 floorId, u32 arg1) {
    if (_00 == 1) {
        if (_18) {
            _18->fn_8000A814(floorId, arg1);
        }
    } else if (_08) {
        _08(floorId, arg1);
    }
}

// TODO Calls the third function of the module, or the second callback.
void Unk80225E44::fn_80226094(u32 floorId, u32 arg1) {
    if (_00 == 1) {
        if (_18) {
            _18->fn_8000A91C(floorId, arg1);
        }
    } else if (_0C) {
        _0C(floorId, arg1);
    }
}

// TODO Calls the fourth function of the module, or the third callback.
void Unk80225E44::fn_802260DC(u32 floorId, u32 arg1) {
    if (_00 == 1) {
        if (_18) {
            _18->fn_8000A95C(floorId, arg1);
        }
    } else if (_10) {
        _10(floorId, arg1);
    }
}

// TODO Calls the fifth function of the module.
void Unk80225E44::fn_80226124(u32 floorId, u32 arg1) {
    if (_00 == 1) {
        if (_18) {
            _18->fn_8000A9B4(floorId, arg1);
        }
    }
}

gsapi::FloorModuleLocalFuntion::~FloorModuleLocalFuntion() {}

void gsapi::FloorModuleLocalFuntion::fn_8000A810(u32 floorId, u32 arg1) {
    Unk80225E44 *object = Unk80225E44::fn_80225FE0(floorId);
    if (object) {
        object->fn_80226020(floorId, arg1);
    }
}

void gsapi::FloorModuleLocalFuntion::fn_8000A814(u32 floorId, u32 arg1) {
    Unk80225E44 *object = Unk80225E44::fn_80225FE0(floorId);
    if (object) {
        object->fn_8022604C(floorId, arg1);
    }
}

void gsapi::FloorModuleLocalFuntion::fn_8000A91C(u32 floorId, u32 arg1) {
    Unk80225E44 *object = Unk80225E44::fn_80225FE0(floorId);
    if (object) {
        object->fn_80226094(floorId, arg1);
    }
}

void gsapi::FloorModuleLocalFuntion::fn_8000A95C(u32 floorId, u32 arg1) {
    Unk80225E44 *object = Unk80225E44::fn_80225FE0(floorId);
    if (object) {
        object->fn_802260DC(floorId, arg1);
    }
}

void gsapi::FloorModuleLocalFuntion::fn_8000A9B4(u32 floorId, u32 arg1) {
    Unk80225E44 *object = Unk80225E44::fn_80225FE0(floorId);
    if (object) {
        object->fn_80226124(floorId, arg1);
    }
}

// TODO Name: returns the name of the module.
const char *gsapi::FloorModuleLocalFuntion::fn_8000AA98() {
    return "floorLocalFunction";
}

// TODO The rest is for modules that keep data in the save data. This one has none.
u32 gsapi::FloorModuleLocalFuntion::fn_8000AA80() {
    return 0;
}

u32 gsapi::FloorModuleLocalFuntion::fn_8000AA88(u32) {
    return 0;
}

void gsapi::FloorModuleLocalFuntion::fn_8000AA90(u32, const void *buffer, u32 size) {}

void gsapi::FloorModuleLocalFuntion::fn_8000AA94(u32, void *buffer, u32 size) {}
