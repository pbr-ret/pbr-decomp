#include ".unsorted/8017B4B8.hpp"

#include ".unsorted/80164FA0.hpp"
#include ".unsorted/80168798.hpp"
#include ".unsorted/80169268.hpp"
#include ".unsorted/8016A25C.hpp"
#include ".unsorted/8016E2B8.hpp"
#include ".unsorted/8016EFCC.hpp"
#include ".unsorted/8017C588.hpp"
#include "ds/DSbridge.hpp"
#include "ds/battle/battle_context.hpp"
#include "ds/battle/battle_lib.hpp"
#include "ds/battle/battle_system.hpp"
#include "ds/party.hpp"
#include "gs/GSmem.hpp"

#include <cstring>

#include "common.hpp"

// The blocks of a message (Unk8016950C::_06)
enum {
    MESSAGE_HAS_COMMANDS       = 1 << 0,
    MESSAGE_HAS_REQUESTS       = 1 << 1,
    MESSAGE_HAS_BATTLE_STATE   = 1 << 2,
    MESSAGE_HAS_BATTLE_MESSAGE = 1 << 3,
    MESSAGE_HAS_VALUES         = 1 << 5,
};

// The delay in ms before a message is sent (see fn_801693B0)
#define SEND_DELAY 300

// The size of a buffer of Unk8016E2B8::_30
#define REQUEST_BUFFER_SIZE 0x28

// The addresses that fn_8017BBCC accepts for the state of the battle
#define ACCEPTED_MEM1_START 0x80000000
#define ACCEPTED_MEM1_END 0x817F3960
#define ACCEPTED_MEM2_START 0x90000800
#define ACCEPTED_MEM2_END 0x933E0000

// The buffers of 8016EFCC to send, and how much of them is already sent
// size: 0x20
struct Unk8048DF68 {
    /* 0x00 */ u32 sentCommandsSize;
    /* 0x04 */ u32 sentMessageCount;
    /* 0x08 */ u32 commandsSize;
    /* 0x0C */ u8 *commands;
    /* 0x10 */ u32 messageCount;
    /* 0x14 */ BattleMessage *messages;
    /* 0x18 */ u32 pokemonSize;
    /* 0x1C */ Unk8048D068 *pokemon;
};

// The requests of the DS battle (see Unk8016E2B8), as they are sent
// size: 0xE8
struct Unk8017B714 {
    /* 0x00 */ u32 _00[MAX_BATTLERS];
    /* 0x10 */ s32 _10[MAX_BATTLERS];
    /* 0x20 */ s32 _20[MAX_BATTLERS];
    /* 0x30 */ s32 _30[MAX_BATTLERS];
    /* 0x40 */ u8 _40[MAX_BATTLERS];
    /* 0x44 */ u8 _44[MAX_BATTLERS];
    /* 0x48 */ u8 _48[MAX_BATTLERS][REQUEST_BUFFER_SIZE];
};

// The header of the state of the battle. The two parties, the four battlers, the two party orders and Unk8017B980_End
// follow it.
// size: 0x8
struct Unk8017B980 {
    /* 0x0 */ u16 partiesSize;
    /* 0x2 */ u16 battleMonsSize;
    /* 0x4 */ u16 partyOrdersSize;
    /* 0x6 */ u16 _6;
};

// size: 0xC
struct Unk8017B980_End {
    /* 0x0 */ u8 selectedPartySlots[MAX_BATTLERS];
    /* 0x4 */ s32 sideConditionsMasks[2];
};

/* 0x8048DF68 */ Unk8048DF68 lbl_8048DF68;
/* 0x8048DF88 */ s32 lbl_8048DF88[4]; // The values received
/* 0x8048DF98 */ s32 lbl_8048DF98[4]; // The values to send

/* 0x8063F228 */ u8 *lbl_8063F228; // The buffers of Unk8016E2B8::_30 for the requests received

// TODO Name: called when the buffers of 8016EFCC are cleared.
void fn_8017B4B8() {
    memset(&lbl_8048DF68, 0, sizeof(lbl_8048DF68));
}

// TODO Name: called by fn_8016A25C.
void fn_8017B4CC() {
    lbl_8063F228 = (u8 *)GSmem::allocFromHeap(gUnkHeap2, MAX_BATTLERS * REQUEST_BUFFER_SIZE);
    fn_8017B4B8();
    for (s32 i = 0; i < 4; i++) {
        lbl_8048DF88[i] = 0;
    }
}

// TODO Name: called by fn_8016A640.
void fn_8017B518() {
    GSmem::freeToHeap(gUnkHeap2, lbl_8063F228);
}

