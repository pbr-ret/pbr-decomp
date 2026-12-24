#include ".unsorted/80163674.hpp"

#include ".unsorted/800559D4.hpp"
#include ".unsorted/80162B70.hpp"
#include ".unsorted/80164CE8.hpp"
#include ".unsorted/80165534.hpp"
#include ".unsorted/8025DF80.hpp"
#include "ds/convert_pokemon.hpp"
#include "ds/pokemon.hpp"
#include "gs/GSmem.hpp"

#include <revolution/cx.h>
#include <string.h>

#include "common.hpp"

#define PLAYER_COUNT 8
#define CONNECTION_COUNT 9
#define TRANSFER_COUNT 128

// size: 0xA
struct Unk8041F1A8 {
    /* 0x0 */ u16 _0; // connection of the player, 0xFFFF for none
    /* 0x2 */ Unk801639A0 _2;
    /* 0x8 */ u8 _8; // whether the player is expected to come back with the same address
};

// size: 0x4
struct Unk804895E0 {
    /* 0x0 */ u16 _0; // whether the connection is open
    /* 0x2 */ u16 _2; // player of the connection, 0xFFFF for none
};

/* 0x8041F1A8 */ static Unk8041F1A8 lbl_8041F1A8[PLAYER_COUNT] = {
    {0xFFFF},
    {0xFFFF},
    {0xFFFF},
    {0xFFFF},
    {0xFFFF},
    {0xFFFF},
    {0xFFFF},
    {0xFFFF},
};
/* 0x8063D5E8 */ static BOOL lbl_8063D5E8 = TRUE; // FALSE while the check started by fn_80163CB4 is pending
/* 0x8063D5EC */ static s32 lbl_8063D5EC = 1;
/* 0x8063D5F0 */ static s32 lbl_8063D5F0 = 4; // calls of fn_801644EC left before fn_80164518

/* 0x8063F080 */ static DSPokemon *lbl_8063F080; // party that fn_80163CB4 sends
/* 0x8063F084 */ static s32 lbl_8063F084;        // result of fn_80163CB4
/* 0x8063F088 */ static u32 lbl_8063F088;        // last fn_80267034 of the active object

/* 0x804895E0 */ static Unk804895E0 lbl_804895E0[CONNECTION_COUNT];
/* 0x80489604 */ static Unk80165894 *lbl_80489604[CONNECTION_COUNT];
/* 0x80489628 */ static Unk80164CE8 lbl_80489628[TRANSFER_COUNT];

// TODO Name: forgets the addresses of the players
void fn_80163674() {
    for (s32 i = 0; i < PLAYER_COUNT; i++) {
        lbl_8041F1A8[i]._2.clear();
        lbl_8041F1A8[i]._8 = FALSE;
    }
}

// TODO Name: called by fn_80164D04; expects the players to come back with the same addresses
void fn_80163764() {
    for (s32 i = 0; i < PLAYER_COUNT; i++) {
        lbl_8041F1A8[i]._8 = TRUE;
    }
}

// TODO Name: whether every expected player has a connection
BOOL fn_80163794() {
    for (s32 i = 0; i < PLAYER_COUNT; i++) {
        if (lbl_8041F1A8[i]._8 && !lbl_8041F1A8[i]._2.isClear() && lbl_8041F1A8[i]._0 == 0xFFFF) {
            return FALSE;
        }
    }
    return TRUE;
}

// TODO Name: whether every expected player has a connection and fn_8016592C is true for it
BOOL fn_801638B4() {
    for (s32 i = 0; i < PLAYER_COUNT; i++) {
        if (!lbl_8041F1A8[i]._2.isClear() && lbl_8041F1A8[i]._8) {
            if (lbl_8041F1A8[i]._0 == 0xFFFF) {
                return FALSE;
            }
            Unk80165894 *obj = fn_80164C6C(i);
            if (obj == NULL || !fn_8016592C(obj)) {
                return FALSE;
            }
        }
    }
    return TRUE;
}

