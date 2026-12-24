#include ".unsorted/8016EFCC.hpp"

#include ".unsorted/8016E2B8.hpp"
#include ".unsorted/8017C588.hpp"
#include ".unsorted/8017E954.hpp"
#include "gs/GSfile.hpp"
#include "gs/GSmem.hpp"

#include <cstring>

#include "common.hpp"

// The capacities of the four buffers below
#define COMMANDS_SIZE 0x1000
#define TEXTS_SIZE 0x2000
#define MESSAGES_MAX 64
#define POKEMON_MAX 32

// The offset after which fn_8016FA4C starts again at the beginning of the buffer
#define COMMANDS_WRAP_SIZE 0xF00

#define BATTLER_NONE 0xFF

// size: 0x10
struct NarcHeader {
    /* 0x0 */ u32 signature;
    /* 0x4 */ u16 byteOrderMark;
    /* 0x6 */ u16 version;
    /* 0x8 */ u32 fileSize;
    /* 0xC */ u16 headerSize;
    /* 0xE */ u16 sectionCount;
};

// size: 0x8
struct NarcSection {
    /* 0x0 */ u32 signature;
    /* 0x4 */ u32 size;
};

// size: 0x8
struct NarcMember {
    /* 0x0 */ u32 start;
    /* 0x4 */ u32 end;
};

// size: 0x14
struct NarcMemberTable {
    /* 0x0 */ NarcSection section;
    /* 0x8 */ u16 memberCount;
    /* 0xA */ u16 reserved;
    /* 0xC */ NarcMember members[1];
};

/* 0x8048CDE8 */ Unk8048CDE8 lbl_8048CDE8;
/* 0x8048CE28 */ Unk8048CE28 lbl_8048CE28;
/* 0x8048CE68 */ u8 lbl_8048CE68[0x200];
/* 0x8048D068 */ Unk8048D068 lbl_8048D068[POKEMON_MAX];
/* 0x8048D7E8 */ Unk8048D068 lbl_8048D7E8[POKEMON_MAX];

/* 0x8063F1E8 */ u8 *lbl_8063F1E8;            // The commands of the turn
/* 0x8063F1EC */ u8 *lbl_8063F1EC;            // The index of each message in lbl_8063F1F0, followed by its text
/* 0x8063F1F0 */ BattleMessage *lbl_8063F1F0; // The messages
/* 0x8063F1F4 */ s32 lbl_8063F1F4;            // The used size of lbl_8063F1E8
/* 0x8063F1F8 */ s32 lbl_8063F1F8;            // The used size of lbl_8063F1EC
/* 0x8063F1FC */ s32 lbl_8063F1FC;            // The number of messages in lbl_8063F1F0
/* 0x8063F200 */ s32 lbl_8063F200;            // The turn of the DS battle + 1

Unk8016EFCC::Unk8016EFCC() {
    mSlotCount = 1;
}

// TODO Name: loads an archive. Returns TRUE when it fails.
BOOL Unk8016EFCC::fn_8016EFD8(s32 narcId, const char *folder, const char *fileName) {
    if (mSlotCount >= SLOTS_MAX) {
        return TRUE;
    }

    char path[0x200];
    path[0] = '\0';
    if (folder != NULL) {
        strcpy(path, folder);
    }
    strcat(path, fileName);

    u32 fileSize;
    NarcHeader *file = (NarcHeader *)GSfile::loadFile(path, &fileSize);
    if (file == NULL) {
        return TRUE;
    }

    if (file->signature != 'CRAN' || file->byteOrderMark != 0xFFFE || file->version != 0x100) {
        GSmem::free(file);
        return TRUE;
    }

    void *archive = GSmem::allocFromHeap(gUnkHeap2, file->fileSize);
    mArchives[mSlotCount] = archive;
    memcpy(archive, file, file->fileSize);
    GSmem::free(file);
    mNarcIds[mSlotCount++] = narcId;
    return FALSE;
}

