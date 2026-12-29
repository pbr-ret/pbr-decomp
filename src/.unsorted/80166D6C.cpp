#include ".unsorted/80166D6C.hpp"

#include ".unsorted/8025DF80.hpp"

#include "common.hpp"

// TODO Name: only called by 8013F044; sets the status that the friends of the WiFiNetwork object read with fn_801670E4
// and fn_8016722C
s32 fn_80166D6C(const u16 *name, s32 arg1, s32 arg2, s32 arg3, const void *data, u32 size) {
    return Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_80267CE8(name, arg1, arg2, arg3, data, size);
}

// TODO Name: only called by fn_800B991C, with the number that the digits of a text give; adds a friend and returns its
// index, or the negative result of fn_80267A4C
s32 fn_80166DD4(u64 arg0, const wchar_t *name) {
    s32 idx = Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_80267A4C(arg0);
    if (idx < 0) {
        return idx;
    }
    Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_802680F4(idx, name);
    return idx;
}

// TODO Name: only called by fn_80140068; removes a friend
s32 fn_80166E50(s32 idx) {
    return Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_80267BDC(idx);
}

// TODO Name: only called by fn_800753F8, with the time in seconds
s32 fn_80166E88(s32 idx, s32 arg1) {
    return Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_80268158(idx, arg1);
}

// TODO Name: the value set with fn_80166E88
s32 fn_80166ED0(s32 idx) {
    gsapi::Unk80267F6C *record = Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_80267F6C(idx);
    return record != NULL ? record->_38 : 0;
}

// TODO Name: only called by fn_800753F8, which adds 1 to the value of fn_80166F64
s32 fn_80166F1C(s32 idx, s32 arg1) {
    return Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_802681B0(idx, arg1);
}

// TODO Name: the value set with fn_80166F1C
s32 fn_80166F64(s32 idx) {
    gsapi::Unk80267F6C *record = Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_80267F6C(idx);
    return record != NULL ? record->_3C : 0;
}

// TODO Name: whether a friend has a record
BOOL fn_80166FB0(s32 idx) {
    return Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_80267F6C(idx) != NULL;
}

// TODO Name: the number a friend was added with
u64 fn_80166FF4(s32 idx) {
    gsapi::Unk80267F6C *record = Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_80267F6C(idx);
    return record != NULL ? record->_08 : 0;
}

// TODO Name: the name of a friend
const wchar_t *fn_8016704C(s32 idx) {
    gsapi::Unk80267F6C *record = Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_80267F6C(idx);
    if (record != NULL) {
        return record->_10;
    }
    return L"";
}

// TODO Name: the number the friend gave to fn_80166D6C as arg2
s32 fn_80167098(s32 idx) {
    gsapi::Unk80267F6C *record = Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_80267F6C(idx);
    return record != NULL ? record->_30 : 0;
}

// TODO Name: state of a friend, from what fn_8031F198 gives for the friend and the number the friend gave to
// fn_80166D6C as arg1; 0 or 1 when the friend is not in a match, 4 when fn_80140068 can join the match of the friend
s32 fn_801670E4(s32 idx) {
    gsapi::Unk80264F20 *status = Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_80267514(idx);
    if (status == NULL) {
        return 0;
    }
    gsapi::Unk80265074 *state = Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_80267524(idx);
    if (state == NULL) {
        return 0;
    }

    u32 now = Unk8025DF80::fn_8025DFD0()->fn_8025E324();
    switch (state->_0) {
        case 0:
        default:
            if (state->_4 == 0 || now - state->_4 >= 200) {
                return 0;
            }
        case 1: return 1;
        case 3:
        case 4: return 2;
        case 2:
            switch (status->_08) {
                case 4:
                case 5:  return 5;
                default: return 3;
            }
        case 5: return 5;
        case 6:
            if (state->_2 <= 1) {
                s32 result = 4;
                if (now - state->_4 < 10) {
                    result = 1;
                }
                return result;
            }
            return 5;
    }
}

// TODO Name: the data a friend gave to fn_80166D6C
void *fn_8016722C(s32 idx) {
    gsapi::Unk80264F20 *status = Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_80267514(idx);
    return status != NULL ? status->_38 : NULL;
}