// TODO Name: gives a connection to the first player that is free or expected at this address; 0xFFFF when none is
u16 fn_801639A0(u16 arg0, Unk801639A0 *arg1) {
    for (s32 i = 0; i < PLAYER_COUNT; i++) {
        if (lbl_8041F1A8[i]._0 == 0xFFFF && (!lbl_8041F1A8[i]._8 || !lbl_8041F1A8[i]._2.differs(arg1))) {
            lbl_8041F1A8[i]._0 = arg0;
            lbl_8041F1A8[i]._2 = *arg1;
            return i;
        }
    }
    return 0xFFFF;
}

// TODO Name: takes the connection of a player away
void fn_80163AA4(u32 arg0) {
    if (arg0 < PLAYER_COUNT) {
        if (!lbl_8041F1A8[arg0]._8) {
            lbl_8041F1A8[arg0]._2.clear();
        }
        lbl_8041F1A8[arg0]._0 = 0xFFFF;
    }
}

// TODO Name: connection of a player, -1 for none
s32 fn_80163AFC(s32 arg0) {
    if (arg0 >= PLAYER_COUNT) {
        return -1;
    }
    return lbl_8041F1A8[arg0]._0 == 0xFFFF ? -1 : lbl_8041F1A8[arg0]._0;
}

// TODO Name: player of a connection, -1 for none
s32 fn_80163B30(u16 arg0) {
    if (arg0 >= CONNECTION_COUNT) {
        return -1;
    }
    if (lbl_804895E0[arg0]._0 == 0) {
        return -1;
    }
    return lbl_804895E0[arg0]._2 == 0xFFFF ? -1 : lbl_804895E0[arg0]._2;
}

// TODO Name: called by fn_80162F48; allocates the objects of the connections
void fn_80163B7C(MEMHeapHandle heap) {
    memset(lbl_804895E0, 0, sizeof(lbl_804895E0));
    for (s32 i = 0; i < CONNECTION_COUNT; i++) {
        lbl_80489604[i] =
            GSmem::isInitialized() ? (Unk80165894 *)GSmem::allocFromHeap(gUnkHeap2, sizeof(Unk80165894)) : NULL;
        fn_80165894(lbl_80489604[i], heap);
    }
}

// TODO Name: calls fn_80166AAC on the object of each connected player, and ignores the address it returns
void fn_80163C10() {
    for (s32 i = 0; i < PLAYER_COUNT; i++) {
        u16 connection = fn_80163AFC(i);
        if (connection != 0xFFFF) {
            fn_80166AAC(lbl_80489604[connection]);
        }
    }
}

// TODO Name: called by fn_80163E78 while connection 5 is requested; arg0 is whether fn_80267034 has changed
void fn_80163C74(BOOL arg0) {
    if (lbl_8063F080 == NULL) {
        lbl_8063F080 = (DSPokemon *)Unk8025DF80::fn_8025DFD0()->fn_8025DFC0(sizeof(DSPokemon) * MAX_PARTY_SIZE);
    }
    fn_80163DC4(0);
}

// TODO Name: called by fn_80165DDC; sends the party of a battle pass to be checked with fn_802673BC
s32 fn_80163CB4(Unk80058EA0 *arg0) {
    DSPokemon *party = lbl_8063F080;
    if (!lbl_8063D5E8) {
        return -1;
    }
    if (party == NULL) {
        return -1;
    }

    s32 count = 0;
    Pokemon *mon = (Pokemon *)Unk8025DF80::fn_8025DFD0()->fn_8025DFC0(sizeof(Pokemon));
    for (s32 i = 0; i < MAX_PARTY_SIZE; i++) {
        if (!arg0->_1fc[i]._8a_7) {
            break;
        }
        Pokemon_FromBoxPokemon(arg0->_1fc[i].boxMon(), mon);
        BOOL encrypt = Pokemon_EnterDecryptionContext(mon);
        Pokemon_ToDS(mon, &party[count], TRUE);
        Pokemon_ExitDecryptionContext(mon, encrypt);
        count++;
    }
    Unk8025DF80::fn_8025DFD0()->fn_8025DFC8(mon);
    if (count == 0) {
        return -2;
    }
    lbl_8063D5E8 = FALSE;
    return Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_802673BC(party, count);
}

