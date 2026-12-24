#include ".unsorted/80025390.hpp"

#include ".unsorted/8000ADC0.hpp"
#include ".unsorted/80024914.hpp"
#include ".unsorted/800284B0.hpp"
#include ".unsorted/8002A910.hpp"
#include ".unsorted/8002ABE8.hpp"
#include ".unsorted/8002BB44.hpp"
#include ".unsorted/8002CB00.hpp"
#include ".unsorted/8002DE2C.hpp"
#include ".unsorted/80030134.hpp"
#include ".unsorted/80030320.hpp"
#include ".unsorted/80030BA0.hpp"
#include ".unsorted/800310D8.hpp"
#include ".unsorted/80031544.hpp"
#include ".unsorted/800321E4.hpp"
#include ".unsorted/800324A8.hpp"
#include ".unsorted/80032BC8.hpp"
#include ".unsorted/80035CB0.hpp"
#include ".unsorted/80036F88.hpp"
#include ".unsorted/8003E03C.hpp"
#include ".unsorted/80044F28.hpp"
#include ".unsorted/8004D724.hpp"
#include ".unsorted/8004DE88.hpp"
#include ".unsorted/8004E9F0.hpp"
#include ".unsorted/80162784.hpp"
#include ".unsorted/8022494C.hpp"
#include ".unsorted/8038F1CC.hpp"
#include "gs/GScache.hpp"
#include "gs/GSfsys.hpp"
#include "gs/GSinput.hpp"
#include "gs/GSrender.hpp"
#include "gs/GSthread.hpp"
#include "gs/scene/GSnull.hpp"

#include <revolution.h>
#include <stdio.h>
#include <string.h>

#include "common.hpp"

extern s32 lbl_8063F170;

/* 0x8063E9BE */ bool lbl_8063E9BE;
/* 0x8063E9BF */ bool lbl_8063E9BF;
/* 0x8063E9C0 */ Unk8002A864<Unk80025478> *lbl_8063E9C0;

AppScript::AppScript() {
    fn_80032E60(&_998);
    if (!lbl_8063E9BE) {
        lbl_8063E9C0 = new Unk8002A864<Unk80025478>(8);
        GSthreadManager::sInstance->createThread(0x65, fn_80027ED4, NULL, 0x4000, 8, 1);
        lbl_8063E9BE = true;
    }
    mFsysId = 0;
    mFileId = 0;
    lbl_8063E9BF = false;
}

AppScript::~AppScript() {}

// TODO Name; the file cache calls it before it frees the entry of AppScript::_998.
bool fn_800254E4(void *buffer, u32 fsysId, u32 fileId) {
    return true;
}

// TODO Name; loads the script of a cached file
void fn_800254EC(AppScript *script, u32 fsysId, u32 fileId) {
    void *file = GScache::getCachedFile(fsysId, fileId);
    if (file == NULL) {
        return;
    }
    switch (memcmp(file, "TCOD", 4)) {
        case 0:
            script->mFsysId = fsysId;
            script->mFileId = fileId;
            script->fn_80229EB4(file);
            if (script->_998._0 != 0) {
                script->_994 = (script->mFileId & 0x7FFF0000) | 1;
                GScache::setCacheEntryBuffer(&script->_998, script->mFsysId, script->_994, fn_800254E4);
            }
            break;
    }
}

// TODO Name; reads the animation sequences of the script file
void AppScript::fn_8022D708(CChank *blocks) {
    Unk8063EA80 *object = fn_8003E15C();
    Unk80224964 *block = fn_80224964(blocks, "MTBL", 0);
    if (block != NULL) {
        fn_80032E64(&_998, (Unk80032E64 *)block->_10);
        if (object != NULL && _998._0 != 0) {
            fn_8003E388(object, &_998);
        }
    }
}

// TODO Name; takes the animation sequences back from the object of unit 8003E03C
void AppScript::fn_8022D704() {
    Unk8063EA80 *object = fn_8003E15C();
    if (object != NULL && _998._0 != 0 && fn_8003E42C(object) == &_998) {
        fn_8003E388(object, NULL);
    }
}

