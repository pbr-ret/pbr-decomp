#include ".unsorted/8016A25C.hpp"

#include ".unsorted/8000ADC0.hpp"
#include ".unsorted/80025390.hpp"
#include ".unsorted/80035CB0.hpp"
#include ".unsorted/80036F88.hpp"
#include ".unsorted/80044F28.hpp"
#include ".unsorted/8004D724.hpp"
#include ".unsorted/8004E9F0.hpp"
#include ".unsorted/800559D4.hpp"
#include ".unsorted/8005CEAC.hpp"
#include ".unsorted/8006E554.hpp"
#include ".unsorted/8011C974.hpp"
#include ".unsorted/80162784.hpp"
#include ".unsorted/80163674.hpp"
#include ".unsorted/80165534.hpp"
#include ".unsorted/801679F8.hpp"
#include ".unsorted/80168798.hpp"
#include ".unsorted/8016E2B8.hpp"
#include ".unsorted/8016EFCC.hpp"
#include ".unsorted/801708DC.hpp"
#include ".unsorted/80176EB4.hpp"
#include ".unsorted/8017B4B8.hpp"
#include ".unsorted/8017CC8C.hpp"
#include ".unsorted/801E07E8.hpp"
#include ".unsorted/80249D38.hpp"
#include ".unsorted/8038F1CC.hpp"
#include "ds/DSbridge.hpp"
#include "ds/battle/battle_constants.hpp"
#include "ds/battle/battle_display.hpp"
#include "ds/battle/battle_lib.hpp"
#include "ds/battle/battle_main.hpp"
#include "ds/battle/battle_system.hpp"
#include "ds/constants/moves.hpp"
#include "ds/party.hpp"
#include "ds/pokemon.hpp"
#include "gs/GScache.hpp"
#include "gs/GSfsys.hpp"
#include "gs/GSmem.hpp"
#include "gs/GSthread.hpp"

#include <revolution/os.h>
#include <string.h>

#include "common.hpp"

#define BATTLE_TYPE_UNK_12_19 (BATTLE_TYPE_UNK_12 | BATTLE_TYPE_UNK_19)
#define BATTLE_TYPE_UNK_13_18 (BATTLE_TYPE_UNK_13 | BATTLE_TYPE_UNK_18)

// TODO The file that fn_8016A25C loads from the archive 200.
// size: >= 0x34
struct Unk8016A25C {
    /* 0x00 */ u8 _unk00[0x8];
    /* 0x08 */ u32 _08; // Number of records
    /* 0x0C */ u8 _unk0C[0x4];
    /* 0x10 */ Unk8048CD90 _10[1];
};

/* 0x8048CD90 */ Unk8048CD90 lbl_8048CD90;
/* 0x8048CDB4 */ static Unk80170EE8 lbl_8048CDB4;

/* 0x8063F168 */ static s32 lbl_8063F168;
/* 0x8063F16C */ static Unk80176B1C *lbl_8063F16C;
/* 0x8063F170 */ s32 lbl_8063F170;
/* 0x8063F174 */ static s32 lbl_8063F174;
/* 0x8063F178 */ static s32 lbl_8063F178;
/* 0x8063F17C */ static s32 lbl_8063F17C; // Bytes allocated by fn_8016DF70 and fn_8016E008
/* 0x8063F180 */ static s32 lbl_8063F180; // Highest value of lbl_8063F17C
/* 0x8063F184 */ static u8 lbl_8063F184;
/* 0x8063F188 */ static u32 lbl_8063F188; // The battle type
/* 0x8063F18C */ static u32 lbl_8063F18C;
/* 0x8063F190 */ static u32 lbl_8063F190;
/* 0x8063F194 */ static s32 lbl_8063F194;
/* 0x8063F198 */ static s32 lbl_8063F198;
/* 0x8063F19C */ static u32 lbl_8063F19C;
/* 0x8063F1A0 */ static u8 lbl_8063F1A0[2];
/* 0x8063F1A4 */ static BOOL lbl_8063F1A4;
/* 0x8063F1A8 */ static BOOL lbl_8063F1A8;
/* 0x8063F1AC */ static BOOL lbl_8063F1AC;
/* 0x8063F1B0 */ static BOOL lbl_8063F1B0;
/* 0x8063F1B4 */ static s32 lbl_8063F1B4;
/* 0x8063F1B8 */ static BOOL lbl_8063F1B8;
/* 0x8063F1BC */ static BOOL lbl_8063F1BC;
/* 0x8063F1C0 */ static u8 lbl_8063F1C0;
/* 0x8063F1C4 */ static u8 lbl_8063F1C4[MAX_BATTLERS];

// TODO Name: prepares a battle and starts the DS battle application (called by fn_801698C0).
void fn_8016A25C() {
    u16 index;
    u8 isDouble;
    u8 level;
    fn_803AC820(NULL);
    lbl_8063F168 = 0;
    lbl_8063F16C = new Unk80176B1C();
    lbl_8063F174 = 0;
    Unk8011C974 *settings = fn_8011C974();
    if (fn_80162A90(0x39) == 0) {
        if (settings->_0010 == 1009) {
            level = 2;
        } else {
            level = 0;
        }
    } else {
        switch (settings->_0010) {
            case 1000: level = fn_80162A90(0x3E); break;
            case 1001: level = fn_80162A90(0x40); break;
            case 1002: level = fn_80162A90(0x42); break;
            case 1003: level = fn_80162A90(0x44); break;
            case 1004: level = fn_80162A90(0x46); break;
            case 1005: level = fn_80162A90(0x48); break;
            case 1006: level = fn_80162A90(0x4B); break;
            case 1007: level = fn_80162A90(0x4D); break;
            case 1008: level = fn_80162A90(0x4F); break;
            case 1009:
                switch (fn_80162A90(0x249)) {
                    case 0:  level = 3; break;
                    case 1:
                    case 2:  level = 4; break;
                    case 3:
                    case 4:  level = 5; break;
                    case 5:
                    case 6:  level = 6; break;
                    case 7:
                    case 8:  level = 7; break;
                    default: level = 7; break;
                }
                break;
            default: level = 0; break;
        }
    }
    if (level > 7) {
        level = 7;
    }
    if (settings->_0008 == 1 || settings->_0008 == 4) {
        isDouble = 1;
    } else {
        isDouble = 0;
    }
    GSfsys::loadFsys(200);
    u32 fileId;
    if (settings->_000c == 1) {
        fileId = 0x274C2E00;
    } else if (settings->_000c == 0 && lbl_8063CE34._60.fn_80398284(settings->_0118._0d) && !settings->_0000_27) {
        fileId = 0x274C2E00;
    } else {
        fileId = lbl_8063CE34._60.fn_803981D4(settings->_0118._0d, settings->_0118._0e);
    }
    if (settings->_000c == 1) {
        if (!isDouble) {
            index = level + 8;
        } else {
            index = level + 40;
        }
    } else {
        index = settings->_0118._00[isDouble];
    }
    Unk8016A25C *file = (Unk8016A25C *)GScache::getCachedFile(200, fileId);
    if (file != NULL && file->_08 != 0 && file->_08 >= index) {
        memcpy(&lbl_8048CD90, &file->_10[index], sizeof(lbl_8048CD90));
        lbl_8048CD90.flags |= 0x80000000;
    } else {
        memset(&lbl_8048CD90, 0, sizeof(lbl_8048CD90));
        lbl_8048CD90.flags |= 0x80000000;
    }
    GScache::freeFsysCacheEntries(200);
    GSfsys::fn_80249890(200);
    lbl_8063F188 = fn_803D9D1C();
    memset(&lbl_8048CDB4, 0, sizeof(lbl_8048CDB4));
    lbl_8063F1C8 = new Unk8016E2B8();
    fn_8016F230();
    fn_80035E40(fn_80035D9C(), 4);
    fn_8016FA30();
    lbl_8063F184 = 1;
    lbl_8063F16C->fn_80176B14(1);
    if (lbl_8063F188 & BATTLE_TYPE_UNK_13_18) {
        fn_8017B4CC();
    }
    lbl_8063F18C = 0;
    lbl_8063F190 = 0;
    lbl_8063F19C = 0;
    lbl_8063F1A4 = FALSE;
    lbl_8063F1A8 = FALSE;
    lbl_8063F1AC = FALSE;
    lbl_8063F1B4 = 0;
    lbl_8063F1B8 = FALSE;
    lbl_8063F1BC = FALSE;
    if (settings->_008a._08 != 0) {
        lbl_8063F19C |= 0x1;
    }
    if (settings->_008a._0a != 0) {
        lbl_8063F19C |= 0x4;
    }
}

// TODO Name: frees what fn_8016A25C created (called by fn_80169E8C).
void fn_8016A640() {
    fn_803AC5F0();
    if (lbl_8063F188 & BATTLE_TYPE_UNK_13_18) {
        fn_8017B518();
    }
    fn_8016F314();
    fn_803D9D7C();
    Unk8063EAB8 *field = fn_80045590();
    if (field != NULL) {
        fn_800456BC(field);
    }
    if (lbl_8063F16C != NULL) {
        delete lbl_8063F16C;
        lbl_8063F16C = NULL;
    }
    if (lbl_8063F1C8 != NULL) {
        delete lbl_8063F1C8;
    }
}

// TODO Name: sets the trainers of the field (called by fn_801698C0).
void fn_8016A6BC(s32 arg0) {
    Unk8063EAB8 *field = fn_80045590();
    Unk80035CB0 *battle = fn_80035D9C();
    Unk8011C974 *settings = fn_8011C974();
    if (field == NULL || battle == NULL || settings == NULL) {
        return;
    }
    fn_80035E58(battle);
    s32 count;
    if (fn_80035E68(battle) == 2) {
        count = 2;
    } else {
        count = 4;
    }
    for (s32 i = 0; i < count; i++) {
        Unk80058EA0 *trainer;
        if (i & 1) {
            trainer = &settings->_1224[(i >> 1) & 1];
        } else {
            trainer = &settings->_044c[(i >> 1) & 1];
        }
        if (!trainer->_545_4) {
            fn_8004577C(field, i, 1, arg0, 0, NULL);
        } else {
            fn_8004577C(field, i, trainer->_000._020._0, arg0, (s8)trainer->_000._1ee, trainer->_000._020._2);
        }
    }
    GSthreadManager::sInstance->sleepCurrentThread();
    fn_80045CFC(field, 1);
}