// TODO Name: returns a member of an archive and its size, or NULL and the number of an error.
void *Unk8016EFCC::fn_8016F0F4(s32 narcId, s32 memberIndex, u32 *size) {
    NarcMemberTable *table = NULL;
    NarcSection *images = NULL;
    s32 i;
    s32 slot = 0;

    for (i = 0; i < mSlotCount; i++) {
        if (narcId == mNarcIds[i]) {
            slot = i;
            break;
        }
    }
    if (slot == 0) {
        *size = 1;
        return NULL;
    }

    NarcHeader *header = (NarcHeader *)mArchives[slot];
    NarcSection *section = (NarcSection *)((u8 *)header + header->headerSize);
    for (s32 i = 0; i < header->sectionCount; i++) {
        switch (section->signature) {
            case 'FATB': table = (NarcMemberTable *)section; break;
            case 'FNTB': break;
            case 'FIMG': images = section; break;
        }
        section = (NarcSection *)((u8 *)section + section->size);
    }
    if (table == NULL || images == NULL) {
        *size = 2;
        return NULL;
    }
    if (memberIndex >= table->memberCount) {
        *size = 3;
        return NULL;
    }

    NarcMember *member = table->members;
    member += memberIndex;
    *size = member->end - member->start;
    return (u8 *)images + member->start + sizeof(NarcSection);
}

// TODO Name: allocates and clears the buffers, called by fn_8016A25C.
void fn_8016F230() {
    lbl_8063F1E8 = (u8 *)GSmem::allocFromHeap(gUnkHeap2, COMMANDS_SIZE);
    memset(lbl_8063F1E8, 0, COMMANDS_SIZE);
    memset(&lbl_8048CDE8, 0, sizeof(lbl_8048CDE8));
    memset(&lbl_8048CE28, 0, sizeof(lbl_8048CE28));
    lbl_8063F1EC = (u8 *)GSmem::allocFromHeap(gUnkHeap2, TEXTS_SIZE);
    lbl_8063F1F0 = (BattleMessage *)GSmem::allocFromHeap(gUnkHeap2, MESSAGES_MAX * sizeof(BattleMessage));
    lbl_8063F1F4 = 0;
    lbl_8063F1FC = 0;
    lbl_8063F1F8 = 0;
    lbl_8048CE28._00 = BATTLER_NONE;
    lbl_8048CE28._0C = BATTLER_NONE;
    lbl_8048CE28._18 = BATTLER_NONE;
    for (s32 i = 0; i < POKEMON_MAX; i++) {
        memset(&lbl_8048D068[i], 0, sizeof(lbl_8048D068[i]));
    }
}

// TODO Name: frees the buffers.
void fn_8016F314() {
    if (lbl_8063F1EC != NULL) {
        GSmem::freeToHeap(gUnkHeap2, lbl_8063F1EC);
        lbl_8063F1EC = NULL;
    }
    if (lbl_8063F1E8 != NULL) {
        GSmem::freeToHeap(gUnkHeap2, lbl_8063F1E8);
        lbl_8063F1E8 = NULL;
    }
    if (lbl_8063F1F0 != NULL) {
        GSmem::freeToHeap(gUnkHeap2, lbl_8063F1F0);
        lbl_8063F1F0 = NULL;
    }
}

// TODO Name: clears the buffers, called by fn_8016D360 when it has read the commands.
void fn_8016F384() {
    memset(lbl_8063F1E8, 0, COMMANDS_SIZE);
    lbl_8063F1F4 = 0;
    lbl_8063F1F8 = 0;
    lbl_8063F1FC = 0;
    for (s32 i = 0; i < POKEMON_MAX; i++) {
        memset(&lbl_8048D068[i], 0, sizeof(lbl_8048D068[i]));
    }
}

// TODO Name
u8 *fn_8016F3FC(u32 *size) {
    *size = lbl_8063F1F4;
    return lbl_8063F1E8;
}

// TODO Name
BattleMessage *fn_8016F40C(u32 *count) {
    *count = lbl_8063F1FC;
    return lbl_8063F1F0;
}

// TODO Name: adds the messages received by fn_8017B6A0.
void fn_8016F41C(BattleMessage *messages, s32 count) {
    BattleMessage *dest = &lbl_8063F1F0[lbl_8063F1FC];
    for (s32 i = 0; i < count; i++) {
        dest[i] = messages[i];
        lbl_8063F1FC++;
    }
}