// TODO Name; gives the animation sequences of the script to the object of unit 8003E03C
void fn_8002569C(AppScript *script) {
    Unk8063EA80 *object = fn_8003E15C();
    if (object != NULL && script->_998._0 != 0) {
        fn_8003E388(object, &script->_998);
    }
}

// TODO Name; runs a command of the object whose type is given
s32 AppScript::fn_80229E94(s32 type, s32 command, Unk8022DD34 *args, Unk8022DD34 *result) {
    switch (type) {
        case 0x21: return fn_80028564(this, command, args, result);
        case 0x22: return fn_8002ABE8(this, command, args, result);
        case 0x23: return fn_8002BB44(this, command, args, result);
        case 0x24: return fn_8002CB00(this, command, args, result);
        case 0x28: return fn_8002DE7C(this, command, args, result);
        case 0x10: return fn_8002A910(this, command, args, result);
        case 0x29: return fn_80030134(this, command, args, result);
        case 0x2B: return fn_80030BA0(this, command, args, result);
        case 0x2A: return fn_80030320(this, command, args, result);
        case 0x2C: return fn_800310D8(this, command, args, result);
        case 0x2D: return fn_80031544(this, command, args, result);
        case 0x11: return fn_80032228(this, command, args, result);
        case 0x2E: return fn_80032BC8(this, command, args, result);
        case 0x2F: return fn_800324A8(this, command, args, result);
    }
    return 1;
}

static inline void setEuler(GSquat &rotation, f32 x, f32 y, f32 z) {
    GSvec angles(x, y, z);
    GSmath::eulerToQuat(&rotation, &angles);
}

static inline GSvec rotate(GSquat &rotation, const GSvec &vec) {
    GSvec rotated(vec);
    GSmath::rotateVecByQuat(&rotated, &rotation);
    return rotated;
}

