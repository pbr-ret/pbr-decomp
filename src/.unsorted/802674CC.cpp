#include ".unsorted/802674CC.hpp"

#include ".unsorted/8025E348.hpp"
#include "decomp.h"

#include <cstring>

#include "common.hpp"

using namespace gsapi;

const s32 FRIEND_COUNT = 30;       // length of the friend list given to the DWC library
const s32 FRIEND_ENTRY_COUNT = 46; // length of _1A8

// TODO fn_80164E3C and fn_80164EA8 copy this buffer from and to the one of fn_8015F704.
Unk802674CC *WiFiNetwork::fn_802674CC() {
    return &_0F00;
}

// TODO Size of the buffer of fn_802674CC.
s32 WiFiNetwork::fn_802674D4() {
    return sizeof(_0F00);
}

// TODO User data given to the DWC library, at the start of the buffer of fn_802674CC.
Unk80333578 *WiFiNetwork::fn_802674DC() {
    return &_0F00._000;
}

// TODO Friend idx of the friend list given to the DWC library.
Unk803331D0 *WiFiNetwork::fn_802674E4(s32 idx) {
    if (idx > FRIEND_COUNT) {
        return NULL;
    }
    return &_0F00._040[idx];
}

// TODO Length of the friend list given to the DWC library.
s32 WiFiNetwork::fn_80267504() {
    return ARRAY_LENGTH(_0F00._040);
}

// TODO Size of the friend list given to the DWC library.
s32 WiFiNetwork::fn_8026750C() {
    return sizeof(_0F00._040);
}

// TODO Status record received from friend idx.
Unk80264F20 *WiFiNetwork::fn_80267514(s32 idx) {
    return &_1D08[idx];
}

// TODO Name
Unk80265074 *WiFiNetwork::fn_80267524(s32 idx) {
    return &_3298[idx];
}

// TODO Makes sure that every friend has an entry in _1A8.
void WiFiNetwork::fn_80267534() {
    for (s32 i = 0; i < FRIEND_COUNT; i++) {
        if (fn_803331D0(fn_802674E4(i))) {
            u8 maxEntry;
            u8 numEntry;
            fn_8031F198(fn_802674E4(i), &maxEntry, &numEntry, NULL);
            fn_803336FC(fn_802674DC(), fn_802674E4(i));
            fn_80267F6C(i);
        }
    }
}

// TODO Calls fn_80333F58, which reports the user data.
void WiFiNetwork::fn_802675DC() {
    fn_80333F58(fn_802674DC());
}

// TODO Tells whether the user data is valid and belongs to this game.
BOOL WiFiNetwork::fn_80267600() {
    if (fn_80333238(fn_802674DC()) && fn_802674DC()->_24 == 'RPBJ') {
        return TRUE;
    }
    return FALSE;
}

// TODO Tells whether the user data has no ID yet.
BOOL WiFiNetwork::fn_8026765C() {
    return !fn_803333B4(fn_802674DC());
}

// TODO fn_80164EA8 copies the buffer of fn_802674CC out when this is set.
s32 WiFiNetwork::fn_80267688() {
    return _1C2C;
}

// TODO Called when the buffer of fn_802674CC changes.
void WiFiNetwork::fn_80267690() {
    _1C2C = 1;
    _3388++;
}

// TODO Called by fn_80164E3C and fn_80164EA8 once the buffer of fn_802674CC is copied.
void WiFiNetwork::fn_802676A8() {
    _1C2C = 0;
}

// TODO Creates new user data when the current one cannot be used.
void WiFiNetwork::fn_802676B4(s32 arg0) {
    if (!fn_80267600() || fn_8026765C()) {
        fn_80267710(arg0);
    }
}

// TODO Creates new user data. The friend list is emptied, or converted by fn_80332BB4 when arg0 is set.
void WiFiNetwork::fn_80267710(s32 arg0) {
    fn_80333200(fn_802674DC());
    fn_80333F58(fn_802674DC());
    fn_80333584(fn_802674DC());
    fn_80267690();
    fn_802675DC();
    if (arg0 != 0) {
        for (s32 i = 0; i < FRIEND_COUNT; i++) {
            if (fn_803331D0(fn_802674E4(i))) {
                fn_80332BB4(fn_802674E4(i));
            } else {
                memset(fn_802674E4(i), 0, sizeof(Unk803331D0));
            }
        }
    } else {
        memset(fn_802674E4(0), 0, fn_8026750C());
    }
}