// TODO Name: adds a Pokemon to lbl_8048D068. Returns FALSE when the array is full.
BOOL fn_8016F594(const Unk8048D068 *pokemon) {
    Unk8048D068 *slot = NULL;
    for (s32 i = 0; i < POKEMON_MAX; i++) {
        if (lbl_8048D068[i]._00 == 0) {
            slot = &lbl_8048D068[i];
            break;
        }
    }
    if (slot != NULL) {
        memcpy(slot, pokemon, sizeof(*slot));
        slot->_00 = 1;
        return TRUE;
    }
    return FALSE;
}

// TODO Name: the text of a message (see Unk8063F1E8_07::textOffset).
const u16 *fn_8016F628(u16 offset) {
    return (const u16 *)(lbl_8063F1EC + offset);
}

// TODO Name: the next Pokemon a battler sends out.
Unk8048D068 *fn_8016F634(u32 battler) {
    for (s32 i = 0; i < POKEMON_MAX; i++) {
        if (lbl_8048D068[i]._00 == 1) {
            if (battler == lbl_8048D068[i].battler) {
                return &lbl_8048D068[i];
            }
        } else if (lbl_8048D068[i]._00 == 0) {
            break;
        }
    }
    return &lbl_8048D068[0];
}

// TODO Name: the Pokemon to send through the link, called by fn_8017B538.
Unk8048D068 *fn_8016F73C(u32 *size) {
    s32 count = 0;
    for (s32 i = 0; i < POKEMON_MAX; i++) {
        if (lbl_8048D068[i]._00 == 0) {
            break;
        }
        count++;
    }
    *size = count * sizeof(Unk8048D068);

    Unk8017C604 *names = fn_8017C588();
    if (names != NULL && names->fn_8017C648()) {
        memcpy(lbl_8048D7E8, lbl_8048D068, sizeof(lbl_8048D7E8));
        names->fn_8017C650(lbl_8048D7E8, count);
        return lbl_8048D7E8;
    }
    return lbl_8048D068;
}

// TODO Name: replaces lbl_8048D068 with the Pokemon received by fn_8017B6A0. Their sides are swapped.
void fn_8016F870(Unk8048D068 *pokemon, s32 size) {
    if (size != 0) {
        for (s32 i = 0; i < POKEMON_MAX; i++) {
            memset(&lbl_8048D068[i], 0, sizeof(lbl_8048D068[i]));
        }
        size = size / sizeof(Unk8048D068);
        for (s32 i = 0; i < size; i++, pokemon++) {
            lbl_8048D068[i] = *pokemon;
            if (lbl_8048D068[i]._00 != 0) {
                lbl_8048D068[i].battler ^= 1;
            }
        }
    }
}

// TODO Name
void fn_8016FA30() {
    lbl_8063F200 = 0;
}

// TODO Name
s32 fn_8016FA3C() {
    return lbl_8063F200;
}

// TODO Name
void fn_8016FA44(s32 turn) {
    lbl_8063F200 = turn;
}

