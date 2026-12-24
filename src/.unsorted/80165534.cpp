#include ".unsorted/80165534.hpp"

#include ".unsorted/800559D4.hpp"
#include ".unsorted/80162784.hpp"
#include ".unsorted/80162B70.hpp"
#include ".unsorted/80163674.hpp"
#include ".unsorted/80164CE8.hpp"
#include ".unsorted/80168798.hpp"
#include ".unsorted/8025DF80.hpp"
#include "ds/DSbridge.hpp"
#include "ds/convert_pokemon.hpp"
#include "ds/convert_save.hpp"
#include "ds/party.hpp"

#include <ctype.h>
#include <revolution/os.h>
#include <string.h>

#include "common.hpp"

extern f32 lbl_8063D988;

#define BOX_DATA_SIZE 0x121C8 // DSPCStorage and 0x14 bytes more

/* 0x8048BE28 */ static Unk80165534 lbl_8048BE28[64];
/* 0x8063F0C0 */ static PCStorage *lbl_8063F0C0; // shared by every Unk80165894

static inline void freeBoxData(Unk80165894 *arg0) {
    void *data = arg0->_878;
    if (data != NULL) {
        Unk8025DF80::fn_8025DFD0()->fn_8025DFC8(data);
    }
    arg0->_878 = NULL;
}

// TODO Name: the entry of an address; without one, clears the oldest entry and gives it the address
Unk80165534 *fn_80165534(Unk801639A0 *address) {
    u32 time = OSTicksToSeconds(OSGetTime());
    for (s32 i = 0; i < 64; i++) {
        if (!lbl_8048BE28[i]._04.differs(address)) {
            return &lbl_8048BE28[i];
        }
    }

    s32 oldest = 0;
    u32 oldestTime = 0xFFFFFFFF;
    for (s32 i = 0; i < 64; i++) {
        if (lbl_8048BE28[i]._00 < oldestTime) {
            oldest = i;
            oldestTime = lbl_8048BE28[i]._00;
        }
    }
    memset(&lbl_8048BE28[oldest], 0, sizeof(lbl_8048BE28[oldest]));
    lbl_8048BE28[oldest]._00 = time;
    lbl_8048BE28[oldest]._04 = *address;
    return &lbl_8048BE28[oldest];
}

// TODO Name: clears the entry of an address
Unk80165534 *fn_801657F0(Unk801639A0 *address) {
    u32 time = OSTicksToSeconds(OSGetTime());
    Unk80165534 *entry = fn_80165534(address);
    memset(entry, 0, sizeof(*entry));
    entry->_00 = time;
    entry->_04 = *address;
    return entry;
}

// TODO Name: allocates the buffers and clears the object
void fn_80165894(Unk80165894 *arg0, MEMHeapHandle heap) {
    arg0->_188C = (Party *)Unk8025DF80::fn_8025DFD0()->fn_8025DFC0(sizeof(Party));
    arg0->_1894 = (Bag *)Unk8025DF80::fn_8025DFD0()->fn_8025DFC0(sizeof(Bag));
    arg0->_189C = (TrainerInfo *)Unk8025DF80::fn_8025DFD0()->fn_8025DFC0(sizeof(TrainerInfo));
    arg0->_1880 = (Unk80058EA0 *)Unk8025DF80::fn_8025DFD0()->fn_8025DFC0(sizeof(Unk80058EA0));
    if (lbl_8063F0C0 == NULL) {
        lbl_8063F0C0 = (PCStorage *)Unk8025DF80::fn_8025DFD0()->fn_8025DFC0(sizeof(PCStorage));
    }
    arg0->_18A4 = lbl_8063F0C0;
    fn_80165960(arg0);
}

// TODO Name: whether the party, the bag and the trainer have been received
BOOL fn_8016592C(Unk80165894 *arg0) {
    if (arg0->_1888 && arg0->_1890 && arg0->_1898) {
        return TRUE;
    }
    return FALSE;
}

