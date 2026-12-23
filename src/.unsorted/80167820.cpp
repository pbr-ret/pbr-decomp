#include ".unsorted/80167820.hpp"

#include ".unsorted/80163674.hpp"
#include ".unsorted/80165534.hpp"

#include "common.hpp"

// The value comes from a DS, which is little-endian.
static inline u32 swapBytes(u32 value) {
    return ((value & 0xFF) << 24) | ((value & 0xFF00) << 8) | ((value & 0xFF0000) >> 8) | ((value >> 24) & 0xFF);
}

// TODO Name: called through lbl_8041F444 with the data of "pseudo:fight/result", a little-endian number
s32 fn_80167820(u16 idx, const char *name, void *data, s32 size) {
    u32 result = swapBytes(*(u32 *)data);
    Unk80165894 *obj = fn_80164C2C(idx);
    if (obj != NULL) {
        fn_80166C14(obj, result);
    }
    return 0;
}

// TODO Name: called through lbl_8041F444 with the data of "pseudo:fight/battleselect"
s32 fn_80167874(u16 idx, const char *name, void *data, s32 size) {
    Unk80165894 *obj = fn_80164C2C(idx);
    if (obj != NULL) {
        fn_80166C3C(obj, data);
    }
    return 0;
}

// TODO Name: called through lbl_8041F444 with the data of "pseudo:fight/usermsg"
s32 fn_801678B4(u16 idx, const char *name, void *data, s32 size) {
    Unk80165894 *obj = fn_80164C2C(idx);
    if (obj != NULL) {
        fn_80166CAC(obj, data);
    }
    return 0;
}

// TODO Name: called through lbl_8041F444 with the data of "pseudo:fight/userstat"
s32 fn_801678F4(u16 idx, const char *name, void *data, s32 size) {
    Unk80165894 *obj = fn_80164C2C(idx);
    if (obj != NULL) {
        fn_80166D14(obj, data);
    }
    return 0;
}

// TODO Name: called through lbl_8041F444 with the data of "pseudo:battle/pbrcheck_result", which fn_80163DC4 sends
s32 fn_80167934(u16 idx, const char *name, void *data, s32 size) {
    s32 *result = (s32 *)data;
    Unk80165894 *obj = fn_80164C2C(idx);
    if (obj != NULL) {
        fn_80166D3C(obj, *result);
    }
    return 0;
}