// TODO Name; runs a command that has no object. Returns 2 for the commands that wait.
s32 AppScript::fn_80229E9C(s32 command, Unk8022DD34 *args, Unk8022DD34 *result) {
    Unk8063EAF0 *pool = fn_8004D80C();
    Unk80024914 *scripts = lbl_8063E9B0;
    Unk80035CB0 *battle = fn_80035D9C();
    Unk8063EAB8 *field = fn_80045590();
    GScolor<u8> color;
    GSvec vec;

    switch (command) {
        case 0xC8: {
            GSinputDevice *device = GSinput::getDevice(0);
            if (device != NULL && (device->mButtonsDown & 0x40000)) {
                return 0;
            }
            return 2;
        }
        case 0xAA:
            if (pool != NULL) {
                Unk8004E9F0 *poolColor = &pool->_34c0;
                Unk8002A850<u8>::set(color, args[0].toInt(), args[1].toInt(), args[2].toInt(), args[3].toInt());
                poolColor->fn_8004EBA0((GXColor *)&color);
            }
            break;
        case 0xAB:
            if (pool != NULL) {
                Unk8004E9F0 *poolColor = &pool->_34c0;
                Unk8002A850<u8>::set(color, args[0].toInt(), args[1].toInt(), args[2].toInt(), args[3].toInt());
                poolColor->fn_8004EC0C((GXColor *)&color, 0, args[4].toFloat());
            }
            break;
        case 0xAC:
            if (pool != NULL) {
                pool->_34c0.fn_8004ECD8();
            }
            break;
        case 0xCE: {
            u32 fsysId = args[0].toInt();
            u32 fileId = args[1].toInt();
            if (args[2]._0 == 0x21) {
                Unk80036F88 *model = args[2]._4.asModel;
                vec.set(0.f, 0.f, 0.f);
                if (model != NULL) {
                    GSnull *node = fn_8003DF3C(model, args[3].toInt(), args[4].toInt());
                    if (node != NULL) {
                        vec = node->getTransform()->getTrans();
                    }
                }
                if (field != NULL) {
                    fn_80047474(field, fsysId, fileId, &vec);
                }
            }
            break;
        }
        case 0xD0:
            if (field != NULL) {
                fn_800474F0(field, args[0].toInt() != 0);
            }
            break;
        case 0xAD:
            if (args[0].toInt() & 1) {
                result->setInt(0);
            } else {
                result->setInt(1);
            }
            break;
        case 0xAE: {
            s32 first = args[0].toInt();
            s32 second = args[1].toInt();
            if ((first & 1) && (second & 1)) {
                result->setInt(3);
            } else if (!(first & 1) && !(second & 1)) {
                result->setInt(2);
            } else if (!(first & 1)) {
                result->setInt(first);
            } else {
                result->setInt(second);
            }
            break;
        }
        case 0xB1: {
            s32 first = args[0].toInt();
            s32 second = args[1].toInt();
            if ((first & 1) && (second & 1)) {
                result->setInt(1);
            } else if (!(first & 1) && !(second & 1)) {
                result->setInt(0);
            } else if (!(first & 1)) {
                result->setInt(second);
            } else {
                result->setInt(first);
            }
            break;
        }
        case 0xAF:
            if (args[1].toInt() == 1) {
                result->setFloat(args[0].toFloat());
            } else {
                result->setFloat(-args[0].toFloat());
            }
            break;
        case 0xB7:
            if (args[1].toInt() & 1) {
                result->setFloat(-args[0].toFloat());
            } else {
                result->setFloat(args[0].toFloat());
            }
            break;
        case 0xB0: {
            s32 id = args[0].toInt();
            result->setInt(0);
            for (s32 i = 0; i < 2; i++) {
                if (id == i * 0x80) {
                    result->setInt(i * 0x80 + 2);
                    break;
                }
                if (id == i * 0x80 + 1) {
                    result->setInt(i * 0x80 + 3);
                    break;
                }
                if (id == i * 0x80 + 2) {
                    result->setInt(i * 0x80);
                    break;
                }
                if (id == i * 0x80 + 3) {
                    result->setInt(i * 0x80 + 1);
                    break;
                }
            }
            break;
        }
        case 0xCF: {
            s32 place;
            if (fn_80035E68(battle) == 3) {
                place = args[0].toInt() + 0x80;
            } else {
                place = args[0].toInt() % 2 + 0x80;
            }
            if (field != NULL) {
                result->_2 = 0;
                result->_4.asModel = fn_80045B00(field, place, 0);
                if (result->_4.asModel != NULL) {
                    result->_0 = 0x21;
                } else {
                    result->_0 = 1;
                }
            }
            break;
        }
        case 0xC3:
        case 0xC6: {
            result->setInt(-1);
            s32 member = args[0].toInt();
            if (member >= 0 && member <= 3) {
                s32 row;
                if (command == 0xC3) {
                    row = fn_80036554(battle, member, 0x12, 0);
                } else {
                    row = fn_80036554(battle, member, 0x12, 1);
                }
                if (row == 0) {
                    row = 4;
                }
                if (row <= 0x10) {
                    switch (args[1].toInt()) {
                        case 0: result->setInt(lbl_8063CE34._50.fn_80396D00(row)); break;
                        case 1: result->setInt(lbl_8063CE34._50.fn_80396D34(row)); break;
                        case 2: result->setInt(lbl_8063CE34._50.fn_80396D68(row)); break;
                        case 3: result->setInt(lbl_8063CE34._50.fn_80396D9C(row)); break;
                        case 4: result->setInt(lbl_8063CE34._50.fn_80396DD0(row)); break;
                        case 5: result->setInt(lbl_8063CE34._50.fn_80396E04(row)); break;
                        case 6: result->setInt(lbl_8063CE34._50.fn_80396E38(row)); break;
                        case 7: result->setInt(lbl_8063CE34._50.fn_80396E6C(row)); break;
                    }
                }
            }
            break;
        }
        case 0xC7: {
            result->setInt(-1);
            s32 place = args[0].toInt() | 0x80;
            if (place >= 0x80 && place <= 0x83) {
                Unk80036F88 *model = fn_80045B00(field, place, 0);
                if (model != NULL) {
                    bool isEven = !(place & 1);
                    u32 kind = model->get520();
                    s32 row = model->getTrainer();
                    switch (args[1].toInt()) {
                        case 0:
                            if (isEven) {
                                result->setInt(lbl_8063CE34._54.fn_8039710C(row));
                            } else {
                                result->setInt(lbl_8063CE34._54.fn_80397140(row));
                            }
                            break;
                        case 1:
                            if (kind != 0) {
                                result->setInt(lbl_8063CE34._54.fn_80397174(row));
                            } else {
                                result->setInt(lbl_8063CE34._54.fn_803971A8(row));
                            }
                            break;
                        case 2: result->setInt(lbl_8063CE34._54.fn_803971DC(row)); break;
                        case 3: result->setInt(lbl_8063CE34._54.fn_80397210(row)); break;
                        case 4: result->setInt(lbl_8063CE34._54.fn_80397244(row)); break;
                        case 5: result->setInt(lbl_8063CE34._54.fn_80397278(row)); break;
                        case 6: result->setFloat(lbl_8063CE34._54.fn_803972AC(row)); break;
                        case 7: result->setFloat(lbl_8063CE34._54.fn_803972E0(row)); break;
                        case 8: result->setInt(lbl_8063CE34._54.fn_80397314(row)); break;
                    }
                }
            }
            break;
        }
        case 0xD1:
            if (field != NULL) {
                fn_80047504(field);
            }
            break;
        case 0xD2:
            result->setInt(-1);
            if (field != NULL) {
                s32 value = fn_800475DC(field, args[0].toInt());
                if (value > 0) {
                    result->setInt(value);
                }
            }
            break;
        case 0xD5: {
            s32 slot = args[2].toInt();
            if (slot <= 1 && field != NULL && fn_800475DC(field, 2) != 0) {
                s32 members[2];
                members[0] = args[0].toInt();
                members[1] = args[1].toInt();
                s32 *member = members;
                u32 effect = 0;
                for (s32 i = 0; i < 2; i++, member++) {
                    if (*member >= 0) {
                        u32 types[2];
                        types[0] = (u16)fn_8003611C(battle, *member, 6);
                        types[1] = (u16)fn_8003611C(battle, *member, 7);
                        if (types[0] == 0 && types[1] != 0) {
                            types[0] = types[1];
                            types[1] = 0;
                        }
                        if (types[slot] == 1) {
                            effect = 1;
                        } else if (types[slot] == 3 && effect == 0) {
                            effect = 3;
                        }
                    }
                }
                if (effect == 1) {
                    fn_8000B170(0x250, 0, 1.f);
                } else if (effect == 3) {
                    fn_8000B170(0x252, 0, 1.f);
                }
            }
            break;
        }
        case 0xB8: {
            const f32 scales[] = {0.5f, 0.75f, 1.f, 1.33f, 1.5f, 3.25f};
            s32 sizeClass = args[0].toInt();
            if (sizeClass < 1 || sizeClass > 6) {
                sizeClass = 3;
            }
            sizeClass--;
            result->setFloat(scales[sizeClass]);
            break;
        }
        case 0xB6: {
            GSvec offset;
            GSquat rotation;
            setEuler(rotation, -(DEG_TO_RAD * args[2].toFloat()), DEG_TO_RAD * args[1].toFloat(), 0.f);
            offset.set(0.f, 0.f, args[3].toFloat());
            GSvec *position = toVec(&args[0]);
            vec = *position + rotate(rotation, offset);
            setResult(vec);
            break;
        }
        case 0xB3:
            if (scripts != NULL) {
                result->setInt(fn_800252EC(scripts,
                                           0,
                                           "fightcommon",
                                           args[0].toInt(),
                                           args[1].toInt(),
                                           args[2].toInt(),
                                           args[3].toInt()));
            }
            break;
        case 0xB4: {
            GSscript::Tiga *script = fn_800250E8(scripts, 0);
            if (script != NULL) {
                result->setInt(script->fn_8022A900(args[1].toInt()));
            } else {
                result->setInt(0);
            }
            break;
        }
        case 0xB5: fn_8002569C(this); break;
        case 0xB9: {
            u32 fsysId = args[0].toInt();
            u32 fileId = args[1].toInt();
            GSfsys::requestLoadFsysEntry(fsysId, fileId);
            break;
        }
        case 0xBA: {
            u32 fsysId = args[0].toInt();
            u32 fileId = args[1].toInt();
            if (GScache::getCachedFile(fsysId, fileId) != NULL && GSfsys::getFsysLoadStatus(fsysId) == 0) {
                return 1;
            }
            return 2;
        }
        case 0xBB: {
            u32 fsysId = args[0].toInt();
            u32 fileId = args[1].toInt();
            GScache::freeFileCacheEntry(fsysId, fileId);
            break;
        }
        case 0xBC: {
            u32 fsysId = args[0].toInt();
            u32 fileId = args[1].toInt();
            GScache::getCachedFile(fsysId, fileId);
            if (GScache::getCachedFile(fsysId, fileId) != NULL) {
                result->setInt(1);
            } else {
                result->setInt(0);
            }
            break;
        }
        case 0xBF: {
            Unk8063EAB8 *places = fn_80045590();
            Unk80025478 request;
            request._0 = REQUEST_FILL_PLACE;
            request._4.asInt = args[0].toInt();
            request._8 = args[1].toInt();
            request._C[0] = args[2].toInt();
            request._C[1] = args[3].toInt();
            lbl_8063E9C0->push(request);
            fn_80045864(places, args[0].toInt(), 1);
            break;
        }
        case 0xC2: {
            Unk8063EAB8 *places = fn_80045590();
            Unk80025478 request;
            request._0 = REQUEST_CLEAR_PLACE;
            request._4.asInt = args[0].toInt();
            request._8 = args[1].toInt();
            lbl_8063E9C0->push(request);
            fn_80045864(places, args[0].toInt(), 1);
            break;
        }
        case 0xC0: {
            Unk8063EAB8 *places = fn_80045590();
            result->setInt(fn_80045838(places, args[0].toInt()));
            break;
        }
        case 0xBD: {
            Unk8063EAB8 *places = fn_80045590();
            Unk80025478 request;
            request._0 = REQUEST_FILL_SPECIES_PLACE;
            request._4.asInt = args[0].toInt();
            request._8 = args[1].toInt();
            request._C[0] = args[2].toInt();
            request._C[1] = args[3].toInt();
            request._C[2] = args[4].toInt();
            request._C[3] = args[5].toInt();
            lbl_8063E9C0->push(request);
            fn_800459C8(places, args[0].toInt(), 1);
            break;
        }
        case 0xC1: {
            Unk8063EAB8 *places = fn_80045590();
            Unk80025478 request;
            request._0 = REQUEST_FILL_SPECIES_PLACE;
            request._4.asInt = args[0].toInt();
            request._8 = args[1].toInt();
            request._C[0] = 0;
            request._C[1] = args[2].toInt();
            request._C[2] = 0;
            request._C[3] = args[3].toInt();
            lbl_8063E9C0->push(request);
            fn_800459C8(places, args[0].toInt(), 1);
            break;
        }
        case 0xBE: {
            Unk8063EAB8 *places = fn_80045590();
            result->setInt(fn_8004595C(places, args[0].toInt()));
            break;
        }
        case 0xC4: fn_80045CFC(fn_80045590(), 1); break;
        case 0xC5: result->setInt(lbl_8063F170); break;
        case 0xCD: result->setInt(0); break;
        case 0xD3: {
            Unk8063EAB8 *places = fn_80045590();
            if (places != NULL) {
                fn_80047758(places);
            }
            break;
        }
        case 0xD4: {
            result->setInt(1);
            Unk8063EAB8 *places = fn_80045590();
            if (places != NULL) {
                result->setInt(places->_124);
            }
            break;
        }
        case 0xD7: {
            result->setInt(1);
            Unk8063EA80 *object = fn_8003E15C();
            if (object != NULL) {
                result->setInt(fn_8003E610(object, args[0].toInt()));
            }
            break;
        }
        case 0xD8:
            result->setInt(0);
            if (GSrender::sInstance->get_7a()) {
                result->setInt(1);
            }
            break;
        case 0xD9: {
            Unk8063EAB8 *places = fn_80045590();
            if (places != NULL) {
                fn_80046C8C(places, args[0].toInt());
            }
            break;
        }
        case 0x83: fn_80162940(args[0].toInt(), args[1].toInt(), 1); break;
        case 0x85: result->setInt(fn_80162A90(args[0].toInt())); break;
    }
    return 1;
}

