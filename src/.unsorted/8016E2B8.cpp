#include ".unsorted/8016E2B8.hpp"

#include ".unsorted/8000AAC4.hpp"
#include ".unsorted/80035CB0.hpp"
#include ".unsorted/80044F28.hpp"
#include ".unsorted/8011C974.hpp"
#include ".unsorted/8014FEA8.hpp"
#include ".unsorted/80168798.hpp"
#include ".unsorted/8016A25C.hpp"
#include ".unsorted/8016EFCC.hpp"
#include ".unsorted/80176EB4.hpp"
#include ".unsorted/8017C980.hpp"
#include ".unsorted/8017E3F4.hpp"
#include ".unsorted/801BF200.hpp"
#include "ds/DSbridge.hpp"
#include "ds/battle/battle_context.hpp"
#include "ds/battle/battle_lib.hpp"
#include "ds/charcode_util.hpp"
#include "ds/field_battle_data_transfer.hpp"
#include "ds/party.hpp"
#include "ds/trainer_info.hpp"
#include "gs/GSmath.hpp"
#include "gs/GSmem.hpp"

#include <string.h>

#include "common.hpp"

/* 0x8063F1D8 */ Unk8016EFCC *lbl_8063F1D8;

// TODO Name
void fn_8016E2B8(void *arg0) {
    if (lbl_8063F1C8 != NULL) {
        lbl_8063F1C8->fn_8016E61C(3, arg0);
    }
}

// TODO Name
void fn_8016E2DC() {
    fn_8016E2E4(1);
}

// TODO Name: appends an event to the queue that Unk8016E2B8::fn_8016E6B0 reads, unless it is already there
void fn_8016E2E4(s32 event) {
    for (s32 i = 0; i < lbl_8063F1CC; i++) {
        if (event == lbl_8048CDD8[i]) {
            return;
        }
    }
    lbl_8048CDD8[lbl_8063F1CC++] = event;
}

// TODO Name: sets the request of a battler; called by BattleDisplay
void fn_8016E330(s32 request, s32 battler, s32 defaultChoice, void *data) {
    lbl_8063F1C8->_10[battler] = request;
    lbl_8063F1C8->_20[battler] = request;
    lbl_8063F1C8->_40[battler] = battler;
    lbl_8063F1C8->_50[battler] = defaultChoice;
    lbl_8063F1C8->_30[battler] = data;
    lbl_8063F1C8->_00[battler] = 0xFFFF;
    if (request != 7) {
        fn_8016E2E4(3);
    }
}

// TODO Name: sets the request of a battler to a message; called by BattleDisplay_SetAlertMessage
void fn_8016E394(s32 battler, const BattleMessage *message, const u16 *text, u32 size) {
    lbl_8063F1C8->_10[battler] = 11;
    u8 *buffer = &lbl_8063F1C8->_60[battler]->_000;
    *buffer++ = 1;
    *buffer++ = 0;
    *buffer++ = 0;
    *buffer++ = 0;
    memcpy(buffer, message, sizeof(BattleMessage));
    buffer += sizeof(BattleMessage);
    memcpy(buffer, text, size);
    fn_8016E2E4(11);
}

// TODO Name: the request of a battler
s32 fn_8016E430(u8 battler) {
    return lbl_8063F1C8->_10[battler];
}

// TODO Name
void fn_8016E444(s32 battler) {
    lbl_8063F1C8->_78[battler] = 1;
}

// TODO Name
void fn_8016E458(s32 battler) {
    lbl_8063F1C8->_7C[battler] = 1;
    lbl_8063F1C8->_80[battler] = 1;
}

// TODO Name: the answer to the request of a battler
u32 fn_8016E478(u8 battler) {
    return lbl_8063F1C8->_00[battler];
}