// TODO Name: the thread of a battle, created by fn_801698C0. It takes the events of the DS battle one by one, shows
// them and gives the choices of the players back.
void *fn_8016A7E0(void *arg0) {
    u16 kind;
    s32 battler;
    s32 event;
    Unk80035CB0 *battle = fn_80035D9C();
    OSInitFastCast();
    lbl_8063F170 = 5;
    lbl_8063F178 = -1;
    lbl_8048CDB4._1A = 0;
    if (lbl_8063F19C & 0x4) {
        fn_800584E8();
        lbl_8063F19C |= 0x8;
    }
    while (fn_80035E38(battle) == 4) {
        if (lbl_8063F168 == 0) {
            lbl_8063F168 = 1;
        }
        event = 0;
        while (event == 0) {
            if (lbl_8063F188 & BATTLE_TYPE_UNK_18) {
                event = fn_8016C244();
            } else if (lbl_8063F188 & BATTLE_TYPE_UNK_13) {
                event = fn_8016C178();
            } else {
                event = fn_8016C100();
            }
        }
        if ((lbl_8063F19C & 0x2) && (lbl_8063F188 & BATTLE_TYPE_UNK_12_19) != BATTLE_TYPE_UNK_12_19 && event != 0x87 &&
            event != 0x86 && !(lbl_8063F19C & 0x50) && fn_80058660()) {
            fn_800583F4();
            fn_80058408();
            if (lbl_8063F188 & BATTLE_TYPE_UNK_13_18) {
                lbl_8063F19C |= 0x50;
            } else {
                lbl_8063F19C |= 0xF0;
            }
            if (lbl_8063F188 & BATTLE_TYPE_UNK_18) {
                fn_8017C47C(0x84);
                fn_8016C914();
                lbl_8063F18C = 0xFF;
                lbl_8063F19C &= ~0xF2;
                continue;
            }
            if (lbl_8063F188 & BATTLE_TYPE_UNK_13) {
                fn_8016DC10(0x83, 0, 0);
                fn_8016C914();
            }
            if (lbl_8063F188 & BATTLE_TYPE_UNK_11) {
                lbl_8063F19C &= ~0x2;
                if (fn_8016E0EC()) {
                    event = 0x86;
                } else {
                    fn_8016DC8C();
                }
            }
        }
        if ((lbl_8063F19C & 0x2) && (lbl_8063F188 & BATTLE_TYPE_UNK_12_19) == BATTLE_TYPE_UNK_12_19 && fn_80058660()) {
            lbl_8063F19C &= ~0x2;
            fn_800583F4();
            fn_80058408();
            if (lbl_8063F19C & 0x200) {
                lbl_8063F19C |= 0x50;
                lbl_8063F19C &= ~0x200;
            } else {
                lbl_8063F19C |= 0xA0;
                lbl_8063F19C &= ~0x400;
            }
        }
        switch (event) {
            case 2: break;
            case 6:
                if (lbl_8063F188 & BATTLE_TYPE_UNK_13) {
                    u8 result = BattleSystem_GetResultMask(fn_803AC828());
                    if ((result & BATTLE_RESULT_DRAW) != BATTLE_RESULT_DRAW) {
                        result ^= BATTLE_RESULT_DRAW;
                    }
                    fn_8016DC10(6, result, 0);
                }
                if (lbl_8063F188 & BATTLE_TYPE_UNK_18) {
                    u8 result = fn_8017B524(0);
                    BattleSystem_SetResultMask(fn_803AC828(), result);
                }
                if (!lbl_8063F1B8) {
                    fn_8016D360(0);
                }
                fn_80035E40(battle, 5);
                break;
            case 5:
                lbl_8048CDB4._1A &= ~0x3;
                fn_8016D360(0);
                fn_800217CC(fn_8000C7E8(), 2, 0);
                if ((lbl_8063F19C & 0x8) && fn_80058610()) {
                    u8 result = fn_8016DE2C();
                    BattleSystem_SetResultMask(fn_803AC828(), result);
                    lbl_8063F19C |= 0x100;
                }
                break;
            case 10:
                fn_8016D360(1);
                lbl_8048CDB4._1A |= 0x2;
                break;
            case 8:
                if (!(lbl_8048CDB4._1A & 0x1) && fn_803C9110() == 0) {
                    fn_8016D360(0);
                } else {
                    fn_8016D360(1);
                }
                break;
            case 3:
                if (lbl_8063F188 & BATTLE_TYPE_UNK_13) {
                    fn_8016DC10(0x81, 0, 0);
                }
                if ((lbl_8063F188 & BATTLE_TYPE_UNK_12_19) == BATTLE_TYPE_UNK_12_19 && lbl_8063F1A8) {
                    break;
                }
                fn_8016D360(0);
                for (s32 i = 0; i < MAX_BATTLERS; i++) {
                    if (lbl_8063F1C8->_10[i] != 0 && lbl_8063F1C8->_10[i] < 0x80) {
                        if (lbl_8063F19C & (0x10 << i)) {
                            fn_8016D5B0(event, i);
                        } else {
                            lbl_8063F170 = 3;
                            fn_8016C980(i);
                        }
                    }
                }
                break;
            case 9:
                while (TRUE) {
                    if (!fn_801E07E8()) {
                        break;
                    }
                    GSthreadManager::sInstance->sleepCurrentThread();
                }
                for (battler = 0; battler < MAX_BATTLERS; battler++) {
                    if (lbl_8063F19C & (0x10 << battler)) {
                        fn_8016D5B0(event, battler);
                        continue;
                    }
                    s32 choice = 0;
                    if (lbl_8063F1C8->_10[battler] == 0xFD) {
                        if (lbl_8063F188 & BATTLE_TYPE_UNK_11) {
                            GSthreadManager::sInstance->sleepCurrentThread();
                            u32 key = fn_80167C4C((lbl_8063F188 & BATTLE_TYPE_2vs2) ? battler : battler & 1);
                            if (key == 7) {
                                BattleSystem_SetResultMask(fn_803AC828(), 7);
                            }
                            if (key == 0xF5FA) {
                                lbl_8063F1C8->_10[battler] = lbl_8063F1C8->_20[battler];
                                lbl_8063F1C8->_74[battler] = 1;
                                lbl_8063F170 = 3;
                                fn_8016C980(battler);
                            }
                        } else if (fn_8016C8A4(fn_803C92C8(lbl_8063F188, battler)) == 0xF5FA) {
                            lbl_8063F1C8->_10[battler] = lbl_8063F1C8->_20[battler];
                            lbl_8063F170 = 3;
                            fn_8016C980(battler);
                        }
                    } else if (lbl_8063F1C8->_10[battler] == 0xFE) {
                        if ((lbl_8063F188 & BATTLE_TYPE_UNK_13) && (battler & 1)) {
                            GSthreadManager::sInstance->sleepCurrentThread();
                            s32 received = fn_8017C514();
                            if (received == 0) {
                                continue;
                            }
                            switch (received) {
                                case 0x84: lbl_8063F19C |= 0xA0; break;
                                default:
                                    if (lbl_8063F1C8->_10[battler] == 0xFF && lbl_8063F1C8->_20[battler] == 4 &&
                                        !(lbl_8048CDB4._1A & 0x4) && (lbl_8048CDB4._1A & 0x8)) {
                                        fn_8005D78C(0, 0x13, 0xF, 0);
                                        lbl_8048CDB4._1A &= ~0x8;
                                        fn_8016DC10(0x85, 0, 0);
                                    }
                                    break;
                            }
                            continue;
                        }
                        u32 key = fn_8016C8A4(fn_803C92C8(lbl_8063F188, battler));
                        if (key == 7) {
                            BattleSystem_SetResultMask(fn_803AC828(), 7);
                            break;
                        }
                        if (key + 1 == 0) {
                            continue;
                        }
                        kind = key & 0xFF00;
                        u8 code = key;
                        switch (kind) {
                            case 0xF000:
                                switch (code) {
                                    case 0xFB: choice = 0xFF; break;
                                    case 0xFC: choice = 1; break;
                                    case 0xFD: choice = 3; break;
                                    case 0xFE:
                                        choice = 4;
                                        if ((lbl_8063F188 & BATTLE_TYPE_UNK_12_19) == BATTLE_TYPE_UNK_12_19 &&
                                            !(battler & 1)) {
                                            lbl_8063F1A4 = TRUE;
                                        }
                                        lbl_8063F1B8 = TRUE;
                                        break;
                                }
                                break;
                            case 0xF100:
                                if (code == 0xFB) {
                                    choice = 0xFF;
                                } else {
                                    choice = code + 1;
                                }
                                break;
                            case 0xF200:
                                if (code == 0xFB) {
                                    choice = 0xFF;
                                } else {
                                    for (choice = 0; choice < MAX_BATTLERS; choice++) {
                                        if (code & (1 << choice)) {
                                            break;
                                        }
                                    }
                                    if (choice >= MAX_BATTLERS) {
                                        choice = 0;
                                    }
                                    if ((battler & 1) || (lbl_8063F188 & BATTLE_TYPE_UNK_18)) {
                                        choice ^= 1;
                                    }
                                    choice++;
                                }
                                break;
                            case 0xF300:
                                if (code == 0xFB) {
                                    choice = 0xFF;
                                } else {
                                    BattlePartyContext *battlePartyCtx =
                                        (BattlePartyContext *)lbl_8063F1C8->_30[battler];
                                    s32 message;
                                    choice = code;
                                    if (lbl_8063F188 & BATTLE_TYPE_UNK_18) {
                                        message = fn_8016DA58(code, battlePartyCtx);
                                    } else {
                                        message = fn_8016D948(code, battlePartyCtx);
                                    }
                                    if (message != 0) {
                                        if (lbl_8063F188 & BATTLE_TYPE_UNK_11) {
                                            Pokemon *mon = NULL;
                                            if (message != 0x505A) {
                                                mon = BattleSystem_GetPartyPokemon(
                                                    battlePartyCtx->battleSys,
                                                    battler,
                                                    battlePartyCtx->pokemonPartySlots[battlePartyCtx->_0D]);
                                            }
                                            if (fn_80177A5C(battlePartyCtx->battleSys, (u8)battler, message, mon) ==
                                                7) {
                                                BattleSystem_SetResultMask(fn_803AC828(), 7);
                                            }
                                        } else {
                                            fn_8005D78C(battler & 1, 9, message, battlePartyCtx->_0D);
                                        }
                                        choice = -1;
                                    } else {
                                        if (!(lbl_8048CDB4._1A & 0x4) && (lbl_8063F19C & 0x2)) {
                                            if (lbl_8063F188 & BATTLE_TYPE_UNK_11) {
                                                u8 others = lbl_8048CDB4._1A & ~(0x8 << (battler & 1));
                                                if (!(others & 0x78)) {
                                                    fn_800583F4();
                                                    fn_80058408();
                                                    lbl_8063F19C &= ~0x202;
                                                }
                                            } else {
                                                fn_800583F4();
                                                fn_80058408();
                                                lbl_8063F19C &= ~0x202;
                                            }
                                        }
                                        if (lbl_8063F188 & BATTLE_TYPE_UNK_11) {
                                            s32 trainer = (lbl_8063F188 & BATTLE_TYPE_2vs2) ? battler : battler & 1;
                                            fn_80177BD4((u8)trainer, 0);
                                            if (lbl_8048CDB4._1A & 0x78) {
                                                fn_8016DBD4(trainer);
                                                if (fn_80177BDC(trainer, 9) == 7) {
                                                    BattleSystem_SetResultMask(fn_803AC828(), 7);
                                                }
                                            }
                                        } else if ((lbl_8063F188 & BATTLE_TYPE_UNK_12_19) == BATTLE_TYPE_UNK_12_19 &&
                                                   !(lbl_8048CDB4._1A & 0x4)) {
                                            fn_8016C914();
                                            if (lbl_8063F1A8) {
                                                lbl_8063F1A8 = FALSE;
                                                lbl_8063F1AC = TRUE;
                                            }
                                        } else {
                                            s32 trainer = battler & 1;
                                            fn_8005D78C(trainer, 0xB, 0xF, 0);
                                            do {
                                                GSthreadManager::sInstance->sleepCurrentThread();
                                            } while (fn_8005EC20(trainer) != 0xF5FA);
                                        }
                                    }
                                }
                                break;
                            case 0xF400: break;
                        }
                        if (choice < 0) {
                            lbl_8063F1C8->_10[battler] = 0xFD;
                            continue;
                        }
                        lbl_8063F1C8->_00[battler] = choice;
                        lbl_8063F1C8->_10[battler] = 0xFF;
                        if (lbl_8063F1A4 && !(battler & 1)) {
                            lbl_8063F1C8->_00[1] = 4;
                            lbl_8063F1C8->_10[1] = 0xFF;
                            if (lbl_8063F188 & BATTLE_TYPE_DOUBLES) {
                                lbl_8063F1C8->_00[3] = 4;
                                lbl_8063F1C8->_10[3] = 0xFF;
                            }
                        }
                        if (lbl_8063F188 & BATTLE_TYPE_UNK_18) {
                            fn_8017C47C(9);
                            lbl_8063F18C = 0;
                            if (kind == 0xF200 && choice != 0xFF) {
                                fn_8005D78C(0, 0x11, 0xF, 0);
                            }
                            if (lbl_8063F19C & 0x2) {
                                fn_800584C0();
                            }
                        }
                        if ((lbl_8063F188 & BATTLE_TYPE_UNK_13) && kind == 0xF300 && (lbl_8048CDB4._1A & 0x10)) {
                            fn_8016DC10(0x83, 0, 0);
                            lbl_8048CDB4._1A &= ~0x10;
                        }
                    }
                }
                break;
            case 7:
                lbl_8048CDB4._1A |= 0x1;
                if (lbl_8063F188 & BATTLE_TYPE_UNK_18) {
                    fn_8016DDD8(fn_8017B524(0));
                }
                fn_8016FA44(fn_803C9110() + 1);
                fn_8016C914();
                lbl_8048CDB4._1A &= ~0x4;
                if (lbl_8063F19C & 0x2) {
                    fn_800583F4();
                    fn_80058408();
                    lbl_8063F19C &= ~0x602;
                }
                if (lbl_8063F19C & 0x1) {
                    lbl_8063F19C &= ~0xF0;
                }
                break;
            case 11:
                for (s32 i = 0; i < MAX_BATTLERS; i++) {
                    if (lbl_8063F1C8->_60[i]->_000 != 0) {
                        Unk8016E394 *message = lbl_8063F1C8->_60[i];
                        if (lbl_8063F188 & BATTLE_TYPE_UNK_11) {
                            if (!(lbl_8063F19C & 0xF0)) {
                                fn_80177080(lbl_8063F1C8->_70, message->_004._24, 0x104);
                                if (fn_80177A48(fn_803C92C8(lbl_8063F188, i), lbl_8063F1C8->_70, 4) == 7) {
                                    BattleSystem_SetResultMask(fn_803AC828(), 7);
                                }
                            }
                        } else if ((lbl_8063F188 & BATTLE_TYPE_UNK_13) && (i & 1)) {
                            if (!(lbl_8063F19C & 0x20)) {
                                fn_8016DC10(event, i, 0);
                            }
                            lbl_8063F1C8->_10[i] = 0xFF;
                        } else if (lbl_8063F19C & (0x10 << i)) {
                            fn_8016D5B0(event, i);
                            lbl_8063F1C8->_60[i]->_000 = 0;
                            continue;
                        } else {
                            fn_80177080(lbl_8063F1C8->_70, message->_004._24, 0x104);
                            fn_8005D7B4(i & 1, lbl_8063F1C8->_70);
                            if ((lbl_8063F19C & 0x1) || (lbl_8063F188 & BATTLE_TYPE_UNK_18)) {
                                for (s32 frame = 0; frame < 50; frame++) {
                                    GSthreadManager::sInstance->sleepCurrentThread();
                                }
                            }
                            if (lbl_8063F188 & BATTLE_TYPE_UNK_18) {
                                if (lbl_8063F19C & 0x2) {
                                    fn_800584D4();
                                }
                                if (lbl_8063F18C == 0) {
                                    lbl_8063F190 = 0;
                                    lbl_8063F18C = 0xC;
                                    lbl_8063F194 = i;
                                }
                                lbl_8063F1C8->_10[i] = 0xB;
                            }
                        }
                    }
                    lbl_8063F1C8->_60[i]->_000 = 0;
                }
                break;
            case 12:
                GSthreadManager::sInstance->sleepCurrentThread();
                for (s32 i = 0; i < MAX_BATTLERS; i++) {
                    if (lbl_8063F1C8->_10[i] == 0xB) {
                        if (lbl_8063F19C & (0x10 << i)) {
                            fn_8016D5B0(event, i);
                        } else if (lbl_8063F188 & BATTLE_TYPE_UNK_11) {
                            u32 key = fn_80167C4C((lbl_8063F188 & BATTLE_TYPE_2vs2) ? i : i & 1);
                            if (key == 7) {
                                BattleSystem_SetResultMask(fn_803AC828(), 7);
                            }
                            if (key == 0xF5FA) {
                                lbl_8063F1C8->_10[i] = 0xFF;
                            }
                        } else if (fn_8005EC20(i & 1) == 0xF5FA) {
                            if (lbl_8063F188 & BATTLE_TYPE_UNK_18) {
                                lbl_8063F18C = lbl_8063F190;
                                lbl_8063F190 = 0;
                                if (lbl_8063F18C != 0) {
                                    lbl_8063F1C8->_10[lbl_8063F194] = lbl_8063F198;
                                } else {
                                    lbl_8063F1C8->_10[i] = 0xFF;
                                }
                            } else {
                                lbl_8063F1C8->_10[i] = 0xFF;
                            }
                            if ((lbl_8063F188 & BATTLE_TYPE_UNK_12_19) == BATTLE_TYPE_UNK_12_19) {
                                lbl_8063F1B4 = i + 1;
                            }
                        }
                    }
                }
                break;
            case 13:
                for (s32 i = 0; i < MAX_BATTLERS; i++) {
                    if (lbl_8063F1C8->_78[i] != 0) {
                        if (lbl_8063F188 & BATTLE_TYPE_UNK_11) {
                            lbl_8063F1C8->_78[i] = 0;
                        } else if ((i & 1) && (lbl_8063F188 & BATTLE_TYPE_UNK_13)) {
                            if (!(lbl_8063F19C & (0x10 << i))) {
                                fn_8016DC10(event, 1, 0);
                            }
                            lbl_8063F1C8->_78[i] = 0;
                        } else {
                            lbl_8063F1C8->_78[i] = 0;
                            if (!(lbl_8063F19C & (0x10 << i))) {
                                fn_8005D78C(i & 1, 0xA, 0xF, 0);
                                do {
                                    GSthreadManager::sInstance->sleepCurrentThread();
                                } while (fn_8005EC20(i & 1) != 0xF5FA);
                            }
                        }
                    }
                }
                break;
            case 15:
                for (s32 frame = 0; frame < 100; frame++) {
                    if (!fn_802502E4(0x508A)) {
                        break;
                    }
                    GSthreadManager::sInstance->sleepCurrentThread();
                }
                if (lbl_8063F19C & 0x8) {
                    fn_800583A4();
                }
                if (lbl_8063F188 & BATTLE_TYPE_UNK_11) {
                    s32 count;
                    BattleSystem *battleSys = fn_803AC828();
                    count = 2;
                    if (lbl_8063F188 & BATTLE_TYPE_2vs2) {
                        count = 4;
                    }
                    for (s32 i = 0; i < count; i++) {
                        if (fn_80177580(battleSys, i, 0, 0, 1) == 7) {
                            BattleSystem_SetResultMask(fn_803AC828(), 7);
                            break;
                        }
                    }
                    fn_8005D78C(0, 0xD, 0xF, 0);
                }
                if (lbl_8063F188 & BATTLE_TYPE_UNK_13_18) {
                    fn_8005D78C(0, 0x12, 0xF, 0);
                }
                if (lbl_8063F188 & BATTLE_TYPE_UNK_13) {
                    fn_8016DC10(event, 1, 0);
                }
                lbl_8048CDB4._1A |= 0x4;
                if (lbl_8063F19C & 0x1) {
                    fn_80058580();
                    fn_800583E0();
                    lbl_8063F19C |= 0x2;
                    lbl_8063F19C &= ~0xF0;
                    if ((lbl_8063F188 & BATTLE_TYPE_UNK_12_19) == BATTLE_TYPE_UNK_12_19) {
                        lbl_8063F19C |= 0x200;
                    }
                }
                for (s32 i = 0; i < MAX_BATTLERS; i++) {
                    lbl_8063F1C8->_7C[i] = 0;
                    lbl_8063F1C8->_80[i] = 0;
                }
                lbl_8048CDB4._1A &= ~0x78;
                lbl_8063F1A0[1] = 0;
                lbl_8063F1A0[0] = 0;
                lbl_8063F1B0 = FALSE;
                lbl_8063F1BC = FALSE;
                break;
            case 14:
                if (lbl_8063F188 & BATTLE_TYPE_UNK_11) {
                    if (lbl_8063F188 & BATTLE_TYPE_2vs2) {
                        for (s32 i = 0; i < MAX_BATTLERS; i++) {
                            if (lbl_8063F1C8->_7C[i] == 1) {
                                fn_8005D78C(i, 0xE, 0, 0);
                                lbl_8063F1C8->_7C[i] = 2;
                                if (fn_80177BDC(i, 9) == 7) {
                                    BattleSystem_SetResultMask(fn_803AC828(), 7);
                                    break;
                                }
                            }
                        }
                    } else {
                        u32 ready = fn_8016D850();
                        if (ready & 0x1) {
                            fn_8005D78C(0, 0xE, 0, 0);
                            if (fn_80177BDC(0, 9) == 7) {
                                BattleSystem_SetResultMask(fn_803AC828(), 7);
                                break;
                            }
                        }
                        if (ready & 0x4) {
                            fn_8005D78C(1, 0xE, 0, 0);
                            if (fn_80177BDC(1, 9) == 7) {
                                BattleSystem_SetResultMask(fn_803AC828(), 7);
                            }
                        }
                    }
                    break;
                }
                if (lbl_8063F188 & BATTLE_TYPE_UNK_13_18) {
                    u32 ready = fn_8016D850();
                    if (ready & 0x1) {
                        fn_8005D78C(0, 0x11, 0xF, 0);
                        if (lbl_8063F188 & BATTLE_TYPE_UNK_13) {
                            fn_8016DC10(0x83, 0, 0);
                            if (lbl_8063F19C & 0x2) {
                                fn_800583F4();
                                fn_80058408();
                                lbl_8063F19C &= ~0x2;
                            }
                        }
                        if (!lbl_8063F1BC) {
                            lbl_8063F16C->fn_80176A10(0x11, 0);
                        }
                    }
                    if (ready & 0x4) {
                        fn_8005D78C(0, 0x13, 0xF, 0);
                        fn_8016DC10(0x87, 0, 0);
                    }
                }
                if ((lbl_8063F188 & BATTLE_TYPE_UNK_12_19) == BATTLE_TYPE_UNK_12_19 && !lbl_8063F1A4) {
                    if (lbl_8063F188 & BATTLE_TYPE_DOUBLES) {
                        if (lbl_8063F1C8->_80[0] == 1) {
                            if (!(lbl_8063F19C & 0x10)) {
                                fn_8006A780(0, FALSE);
                            }
                            lbl_8063F1C8->_80[0] = 2;
                        }
                        if (lbl_8063F1C8->_80[2] == 1 && !lbl_8063F1B0) {
                            if (!(lbl_8063F19C & 0x10)) {
                                fn_8006A780(0, TRUE);
                            }
                            lbl_8063F1C8->_80[2] = 2;
                            lbl_8063F1B0 = TRUE;
                            if (lbl_8063F1C8->_80[1] == 0) {
                                lbl_8063F16C->fn_80176A10(0x10, lbl_8063F1C8->_40[1]);
                                lbl_8063F1BC = TRUE;
                            } else if (lbl_8063F1C8->_80[3] == 0) {
                                lbl_8063F16C->fn_80176A10(0x10, lbl_8063F1C8->_40[3]);
                                lbl_8063F1BC = TRUE;
                            }
                            lbl_8063F1B4 = 0;
                        }
                        if (lbl_8063F1C8->_80[1] == 1) {
                            lbl_8063F1C8->_80[1] = 2;
                            if (!(lbl_8063F19C & 0x20)) {
                                fn_8006A780(1, FALSE);
                            }
                        }
                        if (lbl_8063F1C8->_80[3] == 1) {
                            lbl_8063F1C8->_80[3] = 2;
                            if (!(lbl_8063F19C & 0x20)) {
                                fn_8006A780(1, TRUE);
                            }
                        }
                    } else {
                        if (lbl_8063F1C8->_80[0] == 1 && !lbl_8063F1B0) {
                            if (!(lbl_8063F19C & 0x10)) {
                                fn_8006A780(0, TRUE);
                            }
                            lbl_8063F1B0 = TRUE;
                            lbl_8063F1C8->_80[0] = 2;
                            if (lbl_8063F1C8->_80[1] == 0) {
                                lbl_8063F16C->fn_80176A10(0x10, lbl_8063F1C8->_40[1]);
                                lbl_8063F1BC = TRUE;
                            }
                            lbl_8063F1B4 = 0;
                        }
                        if (lbl_8063F1C8->_80[1] == 1) {
                            if (!(lbl_8063F19C & 0x20)) {
                                fn_8006A780(1, TRUE);
                            }
                            lbl_8063F1C8->_80[1] = 2;
                        }
                    }
                }
                if ((lbl_8063F19C & 0x1) && !lbl_8063F1A4 &&
                    (lbl_8063F188 & BATTLE_TYPE_UNK_12_19) == BATTLE_TYPE_UNK_12_19 && (fn_8016D850() & 0x1)) {
                    if (lbl_8063F19C & 0x10) {
                        fn_8005D78C(0, 0x15, 0xF, 0);
                    }
                    fn_80058580();
                    fn_800583E0();
                    lbl_8063F19C |= 0x402;
                    lbl_8063F19C &= ~0x200;
                }
                break;
            case 0x81: fn_8016D360(0); break;
            case 0x82:
                lbl_8063F16C->fn_80176A10(0x11, fn_8017B524(0) & 3);
                if (fn_8017B524(1)) {
                    fn_8005D78C(0, 0x12, 0xF, 0);
                }
                break;
            case 0x83: fn_8005D78C(0, 0x13, 0xF, 0); break;
            case 0x84: break;
            case 0x87:
                if (lbl_8063F19C & 0x2) {
                    fn_800583F4();
                    fn_80058408();
                    lbl_8063F19C &= ~0x2;
                }
                if (!lbl_8063F1BC) {
                    lbl_8063F16C->fn_80176A10(0x11, 0);
                }
                break;
        }
        if (BattleSystem_GetResultMask(fn_803AC828()) == 7) {
            if (lbl_8063F19C & 0x2) {
                fn_80058408();
            }
            if (lbl_8048CDB4._1A & 0x4) {
                fn_8016C914();
            }
            lbl_8063F16C->fn_80176B14(0);
            lbl_8063F16C->fn_80176C04();
            lbl_8063F16C->fn_80176BC8();
            while (fn_80027ECC()) {
                GSthreadManager::sInstance->sleepCurrentThread();
            }
            if (lbl_8063F188 & BATTLE_TYPE_UNK_13_18) {
                fn_8005D78C(0, 0x14, 0xF, 0);
            } else {
                fn_8005D78C(0, 0x10, 0, 0);
            }
            return NULL;
        }
        if (fn_80035E38(battle) == 5) {
            if (lbl_8063F19C & 0x2) {
                fn_800583F4();
                fn_80058408();
            }
            lbl_8063F16C->fn_80176B14(0);
            lbl_8063F16C->fn_80176C04();
            if (lbl_8048CDB4._1A & 0x4) {
                fn_8016C914();
            }
            if (lbl_8063F188 & BATTLE_TYPE_UNK_11) {
                fn_80167BAC(0, 0xF, 0);
                fn_80167BAC(1, 0xF, 0);
                if (lbl_8063F188 & BATTLE_TYPE_2vs2) {
                    fn_80167BAC(2, 0xF, 0);
                    fn_80167BAC(3, 0xF, 0);
                }
            }
            if (!(lbl_8063F188 & BATTLE_TYPE_UNK_11) && !(lbl_8063F188 & BATTLE_TYPE_UNK_13_18) &&
                !(lbl_8063F188 & BATTLE_TYPE_UNK_12)) {
                fn_8017CE50(fn_803AC828());
            }
            if (lbl_8063F19C & 0x8) {
                fn_800583B8();
                fn_800583CC();
                lbl_8063F19C &= ~0x8;
            }
            lbl_8063F170 = 5;
            u32 result = 0;
            BattleSystem *battleSys = fn_803AC828();
            if (battleSys != NULL) {
                result = BattleSystem_GetResultMask(battleSys);
            }
            s32 winner;
            switch (result & 0x3F) {
                case 1:
                case 4:
                case 6: winner = 0; break;
                case 2:
                case 5: winner = 1; break;
                case 3:
                    winner = 2;
                    if (lbl_8063F1A4) {
                        result &= ~BATTLE_RESULT_WIN;
                        winner = 1;
                    }
                    break;
                default: winner = 2; break;
            }
            if (lbl_8063F19C & 0x100) {
                fn_80072920();
                do {
                    GSthreadManager::sInstance->sleepCurrentThread();
                } while (!fn_80072944());
            }
            fn_800217CC(fn_8000C7E8(), 4, (result << 8) | winner);
            Unk8011C974 *settings = fn_8011C974();
            if (settings->_0014 == 3) {
                lbl_8063F16C->fn_801769A0(lbl_8063F16C->fn_80176920(0x13, winner, settings->_0014, 0));
                if (fn_80073618() == 0x80) {
                    lbl_8063F16C->fn_80176E2C(0x80, TRUE);
                    break;
                }
                switch (fn_80073618()) {
                    case 0: winner = 0; break;
                    case 1: winner = 1; break;
                    case 2: winner = 2; break;
                }
            }
            lbl_8063F16C->fn_80176DC4(winner, TRUE);
            if (settings->_0014 == 3) {
                while ((winner = fn_80073618()) == 0xFF) {
                    GSthreadManager::sInstance->sleepCurrentThread();
                }
            }
            lbl_8063F16C->fn_80176E2C(winner, TRUE);
        }
    }
    return NULL;
}

