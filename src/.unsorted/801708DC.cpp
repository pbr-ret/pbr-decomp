#include ".unsorted/801708DC.hpp"

#include ".unsorted/80024914.hpp"
#include ".unsorted/8004D724.hpp"
#include ".unsorted/8016EFCC.hpp"
#include ".unsorted/8022910C.hpp"
#include "ds/battle/battle_constants.hpp"
#include "ds/constants/moves.hpp"
#include "ds/move_table.hpp"
#include "gs/GScache.hpp"
#include "gs/GSfsys.hpp"
#include "gs/GSthread.hpp"

#include <string.h>

#include "common.hpp"

#define ENTRY_NONE 0xFF
#define ENTRIES_MAX 32
#define TARGETS_MAX 4

// Pairs: the first of the variants of a message, which have consecutive numbers, and how many there are
/* 0x8041F9B0 */ static s32 lbl_8041F9B0[] = {
    0,     0, 0x120, 2, 0x120, 2, 0x120, 2, 0xCB,  2, 0x4D0, 2, 0x43D, 2, 0x215, 3, 0x323, 1,
    0x321, 2, 0x326, 1, 0x325, 1, 0x329, 1, 0x328, 1, 0x32C, 1, 0x32B, 1, 0x32D, 1, 0x3EC, 1,
    0x434, 1, 0x21B, 3, 0x406, 3, 0x27B, 3, 0x38C, 3, 0x128, 3, 0x49,  3, 0x5F,  3, 0x19E, 3,
    0x1A8, 3, 0x461, 7, 0x109, 3, 0x106, 3, 0x13A, 3, 0x137, 3, 0x152, 3, 0x171, 3, 0x177, 3,
    0x4E9, 3, 0x40F, 3, 0x424, 3, 0x472, 3, 0x2F,  3, 0x1DB, 3, 0x1B7, 3, 0x2CD, 3, -1,    0,
};

// size: 0x8
struct Unk8041FB18 {
    /* 0x0 */ s32 firstId;
    /* 0x4 */ s32 count;
};

/* 0x8041FB18 */ static Unk8041FB18 lbl_8041FB18[] = {
    {0x252, 3},
    {0x12E, 3},
    { 0x72, 3},
    { 0x75, 3},
    { 0xA5, 7},
    { 0x96, 3},
    { 0x99, 3},
    {0x14C, 3},
    {0x14F, 3},
    {0x4E3, 3},
    {  0xC, 3},
    {0x31C, 1},
    {0x429, 2},
    {0x437, 3},
    {0x1AD, 3},
    {0x25B, 3},
    {0x3ED, 1},
    {0x3EE, 1},
    {0x23E, 3},
    {  0xF, 3},
    { 0x12, 3},
    { 0x15, 3},
    { 0x18, 3},
    { 0x1B, 3},
    {0x10C, 3},
    {0x445, 3},
    {0x1C1, 3},
    {0x187, 7},
    {0x1E1, 3},
    {0x27B, 3},
    {0x131, 3},
    {0x478, 3},
    {0x4D6, 3},
    {0x28A, 3},
    {0x1C0, 1},
    {0x12B, 3},
    {0x162, 3},
    {0x41B, 3},
    {0x3E2, 3},
    {0x41E, 3},
    {0x258, 3},
    {  0x0, 0},
};

/* 0x8041FC68 */ static Unk8041FB18 lbl_8041FC68[] = {
    {0x2EE, 3},
    {0x2F1, 3},
    {0x2FA, 3},
    {0x2FD, 3},
    {0x445, 3},
    {0x1C1, 3},
    {  0x0, 0},
};

// Pairs: the effect of a command 0xE, in ascending order, and the value that fn_80174DDC returns for it
/* 0x8041FCA0 */ static u32 lbl_8041FCA0[] = {
    0x1,  0x28, 0x6,  0x21, 0xA,  0x16, 0xC,  0x2C, 0x1E, 0x1B, 0x1F, 0x1A, 0x20, 0x17, 0x21, 0x1E,
    0x22, 0x1E, 0x23, 0x1E, 0x24, 0x1E, 0x25, 0x1E, 0x26, 0x1E, 0x27, 0x1E, 0x28, 0x13, 0x0,  0x0,
};

// Pairs: a value of fn_80174E74 and what fn_80174E30 returns for it
/* 0x8041FD20 */ static u32 lbl_8041FD20[] = {
    0x1,  0x6E, 0x2,  0x6F, 0x3,  0x70, 0x4,  0x71, 0x5,  0x72, 0x6,  0x73, 0x8,  0x74, 0xA,
    0x75, 0xC,  0x76, 0xE,  0x77, 0x11, 0x79, 0x12, 0x7A, 0x1D, 0x7C, 0x1F, 0x7D, 0x20, 0x7E,
    0x22, 0x7F, 0x23, 0x80, 0x24, 0x81, 0x25, 0x82, 0x26, 0x83, 0x27, 0x84, 0x0,  0x0,
};

// The size of each command
/* 0x8041FDD0 */ static u16 lbl_8041FDD0[] = {
    0, 4, 4, 4, 4, 4, 4, 8, 8, 8, 8, 4, 8, 8, 8, 4, 8, 8, 8, 4, 4, 4, 4, 4, 4, 4, 4,
};

// TODO Name: whether a move has one of the effects that take two turns
BOOL fn_801708DC(u32 move) {
    u16 effect = MoveTable_LoadParam(move, MOVEATTRIBUTE_EFFECT);
    if (effect == BATTLE_EFFECT_CHARGE_TURN_HIGH_CRIT || effect == BATTLE_EFFECT_CHARGE_TURN_HIGH_CRIT_FLINCH ||
        effect == BATTLE_EFFECT_CHARGE_TURN_DEF_UP || effect == BATTLE_EFFECT_SKIP_CHARGE_TURN_IN_SUN ||
        effect == BATTLE_EFFECT_FLY || effect == BATTLE_EFFECT_DIVE || effect == BATTLE_EFFECT_DIG ||
        effect == BATTLE_EFFECT_BOUNCE || effect == BATTLE_EFFECT_SHADOW_FORCE) {
        return TRUE;
    }
    return FALSE;
}

// TODO Name: whether a move heals the attacker with the HP that it takes
BOOL fn_80170958(u32 move) {
    if (move == MOVE_DREAM_EATER || move == MOVE_ABSORB || move == MOVE_MEGA_DRAIN || move == MOVE_LEECH_LIFE ||
        move == MOVE_GIGA_DRAIN || move == MOVE_DRAIN_PUNCH) {
        return TRUE;
    }
    return FALSE;
}

// TODO Name: the command after this one
u8 *fn_80170998(u8 *command) {
    return command + lbl_8041FDD0[*command];
}

// TODO Name: adds an entry to those of the state and returns its index. With arg2, _01 of the entry before it links to
// it.
s32 fn_801709B4(Unk80170EE8 *state, Unk8000EC58 *entry, BOOL arg2) {
    if (state->_04 == NULL) {
        state->_04 = new Unk8000EC58[ENTRIES_MAX];
        memset(state->_04, 0, ENTRIES_MAX * sizeof(Unk8000EC58));
        state->_1E = 0;
    }
    if (arg2) {
        state->_04[state->_1E - 1]._01 = state->_1E;
    }
    Unk8000EC58 *dest = &state->_04[state->_1E];
    *dest = *entry;
    dest->_01 = ENTRY_NONE;
    return state->_1E++;
}

// TODO Name: adds an entry to the list that starts at index, or starts one when index is 0xFF. Returns the index of the
// first entry of the list.
u8 fn_80170AC0(Unk80170EE8 *state, Unk8000EC58 *entry, u8 index) {
    if (index == ENTRY_NONE) {
        index = fn_801709B4(state, entry, FALSE);
    } else {
        fn_801709B4(state, entry, TRUE);
    }
    return index;
}

// TODO Name: the next command of a type. With arg3, the state moves to it.
u8 *fn_80170B0C(u8 *command, Unk80170EE8 *state, u32 type, BOOL arg3) {
    while (TRUE) {
        if (*command == type) {
            return command;
        }
        u16 size = lbl_8041FDD0[*command];
        command += size;
        if (arg3) {
            state->_0C += size;
        }
    }
}

// TODO Name: the number of commands before the next one of a type, 0 when there is none
s32 fn_80170B48(u8 *command, const Unk80170EE8 *state, u32 type) {
    u8 *end = state->_00 + state->_08 - 1;
    s32 count = 0;
    do {
        if (*command == type) {
            return count;
        }
        count++;
        command += lbl_8041FDD0[*command];
    } while (command < end);
    return 0;
}

// TODO Name: whether a message is one of the variants of the message firstId
BOOL fn_80170B98(s32 messageId, s32 firstId) {
    const Unk8041FB18 *range = lbl_8041FB18;
    while (TRUE) {
        if (range->firstId == 0) {
            return FALSE;
        }
        if (range->firstId == firstId) {
            if (messageId >= firstId && messageId < firstId + range->count) {
                return TRUE;
            }
            return FALSE;
        }
        range++;
    }
}

// TODO Name: whether a message is one of those that can follow a change of a stat (see case 0xE of fn_801727B0). The
// original also accepts the message after the last variant.
BOOL fn_80170BF0(s32 messageId) {
    const Unk8041FB18 *range = lbl_8041FC68;
    while (TRUE) {
        if (range->firstId == 0) {
            return FALSE;
        }
        if (messageId >= range->firstId && messageId <= range->firstId + range->count) {
            return TRUE;
        }
        range++;
    }
}

// TODO Name: what _04 of an entry becomes for a command 0xE
u8 fn_80170C38(const u8 *command) {
    const Unk8063F1E8_0E *data = (const Unk8063F1E8_0E *)command;
    switch (data->_04) {
        case 1:
        case 4: return data->effect == 0xC ? 0x66 : 0x6A;
        case 2:
        case 5:
        case 7: return data->effect == 0xC ? 0x67 : 0x6B;
        case 3: return data->effect == 0xC ? 0x68 : 0x6C;
        case 6: return data->effect == 0xC ? 0x69 : 0x6D;
        case 0: break;
    }
    return data->effect;
}

// TODO Name: reads a command 0x12, that raises the HP of a battler, into an entry. Returns the next command.
u8 *fn_80170CC4(u8 *command, Unk8000EC58 *entry, Unk80170EE8 *state) {
    const Unk8063F1E8_11 *data = (const Unk8063F1E8_11 *)command;
    entry->_00 = data->battler;
    entry->_14 = data->curHP;
    entry->_18 = data->maxHP;
    entry->_16 = entry->_14 + data->damage;
    if (entry->_16 > entry->_18) {
        entry->_16 = entry->_18;
    }
    entry->_02 = 3;
    state->_0C += sizeof(*data);
    return command + sizeof(*data);
}

// TODO Name: reads a command 0x11, that lowers the HP of a battler, into an entry. Returns the next command.
u8 *fn_80170D14(u8 *command, Unk8000EC58 *entry, Unk80170EE8 *state) {
    const Unk8063F1E8_11 *data = (const Unk8063F1E8_11 *)command;
    entry->_00 = data->battler;
    entry->_14 = data->curHP;
    entry->_18 = data->maxHP;
    if (entry->_14 < data->damage) {
        entry->_16 = 0;
    } else {
        entry->_16 = entry->_14 - data->damage;
    }
    entry->_02 = 3;
    state->_0C += sizeof(*data);
    return command + sizeof(*data);
}

// TODO Name: reads a command 0xA, a message, into an entry: as its second message with arg3, with its battler with
// arg4. Returns the next command.
u8 *fn_80170D68(u8 *command, Unk8000EC58 *entry, Unk80170EE8 *state, BOOL arg3, BOOL arg4) {
    const Unk8063F1E8_07 *data = (const Unk8063F1E8_07 *)command;
    if (arg4) {
        entry->_00 = data->battler;
    }
    if (arg3) {
        entry->_08 = data->textOffset;
        entry->_0c[1] = data->messageId;
    } else {
        entry->_06 = data->textOffset;
        entry->_0c[0] = data->messageId;
    }
    state->_0C += sizeof(*data);
    return command + sizeof(*data);
}

// TODO Name: reads a command 0xF and the message after it into an entry. Returns the next command.
u8 *fn_80170DB8(u8 *command, Unk8000EC58 *entry, Unk80170EE8 *state) {
    const Unk8063F1E8 *data = (const Unk8063F1E8 *)command;
    entry->_00 = data->battler;
    entry->_04 = 0x64;
    command += sizeof(*data);
    state->_0C += sizeof(*data);

    const Unk8063F1E8_07 *message = (const Unk8063F1E8_07 *)command;
    entry->_06 = message->textOffset;
    entry->_0c[0] = message->messageId;
    command += sizeof(*message);
    state->_0C += sizeof(*message);
    return command;
}

// TODO Name: reads a command 0x11 into a target. When type is 0, it is the type of the move. Returns the next command.
u8 *fn_80170DF8(u8 *command, Unk8002267C *target, Unk80170EE8 *state, u8 type) {
    const Unk8063F1E8_11 *data = (const Unk8063F1E8_11 *)command;
    target->_02 = data->curHP;
    target->_06 = data->maxHP;
    if (target->_02 < data->damage) {
        target->_04 = 0;
    } else {
        target->_04 = target->_02 - data->damage;
    }
    if (type != 0) {
        target->_01 = type;
    } else {
        target->_01 = MoveTable_LoadParam(state->_18, MOVEATTRIBUTE_TYPE);
    }
    state->_0C += sizeof(*data);
    return command + sizeof(*data);
}

// TODO Name: reads a command 0x12 into a target. Returns the next command.
u8 *fn_80170E98(u8 *command, Unk8002267C *target, Unk80170EE8 *state) {
    const Unk8063F1E8_11 *data = (const Unk8063F1E8_11 *)command;
    target->_00 = data->battler;
    target->_02 = data->curHP;
    target->_06 = data->maxHP;
    target->_04 = target->_02 + data->damage;
    if (target->_04 > target->_06) {
        target->_04 = target->_06;
    }
    target->_01 = 0x20;
    state->_0C += sizeof(*data);
    return command + sizeof(*data);
}