// TODO Name: clears the object; sets _864 when a buffer is missing
void fn_80165960(Unk80165894 *arg0) {
    memset(&arg0->_02, 0, sizeof(arg0->_02));
    memset(arg0->_008, 0, sizeof(arg0->_008));
    arg0->_854 = 0;
    arg0->_858._0 = 0;
    arg0->_858._4 = 0;
    arg0->_860 = -1;
    arg0->_864 = FALSE;
    arg0->_86C = 0;
    fn_80166C24(arg0);
    fn_80166C94(arg0);
    fn_80166D04(arg0);
    arg0->_874 = 0;
    arg0->_878 = NULL;
    if (arg0->_188C != NULL) {
        arg0->_1888 = FALSE;
        arg0->_1884 = 0;
        memset(arg0->_188C, 0, sizeof(*arg0->_188C));
        if (arg0->_1894 != NULL) {
            arg0->_1890 = FALSE;
            memset(arg0->_1894, 0, sizeof(*arg0->_1894));
            if (arg0->_189C != NULL) {
                arg0->_1898 = FALSE;
                memset(arg0->_189C, 0, sizeof(*arg0->_189C));
                if (arg0->_1880 != NULL) {
                    arg0->_187C = FALSE;
                    memset(arg0->_1880, 0, sizeof(*arg0->_1880));
                    arg0->_18A0 = FALSE;
                    return;
                }
            }
        }
    }
    arg0->_864 = TRUE;
}

// TODO Name: sets the connection and reads its address from the active object
void fn_80165A74(Unk80165894 *arg0, u16 arg1) {
    arg0->_00 = arg1;
    switch (Unk8025DF80::fn_8025DFD0()->fn_8025E0A8()) {
        case 1: Unk8025DF80::fn_8025DFD0()->fn_8025E30C()->fn_802672E0(arg0->_00, arg0->_02._0); break;
        case 2: Unk8025DF80::fn_8025DFD0()->fn_8025E314()->fn_802672E0(arg0->_00, arg0->_02._0); break;
        case 3: memset(&arg0->_02, 0, sizeof(arg0->_02)); break;
    }
}

// TODO Name: cancels the reception
void fn_80165B24(Unk80165894 *arg0) {
    if (arg0->_874 != 0) {
        gsapi::WiFi *active = Unk8025DF80::fn_8025DFD0()->fn_8025E2B8();
        if (active != NULL) {
            active->fn_802604F8(arg0->_874);
        }
        arg0->_874 = 0;
    }
    freeBoxData(arg0);
}

// TODO Name: reads "pseudo:config/version", such as "2007-09-14 10:28:31 EU;lang=1;sclang=1"; returns the date as a
// number, or -1
s32 fn_80165BA4(const char *text, s32 *region, s32 *language) {
    s32 date = 0;
    s32 regionValue = -1;
    s32 languageValue = 0;
    s32 digitCount = 0;
    for (const char *c = text; isdigit(*c) || *c == '-'; c++) {
        const char digit = *c;
        if (isdigit(digit)) {
            date = date * 10 + (digit - '0');
            digitCount++;
        }
    }
    if (digitCount != 8) {
        date = -1;
    }

    const char *end = text + strlen(text);
    const char *const options = strchr(text, ';');
    const char *option = options;
    if (options != NULL) {
        end = options;
    }
    if ((u32)(end - text) >= 3) {
        if (strncmp(end - 3, " US", 3) == 0) {
            regionValue = 1;
        } else if (strncmp(end - 3, " EU", 3) == 0) {
            regionValue = 2;
        } else {
            regionValue = 0;
        }
    }

    while (option != NULL) {
        if (strncmp(option + 1, "lang=", 5) == 0) {
            for (const char *c = option + 6; isdigit(*c); c++) {
                languageValue = languageValue * 10 + (*c - '0');
            }
        }
        option = strchr(option + 1, ';');
    }

    if (region != NULL) {
        *region = regionValue;
    }
    if (language != NULL) {
        *language = languageValue;
    }
    return date;
}

// Between equal values, the console with the higher number counts as the lower one. fn_80163384 is the number of this
// console, arg0->_00 the one of the other.
static inline BOOL isReceivedLower(u32 received, u32 own, Unk80165894 *arg0) {
    if (received == own) {
        if (fn_80163384() < arg0->_00) {
            return TRUE;
        }
        return FALSE;
    }
    return received < own;
}