// TODO Name: result of the check started by fn_80163CB4, -1 while pending; sent to the first player once known
s32 fn_80163DC4(s32 arg0) {
    if (lbl_8063D5E8) {
        return lbl_8063F084;
    }
    if (arg0 != 0) {
        return -1;
    }
    s32 result;
    s32 status = Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_8026745C(&result);
    if (status == 0) {
        return -1;
    }
    if (status < 0) {
        result = 0;
    }
    if (fn_80163E70() == 0) {
        result = 0;
    }
    lbl_8063D5E8 = TRUE;
    lbl_8063F084 = result;
    fn_80164824(0, "pseudo:battle/pbrcheck_result", &lbl_8063F084, sizeof(lbl_8063F084));
    return result;
}

// TODO Name: when it is 0, fn_80163DC4 gives the result 0
s32 fn_80163E70() {
    return lbl_8063D5EC;
}

// TODO Name: called on each pass of the thread of fn_8016315C; follows the connections that open and close
void fn_80163E78() {
    BOOL closeAll = FALSE;
    gsapi::WiFi *active = Unk8025DF80::fn_8025DFD0()->fn_8025E2B8();
    if (active == NULL) {
        return;
    }

    BOOL changed;
    if (lbl_8063F088 == active->fn_80267034()) {
        changed = FALSE;
    } else {
        lbl_8063F088 = active->fn_80267034();
        changed = TRUE;
    }
    switch (fn_80162B70()) {
        case 5: fn_80163C74(changed); break;
    }
    if (fn_80162B70() == 0) {
        closeAll = TRUE;
    } else if (!changed) {
        return;
    }

    for (s32 i = 0; i < CONNECTION_COUNT; i++) {
        if (i == active->fn_8026703C()) {
            continue;
        }
        if (!closeAll && active->fn_8026725C((u16)i)) {
            if (lbl_804895E0[i]._0 == 0) {
                active->fn_8025E8D8(i, 0);
                lbl_804895E0[i]._0 = 1;
                Unk801639A0 address;
                address.clear();
                active->fn_802672E0((u16)i, address._0);
                u16 player = fn_801639A0(i, &address);
                if (player == 0xFFFF) {
                    active->fn_802671E4((u16)i);
                }
                lbl_804895E0[i]._2 = player;
                fn_80165960(lbl_80489604[i]);
                fn_80165A74(lbl_80489604[i], i);
                fn_80163C10();
            }
        } else if (lbl_804895E0[i]._0 != 0) {
            lbl_804895E0[i]._0 = 0;
            fn_80163AA4(lbl_804895E0[i]._2);
            fn_80165B24(lbl_80489604[i]);
            fn_80165960(lbl_80489604[i]);
            memset(&lbl_804895E0[i], 0, sizeof(lbl_804895E0[i]));
            fn_80163C10();
        }
    }
}

// TODO Name: called on each pass of the thread of fn_8016315C; calls fn_801660D8 for the open connections
void fn_8016408C() {
    for (s32 i = 0; i < CONNECTION_COUNT; i++) {
        if (lbl_804895E0[i]._0 != 0) {
            fn_801660D8(lbl_80489604[i]);
        }
    }
}

// TODO Name: records data to send in the first free entry; arg5 is not stored
s32 fn_801640FC(u16 arg0, u16 arg1, const char *name, void *data, s32 size, u16 arg5) {
    for (s32 i = 0; i < TRANSFER_COUNT; i++) {
        if (lbl_80489628[i].isFree()) {
            lbl_80489628[i]._00 = arg0;
            lbl_80489628[i]._02 = arg1;
            strcpy(lbl_80489628[i]._0C, name);
            lbl_80489628[i]._08 = data;
            lbl_80489628[i]._04 = size;
            return 0;
        }
    }
    return -1;
}

// TODO Name: number of entries of lbl_80489628 in use
s32 fn_801641C4() {
    s32 count = 0;
    for (s32 i = 0; i < TRANSFER_COUNT; i++) {
        if (!lbl_80489628[i].isFree()) {
            count++;
        }
    }
    return count;
}

// TODO Name: whether a transfer to a connection is in progress
BOOL fn_8016429C(u16 arg0) {
    for (s32 i = 0; i < TRANSFER_COUNT; i++) {
        if (lbl_80489628[i]._02 != 0 && arg0 == lbl_80489628[i]._00) {
            return TRUE;
        }
    }
    return FALSE;
}