// TODO Name: reads the commands of the next action into battle. Always returns 0.
int fn_80170EE8(Unk80170EE8 *state, Unk80035CB0 *battle) {
    Unk80035CB0Sub action;
    memset(&action, 0, sizeof(action));
    action._24 = ENTRY_NONE;
    action._26 = ENTRY_NONE;
    action._27 = ENTRY_NONE;
    for (s32 i = 0; i < TARGETS_MAX; i++) {
        action._2c[i]._00 = BATTLER_NONE;
        action._2c[i]._0B = ENTRY_NONE;
        action._2c[i]._36 = ENTRY_NONE;
        for (s32 j = 0; j < 4; j++) {
            action._2c[i]._18[j] = ENTRY_NONE;
        }
    }
    state->_10 = 0;
    state->_21 = 0;

    if (state->_14 & 0x10000) {
        state->_14 &= ~0x10000;
        if (fn_80175194(&action, state) != 0) {
            state->_10 |= 0x2;
            action._02 = 0x1001;
            action._24 = 0;
        } else if (state->_14 & 0x10000) {
            return 0;
        }
    }
    if (state->_14 & 0x8000) {
        fn_80176050(&action, state);
        state->_14 &= ~0x8000;
    }
    if (state->_14 & 0x40000) {
        action._04 |= 0x8;
        if (!fn_80176050(&action, state)) {
            state->_14 &= ~0x40000;
        }
    }
    if (!(state->_14 & 0x1)) {
        action._24 = fn_801740E0(&action, state, action._24);
        if (action._24 != ENTRY_NONE) {
            state->_10 |= 0x2;
            action._02 = 0x1000;
        }
    }
    if (!(state->_10 & 0x2)) {
        if (fn_80171194(&action, state)) {
            fn_80035E50(battle, state->_1B - 1);
        }
    }
    if (state->_10 & 0x2) {
        if (state->_1E != 0) {
            action._25 = state->_1E;
        }
        memcpy(&battle->_860, &action, sizeof(action));
        if (state->_1E != 0) {
            Unk8000EC58 *entry = state->_04;
            for (s32 i = 0; i < state->_1E; i++, entry++) {
                if (i >= 0 && i < ENTRIES_MAX) {
                    memcpy(&battle->_4e0[i], entry, sizeof(*entry));
                }
            }
            delete state->_04;
            state->_04 = NULL;
            state->_1E = 0;
        }
        state->_1C = 0;
        state->_1D = 0;
    }
    return 0;
}

// TODO Name: reads the commands of the next action, up to the one that ends it. Returns whether a turn started.
BOOL fn_80171194(Unk80035CB0Sub *action, Unk80170EE8 *state) {
    BOOL done = FALSE;
    BOOL turnStarted = FALSE;
    u8 *command = state->_00 + state->_0C;
    while (!done) {
        if (state->_08 == state->_0C) {
            break;
        }
        switch (*command) {
            case 1: {
                const Unk8063F1E8 *data = (const Unk8063F1E8 *)command;
                state->_1B = data->battler + 1;
                state->_14 |= 0x1;
                turnStarted = TRUE;
                state->_10 |= 0x1;
                state->_0C += sizeof(*data);
                fn_80174530(action, state);
                if (action->_26 != ENTRY_NONE) {
                    done = TRUE;
                    state->_10 |= 0x2;
                }
                command = state->_00 + state->_0C;
                break;
            }
            case 3: {
                const Unk8063F1E8 *data = (const Unk8063F1E8 *)command;
                state->_14 |= 0x2;
                state->_1C = action->_05 = data->battler;
                state->_1D = BATTLER_NONE;
                command += sizeof(*data);
                state->_0C += sizeof(*data);
                break;
            }
            case 0xA: {
                s32 move = fn_80170B48(command, state, 5);
                s32 end = fn_80170B48(command, state, 4);
                if ((move != 0 && end == 0) || (move != 0 && move < end)) {
                    fn_80173E24(action, state);
                    command = state->_00 + state->_0C;
                } else {
                    fn_80173ACC(action, state);
                    command = state->_00 + state->_0C;
                    state->_10 |= 0x2;
                    action->_02 = 0x1002;
                    state->_14 |= 0x200;
                    action->_06 = 3;
                }
                break;
            }
            case 5: {
                const Unk8063F1E8_05 *data = (const Unk8063F1E8_05 *)command;
                state->_14 |= 0x4;
                state->_18 = action->_02 = data->move;
                if (MoveTable_LoadParam(state->_18, MOVEATTRIBUTE_CLASS) == CLASS_STATUS) {
                    state->_14 |= 0x80;
                }
                state->_0C += sizeof(*data);
                fn_80171A98(action, state);
                if (state->_14 & 0x4000) {
                    state->_14 &= ~0x4000;
                    done = TRUE;
                }
                if (state->_14 & 0x20000) {
                    state->_14 &= ~0x20000;
                    done = TRUE;
                }
                if (!(state->_14 & 0x400) && (state->_14 & 0x200)) {
                    action->_02 = 0x1002;
                    action->_06 = 2;
                }
                command = state->_00 + state->_0C;
                break;
            }
            case 0x19: {
                const Unk8063F1E8_05 *data = (const Unk8063F1E8_05 *)command;
                state->_14 |= 0x4;
                state->_14 &= ~0x400;
                state->_14 &= ~0x80;
                state->_1C = action->_05 = data->battler;
                state->_18 = action->_02 = data->move;
                if (MoveTable_LoadParam(state->_18, MOVEATTRIBUTE_CLASS) == CLASS_STATUS) {
                    state->_14 |= 0x80;
                }
                state->_0C += sizeof(*data);
                fn_80171A98(action, state);
                if (state->_14 & 0x4000) {
                    state->_14 &= ~0x4000;
                    done = TRUE;
                }
                if (state->_14 & 0x20000) {
                    state->_14 &= ~0x20000;
                    done = TRUE;
                }
                if (!(state->_14 & 0x400) && (state->_14 & 0x200)) {
                    action->_02 = 0x1002;
                    action->_06 = 2;
                }
                command = state->_00 + state->_0C;
                break;
            }
            case 6:
                if (state->_14 & 0x4) {
                    state->_10 |= 0x2;
                }
                command += sizeof(Unk8063F1E8);
                state->_0C += sizeof(Unk8063F1E8);
                break;
            case 0x18: {
                const Unk8063F1E8 *data = (const Unk8063F1E8 *)command;
                state->_10 |= 0x80;
                state->_22 = data->battler;
                state->_0C += sizeof(*data);
                action->_24 = fn_80175D54(action, state, action->_24);
                command = state->_00 + state->_0C;
                if (state->_14 & 0x2) {
                    action->_24 = fn_801740E0(action, state, action->_24);
                    command = state->_00 + state->_0C;
                    if (action->_24 != ENTRY_NONE) {
                        state->_10 |= 0x2;
                        action->_02 = 0x1000;
                    }
                } else if (state->_14 & 0x4000) {
                    action->_24 = fn_80175D54(action, state, action->_24);
                    command = state->_00 + state->_0C;
                    if (action->_24 != ENTRY_NONE) {
                        state->_10 |= 0x2;
                        action->_02 = 0x1001;
                    }
                }
                break;
            }
            case 0x15:
                state->_0C += sizeof(Unk8063F1E8);
                if (fn_80175194(action, state) != 0) {
                    state->_10 |= 0x2;
                    action->_02 = 0x1001;
                    action->_24 = 0;
                }
                if (state->_14 & 0x10000) {
                    done = TRUE;
                }
                command = state->_00 + state->_0C;
                break;
            case 7: {
                const Unk8063F1E8_07 *data = (const Unk8063F1E8_07 *)command;
                const Unk8063F1E8_07 *message = data + 1;
                if (command[sizeof(*data)] == 0xA && fn_80170B98(message->messageId, 0x23E)) {
                    action->_07 = 2;
                    action->_08 = data->textOffset;
                    action->_05 = data->battler;
                    state->_0C += sizeof(*data);
                    action->_2c[0]._00 = action->_05;
                    action->_2c[0]._1C = message->textOffset;
                    action->_2c[0]._20 = message->messageId;
                    action->_2c[0]._34 |= 0x1;
                    command += sizeof(*data) + sizeof(*message);
                    state->_0C += sizeof(*message);
                } else if (command[sizeof(*data)] == 0xC && command[sizeof(*data) + sizeof(Unk8063F1E8_0C)] == 0xA &&
                           message[1].messageId == 0x244) {
                    action->_2c[0]._37 |= 0x1;
                    action->_2c[0]._37 |= data->battler << 1;
                    action->_07 = 2;
                    action->_08 = data->textOffset;
                    command += sizeof(*data);
                    state->_0C += sizeof(*data);
                    while (TRUE) {
                        if (((const Unk8063F1E8_07 *)(command + sizeof(Unk8063F1E8_0C)))->messageId != 0x244) {
                            break;
                        }
                        Unk8000EC58 entry;
                        state->_0C += sizeof(Unk8063F1E8_0C);
                        memset(&entry, 0, sizeof(entry));
                        entry._00 = ((const Unk8063F1E8_07 *)(command + sizeof(Unk8063F1E8_0C)))->battler;
                        entry._02 = 2;
                        entry._04 = 0;
                        command = fn_80170D68(command + sizeof(Unk8063F1E8_0C), &entry, state, FALSE, TRUE);
                        action->_2c[0]._36 = fn_80170AC0(state, &entry, action->_2c[0]._36);
                        action->_05 = entry._00;
                    }
                } else {
                    s32 sentOut = fn_80170B48(command, state, 0x18);
                    s32 end = fn_80170B48(command, state, 4);
                    if ((sentOut != 0 && end == 0) || (sentOut != 0 && sentOut < end)) {
                        action->_04 |= 0x2;
                        if (fn_80176050(action, state)) {
                            state->_14 |= 0x8000;
                        }
                        done = TRUE;
                    } else {
                        Unk8000EC58 entry;
                        action->_07 = 2;
                        action->_08 = data->textOffset;
                        action->_05 = data->battler;
                        state->_0C += sizeof(*data);
                        memset(&entry, 0, sizeof(entry));
                        entry._00 = action->_05;
                        entry._02 = 2;
                        entry._04 = 0;
                        command = fn_80170D68(command + sizeof(*data), &entry, state, FALSE, FALSE);
                        action->_24 = fn_80170AC0(state, &entry, action->_24);
                        state->_10 |= 0x2;
                        action->_02 = 0x1002;
                        action->_06 = 2;
                    }
                }
                break;
            }
            case 0xE: {
                const Unk8063F1E8_0E *data = (const Unk8063F1E8_0E *)command;
                switch (data->effect) {
                    case 0xA: {
                        Unk8000EC58 entry;
                        memset(&entry, 0, sizeof(entry));
                        switch (data->_04) {
                            case 0x33:
                                entry._00 = action->_05;
                                entry._02 = 2;
                                entry._04 = 0x95;
                                action->_26 = fn_80170AC0(state, &entry, action->_26);
                                command += sizeof(*data);
                                state->_0C += sizeof(*data);
                                break;
                            case 0x2C:
                                entry._00 = action->_05;
                                entry._02 = 2;
                                entry._04 = 0xA;
                                state->_0C += sizeof(*data);
                                command = fn_80170D68(command + sizeof(*data), &entry, state, FALSE, FALSE);
                                action->_26 = fn_80170AC0(state, &entry, action->_26);
                                break;
                            default:
                                action->_24 = fn_801747A8(action, state, action->_24, NULL);
                                command = state->_00 + state->_0C;
                                break;
                        }
                        break;
                    }
                    case 0xC: {
                        Unk8000EC58 entry;
                        memset(&entry, 0, sizeof(entry));
                        entry._04 = fn_80170C38(command);
                        entry._00 = action->_05;
                        entry._02 = 2;
                        command += sizeof(*data);
                        state->_0C += sizeof(*data);
                        if (*command == 0xA) {
                            command = fn_80170D68(command, &entry, state, FALSE, FALSE);
                        }
                        action->_24 = fn_80170AC0(state, &entry, action->_24);
                        break;
                    }
                    case 0xB:
                    default:
                        action->_24 = fn_801740E0(action, state, action->_24);
                        command = state->_00 + state->_0C;
                        break;
                }
                break;
            }
            case 4:
                command += sizeof(Unk8063F1E8);
                state->_0C += sizeof(Unk8063F1E8);
                done = TRUE;
                state->_14 &= ~0x3EBE;
                if (*command == 0x15) {
                    state->_10 |= 0x40;
                }
                break;
            case 2:
                done = TRUE;
                state->_14 &= ~0x1;
                state->_14 &= ~0x4000;
                command += sizeof(Unk8063F1E8);
                state->_0C += sizeof(Unk8063F1E8);
                state->_10 |= 0x10;
                break;
            case 0x17:
                state->_10 |= 0x22;
                command += sizeof(Unk8063F1E8);
                state->_0C += sizeof(Unk8063F1E8);
                done = TRUE;
                break;
        }
    }
    return turnStarted;
}