// TODO Name: the name of the data that fn_80166630 requests first, NULL after the last; with arg2, also reads the
// received data
const char *fn_80165DDC(Unk80165894 *arg0, s32 arg1, BOOL arg2) {
    const char *name = NULL;
    switch (arg1) {
        case 0:
            name = "pseudo:battle/battlepass";
            if (arg2) {
                memcpy(arg0->_1880, arg0->_87C, sizeof(*arg0->_1880));
                arg0->_187C = TRUE;
                switch (fn_80162A90(0x268)) {
                    case 0:
                        fn_80168B6C(fn_801689A0());
                        fn_80163CB4(arg0->_1880);
                        break;
                    case 1: arg0->_860 = 0; break;
                }
            }
            break;
        case 1:
            name = "pseudo:config/version";
            if (arg2) {
                arg0->_848 = fn_80165BA4((const char *)arg0->_87C, &arg0->_84C, &arg0->_850);
            }
            break;
        case 2:
            name = "pseudo:battle/params";
            if (arg2) {
                memcpy(&arg0->_858, arg0->_87C, sizeof(arg0->_858));
            }
            break;
        case 3:
            name = "pseudo:config/protocol";
            if (arg2) {
                u32 received;
                memcpy(&received, arg0->_87C, sizeof(received));
                u32 own = fn_801687D0();
                if (isReceivedLower(received, own, arg0)) {
                    fn_80168798();
                } else {
                    fn_801687A4();
                }
                if (fn_80163384() < arg0->_00) {
                    fn_801687B0();
                } else {
                    fn_801687BC();
                }
                arg0->_854 = received;
            }
            break;
    }
    return name;
}

// TODO Name: the name of the data that fn_80166630 requests last, "" for data that has already been received and NULL
// after the last; with arg2, also reads the received data
const char *fn_80165F80(Unk80165894 *arg0, s32 arg1, BOOL arg2) {
    const char *name = NULL;
    switch (arg1) {
        case 0:
            if (arg0->_187C) {
                name = "";
            } else {
                name = "pseudo:battle/battlepass";
                if (arg2) {
                    memcpy(arg0->_1880, arg0->_87C, sizeof(*arg0->_1880));
                    arg0->_187C = TRUE;
                }
            }
            break;
    }
    return name;
}

// TODO Name: the name of the data that fn_80166210 requests, NULL after the last; with arg2, also reads the received
// data
const char *fn_80166000(Unk80165894 *arg0, s32 arg1, BOOL arg2) {
    const char *name = NULL;
    switch (arg1) {
        case 0:
            name = "pseudo:savedata/PLAYER_DATA";
            if (arg2) {
                TrainerInfo_FromDS((TrainerInfo *)&arg0->_87C[4], arg0->_189C);
                arg0->_1898 = TRUE;
            }
            break;
        case 1:
            name = "pseudo:savedata/TEMOTI_POKE";
            if (arg2) {
                arg0->_1884 = DSParty_CountValidPokemon((DSParty *)arg0->_87C);
                Party_FromDS((DSParty *)arg0->_87C, arg0->_188C);
                arg0->_1888 = TRUE;
            }
            break;
        case 2:
            name = "pseudo:savedata/TEMOTI_ITEM";
            if (arg2) {
                Bag_FromDS((Bag *)arg0->_87C, arg0->_1894);
                arg0->_1890 = TRUE;
            }
            break;
    }
    return name;
}

// TODO Name: runs the state of the object for the active gsapi::WiFi object
void fn_801660D8(Unk80165894 *arg0) {
    if (Unk8025DF80::fn_8025DFD0()->fn_8025E2B8() == NULL) {
        return;
    }
    switch (Unk8025DF80::fn_8025DFD0()->fn_8025E0A8()) {
        case 1: fn_80166210(arg0); break;
        case 2: fn_8016615C(arg0); break;
        case 3: fn_80166630(arg0); break;
    }
}

// TODO Name: state function for gsapi::WiFiMPDL
void fn_8016615C(Unk80165894 *arg0) {
    switch (arg0->_86C) {
        case 0:
            if (fn_80162B70() == 1) {
                if (Unk8025DF80::fn_8025DFD0()->fn_8025E314()->fn_80262FEC(arg0->_00)) {
                    memcpy(arg0->_189C, &fn_80165534(&arg0->_02)->_0C, sizeof(*arg0->_189C));
                } else {
                    fn_801657F0(&arg0->_02);
                }
                arg0->_1898 = TRUE;
            }
            if (fn_80162B70() == 2) {
                fn_80164D04();
            }
            arg0->_86C++;
            break;
        case 1: break;
    }
}