// TODO Name
s32 fn_8017B524(s32 index) {
    return lbl_8048DF88[index];
}

// TODO Name
static void fn_8017B538(Unk8048DF68 *arg0) {
    arg0->commands = fn_8016F3FC(&arg0->commandsSize);
    arg0->messages = fn_8016F40C(&arg0->messageCount);
    arg0->pokemon = fn_8016F73C(&arg0->pokemonSize);
}

// TODO Name: adds the commands not sent yet to a message. Returns a buffer to free after the message is sent.
static u8 *fn_8017B584(Unk8048DF68 *arg0, Unk8016950C *message) {
    u8 *commands = NULL;

    if (arg0->commandsSize != 0 && arg0->sentCommandsSize < arg0->commandsSize) {
        message->_05 = 2;
        message->_14 = arg0->commandsSize - arg0->sentCommandsSize;
        commands = (u8 *)GSmem::allocFromHeap(gUnkHeap2, message->_14);
        fn_801700DC(arg0->sentCommandsSize, commands);
        message->_10 = commands;
        arg0->sentCommandsSize += message->_14;
    }
    if (arg0->messageCount != 0 && arg0->sentMessageCount < arg0->messageCount) {
        message->_18 = &arg0->messages[arg0->sentMessageCount];
        message->_1C = arg0->messageCount - arg0->sentMessageCount;
        arg0->sentMessageCount += message->_1C;
        message->_1C *= sizeof(BattleMessage);
    }
    if (arg0->pokemonSize != 0) {
        message->_20 = arg0->pokemon;
        message->_24 = arg0->pokemonSize;
    }
    message->_06 |= MESSAGE_HAS_COMMANDS;
    return commands;
}

// TODO Name: applies the commands of a received message.
static void fn_8017B6A0(Unk8016950C *message) {
    if (message->_1C != 0) {
        fn_8016F41C((BattleMessage *)message->_18, message->_1C / sizeof(BattleMessage));
    }
    if (message->_14 != 0) {
        fn_8017049C((u8 *)message->_10, message->_14);
    }
    if (message->_24 != 0) {
        fn_8016F870((Unk8048D068 *)message->_20, message->_24);
    }
}

// TODO Name: adds the requests to the battlers of one side to a message. The sides are swapped.
static void fn_8017B714(Unk8016950C *message, Unk8017B714 *requests, BOOL enemySide) {
    memset(requests, 0, sizeof(*requests));
    for (s32 i = 0; i < MAX_BATTLERS; i++) {
        if ((!enemySide && (i & 1) == 0) || (enemySide && (i & 1))) {
            requests->_00[i] = lbl_8063F1C8->_00[i ^ 1];
            requests->_10[i] = lbl_8063F1C8->_10[i ^ 1];
            requests->_20[i] = lbl_8063F1C8->_20[i ^ 1];
            requests->_30[i] = lbl_8063F1C8->_40[i ^ 1] ^ 1;
            requests->_40[i] = lbl_8063F1C8->_78[i ^ 1];
            if (lbl_8063F1C8->_30[i ^ 1] != NULL) {
                memcpy(requests->_48[i], lbl_8063F1C8->_30[i ^ 1], REQUEST_BUFFER_SIZE);
            }
        }
        requests->_44[i] = lbl_8063F1C8->_7C[i ^ 1];
    }
    message->_08 = requests;
    message->_0C = sizeof(*requests);
    message->_06 |= MESSAGE_HAS_REQUESTS;
}

// TODO Name: applies the requests of a received message.
static void fn_8017B848(Unk8016950C *message, BOOL enemySide) {
    s32 i;
    Unk8017B714 *requests = (Unk8017B714 *)message->_08;
    for (i = 0; i < MAX_BATTLERS; i++) {
        if ((!enemySide && (i & 1) == 0) || (enemySide && (i & 1))) {
            lbl_8063F1C8->_00[i] = requests->_00[i];
            lbl_8063F1C8->_10[i] = requests->_10[i];
            lbl_8063F1C8->_20[i] = requests->_20[i];
            lbl_8063F1C8->_40[i] = requests->_30[i];
            lbl_8063F1C8->_78[i] = requests->_40[i];
            lbl_8063F1C8->_30[i] = lbl_8063F228 + i * sizeof(requests->_48[i]);
            memcpy(lbl_8063F1C8->_30[i], requests->_48[i], REQUEST_BUFFER_SIZE);
        }
    }
    if (!enemySide) {
        for (i = 0; i < MAX_BATTLERS; i++) {
            lbl_8063F1C8->_7C[i] = requests->_44[i];
        }
    }
}