// TODO Name: reads the commands that follow the use of a move, up to the end of what the move does
void fn_80171A98(Unk80035CB0Sub *action, Unk80170EE8 *state) {
    u8 *command = state->_00 + state->_0C;
    Unk8000EC58 entry;
    memset(&entry, 0, sizeof(entry));

    if (fn_801708DC(action->_02) && *command == 0xC && command[sizeof(Unk8063F1E8_0C)] == 0xA) {
        state->_14 |= 0x400;
        state->_0C += sizeof(Unk8063F1E8_0C);
        command += sizeof(Unk8063F1E8_0C);
        const Unk8063F1E8_07 *message = (const Unk8063F1E8_07 *)command;
        action->_0A = message->textOffset;
        action->_10 = message->messageId;
        command += sizeof(*message);
        state->_0C += sizeof(*message);
        if (*command == 0xE && ((const Unk8063F1E8_0E *)command)->effect == 0xC) {
            entry._02 = 2;
            entry._04 = fn_80170C38(command);
            entry._00 = ((const Unk8063F1E8_0E *)command)->battler;
            state->_0C += sizeof(Unk8063F1E8_0E);
            command = fn_80170D68(command + sizeof(Unk8063F1E8_0E), &entry, state, FALSE, FALSE);
            action->_27 = fn_80170AC0(state, &entry, action->_27);
            memset(&entry, 0, sizeof(entry));
        }
        if (*command == 6) {
            action->_04 = 0x1;
            return;
        }
        if (*command == 0xE) {
            const Unk8063F1E8_0E *data = (const Unk8063F1E8_0E *)command;
            if (data->effect == 0xA) {
                if (data->_04 == 0x62) {
                    entry._04 = 0xA;
                    state->_0C += sizeof(*data);
                    command = fn_80170D68(command + sizeof(*data), &entry, state, FALSE, FALSE);
                    entry._00 = action->_05;
                    action->_27 = fn_80170AC0(state, &entry, action->_27);
                    memset(&entry, 0, sizeof(entry));
                    action->_04 = 0x2;
                } else {
                    command += sizeof(*data);
                    state->_0C += sizeof(*data);
                }
            } else {
                command += sizeof(*data);
                state->_0C += sizeof(*data);
            }
        }
    }

    BOOL done = FALSE;
    while (!done) {
        switch (*command) {
            case 0x14: {
                const Unk8063F1E8 *data = (const Unk8063F1E8 *)command;
                state->_14 |= 0x200;
                action->_2c[state->_21]._00 = state->_20 = data->battler;
                action->_2c[state->_21]._01 = 0x30;
                command += sizeof(*data);
                state->_0C += sizeof(*data);
                break;
            }
            case 7: {
                const Unk8063F1E8_07 *data = (const Unk8063F1E8_07 *)command;
                action->_07 = 2;
                action->_08 = data->textOffset;
                command += sizeof(*data);
                state->_0C += sizeof(*data);
                break;
            }
            case 0xC: {
                const Unk8063F1E8_0C *data = (const Unk8063F1E8_0C *)command;
                state->_14 |= 0x400;
                if (action->_02 == 0x1002) {
                    action->_02 = state->_18;
                    action->_06 = 0;
                }
                switch (data->target) {
                    case 0x300:
                        state->_0C += sizeof(*data);
                        fn_801727B0(&action->_2c[0], action, state);
                        if (state->_14 & 0x20000) {
                            done = TRUE;
                            state->_10 |= 0x2;
                        }
                        command = state->_00 + state->_0C;
                        break;
                    case 0x100:
                    case 0x200:
                        if (state->_14 & 0x80) {
                            state->_0C += sizeof(*data);
                            state->_14 |= 0x10;
                            s32 i = state->_21;
                            Unk8002267C *target;
                            do {
                                target = &action->_2c[i++];
                                target->_01 = 0x30;
                            } while (fn_801727B0(target, action, state) == 0);
                            command = state->_00 + state->_0C;
                            state->_14 &= ~0x10;
                        } else {
                            state->_0C += sizeof(*data);
                            state->_14 |= 0x10;
                            s32 i = state->_21;
                            while (fn_801727B0(&action->_2c[i++], action, state) == 0) {}
                            command = state->_00 + state->_0C;
                            state->_14 &= ~0x10;
                        }
                        break;
                    default:
                        if (data->_01 != 0) {
                            Unk8002267C *target = &action->_2c[0];
                            target->_00 = data->target;
                            state->_0C += sizeof(*data);
                            state->_14 |= 0x2000;
                            while (fn_801727B0(target, action, state) == 0) {
                                if (!(state->_14 & 0x8)) {
                                    state->_14 |= 0x8;
                                    state->_14 &= ~0x2000;
                                }
                                target->_08++;
                            }
                            state->_14 &= ~0x8;
                            command = state->_00 + state->_0C;
                        } else {
                            Unk8002267C *target = &action->_2c[0];
                            target->_00 = data->target;
                            state->_0C += sizeof(*data);
                            if (state->_14 & 0x80) {
                                target->_01 = 0x30;
                            }
                            if (state->_18 == MOVE_BRICK_BREAK) {
                                target->_34 = data->_05;
                            }
                            fn_801727B0(target, action, state);
                            if (state->_14 & 0x40) {
                                fn_801727B0(&action->_2c[1], action, state);
                            }
                            if (state->_14 & (0x4000 | 0x20000)) {
                                done = TRUE;
                                state->_10 |= 0x2;
                            }
                            command = state->_00 + state->_0C;
                        }
                        break;
                }
                break;
            }
            case 0xA: {
                const Unk8063F1E8_07 *data = (const Unk8063F1E8_07 *)command;
                if (state->_14 & 0x200) {
                    s32 messageId = data->messageId;
                    if (fn_80170B98(messageId, 0x10C)) {
                        command = fn_80170D68(command, &entry, state, FALSE, FALSE);
                        command = fn_80170D14(command, &entry, state);
                        entry._04 = 0x88;
                        entry._02 = 1;
                        action->_24 = fn_80170AC0(state, &entry, action->_24);
                        memset(&entry, 0, sizeof(entry));
                        fn_80174640(action, state, 0, NULL);
                        command = state->_00 + state->_0C;
                        if (*command == 0xF) {
                            command = fn_80170DB8(command, &entry, state);
                            action->_24 = fn_80170AC0(state, &entry, action->_24);
                            memset(&entry, 0, sizeof(entry));
                        }
                    } else if (fn_80170B98(messageId, 0x1C0)) {
                        action->_0A = data->textOffset;
                        action->_10 = data->messageId;
                        command += sizeof(*data);
                        state->_0C += sizeof(*data);
                    } else if (fn_80170B98(messageId, 0x3E2)) {
                        Unk8000EC58 messageEntry;
                        memset(&messageEntry, 0, sizeof(messageEntry));
                        messageEntry._00 = action->_05;
                        messageEntry._02 = 2;
                        messageEntry._04 = 0;
                        command = fn_80170D68(command, &messageEntry, state, FALSE, FALSE);
                        action->_24 = fn_80170AC0(state, &messageEntry, action->_24);
                    } else if (fn_80170B98(messageId, 0x258)) {
                        action->_18 = data->textOffset;
                        action->_1C = messageId;
                        command += sizeof(*data);
                        state->_0C += sizeof(*data);
                    } else {
                        if (fn_80170B98(messageId, 0xC) || fn_80170B98(messageId, 0x31C)) {
                            action->_18 = data->textOffset;
                            action->_1C = messageId;
                        } else {
                            if (action->_2c[state->_21]._00 == BATTLER_NONE) {
                                action->_2c[state->_21]._00 = data->battler;
                            }
                            if (action->_2c[state->_21]._1C == 0) {
                                action->_2c[state->_21]._1C = data->textOffset;
                                action->_2c[state->_21]._20 = messageId;
                            } else if (action->_2c[state->_21]._1E == 0) {
                                action->_2c[state->_21]._1E = data->textOffset;
                                action->_2c[state->_21]._24 = messageId;
                            } else {
                                command = fn_80170D68(command, &entry, state, FALSE, FALSE);
                                entry._02 = 2;
                                entry._00 = action->_2c[state->_21]._00;
                                action->_2c[state->_21]._0B = fn_80170AC0(state, &entry, action->_2c[state->_21]._0B);
                                break;
                            }
                        }
                        command += sizeof(*data);
                        state->_0C += sizeof(*data);
                    }
                } else {
                    if (state->_18 == MOVE_BEAT_UP) {
                        fn_8017620C(action, state);
                        state->_10 |= 0x2;
                        command = state->_00 + state->_0C;
                        break;
                    }
                    if ((state->_18 == MOVE_SLEEP_TALK || state->_18 == MOVE_SNORE) &&
                        fn_80170B98(data->messageId, 0x12B)) {
                        command = fn_80170D68(command, &entry, state, FALSE, FALSE);
                        entry._02 = 2;
                        entry._04 = 1;
                        entry._00 = ((const Unk8063F1E8_07 *)command)->battler;
                        action->_26 = fn_80170AC0(state, &entry, action->_26);
                        command += sizeof(Unk8063F1E8_07);
                        state->_0C += sizeof(Unk8063F1E8_07);
                        break;
                    }
                    s32 use = fn_80170B48(command, state, 0xC);
                    s32 end = fn_80170B48(command, state, 4);
                    if (use != 0 && use < end) {
                        s32 next = fn_80170B48(command, state, 0x1A);
                        if (next == 0 || next > use) {
                            if (action->_0A == 0) {
                                action->_0A = data->textOffset;
                                action->_10 = data->messageId;
                            } else if (action->_0C == 0) {
                                action->_0C = data->textOffset;
                                action->_14 = data->messageId;
                            }
                            command += sizeof(*data);
                            state->_0C += sizeof(*data);
                            break;
                        }
                    }
                    state->_14 |= 0x200;
                    if (state->_1C == data->battler && !(action->_2c[state->_21]._34 & 0x1)) {
                        action->_18 = data->textOffset;
                        action->_1C = data->messageId;
                    } else if (fn_80170B98(data->messageId, 0x478) || fn_80170B98(data->messageId, 0x1C0)) {
                        action->_0A = data->textOffset;
                        // The original stores the offset of the text here, not the number of the message
                        action->_10 = data->textOffset;
                    } else {
                        action->_2c[state->_21]._00 = data->battler;
                        action->_2c[state->_21]._01 = 0x30;
                        if (action->_2c[state->_21]._1C == 0) {
                            action->_2c[state->_21]._1C = data->textOffset;
                            action->_2c[state->_21]._20 = data->messageId;
                        } else if (action->_2c[state->_21]._1E == 0) {
                            action->_2c[state->_21]._1E = data->textOffset;
                            action->_2c[state->_21]._24 = data->messageId;
                        }
                    }
                    command += sizeof(*data);
                    state->_0C += sizeof(*data);
                }
                break;
            }
            case 0xE: {
                const Unk8063F1E8_0E *data = (const Unk8063F1E8_0E *)command;
                switch (data->effect) {
                    case 0x19:
                        entry._04 = data->effect;
                        state->_0C += sizeof(*data);
                        command = fn_80170D14(command + sizeof(*data), &entry, state);
                        command = fn_80170D68(command, &entry, state, FALSE, FALSE);
                        action->_24 = fn_80170AC0(state, &entry, action->_24);
                        memset(&entry, 0, sizeof(entry));
                        break;
                    case 0xC:
                        entry._00 = data->battler;
                        entry._04 = 0x68;
                        entry._02 = 2;
                        state->_0C += sizeof(*data);
                        command = fn_80170D68(command + sizeof(*data), &entry, state, FALSE, FALSE);
                        action->_2c[state->_21]._0B = fn_80170AC0(state, &entry, action->_2c[state->_21]._0B);
                        action->_2c[state->_21]._01 = 0x30;
                        memset(&entry, 0, sizeof(entry));
                        action->_02 = 0x1002;
                        action->_06 = 2;
                        break;
                    case 0xA:
                        action->_24 = fn_801747A8(action, state, action->_24, NULL);
                        command = state->_00 + state->_0C;
                        break;
                    default:
                        action->_24 = fn_801740E0(action, state, action->_24);
                        command = state->_00 + state->_0C;
                        break;
                }
                break;
            }
            case 0x19:
                done = TRUE;
                state->_14 |= 0x20000;
                state->_10 |= 0x2;
                break;
            case 0x12:
                if (fn_80170B98(((const Unk8063F1E8_07 *)(command + sizeof(Unk8063F1E8_11)))->messageId, 0x27B)) {
                    command = fn_80170CC4(command, &entry, state);
                    entry._04 = 0xE;
                    command = fn_80170D68(command, &entry, state, FALSE, FALSE);
                    action->_2c[state->_21]._0B = fn_80170AC0(state, &entry, action->_2c[state->_21]._0B);
                    action->_2c[state->_21]._01 = 0x30;
                    memset(&entry, 0, sizeof(entry));
                    action->_02 = 0x1002;
                    action->_06 = 2;
                } else {
                    command += sizeof(Unk8063F1E8_11);
                    state->_0C += sizeof(Unk8063F1E8_11);
                }
                break;
            case 0xF:
                command = fn_80170DB8(command, &entry, state);
                action->_24 = fn_80170AC0(state, &entry, action->_24);
                memset(&entry, 0, sizeof(entry));
                break;
            case 0x1A:
                state->_21++;
                command += sizeof(Unk8063F1E8);
                state->_0C += sizeof(Unk8063F1E8);
                break;
            case 6: done = TRUE; break;
            case 0x17:
                command += sizeof(Unk8063F1E8);
                state->_10 |= 0x22;
                done = TRUE;
                break;
        }
    }
}