// TODO Name; gives the value of a variable that the engine defines: an object without data, or an array of the script.
s32 AppScript::fn_80229EA4(Unk8022DD34 *result, s32 id) {
    switch (id) {
        case 0x84:
            result->_0 = 0x10;
            result->_4.asInt = 0;
            break;
        case 0x85:
            result->_0 = 0x22;
            result->_4.asInt = 0;
            break;
        case 0x86:
            result->_0 = 0x29;
            result->_4.asInt = 0;
            break;
        case 0x87:
            result->_0 = 0x2B;
            result->_4.asInt = 0;
            break;
        case 0x89:
            result->_0 = 0x11;
            result->_4.asInt = 0;
            break;
    }
    if (id >= 0x200 && id <= 0x2FF) {
        s32 index = id - 0x200;
        if (index >= 0 && index < _96C) {
            result->setArray(_970[index]);
        } else {
            result->setInt(0);
        }
        return 0;
    }
    return 0;
}

// TODO Name
s32 AppScript::fn_80229EAC() {
    return 0;
}

// TODO Name; writes format to buffer, with args for its conversions; a size of 0 stands for 0x100
BOOL fn_80027B4C(AppScript *script, char *buffer, u32 size, const char *format, Unk8022DD34 *args) {
    const char *source = format;
    if (size == 0) {
        size = 0x100;
    }
    char *end = buffer + size - 1;
    while (*source != '\0' && buffer < end) {
        char character = *source++;
        if (character == '\\') {
            if (*source != '\0') {
                source++;
            }
        } else if (character == '%') {
            bool usesArgument = true;
            s32 length = 0;
            switch (*source++) {
                case '%':
                    *buffer++ = '%';
                    usesArgument = false;
                    break;
                case 'd': length = sprintf(buffer, "%d", args->toInt()); break;
                case 'x': length = sprintf(buffer, "%08x", args->toInt()); break;
                case 'f': length = sprintf(buffer, "%.3f", args->toFloat()); break;
                case 's': length = sprintf(buffer, "%s", toString(args, script->_958)); break;
                case 'c': length = sprintf(buffer, "%c", (char)args->toInt()); break;
                case 'v':
                    if (args->_0 == 4) {
                        GSvec *vec = toVec(args);
                        length = sprintf(buffer, "x:%f y:%f z:%f", vec->x, vec->y, vec->z);
                    }
                    break;
                case 'o':
                    switch (args->_0) {
                        case 0x21: length = sprintf(buffer, "%s", args->_4.asModel->_D94); break;
                        default:   length = sprintf(buffer, "(type%d)", args->_0); break;
                    }
                    break;
                case '\0': break;
                default:   return FALSE;
            }
            if (usesArgument) {
                buffer += length;
                args++;
            }
        } else {
            *buffer++ = character;
        }
    }
    *buffer = '\0';
    return TRUE;
}