// TODO Name: adds the state of the battle to a message. Returns a buffer to free after the message is sent.
static u8 *fn_8017B980(Unk8016950C *message, s32 unused) {
    Unk8017B980 *header;
    BattleMon *battleMon;
    s32 j;
    s32 k;
    u8 *dest;
    s32 i;
    BattleSystem *battleSys;
    BattleContext *battleCtx;

    battleSys = fn_803AC828();
    battleCtx = BattleSystem_GetBattleContext(battleSys);
    s32 battleMonSize = fn_803C90E0();
    s32 partySize = Party_SaveSize();

    message->_2C = partySize * 2 + battleMonSize * MAX_BATTLERS + sizeof(Unk8017B980) + MAX_PARTY_SIZE * 2 +
                   sizeof(Unk8017B980_End);
    message->_28 = GSmem::allocFromHeap(gUnkHeap2, message->_2C);

    header = (Unk8017B980 *)message->_28;
    header->partiesSize = partySize * 2;
    header->battleMonsSize = battleMonSize * MAX_BATTLERS;
    header->partyOrdersSize = MAX_PARTY_SIZE * 2;
    header->_6 = 0;
    dest = (u8 *)(header + 1);

    Unk8017C604 *names = fn_8017C588();
    memcpy(dest, BattleSystem_GetParty(battleSys, 1), partySize);
    if (names != NULL) {
        names->fn_8017C7F0(1, (Party *)dest);
    }
    dest += partySize;
    memcpy(dest, BattleSystem_GetParty(battleSys, 0), partySize);
    if (names != NULL) {
        names->fn_8017C7F0(0, (Party *)dest);
    }
    dest += partySize;

    BattleMon *battleMons[MAX_BATTLERS];
    for (i = 0; i < MAX_BATTLERS; i++) {
        battleMon = fn_803C90D0(battleCtx, i ^ 1);
        memcpy(dest, battleMon, battleMonSize);
        battleMons[i ^ 1] = battleMon;
        dest += battleMonSize;
    }

    memcpy(dest, fn_803C9458(battleSys, 1), MAX_PARTY_SIZE);
    if (names != NULL) {
        names->fn_8017C89C(1, battleMons[1], dest[0]);
        names->fn_8017C89C(1, battleMons[3], dest[1]);
    }
    dest += MAX_PARTY_SIZE;
    memcpy(dest, fn_803C9458(battleSys, 0), MAX_PARTY_SIZE);
    if (names != NULL) {
        names->fn_8017C89C(0, battleMons[0], dest[0]);
        names->fn_8017C89C(0, battleMons[2], dest[1]);
    }
    dest += MAX_PARTY_SIZE;

    Unk8017B980_End *end = (Unk8017B980_End *)dest;
    for (j = 0; j < MAX_BATTLERS; j++) {
        end->selectedPartySlots[j] = BattleContext_Get(battleSys, battleCtx, BATTLECTX_SELECTED_PARTY_SLOT, j ^ 1);
    }
    for (k = 0; k < 2; k++) {
        end->sideConditionsMasks[k] = BattleContext_Get(battleSys, battleCtx, BATTLECTX_SIDE_CONDITIONS_MASK, k ^ 1);
    }

    message->_06 |= MESSAGE_HAS_BATTLE_STATE;
    return (u8 *)message->_28;
}

// TODO Name: applies the state of the battle of a received message. Returns TRUE when the message is not valid.
static BOOL fn_8017BBCC(Unk8016950C *message) {
    u32 address;
    s32 checks;
    s32 j;
    s32 k;
    s32 i;
    u8 *src;
    BattleSystem *battleSys;
    BattleContext *battleCtx;

    checks = 0;
    address = (u32)message->_28;
    if (address >= ACCEPTED_MEM1_START && address < ACCEPTED_MEM1_END) {
        checks = 1;
    }
    if (address >= ACCEPTED_MEM2_START && address < ACCEPTED_MEM2_END) {
        checks = 1;
    }
    if (message->_2C >= 2000 && message->_2C < 3500) {
        checks |= 2;
    }
    if (checks != 3) {
        fn_8016532C();
        return TRUE;
    }

    battleSys = fn_803AC828();
    battleCtx = BattleSystem_GetBattleContext(battleSys);
    src = (u8 *)message->_28;
    Unk8017B980 *header = (Unk8017B980 *)src;
    u16 partySize = header->partiesSize;
    u16 battleMonSize = header->battleMonsSize;
    u16 partyOrderSize = header->partyOrdersSize;
    partySize /= 2;
    battleMonSize /= MAX_BATTLERS;
    partyOrderSize /= 2;
    src += sizeof(*header);

    memcpy(BattleSystem_GetParty(battleSys, 0), src, partySize);
    src += partySize;
    memcpy(BattleSystem_GetParty(battleSys, 1), src, partySize);
    src += partySize;
    for (i = 0; i < MAX_BATTLERS; i++) {
        memcpy(fn_803C90D0(battleCtx, i), src, battleMonSize);
        src += battleMonSize;
    }
    memcpy(fn_803C9458(battleSys, 0), src, partyOrderSize);
    src += partyOrderSize;
    memcpy(fn_803C9458(battleSys, 1), src, partyOrderSize);
    Unk8017B980_End *end = (Unk8017B980_End *)(src + partyOrderSize);
    for (j = 0; j < MAX_BATTLERS; j++) {
        BattleContext_Set(battleSys, battleCtx, BATTLECTX_SELECTED_PARTY_SLOT, j, end->selectedPartySlots[j]);
    }
    for (k = 0; k < 2; k++) {
        BattleContext_Set(battleSys, battleCtx, BATTLECTX_SIDE_CONDITIONS_MASK, k, end->sideConditionsMasks[k]);
    }
    return FALSE;
}

