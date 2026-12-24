#include ".unsorted/8011B19C.hpp"

#include ".unsorted/800559D4.hpp"
#include ".unsorted/800598F8.hpp"
#include ".unsorted/80250F18.hpp"
#include ".unsorted/80253FEC.hpp"

#include "common.hpp"

// TODO fn_8011B19C is not here yet: it needs an accessor for GSvideo::_a0, and GSvideo::_unkCondition1 const. It runs
// the states 0x5F to 0x82 of the main menu, for fn_80106128.

// TODO Name: gives the texts of the layout 30 of the main menu, and removes the texture of its element 4;
// fn_801043E0 registers it.
void fn_8011C788(s16 handle, Unk8025402C *element) {
    int id;
    fn_80253E8C(handle, element, 3, &id);
    switch (id) {
        case 4: fn_80253EB4(handle, element, 1, 0); break;
        case 9:
            if (fn_80058BA4() == 0) {
                element->_24[1] = -1.0f;
            }
            fn_80253EB4(handle, element, 2, 0x515E);
            break;
        case 12:
            if (fn_80058BA4() == 0) {
                element->_24[1] = -1.0f;
            }
            fn_80253EB4(handle, element, 2, 0x515F);
            break;
        case 6: fn_80253EB4(handle, element, 2, 0x5163); break;
    }
}

// TODO Name: gives the corners of the two buttons of the layout 30 of the main menu; fn_801043E0 registers it.
void fn_8011C87C(s16 handle, Unk802540F8 *element) {
    int id;
    Unk80058FD4 quad;
    fn_80253EDC(handle, element, 3, &id);
    switch (id) {
        case 1:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(10, &quad);
            break;
        case 2:
            fn_80253EDC(handle, element, 6, &quad);
            fn_80059A3C(11, &quad);
            break;
        case 8:
        case 11: break;
    }
}