// TODO Name: state function for gsapi::WiFiMP: requests the data of fn_80166000, then the boxes
void fn_80166210(Unk80165894 *arg0) {
    if (arg0->_864) {
        Unk8025DF80::fn_8025DFD0()->fn_8025E30C()->fn_802671E4(arg0->_00);
        return;
    }
    if (Unk8025DF80::fn_8025DFD0()->fn_8025E30C()->fn_8025E938(arg0->_00) > 30) {
        Unk8025DF80::fn_8025DFD0()->fn_8025E30C()->fn_802671E4(arg0->_00);
        return;
    }
    switch (arg0->_86C) {
        case 0:
            arg0->_868 = (s32)(0.5f + 120.0f * lbl_8063D988);
            arg0->_870 = 0;
            arg0->_86C++;
            break;
        case 1:
            if (arg0->_868-- < 0) {
                arg0->_86C++;
            }
            break;
        case 2:  arg0->_86C = 10; break;
        case 10: {
            const char *name = fn_80166000(arg0, arg0->_870, FALSE);
            if (name == NULL) {
                arg0->_86C = 20;
                break;
            }
            arg0->_874 = Unk8025DF80::fn_8025DFD0()->fn_8025E30C()->fn_802604FC(arg0->_00, name);
            if (Unk8025DF80::fn_8025DFD0()->fn_8025E30C()->fn_80260580(arg0->_874, arg0->_87C, sizeof(arg0->_87C)) <
                0) {
                Unk8025DF80::fn_8025DFD0()->fn_8025E30C()->fn_802604F8(arg0->_874);
                arg0->_874 = 0;
                arg0->_864 = TRUE;
            }
            arg0->_86C++;
            break;
        }
        case 11:
            if (Unk8025DF80::fn_8025DFD0()->fn_8025E30C()->fn_80260458(arg0->_874)) {
                break;
            }
            fn_80166000(arg0, arg0->_870, FALSE);
            if (Unk8025DF80::fn_8025DFD0()->fn_8025E30C()->fn_8026049C(arg0->_874) <= 0) {
                arg0->_864 = TRUE;
            } else {
                fn_80166000(arg0, arg0->_870, TRUE);
            }
            Unk8025DF80::fn_8025DFD0()->fn_8025E30C()->fn_802604F8(arg0->_874);
            arg0->_874 = 0;
            arg0->_870++;
            arg0->_86C--;
            break;
        case 20:
            arg0->_86C++;
            if (arg0->_1898) {
                memcpy(&fn_80165534(&arg0->_02)->_0C, arg0->_189C, sizeof(*arg0->_189C));
            }
            break;
        case 21: {
            if (fn_80162B70() != 2) {
                arg0->_86C = 30;
                break;
            }
            const char *name = "pseudo:savedata/BOXDATA";
            arg0->_874 = Unk8025DF80::fn_8025DFD0()->fn_8025E30C()->fn_802604FC(arg0->_00, name);
            freeBoxData(arg0);
            arg0->_878 = Unk8025DF80::fn_8025DFD0()->fn_8025DFC0(BOX_DATA_SIZE);
            if (Unk8025DF80::fn_8025DFD0()->fn_8025E30C()->fn_80260580(arg0->_874, arg0->_878, BOX_DATA_SIZE) < 0) {
                Unk8025DF80::fn_8025DFD0()->fn_8025E30C()->fn_802604F8(arg0->_874);
                arg0->_874 = 0;
                freeBoxData(arg0);
                arg0->_864 = TRUE;
                arg0->_86C = 30;
                break;
            }
            arg0->_86C++;
            break;
        }
        case 22:
            if (Unk8025DF80::fn_8025DFD0()->fn_8025E30C()->fn_80260458(arg0->_874)) {
                break;
            }
            if (Unk8025DF80::fn_8025DFD0()->fn_8025E30C()->fn_8026049C(arg0->_874) <= 0) {
                arg0->_864 = TRUE;
            } else {
                PCStorage_FromDS((DSPCStorage *)arg0->_878, arg0->_18A4);
                arg0->_18A0 = TRUE;
            }
            Unk8025DF80::fn_8025DFD0()->fn_8025E30C()->fn_802604F8(arg0->_874);
            arg0->_874 = 0;
            freeBoxData(arg0);
            arg0->_86C++;
            break;
        case 23: arg0->_86C = 30; break;
        case 30: break;
    }
}