// TODO Name: waits for the next event of a battle played on this console alone.
s32 fn_8016C100() {
    if ((lbl_8063F188 & BATTLE_TYPE_UNK_12_19) == BATTLE_TYPE_UNK_12_19 && lbl_8063F1AC) {
        lbl_8063F1AC = FALSE;
        return 3;
    }
    s32 event = lbl_8063F1C8->fn_8016E6B0();
    if (event != 0) {
        return event;
    }
    while (fn_8016E66C() == 0) {}
    return lbl_8063F1C8->fn_8016E6B0();
}

// TODO Name: waits for the next event of a battle with BATTLE_TYPE_UNK_13 and sends it with fn_8016DC10.
s32 fn_8016C178() {
    s32 event = lbl_8063F1C8->fn_8016E6B0();
    if (event == 0) {
        while (fn_8016E66C() == 0) {}
        event = lbl_8063F1C8->fn_8016E6B0();
    }
    if (event != 3 && event != 15 && event != 11 && event != 6 && event != 13) {
        if (event == 7) {
            fn_8016DC10(event, fn_803C9110(), 0);
        } else {
            fn_8016DC10(event, 0, 0);
        }
    }
    GSthreadManager::sInstance->sleepCurrentThread();
    if (!fn_801687D8()) {
        BattleSystem_SetResultMask(fn_803AC828(), 7);
    }
    return event;
}