// TODO Name; whether the thread fn_80027ED4 has a request
BOOL fn_80027ECC() {
    return lbl_8063E9BF;
}

// Loads the file if the cache does not have it, and waits for it.
static inline void loadFile(u32 fsysId, u32 fileId) {
    if (GScache::getCachedFile(fsysId, fileId) == NULL) {
        GSfsys::loadFsysEntry(fsysId, fileId);
        while (GScache::getCachedFile(fsysId, fileId) == NULL) {
            GSthreadManager::sInstance->sleepCurrentThread();
        }
    }
}

// TODO Name; the thread that loads what the scripts ask for with the requests of lbl_8063E9C0.
// Does not match yet: registers of the inlined pop.
void *fn_80027ED4(void *arg0) {
    OSInitFastCast();
    while (true) {
        Unk80025478 request;
        if (!lbl_8063E9C0->pop(&request)) {
            lbl_8063E9BF = false;
            GSthreadManager::sInstance->sleepCurrentThread();
            continue;
        }
        lbl_8063E9BF = true;
        switch (request._0) {
            case REQUEST_TRAINER_MODEL: {
                Unk80036F88 *model = request._4.asModel;
                if (model != NULL) {
                    fn_8003D0C0(model, request._8, request._C[0] != 0, -1, NULL);
                }
                break;
            }
            case REQUEST_SPECIES_MODEL: {
                Unk8063EA80 *object = fn_8003E15C();
                fn_80045590();
                u32 species;
                Unk80036F88 *model = request._4.asModel;
                if (model != NULL) {
                    species = request._8;
                    u32 fsysId = fn_8003E698(object, species, 0, 0xFF);
                    u32 fileId = fn_8003E6E0(object, species, 0, 0, 0);
                    loadFile(fsysId, fileId);
                    fn_80037924(model, fsysId, fileId);
                    model->setSpecies(species, request._C[0] != 0, request._C[1], request._C[2], request._C[3]);
                }
                break;
            }
            case REQUEST_FILE_MODEL: {
                fn_8003E15C();
                fn_80045590();
                Unk80036F88 *model = request._4.asModel;
                if (model != NULL) {
                    u32 fsysId = request._8;
                    u32 fileId = request._C[0];
                    loadFile(fsysId, fileId);
                    fn_80037924(model, fsysId, fileId);
                    GScache::incrementRefCount(fsysId, fileId);
                    model->set50C(0);
                    GSthreadManager::sInstance->sleepCurrentThread();
                }
                break;
            }
            case REQUEST_FILL_PLACE: {
                Unk8063EAB8 *field = fn_80045590();
                fn_8004577C(field, request._4.asInt, request._8, request._C[0] != 0, 0, NULL);
                GSthreadManager::sInstance->sleepCurrentThread();
                fn_80045CFC(field, 1);
                break;
            }
            case REQUEST_CLEAR_PLACE:
                fn_80045814(fn_80045590(), request._4.asInt, request._8 != 0);
                GSthreadManager::sInstance->sleepCurrentThread();
                break;
            case REQUEST_FILL_SPECIES_PLACE:
                fn_80045890(fn_80045590(),
                            request._4.asInt,
                            request._8,
                            request._C[0] != 0,
                            request._C[1],
                            request._C[2],
                            request._C[3]);
                GSthreadManager::sInstance->sleepCurrentThread();
                break;
            case REQUEST_PARTICLE: {
                Unk8063EAF0 *pool = fn_8004D80C();
                u32 fsysId = request._8;
                u32 fileId = request._C[0];
                Unk8004DF4C *entry = fn_8004DE28(pool, request._4.asInt);
                if (entry != NULL) {
                    loadFile(fsysId, fileId);
                    fn_8004E234(entry, fsysId, fileId, TRUE);
                    GScache::incrementRefCount(fsysId, fileId);
                    entry->_34 &= ~0x20;
                }
                break;
            }
        }
        GSthreadManager::sInstance->sleepCurrentThread();
    }
}