// TODO Name: state function for gsapi::WiFiNetwork: requests the data of fn_80165DDC, then of fn_80165F80
void fn_80166630(Unk80165894 *arg0) {
    if (arg0->_864) {
        Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_802671E4(arg0->_00);
        return;
    }
    if (Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_8025E938(arg0->_00) > 30) {
        Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_802671E4(arg0->_00);
        return;
    }
    switch (arg0->_86C) {
        case 0:
            arg0->_868 = (s32)(0.5f + 30.0f * lbl_8063D988);
            arg0->_870 = 0;
            arg0->_86C++;
            break;
        case 1:
            if (arg0->_868-- < 0) {
                arg0->_86C++;
            }
            break;
        case 2:  arg0->_86C = 10; break;
        case 10: {
            const char *name = fn_80165DDC(arg0, arg0->_870, FALSE);
            if (name == NULL) {
                arg0->_86C = 20;
                break;
            }
            arg0->_874 = Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_802604FC(arg0->_00, name);
            if (Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_80260580(arg0->_874, arg0->_87C, sizeof(arg0->_87C)) <
                0) {
                Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_802604F8(arg0->_874);
                arg0->_874 = 0;
                arg0->_864 = TRUE;
            }
            arg0->_86C++;
            break;
        }
        case 11:
            if (Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_80260458(arg0->_874)) {
                break;
            }
            fn_80165DDC(arg0, arg0->_870, FALSE);
            if (Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_8026049C(arg0->_874) <= 0) {
                arg0->_864 = TRUE;
            } else {
                fn_80165DDC(arg0, arg0->_870, TRUE);
            }
            Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_802604F8(arg0->_874);
            arg0->_874 = 0;
            arg0->_870++;
            arg0->_86C--;
            break;
        case 20: arg0->_86C++; break;
        case 21: arg0->_86C = 30; break;
        case 30: arg0->_86C = 100; break;
        case 100:
            arg0->_870 = 0;
            arg0->_86C++;
            break;
        case 101: {
            const char *name = fn_80165F80(arg0, arg0->_870, FALSE);
            if (name == NULL) {
                arg0->_870 = 0;
                arg0->_86C = 110;
                break;
            }
            if (*name == '\0') {
                arg0->_870++;
                break;
            }
            arg0->_874 = Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_802604FC(arg0->_00, name);
            if (Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_80260580(arg0->_874, arg0->_87C, sizeof(arg0->_87C)) <
                0) {
                Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_802604F8(arg0->_874);
                arg0->_874 = 0;
                arg0->_864 = TRUE;
            }
            arg0->_86C++;
            break;
        }
        case 102:
            if (Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_80260458(arg0->_874)) {
                break;
            }
            fn_80165F80(arg0, arg0->_870, FALSE);
            if (Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_8026049C(arg0->_874) <= 0) {
                arg0->_864 = TRUE;
            } else {
                fn_80165F80(arg0, arg0->_870, TRUE);
            }
            Unk8025DF80::fn_8025DFD0()->fn_8025E31C()->fn_802604F8(arg0->_874);
            arg0->_874 = 0;
            arg0->_870++;
            arg0->_86C--;
            break;
        case 110: arg0->_86C = 999; break;
        case 999:
        default:  arg0->_86C = 100; break;
    }
}

// TODO Name: called by 8016A25C, and by fn_80164518 when data could not be sent to the connection
void fn_80166AA0(Unk80165894 *arg0) {
    arg0->_864 = TRUE;
}

// TODO Name: the address that fn_80165A74 reads from the gsapi::WiFi object
Unk801639A0 *fn_80166AAC(Unk80165894 *arg0) {
    return &arg0->_02;
}

// TODO Name
u32 fn_80166AB4(Unk80165894 *arg0) {
    return arg0->_854;
}

// TODO Name
u32 fn_80166ABC(Unk80165894 *arg0) {
    return arg0->_84C;
}

// TODO Name
u32 fn_80166AC4(Unk80165894 *arg0) {
    return arg0->_858._0;
}

// TODO Name
u32 fn_80166ACC(Unk80165894 *arg0) {
    return arg0->_858._4;
}

// TODO Name: the party received by fn_80166000, or NULL
Party *fn_80166AD4(Unk80165894 *arg0) {
    if (arg0->_1888) {
        return arg0->_188C;
    }
    return NULL;
}