// TODO Name: waits for the next event of a battle with BATTLE_TYPE_UNK_18, which fn_8017C37C receives.
s32 fn_8016C244() {
    do {
        fn_8016E66C();
    } while (!fn_803D9E54());
    u32 pending = lbl_8063F18C;
    if (pending == 3) {
        lbl_8063F18C = 0;
        return pending;
    }
    if (pending == 0xFF) {
        lbl_8063F18C = 0;
        while (TRUE) {
            GSthreadManager::sInstance->sleepCurrentThread();
            if (!fn_801687D8()) {
                BattleSystem_SetResultMask(fn_803AC828(), 7);
                return 0x86;
            }
            s32 event = fn_8017C37C();
            if (event == 0x85) {
                break;
            }
            if (event == 7) {
                return event;
            }
            if (event == 0x83) {
                fn_8005D78C(0, 0x13, 0xF, 0);
            }
        }
    }
    s32 event;
    do {
        GSthreadManager::sInstance->sleepCurrentThread();
        if (!fn_801687D8()) {
            BattleSystem_SetResultMask(fn_803AC828(), 7);
            return 0x86;
        }
        if (lbl_8063F18C != 0) {
            if (lbl_8063F18C == 0xC) {
                event = fn_8017C37C();
                if (event != 0) {
                    switch (event) {
                        case 0x83: fn_8005D78C(0, 0x13, 0xF, 0); break;
                        case 3:
                            lbl_8063F190 = 3;
                            lbl_8063F198 = lbl_8063F1C8->_10[lbl_8063F194];
                            lbl_8063F1C8->_10[lbl_8063F194] = 0xB;
                            break;
                        case 0x87:
                            if (lbl_8063F19C & 0x2) {
                                fn_800583F4();
                                fn_80058408();
                                lbl_8063F19C &= ~0x2;
                            }
                            break;
                        case 6:
                            fn_8016C914();
                            lbl_8063F18C = 0;
                            lbl_8063F190 = 0;
                            lbl_8063F19C &= ~0x2;
                            return event;
                        case 7:
                            lbl_8063F18C = 0;
                            lbl_8063F190 = 0;
                            lbl_8063F19C &= ~0x2;
                            return event;
                    }
                }
                return lbl_8063F18C;
            }
            switch (fn_8017C37C()) {
                case 0x83: fn_8005D78C(0, 0x13, 0xF, 0); break;
            }
            return lbl_8063F18C;
        }
        event = fn_8017C37C();
    } while (event == 0 || event == 0x80);
    return event;
}