// TODO Name: adds a command of the DS battle to lbl_8063F1E8, for the Wii battle.
void fn_8016FA4C(s32 command, Unk8048CDE8 *args) {
    s32 offset = lbl_8063F1F4;
    if (offset >= COMMANDS_WRAP_SIZE) {
        offset = 0;
        lbl_8063F1F4 = 0;
    }

    u8 *dest = lbl_8063F1E8 + offset;
    switch (command) {
        case 1: {
            Unk8063F1E8 *data = (Unk8063F1E8 *)dest;
            memset(data, 0, sizeof(*data));
            data->command = 1;
            data->battler = args->args[0];
            lbl_8063F1F4 += sizeof(*data);
            break;
        }
        case 2: {
            Unk8063F1E8 *data = (Unk8063F1E8 *)dest;
            memset(data, 0, sizeof(*data));
            data->command = 2;
            lbl_8063F1F4 += sizeof(*data);
            break;
        }
        case 3: {
            Unk8063F1E8 *data = (Unk8063F1E8 *)dest;
            memset(data, 0, sizeof(*data));
            data->command = 3;
            data->battler = args->args[0];
            lbl_8063F1F4 += sizeof(*data);
            break;
        }
        case 4: {
            Unk8063F1E8 *data = (Unk8063F1E8 *)dest;
            memset(data, 0, sizeof(*data));
            data->command = 4;
            lbl_8063F1F4 += sizeof(*data);
            break;
        }
        case 5: {
            Unk8063F1E8_05 *data = (Unk8063F1E8_05 *)dest;
            memset(data, 0, sizeof(*data));
            data->command = 5;
            data->move = args->args[0];
            lbl_8063F1F4 += sizeof(*data);
            break;
        }
        case 6: {
            Unk8063F1E8 *data = (Unk8063F1E8 *)dest;
            memset(data, 0, sizeof(*data));
            data->command = 6;
            lbl_8063F1F4 += sizeof(*data);
            break;
        }
        case 7:
        case 8:
        case 9:
        case 0xA: {
            Unk8063F1E8_07 *data = (Unk8063F1E8_07 *)dest;
            memset(data, 0, sizeof(*data));
            s32 type;
            if (command == 7) {
                type = 7;
            }
            if (command == 8) {
                type = 8;
            }
            if (command == 9) {
                type = 9;
            }
            if (command == 0xA) {
                type = 0xA;
            }
            data->command = type;
            if (type == 0xA || type == 7) {
                data->battler = args->message._10;
            }

            u32 size = args->message.size;
            memcpy(lbl_8063F1EC + lbl_8063F1F8 + sizeof(u16), args->message.text, size);
            BattleMessage *message = (BattleMessage *)args->message.param;
            lbl_8063F1F0[lbl_8063F1FC] = *message;
            *(u16 *)(lbl_8063F1EC + lbl_8063F1F8) = lbl_8063F1FC++;
            data->textOffset = (u16)lbl_8063F1F8 + sizeof(u16);
            lbl_8063F1F8 += size + sizeof(u16);
            data->messageId = message->id;
            lbl_8063F1F4 += sizeof(*data);
            if (command == 0xA) {
                fn_8017FB58(message->id, args->message._14);
            }
            break;
        }
        case 0xC: {
            Unk8063F1E8_0C *data = (Unk8063F1E8_0C *)dest;
            memset(data, 0, sizeof(*data));
            data->command = 0xC;
            data->target = args->args[0];
            data->_01 = args->args[1];
            data->_05 = args->args[3];
            lbl_8063F1F4 += sizeof(*data);
            break;
        }
        case 0x11: {
            Unk8063F1E8_11 *data = (Unk8063F1E8_11 *)dest;
            memset(data, 0, sizeof(*data));
            data->command = 0x11;
            data->battler = args->args[0];
            data->curHP = args->args[1];
            data->maxHP = args->args[2];
            data->damage = args->args[3];
            lbl_8063F1F4 += sizeof(*data);
            break;
        }
        case 0x12: {
            Unk8063F1E8_11 *data = (Unk8063F1E8_11 *)dest;
            memset(data, 0, sizeof(*data));
            data->command = 0x12;
            data->battler = args->args[0];
            data->curHP = args->args[1];
            data->maxHP = args->args[2];
            data->damage = args->args[3];
            lbl_8063F1F4 += sizeof(*data);
            break;
        }
        case 0xB: {
            Unk8063F1E8 *data = (Unk8063F1E8 *)dest;
            memset(data, 0, sizeof(*data));
            data->command = 0xB;
            data->battler = args->args[0];
            lbl_8063F1F4 += sizeof(*data);
            break;
        }
        case 0xD: {
            Unk8063F1E8_0D *data = (Unk8063F1E8_0D *)dest;
            memset(data, 0, sizeof(*data));
            data->command = 0xD;
            lbl_8063F1F4 += sizeof(*data);
            break;
        }
        case 0xE: {
            Unk8063F1E8_0E *data = (Unk8063F1E8_0E *)dest;
            memset(data, 0, sizeof(*data));
            data->command = 0xE;
            data->battler = args->args[0];
            data->effect = args->args[1];
            data->_03 = args->args[2];
            data->_04 = args->args[3];
            lbl_8063F1F4 += sizeof(*data);
            break;
        }
        case 0xF: {
            Unk8063F1E8 *data = (Unk8063F1E8 *)dest;
            memset(data, 0, sizeof(*data));
            data->command = 0xF;
            data->battler = args->args[0];
            lbl_8063F1F4 += sizeof(*data);
            break;
        }
        case 0x10: {
            Unk8063F1E8_10 *data = (Unk8063F1E8_10 *)dest;
            memset(data, 0, sizeof(*data));
            data->command = 0x10;
            data->defender = args->args[0];
            data->attacker = args->args[1];
            data->move = args->args[2];
            lbl_8063F1F4 += sizeof(*data);
            break;
        }
        case 0x14: {
            Unk8063F1E8 *data = (Unk8063F1E8 *)dest;
            memset(data, 0, sizeof(*data));
            data->command = 0x14;
            data->battler = args->args[0];
            lbl_8063F1F4 += sizeof(*data);
            break;
        }
        case 0x15: {
            Unk8063F1E8 *data = (Unk8063F1E8 *)dest;
            memset(data, 0, sizeof(*data));
            data->command = 0x15;
            lbl_8063F1F4 += sizeof(*data);
            break;
        }
        case 0x16: {
            Unk8063F1E8_16 *data = (Unk8063F1E8_16 *)dest;
            memset(data, 0, sizeof(*data));
            data->command = 0x16;
            data->battler = args->args[0];
            data->form = args->args[1];
            lbl_8063F1F4 += sizeof(*data);
            break;
        }
        case 0x17: {
            Unk8063F1E8 *data = (Unk8063F1E8 *)dest;
            memset(data, 0, sizeof(*data));
            data->command = 0x17;
            lbl_8063F1F4 += sizeof(*data);
            break;
        }
        case 0x18: {
            Unk8063F1E8 *data = (Unk8063F1E8 *)dest;
            Unk8048D068 pokemon;
            memset(data, 0, sizeof(*data));
            data->command = 0x18;
            pokemon.battler = data->battler = args->pokemon.battler;
            pokemon.species = args->pokemon.species;
            memcpy(pokemon.nickname, args->pokemon.nickname, sizeof(pokemon.nickname));
            pokemon.form = args->pokemon.form;
            pokemon.isShiny = args->pokemon.isShiny;
            pokemon._0F = args->pokemon._14;
            pokemon.personality = args->pokemon.personality;
            pokemon.friendship = args->pokemon.friendship;
            pokemon.curHP = args->pokemon.curHP;
            pokemon.pokeball = args->pokemon.pokeball;
            pokemon.status = args->pokemon.status;
            pokemon.partySlot = args->pokemon.partySlot;
            pokemon.ability = args->pokemon.ability;
            pokemon._07 = args->pokemon._34;
            fn_8016F594(&pokemon);
            lbl_8063F1F4 += sizeof(*data);
            break;
        }
        case 0x19: {
            Unk8063F1E8_05 *data = (Unk8063F1E8_05 *)dest;
            memset(data, 0, sizeof(*data));
            data->command = 0x19;
            data->battler = args->args[0];
            data->move = args->args[1];
            lbl_8063F1F4 += sizeof(*data);
            break;
        }
        case 0x1A: {
            Unk8063F1E8 *data = (Unk8063F1E8 *)dest;
            memset(data, 0, sizeof(*data));
            data->command = 0x1A;
            lbl_8063F1F4 += sizeof(*data);
            break;
        }
    }

    // The last argument is kept.
    memset(&lbl_8048CDE8, 0, sizeof(lbl_8048CDE8) - sizeof(lbl_8048CDE8.args[15]));
    fn_801700D0(lbl_8063F1E8 + offset);
}