// TODO Returns the own friend key.
u64 WiFiNetwork::fn_802677F8() {
    return fn_803338A4(fn_802674DC());
}

// TODO Returns the own data, as a friend would keep it.
Unk803331D0 *WiFiNetwork::fn_8026781C() {
    fn_803339C0(fn_802674DC(), &_1C40);
    return &_1C40;
}

// TODO Name: the friend list cannot be changed when it returns TRUE
BOOL WiFiNetwork::fn_80267854() {
    return !fn_8031F37C();
}

// TODO Adds a friend to the list. Returns its index, or a negative number for an error.
s32 WiFiNetwork::fn_8026787C(Unk803331D0 *friendData) {
    if (!fn_803331D0(friendData)) {
        return -3;
    }
    if (memcmp(fn_8026781C(), friendData, sizeof(Unk803331D0)) == 0) {
        return -3;
    }
    for (s32 i = 0; i < FRIEND_COUNT; i++) {
        if (fn_80333C4C(fn_802674E4(i), friendData)) {
            return -2;
        }
    }
    s32 id = fn_803336FC(fn_802674DC(), friendData);
    for (s32 i = 0; i < FRIEND_COUNT; i++) {
        s32 otherId = fn_803336FC(fn_802674DC(), fn_802674E4(i));
        if (otherId > 0 && otherId == id) {
            return -2;
        }
    }
    if (fn_80267854()) {
        return -4;
    }
    s32 idx;
    for (idx = 0; idx < FRIEND_COUNT; idx++) {
        if (!fn_803331D0(fn_802674E4(idx))) {
            *fn_802674E4(idx) = *friendData;
            fn_80267690();
            _3398 = 1;
            break;
        }
        if (idx == FRIEND_COUNT - 1) {
            return -1;
        }
    }
    return idx;
}

// TODO Tells whether a friend key is valid.
BOOL WiFiNetwork::fn_80267A08(u64 friendKey) {
    return fn_80332BE8(fn_802674DC(), friendKey);
}

// TODO Adds a friend by friend key. Returns its index, or a negative number for an error.
s32 WiFiNetwork::fn_80267A4C(u64 friendKey) {
    if (!fn_80267A08(friendKey)) {
        return -3;
    }
    if (fn_803338A4(fn_802674DC()) == friendKey) {
        return -3;
    }
    if (fn_80267854()) {
        return -4;
    }
    Unk803331D0 friendData;
    fn_80333948(&friendData, friendKey);
    s32 idx = fn_8026787C(&friendData);
    if (idx >= 0) {
        fn_80268004(idx, friendKey);
    }
    return idx;
}

// TODO Tells whether the friend list has a friend with this ID.
s32 WiFiNetwork::fn_80267B24(s32 id) {
    if (id <= 0) {
        return -3;
    }
    for (s32 i = 0; i < FRIEND_COUNT; i++) {
        if (fn_803331D0(fn_802674E4(i))) {
            s32 otherId = fn_803336FC(fn_802674DC(), fn_802674E4(i));
            if (otherId > 0 && otherId == id) {
                return 1;
            }
        }
    }
    return 0;
}

// TODO Removes friend idx from the list, and moves the next ones down.
s32 WiFiNetwork::fn_80267BDC(s32 idx) {
    if (idx >= FRIEND_COUNT) {
        return -1;
    }
    if (!fn_803331D0(fn_802674E4(idx))) {
        return -1;
    }
    if (fn_80267854()) {
        return -1;
    }
    Unk80267F6C *entry = fn_80267F6C(idx);
    if (entry != NULL) {
        memset(entry, 0, sizeof(*entry));
    }
    fn_8031F3AC(fn_802674E4(idx));
    if (idx < FRIEND_COUNT - 1) {
        memmove(fn_802674E4(idx), fn_802674E4(idx + 1), (FRIEND_COUNT - 1 - idx) * sizeof(Unk803331D0));
        memset(fn_802674E4(FRIEND_COUNT - 1), 0, sizeof(Unk803331D0));
    }
    fn_80267690();
    _3398 = 1;
    return 0;
}

// TODO Fills the own status record, which fn_80265714 sends.
s32 WiFiNetwork::fn_80267CE8(const u16 *name, s32 arg1, s32 arg2, s32 arg3, const void *data, u32 size) {
    if (name != NULL) {
        memset(_1C50._0C, 0, sizeof(_1C50._0C));
        fn_8025E7D8(_1C50._0C, name, ARRAY_LENGTH(_1C50._0C));
    }
    _1C50._08 = arg1;
    _1C50._2C = arg2;
    _1C50._30 = arg3;
    if (data != NULL) {
        memset(_1C50._38, 0, sizeof(_1C50._38));
        u32 length = sizeof(_1C50._38);
        if (size > sizeof(_1C50._38)) {
            size = sizeof(_1C50._38);
        }
        if (size < length) {
            length = size;
        }
        memcpy(_1C50._38, data, length);
    }
    _3C78 = 5;
    return 0;
}