// TODO Name: shows the controls of a request to the trainer of a battler; returns the new state of the request.
s32 fn_8016C478(u8 battler, s32 request, s32 arg2) {
    u8 trainer = fn_803C92C8(lbl_8063F188, battler);
    if (fn_8011C974()->_001b == 1 && ((trainer & 1) || (trainer & 3))) {
        return 0xFF;
    }
    u32 menu;
    if (lbl_8063F188 & BATTLE_TYPE_2vs2) {
        switch (request) {
            case 0: menu = 0; break;
            case 1: menu = 1; break;
            case 2: menu = 2; break;
            case 3:
            case 4: menu = 3; break;
        }
    } else if (battler == 0 || battler == 1) {
        switch (request) {
            case 0:
                lbl_8063F1A0[battler & 1] = 1;
                menu = 0;
                break;
            case 1: menu = 1; break;
            case 2: menu = 2; break;
            case 3:
            case 4:
                if (!(lbl_8048CDB4._1A & 0x4)) {
                    arg2 = 1;
                }
                menu = 3;
                break;
        }
    } else if (battler == 2 || battler == 3) {
        switch (request) {
            case 0:
                if ((lbl_8063F188 & BATTLE_TYPE_UNK_11) && lbl_8063F1A0[battler & 1] == 0) {
                    menu = 5;
                } else {
                    menu = 4;
                }
                break;
            case 1: menu = 6; break;
            case 2: menu = 7; break;
            case 3:
            case 4:
                if (!(lbl_8048CDB4._1A & 0x4)) {
                    arg2 = 1;
                }
                menu = 8;
                break;
        }
    }
    if (lbl_8063F188 & BATTLE_TYPE_UNK_11) {
        BattleSystem *battleSys = fn_803AC828();
        switch (request) {
            case 0:
                if (fn_80177580(battleSys, trainer, battler, 0, 2) == 7) {
                    BattleSystem_SetResultMask(fn_803AC828(), 7);
                }
                break;
            case 2:
                if (fn_80177580(battleSys, trainer, battler, 0, 5) == 7) {
                    BattleSystem_SetResultMask(fn_803AC828(), 7);
                }
                break;
            case 3:
                if (fn_80177580(battleSys, trainer, battler, 0, 1) == 7) {
                    BattleSystem_SetResultMask(fn_803AC828(), 7);
                }
                break;
            case 4: break;
        }
        if (!(lbl_8048CDB4._1A & 0x4)) {
            u16 trainers = 1 << trainer;
            if (lbl_8048CDB4._1A & 0x78) {
                trainers |= 0x10;
            }
            fn_8005D78C(0, 0xD, trainers, 0);
            lbl_8048CDB4._1A |= 0x8 << trainer;
            if ((lbl_8063F19C & 0x1) && !(lbl_8063F19C & 0x2)) {
                fn_80058580();
                fn_800583E0();
                lbl_8063F19C |= 0x2;
                lbl_8063F19C &= ~0xF0;
            }
        }
        fn_80167BAC(trainer, menu, arg2);
    } else {
        if (menu == 4) {
            if ((lbl_8063F188 & BATTLE_TYPE_UNK_12_19) == BATTLE_TYPE_UNK_12_19) {
                if (lbl_8063F1A0[trainer & 1] != 0) {
                    arg2 = 1;
                } else {
                    arg2 = 0;
                }
            } else {
                arg2 = lbl_8063F1A0[trainer & 1] == 0;
            }
        }
        fn_8005D78C(trainer, menu, arg2, 0);
        if (!(lbl_8048CDB4._1A & 0x4)) {
            if (lbl_8063F19C & 0x1) {
                if (!(lbl_8063F19C & 0x2)) {
                    fn_80058580();
                    fn_800583E0();
                    lbl_8063F19C |= 0x2;
                    lbl_8063F19C &= ~0xF0;
                }
                if ((lbl_8063F188 & BATTLE_TYPE_UNK_12_19) == BATTLE_TYPE_UNK_12_19) {
                    if (trainer & 1) {
                        lbl_8063F19C |= 0x400;
                    } else {
                        lbl_8063F19C |= 0x200;
                    }
                }
            }
            if ((lbl_8063F188 & BATTLE_TYPE_UNK_12_19) == BATTLE_TYPE_UNK_12_19) {
                lbl_8063F1A8 = TRUE;
            }
        }
    }
    return 0xFE;
}

// TODO Name: waits for a frame and reads the choice of a trainer: its kind in bits 8 to 15 and its value below.
u32 fn_8016C8A4(u8 trainer) {
    GSthreadManager::sInstance->sleepCurrentThread();
    u32 key;
    if (lbl_8063F188 & BATTLE_TYPE_UNK_11) {
        key = fn_80167C4C(trainer);
        if (key == 7) {
            BattleSystem_SetResultMask(fn_803AC828(), 7);
        }
    } else {
        key = fn_8005EC20(trainer);
    }
    return key;
}