Unk8016E2B8::Unk8016E2B8() {
    lbl_8063F1C8 = this;
    Unk8016E394 *buffer = (Unk8016E394 *)GSmem::allocFromHeap(gUnkHeap2, (MAX_BATTLERS + 1) * sizeof(Unk8016E394));
    memset(buffer, 0, (MAX_BATTLERS + 1) * sizeof(Unk8016E394));
    for (s32 i = 0; i < MAX_BATTLERS; i++) {
        _00[i] = 0;
        _10[i] = 0;
        _20[i] = 0;
        _30[i] = NULL;
        _40[i] = 0xFF;
        _50[i] = 0;
        lbl_8048CDD8[i] = 0;
        _74[i] = 0;
        _78[i] = 0;
        _7C[i] = 0;
        _80[i] = 0;
        _60[i] = buffer++;
    }
    _70 = (u16 *)buffer;
    lbl_8063F1CC = 0;
}

Unk8016E2B8::~Unk8016E2B8() {
    GSmem::freeToHeap(gUnkHeap2, _60[0]);
}

// TODO Name
void Unk8016E2B8::fn_8016E61C(s32 event, ...) {}

// TODO Name
s32 fn_8016E66C() {
    return lbl_8063F1C8->fn_8016E674();
}

// TODO Name: runs a frame of the DS battle; returns 6 when it has exited, or the number of events in the queue
s32 Unk8016E2B8::fn_8016E674() {
    if (fn_803D9E08()) {
        fn_8016E2E4(6);
        return 6;
    }
    return lbl_8063F1CC;
}

// TODO Name: takes the first event of the queue; returns 0 when there is none
s32 Unk8016E2B8::fn_8016E6B0() {
    if (lbl_8063F1CC != 0) {
        s32 event = lbl_8048CDD8[0];
        if (--lbl_8063F1CC != 0) {
            lbl_8048CDD8[0] = lbl_8048CDD8[1];
            lbl_8048CDD8[1] = lbl_8048CDD8[2];
            lbl_8048CDD8[2] = lbl_8048CDD8[3];
            lbl_8048CDD8[3] = 0;
        } else {
            lbl_8048CDD8[0] = 0;
        }
        return event;
    }
    return 0;
}

// TODO Name
void fn_8016E70C(Unk806405F4 *params) {
    // The compiler makes a jump of a call that ends a function. This one is a call, so its result was probably tested;
    // what depended on the test is gone.
    if (!fn_8016E72C(params)) {
        return;
    }
}

static inline u16 getRandom() {
    u32 *seed = GSmath::getRandSeed();
    *seed = *seed * 0x343FD + 0x269EC3;
    return *seed >> 16;
}