// TODO Name: reads the commands about one target of the action. Returns 0 at the end of what the action does to this
// target, 1 at the end of the action.
s32 fn_801727B0(Unk8002267C *target, Unk80035CB0Sub *action, Unk80170EE8 *state) {
    u8 *command = state->_00 + state->_0C;
    s32 done = 0;
    BOOL battlerRead = FALSE;
    Unk8000EC58 entry;
    while (done == 0) {
        if (state->_0C == state->_08 && (state->_18 == MOVE_BATON_PASS || state->_18 == MOVE_HEALING_WISH ||
                                         state->_18 == MOVE_U_TURN || state->_18 == MOVE_LUNAR_DANCE)) {
            state->_14 |= 0x4000;
            if (state->_18 == MOVE_U_TURN) {
                action->_04 = 0x1;
            }
            return 0;
        }
        switch (*command) {
            case 0x18:
                if (state->_18 == MOVE_U_TURN) {
                    action->_04 = 0x1;
                }
                done = 1;
                state->_14 |= 0x4000;
                break;
            case 0x19:
                done = 1;
                state->_14 |= 0x20000;
                break;
            case 7:
                if (state->_18 == MOVE_U_TURN) {
                    done = 1;
                    state->_14 |= 0x4000 | 0x40000;
                } else {
                    command += sizeof(Unk8063F1E8_07);
                    state->_0C += sizeof(Unk8063F1E8_07);
                }
                break;
            case 0x14: {
                const Unk8063F1E8 *data = (const Unk8063F1E8 *)command;
                battlerRead = TRUE;
                if (target->_00 == BATTLER_NONE) {
                    target->_00 = data->battler;
                    target->_01 = 0x30;
                    command += sizeof(*data);
                    state->_0C += sizeof(*data);
                    if (*command == 0xA) {
                        const Unk8063F1E8_07 *message = (const Unk8063F1E8_07 *)command;
                        s32 messageId = message->messageId;
                        if (fn_80170B98(messageId, 0x12) || fn_80170B98(messageId, 0x15) ||
                            fn_80170B98(messageId, 0x18) || fn_80170B98(messageId, 0x1B) ||
                            fn_80170B98(messageId, 0xF)) {
                            target->_1C = message->textOffset;
                            target->_20 = messageId;
                            command += sizeof(*message);
                            state->_0C += sizeof(*message);
                        }
                    }
                } else if (target->_00 != data->battler) {
                    done = 1;
                } else if (action->_02 == MOVE_BRICK_BREAK || action->_02 == MOVE_DEFOG) {
                    target->_01 = 0x30;
                    command += sizeof(*data);
                    state->_0C += sizeof(*data);
                    if (*command == 0xA) {
                        memset(&entry, 0, sizeof(entry));
                        entry._00 = target->_00;
                        command = fn_80170D68(command, &entry, state, FALSE, FALSE);
                        target->_0B = fn_80170AC0(state, &entry, target->_0B);
                    }
                } else if (target->_34 & 0x1) {
                    target->_01 = 0x30;
                    command += sizeof(*data);
                    state->_0C += sizeof(*data);
                    const Unk8063F1E8_07 *message = (const Unk8063F1E8_07 *)command;
                    target->_1E = message->textOffset;
                    target->_24 = message->messageId;
                    command += sizeof(*message);
                    state->_0C += sizeof(*message);
                } else {
                    command += sizeof(*data);
                    state->_0C += sizeof(*data);
                }
                break;
            }
            case 0x11: {
                const Unk8063F1E8_11 *data = (const Unk8063F1E8_11 *)command;
                if (state->_14 & 0x8) {
                    if (target->_00 != data->battler) {
                        memset(&entry, 0, sizeof(entry));
                        command = fn_80170D14(command, &entry, state);
                        entry._04 = 0x88;
                        if (*command == 0xA) {
                            command = fn_80170D68(command, &entry, state, FALSE, FALSE);
                        }
                        if (state->_14 & 0x1000) {
                            target->_0B = fn_80170AC0(state, &entry, target->_0B);
                        } else {
                            target->_18[target->_08] = fn_80170AC0(state, &entry, target->_18[target->_08]);
                        }
                    } else {
                        u16 hp;
                        if (data->curHP < data->damage) {
                            hp = 0;
                        } else {
                            hp = data->curHP - data->damage;
                        }
                        target->_0C[target->_08 - 1] = hp;
                        u16 *previousHP = target->_08 > 1 ? &target->_0C[target->_08 - 2] : &target->_04;
                        if (*previousHP == 0) {
                            *previousHP = data->curHP;
                            target->_06 = data->maxHP;
                        }
                        state->_14 |= 0x800;
                        command += sizeof(*data);
                        state->_0C += sizeof(*data);
                    }
                } else if (action->_02 == MOVE_PAIN_SPLIT) {
                    target->_00 = data->battler;
                    command = fn_80170DF8(command, target, state, 0);
                    state->_14 |= 0x800;
                    if (state->_14 & 0x40) {
                        state->_14 &= ~0x40;
                    } else {
                        state->_14 |= 0x40;
                        if (*command == 0x11 || *command == 0x12) {
                            done = 1;
                        }
                    }
                } else {
                    if (target->_00 == BATTLER_NONE) {
                        target->_00 = data->battler;
                    }
                    if (target->_00 == data->battler && !(state->_14 & 0x800)) {
                        command = fn_80170DF8(command, target, state, 0);
                        state->_14 |= 0x800;
                    } else if (state->_1C == data->battler) {
                        memset(&entry, 0, sizeof(entry));
                        entry._04 = 0x88;
                        command = fn_80170D14(command, &entry, state);
                        command = fn_80170D68(command, &entry, state, FALSE, FALSE);
                        if ((state->_14 & 0x2008) && !(state->_14 & 0x1000)) {
                            target->_18[target->_08] = fn_80170AC0(state, &entry, target->_18[target->_08]);
                        } else {
                            target->_0B = fn_80170AC0(state, &entry, target->_0B);
                        }
                    } else if (state->_14 & 0x10) {
                        done = 1;
                    } else {
                        memset(&entry, 0, sizeof(entry));
                        entry._04 = 0x88;
                        command = fn_80170D14(command, &entry, state);
                        target->_0B = fn_80170AC0(state, &entry, target->_0B);
                    }
                }
                break;
            }
            case 0x12:
                if (state->_14 & 0x80) {
                    command = fn_80170E98(command, target, state);
                    if (action->_02 == MOVE_PAIN_SPLIT) {
                        if (state->_14 & 0x40) {
                            state->_14 &= ~0x40;
                        } else {
                            state->_14 |= 0x40;
                            if (*command == 0x11 || *command == 0x12) {
                                done = 1;
                            }
                            break;
                        }
                    }
                    memset(&entry, 0, sizeof(entry));
                    entry._00 = target->_00;
                    command = fn_80170D68(command, &entry, state, FALSE, FALSE);
                    target->_0B = fn_80170AC0(state, &entry, target->_0B);
                } else {
                    memset(&entry, 0, sizeof(entry));
                    command = fn_80170CC4(command, &entry, state);
                    entry._04 = 0xE;
                    command = fn_80170D68(command, &entry, state, FALSE, FALSE);
                    if ((state->_14 & 0x2008) && !(state->_14 & 0x1000)) {
                        target->_18[target->_08] = fn_80170AC0(state, &entry, target->_18[target->_08]);
                    } else {
                        target->_0B = fn_80170AC0(state, &entry, target->_0B);
                    }
                }
                break;
            case 0xA: {
                const Unk8063F1E8_07 *data = (const Unk8063F1E8_07 *)command;
                s32 messageId = data->messageId;
                u8 effectiveness = 0;
                if (messageId == 0x30C) {
                    effectiveness = 1;
                } else if (messageId == 0x30B) {
                    effectiveness = 3;
                } else if (messageId == 0x306) {
                    effectiveness = 2;
                } else if (messageId == 0x307) {
                    effectiveness = 4;
                }
                if (effectiveness != 0) {
                    if (effectiveness == 2 && (state->_14 & 0x2008) && !(state->_14 & 0x1000)) {
                        target->_14[target->_08] = effectiveness;
                    } else if (target->_09 == 0) {
                        target->_09 = effectiveness;
                    } else {
                        target->_0A = effectiveness;
                    }
                    command += sizeof(*data);
                    state->_0C += sizeof(*data);
                } else if (fn_80170B98(messageId, 0x1E1)) {
                    done = 1;
                } else if (messageId == 0x31F || messageId == 0x327 || messageId == 0x32A) {
                    memset(&entry, 0, sizeof(entry));
                    command = fn_80170D68(command, &entry, state, FALSE, FALSE);
                    entry._00 = BATTLER_NONE;
                    target->_0B = fn_80170AC0(state, &entry, target->_0B);
                } else if (fn_80170B98(messageId, 0x162) || fn_80170B98(messageId, 0x41B)) {
                    memset(&entry, 0, sizeof(entry));
                    if (target->_00 == BATTLER_NONE) {
                        target->_00 = data->battler;
                    }
                    command = fn_80170D68(command, &entry, state, FALSE, TRUE);
                    if ((state->_14 & 0x2008) && !(state->_14 & 0x1000)) {
                        target->_18[target->_08] = fn_80170AC0(state, &entry, target->_18[target->_08]);
                    } else {
                        target->_0B = fn_80170AC0(state, &entry, target->_0B);
                    }
                } else if (fn_80170B98(messageId, 0x23E)) {
                    if (target->_34 & 0x1) {
                        done = 1;
                    } else {
                        Unk8000EC58 messageEntry;
                        memset(&messageEntry, 0, sizeof(messageEntry));
                        messageEntry._00 = action->_05;
                        messageEntry._02 = 2;
                        messageEntry._04 = 0;
                        command = fn_80170D68(command, &messageEntry, state, FALSE, FALSE);
                        target->_0B = fn_80170AC0(state, &messageEntry, target->_0B);
                    }
                } else if (fn_80170B98(messageId, 0x72) || fn_80170B98(messageId, 0x12E)) {
                    memset(&entry, 0, sizeof(entry));
                    command = fn_80170D68(command, &entry, state, FALSE, FALSE);
                    entry._00 = target->_00;
                    if (fn_80170B98(messageId, 0x72)) {
                        entry._04 = 0x8B;
                    } else {
                        entry._04 = 0x8A;
                    }
                    if ((state->_14 & 0x2008) && !(state->_14 & 0x1000)) {
                        target->_18[target->_08] = fn_80170AC0(state, &entry, target->_18[target->_08]);
                    } else {
                        target->_0B = fn_80170AC0(state, &entry, target->_0B);
                    }
                } else if (fn_80170B98(messageId, 0x187)) {
                    memset(&entry, 0, sizeof(entry));
                    command = fn_80170D68(command, &entry, state, FALSE, FALSE);
                    command = fn_80170D14(command, &entry, state);
                    entry._04 = 0x88;
                    target->_0B = fn_80170AC0(state, &entry, target->_0B);
                } else if (fn_80170958(action->_02) && fn_80170B98(messageId, 0x41E)) {
                    memset(&entry, 0, sizeof(entry));
                    entry._00 = action->_05;
                    entry._02 = 2;
                    entry._04 = 0;
                    command = fn_80170D68(command, &entry, state, FALSE, FALSE);
                    if ((state->_14 & 0x2008) && !(state->_14 & 0x1000)) {
                        target->_18[target->_08] = fn_80170AC0(state, &entry, target->_18[target->_08]);
                    } else {
                        target->_0B = fn_80170AC0(state, &entry, target->_0B);
                    }
                } else {
                    memset(&entry, 0, sizeof(entry));
                    entry._02 = 3;
                    entry._04 = 0;
                    command = fn_80170D68(command, &entry, state, FALSE, TRUE);
                    if ((state->_14 & 0x2008) && !(state->_14 & 0x1000)) {
                        target->_18[target->_08] = fn_80170AC0(state, &entry, target->_18[target->_08]);
                    } else {
                        target->_0B = fn_80170AC0(state, &entry, target->_0B);
                    }
                }
                break;
            }
            case 0x1A:
                done = 1;
                command += sizeof(Unk8063F1E8);
                state->_0C += sizeof(Unk8063F1E8);
                break;
            case 0xE: {
                const Unk8063F1E8_0E *data = (const Unk8063F1E8_0E *)command;
                if ((state->_14 & 0x10) && (state->_14 & 0x80) && target->_00 == BATTLER_NONE) {
                    target->_00 = data->battler;
                }
                switch (data->effect) {
                    case 0xA:
                        if (!(state->_14 & 0x800) && !(state->_14 & 0x80) && (!(state->_14 & 0x10) || !battlerRead)) {
                            target->_36 = fn_801747A8(action, state, target->_36, NULL);
                        } else if ((state->_14 & 0x2008) && !(state->_14 & 0x1000)) {
                            target->_18[target->_08] = fn_801747A8(action, state, target->_18[target->_08], NULL);
                        } else {
                            target->_0B = fn_801747A8(action, state, target->_0B, NULL);
                        }
                        command = state->_00 + state->_0C;
                        break;
                    case 0xC:
                    case 0xD: {
                        memset(&entry, 0, sizeof(entry));
                        entry._00 = data->battler;
                        entry._04 = fn_80170C38(command);
                        entry._02 = 2;
                        command += sizeof(*data);
                        state->_0C += sizeof(*data);
                        s32 messageId = ((const Unk8063F1E8_07 *)command)->messageId;
                        if (fn_80170B98(messageId, 0x1C1) || fn_80170B98(messageId, 0x445)) {
                            entry._04 = 0x66;
                        }
                        command = fn_80170D68(command, &entry, state, FALSE, FALSE);
                        if ((state->_14 & 0x2008) && !(state->_14 & 0x1000)) {
                            target->_18[target->_08] = fn_80170AC0(state, &entry, target->_18[target->_08]);
                        } else {
                            target->_0B = fn_80170AC0(state, &entry, target->_0B);
                        }
                        while (*command == 0xA) {
                            if (!fn_80170BF0(((const Unk8063F1E8_07 *)command)->messageId)) {
                                break;
                            }
                            entry._04 = 0;
                            command = fn_80170D68(command, &entry, state, FALSE, FALSE);
                            if ((state->_14 & 0x2008) && !(state->_14 & 0x1000)) {
                                target->_18[target->_08] = fn_80170AC0(state, &entry, target->_18[target->_08]);
                            } else {
                                target->_0B = fn_80170AC0(state, &entry, target->_0B);
                            }
                        }
                        break;
                    }
                    case 0x1D:
                        if ((state->_14 & 0x2008) && !(state->_14 & 0x1000)) {
                            target->_18[target->_08] = fn_80174688(action, state, target->_18[target->_08], NULL);
                        } else {
                            target->_0B = fn_80174688(action, state, target->_0B, NULL);
                        }
                        command = state->_00 + state->_0C;
                        break;
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                    case 5:
                    case 6:
                    case 7:
                        memset(&entry, 0, sizeof(entry));
                        entry._04 = data->effect;
                        entry._00 = data->battler;
                        entry._02 = 2;
                        state->_0C += sizeof(*data);
                        command = fn_80170D68(command + sizeof(*data), &entry, state, FALSE, FALSE);
                        if ((state->_14 & 0x2008) && !(state->_14 & 0x1000)) {
                            target->_18[target->_08] = fn_80170AC0(state, &entry, target->_18[target->_08]);
                        } else {
                            target->_0B = fn_80170AC0(state, &entry, target->_0B);
                        }
                        break;
                    case 0x1A:
                        memset(&entry, 0, sizeof(entry));
                        entry._04 = 0x1A;
                        entry._00 = data->battler;
                        entry._02 = 2;
                        // Skips the command after this one too
                        state->_0C += 2 * sizeof(*data);
                        command = fn_80170D68(command + 2 * sizeof(*data), &entry, state, FALSE, FALSE);
                        if ((state->_14 & 0x2008) && !(state->_14 & 0x1000)) {
                            target->_18[target->_08] = fn_80170AC0(state, &entry, target->_18[target->_08]);
                        } else {
                            target->_0B = fn_80170AC0(state, &entry, target->_0B);
                        }
                        break;
                    case 0xE:
                        command += sizeof(*data);
                        state->_0C += sizeof(*data);
                        break;
                    case 0x12:
                    case 0x13:
                    case 0x14:
                    case 0x15:
                    case 0x16:
                        memset(&entry, 0, sizeof(entry));
                        entry._04 = data->effect;
                        entry._00 = BATTLER_NONE;
                        command += sizeof(*data);
                        state->_0C += sizeof(*data);
                        if (*command == 0xA) {
                            command = fn_80170D68(command, &entry, state, FALSE, FALSE);
                        }
                        target->_0B = fn_80170AC0(state, &entry, target->_0B);
                        break;
                    case 0xF:
                    case 0x10:
                        command += sizeof(*data);
                        state->_0C += sizeof(*data);
                        break;
                    default:
                        command += sizeof(*data);
                        state->_0C += sizeof(*data);
                        break;
                }
                break;
            }
            case 0x16: {
                const Unk8063F1E8_16 *data = (const Unk8063F1E8_16 *)command;
                memset(&entry, 0, sizeof(entry));
                entry._04 = 0x8E;
                entry._00 = data->battler;
                entry._02 = 2;
                entry._03 = data->form;
                state->_0C += sizeof(*data);
                command = fn_80170D68(command + sizeof(*data), &entry, state, FALSE, FALSE);
                if ((state->_14 & 0x2008) && !(state->_14 & 0x1000)) {
                    target->_18[target->_08] = fn_80170AC0(state, &entry, target->_18[target->_08]);
                } else {
                    target->_0B = fn_80170AC0(state, &entry, target->_0B);
                }
                break;
            }
            case 0xF: {
                memset(&entry, 0, sizeof(entry));
                entry._00 = ((const Unk8063F1E8 *)command)->battler;
                entry._04 = 0x64;
                entry._02 = 2;
                command += sizeof(Unk8063F1E8);
                state->_0C += sizeof(Unk8063F1E8);
                const Unk8063F1E8_07 *message = (const Unk8063F1E8_07 *)command;
                entry._06 = message->textOffset;
                entry._0c[0] = message->messageId;
                command += sizeof(*message);
                state->_0C += sizeof(*message);
                target->_0B = fn_80170AC0(state, &entry, target->_0B);
                break;
            }
            case 0xC: {
                const Unk8063F1E8_0C *data = (const Unk8063F1E8_0C *)command;
                if (data->_01 != 0) {
                    if (data->_01 == 1) {
                        state->_14 |= 0x1000;
                    }
                    done = 1;
                    command += sizeof(*data);
                    state->_0C += sizeof(*data);
                } else if ((target->_34 & 0x1) || action->_02 == MOVE_U_TURN || (state->_14 & 0x40000)) {
                    command += sizeof(*data);
                    state->_0C += sizeof(*data);
                } else if (state->_18 == MOVE_THIEF || state->_18 == MOVE_COVET) {
                    state->_0C += sizeof(*data);
                    memset(&entry, 0, sizeof(entry));
                    command = fn_80170D68(command + sizeof(*data), &entry, state, FALSE, FALSE);
                    entry._00 = action->_05;
                    entry._02 = 0;
                    entry._04 = 0xA;
                    target->_0B = fn_80170AC0(state, &entry, target->_0B);
                } else {
                    command += sizeof(*data);
                    state->_0C += sizeof(*data);
                }
                break;
            }
            case 6:
                done = 2;
                state->_10 |= 0x2;
                break;
            case 0x17:
                done = 2;
                state->_10 |= 0x20;
                break;
        }
    }
    state->_14 &= ~0x800;
    return done - 1;
}