// TODO Name: closes the controls and waits until they are closed.
void fn_8016C914() {
    if (lbl_8063F188 & BATTLE_TYPE_UNK_11) {
        fn_8005D78C(0, 0xF, 0, 0);
    } else {
        fn_8005D78C(0, 0xC, 0xF, 0);
    }
    do {
        GSthreadManager::sInstance->sleepCurrentThread();
    } while (fn_8005EC20(0) != 0xF4FA);
}

// TODO Name: starts the request of a battler.
void fn_8016C980(u8 battler) {
    if (lbl_8063F1C8->_40[battler] == 0xFF) {
        return;
    }
    if ((lbl_8063F188 & BATTLE_TYPE_UNK_12_19) == BATTLE_TYPE_UNK_12_19 && lbl_8063F1B4 != 0 &&
        battler == lbl_8063F1B4 - 1 && lbl_8063F1C8->_10[battler] == 2) {
        lbl_8063F1C8->_10[battler] = 0xFF;
        lbl_8063F1C8->_00[battler] = 0xFF;
        lbl_8063F1B4 = 0;
        return;
    }
    if ((lbl_8063F188 & BATTLE_TYPE_UNK_13) && (battler & 1)) {
        s32 sent;
        if (lbl_8048CDB4._1A & 0x4) {
            sent = fn_8017BF70(3, 0, 0);
        } else {
            sent = fn_8017BF70(3, battler & 1, 1);
        }
        if (sent == 0) {
            if (lbl_8063F1C8->_10[battler] == 4) {
                lbl_8063F16C->fn_80176A10(0x11, lbl_8063F1C8->_40[battler]);
                if (!(lbl_8048CDB4._1A & 0x4) && !(lbl_8048CDB4._1A & 0x8)) {
                    fn_8005D78C(0, 0x12, 0xF, 0);
                    lbl_8048CDB4._1A |= 0x8;
                }
            }
            lbl_8063F1C8->_10[battler] = 0xFE;
        }
        if (sent == -2) {
            BattleSystem_SetResultMask(fn_803AC828(), 7);
        }
        return;
    }
    if (lbl_8063F188 & BATTLE_TYPE_UNK_18) {
        lbl_8063F18C = 9;
        if (lbl_8063F19C & 0x2) {
            fn_800584D4();
        }
    }
    Unk8004E9F0 *effect = &fn_8004D80C()->_34c0;
    BOOL ended = FALSE;
    GXColor color;
    if ((lbl_8063F188 & BATTLE_TYPE_UNK_11) || (lbl_8063F188 & BATTLE_TYPE_UNK_12_19) == BATTLE_TYPE_UNK_12_19) {
        effect = NULL;
    }
    s32 request = lbl_8063F1C8->get_10(battler);
    fn_800217CC(fn_8000C7E8(), 5, (battler << 16) | (u16)request);
    switch (lbl_8063F1C8->_10[battler]) {
        case 1: {
            BOOL isShown = TRUE;
            if ((lbl_8063F188 & BATTLE_TYPE_UNK_12_19) == BATTLE_TYPE_UNK_12_19 && (battler & 1) &&
                (lbl_8063F1C8->_10[0] == 0xFE || lbl_8063F1C8->_10[2] == 0xFE)) {
                isShown = FALSE;
            }
            if (isShown) {
                lbl_8063F16C->fn_80176A10(0x10, lbl_8063F1C8->_40[battler]);
                lbl_8063F1BC = TRUE;
            }
            lbl_8063F1C8->_10[battler] = fn_8016C478(lbl_8063F1C8->_40[battler], 0, 0);
            break;
        }
        case 2: lbl_8063F1C8->_10[battler] = fn_8016C478(lbl_8063F1C8->_40[battler], 1, 0); break;
        case 3: {
            u8 layout = fn_8016CE10(lbl_8063F1C8->_40[battler], (Unk803AA178 *)lbl_8063F1C8->_30[battler]);
            lbl_8063F1C8->_10[battler] = fn_8016C478(lbl_8063F1C8->_40[battler], 2, layout);
            break;
        }
        case 4:
            if (effect != NULL) {
                color.r = 0;
                color.g = 0;
                color.b = 0;
                color.a = 0x80;
                effect->fn_8004EC0C(&color, 0, 0.5f);
            }
            if ((lbl_8063F188 & BATTLE_TYPE_UNK_12_19) != BATTLE_TYPE_UNK_12_19 || !(lbl_8048CDB4._1A & 0x4)) {
                lbl_8063F16C->fn_80176A10(0x11, lbl_8063F1C8->_40[battler]);
            }
            if ((lbl_8063F188 & BATTLE_TYPE_UNK_13) && !(lbl_8048CDB4._1A & 0x4)) {
                fn_8016DC10(0x82, lbl_8063F1C8->_40[battler], 1);
                lbl_8048CDB4._1A |= 0x10;
            }
            if (lbl_8063F1C8->_74[battler] != 0) {
                lbl_8063F1C8->_10[battler] = fn_8016C478(lbl_8063F1C8->_40[battler], 4, 0);
                lbl_8063F1C8->_74[battler] = 0;
            } else {
                lbl_8063F1C8->_10[battler] = fn_8016C478(lbl_8063F1C8->_40[battler], 3, 0);
            }
            break;
        case 5:
        case 6:  break;
        default: ended = TRUE; break;
    }
    if (request != 4 && !ended && effect != NULL) {
        color.r = 0;
        color.g = 0;
        color.b = 0;
        color.a = 0;
        effect->fn_8004EC0C(&color, 0, 0.5f);
    }
}

/* 0x8041F820 */ static u8 lbl_8041F820[12] = {
    0x0F,
    0x8A,
    0xCE,
    0xFF,
    0x01,
    0x25,
    0x04,
    0x9B,
    0x0E,
    0x0B,
    0x05,
    0x0A,
};

// TODO Name: the value of a targeting layout for the target selection.
u8 fn_8016CE10(s32 battler, Unk803AA178 *request) {
    return lbl_8041F820[request->targetingLayout];
}

/* 0x80641670 */ static const char lbl_80641670[] = "arcDat/";

// TODO Name: opens the archives of the DS data (called by fn_801697AC).
void fn_8016CE24() {
    if (lbl_8063F1D8 == NULL) {
        lbl_8063F1D8 = new Unk8016EFCC();
    }
    lbl_8063F1D8->fn_8016EFD8(2, lbl_80641670, "sub_seq_rev.narc");
    lbl_8063F1D8->fn_8016EFD8(31, lbl_80641670, "be_seq_rev.narc");
    lbl_8063F1D8->fn_8016EFD8(1, lbl_80641670, "waza_seq_rev.narc");
}

// TODO Name: puts a Pokemon of the battle log on the field.
void fn_8016CEB0(Unk8048D068 *mon) {
    Unk80035CB0 *battle = fn_80035D9C();
    if (battle == NULL) {
        return;
    }
    Unk80036D14 fieldMon;
    fieldMon._00 = mon->species;
    fieldMon._02 = mon->form;
    fieldMon._04 = mon->isShiny != 0;
    fieldMon._05 = mon->_0F != 0;
    fieldMon._0C = mon->personality;
    fieldMon._09 = mon->friendship;
    fieldMon._06 = mon->curHP == 0;
    fieldMon._07 = false;
    fieldMon._08 = mon->pokeball;
    fieldMon._0A = mon->status;
    fieldMon._10 = mon->partySlot;
    fieldMon._11 = mon->ability;
    fn_80177080(fieldMon._12, mon->nickname, ARRAY_LENGTH(fieldMon._12));
    fn_80036B0C(battle, mon->battler, &fieldMon);
    lbl_8063F174++;
    fn_8016D1C8(mon->battler, 1);
}

// TODO Name: puts a Pokemon on the field.
void fn_8016CFB0(Pokemon *mon, s32 battler) {
    if (lbl_8063F168 == 1 && (lbl_8063F188 & BATTLE_TYPE_UNK_13)) {
        s32 sent = -1;
        while (sent == -1) {
            sent = fn_8017BF70(0x80, battler, 0);
            GSthreadManager::sInstance->sleepCurrentThread();
        }
    }
    Unk80035CB0 *battle = fn_80035D9C();
    if (battle == NULL) {
        return;
    }
    Unk80036D14 fieldMon;
    u16 nickname[16];
    u16 hp = Pokemon_GetValue(mon, MON_DATA_HP, NULL);
    fieldMon._00 = Pokemon_GetValue(mon, MON_DATA_SPECIES, NULL);
    fieldMon._02 = Pokemon_GetValue(mon, MON_DATA_FORM, NULL);
    fieldMon._04 = BoxPokemon_IsShiny(&mon->box) != 0;
    fieldMon._05 = Pokemon_GetValue(mon, MON_DATA_GENDER, NULL) != 0;
    fieldMon._0C = Pokemon_GetValue(mon, MON_DATA_PERSONALITY, NULL);
    fieldMon._09 = Pokemon_GetValue(mon, MON_DATA_FRIENDSHIP, NULL);
    fieldMon._06 = hp == 0;
    fieldMon._07 = false;
    fieldMon._08 = Pokemon_GetValue(mon, MON_DATA_POKEBALL, NULL);
    fieldMon._0A = Pokemon_GetValue(mon, MON_DATA_STATUS, NULL);
    fieldMon._10 = 0;
    BattleSystem *battleSys = fn_803AC828();
    if (battleSys != NULL) {
        BattleContext *battleCtx = BattleSystem_GetBattleContext(battleSys);
        if (battleCtx != NULL) {
            fieldMon._10 = BattleContext_Get(battleSys, battleCtx, BATTLECTX_SELECTED_PARTY_SLOT, battler);
        }
    }
    fieldMon._11 = Pokemon_GetValue(mon, MON_DATA_ABILITY, NULL);
    Pokemon_GetValue(mon, MON_DATA_NICKNAME, nickname);
    fn_80177080(fieldMon._12, nickname, ARRAY_LENGTH(nickname));
    fn_80036B0C(battle, battler, &fieldMon);
    lbl_8063F174++;
    fn_8016D1C8((u8)battler, 1);
}