// TODO Name
void fn_801700D0(const u8 *command) {
    fn_8016E2B8(lbl_8048CE68);
}

// TODO Name: copies the commands from an offset with the sides swapped, to send them through the link. Returns their
// size.
u32 fn_801700DC(s32 offset, u8 *dest) {
    u8 *in = lbl_8063F1E8 + offset;
    u8 *out = dest;
    while (in < lbl_8063F1E8 + lbl_8063F1F4) {
        switch (*in) {
            case 1: {
                Unk8063F1E8 *data = (Unk8063F1E8 *)out;
                memcpy(data, in, sizeof(*data));
                out += sizeof(*data);
                in += sizeof(*data);
                break;
            }
            case 2: {
                Unk8063F1E8 *data = (Unk8063F1E8 *)out;
                memcpy(data, in, sizeof(*data));
                out += sizeof(*data);
                in += sizeof(*data);
                break;
            }
            case 3: {
                Unk8063F1E8 *data = (Unk8063F1E8 *)out;
                memcpy(data, in, sizeof(*data));
                data->battler ^= 1;
                out += sizeof(*data);
                in += sizeof(*data);
                break;
            }
            case 4: {
                Unk8063F1E8 *data = (Unk8063F1E8 *)out;
                memcpy(data, in, sizeof(*data));
                out += sizeof(*data);
                in += sizeof(*data);
                break;
            }
            case 5: {
                Unk8063F1E8_05 *data = (Unk8063F1E8_05 *)out;
                memcpy(data, in, sizeof(*data));
                out += sizeof(*data);
                in += sizeof(*data);
                break;
            }
            case 6: {
                Unk8063F1E8 *data = (Unk8063F1E8 *)out;
                memcpy(data, in, sizeof(*data));
                out += sizeof(*data);
                in += sizeof(*data);
                break;
            }
            case 7:
            case 8:
            case 9:
            case 0xA: {
                Unk8063F1E8_07 *data = (Unk8063F1E8_07 *)out;
                memcpy(data, in, sizeof(*data));
                data->textOffset = *(u16 *)(lbl_8063F1EC + data->textOffset - sizeof(u16));
                lbl_8063F1F0[data->textOffset].battler ^= 1;
                if (data->battler != BATTLER_NONE) {
                    data->battler ^= 1;
                }
                out += sizeof(*data);
                in += sizeof(*data);
                break;
            }
            case 0xC: {
                Unk8063F1E8_0C *data = (Unk8063F1E8_0C *)out;
                memcpy(data, in, sizeof(*data));
                if (data->target < 0x100) {
                    data->target ^= 1;
                }
                out += sizeof(*data);
                in += sizeof(*data);
                break;
            }
            case 0x11: {
                Unk8063F1E8_11 *data = (Unk8063F1E8_11 *)out;
                memcpy(data, in, sizeof(*data));
                data->battler ^= 1;
                out += sizeof(*data);
                in += sizeof(*data);
                break;
            }
            case 0x12: {
                Unk8063F1E8_11 *data = (Unk8063F1E8_11 *)out;
                memcpy(data, in, sizeof(*data));
                data->battler ^= 1;
                out += sizeof(*data);
                in += sizeof(*data);
                break;
            }
            case 0xB: {
                Unk8063F1E8 *data = (Unk8063F1E8 *)out;
                memcpy(data, in, sizeof(*data));
                data->battler ^= 1;
                out += sizeof(*data);
                in += sizeof(*data);
                break;
            }
            case 0xE: {
                Unk8063F1E8_0E *data = (Unk8063F1E8_0E *)out;
                memcpy(data, in, sizeof(*data));
                if (data->battler != BATTLER_NONE) {
                    data->battler ^= 1;
                }
                out += sizeof(*data);
                in += sizeof(*data);
                break;
            }
            case 0xF: {
                Unk8063F1E8 *data = (Unk8063F1E8 *)out;
                memcpy(data, in, sizeof(*data));
                data->battler ^= 1;
                out += sizeof(*data);
                in += sizeof(*data);
                break;
            }
            case 0x10: {
                Unk8063F1E8_10 *data = (Unk8063F1E8_10 *)out;
                memcpy(data, in, sizeof(*data));
                data->attacker ^= 1;
                data->defender ^= 1;
                out += sizeof(*data);
                in += sizeof(*data);
                break;
            }
            case 0x14: {
                Unk8063F1E8 *data = (Unk8063F1E8 *)out;
                memcpy(data, in, sizeof(*data));
                data->battler ^= 1;
                out += sizeof(*data);
                in += sizeof(*data);
                break;
            }
            case 0x15: {
                Unk8063F1E8 *data = (Unk8063F1E8 *)out;
                memcpy(data, in, sizeof(*data));
                out += sizeof(*data);
                in += sizeof(*data);
                break;
            }
            case 0x16: {
                Unk8063F1E8_16 *data = (Unk8063F1E8_16 *)out;
                memcpy(data, in, sizeof(*data));
                data->battler ^= 1;
                out += sizeof(*data);
                in += sizeof(*data);
                break;
            }
            case 0x18: {
                Unk8063F1E8 *data = (Unk8063F1E8 *)out;
                memcpy(data, in, sizeof(*data));
                data->battler ^= 1;
                out += sizeof(*data);
                in += sizeof(*data);
                break;
            }
            case 0x19: {
                Unk8063F1E8_05 *data = (Unk8063F1E8_05 *)out;
                memcpy(data, in, sizeof(*data));
                data->battler ^= 1;
                out += sizeof(*data);
                in += sizeof(*data);
                break;
            }
            case 0x1A: {
                Unk8063F1E8 *data = (Unk8063F1E8 *)out;
                memcpy(data, in, sizeof(*data));
                out += sizeof(*data);
                in += sizeof(*data);
                break;
            }
            case 0x17: {
                Unk8063F1E8 *data = (Unk8063F1E8 *)out;
                memcpy(data, in, sizeof(*data));
                out += sizeof(*data);
                in += sizeof(*data);
                break;
            }
        }
    }
    return out - dest;
}