// TODO Name: reads the messages about an attacker that does not use its move
void fn_80173ACC(Unk80035CB0Sub *action, Unk80170EE8 *state) {
    u8 *command = state->_00 + state->_0C;
    BOOL done = FALSE;
    while (!done) {
        Unk8000EC58 entry;
        memset(&entry, 0, sizeof(entry));
        entry._02 = 2;
        entry._00 = state->_1C;
        entry._04 = 0;
        if (*command == 4 || *command != 0xA) {
            break;
        }
        s32 messageId = ((const Unk8063F1E8_07 *)command)->messageId;
        command = fn_80170D68(command, &entry, state, FALSE, FALSE);
        if (*command == 0xE) {
            const Unk8063F1E8_0E *data = (const Unk8063F1E8_0E *)command;
            switch (data->effect) {
                case 7:
                    entry._04 = 7;
                    command += sizeof(*data);
                    state->_0C += sizeof(*data);
                    action->_24 = fn_80170AC0(state, &entry, action->_24);
                    if (*command == 0xA && ((const Unk8063F1E8_07 *)command)->messageId == 0xAC) {
                        entry._00 = state->_1C;
                        entry._04 = 0;
                        command = fn_80170D68(command, &entry, state, FALSE, FALSE);
                        action->_24 = fn_80170AC0(state, &entry, action->_24);
                        done = TRUE;
                    }
                    break;
                case 6:
                    entry._04 = 6;
                    command += sizeof(*data);
                    state->_0C += sizeof(*data);
                    action->_24 = fn_80170AC0(state, &entry, action->_24);
                    if (*command == 0xA && ((const Unk8063F1E8_07 *)command)->messageId == 0x31D) {
                        command = fn_80170D68(command, &entry, state, FALSE, FALSE);
                        command = fn_80170D14(command, &entry, state);
                        entry._04 = 0x88;
                        entry._02 = 3;
                        action->_24 = fn_80170AC0(state, &entry, action->_24);
                        fn_80174640(action, state, 0, NULL);
                        command = state->_00 + state->_0C;
                        if (*command == 0xF) {
                            command = fn_80170DB8(command, &entry, state);
                            action->_24 = fn_80170AC0(state, &entry, action->_24);
                        }
                        done = TRUE;
                    }
                    break;
                case 0xC:
                    action->_24 = fn_80170AC0(state, &entry, action->_24);
                    done = TRUE;
                    break;
                default:
                    entry._04 = data->effect;
                    command += sizeof(*data);
                    state->_0C += sizeof(*data);
                    action->_24 = fn_80170AC0(state, &entry, action->_24);
                    break;
            }
        } else {
            if (fn_80170B98(messageId, 0x12E) || fn_80170B98(messageId, 0x131)) {
                entry._04 = 0x8A;
            } else if (fn_80170B98(messageId, 0x72)) {
                entry._04 = 0x8B;
            }
            action->_24 = fn_80170AC0(state, &entry, action->_24);
        }
        if (messageId == 0x340 || messageId == 0x168 || messageId == 0xB5 || messageId == 0x261 || messageId == 0x265 ||
            messageId == 0x268 || messageId == 0x3E9 || messageId == 0x421 || messageId == 0x82 || messageId == 0xAC ||
            messageId == 0x6F) {
            done = TRUE;
        }
    }
}

// TODO Name: reads the messages about an attacker before it uses its move
void fn_80173E24(Unk80035CB0Sub *action, Unk80170EE8 *state) {
    u8 *command;
    do {
        Unk8000EC58 entry;
        memset(&entry, 0, sizeof(entry));
        entry._02 = 2;
        command = state->_00 + state->_0C;
        s32 messageId = ((const Unk8063F1E8_07 *)command)->messageId;
        command = fn_80170D68(command, &entry, state, FALSE, FALSE);
        entry._00 = state->_1C;
        s32 kind; // The original does not set it for the other messages
        if (fn_80170B98(messageId, 0x12E)) {
            kind = 1;
        } else if (fn_80170B98(messageId, 0x72)) {
            kind = 2;
        } else if (fn_80170B98(messageId, 0x75)) {
            kind = 3;
        } else if (fn_80170B98(messageId, 0xA5)) {
            kind = 4;
        } else if (fn_80170B98(messageId, 0x96)) {
            kind = 5;
        } else if (fn_80170B98(messageId, 0x99)) {
            kind = 6;
        } else if (fn_80170B98(messageId, 0x14C)) {
            kind = 7;
        } else if (fn_80170B98(messageId, 0x14F)) {
            kind = 8;
        } else if (fn_80170B98(messageId, 0x131)) {
            kind = 9;
        }
        switch (kind) {
            case 1:
            case 9: entry._04 = 0x8A; break;
            case 2:
            case 3: entry._04 = 0x8B; break;
            case 4:
                entry._04 = 7;
                command += sizeof(Unk8063F1E8_0E);
                state->_0C += sizeof(Unk8063F1E8_0E);
                break;
            case 5:
                entry._04 = 6;
                command += sizeof(Unk8063F1E8_0E);
                state->_0C += sizeof(Unk8063F1E8_0E);
                break;
            case 6:
            case 7:
            case 8:
                if (kind == 6) {
                    entry._04 = 0;
                } else {
                    entry._04 = 0x94;
                }
                if (kind == 7) {
                    action->_04 = 0x1;
                }
                if (kind == 8) {
                    if (*command == 0xA) {
                        action->_18 = ((const Unk8063F1E8_07 *)command)->textOffset;
                        action->_1C = messageId;
                        command += sizeof(Unk8063F1E8_07);
                        state->_0C += sizeof(Unk8063F1E8_07);
                        action->_04 = 0x3;
                        entry._04 = 0;
                        action->_02 = 0x1002;
                        state->_14 |= 0x200;
                    } else {
                        action->_04 = 0x2;
                    }
                }
                break;
        }
        if (action->_26 == ENTRY_NONE) {
            action->_26 = fn_801709B4(state, &entry, FALSE);
        } else {
            fn_801709B4(state, &entry, TRUE);
        }
    } while (*command == 0xA);
}

// TODO Name: adds the effects and messages of the next commands to the list that starts at index. Returns the index of
// the first entry of the list.
u8 fn_801740E0(Unk80035CB0Sub *action, Unk80170EE8 *state, u8 index) {
    // Whether the entry already has an effect, whose message comes next
    s32 effectRead = 0;
    s32 done = 0;
    Unk8000EC58 entry;
    memset(&entry, 0, sizeof(entry));
    entry._02 = 2;
    u8 *command = state->_00 + state->_0C;
    if (*command == 0xA) {
        s32 messageId = ((const Unk8063F1E8_07 *)command)->messageId;
        if (fn_80170B98(messageId, 0x3EE) || fn_80170B98(messageId, 0x3ED)) {
            BOOL entryRead = FALSE;
            entry._04 = 0x99;
            while (!entryRead) {
                switch (*command) {
                    case 0xA: {
                        const Unk8063F1E8_07 *data = (const Unk8063F1E8_07 *)command;
                        if (entry._06 == 0) {
                            entry._06 = data->textOffset;
                            entry._0c[0] = data->messageId;
                        } else if (entry._08 == 0) {
                            entry._08 = data->textOffset;
                            entry._0c[1] = data->messageId;
                            entry._00 = state->_22;
                            entryRead = TRUE;
                        }
                        command += sizeof(*data);
                        state->_0C += sizeof(*data);
                        break;
                    }
                    case 0xE:
                        command += sizeof(Unk8063F1E8_0E);
                        state->_0C += sizeof(Unk8063F1E8_0E);
                        break;
                    case 0x12: command = fn_80170CC4(command, &entry, state); break;
                }
            }
            index = fn_80170AC0(state, &entry, index);
            memset(&entry, 0, sizeof(entry));
            entry._02 = 2;
        }
    }
    while (done == 0) {
        if (state->_08 == state->_0C) {
            break;
        }
        switch (*command) {
            case 0xA:
                if (effectRead == 1) {
                    command = fn_80170D68(command, &entry, state, FALSE, FALSE);
                    effectRead = 0;
                } else {
                    if (fn_80170B98(((const Unk8063F1E8_07 *)command)->messageId, 0x4D6)) {
                        entry._04 = 0x98;
                    } else {
                        entry._04 = 0;
                    }
                    command = fn_80170D68(command, &entry, state, FALSE, TRUE);
                }
                done = 1;
                break;
            case 0xE: {
                const Unk8063F1E8_0E *data = (const Unk8063F1E8_0E *)command;
                u8 effect = data->effect;
                effectRead = 1;
                if (effect >= 0x12 && effect <= 0x16) {
                    entry._04 = effect;
                    entry._00 = BATTLER_NONE;
                    command += sizeof(*data);
                    state->_0C += sizeof(*data);
                } else if (effect == 0x1D) {
                    index = fn_80174688(action, state, index, NULL);
                    command = state->_00 + state->_0C;
                    effectRead = 0;
                } else if (effect == 0xA) {
                    index = fn_801747A8(action, state, index, NULL);
                    command = state->_00 + state->_0C;
                    effectRead = 0;
                } else if (effect == 0xC || effect == 0xD) {
                    entry._04 = fn_80170C38(command);
                    entry._00 = data->battler;
                    command += sizeof(*data);
                    state->_0C += sizeof(*data);
                } else if (effect == 0xF || effect == 0x10) {
                    effectRead = 0;
                    command += sizeof(*data);
                    state->_0C += sizeof(*data);
                } else if (effect == 5 || effect == 6) {
                    memset(&entry, 0, sizeof(entry));
                    entry._04 = effect;
                    entry._00 = data->battler;
                    entry._02 = 2;
                    command += sizeof(*data);
                    state->_0C += sizeof(*data);
                } else {
                    effectRead = 0;
                    command += sizeof(*data);
                    state->_0C += sizeof(*data);
                }
                break;
            }
            case 0x16: {
                const Unk8063F1E8_16 *data = (const Unk8063F1E8_16 *)command;
                effectRead = 1;
                entry._04 = 0x8E;
                entry._00 = data->battler;
                entry._02 = 2;
                entry._03 = data->form;
                command += sizeof(*data);
                state->_0C += sizeof(*data);
                break;
            }
            case 1: done = 2; break;
            case 4:
                if (state->_14 & 0x2) {
                    done = 2;
                }
                break;
            case 6:
                if (state->_14 & 0x4) {
                    done = 2;
                }
                break;
            case 0x17: done = 2; break;
            default:   done = 2; break;
        }
        if (done == 1) {
            index = fn_80170AC0(state, &entry, index);
            memset(&entry, 0, sizeof(entry));
            entry._02 = 2;
            done = 0;
        }
    }
    return index;
}