// TODO Gives a free entry of _1A8 to a friend, or returns NULL.
Unk80267F6C *WiFiNetwork::fn_80267DB0(s32 id) {
    for (s32 i = 0; i < FRIEND_ENTRY_COUNT; i++) {
        if (_0F00._1A8[i]._00 == 0) {
            Unk80267F6C *entry = &_0F00._1A8[i];
            memset(entry, 0, sizeof(*entry));
            entry->_00 = id;
            fn_80267690();
            return entry;
        }
    }
    return NULL;
}

// TODO Finds the entry of a friend in _1A8 and clears its duplicates. Without one, adds it, if needed after the entries
// of former friends are cleared.
Unk80267F6C *WiFiNetwork::fn_80267E48(s32 id) {
    Unk80267F6C *found = NULL;
    for (s32 i = 0; i < FRIEND_ENTRY_COUNT; i++) {
        if (id == _0F00._1A8[i]._00) {
            if (found == NULL) {
                found = &_0F00._1A8[i];
            } else {
                memset(&_0F00._1A8[i], 0, sizeof(_0F00._1A8[i]));
                fn_80267690();
            }
        }
    }
    if (found != NULL) {
        return found;
    }
    Unk80267F6C *entry = fn_80267DB0(id);
    if (entry != NULL) {
        return entry;
    }
    for (s32 i = 0; i < FRIEND_ENTRY_COUNT; i++) {
        if (_0F00._1A8[i]._00 != 0 && fn_80267B24(_0F00._1A8[i]._00) == 0) {
            memset(&_0F00._1A8[i], 0, sizeof(_0F00._1A8[i]));
            fn_80267690();
        }
    }
    entry = fn_80267DB0(id);
    if (entry != NULL) {
        return entry;
    }
    return NULL;
}

// TODO Returns the entry of friend idx in _1A8, or NULL.
Unk80267F6C *WiFiNetwork::fn_80267F6C(s32 idx) {
    if (idx >= FRIEND_COUNT) {
        return NULL;
    }
    if (!fn_803331D0(fn_802674E4(idx))) {
        return NULL;
    }
    s32 id = fn_803336FC(fn_802674DC(), fn_802674E4(idx));
    if (id <= 0) {
        return NULL;
    }
    return fn_80267E48(id);
}

// TODO Sets the friend key of friend idx.
s32 WiFiNetwork::fn_80268004(s32 idx, u64 friendKey) {
    Unk80267F6C *entry = fn_80267F6C(idx);
    if (entry == NULL) {
        return -1;
    }
    entry->_08 = friendKey;
    fn_80267690();
    return 0;
}

// TODO Keeps the values of a status record received from friend idx.
s32 WiFiNetwork::fn_8026806C(s32 idx, u64 friendKey, const void *arg2, s32 arg3, s32 arg4) {
    Unk80267F6C *entry = fn_80267F6C(idx);
    if (entry == NULL) {
        return -1;
    }
    entry->_08 = friendKey;
    memcpy(entry->_10, arg2, sizeof(entry->_10));
    entry->_30 = arg3;
    entry->_34 = arg4;
    fn_80267690();
    return 0;
}

// TODO Name: sets the name of friend idx
s32 WiFiNetwork::fn_802680F4(s32 idx, const wchar_t *name) {
    Unk80267F6C *entry = fn_80267F6C(idx);
    if (entry == NULL) {
        return -1;
    }
    memcpy(entry->_10, name, sizeof(entry->_10));
    fn_80267690();
    return 0;
}

// TODO Name
s32 WiFiNetwork::fn_80268158(s32 idx, s32 arg1) {
    Unk80267F6C *entry = fn_80267F6C(idx);
    if (entry == NULL) {
        return -1;
    }
    entry->_38 = arg1;
    fn_80267690();
    return 0;
}

// TODO Name
s32 WiFiNetwork::fn_802681B0(s32 idx, s32 arg1) {
    Unk80267F6C *entry = fn_80267F6C(idx);
    if (entry == NULL) {
        return -1;
    }
    entry->_3C = arg1;
    fn_80267690();
    return 0;
}
