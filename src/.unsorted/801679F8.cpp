#include ".unsorted/801679F8.hpp"

#include ".unsorted/80163674.hpp"
#include ".unsorted/80165534.hpp"
#include ".unsorted/801682D0.hpp"
#include ".unsorted/80176EB4.hpp"
#include ".unsorted/8025DF80.hpp"
#include "ds/convert_pokemon.hpp"

#include <string.h>

/* 0x8063F0E8 */ static u8 lbl_8063F0E8[8]; // player of each slot; only slots 0 to 3 are accepted

#include "common.hpp"

// TODO Name: sets the player of a slot
s32 fn_801679F8(u8 arg0, s32 player) {
    if (arg0 >= 4) {
        return -1;
    }
    if (player < 0 || player >= 8) {
        return -1;
    }
    lbl_8063F0E8[arg0] = player;
    return 0;
}

// TODO Name: the player of a slot, or -1
s32 fn_80167A30(u32 arg0) {
    if (arg0 >= 4) {
        return -1;
    }
    s32 player = lbl_8063F0E8[arg0];
    if (player >= 0 && player < 8) {
        return player;
    }
    return -1;
}

// TODO Name: gives each slot the player of the same number
void fn_80167A60() {
    for (s32 i = 0; i < 4; i++) {
        fn_801679F8(i, i);
    }
}

// TODO Name: the number of a command in "pseudo:fight/command", or -1
s32 fn_80167AA0(s32 arg0) {
    switch (arg0) {
        case 0:  return 0;
        case 1:  return 1;
        case 2:  return 2;
        case 3:  return 3;
        case 4:  return 4;
        case 5:  return 12;
        case 6:  return 5;
        case 7:  return 6;
        case 8:  return 7;
        case 12: return 8;
        case 13: return 9;
        case 14: return 10;
        case 15: return 11;
        default: return -1;
    }
}

// TODO Name: sends "pseudo:fight/result"
void fn_80167B30(u8 arg0, u32 arg1) {
    s32 player = fn_80167A30(arg0);
    if (player >= 0 && fn_80164C6C(player) != NULL) {
        u32 data = swapBytes(arg1);
        fn_80164824(player, "pseudo:fight/result", &data, sizeof(data));
    }
}

// TODO Name: sends "pseudo:fight/command"
void fn_80167BAC(u8 arg0, u32 arg1, u32 arg2) {
    s32 player = fn_80167A30(arg0);
    if (player < 0) {
        return;
    }
    Unk80165894 *obj = fn_80164C6C(player);
    if (obj != NULL) {
        fn_80166C14(obj, -1);
        u16 data[2];
        data[0] = swapBytes((u16)fn_80167AA0(arg1));
        data[1] = swapBytes((u16)arg2);
        fn_80164824(player, "pseudo:fight/command", data, sizeof(data));
    }
}

// TODO Name: the last "pseudo:fight/result" of the player of a slot, or 7
u32 fn_80167C4C(u8 arg0) {
    s32 player = fn_80167A30(arg0);
    if (player < 0) {
        return 7;
    }
    Unk80165894 *obj = fn_80164C6C(player);
    if (obj == NULL) {
        return 7;
    }
    return fn_80166C1C(obj);
}

// TODO Name: sends "pseudo:fight/init_pokeparty.lz" and "pseudo:fight/init_pokedata.lz"; returns 0, or 7 on an error
u8 fn_80167C94(u8 arg0, Unk80177458 *arg1) {
    s32 player = fn_80167A30(arg0);
    if (player < 0) {
        return 7;
    }
    fn_80167D60(arg0, arg1->party, "pseudo:fight/init_pokeparty.lz");
    Unk8016850C *data = (Unk8016850C *)Unk8025DF80::fn_8025DFD0()->fn_8025DFC0(sizeof(Unk8016850C) * MAX_PARTY_SIZE);
    if (data == NULL) {
        return 7;
    }
    fn_80168584(arg1, data);
    s32 error = fn_80164970(player, "pseudo:fight/init_pokedata.lz", data, sizeof(Unk8016850C) * MAX_PARTY_SIZE);
    Unk8025DF80::fn_8025DFD0()->fn_8025DFC8(data);
    return error != 0 ? 7 : 0;
}

// TODO Name: sends a party in the format of the DS games, compressed; returns 0, or 7 on an error
s32 fn_80167D60(u8 arg0, Party *party, const char *name) {
    s32 player = fn_80167A30(arg0);
    if (player < 0) {
        return 7;
    }
    DSParty *data = (DSParty *)Unk8025DF80::fn_8025DFD0()->fn_8025DFC0(sizeof(DSParty));
    if (data == NULL) {
        return 7;
    }
    Party_ToDS(party, data, FALSE);
    s32 error = fn_80164970(player, name, data, sizeof(DSParty));
    Unk8025DF80::fn_8025DFD0()->fn_8025DFC8(data);
    return error != 0 ? 7 : 0;
}