// TODO Name: whether data for a connection is waiting or being sent
BOOL fn_801643C4(u16 arg0) {
    for (s32 i = 0; i < TRANSFER_COUNT; i++) {
        if (lbl_80489628[i]._08 != NULL && arg0 == lbl_80489628[i]._00) {
            return TRUE;
        }
    }
    return FALSE;
}

// TODO Name: called on each pass of the thread of fn_8016315C; calls fn_80164518 on every fourth pass
void fn_801644EC() {
    if (--lbl_8063D5F0 <= 0) {
        lbl_8063D5F0 = 4;
        fn_80164518();
    }
}

// TODO Name: makes the next fn_801644EC call fn_80164518
void fn_8016450C() {
    lbl_8063D5F0 = 0;
}

// TODO Name: frees the data whose transfer has ended and starts the transfers that wait
void fn_80164518() {
    void *data;
    gsapi::WiFi *active = Unk8025DF80::fn_8025DFD0()->fn_8025E2B8();
    if (active != NULL) {
        for (s32 i = 0; i < TRANSFER_COUNT; i++) {
            if (lbl_80489628[i]._02 != 0 && !active->fn_802608CC(lbl_80489628[i]._02)) {
                BOOL retried = FALSE;
                if (!active->fn_80260950(lbl_80489628[i]._02)) {
                    if (lbl_80489628[i]._4C != 0) {
                        if (fn_80164C2C(lbl_80489628[i]._00) != NULL) {
                            active->fn_802607F8(lbl_80489628[i]._02);
                            retried = TRUE;
                        }
                    } else {
                        Unk80165894 *obj = fn_80164C2C(lbl_80489628[i]._00);
                        if (obj != NULL) {
                            fn_80166AA0(obj);
                        }
                    }
                }
                if (!retried) {
                    active->fn_802609BC(lbl_80489628[i]._02);
                    Unk8025DF80::fn_8025DFD0()->fn_8025DFC8(lbl_80489628[i]._08);
                    lbl_80489628[i].clear();
                }
                fn_8016450C();
            }
        }

        for (s32 i = 0; i < TRANSFER_COUNT; i++) {
            if (lbl_80489628[i]._08 != NULL && lbl_80489628[i]._02 == 0 && !fn_8016429C(lbl_80489628[i]._00)) {
                s32 transfer = active->fn_80260678(lbl_80489628[i]._00, lbl_80489628[i]._0C);
                if (transfer < 0) {
                    Unk8025DF80::fn_8025DFD0()->fn_8025DFC8(lbl_80489628[i]._08);
                    lbl_80489628[i].clear();
                    return;
                }
                lbl_80489628[i]._02 = transfer;
                if (active->fn_802606FC(transfer, lbl_80489628[i]._08, lbl_80489628[i]._04) <= 0) {
                    active->fn_802609BC(lbl_80489628[i]._02);
                    Unk8025DF80::fn_8025DFD0()->fn_8025DFC8(lbl_80489628[i]._08);
                    lbl_80489628[i].clear();
                }
            }
        }
    } else {
        for (s32 i = 0; i < TRANSFER_COUNT; i++) {
            data = lbl_80489628[i]._08;
            if (data != NULL) {
                Unk8025DF80::fn_8025DFD0()->fn_8025DFC8(data);
                lbl_80489628[i].clear();
            }
        }
    }
}

// TODO Name: as fn_80164824, but fails with -5 while other data for the player is waiting
s32 fn_80164794(s32 arg0, const char *name, void *data, s32 size) {
    s32 connection = fn_80163AFC(arg0);
    if (connection < 0) {
        return -2;
    }
    if (fn_801643C4(connection)) {
        return -5;
    }
    return fn_8016482C(arg0, name, data, size, 1);
}

// TODO Name: sends a copy of named data to a player
s32 fn_80164824(s32 arg0, const char *name, void *data, s32 size) {
    return fn_8016482C(arg0, name, data, size, 0);
}