// TODO Name: fills the parameters of the DS battle from the object of fn_8011C974; returns FALSE when bit 4 at 0x545 of
// its first trainer is not set
u8 fn_8016E72C(Unk806405F4 *params) {
    s32 count;
    s32 i;
    u16 name[0xC];
    fn_80035D9C();
    Unk8063EAB8 *field = fn_80045590();
    Unk8000AAC4 *place = fn_8000AB3C();
    Unk8011C974 *info = fn_8011C974();
    u32 weather = 0;
    if (info->_0010 == 0x3EF) {
        if ((s32)(getRandom() & 0xF) < 4) {
            weather = OVERWORLD_WEATHER_FOG;
        }
    }
    u32 terrain = fn_8000AB30(place);
    params->dto = FieldBattleDTO_New(0, params->battleType, weather, fn_8016EF50(&info->_008a), terrain);
    s32 battlerCount = info->_0008 == 4 ? 4 : 2;
    if (!info->_044c[0]._545_4) {
        return FALSE;
    }
    for (i = 0; i < battlerCount; i++) {
        Unk80058EA0 *trainer = (i & 1) ? &info->_1224[(i >> 1) & 1] : &info->_044c[(i >> 1) & 1];
        Unk80058EA0 *other = (i & 1) ? &info->_2dd4[(i >> 1) & 1] : &info->_1ffc[(i >> 1) & 1];
        count = info->_0019;
        if (count == 0) {
            count = MAX_PARTY_SIZE;
        }
        fn_80176EB4(name, trainer->_000._004, ARRAY_LENGTH(name));
        if (trainer->_000._004[0] == 0) {
            fn_80176EB4(name, (const u16 *)L"だれ？", ARRAY_LENGTH(name));
        } else {
            fn_80176EB4(name, trainer->_000._004, ARRAY_LENGTH(name));
        }
        TrainerInfo_SetName(params->dto->trainerInfo[i], name);
        CharCode_Copy(params->dto->trainers[i].name, name);
        u8 *order = lbl_8048DFC8[i];
        for (s32 j = 0; j < MAX_PARTY_SIZE; j++) {
            order[j] = j;
        }
        u8 limit = 0;
        if (info->_001b == 1 && (i == 1 || i == 3)) {
            limit = count;
            if (info->_0010 == 0x3EF && info->_0014 == 11) {
                if (info->_0016 < 10) {
                    limit = 1;
                } else if (info->_0016 < 30) {
                    limit = 2;
                } else if (info->_0016 < 40) {
                    limit = 3;
                } else {
                    limit = 4;
                }
                if (limit > 4) {
                    limit = 4;
                }
                if (info->_0008 == 1) {
                    limit++;
                }
            }
            if (!fn_801C16E8() && info->_0014 != 4) {
                fn_8017E4EC(trainer, order, limit, info->_0008);
            }
        }
        if (info->_0014 == 3 && info->_0018 == 1) {
            Unk80058EA0_1FC *mons = (Unk80058EA0_1FC *)GSmem::alloc(count * sizeof(Unk80058EA0_1FC));
            for (s32 j = 0; j < count; j++) {
                if (order[j] != 0xFF) {
                    memcpy(&mons[j], &trainer->_1fc[order[j]], sizeof(Unk80058EA0_1FC));
                }
            }
            memcpy(other->_1fc, mons, count * sizeof(Unk80058EA0_1FC));
            GSmem::free(mons);
            if (info->_0008 == 1 || info->_0008 == 4) {
                count = 2;
            }
            if (info->_0008 == 2) {
                count = 1;
            }
        }
        for (s32 j = 0; j < count; j++) {
            if (order[j] != 0xFF) {
                Unk80058EA0_1FC *mon = &trainer->_1fc[order[j]];
                if (mon->_8a_7 && (limit == 0 || j < limit)) {
                    Pokemon_FromBoxPokemon(mon->boxMon(), params->mon);
                    if (Pokemon_GetValue(params->mon, MON_DATA_SPECIES, NULL)) {
                        Party_AddPokemon(params->dto->parties[i], params->mon);
                    }
                }
            }
        }
    }
    if (info->_0014 == 11 && info->_0016 != 1) {
        fn_80150910(params->dto->parties[0]);
    }
    switch (info->_0008) {
        case 1:
            params->battleType |= BATTLE_TYPE_TRAINER_DOUBLES;
            field->_000 = 1;
            break;
        case 2:
            params->battleType |= BATTLE_TYPE_TRAINER;
            field->_000 = 0;
            break;
        case 4:
            params->battleType |= BATTLE_TYPE_TRAINER_DOUBLES | BATTLE_TYPE_2vs2;
            field->_000 = 2;
            break;
    }
    switch (info->_000c) {
        case 2:
            params->battleType |= BATTLE_TYPE_UNK_11;
            params->battleType |= BATTLE_TYPE_UNK_19;
            break;
        case 3:
            if (fn_80168B14()) {
                params->battleType |= BATTLE_TYPE_UNK_13;
            } else if (fn_80168B28()) {
                params->battleType |= BATTLE_TYPE_UNK_18;
            }
            break;
        case 1:
            params->battleType |= BATTLE_TYPE_UNK_12;
            if (info->_001b == 2) {
                params->battleType |= BATTLE_TYPE_UNK_19;
            }
            break;
    }
    switch (info->_001b) {
        case 1: params->battleType |= BATTLE_TYPE_UNK_14; break;
        case 2: params->battleType |= BATTLE_TYPE_UNK_15; break;
        case 4: params->battleType |= BATTLE_TYPE_UNK_16; break;
        case 8: params->battleType |= BATTLE_TYPE_UNK_14; break;
    }
    return TRUE;
}