// TODO Name: sends "pseudo:fight/turn_pokeparty.lz" and "pseudo:fight/turn_pokedata.lz"; returns 0, or 7 on an error
u8 fn_80167E20(u8 arg0, Unk80177580 *arg1) {
    s32 player = fn_80167A30(arg0);
    if (player < 0) {
        return 7;
    }
    fn_80167D60(arg0, arg1->party, "pseudo:fight/turn_pokeparty.lz");
    Unk801686CC *data = (Unk801686CC *)Unk8025DF80::fn_8025DFD0()->fn_8025DFC0(sizeof(Unk801686CC));
    if (data == NULL) {
        return 7;
    }
    fn_801686CC(arg1, data);
    s32 error = fn_80164970(player, "pseudo:fight/turn_pokedata.lz", data, sizeof(Unk801686CC));
    Unk8025DF80::fn_8025DFD0()->fn_8025DFC8(data);
    return error != 0 ? 7 : 0;
}

// TODO Name: sends a text in the characters of the DS games; returns 0, or 7 on an error
u8 fn_80167EEC(u8 arg0, u16 *text, const char *name) {
    enum {
        BUFFER_SIZE = 0x200
    };
    s32 player = fn_80167A30(arg0);
    if (player < 0) {
        return 7;
    }
    void *data = Unk8025DF80::fn_8025DFD0()->fn_8025DFC0(BUFFER_SIZE);
    if (data == NULL) {
        return 7;
    }
    fn_8017714C((char *)data, text, BUFFER_SIZE); // the result is overwritten
    s32 size = fn_8016849C(text, (u16 *)data, BUFFER_SIZE);
    s32 error = fn_80164824(player, name, data, size);
    Unk8025DF80::fn_8025DFD0()->fn_8025DFC8(data);
    return error != 0 ? 7 : 0;
}

// TODO Name: sends "pseudo:fight/main_message"
u8 fn_80167FB8(u8 arg0, u16 *text) {
    return fn_80167EEC(arg0, text, "pseudo:fight/main_message");
}

// TODO Name: sends "pseudo:fight/waza_message"
u8 fn_80167FC4(u8 arg0, u16 *text) {
    return fn_80167EEC(arg0, text, "pseudo:fight/waza_message");
}

// TODO Name: sends "pseudo:fight/dir_message"
u8 fn_80167FD0(u8 arg0, u16 *text, s32 arg2) {
    return fn_80167EEC(arg0, text, "pseudo:fight/dir_message");
}

// TODO Name: sends a number; returns 0, or 7 on an error
u8 fn_80167FDC(u8 arg0, u16 value, const char *name) {
    s32 player = fn_80167A30(arg0);
    if (player < 0) {
        return 7;
    }
    u16 data = swapBytes(value);
    return fn_80164824(player, name, &data, sizeof(data)) != 0 ? 7 : 0;
}

// TODO Name: sends "pseudo:fight/pokeselect_end"
u8 fn_80168054(u8 arg0) {
    return fn_80167FDC(arg0, 0, "pseudo:fight/pokeselect_end");
}

// TODO Name: sends "pseudo:fight/turn_end"
u8 fn_80168064(u8 arg0) {
    return fn_80167FDC(arg0, 0, "pseudo:fight/turn_end");
}

// TODO Name: sends "pseudo:fight/time_limit"
u8 fn_80168074(u8 arg0) {
    return fn_80167FDC(arg0, 0, "pseudo:fight/time_limit");
}

// TODO Name: sends "pseudo:fight/battle_pokeparty.lz"
u8 fn_80168084(u8 arg0, Party *party) {
    return fn_80167D60(arg0, party, "pseudo:fight/battle_pokeparty.lz");
}

// TODO Name: sends "pseudo:fight/battleselect"
s32 fn_801680B0(u8 arg0, void *data) {
    s32 player = fn_80167A30(arg0);
    if (player < 0) {
        return -1;
    }
    return fn_80164824(player, "pseudo:fight/battleselect", data, 0xC);
}

// TODO Name: sends the data of "pseudo:fight/battleselect" with fn_80164B14, without a name
s32 fn_80168100(u8 arg0, const void *data) {
    s32 player = fn_80167A30(arg0);
    if (player < 0) {
        return -1;
    }
    return fn_80164B14(player, data, 0xC);
}

// TODO Name: copies the received data of "pseudo:fight/battleselect" to dst and discards it; returns NULL without data
void *fn_80168148(u8 arg0, void *dst) {
    s32 player = fn_80167A30(arg0);
    if (player < 0) {
        return NULL;
    }
    Unk80165894 *obj = fn_80164C6C(player);
    if (obj == NULL) {
        return NULL;
    }
    const void *data = fn_80166C78(obj);
    if (data == NULL) {
        return NULL;
    }
    memcpy(dst, data, 0xC);
    fn_80166C24(obj);
    return dst;
}

// TODO Name: sends "pseudo:fight/usermsg"
s32 fn_801681D4(u8 arg0, void *data) {
    s32 player = fn_80167A30(arg0);
    if (player < 0) {
        return -1;
    }
    return fn_80164824(player, "pseudo:fight/usermsg", data, 0x80);
}

// TODO Name: copies the received data of "pseudo:fight/usermsg" to dst and discards it; returns NULL without data
void *fn_80168224(u8 arg0, void *dst) {
    s32 player = fn_80167A30(arg0);
    if (player < 0) {
        return NULL;
    }
    Unk80165894 *obj = fn_80164C6C(player);
    if (obj == NULL) {
        return NULL;
    }
    const void *data = fn_80166CE8(obj);
    if (data == NULL) {
        return NULL;
    }
    memcpy(dst, data, 0x80);
    fn_80166C94(obj);
    return dst;
}