// TODO Name: reads the commands 0x10 of Focus Punch at the start of a turn. The original does not move past a command
// 0x10 of another move.
void fn_80174530(Unk80035CB0Sub *action, Unk80170EE8 *state) {
    s32 done = 0;
    Unk8000EC58 entry;
    memset(&entry, 0, sizeof(entry));
    entry._02 = 2;
    u8 *command = state->_00 + state->_0C;
    while (done == 0) {
        switch (*command) {
            case 0x10: {
                const Unk8063F1E8_10 *data = (const Unk8063F1E8_10 *)command;
                if (data->move == MOVE_FOCUS_PUNCH) {
                    entry._04 = 0x8F;
                    entry._00 = data->attacker;
                    entry._02 = 2;
                    state->_0C += sizeof(*data);
                    command = fn_80170D68(command + sizeof(*data), &entry, state, FALSE, FALSE);
                    if (action->_26 == ENTRY_NONE) {
                        action->_26 = fn_801709B4(state, &entry, FALSE);
                    } else {
                        fn_801709B4(state, &entry, TRUE);
                    }
                }
                break;
            }
            case 3:  done = 2; break;
            default: done = 2; break;
        }
    }
}

// TODO Name: calls fn_801747A8 when the next command is the effect 0xA
u8 fn_80174640(Unk80035CB0Sub *action, Unk80170EE8 *state, u8 index, s32 *count) {
    u8 *command = state->_00 + state->_0C;
    if (*command == 0xE && ((const Unk8063F1E8_0E *)command)->effect == 0xA) {
        index = fn_801747A8(action, state, index, count);
    }
    return index;
}

// TODO Name: adds the effect 0x1D and its message to the list that starts at index
u8 fn_80174688(Unk80035CB0Sub *action, Unk80170EE8 *state, u8 index, s32 *count) {
    u8 *command = state->_00 + state->_0C;
    Unk8000EC58 entry;
    memset(&entry, 0, sizeof(entry));
    entry._02 = 2;
    const Unk8063F1E8_0E *data = (const Unk8063F1E8_0E *)command;
    switch (data->_04) {
        case 5:  entry._04 = 0x8A; break;
        case 8:  entry._04 = 0x8B; break;
        default: entry._04 = 0x89; break;
    }
    entry._00 = data->battler;
    state->_0C += sizeof(*data);
    fn_80170D68(command + sizeof(*data), &entry, state, FALSE, FALSE);
    if (index == ENTRY_NONE) {
        index = fn_801709B4(state, &entry, FALSE);
    } else {
        fn_801709B4(state, &entry, TRUE);
    }
    if (count != NULL) {
        *count += *count + 1;
    }
    return index;
}

// TODO Name: adds the effect 0xA and its message to the list that starts at index. Returns the index of the first entry
// of the list.
u8 fn_801747A8(Unk80035CB0Sub *action, Unk80170EE8 *state, u8 index, s32 *count) {
    u8 *command = state->_00 + state->_0C;
    Unk8000EC58 entry;
    memset(&entry, 0, sizeof(entry));
    entry._02 = 2;
    entry._04 = 0xA;
    const Unk8063F1E8_0E *data = (const Unk8063F1E8_0E *)command;
    entry._00 = data->battler;
    u16 kind = data->_04;
    state->_0C += sizeof(*data);
    switch (kind) {
        case 0x1:
        case 0xC:
        case 0x2A:
            command = fn_80170CC4(command + sizeof(*data), &entry, state);
            entry._04 = 0xE;
            fn_80170D68(command, &entry, state, FALSE, FALSE);
            break;
        case 0x12:
        case 0x13:
        case 0x14:
        case 0x15:
        case 0x16:
        case 0x17:
        case 0x18:
        case 0x19:
        case 0x1A:
        case 0x1B:
        case 0x1C:
        case 0x1D:
        case 0x1E:
        case 0x1F:
        case 0x20:
        case 0x21:
        case 0x22: fn_80170D68(command + sizeof(*data), &entry, state, FALSE, FALSE); break;
        case 0x28:
        case 0x2B:
        case 0x30:
        case 0x35:
        case 0x40:
        case 0x66: fn_80170D68(command + sizeof(*data), &entry, state, FALSE, FALSE); break;
        case 0x4:
        case 0x6:
        case 0x7:
        case 0x9:
        case 0xA:
        case 0xB:
            entry._04 = 0xE;
            fn_80170D68(command + sizeof(*data), &entry, state, FALSE, FALSE);
            break;
        case 0x5:
        case 0x8: {
            entry._04 = 0xE;
            u8 battler = entry._00;
            if (index == ENTRY_NONE) {
                index = fn_801709B4(state, &entry, FALSE);
            } else {
                fn_801709B4(state, &entry, TRUE);
            }
            if (count != NULL) {
                *count += *count + 1;
            }
            memset(&entry, 0, sizeof(entry));
            if (kind == 0x5) {
                entry._04 = 0x8A;
            } else {
                entry._04 = 0x8B;
            }
            entry._00 = battler;
            entry._02 = 2;
            fn_80170D68(command + sizeof(*data), &entry, state, FALSE, FALSE);
            break;
        }
        case 0xD:
        case 0xE:
        case 0xF:
        case 0x10:
        case 0x11:
            entry._04 = 0xE;
            command = fn_80170CC4(command + sizeof(*data), &entry, state);
            command = fn_80170D68(command, &entry, state, FALSE, FALSE);
            if (*command == 0xA && fn_80170B98(((const Unk8063F1E8_07 *)command)->messageId, 0x252)) {
                command = fn_80170D68(command, &entry, state, TRUE, FALSE);
                if (fn_80170B98(((const Unk8063F1E8_07 *)command)->messageId, 0x31C)) {
                    u8 battler = entry._00;
                    if (index == ENTRY_NONE) {
                        index = fn_801709B4(state, &entry, FALSE);
                    } else {
                        fn_801709B4(state, &entry, TRUE);
                    }
                    if (count != NULL) {
                        *count += *count + 1;
                    }
                    memset(&entry, 0, sizeof(entry));
                    entry._00 = battler;
                    entry._04 = 0;
                    fn_80170D68(command, &entry, state, FALSE, FALSE);
                }
            }
            break;
        case 0x23:
        case 0x24:
        case 0x25:
        case 0x26:
        case 0x27:
        case 0x29: {
            if (index == ENTRY_NONE) {
                index = fn_801709B4(state, &entry, FALSE);
            } else {
                fn_801709B4(state, &entry, TRUE);
            }
            if (count != NULL) {
                *count += *count + 1;
            }
            memset(&entry, 0, sizeof(entry));
            const Unk8063F1E8_0E *next = data + 1;
            entry._04 = fn_80170C38(command + sizeof(*data));
            entry._00 = next->battler;
            entry._02 = 2;
            state->_0C += sizeof(*next);
            fn_80170D68(command + sizeof(*data) + sizeof(*next), &entry, state, FALSE, FALSE);
            break;
        }
        case 0x44:
        case 0x57:
            command = fn_80170CC4(command + sizeof(*data), &entry, state);
            entry._04 = 0xE;
            fn_80170D68(command, &entry, state, FALSE, FALSE);
            break;
        case 0x63:
        case 0x64: {
            if (index == ENTRY_NONE) {
                index = fn_801709B4(state, &entry, FALSE);
            } else {
                fn_801709B4(state, &entry, TRUE);
            }
            if (count != NULL) {
                *count += *count + 1;
            }
            memset(&entry, 0, sizeof(entry));
            const Unk8063F1E8_0E *next = data + 1;
            entry._04 = next->effect;
            entry._00 = next->battler;
            entry._02 = 2;
            state->_0C += sizeof(*next);
            fn_80170D68(command + sizeof(*data) + sizeof(*next), &entry, state, FALSE, FALSE);
            break;
        }
        case 0x6B: {
            u8 battler = entry._00;
            if (index == ENTRY_NONE) {
                index = fn_801709B4(state, &entry, FALSE);
            } else {
                fn_801709B4(state, &entry, TRUE);
            }
            if (count != NULL) {
                *count += *count + 1;
            }
            memset(&entry, 0, sizeof(entry));
            entry._04 = 7;
            entry._00 = battler;
            entry._02 = 2;
            fn_80170D68(command + sizeof(*data), &entry, state, FALSE, FALSE);
            break;
        }
        case 0x2D:
        case 0x2E:
        case 0x73:
            entry._04 = 0x65;
            command = fn_80170D14(command + sizeof(*data), &entry, state);
            if (*command == 0xA) {
                fn_80170D68(command, &entry, state, FALSE, FALSE);
            }
            break;
        case 0x6C:
            if (command[sizeof(*data)] == 0x11) {
                entry._04 = 2;
                command = fn_80170D14(command + sizeof(*data), &entry, state);
                if (*command == 0xA) {
                    fn_80170D68(command, &entry, state, FALSE, FALSE);
                }
            } else if (command[sizeof(*data)] == 0x12) {
                command = fn_80170CC4(command + sizeof(*data), &entry, state);
                entry._04 = 0xE;
                fn_80170D68(command, &entry, state, FALSE, FALSE);
            }
            break;
        case 0x61:
            entry._04 = 0x65;
            fn_80170D14(command + sizeof(*data), &entry, state);
            break;
    }
    if (index == ENTRY_NONE) {
        index = fn_801709B4(state, &entry, FALSE);
    } else {
        fn_801709B4(state, &entry, TRUE);
    }
    if (count != NULL) {
        (*count)++;
    }
    return index;
}

// TODO Name: the index in lbl_8041F9B0 of the message that messageId is a variant of, 0 when there is none
s32 fn_80174D88(s32 messageId) {
    int i = 0;
    while (TRUE) {
        s32 firstId = lbl_8041F9B0[i * 2];
        if (firstId < 0) {
            break;
        }
        if (messageId >= firstId && messageId < firstId + lbl_8041F9B0[i * 2 + 1]) {
            return i;
        }
        i++;
    }
    return 0;
}

// TODO Name: the value that lbl_8041FCA0 gives to an effect, 0 when it has none
s32 fn_80174DDC(u32 effect) {
    int i = 0;
    while (TRUE) {
        if (lbl_8041FCA0[i * 2] == 0 || effect < lbl_8041FCA0[i * 2]) {
            return 0;
        }
        if (effect == lbl_8041FCA0[i * 2]) {
            return lbl_8041FCA0[i * 2 + 1];
        }
        i++;
    }
}

// TODO Name: the value that lbl_8041FD20 gives to a value of fn_80174E74, which must be in it
u16 fn_80174E30(u32 arg0) {
    int i = 0;
    while (TRUE) {
        if (arg0 == lbl_8041FD20[i * 2]) {
            return lbl_8041FD20[i * 2 + 1];
        }
        i++;
    }
}

// TODO Name: what a command at the end of a turn is about: the index of its message in lbl_8041F9B0 or the value of its
// effect in lbl_8041FCA0
s32 fn_80174E74(u8 *command) {
    s32 kind = 0;
    switch (*command) {
        case 0x12: kind = fn_80174D88(((const Unk8063F1E8_07 *)fn_80170998(command))->messageId); break;
        case 0xA:  kind = fn_80174D88(((const Unk8063F1E8_07 *)command)->messageId); break;
        case 0xE:  kind = fn_80174DDC(((const Unk8063F1E8_0E *)command)->effect); break;
    }
    return kind;
}

// TODO Name: adds the changes of HP that follow a command of the kind arg2 (see fn_80174E74). Returns how many entries
// it added.
s32 fn_80174EF0(Unk80035CB0Sub *action, Unk80170EE8 *state, s32 arg2) {
    BOOL done = FALSE;
    // 1 when the entry has its message and 2 when it has its change of HP
    s32 step = 0;
    BOOL entryRead = FALSE;
    s32 count = 0;
    u8 *command = state->_00 + state->_0C;
    Unk8000EC58 entry;
    memset(&entry, 0, sizeof(entry));
    entry._02 = 2;
    while (!done) {
        if (state->_08 == state->_0C) {
            break;
        }
        switch (*command) {
            case 2:
            case 0x17:
            case 0x18: done = TRUE; break;
            case 0xA:
                if (step == 0) {
                    if (fn_80174D88(((const Unk8063F1E8_07 *)command)->messageId) != 0) {
                        done = TRUE;
                    } else {
                        u8 *next = fn_80170998(command);
                        if (*next == 0x11 || *next == 0x12) {
                            step = 1;
                            command = fn_80170D68(command, &entry, state, FALSE, FALSE);
                        } else {
                            done = TRUE;
                        }
                    }
                } else if (step == 2) {
                    command = fn_80170D68(command, &entry, state, FALSE, FALSE);
                    entryRead = TRUE;
                } else {
                    command += sizeof(Unk8063F1E8_07);
                    state->_0C += sizeof(Unk8063F1E8_07);
                }
                break;
            case 0x11:
                if (step == 0) {
                    entry._04 = 0x88;
                    step = 2;
                    command = fn_80170D14(command, &entry, state);
                } else if (step == 1) {
                    switch (arg2) {
                        case 0xB: entry._04 = 0x96; break;
                        case 0xF: entry._04 = 0x97; break;
                        default:  entry._04 = 0x88; break;
                    }
                    command = fn_80170D14(command, &entry, state);
                    entryRead = TRUE;
                } else {
                    command += sizeof(Unk8063F1E8_11);
                    state->_0C += sizeof(Unk8063F1E8_11);
                }
                break;
            case 0x12:
                if (step == 0) {
                    entry._04 = 0xE;
                    step = 2;
                    command = fn_80170CC4(command, &entry, state);
                } else if (step == 1) {
                    entry._04 = 0xE;
                    command = fn_80170CC4(command, &entry, state);
                    entryRead = TRUE;
                } else {
                    command += sizeof(Unk8063F1E8_11);
                    state->_0C += sizeof(Unk8063F1E8_11);
                }
                break;
            case 0xF:
                command = fn_80170DB8(command, &entry, state);
                entryRead = TRUE;
                break;
            case 0xE: done = TRUE; break;
        }
        if (entryRead) {
            fn_801709B4(state, &entry, TRUE);
            memset(&entry, 0, sizeof(entry));
            entryRead = FALSE;
            step = 0;
            count++;
        }
    }
    return count;
}