static inline u8 getBattlersPerTrainer(u32 battleType) {
    if (battleType & BATTLE_TYPE_DOUBLES) {
        return 2;
    }
    return 1;
}

static inline u8 getTrainersPerSide(u32 battleType) {
    if (battleType & BATTLE_TYPE_2vs2) {
        return 2;
    }
    return 1;
}

// TODO Name: gives the Pokemon that each battler sends out first to fn_8016CFB0
void fn_8016ECC0(Unk806405F4 *params) {
    Pokemon *mon;
    u8 slot;
    u8 trainer;
    u8 nextSlot;
    u8 position;
    u8 battlersPerTrainer = getBattlersPerTrainer(params->battleType);
    u8 trainersPerSide = getTrainersPerSide(params->battleType);
    if (params->battleType & BATTLE_TYPE_2vs2) {
        for (u8 battler = 0; battler < trainersPerSide * 2; battler++) {
            for (nextSlot = 0; nextSlot < MAX_PARTY_SIZE; nextSlot++) {
                Pokemon *leader = Party_GetPokemonBySlotIndex(params->dto->parties[battler], nextSlot);
                if (Pokemon_GetValue(leader, MON_DATA_HP, NULL)) {
                    fn_8016CFB0(leader, battler);
                    break;
                }
            }
        }
    } else {
        for (trainer = 0; trainer < trainersPerSide * 2; trainer++) {
            if (!(trainer & 1)) {
                nextSlot = 0;
                for (position = 0; position < battlersPerTrainer; position++) {
                    for (slot = nextSlot; slot < MAX_PARTY_SIZE; slot++) {
                        nextSlot++;
                        mon = Party_GetPokemonBySlotIndex(params->dto->parties[trainer], slot);
                        if (Pokemon_GetValue(mon, MON_DATA_HP, NULL)) {
                            fn_8016CFB0(mon, trainer + position * 2);
                            break;
                        }
                    }
                }
            }
        }
        for (trainer = 0; trainer < trainersPerSide * 2; trainer++) {
            if (trainer & 1) {
                nextSlot = 0;
                for (u8 enemyPosition = 0; enemyPosition < battlersPerTrainer; enemyPosition++) {
                    for (slot = nextSlot; slot < MAX_PARTY_SIZE; slot++) {
                        nextSlot++;
                        mon = Party_GetPokemonBySlotIndex(params->dto->parties[trainer], slot);
                        if (Pokemon_GetValue(mon, MON_DATA_HP, NULL)) {
                            fn_8016CFB0(mon, trainer + enemyPosition * 2);
                            break;
                        }
                    }
                }
            }
        }
    }
}

// TODO Name: sends the parties to the DSs
void fn_8016EEC8(Unk806405F4 *params) {
    for (u8 battler = 0; battler < MAX_BATTLERS; battler++) {
        u8 party = fn_803C92C8(params->battleType, battler);
        if (party != 0xFF) {
            fn_80177458(params->battleType, party, params->dto->parties[party]);
            if (!(params->battleType & BATTLE_TYPE_2vs2) && battler >= 1) {
                break;
            }
        }
    }
}

// TODO Name: the ruleset mask of the DS battle
u32 fn_8016EF50(const Unk803978A8 *arg0) {
    u32 rulesetMask = 0;
    if (!arg0->_0c_2) {
        rulesetMask |= 2;
    }
    if (!arg0->_0c_3) {
        rulesetMask |= 4;
    }
    if (arg0->_0c_4) {
        rulesetMask |= 8;
    }
    if (arg0->_0c_5) {
        rulesetMask |= 0x10;
    }
    if (arg0->_0c_6) {
        rulesetMask |= 1;
    }
    return rulesetMask;
}
