#include ".unsorted/80253FEC.hpp"

#include ".unsorted/80250F18.hpp"

#include "common.hpp"

Unk80250F18::~Unk80250F18() {}

// TODO Name: called by fn_80253E8C, the getter of the second layout callback; arg2 is the id of the value
void Unk80250F18::fn_8025402C(s32 handle, const Unk8025402C *element, s32 arg2, void *value) {
    switch (arg2) {
        case 3: *(u32 *)value = element->_0; break;
        case 4: *(s32 *)value = element->_8; break;
        case 5: *(Unk80250F18_88 **)value = &_08[handle]._88; break;
    }
}

// TODO Name: called by fn_80253EB4; gives the element a texture (arg2 1) or a text id (arg2 2)
void Unk80250F18::fn_80254080(s32 handle, Unk8025402C *element, s32 arg2, u32 value) {
    switch (arg2) {
        case 1:
            _08[handle]._94 = (GStexture *)value;
            element->_8 = -1;
            _08[handle]._98 = -1;
            element->_2 = element->_3 = element->_4 = 0xFF;
            break;
        case 2:
            _08[handle]._98 = value;
            _08[handle]._94 = NULL;
            element->_8 = -1;
            break;
    }
}

// TODO Name: called by fn_80253EDC, the getter of the third layout callback; arg2 is the id of the value
void Unk80250F18::fn_802540F8(s32 handle, Unk802540F8 *element, s32 arg2, void *value) {
    switch (arg2) {
        case 3: fn_8025402C(handle, &element->_0c, 3, value); break;
        case 4: fn_8025402C(handle, &element->_0c, 4, value); break;
        case 5: *(s32 *)value = element->_08; break;
        case 6:
            for (s32 i = 0; i < 8; i++) {
                ((f32 *)value)[i] = element->_38[i];
            }
            break;
    }
}

// TODO Name: called by fn_80253F04 and fn_80253F2C; sets the texture coordinates (arg2 1) or the texture (arg2 2)
void Unk80250F18::fn_80254188(s32 handle, Unk802540F8 *element, s32 arg2, void *value) {
    switch (arg2) {
        case 1:
            for (s32 i = 0; i < 8; i++) {
                element->_58[i] = ((f32 *)value)[i];
            }
            break;
        case 2:
            fn_80254080(handle, &element->_0c, 1, (u32)value);
            element->_84 = (GStexture *)value;
            element->_08 = -1;
            element->_0c._2 = element->_0c._3 = element->_0c._4 = 0xFF;
            break;
    }
}