// TODO Name: reads the messages and effects at the end of a turn. Returns how many entries it added.
s32 fn_80175194(Unk80035CB0Sub *action, Unk80170EE8 *state) {
    s32 count = 0;
    u8 *command = state->_00 + state->_0C;
    s32 kind;
    // The kind of the last command (see fn_80174E74) when changes of HP can follow it
    s32 hpKind = 0;
    // The same when a command 0xF follows it
    s32 abilityKind = 0;
    BOOL entryAdded = FALSE;
    while (TRUE) {
        if (state->_08 == state->_0C) {
            state->_14 |= 0x10000;
            return count;
        }
        if (*command == 0x18) {
            if (count != 0) {
                state->_14 |= 0x10000;
                return count;
            }
            state->_22 = ((const Unk8063F1E8 *)command)->battler;
            state->_10 |= 0x80;
            u8 firstEntry = state->_1E;
            state->_0C += sizeof(Unk8063F1E8);
            action->_24 = fn_80175D54(action, state, action->_24);
            command = state->_00 + state->_0C;
            count += state->_1E - firstEntry;
            if (state->_08 == state->_0C) {
                state->_14 |= 0x10000;
                return count;
            }
            if (*command == 0x18) {
                state->_14 |= 0x10000;
                return count;
            }
        }
        if (*command == 2 || *command == 0x17) {
            return count;
        }

        kind = fn_80174E74(command);
        Unk8000EC58 entry;
        memset(&entry, 0, sizeof(entry));
        entry._02 = 2;
        switch (kind) {
            case 0x0:
                if (((const Unk8063F1E8_07 *)command)->messageId == 0x131) {
                    entry._04 = 0x8A;
                } else {
                    entry._04 = 0;
                }
                command = fn_80170D68(command, &entry, state, FALSE, TRUE);
                break;
            case 0x1:
            case 0x2:
            case 0x3: {
                // The index of the BattleMessage is in the u16 before the text of this message
                const u16 *text = fn_8016F628(((const Unk8063F1E8_07 *)command)->textOffset - 2);
                u32 messageCount;
                const BattleMessage *message = &fn_8016F40C(&messageCount)[*text];
                switch (message->params[0]) {
                    case 0x73: entry._04 = 0x6E; break;
                    case 0x71: entry._04 = 0x6F; break;
                    case 0x36: entry._04 = 0x70; break;
                    default:   entry._04 = 0x6E; break;
                }
                command = fn_80170D68(command, &entry, state, FALSE, TRUE);
                break;
            }
            case 0x4:
            case 0x5:
            case 0x6:
                entry._04 = fn_80174E30(kind);
                command = fn_80170D68(command, &entry, state, FALSE, TRUE);
                break;
            case 0x7: {
                BOOL entryRead = FALSE;
                while (!entryRead) {
                    switch (*command) {
                        case 0xA: {
                            const Unk8063F1E8_07 *data = (const Unk8063F1E8_07 *)command;
                            if (entry._06 == 0) {
                                entry._06 = data->textOffset;
                                entry._0c[0] = data->messageId;
                                entry._00 = data->battler;
                            } else if (entry._08 == 0) {
                                entry._08 = data->textOffset;
                                entry._0c[1] = data->messageId;
                                entryRead = TRUE;
                            }
                            command += sizeof(*data);
                            state->_0C += sizeof(*data);
                            break;
                        }
                        case 0xE:
                            entry._04 = 0xE;
                            command += sizeof(Unk8063F1E8_0E);
                            state->_0C += sizeof(Unk8063F1E8_0E);
                            break;
                        case 0x12: command = fn_80170CC4(command, &entry, state); break;
                    }
                }
                break;
            }
            case 0x8:
            case 0xA:
            case 0xC:
            case 0xE:
            case 0x11:
            case 0x12:
                entry._04 = fn_80174E30(kind);
                command = fn_80170D68(command, &entry, state, FALSE, FALSE);
                entry._00 = BATTLER_NONE;
                break;
            case 0x9:
                command = fn_80170D68(command, &entry, state, FALSE, FALSE);
                entry._04 = 0x13;
                entry._00 = BATTLER_NONE;
                command += sizeof(Unk8063F1E8_0E);
                state->_0C += sizeof(Unk8063F1E8_0E);
                break;
            case 0xB:
                command = fn_80170D68(command, &entry, state, FALSE, FALSE);
                entry._04 = 0x15;
                entry._00 = BATTLER_NONE;
                command += sizeof(Unk8063F1E8_0E);
                state->_0C += sizeof(Unk8063F1E8_0E);
                hpKind = kind;
                break;
            case 0xD:
                command = fn_80170D68(command, &entry, state, FALSE, FALSE);
                entry._04 = 0x16;
                entry._00 = BATTLER_NONE;
                command += sizeof(Unk8063F1E8_0E);
                state->_0C += sizeof(Unk8063F1E8_0E);
                hpKind = kind;
                break;
            case 0xF:
                command = fn_80170D68(command, &entry, state, FALSE, FALSE);
                entry._04 = 0x14;
                entry._00 = BATTLER_NONE;
                command += sizeof(Unk8063F1E8_0E);
                state->_0C += sizeof(Unk8063F1E8_0E);
                hpKind = kind;
                break;
            case 0x13:
                entry._04 = 0x28;
                state->_0C += sizeof(Unk8063F1E8_0E);
                command = fn_80170D68(command + sizeof(Unk8063F1E8_0E), &entry, state, FALSE, FALSE);
                command = fn_80170CC4(command, &entry, state);
                break;
            case 0x14:
                command = fn_80170D68(command, &entry, state, FALSE, FALSE);
                entry._04 = 0x7B;
                state->_0C += sizeof(Unk8063F1E8_0E);
                command = fn_80170CC4(command + sizeof(Unk8063F1E8_0E), &entry, state);
                break;
            case 0x15:
                command = fn_80170CC4(command, &entry, state);
                entry._04 = 0xE;
                command = fn_80170D68(command, &entry, state, FALSE, FALSE);
                break;
            case 0x16:
                action->_24 = fn_801747A8(action, state, action->_24, &count);
                entryAdded = TRUE;
                command = state->_00 + state->_0C;
                if (*command == 0xF) {
                    abilityKind = kind;
                }
                break;
            case 0x17: {
                const Unk8063F1E8_0E *data = (const Unk8063F1E8_0E *)command;
                entry._04 = 0x20;
                entry._00 = data->battler;
                s32 battler = data->_03;
                state->_0C += sizeof(*data);
                command = fn_80170D14(command + sizeof(*data), &entry, state);
                action->_24 = fn_80170AC0(state, &entry, action->_24);
                count++;
                memset(&entry, 0, sizeof(entry));
                switch (*command) {
                    case 0x12:
                        entry._04 = 0xE;
                        command = fn_80170CC4(command, &entry, state);
                        command = fn_80170D68(command, &entry, state, FALSE, FALSE);
                        break;
                    case 0x11:
                        command = fn_80170D14(command, &entry, state);
                        command = fn_80170D68(command, &entry, state, FALSE, FALSE);
                        break;
                    case 0xA:
                        entry._04 = 0;
                        entry._00 = battler;
                        command = fn_80170D68(command, &entry, state, FALSE, FALSE);
                        break;
                }
                if (*command == 0xF) {
                    abilityKind = kind;
                }
                break;
            }
            case 0x18:
            case 0x19:
                command = fn_80170D68(command, &entry, state, FALSE, FALSE);
                entry._04 = ((const Unk8063F1E8_0E *)command)->effect;
                state->_0C += sizeof(Unk8063F1E8_0E);
                command = fn_80170D14(command + sizeof(Unk8063F1E8_0E), &entry, state);
                if (*command == 0xF) {
                    abilityKind = kind;
                }
                break;
            case 0x1A:
            case 0x1B:
            case 0x1E:
                entry._04 = ((const Unk8063F1E8_0E *)command)->effect;
                state->_0C += sizeof(Unk8063F1E8_0E);
                command = fn_80170D68(command + sizeof(Unk8063F1E8_0E), &entry, state, FALSE, FALSE);
                command = fn_80170D14(command, &entry, state);
                if (*command == 0xF) {
                    abilityKind = kind;
                }
                break;
            case 0x1C:
                command = fn_80170D68(command, &entry, state, FALSE, FALSE);
                command = fn_80170D14(command, &entry, state);
                entry._04 = 0x88;
                if (*command == 0xF) {
                    abilityKind = kind;
                }
                break;
            case 0x1D:
                command = fn_80170D68(command, &entry, state, FALSE, TRUE);
                entry._04 = 0x7C;
                break;
            case 0x1F:
            case 0x20:
                command = fn_80170D68(command, &entry, state, FALSE, TRUE);
                entry._04 = fn_80174E30(kind);
                break;
            case 0x21:
                entry._04 = 6;
                entry._00 = ((const Unk8063F1E8_0E *)command)->battler;
                state->_0C += sizeof(Unk8063F1E8_0E);
                command = fn_80170D68(command + sizeof(Unk8063F1E8_0E), &entry, state, FALSE, FALSE);
                break;
            case 0x22:
            case 0x23:
            case 0x24:
            case 0x25:
            case 0x26:
            case 0x27:
                entry._04 = fn_80174E30(kind);
                command = fn_80170D68(command, &entry, state, FALSE, TRUE);
                break;
            case 0x28:
                entry._04 = 1;
                entry._00 = ((const Unk8063F1E8_0E *)command)->battler;
                state->_0C += sizeof(Unk8063F1E8_0E);
                command = fn_80170D68(command + sizeof(Unk8063F1E8_0E), &entry, state, FALSE, FALSE);
                break;
            case 0x29:
                command = fn_80170D68(command, &entry, state, FALSE, FALSE);
                if (*command == 0xB) {
                    entry._00 = ((const Unk8063F1E8 *)command)->battler;
                    entry._04 = 0;
                    state->_0C += sizeof(Unk8063F1E8);
                    command = fn_80170D68(command + sizeof(Unk8063F1E8), &entry, state, TRUE, FALSE);
                } else {
                    const Unk8063F1E8_10 *data = (const Unk8063F1E8_10 *)command;
                    entry._00 = data->defender;
                    if (data->move == MOVE_FUTURE_SIGHT) {
                        entry._04 = 0x85;
                    } else {
                        entry._04 = 0x8C;
                    }
                    command += sizeof(*data);
                    state->_0C += sizeof(*data);
                    switch (*command) {
                        case 0x11:
                            command = fn_80170D14(command, &entry, state);
                            if (*command == 0xF) {
                                abilityKind = kind;
                            }
                            break;
                        case 0xA:
                            command = fn_80170D68(command, &entry, state, TRUE, FALSE);
                            if (*command == 0xE && ((const Unk8063F1E8_0E *)command)->effect == 0x1A) {
                                action->_24 = fn_80170AC0(state, &entry, action->_24);
                                count++;
                                memset(&entry, 0, sizeof(entry));
                                entry._04 = 0x1A;
                                entry._00 = ((const Unk8063F1E8_0E *)command)->battler;
                                entry._02 = 2;
                                // Skips the command after this one too
                                state->_0C += 2 * sizeof(Unk8063F1E8_0E);
                                command =
                                    fn_80170D68(command + 2 * sizeof(Unk8063F1E8_0E), &entry, state, FALSE, FALSE);
                            }
                            break;
                    }
                }
                break;
            case 0x2A:
                command = fn_80170D68(command, &entry, state, FALSE, TRUE);
                if (*command == 0x11) {
                    entry._04 = 0x87;
                    command = fn_80170D14(command, &entry, state);
                    if (*command == 0xF) {
                        abilityKind = kind;
                    }
                } else {
                    entry._04 = 0x86;
                }
                break;
            case 0x10:
                command = fn_80170D68(command, &entry, state, FALSE, FALSE);
                entry._04 = 0x12;
                entry._00 = BATTLER_NONE;
                command += sizeof(Unk8063F1E8_0E);
                state->_0C += sizeof(Unk8063F1E8_0E);
                break;
            case 0x2B:
                entry._04 = 0x89;
                command = fn_80170D68(command, &entry, state, FALSE, TRUE);
                break;
            case 0x2C:
                entry._04 = 0x68;
                entry._00 = ((const Unk8063F1E8_0E *)command)->battler;
                state->_0C += sizeof(Unk8063F1E8_0E);
                command = fn_80170D68(command + sizeof(Unk8063F1E8_0E), &entry, state, FALSE, FALSE);
                break;
        }

        if (entryAdded) {
            entryAdded = FALSE;
        } else {
            action->_24 = fn_80170AC0(state, &entry, action->_24);
            count++;
        }
        if (hpKind != 0) {
            count += fn_80174EF0(action, state, hpKind);
            hpKind = 0;
            command = state->_00 + state->_0C;
        }
        while (abilityKind != 0) {
            command = fn_80170DB8(command, &entry, state);
            fn_801709B4(state, &entry, TRUE);
            count++;
            memset(&entry, 0, sizeof(entry));
            if (state->_08 == state->_0C) {
                abilityKind = 0;
                break;
            }
            if (*command != 0xF) {
                abilityKind = 0;
                break;
            }
        }
    }
}

// TODO Name: reads the commands that follow the arrival of a Pokemon into the list that starts at index. Returns the
// index of the first entry of the list.
u8 fn_80175D54(Unk80035CB0Sub *action, Unk80170EE8 *state, u8 index) {
    BOOL done = FALSE;
    BOOL entryRead = FALSE;
    Unk8000EC58 entry;
    memset(&entry, 0, sizeof(entry));
    if (state->_0C == state->_08) {
        return index;
    }
    u8 *command = state->_00 + state->_0C;
    while (!done) {
        switch (*command) {
            case 0xA: {
                s32 messageId = ((const Unk8063F1E8_07 *)command)->messageId;
                if (fn_80170B98(messageId, 0x429)) {
                    entry._02 = 2;
                    entry._04 = 0x92;
                    entry._00 = state->_22;
                    command = fn_80170D68(command, &entry, state, FALSE, FALSE);
                    entryRead = TRUE;
                } else if (fn_80170B98(messageId, 0x25B) || fn_80170B98(messageId, 0x28A)) {
                    entry._02 = 2;
                    entry._04 = 0;
                    command = fn_80170D68(command, &entry, state, FALSE, TRUE);
                    entryRead = TRUE;
                } else {
                    done = TRUE;
                }
                break;
            }
            case 0x11: {
                u8 *next = fn_80170D14(command, &entry, state);
                s32 messageId = ((const Unk8063F1E8_07 *)next)->messageId;
                if (fn_80170B98(messageId, 0x1AD)) {
                    entry._04 = 0x90;
                } else if (fn_80170B98(messageId, 0x437)) {
                    entry._04 = 0x93;
                }
                command = fn_80170D68(next, &entry, state, FALSE, FALSE);
                entryRead = TRUE;
                if (*command == 0xF) {
                    index = fn_80170AC0(state, &entry, index);
                    memset(&entry, 0, sizeof(entry));
                    command = fn_80170DB8(command, &entry, state);
                }
                break;
            }
            case 0xE: {
                const Unk8063F1E8_0E *data = (const Unk8063F1E8_0E *)command;
                if (data->effect == 2) {
                    entry._04 = 0x91;
                    entry._00 = data->battler;
                    entry._02 = 2;
                    state->_0C += sizeof(*data);
                    command = fn_80170D68(command + sizeof(*data), &entry, state, FALSE, FALSE);
                    entryRead = TRUE;
                } else {
                    done = TRUE;
                }
                break;
            }
            case 0xF:
                memset(&entry, 0, sizeof(entry));
                command = fn_80170DB8(command, &entry, state);
                index = fn_80170AC0(state, &entry, index);
                break;
            default: done = TRUE; break;
        }
        if (entryRead) {
            index = fn_80170AC0(state, &entry, index);
            memset(&entry, 0, sizeof(entry));
            entryRead = FALSE;
        }
        if (state->_08 == state->_0C) {
            done = TRUE;
        }
    }
    return index;
}