// TODO Name: BattleControllerPlayer_SwitchCommand passes 2; nothing known reads the value.
void fn_8016D1C0(u8 arg0) {
    lbl_8063F1C0 = arg0;
}

// TODO Name: nothing known reads the value.
void fn_8016D1C8(u32 battler, u8 arg1) {
    lbl_8063F1C4[battler] = arg1;
}

// TODO Name: shows a Pokemon sent out, and tells it to the object of fn_8000C7E8.
void fn_8016D1D4(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    lbl_8063F16C->fn_80176C04();
    lbl_8063F16C->fn_80176D58(arg0, arg1 | (arg3 << 16), arg2, TRUE);
    fn_800217CC(fn_8000C7E8(), 3, (arg0 << 16) | arg1);
}

// TODO Name: shows a move of the battle log.
void fn_8016D258() {
    Unk80035CB0 *battle = fn_80035D9C();
    if (battle == NULL) {
        return;
    }
    lbl_8063F170 = 4;
    lbl_8063F16C->fn_80176C04();
    if (lbl_8063F178 != lbl_8048CDB4._1B) {
        lbl_8063F16C->fn_80176CEC(fn_80035ED8(battle), 0, 0, TRUE);
        lbl_8063F178 = lbl_8048CDB4._1B;
    }
    Unk801763E4 script;
    if (fn_80035EA8(battle) == 0x2D && battle->_970 != NULL && battle->_970->_06 == 0) {
        fn_80024700();
    }
    fn_800217CC(fn_8000C7E8(), 6, 0);
    script.fn_80176508();
    fn_800217CC(fn_8000C7E8(), 0, 0);
    script.fn_801765D0(TRUE);
    lbl_8063F170 = 5;
}

// TODO Name: shows the entries of the battle log that fn_8016FA4C wrote since the last call.
void fn_8016D360(s32 arg0) {
    fn_800217CC(fn_8000C7E8(), 1, (arg0 << 28) | lbl_8048CDB4._14);
    Unk80035CB0 *battle = fn_80035D9C();
    lbl_8048CDB4._00 = fn_8016F3FC(&lbl_8048CDB4._08);
    if (lbl_8048CDB4._08 == 0) {
        return;
    }
    lbl_8048CDB4._1F = arg0;
    do {
        fn_80170EE8(&lbl_8048CDB4, battle);
        if (lbl_8048CDB4._10 & 0x80) {
            lbl_8063F170 = 6;
            Unk8048D068 *mon = fn_8016F634(lbl_8048CDB4._22);
            fn_8016CEB0(mon);
            mon->_00 = 2;
            if (mon->_07 != 0) {
                s32 flags = 0;
                u16 species = mon->species;
                if (lbl_8048CDB4._18 != 0 && lbl_8048CDB4._18 != MOVE_PURSUIT) {
                    if (lbl_8048CDB4._18 == MOVE_BATON_PASS) {
                        Unk80036F88 *model = fn_80045B00(fn_80045590(), lbl_8048CDB4._22, 0);
                        if (model != NULL && model->_510 == 0x259) {
                            species = 0x259;
                        }
                        flags |= 0x4;
                    } else {
                        flags |= 0xC;
                    }
                } else if (lbl_8048CDB4._18 == MOVE_PURSUIT) {
                    flags |= 0x4;
                }
                fn_8016D1D4(lbl_8048CDB4._22 | flags, species, mon->personality, mon->form);
            } else {
                fn_800217CC(fn_8000C7E8(), 3, (lbl_8048CDB4._22 << 16) | mon->species);
                lbl_8063F16C->fn_80176C04();
                lbl_8063F16C->fn_80176C84(lbl_8048CDB4._22, 0, TRUE);
            }
        }
        if (lbl_8048CDB4._10 & 0x2) {
            fn_8016D258();
        }
        if ((lbl_8048CDB4._10 & 0x40) && lbl_8048CDB4._1F == 1) {
            return;
        }
        if (lbl_8048CDB4._10 & 0x10) {
            fn_8016F384();
            memset(&lbl_8048CDB4, 0, sizeof(lbl_8048CDB4));
            if (lbl_8063F188 & BATTLE_TYPE_UNK_13) {
                fn_8017B4B8();
            }
            return;
        }
        if (lbl_8048CDB4._10 & 0x20) {
            fn_8016F384();
            memset(&lbl_8048CDB4, 0, sizeof(lbl_8048CDB4));
            if (lbl_8063F188 & BATTLE_TYPE_UNK_13) {
                fn_8017B4B8();
            }
            return;
        }
    } while (lbl_8048CDB4._08 != lbl_8048CDB4._0C);
    if (!(lbl_8063F188 & BATTLE_TYPE_UNK_13_18)) {
        fn_8016F384();
        lbl_8048CDB4._08 = 0;
        lbl_8048CDB4._0C = 0;
        if (lbl_8063F188 & BATTLE_TYPE_UNK_13) {
            fn_8017B4B8();
        }
    }
    lbl_8048CDB4._10 = 0;
}

// TODO Name: answers the request of a battler whose trainer had no time left (see fn_80058660).
void fn_8016D5B0(s32 event, s32 battler) {
    switch (event) {
        case 3:
        case 9:
            if (lbl_8063F1C8->_40[battler] != 0xFF && lbl_8063F1C8->_10[battler] != 0xFF) {
                if (lbl_8063F1C8->_20[battler] == 4) {
                    if (lbl_8048CDB4._1A & 0x4) {
                        lbl_8063F1C8->_00[battler] = lbl_8063F1C8->_50[battler];
                        lbl_8063F1C8->_10[battler] = 0xFF;
                    } else {
                        BattlePartyContext *battlePartyCtx = (BattlePartyContext *)lbl_8063F1C8->_30[battler];
                        s32 count =
                            BattleSystem_GetPartyCount(battlePartyCtx->battleSys,
                                                       (lbl_8063F188 & BATTLE_TYPE_2vs2) ? battler : battler & 1);
                        for (s32 slot = 0; slot < count; slot++) {
                            if (fn_8016D948(slot, battlePartyCtx) == 0) {
                                lbl_8063F1C8->_00[battler] = slot;
                                lbl_8063F1C8->_10[battler] = 0xFF;
                                break;
                            }
                        }
                        if (lbl_8063F188 & BATTLE_TYPE_UNK_13_18) {
                            if (battler & 1) {
                                if (lbl_8048CDB4._1A & 0x8) {
                                    fn_8005D78C(0, 0x13, 0xF, 0);
                                    lbl_8048CDB4._1A &= ~0x8;
                                }
                                fn_8016DC10(0x85, 0, 0);
                                lbl_8063F19C &= ~0xA0;
                            } else {
                                fn_8016C914();
                                lbl_8063F19C &= ~0x52;
                                if (lbl_8048CDB4._1A & 0x10) {
                                    fn_8016DC10(0x83, 0, 0);
                                    lbl_8048CDB4._1A &= ~0x10;
                                }
                            }
                        } else if (lbl_8063F188 & BATTLE_TYPE_UNK_11) {
                            fn_8016DBD4(battler & 1);
                            if (battler & 1) {
                                lbl_8063F19C &= ~0xA0;
                            } else {
                                lbl_8063F19C &= ~0x50;
                            }
                        } else if ((lbl_8063F188 & BATTLE_TYPE_UNK_12_19) == BATTLE_TYPE_UNK_12_19) {
                            fn_8016C914();
                            lbl_8063F19C &= ~0x6F2;
                            if (lbl_8063F1A8) {
                                lbl_8063F1A8 = FALSE;
                                lbl_8063F1AC = TRUE;
                            }
                        } else {
                            fn_8016C914();
                        }
                    }
                } else {
                    lbl_8063F1C8->_00[battler] = lbl_8063F1C8->_50[battler];
                    lbl_8063F1C8->_10[battler] = 0xFF;
                }
            }
            break;
        case 11:
        case 12: lbl_8063F1C8->_10[battler] = 0xFF; break;
    }
}

// TODO Name: which trainers have answered for all their battlers. The bits 0x1 and 0x4 are set once per trainer, the
// bits 0x2 and 0x8 afterwards.
u32 fn_8016D850() {
    u32 ready = 0;
    if (lbl_8063F188 & BATTLE_TYPE_DOUBLES) {
        if (lbl_8063F1C8->_7C[0] == 2 && lbl_8063F1C8->_7C[2] == 2) {
            ready |= 0x2;
        }
        if (lbl_8063F1C8->_7C[0] == 1 && lbl_8063F1C8->_7C[2] == 1) {
            ready |= 0x1;
            lbl_8063F1C8->_7C[0] = 2;
            lbl_8063F1C8->_7C[2] = 2;
        }
        if (lbl_8063F1C8->_7C[1] == 2 && lbl_8063F1C8->_7C[3] == 2) {
            ready |= 0x8;
        }
        if (lbl_8063F1C8->_7C[1] == 1 && lbl_8063F1C8->_7C[3] == 1) {
            ready |= 0x4;
            lbl_8063F1C8->_7C[1] = 2;
            lbl_8063F1C8->_7C[3] = 2;
        }
    } else {
        if (lbl_8063F1C8->_7C[0] == 2) {
            ready |= 0x2;
        }
        if (lbl_8063F1C8->_7C[0] == 1) {
            ready |= 0x1;
            lbl_8063F1C8->_7C[0] = 2;
        }
        if (lbl_8063F1C8->_7C[1] == 2) {
            ready |= 0x8;
        }
        if (lbl_8063F1C8->_7C[1] == 1) {
            ready |= 0x4;
            lbl_8063F1C8->_7C[1] = 2;
        }
    }
    return ready;
}