// TODO Name: adds the commands received by fn_8017B6A0, after the messages.
BOOL fn_8017049C(const u8 *commands, u32 size) {
    const u8 *end = commands + size;
    u8 *out = lbl_8063F1E8 + lbl_8063F1F4;
    while (commands < end) {
        switch (*commands) {
            case 1: {
                Unk8063F1E8 *data = (Unk8063F1E8 *)out;
                memcpy(data, commands, sizeof(*data));
                commands += sizeof(*data);
                out += sizeof(*data);
                lbl_8063F1F4 += sizeof(*data);
                break;
            }
            case 2: {
                Unk8063F1E8 *data = (Unk8063F1E8 *)out;
                memcpy(data, commands, sizeof(*data));
                commands += sizeof(*data);
                out += sizeof(*data);
                lbl_8063F1F4 += sizeof(*data);
                break;
            }
            case 3: {
                Unk8063F1E8 *data = (Unk8063F1E8 *)out;
                memcpy(data, commands, sizeof(*data));
                commands += sizeof(*data);
                out += sizeof(*data);
                lbl_8063F1F4 += sizeof(*data);
                break;
            }
            case 4: {
                Unk8063F1E8 *data = (Unk8063F1E8 *)out;
                memcpy(data, commands, sizeof(*data));
                commands += sizeof(*data);
                out += sizeof(*data);
                lbl_8063F1F4 += sizeof(*data);
                break;
            }
            case 5: {
                Unk8063F1E8_05 *data = (Unk8063F1E8_05 *)out;
                memcpy(data, commands, sizeof(*data));
                commands += sizeof(*data);
                out += sizeof(*data);
                lbl_8063F1F4 += sizeof(*data);
                break;
            }
            case 6: {
                Unk8063F1E8 *data = (Unk8063F1E8 *)out;
                memcpy(data, commands, sizeof(*data));
                commands += sizeof(*data);
                out += sizeof(*data);
                lbl_8063F1F4 += sizeof(*data);
                break;
            }
            case 7:
            case 8:
            case 9:
            case 0xA: {
                Unk8063F1E8_07 *data = (Unk8063F1E8_07 *)out;
                memcpy(data, commands, sizeof(*data));
                u32 textSize;
                const u16 *text = fn_803D9AEC(&lbl_8063F1F0[data->textOffset], &textSize);
                memcpy(lbl_8063F1EC + lbl_8063F1F8 + sizeof(u16), text, textSize);
                data->textOffset = (u16)lbl_8063F1F8 + sizeof(u16);
                lbl_8063F1F8 += textSize + sizeof(u16);
                commands += sizeof(*data);
                out += sizeof(*data);
                lbl_8063F1F4 += sizeof(*data);
                break;
            }
            case 0xC: {
                Unk8063F1E8_0C *data = (Unk8063F1E8_0C *)out;
                memcpy(data, commands, sizeof(*data));
                commands += sizeof(*data);
                out += sizeof(*data);
                lbl_8063F1F4 += sizeof(*data);
                break;
            }
            case 0x11: {
                Unk8063F1E8_11 *data = (Unk8063F1E8_11 *)out;
                memcpy(data, commands, sizeof(*data));
                commands += sizeof(*data);
                out += sizeof(*data);
                lbl_8063F1F4 += sizeof(*data);
                break;
            }
            case 0x12: {
                Unk8063F1E8_11 *data = (Unk8063F1E8_11 *)out;
                memcpy(data, commands, sizeof(*data));
                commands += sizeof(*data);
                out += sizeof(*data);
                lbl_8063F1F4 += sizeof(*data);
                break;
            }
            case 0xB: {
                Unk8063F1E8 *data = (Unk8063F1E8 *)out;
                memcpy(data, commands, sizeof(*data));
                commands += sizeof(*data);
                out += sizeof(*data);
                lbl_8063F1F4 += sizeof(*data);
                break;
            }
            case 0xE: {
                Unk8063F1E8_0E *data = (Unk8063F1E8_0E *)out;
                memcpy(data, commands, sizeof(*data));
                commands += sizeof(*data);
                out += sizeof(*data);
                lbl_8063F1F4 += sizeof(*data);
                break;
            }
            case 0xF: {
                Unk8063F1E8 *data = (Unk8063F1E8 *)out;
                memcpy(data, commands, sizeof(*data));
                commands += sizeof(*data);
                out += sizeof(*data);
                lbl_8063F1F4 += sizeof(*data);
                break;
            }
            case 0x10: {
                Unk8063F1E8_10 *data = (Unk8063F1E8_10 *)out;
                memcpy(data, commands, sizeof(*data));
                commands += sizeof(*data);
                out += sizeof(*data);
                lbl_8063F1F4 += sizeof(*data);
                break;
            }
            case 0x14: {
                Unk8063F1E8 *data = (Unk8063F1E8 *)out;
                memcpy(data, commands, sizeof(*data));
                commands += sizeof(*data);
                out += sizeof(*data);
                lbl_8063F1F4 += sizeof(*data);
                break;
            }
            case 0x15: {
                Unk8063F1E8 *data = (Unk8063F1E8 *)out;
                memcpy(data, commands, sizeof(*data));
                commands += sizeof(*data);
                out += sizeof(*data);
                lbl_8063F1F4 += sizeof(*data);
                break;
            }
            case 0x16: {
                Unk8063F1E8_16 *data = (Unk8063F1E8_16 *)out;
                memcpy(data, commands, sizeof(*data));
                commands += sizeof(*data);
                out += sizeof(*data);
                lbl_8063F1F4 += sizeof(*data);
                break;
            }
            case 0x18: {
                Unk8063F1E8 *data = (Unk8063F1E8 *)out;
                memcpy(data, commands, sizeof(*data));
                commands += sizeof(*data);
                out += sizeof(*data);
                lbl_8063F1F4 += sizeof(*data);
                break;
            }
            case 0x19: {
                Unk8063F1E8_05 *data = (Unk8063F1E8_05 *)out;
                memcpy(data, commands, sizeof(*data));
                commands += sizeof(*data);
                out += sizeof(*data);
                lbl_8063F1F4 += sizeof(*data);
                break;
            }
            case 0x1A: {
                Unk8063F1E8 *data = (Unk8063F1E8 *)out;
                memcpy(data, commands, sizeof(*data));
                commands += sizeof(*data);
                out += sizeof(*data);
                lbl_8063F1F4 += sizeof(*data);
                break;
            }
            case 0x17: {
                Unk8063F1E8 *data = (Unk8063F1E8 *)out;
                memcpy(data, commands, sizeof(*data));
                commands += sizeof(*data);
                out += sizeof(*data);
                lbl_8063F1F4 += sizeof(*data);
                break;
            }
        }
    }
    return TRUE;
}