// TODO Name: sends a copy of named data to a player; arg4 only reaches fn_801640FC
s32 fn_8016482C(s32 arg0, const char *name, void *data, s32 size, u16 arg4) {
    gsapi::WiFi *active = Unk8025DF80::fn_8025DFD0()->fn_8025E2B8();
    if (active == NULL) {
        return -1;
    }
    s32 connection = fn_80163AFC(arg0);
    if (connection < 0) {
        return -2;
    }
    void *copy = Unk8025DF80::fn_8025DFD0()->fn_8025DFC0(size);
    if (copy == NULL) {
        return -3;
    }
    memcpy(copy, data, size);
    s32 transfer = active->fn_80260678(connection, name);
    if (transfer < 0) {
        return transfer;
    }
    s32 result = fn_801640FC(connection, transfer, name, copy, size, arg4);
    if (result < 0) {
        active->fn_802609BC(transfer);
        Unk8025DF80::fn_8025DFD0()->fn_8025DFC8(copy);
    } else if (active->fn_802606FC(transfer, copy, size) <= 0) {
        active->fn_802609BC(transfer);
        result = -1;
    } else {
        result = 0;
    }
    fn_8016450C();
    return result;
}

// TODO Name: as fn_80164824, but compresses the copy
s32 fn_80164970(s32 arg0, const char *name, void *data, s32 size) {
    return fn_80164978(arg0, name, data, size, 0);
}

// TODO Name: as fn_8016482C, but compresses the copy; the size sent is still that of the original data
s32 fn_80164978(s32 arg0, const char *name, void *data, s32 size, u16 arg4) {
    gsapi::WiFi *active = Unk8025DF80::fn_8025DFD0()->fn_8025E2B8();
    if (active == NULL) {
        return -1;
    }
    s32 connection = fn_80163AFC(arg0);
    if (connection < 0) {
        return -2;
    }
    void *copy = Unk8025DF80::fn_8025DFD0()->fn_8025DFC0(size);
    if (copy == NULL) {
        return -3;
    }
    void *work = Unk8025DF80::fn_8025DFD0()->fn_8025DFC0(CX_COMPRESS_LZ_WORK_SIZE);
    if (work == NULL) {
        Unk8025DF80::fn_8025DFD0()->fn_8025DFC8(copy);
        return -4;
    }
    if (CXCompressLZ((const u8 *)data, size, copy, work) == 0) {
        memcpy(copy, data, size);
    }
    Unk8025DF80::fn_8025DFD0()->fn_8025DFC8(work);
    s32 transfer = active->fn_80260678(connection, name);
    if (transfer < 0) {
        return transfer;
    }
    s32 result = fn_801640FC(connection, transfer, name, copy, size, arg4);
    if (result < 0) {
        active->fn_802609BC(transfer);
        Unk8025DF80::fn_8025DFD0()->fn_8025DFC8(copy);
    } else if (active->fn_802606FC(transfer, copy, size) <= 0) {
        active->fn_802609BC(transfer);
        result = -1;
    } else {
        result = 0;
    }
    fn_8016450C();
    return result;
}

// TODO Name: sends data to a player with fn_8025EB78
s32 fn_80164B14(s32 arg0, const void *data, u32 size) {
    gsapi::WiFi *active = Unk8025DF80::fn_8025DFD0()->fn_8025E2B8();
    if (active == NULL) {
        return -1;
    }
    s32 connection = fn_80163AFC(arg0);
    if (connection < 0) {
        return -2;
    }
    return active->fn_8025EB78(connection, data, size);
}

// TODO Name: fn_802644CC of the active object, limited to 0 to 3, or -1
s32 fn_80164BA8() {
    gsapi::WiFi *active = Unk8025DF80::fn_8025DFD0()->fn_8025E2B8();
    if (active == NULL) {
        return -1;
    }
    s32 result = active->fn_802644CC();
    if (result < 0) {
        result = 0;
    }
    if (result > 3) {
        result = 3;
    }
    return result;
}

// TODO Name: whether a player has a connection
BOOL fn_80164C04(s32 arg0) {
    return fn_80163AFC(arg0) >= 0;
}

// TODO Name: object of an open connection
Unk80165894 *fn_80164C2C(s32 arg0) {
    if (arg0 >= CONNECTION_COUNT) {
        return NULL;
    }
    if (lbl_804895E0[arg0]._0 != 0) {
        return lbl_80489604[arg0];
    }
    return NULL;
}

// TODO Name: object of the connection of a player
Unk80165894 *fn_80164C6C(s32 arg0) {
    s32 connection = fn_80163AFC(arg0);
    if (connection < 0) {
        return NULL;
    }
    return lbl_80489604[connection];
}