// TODO Name: returns 0 when the Pokemon of a slot can be sent out, or the text id of the reason why not.
s32 fn_8016D948(s32 slot, BattlePartyContext *battlePartyCtx) {
    if (lbl_8063F188 & BATTLE_TYPE_2vs2) {
        if (BattleSystem_GetBattlerType(battlePartyCtx->battleSys, battlePartyCtx->battler) ==
            BATTLER_TYPE_PLAYER_SIDE_SLOT_1) {
            if (slot & 1) {
                return 0x505A;
            }
        } else if (!(slot & 1)) {
            return 0x505A;
        }
    }
    if (Pokemon_GetValue(Party_GetPokemonBySlotIndex(battlePartyCtx->party, slot), MON_DATA_HP, NULL) == 0) {
        battlePartyCtx->_0D = slot;
        return 0x2ED2;
    }
    if (battlePartyCtx->playerPokemonPartySlot == battlePartyCtx->pokemonPartySlots[slot] ||
        battlePartyCtx->partnerPokemonPartySlot == battlePartyCtx->pokemonPartySlots[slot]) {
        battlePartyCtx->_0D = slot;
        return 0x2ED1;
    }
    if (battlePartyCtx->doubleBattleFirstSelectedPartySlot != MAX_PARTY_SIZE &&
        battlePartyCtx->doubleBattleFirstSelectedPartySlot == battlePartyCtx->pokemonPartySlots[slot]) {
        battlePartyCtx->_0D = slot;
        return 0x2ED3;
    }
    if (battlePartyCtx->moveToLearn != 0) {
        battlePartyCtx->_0D = battlePartyCtx->selectedPartyIndex;
        return 0x30BB;
    }
    return 0;
}

// TODO Name: fn_8016D948 for a battle with BATTLE_TYPE_UNK_18, where the battlers of the two sides are swapped.
s32 fn_8016DA58(s32 slot, BattlePartyContext *battlePartyCtx) {
    BattlePartyContext context;
    s32 message;
    s32 i;
    s32 trainer;
    Party *party;
    context = *battlePartyCtx;
    context.battleSys = fn_803AC828();
    context.battler ^= 1;
    trainer = context.battler & 1;
    context.party = Party_New(HEAP_ID_BATTLE);
    party = BattleSystem_GetParty(context.battleSys, context.battler);
    for (i = 0; i < Party_GetCurrentCount(party); i++) {
        Pokemon *mon = BattleSystem_GetPartyPokemon(context.battleSys, trainer, context.pokemonPartySlots[i]);
        Party_AddPokemon(context.party, mon);
    }
    message = fn_8016D948(slot, &context);
    if (message != 0) {
        battlePartyCtx->_0D = context._0D;
    }
    fn_8016E0A0(context.party);
    return message;
}

// TODO Name: closes the controls of a trainer, or all of them after the last trainer.
void fn_8016DBD4(s32 trainer) {
    lbl_8048CDB4._1A &= ~(0x8 << trainer);
    if (lbl_8048CDB4._1A & 0x78) {
        fn_8005D78C(trainer, 0xE, 0, 0);
    } else {
        fn_8016C914();
    }
}

// TODO Name: sends an event with fn_8017BF70, again until it is sent.
void fn_8016DC10(s32 arg0, s32 arg1, s32 arg2) {
    s32 sent = fn_8017BF70(arg0, arg1, arg2);
    while (sent == -1) {
        GSthreadManager::sInstance->sleepCurrentThread();
        sent = fn_8017BF70(arg0, arg1, arg2);
    }
    if (sent == -2) {
        BattleSystem_SetResultMask(fn_803AC828(), 7);
    }
}

// TODO Name: tells the trainers who have not answered that their time is over (called by fn_8016A7E0).
void fn_8016DC8C() {
    if (lbl_8063F188 & BATTLE_TYPE_2vs2) {
        for (s32 i = 0; i < MAX_BATTLERS; i++) {
            if (lbl_8063F1C8->_7C[i] == 0) {
                s32 result = fn_80177BDC(i, 10);
                if (result == 7) {
                    BattleSystem_SetResultMask(fn_803AC828(), 7);
                    return;
                }
            }
        }
        return;
    }
    u32 ready = fn_8016D850();
    if (!(ready & 0x3)) {
        s32 result = fn_80177BDC(0, 10);
        if (result == 7) {
            BattleSystem_SetResultMask(fn_803AC828(), 7);
            return;
        }
    }
    if (!(ready & 0xC)) {
        s32 result = fn_80177BDC(1, 10);
        if (result == 7) {
            BattleSystem_SetResultMask(fn_803AC828(), 7);
            return;
        }
    }
    for (s32 i = 0; i < 4; i++) {
        if (lbl_8048CDB4._1A & (0x8 << i)) {
            s32 result = fn_80177BDC(i, 10);
            if (result == 7) {
                BattleSystem_SetResultMask(fn_803AC828(), 7);
                return;
            }
        }
    }
}

// TODO Name: sets the number of turns of the DS battle.
void fn_8016DDD8(s32 turns) {
    BattleSystem *battleSys = fn_803AC828();
    BattleContext_Set(battleSys, BattleSystem_GetBattleContext(battleSys), BATTLECTX_TOTAL_TURNS, 0, turns);
}

// TODO Name: the result of a battle that ran out of time. The side with more Pokemon left wins, then the side with the
// higher sum of the HP percentages.
s32 fn_8016DE2C() {
    s32 counts[2];
    u32 percentages[2];
    s32 side;
    for (side = 0; side < 2; side++) {
        counts[side] = 0;
        percentages[side] = 0;
    }
    BattleSystem *battleSys = fn_803AC828();
    for (side = 0; side < 2; side++) {
        Party *party = BattleSystem_GetParty(battleSys, side);
        s32 count = Party_GetCurrentCount(party);
        for (s32 i = 0; i < count; i++) {
            Pokemon *mon = Party_GetPokemonBySlotIndex(party, i);
            u32 hp = Pokemon_GetValue(mon, MON_DATA_HP, NULL);
            if (hp != 0) {
                counts[side]++;
                u32 maxHP = Pokemon_GetValue(mon, MON_DATA_MAX_HP, NULL);
                if (maxHP == 0) {
                    maxHP = 1;
                }
                percentages[side] += ((hp * 100) << 8) / maxHP;
            }
        }
    }
    if (counts[0] > counts[1]) {
        return BATTLE_RESULT_WIN;
    }
    if (counts[0] < counts[1]) {
        return BATTLE_RESULT_LOSE;
    }
    if (percentages[0] > percentages[1]) {
        return BATTLE_RESULT_WIN;
    }
    if (percentages[0] < percentages[1]) {
        return BATTLE_RESULT_LOSE;
    }
    return BATTLE_RESULT_DRAW;
}

// TODO probably Heap_Alloc (pret), without the heaps of the DS game
void *fn_8016DF70(u32 heapId, u32 size) {
    u16 groupId;
    lbl_8063F17C += size;
    if (lbl_8063F17C > lbl_8063F180) {
        lbl_8063F180 = lbl_8063F17C;
    }
    if (heapId != 0xFFFFFFFF) {
        groupId = GSmem::setDefaultGroupID(100);
    }
    void *ptr = GSmem::allocFromHeap(gUnkHeap2, size);
    if (heapId != 0xFFFFFFFF) {
        GSmem::setDefaultGroupID(groupId);
    }
    return ptr;
}

// TODO probably Heap_AllocAtEnd (pret), which is the same as fn_8016DF70 in this game
void *fn_8016E008(u32 heapId, u32 size) {
    u16 groupId;
    lbl_8063F17C += size;
    if (lbl_8063F17C > lbl_8063F180) {
        lbl_8063F180 = lbl_8063F17C;
    }
    if (heapId != 0xFFFFFFFF) {
        groupId = GSmem::setDefaultGroupID(100);
    }
    void *ptr = GSmem::allocFromHeap(gUnkHeap2, size);
    if (heapId != 0xFFFFFFFF) {
        GSmem::setDefaultGroupID(groupId);
    }
    return ptr;
}

// TODO probably Heap_Free (pret)
void fn_8016E0A0(void *ptr) {
    lbl_8063F17C -= GSmem::getHeapBlockSize(gUnkHeap2, ptr);
    GSmem::freeToHeap(gUnkHeap2, ptr);
}

// TODO Name: waits for the trainers who still read a message; returns TRUE when one of them does not answer.
BOOL fn_8016E0EC() {
    for (s32 i = 0; i < MAX_BATTLERS; i++) {
        if (lbl_8063F1C8->_10[i] == 0xB && lbl_8063F1C8->_60[i]->_000 == 0) {
            for (s32 frame = 0; frame < 2600; frame++) {
                GSthreadManager::sInstance->sleepCurrentThread();
                u32 key = fn_80167C4C(i & 1);
                if (key == 7) {
                    BattleSystem_SetResultMask(fn_803AC828(), 7);
                    return TRUE;
                }
                if (key == 0xF5FA) {
                    lbl_8063F1C8->_10[i] = 0xFF;
                    break;
                }
            }
            if (lbl_8063F1C8->_10[i] != 0xFF) {
                Unk80165894 *connection = fn_80164C6C(fn_80167A30(i & 1));
                if (connection != NULL) {
                    fn_80166AA0(connection);
                }
                BattleSystem_SetResultMask(fn_803AC828(), 7);
                return TRUE;
            }
        }
        if (lbl_8063F1C8->_10[i] == 0xFD) {
            for (s32 frame = 0; frame < 2600; frame++) {
                GSthreadManager::sInstance->sleepCurrentThread();
                u32 key = fn_80167C4C(i & 1);
                if (key == 7) {
                    BattleSystem_SetResultMask(fn_803AC828(), 7);
                    return TRUE;
                }
                if (key == 0xF5FA) {
                    lbl_8063F1C8->_10[i] = lbl_8063F1C8->_20[i];
                    break;
                }
            }
            if (lbl_8063F1C8->_10[i] == 0xFD) {
                Unk80165894 *connection = fn_80164C6C(fn_80167A30(i & 1));
                if (connection != NULL) {
                    fn_80166AA0(connection);
                }
                BattleSystem_SetResultMask(fn_803AC828(), 7);
                return TRUE;
            }
        }
    }
    return FALSE;
}
