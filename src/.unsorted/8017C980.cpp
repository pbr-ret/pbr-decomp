#include ".unsorted/8017C980.hpp"

#include ".unsorted/8011C974.hpp"
#include ".unsorted/8017CC8C.hpp"
#include ".unsorted/8017E954.hpp"
#include ".unsorted/8019A8B0.hpp"
#include "ds/battle/battle_lib.hpp"
#include "gs/GSmem.hpp"

#include <string.h>

#include "common.hpp"

/* 0x8063F248 */ Unk8063F248 *lbl_8063F248;
/* 0x8063F24C */ Unk8063F24C *lbl_8063F24C;
/* 0x8048DFA8 */ Unk8048DFA8 *lbl_8048DFA8[4];
/* 0x8048DFB8 */ Unk8048DFB8 *lbl_8048DFB8[4];
/* 0x8048DFC8 */ u8 lbl_8048DFC8[4][MAX_PARTY_SIZE];

// TODO Called by fn_801697AC.
void fn_8017C980() {
    lbl_8063F248 = (Unk8063F248 *)GSmem::allocFromHeap(gUnkHeap2, sizeof(Unk8063F248));
    memset(lbl_8063F248, 0, sizeof(Unk8063F248));
    lbl_8063F24C = (Unk8063F24C *)GSmem::allocFromHeap(gUnkHeap2, sizeof(Unk8063F24C));
    memset(lbl_8063F24C, 0, sizeof(Unk8063F24C));
}

// TODO Called by Task_TrainerSetCommandSelection to choose the command of the battler of an opponent.
void fn_8017C9E0(BattleSystem *battleSys, u8 battler) {
    fn_8011C974();
    u32 battleType = fn_8017D100(lbl_8063F24C);
    u8 trainer = fn_803C92C8(battleType, battler);

    if (!(BattleSystem_GetBattleType(battleSys) & BATTLE_TYPE_2vs2) && trainer != 0xFF) {
        Unk8048DFA8 *side = lbl_8048DFA8[trainer];
        if (side != NULL) {
            if (fn_803C93C4(battleSys, battler, 0) == 0xFF) {
                fn_8017EC74(side, battleType);
            }

            if (fn_803C93C4(battleSys, battler, 0) == 1) {
                u8 moveSlot = fn_803C93C4(battleSys, battler, 2);
                BattleMessage msg;

                if (moveSlot != 0xFF && !BattleSystem_CanUseMove(battleSys,
                                                                 BattleSystem_GetBattleContext(battleSys),
                                                                 battler,
                                                                 moveSlot,
                                                                 &msg)) {
                    fn_803C9378(battleSys, battler, 2, 0xFF);
                }
            }
        }
    }
}

// TODO Called by Task_TrainerShowPartyMenu to choose the party slot that replaces the battler of an opponent.
u8 fn_8017CB14(BattleSystem *battleSys, u8 battler) {
    u32 battleType = BattleSystem_GetBattleType(battleSys);
    u8 trainer = fn_803C92C8(battleType, battler);
    u8 slot = 0xFF;
    fn_8011C974();

    if (battleType & BATTLE_TYPE_2vs2) {
        return 0xFF;
    }

    fn_8017CED8(battleSys);
    if (trainer == 0xFF) {
        return 0xFF;
    }

    Unk8048DFA8 *side = lbl_8048DFA8[trainer];
    Unk8048DFB8 *mon = lbl_8048DFB8[battler];
    if (fn_803C93C4(battleSys, battler, 2) == 0xFF) {
        Unk8017CE00 *best = fn_8019B130(side, battleType, 0, mon);
        if (best == NULL) {
            slot = 0xFF;
        }
        for (u8 i = 0; i < MAX_PARTY_SIZE; i++) {
            if (fn_8017CE00(side, i) == best) {
                slot = fn_803C91C0(battler, i);
                fn_803C9378(battleSys, battler, 0, 3);
                fn_803C9378(battleSys, battler, 2, fn_803C91C0(battler, slot));
                break;
            }
        }
    }
    return slot;
}