// TODO Name: adds the BattleMessage of a battler, without its text, to a message (see fn_8016E394).
static void fn_8017BDB0(Unk8016950C *message, s32 battler) {
    message->_2C = offsetof(Unk8016E394, _004._24);
    message->_28 = lbl_8063F1C8->_60[battler];
    message->_07 = battler ^ 1;
    message->_06 |= MESSAGE_HAS_BATTLE_MESSAGE;
}

// TODO Name: applies a received BattleMessage and formats its text.
static void fn_8017BDE4(Unk8016950C *message) {
    memcpy(lbl_8063F1C8->_60[message->_07], message->_28, message->_2C);

    u32 size;
    Unk8016E394 *dest = lbl_8063F1C8->_60[message->_07];
    const u16 *text = fn_803D9AEC(&dest->_004._00, &size);
    memcpy(dest->_004._24, text, size);
}

// TODO Name: adds the values of lbl_8048DF98 to a message.
static void fn_8017BE5C(Unk8016950C *message, s32 count) {
    message->_2C = count * sizeof(s32);
    message->_28 = lbl_8048DF98;
    message->_06 |= MESSAGE_HAS_VALUES;
}

// TODO Name: applies the values of a received message.
static void fn_8017BE80(Unk8016950C *message) {
    s32 count = (s32)message->_2C / 4;
    s32 *values = (s32 *)message->_28;
    for (s32 i = 0; i < count; i++) {
        lbl_8048DF88[i] = *values++;
    }
}