// TODO Name: reads the commands of a Pursuit on a Pokemon that leaves the field. Returns whether a command 7 comes
// after it. The command that ends the action is replaced with a command 6 during the reading.
BOOL fn_80176050(Unk80035CB0Sub *action, Unk80170EE8 *state) {
    u8 *command = state->_00 + state->_0C;
    action->_02 = MOVE_PURSUIT;
    action->_04 |= 0x1;
    state->_18 = MOVE_PURSUIT;
    state->_14 |= 0x4;
    state->_1C = ((const Unk8063F1E8_07 *)command)->battler;
    action->_05 = ((const Unk8063F1E8_07 *)command)->battler;
    command += sizeof(Unk8063F1E8_07);

    s32 leave = fn_80170B48(command, state, 7);
    s32 end = fn_80170B48(command, state, 4);
    s32 arrive = fn_80170B48(command, state, 0x18);
    s32 type = 0;
    if (end != 0) {
        if (leave != 0 && leave > end) {
            leave = 0;
        }
        if (arrive != 0 && arrive > end) {
            arrive = 0;
        }
        if (leave != 0) {
            type = 7;
        } else if (arrive != 0) {
            type = 0x18;
        }
    } else {
        if (arrive != 0) {
            type = 0x18;
        }
        if (leave != 0) {
            type = 7;
        }
    }
    u8 *last;
    if (type != 0) {
        last = fn_80170B0C(command, state, type, FALSE);
        *last = 6;
    } else {
        last = state->_00 + state->_08;
        *last = 6;
    }
    fn_80171A98(action, state);
    if (!(state->_14 & 0x400) && (state->_14 & 0x200)) {
        action->_02 = 0x1002;
        action->_06 = 2;
    }
    if (last != NULL) {
        *last = type;
    }
    state->_10 |= 0x2;
    if (type == 7) {
        return TRUE;
    }
    action->_04 |= 0x4;
    return FALSE;
}

// TODO Name: reads the commands of a Beat Up
void fn_8017620C(Unk80035CB0Sub *action, Unk80170EE8 *state) {
    u8 *command = state->_00 + state->_0C;
    Unk8002267C *target = &action->_2c[0];
    while (TRUE) {
        Unk8000EC58 entry;
        memset(&entry, 0, sizeof(entry));
        command = fn_80170D68(command, &entry, state, FALSE, FALSE);
        s32 battler = ((const Unk8063F1E8_0C *)command)->target;
        state->_0C += sizeof(Unk8063F1E8_0C);
        switch (command[sizeof(Unk8063F1E8_0C)]) {
            case 0x11:
                command = fn_80170D14(command + sizeof(Unk8063F1E8_0C), &entry, state);
                entry._04 = 0x88;
                if (*command == 0xA && ((const Unk8063F1E8_07 *)command)->messageId == 0x306) {
                    entry._03 = 2;
                    state->_0C += sizeof(Unk8063F1E8_07);
                }
                target->_0B = fn_80170AC0(state, &entry, target->_0B);
                break;
            case 0xA: {
                const Unk8063F1E8_07 *next = (const Unk8063F1E8_07 *)(command + sizeof(Unk8063F1E8_0C)) + 1;
                BOOL nextRead = FALSE;
                entry._04 = 0x88;
                entry._00 = battler;
                if (next->command == 0xA && next->messageId == 0x306) {
                    entry._03 = 2;
                    nextRead = TRUE;
                }
                target->_0B = fn_80170AC0(state, &entry, target->_0B);
                memset(&entry, 0, sizeof(entry));
                entry._02 = 2;
                entry._04 = 0;
                entry._00 = battler;
                fn_80170D68(command + sizeof(Unk8063F1E8_0C), &entry, state, FALSE, FALSE);
                target->_0B = fn_80170AC0(state, &entry, target->_0B);
                if (nextRead) {
                    state->_0C += sizeof(*next);
                }
                break;
            }
        }
        target->_08++;
        state->_14 |= 0x800;
        if (fn_801727B0(target, action, state) != 0) {
            break;
        }
        command = state->_00 + state->_0C;
    }
}

Unk801763E4::Unk801763E4() {
    _00 = false;
    _04 = 0;
    memset(_0C, 0, sizeof(_0C));
}

Unk801763E4::~Unk801763E4() {
    Unk8063EAF0 *manager = fn_8004D80C();
    if (manager != NULL) {
        fn_8004D96C(manager);
    }
    if (_00 && hasFsys()) {
        GSfsys::fn_80249890(_04);
        GScache::freeFsysCacheEntries(_04);
    }
    _08 = 0;
}

// TODO Name: loads an archive for the functions of the script
BOOL Unk801763E4::fn_801764BC(u32 fsysId) {
    GSfsys::loadFsys(fsysId);
    _04 = fsysId;
    _00 = true;
    return TRUE;
}

// TODO Name: loads the archive of the move of the current action. Returns whether there is one.
BOOL Unk801763E4::fn_80176508() {
    Unk80035CB0 *battle = fn_80035D9C();
    if (battle == NULL) {
        return FALSE;
    }
    s32 move = fn_80035EA8(battle);
    if (fn_80035EF0(battle) == 0) {
        s32 fsysId = 0;
        if (move == 0x1000) {
            fsysId = 0x1E15;
        } else if (move == 0x1001) {
            fsysId = 0x1E14;
        } else if (move > 0 && move <= MOVE_SHADOW_FORCE) {
            fsysId = move + 0x1C20;
        }
        if (fsysId != 0) {
            GSfsys::loadFsys(fsysId);
            _04 = fsysId;
            _00 = true;
            return TRUE;
        }
    }
    return FALSE;
}

// TODO Name: runs the script functions that show the current action
void Unk801763E4::fn_801765D0(BOOL wait) {
    Unk80024914 *floor = lbl_8063E9B0;
    if (floor == NULL) {
        return;
    }
    Unk80035CB0 *battle = fn_80035D9C();
    if (battle == NULL) {
        return;
    }
    s32 move = fn_80035EA8(battle);
    GSscript::Tiga *script;
    u32 result = fn_80035EF0(battle);
    if (fn_80035F98(battle)) {
        _08 = fn_800252EC(floor, 0, "fightcommon", 0xC, result, 0, 0);
        if (_08 != 0) {
            script = fn_800250E8(floor, 0);
            do {
                GSthreadManager::sInstance->sleepCurrentThread();
            } while (script->fn_8022A900(_08));
        }
    }
    if (move == 0x1002) {
        _08 = fn_800252EC(floor, 0, "fightcommon", 1, result, 0, 0);
        if (wait) {
            script = fn_800250E8(floor, 0);
            do {
                GSthreadManager::sInstance->sleepCurrentThread();
            } while (script->fn_8022A900(_08));
        }
    } else if (_00) {
        _08 = fn_800252EC(floor, 2, "battleMain", 2, _0C[0], _0C[1], _0C[2]);
        if (wait) {
            script = fn_800250E8(floor, 2);
            do {
                GSthreadManager::sInstance->sleepCurrentThread();
            } while (script->fn_8022A900(_08));
        }
    }
}

// TODO Name: runs the function "battleMain" of the script
void Unk801763E4::fn_80176770(u32 arg0, u32 arg1, u32 arg2, u32 arg3, BOOL wait) {
    _08 = fn_801767CC("battleMain", arg0, arg1, arg2, arg3, wait);
}

// TODO Name: runs a function of the script. Returns the id of its thread, 0 when it does not run anymore.
s32 Unk801763E4::fn_801767CC(const char *name, u32 arg1, u32 arg2, u32 arg3, u32 arg4, BOOL wait) {
    Unk80024914 *floor = lbl_8063E9B0;
    if (floor == NULL) {
        return 0;
    }
    if (fn_80035D9C() == NULL) {
        return 0;
    }
    if (!_00) {
        return 0;
    }
    s32 thread = fn_800252EC(floor, 2, name, arg1, arg2, arg3, arg4);
    if (wait) {
        GSscript::Tiga *script = fn_800250E8(floor, 2);
        do {
            GSthreadManager::sInstance->sleepCurrentThread();
        } while (script->fn_8022A900(thread));
        return 0;
    }
    return thread;
}

// TODO Name: waits for the end of the last script thread
void Unk801763E4::fn_801768AC() {
    Unk80024914 *floor = lbl_8063E9B0;
    if (floor != NULL && _08 != 0) {
        GSscript::Tiga *script = fn_800250E8(floor, 2);
        do {
            GSthreadManager::sInstance->sleepCurrentThread();
        } while (script->fn_8022A900(_08));
    }
}

// TODO Name: runs the function "fightcommon" of the script. Returns the id of its thread.
s32 Unk80176B1C::fn_80176920(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    Unk80024914 *floor = lbl_8063E9B0;
    if (floor == NULL) {
        return 0;
    }
    fn_800250E8(floor, 0);
    return fn_800252EC(floor, 0, "fightcommon", arg0, arg1, arg2, arg3);
}

// TODO Name: waits for the end of a script thread
void Unk80176B1C::fn_801769A0(s32 thread) {
    if (thread == 0) {
        return;
    }
    if (lbl_8063E9B0 == NULL) {
        return;
    }
    GSscript::Tiga *script = fn_800250E8(lbl_8063E9B0, 0);
    while (script->fn_8022A900(thread)) {
        GSthreadManager::sInstance->sleepCurrentThread();
    }
}

// TODO Name: runs the function "battleCamera" of the script, unless it already runs with these arguments
void Unk80176B1C::fn_80176A10(s32 arg0, s32 arg1) {
    Unk80024914 *floor = lbl_8063E9B0;
    if (floor == NULL) {
        return;
    }
    GSscript::Tiga *script = fn_800250E8(floor, 0);
    if (arg0 == 0x10) {
        Unk8063EAF0 *manager = fn_8004D80C();
        if (manager != NULL) {
            Unk8004E9F0 *effect = &manager->_34c0;
            if (effect != NULL) {
                GXColor color;
                color.r = 0;
                color.g = 0;
                color.b = 0;
                color.a = 0;
                effect->fn_8004EBA0(&color);
            }
        }
    }
    if (_0 != 0 && script->fn_8022A900(_0)) {
        if (_5 == (u8)arg0 && _6 == (u8)arg1) {
            return;
        }
        script->fn_8022A8A8(_0);
    }
    _0 = fn_800252EC(floor, 0, "battleCamera", arg0, arg1, 0, 0);
    _5 = arg0;
    _6 = arg1;
}

// TODO Name: fn_8016A25C passes 1, and fn_8016A7E0 passes 0 at the end of the battle
void Unk80176B1C::fn_80176B14(u8 arg0) {
    _4 = arg0;
}

Unk80176B1C::Unk80176B1C() {
    _0 = 0;
    _4 = 0;
    _5 = 0;
    _6 = 0;
}

Unk80176B1C::~Unk80176B1C() {
    if (lbl_8063E9B0 != NULL) {
        GSscript::Tiga *script = fn_800250E8(lbl_8063E9B0, 0);
        if (_0 != 0 && script->fn_8022A900(_0)) {
            script->fn_8022A8A8(_0);
        }
    }
}

// TODO Name: stops all the threads of the script
void Unk80176B1C::fn_80176BC8() {
    if (lbl_8063E9B0 != NULL) {
        GSscript::Tiga *script = fn_800250E8(lbl_8063E9B0, 0);
        if (script != NULL) {
            script->fn_8022A940();
        }
    }
}

// TODO Name: stops the thread that fn_80176A10 started
void Unk80176B1C::fn_80176C04() {
    if (_0 != 0 && lbl_8063E9B0 != NULL) {
        GSscript::Tiga *script = fn_800250E8(lbl_8063E9B0, 0);
        if (_0 != 0 && script->fn_8022A900(_0)) {
            script->fn_8022A8A8(_0);
        }
        _0 = 0;
    }
}

// TODO Name
s32 Unk80176B1C::fn_80176C84(s32 arg0, s32 arg1, BOOL wait) {
    s32 thread = fn_80176920(0xB, arg0, arg1, 0);
    if (!wait) {
        return thread;
    }
    fn_801769A0(thread);
    return 0;
}

// TODO Name
s32 Unk80176B1C::fn_80176CEC(s32 arg0, s32 arg1, s32 arg2, BOOL wait) {
    s32 thread = fn_80176920(0xF, arg0, arg1, arg2);
    if (!wait) {
        return thread;
    }
    fn_801769A0(thread);
    return 0;
}

// TODO Name
s32 Unk80176B1C::fn_80176D58(s32 arg0, s32 arg1, s32 arg2, BOOL wait) {
    s32 thread = fn_80176920(0x5, arg0, arg1, arg2);
    if (!wait) {
        return thread;
    }
    fn_801769A0(thread);
    return 0;
}

// TODO Name
s32 Unk80176B1C::fn_80176DC4(s32 arg0, BOOL wait) {
    s32 thread = fn_80176920(0x11, arg0, 0, 0);
    if (!wait) {
        return thread;
    }
    fn_801769A0(thread);
    return 0;
}

// TODO Name
s32 Unk80176B1C::fn_80176E2C(s32 arg0, BOOL wait) {
    s32 thread = fn_80176920(0x10, arg0, 0, 0);
    if (!wait) {
        return thread;
    }
    fn_801769A0(thread);
    return 0;
}