// TODO Name; the vector of the value, the position of a model, or a number in x and y of a static vector
GSvec *fn_800282E0(Unk8022DD34 *value) {
    static GSvec vec;
    if (value->_0 == 0x21) {
        vec = fn_800387E0(value->_4.asModel);
        return &vec;
    }
    if (value->_0 == 4) {
        return value->_4.asVec;
    }
    f32 number = value->toFloat();
    vec.x = number;
    vec.y = number;
    // TODO Probably meant for z
    vec.x = number;
    return &vec;
}

// TODO Name; writes the value to buffer and returns it
char *fn_800283B0(Unk8022DD34 *value, char *buffer) {
    if (value->_0 == 1) {
        sprintf(buffer, "%d", value->_4.asInt);
        return buffer;
    }
    if (value->_0 == 2) {
        sprintf(buffer, "%.3f", value->_4.asFloat);
        return buffer;
    }
    if (value->_0 == 4) {
        GSvec *vec = value->_4.asVec;
        sprintf(buffer, "<%.3f,%.3f,%.3f>", vec->x, vec->y, vec->z);
        return buffer;
    }
    if (value->_0 == 0x21) {
        strcpy(buffer, value->_4.asModel->_D94);
        return buffer;
    }
    fn_8022910C("string convert error");
    buffer[0] = '\0';
    return buffer;
}