// TODO Name: sends a message. The arguments depend on its type.
s32 fn_8017BF70(s32 type, s32 arg1, s32 arg2) {
    u8 *buffer;
    s32 result;
    Unk8016950C message;

    result = 0;
    memset(&message, 0, sizeof(message));

    switch (type) {
        case 1:
        case 2: break;
        case 6: {
            fn_8017B538(&lbl_8048DF68);
            message._04 = type;
            buffer = fn_8017B584(&lbl_8048DF68, &message);
            lbl_8048DF98[0] = arg1;
            fn_8017BE5C(&message, 1);
            result = fn_80168B5C(&message, SEND_DELAY);
            if (buffer != NULL) {
                GSmem::freeToHeap(gUnkHeap2, buffer);
            }
            break;
        }
        case 5:
        case 8:
        case 0xA: {
            u8 *state = NULL;
            fn_8017B538(&lbl_8048DF68);
            message._04 = type;
            buffer = fn_8017B584(&lbl_8048DF68, &message);
            if (type == 5) {
                state = fn_8017B980(&message, arg1);
            }
            result = fn_80168B5C(&message, SEND_DELAY);
            if (state != NULL) {
                GSmem::freeToHeap(gUnkHeap2, state);
            }
            if (buffer != NULL) {
                GSmem::freeToHeap(gUnkHeap2, buffer);
            }
            break;
        }
        case 3:
        case 0xD: {
            u8 *state = NULL;
            Unk8017B714 *requests = (Unk8017B714 *)GSmem::allocFromHeap(gUnkHeap2, sizeof(Unk8017B714));
            memset(requests, 0, sizeof(*requests));
            fn_8017B538(&lbl_8048DF68);
            message._04 = type;
            buffer = fn_8017B584(&lbl_8048DF68, &message);
            fn_8017B714(&message, requests, FALSE);
            if (type == 3 && arg2 != 0) {
                state = fn_8017B980(&message, arg1);
            }
            result = fn_80168B5C(&message, SEND_DELAY);
            if (state != NULL) {
                GSmem::freeToHeap(gUnkHeap2, state);
            }
            if (buffer != NULL) {
                GSmem::freeToHeap(gUnkHeap2, buffer);
            }
            GSmem::freeToHeap(gUnkHeap2, requests);
            break;
        }
        case 0xF: {
            buffer = fn_8017B980(&message, arg1);
            message._04 = 0xF;
            result = fn_80168B5C(&message, SEND_DELAY);
            if (buffer != NULL) {
                GSmem::freeToHeap(gUnkHeap2, buffer);
            }
            break;
        }
        case 0xB:
            fn_8017BDB0(&message, arg1);
            message._04 = 0xB;
            result = fn_80168B5C(&message, SEND_DELAY);
            break;
        case 7:
            message._04 = 7;
            lbl_8048DF98[0] = arg1;
            fn_8017BE5C(&message, 1);
            result = fn_80168B5C(&message, SEND_DELAY);
            break;
        case 0x80: {
            message._04 = 0x80;
            u8 *state = fn_8017B980(&message, arg1);
            message._07 = arg1 ^ 1;
            result = fn_80168B5C(&message, SEND_DELAY);
            if (state != NULL) {
                GSmem::freeToHeap(gUnkHeap2, state);
            }
            break;
        }
        case 0x81:
            fn_8017B538(&lbl_8048DF68);
            if (lbl_8048DF68.commandsSize != 0) {
                buffer = fn_8017B584(&lbl_8048DF68, &message);
                if (buffer != NULL) {
                    message._04 = type;
                    result = fn_80168B5C(&message, SEND_DELAY);
                    GSmem::freeToHeap(gUnkHeap2, buffer);
                }
            }
            break;
        case 0x82:
            lbl_8048DF98[0] = arg1;
            lbl_8048DF98[1] = arg2;
            fn_8017BE5C(&message, 2);
            message._04 = type;
            result = fn_80168B5C(&message, SEND_DELAY);
            break;
        case 0x83:
        case 0x85:
        case 0x87:
            message._04 = type;
            result = fn_80168B5C(&message, SEND_DELAY);
            break;
    }
    return result;
}

// TODO Name: applies the next message received. Returns its type, or 0 when there is none.
s32 fn_8017C37C() {
    Unk8016950C *message = fn_80168B64();
    if (message == NULL) {
        return 0;
    }

    if (message->_06 & MESSAGE_HAS_COMMANDS) {
        fn_8017B6A0(message);
    }
    if (message->_06 & MESSAGE_HAS_REQUESTS) {
        fn_8017B848(message, FALSE);
    }
    if (message->_06 & MESSAGE_HAS_BATTLE_STATE) {
        if (fn_8017BBCC(message)) {
            return 0;
        }
        if (message->_04 == 0x80) {
            BattleSystem *battleSys = fn_803AC828();
            BattleContext *battleCtx = BattleSystem_GetBattleContext(battleSys);
            Pokemon *mon = BattleSystem_GetPartyPokemon(
                battleSys,
                message->_07,
                BattleContext_Get(battleSys, battleCtx, BATTLECTX_SELECTED_PARTY_SLOT, message->_07));
            fn_8016CFB0(mon, message->_07);
        }
    }
    if (message->_06 & MESSAGE_HAS_BATTLE_MESSAGE) {
        fn_8017BDE4(message);
    }
    if (message->_06 & MESSAGE_HAS_VALUES) {
        fn_8017BE80(message);
    }
    return message->_04;
}

// TODO Name: sends an answer to the requests (9) or another message without arguments.
s32 fn_8017C47C(s32 type) {
    Unk8016950C message;
    memset(&message, 0, sizeof(message));
    message._04 = type;

    s32 result;
    Unk8017B714 *requests = NULL;
    if (type == 9) {
        requests = (Unk8017B714 *)GSmem::allocFromHeap(gUnkHeap2, sizeof(Unk8017B714));
        fn_8017B714(&message, requests, TRUE);
    }
    result = fn_80168B58(&message, SEND_DELAY);
    if (requests != NULL) {
        GSmem::freeToHeap(gUnkHeap2, requests);
    }
    return result;
}

// TODO Name: applies the next answer received. Returns its type, or 0 when there is none.
s32 fn_8017C514() {
    Unk8016950C *message = fn_80168B68();
    if (message == NULL) {
        return 0;
    }
    if (message->_0C != 0) {
        fn_8017B848(message, TRUE);
    }
    return message->_04;
}