// TODO Name: whether the received party has a valid Pokemon
BOOL fn_80166AF0(Unk80165894 *arg0) {
    return arg0->_1884 != 0;
}

// TODO Name: the trainer received by fn_80166000 or found by fn_8016615C, or NULL
TrainerInfo *fn_80166B04(Unk80165894 *arg0) {
    if (arg0->_1898) {
        return arg0->_189C;
    }
    return NULL;
}

// TODO Name: the boxes received by fn_80166210, or NULL
PCStorage *fn_80166B20(Unk80165894 *arg0) {
    if (arg0->_18A0) {
        return arg0->_18A4;
    }
    return NULL;
}

// TODO Name: sends "pseudo:init"
void fn_80166B3C(Unk80165894 *arg0) {
    s32 player = fn_80163B30(arg0->_00);
    u32 data = 0;
    if (player >= 0) {
        fn_80164824(player, "pseudo:init", &data, sizeof(data));
    }
}

// TODO Name: sends "pseudo:exit"
void fn_80166B84(Unk80165894 *arg0) {
    s32 player = fn_80163B30(arg0->_00);
    u32 data = 0;
    if (player >= 0) {
        fn_80164824(player, "pseudo:exit", &data, sizeof(data));
    }
}

// TODO Name: sends "pseudo:dataerror"
void fn_80166BCC(Unk80165894 *arg0) {
    s32 player = fn_80163B30(arg0->_00);
    u32 data = 0;
    if (player >= 0) {
        fn_80164824(player, "pseudo:dataerror", &data, sizeof(data));
    }
}

// TODO Name: called by fn_80167820 with the received value, and by fn_80167BAC with -1 before a command is sent
void fn_80166C14(Unk80165894 *arg0, u32 arg1) {
    arg0->_1968 = arg1;
}

// TODO Name: only called by fn_80167C4C
u32 fn_80166C1C(Unk80165894 *arg0) {
    return arg0->_1968;
}

// TODO Name: called by fn_80168148 and fn_80165960
void fn_80166C24(Unk80165894 *arg0) {
    arg0->_18C4 = FALSE;
    memset(arg0->_18C8, 0, sizeof(arg0->_18C8));
}

// TODO Name: called by fn_80167874 and fn_80167994
void fn_80166C3C(Unk80165894 *arg0, const void *arg1) {
    memcpy(arg0->_18C8, arg1, sizeof(arg0->_18C8));
    arg0->_18C4 = TRUE;
}

// TODO Name: only called by fn_80168148
u8 *fn_80166C78(Unk80165894 *arg0) {
    if (arg0->_18C4) {
        return arg0->_18C8;
    }
    return NULL;
}

// TODO Name: called by fn_80168224 and fn_80165960
void fn_80166C94(Unk80165894 *arg0) {
    arg0->_18D4 = FALSE;
    memset(arg0->_18D8, 0, sizeof(arg0->_18D8));
}

// TODO Name: only called by fn_801678B4
void fn_80166CAC(Unk80165894 *arg0, const void *arg1) {
    memcpy(arg0->_18D8, arg1, sizeof(arg0->_18D8));
    arg0->_18D4 = TRUE;
}

// TODO Name: only called by fn_80168224
u8 *fn_80166CE8(Unk80165894 *arg0) {
    if (arg0->_18D4) {
        return arg0->_18D8;
    }
    return NULL;
}

// TODO Name: only called by fn_80165960
void fn_80166D04(Unk80165894 *arg0) {
    memset(arg0->_1958, 0, sizeof(arg0->_1958));
}

// TODO Name: only called by fn_801678F4
void fn_80166D14(Unk80165894 *arg0, const void *arg1) {
    memcpy(arg0->_1958, arg1, sizeof(arg0->_1958));
}

// TODO Name: the battle pass received by fn_80165DDC, or NULL
Unk80058EA0 *fn_80166D20(Unk80165894 *arg0) {
    if (arg0->_187C) {
        return arg0->_1880;
    }
    return NULL;
}

// TODO Name: called by fn_80167934 with the received result of the check started by fn_80163CB4
void fn_80166D3C(Unk80165894 *arg0, s32 arg1) {
    arg0->_860 = arg1;
}

// TODO Name
s32 fn_80166D44(Unk80165894 *arg0) {
    return arg0->_860;
}
